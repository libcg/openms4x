/* sensors.c - sensor processing: temperatures, MAF, ambient pressure, engine speed and load */
#include "ms43.h"
#include "calapi.h"
#include "fmemrec.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "e4bc.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

/* one teg input: raw ADC word -> voltage (in) -> physical value (out) through the curve ip_teg__v_teg */
#define TEG_CONVERT(raw, in, out) \
    (in = ADC_VALUE(raw), tab_axis_x_u16(ldp_v_teg__ip_teg, in), out = tab_curve_u16(ip_teg__v_teg))

#define S8_MIN_BITS 0x80    /* -128 as a byte; t_dly_tco_calc moves it to -127 */

/* fault 1 report with the counting debounce; k is the increment */
#define REPORT_FLT001(k) FLT_REPORT4(FLT_001, c_6D0A4, k, c_abc_max_crk, flt_crank_sensor)

struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

#define SEL(a, b, c, d, e, k, bt) \
    knks_1_6 = a; nl_1___6 = b; knk_ret = c; x_E394 = d; t_seg_cor_1_6 = e; \
    if (v_40C1E & k) lv_knk_1___6 = 1; else lv_knk_1___6 = 0; \
    bt = lv_knk_1___6;

extern const far_uint16 *x_E50E, *x_E55E;
extern const sint8 c_tam_max_tia_plaus_diag;    /* 430069: 0x70E35 */
extern const sint8 c_tam_min_tco_ex_plaus_diag; /* 430069: 0x70E39 */
extern const sint8 c_tam_min_tia_plaus_diag;    /* 430069: 0x70E3A */
extern const sint8 c_tco_ex_dif_diag;           /* 430069: 0x70E3D */
extern const uint16 c_6CA84;
extern const uint16 c_dew_wall;                     /* 430069: 0x70128; name inferred */
extern const uint16 c_dly_er_rr;                    /* 430069: 0x7012E */
extern const uint16 c_isapwm_maf_min_isa_diag;      /* 430069: 0x706DE */
extern const uint16 c_maf_int_dly_puc_max;          /* 430069: 0x70740 */
extern const uint16 c_maf_max_diag;                 /* 430069: 0x70772 */
extern const uint16 c_maf_min_diag;                 /* 430069: 0x70776 */
extern const uint16 c_maf_min_int_cdn_tia_plaus;    /* 430069: 0x7077A */
extern const uint16 c_n_min_er;                     /* 430069: 0x707B4 */
extern const uint16 c_t_es_dew_max;                 /* 430069: 0x708AA */
extern const uint16 c_t_es_dew_min;                 /* 430069: 0x708AC */
extern const uint16 c_t_es_dif_dew;                 /* 430069: 0x708AE */
extern const uint16 c_t_es_tco_plaus_max;           /* 430069: 0x708BC */
extern const uint16 c_t_load_is_cdn_tia_plaus;      /* 430069: 0x708C8 */
extern const uint16 c_t_puc_tco_ex_plaus_diag;      /* 430069: 0x708F4 */
extern const uint16 c_t_seg_ad_crlc_er;             /* 430069: 0x70900 */
extern const uint16 c_t_vs_min_tia_plaus_diag;      /* 430069: 0x70928 */
extern const uint16 c_temp_wall_st;                 /* 430069: 0x70942 */
extern const uint16 c_vs_fac;                       /* 430069: 0x70A1A */
extern const uint16 c_wheel_grd_crlc_rr;            /* 430069: 0x70A2E */
extern const uint16 id_maf_tab__v_maf[];            /* 430069: 0x70EC6 */
extern const uint16 id_saf_tab__v_saf_1__v_saf_2[]; /* 430069: 0x710C6 */
extern const uint32 c_t_dly_diag_tco_ex_plaus;      /* 430069: 0x70EA6 */
extern const uint8 c_6C30E[], c_6CED2[], c_6D08E[], c_6D0A4[], c_6D0FC[], c_6D112[], c_6D128[], c_6D13E[], c_6D154[];
extern const uint8 c_6D16A[], c_6D180[], c_6D364[], c_6DD30[], c_6E5D3[], c_6E5D4[], c_6E5D5[], c_6E5D6[];
extern const uint8 c_abc_inc_crk;       /* 430069: 0x70A3F */
extern const uint8 c_abc_inc_ect_mec;   /* 430069: 0x70A44 */
extern const uint8 c_abc_inc_maf;       /* 430069: 0x70A50 */
extern const uint8 c_abc_inc_tco;       /* 430069: 0x70A62 */
extern const uint8 c_abc_inc_tco_ex;    /* 430069: 0x70A63 */
extern const uint8 c_abc_inc_tia;       /* 430069: 0x70A65 */
extern const uint8 c_abc_inc_tia_plaus; /* 430069: 0x70A66 */
extern const uint8 c_abc_inc_toil;      /* 430069: 0x70A67 */
extern const uint8 c_abc_max_crk;       /* 430069: 0x70A84 */
extern const uint8 c_abc_max_maf;       /* 430069: 0x70A98 */
extern const uint8 c_abc_max_spi;       /* 430069: 0x70AA9 */
extern const uint8 c_abc_max_tco_ex;    /* 430069: 0x70AAE */
extern const uint8 c_abc_max_tia;       /* 430069: 0x70AB0 */
extern const uint8 c_abc_max_tia_plaus; /* 430069: 0x70AB1 */
extern const uint8 c_abc_max_toil;      /* 430069: 0x70AB2 */
extern const uint8 c_ctr_is_cdn_tia_plaus;     /* 430069: 0x70B3C */
extern const uint8 c_delta_tia;                /* 430069: 0x70B47 */
extern const uint8 c_n_min_ect_plaus_diag;     /* 430069: 0x70C11 */
extern const uint8 c_n_min_maf_diag;           /* 430069: 0x70C17 */
extern const uint8 c_t_min_puc_dly;            /* 430069: 0x70CAC */
extern const uint8 c_t_sync_lock_cam;          /* 430069: 0x70CC3 */
extern const uint8 c_t_tco_sub_is_1;           /* 430069: 0x70CC5 */
extern const uint8 c_t_tco_sub_is_2;           /* 430069: 0x70CC6 */
extern const uint8 c_t_tco_sub_puc;            /* 430069: 0x70CC7 */
extern const uint8 c_tco_diag;                 /* 430069: 0x70CDB */
extern const uint8 c_tco_dif_diag_max;         /* 430069: 0x70CDC */
extern const uint8 c_tco_dly_puc_min;          /* 430069: 0x70CDF */
extern const uint8 c_tco_es_dew;               /* 430069: 0x70CE0 */
extern const uint8 c_tco_ex_tco_ex_plaus_diag; /* 430069: 0x70CE7 */
extern const uint8 c_tco_grd_max;              /* 430069: 0x70CEA */
extern const uint8 c_tco_grd_max_diag;         /* 430069: 0x70CEB */
extern const uint8 c_tco_max_diag;             /* 430069: 0x70CF0 */
extern const uint8 c_tco_max_toil_diag;        /* 430069: 0x70CF4 */
extern const uint8 c_tco_min_diag;             /* 430069: 0x70CFB */
extern const uint8 c_tco_min_ect;               /* 430069: 0x70CFD */
extern const uint8 c_tco_min_is_cdn_tia_plaus;  /* 430069: 0x70D04 */
extern const uint8 c_tco_st;                    /* 430069: 0x70D15 */
extern const uint8 c_tco_st_ect_plaus_diag;     /* 430069: 0x70D17 */
extern const uint8 c_tco_stop_plaus_max;        /* 430069: 0x70D1E */
extern const uint8 c_tco_sub_bol_1;             /* 430069: 0x70D1F; name inferred */
extern const uint8 c_tco_sub_bol_2;             /* 430069: 0x70D20; name inferred */
extern const uint8 c_tco_sub_tol;               /* 430069: 0x70D21 */
extern const uint8 c_tco_tco_ex_plaus_diag;     /* 430069: 0x70D23 */
extern const uint8 c_tco_tco_ex_plaus_diag_min; /* 430069: 0x70D24 */
extern const uint8 c_thr_min_maf_diag;          /* 430069: 0x70D32 */
extern const uint8 c_tia_diag;                  /* 430069: 0x70D3F */
extern const uint8 c_tia_dif_diag;              /* 430069: 0x70D40; name inferred */
extern const uint8 c_tia_grd_max_diag;          /* 430069: 0x70D41 */
extern const uint8 c_tia_max_diag;              /* 430069: 0x70D43 */
extern const uint8 c_tia_min_diag;              /* 430069: 0x70D45 */
extern const uint8 c_tia_plaus_dif_err;         /* 430069: 0x70D4B */
extern const uint8 c_tia_sub_bol;               /* 430069: 0x70D4E */
extern const uint8 c_tia_tco_diag;              /* 430069: 0x70D50 */
extern const uint8 c_toil_grd_max_diag;         /* 430069: 0x70D53 */
extern const uint8 c_toil_max_diag;             /* 430069: 0x70D58 */
extern const uint8 c_toil_min_diag;             /* 430069: 0x70D5A */
extern const uint8 c_toil_sub_diag;             /* 430069: 0x70D5D */
extern const uint8 c_vs_max_is_cdn_tia_plaus;   /* 430069: 0x70DDB */
extern const uint8 c_vs_max_rr;                 /* 430069: 0x70DDD */
extern const uint8 c_vs_min_rr;                 /* 430069: 0x70DE6 */
extern const uint8 c_vs_min_tia_plaus_diag;     /* 430069: 0x70DE8 */
extern const uint8 lc_sync_lock_cam_activ;      /* 430069: 0x70E08 */
extern bit ADCON_FFA0_7, ADCON_FFA0_8;
extern sint32 x_s32_E378;
extern sint8 v_s8_404C0;
extern struct s12b v_411E4[0xA2];
extern uint16 nl_1; /* 430069: 0xE2F8 */
extern uint16 x_E51E, x_u16_arr_E51E[];
extern uint16 x_E54E[];
extern uint8 v_403A2;
extern volatile uint16 x_E57A, ADDAT2_F0A0, ADDAT_FEA0;
extern volatile uint8 tia;

extern sint16 clamp_s16(uint16 a, uint16 b, uint16 c);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint16 tab_curve_near_u16(const uint8 *p, uint16 n);
extern sint16 mulfrac_s16(sint16 a, uint16 b);
extern sint16 add_s16_sat(uint16 a, uint16 b);
extern void flagrec_load(uint16 a);
extern uint8 add_u8_sat(uint16 a, uint16 b);
extern void fmon_report(uint8 *p, const uint8 *c);
extern uint16 abs_s16_to_u16(sint16 x);
extern uint16 limit_s16_signed(uint16 a, uint16 b);

/* engine_speed_calc (long sums with saturation) */
void engine_speed_calc(void) /* 430069: 0x127DA; name inferred */
{
    uint16 i;
    uint32 s;
    i = cyl_idx_cur = i_FBE1;
    cam_pulse_diag_cnt = c_6E5D2[i];
    v_40085 = c_6E5D3[i];
    v_40086 = c_6E5D4[i];
    cyl_idx_misfire = c_6E5D5[i];
    cyl_idx_knock = c_6E5D6[i];
    if (cyl_idx_cur == 0)
        b_FD50_13 ^= 1;
    if (b_FD50_13)
        cyl_idx_bank_ofs = cyl_idx_cur + 6;
    else
        cyl_idx_bank_ofs = cyl_idx_cur;
    if (x_E57A) {
        i = 16 - _prior(x_E57A);
        n_engine = div_u32_u16_sat(shr_u32(0x00393870, i), shr_u32_u16_sat(x_E578, x_E57A, i));
        cyl_period_ticks[cyl_idx_cur] = 0xFFFF;
    } else {
        n_engine = div_u32_u16_sat(0x00393870, x_E578);
        cyl_period_ticks[cyl_idx_cur] = x_E578;
    }
    rpm_from_period = n_engine;
    if (n_engine > 0x1FE0) {
        n_32 = 0xFF;
        n_32_idle = 0xFF;
    } else
        n_32_idle = n_32 = n_engine >> 5;
    x_E21A[cyl_idx_misfire] = x_E1F2;
    x_E1F2 = x_E59C;
    eng_rpm_accel_prev = eng_rpm_accel;
    s = cyl_period_ticks[i];
    s += cyl_period_ticks[cyl_idx_knock];
    s += cyl_period_ticks[cyl_idx_misfire];
    if (s > U16_MAX)
        t_seg_sum_current = U16_MAX;
    else
        t_seg_sum_current = s;
    s = cyl_period_ticks[v_40086];
    s += cyl_period_ticks[v_40085];
    s += cyl_period_ticks[cam_pulse_diag_cnt];
    if (s > U16_MAX)
        t_seg_sum_previous = U16_MAX;
    else
        t_seg_sum_previous = s;
    s = (t_seg_sum_current >> 1) + (t_seg_sum_previous >> 1);
    i = sub_u16_s16_sat(t_seg_sum_previous, t_seg_sum_current);
    eng_rpm_accel = clamp_s16(muldiv_s16_sat(div_u32_u16_sat(shr_u32((uint32)div_u32_u16_sat(0x055D4A80, t_seg_sum_current) * 0x5B8D, 5), t_seg_sum_previous), i, s),
                      0xFF80, 0x007F);
    v_40081 = n_32;
}

