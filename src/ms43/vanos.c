/* vanos.c - VANOS / camshaft control and valve-lift related checks */
#include "ms43.h"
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
#include "fmemrec.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"
#include "sess.h"

extern const uint8 t_ti_as_0;      /* 430069: 0x700A3 */
extern const uint8 t_ti_as_1;      /* 430069: 0x700A4 */
extern const uint8 t_ti_as_2;      /* 430069: 0x700A5 */
extern const uint8 t_ti_as_3;      /* 430069: 0x700A6 */
extern const uint8 t_ti_as_4;      /* 430069: 0x700A7 */
extern const uint8 t_ti_as_5;      /* 430069: 0x700A8 */
extern const uint8 t_soi_as;       /* 430069: 0x700A0 */
extern const uint8 t_td_as;        /* 430069: 0x700A1 */
extern const uint8 t_cam_sp_as_in; /* 430069: 0x70093 */
extern const uint8 t_cam_sp_as_ex;
extern const uint8 t_isapwm_erg_as;    /* 430069: 0x7009B */
extern const uint8 t_lshpwm_as_up_1;   /* 430069: 0x7009E */
extern const uint8 t_lshpwm_as_up_2;   /* 430069: 0x7009F */
extern const uint8 t_lshpwm_as_down_1; /* 430069: 0x7009C */
extern const uint8 t_lshpwm_as_down_2; /* 430069: 0x7009D */
extern const uint8 t_cppwm_as;         /* 430069: 0x70094 */
extern const uint8 t_iga_as_0;         /* 430069: 0x70095 */
extern const uint8 t_iga_as_1;         /* 430069: 0x70096 */
extern const uint8 t_iga_as_2;         /* 430069: 0x70097 */
extern const uint8 t_iga_as_3;         /* 430069: 0x70098 */
extern const uint8 t_iga_as_4;         /* 430069: 0x70099 */
extern const uint8 t_iga_as_5;         /* 430069: 0x7009A */
extern const uint8 t_n_perc_ecf_as;    /* 430069: 0x700A2 */

/* The byte group and the word group of the channel record start earlier in 430037 */
#define CH_BYTES_OFS  VSEL(0xB7, 0xB2)

#define CH_WORDS_OFS  VSEL(0x128, 0x122)

struct ch {
    uint8 pad0[0x2C];
    uint16 w2C;
    uint16 w2E;
    uint8 pad1[CH_BYTES_OFS - 0x30];
    uint8 bB7;
    uint8 bB8;
    uint8 bB9;
    uint8 bBA;
    uint8 pad2[CH_WORDS_OFS - (CH_BYTES_OFS + 4)];
    uint16 w128;
    uint16 w12A;
    uint16 w12C;
    uint16 w12E;
    uint16 w130;
    uint16 w132;
    uint16 w134;
    uint16 w136;
};

#define IGN_SCALE        0x0753

#define TO_FE3X(v)       (((uint32)((uint16)(v) << 8) * IGN_SCALE) >> 16)

struct ch5 {
    uint8 pad0[0x26];
    uint16 a, b;
    uint8 pad1[VSEL(0xAD, 0xA8) - 0x2A];
    uint8 ra, rb;
};

extern const uint16 c_fac_vls_swi_2;              /* 430069: 0x7069A */
extern const uint16 c_sum_cycnr_min_diag;         /* 430069: 0x70834 */
extern const uint16 c_vls_cycnr_afl_ratio_mv_max; /* 430069: 0x70A08 */
extern const uint16 c_vls_cycnr_afr_ratio_mv_max; /* 430069: 0x70A0A */
extern const uint8 c_6D322[];
extern const uint8 c_6D3FE[];
extern const uint8 c_conf_dmtl;
extern const uint8 c_fac_iga_ch_2_is; /* 430069: 0x70B6A */
extern const uint8 c_ivvtpwm_adc_ex;
extern const uint8 c_ivvtpwm_rtd_in;
extern const uint8 c_vls_hys;          /* 430069: 0x70DAF */
extern const uint8 c_vls_ini_max;      /* 430069: 0x70DB1 */
extern const uint8 c_vls_ini_min;      /* 430069: 0x70DB2 */
extern const uint8 c_vls_max_cycnr;    /* 430069: 0x70DB5 */
extern const uint8 c_vls_mmv_hys;      /* 430069: 0x70DBD */
extern const uint8 c_vs_max_ch_2;      /* 430069: 0x70DD4 */
extern const uint8 c_vs_max_ch_2_intr; /* 430069: 0x70DD5 */
extern struct ch v_ch_40C6A, v_ch_40DD8;
extern struct ch * v_40C68;
extern uint16 x_E38C, v_u16_4074E, v_4075A;
extern uint32 scratch_u32;
extern uint8 v_u8_400E0, v_400EC, v_40A85[], v_40BF3[];
extern volatile uint16 s_FE30, s_FE32;

