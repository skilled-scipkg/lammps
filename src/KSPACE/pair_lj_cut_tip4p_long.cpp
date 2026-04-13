// clang-format off
/* ----------------------------------------------------------------------
   LAMMPS - Large-scale Atomic/Molecular Massively Parallel Simulator
   https://www.lammps.org/, Sandia National Laboratories
   LAMMPS development team: developers@lammps.org

   Copyright (2003) Sandia Corporation.  Under the terms of Contract
   DE-AC04-94AL85000 with Sandia Corporation, the U.S. Government retains
   certain rights in this software.  This software is distributed under
   the GNU General Public License.

   See the README file in the top-level LAMMPS directory.
------------------------------------------------------------------------- */

/* ----------------------------------------------------------------------
   Contributing authors: Amalie Frischknecht and Ahmed Ismail (SNL)
   simpler force assignment added by Rolf Isele-Holder (Aachen University)
------------------------------------------------------------------------- */

#include "pair_lj_cut_tip4p_long.h"

#include "angle.h"
#include "atom.h"
#include "bond.h"
#include "comm.h"
#include "domain.h"
#include "force.h"
#include "neighbor.h"
#include "neigh_list.h"
#include "memory.h"
#include "error.h"
#include "ewald_const.h"

#include <cmath>
#include <cstring>
#include <limits>

using namespace LAMMPS_NS;
using namespace EwaldConst;

using dbl3_t = struct {
  double x, y, z;
};

/* ---------------------------------------------------------------------- */

PairLJCutTIP4PLong::PairLJCutTIP4PLong(LAMMPS *lmp) :
  PairLJCutCoulLong(lmp)
{
  tip4pflag = 1;
  ewaldflag = pppmflag = 1;  // for clarity, though inherited from parent class

  single_enable = 0;
  respa_enable = 0;
  writedata = 1;

  nmax = 0;
  hneigh = nullptr;
  newsite = nullptr;
  neigh_stamp = 1;
  site_stamp = 1;
  tip4p_cache = nullptr;

  // TIP4P cannot compute virial as F dot r
  // due to finding bonded H atoms which are not near O atom

  no_virial_fdotr_compute = 1;
}

/* ---------------------------------------------------------------------- */

PairLJCutTIP4PLong::~PairLJCutTIP4PLong()
{
  memory->destroy(hneigh);
  memory->destroy(newsite);
  memory->destroy(tip4p_cache);
}

/* ---------------------------------------------------------------------- */

void PairLJCutTIP4PLong::compute(int eflag, int vflag)
{
  ev_init(eflag,vflag);

  grow_tip4p_cache();

  if (site_stamp == std::numeric_limits<int>::max()) reset_tip4p_cache_stamps();
  ++site_stamp;

  if (neighbor->ago == 0) {
    if (neigh_stamp == std::numeric_limits<int>::max()) reset_tip4p_cache_stamps();
    ++neigh_stamp;
  }

  if (!ncoultablebits) {
    if (evflag) {
      if (eflag) {
        if (vflag) return eval<1,1,1,1>();
        else return eval<1,1,1,0>();
      } else {
        if (vflag) return eval<1,1,0,1>();
        else return eval<1,1,0,0>();
      }
    } else return eval<1,0,0,0>();
  } else {
    if (evflag) {
      if (eflag) {
        if (vflag) return eval<0,1,1,1>();
        else return eval<0,1,1,0>();
      } else {
        if (vflag) return eval<0,1,0,1>();
        else return eval<0,1,0,0>();
      }
    } else return eval<0,0,0,0>();
  }
}

/* ---------------------------------------------------------------------- */

