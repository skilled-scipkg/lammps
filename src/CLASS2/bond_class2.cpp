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
   Contributing author: Eric Simon (Cray)
------------------------------------------------------------------------- */

#include "bond_class2.h"

#include "atom.h"
#include "neighbor.h"
#include "update.h"
#include "comm.h"
#include "force.h"
#include "memory.h"
#include "error.h"

#include <cmath>
#include <cstring>
#include <vector>

using namespace LAMMPS_NS;

using dbl3_t = struct {
  double x, y, z;
};

using int3_t = struct {
  int a, b, t;
};

using int4_t = struct {
  int a, b, c, t;
};

static inline __attribute__((always_inline)) bool fill_hot_angle_cache_entry(
    BondClass2AngleHotEntry &cache, const int4_t &angle, const int i1_0, const int i2_0,
    const int i1_1, const int i2_1, const double delx0, const double dely0, const double delz0,
    const double rsq0, const double r0, const double delx1, const double dely1,
    const double delz1, const double rsq1, const double r1)
{
  if (i1_0 != angle.b || i1_1 != angle.b) return false;

  const double r12 = r0 * r1;
  if (i2_0 == angle.a && i2_1 == angle.c) {
    cache.delx1 = -delx0;
    cache.dely1 = -dely0;
    cache.delz1 = -delz0;
    cache.rsq1 = rsq0;
    cache.delx2 = -delx1;
    cache.dely2 = -dely1;
    cache.delz2 = -delz1;
    cache.rsq2 = rsq1;
    cache.r12 = r12;
    return true;
  }

  if (i2_0 == angle.c && i2_1 == angle.a) {
    cache.delx1 = -delx1;
    cache.dely1 = -dely1;
    cache.delz1 = -delz1;
    cache.rsq1 = rsq1;
    cache.delx2 = -delx0;
    cache.dely2 = -dely0;
    cache.delz2 = -delz0;
    cache.rsq2 = rsq0;
    cache.r12 = r12;
    return true;
  }

  return false;
}

namespace LAMMPS_NS {
std::vector<BondClass2AngleHotEntry> bond_class2_hot_angle_cache;
bigint bond_class2_hot_angle_timestep = -1;
int bond_class2_hot_angle_nanglelist = 0;
bool bond_class2_hot_angle_valid = false;
}    // namespace LAMMPS_NS

/* ---------------------------------------------------------------------- */

BondClass2::BondClass2(LAMMPS *lmp) : Bond(lmp)
{
  born_matrix_enable = 1;
}

/* ---------------------------------------------------------------------- */

BondClass2::~BondClass2()
{
  if (copymode) return;

  if (allocated) {
    memory->destroy(setflag);
    memory->destroy(r0);
    memory->destroy(k2);
    memory->destroy(k3);
    memory->destroy(k4);
  }
}

/* ---------------------------------------------------------------------- */

void BondClass2::compute(int eflag, int vflag)
{
  int nbondlist = neighbor->nbondlist;
  int newton_bond = force->newton_bond;
  const int one_type = atom->nbondtypes == 1;

  bond_class2_hot_angle_valid = false;

  ev_init(eflag,vflag);

  if (nbondlist <= 0) return;

  if (one_type && !evflag && newton_bond) {
    eval_one_type_hot(nbondlist);
    return;
  }

  if (one_type) {
    if (evflag) {
      if (eflag) {
        if (newton_bond) eval_one_type<1,1,1>(nbondlist);
        else eval_one_type<1,1,0>(nbondlist);
      } else {
        if (newton_bond) eval_one_type<1,0,1>(nbondlist);
        else eval_one_type<1,0,0>(nbondlist);
      }
    } else {
      if (newton_bond) eval_one_type<0,0,1>(nbondlist);
      else eval_one_type<0,0,0>(nbondlist);
    }
  } else {
    if (evflag) {
      if (eflag) {
        if (newton_bond) eval<1,1,1>(nbondlist);
        else eval<1,1,0>(nbondlist);
      } else {
        if (newton_bond) eval<1,0,1>(nbondlist);
        else eval<1,0,0>(nbondlist);
      }
    } else {
      if (newton_bond) eval<0,0,1>(nbondlist);
      else eval<0,0,0>(nbondlist);
    }
  }
}

