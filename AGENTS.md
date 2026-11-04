# Repository guidance for coding agents

## Project map

Mili is a C and Fortran library for MDG simulation databases. The top-level
`CMakeLists.txt` builds the Mili, Taurus, and extended printf libraries from
`src/`, plus `xmilics` and other command-line tools from `utils/`. Public headers
include `src/mili.h`; changes to file formats or public APIs need corresponding
reader/writer and compatibility checks.

- `host-configs/` contains compiler and build options.
- `test/mili/` contains C and Fortran tests and expected-output baselines;
  `test/xmilics/` contains utility fixtures. Suite definitions live in
  `test/mili_test_definitions.py` and `test/xmilics_test_definitions.py`.
- `cmake/blt/` and `test/mdgtest/` are Git submodules. Treat their contents as
  separate projects and avoid incidental changes to their recorded revisions.
- `scripts/style/clang-format.yaml` is the C formatting configuration.

## Build and test

Mili requires CMake 3.18 or newer, and can be built using one of the checked-in
host-configs. If submodules are absent, initialize them with `git submodule update --init --recursive`.

If you are not given a specific host-config to use when building, you should check for the environment
variable `SYS_TYPE` using `printenv SYS_TYPE`. If this exists choose the appropriate default file
defined below. If `SYS_TYPE` does not exist or match one of the supported builds below, fall back to
`host-configs/default_config.cmake`.

Default host-configs are:
- `toss_4_x86_64_ib`: `host-configs/toss_4_x86_64_ib-intel_classic@2021.6.0.cmake`
- `blueos_3_ppc64le_ib_p9`: `host-configs/blueos_3_ppc64le_ib_p9-nvhpc@23.11.cmake`
- `toss_4_x86_64_ib_cray`: `host-configs/toss_4_x86_64_ib_cray-craype@2.7.30.cmake`

From the repository root, a typical local build is:

```bash
./configure.py -hc host-configs/toss_4_x86_64_ib-intel_classic@2021.6.0.cmake -bt RelWithDebInfo
cmake --build build-toss_4_x86_64_ib-intel_classic@2021.6.0-relwithdebinfo -j
```

`configure.py` removes and recreates the matching `build-*` and `install-*`
directories. Check for work in those directories before rerunning it. For an
existing build, use `cmake --build <build-directory> -j` without reconfiguring.

Run the test driver from `test/`, as CI does. Use a compute or batch node for
the full suite on LLNL systems, not a login node:

```bash
cd test
mdgtest/RunTest.py -c ../build-toss_4_x86_64_ib-intel_classic@2021.6.0-relwithdebinfo -s all
mdgtest/RunTest.py -c ../build-toss_4_x86_64_ib-intel_classic@2021.6.0-relwithdebinfo/bin/xmilics -s all
```

Use `-s <suite>` or `-t <test>` for focused runs; see `test/README.md` and
`mdgtest/RunTest.py --help` for options. The `-b`/`--rebaseline` option
overwrites expected output, so use it only when a requested behavior change
requires a reviewed baseline update. Report which tests ran and any environment
limits when handing off a change.

## HPC Allocation Guidance

Before executing commands, determine whether the agent is already running inside an HPC allocation.

### Slurm

Check for Slurm allocation variables using `env | rg '^SLURM'`:

- `SLURM_JOB_ID`
- `SLURM_JOB_NODELIST`
- `SLURM_STEP_ID`

If `SLURM_JOB_ID` is set, assume the agent is running within a Slurm allocation. Do not wrap commands with `srun` unless explicitly requested.

### Flux

Check for Flux allocation variables using `env | rg '^FLUX'`:

- `FLUX_JOB_ID`
- `FLUX_URI`

If `FLUX_JOB_ID` or `FLUX_URI` is set, assume the agent is running within a Flux allocation or instance. Do not wrap commands with `srun`. Use the command directly, or use Flux-native commands such as `flux run` only when parallel execution is explicitly needed.

### Command Execution Rules

1. Prefer direct command execution inside an existing allocation.
2. Never automatically prepend `srun` when `SLURM_JOB_ID`, `FLUX_JOB_ID`, or `FLUX_URI` is present.
3. Before launching parallel work, inspect the allocation and available resources.
4. Ask for clarification if it is unclear whether a command should run locally, across allocated nodes, or through a scheduler.
5. Outside an allocation, do not assume that `srun` or `flux run` is available.

## Development Guidelines

- Keep changes in the relevant library, utility, build, or test files. When
  adding source files, update the explicit lists in `src/CMakeLists.txt` or
  `utils/CMakeLists.txt`.
- Follow the surrounding C and Fortran style. For C formatting, use
  `scripts/style/clang-format.yaml`; avoid formatting unrelated code.
- For behavior changes, add or update the relevant test definition, test
  source, and baseline as needed. Check both Mili and `xmilics` when changing
  database reading or writing shared by them.
- Understand the existing architecture and conventions before making changes.
- Prefer the smallest change that fully solves the problem.
- Preserve existing behavior unless the task explicitly requires a change.
- Do not introduce unrelated refactoring, formatting changes, or dependency updates.
- Reuse existing utilities and patterns before creating new abstractions.
- Keep modules focused and avoid unnecessary coupling.
- Favor readable, maintainable code over clever or overly compact solutions.
- Make assumptions explicit when requirements are ambiguous.

## Planning and Implementation

- For nontrivial work, briefly describe the approach before editing files.
- Break large changes into small, reviewable steps.
- Identify affected interfaces, data models, tests, and documentation before implementation.
- Follow existing naming, error-handling, logging, and configuration conventions.
- Update all callers when changing a public interface.
- Preserve backward compatibility unless a breaking change is explicitly approved.

## Code Quality

- Keep functions, classes, and modules cohesive and reasonably sized.
- Handle expected errors explicitly and provide actionable error messages.
- Avoid silently swallowing exceptions.
- Remove dead code and temporary debugging statements before completing the task.
- Use comments to explain why something is done, not merely what the code does.
- Avoid premature abstraction and optimization without evidence.

## Git and Collaboration

- Keep changes focused and easy to review.
- Do not rewrite history, force-push, or delete branches unless explicitly requested.
- Do not discard existing user changes.
- Avoid changing files unrelated to the task.

## Completion Criteria

- Before declaring work complete, inspect the final diff for unintended changes.
- Summarize what changed, what was validated, and any remaining limitations.
- If validation cannot be completed, explain why and provide the exact commands that remain.