template <int CTABLE, int EVFLAG, int EFLAG, int VFLAG>
void PairLJCutTIP4PLong::eval()
{
  const auto * _noalias const x = (dbl3_t *) atom->x[0];
  double **x_d = atom->x;
  double *q = atom->q;
  tagint *tag = atom->tag;
  int *type = atom->type;
  int *ilist = list->ilist;
  int *numneigh = list->numneigh;
  int **firstneigh = list->firstneigh;
  const int inum = list->inum;
  const int nlocal = atom->nlocal;
  const double cut_coulsqplus = (cut_coul+2.0*qdist) * (cut_coul+2.0*qdist);
  const bool pure_water = (atom->ntypes == 2);

  for (int ii = 0; ii < inum; ii++) {
    const int i = ilist[ii];
    const double qtmp = q[i];
    const double xtmp = x[i].x;
    const double ytmp = x[i].y;
    const double ztmp = x[i].z;
    const int itype = type[i];
    int *jlist = firstneigh[i];
    const int jnum = numneigh[i];

    if (itype == typeO) {
      int iH1, iH2;
      double *x1 = tip4p_site(i,iH1,iH2,x_d,tag,type);
      const double site_delx = x1[0] - xtmp;
      const double site_dely = x1[1] - ytmp;
      const double site_delz = x1[2] - ztmp;
      const double cut_coul_plus_i_site =
        cut_coul + sqrt(site_delx*site_delx + site_dely*site_dely + site_delz*site_delz);
      const double cut_coulsq_i_h = cut_coul_plus_i_site * cut_coul_plus_i_site;
      if (pure_water)
        eval_i<CTABLE,EVFLAG,EFLAG,VFLAG,1,0,1>(i,itype,qtmp,xtmp,ytmp,ztmp,iH1,iH2,x1,jlist,
                                                jnum,nlocal,cut_coulsq_i_h,
                                                cut_coulsqplus);
      else
        eval_i<CTABLE,EVFLAG,EFLAG,VFLAG,1,0,0>(i,itype,qtmp,xtmp,ytmp,ztmp,iH1,iH2,x1,jlist,
                                                jnum,nlocal,cut_coulsq_i_h,
                                                cut_coulsqplus);
    } else if (itype == typeH) {
      if (pure_water)
        eval_i<CTABLE,EVFLAG,EFLAG,VFLAG,0,1,1>(i,itype,qtmp,xtmp,ytmp,ztmp,-1,-1,x_d[i],jlist,
                                                jnum,nlocal,cut_coulsq,cut_coulsqplus);
      else
        eval_i<CTABLE,EVFLAG,EFLAG,VFLAG,0,1,0>(i,itype,qtmp,xtmp,ytmp,ztmp,-1,-1,x_d[i],jlist,
                                                jnum,nlocal,cut_coulsq,cut_coulsqplus);
    } else {
      eval_i<CTABLE,EVFLAG,EFLAG,VFLAG,0,0,0>(i,itype,qtmp,xtmp,ytmp,ztmp,-1,-1,x_d[i],jlist,
                                              jnum,nlocal,cut_coulsq,cut_coulsqplus);
    }
  }
}

/* ---------------------------------------------------------------------- */

template <int CTABLE, int EVFLAG, int EFLAG, int VFLAG, int I_WATER, int I_HYDROGEN,
          int PURE_WATER>