void BondClass2::eval_one_type_hot(int nbondlist)
{
  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int3_t *_noalias const bondlist = (int3_t *) neighbor->bondlist[0];
  const int nanglelist = neighbor->nanglelist;
  const bool maybe_angle_cache = nbondlist == 2 * nanglelist;
  const int4_t *_noalias const anglelist = maybe_angle_cache ? (int4_t *) neighbor->anglelist[0] : nullptr;
  const double coeff_r0 = r0[1];
  const double coeff_2k2 = 2.0 * k2[1];
  const double coeff_3k3 = 3.0 * k3[1];
  const double coeff_4k4 = 4.0 * k4[1];

  bool angle_cache_valid = maybe_angle_cache;
  if (maybe_angle_cache) {
    bond_class2_hot_angle_cache.resize(nanglelist);
    bond_class2_hot_angle_nanglelist = nanglelist;
    bond_class2_hot_angle_timestep = update->ntimestep;
  } else {
    bond_class2_hot_angle_nanglelist = 0;
  }

  int n = 0;

  // Four-way unrolling exposes more independent exact work around the sqrt/div pair.
  for (; n + 3 < nbondlist; n += 4) {
    const int i1_0 = bondlist[n].a;
    const int i2_0 = bondlist[n].b;
    const int i1_1 = bondlist[n + 1].a;
    const int i2_1 = bondlist[n + 1].b;
    const int i1_2 = bondlist[n + 2].a;
    const int i2_2 = bondlist[n + 2].b;
    const int i1_3 = bondlist[n + 3].a;
    const int i2_3 = bondlist[n + 3].b;

    const double delx0 = x[i1_0].x - x[i2_0].x;
    const double dely0 = x[i1_0].y - x[i2_0].y;
    const double delz0 = x[i1_0].z - x[i2_0].z;
    const double delx1 = x[i1_1].x - x[i2_1].x;
    const double dely1 = x[i1_1].y - x[i2_1].y;
    const double delz1 = x[i1_1].z - x[i2_1].z;
    const double delx2 = x[i1_2].x - x[i2_2].x;
    const double dely2 = x[i1_2].y - x[i2_2].y;
    const double delz2 = x[i1_2].z - x[i2_2].z;
    const double delx3 = x[i1_3].x - x[i2_3].x;
    const double dely3 = x[i1_3].y - x[i2_3].y;
    const double delz3 = x[i1_3].z - x[i2_3].z;

    const double rsq0 = delx0 * delx0 + dely0 * dely0 + delz0 * delz0;
    const double rsq1 = delx1 * delx1 + dely1 * dely1 + delz1 * delz1;
    const double rsq2 = delx2 * delx2 + dely2 * dely2 + delz2 * delz2;
    const double rsq3 = delx3 * delx3 + dely3 * dely3 + delz3 * delz3;
    const double r0 = sqrt(rsq0);
    const double r1 = sqrt(rsq1);
    const double r2 = sqrt(rsq2);
    const double r3 = sqrt(rsq3);

    if (angle_cache_valid) {
      const int angle_index0 = n >> 1;
      const int angle_index1 = angle_index0 + 1;
      angle_cache_valid =
          fill_hot_angle_cache_entry(bond_class2_hot_angle_cache[angle_index0], anglelist[angle_index0],
                                     i1_0, i2_0, i1_1, i2_1, delx0, dely0, delz0, rsq0, r0, delx1,
                                     dely1, delz1, rsq1, r1) &&
          fill_hot_angle_cache_entry(bond_class2_hot_angle_cache[angle_index1], anglelist[angle_index1],
                                     i1_2, i2_2, i1_3, i2_3, delx2, dely2, delz2, rsq2, r2, delx3,
                                     dely3, delz3, rsq3, r3);
    }

    const double dr0 = r0 - coeff_r0;
    const double dr1 = r1 - coeff_r0;
    const double dr2 = r2 - coeff_r0;
    const double dr3 = r3 - coeff_r0;
    const double dr20 = dr0 * dr0;
    const double dr21 = dr1 * dr1;
    const double dr22 = dr2 * dr2;
    const double dr23 = dr3 * dr3;
    const double dr30 = dr20 * dr0;
    const double dr31 = dr21 * dr1;
    const double dr32 = dr22 * dr2;
    const double dr33 = dr23 * dr3;

    const double de_bond0 = coeff_2k2 * dr0 + coeff_3k3 * dr20 + coeff_4k4 * dr30;
    const double de_bond1 = coeff_2k2 * dr1 + coeff_3k3 * dr21 + coeff_4k4 * dr31;
    const double de_bond2 = coeff_2k2 * dr2 + coeff_3k3 * dr22 + coeff_4k4 * dr32;
    const double de_bond3 = coeff_2k2 * dr3 + coeff_3k3 * dr23 + coeff_4k4 * dr33;
    double fbond0, fbond1, fbond2, fbond3;
    if (r0 > 0.0) fbond0 = -de_bond0 / r0;
    else fbond0 = 0.0;
    if (r1 > 0.0) fbond1 = -de_bond1 / r1;
    else fbond1 = 0.0;
    if (r2 > 0.0) fbond2 = -de_bond2 / r2;
    else fbond2 = 0.0;
    if (r3 > 0.0) fbond3 = -de_bond3 / r3;
    else fbond3 = 0.0;

    const double fx0 = delx0 * fbond0;
    const double fy0 = dely0 * fbond0;
    const double fz0 = delz0 * fbond0;
    f[i1_0].x += fx0;
    f[i1_0].y += fy0;
    f[i1_0].z += fz0;
    f[i2_0].x -= fx0;
    f[i2_0].y -= fy0;
    f[i2_0].z -= fz0;

    const double fx1 = delx1 * fbond1;
    const double fy1 = dely1 * fbond1;
    const double fz1 = delz1 * fbond1;
    f[i1_1].x += fx1;
    f[i1_1].y += fy1;
    f[i1_1].z += fz1;
    f[i2_1].x -= fx1;
    f[i2_1].y -= fy1;
    f[i2_1].z -= fz1;

    const double fx2 = delx2 * fbond2;
    const double fy2 = dely2 * fbond2;
    const double fz2 = delz2 * fbond2;
    f[i1_2].x += fx2;
    f[i1_2].y += fy2;
    f[i1_2].z += fz2;
    f[i2_2].x -= fx2;
    f[i2_2].y -= fy2;
    f[i2_2].z -= fz2;

    const double fx3 = delx3 * fbond3;
    const double fy3 = dely3 * fbond3;
    const double fz3 = delz3 * fbond3;
    f[i1_3].x += fx3;
    f[i1_3].y += fy3;
    f[i1_3].z += fz3;
    f[i2_3].x -= fx3;
    f[i2_3].y -= fy3;
    f[i2_3].z -= fz3;
  }

  // Two-way unrolling still handles the final aligned bond pair exactly.
  for (; n + 1 < nbondlist; n += 2) {
    const int i1_0 = bondlist[n].a;
    const int i2_0 = bondlist[n].b;
    const int i1_1 = bondlist[n + 1].a;
    const int i2_1 = bondlist[n + 1].b;

    const double delx0 = x[i1_0].x - x[i2_0].x;
    const double dely0 = x[i1_0].y - x[i2_0].y;
    const double delz0 = x[i1_0].z - x[i2_0].z;
    const double delx1 = x[i1_1].x - x[i2_1].x;
    const double dely1 = x[i1_1].y - x[i2_1].y;
    const double delz1 = x[i1_1].z - x[i2_1].z;

    const double rsq0 = delx0 * delx0 + dely0 * dely0 + delz0 * delz0;
    const double rsq1 = delx1 * delx1 + dely1 * dely1 + delz1 * delz1;
    const double r0 = sqrt(rsq0);
    const double r1 = sqrt(rsq1);

    if (angle_cache_valid) {
      const int angle_index = n >> 1;
      angle_cache_valid =
          fill_hot_angle_cache_entry(bond_class2_hot_angle_cache[angle_index], anglelist[angle_index],
                                     i1_0, i2_0, i1_1, i2_1, delx0, dely0, delz0, rsq0, r0, delx1,
                                     dely1, delz1, rsq1, r1);
    }

    const double dr0 = r0 - coeff_r0;
    const double dr1 = r1 - coeff_r0;
    const double dr20 = dr0 * dr0;
    const double dr21 = dr1 * dr1;
    const double dr30 = dr20 * dr0;
    const double dr31 = dr21 * dr1;

    const double de_bond0 = coeff_2k2 * dr0 + coeff_3k3 * dr20 + coeff_4k4 * dr30;
    const double de_bond1 = coeff_2k2 * dr1 + coeff_3k3 * dr21 + coeff_4k4 * dr31;
    double fbond0, fbond1;
    if (r0 > 0.0) fbond0 = -de_bond0 / r0;
    else fbond0 = 0.0;
    if (r1 > 0.0) fbond1 = -de_bond1 / r1;
    else fbond1 = 0.0;

    const double fx0 = delx0 * fbond0;
    const double fy0 = dely0 * fbond0;
    const double fz0 = delz0 * fbond0;
    f[i1_0].x += fx0;
    f[i1_0].y += fy0;
    f[i1_0].z += fz0;
    f[i2_0].x -= fx0;
    f[i2_0].y -= fy0;
    f[i2_0].z -= fz0;

    const double fx1 = delx1 * fbond1;
    const double fy1 = dely1 * fbond1;
    const double fz1 = delz1 * fbond1;
    f[i1_1].x += fx1;
    f[i1_1].y += fy1;
    f[i1_1].z += fz1;
    f[i2_1].x -= fx1;
    f[i2_1].y -= fy1;
    f[i2_1].z -= fz1;
  }

  for (; n < nbondlist; n++) {
    const int i1 = bondlist[n].a;
    const int i2 = bondlist[n].b;

    const double delx = x[i1].x - x[i2].x;
    const double dely = x[i1].y - x[i2].y;
    const double delz = x[i1].z - x[i2].z;

    const double rsq = delx * delx + dely * dely + delz * delz;
    const double r = sqrt(rsq);

    const double dr = r - coeff_r0;
    const double dr2 = dr * dr;
    const double dr3 = dr2 * dr;

    const double de_bond = coeff_2k2 * dr + coeff_3k3 * dr2 + coeff_4k4 * dr3;
    double fbond;
    if (r > 0.0) fbond = -de_bond / r;
    else fbond = 0.0;

    const double fx = delx * fbond;
    const double fy = dely * fbond;
    const double fz = delz * fbond;
    f[i1].x += fx;
    f[i1].y += fy;
    f[i1].z += fz;
    f[i2].x -= fx;
    f[i2].y -= fy;
    f[i2].z -= fz;
  }

  bond_class2_hot_angle_valid = angle_cache_valid;
}

