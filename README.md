# Nexus

Nexus is an LLM-guided framework for automated termination and non-termination analysis of C programs. It extracts loop-level information from LLVM IR, asks a large language model (LLM) to synthesize a structured proof candidate, checks the candidate against a fixed grammar, validates it with Z3, and uses validation feedback to refine unsuccessful candidates.

For each target loop, Nexus attempts to synthesize either a termination witness (an inductive invariant and a ranking function) or a non-termination witness (a recurrent set). If no valid witness is obtained, the loop may remain unknown. Candidate expressions are represented as JSON abstract-syntax trees over mathematical integers, using `candidate_grammar.txt`.

## Supported LLMs

The following six local models are supported through vLLM. Use the exact model IDs shown below in the installation and execution commands.

| Model ID | Hugging Face repository | Example GPU configuration |
| --- | --- | --- |
| `gpt-oss-20b` | [openai/gpt-oss-20b](https://huggingface.co/openai/gpt-oss-20b) | 1 × L40S (48 GB) |
| `gpt-oss-120b` | [openai/gpt-oss-120b](https://huggingface.co/openai/gpt-oss-120b) | 1 × H200 (140 GB) |
| `Qwen3-8B` | [Qwen/Qwen3-8B](https://huggingface.co/Qwen/Qwen3-8B) | 1 × L40S (48 GB) |
| `Qwen3-32B` | [Qwen/Qwen3-32B](https://huggingface.co/Qwen/Qwen3-32B) | 1 × H200 (140 GB) |
| `CodeLlama-7B-Instruct` | [codellama/CodeLlama-7b-Instruct-hf](https://huggingface.co/codellama/CodeLlama-7b-Instruct-hf) | 1 × L40S (48 GB) |
| `Llama-3.3-70B-Instruct` | [meta-llama/Llama-3.3-70B-Instruct](https://huggingface.co/meta-llama/Llama-3.3-70B-Instruct) | 2 × H200 on the same node (280 GB total) |

GPT-OSS-20B, Qwen3-8B, and CodeLlama-7B-Instruct have been run on a workstation with an NVIDIA RTX 5000 Ada GPU (32 GB). The three larger models have completed short end-to-end pilot evaluations using the H200 configurations listed above on a Linux cluster. These are example configurations, not minimum memory requirements or a guarantee of proof quality. Actual memory requirements depend on the model, context length, and inference engine.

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

The local inference installer targets x86-64 Linux systems with NVIDIA CUDA-compatible GPUs. Ubuntu/Debian is the default workstation installation path. Other Linux distributions can use preinstalled or user-space build dependencies. A site-specific profile is provided for the Holland Computing Center (HCC) Swan cluster; it is optional and is not required for ordinary installations. The supplied CUDA wheel is not a native macOS or Windows installer. Other execution environments (including WSL2) require independent validation.

- C/C++ compiler with C++23 support
- LLVM and Clang development libraries and tools (`clang`, `opt`, `llvm-dis`); LLVM/Clang 18 was used on the workstation
- nlohmann JSON and libcurl development libraries
- CMake 4.0 or later and Ninja
- Git, curl, and `flock` (provided by `util-linux` on Ubuntu/Debian)
- Python 3.12 and `uv`
- NVIDIA driver compatible with the CUDA 12.9 vLLM/PyTorch environment
- Sufficient GPU memory and disk space for the selected models
- Network access for dependency and model downloads

The installer creates a Python environment in `.venv/`, installs the vLLM 0.28.0 CUDA 12.9 wheel, its PyTorch dependencies, CPU TorchCodec 0.17.0, `z3-solver`, and `huggingface-hub`. CMake fetches OpenXLSX during the build. PyTorch, Z3, OpenXLSX, and model snapshot revisions are not explicitly pinned by the installer; record the resolved versions and model revisions for reproducible experiments. The CMake build supports both an imported shared LLVM target and component-based LLVM libraries, and matches the RTTI configuration of LLVM.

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

The script installs the system and Python dependencies, builds Nexus, checks the software/GPU environment, and downloads only the selected models. The executable is created at `cmake-build-debug/Nexus`. Models are stored in `models/<model-id>/`. Existing build and Python environments are reused when possible; set `NEXUS_REBUILD=1` to perform a clean CMake build after changing compilers or dependencies. Do not rebuild a project while a runner is active.

To install Nexus and download the three smaller models:

```bash
bash install_Nexus.sh --models gpt-oss-20b Qwen3-8B CodeLlama-7B-Instruct
```

To download additional models after installing Nexus, without rebuilding or reinstalling it:

```bash
bash install_Nexus.sh --models-only --models gpt-oss-120b Qwen3-32B Llama-3.3-70B-Instruct
```

The `--models-only` option requires an existing installation. Use `--models none` to skip downloads, or `--models all` to download all six models. Check available storage before downloading the larger models. Model weights are not bundled with Nexus. Gated model repositories, including Llama-3.3-70B-Instruct, require appropriate Hugging Face access and authentication (a saved login or the `HF_TOKEN` environment variable). Do not commit access tokens to the repository.

### Other Linux systems and clusters

On Linux systems without `apt-get` or administrative privileges, first provide the build tools and development libraries listed above through the site's modules, a user-space package manager, or an administrator. Set `CC`, `CXX`, `CMAKE_PREFIX_PATH`, and compiler/linker flags as needed for the selected toolchain. Then run:

```bash
NEXUS_SKIP_SYSTEM_PACKAGES=1 bash install_Nexus.sh --models gpt-oss-20b
```

When installing in a CPU-only allocation, also set `NEXUS_SKIP_GPU_CHECK=1`. This skips both CUDA availability enforcement and `nvidia-smi`, but still checks the installed Python packages and CUDA build version. Run the actual local models on a suitable GPU allocation. For HCC Swan, the [optional site profile](#optional-hpc-example-hcc-swan) automates the tested dependency preparation.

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

1. Copies the benchmark hierarchy to `results_Nexus/<model-id>/RunN/`.
2. Starts the corresponding local vLLM server and waits for it to become ready.
3. Runs Nexus on every `.c` file in the input benchmark tree (excluding `generated/` directories), using the corresponding copy in the model results tree.
4. Saves generated artifacts, evaluation metrics, and a vLLM server log.
5. Stops the server before starting the next model.

The default experimental limits are:

```text
timeout = 600 seconds per program
max syntactic refinements = 10
max semantic refinements = 10
```

The runner uses one shared `results_Nexus.xlsx` workbook, with a worksheet named `<model-id>_RunN` for each model/repetition. `--run N` selects a positive repetition number (1..99999, subject to the Excel sheet-name limit); the default is `1`. Existing repetitions are never reset: use `--resume` for an existing run or choose a new number for a new repetition. The model name sent to vLLM and all inference/analysis settings are unchanged. For example:

```bash
bash run_Nexus.sh --run 2 --models gpt-oss-20b
bash run_Nexus.sh --run 3 --models gpt-oss-20b
```

For different benchmark subsets or inference configurations, use a separate project directory and back up prior results. The executable must be a real executable inside that project's build directory (not a symlink to a different project), because it locates its grammar, Python environment and workbook relative to its canonical path. For pilot runs, use a dedicated project copy with a small benchmark subset, or use the direct execution workflow below.

Before upgrading from the old single-run layout, archive its workbook, results, logs and checkpoints and start a fresh evaluation using the rebuilt executable. Old checkpoints are not migrated to Run1 and cannot resume the new layout.

### Resume an interrupted evaluation

```bash
bash run_Nexus.sh --resume --run 2 --models gpt-oss-20b
```

The runner writes per-model, per-run completion checkpoints under `.nexus-checkpoints/` during both normal and resume runs. `--resume` skips checkpointed programs within the selected repetition; a recorded `unknown` or `timeout` is a completed research outcome, not an infrastructure failure. A nonzero process error other than Nexus's recorded timeout (exit code 124) is reported and is eligible for retry. If the server exits unexpectedly, the runner stops. A workbook backup for the in-flight program permits recovery on the next run if saving was interrupted. The runner reports a nonzero status if retryable process errors remain; inspect `.nexus-checkpoints/<model-id>/RunN/errors.tsv` for the error history. A model or transport problem reported internally as a completed Nexus verdict cannot always be distinguished from a research outcome by exit status alone; inspect the saved diagnostics when necessary.

Resume is intended for the **same model and repetition in the same project directory**. Keep the input files, model snapshot, runtime dependencies, GPU configuration and inference settings unchanged. The runner checks a signature of the run ID, executable, grammar, runner, input files, model configuration and effective inference options; it does not hash model weights or verify all runtime library versions. Do not edit or replace the workbook, results, or checkpoints during an experiment. If moving or copying results, preserve the entire checkpoint directory and workbook together for archival purposes, but start a fresh evaluation in the new project location. Existing results made with an older runner are not automatically treated as completed in the new layout. Back up the workbook, result directories and checkpoints before rerunning. The checkpoint mechanism does not change the Excel schema or Nexus's analysis algorithm.

A project-level `flock` lock prevents overlapping runner instances from writing to the same workbook. Do not run multiple Nexus processes against the same workbook concurrently. Cross-node locking depends on the shared filesystem; submit jobs sequentially when sharing a project. The optional Swan launcher also serializes its submitted jobs per project.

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

## Running on a Slurm cluster

The same `install_Nexus.sh` and `run_Nexus.sh` are used on workstations and clusters. Install the dependencies in an appropriate compute allocation, keep the project on storage visible to compute nodes, and run the local-model runner inside a GPU job. Use site-specific module names, partitions, memory, GPU requests and walltime limits. For example, a generic batch script might contain the following (adapt resources and environment activation to the site):

```bash
#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --gres=gpu:1
#SBATCH --cpus-per-task=8
#SBATCH --mem=128G
#SBATCH --time=1-00:00:00

set -e
# Load the site's required compiler/dependency environment here.
cd "$SLURM_SUBMIT_DIR"
bash run_Nexus.sh --resume --models gpt-oss-120b
```

Submit with `sbatch` after selecting a suitable GPU partition and GPU type. The model in this example requires adequate GPU memory, such as a single H200. For Llama-3.3-70B-Instruct, request two suitable GPUs on the same node. Use independent project directories for simultaneous jobs, or scheduler dependencies for jobs that share a workbook. Slurm allocations and model serving are separate from Nexus's per-program analysis timeout.

### Optional HPC example: HCC Swan

Researchers with access to the University of Nebraska's [Holland Computing Center](https://hcc.unl.edu/docs/) can use the included Swan profile. It is not a prerequisite for Nexus. The profile uses Anaconda 25.3, Clang/LLVM 18, GCC 14, and a Conda dependency environment under `$NRDSTOR/nexus-deps`, with model and Python caches under `$WORK` or `$NRDSTOR`. These module/toolchain versions reflect the environment used for the H200 pilot. If the cluster changes, adjust the profile or use the generic installation path. The automated installer and batch launcher should be validated with a short pilot before a production evaluation.

From the login node, obtain a CPU allocation for installation and downloads:

```bash
srun --partition=batch --qos=short --nodes=1 --ntasks=1 \
    --cpus-per-task=8 --mem=32G --time=03:00:00 --pty bash
```

In the allocation, clone or enter a project in shared working storage, then install:

```bash
cd "$WORK"
git clone https://github.com/negarfathi/Nexus.git
cd Nexus
NEXUS_PLATFORM=swan bash install_Nexus.sh --models gpt-oss-120b Qwen3-32B
```

Omit `git clone` if the project is already present. The profile loads the modules, creates or reuses the Conda dependency environment, configures the GCC toolchain and Conda linker paths, builds Nexus, and installs the Python packages. It does not require `sudo` and defers GPU availability checks to execution. `NEXUS_PLATFORM=auto` (the default) detects typical Swan hostnames or the Swan cluster name. Optional site overrides: `NEXUS_SWAN_CONDA_ENV`, `NEXUS_SWAN_GCC_ROOT`, and standard cache environment variables.

For a gated model, request access on Hugging Face and use a read token if required. For example, from the CPU allocation:

```bash
read -rsp 'Hugging Face token: ' HF_TOKEN; echo
export HF_TOKEN
NEXUS_PLATFORM=swan bash install_Nexus.sh --models-only --models Llama-3.3-70B-Instruct
unset HF_TOKEN
```

Do not commit tokens, model weights, environments, caches, result files, or checkpoint directories. Exit the compute allocation after installation, then submit from the project's root on the login node:

```bash
bash run_Nexus_Swan.slurm --models \
    gpt-oss-120b:3 Qwen3-32B:1 Llama-3.3-70B-Instruct:1 \
    gpt-oss-20b:1 Qwen3-8B:1 CodeLlama-7B-Instruct:1
```

The launcher calls `sbatch` itself, requests one H200 and 128 GB RAM for GPT-OSS-120B or Qwen3-32B, two H200s and 256 GB RAM for Llama-3.3-70B-Instruct, and one L40S and 128 GB RAM for each smaller model by default. It requests eight CPU cores. These resource choices are starting configurations, not minimum requirements. The three large-model configurations have completed pilot tests. The launcher uses a project-wide Slurm `singleton` dependency and chains the jobs in each multi-job submission using `afterok`. With `--models MODEL:COUNT`, the count specifies the total number of repetitions for that model, not the number of new repetitions; jobs are submitted in model-major order (all repetitions of one model before the next).

For an exact sequence of model/repetition pairs, use `--plan MODEL:RUN`. Run IDs are explicit, pairs must be unique, and entries are submitted in the given order. For example, a fresh four-model, three-repetition evaluation can use:

```bash
bash run_Nexus_Swan.slurm --plan \
    gpt-oss-120b:1 gpt-oss-120b:2 gpt-oss-120b:3 \
    gpt-oss-20b:1 gpt-oss-20b:2 gpt-oss-20b:3 \
    Qwen3-32B:1 Llama-3.3-70B-Instruct:1 \
    Qwen3-32B:2 Llama-3.3-70B-Instruct:2 \
    Qwen3-32B:3 Llama-3.3-70B-Instruct:3
```

Both multi-job modes use resume mode: completed checkpoints are skipped, incomplete runs continue, and new runs start from scratch. To continue a partially completed experiment without revisiting an already processed repetition (including its retryable errors), explicitly omit that model/run pair from the plan. For example, use the plan above without `gpt-oss-120b:1` if Run1 has already been processed and its results are to be preserved. The launcher refuses to submit another plan or single job while this project's Slurm jobs are active. If a job fails, later dependent jobs are canceled by Slurm; after all jobs have ended, inspect the failure and submit the appropriate remaining pairs. Completed repetitions included in a resumed plan may still receive jobs that skip their checkpointed benchmarks and retry errors. To add just Run4, use `bash run_Nexus_Swan.slurm gpt-oss-120b --run 4`. Do not invoke it as `sbatch run_Nexus_Swan.slurm MODEL` or submit a nested job from a compute allocation.

#### Reservation and GPU options

- `NEXUS_SWAN_ALL_H200=0` (default) preserves the model-specific GPU mapping; `NEXUS_SWAN_ALL_H200=1` requests H200 for every model, preserving GPU counts and RAM requests.
- `NEXUS_SWAN_RESERVATION` specifies an HCC-provided H200 reservation. The launcher adds `--reservation` only to H200 jobs; L40S jobs remain in the general queue unless overridden by external Slurm settings.
- `NEXUS_SWAN_RESERVATION_TIME_MIN` optionally adds `--time-min` to reserved H200 jobs. This permits Slurm to shorten an allocation for backfill; it does not guarantee enough time to finish a repetition. Leave it unset to request the full walltime.
- `NEXUS_SWAN_TIME` sets walltime (default seven days). For a pilot, use a shorter walltime, for example `NEXUS_SWAN_TIME=02:00:00 bash run_Nexus_Swan.slurm gpt-oss-120b` in a dedicated project with a small benchmark set.

For an all-H200 reservation, set the following variables before submitting the desired plan (replace the placeholders with your actual allocation details):

```bash
unset SBATCH_RESERVATION SBATCH_TIME_MIN
export NEXUS_SWAN_ALL_H200=1
export SBATCH_ACCOUNT=YOUR_ACCOUNT
export NEXUS_SWAN_RESERVATION=YOUR_RESERVATION
export NEXUS_SWAN_TIME=7-00:00:00
export NEXUS_SWAN_RESERVATION_TIME_MIN=02:00:00
```

Check the reservation, node resources and actual assigned walltime with `scontrol` and `squeue` before and after submitting. Ordinary shared GPU access does not require a dedicated reservation. For an interrupted Run2, use `bash run_Nexus_Swan.slurm gpt-oss-120b --run 2 --resume` after the project jobs have ended, retaining the same GPU and inference configuration. The seven-day walltime is a scheduler limit, not a predicted runtime. GPU changes may affect runtime and timeout-dependent outcomes; validate new model/GPU combinations before production use.

#### Benchmark errors and job dependencies

The analysis runner still returns a nonzero status when retryable benchmark errors remain. The Swan worker captures the runner's output and, for exit code 1 only, recognizes a fully processed **888-benchmark** repetition with recorded retryable errors if the following checks pass:

- Exactly one model summary accounts for all 888 inputs (`completed + skipped + retryable_errors`) and reports at least one retryable error.
- The expected model/run completion footer is present at the end of the captured output.
- No in-flight workbook transaction (`.pending`) remains, and the expected `errors.tsv` and run result directory exist.
- `results_Nexus.xlsx` passes ZIP integrity checks and contains the expected `<model-id>_RunN` worksheet.

Only in that case does the worker convert the runner's exit code 1 to exit code 0, allowing the next `afterok` job to start. Other nonzero exit codes, output capture failures, or unsuccessful completion checks retain failure behavior. This exception is intentionally limited by the hard-coded count of 888 inputs; smaller pilot runs and collections with other input counts do not receive this special handling. The checks do not validate every worksheet row or establish the correctness of every verdict. A successful Slurm status can therefore coexist with benchmark errors: inspect `.nexus-checkpoints/<model-id>/RunN/errors.tsv`, the run log and the workbook when reporting results. Error benchmarks remain eligible for retry if the same repetition is explicitly resumed. No analysis algorithm, timeout, refinement limit, checkpoint format or inference configuration is changed by this worker-side policy. The full chained execution should be validated on Swan before relying on this policy for a new production evaluation.

The launcher selects a local vLLM port from the Slurm job ID unless `NEXUS_PORT` is set. Monitor jobs with `squeue -u "$USER"`; batch logs are written to `slurm_logs/<job-id>-<model-id>-RunN.log`. Batch jobs continue independently of the submitting terminal. Download the results and checkpoint directory from shared storage when finished; cluster work storage may be subject to purge policies. See [HCC GPU job submission](https://hcc.unl.edu/docs/submitting_jobs/submitting_gpu_jobs/) and [partition limits](https://hcc.unl.edu/docs/submitting_jobs/partitions/).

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

Replace `llm-model` with the ID served by vLLM. Direct executable calls retain the original unnumbered model worksheet unless an optional final `run-id=N` argument is supplied. Direct calls do not create runner checkpoints or copy inputs; use the runner for independent repetitions and do not write to the same workbook concurrently. For manual Qwen or Llama runs, set `NEXUS_STRUCTURED_OUTPUT_BACKEND=xgrammar` and `NEXUS_DISABLE_JSON_WHITESPACE=1` in the Nexus client environment as well, so the diagnostic log records the matching server settings. These variables configure the server through the runner, but do not reconfigure a manually launched server. Leave `NEXUS_MAX_OUTPUT_TOKENS` unset to use the default completion budget. The model-specific request settings are applied by the C++ implementation. Stop the server when finished.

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

The batch runner stores the copied benchmarks and generated artifacts separately for each selected model and repetition:

```text
results_Nexus/
    <model-id>/
        RunN/
            <benchmark hierarchy and generated artifacts>
            vllm.log
```

Each model/repetition has its own server log. A resume that restarts the server preserves the previous log with a timestamped suffix. Slurm launcher logs are separate in `slurm_logs/`. Completion checkpoints and retryable error history are stored in `.nexus-checkpoints/<model-id>/RunN/`; the in-flight workbook transaction remains shared at the checkpoint root.

### Excel summary

Nexus records evaluation results in `results_Nexus.xlsx` at the project root. The workbook contains a separate worksheet for each evaluated model and run (for example, `gpt-oss-120b_Run2`). All 52 columns remain unchanged. Recorded metrics include program paths, loop counts, initial and final verdicts, analysis times, synthesis and refinement calls, LLM latency, input/output token usage, and cost fields.

The final verdict is `terminating`, `non-terminating`, `unknown`, `timeout`, or `error`. Runtime and model outputs may vary across machines and repetitions. Token usage for interrupted or timed-out requests may be unavailable when the server does not return a completed response. Ground-truth fields in the current recorder may be blank; use the benchmark metadata to determine the expected verdict when evaluating accuracy. Do not interpret `unknown` as a proof of the opposite verdict.

### Copy results from a remote machine

After the relevant jobs finish, copy `results_Nexus.xlsx`, `results_Nexus/`, `.nexus-checkpoints/`, and (if used) `slurm_logs/` to a durable backup. For example, from a remote project directory:

```bash
tar -czf nexus-results.tar.gz results_Nexus.xlsx results_Nexus .nexus-checkpoints
```

Then from the local computer, using the actual account, host and remote project path:

```bash
scp user@cluster.example.edu:/path/to/Nexus/nexus-results.tar.gz .
```

Do not archive or transfer the large `models/` directory or `.venv/` unless needed. Keep code, model revisions and configuration information for reproducibility.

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

### Independent Swan workspaces and opportunistic GPU access

To run independent model chains concurrently, use a separate **physical project directory** for each chain. The runner and launcher deliberately retain project-local locks and `singleton`/`afterok` dependencies. These serialize jobs within one project, not across different canonical project paths. A single workbook must never have multiple writers.

Each workspace needs its own `run_Nexus.sh`, launcher, candidate grammar, **physical copy of the installed Linux executable** at `cmake-build-debug/Nexus`, and benchmark tree (including supporting files; exclude `generated` directories). Do not link the executable to another project: the C++ program derives its workbook location from its canonical executable path. `models/` and `.venv/` may point to an existing installation if it remains immutable for the entire evaluation; do not reinstall, rebuild, or update packages/models in that installation while any workspace uses them. Keep each workspace's `results_Nexus`, workbook, checkpoint directory and logs separate. Use a fresh workspace for a new chain, not a relocated checkpoint: the experiment identity includes the canonical project path and input paths. Do not edit `run_Nexus.sh` or benchmark inputs during a resumable run. A copy of the source is not needed to run an already-built executable; ensure its dynamic libraries and embedded toolchain paths remain available on compute nodes.

The launcher accepts `NEXUS_SWAN_PARTITION=gpu` (default) or `NEXUS_SWAN_PARTITION=guest_gpu`. Guest mode requires resume (`--plan`, `--models`, or explicit `--resume`), requests `--requeue`, and rejects reservation/time-min overrides. Logs are appended across attempts rather than overwritten. The previous 888-benchmark error-handling policy remains unchanged. HCC documents that guest jobs may be killed and restarted when owners reclaim their nodes; verify recovery on a disposable small input set before production. See https://hcc.unl.edu/docs/submitting_jobs/partitions/ and https://hcc.unl.edu/docs/submitting_jobs/partitions/swan_available_partitions/ . The exact GPU availability, queue time and preemption frequency are not guaranteed. Prefer `gpu` for uninterrupted general access where available; use `NEXUS_SWAN_ALL_H200=1` to preserve H200 across repetitions. For a reserved chain, use `gpu` with a valid reservation and account. Clear inherited `SBATCH_RESERVATION`, `SBATCH_TIME_MIN` and other conflicting `SBATCH_*` variables before submission. Keep vLLM's job-derived port; avoid a globally fixed `NEXUS_PORT`. Use per-workspace compilation caches if necessary to isolate concurrent jobs.

In each workspace, submit only its intended model/run pairs, e.g. `bash run_Nexus_Swan.slurm --plan Qwen3-32B:1 Qwen3-32B:2 Qwen3-32B:3`. Each chain advances independently after success. If interrupted and all jobs for that workspace have ended, inspect `sacct`, the most recent log, and the workbook; resubmit only unfinished and unstarted run IDs from the **same** workspace, with the same settings. Requeue may repeat an in-flight benchmark; appended `Runtime:`/`Verdict:` lines are not a unique benchmark count. Use checkpoint markers and verified workbook program paths instead. Report benchmark-level timeouts/errors separately from Slurm job state and record hardware, requeues and elapsed time. Archive the independent workbooks, results, checkpoints and logs and combine copies offline for analysis; do not merge live workbooks. No algorithm, refinement limits, timeout, model weights, or inference settings are intentionally changed by the launcher partition option. Live parallel execution and preemption recovery must still be validated on the target system.


### Two independent chains on one reserved H200 node

A reservation of a node containing two H200 devices can accommodate two one-GPU jobs when Slurm permits the allocation and CPU/RAM requirements fit. Use separate physical workspaces as described above. Submit both chains with `NEXUS_SWAN_PARTITION=gpu`, `NEXUS_SWAN_ALL_H200=1`, the same valid `NEXUS_SWAN_RESERVATION`, and the appropriate account. Preserve Slurm's GPU visibility; do not assign a physical GPU manually. Each chain retains its own `singleton` and `afterok` dependencies. For the current experiment, retain the existing GPT chain in its original workspace, run Qwen in a new workspace, then run Llama (two GPUs) only after both chains complete. The personal `nexus_reserved.sh` helper is specific to the current reservation and existing job IDs. It copies inputs and the Linux executable, shares only the immutable installed environment and model tree, and uses workspace-specific caches. The reserved-isolation worker mode selects a separate port range from the existing GPT job IDs, checks CUDA visibility and H200 type, and tests the local TCP port before starting. This is a preflight, not a substitute for observing the two live jobs and verifying isolation on the actual cluster. Keep timeouts, refinement limits and model settings unchanged. Record concurrent execution and shared-node contention when interpreting runtimes.
