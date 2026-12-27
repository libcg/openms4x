/* idle.c - idle speed control: ISA valve, adaptation, A/C and load corrections */
#include "ms43.h"
#include "calapi.h"
#include "fmemrec.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

inline bit nzb(uint8 x) { return x != 0; }

extern const sint16 c_isapwm_i_max;        /* 430069: 0x70E54 */
extern const sint16 c_isapwm_i_min;        /* 430069: 0x70E58 */
extern const uint16 c_acr_diag_vs_fil_max; /* 430069: 0x700C4 */
extern const uint16 c_isapwm_pste_add_max; /* 430069: 0x706E4 */
extern const uint16 c_t_es_heat;           /* 430069: 0x708B4 */
extern const uint8 c_accin_dly_1;            /* 430069: 0x70AC8 */
extern const uint8 c_accin_dly_1_lock_fl;    /* 430069: 0x70AC9 */
extern const uint8 c_acr_diag_ivvt_n_max;    /* 430069: 0x70ADD */
extern const uint8 c_acr_diag_ivvt_n_min;    /* 430069: 0x70ADE */
extern const uint8 c_acr_diag_ivvt_toil_max; /* 430069: 0x70AEF */
extern const uint8 c_acr_diag_ivvt_toil_min; /* 430069: 0x70AF0 */
extern const uint8 c_acr_diag_n_max;         /* 430069: 0x70AF3 */
extern const uint8 c_crlc_ad_is;             /* 430069: 0x70B2D */
extern const uint8 c_iga_pste_add_min;       /* 430069: 0x70BA4 */
extern const uint8 c_isapwm_lgrd;            /* 430069: 0x70BAF */
extern const uint8 c_tco_n_sp_add_heat;      /* 430069: 0x70D0F */
extern const uint8 c_tco_n_sp_add_heat_hys;  /* 430069: 0x70D10 */
extern const uint8 c_tia_n_sp_add_heat;      /* 430069: 0x70D49 */
extern const uint8 c_tia_n_sp_add_heat_hys;  /* 430069: 0x70D4A */
extern const uint8 c_vs_max_accin;           /* 430069: 0x70DCE */
extern sint16 v_s16_40856, v_s16_40884;
extern uint16 isapwm_ad_cor_is; /* 430069: 0x40884 */
extern uint8 tia;
extern uint8 v_40F66[], v_40F7E[], v_40FA6[], v_40FBE[];

extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);
extern uint8 add_u8_sat(uint16 a, uint16 b);

/* 0x1C8B8 */
/* Return true when ACR state ecu_sys_state is 0 or 5. */
bit idle_acr_state_0_or_5(void) /* 430069: 0x1C8B8 */
{
    return ecu_sys_state == 0 || ecu_sys_state == 5;
}

/* Return true when engine speed n_32 is below c_acr_diag_n_max. */
bit idle_acr_rpm_below_max(void) /* 430069: 0x1C8CE */
{
    return n_32 < c_acr_diag_n_max;
}

/* Return true when n_32 < c_acr_diag_n_max and vehicle speed vs == 0. */
bit idle_acr_rpm_and_stopped(void) /* 430069: 0x1C8E0 */
{
    return n_32 < c_acr_diag_n_max && vs == 0;
}

/* Return true when in idle state, n_32 < c_acr_diag_n_max, and vs == 0. */
bit idle_acr_idle_stopped(void) /* 430069: 0x1C97A */
{
    return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max && vs == 0;
}

bit acr_cond_vs_fil(void) /* 430069: 0x1C99C; name inferred */
{
    return (ecu_sys_state == 0 || ecu_sys_state == 5) && vs == 0 && vs_filt_u16 < c_acr_diag_vs_fil_max && !flag_clutch_pressed;
}

/* Decrement v_406E6 and return true while n_32 < c_acr_diag_n_max and timer > 0. */
bit idle_acr_rpm_timer_dec(void) /* 430069: 0x1C9C8 */
{
    if (n_32 < c_acr_diag_n_max && v_406E6 > 0) {
        v_406E6 = v_406E6 - 1;
        return 1;
    }
    v_406E6 = 0;
    return 0;
}

/* Decrement v_406E4 and return true while ACR state is 0/5, vs == 0, and timer > 0. */
bit idle_acr_stopped_timer_dec(void) /* 430069: 0x1C9EC */
{
    if ((ecu_sys_state == 0 || ecu_sys_state == 5) && vs == 0 && v_406E4 > 0) {
        v_406E4 = v_406E4 - 1;
        return 1;
    }
    v_406E4 = 0;
    return 0;
}

/* Check full ACR idle diagnostic enable conditions. */
bit idle_acr_diag_cond_check(void) /* 430069: 0x1CA16 */
{
#if SW_GEN >= 430055   /* no cfg_trans_smg variant in 430037 */
    if (cfg_trans_smg)
        return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max && vs == 0 &&
               !(flag_brake_sw || flag_brake_test_sw) && (can_rx_gear_sel == 0 || can_rx_gear_sel == 8);
#endif
    return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max && vs == 0 &&
           !flag_clutch_pressed && (can_rx_gear_sel == 0 ||
#if SW_GEN < 430055   /* 430037 also accepts state 6 */
                         can_rx_gear_sel == 6 ||
#endif
                         can_rx_gear_sel == 8);
}

/* Decrement v_406E8 and return true while ACR state is 0/5, lv_ena_leak_dmtl is set, and timer > 0. */
bit idle_acr_flag_timer_dec(void) /* 430069: 0x1CA8A */
{
    if ((ecu_sys_state == 0 || ecu_sys_state == 5) && lv_ena_leak_dmtl && v_406E8 > 0) {
        v_406E8 = v_406E8 - 1;
        return 1;
    }
    v_406E8 = 0;
    return 0;
}

bit acr_cond_ivvt(void) /* 430069: 0x1CAB2; name inferred */
{
    return !(n_32 < c_acr_diag_ivvt_n_min || n_32 > c_acr_diag_ivvt_n_max || toil < c_acr_diag_ivvt_toil_min || toil > c_acr_diag_ivvt_toil_max) &&
           lv_ivvt_act && vs == 0;
}

/* Return true when n_32 < c_acr_diag_n_max, p[3] == 5, and (*q & 0x0004). */
bit idle_acr_slot_bit2_check(uint8 *p, uint16 *q) /* 430069: 0x1CAEE */
{
    return n_32 < c_acr_diag_n_max && p[3] == 5 && (*q & 0x0004);
}

/* Return true when n_32 < c_acr_diag_n_max, p[3] == 5, and (*q & 0x0008). */
bit idle_acr_slot_bit3_check(uint8 *p, uint16 *q) /* 430069: 0x1CB0E */
{
    return n_32 < c_acr_diag_n_max && p[3] == 5 && (*q & 0x0008);
}

/* acr_test_dispatch: the pending-request dispatcher (one block per request bit) */
/* far calibration objects read when b_FD90_2 is served (axis set by tab_axis_x_u16/tab_axis_x_u8, curve read by tab_curve_u16) */
void acr_test_dispatch(void) /* 430069: 0x1CB2E; name inferred */
{
    if (i_FD8C != 0 || i_FD8E != 0 || i_FD90 != 0) {
        flag_acr_abort |= !flag_igk_on;
#if SW_GEN < 430055
        b37_FD1A_3 = 1;
#endif
        isa_fast_update_rpm_limit = 0x0DAC;
        if (b_FD8C_0 && (flag_acr_abort || !idle_acr_rpm_timer_dec())) {
            b_FD8C_0 = 0;
            v_406E6 = 0;
            b_FDCC_12 = !nzb((uint8)((uint8)sa_pump_relay_cmd ^ 1));
        }
        if (b_FD8C_1 && (flag_acr_abort || !idle_acr_idle_stopped())) {
            b_FD8C_1 = 0;
            fcut_req_ds2_acr = 0;
#if SW_GEN >= 430055
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
        }
        if (b_FD8C_2 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_2 = 0;
            v_4017F = 0;
        }
        if (flag_ds2_relay_ovr && (flag_acr_abort || !idle_acr_stopped_timer_dec())) {
            flag_ds2_relay_ovr = 0;
            v_406E4 = 0;
            flag_afterrun_out = !nzb((uint8)((uint8)flag_afterrun_req ^ 1));
        }
        if (ds2_act_dmtl_pump_ovr && (flag_acr_abort || !idle_acr_flag_timer_dec())) {
            ds2_act_dmtl_pump_ovr = 0;
            b_FD28_7 = 0;
            v_406E8 = 0;
        }
        if (ds2_act_dmtl_valve_ovr && (flag_acr_abort || !idle_acr_state_0_or_5())) {
            ds2_act_dmtl_valve_ovr = 0;
            b_FD28_8 = 0;
        }
        if (vim_diag_override && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            vim_diag_override = 0;
            vim_output_cmd = !nzb((uint8)((uint8)lv_vim ^ 1));
        }
        if (b_FD8C_7 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_7 = 0;
            b_FDCC_6 = !nzb((uint8)((uint8)lv_im_ef ^ 1));
        }
        if (b_FD90_3 && (flag_acr_abort || !idle_acr_state_0_or_5())) {
            b_FD90_3 = 0;
            b_FDCC_4 = !nzb((uint8)((uint8)lv_hdmtl_on ^ 1));
        }
        if (b_FD8C_8 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_8 = 0;
            IDLE_ECFPWM_A = 0;
            IDLE_ECFPWM_B = 0;
            _bfld(CCM4_FF22, CCM_CH2, 0);
            e_F164_6 = 0;
            P8_FFD4_2 = 1;
            b_FD24_10 = 0;
        }
        if (idle_speed_diag_override && (flag_acr_abort || !idle_acr_diag_cond_check())) {
            idle_speed_diag_override = 0;
            n_sp_is_diag = 0;
        }
        if (b_FD8C_10 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_10 = 0;
            b_FD1C_11 = 0;
        }
        if (b_FD8C_11 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_11 = 0;
            v_400D7 = 0;
            b_FD1E_4 = 0;
        }
        if (b_FD8C_12 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_12 = 0;
            b_FDCC_9 = !nzb((uint8)((uint8)b_FDCE_9 ^ 1));
        }
        if (b_FD8C_13 && (flag_acr_abort || !acr_cond_vs_fil())) {
            b_FD8C_13 = 0;
            v_406E2 = 0;
        }
        if (b_FD8C_14 && (flag_acr_abort || !idle_acr_slot_bit2_check(v_40F66, v_u8_arr_40C6A))) {
            b_FD8C_14 = 0;
            v_40F66[1] = 0;
        }
        if (b_FD8C_15 && (flag_acr_abort || !idle_acr_slot_bit2_check(v_40F7E, v_u8_arr_40DD8))) {
            b_FD8C_15 = 0;
            v_40F7E[1] = 0;
        }
        if (b_FD8E_0 && (flag_acr_abort || !idle_acr_slot_bit3_check(v_40FA6, v_u8_arr_40C6A))) {
            b_FD8E_0 = 0;
            v_40FA6[1] = 0;
        }
        if (b_FD8E_1 && (flag_acr_abort || !idle_acr_slot_bit3_check(v_40FBE, v_u8_arr_40DD8))) {
            b_FD8E_1 = 0;
            v_40FBE[1] = 0;
        }
        if (b_FD8E_2 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_2 = 0;
            BANK_A(0).m_40A83 = 0;
            b_FDA2_13 = 0;
            BANK_A(0).m_40A7B = 0;
        }
        if (b_FD8E_3 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_3 = 0;
            BANK_A(1).m_40A83 = 0;
            b_FDA4_13 = 0;
            BANK_A(1).m_40A7B = 0;
        }
        if (b_FD8E_4 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_4 = 0;
            BANK_A(0).m_40A84 = 0;
            b_FDA2_15 = 0;
            b_FDA2_14 = 0;
        }
        if (b_FD8E_5 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_5 = 0;
            BANK_A(1).m_40A84 = 0;
            b_FDA4_15 = 0;
            b_FDA4_14 = 0;
        }
        if (b_FD8E_6 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_6 = 0;
        }
        if (b_FD8E_7 && (flag_acr_abort || !acr_cond_ivvt())) {
            b_FD8E_7 = 0;
        }
        if (b_FD8E_8 && (flag_acr_abort || !idle_acr_rpm_and_stopped())) {
            b_FD8E_8 = 0;
        }
        if (b_FD8E_9 && (flag_acr_abort || !idle_acr_rpm_and_stopped())) {
            b_FD8E_9 = 0;
        }
        if (ds2_act_inj1_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj1_cut = 0;
                hw_ign_capcom_ch_off(0);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D0--;
                if (v_400D0 == 0) {
                    v_400D0 = v_400CA;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(0, v_406D6);
                }
            }
        }
        if (ds2_act_inj2_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj2_cut = 0;
                hw_ign_capcom_ch_off(1);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D1--;
                if (v_400D1 == 0) {
                    v_400D1 = v_400CB;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(1, v_406D8);
                }
            }
        }
        if (ds2_act_inj3_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj3_cut = 0;
                hw_ign_capcom_ch_off(2);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D2--;
                if (v_400D2 == 0) {
                    v_400D2 = v_400CC;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(2, v_406DA);
                }
            }
        }
        if (ds2_act_inj4_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj4_cut = 0;
                hw_ign_capcom_ch_off(3);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D3--;
                if (v_400D3 == 0) {
                    v_400D3 = v_400CD;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(3, v_406DC);
                }
            }
        }
        if (ds2_act_inj5_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj5_cut = 0;
                hw_ign_capcom_ch_off(4);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D4--;
                if (v_400D4 == 0) {
                    v_400D4 = v_400CE;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(4, v_406DE);
                }
            }
        }
        if (ds2_act_inj6_cut) {
            if (flag_acr_abort || !idle_acr_state_0_or_5()) {
                ds2_act_inj6_cut = 0;
                hw_ign_capcom_ch_off(5);
                if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                    ecu_diag_mode_flags |= 4;
                else
                    ecu_diag_mode_flags &= ~4;
            } else {
                v_400D5--;
                if (v_400D5 == 0) {
                    v_400D5 = v_400CF;
                    if (ecu_sys_state == 5)
                        hw_ign_capcom_ch_arm(5, v_406E0);
                }
            }
        }
        if (b_FD90_0 && (flag_acr_abort || !acr_cond_vs_fil())) {
            b_FD90_0 = 0;
            v_400D6 = 0;
        }
        if (ds2_act_sa_valve_ovr && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            ds2_act_sa_valve_ovr = 0;
            sa_valve_out = !nzb((uint8)((uint8)sa_valve_cmd ^ 1));
        }
        if (b_FD90_2 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD90_2 = 0;
            ds2_act_cp_pwm_ovr = 0;
            dmtl_cp_pwm_cmd = cppwm >> 4;
            tab_axis_x_u16(ldp_cppwm__cppwm_cps, cppwm);
            cppwm_cps = tab_curve_u16(ip_cppwm_cps__cppwm);
            tab_axis_x_u8(ldpm_vb_1, vb);
            cppwm_cps = add_u16_s16_sat(cppwm_cps, tab_curve_u16(ip_cps_vb_add__vb) - 0x0800);
            if (cppwm_cps > 0x0FD6)
                cppwm_cps = 0x0FD6;
            if (cppwm_cps < 0x0028 || !flag_igk_on)
                cppwm_cps = 0x0028;
            x_E638 = (uint32)(cppwm_cps << 4) * 0x493E >> 16;
        }
    } else
        isa_fast_update_rpm_limit = 0x09C4;
    if (!b_FD90_0 && !idle_speed_diag_override && !b_FD8C_13)
        lv_req_shiftlock = 0;
    flag_acr_abort = 0;
}

