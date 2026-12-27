/* purge.c - canister purge: ramp, lambda correction, adaptation and diagnosis */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

/* Also: the ATOMIC #1 before the second _bfld needs BFLDADJ=1. With it on as
   written (any BFLD after a BFLD of the same FD00-FDFF word from the previous statement) 5F4F2 breaks
   (bfldh then bfldl of FDCC, no ATOMIC). Only "bfldh after bfldl" would fit both; not adopted. */

/* cp_lam_cor. cp_purge_fac is address-taken in this module (207FC reads its high byte). */

#define LIMIT20(a, t) \
    if (cp_lam_adapt_err > c_lam_tra_max_dif_2 || -cp_lam_adapt_err > c_lam_tra_max_dif_2) \
    { \
        if (cp_lam_adapt_err > OFS16_ZERO) \
            lam_mv_dif_cp_calc(-(c_lam_tra_max_dif_2 + OFS16_ZERO)); \
        else \
            lam_mv_dif_cp_calc(c_lam_tra_max_dif_2 + OFS16_ZERO); \
        t = lam_limit(a, -cp_lam_adapt_err); \
        lam_ti_update(t); \
    } \
    else \
    { \
        lam_ti_update(cp_lam_adapt_err); \
        cp_lam_adapt_err = OFS16_ZERO; \
    }

struct ctx { uint8 pad0[8]; uint16 w08; uint8 pad1[0x20 - 0x0A]; uint16 w20; uint8 pad2[LA_B3 - 0x22]; uint8 bB3;
             uint8 pad3[LA_C5b - CH_OFS_B4]; uint8 bC5; uint8 bC6; };

struct ax { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; };

extern const sint16 c_lam_mv_dif_cp_lam_is;  /* 430069: 0x70E62 */
extern const uint16 c_lam_mv_dif_cp_diagcps; /* 430069: 0x7070A */
extern const uint16 c_lam_tra_max_dif_1;     /* 430069: 0x7071E */
extern const uint16 c_lam_tra_max_dif_2;     /* 430069: 0x70720 */
extern const uint8 c_6DB4C[];
extern const uint8 c_lam_ctl_conf;    /* 430069: 0x70BB4 */
extern const uint8 c_p_sum_cp;        /* 430069: 0x70C39 */
extern const uint8 c_sum_end_p_ramp;  /* 430069: 0x70C61 */
extern const uint8 c_sum_max_ld;      /* 430069: 0x70C64 */
extern const uint8 c_t_dly_diagcps;   /* 430069: 0x70C8A */
extern const uint8 c_fac_inc_cor_cp; /* 430069: 0x70B6D */
extern const uint8 c_tco_min_cp; /* 430069: 0x70CFA */
extern const uint16 c_cppwm_max_ad; /* 430069: 0x700DC */
extern const uint16 c_cppwm_min_ad; /* 430069: 0x700E2 */
extern const uint16 c_fac_amp_cp_is; /* 430069: 0x70682 */
extern const uint16 c_lam_min_tra_ld; /* 430069: 0x70704 */
extern const uint16 c_t_sum_min_fsd_ld; /* 430069: 0x70906 */
extern const uint16 c_ti_ad_fac_fsd_ld; /* 430069: 0x70950 */
extern uint16 cps_flow_map_lookup(void);
extern uint16 util_maf_corr_div_map(uint16 a);
extern void cp_lam_adapt(void);
extern void cp_ramp_map(void);
extern void cp_diag(void);
extern uint16 i_FDAE;
extern bit b_FD24_14;
extern struct ax * v_ax_ptr_4071A;
extern struct ctx * v_4071A;
extern uint16 lam_mv_mmv; /* 430069: 0x40732 */
extern uint16 lam_mv_mmv_dif; /* 430069: 0x40734 */
extern uint16 v_40714, v_u16_4071A;
extern uint16 * v_u16_ptr_4071A;

extern uint16 abs_s16_to_u16(uint16 a);
extern uint16 limit_s16_signed(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);

void cppwm_calc(void) /* 430069: 0x20070; name inferred */
{
    v_40132 = 0;
    v_40133 = 0;
    v_40134 = 0;
    v_40135 = 0;
    lam_mv_dif_cp = OFS16_ZERO;
    b_FD24_15 = 0;
    lam_mv_beg = OFS16_ZERO;
    state_t_sdl_cp = 0;
    cp_ramp_state = 0;
    cp_ctrl_mode = 0;
    cppwm = 0;
    v_40716 = 0;
    v_40714 = 0;
    b_FD94_14 = 0;
    v_4012D = 0;
    lam_cp_ref = 0x3333;
    sum_t_cp_2 = 0;
    fac_ramp_cp = 0x10;
    if (c_lam_ctl_conf == 0)
        v_u16_4071A = EOL_REC_8C6A;
    else if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2)
        v_u16_4071A = EOL_REC_8DD8;
    else
        v_u16_4071A = EOL_REC_8C6A;
    dmtl_lam_diff_snapshot();
    fac_inc_cor_cp = 0xFF;
    b_FD92_1 = 0;
    if (b_FD90_2) {
        dmtl_cp_pwm_cmd = ds2_act_cp_pwm_ovr;
        cppwm_cps = (uint16)ds2_act_cp_pwm_ovr << 4;
    } else {
        dmtl_cp_pwm_cmd = cppwm >> 4;
        tab_axis_x_u16(ldp_cppwm__cppwm_cps, cppwm);
        cppwm_cps = tab_curve_u16(ip_cppwm_cps__cppwm);
        tab_axis_x_u8(ldpm_vb_1, vb);
        cppwm_cps = add_u16_s16_sat(cppwm_cps, tab_curve_u16(ip_cps_vb_add__vb) - 0x0800);
    }
    if (cppwm_cps > 0x0FD6)
        cppwm_cps = 0x0FD6;
    if (cppwm_cps < 0x28 || !flag_igk_on)
        cppwm_cps = 0x28;
    x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
}

static inline bit cp_tmr_nz(uint8 x) { return x != 0; }

