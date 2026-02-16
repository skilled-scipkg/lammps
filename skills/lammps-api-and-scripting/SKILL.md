---
name: lammps-api-and-scripting
description: This skill should be used when users ask about api and scripting in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: API and Scripting

## High-Signal Playbook
### Route conditions
- Use this skill for Python module usage, script-driven control, and API-facing pair-style workflows.
- Route to `lammps-build-and-install` if the blocker is build/link/install (shared library, Python module, package enablement).
- Route to `lammps-inputs-and-modeling` for physical model selection and parameterization logic.
- Route to `lammps-simulation-workflows` for run protocol and production execution patterns.

### Triage questions
- Is this about the Python module (`lammps` class) or command-level scripting in input files?
- Is LAMMPS built in shared mode and Python module installed (`doc/src/Python_install.rst`)?
- Are Python module and shared library versions aligned (`doc/src/Python_module.rst`)?
- Is `pair_style python` being used for prototyping or production performance (`doc/src/pair_python.rst`)?
- Are APIP/FEP pair styles combined correctly with `hybrid/overlay` and companion fixes (`doc/src/pair_lambda_zone_apip.rst`, `doc/src/pair_pace_apip.rst`, `doc/src/pair_eam_apip.rst`)?
- Is restart compatibility required (styles that require re-specifying pair settings)?

### Canonical workflow
1. Ensure shared-library + Python-module install is correct.
2. Run a minimal import/version check before complex scripts.
3. For `pair_style python`, define class mapping and unit checks exactly as documented.
4. Use `pair_coeff * *` mappings (with `NULL` placeholders only when hybridized).
5. For performance, convert Python potentials to tables via `pair_write`.
6. For APIP overlays, configure all required pair styles/fixes together and re-specify after restart.
7. Validate on a short run before scaling.

### Minimal working example
```bash
make install-python
python3 -c "from lammps import lammps; print(lammps().version())"
```
```LAMMPS
pair_style python 2.5
pair_coeff * * py_pot.LJCutMelt lj
shell rm -f lj.table
pair_write 1 1 2000 rsq 0.01 2.5 lj.table lj
```
Doc anchors: `doc/src/Python_install.rst`, `doc/src/Python_module.rst`, `doc/src/pair_python.rst`.

### Pitfalls and fixes
- `PyLammps`/`IPyLammps` are deprecated; use the core `lammps` class (`doc/src/Python_module.rst`).
- Python module/shared library version mismatch can raise `AttributeError` and unstable behavior; align install paths and versions (`doc/src/Python_module.rst`).
- `pair_style python` is often 20x-100x slower than compiled styles; use `pair_write` + `pair_style table` for production (`doc/src/pair_python.rst`).
- `pair_style python` requires `pair_coeff * *` and complete atom-type mapping; incorrect mapping silently omits intended interactions (`doc/src/pair_python.rst`).
- Global cutoff for `pair_style python` must be >= implicit cutoff in the Python potential implementation (`doc/src/pair_python.rst`).
- `pair_write` appends tables; delete old table file before regeneration (`doc/src/pair_python.rst`).
- APIP styles and related pair styles may require re-specifying pair commands after restart and have rRESPA restrictions (`doc/src/pair_lambda_zone_apip.rst`, `doc/src/pair_pace_apip.rst`, `doc/src/pair_eam_apip.rst`).

### Convergence and validation checks
- Python import/version check passes and matches expected build.
- Short-run energies/forces from scripted potential agree with reference implementation for test configurations.
- Table-converted potential reproduces prototype energies/forces across sampled distances.
- APIP transitions are smooth and physically consistent across lambda regions.
- Throughput (timesteps/s) improves after table conversion or native-style migration.

## Scope
- Handle questions about language bindings, APIs, and programmatic interfaces.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/pair_python.rst`
- `doc/src/pair_lambda_zone_apip.rst`
- `doc/src/improper_class2.rst`
- `doc/src/angle_class2.rst`
- `doc/src/Python_module.rst`
- `doc/src/Developer_platform.rst`
- `doc/src/pair_multi_lucy_rx.rst`
- `doc/src/pair_multi_lucy.rst`
- `doc/src/pair_eam_apip.rst`
- `doc/src/pair_pace_apip.rst`
- `doc/src/pair_fep_soft.rst`
- `doc/src/pair_exp6_rx.rst`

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
- `python/lammps/__init__.py`
- `python/lammps/core.py`
- `python/lammps/numpy_wrapper.py`
- `src/library.h`
- `src/library.cpp`
- `src/lammps.cpp`
- `src/input.cpp`
- `src/FEP/pair_lj_class2_soft.h`
- `src/FEP/pair_lj_class2_soft.cpp`
- `src/FEP/pair_lj_class2_coul_long_soft.h`
- `src/FEP/pair_lj_class2_coul_long_soft.cpp`
- `src/FEP/pair_lj_class2_coul_cut_soft.h`
- `src/FEP/pair_lj_class2_coul_cut_soft.cpp`
- `src/APIP/pair_lambda_zone_apip.h`
- `src/APIP/pair_lambda_zone_apip.cpp`
- `src/APIP/pair_eam_apip.h`
- `src/APIP/pair_eam_apip.cpp`
- `src/APIP/pair_eam_fs_apip.h`
- `src/APIP/pair_eam_fs_apip.cpp`
- `src/APIP/pair_pace_fast_apip.h`
- `src/APIP/pair_pace_fast_apip.cpp`
- `src/APIP/pair_pace_precise_apip.h`
- `src/APIP/pair_pace_precise_apip.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
