# Evidence: lammps-inputs-and-modeling

## Primary docs
- `examples/PACKAGES/rhok/README.md`
- `examples/PACKAGES/ipi/README.md`
- `doc/documentation_conventions.md`
- `doc/src/pair_lambda_input_apip.rst`
- `doc/src/Run_output.rst`
- `doc/src/Python_examples.rst`
- `doc/src/pair_hdnnp.rst`
- `doc/src/molecule.rst`
- `doc/src/kim_commands.rst`
- `doc/src/fix_qtb.rst`
- `doc/src/fix_qbmsst.rst`
- `doc/src/fix_bond_react.rst`

## Primary source entry points
- `skills/lammps-inputs-and-modeling/references/doc_map.md`
- `src/APIP/pair_lambda_input_csp_apip.h`
- `src/APIP/pair_lambda_input_csp_apip.cpp`
- `src/APIP/pair_lambda_input_apip.h`
- `src/APIP/pair_lambda_input_apip.cpp`
- `src/compute_heat_flux.h`
- `src/compute_heat_flux.cpp`
- `src/APIP/pair_lambda_zone_apip.h`
- `src/APIP/pair_lambda_zone_apip.cpp`
- `src/APIP/fix_lambda_thermostat_apip.h`
- `src/APIP/fix_lambda_thermostat_apip.cpp`
- `src/APIP/fix_lambda_apip.h`
- `src/APIP/fix_lambda_apip.cpp`
- `src/TALLY/compute_heat_flux_virial_tally.h`
- `src/TALLY/compute_heat_flux_virial_tally.cpp`
- `src/TALLY/compute_heat_flux_tally.h`
- `src/TALLY/compute_heat_flux_tally.cpp`
- `src/REACTION/fix_bond_react.h`
- `src/REACTION/fix_bond_react.cpp`
- `src/QTB/fix_qbmsst.h`

## Extracted headings
- The Interface Pinning method for studying solid-liquid transitions
- About the method
- Implimentation in LAMMPS
- Example: the Lennard-Jones (LJ) model
- Contact
- Outline of LAMMPS documentation file conventions
- File format and tools
- Work in progress
- General structure
- Formatting conventions
- Required steps when adding a custom style to LAMMPS
- Required additional steps when adding a new package to LAMMPS

## Executable command hints
- $PATHTOIPI/i-pi i-pi_input.xml
- $LAMMPS -in in.graphene

## Warnings and pitfalls
- strong warnings can be put into a `.. warning::` block.
- Error message output
- Depending on the error function arguments when it is called in the
- source code, there will be one to four lines of error output.
- The line starts with "ERROR: ", followed by the error message and
- information about the location in the source where the error function
- ERROR: Fix print timestep variable nevery returned a bad timestep: 9900 (src/fix_print.cpp:131)
- input using the continuation character '&', then the error will print
- ERROR: Unrecognized fix style 'printf' (src/modify.cpp:924)
- ERROR: Illegal fix print nevery value -100; must be > 0 (src/fix_print.cpp:41)
- warning may look like this:
- ### NNP EXTRAPOLATION WARNING ### STRUCTURE:      0 ATOM:       119 ELEMENT: Cu SYMFUNC:   32 TYPE:  3 VALUE:  2.166E-02 MIN:  2.003E-05 MAX:  1.756E-02
