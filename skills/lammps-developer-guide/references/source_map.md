# lammps source map: Developer Guide

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `architecture`
- `comm`
- `contribute`
- `contributing`
- `contribution`
- `develop`
- `developer`
- `fix`
- `flow`
- `internal`
- `internals`
- `long`
- `modify`
- `neigh`
- `notes`
- `ops`
- `par`
- `part`
- `plugin`
- `src`
- `version`
- `write`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/lammps.h` | score: 22 | matched tokens: architecture, internal, src
- `src/lammps.cpp` | score: 22 | matched tokens: architecture, internal, src
- `src/input.h` | score: 20 | matched tokens: develop, internal, src
- `src/input.cpp` | score: 20 | matched tokens: develop, internal, src
- `src/modify.h` | score: 20 | matched tokens: developer, modify, src
- `src/modify.cpp` | score: 20 | matched tokens: developer, modify, src
- `src/update.h` | score: 20 | matched tokens: developer, flow, src
- `src/update.cpp` | score: 20 | matched tokens: developer, flow, src
- `src/comm.h` | score: 20 | matched tokens: comm, developer, src
- `src/comm.cpp` | score: 20 | matched tokens: comm, developer, src
- `src/neighbor.h` | score: 20 | matched tokens: developer, neigh, src
- `src/neighbor.cpp` | score: 20 | matched tokens: developer, neigh, src
- `src/fix.h` | score: 18 | matched tokens: developer, fix, src
- `src/pair.h` | score: 18 | matched tokens: developer, src, write
- `src/pointers.h` | score: 18 | matched tokens: architecture, internal, src
- `src/error.h` | score: 16 | matched tokens: developer, notes, src
- `src/error.cpp` | score: 16 | matched tokens: developer, notes, src
- `src/EXTRA-FIX/fix_numdiff.h` | score: 16 | matched tokens: developer, fix, src
- `src/EXTRA-FIX/fix_numdiff.cpp` | score: 16 | matched tokens: developer, fix, src
