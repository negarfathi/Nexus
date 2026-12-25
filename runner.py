#!/usr/bin/env python3
"""Shared Nexus/baseline CLI, sequential dispatch and checkpoint publication."""
import argparse
import collections
import contextlib
from copy import copy
import fcntl
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import threading
import time
import uuid

from openpyxl import Workbook, load_workbook
from openpyxl.styles import Font, Alignment, PatternFill
from baselines.common import run_suite as suite

PROJECT = Path(__file__).resolve().parent
# Known predecessor runner hashes. All other execution identity fields must
# still match when an older checkpoint is resumed.
COMPATIBLE_RUNNER_SHA256 = (
    "e98f5f35d6e8a4c5d5fe76585062c3ab6389939720c70f7ce9cb95f62c997622",  # Per-run status presentation update only.
    "8461910c2aa62a85b34e8c04ad78be4b978d2d8882c7ea8f825e4d8d8e71b255",
    "e762f4d50c812214a63453b87d8d57163fe285c0259a26bae9524d9c55b4dc53",
    "f60fd94ddc8d59568897e2644105a4152449064d5843bc9a1ea32fa55aa7b85d",
    "2f8cae70625f0e2d063892d870b0a2cc261ef78213dc6dc0ed9bc96628b2d3de",
)

# Model and resource configuration
STOP = threading.Event()
LOCAL = ("gpt-oss-20b", "gpt-oss-120b", "qwen3-8b", "qwen3-32b",
         "codellama-7b-instruct", "llama-3.3-70b-instruct")
PAID = ("gpt-6.1-terra", "gpt-6.2-sol", "gpt-6.3-astra")
LLM_TOOLS = ("RAINFALL", "Loopy")
LEGACY = ("Athena", "MuVal", "UAutomizer", "AProVE", "CPAchecker", "2LS", "PROTON")
INFERENCE_ENV = ("NEXUS_PORT", "NEXUS_TENSOR_PARALLEL_SIZE", "NEXUS_MAX_MODEL_LEN",
                 "NEXUS_MAX_OUTPUT_TOKENS", "NEXUS_STRUCTURED_OUTPUT_BACKEND",
                 "NEXUS_DISABLE_JSON_WHITESPACE", "NEXUS_DEBUG_GPT")

def need(ok, msg):
    if not ok:
        raise RuntimeError(msg)

def read(path):
    return json.loads(path.read_text())

def write(path, data):
    tmp = path.with_name(path.name+".tmp")
    with tmp.open("w") as f:
        json.dump(data,f,indent=2,sort_keys=True)
        f.write("\n"); f.flush(); os.fsync(f.fileno())
    os.replace(tmp,path)

@contextlib.contextmanager
def lock(path):
    # Never unlink lock files; an orphaned child may still own the inode.
    with path.open("a+") as f:
        try: fcntl.flock(f.fileno(), fcntl.LOCK_EX|fcntl.LOCK_NB)
        except BlockingIOError: raise RuntimeError("Another controller is active: "+str(path)) from None
        yield f

def local_options(project,model,for_nexus):
    need(model in LOCAL,"Unknown local model")
    venv=project/".venv"
    model_dir=project/"models"/model
    need((model_dir/"config.json").is_file(),f"Install local weights first: {model_dir}")
    need(os.access(venv/"bin/vllm",os.X_OK),"Missing .venv/bin/vllm")
    port=int(os.environ.get("NEXUS_PORT","8000")); need(1<=port<=65535,"Invalid NEXUS_PORT")
    parser="openai_gptoss" if model.startswith("gpt-oss-") else "qwen3" if model.startswith("qwen3-") else ""
    gpt=model.startswith("gpt-oss-")
    tp=1 if gpt else int(os.environ.get("NEXUS_TENSOR_PARALLEL_SIZE","2" if model=="llama-3.3-70b-instruct" else "1"))
    need(tp>0,"Invalid tensor parallel size")
    cmd=[str(venv/"bin/vllm"),"serve",str(model_dir),"--served-model-name",model,
         "--host","127.0.0.1","--port",str(port)]
    if parser: cmd+=["--reasoning-parser",parser]
    if not gpt:
        cmd+=["--tensor-parallel-size",str(tp)]
        if os.environ.get("NEXUS_MAX_MODEL_LEN"):
            length=int(os.environ["NEXUS_MAX_MODEL_LEN"]); need(length>0,"Invalid context length")
            cmd+=["--max-model-len",str(length)]
    env={k:"" for k in ("NEXUS_MAX_OUTPUT_TOKENS","NEXUS_STRUCTURED_OUTPUT_BACKEND","NEXUS_DISABLE_JSON_WHITESPACE")}
    if for_nexus and not gpt:
        max_tokens=os.environ.get("NEXUS_MAX_OUTPUT_TOKENS","")
        if max_tokens: need(1<=int(max_tokens)<=2147483647,"Invalid local completion limit")
        backend=os.environ.get("NEXUS_STRUCTURED_OUTPUT_BACKEND") or "xgrammar"
        compact=os.environ.get("NEXUS_DISABLE_JSON_WHITESPACE") or ("0" if backend=="auto" else "1")
        need(backend in ("auto","xgrammar","guidance") and compact in ("0","1") and not(backend=="auto" and compact=="1"),"Invalid structured-output options")
        env.update(NEXUS_MAX_OUTPUT_TOKENS=max_tokens,NEXUS_STRUCTURED_OUTPUT_BACKEND=backend,NEXUS_DISABLE_JSON_WHITESPACE=compact)
        cmd+=["--structured-outputs-config.backend",backend]
        if compact=="1": cmd+=["--structured-outputs-config.disable_any_whitespace=true"]
    env["VLLM_BASE_URL"]=f"http://127.0.0.1:{port}"
    return cmd,env,tp,port


def port_available(port):
    # Match reusable listening sockets: TIME_WAIT from our previous HTTP
    # connections must not look like an active server. Never use SO_REUSEPORT.
    with socket.socket(socket.AF_INET,socket.SOCK_STREAM) as probe:
        probe.setsockopt(socket.SOL_SOCKET,socket.SO_REUSEADDR,1)
        try:
            probe.bind(("127.0.0.1",port))
            probe.listen(1)
        except OSError:
            return False
    return True

def wait_port_released(port,seconds=60):
    deadline=time.monotonic()+seconds
    while not port_available(port):
        if time.monotonic()>=deadline:
            raise RuntimeError(f"Port {port} still in use after model shutdown; existing processes left untouched.")
        time.sleep(.25)

@contextlib.contextmanager
def local_server(project,model,runroot,lockfile,for_nexus):
    cmd, settings,tp,port=local_options(project,model,for_nexus)
    env=dict(os.environ,VLLM_USE_FLASHINFER_SAMPLER="0",**settings)
    env.pop("OPENAI_API_KEY",None)
    # Refuse existing servers; never kill an unrelated process.
    need(port_available(port),f"Port {port} already occupied; existing server left untouched.")
    subprocess.run([str(project/".venv/bin/python"),"-c",
                    "import sys,torch; assert torch.cuda.is_available() and torch.cuda.device_count()>=int(sys.argv[1]), 'Insufficient visible GPUs'",str(tp)],env=env,check=True,timeout=60)
    old={k:os.environ.get(k) for k in settings}
    os.environ.update(settings)
    log=runroot/f"vllm-{time.time_ns()}.log"
    proc=None
    try:
        with log.open("wb") as f:
            proc=subprocess.Popen(cmd,env=env,stdout=f,stderr=subprocess.STDOUT,
                                  start_new_session=True,pass_fds=(lockfile.fileno(),))
            deadline=time.monotonic()+900
            while True:
                need(not STOP.is_set(),"Stopped before model startup")
                need(proc.poll() is None,f"vLLM stopped during startup: {log}")
                try:
                    if model in {m["id"] for m in suite.local_http(settings["VLLM_BASE_URL"]+"/v1/models",timeout=5)["data"]}:
                        break
                except (OSError,ValueError,KeyError): pass
                need(time.monotonic()<deadline,f"vLLM startup timeout: {log}")
                STOP.wait(5)
            print(f"Model ready: {model}",flush=True)
            yield proc
    finally:
        try:
            if proc is not None:
                if proc.poll() is None:
                    with contextlib.suppress(ProcessLookupError): os.killpg(proc.pid,signal.SIGTERM)
                    try: proc.wait(timeout=30)
                    except subprocess.TimeoutExpired:
                        with contextlib.suppress(ProcessLookupError): os.killpg(proc.pid,signal.SIGKILL)
                        proc.wait()
                # The parent may exit before its listening socket is released.
                # Do not start another model until this port can listen again.
                wait_port_released(port)
        finally:
            for k,v in old.items():
                if v is None: os.environ.pop(k,None)
                else: os.environ[k]=v

