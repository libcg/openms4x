/* init_copy.c - leaf init/reset routines reached through the dispatch tables:
 * clear RAM status bits/words and copy a few calibration bytes or words into RAM
 * working locations. Addresses keep their names where the purpose is not otherwise
 * evidenced. Both programs build from this file; per-version symbol addresses come
 * from the shared version map. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern const uint8 c_abc_max_pvs_h_r_1; /* 430069: 0x70A9E */
extern const uint8 c_abc_max_pvs_h_r_2; /* 430069: 0x70A9F */
extern const uint8 c_obd_diag_state; /* 430069: 0x70C37 */
extern const uint8 c_t_is_pvs_err; /* 430069: 0x70C9B */
extern const uint8 c_t_isapwm_off; /* 430069: 0x70C9C */
extern uint8 v_401F0;
extern uint16 x_E3E6;

void init_sa_bank1_defaults(void) /* 430069: 0x13808 */ { lv_pvs_err_pred = 0; lv_pvs_err = 0; b_FD0E_7 = 0; lv_pvs_err_1 = 0; b_FD10_9 = 0; b_FD10_4 = 0; lv_pvs_srcl_1 = 0; i_FB44 = c_t_is_pvs_err; b_FD0E_3 = 0; lv_pvs_h_r_1 = 0; v_4008E = c_abc_max_pvs_h_r_1; v_4008F = c_abc_max_pvs_h_r_2; }
void init_sa_bank2_defaults(void) /* 430069: 0x13834 */ { lv_pvs_err_pred = 0; lv_pvs_err = 0; b_FD0E_7 = 0; lv_pvs_err_2 = 0; b_FD10_10 = 0; b_FD10_5 = 0; lv_pvs_srcl_2 = 0; i_FB45 = c_t_is_pvs_err; b_FD0E_4 = 0; lv_pvs_h_r_2 = 0; v_4008E = c_abc_max_pvs_h_r_1; v_4008F = c_abc_max_pvs_h_r_2; }
void init_sa_xe3e6_latch(void) /* 430069: 0x3EF80 */ { sa_diag_latch_set = 1; x_E3E6 = v_4114C; }
void init_obd_xe605_default(void) /* 430069: 0x15184 */ { obd_tx_d0 = c_obd_diag_state; obd_tx_len = 7; }

#if SW_GEN >= 430055
/* no counterpart in 430037: no counterpart object in the 037 layout (NoCounterpart). */
void isa_shutdown_init(void) /* 430069: 0x31C42 */ { isa_shutdown_timer = c_t_isapwm_off; isa_shutdown_state = 0x3; }
void init_xe1ae_can_defaults(void) /* 430069: 0x5613A */ { can_rx_egs_status = 0; can_rx_asc_mode = 0; t_state_amt_1_diag = 0; t_state_amt_2_diag = 0; t_state_amt_3_diag = 0; state_amt_old = 0; t_tqi_amt_diag = 0; lv_eng_stop = 0; x_E1BA = c_t_iga_amt; amt_diag_counter_timer = c_t_max_ctr_amt_diag; b_FD20_11 = 0; i_FB64 = 0; i_FB65 = 0; i_FB66 = 0; }
#endif
