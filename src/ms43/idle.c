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
extern const uint8 c_6D60E[];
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
extern const uint8 c_tco_ad_max_is;          /* 430069: 0x70CD5 */
extern const uint8 c_tco_n_sp_add_heat;      /* 430069: 0x70D0F */
extern const uint8 c_tco_n_sp_add_heat_hys;  /* 430069: 0x70D10 */
extern const uint8 c_tia_n_sp_add_heat;      /* 430069: 0x70D49 */
extern const uint8 c_tia_n_sp_add_heat_hys;  /* 430069: 0x70D4A */
extern const uint8 c_vs_max_accin;           /* 430069: 0x70DCE */
extern bit e_F164_6;
extern bit P8_FFD4_2;
extern sint16 v_s16_40856, v_s16_40884;
extern uint16 tps_av; /* 430069: 0xE15E */
extern uint16 CCM4_FF22;
extern uint16 v_40856;
extern uint16 isapwm_cor_isa; /* 430069: 0x40862 */
extern uint16 v_40884;
extern uint16 v_40888;
extern uint8 tia, v_u8_arr_40C6A[];
extern uint8 v_u8_arr_40DD8[], v_40F66[], v_40F7E[], v_40FA6[], v_40FBE[];

extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint16 a, uint16 b);

#if SW_VERSION == 430037
extern bit b37_FD1A_3;
#endif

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
#if SW_VERSION == 430069   /* no cfg_trans_smg variant in 430037 */
    if (cfg_trans_smg)
        return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max && vs == 0 &&
               !(flag_brake_sw || flag_brake_test_sw) && (can_rx_gear_sel == 0 || can_rx_gear_sel == 8);
#endif
    return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max && vs == 0 &&
           !flag_clutch_pressed && (can_rx_gear_sel == 0 ||
#if SW_VERSION == 430037   /* 430037 also accepts state 6 */
                         can_rx_gear_sel == 6 ||
#endif
                         can_rx_gear_sel == 8);
}

/* Decrement v_406E8 and return true while ACR state is 0/5, b_FD54_10 is set, and timer > 0. */
bit idle_acr_flag_timer_dec(void) /* 430069: 0x1CA8A */
{
    if ((ecu_sys_state == 0 || ecu_sys_state == 5) && b_FD54_10 && v_406E8 > 0) {
        v_406E8 = v_406E8 - 1;
        return 1;
    }
    v_406E8 = 0;
    return 0;
}