/* idle_ac_clutch_delay_update (037 0x1C6E8): with cfg_can_egs_present and none of opst_stop, opst_start, ds2_session_active: while flag_ac_req, lv_accin hold,
   b_FD4A_7 and accin_delay_5_timer are clear (430069: and b_FDC0_7) and ac_delay_curve_armed is clear, load x_E3A8 from a curve over n_32
   on the first pass (flag_ac_delay_armed, flag_ac_clutch_on both clear; x_E3AA = 0 when only flag_ac_clutch_on is set) and set flag_ac_delay_armed;
   otherwise load x_E3AA from the second curve when flag_ac_delay_armed and flag_ac_clutch_on are set (else x_E3A8 = 0), clear
   flag_ac_delay_armed and, once x_E3CC is 0, ac_delay_curve_armed. ac_delay_curve_armed is tested and cleared twice in both programs. */
/* Update A/C clutch engagement delay timers when idle conditions permit. */
void idle_ac_clutch_delay_update(void) /* 430069: 0x1D1B0 */
{
    if (cfg_can_egs_present && !opst_stop && !opst_start && !ds2_session_active) {
#if SW_GEN >= 430055
        if (flag_ac_req && lv_accin && !b_FD4A_7 && accin_delay_5_timer == 0 && !b_FDC0_7) {
#else
        if (flag_ac_req && lv_accin && !b_FD4A_7 && accin_delay_5_timer == 0) {
#endif
            if (ac_delay_curve_armed || ac_delay_curve_armed)
                return;
            if (!flag_ac_delay_armed && !flag_ac_clutch_on) {
                tab_axis_x_u8(ldpm_n_32_17, n_32);
                x_E3A8 = tab_curve_u16(ip_accin_dly_2__n);
            } else if (!flag_ac_delay_armed && flag_ac_clutch_on)
                x_E3AA = 0;
            flag_ac_delay_armed = 1;
        } else {
            if (flag_ac_delay_armed && flag_ac_clutch_on) {
                tab_axis_x_u8(ldpm_n_32_17, n_32);
                x_E3AA = tab_curve_u16(ip_accin_dly_3__n);
            } else
                x_E3A8 = 0;
            flag_ac_delay_armed = 0;
            if (x_E3CC == 0) {
                ac_delay_curve_armed = 0;
                ac_delay_curve_armed = 0;
            }
        }
    }
}

void ac_delay(void) /* 430069: 0x1D254; name inferred */
{
    if (vs < c_vs_max_accin && !b_FD9E_14) {
        if (lv_accin) {
            b_FDCE_9 = 0;
            if (!b_FD8C_12)
                b_FDCC_9 = 0;
            flag_ac_clutch_on = 0;
            x_E3AA = 0;
            x_E3A8 = 0;
            flag_ac_delay_armed = 0;
        }
        ac_delay_curve_armed = 1;
        x_E3CC = c_accin_dly_1;
        if (c_accin_dly_1_lock_fl > 0) {
            b_FD9E_14 = 1;
            x_E41A = c_accin_dly_1_lock_fl;
        }
    }
}

/* isa_load_and_pvs_calc: idle valve (ISA) duty.  With fault reporting on, the air-mass correction isapwm_load_pq_cor (from idle_air_mass_sp and isapwm_is, the
   map c_6C8E8 over rpm_from_period) and the load part isapwm_load_tot; the curve value pvs_isa_1 times the map fac_pvs_isa gives pvs_isa (x4,
   saturated).  In the ISA fault / state-4 case (flt_vanos_in_stage/15, ecu_sys_state == 4) without b_FD90_0 the duty idle_tq_reserve is a
   substitute and isapwm_cor_isa a fixed sequence (430069: the isa_shutdown_state state machine while opst_stop); otherwise the duty
   is the sum of the two maps c_6C8C8 / c_6C904, the integrator v_40864 and isapwm_at, limited to 0..0xFFFF.
   Then isapwm_cor_isa is limited and scaled (x_E63A), and b_FD36_4 / isapwm_mmv_diagcps follow the duty while opst_idle. */
extern const uint16 c_6C8E8[], c_6C8BC[], c_6C8C8[], c_6C904[];
extern const uint16 c_isapwm_isa_diag; /* 430069: 0x706D4 */
extern const uint16 c_isapwm_off_high; /* 430069: 0x706E0 */
extern const uint16 c_isapwm_off_low; /* 430069: 0x706E2 */
extern const uint16 c_lgrd_isapwm_off; /* 430069: 0x70722 */
extern const uint16 c_crlc_isapwm_diagcps; /* 430069: 0x700F4 */
extern const uint8 c_fac_cor_amp; /* 430069: 0x70B55 */
extern const uint8 c_cycnr_isa_off; /* 430069: 0x70B43 */
extern const uint8 c_isapwm_dyw_diagcps; /* 430069: 0x70BAD */
extern uint16 isapwm_load; /* 430069: 0x408A8 */
extern uint16 isapwm_load_pq_cor; /* 430069: 0x408AA */
extern uint16 pvs_isa_1; /* 430069: 0x408C6 */
extern uint16 isapwm_sp_st; /* 430069: 0x408B2 */
extern uint16 v_40898;
extern uint16 fac_tqi_cor; /* 430069: 0xE05A */
extern uint16 v_408D0, x_E2F6;
extern sint16 v_s16_40888, v_s16_40864;
extern uint8 v_401EC, v_401EF, v_401F0;
extern uint16 tab_dmap_bw_u16(const uint16 *t, uint16 x, uint16 y);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern sint16 shl1_s16_sat(sint16 a);
extern sint16 mul_s16_shr12_sat(sint16 a, uint16 b);
extern uint16 slew_up_u16(uint16 a, uint16 b, uint16 c);
extern uint16 slew_down_u16(uint16 a, uint16 b, uint16 c);
extern uint16 absdiff_u16(uint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern void isa_state_slew_up(void), isa_shutdown_init(void), isa_state_slew_down(void), isa_state_finish(void), isa_shutdown_enter_state_6(void), isa_ad_update(void);

/* idle_air_flow_ctrl_step (430069: 0x30560-0x30FC7; 430037: f37_33A7E 0x33A7E-0x343D1) */
extern uint16 state_engine_2; /* 430069: 0xFD9C */
extern uint16 ov_isapwm; /* 430069: 0x40866 */
extern uint16 ov_isapwm_acin; /* 430069: 0x40868 */
extern uint16 ov_isapwm_dri; /* 430069: 0x4086A */
extern uint16 ov_isapwm_dri_acin__tco; /* 430069: 0x4086C */
extern uint16 v_4085A, v_40860;
extern uint16 isapwm_slow_pu; /* 430069: 0x40858 */
extern uint16 isapwm_ecf_target; /* 430069: 0x4085C */
extern uint16 n_dif_ch_2; /* 430069: 0x40872 */
extern uint16 n_sp_dif_vb; /* 430069: 0x40874 */
extern uint16 n_sp_is; /* 430069: 0x40878 */
extern uint16 ov_isapwm_dri_lgrd_dec; /* 430069: 0x4087A */
extern uint16 ov_isapwm_dri_lgrd_inc; /* 430069: 0x4087C */
extern uint16 ov_isapwm_tia_fac; /* 430069: 0x4087E */
extern sint16 v_s16_40882, v_s16_4088C, v_s16_40894, v_s16_408BC, v_s16_408BE;
extern sint16 isapwm_tra_sap; /* 430069: 0x408BA */
extern uint16 isapwm_amt; /* 430069: 0x40896 */
extern uint16 isapwm_ecf_add; /* 430069: 0x4089C */
extern uint16 isapwm_sap; /* 430069: 0x4089E */
extern uint16 isapwm_start_add; /* 430069: 0x408B4 */
extern uint16 fac_t_accin; /* 430069: 0x408B6 */
extern uint16 ov_isapwm_add_at; /* 430069: 0x408C8 */
extern uint16 ov_isapwm_add_tq_conv; /* 430069: 0x408CA */
extern uint16 n_sp_dif_bat; /* 430069: 0x408E4 */
extern uint16 isapwm_hpa; /* 430069: 0x408CC */
extern uint16 pvs_av; /* 430069: 0xE0FE */
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 tam; /* 430069: 0x40101 */
extern uint8 tq_accin_can; /* 430069: 0x401EB */
extern uint8 pq_turb_sys; /* 430069: 0x40405 */
extern uint8 toil; /* 430069: 0x4042F */
extern uint8 tia; /* 430069: 0x40432 */
extern uint8 tco; /* 430069: 0x40433 */
extern uint8 ov_iga_tco_is; /* 430069: 0x40437 */
extern uint8 iga_ofs_max_is_lgrd; /* 430069: 0xE2AB */
extern const uint16 c_fac_t_accin_on; /* 430069: 0x70690 */
extern const uint16 c_isapwm_accin_dec_tra; /* 430069: 0x706C8 */
extern const uint16 c_isapwm_acin_lgrd_is; /* 430069: 0x706CC */
extern const uint16 c_isapwm_lgrd_crp; /* 430069: 0x706D6 */
extern const uint16 c_isapwm_lgrd_ecf; /* 430069: 0x706D8 */
extern const uint16 c_isapwm_lgrd_hpa; /* 430069: 0x706DA */
extern const uint16 c_isapwm_ltg; /* 430069: 0x706DC */
extern const uint16 c_isapwm_sap_dec_tra; /* 430069: 0x706E6 */
extern const uint16 c_isapwm_slow_pu_dec; /* 430069: 0x706E8 */
extern const uint8 c_conf_cru_main_swi; /* 430069: 0x70B1B */
extern const uint8 c_isapwm_accin_lgrd; /* 430069: 0x70BA8 */
extern const uint8 c_6C8D4[], c_6C8E0[], c_6C8F4[], c_6C8FC[], c_6C910[], c_6C91C[], c_6C928[];
extern const uint8 c_6C934[], c_6C93C[], c_6C944[], c_6C950[];
extern bit b_FD20_4;
extern bit b_FD34_13, b_FD36_5;

extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
extern uint16 add_s16_sat_hi(uint16 a, sint16 b);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint16 f_515D6(uint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

/* Main idle air-flow controller step. */
void idle_air_flow_ctrl_step(void) /* 430069: 0x30560 */
{
    uint16 w9;
    sint16 s8;
    uint16 w7, w6;

    if (!opst_start) {
        switch (state_engine_2 & 0x0141) {
        case 0x0040:
            w6 = ov_isapwm_acin;
            break;
        case 0x0001:
            ov_isapwm_add_at = tab_dmap_bw_u16(c_6C928, tq_conv_can, pvs_av);
            w6 = add_u16_sat(add_u16_sat(ov_isapwm, v_4085A), ov_isapwm_add_at);
            break;
        case 0x0041:
            ov_isapwm_add_at = tab_dmap_bw_u16(c_6C928, tq_conv_can, pvs_av);
            w6 = add_u16_sat(add_u16_sat(ov_isapwm_acin, v_4085A), ov_isapwm_add_at);
            break;
        case 0x0101:
            ov_isapwm_add_tq_conv = tab_dmap_bw_u16(c_6C91C, tq_conv_can, pvs_av);
            w6 = add_u16_sat(ov_isapwm_dri, ov_isapwm_add_tq_conv);
            if (vs_filt_u16 >= 0x0180) {
                tab_axis_x_u8(ldp_vs__isapwm_vs_at, (uint8)(uint16)((vs_filt_u16 >> 7) < 0xFF ? (vs_filt_u16 >> 7) : 0xFF));
                tab_axis_y_u16(ldp_n_dif__isapwm_vs_at, idle_rpm_err - 0x8000);
                w6 = sub_u16_sat(w6, tab_map_u16(ip_isapwm_vs_at__vs__n_dif));
            }
            break;
        case 0x0141:
            ov_isapwm_add_tq_conv = tab_dmap_bw_u16(c_6C91C, tq_conv_can, pvs_av);
            w6 = add_u16_sat(ov_isapwm_dri_acin__tco, ov_isapwm_add_tq_conv);
            if (vs_filt_u16 >= 0x0180) {
                tab_axis_x_u8(ldp_vs__isapwm_vs_at, (uint8)(uint16)((vs_filt_u16 >> 7) < 0xFF ? (vs_filt_u16 >> 7) : 0xFF));
                tab_axis_y_u16(ldp_n_dif__isapwm_vs_at, idle_rpm_err - 0x8000);
                w6 = sub_u16_sat(w6, tab_map_u16(ip_isapwm_vs_at__vs__n_dif));
            }
            break;
        default:
            w6 = ov_isapwm;
            break;
        }
    } else {
        w6 = 0;
    }

    if (!flag_at_in_gear)
        isapwm_ad = isapwm_ad_mmv_is_s16 >> 2;
    else
        isapwm_ad = isapwm_dri_ad_mmv_is_s16 >> 2;
    w6 = add_u16_s16_sat(w6, isapwm_ad);

    if (!flag_at_in_gear && flag_at_in_gear_prev && flag_ac_req && !flag_ac_req_prev) {
        if (w6 < idle_air_flow_out)
            isapwm_load_lgrd_s16 = -ov_isapwm_dri_lgrd_dec;
        else
            isapwm_load_lgrd_s16 = c_isapwm_acin_lgrd_is;
    } else if (flag_at_in_gear && !flag_at_in_gear_prev && flag_ac_req && !flag_ac_req_prev) {
        isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc + c_isapwm_acin_lgrd_is;
    } else if (flag_at_in_gear && !flag_at_in_gear_prev && !flag_ac_req && flag_ac_req_prev) {
        if (w6 >= idle_air_flow_out)
            isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc;
        else
            isapwm_load_lgrd_s16 = -c_isapwm_acin_lgrd_is;
    } else if (!flag_at_in_gear && flag_at_in_gear_prev && !flag_ac_req && flag_ac_req_prev) {
        isapwm_load_lgrd_s16 = -(ov_isapwm_dri_lgrd_dec + c_isapwm_acin_lgrd_is);
    } else if (flag_at_in_gear && !flag_at_in_gear_prev) {
        if (w6 >= idle_air_flow_out) {
            if (isapwm_load_lgrd_s16 > 0)
                isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc + c_isapwm_acin_lgrd_is;
            else
                isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc;
        } else {
            isapwm_load_lgrd_s16 = -c_isapwm_acin_lgrd_is;
        }
    } else if (!flag_at_in_gear && flag_at_in_gear_prev) {
        if (w6 < idle_air_flow_out) {
            if (isapwm_load_lgrd_s16 < 0)
                isapwm_load_lgrd_s16 = -(ov_isapwm_dri_lgrd_dec + c_isapwm_acin_lgrd_is);
            else
                isapwm_load_lgrd_s16 = -ov_isapwm_dri_lgrd_dec;
        } else {
            isapwm_load_lgrd_s16 = c_isapwm_acin_lgrd_is;
        }
    } else if (flag_ac_req && !flag_ac_req_prev) {
        if (w6 >= idle_air_flow_out) {
            if (isapwm_load_lgrd_s16 > 0)
                isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc + c_isapwm_acin_lgrd_is;
            else
                isapwm_load_lgrd_s16 = c_isapwm_acin_lgrd_is;
        } else {
            isapwm_load_lgrd_s16 = -ov_isapwm_dri_lgrd_dec;
        }
    } else if (!flag_ac_req && flag_ac_req_prev) {
        if (w6 < idle_air_flow_out) {
            if (isapwm_load_lgrd_s16 < 0)
                isapwm_load_lgrd_s16 = -(c_isapwm_acin_lgrd_is + ov_isapwm_dri_lgrd_dec);
            else
                isapwm_load_lgrd_s16 = -c_isapwm_acin_lgrd_is;
        } else {
            isapwm_load_lgrd_s16 = ov_isapwm_dri_lgrd_inc;
        }
    }

    if (isapwm_load_lgrd_s16 != 0) {
        if (isapwm_load_lgrd_s16 >= 0) {
            w7 = isapwm_load_lgrd_s16;
            w7 <<= is_ad_tps_shift;
            w7 += idle_air_flow_out;
            if (w7 < w6 && w7 > idle_air_flow_out) {
                idle_air_flow_out = w7;
            } else {
                idle_air_flow_out = w6;
                isapwm_load_lgrd_s16 = 0;
            }
        } else {
            w7 = idle_air_flow_out - ((uint16)(-isapwm_load_lgrd_s16) << is_ad_tps_shift);
            if (w7 > w6 && w7 < idle_air_flow_out) {
                idle_air_flow_out = w7;
            } else {
                idle_air_flow_out = w6;
                isapwm_load_lgrd_s16 = 0;
            }
        }
    } else {
        idle_air_flow_out = w6;
    }

    idle_air_mass_sp = idle_air_flow_out;
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_40860 + 0x8000);

    if (opst_start) {
        isapwm_start_add = tab_curve_near_u16(c_6C8E0, tco);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_start_add);
    } else if (isapwm_start_add > 0) {
        isapwm_start_add = sub_u16_sat(isapwm_start_add, isapwm_start_dec);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_start_add);
    }

    if (b_FD46_13) {
        if (opst_idle)
            tab_axis_x_u8(ldpm_n_32_11, (uint8)(n_sp_is >> 5));
        else
            tab_axis_x_u8(ldpm_n_32_11, n_32_idle);
        isapwm_sap = tab_curve_u16(ip_isapwm_sap__n);
        if (b_FD46_13 && !isa_sap_transient_loaded) {
            isapwm_tra_sap = tab_curve_u16(ip_isapwm_sap_tra__n) + 0x8000;
            isa_sap_transient_loaded = 1;
        } else if (isapwm_tra_sap != 0) {
            if (isapwm_tra_sap > 0) {
                s8 = isapwm_tra_sap - (c_isapwm_sap_dec_tra << is_ad_tps_shift);
                if (s8 > 0)
                    isapwm_tra_sap = s8;
                else
                    isapwm_tra_sap = 0;
            } else {
                s8 = (c_isapwm_sap_dec_tra << is_ad_tps_shift) + isapwm_tra_sap;
                if (s8 < 0)
                    isapwm_tra_sap = s8;
                else
                    isapwm_tra_sap = 0;
            }
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, add_u16_s16_sat(isapwm_sap, isapwm_tra_sap));
    }

    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_4085E);
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_40864);

    if (idle_sp_mode == 6) {
        tab_axis_x_u8(ldp_n_32__isapwm_n_sp_min, n_32_idle);
        tab_axis_y_u16(ldp_n_sp_dif__isapwm_n_sp_min, n_sp_dif_vb);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(ip_isapwm_n_sp_min__n__sp_dif_vb));
    }
    if (idle_sp_mode == 5) {
        if (flag_at_in_gear)
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_dcurve_w_u16(c_6C8FC, n_sp_dif_bat));
        else
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_dcurve_w_u16(c_6C8F4, n_sp_dif_bat));
    }
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, isapwm_n_sp_add_spi);

    if (idle_sp_mode == 1 || idle_sp_mode == 2 || idle_sp_mode == 3
#if SW_GEN >= 430055
        || idle_sp_mode == 9
#endif
        || idle_sp_mode == 4) {
        tab_axis_x_u8(ldpm_tco_13, tco);
        tab_axis_y_u16(ldpm_n_dif_ch_2_1, n_dif_ch_2);
        if (!flag_at_in_gear)
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(ip_isapwm_ch_2_n__tco__n_dif_ch_));
        else
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(ip_isapwm_dri_ch_2_n__tco__n_dif));
    }

    if (opst_idle) {
        w7 = iga_ofs_max_is_lgrd;
        w7 += (uint16)ov_iga_tco_is - 0x80;
        if (w7 >= 0x8000)
            w7 = 0;
        else if (w7 > 0x80)
            w7 = 0x80;
    } else {
        w7 = iga_ofs_max_is_lgrd;
    }

    if (isapwm_iga_ch != 0 || w7 != 0) {
        tab_axis_x_u8(ldpm_tco_13, tco);
        tab_axis_y_u8(ldp_iga_dif_ch_1__isapwm_ch_iga, (uint8)w7);
        w9 = tab_map_u16(ip_isapwm_ch_iga__tco__igadifch);
        if (w9 >= isapwm_iga_ch || ((vanos_in_timer_done || vanos_ex_timer_done || flag_iga_overrun_act) && (opst_puc || opst_overrun))) {
            isapwm_iga_ch = w9;
        } else {
            w7 = sub_u16_sat(isapwm_iga_ch, tab_curve_u16(ip_isapwm_ch_dec__tco) << is_ad_tps_shift);
            if (w7 <= w9)
                isapwm_iga_ch = w9;
            else
                isapwm_iga_ch = w7;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_iga_ch);
    }

    if (isapwm_slow_pu > 0) {
        if (!flag_clutch_pressed && (opst_overrun || opst_puc)) {
            if (!b_FD34_13)
                isapwm_slow_pu = sub_u16_sat(isapwm_slow_pu, c_isapwm_slow_pu_dec << is_ad_tps_shift);
        } else {
            isapwm_slow_pu = 0;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_slow_pu);
    }

    if (cfg_o2_dn_present) {
        w7 = c_isapwm_lgrd_ecf << is_ad_tps_shift;
        if (absdiff_u16(isapwm_ecf_target, isapwm_ecf_add) < w7) {
            isapwm_ecf_add = isapwm_ecf_target;
        } else if (isapwm_ecf_target < isapwm_ecf_add) {
            isapwm_ecf_add -= w7;
        } else {
            isapwm_ecf_add += w7;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_ecf_add);
    }

