---
name: lammps-parallel-hpc
description: This skill should be used when users ask about parallel and hpc in lammps; it prioritizes documentation references and then source inspection only for unresolved details.
---

# lammps: Parallel and HPC

## High-Signal Playbook
### Route conditions
- Use this skill for MPI/OpenMP/GPU launch patterns, scaling checks, and HPC runtime tuning.
- Route to `lammps-build-and-install` for missing accelerator package builds.
- Route to `lammps-simulation-workflows` for workflow-level fix/integrator issues not tied to parallel scaling.

### Triage questions
- Which execution mode is targeted first: MPI-only, MPI+OpenMP, GPU, or KOKKOS?
- What is the node topology (cores, sockets, GPUs) and scheduler launcher?
- Is the issue correctness mismatch or throughput/scaling regression?
- Are dump/restart I/O patterns dominating runtime?
- Are thread and rank affinities pinned explicitly?

### Canonical workflow
1. Start with a known-good small input in serial and confirm baseline output.
2. Run MPI-only, then hybrid MPI+OpenMP with fixed input and compare thermo.
3. Add accelerator suffix/package flags only after CPU baseline matches.
4. Sweep rank/thread layouts while tracking timesteps/s and wall time.
5. Record best-performing launch line and associated hardware binding policy.

### Minimal working example
```bash
export OMP_NUM_THREADS=2
mpirun -np 4 build/lmp -sf omp -pk omp 2 -in examples/melt/in.melt
```
```bash
mpirun -np 4 build/lmp -sf gpu -pk gpu 1 -in examples/melt/in.melt
```
Doc anchors: `doc/src/Speed.rst`, `doc/src/Speed_intel.rst`, `doc/src/Developer_par_openmp.rst`.

### Pitfalls and fixes
- Over-threading (too many ranks x threads) can reduce throughput and increase noise.
- Changing accelerator suffix without package support causes unknown style errors.
- High-frequency dumps can mask compute scaling improvements.
- Non-pinned ranks/threads can produce unstable performance across repeated runs.

### Convergence and validation checks
- Thermodynamic outputs remain consistent across serial and parallel runs (within expected FP noise).
- Timesteps/s improve when moving from serial to tuned parallel layout.
- Repeated runs show low performance variance after affinity pinning.
- No persistent MPI/OpenMP/GPU runtime warnings in logs.

## Scope
- Handle questions about MPI/OpenMP/GPU execution, scaling, and batch systems.
- Keep responses abstract and architectural for large codebases; avoid exhaustive per-function documentation unless requested.

## Primary documentation references
- `doc/src/pair_dispersion_d3.rst`
- `doc/src/package.rst`
- `doc/src/Speed_intel.rst`
- `doc/src/Commands_removed.rst`
- `doc/src/dump_netcdf.rst`
- `doc/src/Developer_plugins.rst`
- `doc/src/Developer_par_openmp.rst`
- `doc/src/Speed.rst`
- `doc/src/Developer_parallel.rst`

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
- `src/comm.h`
- `src/comm.cpp`
- `src/comm_brick.h`
- `src/comm_brick.cpp`
- `src/comm_tiled.h`
- `src/comm_tiled.cpp`
- `src/neighbor.h`
- `src/neighbor.cpp`
- `src/timer.h`
- `src/timer.cpp`
- `src/OPENMP/thr_omp.h`
- `src/OPENMP/thr_omp.cpp`
- `src/OPENMP/fix_nh_omp.h`
- `src/OPENMP/fix_nh_omp.cpp`
- `src/GPU/fix_gpu.h`
- `src/GPU/fix_gpu.cpp`
- `src/KOKKOS/kokkos.h`
- `src/KOKKOS/kokkos.cpp`
- `src/KOKKOS/comm_kokkos.h`
- `src/KOKKOS/comm_kokkos.cpp`
- `src/NETCDF/dump_netcdf_mpiio.h`
- `src/NETCDF/dump_netcdf_mpiio.cpp`
- Prefer targeted source search (for example: `rg -n "<symbol_or_keyword>" fortran lib python src`).
