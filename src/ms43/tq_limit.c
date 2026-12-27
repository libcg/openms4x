/* tq_limit_init_step (037 f37_10210): torque / load intervention limits and factors (inferred from its data flow). */
#include "ms43.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
extern bit b_FD08_12, b_FD08_13, b_FD20_10, b_FD20_9;

extern uint8 iga_asr; /* 430069: 0x40020 */
extern uint8 iga_optm; /* 430069: 0x40025 */
extern uint8 v_40021;
extern uint8 iga_optm_tco_2; /* 430069: 0x40022 */
extern uint8 v_4042E;
extern uint8 vb_404E0, vb_404E2, vb_404E4;
extern uint16 v_404DC, v_404DE, v_404E2, v_404E4;
extern uint16 tqi_asr_ramp_accum; /* 430069: 0x404D6 */
extern uint16 tqi_msr_ramp_accum; /* 430069: 0x404D8 */
extern uint16 tqi_etcu_ramp_accum; /* 430069: 0x404DA */
extern uint16 tqi_amt_slewed; /* 430069: 0x404E0 */
extern uint8 v_404E3, v_404E5;
extern uint8 tqi_asr_ramp_step; /* 430069: 0x404D7 */
extern uint8 tqi_msr_ramp_step; /* 430069: 0x404D9 */
extern uint8 tqi_etcu_ramp_step; /* 430069: 0x404DB */
extern uint8 tqi_amt_slewed_hi; /* 430069: 0x404E1 */
extern uint8 v_40FF1;
extern uint16 tqi_cor_asr; /* 430069: 0xE034 */
extern uint16 x_E02C;
extern uint16 tqi_gear; /* 430069: 0xE048 */
extern uint16 tqi_cor_gear; /* 430069: 0xE04A */
extern uint16 fac_iga_tqr_post; /* 430069: 0xE04E */
extern uint16 fac_tqd_tps; /* 430069: 0xE050 */
extern uint16 fac_tqd_tps_cor; /* 430069: 0xE052 */
extern uint16 fac_tqd_tps_maf; /* 430069: 0xE054 */
extern uint16 fac_tqd_tps_min; /* 430069: 0xE056 */
extern uint16 fac_tqd_tps_tot; /* 430069: 0xE058 */
extern uint16 tqi_maf_asr_limited; /* 430069: 0xE04C */
extern uint16 tqi_asr; /* 430069: 0xE05E */
extern uint16 tqi_etcu; /* 430069: 0xE060 */
extern uint16 tqi_cor_msr; /* 430069: 0xE064 */
extern uint16 tqi_pvs_cor; /* 430069: 0xE068 */
extern uint16 tqi_tps_av; /* 430069: 0xE06C */
extern uint16 tqi_tps_maf_cor; /* 430069: 0xE076 */
extern uint16 tqd_fac; /* 430069: 0xE07A */
extern uint16 x_E07C;
extern uint16 tqi_cor_amt; /* 430069: 0xE0BE */
extern uint16 tqi_maf_cor_amt; /* 430069: 0xE0C0 */
extern uint8 x_E33B;
extern const uint16 c_tqi_amt_can_lgrd_neg_diag; /* 430069: 0x709B4 */
extern const uint16 c_tqi_amt_can_lgrd_pos_diag; /* 430069: 0x709B6 */
extern const uint16 c_tqi_can_lgrd_diag; /* 430069: 0x709BC */
extern const uint16 c_tq_max_gear; /* 430069: 0x709AC */
extern const uint16 c_tq_max_msr; /* 430069: 0x709AE */
extern const uint16 c_lgrd_tqd_mtc_cat; /* 430069: 0x70726 */
extern const uint16 c_hys_fac_scc; /* 430069: 0x706A4 */
extern const uint8 c_conf_tq_lim_gear; /* 430069: 0x70B2A */
extern const uint8 c_t_scc_asr; /* 430069: 0x70CBF */
extern const uint8 lc_scc_asr; /* 430069: 0x70E06 */
extern const uint8 c_tco_min_ti_amt; /* 430069: 0x70D0A */
extern const uint8 c_tco_min_ti_asr; /* 430069: 0x70D0B */
extern const uint16 c_crlc_scc_asr; /* 430069: 0x700FE */

extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern uint16 tab_dmap_bw_u16(uint16 t, uint8 x, uint16 y);
extern uint8 tab_dmap_bw_u8(uint16 t, uint8 x, uint16 y);
extern uint16 tab_curve_near_u16(uint16 t, uint8 x);
extern uint8 tab_dcurve_b_u8(uint16 t, uint8 x);
extern uint8 tab_dcurve_w_u8_idx(uint16 t, uint16 x);
extern uint16 mul_u16_shr10_sat(uint16 a, uint16 b);


/* 430037 counterparts whose 069 names map elsewhere in link/v37-addrs.json (c_tq_stnd -> 708E9) */
#if SW_GEN < 430055
#define c_tq_stnd c37_708F0
#endif

/* Torque-limit startup/main calculation entry point (0x10000). */
void tq_limit_init_step(void) /* 430069: 0x10000 */
{
    uint16 w9, w8;
    uint8 hi;

    if (b_FD1E_14 || flt_can_rx_slot3 || flt_tps_plaus) b_FD0A_0 = 1; else b_FD0A_0 = 0;
#if SW_GEN >= 430055
    if (b_FDC4_14 || b_FDBC_1 || flt_tps_plaus) b_FD0A_4 = 1; else b_FD0A_4 = 0;
#endif

    if (!cfg_can_asc_present || b_FD0A_0) {
        tqi_asr_ramp_accum = add_u16_sat(tqi_asr_ramp_accum, c_tqi_can_lgrd_diag);
        tqi_asr_can = add_u8_sat(tqi_asr_can, tqi_asr_ramp_step);
        tqi_maf_asr_can = add_u8_sat(tqi_maf_asr_can, tqi_asr_ramp_step);
        tqi_asr_ramp_step = 0;
        if (tqi_asr_can >= 0xFF && tqi_maf_asr_can >= 0xFF) lv_asr_act = 0;
    }
    if (!cfg_can_asc_present || b_FD0A_0 || lv_msr_inh_mon) {
        tqi_msr_ramp_accum = add_u16_sat(tqi_msr_ramp_accum, c_tqi_can_lgrd_diag);
        tqi_msr_can = sub_u8_sat(tqi_msr_can, tqi_msr_ramp_step);
        tqi_msr_ramp_step = 0;
        if (!(tqi_msr_can > 0)) lv_msr_act = 0;
    }
    if (!lv_asr_act && !lv_msr_act) b_FD1E_13 = 1;
    if (b_FDBA_12 || !cfg_trans_auto || b_FD1E_1) {
        tqi_etcu_ramp_accum = add_u16_sat(tqi_etcu_ramp_accum, c_tqi_can_lgrd_diag);
        tqi_etcu_can = add_u8_sat(tqi_etcu_can, tqi_etcu_ramp_step);
        tqi_etcu_ramp_step = 0;
    }

#if SW_GEN >= 430055
    if (!cfg_trans_smg || b_FD0A_4 || lv_amt_inh_mon) {
        hi = (uint8)((w9 = div_frac_u16_sat(tqi, c_tq_stnd)) >> 8);
        if (w9 > tqi_amt_slewed) w8 = c_tqi_amt_can_lgrd_pos_diag; else w8 = c_tqi_amt_can_lgrd_neg_diag;
        tqi_amt_slewed = slew_u16(w9, tqi_amt_slewed, w8);
        if (b_FD20_9) {
            if (hi == tqi_amt_slewed_hi) {
                b_FD20_9 = 0;
                tqi_amt_can = hi;
            } else {
                tqi_amt_can = tqi_amt_slewed_hi;
            }
        } else {
            tqi_amt_can = hi;
        }
        if (w9 > v_404E2) w8 = c_tqi_amt_can_lgrd_pos_diag; else w8 = c_tqi_amt_can_lgrd_neg_diag;
        v_404E2 = slew_u16(w9, v_404E2, w8);
        if (b_FD20_10) {
            if (hi == v_404E3) {
                b_FD20_10 = 0;
                tqi_maf_amt_can = hi;
            } else {
                tqi_maf_amt_can = v_404E3;
            }
        } else {
            tqi_maf_amt_can = hi;
        }
        if (!b_FD20_10 && !b_FD20_9) lv_amt_act = 0;
    } else {
        if (x_E1BA == 0) {
            if (tqi_amt_can > v_404E3) w8 = c_tqi_amt_can_lgrd_pos_diag; else w8 = c_tqi_amt_can_lgrd_neg_diag;
            v_404E4 = slew_u16((uint16)tqi_amt_can << 8, v_404E4, w8);
            if (b_FD20_11) {
                if (v_404E5 == tqi_amt_can) {
                    b_FD20_11 = 0;
                    tqi_maf_amt_can = tqi_amt_can;
                } else {
                    tqi_maf_amt_can = v_404E5;
                }
            } else {
                tqi_maf_amt_can = tqi_amt_can;
            }
        } else {
            b_FD20_11 = 1;
            v_404E5 = tqi_maf_amt_can;
            vb_404E4 = 0;
        }
        b_FD20_9 = 1;
        b_FD20_10 = 1;
        tqi_amt_slewed_hi = tqi_amt_can;
        vb_404E0 = 0;
        v_404E3 = tqi_maf_amt_can;
        vb_404E2 = 0;
    }

#endif

    tqi_pvs_ref = tab_dmap_bb_u16(T_4122, n_32, v_40FF1);
    if (tqi_pvs_ref > c_tq_stnd) tqi_pvs_ref = c_tq_stnd;
    tqi_pvs_cor = mul_u16_shr13_sat(tqi_pvs_ref, fac_tqi_cor);
    if (tqi_pvs_cor > c_tq_stnd) tqi_pvs_cor = c_tq_stnd;
    tab_axis_x_u16(ldpm_n_4, n_engine);
    tab_axis_y_u16(ldpm_maf_iga_1, ram_maf_iga);
    iga_optm_tco_2 = tab_map_u8(ip_iga_optm_tco_2__n__maf);
    if (lv_ivvt_act) {
        iga_optm = lerp_u8_q5(tab_map_u8(ip_iga_optm_tco_1__n__maf), iga_optm_tco_2, v_s8_4020B);
    } else {
        iga_optm = tab_map_u8(ip_iga_optm_tco_1__n__maf);
    }
    fac_iga_tqr = tab_curve_near_u16(T_402A, sub_u8_sat(iga_optm, iga_end_mw_knk));

    for (w9 = 0, w8 = 0; w9 < 6; w9++) {
        if ((cyl_fuel_cut_mask & (1u << w9) & 0x3F) != 0) w8++;
    }
    v_404DC = 0xFFFF - div_frac_u16_sat(w8, 6);
    v_404DE = 0xFFFF - div_frac_u16_sat(v_4046A, 13);

    if (!opst_puc) {
        tqi = mul_u16_shr13_sat(tqi_pvs_ref, fac_tqi_cor_iga);
        if (tqi > c_tq_stnd) tqi = c_tq_stnd;
    } else {
        tqi = 0;
    }
    tqi_etcu = mulfrac_u16(c_tq_stnd, (uint16)tqi_etcu_can << 8);
    fac_tqd_etcu = div_frac_u16_sat(tqi_etcu, tqi_pvs_cor);
    w9 = mulfrac_u16(c_tq_stnd, (uint16)tqi_asr_can << 8);
    if (w9 > tqi) tqi_asr = tqi; else tqi_asr = w9;
    w9 = div_u32_u16_sat((uint32)w9 << 13, fac_tqi_cor_iga);
    if (w9 > tqi_pvs_ref) tqi_cor_asr = tqi_pvs_ref; else tqi_cor_asr = w9;
    tqi_maf_asr_limited = mulfrac_u16(c_tq_stnd, (uint16)tqi_maf_asr_can << 8);
    if (tqi < tqi_maf_asr_limited) tqi_maf_asr_limited = tqi;
    if (tqi_maf_asr_limited < tqi_asr) tqi_maf_asr_limited = tqi_asr;
    if (b_FD1E_13 || !cfg_can_asc_present) {
        tqi_maf_cor_asr = c_tq_stnd;
    } else {
        tqi_maf_cor_asr = div_u32_u16_sat((uint32)tqi_maf_asr_limited << 13, fac_tqi_cor_iga);
        if (tqi_maf_cor_asr > c_tq_stnd) tqi_maf_cor_asr = c_tq_stnd;
    }
    if (lv_msr_act && !flt_can_rx_slot3) {
        tqi_asr = tqi;
        tqi_maf_cor_asr = c_tq_stnd;
    }
    if (tq_limit_mode == 1) {
        fac_tqd_iga_asr = div_frac_u16_sat(tqi_asr, tqi_maf_asr_limited);
#if SW_GEN >= 430055
    } else if (tq_limit_mode == 5) {
        fac_tqd_iga_asr = div_frac_u16_sat(tqi_amt, tqi_maf_amt);
#endif
    } else {
        fac_tqd_iga_asr = 0xFFFF;
    }
    tqi_msr = mulfrac_u16(c_tq_stnd, (uint16)tqi_msr_can << 8);
    if ((uint16)(c_tq_max_msr + x_E040) < tqi_msr) tqi_msr = c_tq_max_msr + x_E040;
    tqi_cor_msr = div_u32_u16_sat((uint32)tqi_msr << 13, fac_tqi_cor_iga);
    if (tqi_cor_msr > c_tq_stnd) tqi_cor_msr = c_tq_stnd;
#if SW_GEN >= 430055
    tqi_amt = mulfrac_u16(c_tq_stnd, (uint16)tqi_amt_can << 8);
    tqi_maf_amt = mulfrac_u16(c_tq_stnd, (uint16)tqi_maf_amt_can << 8) > tqi_amt ? mulfrac_u16(c_tq_stnd, (uint16)tqi_maf_amt_can << 8) : tqi_amt;
    tqi_cor_amt = div_u32_u16_sat((uint32)tqi_amt << 13, fac_tqi_cor_iga) < c_tq_stnd ? div_u32_u16_sat((uint32)tqi_amt << 13, fac_tqi_cor_iga) : c_tq_stnd;
    tqi_maf_cor_amt = div_u32_u16_sat((uint32)tqi_maf_amt << 13, fac_tqi_cor_iga) < c_tq_stnd ? div_u32_u16_sat((uint32)tqi_maf_amt << 13, fac_tqi_cor_iga) : c_tq_stnd;

#endif

    if (c_conf_tq_lim_gear != 0 && !cfg_trans_auto) {
        tqi_gear = c_tq_max_gear + x_E040;
        if (tqi_gear > 0x03FF) tqi_gear = 0x03FF;
        tqi_cor_gear = div_u32_u16_sat((uint32)tqi_gear << 13, fac_tqi_cor_iga);
        if (tqi_cor_gear > 0x03FF) tqi_cor_gear = 0x03FF;
    } else {
        tqi_gear = 0;
        tqi_cor_gear = 0;
    }

    hi = tq_limit_mode;
    w9 = w8 = tqi_pvs_ref;
    tq_limit_mode = 0;
    if (lv_asr_act && opst_part_load && w8 > tqi_cor_asr) {
        w9 = tqi_maf_cor_asr;
        w8 = tqi_cor_asr;
        tq_limit_mode = 1;
    }
    if (c_conf_tq_lim_gear != 0 && !cfg_trans_auto && gear == 1 && w8 > tqi_cor_gear) {
        w9 = w8 = tqi_cor_gear;
        tq_limit_mode = 4;
    }
    if (lv_msr_act && w8 < tqi_cor_msr) {
        w9 = w8 = tqi_cor_msr;
        tq_limit_mode = 2;
    }
    if (flag_igk_on && !opst_stop && !opst_start && !b_FD16_4 && lv_tqi_lim && (w8 >= tqi_lim || (opst_puc && tq_limit_mode == 0))) {
#if SW_GEN >= 430055
        w9 = w8 = tqi_lim;
#else
        w9 = tqi_lim;
#endif
        tq_limit_mode = 3;
        lv_tqi_lim_act = 1;
    } else {
        lv_tqi_lim_act = 0;
    }
#if SW_GEN >= 430055
    if (lv_amt_act && !lv_eng_stop && state_amt != 0) {
        if (state_amt == 2 || tq_limit_mode == 0 ||
            (((tq_limit_mode == 1 || tq_limit_mode == 4 || tq_limit_mode == 3) && w8 > tqi_cor_amt) ||
             (tq_limit_mode == 2 && w8 < tqi_cor_amt))) {
            w9 = tqi_maf_cor_amt;
            tq_limit_mode = 5;
        }
    }
#endif

    pvs_tqi = tab_dmap_bw_u16(T_401E, n_32, w9);
    if (tq_limit_mode == 0) {
        if (hi == 1) b_FD0A_3 = 1;
    } else {
        b_FD0A_3 = 0;
    }

    w8 = muldiv_u16_sat(v_406AA, tab_curve_near_u16(T_403E, div_frac_u8_sat(sub_u16_sat((uint16)tab_dmap_bw_u8(T_4032, n_32, tps_sum_av) + fac_pq_isa, 0x0100), fac_pq_isa)), n_engine);
    if (!flt_tps_ch1_latch || !flt_tps_ch2_latch) {
        tab_axis_x_u8(ldpm_n_32_6, n_32);
        tab_axis_y_u16(ldp_tps_av__maf_1_diag, tps_av_prj);
        w9 = tab_map_u16(ip_maf_1_diag__n__tps_av);
    } else {
        w9 = (uint16)tab_dcurve_b_u8(T_4052, n_32) << 8;
        tab_axis_x_u8(ldpm_n_32_6, n_32);
    }
    if (!flag_igk_on || opst_stop || opst_start) {
        maf_sub_diag_ref = 0;
    } else {
        maf_sub_diag_ref = add_u16_sat(w9, w8);
    }
    tab_axis_y_u8(ldp_maf__tqi_maf, (mul_u16_shr13_sat(maf_sub_diag_ref, fac_tqi_cor) >> 8));
    tqi_tps_av = tab_map_u16(ip_tqi_maf__n__maf);

    if (lv_tps_close_dir) {
        if (tq_limit_mode == 3) w9 = tab_dcurve_w_u8(T_4066, tps_av_prj);
#if SW_GEN >= 430055
        else if (tq_limit_mode == 5) w9 = tab_dcurve_w_u8(T_4136, tps_av_prj);
#endif
        else w9 = tab_dcurve_w_u8(T_4076, tps_av_prj);
        x_E07C = lerp_u16(x_E07C, tqi_tps_av << 6, w9 << 8);
    } else {
        if (tq_limit_mode == 3) w9 = tab_dcurve_w_u8(T_406E, tps_av_prj);
#if SW_GEN >= 430055
        else if (tq_limit_mode == 5) w9 = tab_dcurve_w_u8(T_413E, tps_av_prj);
#endif
        else w9 = tab_dcurve_w_u8(T_407E, tps_av_prj);
        x_E07C = lerp_u16(x_E07C, tqi_tps_av << 6, w9 << 8);
    }
    tqi_tps_av_mmv = x_E07C >> 6;

    w8 = muldiv_u16_sat(v_406AA, tab_curve_near_u16(T_403E, div_frac_u8_sat(sub_u16_sat((uint16)tab_dmap_bw_u8(T_4032, n_32, tps_sum_sp) + fac_pq_isa, 0x0100), fac_pq_isa)), n_engine);
    if (!flt_tps_ch1_latch || !flt_tps_ch2_latch) {
        tab_axis_x_u8(ldpm_n_32_6, n_32);
        tab_axis_y_u16(ldp_tps_av__maf_1_diag, tps_sp_pvs);
        w9 = tab_map_u16(ip_maf_1_diag__n__tps_av);
    } else {
        w9 = (uint16)tab_dcurve_b_u8(T_4052, n_32) << 8;
        tab_axis_x_u8(ldpm_n_32_6, n_32);
    }
    tab_axis_y_u8(ldp_maf__tqi_maf, (mul_u16_shr13_sat(add_u16_sat(w9, w8), fac_tqi_cor) >> 8));
    tqi_tps_sp = tab_map_u16(ip_tqi_maf__n__maf);
    tab_axis_y_u8(ldp_maf__tqi_maf, maf_high_byte);
    tqi_tps_maf = tab_map_u16(ip_tqi_maf__n__maf);
    tqi_tps_maf_cor = div_u32_u16_sat((uint32)tqi_tps_maf << 6, mulfrac_u16(amb_press_norm, v_4042E));

    fac_tqd_tps = div_frac_u16_sat(tqi_tps_sp, tqi_tps_av_mmv << 6);
    if (fac_tqd_tps > 0x03FF && (tq_limit_mode == 1 || tq_limit_mode == 4 || tq_limit_mode == 3)) fac_tqd_tps = 0x03FF;
    else if (fac_tqd_tps > 0xFFC0) fac_tqd_tps = 0xFFC0;
    fac_tqd_tps_maf = div_frac_u16_sat(tqi_tps_sp, tqi_tps_maf_cor << 6);
    if (fac_tqd_tps_maf > 0xFFC0) fac_tqd_tps_maf = 0xFFC0;

    if (flt_tps_plaus) {
        if (fac_tqd_tps < fac_tqd_tps_maf) fac_tqd_tps_min = fac_tqd_tps; else fac_tqd_tps_min = fac_tqd_tps_maf;
        w9 = tab_curve_near_u16(T_4086, pvs_av_hi);
        if (b_FD08_12) {
            x_E02C = w9;
        } else {
            x_E02C = sub_u16_sat(x_E02C, c_lgrd_tqd_mtc_cat);
            if (w9 > x_E02C) {
                x_E02C = w9;
                b_FD08_12 = 1;
            }
        }
        fac_tqd_tps_cor = 0x03FF - mulfrac_u16(sub_u16_sat(0x03FF, fac_tqd_tps_min), x_E02C);
    } else {
        fac_tqd_tps_min = fac_tqd_tps;
        if (fac_tqd_tps_min < 0x03FF) {
            if (tq_limit_mode == 3) w9 = tab_dcurve_w_u16(T_408E, tqi_lim);
#if SW_GEN >= 430055
            else if (tq_limit_mode == 5) w9 = tab_curve_near_u16(T_4146, tqi_amt_can);
#endif
            else w9 = tab_curve_near_u16(T_4096, tqi_asr_can);
            fac_tqd_tps_cor = 0x03FF - mulfrac_u16(0x03FF - fac_tqd_tps_min, w9);
        } else {
            fac_tqd_tps_cor = fac_tqd_tps_min;
        }
        x_E02C = 0xFFFF;
        b_FD08_12 = 0;
    }
    fac_tqd_tps_tot = mulfrac_u16(fac_tqd_tps_cor, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr));
    if (opst_part_load && fac_tqd_etcu < 0xFFFF && (fac_tqd_etcu >> 6) < fac_tqd_tps_tot && tq_limit_mode != 2) {
        tqd_fac = fac_tqd_etcu >> 6;
        b_FD08_13 = 1;
    } else {
        tqd_fac = fac_tqd_tps_tot;
        b_FD08_13 = 0;
    }
    lv_tqr_iga_act = 0;
    sf_tqd = 0;
    if (b_FD08_13 || tq_limit_mode == 1 || tq_limit_mode == 3 ||
#if SW_GEN >= 430055
        tq_limit_mode == 5 ||
#endif
        flt_tps_plaus) {
        if ((fac_iga_tqr >> 6) > tqd_fac) lv_tqr_iga_act = 1;
#if SW_GEN >= 430055
        if (tq_limit_mode == 5) w8 = tab_dmap_bb_u8(T_414E, n_32, maf_high_byte);
        else w8 = tab_dmap_bb_u8(T_409E, n_32, maf_high_byte);
#else
        w8 = tab_dmap_bb_u8(T_414E, n_32, maf_high_byte);
#endif
        if (b_FD08_13) {
            iga_asr = sub_u8_sat(iga_optm, tab_dcurve_w_u8(T_40AA, fac_tqd_etcu));
            if ((uint8)w8 >= iga_asr) {
                iga_asr = w8;
                sf_tqd = 1;
            }
            if (tq_limit_mode == 1 || tq_limit_mode == 3 || flt_tps_plaus) {
                v_40021 = sub_u8_sat(iga_optm, tab_dcurve_w_u8(T_40AA, mul_u16_shr10_sat(fac_tqd_tps_cor, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr))));
                if ((uint8)w8 >= v_40021) v_40021 = w8;
            } else {
                v_40021 = iga_end_mw_knk;
            }
        } else {
            iga_asr = sub_u8_sat(iga_optm, tab_dcurve_w_u8(T_40AA, mul_u16_shr10_sat(fac_tqd_tps_cor, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr))));
            if ((uint8)w8 >= iga_asr) {
                iga_asr = w8;
                sf_tqd = 1;
            }
            v_40021 = iga_asr;
        }
    } else {
#if SW_GEN >= 430055
        if (tq_limit_mode == 5 || !b_FD2E_1) iga_asr = iga_end_mw_knk;
#else
        iga_asr = iga_end_mw_knk;
#endif
        v_40021 = iga_asr;
    }
    if (iga_asr < iga_end_mw_knk)
        fac_iga_tqr_post = tab_curve_near_u16(T_402A, sub_u8_sat(iga_optm, iga_asr));
    else
        fac_iga_tqr_post = tab_curve_near_u16(T_402A, sub_u8_sat(iga_optm, iga_end_mw_knk));

