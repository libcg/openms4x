/* bit_leaves.c - a contiguous cluster of tiny dispatch-table callbacks at
 * 0x13864..0x13876 (between the single-bit helper flag_clr_fd0e_12 in flag_bits.c and
 * the jump-table dispatcher sa_diag_flow_fsm). Each clears one or two RAM status bits,
 * or is an empty no-op slot reached through the program's function-pointer
 * tables. Their purpose is not identified from the surrounding code, so each
 * keeps its address name. Both software versions build from this file; the bit
 * a routine touches is remapped per version by the shared bit table. */
#include "ms43.h"
#include "globals.h"

void cb_clr_fd0e_13(void) /* 430069: 0x13864 */ { b_FD0E_13 = 0; }
void cb_clr_fd10_8_fd0e_15(void) /* 430069: 0x13868 */ { b_FD10_8 = 0; b_FD0E_15 = 0; }
void cb_noop_1386e(void) /* 430069: 0x1386E */ { }
void cb_noop_13870(void) /* 430069: 0x13870 */ { }
void cb_clr_fd10_14(void) /* 430069: 0x13872 */ { b_FD10_14 = 0; }

#if SW_VERSION == 430069
extern bit b_FD38_9;
void cb_clr_fd38_9(void) /* 430069: 0x328BA */ { b_FD38_9 = 0; }
#endif

extern uint16 v_40DD8;
void cb_set_v40dd8_b8(void) /* 430069: 0x3AF7E */ { v_40DD8 |= 0x0100; }
