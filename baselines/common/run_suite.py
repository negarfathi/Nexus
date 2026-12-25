#!/usr/bin/env python3
"""Host-side baseline execution, API transports and verdict parsers.

The existing local_llm.py and each tool's local_entry.py run inside Docker.
This module remains on the host; it never gives the API key to a container.
"""
import contextlib
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import threading
import time
import urllib.error
import urllib.request
import uuid

PROJECT = Path(__file__).resolve().parents[2]

# Model transports
MODELS = {"gpt-6.1-terra": (1, 5), "gpt-6.2-sol": (2, 10), "gpt-6.3-astra": (8, 40)}
API = "https://api.openai.com/v1"

class APIError(RuntimeError): pass
class BudgetStop(APIError): pass
class LocalBenchmarkDeadline(APIError): pass

def key_from_file():
    env = os.environ.get("OPENAI_API_KEY", "").strip()
    if env:
        if any(c.isspace() for c in env): raise APIError("Invalid API key.")
        return env
    p = Path.home() / ".nexus-commercial-api-key"
    if p.is_symlink() or not p.is_file() or p.stat().st_mode & 0o077 or p.stat().st_uid != os.getuid():
        raise APIError("Set ~/.nexus-commercial-api-key to a regular private file (chmod 600).")
    key = p.read_text().strip()
    if not key or any(c.isspace() for c in key):
        raise APIError("Missing or invalid API key.")
    return key

def http(key, path, body=None, timeout=30):
    data = None if body is None else json.dumps(body).encode()
    req = urllib.request.Request(API + path, data, {"Authorization": "Bearer " + key, "Content-Type": "application/json"})
    try:
        # No custom endpoint, no automatic retries, retain normal TLS verification.
        with urllib.request.urlopen(req, timeout=timeout) as r:
            return json.load(r)
    except urllib.error.HTTPError as e:
        try:
            err = json.loads(e.read(16384)).get("error", {})
            safe = str(err.get("code") or err.get("type") or "unknown")
        except Exception:
            safe = "unknown"
        raise APIError(f"OpenAI HTTP {e.code} ({safe}) on {path}") from None
    except (OSError, ValueError) as e:
        raise APIError(f"OpenAI {type(e).__name__} on {path}; request may have been charged") from None

def upper_cost(model, i, o):
    ir, OR = MODELS[model]
    im, om = (2, 1.5) if i > 272000 else (1,1)
    # Conservatively treat all input as 30-min cache writes, even if cheaper in practice.
    return (i*ir*1.25*im + o*OR*om)/1e6

def append(path, record):
    with open(path, "a") as f:
        f.write(json.dumps(record, ensure_ascii=False) + "\n")
        f.flush()
        os.fsync(f.fileno())

def translate(payload, model):
    known = {"model", "messages", "temperature", "max_tokens", "reasoning_effort", "top_p",
             "frequency_penalty", "presence_penalty", "stop"}
    if not isinstance(payload,dict) or set(payload)-known or payload.get("model") != "gpt-oss-20b":
        raise APIError("Unexpected baseline request shape; review rather than change the prompt.")
    messages = payload.get("messages")
    if not isinstance(messages,list) or not messages:
        raise APIError("Missing message list")
    for m in messages:
        if not isinstance(m,dict) or set(m)-{"role","content"} or m.get("role") not in ("system","developer","assistant","user") or not isinstance(m.get("content"),str):
            raise APIError("Unexpected message type; original messages were not rewritten.")
    limit = int(payload["max_tokens"])
    if not 1 <= limit <= 128000:
        raise APIError("Unexpected output token limit")
    if payload.get("reasoning_effort") != "medium":
        raise APIError("Unexpected baseline reasoning setting")
    return {"model":model, "input":messages, "reasoning":{"effort":"medium"}, "max_output_tokens":limit, "store":False, "service_tier":"default"}

