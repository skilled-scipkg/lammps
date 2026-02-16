# lammps source map: Examples and Tutorials

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `argon`
- `born`
- `cf4`
- `ch4`
- `ch4hyd`
- `cookbook`
- `drip`
- `elastic`
- `fep`
- `hns`
- `howto`
- `inp`
- `interlayer`
- `kim`
- `matrix`
- `mbx`
- `meam`
- `msmeam`
- `pace`
- `packages`
- `pair`
- `plugin`
- `plumed`
- `pod`
- `print`
- `reaxff`
- `snap`
- `spcehyd`
- `src`
- `walkthrough`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/INTERLAYER/pair_drip.h` | score: 20 | matched tokens: drip, interlayer, pair, src
- `src/INTERLAYER/pair_drip.cpp` | score: 20 | matched tokens: drip, interlayer, pair, src
- `src/KSPACE/pair_born_coul_msm.h` | score: 17 | matched tokens: born, pace, pair, src
- `src/KSPACE/pair_born_coul_msm.cpp` | score: 17 | matched tokens: born, pace, pair, src
- `src/KSPACE/pair_born_coul_long.h` | score: 17 | matched tokens: born, pace, pair, src
- `src/KSPACE/pair_born_coul_long.cpp` | score: 17 | matched tokens: born, pace, pair, src
- `src/pair_zero.h` | score: 15 | matched tokens: pair, src, zero
- `src/pair_zero.cpp` | score: 15 | matched tokens: pair, src, zero
- `src/pair_zbl_const.h` | score: 15 | matched tokens: pair, src, zbl
- `src/pair_zbl.h` | score: 15 | matched tokens: pair, src, zbl
- `src/pair_zbl.cpp` | score: 15 | matched tokens: pair, src, zbl
- `src/pair_born.h` | score: 15 | matched tokens: born, pair, src
- `src/pair_born.cpp` | score: 15 | matched tokens: born, pair, src
- `src/APIP/pair_pace_precise_apip.h` | score: 15 | matched tokens: pace, pair, src
- `src/APIP/pair_pace_precise_apip.cpp` | score: 15 | matched tokens: pace, pair, src
- `src/APIP/pair_pace_fast_apip.h` | score: 15 | matched tokens: pace, pair, src
- `src/APIP/pair_pace_fast_apip.cpp` | score: 15 | matched tokens: pace, pair, src
- `src/APIP/pair_pace_apip.h` | score: 15 | matched tokens: pace, pair, src
- `src/APIP/pair_pace_apip.cpp` | score: 15 | matched tokens: pace, pair, src
- `src/REAXFF/pair_reaxff.h` | score: 15 | matched tokens: pair, reaxff, src
- `src/REAXFF/pair_reaxff.cpp` | score: 15 | matched tokens: pair, reaxff, src
- `src/OPENMP/pair_zbl_omp.h` | score: 15 | matched tokens: pair, src, zbl
- `src/OPENMP/pair_zbl_omp.cpp` | score: 15 | matched tokens: pair, src, zbl
- `src/OPENMP/pair_tersoff_zbl_omp.h` | score: 15 | matched tokens: pair, src, zbl
- `src/OPENMP/pair_tersoff_zbl_omp.cpp` | score: 15 | matched tokens: pair, src, zbl
- `src/OPENMP/pair_reaxff_omp.h` | score: 15 | matched tokens: pair, reaxff, src
- `src/OPENMP/pair_reaxff_omp.cpp` | score: 15 | matched tokens: pair, reaxff, src
- `src/OPENMP/pair_meam_spline_omp.h` | score: 15 | matched tokens: meam, pair, src
- `src/OPENMP/pair_meam_spline_omp.cpp` | score: 15 | matched tokens: meam, pair, src
- `src/OPENMP/pair_born_omp.h` | score: 15 | matched tokens: born, pair, src