#if SW_GEN < 430064
    if (flt_tps_plaus) {
        w9 = tqi_tps_maf;
        w8 = 0x03FF;
    } else if (tq_limit_mode == 3) {
        w9 = tqi_lim;
        w8 = mulfrac_u16(fac_tqd_tps_min, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr));
    } else if (b_FD08_13) {
        w9 = tqi_etcu;
        w8 = tqd_fac;
    } else {
#if SW_GEN >= 430055 && SW_GEN < 430064
        if (tq_limit_mode == 5) w9 = tqi_amt;
        else if (tq_limit_mode == 2) w9 = tqi_msr;
#else
        if (tq_limit_mode == 2) w9 = tqi_msr;
#endif
        else if (tq_limit_mode == 4) w9 = tqi_gear;
        else w9 = tqi_asr;
        w8 = mulfrac_u16(fac_tqd_tps_min, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr));
    }
    tqi_tqr = muldiv_u16_sat(w9, fac_iga_tqr_post >> 6, w8);
    if ((v_404DC & v_404DE) < 0xFFFF) {
        tqi_tqr = mulfrac_u16(mulfrac_u16(tqi_tqr, v_404DC), v_404DE);
    }
#endif
#if SW_GEN >= 430055
    if (i_FB5B < i_FB5E) {
        if (x_E1BA != 0) x_E1BA = x_E1BA - 1;
    } else {
        x_E1BA = c_t_iga_amt;
    }
