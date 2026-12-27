/* lambda.c - lambda control: controller init, limits, sensor heating, adaptation banks */
#include "ms43.h"
#include "calapi.h"
#include "fmemrec.h"
#include "adc.h"
#include "bankrec.h"
#include "bankst.h"
#include "calobj.h"
#include "e4bc.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

#define SETUP(w, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, Z1, Z2) \
    w &= 0xFF03; a = c_nr_r_ls_diag_mes; b = c_t_cur_on_up_ls; c = c_t_cur_dly_ls_up; d = c_t_cur_off_up_ls; e = c_t_cur_dly_r_up_ls_mes_max; f = c_t_cur_dly_r_up_ls_mes_max_max; \
    g = 0xFFFF; h = 0xFF; i = c_nr_r_ls_diag_mes; j = Z1; k = c_t_cur_dly_ls_down; l = Z2; m = c_t_cur_dly_r_down_ls_mes_max; n = c_t_cur_dly_r_down_ls_mes_max_ma; o = 0xFFFF; p = 0xFF;

struct ch5c { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 wA; uint16 wC; uint16 wE; uint16 w10;
              uint16 w12; uint16 w14; uint16 w16; uint16 w18; };

extern const uint16 c_6CB04[];
extern const uint16 c_6CB10[];
extern const uint16 c_maf_kgh_max_lsh_diag;           /* 430069: 0x7075C */
extern const uint16 c_r_ls_min_diag;                  /* 430069: 0x7081C */
extern const uint16 c_t_dly_reac_fsd_maf;             /* 430069: 0x70894 */
extern const uint16 c_t_maf_min_fsd;                  /* 430069: 0x708CA */
extern const uint16 c_temp_cur_on_down_ls_max;        /* 430069: 0x70934; name inferred */
extern const uint16 c_temp_cur_on_down_ls_min;        /* 430069: 0x70936 */
extern const uint16 c_temp_cur_on_up_ls_max;          /* 430069: 0x70938 */
extern const uint16 c_temp_cur_on_up_ls_min;          /* 430069: 0x7093A */
extern const uint8 c_6D25C[];
extern const uint8 c_6D288[];
extern const uint8 c_6D2B4[];
extern const uint8 c_6D2E0[];
extern const uint8 c_lshpwm_min_diag;   /* 430069: 0x70BC3 */
extern const uint8 c_nr_r_fac_max;      /* 430069: 0x70C30 */
extern const uint8 c_r_fac_max;         /* 430069: 0x70C4B */
extern const uint8 c_sum_r_ls_mes_diag; /* 430069: 0x70C69 */
extern uint16 x_u16_E37C;

extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint16 limit_s16_signed(sint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);

#if SW_GEN < 430055
extern const uint16 c37_7078A;   /* upper limit of the mean */
#define C_LSH_MAX_DIAG c37_7078A
#elif SW_GEN < 430066
extern const uint16 c56_707DA;
#define C_LSH_MAX_DIAG c_r_ls_max_diag_v56
#endif