#if SW_GEN >= 430055
    if (lv_hpa) {
        w7 = tab_curve_near_u16(c_6C934, n_32);
        if (b_FD36_5 && w7 > isapwm_hpa) {
            isapwm_hpa = add_u16_sat(isapwm_hpa, c_isapwm_lgrd_hpa << is_ad_tps_shift);
        } else {
            isapwm_hpa = w7;
            b_FD36_5 = 0;
        }
    } else {
        b_FD36_5 = 1;
        if (isapwm_hpa > 0)
            isapwm_hpa = sub_u16_sat(isapwm_hpa, c_isapwm_lgrd_hpa << is_ad_tps_shift);
    }
    idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_hpa);

    if (state_clu_amt == 1) {
        isapwm_amt = add_s16_sat_hi(tab_curve_near_u16(c_6C93C, tco),
                                 tab_dmap_ww_u16(c_6C944, vs_filt_u16, idle_rpm_err + 0x8000) - 0x8000);
    } else {
        isapwm_amt = f_515D6(isapwm_amt, c_isapwm_lgrd_crp << is_ad_tps_shift);
    }
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, isapwm_amt);

    if (b_FD1E_5)
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, c_isapwm_ltg);

    if (lv_dev_pste) {
        isapwm_add_pste = tab_dmap_wb_u16(c_6C950, ang_pste + 0x8000, toil);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, isapwm_add_pste);
    } else {
        isapwm_add_pste = 0;
    }

