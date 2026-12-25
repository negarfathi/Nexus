# Nexus

Nexus is an LLM-guided framework for automated termination and non-termination analysis of C programs. It combines loop-level program representations, template-free witness synthesis, formal validation, and iterative refinement to construct and check termination and non-termination witnesses.

Nexus consists of the following components:

- loop information extraction from LLVM IR,
- synthesis of inductive invariants and ranking functions for termination, and recurrent sets for non-termination,
- syntactic and semantic validation of synthesized candidates, and
- refinement of invalid candidates using validation feedback.

Candidate expressions are represented as JSON abstract syntax trees over mathematical integers according to the grammar in `candidate_grammar.txt`.

Nexus supports the following local LLMs:

| Model | Model ID | Hugging Face repository |
| --- | --- | --- |
| GPT-OSS-20B | `gpt-oss-20b` | [openai/gpt-oss-20b](https://huggingface.co/openai/gpt-oss-20b) |
| Qwen3-8B | `qwen3-8b` | [Qwen/Qwen3-8B](https://huggingface.co/Qwen/Qwen3-8B) |
| CodeLlama-7B-Instruct | `codellama-7b-instruct` | [codellama/CodeLlama-7b-Instruct-hf](https://huggingface.co/codellama/CodeLlama-7b-Instruct-hf) |
| GPT-OSS-120B | `gpt-oss-120b` | [openai/gpt-oss-120b](https://huggingface.co/openai/gpt-oss-120b) |
| Qwen3-32B | `qwen3-32b` | [Qwen/Qwen3-32B](https://huggingface.co/Qwen/Qwen3-32B) |
| Llama-3.3-70B-Instruct | `llama-3.3-70b-instruct` | [meta-llama/Llama-3.3-70B-Instruct](https://huggingface.co/meta-llama/Llama-3.3-70B-Instruct) |

The supported commercial model IDs are:

- `gpt-6.1-terra`
- `gpt-6.2-sol`
- `gpt-6.3-astra`

The artifact also supports the following baseline tools:

- **LLM-based:** RAINFALL and Loopy.
- **Non-LLM-based:** Athena, MuVal, UAutomizer, AProVE, CPAchecker, 2LS, and PROTON.

## Requirements

Nexus targets x86-64 Linux (Ubuntu 24.04) and uses the following dependencies:

- Bash, Git, and curl
- LLVM and Clang 18
- C++23-compatible compiler
- CMake 4 and Ninja
- Python 3.12
- nlohmann JSON, libcurl, OpenXLSX, Z3, and openpyxl
- NVIDIA GPU(s), CUDA-compatible drivers, and vLLM for local LLM execution
- Docker Engine and buildx for baseline execution

The smaller local models (GPT-OSS-20B, Qwen3-8B, and CodeLlama-7B-Instruct) have been run on an NVIDIA RTX 5000 Ada GPU with 32 GB of memory. GPT-OSS-120B and Qwen3-32B have been evaluated on H200 GPUs (140 GB), and Llama-3.3-70B-Instruct on two H200 GPUs on the same node. These are example hardware configurations rather than minimum requirements.

Commercial model execution requires authorized API access and available credits, but does not require local model weights or a GPU. The installation scripts download dependencies and selected models; network access, sufficient disk space, and system-package installation permissions are required. Docker must be accessible for baseline installation and execution.

## Installation

Clone the repository:

```bash
git clone https://github.com/negarfathi/Nexus.git
cd Nexus
```

All installation and execution commands below are issued from the repository root.

Both installers display the current installation step and its result. Detailed package, build, and Docker output is retained in the private log printed at the start of installation (under `.install_logs/`). Model downloads and native build progress remain visible. If a step fails, installation stops and the log path and recent diagnostics are displayed. The same command can be rerun after resolving the error.

Example installation output:

```text
Installing Nexus
Log: /path/to/Nexus/.install_logs/nexus-XXXXXXXX.log
System dependencies ...
[OK] System dependencies
Nexus build ...
[OK] Nexus build
[1/3] Downloading gpt-oss-20b ...
[OK] gpt-oss-20b ready
...
Installation completed successfully.
```

A model is reported ready only after its download/check completes; existing cached files may be reused.

### Install Nexus

Nexus is installed through `install_Nexus.sh`, which builds the executable, creates the Python environment, and downloads the selected local models.

```text
bash install_Nexus.sh [--models-only] [--models MODEL ... | none | all]
```

Arguments:

- `--models`: Local model IDs separated by spaces. Use `none` to skip model downloads or `all` to download all six local models.
- `--models-only`: Add selected local models to an existing installation without rebuilding the Nexus executable. Must precede `--models`.
- `--help`: Display the installation options.

To install Nexus without downloading local models (for commercial API execution):

```bash
bash install_Nexus.sh --models none
```

The same installation can be performed using `bash install_Nexus.sh` without arguments.

To install Nexus with the three smaller local models:

```bash
bash install_Nexus.sh --models gpt-oss-20b qwen3-8b codellama-7b-instruct
```

To install Nexus with the three larger local models:

```bash
bash install_Nexus.sh --models gpt-oss-120b qwen3-32b llama-3.3-70b-instruct
```

To install Nexus with all six local models (commercial models do not require installation):

```bash
bash install_Nexus.sh --models all
```

To install Nexus with a specific model:

```bash
bash install_Nexus.sh --models gpt-oss-20b
```

To add models after Nexus has already been installed:

```bash
bash install_Nexus.sh --models-only --models qwen3-8b
```

The native executable is installed at `cmake-build/Nexus`, the Python environment at `.venv/`, and the selected local models under `models/`. The installer uses a Debug CMake build in `cmake-build/`; CLion can independently use its default `cmake-build-debug/` directory. Do not rename an existing CMake build directory: configure a fresh build instead. Authenticate with Hugging Face if access to a selected model repository is restricted.

### Configure Commercial Models

Commercial models do not need to be downloaded or passed to the installation script. To use them, set the API key in the execution terminal:

```bash
read -rs -p "OpenAI API key: " OPENAI_API_KEY
echo
export OPENAI_API_KEY
```

Alternatively, the key can be stored in a private regular file, `~/.nexus-commercial-api-key`, owned by the user with permissions set to 600. Do not commit credentials.

Commercial execution incurs API costs. Use the optional `--budget` argument to monitor cumulative estimated spending for the selected runs. This is not a hard billing cap; monitor actual provider usage and apply appropriate account-level spending controls.

### Install Baselines

Baseline tools are installed through `install_baselines.sh`.

```text
bash install_baselines.sh [--tools TOOL ... | all]
```

Arguments:

- `--tools`: Names of baseline tools separated by spaces. Options: `RAINFALL`, `Loopy`, `Athena`, `MuVal`, `UAutomizer`, `AProVE`, `CPAchecker`, `2LS`, `PROTON`, and `all`.
- `--help`: Display the installation options.

To install all baseline tools:

```bash
bash install_baselines.sh --tools all
```

The installer also installs all tools when no arguments are provided.

To install only the LLM-based baselines:

```bash
bash install_baselines.sh --tools RAINFALL Loopy
```

To install only the non-LLM-based baselines:

```bash
bash install_baselines.sh --tools Athena MuVal UAutomizer AProVE CPAchecker 2LS PROTON
```

To install a specific baseline:

```bash
bash install_baselines.sh --tools Loopy
```

The script installs the selected Docker images and Python controller dependencies. Athena and MuVal share the CoAR installer and appear as a single installation step when both are selected. Each selected installer runs in order; a failed step stops installation. For local LLM-based baselines, first install the selected models through `install_Nexus.sh`. Commercial LLM-based baselines require API credentials but no local model weights or native Nexus build.

## Benchmarks

Nexus and the baselines use C programs located under the repository's root `benchmarks/` directory. Place the desired benchmark collection in this directory, preserving its structure and any required supporting files.

- **Demo:** Analyze a single C program specified by its path.
- **Full:** Analyze all C programs under `benchmarks/`, recursively, excluding generated directories. The number of benchmarks is not fixed.

Set the following variable to an existing C file for the demo commands:

```bash
DEMO="$(find benchmarks -type f -name '*.c' -not -path '*/generated/*' -print -quit)"
echo "$DEMO"
```

Alternatively, assign the path of any desired C program to `DEMO`. A demonstration using a file outside `benchmarks/` treats that file as a standalone input.

## Nexus Execution

Nexus is executed through `run_Nexus.sh`, which supports model selection, repeated runs, syntactic and semantic refinement limits, benchmark timeouts, demo and full execution, resuming, and overwriting results.

```text
bash run_Nexus.sh \
    --models MODEL:COUNT [MODEL:COUNT ...] \
    --syntactic-refinements N \
    --semantic-refinements N \
    --timeout SECONDS \
    (--demo PATH | --full) \
    (--resume | --overwrite) \
    [--budget USD]
```

Arguments:

- `--models`: Model IDs and corresponding run counts. For example, `gpt-oss-120b:3` requests three independent runs (Run1, Run2, and Run3). List each model ID and run count explicitly. There is no execution shortcut or default run count. Commercial selections incur API charges.
- `--syntactic-refinements`: Maximum number of syntactic refinement attempts per target loop.
- `--semantic-refinements`: Maximum number of semantic refinement attempts per target loop.
- `--timeout`: Analysis timeout per benchmark, in seconds.
- `--demo`: Path to the single C program to analyze.
- `--full`: Analyze all C programs under `benchmarks/`.
- `--resume`: Skip completed runs and continue incomplete runs, or start missing runs.
- `--overwrite`: Delete the selected previous runs and execute them again.
- `--budget`: Optional cumulative estimated spending limit in USD for selections containing commercial models.
- `--help`: Display the execution options.

Specify all refinement limits and timeouts explicitly; run counts are required as part of every model/tool selection. Refinement limits may be zero. Choose exactly one of `--demo` and `--full`, and exactly one of `--resume` and `--overwrite`. The model IDs and their run counts determine the execution order. All runs execute sequentially, one benchmark at a time.

### Demo Run

To run Nexus on a single C program using GPT-OSS-20B:

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 \
    --syntactic-refinements 10 \
    --semantic-refinements 10 \
    --timeout 600 \
    --demo "$DEMO" --resume
```

To run the same demo using the three smaller local models:

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 qwen3-8b:1 codellama-7b-instruct:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --demo "$DEMO" --resume
```

The model selection can also be replaced with any of the larger, commercial, or combined model selections below. Demo uses the same analysis as Full, but on one program, with results stored separately.

### Full Run

To run one model three times:

```bash
bash run_Nexus.sh \
    --models gpt-oss-120b:3 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run the three smaller local models once each:

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 qwen3-8b:1 codellama-7b-instruct:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run the three larger local models once each:

```bash
bash run_Nexus.sh \
    --models gpt-oss-120b:1 qwen3-32b:1 llama-3.3-70b-instruct:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run all six local models:

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 qwen3-8b:1 codellama-7b-instruct:1 \
             gpt-oss-120b:1 qwen3-32b:1 llama-3.3-70b-instruct:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run the three commercial models (billable API requests):

```bash
bash run_Nexus.sh \
    --models gpt-6.1-terra:1 gpt-6.2-sol:1 gpt-6.3-astra:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run a local and a commercial model in the same command:

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 gpt-6.2-sol:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run all nine local and commercial models once each (including billable API requests):

```bash
bash run_Nexus.sh \
    --models gpt-oss-20b:1 qwen3-8b:1 codellama-7b-instruct:1 \
             gpt-oss-120b:1 qwen3-32b:1 llama-3.3-70b-instruct:1 \
             gpt-6.1-terra:1 gpt-6.2-sol:1 gpt-6.3-astra:1 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To run every listed model three times, change each `:1` to `:3` (27 sequential runs). Models run in the order listed, and each model's selected runs complete before the next model starts. Ensure the local models are installed and that the hardware can load them; configure an authorized API key before selecting commercial models.

To perform a demo with any of these selections, replace `--full` with `--demo "$DEMO"`. Adjust the run counts and analysis settings as needed. The `all` option is available only for installation, not execution. Every execution must name its models and run counts explicitly.

### Monitor Nexus Execution

From another terminal in the same repository, use the following commands to check the latest demo or full execution:

```bash
bash run_Nexus.sh --demo "$DEMO" --status
bash run_Nexus.sh --full --status
```

To refresh the status every two seconds on Linux:

```bash
watch -n 2 -x bash run_Nexus.sh --demo "$DEMO" --status
watch -n 2 -x bash run_Nexus.sh --full --status
```

The execution terminal already displays each benchmark as it starts and its verdict and runtime after the result is committed. Use the status commands in a second terminal for a progress summary.

For demo monitoring, set `DEMO` in the second terminal to the same program path used in the execution terminal.

## Baseline Execution

Baseline tools are executed through `run_baselines.sh`, which supports tool selection, model selection for LLM-based tools, repeated runs, benchmark timeouts, demo and full execution, resuming, and overwriting results.

```text
bash run_baselines.sh \
    --tools TOOL[:MODEL]:COUNT [TOOL[:MODEL]:COUNT ...] \
    --timeout SECONDS \
    (--demo PATH | --full) \
    (--resume | --overwrite) \
    [--budget USD]
```

Arguments:

- `--tools`: Baseline tools, associated models (for LLM-based tools), and run counts. Use `TOOL:MODEL:COUNT` for RAINFALL and Loopy, and `TOOL:COUNT` for non-LLM-based tools. List every desired tool–model configuration and its run count explicitly. Commercial selections incur API charges.
- `--timeout`: Analysis timeout per benchmark, in seconds.
- `--demo`: Path to the single C program to analyze.
- `--full`: Analyze all C programs under `benchmarks/`.
- `--resume`: Skip completed runs and continue incomplete runs, or start missing runs.
- `--overwrite`: Delete the selected previous runs and execute them again.
- `--budget`: Optional cumulative estimated spending limit in USD for selections containing commercial LLM-based runs.
- `--help`: Display the execution options.

For example, `Loopy:gpt-oss-20b:3` requests three Loopy runs using GPT-OSS-20B, whereas `Athena:3` requests three Athena runs without an LLM. Baselines preserve their original algorithms and internal refinement settings; Nexus-specific refinement limits do not apply. All combinations and repetitions execute sequentially. Explicitly list the desired tool–model combinations and run counts; `all` is installation-only.

### Demo Run

To run one LLM-based and one non-LLM-based baseline on a single C program:

```bash
bash run_baselines.sh \
    --tools Loopy:gpt-oss-20b:1 Athena:1 \
    --timeout 600 --demo "$DEMO" --resume
```

To run all baseline tools, using the three smaller local models for RAINFALL and Loopy:

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-oss-20b:1 RAINFALL:qwen3-8b:1 RAINFALL:codellama-7b-instruct:1 \
            Loopy:gpt-oss-20b:1 Loopy:qwen3-8b:1 Loopy:codellama-7b-instruct:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --demo "$DEMO" --resume
```

This runs thirteen tool–model configurations on the selected program. Any of the Full selections below can also be executed in Demo mode.

### Full Run

To run a specific baseline twice:

```bash
bash run_baselines.sh \
    --tools Loopy:gpt-oss-20b:2 \
    --timeout 600 --full --resume
```

To run all non-LLM-based baselines:

```bash
bash run_baselines.sh \
    --tools Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

To run all baselines with the three smaller local models:

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-oss-20b:1 RAINFALL:qwen3-8b:1 RAINFALL:codellama-7b-instruct:1 \
            Loopy:gpt-oss-20b:1 Loopy:qwen3-8b:1 Loopy:codellama-7b-instruct:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

To run all baselines with the three larger local models:

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-oss-120b:1 RAINFALL:qwen3-32b:1 RAINFALL:llama-3.3-70b-instruct:1 \
            Loopy:gpt-oss-120b:1 Loopy:qwen3-32b:1 Loopy:llama-3.3-70b-instruct:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

To run all baselines with all six local models:

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-oss-20b:1 RAINFALL:qwen3-8b:1 RAINFALL:codellama-7b-instruct:1 \
            RAINFALL:gpt-oss-120b:1 RAINFALL:qwen3-32b:1 RAINFALL:llama-3.3-70b-instruct:1 \
            Loopy:gpt-oss-20b:1 Loopy:qwen3-8b:1 Loopy:codellama-7b-instruct:1 \
            Loopy:gpt-oss-120b:1 Loopy:qwen3-32b:1 Loopy:llama-3.3-70b-instruct:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

To run all baselines with the three commercial models (billable API requests):

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-6.1-terra:1 RAINFALL:gpt-6.2-sol:1 RAINFALL:gpt-6.3-astra:1 \
            Loopy:gpt-6.1-terra:1 Loopy:gpt-6.2-sol:1 Loopy:gpt-6.3-astra:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

To run one LLM-based baseline with both a local model and a commercial model:

```bash
bash run_baselines.sh \
    --tools Loopy:gpt-oss-20b:1 Loopy:gpt-6.2-sol:1 \
    --timeout 600 --full --resume
```

To run only Loopy with all nine local and commercial models (including billable API requests):

```bash
bash run_baselines.sh \
    --tools Loopy:gpt-oss-20b:1 Loopy:qwen3-8b:1 Loopy:codellama-7b-instruct:1 \
            Loopy:gpt-oss-120b:1 Loopy:qwen3-32b:1 Loopy:llama-3.3-70b-instruct:1 \
            Loopy:gpt-6.1-terra:1 Loopy:gpt-6.2-sol:1 Loopy:gpt-6.3-astra:1 \
    --timeout 600 --full --resume
```

To run all baseline tools with every applicable local and commercial model (including billable API requests):

```bash
bash run_baselines.sh \
    --tools RAINFALL:gpt-oss-20b:1 RAINFALL:qwen3-8b:1 RAINFALL:codellama-7b-instruct:1 \
            RAINFALL:gpt-oss-120b:1 RAINFALL:qwen3-32b:1 RAINFALL:llama-3.3-70b-instruct:1 \
            RAINFALL:gpt-6.1-terra:1 RAINFALL:gpt-6.2-sol:1 RAINFALL:gpt-6.3-astra:1 \
            Loopy:gpt-oss-20b:1 Loopy:qwen3-8b:1 Loopy:codellama-7b-instruct:1 \
            Loopy:gpt-oss-120b:1 Loopy:qwen3-32b:1 Loopy:llama-3.3-70b-instruct:1 \
            Loopy:gpt-6.1-terra:1 Loopy:gpt-6.2-sol:1 Loopy:gpt-6.3-astra:1 \
            Athena:1 MuVal:1 UAutomizer:1 AProVE:1 CPAchecker:1 2LS:1 PROTON:1 \
    --timeout 600 --full --resume
```

The six-local-model selection includes nineteen configurations (twelve LLM-based combinations and seven non-LLM-based tools). The combined local and commercial selection above includes twenty-five configurations. RAINFALL finishes its selected models and runs before Loopy, followed by the seven non-LLM-based tools in the listed order. Non-LLM-based tools run once for each requested repetition, not once per model. Change every `:1` to `:3` for three repetitions of each configuration (75 sequential runs).

To execute the examples in Demo mode, replace `--full` with `--demo "$DEMO"`. Use `--budget USD` if a commercial selection should have an optional estimated spending limit.

### Monitor Baseline Execution

From another terminal in the same repository, check the latest demo or full execution:

```bash
bash run_baselines.sh --demo "$DEMO" --status
bash run_baselines.sh --full --status
```

To refresh the status every two seconds:

```bash
watch -n 2 -x bash run_baselines.sh --demo "$DEMO" --status
watch -n 2 -x bash run_baselines.sh --full --status
```

The execution terminal already displays individual benchmark progress. For demo monitoring, set `DEMO` in the second terminal to the same program path used in the execution terminal.

### Execution Output and Status

The execution terminal displays the mode, analysis settings, and current tool, model (if applicable), and run. Each benchmark is identified by its relative path and position in the run. In an interactive terminal the final verdict and runtime are appended to the start line; when output is redirected, start and completion are printed on separate lines. A run summary is printed after all its results are verified and committed.

Example Nexus execution output:

```text
Nexus | Full | Resume
Syntactic: 10 | Semantic: 10 | Timeout: 600 s
888 benchmarks per run | 3 sequential runs

=== Nexus | gpt-oss-120b | Run1 | Selection 1/3 ===
[001/888] suite/example1.c ... terminating | runtime: 12.350 s
[002/888] suite/example2.c ... non-terminating | runtime: 8.420 s
[003/888] suite/example3.c ...
```

Example baseline execution output:

```text
Baselines | Full | Resume
Timeout: 600 s
888 benchmarks per run | 3 sequential runs

=== Loopy | gpt-oss-120b | Run1 | Selection 1/3 ===
[001/888] suite/example1.c ... terminating | runtime: 21.800 s
```

Non-LLM-based tools omit the model name in terminal output. Runtime is the time reported by the tool, converted from milliseconds to seconds; unavailable runtime is shown as `n/a`. The configured timeout is not substituted for a measured runtime. Run elapsed time is wall-clock time for the current invocation, not cumulative benchmark runtime across prior resumed invocations. Equivalent baseline verdicts such as YES/TRUE and NO/FALSE are displayed as terminating and non-terminating; the original verdicts and runtime values remain unchanged in the Excel files and diagnostic logs. Unsupported or unrecognized verdicts are reported separately.

To inspect the latest execution, use `--status` with `--full` or the same `--demo PATH` as the original command. Status includes overall and per-run progress, run state, the five verdict counts under every selected run, the current or last uncommitted benchmark (when available) underneath its own run, and the workbook path. Counts reflect committed results and are refreshed independently for each run; unstarted runs display zero counts. For commercial selections, estimated spending for the selected runs is shown in status and at run completion; it is not the provider's invoice.

Example status output:

```text
Nexus | Full | RUNNING
Syntactic: 10 | Semantic: 10 | Timeout: 600 s
Overall: [##########----------] 1364/2664 (51.2%) | Verified runs: 1/3

Nexus | gpt-oss-120b | Run1  [####################] 888/888 (100.0%)  COMPLETED
  terminating: 576 | non-terminating: 200 | unknown: 86 | timeout: 25 | error: 1
Nexus | gpt-oss-120b | Run2  [##########----------] 476/888 (53.6%)  RUNNING
  terminating: 320 | non-terminating: 120 | unknown: 30 | timeout: 5 | error: 1
  Current benchmark: suite/example477.c
Nexus | gpt-oss-120b | Run3  [--------------------] 0/888 (0.0%)  PENDING
  terminating: 0 | non-terminating: 0 | unknown: 0 | timeout: 0 | error: 0

Results: /path/to/Nexus/full_results/results_Nexus.xlsx
```

The examples are illustrative. The denominator is the actual number of selected programs (one for each demo run). Progress reflects committed results, not correctness. The status command is read-only and does not start inference, acquire the execution lock, or modify the results. A pending program is identified as the current benchmark only when the controller is verified to be active; otherwise it is identified as last started/uncommitted. Status can be inspected after completion or interruption. If a long selection does not fit the watch terminal, enlarge it or run the one-shot status command to see the entire list. Press Ctrl+C in the monitoring terminal to stop `watch` without affecting the experiment.

## Resume and Overwrite

Both Nexus and baseline execution support two behaviors:

- **Resume:** Preserve committed results and continue incomplete runs. The requested count is the target total number of runs, not the number of additional runs. If Run1 and Run2 are completed and Run3 is incomplete, a request for three runs continues Run3. A request for five runs completes Run3 and then executes Run4 and Run5.
- **Overwrite:** Delete the selected run directories, result sheets, logs, and checkpoints, and execute the selected runs from the beginning. Results belonging to other tools, models, settings, modes, demo inputs, or higher unselected run numbers are preserved.

To resume or extend existing Nexus runs:

```bash
bash run_Nexus.sh --models gpt-oss-120b:5 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --resume
```

To overwrite the first three Nexus runs for the selected model and configuration:

```bash
bash run_Nexus.sh --models gpt-oss-120b:3 \
    --syntactic-refinements 10 --semantic-refinements 10 --timeout 600 \
    --full --overwrite
```

To resume three Loopy runs:

```bash
bash run_baselines.sh --tools Loopy:gpt-oss-120b:3 \
    --timeout 600 --full --resume
```

To overwrite two Loopy runs:

```bash
bash run_baselines.sh --tools Loopy:gpt-oss-120b:2 \
    --timeout 600 --full --overwrite
```

For Demo, use the same program path and replace `--full` with `--demo "$DEMO"`.

Use `--resume` on the first execution as well as after an interruption. Committed verdicts, including unknown, timeout, and error, are not repeated. An uncommitted benchmark may be retried after interruption. Resume requires matching input, build, script, model, and relevant execution identities; preserve the original version to resume older experiments. Back up selected results before using the destructive `--overwrite` option.

To stop an execution, press Ctrl+C in the **execution terminal**; the controller requests a stop at the benchmark/checkpoint boundary. Wait for it to exit before starting a different execution. Do not remove controller lock files to bypass an active run.

For paid runs, the optional `--budget` covers recorded selected-run cost estimates, including previous attempts on resume. Nexus checks the estimate between benchmarks; the paid baseline transport also checks request reservations. In-flight or unrecorded requests and other expenses can make actual costs differ from the estimate. Overwriting does not refund previous charges.

## Output Structure

Demo and Full executions write separate result directories. Nexus and baseline results each have a shared Excel workbook per mode. Local and commercial models use the same structure.

```text
demo_results/
    results_Nexus.xlsx
    results_Nexus/
        <model>/<syntactic>_<semantic>_<timeout>/Demo_<path-id>/Run1/
    results_baselines.xlsx
    results_baselines/
        <llm-tool>/<model>/<timeout>/Demo_<path-id>/Run1/
        <non-llm-tool>/<timeout>/Demo_<path-id>/Run1/

full_results/
    results_Nexus.xlsx
    results_Nexus/
        <model>/<syntactic>_<semantic>_<timeout>/Run1/
        <model>/<syntactic>_<semantic>_<timeout>/Run2/
    results_baselines.xlsx
    results_baselines/
        <llm-tool>/<model>/<timeout>/Run1/
        <non-llm-tool>/<timeout>/Run1/
```

For example:

```text
full_results/
    results_Nexus.xlsx
    results_Nexus/
        gpt-oss-120b/10_10_600/Run1/
        gpt-6.3-astra/10_10_600/Run1/
    results_baselines.xlsx
    results_baselines/
        Loopy/gpt-oss-120b/600/Run1/
        RAINFALL/gpt-6.2-sol/600/Run1/
        Athena/600/Run1/
```

Model directories use the full lowercase model IDs. Non-LLM-based baselines do not have a model directory. Demo directories use a stable 24-character hash of the program path to distinguish demo programs.

### Excel Workbooks

Each independent run is recorded in its own worksheet. New worksheets use the following fixed model aliases; the full model IDs remain in the command line, result paths, and index.

| Model ID | Worksheet alias |
| --- | --- |
| `gpt-oss-20b` | `oss20b` |
| `gpt-oss-120b` | `oss120b` |
| `qwen3-8b` | `qwen8b` |
| `qwen3-32b` | `qwen32b` |
| `codellama-7b-instruct` | `codell7b` |
| `llama-3.3-70b-instruct` | `llama70b` |
| `gpt-6.1-terra` | `gpt61` |
| `gpt-6.2-sol` | `gpt62` |
| `gpt-6.3-astra` | `gpt63` |

| Mode / tool | Example worksheet |
| --- | --- |
| Nexus Full | `oss120b_10_10_600_Run1` |
| Nexus Full, commercial | `gpt63_10_10_600_Run1` |
| Nexus Demo | `oss120b_10_10_600_Da3b7c9_Run1` |
| LLM baseline Full | `Loopy_qwen8b_600_Run1` |
| LLM baseline Demo | `Loopy_gpt62_600_Da3b7c9_Run1` |
| Non-LLM baseline Full | `Athena_600_Run1` |
| Non-LLM baseline Demo | `Athena_600_Da3b7c9_Run1` |

The numeric settings and run number are retained whenever they fit Excel's 31-character worksheet limit. Demo worksheets use a short unique demo code (normally up to six characters) that may be shortened or changed to resolve a collision. Only exceptionally long configurations or naming conflicts require a compact digest suffix; the full identity remains in the index.

The `Experiment_Index` worksheet is hidden whenever at least one result worksheet is visible. It records the complete tool name, model ID, refinement limits, timeout, run number, benchmark count, processed count, status, results path, input hash, execution mode, and demo path. It is required for Resume and scoped Overwrite; do not delete or edit it. To inspect the metadata, use Excel's **Unhide** command. If no result worksheet exists (for example, immediately after overwriting the only run), the index must remain visible until a result is committed.

Nexus sheets contain program-level and loop-level results, including ground truth, initial and final verdicts, initial semantic-check outcome, analysis times, synthesis calls, syntactic and semantic refinement calls, token counts, and costs. A program may occupy multiple rows when it contains multiple loops; count non-empty program-path entries to count processed programs.

Baseline sheets contain the benchmark path (`Program`), verdict (`Output`), and runtime in milliseconds (`Runtime (ms)`). Nexus reports terminating, non-terminating, unknown, timeout, and error; baseline tools retain their native verdict labels.

### Generated Files

Nexus preserves the input snapshot and generated analysis artifacts for each run. The generated files include:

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

Files appear as the corresponding analysis stages are reached. The run directories additionally contain logs, artifacts, manifests, checkpoints, and available usage records. Execution start, completion, and interruption events are retained in a hidden selection event log in the corresponding mode directory. Detailed tool and inference logs remain in each run directory.

## Inference Configuration

Local models use the same Nexus prompts, candidate grammar, JSON Schema, parser, validator, and refinement algorithms. Model-specific generation settings are selected automatically.

| Setting | GPT-OSS | Qwen3 | CodeLlama / Llama 3.3 |
| --- | --- | --- | --- |
| Structured-output backend | Auto | XGrammar | XGrammar |
| Compact JSON | Not enforced | Enabled | Enabled |
| Explicit completion-token limit | None | None | None |
| Reasoning | Medium | Thinking enabled | Model default |
| Reasoning parser | `openai_gptoss` | `qwen3` | None |
| Sampling | Original defaults | Temperature 0.6, top-p 0.95, top-k 20, min-p 0.0 | Model defaults |

Commercial Nexus models use medium reasoning and the API-compatible Structured Outputs schema. Local models use vLLM. Llama-3.3-70B-Instruct uses two GPUs by default; the other local models use one GPU by default. LLM-based baselines retain their respective native analysis pipelines. For local LLM-based baselines, every request shares the benchmark timeout specified on the command line. Before generation, the loaded vLLM server tokenizes the chat input and reports its actual context length. The requested output cap is at most 30,000 tokens and is reduced only when necessary to fit the remaining context. The input is never truncated; a prompt that leaves no generation space is reported as an explicit failure. Requested and effective completion limits are recorded in the local request artifact; local HTTP rejection details are retained in `local_http_errors.jsonl`. Commercial transports are unchanged. When the outer benchmark timeout is reached, the result is recorded as a timeout and the queue continues. Early transport failures and other infrastructure errors stop the queue without committing the affected benchmark. The controller waits for its local model server to release the listening port before loading another model and never terminates an unrelated server.

## Reproducibility

All experiments execute sequentially with explicit model/tool selections, run counts, and analysis settings. A completed run indicates that all selected programs have been processed, not that all verdicts are correct. Runtime and inference behavior may vary across machines and repeated executions.

Record the source revision, input collection, model snapshots, Docker image IDs, dependency versions, analysis settings, and hardware. Preserve the entire results directory (including hidden checkpoints and queue/log files) to resume an experiment. Do not modify an active workbook or replace the active runner. A change to the runner or build identity can prevent resuming a previous run. Only explicitly supported presentation-only predecessor runner hashes may be accepted when all other checkpoint identity fields still match. The runtime/transport updates change the execution identity: preserve older results and the original source version, and use a fresh results directory or an explicit scoped Overwrite when switching between those runtime versions. The per-run status display update is presentation-only and accepts the exact preceding runner hash if all other identity fields match. Existing results retain their original paths and sheet names on Resume; newly created runs and explicit scoped Overwrite use the compact layout and aliases. Never manually rename existing run folders or worksheets: their manifests, input paths and index entries must remain consistent. If old and new folders exist for the same run, the controller stops rather than guessing. Older or modified runners retain the original strict identity check. Do not commit model weights, API keys, environments, generated CMake build directories, generated results, installation logs (`.install_logs/`), or private HPC scripts.

If compilation fails with `CMAKE_CXX_COMPILER_CLANG_SCAN_DEPS-NOTFOUND`, use the corrected `CMakeLists.txt` with `set(CMAKE_CXX_SCAN_FOR_MODULES OFF)` and rerun the installer.