# Input identity and Excel publication
HEADERS = ("Worksheet", "Tool", "Model", "Syntactic", "Semantic", "Timeout (s)",
           "Run", "Benchmarks", "Processed", "Status", "Result folder", "Input SHA256", "Mode", "Demo path")

def sha(path):
    h=hashlib.sha256()
    with path.open("rb") as fp:
        for data in iter(lambda:fp.read(1024*1024),b""): h.update(data)
    return h.hexdigest()

def fingerprint(root):
    need(root.is_dir() and not root.is_symlink(),f"Missing/invalid input folder: {root}")
    found={}
    for base, dirs, files in os.walk(root,followlinks=False):
        dirs[:]=sorted(d for d in dirs if d not in ("generated","__pycache__",".git"))
        for d in dirs: need(not (Path(base)/d).is_symlink(),"Input directory symlinks are not supported")
        for name in sorted(files):
            if name==".DS_Store" or name.startswith("._"): continue
            p=Path(base)/name
            need(p.is_file() and not p.is_symlink(),f"Not a regular input file: {p}")
            found[p.relative_to(root).as_posix()]=sha(p)
    return found

def ignore(_p,names):
    return [n for n in names if n in ("generated","__pycache__",".git",".DS_Store") or n.startswith("._")]

def index_visibility(wb):
    """Hide the internal index when Excel has another visible worksheet."""
    if "Experiment_Index" not in wb.sheetnames:return False
    ws=wb["Experiment_Index"]
    visible=[sh for sh in wb.worksheets if sh!=ws and sh.sheet_state=="visible"]
    desired="hidden" if visible else "visible"
    changed=ws.sheet_state!=desired
    ws.sheet_state=desired
    if visible and (wb.active is None or wb.active.sheet_state!="visible"):
        wb.active=wb.index(visible[0]);changed=True
    elif not visible:
        wb.active=wb.index(ws)
    return changed

def save_wb(wb,path):
    index_visibility(wb)
    fd,name=tempfile.mkstemp(prefix=".excel-",suffix=".xlsx",dir=path.parent); os.close(fd)
    try:
        wb.save(name)
        with open(name,"rb") as f: os.fsync(f.fileno())
        os.replace(name,path)
    finally:
        Path(name).unlink(missing_ok=True)
        wb.close()

def book(path):
    if path.exists(): return load_workbook(path)
    wb=Workbook(); wb.active.title="Experiment_Index"; return wb

def update_index(wb,t,manifest,processed,status,folder):
    name=t["sheet"]
    ws=wb["Experiment_Index"] if "Experiment_Index" in wb.sheetnames else wb.create_sheet("Experiment_Index",0)
    if ws.cell(1,1).value is None:
        for i,h in enumerate(HEADERS,1):
            c=ws.cell(1,i,h); c.font=Font(bold=True,color="FFFFFF");c.fill=PatternFill("solid",fgColor="1F4E78")
        ws.freeze_panes="A2"
    need(tuple(c.value for c in ws[1])==HEADERS,"Unexpected Experiment_Index schema; preserve old workbook separately")
    rows=[i for i in range(2,ws.max_row+1) if ws.cell(i,1).value==name]
    need(len(rows)<=1,"Duplicate experiment index row")
    idx=rows[0] if rows else ws.max_row+1
    s=manifest["settings"]
    values=(name,t["tool"],t["model"],s.get("syntactic"),s.get("semantic"),s["timeout"],t["run"],
            len(manifest["benchmarks"]),processed,status,str(folder),manifest["input_sha256"],manifest["mode"],manifest.get("demo_path"))
    if rows:
        for i in (2,3,4,5,6,7,8,11,12,13,14): need(ws.cell(idx,i).value==values[i-1],"Experiment index identity changed")
    for i,v in enumerate(values,1): ws.cell(idx,i).value=v
    for col,w in {"A":34,"B":18,"C":30,"D":14,"E":14,"F":15,"G":10,"H":16,"I":16,"J":16,"K":80,"L":68,"M":12,"N":80}.items():
        ws.column_dimensions[col].width=w
    ws.auto_filter.ref=ws.dimensions

def rows(path,sheet,kind):
    if not path.exists(): return {}
    wb=load_workbook(path,read_only=True)
    try:
        if sheet not in wb.sheetnames: return {}
        data=wb[sheet].values
        header=next(data,())
        if kind=="nexus":
            need(len(header)>=8 and header[0]=="Program_Path" and header[7]=="Program_FinalVerdict","Unexpected Nexus worksheet columns")
            answer={}
            for row in data:
                if not row[0]: continue
                need(row[0] not in answer and row[7] in ("terminating","non-terminating","unknown","timeout","error"),"Invalid/duplicate Nexus row")
                answer[row[0]]=row[7]
        else:
            need(tuple(header[:3])==("Program","Output","Runtime (ms)"),"Unexpected baseline worksheet columns")
            answer={}
            for row in data:
                if not row[0]: continue
                need(row[0] not in answer,"Duplicate baseline row")
                answer[row[0]]=(row[1],row[2])
        return answer
    finally: wb.close()

def expected(root,kind,records):
    if kind=="nexus": return {str((root/"benchmarks"/rel).resolve()):r["verdict"] for rel,r in records.items()}
    return {rel:(r["verdict"],r["runtime_ms"]) for rel,r in records.items()}

def append_baseline(path,sheet,rel,record):
    wb=book(path)
    if sheet not in wb.sheetnames:
        ws=wb.create_sheet(sheet);ws.append(["Program","Output","Runtime (ms)"]);ws.freeze_panes="A2"
        for c in ws[1]: c.font=Font(bold=True,color="FFFFFF");c.fill=PatternFill("solid",fgColor="1F4E78")
        for c,w in (("A",70),("B",35),("C",18)): ws.column_dimensions[c].width=w
    ws=wb[sheet]
    ws.append([rel,record["verdict"],record["runtime_ms"]])
    save_wb(wb,path)


def index_rows(wb):
    need("Experiment_Index" in wb.sheetnames,"Workbook has no experiment index")
    ws=wb["Experiment_Index"]
    if ws.cell(1,1).value is None:return []
    need(tuple(c.value for c in ws[1])==HEADERS,"Unexpected experiment index schema")
    rows=[row for row in list(ws.values)[1:] if row[0]]
    need(len({row[0].casefold() for row in rows})==len(rows),"Duplicate index sheets")
    return rows

def remove_sheets(wb,names):
    rows=index_rows(wb)
    ws=wb["Experiment_Index"]
    for i in range(ws.max_row,1,-1):
        if ws.cell(i,1).value in names:ws.delete_rows(i)
    for name in names:
        if name in wb.sheetnames:wb.remove(wb[name])
    if ws.cell(1,1).value is not None:ws.auto_filter.ref=ws.dimensions

def merge_sheet(path,staged,t,m,count,folder):
    """Replay only the interrupted run's sheet, preserving newer unrelated sheets."""
    dest=book(path); src=book(staged); name=t["sheet"]
    try:
        source=src[name]
        if name in dest.sheetnames:dest.remove(dest[name])
        target=dest.create_sheet(name)
        for row in source.iter_rows():
            for c in row:
                q=target.cell(c.row,c.column,c.value)
                if c.has_style:
                    for attr in ("font","fill","border","alignment","protection","number_format"):
                        setattr(q,attr,copy(getattr(c,attr)))
                if c.hyperlink:q.hyperlink=copy(c.hyperlink)
                if c.comment:q.comment=copy(c.comment)
        for key,dim in source.column_dimensions.items():target.column_dimensions[key].width=dim.width
        for key,dim in source.row_dimensions.items():target.row_dimensions[key].height=dim.height
        for rng in source.merged_cells.ranges:target.merge_cells(str(rng))
        target.freeze_panes=source.freeze_panes
        target.auto_filter.ref=source.auto_filter.ref
        update_index(dest,t,m,count,"COMPLETE" if count==len(m["benchmarks"]) else "RUNNING",folder)
        save_wb(dest,path)
    finally:
        src.close();dest.close()