extern uint8 add_u8_sat(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);

/* far calibration objects of ivvt_pwm_vb_cor (axis set by tab_axis_x_u8/tab_axis_y_u8, value read by tab_curve_u16/tab_curve_u8/tab_map_u8) */
#if SW_VERSION == 430037
#define CURVE_E4B8       0x001E3CBE
#else
#define CURVE_E4B8_FD32  0x001F0924                     /* b_FD32_3 set */
#define CURVE_E4B8       0x001F08F4
#endif

/* Initialize VANOS post-start timers v_400EF/v_400F0 and compute x_E470. */
void vanos_ti_as_timer_init(void) /* 430069: 0x1DC06 */
{
    if (!b_FD1C_0) {
        v_400EF = t_ti_as_0;
        v_400F0 = t_ti_as_1;
        v_400F1 = t_ti_as_2;
        v_400F2 = t_ti_as_3;
        v_400F3 = t_ti_as_4;
        v_400F4 = t_ti_as_5;
        v_400EC = t_soi_as;
        v_400ED = t_td_as;
        v_400DF = t_cam_sp_as_in;
        v_400DE = t_cam_sp_as_ex;
        v_400E7 = t_isapwm_erg_as;
        v_400EA = t_lshpwm_as_up_1;
        v_400EB = t_lshpwm_as_up_2;
        v_400E8 = t_lshpwm_as_down_1;
        v_400E9 = t_lshpwm_as_down_2;
        v_u8_400E0 = t_cppwm_as;
        v_400E1 = t_iga_as_0;
        v_400E2 = t_iga_as_1;
        v_400E3 = t_iga_as_2;
        v_400E4 = t_iga_as_3;
        v_400E5 = t_iga_as_4;
        v_400E6 = t_iga_as_5;
        v_400EE = t_n_perc_ecf_as;
    }
    vanos_xe470_scale_calc();
}

/* vanos_vls_diag_dispatch (037 f37_1EFE6): with b_FDB0_2 set, runs vls_diag on the two channel bytes of v_40C68; otherwise resets
 * the diagnosis state */
extern bit b_FDB0_2;
void vanos_vls_diag_dispatch(void) /* 430069: 0x1E7CC */
{
    if (b_FDB0_2) {
        vls_diag(((uint8 *)v_40C68)[CH_BYTES_OFS - 1]);
        vls_diag(((uint8 *)v_40C68)[VSEL(0xA8, 0xA4)]);
    } else {
        v_40C68->bB7 = 0;
        v_40C68->w2C = v_40C68->w2E = 0;
    }
}

