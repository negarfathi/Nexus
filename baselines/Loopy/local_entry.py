import os, sys, json
from pathlib import Path
from local_llm import complete
from llm_api_client import LLMAPIClient
from frama_c import FramaCBenchmark, FramaCChecker


def install_compatibility():
    # Upstream Benchmark calls these predicates, but Checker owns them.
    # Reuse the original implementations; do not change proof acceptance.
    for name, original in (("has_variant", "has_variant"),
                           ("is_invariant", "has_invariant")):
        if not callable(getattr(FramaCBenchmark, name, None)):
            setattr(FramaCBenchmark, name, getattr(FramaCChecker, original))


def check_compatibility():
    install_compatibility()
    benchmark = object.__new__(FramaCBenchmark)
    assert benchmark.get_variant_expressions([
        "loop variant i;\nloop invariant i >= 0;\nloop variant i;",
        "loop variant x;\nloop variant y;",
        "loop invariant j >= 0;",
    ]) == [["i"], ["x", "y"]]
    assert benchmark.is_invariant("loop invariant i >= 0;")
    assert not benchmark.is_invariant("loop variant i;")

def local_chat(self, messages):
    s = self.settings
    opts = dict(top_p=s.top_p, frequency_penalty=s.frequency_penalty,
                presence_penalty=s.presence_penalty)
    if s.stop: opts['stop'] = s.stop
    texts, _, _ = complete(messages, s.temperature, s.num_completions, **opts)
    return True, texts

def run():
    install_compatibility()
    LLMAPIClient.chat = local_chat
    from main import main
    # Use upstream preprocessing/feature validation, not --no-preprocess.
    Path('/job/list.txt').write_text('/job/input.c\n')
    Path('/job/config.json').write_text(json.dumps(dict(checker='frama-c', checker_timeout=3,
        model=os.environ['NEXUS_LLM_MODEL'], benchmarks='/job/list.txt',
        benchmark_features='termination_one_loop_one_method', debug=False)))
    main(['main.py','--config-file','/job/config.json','--max-benchmarks','1','--termination-analysis'])


if __name__ == "__main__":
    run()
