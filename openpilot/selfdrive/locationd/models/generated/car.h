#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_8559267162923870432);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8885439516351088792);
void car_H_mod_fun(double *state, double *out_7307736834418406833);
void car_f_fun(double *state, double dt, double *out_7741635765461834186);
void car_F_fun(double *state, double dt, double *out_8500815105586174040);
void car_h_25(double *state, double *unused, double *out_7815710973028609896);
void car_H_25(double *state, double *unused, double *out_7813071276618703545);
void car_h_24(double *state, double *unused, double *out_1278140930402949876);
void car_H_24(double *state, double *unused, double *out_4058100990499329970);
void car_h_30(double *state, double *unused, double *out_7658524304677480751);
void car_H_30(double *state, double *unused, double *out_3716982455599231316);
void car_h_26(double *state, double *unused, double *out_6323679579316086931);
void car_H_26(double *state, double *unused, double *out_4071567957744647321);
void car_h_27(double *state, double *unused, double *out_6441227801860468440);
void car_H_27(double *state, double *unused, double *out_5891745767399656227);
void car_h_29(double *state, double *unused, double *out_6166033739575962551);
void car_H_29(double *state, double *unused, double *out_3206751111284839132);
void car_h_28(double *state, double *unused, double *out_562942314301753352);
void car_H_28(double *state, double *unused, double *out_8289150128354369706);
void car_h_31(double *state, double *unused, double *out_2946240388257574093);
void car_H_31(double *state, double *unused, double *out_7843717238495663973);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}