void lam_mv_dif_cp_calc(sint16 d) /* 430069: 0x20AEE; name inferred */
{
    sint16 t;
    t = add_s16_sat(cp_lam_adapt_err + OFS16_ZERO, d);
    if (t < 0) {
        if (t < 0xB000)          /* 0xB000 is unsigned int: unsigned compare */
            t = 0xB000;
    } else if (t > 0x5000)
        t = 0x5000;
    cp_lam_adapt_err = limit_s16_signed(t, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
    lam_mv_dif_cp = limit_s16_signed(t, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
    lam_cp_ref = lam_cp;
    cppwm_clc_ref = cppwm_clc;
}

void lam_ti_update(uint16 k) /* 430069: 0x20B58; name inferred */
{
    lam_1 = lam_limit(lam_1, k);
    BANK_B(0).lam_old = lam_limit(BANK_B(0).lam_old, k);
    BANK_B(0).lam_mv = lam_limit(BANK_B(0).lam_mv, k);
    BANK_B(0).m_40C88 = lam_limit(BANK_B(0).m_40C88, k);
    if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
        lam_2 = lam_limit(lam_2, k);
        BANK_B(1).lam_old = lam_limit(BANK_B(1).lam_old, k);
        BANK_B(1).lam_mv = lam_limit(BANK_B(1).lam_mv, k);
        BANK_B(1).m_40C88 = lam_limit(BANK_B(1).m_40C88, k);
    }
}

void lsh_down_cur_timer(void) /* 430069: 0x3794C; name inferred */
{
    BANK_B(0).m_40D0E = 0;
    BANK_B(1).m_40D0E = 0;
    SETUP(lam_1_bitword_1, BANK_B(0).m_40DB4, i_FBC2, i_FBC3, BANK_B(0).m_40DCE, BANK_B(0).m_40DB8, BANK_B(0).m_40DBC, r_ls_up_1, BANK_B(0).m_40DB6, BANK_B(0).m_40DB5, i_FBC6, i_FBC7,
          BANK_B(0).m_40DCC, BANK_B(0).m_40DBA, BANK_B(0).m_40DBE, r_ls_down_1, BANK_B(0).m_40DB7, c_t_cur_on_down_ls, c_t_cur_off_down_ls)
    if (eol_test_mode == 2) {
        SETUP(lam_2_bitword_1, BANK_B(1).m_40DB4, i_FBCA, i_FBCB, BANK_B(1).m_40DCE, BANK_B(1).m_40DB8, BANK_B(1).m_40DBC, r_ls_up_2, BANK_B(1).m_40DB6, BANK_B(1).m_40DB5, i_FBCE, i_FBCF,
              BANK_B(1).m_40DCC, BANK_B(1).m_40DBA, BANK_B(1).m_40DBE, r_ls_down_2, BANK_B(1).m_40DB7, c_t_cur_on_down_ls, c_t_cur_off_down_ls)
    }
}

/* lsh_diag: per-bank adaptation/plausibility (k = 0..3 selects the bank) */
/* lsh_diag: per-bank mean / plausibility check.  The bank selection is shared; the evaluation differs:
 * 430037: mean of lsh_diag_res_tmp over c_sum_r_ls_mes_diag samples while x_vol_u16_E378 is inside its window,
 * limited to c_r_ls_min_diag..c37_7078A, reported per bank;
 * 430069: debounced sample (b/c/d per bank), second sum l12 from tab_dmap_ww_u16, limit p->w16. */
void lsh_diag(uint8 k) /* 430069: 0x37B40; name inferred */
{
    struct bk *p;
#if SW_GEN >= 430064
    uint16 c;
    uint16 d;
    uint8 b;
#endif
    switch (k) {
    case 0:
        scratch_u32_vol_u16 = temp_mmv_sub_wall_up_1;
        x_u16_E37C = c_temp_cur_on_up_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_up_ls_max;
        lsh_diag_res_tmp = r_ls_up_1;
        p = &v_40F66;
#if SW_GEN >= 430064   /* 430069 also carries the per-bank debounce state */
        b = v_40DB0;
        c = v_40DC0;
        d = v_40DC4;
#endif
        break;
    case 1:
        scratch_u32_vol_u16 = teg_dew_acc_dn_b2;
        x_u16_E37C = c_temp_cur_on_up_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_up_ls_max;
        lsh_diag_res_tmp = r_ls_up_2;
        p = &v_40F7E;
#if SW_GEN >= 430064   /* 430069 also carries the per-bank debounce state */
        b = v_40F1E;
        c = v_40F2E;
        d = v_40F32;
#endif
        break;
    case 2:
        scratch_u32_vol_u16 = temp_mmv_sub_wall_down_1;
        x_u16_E37C = c_temp_cur_on_down_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_down_ls_max;
        lsh_diag_res_tmp = r_ls_down_1;
        p = &v_40FA6;
#if SW_GEN >= 430064   /* 430069 also carries the per-bank debounce state */
        b = v_40DB1;
        c = v_40DC2;
        d = v_40DC6;
#endif
        break;
    case 3:
        scratch_u32_vol_u16 = teg_dew_acc_dn_b1;
        x_u16_E37C = c_temp_cur_on_down_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_down_ls_max;
        lsh_diag_res_tmp = r_ls_down_2;
        p = &v_40FBE;
#if SW_GEN >= 430064   /* 430069 also carries the per-bank debounce state */
        b = v_40F1F;
        c = v_40F30;
        d = v_40DC6;
#endif
        break;
    }
#if SW_GEN >= 430064
    if (maf_kgh < c_maf_kgh_max_lsh_diag && p->b6 > c_lshpwm_min_diag && vb > c_obd_vb_min) {
        if (mul_u16_sat(d, c_r_fac_max) / 10 < lsh_diag_res_tmp) {
            if (b < c_nr_r_fac_max) {
                b++;
                c = d;
            } else {
                b = 0;
                c = lsh_diag_res_tmp;
                d = lsh_diag_res_tmp;
            }
        } else {
            b = 0;
            c = lsh_diag_res_tmp;
            d = lsh_diag_res_tmp;
        }
        if (scratch_u32_vol_u16 > x_u16_E37C && scratch_u32_vol_u16 < lam_cyl_ad_trim && b == 0) {
            if (p->b7 < c_sum_r_ls_mes_diag) {
                p->b7++;
                p->l0E += c;
                switch (k) {
                case 0:
                    goto z;
                case 1:
                    p->l12 += tab_dmap_ww_u16(c_6CB04, teg_dew_energy_b2, v_40F8A);
                    break;
                case 2:
                    p->l12 += tab_dmap_ww_u16(c_6CB10, teg_dew_acc_up_b1, v_40FB2);
                    break;
                case 3:
                    p->l12 += tab_dmap_ww_u16(c_6CB10, teg_dew_acc_up_b2, v_40FCA);
                    break;
                }
            } else {
                p->w08 = div_u32_u16_sat(p->l0E, c_sum_r_ls_mes_diag);
                p->w16 = div_u32_u16_sat(p->l12, c_sum_r_ls_mes_diag);
                if (p->w08 < c_r_ls_min_diag) {
                    fmon_fault_type = 8;
                    v_40C28 = c_r_ls_min_diag;
                } else if (p->w08 > p->w16) {
                    fmon_fault_type = 8;
                    v_40C28 = p->w16;
                } else
                    v_40C28 = p->w16;
                switch (k) {
                case 0:
                    b_FD3C_0 = 1;
#if SW_GEN >= 430066
                    if (fmon_fault_type)
                        b_FD3C_4 = 1;
                    else
                        FLT_CLR(fault_bits_2, FLT_021);
#else
                    if (!fmon_fault_type)
                        FLT_CLR(fault_bits_2, FLT_021);
#endif
                    FLT_REPORT(FLT_021, c_6D25C, b_FDB4_5)
                    v_40520 = p->w08;
                    v_40524 = v_40C28;
                    break;
                case 1:
                    b_FD3C_1 = 1;
#if SW_GEN >= 430066
                    if (fmon_fault_type)
                        b_FD3C_5 = 1;
                    else
                        FLT_CLR(fault_bits_2, FLT_023);
#else
                    if (!fmon_fault_type)
                        FLT_CLR(fault_bits_2, FLT_023);
#endif
                    FLT_REPORT(FLT_023, c_6D288, b_FDB4_7)
                    v_40548 = p->w08;
                    v_4054C = v_40C28;
                    break;
                case 2:
                    b_FD3C_2 = 1;
                    if (!fmon_fault_type)
                        FLT_CLR(fault_bits_2, FLT_025);
                    FLT_REPORT(FLT_025, c_6D2B4, b_FDB4_9)
                    v_40522 = p->w08;
                    v_40526 = v_40C28;
                    break;
                case 3:
                    b_FD3C_3 = 1;
                    if (!fmon_fault_type)
                        FLT_CLR(fault_bits_2, FLT_027);
                    FLT_REPORT(FLT_027, c_6D2E0, b_FDB4_11)
                    v_4054A = p->w08;
                    v_4054E = v_40C28;
                    break;
                }
            }
        }
    }
    goto out;
z:
    p->l12 += tab_dmap_ww_u16(c_6CB04, teg_dew_energy_b1, v_40F72);
out:
    switch (k) {
    case 0:
        v_40DB0 = b;
        v_40DC0 = c;
        v_40DC4 = d;
        break;
    case 1:
        v_40F1E = b;
        v_40F2E = c;
        v_40F32 = d;
        break;
    case 2:
        v_40DB1 = b;
        v_40DC2 = c;
        v_40DC6 = d;
        break;
    case 3:
        v_40F1F = b;
        v_40F30 = c;
        v_40F34 = d;
        break;
    }
#else
    if (maf_kgh < c_maf_kgh_max_lsh_diag && p->b6 > c_lshpwm_min_diag && scratch_u32_vol_u16 > x_u16_E37C && scratch_u32_vol_u16 < lam_cyl_ad_trim) {
        if (p->n >= c_sum_r_ls_mes_diag) {
            p->w0E = div_u32_u16_sat(p->l08, c_sum_r_ls_mes_diag);
            if (p->w0E < c_r_ls_min_diag) {
                fmon_fault_type = 8;
                v_40C28 = c_r_ls_min_diag;
            } else if (p->w0E > C_LSH_MAX_DIAG) {
                fmon_fault_type = 8;
                v_40C28 = C_LSH_MAX_DIAG;
            } else
                v_40C28 = C_LSH_MAX_DIAG;
            switch (k) {
            case 0:
                b_FD3C_0 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(fault_bits_2, FLT_021);
                FLT_REPORT(FLT_021, c_6D25C, b_FDB4_5)
                v_40520 = p->w0E;
                v_40524 = v_40C28;
                break;
            case 1:
                b_FD3C_1 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(fault_bits_2, FLT_023);
                FLT_REPORT(FLT_023, c_6D288, b_FDB4_7)
                v_40548 = p->w0E;
                v_4054C = v_40C28;
                break;
            case 2:
                b_FD3C_2 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(fault_bits_2, FLT_025);
                FLT_REPORT(FLT_025, c_6D2B4, b_FDB4_9)
                v_40522 = p->w0E;
                v_40526 = v_40C28;
                break;
            case 3:
                b_FD3C_3 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(fault_bits_2, FLT_027);
                FLT_REPORT(FLT_027, c_6D2E0, b_FDB4_11)
                v_4054A = p->w0E;
                v_4054E = v_40C28;
                break;
            }
        } else {
            p->n++;
            p->l08 += lsh_diag_res_tmp;
        }
    }
#endif
}

/* lam_ctl_init: initialise the two knock/adaptation channel blocks at v_u8_arr_40C6A and v_u8_arr_40DD8 */
void lam_ctl_init(void) /* 430069: 0x59422; name inferred */
{
    lam_state_3 &= 0xFFE4;
    lam_bank_sel = 1;
    b_FD40_4 = 1;
    b_FD3E_15 = 0;
    lv_cat_afr_sap_1 = 0;
    lv_cat_afr_ch_1 = 0;
    lv_cat_afr_hst_1 = 0;
    lv_cat_afr_sap_2 = 0;
    lv_cat_afr_ch_2 = 0;
    lv_cat_afr_hst_2 = 0;
    b_FD3E_14 = 0;
    b_FD3E_13 = 0;
    fsd_pu_reac_timer = 0;
    maf_int_dly_sap_ch = 0;
    maf_int_dly_hst = 0;
    maf_int_dly_puc = 0;
    maf_int_puc = 0;
    i_FDA6 = 0;
    cp_lam_adapt_err = OFS16_ZERO;
    BANK_B(0).lam_state_1 = 0;
    BANK_B(0).lam_state_2 = 0;
    BANK_B(0).lam_state_2 |= 0x2000;
    BANK_B(0).lam_lim_afr = c_lam_max;
    BANK_B(0).lam_lim_afl = c_lam_min;
    BANK_B(0).lam_i = 0x0144;
    BANK_B(0).ctr_lam_afl_afr = 0;
    BANK_B(0).sum_p_ls_diag = 0;
    BANK_B(0).sum_p_cp = 0;
    BANK_B(0).sum_lam_p = 0;
    BANK_B(0).sum_p_jump = 0;
    BANK_B(0).m_40C86 = 0x8000;
    lam_1 = 0x8000;
    BANK_B(0).lam_old = 0x8000;
    BANK_B(0).lam_mv = 0x8000;
    BANK_B(0).m_40C88 = 0x8000;
    BANK_B(0).ti_ad_add_mmv_pr = 0;
    BANK_B(0).vls_up_ol_diag_cnt = 0;
    BANK_B(0).vls_up_scg_diag_cnt = 0;
    BANK_B(0).ctr_lam_dly = 0;
    BANK_B(0).m_40D4A = 0;
    BANK_B(0).sum_crlc_ti_ad_fac_clc = 0;
    BANK_B(0).sum_crlc_ti_ad_add_clc = 0;
    BANK_B(0).ti_lam = 0x1000;
    BANK_B(0).m_40D3A = 0;
    BANK_B(0).t_dly_tco_is = 0x8000;
    BANK_B(0).t_dly_tco = 0x8000;
    BANK_B(0).m_40D44 = 0x4000;
    BANK_B(0).t_dly = 0x8000;
    BANK_B(0).t_lam_dly = 0;
    BANK_B(0).m_40CB4 = 0;
    BANK_B(0).m_40CB6 = 0;
#if SW_GEN >= 430055
    t_dly_reac_fsd_maf = c_t_dly_reac_fsd_maf;
    t_maf_min_fsd = c_t_maf_min_fsd;
    fsd_low_maf_inhibit = 0;
#endif
    BANK_B(0).cat_diag_err |= 0x10;
    BANK_B(0).vls_down_scg_diag_cnt = 0;
    BANK_B(1).lam_state_1 = 0;
    BANK_B(1).lam_state_2 = 0;
    BANK_B(1).lam_state_2 |= 0x2000;
    BANK_B(1).lam_lim_afr = c_lam_max;
    BANK_B(1).lam_lim_afl = c_lam_min;
    BANK_B(1).lam_i = 0x0144;
    BANK_B(1).ctr_lam_afl_afr = 0;
    BANK_B(1).sum_p_ls_diag = 0;
    BANK_B(1).sum_p_cp = 0;
    BANK_B(1).sum_lam_p = 0;
    BANK_B(1).sum_p_jump = 0;
    BANK_B(1).m_40C86 = 0x8000;
    lam_2 = 0x8000;
    BANK_B(1).lam_old = 0x8000;
    BANK_B(1).lam_mv = 0x8000;
    BANK_B(1).m_40C88 = 0x8000;
    BANK_B(1).ti_ad_add_mmv_pr = 0;
    BANK_B(1).vls_up_ol_diag_cnt = 0;
    BANK_B(1).vls_up_scg_diag_cnt = 0;
    BANK_B(1).ctr_lam_dly = 0;
    BANK_B(1).m_40D4A = 0;
    BANK_B(1).sum_crlc_ti_ad_fac_clc = 0;
    BANK_B(1).sum_crlc_ti_ad_add_clc = 0;
    BANK_B(1).ti_lam = 0x1000;
    BANK_B(1).m_40D3A = 0;
    BANK_B(1).t_dly_tco_is = 0x8000;
    BANK_B(1).t_dly_tco = 0x8000;
    BANK_B(1).m_40D44 = 0x4000;
    BANK_B(1).t_dly = 0x8000;
    BANK_B(1).t_lam_dly = 0;
    BANK_B(1).m_40CB4 = 0;
    BANK_B(1).m_40CB6 = 0;
    BANK_B(0).vls_down_dly_filtered.w = BANK_B(0).vls_down << 8;
    BANK_B(1).vls_down_dly_filtered.w = BANK_B(1).vls_down << 8;
    BANK_B(1).cat_diag_err |= 0x10;
    BANK_B(1).vls_down_scg_diag_cnt = 0;
    if (!flag_eol_mode_active) {
        ti_ad_fac_1 = 0x8000;
        ti_ad_fac_2 = 0x8000;
    }
    vls_ini_check(v_u8_arr_40C6A);
    vls_ini_check(v_u8_arr_40DD8);
}

/* This bit gates delay control while i_FDB0 holds the bank's lam_state_2.
   The catalyst monitor below reuses the scratch word for other flags. */
#define lam_dly_active b_FDB0_8

/* lam_bank_trim_clamp_step (037 f37_40F60): per-bank step over block B, banks 1..eol_test_mode (b_FD40_5 = bank 2), when flag_eol_mode_active.
   The bank's flag words lam_state_1 / lam_state_2 are worked on in i_FDAE / i_FDB0 and written back. With lam_dly_active and
   lam_diag_step_rdy, maf inside the window of the two curves over n_32 (430069: and the bank's b_FD3E_0 / b_FD3E_1
   clear) sets cat_diag_sf bit 13 and moves t_dly_ad_mmv toward m_40CBC by the fraction c_crlc_dly_ad_mmv, limited to cal_c_t_dly_ad_max..cal_c_t_dly_ad_min;
   otherwise bit 13 is cleared. */
extern uint16 i_FDAE;
extern const uint16 c_crlc_dly_ad_mmv; /* 430069: 0x700F0 */
extern const uint16 cal_c_t_dly_ad_min; /* 430069: 0x70E7E */
extern const uint16 cal_c_t_dly_ad_max; /* 430069: 0x70E7C */
extern sint16 mulfrac_s16(sint16 a, uint16 b);
extern sint16 clamp_s16(uint16 a, uint16 b, uint16 c);
/* Update and clamp per-bank lambda trim values across active banks. */
void lam_bank_trim_clamp_step(void) /* 430069: 0x5A376 */
{
    uint8 i;
    struct bank_b *p;
    if (flag_eol_mode_active) {
        for (i = 1, b_FD40_5 = 0; i <= eol_test_mode; i++, b_FD40_5 = 1) {
            if (b_FD40_5) {
                p = bkb_40C6A + 1;
                i_FDAE = p->lam_state_1;
                i_FDB0 = p->lam_state_2;
            } else {
                p = bkb_40C6A;
                i_FDAE = p->lam_state_1;
                i_FDB0 = p->lam_state_2;
            }
            if (lam_dly_active && lam_diag_step_rdy) {
                tab_axis_x_u8(ldpm_n_32_21, n_32);
                if (tab_curve_u16(ip_maf_dly_ad_min__n) <= maf && tab_curve_u16(ip_maf_dly_ad_max__n) >= maf
#if SW_GEN >= 430064
                    && ((b_FD40_5 && !b_FD3E_1) || (!b_FD40_5 && !b_FD3E_0))
#endif
                    ) {
                    p->cat_diag_sf |= 0x2000;
                    p->t_dly_ad_mmv = clamp_s16(add_s16_sat(p->t_dly_ad_mmv, mulfrac_s16(sub_s16_sat(p->t_dly_i.w.hi, p->t_dly_ad_mmv), c_crlc_dly_ad_mmv)),
                                           cal_c_t_dly_ad_min, cal_c_t_dly_ad_max);
                } else
                    p->cat_diag_sf &= ~0x2000;
            } else
                p->cat_diag_sf &= ~0x2000;
            p->lam_state_1 = i_FDAE;
            p->lam_state_2 = i_FDB0;
        }
    }
}

void lam_ctl_limit(struct ch5c *p) /* 430069: 0x5C182; name inferred */
{
    uint16 v;
    if (cps_flags & 0x0008) {
        p->w10 = c_lam_max;
        tab_axis_x_u8(ldp_n_32__lam_dif_max_cp, n_32);
        tab_axis_y_u8(ldp_maf__lam_dif_max_cp, maf_hi8);
        p->wE = sub_s16_sat(c_lam_min_cp + OFS16_ZERO, sub_s16_sat(tab_map_u16(ip_lam_dif_max_cp__n__maf), cp_lam_adapt_err + OFS16_ZERO)) + OFS16_ZERO;
    } else {
        v = p->w18 + OFS16_ZERO;
        if (v <= 0x5000) {
            if ((v = sub_u16_sat(c_lam_max, v)) < OFS16_ZERO)
                p->w10 = OFS16_ZERO;
            else
                p->w10 = v;
            p->wE = c_lam_min;
        } else {
            v = -v;
            if ((v = add_u16_sat(c_lam_min, v)) > OFS16_ZERO)
                p->wE = OFS16_ZERO;
            else
                p->wE = v;
            p->w10 = c_lam_max;
        }
    }
}

/* lam_ctrl_main_step (430069: 0x59842, 430037: 0x4049C): main per-bank lambda-control and adaptation task. */
extern uint16 crlc_dly_i; /* 430069: 0x40C50 */
extern uint16 fac_dly_p; /* 430069: 0x40C52 */
extern uint16 t_dly_i_step; /* 430069: 0x40C54 */
extern uint16 t_dly_p_base; /* 430069: 0x40C56 */
extern uint16 vls_down_crlc; /* 430069: 0x40C5C */
extern struct bank_b *v_40C68, *x_E35C;
extern volatile uint16 x_vol_u16_E33A;
extern uint32 v_u32_40F46;
extern uint32 v_u32_40F4A;
extern uint16 maf_dly_filter_lo; /* 430069: 0x40F46 */
extern uint16 n_dly_filter_lo; /* 430069: 0x40F4A */
extern uint16 n_dly_filter_hi; /* 430069: 0x40F4C */
extern volatile uint16 maf_dly_filter_hi; /* 430069: 0x40F48 */
extern uint8 vls_raw_1; /* 430069: 0x40D16 */
extern uint8 vls_up_1_prev_diag; /* 430069: 0x40D20 */
extern uint8 vls_down_1_prev_diag; /* 430069: 0x40D27 */
extern uint8 vls_raw_2; /* 430069: 0x40E84 */
extern uint8 vls_up_2_prev_diag; /* 430069: 0x40E8E */
extern uint8 vls_down_2_prev_diag; /* 430069: 0x40E95 */
extern uint8 x_E33B;
extern const uint16 c_crlc_lam_mv_dly; /* 430069: 0x700F8 */
extern const uint16 c_crlc_maf_dly; /* 430069: 0x700FA */
extern const uint16 c_crlc_n_dly; /* 430069: 0x700FC */
extern const uint16 c_lam_mv_dyw_dly; /* 430069: 0x70718 */
extern const uint16 c_maf_dyw_dly; /* 430069: 0x70732 */
extern const uint16 c_maf_int_dly_hst_max; /* 430069: 0x7073E */
extern const uint16 c_maf_int_dly_sap_max; /* 430069: 0x70742 */
extern const uint16 c_maf_min_fsd; /* 430069: 0x70778 */
extern const uint16 c_n_dyw_dly; /* 430069: 0x707A2 */
extern const uint16 c_t_dly_reac_fsd_maf; /* 430069: 0x70894 */
extern const uint16 c_t_maf_min_fsd; /* 430069: 0x708CA */
extern const sint32 c_s32_70EAA, c_s32_70EAE;
extern const uint8 c_vls_down_dly_puc_max; /* 430069: 0x70DAB */
extern const uint8 c_vls_hst_dly_max_down; /* 430069: 0x70DAE */
extern const uint8 c_vls_sap_dly_max_down; /* 430069: 0x70DBE */
extern bit b_FD40_1, b_FD40_6;
extern bit b_FDA8_2, b_FDA8_9;

extern void lam_up_o2_diag_bank(struct bank_b *p);
extern void lam_dn_o2_diag_bank(struct bank_b *p);
extern uint16 fuel_lam_closed_loop_step(struct bank_b *p);
extern uint16 lam_up_o2_ready_env(struct bank_b *p);
extern void lam_dn_o2_ready_chk(struct bank_b *p);
extern void f_5C258(struct bank_b *p, uint16 x);
extern void lam_lch_delta_check(struct bank_b *p);
extern void lam_lch_avg_check(struct bank_b *p);
extern void lam_up_o2_stuck_diag(struct bank_b *p);
extern void lam_adapt_limit_diag(struct bank_b *p);
extern void lam_adapt_limits_update(struct bank_b *p);
extern uint8 f_51C0A(uint16 a, uint16 b);
extern uint16 f_516E8(uint16 a, uint16 b);
extern sint32 f_51A3E(uint16 a, uint16 b);

inline bit lam_b3_ok(void) { return scratch_bit0 && !scratch_bit2 && !b_FDAE_14; }

/* Main dual-bank closed-loop lambda controller step. */
void lam_ctrl_main_step(void) /* 430069: 0x59842 */
{
    uint16 d;
    struct bank_b *p;
    struct bk *q; /* stock loads r7 = &v_40F7E/&v_40F66 (037 0x8EC4/0x8EB4) and never reads it */
    uint8 st;

    if (flag_eol_mode_active) {
        if (!flt_o2_heat_up_b1 && flag_igk_on)
            lam_up_o2_diag_bank(bkb_40C6A);
        else
            vls_up_1 = vls_raw_1;

        if (!flt_o2_heat_dn_b1 && flag_igk_on)
            lam_dn_o2_diag_bank(bkb_40C6A);
        else
            vls_down_1 = vls_down_1_prev_diag;

        if (eol_test_mode == 2) {
            if (!flt_o2_heat_up_b2 && flag_igk_on)
                lam_up_o2_diag_bank((bkb_40C6A + 1));
            else
                vls_up_2 = vls_raw_2;

            if (!flt_o2_heat_dn_b2 && flag_igk_on)
                lam_dn_o2_diag_bank((bkb_40C6A + 1));
            else
                vls_down_2 = vls_down_2_prev_diag;
        }

        if (!lam_bank_sel)
            vls_up_1_prev_diag = vls_up_1;
        else
            vls_up_2_prev_diag = vls_up_2;
    }

    lam_bank_sel = !lam_bank_sel;
    b_FD40_4 = lam_bank_sel;
    if (lam_bank_sel) {
        v_40C68 = (bkb_40C6A + 1);
        x_E35C = (bkb_40C6A + 1);
    } else {
        v_40C68 = bkb_40C6A;
        x_E35C = bkb_40C6A;
    }

    if (eol_test_mode != 2 && lam_bank_sel)
        return;

    if (lam_bank_sel) {
        p = (bkb_40C6A + 1);
        q = &v_40F7E;
        i_FDAE = BANK_B(1).lam_state_1;
        i_FDB0 = BANK_B(1).lam_state_2;
    } else {
        p = bkb_40C6A;
        q = &v_40F66;
        i_FDAE = BANK_B(0).lam_state_1;
        i_FDB0 = BANK_B(0).lam_state_2;
    }

    if (flag_eol_mode_active) {
        b_FDAE_3 = lam_b3_ok();
        b_FDB0_1 = 0;
        lam_dn_o2_ready_chk(p);
        if (!opst_stop && (!lam_bank_sel || !flt_o2_up_bank2) && (lam_bank_sel || !flt_o2_up_bank1))
            lam_up_o2_ready_env(p);
        st = fuel_lam_closed_loop_step(p);

        if (!lam_bank_sel) {
            n_dly_filter = lerp_u16_q16(n_dly_filter, n_engine, c_crlc_n_dly);
            if (absdiff_u16(n_engine, n_dly_filter_hi) < c_n_dyw_dly) {
                n_dly_stable = 1;
            } else {
                n_dly_stable = 0;
                n_dly_filter_hi = n_engine;
                n_dly_filter_lo = 0x8000;
            }

            maf_dly_filter = lerp_u16_q16(maf_dly_filter, maf, c_crlc_maf_dly);
            d = absdiff_u16(maf, maf_dly_filter_hi);
            if (d < c_maf_dyw_dly) {
                maf_dly_stable = 1;
            } else {
                maf_dly_stable = 0;
                maf_dly_filter_hi = maf_vol_u16;
                maf_dly_filter_lo = 0x8000;
            }
        }

        p->lam_mv_dly_filter.l = lerp_u16_q16(p->lam_mv_dly_filter.l, p->lam_mv, c_crlc_lam_mv_dly);
        if (absdiff_u16(p->lam_mv, p->lam_mv_dly_filter.w.hi) < c_lam_mv_dyw_dly) {
            p->cat_diag_sf |= 0x1000;
        } else {
            p->cat_diag_sf &= 0xEFFF;
            p->lam_mv_dly_filter.w.hi = p->lam_mv;
            p->lam_mv_dly_filter.w.lo = 0x8000;
        }

        if (b_FDB0_4) {
            if (b_FDAE_6 && p->vls_down > c_vls_down_dly_puc_max && t_min_puc_dly == 0) {
                if (lam_bank_sel)
                    lv_cat_afr_puc_2 = 0;
                else
                    lv_cat_afr_puc_1 = 0;
            } else if (maf_int_dly_puc == 0) {
                lv_cat_afr_puc_2 = 0;
                lv_cat_afr_puc_1 = 0;
            }
            if (!lv_cat_afr_puc_1 && !lv_cat_afr_puc_2)
                maf_int_dly_puc = 0;

            if (b_FDAE_6 && p->vls_down > c_vls_sap_dly_max_down) {
                if (lam_bank_sel) {
                    lv_cat_afr_ch_2 = 0;
                    lv_cat_afr_sap_2 = 0;
                } else {
                    lv_cat_afr_ch_1 = 0;
                    lv_cat_afr_sap_1 = 0;
                }
            } else if (maf_int_dly_sap_ch >= c_maf_int_dly_sap_max) {
                lv_cat_afr_ch_2 = 0;
                lv_cat_afr_ch_1 = 0;
                lv_cat_afr_sap_2 = 0;
                lv_cat_afr_sap_1 = 0;
            }

            if (b_FDAE_6 && p->vls_down > c_vls_hst_dly_max_down) {
                if (lam_bank_sel)
                    lv_cat_afr_hst_2 = 0;
                else
                    lv_cat_afr_hst_1 = 0;
            } else if (maf_int_dly_hst >= c_maf_int_dly_hst_max) {
                lv_cat_afr_hst_2 = 0;
                lv_cat_afr_hst_1 = 0;
            }

            if (lam_bank_sel) {
                if (!lv_cat_afr_puc_2 && !lv_cat_afr_sap_2 && !lv_cat_afr_ch_2 && !lv_cat_afr_hst_2)
                    b_FDB0_4 = 0;
            } else {
                if (!lv_cat_afr_puc_1 && !lv_cat_afr_sap_1 && !lv_cat_afr_ch_1 && !lv_cat_afr_hst_1)
                    b_FDB0_4 = 0;
            }
        }

        if (lam_dly_active) {
            tab_axis_x_u16(cal_ldpm_n_7, n_engine);
            tab_axis_y_u8(cal_ldpm_maf_4, maf_high_byte);
            /* Downstream voltage error feeds both delay terms. The P term
             * is gated by load and speed. The I term retains its fractional
             * word between updates and is limited before adaptation. */
            p->vls_sp_dly = tab_map_u8(ip_vls_sp_dly__n__maf);
            p->vls_down_dly_filtered.w = lerp_u16(p->vls_down_dly_filtered.w, (uint16)p->vls_down << 8, vls_down_crlc);
            p->vls_dif_dly = f_51C0A(p->vls_sp_dly, p->vls_down_dly_filtered.b.hi) + 0x80;

            tab_axis_x_u8(ldpm_vls_dif_dly_i_1, p->vls_dif_dly);
            t_dly_p_base = tab_curve_u16(ip_t_dly_p__vls_dif_dly_i) + 0x8000;
            if (lam_diag_step_rdy)
                t_dly_i_step = tab_curve_u16(ip_t_dly_i__vls_dif_dly_i) + 0x8000;

            tab_axis_x_u16(ldpm_maf_kgh_3, maf_kgh);
            fac_dly_p = tab_curve_u16(ip_fac_dly_p__maf_kgh);
            if (lam_diag_step_rdy)
                crlc_dly_i = tab_curve_u16(ip_crlc_dly_i__maf_kgh);

            if (lam_dly_p_in_range)
                p->t_dly_p = f_516E8(t_dly_p_base, mulfrac_u16(fac_dly_p, p->fac_cat_dly));
            else
                p->t_dly_p = 0;

            if (lam_diag_step_rdy) {
                p->t_dly_i.s = add_s32_sat(f_51A3E(t_dly_i_step, crlc_dly_i), p->t_dly_i.s);
                if (p->t_dly_i.s > c_t_dly_i_max_s32)
                    p->t_dly_i.s = c_t_dly_i_max_s32;
                else if (p->t_dly_i.s < c_t_dly_i_min_s32)
                    p->t_dly_i.s = c_t_dly_i_min_s32;
            }
        } else {
            p->t_dly_p = 0;
            if ((lam_bank_sel && (flt_o2_heat_up_b2 || flt_o2_heat_dn_b2)) || (!lam_bank_sel && (flt_o2_heat_up_b1 || flt_o2_heat_dn_b1)))
                p->t_dly_ad = 0;
        }

        if (fsd_pu_reac_timer > 0) {
            fsd_pu_reac_timer--;
            lv_fsd_pu_puc_reac = 1;
        } else {
            lv_fsd_pu_puc_reac = 0;
        }

#if SW_GEN >= 430055
        if (maf < c_maf_min_fsd) {
            if (t_maf_min_fsd > 0) {
                t_maf_min_fsd--;
            } else {
                fsd_low_maf_inhibit = 1;
                t_dly_reac_fsd_maf = c_t_dly_reac_fsd_maf;
            }
        } else {
            t_maf_min_fsd = c_t_maf_min_fsd;
            if (t_dly_reac_fsd_maf > 0 && fsd_low_maf_inhibit)
                t_dly_reac_fsd_maf--;
            else
                fsd_low_maf_inhibit = 0;
        }
#endif

        if (st == 1 && vanos_bank_a_state != 3) {
            if (!lv_fsd_pu_puc_reac && (!opst_overrun || tco >= c_tco_min_fsd_pu) &&
                !lv_fsd_lock && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
                !flt_tps_plaus && !flt_maf_sensor && !flt_tco_plaus && !flt_crank_cam_sync && !b_FDB2_3 && !flt_tia_plaus &&
                vanos_bank_a_state != 3 &&
                !flt_cp_valve_stage && !b_FDC2_13 && !b_FDC2_15 && !flt_sa_valve_stage && !flt_cp_purge_flow && !flt_sa_flow_diag &&
                ((lam_bank_sel && !b_FDBC_15) || (!lam_bank_sel && !b_FDBC_14))
#if SW_GEN >= 430064
                && ((lam_bank_sel && !b_FD3C_15) || (!lam_bank_sel && !b_FD3C_14))
#endif
            ) {
                lam_up_o2_stuck_diag(p);
                if (p == bkb_40C6A) {
                    if (FMON(FLT_032).st & FMON_ST_CYCLED)
                        b_FDB0_2 = 0;
                    else
                        lam_adapt_limit_diag(p);
                } else {
                    if (FMON(FLT_042).st & FMON_ST_CYCLED)
                        b_FDB0_2 = 0;
                    else
                        lam_adapt_limit_diag(p);
                }
            } else {
                b_FDB0_2 = 0;
            }

            if (p->sum_p_jump != p->sum_p_lim_dyn) {
                p->sum_p_lim_dyn = p->sum_p_jump;
                lam_lch_avg_check(p);
                lam_lch_delta_check(p);
                lam_adapt_limits_update(p);
            }
        } else {
            lam_cat_mon_active = 0;
            b_FDB0_2 = 0;
        }
    } else {
        f_5C258(p, n_engine);
    }

    p->lam_state_1 = i_FDAE;
    p->lam_state_2 = i_FDB0;
}

/* lam_sensor_diag_step (430069: 0x59E68, 430037: 0x40A5E): per-bank lambda-adaptation enable, fault check, and timer update. */
extern const uint8 c_6D08E[];
extern uint8 vls_down_crlc_hi; /* 430069: 0x40C5D */
extern const uint16 c_cat_diag_max_dly; /* 430069: 0x700D0 */
extern const uint16 c_lam_mv_dif_cp_dly; /* 430069: 0x7070C */
extern const uint16 c_maf_int_lam_dly_i; /* 430069: 0x70744 */
extern const uint16 c_maf_int_min_dly; /* 430069: 0x70748 */
extern const uint16 c_maf_int_min_dly_puc; /* 430069: 0x7074A */
extern const uint16 c_maf_lam_dly_p_max; /* 430069: 0x7076A */
extern const uint16 c_maf_lam_dly_p_min; /* 430069: 0x7076C */
extern const uint16 c_pvs_grd_sum_dly_max; /* 430069: 0x70800 */
extern const uint16 c_pvs_grd_sum_dly_min; /* 430069: 0x70802 */
extern const uint16 c_r_ls_down_dly_max; /* 430069: 0x70816 */
extern const uint8 c_lam_p_sum_diag; /* 430069: 0x70BBE */
extern const uint8 c_n_lam_dly_p_max; /* 430069: 0x70BED */
extern const uint8 c_n_lam_dly_p_min; /* 430069: 0x70BEE */
extern const uint8 c_pvs_grd_dec_dly; /* 430069: 0x70C41 */
extern const uint8 c_pvs_grd_dec_dly_sum; /* 430069: 0x70C42 */
extern const uint8 c_temp_min_cat_dly; /* 430069: 0x70D2C */
extern const uint8 c_vls_dif_max_min_diag; /* 430069: 0x70DAA */
extern bit b_FDB6_4, b_FDB6_5;
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);
extern void f_5BCCC(struct bank_b *p);

