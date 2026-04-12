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

#include "angle_harmonic.h"

#include "../CLASS2/bond_class2.h"
#include "atom.h"
#include "comm.h"
#include "domain.h"
#include "error.h"
#include "force.h"
#include "math_const.h"
#include "memory.h"
#include "neighbor.h"
#include "update.h"

#include <cmath>
#include <cstring>
#include <vector>

using namespace LAMMPS_NS;
using MathConst::DEG2RAD;
using MathConst::RAD2DEG;

static constexpr double SMALL = 0.001;

using dbl3_t = struct {
  double x, y, z;
};

using int4_t = struct {
  int a, b, c, t;
};

/* ---------------------------------------------------------------------- */

AngleHarmonic::AngleHarmonic(LAMMPS *_lmp) : Angle(_lmp)
{
  born_matrix_enable = 1;
  k = nullptr;
  theta0 = nullptr;
}

/* ---------------------------------------------------------------------- */

AngleHarmonic::~AngleHarmonic()
{
  if (allocated && !copymode) {
    memory->destroy(setflag);
    memory->destroy(k);
    memory->destroy(theta0);
  }
}

/* ---------------------------------------------------------------------- */

void AngleHarmonic::compute(int eflag, int vflag)
{
  ev_init(eflag, vflag);

  int nanglelist = neighbor->nanglelist;
  int newton_bond = force->newton_bond;
  const int one_type = atom->nangletypes == 1;

  if (nanglelist <= 0) return;

  if (one_type && !evflag && newton_bond) {
    eval_one_type_hot(nanglelist);
    return;
  }

  if (one_type) {
    if (evflag) {
      if (eflag) {
        if (newton_bond) eval_one_type<1,1,1>(nanglelist);
        else eval_one_type<1,1,0>(nanglelist);
      } else {
        if (newton_bond) eval_one_type<1,0,1>(nanglelist);
        else eval_one_type<1,0,0>(nanglelist);
      }
    } else {
      if (newton_bond) eval_one_type<0,0,1>(nanglelist);
      else eval_one_type<0,0,0>(nanglelist);
    }
  } else {
    if (evflag) {
      if (eflag) {
        if (newton_bond) eval<1,1,1>(nanglelist);
        else eval<1,1,0>(nanglelist);
      } else {
        if (newton_bond) eval<1,0,1>(nanglelist);
        else eval<1,0,0>(nanglelist);
      }
    } else {
      if (newton_bond) eval<0,0,1>(nanglelist);
      else eval<0,0,0>(nanglelist);
    }
  }
}