/* sens_period_to_rpm_calc (037 0x12868): rpm_from_period = 0x393870 / the 32-bit period rpm_period_hi:rpm_period_lo, normalised like engine_speed_calc
   when the high word is set. rpm_period_hi is volatile: the capture ISR writes it, and stock reloads it. */
extern uint16 x_E57C;
extern volatile uint16 x_E57E;
void sens_period_to_rpm_calc(void) /* 430069: 0x129F6 */
{
    uint16 i;
    if (rpm_period_hi) {
        i = 16 - _prior(rpm_period_hi);
        rpm_from_period = div_u32_u16_sat(shr_u32(0x00393870, i), shr_u32_u16_sat(rpm_period_lo, rpm_period_hi, i));
    } else
        rpm_from_period = div_u32_u16_sat(0x00393870, rpm_period_lo);
}

/* sens_teg_diag_step (037 0x164FC, carved there as d_164FC + f37_1651A): range and step diagnosis of the teg inputs ahead of
   teg_adc_convert.  Twin: the 037 scheduler calls 0x164FC at the spot where 069 0x58960 calls sens_teg_diag_step (the call
   before amb_press_sensor_update / f37_10000), and it sits right after the teg_model_update twin f37_16318 in link order (the survey
   marker twin=- was wrong).  Per input: raw above c_v_cat_diag_max -> error type 2, below c_v_cat_diag_min -> type 1 (the 8-bit
   value in out8 either way); in range the converted value may not step by more than c_teg_mes_grd_max per call unless
   the step flag is already set.  The input order and the extra fourth input of 430037 are as in teg_adc_convert. */
extern bit b_FD12_4, b_FD12_5, b_FD12_6, b_FDC2_7, b_FDC2_8, b_FDC2_9;
extern uint8 v_4009A, v_4009B, v_4009C;
extern const uint16 c_v_cat_diag_max; /* 430069: 0x709D8 */
extern const uint16 c_v_cat_diag_min; /* 430069: 0x709DA */
extern const uint16 c_teg_mes_grd_max; /* 430069: 0x70932 */
extern const uint8 c_abc_inc_teg; /* 430069: 0x70A64 */
extern const uint8 c_abc_max_teg; /* 430069: 0x70AAF */
extern const uint8 c_6DC28[], c_6DC3E[], c_6DC54[];
#if SW_GEN < 430055
extern bit b37_FD12_6;
extern uint8 v37_4007B;
extern const uint8 c37_6D816[];
#define FLT37_130   130     /* 430037 only: the fourth teg input */
#endif
#define TEG_DIAG(raw, in, out8, mes, step) \
    in = ADC_VALUE(raw); \
    if (in > c_v_cat_diag_max) { \
        fmon_fault_type = 2; \
        out8 = in >> 2; \
    } else if (in < c_v_cat_diag_min) { \
        fmon_fault_type = 1; \
        out8 = in >> 2; \
    } else { \
        x_u16_E378 = mes; \
        tab_axis_x_u16(ldp_v_teg__ip_teg, in); \
        mes = tab_curve_u16(ip_teg__v_teg); \
        if (!step && absdiff_u16(mes, x_u16_E378) > c_teg_mes_grd_max) { \
            mes = x_u16_E378; \
            step = 1; \
        } else \
            step = 0; \
    }
#define TEG_REPORT(n, def, flag) FLT_REPORT4(n, def, c_abc_inc_teg, c_abc_max_teg, flag)
/* the last input: the same report, spelled with returns as in maf_diag (the clear is placed after the else arm) */
#define TEG_REPORT_LAST(n, def, flag) \
    if (flag_igk_on) { \
        fmon_report_tstinit(FMON_REC(n), def, c_abc_inc_teg, c_abc_max_teg); \
        flag = fmon_fault_active; \
        if (!(FMON(n).st & FMON_ST_TESTED)) \
            return; \
    } else { \
        fmon_fault_type = 0; \
        return; \
    } \
    FLT_CLR(fault_bits_1, n);
/* Run exhaust-gas temperature sensor diagnostics and fault reporting. */
void sens_teg_diag_step(void) /* 430069: 0x16DC2 */
{
    if (flag_eol_mode_active) {
        TEG_DIAG(adc_v_teg_up_1, v_teg_up_mes_1, v_4009B, teg_up_mes_1, lv_teg_up_mes_grd_max_1)
        TEG_REPORT(FLT_135, c_6DC28, b_FDC2_7)
#if SW_GEN < 430055
        TEG_DIAG(x37_E51A, v37_40560, v37_4007B, v37_40538, b37_FD12_6)
        TEG_REPORT(FLT37_130, c37_6D816, b37_FDBA_2)
#endif
        if (eol_test_mode == 2) {
            TEG_DIAG(adc_v_teg_up_2, v_teg_up_mes_2, v_4009C, teg_up_mes_2, lv_teg_up_mes_grd_max_2)
            TEG_REPORT(FLT_136, c_6DC3E, b_FDC2_8)
            TEG_DIAG(adc_v_teg_down_2, v_teg_down_mes_2, v_4009A, teg_down_mes_2, lv_teg_down_mes_grd_max_2)
            TEG_REPORT_LAST(FLT_137, c_6DC54, b_FDC2_9)
        }
    }
}

/* teg_adc_convert: 10-bit ADC inputs converted through one axis (tab_axis_x_u16 sets the axis position) and curve (tab_curve_u16) */
void teg_adc_convert(void) /* 430069: 0x17012; name inferred */
{
    if (flag_eol_mode_active) {
        TEG_CONVERT(adc_v_teg_up_1, v_teg_up_mes_1, teg_up_mes_1);
#if SW_GEN < 430055
        TEG_CONVERT(x37_E51A, v37_40560, v37_40538);
#endif
        if (eol_test_mode == 2) {
            TEG_CONVERT(adc_v_teg_up_2, v_teg_up_mes_2, teg_up_mes_2);
            TEG_CONVERT(adc_v_teg_down_2, v_teg_down_mes_2, teg_down_mes_2);
        }
    }
}

/* sens_load_diff_accum (037 0x18142): dew energy integrators. Until teg_dew_b2_dry (up) / teg_dew_b1_dry (down) is set, each adds
   maf_kgh * clamp((sub_u16_sat(average of its first pair, average of its second pair)) >> 4, 4, 0xFFFF) to its
   32-bit sum (saturated), and sets its bit once the sum reaches vl_40696 / vl_40692 (teg_dew_model puts the end energy in their high words). */
extern uint32 vl_4068E, vl_40692, vl_40696, vl_4069A;
/* Accumulate clamped sensor differential product into vl_4069A. */
void sens_load_diff_accum(void) /* 430069: 0x1891E */
{
    if (!teg_dew_b2_dry) {
        vl_4069A = add_u32_sat(vl_4069A, mul_u32_u16_sat(maf_kgh, clamp_u16(sub_u16_sat((teg_dew_energy_b1 >> 1) + (teg_dew_energy_b2 >> 1), (temp_mmv_sub_wall_up_1 >> 1) + (teg_dew_acc_dn_b2 >> 1)) >> 4, 4, 0xFFFF)));
        if (vl_4069A >= vl_40696)
            teg_dew_b2_dry = 1;
    }
    if (!teg_dew_b1_dry) {
        vl_4068E = add_u32_sat(vl_4068E, mul_u32_u16_sat(maf_kgh, clamp_u16(sub_u16_sat((teg_dew_acc_up_b1 >> 1) + (teg_dew_acc_up_b2 >> 1), (temp_mmv_sub_wall_down_1 >> 1) + (teg_dew_acc_dn_b1 >> 1)) >> 4, 4, 0xFFFF)));
        if (vl_4068E >= vl_40692)
            teg_dew_b1_dry = 1;
    }
}