/* Dual-bank lambda sensor diagnostic and fault monitor step. */
void lam_sensor_diag_step(void) /* 430069: 0x59E68 */
{
    uint8 i;
    struct bank_b *p;

    if (!flag_eol_mode_active)
        return;

    if (!flt_tps_plaus && !flt_maf_sensor && !flt_crank_sensor && !b_FDC2_15 && !b_FDC2_13 && !flt_cp_valve_stage &&
        !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6 &&
        !lv_mis_a_state && vanos_bank_a_state != 3 && !flt_sa_flow_diag && !flt_sa_valve_stage && !flt_cp_purge_flow && !flt_tco_plaus) {
        BANK_B(0).lam_state_2 |= 0x0100;
        BANK_B(1).lam_state_2 |= 0x0100;
    } else {
        BANK_B(0).lam_state_2 &= ~0x0100;
        BANK_B(1).lam_state_2 &= ~0x0100;
        BANK_B(0).lam_state_2 &= ~0x0200;
        BANK_B(1).lam_state_2 &= ~0x0200;
    }

    if (n_32 <= c_n_lam_dly_p_max && n_32 >= c_n_lam_dly_p_min &&
        maf_vol_u16 <= c_maf_lam_dly_p_max && maf_vol_u16 >= c_maf_lam_dly_p_min)
        lam_dly_p_in_range = 1;
    else
        lam_dly_p_in_range = 0;

    if (((BANK_B(0).lam_state_2 | BANK_B(1).lam_state_2) & 0x0100) == 0x0100) {
        tab_axis_y_u16_idx(ldp_maf_kgh__vls_down_crlc, maf_kgh);
        vls_down_crlc_hi = tab_curve_u8_idx(id_vls_down_crlc__maf_kgh);
    }

    for (i = 1, b_FD40_5 = 0; i <= eol_test_mode; i++, b_FD40_5 = 1) {
        if (b_FD40_5) {
            p = bkb_40C6A + 1;
            i_FDAE = p->lam_state_1;
            i_FDB0 = p->lam_state_2;
        } else {
            p = bkb_40C6A;
            i_FDAE = p->lam_state_1;
            i_FDB0 = p->lam_state_2;
        }

        if (b_FDAE_3 && scratch_bit5 &&
            (uint8)(p->sum_p_jump - p->ctr_lam_afl_afr) >= c_lam_p_sum_diag
#if SW_GEN >= 430064
            && vb_adc_raw > c_obd_vb_min
#endif
        ) {
            if (c_vls_dif_max_min_diag > sub_u16_sat(p->m_40C90.b.hi, p->m_40C92.b.hi)) {
                fmon_fault_type = 1;
                if (b_FD40_5) {
                    FLT_REPORT(FLT_019, c_6D08E + 22 * FLT_019, flt_o2_up_b2_diag)
                    goto do_5bccc;
                }
                if (!flag_igk_on)
                    goto clr_err;
                fmon_report(FMON_REC(FLT_017), c_6D08E + 22 * FLT_017);
                flt_o2_up_b1_diag = fmon_fault_active;
                if (FMON(FLT_017).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_017);
                goto do_5bccc;
            }
            p->ctr_lam_afl_afr = p->sum_p_jump - c_lam_p_sum_diag;
            if (b_FD40_5) {
                FLT_REPORT(FLT_019, c_6D08E + 22 * FLT_019, flt_o2_up_b2_diag)
            } else {
                FLT_REPORT(FLT_017, c_6D08E + 22 * FLT_017, flt_o2_up_b1_diag)
            }
            goto skip_5bccc;
        clr_err:
            fmon_fault_type = 0;
        do_5bccc:
            f_5BCCC(p);
            scratch_bit5 = 0;
            scratch_bit4 = 1;
            p->ctr_lam_afl_afr = p->sum_p_jump;
        skip_5bccc:;
        }

        if (!b_FD40_5 && lam_dly_active) {
                if (flt_o2_dn_bank1 || flt_o2_dn_bank1 || b_FDC2_1 || b_FDC0_15 || b_FDC2_3) {
                    p->t_dly_p = p->t_dly_i.s = p->t_dly_ad = 0;
                    lam_dly_active = 0;
                    lam_diag_step_rdy = 0;
                }
                if (flt_o2_heat_up_b1 || b_FDB4_9 || flt_o2_up_bank1 || flt_o2_up_b1_diag || flt_o2_up_b1_stuck ||
                    b_FDBC_14 || flt_o2_heat_dn_b1 || b_FDB6_0 || b_FDB4_15 || b_FDB4_14 ||
                    !b_FDAE_6 || p->cat_diag >= c_cat_diag_max_dly || (FMON(FLT_035).st & FMON_ST_CYCLED) ||
                    p->r_ls_down.w >= c_r_ls_down_dly_max || lv_err_vls_down_act_chk_1 || (teg_dew_energy_b1 >> 8) <= (uint16)c_temp_min_cat_dly) {
                    lam_dly_active = 0;
                    lam_diag_step_rdy = 0;
                }
        } else if (lam_dly_active) {
                if (flt_o2_dn_bank2 || flt_o2_dn_bank2 || b_FDC2_2 || b_FDC2_0 || b_FDC2_4) {
                    p->t_dly_p = p->t_dly_i.s = p->t_dly_ad = 0;
                    lam_dly_active = 0;
                    lam_diag_step_rdy = 0;
                }
            if (flt_o2_heat_up_b2 || b_FDB4_11 || flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck ||
                b_FDBC_15 || flt_o2_heat_dn_b2 || b_FDB6_10 || b_FDB6_9 || b_FDB6_8 ||
                !b_FDAE_6 || p->cat_diag >= c_cat_diag_max_dly || (FMON(FLT_044).st & FMON_ST_CYCLED) ||
                p->r_ls_down.w >= c_r_ls_down_dly_max || lv_err_vls_down_act_chk_2 || (teg_dew_energy_b2 >> 8) <= (uint16)c_temp_min_cat_dly) {
                lam_dly_active = 0;
                lam_diag_step_rdy = 0;
            }
        }

        if (b_FDAE_3 && !b_FDB0_4 && !scratch_bit1)
            p->maf_int_dly = add_u16_sat(p->maf_int_dly, maf_kgh >> 2);
        else
            p->maf_int_dly = 0;

        if (lam_dly_active) {
            if (b_FDAE_3 && !scratch_bit1 && !b_FDAE_14 && !b_FDB0_4) {
                tab_axis_x_u8(ldpm_n_32_21, n_32);
                if (tab_curve_u16(ip_maf_lam_dly_i_max__n) > maf &&
                    tab_curve_u16(ip_maf_lam_dly_i_min__n) < maf &&
                    lam_mv_dif_cp > c_lam_mv_dif_cp_dly) {
                    if (n_dly_stable && maf_dly_stable && (p->cat_diag_sf & 0x1000) == 0x1000) {
                        if (p->maf_int_dly_p_i > c_maf_int_lam_dly_i) {
                            if (c_pvs_grd_sum_dly_max > c_pvs_grd_sum_dly_min) {
                                if (p->pvs_grd_sum_dly > c_pvs_grd_sum_dly_max)
                                    lam_diag_step_rdy = 0;
                                else if (p->pvs_grd_sum_dly <= c_pvs_grd_sum_dly_min)
                                    lam_diag_step_rdy = 1;
                            } else {
                                lam_diag_step_rdy = 1;
                            }
                            p->pvs_grd_sum_dly = add_u16_sat(p->pvs_grd_sum_dly, pvs_grd_hi);
                            if (p->pvs_grd_sum_dly > 0) {
                                if (++p->m_40D11 > c_pvs_grd_dec_dly_sum) {
                                    p->m_40D11 = 0;
                                    p->pvs_grd_sum_dly = sub_u16_sat(p->pvs_grd_sum_dly, c_pvs_grd_dec_dly);
                                }
                            }
                        } else {
                            lam_diag_step_rdy = 0;
                        }
                    } else {
                        lam_diag_step_rdy = 0;
                        p->pvs_grd_sum_dly = 0;
                        p->maf_int_dly_p_i = 0;
                    }
                } else {
                    lam_diag_step_rdy = 0;
                    p->pvs_grd_sum_dly = 0;
                }

                if (b_FDB0_5) {
                    if (p->maf_int_dly > c_maf_int_min_dly_puc) {
                        b_FDB0_5 = 0;
                        p->maf_int_dly = 0xFFFF;
                    } else {
                        lam_diag_step_rdy = 0;
                    }
                } else {
                    if (p->maf_int_dly > c_maf_int_min_dly) {
                        lam_dly_active = 1;
                    } else {
                        lam_dly_active = 0;
                        lam_diag_step_rdy = 0;
                    }
                }
            } else {
                lam_dly_active = 0;
                lam_diag_step_rdy = 0;
            }
        }

        if (!lam_dly_active)
            p->vls_down_dly_filtered.w = (uint16)p->vls_down << 8;
        if (!b_FDAE_8 && (uint8)(p->sum_p_jump - p->sum_p_ls_diag) >= 2)
            b_FDAE_8 = 1;

        p->lam_state_1 = i_FDAE;
        p->lam_state_2 = i_FDB0;
    }
}


#undef lam_dly_active

/* lam_cat_monitor_fsm (037 f37_1EBCA): rear O2 / catalyst monitor state machine on current bank (v_40C68). */
#if SW_GEN >= 430055
#define F1E3B0_ADD_U32_SAT add_u32_sat
#define F1E3B0_MUL_U16_SAT mul_u16_sat
#else
extern uint32 add_u32_sat_v37(uint32 a, uint32 b);
#define F1E3B0_ADD_U32_SAT add_u32_sat_v37
#define F1E3B0_MUL_U16_SAT f37_2DDA0
#endif
extern uint16 f_51B12(sint16 a);
extern void lam_cat_osc_ratio_eval(void);
extern void lam_cat_osc_thresh_calc(void);

extern const uint8 c_vls_lam_afr; /* 430069: 0x70DB4 */
extern const uint16 c_sum_min_cat_diag; /* 430069: 0x70836 */
extern const uint16 c_cat_max_diag; /* 430069: 0x700D4 */
extern uint8 v_410DA;
extern uint16 v_40508, v_40530;

#define F1E3B0_NMASK(n) ((uint16)~(1u << ((n) & 0x0F)))

/* Catalyst efficiency monitor state machine. */
void lam_cat_monitor_fsm(void) /* 430069: 0x1E3B0 */
{
    struct bank_b *p = v_40C68;

    if (b_FDB0_2) {
        if (!lam_cat_mon_active) {
            p->vls_cat_o2_sum_long = F1E3B0_ADD_U32_SAT(p->vls_cat_o2_sum_long, (uint32)absdiff_u16(p->lam.w, p->lam_mv) * maf_kgh);
            if (p == bkb_40C6A) {
                f_50060(ldpm_vls_down_1, p->vls_down);
                p->o2_cat = tab_curve_u8(ip_o2_cat_1__vls_down_1);
            } else {
                f_50060(ldpm_vls_down_1, p->vls_down);
                p->o2_cat = tab_curve_u8(ip_o2_cat_2__vls_down_2);
            }
        }
        switch (p->cycnr_cat_diag) {
        case 0:
            p->t_vls_cyc_afr = 0;
            p->t_vls_cyc_afl = 0;
            p->vls_cat_o2_sum_long = 0;
            p->o2_cat_dif_sum = 0;
            p->o2_cat_sum = 0;
            b_FDB0_11 = 0;
            p->m_40D6F = 0;
            if (!b_FDB0_8) {
                if (p->vls_up > c_vls_lam_afr) {
                    p->t_vls_cyc_afr = p->t_vls_cyc_afr + 1;
                    p->cycnr_cat_diag = 2;
                }
            } else {
                if (p->vls_up < c_vls_lam_afl) {
                    p->cycnr_cat_diag = 1;
                    p->t_vls_cyc_afl = p->t_vls_cyc_afl + 1;
                }
            }
            break;
        case 1:
            if (p->vls_up > c_vls_lam_afr) {
                p->cycnr_cat_diag = 4;
                p->t_vls_cyc_afr = p->t_vls_cyc_afr + 1;
                if (p->m_40D46 < 0)
                    p->m_40CB6 = f_51B12(p->m_40D46);
                else
                    p->m_40CB6 = 0;
            } else {
                p->t_vls_cyc_afl = p->t_vls_cyc_afl + 1;
            }
            break;
        case 2:
            if (p->vls_up < c_vls_lam_afl) {
                p->cycnr_cat_diag = 3;
                p->t_vls_cyc_afl = p->t_vls_cyc_afl + 1;
                if (p->m_40D46 > 0)
                    p->m_40CB4 = p->m_40D46;
                else
                    p->m_40CB4 = 0;
            } else {
                p->t_vls_cyc_afr = p->t_vls_cyc_afr + 1;
            }
            break;
        case 4:
            if (p->vls_up < c_vls_lam_afl) {
                if (p->m_40D46 > 0)
                    p->m_40CB4 = p->m_40D46;
                else
                    p->m_40CB4 = 0;
                if (!b_FDB0_10)
                    lam_cat_osc_ratio_eval();
                if (!lam_cat_mon_active)
                    lam_cat_osc_thresh_calc();
                p->t_vls_cyc_afr = 0;
                p->t_vls_cyc_afl = 0;
                p->cycnr_cat_diag = 1;
                p->t_vls_cyc_afl = p->t_vls_cyc_afl + 1;
            } else {
                p->t_vls_cyc_afr = p->t_vls_cyc_afr + 1;
            }
            break;
        case 3:
            if (p->vls_up > c_vls_lam_afr) {
                if (p->m_40D46 < 0)
                    p->m_40CB6 = f_51B12(p->m_40D46);
                else
                    p->m_40CB6 = 0;
                if (!b_FDB0_10)
                    lam_cat_osc_ratio_eval();
                if (!lam_cat_mon_active)
                    lam_cat_osc_thresh_calc();
                p->t_vls_cyc_afr = 0;
                p->t_vls_cyc_afl = 0;
                p->cycnr_cat_diag = 2;
                p->t_vls_cyc_afr = p->t_vls_cyc_afr + 1;
            } else {
                p->t_vls_cyc_afl = p->t_vls_cyc_afl + 1;
            }
            break;
        default:
            p->cycnr_cat_diag = 0;
        }

        if (!b_FDB0_11 && p->o2_cat_mv > 0) {
            switch (p->m_40D6F) {
            case 0:
                if (p->o2_cat > p->o2_cat_mv)
                    p->m_40D6F = 1;
                else if (p->o2_cat < p->o2_cat_mv)
                    p->m_40D6F = 2;
                else
                    b_FDB0_11 = 1;
                break;
            case 1:
                if (p->o2_cat <= p->o2_cat_mv)
                    b_FDB0_11 = 1;
                break;
            case 2:
                if (p->o2_cat >= p->o2_cat_mv)
                    b_FDB0_11 = 1;
                break;
            default:
                p->m_40D6F = 0;
            }
        }

        p->o2_cat_dif_sum = add_u16_sat(p->o2_cat_dif_sum,
            div_u32_u16_sat((uint32)F1E3B0_MUL_U16_SAT(absdiff_s16(p->o2_cat, p->o2_cat_mv), maf_kgh), 0x0050));
        p->o2_cat_sum = add_u16_sat(p->o2_cat_sum, p->o2_cat);
    } else {
        p->cycnr_cat_diag = 0;
    }

    if (b_FDB0_8) {
        if (p->vls_up < c_vls_lam_afl)
            b_FDB0_8 = 0;
    } else {
        if (p->vls_up > c_vls_lam_afr)
            b_FDB0_8 = 1;
    }

    if (p->sum_cat_diag > c_sum_min_cat_diag && !lam_cat_mon_active) {
        lam_cat_mon_active = 1;
        tab_axis_x_u16(ldp_cat_diag__fac_cat_diag, p->cat_diag);
        p->fac_cat_dly = tab_curve_u16(ip_fac_cat_dly__cat_diag);
        b_FDAE_3 = 0;
        if (p->cat_diag > c_cat_max_diag) {
            fmon_fault_type = 1;
        } else if (p == bkb_40C6A) {
            v_4110E &= F1E3B0_NMASK(FLT_028);
        } else {
            v_41110 &= F1E3B0_NMASK(FLT_038);
        }
        if (p == bkb_40C6A) {
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_028), c_6D08E + 22 * FLT_028);
                b_FDB4_12 = fmon_fault_active;
                if (FMON(FLT_028).st & FMON_ST_TESTED)
                    v_410E2 &= F1E3B0_NMASK(FLT_028);
            } else {
                fmon_fault_type = 0;
            }
            v_410DA++;
            v_40508 = p->cat_diag;
            v_4050A = c_cat_max_diag;
        } else {
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_038), c_6D08E + 22 * FLT_038);
                b_FDB6_6 = fmon_fault_active;
                if (FMON(FLT_038).st & FMON_ST_TESTED)
                    v_410E4 &= F1E3B0_NMASK(FLT_038);
            } else {
                fmon_fault_type = 0;
            }
            v_410DB++;
            v_40530 = p->cat_diag;
            v_40532 = c_cat_max_diag;
        }
    }
}

/* lam_cat_monitor_step (037 f37_1E5B4): rear O2 / catalyst monitor enable & readiness conditions on current bank (v_40C68). */
extern void vanos_vls_diag_dispatch(void);