template <int EVFLAG, int EFLAG, int NEWTON_BOND>
void BondClass2::eval(int nbondlist)
{
  int i1, i2, type;
  double delx, dely, delz, ebond, fbond;
  double rsq, r, dr, dr2, dr3, dr4, de_bond;

  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int3_t *_noalias const bondlist = (int3_t *) neighbor->bondlist[0];
  const int nlocal = atom->nlocal;
  const double *_noalias const coeff_r0 = r0;
  const double *_noalias const coeff_k2 = k2;
  const double *_noalias const coeff_k3 = k3;
  const double *_noalias const coeff_k4 = k4;

  ebond = 0.0;

  for (int n = 0; n < nbondlist; n++) {
    i1 = bondlist[n].a;
    i2 = bondlist[n].b;
    type = bondlist[n].t;

    delx = x[i1].x - x[i2].x;
    dely = x[i1].y - x[i2].y;
    delz = x[i1].z - x[i2].z;

    rsq = delx*delx + dely*dely + delz*delz;
    r = sqrt(rsq);
    dr = r - coeff_r0[type];
    dr2 = dr*dr;
    dr3 = dr2*dr;
    dr4 = dr3*dr;

    // force & energy

    de_bond = 2.0*coeff_k2[type]*dr + 3.0*coeff_k3[type]*dr2 + 4.0*coeff_k4[type]*dr3;
    if (r > 0.0) fbond = -de_bond/r;
    else fbond = 0.0;

    if (EFLAG) ebond = coeff_k2[type]*dr2 + coeff_k3[type]*dr3 + coeff_k4[type]*dr4;

    // apply force to each of 2 atoms

    if (NEWTON_BOND || i1 < nlocal) {
      f[i1].x += delx*fbond;
      f[i1].y += dely*fbond;
      f[i1].z += delz*fbond;
    }

    if (NEWTON_BOND || i2 < nlocal) {
      f[i2].x -= delx*fbond;
      f[i2].y -= dely*fbond;
      f[i2].z -= delz*fbond;
    }

    if (EVFLAG) ev_tally(i1,i2,nlocal,NEWTON_BOND,ebond,fbond,delx,dely,delz);
  }
}

