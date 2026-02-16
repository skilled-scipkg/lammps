---
name: lammps-index
description: This skill should be used when users ask how to use lammps and the correct generated documentation skill must be selected before going deeper into source code.
---

# lammps Skills Index

## Route the request
- Classify the request into one of the generated topic skills listed below.
- Prefer abstract, workflow-level guidance for large scientific packages; do not attempt full function-by-function coverage unless explicitly requested.

## Generated topic skills
- `lammps-examples-and-tutorials`: Examples and Tutorials (worked examples, tutorials, and cookbook usage)
- `lammps-simulation-workflows`: Simulation Workflows (simulation setup, execution flow, and runtime controls)
- `lammps-api-and-scripting`: API and Scripting (language bindings, APIs, and programmatic interfaces)
- `lammps-inputs-and-modeling`: Inputs and Modeling (inputs, system setup, models, and physical parameterization)
- `lammps-build-and-install`: Build and Install (build, installation, compilation, and environment setup)
- `lammps-getting-started`: Getting Started (initial setup, quickstarts, and core concepts)
- `lammps-developer-guide`: Developer Guide (developer architecture, extension points, and contribution workflow)
- `lammps-parallel-hpc`: Parallel and HPC (MPI/OpenMP/GPU execution, scaling, and batch systems)
- `lammps-troubleshooting`: Troubleshooting (known issues, diagnostics, and debugging patterns)
- `lammps-analysis-and-output`: Analysis and Output (output formats, analysis, and post-processing)
- `lammps-src`: Src (documentation grouped under the 'src' theme)
- `lammps-unittest`: Unittest (documentation grouped under the 'unittest' theme)
- `lammps-utils`: Utils (documentation grouped under the 'utils' theme)

## Documentation-first inputs
- `doc`

## Tutorials and examples roots
- `examples`
- `python/examples`

## Test roots for behavior checks
- `unittest`
- `tools/regression-tests`

## Quick simulation bootstrap
1. Build a baseline binary from repository root.
2. Run a known-good example unchanged.
3. Treat this as the health gate before topic-specific tuning.

```bash
cmake -S cmake -B build -C cmake/presets/basic.cmake
cmake --build build -j
build/lmp -in examples/melt/in.melt
```

Validation checkpoints:
- `build/lmp` exists and starts without loader errors.
- `log.lammps` has no `ERROR:` lines.
- Thermo output is finite and progresses for the full run.

## Escalate only when needed
- Start from topic skill primary references.
- If those references are insufficient, open `skills/<topic-skill>/references/doc_map.md`.
- If documentation still leaves ambiguity, open `skills/<topic-skill>/references/source_map.md` and inspect the suggested source entry points.
- Use targeted symbol search while inspecting source (e.g., `rg -n "<symbol_or_keyword>" fortran lib python src`).

## Source directories for deeper inspection
- `fortran`
- `lib`
- `python`
- `src`
