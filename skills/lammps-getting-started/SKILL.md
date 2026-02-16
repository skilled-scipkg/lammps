---
name: lammps-getting-started
description: This skill should be used when users ask about getting started in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Getting Started

## High-Signal Playbook
### Route conditions
- Use this skill to get from source tree to first successful simulation quickly.
- Route to `lammps-build-and-install` for detailed package/accelerator build matrices.
- Route to `lammps-examples-and-tutorials` once basic execution works and domain examples are needed.

### Triage questions
- Is a fresh local build required or is an existing `lmp` binary available?
- Is the first run target a built-in example or a custom minimal input?
- Are MPI and/or OpenMP needed for the first sanity run?
- Which package styles are required immediately (`lmp -help`)?
- Is Python support required from day one?

### Canonical workflow
1. Build a basic executable from an out-of-source build directory.
2. Run an unmodified stock example to confirm toolchain/runtime health.
3. Run a minimal custom input to verify core command understanding.
4. Inspect thermo and log output before scaling system size or complexity.
5. Record the exact command line and build preset used.

### Minimal working example
```bash
cmake -S cmake -B build -C cmake/presets/basic.cmake
cmake --build build -j
build/lmp -in examples/melt/in.melt
```
```LAMMPS
units lj
atom_style atomic
lattice fcc 0.8442
region box block 0 6 0 6 0 6
create_box 1 box
create_atoms 1 box
pair_style lj/cut 2.5
pair_coeff 1 1 1.0 1.0 2.5
velocity all create 1.44 87287
fix integ all nve
thermo 100
run 1000
```
Doc anchors: `doc/src/Build_basics.rst`, `doc/src/Run_basics.rst`, `doc/src/Build_cmake.rst`.

### Pitfalls and fixes
- Reusing stale build directories can preserve incompatible cache flags.
- Running custom inputs before stock examples makes environment faults harder to isolate.
- Missing package styles appear as runtime unknown-command/style errors; check `lmp -help`.

### Convergence and validation checks
- Binary launches and completes both stock and minimal custom inputs.
- `log.lammps` has no `ERROR:` lines and thermo values remain finite.
- Performance is stable enough for short validation runs (no severe I/O or threading anomalies).

## Scope
- Handle questions about initial setup, quickstarts, and core concepts.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `examples/mliap/jax/README.md`
- `doc/src/Intro_portability.rst`
- `doc/src/Intro_features.rst`
- `doc/src/Build_basics.rst`
- `doc/src/Build_cmake.rst`
- `doc/src/Intro_citing.rst`
- `doc/src/Classes_cite.rst`
- `doc/src/Build_make.rst`
- `doc/src/Intro_opensource.rst`
- `doc/src/Run_basics.rst`
- `doc/src/Python_overview.rst`
- `doc/src/Modify_overview.rst`

## Workflow
- Start with the primary references above.
- If details are missing, inspect `references/doc_map.md` for the complete topic document list.
- Use tutorials/examples as executable usage patterns when available.
- Use tests as behavior or regression references when available.
- If ambiguity remains after docs, inspect `references/source_map.md` and start with the ranked source entry points.
- Cite exact documentation file paths in responses.

## Tutorials and examples
- `examples`
- `python/examples`

## Test references
- `unittest`
- `tools/regression-tests`

## Optional deeper inspection
- `fortran`
- `lib`
- `python`
- `src`

## Source entry points for unresolved issues
- `src/main.cpp`
- `src/lammps.cpp`
- `src/input.cpp`
- `src/read_data.cpp`
- `src/run.h`
- `src/run.cpp`
- `src/update.cpp`
- `src/thermo.cpp`
- `src/modify.cpp`
- `src/create_atoms.cpp`
- `src/velocity.cpp`
- `src/pair_lj_cut.h`
- `src/pair_lj_cut.cpp`
- `src/fix_nve.h`
- `src/fix_nve.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