# Nexus commercial usage estimates
NEXUS_PRICES = {"gpt-6.3-astra": (8, .40, 40), "gpt-6.2-sol": (2, .10, 10), "gpt-6.1-terra": (1, .05, 5)}

def usage_summary(r,model):
    inrate,cacherate,outrate=NEXUS_PRICES[model]
    low=high=0.; inp=output=cached=unreported=events=0
    p=r/"usage.jsonl"
    if p.exists():
        for line in p.read_text(encoding="utf-8",errors="replace").splitlines():
            try:
                e=json.loads(line)
                u=e.get("usage")
                if not isinstance(u,dict):
                    unreported+=1; continue
                i=int(u["input_tokens"]); o=int(u["output_tokens"])
                c=int((u.get("input_tokens_details") or {}).get("cached_tokens",0))
                need(0<=c<=i and o>=0,"Invalid usage")
                mult=2 if i>272000 else 1
                outmult=1.5 if i>272000 else 1
                low+=((i-c)*inrate*mult+c*cacherate*mult+o*outrate*outmult)/1e6
                high+=((i-c)*inrate*mult*1.25+c*cacherate*mult+o*outrate*outmult)/1e6
                inp+=i;output+=o;cached+=c;events+=1
            except (ValueError,KeyError,TypeError,RuntimeError):
                unreported+=1
    return {"reported_requests":events,"input_tokens":inp,"cached_tokens":cached,
            "output_tokens":output,"estimated_cost_before_cache_writes_usd":round(low,4),
            "estimated_cost_if_all_uncached_written_usd":round(high,4),
            "events_without_usage_or_partial_log":unreported}

# CLI, run selection and checkpoint transactions
TAGS={"Athena":"coar:svcomp","MuVal":"coar:svcomp","UAutomizer":"uautomizer:latest","AProVE":"aprove:latest",
      "CPAchecker":"cpachecker:latest","2LS":"2ls:latest","PROTON":"proton:latest","RAINFALL":"nexus-rainfall:local","Loopy":"nexus-loopy:local"}
ALIASES={"gpt-6.3-astra":"gpt63","gpt-6.2-sol":"gpt62","gpt-6.1-terra":"gpt61",
         "gpt-oss-120b":"oss120b","gpt-oss-20b":"oss20b","qwen3-8b":"qwen8b","qwen3-32b":"qwen32b",
         "codellama-7b-instruct":"codell7b","llama-3.3-70b-instruct":"llama70b"}

def num(s,low=0,high=999999):
    if not re.fullmatch(r"0|[1-9][0-9]*",s) or not low<=int(s)<=high:
        raise argparse.ArgumentTypeError(f"Expected integer {low}..{high}")
    return int(s)

def dollars(s):
    try: v=float(s)
    except ValueError: v=0
    if not math.isfinite(v) or v<=0: raise argparse.ArgumentTypeError("Budget must be positive USD")
    return v

def expand(kind,specs):
    tasks=[]
    def add(tool,model,count):
        n=num(count,1,9999)
        need(len(tasks)+n<=9999,"A command may contain at most 9999 runs")
        tasks.extend({"tool":tool,"model":model} for _ in range(n))
    for spec in specs:
        p=spec.split(":")
        need("all" not in p, "Execution requires explicit tool/model names and run counts; all is installation-only")
        if kind=="nexus":
            need(len(p)==2 and p[0] in LOCAL+PAID,"Use MODEL:COUNT for each selected model")
            add("Nexus",p[0],p[1])
        elif p[0] in LLM_TOOLS:
            need(len(p)==3 and p[1] in LOCAL+PAID,"Use TOOL:MODEL:COUNT for RAINFALL/Loopy")
            add(p[0],p[1],p[2])
        else:
            need(len(p)==2 and p[0] in LEGACY,"Use TOOL:COUNT for a non-LLM baseline")
            add(p[0],"no-llm",p[1])
    return tasks

def parse(argv):
    p=argparse.ArgumentParser(description="All model/tool repetitions execute serially.")
    p.add_argument("kind",choices=("nexus","baselines"))
    selector=p.add_mutually_exclusive_group()
    selector.add_argument("--models",nargs="+",metavar="MODEL:COUNT",help="Explicit model IDs and run counts (MODEL:COUNT)")
    selector.add_argument("--tools",nargs="+",metavar="TOOL[:MODEL]:COUNT",help="Explicit tools and run counts; include model for RAINFALL/Loopy")
    p.add_argument("--syntactic-refinements",type=lambda s:num(s,0,2147483647))
    p.add_argument("--semantic-refinements",type=lambda s:num(s,0,2147483647))
    p.add_argument("--timeout",type=lambda s:num(s,1,86400),help="Per benchmark, seconds")
    mode=p.add_mutually_exclusive_group(required=True)
    mode.add_argument("--full",action="store_true",help="All .c files under benchmarks/")
    mode.add_argument("--demo",metavar="PATH",help="Run only this C program, in separate demo_results/")
    p.add_argument("--budget",type=dollars,help="Optional cumulative estimated USD limit for selected runs")
    action=p.add_mutually_exclusive_group(required=True)
    action.add_argument("--resume",action="store_true",help="Reuse completed selected runs and continue incomplete ones")
    action.add_argument("--status",action="store_true",help="Show saved queue progress and current benchmark (no inference)")
    action.add_argument("--overwrite",action="store_true",help="Delete and rerun only selected run numbers/configurations")
    a=p.parse_args(argv)
    a.mode="full" if a.full else "demo"
    if a.status:
        if any(x is not None for x in (a.models,a.tools,a.syntactic_refinements,a.semantic_refinements,a.timeout,a.budget)):
            p.error("Monitoring uses the latest selection; supply only the mode")
        return a,None,None
    if a.timeout is None: p.error("--timeout is required")
    if a.kind=="nexus":
        if not a.models or a.syntactic_refinements is None or a.semantic_refinements is None:
            p.error("Specify --models, --syntactic-refinements, --semantic-refinements and --timeout")
        settings={"syntactic":a.syntactic_refinements,"semantic":a.semantic_refinements,"timeout":a.timeout}
    else:
        if not a.tools or a.syntactic_refinements is not None or a.semantic_refinements is not None:
            p.error("Specify --tools and --timeout; Nexus refinement settings are not baseline settings")
        settings={"timeout":a.timeout}
    try: tasks=expand(a.kind,a.models or a.tools)
    except (RuntimeError,argparse.ArgumentTypeError) as e: p.error(str(e))
    if a.budget is not None and not any(t["model"] in PAID for t in tasks): p.error("--budget is only for paid API models")
    return a,tasks,settings

def settings_name(s):
    return f"{s['syntactic']}_{s['semantic']}_{s['timeout']}" if "syntactic" in s else str(s["timeout"])

def locations(kind,mode):
    base=PROJECT/(mode+"_results")
    name="results_Nexus" if kind=="nexus" else "results_baselines"
    return base/name,base/(name+".xlsx"),base/("."+name+"_queue.json")

def run_parent(base,t,s):
    if t["tool"]=="Nexus":
        p=base/t["model"]/settings_name(s)
    elif t["model"]=="no-llm":
        p=base/t["tool"]/settings_name(s)
    else:
        p=base/t["tool"]/t["model"]/settings_name(s)
    return p/("Demo_"+t["demo_id"]) if t.get("demo_id") else p

def legacy_run_parent(base,t,s):
    p=base/t["tool"]/t["model"]/settings_name(s)
    return p/("Demo_"+t["demo_id"]) if t.get("demo_id") else p

def root_candidates(base,t,s):
    end=f"Run{t['run']}"
    return tuple(dict.fromkeys((run_parent(base,t,s)/end,legacy_run_parent(base,t,s)/end)))