bit acr_cond_ivvt(void) /* 430069: 0x1CAB2; name inferred */
{
    return !(n_32 < c_acr_diag_ivvt_n_min || n_32 > c_acr_diag_ivvt_n_max || toil < c_acr_diag_ivvt_toil_min || toil > c_acr_diag_ivvt_toil_max) &&
           b_FD38_15 && vs == 0;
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
#if SW_VERSION == 430037
        b37_FD1A_3 = 1;
#endif
        v_40870 = 0x0DAC;
        if (b_FD8C_0 && (flag_acr_abort || !idle_acr_rpm_timer_dec())) {
            b_FD8C_0 = 0;
            v_406E6 = 0;
            b_FDCC_12 = !nzb((uint8)((uint8)sa_pump_relay_cmd ^ 1));
        }
        if (b_FD8C_1 && (flag_acr_abort || !idle_acr_idle_stopped())) {
            b_FD8C_1 = 0;
            fcut_req_ds2_acr = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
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
        if (b_FD8C_6 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_6 = 0;
            b_FDCC_13 = !nzb((uint8)((uint8)b_FDCE_13 ^ 1));
        }
        if (b_FD8C_7 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_7 = 0;
            b_FDCC_6 = !nzb((uint8)((uint8)b_FDCE_6 ^ 1));
        }
        if (b_FD90_3 && (flag_acr_abort || !idle_acr_state_0_or_5())) {
            b_FD90_3 = 0;
            b_FDCC_4 = !nzb((uint8)((uint8)b_FDCE_4 ^ 1));
        }
        if (b_FD8C_8 && (flag_acr_abort || !idle_acr_rpm_below_max())) {
            b_FD8C_8 = 0;
            VSEL(v_40123, ecfpwm_igk_off) = 0;
            VSEL(ecfpwm_igk_off, v_40123) = 0;
            _bfld(CCM4_FF22, CCM_CH2, 0);
            e_F164_6 = 0;
            P8_FFD4_2 = 1;
            b_FD24_10 = 0;
        }
        if (b_FD8C_9 && (flag_acr_abort || !idle_acr_diag_cond_check())) {
            b_FD8C_9 = 0;
            v_408E2 = 0;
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
        v_40870 = 0x09C4;
    if (!b_FD90_0 && !b_FD8C_9 && !b_FD8C_13)
        b_FD1C_13 = 0;
    flag_acr_abort = 0;
}

/* idle_ac_clutch_delay_update (037 0x1C6E8): with cfg_can_egs_present and none of opst_stop, opst_start, ds2_session_active: while flag_ac_req, b_FD9C_7 hold,
   b_FD4A_7 and x_E3CA are clear (430069: and b_FDC0_7) and ac_delay_curve_armed is clear, load x_E3A8 from a curve over n_32
   on the first pass (flag_ac_delay_armed, flag_ac_clutch_on both clear; x_E3AA = 0 when only flag_ac_clutch_on is set) and set flag_ac_delay_armed;
   otherwise load x_E3AA from the second curve when flag_ac_delay_armed and flag_ac_clutch_on are set (else x_E3A8 = 0), clear
   flag_ac_delay_armed and, once x_E3CC is 0, ac_delay_curve_armed. ac_delay_curve_armed is tested and cleared twice in both programs. */
extern bit b_FDC0_7;
extern uint16 x_E3CA;
/* Update A/C clutch engagement delay timers when idle conditions permit. */
void idle_ac_clutch_delay_update(void) /* 430069: 0x1D1B0 */
{
    if (cfg_can_egs_present && !opst_stop && !opst_start && !ds2_session_active) {
#if SW_VERSION == 430069
        if (flag_ac_req && b_FD9C_7 && !b_FD4A_7 && x_E3CA == 0 && !b_FDC0_7) {
#else
        if (flag_ac_req && b_FD9C_7 && !b_FD4A_7 && x_E3CA == 0) {
#endif
            if (ac_delay_curve_armed || ac_delay_curve_armed)
                return;
            if (!flag_ac_delay_armed && !flag_ac_clutch_on) {
                tab_axis_x_u8(VSEL(0x001D01F7, 0x001D01E4), n_32);
                x_E3A8 = tab_curve_u16(VSEL(0x001E153A, 0x001E1284));
            } else if (!flag_ac_delay_armed && flag_ac_clutch_on)
                x_E3AA = 0;
            flag_ac_delay_armed = 1;
        } else {
            if (flag_ac_delay_armed && flag_ac_clutch_on) {
                tab_axis_x_u8(VSEL(0x001D01F7, 0x001D01E4), n_32);
                x_E3AA = tab_curve_u16(VSEL(0x001E1540, 0x001E128A));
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
        if (b_FD9C_7) {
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

/* idle_torque_reserve_calc: idle valve (ISA) duty.  With fault reporting on, the air-mass correction v_408AA (from idle_air_mass_sp and v_40888, the
   map c_6C8E8 over x_E0E6) and the load part v_408A6; the curve value v_408C6 times the map v_401EC gives v_40FF8 (x4,
   saturated).  In the ISA fault / state-4 case (flt_vanos_in_stage/15, ecu_sys_state == 4) without b_FD90_0 the duty idle_tq_reserve is a
   substitute and isapwm_cor_isa a fixed sequence (430069: the v_401F1 state machine while opst_stop); otherwise the duty
   is the sum of the two maps c_6C8C8 / c_6C904, the integrator v_40864 and isapwm_at, limited to 0..0xFFFF.
   Then isapwm_cor_isa is limited and scaled (x_E63A), and b_FD36_4 / v_408D2 follow the duty while opst_idle. */
extern const uint16 c_6C8E8[], c_6C8BC[], c_6C8C8[], c_6C904[];
extern const uint16 c_706D4, c_706E0, c_706E2, c_70722, c_700F4;
extern const uint8 c_70B55, c_70B43, c_70BAD;
extern uint16 v_408A8, v_408AA, v_40898, v_408C6, v_408B2;
extern uint16 v_408D0, x_E05A, x_E2F6;
extern sint16 v_s16_40888, v_s16_40864;
extern uint8 v_401EC, v_401EF, v_401F0;
extern uint16 tab_dmap_bw_u16(const uint16 *t, uint16 x, uint16 y);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern sint16 shl1_s16_sat(sint16 a);
extern sint16 mul_s16_shr12_sat(sint16 a, uint16 b);
extern uint16 slew_up_u16(uint16 a, uint16 b, uint16 c);
extern uint16 slew_down_u16(uint16 a, uint16 b, uint16 c);
extern uint16 f_51BD0(uint16 a, uint16 b);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern void isa_state_slew_up(void), init_v401f0_defaults(void), isa_state_slew_down(void), isa_state_finish(void), idle_set_v401f1_6(void), isa_ad_update(void);

/* idle_air_flow_ctrl_step (430069: 0x30560-0x30FC7; 430037: f37_33A7E 0x33A7E-0x343D1) */
extern uint16 i_FD9C;
extern uint16 v_40858, v_4085A, v_4085C, v_40860, v_40866, v_40868, v_4086A, v_4086C;
extern uint16 v_40872, v_40874, v_40878, v_4087A, v_4087C, v_4087E;
extern sint16 v_s16_40882, v_s16_4088C, v_s16_40894, v_s16_408BA, v_s16_408BC, v_s16_408BE;
extern uint16 v_40896, v_4089C, v_4089E, v_408B4, v_408B6;
extern uint16 v_408C8, v_408CA, v_408CC, v_408E4;
extern uint16 x_E0FE;
extern uint8 v_4007F, v_40101, v_401EB;
extern uint8 v_40405, v_4042F, v_40432, v_40433, v_40437, x_E2AB;
extern const uint16 c_70690, c_706C8, c_706CC, c_706D6, c_706D8, c_706DA, c_706DC, c_706E6, c_706E8;
extern const uint8 c_70B1B, c_70BA8;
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
    #pragma c166cc kcmpany

    if (!opst_start) {
        switch (i_FD9C & 0x0141) {
        case 0x0040:
            w6 = v_40868;
            break;
        case 0x0001:
            v_408C8 = tab_dmap_bw_u16(c_6C928, v_4011C, x_E0FE);
            w6 = add_u16_sat(add_u16_sat(v_40866, v_4085A), v_408C8);
            break;
        case 0x0041:
            v_408C8 = tab_dmap_bw_u16(c_6C928, v_4011C, x_E0FE);
            w6 = add_u16_sat(add_u16_sat(v_40868, v_4085A), v_408C8);
            break;
        case 0x0101:
            v_408CA = tab_dmap_bw_u16(c_6C91C, v_4011C, x_E0FE);
            w6 = add_u16_sat(v_4086A, v_408CA);
            if (vs_filt_u16 >= 0x0180) {
                tab_axis_x_u8(VSEL(0x001D0600, 0x001D059F), (uint8)(uint16)((vs_filt_u16 >> 7) < 0xFF ? (vs_filt_u16 >> 7) : 0xFF));
                tab_axis_y_u16(VSEL(0x001D118E, 0x001D108A), idle_rpm_err - 0x8000);
                w6 = sub_u16_sat(w6, tab_map_u16(VSEL(0x001E28DC, 0x001E2582)));
            }
            break;
        case 0x0141:
            v_408CA = tab_dmap_bw_u16(c_6C91C, v_4011C, x_E0FE);
            w6 = add_u16_sat(v_4086C, v_408CA);
            if (vs_filt_u16 >= 0x0180) {
                tab_axis_x_u8(VSEL(0x001D0600, 0x001D059F), (uint8)(uint16)((vs_filt_u16 >> 7) < 0xFF ? (vs_filt_u16 >> 7) : 0xFF));
                tab_axis_y_u16(VSEL(0x001D118E, 0x001D108A), idle_rpm_err - 0x8000);
                w6 = sub_u16_sat(w6, tab_map_u16(VSEL(0x001E28DC, 0x001E2582)));
            }
            break;
        default:
            w6 = v_40866;
            break;
        }
    } else {
        w6 = 0;
    }

    if (!flag_at_in_gear)
        v_40880 = v_s16_40882 >> 2;
    else
        v_40880 = v_s16_4088C >> 2;
    w6 = add_u16_s16_sat(w6, v_40880);

    if (!flag_at_in_gear && b_FD9C_9 && flag_ac_req && !b_FD9C_10) {
        if (w6 < idle_air_flow_out)
            v_s16_408BC = -v_4087A;
        else
            v_s16_408BC = c_706CC;
    } else if (flag_at_in_gear && !b_FD9C_9 && flag_ac_req && !b_FD9C_10) {
        v_s16_408BC = v_4087C + c_706CC;
    } else if (flag_at_in_gear && !b_FD9C_9 && !flag_ac_req && b_FD9C_10) {
        if (w6 >= idle_air_flow_out)
            v_s16_408BC = v_4087C;
        else
            v_s16_408BC = -c_706CC;
    } else if (!flag_at_in_gear && b_FD9C_9 && !flag_ac_req && b_FD9C_10) {
        v_s16_408BC = -(v_4087A + c_706CC);
    } else if (flag_at_in_gear && !b_FD9C_9) {
        if (w6 >= idle_air_flow_out) {
            if (v_s16_408BC > 0)
                v_s16_408BC = v_4087C + c_706CC;
            else
                v_s16_408BC = v_4087C;
        } else {
            v_s16_408BC = -c_706CC;
        }
    } else if (!flag_at_in_gear && b_FD9C_9) {
        if (w6 < idle_air_flow_out) {
            if (v_s16_408BC < 0)
                v_s16_408BC = -(v_4087A + c_706CC);
            else
                v_s16_408BC = -v_4087A;
        } else {
            v_s16_408BC = c_706CC;
        }
    } else if (flag_ac_req && !b_FD9C_10) {
        if (w6 >= idle_air_flow_out) {
            if (v_s16_408BC > 0)
                v_s16_408BC = v_4087C + c_706CC;
            else
                v_s16_408BC = c_706CC;
        } else {
            v_s16_408BC = -v_4087A;
        }
    } else if (!flag_ac_req && b_FD9C_10) {
        if (w6 < idle_air_flow_out) {
            if (v_s16_408BC < 0)
                v_s16_408BC = -(c_706CC + v_4087A);
            else
                v_s16_408BC = -c_706CC;
        } else {
            v_s16_408BC = v_4087C;
        }
    }

    if (v_s16_408BC != 0) {
        if (v_s16_408BC >= 0) {
            w7 = v_s16_408BC;
            w7 <<= is_ad_tps_shift;
            w7 += idle_air_flow_out;
            if (w7 < w6 && w7 > idle_air_flow_out) {
                idle_air_flow_out = w7;
            } else {
                idle_air_flow_out = w6;
                v_s16_408BC = 0;
            }
        } else {
            w7 = idle_air_flow_out - ((uint16)(-v_s16_408BC) << is_ad_tps_shift);
            if (w7 > w6 && w7 < idle_air_flow_out) {
                idle_air_flow_out = w7;
            } else {
                idle_air_flow_out = w6;
                v_s16_408BC = 0;
            }
        }
    } else {
        idle_air_flow_out = w6;
    }

    idle_air_mass_sp = idle_air_flow_out;
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_40860 + 0x8000);

    if (opst_start) {
        v_408B4 = tab_curve_near_u16(c_6C8E0, v_40433);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_408B4);
    } else if (v_408B4 > 0) {
        v_408B4 = sub_u16_sat(v_408B4, v_40892);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_408B4);
    }

    if (b_FD46_13) {
        if (opst_idle)
            tab_axis_x_u8(VSEL(0x001D05D8, 0x001D0577), (uint8)(v_40878 >> 5));
        else
            tab_axis_x_u8(VSEL(0x001D05D8, 0x001D0577), v_40080);
        v_4089E = tab_curve_u16(VSEL(0x001E277C, 0x001E2422));
        if (b_FD46_13 && !b_FD46_14) {
            v_s16_408BA = tab_curve_u16(VSEL(0x001E2784, 0x001E242A)) + 0x8000;
            b_FD46_14 = 1;
        } else if (v_s16_408BA != 0) {
            if (v_s16_408BA > 0) {
                s8 = v_s16_408BA - (c_706E6 << is_ad_tps_shift);
                if (s8 > 0)
                    v_s16_408BA = s8;
                else
                    v_s16_408BA = 0;
            } else {
                s8 = (c_706E6 << is_ad_tps_shift) + v_s16_408BA;
                if (s8 < 0)
                    v_s16_408BA = s8;
                else
                    v_s16_408BA = 0;
            }
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, add_u16_s16_sat(v_4089E, v_s16_408BA));
    }

    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_4085E);
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_40864);

    if (idle_sp_mode == 6) {
        tab_axis_x_u8(VSEL(0x001D05C1, 0x001D0560), v_40080);
        tab_axis_y_u16(VSEL(0x001D1118, 0x001D1014), v_40874);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(VSEL(0x001E25FC, 0x001E22A2)));
    }
    if (idle_sp_mode == 5) {
        if (flag_at_in_gear)
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_dcurve_w_u16(c_6C8FC, v_408E4));
        else
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_dcurve_w_u16(c_6C8F4, v_408E4));
    }
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_41158);

    if (idle_sp_mode == 1 || idle_sp_mode == 2 || idle_sp_mode == 3
#if SW_VERSION != 430037
        || idle_sp_mode == 9
#endif
        || idle_sp_mode == 4) {
        tab_axis_x_u8(VSEL(0x001D0594, 0x001D0538), v_40433);
        tab_axis_y_u16(VSEL(0x001D10E4, 0x001D0FE0), v_40872);
        if (!flag_at_in_gear)
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(VSEL(0x001E2458, 0x001E2106)));
        else
            idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, tab_map_u16(VSEL(0x001E2558, 0x001E2206)));
    }

    if (opst_idle) {
        w7 = x_E2AB;
        w7 += (uint16)v_40437 - 0x80;
        if (w7 >= 0x8000)
            w7 = 0;
        else if (w7 > 0x80)
            w7 = 0x80;
    } else {
        w7 = x_E2AB;
    }

    if (v_4089A != 0 || w7 != 0) {
        tab_axis_x_u8(VSEL(0x001D0594, 0x001D0538), v_40433);
        tab_axis_y_u8(VSEL(0x001D059D, 0x001D0541), (uint8)w7);
        w9 = tab_map_u16(VSEL(0x001E24C8, 0x001E2176));
        if (w9 >= v_4089A || ((vanos_in_timer_done || vanos_ex_timer_done || flag_iga_overrun_act) && (opst_puc || opst_overrun))) {
            v_4089A = w9;
        } else {
            w7 = sub_u16_sat(v_4089A, tab_curve_u16(VSEL(0x001E24B8, 0x001E2166)) << is_ad_tps_shift);
            if (w7 <= w9)
                v_4089A = w9;
            else
                v_4089A = w7;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_4089A);
    }

    if (v_40858 > 0) {
        if (!flag_clutch_pressed && (opst_overrun || opst_puc)) {
            if (!b_FD34_13)
                v_40858 = sub_u16_sat(v_40858, c_706E8 << is_ad_tps_shift);
        } else {
            v_40858 = 0;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_40858);
    }

    if (cfg_o2_dn_present) {
        w7 = c_706D8 << is_ad_tps_shift;
        if (absdiff_u16(v_4085C, v_4089C) < w7) {
            v_4089C = v_4085C;
        } else if (v_4085C < v_4089C) {
            v_4089C -= w7;
        } else {
            v_4089C += w7;
        }
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_4089C);
    }