void AngleHarmonic::eval_one_type_hot(int nanglelist)
{
  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int4_t *_noalias const anglelist = (int4_t *) neighbor->anglelist[0];
  const double coeff_k = k[1];
  const double coeff_theta0 = theta0[1];

  if (bond_class2_hot_angle_valid && bond_class2_hot_angle_timestep == update->ntimestep &&
      bond_class2_hot_angle_nanglelist == nanglelist) {
    int n = 0;
    for (; n + 1 < nanglelist; n += 2) {
      const int i1_0 = anglelist[n].a;
      const int i2_0 = anglelist[n].b;
      const int i3_0 = anglelist[n].c;
      const int i1_1 = anglelist[n + 1].a;
      const int i2_1 = anglelist[n + 1].b;
      const int i3_1 = anglelist[n + 1].c;
      const auto &_noalias cache0 = bond_class2_hot_angle_cache[n];
      const auto &_noalias cache1 = bond_class2_hot_angle_cache[n + 1];

      const double delx1_0 = cache0.delx1;
      const double dely1_0 = cache0.dely1;
      const double delz1_0 = cache0.delz1;
      const double delx2_0 = cache0.delx2;
      const double dely2_0 = cache0.dely2;
      const double delz2_0 = cache0.delz2;
      const double rsq1_0 = cache0.rsq1;
      const double rsq2_0 = cache0.rsq2;
      const double r1_0 = cache0.r1;
      const double r2_0 = cache0.r2;

      double c0 = delx1_0 * delx2_0 + dely1_0 * dely2_0 + delz1_0 * delz2_0;
      c0 /= r1_0 * r2_0;
      if (c0 > 1.0) c0 = 1.0;
      if (c0 < -1.0) c0 = -1.0;
      double s0 = sqrt(1.0 - c0 * c0);
      if (s0 < SMALL) s0 = SMALL;
      s0 = 1.0 / s0;
      const double dtheta0 = acos(c0) - coeff_theta0;
      const double tk0 = coeff_k * dtheta0;
      const double a0 = -2.0 * tk0 * s0;
      const double a11_0 = a0 * c0 / rsq1_0;
      const double a12_0 = -a0 / (r1_0 * r2_0);
      const double a22_0 = a0 * c0 / rsq2_0;
      const double f1x0 = a11_0 * delx1_0 + a12_0 * delx2_0;
      const double f1y0 = a11_0 * dely1_0 + a12_0 * dely2_0;
      const double f1z0 = a11_0 * delz1_0 + a12_0 * delz2_0;
      const double f3x0 = a22_0 * delx2_0 + a12_0 * delx1_0;
      const double f3y0 = a22_0 * dely2_0 + a12_0 * dely1_0;
      const double f3z0 = a22_0 * delz2_0 + a12_0 * delz1_0;
      f[i1_0].x += f1x0;
      f[i1_0].y += f1y0;
      f[i1_0].z += f1z0;
      f[i2_0].x -= f1x0 + f3x0;
      f[i2_0].y -= f1y0 + f3y0;
      f[i2_0].z -= f1z0 + f3z0;
      f[i3_0].x += f3x0;
      f[i3_0].y += f3y0;
      f[i3_0].z += f3z0;

      const double delx1_1 = cache1.delx1;
      const double dely1_1 = cache1.dely1;
      const double delz1_1 = cache1.delz1;
      const double delx2_1 = cache1.delx2;
      const double dely2_1 = cache1.dely2;
      const double delz2_1 = cache1.delz2;
      const double rsq1_1 = cache1.rsq1;
      const double rsq2_1 = cache1.rsq2;
      const double r1_1 = cache1.r1;
      const double r2_1 = cache1.r2;

      double c1 = delx1_1 * delx2_1 + dely1_1 * dely2_1 + delz1_1 * delz2_1;
      c1 /= r1_1 * r2_1;
      if (c1 > 1.0) c1 = 1.0;
      if (c1 < -1.0) c1 = -1.0;
      double s1 = sqrt(1.0 - c1 * c1);
      if (s1 < SMALL) s1 = SMALL;
      s1 = 1.0 / s1;
      const double dtheta1 = acos(c1) - coeff_theta0;
      const double tk1 = coeff_k * dtheta1;
      const double a1 = -2.0 * tk1 * s1;
      const double a11_1 = a1 * c1 / rsq1_1;
      const double a12_1 = -a1 / (r1_1 * r2_1);
      const double a22_1 = a1 * c1 / rsq2_1;
      const double f1x1 = a11_1 * delx1_1 + a12_1 * delx2_1;
      const double f1y1 = a11_1 * dely1_1 + a12_1 * dely2_1;
      const double f1z1 = a11_1 * delz1_1 + a12_1 * delz2_1;
      const double f3x1 = a22_1 * delx2_1 + a12_1 * delx1_1;
      const double f3y1 = a22_1 * dely2_1 + a12_1 * dely1_1;
      const double f3z1 = a22_1 * delz2_1 + a12_1 * delz1_1;
      f[i1_1].x += f1x1;
      f[i1_1].y += f1y1;
      f[i1_1].z += f1z1;
      f[i2_1].x -= f1x1 + f3x1;
      f[i2_1].y -= f1y1 + f3y1;
      f[i2_1].z -= f1z1 + f3z1;
      f[i3_1].x += f3x1;
      f[i3_1].y += f3y1;
      f[i3_1].z += f3z1;
    }

    for (; n < nanglelist; n++) {
      const int i1 = anglelist[n].a;
      const int i2 = anglelist[n].b;
      const int i3 = anglelist[n].c;
      const auto &_noalias cache = bond_class2_hot_angle_cache[n];

      const double delx1 = cache.delx1;
      const double dely1 = cache.dely1;
      const double delz1 = cache.delz1;
      const double delx2 = cache.delx2;
      const double dely2 = cache.dely2;
      const double delz2 = cache.delz2;
      const double rsq1 = cache.rsq1;
      const double rsq2 = cache.rsq2;
      const double r1 = cache.r1;
      const double r2 = cache.r2;

      double c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
      c /= r1 * r2;
      if (c > 1.0) c = 1.0;
      if (c < -1.0) c = -1.0;

      double s = sqrt(1.0 - c * c);
      if (s < SMALL) s = SMALL;
      s = 1.0 / s;

      const double dtheta = acos(c) - coeff_theta0;
      const double tk = coeff_k * dtheta;
      const double a = -2.0 * tk * s;
      const double a11 = a * c / rsq1;
      const double a12 = -a / (r1 * r2);
      const double a22 = a * c / rsq2;

      const double f1x = a11 * delx1 + a12 * delx2;
      const double f1y = a11 * dely1 + a12 * dely2;
      const double f1z = a11 * delz1 + a12 * delz2;
      const double f3x = a22 * delx2 + a12 * delx1;
      const double f3y = a22 * dely2 + a12 * dely1;
      const double f3z = a22 * delz2 + a12 * delz1;

      f[i1].x += f1x;
      f[i1].y += f1y;
      f[i1].z += f1z;
      f[i2].x -= f1x + f3x;
      f[i2].y -= f1y + f3y;
      f[i2].z -= f1z + f3z;
      f[i3].x += f3x;
      f[i3].y += f3y;
      f[i3].z += f3z;
    }
    return;
  }

  int n = 0;
  // Two-way unrolling exposes more independent exact work around the sqrt/acos latency.
  for (; n + 1 < nanglelist; n += 2) {
    const int i1_0 = anglelist[n].a;
    const int i2_0 = anglelist[n].b;
    const int i3_0 = anglelist[n].c;
    const int i1_1 = anglelist[n + 1].a;
    const int i2_1 = anglelist[n + 1].b;
    const int i3_1 = anglelist[n + 1].c;

    const double delx1_0 = x[i1_0].x - x[i2_0].x;
    const double dely1_0 = x[i1_0].y - x[i2_0].y;
    const double delz1_0 = x[i1_0].z - x[i2_0].z;
    const double delx2_0 = x[i3_0].x - x[i2_0].x;
    const double dely2_0 = x[i3_0].y - x[i2_0].y;
    const double delz2_0 = x[i3_0].z - x[i2_0].z;
    const double delx1_1 = x[i1_1].x - x[i2_1].x;
    const double dely1_1 = x[i1_1].y - x[i2_1].y;
    const double delz1_1 = x[i1_1].z - x[i2_1].z;
    const double delx2_1 = x[i3_1].x - x[i2_1].x;
    const double dely2_1 = x[i3_1].y - x[i2_1].y;
    const double delz2_1 = x[i3_1].z - x[i2_1].z;

    const double rsq1_0 = delx1_0 * delx1_0 + dely1_0 * dely1_0 + delz1_0 * delz1_0;
    const double rsq2_0 = delx2_0 * delx2_0 + dely2_0 * dely2_0 + delz2_0 * delz2_0;
    const double rsq1_1 = delx1_1 * delx1_1 + dely1_1 * dely1_1 + delz1_1 * delz1_1;
    const double rsq2_1 = delx2_1 * delx2_1 + dely2_1 * dely2_1 + delz2_1 * delz2_1;
    const double r1_0 = sqrt(rsq1_0);
    const double r2_0 = sqrt(rsq2_0);
    const double r1_1 = sqrt(rsq1_1);
    const double r2_1 = sqrt(rsq2_1);

    double c0 = delx1_0 * delx2_0 + dely1_0 * dely2_0 + delz1_0 * delz2_0;
    c0 /= r1_0 * r2_0;
    if (c0 > 1.0) c0 = 1.0;
    if (c0 < -1.0) c0 = -1.0;
    double s0 = sqrt(1.0 - c0 * c0);
    if (s0 < SMALL) s0 = SMALL;
    s0 = 1.0 / s0;
    const double dtheta0 = acos(c0) - coeff_theta0;
    const double tk0 = coeff_k * dtheta0;
    const double a0 = -2.0 * tk0 * s0;
    const double a11_0 = a0 * c0 / rsq1_0;
    const double a12_0 = -a0 / (r1_0 * r2_0);
    const double a22_0 = a0 * c0 / rsq2_0;
    const double f1x0 = a11_0 * delx1_0 + a12_0 * delx2_0;
    const double f1y0 = a11_0 * dely1_0 + a12_0 * dely2_0;
    const double f1z0 = a11_0 * delz1_0 + a12_0 * delz2_0;
    const double f3x0 = a22_0 * delx2_0 + a12_0 * delx1_0;
    const double f3y0 = a22_0 * dely2_0 + a12_0 * dely1_0;
    const double f3z0 = a22_0 * delz2_0 + a12_0 * delz1_0;
    f[i1_0].x += f1x0;
    f[i1_0].y += f1y0;
    f[i1_0].z += f1z0;
    f[i2_0].x -= f1x0 + f3x0;
    f[i2_0].y -= f1y0 + f3y0;
    f[i2_0].z -= f1z0 + f3z0;
    f[i3_0].x += f3x0;
    f[i3_0].y += f3y0;
    f[i3_0].z += f3z0;

    double c1 = delx1_1 * delx2_1 + dely1_1 * dely2_1 + delz1_1 * delz2_1;
    c1 /= r1_1 * r2_1;
    if (c1 > 1.0) c1 = 1.0;
    if (c1 < -1.0) c1 = -1.0;
    double s1 = sqrt(1.0 - c1 * c1);
    if (s1 < SMALL) s1 = SMALL;
    s1 = 1.0 / s1;
    const double dtheta1 = acos(c1) - coeff_theta0;
    const double tk1 = coeff_k * dtheta1;
    const double a1 = -2.0 * tk1 * s1;
    const double a11_1 = a1 * c1 / rsq1_1;
    const double a12_1 = -a1 / (r1_1 * r2_1);
    const double a22_1 = a1 * c1 / rsq2_1;
    const double f1x1 = a11_1 * delx1_1 + a12_1 * delx2_1;
    const double f1y1 = a11_1 * dely1_1 + a12_1 * dely2_1;
    const double f1z1 = a11_1 * delz1_1 + a12_1 * delz2_1;
    const double f3x1 = a22_1 * delx2_1 + a12_1 * delx1_1;
    const double f3y1 = a22_1 * dely2_1 + a12_1 * dely1_1;
    const double f3z1 = a22_1 * delz2_1 + a12_1 * delz1_1;
    f[i1_1].x += f1x1;
    f[i1_1].y += f1y1;
    f[i1_1].z += f1z1;
    f[i2_1].x -= f1x1 + f3x1;
    f[i2_1].y -= f1y1 + f3y1;
    f[i2_1].z -= f1z1 + f3z1;
    f[i3_1].x += f3x1;
    f[i3_1].y += f3y1;
    f[i3_1].z += f3z1;
  }

  for (; n < nanglelist; n++) {
    const int i1 = anglelist[n].a;
    const int i2 = anglelist[n].b;
    const int i3 = anglelist[n].c;

    const double delx1 = x[i1].x - x[i2].x;
    const double dely1 = x[i1].y - x[i2].y;
    const double delz1 = x[i1].z - x[i2].z;
    const double delx2 = x[i3].x - x[i2].x;
    const double dely2 = x[i3].y - x[i2].y;
    const double delz2 = x[i3].z - x[i2].z;

    const double rsq1 = delx1 * delx1 + dely1 * dely1 + delz1 * delz1;
    const double rsq2 = delx2 * delx2 + dely2 * dely2 + delz2 * delz2;
    const double r1 = sqrt(rsq1);
    const double r2 = sqrt(rsq2);

    double c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
    c /= r1 * r2;
    if (c > 1.0) c = 1.0;
    if (c < -1.0) c = -1.0;

    double s = sqrt(1.0 - c * c);
    if (s < SMALL) s = SMALL;
    s = 1.0 / s;

    const double dtheta = acos(c) - coeff_theta0;
    const double tk = coeff_k * dtheta;
    const double a = -2.0 * tk * s;
    const double a11 = a * c / rsq1;
    const double a12 = -a / (r1 * r2);
    const double a22 = a * c / rsq2;

    const double f1x = a11 * delx1 + a12 * delx2;
    const double f1y = a11 * dely1 + a12 * dely2;
    const double f1z = a11 * delz1 + a12 * delz2;
    const double f3x = a22 * delx2 + a12 * delx1;
    const double f3y = a22 * dely2 + a12 * dely1;
    const double f3z = a22 * delz2 + a12 * delz1;

    f[i1].x += f1x;
    f[i1].y += f1y;
    f[i1].z += f1z;
    f[i2].x -= f1x + f3x;
    f[i2].y -= f1y + f3y;
    f[i2].z -= f1z + f3z;
    f[i3].x += f3x;
    f[i3].y += f3y;
    f[i3].z += f3z;
  }
}

