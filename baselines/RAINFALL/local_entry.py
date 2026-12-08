import os, sys, json
from pathlib import Path
from local_llm import complete
import main as rainfall

def local_answer(prompt, max_tokens=5000):
    texts, elapsed, usage = complete([dict(role='user',content=prompt)], temperature=0.0)
    return texts[0], usage['prompt_tokens'], usage['completion_tokens'], elapsed

rainfall.analyze_with_llm = local_answer
# A local endpoint only; no real cloud credentials are used.
Path('api_keys.json').write_text(json.dumps({'deepseek':{'api_key':'local','url':os.environ['NEXUS_LLM_BASE_URL']+'/chat/completions'}}))
sys.argv=['main.py','--llm-max','1','--iterate-max','5','--data-path','/job/input',
          '--result-path','/job/rainfall-results','--platform','deepseek','--model',os.environ['NEXUS_LLM_MODEL'],
          '--ultimate-dir','/opt/ultimate/UAutomizer-linux']
rainfall.main()
