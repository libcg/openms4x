/* dmtl.c - DMTL evaporative leak test */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "ds2.h"
#include "e4bc.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

inline bit nzw(uint16 x) { return x != 0; }

/* near-page lambda lookup tables (DPP1 page, relocated in 430037) */






extern const sint16 c_thd_cur_dmtl_dif_fuc;          /* 430069: 0x70E80 */
extern const sint16 c_thd_cur_dmtl_dif_refu;         /* 430069: 0x70E82 */
extern const sint8 c_fco_diag_max;                   /* 430069: 0x70E28 */
extern const sint8 c_fco_diag_min;                   /* 430069: 0x70E29 */
extern const sint8 c_ftl_dec_ftl_diag_min;           /* 430069: 0x70E2A */
extern const sint8 c_ftl_diag_min;                   /* 430069: 0x70E2B */
extern const sint8 c_tam_dmtl_max;                   /* 430069: 0x70E32 */
extern const sint8 c_tam_dmtl_min;                   /* 430069: 0x70E33 */
extern const uint16 c_amp_dmtl_max;                  /* 430069: 0x700C6 */
extern const uint16 c_crlc_cur_dmtl_fil;             /* 430069: 0x700E6 */
extern const uint16 c_crlc_cur_dmtl_fil_lim;         /* 430069: 0x700E8 */
extern const uint16 c_crlc_cur_dmtl_fil_refu;        /* 430069: 0x700EA */
extern const uint16 c_crlc_vb_dmtl_fil;              /* 430069: 0x70104 */
extern const uint16 c_crlc_vb_dmtl_fil_lim;          /* 430069: 0x70106 */
extern const uint16 c_cur_dmtl_dif_cur_dmtl_stat;    /* 430069: 0x7010A */
extern const uint16 c_cur_dmtl_ref_dif_max;          /* 430069: 0x7010C */
extern const uint16 c_cur_dmtl_ref_leak_max;         /* 430069: 0x7010E */
extern const uint16 c_cur_dmtl_ref_leak_min;         /* 430069: 0x70110 */
extern const uint16 c_cur_dmtl_ref_ofs;              /* 430069: 0x70112 */
extern const uint16 c_dist_refu_rough_leak_susp_min; /* 430069: 0x7012C; name inferred */
extern const uint16 c_ena_fco_diag;                  /* 430069: 0x70680 */
extern const uint16 c_fac_t_cur_dmtl_stat_len;       /* 430069: 0x70692 */
extern const uint16 c_ftl_diag_max;                  /* 430069: 0x7069C */
extern const uint16 c_lam_mv_dif_cp_dmtl_max;        /* 430069: 0x70710 */
extern const uint16 c_t_ast_dmtl_max;                /* 430069: 0x70844 */
extern const uint16 c_t_cur_dmtl_rough_leak_max;     /* 430069: 0x70860 */
extern const uint16 c_t_cur_dmtl_rough_leak_min;     /* 430069: 0x70862 */
extern const uint16 c_t_cur_dmtl_stat;               /* 430069: 0x70864 */
extern const uint16 c_t_dly_cur_dmtl_dif_mes;        /* 430069: 0x70874 */
extern const uint16 c_t_dly_det_refu;                /* 430069: 0x70876 */
extern const uint16 c_t_dly_fuc_can_off;             /* 430069: 0x70884; name inferred */
extern const uint16 c_t_dly_fuc_can_on;              /* 430069: 0x70886 */
extern const uint16 c_t_dmtl_eol_max;                /* 430069: 0x7089E */
extern const uint16 c_t_dmtl_max;                    /* 430069: 0x708A0 */
extern const uint16 c_t_dmtl_rough_leak_test;        /* 430069: 0x708A2 */
extern const uint16 c_t_dmtl_small_leak_test;        /* 430069: 0x708A4 */
extern const uint16 c_t_es_dmtl_min;                 /* 430069: 0x708B2 */
extern const uint16 c_t_es_sub_dmtl;                 /* 430069: 0x708B8 */
extern const uint16 c_t_ref_leak_mes_max;            /* 430069: 0x708F6 */
extern const uint16 c_t_ref_leak_mes_rep_max;        /* 430069: 0x708F8 */
extern const uint16 c_t_ref_test_rough_leak;         /* 430069: 0x708FA */
extern const uint16 c_t_vb_dly_dmtl;                 /* 430069: 0x7091E */
extern const uint16 c_thd_cur_dmtl_dif_mes;          /* 430069: 0x70944 */
extern const uint16 c_trt_dmtl_eol_max;              /* 430069: 0x709D2 */
extern const uint16 c_v_dmtl_max_diag;               /* 430069: 0x709DC */
extern const uint16 c_vb_dmtl_dif;                   /* 430069: 0x709F8 */
extern const uint16 c_cur_dmtl_cor_fil_ofs_amp;      /* 430069: 0x70E3E */
extern const uint8 c_6E1DC[];
extern const uint8 c_cod_2_dmtl;                     /* 430069: 0x70B13 */
extern const uint8 c_cod_dmtl;                       /* 430069: 0x70B14 */
extern const uint8 c_cod_hdmtl;                      /* 430069: 0x70B15 */
extern const uint8 c_ftl_dmtl_max;                   /* 430069: 0x70B92 */
extern const uint8 c_ftl_dmtl_min;                   /* 430069: 0x70B93 */
extern const uint8 c_hys_ftl_dmtl;                   /* 430069: 0x70B94 */
extern const uint8 c_r_dmtl;                         /* 430069: 0x70C4A */
extern const uint8 c_sum_cnl_rough_leak_mes_fuc_max; /* 430069: 0x70C57 */
extern const uint8 c_sum_cnl_small_leak_mes_max;     /* 430069: 0x70C58 */
extern const uint8 c_sum_cnl_small_leak_mes_max_h;   /* 430069: 0x70C59 */
extern const uint8 c_sum_ena_rough_leak_max;         /* 430069: 0x70C5E */
extern const uint8 c_sum_ena_rough_leak_test_max;    /* 430069: 0x70C5F */
extern const uint8 c_sum_ena_small_leak_test_max;    /* 430069: 0x70C60 */
extern const uint8 c_sum_rep_rough_leak_mes_fuc_max; /* 430069: 0x70C6A */
extern const uint8 c_t_dly_dmtls;                    /* 430069: 0x70C8B */
extern const uint8 c_t_dly_es_pwl;                   /* 430069: 0x70C8C */
extern const uint8 c_t_dly_igk_ftl;                  /* 430069: 0x70C8F */
extern const uint8 c_t_dly_req_pwl_dmtl;             /* 430069: 0x70C90 */
extern const uint8 c_tco_st_dmtl_min;                /* 430069: 0x70D16 */
extern const uint8 c_vb_dmtl_asa_max;                /* 430069: 0x70D81 */
extern const uint8 c_vb_dmtl_asa_min;                /* 430069: 0x70D82 */
extern const uint8 c_vb_dmtl_max;                    /* 430069: 0x70D83 */
extern const uint8 c_vb_dmtl_min;                    /* 430069: 0x70D84 */
extern const uint8 c_vs_dmtl_max;                    /* 430069: 0x70DC5 */
extern const uint8 c_vs_ftl_diag_max;                /* 430069: 0x70DC6 */
extern const uint8 c_vs_fuc_can_min;                 /* 430069: 0x70DC7 */
extern uint16 v_u16_40558;
extern uint32 vl_41B50, vl_41B54, vl_41B58, vl_41B60;
extern volatile uint16 dist_dmtl; /* 430069: 0x41B5C */
extern volatile uint16 vb_dmtl_fil; /* 430069: 0x41B62 */

extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint8 add_u8_sat(uint8 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint16 tab_curve_near_u16(uint16 t, uint8 x);

/* calibration objects for the cppwm / vb correction (cal-area axis/curve descriptors) */
/* hold timer: a word counter in 430069, a byte counter with its own reload constants in 430037 */
#if SW_GEN < 430055
#define LAM_HOLD     v37_4045B
#define LAM_HOLD_OFF c37_70D00
#define LAM_HOLD_ON  c37_70D01
extern const uint8 c37_70D00, c37_70D01;
#endif
#if SW_GEN >= 430055 && SW_GEN < 430056
#define LAM_HOLD     v55_40491
#define LAM_HOLD_OFF c55_70C22
#define LAM_HOLD_ON  c55_70C21
extern uint8 v55_40491;
extern const uint8 c55_70C22, c55_70C21;
#endif
#if SW_GEN >= 430056 && SW_GEN < 430064
#if SW_VARIANT_70
#define LAM_HOLD     v70_40497
#define LAM_HOLD_OFF c70_70C2B
#define LAM_HOLD_ON  c70_70C2A
extern uint8 v70_40497;
extern const uint8 c70_70C2B, c70_70C2A;
#else
#define LAM_HOLD     v56_40496
#define LAM_HOLD_OFF c_t_dly_fuc_can_on_v56
#define LAM_HOLD_ON  c_t_dly_fuc_can_off_v56
extern uint8 v56_40496;
extern const uint8 c56_70C24, c56_70C23;
#endif
#endif
#if SW_GEN >= 430064
#define LAM_HOLD     v_41B6C
#define LAM_HOLD_OFF c_t_dly_fuc_can_on
#define LAM_HOLD_ON  c_t_dly_fuc_can_off
#endif

/* Snapshot lam_mv_dif_cp high byte into v_40130 and cp_phase_timer into t_cp. */
void dmtl_lam_diff_snapshot(void) /* 430069: 0x2005C */
{
    v_40130 = lam_mv_dif_cp >> 8;
    t_cp = cp_phase_timer;
}

void dmtl_main(void) /* 430069: 0x46F40 */
{
    sint8 s;
#if SW_GEN >= 430055
    uint16 t;
#endif

    if (flag_igk_on && opst_stop && (c_cod_dmtl == 4 || c_cod_dmtl == 8)) {
        lv_dmtl_pump_on = 0;
        b_FDCE_2 = 0;
        if (!ds2_act_dmtl_pump_ovr)
            b_FDCC_2 = 0;
        lv_dmtls_on = 0;
        dmtl_valve_cmd = 0;
        if (!ds2_act_dmtl_valve_ovr)
            dmtl_valve_out = 0;
        dmtl_fsm_state = 0;
    }
    if (c_cod_dmtl == 0 && !ds2_act_dmtl_pump_ovr && !ds2_act_dmtl_valve_ovr)
        t_dly_ena_dr_dmtl = c_t_ena_dr_dmtl_max;
#if SW_GEN < 430055   /* 430037: the whole check only runs with opst_stop and opst_start clear */
    if (v_404AC == 0 && v_404AD == 0 && !opst_stop && !opst_start) {
        {
#endif
#if SW_GEN >= 430055 && SW_GEN < 430066   /* 430056: else clears lv_hdmtl_on/b_FDCC_4 when opst_stop || opst_start */
    if (v_404AC == 0 && v_404AD == 0) {
        if (!opst_stop && !opst_start) {
            {
#endif
#if SW_GEN >= 430066
    if (v_404AC == 0 && v_404AD == 0) {
        if (flag_igk_on) {
#endif
            fco_av_dmtl = v_40702 - v_41B34;
            lv_ena_ftl_diag = !b_FDC6_0;
            lv_fco_h_ftl = fco_av_dmtl > c_ftl_diag_max;
            if (lv_fco_h_ftl || (lv_clr_fsp_dmtl && b_FD56_5)) {
                lv_clr_ftl = 1;
                lv_clr_fsp_dmtl = 0;
            }
            b_FD56_5 = lv_clr_fsp_dmtl;
            lv_clr_ftl &= !b_FD64_8;
            if (lv_ftl_dec || lv_ftl_inc || lv_refu_end) {
                b_FD64_9 = !b_FD60_7;
                b_FD60_7 = 1;
            } else {
                b_FD60_7 = 0;
                b_FD64_9 = 0;
            }
            if (dmtl_run_inhibit && (dmtl_ref_phase_en || b_FD58_9)) {
                b_FD64_10 = !b_FD60_8;
                b_FD60_8 = 1;
            } else {
                b_FD60_8 = 0;
                b_FD64_10 = 0;
            }
            if (lv_clr_ftl && dmtl_run_inhibit) {
                b_FD64_8 = !b_FD60_1;
                b_FD60_1 = 1;
            } else {
                b_FD64_8 = 0;
                b_FD60_1 = 0;
            }
            lv_rd_ftl = b_FD64_8 || b_FD64_9 || b_FD64_10 || lv_ftl_diag;
            if (lv_ena_fco_diag && !lv_clr_ftl) {
                lv_ftl_diag = !b_FD60_3;
                b_FD60_3 = 1;
            } else {
                b_FD60_3 = 0;
                lv_ftl_diag = 0;
            }
            if (lv_rd_ftl || lv_clr_ftl || (!lv_refu_end && lv_ftl_dyn)) {
                lv_ena_ftl_ini = 1;
                ftl_ini = can_rx_fuel_level;
                v_41B34 = v_40702;
                fco_av_dmtl = v_40702 - v_41B34;
            } else
                lv_ena_ftl_ini = 0;
        }
#if SW_GEN >= 430066
        if (!opst_stop && !opst_start) {
#else
        {
#endif
            if (dmtl_run_inhibit && vs < c_vs_ftl_diag_max) {
                if (t_dly_stop_refu == 0) {
#if SW_GEN >= 430066
                    if (!lv_refu_rls_diag) {
                        v_404BC = can_rx_fuel_level;
                        v_41B36 = v_40702;
                        lv_ftl_dec = 0;
                        lv_ftl_inc = 0;
                        v_404B6 = 0;
                    }
                    lv_refu_rls_diag = 1;
#else   /* 430037/430056 restart the reference every time */
                    lv_refu_rls_diag = 1;
                    v_404BC = can_rx_fuel_level;
                    v_41B36 = fco_av_dmtl;
                    lv_ftl_dec = 0;
                    lv_ftl_inc = 0;
                    v_404B6 = 0;
#endif
                } else
                    t_dly_stop_refu--;
            } else
                t_dly_stop_refu = c_t_dly_stop_refu;
            lv_refu_rls_diag &= !((!dmtl_run_inhibit | flag_vs_valid) | b_FD60_2);
            b_FD60_2 = dmtl_run_inhibit && vs >= c_vs_ftl_diag_max;
            lv_refu_end = !lv_refu_rls_diag && lv_ftl_dyn;
            if (flag_vs_valid || !lv_ena_ftl_diag) {
                v_404B8 = 0;
                v_404BC = 0;
                v_404B7 = 0;
            }
            if (lv_refu_rls_diag) {
                v_404B8 = can_rx_fuel_level;
#if SW_GEN >= 430066
                s = clamp_s16((sint16)(((sint32)v_40702 - (sint32)v_41B36) * 34 / 512), -128, 127);
#else   /* 430037/430056: difference of the two scaled values instead of the scaled difference */
                s = sub_s8_sat(sat_u16_u8(mul_u16_shr9_sat(fco_av_dmtl, 0x22)), (uint16)sat_u16_u8(mul_u16_shr9_sat(v_41B36, 0x22)));
#endif
                if (s == 128)
                    s++;
                s = add_s8_sat(v_404BC, (sint8)-s);
                if (s == 128)
                    s++;
                v_404B7 = add_s8_sat(v_404B8, (sint8)-s);
            }
            lv_ftl_inc_igk_on = !flag_vs_valid && lv_ena_ftl_diag && v_404B7 > c_ftl_diag_min;
            lv_ftl_dec_igk_on = !flag_vs_valid && lv_ena_ftl_diag && v_404B7 < c_ftl_dec_ftl_diag_min;
            lv_ftl_dyn = lv_ftl_inc_igk_on || lv_ftl_dec_igk_on;
            if (!dmtl_ref_phase_en && !b_FD58_9 && dmtl_run_inhibit) {
                lv_ftl_dif_ign_off = !b_FD5E_15;
                b_FD5E_15 = 1;
            } else {
                b_FD5E_15 = 0;
                lv_ftl_dif_ign_off = 0;
            }
            if ((dmtl_run_inhibit && b_FD60_4) || (lv_clr_ftl && lv_ftl_dif_ign_off))
                v_404BA = can_rx_fuel_level;
            b_FD60_4 = dmtl_run_inhibit;
            if (lv_ftl_dif_ign_off) {
                v_404BB = can_rx_fuel_level;
                v_404B6 = sub_s8_sat(v_404BB, v_404BA);
                lv_ftl_inc = lv_ena_ftl_diag && v_404B6 > c_ftl_diag_min;
                lv_ftl_dec = lv_ena_ftl_diag && v_404B6 < c_ftl_dec_ftl_diag_min;
            }
            b_FD60_12 = dmtl_run_inhibit & !b_FD60_5;
            b_FD60_5 = dmtl_run_inhibit;
            b_FD60_15 = !b_FD60_6 & lv_refu_rls_diag;
            b_FD5E_3 = b_FD60_6 & !lv_refu_rls_diag;
            b_FD60_6 = lv_refu_rls_diag;
            b_FD60_0 = (!lv_ftl_inc && b_FD60_12) || (!lv_ftl_inc_igk_on && b_FD5E_3);
            lv_refu_1 |= lv_ftl_inc_igk_on | lv_ftl_inc | lv_fco_h_ftl;
            lv_refu_1 &= !(dmtl_ref_phase_en | dmtl_fault_latched | b_FD60_0);
            lv_refu_val_1 |= lv_ftl_inc_igk_on | lv_ftl_inc | lv_fco_h_ftl | b_FD60_0;
            lv_refu_val_1 &= !(b_FD60_15 | (dmtl_ref_phase_en | dmtl_fault_latched));
            lv_refu = lv_ena_ftl_diag & lv_refu_1;
            b_FD66_1 = 0;
            if (lv_ena_ftl_diag && lv_refu_val_1) {
                if (!lv_refu_val)
                    b_FD66_1 = 1;
                lv_refu_val = 1;
            } else
                lv_refu_val = 0;
            lv_ena_fco_diag = dmtl_run_inhibit && (!lv_ftl_dyn || lv_refu_end) && fco_av_dmtl > c_ena_fco_diag && lv_ena_ftl_diag;
            if (lv_ftl_diag && lv_ena_ftl_diag) {
                s = sub_s8_sat(ftl_ini, can_rx_fuel_level);
                if (s == 128)
                    s++;
                v_404B5 = add_s8_sat(sat_u16_u8(mul_u16_shr9_sat(fco_av_dmtl, 0x22)), (sint8)-s);
                lv_fco_diag_max = v_404B5 > c_fco_diag_max;
                lv_fco_diag_min = v_404B5 < c_fco_diag_min;
            } else {
                lv_fco_diag_min = 0;
                lv_fco_diag_max = 0;
            }
            if (flag_igk_on) {
                if (lv_ena_ftl_diag) {
                    dmtl_ref_phase_en = 0;
                    if (lv_ftl_diag)
                        dmtl_fault_latched = lv_fco_diag_max || lv_fco_diag_min;
                } else
                    dmtl_ref_phase_en = 1;
            }
            b_FD58_9 = 0;
            if (b_FD56_1 && ((c_cod_hdmtl & 1) == 1 ||
                    (((add_u8_sat(ctr_ena_rough_leak_1, 1) >= c_sum_ena_rough_leak_max || lv_ena_osc_rough_leak_mes || lv_ena_osc_small_leak_mes) &&
                      (b_FD1E_9 && !b_FD54_11 ? t_es : c_t_es_sub_dmtl) >= c_t_es_dmtl_min) || lv_ena_small_leak_refu) &&
                    (b_FD2C_15 || tco_st >= c_tco_st_dmtl_min) &&
                    ((!lv_ftl_dmtl_min && dmtl_run_inhibit) || dmtl_ref_phase_en || dmtl_fault_latched))) {
                lv_hdmtl_on = 1;
                if (!b_FD90_3)
                    b_FDCC_4 = 1;
            } else {
                lv_hdmtl_on = 0;
                if (!b_FD90_3)
                    b_FDCC_4 = 0;
            }
#if SW_GEN < 430055
        }
#endif
#if SW_GEN >= 430055 && SW_GEN < 430066
            }
        } else {
            lv_hdmtl_on = 0;
            if (!b_FD90_3)
                b_FDCC_4 = 0;
        }
#endif
#if SW_GEN >= 430066
        } else {
            lv_hdmtl_on = 0;
            if (!b_FD90_3)
                b_FDCC_4 = 0;
        }
#endif
    }
    if (v_404AD == 0) {
        lv_cps_closed = b_FD94_8;
        if (dmtl_eol_test_req) {
            if (++v_41B64 > c_t_dmtl_eol_max || (!opst_stop && !opst_start) || (!lv_dmtl_eol && !flag_igk_on)) {
                dmtl_timeout();
                dmtl_diag_result = 2;
                ds2_reset_dmtl_eol_test();
            }
        }
        b_FD60_13 = flag_igk_on && !b_FD58_10;
        b_FD58_10 = flag_igk_on;
        if (lv_dmtl_act) {
            if (!lv_vb_dmtl_fil) {
                vb_dmtl_fil = vb << 8;
                v_41B60 = 0x8000;
                lv_vb_dmtl_fil = 1;
                t_dly_dmtls = c_t_dly_dmtls;
            } else {
                if (t_dly_dmtls == 0)
                    vl_41B60 = lerp_u16_q16(vl_41B60, vb << 8, c_crlc_vb_dmtl_fil);
                else {
                    t_dly_dmtls--;
                    vl_41B60 = lerp_u16_q16(vl_41B60, vb << 8, c_crlc_vb_dmtl_fil_lim);
                }
                if (dmtl_fsm_state == 2 || dmtl_fsm_state == 3 || dmtl_fsm_state == 4 || dmtl_fsm_state == 5 || dmtl_fsm_state == 6) {
                    if (absdiff_u16(vb_dmtl_fil, vb_dmtl_ref) > c_vb_dmtl_dif)
                        lv_vb_dif_max = 1;
                }
            }
        }
        fac_cur_dmtl = tab_dcurve_w_u8(c_6E1DC, vb_dmtl_fil);
    }
    v_dmtl = ADC_VALUE(adc_v_dtml);
    cur_dmtl = muldiv_u16_sat(v_dmtl, 0x1009, c_r_dmtl);
    cur_dmtl_cor = mul_u16_shr8_sat_b(cur_dmtl, fac_cur_dmtl << 1);
    if (b_FDCE_2 && v_dmtl > c_v_dmtl_max_diag) {
        if (dmtl_voltage_diag_timer == 0) {
            fmon_fault_type = 1;
            if (fmon_obd_cycle_en) {
                fmon_report_notype(FMON_REC(FLT_152), c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl);
                flt_dmtl_pump_stage = fmon_fault_active;
                if (FMON(FLT_152).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_152);
            } else {
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_152), c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl);
                flt_dmtl_pump_stage = fmon_fault_active;
                if (FMON(FLT_152).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_152);
                fmon_obd_cycle_en = 0;
            }
        } else
            dmtl_voltage_diag_timer--;
    } else
        dmtl_voltage_diag_timer = c_t_v_dmtl_max_diag;
    if (lv_dmtl_act) {
        if (!lv_cur_dmtl_cor_fil) {
            vl_41B50 = 0;
            vl_41B54 = 0;
            vl_41B58 = 0;
            lv_cur_dmtl_cor_fil = 1;
            t_dly_det_refu = c_t_dly_det_refu;
        } else {
            vl_41B50 = lerp_u16_q16(vl_41B50, cur_dmtl_cor, t_dly_dmtls == 0 ? c_crlc_cur_dmtl_fil : c_crlc_cur_dmtl_fil_lim);
            vl_41B54 = lerp_u16_q16(vl_41B54, cur_dmtl_cor, c_crlc_cur_dmtl_fil_lim);
            if (lv_dmtls_on && lv_dmtl_pump_on) {
                if (t_dly_det_refu > 0)
                    t_dly_det_refu--;
            } else
                t_dly_det_refu = c_t_dly_det_refu;
            vl_41B58 = lerp_u16_q16(vl_41B58, cur_dmtl_cor_fil_refu, t_dly_det_refu == 0 ? c_crlc_cur_dmtl_fil_refu : c_crlc_cur_dmtl_fil_lim);
        }
    }

    if (v_404AD == 0) {
        b_FD60_10 = 0;
        if (dmtl_fsm_state == 1 || dmtl_fsm_state == 7) {
            if (c_t_dly_dmtls <= t_act_ref_leak_mes) {
                if (cur_dmtl_cor_fil_max > dmtl_pump_cur_adc)
                    ;
                else
                    cur_dmtl_cor_fil_max = dmtl_pump_cur_adc;
                if (cur_dmtl_cor_fil_min < dmtl_pump_cur_adc)
                    ;
                else
                    cur_dmtl_cor_fil_min = dmtl_pump_cur_adc;
                cur_dmtl_ref_dif_max = sub_u16_sat(cur_dmtl_cor_fil_max, cur_dmtl_cor_fil_min);
                if (cur_dmtl_ref_dif_max > c_cur_dmtl_ref_dif_max) {
                    if (!lv_cur_dmtl_ref_dif_max) {
                        b_FD60_10 = 1;
                        if (++ctr_cur_dmtl_ref_dif_max < 1)
                            ctr_cur_dmtl_ref_dif_max = 0xFFFF;
                        if (++ctr_cnl_small_leak_mes < 1)
                            ctr_cnl_small_leak_mes = 0xFF;
                    }
                    lv_cur_dmtl_ref_dif_max = 1;
                }
            } else
                cur_dmtl_cor_fil_max = cur_dmtl_cor_fil_min = dmtl_pump_cur_adc;
        }
        if (t_dly_det_refu == 0 && (dmtl_fsm_state == 2 || dmtl_fsm_state == 3 || dmtl_fsm_state == 4 || dmtl_fsm_state == 5 || dmtl_fsm_state == 6)) {
            cur_dmtl_cor_fil_refu_hpf = sub_u16_s16_sat(cur_dmtl_cor_fil_refu, cur_dmtl_cor_fil_refu_fil);
            if (cur_dmtl_cor_fil_refu_hpf > c_thd_cur_dmtl_dif_refu)
                lv_det_refu = 1;
            else if (!dmtl_eol_test_req && cur_dmtl_cor_fil_refu_hpf < c_thd_cur_dmtl_dif_fuc)
                lv_det_fuc_open = 1;
        }
        b_FD62_0 = 0;
        if (lv_dmtls_on && lv_dmtl_pump_on && !lv_dr_dmtl_pump && !dmtl_eol_test_req && t_dly_det_refu == 0) {
            if (dmtl_pump_cur_adc > cur_dmtl_cor_fil_mes_max)
                cur_dmtl_cor_fil_mes_max = dmtl_pump_cur_adc;
            if (sub_u16_sat(cur_dmtl_cor_fil_mes_max, dmtl_pump_cur_adc) > c_thd_cur_dmtl_dif_mes) {
                if (dmtl_current_diff_delay != 0) {
                    dmtl_current_diff_delay--;
                    if (dmtl_current_diff_delay == 0) {
                        lv_thd_cur_dmtl_dif_mes = 1;
                        b_FD62_0 = 1;
                        if (++ctr_cur_dmtl_ref_dif_max < 1)
                            ctr_cur_dmtl_ref_dif_max = 0xFFFF;
                        if (++ctr_cnl_small_leak_mes < 1)
                            ctr_cnl_small_leak_mes = 0xFF;
                    }
                }
            } else
                dmtl_current_diff_delay = c_t_dly_cur_dmtl_dif_mes;
        } else {
            dmtl_current_diff_delay = c_t_dly_cur_dmtl_dif_mes;
            cur_dmtl_cor_fil_mes_max = 0;
        }
        if (lv_rough_leak_susp_4) {
            dist_dmtl = 0;
            v_41B5E = 0;
            lv_dist_dmtl_min = 0;
        } else if (!lv_dist_dmtl_min) {
            dist_dmtl = add_u16_sat(v_411C0, v_41B5E);
            if (dist_dmtl > c_dist_refu_rough_leak_susp_min)
                lv_dist_dmtl_min = 1;
        }
        lv_rough_leak_susp_1 = 0;
        if (lv_dist_dmtl_min && (lv_refu_val || dmtl_ref_phase_en || dmtl_fault_latched)) {
            if (!b_FD66_6)
                lv_rough_leak_susp_1 = 1;
            b_FD66_6 = 1;
        } else
            b_FD66_6 = 0;
        lv_refu_dmtl &= !lv_rough_leak_susp_1;
#if SW_GEN >= 430055
        if ((lv_refu_dmtl |= lv_refu & b_FD66_1) || (!(!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15) && b_FD64_2))
            lv_rough_leak_susp_set = 0;
        if (!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15 && !dmtl_eol_test_req)
            lv_rough_leak_susp_set = 1;
        b_FD64_2 = lv_rough_leak_susp_1;
        if ((lv_rough_leak_susp_1 && lv_rough_leak_susp_set) || (!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15 && dmtl_eol_test_req)) {
#else   /* 430037 derives b37_FD62_14 here */
        lv_refu_dmtl |= lv_refu & b_FD66_1;
        if (lv_ftl_dmtl_max || ((c_cod_2_dmtl & 0x80) == 0x80 && v_41B3C < c_t_ast_dmtl_max))
            b37_FD62_14 = 1;
        else
            b37_FD62_14 = 0;
        if (dmtl_afterrun_req && b_FD56_15) {
            if (!dmtl_eol_test_req && !b37_FD62_14)
                lv_rough_leak_susp_set = 1;
        } else if (b_FD64_2 || lv_refu_dmtl)
            lv_rough_leak_susp_set = 0;
        b_FD64_2 = lv_rough_leak_susp_1;
        if ((lv_rough_leak_susp_1 && lv_rough_leak_susp_set) || (dmtl_afterrun_req && b_FD56_15 && dmtl_eol_test_req)) {
#endif
            lv_err_det_rough_leak_min = 1;
            b_FD66_0 = 1;
        } else
            b_FD66_0 = 0;
        lv_rough_leak_susp_2 = !dmtl_afterrun_req && b_FD56_15 && !DMTL_LEAK_DONE;
        if (b_FD66_0 || lv_rough_leak_susp_2) {
            if (!lv_cyc_rough_leak_mode6) {
                if (++ctr_rough_leak_mes < 1)
                    ctr_rough_leak_mes = 0xFFFF;
                v_40564 = v_41B0E;
                v_40566 = v_41B10;
                v_40570 = v_41B12;
                v_40572 = v_41B14;
            }
            lv_cyc_rough_leak_mode6 = 1;
        } else
            lv_cyc_rough_leak_mode6 = 0;
        if (lv_rough_leak_susp_2) {
            lv_rough_leak_susp_3 = 1;
            lv_err_det_rough_leak_min = 0;
            lv_refu_dmtl = 0;
            lv_rough_leak_susp_set = 0;
        } else
            lv_rough_leak_susp_3 = 0;
        b_FD58_6 = 0;
        if (lv_refu_dmtl || lv_rough_leak_susp_set) {
            if (!lv_dist_det_rough_leak)
                b_FD58_6 = 1;
            lv_dist_det_rough_leak = 1;
        } else if (lv_rough_leak_susp_1)
            lv_dist_det_rough_leak = 0;
        lv_rough_leak_susp_4 = b_FD58_6 || flag_vs_valid || lv_rough_leak_susp_3;
        b_FD68_1 = 0;
        if (!lv_ctr_cnl_small_leak_mes) {
            if ((sint16)ctr_cnl_small_leak_mes > (b_FD56_1 ? (sint16)c_sum_cnl_small_leak_mes_max_h : (sint16)c_sum_cnl_small_leak_mes_max)) {
                if (!lv_ctr_cnl_small_leak_mes) {
                    b_FD68_1 = 1;
                    lv_chk_dmtl_vld = 1;
                }
                lv_ctr_cnl_small_leak_mes = 1;
            }
        } else {
            ctr_cnl_small_leak_mes = 0;
            lv_ctr_cnl_small_leak_mes = 0;
        }
        b_FD68_2 = 0;
        if (lv_chk_dmtl_vld && !b_FD68_3)
            b_FD68_2 = 1;
        b_FD68_3 = lv_chk_dmtl_vld;
        b_FD68_4 = 0;
        if (dmtl_pump_on_req && !b_FD68_5)
            b_FD68_4 = 1;
        b_FD68_5 = dmtl_pump_on_req;
        if ((b_FD68_4 && !dmtl_pump_chk_done) || (b_FD68_1 && dmtl_pump_chk_done && lv_chk_dmtl_vld))
            lv_err_det_dmtl_max = 0;
        else if (dmtl_pump_chk_done && b_FD68_4)
            lv_err_det_dmtl_max = 1;
        if ((b_FD68_4 && !dmtl_ref_chk_done) || (b_FD68_1 && dmtl_ref_chk_done && lv_chk_dmtl_vld))
            lv_err_det_dmtl_min = 0;
        else if (dmtl_ref_chk_done && b_FD68_4)
            lv_err_det_dmtl_min = 1;
        if ((b_FD68_4 && !dmtl_leak_chk_done) || (b_FD68_1 && dmtl_leak_chk_done && lv_chk_dmtl_vld))
            lv_sdr_dmtl = 0;
        else if (dmtl_leak_chk_done && b_FD68_4)
            lv_sdr_dmtl = 1;
        if ((b_FD68_2 && !lv_ctr_cnl_small_leak_mes) ||
                (b_FD68_1 && b_FD68_2 && (dmtl_pump_chk_done || dmtl_ref_chk_done || dmtl_leak_chk_done) && b_FD68_4) ||
                (lv_ctr_cnl_small_leak_mes && (dmtl_pump_chk_done || dmtl_ref_chk_done || dmtl_leak_chk_done) && b_FD68_4))
            lv_err_sig_dmtl = 0;
        else if (b_FD68_1 && b_FD68_2)
            lv_err_sig_dmtl = 1;
        b_FD68_6 = 0;
        if (dmtl_pump_chk_done || dmtl_ref_chk_done || lv_sdr_dmtl) {
            if (!b_FD68_7)
                b_FD68_6 = 1;
            b_FD68_7 = 1;
        } else
            b_FD68_7 = 0;
        b_FD68_8 = 0;
        if (b_FD68_9 && !lv_err_sig_dmtl)
            b_FD68_8 = 1;
        b_FD68_9 = lv_err_sig_dmtl;
        b_FD68_10 = 0;
        if ((!lv_err_sig_dmtl && dmtl_pump_on_req) || (b_FD68_6 && lv_ctr_cnl_small_leak_mes) || (lv_err_sig_dmtl && lv_chk_dmtl_vld) || (b_FD68_8 && b_FD68_2)) {
            if (!b_FD68_11)
                b_FD68_10 = 1;
            b_FD68_11 = 1;
        } else
            b_FD68_11 = 0;
        if (b_FD68_10) {
            if (b_FD68_7 || lv_err_sig_dmtl) {
                if (lv_sdr_dmtl)
                    fmon_fault_type = 4;
                else if (lv_err_det_dmtl_min)
                    fmon_fault_type = 2;
                else if (lv_err_det_dmtl_max)
                    fmon_fault_type = 1;
                else if (lv_err_sig_dmtl)
                    fmon_fault_type = 8;
            } else
                b_FD56_0 = 1;
            v_404A4 = dmtl_ref_cur_lim >> 8;
            v_404A7 = (uint16)(dmtl_phase_tmr >> 4 < 0xFF ? dmtl_phase_tmr >> 4 : 0xFF);
            fmon_obd_cycle_en = 1;
            fmon_report_notype(FMON_REC(FLT_154), c_6DDCA, 1, 1);
            lv_err_dmtlm = fmon_fault_active;
            if (FMON(FLT_154).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_154);
            fmon_obd_cycle_en = 0;
            lv_cyc_dmtl = 1;
            v_4056C = ctr_cnl_small_leak_mes;
            v_4056E = b_FD56_1 ? (uint16)c_sum_cnl_small_leak_mes_max_h : (uint16)c_sum_cnl_small_leak_mes_max;
        }
        if (lv_cyc_rough_leak_mode6) {
            lv_cyc_rough_leak = 1;
            if (lv_err_det_rough_leak_min) {
                fmon_fault_type = 1;
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                b_FDC4_11 = fmon_fault_active;
                if (FMON(FLT_155).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_155);
                fmon_obd_cycle_en = 0;
            } else {
                FLT_CLR(fault_bits_2, FLT_155);
                if (nzw(FMON(FLT_155).flags & 1)) {
                    fmon_obd_cycle_en = 1;
                    fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                    b_FDC4_11 = fmon_fault_active;
                    if (FMON(FLT_155).st & FMON_ST_TESTED)
                        FLT_CLR(fault_bits_1, FLT_155);
                    fmon_obd_cycle_en = 0;
                    if (!lv_ena_small_leak_mes)
                        b_FD54_15 = 1;
                }
            }
        }
        lv_err_rough_leak = b_FDC4_11 && nzw(FMON(FLT_155).flags & 1);
        b_FD58_2 = 0;
        if (lv_cyc_small_leak_mode6) {
            if (!lv_cyc_small_leak) {
                b_FD58_2 = 1;
                v_40568 = dmtl_pump_cur_adc;
                v_4056A = dmtl_ref_cur_lim;
            }
            lv_cyc_small_leak = 1;
            if (lv_err_det_small_leak_min) {
                fmon_fault_type = 2;
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                b_FDC4_11 = fmon_fault_active;
                if (FMON(FLT_155).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_155);
                fmon_obd_cycle_en = 0;
            } else {
                FLT_CLR(fault_bits_2, FLT_155);
                if (nzw(FMON(FLT_155).flags & 3)) {
                    fmon_obd_cycle_en = 1;
                    fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                    b_FDC4_11 = fmon_fault_active;
                    if (FMON(FLT_155).st & FMON_ST_TESTED)
                        FLT_CLR(fault_bits_1, FLT_155);
                    fmon_obd_cycle_en = 0;
                    b_FD54_15 = 1;
                }
            }
        }
        lv_err_small_leak = b_FDC4_11 && nzw(FMON(FLT_155).flags & 2);
        if (flag_igk_on) {
            if (++ctr_t_dly_igk < 1)
                ctr_t_dly_igk = 0xFF;
        }
#if SW_GEN < 430066
        else
            ctr_t_dly_igk = 0;
#endif
        if (b_FDC6_0)
            dmtl_run_inhibit = 0;
        else if (ctr_t_dly_igk >= c_t_dly_igk_ftl)
            dmtl_run_inhibit = 1;
        if (dmtl_ref_phase_en) {
            lv_ftl_dmtl_min = 0;
            lv_ftl_dmtl_max = 0;
        } else if (add_u8_sat(c_ftl_dmtl_max, c_hys_ftl_dmtl) < can_rx_fuel_level) {
            lv_ftl_dmtl_max = 1;
            lv_ftl_dmtl_min = 0;
        } else {
            if (sub_u8_sat(c_ftl_dmtl_max, c_hys_ftl_dmtl) > can_rx_fuel_level)
                lv_ftl_dmtl_max = 0;
            if (sub_u8_sat(c_ftl_dmtl_min, c_hys_ftl_dmtl) > can_rx_fuel_level)
                lv_ftl_dmtl_min = 1;
            else if (add_u8_sat(c_ftl_dmtl_min, c_hys_ftl_dmtl) < can_rx_fuel_level)
                lv_ftl_dmtl_min = 0;
        }
        if (flt_cp_valve_stage || flt_cp_purge_flow || flt_dmtl_valve_stage || flt_dmtl_pump_stage) {
            lv_err_dr_dmtl = 1;
            lv_ena_leak_dmtl = 0;
        } else {
            lv_err_dr_dmtl = 0;
            lv_ena_leak_dmtl = 1;
        }
        if (vb > c_vb_dmtl_min && vb <= c_vb_dmtl_max) {
            t_vb_dly_dmtl = c_t_vb_dly_dmtl;
            b_FD68_0 = 1;
        } else if (t_vb_dly_dmtl == 0)
            b_FD68_0 = 0;
        else
            t_vb_dly_dmtl--;
        lv_ena_main_dmtl_fuc = (uint8)(FMON(FLT_155).st & 4) == 0 && ecu_sys_state == 4 && lv_ena_leak_dmtl && (lv_err_amp || amb_press > c_amp_dmtl_max) &&
            (can_rx_slot1_valid || c_conf_cru_main_swi != 0 || (tam_s8 > c_tam_dmtl_min && tam_s8 <= c_tam_dmtl_max)) &&
            (b_FD2C_15 || tco_st >= c_tco_st_dmtl_min) && lam_mv_dif_cp_latched_abs < c_lam_mv_dif_cp_dmtl_max &&
            (dmtl_ref_phase_en || dmtl_fault_latched || (dmtl_run_inhibit && !lv_ftl_dmtl_min)) && (flag_vs_valid || vs < c_vs_dmtl_max) &&
            v_400FD != 2 && !dmtl_eol_test_req && b_FD68_0;
        if (!lv_ftl_dmtl_max && (dmtl_run_inhibit || dmtl_ref_phase_en || dmtl_fault_latched) && v_41B3C >= c_t_ast_dmtl_max && lv_ena_main_dmtl_fuc)
            lv_ena_main_dmtl = 1;
        else {
            if (lv_ena_main_dmtl && !lv_cyc_rough_leak && !lv_cyc_small_leak)
                FLT_CLR(v_410F6, FLT_155);
            lv_ena_main_dmtl = 0;
        }
        if (lv_ena_main_dmtl && t_es_dmtl > c_t_es_dmtl_min) {
            if (!lv_ena_rough_leak_1) {
                if (++ctr_ena_rough_leak_1 < 1)
                    ctr_ena_rough_leak_1 = 0xFF;
            }
            lv_ena_rough_leak_1 = 1;
        } else
            lv_ena_rough_leak_1 = 0;
        lv_ena_rough_leak_2 = lv_ena_leak_dmtl && c_cod_dmtl == 2;
        lv_ena_rough_leak_3 = 0;
        if (lv_dmtl_act)
            b_FD5A_11 = 1;
        else {
            if (b_FD5A_11)
                lv_ena_rough_leak_3 = 1;
            b_FD5A_11 = 0;
        }
        if ((c_cod_2_dmtl & 2) != 2 && (((c_cod_2_dmtl & 4) == 4 && b_FD62_0) || b_FD60_10))
            lv_ena_osc_rough_leak_mes = 1;
        if ((lv_ena_rough_leak_1 && (ctr_ena_rough_leak_1 >= c_sum_ena_rough_leak_max || lv_ena_osc_rough_leak_mes)) || lv_ena_rough_leak_2) {
            lv_req_rough_leak = 1;
#if SW_GEN < 430055
            lv_ena_fuc = 0;
#endif
            ctr_cnl_rough_leak_mes_fuc = 0;
            ctr_rep_rough_leak_mes_fuc = 0;
        } else
            lv_req_rough_leak = 0;
        if ((c_cod_2_dmtl & 0x40) == 0x40) {
#if SW_GEN >= 430055   /* 430037: re-armed by b_FD60_14, no b_FD6A_0/1 edge */
            b_FD6A_0 = 0;
            if ((lv_refu && lv_refu_val) || (lv_err_det_rough_leak_min && lv_cyc_rough_leak_mode6)) {
                if (!b_FD6A_1)
                    b_FD6A_0 = 1;
                b_FD6A_1 = 1;
            } else
                b_FD6A_1 = 0;
#endif
            if (lv_ena_rough_leak_3 && (ctr_cnl_rough_leak_mes_fuc > c_sum_cnl_rough_leak_mes_fuc_max || ctr_rep_rough_leak_mes_fuc > c_sum_rep_rough_leak_mes_fuc_max))
                lv_ena_fuc = 0;
            else if (DMTL_PUMP_ON)
                lv_ena_fuc = 1;
        }
#if SW_GEN >= 430055
        b_FD6A_2 = lv_ena_fuc && lv_ena_main_dmtl_fuc && !lv_req_obd_diag;
#else
        b_FD6A_2 = lv_ena_fuc && lv_ena_main_dmtl_fuc;
#endif
        b_FD5E_4 = 0;
        if (lv_req_rough_leak || b_FD6A_2) {
            if (!lv_req_ena_rough_leak)
                lv_req_pwl_rough_leak = 1;
            lv_req_ena_rough_leak = 1;
        } else {
            if (lv_req_ena_rough_leak)
                b_FD5E_4 = 1;
            lv_req_ena_rough_leak = 0;
        }
        if (lv_ena_rough_leak_3)
            b_FD5A_15 = 1;
        if (lv_ena_rough_leak_2 || lv_ena_rough_leak_4)
            b_FD5A_15 = 0;
        if (b_FD5E_4 || lv_ena_rough_leak_3 || b_FD5A_15 || lv_ena_rough_leak_4)
            lv_req_pwl_rough_leak = 0;
        lv_req_cps_close_rough = lv_req_pwl_rough_leak && (lv_t_dly_dmtl_pwl || lv_ena_rough_leak_2);
        if (lv_req_cps_close_rough && lv_cps_closed) {
            if (!lv_ena_rough_leak_mes_only) {
                if (++ctr_ena_rough_leak_test_1 < 1)
                    ctr_ena_rough_leak_test_1 = 0xFF;
#if SW_GEN >= 430055   /* 430037 has no lv_req_obd_diag latch: counts unconditionally */
                if (!lv_req_rough_leak)
#endif
                {
                    if (++ctr_cnl_rough_leak_mes_fuc < 1)
                        ctr_cnl_rough_leak_mes_fuc = 0xFF;
                }
            }
            lv_ena_rough_leak_mes_only = 1;
        } else
            lv_ena_rough_leak_mes_only = 0;
        lv_ena_rough_leak_4 = c_cod_dmtl == 8 || b_FD60_13;
        if (lv_ena_rough_leak_3 || c_cod_dmtl == 8)
            ctr_ena_rough_leak_1 = 0;
        if (c_cod_dmtl == 4) {
            lv_dmtl_rst_rough_leak = 1;
            ctr_ena_small_leak_test_2 = 0;
            lv_ena_small_leak_refu = 0;
            b_FD5C_8 = 0;
            if (!dmtl_eol_test_req)
                b_FD5C_1 = 1;
        }
        if (lv_dmtl_rst_rough_leak || lv_ena_small_leak_refu)
            ctr_ena_rough_leak_test_1 = 0;
        if (lv_dmtl_rst_rough_leak || lv_ena_small_leak_refu_1)
            ctr_ena_small_leak_test_2 = 0;
        if (b_FD60_11 && !lv_ena_osc_small_leak_mes) {
            if (++ctr_ena_small_leak_test_2 < 1)
                ctr_ena_small_leak_test_2 = 0xFF;
        }
        if (lv_ena_small_leak_refu_2)
            b_FD5C_8 = 0;
        if (b_FD58_2 || ctr_ena_small_leak_test_2 >= c_sum_ena_small_leak_test_max)
            b_FD5C_8 = 1;
        lv_ena_small_leak_refu_2 = b_FD5C_8 & lv_ena_small_leak_mes_end;
        if (lv_refu && lv_refu_val && !b_FD62_6) {
            b_FD60_14 = 1;
            ctr_cnl_rough_leak_mes_fuc = 0;
            ctr_rep_rough_leak_mes_fuc = 0;
        } else
            b_FD60_14 = 0;
        b_FD62_6 = lv_refu && lv_refu_val;
        if ((lv_err_small_leak && ((lv_ena_small_leak_mes_end && (c_cod_2_dmtl & 0x20) != 0x20) || (b_FD56_3 && (c_cod_2_dmtl & 0x20) == 0x20))) ||
                b_FD60_14 || ctr_ena_rough_leak_test_1 >= c_sum_ena_rough_leak_test_max) {
            lv_ena_small_leak_refu_1 = 1;
            lv_ena_small_leak_refu = 1;
        } else {
            lv_ena_small_leak_refu_1 = 0;
            if (lv_ena_small_leak_refu_2) {
                lv_ena_small_leak_refu = 0;
                ctr_ena_small_leak_test_2 = 0;
            }
        }
        b_FD56_3 = 0;
        if (vb > c_vb_dmtl_asa_min && vb <= c_vb_dmtl_asa_max) {
            dmtl_battery_delay = c_t_vb_dly_dmtl;
            lv_vb_range_dmtl = 1;
        } else if (dmtl_battery_delay == 0)
            lv_vb_range_dmtl = 0;
        else
            dmtl_battery_delay--;
        lv_ena_small_leak_1 = opst_stop && (dmtl_eol_test_req || c_cod_dmtl == 1) && lv_ena_leak_dmtl && lv_vb_range_dmtl;
        if ((lv_ena_main_dmtl && ((lv_ena_osc_small_leak_mes && t_es_dmtl > c_t_es_dmtl_min) || (!lv_ena_osc_small_leak_mes && lv_ena_small_leak_refu))) || lv_ena_small_leak_1) {
            if (!b_FD66_2)
                lv_req_pwl_small_leak = 1;
            b_FD66_2 = 1;
        } else {
            if (b_FD66_2)
                lv_req_pwl_small_leak = 0;
            b_FD66_2 = 0;
        }
        if (b_FD5C_1)
            b_FD66_3 = 0;
        else if (lv_ena_small_leak_mes_end)
            b_FD66_3 = 1;
        else if (lv_ena_small_leak_1)
            b_FD66_3 = 0;
        if (b_FD66_3 || b_FD5C_1)
            lv_req_pwl_small_leak = 0;
        b_FD5C_1 = 0;
        b_FD62_12 = lv_req_pwl_small_leak && (lv_t_dly_dmtl_pwl || lv_ena_small_leak_1);
        b_FD60_11 = 0;
        if (b_FD62_12 && lv_cps_closed) {
            if (!lv_ena_small_leak_mes)
                b_FD60_11 = 1;
            lv_ena_small_leak_mes = 1;
        } else
            lv_ena_small_leak_mes = 0;
#if SW_GEN >= 430055
        if (lv_req_rough_leak || lv_ena_small_leak_mes)
            lv_req_obd_diag = 1;
#endif
        if (lv_ena_small_leak_mes && (b_FD60_10 || b_FD62_0)) {
            lv_ena_osc_small_leak_mes = 1;
            ctr_ena_rough_leak_test_1 = 0;
            ctr_ena_small_leak_test_2 = 0;
            b_FD5C_8 = 0;
        }
        if (ecu_sys_state == 4) {
            if (lv_req_pwl_small_leak || lv_req_pwl_rough_leak)
                lv_req_pwl_dmtl = 1;
            else if (t_dly_req_pwl_dmtl == 0)
                lv_req_pwl_dmtl = 0;
            else
                t_dly_req_pwl_dmtl--;
            if (!lv_t_dly_dmtl_pwl) {
                if (t_dly_dmtl_pwl == 0)
                    lv_t_dly_dmtl_pwl = 1;
                else
                    t_dly_dmtl_pwl--;
            }
        } else {
            t_dly_req_pwl_dmtl = c_t_dly_req_pwl_dmtl;
            t_dly_dmtl_pwl = c_t_dly_es_pwl;
            lv_req_pwl_dmtl = 0;
            lv_t_dly_dmtl_pwl = 0;
        }
        if (lv_ena_small_leak_mes || lv_ena_rough_leak_mes_only) {
            if (!lv_ena_rough_leak_mes) {
                lv_dmtl_stop = 0;
                lv_det_refu = 0;
                lv_det_fuc_open = 0;
                lv_vb_dif_max = 0;
            }
            lv_ena_rough_leak_mes = 1;
        } else
            lv_ena_rough_leak_mes = 0;
        if (!lv_dmtl_stop) {
            if (lv_dmtl_act) {
                if (ctr_t_dmtl < c_t_dmtl_max)
                    ctr_t_dmtl++;
            } else
                ctr_t_dmtl = 0;
            if ((lv_dmtl_act && (lv_det_refu || lv_det_fuc_open || lv_vb_dif_max || lv_cur_dmtl_ref_dif_max || lv_thd_cur_dmtl_dif_mes)) || ctr_t_dmtl >= c_t_dmtl_max) {
                lv_dmtl_stop = 1;
                if (dmtl_eol_test_req) {
                    dmtl_timeout();
                    dmtl_diag_result = 2;
                    ds2_reset_dmtl_eol_test();
                }
                dmtl_pump_flags_reset();
                if (lv_cyc_rough_leak || lv_cyc_small_leak)
                    goto done;
                goto clr;
            } else if (lv_ena_rough_leak_mes || dmtl_fsm_state == 12) {
                switch (dmtl_fsm_state) {
                case 0:
                    lv_cyc_small_leak_mode6 = 0;
                    lv_cyc_rough_leak_susp = 0;
                    lv_ref_leak_rough_leak_susp = 0;
                    t_act_ref_leak_mes = 0;
                    dmtl_ref_cur_lim = 0;
                    lv_dmtl_act = 1;
                    lv_dmtl_pump_on = 1;
                    dmtl_fsm_state = 1;
                    b_FDCE_2 = 1;
                    if (!ds2_act_dmtl_pump_ovr)
                        b_FDCC_2 = 1;
                    if (++ctr_dmtl_act < 1)
                        ctr_dmtl_act = 0xFFFF;
                    dmtl_current_diff_delay = c_t_dly_cur_dmtl_dif_mes;
                    lv_thd_cur_dmtl_dif_mes = 0;
                    cur_dmtl_cor_fil_mes_max = 0;
                    v_404A2 = 0;
                    v_404A4 = 0;
                    v_404A3 = 0;
                    lv_cur_dmtl_ref_dif_max = 0;
                    lv_cur_dmtl_cor_fil = 0;
                    lv_vb_dmtl_fil = 0;
                    dmtl_pump_on_req = 0;
                    lv_err_det_small_leak_min = 0;
                    dmtl_afterrun_req = 0;
                    lv_rough_leak_mes_len = 0;
                    v_41B2E = 0;
                    cur_dmtl_thd_rough_leak = 0;
                    if (lv_err_sig_dmtl) {
                        dmtl_ref_chk_done = 0;
                        dmtl_pump_chk_done = 0;
                        dmtl_leak_chk_done = 0;
                    }
                    break;
                case 1:
                    dmtl_ref_cur_lim = add_u16_sat(dmtl_pump_cur_adc, c_cur_dmtl_ref_ofs);
                    if (++t_act_ref_leak_mes > c_t_ref_leak_mes_max) {
                        v_4055E = c_cur_dmtl_ref_leak_max;
                        v_4055C = dmtl_pump_cur_adc;
                        if (dmtl_ref_cur_lim > c_cur_dmtl_ref_leak_max) {
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 1;
                            dmtl_leak_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 11;
                            break;
                        }
                        v_4055A = c_cur_dmtl_ref_leak_min;
                        v_u16_40558 = dmtl_pump_cur_adc;
                        if (dmtl_ref_cur_lim < c_cur_dmtl_ref_leak_min) {
                            dmtl_ref_chk_done = 1;
                            dmtl_pump_chk_done = 0;
                            dmtl_leak_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 11;
                            break;
                        }
                        dmtl_fsm_state = 2;
                        dmtl_phase_tmr = 0;
                        v_41B26 = dmtl_cur_baseline = dmtl_pump_cur_adc;
                        dmtl_cur_delta = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_baseline);
                        cur_dmtl_thd_rough_leak = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                        v_41B2E = add_u16_s16_sat(dmtl_ref_cur_lim, c_cur_dmtl_cor_fil_ofs_amp);
                        lv_vb_dmtl_fil = 0;
                        vb_dmtl_ref = vb_dmtl_fil;
                        lv_dmtls_on = 1;
                        dmtl_valve_cmd = 1;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 1;
                    }
                    break;
                case 2:
                    dmtl_phase_tmr++;
                    if (dmtl_pump_cur_adc < dmtl_cur_baseline) {
                        v_41B26 = dmtl_cur_baseline = dmtl_pump_cur_adc;
                        dmtl_cur_delta = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_baseline);
                        cur_dmtl_thd_rough_leak = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                    }
                    cur_dmtl_rough_leak_end = dmtl_pump_cur_adc;
                    if (dmtl_phase_tmr > c_t_cur_dmtl_rough_leak_min && dmtl_phase_tmr < c_t_cur_dmtl_rough_leak_max) {
                        v_40560 = v_41B26;
                        v_40562 = v_41B2E;
                        if (v_40560 >= v_40562) {
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 0;
                            dmtl_leak_chk_done = 1;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 11;
                            break;
                        }
                    }
#if SW_GEN >= 430055
                    if (dmtl_ref_phase_en || dmtl_fault_latched)
                        t = c_t_dmtl_rough_leak_test;
                    else if (b_FD56_1)
                        t = tab_curve_near_u16(LAM_TAB_61EC, can_rx_fuel_level);
                    else
                        t = tab_curve_near_u16(LAM_TAB_61E4, can_rx_fuel_level);
                    if (t < dmtl_phase_tmr) {
#else   /* no b_FD56_1 table split; threshold compared in place */
                    if (((dmtl_ref_phase_en || dmtl_fault_latched) ? c_t_dmtl_rough_leak_test : tab_curve_near_u16(LAM_TAB_61EC, can_rx_fuel_level)) < dmtl_phase_tmr) {
#endif
                        v_41B0E = cur_dmtl_rough_leak_end;
                        v_41B10 = cur_dmtl_thd_rough_leak;
                        v_41B12 = 0xFFFF;
                        v_41B14 = 0;
                        if (cur_dmtl_rough_leak_end < cur_dmtl_thd_rough_leak) {
                            dmtl_fsm_state = 3;
                            lv_rough_leak_mes_len = 1;
                            lv_dmtls_on = 1;
                            dmtl_valve_cmd = 1;
                            if (!ds2_act_dmtl_valve_ovr)
                                dmtl_valve_out = 1;
                            cur_dmtl_thd_rough_leak_len = sub_u16_sat(dmtl_ref_cur_lim, mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                            cur_dmtl_rough_leak_len_end = dmtl_pump_cur_adc;
                        } else {
                            dmtl_fsm_state = 4;
                            dmtl_afterrun_req = 0;
                            lv_cyc_rough_leak_susp = 1;
                        }
                    } else if (dmtl_phase_tmr > c_t_ref_test_rough_leak) {
                        v_41B0E = cur_dmtl_rough_leak_end;
                        v_41B10 = cur_dmtl_thd_rough_leak;
                        v_41B12 = 0xFFFF;
                        v_41B14 = 0;
                        if (cur_dmtl_rough_leak_end >= cur_dmtl_thd_rough_leak) {
                            dmtl_fsm_state = 4;
                            dmtl_afterrun_req = 0;
                            lv_cyc_rough_leak_susp = 1;
                        }
                    }
                    break;
                case 3:
                    dmtl_phase_tmr++;
                    cur_dmtl_rough_leak_len_end = dmtl_pump_cur_adc;
                    if (dmtl_pump_cur_adc < dmtl_cur_baseline) {
                        dmtl_cur_baseline = dmtl_pump_cur_adc;
                        dmtl_cur_delta = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_baseline);
                        cur_dmtl_thd_rough_leak_len = sub_u16_sat(dmtl_ref_cur_lim, mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                    }
                    if (cur_dmtl_rough_leak_len_end >= cur_dmtl_thd_rough_leak_len) {
                        dmtl_fsm_state = 4;
                        dmtl_afterrun_req = 0;
                        lv_cyc_rough_leak_susp = 1;
                        break;
                    }
                    if ((dmtl_ref_phase_en || dmtl_fault_latched ? c_t_dmtl_small_leak_test : tab_curve_near_u16(LAM_TAB_61F4, can_rx_fuel_level)) < dmtl_phase_tmr) {
                        dmtl_fsm_state = 7;
                        t_act_ref_leak_mes = 0;
                        dmtl_ref_cur_lim = 0;
                        dmtl_pump_on_req = 0;
                        lv_ref_leak_rough_leak_susp = 1;
                        lv_dmtls_on = 0;
                        dmtl_valve_cmd = 0;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 0;
                        lv_vb_dmtl_fil = 0;
                    }
                    break;
                case 4:
                    if (lv_ena_small_leak_mes) {
                        lv_rough_leak_mes_len = 0;
                        dmtl_fsm_state = 5;
                        t_act_cur_dmtl_stat = 0;
                        cur_dmtl_comp_rough_leak = dmtl_pump_cur_adc;
                        lv_cyc_rough_leak_susp = 0;
                        lv_dmtls_on = 1;
                        dmtl_valve_cmd = 1;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 1;
                    } else {
                        dmtl_leak_chk_done = 0;
                        dmtl_ref_chk_done = 0;
                        dmtl_pump_chk_done = 0;
                        dmtl_pump_on_req = 1;
                        if (dmtl_eol_test_req) {
                            dmtl_timeout();
                            dmtl_diag_result = 2;
                            ds2_reset_dmtl_eol_test();
                        }
                        dmtl_fsm_state = 12;
                    }
                    break;
                case 5:
                    t_act_cur_dmtl_stat++;
                    cur_dmtl_dif = absdiff_u16(dmtl_pump_cur_adc, cur_dmtl_comp_rough_leak);
                    dmtl_phase_tmr++;
                    if (dmtl_pump_cur_adc > dmtl_ref_cur_lim) {
                        dmtl_fsm_state = 8;
                        cur_dmtl_small_leak_end = dmtl_pump_cur_adc;
                        dmtl_leak_chk_done = 0;
                        dmtl_ref_chk_done = 0;
                        dmtl_pump_chk_done = 0;
                        dmtl_pump_on_req = 1;
                        break;
                    }
                    if ((dmtl_ref_phase_en || dmtl_fault_latched ? c_t_cur_dmtl_stat : tab_dmap_wb_u16(LAM_TAB_61FC, dmtl_cur_delta, can_rx_fuel_level)) < t_act_cur_dmtl_stat &&
                            (dmtl_ref_phase_en || dmtl_fault_latched ? c_t_dmtl_small_leak_test : tab_curve_near_u16(LAM_TAB_61F4, can_rx_fuel_level)) < dmtl_phase_tmr) {
                        cur_dmtl_comp_rough_leak = dmtl_pump_cur_adc;
                        dmtl_fsm_state = 6;
                        t_act_cur_dmtl_stat = 0;
                        cur_dmtl_comp_small_leak_len = dmtl_pump_cur_adc;
                        lv_small_leak_mes_len = 1;
                        break;
                    }
                    if (cur_dmtl_dif >= c_cur_dmtl_dif_cur_dmtl_stat) {
                        t_act_cur_dmtl_stat = 0;
                        cur_dmtl_comp_rough_leak = dmtl_pump_cur_adc;
                    }
                    break;
                case 6:
                    t_act_cur_dmtl_stat++;
                    dmtl_phase_tmr++;
                    cur_dmtl_dif = absdiff_u16(dmtl_pump_cur_adc, cur_dmtl_comp_small_leak_len);
                    if (cur_dmtl_dif > c_cur_dmtl_dif_cur_dmtl_stat) {
                        lv_small_leak_mes_len = 0;
                        dmtl_fsm_state = 5;
                        t_act_cur_dmtl_stat = 0;
                        cur_dmtl_comp_rough_leak = dmtl_pump_cur_adc;
                        lv_cyc_rough_leak_susp = 0;
                        lv_dmtls_on = 1;
                        dmtl_valve_cmd = 1;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 1;
                        break;
                    }
                    if (mulfrac_u16(dmtl_ref_phase_en || dmtl_fault_latched ? c_t_cur_dmtl_stat : tab_dmap_wb_u16(LAM_TAB_61FC, dmtl_cur_delta, can_rx_fuel_level), c_fac_t_cur_dmtl_stat_len) < t_act_cur_dmtl_stat) {
                        lv_small_leak_mes_len = 0;
                        dmtl_fsm_state = 7;
                        cur_dmtl_rough_leak_end = dmtl_pump_cur_adc;
                        t_act_ref_leak_mes = 0;
                        dmtl_ref_cur_lim = 0;
                        lv_dmtls_on = 0;
                        dmtl_valve_cmd = 0;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 0;
                        dmtl_pump_on_req = 0;
                        lv_vb_dmtl_fil = 0;
                    }
                    break;
                case 7:
                    dmtl_ref_cur_lim = add_u16_sat(dmtl_pump_cur_adc, c_cur_dmtl_ref_ofs);
                    dmtl_cur_baseline = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_delta);
                    cur_dmtl_thd_rough_leak = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                    cur_dmtl_thd_rough_leak_len = sub_u16_sat(DMTL_CUR_LIM, mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                    if (++t_act_ref_leak_mes > c_t_ref_leak_mes_rep_max) {
                        v_4055E = c_cur_dmtl_ref_leak_max;
                        v_4055C = dmtl_pump_cur_adc;
                        if (dmtl_ref_cur_lim > c_cur_dmtl_ref_leak_max) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 1;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 11;
                            break;
                        }
                        v_4055A = c_cur_dmtl_ref_leak_min;
                        v_u16_40558 = dmtl_pump_cur_adc;
                        if (dmtl_ref_cur_lim < c_cur_dmtl_ref_leak_min) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 1;
                            dmtl_pump_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 11;
                            break;
                        }
                        if (!lv_rough_leak_mes_len) {
                            v_41B0E = cur_dmtl_rough_leak_end;
                            v_41B10 = cur_dmtl_thd_rough_leak;
                            v_41B12 = 0xFFFF;
                            v_41B14 = 0;
                        } else {
                            v_41B12 = cur_dmtl_rough_leak_len_end;
                            v_41B14 = cur_dmtl_thd_rough_leak_len;
                            v_41B0E = 0xFFFF;
                            v_41B10 = 0;
                        }
                        if ((lv_rough_leak_mes_len && cur_dmtl_rough_leak_len_end < cur_dmtl_thd_rough_leak_len) || (!lv_rough_leak_mes_len && cur_dmtl_rough_leak_end < cur_dmtl_thd_rough_leak)) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 10;
                            break;
                        }
                        if (cur_dmtl_rough_leak_end >= cur_dmtl_thd_rough_leak && lv_ref_leak_rough_leak_susp) {
                            lv_ref_leak_rough_leak_susp = 0;
                            dmtl_phase_tmr = 0;
                            dmtl_fsm_state = 4;
                            lv_vb_dmtl_fil = 0;
                            vb_dmtl_ref = vb_dmtl_fil;
                            dmtl_afterrun_req = 0;
                            lv_cyc_rough_leak_susp = 1;
                            break;
                        }
                        cur_dmtl_small_leak_end = cur_dmtl_comp_rough_leak;
                        if (!lv_ref_leak_rough_leak_susp) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            if (cur_dmtl_small_leak_end <= dmtl_ref_cur_lim)
                                dmtl_fsm_state = 9;
                            else
                                dmtl_fsm_state = 8;
                        }
                    }
                    break;
                case 8:
                    if (dmtl_eol_test_req) {
                        dmtl_timeout();
                        dmtl_diag_result = 2;
                    }
                    dmtl_fsm_state = 12;
                    lv_err_det_small_leak_min = 0;
                    lv_cyc_small_leak_mode6 = 1;
                    if (++ctr_small_leak_mes < 1)
                        ctr_small_leak_mes = 0xFFFF;
                    break;
                case 9:
                    v_404A4 = dmtl_ref_cur_lim >> 8;
                    v_404A3 = dmtl_cur_baseline >> 8;
                    v_404A2 = dmtl_pump_cur_adc >> 8;
                    lv_err_det_small_leak_min = 1;
                    lv_cyc_small_leak_mode6 = 1;
                    if (dmtl_eol_test_req) {
                        dmtl_timeout();
                        dmtl_diag_result = 2;
                    }
                    dmtl_fsm_state = 12;
                    if (++ctr_small_leak_mes < 1)
                        ctr_small_leak_mes = 0xFFFF;
                    break;
                case 10:
                    v_404A4 = dmtl_ref_cur_lim >> 8;
                    v_404A3 = dmtl_cur_baseline >> 8;
                    v_404A2 = dmtl_pump_cur_adc >> 8;
                    dmtl_afterrun_req = 1;
                    lv_cyc_rough_leak_susp = 1;
#if SW_GEN >= 430055
                    if (!lv_req_obd_diag)
#endif
                    {
                        if (++ctr_rep_rough_leak_mes_fuc < 1)
                            ctr_rep_rough_leak_mes_fuc = 0xFF;
                    }
                    if (dmtl_eol_test_req) {
                        dmtl_timeout();
                        dmtl_diag_result = 2;
                    }
                    dmtl_fsm_state = 12;
                    break;
                case 11:
                    if (dmtl_eol_test_req) {
                        dmtl_timeout();
                        dmtl_diag_result = 2;
                    }
                    dmtl_fsm_state = 12;
                    break;
                case 12:
                    if (dmtl_eol_test_req)
                        ds2_reset_dmtl_eol_test();
                    if (!lv_cur_dmtl_ref_dif_max && !lv_thd_cur_dmtl_dif_mes) {
                        lv_ena_osc_rough_leak_mes = 0;
                        lv_ena_osc_small_leak_mes = 0;
                        lv_chk_dmtl_vld = 1;
                        ctr_cnl_small_leak_mes = 0;
                        lv_ctr_cnl_small_leak_mes = 0;
                    }
                    lv_dmtl_act = 0;
                    lv_dmtls_on = 0;
                    dmtl_valve_cmd = 0;
                    if (!ds2_act_dmtl_valve_ovr)
                        dmtl_valve_out = 0;
                    lv_dmtl_pump_on = 0;
                    b_FDCE_2 = 0;
                    if (!ds2_act_dmtl_pump_ovr)
                        b_FDCC_2 = 0;
                    dmtl_fsm_state = 0;
                    lv_cyc_small_leak_mode6 = 0;
                    lv_cyc_rough_leak_susp = 0;
                    lv_ref_leak_rough_leak_susp = 0;
                    v_41B3C = 0;
                    break;
                }
            } else if (lv_dmtl_act && !lv_dr_dmtl) {
                if (dmtl_eol_test_req && (!lv_dmtl_eol || !opst_start)) {
                    dmtl_timeout();
                    dmtl_diag_result = 2;
                    ds2_reset_dmtl_eol_test();
                }
                dmtl_pump_flags_reset();
                if (!lv_cyc_rough_leak && !lv_cyc_small_leak)
                    FLT_CLR(v_410F6, FLT_155);
            }
            goto done;
        clr:
            FLT_CLR(v_410F6, FLT_155);
        done:
            ;
        }
        lv_ena_small_leak_mes_end = 0;
        if (lv_dmtl_act && lv_ena_small_leak_mes)
            b_FD5C_4 = 1;
        else {
            if (b_FD5C_4)
                lv_ena_small_leak_mes_end = 1;
            b_FD5C_4 = 0;
        }
        if (lv_ena_leak_dmtl && opst_stop && (ds2_act_dmtl_pump_ovr || ds2_act_dmtl_valve_ovr || (c_cod_dmtl & 0x20) == 0x20) && t_dly_ena_dr_dmtl > 0) {
            b_FD62_10 = 1;
            t_dly_ena_dr_dmtl--;
            lv_dr_dmtl = lv_cps_closed;
        } else {
            b_FD62_10 = 0;
            lv_dr_dmtl = 0;
            b_FD28_7 = 0;
            b_FD28_8 = 0;
        }
        if (lv_dr_dmtl) {
            if (ds2_act_dmtl_pump_ovr) {
                if (b_FD28_7) {
                    lv_dr_dmtl_pump = 1;
                    b_FDCC_2 = 1;
                } else {
                    lv_dr_dmtl_pump = 0;
                    b_FDCC_2 = 0;
                }
            } else if ((c_cod_dmtl & 0x60) == 0x60) {
                lv_dr_dmtl_pump = 1;
                b_FDCE_2 = 1;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 1;
            } else {
                lv_dr_dmtl_pump = 0;
                b_FDCE_2 = 0;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 0;
            }
            if (ds2_act_dmtl_valve_ovr) {
                if (b_FD28_8) {
                    lv_dr_dmtls = 1;
                    dmtl_valve_out = 1;
                } else {
                    lv_dr_dmtls = 0;
                    dmtl_valve_out = 0;
                }
            } else if ((c_cod_dmtl & 0xA0) == 0xA0) {
                lv_dr_dmtls = 1;
                dmtl_valve_cmd = 1;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 1;
            } else {
                lv_dr_dmtls = 0;
                dmtl_valve_cmd = 0;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 0;
            }
        } else {
            if (lv_dr_dmtl_pump) {
                lv_dr_dmtl_pump = 0;
                b_FDCE_2 = 0;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 0;
                b_FDCC_2 = 0;
                ds2_act_dmtl_pump_ovr = 0;
            }
            if (lv_dr_dmtls) {
                lv_dr_dmtls = 0;
                dmtl_valve_cmd = 0;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 0;
                dmtl_valve_out = 0;
                ds2_act_dmtl_valve_ovr = 0;
            }
        }
        if (lv_req_cps_close_rough || b_FD62_12 || b_FD62_10) {
            cppwm = 0;
            cp_fac_ramp(0);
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
            if (cppwm_cps < 0x0028 || !flag_igk_on)
                cppwm_cps = 0x0028;
            x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
        }
        b_FD56_15 = 0;
        if (lv_cyc_rough_leak_susp) {
            if (!b_FD56_14)
                b_FD56_15 = 1;
        } else if (b_FD56_14) {
            if (!dmtl_afterrun_req)
                lv_ena_fuc = 0;
            ctr_cnl_rough_leak_mes_fuc = 0;
        }
        b_FD56_14 = lv_cyc_rough_leak_susp;
        if (!lv_fuc_can) {
            if (!lv_fuc_int)
                LAM_HOLD = LAM_HOLD_OFF;
            else {
                if (LAM_HOLD >= 1)
                    LAM_HOLD--;
                else
                    LAM_HOLD = 0;
                if (LAM_HOLD == 0) {
                    lv_fuc_can = 1;
                    LAM_HOLD = LAM_HOLD_ON;
                }
            }
        } else {
            if (LAM_HOLD >= 1)
                LAM_HOLD--;
            else
                LAM_HOLD = 0;
            if (LAM_HOLD == 0) {
                lv_fuc_can = 0;
                LAM_HOLD = LAM_HOLD_OFF;
                b_FD6A_5 = 1;
            }
        }
        if (b_FD6A_5)
            lv_fuc_open = 0;
        else if (b_FD56_15) {
            if (!dmtl_afterrun_req)
                lv_fuc_open = 0;
            else
                lv_fuc_open = 1;
        }
        if (lv_fuc_open && vs > c_vs_fuc_can_min && flag_igk_on)
            lv_fuc_int = 1;
        else
            lv_fuc_int = 0;
    }
    lv_dmtl_rst_rough_leak = 0;
    b_FD6A_5 = 0;
    if (v_404AD == 0) {
        v_404AD = 9;
        if (v_404AC == 0)
            v_404AC = 9;
        else
            v_404AC--;
    } else
        v_404AD--;
}

