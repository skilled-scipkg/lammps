---
name: lammps-developer-guide
description: This skill should be used when users ask about developer guide in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Developer Guide

## High-Signal Playbook
### Route conditions
- Use this skill for source-level architecture questions, new style authoring, and contribution-safe code changes.
- Route to `lammps-src` for deep behavior tracing in a specific existing command/style.
- Route to `lammps-build-and-install` when the blocker is build-system configuration, not design.

### Triage questions
- Is the task a new style, a behavior change to an existing style, or internal refactoring?
- Which base class owns the behavior (`Fix`, `Pair`, `Compute`, `Command`)?
- Is restart behavior required for the modified class?
- Are package/accelerator variants (OPENMP/KOKKOS/GPU) affected?
- Which tests/examples will prove no regression?

### Canonical workflow
1. Lock expected semantics from developer docs and the user-facing command doc first.
2. Locate owning base class and current implementation path.
3. Edit the smallest set of files needed for behavior change.
4. Build and run a minimal reproducer before broad testing.
5. Run targeted unit/integration tests for touched style family.
6. Document behavioral constraints in commit notes or review response.

### Minimal working example
```bash
rg -n "class (Fix|Pair|Compute|Command)" src/{fix,pair,compute,command}.h
rg -n "FixStyle\\(|PairStyle\\(" src
cmake -S cmake -B build-dev -C cmake/presets/basic.cmake -D ENABLE_TESTING=on
cmake --build build-dev -j
ctest --test-dir build-dev -N | rg unittest
```
```LAMMPS
units lj
atom_style atomic
lattice fcc 0.8442
region box block 0 4 0 4 0 4
create_box 1 box
create_atoms 1 box
fix chk all numdiff 1.0e-6
run 0
```
Doc anchors: `doc/src/Developer_write_fix.rst`, `doc/src/Developer_notes.rst`, `doc/src/Developer_flow.rst`.

### Pitfalls and fixes
- Changing constructor flags without updating masks/restart hooks causes silent behavior drift.
- Ignoring package variants can leave accelerator builds broken while base builds pass.
- Large cross-file refactors obscure semantic diffs; keep patches narrow and test-backed.

### Convergence and validation checks
- Baseline reproducer behaves as documented before and after edits.
- Targeted tests for affected class family pass.
- No new warnings/errors in short run output.
- Restart and `run 0` behavior remain consistent for touched classes.

## Scope
- Handle questions about developer architecture, extension points, and contribution workflow.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/Modify_contribute.rst`
- `doc/src/Manual_version.rst`
- `doc/src/Developer_notes.rst`
- `doc/src/Developer_internal.rst`
- `doc/src/Developer_comm_ops.rst`
- `doc/src/Developer_flow.rst`
- `doc/src/Developer_write_fix.rst`
- `doc/src/Developer_write.rst`
- `doc/src/Developer_par_part.rst`
- `doc/src/Developer_par_neigh.rst`
- `doc/src/Developer_par_long.rst`
- `doc/src/Developer_par_comm.rst`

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
- `src/lammps.h`
- `src/lammps.cpp`
- `src/input.h`
- `src/input.cpp`
- `src/modify.h`
- `src/modify.cpp`
- `src/update.h`
- `src/update.cpp`
- `src/comm.h`
- `src/comm.cpp`
- `src/neighbor.h`
- `src/neighbor.cpp`
- `src/fix.h`
- `src/pair.h`
- `src/pointers.h`
- `src/error.h`
- `src/error.cpp`
- `src/EXTRA-FIX/fix_numdiff.h`
- `src/EXTRA-FIX/fix_numdiff.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
