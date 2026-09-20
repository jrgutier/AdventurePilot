#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_6799718554964398902);
void live_err_fun(double *nom_x, double *delta_x, double *out_7322016953755456271);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_3251261781460111523);
void live_H_mod_fun(double *state, double *out_2501588927310595116);
void live_f_fun(double *state, double dt, double *out_9122208689122836319);
void live_F_fun(double *state, double dt, double *out_4049201203645098384);
void live_h_4(double *state, double *unused, double *out_7592887077130025383);
void live_H_4(double *state, double *unused, double *out_7209630660667713854);
void live_h_9(double *state, double *unused, double *out_4775385410859096742);
void live_H_9(double *state, double *unused, double *out_7450820307297304499);
void live_h_10(double *state, double *unused, double *out_6169076786875533965);
void live_H_10(double *state, double *unused, double *out_5985476205228386323);
void live_h_12(double *state, double *unused, double *out_8916916692595336040);
void live_H_12(double *state, double *unused, double *out_6217657005009875967);
void live_h_35(double *state, double *unused, double *out_8300844109276012081);
void live_H_35(double *state, double *unused, double *out_7870451355669230386);
void live_h_32(double *state, double *unused, double *out_6970478225770875258);
void live_H_32(double *state, double *unused, double *out_3661428214346204874);
void live_h_13(double *state, double *unused, double *out_5905071899997294051);
void live_H_13(double *state, double *unused, double *out_2629555339591759994);
void live_h_14(double *state, double *unused, double *out_4775385410859096742);
void live_H_14(double *state, double *unused, double *out_7450820307297304499);
void live_h_33(double *state, double *unused, double *out_308057939755327284);
void live_H_33(double *state, double *unused, double *out_4719894351030372782);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}