#if SW_VERSION != 430037
    if (b_FD20_4) {
        w7 = tab_curve_near_u16(c_6C934, v_4007F);
        if (b_FD36_5 && w7 > v_408CC) {
            v_408CC = add_u16_sat(v_408CC, c_706DA << is_ad_tps_shift);
        } else {
            v_408CC = w7;
            b_FD36_5 = 0;
        }
    } else {
        b_FD36_5 = 1;
        if (v_408CC > 0)
            v_408CC = sub_u16_sat(v_408CC, c_706DA << is_ad_tps_shift);
    }
    idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_408CC);

    if (i_FB57 == 1) {
        v_40896 = add_s16_sat_hi(tab_curve_near_u16(c_6C93C, v_40433),
                                 tab_dmap_ww_u16(c_6C944, vs_filt_u16, idle_rpm_err + 0x8000) - 0x8000);
    } else {
        v_40896 = f_515D6(v_40896, c_706D6 << is_ad_tps_shift);
    }
    idle_air_mass_sp = add_u16_s16_sat(idle_air_mass_sp, v_40896);

    if (b_FD1E_5)
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, c_706DC);

    if (b_FD22_0) {
        v_408CE = tab_dmap_wb_u16(c_6C950, x_E1AC + 0x8000, v_4042F);
        idle_air_mass_sp = add_u16_sat(idle_air_mass_sp, v_408CE);
    } else {
        v_408CE = 0;
    }

#endif

    if (flag_ac_delay_armed) {
        if (can_rx_slot1_valid || c_70B1B != 0)
            w9 = tab_dmap_bb_u16(c_6C8D4, v_401EB, (uint8)(clamp_s16((((uint16)v_40432 * 3) >> 2) - 0x30, -0x30, 0x7F) + 0x80));
        else
            w9 = tab_dmap_bb_u16(c_6C8D4, v_401EB, (uint8)(v_40101 + 0x80));

        if (!b_FD9C_11) {
            v_408AE = w9;
            v_408B6 = c_70690;
        } else {
            if (w9 > v_408AE) {
                w7 = ((uint16)c_70BA8 << is_ad_tps_shift) + v_408AE;
                if (w7 < w9 && w7 > v_408AE)
                    v_408AE = w7;
                else
                    v_408AE = w9;
            } else {
                w7 = v_408AE - ((uint16)c_70BA8 << is_ad_tps_shift);
                if (w7 > w9 && w7 < v_408AE)
                    v_408AE = w7;
                else
                    v_408AE = w9;
            }
            if (v_408B6 < 0xFFFF) {
                tab_axis_x_u16(VSEL(0x001D0EF2, 0x001D0E24), x_E0E6);
                v_408B6 = add_u16_sat(v_408B6, tab_curve_u16(VSEL(0x001E2278, 0x001E1F6A)) << is_ad_tps_shift);
            }
        }

        tab_axis_y_u8(VSEL(0x001D0573, 0x001D051C), v_40405);
        if (opst_idle)
            tab_axis_x_u16(VSEL(0x001D10B0, 0x001D0FBA), v_40878);
        else
            tab_axis_x_u16(VSEL(0x001D10B0, 0x001D0FBA), x_E0E6);
        v_408AC = mulfrac_u16(
            mul_u16_shr12_sat(add_u16_s16_sat(v_408AE, v_s16_40894 >> 2), tab_map_u16(VSEL(0x001E230C, 0x001E1FF6))),
            v_408B6);

        if (!b_FD9C_11) {
            tab_axis_y_u8(VSEL(0x001D0217, 0x001D0200), v_401EB);
            v_s16_408BE = tab_map_u16(VSEL(0x001E233C, 0x001E2026)) + 0x8000;
        } else if (v_s16_408BE != 0) {
            if (v_s16_408BE > 0) {
                s8 = v_s16_408BE - (c_706C8 << is_ad_tps_shift);
                if (s8 > 0)
                    v_s16_408BE = s8;
                else
                    v_s16_408BE = 0;
            } else {
                s8 = (c_706C8 << is_ad_tps_shift) + v_s16_408BE;
                if (s8 < 0)
                    v_s16_408BE = s8;
                else
                    v_s16_408BE = 0;
            }
        }

        v_408AC = add_u16_s16_sat(v_408AC, v_s16_408BE);
        v_408AC = mul_u16_q15_sat(v_408AC, v_4087E);
        v_408AC = mulfrac_u16(v_408AC, tab_dmap_ww_u16(c_6C910, v_41008, x_E0E6));
    } else {
        v_408AC = 0;
    }
}

