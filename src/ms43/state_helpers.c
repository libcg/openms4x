/* state_helpers.c - small leaf state helpers reached through the program's
 * dispatch / function-pointer tables (not by direct call). Each one sets or
 * clears a handful of RAM status bits or words, or masks a byte argument into a
 * flag word. Each routine is named after its subsystem or the status bits/words it updates. Both software versions build from this file; the bit
 * and RAM addresses a routine touches are remapped per version by the shared tables. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern uint16 vls_down_scg_diag_cnt_1; /* 430069: 0x40CD4 */
extern uint16 vls_up_ol_diag_cnt_1; /* 430069: 0x40CD6 */
extern uint16 vls_up_scg_diag_cnt_1; /* 430069: 0x40CD8 */
extern uint16 vls_down_scg_diag_cnt_2; /* 430069: 0x40E42 */
extern uint16 vls_up_ol_diag_cnt_2; /* 430069: 0x40E44 */
extern uint16 vls_up_scg_diag_cnt_2; /* 430069: 0x40E46 */
extern uint16 x_E3C6;

void cb_clear_tqi_limit_timer(void) /* 430069: 0x11714 */ { t_tqi_lim_act = 0; }
void v40135_mask_clr(uint8 a) /* 430069: 0x20008 */ { v_40135 &= (uint8)~a; }
void v40134_mask_set(uint8 a) /* 430069: 0x20012 */ { v_40134 |= a; }
void v40134_mask_clr(uint8 a) /* 430069: 0x2001A */ { v_40134 &= (uint8)~a; }
void v40132_mask_set(uint8 a) /* 430069: 0x2004A */ { v_40132 |= a; }
void v40132_mask_clr(uint8 a) /* 430069: 0x20052 */ { v_40132 &= (uint8)~a; }
void cb_clear_v40480_pair(void) /* 430069: 0x243BC */ { v_40480 = 0; v_40481 = 0; }
void isa_select_moving_i_limits(void) /* 430069: 0x32888 */ { isa_moving_timer_started = 0; isa_use_moving_i_limits = 1; }
void cb_clear_vls_down_scg_count_1(void) /* 430069: 0x37FAC */ { vls_down_scg_diag_cnt_1 = 0; }
void cb_clear_vls_down_scg_count_2(void) /* 430069: 0x37FB2 */ { vls_down_scg_diag_cnt_2 = 0; }
void cb_clear_vls_up_diag_counts_1(void) /* 430069: 0x37FB8 */ { vls_up_scg_diag_cnt_1 = 0; vls_up_ol_diag_cnt_1 = 0; }
void cb_clear_vls_up_diag_counts_2(void) /* 430069: 0x37FC2 */ { vls_up_scg_diag_cnt_2 = 0; vls_up_ol_diag_cnt_2 = 0; }
/* cb_lam_noop_37fcc..cb_lam_noop_37fd6 (037 f37_3ADC2..): six empty callbacks, reached through far task/dispatch entries (l_37FCC..l_37FD6) */
void cb_lam_noop_37fcc(void) /* 430069: 0x37FCC */ { }
void cb_lam_noop_37fce(void) /* 430069: 0x37FCE */ { }
void cb_lam_noop_37fd0(void) /* 430069: 0x37FD0 */ { }
void cb_lam_noop_37fd2(void) /* 430069: 0x37FD2 */ { }
void cb_lam_noop_37fd4(void) /* 430069: 0x37FD4 */ { }
void cb_lam_noop_37fd6(void) /* 430069: 0x37FD6 */ { }
void cb_set_lam_1_word1_bit9(void) /* 430069: 0x3AF60 */ { lam_1_bitword_1 |= 0x200; }
void cb_set_lam_2_word1_bit9(void) /* 430069: 0x3AF6A */ { lam_2_bitword_1 |= 0x200; }
void cb_set_lam_1_word1_bit8(void) /* 430069: 0x3AF74 */ { lam_1_bitword_1 |= 0x100; }
void cb_start_both_sa_diag_banks(void) /* 430069: 0x3EDA2 */ { sa_diag_phase_tmr = 0; sa_diag_b1_active = 1; sa_diag_b2_active = 1; }
void cb_clear_cat_afr_sap_both(void) /* 430069: 0x5A844 */ { lv_cat_afr_sap_1 = 0; lv_cat_afr_sap_2 = 0; }
void cb_clear_lam_slow(void) /* 430069: 0x5A84A */ { lv_lam_slow = 0; }
void cb_clr_fda8_4(void) /* 430069: 0x5AC70 */ { b_FDA8_4 = 0; }
void cb_clr_fdac_5(void) /* 430069: 0x5D668 */ { b_FDAC_5 = 0; }
void cb_clr_fd52_13_14_e3c6(void) /* 430069: 0x5D81E */ { b_FD52_13 = 0; lv_ti_ch = 0; x_E3C6 = 0; }
void cb_clr_fd52_11_e3da(void) /* 430069: 0x5DA30 */ { b_FD52_11 = 0; x_E3DA = 0; }
void cb_clr_fd52_12_e3d8(void) /* 430069: 0x5DA38 */ { b_FD52_12 = 0; x_E3D8 = 0; }

