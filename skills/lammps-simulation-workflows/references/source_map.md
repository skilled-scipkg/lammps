# lammps source map: Simulation Workflows

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `berendsen`
- `command`
- `conductivity`
- `development`
- `dynamical`
- `dynamics`
- `eff`
- `fix`
- `flow`
- `force`
- `github`
- `integrator`
- `matrix`
- `numdiff`
- `packages`
- `phonon`
- `pipeline`
- `piston`
- `rescale`
- `run`
- `silicon`
- `simulation`
- `sphere`
- `spring`
- `src`
- `state`
- `step`
- `store`
- `temp`
- `tfmc`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/EFF/fix_temp_rescale_eff.h` | score: 25 | matched tokens: eff, fix, rescale, src, temp
- `src/EFF/fix_temp_rescale_eff.cpp` | score: 25 | matched tokens: eff, fix, rescale, src, temp
- `src/fix_thermal_conductivity.h` | score: 20 | matched tokens: conductivity, fix, src, thermal
- `src/fix_thermal_conductivity.cpp` | score: 20 | matched tokens: conductivity, fix, src, thermal
- `src/fix_temp_rescale.h` | score: 20 | matched tokens: fix, rescale, src, temp
- `src/fix_temp_rescale.cpp` | score: 20 | matched tokens: fix, rescale, src, temp
- `src/fix_temp_berendsen.h` | score: 20 | matched tokens: berendsen, fix, src, temp
- `src/fix_temp_berendsen.cpp` | score: 20 | matched tokens: berendsen, fix, src, temp
- `src/fix_store_state.h` | score: 20 | matched tokens: fix, src, state, store
- `src/fix_store_state.cpp` | score: 20 | matched tokens: fix, src, state, store
- `src/fix_store_force.h` | score: 20 | matched tokens: fix, force, src, store
- `src/fix_store_force.cpp` | score: 20 | matched tokens: fix, force, src, store
- `src/SHOCK/fix_wall_piston.h` | score: 20 | matched tokens: fix, piston, src, wall
- `src/SHOCK/fix_wall_piston.cpp` | score: 20 | matched tokens: fix, piston, src, wall
- `src/PHONON/dynamical_matrix.h` | score: 20 | matched tokens: dynamical, matrix, phonon, src
- `src/PHONON/dynamical_matrix.cpp` | score: 20 | matched tokens: dynamical, matrix, phonon, src
- `src/KOKKOS/fix_wall_flow_kokkos.h` | score: 20 | matched tokens: fix, flow, src, wall
- `src/KOKKOS/fix_wall_flow_kokkos.cpp` | score: 20 | matched tokens: fix, flow, src, wall
- `src/KOKKOS/fix_temp_rescale_kokkos.h` | score: 20 | matched tokens: fix, rescale, src, temp
- `src/KOKKOS/fix_temp_rescale_kokkos.cpp` | score: 20 | matched tokens: fix, rescale, src, temp
- `src/KOKKOS/fix_temp_berendsen_kokkos.h` | score: 20 | matched tokens: berendsen, fix, src, temp
- `src/KOKKOS/fix_temp_berendsen_kokkos.cpp` | score: 20 | matched tokens: berendsen, fix, src, temp
- `src/EXTRA-FIX/fix_wall_flow.h` | score: 20 | matched tokens: fix, flow, src, wall
- `src/EXTRA-FIX/fix_wall_flow.cpp` | score: 20 | matched tokens: fix, flow, src, wall
- `src/EXTRA-FIX/fix_viscous_sphere.h` | score: 20 | matched tokens: fix, sphere, src, viscous
- `src/EXTRA-FIX/fix_viscous_sphere.cpp` | score: 20 | matched tokens: fix, sphere, src, viscous
- `src/fix_ave_time.h` | score: 17 | matched tokens: fix, src, time
- `src/fix_ave_time.cpp` | score: 17 | matched tokens: fix, src, time
- `src/fix_wall_table.h` | score: 15 | matched tokens: fix, src, wall
- `src/fix_wall_table.cpp` | score: 15 | matched tokens: fix, src, wall