template <int EVFLAG, int EFLAG, int NEWTON_BOND>
void AngleHarmonic::eval(int nanglelist)
{
  int i1, i2, i3, type;
  double delx1, dely1, delz1, delx2, dely2, delz2;
  double eangle, f1[3], f3[3];
  double dtheta, tk;
  double rsq1, rsq2, r1, r2, c, s, a, a11, a12, a22;

  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int4_t *_noalias const anglelist = (int4_t *) neighbor->anglelist[0];
  const int nlocal = atom->nlocal;
  const double *_noalias const coeff_k = k;
  const double *_noalias const coeff_theta0 = theta0;

  eangle = 0.0;

  for (int n = 0; n < nanglelist; n++) {
    i1 = anglelist[n].a;
    i2 = anglelist[n].b;
    i3 = anglelist[n].c;
    type = anglelist[n].t;

    // 1st bond

    delx1 = x[i1].x - x[i2].x;
    dely1 = x[i1].y - x[i2].y;
    delz1 = x[i1].z - x[i2].z;

    rsq1 = delx1 * delx1 + dely1 * dely1 + delz1 * delz1;
    r1 = sqrt(rsq1);

    // 2nd bond

    delx2 = x[i3].x - x[i2].x;
    dely2 = x[i3].y - x[i2].y;
    delz2 = x[i3].z - x[i2].z;

    rsq2 = delx2 * delx2 + dely2 * dely2 + delz2 * delz2;
    r2 = sqrt(rsq2);

    // angle (cos and sin)

    c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
    c /= r1 * r2;

    if (c > 1.0) c = 1.0;
    if (c < -1.0) c = -1.0;

    s = sqrt(1.0 - c * c);
    if (s < SMALL) s = SMALL;
    s = 1.0 / s;

    // force & energy

    dtheta = acos(c) - coeff_theta0[type];
    tk = coeff_k[type] * dtheta;

    if (EFLAG) eangle = tk * dtheta;

    a = -2.0 * tk * s;
    a11 = a * c / rsq1;
    a12 = -a / (r1 * r2);
    a22 = a * c / rsq2;

    f1[0] = a11 * delx1 + a12 * delx2;
    f1[1] = a11 * dely1 + a12 * dely2;
    f1[2] = a11 * delz1 + a12 * delz2;
    f3[0] = a22 * delx2 + a12 * delx1;
    f3[1] = a22 * dely2 + a12 * dely1;
    f3[2] = a22 * delz2 + a12 * delz1;

    // apply force to each of 3 atoms

    if (NEWTON_BOND || i1 < nlocal) {
      f[i1].x += f1[0];
      f[i1].y += f1[1];
      f[i1].z += f1[2];
    }

    if (NEWTON_BOND || i2 < nlocal) {
      f[i2].x -= f1[0] + f3[0];
      f[i2].y -= f1[1] + f3[1];
      f[i2].z -= f1[2] + f3[2];
    }

    if (NEWTON_BOND || i3 < nlocal) {
      f[i3].x += f3[0];
      f[i3].y += f3[1];
      f[i3].z += f3[2];
    }

    if (EVFLAG)
      ev_tally(i1, i2, i3, nlocal, NEWTON_BOND, eangle, f1, f3, delx1, dely1, delz1, delx2, dely2,
               delz2);
  }
}

