---
name: lammps-utils
description: This skill should be used when users ask about utils in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Utils

## High-Signal Playbook
### Route conditions
- Use this skill for utility-layer behavior: tokenization, file readers, argument parsing, and doc utility scripts that affect simulation workflows.
- Route to `lammps-build-and-install` for dependency/toolchain setup issues.
- Route to `lammps-analysis-and-output` when the issue is output interpretation rather than utility parsing.

### Triage questions
- Is the failure in reading/parsing an input, data, or potential table file?
- Is the behavior in core C++ utility classes or in doc/converter scripts?
- Can the issue be reproduced with a minimal file and `run 0`?
- Are locale/path/encoding assumptions involved?

### Canonical workflow
1. Reproduce with the smallest input/potential file possible.
2. Identify which reader/tokenizer utility is on the path.
3. Inspect the corresponding utility class and error path.
4. Validate fix with targeted format/unit tests.
5. Re-run the original reproducer to ensure no regression.

### Minimal working example
```LAMMPS
units lj
atom_style atomic
lattice fcc 0.8442
region box block 0 3 0 3 0 3
create_box 1 box
create_atoms 1 box
pair_style table linear 1000
pair_coeff 1 1 unittest/force-styles/tests/pair_table_lj_cut.txt LJ_11 2.5
run 0
```
```bash
ctest --test-dir build-test --output-on-failure -R formats
```
Doc anchors: `doc/utils/converters/README.md`, `doc/src/Tools.rst`.

### Pitfalls and fixes
- Ambiguous parser errors often come from malformed table headers, not style logic.
- Path-dependent scripts may pass locally but fail in CI with different working directories.
- Utility fixes that change token handling can affect multiple commands; run neighboring parser tests.

### Convergence and validation checks
- Minimal parser reproducer runs to completion or returns expected diagnostic text.
- Targeted `formats`/utility tests pass after edits.
- No new parse regressions appear in unrelated file readers.

## Scope
- Handle questions about documentation grouped under the 'utils' theme.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/utils/requirements.txt`
- `doc/utils/sphinx-config/false_positives.txt`
- `doc/utils/sphinx-config/_extra/robots.txt`
- `doc/utils/sphinx-config/_themes/lammps_theme/OFL-License.txt`
- `doc/utils/sphinx-config/_themes/lammps_theme/Apache-License-2.0.txt`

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
- `src/utils.h`
- `src/utils.cpp`
- `src/tokenizer.h`
- `src/tokenizer.cpp`
- `src/text_file_reader.h`
- `src/text_file_reader.cpp`
- `src/table_file_reader.h`
- `src/table_file_reader.cpp`
- `src/potential_file_reader.h`
- `src/potential_file_reader.cpp`
- `src/platform.h`
- `src/platform.cpp`
- `src/arg_info.h`
- `src/arg_info.cpp`
- `doc/utils/converters/lammpsdoc/txt2rst.py`
- `doc/utils/converters/lammpsdoc/doc_anchor_check.py`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" src doc/utils`).