void PairLJCutTIP4PLong::eval_i(int i, int itype, double qtmp, double xtmp, double ytmp,
                                double ztmp, int iH1, int iH2, double *x1, int *jlist,
                                int jnum, int nlocal, double cut_coulsq_i_h,
                                double cut_coulsqplus)
{
  int j, jj, jtype, itable, key = 0, n = 0, jH1 = -1, jH2 = -1;
  int vlist[6];
  double delx, dely, delz, evdwl, ecoul, fraction, table;
  double r, rsq, r2inv, r6inv, forcecoul, forcelj, cforce;
  double factor_coul;
  double grij, expm2, prefactor, t, erfc;
  double fO[3], fH[3], fd[3], v[6];
  double *x2;
  const dbl3_t *xH1, *xH2;

  auto * _noalias const f = (dbl3_t *) atom->f[0];
  const auto * _noalias const x = (dbl3_t *) atom->x[0];
  double **x_d = atom->x;
  double *q = atom->q;
  tagint *tag = atom->tag;
  int *type = atom->type;
  double *special_coul = force->special_coul;
  double *special_lj = force->special_lj;
  const double qqrd2e = force->qqrd2e;
  const double half_alpha = 0.5 * alpha;
  const double one_minus_alpha = 1.0 - alpha;
  double *cut_ljsq_i = nullptr;
  double *lj1_i = nullptr;
  double *lj2_i = nullptr;
  double *lj3_i = nullptr;
  double *lj4_i = nullptr;
  double *offset_i = nullptr;
  double cut_ljsq_oo = 0.0;
  double lj1_oo = 0.0;
  double lj2_oo = 0.0;
  double lj3_oo = 0.0;
  double lj4_oo = 0.0;
  double offset_oo = 0.0;

  if constexpr (!I_HYDROGEN) {
    cut_ljsq_i = cut_ljsq[itype];
    lj1_i = lj1[itype];
    lj2_i = lj2[itype];
    lj3_i = lj3[itype];
    lj4_i = lj4[itype];
    offset_i = offset[itype];

    if constexpr (PURE_WATER) {
      cut_ljsq_oo = cut_ljsq_i[typeO];
      lj1_oo = lj1_i[typeO];
      lj2_oo = lj2_i[typeO];
      lj3_oo = lj3_i[typeO];
      lj4_oo = lj4_i[typeO];
      offset_oo = offset_i[typeO];
    }
  }

  for (jj = 0; jj < jnum; jj++) {
    j = jlist[jj];
    const int sb = sbmask(j);
    const bool special = (sb != 0);
    factor_coul = special ? special_coul[sb] : 1.0;
    j &= NEIGHMASK;

    delx = xtmp - x[j].x;
    dely = ytmp - x[j].y;
    delz = ztmp - x[j].z;
    rsq = delx*delx + dely*dely + delz*delz;
    jtype = type[j];
    const bool j_is_oxygen = (jtype == typeO);

    if constexpr (!I_HYDROGEN) {
      if constexpr (PURE_WATER) {
        if (j_is_oxygen && rsq < cut_ljsq_oo) {
          const double factor_lj = special ? special_lj[sb] : 1.0;
          r2inv = 1.0/rsq;
          r6inv = r2inv*r2inv*r2inv;
          forcelj = r6inv * (lj1_oo*r6inv - lj2_oo);
          forcelj *= factor_lj * r2inv;

          f[i].x += delx*forcelj;
          f[i].y += dely*forcelj;
          f[i].z += delz*forcelj;
          f[j].x -= delx*forcelj;
          f[j].y -= dely*forcelj;
          f[j].z -= delz*forcelj;

          if constexpr (EFLAG) {
            evdwl = r6inv*(lj3_oo*r6inv-lj4_oo) - offset_oo;
            evdwl *= factor_lj;
          } else evdwl = 0.0;

          if constexpr (EVFLAG)
            ev_tally(i,j,nlocal,1,evdwl,0.0,forcelj,delx,dely,delz);
        }
      } else if (jtype != typeH && rsq < cut_ljsq_i[jtype]) {
        const double factor_lj = special ? special_lj[sb] : 1.0;
        r2inv = 1.0/rsq;
        r6inv = r2inv*r2inv*r2inv;
        forcelj = r6inv * (lj1_i[jtype]*r6inv - lj2_i[jtype]);
        forcelj *= factor_lj * r2inv;

        f[i].x += delx*forcelj;
        f[i].y += dely*forcelj;
        f[i].z += delz*forcelj;
        f[j].x -= delx*forcelj;
        f[j].y -= dely*forcelj;
        f[j].z -= delz*forcelj;

        if constexpr (EFLAG) {
          evdwl = r6inv*(lj3_i[jtype]*r6inv-lj4_i[jtype]) - offset_i[jtype];
          evdwl *= factor_lj;
        } else evdwl = 0.0;

        if constexpr (EVFLAG)
          ev_tally(i,j,nlocal,1,evdwl,0.0,forcelj,delx,dely,delz);
      }
    }

    const double cut_coulsq_precheck = j_is_oxygen ? cut_coulsqplus : cut_coulsq_i_h;

    if (rsq < cut_coulsq_precheck) {
      if constexpr (I_WATER) {
        if (j_is_oxygen) x2 = tip4p_site(j,jH1,jH2,x_d,tag,type);
        else x2 = x_d[j];

        delx = x1[0] - x2[0];
        dely = x1[1] - x2[1];
        delz = x1[2] - x2[2];
        rsq = delx*delx + dely*dely + delz*delz;
      } else if (j_is_oxygen) {
        x2 = tip4p_site(j,jH1,jH2,x_d,tag,type);
        delx = x1[0] - x2[0];
        dely = x1[1] - x2[1];
        delz = x1[2] - x2[2];
        rsq = delx*delx + dely*dely + delz*delz;
      }

      if (rsq < cut_coulsq) {
        r2inv = 1.0 / rsq;
        if (CTABLE || rsq <= tabinnersq) {
          r = sqrt(rsq);
          grij = g_ewald * r;
          expm2 = exp(-grij*grij);
          t = 1.0 / (1.0 + EWALD_P*grij);
          erfc = t * (A1+t*(A2+t*(A3+t*(A4+t*A5)))) * expm2;
          prefactor = qqrd2e * qtmp*q[j]/r;
          forcecoul = prefactor * (erfc + EWALD_F*grij*expm2);
          if (factor_coul < 1.0) {
            forcecoul -= (1.0-factor_coul)*prefactor;
          }
        } else {
          union_int_float_t rsq_lookup;
          rsq_lookup.f = rsq;
          itable = rsq_lookup.i & ncoulmask;
          itable >>= ncoulshiftbits;
          fraction = ((double) rsq_lookup.f - rtable[itable]) * drtable[itable];
          table = ftable[itable] + fraction*dftable[itable];
          forcecoul = qtmp*q[j] * table;
          if (factor_coul < 1.0) {
            table = ctable[itable] + fraction*dctable[itable];
            prefactor = qtmp*q[j] * table;
            forcecoul -= (1.0-factor_coul)*prefactor;
          }
        }

        cforce = forcecoul * r2inv;

        if constexpr (EVFLAG) {
          n = 0;
          key = I_WATER;
        }

        if constexpr (!I_WATER) {
          f[i].x += delx * cforce;
          f[i].y += dely * cforce;
          f[i].z += delz * cforce;

          if constexpr (VFLAG) {
            v[0] = xtmp * delx * cforce;
            v[1] = ytmp * dely * cforce;
            v[2] = ztmp * delz * cforce;
            v[3] = xtmp * dely * cforce;
            v[4] = xtmp * delz * cforce;
            v[5] = ytmp * delz * cforce;
          }
          if constexpr (EVFLAG) vlist[n++] = i;

        } else {
          fd[0] = delx*cforce;
          fd[1] = dely*cforce;
          fd[2] = delz*cforce;

          fO[0] = fd[0] * one_minus_alpha;
          fO[1] = fd[1] * one_minus_alpha;
          fO[2] = fd[2] * one_minus_alpha;

          fH[0] = half_alpha * fd[0];
          fH[1] = half_alpha * fd[1];
          fH[2] = half_alpha * fd[2];

          f[i].x += fO[0];
          f[i].y += fO[1];
          f[i].z += fO[2];

          f[iH1].x += fH[0];
          f[iH1].y += fH[1];
          f[iH1].z += fH[2];

          f[iH2].x += fH[0];
          f[iH2].y += fH[1];
          f[iH2].z += fH[2];

          if constexpr (VFLAG) {
            xH1 = &x[iH1];
            xH2 = &x[iH2];
            v[0] = xtmp*fO[0] + xH1->x*fH[0] + xH2->x*fH[0];
            v[1] = ytmp*fO[1] + xH1->y*fH[1] + xH2->y*fH[1];
            v[2] = ztmp*fO[2] + xH1->z*fH[2] + xH2->z*fH[2];
            v[3] = xtmp*fO[1] + xH1->x*fH[1] + xH2->x*fH[1];
            v[4] = xtmp*fO[2] + xH1->x*fH[2] + xH2->x*fH[2];
            v[5] = ytmp*fO[2] + xH1->y*fH[2] + xH2->y*fH[2];
          }
          if constexpr (EVFLAG) {
            vlist[n++] = i;
            vlist[n++] = iH1;
            vlist[n++] = iH2;
          }
        }

        if (!j_is_oxygen) {
          f[j].x -= delx * cforce;
          f[j].y -= dely * cforce;
          f[j].z -= delz * cforce;

          if constexpr (VFLAG) {
            v[0] -= x[j].x * delx * cforce;
            v[1] -= x[j].y * dely * cforce;
            v[2] -= x[j].z * delz * cforce;
            v[3] -= x[j].x * dely * cforce;
            v[4] -= x[j].x * delz * cforce;
            v[5] -= x[j].y * delz * cforce;
          }
          if constexpr (EVFLAG) vlist[n++] = j;

        } else {
          if constexpr (EVFLAG) key += 2;

          fd[0] = -delx*cforce;
          fd[1] = -dely*cforce;
          fd[2] = -delz*cforce;

          fO[0] = fd[0] * one_minus_alpha;
          fO[1] = fd[1] * one_minus_alpha;
          fO[2] = fd[2] * one_minus_alpha;

          fH[0] = half_alpha * fd[0];
          fH[1] = half_alpha * fd[1];
          fH[2] = half_alpha * fd[2];

          f[j].x += fO[0];
          f[j].y += fO[1];
          f[j].z += fO[2];

          f[jH1].x += fH[0];
          f[jH1].y += fH[1];
          f[jH1].z += fH[2];

          f[jH2].x += fH[0];
          f[jH2].y += fH[1];
          f[jH2].z += fH[2];

          if constexpr (VFLAG) {
            xH1 = &x[jH1];
            xH2 = &x[jH2];
            v[0] += x[j].x*fO[0] + xH1->x*fH[0] + xH2->x*fH[0];
            v[1] += x[j].y*fO[1] + xH1->y*fH[1] + xH2->y*fH[1];
            v[2] += x[j].z*fO[2] + xH1->z*fH[2] + xH2->z*fH[2];
            v[3] += x[j].x*fO[1] + xH1->x*fH[1] + xH2->x*fH[1];
            v[4] += x[j].x*fO[2] + xH1->x*fH[2] + xH2->x*fH[2];
            v[5] += x[j].y*fO[2] + xH1->y*fH[2] + xH2->y*fH[2];
          }
          if constexpr (EVFLAG) {
            vlist[n++] = j;
            vlist[n++] = jH1;
            vlist[n++] = jH2;
          }
        }

        if constexpr (EFLAG) {
          if (CTABLE || rsq <= tabinnersq)
            ecoul = prefactor*erfc;
          else {
            table = etable[itable] + fraction*detable[itable];
            ecoul = qtmp*q[j] * table;
          }
          if (factor_coul < 1.0) ecoul -= (1.0-factor_coul)*prefactor;
        } else ecoul = 0.0;

        if constexpr (EVFLAG) ev_tally_tip4p(key,vlist,v,ecoul,alpha);
      }
    }
  }
}

