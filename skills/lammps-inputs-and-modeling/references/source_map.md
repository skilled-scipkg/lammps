# lammps source map: Inputs and Modeling

Generated from source roots:
- `fortran`
- `lib`
- `python`
- `src`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `amber2lammps`
- `apip`
- `basis`
- `bond`
- `boundary`
- `chunk`
- `commands`
- `compute`
- `conventions`
- `data`
- `developer`
- `field`
- `fix`
- `flux`
- `force`
- `forcefield`
- `formats`
- `geometry`
- `hdnnp`
- `heat`
- `howto`
- `input`
- `inputs`
- `ipi`
- `kim`
- `lambda`
- `material`
- `model`
- `modeling`
- `molecule`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" fortran lib python src`
- `rg -n "class|def|struct|namespace" fortran lib python src`
- If a doc mentions a function/class, search that exact symbol first, then inspect nearby implementation files.

## Suggested source entry points
- `src/APIP/pair_lambda_input_csp_apip.h` | score: 25 | matched tokens: apip, input, lambda, pair, src
- `src/APIP/pair_lambda_input_csp_apip.cpp` | score: 25 | matched tokens: apip, input, lambda, pair, src
- `src/APIP/pair_lambda_input_apip.h` | score: 25 | matched tokens: apip, input, lambda, pair, src
- `src/APIP/pair_lambda_input_apip.cpp` | score: 25 | matched tokens: apip, input, lambda, pair, src
- `src/compute_heat_flux.h` | score: 20 | matched tokens: compute, flux, heat, src
- `src/compute_heat_flux.cpp` | score: 20 | matched tokens: compute, flux, heat, src
- `src/APIP/pair_lambda_zone_apip.h` | score: 20 | matched tokens: apip, lambda, pair, src
- `src/APIP/pair_lambda_zone_apip.cpp` | score: 20 | matched tokens: apip, lambda, pair, src
- `src/APIP/fix_lambda_thermostat_apip.h` | score: 20 | matched tokens: apip, fix, lambda, src
- `src/APIP/fix_lambda_thermostat_apip.cpp` | score: 20 | matched tokens: apip, fix, lambda, src
- `src/APIP/fix_lambda_apip.h` | score: 20 | matched tokens: apip, fix, lambda, src
- `src/APIP/fix_lambda_apip.cpp` | score: 20 | matched tokens: apip, fix, lambda, src
- `src/TALLY/compute_heat_flux_virial_tally.h` | score: 20 | matched tokens: compute, flux, heat, src
- `src/TALLY/compute_heat_flux_virial_tally.cpp` | score: 20 | matched tokens: compute, flux, heat, src
- `src/TALLY/compute_heat_flux_tally.h` | score: 20 | matched tokens: compute, flux, heat, src
- `src/TALLY/compute_heat_flux_tally.cpp` | score: 20 | matched tokens: compute, flux, heat, src
- `src/REACTION/fix_bond_react.h` | score: 20 | matched tokens: bond, fix, react, src
- `src/REACTION/fix_bond_react.cpp` | score: 20 | matched tokens: bond, fix, react, src
- `src/QTB/fix_qbmsst.h` | score: 20 | matched tokens: fix, qbmsst, qtb, src
- `src/QTB/fix_qbmsst.cpp` | score: 20 | matched tokens: fix, qbmsst, qtb, src
- `src/MOLECULE/pair_hbond_dreiding_morse.h` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/MOLECULE/pair_hbond_dreiding_morse.cpp` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/MOLECULE/pair_hbond_dreiding_lj.h` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/MOLECULE/pair_hbond_dreiding_lj.cpp` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/EXTRA-MOLECULE/pair_hbond_dreiding_morse_angleoffset.h` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/EXTRA-MOLECULE/pair_hbond_dreiding_morse_angleoffset.cpp` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/EXTRA-MOLECULE/pair_hbond_dreiding_lj_angleoffset.h` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/EXTRA-MOLECULE/pair_hbond_dreiding_lj_angleoffset.cpp` | score: 17 | matched tokens: bond, molecule, pair, src
- `src/fix_store_force.h` | score: 15 | matched tokens: fix, force, src
- `src/fix_store_force.cpp` | score: 15 | matched tokens: fix, force, src