def final_text(response, stops):
    parts = []
    for item in response.get("output", []):
        if item.get("type") != "message": continue
        for c in item.get("content", []):
            if c.get("type") == "output_text": parts.append(c["text"])
            elif c.get("type") == "refusal": raise APIError("Model returned a refusal, not candidate text.")
    content = "".join(parts) if parts else None
    # Responses has no stop parameter for these reasoning configurations.
    # Apply the original requested stop string(s) to final text, not to reasoning.
    if isinstance(stops,str): stops = [stops]
    if stops and content is not None:
        if not isinstance(stops,list) or any(not isinstance(s,str) or not s for s in stops):
            raise APIError("Unsupported stop value")
        indexes=[content.find(s) for s in stops if s in content]
        if indexes: content=content[:min(indexes)]
    return content

class Client:
    def __init__(self, model, ledger, budget, key=None):
        self.model=model; self.ledger=Path(ledger); self.budget=float("inf") if budget is None else float(budget)
        self.key=key if key is not None else key_from_file()
        self.spend=0.; self.calls=0; self.success=0
        # Recover reservations even across crashes; unsettled reservations remain charged.
        events={}
        if self.ledger.exists():
            for line in self.ledger.read_text().splitlines():
                ev=json.loads(line)
                if ev["event"]=="reserved":
                    events[ev["call"]]=ev["upper_usd"]; self.calls+=1
                elif ev["event"]=="response":
                    events[ev["call"]]=ev["upper_usd"]
                    self.success+=int(ev["status"]=="completed" and ev["final_chars"]>0)
        self.spend=sum(events.values())

    def check_model(self):
        info=http(self.key, "/models/"+self.model)
        if info.get("id") != self.model: raise APIError("Unexpected model identity")

    def complete(self, payload, program, job):
        request=translate(payload,self.model)
        count_request={k:request[k] for k in ("model","input","reasoning")}
        n=http(self.key,"/responses/input_tokens",count_request)["input_tokens"]
        if not isinstance(n,int) or n<1: raise APIError("Invalid input token count")
        cap=request["max_output_tokens"]
        # Add 1% safety margin to token count.
        reserve=upper_cost(self.model,math.ceil(n*1.01),cap)
        if self.spend+reserve>self.budget: raise BudgetStop("Configured conservative spending limit reached")
        self.calls+=1; call=self.calls; self.spend+=reserve
        append(self.ledger,{"event":"reserved","call":call,"program":program,"model":self.model,
             "input_tokens":n,"output_cap":cap,"upper_usd":reserve,
             "requested_sampling":{k:payload[k] for k in ("temperature","top_p","frequency_penalty","presence_penalty","stop") if k in payload}})
        # Private per-benchmark request/response artifacts: prompt and raw assistant output, never key.
        append(job/"commercial_requests.jsonl",{"call":call,"request":request})
        response=http(self.key, "/responses", request, timeout=500)
        append(job/"commercial_responses.jsonl",{"call":call,"response":response})
        u=response.get("usage")
        if not isinstance(u,dict): raise APIError("Missing API usage; reservation retained")
        i,o=u.get("input_tokens"),u.get("output_tokens")
        if not isinstance(i,int) or not isinstance(o,int) or i<0 or o<0:
            raise APIError("Invalid API usage; reservation retained")
        settled=upper_cost(self.model,i,o)
        content=final_text(response,payload.get("stop"))
        status=response.get("status")
        append(self.ledger,{"event":"response","call":call,"program":program,"model":response.get("model"),
              "status":status,"usage":u,"upper_usd":settled,"final_chars":len(content or "")})
        self.spend+=settled-reserve
        if status not in ("completed","incomplete") or (status=="incomplete" and (response.get("incomplete_details") or {}).get("reason")!="max_output_tokens"):
            raise APIError("Unexpected response status: "+str(status))
        self.success+=int(status=="completed" and bool(content))
        # Keep original native RAINFALL None/empty distinction and local Loopy parser.
        # Do not pass private reasoning to either baseline.
        return {"choices":[{"message":{"content":content},"finish_reason":"stop" if status=="completed" else "length"}],
                "usage":{"prompt_tokens":i,"completion_tokens":o,"total_tokens":i+o}}