#endif

    if (flag_ac_delay_armed) {
        if (can_rx_slot1_valid || c_conf_cru_main_swi != 0)
            w9 = tab_dmap_bb_u16(c_6C8D4, tq_accin_can, (uint8)(clamp_s16((((uint16)tia * 3) >> 2) - 0x30, -0x30, 0x7F) + 0x80));
        else
            w9 = tab_dmap_bb_u16(c_6C8D4, tq_accin_can, (uint8)(tam + 0x80));

        if (!flag_ac_delay_armed_prev) {
            isapwm_load_accin_stat = w9;
            fac_t_accin = c_fac_t_accin_on;
        } else {
            if (w9 > isapwm_load_accin_stat) {
                w7 = ((uint16)c_isapwm_accin_lgrd << is_ad_tps_shift) + isapwm_load_accin_stat;
                if (w7 < w9 && w7 > isapwm_load_accin_stat)
                    isapwm_load_accin_stat = w7;
                else
                    isapwm_load_accin_stat = w9;
            } else {
                w7 = isapwm_load_accin_stat - ((uint16)c_isapwm_accin_lgrd << is_ad_tps_shift);
                if (w7 > w9 && w7 < isapwm_load_accin_stat)
                    isapwm_load_accin_stat = w7;
                else
                    isapwm_load_accin_stat = w9;
            }
            if (fac_t_accin < 0xFFFF) {
                tab_axis_x_u16(ldp_n__fac_t_accin_inc, rpm_from_period);
                fac_t_accin = add_u16_sat(fac_t_accin, tab_curve_u16(ip_fac_t_accin_inc__n) << is_ad_tps_shift);
            }
        }

        tab_axis_y_u8(ldpm_pq_turb_sys_1, pq_turb_sys);
        if (opst_idle)
            tab_axis_x_u16(ldpm_n_9, n_sp_is);
        else
            tab_axis_x_u16(ldpm_n_9, rpm_from_period);
        isapwm_load_accin = mulfrac_u16(
            mul_u16_shr12_sat(add_u16_s16_sat(isapwm_load_accin_stat, isapwm_accin_ad_mmv_is_s16 >> 2), tab_map_u16(ip_isapwm_accin_n_maf__n__pq)),
            fac_t_accin);

        if (!flag_ac_delay_armed_prev) {
            tab_axis_y_u8(ldpm_tq_accin_can_1, tq_accin_can);
            isapwm_load_accin_tra_s16 = tab_map_u16(ip_isapwm_accin_tra__n__tq_acc) + 0x8000;
        } else if (isapwm_load_accin_tra_s16 != 0) {
            if (isapwm_load_accin_tra_s16 > 0) {
                s8 = isapwm_load_accin_tra_s16 - (c_isapwm_accin_dec_tra << is_ad_tps_shift);
                if (s8 > 0)
                    isapwm_load_accin_tra_s16 = s8;
                else
                    isapwm_load_accin_tra_s16 = 0;
            } else {
                s8 = (c_isapwm_accin_dec_tra << is_ad_tps_shift) + isapwm_load_accin_tra_s16;
                if (s8 < 0)
                    isapwm_load_accin_tra_s16 = s8;
                else
                    isapwm_load_accin_tra_s16 = 0;
            }
        }

        isapwm_load_accin = add_u16_s16_sat(isapwm_load_accin, isapwm_load_accin_tra_s16);
        isapwm_load_accin = mul_u16_q15_sat(isapwm_load_accin, ov_isapwm_tia_fac);
        isapwm_load_accin = mulfrac_u16(isapwm_load_accin, tab_dmap_ww_u16(c_6C910, pvs_cor_rpl, rpm_from_period));
    } else {
        isapwm_load_accin = 0;
    }
}

/* Compute idle torque reserve and air-mass target isapwm_load_pq_cor. */
void isa_load_and_pvs_calc(void) /* 430069: 0x30FC8 */
{
    uint16 t;
    sint32 s;

    if (flag_igk_on) {
        isapwm_load_pq_cor = isapwm_load = add_u16_s16_sat(idle_air_mass_sp, isapwm_is_s16 >> 2);
        t = tab_dmap_ww_u16(c_6C8E8, rpm_from_period, isapwm_load);
        isapwm_load_pq_cor = mul_u16_shr12_sat(isapwm_load_pq_cor, add_u16_s16_sat(t, mul_s16_shr12_sat(div_frac_s16_sat(
            shl1_s16_sat(sub_u16_s16_sat(c_fac_cor_amp, mul_u16_shr13_sat(c_fac_cor_amp, fac_tqi_cor))), fac_tqi_cor), t)));
        isa_load_pvs_factor = tab_dmap_ww_u16(c_6C8BC, pvs_cor_rpl, rpm_from_period);
        isapwm_load_1 = mulfrac_u16(isapwm_load_pq_cor, isa_load_pvs_factor);
        isapwm_load_tot = add_u16_sat(isapwm_load_1, isapwm_load_accin);
    } else
        isapwm_load_tot = 0;
    tab_axis_x_u16(ldp_isapwm__pvs_isa_isapwm, isapwm_load_tot);
    pvs_isa_1 = tab_curve_u16(ip_pvs_isa_isapwm__isapwm);
    tab_axis_x_u16(ldp_pvs_cor_rpl__fac_pvs_isa, pvs_cor_rpl);
    tab_axis_y_u8(ldp_n_32__fac_pvs_isa, n_32_idle);
    fac_pvs_isa = tab_map_u8(ip_fac_pvs_isa__pvs_cor_rpl__n);
    pvs_isa = mulfrac_u16((uint16)fac_pvs_isa << 8, pvs_isa_1);
    if (pvs_isa <= 0x3FFF)
        pvs_isa = pvs_isa << 2;
    else
        pvs_isa = 0xFFFF;
    if ((flt_vanos_in_stage || flt_vanos_ex_stage || ecu_sys_state == 4) && !b_FD90_0) {
        isapwm_sp_st = 0;
        if ((flt_vanos_ex_stage && (uint8)(v_40151 & 2) && !flt_vanos_in_stage) || (flt_vanos_in_stage && (uint8)(v_40150 & 5) && !flt_vanos_ex_stage))
            idle_tq_reserve = c_isapwm_isa_diag;
        else if (flt_vanos_in_stage && (uint8)(v_40150 & 2) && !flt_vanos_ex_stage)
            idle_tq_reserve = 0;
        else
            idle_tq_reserve = v_406AA;
#if SW_GEN >= 430055
        if (flt_vanos_ex_stage && (uint8)(v_40151 & 5) && !flt_vanos_in_stage)
            isapwm_cor_isa = 0;
        else if (opst_stop) {
            switch (isa_shutdown_state) {
            case 0:
                isa_shutdown_pwm = isapwm_cor_isa;
                break;
            case 1:
                if ((isa_shutdown_cycles_left = c_cycnr_isa_off) == 0)
                    isa_shutdown_enter_state_6();
                else
                    isa_state_slew_up();
                break;
            case 2:
                if (isa_shutdown_pwm == c_isapwm_off_high)
                    isa_shutdown_init();
                else
                    isa_shutdown_pwm = slew_up_u16(c_isapwm_off_high, isa_shutdown_pwm, c_lgrd_isapwm_off);
                break;
            case 3:
                if (isa_shutdown_timer >= 1)
                    isa_shutdown_timer = isa_shutdown_timer - 1;
                else
                    isa_shutdown_timer = 0;
                if (isa_shutdown_timer == 0)
                    isa_state_slew_down();
                break;
            case 4:
                if (isa_shutdown_pwm == c_isapwm_off_low)
                    isa_state_finish();
                else
                    isa_shutdown_pwm = slew_down_u16(c_isapwm_off_low, isa_shutdown_pwm, c_lgrd_isapwm_off);
                break;
            case 5:
                if (isa_shutdown_timer >= 1)
                    isa_shutdown_timer = isa_shutdown_timer - 1;
                else
                    isa_shutdown_timer = 0;
                if (isa_shutdown_timer == 0) {
                    if (isa_shutdown_cycles_left == 0)
                        isa_shutdown_enter_state_6();
                    else
                        isa_state_slew_up();
                }
                break;
            case 6:
                isa_shutdown_pwm = 0;
                break;
            }
            tab_axis_x_u8(ldpm_vb_1, vb);
            isapwm_cor_isa = mul_u16_q15_sat(isa_shutdown_pwm, (uint16)tab_curve_u8(ip_fac_isapwm_vb__vb) << 8);
        } else
            isapwm_tps_cor();
#else   /* no state machine: opst_stop also gives 0 */
        if ((flt_vanos_ex_stage && (uint8)(v_40151 & 5) && !flt_vanos_in_stage) || opst_stop)
            isapwm_cor_isa = 0;
        else
            isapwm_tps_cor();
#endif
    } else {
        if (opst_start || opst_stop) {
            s = (uint32)tab_dmap_bw_u16(c_6C8C8, tco, rpm_from_period);
            s += (uint32)tab_dmap_bw_u16(c_6C904, (uint8)(amb_press_norm >> 8), rpm_from_period);
            s += ((sint32)v_s16_40864 << 1) << 1;   /* times 4 as two doublings (add/addc), as stock */
            s -= 0x8000;
            if (cfg_trans_auto && !flag_at_in_gear)
                s += ((uint32)isapwm_at << 1) << 1;
            idle_tq_reserve = isapwm_sp_st = s > 0xFFFF ? 0xFFFF : s < 0 ? 0 : (uint16)s;
        } else {
            idle_tq_reserve = v_406AA;
            isapwm_sp_st = 0;
        }
        isapwm_tps_cor();
        if (b_FD90_0)
            isapwm_cor_isa = (uint16)v_400D6 << 8;
    }
    if (isapwm_cor_isa <= 0x09FB)
        isapwm_cor_isa = 0x09FB;
    else if (isapwm_cor_isa > 0xF603)
        isapwm_cor_isa = 0xF603;
    x_E63A = ((uint32)isapwm_cor_isa * 0x0753) >> 16;
    if (opst_idle) {
        if (!b_FD96_10) {
            isapwm_mmv_diagcps = lerp_u16(isapwm_mmv_diagcps, idle_tq_reserve, c_crlc_isapwm_diagcps);
            if (absdiff_u16(idle_tq_reserve, isapwm_mmv_diagcps) < (uint16)c_isapwm_dyw_diagcps << 8)
                b_FD36_4 = 1;
            else {
                b_FD36_4 = 0;
                isapwm_mmv_diagcps = idle_tq_reserve;
            }
        }
        isa_ad_update();
    }
    idle_sp_mode_prev = idle_sp_mode;
    flag_at_in_gear_prev = flag_at_in_gear;
    flag_ac_req_prev = flag_ac_req;
    flag_ac_delay_armed_prev = flag_ac_delay_armed;
    tab_axis_x_u16(ldp_isapwm__fac_pq_isa, idle_tq_reserve);
    fac_pq_isa = (uint16)tab_curve_u8(ip_fac_pq_isa__isapwm) << 1;
}

