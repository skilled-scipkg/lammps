# Evidence: lammps-api-and-scripting

## Primary docs
- `doc/src/pair_python.rst`
- `doc/src/pair_lambda_zone_apip.rst`
- `doc/src/improper_class2.rst`
- `doc/src/angle_class2.rst`
- `doc/src/Python_module.rst`
- `doc/src/Developer_platform.rst`
- `doc/src/pair_multi_lucy_rx.rst`
- `doc/src/pair_multi_lucy.rst`
- `doc/src/pair_eam_apip.rst`
- `doc/src/pair_pace_apip.rst`
- `doc/src/pair_fep_soft.rst`
- `doc/src/pair_exp6_rx.rst`

## Primary source entry points
- `skills/lammps-api-and-scripting/references/doc_map.md`
- `src/FEP/pair_lj_class2_soft.h`
- `src/FEP/pair_lj_class2_soft.cpp`
- `src/FEP/pair_lj_class2_coul_long_soft.h`
- `src/FEP/pair_lj_class2_coul_long_soft.cpp`
- `src/FEP/pair_lj_class2_coul_cut_soft.h`
- `src/FEP/pair_lj_class2_coul_cut_soft.cpp`
- `src/APIP/pair_lambda_zone_apip.h`
- `src/APIP/pair_lambda_zone_apip.cpp`
- `src/APIP/pair_pace_precise_apip.h`
- `src/APIP/pair_pace_precise_apip.cpp`
- `src/APIP/pair_pace_fast_apip.h`
- `src/APIP/pair_pace_fast_apip.cpp`
- `src/APIP/pair_pace_apip.h`
- `src/APIP/pair_pace_apip.cpp`
- `src/APIP/pair_lambda_input_csp_apip.h`
- `src/APIP/pair_lambda_input_csp_apip.cpp`
- `src/APIP/pair_lambda_input_apip.h`
- `src/APIP/pair_lambda_input_apip.cpp`
- `src/APIP/pair_eam_fs_apip.h`

## Extracted headings
- set coeffs: 48*eps*sig**12, 24*eps*sig**6,
- 4*eps*sig**12,  4*eps*sig**6
- set coeffs: K, r0
- Density-dependent function (one or more comment or blank lines)

## Executable command hints
- python file.  If a mapping value is specified as NULL, the mapping is
- python module. The python pair style simply assumes that force and
- Python interface.  It is a wrapper around the :ref:`LAMMPS C library

## Warnings and pitfalls
- .. warning::
- It is important that the order of the I,J,K atoms in each angle
