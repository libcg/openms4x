/* ac_callbacks.c - A/C clutch relay, delay curve, and event-ring dispatch-table callbacks.
 * Six callbacks (0x1D296..0x1D342 in 430069) reached through the program far-pointer dispatch
 * tables. Both software versions build from this file; bits, XRAM words and calibration
 * constants remap per version via the shared tables. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"
#include "calapi.h"

extern const uint16 c_accout_dly_er; /* 430069: 0x700BA */   /* 430069: 0x700BA */
extern const uint8 c_accin_dly_5; /* 430069: 0x70ACB */   /* 430069: 0x70ACB */

/* cb_ac_delay_curve_arm (037 f37_1C7CA): with flag_ac_req/7 set, ds2_session_active clear (069: also b_FDC0_7) and accin_delay_5_timer zero,
 * x_E3A8 = the n_32 curve and flag_ac_delay_armed marks it done; otherwise ac_delay_curve_armed is cleared */
void cb_ac_delay_curve_arm(void) /* 430069: 0x1D296 */
{
    if (flag_ac_req && lv_accin && !ds2_session_active
#if SW_GEN >= 430055
        && !b_FDC0_7
#endif
        && accin_delay_5_timer == 0) {
        tab_axis_x_u8(ldpm_n_32_17, n_32);
        x_E3A8 = tab_curve_u16(ip_accin_dly_2__n);
        flag_ac_delay_armed = 1;
    } else {
        ac_delay_curve_armed = 0;  /* cleared twice in both images */
        ac_delay_curve_armed = 0;
    }
}

void cb_ac_noop_1d2d6(void) /* 430069: 0x1D2D6 */
{
}

/* Engage A/C clutch relay flags b_FDCE_9/b_FDCC_9/flag_ac_clutch_on. */
void cb_ac_relay_engage(void) /* 430069: 0x1D2D8 */
{
    b_FDCE_9 = 1;
    if (!b_FD8C_12) b_FDCC_9 = 1;
    flag_ac_clutch_on = 1;
    if (ac_load_delay_tmr < c_accout_dly_er) {
        ac_load_delay_tmr = c_accout_dly_er;
        b_FD2A_12 = 1;
    }
}

/* Release A/C clutch relay flags and reload holdoff timer accin_delay_5_timer. */
void cb_ac_relay_release(void) /* 430069: 0x1D2F8 */
{
    b_FDCE_9 = 0;
    if (!b_FD8C_12) b_FDCC_9 = 0;
    accin_delay_5_timer = c_accin_dly_5;
    flag_ac_clutch_on = 0;
}

/* Enqueue event code 0x16 into task_q_med_buf ring buffer. */
void cb_ac_event_16_enqueue(void) /* 430069: 0x1D30C */
{
    task_q_med_buf[task_q_med_wr] = 0x16;
    task_q_med_wr = (task_q_med_wr + 1) & 0x1F;
    if (task_q_med_wr == task_q_med_rd) {
        flag_task_q_med_ovf = 1;
        task_q_med_rd = (task_q_med_rd + 1) & 0x1F;
    }
}

/* Clear bit b_FD9E_14. */
void cb_clr_fd9e_14(void) /* 430069: 0x1D33E */
{
    b_FD9E_14 = 0;
}