void isa_diag(void) /* 430069: 0x313E8; name inferred */
{
    isa_fast_update_rpm_limit = 0x09C4;
    idle_tq_reserve = 0;
    isapwm_cor_isa = 0;
    isapwm_load_lgrd = 0;
    idle_air_flow_out = 0;
    idle_air_mass_sp = 0;
    isapwm_load_1 = 0;
    isapwm_load_tot = 0;
    isapwm_ad = 0;
    isapwm_is = 0;
    isapwm_mmv_is = 0;
    isapwm_tia_fac = 0x0080;
    isapwm_load_accin = 0;
    isapwm_load_accin_stat = 0;
    isapwm_load_accin_tra = 0;
    isapwm_iga_ch = 0;
    isapwm_tra_sap_u16 = 0;
    pvs_isa = 0;
    n_sp_add_bas = n_sp_is_base;
    idle_rpm_err = 0;
    idle_rpm_err_prev_1 = 0;
    idle_rpm_err_prev_2 = 0;
    idle_rpm_err_prev_3 = 0;
    isa_rpm_err_corr = 0;
    n_dif_mmv = 0;
    isapwm_p_is = 0;
    isapwm_i_is = 0;
    isapwm_d_is = 0;
    isa_pwm_ctrl_active = 0;
    isa_d_active = 0;
    isa_d_triggered = 0;
    isa_i_boost_applied = 0;
    isa_use_moving_i_limits = 0;
    isa_moving_timer_started = 0;
    idle_entry_pending = 0;
    b_FD34_15 = 0;
    idle_rpm_err_filter_latched = 0;
    isa_40ms_update = 0;
    isa_first_idle_update = 0;
    flag_at_in_gear_prev = flag_at_in_gear;
    flag_ac_req_prev = flag_ac_req;
    flag_ac_delay_armed_prev = flag_ac_delay_armed;
    tqi_ctl_dif = 0;
    tqi_ctl_dif_mmv = 0;
    b_FD34_11 = 0;
    fmon_report(FMON_REC(FLT_064), c_6D60E);
    b_FDBA_0 = fmon_fault_active;
    if (FMON(FLT_064).st & FMON_ST_TESTED)
        FLT_CLR(fault_bits_1, FLT_064);
    tab_axis_x_u8(ldpm_isapwm_1, 0);
    tqi_min_isa_diag = tab_curve_u16(ip_tqi_min_isa_diag__isapwm) - OFS16_ZERO;
    tqi_max_isa_diag = tab_curve_u16(ip_tqi_max_isa_diag__isapwm) - OFS16_ZERO;
    if (flt_vanos_in_stage)
        v_40150 = FMON(FLT_062).flags & FMON_FL_TYPE;
    if (flt_vanos_ex_stage)
        v_40151 = FMON(FLT_063).flags & FMON_FL_TYPE;
    isapwm_tps_cor();
    if (isapwm_cor_isa <= 0x09FB)
        isapwm_cor_isa = 0x09FB;
    else if (isapwm_cor_isa > 0xF603)
        isapwm_cor_isa = 0xF603;
    x_E63A = ((uint32)isapwm_cor_isa * 0x0753) >> 16;
    idle_sp_mode_prev = 0;
#if SW_GEN >= 430055
    isa_shutdown_state = 0;
    x_E434 = 0;
#endif
}

sint16 isa_tco_cor(sint16 a, sint16 lo, sint16 hi, uint8 m) /* 430069: 0x3163E; name inferred */
{
    if (!flt_tps_plaus && !flt_vanos_any && !lv_dyn_lim_2_act && !flt_maf_sensor && !flt_tia_plaus && !flt_tco_plaus && !flt_o2_up_b1_stuck &&
        !flt_o2_up_b2_stuck && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
        m < tco && tco < c_tco_ad_max_is && vs == 0 && !flt_vs_sensor && !b_FDBA_1 && !flt_cp_valve_stage &&
        idle_sp_mode_prev != 6 &&
#if SW_GEN >= 430055
        idle_sp_mode_prev != 9 && isapwm_add_pste <= c_isapwm_pste_add_max && iga_add_pste >= c_iga_pste_add_min &&
#endif
        !flt_cp_purge_flow &&
        !lv_mis_a_state && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6)
    {
        a = add_s16_sat(a, mulfrac_s16(isapwm_ad_is, (uint16)c_crlc_ad_is << 8));
        if (a < lo)
            a = lo;
        else if (a > hi)
            a = hi;
        if (!opst_idle)
            isapwm_ad_cor_is = mulfrac_s16(div_frac_s16_sat(isapwm_ad_is, (uint16)isapwm_tco_fac_is << 8) >> 1, (U8_MAX - c_crlc_ad_is) << 8);
    } else if (!opst_idle)
        isapwm_ad_cor_is = div_frac_s16_sat(isapwm_ad_is, (uint16)isapwm_tco_fac_is << 8) >> 1;
    isapwm_ad_is = 0;
    return a;
}

void isapwm_tps_cor(void) /* 430069: 0x31B54; name inferred */
{
    if (lv_n_lim_etc_lih || lv_mtc_lih_cur_off) {
        tab_axis_x_u16(ldp_tps_av__fac_tps_isa, tps_av);
        isapwm_dif = mul_u16_shr8_sat(sub_u16_sat(tps_sp_cmd, tps_slew_filt) << 2, (uint16)tab_curve_u8(ip_fac_tps_isa__tps_av) << 7);
    } else {
        isapwm_dif = 0;
    }
    isapwm_tps = sub_u16_sat(v_406AA, isapwm_dif);
    tab_axis_x_u16(ldp_isapwm_tps__isapwm_cor_isa, isapwm_tps);
    isapwm_cor_isa = tab_curve_u16(ip_isapwm_cor_isa__isapwm_tps);
    tab_axis_x_u8(ldpm_vb_1, vb);
    isapwm_cor_isa = mul_u16_q15_sat(isapwm_cor_isa, (uint16)tab_curve_u8(ip_fac_isapwm_vb__vb) << 8);
}

void isapwm_i_limit(void) /* 430069: 0x320EA; name inferred */
{
    if (c_isapwm_i_min > isapwm_i_is_s16)
        isapwm_ad_cor_is_s16 = c_isapwm_i_min;
    else if (c_isapwm_i_max < isapwm_i_is_s16)
        isapwm_ad_cor_is_s16 = c_isapwm_i_max;
    else
        isapwm_ad_cor_is_s16 = isapwm_i_is_s16;
}

/* Slew the base speed for the current drive and A/C state, then add n_sp_add_sif.
   Only the largest lift contributes. Modes 1, 2, 3, 5 and 9 identify catalyst
   heating, clutch, heater, battery and steering demand respectively. Apply
   the voltage floor (mode 6) before checking overrides in priority order
   (diagnostic request, pedal fallback, VANOS test). */
