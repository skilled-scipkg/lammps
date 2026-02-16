# lammps source map: Parallel and HPC

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `commands`
- `developer`
- `dispersion`
- `dump`
- `gpu`
- `hpc`
- `intel`
- `mpi`
- `netcdf`
- `openmp`
- `package`
- `pair`
- `par`
- `parallel`
- `performance`
- `plugins`
- `removed`
- `scaling`
- `slurm`
- `speed`
- `src`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/comm.h` | score: 22 | matched tokens: mpi, parallel, src
- `src/comm.cpp` | score: 22 | matched tokens: mpi, parallel, src
- `src/comm_brick.h` | score: 22 | matched tokens: mpi, parallel, src
- `src/comm_brick.cpp` | score: 22 | matched tokens: mpi, parallel, src
- `src/comm_tiled.h` | score: 22 | matched tokens: mpi, parallel, src
- `src/comm_tiled.cpp` | score: 22 | matched tokens: mpi, parallel, src
- `src/neighbor.h` | score: 20 | matched tokens: openmp, parallel, src
- `src/neighbor.cpp` | score: 20 | matched tokens: openmp, parallel, src
- `src/timer.h` | score: 20 | matched tokens: performance, scaling, src
- `src/timer.cpp` | score: 20 | matched tokens: performance, scaling, src
- `src/OPENMP/thr_omp.h` | score: 20 | matched tokens: openmp, parallel, src
- `src/OPENMP/thr_omp.cpp` | score: 20 | matched tokens: openmp, parallel, src
- `src/OPENMP/fix_nh_omp.h` | score: 18 | matched tokens: openmp, performance, src
- `src/OPENMP/fix_nh_omp.cpp` | score: 18 | matched tokens: openmp, performance, src
- `src/GPU/fix_gpu.h` | score: 18 | matched tokens: gpu, package, src
- `src/GPU/fix_gpu.cpp` | score: 18 | matched tokens: gpu, package, src
- `src/KOKKOS/kokkos.h` | score: 18 | matched tokens: hpc, parallel, src
- `src/KOKKOS/kokkos.cpp` | score: 18 | matched tokens: hpc, parallel, src
- `src/KOKKOS/comm_kokkos.h` | score: 18 | matched tokens: hpc, parallel, src
- `src/KOKKOS/comm_kokkos.cpp` | score: 18 | matched tokens: hpc, parallel, src
- `src/NETCDF/dump_netcdf_mpiio.h` | score: 16 | matched tokens: dump, mpi, netcdf, src
- `src/NETCDF/dump_netcdf_mpiio.cpp` | score: 16 | matched tokens: dump, mpi, netcdf, src
