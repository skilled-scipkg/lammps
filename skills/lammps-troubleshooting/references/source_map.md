# lammps source map: Troubleshooting

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `bugs`
- `common`
- `debug`
- `error`
- `errors`
- `failure`
- `faq`
- `issue`
- `known`
- `messages`
- `problem`
- `src`
- `troubleshoot`
- `troubleshooting`
- `warnings`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/error.h` | score: 20 | matched tokens: error, messages, src
- `src/error.cpp` | score: 20 | matched tokens: error, messages, src
- `src/input.h` | score: 18 | matched tokens: debug, issue, src
- `src/input.cpp` | score: 18 | matched tokens: debug, issue, src
- `src/read_data.cpp` | score: 18 | matched tokens: common, problem, src
- `src/modify.cpp` | score: 18 | matched tokens: debug, issue, src
- `src/update.cpp` | score: 18 | matched tokens: debug, warnings, src
- `src/neighbor.cpp` | score: 18 | matched tokens: common, warnings, src
- `src/domain.cpp` | score: 18 | matched tokens: common, warnings, src
- `src/thermo.cpp` | score: 16 | matched tokens: warnings, troubleshooting, src
- `src/variable.cpp` | score: 16 | matched tokens: common, issue, src
- `src/memory.cpp` | score: 16 | matched tokens: failure, troubleshooting, src
- `src/lammps.cpp` | score: 14 | matched tokens: debug, problem, src
- `src/main.cpp` | score: 14 | matched tokens: debug, problem, src
