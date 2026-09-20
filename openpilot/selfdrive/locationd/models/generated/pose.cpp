#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2451885553678250697) {
   out_2451885553678250697[0] = delta_x[0] + nom_x[0];
   out_2451885553678250697[1] = delta_x[1] + nom_x[1];
   out_2451885553678250697[2] = delta_x[2] + nom_x[2];
   out_2451885553678250697[3] = delta_x[3] + nom_x[3];
   out_2451885553678250697[4] = delta_x[4] + nom_x[4];
   out_2451885553678250697[5] = delta_x[5] + nom_x[5];
   out_2451885553678250697[6] = delta_x[6] + nom_x[6];
   out_2451885553678250697[7] = delta_x[7] + nom_x[7];
   out_2451885553678250697[8] = delta_x[8] + nom_x[8];
   out_2451885553678250697[9] = delta_x[9] + nom_x[9];
   out_2451885553678250697[10] = delta_x[10] + nom_x[10];
   out_2451885553678250697[11] = delta_x[11] + nom_x[11];
   out_2451885553678250697[12] = delta_x[12] + nom_x[12];
   out_2451885553678250697[13] = delta_x[13] + nom_x[13];
   out_2451885553678250697[14] = delta_x[14] + nom_x[14];
   out_2451885553678250697[15] = delta_x[15] + nom_x[15];
   out_2451885553678250697[16] = delta_x[16] + nom_x[16];
   out_2451885553678250697[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_293399034078081338) {
   out_293399034078081338[0] = -nom_x[0] + true_x[0];
   out_293399034078081338[1] = -nom_x[1] + true_x[1];
   out_293399034078081338[2] = -nom_x[2] + true_x[2];
   out_293399034078081338[3] = -nom_x[3] + true_x[3];
   out_293399034078081338[4] = -nom_x[4] + true_x[4];
   out_293399034078081338[5] = -nom_x[5] + true_x[5];
   out_293399034078081338[6] = -nom_x[6] + true_x[6];
   out_293399034078081338[7] = -nom_x[7] + true_x[7];
   out_293399034078081338[8] = -nom_x[8] + true_x[8];
   out_293399034078081338[9] = -nom_x[9] + true_x[9];
   out_293399034078081338[10] = -nom_x[10] + true_x[10];
   out_293399034078081338[11] = -nom_x[11] + true_x[11];
   out_293399034078081338[12] = -nom_x[12] + true_x[12];
   out_293399034078081338[13] = -nom_x[13] + true_x[13];
   out_293399034078081338[14] = -nom_x[14] + true_x[14];
   out_293399034078081338[15] = -nom_x[15] + true_x[15];
   out_293399034078081338[16] = -nom_x[16] + true_x[16];
   out_293399034078081338[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8423019284183977218) {
   out_8423019284183977218[0] = 1.0;
   out_8423019284183977218[1] = 0.0;
   out_8423019284183977218[2] = 0.0;
   out_8423019284183977218[3] = 0.0;
   out_8423019284183977218[4] = 0.0;
   out_8423019284183977218[5] = 0.0;
   out_8423019284183977218[6] = 0.0;
   out_8423019284183977218[7] = 0.0;
   out_8423019284183977218[8] = 0.0;
   out_8423019284183977218[9] = 0.0;
   out_8423019284183977218[10] = 0.0;
   out_8423019284183977218[11] = 0.0;
   out_8423019284183977218[12] = 0.0;
   out_8423019284183977218[13] = 0.0;
   out_8423019284183977218[14] = 0.0;
   out_8423019284183977218[15] = 0.0;
   out_8423019284183977218[16] = 0.0;
   out_8423019284183977218[17] = 0.0;
   out_8423019284183977218[18] = 0.0;
   out_8423019284183977218[19] = 1.0;
   out_8423019284183977218[20] = 0.0;
   out_8423019284183977218[21] = 0.0;
   out_8423019284183977218[22] = 0.0;
   out_8423019284183977218[23] = 0.0;
   out_8423019284183977218[24] = 0.0;
   out_8423019284183977218[25] = 0.0;
   out_8423019284183977218[26] = 0.0;
   out_8423019284183977218[27] = 0.0;
   out_8423019284183977218[28] = 0.0;
   out_8423019284183977218[29] = 0.0;
   out_8423019284183977218[30] = 0.0;
   out_8423019284183977218[31] = 0.0;
   out_8423019284183977218[32] = 0.0;
   out_8423019284183977218[33] = 0.0;
   out_8423019284183977218[34] = 0.0;
   out_8423019284183977218[35] = 0.0;
   out_8423019284183977218[36] = 0.0;
   out_8423019284183977218[37] = 0.0;
   out_8423019284183977218[38] = 1.0;
   out_8423019284183977218[39] = 0.0;
   out_8423019284183977218[40] = 0.0;
   out_8423019284183977218[41] = 0.0;
   out_8423019284183977218[42] = 0.0;
   out_8423019284183977218[43] = 0.0;
   out_8423019284183977218[44] = 0.0;
   out_8423019284183977218[45] = 0.0;
   out_8423019284183977218[46] = 0.0;
   out_8423019284183977218[47] = 0.0;
   out_8423019284183977218[48] = 0.0;
   out_8423019284183977218[49] = 0.0;
   out_8423019284183977218[50] = 0.0;
   out_8423019284183977218[51] = 0.0;
   out_8423019284183977218[52] = 0.0;
   out_8423019284183977218[53] = 0.0;
   out_8423019284183977218[54] = 0.0;
   out_8423019284183977218[55] = 0.0;
   out_8423019284183977218[56] = 0.0;
   out_8423019284183977218[57] = 1.0;
   out_8423019284183977218[58] = 0.0;
   out_8423019284183977218[59] = 0.0;
   out_8423019284183977218[60] = 0.0;
   out_8423019284183977218[61] = 0.0;
   out_8423019284183977218[62] = 0.0;
   out_8423019284183977218[63] = 0.0;
   out_8423019284183977218[64] = 0.0;
   out_8423019284183977218[65] = 0.0;
   out_8423019284183977218[66] = 0.0;
   out_8423019284183977218[67] = 0.0;
   out_8423019284183977218[68] = 0.0;
   out_8423019284183977218[69] = 0.0;
   out_8423019284183977218[70] = 0.0;
   out_8423019284183977218[71] = 0.0;
   out_8423019284183977218[72] = 0.0;
   out_8423019284183977218[73] = 0.0;
   out_8423019284183977218[74] = 0.0;
   out_8423019284183977218[75] = 0.0;
   out_8423019284183977218[76] = 1.0;
   out_8423019284183977218[77] = 0.0;
   out_8423019284183977218[78] = 0.0;
   out_8423019284183977218[79] = 0.0;
   out_8423019284183977218[80] = 0.0;
   out_8423019284183977218[81] = 0.0;
   out_8423019284183977218[82] = 0.0;
   out_8423019284183977218[83] = 0.0;
   out_8423019284183977218[84] = 0.0;
   out_8423019284183977218[85] = 0.0;
   out_8423019284183977218[86] = 0.0;
   out_8423019284183977218[87] = 0.0;
   out_8423019284183977218[88] = 0.0;
   out_8423019284183977218[89] = 0.0;
   out_8423019284183977218[90] = 0.0;
   out_8423019284183977218[91] = 0.0;
   out_8423019284183977218[92] = 0.0;
   out_8423019284183977218[93] = 0.0;
   out_8423019284183977218[94] = 0.0;
   out_8423019284183977218[95] = 1.0;
   out_8423019284183977218[96] = 0.0;
   out_8423019284183977218[97] = 0.0;
   out_8423019284183977218[98] = 0.0;
   out_8423019284183977218[99] = 0.0;
   out_8423019284183977218[100] = 0.0;
   out_8423019284183977218[101] = 0.0;
   out_8423019284183977218[102] = 0.0;
   out_8423019284183977218[103] = 0.0;
   out_8423019284183977218[104] = 0.0;
   out_8423019284183977218[105] = 0.0;
   out_8423019284183977218[106] = 0.0;
   out_8423019284183977218[107] = 0.0;
   out_8423019284183977218[108] = 0.0;
   out_8423019284183977218[109] = 0.0;
   out_8423019284183977218[110] = 0.0;
   out_8423019284183977218[111] = 0.0;
   out_8423019284183977218[112] = 0.0;
   out_8423019284183977218[113] = 0.0;
   out_8423019284183977218[114] = 1.0;
   out_8423019284183977218[115] = 0.0;
   out_8423019284183977218[116] = 0.0;
   out_8423019284183977218[117] = 0.0;
   out_8423019284183977218[118] = 0.0;
   out_8423019284183977218[119] = 0.0;
   out_8423019284183977218[120] = 0.0;
   out_8423019284183977218[121] = 0.0;
   out_8423019284183977218[122] = 0.0;
   out_8423019284183977218[123] = 0.0;
   out_8423019284183977218[124] = 0.0;
   out_8423019284183977218[125] = 0.0;
   out_8423019284183977218[126] = 0.0;
   out_8423019284183977218[127] = 0.0;
   out_8423019284183977218[128] = 0.0;
   out_8423019284183977218[129] = 0.0;
   out_8423019284183977218[130] = 0.0;
   out_8423019284183977218[131] = 0.0;
   out_8423019284183977218[132] = 0.0;
   out_8423019284183977218[133] = 1.0;
   out_8423019284183977218[134] = 0.0;
   out_8423019284183977218[135] = 0.0;
   out_8423019284183977218[136] = 0.0;
   out_8423019284183977218[137] = 0.0;
   out_8423019284183977218[138] = 0.0;
   out_8423019284183977218[139] = 0.0;
   out_8423019284183977218[140] = 0.0;
   out_8423019284183977218[141] = 0.0;
   out_8423019284183977218[142] = 0.0;
   out_8423019284183977218[143] = 0.0;
   out_8423019284183977218[144] = 0.0;
   out_8423019284183977218[145] = 0.0;
   out_8423019284183977218[146] = 0.0;
   out_8423019284183977218[147] = 0.0;
   out_8423019284183977218[148] = 0.0;
   out_8423019284183977218[149] = 0.0;
   out_8423019284183977218[150] = 0.0;
   out_8423019284183977218[151] = 0.0;
   out_8423019284183977218[152] = 1.0;
   out_8423019284183977218[153] = 0.0;
   out_8423019284183977218[154] = 0.0;
   out_8423019284183977218[155] = 0.0;
   out_8423019284183977218[156] = 0.0;
   out_8423019284183977218[157] = 0.0;
   out_8423019284183977218[158] = 0.0;
   out_8423019284183977218[159] = 0.0;
   out_8423019284183977218[160] = 0.0;
   out_8423019284183977218[161] = 0.0;
   out_8423019284183977218[162] = 0.0;
   out_8423019284183977218[163] = 0.0;
   out_8423019284183977218[164] = 0.0;
   out_8423019284183977218[165] = 0.0;
   out_8423019284183977218[166] = 0.0;
   out_8423019284183977218[167] = 0.0;
   out_8423019284183977218[168] = 0.0;
   out_8423019284183977218[169] = 0.0;
   out_8423019284183977218[170] = 0.0;
   out_8423019284183977218[171] = 1.0;
   out_8423019284183977218[172] = 0.0;
   out_8423019284183977218[173] = 0.0;
   out_8423019284183977218[174] = 0.0;
   out_8423019284183977218[175] = 0.0;
   out_8423019284183977218[176] = 0.0;
   out_8423019284183977218[177] = 0.0;
   out_8423019284183977218[178] = 0.0;
   out_8423019284183977218[179] = 0.0;
   out_8423019284183977218[180] = 0.0;
   out_8423019284183977218[181] = 0.0;
   out_8423019284183977218[182] = 0.0;
   out_8423019284183977218[183] = 0.0;
   out_8423019284183977218[184] = 0.0;
   out_8423019284183977218[185] = 0.0;
   out_8423019284183977218[186] = 0.0;
   out_8423019284183977218[187] = 0.0;
   out_8423019284183977218[188] = 0.0;
   out_8423019284183977218[189] = 0.0;
   out_8423019284183977218[190] = 1.0;
   out_8423019284183977218[191] = 0.0;
   out_8423019284183977218[192] = 0.0;
   out_8423019284183977218[193] = 0.0;
   out_8423019284183977218[194] = 0.0;
   out_8423019284183977218[195] = 0.0;
   out_8423019284183977218[196] = 0.0;
   out_8423019284183977218[197] = 0.0;
   out_8423019284183977218[198] = 0.0;
   out_8423019284183977218[199] = 0.0;
   out_8423019284183977218[200] = 0.0;
   out_8423019284183977218[201] = 0.0;
   out_8423019284183977218[202] = 0.0;
   out_8423019284183977218[203] = 0.0;
   out_8423019284183977218[204] = 0.0;
   out_8423019284183977218[205] = 0.0;
   out_8423019284183977218[206] = 0.0;
   out_8423019284183977218[207] = 0.0;
   out_8423019284183977218[208] = 0.0;
   out_8423019284183977218[209] = 1.0;
   out_8423019284183977218[210] = 0.0;
   out_8423019284183977218[211] = 0.0;
   out_8423019284183977218[212] = 0.0;
   out_8423019284183977218[213] = 0.0;
   out_8423019284183977218[214] = 0.0;
   out_8423019284183977218[215] = 0.0;
   out_8423019284183977218[216] = 0.0;
   out_8423019284183977218[217] = 0.0;
   out_8423019284183977218[218] = 0.0;
   out_8423019284183977218[219] = 0.0;
   out_8423019284183977218[220] = 0.0;
   out_8423019284183977218[221] = 0.0;
   out_8423019284183977218[222] = 0.0;
   out_8423019284183977218[223] = 0.0;
   out_8423019284183977218[224] = 0.0;
   out_8423019284183977218[225] = 0.0;
   out_8423019284183977218[226] = 0.0;
   out_8423019284183977218[227] = 0.0;
   out_8423019284183977218[228] = 1.0;
   out_8423019284183977218[229] = 0.0;
   out_8423019284183977218[230] = 0.0;
   out_8423019284183977218[231] = 0.0;
   out_8423019284183977218[232] = 0.0;
   out_8423019284183977218[233] = 0.0;
   out_8423019284183977218[234] = 0.0;
   out_8423019284183977218[235] = 0.0;
   out_8423019284183977218[236] = 0.0;
   out_8423019284183977218[237] = 0.0;
   out_8423019284183977218[238] = 0.0;
   out_8423019284183977218[239] = 0.0;
   out_8423019284183977218[240] = 0.0;
   out_8423019284183977218[241] = 0.0;
   out_8423019284183977218[242] = 0.0;
   out_8423019284183977218[243] = 0.0;
   out_8423019284183977218[244] = 0.0;
   out_8423019284183977218[245] = 0.0;
   out_8423019284183977218[246] = 0.0;
   out_8423019284183977218[247] = 1.0;
   out_8423019284183977218[248] = 0.0;
   out_8423019284183977218[249] = 0.0;
   out_8423019284183977218[250] = 0.0;
   out_8423019284183977218[251] = 0.0;
   out_8423019284183977218[252] = 0.0;
   out_8423019284183977218[253] = 0.0;
   out_8423019284183977218[254] = 0.0;
   out_8423019284183977218[255] = 0.0;
   out_8423019284183977218[256] = 0.0;
   out_8423019284183977218[257] = 0.0;
   out_8423019284183977218[258] = 0.0;
   out_8423019284183977218[259] = 0.0;
   out_8423019284183977218[260] = 0.0;
   out_8423019284183977218[261] = 0.0;
   out_8423019284183977218[262] = 0.0;
   out_8423019284183977218[263] = 0.0;
   out_8423019284183977218[264] = 0.0;
   out_8423019284183977218[265] = 0.0;
   out_8423019284183977218[266] = 1.0;
   out_8423019284183977218[267] = 0.0;
   out_8423019284183977218[268] = 0.0;
   out_8423019284183977218[269] = 0.0;
   out_8423019284183977218[270] = 0.0;
   out_8423019284183977218[271] = 0.0;
   out_8423019284183977218[272] = 0.0;
   out_8423019284183977218[273] = 0.0;
   out_8423019284183977218[274] = 0.0;
   out_8423019284183977218[275] = 0.0;
   out_8423019284183977218[276] = 0.0;
   out_8423019284183977218[277] = 0.0;
   out_8423019284183977218[278] = 0.0;
   out_8423019284183977218[279] = 0.0;
   out_8423019284183977218[280] = 0.0;
   out_8423019284183977218[281] = 0.0;
   out_8423019284183977218[282] = 0.0;
   out_8423019284183977218[283] = 0.0;
   out_8423019284183977218[284] = 0.0;
   out_8423019284183977218[285] = 1.0;
   out_8423019284183977218[286] = 0.0;
   out_8423019284183977218[287] = 0.0;
   out_8423019284183977218[288] = 0.0;
   out_8423019284183977218[289] = 0.0;
   out_8423019284183977218[290] = 0.0;
   out_8423019284183977218[291] = 0.0;
   out_8423019284183977218[292] = 0.0;
   out_8423019284183977218[293] = 0.0;
   out_8423019284183977218[294] = 0.0;
   out_8423019284183977218[295] = 0.0;
   out_8423019284183977218[296] = 0.0;
   out_8423019284183977218[297] = 0.0;
   out_8423019284183977218[298] = 0.0;
   out_8423019284183977218[299] = 0.0;
   out_8423019284183977218[300] = 0.0;
   out_8423019284183977218[301] = 0.0;
   out_8423019284183977218[302] = 0.0;
   out_8423019284183977218[303] = 0.0;
   out_8423019284183977218[304] = 1.0;
   out_8423019284183977218[305] = 0.0;
   out_8423019284183977218[306] = 0.0;
   out_8423019284183977218[307] = 0.0;
   out_8423019284183977218[308] = 0.0;
   out_8423019284183977218[309] = 0.0;
   out_8423019284183977218[310] = 0.0;
   out_8423019284183977218[311] = 0.0;
   out_8423019284183977218[312] = 0.0;
   out_8423019284183977218[313] = 0.0;
   out_8423019284183977218[314] = 0.0;
   out_8423019284183977218[315] = 0.0;
   out_8423019284183977218[316] = 0.0;
   out_8423019284183977218[317] = 0.0;
   out_8423019284183977218[318] = 0.0;
   out_8423019284183977218[319] = 0.0;
   out_8423019284183977218[320] = 0.0;
   out_8423019284183977218[321] = 0.0;
   out_8423019284183977218[322] = 0.0;
   out_8423019284183977218[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8774802167795732773) {
   out_8774802167795732773[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8774802167795732773[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8774802167795732773[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8774802167795732773[3] = dt*state[12] + state[3];
   out_8774802167795732773[4] = dt*state[13] + state[4];
   out_8774802167795732773[5] = dt*state[14] + state[5];
   out_8774802167795732773[6] = state[6];
   out_8774802167795732773[7] = state[7];
   out_8774802167795732773[8] = state[8];
   out_8774802167795732773[9] = state[9];
   out_8774802167795732773[10] = state[10];
   out_8774802167795732773[11] = state[11];
   out_8774802167795732773[12] = state[12];
   out_8774802167795732773[13] = state[13];
   out_8774802167795732773[14] = state[14];
   out_8774802167795732773[15] = state[15];
   out_8774802167795732773[16] = state[16];
   out_8774802167795732773[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3614367891887631999) {
   out_3614367891887631999[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3614367891887631999[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3614367891887631999[2] = 0;
   out_3614367891887631999[3] = 0;
   out_3614367891887631999[4] = 0;
   out_3614367891887631999[5] = 0;
   out_3614367891887631999[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3614367891887631999[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3614367891887631999[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3614367891887631999[9] = 0;
   out_3614367891887631999[10] = 0;
   out_3614367891887631999[11] = 0;
   out_3614367891887631999[12] = 0;
   out_3614367891887631999[13] = 0;
   out_3614367891887631999[14] = 0;
   out_3614367891887631999[15] = 0;
   out_3614367891887631999[16] = 0;
   out_3614367891887631999[17] = 0;
   out_3614367891887631999[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3614367891887631999[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3614367891887631999[20] = 0;
   out_3614367891887631999[21] = 0;
   out_3614367891887631999[22] = 0;
   out_3614367891887631999[23] = 0;
   out_3614367891887631999[24] = 0;
   out_3614367891887631999[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3614367891887631999[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3614367891887631999[27] = 0;
   out_3614367891887631999[28] = 0;
   out_3614367891887631999[29] = 0;
   out_3614367891887631999[30] = 0;
   out_3614367891887631999[31] = 0;
   out_3614367891887631999[32] = 0;
   out_3614367891887631999[33] = 0;
   out_3614367891887631999[34] = 0;
   out_3614367891887631999[35] = 0;
   out_3614367891887631999[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3614367891887631999[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3614367891887631999[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3614367891887631999[39] = 0;
   out_3614367891887631999[40] = 0;
   out_3614367891887631999[41] = 0;
   out_3614367891887631999[42] = 0;
   out_3614367891887631999[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3614367891887631999[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3614367891887631999[45] = 0;
   out_3614367891887631999[46] = 0;
   out_3614367891887631999[47] = 0;
   out_3614367891887631999[48] = 0;
   out_3614367891887631999[49] = 0;
   out_3614367891887631999[50] = 0;
   out_3614367891887631999[51] = 0;
   out_3614367891887631999[52] = 0;
   out_3614367891887631999[53] = 0;
   out_3614367891887631999[54] = 0;
   out_3614367891887631999[55] = 0;
   out_3614367891887631999[56] = 0;
   out_3614367891887631999[57] = 1;
   out_3614367891887631999[58] = 0;
   out_3614367891887631999[59] = 0;
   out_3614367891887631999[60] = 0;
   out_3614367891887631999[61] = 0;
   out_3614367891887631999[62] = 0;
   out_3614367891887631999[63] = 0;
   out_3614367891887631999[64] = 0;
   out_3614367891887631999[65] = 0;
   out_3614367891887631999[66] = dt;
   out_3614367891887631999[67] = 0;
   out_3614367891887631999[68] = 0;
   out_3614367891887631999[69] = 0;
   out_3614367891887631999[70] = 0;
   out_3614367891887631999[71] = 0;
   out_3614367891887631999[72] = 0;
   out_3614367891887631999[73] = 0;
   out_3614367891887631999[74] = 0;
   out_3614367891887631999[75] = 0;
   out_3614367891887631999[76] = 1;
   out_3614367891887631999[77] = 0;
   out_3614367891887631999[78] = 0;
   out_3614367891887631999[79] = 0;
   out_3614367891887631999[80] = 0;
   out_3614367891887631999[81] = 0;
   out_3614367891887631999[82] = 0;
   out_3614367891887631999[83] = 0;
   out_3614367891887631999[84] = 0;
   out_3614367891887631999[85] = dt;
   out_3614367891887631999[86] = 0;
   out_3614367891887631999[87] = 0;
   out_3614367891887631999[88] = 0;
   out_3614367891887631999[89] = 0;
   out_3614367891887631999[90] = 0;
   out_3614367891887631999[91] = 0;
   out_3614367891887631999[92] = 0;
   out_3614367891887631999[93] = 0;
   out_3614367891887631999[94] = 0;
   out_3614367891887631999[95] = 1;
   out_3614367891887631999[96] = 0;
   out_3614367891887631999[97] = 0;
   out_3614367891887631999[98] = 0;
   out_3614367891887631999[99] = 0;
   out_3614367891887631999[100] = 0;
   out_3614367891887631999[101] = 0;
   out_3614367891887631999[102] = 0;
   out_3614367891887631999[103] = 0;
   out_3614367891887631999[104] = dt;
   out_3614367891887631999[105] = 0;
   out_3614367891887631999[106] = 0;
   out_3614367891887631999[107] = 0;
   out_3614367891887631999[108] = 0;
   out_3614367891887631999[109] = 0;
   out_3614367891887631999[110] = 0;
   out_3614367891887631999[111] = 0;
   out_3614367891887631999[112] = 0;
   out_3614367891887631999[113] = 0;
   out_3614367891887631999[114] = 1;
   out_3614367891887631999[115] = 0;
   out_3614367891887631999[116] = 0;
   out_3614367891887631999[117] = 0;
   out_3614367891887631999[118] = 0;
   out_3614367891887631999[119] = 0;
   out_3614367891887631999[120] = 0;
   out_3614367891887631999[121] = 0;
   out_3614367891887631999[122] = 0;
   out_3614367891887631999[123] = 0;
   out_3614367891887631999[124] = 0;
   out_3614367891887631999[125] = 0;
   out_3614367891887631999[126] = 0;
   out_3614367891887631999[127] = 0;
   out_3614367891887631999[128] = 0;
   out_3614367891887631999[129] = 0;
   out_3614367891887631999[130] = 0;
   out_3614367891887631999[131] = 0;
   out_3614367891887631999[132] = 0;
   out_3614367891887631999[133] = 1;
   out_3614367891887631999[134] = 0;
   out_3614367891887631999[135] = 0;
   out_3614367891887631999[136] = 0;
   out_3614367891887631999[137] = 0;
   out_3614367891887631999[138] = 0;
   out_3614367891887631999[139] = 0;
   out_3614367891887631999[140] = 0;
   out_3614367891887631999[141] = 0;
   out_3614367891887631999[142] = 0;
   out_3614367891887631999[143] = 0;
   out_3614367891887631999[144] = 0;
   out_3614367891887631999[145] = 0;
   out_3614367891887631999[146] = 0;
   out_3614367891887631999[147] = 0;
   out_3614367891887631999[148] = 0;
   out_3614367891887631999[149] = 0;
   out_3614367891887631999[150] = 0;
   out_3614367891887631999[151] = 0;
   out_3614367891887631999[152] = 1;
   out_3614367891887631999[153] = 0;
   out_3614367891887631999[154] = 0;
   out_3614367891887631999[155] = 0;
   out_3614367891887631999[156] = 0;
   out_3614367891887631999[157] = 0;
   out_3614367891887631999[158] = 0;
   out_3614367891887631999[159] = 0;
   out_3614367891887631999[160] = 0;
   out_3614367891887631999[161] = 0;
   out_3614367891887631999[162] = 0;
   out_3614367891887631999[163] = 0;
   out_3614367891887631999[164] = 0;
   out_3614367891887631999[165] = 0;
   out_3614367891887631999[166] = 0;
   out_3614367891887631999[167] = 0;
   out_3614367891887631999[168] = 0;
   out_3614367891887631999[169] = 0;
   out_3614367891887631999[170] = 0;
   out_3614367891887631999[171] = 1;
   out_3614367891887631999[172] = 0;
   out_3614367891887631999[173] = 0;
   out_3614367891887631999[174] = 0;
   out_3614367891887631999[175] = 0;
   out_3614367891887631999[176] = 0;
   out_3614367891887631999[177] = 0;
   out_3614367891887631999[178] = 0;
   out_3614367891887631999[179] = 0;
   out_3614367891887631999[180] = 0;
   out_3614367891887631999[181] = 0;
   out_3614367891887631999[182] = 0;
   out_3614367891887631999[183] = 0;
   out_3614367891887631999[184] = 0;
   out_3614367891887631999[185] = 0;
   out_3614367891887631999[186] = 0;
   out_3614367891887631999[187] = 0;
   out_3614367891887631999[188] = 0;
   out_3614367891887631999[189] = 0;
   out_3614367891887631999[190] = 1;
   out_3614367891887631999[191] = 0;
   out_3614367891887631999[192] = 0;
   out_3614367891887631999[193] = 0;
   out_3614367891887631999[194] = 0;
   out_3614367891887631999[195] = 0;
   out_3614367891887631999[196] = 0;
   out_3614367891887631999[197] = 0;
   out_3614367891887631999[198] = 0;
   out_3614367891887631999[199] = 0;
   out_3614367891887631999[200] = 0;
   out_3614367891887631999[201] = 0;
   out_3614367891887631999[202] = 0;
   out_3614367891887631999[203] = 0;
   out_3614367891887631999[204] = 0;
   out_3614367891887631999[205] = 0;
   out_3614367891887631999[206] = 0;
   out_3614367891887631999[207] = 0;
   out_3614367891887631999[208] = 0;
   out_3614367891887631999[209] = 1;
   out_3614367891887631999[210] = 0;
   out_3614367891887631999[211] = 0;
   out_3614367891887631999[212] = 0;
   out_3614367891887631999[213] = 0;
   out_3614367891887631999[214] = 0;
   out_3614367891887631999[215] = 0;
   out_3614367891887631999[216] = 0;
   out_3614367891887631999[217] = 0;
   out_3614367891887631999[218] = 0;
   out_3614367891887631999[219] = 0;
   out_3614367891887631999[220] = 0;
   out_3614367891887631999[221] = 0;
   out_3614367891887631999[222] = 0;
   out_3614367891887631999[223] = 0;
   out_3614367891887631999[224] = 0;
   out_3614367891887631999[225] = 0;
   out_3614367891887631999[226] = 0;
   out_3614367891887631999[227] = 0;
   out_3614367891887631999[228] = 1;
   out_3614367891887631999[229] = 0;
   out_3614367891887631999[230] = 0;
   out_3614367891887631999[231] = 0;
   out_3614367891887631999[232] = 0;
   out_3614367891887631999[233] = 0;
   out_3614367891887631999[234] = 0;
   out_3614367891887631999[235] = 0;
   out_3614367891887631999[236] = 0;
   out_3614367891887631999[237] = 0;
   out_3614367891887631999[238] = 0;
   out_3614367891887631999[239] = 0;
   out_3614367891887631999[240] = 0;
   out_3614367891887631999[241] = 0;
   out_3614367891887631999[242] = 0;
   out_3614367891887631999[243] = 0;
   out_3614367891887631999[244] = 0;
   out_3614367891887631999[245] = 0;
   out_3614367891887631999[246] = 0;
   out_3614367891887631999[247] = 1;
   out_3614367891887631999[248] = 0;
   out_3614367891887631999[249] = 0;
   out_3614367891887631999[250] = 0;
   out_3614367891887631999[251] = 0;
   out_3614367891887631999[252] = 0;
   out_3614367891887631999[253] = 0;
   out_3614367891887631999[254] = 0;
   out_3614367891887631999[255] = 0;
   out_3614367891887631999[256] = 0;
   out_3614367891887631999[257] = 0;
   out_3614367891887631999[258] = 0;
   out_3614367891887631999[259] = 0;
   out_3614367891887631999[260] = 0;
   out_3614367891887631999[261] = 0;
   out_3614367891887631999[262] = 0;
   out_3614367891887631999[263] = 0;
   out_3614367891887631999[264] = 0;
   out_3614367891887631999[265] = 0;
   out_3614367891887631999[266] = 1;
   out_3614367891887631999[267] = 0;
   out_3614367891887631999[268] = 0;
   out_3614367891887631999[269] = 0;
   out_3614367891887631999[270] = 0;
   out_3614367891887631999[271] = 0;
   out_3614367891887631999[272] = 0;
   out_3614367891887631999[273] = 0;
   out_3614367891887631999[274] = 0;
   out_3614367891887631999[275] = 0;
   out_3614367891887631999[276] = 0;
   out_3614367891887631999[277] = 0;
   out_3614367891887631999[278] = 0;
   out_3614367891887631999[279] = 0;
   out_3614367891887631999[280] = 0;
   out_3614367891887631999[281] = 0;
   out_3614367891887631999[282] = 0;
   out_3614367891887631999[283] = 0;
   out_3614367891887631999[284] = 0;
   out_3614367891887631999[285] = 1;
   out_3614367891887631999[286] = 0;
   out_3614367891887631999[287] = 0;
   out_3614367891887631999[288] = 0;
   out_3614367891887631999[289] = 0;
   out_3614367891887631999[290] = 0;
   out_3614367891887631999[291] = 0;
   out_3614367891887631999[292] = 0;
   out_3614367891887631999[293] = 0;
   out_3614367891887631999[294] = 0;
   out_3614367891887631999[295] = 0;
   out_3614367891887631999[296] = 0;
   out_3614367891887631999[297] = 0;
   out_3614367891887631999[298] = 0;
   out_3614367891887631999[299] = 0;
   out_3614367891887631999[300] = 0;
   out_3614367891887631999[301] = 0;
   out_3614367891887631999[302] = 0;
   out_3614367891887631999[303] = 0;
   out_3614367891887631999[304] = 1;
   out_3614367891887631999[305] = 0;
   out_3614367891887631999[306] = 0;
   out_3614367891887631999[307] = 0;
   out_3614367891887631999[308] = 0;
   out_3614367891887631999[309] = 0;
   out_3614367891887631999[310] = 0;
   out_3614367891887631999[311] = 0;
   out_3614367891887631999[312] = 0;
   out_3614367891887631999[313] = 0;
   out_3614367891887631999[314] = 0;
   out_3614367891887631999[315] = 0;
   out_3614367891887631999[316] = 0;
   out_3614367891887631999[317] = 0;
   out_3614367891887631999[318] = 0;
   out_3614367891887631999[319] = 0;
   out_3614367891887631999[320] = 0;
   out_3614367891887631999[321] = 0;
   out_3614367891887631999[322] = 0;
   out_3614367891887631999[323] = 1;
}
void h_4(double *state, double *unused, double *out_8386949665038764426) {
   out_8386949665038764426[0] = state[6] + state[9];
   out_8386949665038764426[1] = state[7] + state[10];
   out_8386949665038764426[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1079363123467753056) {
   out_1079363123467753056[0] = 0;
   out_1079363123467753056[1] = 0;
   out_1079363123467753056[2] = 0;
   out_1079363123467753056[3] = 0;
   out_1079363123467753056[4] = 0;
   out_1079363123467753056[5] = 0;
   out_1079363123467753056[6] = 1;
   out_1079363123467753056[7] = 0;
   out_1079363123467753056[8] = 0;
   out_1079363123467753056[9] = 1;
   out_1079363123467753056[10] = 0;
   out_1079363123467753056[11] = 0;
   out_1079363123467753056[12] = 0;
   out_1079363123467753056[13] = 0;
   out_1079363123467753056[14] = 0;
   out_1079363123467753056[15] = 0;
   out_1079363123467753056[16] = 0;
   out_1079363123467753056[17] = 0;
   out_1079363123467753056[18] = 0;
   out_1079363123467753056[19] = 0;
   out_1079363123467753056[20] = 0;
   out_1079363123467753056[21] = 0;
   out_1079363123467753056[22] = 0;
   out_1079363123467753056[23] = 0;
   out_1079363123467753056[24] = 0;
   out_1079363123467753056[25] = 1;
   out_1079363123467753056[26] = 0;
   out_1079363123467753056[27] = 0;
   out_1079363123467753056[28] = 1;
   out_1079363123467753056[29] = 0;
   out_1079363123467753056[30] = 0;
   out_1079363123467753056[31] = 0;
   out_1079363123467753056[32] = 0;
   out_1079363123467753056[33] = 0;
   out_1079363123467753056[34] = 0;
   out_1079363123467753056[35] = 0;
   out_1079363123467753056[36] = 0;
   out_1079363123467753056[37] = 0;
   out_1079363123467753056[38] = 0;
   out_1079363123467753056[39] = 0;
   out_1079363123467753056[40] = 0;
   out_1079363123467753056[41] = 0;
   out_1079363123467753056[42] = 0;
   out_1079363123467753056[43] = 0;
   out_1079363123467753056[44] = 1;
   out_1079363123467753056[45] = 0;
   out_1079363123467753056[46] = 0;
   out_1079363123467753056[47] = 1;
   out_1079363123467753056[48] = 0;
   out_1079363123467753056[49] = 0;
   out_1079363123467753056[50] = 0;
   out_1079363123467753056[51] = 0;
   out_1079363123467753056[52] = 0;
   out_1079363123467753056[53] = 0;
}
void h_10(double *state, double *unused, double *out_5677635195759492566) {
   out_5677635195759492566[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5677635195759492566[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5677635195759492566[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8542494260396100490) {
   out_8542494260396100490[0] = 0;
   out_8542494260396100490[1] = 9.8100000000000005*cos(state[1]);
   out_8542494260396100490[2] = 0;
   out_8542494260396100490[3] = 0;
   out_8542494260396100490[4] = -state[8];
   out_8542494260396100490[5] = state[7];
   out_8542494260396100490[6] = 0;
   out_8542494260396100490[7] = state[5];
   out_8542494260396100490[8] = -state[4];
   out_8542494260396100490[9] = 0;
   out_8542494260396100490[10] = 0;
   out_8542494260396100490[11] = 0;
   out_8542494260396100490[12] = 1;
   out_8542494260396100490[13] = 0;
   out_8542494260396100490[14] = 0;
   out_8542494260396100490[15] = 1;
   out_8542494260396100490[16] = 0;
   out_8542494260396100490[17] = 0;
   out_8542494260396100490[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8542494260396100490[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8542494260396100490[20] = 0;
   out_8542494260396100490[21] = state[8];
   out_8542494260396100490[22] = 0;
   out_8542494260396100490[23] = -state[6];
   out_8542494260396100490[24] = -state[5];
   out_8542494260396100490[25] = 0;
   out_8542494260396100490[26] = state[3];
   out_8542494260396100490[27] = 0;
   out_8542494260396100490[28] = 0;
   out_8542494260396100490[29] = 0;
   out_8542494260396100490[30] = 0;
   out_8542494260396100490[31] = 1;
   out_8542494260396100490[32] = 0;
   out_8542494260396100490[33] = 0;
   out_8542494260396100490[34] = 1;
   out_8542494260396100490[35] = 0;
   out_8542494260396100490[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8542494260396100490[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8542494260396100490[38] = 0;
   out_8542494260396100490[39] = -state[7];
   out_8542494260396100490[40] = state[6];
   out_8542494260396100490[41] = 0;
   out_8542494260396100490[42] = state[4];
   out_8542494260396100490[43] = -state[3];
   out_8542494260396100490[44] = 0;
   out_8542494260396100490[45] = 0;
   out_8542494260396100490[46] = 0;
   out_8542494260396100490[47] = 0;
   out_8542494260396100490[48] = 0;
   out_8542494260396100490[49] = 0;
   out_8542494260396100490[50] = 1;
   out_8542494260396100490[51] = 0;
   out_8542494260396100490[52] = 0;
   out_8542494260396100490[53] = 1;
}
void h_13(double *state, double *unused, double *out_1763029366596603639) {
   out_1763029366596603639[0] = state[3];
   out_1763029366596603639[1] = state[4];
   out_1763029366596603639[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4291636948800085857) {
   out_4291636948800085857[0] = 0;
   out_4291636948800085857[1] = 0;
   out_4291636948800085857[2] = 0;
   out_4291636948800085857[3] = 1;
   out_4291636948800085857[4] = 0;
   out_4291636948800085857[5] = 0;
   out_4291636948800085857[6] = 0;
   out_4291636948800085857[7] = 0;
   out_4291636948800085857[8] = 0;
   out_4291636948800085857[9] = 0;
   out_4291636948800085857[10] = 0;
   out_4291636948800085857[11] = 0;
   out_4291636948800085857[12] = 0;
   out_4291636948800085857[13] = 0;
   out_4291636948800085857[14] = 0;
   out_4291636948800085857[15] = 0;
   out_4291636948800085857[16] = 0;
   out_4291636948800085857[17] = 0;
   out_4291636948800085857[18] = 0;
   out_4291636948800085857[19] = 0;
   out_4291636948800085857[20] = 0;
   out_4291636948800085857[21] = 0;
   out_4291636948800085857[22] = 1;
   out_4291636948800085857[23] = 0;
   out_4291636948800085857[24] = 0;
   out_4291636948800085857[25] = 0;
   out_4291636948800085857[26] = 0;
   out_4291636948800085857[27] = 0;
   out_4291636948800085857[28] = 0;
   out_4291636948800085857[29] = 0;
   out_4291636948800085857[30] = 0;
   out_4291636948800085857[31] = 0;
   out_4291636948800085857[32] = 0;
   out_4291636948800085857[33] = 0;
   out_4291636948800085857[34] = 0;
   out_4291636948800085857[35] = 0;
   out_4291636948800085857[36] = 0;
   out_4291636948800085857[37] = 0;
   out_4291636948800085857[38] = 0;
   out_4291636948800085857[39] = 0;
   out_4291636948800085857[40] = 0;
   out_4291636948800085857[41] = 1;
   out_4291636948800085857[42] = 0;
   out_4291636948800085857[43] = 0;
   out_4291636948800085857[44] = 0;
   out_4291636948800085857[45] = 0;
   out_4291636948800085857[46] = 0;
   out_4291636948800085857[47] = 0;
   out_4291636948800085857[48] = 0;
   out_4291636948800085857[49] = 0;
   out_4291636948800085857[50] = 0;
   out_4291636948800085857[51] = 0;
   out_4291636948800085857[52] = 0;
   out_4291636948800085857[53] = 0;
}
void h_14(double *state, double *unused, double *out_7347003486305538808) {
   out_7347003486305538808[0] = state[6];
   out_7347003486305538808[1] = state[7];
   out_7347003486305538808[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2003425308827619240) {
   out_2003425308827619240[0] = 0;
   out_2003425308827619240[1] = 0;
   out_2003425308827619240[2] = 0;
   out_2003425308827619240[3] = 0;
   out_2003425308827619240[4] = 0;
   out_2003425308827619240[5] = 0;
   out_2003425308827619240[6] = 1;
   out_2003425308827619240[7] = 0;
   out_2003425308827619240[8] = 0;
   out_2003425308827619240[9] = 0;
   out_2003425308827619240[10] = 0;
   out_2003425308827619240[11] = 0;
   out_2003425308827619240[12] = 0;
   out_2003425308827619240[13] = 0;
   out_2003425308827619240[14] = 0;
   out_2003425308827619240[15] = 0;
   out_2003425308827619240[16] = 0;
   out_2003425308827619240[17] = 0;
   out_2003425308827619240[18] = 0;
   out_2003425308827619240[19] = 0;
   out_2003425308827619240[20] = 0;
   out_2003425308827619240[21] = 0;
   out_2003425308827619240[22] = 0;
   out_2003425308827619240[23] = 0;
   out_2003425308827619240[24] = 0;
   out_2003425308827619240[25] = 1;
   out_2003425308827619240[26] = 0;
   out_2003425308827619240[27] = 0;
   out_2003425308827619240[28] = 0;
   out_2003425308827619240[29] = 0;
   out_2003425308827619240[30] = 0;
   out_2003425308827619240[31] = 0;
   out_2003425308827619240[32] = 0;
   out_2003425308827619240[33] = 0;
   out_2003425308827619240[34] = 0;
   out_2003425308827619240[35] = 0;
   out_2003425308827619240[36] = 0;
   out_2003425308827619240[37] = 0;
   out_2003425308827619240[38] = 0;
   out_2003425308827619240[39] = 0;
   out_2003425308827619240[40] = 0;
   out_2003425308827619240[41] = 0;
   out_2003425308827619240[42] = 0;
   out_2003425308827619240[43] = 0;
   out_2003425308827619240[44] = 1;
   out_2003425308827619240[45] = 0;
   out_2003425308827619240[46] = 0;
   out_2003425308827619240[47] = 0;
   out_2003425308827619240[48] = 0;
   out_2003425308827619240[49] = 0;
   out_2003425308827619240[50] = 0;
   out_2003425308827619240[51] = 0;
   out_2003425308827619240[52] = 0;
   out_2003425308827619240[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_2451885553678250697) {
  err_fun(nom_x, delta_x, out_2451885553678250697);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_293399034078081338) {
  inv_err_fun(nom_x, true_x, out_293399034078081338);
}
void pose_H_mod_fun(double *state, double *out_8423019284183977218) {
  H_mod_fun(state, out_8423019284183977218);
}
void pose_f_fun(double *state, double dt, double *out_8774802167795732773) {
  f_fun(state,  dt, out_8774802167795732773);
}
void pose_F_fun(double *state, double dt, double *out_3614367891887631999) {
  F_fun(state,  dt, out_3614367891887631999);
}
void pose_h_4(double *state, double *unused, double *out_8386949665038764426) {
  h_4(state, unused, out_8386949665038764426);
}
void pose_H_4(double *state, double *unused, double *out_1079363123467753056) {
  H_4(state, unused, out_1079363123467753056);
}
void pose_h_10(double *state, double *unused, double *out_5677635195759492566) {
  h_10(state, unused, out_5677635195759492566);
}
void pose_H_10(double *state, double *unused, double *out_8542494260396100490) {
  H_10(state, unused, out_8542494260396100490);
}
void pose_h_13(double *state, double *unused, double *out_1763029366596603639) {
  h_13(state, unused, out_1763029366596603639);
}
void pose_H_13(double *state, double *unused, double *out_4291636948800085857) {
  H_13(state, unused, out_4291636948800085857);
}
void pose_h_14(double *state, double *unused, double *out_7347003486305538808) {
  h_14(state, unused, out_7347003486305538808);
}
void pose_H_14(double *state, double *unused, double *out_2003425308827619240) {
  H_14(state, unused, out_2003425308827619240);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
