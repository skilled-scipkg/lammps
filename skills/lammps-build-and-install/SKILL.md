---
name: lammps-build-and-install
description: This skill should be used when users ask about build and install in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Build and Install

## High-Signal Playbook
### Route conditions
- Use this skill when the user needs a working `lmp` binary, package-enabled build, or Python module install.
- Route to `lammps-parallel-hpc` for scheduler/job-script tuning and node-level scaling strategy.
- Route to `lammps-api-and-scripting` for Python API usage details after install.
- Route to `lammps-troubleshooting` when compile/runtime errors persist after a clean rebuild.

### Triage questions
- Is a distro package enough, or is a source build required (`doc/src/Install_linux.rst`)?
- Which accelerators are required now: MPI, OPENMP, GPU, KOKKOS (`doc/src/Speed_omp.rst`, `doc/src/Speed_gpu.rst`, `doc/src/Speed_packages.rst`)?
- Which optional packages/styles must be present (`lmp -help`)?
- Is the Python module required (shared-library build + `make install-python`) (`doc/src/Python_install.rst`)?
- Is this a clean CMake build directory, or was a legacy make package install used (`doc/src/Howto_cmake.rst`, `doc/src/Build_package.rst`)?
- Do we need plugin/unit-test builds (`examples/plugins/CMakeLists.txt`, `unittest/CMakeLists.txt`)?

### Canonical workflow
1. Choose binary install vs source build (`doc/src/Install_linux.rst`).
2. For source builds, create out-of-source `build/` and keep `src/` pristine (`doc/src/Howto_cmake.rst`).
3. Configure with presets plus explicit package flags (`doc/src/Howto_cmake.rst`, `doc/src/Build_package.rst`).
4. Build with `cmake --build .` and verify enabled styles via `lmp -help`.
5. Run a smoke input (`in.lj` or package example) before deeper changes (`doc/src/Install_linux.rst`, `examples/PACKAGES/pod/README.md`).
6. If Python is needed, install module/wheel from the built shared library (`doc/src/Python_install.rst`).
7. Run relevant tests (`ctest`, unittest targets) for the touched feature area.

### Minimal working example
```bash
cd path/to/lammps
mkdir -p build && cd build
cmake -C ../cmake/presets/basic.cmake -D PKG_ML-POD=on ../cmake
cmake --build .
cd ../examples/PACKAGES/pod/Ta
lmp -in in.fitpod
```
Doc anchors: `doc/src/Howto_cmake.rst`, `examples/PACKAGES/pod/README.md`, `examples/PACKAGES/pod/Ta/README.md`.

### Pitfalls and fixes
- Static prebuilt binaries do not include the Python module/shared library; build shared from source if Python is required (`doc/src/Install_linux.rst`, `doc/src/Python_install.rst`).
- Mixing make-installed packages with CMake causes configuration failures; clean with `make no-all purge` before CMake (`doc/src/Howto_cmake.rst`, `doc/src/Build_package.rst`).
- Building without required package flags causes "unknown style" runtime errors; verify with `lmp -help` and rebuild.
- OPENMP/GPU runs misconfigured by thread/task layout; start from documented launch patterns (`doc/src/Speed_omp.rst`, `doc/src/Speed_gpu.rst`).
- Python module/library mismatch raises version/load errors; keep `PYTHONPATH`/`LD_LIBRARY_PATH` aligned with the built library (`doc/src/Python_install.rst`, `doc/src/Python_module.rst`).

### Convergence and validation checks
- `lmp -help` contains all required packages and accelerator variants.
- Short serial and MPI smoke runs complete without dangerous neighbor warnings.
- Python import test succeeds and reports the expected LAMMPS version.
- Accelerator run reproduces baseline thermodynamics within expected floating-point noise.

## Scope
- Handle questions about build, installation, compilation, and environment setup.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `python/examples/ipython/README.md`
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
- `cmake/CMakeLists.txt`
- `cmake/presets/basic.cmake`
- `cmake/presets/kokkos-cuda.cmake`
- `cmake/Modules/Packages/KOKKOS.cmake`
- `cmake/Modules/Packages/PYTHON.cmake`
- `lib/kokkos/simd/src/CMakeLists.txt`
- `lib/kokkos/core/src/CMakeLists.txt`
- `lib/kokkos/containers/src/CMakeLists.txt`
- `lib/kokkos/algorithms/src/CMakeLists.txt`
- `lib/kokkos/cmake/compile_tests/clang_omp.cpp`
- `lib/kokkos/cmake/Dependencies.cmake`
- `lib/kokkos/CMakeLists.txt`
- `lib/kokkos/simd/CMakeLists.txt`
- `lib/kokkos/core/CMakeLists.txt`
- `python/install.py`
- `python/lammps/core.py`
- `src/library.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
