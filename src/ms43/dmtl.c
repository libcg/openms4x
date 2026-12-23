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
#define LAM_TAB_61E4 VSEL(0x61E4, 0x5D24)

#define LAM_TAB_61EC VSEL(0x61EC, 0x5D2C)

#define LAM_TAB_61F4 VSEL(0x61F4, 0x5D34)

#define LAM_TAB_61FC VSEL(0x61FC, 0x5D3C)

#define LAM_TAB_6208 VSEL(0x6208, 0x5D48)

#define LAM_TAB_6210 VSEL(0x6210, 0x5D50)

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
extern const uint16 c_t_dly_stop_refu;               /* 430069: 0x70898 */
extern const uint16 c_t_dmtl_eol_max;                /* 430069: 0x7089E */
extern const uint16 c_t_dmtl_max;                    /* 430069: 0x708A0 */
extern const uint16 c_t_dmtl_rough_leak_test;        /* 430069: 0x708A2 */
extern const uint16 c_t_dmtl_small_leak_test;        /* 430069: 0x708A4 */
extern const uint16 c_t_ena_dr_dmtl_max;             /* 430069: 0x708A8 */
extern const uint16 c_t_es_dmtl_min;                 /* 430069: 0x708B2 */
extern const uint16 c_t_es_sub_dmtl;                 /* 430069: 0x708B8 */
extern const uint16 c_t_ref_leak_mes_max;            /* 430069: 0x708F6 */
extern const uint16 c_t_ref_leak_mes_rep_max;        /* 430069: 0x708F8 */
extern const uint16 c_t_ref_test_rough_leak;         /* 430069: 0x708FA */
extern const uint16 c_t_v_dmtl_max_diag;             /* 430069: 0x7091C */
extern const uint16 c_t_vb_dly_dmtl;                 /* 430069: 0x7091E */
extern const uint16 c_thd_cur_dmtl_dif_mes;          /* 430069: 0x70944 */
extern const uint16 c_trt_dmtl_eol_max;              /* 430069: 0x709D2 */
extern const uint16 c_v_dmtl_max_diag;               /* 430069: 0x709DC */
extern const uint16 c_vb_dmtl_dif;                   /* 430069: 0x709F8 */
extern const uint16 c_cur_dmtl_cor_fil_ofs_amp;      /* 430069: 0x70E3E */
extern const uint8 c_6DD9E[];
extern const uint8 c_6DDCA[];
extern const uint8 c_6DDE0[];
extern const uint8 c_6E1DC[];
extern const uint8 c_abc_max_dmtl;                   /* 430069: 0x70A88 */
extern const uint8 c_cod_2_dmtl;                     /* 430069: 0x70B13 */
extern const uint8 c_cod_dmtl;                       /* 430069: 0x70B14 */
extern const uint8 c_cod_hdmtl;                      /* 430069: 0x70B15 */
extern const uint8 c_conf_cru_main_swi;              /* 430069: 0x70B1B */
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
extern sint8 v_s8_40101;
extern uint16 amb_press; /* 430069: 0x404C8 */
extern uint16 v_u16_40558;
extern uint16 v_41AF4;
extern uint16 v_41AF6;
extern uint16 v_41AF8;
extern uint16 v_41AFA;
extern uint32 vl_41B50, vl_41B54, vl_41B58, vl_41B60;
extern volatile uint16 v_41B5C, v_41B62;

extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint8 add_u8_sat(uint8 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint16 tab_curve_near_u16(uint16 t, uint8 x);

/* calibration objects for the cppwm / vb correction (cal-area axis/curve descriptors) */
/* hold timer: a word counter in 430069, a byte counter with its own reload constants in 430037 */
#if SW_VERSION == 430037
#define LAM_HOLD     v37_4045B
#define LAM_HOLD_OFF c37_70D00
#define LAM_HOLD_ON  c37_70D01
#else
#define LAM_HOLD     v_41B6C
#define LAM_HOLD_OFF c_t_dly_fuc_can_on
#define LAM_HOLD_ON  c_t_dly_fuc_can_off
#endif

#if SW_VERSION == 430037
extern bit b37_FD62_14;
#endif

#if SW_VERSION == 430037
extern uint8 v37_4045B;
extern const uint8 c37_70D00, c37_70D01;
#else
extern uint16 v_41B6C;
#endif

/* Snapshot lam_mv_dif_cp high byte into v_40130 and x_E3C8 into v_4073E. */
void dmtl_lam_diff_snapshot(void) /* 430069: 0x2005C */
{
    v_40130 = lam_mv_dif_cp >> 8;
    v_4073E = x_E3C8;
}

#pragma c166cc swtab 6E218
void dmtl_main(void) /* 430069: 0x46F40 */
{
    sint8 s;
#if SW_VERSION != 430037
    uint16 t;
#endif

    if (flag_igk_on && opst_stop && (c_cod_dmtl == 4 || c_cod_dmtl == 8)) {
        b_FD58_11 = 0;
        b_FDCE_2 = 0;
        if (!ds2_act_dmtl_pump_ovr)
            b_FDCC_2 = 0;
        b_FD58_14 = 0;
        dmtl_valve_cmd = 0;
        if (!ds2_act_dmtl_valve_ovr)
            dmtl_valve_out = 0;
        dmtl_fsm_state = 0;
    }
    if (c_cod_dmtl == 0 && !ds2_act_dmtl_pump_ovr && !ds2_act_dmtl_valve_ovr)
        v_41B0C = c_t_ena_dr_dmtl_max;
#if SW_VERSION == 430037   /* 430037: the whole check only runs with opst_stop and opst_start clear */
    if (v_404AC == 0 && v_404AD == 0 && !opst_stop && !opst_start) {
        {
#else
    if (v_404AC == 0 && v_404AD == 0) {
        if (flag_igk_on) {
#endif
            v_41B32 = v_40702 - v_41B34;
            b_FD5A_3 = !b_FDC6_0;
            b_FD5E_2 = v_41B32 > c_ftl_diag_max;
            if (b_FD5E_2 || (b_FD56_4 && b_FD56_5)) {
                b_FD56_6 = 1;
                b_FD56_4 = 0;
            }
            b_FD56_5 = b_FD56_4;
            b_FD56_6 &= !b_FD64_8;
            if (b_FD5E_5 || b_FD5E_13 || b_FD62_5) {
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
            if (b_FD56_6 && dmtl_run_inhibit) {
                b_FD64_8 = !b_FD60_1;
                b_FD60_1 = 1;
            } else {
                b_FD64_8 = 0;
                b_FD60_1 = 0;
            }
            b_FD60_9 = b_FD64_8 || b_FD64_9 || b_FD64_10 || b_FD5E_7;
            if (b_FD5A_2 && !b_FD56_6) {
                b_FD5E_7 = !b_FD60_3;
                b_FD60_3 = 1;
            } else {
                b_FD60_3 = 0;
                b_FD5E_7 = 0;
            }
            if (b_FD60_9 || b_FD56_6 || (!b_FD62_5 && b_FD5E_12)) {
                b_FD5A_4 = 1;
                v_404B9 = can_rx_fuel_level;
                v_41B34 = v_40702;
                v_41B32 = v_40702 - v_41B34;
            } else
                b_FD5A_4 = 0;
        }
#if SW_VERSION == 430037
        {
#else
        if (!opst_stop && !opst_start) {
#endif
            if (dmtl_run_inhibit && vs < c_vs_ftl_diag_max) {
                if (v_41B42 == 0) {
#if SW_VERSION == 430037   /* 430037 restarts the reference every time */
                    b_FD62_7 = 1;
                    v_404BC = can_rx_fuel_level;
                    v_41B36 = v_41B32;
                    b_FD5E_5 = 0;
                    b_FD5E_13 = 0;
                    v_404B6 = 0;
#else
                    if (!b_FD62_7) {
                        v_404BC = can_rx_fuel_level;
                        v_41B36 = v_40702;
                        b_FD5E_5 = 0;
                        b_FD5E_13 = 0;
                        v_404B6 = 0;
                    }
                    b_FD62_7 = 1;
#endif
                } else
                    v_41B42--;
            } else
                v_41B42 = c_t_dly_stop_refu;
            b_FD62_7 &= !((!dmtl_run_inhibit | flag_vs_valid) | b_FD60_2);
            b_FD60_2 = dmtl_run_inhibit && vs >= c_vs_ftl_diag_max;
            b_FD62_5 = !b_FD62_7 && b_FD5E_12;
            if (flag_vs_valid || !b_FD5A_3) {
                v_404B8 = 0;
                v_404BC = 0;
                v_404B7 = 0;
            }
            if (b_FD62_7) {
                v_404B8 = can_rx_fuel_level;
#if SW_VERSION == 430037   /* 430037: difference of the two scaled values instead of the scaled difference */
#if SW_VERSION == 430037   /* The pushed operand is widened before the second call */
                s = sub_s8_sat(sat_u16_u8(mul_u16_shr9_sat(v_41B32, 0x22)), (uint16)sat_u16_u8(mul_u16_shr9_sat(v_41B36, 0x22)));
#else
                s = sub_s8_sat(sat_u16_u8(mul_u16_shr9_sat(v_41B32, 0x22)), sat_u16_u8(mul_u16_shr9_sat(v_41B36, 0x22)));
#endif
#else
                s = clamp_s16((sint16)(((sint32)v_40702 - (sint32)v_41B36) * 34 / 512), -128, 127);
#endif
                if (s == 128)
                    s++;
                s = add_s8_sat(v_404BC, (sint8)-s);
                if (s == 128)
                    s++;
                v_404B7 = add_s8_sat(v_404B8, (sint8)-s);
            }
            b_FD5E_14 = !flag_vs_valid && b_FD5A_3 && v_404B7 > c_ftl_diag_min;
            b_FD5E_6 = !flag_vs_valid && b_FD5A_3 && v_404B7 < c_ftl_dec_ftl_diag_min;
            b_FD5E_12 = b_FD5E_14 || b_FD5E_6;
            if (!dmtl_ref_phase_en && !b_FD58_9 && dmtl_run_inhibit) {
                b_FD5E_8 = !b_FD5E_15;
                b_FD5E_15 = 1;
            } else {
                b_FD5E_15 = 0;
                b_FD5E_8 = 0;
            }
            if ((dmtl_run_inhibit && b_FD60_4) || (b_FD56_6 && b_FD5E_8))
                v_404BA = can_rx_fuel_level;
            b_FD60_4 = dmtl_run_inhibit;
            if (b_FD5E_8) {
                v_404BB = can_rx_fuel_level;
                v_404B6 = sub_s8_sat(v_404BB, v_404BA);
                b_FD5E_13 = b_FD5A_3 && v_404B6 > c_ftl_diag_min;
                b_FD5E_5 = b_FD5A_3 && v_404B6 < c_ftl_dec_ftl_diag_min;
            }
            b_FD60_12 = dmtl_run_inhibit & !b_FD60_5;
            b_FD60_5 = dmtl_run_inhibit;
            b_FD60_15 = !b_FD60_6 & b_FD62_7;
            b_FD5E_3 = b_FD60_6 & !b_FD62_7;
            b_FD60_6 = b_FD62_7;
            b_FD60_0 = (!b_FD5E_13 && b_FD60_12) || (!b_FD5E_14 && b_FD5E_3);
            b_FD62_3 |= b_FD5E_14 | b_FD5E_13 | b_FD5E_2;
            b_FD62_3 &= !(dmtl_ref_phase_en | dmtl_fault_latched | b_FD60_0);
            b_FD62_9 |= b_FD5E_14 | b_FD5E_13 | b_FD5E_2 | b_FD60_0;
            b_FD62_9 &= !(b_FD60_15 | (dmtl_ref_phase_en | dmtl_fault_latched));
            b_FD62_2 = b_FD5A_3 & b_FD62_3;
            b_FD66_1 = 0;
            if (b_FD5A_3 && b_FD62_9) {
                if (!b_FD62_8)
                    b_FD66_1 = 1;
                b_FD62_8 = 1;
            } else
                b_FD62_8 = 0;
            b_FD5A_2 = dmtl_run_inhibit && (!b_FD5E_12 || b_FD62_5) && v_41B32 > c_ena_fco_diag && b_FD5A_3;
            if (b_FD5E_7 && b_FD5A_3) {
                s = sub_s8_sat(v_404B9, can_rx_fuel_level);
                if (s == 128)
                    s++;
                v_404B5 = add_s8_sat(sat_u16_u8(mul_u16_shr9_sat(v_41B32, 0x22)), (sint8)-s);
                b_FD5E_0 = v_404B5 > c_fco_diag_max;
                b_FD5E_1 = v_404B5 < c_fco_diag_min;
            } else {
                b_FD5E_1 = 0;
                b_FD5E_0 = 0;
            }
            if (flag_igk_on) {
                if (b_FD5A_3) {
                    dmtl_ref_phase_en = 0;
                    if (b_FD5E_7)
                        dmtl_fault_latched = b_FD5E_0 || b_FD5E_1;
                } else
                    dmtl_ref_phase_en = 1;
            }
            b_FD58_9 = 0;
            if (b_FD56_1 && ((c_cod_hdmtl & 1) == 1 ||
                    (((add_u8_sat(v_404A8, 1) >= c_sum_ena_rough_leak_max || b_FD5A_6 || b_FD5A_7) &&
                      (b_FD1E_9 && !b_FD54_11 ? v_406FA : c_t_es_sub_dmtl) >= c_t_es_dmtl_min) || b_FD5C_5) &&
                    (b_FD2C_15 || tco_st >= c_tco_st_dmtl_min) &&
                    ((!b_FD5E_10 && dmtl_run_inhibit) || dmtl_ref_phase_en || dmtl_fault_latched))) {
                b_FDCE_4 = 1;
                if (!b_FD90_3)
                    b_FDCC_4 = 1;
            } else {
                b_FDCE_4 = 0;
                if (!b_FD90_3)
                    b_FDCC_4 = 0;
            }
#if SW_VERSION == 430037
        }
#else
        } else {
            b_FDCE_4 = 0;
            if (!b_FD90_3)
                b_FDCC_4 = 0;
        }
#endif
    }
    if (v_404AD == 0) {
        b_FD56_7 = b_FD94_8;
        if (dmtl_eol_test_req) {
            if (++v_41B64 > c_t_dmtl_eol_max || (!opst_stop && !opst_start) || (!b_FD66_5 && !flag_igk_on)) {
                dmtl_timeout();
                dmtl_diag_result = 2;
                ds2_clr_fd66_45_v41b64();
            }
        }
        b_FD60_13 = flag_igk_on && !b_FD58_10;
        b_FD58_10 = flag_igk_on;
        if (b_FD58_8) {
            if (!b_FD64_14) {
                v_41B62 = vb << 8;
                v_41B60 = 0x8000;
                b_FD64_14 = 1;
                v_404B0 = c_t_dly_dmtls;
            } else {
                if (v_404B0 == 0)
                    vl_41B60 = lerp_u16_q16(vl_41B60, vb << 8, c_crlc_vb_dmtl_fil);
                else {
                    v_404B0--;
                    vl_41B60 = lerp_u16_q16(vl_41B60, vb << 8, c_crlc_vb_dmtl_fil_lim);
                }
                if (dmtl_fsm_state == 2 || dmtl_fsm_state == 3 || dmtl_fsm_state == 4 || dmtl_fsm_state == 5 || dmtl_fsm_state == 6) {
                    if (absdiff_u16(v_41B62, v_41B4E) > c_vb_dmtl_dif)
                        b_FD64_13 = 1;
                }
            }
        }
        v_404AE = tab_dcurve_w_u8(c_6E1DC, v_41B62);
    }
    v_41B4C = ADC_VALUE(adc_v_dtml);
    v_41AFC = muldiv_u16_sat(v_41B4C, 0x1009, c_r_dmtl);
    v_41B1C = mul_u16_shr8_sat_b(v_41AFC, v_404AE << 1);
    if (b_FDCE_2 && v_41B4C > c_v_dmtl_max_diag) {
        if (v_41B46 == 0) {
            fmon_fault_type = 1;
            if (fmon_obd_cycle_en) {
                fmon_report_notype(FMON_REC(FLT_152), c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl);
                flt_dmtl_pump_stage = fmon_fault_active;
                if (FMON(FLT_152).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT_152);
            } else {
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_152), c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl);
                flt_dmtl_pump_stage = fmon_fault_active;
                if (FMON(FLT_152).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT_152);
                fmon_obd_cycle_en = 0;
            }
        } else
            v_41B46--;
    } else
        v_41B46 = c_t_v_dmtl_max_diag;
    if (b_FD58_8) {
        if (!b_FD56_8) {
            vl_41B50 = 0;
            vl_41B54 = 0;
            vl_41B58 = 0;
            b_FD56_8 = 1;
            v_41B40 = c_t_dly_det_refu;
        } else {
            vl_41B50 = lerp_u16_q16(vl_41B50, v_41B1C, v_404B0 == 0 ? c_crlc_cur_dmtl_fil : c_crlc_cur_dmtl_fil_lim);
            vl_41B54 = lerp_u16_q16(vl_41B54, v_41B1C, c_crlc_cur_dmtl_fil_lim);
            if (b_FD58_14 && b_FD58_11) {
                if (v_41B40 > 0)
                    v_41B40--;
            } else
                v_41B40 = c_t_dly_det_refu;
            vl_41B58 = lerp_u16_q16(vl_41B58, v_41B56, v_41B40 == 0 ? c_crlc_cur_dmtl_fil_refu : c_crlc_cur_dmtl_fil_lim);
        }
    }

    if (v_404AD == 0) {
        b_FD60_10 = 0;
        if (dmtl_fsm_state == 1 || dmtl_fsm_state == 7) {
            if (c_t_dly_dmtls <= v_41B3A) {
                if (v_41B1E > dmtl_pump_cur_adc)
                    ;
                else
                    v_41B1E = dmtl_pump_cur_adc;
                if (v_41B22 < dmtl_pump_cur_adc)
                    ;
                else
                    v_41B22 = dmtl_pump_cur_adc;
                v_41B28 = sub_u16_sat(v_41B1E, v_41B22);
                if (v_41B28 > c_cur_dmtl_ref_dif_max) {
                    if (!b_FD56_9) {
                        b_FD60_10 = 1;
                        if (++v_41AF4 < 1)
                            v_41AF4 = 0xFFFF;
                        if (++v_404B2 < 1)
                            v_404B2 = 0xFF;
                    }
                    b_FD56_9 = 1;
                }
            } else
                v_41B1E = v_41B22 = dmtl_pump_cur_adc;
        }
        if (v_41B40 == 0 && (dmtl_fsm_state == 2 || dmtl_fsm_state == 3 || dmtl_fsm_state == 4 || dmtl_fsm_state == 5 || dmtl_fsm_state == 6)) {
            v_41B16 = sub_u16_s16_sat(v_41B56, v_41B5A);
            if (v_41B16 > c_thd_cur_dmtl_dif_refu)
                b_FD58_4 = 1;
            else if (!dmtl_eol_test_req && v_41B16 < c_thd_cur_dmtl_dif_fuc)
                b_FD58_3 = 1;
        }
        b_FD62_0 = 0;
        if (b_FD58_14 && b_FD58_11 && !b_FD5A_0 && !dmtl_eol_test_req && v_41B40 == 0) {
            if (dmtl_pump_cur_adc > v_41B20)
                v_41B20 = dmtl_pump_cur_adc;
            if (sub_u16_sat(v_41B20, dmtl_pump_cur_adc) > c_thd_cur_dmtl_dif_mes) {
                if (v_41B3E != 0) {
                    v_41B3E--;
                    if (v_41B3E == 0) {
                        b_FD64_12 = 1;
                        b_FD62_0 = 1;
                        if (++v_41AF4 < 1)
                            v_41AF4 = 0xFFFF;
                        if (++v_404B2 < 1)
                            v_404B2 = 0xFF;
                    }
                }
            } else
                v_41B3E = c_t_dly_cur_dmtl_dif_mes;
        } else {
            v_41B3E = c_t_dly_cur_dmtl_dif_mes;
            v_41B20 = 0;
        }
        if (b_FD64_5) {
            v_41B5C = 0;
            v_41B5E = 0;
            b_FD58_7 = 0;
        } else if (!b_FD58_7) {
            v_41B5C = add_u16_sat(v_411C0, v_41B5E);
            if (v_41B5C > c_dist_refu_rough_leak_susp_min)
                b_FD58_7 = 1;
        }
        b_FD64_1 = 0;
        if (b_FD58_7 && (b_FD62_8 || dmtl_ref_phase_en || dmtl_fault_latched)) {
            if (!b_FD66_6)
                b_FD64_1 = 1;
            b_FD66_6 = 1;
        } else
            b_FD66_6 = 0;
        b_FD62_4 &= !b_FD64_1;
#if SW_VERSION == 430037   /* 430037 derives b37_FD62_14 here */
        b_FD62_4 |= b_FD62_2 & b_FD66_1;
        if (b_FD5E_9 || ((c_cod_2_dmtl & 0x80) == 0x80 && v_41B3C < c_t_ast_dmtl_max))
            b37_FD62_14 = 1;
        else
            b37_FD62_14 = 0;
        if (dmtl_afterrun_req && b_FD56_15) {
            if (!dmtl_eol_test_req && !b37_FD62_14)
                b_FD64_6 = 1;
        } else if (b_FD64_2 || b_FD62_4)
            b_FD64_6 = 0;
        b_FD64_2 = b_FD64_1;
        if ((b_FD64_1 && b_FD64_6) || (dmtl_afterrun_req && b_FD56_15 && dmtl_eol_test_req)) {
#else
        if ((b_FD62_4 |= b_FD62_2 & b_FD66_1) || (!(!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15) && b_FD64_2))
            b_FD64_6 = 0;
        if (!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15 && !dmtl_eol_test_req)
            b_FD64_6 = 1;
        b_FD64_2 = b_FD64_1;
        if ((b_FD64_1 && b_FD64_6) || (!b_FD6A_2 && dmtl_afterrun_req && b_FD56_15 && dmtl_eol_test_req)) {
#endif
            b_FD5C_11 = 1;
            b_FD66_0 = 1;
        } else
            b_FD66_0 = 0;
        b_FD64_3 = !dmtl_afterrun_req && b_FD56_15 && !VSEL(b_FD6A_2, b37_FD62_14);
        if (b_FD66_0 || b_FD64_3) {
            if (!b_FD56_12) {
                if (++v_41AF6 < 1)
                    v_41AF6 = 0xFFFF;
                v_40564 = v_41B0E;
                v_40566 = v_41B10;
                v_40570 = v_41B12;
                v_40572 = v_41B14;
            }
            b_FD56_12 = 1;
        } else
            b_FD56_12 = 0;
        if (b_FD64_3) {
            b_FD64_4 = 1;
            b_FD5C_11 = 0;
            b_FD62_4 = 0;
            b_FD64_6 = 0;
        } else
            b_FD64_4 = 0;
        b_FD58_6 = 0;
        if (b_FD62_4 || b_FD64_6) {
            if (!b_FD58_5)
                b_FD58_6 = 1;
            b_FD58_5 = 1;
        } else if (b_FD64_1)
            b_FD58_5 = 0;
        b_FD64_5 = b_FD58_6 || flag_vs_valid || b_FD64_4;
        b_FD68_1 = 0;
        if (!b_FD66_15) {
            if ((sint16)v_404B2 > (b_FD56_1 ? (sint16)c_sum_cnl_small_leak_mes_max_h : (sint16)c_sum_cnl_small_leak_mes_max)) {
                if (!b_FD66_15) {
                    b_FD68_1 = 1;
                    b_FD66_14 = 1;
                }
                b_FD66_15 = 1;
            }
        } else {
            v_404B2 = 0;
            b_FD66_15 = 0;
        }
        b_FD68_2 = 0;
        if (b_FD66_14 && !b_FD68_3)
            b_FD68_2 = 1;
        b_FD68_3 = b_FD66_14;
        b_FD68_4 = 0;
        if (dmtl_pump_on_req && !b_FD68_5)
            b_FD68_4 = 1;
        b_FD68_5 = dmtl_pump_on_req;
        if ((b_FD68_4 && !dmtl_pump_chk_done) || (b_FD68_1 && dmtl_pump_chk_done && b_FD66_14))
            b_FD5C_9 = 0;
        else if (dmtl_pump_chk_done && b_FD68_4)
            b_FD5C_9 = 1;
        if ((b_FD68_4 && !dmtl_ref_chk_done) || (b_FD68_1 && dmtl_ref_chk_done && b_FD66_14))
            b_FD5C_10 = 0;
        else if (dmtl_ref_chk_done && b_FD68_4)
            b_FD5C_10 = 1;
        if ((b_FD68_4 && !dmtl_leak_chk_done) || (b_FD68_1 && dmtl_leak_chk_done && b_FD66_14))
            b_FD64_7 = 0;
        else if (dmtl_leak_chk_done && b_FD68_4)
            b_FD64_7 = 1;
        if ((b_FD68_2 && !b_FD66_15) ||
                (b_FD68_1 && b_FD68_2 && (dmtl_pump_chk_done || dmtl_ref_chk_done || dmtl_leak_chk_done) && b_FD68_4) ||
                (b_FD66_15 && (dmtl_pump_chk_done || dmtl_ref_chk_done || dmtl_leak_chk_done) && b_FD68_4))
            b_FD66_11 = 0;
        else if (b_FD68_1 && b_FD68_2)
            b_FD66_11 = 1;
        b_FD68_6 = 0;
        if (dmtl_pump_chk_done || dmtl_ref_chk_done || b_FD64_7) {
            if (!b_FD68_7)
                b_FD68_6 = 1;
            b_FD68_7 = 1;
        } else
            b_FD68_7 = 0;
        b_FD68_8 = 0;
        if (b_FD68_9 && !b_FD66_11)
            b_FD68_8 = 1;
        b_FD68_9 = b_FD66_11;
        b_FD68_10 = 0;
        if ((!b_FD66_11 && dmtl_pump_on_req) || (b_FD68_6 && b_FD66_15) || (b_FD66_11 && b_FD66_14) || (b_FD68_8 && b_FD68_2)) {
            if (!b_FD68_11)
                b_FD68_10 = 1;
            b_FD68_11 = 1;
        } else
            b_FD68_11 = 0;
        if (b_FD68_10) {
            if (b_FD68_7 || b_FD66_11) {
                if (b_FD64_7)
                    fmon_fault_type = 4;
                else if (b_FD5C_10)
                    fmon_fault_type = 2;
                else if (b_FD5C_9)
                    fmon_fault_type = 1;
                else if (b_FD66_11)
                    fmon_fault_type = 8;
            } else
                b_FD56_0 = 1;
            v_404A4 = dmtl_ref_cur_lim >> 8;
            v_404A7 = (uint16)(dmtl_phase_tmr >> 4 < 0xFF ? dmtl_phase_tmr >> 4 : 0xFF);
            fmon_obd_cycle_en = 1;
            fmon_report_notype(FMON_REC(FLT_154), c_6DDCA, 1, 1);
            b_FDC4_10 = fmon_fault_active;
            if (FMON(FLT_154).st & FMON_ST_TESTED)
                FLT_CLR(v_410E0, FLT_154);
            fmon_obd_cycle_en = 0;
            b_FD56_10 = 1;
            v_4056C = v_404B2;
            v_4056E = b_FD56_1 ? (uint16)c_sum_cnl_small_leak_mes_max_h : (uint16)c_sum_cnl_small_leak_mes_max;
        }
        if (b_FD56_12) {
            b_FD56_11 = 1;
            if (b_FD5C_11) {
                fmon_fault_type = 1;
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                b_FDC4_11 = fmon_fault_active;
                if (FMON(FLT_155).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT_155);
                fmon_obd_cycle_en = 0;
            } else {
                FLT_CLR(v_4110C, FLT_155);
                if (nzw(FMON(FLT_155).flags & 1)) {
                    fmon_obd_cycle_en = 1;
                    fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                    b_FDC4_11 = fmon_fault_active;
                    if (FMON(FLT_155).st & FMON_ST_TESTED)
                        FLT_CLR(v_410E0, FLT_155);
                    fmon_obd_cycle_en = 0;
                    if (!b_FD5C_2)
                        b_FD54_15 = 1;
                }
            }
        }
        b_FD5C_14 = b_FDC4_11 && nzw(FMON(FLT_155).flags & 1);
        b_FD58_2 = 0;
        if (b_FD58_1) {
            if (!b_FD58_0) {
                b_FD58_2 = 1;
                v_40568 = dmtl_pump_cur_adc;
                v_4056A = dmtl_ref_cur_lim;
            }
            b_FD58_0 = 1;
            if (b_FD5C_12) {
                fmon_fault_type = 2;
                fmon_obd_cycle_en = 1;
                fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                b_FDC4_11 = fmon_fault_active;
                if (FMON(FLT_155).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT_155);
                fmon_obd_cycle_en = 0;
            } else {
                FLT_CLR(v_4110C, FLT_155);
                if (nzw(FMON(FLT_155).flags & 3)) {
                    fmon_obd_cycle_en = 1;
                    fmon_report_notype(FMON_REC(FLT_155), c_6DDE0, 1, 1);
                    b_FDC4_11 = fmon_fault_active;
                    if (FMON(FLT_155).st & FMON_ST_TESTED)
                        FLT_CLR(v_410E0, FLT_155);
                    fmon_obd_cycle_en = 0;
                    b_FD54_15 = 1;
                }
            }
        }
        b_FD5C_15 = b_FDC4_11 && nzw(FMON(FLT_155).flags & 2);
        if (flag_igk_on) {
            if (++v_404AB < 1)
                v_404AB = 0xFF;
        }
#if SW_VERSION == 430037
        else
            v_404AB = 0;
#endif
        if (b_FDC6_0)
            dmtl_run_inhibit = 0;
        else if (v_404AB >= c_t_dly_igk_ftl)
            dmtl_run_inhibit = 1;
        if (dmtl_ref_phase_en) {
            b_FD5E_10 = 0;
            b_FD5E_9 = 0;
        } else if (add_u8_sat(c_ftl_dmtl_max, c_hys_ftl_dmtl) < can_rx_fuel_level) {
            b_FD5E_9 = 1;
            b_FD5E_10 = 0;
        } else {
            if (sub_u8_sat(c_ftl_dmtl_max, c_hys_ftl_dmtl) > can_rx_fuel_level)
                b_FD5E_9 = 0;
            if (sub_u8_sat(c_ftl_dmtl_min, c_hys_ftl_dmtl) > can_rx_fuel_level)
                b_FD5E_10 = 1;
            else if (add_u8_sat(c_ftl_dmtl_min, c_hys_ftl_dmtl) < can_rx_fuel_level)
                b_FD5E_10 = 0;
        }
        if (flt_cp_valve_stage || flt_cp_purge_flow || flt_dmtl_valve_stage || flt_dmtl_pump_stage) {
            b_FD5C_13 = 1;
            b_FD54_10 = 0;
        } else {
            b_FD5C_13 = 0;
            b_FD54_10 = 1;
        }
        if (vb > c_vb_dmtl_min && vb <= c_vb_dmtl_max) {
            v_41B48 = c_t_vb_dly_dmtl;
            b_FD68_0 = 1;
        } else if (v_41B48 == 0)
            b_FD68_0 = 0;
        else
            v_41B48--;
        b_FD68_12 = (uint8)(FMON(FLT_155).st & 4) == 0 && ecu_sys_state == 4 && b_FD54_10 && (b_FDC2_5 || amb_press > c_amp_dmtl_max) &&
            (can_rx_slot1_valid || c_conf_cru_main_swi != 0 || (v_s8_40101 > c_tam_dmtl_min && v_s8_40101 <= c_tam_dmtl_max)) &&
            (b_FD2C_15 || tco_st >= c_tco_st_dmtl_min) && v_40726 < c_lam_mv_dif_cp_dmtl_max &&
            (dmtl_ref_phase_en || dmtl_fault_latched || (dmtl_run_inhibit && !b_FD5E_10)) && (flag_vs_valid || vs < c_vs_dmtl_max) &&
            v_400FD != 2 && !dmtl_eol_test_req && b_FD68_0;
        if (!b_FD5E_9 && (dmtl_run_inhibit || dmtl_ref_phase_en || dmtl_fault_latched) && v_41B3C >= c_t_ast_dmtl_max && b_FD68_12)
            b_FD5A_5 = 1;
        else {
            if (b_FD5A_5 && !b_FD56_11 && !b_FD58_0)
                FLT_CLR(v_410F6, FLT_155);
            b_FD5A_5 = 0;
        }
        if (b_FD5A_5 && v_41B44 > c_t_es_dmtl_min) {
            if (!b_FD5A_8) {
                if (++v_404A8 < 1)
                    v_404A8 = 0xFF;
            }
            b_FD5A_8 = 1;
        } else
            b_FD5A_8 = 0;
        b_FD5A_9 = b_FD54_10 && c_cod_dmtl == 2;
        b_FD5A_10 = 0;
        if (b_FD58_8)
            b_FD5A_11 = 1;
        else {
            if (b_FD5A_11)
                b_FD5A_10 = 1;
            b_FD5A_11 = 0;
        }
        if ((c_cod_2_dmtl & 2) != 2 && (((c_cod_2_dmtl & 4) == 4 && b_FD62_0) || b_FD60_10))
            b_FD5A_6 = 1;
        if ((b_FD5A_8 && (v_404A8 >= c_sum_ena_rough_leak_max || b_FD5A_6)) || b_FD5A_9) {
            b_FD68_13 = 1;
#if SW_VERSION == 430037
            b_FD68_14 = 0;
#endif
            v_404B3 = 0;
            v_404B4 = 0;
        } else
            b_FD68_13 = 0;
        if ((c_cod_2_dmtl & 0x40) == 0x40) {
#if SW_VERSION == 430069   /* 430037: re-armed by b_FD60_14, no b_FD6A_0/1 edge */
            b_FD6A_0 = 0;
            if ((b_FD62_2 && b_FD62_8) || (b_FD5C_11 && b_FD56_12)) {
                if (!b_FD6A_1)
                    b_FD6A_0 = 1;
                b_FD6A_1 = 1;
            } else
                b_FD6A_1 = 0;
#endif
            if (b_FD5A_10 && (v_404B3 > c_sum_cnl_rough_leak_mes_fuc_max || v_404B4 > c_sum_rep_rough_leak_mes_fuc_max))
                b_FD68_14 = 0;
            else if (VSEL(b_FD6A_0, b_FD60_14))
                b_FD68_14 = 1;
        }
#if SW_VERSION == 430037
        b_FD6A_2 = b_FD68_14 && b_FD68_12;
#else
        b_FD6A_2 = b_FD68_14 && b_FD68_12 && !b_FD68_15;
#endif
        b_FD5E_4 = 0;
        if (b_FD68_13 || b_FD6A_2) {
            if (!b_FD62_13)
                b_FD62_14 = 1;
            b_FD62_13 = 1;
        } else {
            if (b_FD62_13)
                b_FD5E_4 = 1;
            b_FD62_13 = 0;
        }
        if (b_FD5A_10)
            b_FD5A_15 = 1;
        if (b_FD5A_9 || b_FD5A_12)
            b_FD5A_15 = 0;
        if (b_FD5E_4 || b_FD5A_10 || b_FD5A_15 || b_FD5A_12)
            b_FD62_14 = 0;
        b_FD62_11 = b_FD62_14 && (b_FD64_11 || b_FD5A_9);
        if (b_FD62_11 && b_FD56_7) {
            if (!b_FD5A_14) {
                if (++v_404A9 < 1)
                    v_404A9 = 0xFF;
#if SW_VERSION != 430037   /* 430037 has no b_FD68_15 latch: counts unconditionally */
                if (!b_FD68_13)
#endif
                {
                    if (++v_404B3 < 1)
                        v_404B3 = 0xFF;
                }
            }
            b_FD5A_14 = 1;
        } else
            b_FD5A_14 = 0;
        b_FD5A_12 = c_cod_dmtl == 8 || b_FD60_13;
        if (b_FD5A_10 || c_cod_dmtl == 8)
            v_404A8 = 0;
        if (c_cod_dmtl == 4) {
            b_FD58_12 = 1;
            v_404AA = 0;
            b_FD5C_5 = 0;
            b_FD5C_8 = 0;
            if (!dmtl_eol_test_req)
                b_FD5C_1 = 1;
        }
        if (b_FD58_12 || b_FD5C_5)
            v_404A9 = 0;
        if (b_FD58_12 || b_FD5C_6)
            v_404AA = 0;
        if (b_FD60_11 && !b_FD5A_7) {
            if (++v_404AA < 1)
                v_404AA = 0xFF;
        }
        if (b_FD5C_7)
            b_FD5C_8 = 0;
        if (b_FD58_2 || v_404AA >= c_sum_ena_small_leak_test_max)
            b_FD5C_8 = 1;
        b_FD5C_7 = b_FD5C_8 & b_FD5C_3;
        if (b_FD62_2 && b_FD62_8 && !b_FD62_6) {
            b_FD60_14 = 1;
            v_404B3 = 0;
            v_404B4 = 0;
        } else
            b_FD60_14 = 0;
        b_FD62_6 = b_FD62_2 && b_FD62_8;
        if ((b_FD5C_15 && ((b_FD5C_3 && (c_cod_2_dmtl & 0x20) != 0x20) || (b_FD56_3 && (c_cod_2_dmtl & 0x20) == 0x20))) ||
                b_FD60_14 || v_404A9 >= c_sum_ena_rough_leak_test_max) {
            b_FD5C_6 = 1;
            b_FD5C_5 = 1;
        } else {
            b_FD5C_6 = 0;
            if (b_FD5C_7) {
                b_FD5C_5 = 0;
                v_404AA = 0;
            }
        }
        b_FD56_3 = 0;
        if (vb > c_vb_dmtl_asa_min && vb <= c_vb_dmtl_asa_max) {
            v_41B4A = c_t_vb_dly_dmtl;
            b_FD64_15 = 1;
        } else if (v_41B4A == 0)
            b_FD64_15 = 0;
        else
            v_41B4A--;
        b_FD5C_0 = opst_stop && (dmtl_eol_test_req || c_cod_dmtl == 1) && b_FD54_10 && b_FD64_15;
        if ((b_FD5A_5 && ((b_FD5A_7 && v_41B44 > c_t_es_dmtl_min) || (!b_FD5A_7 && b_FD5C_5))) || b_FD5C_0) {
            if (!b_FD66_2)
                b_FD62_15 = 1;
            b_FD66_2 = 1;
        } else {
            if (b_FD66_2)
                b_FD62_15 = 0;
            b_FD66_2 = 0;
        }
        if (b_FD5C_1)
            b_FD66_3 = 0;
        else if (b_FD5C_3)
            b_FD66_3 = 1;
        else if (b_FD5C_0)
            b_FD66_3 = 0;
        if (b_FD66_3 || b_FD5C_1)
            b_FD62_15 = 0;
        b_FD5C_1 = 0;
        b_FD62_12 = b_FD62_15 && (b_FD64_11 || b_FD5C_0);
        b_FD60_11 = 0;
        if (b_FD62_12 && b_FD56_7) {
            if (!b_FD5C_2)
                b_FD60_11 = 1;
            b_FD5C_2 = 1;
        } else
            b_FD5C_2 = 0;
#if SW_VERSION != 430037
        if (b_FD68_13 || b_FD5C_2)
            b_FD68_15 = 1;
#endif
        if (b_FD5C_2 && (b_FD60_10 || b_FD62_0)) {
            b_FD5A_7 = 1;
            v_404A9 = 0;
            v_404AA = 0;
            b_FD5C_8 = 0;
        }
        if (ecu_sys_state == 4) {
            if (b_FD62_15 || b_FD62_14)
                b_FD54_9 = 1;
            else if (v_404B1 == 0)
                b_FD54_9 = 0;
            else
                v_404B1--;
            if (!b_FD64_11) {
                if (v_404AF == 0)
                    b_FD64_11 = 1;
                else
                    v_404AF--;
            }
        } else {
            v_404B1 = c_t_dly_req_pwl_dmtl;
            v_404AF = c_t_dly_es_pwl;
            b_FD54_9 = 0;
            b_FD64_11 = 0;
        }
        if (b_FD5C_2 || b_FD5A_14) {
            if (!b_FD5A_13) {
                b_FD58_13 = 0;
                b_FD58_4 = 0;
                b_FD58_3 = 0;
                b_FD64_13 = 0;
            }
            b_FD5A_13 = 1;
        } else
            b_FD5A_13 = 0;
        if (!b_FD58_13) {
            if (b_FD58_8) {
                if (v_41B18 < c_t_dmtl_max)
                    v_41B18++;
            } else
                v_41B18 = 0;
            if ((b_FD58_8 && (b_FD58_4 || b_FD58_3 || b_FD64_13 || b_FD56_9 || b_FD64_12)) || v_41B18 >= c_t_dmtl_max) {
                b_FD58_13 = 1;
                if (dmtl_eol_test_req) {
                    dmtl_timeout();
                    dmtl_diag_result = 2;
                    ds2_clr_fd66_45_v41b64();
                }
                dmtl_pump_flags_reset();
                if (b_FD56_11 || b_FD58_0)
                    goto done;
                goto clr;
            } else if (b_FD5A_13 || dmtl_fsm_state == 12) {
                switch (dmtl_fsm_state) {
                case 0:
                    b_FD58_1 = 0;
                    b_FD56_13 = 0;
                    b_FD62_1 = 0;
                    v_41B3A = 0;
                    dmtl_ref_cur_lim = 0;
                    b_FD58_8 = 1;
                    b_FD58_11 = 1;
                    dmtl_fsm_state = 1;
                    b_FDCE_2 = 1;
                    if (!ds2_act_dmtl_pump_ovr)
                        b_FDCC_2 = 1;
                    if (++v_41AFA < 1)
                        v_41AFA = 0xFFFF;
                    v_41B3E = c_t_dly_cur_dmtl_dif_mes;
                    b_FD64_12 = 0;
                    v_41B20 = 0;
                    v_404A2 = 0;
                    v_404A4 = 0;
                    v_404A3 = 0;
                    b_FD56_9 = 0;
                    b_FD56_8 = 0;
                    b_FD64_14 = 0;
                    dmtl_pump_on_req = 0;
                    b_FD5C_12 = 0;
                    dmtl_afterrun_req = 0;
                    b_FD66_12 = 0;
                    v_41B2E = 0;
                    v_41B30 = 0;
                    if (b_FD66_11) {
                        dmtl_ref_chk_done = 0;
                        dmtl_pump_chk_done = 0;
                        dmtl_leak_chk_done = 0;
                    }
                    break;
                case 1:
                    dmtl_ref_cur_lim = add_u16_sat(dmtl_pump_cur_adc, c_cur_dmtl_ref_ofs);
                    if (++v_41B3A > c_t_ref_leak_mes_max) {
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
                        v_41B30 = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                        v_41B2E = add_u16_s16_sat(dmtl_ref_cur_lim, c_cur_dmtl_cor_fil_ofs_amp);
                        b_FD64_14 = 0;
                        v_41B4E = v_41B62;
                        b_FD58_14 = 1;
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
                        v_41B30 = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                    }
                    v_41B2A = dmtl_pump_cur_adc;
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
#if SW_VERSION == 430037   /* no b_FD56_1 table split; threshold compared in place */
                    if (((dmtl_ref_phase_en || dmtl_fault_latched) ? c_t_dmtl_rough_leak_test : tab_curve_near_u16(LAM_TAB_61EC, can_rx_fuel_level)) < dmtl_phase_tmr) {
#else
                    if (dmtl_ref_phase_en || dmtl_fault_latched)
                        t = c_t_dmtl_rough_leak_test;
                    else if (b_FD56_1)
                        t = tab_curve_near_u16(LAM_TAB_61EC, can_rx_fuel_level);
                    else
                        t = tab_curve_near_u16(LAM_TAB_61E4, can_rx_fuel_level);
                    if (t < dmtl_phase_tmr) {
#endif
                        v_41B0E = v_41B2A;
                        v_41B10 = v_41B30;
                        v_41B12 = 0xFFFF;
                        v_41B14 = 0;
                        if (v_41B2A < v_41B30) {
                            dmtl_fsm_state = 3;
                            b_FD66_12 = 1;
                            b_FD58_14 = 1;
                            dmtl_valve_cmd = 1;
                            if (!ds2_act_dmtl_valve_ovr)
                                dmtl_valve_out = 1;
                            v_41B6A = sub_u16_sat(dmtl_ref_cur_lim, mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                            v_41B68 = dmtl_pump_cur_adc;
                        } else {
                            dmtl_fsm_state = 4;
                            dmtl_afterrun_req = 0;
                            b_FD56_13 = 1;
                        }
                    } else if (dmtl_phase_tmr > c_t_ref_test_rough_leak) {
                        v_41B0E = v_41B2A;
                        v_41B10 = v_41B30;
                        v_41B12 = 0xFFFF;
                        v_41B14 = 0;
                        if (v_41B2A >= v_41B30) {
                            dmtl_fsm_state = 4;
                            dmtl_afterrun_req = 0;
                            b_FD56_13 = 1;
                        }
                    }
                    break;
                case 3:
                    dmtl_phase_tmr++;
                    v_41B68 = dmtl_pump_cur_adc;
                    if (dmtl_pump_cur_adc < dmtl_cur_baseline) {
                        dmtl_cur_baseline = dmtl_pump_cur_adc;
                        dmtl_cur_delta = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_baseline);
                        v_41B6A = sub_u16_sat(dmtl_ref_cur_lim, mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                    }
                    if (v_41B68 >= v_41B6A) {
                        dmtl_fsm_state = 4;
                        dmtl_afterrun_req = 0;
                        b_FD56_13 = 1;
                        break;
                    }
                    if ((dmtl_ref_phase_en || dmtl_fault_latched ? c_t_dmtl_small_leak_test : tab_curve_near_u16(LAM_TAB_61F4, can_rx_fuel_level)) < dmtl_phase_tmr) {
                        dmtl_fsm_state = 7;
                        v_41B3A = 0;
                        dmtl_ref_cur_lim = 0;
                        dmtl_pump_on_req = 0;
                        b_FD62_1 = 1;
                        b_FD58_14 = 0;
                        dmtl_valve_cmd = 0;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 0;
                        b_FD64_14 = 0;
                    }
                    break;
                case 4:
                    if (b_FD5C_2) {
                        b_FD66_12 = 0;
                        dmtl_fsm_state = 5;
                        v_41B38 = 0;
                        v_41B1A = dmtl_pump_cur_adc;
                        b_FD56_13 = 0;
                        b_FD58_14 = 1;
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
                            ds2_clr_fd66_45_v41b64();
                        }
                        dmtl_fsm_state = 12;
                    }
                    break;
                case 5:
                    v_41B38++;
                    v_41B24 = absdiff_u16(dmtl_pump_cur_adc, v_41B1A);
                    dmtl_phase_tmr++;
                    if (dmtl_pump_cur_adc > dmtl_ref_cur_lim) {
                        dmtl_fsm_state = 8;
                        v_41B2C = dmtl_pump_cur_adc;
                        dmtl_leak_chk_done = 0;
                        dmtl_ref_chk_done = 0;
                        dmtl_pump_chk_done = 0;
                        dmtl_pump_on_req = 1;
                        break;
                    }
                    if ((dmtl_ref_phase_en || dmtl_fault_latched ? c_t_cur_dmtl_stat : tab_dmap_wb_u16(LAM_TAB_61FC, dmtl_cur_delta, can_rx_fuel_level)) < v_41B38 &&
                            (dmtl_ref_phase_en || dmtl_fault_latched ? c_t_dmtl_small_leak_test : tab_curve_near_u16(LAM_TAB_61F4, can_rx_fuel_level)) < dmtl_phase_tmr) {
                        v_41B1A = dmtl_pump_cur_adc;
                        dmtl_fsm_state = 6;
                        v_41B38 = 0;
                        v_41B66 = dmtl_pump_cur_adc;
                        b_FD66_13 = 1;
                        break;
                    }
                    if (v_41B24 >= c_cur_dmtl_dif_cur_dmtl_stat) {
                        v_41B38 = 0;
                        v_41B1A = dmtl_pump_cur_adc;
                    }
                    break;
                case 6:
                    v_41B38++;
                    dmtl_phase_tmr++;
                    v_41B24 = absdiff_u16(dmtl_pump_cur_adc, v_41B66);
                    if (v_41B24 > c_cur_dmtl_dif_cur_dmtl_stat) {
                        b_FD66_13 = 0;
                        dmtl_fsm_state = 5;
                        v_41B38 = 0;
                        v_41B1A = dmtl_pump_cur_adc;
                        b_FD56_13 = 0;
                        b_FD58_14 = 1;
                        dmtl_valve_cmd = 1;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 1;
                        break;
                    }
                    if (mulfrac_u16(dmtl_ref_phase_en || dmtl_fault_latched ? c_t_cur_dmtl_stat : tab_dmap_wb_u16(LAM_TAB_61FC, dmtl_cur_delta, can_rx_fuel_level), c_fac_t_cur_dmtl_stat_len) < v_41B38) {
                        b_FD66_13 = 0;
                        dmtl_fsm_state = 7;
                        v_41B2A = dmtl_pump_cur_adc;
                        v_41B3A = 0;
                        dmtl_ref_cur_lim = 0;
                        b_FD58_14 = 0;
                        dmtl_valve_cmd = 0;
                        if (!ds2_act_dmtl_valve_ovr)
                            dmtl_valve_out = 0;
                        dmtl_pump_on_req = 0;
                        b_FD64_14 = 0;
                    }
                    break;
                case 7:
                    dmtl_ref_cur_lim = add_u16_sat(dmtl_pump_cur_adc, c_cur_dmtl_ref_ofs);
                    dmtl_cur_baseline = sub_u16_sat(dmtl_ref_cur_lim, dmtl_cur_delta);
                    v_41B30 = add_u16_sat(dmtl_cur_baseline, mulfrac_u16(tab_dcurve_w_u16(LAM_TAB_6208, dmtl_cur_delta), dmtl_cur_delta));
                    v_41B6A = sub_u16_sat(VSEL(dmtl_ref_cur_lim, dmtl_pump_cur_adc), mulfrac_u16(dmtl_cur_delta, tab_dcurve_w_u16(LAM_TAB_6210, dmtl_cur_delta)));
                    if (++v_41B3A > c_t_ref_leak_mes_rep_max) {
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
                        if (!b_FD66_12) {
                            v_41B0E = v_41B2A;
                            v_41B10 = v_41B30;
                            v_41B12 = 0xFFFF;
                            v_41B14 = 0;
                        } else {
                            v_41B12 = v_41B68;
                            v_41B14 = v_41B6A;
                            v_41B0E = 0xFFFF;
                            v_41B10 = 0;
                        }
                        if ((b_FD66_12 && v_41B68 < v_41B6A) || (!b_FD66_12 && v_41B2A < v_41B30)) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            dmtl_fsm_state = 10;
                            break;
                        }
                        if (v_41B2A >= v_41B30 && b_FD62_1) {
                            b_FD62_1 = 0;
                            dmtl_phase_tmr = 0;
                            dmtl_fsm_state = 4;
                            b_FD64_14 = 0;
                            v_41B4E = v_41B62;
                            dmtl_afterrun_req = 0;
                            b_FD56_13 = 1;
                            break;
                        }
                        v_41B2C = v_41B1A;
                        if (!b_FD62_1) {
                            dmtl_leak_chk_done = 0;
                            dmtl_ref_chk_done = 0;
                            dmtl_pump_chk_done = 0;
                            dmtl_pump_on_req = 1;
                            if (v_41B2C <= dmtl_ref_cur_lim)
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
                    b_FD5C_12 = 0;
                    b_FD58_1 = 1;
                    if (++v_41AF8 < 1)
                        v_41AF8 = 0xFFFF;
                    break;
                case 9:
                    v_404A4 = dmtl_ref_cur_lim >> 8;
                    v_404A3 = dmtl_cur_baseline >> 8;
                    v_404A2 = dmtl_pump_cur_adc >> 8;
                    b_FD5C_12 = 1;
                    b_FD58_1 = 1;
                    if (dmtl_eol_test_req) {
                        dmtl_timeout();
                        dmtl_diag_result = 2;
                    }
                    dmtl_fsm_state = 12;
                    if (++v_41AF8 < 1)
                        v_41AF8 = 0xFFFF;
                    break;
                case 10:
                    v_404A4 = dmtl_ref_cur_lim >> 8;
                    v_404A3 = dmtl_cur_baseline >> 8;
                    v_404A2 = dmtl_pump_cur_adc >> 8;
                    dmtl_afterrun_req = 1;
                    b_FD56_13 = 1;
#if SW_VERSION != 430037
                    if (!b_FD68_15)
#endif
                    {
                        if (++v_404B4 < 1)
                            v_404B4 = 0xFF;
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
                        ds2_clr_fd66_45_v41b64();
                    if (!b_FD56_9 && !b_FD64_12) {
                        b_FD5A_6 = 0;
                        b_FD5A_7 = 0;
                        b_FD66_14 = 1;
                        v_404B2 = 0;
                        b_FD66_15 = 0;
                    }
                    b_FD58_8 = 0;
                    b_FD58_14 = 0;
                    dmtl_valve_cmd = 0;
                    if (!ds2_act_dmtl_valve_ovr)
                        dmtl_valve_out = 0;
                    b_FD58_11 = 0;
                    b_FDCE_2 = 0;
                    if (!ds2_act_dmtl_pump_ovr)
                        b_FDCC_2 = 0;
                    dmtl_fsm_state = 0;
                    b_FD58_1 = 0;
                    b_FD56_13 = 0;
                    b_FD62_1 = 0;
                    v_41B3C = 0;
                    break;
                }
            } else if (b_FD58_8 && !b_FD58_15) {
                if (dmtl_eol_test_req && (!b_FD66_5 || !opst_start)) {
                    dmtl_timeout();
                    dmtl_diag_result = 2;
                    ds2_clr_fd66_45_v41b64();
                }
                dmtl_pump_flags_reset();
                if (!b_FD56_11 && !b_FD58_0)
                    FLT_CLR(v_410F6, FLT_155);
            }
            goto done;
        clr:
            FLT_CLR(v_410F6, FLT_155);
        done:
            ;
        }
        b_FD5C_3 = 0;
        if (b_FD58_8 && b_FD5C_2)
            b_FD5C_4 = 1;
        else {
            if (b_FD5C_4)
                b_FD5C_3 = 1;
            b_FD5C_4 = 0;
        }
        if (b_FD54_10 && opst_stop && (ds2_act_dmtl_pump_ovr || ds2_act_dmtl_valve_ovr || (c_cod_dmtl & 0x20) == 0x20) && v_41B0C > 0) {
            b_FD62_10 = 1;
            v_41B0C--;
            b_FD58_15 = b_FD56_7;
        } else {
            b_FD62_10 = 0;
            b_FD58_15 = 0;
            b_FD28_7 = 0;
            b_FD28_8 = 0;
        }
        if (b_FD58_15) {
            if (ds2_act_dmtl_pump_ovr) {
                if (b_FD28_7) {
                    b_FD5A_0 = 1;
                    b_FDCC_2 = 1;
                } else {
                    b_FD5A_0 = 0;
                    b_FDCC_2 = 0;
                }
            } else if ((c_cod_dmtl & 0x60) == 0x60) {
                b_FD5A_0 = 1;
                b_FDCE_2 = 1;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 1;
            } else {
                b_FD5A_0 = 0;
                b_FDCE_2 = 0;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 0;
            }
            if (ds2_act_dmtl_valve_ovr) {
                if (b_FD28_8) {
                    b_FD5A_1 = 1;
                    dmtl_valve_out = 1;
                } else {
                    b_FD5A_1 = 0;
                    dmtl_valve_out = 0;
                }
            } else if ((c_cod_dmtl & 0xA0) == 0xA0) {
                b_FD5A_1 = 1;
                dmtl_valve_cmd = 1;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 1;
            } else {
                b_FD5A_1 = 0;
                dmtl_valve_cmd = 0;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 0;
            }
        } else {
            if (b_FD5A_0) {
                b_FD5A_0 = 0;
                b_FDCE_2 = 0;
                if (!ds2_act_dmtl_pump_ovr)
                    b_FDCC_2 = 0;
                b_FDCC_2 = 0;
                ds2_act_dmtl_pump_ovr = 0;
            }
            if (b_FD5A_1) {
                b_FD5A_1 = 0;
                dmtl_valve_cmd = 0;
                if (!ds2_act_dmtl_valve_ovr)
                    dmtl_valve_out = 0;
                dmtl_valve_out = 0;
                ds2_act_dmtl_valve_ovr = 0;
            }
        }
        if (b_FD62_11 || b_FD62_12 || b_FD62_10) {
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
        if (b_FD56_13) {
            if (!b_FD56_14)
                b_FD56_15 = 1;
        } else if (b_FD56_14) {
            if (!dmtl_afterrun_req)
                b_FD68_14 = 0;
            v_404B3 = 0;
        }
        b_FD56_14 = b_FD56_13;
        if (!b_FD54_14) {
            if (!b_FD6A_4)
                LAM_HOLD = LAM_HOLD_OFF;
            else {
                if (LAM_HOLD >= 1)
                    LAM_HOLD--;
                else
                    LAM_HOLD = 0;
                if (LAM_HOLD == 0) {
                    b_FD54_14 = 1;
                    LAM_HOLD = LAM_HOLD_ON;
                }
            }
        } else {
            if (LAM_HOLD >= 1)
                LAM_HOLD--;
            else
                LAM_HOLD = 0;
            if (LAM_HOLD == 0) {
                b_FD54_14 = 0;
                LAM_HOLD = LAM_HOLD_OFF;
                b_FD6A_5 = 1;
            }
        }
        if (b_FD6A_5)
            b_FD6A_3 = 0;
        else if (b_FD56_15) {
            if (!dmtl_afterrun_req)
                b_FD6A_3 = 0;
            else
                b_FD6A_3 = 1;
        }
        if (b_FD6A_3 && vs > c_vs_fuc_can_min && flag_igk_on)
            b_FD6A_4 = 1;
        else
            b_FD6A_4 = 0;
    }
    b_FD58_12 = 0;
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

/* dmtl_diag_state_clear (037 0x4E890): DMTL reset: counters v_404A8..v_404BC cleared, v_41B42 = c_t_dly_stop_refu, a fixed
 * set of DMTL flag bits cleared and five set, then b_FD5C_1 set unless dmtl_eol_test_req. 430037 also clears v37_400E1;
 * 430069 also clears b_FD68_15. */
#if SW_VERSION == 430037
extern uint8 v37_400E1;
#endif
/* Zero DMTL leak-diagnostic state counters and buffers. */
void dmtl_diag_state_clear(void) /* 430069: 0x492FC */
{
    v_404A8 = 0;
    v_404A9 = 0;
    v_404AA = 0;
    v_404B5 = 0;
    v_404B6 = 0;
    v_404B7 = 0;
#if SW_VERSION == 430037
    v37_400E1 = 0;
#endif
    v_404B8 = 0;
    v_404B9 = 0;
    v_404BA = 0;
    v_404BB = 0;
    v_404BC = 0;
    v_41B42 = c_t_dly_stop_refu;
    b_FD56_6 = 0;
    b_FD56_10 = 0;
    b_FD56_11 = 0;
    b_FD56_13 = 0;
    b_FD58_0 = 0;
    b_FD58_1 = 0;
    b_FD58_8 = 0;
    b_FD5A_2 = 0;
    b_FD5A_6 = 0;
    b_FD5A_7 = 0;
    b_FD5A_15 = 0;
    b_FD5C_5 = 0;
    b_FD5C_9 = 0;
    b_FD5C_10 = 0;
    b_FD5C_12 = 0;
    dmtl_ref_phase_en = 0;
    dmtl_fault_latched = 0;
    b_FD5E_0 = 0;
    b_FD5E_1 = 0;
    b_FD5E_5 = 0;
    b_FD5E_6 = 0;
    b_FD5E_12 = 0;
    b_FD5E_13 = 0;
    b_FD5E_14 = 0;
    b_FD62_2 = 0;
    b_FD62_3 = 0;
    b_FD62_5 = 0;
    b_FD62_7 = 0;
    b_FD62_8 = 0;
    b_FD62_9 = 0;
    b_FD62_14 = 0;
    dmtl_afterrun_req = 0;
    b_FD64_7 = 0;
    b_FD5C_8 = 0;
    dmtl_ref_chk_done = 0;
    dmtl_pump_chk_done = 0;
    dmtl_leak_chk_done = 0;
    dmtl_pump_on_req = 0;
    v_404B2 = 0;
    b_FD66_15 = 0;
    b_FD66_11 = 0;
    b_FD68_14 = 0;
    b_FD6A_3 = 0;
    v_404B3 = 0;
    v_404B4 = 0;
    b_FD56_4 = 1;
    b_FD58_13 = 1;
    b_FD5A_12 = 1;
    b_FD64_4 = 1;
    b_FD58_12 = 1;
    b_FD56_0 = 0;
    b_FD54_15 = 0;
#if SW_VERSION == 430069
    b_FD68_15 = 0;
#endif
    if (!dmtl_eol_test_req)
        b_FD5C_1 = 1;
}

void dmtl_eol_cp_test(void) /* 430069: 0x493A8; name inferred */
{
    dmtl_eol_test_req = 1;
    v_41B64 = 0;
    b_FD56_10 = 0;
    b_FD56_11 = 0;
    b_FD58_0 = 0;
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
        b_FD66_5 = 1;
}

void dmtl_es_time_check(void) /* 430069: 0x494B6; name inferred */
{
    if (t_ast > 0) {
        v_41B3C = t_ast;
        if (b_FD1E_9 && !b_FD54_11)
            v_41B44 = v_406FA;
        else
            v_41B44 = c_t_es_sub_dmtl;
        if (v_41B44 < c_t_es_dmtl_min)
            b_FD56_3 = 0;
        else
            b_FD56_3 = 1;
    }
}

void dmtl_timeout(void) /* 430069: 0x494EE; name inferred */
{
    v_41B04 = dmtl_ref_cur_lim;
    v_41B06 = dmtl_cur_baseline;
    v_41B08 = v_41AFC;
    if (!b_FD64_15)
        v_404A5 = 0x11;
    else if (b_FD5C_13)
        v_404A5 = 0x12;
    else if (v_41B18 >= c_t_dmtl_max)
        v_404A5 = 0x24;
    else if (b_FD58_4)
        v_404A5 = 0x21;
    else if (b_FD64_13)
        v_404A5 = 0x23;
    else if (b_FD56_9)
        v_404A5 = 0x25;
    else if (b_FD64_12)
        v_404A5 = 0x26;
    else
        v_404A5 = dmtl_fsm_state;
}

/* Clear DMTL pump/valve control flags and status bits. */
void dmtl_pump_flags_reset(void) /* 430069: 0x49578 */
{
    b_FD58_8 = 0;
    b_FD58_14 = 0;
    dmtl_valve_cmd = 0;
    if (!ds2_act_dmtl_valve_ovr)
        dmtl_valve_out = 0;
    b_FD58_11 = 0;
    b_FDCE_2 = 0;
    if (!ds2_act_dmtl_pump_ovr)
        b_FDCC_2 = 0;
    if (!b_FD56_9 && !b_FD64_12) {
        b_FD5A_6 = 0;
        b_FD5A_7 = 0;
        b_FD66_14 = 1;
        v_404B2 = 0;
        b_FD66_15 = 0;
    }
    v_41B38 = 0;
    v_41B3A = 0;
    dmtl_phase_tmr = 0;
    dmtl_ref_cur_lim = 0;
    dmtl_cur_baseline = 0;
    v_41B1A = 0;
    v_41B2A = 0;
    v_41B2C = 0;
    v_41B24 = 0;
    v_41B26 = 0;
    b_FD60_13 = 0;
    b_FD58_1 = 0;
    b_FD56_13 = 0;
    b_FD62_1 = 0;
    v_41B3C = 0;
    dmtl_fsm_state = 0;
}

#pragma c166cc swtab off