/* ---------------------------------------------------------------------- */

void PairLJCutTIP4PLong::grow_tip4p_cache()
{
  if (atom->nmax <= nmax) return;

  nmax = atom->nmax;
  memory->destroy(tip4p_cache);
  memory->create(tip4p_cache,nmax,"pair:tip4p_cache");

  for (int i = 0; i < nmax; i++) {
    tip4p_cache[i].neigh_stamp = 0;
    tip4p_cache[i].site_stamp = 0;
  }
}

/* ---------------------------------------------------------------------- */

void PairLJCutTIP4PLong::reset_tip4p_cache_stamps()
{
  for (int i = 0; i < nmax; i++) {
    tip4p_cache[i].neigh_stamp = 0;
    tip4p_cache[i].site_stamp = 0;
  }

  neigh_stamp = 1;
  site_stamp = 1;
}

/* ---------------------------------------------------------------------- */

double *PairLJCutTIP4PLong::tip4p_site(int i, int &iH1, int &iH2, double **x, tagint *tag,
                                       int *type)
{
  Tip4pSiteCache &cache = tip4p_cache[i];

  if (cache.neigh_stamp != neigh_stamp) {
    iH1 = atom->map(tag[i] + 1);
    iH2 = atom->map(tag[i] + 2);
    if (iH1 == -1 || iH2 == -1)
      error->one(FLERR,"TIP4P hydrogen is missing");
    if (type[iH1] != typeH || type[iH2] != typeH)
      error->one(FLERR,"TIP4P hydrogen has incorrect atom type");

    iH1 = domain->closest_image(i,iH1);
    iH2 = domain->closest_image(i,iH2);
    cache.iH1 = iH1;
    cache.iH2 = iH2;
    cache.neigh_stamp = neigh_stamp;
    cache.site_stamp = 0;

  } else {
    iH1 = cache.iH1;
    iH2 = cache.iH2;
  }

  if (cache.site_stamp != site_stamp) {
    compute_newsite(x[i],x[iH1],x[iH2],cache.xM);
    cache.site_stamp = site_stamp;
  }

  return cache.xM;
}