#endif
    hi = sf_tqd;
    fac_tqr_scc_asr = div_frac_u16_sat(fac_tqd_tps_tot, mulfrac_u16(mulfrac_u16(fac_iga_tqr_post >> 6, v_404DC), v_404DE));
    if (fac_tqr_scc_asr < 0xFFFF) {
        if (v_40029 >= 1) v_40029 = v_40029 - 1;
        else v_40029 = 0;
    } else {
        v_40029 = c_t_scc_asr;
    }
    fac_tqr_scc_asr_mmv = lerp_u16(fac_tqr_scc_asr_mmv, fac_tqr_scc_asr, c_crlc_scc_asr);
    if (v_40024 != 0 && fac_tqr_scc_asr_mmv >= 0xFFFF) sf_tqd = 0;
    if (absdiff_u16(fac_tqr_scc_asr_mmv, fac_tqr_scc_asr_mmv_tot) >= c_hys_fac_scc) fac_tqr_scc_asr_mmv_tot = fac_tqr_scc_asr_mmv;
    if (lc_scc_asr != 0 && tq_limit_mode == 1 && !b_FD08_13 && hi == 1 && fac_tqr_scc_asr < 0xFFFF && tco >= c_tco_min_ti_asr && v_40029 == 0) {
        v_40024 = tab_dcurve_w_u8_idx(T_412E, fac_tqr_scc_asr_mmv_tot);
    } else {
        v_40024 = 0;
    }
    fcut_pattern();