def root_for(base,t,s):
    candidates=root_candidates(base,t,s)
    existing=[r for r in candidates if r.exists() or r.is_symlink()]
    need(len(existing)<=1,"Both old and new result paths exist for the same run; preserve one before continuing")
    return existing[0] if existing else candidates[0]

def title(t): return f"{t['tool']} {t['model']} Run{t['run']}"

def sheet_name(t,s,used):
    # All ordinary worksheet names use the same model aliases, even when the
    # full model ID could fit. Preserve settings and run number whenever possible.
    short=ALIASES.get(t["model"],t["model"])
    prefix=short if t["tool"]=="Nexus" else t["tool"] if t["model"]=="no-llm" else t["tool"]+"_"+short
    stem=prefix+"_"+settings_name(s)
    run=f"_Run{t['run']}"
    demo=t.get("demo_id")
    def choose(name):
        if len(name)<=31 and name.casefold() not in used:
            used.add(name.casefold())
            return name
        return None
    if demo:
        width=min(6,31-len(stem)-len(run)-2)
        if width>=3:
            if name:=choose(stem+"_D"+demo[:width]+run):return name
            # Resolve short-demo-ID collisions without changing the full folder ID.
            for i in range(1,4097):
                code=hashlib.sha256(f"{demo}:{i}".encode()).hexdigest()[:width]
                if name:=choose(stem+"_D"+code+run):return name
    else:
        if name:=choose(stem+run):return name
        # A rare collision can occur with a worksheet from an older release.
        width=min(6,31-len(stem)-len(run)-2)
        if width>=3:
            for i in range(1,4097):
                code=hashlib.sha256(f"{prefix}:{settings_name(s)}:{i}".encode()).hexdigest()[:width]
                if name:=choose(stem+"_X"+code+run):return name
    # Very long numeric settings/run numbers cannot all fit in 31 characters.
    # Keep the model/tool prefix, run number and a stable unique digest; the
    # hidden index retains the complete settings, ID and path.
    marker="_D" if demo else "_X"
    width=min(12,31-len(prefix)-len(marker)-len(run))
    need(width>=3,"Cannot allocate unique Excel worksheet")
    for i in range(4097):
        code=digest({"tool":t["tool"],"model":t["model"],"settings":s,"demo":demo,"run":t["run"],"salt":i})[:width]
        if name:=choose(prefix+marker+code+run):return name
    raise RuntimeError("Cannot allocate unique Excel worksheet")

def safe_path(path):
    need(path.is_relative_to(PROJECT) and ".." not in path.parts,"Result path outside project")
    for p in (path,*path.parents):
        if p==PROJECT:break
        need(not p.is_symlink(),"Symlink in managed output: "+str(p))

def validate_run_path(base,root):
    safe_path(root)
    need(root.is_relative_to(base),"Result folder outside result family")
    parts=list(root.relative_to(base).parts)
    need(bool(parts) and re.fullmatch(r"Run[1-9][0-9]*",parts.pop()),"Invalid run folder")
    if base.parent.name=="demo_results":
        need(bool(parts) and re.fullmatch(r"Demo_[0-9a-f]{24}",parts.pop()),"Invalid demo folder")
    need(bool(parts),"Missing settings folder")
    settings=parts.pop()
    if base.name=="results_Nexus":
        valid=parts in ([m] for m in LOCAL+PAID) or parts in (["Nexus",m] for m in LOCAL+PAID)
        need(valid and re.fullmatch(r"(0|[1-9][0-9]*)_(0|[1-9][0-9]*)_[1-9][0-9]*",settings),"Invalid Nexus result path")
    else:
        valid=(len(parts)==1 and parts[0] in LEGACY) or (
            len(parts)==2 and ((parts[0] in LEGACY and parts[1]=="no-llm") or
                               (parts[0] in LLM_TOOLS and parts[1] in LOCAL+PAID)))
        need(base.name=="results_baselines" and valid and re.fullmatch(r"[1-9][0-9]*",settings),"Invalid baseline result path")

def demo_id(inputs):
    if not inputs["demo"]:return None
    path=Path(inputs["demo"])
    key=path.relative_to(PROJECT).as_posix() if path.is_relative_to(PROJECT) else str(path)
    return digest({"demo":key})[:24]

def scope(t,s,mode):
    return (t["tool"],t["model"],settings_name(s),t["run"],t.get("demo_id"),mode)

def allocate(base,workbook,tasks,s,inputs,mode,overwrite=False):
    safe_path(base);safe_path(workbook)
    counts={};used=set();indexed={};owned={}
    if workbook.exists():
        wb=book(workbook)
        try:
            used={n.casefold() for n in wb.sheetnames}
            for row in index_rows(wb):
                folder=PROJECT/row[10];validate_run_path(base,folder)
                need(folder not in indexed and row[0] in wb.sheetnames,"Invalid experiment index")
                indexed[folder]=row
        finally:wb.close()
    patterns=("*/*/Run*/manifest.json","*/*/Demo_*/Run*/manifest.json",
              "*/*/*/Run*/manifest.json","*/*/*/Demo_*/Run*/manifest.json")
    for mp in sorted({mp for pattern in patterns for mp in base.glob(pattern)}):
        safe_path(mp);m=read(mp);t=m["task"];root=mp.parent
        validate_run_path(base,root)
        need(root==root_for(base,t,m["settings"]) and m["mode"]==mode,"Manifest path mismatch")
        name=t["sheet"].casefold()
        need(name not in owned,"Two run manifests share a sheet")
        if name in used:
            need(root in indexed and indexed[root][0]==t["sheet"],"Worksheet ownership mismatch")
        owned[name]=root;used.add(name)
    result=[]
    for t in tasks:
        q=dict(t)
        if (did:=demo_id(inputs)):q["demo_id"]=did
        p=run_parent(base,q,s);counts[p]=counts.get(p,0)+1;q["run"]=counts[p]
        root=root_for(base,q,s);validate_run_path(base,root)
        rows_for_run=[indexed[x] for x in root_candidates(base,q,s) if x in indexed]
        need(len(rows_for_run)<=1,"Both old and new paths are indexed for the same run")
        row=rows_for_run[0] if rows_for_run else None
        if row and root.exists():
            need(PROJECT/row[10]==root,"Workbook/result folder ownership mismatch")
        if root.exists():
            need(root.is_dir() and (root/"manifest.json").is_file(),"Unmanaged result folder; move it aside: "+str(root))
            old=read(root/"manifest.json")
            need(scope(old["task"],old["settings"],old["mode"])==scope(q,s,mode),"Existing folder identity mismatch")
            q["sheet"]=old["task"]["sheet"]
            need(row is None or row[0]==q["sheet"],"Existing workbook ownership mismatch")
        elif row:
            need(overwrite,"Result folder missing; restore backup or explicitly overwrite: "+str(root))
            q["sheet"]=row[0]
        else:q["sheet"]=sheet_name(q,s,used)
        if row:
            need(tuple(row[1:7])==(q["tool"],q["model"],s.get("syntactic"),s.get("semantic"),s["timeout"],q["run"]) and row[12]==mode,"Selected worksheet identity mismatch")
        result.append(q)
    return result

def reset_journal(wb):return wb.parent/("."+wb.stem+"_overwrite.json")

def finish_reset(base,wb):
    p=reset_journal(wb);safe_path(p)
    if not p.exists():return
    items=read(p)["targets"];mapping={}
    for item in items:
        root=PROJECT/item["folder"];validate_run_path(base,root)
        need(item["sheet"].casefold()!="experiment_index" and item["sheet"] not in mapping and root not in mapping.values(),"Invalid overwrite target")
        mapping[item["sheet"]]=root
    if wb.exists():
        opened=book(wb)
        try:
            by_name={row[0]:row for row in index_rows(opened)}
            for name,root in mapping.items():
                if name in opened.sheetnames or name in by_name:
                    need(name in by_name and PROJECT/by_name[name][10]==root,"Cannot reset unowned worksheet")
            remove_sheets(opened,set(mapping));save_wb(opened,wb)
        finally:opened.close()
    for root in mapping.values():
        if root.exists():shutil.rmtree(root)
    p.unlink()

