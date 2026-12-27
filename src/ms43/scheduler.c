/* scheduler.c - task scheduling and function-monitor sequencing */
#include "ms43.h"
#include "fmemrec.h"
#include "calapi.h"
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
#include "ramcheck.h"

#define MAP_SLOT_LAST 4     /* slots 0..4, one per call of map_sched_rr */

extern const uint8 c_tco_max_accin;     /* 430069: 0x70CEE */
extern const uint8 c_tco_max_accin_hys; /* 430069: 0x70CEF */
extern const uint8 c_tco_max_diag_sa;   /* 430069: 0x70CF1 */
extern const uint8 c_tco_min_cat;       /* 430069: 0x70CF7 */
extern const uint8 c_tco_min_fl;        /* 430069: 0x70CFE */
extern const uint8 c_vs_min_fl; /* 430069: 0x70DE5 */
extern uint8 v_4000B, v_4000C, tia;
extern volatile uint8 abc_cru_mon; /* 430069: 0x4004E */
extern volatile uint8 v_40051;

extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint16 tab_curve_near_u16(uint16 t, uint8 x);
extern sint16 mulfrac_s16(sint16 a, uint16 b);

void map_sched_rr(void) /* 430069: 0x433D8; name inferred */
{
    switch (v_4042D) {
    case 0:
        tco_plaus_diag();
        if (cfg_o2_dn_present)
            tco_raw_diag();
        tab_axis_x_u8(ldpm_tco_3, tco);
        iga_tco_st = tab_curve_u8(ip_iga_tco_st__tco);
        ov_isapwm_ini_i_st = tab_curve_u16(ip_isapwm_ini_i_st__tco) + OFS16_ZERO;
        tab_axis_x_u8(ldpm_tco_8, tco);
        n_max_tol_st = tab_curve_u8(ip_n_max_tol_st__tco);
        tab_axis_x_u8(ldpm_tco_10, tco);
        maf_tco_cor = tab_curve_u8(ip_maf_tco_cor__tco);
        if (b_FD34_10 && (tco >= c_tco_min_fl || vs >= c_vs_min_fl))
            b_FD34_10 = 0;
        if (sa_diag_sched_rdy || opst_start || opst_stop) {
            tab_axis_x_u8(ldpm_tco_1, tco);
            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
            ti_tco_sawup = tab_map_u8(ip_ti_tco_sawup__tco__km_ctr);
            ti_tco_sawup_is = tab_map_u8(ip_ti_tco_sawup_is__tco__km_ctr);
            tab_axis_x_u8(ldpm_tco_1, tco);
            tab_axis_y_u16(ldpm_t_ast_3, t_ast);
            if (cfg_trans_auto)
                ov_ti_fac_sawup = tab_map_u16(ip_ti_fac_sawup_at__tco__t_ast) + 0x0800;
            else
                ov_ti_fac_sawup = tab_map_u16(ip_ti_fac_sawup_mt__tco__t_ast) + 0x0800;
        }
        if (tco < c_tco_max_diag_sa)
            b_FDAA_7 = 1;
        else
            b_FDAA_7 = 0;
        if (!b_FD4A_1) {
            if (tco > 0x9F) {
                b_FD4A_0 = 1;
                if (tco > tco_st + 0x1C && !opst_stop) {
                    b_FD4A_1 = 1;
                    b_FD48_7 = 1;
                }
            } else {
                b_FD48_15 = 1;
            }
        }
#if SW_VARIANT_70
        if (tco > c_tco_min_cat)
            goto cat_clr;
        BANK_B(0).cat_diag_err |= 0x40;
        BANK_B(1).cat_diag_err |= 0x40;
#else
        if (tco > c_tco_min_cat) {
            BANK_B(0).cat_diag_err &= 0xBF;
            BANK_B(1).cat_diag_err &= ~0x40;
        } else {
            BANK_B(0).cat_diag_err |= 0x40;
            BANK_B(1).cat_diag_err |= 0x40;
        }
#endif
        break;
    case 1:
        tab_axis_x_u8(ldp_tco__n_max_inf, tco);
        n_max_inf = tab_curve_u8(ip_n_max_inf__tco);
        tab_axis_x_u8(ldp_tco__fac_lam_pu, tco);
        fac_lam_pu = tab_curve_u8(ip_fac_lam_pu__tco);
        tab_axis_x_u8(ldpm_tco_8, tco);
        iga_fac_is = tab_curve_u8(ip_iga_fac_is__tco);
        igab_adc = tab_curve_u8(ip_igab_adc__tco);
        isapwm_tco_fac_is = tab_curve_u8(ip_isapwm_tco_fac_is__tco);
        iga_tco_ch();
        fac_iga_ch_2_calc();
        tab_axis_x_u8(ldp_tco__thd_er, tco);
        fac_thd_er = tab_curve_u16(ip_fac_thd_er__tco);
        if (opst_idle) {
            tab_axis_x_u8(ldp_tco__tco_fac_thd_is_er_diag, tco);
            fac_thd_er_is_diag = tab_curve_u8(ip_fac_thd_er_is_diag__tco);
        }
        tab_axis_x_u8(ldp_tco__fac_tco_tqi, tco);
        fac_tco_tqi = tab_curve_u8(ip_fac_tco_tqi__tco);
        break;
    case 2:
        tab_axis_x_u8(ldp_n_dif_spi__isapwm_n_sp_add_s, n_dif_spi);
        isapwm_n_sp_add_spi = (tab_curve_u8(ip_isapwm_n_sp_add_spi__n_dif_si) - OFS8_ZERO) << 5;
        tab_axis_x_u8(ldpm_tco_4, tco);
        isapwm = tab_curve_u16(ip_isapwm__tco);
        isapwm_dri = tab_curve_u16(ip_isapwm_dri__tco);
        isapwm_acin = tab_curve_u16(ip_isapwm_acin__tco);
        isapwm_at = tab_curve_u16(ip_isapwm_at__tco);
        isapwm_dri_acin = tab_curve_u16(ip_isapwm_dri_acin__tco);
        isapwm_dri_lgrd_dec = tab_curve_u16(ip_isapwm_dri_lgrd_dec__tco);
        isapwm_dri_lgrd_inc = tab_curve_u16(ip_isapwm_dri_lgrd_inc__tco);
        n_sp_is_base = tab_curve_u16(ip_n_sp_is__tco);
        dri_n_sp_is = tab_curve_u16(ip_dri_n_sp_is__tco);
        acin_n_sp_is = tab_curve_u16(ip_acin_n_sp_is__tco);
        dri_acin_n_sp_is = tab_curve_u16(ip_dri_acin_n_sp_is__tco);
        n_sp_add_heat = tab_curve_u16(ip_n_sp_add_heat__tco);
        dri_n_sp_add_heat = tab_curve_u16(ip_dri_n_sp_add_heat__tco);
        acin_n_sp_add_heat = tab_curve_u16(ip_acin_n_sp_add_heat__tco);
        dri_acin_n_sp_add_heat = tab_curve_u16(ip_dri_acin_n_sp_add_heat__tco);
        n_sp_add_sif = mulfrac_s16(((uint8)n_dif_spi - OFS8_ZERO) << 3, tab_curve_u8(ip_fac_n_sp_add_sif__tco) << 8);
        isapwm_n_sp_add_spi = mulfrac_s16(isapwm_n_sp_add_spi, tab_curve_u8(ip_fac_isapwm_n_sp_add_sif__tco) << 8);
        n_min_puc = tab_curve_u8(ip_n_min_puc__tco);
        iga_tco_is = tab_curve_u8(ip_iga_tco_is__tco);
        n_min_accin_puc = tab_curve_u8(ip_n_min_accin_puc__tco);
        isapwm_start_dec = tab_curve_near_u16(DTAB_4EDA, tco);
        tco_diag_select();
        break;
    case 3:
        if (lv_wup || opst_start || opst_stop) {
            tab_axis_x_u8(ldpm_tco_14, tco);
            tab_axis_y_u8(ldpm_tco_st_10, tco_st);
            ti_tco_wup = tab_map_u8(ip_ti_tco_wup__tco__tco_st);
            ti_tco_wup_is = tab_map_u8(ip_ti_tco_wup_is__tco__tco_st);
            if ((opst_idle && ti_tco_wup_is == 0) || ((opst_part_load || opst_overrun || opst_puc) && ti_tco_wup == 0))
                lv_wup = 0;
        }
        if (lv_ti_ch || opst_start || opst_stop) {
            tab_axis_x_u8(ldpm_tco_7, tco);
            ti_tco_ch = tab_curve_u8(ip_ti_tco_ch__tco);
            ti_tco_ch_is = tab_curve_u8(ip_ti_tco_ch_is__tco);
            tab_axis_y_u16(ldpm_t_ast_4, t_ast);
            if (cfg_trans_auto)
                ov_ti_fac_ch = tab_map_u16(ip_ti_fac_ch_at__tco__t_ast) + 0x0800;
            else
                ov_ti_fac_ch = tab_map_u16(ip_ti_fac_ch_mt__tco__t_ast) + 0x0800;
        }
        if (tco < c_tco_ti_ad_min) {
            tab_axis_x_u8(ldpm_tco_9, tco);
            tab_axis_y_u16(ldp_ti_ad_add_mmv, ti_ad_add_1);
            BANK_B(0).ti_ad_add_fac = tab_map_u8(ip_ti_ad_add_fac__tco__ti_ad_add);
            tab_axis_y_u16(ldp_ti_ad_add_mmv, ti_ad_add_2);
            BANK_B(1).ti_ad_add_fac = tab_map_u8(ip_ti_ad_add_fac__tco__ti_ad_add);
            tab_axis_y_u16(ldp_ti_ad_fac_mmv, ti_ad_fac_1);
            BANK_B(0).ti_ad_fac_fac = tab_map_u8(ip_ti_ad_fac_fac__tco__ti_ad_fac);
            tab_axis_y_u16(ldp_ti_ad_fac_mmv, ti_ad_fac_2);
            BANK_B(1).ti_ad_fac_fac = tab_map_u8(ip_ti_ad_fac_fac__tco__ti_ad_fac);
        }
        tab_axis_x_u8(ldp_tco__fac_ti_cat_var, tco);
        fac_ti_cat_var = tab_curve_u8(ip_fac_ti_cat_var__tco);
        tab_axis_x_u8(ldpm_tco_10, tco);
        ti_pvs_tco_fac = tab_curve_u8(ip_ti_pvs_tco_fac__tco);
        tab_axis_x_u8(ldpm_tco_3, tco);
        ti_lgrd_ast = tab_curve_u16(ip_ti_lgrd_ast__tco);
        tab_axis_x_u8(ldpm_tco_18, tco);
        ti_fast_wf_thd_min = tab_curve_u16(ip_ti_fast_wf_thd_min__tco);
        ti_slow_wf_thd_min = tab_curve_u16(ip_ti_slow_wf_thd_min__tco);
        tab_axis_x_u8(ldp_tia_ip_fac_ron_ad_max, tia);
        tab_axis_y_u8(ldp_tco_ip_fac_ron_ad_max, tco);
        fac_ron_ad_max = tab_map_u8(ip_fac_ron_ad_max__tia__tco);
        /* hysteresis: on above c_tco_max_accin, off below sub_u8_sat(c_tco_max_accin, c_tco_max_accin_hys) */
        if (tco > c_tco_max_accin)
            b_FD4A_7 = 1;
        else if (sub_u8_sat(c_tco_max_accin, c_tco_max_accin_hys) > tco)
            b_FD4A_7 = 0;
        break;
    case 4:
        tia_plaus_diag();
        tab_axis_x_u8(ldp_tco__fac_tia_tco_is, tco);
        tab_axis_y_u8(ldp_tia__fac_tia_tco_is, tia);
        fac_tia_tco_is = tab_map_u8(ip_fac_tia_tco_is__tco__tia);
        tab_axis_x_u8(ldp_toil__fac_toil_facron, toil);
        tab_axis_y_u16(ldp_fac_ron_ad__fac_toil_facron, fac_ron_ad);
        fac_toil_facron = tab_map_u8(ip_fac_toil_facron__toil__facron);
        tab_axis_x_u8(ldp_tco__fac_tia_tco, tco);
        tab_axis_y_u8(ldp_tia__fac_tia_tco, tia);
        fac_tia_tco = tab_map_u8(ip_fac_tia_tco__tco__tia);
        tab_axis_x_u8(ldp_tia__fac_knk_diag, tia);
        tab_axis_y_u8(ldp_tco__fac_knk_diag, tco);
        fac_knk_diag = tab_map_u8(ip_fac_knk_diag__tia__tco);
        tab_axis_x_u8(ldpm_tia_1, tia);
        isapwm_tia_fac = tab_curve_u16(ip_isapwm_tia_fac__tia);
        maf_add_tia_fac = tab_curve_u8(ip_maf_add_tia_fac__tia);
        tab_axis_x_u8(ldp_tia__fac_iga_tra, tia);
        tab_axis_y_u8(ldp_fac_ron__fac_iga_tra, fac_ron);
        fac_iga_tra = tab_map_u8(ip_fac_iga_tra__tia__fac_ron);
        tab_axis_x_u8_idx(ldp_tia__fac_knks_thd, tia);
        fac_knks_thd = tab_curve_u8_idx(id_fac_knks_thd__tia);
        tab_axis_x_u8(ldp_tia__isapwm_tia_add, tia);
        v_4085E = tab_curve_u16(ip_isapwm_tia_add__tia) + OFS16_ZERO;
        toil_diag();
        if (toil > toil_max)
            toil_max = toil;
        tab_axis_x_u8(ldp_toil__isapwm_toil_add, v_40434);
        v_40864 = tab_curve_u16(ip_isapwm_toil_add__toil) + OFS16_ZERO;
        tab_axis_x_u8(ldp_toil__tmag, toil);
        tab_axis_y_u8(ldp_tco__tmag, tco);
        tmag = tab_map_u8(ip_tmag__toil__tco);
        tab_axis_x_u8(ldpm_tco_17, tco);
        tab_axis_y_u8(ldpm_tco_st_4, tco_st);
        v_40207 = tab_map_u8(ip_fac_cam_sp_in_is__tco__tco_st) - OFS8_ZERO;
        v_40209 = tab_map_u8(ip_fac_cam_sp_in_pl__tco__tco_st) - OFS8_ZERO;
        v_40206 = tab_map_u8(ip_fac_cam_sp_ex_is__tco__tco_st) - OFS8_ZERO;
        v_40208 = tab_map_u8(ip_fac_cam_sp_ex_pl__tco__tco_st) - OFS8_ZERO;
        v_4020A = tab_map_u8(ip_fac_is_ivvt__tco__tco_st) - OFS8_ZERO;
        v_4020B = tab_map_u8(ip_fac_pl_ivvt__tco__tco_st) - OFS8_ZERO;
        tab_axis_x_u8(ldpm_toil_2, toil);
        BANK_A(0).m_4096B = tab_curve_u8(ip_t_dly_add_ivvt_adc_in__toil);
        BANK_A(0).m_4096C = tab_curve_u8(ip_t_dly_add_ivvt_rtd_in__toil);
        BANK_A(1).m_4096B = tab_curve_u8(ip_t_dly_add_ivvt_rtd_ex__toil);
        BANK_A(1).m_4096C = tab_curve_u8(ip_t_dly_add_ivvt_adc_ex__toil);
        break;
#if SW_VARIANT_70
    cat_clr:
        BANK_B(0).cat_diag_err &= 0xBF;
        BANK_B(1).cat_diag_err &= 0xBF;
        break;
#endif
    }
#if SW_VARIANT_70
    x70_E36A = (uint16)v_40170 << 2;
    if (flag_igk_on && x70_E36A < c70_7098A)
        b70_FD4C_0 = 1;
    else
        b70_FD4C_0 = 0;
#endif
    v_4042D++;
    if (v_4042D > MAP_SLOT_LAST)
        v_4042D = 0;
}

