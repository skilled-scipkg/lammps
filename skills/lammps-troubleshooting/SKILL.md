---
name: lammps-troubleshooting
description: This skill should be used when users ask about troubleshooting in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Troubleshooting

## High-Signal Playbook
### Route conditions
- Use this skill for reproducible crashes, `ERROR:` messages, suspicious warnings, or unexpected physical behavior.
- Route to `lammps-build-and-install` for clean rebuild/toolchain faults.
- Route to `lammps-src` when root cause requires deep source tracing after reproducer isolation.

### Triage questions
- Can the issue be reproduced with the smallest possible input?
- What exact LAMMPS version/build/package list is running (`lmp -help`)?
- Is failure deterministic or intermittent across repeated runs?
- Does failure appear at parse/setup (`run 0`) or during integration steps?
- Are there recent changes to pair/fix styles, data files, or launch topology?

### Canonical workflow
1. Reduce to a minimal reproducer that still fails.
2. Run with verbose echo/log output and preserve the full log.
3. Match message text against `Errors_*` docs first.
4. Isolate category: input syntax, model inconsistency, neighbor/integration instability, or package mismatch.
5. Apply one fix at a time and rerun the same reproducer.
6. Escalate to source inspection only after doc-guided checks fail.

### Minimal working example
```bash
lmp -echo both -log log.repro -in in.repro
tail -n 80 log.repro
```
```LAMMPS
units lj
atom_style atomic
read_data data.repro
run 0
```
Doc anchors: `doc/src/Errors_messages.rst`, `doc/src/Errors_warnings.rst`, `doc/src/Errors_common.rst`.

### Pitfalls and fixes
- Debugging large production inputs directly hides the first true failing condition.
- Ignoring warning accumulation can lead to late-stage crashes that look unrelated.
- Mixing package-dependent styles with missing package builds yields misleading errors.
- Restarting from altered units/topology can invalidate prior state assumptions.

### Convergence and validation checks
- Minimal reproducer either passes cleanly or fails with a stable, repeatable message.
- Each fix removes one failure mode without introducing new warnings.
- Post-fix short run (`run 0` then short dynamics) completes with bounded warnings.
- Final configuration reproduces expected observables from baseline/reference runs.

## Scope
- Handle questions about known issues, diagnostics, and debugging patterns.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/Errors_warnings.rst`
- `doc/src/Errors_messages.rst`
- `doc/src/Errors_common.rst`
- `doc/src/Errors_bugs.rst`
- `doc/src/Errors.rst`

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
- `src/error.h`
- `src/error.cpp`
- `src/input.h`
- `src/input.cpp`
- `src/read_data.cpp`
- `src/modify.cpp`
- `src/update.cpp`
- `src/neighbor.cpp`
- `src/domain.cpp`
- `src/thermo.cpp`
- `src/variable.cpp`
- `src/memory.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