def reset_selected(base,wb,tasks,s):
    indexed={}
    if wb.exists():
        opened=book(wb)
        try:indexed={row[0]:PROJECT/row[10] for row in index_rows(opened)}
        finally:opened.close()
    items=[]
    for t in tasks:
        root=indexed.get(t["sheet"],root_for(base,t,s))
        need(root in root_candidates(base,t,s),"Unexpected indexed overwrite target")
        validate_run_path(base,root)
        items.append({"folder":str(root.relative_to(PROJECT)),"sheet":t["sheet"]})
    wb.parent.mkdir(parents=True,exist_ok=True)
    write(reset_journal(wb),{"targets":items})
    finish_reset(base,wb)

def digest(obj): return hashlib.sha256(json.dumps(obj,sort_keys=True).encode()).hexdigest()

def inputs_for(a):
    bench=PROJECT/"benchmarks"
    if a.full:
        source=bench; inventory=fingerprint(source); chosen=sorted(rel for rel in inventory if rel.endswith(".c"))
        demo=None
    else:
        raw=Path(a.demo).expanduser()
        raw=raw if raw.is_absolute() else Path.cwd()/raw
        need(raw.is_file() and not raw.is_symlink() and raw.suffix==".c","--demo needs a regular .c file")
        path=raw.resolve()
        if path.is_relative_to(bench.resolve()) and bench.is_dir():
            source=bench; inventory=fingerprint(bench); chosen=[path.relative_to(bench.resolve()).as_posix()]
        else:
            source=path.parent; inventory={path.name:sha(path)};chosen=[path.name]
        demo=str(path)
    need(bool(chosen),"No .c benchmarks selected")
    for rel in chosen:
        need(rel in inventory and "generated" not in Path(rel).parts,
             "Generated or missing input: "+rel)
        need(not any(ch in rel for ch in ("\n","\r","'","\x00")), "Unsupported input filename: "+rel)
    return {"source":str(source.resolve()),"inventory":inventory,"benchmarks":chosen,"demo":demo}

def sources():
    paths=[PROJECT/"CMakeLists.txt",PROJECT/"candidate_grammar.txt"]
    for part in ("src","include"):
        paths.extend(p for p in (PROJECT/part).rglob("*") if p.suffix in (".h",".hpp",".cpp",".c") and p.is_file())
    return {p.relative_to(PROJECT).as_posix():sha(p) for p in sorted(paths)}

def executable():
    return PROJECT/"cmake-build/Nexus"

def build_receipt():
    p=executable()
    need(p.is_file() and os.access(p,os.X_OK),"Native build missing")
    write(p.parent/"serial_build.json",{"source_sha256":sources(),"binary_sha256":sha(p)})
    print("Native build recorded (no API calls).")

def identity(tasks):
    data={"scripts":{p.relative_to(PROJECT).as_posix():sha(p) for p in
          [PROJECT/"runner.py",PROJECT/"run_Nexus.sh",PROJECT/"run_baselines.sh",PROJECT/"baselines/common/run_suite.py"]}}
    if any(t["tool"]=="Nexus" for t in tasks):
        p=executable();receipt=p.parent/"serial_build.json"
        need(p.is_file() and receipt.is_file() and os.access(p,os.X_OK),"Run install_Nexus.sh first")
        data["native"]={"source_sha256":sources(),"binary_sha256":sha(p)}
        need(read(receipt)==data["native"],"Nexus source/binary changed; reinstall before starting a new queue")
        venv=PROJECT/".venv/bin/python"
        subprocess.run([str(venv),"-c","import z3"],check=True,timeout=30)
    data["environment"]={k:os.environ.get(k) for k in INFERENCE_ENV+("ATHENA_CONFIGURATION",)}
    data["images"]={}
    for tool in sorted({t["tool"] for t in tasks if t["tool"]!="Nexus"}):
        info=json.loads(subprocess.check_output(["docker","image","inspect",TAGS[tool]],text=True,timeout=30))[0]
        need((info["Os"],info["Architecture"])==("linux","amd64"),"Expected linux/amd64 image for "+tool)
        data["images"][tool]=info["Id"]
    if any(t["tool"] in LLM_TOOLS for t in tasks):
        for p in [PROJECT/"baselines/common/local_llm.py",PROJECT/"baselines/common/run_suite.py",
                  *[PROJECT/"baselines"/tool/"local_entry.py" for tool in LLM_TOOLS]]:
            data["scripts"][p.relative_to(PROJECT).as_posix()]=sha(p)
    data["models"]={}
    for tool,model in sorted({(t["tool"],t["model"]) for t in tasks if t["model"] in LOCAL}):
        cmd,env,_,_=local_options(PROJECT,model,tool=="Nexus")
        cfg={}
        for name in ("config.json","generation_config.json","tokenizer_config.json","tokenizer.json","model.safetensors.index.json"):
            p=PROJECT/"models"/model/name
            if p.is_file():cfg[name]=sha(p)
        data["models"][tool+"/"+model]={"command":cmd,"env":env,"configs":cfg}
    return data

def input_manifest(a,tasks,s):
    source=inputs_for(a)
    identities={}
    for t in tasks:
        key=t["tool"]+"/"+t["model"]
        if key not in identities:identities[key]=identity([t])
    return {"inputs":source,"settings":s,"mode":a.mode,"kind":a.kind,"identities":identities}

def manifest(d,t):
    info=d["meta"]
    return {"task":t,"settings":info["settings"],"mode":info["mode"],"benchmarks":info["inputs"]["benchmarks"],
            "input_sha256":digest(info["inputs"]),"identity_sha256":digest(info["identities"][t["tool"]+"/"+t["model"]]),"inputs":info["inputs"]["inventory"],"demo_path":info["inputs"]["demo"]}

def checked_manifest(root,d,t):
    """Accept only the current identity or an exact known compatible predecessor identity."""
    m=manifest(d,t)
    if not root.exists():
        return m
    old=read(root/"manifest.json")
    if old==m:
        return m
    identity_now=d["meta"]["identities"][t["tool"]+"/"+t["model"]]
    scripts=identity_now.get("scripts",{})
    if "runner.py" in scripts:
        for predecessor in COMPATIBLE_RUNNER_SHA256:
            prior={**identity_now,"scripts":{**scripts,"runner.py":predecessor}}
            candidate={**m,"identity_sha256":digest(prior)}
            if old==candidate:
                return candidate
    raise RuntimeError("Selected run identity changed: "+str(root)+"; restore inputs/build or explicitly --overwrite")

def prepare(root,m,source):
    if root.exists():
        need(not root.is_symlink() and read(root/"manifest.json")==m,"Existing run has different inputs/build/settings; restore them or explicitly --overwrite")
        need((root/"state.json").is_file(),"Run state missing")
        return
    root.parent.mkdir(parents=True,exist_ok=True)
    stage=Path(tempfile.mkdtemp(prefix=".prepare-",dir=root.parent))
    try:
        dest=stage/"benchmarks"
        for rel,h in m["inputs"].items():
            p=Path(source)/rel; need(sha(p)==h,"Input changed: "+rel)
            q=dest/rel;q.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(p,q)
        need(fingerprint(dest)==m["inputs"],"Input copy mismatch")
        (stage/"logs").mkdir();(stage/"artifacts").mkdir()
        write(stage/"manifest.json",m);write(stage/"state.json",{"records":{}})
        stage.rename(root)
    finally:
        if stage.exists():shutil.rmtree(stage)

def verify(root,wb,t,kind,m,state):
    rec=state["records"]
    need(set(rec)<=set(m["benchmarks"]),"Unknown checkpoint input")
    need(rows(wb,t["sheet"],kind)==expected(root,kind,rec),"Shared workbook/checkpoint mismatch")
    for rel,r in rec.items():
        need((root/r["log"]).is_file(),"Missing committed log: "+rel)
        if r.get("artifact"): need((root/r["artifact"]).is_dir(),"Missing artifact: "+rel)