/* lam_b0_adapt_sum_update: per bank k, sum_lam_ti_1 / sum_lam_ti_2 = ti_ad_add_mmv_pr + lam_mv + ti_ad_fac_mmv (offset-0x8000 words, saturated); while tco
   is below c_tco_ti_ad_min, ti_ad_add_mmv_pr and ti_ad_fac_mmv are first scaled by ti_ad_add_fac / ti_ad_fac_fac */
extern uint16 sum_lam_ti_1; /* 430069: 0x40C58 */
extern uint16 sum_lam_ti_2; /* 430069: 0x40C5A */
extern sint16 add_s16_sat(uint16 a, uint16 b);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
/* Update Bank 0 combined lambda adaptation sum sum_lam_ti_1 when coolant temp >= c_tco_ti_ad_min. */
void lam_b0_adapt_sum_update(void) /* 430069: 0x5AC74 */
{
    if (tco >= c_tco_ti_ad_min) {
        sum_lam_ti_1 = add_s16_sat(BANK_B(0).ti_ad_add_mmv_pr, add_s16_sat(BANK_B(0).lam_mv + 0x8000, BANK_B(0).ti_ad_fac_mmv.w + 0x8000)) + 0x8000;
        sum_lam_ti_2 = add_s16_sat(BANK_B(1).ti_ad_add_mmv_pr, add_s16_sat(BANK_B(1).lam_mv + 0x8000, BANK_B(1).ti_ad_fac_mmv.w + 0x8000)) + 0x8000;
    } else {
        sum_lam_ti_1 = add_s16_sat(mulfrac_s16(BANK_B(0).ti_ad_add_mmv_pr, BANK_B(0).ti_ad_add_fac << 8),
                              add_s16_sat(BANK_B(0).lam_mv + 0x8000,
                                          mulfrac_s16(BANK_B(0).ti_ad_fac_mmv.w + 0x8000, BANK_B(0).ti_ad_fac_fac << 8))) + 0x8000;
        sum_lam_ti_2 = add_s16_sat(mulfrac_s16(BANK_B(1).ti_ad_add_mmv_pr, BANK_B(1).ti_ad_add_fac << 8),
                              add_s16_sat(BANK_B(1).lam_mv + 0x8000,
                                          mulfrac_s16(BANK_B(1).ti_ad_fac_mmv.w + 0x8000, BANK_B(1).ti_ad_fac_fac << 8))) + 0x8000;
    }
}

void mon_l2_conversion_init(void) /* 430069: 0x51CD0 */ { lv_err_conv_mon = 0; abc_conv_mon = 0; lv_err_conv_mon_inv = 1; abc_conv_mon_inv = 0xFF; }

/* mon_l2_conversion_check: monitor step on the abc_conv_mon/abc_conv_mon_inv pair (complement-checked flag lv_err_conv_mon / lv_err_conv_mon_inv), the shape of
   mon_l2_tqi_n_max_check: x_E010 must be the complement of x_E011; while x_E012 and x_E010 differ by more than c_v_pvs_2_conv_ratio_hys_mon and either is
   below c_v_conv_thd_deac_mon, count with mon_l2_ctr_inc_check and latch lv_err_conv_mon when it fires; otherwise reset the pair with mon_l2_ctr_dec_check */