void cb_reset_mtc_ctl_1_error(void) /* 430069: 0x1227E */ { lv_mtc_ctl_1_err = 0; i_FB40 = 0; }
void cb_reset_mtc_ctl_2_error(void) /* 430069: 0x12286 */ { lv_mtc_ctl_2_err = 0; i_FB40 = 0; }
extern const uint8 c_t_tps_dif_diag; /* 430069: 0x70CCA */ /* 430069: 0x70CCA */
void cb_reset_mtc_ctl_3_error_timer(void) /* 430069: 0x1228E; 430037: 0x12100 */ { lv_mtc_ctl_3_err = 0; i_FB41 = c_t_tps_dif_diag; }
void obd_m09_cvn_count_reply(void) /* 430069: 0x164B6 */ {
#if SW_GEN >= 430055
	obd_tx_d0 = 2;
#else
	obd_tx_d0 = 1;	/* 430037 writes 1 here, 430069 writes 2 */
#endif
	obd_tx_len = 7;
}

/* obd_m09_cvn_reply (037 f37_161BE): OBD mode 9 CVN reply (INF_CVN). 430069 sends the two stored CVN words v_405A4/v_405A6
 * one per call (message counter v_40096, obd_tx_more = more to come); 430037 sends one CVN from calibration,
 * c37_70AD7.. when the b_FD26_x conditions hold, else c37_70ADB.. */
