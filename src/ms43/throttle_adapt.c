/* throttle_adapt.c - throttle and pedal: TPS/PVS processing, adaptation, plausibility (continued).
   Its own translation unit because it calls flagrec_load through a different prototype than throttle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"


#include "calapi.h"
extern uint8 tia;

extern void fmon_report(uint8 *p, uint16 k), flagrec_load(uint8 *p);

/* tps_ad_cond: entry/initialisation of the two-sensor plausibility state machine (same structure as tps_ad_main in throttle.c) */
void tps_ad_cond(void) /* 430069: 0x19896; name inferred */
{
    if (!b_FD14_6 || (flag_igk_on && vb > c_vb_min_tps_ad && n_32 < c_n_max_tps_ad && vs <= c_vs_max_tps_ad &&
                      tco >= c_tco_min_tps_ad && tco <= c_tco_max_tps_ad && tia >= c_tia_min_tps_ad && !flt_tps_plaus &&
                      !lv_n_lim_etc_lih_rev && !lv_n_lim_req_mon && !lv_err_mu && (tps_ad_bol_req || !lv_tps_ratio_err))) {
        fcut_req_tps_adapt = 0x3F;
#if SW_GEN >= 430055
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock | 0x3F;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock | 0x3F;
#endif
        if (!b_FD70_8)
            ecu_diag_mode_flags |= 0x20;
        lv_tps_ad_cur_off = 1;
        v_tps_ad_el_bol_1 = c_v_tps_ad_bol_ini_1 << 2;
        v_tps_ad_el_bol_2 = c_v_tps_ad_bol_ini_2 << 2;
        if (tps_ad_bol_req) {
            tps_ad_state = 1;
            tps_ad_step = 1;
            tps_ad_reset_tmr = c_t_max_tps_ad;
            lv_tps_ad_diag_cur_off = 0;
            lv_n_lim_tps_ad = 0;
            lv_mtc_lih_cur_off = 0;
            lv_n_lim_etc_lih = 0;
            tps_dif_diag_reset();
            v_tps_ad_bol_1 = c_v_tps_ad_bol_ini_1 << 2;
            v_tps_ad_bol_2 = c_v_tps_ad_bol_ini_2 << 2;
            v_tps_ad_lih_1 = c_v_tps_sp_lih_1 << 2;
            v_tps_ad_lih_2 = c_v_tps_sp_lih_2 << 2;
        } else {
            b_FD14_1 = 1;
            tps_ad_state = 10;
            tps_ad_reset_tmr = c_t_max_tps_lih_chk;
        }
        tps_ad_lih_tmr = 0;
        i_FB4E = 0;
        flagrec_load(FMON_REC(FLT_114));
        b_FDC0_2 = fmon_fault_active;
        flagrec_load(FMON_REC(FLT_109));
        b_FDBE_13 = fmon_fault_active;
        flagrec_load(FMON_REC(FLT_110));
        b_FDBE_14 = fmon_fault_active;
        tps_sp_cmd = tps_ad_sp_target = tps_lih_1 = tps_lih_2 = tps_filt_raw =
            mul_u16_shr12_sat(add_u16_sat(sub_u16_sat(v_tps_ad_lih_1, v_tps_ad_el_bol_1), sub_u16_sat(v_tps_ad_el_bol_2, v_tps_ad_lih_2)), c_tps_slop);
    } else {
        if (tps_ad_bol_req) {
            fmon_fault_type = 1;
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_114), DTAB_5A5A);
                b_FDC0_2 = fmon_fault_active;
                if (!(FMON(FLT_114).st & FMON_ST_TESTED))
                    goto set7;
            } else {
                fmon_fault_type = 0;
                goto set7;
            }
            FLT_CLR(fault_bits_1, FLT_114);
        }
    set7:
        tps_ad_state = 7;
    }
    b_FD14_5 = 1;
    b_FD14_6 = 1;
    b_FD14_7 = 0;
    tps_ad_bol_cnt = 0;
}