/* Main canister-purge control and lambda-adaptation step. */
void cp_ctrl_main_step(void) /* 430069: 0x201AC, 430037: 0x201AC */
{
    uint16 tgt;

    if (b_FD90_2 || ds2_session_active || !flag_sa_diag_done)
        return;

    if (cp_tmr_nz(v_40133) || ((opst_stop || opst_start || lv_ast || tco <= c_tco_min_cp) && flag_igk_on)) {
        if (b_FD94_2)
            b_FD94_15 = 1;
        cppwm = 0;
        cp_fac_ramp(0);
    } else if ((((cyl_fuel_cut_mask & 0x003F) || (inh_swi_iv & 0x1FFF)) && !lv_ld) ||
               (opst_idle && amb_press_norm < c_fac_amp_cp_is) || !flag_igk_on) {
        if (b_FD94_2)
            b_FD94_15 = 1;
        cppwm = 0;
        cp_fac_ramp(1);
    } else {
        b_FD94_15 = 0;
        cppwm_max = cps_flow_map_lookup();
        if (flag_eol_mode_active)
            cppwm_min = tab_map_u16(ip_cppwm_min__n__maf);
        else
            cppwm_min = tab_map_u16(ip_cppwm_min_cat_var__n__maf);
        cppwm_max_cor = util_maf_corr_div_map(cppwm_max);

        if (!cp_phase_active || cp_tmr_nz(v_40132)) {
            cp_fac_ramp(0);
        } else if (flt_cp_valve_stage || lv_err_dmtlm || flt_o2_up_b1_stuck || flt_o2_up_b2_stuck ||
                   (BANK_B(0).lam_state_1 & 0x0080) || (BANK_B(1).lam_state_1 & 0x0080) || lv_mis_a_state) {
            b_FD94_13 = 1;
            cp_fac_ramp(0);
        } else if (!flag_eol_mode_active) {
            cp_ramp_map();
        } else if (flt_tco_plaus || flt_tia_plaus || flt_vanos_any || flt_maf_sensor ||
                   flt_o2_up_bank1 || flt_o2_up_bank2 || flt_o2_up_b1_diag || flt_o2_up_b2_diag ||
                   flt_tps_plaus || lv_dyn_lim_2_act || flt_o2_heat_up_b1 || flt_o2_heat_up_b2 ||
                   b_FDB4_5 || b_FDB4_7 || b_FDB6_14 || b_FDB6_15 ||
                   b_FDB8_0 || b_FDB8_1 || b_FDB8_2 || b_FDB8_3) {
            b_FD94_13 = 1;
            cp_ramp_map();
        } else if (cp_tmr_nz(v_40134)) {
            b_FD94_13 = 1;
            cp_ramp_map();
        } else {
            if (BANK_B(0).ti_ad_fac_mmv.w < c_ti_ad_fac_fsd_ld && BANK_B(1).ti_ad_fac_mmv.w < c_ti_ad_fac_fsd_ld &&
                (BANK_B(0).t_sum_min_fsd > c_t_sum_min_fsd_ld || BANK_B(1).t_sum_min_fsd > c_t_sum_min_fsd_ld)) {
                lv_ld_fsd = 1;
                if (!lv_ld)
                    b_FD24_15 = 0;
            } else {
                lv_ld_fsd = 0;
                if (!lv_ld)
                    b_FD24_15 = 1;
            }

            tab_axis_x_u8(ldpm_n_32_7, n_32);
            tab_axis_y_u8(ldpm_maf_add_cor_1, maf_add_cor);
            lam_cp = tab_map_u16(ip_lam_cp__n__maf_cor);
            i_FDAE = v_ax_ptr_4071A->w4;
            i_FDB0 = v_ax_ptr_4071A->w6;

            if (!b_FD3E_13 || !b_FD3E_14) {
                cp_fac_ramp(0);
            } else if (!b_FD94_13 && cp_tmr_nz(v_40135)) {
                cp_ramp_map();
            } else if (!b_FD94_13) {
                cp_lam_adapt();
            } else if ((BANK_B(0).lam_state_1 & 0x0025) == 0x0021 &&
                       ((BANK_B(1).lam_state_1 & 0x0025) == 0x0021 || b_FD1A_5 || cfg_cat_1bank_2o2) &&
                       b_FDB0_11 && cppwm_max_cor < c_cppwm_max_ad && cppwm_max_cor > c_cppwm_min_ad &&
                       lam_cp >= c_lam_min_tra_ld && !cp_tmr_nz(v_40135)) {
                if (lv_ld) {
                    cp_diag();
                    if (!b_FD92_4 && !b_FD92_6) {
                        if (b_FD92_5 || b_FD92_7) {
                            t_max_lam_ld = 0;
                            v_4071A->bC6 = v_4071A->bC5;
                            BANK_B(0).lam_state_1 &= 0xBFFF;
                            BANK_B(1).lam_state_1 &= 0xBFFF;
                            if (b_FD92_5) {
                                b_FD94_9 = 1;
                                b_FD92_5 = 0;
                            } else {
                                b_FD94_11 = 1;
                                b_FD92_7 = 0;
                            }
                        }
                        cppwm = cp_flow_scale_clamp(cppwm_max_cor);
                    }
                } else {
                    BANK_B(0).lam_state_2 &= 0xDFFF;
                    BANK_B(1).lam_state_2 &= 0xDFFF;
                    if (lv_ld_fsd) {
                        tgt = 0;
                    } else {
                        lam_mv_beg = OFS16_ZERO;
                        tgt = add_u16_s16_sat(cppwm_min, cppwm_as << 4);
                    }
                    if (tgt < cppwm) {
                        if (!b_FD94_6) {
                            _bfld(cps_flags, 0x007F, 0x0040);
                            if (b_FD24_13) {
                                tab_axis_x_u16(ldp_lam_mv_dif_cp__fac_ramp_cp, lam_mv_dif_cp);
                                tab_axis_y_u8(ldp_fac_cp__fac_ramp_cp, HI_BYTE(cp_purge_fac));
                                fac_ramp_cp = tab_map_u8(ip_fac_ramp_cp__lamvdifcp__faccp);
                                b_FD24_13 = 0;
                            }
                        }
                        cp_lam_cor();
                    }
                    if (tgt >= cppwm) {
                        cppwm = tgt;
                        _bfld(cps_flags, 0x007F, 0x0008);
#if SW_GEN >= 430055
                        _atomic(1);
#endif
                        _bfld(cps_flags, 0x0F00, 0x0200);
                        t_max_lam_ld = 0;
                        BANK_B(0).lam_state_1 &= 0xBFFF;
                        BANK_B(1).lam_state_1 &= 0xBFFF;
                        if (b_FD92_1)
                            fac_inc_cor_cp = c_fac_inc_cor_cp;
                        lam_ti_update(cp_lam_adapt_err);
                        cp_lam_adapt_err = OFS16_ZERO;
                        lam_mv_dif_cp = OFS16_ZERO;
                        lam_cp_ref = lam_cp;
                        cppwm_clc_ref = cppwm_clc;
                        b_FD92_2 = 0;
                        b_FD92_3 = 0;
                        cp_diag();
                        cppwm = cp_flow_scale_clamp(cppwm_max_cor);
                    }
                }
            } else if (lv_ld && (b_FD94_9 || b_FD94_11)) {
                cp_ctrl_mode = 7;
                if (b_FD94_9) {
                    b_FD94_9 = 0;
                    b_FD92_5 = 1;
                } else {
                    b_FD94_11 = 0;
                    b_FD92_7 = 1;
                    v_4071A->bB3 = v_4071A->bC5;
                }
                t_max_lam_ld = c_t_max_lam_ld;
                if ((cyl_fuel_cut_mask & 0x003F) || (inh_swi_iv & 0x1FFF)) {
                    cppwm = 0;
                    cp_lam_adapt_err = OFS16_ZERO;
                } else {
                    cppwm = cp_flow_scale_clamp(cppwm_max_cor);
                }
            } else if (lv_ld) {
                if (b_FD92_4 || b_FD92_6 || b_FD92_5 || b_FD92_7) {
                    cp_ctrl_mode = 7;
                    v_4071A->bB3 = v_4071A->bC5;
                    if ((cyl_fuel_cut_mask & 0x003F) || (inh_swi_iv & 0x1FFF)) {
                        cppwm = 0;
                        cp_lam_adapt_err = OFS16_ZERO;
                    } else {
                        cp_lam_tra(1);
                        cppwm = cp_flow_scale_clamp(cppwm_max_cor);
                    }
                }
            } else {
                cp_ramp_map();
            }
        }
    }

    dmtl_lam_diff_snapshot();
    if (b_FD90_2) {
        dmtl_cp_pwm_cmd = ds2_act_cp_pwm_ovr;
        cppwm_cps = (uint16)ds2_act_cp_pwm_ovr << 4;
    } else {
        dmtl_cp_pwm_cmd = cppwm >> 4;
        tab_axis_x_u16(ldp_cppwm__cppwm_cps, cppwm);
        cppwm_cps = tab_curve_u16(ip_cppwm_cps__cppwm);
        tab_axis_x_u8(ldpm_vb_1, vb);
        cppwm_cps = add_u16_s16_sat(cppwm_cps, tab_curve_u16(ip_cps_vb_add__vb) - 0x0800);
    }
    if (cppwm_cps > 0x0FD6)
        cppwm_cps = 0x0FD6;
    if (cppwm_cps < 0x28 || !flag_igk_on)
        cppwm_cps = 0x28;
    x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
}