#if SW_GEN >= 430055
void obd_m09_cvn_reply(void) /* 430069: 0x164C4 */
{
    if (obd_tx_more == 0)
        v_40096 = 0;
    switch (v_40096) {
    case 0:
        obd_tx_d0 = v_40096 + 1;
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = v_405A4 >> 8;
        obd_tx_d4 = (uint8)v_405A4;
        obd_tx_more = 1;
        v_40096++;
        break;
    case 1:
        obd_tx_d0 = v_40096 + 1;
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = v_405A6 >> 8;
        obd_tx_d4 = (uint8)v_405A6;
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}
#else
extern const uint8 c37_70AD7, c37_70AD8, c37_70AD9, c37_70ADA, c37_70ADB, c37_70ADC, c37_70ADD, c37_70ADE;
void obd_m09_cvn_reply(void) /* 430069: 0x164C4 */
{
    obd_tx_d0 = 1;
    if (b_FD26_2 && b_FD26_4 && b_FD26_3) {
        if (b_FD26_5 || b_FD26_7 || b_FD26_6) {
            obd_tx_d1 = c37_70AD7;
            obd_tx_d2 = c37_70AD8;
            obd_tx_d3 = c37_70AD9;
            obd_tx_d4 = c37_70ADA;
        } else {
            obd_tx_d1 = c37_70ADB;
            obd_tx_d2 = c37_70ADC;
            obd_tx_d3 = c37_70ADD;
            obd_tx_d4 = c37_70ADE;
        }
    } else {
        obd_tx_d1 = c37_70ADB;
        obd_tx_d2 = c37_70ADC;
        obd_tx_d3 = c37_70ADD;
        obd_tx_d4 = c37_70ADE;
    }
    obd_tx_len = 11;
}
#endif
void cb_clr_fd14_347_fb51(void) /* 430069: 0x19A7A */ { lv_tps_ad_diag_cur_off = 0; lv_n_lim_tps_ad = 0; b_FD14_7 = 0; tps_ad_bol_cnt = 0; }


#if SW_GEN >= 430066
/* 430069-only: the 430037 layout has no object at these addresses and the
 * compiled bytes occur nowhere in the 037 image, so these routines exist only
 * in the 430069 (Z3 EU4) program. Placed in that build alone. */

void cb_clear_tia_plaus_flag(void) /* 430069: 0x426CA */ { flt_tia_plaus = 0; }
void cb_clear_tco_model_ok(void) /* 430069: 0x42748 */ { flt_tco_model_ok = 0; }
void cb_clr_fd4a_12(void) /* 430069: 0x4274C */ { b_FD4A_12 = 0; }
#endif
#if SW_GEN >= 430055
void can_clear_steering_angle(void) /* 430069: 0x562D0 */ { ang_pste = 0; }
void isa_shutdown_enter_state_1(void) /* 430069: 0x31A30 */ { isa_shutdown_state = 1; }
void isa_shutdown_enter_state_6(void) /* 430069: 0x31C7E */ { isa_shutdown_state = 6; }
#endif

/* Twins found through their slot in the seg6.ds task table (the 430037 bytes differ only by the bit layout, so an
 * instruction-sequence search did not find them); cb_clr_fd2a12_fd4612 also clears b37_FD28_9 in 430037 */
void cb_clr_fd12_9(void) /* 430069: 0x19892, 430037: 0x18EFE */ { b_FD12_9 = 0; }
void anti_jerk_end_trigger_delay(void) /* 430069: 0x1D960, 430037: 0x1CDD8 */ { aj_trigger_delay_active = 0; }
void anti_jerk_end_ignition_delay(void) /* 430069: 0x1D964, 430037: 0x1CDDC */ { aj_ignition_delay_active = 0; }
void cb_clr_fd34_13(void) /* 430069: 0x31924, 430037: 0x34C06 */ { b_FD34_13 = 0; }
void cb_set_fd44_6(void) /* 430069: 0x3D6AC, 430037: 0x3F2BE */ { b_FD44_6 = 1; }
/* fmon_flt097_reset_hook / fmon_flt116_reset_hook: the hooks of fault-definition records 97 / 116 (430037 records 95 / 114, same fault codes) */
void fmon_flt097_reset_hook(void) /* 430069: 0x24436, 430037: 0x24968 */ { v_4016E = 0; }
void fmon_flt116_reset_hook(void) /* 430069: 0x3BED4, 430037: 0x3E0FA */ { sum_hfm = 0; sum_hfm_diag = 0; }
void cb_clr_fd2a12_fd4612(void) /* 430069: 0x57EB2, 430037: 0x2BAB0 */
{
    b_FD2A_12 = 0;
#if SW_GEN < 430055
    b37_FD28_9 = 0;
#endif
    lv_state_rr = 0;
}
/* can_reset_wheel_and_asr_msr_plausibility / can_clear_esp_control_plausibility: called from can_rx_service_poll (037 f37_1D336) at the same sites as 037 1E5A0 / 1E5B0 */
void can_reset_wheel_and_asr_msr_plausibility(void) /* 430069: 0x56262, 430037: 0x1E5A0 */ { lv_plaus_asr = 0; lv_plaus_msr = 0; lv_plaus_asr_ctl = 0; lv_err_wheel = 1; b_FD24_0 = 0; wheel = 0; }
void can_clear_esp_control_plausibility(void) /* 430069: 0x56272, 430037: 0x1E5B0 */ { lv_plaus_esp_ctl = 0; }

/* cb_req_flags_delay_collect (037 f37_2BA7E): delay counter mis_nr_puc; on expiry collects the request bytes into cyl_fuel_cut_mask */
extern uint8 mis_nr_puc; /* 430069: 0x401A0 */
void cb_req_flags_delay_collect(void) /* 430069: 0x57E78 */
{
    if (mis_nr_puc == 0) {
        fcut_req_knock = 0;
#if SW_GEN >= 430055
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun;
#endif
        mis_nr_off_iv = 0;
    } else
        mis_nr_puc--;
}
