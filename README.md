# Nexus

Nexus is an LLM-guided framework for automated termination and non-termination analysis of C programs. It extracts loop-level information from LLVM IR, asks a large language model (LLM) to synthesize a structured proof candidate, checks the candidate against a fixed grammar, validates it with Z3, and uses validation feedback to refine unsuccessful candidates.

For each target loop, Nexus attempts to synthesize either a termination witness (an inductive invariant and a ranking function) or a non-termination witness (a recurrent set). If no valid witness is obtained, the loop may remain unknown. Candidate expressions are represented as JSON abstract-syntax trees over mathematical integers, using `candidate_grammar.txt`.

## Supported LLMs

The following six local models are supported through vLLM. Use the exact model IDs shown below in the installation and execution commands.

| Model ID | Hugging Face repository | Suggested GPU configuration on HCC |
| --- | --- | --- |
| `gpt-oss-20b` | [openai/gpt-oss-20b](https://huggingface.co/openai/gpt-oss-20b) | 1 × L40S (48 GB) |
| `gpt-oss-120b` | [openai/gpt-oss-120b](https://huggingface.co/openai/gpt-oss-120b) | 1 × H200 (140 GB) |
| `Qwen3-8B` | [Qwen/Qwen3-8B](https://huggingface.co/Qwen/Qwen3-8B) | 1 × L40S (48 GB) |
| `Qwen3-32B` | [Qwen/Qwen3-32B](https://huggingface.co/Qwen/Qwen3-32B) | 1 × H200 (140 GB) |
| `CodeLlama-7B-Instruct` | [codellama/CodeLlama-7b-Instruct-hf](https://huggingface.co/codellama/CodeLlama-7b-Instruct-hf) | 1 × L40S (48 GB) |
| `Llama-3.3-70B-Instruct` | [meta-llama/Llama-3.3-70B-Instruct](https://huggingface.co/meta-llama/Llama-3.3-70B-Instruct) | 2 × H200 on the same node (280 GB total) |

GPT-OSS-20B, Qwen3-8B, and CodeLlama-7B-Instruct have been run on a workstation with an NVIDIA RTX 5000 Ada GPU (32 GB). The larger-model configurations are proposed starting points for HCC/Swan and have not yet been tested there. Model support does not guarantee that a model can produce a valid proof or complete every structured response.

The executable also contains an OpenAI Responses API backend with the model ID `gpt-5.6-terra` (see [OpenAI API model](#openai-api-model)). It is not part of the six-model local runner.

### Inference configuration

The local runner selects the following settings automatically:

| Setting | GPT-OSS (20B / 120B) | Qwen3 (8B / 32B) | CodeLlama / Llama 3.3 |
| --- | --- | --- | --- |
| Structured output backend | Auto (vLLM default) | XGrammar | XGrammar |
| Compact JSON | Not enforced | Enabled | Enabled |
| Explicit completion-token limit | None | None | None |
| Reasoning | Medium | Thinking enabled | Model default |
| Reasoning parser | `openai_gptoss` | `qwen3` | None |
| Sampling | Original defaults | Temperature 0.6, top-p 0.95, top-k 20, min-p 0.0 | Model defaults |
| Include reasoning | True | True | Not explicitly set |

All six local models use the same Nexus prompts, candidate grammar, JSON Schema, AST representation, parsing, validation, and refinement algorithms. Strict JSON Schema output is requested for every local model. Compact JSON is a decoder setting; it does not change the candidate grammar or schema. No explicit completion-token cap is applied by default; the model context limit and analysis timeout still apply.

The original GPT-OSS-20B inference settings are preserved and also used for GPT-OSS-120B. Qwen and Llama use model-specific inference settings. The runner uses one GPU per model by default, except Llama-3.3-70B-Instruct, which uses tensor parallelism across two GPUs. The FlashInfer sampler is disabled for local server launches, as in the original workflow.

## Requirements

The default installer targets Ubuntu/Debian-based x86-64 Linux systems with an NVIDIA CUDA-capable GPU. On clusters without administrative access, the system dependencies must be provided in advance.

- C/C++ compiler with C++23 support
- LLVM and Clang development libraries and tools (`clang`, `opt`, `llvm-dis`); LLVM/Clang 18 was used on the workstation
- nlohmann JSON and libcurl development libraries
- CMake 4.0 or later and Ninja
- Git, curl, and `flock` (provided by `util-linux` on Ubuntu/Debian)
- Python 3.12 and `uv`
- NVIDIA driver compatible with the CUDA 12.9 vLLM/PyTorch environment
- Sufficient GPU memory and disk space for the selected models
- Network access for dependency and model downloads

The installer creates a Python environment in `.venv/`, installs the vLLM 0.28.0 CUDA 12.9 wheel, its PyTorch dependencies, CPU TorchCodec 0.17.0, `z3-solver`, and `huggingface-hub`. CMake fetches OpenXLSX during the build. PyTorch, Z3, and model snapshot revisions are not explicitly pinned by the installer; record the resolved versions and model revisions for reproducible experiments.

## Installation

Clone the repository and enter its root directory:

```bash
git clone https://github.com/negarfathi/Nexus.git
cd Nexus
```

Install Nexus and its dependencies without downloading any models:

```bash
bash install_Nexus.sh
```

The script installs the system and Python dependencies, builds Nexus, checks the software/GPU environment, and downloads only the selected models. The executable is created at `cmake-build-debug/Nexus`. Models are stored in `models/<model-id>/`.

To install Nexus and download the three smaller models:

```bash
bash install_Nexus.sh --models gpt-oss-20b Qwen3-8B CodeLlama-7B-Instruct
```

To download additional models after installing Nexus, without rebuilding or reinstalling it:

```bash
bash install_Nexus.sh --models-only --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
```

The `--models-only` option requires an existing installation. Use `--models none` to skip downloads, or `--models all` to download all six models. Check available storage before downloading the larger models. Model weights are not bundled with Nexus. Gated model repositories, including Llama-3.3-70B-Instruct, require appropriate Hugging Face access and authentication (a saved login or the `HF_TOKEN` environment variable). Do not commit access tokens to the repository.

## Execution

The repository includes C termination benchmarks from the [TermCOMP TPDB](https://github.com/TermCOMP/TPDB/tree/master/C) collection, organized under:

```text
benchmarks/
    TPDB-master/
        C/
        C_Integer/
        Complexity_C_Integer/
```

Run the selected models from the repository root. For example, to run GPT-OSS-20B alone:

```bash
bash run_Nexus.sh --models gpt-oss-20b
```

To run the three smaller models sequentially:

```bash
bash run_Nexus.sh --models gpt-oss-20b Qwen3-8B CodeLlama-7B-Instruct
```

To run all six sequentially (only on an allocation capable of running every selected model):

```bash
bash run_Nexus.sh --models all
```

Both scripts accept `--help`. Model IDs are case-sensitive; `none` and `all` are case-insensitive and must be used alone. Unknown or duplicate model IDs are rejected. Without arguments, the installer installs Nexus without downloading models, while the runner prints help without starting an evaluation. `bash run_Nexus.sh --models none` performs no evaluation.

For each selected model, `run_Nexus.sh`:

1. Copies the benchmark hierarchy to `results_Nexus/<model-id>/`.
2. Starts the corresponding local vLLM server and waits for it to become ready.
3. Runs Nexus on every `.c` file in that model's benchmark tree, excluding `generated/` directories.
4. Saves generated artifacts, evaluation metrics, and a vLLM server log.
5. Stops the server before starting the next model.

The default experimental limits are:

```text
timeout = 600 seconds per program
max syntactic refinements = 10
max semantic refinements = 10
```

The runner preserves the result directories and the shared `results_Nexus.xlsx` workbook. Rerunning a model reprocesses its benchmarks, replaces their generated artifacts, and updates the records for matching program paths. It does not automatically skip completed benchmarks or resume a partially completed evaluation. Back up results before independent experimental repetitions. Use a dedicated project copy with a small benchmark subset for pilot runs, or use the direct execution workflow below.

A project-level `flock` lock prevents overlapping runner instances from writing to the same workbook. Do not run multiple Nexus processes against the same workbook concurrently. Cross-node locking has not been tested on Swan.

### Optional runner settings

No overrides are required for the default configuration. The following environment variables are available for controlled experiments:

| Variable | Purpose |
| --- | --- |
| `NEXUS_PORT` | Local vLLM port (default: 8000) |
| `NEXUS_BIN` | Alternative Nexus executable path; the binary must retain the expected project directory layout |
| `NEXUS_TENSOR_PARALLEL_SIZE` | Override tensor parallel size for non-GPT local models |
| `NEXUS_MAX_MODEL_LEN` | Override context length for non-GPT local models |
| `NEXUS_STRUCTURED_OUTPUT_BACKEND` | `auto`, `xgrammar`, or `guidance` for non-GPT local models |
| `NEXUS_DISABLE_JSON_WHITESPACE` | `0` or `1` for non-GPT local models; `1` requires an explicit XGrammar or Guidance backend |
| `NEXUS_MAX_OUTPUT_TOKENS` | Optional positive completion-token limit for non-GPT local models |
| `NEXUS_DEBUG_GPT` | Set to `1` to enable additional GPT-OSS diagnostics for a diagnostic run |

The runner deliberately ignores the backend, compact JSON, token-limit, context-length, and tensor-parallel overrides for GPT-OSS to preserve its original inference and launch settings. GPT diagnostic logging is off by default. Keep inference settings fixed when comparing experimental repetitions.

## Running on HCC / Swan

The same Nexus implementation and workflow are used on the workstation and Swan. Run the three larger models one at a time. The proposed initial resources are 8 CPU cores per job, 128 GB of system RAM for a single-H200 job, 256 GB for a two-H200 job, and approximately 1 TB of working storage for model weights, dependencies, and results. These are estimates, not measured minimum requirements.

### Prepare the environment

Use a suitable shared working directory accessible from the compute nodes, such as a project directory under `$WORK`. Prepare the compiler, LLVM/Clang development libraries, Ninja, JSON and curl development libraries, and other required tools using the cluster's available modules or a user-space environment. Rebuild Nexus on Swan; do not reuse the workstation executable or virtual environment.

Once the required system dependencies are available, the installer can skip system package installation and the PyTorch GPU-availability check while preparing the environment in a suitable CPU allocation:

```bash
NEXUS_SKIP_SYSTEM_PACKAGES=1 NEXUS_SKIP_GPU_CHECK=1 \
    bash install_Nexus.sh --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
```

These flags do not install missing system dependencies or fix CUDA incompatibilities. The CUDA-compatible Python packages must still import successfully. The installer may also run `nvidia-smi` if it is available. Load the same software environment in each compute job and verify GPU availability in the actual GPU allocation before running Nexus.

Complete installation, model downloads, and short GPU pilot tests before starting a full evaluation. HCC-specific setup and the three larger models have not yet been validated on Swan.

### Submit GPU jobs

The following are example SLURM submissions using Swan's shared `gpu` partition and H200 feature. Submit from the project root with the required environment loaded. Start with short pilot jobs on a small benchmark set; the walltimes below are examples for longer evaluations, not measured runtimes.

```bash
sbatch --job-name=nexus-120b --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:1 --cpus-per-task=8 --mem=128G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models gpt-oss-120b'

sbatch --job-name=nexus-qwen32 --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:1 --cpus-per-task=8 --mem=128G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models Qwen3-32B'

sbatch --job-name=nexus-llama70 --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:2 --cpus-per-task=8 --mem=256G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models Llama-3.3-70B-Instruct'
```

Submit the jobs sequentially (wait for each to finish, or use SLURM job dependencies) when using the same project and workbook. For the three smaller models, a single L40S can be requested with `--constraint=gpu_l40s --gres=gpu:1`. If HCC provides a reservation, use the reservation name and submission instructions supplied by HCC.

Swan's published shared-partition job limit is seven days. A two-week node reservation does not necessarily permit a single two-week job. Plan benchmark batches in advance if a model's evaluation may exceed the permitted walltime; the current runner does not automatically checkpoint or resume. The runner also has a 900-second vLLM startup wait, which should be checked during the larger-model pilot tests.

See the official HCC documentation for [GPU job submission](https://hcc.unl.edu/docs/submitting_jobs/submitting_gpu_jobs/) and [partition limits](https://hcc.unl.edu/docs/submitting_jobs/partitions/).

## Custom input usage

Nexus can also analyze a single C program directly. This is useful for checking the software environment and model integration before running a full benchmark collection.

### Local models

Activate the Python environment and start one local vLLM server. Run the following commands from the project root, using the appropriate GPU allocation on a cluster.

**GPT-OSS-20B:**

```bash
source .venv/bin/activate
VLLM_USE_FLASHINFER_SAMPLER=0 vllm serve models/gpt-oss-20b \
    --served-model-name gpt-oss-20b --reasoning-parser openai_gptoss \
    --host 127.0.0.1 --port 8000
```

For GPT-OSS-120B, replace both occurrences of `gpt-oss-20b` with `gpt-oss-120b`.

**Qwen3-8B:**

```bash
source .venv/bin/activate
VLLM_USE_FLASHINFER_SAMPLER=0 vllm serve models/Qwen3-8B \
    --served-model-name Qwen3-8B --reasoning-parser qwen3 \
    --tensor-parallel-size 1 --structured-outputs-config.backend xgrammar \
    --structured-outputs-config.disable_any_whitespace=true \
    --host 127.0.0.1 --port 8000
```

For Qwen3-32B, replace both occurrences of `Qwen3-8B` with `Qwen3-32B`.

**CodeLlama-7B-Instruct:**

```bash
source .venv/bin/activate
VLLM_USE_FLASHINFER_SAMPLER=0 vllm serve models/CodeLlama-7B-Instruct \
    --served-model-name CodeLlama-7B-Instruct --tensor-parallel-size 1 \
    --structured-outputs-config.backend xgrammar \
    --structured-outputs-config.disable_any_whitespace=true \
    --host 127.0.0.1 --port 8000
```

For Llama-3.3-70B-Instruct, replace both occurrences of `CodeLlama-7B-Instruct` with `Llama-3.3-70B-Instruct` and set `--tensor-parallel-size 2` on two GPUs on the same node.

After the server is ready, use another terminal on the same machine or compute node, from the project root:

```bash
VLLM_BASE_URL=http://127.0.0.1:8000 \
./cmake-build-debug/Nexus /path/to/SourceCode.c \
    llm-model=gpt-oss-20b \
    max-syntactic-refinements=10 \
    max-semantic-refinements=10 \
    timeout=600
```

Replace `llm-model` with the ID served by vLLM. For manual Qwen or Llama runs, set `NEXUS_STRUCTURED_OUTPUT_BACKEND=xgrammar` and `NEXUS_DISABLE_JSON_WHITESPACE=1` in the Nexus client environment as well, so the diagnostic log records the matching server settings. These variables configure the server through the runner, but do not reconfigure a manually launched server. Leave `NEXUS_MAX_OUTPUT_TOKENS` unset to use the default completion budget. The model-specific request settings are applied by the C++ implementation. Stop the server when finished.

The command-line arguments specify the input program, model, maximum syntactic and semantic refinement counts, and analysis timeout in seconds. Each direct invocation recreates the `generated/` directory next to the input program; preserve previous artifacts before rerunning.

### OpenAI API model

The existing OpenAI API integration uses the model identifier `gpt-5.6-terra`. Set `OPENAI_API_KEY` securely and run:

```bash
./cmake-build-debug/Nexus /path/to/SourceCode.c \
    llm-model=gpt-5.6-terra \
    max-syntactic-refinements=10 \
    max-semantic-refinements=10 \
    timeout=600
```

A local vLLM server is not required. Access to the configured API model must be available to the account; this backend is separate from the six local-model experiments.

## Output

### Generated program artifacts

Nexus creates a `generated/` directory next to each analyzed C file:

```text
generated/
    <program>.inline.c
    <program>.inline.bc
    <program>.inline.ll
    loop_information/
        <loop-id>_loop_information.json
    candidates/
        <loop-id>_candidate.json
        <loop-id>_attempt_history.json
    validators/
        validate_<loop-id>.py
    prompt_history/
        <loop-id>_prompt_history.txt
    refinement_feedback/
        <loop-id>_refinement_feedback.txt
    llm_debug/
        <loop-id>_vllm_responses.txt
```

Artifacts are created as the corresponding analysis stages are reached. The `llm_debug/` directory contains a separate text file per loop for vLLM request and response diagnostics, including raw responses, timing, token usage, finish reasons, and HTTP/transport errors when available. All requests for that loop are appended to the same file. Diagnostics are enabled for Qwen and Llama by default and disabled for GPT-OSS unless `NEXUS_DEBUG_GPT=1` is set. They are not used as prompts or refinement feedback and do not change the candidate parser or validator.

### Full-run results

The batch runner stores the copied benchmarks and generated artifacts separately for each selected model:

```text
results_Nexus/
    <model-id>/
        <benchmark hierarchy and generated artifacts>
    <model-id>_vllm.log
```

Each model's server log is written at the top level of `results_Nexus/`. Its contents are replaced when that model's server starts again.

### Excel summary

Nexus records evaluation results in `results_Nexus.xlsx` at the project root. The workbook contains a separate worksheet for each evaluated model. Recorded metrics include program paths, loop counts, initial and final verdicts, analysis times, synthesis and refinement calls, LLM latency, input/output token usage, and cost fields.

The final verdict is `terminating`, `non-terminating`, `unknown`, `timeout`, or `error`. Runtime and model outputs may vary across machines and repetitions. Token usage for interrupted or timed-out requests may be unavailable when the server does not return a completed response.

## Baseline evaluation

The repository also includes support for the termination-analysis baselines used for comparison:

- [Athena](https://github.com/negarfathi/Athena)
- [Proton](https://github.com/kumarmadhukar/term/tree/main/proton)
- [UAutomizer](https://www.ultimate-pa.org/automizer/)
- [AProVE](https://aprove.informatik.rwth-aachen.de/)
- [CPAchecker](https://cpachecker.sosy-lab.org/)
- [2LS](https://github.com/diffblue/2LS)

Install and run the baselines separately from Nexus:

```bash
bash install_baselines.sh
bash run_baselines.sh
```

The baseline scripts use the `baselines/` directory, Docker-based environments where required, and Python with `openpyxl` for result recording. Results are written to `results_baselines/` and `results_baselines.xlsx`. The baseline setup is separate from the local LLM evaluation.