def update_ready(root,wb,t,kind,m,state):
    """Replay a completed transaction, or leave an unfinished attempt for explicit retry."""
    pending=root/".pending"; ready=pending/"ready.json"
    if not pending.exists():return
    if ready.is_file():
        info=read(ready);rel=info["program"];rec=info["record"]
        revised={**state["records"],rel:rec}
        if (pending/"next.xlsx").exists():
            need(rows(pending/"next.xlsx",t["sheet"],kind)==expected(root,kind,revised),"Invalid staged workbook")
            before=read(pending/"info.json")["base_workbook_sha256"]
            now=sha(wb) if wb.exists() else None
            if now==before:os.replace(pending/"next.xlsx",wb)
            elif rows(wb,t["sheet"],kind)!=expected(root,kind,revised):
                need(rows(wb,t["sheet"],kind)==expected(root,kind,state["records"]),"Cannot replay: selected worksheet changed")
                merge_sheet(wb,pending/"next.xlsx",t,m,len(revised),root.relative_to(PROJECT))
        need(rows(wb,t["sheet"],kind)==expected(root,kind,revised),"Published transaction mismatch")
        state["records"]=revised;write(root/"state.json",state)
        shutil.rmtree(pending)
    else:
        # No ready marker: public workbook was not modified. Retain all failed attempts/logs.
        verify(root,wb,t,kind,m,state)
        preserved=root/"artifacts"/("interrupted-"+str(time.time_ns()))
        pending.rename(preserved)
        print("Retained interrupted attempt; benchmark can be retried (may already have been billed).",flush=True)

def start_pending(root,workbook,rel):
    pending=root/".pending";pending.mkdir()
    write(pending/"info.json",{"program":rel,"base_workbook_sha256":sha(workbook) if workbook.exists() else None})
    if workbook.exists():shutil.copy2(workbook,pending/"next.xlsx")
    return pending

def publish(root,workbook,t,kind,m,state,rel,rec,pending):
    revised={**state["records"],rel:rec}; nextbook=pending/"next.xlsx"
    need(rows(nextbook,t["sheet"],kind)==expected(root,kind,revised),"Unexpected staged workbook rows")
    wb=book(nextbook)
    update_index(wb,t,m,len(revised),"COMPLETE" if len(revised)==len(m["benchmarks"]) else "RUNNING",root.relative_to(PROJECT))
    save_wb(wb,nextbook)
    write(pending/"ready.json",{"program":rel,"record":rec})
    update_ready(root,workbook,t,kind,m,state)

def child(cmd,env,log,cwd,lockfile,timeout=None):
    with log.open("wb") as fp:
        proc=subprocess.Popen(cmd,env=env,cwd=cwd,stdout=fp,stderr=subprocess.STDOUT,start_new_session=True,pass_fds=(lockfile.fileno(),))
        try:return proc.wait(timeout=timeout)
        except BaseException:
            with contextlib.suppress(ProcessLookupError):os.killpg(proc.pid,signal.SIGTERM)
            try:proc.wait(timeout=10)
            except subprocess.TimeoutExpired:
                with contextlib.suppress(ProcessLookupError):os.killpg(proc.pid,signal.SIGKILL)
                proc.wait()
            raise

def run_native(root,t,m,rel,pending,lockfile):
    source=root/"benchmarks"/rel
    # Keep each program's generated evidence even when several inputs share a parent.
    generated=source.parent/"generated"
    if generated.exists():generated.rename(root/"artifacts"/("previous-generated-"+uuid.uuid4().hex))
    stamp=hashlib.sha256(rel.encode()).hexdigest()[:16]+"-"+str(time.time_ns())
    log=root/"logs"/(stamp+".log"); env=dict(os.environ)
    for k in ("NEXUS_OPENAI_PILOT","NEXUS_OPENAI_USAGE_LOG","NEXUS_OPENAI_PROGRAM"):env.pop(k,None)
    if t["model"] in PAID:
        env.pop("VLLM_BASE_URL",None)
        env.update(NEXUS_OPENAI_USAGE_LOG=str(root/"usage.jsonl"),NEXUS_OPENAI_PROGRAM=rel)
    else:env.pop("OPENAI_API_KEY",None)
    s=m["settings"]
    cmd=[str(executable()),str(source),"llm-model="+t["model"],f"max-syntactic-refinements={s['syntactic']}",
         f"max-semantic-refinements={s['semantic']}",f"timeout={s['timeout']}",f"run-id={t['run']}",
         "results-workbook="+str(pending/"next.xlsx"),"worksheet="+t["sheet"]]
    rc=child(cmd,env,log,PROJECT,lockfile,s["timeout"]+120)
    text=log.read_text(errors="replace")
    need("NEXUS_OPENAI_API_FAILURE:" not in text,"API failed; no automatic retry. "+str(log))
    actual=rows(pending/"next.xlsx",t["sheet"],"nexus")
    verdict=actual.get(str(source.resolve()))
    need((rc==124 and verdict=="timeout") or (rc==1 and verdict=="error") or
         (rc==0 and verdict in ("terminating","non-terminating","unknown")),"Missing or inconsistent native verdict: "+str(log))
    artifact=None
    if generated.is_dir():
        # Preserve canonical generated output next to input, and a per-program copy.
        artifact="artifacts/"+stamp;shutil.copytree(generated,root/artifact)
    return {"verdict":verdict,"log":str(log.relative_to(root)),"artifact":artifact,"exit":rc,
            "runtime_ms":suite.parse_runtime(text)}

def run_classical(root,t,m,rel,lockfile,image):
    source=root/"benchmarks"/rel; job=root/"artifacts"/("classical-"+uuid.uuid4().hex);job.mkdir()
    # Copy sibling files for tools using relative includes, without generated artifacts.
    dest=job/"input";shutil.copytree(source.parent,dest,ignore=ignore)
    log=job/"output.log"; wrapper=job/"wrapper.log"; name="nexus-serial-"+t["tool"].lower()+"-"+uuid.uuid4().hex
    env=dict(os.environ);env.pop("OPENAI_API_KEY",None)
    cmd=["bash",str(PROJECT/"run_baselines.sh"),"--internal-classical",t["tool"],str(dest),source.name,str(m["settings"]["timeout"]),
         str(PROJECT/"baselines"),image,name,suite.OWNER,str(log)]
    try:rc=child(cmd,env,wrapper,PROJECT,lockfile,m["settings"]["timeout"]+120)
    finally:suite.cleanup(name,t["tool"])
    need(rc==0 and log.is_file(),"Classical tool infrastructure failed: "+str(wrapper))
    content=log.read_text(errors="replace");runtime=suite.parse_runtime(content)
    need(runtime is not None,"Missing runtime: "+str(log))
    return {"verdict":suite.parse_result(t["tool"],content),"runtime_ms":runtime,"log":str(log.relative_to(root)),"artifact":str(job.relative_to(root))}

def run_llm(root,t,m,rel,client,image,lockfile):
    job=root/"artifacts"/("llm-"+uuid.uuid4().hex)
    verdict,runtime,faults,_=suite.run_one(t["tool"],root/"benchmarks"/rel,rel,job,client,image,lockfile,timeout=m["settings"]["timeout"])
    need(not faults,"Baseline API/infrastructure failed: "+str(faults)+"; retained "+str(job))
    return {"verdict":verdict,"runtime_ms":runtime,"log":str((job/"stdout.log").relative_to(root)),"artifact":str(job.relative_to(root))}

def cost(root,t):
    if t["model"] not in PAID:return 0.
    if t["tool"]=="Nexus":
        u=usage_summary(root,t["model"])
        return u["estimated_cost_if_all_uncached_written_usd"]
    ledger=root/"usage.jsonl";events={}
    if ledger.exists():
        for line in ledger.read_text().splitlines():
            e=json.loads(line);events[e["call"]]=e["upper_usd"]
    return sum(events.values())

def spent(base,d,exclude=None):
    s=d["meta"]["settings"]
    return sum(cost(r,t) for t in d["tasks"] if (r:=root_for(base,t,s))!=exclude)