/* vls_diag: two-channel plausibility (channel struct selected by v_40C68) */
void vls_diag(uint8 k) /* 430069: 0x1E80C; name inferred */
{
    struct ch *p;
    uint16 h;
    uint8 n;
    n = k;
    p = v_40C68;
    switch (p->bB7) {
    case 2:
        if (n < p->bBA)
            p->w2C = 0;
        else if (p->w134 <= c_sum_cycnr_min_diag) {
            if (n > p->bB9) {
                tab_axis_x_u8(ldpm_n_32_1, n_32);
                tab_axis_y_u16(ldpm_maf_13, maf);
                h = (uint16)tab_map_u8(ip_t_vls_cycnr_afr_max__n__maf) << 8;
                p->w12C = div_frac_u16_sat(++p->w2C, h);
                p->w130 = add_u16_sat(p->w130, p->w12C);
                p->w134 = p->w134 + 1;
                p->w128 = p->w130 / p->w134;
                p->w2E = 0;
                p->bB7 = 1;
            } else if (add_u8_sat(n, c_vls_hys) > p->bB8)
                p->w2C++;
            else {
                p->w2E = p->w2C = 0;
                p->bB7 = 0;
            }
        } else {
            p->w2C = 0;
            p->bB7 = 0;
        }
        p->bB8 = n;
        break;
    case 1:
        if (n > p->bB9)
            p->w2E = 0;
        else if (p->w136 <= c_sum_cycnr_min_diag) {
            if (n < p->bBA) {
                tab_axis_x_u8(ldpm_n_32_1, n_32);
                tab_axis_y_u16(ldpm_maf_13, maf);
                p->w12E = div_frac_u16_sat(++p->w2E, (uint16)tab_map_u8(ip_t_vls_cycnr_afl_max__n__maf) << 8);
                p->w132 = add_u16_sat(p->w132, p->w12E);
                p->w136 = p->w136 + 1;
                p->w12A = p->w132 / p->w136;
                p->w2C = 0;
                p->bB7 = 2;
            } else if (sub_u8_sat(n, c_vls_hys) < p->bB8)
                p->w2E++;
            else {
                p->w2C = p->w2E = 0;
                p->bB7 = 0;
            }
        } else {
            p->w2E = 0;
            p->bB7 = 0;
        }
        p->bB8 = n;
        break;
    default:
        p->bB8 = n;
        p->w2E = p->w2C = 0;
        if (n > p->bB9)
            p->bB7 = 1;
        else if (n < p->bBA)
            p->bB7 = 2;
    }
    if (p->w136 > c_sum_cycnr_min_diag && p->w134 > c_sum_cycnr_min_diag) {
        lam_diag_step_rdy = 1;
        if (p == &v_ch_40DD8) {
            p->w128 = mul_u16_q15_sat(p->w128, c_fac_vls_swi_2);
            p->w12A = mul_u16_q15_sat(p->w12A, c_fac_vls_swi_2);
        }
        if (p->w128 >= c_vls_cycnr_afr_ratio_mv_max) {
            if (p->w12A >= c_vls_cycnr_afl_ratio_mv_max)
                fmon_fault_type = 2;
            else
                fmon_fault_type = 8;
        } else if (p->w12A >= c_vls_cycnr_afl_ratio_mv_max)
            fmon_fault_type = 4;
        else if (p == &v_ch_40C6A)
            FLT_CLR(v_4110C, FLT_030);
        else
            FLT_CLR(v_4110C, FLT_040);
        if (p == &v_ch_40C6A) {
            FLT_REPORT(FLT_030, c_6D322, b_FDB4_14)
            v_4058C = mul_u16_shr8_sat(p->w128, c_vls_max_cycnr >> 1);
            v_4058E = mul_u16_shr8_sat(p->w12A, c_vls_max_cycnr >> 1);
            v_40590 = mul_u16_shr8_sat(c_vls_cycnr_afr_ratio_mv_max, c_vls_max_cycnr >> 1);
            v_40592 = mul_u16_shr8_sat(c_vls_cycnr_afl_ratio_mv_max, c_vls_max_cycnr >> 1);
            v_40594 = p->bB9;
            v_40595 = p->bBA;
            v_40512 = p->w128;
            v_40510 = p->w12A;
            v_4051A = c_vls_cycnr_afr_ratio_mv_max;
            v_40518 = c_vls_cycnr_afl_ratio_mv_max;
        } else {
            FLT_REPORT(FLT_040, c_6D3FE, b_FDB6_8)
            v_4059A = mul_u16_shr8_sat(p->w128, c_vls_max_cycnr >> 1);
            v_4059C = mul_u16_shr8_sat(p->w12A, c_vls_max_cycnr >> 1);
            v_4059E = mul_u16_shr8_sat(c_vls_cycnr_afr_ratio_mv_max, c_vls_max_cycnr >> 1);
            v_405A0 = mul_u16_shr8_sat(c_vls_cycnr_afl_ratio_mv_max, c_vls_max_cycnr >> 1);
            v_405A2 = p->bB9;
            v_405A3 = p->bBA;
            v_4053A = p->w128;
            v_40538 = p->w12A;
            v_40542 = c_vls_cycnr_afr_ratio_mv_max;
            v_40540 = c_vls_cycnr_afl_ratio_mv_max;
        }
    }
}

/* Update engine-speed-limit flags flt_vanos_any/12/13 and call n_max_limit. */
void vanos_nmax_flags_update(void) /* 430069: 0x23FEA */
{
    flt_vanos_any = b_FDBA_0 || flt_vanos_in_stage || flt_vanos_ex_stage;
    b_FD26_12 = (pedal_limp_state & 0xEE) != 0;
    b_FD26_13 = (pedal_limp_state & 0x10) != 0;
    n_max_limit();
}

