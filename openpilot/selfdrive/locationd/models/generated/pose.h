#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2451885553678250697);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_293399034078081338);
void pose_H_mod_fun(double *state, double *out_8423019284183977218);
void pose_f_fun(double *state, double dt, double *out_8774802167795732773);
void pose_F_fun(double *state, double dt, double *out_3614367891887631999);
void pose_h_4(double *state, double *unused, double *out_8386949665038764426);
void pose_H_4(double *state, double *unused, double *out_1079363123467753056);
void pose_h_10(double *state, double *unused, double *out_5677635195759492566);
void pose_H_10(double *state, double *unused, double *out_8542494260396100490);
void pose_h_13(double *state, double *unused, double *out_1763029366596603639);
void pose_H_13(double *state, double *unused, double *out_4291636948800085857);
void pose_h_14(double *state, double *unused, double *out_7347003486305538808);
void pose_H_14(double *state, double *unused, double *out_2003425308827619240);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}