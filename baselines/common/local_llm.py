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
        deadline = time.monotonic() + float(os.getenv('NEXUS_LLM_RELAY_TIMEOUT', '580'))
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
            choice = data['choices'][0]
            message = choice['message']
            content = message['content']
            if os.getenv('NEXUS_LLM_RAINFALL_NATIVE_CONTENT') == '1':
                # RAINFALL's native API returns content as supplied. None triggers
                # its own retry loop; an empty string follows its no-candidate path.
                # Preserve the distinction and never use reasoning as a candidate.
                reasoning = message.get('reasoning') or message.get('reasoning_content')
                record = {
                    'finish_reason': choice.get('finish_reason'),
                    'max_tokens': payload['max_tokens'],
                    'content_is_null': content is None,
                    'content_type': type(content).__name__,
                    'content_chars': len(content) if isinstance(content, str) else None,
                    'content_is_blank': isinstance(content, str) and not content.strip(),
                    'reasoning_chars': len(reasoning) if isinstance(reasoning, str) else None,
                    'usage': data.get('usage'),
                }
                with open('/job/llm_responses.jsonl', 'a') as f:
                    f.write(json.dumps(record) + '\n')
                if content is not None and not isinstance(content, str):
                    raise ValueError('invalid final answer type')
            elif not isinstance(content, str) or not content.strip():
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
