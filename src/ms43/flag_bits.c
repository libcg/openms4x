/* flag_bits.c - single-bit status setters and clearers.
 *
 * Each routine sets or clears one RAM status bit and returns. They are leaf
 * callbacks reached through the program's function-pointer / dispatch tables,
 * not by direct call, which is why they are small and standalone. Each routine is named after the status bit it sets or clears (430069 bit name). Both software versions build from this file; the bit a given
 * routine touches is remapped per version by the shared bit table. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

void flag_clr_fd0e_12(void) /* 430069: 0x13860 */ { b_FD0E_12 = 0; }
void flag_clr_fd1a_2(void) /* 430069: 0x1D95C */ { b_FD1A_2 = 0; }
void flag_set_fd96_3(void) /* 430069: 0x1F5DA */ { cp_diag_step_req = 1; }
void flag_clr_fd26_10(void) /* 430069: 0x240B2 */ { b_FD26_10 = 0; }
void flag_clr_fd32_14(void) /* 430069: 0x2D638 */ { b_FD32_14 = 0; }
void flag_clr_fd36_10(void) /* 430069: 0x32884 */ { b_FD36_10 = 0; }
void flag_set_fd3a_1(void) /* 430069: 0x34BA2 */ { b_FD3A_1 = 1; }
void flag_set_fd3a_2(void) /* 430069: 0x34BA6 */ { b_FD3A_2 = 1; }
void flag_set_fd3c_13(void) /* 430069: 0x395A0 */ { b_FD3C_13 = 1; }
void flag_set_fd4a_14(void) /* 430069: 0x433D4 */ { b_FD4A_14 = 1; }
void flag_set_fd4a_15(void) /* 430069: 0x43D56 */ { b_FD4A_15 = 1; }
void flag_set_fd4e_0(void) /* 430069: 0x45C36 */ { b_FD4E_0 = 1; }
void flag_set_fd3e_15(void) /* 430069: 0x5ADE6 */ { b_FD3E_15 = 1; }
void flag_clr_fd52_14(void) /* 430069: 0x5D828 */ { b_FD52_14 = 0; }
void flag_clr_fd52_10(void) /* 430069: 0x5D976 */ { b_FD52_10 = 0; }
void flag_set_fd52_11(void) /* 430069: 0x5DA40 */ { b_FD52_11 = 1; }

#if SW_VERSION == 430037
extern bit b_FD38_9;
void f37_35A7A(void) { b_FD38_9 = 0; }
#endif
