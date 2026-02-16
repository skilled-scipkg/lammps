# lammps documentation map: Build and Install

Generated from documentation roots:
- `doc`
- `examples`
- `python/examples`
- `unittest`
- `tools/regression-tests`

Total docs grouped in this topic: 48

## File inventory
- `python/examples/ipython/README.md` | title: IPython and Jupyter Notebooks | headings: IPython and Jupyter Notebooks; $ cd lammps; $ cd build
- `doc/utils/converters/README.md` | title: LAMMPS Documentation Utilities | headings: LAMMPS Documentation Utilities; Contents; Prerequisites
- `examples/PACKAGES/pod/README.md` | title: Compile LAMMPS/POD | headings: Compile LAMMPS/POD; Compile LAMMPS/POD with Kokkos; Fit a POD potential for Tantalum
- `unittest/CMakeLists.txt` | title: -*- CMake -*- build file for automated testing | headings: -*- CMake -*- build file for automated testing; This file is part of LAMMPS; Created by Axel Kohlmeyer and Richard Berger
- `unittest/python/CMakeLists.txt` | title: -*- CMake -*- file for tests calling Python from LAMMPS (and importing | headings: -*- CMake -*- file for tests calling Python from LAMMPS (and importing; the LAMMPS module inside those functions). This can do an "anonymous"; import of symbols from the executable, so the shared library is not
- `doc/src/Speed_opt.rst` | title: OPT package | headings: OPT package; Required hardware/software; Building LAMMPS with the OPT package
- `doc/src/Install_linux.rst` | title: Download an executable for Linux | headings: Download an executable for Linux; Pre-built static Linux x86_64 executables; Pre-built Ubuntu and Debian Linux executables
- `unittest/utils/CMakeLists.txt` | title: -*- CMake -*- file for tests of utily functions and classes in LAMMPS | headings: -*- CMake -*- file for tests of utily functions and classes in LAMMPS; Test nbody bigint type capacity (>INT_MAX values); Test nbody MPI communication with large values (requires MPI)
- `unittest/force-styles/CMakeLists.txt` | title: -*- CMake -*- file for tests of classes computing or modifying forces | headings: -*- CMake -*- file for tests of classes computing or modifying forces; download and build a local copy of libyaml; we always use static linkage with local compiled libyaml
- `examples/plugins/CMakeLists.txt` | title: -*- CMake -*- file for plugin examples. | headings: -*- CMake -*- file for plugin examples.; The is meant to be used as a template for plugins that are; distributed independent from the LAMMPS package.
- `doc/src/Tools.rst` | title: if LAMMPS_CACHING_DIR is different from default, make sure to set it first | headings: if LAMMPS_CACHING_DIR is different from default, make sure to set it first; export LAMMPS_CACHING_DIR=path/to/folder; Auxiliary tools
- `doc/src/Speed_packages.rst` | title: Accelerator packages | headings: Accelerator packages; | :doc:`GPU Package <Speed_gpu>`          | for GPUs via CUDA, OpenCL, or ROCm HIP                |; | :doc:`INTEL Package <Speed_intel>`      | for Intel CPUs and Intel Xeon Phi                     |
- `doc/src/Speed_omp.rst` | title: 1 MPI task, 16 threads according to OMP_NUM_THREADS | headings: 1 MPI task, 16 threads according to OMP_NUM_THREADS; 1 MPI task, no threads, optimized kernels; 4 MPI tasks, 4 threads/task
- `doc/src/Speed_gpu.rst` | title: of CPU cores.  Assignment of multiple MPI tasks to a GPU will happen | headings: of CPU cores.  Assignment of multiple MPI tasks to a GPU will happen; 1 MPI task uses 1 GPU; 12 MPI tasks share 2 GPUs on a single 16-core (or whatever) node
- `doc/src/Python_install.rst` | title: Installation | headings: Installation; Installing the LAMMPS Python Module and Shared Library; | File                   | Location                                                 | Notes                                                       |
- `doc/src/Modify_requirements.rst` | title: Requirements for contributions to LAMMPS | headings: Requirements for contributions to LAMMPS; Motivation; Licensing requirements (strict)
- `doc/src/Install.rst` | title: Install LAMMPS | headings: Install LAMMPS; | ``README``      | Short description of the LAMMPS package     |; | ``LICENSE``     | GNU General Public License (GPL)            |
- `doc/src/Howto_wsl.rst` | title: prints out the current value of the PWD variable | headings: prints out the current value of the PWD variable; Using LAMMPS on Windows 10 with WSL; Installation
- `doc/src/Howto_python.rst` | title: create virtual envrionment named 'testing' | headings: create virtual envrionment named 'testing'; activate 'testing' environment; install LAMMPS package in virtualenv
- `doc/src/Howto_peri.rst` | title: 3D Peridynamic simulation with projectile" | headings: 3D Peridynamic simulation with projectile"; Create desired target; Make 1 atom type
- `doc/src/Howto_cmake.rst` | title: Using CMake with LAMMPS | headings: Using CMake with LAMMPS; Prerequisites; Build versus source directory
- `doc/src/Developer_write_pair.rst` | title: Writing new pair styles | headings: Writing new pair styles; Package and build system considerations; Case 1: a pairwise additive model
- `doc/src/Build_settings.rst` | title: Optional build settings | headings: Optional build settings; C++17 standard compliance; FFT library
- `doc/src/Build_package.rst` | title: build LAMMPS with most commonly used packages, but then remove | headings: build LAMMPS with most commonly used packages, but then remove; those requiring additional library or tools, but still enable; GPU package and configure it for using CUDA. You can run.
- `doc/src/Build_manual.rst` | title: Build the LAMMPS documentation | headings: Build the LAMMPS documentation; Build using GNU make; Build using CMake
- `doc/src/Build_extras.rst` | title: AMDGPU target (ROCm <= 4.0) | headings: AMDGPU target (ROCm <= 4.0); AMDGPU target (ROCm >= 4.1); CUDA target (not recommended, use GPU_API=cuda)
- `doc/src/Build_development.rst` | title: Development build options | headings: Development build options; Monitor compilation flags (CMake only); Report missing and unneeded '#include' statements (CMake only)
- `doc/src/Build_windows.rst` | title: Notes for building LAMMPS on Windows | headings: Notes for building LAMMPS on Windows; General remarks; Running Linux on Windows
- `examples/kim/plugin/CMakeLists.txt` | title: -*- CMake -*- file for building plugins. | headings: -*- CMake -*- file for building plugins.; The is meant to be used as a template for plugins that are; distributed independent from the LAMMPS package.
- `examples/COUPLE/simple/CMakeLists.txt` | title: -*- CMake -*- file for simple examples using the LAMMPS library interface | headings: -*- CMake -*- file for simple examples using the LAMMPS library interface; enforce out-of-source build; by default, install into $HOME/.local (not /usr/local),
- `examples/COUPLE/plugin/CMakeLists.txt` | title: -*- CMake -*- file for example programs that use the LAMMPS library | headings: -*- CMake -*- file for example programs that use the LAMMPS library; where the library is loaded dynamically at runtime.; enforce out-of-source build
- `examples/PACKAGES/plumed/plugin/CMakeLists.txt` | title: -*- CMake -*- build system for plugin examples. | headings: -*- CMake -*- build system for plugin examples.; The is meant to be used as a template for plugins that are; distributed independent from the LAMMPS package.
- `examples/PACKAGES/pace/plugin/CMakeLists.txt` | title: -*- CMake -*- build system for plugin examples. | headings: -*- CMake -*- build system for plugin examples.; The is meant to be used as a template for plugins that are; distributed independent from the LAMMPS package.
- `examples/PACKAGES/mbx/plugin/CMakeLists.txt` | title: -*- CMake -*- build system for plugin examples. | headings: -*- CMake -*- build system for plugin examples.; The is meant to be used as a template for plugins that are; distributed independent from the LAMMPS package.
- `unittest/fortran/CMakeLists.txt` | title: -*- CMake -*- file for testing the Fortran interface to LAMMPS | headings: -*- CMake -*- file for testing the Fortran interface to LAMMPS; GNU Fortran 4.8.x on RHEL/CentOS 7.x is not sufficient to compile the Fortran module.; Also GNU Fortran 7.x on Ubuntu18.04LTS is not sufficient. Work around flang being detected as GNU
- `doc/src/Build_prerequisites.rst` | title: Prerequisites | headings: Prerequisites; CMake build system; GNU build system
- `doc/src/Build_link.rst` | title: Link LAMMPS as a library to another code | headings: Link LAMMPS as a library to another code; Link with LAMMPS as a static library; Link with LAMMPS as a shared library
- `unittest/formats/CMakeLists.txt` | title: -*- CMake -*- file for tests of file reading or writing classes and functions in LAMMPS | headings: -*- CMake -*- file for tests of file reading or writing classes and functions in LAMMPS; try to mitigate possible OpenMPI bug
- `unittest/commands/CMakeLists.txt` | title: -*- CMake -*- file for testing LAMMPS commands | headings: -*- CMake -*- file for testing LAMMPS commands; tests for the plugin command require the PLUGIN package
- `unittest/c-library/CMakeLists.txt` | title: -*- CMake -*- file for testing the c-library interface | headings: -*- CMake -*- file for testing the c-library interface; simple run tests for coupling to the LAMMPS library
- `unittest/cplusplus/CMakeLists.txt` | title: -*- CMake -*- file for testing the direct calls to individual C++ classes | headings: -*- CMake -*- file for testing the direct calls to individual C++ classes
- `doc/src/Install_windows.rst` | title: Download an executable for Windows | headings: Download an executable for Windows
- `doc/src/Install_tarball.rst` | title: Download source and documentation as a tarball | headings: Download source and documentation as a tarball
- `doc/src/Install_mac.rst` | title: Download an executable for macOS | headings: Download an executable for macOS
- `doc/src/Install_git.rst` | title: Download the LAMMPS source with git | headings: Download the LAMMPS source with git
- `doc/src/Install_conda.rst` | title: Download an executable for Linux or macOS via Conda | headings: Download an executable for Linux or macOS via Conda
- `doc/src/Build_diskspace.rst` | title: Notes for saving disk space when building LAMMPS from source | headings: Notes for saving disk space when building LAMMPS from source
- `doc/src/Build.rst` | title: Build LAMMPS | headings: Build LAMMPS