#if SW_VERSION == 430069
#pragma c166cc swtab 6C95C
#endif
/* Compute idle torque reserve and air-mass target v_408AA. */
void idle_torque_reserve_calc(void) /* 430069: 0x30FC8 */
{
    uint16 t;
    sint32 s;

    if (flag_igk_on) {
        v_408AA = v_408A8 = add_u16_s16_sat(idle_air_mass_sp, v_s16_40888 >> 2);
        t = tab_dmap_ww_u16(c_6C8E8, x_E0E6, v_408A8);
        v_408AA = mul_u16_shr12_sat(v_408AA, add_u16_s16_sat(t, mul_s16_shr12_sat(div_frac_s16_sat(
            shl1_s16_sat(f_51B8E(c_70B55, mul_u16_shr13_sat(c_70B55, x_E05A))), x_E05A), t)));
        v_40898 = tab_dmap_ww_u16(c_6C8BC, v_41008, x_E0E6);
        v_408A4 = mulfrac_u16(v_408AA, v_40898);
        v_408A6 = add_u16_sat(v_408A4, v_408AC);
    } else
        v_408A6 = 0;
    tab_axis_x_u16(AX_v_408A6, v_408A6);
    v_408C6 = tab_curve_u16(TB_v_408C6);
    tab_axis_x_u16(AX_v_41008, v_41008);
    tab_axis_y_u8(AX_v_40080, v_40080);
    v_401EC = tab_map_u8(TB_v_401EC);
    v_40FF8 = mulfrac_u16((uint16)v_401EC << 8, v_408C6);
    if (v_40FF8 <= 0x3FFF)
        v_40FF8 = v_40FF8 << 2;
    else
        v_40FF8 = 0xFFFF;
    if ((flt_vanos_in_stage || flt_vanos_ex_stage || ecu_sys_state == 4) && !b_FD90_0) {
        v_408B2 = 0;
        if ((flt_vanos_ex_stage && (uint8)(v_40151 & 2) && !flt_vanos_in_stage) || (flt_vanos_in_stage && (uint8)(v_40150 & 5) && !flt_vanos_ex_stage))
            idle_tq_reserve = c_706D4;
        else if (flt_vanos_in_stage && (uint8)(v_40150 & 2) && !flt_vanos_ex_stage)
            idle_tq_reserve = 0;
        else
            idle_tq_reserve = v_406AA;
#if SW_VERSION == 430037   /* no state machine: opst_stop also gives 0 */
        if ((flt_vanos_ex_stage && (uint8)(v_40151 & 5) && !flt_vanos_in_stage) || opst_stop)
            isapwm_cor_isa = 0;
        else
            isapwm_tps_cor();
#else
        if (flt_vanos_ex_stage && (uint8)(v_40151 & 5) && !flt_vanos_in_stage)
            isapwm_cor_isa = 0;
        else if (opst_stop) {
            switch (v_401F1) {
            case 0:
                v_408D0 = isapwm_cor_isa;
                break;
            case 1:
                if ((v_401EF = c_70B43) == 0)
                    idle_set_v401f1_6();
                else
                    isa_state_slew_up();
                break;
            case 2:
                if (v_408D0 == c_706E0)
                    init_v401f0_defaults();
                else
                    v_408D0 = slew_up_u16(c_706E0, v_408D0, c_70722);
                break;
            case 3:
                if (v_401F0 >= 1)
                    v_401F0 = v_401F0 - 1;
                else
                    v_401F0 = 0;
                if (v_401F0 == 0)
                    isa_state_slew_down();
                break;
            case 4:
                if (v_408D0 == c_706E2)
                    isa_state_finish();
                else
                    v_408D0 = slew_down_u16(c_706E2, v_408D0, c_70722);
                break;
            case 5:
                if (v_401F0 >= 1)
                    v_401F0 = v_401F0 - 1;
                else
                    v_401F0 = 0;
                if (v_401F0 == 0) {
                    if (v_401EF == 0)
                        idle_set_v401f1_6();
                    else
                        isa_state_slew_up();
                }
                break;
            case 6:
                v_408D0 = 0;
                break;
            }
            tab_axis_x_u8(ldpm_vb_1, vb);
            isapwm_cor_isa = mul_u16_q15_sat(v_408D0, (uint16)tab_curve_u8(ip_fac_isapwm_vb__vb) << 8);
        } else
            isapwm_tps_cor();
#endif
    } else {
        if (opst_start || opst_stop) {
            s = (uint32)tab_dmap_bw_u16(c_6C8C8, tco, x_E0E6);
            s += (uint32)tab_dmap_bw_u16(c_6C904, (uint8)(amb_press_norm >> 8), x_E0E6);
            s += ((sint32)v_s16_40864 << 1) << 1;   /* times 4 as two doublings (add/addc), as stock */
            s -= 0x8000;
            if (cfg_trans_auto && !flag_at_in_gear)
                s += ((uint32)isapwm_at << 1) << 1;
            idle_tq_reserve = v_408B2 = s > 0xFFFF ? 0xFFFF : s < 0 ? 0 : (uint16)s;
        } else {
            idle_tq_reserve = v_406AA;
            v_408B2 = 0;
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
            v_408D2 = lerp_u16(v_408D2, idle_tq_reserve, c_700F4);
            if (f_51BD0(idle_tq_reserve, v_408D2) < (uint16)c_70BAD << 8)
                b_FD36_4 = 1;
            else {
                b_FD36_4 = 0;
                v_408D2 = idle_tq_reserve;
            }
        }
        isa_ad_update();
    }
    v_401F7 = idle_sp_mode;
    b_FD9C_9 = flag_at_in_gear;
    b_FD9C_10 = flag_ac_req;
    b_FD9C_11 = flag_ac_delay_armed;
    tab_axis_x_u16(AX_v_4086E, idle_tq_reserve);
    x_E2F6 = (uint16)tab_curve_u8(TB_x_E2F6) << 1;
}
#if SW_VERSION == 430069
#pragma c166cc swtab off
#endif

void isa_diag(void) /* 430069: 0x313E8; name inferred */
{
    v_40870 = 0x09C4;
    idle_tq_reserve = 0;
    isapwm_cor_isa = 0;
    v_408BC = 0;
    idle_air_flow_out = 0;
    idle_air_mass_sp = 0;
    v_408A4 = 0;
    v_408A6 = 0;
    v_40880 = 0;
    v_40888 = 0;
    v_4088E = 0;
    isapwm_tia_fac = 0x0080;
    v_408AC = 0;
    v_408AE = 0;
    v_408BE = 0;
    v_4089A = 0;
    v_408BA = 0;
    v_40FF8 = 0;
    v_408FA = n_sp_is;
    idle_rpm_err = 0;
    v_408D6 = 0;
    v_408D8 = 0;
    v_408DA = 0;
    isa_rpm_err_corr = 0;
    v_408DC = 0;
    v_40890 = 0;
    v_40856 = 0;
    v_4088A = 0;
    isa_pwm_ctrl_active = 0;
    b_FD36_10 = 0;
    b_FD36_11 = 0;
    b_FD36_12 = 0;
    b_FD36_13 = 0;
    b_FD36_14 = 0;
    b_FD34_14 = 0;
    b_FD34_15 = 0;
    b_FD36_15 = 0;
    b_FD38_0 = 0;
    b_FD38_1 = 0;
    b_FD9C_9 = flag_at_in_gear;
    b_FD9C_10 = flag_ac_req;
    b_FD9C_11 = flag_ac_delay_armed;
    x_E084 = 0;
    v_408C0 = 0;
    b_FD34_11 = 0;
    fmon_report(FMON_REC(FLT_064), c_6D60E);
    b_FDBA_0 = fmon_fault_active;
    if (FMON(FLT_064).st & FMON_ST_TESTED)
        FLT_CLR(v_410E0, FLT_064);
    tab_axis_x_u8(ldpm_isapwm_1, 0);
    v_408C2 = tab_curve_u16(ip_tqi_min_isa_diag__isapwm) - OFS16_ZERO;
    v_408C4 = tab_curve_u16(ip_tqi_max_isa_diag__isapwm) - OFS16_ZERO;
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
    v_401F7 = 0;
#if SW_VERSION == 430069
    v_401F1 = 0;
    x_E434 = 0;
#endif
}

sint16 isa_tco_cor(sint16 a, sint16 lo, sint16 hi, uint8 m) /* 430069: 0x3163E; name inferred */
{
    if (!flt_tps_plaus && !flt_vanos_any && !b_FD26_13 && !flt_maf_sensor && !flt_tia_plaus && !flt_tco_plaus && !flt_o2_up_b1_stuck &&
        !flt_o2_up_b2_stuck && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
        m < tco && tco < c_tco_ad_max_is && vs == 0 && !flt_vs_sensor && !b_FDBA_1 && !flt_cp_valve_stage &&
        v_401F7 != 6 &&
#if SW_VERSION == 430069
        v_401F7 != 9 && v_408CE <= c_isapwm_pste_add_max && v_40849 >= c_iga_pste_add_min &&
#endif
        !flt_cp_purge_flow &&
        !b_FD2A_4 && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6)
    {
        a = add_s16_sat(a, mulfrac_s16(v_40886, (uint16)c_crlc_ad_is << 8));
        if (a < lo)
            a = lo;
        else if (a > hi)
            a = hi;
        if (!opst_idle)
            v_40884 = mulfrac_s16(div_frac_s16_sat(v_40886, (uint16)isapwm_tco_fac_is << 8) >> 1, (U8_MAX - c_crlc_ad_is) << 8);
    } else if (!opst_idle)
        v_40884 = div_frac_s16_sat(v_40886, (uint16)isapwm_tco_fac_is << 8) >> 1;
    v_40886 = 0;
    return a;
}