def local_http(url, payload=None, *, timeout):
    req=urllib.request.Request(url, data=None if payload is None else json.dumps(payload).encode(),
                               headers={"Authorization":"Bearer local","Content-Type":"application/json"})
    with urllib.request.build_opener(urllib.request.ProxyHandler({})).open(req,timeout=timeout) as response:
        return json.load(response)

class LocalClient:
    def __init__(self, model, ledger):
        self.model=model
        self.ledger=Path(ledger)
        self.calls=self.success=0
        self.spend=0.0

    def check_model(self):
        if self.model not in {m["id"] for m in local_http(os.environ["VLLM_BASE_URL"]+"/v1/models",timeout=10)["data"]}:
            raise APIError("Local server model mismatch")

    def request(self,path,payload,job,deadline):
        remaining=deadline-time.monotonic()
        if remaining<=0:
            raise LocalBenchmarkDeadline("Local benchmark deadline reached before request")
        try:
            return local_http(os.environ["VLLM_BASE_URL"]+path,payload,timeout=remaining+5)
        except urllib.error.HTTPError as exc:
            # A local server rejection is not a timeout. Keep the response body
            # in the private artifact for diagnosis, without dumping it to stdout.
            try:
                detail=exc.read(8192).decode("utf-8",errors="replace")
            except (OSError,ValueError):
                detail="Unable to read HTTP error body"
            finally:
                exc.close()
            append(job/"local_http_errors.jsonl",{"path":path,"status":exc.code,"body":detail})
            raise APIError(f"Local LLM HTTP {exc.code} at {path}; see local_http_errors.jsonl") from None
        except (OSError,ValueError) as exc:
            timed_out=isinstance(exc,TimeoutError) or (isinstance(exc,urllib.error.URLError) and isinstance(exc.reason,TimeoutError))
            if timed_out and time.monotonic()>=deadline:
                raise LocalBenchmarkDeadline("Local model request reached benchmark deadline") from None
            raise APIError(f"Local LLM transport failed: {type(exc).__name__}") from None

    def complete(self,payload,program,job,*,deadline):
        if not isinstance(payload,dict) or payload.get("model")!="gpt-oss-20b":
            raise APIError("Unexpected native baseline request")
        # The native wrapper retains its known internal compatibility label;
        # actual provider request always uses the explicitly selected model.
        request=dict(payload,model=self.model)
        if not self.model.startswith("gpt-oss-"):
            request.pop("reasoning_effort",None)
        if self.model.startswith("qwen3-"):
            request["chat_template_kwargs"]={"enable_thinking":True}

        # Count the complete chat prompt with the loaded server's tokenizer,
        # including its chat template and generation prompt. Never truncate
        # input or ask for more than the remaining model context.
        requested=request.get("max_tokens")
        if type(requested) is not int or requested<1:
            raise APIError("Invalid local completion token limit")
        tokenize={k:request[k] for k in ("model","messages","chat_template_kwargs",
                  "chat_template","add_generation_prompt","continue_final_message",
                  "add_special_tokens","tools") if k in request}
        if "reasoning_effort" in request:
            # Older tokenization schemas accept template kwargs rather than
            # the top-level chat field; use the same selected reasoning effort.
            tokenize["chat_template_kwargs"]={**tokenize.get("chat_template_kwargs",{}),
                                             "reasoning_effort":request["reasoning_effort"]}
        counts=self.request("/tokenize",tokenize,job,deadline)
        if not isinstance(counts,dict):
            raise APIError("Invalid local tokenizer response")
        count,context=counts.get("count"),counts.get("max_model_len")
        if type(count) is not int or count<0 or type(context) is not int or context<1:
            raise APIError("Local tokenizer did not report valid prompt/context lengths")
        available=context-count
        if available<=0:
            raise APIError(f"Local prompt exceeds available context: {count} input tokens, context {context}")
        request["max_tokens"]=min(requested,available)
        if deadline-time.monotonic()<=0:
            raise LocalBenchmarkDeadline("Local benchmark deadline reached before generation")
        self.calls+=1
        append(job/"local_requests.jsonl",{"call":self.calls,"request":request,
               "requested_max_tokens":requested,"prompt_tokens":count,"max_model_len":context,
               "effective_max_tokens":request["max_tokens"]})
        # Both tokenizer and generation share the one outer benchmark deadline.
        result=self.request("/v1/chat/completions",request,job,deadline)
        append(job/"local_responses.jsonl",{"call":self.calls,"response":result})
        content=result["choices"][0]["message"]["content"]
        self.success+=int(isinstance(content,str) and bool(content.strip()))
        append(self.ledger,{"event":"local_response","model":self.model,"program":program,"usage":result.get("usage"),"content_chars":len(content or "")})
        return result

