/* -*- c++ -*- ----------------------------------------------------------
   LAMMPS - Large-scale Atomic/Molecular Massively Parallel Simulator
   https://www.lammps.org/, Sandia National Laboratories
   LAMMPS development team: developers@lammps.org

   Copyright (2003) Sandia Corporation.  Under the terms of Contract
   DE-AC04-94AL85000 with Sandia Corporation, the U.S. Government retains
   certain rights in this software.  This software is distributed under
   the GNU General Public License.

   See the README file in the top-level LAMMPS directory.
------------------------------------------------------------------------- */

#ifdef BOND_CLASS
// clang-format off
BondStyle(class2,BondClass2);
// clang-format on
#else

#ifndef LMP_BOND_CLASS2_H
#define LMP_BOND_CLASS2_H

#include "bond.h"

#include <vector>

namespace LAMMPS_NS {

struct BondClass2AngleHotEntry {
  double delx1, dely1, delz1, rsq1, r1;
  double delx2, dely2, delz2, rsq2, r2;
};

extern std::vector<BondClass2AngleHotEntry> bond_class2_hot_angle_cache;
extern bigint bond_class2_hot_angle_timestep;
extern int bond_class2_hot_angle_nanglelist;
extern bool bond_class2_hot_angle_valid;

class BondClass2 : public Bond {
 public:
  BondClass2(class LAMMPS *);
  ~BondClass2() override;
  void compute(int, int) override;
  void coeff(int, char **) override;
  double equilibrium_distance(int) override;
  void write_restart(FILE *) override;
  void read_restart(FILE *) override;
  void write_data(FILE *) override;
  double single(int, double, int, int, double &) override;
  void born_matrix(int, double, int, int, double &, double &) override;
  void *extract(const char *, int &) override;

 protected:
  double *r0, *k2, *k3, *k4;

  virtual void allocate();
  void eval_one_type_hot(int);
  template <int EVFLAG, int EFLAG, int NEWTON_BOND> void eval(int);
  template <int EVFLAG, int EFLAG, int NEWTON_BOND> void eval_one_type(int);
};

}    // namespace LAMMPS_NS

#endif
#endif