void isapwm_tps_cor(void) /* 430069: 0x31B54; name inferred */
{
    if (b_FD14_15 || b_FD16_1) {
        tab_axis_x_u16(ldp_tps_av__fac_tps_isa, tps_av);
        v_408A2 = mul_u16_shr8_sat(sub_u16_sat(tps_sp_cmd, tps_slew_filt) << 2, (uint16)tab_curve_u8(ip_fac_tps_isa__tps_av) << 7);
    } else {
        v_408A2 = 0;
    }
    isapwm_tps = sub_u16_sat(v_406AA, v_408A2);
    tab_axis_x_u16(ldp_isapwm_tps__isapwm_cor_isa, isapwm_tps);
    isapwm_cor_isa = tab_curve_u16(ip_isapwm_cor_isa__isapwm_tps);
    tab_axis_x_u8(ldpm_vb_1, vb);
    isapwm_cor_isa = mul_u16_q15_sat(isapwm_cor_isa, (uint16)tab_curve_u8(ip_fac_isapwm_vb__vb) << 8);
}

void isapwm_i_limit(void) /* 430069: 0x320EA; name inferred */
{
    if (c_isapwm_i_min > v_s16_40856)
        v_s16_40884 = c_isapwm_i_min;
    else if (c_isapwm_i_max < v_s16_40856)
        v_s16_40884 = c_isapwm_i_max;
    else
        v_s16_40884 = v_s16_40856;
}

/* idle_rpm_setpoint_calc (037 0x354A2): idle speed setpoint. The base setpoint (n_sp_is and its drive / A/C variants, chosen
   by i_FD9C bits 6 and 8) is slewed into v_408FA and offset by v_408E6. Five additions follow, each a slewed term:
   v_40910 (start-up lift from a map over tco_st and km_ctr, held while b_FD38_9, reduced every 10 calls), v_40916
   (a heating lift while opst_idle and flag_clutch_pressed hold at low speed), v_4091A (add-heat requests while flag_idle_heat_req),
   v_4091E (once v_40910 has gone to 0) and, in 430069, v_40922 (from x_E1AC and toil while b_FD22_0). The largest
   (v_40924, its source in idle_sp_mode: 1, 2, 3, 5, 9) is added; a battery-voltage floor (v_40874, source 6), then the
   overrides of b_FD8C_9 (8), the b_FD10_6/b_FD10_7 condition (4) and vanos_bank_a_state == 3 (7) give v_40878 (r.p.m. / 4). */
