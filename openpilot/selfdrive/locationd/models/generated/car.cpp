#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8559267162923870432) {
   out_8559267162923870432[0] = delta_x[0] + nom_x[0];
   out_8559267162923870432[1] = delta_x[1] + nom_x[1];
   out_8559267162923870432[2] = delta_x[2] + nom_x[2];
   out_8559267162923870432[3] = delta_x[3] + nom_x[3];
   out_8559267162923870432[4] = delta_x[4] + nom_x[4];
   out_8559267162923870432[5] = delta_x[5] + nom_x[5];
   out_8559267162923870432[6] = delta_x[6] + nom_x[6];
   out_8559267162923870432[7] = delta_x[7] + nom_x[7];
   out_8559267162923870432[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8885439516351088792) {
   out_8885439516351088792[0] = -nom_x[0] + true_x[0];
   out_8885439516351088792[1] = -nom_x[1] + true_x[1];
   out_8885439516351088792[2] = -nom_x[2] + true_x[2];
   out_8885439516351088792[3] = -nom_x[3] + true_x[3];
   out_8885439516351088792[4] = -nom_x[4] + true_x[4];
   out_8885439516351088792[5] = -nom_x[5] + true_x[5];
   out_8885439516351088792[6] = -nom_x[6] + true_x[6];
   out_8885439516351088792[7] = -nom_x[7] + true_x[7];
   out_8885439516351088792[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7307736834418406833) {
   out_7307736834418406833[0] = 1.0;
   out_7307736834418406833[1] = 0.0;
   out_7307736834418406833[2] = 0.0;
   out_7307736834418406833[3] = 0.0;
   out_7307736834418406833[4] = 0.0;
   out_7307736834418406833[5] = 0.0;
   out_7307736834418406833[6] = 0.0;
   out_7307736834418406833[7] = 0.0;
   out_7307736834418406833[8] = 0.0;
   out_7307736834418406833[9] = 0.0;
   out_7307736834418406833[10] = 1.0;
   out_7307736834418406833[11] = 0.0;
   out_7307736834418406833[12] = 0.0;
   out_7307736834418406833[13] = 0.0;
   out_7307736834418406833[14] = 0.0;
   out_7307736834418406833[15] = 0.0;
   out_7307736834418406833[16] = 0.0;
   out_7307736834418406833[17] = 0.0;
   out_7307736834418406833[18] = 0.0;
   out_7307736834418406833[19] = 0.0;
   out_7307736834418406833[20] = 1.0;
   out_7307736834418406833[21] = 0.0;
   out_7307736834418406833[22] = 0.0;
   out_7307736834418406833[23] = 0.0;
   out_7307736834418406833[24] = 0.0;
   out_7307736834418406833[25] = 0.0;
   out_7307736834418406833[26] = 0.0;
   out_7307736834418406833[27] = 0.0;
   out_7307736834418406833[28] = 0.0;
   out_7307736834418406833[29] = 0.0;
   out_7307736834418406833[30] = 1.0;
   out_7307736834418406833[31] = 0.0;
   out_7307736834418406833[32] = 0.0;
   out_7307736834418406833[33] = 0.0;
   out_7307736834418406833[34] = 0.0;
   out_7307736834418406833[35] = 0.0;
   out_7307736834418406833[36] = 0.0;
   out_7307736834418406833[37] = 0.0;
   out_7307736834418406833[38] = 0.0;
   out_7307736834418406833[39] = 0.0;
   out_7307736834418406833[40] = 1.0;
   out_7307736834418406833[41] = 0.0;
   out_7307736834418406833[42] = 0.0;
   out_7307736834418406833[43] = 0.0;
   out_7307736834418406833[44] = 0.0;
   out_7307736834418406833[45] = 0.0;
   out_7307736834418406833[46] = 0.0;
   out_7307736834418406833[47] = 0.0;
   out_7307736834418406833[48] = 0.0;
   out_7307736834418406833[49] = 0.0;
   out_7307736834418406833[50] = 1.0;
   out_7307736834418406833[51] = 0.0;
   out_7307736834418406833[52] = 0.0;
   out_7307736834418406833[53] = 0.0;
   out_7307736834418406833[54] = 0.0;
   out_7307736834418406833[55] = 0.0;
   out_7307736834418406833[56] = 0.0;
   out_7307736834418406833[57] = 0.0;
   out_7307736834418406833[58] = 0.0;
   out_7307736834418406833[59] = 0.0;
   out_7307736834418406833[60] = 1.0;
   out_7307736834418406833[61] = 0.0;
   out_7307736834418406833[62] = 0.0;
   out_7307736834418406833[63] = 0.0;
   out_7307736834418406833[64] = 0.0;
   out_7307736834418406833[65] = 0.0;
   out_7307736834418406833[66] = 0.0;
   out_7307736834418406833[67] = 0.0;
   out_7307736834418406833[68] = 0.0;
   out_7307736834418406833[69] = 0.0;
   out_7307736834418406833[70] = 1.0;
   out_7307736834418406833[71] = 0.0;
   out_7307736834418406833[72] = 0.0;
   out_7307736834418406833[73] = 0.0;
   out_7307736834418406833[74] = 0.0;
   out_7307736834418406833[75] = 0.0;
   out_7307736834418406833[76] = 0.0;
   out_7307736834418406833[77] = 0.0;
   out_7307736834418406833[78] = 0.0;
   out_7307736834418406833[79] = 0.0;
   out_7307736834418406833[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7741635765461834186) {
   out_7741635765461834186[0] = state[0];
   out_7741635765461834186[1] = state[1];
   out_7741635765461834186[2] = state[2];
   out_7741635765461834186[3] = state[3];
   out_7741635765461834186[4] = state[4];
   out_7741635765461834186[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_7741635765461834186[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7741635765461834186[7] = state[7];
   out_7741635765461834186[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8500815105586174040) {
   out_8500815105586174040[0] = 1;
   out_8500815105586174040[1] = 0;
   out_8500815105586174040[2] = 0;
   out_8500815105586174040[3] = 0;
   out_8500815105586174040[4] = 0;
   out_8500815105586174040[5] = 0;
   out_8500815105586174040[6] = 0;
   out_8500815105586174040[7] = 0;
   out_8500815105586174040[8] = 0;
   out_8500815105586174040[9] = 0;
   out_8500815105586174040[10] = 1;
   out_8500815105586174040[11] = 0;
   out_8500815105586174040[12] = 0;
   out_8500815105586174040[13] = 0;
   out_8500815105586174040[14] = 0;
   out_8500815105586174040[15] = 0;
   out_8500815105586174040[16] = 0;
   out_8500815105586174040[17] = 0;
   out_8500815105586174040[18] = 0;
   out_8500815105586174040[19] = 0;
   out_8500815105586174040[20] = 1;
   out_8500815105586174040[21] = 0;
   out_8500815105586174040[22] = 0;
   out_8500815105586174040[23] = 0;
   out_8500815105586174040[24] = 0;
   out_8500815105586174040[25] = 0;
   out_8500815105586174040[26] = 0;
   out_8500815105586174040[27] = 0;
   out_8500815105586174040[28] = 0;
   out_8500815105586174040[29] = 0;
   out_8500815105586174040[30] = 1;
   out_8500815105586174040[31] = 0;
   out_8500815105586174040[32] = 0;
   out_8500815105586174040[33] = 0;
   out_8500815105586174040[34] = 0;
   out_8500815105586174040[35] = 0;
   out_8500815105586174040[36] = 0;
   out_8500815105586174040[37] = 0;
   out_8500815105586174040[38] = 0;
   out_8500815105586174040[39] = 0;
   out_8500815105586174040[40] = 1;
   out_8500815105586174040[41] = 0;
   out_8500815105586174040[42] = 0;
   out_8500815105586174040[43] = 0;
   out_8500815105586174040[44] = 0;
   out_8500815105586174040[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_8500815105586174040[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_8500815105586174040[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_8500815105586174040[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_8500815105586174040[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_8500815105586174040[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_8500815105586174040[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_8500815105586174040[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_8500815105586174040[53] = -9.8100000000000005*dt;
   out_8500815105586174040[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8500815105586174040[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8500815105586174040[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8500815105586174040[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8500815105586174040[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8500815105586174040[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8500815105586174040[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8500815105586174040[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8500815105586174040[62] = 0;
   out_8500815105586174040[63] = 0;
   out_8500815105586174040[64] = 0;
   out_8500815105586174040[65] = 0;
   out_8500815105586174040[66] = 0;
   out_8500815105586174040[67] = 0;
   out_8500815105586174040[68] = 0;
   out_8500815105586174040[69] = 0;
   out_8500815105586174040[70] = 1;
   out_8500815105586174040[71] = 0;
   out_8500815105586174040[72] = 0;
   out_8500815105586174040[73] = 0;
   out_8500815105586174040[74] = 0;
   out_8500815105586174040[75] = 0;
   out_8500815105586174040[76] = 0;
   out_8500815105586174040[77] = 0;
   out_8500815105586174040[78] = 0;
   out_8500815105586174040[79] = 0;
   out_8500815105586174040[80] = 1;
}
void h_25(double *state, double *unused, double *out_7815710973028609896) {
   out_7815710973028609896[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7813071276618703545) {
   out_7813071276618703545[0] = 0;
   out_7813071276618703545[1] = 0;
   out_7813071276618703545[2] = 0;
   out_7813071276618703545[3] = 0;
   out_7813071276618703545[4] = 0;
   out_7813071276618703545[5] = 0;
   out_7813071276618703545[6] = 1;
   out_7813071276618703545[7] = 0;
   out_7813071276618703545[8] = 0;
}
void h_24(double *state, double *unused, double *out_1278140930402949876) {
   out_1278140930402949876[0] = state[4];
   out_1278140930402949876[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4058100990499329970) {
   out_4058100990499329970[0] = 0;
   out_4058100990499329970[1] = 0;
   out_4058100990499329970[2] = 0;
   out_4058100990499329970[3] = 0;
   out_4058100990499329970[4] = 1;
   out_4058100990499329970[5] = 0;
   out_4058100990499329970[6] = 0;
   out_4058100990499329970[7] = 0;
   out_4058100990499329970[8] = 0;
   out_4058100990499329970[9] = 0;
   out_4058100990499329970[10] = 0;
   out_4058100990499329970[11] = 0;
   out_4058100990499329970[12] = 0;
   out_4058100990499329970[13] = 0;
   out_4058100990499329970[14] = 1;
   out_4058100990499329970[15] = 0;
   out_4058100990499329970[16] = 0;
   out_4058100990499329970[17] = 0;
}
void h_30(double *state, double *unused, double *out_7658524304677480751) {
   out_7658524304677480751[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3716982455599231316) {
   out_3716982455599231316[0] = 0;
   out_3716982455599231316[1] = 0;
   out_3716982455599231316[2] = 0;
   out_3716982455599231316[3] = 0;
   out_3716982455599231316[4] = 1;
   out_3716982455599231316[5] = 0;
   out_3716982455599231316[6] = 0;
   out_3716982455599231316[7] = 0;
   out_3716982455599231316[8] = 0;
}
void h_26(double *state, double *unused, double *out_6323679579316086931) {
   out_6323679579316086931[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4071567957744647321) {
   out_4071567957744647321[0] = 0;
   out_4071567957744647321[1] = 0;
   out_4071567957744647321[2] = 0;
   out_4071567957744647321[3] = 0;
   out_4071567957744647321[4] = 0;
   out_4071567957744647321[5] = 0;
   out_4071567957744647321[6] = 0;
   out_4071567957744647321[7] = 1;
   out_4071567957744647321[8] = 0;
}
void h_27(double *state, double *unused, double *out_6441227801860468440) {
   out_6441227801860468440[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5891745767399656227) {
   out_5891745767399656227[0] = 0;
   out_5891745767399656227[1] = 0;
   out_5891745767399656227[2] = 0;
   out_5891745767399656227[3] = 1;
   out_5891745767399656227[4] = 0;
   out_5891745767399656227[5] = 0;
   out_5891745767399656227[6] = 0;
   out_5891745767399656227[7] = 0;
   out_5891745767399656227[8] = 0;
}
void h_29(double *state, double *unused, double *out_6166033739575962551) {
   out_6166033739575962551[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3206751111284839132) {
   out_3206751111284839132[0] = 0;
   out_3206751111284839132[1] = 1;
   out_3206751111284839132[2] = 0;
   out_3206751111284839132[3] = 0;
   out_3206751111284839132[4] = 0;
   out_3206751111284839132[5] = 0;
   out_3206751111284839132[6] = 0;
   out_3206751111284839132[7] = 0;
   out_3206751111284839132[8] = 0;
}
void h_28(double *state, double *unused, double *out_562942314301753352) {
   out_562942314301753352[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8289150128354369706) {
   out_8289150128354369706[0] = 1;
   out_8289150128354369706[1] = 0;
   out_8289150128354369706[2] = 0;
   out_8289150128354369706[3] = 0;
   out_8289150128354369706[4] = 0;
   out_8289150128354369706[5] = 0;
   out_8289150128354369706[6] = 0;
   out_8289150128354369706[7] = 0;
   out_8289150128354369706[8] = 0;
}
void h_31(double *state, double *unused, double *out_2946240388257574093) {
   out_2946240388257574093[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7843717238495663973) {
   out_7843717238495663973[0] = 0;
   out_7843717238495663973[1] = 0;
   out_7843717238495663973[2] = 0;
   out_7843717238495663973[3] = 0;
   out_7843717238495663973[4] = 0;
   out_7843717238495663973[5] = 0;
   out_7843717238495663973[6] = 0;
   out_7843717238495663973[7] = 0;
   out_7843717238495663973[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_8559267162923870432) {
  err_fun(nom_x, delta_x, out_8559267162923870432);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8885439516351088792) {
  inv_err_fun(nom_x, true_x, out_8885439516351088792);
}
void car_H_mod_fun(double *state, double *out_7307736834418406833) {
  H_mod_fun(state, out_7307736834418406833);
}
void car_f_fun(double *state, double dt, double *out_7741635765461834186) {
  f_fun(state,  dt, out_7741635765461834186);
}
void car_F_fun(double *state, double dt, double *out_8500815105586174040) {
  F_fun(state,  dt, out_8500815105586174040);
}
void car_h_25(double *state, double *unused, double *out_7815710973028609896) {
  h_25(state, unused, out_7815710973028609896);
}
void car_H_25(double *state, double *unused, double *out_7813071276618703545) {
  H_25(state, unused, out_7813071276618703545);
}
void car_h_24(double *state, double *unused, double *out_1278140930402949876) {
  h_24(state, unused, out_1278140930402949876);
}
void car_H_24(double *state, double *unused, double *out_4058100990499329970) {
  H_24(state, unused, out_4058100990499329970);
}
void car_h_30(double *state, double *unused, double *out_7658524304677480751) {
  h_30(state, unused, out_7658524304677480751);
}
void car_H_30(double *state, double *unused, double *out_3716982455599231316) {
  H_30(state, unused, out_3716982455599231316);
}
void car_h_26(double *state, double *unused, double *out_6323679579316086931) {
  h_26(state, unused, out_6323679579316086931);
}
void car_H_26(double *state, double *unused, double *out_4071567957744647321) {
  H_26(state, unused, out_4071567957744647321);
}
void car_h_27(double *state, double *unused, double *out_6441227801860468440) {
  h_27(state, unused, out_6441227801860468440);
}
void car_H_27(double *state, double *unused, double *out_5891745767399656227) {
  H_27(state, unused, out_5891745767399656227);
}
void car_h_29(double *state, double *unused, double *out_6166033739575962551) {
  h_29(state, unused, out_6166033739575962551);
}
void car_H_29(double *state, double *unused, double *out_3206751111284839132) {
  H_29(state, unused, out_3206751111284839132);
}
void car_h_28(double *state, double *unused, double *out_562942314301753352) {
  h_28(state, unused, out_562942314301753352);
}
void car_H_28(double *state, double *unused, double *out_8289150128354369706) {
  H_28(state, unused, out_8289150128354369706);
}
void car_h_31(double *state, double *unused, double *out_2946240388257574093) {
  h_31(state, unused, out_2946240388257574093);
}
void car_H_31(double *state, double *unused, double *out_7843717238495663973) {
  H_31(state, unused, out_7843717238495663973);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
