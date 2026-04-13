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

#ifdef PAIR_CLASS
// clang-format off
PairStyle(lj/cut/tip4p/long,PairLJCutTIP4PLong);
// clang-format on
#else

#ifndef LMP_PAIR_LJ_CUT_TIP4P_LONG_H
#define LMP_PAIR_LJ_CUT_TIP4P_LONG_H

#include "pair_lj_cut_coul_long.h"

namespace LAMMPS_NS {

class PairLJCutTIP4PLong : public PairLJCutCoulLong {
 public:
  PairLJCutTIP4PLong(class LAMMPS *);
  ~PairLJCutTIP4PLong() override;
  void compute(int, int) override;
  void settings(int, char **) override;
  void coeff(int, char **) override;
  void init_style() override;
  double init_one(int, int) override;
  void write_restart_settings(FILE *fp) override;
  void read_restart_settings(FILE *fp) override;
  void *extract(const char *, int &) override;
  double memory_usage() override;

 protected:
  struct Tip4pSiteCache {
    int iH1;
    int iH2;
    int neigh_stamp;
    int site_stamp;
    double xM[3];
  };

  std::string typeH_str, typeO_str, typeA_str, typeB_str;
  int typeH, typeO;    // atom types of TIP4P water H and O atoms
  int typeA, typeB;    // angle and bond types of TIP4P water
  double alpha;        // geometric constraint parameter for TIP4P

  int nmax;            // info on off-oxygen charge sites
  int **hneigh;        // legacy OPT cache storage
  double **newsite;    // legacy OPT cache storage
  int neigh_stamp;
  int site_stamp;
  Tip4pSiteCache *tip4p_cache;

  template <int, int, int, int> void eval();
  template <int, int, int, int, int, int, int>
  void eval_i(int, int, double, double, double, double, int, int, double *, int *, int, int,
              double, double);
  void grow_tip4p_cache();
  void reset_tip4p_cache_stamps();
  double *tip4p_site(int i, int &iH1, int &iH2, double **x, tagint *tag, int *type)
  {
    Tip4pSiteCache &cache = tip4p_cache[i];

    if (cache.neigh_stamp != neigh_stamp) return tip4p_site_slow(i,iH1,iH2,x,tag,type);

    iH1 = cache.iH1;
    iH2 = cache.iH2;
    if (cache.site_stamp != site_stamp) {
      compute_newsite(x[i],x[iH1],x[iH2],cache.xM);
      cache.site_stamp = site_stamp;
    }

    return cache.xM;
  }
  double *tip4p_site_slow(int, int &, int &, double **, tagint *, int *);
  void compute_newsite(double *, double *, double *, double *);
};

}    // namespace LAMMPS_NS

#endif
#endif
