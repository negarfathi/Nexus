#!/usr/bin/env python3
"""Internal runner for local LLM baselines. Invoked by run_baselines.sh."""
import json
import os
import shutil
import subprocess
import sys
import tempfile
import threading
from contextlib import contextmanager
import time
import urllib.request
import uuid
from pathlib import Path
from openpyxl import load_workbook
from openpyxl.styles import Alignment

ROOT = Path(__file__).resolve().parents[2]
MODEL = 'gpt-oss-20b'
TIMEOUT = 600
TOOLS = ('RAINFALL', 'Loopy')
COMMANDS = {
    'RAINFALL': ['bash', '-c', 'cd /opt/RAINFALL && exec /opt/rainfall-env/bin/python local_entry.py'],
    'Loopy': ['bash', '-c', 'cd /home/user/src && exec python local_entry.py'],
}


def docker_args(tool, job, network, url, transport):
    module = '/opt/RAINFALL/local_llm.py' if tool == 'RAINFALL' else '/home/user/src/local_llm.py'
    return ['--network', network, '--platform', 'linux/amd64',
            '-v', f'{job}:/job', '-v', f'{ROOT / "baselines/common/local_llm.py"}:{module}:ro',
            '-e', f'NEXUS_LLM_BASE_URL={url}', '-e', f'NEXUS_LLM_MODEL={MODEL}',
            '-e', f'NEXUS_LLM_TRANSPORT={transport}',
            '-e', f'NEXUS_LLM_RAINFALL_NATIVE_CONTENT={int(tool == "RAINFALL")}']


@contextmanager
def relay_worker(job, host_url, enabled):
    """Keep vLLM on loopback even if Docker Desktop networking is unavailable."""
    if not enabled:
        yield
        return
    directory = job / '.llm-relay'
    directory.mkdir()
    stop = threading.Event()
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))

    def work():
        while not stop.is_set():
            for request in sorted(directory.glob('*.request.json')):
                if stop.is_set():
                    break
                token = request.name.split('.')[0]
                if len(token) != 32 or any(c not in '0123456789abcdef' for c in token):
                    continue
                response = directory / (token + '.response.json')
                try:
                    payload = json.loads(request.read_text())
                    request.unlink()
                    if payload is not None and (not isinstance(payload, dict) or payload.get('model') != MODEL):
                        raise ValueError('Invalid local model request')
                    path = '/models' if payload is None else '/chat/completions'
                    body = None if payload is None else json.dumps(payload).encode()
                    req = urllib.request.Request(host_url + path, body,
                                                 {'Content-Type': 'application/json', 'Authorization': 'Bearer local'})
                    with opener.open(req, timeout=570) as r:
                        result = {'ok': True, 'data': json.load(r)}
                except Exception as exc:
                    request.unlink(missing_ok=True)
                    result = {'ok': False, 'error': repr(exc)}
                if stop.is_set():
                    break
                tmp = response.with_suffix('.tmp')
                tmp.write_text(json.dumps(result))
                tmp.replace(response)
            stop.wait(0.05)

    worker = threading.Thread(target=work, daemon=True)
    worker.start()
    try:
        yield
    finally:
        stop.set()
        worker.join(timeout=1)