#if SW_GEN >= 430055
    if ((lv_asr_act && tqi_asr_can == 0 && tco >= c_tco_min_ti_asr) ||
        (lv_amt_act && tqi_amt_can == 0 && tco > c_tco_min_ti_amt && state_amt != 0) ||
        lv_eng_stop) {
#else
    if (lv_asr_act && tqi_asr_can == 0 && tco >= c_tco_min_ti_asr) {
#endif
        fcut_req_tq_limit = 0x3F;
        sf_tqd = 0;
    } else {
        fcut_req_tq_limit = 0;
    }
#if SW_GEN >= 430055
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat, fcut_req_mon_l2_b: 430069 only */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
#if SW_GEN >= 430064
    if ((uint16)fcut_req_tq_limit == 0x3F) {
        tqi_tqr = 0;
    } else {
        if (flt_tps_plaus) {
            w9 = tqi_tps_maf;
            w8 = 0x03FF;
        } else if (tq_limit_mode == 3) {
            w9 = tqi_lim;
            w8 = mulfrac_u16(fac_tqd_tps_min, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr));
        } else if (b_FD08_13) {
            w9 = tqi_etcu;
            w8 = tqd_fac;
        } else {
            if (tq_limit_mode == 5) w9 = tqi_amt;
            else if (tq_limit_mode == 2) w9 = tqi_msr;
            else if (tq_limit_mode == 4) w9 = tqi_gear;
            else w9 = tqi_asr;
            w8 = mulfrac_u16(fac_tqd_tps_min, mulfrac_u16(fac_iga_tqr, fac_tqd_iga_asr));
        }
        tqi_tqr = muldiv_u16_sat(w9, fac_iga_tqr_post >> 6, w8);
        if ((v_404DC & v_404DE) < 0xFFFF) {
            tqi_tqr = mulfrac_u16(mulfrac_u16(tqi_tqr, v_404DC), v_404DE);
        }
    }
#endif
    if (flt_tps_plaus || flt_vanos_any || lv_err_mu || lv_off_mtc_mon || lv_msr_inh_mon) {
        sf_tqd = 3;
#if SW_GEN >= 430055
    } else if (tq_limit_mode == 3 || tq_limit_mode == 5) {
#else
    } else if (tq_limit_mode == 3) {
#endif
        sf_tqd = 1;
    }
}
