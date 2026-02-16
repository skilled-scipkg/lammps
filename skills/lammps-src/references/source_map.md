# lammps source map: Src

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `atc`
- `ave`
- `bench`
- `bond`
- `commands`
- `compare`
- `coul`
- `dump`
- `dumps`
- `expression`
- `fix`
- `lepton`
- `list`
- `modify`
- `packages`
- `pair`
- `poems`
- `region`
- `rigid`
- `spatial`
- `speed`
- `sphere`
- `src`
- `style`
- `tips`
- `variable`
- `wall`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/fix_wall_region.h` | score: 20 | matched tokens: fix, region, src, wall
- `src/fix_wall_region.cpp` | score: 20 | matched tokens: fix, region, src, wall
- `src/OPENMP/pair_lepton_sphere_omp.h` | score: 20 | matched tokens: lepton, pair, sphere, src
- `src/OPENMP/pair_lepton_sphere_omp.cpp` | score: 20 | matched tokens: lepton, pair, sphere, src
- `src/OPENMP/pair_lepton_coul_omp.h` | score: 20 | matched tokens: coul, lepton, pair, src
- `src/OPENMP/pair_lepton_coul_omp.cpp` | score: 20 | matched tokens: coul, lepton, pair, src
- `src/LEPTON/pair_lepton_sphere.h` | score: 20 | matched tokens: lepton, pair, sphere, src
- `src/LEPTON/pair_lepton_sphere.cpp` | score: 20 | matched tokens: lepton, pair, sphere, src
- `src/LEPTON/pair_lepton_coul.h` | score: 20 | matched tokens: coul, lepton, pair, src
- `src/LEPTON/pair_lepton_coul.cpp` | score: 20 | matched tokens: coul, lepton, pair, src
- `src/LEPTON/fix_wall_lepton.h` | score: 20 | matched tokens: fix, lepton, src, wall
- `src/LEPTON/fix_wall_lepton.cpp` | score: 20 | matched tokens: fix, lepton, src, wall
- `src/KOKKOS/fix_wall_region_kokkos.h` | score: 20 | matched tokens: fix, region, src, wall
- `src/KOKKOS/fix_wall_region_kokkos.cpp` | score: 20 | matched tokens: fix, region, src, wall
- `src/GRANULAR/fix_wall_gran_region.h` | score: 20 | matched tokens: fix, region, src, wall
- `src/GRANULAR/fix_wall_gran_region.cpp` | score: 20 | matched tokens: fix, region, src, wall
- `src/EXTRA-FIX/fix_wall_region_ees.h` | score: 20 | matched tokens: fix, region, src, wall
- `src/EXTRA-FIX/fix_wall_region_ees.cpp` | score: 20 | matched tokens: fix, region, src, wall
- `src/region_sphere.h` | score: 15 | matched tokens: region, sphere, src
- `src/region_sphere.cpp` | score: 15 | matched tokens: region, sphere, src
- `src/pair_lj_cut_coul_cut.h` | score: 15 | matched tokens: coul, pair, src
- `src/pair_lj_cut_coul_cut.cpp` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_wolf.h` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_wolf.cpp` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_dsf.h` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_dsf.cpp` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_debye.h` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_debye.cpp` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_cut.h` | score: 15 | matched tokens: coul, pair, src
- `src/pair_coul_cut.cpp` | score: 15 | matched tokens: coul, pair, src