/* dmtl_diag_state_clear (037 0x4E890): DMTL reset: counters ctr_ena_rough_leak_1..v_404BC cleared, t_dly_stop_refu = c_t_dly_stop_refu, a fixed
 * set of DMTL flag bits cleared and five set, then b_FD5C_1 set unless dmtl_eol_test_req. 430037 also clears v37_400E1;
 * 430069 also clears lv_req_obd_diag. */
#if SW_GEN < 430055
extern uint8 v37_400E1;
#elif SW_GEN < 430066
#if SW_VARIANT_70
extern uint8 v70_4010F;
#else
extern uint8 v56_40102;
#endif
#endif
/* Zero DMTL leak-diagnostic state counters and buffers. */
void dmtl_diag_state_clear(void) /* 430069: 0x492FC */
{
    ctr_ena_rough_leak_1 = 0;
    ctr_ena_rough_leak_test_1 = 0;
    ctr_ena_small_leak_test_2 = 0;
    v_404B5 = 0;
    v_404B6 = 0;
    v_404B7 = 0;
#if SW_GEN < 430055
    v37_400E1 = 0;
#elif SW_GEN < 430066
#if SW_VARIANT_70
    v70_4010F = 0;
#else
    ftl_v56 = 0;
#endif
#endif
    v_404B8 = 0;
    ftl_ini = 0;
    v_404BA = 0;
    v_404BB = 0;
    v_404BC = 0;
    t_dly_stop_refu = c_t_dly_stop_refu;
    lv_clr_ftl = 0;
    lv_cyc_dmtl = 0;
    lv_cyc_rough_leak = 0;
    lv_cyc_rough_leak_susp = 0;
    lv_cyc_small_leak = 0;
    lv_cyc_small_leak_mode6 = 0;
    lv_dmtl_act = 0;
    lv_ena_fco_diag = 0;
    lv_ena_osc_rough_leak_mes = 0;
    lv_ena_osc_small_leak_mes = 0;
    b_FD5A_15 = 0;
    lv_ena_small_leak_refu = 0;
    lv_err_det_dmtl_max = 0;
    lv_err_det_dmtl_min = 0;
    lv_err_det_small_leak_min = 0;
    dmtl_ref_phase_en = 0;
    dmtl_fault_latched = 0;
    lv_fco_diag_max = 0;
    lv_fco_diag_min = 0;
    lv_ftl_dec = 0;
    lv_ftl_dec_igk_on = 0;
    lv_ftl_dyn = 0;
    lv_ftl_inc = 0;
    lv_ftl_inc_igk_on = 0;
    lv_refu = 0;
    lv_refu_1 = 0;
    lv_refu_end = 0;
    lv_refu_rls_diag = 0;
    lv_refu_val = 0;
    lv_refu_val_1 = 0;
    lv_req_pwl_rough_leak = 0;
    dmtl_afterrun_req = 0;
    lv_sdr_dmtl = 0;
    b_FD5C_8 = 0;
    dmtl_ref_chk_done = 0;
    dmtl_pump_chk_done = 0;
    dmtl_leak_chk_done = 0;
    dmtl_pump_on_req = 0;
    ctr_cnl_small_leak_mes = 0;
    lv_ctr_cnl_small_leak_mes = 0;
    lv_err_sig_dmtl = 0;
    lv_ena_fuc = 0;
    lv_fuc_open = 0;
    ctr_cnl_rough_leak_mes_fuc = 0;
    ctr_rep_rough_leak_mes_fuc = 0;
    lv_clr_fsp_dmtl = 1;
    lv_dmtl_stop = 1;
    lv_ena_rough_leak_4 = 1;
    lv_rough_leak_susp_3 = 1;
    lv_dmtl_rst_rough_leak = 1;
    b_FD56_0 = 0;
    b_FD54_15 = 0;
#if SW_GEN >= 430055
    lv_req_obd_diag = 0;
#endif
    if (!dmtl_eol_test_req)
        b_FD5C_1 = 1;
}