/* teg_dew_model: four-channel long scaling through x_s32_E378 */
void teg_dew_model(void) /* 430069: 0x189F4; name inferred */
{
    uint16 r;
    maf_int_puc_temp_sub = 0;
    maf_int_temp_down = 0;
    if (lv_t_rel_can_rec && !b_FD48_4) {
        if (sub_u8_sat(tco_start_ee_snap, tco_st) >= c_tco_es_dew && t_es <= c_t_es_dif_dew) {
            t_es_dew = c_t_es_dew_max;
#if SW_GEN >= 430066
            b_FD12_3 = 1;
#endif
        } else {
            t_es_dew = t_es;
#if SW_GEN >= 430066
            b_FD12_3 = 0;
#endif
        }
    } else {
        if (tco_st >= tco_start_ee_snap && tco_st >= c_tco_st)
            t_es_dew = c_t_es_dew_min;
        else
            t_es_dew = c_t_es_dew_max;
    }
    if (b_FD4A_6)
        tia_st_prev = tia;
    if (lv_tam_rec && !can_rx_slot1_valid && c_conf_cru_main_swi == 0) {
        teg_dew_temp_est = tam_s8;
    } else {
        r = ((uint16)tia_st_prev * 3 >> 2) - 0x30;
        if ((sint16)r > 0x7F)
            teg_dew_temp_est = 0x7F;
        else
            teg_dew_temp_est = r;
    }
    if (absdiff_s16(tia, tco_st) <= sub_u8_sat(c_delta_tia, 0x40))
        tia_st_prev = tia;
    v_40678 = tab_curve_near_u16(c_6C30E, toil_st);
    tab_axis_x_u16(ldpm_t_es_dew_1, t_es_dew);
    tab_axis_y_u8(ldpm_tam_dew_1, (uint8)(teg_dew_temp_est + 0x80));
    temp_fac_wall_up = tab_map_u8(ip_temp_fac_wall_up__tes__tam);
    temp_fac_wall_down = tab_map_u8(ip_temp_fac_wall_down__tes__tam);
    temp_fac_ex_up = tab_map_u8(ip_temp_fac_ex_up__tes__tam);
    temp_fac_ex_down = tab_map_u8(ip_temp_fac_ex_down__tes__tam);
    scratch_u32_s32 = (uint32)temp_mmv_sub_ex_stop_up - 0x842;
    scratch_u32_s32 = scratch_u32_s32 >> 6;
    r = sat_s32_s16(scratch_u32_s32 - teg_dew_temp_est);
    r = mulfrac_s16(r, (uint16)temp_fac_ex_up << 8);
    scratch_u32_s32 = (sint32)(sint16)r + teg_dew_temp_est;
    scratch_u32_s32 = mul_s32_u16_sat(scratch_u32_s32, 0x40);
    scratch_u32_s32 = scratch_u32_s32 + 0x842;
    if (scratch_u32_s32 <= 0) {
        teg_dew_energy_b1 = 0;
        teg_dew_energy_b2 = 0;
    } else if ((uint16)(scratch_u32_s32 >> 16) == 0) {
        teg_dew_energy_b1 = (uint16)scratch_u32_s32;
        teg_dew_energy_b2 = (uint16)scratch_u32_s32;
    } else {
        teg_dew_energy_b1 = 0xFFFF;
        teg_dew_energy_b2 = 0xFFFF;
    }
    scratch_u32_s32 = (uint32)temp_mmv_sub_ex_stop_down - 0x842;
    scratch_u32_s32 = scratch_u32_s32 >> 6;
    r = sat_s32_s16(scratch_u32_s32 - teg_dew_temp_est);
    r = mulfrac_s16(r, (uint16)temp_fac_ex_down << 8);
    scratch_u32_s32 = (sint32)(sint16)r + teg_dew_temp_est;
    scratch_u32_s32 = mul_s32_u16_sat(scratch_u32_s32, 0x40);
    scratch_u32_s32 = scratch_u32_s32 + 0x842;
    if (scratch_u32_s32 <= 0) {
        teg_dew_acc_up_b1 = 0;
        teg_dew_acc_up_b2 = 0;
    } else if ((uint16)(scratch_u32_s32 >> 16) == 0) {
        teg_dew_acc_up_b1 = (uint16)scratch_u32_s32;
        teg_dew_acc_up_b2 = (uint16)scratch_u32_s32;
    } else {
        teg_dew_acc_up_b1 = 0xFFFF;
        teg_dew_acc_up_b2 = 0xFFFF;
    }
    scratch_u32_s32 = (uint32)temp_mmv_wall_stop_up - 0x842;
    scratch_u32_s32 = scratch_u32_s32 >> 6;
    r = sat_s32_s16(scratch_u32_s32 - teg_dew_temp_est);
    r = mulfrac_s16(r, (uint16)temp_fac_wall_up << 8);
    scratch_u32_s32 = (sint32)(sint16)r + teg_dew_temp_est;
    scratch_u32_s32 = mul_s32_u16_sat(scratch_u32_s32, 0x40);
    scratch_u32_s32 = scratch_u32_s32 + 0x842;
    if (scratch_u32_s32 <= 0) {
        temp_mmv_sub_wall_up_1 = 0;
        teg_dew_acc_dn_b2 = 0;
    } else if ((uint16)(scratch_u32_s32 >> 16) == 0) {
        temp_mmv_sub_wall_up_1 = (uint16)scratch_u32_s32;
        teg_dew_acc_dn_b2 = (uint16)scratch_u32_s32;
    } else {
        temp_mmv_sub_wall_up_1 = 0xFFFF;
        teg_dew_acc_dn_b2 = 0xFFFF;
    }
    scratch_u32_s32 = (uint32)temp_mmv_wall_stop_down - 0x842;
    scratch_u32_s32 = scratch_u32_s32 >> 6;
    r = sat_s32_s16(scratch_u32_s32 - teg_dew_temp_est);
    r = mulfrac_s16(r, (uint16)temp_fac_wall_down << 8);
    scratch_u32_s32 = (sint32)(sint16)r + teg_dew_temp_est;
    scratch_u32_s32 = mul_s32_u16_sat(scratch_u32_s32, 0x40);
    scratch_u32_s32 = scratch_u32_s32 + 0x842;
    if (scratch_u32_s32 <= 0) {
        temp_mmv_sub_wall_down_1 = 0;
        teg_dew_acc_dn_b1 = 0;
    } else if ((uint16)(scratch_u32_s32 >> 16) == 0) {
        temp_mmv_sub_wall_down_1 = (uint16)scratch_u32_s32;
        teg_dew_acc_dn_b1 = (uint16)scratch_u32_s32;
    } else {
        temp_mmv_sub_wall_down_1 = 0xFFFF;
        teg_dew_acc_dn_b1 = 0xFFFF;
    }
    if (temp_mmv_sub_wall_up_1 > c_temp_wall_st && teg_dew_acc_dn_b2 > c_temp_wall_st)
        teg_dew_b2_dry = 1;
    else
        teg_dew_b2_dry = 0;
    if (!teg_dew_b2_dry && (temp_mmv_sub_wall_up_1 >= c_dew_wall || temp_mmv_sub_wall_up_1 >= c_dew_wall))
        b_FD12_8 = 0;
    else
        b_FD12_8 = 1;
    if (temp_mmv_sub_wall_down_1 > c_temp_wall_st && teg_dew_acc_dn_b1 > c_temp_wall_st)
        teg_dew_b1_dry = 1;
    else
        teg_dew_b1_dry = 0;
    if (!teg_dew_b1_dry && (temp_mmv_sub_wall_down_1 >= c_dew_wall || temp_mmv_sub_wall_down_1 >= c_dew_wall))
        b_FD12_7 = 0;
    else
        b_FD12_7 = 1;
    if (teg_dew_b2_dry && teg_dew_b1_dry) {
        egy_dew_stop_up = 0;
        egy_dew_stop_down = 0;
    } else {
        tab_axis_x_u8(ldpm_tco_st_9, tco_st);
        if (!teg_dew_b2_dry) {
            tab_axis_y_u16(ldp_temp_mmv_sub_wall_up_1__egy_, temp_mmv_sub_wall_up_1);
            egy_dew_end_st_up = tab_map_u16(ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up);
            v_40698 = add_u16_sat(egy_dew_end_st_up, egy_dew_stop_up);
            v_40696 = 0;
            v_4069A = 0;
            v_4069C = 0;
        } else {
            egy_dew_stop_up = 0;
        }
        if (!teg_dew_b1_dry) {
            tab_axis_y_u16(ldp_temp_mmv_sub_wall_down_1__eg, temp_mmv_sub_wall_down_1);
            egy_dew_end_st_down = tab_map_u16(ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down);
            v_40694 = add_u16_sat(egy_dew_end_st_down, egy_dew_stop_down);
            v_40692 = 0;
            v_4068E = 0;
            v_40690 = 0;
        } else {
            egy_dew_stop_down = 0;
        }
    }
}

bit cps_diag_tco_cond(void) /* 430069: 0x1F5DE; name inferred */
{
    if (!(flt_cp_valve_stage || flt_vs_sensor || flt_maf_sensor || flt_vanos_any || flt_tps_plaus || lv_err_dmtlm || (lv_pvs_err_1 && lv_pvs_err_2))) {
        if ((tco > c_tco_min_diagcps && !b_FD94_0 && opst_idle || ds2_act_purge_state == 1) &&
            vs == 0 && b_FD36_4 && !flt_tco_model_ok && !b_FDB6_1)
        {
            ds2_session_active = 1;
            return 1;
        }
        ds2_session_active = 0;
        return 0;
    }
    b_FD96_2 = 0;
    cp_diag_step_req = 0;
    diagcps_timer = 0;
    if (ds2_act_purge_state != 1)
        b_FD96_10 = 1;
    ds2_session_active = 0;
    FLT_CLR(v_410F6, FLT_125);
    return 0;
}

void crk_diag(void) /* 430069: 0x22264; name inferred */
{
    if (!b_FD7C_1) {
        if (x_E5A6 != 0x8080 && x_E5A6 != 0x4040 && x_E5A6 != 0xC0C0) {
            v_41FE2 += LO_BYTE(x_E5A6);
            v_41FE6 += HI_BYTE(x_E5A6);
        } else
            v_41FE4++;
    }
    v_41FE0 = x_E5AE;
    if (b_FD7A_9)
        fmon_fault_type = 8;
    else
        fmon_fault_type = 4;
    if (b_FD7C_1) {
        REPORT_FLT001(c_abc_max_crk);
        b_FD26_1 = 1;
    } else {
        if (opst_stop || opst_start) {
            if (HI_BYTE(x_E5A6) >= 2 || LO_BYTE(x_E5A6) >= 2) {
                REPORT_FLT001(1);
            } else
                fmon_fault_type = 0;
        } else if (x_E5A6 == 0) {
            fmon_fault_type = 0;
            REPORT_FLT001(c_abc_inc_crk);
        } else if (HI_BYTE(x_E5A6) >= 2 || LO_BYTE(x_E5A6) >= 2) {
            REPORT_FLT001(c_abc_inc_crk);
        } else
            fmon_fault_type = 0;
        if (x_E5A6 != 0) {
            x_E5A6 = 0;
            b_FD26_1 = 1;
        } else
            b_FD26_1 = 0;
    }
    b_FD7A_12 = flt_crank_sensor;
}

void spi_diag(void) /* 430069: 0x24396; name inferred */
{
    if (sys_ee_fault_flags & 0x400)
        v_40480 = c_abc_max_spi;
    if (sys_ee_fault_flags & 0x800)
        v_40481 = c_abc_max_spi;
}

#if SW_GEN >= 430056   /* no counterpart in 430037 */
void crk_sync_check(void) /* 430069: 0x24620; name inferred */
{
    if (lv_ebr_det_act) {
        if (ctr_t_sync_lock != 0)
            ctr_t_sync_lock--;
        else
            ecu_diag_mode_flags &= 0xBF;
        if (ctr_t_es_sync_max != 0)
            ctr_t_es_sync_max--;
        else
            crk_vld_teeth = c_crk_vld_tooth;
        if (lc_sync_lock_cam_activ != 0 && b_FD28_5) {
            if (!(b_FD7A_7 && i_FBDC >= 0x1F && i_FBDC <= 0x2E) &&
                !(!b_FD7A_7 && i_FBDC >= 0x5B && i_FBDC <= 0x6A) && v_40156 > 0)
            {
                v_40156--;
                v_40155++;
                if (v_40155 < 1)
                    v_40155 = U8_MAX;
                ctr_t_sync_lock = c_t_sync_lock_cam;
                ctr_t_es_sync_max = c_t_es_sync_max;
                if (ctr_t_sync_lock > 0) {
                    crk_vld_teeth = c_crk_vld_tooth_sync_lock;
                    ecu_diag_mode_flags |= 0x40;
                }
            }
        }
    }
    b_FD28_5 = 0;
}
#endif

uint16 temp_adc_sample(uint8 sel, uint16 v) /* 430069: 0x29320; name inferred */
{
    switch (sel) {
    case 0: v = ADC_VALUE(adc_v_tia); break;
    case 1: v = ADC_VALUE(adc_v_ls_up_1); break;
    case 2: v = ADC_VALUE(adc_v_ls_up_2); break;
    case 3: v = ADC_VALUE(adc_v_tco); break;
    case 4: v = ADC_VALUE(x_E53A); break;
    case 5: v = ADC_VALUE(adc_v_toil); break;
    case 6: v = ADC_VALUE(x_E51E); break;
    case 7: v = ADC_VALUE(x_E520); break;
    case 8: v = ADC_VALUE(x_E532); break;
    case 9: v = ADC_VALUE(x_E52A); break;
    case 10: v = ADC_VALUE(x_E536); break;
    case 11: v = ADC_VALUE(x_E534); break;
    case 16: v = ADC_VALUE(x_E53E); break;
    case 23: v = knks_2; break;
    case 24: v = knks_5; break;
    case 25: v = ADC_VALUE(adc_v_ls_down_1); break;
    case 26: v = ADC_VALUE(adc_v_ls_down_2); break;
    default: b_FD28_10 = 1;
    }
    return v;
}

void dist_min_calc(void) /* 430069: 0x2976C; name inferred */
{
    tab_axis_x_u8(ldp_tco_st__dist, tco_st);
    dist_min = tab_curve_u16(ip_dist_min__tco_st);
    if (b_FD8C_2) {
        if (v_4017F < 3)
            eng_therm_lim_stage = 3;
        else if (v_4017F > U8_MAX)
            eng_therm_lim_stage = U8_MAX;
        else
            eng_therm_lim_stage = v_4017F;
    } else if (tco < c_tco_min_ect) {
        eng_therm_lim_stage = 3;
        b_FD28_14 = 0;
    } else {
        eng_therm_lim_stage = U8_MAX;
        b_FD28_14 = 1;
    }
    v_407E8 = (uint16)(((uint32)((uint16)eng_therm_lim_stage << 8) * 100) >> 16);
    ectpwm_tco_i = 0;
    b_FD28_15 = 0;
    b_FD2A_0 = 0;
}

void eng_load_calc(void) /* 430069: 0x3B4B2; name inferred */
{
    if (maf_read_buffer_a) {
        maf_flow = div_u32_u16_sat(maf_sum_a, maf_count_a << 4);
        maf_sum_a = 0;
        maf_count_a = 0;
    } else {
        maf_flow = div_u32_u16_sat(maf_sum_b, maf_count_b << 4);
        maf_sum_b = 0;
        maf_count_b = 0;
    }
    eng_load = mul_u16_q15_sat(div_frac_u16_sat(maf_flow, n_engine), 0x8000);
}