template <int EVFLAG, int EFLAG, int NEWTON_BOND>
void AngleHarmonic::eval_one_type(int nanglelist)
{
  int i1, i2, i3;
  double delx1, dely1, delz1, delx2, dely2, delz2;
  double eangle, f1[3], f3[3];
  double dtheta, tk;
  double rsq1, rsq2, r1, r2, c, s, a, a11, a12, a22;

  const auto *_noalias const x = (dbl3_t *) atom->x[0];
  auto *_noalias const f = (dbl3_t *) atom->f[0];    // NOLINT
  const int4_t *_noalias const anglelist = (int4_t *) neighbor->anglelist[0];
  const int nlocal = atom->nlocal;
  const double coeff_k = k[1];
  const double coeff_theta0 = theta0[1];

  eangle = 0.0;

  for (int n = 0; n < nanglelist; n++) {
    i1 = anglelist[n].a;
    i2 = anglelist[n].b;
    i3 = anglelist[n].c;

    // 1st bond

    delx1 = x[i1].x - x[i2].x;
    dely1 = x[i1].y - x[i2].y;
    delz1 = x[i1].z - x[i2].z;

    rsq1 = delx1 * delx1 + dely1 * dely1 + delz1 * delz1;
    r1 = sqrt(rsq1);

    // 2nd bond

    delx2 = x[i3].x - x[i2].x;
    dely2 = x[i3].y - x[i2].y;
    delz2 = x[i3].z - x[i2].z;

    rsq2 = delx2 * delx2 + dely2 * dely2 + delz2 * delz2;
    r2 = sqrt(rsq2);

    // angle (cos and sin)

    c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
    c /= r1 * r2;

    if (c > 1.0) c = 1.0;
    if (c < -1.0) c = -1.0;

    s = sqrt(1.0 - c * c);
    if (s < SMALL) s = SMALL;
    s = 1.0 / s;

    // force & energy

    dtheta = acos(c) - coeff_theta0;
    tk = coeff_k * dtheta;

    if (EFLAG) eangle = tk * dtheta;

    a = -2.0 * tk * s;
    a11 = a * c / rsq1;
    a12 = -a / (r1 * r2);
    a22 = a * c / rsq2;

    f1[0] = a11 * delx1 + a12 * delx2;
    f1[1] = a11 * dely1 + a12 * dely2;
    f1[2] = a11 * delz1 + a12 * delz2;
    f3[0] = a22 * delx2 + a12 * delx1;
    f3[1] = a22 * dely2 + a12 * dely1;
    f3[2] = a22 * delz2 + a12 * delz1;

    // apply force to each of 3 atoms

    if (NEWTON_BOND || i1 < nlocal) {
      f[i1].x += f1[0];
      f[i1].y += f1[1];
      f[i1].z += f1[2];
    }

    if (NEWTON_BOND || i2 < nlocal) {
      f[i2].x -= f1[0] + f3[0];
      f[i2].y -= f1[1] + f3[1];
      f[i2].z -= f1[2] + f3[2];
    }

    if (NEWTON_BOND || i3 < nlocal) {
      f[i3].x += f3[0];
      f[i3].y += f3[1];
      f[i3].z += f3[2];
    }

    if (EVFLAG)
      ev_tally(i1, i2, i3, nlocal, NEWTON_BOND, eangle, f1, f3, delx1, dely1, delz1, delx2, dely2,
               delz2);
  }
}