extern const uint16 c_lam_mv_crlc_cat; /* 430069: 0x70706 */
extern const uint16 c_lam_mv_dyw_cat; /* 430069: 0x70716 */
extern const uint16 c_maf_crlc_cat; /* 430069: 0x70728 */
extern const uint16 c_maf_dyw_cat; /* 430069: 0x70730 */
extern const uint16 c_maf_int_min_cat; /* 430069: 0x70746 */
extern const uint16 c_n_crlc_cat; /* 430069: 0x70790 */
extern const uint16 c_n_dyw_cat; /* 430069: 0x707A0 */
extern const uint16 c_pvs_grd_sum_max; /* 430069: 0x70804 */
extern const uint16 c_pvs_grd_sum_min; /* 430069: 0x70806 */
extern const uint16 c_sum_cycnr_min_diag; /* 430069: 0x70834 */
extern const uint8 c_pvs_grd_dec; /* 430069: 0x70C40 */
extern const uint8 c_pvs_grd_dec_sum; /* 430069: 0x70C43 */
extern uint32 x_u32_E1C0, x_u32_E1C4;
extern uint16 maf_mmv_cat; /* 430069: 0xE1C2 */
extern uint16 n_mmv_cat; /* 430069: 0xE1C6 */
extern uint16 x_E1C0, x_E1C4;
extern uint16 v_410F8, v_410FA;

/* Top-level catalyst monitor window check and FSM dispatch. */
void lam_cat_monitor_step(void) /* 430069: 0x1DD90 */
{
    uint16 lo, hi;
    struct bank_b *p;

    p = v_40C68;
    i_FDAE = x_E1BE;
    i_FDB0 = p->cat_diag_sf;

    if (flt_tps_plaus || flt_crank_sensor || flt_crank_cam_sync || b_FDB2_3 ||
        flt_tco_plaus || flt_maf_sensor || flag_vs_valid ||
        b_FDBA_3 || b_FDBA_4 || b_FDBA_5 || b_FDBA_6 || b_FDBA_7 || b_FDBA_8 ||
        b_FDC2_13 || b_FDC2_15 || flt_sa_valve_stage || flt_sa_flow_diag ||
        flt_knock_cyl1 || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6)
        scratch_bit2 = 1;

    if (p == bkb_40C6A) {
        if (!(scratch_bit2 || flt_o2_up_bank1 || flt_o2_up_b1_diag || flt_o2_up_b1_stuck ||
              b_FDB6_0 || flt_o2_heat_up_b1 || b_FDB4_5 || b_FDBC_14)) {
            if (flt_o2_dn_bank1 || flt_o2_heat_dn_b1 || b_FDB4_9 || lv_err_vls_down_act_chk_1 ||
                b_FDB4_14 || b_FDB4_15 || b_FDC2_1 || b_FDC0_15 || b_FDC2_3) {
                if (!lam_cat_mon_active) {
                    lam_cat_mon_active = 1;
                    b_FDAE_3 = 0;
                    v_410F8 &= LAM_W410F8_KEEP_1;
                }
            }
        } else {
            if (!lam_cat_mon_active) {
                lam_cat_mon_active = 1;
                b_FDAE_3 = 0;
                v_410F8 &= LAM_W410F8_KEEP_1;
            }
            if (!lam_diag_step_rdy) {
                lam_diag_step_rdy = 1;
                v_410F8 &= LAM_W410F8_KEEP_2;
            }
            if (!b_FDB0_10) {
                b_FDB0_10 = 1;
                v_410F8 &= LAM_W410F8_KEEP_3;
            }
        }
    } else {
        if (!(scratch_bit2 || flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck ||
              b_FDB6_10 || flt_o2_heat_up_b2 || b_FDB4_7 || b_FDBC_15)) {
            if (flt_o2_dn_bank2 || flt_o2_heat_dn_b2 || b_FDB4_11 || lv_err_vls_down_act_chk_2 ||
                b_FDB6_8 || b_FDB6_9 || b_FDC2_2 || b_FDC2_0 || b_FDC2_4) {
                if (!lam_cat_mon_active) {
                    lam_cat_mon_active = 1;
                    b_FDAE_3 = 0;
                    v_410FA &= LAM_W410FA_KEEP_1;
                }
            }
        } else {
            if (!lam_cat_mon_active) {
                lam_cat_mon_active = 1;
                b_FDAE_3 = 0;
                v_410FA &= LAM_W410FA_KEEP_1;
            }
            if (!lam_diag_step_rdy) {
                lam_diag_step_rdy = 1;
                v_410FA &= LAM_W410FA_KEEP_2;
            }
            if (!b_FDB0_10) {
                b_FDB0_10 = 1;
                v_410FA &= LAM_W410FA_KEEP_3;
            }
        }
    }

    if (p == bkb_40C6A) {
        x_u32_E1C4 = lerp_u16_q16(x_u32_E1C4, n_engine, c_n_crlc_cat);
        if (absdiff_u16(n_engine, n_mmv_cat) < c_n_dyw_cat)
            scratch_bit0 = 1;
        else {
            scratch_bit0 = 0;
            n_mmv_cat = n_engine;
            x_E1C4 = 0x8000;
        }

        x_u32_E1C0 = lerp_u16_q16(x_u32_E1C0, maf, c_maf_crlc_cat);
        if (absdiff_u16(maf, maf_mmv_cat) < c_maf_dyw_cat)
            scratch_bit1 = 1;
        else {
            scratch_bit1 = 0;
            ((uint16 *)&x_u32_E1C0)[1] = maf_vol_u16;
            x_E1C0 = 0x8000;
        }
    }

    p->lam_mv_cat_filter.l = lerp_u16_q16(p->lam_mv_cat_filter.l, p->lam_mv, c_lam_mv_crlc_cat);
    if (absdiff_u16(p->lam_mv, p->lam_mv_cat_filter.w.hi) < c_lam_mv_dyw_cat)
        b_FDB0_0 = 1;
    else {
        b_FDB0_0 = 0;
        p->lam_mv_cat_filter.w.hi = p->lam_mv;
        p->lam_mv_cat_filter.w.lo = 0x8000;
    }

    b_FDAE_3 = 1;
    if (scratch_bit0 && scratch_bit1 && b_FDB0_0) {
        if (p->maf_int_cat > c_maf_int_min_cat) {
            if (c_pvs_grd_sum_max > c_pvs_grd_sum_min) {
                if (p->pvs_grd_sum > c_pvs_grd_sum_max)
                    b_FDB0_1 = 0;
                else if (p->pvs_grd_sum <= c_pvs_grd_sum_min)
                    b_FDB0_1 = 1;
            } else
                b_FDB0_1 = 1;

            p->pvs_grd_sum = add_u16_sat(p->pvs_grd_sum, pvs_grd_hi);
            if (p->pvs_grd_sum > 0) {
                if (++p->pvs_grd_dec_ctl > c_pvs_grd_dec_sum) {
                    p->pvs_grd_dec_ctl = 0;
                    p->pvs_grd_sum = sub_u16_sat(p->pvs_grd_sum, c_pvs_grd_dec);
                }
            }
        } else
            b_FDB0_1 = 0;
    } else {
        b_FDB0_1 = 0;
        p->pvs_grd_sum = 0;
        p->maf_int_cat = 0;
    }

    if ((p->lam_state_1 & 5) == 1 && b_FDB0_1 && p->cat_diag_err == 0 && !b_FDB0_4 &&
        p->maf_int_dly > c_maf_int_min_dly_puc && p->pvs_grd_sum < c_pvs_grd_sum_max
#if SW_GEN >= 430064
        && vb > c_obd_vb_min
#endif
       ) {
        f_50060(ldpm_n_32_29, n_32);
        lo = tab_curve_u16(ip_maf_lam_cat_min__n);
        hi = tab_curve_u16(ip_maf_lam_cat_max__n);
        if (hi > maf && lo < maf)
            b_FDB0_2 = 1;
        else
            b_FDB0_2 = 0;
    } else
        b_FDB0_2 = 0;

    if (!lam_cat_mon_active || !b_FDB0_10)
        lam_cat_monitor_fsm();

    if (!lam_diag_step_rdy && (p->sum_cycnr_afl <= c_sum_cycnr_min_diag || p->sum_cycnr_afr <= c_sum_cycnr_min_diag))
        vanos_vls_diag_dispatch();

    i_FDA6 = state_ldc_lam;
    if (p == bkb_40C6A)
        b_FDA6_0 = b_FDB0_1;
    else
        b_FDA6_1 = b_FDB0_1;
    state_ldc_lam = (uint8)i_FDA6;
    p->cat_diag_sf = i_FDB0;
    x_E1BE = i_FDAE;
}

/* lam_cat_osc_ratio_eval (037 f37_1F43E): pre-cat O2 sensor response-time / switching asymmetry diagnostic on current bank (v_40C68). */
extern uint16 muldiv_u32_norm(uint16 a, uint16 b, uint32 c);
extern const uint16 c_sum_cyc_min_diag; /* 430069: 0x70832 */
extern const uint16 c_fac_vls_dly_frq_afl; /* 430069: 0x70694 */
extern const uint16 c_fac_vls_dly_frq_afr; /* 430069: 0x70696 */
extern const uint16 c_fac_vls_frq_2; /* 430069: 0x70698 */
extern const uint16 c_vls_cyc_afl_ratio_mv_max; /* 430069: 0x70A02 */
extern const uint16 c_vls_cyc_afr_ratio_mv_max; /* 430069: 0x70A04 */
extern const uint8 c_vls_max_cycnr_afr; /* 430069: 0x70DB6 */
extern uint16 v_40588, v_4058A, v_40596, v_40598;

/* Evaluate post-cat O2 oscillation ratio and report catalyst fault. */
void lam_cat_osc_ratio_eval(void) /* 430069: 0x1EC24 */
{
    struct bank_b *p;

    p = v_40C68;
    if (p->sum_cyc < c_sum_cyc_min_diag) {
        p->t_vls_cyc_afl_sum = add_u16_sat(p->t_vls_cyc_afl_sum, p->t_vls_cyc_afl);
        p->t_vls_cyc_afr_sum = add_u16_sat(p->t_vls_cyc_afr_sum, p->t_vls_cyc_afr);
        tab_axis_x_u8(ldpm_n_32_1, n_32);
        tab_axis_y_u16(ldpm_maf_13, maf);
        p->t_vls_cyc_afl_max_sum = add_u16_sat(
            add_u16_sat(tab_map_u8(ip_t_vls_cyc_afl_max__n__maf), mul_u16_q15_sat(p->m_40CB6, c_fac_vls_dly_frq_afl) >> 8),
            p->t_vls_cyc_afl_max_sum);
        p->t_vls_cyc_afr_max_sum = add_u16_sat(
            add_u16_sat(tab_map_u8(ip_t_vls_cyc_afr_max__n__maf), mul_u16_q15_sat(p->m_40CB4, c_fac_vls_dly_frq_afr) >> 8),
            p->t_vls_cyc_afr_max_sum);
        p->m_40CB4 = 0;
        p->m_40CB6 = 0;
        p->vls_cyc_afr_ratio_mv = muldiv_u32_norm(p->t_vls_cyc_afr_sum, 0xFFFF, (uint32)p->t_vls_cyc_afr_max_sum << 8);
        p->vls_cyc_afl_ratio_mv = muldiv_u32_norm(p->t_vls_cyc_afl_sum, 0xFFFF, (uint32)p->t_vls_cyc_afl_max_sum << 8);
        p->sum_cyc++;
    } else {
        b_FDB0_10 = 1;
        if (p == bkb_40C6A + 1) {
            p->vls_cyc_afl_ratio_mv = mul_u16_q15_sat(p->vls_cyc_afl_ratio_mv, c_fac_vls_frq_2);
            p->vls_cyc_afr_ratio_mv = mul_u16_q15_sat(p->vls_cyc_afr_ratio_mv, c_fac_vls_frq_2);
        }
        if (p->vls_cyc_afl_ratio_mv <= c_vls_cyc_afl_ratio_mv_max) {
            if (p->vls_cyc_afr_ratio_mv <= c_vls_cyc_afr_ratio_mv_max) {
                if (p == bkb_40C6A)
                    v_4110E &= F1E3B0_NMASK(FLT_031);
                else
                    v_41110 &= F1E3B0_NMASK(FLT_041);
            } else {
                fmon_fault_type = 2;
            }
        } else if (p->vls_cyc_afr_ratio_mv <= c_vls_cyc_afr_ratio_mv_max) {
            fmon_fault_type = 1;
        } else {
            fmon_fault_type = 4;
        }
        if (p == bkb_40C6A) {
            vls_cyc_ratio_mv_1 = add_u16_sat(BANK_B(0).vls_cyc_afl_ratio_mv >> 1, BANK_B(0).vls_cyc_afr_ratio_mv >> 1);
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_031), c_6D08E + 22 * FLT_031);
                b_FDB4_15 = fmon_fault_active;
                if (FMON(FLT_031).st & FMON_ST_TESTED)
                    v_410E2 &= F1E3B0_NMASK(FLT_031);
            } else {
                fmon_fault_type = 0;
            }
            v_40588 = mul_u16_shr8_sat(p->vls_cyc_afr_ratio_mv, c_vls_max_cycnr_afr);
            v_4058A = mul_u16_shr8_sat(c_vls_cyc_afr_ratio_mv_max, c_vls_max_cycnr_afr);
            w_4050C = p->vls_cyc_afl_ratio_mv;
            w_4050E = p->vls_cyc_afr_ratio_mv;
            w_40514 = c_vls_cyc_afl_ratio_mv_max;
            w_40516 = c_vls_cyc_afr_ratio_mv_max;
        } else {
            vls_cyc_ratio_mv_2 = add_u16_sat(BANK_B(1).vls_cyc_afl_ratio_mv >> 1, BANK_B(1).vls_cyc_afr_ratio_mv >> 1);
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_041), c_6D08E + 22 * FLT_041);
                b_FDB6_9 = fmon_fault_active;
                if (FMON(FLT_041).st & FMON_ST_TESTED)
                    v_410E4 &= F1E3B0_NMASK(FLT_041);
            } else {
                fmon_fault_type = 0;
            }
            v_40596 = mul_u16_shr8_sat(p->vls_cyc_afr_ratio_mv, c_vls_max_cycnr_afr);
            v_40598 = mul_u16_shr8_sat(c_vls_cyc_afr_ratio_mv_max, c_vls_max_cycnr_afr);
            w_40536 = p->vls_cyc_afr_ratio_mv;
            w_40534 = p->vls_cyc_afl_ratio_mv;
            w_4053E = c_vls_cyc_afr_ratio_mv_max;
            w_4053C = c_vls_cyc_afl_ratio_mv_max;
        }
    }
}

/* lam_cat_osc_thresh_calc (037 f37_1F6D8): per-cycle ratio diagnostic on current bank (v_40C68). */
extern const uint8 c_o2_cat_mv_dif_max; /* 430069: 0x70C34 */
extern const uint8 c_o2_cat_mv_max; /* 430069: 0x70C35 */
extern const uint8 c_o2_cat_mv_min; /* 430069: 0x70C36 */
extern uint16 tab_map_u16_idx(uint32 p);

/* Compute catalyst monitor oscillation threshold from load/temp maps. */
void lam_cat_osc_thresh_calc(void) /* 430069: 0x1EEBE */
{
    uint16 m;
    struct bank_b *p;

    p = v_40C68;
    p->o2_cat_mv_old = p->o2_cat_mv;
    if (p->t_vls_cyc_afr != 0 || p->t_vls_cyc_afl != 0) {
        p->o2_cat_mv = div_u32_u16_sat((uint32)p->o2_cat_sum, add_u16_sat(p->t_vls_cyc_afr, p->t_vls_cyc_afl));
    } else {
        p->o2_cat_mv = 0xFF;
    }
    if (b_FDB0_11 && p->o2_cat_mv < c_o2_cat_mv_max && p->o2_cat_mv > c_o2_cat_mv_min &&
        absdiff_s16(p->o2_cat_mv, p->o2_cat_mv_old) < c_o2_cat_mv_dif_max) {
        tab_axis_x_u8_idx(ldp_n__o2_int_max_at, n_32);
        tab_axis_y_u8_idx(ldp_maf__o2_int_max_at, maf_high_byte);
        if (cfg_trans_auto)
            m = tab_map_u16_idx(id_o2_int_max_at__n__maf);
        else
            m = tab_map_u16_idx(id_o2_int_max_mt__n__maf);
        tab_axis_x_u16(ldp_vls_cat_o2_sum__o2_cat_int_m, ((union w32w *)&p->vls_cat_o2_sum_long)->w.hi);
        p->o2_cat_quo = div_frac_u16_sat(p->o2_cat_dif_sum, m);
        p->o2_cat_quo = div_u32_u16_sat((uint32)p->o2_cat_quo, tab_curve_u8(ip_o2_cat_int_max__vls_cat_o2_su));
        if (p->o2_cat_quo > 0x0200)
            p->o2_cat_quo = 0x0200;
        if (p->o2_cat_mv_old > 0)
            p->sum_cat_diag++;
        p->o2_cat_quo_sum = add_u16_sat(p->o2_cat_quo_sum, p->o2_cat_quo);
        if (p->sum_cat_diag != 0)
            p->cat_diag = p->o2_cat_quo_sum / p->sum_cat_diag;
        else
            p->cat_diag = 0xFF;
    }
    p->o2_cat_dif_sum = 0;
    p->o2_cat_sum = 0;
    p->vls_cat_o2_sum_long = 0;
    b_FDB0_11 = 0;
    p->m_40D6F = 0;
}

extern const uint8 c_vb_ref_dew; /* 430069: 0x70D93 */
extern volatile uint16 x_vol_u16_E37C;
/* lsh_duty_calc (037 f37_3D2A8): compute battery-voltage-scaled O2 heater duty cycle for slot y_40402
   (upstream < 2 vs downstream >= 2), using (c_vb_ref_dew / vb_adc_raw)^2 * curve(teg_dew_temp_est + 0x80), clamped to 0xFF. */
uint8 lsh_duty_calc(void) /* 430069: 0x3B020; name inferred */
{
	x_vol_u16_E378 = div_u32_u16_sat((uint32)c_vb_ref_dew << 8, vb_adc_raw);
	if (y_40402 < 2) {
		tab_axis_x_u8(ldp_tam_dew_up__t_on_dew_up, (uint8)(teg_dew_temp_est + 0x80));
		x_vol_u16_E37C = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)x_vol_u16_E378, x_vol_u16_E378),
			tab_curve_u8(ip_t_on_dew_up__tam_dew)) >> 16);
	} else {
		tab_axis_x_u8(ldp_tam_dew_down__t_on_dew_down, (uint8)(teg_dew_temp_est + 0x80));
		x_vol_u16_E37C = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)x_vol_u16_E378, x_vol_u16_E378),
			tab_curve_u8(ip_t_on_dew_down__tam_dew)) >> 16);
	}
	if (x_vol_u16_E37C < 0x00FF)
		return (uint8)x_vol_u16_E37C;
	return 0xFF;
}

#if SW_GEN >= 430064
/* lsh_duty_vb_scale (430069 only): battery-voltage-scale a given O2 heater duty cycle a by (c_vb_ref_dew / vb_adc_raw)^2, clamped to 0xFF. */
uint8 lsh_duty_vb_scale(uint8 a) /* 430069: 0x3B45C; name inferred */
{
	uint16 r, t;
	r = div_u32_u16_sat((uint32)c_vb_ref_dew << 8, vb_adc_raw);
	t = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)r, r), a) >> 16);
	if (t < 0x00FF)
		return (uint8)t;
	return 0xFF;
}
#endif

