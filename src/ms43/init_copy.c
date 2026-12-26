/* init_copy.c - leaf init/reset routines reached through the dispatch tables:
 * clear RAM status bits/words and copy a few calibration bytes or words into RAM
 * working locations. Addresses keep their names where the purpose is not otherwise
 * evidenced. Both programs build from this file; per-version symbol addresses come
 * from the shared version map. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern const uint8 c_70A9E, c_70A9F, c_70C37, c_70C9B, c_70C9C;
extern uint8 v_401F0;
extern uint16 x_E3E6;

void init_sa_bank1_defaults(void) /* 430069: 0x13808 */ { lv_pvs_err_pred = 0; lv_pvs_err = 0; b_FD0E_7 = 0; lv_pvs_err_1 = 0; b_FD10_9 = 0; b_FD10_4 = 0; lv_pvs_srcl_1 = 0; i_FB44 = c_70C9B; b_FD0E_3 = 0; lv_pvs_h_r_1 = 0; v_4008E = c_70A9E; v_4008F = c_70A9F; }
void init_sa_bank2_defaults(void) /* 430069: 0x13834 */ { lv_pvs_err_pred = 0; lv_pvs_err = 0; b_FD0E_7 = 0; lv_pvs_err_2 = 0; b_FD10_10 = 0; b_FD10_5 = 0; lv_pvs_srcl_2 = 0; i_FB45 = c_70C9B; b_FD0E_4 = 0; lv_pvs_h_r_2 = 0; v_4008E = c_70A9E; v_4008F = c_70A9F; }
void init_sa_xe3e6_latch(void) /* 430069: 0x3EF80 */ { sa_diag_latch_set = 1; x_E3E6 = v_4114C; }
void init_obd_xe605_default(void) /* 430069: 0x15184 */ { obd_tx_d0 = c_70C37; obd_tx_len = 7; }

#if SW_GEN >= 430055
/* no counterpart in 430037: no counterpart object in the 037 layout (NoCounterpart). */
void init_v401f0_defaults(void) /* 430069: 0x31C42 */ { v_401F0 = c_70C9C; v_401F1 = 0x3; }
void init_xe1ae_can_defaults(void) /* 430069: 0x5613A */ { can_rx_egs_status = 0; can_rx_asc_mode = 0; t_state_amt_1_diag = 0; t_state_amt_2_diag = 0; t_state_amt_3_diag = 0; state_amt_old = 0; t_tqi_amt_diag = 0; lv_eng_stop = 0; x_E1BA = c_708BE; x_E1B8 = c_708CC; b_FD20_11 = 0; i_FB64 = 0; i_FB65 = 0; i_FB66 = 0; }
#endif