extern bit b_FD36_6;
extern bit b_FD38_3, b_FD38_4, b_FD38_5, b_FD38_8, b_FD38_9, b_FD38_10, b_FD38_11;
extern uint16 state_engine_2; /* 430069: 0xFD9C */
extern uint16 x_E384;
extern uint8 iga_cs_is_target; /* 430069: 0x401D5 */
extern uint8 n_sp_ch_2_update_countdown; /* 430069: 0x401F5 */
extern uint16 n_dif_ch_2; /* 430069: 0x40872 */
extern uint16 n_sp_dif_vb; /* 430069: 0x40874 */
extern uint16 n_sp_is; /* 430069: 0x40878 */
extern uint16 n_sp_dif_bat; /* 430069: 0x408E4 */
extern uint16 n_sp_add_cha_cdn_bat; /* 430069: 0x40904 */
extern uint16 dri_n_sp_add_cha_cdn_bat; /* 430069: 0x40906 */
extern uint16 acin_n_sp_add_cha_cdn_bat; /* 430069: 0x40908 */
extern uint16 dri_acin_n_sp_add_cha_cdn_bat; /* 430069: 0x4090A */
extern uint16 n_sp_ch_2_target; /* 430069: 0x4090E */
extern uint16 n_sp_ch_2_add; /* 430069: 0x40910 */
extern uint16 n_sp_ch_2_step; /* 430069: 0x40912 */
extern uint16 n_sp_cs_target; /* 430069: 0x40914 */
extern uint16 n_sp_cs_add; /* 430069: 0x40916 */
extern uint16 n_sp_heat_target; /* 430069: 0x40918 */
extern uint16 n_sp_heat_add; /* 430069: 0x4091A */
extern uint16 n_sp_bat_target; /* 430069: 0x4091C */
extern uint16 n_sp_bat_add; /* 430069: 0x4091E */
extern uint16 n_sp_pste_target; /* 430069: 0x40920 */
extern uint16 n_sp_pste_add; /* 430069: 0x40922 */
extern uint16 idle_lift_max; /* 430069: 0x40924 */
extern const uint8 c_fac_ch_2_n_sp_red; /* 430069: 0x70B54 */
extern const uint8 c_n_sp_dec_cs; /* 430069: 0x70C22 */
extern const uint8 c_n_sp_inc_cs; /* 430069: 0x70C23 */
extern const uint8 c_n_sp_lgrd_ch_2_red; /* 430069: 0x70C24 */
extern const uint8 c_n_sp_lgrd_is; /* 430069: 0x70C25 */
extern const uint8 c_t_is_ch_2_n_sp_red; /* 430069: 0x70C99 */
extern const uint8 c_vs_max_ch_2; /* 430069: 0x70DD4 */
extern const uint8 c_vs_max_ch_2_intr; /* 430069: 0x70DD5 */
extern const uint8 c_70DCA;
extern const uint16 c_n_sp_is_ivvt_diag; /* 430069: 0x707BA */
extern const uint16 c_n_sp_is_lih; /* 430069: 0x707BC */
extern const uint16 c_t_max_pl_ch_2; /* 430069: 0x708D6 */
extern uint16 slew_u16(uint16 t, uint16 v, uint16 d);
extern uint8 tab_dcurve_b_u8(uint16 t, uint8 x);
/* Compute target idle speed setpoint with A/C and drive-state slew. */
void idle_rpm_setpoint_calc(void) /* 430069: 0x32230 */
{
    uint16 b, a;
    switch (state_engine_2 & 0x0140) {
    case 0x0100:
        if (!opst_idle || !idle_dri_acin_hold)
            a = dri_n_sp_is;
        else
            a = dri_acin_n_sp_is;
        break;
    case 0x0040:
        a = acin_n_sp_is;
        idle_dri_acin_hold = 0;
        break;
    case 0x0140:
        a = dri_acin_n_sp_is;
        if (opst_idle)
            idle_dri_acin_hold = 1;
        break;
    default:
        a = n_sp_is_base;
        idle_dri_acin_hold = 0;
        break;
    }
    n_sp_add_bas = slew_u16(a, n_sp_add_bas, c_n_sp_lgrd_is);
    b = add_u16_s16_sat(n_sp_add_bas, n_sp_add_sif);
    if (vs > c_vs_max_ch_2)
        idle_ch_2_enabled = 0;
    if (idle_ch_2_enabled) {
        if (!idle_ch_2_reduced) {
            if (idle_duration_ticks > c_t_is_ch_2_n_sp_red || vs > c_vs_max_ch_2_intr || x_E384 > c_t_max_pl_ch_2) {
                idle_ch_2_reduced = 1;
                idle_ch_2_reduction_pending = 1;
                n_sp_ch_2_step = c_n_sp_lgrd_ch_2_red;
                n_sp_ch_2_update_countdown = 9;
            }
        }
        if (n_sp_ch_2_update_countdown == 0) {
            tab_axis_x_u8(ldpm_tco_st_3, tco_st);
            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
            if (flag_at_in_gear)
                n_sp_ch_2_target = tab_map_u16(ip_dri_n_sp_add_ch_2__tco_st__km);
            else
                n_sp_ch_2_target = tab_map_u16(ip_n_sp_add_ch_2__tco_st__km_ctr);
            if (idle_ch_2_reduced) {
                n_sp_ch_2_target = mulfrac_u16(n_sp_ch_2_target, (uint16)c_fac_ch_2_n_sp_red << 8);
                if (idle_ch_2_reduction_pending)
                    n_sp_ch_2_update_countdown = 9;
            }
            if (n_sp_ch_2_add > n_sp_ch_2_target) {
                n_sp_ch_2_add = sub_u16_sat(n_sp_ch_2_add, n_sp_ch_2_step);
                if (n_sp_ch_2_add <= n_sp_ch_2_target) {
                    n_sp_ch_2_add = n_sp_ch_2_target;
                    n_sp_ch_2_step = (uint16)c_n_sp_lgrd_is << 3;
                    idle_ch_2_reduction_pending = 0;
                }
            } else {
                n_sp_ch_2_add = add_u16_sat(n_sp_ch_2_add, n_sp_ch_2_step);
                if (n_sp_ch_2_add >= n_sp_ch_2_target) {
                    n_sp_ch_2_add = n_sp_ch_2_target;
                    n_sp_ch_2_step = (uint16)c_n_sp_lgrd_is << 3;
                    idle_ch_2_reduction_pending = 0;
                }
            }
        } else
            n_sp_ch_2_update_countdown--;
    } else {
        n_sp_ch_2_target = 0;
        if (n_sp_ch_2_update_countdown == 0) {
            n_sp_ch_2_add = sub_u16_sat(n_sp_ch_2_add, n_sp_lgrd_ch_2);
            n_sp_ch_2_update_countdown = 9;
        } else
            n_sp_ch_2_update_countdown--;
    }
    if (opst_idle && flag_clutch_pressed && IDLE_VS_COND && !lv_err_cs &&
        ((uint16)tab_dcurve_b_u8(DTAB_496A, tco_st) << 5) < t_ast) {
        if (!idle_cs_targets_latched) {
            idle_cs_targets_latched = 1;
            tab_axis_x_u8(ldpm_toil_6, toil);
#if SW_GEN >= 430055
            if (cfg_trans_smg) {
                iga_cs_is_target = tab_curve_u8(ip_iga_cs_is_amt__toil);
                n_sp_cs_target = tab_curve_u16(ip_n_sp_add_cs_amt__toil);
            } else {
                iga_cs_is_target = tab_curve_u8(ip_iga_cs_is__toil);
                n_sp_cs_target = tab_curve_u16(ip_n_sp_add_cs__toil);
            }
#else
            n_sp_cs_target = tab_curve_u16(0x001E30D4);
            iga_cs_is_target = tab_curve_u8(0x001D2E2E);
#endif
        }
        if (idle_lift_max < n_sp_cs_target)
            n_sp_cs_add = slew_u16(n_sp_cs_target, idle_lift_max, c_n_sp_inc_cs);
        else
            n_sp_cs_add = n_sp_cs_target;
    } else {
        idle_cs_targets_latched = 0;
        n_sp_cs_target = 0;
        if (c_n_sp_dec_cs <= n_sp_cs_add)
            n_sp_cs_add -= c_n_sp_dec_cs;
        else
            n_sp_cs_add = 0;
    }
    if (flag_idle_heat_req) {
        b_FD36_6 = 1;
        if (flag_at_in_gear) {
            if (flag_ac_req)
                a = dri_acin_n_sp_add_heat << 3;
            else
                a = dri_n_sp_add_heat << 3;
        } else {
            idle_heat_drive_hold = 0;
            if (flag_ac_req)
                a = acin_n_sp_add_heat << 3;
            else
                a = n_sp_add_heat << 3;
        }
        if (a >= n_sp_heat_add) {
            if ((!opst_idle && vs > 0) || !idle_heat_drive_hold) {
                n_sp_heat_target = a;
                idle_heat_drive_hold = 0;
            }
            if (idle_lift_max < n_sp_heat_target) {
                n_sp_heat_add = slew_u16(n_sp_heat_target, idle_lift_max, (uint16)c_n_sp_lgrd_is << 3);
                if (n_sp_heat_add == n_sp_heat_target)
                    idle_heat_drive_hold = flag_at_in_gear;
            } else {
                n_sp_heat_add = slew_u16(n_sp_heat_target, n_sp_heat_add, (uint16)c_n_sp_lgrd_is << 3);
                idle_heat_drive_hold = flag_at_in_gear;
            }
        } else {
            n_sp_heat_target = a;
            n_sp_heat_add = slew_u16(n_sp_heat_target, n_sp_heat_add, (uint16)c_n_sp_lgrd_is << 3);
            idle_heat_drive_hold = flag_at_in_gear;
        }
    } else {
        n_sp_heat_target = 0;
        idle_heat_drive_hold = flag_at_in_gear;
        if (((uint16)c_n_sp_lgrd_is << 3) <= n_sp_heat_add)
            n_sp_heat_add -= (uint16)c_n_sp_lgrd_is << 3;
        else
            n_sp_heat_add = 0;
    }
    if (n_sp_ch_2_add == 0) {
        if (flag_at_in_gear) {
            if (flag_ac_req)
                a = dri_acin_n_sp_add_cha_cdn_bat;
            else
                a = dri_n_sp_add_cha_cdn_bat;
        } else {
            idle_bat_drive_hold = 0;
            if (flag_ac_req)
                a = acin_n_sp_add_cha_cdn_bat;
            else
                a = n_sp_add_cha_cdn_bat;
        }
    } else {
        a = 0;
        idle_bat_drive_hold = flag_at_in_gear;
    }
    if (a >= n_sp_bat_add) {
        if ((!opst_idle && vs > 0) || !idle_bat_drive_hold) {
            n_sp_bat_target = a;
            idle_bat_drive_hold = 0;
        }
        if (idle_lift_max < n_sp_bat_target) {
            n_sp_bat_add = slew_u16(n_sp_bat_target, idle_lift_max, (uint16)c_n_sp_lgrd_is << 3);
            if (n_sp_bat_add == n_sp_bat_target)
                idle_bat_drive_hold = flag_at_in_gear;
        } else {
            n_sp_bat_add = slew_u16(n_sp_bat_target, n_sp_bat_add, (uint16)c_n_sp_lgrd_is << 3);
            idle_bat_drive_hold = flag_at_in_gear;
        }
    } else {
        n_sp_bat_target = a;
        n_sp_bat_add = slew_u16(n_sp_bat_target, n_sp_bat_add, (uint16)c_n_sp_lgrd_is << 3);
        idle_bat_drive_hold = flag_at_in_gear;
    }
#if SW_GEN >= 430055
    if (lv_dev_pste) {
        n_sp_pste_target = tab_dmap_wb_u16(DTAB_49B6, ang_pste + 0x8000, toil);
        if (n_sp_pste_target >= n_sp_pste_add) {
            if (idle_lift_max < n_sp_pste_target)
                n_sp_pste_add = slew_u16(n_sp_pste_target, idle_lift_max, (uint16)c_n_sp_lgrd_is << 3);
            else
                n_sp_pste_add = slew_u16(n_sp_pste_target, n_sp_pste_add, (uint16)c_n_sp_lgrd_is << 3);
        } else
            n_sp_pste_add = slew_u16(n_sp_pste_target, n_sp_pste_add, (uint16)c_n_sp_lgrd_is << 3);
    } else
        n_sp_pste_target = 0;
#endif
    idle_lift_max = 0;
    idle_sp_mode = 0;
    if (n_sp_ch_2_add > 0) {
        idle_lift_max = n_sp_ch_2_add;
        idle_sp_mode = 1;
    }
    if (n_sp_cs_add > idle_lift_max) {
        idle_lift_max = n_sp_cs_add;
        idle_sp_mode = 2;
    }
    if (n_sp_heat_add > idle_lift_max) {
        idle_lift_max = n_sp_heat_add;
        idle_sp_mode = 3;
    }
    if (n_sp_bat_add > idle_lift_max) {
        idle_lift_max = n_sp_bat_add;
        idle_sp_mode = 5;
    }
#if SW_GEN >= 430055
    if (n_sp_pste_add > idle_lift_max) {
        idle_lift_max = n_sp_pste_add;
        idle_sp_mode = 9;
    }
#endif
    if (idle_sp_mode == 5) {
        n_dif_ch_2 = 0;
        n_sp_dif_bat = idle_lift_max >> 3;
    } else {
        n_dif_ch_2 = idle_lift_max >> 3;
        n_sp_dif_bat = 0;
    }
    b = add_u16_sat(b, idle_lift_max >> 3);
    tab_axis_x_u8_idx(0x001D003D, (uint8)(vb_mmv >> 8));
    if (flag_at_in_gear)
        a = tab_curve_u16_idx(id_dri_n_sp_min_vb__vb_mmv);
    else
        a = tab_curve_u16_idx(id_n_sp_min_vb__vb_mmv);
    if (a > b) {
        if (!flag_at_in_gear || (flag_at_in_gear && !opst_idle && vs > 0)) {
            n_sp_dif_vb += c_n_sp_lgrd_is;
            a -= b;
            if (a < n_sp_dif_vb)
                n_sp_dif_vb = a;
        }
        if (n_sp_dif_vb != 0) {
            b = add_u16_sat(b, n_sp_dif_vb);
            idle_sp_mode = 6;
        }
    } else
        n_sp_dif_vb = sub_u16_sat(n_sp_dif_vb, c_n_sp_lgrd_is);
    b >>= 2;
    if (idle_speed_diag_override) {
        n_sp_is = n_sp_is_diag;
        idle_sp_mode = 8;
    } else if (lv_pvs_err_1 && lv_pvs_err_2 && !(flag_brake_sw | flag_brake_test_sw) && !flt_brake_sw_plaus) {
        a = sub_u16_sat(c_n_sp_is_lih, b) << 2;
        if (a > n_dif_ch_2)
            n_dif_ch_2 = a;
        n_sp_is = c_n_sp_is_lih;
        idle_sp_mode = 4;
    } else if (vanos_bank_a_state == 3 && b < c_n_sp_is_ivvt_diag) {
        n_sp_is = c_n_sp_is_ivvt_diag;
        idle_sp_mode = 7;
    } else
        n_sp_is = b;
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void idle_n_sp_heat(void) /* 430069: 0x32B4A; name inferred */
{
    if (!flag_idle_heat_req) {
        if (tco_st < c_tco_n_sp_add_heat || tia < c_tia_n_sp_add_heat)
            flag_idle_heat_req = 1;
    } else if (t_es >= c_t_es_heat &&
               (add_u8_sat(c_tco_n_sp_add_heat, c_tco_n_sp_add_heat_hys) < tco_st || add_u8_sat(c_tia_n_sp_add_heat, c_tia_n_sp_add_heat_hys) < tia)) {
        flag_idle_heat_req = 0;
    }
}
#endif

void isapwm_lgrd(sint16 a, sint16 lo, sint16 hi) /* 430069: 0x32C36; name inferred */
{
    sint16 t;
    if (a < lo)
        a = lo;
    else if (a > hi)
        a = hi;
    if (a > isapwm_i_is_s16) {
        t = (c_isapwm_lgrd << 6) + isapwm_i_is_s16;
        if (t < a && t > isapwm_i_is_s16)
            isapwm_i_is_s16 = t;
        else
            isapwm_i_is_s16 = a;
    } else if (a < isapwm_i_is_s16) {
        t = isapwm_i_is_s16 - (c_isapwm_lgrd << 6);
        if (t > a && t < isapwm_i_is_s16)
            isapwm_i_is_s16 = t;
        else
            isapwm_i_is_s16 = a;
    }
}

#if SW_GEN >= 430055
extern uint8 v_401F1;
/* isa_state_slew_up / isa_state_slew_down: step isa_shutdown_pwm toward c_isapwm_off_high (slew_up_u16) or c_isapwm_off_low (slew_down_u16) by c_lgrd_isapwm_off and set the state
   isa_shutdown_state to 2 / 4; isa_state_slew_up also counts isa_shutdown_cycles_left down to 0 */
extern uint16 slew_up_u16(uint16 target, uint16 v, uint16 step), slew_down_u16(uint16 target, uint16 v, uint16 step);
extern const uint16 c_isapwm_off_high; /* 430069: 0x706E0 */
extern const uint16 c_isapwm_off_low; /* 430069: 0x706E2 */
extern const uint16 c_lgrd_isapwm_off; /* 430069: 0x70722 */
extern uint16 v_408D0;
extern uint8 v_401EF;
void isa_state_slew_up(void) /* 430069: 0x31C12; name inferred */
{
    if (isa_shutdown_cycles_left >= 1)
        isa_shutdown_cycles_left = isa_shutdown_cycles_left - 1;
    else
        isa_shutdown_cycles_left = 0;
    isa_shutdown_pwm = slew_up_u16(c_isapwm_off_high, isa_shutdown_pwm, c_lgrd_isapwm_off);
    isa_shutdown_state = 2;
}

void isa_state_slew_down(void) /* 430069: 0x31C52; name inferred */
{
    isa_shutdown_pwm = slew_down_u16(c_isapwm_off_low, isa_shutdown_pwm, c_lgrd_isapwm_off);
    isa_shutdown_state = 4;
}

/* isa_state_finish: the same state step's end: load the count isa_shutdown_timer from c_t_isapwm_off and set the state isa_shutdown_state to 5 */
extern uint8 v_401F0;
extern const uint8 c_t_isapwm_off; /* 430069: 0x70C9C */
void isa_state_finish(void) /* 430069: 0x31C6E; name inferred */
{
    isa_shutdown_timer = c_t_isapwm_off;
    isa_shutdown_state = 5;
}
#endif

extern uint16 n_engine; /* 430069: 0xE0E4 */
extern const sint8 cal_c_tam_sub; /* 430069: 0x70E3C */
/* isa_adapt_limit_diag: while the enable conditions hold, track tqi_ctl_dif_mmv (lerp_s16 towards tqi_ctl_dif) against the limits tqi_min_isa_diag/tqi_max_isa_diag
   with fault 64 reported, and move the limits towards their curves over v_4086F; b_FD34_11 = conditions held. */
extern uint8 pq_turb_sys; /* 430069: 0x40405 */
extern uint8 v_408A1, v_401F2, v_4086F;
extern const uint8 c_n_isa_diag; /* 430069: 0x70BEC */
extern const uint8 c_pq_turb_sys_isa_diag; /* 430069: 0x70C3C */
extern const uint8 c_isapwm_ad_min_isa; /* 430069: 0x70BAA */
extern const uint8 c_isapwm_ad_max_isa; /* 430069: 0x70BA9 */
extern const uint8 c_crlc_isa_diag; /* 430069: 0x70B32 */
extern const uint8 c_6D60E[];
extern const uint16 c_ti_add_wf_tra; /* 430069: 0x7095E */
extern const uint16 c_tqi_isa_lgrd_diag; /* 430069: 0x709CA */
extern sint16 v_s16_408C2, v_s16_408C4;
void isa_adapt_limit_diag(void) /* 430069: 0x317D8; name inferred */
{
	sint16 t;

	if (!flt_maf_sensor && !flt_vanos_any && !flt_tia_plaus && !(flt_tps_ch1_latch && flt_tps_ch2_latch) && n_32 > c_n_isa_diag && pq_turb_sys < c_pq_turb_sys_isa_diag &&
	    v_408A1 > c_isapwm_ad_min_isa && v_408A1 < c_isapwm_ad_max_isa && abs_s16_to_u16(ti_add_wf) < c_ti_add_wf_tra && lv_cycnr_is && b_FD34_12) {
		if (b_FD34_11) {
#if SW_GEN >= 430055
			tqi_ctl_dif_mmv = lerp_s16(tqi_ctl_dif_mmv, tqi_ctl_dif, (uint16)c_crlc_isa_diag << 8);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
			tqi_ctl_dif_mmv = lerp_u16(tqi_ctl_dif_mmv + OFS16_ZERO, tqi_ctl_dif + OFS16_ZERO, (uint16)c_crlc_isa_diag << 8) + OFS16_ZERO;
#endif
			if ((sint16)tqi_ctl_dif_mmv > tqi_max_isa_diag)
				fmon_fault_type = 1;
			else if ((sint16)tqi_ctl_dif_mmv < tqi_min_isa_diag)
				fmon_fault_type = 2;
			v_401F2 = maf_kgh >> 4;
			fmon_report(FMON_REC(FLT_064), c_6D60E);
			b_FDBA_0 = fmon_fault_active;
			if (FMON(FLT_064).st & FMON_ST_TESTED)
				FLT_CLR(fault_bits_1, FLT_064);
		}
		tab_axis_x_u8(ldpm_isapwm_1, v_4086F);
		t = tab_curve_u16(ip_tqi_min_isa_diag__isapwm) - 0x8000;
		tqi_min_isa_diag = add_s16_sat(tqi_min_isa_diag, c_tqi_isa_lgrd_diag);
		if (t <= tqi_min_isa_diag_s16)
			tqi_min_isa_diag = t;
		t = tab_curve_u16(ip_tqi_max_isa_diag__isapwm) - 0x8000;
		tqi_max_isa_diag = sub_s16_sat(tqi_max_isa_diag, c_tqi_isa_lgrd_diag);
		if (t >= tqi_max_isa_diag_s16)
			tqi_max_isa_diag = t;
		b_FD34_11 = 1;
	} else
		b_FD34_11 = 0;
}

/* isa_idle_pid_update: idle air control: adaptation-enable state machine (isa_pwm_ctrl_active), ramp isapwm_d_is, the
   isapwm_lgrd limits and the sum into isapwm_is. 430037 holds lv_iscl inverted in b37_FD18_1. */
extern const uint16 c_isapwm_add_i; /* 430069: 0x706D0 */
extern const uint16 c_n_isapwm_add_on; /* 430069: 0x707A6 */
extern const uint16 c_t_max_is; /* 430069: 0x708D4 */
extern const uint16 c_t_min_d_isa; /* 430069: 0x708E8 */
extern const uint16 c_isapwm_accin_i_max; /* 430069: 0x70E48 */
extern const uint16 c_isapwm_accin_i_min; /* 430069: 0x70E4A */
extern const uint16 c_isapwm_accin_vs_i_max_is; /* 430069: 0x70E4E */
extern const uint16 c_isapwm_accin_vs_i_min_is; /* 430069: 0x70E50 */
extern const uint16 c_isapwm_i_max_is; /* 430069: 0x70E56 */
extern const uint16 c_isapwm_i_min_is; /* 430069: 0x70E5A */
extern const uint16 c_isapwm_vs_i_max_is; /* 430069: 0x70E5E */
extern const uint16 c_isapwm_vs_i_min_is; /* 430069: 0x70E60 */
extern const uint16 c_thr_is;
extern const sint16 c_isapwm_i_max, c_isapwm_i_min;
extern const uint8 c_isapwm_d_lgrd; /* 430069: 0x70BAC */
extern const uint8 c_dyw_cycnr_is;
extern const sint8 c_n_grd_isapwm_i_add; /* 430069: 0x70E2D */
extern const sint8 c_n_grd_min_d; /* 430069: 0x70E30 */
extern uint16 n_end_is; /* 430069: 0x408E0 */
extern uint16 isapwm_ad_cor_is; /* 430069: 0x40884 */
extern uint16 isapwm_is; /* 430069: 0x40888 */
extern uint16 tps_sp_pvs_add_low_n; /* 430069: 0xE194 */
extern uint16 isapwm_pvs_add_low_n; /* 430069: 0xE198 */
extern uint16 x_E192, x_E196, x_E19A;
extern uint16 isa_d_min_timer; /* 430069: 0xE3A2 */
extern uint16 isa_max_idle_timer; /* 430069: 0xE3A4 */
extern bit b_FD38_2;
extern void isa_ad_limit(void), isapwm_lgrd(sint16 a, sint16 lo, sint16 hi);
extern uint16 abs_s16_to_u16(uint16 a);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b), add_s16_sat_hi(uint16 a, uint16 b);
#if SW_GEN >= 430055
extern bit b_FD16_13;
#define F31_GATE   lv_iscl
#define F31_GATE_SET() (lv_iscl = 1)
#else
extern bit b37_FD18_1;
#define F31_GATE   !b37_FD18_1
#define F31_GATE_SET() (b37_FD18_1 = 0)
#endif
extern uint16 v_40902;
extern const uint8 c_vs_iga_is_cor; /* 430069: 0x70DCB */
extern const uint16 c_t_iga_min_ris; /* 430069: 0x708C4 */
extern const uint16 c_t_min_ris; /* 430069: 0x708EC */
void isa_idle_pid_update(void) /* 430069: 0x31C86; name inferred */
{
	sint16 t, s;

	if (opst_idle) {
		if (b_FD34_15) {
			if (!isa_pwm_ctrl_active) {
				if (F31_GATE) {
				if ((sint16)isa_rpm_err_corr >= 0 && eng_rpm_accel <= 0) {
					isa_pwm_ctrl_active = 1;
					isa_rise_delay = 0;
				} else if ((sint16)isa_rpm_err_corr < 0) {
					if (!isa_tracking_min_rpm) {
						if (eng_rpm_accel < 0 && eng_rpm_accel_prev < 0) {
							isa_tracking_min_rpm = 1;
							isa_enable_min_rpm = n_engine;
						}
					} else if (isa_enable_min_rpm + c_n_isapwm_add_on < n_engine) {
						isa_pwm_ctrl_active = 1;
						isa_rise_delay = 0;
						isa_tracking_min_rpm = 0;
					} else if (n_engine < isa_enable_min_rpm)
						isa_enable_min_rpm = n_engine;
				}
				}
			} else if (!F31_GATE)
				isa_ad_limit();
			if (!isa_pwm_ctrl_active && (sint16)idle_rpm_err < 0)
				b_FD36_8 = 1;
			else
				b_FD36_8 = 0;
		} else if (!isa_pwm_ctrl_active) {
			if (F31_GATE) {
			if ((sint16)isa_rpm_err_corr > 0) {
				isa_pwm_ctrl_active = 1;
				isa_rise_delay = 0;
			} else if (idle_entry_pending) {
				if (vs >= c_vs_iga_is_cor)
					isa_rise_delay = c_t_iga_min_ris;
				else
					isa_rise_delay = c_t_min_ris;
				isa_enable_min_rpm = n_engine;
			}
			}
		} else if (!F31_GATE)
			isa_ad_limit();
		if (idle_entry_pending) {
			idle_entry_pending = 0;
			isa_first_idle_update = 1;
			isapwm_mmv_is = isapwm_is;
			isa_ad_stable_cycles_left = c_dyw_cycnr_is;
			isapwm_ad_is = 0;
		}
	} else {
		if (!isa_d_active)
			isa_d_triggered = 0;
		if (opst_start || opst_stop) {
			isapwm_i_is = ov_isapwm_ini_i_st;
			isapwm_p_is = 0;
			isapwm_d_is = 0;
			isapwm_ad_cor_is = isapwm_i_is;
			isa_d_min_timer = 0;
			b_FD36_8 = 0;
			isa_pwm_ctrl_active = 0;
			isa_rise_delay = 0;
			idle_entry_pending = 0;
			F31_GATE_SET();
			x_E192 = 0;
			tps_sp_pvs_add_low_n = 0;
			x_E196 = 0;
			isapwm_pvs_add_low_n = 0;
			x_E19A = 0;
		}
	}
	if (!lv_ct || (sint16)idle_rpm_err > 0) {
		isa_d_active = 0;
		isa_d_min_timer = 0;
	} else if ((n_32_idle < n_max_inf || rpm_from_period < n_end_is) && c_n_grd_min_d > eng_rpm_accel && !isa_d_triggered) {
		isa_d_active = 1;
		isa_d_triggered = 1;
		isa_d_min_timer = c_t_min_d_isa;
	}
	if (isa_d_active) {
		tab_axis_x_u8(ldp_n_grd__isapwm_d_is, (uint8)(eng_rpm_accel + 0x80));
		s = ((uint16)tab_curve_u8(ip_isapwm_d_is__n_grd) << 8) + 0x8000;
	} else
		s = 0;
	if (s < isapwm_d_is) {
		t = isapwm_d_is - (c_isapwm_d_lgrd << (is_ad_tps_shift + 4));
		if (t >= s && t < isapwm_d_is)
			isapwm_d_is = t;
		else
			isapwm_d_is = s;
	} else
		isapwm_d_is = s;
	s = isapwm_i_is;
	if (n_32_idle < n_max_inf && pvs_cor_rpl < c_thr_is) {
		if (!isa_i_boost_applied && c_n_grd_isapwm_i_add > eng_rpm_accel) {
			isapwm_i_is = add_s16_sat_hi(c_isapwm_add_i, isapwm_i_is);
			isa_i_boost_applied = 1;
		}
	} else
		isa_i_boost_applied = 0;
	if (isa_40ms_update) {
		if (opst_idle) {
			if (isa_pwm_ctrl_active) {
				tab_axis_x_u16(ldpm_n_dif_cor_2, isa_rpm_err_corr + 0x8000);
				/* Choose the integral curve by whether the absolute error
				 * has decreased over the last three samples. */
				if (abs_s16_to_u16(idle_rpm_err) >= abs_s16_to_u16(idle_rpm_err_prev_3))
					isapwm_i_is = add_s16_sat(tab_curve_u16(ip_isapwm_neg_i_is__n_dif_kor) + 0x8000, isapwm_i_is);
				else
					isapwm_i_is = add_s16_sat(tab_curve_u16(ip_isapwm_pos_i_is__n_dif_cor) + 0x8000, isapwm_i_is);
			}
			if (vs) {
				if (!isa_first_idle_update) {
					if (!isa_moving_timer_started && !isa_use_moving_i_limits) {
						isa_moving_timer_started = 1;
						isa_max_idle_timer = c_t_max_is;
					}
				} else
					isa_use_moving_i_limits = 1;
			} else
				isa_use_moving_i_limits = 0;
			if (!isa_use_moving_i_limits)
				isapwm_lgrd(isapwm_i_is, c_isapwm_i_min_is, c_isapwm_i_max_is);
			else if (!flag_ac_delay_armed)
				isapwm_lgrd(isapwm_i_is, c_isapwm_vs_i_min_is, c_isapwm_vs_i_max_is);
			else
				isapwm_lgrd(isapwm_i_is, c_isapwm_accin_vs_i_min_is, c_isapwm_accin_vs_i_max_is);
		} else if (!isa_i_boost_applied) {
			if (!flag_ac_delay_armed)
				isapwm_lgrd(isapwm_ad_cor_is, c_isapwm_i_min, c_isapwm_i_max);
			else
				isapwm_lgrd(isapwm_ad_cor_is, c_isapwm_accin_i_min, c_isapwm_accin_i_max);
		}
		if (s > isapwm_i_is && pvs_isa == 0)
			isapwm_i_is = s;
		isa_first_idle_update = 0;
	}
	if (isa_pwm_ctrl_active) {
		tab_axis_x_u16(ldp_n_dif_cor__isapwm_p_is, isa_rpm_err_corr + 0x8000);
		isapwm_p_is = ((uint16)tab_curve_u8(ip_isapwm_p_is__n_dif_cor) << 8) + 0x8000;
	}
	if (!flt_vanos_any) {
		isapwm_is = mulfrac_s16(add_s16_sat(isapwm_p_is, add_s16_sat(isapwm_i_is, isapwm_d_is)), (uint16)isapwm_tco_fac_is << 8);
		isapwm_is = add_s16_sat(isapwm_is, isapwm_is);
	} else {
		isapwm_i_is = 0;
		isapwm_p_is = 0;
		isapwm_d_is = 0;
		isapwm_is = 0;
		isa_d_active = 0;
		isa_d_triggered = 0;
		isa_i_boost_applied = 0;
		isa_d_min_timer = 0;
	}
}

