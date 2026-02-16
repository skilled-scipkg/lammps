---
name: lammps-analysis-and-output
description: This skill should be used when users ask about analysis and output in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Analysis and Output

## High-Signal Playbook
### Route conditions
- Use this skill for thermo fields, dump formats, trajectory inspection, and post-run derived quantities.
- Route to `lammps-simulation-workflows` for integrator/fix protocol questions.
- Route to `lammps-inputs-and-modeling` when model definition, not observability, is the blocker.
- Route to `lammps-api-and-scripting` for Python wrapper or library-driven post-processing pipelines.

### Triage questions
- Which outputs are required: thermo stream, dump trajectory, restart, or averaged observables?
- Which file consumer is downstream (OVITO/VMD/custom parser/Python)?
- Is deterministic atom mapping required across frames (`id` + sorted output)?
- Is output cadence small enough to avoid I/O bottlenecks?
- Are we validating physics (conservation/trends) or only file/schema correctness?

### Canonical workflow
1. Start from `doc/src/Modify_thermo.rst` and `doc/src/Modify_dump.rst` to pin exact syntax.
2. Add only essential thermo fields and a single dump style first.
3. Run a short simulation and inspect `log.lammps` plus first/last dump frame.
4. Confirm atom IDs/order assumptions before downstream analysis.
5. Add derived computes/fixes (`ave/time`, chunking) only after base output is stable.
6. Scale dump frequency/precision for production throughput and storage budget.

### Minimal working example
```LAMMPS
thermo 100
thermo_style custom step temp pe ke etotal press
dump trj all custom 200 traj.lammpstrj id type x y z vx vy vz
dump_modify trj sort id
run 2000
```
```bash
lmp -in in.lj
tail -n 40 log.lammps
```
Doc anchors: `doc/src/Modify_thermo.rst`, `doc/src/Modify_dump.rst`.

### Pitfalls and fixes
- Missing `id` or unsorted dumps can break frame-to-frame atom correspondence.
- Excessive dump frequency dominates wall time and filesystem throughput.
- Mixed-unit post-processing scripts can misread thermo values; keep unit system explicit.
- Appending to stale output files can hide regressions; remove old artifacts before reruns.

### Convergence and validation checks
- No `ERROR:` lines and warning count remains bounded in `log.lammps`.
- Thermo trends are physically plausible for the run stage (equilibration vs production).
- Dump file contains expected columns and frame count.
- Re-reading a frame in analysis tooling reproduces atom count and box bounds.

## Scope
- Handle questions about output formats, analysis, and post-processing.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/Modify_body.rst`
- `doc/src/Modify_dump.rst`
- `doc/src/Modify_thermo.rst`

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
- `src/output.h`
- `src/output.cpp`
- `src/thermo.h`
- `src/thermo.cpp`
- `src/dump.h`
- `src/dump.cpp`
- `src/dump_custom.h`
- `src/dump_custom.cpp`
- `src/write_dump.h`
- `src/write_dump.cpp`
- `src/read_dump.h`
- `src/read_dump.cpp`
- `src/fix_ave_time.cpp`
- `src/compute_chunk_atom.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