template <int EVFLAG, int EFLAG, int NEWTON_BOND>
void BondClass2::eval_one_type(int nbondlist)
{
  int i1, i2;
  double delx, dely, delz, ebond, fbond;
  double rsq, r, dr, dr2, dr3, dr4, de_bond;

  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int3_t *_noalias const bondlist = (int3_t *) neighbor->bondlist[0];
  const int nlocal = atom->nlocal;
  const double coeff_r0 = r0[1];
  const double coeff_k2 = k2[1];
  const double coeff_k3 = k3[1];
  const double coeff_k4 = k4[1];
  const double coeff_2k2 = 2.0 * coeff_k2;
  const double coeff_3k3 = 3.0 * coeff_k3;
  const double coeff_4k4 = 4.0 * coeff_k4;

  ebond = 0.0;

  for (int n = 0; n < nbondlist; n++) {
    i1 = bondlist[n].a;
    i2 = bondlist[n].b;

    delx = x[i1].x - x[i2].x;
    dely = x[i1].y - x[i2].y;
    delz = x[i1].z - x[i2].z;

    rsq = delx*delx + dely*dely + delz*delz;
    r = sqrt(rsq);
    dr = r - coeff_r0;
    dr2 = dr*dr;
    dr3 = dr2*dr;
    dr4 = dr3*dr;

    // force & energy

    de_bond = coeff_2k2*dr + coeff_3k3*dr2 + coeff_4k4*dr3;
    if (r > 0.0) fbond = -de_bond/r;
    else fbond = 0.0;

    if (EFLAG) ebond = coeff_k2*dr2 + coeff_k3*dr3 + coeff_k4*dr4;

    // apply force to each of 2 atoms

    if (NEWTON_BOND || i1 < nlocal) {
      f[i1].x += delx*fbond;
      f[i1].y += dely*fbond;
      f[i1].z += delz*fbond;
    }

    if (NEWTON_BOND || i2 < nlocal) {
      f[i2].x -= delx*fbond;
      f[i2].y -= dely*fbond;
      f[i2].z -= delz*fbond;
    }

    if (EVFLAG) ev_tally(i1,i2,nlocal,NEWTON_BOND,ebond,fbond,delx,dely,delz);
  }
}

