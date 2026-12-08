"""Local-only OpenAI-compatible transport; no change to verifier or prompts."""
import json, os, time, urllib.request, uuid
from pathlib import Path

RELAY_DIRECTORY = Path('/job/.llm-relay')

def request_model(payload=None):
    """Direct HTTP or a private shared-directory relay, using the same local API."""
    if os.getenv('NEXUS_LLM_TRANSPORT') == 'file':
        relay = RELAY_DIRECTORY
        token = uuid.uuid4().hex
        request = relay / (token + '.request.json')
        response = relay / (token + '.response.json')
        temp = request.with_suffix('.tmp')
        temp.write_text(json.dumps(payload))
        temp.replace(request)
        deadline = time.monotonic() + 580
        while time.monotonic() < deadline:
            if response.is_file():
                result = json.loads(response.read_text())
                response.unlink()
                if not result['ok']:
                    raise RuntimeError(result['error'])
                return result['data']
            time.sleep(0.1)
        raise TimeoutError('Local model relay timed out')
    base = os.environ['NEXUS_LLM_BASE_URL'].rstrip('/')
    path = '/models' if payload is None else '/chat/completions'
    body = None if payload is None else json.dumps(payload).encode()
    req = urllib.request.Request(base + path, body,
                                 {'Content-Type': 'application/json', 'Authorization': 'Bearer local'})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(req, timeout=580) as r:
        return json.load(r)


def complete(messages, temperature=1.0, n=1, **options):
    model = os.environ['NEXUS_LLM_MODEL']
    payload = dict(model=model, messages=messages, temperature=temperature,
                   max_tokens=int(os.getenv('NEXUS_LLM_MAX_TOKENS', '30000')),
                   reasoning_effort='medium', **options)
    # Separate requests preserve the requested candidate count even on servers
    # which do not support n>1 for reasoning models.
    contents, usage = [], dict(prompt_tokens=0, completion_tokens=0, total_tokens=0)
    start = time.monotonic()
    for _ in range(n):
        try:
            data = request_model(payload)
            content = data['choices'][0]['message']['content']
            if not isinstance(content, str) or not content.strip():
                raise ValueError('empty final answer')
        except Exception as exc:
            # Persistent marker is checked by the runner even when upstream catches exceptions.
            with open('/job/llm_error.txt', 'a') as f:
                f.write(repr(exc) + '\n')
            raise RuntimeError('Local LLM request failed') from exc
        contents.append(content)
        for k in usage:
            usage[k] += (data.get('usage') or {}).get(k, 0) or 0
    return contents, time.monotonic() - start, usage