/* isa_start_offset_calc: a signed offset (near curves and maps, -0x8000 / -0x80 centred) chosen by the start state opst_stop/8 and
   b_FD38_6 (cleared here), plus the flag_igk_on corrections, stored to cha_cdn_bat_grd and integrated (add_s32_sat) into the
   long bat_charge_accum, which is kept between c_cha_cdn_bat_min * 1800 and c_cha_cdn_bat_max * 1800 (x_E378 / x_E37C). bat_charge_accum / 128 updates
   bat_charge_hyst when it falls or rises by at least c_cha_cdn_bat_hys * 256, and its high byte bat_charge_cond indexes four near curves
   (acin_n_sp_add_cha_cdn_bat, dri_acin_n_sp_add_cha_cdn_bat, dri_n_sp_add_cha_cdn_bat, n_sp_add_cha_cdn_bat). */
extern uint16 tab_curve_near_u16(uint16 t, uint16 x);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern uint16 div_s32_u16_sat_pos(sint32 a, uint16 b);
extern sint16 cha_cdn_bat_grd; /* 430069: 0x40900 */
extern sint32 x_E378, x_E37C;
extern uint16 acin_n_sp_add_cha_cdn_bat; /* 430069: 0x40908 */
extern uint16 dri_acin_n_sp_add_cha_cdn_bat; /* 430069: 0x4090A */
extern uint16 dri_n_sp_add_cha_cdn_bat; /* 430069: 0x40906 */
extern uint16 n_sp_add_cha_cdn_bat; /* 430069: 0x40904 */
extern const sint8 c_cur_cns; /* 430069: 0x70E26 */
extern const sint8 c_cur_cns_ltg; /* 430069: 0x70E27 */
extern const uint8 c_toil_sub_diag; /* 430069: 0x70D5D */
extern const uint8 c_conf_cru_main_swi; /* 430069: 0x70B1B */
extern const uint8 c_cha_cdn_bat_min; /* 430069: 0x70B12 */
extern const uint8 c_cha_cdn_bat_max; /* 430069: 0x70B11 */
extern const uint8 c_cha_cdn_bat_hys; /* 430069: 0x70B0F */
void isa_start_offset_calc(void) /* 430069: 0x328BE; name inferred */
{
	sint16 a;
	uint16 v;

	if (opst_stop) {
		if (!flag_igk_on)
			a = 0;
		else
			a = c_cur_cns;
	} else if (opst_start || b_FD38_6) {
		b_FD38_6 = 0;
		if (b_FDB2_5)
			a = tab_curve_near_u16(DTAB_4992, c_toil_sub_diag) - 0x8000;
		else
			a = tab_curve_near_u16(DTAB_4992, toil) - 0x8000;
	} else
		a = tab_dcurve_w_u8((const uint8 *)DTAB_499A, n_engine) - 0x80;
	if (flag_igk_on) {
		a += tab_dcurve_b_u8(DTAB_49A2, ecfpwm_igk_off) - 0x80;
		if (b_FD1E_5)
			a += c_cur_cns_ltg;
		if (can_rx_slot1_valid || c_conf_cru_main_swi != 0)
			a += tab_dmap_bb_u8(DTAB_49AA, (uint8)(cal_c_tam_sub + 0x80), vb_adc_raw) - 0x80;
		else
			a += tab_dmap_bb_u8(DTAB_49AA, (uint8)(tam + 0x80), vb_adc_raw) - 0x80;
	}
	cha_cdn_bat_grd = a;
	bat_charge_accum = add_s32_sat(bat_charge_accum, a);
	x_E378 = (uint32)c_cha_cdn_bat_min * 1800;
	x_E37C = (uint32)c_cha_cdn_bat_max * 1800;
	if (x_E378 > (sint32)bat_charge_accum)
		bat_charge_accum = x_E378;
	else if (x_E37C < (sint32)bat_charge_accum)
		bat_charge_accum = x_E37C;
	v = div_s32_u16_sat_pos(bat_charge_accum, 7);
	if (v <= bat_charge_hyst || sub_u16_sat(v, bat_charge_hyst) >= (uint16)c_cha_cdn_bat_hys << 8) {
		bat_charge_hyst = v;
		bat_charge_cond = bat_charge_hyst >> 8;
	}
	acin_n_sp_add_cha_cdn_bat = tab_curve_near_u16(DTAB_4982, bat_charge_cond);
	dri_acin_n_sp_add_cha_cdn_bat = tab_curve_near_u16(DTAB_498A, bat_charge_cond);
	dri_n_sp_add_cha_cdn_bat = tab_curve_near_u16(DTAB_497A, bat_charge_cond);
	n_sp_add_cha_cdn_bat = tab_curve_near_u16(DTAB_4972, bat_charge_cond);
}

