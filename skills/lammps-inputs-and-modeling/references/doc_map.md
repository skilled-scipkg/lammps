# lammps documentation map: Inputs and Modeling

Generated from documentation roots:
- `doc`
- `examples`
- `python/examples`
- `unittest`
- `tools/regression-tests`

Total docs grouped in this topic: 49

## File inventory
- `examples/PACKAGES/rhok/README.md` | title: The Interface Pinning method for studying solid-liquid transitions | headings: The Interface Pinning method for studying solid-liquid transitions; About the method; Implimentation in LAMMPS
- `examples/PACKAGES/ipi/README.md` | title: i-PI path integral interface examples | headings: i-PI path integral interface examples; Path integral simulation of graphene; How to run i-PI
- `doc/documentation_conventions.md` | title: Outline of LAMMPS documentation file conventions | headings: Outline of LAMMPS documentation file conventions; File format and tools; Work in progress
- `doc/src/pair_lambda_input_apip.rst` | title: pair_style lambda/input/apip command | headings: pair_style lambda/input/apip command; Syntax; pair_style lambda/input/csp/apip command
- `doc/src/Run_output.rst` | title: Screen and logfile output | headings: Screen and logfile output; Section \|  min time  \|  avg time  \|  max time  \|%varavg\| %total; Error message output
- `doc/src/Python_examples.rst` | title: Example Python scripts | headings: Example Python scripts; | ``trivial.py``         | read/run a LAMMPS input script through Python                      |; | ``demo.py``            | invoke various LAMMPS library interface routines                   |
- `doc/src/pair_hdnnp.rst` | title: NNP EXTRAPOLATION WARNING ### STRUCTURE:      0 ATOM:       119 ELEMENT: Cu SYMFUNC:   32 TYPE:  3 VALUE:  2.166E-02 MIN:  2.003E-05 MAX:  1.756E-02 | headings: NNP EXTRAPOLATION WARNING ### STRUCTURE:      0 ATOM:       119 ELEMENT: Cu SYMFUNC:   32 TYPE:  3 VALUE:  2.166E-02 MIN:  2.003E-05 MAX:  1.756E-02; NNP EW SUMMARY ### TS:        100 EW         11 EWPERSTEP  1.100E-01; pair_style hdnnp command
- `doc/src/molecule.rst` | title: Water molecule. TIP3P geometry | headings: Water molecule. TIP3P geometry; header section:; body section:
- `doc/src/kim_commands.rst` | title: kim command | headings: kim command; Syntax; Examples
- `doc/src/fix_qtb.rst` | title: (liquid methane modeled with the REAX force field, real units) | headings: (liquid methane modeled with the REAX force field, real units); (quartz modeled with the BKS force field, metal units); fix qtb command
- `doc/src/fix_qbmsst.rst` | title: (liquid methane modeled with the REAX force field, real units) | headings: (liquid methane modeled with the REAX force field, real units); (quartz modeled with the BKS force field, metal units); fix qbmsst command
- `doc/src/fix_bond_react.rst` | title: this is a map file | headings: this is a map file; in LAMMPS input script; in Constraints section of map file
- `doc/src/compute_heat_flux.rst` | title: Sample LAMMPS input script for thermal conductivity of solid Ar | headings: Sample LAMMPS input script for thermal conductivity of solid Ar; convert from LAMMPS real units to SI; setup problem
- `doc/src/Run_formats.rst` | title: full line comment | headings: full line comment; some global settings; ^^ command    ^^ argument(s)
- `doc/src/Howto_structured_data.rst` | title: create multi-index data frame | headings: create multi-index data frame; output only the first 3 value for steps 200 to 300 of the column Pressure; convert YAML to perl as nested hash and array references
- `doc/src/Howto_moltemplate.rst` | title: Distribute the molecules on a 5x5x5 cubic grid with spacing 4.6 | headings: Distribute the molecules on a 5x5x5 cubic grid with spacing 4.6; Set the simulation box.; Note: The lines below in the "In Run" section are often omitted.
- `doc/src/Howto_chunk.rst` | title: Use chunks to calculate system properties | headings: Use chunks to calculate system properties; Compute chunk/atom command:; | atoms in same molecule                                  | chunk ID = molecule ID                                                                                                          |
- `doc/src/Howto_amber2lammps.rst` | title: direct download | headings: direct download; clone repository; Ubuntu/Debian
- `doc/src/Examples.rst` | title: Example scripts | headings: Example scripts; Lowercase directories; | airebo      | polyethylene with AIREBO potential                               |
- `doc/src/Developer_unittest.rst` | title: Adding tests for unit testing | headings: Adding tests for unit testing; Tests for utility functions; FFT Testing Infrastructure
- `doc/src/Developer_code_design.rst` | title: Code design | headings: Code design; Object-oriented code; Compositing and Inheritance
- `doc/src/Commands_category.rst` | title: Commands by category | headings: Commands by category; Initialization; Setup simulation box
- `doc/src/boundary.rst` | title: boundary command | headings: boundary command; Syntax; Examples
- `doc/src/Howto.rst` | title: Howto discussions | headings: Howto discussions; General howto; Settings howto
- `doc/src/Howto_viscosity.rst` | title: Sample LAMMPS input script for viscosity of liquid Ar | headings: Sample LAMMPS input script for viscosity of liquid Ar; convert from LAMMPS real units to SI; setup problem
- `doc/src/Speed_measure.rst` | title: Measuring performance | headings: Measuring performance; Factors that influence performance; Examples comparing serial performance
- `doc/src/Howto_bioFF.rst` | title: CHARMM, AMBER, COMPASS, DREIDING, and OPLS force fields | headings: CHARMM, AMBER, COMPASS, DREIDING, and OPLS force fields; CHARMM and AMBER; COMPASS
- `doc/src/Commands_structure.rst` | title: Input script structure | headings: Input script structure; Initialization; System definition
- `doc/src/Howto_type_labels.rst` | title: Type labels | headings: Type labels; Use of type labels in LAMMPS input or output; Commands that can use label types
- `doc/src/Howto_tip4p.rst` | title: Water molecule. 3 point geometry for OPC model | headings: Water molecule. 3 point geometry for OPC model; Water molecule. Explicit TIP4P geometry for use with fix rigid; TIP4P and OPC water models
- `doc/src/Modify_command.rst` | title: Input script command style | headings: Input script command style; | command | operations performed by the new command |
- `doc/src/Howto_tip5p.rst` | title: Water molecule. Explicit TIP5P geometry for use with fix rigid | headings: Water molecule. Explicit TIP5P geometry for use with fix rigid; TIP5P water model
- `doc/src/Howto_tip3p.rst` | title: Water molecule. TIP3P geometry | headings: Water molecule. TIP3P geometry; TIP3P water model
- `doc/src/Howto_spc.rst` | title: Water molecule. SPC/E geometry | headings: Water molecule. SPC/E geometry; SPC and SPC/E water model
- `doc/src/Commands_parse.rst` | title: Parsing rules for input scripts | headings: Parsing rules for input scripts; System temperature = $t
- `unittest/force-styles/tests/gauss_exp.txt` | title: Gaussian orbital exponents (required for fix qtpie/reaxff) taken from Table 2.2 | headings: Gaussian orbital exponents (required for fix qtpie/reaxff) taken from Table 2.2; of Chen, J. (2009). Theory and applications of fluctuating-charge models.; The units of the exponents are 1 / (Bohr radius)^2 .
- `examples/reaxff/water/gauss_exp.txt` | title: Gaussian orbital exponents (required for fix qtpie/reaxff) taken from Table 2.2 | headings: Gaussian orbital exponents (required for fix qtpie/reaxff) taken from Table 2.2; of Chen, J. (2009). Theory and applications of fluctuating-charge models.; The units of the exponents are 1 / (Bohr radius)^2 .
- `examples/mc/H2O.txt` | title: Water molecule. SPC/E model. | headings: Water molecule. SPC/E model.
- `examples/mc/CO2.txt` | title: CO2 molecule file. TraPPE model. | headings: CO2 molecule file. TraPPE model.
- `doc/src/Modify_gran_sub_mod.rst` | title: Granular Sub-Model styles | headings: Granular Sub-Model styles
- `doc/src/Howto_polarizable.rst` | title: Polarizable models | headings: Polarizable models
- `doc/src/Howto_multiple.rst` | title: Run multiple simulations from one input script | headings: Run multiple simulations from one input script
- `doc/src/Howto_granular.rst` | title: Granular models | headings: Granular models
- `doc/src/Howto_coreshell.rst` | title: Adiabatic core/shell model | headings: Adiabatic core/shell model
- `doc/src/Howto_bpm.rst` | title: Bonded particle models | headings: Bonded particle models
- `doc/src/Howto_amoeba.rst` | title: AMOEBA and HIPPO force fields | headings: AMOEBA and HIPPO force fields
- `doc/src/Howto_FFgeneral.rst` | title: Some general force field considerations | headings: Some general force field considerations
- `doc/src/Commands_input.rst` | title: LAMMPS input scripts | headings: LAMMPS input scripts
- `doc/src/Classes_input.rst` | title: LAMMPS Input Base Class | headings: LAMMPS Input Base Class