void dmtl_eol_cp_test(void) /* 430069: 0x493A8; name inferred */
{
    dmtl_eol_test_req = 1;
    v_41B64 = 0;
    lv_cyc_dmtl = 0;
    lv_cyc_rough_leak = 0;
    lv_cyc_small_leak = 0;
    cppwm = 0;
    cp_fac_ramp(0);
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
    if (cppwm_cps < 0x0028 || !flag_igk_on)
        cppwm_cps = 0x0028;
    x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
    if (eng_run_time_ee < c_trt_dmtl_eol_max)
        lv_dmtl_eol = 1;
}

void dmtl_es_time_check(void) /* 430069: 0x494B6; name inferred */
{
    if (t_ast > 0) {
        v_41B3C = t_ast;
        if (b_FD1E_9 && !b_FD54_11)
            t_es_dmtl = t_es;
        else
            t_es_dmtl = c_t_es_sub_dmtl;
        if (t_es_dmtl < c_t_es_dmtl_min)
            b_FD56_3 = 0;
        else
            b_FD56_3 = 1;
    }
}

void dmtl_timeout(void) /* 430069: 0x494EE; name inferred */
{
    v_41B04 = dmtl_ref_cur_lim;
    v_41B06 = dmtl_cur_baseline;
    v_41B08 = cur_dmtl;
    if (!lv_vb_range_dmtl)
        state_dmtl_eol = 0x11;
    else if (lv_err_dr_dmtl)
        state_dmtl_eol = 0x12;
    else if (ctr_t_dmtl >= c_t_dmtl_max)
        state_dmtl_eol = 0x24;
    else if (lv_det_refu)
        state_dmtl_eol = 0x21;
    else if (lv_vb_dif_max)
        state_dmtl_eol = 0x23;
    else if (lv_cur_dmtl_ref_dif_max)
        state_dmtl_eol = 0x25;
    else if (lv_thd_cur_dmtl_dif_mes)
        state_dmtl_eol = 0x26;
    else
        state_dmtl_eol = dmtl_fsm_state;
}