void vo_cor_calc(void) /* 430069: 0x348AC; name inferred */
{
    tab_axis_x_u8(ldpm_tco_16, tco);
    tab_axis_y_u16(ldpm_vo_2, vo);
    ti_vo_wup = tab_map_u8(ip_ti_vo_wup__tco__vo);
    tab_axis_x_u16(ldpm_vo_1, vo);
    ti_vo_fast_wf = tab_curve_u8(ip_ti_vo_fast_wf__vo);
    ti_vo_slow_wf = tab_curve_u8(ip_ti_vo_slow_wf__vo);
    ti_pvs_vo_fac = tab_curve_u8(ip_ti_pvs_vo_fac__vo);
    tab_axis_x_u16(ldp_vo__nr_ip_maf, vo);
    nr_ip_maf = tab_curve_u16(ip_nr_ip_maf__vo);
    tab_axis_x_u8(ldpm_tco_16, tco);
    tab_axis_y_u16(ldpm_vo_2, vo);
    isapwm_vo_add = tab_map_u16(ip_isapwm_vo_add__tco__vo);
}

/* Compute scaled VANOS timing product x_E470 from v_u16_4074E + v_4075A. */
void vanos_xe470_scale_calc(void) /* 430069: 0x45B38 */
{
    scratch_u32 = mul_u32_u16_sat((uint32)v_u16_4074E + v_4075A, (uint16)v_400EF << 5);
    x_E470 = (uint16)(scratch_u32 >> 16);
    scratch_u32 = mul_u32_u16_sat((uint32)v_40750 + v_4075C, (uint16)v_400F0 << 5);
    x_E472 = (uint16)(scratch_u32 >> 16);
    scratch_u32 = mul_u32_u16_sat((uint32)v_40752 + v_4075E, (uint16)v_400F1 << 5);
    x_E474 = (uint16)(scratch_u32 >> 16);
    scratch_u32 = mul_u32_u16_sat((uint32)v_40754 + v_40760, (uint16)v_400F2 << 5);
    x_E476 = (uint16)(scratch_u32 >> 16);
    scratch_u32 = mul_u32_u16_sat((uint32)v_40756 + v_40762, (uint16)v_400F3 << 5);
    x_E478 = (uint16)(scratch_u32 >> 16);
    scratch_u32 = mul_u32_u16_sat((uint32)v_40758 + v_40764, (uint16)v_400F4 << 5);
    x_E47A = (uint16)(scratch_u32 >> 16);
}

void ivvt_pwm_vb_cor(void) /* 430069: 0x58504; name inferred */
{
    tab_axis_x_u8(ldpm_vb_1, vb);
    x_E47C = (uint16)tab_curve_u8(ip_ti_add_dly__vb) << 3;
#if SW_VERSION == 430037   /* one curve; the x_E4BC request (ign_xe4bc_update in 430069) is written inline */
    x_E4B8 = add_u16_s16_sat(tab_curve_u16(CURVE_E4B8), (sint8)v_400ED << 4);
    E4BC_UPDATE()
#else
    if (b_FD32_3)
        x_E4B8 = add_u16_s16_sat(tab_curve_u16(CURVE_E4B8_FD32), (sint8)v_400ED << 4);
    else
        x_E4B8 = add_u16_s16_sat(tab_curve_u16(CURVE_E4B8), (sint8)v_400ED << 4);
    ign_xe4bc_update();
#endif
    if (flag_vb_low_supply)
        x_E4B6 = 0x8000;
    else
        x_E4B6 = 0xA000;
    tab_axis_x_u8(ldp_vb__fac_ivvtpwm_vb, vb);
    fac_ivvtpwm_vb = tab_curve_u8(ip_fac_ivvtpwm_vb__vb);
    if (vanos_bank_a_state == 2) {
        tab_axis_x_u8(ldpm_tmag_1, tmag);
        tab_axis_y_u8(ldp_vb__ivvthpwm, vb);
        if ((b_FD38_13 || b_FDA2_2 || b_FD82_3) && !b_FD8E_8) {
            BANK_A(0).m_40A79 = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(ip_ivvthpwm__tmag__vb), (sint8)BANK_A(0).m_40A82), (sint8)(v_40A85[i_FB6B] - 0x80));
            s_FE30 = TO_FE3X(BANK_A(0).m_40A79);
        }
        if ((b_FD38_12 || b_FDA4_2 || b_FD82_4) && !b_FD8E_9) {
            BANK_A(1).m_40A79 = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(ip_ivvthpwm__tmag__vb), (sint8)BANK_A(1).m_40A82), (sint8)(v_40BF3[i_FB6B] - 0x80));
            s_FE32 = TO_FE3X(BANK_A(1).m_40A79);
        }
    } else {
        BANK_A(0).m_40A78 = c_ivvtpwm_rtd_in;
        if (!b_FD8E_8)
            BANK_A(0).m_40A79 = mul_hi_shr7_u8(BANK_A(0).m_40A78, fac_ivvtpwm_vb);
        else
            BANK_A(0).m_40A79 = BANK_A(0).m_40A81;
        s_FE30 = TO_FE3X(BANK_A(0).m_40A79);
        BANK_A(1).m_40A78 = c_ivvtpwm_adc_ex;
        if (!b_FD8E_9)
            BANK_A(1).m_40A79 = mul_hi_shr7_u8(BANK_A(1).m_40A78, fac_ivvtpwm_vb);
        else
            BANK_A(1).m_40A79 = BANK_A(1).m_40A81;
        s_FE32 = TO_FE3X(BANK_A(1).m_40A79);
    }
    vs_filter();
    pvs_bls_plaus();
    rough_road_detect();
    maf_diag();
    if (b_FDB2_0 || b_FDC0_4)
        flt_maf_sensor = 1;
    else
        flt_maf_sensor = 0;
    acr_test_dispatch();
    vanos_nmax_flags_update();
    if (b_FD2E_8 ^= 1)
        hw_key_debounce_fsm();
    if (c_conf_dmtl == 1)
        dmtl_main();
    vanos_xe470_scale_calc();
