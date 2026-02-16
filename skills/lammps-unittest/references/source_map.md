# lammps source map: Unittest

Generated from source roots:
- `unittest`
- `src`
- `fortran`
- `python`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `angle`
- `bond`
- `commands`
- `fortran`
- `formats`
- `force`
- `harness`
- `library`
- `pair`
- `regression`
- `styles`
- `table`
- `test`
- `unittest`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" unittest src fortran python`
- `ctest --test-dir build-test -N | rg "<suite_or_keyword>"`
- If a failure is reproducible, inspect the test file first, then the mapped implementation file.

## Suggested source entry points
- `unittest/force-styles/test_pair_style.cpp` | score: 24 | matched tokens: force, pair, styles, test
- `unittest/force-styles/test_bond_style.cpp` | score: 24 | matched tokens: bond, force, styles, test
- `unittest/force-styles/test_angle_style.cpp` | score: 24 | matched tokens: angle, force, styles, test
- `unittest/force-styles/test_fix_timestep.cpp` | score: 22 | matched tokens: force, styles, test
- `unittest/commands/test_simple_commands.cpp` | score: 22 | matched tokens: commands, test, unittest
- `unittest/cplusplus/test_input_class.cpp` | score: 22 | matched tokens: commands, test, unittest
- `unittest/formats/test_dump_custom.cpp` | score: 22 | matched tokens: formats, test, unittest
- `unittest/c-library/test_library_commands.cpp` | score: 22 | matched tokens: commands, library, test
- `unittest/fortran/test_fortran_commands.f90` | score: 22 | matched tokens: commands, fortran, test
- `src/pair_table.h` | score: 16 | matched tokens: pair, table, unittest
- `src/pair_table.cpp` | score: 16 | matched tokens: pair, table, unittest
- `src/pair_lj_cut.h` | score: 16 | matched tokens: pair, table, unittest
- `src/pair_lj_cut.cpp` | score: 16 | matched tokens: pair, table, unittest
- `src/run.cpp` | score: 16 | matched tokens: commands, test, unittest
- `src/input.cpp` | score: 16 | matched tokens: commands, test, unittest