/* Clear DMTL pump/valve control flags and status bits. */
void dmtl_pump_flags_reset(void) /* 430069: 0x49578 */
{
    lv_dmtl_act = 0;
    lv_dmtls_on = 0;
    dmtl_valve_cmd = 0;
    if (!ds2_act_dmtl_valve_ovr)
        dmtl_valve_out = 0;
    lv_dmtl_pump_on = 0;
    b_FDCE_2 = 0;
    if (!ds2_act_dmtl_pump_ovr)
        b_FDCC_2 = 0;
    if (!lv_cur_dmtl_ref_dif_max && !lv_thd_cur_dmtl_dif_mes) {
        lv_ena_osc_rough_leak_mes = 0;
        lv_ena_osc_small_leak_mes = 0;
        lv_chk_dmtl_vld = 1;
        ctr_cnl_small_leak_mes = 0;
        lv_ctr_cnl_small_leak_mes = 0;
    }
    t_act_cur_dmtl_stat = 0;
    t_act_ref_leak_mes = 0;
    dmtl_phase_tmr = 0;
    dmtl_ref_cur_lim = 0;
    dmtl_cur_baseline = 0;
    cur_dmtl_comp_rough_leak = 0;
    cur_dmtl_rough_leak_end = 0;
    cur_dmtl_small_leak_end = 0;
    cur_dmtl_dif = 0;
    v_41B26 = 0;
    b_FD60_13 = 0;
    lv_cyc_small_leak_mode6 = 0;
    lv_cyc_rough_leak_susp = 0;
    lv_ref_leak_rough_leak_susp = 0;
    v_41B3C = 0;
    dmtl_fsm_state = 0;
}