/* ----------------------------------------------------------------------
   global settings
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::settings(int narg, char **arg)
{
  if (narg < 6 || narg > 7) error->all(FLERR,"Illegal pair_style command");

  typeO_str = arg[0];
  typeH_str = arg[1];
  typeB_str = arg[2];
  typeA_str = arg[3];
  qdist = utils::numeric(FLERR, arg[4], false, lmp);

  cut_lj_global = utils::numeric(FLERR, arg[5], false, lmp);
  if (narg == 6) cut_coul = cut_lj_global;
  else cut_coul = utils::numeric(FLERR, arg[6], false, lmp);

  // reset cutoffs that have been explicitly set

  if (allocated) {
    int i,j;
    for (i = 1; i <= atom->ntypes; i++)
      for (j = i; j <= atom->ntypes; j++)
        if (setflag[i][j]) cut_lj[i][j] = cut_lj_global;
  }
}

/* ----------------------------------------------------------------------
   set coeffs for one or more type pairs
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::coeff(int narg, char **arg)
{
  // set atom types from pair_style command unless we were restarted
  // and the types are already set and the strings are empty.

  if (typeO_str.size() > 0) {
    typeO = utils::expand_type_int(FLERR, typeO_str, Atom::ATOM, lmp, true);
    typeH = utils::expand_type_int(FLERR, typeH_str, Atom::ATOM, lmp, true);
    typeB = utils::expand_type_int(FLERR, typeB_str, Atom::BOND, lmp, true);
    typeA = utils::expand_type_int(FLERR, typeA_str, Atom::ANGLE, lmp, true);
  }

  PairLJCutCoulLong::coeff(narg, arg);
}

/* ----------------------------------------------------------------------
   init specific to this pair style
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::init_style()
{
  if (atom->tag_enable == 0)
    error->all(FLERR,"Pair style lj/cut/tip4p/long requires atom IDs");
  if (!force->newton_pair)
    error->all(FLERR,
               "Pair style lj/cut/tip4p/long requires newton pair on");
  if (!atom->q_flag)
    error->all(FLERR,
               "Pair style lj/cut/tip4p/long requires atom attribute q");
  if (force->bond == nullptr)
    error->all(FLERR,"Must use a bond style with TIP4P potential");
  if (force->angle == nullptr)
    error->all(FLERR,"Must use an angle style with TIP4P potential");

  PairLJCutCoulLong::init_style();

  // set alpha parameter

  const double theta = force->angle->equilibrium_angle(typeA);
  const double blen = force->bond->equilibrium_distance(typeB);
  alpha = qdist / (cos(0.5*theta) * blen);

  const double mincut = cut_coul + qdist + blen + neighbor->skin;
  if (comm->get_comm_cutoff() < mincut) {
    if (comm->me == 0)
      error->warning(FLERR, "Increasing communication cutoff to {:.8} for TIP4P pair style",
                     mincut);
    comm->cutghostuser = mincut;
  }
}

/* ----------------------------------------------------------------------
   init for one type pair i,j and corresponding j,i
------------------------------------------------------------------------- */