void cp_fac_ramp(uint8 m) /* 430069: 0x207FC; name inferred */
{
    if (!b_FD94_0)
        cp_adapt_state_clear();
    if (cppwm == 0) {
        cp_ramp_state = 0;
        cp_ctrl_mode = 0;
        _bfld(cps_flags, 0x007F, 0x0001);
#if SW_GEN >= 430055
        _atomic(1);
#endif
        _bfld(cps_flags, 0x0F00, 0x0100);
        if (!b_FD94_15)
            cp_purge_fac = 0;
        if (m == 1) {
            if (cp_lam_adapt_err != OFS16_ZERO) {
                tab_axis_x_u16(ldpm_maf_kgh_1, maf_kgh);
                if (cp_lam_adapt_err < OFS16_ZERO) {
                    cp_lam_adapt_err = add_u16_sat(cp_lam_adapt_err, tab_curve_u16(ip_lam_tra_lgrd__maf_kgh));
                    if (cp_lam_adapt_err > OFS16_ZERO)
                        cp_lam_adapt_err = OFS16_ZERO;
                } else {
                    cp_lam_adapt_err = sub_u16_sat(cp_lam_adapt_err, tab_curve_u16(ip_lam_tra_lgrd__maf_kgh));
                    if (cp_lam_adapt_err < OFS16_ZERO)
                        cp_lam_adapt_err = OFS16_ZERO;
                }
            }
        } else {
            lam_ti_update(cp_lam_adapt_err);
            cp_lam_adapt_err = OFS16_ZERO;
        }
        b_FD92_3 = 0;
        BANK_B(0).lam_state_2 |= 0x2000;
        BANK_B(1).lam_state_2 |= 0x2000;
    } else {
        /* goto chain: a switch would order the compares differently (3, 4, 1, 2 here) */
        if (cp_ramp_state == 3 || cp_ramp_state == 4)
            goto st_done;
        if (cp_ramp_state == 1)
            goto st_one;
        if (cp_ramp_state == 2)
            cp_ctrl_mode = 2;
        else
            cp_ctrl_mode = 0xFE;
        goto st_done;
    st_one:
        cp_ctrl_mode = 1;
    st_done:
        if (!b_FD94_4) {
            _bfld(cps_flags, 0x007F, 0x0010);
            if (b_FD24_13) {
                tab_axis_x_u16(ldp_lam_mv_dif_cp__fac_ramp_cp, lam_mv_dif_cp);
                tab_axis_y_u8(ldp_fac_cp__fac_ramp_cp, HI_BYTE(cp_purge_fac));
                fac_ramp_cp = tab_map_u8(ip_fac_ramp_cp__lamvdifcp__faccp);
                b_FD24_13 = 0;
            }
        }
        BANK_B(0).lam_state_2 &= 0xDFFF;
        BANK_B(1).lam_state_2 &= 0xDFFF;
        cp_lam_cor();
        b_FD92_2 = 0;
    }
}

/* Scale a by cp_purge_fac via mulfrac_u16 and clamp result to 0x0FFF. */
uint16 cp_flow_scale_clamp(uint16 a) /* 430069: 0x209BC */
{
    cppwm_clc = mulfrac_u16(a, cp_purge_fac);
    return cppwm_clc >= 0x1000 ? 0x0FFF : cppwm_clc;
}