#if SW_VERSION == 430069
    crk_sync_check();
#endif
}

void vls_ini_check(struct ch5 *p) /* 430069: 0x5BCCC; name inferred */
{
    p->a = (uint16)c_vls_ini_max << 8;
    p->b = (uint16)c_vls_ini_min << 8;
    p->ra = add_u8_sat(((uint8 *)p)[0x29], c_vls_mmv_hys);
    p->rb = sub_u8_sat(((uint8 *)p)[0x27], c_vls_mmv_hys);
}

void ch_timers_reset(void) /* 430069: 0x5D75E; name inferred */
{
    vanos_in_timer_done = 0;
    b_FD52_13 = 0;
    t_iga_ch = 0;
    b_FD52_14 = 0;
    t_ch_ti = 0;
    v_4049C = 0x80;
}

void ch_time_calc(void) /* 430069: 0x5D776; name inferred */
{
    tab_axis_x_u8(ldpm_tco_st_2, tco_st);
    if (flag_eol_mode_active) {
        tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
        t_iga_ch = tab_map_u16(ip_t_iga_ch__tco_st__km_ctr);
    } else
        t_iga_ch = tab_curve_u16_idx(id_t_iga_ch_cat_var__tco_st);
    if (t_iga_ch) {
        vanos_in_timer_done = 1;
        b_FD52_13 = 1;
        iga_tco_ch();
        tab_axis_x_u8(ldpm_tco_st_5, tco_st);
        if (flag_eol_mode_active) {
            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
            t_ch_ti = tab_map_u16(ip_t_ch_ti__tco_st__km_ctr);
        } else
            t_ch_ti = tab_curve_u16_idx(id_t_ch_ti_cat_var__tco_st);
        if (t_ch_ti) {
            b_FD52_14 = 1;
            b_FD3E_11 = 1;
            b_FD3E_10 = 1;
        }
    }
}

void ch_2_timer_reset(void) /* 430069: 0x5D8B0; name inferred */
{
    vanos_ex_timer_done = 0;
    b_FD52_10 = 0;
    t_ch_2 = 0;
    v_4049D = 0x80;
    b_FD52_8 = 0;
    b_FD52_7 = 0;
    x_E38E = 0;
    b_FD52_9 = 0;
    x_E38E = 0;
    x_E38A = 0xFFFF;
}

void ch_2_time_calc(void) /* 430069: 0x5D8D4; name inferred */
{
    if (vs <= c_vs_max_ch_2) {
        tab_axis_x_u8(ldpm_tco_st_2, tco_st);
        tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
        if (flag_eol_mode_active)
            t_ch_2 = tab_map_u16(ip_t_ch_2__tco_st__km_ctr);
        else
            t_ch_2 = tab_curve_u16_idx(id_t_ch_2_cat_var__tco_st);
        if (t_ch_2) {
            vanos_ex_timer_done = 1;
            b_FD52_10 = 1;
            fac_iga_ch_2_calc();
            if (vs > c_vs_max_ch_2_intr) {
                b_FD52_7 = 1;
                x_E38E = 0;
            } else {
                b_FD52_7 = 0;
                x_E38E = x_E38C;
            }
            if (vs > c_vs_max_ch_2_intr || flag_at_in_gear) {
                b_FD52_6 = 1;
                LO_BYTE(x_E38A) = 0;
                HI_BYTE(x_E38A) = c_fac_iga_ch_2_is;
            } else {
                b_FD52_6 = 0;
                x_E38A = 0xFFFF;
            }
        }
    }
    b_FD52_9 = 0;
}