/* ---------------------------------------------------------------------- */

void AngleHarmonic::allocate()
{
  allocated = 1;
  const int np1 = atom->nangletypes + 1;

  memory->create(k, np1, "angle:k");
  memory->create(theta0, np1, "angle:theta0");

  memory->create(setflag, np1, "angle:setflag");
  for (int i = 1; i < np1; i++) setflag[i] = 0;
}

/* ----------------------------------------------------------------------
   set coeffs for one or more types
------------------------------------------------------------------------- */

void AngleHarmonic::coeff(int narg, char **arg)
{
  if (narg != 3) error->all(FLERR, "Incorrect args for angle coefficients" + utils::errorurl(21));
  if (!allocated) allocate();

  int ilo, ihi;
  utils::bounds(FLERR, arg[0], 1, atom->nangletypes, ilo, ihi, error);

  double k_one = utils::numeric(FLERR, arg[1], false, lmp);
  double theta0_one = utils::numeric(FLERR, arg[2], false, lmp);

  // convert theta0 from degrees to radians

  int count = 0;
  for (int i = ilo; i <= ihi; i++) {
    k[i] = k_one;
    theta0[i] = DEG2RAD * theta0_one;
    setflag[i] = 1;
    count++;
  }

  if (count == 0) error->all(FLERR, "Incorrect args for angle coefficients" + utils::errorurl(21));
}