# Baseline container execution
APP={"Loopy":"/home/user/src","RAINFALL":"/opt/RAINFALL"}
PY={"Loopy":"python","RAINFALL":"/opt/rainfall-env/bin/python"}
OWNER=hashlib.sha256(str(PROJECT).encode()).hexdigest()


def save(p,obj):
    temp=p.with_suffix(p.suffix+".tmp")
    temp.write_text(json.dumps(obj,indent=2)+"\n")
    temp.replace(p)

def base(tool, job, image_id, name, relay_timeout=None):
    # Original container has a fresh writable filesystem for each benchmark.
    # Network disabled: only the private shared-directory relay can reach API.
    return ["docker","run","--rm","--pull=never","--name",name,"--platform","linux/amd64",
            "--network","none","--label","nexus.serial.owner="+OWNER,"-v",str(job)+":/job",
            "-v",str(PROJECT/"baselines/common/local_llm.py")+":"+APP[tool]+"/local_llm.py:ro",
            "-v",str(PROJECT/"baselines"/tool/"local_entry.py")+":"+APP[tool]+"/local_entry.py:ro",
            "-e","NEXUS_LLM_BASE_URL=http://127.0.0.1:9/v1",
            "-e","NEXUS_LLM_MODEL=gpt-oss-20b","-e","NEXUS_LLM_TRANSPORT=file",
            "-e","NEXUS_LLM_MAX_TOKENS=30000",
            "-e","NEXUS_LLM_RAINFALL_NATIVE_CONTENT="+str(int(tool=="RAINFALL")),
            ]+([] if relay_timeout is None else ["-e","NEXUS_LLM_RELAY_TIMEOUT="+str(relay_timeout)])+["-w",APP[tool],"--entrypoint","/bin/bash",image_id]

def env_for(tool):
    e=dict(os.environ)
    e.pop("OPENAI_API_KEY",None)
    return e

def cleanup(name,tool):
    # Only this package's exact newly-created container may be removed.
    # Never touch existing Loopy/vLLM, another image, or another container.
    ids=subprocess.check_output(["docker","ps","-a","-q","--filter","name=^/"+name+"$"],text=True,timeout=30).splitlines()
    if not ids:return
    if len(ids)!=1:raise RuntimeError("Unexpected container lookup: "+name)
    p=subprocess.run(["docker","container","inspect",ids[0]],capture_output=True,text=True,timeout=30)
    if p.returncode:
        if not subprocess.check_output(["docker","ps","-a","-q","--filter","name=^/"+name+"$"],text=True,timeout=30).strip():return
        raise RuntimeError("Cannot verify own container identity")
    info=json.loads(p.stdout)[0]
    if info.get("Name")!="/"+name or info["Config"]["Labels"].get("nexus.serial.owner")!=OWNER:
        raise RuntimeError("Refusing to touch a container without this package's exact owner label")
    subprocess.run(["docker","rm","-f",info["Id"]],env=env_for(tool),stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=30)
    if subprocess.check_output(["docker","ps","-a","-q","--filter","name=^/"+name+"$"],text=True,timeout=30).strip():
        raise RuntimeError("Could not clean up own timed-out container: "+name)