def left(base,d,exclude=None):
    if d["budget"] is None:return None
    for t in d["tasks"]:
        if t["tool"]=="Nexus" and t["model"] in PAID:
            r=root_for(base,t,d["meta"]["settings"])
            u=usage_summary(r,t["model"])
            need(not u["events_without_usage_or_partial_log"],"Unknown paid usage; inspect provider billing before continuing.")
    v=d["budget"]-spent(base,d,exclude)
    need(v>0,"Estimated budget reached; no new benchmark/requests started")
    return v

# Read-only status and per-selection diagnostic event history.
def controller_stamp(pid):
    try:
        fields=Path(f"/proc/{pid}/stat").read_text().rsplit(")",1)[1].split()
        if fields[0]=="Z":return None
        return Path("/proc/sys/kernel/random/boot_id").read_text().strip()+":"+fields[19]
    except (OSError,IndexError,ValueError):return None

def controller_alive(d):
    c=d.get("controller",{})
    if c.get("host")!=socket.gethostname() or not c.get("stamp"):return None
    return controller_stamp(c["pid"])==c["stamp"]

def event_path(base,d):
    name=d.get("event_log")
    need(isinstance(name,str) and re.fullmatch(r"\."+re.escape(base.name)+r"_events_[0-9a-f]{32}\.log",name) is not None,
         "Invalid execution event log")
    path=base.parent/name;safe_path(path);return path

def event(base,d,message):
    # Technical history is retained for diagnostics, independently of terminal presentation.
    if d.get("event_log"):
        try:
            with event_path(base,d).open("a",encoding="utf-8") as f:
                f.write(f"[{time.strftime('%H:%M:%S')}] {message}\n")
        except (OSError,RuntimeError):
            print("\nWARNING: unable to append execution event log",file=sys.stderr,flush=True)

def display_title(t):
    return f"{t['tool']} | {t['model']} | Run{t['run']}" if t["model"]!="no-llm" else f"{t['tool']} | Run{t['run']}"

def display_verdict(value):
    # Presentation only. Excel and committed records retain the original tool verdict.
    v=str(value).strip().lower()
    for name,values in (
        ("terminating",("terminating","yes","true")),
        ("non-terminating",("non-terminating","nonterminating","no","false","false(termination)","false(term)")),
        ("unknown",("unknown","maybe","inconclusive")),
        ("timeout",("timeout","timed out")),
        ("error",("error","internal-error","toolchain_error","failure")),
        ("unsupported",("unsupported",)),
    ):
        if v in values:return name
    return str(value)

VERDICT_ORDER=("terminating","non-terminating","unknown","timeout","error","unsupported")
def verdict_counts(state):
    counts=collections.Counter(display_verdict(r["verdict"]) for r in state["records"].values())
    return {k:counts[k] for k in VERDICT_ORDER if k!="unsupported" or counts[k]} | {
        k:n for k,n in sorted(counts.items()) if k not in VERDICT_ORDER}

def counts_text(state):
    return " | ".join(f"{k}: {v}" for k,v in verdict_counts(state).items())

def runtime_text(rec):
    value=rec.get("runtime_ms")
    if not isinstance(value,(int,float)) or not math.isfinite(value) or value<0:
        return "runtime: n/a"
    return f"runtime: {value/1000:.3f} s"

def elapsed_text(seconds):
    seconds=max(0,int(seconds))
    hours,rem=divmod(seconds,3600);minutes,seconds=divmod(rem,60)
    return f"{hours:02d}:{minutes:02d}:{seconds:02d}"

def settings_text(s):
    parts=[]
    if "syntactic" in s:parts.extend((f"Syntactic: {s['syntactic']}",f"Semantic: {s['semantic']}"))
    parts.append(f"Timeout: {s['timeout']} s")
    return " | ".join(parts)

def print_spend(base,d):
    if any(t["model"] in PAID for t in d["tasks"]):
        try:
            amount=spent(base,d);budget=d.get("budget")
            limit=f" / USD {budget:.2f}" if budget is not None else ""
            print(f"Estimated selected-run spend: USD {amount:.2f}{limit} (not invoice)",flush=True)
        except (OSError,ValueError,KeyError,RuntimeError) as exc:
            print(f"WARNING: spending estimate unavailable ({exc})",flush=True)

def print_run_summary(state,total,elapsed=None):
    n=len(state["records"]);counts=verdict_counts(state)
    definite=counts.get("terminating",0)+counts.get("non-terminating",0)
    print(f"Processed: {n}/{total} | Definite verdicts: {definite}/{total} ({definite/total:.1%})")
    print(counts_text(state))
    if elapsed is not None:print(f"Elapsed (this invocation): {elapsed_text(elapsed)}",flush=True)

def stage(base,wb,d,t,lockfile):
    kind=d["meta"]["kind"];root=root_for(base,t,d["meta"]["settings"])
    m=checked_manifest(root,d,t)
    prepare(root,m,d["meta"]["inputs"]["source"])
    state=read(root/"state.json")
    for rel,h in m["inputs"].items():
        need(sha(root/"benchmarks"/rel)==h,"Copied input changed: "+rel)
    update_ready(root,wb,t,kind,m,state)
    verify(root,wb,t,kind,m,state)
    if len(state["records"])==len(m["benchmarks"]):
        event(base,d,"SKIP: verified completed "+title(t))
        print("Already completed; verified and skipped.",flush=True)
        return
    need(not STOP.is_set(),"Paused, no new benchmark")
    left(base,d)
    if state["records"]:
        print(f"Resuming: {len(state['records'])}/{len(m['benchmarks'])} already committed",flush=True)
    model=t["model"];tool=t["tool"]
    if model in PAID:

        os.environ["OPENAI_API_KEY"]=suite.key_from_file()
        need(suite.http(os.environ["OPENAI_API_KEY"],"/models/"+model).get("id")==model,"API model unavailable")
    if model in LOCAL:print(f"Loading model: {model} ...",flush=True)
    cm=local_server(PROJECT,model,root,lockfile,kind=="nexus") if model in LOCAL else contextlib.nullcontext()
    image=d["meta"]["identities"][tool+"/"+model]["images"].get(tool)
    if image:
        need(json.loads(subprocess.check_output(["docker","image","inspect",TAGS[tool]],text=True,timeout=30))[0]["Id"]==image,"Docker image changed")
        need(not subprocess.check_output(["docker","ps","--filter","ancestor="+image,"--format","{{.Names}}"],text=True,timeout=30).strip(),
             "Other container using selected image; nothing stopped")
    with cm as server:
        client=None
        if tool in LLM_TOOLS:
            client=suite.Client(model,root/"usage.jsonl",left(base,d,root),key=os.environ["OPENAI_API_KEY"]) if model in PAID else suite.LocalClient(model,root/"local_usage.jsonl")
            client.check_model()
        for rel in m["benchmarks"]:
            if rel in state["records"]:continue
            need(not STOP.is_set(),"Paused, no new benchmark")
            left(base,d)
            if server is not None:need(server.poll() is None,"Local vLLM stopped")
            need(sha(root/"benchmarks"/rel)==m["inputs"][rel],"Copied source changed: "+rel)
            pending=start_pending(root,wb,rel)
            total=len(m["benchmarks"]);position=len(state["records"])+1
            entry=f"[{position:0{len(str(total))}d}/{total}] {rel}"
            interactive=sys.stdout.isatty()
            event(base,d,f"START {title(t)} {entry}")
            # Append completion to the same physical line in a TTY; no carriage-return
            # redraw is needed, so even long wrapped relative paths remain intact.
            print(entry+" ...",end=" " if interactive else " running\n",flush=True)
            try:
                if tool=="Nexus":rec=run_native(root,t,m,rel,pending,lockfile)
                elif tool in LLM_TOOLS:rec=run_llm(root,t,m,rel,client,image,lockfile)
                else:rec=run_classical(root,t,m,rel,lockfile,image)
                if kind=="baselines":append_baseline(pending/"next.xlsx",t["sheet"],rel,rec)
                publish(root,wb,t,kind,m,state,rel,rec,pending)
            except BaseException:
                print(("" if interactive else entry+" | ")+"not committed",flush=True)
                event(base,d,f"UNCOMMITTED {title(t)} {entry}")
                raise
            result=f"{display_verdict(rec['verdict'])} | {runtime_text(rec)}"
            print(("" if interactive else entry+" | ")+result,flush=True)
            event(base,d,f"DONE {title(t)} {entry}: {rec['verdict']} | {runtime_text(rec)}")
            # Retain the per-benchmark budget/usage checks, even though the
            # estimate is printed only at the run summary or in status.
            if d["budget"] is not None: spent(base,d)
    verify(root,wb,t,kind,m,state)
    need(len(state["records"])==len(m["benchmarks"]),"Incomplete stage")