void maf_diag(void) /* 430069: 0x3B518 */
{
    v_40408 = (uint8)(ADC_BYTE(x_E51E));
    if (flag_igk_on && !opst_stop && !opst_start &&
            ((n_32 < c_n_min_maf_diag && isapwm_cor_isa > c_isapwm_maf_min_isa_diag && !flt_vanos_any) || thr > c_thr_min_maf_diag)) {
        tab_axis_x_u8_idx(ldp_n_32__crlc_maf_diag, n_32);
        maf_kgh_diag = lerp_u16(maf_kgh_diag, maf_flow, (uint16)tab_curve_u8_idx(id_crlc_maf_diag__n) << 8);
        if (maf_kgh_diag < c_maf_min_diag)
            fmon_fault_type = 2;
        else if (maf_kgh_diag > c_maf_max_diag)
            fmon_fault_type = 1;
        if (flag_igk_on) {
            fmon_report_tstinit(FMON_REC(FLT_000), c_6D08E, c_abc_inc_maf, c_abc_max_maf);
            b_FDB2_0 = fmon_fault_active;
            if (!(v_411E4[0].a & FMON_ST_TESTED))
                return;
        } else {
            fmon_fault_type = 0;
            return;
        }
        FLT_CLR(fault_bits_1, FLT_000);
    }
}

void rough_road_detect(void) /* 430069: 0x3DD88; name inferred */
{
    if (i_FBF0 != i_FBEF) {
        v_4041C = 0x19;
        if (b_FD46_11) {
            b_FD46_11 = 0;
            i_FBF0 = i_FBEF;
            return;
        }
        v_4041D = (uint32)0x283BAEC0 / ((uint32)x_E5EC[i_FBF0] * c_vs_fac);
        if (c_vs_min_rr < v_4041D && v_4041D < c_vs_max_rr) {
            tab_axis_x_u8(ldp_vs__wheel_grd_thd_rr, v_4041D);
            wheel_grd_mmv_thd_rr = tab_curve_u16(ip_wheel_grd_mmv_thd_rr__vs);
            do {
                if (b_FD46_10) {
                    t_seg_mes_1_rr = x_E5EC[(i_FBF0 - 1) & 7];
                    t_seg_mes_0_rr = x_E5EC[i_FBF0];
                    wheel_grd_mmv = lerp_u16(wheel_grd_mmv, div_frac_u16_sat(absdiff_u16(t_seg_mes_1_rr, t_seg_mes_0_rr), t_seg_mes_1_rr), c_wheel_grd_crlc_rr);
                    if (wheel_grd_mmv > wheel_grd_mmv_thd_rr) {
                        sum_rr++;
                        lv_state_rr = 1;
                        if (ac_load_delay_tmr < c_dly_er_rr) {
                            ac_load_delay_tmr = c_dly_er_rr;
                            b_FD2A_12 = 1;
                        }
                        i_FBF0 = i_FBEF;
                        return;
                    }
                } else
                    b_FD46_10 = 1;
                i_FBF0 = (i_FBF0 + 1) & 7;
            } while (i_FBF0 != i_FBEF);
        } else {
            b_FD46_10 = 0;
            i_FBF0 = i_FBEF;
        }
    } else if (!b_FD46_11) {
        v_4041C--;
        if (v_4041C == 0) {
            b_FD46_11 = 1;
            wheel_grd_mmv = 0;
            wheel_grd_mmv_thd_rr = 0;
            v_4041D = 0;
            b_FD46_10 = 0;
        }
    }
}

uint8 tia_tco_bol_check(void) /* 430069: 0x4276A; name inferred */
{
#if SW_VARIANT_70
    b70_FD4C_0 = 1;
#endif
    if (flt_tia_plaus)
        return c_tco_sub_bol_2;
    if (tia < c_tia_diag)
        return c_tco_sub_bol_1;
    return c_tco_sub_bol_2;
}

#if SW_GEN >= 430066 && SW_GEN < 430069
extern const uint16 c66_708CA;
#endif
/* tia_plaus_diag: monitor of tia (range / jump plausibility, min/max window, error debounce) */
void tia_plaus_diag(void) /* 430069: 0x4278A */
{
#if SW_GEN >= 430069
    uint8 t;
#endif
    uint8 d;
    uint8 s;
    s = tia;
    v_tia = ADC_BYTE(adc_v_tia);
    tab_axis_x_u8(ldp_v_tia__tia, v_tia);
    if ((tia = tab_curve_u8(ip_tia__v_tia)) > c_tia_max_diag) {
        fmon_fault_type = 2;
        tia = s;
    } else if (tia < c_tia_min_diag && b_FD4A_15) {
        fmon_fault_type = 1;
        tia = s;
    } else {
        if (s <= tia)
            d = tia - s;
        else
            d = s - tia;
        if (d > c_tia_grd_max_diag && !b_FD4A_3) {
            tia = s;
            b_FD4A_3 = 1;
        } else
            b_FD4A_3 = 0;
    }
    FLT_REPORT4(FLT_010, c_6D16A, c_abc_inc_tia, c_abc_max_tia, b_FDB2_10)
#if SW_GEN >= 430066
#if SW_GEN >= 430069
    if (!flag_igk_on || flt_vs_sensor || flt_tco_model_ok || b_FDB2_10 || b_FD6A_6 || b_FDBA_14)
#else
    if (!flag_igk_on || flt_tco_model_ok || b_FDB2_10 || b_FD6A_6 || b_FDBA_14)
#endif
        b_FD4C_5 = 1;
    if (!b_FD4C_1 && !b_FD4C_5 && !opst_stop && !opst_start && v_s8_404C0 > c_tam_min_tia_plaus_diag
#if SW_GEN >= 430069
            && v_s8_404C0 < c_tam_max_tia_plaus_diag
#endif
            ) {
#if SW_GEN >= 430069
        t = (sens_signed_u8_scale_4_3(tam_s8) > tco) ? sens_signed_u8_scale_4_3(tam_s8) : tco;
        if (t > v_40441)
            v_40441 = t;
        t = (sens_signed_u8_scale_4_3(tam_s8) < tco) ? sens_signed_u8_scale_4_3(tam_s8) : tco;
        if (t < v_40442)
            v_40442 = t;
#else
        v_40441 = (sens_signed_u8_scale_4_3(tam_s8) > tco) ? sens_signed_u8_scale_4_3(tam_s8) : tco;
        v_40442 = (sens_signed_u8_scale_4_3(tam_s8) < tco) ? sens_signed_u8_scale_4_3(tam_s8) : tco;
#endif
#if SW_GEN >= 430066 && SW_GEN < 430069
        if (tia <= tia_diag_max)
            d = d;
        else
            tia_diag_max = tia;
#else
        if (tia > tia_diag_max)
            tia_diag_max = tia;
#endif
        if (tia < tia_diag_min)
            tia_diag_min = tia;
        tia_diag_span = absdiff_s16(tia_diag_max, tia_diag_min);
        if (tia_diag_span > c_tia_dif_diag)
            tia_diag_span_reached = 1;
        if (vs > c_vs_min_tia_plaus_diag) {
            if (tia_plaus_speed_time < U16_MAX)
                tia_plaus_speed_time++;
            if (tia_plaus_speed_time > c_t_vs_min_tia_plaus_diag)
                tia_plaus_speed_met = 1;
        } else
            tia_plaus_speed_time = 0;
#if SW_GEN >= 430069
        if (maf > c_maf_min_int_cdn_tia_plaus) {
            if (tia_plaus_load_time < U16_MAX)
                tia_plaus_load_time++;
            if (tia_plaus_load_time > c_t_load_is_cdn_tia_plaus)
                tia_plaus_load_met = 1;
        }
        if (tia_plaus_speed_met) {
            if (opst_idle && vs < c_vs_max_is_cdn_tia_plaus && tco > c_tco_min_is_cdn_tia_plaus && tia_plaus_load_met) {
                if (tia_plaus_idle_time < U16_MAX)
                    tia_plaus_idle_time++;
                if (tab_dcurve_b_u16_idx(c_6CED2, (uint8)(tam_s8 + 0x80)) < tia_plaus_idle_time) {
                    if (tia_plaus_idle_count < U8_MAX)
                        tia_plaus_idle_count++;
                    tia_plaus_idle_time = 0;
                    tia_plaus_load_time = 0;
                    tia_plaus_load_met = 0;
                    if (tia_plaus_idle_count >= c_ctr_is_cdn_tia_plaus)
                        tia_plaus_idle_met = 1;
                }
            } else
                tia_plaus_idle_time = 0;
        }
#else
        if (tia_plaus_speed_met) {
            if (opst_idle) {
                if (tia_plaus_idle_time < U16_MAX)
                    tia_plaus_idle_time++;
                if (tia_plaus_idle_time > c66_708CA)
                    tia_plaus_idle_met = 1;
            } else
                tia_plaus_idle_time = 0;
        }
#endif
        if (add_u8_sat(v_40441, c_tia_plaus_dif_err) < tia && tia_plaus_speed_met) {
            fmon_fault_type = 1;
            FLT_REPORT4(FLT_009, c_6D154, c_abc_inc_tia_plaus, c_abc_max_tia_plaus, b_FDB2_9)
        } else if (sub_u8_sat(v_40442, c_tia_plaus_dif_err) > tia) {
            fmon_fault_type = 2;
            FLT_REPORT4(FLT_009, c_6D154, c_abc_inc_tia_plaus, c_abc_max_tia_plaus, b_FDB2_9)
        } else if (tia_plaus_speed_met && tia_plaus_idle_met) {
            if (!tia_diag_span_reached) {
                fmon_fault_type = 8;
                FLT_REPORT4(FLT_009, c_6D154, c_abc_inc_tia_plaus, c_abc_max_tia_plaus, b_FDB2_9)
            } else
                b_FD4C_1 = 1;
        }
        if (b_FDB2_9)
            b_FD4C_1 = 1;
    }
    if (flag_igk_on) {
        if (b_FDB2_10 || b_FDB2_9)
            flt_tia_plaus = 1;
        else
            flt_tia_plaus = 0;
    }
    if (flt_tia_plaus) {
        if (flt_tco_plaus)
            tia = c_tia_sub_tol;
        else if (tco < c_tco_diag)
            tia = c_tia_sub_bol;
        else
            tia = c_tia_sub_tol;
    }
#else   /* 430037: no plausibility/adaptation block (sens_signed_u8_scale_4_3 is 430069 only); the fallback keys on b_FDB2_10 */
    if (b_FDB2_10) {
        if (flt_tco_plaus)
            tia = c_tia_sub_tol;
        else if (tco < c_tco_diag)
            tia = c_tia_sub_bol;
        else
            tia = c_tia_sub_tol;
    }
#endif
}