extern const uint8 c_lam_fac_i_1; /* 430069: 0x70BB6 */
extern const uint8 c_lam_fac_i_2; /* 430069: 0x70BB7 */
extern const uint8 c_lam_fac_p; /* 430069: 0x70BB8 */
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern const uint8 c_vls_afl_down_ready; /* 430069: 0x70D96 */
extern const uint8 c_vls_afl_up_ready; /* 430069: 0x70D99 */
extern const uint8 c_vls_afr_down_ready; /* 430069: 0x70D9A */
extern const uint8 c_vls_afr_up_ready; /* 430069: 0x70D9D */
extern const uint8 c_vls_crlc; /* 430069: 0x70DA3 */
extern const uint8 c_vls_mmv_hys; /* 430069: 0x70DBD */

/* lam_up_o2_ready_env (037 f37_428C8): per-bank upstream O2 sensor readiness and min/max envelope
   tracking (m_40C90/m_40C92 filtered via lerp_u16, bounds vls_tol_up/vls_bol_up). */
uint16 lam_up_o2_ready_env(struct bank_b *p) /* 430069: 0x5BD0C; name inferred */
{
#if SW_GEN >= 430064
	uint8 skip;
#endif
	uint8 ret = 0;
	uint8 x = p->vls_up;
#if SW_GEN >= 430064
	if (p == bkb_40C6A)
		skip = b_FD3C_14;
	else
		skip = b_FD3C_15;
	if (skip == 0) {
#endif
		if (!scratch_bit5 && b_FD40_14 && (x > c_vls_afr_up_ready || x < c_vls_afl_up_ready))
			i_FDAE |= 0x0220;
		if (scratch_bit5 && (x < p->vls_tol_up || x > p->vls_bol_up) && b_FDAE_3) {
			if (x < p->vls_tol_up) {
				p->m_40C92.w = lerp_u16(p->m_40C92.w, (uint16)x << 8, (uint16)c_vls_crlc << 6);
				p->vls_tol_up = add_u8_sat(p->m_40C92.b.hi, c_vls_mmv_hys);
			} else {
				p->m_40C90.w = lerp_u16(p->m_40C90.w, (uint16)x << 8, (uint16)c_vls_crlc << 6);
				p->vls_bol_up = sub_u8_sat(p->m_40C90.b.hi, c_vls_mmv_hys);
			}
			if (p->vls_tol_up >= p->vls_bol_up) {
				p->vls_bol_up = ((uint16)p->m_40C90.b.hi + (uint16)p->m_40C92.b.hi) >> 1;
				p->vls_tol_up = p->vls_bol_up;
			}
			ret = 1;
		}
#if SW_GEN >= 430064
	} else {
		i_FDAE |= 0x0220;
	}
#endif
	return ret;
}

/* lam_dn_o2_ready_chk (037 f37_42998): per-bank downstream O2 sensor readiness check (sets b_FDAE_6). */
void lam_dn_o2_ready_chk(struct bank_b *p) /* 430069: 0x5BE12; name inferred */
{
#if SW_GEN >= 430064
	uint8 skip;
	if (p == bkb_40C6A)
		skip = b_FD3E_0;
	else
		skip = b_FD3E_1;
	if (skip == 0) {
#endif
		if (!b_FDAE_6 && b_FD40_13 && (p->vls_down > c_vls_afr_down_ready || p->vls_down < c_vls_afl_down_ready))
			b_FDAE_6 = 1;
#if SW_GEN >= 430064
	} else {
		b_FDAE_6 = 1;
	}
#endif
}