/* ---------------------------------------------------------------------- */

void BondClass2::allocate()
{
  allocated = 1;
  int n = atom->nbondtypes;

  memory->create(r0,n+1,"bond:r0");
  memory->create(k2,n+1,"bond:k2");
  memory->create(k3,n+1,"bond:k3");
  memory->create(k4,n+1,"bond:k4");

  memory->create(setflag,n+1,"bond:setflag");
  for (int i = 1; i <= n; i++) setflag[i] = 0;
}

/* ----------------------------------------------------------------------
   set coeffs from one line in input script or data file
------------------------------------------------------------------------- */

void BondClass2::coeff(int narg, char **arg)
{
  if (narg != 5) error->all(FLERR,"Incorrect args for bond coefficients" + utils::errorurl(21));
  if (!allocated) allocate();

  int ilo,ihi;
  utils::bounds(FLERR,arg[0],1,atom->nbondtypes,ilo,ihi,error);

  double r0_one = utils::numeric(FLERR,arg[1],false,lmp);
  double k2_one = utils::numeric(FLERR,arg[2],false,lmp);
  double k3_one = utils::numeric(FLERR,arg[3],false,lmp);
  double k4_one = utils::numeric(FLERR,arg[4],false,lmp);

  int count = 0;
  for (int i = ilo; i <= ihi; i++) {
    r0[i] = r0_one;
    k2[i] = k2_one;
    k3[i] = k3_one;
    k4[i] = k4_one;
    setflag[i] = 1;
    count++;
  }

  if (count == 0) error->all(FLERR,"Incorrect args for bond coefficients" + utils::errorurl(21));
}

