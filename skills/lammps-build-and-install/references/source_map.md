# lammps source map: Build and Install

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `build`
- `cmake`
- `cmakelists`
- `compile`
- `converters`
- `dependencies`
- `force`
- `gpu`
- `howto`
- `install`
- `installation`
- `ipython`
- `linux`
- `make`
- `modify`
- `omp`
- `opt`
- `packages`
- `peri`
- `plugins`
- `pod`
- `requirements`
- `speed`
- `src`
- `styles`
- `tools`
- `unittest`
- `utils`
- `wsl`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `lib/kokkos/simd/src/CMakeLists.txt` | score: 24 | matched tokens: cmake, cmakelists, make, src
- `lib/kokkos/core/src/CMakeLists.txt` | score: 24 | matched tokens: cmake, cmakelists, make, src
- `lib/kokkos/containers/src/CMakeLists.txt` | score: 24 | matched tokens: cmake, cmakelists, make, src
- `lib/kokkos/algorithms/src/CMakeLists.txt` | score: 24 | matched tokens: cmake, cmakelists, make, src
- `lib/kokkos/cmake/compile_tests/clang_omp.cpp` | score: 21 | matched tokens: cmake, compile, make, omp
- `lib/kokkos/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/simd/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/core/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/containers/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/algorithms/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/simd/unit_tests/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/core/unit_test/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/core/perf_test/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/containers/unit_tests/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/containers/performance_tests/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/algorithms/unit_tests/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/algorithms/perf_test/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/core/unit_test/headers_self_contained/CMakeLists.txt` | score: 19 | matched tokens: cmake, cmakelists, make
- `lib/kokkos/cmake/compile_tests/get_sve_hw_vl.cpp` | score: 18 | matched tokens: cmake, compile, make, omp
- `lib/kokkos/cmake/compile_tests/cuda_compute_capability.cc` | score: 18 | matched tokens: cmake, compile, make, omp
- `lib/kokkos/cmake/compile_tests/cplusplus20.cpp` | score: 18 | matched tokens: cmake, compile, make, omp
- `lib/kokkos/cmake/compile_tests/amd_apu.cc` | score: 18 | matched tokens: cmake, compile, make, omp
- `src/Makefile` | score: 17 | matched tokens: make, src
- `src/STUBS/Makefile` | score: 17 | matched tokens: make, src
- `lib/kokkos/cmake/kokkos_install.cmake` | score: 16 | matched tokens: cmake, install, make
- `lib/kokkos/cmake/Dependencies.cmake` | score: 16 | matched tokens: cmake, dependencies, make
- `lib/kokkos/cmake/build_env_info.cmake` | score: 16 | matched tokens: build, cmake, make
- `src/OPENMP/pair_peri_pmb_omp.h` | score: 15 | matched tokens: omp, peri, src
- `src/OPENMP/pair_peri_pmb_omp.cpp` | score: 15 | matched tokens: omp, peri, src
- `src/OPENMP/pair_peri_lps_omp.h` | score: 15 | matched tokens: omp, peri, src