def select_transport(tool, env):
    """Try both local network paths, then use a verified shared-file relay."""
    host_url = env['NEXUS_LLM_BASE_URL']
    interpreter = '/opt/rainfall-env/bin/python' if tool == 'RAINFALL' else 'python'
    probe = ('from local_llm import request_model; import os; '
             'assert os.environ["NEXUS_LLM_MODEL"] in {m["id"] for m in request_model()["data"]}')
    failures = []
    for network, url, transport in [('host', host_url, 'http'),
                                    ('bridge', 'http://host.docker.internal:8000/v1', 'http'),
                                    ('none', host_url, 'file')]:
        name = f'nexus-probe-{uuid.uuid4().hex}'
        with tempfile.TemporaryDirectory(prefix='nexus-probe-', dir=ROOT / 'results_baselines') as directory:
            job = Path(directory)
            command = ['docker', 'run', '--rm', '--name', name,
                       *docker_args(tool, job, network, url, transport),
                       f'nexus-{tool.lower()}:local', interpreter, '-c', probe]
            try:
                with relay_worker(job, host_url, transport == 'file'):
                    result = subprocess.run(command, env=env, capture_output=True, text=True, timeout=30)
                if result.returncode == 0:
                    print(f'{tool}: model connection ready ({network}/{transport})', flush=True)
                    return network, url, transport
                failures.append(f'{tool}: {network}/{transport} probe failed: {result.stderr.strip()[-500:]}')
            except (subprocess.TimeoutExpired, OSError) as exc:
                failures.append(f'{tool}: {network}/{transport} probe failed: {exc}')
            finally:
                subprocess.run(['docker', 'rm', '-f', name], env=env,
                               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    for failure in failures:
        print(failure, file=sys.stderr, flush=True)
    raise SystemExit(f'{tool}: no working local model transport. No benchmark was run.')


def run_one(tool, src, dest, env, connection):
    dest.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(src, dest / 'input.c')
    if tool == 'RAINFALL':
        (dest / 'input').mkdir()
        shutil.copyfile(src, dest / 'input/input.c')
    else:
        (dest / 'loopy-logs').mkdir()
    name = f'nexus-{tool.lower()}-{uuid.uuid4().hex}'
    network, url, transport = connection
    command = ['timeout', '--verbose', '--kill-after=5s', f'{TIMEOUT}s',
               'docker', 'run', '--rm', '--name', name,
               *docker_args(tool, dest, network, url, transport),
               '-e', f"NEXUS_LLM_MAX_TOKENS={env.get('NEXUS_LLM_MAX_TOKENS', '30000')}",
               f'nexus-{tool.lower()}:local', *COMMANDS[tool]]
    start = time.monotonic_ns()
    with (dest / 'stdout.log').open('wb') as log:
        try:
            with relay_worker(dest, env['NEXUS_LLM_BASE_URL'], transport == 'file'):
                rc = subprocess.run(command, env=env, stdout=log, stderr=subprocess.STDOUT).returncode
        finally:
            subprocess.run(['docker', 'rm', '-f', name], env=env,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    runtime = (time.monotonic_ns() - start) // 1_000_000
    (dest / 'exit_code.txt').write_text(f'{rc}\n')
    (dest / 'runtime_ms.txt').write_text(f'{runtime}\n')
    return rc, runtime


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


def main():
    import re
    if len(sys.argv) != 3:
        raise SystemExit('Internal runner: expected TOOL TOOL_RunN')
    tool, label = sys.argv[1:]
    if tool not in TOOLS or not re.fullmatch(re.escape(tool) + r'_Run[1-9][0-9]*', label):
        raise SystemExit('Internal runner: invalid tool or run label')
    bench = ROOT / 'benchmarks'
    # One benchmark list, selected by the public runner, shared with legacy tools.
    files = [Path(line) for line in sys.stdin.read().splitlines() if line]
    if not files or any(p.is_absolute() or '..' in p.parts or not (bench / p).is_file() for p in files):
        raise SystemExit('Internal runner: invalid benchmark list')
    env = dict(os.environ, NEXUS_LLM_MODEL=MODEL, NEXUS_LLM_BASE_URL='http://127.0.0.1:8000/v1')
    with urllib.request.urlopen(env['NEXUS_LLM_BASE_URL'] + '/models', timeout=10) as response:
        if MODEL not in {m['id'] for m in json.load(response)['data']}:
            raise SystemExit('Local GPT-OSS-20B not available')
    out = ROOT / 'results_baselines'
    excel = ROOT / 'results_baselines.xlsx'
    wb = load_workbook(excel)
    if label not in wb.sheetnames or not (out / label).is_dir():
        raise SystemExit(f'Missing prepared results for {label}')
    connection = select_transport(tool, env)
    for rel in files:
        print(f'{label} is running on {rel.as_posix()}...', flush=True)
        dest = out / label / rel.parent / (rel.name + '.run')
        rc, runtime = run_one(tool, out / label / rel, dest, env, connection)
        verdict = parse(tool, dest, rc)
        (dest / 'verdict.txt').write_text(verdict + '\n')
        # Match the original baselines: source and a plain-text log side by side.
        # Keep detailed verifier artifacts in the program's .run directory.
        with (dest / 'stdout.log').open('rb') as source, (dest.parent / (rel.stem + '.txt')).open('wb') as log:
            shutil.copyfileobj(source, log)
            log.write(f'\n{verdict}\nRuntime: {runtime} milliseconds\n'.encode())
        ws = wb[label]
        ws.append([rel.as_posix(), verdict, runtime])
        for cell in ws[ws.max_row]:
            cell.alignment = Alignment(vertical='top')
        temp = excel.with_name(excel.stem + '.tmp.xlsx')
        wb.save(temp)
        temp.replace(excel)
        print(f'Result: {verdict}', flush=True)
        print(f'Runtime: {runtime} milliseconds', flush=True)
        print('Excel updated.\n', flush=True)
    print('Results:', out)
    print('Excel:', excel)


if __name__ == '__main__':
    main()