@contextlib.contextmanager
def relay(job, client, program, deadline):
    folder=job/".llm-relay"; folder.mkdir()
    stop=threading.Event(); faults=[]; successes=[]; deadline_faults=[]
    def work():
        while not stop.is_set():
            for req in sorted(folder.glob("*.request.json")):
                if stop.is_set(): break
                token=req.name.split(".")[0]
                if len(token)!=32 or any(c not in "0123456789abcdef" for c in token): continue
                reply=folder/(token+".response.json")
                try:
                    payload=json.loads(req.read_text()); req.unlink()
                    if faults: raise APIError("Previous API failure; no further requests")
                    if deadline_faults: raise LocalBenchmarkDeadline("Local benchmark deadline reached; no further requests")
                    if payload is None:
                        answer={"data":[{"id":"gpt-oss-20b"}]}
                    else:
                        before=client.success
                        answer=client.complete(payload,program,job,deadline=deadline) if isinstance(client,LocalClient) else client.complete(payload,program,job)
                        if client.success>before: successes.append(True)
                    result={"ok":True,"data":answer}
                except Exception as exc:
                    req.unlink(missing_ok=True)
                    msg=str(exc) if isinstance(exc,APIError) else type(exc).__name__
                    deadline_only=isinstance(exc,LocalBenchmarkDeadline) and isinstance(client,LocalClient)
                    (deadline_faults if deadline_only else faults).append(msg)
                    result={"ok":False,"error":msg}
                    with (job/("local_deadline.txt" if deadline_only else "commercial_failure.txt")).open("a") as f: f.write(msg+"\n")
                    # Let the outer timeout terminate the blocked container,
                    # rather than making its wrapper exit early with an error.
                    if deadline_only: continue
                save(reply,result)
            stop.wait(.05)
    thread=threading.Thread(target=work,daemon=True); thread.start()
    try: yield faults,successes,deadline_faults
    finally:
        stop.set()
        # An already-sent request may finish after benchmark timeout. Account for it
        # before any next request; do not automatically retry a possibly charged call.
        thread.join()

def run_one(tool, source, rel, dest, client, image_id, lockfile=None, timeout=600):
    dest.mkdir(parents=True,exist_ok=False)
    shutil.copyfile(source,dest/"input.c")
    if tool=="RAINFALL":
        (dest/"input").mkdir(); shutil.copyfile(source,dest/"input/input.c")
    else: (dest/"loopy-logs").mkdir()
    name="nexus-serial-"+tool.lower()+"-"+uuid.uuid4().hex
    local=isinstance(client,LocalClient)
    command=["timeout","--verbose","--kill-after=5s",str(timeout)+"s"]+base(tool,dest,image_id,name,relay_timeout=timeout+15 if local else None)+["-c",'exec "$@"',"_",PY[tool],"local_entry.py"]
    with (dest/"stdout.log").open("wb") as log:
        # All local calls in this benchmark share one monotonic deadline.
        deadline=time.monotonic()+timeout
        with relay(dest,client,rel,deadline) as (faults,successes,deadline_faults):
            start=time.monotonic_ns()
            try:
                rc=subprocess.run(command,env=env_for(tool),stdout=log,stderr=subprocess.STDOUT,start_new_session=True,
                                  pass_fds=(() if lockfile is None else (lockfile.fileno(),))).returncode
                runtime=(time.monotonic_ns()-start)//1_000_000
            finally:
                cleanup(name,tool)
    (dest/"exit_code.txt").write_text(str(rc)+"\n"); (dest/"runtime_ms.txt").write_text(str(runtime)+"\n")
    if rc in (125,126,127):
        faults.append("Docker launch/command failure; see stdout.log")
    verdict=parse(tool,dest,rc)
    # Only the independently enforced benchmark timeout can turn a local
    # deadline diagnostic into an ordinary TIMEOUT. Never suppress other
    # faults, or classify a short/failed container run as a timeout.
    if deadline_faults and (verdict!="TIMEOUT" or runtime<max(0,timeout*1000-1000)):
        faults.extend(deadline_faults)
    if faults: verdict="ERROR"
    (dest/"verdict.txt").write_text(verdict+"\n")
    with (dest/"stdout.log").open("rb") as src,(dest.parent/(Path(rel).stem+".txt")).open("wb") as dst:
        shutil.copyfileobj(src,dst); dst.write(f"\n{verdict}\nRuntime: {runtime} milliseconds\n".encode())
    return verdict,runtime,list(faults),bool(successes)