void lam_ctrl_map_a(struct bank_b *p) /* 430069: 0x5BE52; name inferred */
{
	uint16 t;
	tab_axis_x_u16(ldpm_n_20, n_engine);
	tab_axis_y_u8(ldpm_maf_20, maf_hi8);
	if (b_FDAE_10) {
		if (b_FDAE_11) {
			b_FDAE_15 = 0;
			if (b_FD40_5)
				t = (uint16)tab_map_u8(ip_lam_i_is_2__n__maf) * c_lam_fac_i_2;
			else
				t = (uint16)tab_map_u8(ip_lam_i_is_1__n__maf) * c_lam_fac_i_1;
			if (lv_lam_slow && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			p->lam_i = t;
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
		} else {
			b_FDAE_15 = 1;
			p->sum_p_jump++;
			t = (uint16)tab_map_u8(ip_lam_neg_p_is__n__maf) * c_lam_fac_p;
			if (lv_lam_slow && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
			b_FDAE_11 = 1;
		}
	} else if (!b_FDAE_11) {
		b_FDAE_15 = 0;
		if (b_FD40_5)
			t = (uint16)tab_map_u8(ip_lam_i_is_2__n__maf) * c_lam_fac_i_2;
		else
			t = (uint16)tab_map_u8(ip_lam_i_is_1__n__maf) * c_lam_fac_i_1;
		if (lv_lam_slow && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		p->lam_i = t;
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
	} else {
		b_FDAE_15 = 1;
		p->sum_p_jump++;
		t = (uint16)tab_map_u8(ip_lam_pos_p_is__n__maf) * c_lam_fac_p;
		if (lv_lam_slow && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
		b_FDAE_11 = 0;
	}
}

void lam_ctrl_map_b(struct bank_b *p) /* 430069: 0x5BFEA; name inferred */
{
	uint16 t;
	tab_axis_x_u16(ldpm_n_7, n_engine);
	tab_axis_y_u8(ldpm_maf_4, maf_hi8);
	if (b_FDAE_10) {
		if (b_FDAE_11) {
			b_FDAE_15 = 0;
			if (b_FD40_5)
				t = (uint16)tab_map_u8(ip_lam_i_2__n__maf) * c_lam_fac_i_2;
			else
				t = (uint16)tab_map_u8(ip_lam_i_1__n__maf) * c_lam_fac_i_1;
			if (lv_lam_slow && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			p->lam_i = t;
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
		} else {
			b_FDAE_15 = 1;
			p->sum_p_jump++;
			t = (uint16)tab_map_u8(ip_lam_neg_p__n__maf) * c_lam_fac_p;
			if (lv_lam_slow && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
			b_FDAE_11 = 1;
		}
	} else if (!b_FDAE_11) {
		b_FDAE_15 = 0;
		if (b_FD40_5)
			t = (uint16)tab_map_u8(ip_lam_i_2__n__maf) * c_lam_fac_i_2;
		else
			t = (uint16)tab_map_u8(ip_lam_i_1__n__maf) * c_lam_fac_i_1;
		if (lv_lam_slow && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		p->lam_i = t;
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
	} else {
		b_FDAE_15 = 1;
		p->sum_p_jump++;
		t = (uint16)tab_map_u8(ip_lam_pos_p__n__maf) * c_lam_fac_p;
		if (lv_lam_slow && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
		b_FDAE_11 = 0;
	}
}


/* lam_adapt_target_upd (037 438DE): per-bank lambda/trim adaptation target and offset update */
void lam_adapt_target_upd(struct bank_b *p, uint8 k) /* 430069: 0x5CD9E; name inferred */
{
	uint16 r;
	uint16 old;

	if (b_FDAE_12) {
		p->t_dly_tco = 0x8000;
		if (p == bkb_40C6A)
			p->t_dly_tco_is = r = v_40C38;
		else
			p->t_dly_tco_is = r = v_40C3A;
	} else {
		p->t_dly_tco_is = 0x8000;
		if (p == bkb_40C6A)
			p->t_dly_tco = r = v_40C3C;
		else
			p->t_dly_tco = r = v_40C3E;
	}
	BANK_B(0).m_40D44 = 0x4000;
	BANK_B(1).m_40D44 = 0x4000;
	if (b_FDB0_4 && !scratch_bit1) {
		tab_axis_x_u16(ldpm_maf_kgh_6, maf_kgh);
		if (p == bkb_40C6A) {
			if (lv_cat_afr_puc_1)
				BANK_B(0).m_40D44 = tab_curve_u16(ip_t_dly_puc__maf_kgh);
			else if (lv_cat_afr_sap_1 || lv_cat_afr_ch_1)
				BANK_B(0).m_40D44 = tab_curve_u16(ip_t_dly_sap__maf_kgh);
			else if (lv_cat_afr_hst_1)
				BANK_B(0).m_40D44 = tab_curve_u16(ip_t_dly_hst__maf_kgh);
		} else {
			if (lv_cat_afr_puc_2)
				BANK_B(1).m_40D44 = tab_curve_u16(ip_t_dly_puc__maf_kgh);
			else if (lv_cat_afr_sap_2 || lv_cat_afr_ch_2)
				BANK_B(1).m_40D44 = tab_curve_u16(ip_t_dly_sap__maf_kgh);
			else if (lv_cat_afr_hst_2)
				BANK_B(1).m_40D44 = tab_curve_u16(ip_t_dly_hst__maf_kgh);
		}
	}
	if (k == 1) {
		p->m_40D46 = p->t_dly - 0x8000;
		p->ctr_lam_dly = 0;
		p->t_lam_dly = sat_s32_s16((sint32)(sint16)p->t_dly_p + (sint32)((sint16)p->t_dly_i.w.hi >> 2) + (sint32)(p->t_dly_ad >> 2));
		tab_axis_x_u16(ldpm_n_7, n_engine);
		tab_axis_y_u8(ldpm_maf_4, maf_high_byte);
		p->t_lam_dly = mul_s16_q15_sat(p->t_lam_dly, tab_map_u16(ip_fac_lam_dly__n__maf));
		p->t_dly = add_u16_s16_sat(0x8000, sat_s32_s16((sint32)(sint16)p->t_lam_dly + (sint32)(sint16)(p->m_40D44 - 0x3FFF) +
							     (sint32)(sint16)(r - 0x8000)));
		if (!b_FDAE_10) {
			if (p->t_dly >= 0x8000) {
				p->m_40D4A = 0;
				p->t_dly = 0x8000;
			} else {
				p->m_40D4A = absdiff_u16(p->t_dly, 0x8000) >> 7;
			}
		} else {
			if (p->t_dly < 0x8000) {
				p->m_40D4A = 0;
				p->t_dly = 0x8000;
			} else {
				p->m_40D4A = (p->t_dly - 0x8000) >> 7;
			}
		}
	} else {
		old = p->t_dly;
		p->t_dly = add_u16_s16_sat(0x8000, sat_s32_s16((sint32)(sint16)p->t_lam_dly + (sint32)(sint16)(p->m_40D44 - 0x3FFF) +
							     (sint32)(sint16)(r - 0x8000)));
		if ((old <= 0x8000 && p->t_dly > 0x8000) || (old > 0x8000 && p->t_dly <= 0x8000))
			p->m_40D4A = 0;
		else
			p->m_40D4A = absdiff_u16(p->t_dly, 0x8000) >> 7;
	}
}

static inline bit nzw(uint16 x) { return x != 0; }
extern uint8 v_40F50;
/* lam_dn_o2_diag_bank: per-bank check over a block-B bank (p = &BANK_B(0) or &BANK_B(1)), called from f_59830 for each bank.
   Bank 1 reports FLT_039, bank 0 FLT_029; x_E316 collects a per-bank step code (bank 1 in the high nibble). */
extern const uint8 c_abc_inc_vls_down; /* 430069: 0x70A79 */
extern const uint8 c_abc_max_vls_down; /* 430069: 0x70AC4 */
extern const uint8 c_nr_r_ls_down_mes; /* 430069: 0x70C32 */
extern const uint8 c_vls_bol_open_down_diag; /* 430069: 0x70D9F */
extern const uint8 c_vls_max_down_diag; /* 430069: 0x70DB8 */
extern const uint8 c_vls_min_down_diag; /* 430069: 0x70DBC */
extern const uint8 c_70DC0;
extern const uint16 c_maf_min_vls_diag; /* 430069: 0x7077E */
extern const uint16 c_r_ls_gnd_down_max_diag; /* 430069: 0x70818 */
extern const uint16 c_r_ls_open_down_min_diag; /* 430069: 0x7081E */
extern const uint16 c_t_vls_gnd_down_diag; /* 430069: 0x70920 */
extern uint16 x_E316;
extern const uint8 c_6D3E8[], c_6D30C[];
#define B395_1          (p == bkb_40C6A + 1)
#define B395_0          (p == bkb_40C6A)
#define B395_ST5        (B395_0 ? (state_lsh_down_1 == 5 ? (uint8)1 : (uint8)0) : (state_lsh_down_2 == 5 ? (uint8)1 : (uint8)0))
#define B395_STEP(c)    x_E316 |= B395_1 ? (c) << 12 : (c) << 8
#define B395_DEC(p)     if (p->vls_down_scg_diag_cnt >= 1) p->vls_down_scg_diag_cnt--; else p->vls_down_scg_diag_cnt = 0
#define B395_INH        (opst_puc || flt_maf_sensor || flt_cp_valve_stage || b_FDB6_14 || b_FDB6_15 || b_FDB8_0 || b_FDB8_1 || b_FDB8_2 || b_FDB8_3)
#if SW_GEN >= 430064
#define B395_FBD5       && vb_adc_raw > c_70C38
#define B395_ST5A       (B395_ST5 && vb_adc_raw > c_70C38)
#define B395_HI         c_70DC0
#define B395_CLR        if (B395_1) b_FD3E_1 = 0; else b_FD3E_0 = 0
#define B395_RESET1 \
	if (!b_FD3C_3) { \
		ctr_cycnr_lsh_diag_down_2 = 0; v_40FCC = 0; v_40FCE = 0; r_mv_ls_diag_down_2 = 0; v_40FD2 = 0; v_40FC6 = 0; r_mv_ls_diag_down_1 = 0; \
		BANK_B(1).m_40DB3 = c_nr_r_ls_down_mes; BANK_B(1).m_40DC2 = BANK_B(1).r_ls_down.w; BANK_B(1).m_40DB1 = 0; \
	}
#define B395_RESET0 \
	if (!b_FD3C_2) { \
		v_40FAD = 0; v_40FB4 = 0; v_40FB6 = 0; v_40FB8 = 0; v_40FBA = 0; v_40FAE = 0; v_40FBC = 0; \
		BANK_B(0).m_40DB3 = c_nr_r_ls_down_mes; BANK_B(0).m_40DC2 = BANK_B(0).r_ls_down.w; BANK_B(0).m_40DB1 = 0; \
	}
#else
/* 430037: no supply-voltage gate, no b_FD3E_0/1 state, and a shorter reset of the bank records.
   v37_* and c37_* names take native 430037 addresses without v37-addrs.json remapping. */
#if SW_GEN >= 430056 && SW_GEN < 430064
#if SW_VARIANT_70
extern uint8 v70_40F96, v70_40F86;
extern uint16 v70_40F92, v70_40F94, v70_40F98, v70_40F82, v70_40F84, v70_40F88;
extern const uint8 c70_70D4D;
#define B395_HI         c70_70D4D
#else

extern uint8 v56_40F60, v56_40F50;
extern uint16 v56_40F5C, v56_40F5E, v56_40F62, v56_40F4C, v56_40F4E, v56_40F52;
extern const uint8 c56_70D42;
#define B395_HI         c_vls_tol_open_down_diag_v56
#endif
#elif SW_GEN >= 430055 && SW_GEN < 430056
extern uint8 v55_40F58, v55_40F48;
extern uint16 v55_40F54, v55_40F56, v55_40F5A, v55_40F44, v55_40F46, v55_40F4A;
extern const uint8 c55_70D40;
#define B395_HI         c55_70D40
#else
extern uint8 v37_40F00, v37_40EF0;
extern uint16 v37_40EFC, v37_40EFE, v37_40F02, v37_40EEC, v37_40EEE, v37_40EF2;
extern const uint8 c37_70CAB;
#define B395_HI         c37_70CAB
#endif
#define B395_FBD5
#define B395_ST5A       (B395_0 ? (state_lsh_down_1 == 5 ? 1 : 0) : (state_lsh_down_2 == 5 ? 1 : 0))
#define B395_CLR
#define B395_RESET1 \
	{ LAM_B1_RESET_A = 0; LAM_B1_RESET_B = 0; LAM_B1_RESET_C = 0; LAM_B1_RESET_D = 0; BANK_B(1).m_40DB3 = c_nr_r_ls_down_mes; }
#define B395_RESET0 \
	{ LAM_B0_RESET_A = 0; LAM_B0_RESET_B = 0; LAM_B0_RESET_C = 0; LAM_B0_RESET_D = 0; BANK_B(0).m_40DB3 = c_nr_r_ls_down_mes; }
#endif
/* lam_up_o2_diag_bank: per-bank upstream O2 check over a block-B bank (p = &BANK_B(0) or &BANK_B(1)), called from f_59830.
   Bank 1 reports FLT_018, bank 0 FLT_014; x_E316 collects a per-bank step code (bank 1 in bits 4..7, bank 0 in 0..3). */
extern const uint8 c_abc_inc_vls_up; /* 430069: 0x70A7C */
extern const uint8 c_abc_max_vls_up; /* 430069: 0x70AC7 */
extern const uint8 c_nr_r_ls_up_mes; /* 430069: 0x70C33 */
extern const uint8 c_vls_bol_open_diag; /* 430069: 0x70D9E */
extern const uint8 c_vls_max_up_diag; /* 430069: 0x70DB9 */
extern const uint8 c_vls_min_diag; /* 430069: 0x70DBB */
extern const uint8 c_vls_tol_open_diag; /* 430069: 0x70DBF */
extern const uint16 c_lam_max; /* 430069: 0x706FA */
extern const uint16 c_lam_min; /* 430069: 0x706FE */
extern const uint16 c_r_ls_gnd_up_max_diag; /* 430069: 0x7081A */
extern const uint16 c_r_ls_open_up_min_diag; /* 430069: 0x70820 */
extern const uint16 c_t_vls_gnd_up_diag; /* 430069: 0x70922 */
extern const uint16 c_t_vls_open_up_diag; /* 430069: 0x70924 */
extern const uint16 c_706F6;
extern const uint8 c_6D1C2[], c_6D21A[];
#define B37F_ST5        (B395_0 ? (state_lsh_up_1 == 5 ? (uint8)1 : (uint8)0) : (state_lsh_up_2 == 5 ? (uint8)1 : (uint8)0))
#define B37F_STEP(c)    x_E316 |= B395_1 ? (c) << 4 : (c)
#define B37F_DEC_C(p)   if (p->vls_up_ol_diag_cnt >= 1) p->vls_up_ol_diag_cnt--; else p->vls_up_ol_diag_cnt = 0
#define B37F_DEC_D(p)   if (p->vls_up_scg_diag_cnt >= 1) p->vls_up_scg_diag_cnt--; else p->vls_up_scg_diag_cnt = 0
#if SW_GEN >= 430064
#define B37F_ST5A       (B37F_ST5 && vb_adc_raw > c_70C38)
#define B37F_CLR        if (B395_1) b_FD3C_15 = 0; else b_FD3C_14 = 0
#define B37F_RESET1 	if (!b_FD3C_1) { 		v_40F85 = 0; v_40F8C = 0; v_40F8E = 0; v_40F90 = 0; v_40F92 = 0; v_40F86 = 0; v_40F94 = 0; 		BANK_B(1).m_40DB2 = c_nr_r_ls_up_mes; BANK_B(1).m_40DC0 = BANK_B(1).r_ls_up.w; BANK_B(1).m_40DB0 = 0; 	}
#define B37F_RESET0 	if (!b_FD3C_0) { 		v_40F6D = 0; v_40F74 = 0; v_40F76 = 0; v_40F78 = 0; v_40F7A = 0; v_40F6E = 0; v_40F7C = 0; 		BANK_B(0).m_40DB2 = c_nr_r_ls_up_mes; BANK_B(0).m_40DC0 = BANK_B(0).r_ls_up.w; BANK_B(0).m_40DB0 = 0; 	}
#else
#if SW_GEN >= 430056 && SW_GEN < 430064
#if SW_VARIANT_70
extern uint8 v70_40F66, v70_40F56;
extern uint16 v70_40F62, v70_40F64, v70_40F68, v70_40F52, v70_40F54, v70_40F58;
#else

extern uint8 v56_40F30, v56_40F20;
extern uint16 v56_40F2C, v56_40F2E, v56_40F32, v56_40F1C, v56_40F1E, v56_40F22;
#endif
#elif SW_GEN >= 430055 && SW_GEN < 430056
extern uint8 v55_40F28, v55_40F18;
extern uint16 v55_40F24, v55_40F26, v55_40F2A, v55_40F14, v55_40F16, v55_40F1A;
#else
extern uint8 v37_40ED0, v37_40EC0;
extern uint16 v37_40ECC, v37_40ECE, v37_40ED2, v37_40EBC, v37_40EBE, v37_40EC2;
#endif
#define B37F_ST5A       (B395_0 ? (state_lsh_up_1 == 5 ? 1 : 0) : (state_lsh_up_2 == 5 ? 1 : 0))
#define B37F_CLR
#if SW_GEN >= 430056 && SW_GEN < 430064
#if SW_VARIANT_70
#define B37F_RESET1 	{ v70_40F66 = 0; v70_40F62 = 0; v70_40F64 = 0; v70_40F68 = 0; BANK_B(1).m_40DB2 = c_nr_r_ls_up_mes; }
#define B37F_RESET0 	{ v70_40F56 = 0; v70_40F52 = 0; v70_40F54 = 0; v70_40F58 = 0; BANK_B(0).m_40DB2 = c_nr_r_ls_up_mes; }
#else

#define B37F_RESET1 	{ ctr_cycnr_lsh_diag_up_2_v56 = 0; v56_40F2C = 0; v56_40F2E = 0; r_mv_ls_diag_up_2_v56 = 0; BANK_B(1).m_40DB2 = c_nr_r_ls_up_mes; }
#define B37F_RESET0 	{ ctr_cycnr_lsh_diag_up_1_v56 = 0; v56_40F1C = 0; v56_40F1E = 0; r_mv_ls_diag_up_1_v56 = 0; BANK_B(0).m_40DB2 = c_nr_r_ls_up_mes; }
#endif
#elif SW_GEN >= 430055 && SW_GEN < 430056
#define B37F_RESET1 	{ v55_40F28 = 0; v55_40F24 = 0; v55_40F26 = 0; v55_40F2A = 0; BANK_B(1).m_40DB2 = c_nr_r_ls_up_mes; }
#define B37F_RESET0 	{ v55_40F18 = 0; v55_40F14 = 0; v55_40F16 = 0; v55_40F1A = 0; BANK_B(0).m_40DB2 = c_nr_r_ls_up_mes; }
#else
#define B37F_RESET1 	{ v37_40ED0 = 0; v37_40ECC = 0; v37_40ECE = 0; v37_40ED2 = 0; BANK_B(1).m_40DB2 = c_nr_r_ls_up_mes; }
#define B37F_RESET0 	{ v37_40EC0 = 0; v37_40EBC = 0; v37_40EBE = 0; v37_40EC2 = 0; BANK_B(0).m_40DB2 = c_nr_r_ls_up_mes; }
#endif
#endif
void lam_up_o2_diag_bank(struct bank_b *p) /* 430069: 0x37FD8, 430037: 0x3ADCE; name inferred */
{
#if SW_GEN >= 430064
	uint8 had_flt;
#endif
	if (B395_0)
		x_E316 = 0;
	if (p->vls_raw > c_vls_max_up_diag) {
		B37F_DEC_C(p);
		B37F_DEC_D(p);
		if (B37F_ST5A) {
			if (B395_1) {
				x_E316 |= 0x0010;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_018, c_6D21A, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
			} else {
				x_E316 |= 0x0001;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_014, c_6D1C2, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
			}
		} else
			B37F_STEP(2);
		B37F_CLR;
		goto tail;
	}
	if (p->vls_raw < c_vls_min_diag) {
		B37F_DEC_C(p);
		if (p->r_ls_up.w < c_r_ls_gnd_up_max_diag && B37F_ST5 && p->m_40DB4 == 0
		    && (p->lam_state_1 & 8) == 8 && (p->lam_state_1 & 0x4000) == 0
		    && !B395_INH && maf > c_maf_min_vls_diag B395_FBD5) {
			if (p->vls_up_scg_diag_cnt >= c_t_vls_gnd_up_diag) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
					x_E316 |= 0x0030;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_018, c_6D21A, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
					x_E316 |= 0x0003;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_014, c_6D1C2, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
				}
			} else {
				B37F_STEP(4);
				p->vls_up_scg_diag_cnt++;
			}
		} else if (((p->lam_state_1 & 8) == 8 && (p->lam_state_1 & 0x4000) == 0)
		           || (B395_0 ? !flt_o2_up_bank1 : !flt_o2_up_bank2)) {
			B37F_STEP(5);
			B37F_DEC_D(p);
		} else
			B37F_STEP(6);
		B37F_CLR;
	} else if (p->vls_raw < c_vls_tol_open_diag && p->vls_raw > c_vls_bol_open_diag) {
		B37F_DEC_D(p);
		if (p->lam_bitword_1.b9 && p->m_40DB4 == 0 B395_FBD5 && p->r_ls_up.w > c_r_ls_open_up_min_diag) {
#if SW_GEN >= 430064
			if (B395_1) {
				b_FD3C_15 = 1;
				B37F_RESET1;
				had_flt = flt_o2_up_bank2;
			} else {
				b_FD3C_14 = 1;
				B37F_RESET0;
				had_flt = flt_o2_up_bank1;
			}
			if (p->ti_ad_fac_mmv.w > OFS16_ZERO) {
				p->m_40CAE = sub_u16_s16_sat(c_lam_max, p->ti_ad_fac_mmv.w) + OFS16_ZERO;
				p->m_40CAC = c_lam_min;
			} else {
				p->m_40CAE = c_lam_max;
				p->m_40CAC = sub_u16_s16_sat(c_lam_min, p->ti_ad_fac_mmv.w) + OFS16_ZERO;
			}
			if (p->lam.w <= add_u16_sat(p->m_40CAC, c_706F6)
			    || p->lam.w >= sub_u16_sat(p->m_40CAE, c_706F6)) {
				if (p->vls_up_ol_diag_cnt >= c_t_vls_open_up_diag) {
					if (B395_1) {
						if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
						x_E316 |= 0x0070;
						fmon_fault_type = 4;
						FLT_REPORT4C(FLT_018, c_6D21A, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
					} else {
						if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
						x_E316 |= 0x0007;
						fmon_fault_type = 4;
						FLT_REPORT4C(FLT_014, c_6D1C2, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
					}
				} else {
					p->vls_up_ol_diag_cnt++;
					if (p->vls_up_ol_diag_cnt < 1)
						p->vls_up_ol_diag_cnt = ONES_FF1E;
				}
			} else if (had_flt == 0) {
				B37F_DEC_C(p);
			}
#else
			if (p->vls_up_ol_diag_cnt >= c_t_vls_open_up_diag) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
					x_E316 |= 0x0070;
					fmon_fault_type = 4;
					FLT_REPORT4C(FLT_018, c_6D21A, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
					x_E316 |= 0x0007;
					fmon_fault_type = 4;
					FLT_REPORT4C(FLT_014, c_6D1C2, c_abc_max_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
				}
			} else {
				B37F_STEP(8);
				p->vls_up_ol_diag_cnt++;
			}
#endif
		} else {
			B37F_STEP(9);
			B37F_DEC_C(p);
			B37F_CLR;
		}
	} else {
		B37F_DEC_D(p);
		B37F_DEC_C(p);
		if (B395_1) {
			if (flt_o2_up_bank2) {
				if (nzw(FMON(FLT_018).flags & 1)) {
					if (B37F_ST5A) {
						x_E316 |= 0x00A0;
						FLT_REPORT4(FLT_018, c_6D21A, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
					} else
						x_E316 |= 0x00D0;
				} else if (nzw(FMON(FLT_018).flags & 2)) {
					if (B37F_ST5 && p->m_40DB4 == 0
					    && (p->lam_state_1 & 8) == 8 && (p->lam_state_1 & 0x4000) == 0
					    && !B395_INH && maf > c_maf_min_vls_diag B395_FBD5) {
						x_E316 |= 0x00B0;
						if (p->vls_up_scg_diag_cnt == 0) {
							FLT_REPORT4(FLT_018, c_6D21A, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
						}
					} else
						x_E316 |= 0x00E0;
				} else if (nzw(FMON(FLT_018).flags & 4)) {
					if (p->lam_bitword_1.b9 && p->m_40DB4 == 0 B395_FBD5) {
						x_E316 |= 0x00C0;
						if (p->vls_up_ol_diag_cnt == 0) {
							flagrec_load(FMON_REC(FLT_018));
							flt_o2_up_bank2 = fmon_fault_active;
						}
					} else
						x_E316 |= 0x00F0;
				}
			} else {
				FLT_REPORT4(FLT_018, c_6D21A, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank2)
			}
		} else {
			if (flt_o2_up_bank1) {
				if (nzw(FMON(FLT_014).flags & 1)) {
					if (B37F_ST5A) {
						x_E316 |= 0x000A;
						FLT_REPORT4(FLT_014, c_6D1C2, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
					} else
						x_E316 |= 0x000D;
				} else if (nzw(FMON(FLT_014).flags & 2)) {
					if (B37F_ST5 && p->m_40DB4 == 0
					    && (p->lam_state_1 & 8) == 8 && (p->lam_state_1 & 0x4000) == 0
					    && !B395_INH && maf > c_maf_min_vls_diag B395_FBD5) {
						x_E316 |= 0x000B;
						if (p->vls_up_scg_diag_cnt == 0) {
							FLT_REPORT4(FLT_014, c_6D1C2, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
						}
					} else
						x_E316 |= 0x000E;
				} else if (nzw(FMON(FLT_014).flags & 4)) {
					if (p->lam_bitword_1.b9 && p->m_40DB4 == 0 B395_FBD5) {
						x_E316 |= 0x000C;
						if (p->vls_up_ol_diag_cnt == 0) {
							flagrec_load(FMON_REC(FLT_014));
							flt_o2_up_bank1 = fmon_fault_active;
						}
					} else
						x_E316 |= 0x000F;
				}
			} else {
				FLT_REPORT4(FLT_014, c_6D1C2, c_abc_inc_vls_up, c_abc_max_vls_up, flt_o2_up_bank1)
			}
		}
		B37F_CLR;
	}
	p->vls_up = p->vls_raw;
tail:
	if (B395_1) {
		if (flt_o2_up_bank2 && !b_FD3C_1) B37F_RESET1;
	} else {
		if (flt_o2_up_bank1 && !b_FD3C_0) B37F_RESET0;
	}
}

void lam_dn_o2_diag_bank(struct bank_b *p) /* 430069: 0x395A4; name inferred */
{
	if (p->vls_down_prev_diag > c_vls_max_down_diag) {
		B395_DEC(p);
		if (B395_ST5A) {
			if (B395_1) {
				x_E316 |= 0x1000;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
			} else {
				x_E316 |= 0x0100;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
			}
		} else
			B395_STEP(2);
		B395_CLR;
		goto tail;
	}
	if (p->vls_down_prev_diag < c_vls_min_down_diag) {
	if (p->r_ls_down.w < c_r_ls_gnd_down_max_diag && (p->lam_state_2 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
		    && maf > c_maf_min_vls_diag B395_FBD5) {
			if (p->vls_down_scg_diag_cnt >= c_t_vls_gnd_down_diag) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_039);
					x_E316 |= 0x3000;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_039, c_6D3E8, c_abc_max_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_029);
					x_E316 |= 0x0300;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_029, c_6D30C, c_abc_max_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
				}
			} else {
				B395_STEP(4);
				p->vls_down_scg_diag_cnt++;
			}
		} else if ((p->lam_state_2 & 0x0100) || (B395_0 ? !flt_o2_dn_bank1 : !flt_o2_dn_bank2)) {
			B395_STEP(5);
			B395_DEC(p);
		} else
			B395_STEP(6);
		B395_CLR;
		} else if (p->vls_down_prev_diag > c_vls_bol_open_down_diag && p->vls_down_prev_diag < B395_HI) {
		B395_DEC(p);
#if SW_GEN >= 430064
		if (p->lam_bitword_1.b8 && p->m_40DB5 == 0 B395_FBD5 && p->r_ls_down.w > c_r_ls_open_down_min_diag) {
			if (B395_1) {
				b_FD3E_1 = 1;
				B395_RESET1;
			} else {
				b_FD3E_0 = 1;
				B395_RESET0;
			}
		} else
			B395_CLR;
#endif
		if (p->lam_bitword_1.b8 && opst_puc && maf_int_down_puc >= c_maf_int_vls_cat_puc && p->m_40DB5 == 0 B395_FBD5
		    && p->r_ls_down.w > c_r_ls_open_down_min_diag) {
			if (B395_1) {
				x_E316 |= 0x7000;
				fmon_fault_type = 4;
				FLT_REPORT4C(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
			} else {
				x_E316 |= 0x0700;
				fmon_fault_type = 4;
				FLT_REPORT4C(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
			}
		} else
			B395_STEP(9);
	} else {
		B395_DEC(p);
		if (B395_1) {
			if (flt_o2_dn_bank2) {
				if (nzw(FMON(FLT_039).flags & 1)) {
					if (B395_ST5A) {
						x_E316 |= 0xA000;
						FLT_REPORT4(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
					} else
						x_E316 |= 0xD000;
				} else if (nzw(FMON(FLT_039).flags & 2)) {
					if ((p->lam_state_2 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
					    && maf > c_maf_min_vls_diag B395_FBD5) {
						x_E316 |= 0xB000;
						if (p->vls_down_scg_diag_cnt == 0) {
							FLT_REPORT4(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
						}
					} else
						x_E316 |= 0xE000;
				} else if (nzw(FMON(FLT_039).flags & 4)) {
					if (p->lam_bitword_1.b8 && opst_puc && maf_int_down_puc >= c_maf_int_vls_cat_puc && p->m_40DB5 == 0 B395_FBD5) {
						x_E316 |= 0xC000;
						FLT_REPORT4(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
					} else
						x_E316 |= 0xF000;
				}
			} else {
				FLT_REPORT4(FLT_039, c_6D3E8, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank2)
			}
		} else {
			if (flt_o2_dn_bank1) {
				if (nzw(FMON(FLT_029).flags & 1)) {
					if (B395_ST5A) {
						x_E316 |= 0x0A00;
						FLT_REPORT4(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
					} else
						x_E316 |= 0x0D00;
				} else if (nzw(FMON(FLT_029).flags & 2)) {
					if ((p->lam_state_2 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
					    && maf > c_maf_min_vls_diag B395_FBD5) {
						x_E316 |= 0x0B00;
						if (p->vls_down_scg_diag_cnt == 0) {
							FLT_REPORT4(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
						}
					} else
						x_E316 |= 0x0E00;
				} else if (nzw(FMON(FLT_029).flags & 4)) {
					if (p->lam_bitword_1.b8 && opst_puc && maf_int_down_puc >= c_maf_int_vls_cat_puc && p->m_40DB5 == 0 B395_FBD5) {
						x_E316 |= 0x0C00;
						FLT_REPORT4(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
					} else
						x_E316 |= 0x0F00;
				}
			} else {
				FLT_REPORT4(FLT_029, c_6D30C, c_abc_inc_vls_down, c_abc_max_vls_down, flt_o2_dn_bank1)
			}
		}
		B395_CLR;
	}
	p->vls_down = p->vls_down_prev_diag;
tail:
	if (B395_1) {
		if (flt_o2_dn_bank2 && !b_FD3C_3) B395_RESET1;
	} else {
		if (flt_o2_dn_bank1 && !b_FD3C_2) B395_RESET0;
	}
}

/* lam_bank_ctrl_step copies the bank flag words i_FDAE/i_FDB0 in and out of each bank record. Stock does not keep the
   register just stored to i_FDAE (the next load reuses r4), as for an address-taken variable: */
extern bit b_FD40_2;
extern const uint8 c_lam_p_sum_is; /* 430069: 0x70BBF */
extern void lam_bank_ctrl_init_step(struct bank_b *p), lam_ctrl_map_a(struct bank_b *p), lam_ctrl_map_b(struct bank_b *p);
extern void lam_adapt_target_upd(struct bank_b *p, uint8 k);

void lam_bank_ctrl_step(void) /* 430069: 0x59630; name inferred */
{
	struct bank_b *p;
	uint8 i;

	if (!flag_eol_mode_active)
		return;
	if (t_min_puc_dly > 0)
		t_min_puc_dly--;
	i = 1;
	b_FD40_5 = 0;
	while (i <= eol_test_mode) {
		if (b_FD40_5) {
			p = bkb_40C6A + 1;
			i_FDAE = p->lam_state_1;
			i_FDB0 = p->lam_state_2;
		} else {
			p = bkb_40C6A;
			i_FDAE = p->lam_state_1;
			i_FDB0 = p->lam_state_2;
		}
		lam_bank_ctrl_init_step(p);
		if (!opst_stop && ((b_FD40_5 && !flt_o2_up_bank2) || (!b_FD40_5 && !flt_o2_up_bank1))) {
			b_FD40_2 = 0;
			if (p->ctr_lam_dly >= p->m_40D4A) {
				if (b_FDAE_10) {
					if (p->vls_up < c_vls_lam_afl) {
						b_FDAE_10 = 0;
						lam_adapt_target_upd(p, 1);
						p->sum_afl_afr++;
						b_FD40_2 = 1;
					}
				} else if (p->vls_up > c_vls_lam_afr) {
					b_FDAE_10 = 1;
					lam_adapt_target_upd(p, 1);
					p->sum_afl_afr++;
					b_FD40_2 = 1;
				}
			} else if (p->vls_up > c_vls_lam_afr) {
				b_FDAE_10 = 1;
				b_FD40_2 = 1;
			} else if (p->vls_up < c_vls_lam_afl) {
				b_FDAE_10 = 0;
				b_FD40_2 = 1;
			}
		}
		if (p->ctr_lam_dly >= p->m_40D4A) {
			if (!b_FDAE_14) {
				if (opst_idle && (b_FD92_8 || (!b_FD94_9 && !b_FD94_10 && !b_FD94_11))) {
					if (b_FDAE_12) {
						if (b_FDAE_3)
							lam_ctrl_map_a(p);
					} else {
						if (b_FDAE_13) {
							if ((uint8)(p->sum_p_jump - p->ctr_lam_sum_p_is) > c_lam_p_sum_is)
								b_FDAE_12 = 1;
						} else {
							if (c_lam_p_sum_is == 0)
								b_FDAE_12 = 1;
							else
								p->ctr_lam_sum_p_is = p->sum_p_jump;
							b_FDAE_13 = 1;
						}
						if (b_FDAE_3)
							lam_ctrl_map_b(p);
					}
				} else {
					b_FDAE_12 = 0;
					b_FDAE_13 = 0;
					if (b_FDAE_3)
						lam_ctrl_map_b(p);
				}
			}
		} else {
			lam_adapt_target_upd(p, 0);
			p->ctr_lam_dly++;
		}
		if (p->lam.w >= 0x8000)
			p->m_40C86 = add_u16_sat(p->lam.w - 0x8000, cp_lam_adapt_err);
		else
			p->m_40C86 = sub_u16_sat(cp_lam_adapt_err, 0x8000 - p->lam.w);
		if (tco >= c_tco_ti_ad_min)
			p->ti_lam = (p->ti_ad_fac_mmv.w >> 4) + (p->m_40C86 >> 4);
		else
			p->ti_lam = ((uint16)(f_516E8(p->ti_ad_fac_mmv.w + 0x8000, (uint16)p->ti_ad_fac_fac << 8) + 0x8000) >> 4)
			             + (p->m_40C86 >> 4);
		p->lam_state_1 = i_FDAE;
		p->lam_state_2 = i_FDB0;
		i++;
		b_FD40_5 = 1;
	}
	lam_bank_diag_pass();
}

/* lam_adapt_limit_diag (037 f37_43304): fault pair FLT_042 / FLT_032 (lam_bank_sel picks which) for the block at p.  Twin: in both
   link orders between lam_up_o2_stuck_diag/f37_4304A and lam_adapt_ready_check/f37_43548, and both are called twice from the same spot of
   lam_ctrl_main_step / f37_4049C (after the FMON(42)/FMON(32) st & 0x10 test, bclr b_FDB0_2 otherwise).  430037 has no
   fsd_low_maf_inhibit guard and its block counters sit 6 bytes lower. */
extern const uint8 c_fac_cp_min_fsd; /* 430069: 0x70B59 */
extern const uint8 c_n_min_ti_ad_fsd; /* 430069: 0x70C1B */
extern const uint8 c_maf_min_ti_ad_fsd; /* 430069: 0x70BD4 */
extern const uint8 c_6D42A[], c_6D34E[];
extern const sint8 c_tam_min_fsd; /* 430069: 0x70E37 */
extern const uint16 c_lam_mv_dif_cp_fsd; /* 430069: 0x70714 */
extern const uint16 c_lam_max_fsd; /* 430069: 0x706FC */
extern const uint16 c_lam_min_fsd; /* 430069: 0x70702 */
extern const uint16 c_t_sum_rst_max_fsd; /* 430069: 0x7090A */
extern const uint16 c_t_sum_max_max_fsd; /* 430069: 0x70904 */
extern const uint16 c_t_sum_min_max_fsd; /* 430069: 0x70908 */
extern uint8 cru_main_switch(void);
extern void fmem_entry_env_capture(uint8 k);
extern uint16 x_u16_E42E, x_u16_E430;
void lam_adapt_limit_diag(uint16 *p) /* 430069: 0x5C7A4; name inferred */
{
	uint16 t;

	if (b_FDAE_3 && fmon_obd_cycle_en) {
		if (lam_bank_sel) {
			fmon_mark_tested_slot(FLT_042);
			if (b_FDB6_10) {
				FLT_REPORT(FLT_042, c_6D42A, b_FDB6_10)
			}
		} else {
			fmon_mark_tested_slot(FLT_032);
			if (b_FDB6_0) {
				FLT_REPORT(FLT_032, c_6D34E, b_FDB6_0)
			}
		}
	}
	if (
#if SW_GEN >= 430055
	    !fsd_low_maf_inhibit &&
#endif
	    (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) && !b_FD94_6 && !lv_ld && !b_FD94_5 && !b_FD94_1 && !b_FD94_4
	    && (b_FD94_0 || (fac_cp > c_fac_cp_min_fsd && lam_mv_dif_cp_ld > c_lam_mv_dif_cp_fsd))
	    && (sint8)cru_main_switch() > c_tam_min_fsd) {
		b_FDB0_2 = 1;
		t = add_s16_sat(p[4] + 0x8000, p[0xC] + 0x8000);
		if (n_32 > c_n_min_ti_ad_fsd && maf_high_byte > c_maf_min_ti_ad_fsd)
			t = add_s16_sat(t, p[0xB]);
		t += 0x8000;
		if (t > c_lam_max_fsd || t < c_lam_min_fsd) {
			if (!lam_bank_sel && x_u16_E42E == 0)
				x_u16_E42E = c_t_sum_rst_max_fsd;
			else if (lam_bank_sel && x_u16_E430 == 0)
				x_u16_E430 = c_t_sum_rst_max_fsd;
			if (t > c_lam_max_fsd) {
				p[F5C7A4_NA]++;
				fmon_fault_type = 1;
			} else {
				p[F5C7A4_NB]++;
				fmon_fault_type = 2;
			}
			if (!b_FDA8_8)
				flt_env_box_update(&v_40F50);
			if (p[F5C7A4_NA] > c_t_sum_max_max_fsd || p[F5C7A4_NB] > c_t_sum_min_max_fsd) {
				b_FDA8_8 = 1;
				if (lam_bank_sel) {
					FLT_REPORT(FLT_042, c_6D42A, b_FDB6_10)
					if (b_FD1C_10)
						FMON(FLT_042).flags |= 8;
					else
						FMON(FLT_042).flags &= ~8;
					fmem_entry_env_capture(FLT_042);
				} else {
					FLT_REPORT(FLT_032, c_6D34E, b_FDB6_0)
					if (b_FD1C_10)
						FMON(FLT_032).flags |= 8;
					else
						FMON(FLT_032).flags &= ~8;
					fmem_entry_env_capture(FLT_032);
				}
			} else
				fmon_fault_type = 0;
		}
	} else
		b_FDB0_2 = 0;
}

/* lam_up_o2_stuck_diag (037 f37_4304A): window check of the block at p (bank_b record, called by lam_ctrl_main_step / f37_4049C right
   before lam_adapt_limit_diag): p+8 above p+0x10 -> b_FDB0_12, below p+0xE -> b_FDB0_15.  While either is set a byte delay
   and a word delay count down; once out, faults FLT_016 (lam_bank_sel) or FLT_015 are reported.  Twin: link order
   between fuel.c fuel_lam_trim_ramp_neutral and lam_adapt_limit_diag in both, and the callers 0x59DDE / 0x409D4 in the same caller pair. The 037
   record has the byte fields 5 or 6 lower (struct f5c4e4_rec). */
extern const uint8 c_vls_ini_max; /* 430069: 0x70DB1 */
extern const uint8 c_vls_ini_min; /* 430069: 0x70DB2 */
extern const uint8 c_abc_max_lam; /* 430069: 0x70A95 */
extern const uint8 c_lam_cycnr_max; /* 430069: 0x70BB5 */
extern const uint8 c_6D1EE[], c_6D1D8[];
extern const uint16 c_lam_cycnr_diag; /* 430069: 0x706F0 */
extern uint8 add_u8_sat(uint16 a, uint16 b);
struct f5c4e4_rec {              /* the fields of the record lam_up_o2_stuck_diag uses (430069 offsets) */
	uint8 pad0[2];
	uint16 dly_w;               /* +0x02 word delay */
	uint8 pad4[4];
	uint16 val;                 /* +0x08 */
	uint8 padA[4];
	uint16 lo;                  /* +0x0E */
	uint16 hi;                  /* +0x10 */
	uint8 pad12[0x14];
	union w16b w26, w28;        /* +0x26, +0x28 */
	uint8 pad2A[LAM_PAD2A_LEN];
	uint8 ad, ae, padAF, dly, b1;   /* +0xAD.. */
	uint8 padB2[9];
	uint8 fl;                   /* +0xBB */
	uint8 padBC[LAM_PADBC_LEN];
	uint8 c4, c5, padC6, c7;    /* +0xC4.. */
	uint8 padC8[6];
	uint8 ce;                   /* +0xCE */
};
#define F5C4E4_FLT(n, def, flag) \
	FLT_REPORT4(n, def, c_abc_max_lam, c_abc_max_lam, flag) \
	if (b_FD1C_10) \
		FMON(n).flags |= 8; \
	else \
		FMON(n).flags &= ~8; \
	b_FDAE_7 = 0; \
	b_FDA8_8 = 1; \
	if (b_FDAE_3 && fmon_obd_cycle_en) \
		fmon_mark_tested_slot(n); \
	fmem_entry_env_capture(n);
#define F5C4E4_CHG(n, def, flag) \
	if (flag) { \
		FLT_REPORT4(n, def, 1, c_abc_max_lam, flag) \
	} else { \
		b_FDAE_7 = 0; \
		p->fl &= ~1; \
		if (b_FDAE_3 && fmon_obd_cycle_en) \
			fmon_mark_tested_slot(n); \
	}
void lam_up_o2_stuck_diag(struct f5c4e4_rec *p) /* 430069: 0x5C4E4; name inferred */
{
	b_FDB0_12 = 0;
	b_FDB0_15 = 0;
	if (p->val >= p->hi)
		b_FDB0_12 = 1;
	else if (p->val <= p->lo)
		b_FDB0_15 = 1;
	if (b_FDB0_12 || b_FDB0_15) {
		if (scratch_bit1) {
			if (p->dly > 0)
				p->dly--;
			else
				b_FDAE_7 = 1;
			if (p->dly_w > 0) {
				if (cppwm == 0)
					p->dly_w--;
				if (!b_FDA8_8)
					flt_env_box_update(&v_40F50);
			} else {
				scratch_bit2 = 1;
				scratch_bit4 = 1;
				lam_cat_mon_active = 0;
				p->w26.w = (uint16)c_vls_ini_max << 8;
				p->w28.w = (uint16)c_vls_ini_min << 8;
				p->ad = add_u8_sat(p->w28.b.hi, c_vls_mmv_hys);
				p->ae = sub_u8_sat(p->w26.b.hi, c_vls_mmv_hys);
				p->c7 = p->b1 = p->c4 = p->ce = p->c5;
				b_FDAE_8 = 0;
				if (b_FDB0_12)
					fmon_fault_type = 1;
				else
					fmon_fault_type = 2;
				if (lam_bank_sel) {
					F5C4E4_FLT(FLT_016, c_6D1EE, flt_o2_up_b2_stuck)
				} else {
					F5C4E4_FLT(FLT_015, c_6D1D8, flt_o2_up_b1_stuck)
				}
			}
		} else {
			scratch_bit1 = 1;
			p->fl |= 1;
			p->dly = c_lam_cycnr_max;
			p->dly_w = c_lam_cycnr_diag;
		}
	} else {
		scratch_bit1 = 0;
		if ((uint8)(p->c5 != p->c7 ? 1 : 0)) {   /* byte ternary, R8.2b TERNB01 */
			p->c7 = p->c5;
			if (lam_bank_sel) {
				F5C4E4_CHG(FLT_016, c_6D1EE, flt_o2_up_b2_stuck)
			} else {
				F5C4E4_CHG(FLT_015, c_6D1D8, flt_o2_up_b1_stuck)
			}
		}
		if (v_40F52 && !b_FDA8_8)
			flt_env_box_update(&v_40F50);
	}
}

struct bz36 { uint16 lo:2, f2:2, f4:2, f6:2, hi:8; };
extern struct bz36 z_40C6A, z_40DD8;
extern uint16 w_40DD4, w_40DD6, w_40F42, w_40F44;
extern uint8 y_40D0E, y_40E7C;
extern volatile uint8 i_FBC0, i_FBC4, i_FBC8, i_FBCC;
extern const uint8 y_70C4C;
extern const uint16 w_707B8, w_70768;
extern uint16 mul_u16_shr14_sat(sint16 a, uint16 b), muldiv_u16_sat(uint16 a, sint16 b, uint16 c), f_51B12(uint16 a);
extern uint16 f_515C2(uint16 a, uint16 b, uint16 c);
extern void lsh_diag(uint8 i);
extern uint16 abs_s16_to_u16(sint16 x);

struct bp3a { const uint8 *p0, *p2, *p4; const uint16 *p6, *p8; const uint8 *pA; };
extern const struct bp3a c_6CC14[];
struct bf3a { uint16 lo:10, b10:1, b11:1, hi:4; };
extern struct bf3a s_40C6A, s_40DD8;
struct bp36 {
	const uint16 *p0; const sint16 *p2; const uint16 *p4; const sint16 *p6; const uint16 *p8; const uint8 *pA;
	const uint16 *pC; const uint8 *pE; const uint8 *p10; const uint16 *p12; const uint16 *p14; uint16 *p16;
	uint16 *p18; const uint16 *p1A; uint8 *p1C; uint16 *p1E; uint8 *p20; const uint8 *p22; uint16 *p24;
	const uint16 *p26; const uint16 *p28; const uint16 *p2A; const uint16 *p2C; uint16 *p2E; uint8 *p30;
	uint8 *p32; uint8 *p34;
};
extern const struct bp36 c_6CB1C[];
extern bit b_FD3E_2, b_FD3E_3, b_FD3E_4, flt_o2_up_bank2, flt_o2_up_bank1;
struct bf36 { uint16 lo:4, b4:1, b5:1, b6:1, b7:1, hi:8; };
extern struct bf36 t_40C6A, t_40DD8;
extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
static inline bit any2(bit a, bit b) { return a || b; }
static inline bit nzb(uint8 x) { return x != 0; }

/* lam_bank_diag_pass: per-bank pass over the four rows of the pointer table c_6CB1C (54 bytes, 27 near pointers per row),
   bank range and step from b_FD1A_x; status bits 4-7 of lam_1_bitword_1/lam_2_bitword_1 written back per bank. */
#if SW_GEN >= 430064
#define AND69(x) && (x)
#else
#define AND69(x)
#endif
#define F36_RESET(k) { *c_6CB1C[k].p1C = 0; *c_6CB1C[k].p20 = 0; b_FD3E_3 = 0; \
	*c_6CB1C[k].p24 = *c_6CB1C[k].p2A; *c_6CB1C[k].p2E = *c_6CB1C[k].p2C; *c_6CB1C[k].p1E = *c_6CB1C[k].pC; }
#define F36_START(k) { *c_6CB1C[k].p1C = *c_6CB1C[k].pE; *c_6CB1C[k].p20 = *c_6CB1C[k].p22; \
	if ((k) == 0) y_40D0E = 3; else if ((k) == 1) y_40E7C = 3; \
	switch (k) { \
	case 0: vls_up_sample_inhibit_1 = 1; i_FBC0 = 0; break; \
	case 1: vls_up_sample_inhibit_2 = 1; i_FBC8 = 0; break; \
	case 2: vls_down_sample_inhibit_1 = 1; i_FBC4 = 0; break; \
	case 3: vls_down_sample_inhibit_2 = 1; i_FBCC = 0; break; \
	} \
	b_FD3E_3 = 1; *c_6CB1C[k].p24 = *c_6CB1C[k].p2A; *c_6CB1C[k].p2E = *c_6CB1C[k].p2C; }
void lam_bank_diag_pass(void) /* 430069: 0x36E88; name inferred */
{
	uint8 i, step, last;
	sint16 s;
	auto uint8 q;
	if (!opst_puc && y_40433 > y_70C4C && n_engine < w_707B8 && maf_kgh < w_70768) {
		if (cfg_cat_2bank_4o2) { step = 1; last = 3; }
		else if (cfg_cat_2bank_2o2) { step = 1; last = 1; }
		else if (cfg_cat_1bank_2o2) { step = 2; last = 2; }
		else if (b_FD1A_5) { step = 1; last = 0; }
		else { step = 0; last = 0; }
		for (i = 0; i <= last; i += step) {
			switch (i) {
			case 0:
				b_FD3E_2 = vls_up_sample_inhibit_1;
				b_FD3E_3 = nzw((w_40C6A >> 4) & 1);
				b_FD3E_4 = nzw((w_40C6A >> 6) & 1);
				break;
			case 1:
				b_FD3E_2 = vls_up_sample_inhibit_2;
				b_FD3E_3 = nzw((w_40DD8 >> 4) & 1);
				b_FD3E_4 = nzw((w_40DD8 >> 6) & 1);
				break;
			case 2:
				b_FD3E_2 = vls_down_sample_inhibit_1;
				b_FD3E_3 = nzw((w_40C6A >> 5) & 1);
				b_FD3E_4 = nzw((w_40C6A >> 7) & 1);
				break;
			case 3:
				b_FD3E_2 = vls_down_sample_inhibit_2;
				b_FD3E_3 = nzw((w_40DD8 >> 5) & 1);
				b_FD3E_4 = nzw((w_40DD8 >> 7) & 1);
				break;
			}
			if (*c_6CB1C[i].p10 == 5) {
				if (!b_FD3E_2) {
					if (b_FD3E_3) {
						switch (i) {
						case 0: if (!vls_up_sample_inhibit_1) vls_up_sample_1 = adc_v_ls_up_1 & 0x03FF; break;
						case 1: if (!vls_up_sample_inhibit_2) vls_up_sample_2 = adc_v_ls_up_2 & 0x03FF; break;
						case 2: if (!vls_down_sample_inhibit_1) vls_down_sample_1 = adc_v_ls_down_1 & 0x03FF; break;
						case 3: if (!vls_down_sample_inhibit_2) vls_down_sample_2 = adc_v_ls_down_2 & 0x03FF; break;
						}
						*c_6CB1C[i].p18 = absdiff_u16(*c_6CB1C[i].p8, *c_6CB1C[i].p14);
						if (*c_6CB1C[i].p18 < *c_6CB1C[i].p1A) {
							if ((s = sub_u16_s16_sat(*c_6CB1C[i].p12, (*c_6CB1C[i].p14 + *c_6CB1C[i].p8) >> 1)) >= 0) {
								if (*c_6CB1C[i].p12 > *c_6CB1C[i].p14)
									*c_6CB1C[i].p16 = muldiv_u16_sat(0x15E0, s,
										sub_u16_sat(0x03DB, add_u16_sat(*c_6CB1C[i].p12, mul_u16_shr14_sat(s, 0x0793))));
								else
									*c_6CB1C[i].p16 = 0;
								*c_6CB1C[i].p32 = f_515C2(*c_6CB1C[i].p16, 0, 0x00FF);
								switch (i) {
								case 0: w_40C6A |= 4; break;
								case 1: w_40DD8 |= 4; break;
								case 2: w_40C6A |= 8; break;
								case 3: w_40DD8 |= 8; break;
								}
								if (*c_6CB1C[i].p30) {
									(*c_6CB1C[i].p30)--;
#if SW_GEN >= 430064
									if (i == 0) v_40DC4 = r_ls_up_1;
									else if (i == 1) v_40F32 = r_ls_up_2;
									else if (i == 2) v_40DC6 = r_ls_down_1;
									else if (i == 3) v_40F34 = r_ls_down_2;
#endif
								} else if (i == 0 && !b_FD3C_0 && !flt_o2_heat_up_b1 && !flt_o2_up_bank1 AND69(!b_FD3C_14))
									lsh_diag(i);
								else if (i == 1 && !b_FD3C_1 && !flt_o2_heat_up_b2 && !flt_o2_up_bank2 AND69(!b_FD3C_15))
									lsh_diag(i);
								else if (i == 2 && !b_FD3C_2 && !flt_o2_heat_dn_b1 && !flt_o2_dn_bank1 AND69(!b_FD3E_0))
									lsh_diag(i);
								else if (i == 3 && !b_FD3C_3 && !flt_o2_heat_dn_b2 && !flt_o2_dn_bank2 AND69(!b_FD3E_1))
									lsh_diag(i);
								if (*c_6CB1C[i].p34 < 1)
									*c_6CB1C[i].p34 = 0;
								else
									(*c_6CB1C[i].p34)--;
							}
						}
						b_FD3E_3 = 0;
						q = (uint16)*c_6CB1C[i].p22 / 10;
						if (q <= *c_6CB1C[i].pC)
							*c_6CB1C[i].p1E = *c_6CB1C[i].pC - q;
						else
							*c_6CB1C[i].p1E = 1;
					}
					if (*c_6CB1C[i].p1E) {
						(*c_6CB1C[i].p1E)--;
					} else if (*c_6CB1C[i].pA < *c_6CB1C[i].p26 && f_51B12(*c_6CB1C[i].p0) <= *c_6CB1C[i].p4
						   && *c_6CB1C[i].p2 <= *c_6CB1C[i].p6) {
						b_FD3E_4 = 0;
						F36_START(i);
					} else if (*c_6CB1C[i].p24) {
						(*c_6CB1C[i].p24)--;
					} else if (*c_6CB1C[i].pA >= *c_6CB1C[i].p28 && f_51B12(*c_6CB1C[i].p0) <= *c_6CB1C[i].p4
						   && *c_6CB1C[i].p2 <= *c_6CB1C[i].p6) {
						b_FD3E_4 = 1;
						F36_START(i);
					} else if (*c_6CB1C[i].p2E) {
						(*c_6CB1C[i].p2E)--;
					} else {
						b_FD3E_4 = 1;
						F36_START(i);
					}
				}
			} else {
				F36_RESET(i);
			}
			switch (i) {
			case 0: t_40C6A.b4 = b_FD3E_3; t_40C6A.b6 = b_FD3E_4; break;
			case 1: t_40DD8.b4 = b_FD3E_3; t_40DD8.b6 = b_FD3E_4; break;
			case 2: t_40C6A.b5 = b_FD3E_3; t_40C6A.b7 = b_FD3E_4; break;
			case 3: t_40DD8.b5 = b_FD3E_3; t_40DD8.b7 = b_FD3E_4; break;
			}
		}
	} else {
		F36_RESET(0); F36_RESET(1); F36_RESET(2); F36_RESET(3);
		z_40C6A.f4 = 0; z_40DD8.f4 = 0;
		z_40C6A.f6 = 0; z_40DD8.f6 = 0;
		z_40C6A.f2 = 0; z_40DD8.f2 = 0;
	}
}




void lsh_heater_fault_reset(void) /* 430069: 0x3AEC6; name inferred */
{
	if (!flag_eol_mode_active)
		return;
	if (flt_o2_heat_up_b1)
		b_FD40_9 = 1;
	else if (b_FD40_9) {
		b_FD40_9 = 0;
		lam_ch0_diag_state_reset();
	}
	if (flt_o2_heat_up_b2)
		b_FD40_10 = 1;
	else if (b_FD40_10) {
		b_FD40_10 = 0;
		lam_ch1_diag_state_reset();
	}
	if (flt_o2_heat_dn_b1)
		b_FD40_11 = 1;
	else if (b_FD40_11) {
		b_FD40_11 = 0;
		lam_ch2_diag_state_reset();
	}
	if (flt_o2_heat_dn_b2)
		b_FD40_12 = 1;
	else if (b_FD40_12) {
		b_FD40_12 = 0;
		lam_ch3_diag_state_reset();
	}
}


/* lsh_pwm_duty_store: for slot y_40402 (0-3) clamp *p to 3..0xFE and store it as a percentage of 0x100 (*p * 100 / 256) in
   v_40F96 / v_40F9A / v_40F9E / v_40FA2 */
#define PCT_SLOT(v) \
	if (*p < 3) \
		*p = 3; \
	else if (*p > 0xFE) \
		*p = 0xFE; \
	v = (uint16)(((uint32)((uint16)*p << 8) * 100) >> 16);
void lsh_pwm_duty_store(uint8 *p) /* 430069: 0x3B0EC; name inferred */
{
	switch (y_40402) {
	case 0: PCT_SLOT(v_40F96) break;
	case 1: PCT_SLOT(v_40F9A) break;
	case 2: PCT_SLOT(v_40F9E) break;
	case 3: PCT_SLOT(v_40FA2) break;
	}
}

/* lsh_pwm_slot_start: as lsh_pwm_duty_store, then start that slot: its run flag (b_FD40_15, b_FD42_0..2) set and its counter v_403FE..
   v_40401 loaded with 0, 25, 50 or 75 (the slots' phase offsets) */
void lsh_pwm_slot_start(uint8 *p) /* 430069: 0x3B1D0; name inferred */
{
	switch (y_40402) {
	case 0: PCT_SLOT(v_40F96) b_FD40_15 = 1; v_403FE = 0; break;
	case 1: PCT_SLOT(v_40F9A) b_FD42_0 = 1; v_403FF = 25; break;
	case 2: PCT_SLOT(v_40F9E) b_FD42_1 = 1; v_40400 = 50; break;
	case 3: PCT_SLOT(v_40FA2) b_FD42_2 = 1; v_40401 = 75; break;
	}
}


/* lam_ctrl_map_a, lam_ctrl_map_b: the same step for two table sets, called by lam_bank_ctrl_step with block-B record 1 (bank_b).
   After the n_engine x maf_hi8 axes: on (b_FDAE_10, b_FDAE_11) = (1,1) or (0,0) clear b_FDAE_15 and set
   lam_i = map * c_lam_fac_i_2 (b_FD40_5) or map * c_lam_fac_i_1, scaled by fac_lam_pu/256 when lv_lam_slow and fac_lam_pu < 0xFF,
   then lam_ramp_step_clamped(t, b_FDAE_10, p); on (1,0) or (0,1) set b_FDAE_15, count sum_p_jump, take map * c_lam_fac_p (same scaling)
   into lam_ramp_step_clamped without storing it, and copy b_FDAE_10 into b_FDAE_11. */
extern void lam_ramp_step_clamped(uint16 a, uint8 b, uint16 *p);
extern const uint8 c_nr_mes_vls_down; /* 430069: 0x70C2E */
extern const uint8 c_nr_mes_vls_up; /* 430069: 0x70C2F */

void lam_bank_ctrl_init_step(struct bank_b *p) /* 430069: 0x5BAAC; name inferred */
{
	uint8 i;
	uint16 t;

	if (p->lam_state_1 & 0x0020) {
		p->m_40CDA = sub_u16_s16_sat((uint16)p->vls_up << 7, (uint16)p->m_40D0A << 7);
		p->m_40D0A = p->vls_up;
		if (p->m_40D0B >= c_nr_mes_vls_up) {
			p->lam_bitword_1.b0 = 1;
			p->m_40D0B = 0;
		}
		p->m_40CDE[p->m_40D0B] = p->m_40CDA;
		if (p->lam_bitword_1.b0) {
			p->m_40CDC = 0;
			for (i = 0; i < c_nr_mes_vls_up; i++)
				p->m_40CDC += p->m_40CDE[i];
			p->drv1_vls_up_mmv = p->m_40CDC / c_nr_mes_vls_up;
		}
		p->m_40D0B++;
		p->drv1_vls_up_abs_max = 0;
		for (i = 0; i < c_nr_mes_vls_up; i++) {
			t = abs_s16_to_u16(p->m_40CDE[i]);
			if (t > p->drv1_vls_up_abs_max)
				p->drv1_vls_up_abs_max = t;
		}
	} else {
		p->m_40CDA = 0;
		p->m_40CDC = 0;
		p->drv1_vls_up_mmv = 0;
		p->drv1_vls_up_abs_max = 0;
		p->m_40D0A = 0;
		p->m_40D0B = 0;
		p->lam_bitword_1.b0 = 0;
	}
	if (cfg_cat_2bank_4o2 || cfg_cat_1bank_2o2) {
		if (p->lam_state_1 & 0x0040) {
			p->m_40CF2 = sub_u16_s16_sat((uint16)p->vls_down << 7, (uint16)p->m_40D0C << 7);
			p->m_40D0C = p->vls_down;
			if (p->m_40D0D >= c_nr_mes_vls_down) {
				p->lam_bitword_1.b1 = 1;
				p->m_40D0D = 0;
			}
			p->m_40CF6[p->m_40D0D] = p->m_40CF2;
			if (p->lam_bitword_1.b1) {
				p->m_40CF4 = 0;
				for (i = 0; i < c_nr_mes_vls_down; i++)
					p->m_40CF4 += p->m_40CF6[i];
				p->drv1_vls_down_mmv = p->m_40CF4 / c_nr_mes_vls_down;
			}
			p->m_40D0D++;
			p->drv1_vls_down_abs_max = 0;
			i = 0;
			goto max2_cond;
		} else {
			p->m_40CF2 = 0;
			p->m_40CF4 = 0;
			p->drv1_vls_down_mmv = 0;
			p->drv1_vls_down_abs_max = 0;
			p->m_40D0C = 0;
			p->m_40D0D = 0;
			p->lam_bitword_1.b1 = 0;
			return;
		}
	max2_body:
		t = abs_s16_to_u16(p->m_40CF6[i]);
		if (t > p->drv1_vls_down_abs_max)
			p->drv1_vls_down_abs_max = t;
		i++;
	max2_cond:
		if (i < c_nr_mes_vls_down)
			goto max2_body;
	}
}


void lam_adapt_ready_check(void) /* 430069: 0x5C9F0; name inferred */
{
	if (b_FDA8_8) {
		return;
	}
	if (lam_state_1_bank_1 & 2) {
		return;
	}
	if (lam_state_1_bank_2 & 2) {
		return;
	}
	if (v_40DAC) {
		return;
	}
	if (v_40F1A) {
		return;
	}
	v_40F50 = 0;
	v_40F51 = 0;
	v_40F52 = 0;
	v_40F53 = 0;
}



/* lam_bank_ramp_update (037 f37_492F0): two-bank ramp of BANK_B(k).ti_cop_cbk.  Per bank k (enable lv_cop_cdn_beg_1 / lv_cop_cdn_beg_2) the
 * curve position nr_ip_ti_cop_1 / nr_ip_ti_cop_2 (high byte = segment 1..5, low byte = fraction) selects two of the five
 * maps on the axes set from n_32 and maf_high_byte; the interpolated step goes to ov_ti_cop_1 / ov_ti_cop_2.  The ramp
 * value ti_cop_1 / ti_cop_2 rises by tab_dmap_bb_u8 steps up to it, ti_cop_step_2_add_1 / ti_cop_step_2_add_2 by c_ti_lgrd_cop_step_2 up to
 * ov_ti_cop_step_2_add, and the sum (optionally scaled by two near curves when knk_ad_ee_loaded) is the bank's ti_cop_cbk.
 * Below c_ti_lgrd_cop_step_2 .. c_ti_min_cop the bank is reset as in hw_init. */
extern uint16 nr_ip_ti_cop_1; /* 430069: 0x41180 */
extern uint16 nr_ip_ti_cop_2; /* 430069: 0x41182 */
extern uint16 ov_ti_cop_step_2_add; /* 430069: 0x41184 */
extern uint8 v_u8_41180, v_u8_41181, v_u8_41182, v_u8_41183;
extern const uint8 c_ti_dec_cop; /* 430069: 0x70D39 */
extern const uint8 c_ti_lgrd_cop_step_2; /* 430069: 0x70D3B */
extern const uint8 c_ti_min_cop; /* 430069: 0x70D3C */
extern const uint8 c_6CF38[], c_6CF44[], c_6D02C[], c_6D034[];

#define F44_RESET0() { \
	if (lv_cop_1) \
		t_cop_not_act_bank1 = 0; \
	ti_cop_1 = 0; ov_ti_cop_1 = 0; ti_cop_step_2_add_1 = 0; ctr_t_cop_step_2_1 = 0; BANK_B(0).ti_cop_cbk = 0; \
	lv_t_cop_step2_1 = 0; lv_ci_cop_step2_1 = 0; lv_cop_cdn_beg_1 = 0; lv_cop_1 = 0; lv_cd_cop_1 = 0; lv_ci_cop_1 = 0; }
#define F44_RESET1() { \
	if (lv_cop_2) \
		t_cop_not_act_bank2 = 0; \
	ti_cop_2 = 0; ov_ti_cop_2 = 0; ti_cop_step_2_add_2 = 0; ctr_t_cop_step_2_2 = 0; BANK_B(1).ti_cop_cbk = 0; \
	lv_t_cop_step2_2 = 0; lv_ci_cop_step2_2 = 0; lv_cop_cdn_beg_2 = 0; lv_cop_2 = 0; lv_cd_cop_2 = 0; lv_ci_cop_2 = 0; }
#define F44_SEG(dst, frac, m0, m1) { a = tab_map_u8(m0); dst = ((sint16)(tab_map_u8(m1) - a) * frac + (a << 8)) >> 4; }

void lam_bank_ramp_update(void) /* 430069: 0x44BA6; 430037: 0x492F0; name inferred */
{
	uint16 a;

	if (lv_cop_cdn_beg_1)
		nr_ip_ti_cop_1 = tab_curve_near_u16(c_6CF44, (uint8)iga_dif_1);
	if (lv_cop_cdn_beg_2)
		nr_ip_ti_cop_2 = tab_curve_near_u16(c_6CF44, (uint8)iga_dif_2);
	if ((lv_cop_cdn_beg_1 && !lv_cd_cop_1) || (lv_cop_cdn_beg_2 && !lv_cd_cop_2)) {
		tab_axis_x_u8(ldpm_n_32_4, n_32);
		tab_axis_y_u8(cal_ldpm_maf_11, maf_high_byte);
		if (lv_cop_cdn_beg_1) {
			switch (v_u8_41181) {
			case 1: F44_SEG(ov_ti_cop_1, nr_ip_ti_cop_1_lo_u8, ip_ti_cop_nr_1_1__n__maf, ip_ti_cop_nr_2_1__n__maf); break;
			case 2: F44_SEG(ov_ti_cop_1, nr_ip_ti_cop_1_lo_u8, ip_ti_cop_nr_2_1__n__maf, ip_ti_cop_nr_3_1__n__maf); break;
			case 3: F44_SEG(ov_ti_cop_1, nr_ip_ti_cop_1_lo_u8, ip_ti_cop_nr_3_1__n__maf, ip_ti_cop_nr_4_1__n__maf); break;
			case 4: F44_SEG(ov_ti_cop_1, nr_ip_ti_cop_1_lo_u8, ip_ti_cop_nr_4_1__n__maf, ip_ti_cop_nr_5_1__n__maf); break;
			case 5: ov_ti_cop_1 = tab_map_u8(ip_ti_cop_nr_5_1__n__maf) << 4; break;
			default: ov_ti_cop_1 = 0; break;
			}
		}
		if (lv_cop_cdn_beg_2) {
			switch (v_u8_41183) {
			case 1: F44_SEG(ov_ti_cop_2, nr_ip_ti_cop_2_lo_u8, ip_ti_cop_nr_1_2__n__maf, ip_ti_cop_nr_2_2__n__maf); break;
			case 2: F44_SEG(ov_ti_cop_2, nr_ip_ti_cop_2_lo_u8, ip_ti_cop_nr_2_2__n__maf, ip_ti_cop_nr_3_2__n__maf); break;
			case 3: F44_SEG(ov_ti_cop_2, nr_ip_ti_cop_2_lo_u8, ip_ti_cop_nr_3_2__n__maf, ip_ti_cop_nr_4_2__n__maf); break;
			case 4: F44_SEG(ov_ti_cop_2, nr_ip_ti_cop_2_lo_u8, ip_ti_cop_nr_4_2__n__maf, ip_ti_cop_nr_5_2__n__maf); break;
			case 5: ov_ti_cop_2 = tab_map_u8(ip_ti_cop_nr_5_2__n__maf) << 4; break;
			default: ov_ti_cop_2 = 0; break;
			}
		}
		if (lv_t_cop_step2_1 || lv_t_cop_step2_2)
			ov_ti_cop_step_2_add = tab_map_u8(ip_ti_add_cop_step_2__n__maf) << 4;
		else
			ov_ti_cop_step_2_add = 0;
	} else
		ov_ti_cop_step_2_add = 0;

	if (lv_cop_cdn_beg_1) {
		if (lv_cd_cop_1) {
			BANK_B(0).ti_cop_cbk = sub_u16_sat(BANK_B(0).ti_cop_cbk, (uint16)c_ti_dec_cop << 4);
			if (((uint16)c_ti_min_cop << 4) > BANK_B(0).ti_cop_cbk)
				F44_RESET0()
		} else {
			if (lv_ci_cop_1) {
				ti_cop_1 += tab_dmap_bb_u8((uint16)c_6CF38, (uint8)iga_dif_1, t_cop_not_act_bank1) << 1;
				if (ti_cop_1 > ov_ti_cop_1) {
					ti_cop_1 = ov_ti_cop_1;
					lv_ci_cop_1 = 0;
				}
			} else
				ti_cop_1 = ov_ti_cop_1;
			if (lv_t_cop_step2_1) {
				if (lv_ci_cop_step2_1) {
					ti_cop_step_2_add_1 += (uint16)c_ti_lgrd_cop_step_2 << 4;
					if (ti_cop_step_2_add_1 > ov_ti_cop_step_2_add) {
						ti_cop_step_2_add_1 = ov_ti_cop_step_2_add;
						lv_ci_cop_step2_1 = 0;
					}
				} else
					ti_cop_step_2_add_1 = ov_ti_cop_step_2_add;
			} else
				ti_cop_step_2_add_1 = 0;
			if (!knk_ad_ee_loaded)
				BANK_B(0).ti_cop_cbk = ti_cop_1 + ti_cop_step_2_add_1;
			else
				BANK_B(0).ti_cop_cbk = add_u16_sat(mul_u16_q15_sat(ti_cop_1 + ti_cop_step_2_add_1, tab_curve_near_u16(c_6D02C, (uint8)iga_dif_1)),
							    tab_curve_near_u16(c_6D034, (uint8)iga_dif_1));
			if (((uint16)c_ti_min_cop << 4) <= BANK_B(0).ti_cop_cbk)
				lv_cop_1 = 1;
			else if (lv_cop_1)
				F44_RESET0()
			else
				BANK_B(0).ti_cop_cbk = 0;
		}
	}
	if (lv_cop_cdn_beg_2) {
		if (lv_cd_cop_2) {
			BANK_B(1).ti_cop_cbk = sub_u16_sat(BANK_B(1).ti_cop_cbk, (uint16)c_ti_dec_cop << 4);
			if (((uint16)c_ti_min_cop << 4) > BANK_B(1).ti_cop_cbk)
				F44_RESET1()
		} else {
			if (lv_ci_cop_2) {
				ti_cop_2 += tab_dmap_bb_u8((uint16)c_6CF38, (uint8)iga_dif_2, t_cop_not_act_bank2) << 1;
				if (ti_cop_2 > ov_ti_cop_2) {
					ti_cop_2 = ov_ti_cop_2;
					lv_ci_cop_2 = 0;
				}
			} else
				ti_cop_2 = ov_ti_cop_2;
			if (lv_t_cop_step2_2) {
				if (lv_ci_cop_step2_2) {
					ti_cop_step_2_add_2 += (uint16)c_ti_lgrd_cop_step_2 << 4;
					if (ti_cop_step_2_add_2 > ov_ti_cop_step_2_add) {
						ti_cop_step_2_add_2 = ov_ti_cop_step_2_add;
						lv_ci_cop_step2_2 = 0;
					}
				} else
					ti_cop_step_2_add_2 = ov_ti_cop_step_2_add;
			} else
				ti_cop_step_2_add_2 = 0;
			if (!knk_ad_ee_loaded)
				BANK_B(1).ti_cop_cbk = ti_cop_2 + ti_cop_step_2_add_2;
			else
				BANK_B(1).ti_cop_cbk = add_u16_sat(mul_u16_q15_sat(ti_cop_2 + ti_cop_step_2_add_2, tab_curve_near_u16(c_6D02C, (uint8)iga_dif_2)),
							    tab_curve_near_u16(c_6D034, (uint8)iga_dif_2));
			if (((uint16)c_ti_min_cop << 4) <= BANK_B(1).ti_cop_cbk)
				lv_cop_2 = 1;
			else if (lv_cop_2)
				F44_RESET1()
			else
				BANK_B(1).ti_cop_cbk = 0;
		}
	}
}
