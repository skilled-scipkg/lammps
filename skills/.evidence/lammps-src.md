# Evidence: lammps-src

## Primary docs
- `doc/src/pair_coul.rst`
- `doc/src/fix_wall.rst`
- `doc/src/fix_rigid.rst`
- `doc/src/dump.rst`
- `doc/src/Modify_style.rst`
- `doc/src/Manual.rst`
- `doc/src/Modify_region.rst`
- `doc/src/Commands_bond.rst`
- `doc/src/lepton_expression.rst`
- `doc/src/fix_poems.rst`
- `doc/src/fix_ave_spatial_sphere.rst`
- `doc/src/fix_ave_spatial.rst`

## Primary source entry points
- `skills/lammps-src/references/doc_map.md`
- `src/fix_wall_region.h`
- `src/fix_wall_region.cpp`
- `src/OPENMP/pair_lepton_sphere_omp.h`
- `src/OPENMP/pair_lepton_sphere_omp.cpp`
- `src/OPENMP/pair_lepton_coul_omp.h`
- `src/OPENMP/pair_lepton_coul_omp.cpp`
- `src/LEPTON/pair_lepton_sphere.h`
- `src/LEPTON/pair_lepton_sphere.cpp`
- `src/LEPTON/pair_lepton_coul.h`
- `src/LEPTON/pair_lepton_coul.cpp`
- `src/LEPTON/fix_wall_lepton.h`
- `src/LEPTON/fix_wall_lepton.cpp`
- `src/KOKKOS/fix_wall_region_kokkos.h`
- `src/KOKKOS/fix_wall_region_kokkos.cpp`
- `src/GRANULAR/fix_wall_gran_region.h`
- `src/GRANULAR/fix_wall_gran_region.cpp`
- `src/EXTRA-FIX/fix_wall_region_ees.h`
- `src/EXTRA-FIX/fix_wall_region_ees.cpp`
- `src/region_sphere.h`

## Extracted headings
- Tabulated wall potential UNITS: real

## Executable command hints
- Python code in the ``tools/tabulate`` folder of the LAMMPS source code

## Warnings and pitfalls
- complementary error-function. The potential corrects issues in the Wolf
- are error-function and complementary error-function terms.  This
- all particles in the group, or LAMMPS will generate an error.  This
- .. warning::
- must be 0 in that dimension, else an error is generated.
- incorrect.  The amount of error this induces depends on the amount of
- visualizations or results.  LAMMPS will print a warning in such cases.
- LAMMPS will terminate with an error otherwise.
- - compilers can emit a warning if the constant is not used and thus can