extern bit b_FD36_6;
extern bit b_FD38_3, b_FD38_4, b_FD38_5, b_FD38_8, b_FD38_9, b_FD38_10, b_FD38_11;
extern uint16 i_FD9C, x_E384;
extern uint8 v_401D5, v_401F5;
extern uint16 v_40872, v_40874, v_40878, v_408E4, v_40904, v_40906, v_40908, v_4090A, v_4090E, v_40910, v_40912;
extern uint16 v_40914, v_40916, v_40918, v_4091A, v_4091C, v_4091E, v_40920, v_40922, v_40924;
extern const uint8 c_70B54, c_70C22, c_70C23, c_70C24, c_70C25, c_70C99, c_70DCA, c_70DD4, c_70DD5;
extern const uint16 c_707BA, c_707BC, c_708D6;
extern uint16 slew_u16(uint16 t, uint16 v, uint16 d);
extern uint8 tab_dcurve_b_u8(uint16 t, uint8 x);
/* Compute target idle speed setpoint with A/C and drive-state slew. */
void idle_rpm_setpoint_calc(void) /* 430069: 0x32230 */
{
    uint16 b, a;
    switch (i_FD9C & 0x0140) {
    case 0x0100:
        if (!opst_idle || !b_FD38_8)
            a = dri_n_sp_is;
        else
            a = dri_acin_n_sp_is;
        break;
    case 0x0040:
        a = acin_n_sp_is;
        b_FD38_8 = 0;
        break;
    case 0x0140:
        a = dri_acin_n_sp_is;
        if (opst_idle)
            b_FD38_8 = 1;
        break;
    default:
        a = n_sp_is;
        b_FD38_8 = 0;
        break;
    }
    v_408FA = slew_u16(a, v_408FA, c_70C25);
    b = add_u16_s16_sat(v_408FA, v_408E6);
    if (vs > c_70DD4)
        b_FD38_9 = 0;
    if (b_FD38_9) {
        if (!b_FD38_4) {
            if (v_401F9 > c_70C99 || vs > c_70DD5 || x_E384 > c_708D6) {
                b_FD38_4 = 1;
                b_FD38_5 = 1;
                v_40912 = c_70C24;
                v_401F5 = 9;
            }
        }
        if (v_401F5 == 0) {
            tab_axis_x_u8(VSEL(0x001D02F9, 0x001D02BF), tco_st);
            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
            if (flag_at_in_gear)
                v_4090E = tab_map_u16(VSEL(0x001E1F1C, 0x001E1C0E));
            else
                v_4090E = tab_map_u16(VSEL(0x001E35D4, 0x001E3088));
            if (b_FD38_4) {
                v_4090E = mulfrac_u16(v_4090E, (uint16)c_70B54 << 8);
                if (b_FD38_5)
                    v_401F5 = 9;
            }
            if (v_40910 > v_4090E) {
                v_40910 = sub_u16_sat(v_40910, v_40912);
                if (v_40910 <= v_4090E) {
                    v_40910 = v_4090E;
                    v_40912 = (uint16)c_70C25 << 3;
                    b_FD38_5 = 0;
                }
            } else {
                v_40910 = add_u16_sat(v_40910, v_40912);
                if (v_40910 >= v_4090E) {
                    v_40910 = v_4090E;
                    v_40912 = (uint16)c_70C25 << 3;
                    b_FD38_5 = 0;
                }
            }
        } else
            v_401F5--;
    } else {
        v_4090E = 0;
        if (v_401F5 == 0) {
            v_40910 = sub_u16_sat(v_40910, n_sp_lgrd_ch_2);
            v_401F5 = 9;
        } else
            v_401F5--;
    }
    if (opst_idle && flag_clutch_pressed && VSEL(vs < c_70DCA, vs == 0) && !b_FDC4_2 &&
        ((uint16)tab_dcurve_b_u8(VSEL(0x496A, 0x473C), tco_st) << 5) < t_ast) {
        if (!b_FD38_3) {
            b_FD38_3 = 1;
            tab_axis_x_u8(VSEL(0x001D04C7, 0x001D0483), toil);
#if SW_VERSION == 430037
            v_40914 = tab_curve_u16(0x001E30D4);
            v_401D5 = tab_curve_u8(0x001D2E2E);
#else
            if (cfg_trans_smg) {
                v_401D5 = tab_curve_u8(0x001D2E1F);
                v_40914 = tab_curve_u16(0x001E362C);
            } else {
                v_401D5 = tab_curve_u8(0x001D2E19);
                v_40914 = tab_curve_u16(0x001E3620);
            }
#endif
        }
        if (v_40924 < v_40914)
            v_40916 = slew_u16(v_40914, v_40924, c_70C23);
        else
            v_40916 = v_40914;
    } else {
        b_FD38_3 = 0;
        v_40914 = 0;
        if (c_70C22 <= v_40916)
            v_40916 -= c_70C22;
        else
            v_40916 = 0;
    }
    if (flag_idle_heat_req) {
        b_FD36_6 = 1;
        if (flag_at_in_gear) {
            if (flag_ac_req)
                a = dri_acin_n_sp_add_heat << 3;
            else
                a = dri_n_sp_add_heat << 3;
        } else {
            b_FD38_11 = 0;
            if (flag_ac_req)
                a = acin_n_sp_add_heat << 3;
            else
                a = n_sp_add_heat << 3;
        }
        if (a >= v_4091A) {
            if ((!opst_idle && vs > 0) || !b_FD38_11) {
                v_40918 = a;
                b_FD38_11 = 0;
            }
            if (v_40924 < v_40918) {
                v_4091A = slew_u16(v_40918, v_40924, (uint16)c_70C25 << 3);
                if (v_4091A == v_40918)
                    b_FD38_11 = flag_at_in_gear;
            } else {
                v_4091A = slew_u16(v_40918, v_4091A, (uint16)c_70C25 << 3);
                b_FD38_11 = flag_at_in_gear;
            }
        } else {
            v_40918 = a;
            v_4091A = slew_u16(v_40918, v_4091A, (uint16)c_70C25 << 3);
            b_FD38_11 = flag_at_in_gear;
        }
    } else {
        v_40918 = 0;
        b_FD38_11 = flag_at_in_gear;
        if (((uint16)c_70C25 << 3) <= v_4091A)
            v_4091A -= (uint16)c_70C25 << 3;
        else
            v_4091A = 0;
    }
    if (v_40910 == 0) {
        if (flag_at_in_gear) {
            if (flag_ac_req)
                a = v_4090A;
            else
                a = v_40906;
        } else {
            b_FD38_10 = 0;
            if (flag_ac_req)
                a = v_40908;
            else
                a = v_40904;
        }
    } else {
        a = 0;
        b_FD38_10 = flag_at_in_gear;
    }
    if (a >= v_4091E) {
        if ((!opst_idle && vs > 0) || !b_FD38_10) {
            v_4091C = a;
            b_FD38_10 = 0;
        }
        if (v_40924 < v_4091C) {
            v_4091E = slew_u16(v_4091C, v_40924, (uint16)c_70C25 << 3);
            if (v_4091E == v_4091C)
                b_FD38_10 = flag_at_in_gear;
        } else {
            v_4091E = slew_u16(v_4091C, v_4091E, (uint16)c_70C25 << 3);
            b_FD38_10 = flag_at_in_gear;
        }
    } else {
        v_4091C = a;
        v_4091E = slew_u16(v_4091C, v_4091E, (uint16)c_70C25 << 3);
        b_FD38_10 = flag_at_in_gear;
    }
#if SW_VERSION == 430069
    if (b_FD22_0) {
        v_40920 = tab_dmap_wb_u16(0x49B6, x_E1AC + 0x8000, toil);
        if (v_40920 >= v_40922) {
            if (v_40924 < v_40920)
                v_40922 = slew_u16(v_40920, v_40924, (uint16)c_70C25 << 3);
            else
                v_40922 = slew_u16(v_40920, v_40922, (uint16)c_70C25 << 3);
        } else
            v_40922 = slew_u16(v_40920, v_40922, (uint16)c_70C25 << 3);
    } else
        v_40920 = 0;
#endif
    v_40924 = 0;
    idle_sp_mode = 0;
    if (v_40910 > 0) {
        v_40924 = v_40910;
        idle_sp_mode = 1;
    }
    if (v_40916 > v_40924) {
        v_40924 = v_40916;
        idle_sp_mode = 2;
    }
    if (v_4091A > v_40924) {
        v_40924 = v_4091A;
        idle_sp_mode = 3;
    }
    if (v_4091E > v_40924) {
        v_40924 = v_4091E;
        idle_sp_mode = 5;
    }
#if SW_VERSION == 430069
    if (v_40922 > v_40924) {
        v_40924 = v_40922;
        idle_sp_mode = 9;
    }
#endif
    if (idle_sp_mode == 5) {
        v_40872 = 0;
        v_408E4 = v_40924 >> 3;
    } else {
        v_40872 = v_40924 >> 3;
        v_408E4 = 0;
    }
    b = add_u16_sat(b, v_40924 >> 3);
    tab_axis_x_u8_idx(0x001D003D, (uint8)(v_408F8 >> 8));
    if (flag_at_in_gear)
        a = tab_curve_u16_idx(VSEL(0x001E1206, 0x001E1000));
    else
        a = tab_curve_u16_idx(VSEL(0x001E1276, 0x001E1070));
    if (a > b) {
        if (!flag_at_in_gear || (flag_at_in_gear && !opst_idle && vs > 0)) {
            v_40874 += c_70C25;
            a -= b;
            if (a < v_40874)
                v_40874 = a;
        }
        if (v_40874 != 0) {
            b = add_u16_sat(b, v_40874);
            idle_sp_mode = 6;
        }
    } else
        v_40874 = sub_u16_sat(v_40874, c_70C25);
    b >>= 2;
    if (b_FD8C_9) {
        v_40878 = v_408E2;
        idle_sp_mode = 8;
    } else if (b_FD10_6 && b_FD10_7 && !(flag_brake_sw | flag_brake_test_sw) && !flt_brake_sw_plaus) {
        a = sub_u16_sat(c_707BC, b) << 2;
        if (a > v_40872)
            v_40872 = a;
        v_40878 = c_707BC;
        idle_sp_mode = 4;
    } else if (vanos_bank_a_state == 3 && b < c_707BA) {
        v_40878 = c_707BA;
        idle_sp_mode = 7;
    } else
        v_40878 = b;
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void idle_n_sp_heat(void) /* 430069: 0x32B4A; name inferred */
{
    if (!flag_idle_heat_req) {
        if (tco_st < c_tco_n_sp_add_heat || tia < c_tia_n_sp_add_heat)
            flag_idle_heat_req = 1;
    } else if (v_406FA >= c_t_es_heat &&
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
    if (a > v_s16_40856) {
        t = (c_isapwm_lgrd << 6) + v_s16_40856;
        if (t < a && t > v_s16_40856)
            v_s16_40856 = t;
        else
            v_s16_40856 = a;
    } else if (a < v_s16_40856) {
        t = v_s16_40856 - (c_isapwm_lgrd << 6);
        if (t > a && t < v_s16_40856)
            v_s16_40856 = t;
        else
            v_s16_40856 = a;
    }
}

#if SW_VERSION == 430069
extern uint8 v_401F1;
/* isa_state_slew_up / isa_state_slew_down: step v_408D0 toward c_706E0 (slew_up_u16) or c_706E2 (slew_down_u16) by c_70722 and set the state
   v_401F1 to 2 / 4; isa_state_slew_up also counts v_401EF down to 0 */
extern uint16 slew_up_u16(uint16 target, uint16 v, uint16 step), slew_down_u16(uint16 target, uint16 v, uint16 step);
extern const uint16 c_706E0, c_706E2, c_70722;
extern uint16 v_408D0;
extern uint8 v_401EF;
void isa_state_slew_up(void) /* 430069: 0x31C12; name inferred */
{
    if (v_401EF >= 1)
        v_401EF = v_401EF - 1;
    else
        v_401EF = 0;
    v_408D0 = slew_up_u16(c_706E0, v_408D0, c_70722);
    v_401F1 = 2;
}

void isa_state_slew_down(void) /* 430069: 0x31C52; name inferred */
{
    v_408D0 = slew_down_u16(c_706E2, v_408D0, c_70722);
    v_401F1 = 4;
}

/* isa_state_finish: the same state step's end: load the count v_401F0 from c_70C9C and set the state v_401F1 to 5 */
extern uint8 v_401F0;
extern const uint8 c_70C9C;
void isa_state_finish(void) /* 430069: 0x31C6E; name inferred */
{
    v_401F0 = c_70C9C;
    v_401F1 = 5;
}
#endif

extern uint16 x_E0E4;
extern const sint8 c_70E3C;
/* isa_adapt_limit_diag: while the enable conditions hold, track v_408C0 (lerp_s16 towards x_E084) against the limits v_408C2/v_408C4
   with fault 64 reported, and move the limits towards their curves over v_4086F; b_FD34_11 = conditions held. */
extern uint8 v_40405, v_408A1, v_401F2, v_4086F;
extern const uint8 c_70BEC, c_70C3C, c_70BAA, c_70BA9, c_70B32, c_6D60E[];
extern const uint16 c_7095E, c_709CA;
extern sint16 v_s16_408C2, v_s16_408C4;
void isa_adapt_limit_diag(void) /* 430069: 0x317D8; name inferred */
{
	sint16 t;

	if (!flt_maf_sensor && !flt_vanos_any && !flt_tia_plaus && !(flt_tps_ch1_latch && flt_tps_ch2_latch) && n_32 > c_70BEC && v_40405 < c_70C3C &&
	    v_408A1 > c_70BAA && v_408A1 < c_70BA9 && abs_s16_to_u16(v_41174) < c_7095E && b_FD36_0 && b_FD34_12) {
		if (b_FD34_11) {
#if SW_VERSION == 430037   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
			v_408C0 = lerp_u16(v_408C0 + OFS16_ZERO, x_E084 + OFS16_ZERO, (uint16)c_70B32 << 8) + OFS16_ZERO;
#else
			v_408C0 = lerp_s16(v_408C0, x_E084, (uint16)c_70B32 << 8);
#endif
			if ((sint16)v_408C0 > (sint16)v_408C4)
				fmon_fault_type = 1;
			else if ((sint16)v_408C0 < (sint16)v_408C2)
				fmon_fault_type = 2;
			v_401F2 = maf_kgh >> 4;
			fmon_report(FMON_REC(FLT_064), c_6D60E);
			b_FDBA_0 = fmon_fault_active;
			if (FMON(FLT_064).st & FMON_ST_TESTED)
				FLT_CLR(v_410E0, FLT_064);
		}
		tab_axis_x_u8(TB_f317D8_1, v_4086F);
		t = tab_curve_u16(TB_f317D8_2) - 0x8000;
		v_408C2 = add_s16_sat(v_408C2, c_709CA);
		if (t <= v_s16_408C2)
			v_408C2 = t;
		t = tab_curve_u16(TB_f317D8_3) - 0x8000;
		v_408C4 = sub_s16_sat(v_408C4, c_709CA);
		if (t >= v_s16_408C4)
			v_408C4 = t;
		b_FD34_11 = 1;
	} else
		b_FD34_11 = 0;
}

/* isa_pwm_ctrl_update: idle air control: adaptation-enable state machine (isa_pwm_ctrl_active), ramp v_4088A, the
   isapwm_lgrd limits and the sum into v_40888. 430037 holds b_FD16_13 inverted in b37_FD18_1. */
extern const uint16 c_706D0, c_707A6, c_708D4, c_708E8, c_70E48, c_70E4A, c_70E4E, c_70E50, c_70E56,
	c_70E5A, c_70E5E, c_70E60, c_thr_is;
extern const sint16 c_isapwm_i_max, c_isapwm_i_min;
extern const uint8 c_70BAC, c_dyw_cycnr_is;
extern const sint8 c_70E2D, c_70E30;
extern uint16 v_408E0, v_40856, v_40884, v_40888, x_E192, x_E194, x_E196, x_E198, x_E19A, x_E3A2, x_E3A4;
extern bit b_FD38_2;
extern void isa_ad_limit(void), isapwm_lgrd(sint16 a, sint16 lo, sint16 hi);
extern uint16 abs_s16_to_u16(uint16 a);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b), add_s16_sat_hi(uint16 a, uint16 b);
#if SW_VERSION == 430037
extern bit b37_FD18_1;
#define F31_GATE   !b37_FD18_1
#define F31_GATE_SET() (b37_FD18_1 = 0)
#else
extern bit b_FD16_13;
#define F31_GATE   b_FD16_13
#define F31_GATE_SET() (b_FD16_13 = 1)
#endif
extern uint16 v_40902;
extern const uint8 c_70DCB;
extern const uint16 c_708C4, c_708EC;
void isa_pwm_ctrl_update(void) /* 430069: 0x31C86; name inferred */
{
	sint16 t, s;

	if (opst_idle) {
		if (b_FD34_15) {
			if (!isa_pwm_ctrl_active) {
				if (F31_GATE) {
				if ((sint16)isa_rpm_err_corr >= 0 && eng_rpm_accel <= 0) {
					isa_pwm_ctrl_active = 1;
					x_E3A0 = 0;
				} else if ((sint16)isa_rpm_err_corr < 0) {
					if (!b_FD38_2) {
						if (eng_rpm_accel < 0 && v_40083 < 0) {
							b_FD38_2 = 1;
							v_40902 = x_E0E4;
						}
					} else if (v_40902 + c_707A6 < x_E0E4) {
						isa_pwm_ctrl_active = 1;
						x_E3A0 = 0;
						b_FD38_2 = 0;
					} else if (x_E0E4 < v_40902)
						v_40902 = x_E0E4;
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
				x_E3A0 = 0;
			} else if (b_FD34_14) {
				if (vs >= c_70DCB)
					x_E3A0 = c_708C4;
				else
					x_E3A0 = c_708EC;
				v_40902 = x_E0E4;
			}
			}
		} else if (!F31_GATE)
			isa_ad_limit();
		if (b_FD34_14) {
			b_FD34_14 = 0;
			b_FD38_1 = 1;
			v_4088E = v_40888;
			v_40854 = c_dyw_cycnr_is;
			v_40886 = 0;
		}
	} else {
		if (!b_FD36_10)
			b_FD36_11 = 0;
		if (opst_start || opst_stop) {
			v_40856 = v_408E8;
			v_40890 = 0;
			v_4088A = 0;
			v_40884 = v_40856;
			x_E3A2 = 0;
			b_FD36_8 = 0;
			isa_pwm_ctrl_active = 0;
			x_E3A0 = 0;
			b_FD34_14 = 0;
			F31_GATE_SET();
			x_E192 = 0;
			x_E194 = 0;
			x_E196 = 0;
			x_E198 = 0;
			x_E19A = 0;
		}
	}
	if (!b_FD44_3 || (sint16)idle_rpm_err > 0) {
		b_FD36_10 = 0;
		x_E3A2 = 0;
	} else if ((v_40080 < n_max_inf || x_E0E6 < v_408E0) && c_70E30 > eng_rpm_accel && !b_FD36_11) {
		b_FD36_10 = 1;
		b_FD36_11 = 1;
		x_E3A2 = c_708E8;
	}
	if (b_FD36_10) {
		tab_axis_x_u8(TB_f31C86_1, (uint8)(eng_rpm_accel + 0x80));
		s = ((uint16)tab_curve_u8(TB_f31C86_2) << 8) + 0x8000;
	} else
		s = 0;
	if (s < (sint16)v_4088A) {
		t = v_4088A - (c_70BAC << (is_ad_tps_shift + 4));
		if (t >= s && t < (sint16)v_4088A)
			v_4088A = t;
		else
			v_4088A = s;
	} else
		v_4088A = s;
	s = v_40856;
	if (v_40080 < n_max_inf && v_41008 < c_thr_is) {
		if (!b_FD36_12 && c_70E2D > eng_rpm_accel) {
			v_40856 = add_s16_sat_hi(c_706D0, v_40856);
			b_FD36_12 = 1;
		}
	} else
		b_FD36_12 = 0;
	if (b_FD38_0) {
		if (opst_idle) {
			if (isa_pwm_ctrl_active) {
				tab_axis_x_u16(TB_f31C86_3, isa_rpm_err_corr + 0x8000);
				if (abs_s16_to_u16(idle_rpm_err) >= abs_s16_to_u16(v_408DA))
					v_40856 = add_s16_sat(tab_curve_u16(TB_f31C86_4) + 0x8000, v_40856);
				else
					v_40856 = add_s16_sat(tab_curve_u16(TB_f31C86_5) + 0x8000, v_40856);
			}
			if (vs) {
				if (!b_FD38_1) {
					if (!b_FD36_14 && !b_FD36_13) {
						b_FD36_14 = 1;
						x_E3A4 = c_708D4;
					}
				} else
					b_FD36_13 = 1;
			} else
				b_FD36_13 = 0;
			if (!b_FD36_13)
				isapwm_lgrd(v_40856, c_70E5A, c_70E56);
			else if (!flag_ac_delay_armed)
				isapwm_lgrd(v_40856, c_70E60, c_70E5E);
			else
				isapwm_lgrd(v_40856, c_70E50, c_70E4E);
		} else if (!b_FD36_12) {
			if (!flag_ac_delay_armed)
				isapwm_lgrd(v_40884, c_isapwm_i_min, c_isapwm_i_max);
			else
				isapwm_lgrd(v_40884, c_70E4A, c_70E48);
		}
		if (s > (sint16)v_40856 && v_40FF8 == 0)
			v_40856 = s;
		b_FD38_1 = 0;
	}
	if (isa_pwm_ctrl_active) {
		tab_axis_x_u16(TB_f31C86_6, isa_rpm_err_corr + 0x8000);
		v_40890 = ((uint16)tab_curve_u8(TB_f31C86_7) << 8) + 0x8000;
	}
	if (!flt_vanos_any) {
		v_40888 = mulfrac_s16(add_s16_sat(v_40890, add_s16_sat(v_40856, v_4088A)), (uint16)isapwm_tco_fac_is << 8);
		v_40888 = add_s16_sat(v_40888, v_40888);
	} else {
		v_40856 = 0;
		v_40890 = 0;
		v_4088A = 0;
		v_40888 = 0;
		b_FD36_10 = 0;
		b_FD36_11 = 0;
		b_FD36_12 = 0;
		x_E3A2 = 0;
	}
}

/* isa_start_offset_calc: a signed offset (near curves and maps, -0x8000 / -0x80 centred) chosen by the start state opst_stop/8 and
   b_FD38_6 (cleared here), plus the flag_igk_on corrections, stored to v_40900 and integrated (add_s32_sat) into the
   long v_408FC, which is kept between c_70B12 * 1800 and c_70B11 * 1800 (x_E378 / x_E37C). v_408FC / 128 updates
   v_4090C when it falls or rises by at least c_70B0F * 256, and its high byte bat_charge_cond indexes four near curves
   (v_40908, v_4090A, v_40906, v_40904). */
extern uint16 tab_curve_near_u16(uint16 t, uint16 x);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern uint16 div_s32_u16_sat_pos(sint32 a, uint16 b);
extern sint16 v_40900;
extern sint32 x_E378, x_E37C;
extern uint16 v_40908, v_4090A, v_40906, v_40904;
extern const sint8 c_70E26, c_70E27;
extern const uint8 c_70D5D, c_70B1B, c_70B12, c_70B11, c_70B0F;
void isa_start_offset_calc(void) /* 430069: 0x328BE; name inferred */
{
	sint16 a;
	uint16 v;

	if (opst_stop) {
		if (!flag_igk_on)
			a = 0;
		else
			a = c_70E26;
	} else if (opst_start || b_FD38_6) {
		b_FD38_6 = 0;
		if (b_FDB2_5)
			a = tab_curve_near_u16(VSEL(0x4992, 0x4764), c_70D5D) - 0x8000;
		else
			a = tab_curve_near_u16(VSEL(0x4992, 0x4764), toil) - 0x8000;
	} else
		a = tab_dcurve_w_u8((const uint8 *)VSEL(0x499A, 0x476C), x_E0E4) - 0x80;
	if (flag_igk_on) {
		a += tab_dcurve_b_u8(VSEL(0x49A2, 0x4774), ecfpwm_igk_off) - 0x80;
		if (b_FD1E_5)
			a += c_70E27;
		if (can_rx_slot1_valid || c_70B1B != 0)
			a += tab_dmap_bb_u8(VSEL(0x49AA, 0x477C), (uint8)(c_70E3C + 0x80), vb_adc_raw) - 0x80;
		else
			a += tab_dmap_bb_u8(VSEL(0x49AA, 0x477C), (uint8)(v_40101 + 0x80), vb_adc_raw) - 0x80;
	}
	v_40900 = a;
	v_408FC = add_s32_sat(v_408FC, a);
	x_E378 = (uint32)c_70B12 * 1800;
	x_E37C = (uint32)c_70B11 * 1800;
	if (x_E378 > (sint32)v_408FC)
		v_408FC = x_E378;
	else if (x_E37C < (sint32)v_408FC)
		v_408FC = x_E37C;
	v = div_s32_u16_sat_pos(v_408FC, 7);
	if (v <= v_4090C || sub_u16_sat(v, v_4090C) >= (uint16)c_70B0F << 8) {
		v_4090C = v;
		bat_charge_cond = v_4090C >> 8;
	}
	v_40908 = tab_curve_near_u16(VSEL(0x4982, 0x4754), bat_charge_cond);
	v_4090A = tab_curve_near_u16(VSEL(0x498A, 0x475C), bat_charge_cond);
	v_40906 = tab_curve_near_u16(VSEL(0x497A, 0x474C), bat_charge_cond);
	v_40904 = tab_curve_near_u16(VSEL(0x4972, 0x4744), bat_charge_cond);
}

extern uint16 i_FD98;

extern const uint16 c_700F2, c_700EC, c_707B0;
extern const uint8 c_70B34;
extern uint16 v_40710;
extern uint16 f_511B6(uint16 a, uint16 b, uint16 c), f_516E8(uint16 a, uint16 b);

/* fn_1f038.c - a standalone routine (0x1F038) that, unless two status bits
 * are set, raises v_40710 toward teg_dew_acc_dn_b2 through the saturating helper f_511B6
 * with one of two calibration rates depending on which value is larger.
 * Purpose not otherwise identified, so it keeps its address name. Both programs
 * build from this file; the 037 twin is at 0x1F868. */
void isa_load_slew_update(void) /* 430069: 0x1F038; name inferred */
{
    if (opst_stop) return;
    if (opst_start) return;
    b_FD24_7 = 1;
    if (teg_dew_acc_dn_b2 > v_40710) {
        v_40710 = f_511B6(v_40710, teg_dew_acc_dn_b2, c_700F2);
    } else {
        v_40710 = f_511B6(v_40710, teg_dew_acc_dn_b2, c_700EC);
    }
}


/* isa_speed_err_update (037 0x35386): idle speed error idle_rpm_err = v_40878 - x_E0E6 (signed), kept with three older samples;
   with opst_idle its filtered copy v_408DC follows it by the gain in v_401F8 (0 while not below target, 0xFF
   while falling, c_70BE3 once deep below or already latched by b_FD36_15) and is limited to c_70E74..0;
   isa_rpm_err_corr / v_408E0 are the error and target less the v_408DC share. Above v_40870 only isa_rpm_err_corr is cleared. */
extern const uint8 c_70BE3, c_70BE4, c_70DEB, c_70CB2;
extern const sint16 c_70E74;
extern const uint16 c_70794, c_70798, c_7079A;
extern uint8 v_401F8;
extern uint16 v_40878;
void isa_speed_err_update(void) /* 430069: 0x32114; name inferred */
{
	sint16 m;

	if (n_engine <= v_40870) {
		idle_rpm_err = v_40878 - x_E0E6;
		if (opst_idle) {
			if (i_FD98 == 0) {
				if ((sint16)idle_rpm_err >= 0) {
					v_401F8 = 0;
					b_FD36_15 = 0;
				} else if ((sint16)v_408DA >= (sint16)idle_rpm_err) {
					v_401F8 = 0xFF;
					b_FD36_15 = 0;
				} else if (b_FD36_15 || (sint16)idle_rpm_err <= -150) {
					v_401F8 = c_70BE3;
					b_FD36_15 = 1;
				} else
					v_401F8 = 0xFF;
				v_408DC += mulfrac_s16(idle_rpm_err - v_408DC, (uint16)v_401F8 << 8);
			} else {
				v_408DC = idle_rpm_err;
				b_FD36_15 = 1;
			}
			if ((sint16)v_408DC > 0)
				v_408DC = 0;
			else if (c_70E74 > (sint16)v_408DC)
				v_408DC = c_70E74;
		} else {
			v_408DC = 0;
			b_FD36_15 = 1;
		}
		v_408DA = v_408D8;
		v_408D8 = v_408D6;
		v_408D6 = idle_rpm_err;
		m = mulfrac_s16(v_408DC, (uint16)c_70BE4 << 8);
		isa_rpm_err_corr = idle_rpm_err - m;
		if (vs > c_70DEB)
			v_408E0 = v_40878 + c_7079A - m;
		else
			v_408E0 = v_40878 + c_70798 - m;
		if (c_70CB2 > t_ast)
			v_408E0 += c_70794;
	} else
		isa_rpm_err_corr = 0;
}


#if SW_VERSION == 430037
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
#else
extern bit b_FD16_13;
extern uint16 v_40902;
extern const uint16 c_7079C;
extern uint8 v_4047F;
extern const uint8 c_70DCB;
extern const uint16 c_708C4, c_708EC;
#define GATE   b_FD16_13
#define REF    v_40902
#define REF_OF c_7079C
#define CNT    v_4047F
#define CNT_TH c_70DCB
#define VAL_GE c_708C4
#define VAL_LT c_708EC
#endif
void isa_load_ref_gate(void) /* 430069: 0x32848; name inferred */
{
    if (GATE) {
        if ((uint16)(REF - REF_OF) <= x_E0E4)
            goto flag;
    }
    if (CNT >= CNT_TH)
        x_E3A0 = VAL_GE;
    else
        x_E3A0 = VAL_LT;
    REF = x_E0E4;
    return;
flag:
    isa_pwm_ctrl_active = 1;
}

void isa_vb_filter_step(void) /* 430069: 0x3288E; name inferred */
{
	if (x_E0E4 < c_707B0 && !opst_stop && !opst_start)
		v_408F8 = f_511B6(v_408F8, (uint16)vb_adc_raw << 8, (uint16)c_70B34 << 8);
}
