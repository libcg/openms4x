/* bit_leaves.c - a contiguous cluster of tiny dispatch-table callbacks at
 * 0x13864..0x13876 (between the single-bit helper flag_clear_v_ref_1_error in flag_bits.c and
 * the jump-table dispatcher sa_diag_flow_fsm). Each clears one or two RAM status bits,
 * or is an empty no-op slot reached through the program's function-pointer
 * tables. Their purpose is not identified from the surrounding code, so each
 * keeps its address name. Both software versions build from this file; the bit
 * a routine touches is remapped per version by the shared bit table. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

void cb_clear_v_ref_2_error(void) /* 430069: 0x13864 */ { lv_err_v_ref_2 = 0; }
void cb_clr_fd10_8_fd0e_15(void) /* 430069: 0x13868 */ { b_FD10_8 = 0; lv_pvs_ratio_err = 0; }
void cb_noop_1386e(void) /* 430069: 0x1386E */ { }
void cb_noop_13870(void) /* 430069: 0x13870 */ { }
void cb_clear_sa_diag_start(void) /* 430069: 0x13872 */ { lv_sa_t_diag_start = 0; }

#if SW_GEN >= 430055
void idle_end_ch_2_lift(void) /* 430069: 0x328BA */ { idle_ch_2_enabled = 0; }
#endif

void cb_set_lam_2_word1_bit8(void) /* 430069: 0x3AF7E */ { lam_2_bitword_1 |= 0x0100; }
