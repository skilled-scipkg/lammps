---
name: lammps-src
description: This skill should be used when users ask about src in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Src

## High-Signal Playbook
### Route conditions
- Use this skill when docs are insufficient and behavior must be traced to implementation files.
- Route to `lammps-developer-guide` for broader contribution workflow and policy-level guidance.
- Route to topic skills (`build`, `inputs`, `simulation`, `api`) when the request is usage-oriented, not internals.
- Route to `lammps-troubleshooting` for runtime debugging flow first; escalate here for source-level root cause.

### Triage questions
- Is the request about command behavior, accelerator behavior, or authoring a new style?
- Which doc page defines expected semantics (`pair_coul`, `fix_wall`, `dump`, `Modify_style`, `Modify_region`)?
- Which package variant is active (base, OPENMP, KOKKOS, EXTRA-FIX, LEPTON)?
- Does restart/rRESPA/units behavior matter for this issue?
- Is there an error line with a concrete source location (for example src/modify.cpp:924) to jump from?
- Are we auditing existing behavior or preparing a code change?

### Canonical workflow
1. Start from command docs to lock expected behavior.
2. Map command style to base implementation and package/accelerator variants.
3. Inspect parse/setup paths, then per-step compute/update methods.
4. Cross-check restart/rRESPA/fix_modify behavior against docs.
5. Reproduce with a minimal input before proposing edits.
6. If patching, apply `Modify_style` conventions and keep diff minimal.

### Minimal working example
```LAMMPS
fix xwalls mobile wall/lepton xlo -5.0 "k*(r-rc)^2;k=100.0" 4.0 xhi 5.0 "k*(r-rc)^2;k=100.0" 4.0
```
```bash
rg -n "FixStyle\\(wall/lepton|wall/region" src
rg -n "pair_style coul/long" doc/src/pair_coul.rst
```
Doc anchors: `doc/src/fix_wall.rst`, `doc/src/lepton_expression.rst`, `doc/src/pair_coul.rst`.

### Pitfalls and fixes
- For most wall styles, atoms must not start at/through the wall (`r > 0`) or errors occur (`doc/src/fix_wall.rst`).
- For minimization with wall fixes, enable `fix_modify energy yes` to include wall energy (`doc/src/fix_wall.rst`).
- Dump files without IDs/sorting can silently break downstream mapping (`doc/src/dump.rst`).
- TIP4P Coulomb styles require strict O/H ID ordering and valid type labels (`doc/src/pair_coul.rst`).
- New styles should follow include/namespace/header constraints in `Modify_style` (`doc/src/Modify_style.rst`).
- New region styles must implement the Region virtual-method set (`doc/src/Modify_region.rst`).

### Convergence and validation checks
- Minimal reproducer matches documented behavior before and after edits.
- Base and accelerated variants stay behaviorally consistent.
- Restart/rRESPA behavior matches docs for touched styles.
- Dump/output changes remain parseable and stable for existing tooling.
- Any source patch compiles cleanly and passes targeted tests/examples.

## Scope
- Handle questions about documentation grouped under the 'src' theme.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/pair_coul.rst`
- `doc/src/fix_wall.rst`
- `doc/src/fix_rigid.rst`
- `doc/src/dump.rst`
- `doc/src/Modify_style.rst`
- `doc/src/Manual.rst`
- `doc/src/Modify_region.rst`
- `doc/src/Commands_bond.rst`
- `doc/src/lepton_expression.rst`
- `doc/src/fix_poems.rst`
- `doc/src/fix_ave_spatial_sphere.rst`
- `doc/src/fix_ave_spatial.rst`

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
- `src/fix_wall_region.h`
- `src/fix_wall_region.cpp`
- `src/fix_wall_lj93.h`
- `src/fix_wall_lj93.cpp`
- `src/fix_wall_lj126.h`
- `src/fix_wall_lj126.cpp`
- `src/fix_wall_table.h`
- `src/fix_wall_table.cpp`
- `src/OPENMP/pair_lepton_sphere_omp.h`
- `src/OPENMP/pair_lepton_sphere_omp.cpp`
- `src/OPENMP/pair_lepton_coul_omp.h`
- `src/OPENMP/pair_lepton_coul_omp.cpp`
- `src/LEPTON/pair_lepton_sphere.h`
- `src/LEPTON/pair_lepton_sphere.cpp`
- `src/LEPTON/fix_wall_lepton.h`
- `src/LEPTON/fix_wall_lepton.cpp`
- `src/pair_coul_cut.h`
- `src/pair_coul_cut.cpp`
- `src/KSPACE/pair_coul_long.h`
- `src/KSPACE/pair_coul_long.cpp`
- `src/dump.cpp`
- `src/dump_custom.cpp`
- `src/region.h`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