extern const uint8 c_v_pvs_2_conv_ratio_hys_mon; /* 430069: 0x7130E */
extern const uint8 c_v_conv_thd_deac_mon; /* 430069: 0x7130D */
extern const uint8 c_abc_inc_conv_mon; /* 430069: 0x712DD */
extern const uint8 c_abc_max_conv_mon; /* 430069: 0x712E7 */
void mon_l2_conversion_check(void) /* 430069: 0x51CDE */
{
    uint8 c;
    x_E004 += 5;
    if (lv_err_conv_mon ^ !lv_err_conv_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    c = x_E010;
    if ((uint8)~x_E011 != x_E010) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (absdiff_s16(x_E012, c) > c_v_pvs_2_conv_ratio_hys_mon && (x_E012 < c_v_conv_thd_deac_mon || c < c_v_conv_thd_deac_mon)) {
        if (mon_l2_ctr_inc_check(&abc_conv_mon, &abc_conv_mon_inv, c_abc_inc_conv_mon, c_abc_max_conv_mon)) {
            lv_err_conv_mon = 1;
            lv_err_conv_mon_inv = 0;
            if (!lv_err_conv_mon) {
                mon_l2_fault_latch = 1;
                mon_l2_fault_latch_inv = 0;
            }
        }
    } else
        mon_l2_ctr_dec_check(&abc_conv_mon, &abc_conv_mon_inv);
    x_E004 = x_E004 << 1;
}

void mon_l2_mtc_iv_shutdown_init(void) /* 430069: 0x51D68 */
{
    lv_off_mtc_mon = 0;
    lv_n_lim_req_mon = 0;
    lv_off_iv_mon = 0;
#if SW_GEN >= 430055
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* no fcut_req_misfire_cat / fcut_req_mon_l2_b in 430037 */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
    lv_off_mtc_iv_mu_mon = 0;
    lv_iv_trans_mon = 0;
    lv_off_mtc_mon_inv = 1;
    lv_n_lim_req_mon_inv = 1;
    lv_off_iv_mon_inv = 1;
    lv_off_mtc_iv_mu_mon_inv = 1;
    lv_iv_trans_mon_inv = 1;
}

/* mon_l2_mtc_iv_shutdown_check: monitor step for the complement-checked flags lv_off_mtc_mon..4 / lv_off_mtc_iv_mu_mon (twins lv_off_mtc_mon_inv..5): a broken pair
   fails the copy check; then, by the request bits, each flag is set (or, in the last branch, cleared) together with its
   twin and read back. x_E007 marks entry (+0x4F) and exit (<<4) */
#define SET_CHK(b, f) { b = 1; f = 0; if (!b) COPY_CHECK_FAIL(); }
void mon_l2_mtc_iv_shutdown_check(void) /* 430069: 0x51DA6 */
{
    x_E007 += 0x4F;
    if ((lv_n_lim_req_mon ^ !lv_n_lim_req_mon_inv) || (lv_off_mtc_mon ^ !lv_off_mtc_mon_inv) || (lv_off_iv_mon ^ !lv_off_iv_mon_inv) || (lv_off_mtc_iv_mu_mon ^ !lv_off_mtc_iv_mu_mon_inv)
        || (lv_iv_trans_mon ^ !lv_iv_trans_mon_inv))
        COPY_CHECK_FAIL();
    if ((lv_err_pvs_mon | lv_err_maf_mon) || (lv_err_n_32_mon | lv_err_tqi_n_max_mon) || (lv_err_tqi_isc_mon | lv_err_tqi_av_mon) || (lv_err_conv_mon | lv_err_tq_loss_mon)
        || (lv_err_tps_mon | lv_err_mu)) {
        SET_CHK(lv_off_mtc_mon, lv_off_mtc_mon_inv)
        if ((lv_err_tqi_n_max_mon | lv_err_mu) || lv_err_tmp_mu) {
            SET_CHK(lv_off_iv_mon, lv_off_iv_mon_inv)
            if (lv_err_tqi_n_max_mon)
                SET_CHK(lv_off_mtc_iv_mu_mon, lv_off_mtc_iv_mu_mon_inv)
        } else
            SET_CHK(lv_n_lim_req_mon, lv_n_lim_req_mon_inv)
    } else if (lv_err_tmp_mu) {
        SET_CHK(lv_iv_trans_mon, lv_iv_trans_mon_inv)
        SET_CHK(lv_off_mtc_mon, lv_off_mtc_mon_inv)
        SET_CHK(lv_off_iv_mon, lv_off_iv_mon_inv)
    } else if (lv_iv_trans_mon) {
        CHK(lv_off_mtc_mon, lv_off_mtc_mon_inv)
        CHK(lv_off_iv_mon, lv_off_iv_mon_inv)
        CHK(lv_iv_trans_mon, lv_iv_trans_mon_inv)
    }
    x_E007 = x_E007 << 4;
}
#undef SET_CHK

void mon_l2_tqi_n_max_init(void) /* 430069: 0x51EA2 */ { lv_err_tqi_n_max_mon = 0; abc_tqi_n_max_mon = 0; lv_err_tqi_n_max_mon_inv = 1; abc_tqi_n_max_mon_inv = 0xFF; }

/* mon_l2_tqi_n_max_check: monitor step on the abc_tqi_n_max_mon/abc_tqi_n_max_mon_inv pair (complement-checked flag lv_err_tqi_n_max_mon / lv_err_tqi_n_max_mon_inv), the same shape as
   cru_mon: while lv_n_lim_etc_mon and mon_l2_rpm_cmp > c_n_max_mtc_lih_thd_mon and i_FDD4 & 0x3F, count with mon_l2_ctr_inc_check and latch lv_err_tqi_n_max_mon when it
   fires; otherwise reset the pair with mon_l2_ctr_dec_check */
extern uint16 i_FDD4;
extern const uint8 c_n_max_mtc_lih_thd_mon; /* 430069: 0x712F4 */
extern const uint8 c_abc_inc_tqi_n_max_mon; /* 430069: 0x712E5 */
extern const uint8 c_abc_max_tqi_n_max_mon; /* 430069: 0x712EF */
void mon_l2_tqi_n_max_check(void) /* 430069: 0x51EB0 */
{
    x_E006 += 5;
    if (lv_err_tqi_n_max_mon ^ !lv_err_tqi_n_max_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_n_lim_etc_mon && mon_l2_rpm_cmp > c_n_max_mtc_lih_thd_mon && (i_FDD4 & 0x3F) != 0) {
        if (mon_l2_ctr_inc_check(&abc_tqi_n_max_mon, &abc_tqi_n_max_mon_inv, c_abc_inc_tqi_n_max_mon, c_abc_max_tqi_n_max_mon)) {
            lv_err_tqi_n_max_mon = 1;
            lv_err_tqi_n_max_mon_inv = 0;
            if (!lv_err_tqi_n_max_mon) {
                mon_l2_fault_latch = 1;
                mon_l2_fault_latch_inv = 0;
            }
        }
    } else
        mon_l2_ctr_dec_check(&abc_tqi_n_max_mon, &abc_tqi_n_max_mon_inv);
    x_E006 = x_E006 << 1;
}

void mon_l2_rpm_error_init(void) /* 430069: 0x51F1A */
{
    lv_err_n_32_mon = 0;
    lv_err_n_32_mon_inv = 1;
    if (lv_err_n_32_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    mon_l2_rpm_cmp = 0;
    v_40007 = 0xFF;
    if (mon_l2_rpm_cmp != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    abc_n_32_mon = 0;
    abc_n_32_mon_inv = 0xFF;
    if (abc_n_32_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
}

extern uint8 n_32_sub_mon; /* 430069: 0x40006 */
extern const uint8 c_n_32_dif_max_mon; /* 430069: 0x712F2 */
extern const uint8 c_abc_inc_n_32_mon; /* 430069: 0x712E1 */
extern const uint8 c_abc_max_n_32_mon; /* 430069: 0x712EB */

/* mon_l2_rpm_plaus_check (037 f37_51EDC): Level-2 engine speed monitor comparing n_32 against
   937500 / x_E59C (saturated to u8 in n_32_sub_mon), debouncing into lv_err_n_32_mon / lv_err_n_32_mon_inv
   and updating the complement-checked pair mon_l2_rpm_cmp / v_40007. Program-flow x_E004: +13, >> 2. */
/* Level-2 safety monitor: engine speed plausibility check (updates x_E004). */
void mon_l2_rpm_plaus_check(void) /* 430069: 0x51F4C */
{
    uint16 p;
    uint8 n_l2, n_l1;

    x_E004 += 13;
    if (lv_err_n_32_mon ^ !lv_err_n_32_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if ((uint8)~v_40007 != mon_l2_rpm_cmp) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    n_l1 = n_32;
    p = x_E59C;
    if (p < 0xFFFF) {
        n_32_sub_mon = n_l2 = sat_u16_u8(div_u32_u16_sat(937500UL, p));
        if (absdiff_s16(n_l1, n_l2) > c_n_32_dif_max_mon) {
            if (mon_l2_ctr_inc_check(&abc_n_32_mon, &abc_n_32_mon_inv, c_abc_inc_n_32_mon, c_abc_max_n_32_mon)) {
                lv_err_n_32_mon = 1;
                lv_err_n_32_mon_inv = 0;
                if (!lv_err_n_32_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        } else {
            mon_l2_ctr_dec_check(&abc_n_32_mon, &abc_n_32_mon_inv);
        }
    } else {
        n_32_sub_mon = n_l2 = 0;
        if (n_l1 > (uint16)c_n_32_dif_max_mon + 14) {
            if (mon_l2_ctr_inc_check(&abc_n_32_mon, &abc_n_32_mon_inv, c_abc_inc_n_32_mon, c_abc_max_n_32_mon)) {
                lv_err_n_32_mon = 1;
                lv_err_n_32_mon_inv = 0;
                if (!lv_err_n_32_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        } else {
            mon_l2_ctr_dec_check(&abc_n_32_mon, &abc_n_32_mon_inv);
        }
    }
    if (lv_err_n_32_mon && n_l2 > n_l1) {
        mon_l2_rpm_cmp = n_l2;
        v_40007 = ~n_l2;
        if (n_l2 != mon_l2_rpm_cmp) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    } else {
        mon_l2_rpm_cmp = n_l1;
        v_40007 = ~n_l1;
        if (n_l1 != mon_l2_rpm_cmp) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
    x_E004 = x_E004 >> 2;
}

void mon_l2_pvs_ratio_init(void) /* 430069: 0x5206E */
{
    lv_err_pvs_ratio_mon = 0;
    lv_err_pvs_mon = 0;
    v_4000B = 0;
    pv_av_mon = 0;
    lv_err_pvs_ratio_mon_inv = 1;
    lv_err_pvs_mon_inv = 1;
    v_4000C = 0xFF;
    v_4000A = 0xFF;
}

/* Clear Level-2 safety monitor fault latch mon_l2_fault_latch and set its mirror mon_l2_fault_latch_inv. */
void mon_l2_fault_flag_clear(void) /* 430069: 0x5227E */ { mon_l2_fault_latch = 0; mon_l2_fault_latch_inv = 1; }

void mon_l2_tco_mirror_init(void) /* 430069: 0x52284 */
{
    uint8 c;
    c = tco;
    tco_mon = c;
    v_40011 = ~c;
    if (c != tco_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    t_tco_grd_mon = 0;
    v_40012 = 0xFF;
    if (t_tco_grd_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
}

/* mon_l2_tco_plaus_check (037 f37_52246): complement-checked pair tco_mon/v_40011 (value) and t_tco_grd_mon/v_40012 (delay).  Both are
   checked on entry; with lv_tqi_mon_act_mon the value slews (slew_u16, step c_tco_grd_max_mon) toward tco, or tco_model_est when that is
   above c_tco_sub_thd_max_mon while tco is below c_tco_thd_min_mon, once the delay has run down (then reloaded from c_t_tco_grd_max_mon); without it
   the value follows tco and the delay is 0.  Both pairs are written back and checked; x_E004 marks entry (+7)
   and exit (doubled). */
extern const uint8 c_t_tco_grd_max_mon; /* 430069: 0x71302 */
extern const uint8 c_tco_grd_max_mon; /* 430069: 0x71304 */
extern const uint8 c_tco_sub_thd_max_mon; /* 430069: 0x71305 */
extern const uint8 c_tco_thd_min_mon; /* 430069: 0x71306 */
/* Level-2 safety monitor: coolant temperature mirror & plausibility check. */
void mon_l2_tco_plaus_check(void) /* 430069: 0x522B6 */
{
    uint8 t, m, b, a;
    x_E004 += 7;
    a = tco_mon;
    if ((uint8)~v_40011 != tco_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    b = t_tco_grd_mon;
    if ((uint8)~v_40012 != t_tco_grd_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_tqi_mon_act_mon) {
        m = tco;
        t = tco_model_est;
        if (t > c_tco_sub_thd_max_mon && m < c_tco_thd_min_mon)
            m = t;
        if (b == 0) {
            a = slew_u16(m, a, c_tco_grd_max_mon);
            b = c_t_tco_grd_max_mon;
        } else
            b--;
    } else {
        a = tco;
        b = 0;
    }
    t_tco_grd_mon = b;
    v_40012 = ~b;
    if (b != t_tco_grd_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    tco_mon = a;
    v_40011 = ~a;
    if (a != tco_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    x_E004 += x_E004;
}

void mon_l2_tqi_av_init(void) /* 430069: 0x5250A */ { lv_err_tqi_av_mon = 0; abc_tqi_av_mon = 0; lv_err_tqi_av_mon_inv = 1; abc_tqi_av_mon_inv = 0xFF; }

/* mon_l2_tqi_av_check: monitor step on the abc_tqi_av_mon/abc_tqi_av_mon_inv pair (complement-checked flag lv_err_tqi_av_mon / lv_err_tqi_av_mon_inv): with lv_tqi_mon_act_mon,
   tqi_dif_mon = tqi_av_mon - v_406AD (saturated) against the threshold tqi_dif_max_mon from the map over mon_l2_rpm_cmp/v_406AD; above it
   count with mon_l2_ctr_inc_check and latch lv_err_tqi_av_mon when it fires, otherwise reset the pair with mon_l2_ctr_dec_check; x_E007 marks entry
   (+13) and exit (>>2) */
extern uint8 tqi_dif_mon; /* 430069: 0x40015 */
extern uint8 tqi_dif_max_mon; /* 430069: 0x40016 */
extern const uint8 c_abc_inc_tqi_av_mon; /* 430069: 0x712E4 */
extern const uint8 c_abc_max_tqi_av_mon; /* 430069: 0x712EE */
void mon_l2_tqi_av_check(void) /* 430069: 0x52518 */
{
    uint8 b, a;
    x_E007 += 13;
    if (lv_err_tqi_av_mon ^ !lv_err_tqi_av_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_tqi_mon_act_mon) {
        tqi_dif_mon = a = sub_u8_sat(tqi_av_mon, v_406AD);
        tab_axis_x_u8(ldp_n_32__tqi_dif_max_mon, mon_l2_rpm_cmp);
        tab_axis_y_u8(ldp_tqi_sp__tqi_dif_max_mon, v_406AD);
        tqi_dif_max_mon = b = tab_map_u8(ip_tqi_dif_max_mon);
        if (a > b) {
            if (mon_l2_ctr_inc_check(&abc_tqi_av_mon, &abc_tqi_av_mon_inv, c_abc_inc_tqi_av_mon, c_abc_max_tqi_av_mon)) {
                lv_err_tqi_av_mon = 1;
                lv_err_tqi_av_mon_inv = 0;
                if (!lv_err_tqi_av_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        } else
            mon_l2_ctr_dec_check(&abc_tqi_av_mon, &abc_tqi_av_mon_inv);
    }
    x_E007 = x_E007 >> 2;
}

void mon_l2_cruise_inhibit_init(void) /* 430069: 0x52CC4 */
{
    lv_cru_inh_mon = 0;
    lv_cru_inh_mon_inv = 1;
    if (lv_cru_inh_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    pvs_cru_mon = 0;
    v_4004F = 0xFF;
    if (pvs_cru_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    t_cru_inh_mon = 0;
    v_40050 = 0xFF;
    if (t_cru_inh_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    abc_cru_mon = 0;
    v_40051 = 0xFF;
    if (abc_cru_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
}

void mon_l2_maf_error_init(void) /* 430069: 0x52E0E */
{
    lv_err_maf_mon = 0;
    lv_err_maf_mon_inv = 1;
    if (lv_err_maf_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    maf_sub_mmv_mon = 0;
    v_404F8 = 0xFFFF;
    if (maf_sub_mmv_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    abc_maf_mon = 0;
    v_4005D = 0xFF;
    if (abc_maf_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    maf_mon = 0;
    v_4005C = 0xFF;
    if (maf_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    lv_err_tps_mon = 0;
    b_FDFE_0 = 1;
    if (lv_err_tps_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    abc_tps_ratio_mon = 0;
    v_4005E = 0xFF;
    if (abc_tps_ratio_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
}

void func_mon_run(void) /* 430069: 0x53234; name inferred */
{
    mon_l2_fault_flag_clear();
    mon_l2_reset_and_check_environment();
    mon_l2_conversion_init();
    mon_l2_tco_mirror_init();
    mon_l2_rpm_error_init();
    mon_l2_pvs_ratio_init();
    mon_l2_maf_error_init();
    mon_l2_tqi_n_max_init();
    amt_ctr_mon();
    mon_l2_cruise_inhibit_init();
    iga_ch_mon();
    tqi_mon();
    mon_l2_tqi_av_init();
    mon_l2_mtc_iv_shutdown_init();
}

void mon_l2_reset_and_check_environment(void) /* 430069: 0x53554 */
{
    envd_3_mon = 0;
    envd_2_mon = 0;
    envd_1_mon = 0;
    envd_0_mon = 0;
    CHK(lv_igk_mon, b_FDFE_6)
    CHK(lv_n_lim_etc_mon, b_FDFE_7)
    CHK(lv_tqi_mon_act_mon, b_FDFE_1)
    CHK(lv_err_tqi_isc_mon, b_FDFE_8)
    CHK(lv_brake_mon, b_FDFE_2)
    CHK(lv_err_v_ref_1_mon, b_FDFE_3)
    CHK(lv_err_v_ref_2_mon, b_FDFE_4)
    CHK(lv_err_tq_loss_mon, b_FDFE_5)
    CLR_INV(pvs_av_mon, v_4007E);
    if (pvs_av_mon != 0)
        COPY_CHECK_FAIL();
}


extern const uint8 c_6D08E[];
extern void fmon_report(uint8 *a, const uint8 *b);
extern void mon_l2_fault_env_check(void), mon_l2_conversion_check(void), mon_l2_tco_plaus_check(void), mon_l2_rpm_plaus_check(void);
extern void pvs_ratio_mon(void), mon_l2_maf_error_check(void), mon_l2_tqi_n_max_check(void), vlim_l2_speed_monitor(void), cru_mon(void);
extern void mon_l2_ign_tq_limit(void), mon_l2_load_limit_step(void), mon_l2_tqi_av_check(void), mon_l2_mtc_iv_shutdown_check(void);
extern uint16 i_FDAE;
extern uint8 v_40063;
extern bit b_FDC4_7;
extern bit b_FDDC_0, b_FDDC_1, b_FDDC_2, b_FDDC_3, b_FDDC_4, b_FDDC_6, b_FDDC_7;
extern bit b_FDDC_8, b_FDDC_9, b_FDDC_10, b_FDDC_11, b_FDDC_12, b_FDDC_14, b_FDDC_15;

#define PACK_MON_BYTES() \
    i_FDAE = 0; \
    scratch_bit0 = lv_err_conv_mon; \
    scratch_bit1 = lv_msr_inh_mon; \
    scratch_bit2 = lv_err_n_32_mon; \
    b_FDAE_3 = lv_err_tqi_isc_mon; \
    scratch_bit4 = lv_err_pvs_mon; \
    scratch_bit5 = lv_err_tps_mon; \
    b_FDAE_6 = lv_err_maf_mon; \
    b_FDAE_7 = lv_cru_inh_mon; \
    x_E7D8 = (uint8)i_FDAE; \
    x_E7DB = (uint8)~(uint8)i_FDAE; \
    i_FDAE = 0; \
    scratch_bit0 = lv_err_tqi_av_mon; \
    scratch_bit1 = SCHED_MON_BIT_FD0A_6; \
    scratch_bit2 = 0; \
    b_FDAE_3 = 0; \
    scratch_bit4 = lv_mtc_cur_off; \
    if (pv_av_mon != 0) scratch_bit5 = 0; else scratch_bit5 = 1; \
    b_FDAE_6 = lv_n_lim_etc_lih_rev; \
    b_FDAE_7 = lv_n_lim_etc_lih; \
    x_E7D9 = (uint8)i_FDAE; \
    x_E7DC = (uint8)~(uint8)i_FDAE;

#define CLR_MON_BYTES() \
    x_E7D8 = 0; \
    x_E7DB = 0xFF; \
    x_E7D9 = 0; \
    x_E7DC = 0xFF; \
    x_E7DA = 0x55;

/* mon_l2_sched_round_robin (037 52C3A): function-monitor status latch and 4-slot round-robin scheduler */
void mon_l2_sched_round_robin(void) /* 430069: 0x5326E */
{

    if (lv_err_tqi_n_max_mon)
        x_E7DA = 0xAA;
    if (!b_FDC4_7 && x_E7DA == 0xAA) {
        PACK_MON_BYTES()
        if (x_E7D8 == (uint8)~x_E7DB && x_E7D9 == (uint8)~x_E7DC) {
            fmon_fault_type = 1;
            FLT_REPORT(FLT_151, c_6D08E + 22 * FLT_151, b_FDC4_7)
        } else {
            CLR_MON_BYTES()
        }
    }
    if (x_E7DA == 0xAA) {
        if (!b_FDC4_7) {
            if (x_E7D8 == (uint8)~x_E7DB && x_E7D9 == (uint8)~x_E7DC) {
                fmon_fault_type = 1;
                FLT_REPORT(FLT_151, c_6D08E + 22 * FLT_151, b_FDC4_7)
            } else {
                CLR_MON_BYTES()
            }
        }
    } else if (lv_err_tqi_n_max_mon) {
        PACK_MON_BYTES()
        x_E7DA = 0xAA;
    }
    switch (v_40063++) {
    case 0:
        mon_l2_fault_env_check();
        mon_l2_conversion_check();
        mon_l2_tco_plaus_check();
        mon_l2_rpm_plaus_check();
        if (x_E004 == 0x0E) {
            x_E004 = 3;
            b_FDDC_1 = !b_FDDC_9;
        }
        break;
    case 1:
        pvs_ratio_mon();
        mon_l2_maf_error_check();
        if (x_E005 == 0x2E) {
            x_E005 = 3;
            b_FDDC_2 = !b_FDDC_10;
        }
        break;
    case 2:
        mon_l2_tqi_n_max_check();
        vlim_l2_speed_monitor();
        cru_mon();
        if (x_E006 == 0x0E) {
            x_E006 = 3;
            b_FDDC_3 = !b_FDDC_11;
        }
        break;
    case 3:
        mon_l2_ign_tq_limit();
        mon_l2_load_limit_step();
        mon_l2_tqi_av_check();
        mon_l2_mtc_iv_shutdown_check();
        if (x_E007 == 0xD0) {
            x_E007 = 3;
            b_FDDC_4 = !b_FDDC_12;
        }
        v_40063 = 0;
        if (x_E009 == 3) {
            x_E009 = 3;
            b_FDDC_6 = !b_FDDC_14;
        }
        if (x_E00A == 3) {
            x_E00A = 3;
            b_FDDC_7 = !b_FDDC_15;
        }
        break;
    default:
        COPY_CHECK_FAIL();
        v_40063 = 0;
        break;
    }
    if (x_E003 == 3) {
        x_E003 = 3;
        b_FDDC_0 = !b_FDDC_8;
    }
}

#undef PACK_MON_BYTES
#undef CLR_MON_BYTES



/* Foreground task ring-buffer push helpers (32-entry byte rings; on overflow drop oldest and set overflow bit) */

void task_queue_hi_push(uint8 task_id) /* 430069: 0x60000; name inferred */
{
    task_q_hi_buf[task_q_hi_wr] = task_id;
    task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
    if (task_q_hi_wr == task_q_hi_rd) {
        flag_task_q_hi_ovf = 1;
        task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
    }
}

void task_queue_mid_push(uint8 task_id) /* 430069: 0x60030; name inferred */
{
    task_q_med_buf[task_q_med_wr] = task_id;
    task_q_med_wr = (task_q_med_wr + 1) & 0x1F;
    if (task_q_med_wr == task_q_med_rd) {
        flag_task_q_med_ovf = 1;
        task_q_med_rd = (task_q_med_rd + 1) & 0x1F;
    }
}

void task_queue_lo_push(uint8 task_id) /* 430069: 0x60060; name inferred */
{
    task_q_lo_buf[task_q_lo_wr] = task_id;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

/* Initialize foreground scheduler tick dividers once fault reporting is enabled (flag_igk_on) */
void sched_timers_init(void) /* 430069: 0x609BE; name inferred */
{
    sched_div_10ms = 1;
    sched_div_100ms = 2;
    sched_div_1s = 1;
}

extern sint8 tam; /* 430069: 0x40101 */
/* sched_task_100ms_engine (037 f37_2DA3C): scheduler task, slot 7 of the task table fp_6E3BE (037 fp_6DEFE, same slot between the
   twins of ivvt_pwm_vb_cor and sched_task_air_load).  Idle-cycle count x_E2A4 (b_FD34_12 at c_t_cycnr_is), gear/vs axes for the
   hysteresis maps (fac_iga_tra_gear, n_hys_min_puc), the tia-based tco limit (b_FD4A_8), the module calls, the maf_kgh sums
   maf_int_down_puc_post / maf_int_down_puc (limited), the t_puc_int_ect_diag count.  430069 only: fmon_flt012_cycle_diag, fmon_cat_warm_diag and the tail from lam_v401ba_map_update (the
   v_401B3 hold time restarted on an edge of opst_idle or flag_ac_clutch_on or vs dropping to 0). */
extern const uint8 c_vs_min_tra_drv; /* 430069: 0x70DE9 */
extern const uint8 c_tco_vls_down_diag_min; /* 430069: 0x70D29 */
extern const uint8 c_70C84;
extern const uint16 c_t_ast_tam_diag_sa; /* 430069: 0x7084C */
extern uint8 tam_mon_sa; /* 430069: 0x401B1 */
extern uint8 v_401B2;
extern void vlim_gear_ratio_calc(void);
extern uint8 tia_to_tco_scale(uint8 x);
#if SW_GEN < 430055
extern void f37_10000(void);
#endif
extern void disa_flap_ctrl_update(void);
extern void opstate_alt_load_corr(void);
extern void teg_model_factors_calc(void);
extern void fmem_idle_adapt_diag(void);
extern void sens_maf_accum_step(void);
extern void immo_state_machine(void);
extern void idle_ac_clutch_delay_update(void);
extern void vls_eol_rich_lean_test_step(void);
extern void lam_postcat_active_fsm(void);
extern void vlim_can_speed_latch(void);
extern void sens_load_diff_accum(void);
extern void thr_ecfpwm_ramp_step(void);
extern void fmon_flt097_diff_diag(void);
extern void fmon_update_active_flags(void);
extern void lam_v401ba_map_update(void);
extern void fmon_flt160_diag(void);
extern void fmon_flt161_diag(void);
extern void sens_teg_diag_step(void);
extern void fmon_flt012_cycle_diag(void);
extern uint8 tab_dcurve_b_u8_idx(uint16 t, uint16 x);
extern bit b_FD2E_10, b_FD2E_9;
void sched_task_100ms_engine(void) /* 430069: 0x58740; name inferred */
{
	if (flag_igk_on && x_E2A4 < 0xFFFF) {
		x_E2A4++;
		if (c_t_cycnr_is <= x_E2A4)
			b_FD34_12 = 1;
	}
	iga_overrun_and_phase_ctrl();
	vlim_gear_ratio_calc();
	if (cfg_trans_auto && vs < c_vs_min_tra_drv)
		tab_axis_x_u8(ldpm_gear_1, 0);
	else
		tab_axis_x_u8(ldpm_gear_1, gear);
	tab_axis_y_u8(ldp_vs__fac_iga_tra_gear, vs);
	fac_iga_tra_gear = tab_map_u8(ip_fac_iga_tra_gear__gear__vs);
	tab_axis_x_u8_idx(ldpm_vs_2, vs);
	tab_axis_y_u8_idx(ldpm_gear_2, gear);
	if (flag_at_in_gear)
		n_hys_min_puc = tab_map_u8_idx(id_n_hys_min_puc_dri__vs__gear);
	else
		n_hys_min_puc = tab_map_u8_idx(id_n_hys_min_puc__vs__gear);
	disa_flap_ctrl_update();
	opstate_alt_load_corr();
	if (t_ast > c_t_ast_tam_diag_sa) {
		if (can_rx_slot1_valid || c_conf_cru_main_swi)
			tam_mon_sa = tia_to_tco_scale(tia);
		else
			tam_mon_sa = tam;
		if (tab_dcurve_b_u8_idx(TB_f58740_3, (uint8)(tam_mon_sa + 0x80)) > tco)
			b_FD4A_8 = 1;
		else
			b_FD4A_8 = 0;
	} else
		b_FD4A_8 = 0;
	sa_diag_release_ctrl();
	if (cfg_sa_diag_dis)
		teg_model_factors_calc();
	if (b_FD1C_1)
		opstate_fan_or_aux_req();
	fmem_idle_adapt_diag();
	sens_maf_accum_step();
	if (v_401E2)
		immo_state_machine();
	if (ds2_mem_write_tmr && ds2_mem_write_tmr != 5)
		opstate_start_seq_update();
	idle_ac_clutch_delay_update();
	fmon_brake_sw_plaus_diag();
	sched_task_flag_debounce();
	if (ds2_act_etc_state == 1)
		vls_eol_rich_lean_test_step();
	if ((cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) && !b_FD3C_12) {
		if (ds2_act_etc_state != 1) {
			if (tco > c_tco_vls_down_diag_min && b_FD3C_13)
				lam_postcat_active_fsm();
			else {
				v40133_mask_clr(1);
				vls_eol_ti_factor_1 = 0x80;
				vls_eol_ti_factor_2 = 0x80;
				if (!lv_vls_down_maf_int_puc)
					maf_int_puc_vls_down = 0;
				if (!lv_vls_down_maf_int)
					maf_int_vls_down = 0;
				maf_int_diag_afl = 0;
				maf_int_diag_afr = 0;
				v_403DB = 0;
			}
		} else {
			v40133_mask_clr(1);
			if (!lv_vls_down_maf_int_puc)
				maf_int_puc_vls_down = 0;
			if (!lv_vls_down_maf_int)
				maf_int_vls_down = 0;
			maf_int_diag_afl = 0;
			maf_int_diag_afr = 0;
			v_403DB = 0;
		}
	}
	if (!opst_puc) {
		maf_int_down_puc_post = add_u16_sat(maf_int_down_puc_post, maf_kgh >> 2);
		if (maf_int_down_puc_post > c_maf_int_vls_cat_post_puc)
			maf_int_down_puc_post = c_maf_int_vls_cat_post_puc;
	} else {
		maf_int_down_puc = add_u16_sat(maf_int_down_puc, maf_kgh >> 2);
		if (maf_int_down_puc > c_maf_int_vls_cat_puc)
			maf_int_down_puc = c_maf_int_vls_cat_puc;
	}
	sens_teg_diag_step();
#if SW_GEN >= 430055
	amb_press_sensor_update();
#else
	f37_10000();   /* the 430037 ambient pressure task, other code (see amb_press_sensor_update) */
#endif
	if (lv_t_rel_can_rec && !b_FD1E_9 && !b_FD48_4)
		vlim_can_speed_latch();
	if (!opst_stop && (!teg_dew_b2_dry || !teg_dew_b1_dry))
		sens_load_diff_accum();
#if SW_GEN >= 430066
	fmon_flt012_cycle_diag();
#endif
#if SW_GEN >= 430066
	fmon_cat_warm_diag();
#endif
	thr_ecfpwm_ramp_step();
	adc_oil_or_sw_debounce();
	fmon_flt097_diff_diag();
	fmon_update_active_flags();
	if (!b_FD48_11 && v_40440 == 1 && opst_puc && t_puc_int_ect_diag < 0xFFFF)
		t_puc_int_ect_diag++;
#if SW_GEN >= 430064   /* 430037 ends here */
#if SW_GEN >= 430066
	lam_v401ba_map_update();
	fmon_tam_tco_plaus_diag();
#endif
	if ((opst_idle && !b_FD2E_9) || b_FD20_15 || flag_ac_clutch_on != b_FD2E_10 || (vs == 0 && v_401B2 > 0)) {
		v_401B3 = c_70C84;
		b_FD20_15 = 0;
	}
	b_FD2E_9 = opst_idle;
	b_FD2E_10 = flag_ac_clutch_on;
	v_401B2 = vs;
	if (v_401B3)
		v_401B3--;
#if SW_GEN >= 430066
	fmon_flt160_diag();
	fmon_flt161_diag();
#endif
#endif
}

/* task_queue_hi_push_2b (037 0x1FC86): queues event code 0x2B/0x2C in the task_q_hi_buf ring (head task_q_hi_wr, tail task_q_hi_rd, flag_task_q_hi_ovf = overrun), as can.c */
void task_queue_hi_push_2b(void) /* 430069: 0x1FA1E; name inferred */
{
    task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_2B;
    task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
    if (task_q_hi_wr == task_q_hi_rd) {
        flag_task_q_hi_ovf = 1;
        task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
    }
}

/* task_queue_lo_push_2c (037 0x1FCB8): queues event code 0x2C/0x2D in the task_q_lo_buf ring (head task_q_lo_wr, tail task_q_lo_rd, flag_task_q_lo_ovf = overrun), as ee_event_3e_enqueue */
void task_queue_lo_push_2c(void) /* 430069: 0x1FA50; name inferred */
{
    task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_2C;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
extern uint8 rom_ident_fail_flag_get(void);

extern const uint8 c_t_cru_asr_off; /* 430069: 0x70C7A */
extern const uint8 c_t_cru_esp_brake_off; /* 430069: 0x70C7B */
extern const uint8 c_t_cru_esp_off; /* 430069: 0x70C7C */
extern const uint8 c_n_min_knk_ad_at; /* 430069: 0x70C14 */
extern uint8 knk_ad_min_rpm_idx_at; /* 430069: 0x403A1 */
extern void lam_b0_adapt_sum_update(void), sens_o2_heater_diag(void), lam_bank_d25_bit4_check(void), vs_max_toil_limit(void);


void sched_task_flag_debounce(void) /* 430069: 0x1BC50; name inferred */
{
	lv_cru_off_by_asr_esp_ctl = 0;
	if (lv_plaus_asr_ctl) {
		if (v_400C8 < 0xFF)
			v_400C8++;
		if (lv_plaus_asr) {
			if (lv_plaus_esp_ctl) {
				if (v_400C8 > c_t_cru_esp_off)
					lv_cru_off_by_asr_esp_ctl = 1;
				return;
			}
			if (v_400C8 > c_t_cru_asr_off)
				lv_cru_off_by_asr_esp_ctl = 1;
			return;
		}
		if (lv_plaus_esp_ctl) {
			if (v_400C8 > c_t_cru_esp_brake_off)
				lv_cru_off_by_asr_esp_ctl = 1;
			return;
		}
		v_400C8 = 0;
		return;
	}
	v_400C8 = 0;
}

void task_queue_lo_push_2f(void) /* 430069: 0x1F076; name inferred */
{
	x_E404 = 2;
	task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_2F;
	task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
	if (task_q_lo_wr == task_q_lo_rd) {
		flag_task_q_lo_ovf = 1;
		task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
	}
}

void task_queue_lo_push_18(void) /* 430069: 0x2FE9E; name inferred */
{
	task_q_lo_buf[task_q_lo_wr] = 0x18;
	task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
	if (task_q_lo_wr == task_q_lo_rd) {
		flag_task_q_lo_ovf = 1;
		task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
	}
	x_E3D4 = 5;
}


void task_queue_lo_push_21(void) /* 430069: 0x3179C; name inferred */
{
	task_q_lo_buf[task_q_lo_wr] = 0x21;
	task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
	if (task_q_lo_wr == task_q_lo_rd) {
		flag_task_q_lo_ovf = 1;
		task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
	}
	isa_ad_cycle_timer = 1;
	lv_cycnr_is = 1;
	b_FD36_1 = 1;
}

extern const uint8 c_n_max_cyl_lam; /* 430069: 0x70BF6 */
extern void sfr_cc26_t7_arm(void), sfr_cc26_disable(void), fmon_cam_pulse_count(void);

void task_queue_hi_push_sync(void) /* 430069: 0x3F044; name inferred */
{
	if (opst_stop && !b_FD84_4) {
		task_q_hi_buf[task_q_hi_wr] = 12;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	}
	task_q_hi_buf[task_q_hi_wr] = 13;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
	task_q_hi_buf[task_q_hi_wr] = 0x14;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
	task_q_hi_buf[task_q_hi_wr] = 15;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
	if (cfg_cat_2bank_4o2 || cfg_cat_2bank_2o2) {
		if (n_32 < c_n_max_cyl_lam) {
			task_q_hi_buf[task_q_hi_wr] = 0x10;
			task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
			if (task_q_hi_wr == task_q_hi_rd) {
				flag_task_q_hi_ovf = 1;
				task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
			}
			if (!b_FD70_4)
				sfr_cc26_t7_arm();
		} else {
			ti_cyl_lam_by_firing_order[cyl_idx_cur] = 0x8000;
			if (b_FD70_4)
				sfr_cc26_disable();
		}
	}
	task_q_hi_buf[task_q_hi_wr] = 0x11;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
	fmon_cam_pulse_count();
	if (cam_pulse_diag_cnt == 0) {
		task_q_med_buf[task_q_med_wr] = 0x15;
		task_q_med_wr = (task_q_med_wr + 1) & 0x1F;
		if (task_q_med_wr == task_q_med_rd) {
			flag_task_q_med_ovf = 1;
			task_q_med_rd = (task_q_med_rd + 1) & 0x1F;
		}
	}
	if (cam_pulse_diag_cnt == 1 || cam_pulse_diag_cnt == 4) {
		if (cam_pulse_diag_cnt == 1)
			vanos_cam_ctrl_en = 1;
		task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_2A;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	}
	if (b_FD6E_1) {
		task_q_hi_buf[task_q_hi_wr] = 0x12;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	} else if (b_FD1C_5) {
		fv_41CE8 = cyl_idx_cur;
		task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_3A;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	}
}

/* sched_task_slow_diag: task. Runs fmon_crank_req_latch (430069 only) and sched_init_step_gate, sets b_FD7C_3/b_FD7C_14 above c_n_max_n_isa; while lv_vs_max_fcut is set and
   n_32 <= c_n_min_vs_max, clears bit 1 of v_401AF (flag_afterrun_req, and flag_afterrun_out unless flag_ds2_relay_ovr, follow its being 0) and
   resets v_4047D, lv_vs_max_fcut, the low six bits of i_FDAC, x_E422 and b_FDAC_6. Then the b_FD48_0/1 toggle with
   hysteresis 0x8C..0x92 on n_32, the b_FD44_1 path, the cycnr_puc count-down and the cfg_sa_diag_dis calls. */
extern const uint8 c_n_max_n_isa; /* 430069: 0x70C09 */
extern const uint8 c_conf_n_hys_puc; /* 430069: 0x70B23 */
extern const uint8 c_conf_n_hys_puc_dri; /* 430069: 0x70B24 */
extern bit opst_start, opst_part_load, cfg_sa_diag_dis;
extern void fmon_crank_req_latch(void), sched_init_step_gate(void), opstate_rpm_window_fsm(void), isa_speed_err_update(void), opstate_full_load_and_ac_step(void), opstate_mode_update(void),
	load_model_airmass_calc(void), fuel_wall_film_trans_step(void), flt_env_box_update(uint8 *p), teg_model_update(void), sa_diag_flow_fsm(void);
void sched_task_slow_diag(void) /* 430069: 0x3F2C0; name inferred */
{
#if SW_GEN >= 430056   /* 430037 has no fmon_crank_req_latch (see the FD72_10 bits-map note) */
	fmon_crank_req_latch();
#endif
	sched_init_step_gate();
	if (n_32 > c_n_max_n_isa) {
		b_FD7C_3 = 1;
		b_FD7C_14 = 1;
	} else
		b_FD7C_3 = 0;
	if (lv_vs_max_fcut && n_32 <= c_n_min_vs_max) {
		v_401AF &= 0xFD;
		if (v_401AF == 0) {
			flag_afterrun_req = 1;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 1;
		} else {
			flag_afterrun_req = 0;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 0;
		}
		v_4047D = 0;
		lv_vs_max_fcut = 0;
#if SW_GEN >= 430055   /* 430037: the field clear is not atomic */
		_atomic(1);
#endif
		_bfld(i_FDAC, 0x003F, 0x0000);
		x_E422 = 0;
		b_FDAC_6 = 0;
	}
	opstate_rpm_window_fsm();
	isa_speed_err_update();
	i_FD98 = 0;
	if (b_FD4E_1 || b_FD36_8)
		lv_ast = 1;
	else
		lv_ast = 0;
	lv_reac = ign_ramp_hold_flag;
	if ((sint16)n_32 > 0x0092 || (b_FD48_1 && (!b_FD48_0 || n_32 > 0x8C))) {
		b_FD48_1 = 1;
		v_40425 = 1;
		b_FD48_0 ^= 1;
	} else {
		b_FD48_1 = 0;
		v_40425 = 0;
		b_FD48_0 = 0;
	}
	if (!b_FD48_0) {
		if (b_FD44_1) {
			opstate_full_load_and_ac_step();
			if (n_32 < v_401AA && c_n_grd_min > eng_rpm_accel && lv_ct)
				b_FD48_2 = 1;
			else
				b_FD48_2 = 0;
			opstate_mode_update();
			b_FD44_1 = 0;
		}
		if (!opst_start)
			load_model_airmass_calc();
		fuel_wall_film_trans_step();
		flt_env_box_update(&v_410D6);
	}
	if (!opst_puc || b_FD2C_13) {
		if (cycnr_puc != 0) {
			cycnr_puc--;
			if (cycnr_puc == 0) {
				if (flag_at_in_gear) {
					if (c_conf_n_hys_puc_dri == 0) {
						b_FD2C_14 = 1;
						n_hys_puc = n_hys_min_puc;
					}
				} else {
					if (c_conf_n_hys_puc == 0) {
						b_FD2C_14 = 1;
						n_hys_puc = n_hys_min_puc;
					}
				}
				b_FD2C_13 = 0;
			}
		}
	}
	if (opst_part_load && !b_FD2C_13) {
		if (flag_at_in_gear) {
			if (c_conf_n_hys_puc_dri != 0) {
				b_FD2C_14 = 1;
				n_hys_puc = n_hys_min_puc;
			}
		} else {
			if (c_conf_n_hys_puc != 0) {
				b_FD2C_14 = 1;
				n_hys_puc = n_hys_min_puc;
			}
		}
	}
	if (cfg_sa_diag_dis)
		teg_model_update();
	if (cfg_sa_diag_dis && state_sa_diag < 5 && !opst_stop && !opst_start)
		sa_diag_flow_fsm();
}

/* sched_task_cyl_diag (037 f37_2FF32): task. Runs the per-cylinder steps fmon_misfire_cyl_diag / fmon_misfire_cyl_check, knk_diag_window_update, eng_rough_run_segment_calc when opst_idle,
   anti_jerk_ignition_step and iga_corr_curve_update (430037: counts cycnr_dly_er down to 0 after fmon_misfire_cyl_check).  430069 only: while lv_supp_st_act (set by
   km_ctr_supp_check) counts cycnr_supp_st up (sticking at 0xFF); up to c_cycnr_supp_st it sets b_FD50_12, past it it ends the
   suppression: clears lv_supp_st_act, fcut_req_mon_l2_a and fcut_all_req_km, rebuilds cyl_fuel_cut_mask and the six fcut_cyl1_active..fcut_cyl6_active bits. */
#if SW_GEN >= 430055
extern const uint8 c_cycnr_supp_st; /* 430069: 0x70B45 */
extern uint8 cycnr_supp_st; /* 430069: 0x4047E */
#endif
extern void fmon_misfire_cyl_diag(void), fmon_misfire_cyl_check(void), knk_diag_window_update(void), eng_rough_run_segment_calc(void), anti_jerk_ignition_step(void), iga_corr_curve_update(void);
void sched_task_cyl_diag(void) /* 430069: 0x3F43E; name inferred */
{
	fmon_misfire_cyl_diag();
	fmon_misfire_cyl_check();
#if SW_GEN < 430055
	if (cycnr_dly_er > 0)
		cycnr_dly_er = cycnr_dly_er - 1;
#endif
	knk_diag_window_update();
	if (opst_idle)
		eng_rough_run_segment_calc();
	anti_jerk_ignition_step();
	iga_corr_curve_update();
#if SW_GEN >= 430055
	if (lv_supp_st_act) {
		cycnr_supp_st++;
		if (cycnr_supp_st < 1)
			cycnr_supp_st = 0xFF;
		if (cycnr_supp_st <= c_cycnr_supp_st) {
			b_FD50_12 = 1;
			return;
		}
		lv_supp_st_act = 0;
		fcut_req_mon_l2_a = 0;
		cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
		fcut_all_req_km = 0;
		fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
	}
#endif
}

void task_queue_push_can_evt(void) /* 430069: 0x46BEC; name inferred */
{
	if (b_FD6E_8) {
		b_FD6E_8 = 0;
		task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_38;
		task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
		if (task_q_lo_wr == task_q_lo_rd) {
			flag_task_q_lo_ovf = 1;
			task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
		}
	}
	if (b_FD6E_9) {
		b_FD6E_9 = 0;
		task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_3D;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	}
}


/* sched_init_step_gate - run two fixed init steps, then a third only when its status bit
 * is set. Both programs build from this file. */
void sched_init_step_gate(void) /* 430069: 0x580AC; name inferred */
{
    engine_speed_calc();
    eng_load_calc();
    if (cfg_sa_diag_dis) crlc_saf_calc();
}

void sched_set_relay_hold_bit(void) /* 430069: 0x580BE; name inferred */
{
	v_401AF |= 1;
	if (v_401AF == 0) {
		flag_afterrun_req = 1;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 1;
	} else {
		flag_afterrun_req = 0;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 0;
	}
}

extern bit b_FD6C_11, b_FD6C_12, b_FDCE_10, b_FDCE_14, b_FDCC_10, b_FDCC_14;
extern void sched_task_supply_mon(void), fmon_ee_fault_debounce(void);

void sched_o2_heater_pwm_task(void) /* 430069: 0x580DE; name inferred */
{
	if (b_FD40_15) {
		if (v_403FE == 0) {
			if (!b_FDD0_0) {
				if (v_40F96 != 0) {
					b_FDD0_0 = 1;
					if (!b_FD6C_13)
						b_FDD2_0 = 0;
				} else {
					b_FDD0_0 = 0;
					if (!b_FD6C_13)
						b_FDD2_0 = 1;
				}
				v_40F98 = 100 - v_40F96;
				v_403FE = (uint8)v_40F96;
				v_403FE--;
			} else {
				b_FDD0_0 = 0;
				if (!b_FD6C_13)
					b_FDD2_0 = 1;
				v_403FE = (uint8)v_40F98;
				v_403FE--;
			}
		} else {
			v_403FE--;
		}
	}
	if (b_FD42_1) {
		if (v_40400 == 0) {
			if (!b_FDD0_2) {
				if (v_40F9E != 0) {
					b_FDD0_2 = 1;
					if (!b_FD6C_15)
						b_FDD2_2 = 0;
				} else {
					b_FDD0_2 = 0;
					if (!b_FD6C_15)
						b_FDD2_2 = 1;
				}
				v_40FA0 = 100 - v_40F9E;
				v_40400 = (uint8)v_40F9E;
				v_40400--;
			} else {
				b_FDD0_2 = 0;
				if (!b_FD6C_15)
					b_FDD2_2 = 1;
				v_40400 = (uint8)v_40FA0;
				v_40400--;
			}
		} else {
			v_40400--;
		}
	}
	if (b_FD42_0) {
		if (v_403FF == 0) {
			if (!b_FDD0_1) {
				if (v_40F9A != 0) {
					b_FDD0_1 = 1;
					if (!b_FD6C_14)
						b_FDD2_1 = 0;
				} else {
					b_FDD0_1 = 0;
					if (!b_FD6C_14)
						b_FDD2_1 = 1;
				}
				v_40F9C = 100 - v_40F9A;
				v_403FF = (uint8)v_40F9A;
				v_403FF--;
			} else {
				b_FDD0_1 = 0;
				if (!b_FD6C_14)
					b_FDD2_1 = 1;
				v_403FF = (uint8)v_40F9C;
				v_403FF--;
			}
		} else {
			v_403FF--;
		}
	}
	if (b_FD42_2) {
		if (v_40401 == 0) {
			if (!b_FDD0_3) {
				if (v_40FA2 != 0) {
					b_FDD0_3 = 1;
					if (!b_FD6E_0)
						b_FDD2_3 = 0;
				} else {
					b_FDD0_3 = 0;
					if (!b_FD6E_0)
						b_FDD2_3 = 1;
				}
				v_40FA4 = 100 - v_40FA2;
				v_40401 = (uint8)v_40FA2;
				v_40401--;
			} else {
				b_FDD0_3 = 0;
				if (!b_FD6E_0)
					b_FDD2_3 = 1;
				v_40401 = (uint8)v_40FA4;
				v_40401--;
			}
		} else {
			v_40401--;
		}
	}
	if (b_FD28_13) {
		if (v_40180 == 0) {
			if (!b_FDCE_10) {
				if (v_407E8 != 0) {
					b_FDCE_10 = 1;
					if (!b_FD6C_11)
						b_FDCC_10 = 1;
					b_FDCE_14 = 1;
					if (!b_FD6C_12)
						b_FDCC_14 = 1;
				} else {
					b_FDCE_10 = 0;
					if (!b_FD6C_11)
						b_FDCC_10 = 0;
					b_FDCE_14 = 0;
					if (!b_FD6C_12)
						b_FDCC_14 = 0;
				}
				v_407EA = 100 - v_407E8;
				v_40180 = (uint8)v_407E8;
				v_40180--;
			} else {
				b_FDCE_10 = 0;
				if (!b_FD6C_11)
					b_FDCC_10 = 0;
				b_FDCE_14 = 0;
				if (!b_FD6C_12)
					b_FDCC_14 = 0;
				v_40180 = (uint8)v_407EA;
				v_40180--;
			}
		} else {
			v_40180--;
		}
	}
	hw_digital_inputs_debounce();
	sched_task_supply_mon();
	xp0_frame_checksum_step();
	fmon_ee_fault_debounce();
}

void sched_task_watchdog_tick(void) /* 430069: 0x584D8; name inferred */
{
	eng_run_time_ee++;
	if (!lv_t_rel_can_rec) {
		b_FD54_11 = 1;
	} else if (v_406F6 == v_406F8) {
		b_FD54_11 = 1;
	} else {
		v_406F8 = v_406F6;
	}
	x_E410 = 0x168;
}

void sched_task_o2_heater_env(void) /* 430069: 0x58A56; name inferred */
{
	eng_thermal_rpm_limit();
	if (flag_eol_mode_active) {
		lam_b0_adapt_sum_update();
		lsh_heater_bank_fsm();
		lsh_heater_fault_reset();
		sens_o2_heater_diag();
		t_sum_rst_fsd_1 = ((uint16 *)&x_E42E)[0];
		t_sum_rst_fsd_2 = ((uint16 *)&x_E42E)[1];
	} else if (cfg_cat_obd_en) {
		lsh_heater_bank_fsm();
	}
	isa_vb_filter_step();
	if (!opst_stop && !opst_start)
		lam_bank_d25_bit4_check();
	isa_load_slew_update();
	sched_knk_axis_idx_update();
	vs_max_toil_limit();
	if (vs_filt_u16 >= vs_toil_lim_u16) {
		if (v_400BC < c_t_dly_vs_sp_cru_max)
			v_400BC++;
	} else {
		v_400BC = 0;
	}
	if (opst_idle) {
		if (idle_duration_ticks < 0xFF)
			idle_duration_ticks++;
	} else {
		idle_duration_ticks = 0;
	}
	if (c_conf_cha_cdn_bat == 3 || (c_conf_cha_cdn_bat == 2 && cfg_trans_auto) ||
	    (c_conf_cha_cdn_bat == 1 && !cfg_trans_auto))
		battery_charge_idle_lift_update();
}

void sched_knk_axis_idx_update(void) /* 430069: 0x58BBE; name inferred */
{
	if (cfg_trans_auto) {
		tab_axis_x_u8_idx(ldpm_n_32_8, c_n_min_knk_ad_at);
		knk_ad_min_rpm_idx_at = i_FB6B;
		return;
	}
	knk_ad_min_rpm_idx_at = 0;
}


/* sched_task_supply_mon (037 f37_56BEE): task table slot 13 (fp_6E3BE / fp_6DEFE, after the cp_ctrl_main_step twins).  Supply levels
   vb_adc_raw / igk_adc_raw (x_E572, x_E570 / 4) against c_vb_min_jump, c_vb_min_obd1, c_vb_min_obd2 (fixed 0x0E / 9 with bit 0 of ecu_diag_mode_flags)
   give flag_vb_low_supply/8/9; b_FD78_14 forces them off.  flag_igk_on follows with the enter/leave hooks ecf_afterrun / pedal_etc_predrive_diag.
   Then the six-state machine ecu_sys_state (case order as the stock table at 0x6E4F2: 5 first); a state that fails goes
   to 5 through the two traps 0x68 / 0x69.  The 430037 twin differs only in bit addresses. */
extern uint16 x_E572, x_E570, x_E64C;
extern void ecf_afterrun(void), diag_timers_floor_if_ok(void), cb_i_fbd5_thresh_check_b(void), sys_state_crank_entry(void), sched_disable_cc5_cc7_both(void), hw_ign_dwell_schedule(void), hw_t3_timer_init(void), adc_pec7_scan_init(void), sys_state_vb_gate_check(void), sched_disable_cc5_cc7_and_clear_relay(void), sys_state_afterrun_seed(void), sys_state_main_relay_on(void), sys_state_crank_warmup(void), cb_i_fbd5_thresh_check_full(void), sys_state_run_step(void), sys_state_hw_reinit(void), sys_state_crank_reinit(void), sys_state_start_defaults(void), sys_state_afterrun_clear(void), sys_state_afterrun_enter(void), cb_i_fbd5_thresh_check_a(void), sys_state_afterrun_exit(void), hw_shutdown_outputs_seq(void);
void sched_task_supply_mon(void) /* 430069: 0x6184E; name inferred */
{
	vb_adc_raw = x_E572 >> 2;
	igk_adc_raw = x_E570 >> 2;
	if (!(uint8)(ecu_diag_mode_flags & 1)) {
		if (vb_adc_raw > c_vb_min_jump || igk_adc_raw > c_vb_min_jump)
			flag_vb_low_supply = 1;
		else
			flag_vb_low_supply = 0;
	} else {
		if (vb_adc_raw > 0x0E || igk_adc_raw > 0x0E)
			flag_vb_low_supply = 1;
		else
			flag_vb_low_supply = 0;
	}
	if (b_FD78_14) {
		b_FD78_8 = 0;
		b_FD78_9 = 0;
		if (flag_igk_on) {
			flag_igk_on = 0;
			ecf_afterrun();
		}
		diag_timers_floor_if_ok();
	} else {
		if (!(uint8)(ecu_diag_mode_flags & 1)) {
			if (vb_adc_raw < c_vb_min_obd1 || igk_adc_raw < c_vb_min_obd1)
				b_FD78_8 = 0;
			else
				b_FD78_8 = 1;
			if (vb_adc_raw < c_vb_min_obd2 || igk_adc_raw < c_vb_min_obd2)
				b_FD78_9 = 0;
			else
				b_FD78_9 = 1;
		} else {
			if (vb_adc_raw < 9 || igk_adc_raw < 9) {
				b_FD78_8 = 0;
				b_FD78_9 = 0;
			} else {
				b_FD78_8 = 1;
				b_FD78_9 = 1;
			}
		}
		if (!flag_igk_on) {
			flag_igk_on = 1;
			pedal_etc_predrive_diag();
		}
		rom_ident_fail_flag_get();
	}
	switch (ecu_sys_state) {
	case 5:
		cb_i_fbd5_thresh_check_b();
		if (!flag_igk_on) {
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_crank_entry();
			ecu_sys_state = 4;
		} else if (!ecu_diag_mode_flags) {
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sched_disable_cc5_cc7_both();
			hw_ign_dwell_schedule();
			hw_t3_timer_init();
			adc_pec7_scan_init();
			ecu_sys_state = 0;
		}
		break;
	case 0:
		sys_state_vb_gate_check();
		if (!flag_igk_on) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_crank_entry();
			ecu_sys_state = 4;
		} else if (ecu_diag_mode_flags) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sched_disable_cc5_cc7_and_clear_relay();
			_trap(0x68);
			_trap(0x69);
			ecu_sys_state = 5;
		} else if (b_FD7A_2) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_afterrun_seed();
			hw_ign_dwell_schedule();
			hw_t3_timer_init();
			adc_pec7_scan_init();
		} else if (lv_run_eng) {
			sys_state_main_relay_on();
			if (lv_syn_eng) {
				sys_state_crank_warmup();
				ecu_sys_state = 2;
			} else
				ecu_sys_state = 1;
		}
		break;
	case 1:
		cb_i_fbd5_thresh_check_full();
		if (!flag_igk_on) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_run_step();
			ecu_sys_state = 4;
		} else if (ecu_diag_mode_flags) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_hw_reinit();
			_trap(0x68);
			_trap(0x69);
			ecu_sys_state = 5;
		} else if (b_FD7A_2) {
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_hw_reinit();
			hw_ign_dwell_schedule();
			hw_t3_timer_init();
			adc_pec7_scan_init();
			ecu_sys_state = 0;
		} else if (lv_syn_eng) {
			sys_state_crank_warmup();
			ecu_sys_state = 2;
		}
		break;
	case 2:
		if (ecu_diag_mode_flags) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_crank_reinit();
			_trap(0x68);
			_trap(0x69);
			ecu_sys_state = 5;
		} else if (!flag_igk_on) {
			sys_state_start_defaults();
			x_E64C = 0xFFFF;
			ecu_sys_state = 3;
		} else if (b_FD7A_2) {
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_crank_reinit();
			hw_ign_dwell_schedule();
			hw_t3_timer_init();
			adc_pec7_scan_init();
			ecu_sys_state = 0;
		}
		break;
	case 3:
		if (flag_igk_on) {
			sys_state_afterrun_clear();
			ecu_sys_state = 2;
		} else if (b_FD7A_2 || x_E64C-- == 0) {
			timer_irq_init();
			hw_ign_capcom_all_off();
			hw_capcom_pwm_init();
			sys_state_afterrun_enter();
			ecu_sys_state = 4;
		}
		break;
	case 4:
		cb_i_fbd5_thresh_check_a();
		if (flag_igk_on && !b_FD84_5) {
			sys_state_afterrun_exit();
			if (ecu_diag_mode_flags) {
				_trap(0x68);
				_trap(0x69);
				ecu_sys_state = 5;
			} else {
				hw_ign_dwell_schedule();
				hw_t3_timer_init();
				adc_pec7_scan_init();
				ecu_sys_state = 0;
			}
		}
		break;
	default:
		timer_irq_init();
		hw_ign_capcom_all_off();
		hw_capcom_pwm_init();
		hw_shutdown_outputs_seq();
		_trap(0x68);
		_trap(0x69);
		ecu_sys_state = 5;
		break;
	}
	b_FD84_4 = 0;
}


/* sched_task_air_load (037 f37_2DCB6, same task-table slot): runs opstate_amb_press_corr .. ee_load_tco_term_calc (fmon_load_cond_fsm_diag only while cfg_trans_auto is clear);
   430069 then copies i_F638 / i_F63C into v_405A4 / v_405A6 when b_FD26_4 / b_FD26_3 are set */
extern void opstate_amb_press_corr(void), fmon_maf_corr_plaus_diag(void), vlim_wheel_speed_calc(void), fmon_load_cond_fsm_diag(void), fuel_cat_heat_enrich_step(void), fmem_readiness_snapshot_update(void), ee_load_tco_term_calc(void);
void sched_task_air_load(void) /* 430069: 0x58A18; name inferred */
{
    opstate_amb_press_corr();
    fmon_maf_corr_plaus_diag();
    vlim_wheel_speed_calc();
    if (!cfg_trans_auto)
        fmon_load_cond_fsm_diag();
    fuel_cat_heat_enrich_step();
    fmem_readiness_snapshot_update();
    vanos_ti_as_timer_init();
    ee_load_tco_term_calc();
#if SW_GEN >= 430055
    if (b_FD26_4)
        v_405A4 = i_F638;
    if (b_FD26_3)
        v_405A6 = i_F63C;
#endif
}