double PairLJCutTIP4PLong::init_one(int i, int j)
{
  double cut = PairLJCutCoulLong::init_one(i,j);

  // check that LJ epsilon = 0.0 for water H
  // set LJ cutoff to 0.0 for any interaction involving water H
  // so LJ term isn't calculated in compute()

  if ((i == typeH && epsilon[i][i] != 0.0) ||
      (j == typeH && epsilon[j][j] != 0.0))
    error->all(FLERR,"Water H epsilon must be 0.0 for "
               "pair style lj/cut/tip4p/long");

  if (i == typeH || j == typeH)
    cut_ljsq[j][i] = cut_ljsq[i][j] = 0.0;

  return cut;
}

/* ----------------------------------------------------------------------
  proc 0 writes to restart file
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::write_restart_settings(FILE *fp)
{
  fwrite(&typeO,sizeof(int),1,fp);
  fwrite(&typeH,sizeof(int),1,fp);
  fwrite(&typeB,sizeof(int),1,fp);
  fwrite(&typeA,sizeof(int),1,fp);
  fwrite(&qdist,sizeof(double),1,fp);

  fwrite(&cut_lj_global,sizeof(double),1,fp);
  fwrite(&cut_coul,sizeof(double),1,fp);
  fwrite(&offset_flag,sizeof(int),1,fp);
  fwrite(&mix_flag,sizeof(int),1,fp);
  fwrite(&tail_flag,sizeof(int),1,fp);
  fwrite(&ncoultablebits,sizeof(int),1,fp);
  fwrite(&tabinner,sizeof(double),1,fp);
}

/* ----------------------------------------------------------------------
  proc 0 reads from restart file, bcasts
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::read_restart_settings(FILE *fp)
{
  if (comm->me == 0) {
    utils::sfread(FLERR,&typeO,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&typeH,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&typeB,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&typeA,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&qdist,sizeof(double),1,fp,nullptr,error);

    utils::sfread(FLERR,&cut_lj_global,sizeof(double),1,fp,nullptr,error);
    utils::sfread(FLERR,&cut_coul,sizeof(double),1,fp,nullptr,error);
    utils::sfread(FLERR,&offset_flag,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&mix_flag,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&tail_flag,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&ncoultablebits,sizeof(int),1,fp,nullptr,error);
    utils::sfread(FLERR,&tabinner,sizeof(double),1,fp,nullptr,error);
  }

  MPI_Bcast(&typeO,1,MPI_INT,0,world);
  MPI_Bcast(&typeH,1,MPI_INT,0,world);
  MPI_Bcast(&typeB,1,MPI_INT,0,world);
  MPI_Bcast(&typeA,1,MPI_INT,0,world);
  MPI_Bcast(&qdist,1,MPI_DOUBLE,0,world);

  MPI_Bcast(&cut_lj_global,1,MPI_DOUBLE,0,world);
  MPI_Bcast(&cut_coul,1,MPI_DOUBLE,0,world);
  MPI_Bcast(&offset_flag,1,MPI_INT,0,world);
  MPI_Bcast(&mix_flag,1,MPI_INT,0,world);
  MPI_Bcast(&tail_flag,1,MPI_INT,0,world);
  MPI_Bcast(&ncoultablebits,1,MPI_INT,0,world);
  MPI_Bcast(&tabinner,1,MPI_DOUBLE,0,world);
}

/* ----------------------------------------------------------------------
  compute position xM of fictitious charge site for O atom and 2 H atoms
  return it as xM
------------------------------------------------------------------------- */