extern void flagrec_load(uint16 a);   /* result in bit FDA0.6 */
void tps_flagrec_update(void) /* 430069: 0x1A884; name inferred */
{
    flagrec_load(FLAGREC_9696);
    b_FDBE_5 = fmon_fault_active;
    flagrec_load(FLAGREC_96A2);
    b_FDBE_6 = fmon_fault_active;
    flagrec_load(FLAGREC_96AE);
    b_FDBE_7 = fmon_fault_active;
    flagrec_load(FLAGREC_96BA);
    b_FDBE_8 = fmon_fault_active;
    tps_diag_flags_init();
}

/* thr_adapt_airflow_step (430037 f37_1A5EE; same place after tps_flagrec_update in both link orders, called from lam_postcat_trim_update /
 * f37_3E7BE): the two adapted throttle gains tps_sp_pvs_add_low_n/isapwm_pvs_add_low_n (with step sizes x_E192/x_E196) are set from the
 * learning maps when the learning window is open and decay otherwise, then the plausibility sums tps_sp_pvs..v_406AA and
 * the deviation flags dyn_zw_eingriff/11 (430069 also b_FD16_12) and their OR lv_iga_cor_asr_act. 430069 counts the hold time x_E19A
 * down at the start and blocks on isapwm_amt; 430037 counts it down in the decay branch and keeps its state in lv_cru_main_swi. */
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern uint16 tps_sp_pvs_add_low_n; /* 430069: 0xE194 */
extern uint16 isapwm_pvs_add_low_n; /* 430069: 0xE198 */
extern uint16 pvs_av; /* 430069: 0xE0FE */
extern uint16 x_E190, x_E192, x_E196, x_E19A, x_E19C, x_E19E, x_E1A0;
extern uint16 pvs; /* 430069: 0xE34A */
extern uint16 v_40902;
extern sint16 isapwm_amt; /* 430069: 0x40896 */
extern const uint16 c_pvs_av_low_n; /* 430069: 0x707E6 */
extern const uint16 c_t_dec_low_n; /* 430069: 0x7086A */
extern const uint16 c_t_iga_min_ris; /* 430069: 0x708C4 */
extern const uint16 c_t_min_ris; /* 430069: 0x708EC */
extern const uint16 c_t_tot_isa_ctl_low_n; /* 430069: 0x70916 */
extern const uint16 cal_c_tps_iga_dif; /* 430069: 0x7097E */
extern const uint16 c_tps_iga_dif_amt; /* 430069: 0x70980 */
extern const uint16 c_tps_iga_dif_lim; /* 430069: 0x70982 */
extern const uint16 c_tqi_dif; /* 430069: 0x709BE */
extern const uint16 c_tqi_dif_amt; /* 430069: 0x709C0 */
extern const uint16 c_tqi_dif_lim; /* 430069: 0x709C2 */
extern const uint16 c_tqi_iga_dif; /* 430069: 0x709C4 */
extern const uint16 c_tqi_iga_dif_amt; /* 430069: 0x709C6 */
extern const uint16 c_tqi_iga_dif_lim; /* 430069: 0x709C8 */
extern const sint16 c_isapwm_amt_add_max; /* 430069: 0x70E52 */
extern const sint16 c_n_dif_low_n; /* 430069: 0x70E72 */
extern const uint8 c_vs_low_n; /* 430069: 0x70DCD */
extern const sint8 c_n_grd_low_n; /* 430069: 0x70E2E */
extern bit b_FD16_8, b_FD16_10, b_FD16_11, b_FD16_12;
#if SW_GEN >= 430064 || SW_VARIANT_70
#define F1AF9A_REP flag_igk_on
#else
#define F1AF9A_REP 1
#endif
/* Update throttle airflow adaptation and offset terms. */
void thr_adapt_airflow_step(void) /* 430069: 0x1AF9A */
{
    uint16 t;

#if SW_GEN >= 430055
    if (x_E19A >= 1)
        x_E19A = x_E19A - 1;
    else
        x_E19A = 0;
    if (isapwm_amt > c_isapwm_amt_add_max)
        lv_iscl = 0;
    else
#endif
    if (flag_clutch_pressed && vehicle_speed_u8 <= c_vs_low_n && eng_rpm_accel <= c_n_grd_low_n && pvs_av <= c_pvs_av_low_n && (sint16)idle_rpm_err >= c_n_dif_low_n && F1AF9A_REP) {
        tps_sp_pvs_add_low_n = mulfrac_u16(tab_dmap_wb_u16(DTAB_4450, idle_rpm_err + 0x8000, (uint8)(eng_rpm_accel + 0x80)),
                             tab_dcurve_b_u8(DTAB_4448, toil) << 8);
        x_E192 = tps_sp_pvs_add_low_n / c_t_dec_low_n;
        if (x_E192 == 0)
            x_E192 = 1;
        isapwm_pvs_add_low_n = mulfrac_u16(tab_dmap_wb_u16(DTAB_445C, idle_rpm_err + 0x8000, (uint8)(eng_rpm_accel + 0x80)),
                             tab_dcurve_b_u8(DTAB_4448, toil) << 8);
        x_E196 = isapwm_pvs_add_low_n / c_t_dec_low_n;
        if (x_E196 == 0)
            x_E196 = 1;
#if SW_GEN >= 430055
        lv_iscl = 0;
#else
        lv_iscl = 1;
#endif
        x_E19A = c_t_tot_isa_ctl_low_n;
    } else {
        if (tps_sp_pvs_add_low_n)
            tps_sp_pvs_add_low_n = sub_u16_sat(tps_sp_pvs_add_low_n, x_E192);
        if (isapwm_pvs_add_low_n)
            isapwm_pvs_add_low_n = sub_u16_sat(isapwm_pvs_add_low_n, x_E196);
#if SW_GEN >= 430055
        if (x_E19A <= 0) {
            if (!lv_iscl && opst_idle) {
                if (vehicle_speed_u8 >= c_vs_iga_is_cor)
                    isa_rise_delay = c_t_iga_min_ris;
                else
                    isa_rise_delay = c_t_min_ris;
                isa_enable_min_rpm = n_engine;
            }
            if (F1AF9A_REP)
                lv_iscl = 1;
        }
#else
        if (x_E19A > 0)
            x_E19A = x_E19A - 1;
        else {
            if (lv_iscl && opst_idle) {
                if (vehicle_speed_u8 >= c_vs_iga_is_cor)
                    isa_rise_delay = c_t_iga_min_ris;
                else
                    isa_rise_delay = c_t_min_ris;
                isa_enable_min_rpm = n_engine;
            }
            lv_iscl = 0;
        }
#endif
    }
    tab_axis_y_u8(ldpm_n_32_3, n_32);
    tab_axis_x_u16(ldpm_pvs_3, pvs);
    tps_sp_pvs = add_u16_sat(tab_map_u16(ip_tps_sp_pvs__pvs__n), tps_sp_pvs_add_low_n);
    if (tps_sp_pvs > x_E190)
        lv_tps_close_dir = 0;
    else
        lv_tps_close_dir = 1;
    tab_axis_x_u16(ldpm_pvs_2, pvs);
    tab_axis_y_u8(ldpm_n_32_3, n_32);
    v_406AA = add_u16_s16_sat(add_u16_sat(tab_map_u16(ip_isapwm_pvs__pvs__n), isapwm_pvs_add_low_n), (sint8)isapwm_erg_as << 8);
    tab_axis_x_u16(ldp_tps_av__fac_tps_isa, tps_av_prj);
    t = div_frac_u16_sat(v_406AA >> 8, tab_curve_u8(ip_fac_tps_isa__tps_av) << 7);
    tps_sum_av = add_u16_sat(tps_av_prj, t);
    tps_sum_sp = add_u16_sat(tps_sp_pvs, t);
    if (lv_asr_act) {
        if (sub_u16_sat(tps_av_prj, tps_sp_pvs) >= cal_c_tps_iga_dif || tqi_maf_cor_asr + c_tqi_dif <= x_E19C)
            dyn_zw_eingriff = 1;
        else if (sub_u16_sat(tqi_tps_av_mmv, tqi_tps_sp) < c_tqi_iga_dif)
            dyn_zw_eingriff = 0;
    } else
        dyn_zw_eingriff = 0;
    x_E19C = tqi_maf_cor_asr;
    if (lv_tqi_lim_act) {
        if (sub_u16_sat(tps_av_prj, tps_sp_pvs) >= c_tps_iga_dif_lim || tqi_lim + c_tqi_dif_lim <= x_E19E)
            lv_iga_cor_lim_dyn = 1;
        else if (sub_u16_sat(tqi_tps_av_mmv, tqi_tps_sp) < c_tqi_iga_dif_lim)
            lv_iga_cor_lim_dyn = 0;
    } else
        lv_iga_cor_lim_dyn = 0;
    x_E19E = tqi_lim;
#if SW_GEN >= 430055
    if (lv_amt_act) {
        if (sub_u16_sat(ram_tps_av, tps_sp_pvs) >= c_tps_iga_dif_amt || tqi_maf_amt + c_tqi_dif_amt <= x_E1A0)
            b_FD16_12 = 1;
        else if (sub_u16_sat(tqi_tps_av_mmv, tqi_tps_sp) < c_tqi_iga_dif_amt && (tq_limit_mode == 5 || !b_FD2E_1))
            b_FD16_12 = 0;
    } else if (tq_limit_mode == 5 || !b_FD2E_1)
        b_FD16_12 = 0;
    x_E1A0 = tqi_maf_amt;
    if (dyn_zw_eingriff || lv_iga_cor_lim_dyn || b_FD16_12 || fac_tqd_iga_asr < 0xFFFF || fac_tqd_etcu < 0xFFFF)
#else
    if (dyn_zw_eingriff || lv_iga_cor_lim_dyn || fac_tqd_iga_asr < 0xFFFF || fac_tqd_etcu < 0xFFFF)
#endif
        lv_iga_cor_asr_act = 1;
    else
        lv_iga_cor_asr_act = 0;
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* Reload throttle fault records 0x992A and 0x9936 and reset adaptation flags. */
void thr_flt992a_9936_reload(void) /* 430069: 0x3F6B6 */
{
    flagrec_load(FLAGREC_992A);
    b_FDC4_12 = fmon_fault_active;
    flagrec_load(FLAGREC_9936);
    b_FDC4_13 = fmon_fault_active;
    b_FD6A_6 = 0;
    b_FD6A_10 = 0;
    b_FD6A_9 = 0;
    b_FD6A_8 = 0;
    b_FD6A_7 = 0;
    v_41B6E = 0;
    v_404BF = 0;
    v_404BE = 0;
    v_404BD = 0;
    b_FD6A_11 = 0;
}
#endif

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* thr_flt9936_reload: the second half of thr_flt992a_9936_reload (the FLT 0x9936 record load and the resets) on its own */
void thr_flt9936_reload(void) /* 430069: 0x3F6EC */
{
    flagrec_load(FLAGREC_9936);
    b_FDC4_13 = fmon_fault_active;
    b_FD6A_6 = 0;
    b_FD6A_10 = 0;
    b_FD6A_9 = 0;
    b_FD6A_8 = 0;
    b_FD6A_7 = 0;
    v_41B6E = 0;
    v_404BF = 0;
    v_404BE = 0;
    v_404BD = 0;
    b_FD6A_11 = 0;
}
#endif