extern uint16 i_FD98;

extern const uint16 c_crlc_inc_cat_ecf; /* 430069: 0x700F2 */
extern const uint16 c_crlc_dec_cat_ecf; /* 430069: 0x700EC */
extern const uint16 c_n_max_vb_mmv; /* 430069: 0x707B0 */
extern const uint8 c_crlc_n_sp_min_vb; /* 430069: 0x70B34 */
extern uint16 v_40710;
extern uint16 lerp_u16(uint16 a, uint16 b, uint16 c), f_516E8(uint16 a, uint16 b);

/* fn_1f038.c - a standalone routine (0x1F038) that, unless two status bits
 * are set, raises v_40710 toward teg_dew_acc_dn_b2 through the saturating helper lerp_u16
 * with one of two calibration rates depending on which value is larger.
 * Purpose not otherwise identified, so it keeps its address name. Both programs
 * build from this file; the 037 twin is at 0x1F868. */
void isa_load_slew_update(void) /* 430069: 0x1F038; name inferred */
{
    if (opst_stop) return;
    if (opst_start) return;
    b_FD24_7 = 1;
    if (teg_dew_acc_dn_b2 > v_40710) {
        v_40710 = lerp_u16(v_40710, teg_dew_acc_dn_b2, c_crlc_inc_cat_ecf);
    } else {
        v_40710 = lerp_u16(v_40710, teg_dew_acc_dn_b2, c_crlc_dec_cat_ecf);
    }
}


/* The signed error is target minus measured speed, so overspeed is
   negative. Only that side of the filtered error contributes to the
   correction. Above the fast update limit the history is held and the
   corrected error is cleared. */
extern const uint8 c_n_dif_crlc; /* 430069: 0x70BE3 */
extern const uint8 c_n_dif_fac; /* 430069: 0x70BE4 */
extern const uint8 c_vs_n_end_is; /* 430069: 0x70DEB */
extern const uint8 c_t_n_dif_ast; /* 430069: 0x70CB2 */
extern const sint16 c_n_dif_min_mmv; /* 430069: 0x70E74 */
extern const uint16 c_n_dif_ast; /* 430069: 0x70794 */
extern const uint16 c_n_dif_max_is; /* 430069: 0x70798 */
extern const uint16 c_n_dif_max_vs_is; /* 430069: 0x7079A */
extern uint8 n_dif_clrc_calc; /* 430069: 0x401F8 */
extern uint16 n_sp_is; /* 430069: 0x40878 */
void isa_speed_err_update(void) /* 430069: 0x32114; name inferred */
{
	sint16 m;

	if (n_engine <= isa_fast_update_rpm_limit) {
		idle_rpm_err = n_sp_is - rpm_from_period;
		if (opst_idle) {
			if (i_FD98 == 0) {
				if ((sint16)idle_rpm_err >= 0) {
					n_dif_clrc_calc = 0;
					idle_rpm_err_filter_latched = 0;
				} else if ((sint16)idle_rpm_err_prev_3 >= idle_rpm_err) {
					n_dif_clrc_calc = 0xFF;
					idle_rpm_err_filter_latched = 0;
				} else if (idle_rpm_err_filter_latched || (sint16)idle_rpm_err <= -150) {
					n_dif_clrc_calc = c_n_dif_crlc;
					idle_rpm_err_filter_latched = 1;
				} else
					n_dif_clrc_calc = 0xFF;
				n_dif_mmv += mulfrac_s16(idle_rpm_err - n_dif_mmv, (uint16)n_dif_clrc_calc << 8);
			} else {
				n_dif_mmv = idle_rpm_err;
				idle_rpm_err_filter_latched = 1;
			}
			if ((sint16)n_dif_mmv > 0)
				n_dif_mmv = 0;
			else if (c_n_dif_min_mmv > n_dif_mmv)
				n_dif_mmv = c_n_dif_min_mmv;
		} else {
			n_dif_mmv = 0;
			idle_rpm_err_filter_latched = 1;
		}
		idle_rpm_err_prev_3 = idle_rpm_err_prev_2;
		idle_rpm_err_prev_2 = idle_rpm_err_prev_1;
		idle_rpm_err_prev_1 = idle_rpm_err;
		m = mulfrac_s16(n_dif_mmv, (uint16)c_n_dif_fac << 8);
		isa_rpm_err_corr = idle_rpm_err - m;
		if (vs > c_vs_n_end_is)
			n_end_is = n_sp_is + c_n_dif_max_vs_is - m;
		else
			n_end_is = n_sp_is + c_n_dif_max_is - m;
		if (c_t_n_dif_ast > t_ast)
			n_end_is += c_n_dif_ast;
	} else
		isa_rpm_err_corr = 0;
}


#if SW_GEN >= 430055
extern bit b_FD16_13;
extern uint16 v_40902;
extern const uint16 c_n_dif_min_ris; /* 430069: 0x7079C */
extern uint8 v_4047F;
extern const uint8 c_vs_iga_is_cor; /* 430069: 0x70DCB */
extern const uint16 c_t_iga_min_ris; /* 430069: 0x708C4 */
extern const uint16 c_t_min_ris; /* 430069: 0x708EC */
#define GATE   lv_iscl
#define REF    isa_enable_min_rpm
#define REF_OF c_n_dif_min_ris
#define CNT    vehicle_speed_u8
#define CNT_TH c_vs_iga_is_cor
#define VAL_GE c_t_iga_min_ris
#define VAL_LT c_t_min_ris
#else
extern bit b37_FD18_1;
extern uint16 v37_40882;
extern const uint16 c37_7071C;
extern uint8 v37_40428;
extern const uint8 c37_70CB4;
extern const uint16 c37_7081E, c37_70834;
#define GATE   !b37_FD18_1
#define REF    v37_40882
#define REF_OF c37_7071C
#define CNT    v37_40428
#define CNT_TH c37_70CB4
#define VAL_GE c37_7081E
#define VAL_LT c37_70834
#endif
void isa_load_ref_gate(void) /* 430069: 0x32848; name inferred */
{
    if (GATE) {
        if ((uint16)(REF - REF_OF) <= n_engine)
            goto flag;
    }
    if (CNT >= CNT_TH)
        isa_rise_delay = VAL_GE;
    else
        isa_rise_delay = VAL_LT;
    REF = n_engine;
    return;
flag:
    isa_pwm_ctrl_active = 1;
}

void isa_vb_filter_step(void) /* 430069: 0x3288E; name inferred */
{
	if (n_engine < c_n_max_vb_mmv && !opst_stop && !opst_start)
		vb_mmv = lerp_u16(vb_mmv, (uint16)vb_adc_raw << 8, (uint16)c_crlc_n_sp_min_vb << 8);
}