/* cp_lam_tra (cp_lam_adapt_err factor update, FD94 module) */
void cp_lam_tra(uint8 en) /* 430069: 0x209E0; name inferred */
{
    uint16 old;
    uint16 t;
    old = cp_lam_adapt_err;
    if ((t = lam_mv_dif_cp + OFS16_ZERO) > 0x5000)
        t = -t;
    if ((t = muldiv_u16_sat(t, lam_cp, lam_cp_ref)) > 0x5000)
        t = 0x5000;
    if (cppwm_clc >= 0x1000)
        t = muldiv_u16_sat(t, clamp_u16(cppwm_clc_ref, 0x0FFF, 0x8000), cppwm_clc);
    cp_lam_adapt_err = OFS16_ZERO + t;
    if (lam_mv_dif_cp < OFS16_ZERO)
        cp_lam_adapt_err = -cp_lam_adapt_err;
    if (en == 1 && old != cp_lam_adapt_err) {
        tab_axis_x_u16(ldpm_maf_kgh_1, maf_kgh);
        if (old < cp_lam_adapt_err) {
            t = add_u16_sat(old, tab_curve_u16(ip_lam_tra_lgrd__maf_kgh));
            if (t < cp_lam_adapt_err)
                cp_lam_adapt_err = t;
            if (cp_lam_adapt_err > 0xD000)
                cp_lam_adapt_err = 0xD000;
        } else {
            t = sub_u16_sat(old, tab_curve_u16(ip_lam_tra_lgrd__maf_kgh));
            if (t > cp_lam_adapt_err)
                cp_lam_adapt_err = t;
            if (cp_lam_adapt_err < 0x3000)
                cp_lam_adapt_err = 0x3000;
        }
    }
}

void cp_lam_cor(void) /* 430069: 0x20BD8; name inferred */
{
    uint16 t, a;
    tab_axis_x_u16(ldpm_maf_kgh_1, maf_kgh);
    if (b_FD94_4 || b_FD94_6 || v_4072A < cppwm) {
        cp_ramp_state = 4;
        _bfld(cps_flags, 0x0F00, 0x0400);
        cp_purge_fac = sub_u16_sat(cp_purge_fac, mul_u16_shr12_sat(tab_curve_u16(ip_fac_dec_cp__maf_kgh), fac_ramp_cp << 8));
        if (cp_lam_adapt_err != OFS16_ZERO) {
            tab_axis_x_u8(ldpm_n_32_7, n_32);
            tab_axis_y_u8(ldpm_maf_add_cor_1, maf_add_cor);
            lam_cp = tab_map_u16(ip_lam_cp__n__maf_cor);
            if (!b_FD92_3) {
                if (cp_lam_adapt_err > c_lam_tra_max_dif_2 || -cp_lam_adapt_err > c_lam_tra_max_dif_2) {
                    a = cp_lam_adapt_err;
                    cp_lam_tra(1);
                    if (cp_lam_adapt_err > OFS16_ZERO)
                        lam_mv_dif_cp_calc(-(c_lam_tra_max_dif_2 + OFS16_ZERO));
                    else
                        lam_mv_dif_cp_calc(c_lam_tra_max_dif_2 + OFS16_ZERO);
                    t = lam_limit(a, -cp_lam_adapt_err);
                    lam_ti_update(t);
                } else {
                    lam_ti_update(cp_lam_adapt_err);
                    cp_lam_adapt_err = OFS16_ZERO;
                }
                b_FD92_3 = 1;
            } else {
                a = cp_lam_adapt_err;
                cp_lam_tra(1);
                if (v_u16_ptr_4071A[4] >= OFS16_ZERO) {
                    LIMIT20(a, t)
                }
            }
        }
    } else {
        cp_ramp_state = 3;
        _bfld(cps_flags, 0x0F00, 0x0200);
        cp_purge_fac = add_u16_sat(cp_purge_fac, mul_u16_shr12_sat(tab_curve_u16(ip_fac_inc_cp__maf_kgh), fac_ramp_cp << 8));
    }
    cppwm = cp_flow_scale_clamp(cppwm_max_cor);
}

/* Clear canister-purge adaptation state v_40714/v_40716/v_4012D. */
void cp_adapt_state_clear(void) /* 430069: 0x20D96 */
{
    v_40716 = 0;
    v_40714 = 0;
    b_FD94_14 = 0;
    v_4012D = 0;
    if (!b_FD94_2 && (b_FD92_4 || b_FD92_6 || b_FD92_5 || b_FD92_7)) {
        t_max_lam_ld = 0;
        i_FD92 &= 0xFF0F;
        BANK_B(0).lam_state_1 &= 0xBFFF;
        BANK_B(1).lam_state_1 &= 0xBFFF;
    }
}

void cp_ramp_map(void) /* 430069: 0x20DD2; name inferred */
{
    if (!b_FD94_1)
        cp_adapt_state_clear();
    v_4072A = add_u16_s16_sat(cppwm_min, cppwm_as << 4);
    if (b_FD94_1 || (b_FD94_5 && ((b_FD94_10 && cppwm <= v_4072A) || (b_FD94_9 && cppwm >= v_4072A)))) {
        cp_ramp_state = 1;
        cp_ctrl_mode = 0;
        _bfld(cps_flags, 0x007F, 0x0002);
#if SW_GEN >= 430055
        _atomic(1);
#endif
        _bfld(cps_flags, 0x0F00, 0x0000);
        cppwm = v_4072A;
        lam_ti_update(cp_lam_adapt_err);
        cp_lam_adapt_err = OFS16_ZERO;
        b_FD92_2 = 0;
        b_FD92_3 = 0;
        if (cppwm_max != 0)
            cp_purge_fac = div_frac_u16_sat(cppwm, cppwm_max);
        else
            cp_purge_fac = 0;
        if (cppwm == 0) {
            BANK_B(0).lam_state_2 |= 0x2000;
            BANK_B(1).lam_state_2 |= 0x2000;
        } else {
            BANK_B(0).lam_state_2 &= 0xDFFF;
            BANK_B(1).lam_state_2 &= 0xDFFF;
        }
        return;
    }
    if (!(cp_ramp_state == 3 || cp_ramp_state == 4)) {
        if (cp_ramp_state == 0)
            cp_ctrl_mode = 4;
        else if (cp_ramp_state == 2)
            cp_ctrl_mode = 3;
        else
            cp_ctrl_mode = 0xFE;
    } else if (cp_ctrl_mode == 7)
        cp_ctrl_mode = 8;
    if (b_FD94_0)
        cp_purge_fac = 0;
    if (!b_FD94_5) {
        if (b_FD24_13 && !b_FD94_0) {
            tab_axis_x_u16(ldp_lam_mv_dif_cp__fac_ramp_cp, lam_mv_dif_cp);
            tab_axis_y_u8(ldp_fac_cp__fac_ramp_cp, fac_cp);
            fac_ramp_cp = tab_map_u8(ip_fac_ramp_cp__lamvdifcp__faccp);
        }
        b_FD24_13 = 0;
#if SW_GEN >= 430055
        _atomic(1);
#endif
        _bfld(cps_flags, 0x007F, 0x0020);
#if SW_GEN >= 430055   /* 430037: no CPU.21 bypass */
        _atomic(1);
#endif
    }
    BANK_B(0).lam_state_2 &= 0xDFFF;
    BANK_B(1).lam_state_2 &= 0xDFFF;
    cp_lam_cor();
}

