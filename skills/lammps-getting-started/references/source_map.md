# lammps source map: Getting Started

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `authors`
- `basics`
- `build`
- `cite`
- `citing`
- `classes`
- `cmake`
- `features`
- `getting`
- `intro`
- `introduction`
- `jax`
- `make`
- `mliap`
- `modify`
- `nonfeatures`
- `opensource`
- `overview`
- `portability`
- `quickstart`
- `run`
- `src`
- `started`
- `website`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/main.cpp` | score: 20 | matched tokens: intro, run, src
- `src/lammps.cpp` | score: 20 | matched tokens: intro, overview, src
- `src/input.cpp` | score: 20 | matched tokens: basics, run, src
- `src/read_data.cpp` | score: 20 | matched tokens: basics, input, src
- `src/run.h` | score: 18 | matched tokens: run, src, started
- `src/run.cpp` | score: 18 | matched tokens: run, src, started
- `src/update.cpp` | score: 18 | matched tokens: basics, run, src
- `src/thermo.cpp` | score: 18 | matched tokens: basics, run, src
- `src/modify.cpp` | score: 18 | matched tokens: modify, overview, src
- `src/create_atoms.cpp` | score: 16 | matched tokens: basics, intro, src
- `src/velocity.cpp` | score: 16 | matched tokens: basics, intro, src
- `src/pair_lj_cut.h` | score: 16 | matched tokens: basics, features, src
- `src/pair_lj_cut.cpp` | score: 16 | matched tokens: basics, features, src
- `src/fix_nve.h` | score: 16 | matched tokens: basics, run, src
- `src/fix_nve.cpp` | score: 16 | matched tokens: basics, run, src