# Native verdict parsing (unchanged)
def parse(tool, out, rc):
    if rc == 124:
        return 'TIMEOUT'
    if rc in (137, -9):
        if 'timeout: sending signal' in (out / 'stdout.log').read_text(errors='replace'):
            return 'TIMEOUT'
        return 'ERROR'
    if rc or (out / 'llm_error.txt').exists():
        return 'ERROR'
    try:
        if tool == 'Loopy':
            logs = list((out / 'loopy-logs').glob('*/final.json'))
            if len(logs) != 1:
                return 'ERROR'
            stats = json.loads(logs[0].read_text())['stats']
            if len(stats['success']) == 1 and not stats['skipped'] and not stats['failure']:
                return 'TRUE'
            if stats['skipped']:
                return 'ERROR'
            if len(stats['failure']) == 1:
                return 'UNKNOWN'
            if not stats['success'] and not stats['failure']:
                return 'UNSUPPORTED'
        elif tool == 'RAINFALL':
            rows = [line.split('\t') for line in (out / 'rainfall-results/result_dict.txt').read_text().splitlines()
                    if line.startswith('input.c\t')]
            if len(rows) != 1:
                return 'ERROR'
            verdict = rows[0][-1].strip()
            if verdict == 'TRUE':
                return 'TRUE'
            if verdict == 'TOOLCHAIN_ERROR':
                return 'ERROR'
            if '_UNSUPPORTED' in rows[0][1]:
                return 'UNSUPPORTED'
            if verdict in ('FALSE', 'UNKNOWN'):
                return 'UNKNOWN'
    except (OSError, KeyError, ValueError, TypeError, IndexError):
        pass
    return 'ERROR'

def parse_result(baseline, text):
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    if any(line.upper() == "TIMEOUT" for line in lines):
        return "TIMEOUT"
    if baseline == "Athena":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "MuVal":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line.upper()
        return "ERROR"
    if baseline == "PROTON":
        pattern = re.compile(r"^(TRUE|FALSE\(termination\)|INCONCLUSIVE|Terminated|INTERNAL-ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "UAutomizer":
        result = ""
        for i in range(len(lines) - 1, -1, -1):
            if lines[i].startswith("Result:") and i + 1 < len(lines):
                result = lines[i + 1]
                break
        if result == "FALSE(TERM)":
            result = "FALSE"
        if not result or "ERROR" in result:
            result = "Error"
        return result
    if baseline == "AProVE":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in lines:
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "CPAchecker":
        pattern = re.compile(r"Verification result:\s*([^.,]+)[.,]", re.I)
        for line in reversed(lines):
            match = pattern.search(line)
            if match:
                return match.group(1).strip()
        return "ERROR"
    if baseline == "2LS":
        pattern = re.compile(r"\[main\]:\s*([A-Za-z]+)", re.I)
        for line in reversed(lines):
            match = pattern.search(line)
            if match:
                return match.group(1)
        return "error"
    return "ERROR"

def parse_runtime(text):
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    for line in reversed(lines):
        if "Runtime:" in line:
            match = re.search(r"([0-9]+)", line)
            if match:
                return int(match.group(1))
            break
    return None
