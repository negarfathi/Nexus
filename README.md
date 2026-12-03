# Nexus

Nexus is an LLM-guided framework for automated termination and non-termination analysis of C programs. It extracts loop-level information from LLVM IR, asks a large language model to synthesize a structured proof candidate, checks the candidate against a fixed grammar, validates it semantically, and uses validation feedback to refine unsuccessful candidates.

For each target loop, Nexus can synthesize one of three outcomes:

- **terminating** – an inductive invariant together with a ranking function
- **non-terminating** – a recurrent set
- **unknown** – no valid termination or non-termination witness was obtained

Nexus analyzes candidate expressions over mathematical integers and represents them as JSON abstract-syntax trees constrained by `candidate_grammar.txt`.

The framework supports the following LLM backends:

- **GPT-5.6-Terra** through the OpenAI API
<!-- changes start -->
<!-- Original lines 16-18 (removed or replaced):
- **GPT-OSS-20B** through a local vLLM server
- **Qwen3-8B** through a local vLLM server
- **CodeLlama-7B-Instruct** through a local vLLM server
-->
- **GPT-OSS-20B** and **GPT-OSS-120B** through a local vLLM server (medium reasoning)
- **Qwen3-8B** and **Qwen3-32B** through a local vLLM server (thinking disabled)
- **CodeLlama-7B-Instruct** and **Llama-3.3-70B-Instruct** through a local vLLM server (default inference configuration)
<!-- changes end -->

## Requirements

The provided installation workflow targets Ubuntu/Debian-based Linux systems with an NVIDIA CUDA-capable GPU.

The main requirements are:

- C/C++ compiler with C++23 support
- LLVM and Clang development packages (tested with LLVM/Clang 18, including `libclang-18-dev`)
- nlohmann JSON development package (`nlohmann-json3-dev`)
- libcurl development package (`libcurl4-openssl-dev`)
- CMake 4.0 or later
- Ninja
- Git
- Curl
- Python 3.12
- NVIDIA GPU available to PyTorch
- Sufficient disk space for the local language models

The installation script uses `uv` for Python environment management and installs vLLM 0.28.0 with CUDA 12.9 support.

## Installation

Clone the repository:

```bash
git clone https://github.com/negarfathi/Nexus.git
cd Nexus
```

Run the installation script from the repository root:

```bash
./install_Nexus.sh
```

The script:

- installs the required system packages,
- installs `uv` if needed,
- creates a Python 3.12 virtual environment under `.venv/`,
- installs CMake,
- builds the Nexus executable under `cmake-build-debug/`,
- installs vLLM,
- verifies PyTorch/CUDA availability, and
<!-- changes start -->
<!-- Original lines 64-64 (removed or replaced):
- downloads GPT-OSS-20B, Qwen3-8B, and CodeLlama-7B-Instruct under `models/`.
-->
- installs the Z3 Python solver and Hugging Face Hub client, and
- downloads only the explicitly selected models under `models/` (none by default).

Use `--models none` (or no arguments) to install without model downloads. Select one or more model IDs explicitly, or use `all`. The optional `--models-only` skips dependency installation:

```bash
bash install_Nexus.sh --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
bash install_Nexus.sh --models-only --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
# Optional: download all six (requires substantial disk space).
bash install_Nexus.sh --models-only --models all
```

The `--models-only` commands require an existing `.venv` when downloading models. For the gated Llama 3.3 repository, obtain license approval on Hugging Face and authenticate using `HF_TOKEN` or a saved Hugging Face login. The existing models and model weights are not bundled with the project ZIP.
<!-- changes end -->

The resulting executable is:

```text
cmake-build-debug/Nexus
```

## Execution