/* ---------------------------------------------------------------------- */

double AngleHarmonic::equilibrium_angle(int i)
{
  return theta0[i];
}

/* ----------------------------------------------------------------------
   proc 0 writes out coeffs to restart file
------------------------------------------------------------------------- */

void AngleHarmonic::write_restart(FILE *fp)
{
  fwrite(&k[1], sizeof(double), atom->nangletypes, fp);
  fwrite(&theta0[1], sizeof(double), atom->nangletypes, fp);
}

/* ----------------------------------------------------------------------
   proc 0 reads coeffs from restart file, bcasts them
------------------------------------------------------------------------- */

void AngleHarmonic::read_restart(FILE *fp)
{
  allocate();

  if (comm->me == 0) {
    utils::sfread(FLERR, &k[1], sizeof(double), atom->nangletypes, fp, nullptr, error);
    utils::sfread(FLERR, &theta0[1], sizeof(double), atom->nangletypes, fp, nullptr, error);
  }
  MPI_Bcast(&k[1], atom->nangletypes, MPI_DOUBLE, 0, world);
  MPI_Bcast(&theta0[1], atom->nangletypes, MPI_DOUBLE, 0, world);

  for (int i = 1; i <= atom->nangletypes; i++) setflag[i] = 1;
}

/* ----------------------------------------------------------------------
   proc 0 writes to data file
------------------------------------------------------------------------- */