def monitor_state(root):
    try:return read(root/"state.json")
    except FileNotFoundError:return {"records":{}}

def bar(n,total,width=20):
    filled=min(width,int(width*n/total)) if total else 0
    return f"[{'#'*filled}{'-'*(width-filled)}] {n}/{total} ({n/total:.1%})" if total else "[--------------------] 0/0"

def show_status(base,wb,d):
    s=d["meta"]["settings"];total=len(d["meta"]["inputs"]["benchmarks"])
    status=d["status"];alive=controller_alive(d)
    if status=="ACTIVE":
        status="RUNNING" if alive is True else "INTERRUPTED" if alive is False else "ACTIVE (liveness unverified)"
    states=[monitor_state(root_for(base,t,s)) for t in d["tasks"]]
    done=set(d["complete"])
    current=next((i for i in range(len(d["tasks"])) if i not in done),None)
    print(f"{'Nexus' if d['meta']['kind']=='nexus' else 'Baselines'} | {d['meta']['mode'].capitalize()} | {status}")
    print(settings_text(s))
    processed=sum(len(st["records"]) for st in states)
    print(f"Overall: {bar(processed,total*len(states))} | Verified runs: {len(done)}/{len(states)}")
    print()
    for i,(t,st) in enumerate(zip(d["tasks"],states)):
        n=len(st["records"])
        if i in done or n==total:label="COMPLETED" if i in done else "PROCESSED (not yet verified)"
        elif i==current:label=status if d["status"]=="ACTIVE" or n or status in ("PAUSED","FAILED","INTERRUPTED") else "PENDING"
        else:label="PENDING" if n==0 else "PARTIAL"
        print(f"{display_title(t)}  {bar(n,total)}  {label}")
        # Every run shows its own committed verdict counts, not the counts
        # from another run or from the most recent benchmark in the queue.
        print("  "+counts_text(st))
        if i==current:
            root=root_for(base,t,s)
            try:rel=read(root/".pending"/"info.json")["program"]
            except (FileNotFoundError,KeyError):rel=None
            if rel is not None and rel not in st["records"]:
                label="Current benchmark" if d["status"]=="ACTIVE" and alive is True else "Last started/uncommitted benchmark"
                print(f"  {label}: {rel}")
    print()
    if d.get("started_at") is not None:
        finish=d.get("finished_at",time.time()) if status=="RUNNING" or d.get("finished_at") is not None else None
        if finish is not None:print(f"Elapsed (this invocation): {elapsed_text(finish-d['started_at'])}")
    print("Results:",wb)
    print_spend(base,d)

def main(argv=None):
    argv=sys.argv[1:] if argv is None else argv
    if argv==["build-receipt"]:build_receipt();return 0
    a,tasks,s=parse(argv);base,wb,queue=locations(a.kind,a.mode)
    safe_path(base);safe_path(wb);safe_path(queue)
    if a.status:
        need(queue.is_file(),"No saved selection")
        d=read(queue)
        if a.demo:
            need(str(Path(a.demo).expanduser().resolve())==d["meta"]["inputs"]["demo"],"Latest demo selection used a different program")
        if reset_journal(wb).exists():print("WARNING: interrupted overwrite; check results before restarting.")
        show_status(base,wb,d)
        return 0
    for sig in (signal.SIGINT,signal.SIGTERM):signal.signal(sig,lambda *_:STOP.set())
    with lock(Path.home()/".nexus-unified-serial.lock") as lockfile,lock(PROJECT/".controller.lock"):
        finish_reset(base,wb)
        meta=input_manifest(a,tasks,s)
        tasks=allocate(base,wb,tasks,s,meta["inputs"],a.mode,a.overwrite)
        d={"meta":meta,"tasks":tasks,"budget":a.budget,"complete":[],"status":"ACTIVE"}
        if a.resume:
            for t in tasks:
                root=root_for(base,t,s)
                if root.exists():
                    checked_manifest(root,d,t)
        if a.overwrite:
            if any(t["model"] in PAID for t in tasks):

                os.environ["OPENAI_API_KEY"]=suite.key_from_file()
            need(not STOP.is_set(),"Paused before overwrite")
            reset_selected(base,wb,tasks,s)
            # Reallocate only after the old selected sheets/folders are gone.
            # New overwrite results use the compact layout and canonical aliases.
            tasks=allocate(base,wb,tasks,s,meta["inputs"],a.mode)
            d["tasks"]=tasks
        paid_runs=sum(t["model"] in PAID for t in tasks)
        if paid_runs:
            if d["budget"] is None:
                print(f"Paid API selection: {paid_runs} runs. No local dollar limit supplied; monitor provider billing.",flush=True)
            else:
                print(f"Paid API selection: {paid_runs} runs | estimated budget: USD {d['budget']:.2f} (not a hard cap)",flush=True)
        total=len(meta["inputs"]["benchmarks"])
        print(f"{'Nexus' if a.kind=='nexus' else 'Baselines'} | {a.mode.capitalize()} | {'Resume' if a.resume else 'Overwrite'}")
        print(settings_text(s))
        print(f"{total} benchmark{'s' if total!=1 else ''} per run | {len(tasks)} sequential runs",flush=True)
        base.mkdir(parents=True,exist_ok=True)
        d["controller"]={"host":socket.gethostname(),"pid":os.getpid(),"stamp":controller_stamp(os.getpid())}
        d["event_log"]="."+base.name+"_events_"+uuid.uuid4().hex+".log"
        event_path(base,d).touch(exist_ok=False)
        d["started_at"]=time.time()
        event(base,d,f"SELECTION: {len(tasks)} runs x {total} benchmarks; {a.mode}; {settings_text(s)}")
        write(queue,d)
        try:
            for i,t in enumerate(tasks):
                need(not STOP.is_set(),"Paused before next run")
                print(f"\n=== {display_title(t)} | Selection {i+1}/{len(tasks)} ===",flush=True)
                started=time.monotonic()
                event(base,d,f"RUN {i+1}/{len(tasks)}: {title(t)}")
                stage(base,wb,d,t,lockfile)
                d["complete"].append(i);write(queue,d)
                event(base,d,f"RUN COMPLETE {i+1}/{len(tasks)}: {title(t)}")
                print(f"Run{t['run']} completed.",flush=True)
                print_run_summary(monitor_state(root_for(base,t,s)),total,time.monotonic()-started)
                print_spend(base,d)
            # A selection made entirely of previously completed runs does not
            # publish new rows; still hide its old visible index if necessary.
            if wb.exists():
                opened=book(wb)
                try:
                    if index_visibility(opened):save_wb(opened,wb)
                finally:opened.close()
        except BaseException:
            # Do not mark interrupted/failed work as complete; preserve its checkpoint.
            d["status"]="PAUSED" if STOP.is_set() else "FAILED"
            d["finished_at"]=time.time()
            event(base,d,f"SELECTION {d['status']}")
            print(f"\n{d['status']}: results retained; resume explicitly.",flush=True)
            print(f"Execution log: {event_path(base,d)}",flush=True)
            with contextlib.suppress(OSError):write(queue,d)
            raise
        event(base,d,"SELECTION COMPLETE")
        d["status"]="COMPLETE";d["finished_at"]=time.time();write(queue,d)
        print(f"\nCompleted: {len(tasks)}/{len(tasks)} runs | {total*len(tasks)} benchmark results.")
        print(f"Elapsed (this invocation): {elapsed_text(d['finished_at']-d['started_at'])}")
        print("Results:",wb,flush=True)
    return 0

if __name__=="__main__":
    try:sys.exit(main())
    except (RuntimeError,OSError,ValueError,KeyError,subprocess.SubprocessError) as exc:
        print("STOP:",exc,flush=True);sys.exit(1)