The repository includes C termination benchmarks from the [TermCOMP TPDB](https://github.com/TermCOMP/TPDB/tree/master/C) benchmark collection under:

```text
benchmarks/
	TPDB-master/
    	C/
    	C_Integer/
    	Complexity_C_Integer/
```

These directories contain the TermCOMP C benchmark programs used for the Nexus experiments.

<!-- changes start -->
<!-- Original lines 86-86 (removed or replaced):
Run the complete local-model evaluation from the repository root:
-->
<!-- Original lines 89-89 (removed or replaced):
./run_Nexus.sh
-->
<!-- Original lines 92-92 (removed or replaced):
The script recursively processes all `.c` files under `benchmarks/` using the three local models:
-->
Run one or more selected models from the repository root:

```bash
bash run_Nexus.sh --models none
bash run_Nexus.sh --models Qwen3-32B
bash run_Nexus.sh --models gpt-oss-20b Qwen3-8B CodeLlama-7B-Instruct
bash run_Nexus.sh --models all
```

The script recursively processes the `.c` benchmarks using the selected local models. The six accepted model IDs are:

- `gpt-oss-20b`
- `gpt-oss-120b`
- `Qwen3-8B`
- `Qwen3-32B`
- `CodeLlama-7B-Instruct`
- `Llama-3.3-70B-Instruct`

Without arguments, the runner prints help without executing any models. `--models none` exits without running models. Both scripts accept `none` and `all` case-insensitively; these values must be used alone. Model IDs are case-sensitive. Duplicate or unknown IDs are rejected. Use `--models all` only if the allocated hardware can run every model. Both scripts accept `--help`.
<!-- changes end -->

For each model, `run_Nexus.sh`:

<!-- changes start -->
<!-- Original lines 100-100 (removed or replaced):
- creates a model-specific copy of the benchmark hierarchy under `results/`,
-->
- creates a model-specific copy of the benchmark hierarchy under `results_Nexus/`,
<!-- changes end -->
- starts the corresponding local vLLM server,
- runs Nexus on every `.c` benchmark file,
- stores the generated analysis artifacts next to each copied benchmark,
<!-- changes start -->
<!-- Original lines 104-104 (removed or replaced):
- records experiment data in `results.xlsx`,
-->
- records experiment data in the shared `results_Nexus.xlsx` workbook,
<!-- changes end -->
- stops the current vLLM server, and
- continues with the next model.

The models are therefore executed one at a time rather than simultaneously.

The default experiment configuration is:

```text
timeout = 600 seconds
max syntactic refinements = 10
max semantic refinements = 10
```

<!-- changes start -->
<!-- Original lines 118-118 (removed or replaced):
Before starting a new full run, `run_Nexus.sh` recreates `results/` and removes the previous root-level `results.xlsx`.
-->
Previous results and the root-level `results_Nexus.xlsx` are preserved. Rerunning the same model and benchmark path updates that program's records in its existing sheet. Back up the workbook and result directories before reruns if you want to compare separate experimental repetitions. The runner uses `flock` to prevent overlapping runs in the same project. Run HCC jobs sequentially (or chain them with Slurm dependencies); do not invoke the Nexus binary concurrently against this workbook. Cross-node locking has not been verified on Swan.

### HCC / Swan

Install the required LLVM/Clang, C++23, Ninja, JSON and curl development dependencies in a user-space environment before running the installer on HCC. Once those dependencies are available, the installer can skip `sudo` and the GPU check when preparing the environment on a suitable non-GPU allocation:

```bash
NEXUS_SKIP_SYSTEM_PACKAGES=1 NEXUS_SKIP_GPU_CHECK=1 \
    bash install_Nexus.sh --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
```

Activate or load the same dependency environment in each compute job. The existing vLLM/CUDA version must be compatible with the cluster driver. These installation steps have not been tested on Swan.

Submit from the project root using `sbatch --wrap` (no additional SLURM source file is needed). For example, submit one model, wait for it to finish, then submit the next:

```bash
sbatch --job-name=nexus-120b --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:1 --cpus-per-task=8 --mem=128G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models gpt-oss-120b'

sbatch --job-name=nexus-qwen32 --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:1 --cpus-per-task=8 --mem=128G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models Qwen3-32B'

sbatch --job-name=nexus-llama70 --partition=gpu --constraint=gpu_h200 \
    --nodes=1 --gres=gpu:2 --cpus-per-task=8 --mem=192G --time=7-00:00:00 \
    --wrap='bash run_Nexus.sh --models Llama-3.3-70B-Instruct'
```

For each of the original three models, request one GPU using `--constraint=gpu_l40s --gres=gpu:1`. Resource recommendations are starting points, not tested requirements. The runner defaults to tensor parallel size 2 for Llama 70B and 1 for other models. `NEXUS_TENSOR_PARALLEL_SIZE`, `NEXUS_PORT`, and `NEXUS_MAX_MODEL_LEN` can override these settings when needed. Keep the context limit consistent in controlled evaluations, and verify that the unchanged recursive JSON schema works on all models before starting full runs. See [HCC GPU jobs](https://hcc.unl.edu/docs/submitting_jobs/submitting_gpu_jobs/).
<!-- changes end -->

## Custom Input Usage

Nexus can also be invoked directly on a user-provided C program:

<!-- changes start -->
<!-- Original lines 126-126 (removed or replaced):
    llm-model=<gpt-5.6-terra|gpt-oss-20b|Qwen3-8B|CodeLlama-7B-Instruct> \
-->
```bash
<path/to/Nexus> <path/to/SourceCode.c> \
    llm-model=<gpt-5.6-terra|gpt-oss-20b|gpt-oss-120b|Qwen3-8B|Qwen3-32B|CodeLlama-7B-Instruct|Llama-3.3-70B-Instruct> \
    max-syntactic-refinements=<integer> \
    max-semantic-refinements=<integer> \
    timeout=<seconds>
```
<!-- changes end -->

Arguments:

- `<path/to/Nexus>`: path to the Nexus executable
- `<path/to/SourceCode.c>`: path to the C source file to analyze
- `llm-model`: LLM backend used for candidate synthesis and refinement
- `max-syntactic-refinements`: maximum number of parser-feedback refinement attempts for a candidate
- `max-semantic-refinements`: maximum number of validator-feedback refinement attempts for a candidate
- `timeout`: analysis time limit in seconds

### Local Models

For local models, activate the virtual environment:

```bash
source .venv/bin/activate
```

Start exactly one vLLM server at a time.

For GPT-OSS-20B:

```bash
VLLM_USE_FLASHINFER_SAMPLER=0 \
vllm serve models/gpt-oss-20b \
    --served-model-name gpt-oss-20b \
    --reasoning-parser openai_gptoss \
    --host 127.0.0.1 \
    --port 8000
```

For Qwen3-8B:

```bash
VLLM_USE_FLASHINFER_SAMPLER=0 \
vllm serve models/Qwen3-8B \
    --served-model-name Qwen3-8B \
    --host 127.0.0.1 \
    --port 8000
```

For CodeLlama-7B-Instruct:

```bash
VLLM_USE_FLASHINFER_SAMPLER=0 \
vllm serve models/CodeLlama-7B-Instruct \
    --served-model-name CodeLlama-7B-Instruct \
    --host 127.0.0.1 \
    --port 8000
```

Then, in another terminal, set the vLLM endpoint and run Nexus:

```bash
VLLM_BASE_URL=http://127.0.0.1:8000 \
./cmake-build-debug/Nexus <path/to/SourceCode.c> \
    llm-model=gpt-oss-20b \
    max-syntactic-refinements=10 \
    max-semantic-refinements=10 \
    timeout=600
```

<!-- changes start -->
<!-- Original lines 193-193 (removed or replaced):
Replace `gpt-oss-20b` with `Qwen3-8B` or `CodeLlama-7B-Instruct` when using another local model.
-->
Replace `gpt-oss-20b` with the matching served model ID when using any of the other five local models. For GPT-OSS-120B, use the same reasoning parser as GPT-OSS-20B; for Qwen3-32B, use the same server arguments as Qwen3-8B with the new model path/name. For Llama-3.3-70B-Instruct, use the same server arguments as CodeLlama with the new model path/name and `--tensor-parallel-size 2` on two H200 GPUs.
<!-- changes end -->

### OpenAI API Model

To use `gpt-5.6-terra`, set the OpenAI API key:

```bash
export OPENAI_API_KEY=<your-api-key>
```

Then run:

```bash
./cmake-build-debug/Nexus <path/to/SourceCode.c> \
    llm-model=gpt-5.6-terra \
    max-syntactic-refinements=10 \
    max-semantic-refinements=10 \
    timeout=600
```

A local vLLM server is not required for this configuration.

## Output

Nexus produces generated analysis artifacts and an Excel summary.

### Generated Program Artifacts

For a directly analyzed program, Nexus creates a `generated/` directory next to the input source file:

```text
generated/
    <program>.inline.c
    <program>.inline.bc
    <program>.inline.ll

    loop_information/
        <loop-id>_loop_information.json

    candidates/
        <loop-id>_candidate.json

    validators/
        validate_<loop-id>.py

    refinement_feedback/
        <loop-id>_refinement_feedback.txt
```

The generated files contain the transformed source, LLVM representations, extracted loop information, synthesized candidates, validator scripts, and refinement feedback.

### Full-Run Results

When `run_Nexus.sh` is used, reproduced benchmark trees are written under:

<!-- changes start -->
<!-- Original lines 249-249 (removed or replaced):
results/
-->
```text
results_Nexus/
    gpt-oss-20b/
    gpt-oss-120b/
    Qwen3-8B/
    Qwen3-32B/
    CodeLlama-7B-Instruct/
    Llama-3.3-70B-Instruct/
```
<!-- changes end -->

Each model directory contains a copy of the benchmark hierarchy together with the generated Nexus artifacts for the analyzed programs.

### Excel Summary

Nexus writes the experiment summary to:

<!-- changes start -->
<!-- Original lines 262-262 (removed or replaced):
results.xlsx
-->
```text
results_Nexus.xlsx
```
<!-- changes end -->

The workbook contains a separate worksheet for each LLM model.

Recorded information includes:

- program path
- total and analyzed loops
- initial verdict
- final verdict
- initial and total analysis time
- initial synthesis calls, latency, input tokens, output tokens, and cost
- syntactic-refinement calls, latency, input tokens, output tokens, and cost
- semantic-refinement calls, latency, input tokens, output tokens, and cost

The final verdict is one of:

- `terminating`
- `non-terminating`
- `unknown`
- `timeout`
- `error`

Runtime values may vary across machines and models.

## Baseline Evaluation

The repository also includes installation and execution support for the termination-analysis baselines used for comparison:

- [Athena](https://github.com/negarfathi/Athena)
- [Proton](https://github.com/kumarmadhukar/term/tree/main/proton)
- [UAutomizer](https://www.ultimate-pa.org/automizer/)
- [AProVE](https://aprove.informatik.rwth-aachen.de/)
- [CPAchecker](https://cpachecker.sosy-lab.org/)
- [2LS](https://github.com/diffblue/2LS)

Install the baselines from the repository root:

```bash
./install_baselines.sh
```

Run the baseline experiments with:

```bash
./run_baselines.sh
```

The baseline setup is isolated under `baselines/`, with per-tool installation scripts and Docker-based environments where required.
