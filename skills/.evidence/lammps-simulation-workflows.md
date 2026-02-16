# Evidence: lammps-simulation-workflows

## Primary docs
- `examples/numdiff/README.md`
- `examples/PACKAGES/phonon/dynamical_matrix_command/Silicon/README.md`
- `examples/PACKAGES/phonon/dynamical_matrix_command/python/README.md`
- `doc/github-development-workflow.md`
- `doc/src/fix_widom.rst`
- `doc/src/fix_wall_piston.rst`
- `doc/src/fix_wall_flow.rst`
- `doc/src/fix_viscous_sphere.rst`
- `doc/src/fix_viscous.rst`
- `doc/src/fix_viscosity.rst`
- `doc/src/fix_vector.rst`
- `doc/src/fix_tmd.rst`

## Primary source entry points
- `skills/lammps-simulation-workflows/references/doc_map.md`
- `src/EFF/fix_temp_rescale_eff.h`
- `src/EFF/fix_temp_rescale_eff.cpp`
- `src/fix_thermal_conductivity.h`
- `src/fix_thermal_conductivity.cpp`
- `src/fix_temp_rescale.h`
- `src/fix_temp_rescale.cpp`
- `src/fix_temp_berendsen.h`
- `src/fix_temp_berendsen.cpp`
- `src/fix_store_state.h`
- `src/fix_store_state.cpp`
- `src/fix_store_force.h`
- `src/fix_store_force.cpp`
- `src/SHOCK/fix_wall_piston.h`
- `src/SHOCK/fix_wall_piston.cpp`
- `src/PHONON/dynamical_matrix.h`
- `src/PHONON/dynamical_matrix.cpp`
- `src/KOKKOS/fix_wall_flow_kokkos.h`
- `src/KOKKOS/fix_wall_flow_kokkos.cpp`
- `src/KOKKOS/fix_temp_rescale_kokkos.h`

## Extracted headings
- LAMMPS NUMDIFF EXAMPLES FOR FORCES, VIRIAL, and BORN MATRIX
- Numerical Difference Fixes and Computes
- Required LAMMPS packages: EXTRA-FIX, EXTRA-COMPUTE
- LAMMPS LATTICE DYNAMICS COMMANDS
- DYNAMICAL MATRIX CALCULATOR
- Requires: MANYBODY and MOLECULE packages
- Requires: MANYBODY and MOLECULE packages and the Python Library Interface
- Outline of the GitHub Development Workflow
- Table of Contents
- GitHub Merge Management
- Pull Requests
- Pull Request Assignments

## Executable command hints
- mpirun -np $NP lmp_mpi -in.numdiff
- mpirun -np $NP lmp_mpi -in in.silicon -out out.silicon
- python dynmat.py

## Warnings and pitfalls
- keyword and issue a warning message.
- LAMMPS issues a warning when using long-range electrostatics (kspace)
- error.
- When the specified flow has a high velocity, a lost atoms error can
- occur (see :doc:`error messages <Errors_messages>`).  If this