/* tco_plaus_diag: monitor with error-path reporting through fmon_report/fmon_report_tstinit */
/* LAMBDA_PLAUS_FAULT: see faults.h */
void tco_plaus_diag(void) /* 430069: 0x42B2C */
{
    uint8 s;
    uint8 m;
    uint8 k;
    uint8 d;
    auto uint8 t;
    t = tco;
    v_tco = ADC_VALUE(adc_v_tco);
    v_40456 = v_tco >> 2;
    tab_axis_x_u16(ldp_v_tco__tco, v_tco);
    tco_raw_mon = tab_curve_u8(ip_tco_raw__v_tco);
    if (tco_raw_mon > c_tco_max_diag) {
        fmon_fault_type = 2;
        s = t;
    } else if ((tco_raw_mon < c_tco_min_diag && tia < c_tia_tco_diag && b_FD4A_15) || (tco_raw_mon < c_tco_min_diag && tia >= c_tia_tco_diag)) {
        fmon_fault_type = 1;
        s = t;
    } else if (b_FDB6_1)
        s = t;
    else
        s = tco_raw_mon;
    if (flag_igk_on) {
        fmon_report_tstinit(FMON_REC(FLT_008), c_6D13E, c_abc_inc_tco, c_abc_max_tco);
        b_FDB2_8 = fmon_fault_active;
        if (FMON(FLT_008).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, FLT_008);
    } else
        fmon_fault_type = 0;
#if SW_GEN >= 430066   /* 430037 has no tco_span_test_done range check */
    if (fmon_obd_cycle_en && !tco_span_test_done && !b_FDB2_8 && b_FD1C_4) {
        if (tco_raw_mon < tco_raw_diag_min)
            tco_raw_diag_min = tco_raw_mon;
        if (tco_raw_mon > tco_raw_diag_max)
            tco_raw_diag_max = tco_raw_mon;
        if (tco_model_est < tco_model_diag_min)
            tco_model_diag_min = tco_model_est;
        if (tco_model_est > tco_model_diag_max)
            tco_model_diag_max = tco_model_est;
        tco_raw_diag_span = limit_s16_signed(sub_s16_sat(tco_raw_diag_max, tco_raw_diag_min), 0xFE);
        tco_model_diag_span = limit_s16_signed(sub_s16_sat(tco_model_diag_max, tco_model_diag_min), 0xFE);
        tab_axis_x_u8(ldpm_maf_11, tco_st);
        if (tab_curve_u8(TB_f42B2C_2) < tco_model_diag_span) {
            if (tab_curve_u8(TB_f42B2C_1) > tco_raw_diag_span)
                fmon_fault_type = 8;
            FLT_REPORT(FLT_007, c_6D128, b_FDB2_7)
            tco_span_test_done = 1;
        }
    }
    if (b_FDB2_8 || b_FDB2_7)
        flt_tco_model_ok = 1;
    else
        flt_tco_model_ok = 0;
#endif
    if (v_4043E > 0 && !opst_stop
        && !LAMBDA_PLAUS_FAULT
        && !b_FDB6_1 && !b_FDBA_13 && lv_t_rel_can_rec) {
        v_4043E = v_4043E - 1;
        if (v_4043E == 0) {
            if (tco_start_ee_snap > c_tco_stop_plaus_max && t_es > c_t_es_tco_plaus_max && sub_u8_sat(tco_start_ee_snap, tco_st) <= c_tco_dif_diag_max)
                fmon_fault_type = 1;
            FLT_REPORT(FLT_011, c_6D180, b_FDB2_11)
        }
    }
    if (!opst_stop && !opst_start) {
        if (v_4044F == 0) {
            v_4044F = 0x14;
            tab_axis_x_u16(ldp_maf_kgh__tco_sub_inc, maf_kgh);
            k = tab_curve_u8(ip_tco_sub_inc__maf_kgh);
            if (opst_idle) {
                if (b_FD48_9) {
                    v_4042B = 0;
                    b_FD48_10 = 0;
                    b_FD48_12 = 0;
                    b_FD48_9 = 0;
                }
                if (!b_FD48_13) {
                    if (!b_FD48_12) {
                        if (v_40429++ >= c_t_tco_sub_is_1) {
                            if (c_t_tco_sub_is_2 != 0) {
                                b_FD48_12 = 1;
                                v_4042A++;
                            } else
                                b_FD48_13 = 1;
                        }
                    } else if (v_4042A++ >= c_t_tco_sub_is_2) {
                        b_FD48_12 = 0;
                        b_FD48_13 = 1;
                    }
                }
            } else {
                v_40429 = 0;
                v_4042A = 0;
                b_FD48_13 = 0;
                if (opst_puc) {
                    b_FD48_9 = 1;
                    if (!b_FD48_10) {
                        b_FD48_12 = 1;
                        if (v_4042B++ >= c_t_tco_sub_puc) {
                            b_FD48_12 = 0;
                            b_FD48_10 = 1;
                        }
                    }
                } else {
                    v_4042B = 0;
                    b_FD48_10 = 0;
                    b_FD48_12 = 0;
                    b_FD48_9 = 0;
                }
            }
            if (!b_FD48_12) {
                if (!b_FD48_10)
                    tco_model_est = add_u8_sat(tco_model_est, k);
                else {
                    tco_model_est = sub_u8_sat(tco_model_est, k);
                    if (tco_model_est < tco_st)
                        tco_model_est = tco_st;
                }
            }
            if (tco_model_est > c_tco_sub_tol)
                tco_model_est = c_tco_sub_tol;
            if (flag_eol_mode_active) {
                if (!b_FD48_8 && !opst_stop && !opst_puc) {
                    t_tco_min--;
                    if (t_tco_min == 0)
                        b_FD48_8 = 1;
                }
                if (!b_FD48_14) {
                    if (!LAMBDA_PLAUS_FAULT) {
                        m = lam_tco_min;
                        if (m > tco_model_est)
                            v_40427 = div_frac_u8_sat(sub_u8_sat(m, tco_model_est), (uint16)k << 8);
                        else {
                            v_40427 = 0;
                            if (b_FD48_8) {
                                if (m >= tco)
                                    fmon_fault_type = 1;
                                FLT_REPORT(FLT_033, c_6D364, b_FDB6_1)
                                b_FD48_14 = 1;
                            }
                        }
                    } else
                        b_FD48_14 = 1;
                }
#if SW_GEN < 430069   /* in 430037..430066 the test below runs whatever flag_eol_mode_active is */
            }
            {
#endif
#if SW_GEN >= 430069
                if (b_FD1C_4 && !b_FD48_11 && !flt_tco_model_ok && !b_FD4A_12 && !b_FDB6_1 && b_FD48_8 && v_40427 == 0 &&
                        !b_FD6A_6 && tco_st < c_tco_st_ect_plaus_diag)
#elif SW_GEN >= 430066
                if (b_FD1C_4 && b_FD48_8 && !b_FD48_11 && v_40427 == 0 && !flt_tco_model_ok && !b_FD4A_12 && !b_FDB6_1 &&
                        !b_FD6A_6 && tco_st < c_tco_st_ect_plaus_diag)
#else   /* 430037 tests the underlying fault bits, in another order */
                if (b_FD1C_4 && b_FD48_8 && !b_FD48_11 && v_40427 == 0 && !b_FDB2_8 && !b_FDB2_6 && !b_FDB6_1 &&
                        tco_st < c_tco_st_ect_plaus_diag)
#endif
                {
                    switch (v_40440) {
                    case 0:
                        if (abs_s16_to_u16(tco - tco_raw) < c_tco_tco_ex_plaus_diag) {
                            v_4043D = add_u8_sat(v_4043D, c_abc_inc_ect_mec);
                            if (v_4043D >= c_abc_max_ect_mec) {
                                fmon_fault_type = 1;
                                FLT_REPORT(FLT_147, c_6DD30, b_FDC4_3)
                                b_FD48_11 = 1;
                                t_puc_int_ect_diag = 0;
                            }
                        } else {
                            v_4043D = sub_u8_sat(v_4043D, 1);
                            if (v_4043D == 0) {
#if SW_VARIANT_70
                                if (b_FD78_6) {
                                    fmon_report(FMON_REC(FLT_147), c_6DD30);
                                    b_FDC4_3 = b_FDA0_6;
                                    if (FMON(FLT_147).st & FMON_ST_TESTED)
                                        FLT_CLR(fault_bits_1, FLT_147);
                                    goto tco_c0_done;
                                }
                                goto tco_c0_else;
#else
                                FLT_REPORT(FLT_147, c_6DD30, b_FDC4_3)
                                v_4043D = c_abc_max_ect_mec >> 1;
                                v_40440 = 1;
#endif
                            }
                        }
                        break;
                    case 1:
                        if (c_t_puc_tco_ex_plaus_diag < t_puc_int_ect_diag || b_FD2A_1) {
                            b_FD48_11 = 1;
                            t_puc_int_ect_diag = 0;
                        } else if (tco_raw > tco_ex_st && (sint16)(tco_raw - tco_ex_st) > (sint16)c_tco_ex_tco_ex_plaus_diag && tam_s8 > c_tam_min_tco_ex_plaus_diag &&
#if SW_GEN >= 430055
                                   n_32 > c_n_min_ect_plaus_diag &&
#endif
                                   !flag_idle_heat_req) {
                            if (tco > c_tco_tco_ex_plaus_diag_min) {
                                v_4043D = sub_u8_sat(v_4043D, 1);
                                if (v_4043D == 0) {
                                    FLT_REPORT(FLT_147, c_6DD30, b_FDC4_3)
                                    b_FD48_11 = 1;
                                    t_puc_int_ect_diag = 0;
                                }
                            } else {
                                v_4043D = add_u8_sat(v_4043D, c_abc_inc_ect_mec);
                                if (v_4043D >= c_abc_max_ect_mec) {
                                    fmon_fault_type = 1;
                                    FLT_REPORT(FLT_147, c_6DD30, b_FDC4_3)
                                    b_FD48_11 = 1;
                                    t_puc_int_ect_diag = 0;
                                }
                            }
                        }
                        break;
#if SW_VARIANT_70
                    tco_c0_else:
                        fmon_fault_type = 0;
                    tco_c0_done:
                        v_4043D = c_abc_max_ect_mec >> 1;
                        v_40440 = 1;
                        break;
#endif
                    }
                }
            }
        } else
            v_4044F--;
    }
    if (flt_tco_plaus)
        s = tco_model_est;
    if (!b_FD4A_2) {
        if (s >= t)
            d = s - t;
        else {
            d = t - s;
            b_FD4A_2 = 1;
        }
        if (d > c_tco_grd_max) {
            if (b_FD4A_2)
                tco = t - c_tco_grd_max;
            else
                tco = t + c_tco_grd_max;
        } else
            tco = s;
    } else
        tco = s;
    b_FD4A_2 = 0;
    if (flt_tco_model_ok || b_FDB6_1 || b_FD4A_4)
        flt_tco_plaus = 1;
    else
        flt_tco_plaus = 0;
    t_dly_tco_calc();
}

void toil_diag(void) /* 430069: 0x43180 */
{
    uint8 old;
    old = toil;
    v_toil = ADC_BYTE(adc_v_toil);
    tab_axis_x_u8(ldp_v_toil__toil, v_toil);
    toil = tab_curve_u8(ip_toil__v_toil);
    if (toil > c_toil_max_diag && tco < c_tco_max_toil_diag) {
        fmon_fault_type = 2;
        toil = old;
    } else if (toil < c_toil_min_diag && b_FD4A_15) {
        fmon_fault_type = 1;
        toil = old;
    } else if (absdiff_s16(toil, old) > c_toil_grd_max_diag && b_FD48_6) {
        toil = old;
        b_FD48_6 = 0;
    } else
        b_FD48_6 = 1;
    if (flag_igk_on) {
        fmon_report_tstinit(FMON_REC(FLT_005), c_6D0FC, c_abc_inc_toil, c_abc_max_toil);
        b_FDB2_5 = fmon_fault_active;
        if (FMON(FLT_005).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, FLT_005);
    } else
        fmon_fault_type = 0;
    if (b_FDB2_5) {
        toil = c_toil_sub_diag;
        b_FD40_0 = 0;
    }
    v_40434 = toil;
    if (b_FDB2_5 || toil > c_toil_max)
        b_FD50_9 = 1;
    else if (sub_u8_sat(c_toil_max, c_toil_hys_max) > toil)
        b_FD50_9 = 0;
}

