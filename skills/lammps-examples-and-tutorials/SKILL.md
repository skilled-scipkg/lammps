---
name: lammps-examples-and-tutorials
description: This skill should be used when users ask about examples and tutorials in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Examples and Tutorials

## High-Signal Playbook
### Route conditions
- Use this skill when the fastest path is to start from a working example and adapt incrementally.
- Route to `lammps-build-and-install` if examples fail due to missing packages/build options.
- Route to `lammps-inputs-and-modeling` once the user asks to redesign the force field/model itself.
- Route to `lammps-analysis-and-output` for post-run metrics/plotting pipelines.

### Triage questions
- Which physics class is closest: FEP/alchemical, ML potential (PACE/SNAP/POD), reactive ReaxFF, MEAM baseline, or KIM plugin?
- Is the goal a smoke test, benchmarking, or research-quality production?
- Which package dependencies are required for this example set?
- Are all external assets present (potential files, training data, plugin libs)?
- What output should be compared to baseline (logs, dumps, free-energy estimates)?
- Is serial or MPI execution required for the first check?

### Canonical workflow
1. Pick the smallest relevant example directory and read its README first.
2. Confirm package prerequisites from README/docs before running.
3. Execute the documented command sequence without edits.
4. Compare generated output against baseline/reference files or expected artifacts.
5. Change one knob at a time (system size, timestep, thermostat, lambda spacing).
6. Revalidate after each change before moving to larger systems.
7. Record final command lines and file versions for reproducibility.

### Minimal working example
```bash
cd examples/meam/msmeam
lmp -in in.msmeam
diff dump.msmeam dump.msmeam.bu
```
```bash
lmp_serial -in examples/reaxff/HNS/in.reaxc.hns -v x 2 -v y 2 -v z 2 -v t 100
```
Doc anchors: `examples/meam/msmeam/README.md`, `examples/reaxff/HNS/README.txt`.

### Pitfalls and fixes
- Many example result sets are tutorial-scale; do not treat as converged production data (`examples/PACKAGES/fep/CH4hyd/README.md`, `examples/PACKAGES/fep/SPCEhyd/README.md`, `examples/PACKAGES/fep/CH4-CF4/README.md`, `examples/PACKAGES/fep/CC-CO/README.md`).
- FEP examples require consistent post-processing choices (`tools/fep/fep.py`, `tools/fep/fdti.py`, `tools/fep/bar.py`) and temperature inputs from the same protocol (`examples/PACKAGES/fep/README.md`).
- InP POD example requires downloading external training data before fitting (`examples/PACKAGES/pod/InP/README.md`).
- ReaxFF HNS benchmark variables (`x,y,z,t`) should be passed at CLI for controlled scaling (`examples/reaxff/HNS/README.txt`).
- KIM plugin example is a plugin-build scaffold, not a complete run workflow (`examples/kim/plugin/README.txt`).

### Convergence and validation checks
- Example generates its expected key artifacts (e.g., POD coefficients, benchmark dump files, FEP result files).
- Forward/reverse FEP paths are consistent within expected statistical uncertainty.
- Benchmark examples preserve stable thermodynamic trends when scaled in MPI size.
- Modified examples remain close to baseline before large parameter departures.
- Log output is free of persistent warnings/errors tied to missing packages or invalid styles.

## Scope
- Handle questions about worked examples, tutorials, and cookbook usage.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `examples/PACKAGES/pace/README.md`
- `examples/snap/README.md`
- `examples/reaxff/HNS/README.txt`
- `examples/PACKAGES/fep/README.md`
- `examples/meam/msmeam/README.md`
- `examples/kim/plugin/README.txt`
- `examples/PACKAGES/pod/Ta/README.md`
- `examples/PACKAGES/pod/InP/README.md`
- `examples/PACKAGES/fep/SPCEhyd/README.md`
- `examples/PACKAGES/fep/CH4hyd/README.md`
- `examples/PACKAGES/fep/CH4-CF4/README.md`
- `examples/PACKAGES/fep/CC-CO/README.md`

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
- `src/INTERLAYER/pair_drip.h`
- `src/INTERLAYER/pair_drip.cpp`
- `src/KSPACE/pair_born_coul_msm.h`
- `src/KSPACE/pair_born_coul_msm.cpp`
- `src/KSPACE/pair_born_coul_long.h`
- `src/KSPACE/pair_born_coul_long.cpp`
- `src/REAXFF/pair_reaxff.h`
- `src/REAXFF/pair_reaxff.cpp`
- `src/MEAM/pair_meam.h`
- `src/MEAM/pair_meam.cpp`
- `src/APIP/pair_pace_apip.h`
- `src/APIP/pair_pace_apip.cpp`
- `src/APIP/pair_pace_fast_apip.h`
- `src/APIP/pair_pace_fast_apip.cpp`
- `src/APIP/pair_pace_precise_apip.h`
- `src/APIP/pair_pace_precise_apip.cpp`
- `src/pair_zero.h`
- `src/pair_zero.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