void cp_diag(void) /* 430069: 0x20F1C; name inferred */
{
    uint16 o;
    uint16 t;
    switch (cps_flags & 0x0A08) {
    case 0x0208:
        cp_ctrl_mode = 6;
        cp_ramp_state = 3;
        if (!b_FD24_15) {
            if ((uint8)(v_4071A->bC5 - v_4071A->bB3) >= c_p_sum_cp) {
                lam_mv_beg = v_4071A->w20;
                b_FD24_15 = 1;
            } else
                cp_lam_tra_limit();
            break;
        }
        tab_axis_x_u8(ldp_n_32__lam_dif_max_cp, n_32);
        tab_axis_y_u8(ldp_maf__lam_dif_max_cp, maf_hi8);
        if (cp_purge_fac == 0xFFFF ||
            abs_s16_to_u16(sat_s32_s16(add_s32_sat(add_s32_sat((sint32)(sint16)(v_4071A->w08 - OFS16_ZERO), (sint32)(sint16)(cp_lam_adapt_err - OFS16_ZERO)),
                                    -(sint32)(sint16)(lam_mv_beg - OFS16_ZERO)))) >= tab_map_u16(ip_lam_dif_max_cp__n__maf) ||
            cppwm_clc >= 0x1000) {
            v_4071A->bB3 = v_4071A->bC5;
            b_FD94_9 = 0;
            b_FD94_11 = 1;
        } else {
            tab_axis_x_u16(ldpm_maf_kgh_1, maf_kgh);
            if (fac_inc_cor_cp == 0xFF)
                cp_purge_fac = add_u16_sat(cp_purge_fac, mul_u16_shr12_sat(tab_curve_u16(ip_fac_inc_cp__maf_kgh), fac_ramp_cp << 8));
            else
                cp_purge_fac = add_u16_sat(cp_purge_fac, mulfrac_u16(mul_u16_shr12_sat(tab_curve_u16(ip_fac_inc_cp__maf_kgh), fac_ramp_cp << 8), fac_inc_cor_cp << 8));
        }
        if (scratch_bit1)
            b_FD92_1 = 1;
        cp_lam_tra_limit();
        break;
    case 0x0808:
        cp_ctrl_mode = 6;
        if ((uint8)(v_4071A->bC5 - v_4071A->bB3) >= c_p_sum_cp && (uint8)(v_4071A->bC5 - v_4071A->bC6) >= c_sum_end_p_ramp) {
            lam_mv_dif_cp = sat_s32_s16(add_s32_sat(add_s32_sat((sint32)(sint16)(v_4071A->w20 - OFS16_ZERO), (sint32)(sint16)(cp_lam_adapt_err - OFS16_ZERO)),
                                      -(sint32)(sint16)(lam_mv_beg - OFS16_ZERO)));
            if ((sint16)lam_mv_dif_cp < c_lam_mv_dif_cp_lam_is)
                b_FD92_8 = 0;
            else
                b_FD92_8 = 1;
            /* gotos keep the stock block order: the below-threshold branch is laid out after the report path */
            if (ds2_act_purge_state != 1 && !b_FD96_10) {
                lam_mv_dif_cp_abs = abs_s16_to_u16(lam_mv_dif_cp);
                if (lam_mv_dif_cp_abs < c_lam_mv_dif_cp_diagcps)
                    goto lo;
                if (ds2_act_purge_state != 1)
                    b_FD96_10 = 1;
                ds2_session_active = 0;
                if (!flag_igk_on)
                    goto clr;
                fmon_report(FMON_REC(FLT_125), c_6DB4C);
                flt_cp_purge_flow = fmon_fault_active;
                if (!(FMON(FLT_125).st & FMON_ST_TESTED))
                    goto upd;
                FLT_CLR(fault_bits_1, FLT_125);
                goto upd;
            lo:
                if (tco <= c_tco_min_diagcps || !b_FD96_7)
                    goto done;
                b_FD96_7 = 0;
                b_FD96_13 = 0;
                b_FD96_8 = 1;
                b_FD96_2 = 1;
                cp_diag_step_req = 0;
                diagcps_timer = c_t_dly_diagcps;
                goto done;
            clr:
                fmon_fault_type = 0;
            upd:
                FLT_CLR(fault_bits_2, FLT_125);
                v_40574 = lam_mv_dif_cp_abs;
                diagcps_saved_lam_limit = c_lam_mv_dif_cp_diagcps;
                v_40578 = 0xFFFF;
                diagcps_saved_sum_limit = 0;
                v_4057C = 0;
                diagcps_saved_maf_limit = 0xFFFF;
            }
        done:
            lam_mv_dif_cp_ld = lam_mv_dif_cp = limit_s16_signed(lam_mv_dif_cp, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
            lam_cp_ref = lam_cp;
            cppwm_clc_ref = cppwm_clc;
            o = cp_lam_adapt_err;
            cp_lam_adapt_err = lam_mv_dif_cp;
            t = lam_limit(o, -cp_lam_adapt_err);
            lam_ti_update(t);
            lam_mv_mmv = v_4071A->w20;
            lammw_te_vers = v_4071A->w20;
            lam_mv_dif_cp_cor = 0x8000;
            lam_mv_mmv_dif = 0x8000;
            v_4012C = c_sum_max_ld;
            v_4012D = 0;
            b_FD94_11 = 0;
            lv_ld = 0;
            b_FD94_13 = 0;
            b_FD92_2 = 0;
            v_40716 = 0;
            v_40714 = 0;
            b_FD94_14 = 0;
            v_4012D = 0;
            b_FD24_13 = 1;
        } else
            cp_lam_tra_limit();
        if (scratch_bit1)
            b_FD92_1 = 1;
        break;
    }
}

void cp_lam_tra_limit(void) /* 430069: 0x214E2; name inferred */
{
    uint16 t;
    uint16 old;
    uint16 q;
    if (!b_FD92_2)
        lam_tra_max_dif = c_lam_tra_max_dif_1;
    else
        lam_tra_max_dif = c_lam_tra_max_dif_2;
    if (abs_s16_to_u16(v_ax_ptr_4071A->w8 + OFS16_ZERO) > lam_tra_max_dif + OFS16_ZERO) {
        old = cp_lam_adapt_err;
        if (!b_FD92_2) {
            b_FD92_2 = 1;
            t = c_lam_mv_dif_max_cp_1 + OFS16_ZERO;
            if (v_ax_ptr_4071A->w8 > OFS16_ZERO) {
                if (t < lam_tra_max_dif)
                    cp_lam_adapt_err = lam_mv_dif_cp = t;
                else
                    cp_lam_adapt_err = lam_mv_dif_cp = lam_tra_max_dif;
            } else
                cp_lam_adapt_err = lam_mv_dif_cp = -lam_tra_max_dif;
            lam_cp_ref = lam_cp;
            cppwm_clc_ref = cppwm_clc;
        } else {
            cp_lam_tra(1);
            if (v_ax_ptr_4071A->w8 > OFS16_ZERO)
                lam_mv_dif_cp_calc(lam_tra_max_dif + OFS16_ZERO);
            else
                lam_mv_dif_cp_calc(-(lam_tra_max_dif + OFS16_ZERO));
        }
        q = lam_limit(old, -cp_lam_adapt_err);
        lam_ti_update(q);
    } else if (b_FD92_2)
        cp_lam_tra(1);
}


/* Clear canister-purge diagnostic flags in i_FD92 and lam_state_1_bank_1. */
void cp_diag_flags_clear(void) /* 430069: 0x20718 */
{
    if (lv_ld) {
        lv_ld = 0;
        i_FD92 &= 0xFF0B;
        lam_state_1_bank_1 &= 0xBFFF;
        lam_state_1_bank_2 &= 0xBFFF;
        v_4012D = 0;
        v_4071A->bC6 = v_4071A->bC5;
        b_FD94_13 = 1;
        if (v_4012C < c_sum_max_ld)
            v_4012C++;
    }
}

/* cp_lam_diff_latch (037 f37_20754): purge step switch. With cp_phase_active set (leaving): lam_mv_dif_cp_latched_abs = abs_s16_to_u16(lam_mv_dif_cp
 * + 0x8000), cp_phase_timer from c_t_ti_ad_1 / c_t_ti_ad_1_cat_var (flag_eol_mode_active), state state_t_sdl_cp = 4, cp_phase_active and b_FD92_1 cleared,
 * fac_inc_cor_cp = 0xFF. Otherwise (entering): state 3 with cp_phase_timer from c_t_cp_3 / c_t_cp_3_cat_var once sum_t_cp_2 has reached
 * c_sum_t_cp_2 and bits 6 and 7 are set in both lam_state_2_bank_1 and lam_state_2_bank_2; else state 2, sum_t_cp_2 counted up to c_sum_t_cp_2 and
 * cp_phase_timer = c_t_cp_2. Then cp_phase_active and b_FD94_13 set and v_4012C = 0. */
extern const uint16 c_t_ti_ad_1; /* 430069: 0x7090E */
extern const uint16 c_t_ti_ad_1_cat_var; /* 430069: 0x70910 */
extern const uint16 c_t_cp_2; /* 430069: 0x70852 */
extern const uint16 c_t_cp_3; /* 430069: 0x70854 */
extern const uint16 c_t_cp_3_cat_var; /* 430069: 0x70856 */
extern const uint8 c_sum_t_cp_2; /* 430069: 0x70C6F */
/* Latch lambda differential for canister-purge adaptation and arm timer cp_phase_timer. */
void cp_lam_diff_latch(void) /* 430069: 0x20756 */
{
    if (cp_phase_active) {
        lam_mv_dif_cp_latched_abs = abs_s16_to_u16(lam_mv_dif_cp + 0x8000);
        if (flag_eol_mode_active)
            cp_phase_timer = c_t_ti_ad_1;
        else
            cp_phase_timer = c_t_ti_ad_1_cat_var;
        state_t_sdl_cp = 4;
        cp_phase_active = 0;
        b_FD92_1 = 0;
        fac_inc_cor_cp = 0xFF;
        return;
    }
    if (sum_t_cp_2 >= c_sum_t_cp_2 && (lam_state_2_bank_1 & 0xC0) == 0xC0 && (lam_state_2_bank_2 & 0xC0) == 0xC0) {
        state_t_sdl_cp = 3;
        if (flag_eol_mode_active)
            cp_phase_timer = c_t_cp_3;
        else
            cp_phase_timer = c_t_cp_3_cat_var;
    } else {
        state_t_sdl_cp = 2;
        if (sum_t_cp_2 < c_sum_t_cp_2)
            sum_t_cp_2++;
        cp_phase_timer = c_t_cp_2;
    }
    cp_phase_active = 1;
    b_FD94_13 = 1;
    v_4012C = 0;
}

extern void cps_diag_stuck_check(void), cps_diag_flow_check(void);
extern const uint8 c_lgrd_cppwm_neg_diagcps; /* 430069: 0x70BC1 */
extern bit b_FD96_0;

/* cp_diag_pwm_dispatch (037 f37_215C4): canister purge diagnosis step dispatch and PWM duty output. */
void cp_diag_pwm_dispatch(void) /* 430069: 0x1F456 */
{
    switch (diag_tev_flags & 0x0301) {
    case 0x0100:
        cps_diag_stuck_check();
        if (!b_FD96_13 && cp_diag_step_req) {
            b_FD96_13 = 1;
            b_FD96_2 = 0;
            cp_diag_step_req = 0;
            diagcps_timer = 0;
        }
        break;
    case 0x0200:
        cps_diag_flow_check();
        if (!b_FD96_13 && cp_diag_step_req) {
            b_FD96_13 = 1;
            b_FD96_2 = 0;
            cp_diag_step_req = 0;
            diagcps_timer = 0;
        }
        break;
    case 1:
        if (cp_flow_scale_clamp(util_maf_corr_div_map(cps_flow_map_lookup())) < cppwm) {
            cppwm = sub_u16_sat(cppwm, c_lgrd_cppwm_neg_diagcps);
        } else {
            b_FD96_0 = 0;
            b_FD96_2 = 0;
            cp_diag_step_req = 0;
            diagcps_timer = 0;
            if (ds2_act_purge_state != 1)
                b_FD96_10 = 1;
            ds2_session_active = 0;
            if (ds2_act_purge_state == 1) {
                v_4013C = sum_diag_diagcps;
                v_4013A = sum_cppwm_diagcps;
                ds2_act_purge_state = 2;
            }
        }
        break;
    }
    dmtl_lam_diff_snapshot();
    if (b_FD90_2) {
        dmtl_cp_pwm_cmd = ds2_act_cp_pwm_ovr;
        cppwm_cps = (uint16)ds2_act_cp_pwm_ovr << 4;
    } else {
        dmtl_cp_pwm_cmd = cppwm >> 4;
        tab_axis_x_u16(ldp_cppwm__cppwm_cps, cppwm);
        cppwm_cps = tab_curve_u16(ip_cppwm_cps__cppwm);
        tab_axis_x_u8(ldpm_vb_1, vb);
        cppwm_cps = add_u16_s16_sat(cppwm_cps, tab_curve_u16(ip_cps_vb_add__vb) - 0x0800);
    }
    if (cppwm_cps > 0x0FD6)
        cppwm_cps = 0x0FD6;
    if (cppwm_cps < 0x28 || !flag_igk_on)
        cppwm_cps = 0x28;
    x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
}

/* cps_diag_flow_check: canister purge diagnosis step (b_FD96_*), cppwm ramp, FLT_125 report and its freeze frame with lambda, diagnostic sum and airflow data. */
extern const uint16 c_cppwm_diagcps_maf; /* 430069: 0x700D8 */
extern const uint16 c_maf_diagcps; /* 430069: 0x7072A */
extern const uint8 c_lgrd_cppwm_pos_diagcps; /* 430069: 0x70BC2 */
extern const uint8 c_sum_diagcps_max; /* 430069: 0x70C5D */
extern const uint8 c_t_diagcps_maf; /* 430069: 0x70C85 */
extern uint16 maf_diagcps; /* 430069: 0x4074A */
extern uint16 maf_diagcps_sample; /* 430069: 0x4074C */
extern bit cps_diag_tco_cond(void);
extern bit b_FD96_9;
void cps_diag_flow_check(void) /* 430069: 0x1F864; name inferred */
{
	uint16 t;

	if (cps_diag_tco_cond()) {
		if (b_FD96_13) {
			if (!b_FD96_2 && !cp_diag_step_req) {
				b_FD96_2 = 1;
				cp_diag_step_req = 0;
				diagcps_timer = c_t_diagcps_maf;
				ds2_session_active = 1;
				x_E3A8 = 0;
				x_E3AA = 0;
				if (flag_ac_delay_armed && !flag_ac_clutch_on)
					flag_ac_delay_armed = 0;
				if (!flag_ac_delay_armed && flag_ac_clutch_on)
					flag_ac_delay_armed = 1;
				maf_diagcps = maf;
			} else if (!cp_diag_step_req) {
				t = clamp_u16(add_u16_sat(cp_flow_scale_clamp(util_maf_corr_div_map(cps_flow_map_lookup())), c_cppwm_diagcps_maf), 0, 0x0FFF);
				if (t > cppwm) {
					cppwm = add_u16_sat(cppwm, c_lgrd_cppwm_pos_diagcps);
					if (cppwm > 0x0FFF)
						cppwm = 0x0FFF;
				} else
					cppwm = t;
				if ((maf_diagcps_sample = maf) <= sub_u16_sat(maf_diagcps, c_maf_diagcps)) {
					b_FD96_9 = 0;
					b_FD96_0 = 1;
					if (flag_igk_on) {
						fmon_report(FMON_REC(FLT_125), c_6DB4C);
						flt_cp_purge_flow = fmon_fault_active;
						if (FMON(FLT_125).st & FMON_ST_TESTED)
							FLT_CLR(fault_bits_1, FLT_125);
					} else
						fmon_fault_type = 0;
					FLT_CLR(fault_bits_2, FLT_125);
					v_40574 = lam_mv_dif_cp_abs;
					diagcps_saved_lam_limit = c_lam_mv_dif_cp_diagcps;
					v_40578 = sum_diag_diagcps;
					diagcps_saved_sum_limit = c_sum_diagcps_max;
					v_4057C = maf_diagcps_sample;
					diagcps_saved_maf_limit = sub_u16_sat(maf_diagcps, c_maf_diagcps);
				}
			} else {
				b_FD96_9 = 0;
				b_FD96_0 = 1;
				fmon_fault_type = 8;
				if (flag_igk_on) {
					fmon_report(FMON_REC(FLT_125), c_6DB4C);
					flt_cp_purge_flow = fmon_fault_active;
					if (FMON(FLT_125).st & FMON_ST_TESTED)
						FLT_CLR(fault_bits_1, FLT_125);
				} else
					fmon_fault_type = 0;
				v_40574 = lam_mv_dif_cp_abs;
				diagcps_saved_lam_limit = c_lam_mv_dif_cp_diagcps;
				v_40578 = sum_diag_diagcps;
				diagcps_saved_sum_limit = c_sum_diagcps_max;
				v_4057C = maf_diagcps_sample;
				diagcps_saved_maf_limit = sub_u16_sat(maf_diagcps, c_maf_diagcps);
			}
		}
	} else {
		ds2_session_active = 0;
		b_FD96_2 = 1;
		cp_diag_step_req = 0;
		diagcps_timer = c_t_dly_diagcps;
		b_FD96_13 = 0;
	}
}

extern uint8 x_E33B;
extern uint16 abs_s16_to_u16(sint16 x), f_515C2(uint16 a, uint16 b);
/* cps_diag_stuck_check: canister purge diagnosis, the step before cps_diag_flow_check (037 twin at 0x217C4). While the pass count sum_cppwm_diagcps
   is below c_sum_cppwm_diagcps_max and the test conditions hold (cps_diag_tco_cond, |idle_rpm_err| below c_n_dif_diagcps, maf_high_byte below c_maf_max_diagcps,
   and ds2_act_purge_state == 1 if any of vanos_in_timer_done / vanos_ex_timer_done / flag_iga_overrun_act), b_FD96_13 runs the test: start (diagcps_timer =
   c_t_diagcps_n_2, cppwm cppwm limited to 0x0FFF, the two timers t_diagcps_n_3 / t_diagcps_n_1, the n_engine reference n_diagcps),
   then the cppwm ramp after t_diagcps_n_3 and the engine-speed check that counts sum_diag_diagcps, and the end when t_diagcps_n_1
   runs out (sum_cppwm_diagcps counts). Otherwise the test is reset (diagcps_timer = c_t_dly_diagcps). When sum_diag_diagcps reaches
   c_sum_diagcps_max it reports FLT_125 and writes the freeze frame with lambda, diagnostic sum and airflow data (ds2_act_purge_state == 1 only sets b_FD96_0).
   Twin evidence for 037: the survey listed none, because the 037 code is carved as data. In both link orders it
   sits between cps_diag_tco_cond and cps_diag_flow_check (037 0x219D2); 037 0x217C4-0x219D2 (d_217C4 .. f37_21986) is 526
   bytes like 0x1F656-0x1F864 and decodes to the same 161 instructions, every one the same up to the address
   maps (calls of the cps_diag_tco_cond, abs_s16_to_u16, add_u16_sat, f_515C2, cps_flow_map_lookup, util_maf_corr_div_map, cp_flow_scale_clamp, sub_u16_sat and
   fmon_report pairs, the FLT_125 mask 0xFF7F of fault 119). */
extern uint16 n_diagcps; /* 430069: 0x40748 */
extern uint16 t_diagcps_n_1; /* 430069: 0x40746 */
extern const uint16 c_n_dif_diagcps; /* 430069: 0x70796 */
extern const uint16 c_cppwm_diagcps_n; /* 430069: 0x700DA */
extern const uint16 c_t_diagcps_n_1; /* 430069: 0x70870 */
extern const uint16 c_n_diagcps; /* 430069: 0x70792 */
extern const uint8 c_sum_cppwm_diagcps_max; /* 430069: 0x70C5A */
extern const uint8 c_maf_max_diagcps; /* 430069: 0x70BCD */
extern const uint8 c_t_diagcps_n_2; /* 430069: 0x70C86 */
extern const uint8 c_t_diagcps_n_3; /* 430069: 0x70C87 */
extern bit b_FD96_12;
#define F1F656_FRAME() \
	v_40574 = lam_mv_dif_cp_abs; \
	diagcps_saved_lam_limit = c_lam_mv_dif_cp_diagcps; \
	v_40578 = sum_diag_diagcps; \
	diagcps_saved_sum_limit = c_sum_diagcps_max; \
	v_4057C = 0; \
	diagcps_saved_maf_limit = 0xFFFF
void cps_diag_stuck_check(void) /* 430069: 0x1F656; name inferred */
{
	if (sum_cppwm_diagcps < c_sum_cppwm_diagcps_max) {
		if (cps_diag_tco_cond() && abs_s16_to_u16(idle_rpm_err) < c_n_dif_diagcps && maf_high_byte < c_maf_max_diagcps
		    && (!(vanos_in_timer_done || vanos_ex_timer_done || flag_iga_overrun_act) || ds2_act_purge_state == 1)) {
			if (b_FD96_13) {
				if (!b_FD96_2 && !cp_diag_step_req) {
					b_FD96_2 = 1;
					cp_diag_step_req = 0;
					diagcps_timer = c_t_diagcps_n_2;
					cppwm = f_515C2(add_u16_sat(cppwm, c_cppwm_diagcps_n), 0, 0x0FFF);
					t_diagcps_n_3 = c_t_diagcps_n_3;
					t_diagcps_n_1 = c_t_diagcps_n_1;
					ds2_session_active = 1;
					x_E3A8 = 0;
					x_E3AA = 0;
					if (flag_ac_delay_armed && !flag_ac_clutch_on)
						flag_ac_delay_armed = 0;
					if (!flag_ac_delay_armed && flag_ac_clutch_on)
						flag_ac_delay_armed = 1;
					n_diagcps = n_engine;
				} else {
					if (t_diagcps_n_1 > 0)
						t_diagcps_n_1--;
					if (!cp_diag_step_req) {
						if (t_diagcps_n_3 > 0)
							t_diagcps_n_3--;
						else
							cppwm = cp_flow_scale_clamp(util_maf_corr_div_map(cps_flow_map_lookup()));
						if (!b_FD96_12 && sub_u16_sat(n_engine, n_diagcps) >= c_n_diagcps) {
							sum_diag_diagcps++;
							b_FD96_12 = 1;
						}
					} else if (t_diagcps_n_1 == 0) {
						sum_cppwm_diagcps++;
						b_FD96_12 = 0;
						b_FD96_2 = 0;
						cp_diag_step_req = 0;
						diagcps_timer = 0;
					}
				}
			}
		} else {
			ds2_session_active = 0;
			b_FD96_2 = 1;
			cp_diag_step_req = 0;
			diagcps_timer = c_t_dly_diagcps;
			b_FD96_13 = 0;
			b_FD96_12 = 0;
		}
		if (sum_diag_diagcps >= c_sum_diagcps_max) {
			sum_cppwm_diagcps++;
			if (ds2_act_purge_state != 1) {
				b_FD96_8 = 1;
				b_FD96_2 = 0;
				cp_diag_step_req = 0;
				diagcps_timer = 0;
				if (ds2_act_purge_state != 1)
					b_FD96_10 = 1;
				ds2_session_active = 0;
				if (flag_igk_on) {
					fmon_report(FMON_REC(FLT_125), c_6DB4C);
					flt_cp_purge_flow = fmon_fault_active;
					if (FMON(FLT_125).st & FMON_ST_TESTED)
						FLT_CLR(fault_bits_1, FLT_125);
				} else
					fmon_fault_type = 0;
				FLT_CLR(fault_bits_2, FLT_125);
				F1F656_FRAME();
			} else {
				b_FD96_8 = 0;
				b_FD96_0 = 1;
			}
		}
	} else if (ds2_act_purge_state != 1) {
		b_FD96_8 = 0;
		b_FD96_9 = 1;
		ds2_session_active = 0;
		b_FD96_2 = 1;
		cp_diag_step_req = 0;
		diagcps_timer = c_t_dly_diagcps;
		b_FD96_13 = 0;
		F1F656_FRAME();
	} else {
		b_FD96_8 = 0;
		b_FD96_0 = 1;
	}
}
