---
name: lammps-unittest
description: This skill should be used when users ask about unittest in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Unittest

## High-Signal Playbook
### Route conditions
- Use this skill for unit/regression test selection, failure diagnosis, and coverage checks around behavior changes.
- Route to `lammps-troubleshooting` for failures that cannot be reproduced in test harnesses.
- Route to `lammps-build-and-install` when test binaries/targets cannot be configured.

### Triage questions
- Which subsystem changed (pair/fix/command/format/library interface)?
- Do we need fast local subset tests or broader CI-like coverage?
- Is failure in golden-data comparison, parser logic, or floating-point tolerance?
- Are package-specific tests gated by unavailable packages?

### Canonical workflow
1. Configure a testing-enabled build.
2. Run discovery (`ctest -N`) and select the smallest relevant test subset.
3. Reproduce failures with `--output-on-failure`.
4. Map failing assertions back to tested source functions.
5. Add/adjust targeted tests only for intended behavior changes.
6. Re-run touched subsets, then a wider smoke selection.

### Minimal working example
```bash
cmake -S cmake -B build-test -C cmake/presets/basic.cmake -D ENABLE_TESTING=on
cmake --build build-test -j
ctest --test-dir build-test -N | rg "force-styles|commands|cplusplus"
ctest --test-dir build-test --output-on-failure -R force-styles
```
```bash
build-test/lmp -in unittest/commands/in.fourmol
```
Doc anchors: `unittest/README.md`, `unittest/force-styles/CMakeLists.txt`.

### Pitfalls and fixes
- Running only full suites slows iteration and hides the first regression source.
- Golden table files can be valid while tolerance/assertion logic is wrong; inspect both.
- Package-gated tests silently skip if packages are missing; verify build flags first.

### Convergence and validation checks
- Targeted test subset passes after code changes.
- Updated behavior is covered by at least one deterministic test.
- No unrelated failures appear in neighboring subsystem subsets.
- Repeated runs produce stable pass/fail outcomes.

## Scope
- Handle questions about documentation grouped under the 'unittest' theme.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `unittest/README.md`
- `unittest/force-styles/tests/pair_table_lj_cut.txt`
- `unittest/force-styles/tests/bond_table.txt`
- `unittest/force-styles/tests/pair_table_beck.txt`
- `unittest/fortran/greetings.txt`
- `unittest/fortran/atomdata.txt`
- `unittest/force-styles/tests/pair_table_bitmap.txt`
- `unittest/force-styles/tests/harmonic_dihedral.txt`
- `unittest/force-styles/tests/angle_table.txt`
- `unittest/force-styles/tests/table_CG_CG_CG.txt`
- `unittest/force-styles/tests/table_CG_CG.txt`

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
- `unittest/force-styles/test_pair_style.cpp`
- `unittest/force-styles/test_bond_style.cpp`
- `unittest/force-styles/test_angle_style.cpp`
- `unittest/commands/test_simple_commands.cpp`
- `unittest/cplusplus/test_input_class.cpp`
- `unittest/formats/test_dump_custom.cpp`
- `unittest/c-library/test_library_commands.cpp`
- `src/pair_table.h`
- `src/pair_table.cpp`
- `src/pair_lj_cut.h`
- `src/pair_lj_cut.cpp`
- `src/run.cpp`
- `src/input.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" unittest src fortran python`).
