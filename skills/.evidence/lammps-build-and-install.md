# Evidence: lammps-build-and-install

## Primary docs
- `doc/utils/converters/README.md`
- `examples/PACKAGES/pod/README.md`
- `unittest/CMakeLists.txt`
- `unittest/python/CMakeLists.txt`
- `doc/src/Speed_opt.rst`
- `doc/src/Install_linux.rst`
- `unittest/utils/CMakeLists.txt`
- `unittest/force-styles/CMakeLists.txt`
- `examples/plugins/CMakeLists.txt`
- `doc/src/Tools.rst`
- `doc/src/Speed_packages.rst`
- `doc/src/Speed_omp.rst`

## Primary source entry points
- `skills/lammps-build-and-install/references/doc_map.md`
- `lib/kokkos/simd/src/CMakeLists.txt`
- `lib/kokkos/core/src/CMakeLists.txt`
- `lib/kokkos/containers/src/CMakeLists.txt`
- `lib/kokkos/algorithms/src/CMakeLists.txt`
- `lib/kokkos/cmake/compile_tests/clang_omp.cpp`
- `lib/kokkos/CMakeLists.txt`
- `lib/kokkos/simd/CMakeLists.txt`
- `lib/kokkos/core/CMakeLists.txt`
- `lib/kokkos/containers/CMakeLists.txt`
- `lib/kokkos/algorithms/CMakeLists.txt`
- `lib/kokkos/simd/unit_tests/CMakeLists.txt`
- `lib/kokkos/core/unit_test/CMakeLists.txt`
- `lib/kokkos/core/perf_test/CMakeLists.txt`
- `lib/kokkos/containers/unit_tests/CMakeLists.txt`
- `lib/kokkos/containers/performance_tests/CMakeLists.txt`
- `lib/kokkos/algorithms/unit_tests/CMakeLists.txt`
- `lib/kokkos/algorithms/perf_test/CMakeLists.txt`
- `lib/kokkos/core/unit_test/headers_self_contained/CMakeLists.txt`
- `lib/kokkos/cmake/compile_tests/get_sve_hw_vl.cpp`

## Extracted headings
- LAMMPS Documentation Utilities
- Contents
- Prerequisites
- Sphinx requirements
- Installation
- Usage
- single files
- multiple files
- Backwards compatibility with txt2html
- RST portions
- Compile LAMMPS/POD
- Compile LAMMPS/POD with Kokkos

## Executable command hints
- python setup.py install
- ${MPIEXEC_PREFLAGS} ${EXECUTABLE} ${MPIEXEC_POSTFLAGS} ${ARGS})
- mpirun -np 4 lmp_mpi -sf opt -in in.script   # run in parallel
- python module, which depends on it, is not included.
- mpirun -np 2 lmp -in in.lj
- ${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/check_tests.py

## Warnings and pitfalls
- set(cxx_strict_flags "-Wno-error -Wno-unused-command-line-argument")
- # check if the compiled executable will error out on an invalid command line flag
- PASS_REGULAR_EXPRESSION "ERROR: Invalid command-line argument.*")
- # unit test for error stats class
