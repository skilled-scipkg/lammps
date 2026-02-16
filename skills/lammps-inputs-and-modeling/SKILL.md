---
name: lammps-inputs-and-modeling
description: This skill should be used when users ask about inputs and modeling in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Inputs and Modeling

## High-Signal Playbook
### Route conditions
- Use this skill for force-field/model selection, input topology templates, and package-specific modeling commands.
- Route to `lammps-build-and-install` when the missing behavior is due to package/build configuration.
- Route to `lammps-simulation-workflows` for thermostat/barostat/integration protocol decisions.
- Route to `lammps-api-and-scripting` for Python/library control logic rather than model definition.

### Triage questions
- Which model family is required: classical pair style, APIP, HDNNP, KIM, QTB/QBMSST, or reactive topology (`doc/src/pair_lambda_input_apip.rst`, `doc/src/pair_hdnnp.rst`, `doc/src/kim_commands.rst`, `doc/src/fix_bond_react.rst`)?
- Which package prerequisites are already built (`APIP`, `ML-HDNNP`, `KIM`, `QTB`, `REACTION`)?
- Are molecule templates needed, and are type labels consistent (`doc/src/molecule.rst`)?
- Is coupling to external i-PI required (`examples/PACKAGES/ipi/README.md`)?
- Are unit conversions required between model files and LAMMPS units (`doc/src/pair_hdnnp.rst`)?
- Is restart continuity required for this model style (`doc/src/pair_lambda_input_apip.rst`, `doc/src/pair_hdnnp.rst`)?

### Canonical workflow
1. Pick the model command family and open its primary doc first.
2. Verify required package availability via `lmp -help`.
3. Build a minimal input with explicit `pair_style`/`pair_coeff` or `fix` syntax from docs/examples.
4. Add template/topology files (`molecule`, map files) before enabling reactive fixes.
5. Run a short job and inspect warnings/errors in thermo output (`doc/src/Run_output.rst`).
6. Calibrate model knobs (cutoff, lambda-zone, warning thresholds, conversion factors) for stability.
7. Extend to production only after observable-level validation.

### Minimal working example
```LAMMPS
pair_style hybrid/overlay eam/fs/apip pace/precise/apip lambda/input/csp/apip fcc cutoff 5.0 lambda/zone/apip 12.0
pair_coeff * * eam/fs/apip Cu.eam.fs Cu
pair_coeff * * pace/precise/apip Cu_precise.yace Cu
pair_coeff * * lambda/input/csp/apip
pair_coeff * * lambda/zone/apip
fix 2 all lambda/apip 3.0 3.5 time_averaged_zone 4.0 12.0 110 110 min_delta_lambda 0.01
```
```bash
$PATHTOIPI/i-pi i-pi_input.xml
$LAMMPS -in in.graphene
```
Doc anchors: `doc/src/pair_lambda_input_apip.rst`, `doc/src/pair_lambda_zone_apip.rst`, `examples/PACKAGES/ipi/README.md`.

### Pitfalls and fixes
- `lambda/zone/apip` cutoff affects neighbor-list build, not switching-zone radii; set zone radii through `fix lambda/apip` (`doc/src/pair_lambda_zone_apip.rst`).
- APIP and HDNNP styles do not store full restart state for pair settings; re-specify `pair_style`/`pair_coeff` after restart (`doc/src/pair_lambda_input_apip.rst`, `doc/src/pair_hdnnp.rst`).
- HDNNP cutoff must match training descriptor cutoff (in LAMMPS units); use `cflength`/`cfenergy` when units differ (`doc/src/pair_hdnnp.rst`).
- Excessive HDNNP extrapolation warnings can dominate runtime/logs; use `showewsum` for production (`doc/src/pair_hdnnp.rst`).
- With `fix bond/react` stabilization, place the main integrator/thermostat on the generated `_REACT` group after `fix bond/react` (`doc/src/fix_bond_react.rst`).
- `molecule` template sections must match downstream command requirements, and restart files cannot add new topology capacity (`doc/src/molecule.rst`).

### Convergence and validation checks
- Run logs show no recurring `ERROR:` lines and warning rates remain bounded (`doc/src/Run_output.rst`).
- APIP switching metrics evolve smoothly (no abrupt lambda-induced force jumps).
- HDNNP EW summary rate is low and stable over production windows.
- Reactive runs maintain expected molecule/charge accounting after reactions.
- Interface-pinning observables (for `fix rhok`) fluctuate around target anchors after equilibration (`examples/PACKAGES/rhok/README.md`).

## Scope
- Handle questions about inputs, system setup, models, and physical parameterization.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `examples/PACKAGES/rhok/README.md`
- `examples/PACKAGES/ipi/README.md`
- `doc/documentation_conventions.md`
- `doc/src/pair_lambda_input_apip.rst`
- `doc/src/Run_output.rst`
- `doc/src/Python_examples.rst`
- `doc/src/pair_hdnnp.rst`
- `doc/src/molecule.rst`
- `doc/src/kim_commands.rst`
- `doc/src/fix_qtb.rst`
- `doc/src/fix_qbmsst.rst`
- `doc/src/fix_bond_react.rst`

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
- `src/APIP/pair_lambda_input_csp_apip.h`
- `src/APIP/pair_lambda_input_csp_apip.cpp`
- `src/APIP/pair_lambda_input_apip.h`
- `src/APIP/pair_lambda_input_apip.cpp`
- `src/APIP/fix_lambda_apip.h`
- `src/APIP/fix_lambda_apip.cpp`
- `src/APIP/fix_lambda_thermostat_apip.h`
- `src/APIP/fix_lambda_thermostat_apip.cpp`
- `src/compute_heat_flux.h`
- `src/compute_heat_flux.cpp`
- `src/APIP/pair_lambda_zone_apip.h`
- `src/APIP/pair_lambda_zone_apip.cpp`
- `src/ML-HDNNP/pair_hdnnp.h`
- `src/ML-HDNNP/pair_hdnnp.cpp`
- `src/KIM/kim_command.cpp`
- `src/KIM/pair_kim.cpp`
- `src/MISC/fix_ipi.cpp`
- `src/QTB/fix_qtb.cpp`
- `src/QTB/fix_qbmsst.cpp`
- `src/REACTION/fix_bond_react.h`
- `src/REACTION/fix_bond_react.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