void tco_raw_diag(void) /* 430069: 0x432DA */
{
    uint8 old;
    old = tco_raw;
    v_tco_b = ADC_VALUE(x_E53E);
    v_40452 = v_tco_b >> 2;
    tab_axis_x_u16(ldp_v_tco__tco, v_tco_b);
    tco_raw = tab_curve_u8(ip_tco_raw__v_tco);
    if (tco_raw > c_tco_max_diag) {
        fmon_fault_type = 2;
        tco_raw = old;
    } else if ((tco_raw < c_tco_min_diag && tia < c_tia_tco_diag && b_FD4A_14) ||
               (tco_raw < c_tco_min_diag && tia >= c_tia_tco_diag)) {
        fmon_fault_type = 1;
        tco_raw = old;
    } else if (absdiff_s16(tco_raw, old) > c_tco_grd_max_diag && b_FD4A_13) {
        tco_raw = old;
        b_FD4A_13 = 0;
    } else
        b_FD4A_13 = 1;
    if (flag_igk_on) {
        fmon_report_tstinit(FMON_REC(FLT_006), c_6D112, c_abc_inc_tco_ex, c_abc_max_tco_ex);
        b_FDB2_6 = fmon_fault_active;
        if (FMON(FLT_006).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, FLT_006);
    } else
        fmon_fault_type = 0;
#if SW_GEN >= 430066
    if (b_FDB2_6 || b_FDB2_13)
        b_FD4A_12 = 1;
    else
        b_FD4A_12 = 0;
    if (b_FD4A_12)
        tco_raw = add_u8_s16_sat(tco, c_tco_ex_dif_diag);
#else   /* no b_FDB2_13 / b_FD4A_12 in 430037 */
    if (b_FDB2_6)
        tco_raw = add_u8_s16_sat(tco, c_tco_ex_dif_diag);
#endif
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* Scale biased uint8 input a by 4/3 with saturation (430069 only). */
uint8 sens_signed_u8_scale_4_3(uint8 a) /* 430069: 0x43FC8 */
{
    uint16 t;
    uint8 r;
    t = (uint16)(uint8)(a + 0x80) << 2;
    t /= 3;
    r = sub_u16_sat(t, 0x006A);
    return r;
}
#endif

void amb_press_read(void) /* 430069: 0x53F14; name inferred */
{
    amb_press_adc = ADC_VALUE(x_E554);
    if (amb_press_adc > c_v_amp_max_diag || amb_press_adc < c_v_amp_min_diag) {
        amb_press = c_amp_ref;
        v_404C6 = 0;
        amb_press_norm = 0x8000;
    } else {
        LOOKUP_404D0(v_404D2, amb_press_adc);
        amb_press = v_404D2;
        v_404C6 = 0x8000;
        amb_press_norm = muldiv_u16_sat(amb_press, v_404C6, c_amp_ref);
    }
#if SW_GEN >= 430055
    v_4001F = 10;
    v_404CC = 0;
    v_404CE = 0;
    v_4001C = 0;
    v_4001D = 0;
#endif
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
uint16 amp_ref_calc(uint16 a) /* 430069: 0x54240; name inferred */
{
    switch (immo_codeword_diag) {
    case 0x55:
        return tab_dcurve_w_u16(0x4006, a);
    case 0xAA:
        return tab_dcurve_w_u16(0x400E, a);
    default:
        return c_amp_ref;
    }
}
#endif

void er_calc(void) /* 430069: 0x562D6; name inferred */
{
    x_E25A = mulfrac_u16(mul_u16_shr8_sat(c_crk_dif_max_er, 0x0800), c_t_seg_ad_crlc_er);
    if (x_E25A == 0)
        x_E25A = 1;
    cycnr_dly_er = 7;
#if SW_GEN >= 430055
    v_40189 = 0xFF;
    lv_er_delay_st = 1;
    v_40188 = 0xFF;
    lv_er_n_min_const = 0;
    v_40192 = 0;
    n_min_er = c_n_min_er;
#endif
}

/* sens_maf_accum_step (037 0x419C0): integrators of maf_kgh / 4. Normally, once bit 4 is set in either bank's lam_state_2:
 * maf_int_dly_puc counted down (lv_cat_afr_puc_1 or lv_cat_afr_puc_2), maf_int_dly_sap_ch up (lv_cat_afr_sap_1..12) and maf_int_dly_hst up (lv_cat_afr_hst_1 or lv_cat_afr_hst_2);
 * with opst_puc maf_int_puc counted up and t_puc_cat_purge = t_puc_dly_min. Then both banks' maf_int_dly_p_i up, and their maf_int_cat
 * while bit 3 of x_E1BE is set. All saturating. */
extern uint8 t_puc_cat_purge; /* 430069: 0x403E8 */
void sens_maf_accum_step(void) /* 430069: 0x5ADEA */
{
    if (!opst_puc) {
        if (((BANK_B(0).lam_state_2 | BANK_B(1).lam_state_2) & 0x0010) == 0x0010) {
            if (lv_cat_afr_puc_1 || lv_cat_afr_puc_2)
                maf_int_dly_puc = sub_u16_sat(maf_int_dly_puc, maf_kgh >> 2);
            if (lv_cat_afr_sap_1 || lv_cat_afr_sap_2 || lv_cat_afr_ch_1 || lv_cat_afr_ch_2)
                maf_int_dly_sap_ch = add_u16_sat(maf_int_dly_sap_ch, maf_kgh >> 2);
            if (lv_cat_afr_hst_1 || lv_cat_afr_hst_2)
                maf_int_dly_hst = add_u16_sat(maf_int_dly_hst, maf_kgh >> 2);
        }
    } else {
        maf_int_puc = add_u16_sat(maf_int_puc, maf_kgh >> 2);
        t_puc_cat_purge = (uint8)t_puc_dly_min;
    }
    BANK_B(0).maf_int_dly_p_i = add_u16_sat(BANK_B(0).maf_int_dly_p_i, maf_kgh >> 2);
    BANK_B(1).maf_int_dly_p_i = add_u16_sat(BANK_B(1).maf_int_dly_p_i, maf_kgh >> 2);
    if ((x_E1BE & 0x0008) == 0x0008) {
        BANK_B(0).maf_int_cat = add_u16_sat(BANK_B(0).maf_int_cat, maf_kgh >> 2);
        BANK_B(1).maf_int_cat = add_u16_sat(BANK_B(1).maf_int_cat, maf_kgh >> 2);
    }
}

void maf_int_dly_puc_max_calc(void) /* 430069: 0x5AECA */
{
    if (b_FD3E_15 && tco > c_tco_dly_puc_min) {
        tab_axis_x_u16(ldp_maf_int_puc__maf_int_dly_puc, maf_int_puc);
        maf_int_dly_puc_max = tab_curve_u16(ip_maf_int_dly_puc_max__maf_int);
        maf_int_dly_puc = add_u16_sat(maf_int_dly_puc, maf_int_dly_puc_max);
        if (maf_int_dly_puc > c_maf_int_dly_puc_max)
            maf_int_dly_puc = c_maf_int_dly_puc_max;
        if (maf_int_dly_puc > 0) {
            lv_cat_afr_puc_2 = 1;
            lv_cat_afr_puc_1 = 1;
            BANK_B(0).lam_state_2 |= 0x0030;
            BANK_B(1).lam_state_2 |= 0x0030;
        }
    }
    t_min_puc_dly = c_t_min_puc_dly;
    t_puc_dly_min = 0;
    b_FD3E_15 = 0;
}

/* sens_o2_heater_diag: per-bank step of a fault pair (faults 34/35 for bank 0, 43/44 for bank 1), run for banks 1..eol_test_mode
   with b_FD40_5 selecting the bank.  The bank's status words lam_state_1/cat_diag_sf are worked on in the bit RAM
   i_FDAE/i_FDB0 and written back.  b_FDB0_14 (enable) needs none of the blocking bits set; then the state
   m_40D3A steps 0..5 on vls_down against vls_sp_dly, the counters m_40D3C/m_40D3D count n against t_dly_ad limits,
   and once either reaches c_abc_max_dly_ad_diag the faults are reported (fmon_fault_type = 1 or 2). */
extern const uint8 c_abc_max_dly_ad_diag; /* 430069: 0x70A87 */
extern const uint8 c_abc_inc_dly_ad_diag; /* 430069: 0x70A40 */
extern const uint8 c_70E04;
extern const uint16 c_lam_mv_dif_cp_dly_diag; /* 430069: 0x7070E */
extern const sint16 c_t_dly_ad_diag_max; /* 430069: 0x70E78 */
extern const sint16 c_t_dly_ad_diag_min; /* 430069: 0x70E7A */
#define FDEF_5AF3C(n)   (c_6D08E + 22 * (n))   /* fault n's 22-byte definition in c_6D08E */
extern uint16 i_FDAE;
/* Run O2-sensor / heater diagnostic monitor across banks. */
void sens_o2_heater_diag(void) /* 430069: 0x5AF3C */
{
    struct bank_b *p;
    uint8 k;

    k = 1;
    b_FD40_5 = 0;
    while (k <= eol_test_mode) {
        if (b_FD40_5) {
            p = bkb_40C6A + 1;
            i_FDAE = p->lam_state_1;
            i_FDB0 = p->cat_diag_sf;
        } else {
            p = bkb_40C6A;
            i_FDAE = p->lam_state_1;
            i_FDB0 = p->cat_diag_sf;
        }
        if (flt_tps_plaus || flt_crank_sensor || flt_crank_cam_sync || flt_tco_plaus || flt_maf_sensor || flt_cp_valve_stage || flt_cp_purge_flow || ds2_session_active
            || flt_sa_valve_stage || flt_sa_flow_diag || flt_knock_cyl1 || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6
            || lam_mv_dif_cp <= c_lam_mv_dif_cp_dly_diag
#if SW_GEN >= 430064
            || vb <= c_obd_vb_min
#endif
            ) {
            b_FDB0_14 = 0;
        } else if (p == bkb_40C6A) {
            if (!(FMON(FLT_034).st & FMON_ST_CYCLED) && !(FMON(FLT_035).st & FMON_ST_CYCLED)
                && !flt_o2_up_bank1 && !flt_o2_up_b1_diag && !flt_o2_up_b1_stuck && !b_FDB6_0 && !flt_o2_heat_up_b1 && !b_FDB4_5 && !flt_o2_dn_bank1
                && !flt_o2_heat_dn_b1 && !b_FDB4_9 && !b_FDB4_14 && !b_FDB4_15 && !b_FDB4_12
                && (BANK_B(0).lam_state_2 & 0x0300) == 0x0300 && b_FDB0_13)
                b_FDB0_14 = 1;
            else
                b_FDB0_14 = 0;
        } else {
            if (!(FMON(FLT_043).st & FMON_ST_CYCLED) && !(FMON(FLT_044).st & FMON_ST_CYCLED)
                && !flt_o2_up_bank2 && !flt_o2_up_b2_diag && !flt_o2_up_b2_stuck && !b_FDB6_10 && !flt_o2_heat_up_b2 && !b_FDB4_7 && !flt_o2_dn_bank2
                && !flt_o2_heat_dn_b2 && !b_FDB4_11 && !b_FDB6_8 && !b_FDB6_9 && !b_FDB6_6
                && (BANK_B(1).lam_state_2 & 0x0300) == 0x0300 && b_FDB0_13)
                b_FDB0_14 = 1;
            else
                b_FDB0_14 = 0;
        }
        if (b_FDB0_14) {
            if (p->m_40D3A != 5) {
                switch (p->m_40D3A) {
                case 0:
                    if (p->vls_down >= p->vls_sp_dly)
                        p->m_40D3A = 1;
                    else
                        p->m_40D3A = 2;
                    break;
                case 1:
                    if (p->vls_down < p->vls_sp_dly)
                        p->m_40D3A = 4;
                    break;
                case 2:
                    if (p->vls_down >= p->vls_sp_dly)
                        p->m_40D3A = 3;
                    break;
                case 3:
                    if (p->vls_down < p->vls_sp_dly)
                        p->m_40D3A = 5;
                    break;
                case 4:
                    if (p->vls_down >= p->vls_sp_dly)
                        p->m_40D3A = 5;
                    break;
                default:
                    p->m_40D3A = 0;
                }
            }
            if (p->m_40D3C >= c_abc_max_dly_ad_diag || p->m_40D3D >= c_abc_max_dly_ad_diag) {
                if (p->m_40D3D >= c_abc_max_dly_ad_diag)
                    fmon_fault_type = 1;
                else
                    fmon_fault_type = 2;
                p->m_40D62 = (uint8)(p->cat_diag >> 4);
                p->m_40D90 = (uint8)(p->vls_cyc_afl_ratio_mv >> 4);
                if (p == bkb_40C6A) {
                    if (p->m_40D3A != 5) {
#if SW_GEN >= 430064
                        if (c_70E04) {
                            FLT_REPORT(FLT_035, FDEF_5AF3C(FLT_035), b_FDB6_3)
                        }
#else
                        FLT_REPORT(FLT_035, FDEF_5AF3C(FLT_035), b_FDB6_3)
#endif
                    } else {
                        FLT_REPORT(FLT_034, FDEF_5AF3C(FLT_034), b_FDB6_2)
                    }
                } else {
                    if (p->m_40D3A != 5) {
#if SW_GEN >= 430064
                        if (c_70E04) {
                            FLT_REPORT(FLT_044, FDEF_5AF3C(FLT_044), b_FDB6_12)
                        }
#else
                        FLT_REPORT(FLT_044, FDEF_5AF3C(FLT_044), b_FDB6_12)
#endif
                    } else {
                        FLT_REPORT(FLT_043, FDEF_5AF3C(FLT_043), b_FDB6_11)
                    }
                }
            } else {
                if (fmon_obd_cycle_en) {
                    if (p == bkb_40C6A) {
                        fmon_mark_tested_slot(FLT_034);
                        fmon_mark_tested_slot(FLT_035);
                    } else {
                        fmon_mark_tested_slot(FLT_043);
                        fmon_mark_tested_slot(FLT_044);
                    }
                }
                if (p->t_dly_ad > c_t_dly_ad_diag_max) {
                    p->m_40D3C = add_u8_sat(p->m_40D3C, c_abc_inc_dly_ad_diag);
                } else {
                    if (p->m_40D3C > 0)
                        p->m_40D3C--;
                    if (p->t_dly_ad < c_t_dly_ad_diag_min)
                        p->m_40D3D = add_u8_sat(p->m_40D3D, c_abc_inc_dly_ad_diag);
                    else if (p->m_40D3D > 0)
                        p->m_40D3D--;
                }
            }
        } else {
            p->m_40D3A = 0;
        }
        p->lam_state_1 = i_FDAE;
        p->cat_diag_sf = i_FDB0;
        k++;
        b_FD40_5 = 1;
    }
}

void t_dly_tco_calc(void) /* 430069: 0x5B858; name inferred */
{
    sint8 k;
    tab_axis_x_u8(ldpm_tco_17, tco);
    tab_axis_y_u8(ldpm_tco_st_4, tco_st);
    k = tab_map_u8(ip_fac_t_dly__tco__tco_st) - OFS8_ZERO;
    if (k == S8_MIN_BITS)
        k++;
    tab_axis_x_u16(ldpm_n_20, n_engine);
    tab_axis_y_u8(ldpm_maf_20, maf_hi8);
    t_dly_tco_1_is_1 = tab_map_u16(ip_t_dly_tco_1_is_1__n__maf);
    t_dly_tco_2_is_1 = tab_map_u16(ip_t_dly_tco_2_is_1__n__maf);
    t_dly_tco_1_is_2 = tab_map_u16(ip_t_dly_tco_1_is_2__n__maf);
    t_dly_tco_2_is_2 = tab_map_u16(ip_t_dly_tco_2_is_2__n__maf);
    tab_axis_x_u16(ldpm_n_7, n_engine);
    tab_axis_y_u8(ldpm_maf_4, maf_hi8);
    t_dly_tco_1_1 = tab_map_u16(ip_t_dly_tco_1_1__n__maf);
    t_dly_tco_2_1 = tab_map_u16(ip_t_dly_tco_2_1__n__maf);
    t_dly_tco_1_2 = tab_map_u16(ip_t_dly_tco_1_2__n__maf);
    t_dly_tco_2_2 = tab_map_u16(ip_t_dly_tco_2_2__n__maf);
    v_40C38 = add_u16_s16_sat(0x8000, add_s16_sat(mul_ss16_shr5_sat(sub_s16_sat(t_dly_tco_1_is_1 - 0x3FFF, t_dly_tco_2_is_1 - 0x3FFF), k), t_dly_tco_2_is_1 - 0x3FFF));
    v_40C3A = add_u16_s16_sat(0x8000, add_s16_sat(mul_ss16_shr5_sat(sub_s16_sat(t_dly_tco_1_is_2 - 0x3FFF, t_dly_tco_2_is_2 - 0x3FFF), k), t_dly_tco_2_is_2 - 0x3FFF));
    v_40C3C = add_u16_s16_sat(0x8000, add_s16_sat(mul_ss16_shr5_sat(sub_s16_sat(t_dly_tco_1_1 - 0x3FFF, t_dly_tco_2_1 - 0x3FFF), k), t_dly_tco_2_1 - 0x3FFF));
    v_40C3E = add_u16_s16_sat(0x8000, add_s16_sat(mul_ss16_shr5_sat(sub_s16_sat(t_dly_tco_1_2 - 0x3FFF, t_dly_tco_2_2 - 0x3FFF), k), t_dly_tco_2_2 - 0x3FFF));
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* sens_tco_ex_plaus_reset: fault-record handler (code 0x120D): restart the tco_ex plausibility check, as tco_ex_plaus_dly does,
   clearing b_FD4A_12 instead of b_FD54_6 */
void sens_tco_ex_plaus_reset(void) /* 430069: 0x5DF7C */
{
    b_FD54_7 = 0;
    b_FD54_4 = 0;
    b_FD54_5 = 0;
    v_41AF2 = tab_dmap_bb_u16(DTAB_61D0, tco_st, tia_st);
    b_FD4A_12 = 0;
    b_FD54_8 = 0;
    v_404A0 = tco_ex_st;
    v_404A1 = tco_ex_st;
    v_4049F = 0;
    v_41AEE = c_t_dly_diag_tco_ex_plaus;
}
#endif

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
void tco_ex_plaus_dly(void) /* 430069: 0x5DFC0; name inferred */
{
    b_FD54_7 = 0;
    b_FD54_6 = 0;
    b_FD54_4 = 0;
    b_FD54_5 = 0;
    b_FD54_8 = 0;
    v_41AF2 = tab_dmap_bb_u16(DTAB_61D0, tco_st, tia_st);
    v_404A0 = tco_ex_st;
    v_404A1 = tco_ex_st;
    v_4049F = 0;
    v_41AEE = c_t_dly_diag_tco_ex_plaus;
    flagrec_load(FLAGREC_9276);
    b_FDB2_13 = fmon_fault_active;
}
#endif

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
void tco_ex_plaus_dly_b(void) /* 430069: 0x5E010; name inferred */
{
    b_FD54_7 = 0;
    b_FD54_6 = 0;
    b_FD54_4 = 0;
    b_FD54_5 = 0;
    b_FD54_8 = 0;
    v_41AF2 = tab_dmap_bb_u16(DTAB_61D0, tco_st, tia_st);
    v_404A0 = tco_ex_st;
    v_404A1 = tco_ex_st;
    v_4049F = 0;
    v_41AEE = c_t_dly_diag_tco_ex_plaus;
    flagrec_load(FLAGREC_9276);
    b_FDB2_13 = fmon_fault_active;
}
#endif

void maf_adc_read(void) /* 430069: 0x5E272; name inferred */
{
    register uint16 t, i;
    x_E55E = (const far_uint16 *)id_maf_tab__v_maf;
    b_FD78_14 = 0;
    i_FBDA = 3;
    b_FD78_10 = 0;
    i_FBDB = 8;
    x_E574 = 0;
    x_E576 = 0;
    i_FBD8 = 2;
    x_u16_arr_E51E[0] = ADDAT_FEA0;
    x_u16_arr_E51E[0] = ADDAT2_F0A0;
    x_u16_arr_E51E[0] = ADDAT_FEA0;
    x_u16_arr_E51E[0] = ADDAT2_F0A0;
    x_u16_arr_E51E[0] = 0;
    i_FBD9 = 0;
    b_FD78_5 = 0;
    for (i = 0; i < 16; i++) {
        ADCON_FFA0_7 = 0;
        ADCON_FFA0 = 0x0080 | i;
        t = T1_FE52;
        while (ADCON_FFA0_8 && (uint16)(T1_FE52 - t) < 0x002E)
            ;
        x_u16_arr_E51E[i] = ADDAT_FEA0;
    }
    adc_mux_slot_idx = 0;
    b_FDCA_0 = 0;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_1 = 0;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_2 = 0;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    for (i = 0; i < 8; i++) {
        ADCON_FFA0_7 = 0;
        ADCON_FFA0 = 0x008D;
        t = T1_FE52;
        while (ADCON_FFA0_8 && (uint16)(T1_FE52 - t) < 0x002E)
            ;
        x_E538 = ADDAT_FEA0;
        x_u16_arr_E53E[adc_mux_slot_idx] = ADC_VALUE(x_E538);
        ADCON_FFA0_7 = 0;
        ADCON_FFA0 = 0x0084;
        t = T1_FE52;
        while (ADCON_FFA0_8 && (uint16)(T1_FE52 - t) < 0x002E)
            ;
        x_E526 = ADDAT_FEA0;
        x_E54E[adc_mux_slot_idx] = ADC_VALUE(x_E526);
        adc_mux_slot_idx++;
        adc_mux_slot_idx = adc_mux_slot_idx & 7;
        if (adc_mux_slot_idx & 1) {
            b_FDCA_0 = 1;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        } else {
            b_FDCA_0 = 0;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        }
        if (adc_mux_slot_idx & 2) {
            b_FDCA_1 = 1;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        } else {
            b_FDCA_1 = 0;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        }
        if (adc_mux_slot_idx & 4) {
            b_FDCA_2 = 1;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        } else {
            b_FDCA_2 = 0;
            _atomic(3);
            fv_80000 = hw_port_shadow_fdca;
        }
    }
    b_FD7A_0 = 0;
    b_FD7A_1 = 0;
    ADDAT_FEA0 = 0;
    i_FBD7 = 15;
    b_FD78_12 = 1;
    _bfld(ADCIC_FF98, MASK_LO8, 0x0078);
}

void saf_lookup(void) /* 430069: 0x5E516; name inferred */
{
    x_E50E = (const far_uint16 *)id_saf_tab__v_saf_1__v_saf_2;
}

/* Select cylinder bank cyl_idx_cur and copy up to max byte pointers from table p. */
void sens_cyl_byte_copy_dispatch(uint16 *p, uint16 max) /* 430069: 0x5E9C0 */
{
    uint16 n;
    uint16 a;
    uint16 d;
    switch (cyl_idx_cur) {
    case 0: SEL(knks_1, nl_1, iga_knk_by_firing_order, seg_ad_1, x_E1F6, c_6CA84, lv_knk_1) break;
    case 1: SEL(knks_5, nl_5, iga_knk_5, seg_ad_5, x_E1F8, c_6CA86, lv_knk_5) break;
    case 2: SEL(knks_3, nl_3, iga_knk_3, seg_ad_3, x_E1FA, c_6CA88, lv_knk_3) break;
    case 3: SEL(knks_6, nl_6, iga_knk_6, seg_ad_6, x_E1FC, c_6CA8A, lv_knk_6) break;
    case 4: SEL(knks_2, nl_2, iga_knk_2, seg_ad_2, x_E1FE, c_6CA8C, lv_knk_2) break;
    case 5: SEL(knks_4, nl_4, iga_knk_4, seg_ad_4, x_E200, c_6CA8E, lv_knk_4) break;
    }
    n = *p++;
    if (n > 0) {
        if (n > max)
            n = max;
        while (n > 0) {
            a = *p++;
            d = _pof((void *)a);
            *(uint8 *)d = *(uint8 *)a;
            n--;
        }
    }
}


extern sint8 tam; /* 430069: 0x40101 */
/* teg_model_factors_calc (037 0x162C6): under the same condition as teg_model_update, the two factors it multiplies: v_40097 from the
   word curve c_6C2B2 over w_404C8, v_40098 from the byte curve c_6C2BA over c_tam_sub (when can_rx_slot1_valid or c_conf_cru_main_swi is
   set) or tam, either one offset by 0x80. */
extern const uint8 c_6C2B2[], c_6C2BA[];
extern const sint8 c_tam_sub;
extern uint16 w_404C8;
extern uint8 v_40097, v_40098;
extern uint8 tab_dcurve_b_u8(const uint8 *t, uint16 x);
void teg_model_factors_calc(void) /* 430069: 0x16BB8; name inferred */
{
	if (sa_diag_b2_active || (sa_diag_b1_active && opst_idle) || sa_diag_state == 1) {
		v_40097 = tab_dcurve_w_u8(c_6C2B2, w_404C8);
		v_40098 = tab_dcurve_b_u8(c_6C2BA, can_rx_slot1_valid == 0 && c_conf_cru_main_swi == 0 ? (uint8)(tam + 0x80) : (uint8)(c_tam_sub + 0x80));
	}
}

/* teg_model_update: while sa_diag_b2_active, or sa_diag_b1_active with opst_idle, or sa_diag_state == 1: teg from the smaller of teg_dew_acc_up_b1/teg_dew_acc_up_b2
   less 0x0842 (or teg_down_mes_2 when c_conf_teg != 1 and b_FDC2_9 is clear; 430037 has a third choice, see below),
   maf_cyl = maf * n_engine / 0x8000 / 2, saf_mdl_clc from two near curves times v_40097 * v_40098 (plus c_saf_mdl_add_eol when
   sa_diag_state == 1), saf_mdl filtered towards it (c_crlc_saf_st for the first c_ctr_dly_sa_act calls, then c_crlc_saf), and unless
   sa_diag_state == 1 the clamped ratio lamb_ch and fac_sa = 0x3FFF / lamb_ch. Otherwise fac_sa = lamb_ch = 0x7FFF and
   saf_mdl..maf_cyl = 0. */
extern const uint8 c_conf_teg; /* 430069: 0x70B28 */
extern const uint8 c_crlc_saf_st; /* 430069: 0x70B3A */
extern const uint8 c_crlc_saf; /* 430069: 0x70B38 */
extern const uint16 c_saf_mdl_add_eol; /* 430069: 0x70E76 */
extern const uint16 c_ctr_dly_sa_act; /* 430069: 0x70108 */
extern const uint8 c_6C2C2[];
extern const uint16 c_6C2CA[], c_6C2D2[];
extern uint16 saf_mdl_clc; /* 430069: 0xE142 */
extern uint16 maf_cyl; /* 430069: 0xE144 */
extern uint16 ctr_dly_sa_act; /* 430069: 0xE146 */
extern uint16 teg; /* 430069: 0xE148 */
void teg_model_update(void) /* 430069: 0x16C0A; name inferred */
{
	uint16 k, t;
	if (sa_diag_b2_active || (sa_diag_b1_active && opst_idle) || sa_diag_state == 1) {
		if (c_conf_teg != 1) {
#if SW_GEN < 430055
			if (b37_FDBA_2) {
#endif
			if (b_FDC2_9)
				teg = sub_u16_sat(teg_dew_acc_up_b1 < teg_dew_acc_up_b2 ? teg_dew_acc_up_b1 : teg_dew_acc_up_b2, 0x0842); else
				teg = teg_down_mes_2;
#if SW_GEN < 430055
			} else if (b_FDC2_9)
				teg = v37_40538;
			else
				teg = v37_40538 < teg_down_mes_2 ? v37_40538 : teg_down_mes_2;
#endif
		} else
			teg = sub_u16_sat(teg_dew_acc_up_b1 < teg_dew_acc_up_b2 ? teg_dew_acc_up_b1 : teg_dew_acc_up_b2, 0x0842);
		maf_cyl = muldiv_u16_sat(maf, n_engine, 0x8000) >> 1;
		k = tab_curve_near_u16(c_6C2C2, vb);
		saf_mdl_clc = mulfrac_u16(sub_u16_sat(tab_dcurve_w_u16((uint16)c_6C2CA, maf_cyl), k), (sint16)v_40097 * (sint16)v_40098);
		if (sa_diag_state == 1)
			saf_mdl_clc = add_u16_s16_sat(saf_mdl_clc, c_saf_mdl_add_eol);
		if (ctr_dly_sa_act < c_ctr_dly_sa_act) {
			ctr_dly_sa_act = ctr_dly_sa_act + 1;
			saf_mdl = lerp_u16(saf_mdl, saf_mdl_clc, (uint16)c_crlc_saf_st << 8);
		} else
			saf_mdl = lerp_u16(saf_mdl, saf_mdl_clc, (uint16)c_crlc_saf << 8);
		if (sa_diag_state != 1) {
			t = muldiv_u16_sat(maf_cyl, tab_dmap_ww_u16(c_6C2D2, maf_cyl, teg), add_u16_sat(maf_cyl, saf_kgh >> 4));
			tab_axis_x_u8(ldpm_tco_2, tco);
			lamb_ch = clamp_u16(t, tab_curve_u16(ip_lamb_ch_min_sa__tco), tab_curve_u16(ip_lamb_ch_max_sa__tco));
			fac_sa = div_frac_u16_sat(0x3FFF, lamb_ch);
		}
	} else {
		fac_sa = 0x7FFF;
		lamb_ch = 0x7FFF;
		saf_mdl = 0;
		saf_mdl_clc = 0;
		maf_cyl = 0;
	}
}

void tco_diag_select(void) /* 430069: 0x4327A; name inferred */
{
	if (!b_FD8C_11) {
		if (flt_tco_plaus) {
			tco_can = 0xFF;
			return;
		}
		if (flag_igk_on) {
			if (!opst_stop && !opst_start && t_ast >= c_t_tco_can_ast) {
				tco_can = tco;
				return;
			}
			if (tco > tco_start_ee_snap)
				tco_can = tco_start_ee_snap;
			else
				tco_can = tco;
			return;
		}
		tco_can = tco;
		return;
	}
	tco_can = v_400D7;
}

#if SW_GEN >= 430055   /* 430069 and 430056, see below */
/* amb_press_sensor_update: ambient pressure. amb_press_adc is the A/D value of x_E554. While immo_codeword_diag is 0x11 the reference self test
   runs for 10 calls: the i_FBD2 level picks 0xAA (high) or 0x55 (low), confirmed when it matches state_lrn_amp_pred for 7
   calls; after 10 calls without that it stops at 0x22 and reports FLT_134 (error type 4). Outside the
   c_v_amp_min_diag..c_v_amp_max_diag window b_FD08_10 is set; otherwise v_404D2 follows amp_ref_calc unless the
   step exceeds c_amp_hys. FLT_133 reports the window (error type 1 high, 2 low). amb_press (high word of
   vl_404C6) is filtered every 10 calls from the sum vl_404CC of the v_404D4 values (v_404D2 corrected by a
   near curve over vehicle_speed_u8), and amb_press_norm is its ratio to c_amp_ref, limited to c_fac_amp_min..c_fac_amp_max.
   No 430037 twin: its only caller, the task at 0x58740, calls it after sens_teg_diag_step; in the 430037 task (0x2DA3C)
   that slot calls f37_10000, which also sits right before amb_press_read in the 430037 link order and does the
   same job, but is other code: no immo_codeword_diag self test (amp_ref_calc and the immo_codeword_diag..v_4001F state are 430069
   only, as in amb_press_read), curves through f37_50114/f37_50232 instead of amp_ref_calc and the near curve,
   a different flow and size (416 B, 0x10000-0x101A0); see f37_10000 below. The self-test counts are spelled
   `state_lrn_amp_pred == K && ++v_4001D >= 7` (as in diag_session_fsm), which keeps rl4/rl5 (KCMPLD) as the stock does. */
extern uint32 vl_404CC;
extern uint16 v_404D4, amp_ref_calc(uint16 a);
extern const uint16 c_v_var_amp; /* 430069: 0x709F4 */
extern const uint16 c_fac_amp_min; /* 430069: 0x70686 */
extern const uint16 c_fac_amp_max; /* 430069: 0x70684 */
extern const uint8 c_amp_crlc; /* 430069: 0x70AF7 */
extern const uint8 c_abc_inc_amp; /* 430069: 0x70A39 */
extern const uint8 c_abc_max_amp; /* 430069: 0x70A7E */
extern const uint8 c_6DBFC[], c_6C016[];
extern void fmon_report_tstinit(uint8 *a, const uint8 *b, uint8 c, uint8 d);
void amb_press_sensor_update(void) /* 430069: 0x53D00; name inferred */
{
	uint16 t;

	amb_press_adc = x_E554 & 0x03FF;
	if (immo_codeword_diag == 0x11) {
		if (v_4001C < 10) {
			v_4001C++;
			if ((uint16)i_FBD2 << 2 >= c_v_var_amp) {
				if (state_lrn_amp_pred == 0xAA && ++v_4001D >= 7)
					immo_codeword_diag = 0xAA;
			} else if (state_lrn_amp_pred == 0x55 && ++v_4001D >= 7)
				immo_codeword_diag = 0x55;
		} else {
			immo_codeword_diag = 0x22;
			v_4001E = ((uint16)i_FBD2 << 2) >> 2;
			fmon_fault_type = 4;
			FLT_REPORT(FLT_134, c_6DC12, b_FDC2_6)
		}
	}
	if (amb_press_adc > c_v_amp_max_diag || amb_press_adc < c_v_amp_min_diag)
		b_FD08_10 = 1;
	else {
		t = amp_ref_calc(amb_press_adc);
		if (!b_FD08_10 && absdiff_u16(v_404D2, t) > c_amp_hys)
			b_FD08_10 = 1;
		else {
			b_FD08_10 = 0;
			v_404D2 = t;
		}
	}
	if (flag_igk_on && !opst_stop && !opst_start) {
		if (amb_press_adc > c_v_amp_max_diag)
			fmon_fault_type = 1;
		else if (amb_press_adc < c_v_amp_min_diag)
			fmon_fault_type = 2;
		v_40019 = amb_press_adc >> 2;
		FLT_REPORT4(FLT_133, c_6DBFC, c_abc_inc_amp, c_abc_max_amp, lv_err_amp)
	}
	v_404D4 = add_u16_s16_sat(v_404D2, tab_curve_near_u16(c_6C016, vehicle_speed_u8) - 0x8000);
	if (v_4001F) {
		v_4001F--;
		vl_404CC += v_404D4;
	} else {
		v_4001F = 10;
		if (lv_err_amp) {
			amb_press = c_amp_ref;
			v_404C6 = 0;
			amb_press_norm = 0x8000;
		} else {
			vl_404C6 = lerp_u16_q16(vl_404C6, div_u32_u16_sat(vl_404CC, 10), (uint16)c_amp_crlc << 8);
			amb_press_norm = clamp_u16(muldiv_u16_sat(amb_press, 0x8000, c_amp_ref), c_fac_amp_min, c_fac_amp_max);
		}
		v_404CC = 0;
		v_404CE = 0;
	}
}
#else
/* f37_10000 (430037 only): ambient-pressure diagnostic and filtering task (430037 counterpart of amb_press_sensor_update). */
extern uint32 vl37_4046E;
extern uint16 v37_4046E, v37_40470, v37_40476;
extern uint8 v37_4001A;
extern const uint16 c37_70626, c37_70624;
extern const uint8 c37_70A1B, c37_7096B, c37_709A9, c37_6D7D4[];
extern void fmon_report_tstinit(struct fmon *a, const uint8 *b, uint8 c, uint8 d);
void f37_10000(void)
{
	uint16 prev;

	amb_press_adc = x_E554 & 0x03FF;
	b_FD08_11 = flag_igk_on && !opst_stop && !opst_start;
	if (amb_press_adc > c_v_amp_max_diag) {
		if (b_FD08_11) {
			fmon_fault_type = 1;
			v_40019 = amb_press_adc >> 2;
		}
	} else if (amb_press_adc < c_v_amp_min_diag) {
		if (b_FD08_11) {
			fmon_fault_type = 2;
			v_40019 = amb_press_adc >> 2;
		}
	} else {
		prev = v_404D2;
		tab_axis_x_u16(0x001D0B26, amb_press_adc);
		v_404D2 = tab_curve_u16(0x001E12BC);
		if (!b_FD08_10 && absdiff_u16(v_404D2, prev) > c_amp_hys) {
			v_404D2 = prev;
			b_FD08_10 = 1;
		} else {
			b_FD08_10 = 0;
		}
	}
	if (b_FD08_11) {
		FLT_REPORT4(FLT_133, c37_6D7D4, c37_7096B, c37_709A9, lv_err_amp)
	}
	if (lv_err_amp) {
		amb_press = c_amp_ref;
		v_404C6 = 0;
		v37_4046E = 0;
		v37_40470 = 0;
		v37_4001A = 0;
		amb_press_norm = 0x8000;
	} else {
		tab_axis_x_u8(0x001D0205, vehicle_speed_u8);
		vl37_4046E += (v37_40476 = add_u16_s16_sat(v_404D2, tab_curve_u16(0x001E12CC) - 0x8000));
		if (++v37_4001A >= 10) {
			vl_404C6 = lerp_u16_q16(vl_404C6, div_u32_u16_sat(vl37_4046E, 10), (uint16)c37_70A1B << 8);
			v37_4046E = 0;
			v37_40470 = 0;
			v37_4001A = 0;
			amb_press_norm = clamp_u16(muldiv_u16_sat(amb_press, 0x8000, c_amp_ref), c37_70626, c37_70624);
		}
	}
}
#endif


extern const uint8 c_v_fuc_h; /* 430069: 0x70D6C */
extern const uint8 c_v_fuc_l; /* 430069: 0x70D6D */
extern const uint8 c_t_fuc_diag; /* 430069: 0x70C98 */


void adc_oil_or_sw_debounce(void) /* 430069: 0x2443C; name inferred */
{
	v_40170 = (uint8)((x_E558 & 0x03FF) >> 2);
	if (v_40170 > c_v_fuc_h) {
		if (!b_FD28_0) {
			v_4016F = 0;
		} else {
			v_4016F++;
			if (v_4016F > c_t_fuc_diag) {
				b_FD28_0 = 0;
				v_4016F = 0;
			}
		}
	} else if (v_40170 < c_v_fuc_l) {
		if (b_FD28_0) {
			v_4016F = 0;
		} else {
			v_4016F++;
			if (v_4016F > c_t_fuc_diag) {
				b_FD28_0 = 1;
				v_4016F = 0;
			}
		}
	}
}


uint8 tia_to_tco_scale(uint8 x) /* 430069: 0x43FA0; name inferred */
{
	uint16 t;
	uint8 r;

	t = ((uint16)(x * 3) >> 2) - 0x30;
	if ((sint16)t > 0x7F)
		r = 0x7F;
	else
		r = t;
	return r;
}