void AngleHarmonic::write_data(FILE *fp)
{
  for (int i = 1; i <= atom->nangletypes; i++)
    fprintf(fp, "%d %g %g\n", i, k[i], RAD2DEG * theta0[i]);
}

/* ---------------------------------------------------------------------- */

double AngleHarmonic::single(int type, int i1, int i2, int i3)
{
  double **x = atom->x;

  double delx1 = x[i1][0] - x[i2][0];
  double dely1 = x[i1][1] - x[i2][1];
  double delz1 = x[i1][2] - x[i2][2];
  domain->minimum_image(FLERR, delx1, dely1, delz1);
  double r1 = sqrt(delx1 * delx1 + dely1 * dely1 + delz1 * delz1);

  double delx2 = x[i3][0] - x[i2][0];
  double dely2 = x[i3][1] - x[i2][1];
  double delz2 = x[i3][2] - x[i2][2];
  domain->minimum_image(FLERR, delx2, dely2, delz2);
  double r2 = sqrt(delx2 * delx2 + dely2 * dely2 + delz2 * delz2);

  double c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
  c /= r1 * r2;
  if (c > 1.0) c = 1.0;
  if (c < -1.0) c = -1.0;

  double dtheta = acos(c) - theta0[type];
  double tk = k[type] * dtheta;
  return tk * dtheta;
}

/* ---------------------------------------------------------------------- */

void AngleHarmonic::born_matrix(int type, int i1, int i2, int i3, double &du, double &du2)
{
  double **x = atom->x;

  double delx1 = x[i1][0] - x[i2][0];
  double dely1 = x[i1][1] - x[i2][1];
  double delz1 = x[i1][2] - x[i2][2];
  domain->minimum_image(FLERR, delx1, dely1, delz1);
  double r1 = sqrt(delx1 * delx1 + dely1 * dely1 + delz1 * delz1);

  double delx2 = x[i3][0] - x[i2][0];
  double dely2 = x[i3][1] - x[i2][1];
  double delz2 = x[i3][2] - x[i2][2];
  domain->minimum_image(FLERR, delx2, dely2, delz2);
  double r2 = sqrt(delx2 * delx2 + dely2 * dely2 + delz2 * delz2);

  double c = delx1 * delx2 + dely1 * dely2 + delz1 * delz2;
  c /= r1 * r2;
  if (c > 1.0) c = 1.0;
  if (c < -1.0) c = -1.0;
  double theta = acos(c);

  double dtheta = theta - theta0[type];
  du = -2 * k[type] * dtheta / sin(theta);
  du2 = 2 * k[type] * (sin(theta) - dtheta * cos(theta)) / pow(sin(theta), 3);
}

/* ----------------------------------------------------------------------
   return ptr to internal members upon request
------------------------------------------------------------------------ */

void *AngleHarmonic::extract(const char *str, int &dim)
{
  dim = 1;
  if (strcmp(str, "k") == 0) return (void *) k;
  if (strcmp(str, "theta0") == 0) return (void *) theta0;
  return nullptr;
}
