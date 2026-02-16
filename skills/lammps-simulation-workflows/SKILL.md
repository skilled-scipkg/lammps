---
name: lammps-simulation-workflows
description: This skill should be used when users ask about simulation workflows in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Simulation Workflows

## High-Signal Playbook
### Route conditions
- Use this skill for end-to-end run orchestration: execute, restart, and workflow-specific control fixes.
- Route to `lammps-inputs-and-modeling` for force-field and topology definitions.
- Route to `lammps-parallel-hpc` for queueing and scaling strategy beyond single-node run syntax.
- Route to `lammps-analysis-and-output` for post-processing pipelines once runs complete.

### Triage questions
- Which workflow family: verification (`numdiff`), phonons/dynamical matrix, transport (`fix viscosity`), shock/walls, or Widom insertion?
- Which packages are mandatory (`EXTRA-FIX`, `PHONON`, `MANYBODY`, `MOLECULE`, `MC`, `SHOCK`)?
- Are boundary conditions compatible with the fix (e.g., wall/flow periodic axis and orthogonal box)?
- Is restart continuity required for this fix?
- Which diagnostic quantities determine success (e.g., velocity profile linearity, dynamical-matrix reproducibility)?
- What NP/thread layout is being used for the first validation run?

### Canonical workflow
1. Start from the closest example directory README.
2. Verify package requirements before editing inputs.
3. Run the smallest documented command sequence first.
4. Check thermo/run summary for warnings, dangerous reneighboring, and obvious drift (`doc/src/Run_output.rst`).
5. Add workflow-specific diagnostics (`fix ave/chunk`, scalar/vector outputs).
6. Validate restart behavior and constraints for the selected fix.
7. Scale up NP/system size only after baseline correctness.

### Minimal working example
```bash
NP=4
mpirun -np $NP lmp_mpi -in in.numdiff
```
```bash
NP=4
mpirun -np $NP lmp_mpi -in in.silicon -out out.silicon
python dynmat.py
```
Doc anchors: `examples/numdiff/README.md`, `examples/PACKAGES/phonon/dynamical_matrix_command/Silicon/README.md`, `examples/PACKAGES/phonon/dynamical_matrix_command/python/README.md`.

### Pitfalls and fixes
- `fix wall/flow`: high `vflow` can cause lost atoms; make neighbor rebuild checks conservative (`doc/src/fix_wall_flow.rst`).
- `fix wall/flow`: only valid with periodic boundary along flow axis and orthogonal boxes (`doc/src/fix_wall_flow.rst`).
- `fix viscosity`: if velocity profile is nonlinear, reduce forcing by increasing `Nevery` / tuning swap rate (`doc/src/fix_viscosity.rst`).
- `fix viscosity`: in periodic flux direction, account for two-direction momentum flux when computing viscosity (`doc/src/fix_viscosity.rst`).
- `fix viscosity`: avoid swapping constrained molecules (`fix shake`, `fix rigid`) (`doc/src/fix_viscosity.rst`).
- `fix widom`: do not use `neigh_modify once yes`; insertion steps require neighbor rebuilds (`doc/src/fix_widom.rst`).
- `fix widom`: do not change timestep after restart via `reset_timestep` for continued operation (`doc/src/fix_widom.rst`).

### Convergence and validation checks
- `numdiff` relative differences remain small versus analytic references.
- Phonon/dynamical-matrix output is stable across repeated runs and processor counts.
- Viscosity estimates converge with longer averaging windows and near-linear shear profiles.
- No recurring dangerous reneighbor warnings during production windows.
- Workflow-specific global scalar/vector outputs (e.g., momentum transfer, Widom vector) plateau statistically.

## Scope
- Handle questions about simulation setup, execution flow, and runtime controls.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `examples/numdiff/README.md`
- `examples/PACKAGES/phonon/dynamical_matrix_command/Silicon/README.md`
- `examples/PACKAGES/phonon/dynamical_matrix_command/python/README.md`
- `doc/github-development-workflow.md`
- `doc/src/fix_widom.rst`
- `doc/src/fix_wall_piston.rst`
- `doc/src/fix_wall_flow.rst`
- `doc/src/fix_viscous_sphere.rst`
- `doc/src/fix_viscous.rst`
- `doc/src/fix_viscosity.rst`
- `doc/src/fix_vector.rst`
- `doc/src/fix_tmd.rst`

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
- `src/EFF/fix_temp_rescale_eff.h`
- `src/EFF/fix_temp_rescale_eff.cpp`
- `src/fix_thermal_conductivity.h`
- `src/fix_thermal_conductivity.cpp`
- `src/fix_temp_rescale.h`
- `src/fix_temp_rescale.cpp`
- `src/fix_temp_berendsen.h`
- `src/fix_temp_berendsen.cpp`
- `src/EXTRA-FIX/fix_numdiff.h`
- `src/EXTRA-FIX/fix_numdiff.cpp`
- `src/EXTRA-FIX/fix_numdiff_virial.h`
- `src/EXTRA-FIX/fix_numdiff_virial.cpp`
- `src/PHONON/dynamical_matrix.h`
- `src/PHONON/dynamical_matrix.cpp`
- `src/MC/fix_widom.h`
- `src/MC/fix_widom.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