void PairLJCutTIP4PLong::compute_newsite(double *xO, double *xH1,
                                         double *xH2, double *xM)
{
  double delx1 = xH1[0] - xO[0];
  double dely1 = xH1[1] - xO[1];
  double delz1 = xH1[2] - xO[2];

  double delx2 = xH2[0] - xO[0];
  double dely2 = xH2[1] - xO[1];
  double delz2 = xH2[2] - xO[2];

  xM[0] = xO[0] + alpha * 0.5 * (delx1 + delx2);
  xM[1] = xO[1] + alpha * 0.5 * (dely1 + dely2);
  xM[2] = xO[2] + alpha * 0.5 * (delz1 + delz2);
}

/* ---------------------------------------------------------------------- */

void *PairLJCutTIP4PLong::extract(const char *str, int &dim)
{
  dim = 0;
  if (strcmp(str,"qdist") == 0) return (void *) &qdist;
  if (strcmp(str,"typeO") == 0) return (void *) &typeO;
  if (strcmp(str,"typeH") == 0) return (void *) &typeH;
  if (strcmp(str,"typeA") == 0) return (void *) &typeA;
  if (strcmp(str,"typeB") == 0) return (void *) &typeB;
  if (strcmp(str,"cut_coul") == 0) return (void *) &cut_coul;
  dim = 2;
  if (strcmp(str,"epsilon") == 0) return (void *) epsilon;
  if (strcmp(str,"sigma") == 0) return (void *) sigma;
  return nullptr;
}

/* ----------------------------------------------------------------------
   memory usage of hneigh
------------------------------------------------------------------------- */

double PairLJCutTIP4PLong::memory_usage()
{
  double bytes = (double)maxeatom * sizeof(double);
  bytes += (double)maxvatom*6 * sizeof(double);
  bytes += (double)nmax * sizeof(Tip4pSiteCache);
  return bytes;
}