/* ----------------------------------------------------------------------
   return an equilbrium bond length
------------------------------------------------------------------------- */

double BondClass2::equilibrium_distance(int i)
{
  return r0[i];
}

/* ----------------------------------------------------------------------
   proc 0 writes out coeffs to restart file
------------------------------------------------------------------------- */

void BondClass2::write_restart(FILE *fp)
{
  fwrite(&r0[1],sizeof(double),atom->nbondtypes,fp);
  fwrite(&k2[1],sizeof(double),atom->nbondtypes,fp);
  fwrite(&k3[1],sizeof(double),atom->nbondtypes,fp);
  fwrite(&k4[1],sizeof(double),atom->nbondtypes,fp);
}

/* ----------------------------------------------------------------------
   proc 0 reads coeffs from restart file, bcasts them
------------------------------------------------------------------------- */

void BondClass2::read_restart(FILE *fp)
{
  allocate();

  if (comm->me == 0) {
    utils::sfread(FLERR,&r0[1],sizeof(double),atom->nbondtypes,fp,nullptr,error);
    utils::sfread(FLERR,&k2[1],sizeof(double),atom->nbondtypes,fp,nullptr,error);
    utils::sfread(FLERR,&k3[1],sizeof(double),atom->nbondtypes,fp,nullptr,error);
    utils::sfread(FLERR,&k4[1],sizeof(double),atom->nbondtypes,fp,nullptr,error);
  }
  MPI_Bcast(&r0[1],atom->nbondtypes,MPI_DOUBLE,0,world);
  MPI_Bcast(&k2[1],atom->nbondtypes,MPI_DOUBLE,0,world);
  MPI_Bcast(&k3[1],atom->nbondtypes,MPI_DOUBLE,0,world);
  MPI_Bcast(&k4[1],atom->nbondtypes,MPI_DOUBLE,0,world);

  for (int i = 1; i <= atom->nbondtypes; i++) setflag[i] = 1;
}

/* ----------------------------------------------------------------------
   proc 0 writes to data file
------------------------------------------------------------------------- */

void BondClass2::write_data(FILE *fp)
{
  for (int i = 1; i <= atom->nbondtypes; i++)
    fprintf(fp,"%d %g %g %g %g\n",i,r0[i],k2[i],k3[i],k4[i]);
}

/* ---------------------------------------------------------------------- */

double BondClass2::single(int type, double rsq, int /*i*/, int /*j*/, double &fforce)
{
  double r = sqrt(rsq);
  double dr = r - r0[type];
  double dr2 = dr*dr;
  double dr3 = dr2*dr;
  double dr4 = dr3*dr;
  double de_bond = 2.0*k2[type]*dr + 3.0*k3[type]*dr2 + 4.0*k4[type]*dr3;
  if (r > 0.0) fforce = -de_bond/r;
  else fforce = 0.0;
  return (k2[type]*dr2 + k3[type]*dr3 + k4[type]*dr4);
}

/* ---------------------------------------------------------------------- */

void BondClass2::born_matrix(int type, double rsq, int /*i*/, int /*j*/, double &du, double &du2)
{
  double r = sqrt(rsq);
  double dr = r - r0[type];
  du = 0.0;
  du2 = 2*k2[type] + 6*k3[type]*dr + 12*k4[type]*dr*dr;
  if (r > 0.0) du = 2*k2[type]*dr + 3*k3[type]*dr*dr + 4*k4[type]*dr*dr*dr;
}

/* ---------------------------------------------------------------------- */

void *BondClass2::extract(const char *str, int &dim)
{
  dim = 1;
  if (strcmp(str, "k2") == 0) return (void *) k2;
  if (strcmp(str, "k3") == 0) return (void *) k3;
  if (strcmp(str, "k4") == 0) return (void *) k4;
  if (strcmp(str,"r0")==0) return (void*) r0;
  return nullptr;
}
