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
extern const uint16 c_lam_max;
extern const uint16 c_lam_min;
extern const uint16 c_lam_min_cp;
extern const uint16 c_maf_kgh_max_lsh_diag;           /* 430069: 0x7075C */
extern const uint16 c_r_ls_min_diag;                  /* 430069: 0x7081C */
extern const uint16 c_t_cur_dly_r_down_ls_mes_max;    /* 430069: 0x70858 */
extern const uint16 c_t_cur_dly_r_down_ls_mes_max_ma; /* 430069: 0x7085A */
extern const uint16 c_t_cur_dly_r_up_ls_mes_max;      /* 430069: 0x7085C */
extern const uint16 c_t_cur_dly_r_up_ls_mes_max_max;  /* 430069: 0x7085E */
extern const uint16 c_t_cur_off_down_ls;              /* 430069: 0x70866 */
extern const uint16 c_t_cur_off_up_ls;                /* 430069: 0x70868 */
extern const uint16 c_t_dly_reac_fsd_maf;             /* 430069: 0x70894 */
extern const uint16 c_t_maf_min_fsd;                  /* 430069: 0x708CA */
extern const uint16 c_temp_cur_on_down_ls_max;        /* 430069: 0x70934; name inferred */
extern const uint16 c_temp_cur_on_down_ls_min;        /* 430069: 0x70936 */
extern const uint16 c_temp_cur_on_up_ls_max;          /* 430069: 0x70938 */
extern const uint16 c_temp_cur_on_up_ls_min;          /* 430069: 0x7093A */
extern const uint16 c_lam_mv_dif_max_cp_1;            /* 430069: 0x70E64 */
extern const uint8 c_6D25C[];
extern const uint8 c_6D288[];
extern const uint8 c_6D2B4[];
extern const uint8 c_6D2E0[];
extern const uint8 c_lshpwm_min_diag;   /* 430069: 0x70BC3 */
extern const uint8 c_nr_r_fac_max;      /* 430069: 0x70C30 */
extern const uint8 c_nr_r_ls_diag_mes;  /* 430069: 0x70C31 */
extern const uint8 c_obd_vb_min;        /* 430069: 0x70C38 */
extern const uint8 c_r_fac_max;         /* 430069: 0x70C4B */
extern const uint8 c_sum_r_ls_mes_diag; /* 430069: 0x70C69 */
extern const uint8 c_t_cur_dly_ls_down; /* 430069: 0x70C7F */
extern const uint8 c_t_cur_dly_ls_up;   /* 430069: 0x70C80 */
extern const uint8 c_t_cur_on_down_ls;  /* 430069: 0x70C81 */
extern const uint8 c_t_cur_on_up_ls;    /* 430069: 0x70C82 */
extern uint16 x_u16_E37C, i_FD94, v_40C6A, ti_lam_1, ti_ad_fac_1, v_40DC8, v_40DCA, v_40DD8, ti_lam_2, ti_ad_fac_2, v_40F36;
extern uint16 v_40F38;
extern uint8 v_u8_arr_40C6A[], v_u8_arr_40DD8[];
extern volatile uint16 x_vol_u16_E378;

extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint16 limit_s16_signed(sint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

#if SW_VERSION == 430037
extern const uint16 c37_7078A;   /* upper limit of the mean */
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
    v_4073C = lam_cp;
    v_40728 = v_40740;
}

void lam_ti_update(uint16 k) /* 430069: 0x20B58; name inferred */
{
    ti_lam_1 = lam_limit(ti_lam_1, k);
    BANK_B(0).m_40C74 = lam_limit(BANK_B(0).m_40C74, k);
    BANK_B(0).m_40C8A = lam_limit(BANK_B(0).m_40C8A, k);
    BANK_B(0).m_40C88 = lam_limit(BANK_B(0).m_40C88, k);
    if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
        ti_lam_2 = lam_limit(ti_lam_2, k);
        BANK_B(1).m_40C74 = lam_limit(BANK_B(1).m_40C74, k);
        BANK_B(1).m_40C8A = lam_limit(BANK_B(1).m_40C8A, k);
        BANK_B(1).m_40C88 = lam_limit(BANK_B(1).m_40C88, k);
    }
}

void lsh_down_cur_timer(void) /* 430069: 0x3794C; name inferred */
{
    BANK_B(0).m_40D0E = 0;
    BANK_B(1).m_40D0E = 0;
    SETUP(v_40C6A, BANK_B(0).m_40DB4, i_FBC2, i_FBC3, BANK_B(0).m_40DCE, BANK_B(0).m_40DB8, BANK_B(0).m_40DBC, v_40DC8, BANK_B(0).m_40DB6, BANK_B(0).m_40DB5, i_FBC6, i_FBC7,
          BANK_B(0).m_40DCC, BANK_B(0).m_40DBA, BANK_B(0).m_40DBE, v_40DCA, BANK_B(0).m_40DB7, c_t_cur_on_down_ls, c_t_cur_off_down_ls)
    if (eol_test_mode == 2) {
        SETUP(v_40DD8, BANK_B(1).m_40DB4, i_FBCA, i_FBCB, BANK_B(1).m_40DCE, BANK_B(1).m_40DB8, BANK_B(1).m_40DBC, v_40F36, BANK_B(1).m_40DB6, BANK_B(1).m_40DB5, i_FBCE, i_FBCF,
              BANK_B(1).m_40DCC, BANK_B(1).m_40DBA, BANK_B(1).m_40DBE, v_40F38, BANK_B(1).m_40DB7, c_t_cur_on_down_ls, c_t_cur_off_down_ls)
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
#if SW_VERSION != 430037
    uint16 c;
    uint16 d;
    uint8 b;
#endif
    switch (k) {
    case 0:
        scratch_u32_vol_u16 = temp_mmv_sub_wall_up_1;
        x_u16_E37C = c_temp_cur_on_up_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_up_ls_max;
        lsh_diag_res_tmp = v_40DC8;
        p = &v_40F66;
#if SW_VERSION != 430037   /* 430069 also carries the per-bank debounce state */
        b = v_40DB0;
        c = v_40DC0;
        d = v_40DC4;
#endif
        break;
    case 1:
        scratch_u32_vol_u16 = teg_dew_acc_dn_b2;
        x_u16_E37C = c_temp_cur_on_up_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_up_ls_max;
        lsh_diag_res_tmp = v_40F36;
        p = &v_40F7E;
#if SW_VERSION != 430037   /* 430069 also carries the per-bank debounce state */
        b = v_40F1E;
        c = v_40F2E;
        d = v_40F32;
#endif
        break;
    case 2:
        scratch_u32_vol_u16 = temp_mmv_sub_wall_down_1;
        x_u16_E37C = c_temp_cur_on_down_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_down_ls_max;
        lsh_diag_res_tmp = v_40DCA;
        p = &v_40FA6;
#if SW_VERSION != 430037   /* 430069 also carries the per-bank debounce state */
        b = v_40DB1;
        c = v_40DC2;
        d = v_40DC6;
#endif
        break;
    case 3:
        scratch_u32_vol_u16 = teg_dew_acc_dn_b1;
        x_u16_E37C = c_temp_cur_on_down_ls_min;
        lam_cyl_ad_trim = c_temp_cur_on_down_ls_max;
        lsh_diag_res_tmp = v_40F38;
        p = &v_40FBE;
#if SW_VERSION != 430037   /* 430069 also carries the per-bank debounce state */
        b = v_40F1F;
        c = v_40F30;
        d = v_40DC6;
#endif
        break;
    }
#if SW_VERSION == 430037
    if (maf_kgh < c_maf_kgh_max_lsh_diag && p->b6 > c_lshpwm_min_diag && scratch_u32_vol_u16 > x_u16_E37C && scratch_u32_vol_u16 < lam_cyl_ad_trim) {
        if (p->n >= c_sum_r_ls_mes_diag) {
            p->w0E = div_u32_u16_sat(p->l08, c_sum_r_ls_mes_diag);
            if (p->w0E < c_r_ls_min_diag) {
                fmon_fault_type = 8;
                v_40C28 = c_r_ls_min_diag;
            } else if (p->w0E > c37_7078A) {
                fmon_fault_type = 8;
                v_40C28 = c37_7078A;
            } else
                v_40C28 = c37_7078A;
            switch (k) {
            case 0:
                b_FD3C_0 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(v_4110C, FLT_021);
                FLT_REPORT(FLT_021, c_6D25C, b_FDB4_5)
                v_40520 = p->w0E;
                v_40524 = v_40C28;
                break;
            case 1:
                b_FD3C_1 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(v_4110C, FLT_023);
                FLT_REPORT(FLT_023, c_6D288, b_FDB4_7)
                v_40548 = p->w0E;
                v_4054C = v_40C28;
                break;
            case 2:
                b_FD3C_2 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(v_4110C, FLT_025);
                FLT_REPORT(FLT_025, c_6D2B4, b_FDB4_9)
                v_40522 = p->w0E;
                v_40526 = v_40C28;
                break;
            case 3:
                b_FD3C_3 = 1;
                if (!fmon_fault_type)
                    FLT_CLR(v_4110C, FLT_027);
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
#else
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
                    if (fmon_fault_type)
                        b_FD3C_4 = 1;
                    else
                        FLT_CLR(v_4110C, FLT_021);
                    FLT_REPORT(FLT_021, c_6D25C, b_FDB4_5)
                    v_40520 = p->w08;
                    v_40524 = v_40C28;
                    break;
                case 1:
                    b_FD3C_1 = 1;
                    if (fmon_fault_type)
                        b_FD3C_5 = 1;
                    else
                        FLT_CLR(v_4110C, FLT_023);
                    FLT_REPORT(FLT_023, c_6D288, b_FDB4_7)
                    v_40548 = p->w08;
                    v_4054C = v_40C28;
                    break;
                case 2:
                    b_FD3C_2 = 1;
                    if (!fmon_fault_type)
                        FLT_CLR(v_4110C, FLT_025);
                    FLT_REPORT(FLT_025, c_6D2B4, b_FDB4_9)
                    v_40522 = p->w08;
                    v_40526 = v_40C28;
                    break;
                case 3:
                    b_FD3C_3 = 1;
                    if (!fmon_fault_type)
                        FLT_CLR(v_4110C, FLT_027);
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
#endif
}

/* lam_ctl_init: initialise the two knock/adaptation channel blocks at v_u8_arr_40C6A and v_u8_arr_40DD8 */
void lam_ctl_init(void) /* 430069: 0x59422; name inferred */
{
    i_FDA8 &= 0xFFE4;
    lam_bank_sel = 1;
    b_FD40_4 = 1;
    b_FD3E_15 = 0;
    b_FD3E_9 = 0;
    b_FD3E_11 = 0;
    b_FD3E_5 = 0;
    b_FD3E_12 = 0;
    b_FD3E_10 = 0;
    b_FD3E_6 = 0;
    b_FD3E_14 = 0;
    b_FD3E_13 = 0;
    v_40F4E = 0;
    v_40C34 = 0;
    v_40C30 = 0;
    v_40C32 = 0;
    maf_int_puc = 0;
    i_FDA6 = 0;
    cp_lam_adapt_err = OFS16_ZERO;
    BANK_B(0).m_40C6E = 0;
    BANK_B(0).m_40C70 = 0;
    BANK_B(0).m_40C70 |= 0x2000;
    BANK_B(0).m_40C7A = c_lam_max;
    BANK_B(0).m_40C78 = c_lam_min;
    BANK_B(0).m_40C76 = 0x0144;
    BANK_B(0).m_40D1B = 0;
    BANK_B(0).m_40D38 = 0;
    BANK_B(0).m_40D1D = 0;
    BANK_B(0).m_40D1C = 0;
    BANK_B(0).m_40D2F = 0;
    BANK_B(0).m_40C86 = 0x8000;
    ti_lam_1 = 0x8000;
    BANK_B(0).m_40C74 = 0x8000;
    BANK_B(0).m_40C8A = 0x8000;
    BANK_B(0).m_40C88 = 0x8000;
    BANK_B(0).m_40C80 = 0;
    BANK_B(0).m_40CD6 = 0;
    BANK_B(0).m_40CD8 = 0;
    BANK_B(0).m_40D48 = 0;
    BANK_B(0).m_40D4A = 0;
    BANK_B(0).m_40D36 = 0;
    BANK_B(0).m_40D34 = 0;
    BANK_B(0).m_40C84 = 0x1000;
    BANK_B(0).m_40D3A = 0;
    BANK_B(0).m_40D42 = 0x8000;
    BANK_B(0).m_40D40 = 0x8000;
    BANK_B(0).m_40D44 = 0x4000;
    BANK_B(0).m_40D3E = 0x8000;
    BANK_B(0).m_40CC2 = 0;
    BANK_B(0).m_40CB4 = 0;
    BANK_B(0).m_40CB6 = 0;
#if SW_VERSION == 430069
    v_40F54 = c_t_dly_reac_fsd_maf;
    v_40F56 = c_t_maf_min_fsd;
    b_FD40_3 = 0;
#endif
    BANK_B(0).m_40D25 |= 0x10;
    BANK_B(0).m_40CD4 = 0;
    BANK_B(1).m_40C6E = 0;
    BANK_B(1).m_40C70 = 0;
    BANK_B(1).m_40C70 |= 0x2000;
    BANK_B(1).m_40C7A = c_lam_max;
    BANK_B(1).m_40C78 = c_lam_min;
    BANK_B(1).m_40C76 = 0x0144;
    BANK_B(1).m_40D1B = 0;
    BANK_B(1).m_40D38 = 0;
    BANK_B(1).m_40D1D = 0;
    BANK_B(1).m_40D1C = 0;
    BANK_B(1).m_40D2F = 0;
    BANK_B(1).m_40C86 = 0x8000;
    ti_lam_2 = 0x8000;
    BANK_B(1).m_40C74 = 0x8000;
    BANK_B(1).m_40C8A = 0x8000;
    BANK_B(1).m_40C88 = 0x8000;
    BANK_B(1).m_40C80 = 0;
    BANK_B(1).m_40CD6 = 0;
    BANK_B(1).m_40CD8 = 0;
    BANK_B(1).m_40D48 = 0;
    BANK_B(1).m_40D4A = 0;
    BANK_B(1).m_40D36 = 0;
    BANK_B(1).m_40D34 = 0;
    BANK_B(1).m_40C84 = 0x1000;
    BANK_B(1).m_40D3A = 0;
    BANK_B(1).m_40D42 = 0x8000;
    BANK_B(1).m_40D40 = 0x8000;
    BANK_B(1).m_40D44 = 0x4000;
    BANK_B(1).m_40D3E = 0x8000;
    BANK_B(1).m_40CC2 = 0;
    BANK_B(1).m_40CB4 = 0;
    BANK_B(1).m_40CB6 = 0;
    BANK_B(0).m_40D2A.w = BANK_B(0).m_40D28 << 8;
    BANK_B(1).m_40D2A.w = BANK_B(1).m_40D28 << 8;
    BANK_B(1).m_40D25 |= 0x10;
    BANK_B(1).m_40CD4 = 0;
    if (!flag_eol_mode_active) {
        ti_ad_fac_1 = 0x8000;
        ti_ad_fac_2 = 0x8000;
    }
    vls_ini_check(v_u8_arr_40C6A);
    vls_ini_check(v_u8_arr_40DD8);
}

/* lam_bank_trim_clamp_step (037 f37_40F60): per-bank step over block B, banks 1..eol_test_mode (b_FD40_5 = bank 2), when flag_eol_mode_active.
   The bank's flag words m_40C6E / m_40C70 are worked on in i_FDAE / i_FDB0 and written back. With b_FDB0_8 and
   lam_diag_step_rdy, x_E33A inside the window of the two curves over v_4007F (430069: and the bank's b_FD3E_0 / b_FD3E_1
   clear) sets m_40C94 bit 13 and moves m_40CC0 toward m_40CBC by the fraction c_700F0, limited to c_70E7C..c_70E7E;
   otherwise bit 13 is cleared. */
extern bit b_FD40_5, b_FDB0_8;
#if SW_VERSION == 430069
extern bit b_FD3E_0, b_FD3E_1;
#endif
extern uint16 i_FDAE, i_FDB0, x_E33A;
extern uint8 v_4007F;
extern const uint16 c_700F0, c_70E7E, c_70E7C;
extern sint16 add_s16_sat(sint16 a, sint16 b);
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
                i_FDAE = p->m_40C6E;
                i_FDB0 = p->m_40C70;
            } else {
                p = bkb_40C6A;
                i_FDAE = p->m_40C6E;
                i_FDB0 = p->m_40C70;
            }
            if (b_FDB0_8 && lam_diag_step_rdy) {
                tab_axis_x_u8(TB_f5A376_1, v_4007F);
                if (tab_curve_u16(TB_f5A376_2) <= x_E33A && tab_curve_u16(TB_f5A376_3) >= x_E33A
#if SW_VERSION == 430069
                    && ((b_FD40_5 && !b_FD3E_1) || (!b_FD40_5 && !b_FD3E_0))
#endif
                    ) {
                    p->m_40C94 |= 0x2000;
                    p->m_40CC0 = clamp_s16(add_s16_sat(p->m_40CC0, mulfrac_s16(sub_s16_sat(p->m_40CBA.w.hi, p->m_40CC0), c_700F0)),
                                           c_70E7E, c_70E7C);
                } else
                    p->m_40C94 &= ~0x2000;
            } else
                p->m_40C94 &= ~0x2000;
            p->m_40C6E = i_FDAE;
            p->m_40C70 = i_FDB0;
        }
    }
}

void lam_ctl_limit(struct ch5c *p) /* 430069: 0x5C182; name inferred */
{
    uint16 v;
    if (i_FD94 & 0x0008) {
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
extern uint16 v_40C50, v_40C52, v_40C54, v_40C56, v_40C5C;
extern struct bank_b *v_40C68, *x_E35C;
extern uint16 x_E0E4;
extern volatile uint16 x_vol_u16_E33A;
extern uint32 v_u32_40F46, v_u32_40F4A;
extern uint16 v_40F46, v_40F4A, v_40F4C;
extern volatile uint16 v_40F48;
extern uint8 v_40433, v_40D12, v_40D16, v_40D20, v_40D27, v_40D28;
extern uint8 v_40E80, v_40E84, v_40E8E, v_40E95, v_40E96;
extern uint8 x_E33B;
extern uint16 i_FDAE, i_FDB0;
extern const uint16 c_700F8, c_700FA, c_700FC;
extern const uint16 c_70718, c_70732, c_7073E, c_70742, c_70778, c_707A2, c_70894, c_708CA;
extern const sint32 c_s32_70EAA, c_s32_70EAE;
extern const uint8 c_70CFF, c_70DAB, c_70DAE, c_70DBE;
extern bit b_FD3C_14, b_FD3C_15;
extern bit b_FD40_1, b_FD40_6;
extern bit b_FDA8_2, b_FDA8_9;
extern bit b_FDAE_3, b_FDAE_6, b_FDAE_14;
extern bit b_FDB0_1, b_FDB0_2, b_FDB0_8;
extern bit b_FDB2_3;
extern bit b_FDBC_14, b_FDBC_15;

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
extern uint32 f_51250(uint32 a, uint16 b, uint16 f);
extern uint16 f_51BD0(uint16 a, uint16 b);
extern uint16 f_511B6(uint16 a, uint16 b, uint16 c);
extern uint8 f_51C0A(uint16 a, uint16 b);
extern uint16 f_51838(uint16 a, uint16 b);
extern uint16 f_516E8(uint16 a, uint16 b);
extern sint32 f_51A3E(uint16 a, uint16 b);
extern sint32 f_510EC(sint32 a, sint32 b);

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
            v_40D12 = v_40D16;

        if (!flt_o2_heat_dn_b1 && flag_igk_on)
            lam_dn_o2_diag_bank(bkb_40C6A);
        else
            v_40D28 = v_40D27;

        if (eol_test_mode == 2) {
            if (!flt_o2_heat_up_b2 && flag_igk_on)
                lam_up_o2_diag_bank((bkb_40C6A + 1));
            else
                v_40E80 = v_40E84;

            if (!flt_o2_heat_dn_b2 && flag_igk_on)
                lam_dn_o2_diag_bank((bkb_40C6A + 1));
            else
                v_40E96 = v_40E95;
        }

        if (!lam_bank_sel)
            v_40D20 = v_40D12;
        else
            v_40E8E = v_40E80;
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
        i_FDAE = BANK_B(1).m_40C6E;
        i_FDB0 = BANK_B(1).m_40C70;
    } else {
        p = bkb_40C6A;
        q = &v_40F66;
        i_FDAE = BANK_B(0).m_40C6E;
        i_FDB0 = BANK_B(0).m_40C70;
    }

    if (flag_eol_mode_active) {
        b_FDAE_3 = lam_b3_ok();
        b_FDB0_1 = 0;
        lam_dn_o2_ready_chk(p);
        if (!opst_stop && (!lam_bank_sel || !flt_o2_up_bank2) && (lam_bank_sel || !flt_o2_up_bank1))
            lam_up_o2_ready_env(p);
        st = fuel_lam_closed_loop_step(p);

        if (!lam_bank_sel) {
            v_u32_40F4A = f_51250(v_u32_40F4A, x_E0E4, c_700FC);
            if (f_51BD0(x_E0E4, v_40F4C) < c_707A2) {
                b_FDA8_2 = 1;
            } else {
                b_FDA8_2 = 0;
                v_40F4C = x_E0E4;
                v_40F4A = 0x8000;
            }

            v_u32_40F46 = f_51250(v_u32_40F46, x_E33A, c_700FA);
            d = f_51BD0(x_E33A, v_40F48);
            if (d < c_70732) {
                b_FDA8_9 = 1;
            } else {
                b_FDA8_9 = 0;
                v_40F48 = x_vol_u16_E33A;
                v_40F46 = 0x8000;
            }
        }

        p->m_40CCA.l = f_51250(p->m_40CCA.l, p->m_40C8A, c_700F8);
        if (f_51BD0(p->m_40C8A, p->m_40CCA.w.hi) < c_70718) {
            p->m_40C94 |= 0x1000;
        } else {
            p->m_40C94 &= 0xEFFF;
            p->m_40CCA.w.hi = p->m_40C8A;
            p->m_40CCA.w.lo = 0x8000;
        }

        if (b_FDB0_4) {
            if (b_FDAE_6 && p->m_40D28 > c_70DAB && v_403E9 == 0) {
                if (lam_bank_sel)
                    b_FD3E_8 = 0;
                else
                    b_FD3E_7 = 0;
            } else if (v_40C32 == 0) {
                b_FD3E_8 = 0;
                b_FD3E_7 = 0;
            }
            if (!b_FD3E_7 && !b_FD3E_8)
                v_40C32 = 0;

            if (b_FDAE_6 && p->m_40D28 > c_70DBE) {
                if (lam_bank_sel) {
                    b_FD3E_10 = 0;
                    b_FD3E_12 = 0;
                } else {
                    b_FD3E_11 = 0;
                    b_FD3E_9 = 0;
                }
            } else if (v_40C34 >= c_70742) {
                b_FD3E_10 = 0;
                b_FD3E_11 = 0;
                b_FD3E_12 = 0;
                b_FD3E_9 = 0;
            }

            if (b_FDAE_6 && p->m_40D28 > c_70DAE) {
                if (lam_bank_sel)
                    b_FD3E_6 = 0;
                else
                    b_FD3E_5 = 0;
            } else if (v_40C30 >= c_7073E) {
                b_FD3E_6 = 0;
                b_FD3E_5 = 0;
            }

            if (lam_bank_sel) {
                if (!b_FD3E_8 && !b_FD3E_12 && !b_FD3E_10 && !b_FD3E_6)
                    b_FDB0_4 = 0;
            } else {
                if (!b_FD3E_7 && !b_FD3E_9 && !b_FD3E_11 && !b_FD3E_5)
                    b_FDB0_4 = 0;
            }
        }

        if (b_FDB0_8) {
            tab_axis_x_u16(VSEL(0x001D0E20UL, 0x001D0D52UL), x_E0E4);
            tab_axis_y_u8(VSEL(0x001D03B6UL, 0x001D037CUL), x_E33B);
            p->m_40D3B = tab_map_u8(VSEL(0x001E11A9UL, 0x001E0F2CUL));
            p->m_40D2A.w = f_511B6(p->m_40D2A.w, (uint16)p->m_40D28 << 8, v_40C5C);
            p->m_40D39 = f_51C0A(p->m_40D3B, p->m_40D2A.b.hi) + 0x80;

            tab_axis_x_u8(VSEL(0x001D07EBUL, 0x001D0752UL), p->m_40D39);
            v_40C56 = tab_curve_u16(VSEL(0x001E3D9CUL, 0x001E34E4UL)) + 0x8000;
            if (lam_diag_step_rdy)
                v_40C54 = tab_curve_u16(VSEL(0x001E3D84UL, 0x001E34CCUL)) + 0x8000;

            tab_axis_x_u16(VSEL(0x001D0CCAUL, 0x001D0BFCUL), maf_kgh);
            v_40C52 = tab_curve_u16(VSEL(0x001E20C4UL, 0x001E1DB6UL));
            if (lam_diag_step_rdy)
                v_40C50 = tab_curve_u16(VSEL(0x001E1ABCUL, 0x001E17F6UL));

            if (b_FD40_6)
                p->m_40CB8 = f_516E8(v_40C56, f_51838(v_40C52, p->m_40CC8));
            else
                p->m_40CB8 = 0;

            if (lam_diag_step_rdy) {
                p->m_40CBA.s = f_510EC(f_51A3E(v_40C54, v_40C50), p->m_40CBA.s);
                if (p->m_40CBA.s > c_s32_70EAA)
                    p->m_40CBA.s = c_s32_70EAA;
                else if (p->m_40CBA.s < c_s32_70EAE)
                    p->m_40CBA.s = c_s32_70EAE;
            }
        } else {
            p->m_40CB8 = 0;
            if ((lam_bank_sel && (flt_o2_heat_up_b2 || flt_o2_heat_dn_b2)) || (!lam_bank_sel && (flt_o2_heat_up_b1 || flt_o2_heat_dn_b1)))
                p->m_40CBE = 0;
        }

        if (v_40F4E > 0) {
            v_40F4E--;
            b_FD40_1 = 1;
        } else {
            b_FD40_1 = 0;
        }

#if SW_VERSION == 430069
        if (x_E33A < c_70778) {
            if (v_40F56 > 0) {
                v_40F56--;
            } else {
                b_FD40_3 = 1;
                v_40F54 = c_70894;
            }
        } else {
            v_40F56 = c_708CA;
            if (v_40F54 > 0 && b_FD40_3)
                v_40F54--;
            else
                b_FD40_3 = 0;
        }
#endif

        if (st == 1 && vanos_bank_a_state != 3) {
            if (!b_FD40_1 && (!opst_overrun || v_40433 >= c_70CFF) &&
                !b_FDA8_5 && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
                !flt_tps_plaus && !flt_maf_sensor && !flt_tco_plaus && !flt_crank_cam_sync && !b_FDB2_3 && !flt_tia_plaus &&
                vanos_bank_a_state != 3 &&
                !flt_cp_valve_stage && !b_FDC2_13 && !b_FDC2_15 && !flt_sa_valve_stage && !flt_cp_purge_flow && !flt_sa_flow_diag &&
                ((lam_bank_sel && !b_FDBC_15) || (!lam_bank_sel && !b_FDBC_14))
#if SW_VERSION == 430069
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

            if (p->m_40D2F != p->m_40D32) {
                p->m_40D32 = p->m_40D2F;
                lam_lch_avg_check(p);
                lam_lch_delta_check(p);
                lam_adapt_limits_update(p);
            }
        } else {
            lam_cat_mon_active = 0;
            b_FDB0_2 = 0;
        }
    } else {
        f_5C258(p, x_E0E4);
    }

    p->m_40C6E = i_FDAE;
    p->m_40C70 = i_FDB0;
}

/* lam_sensor_diag_step (430069: 0x59E68, 430037: 0x40A5E): per-bank lambda-adaptation enable, fault check, and timer update. */
extern const uint8 c_6D08E[];
extern uint8 v_4007F, v_40C5D;
extern uint16 x_E324, x_E33A;
extern const uint16 c_700D0, c_7070C, c_70744, c_70748, c_7074A, c_7076A, c_7076C, c_70800, c_70802, c_70816;
extern const uint8 c_70BBE, c_70BED, c_70BEE, c_70C41, c_70C42, c_70D2C, c_70DAA;
extern bit b_FD40_5;
extern bit b_FDB4_15;
extern bit b_FDB6_0, b_FDB6_4, b_FDB6_5, b_FDB6_9, b_FDB6_10;
extern void f_5039A(uint32 p, uint16 v);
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
        !b_FD2A_4 && vanos_bank_a_state != 3 && !flt_sa_flow_diag && !flt_sa_valve_stage && !flt_cp_purge_flow && !flt_tco_plaus) {
        BANK_B(0).m_40C70 |= 0x0100;
        BANK_B(1).m_40C70 |= 0x0100;
    } else {
        BANK_B(0).m_40C70 &= ~0x0100;
        BANK_B(1).m_40C70 &= ~0x0100;
        BANK_B(0).m_40C70 &= ~0x0200;
        BANK_B(1).m_40C70 &= ~0x0200;
    }

    if (v_4007F <= c_70BED && v_4007F >= c_70BEE &&
        x_vol_u16_E33A <= c_7076A && x_vol_u16_E33A >= c_7076C)
        b_FD40_6 = 1;
    else
        b_FD40_6 = 0;

    if (((BANK_B(0).m_40C70 | BANK_B(1).m_40C70) & 0x0100) == 0x0100) {
        f_5039A(VSEL(0x001D0BC0UL, 0x001D0B1CUL), x_E324);
        v_40C5D = tab_curve_u8_idx(VSEL(0x001D1F91UL, 0x001D1EBBUL));
    }

    for (i = 1, b_FD40_5 = 0; i <= eol_test_mode; i++, b_FD40_5 = 1) {
        if (b_FD40_5) {
            p = bkb_40C6A + 1;
            i_FDAE = p->m_40C6E;
            i_FDB0 = p->m_40C70;
        } else {
            p = bkb_40C6A;
            i_FDAE = p->m_40C6E;
            i_FDB0 = p->m_40C70;
        }

        if (b_FDAE_3 && scratch_bit5 &&
            (uint8)(p->m_40D2F - p->m_40D1B) >= c_70BBE
#if SW_VERSION == 430069
            && vb_adc_raw > c_obd_vb_min
#endif
        ) {
            if (c_70DAA > sub_u16_sat(p->m_40C90.b.hi, p->m_40C92.b.hi)) {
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
                    FLT_CLR(v_410E0, FLT_017);
                goto do_5bccc;
            }
            p->m_40D1B = p->m_40D2F - c_70BBE;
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
            p->m_40D1B = p->m_40D2F;
        skip_5bccc:;
        }

        if (!b_FD40_5 && b_FDB0_8) {
                if (flt_o2_dn_bank1 || flt_o2_dn_bank1 || b_FDC2_1 || b_FDC0_15 || b_FDC2_3) {
                    p->m_40CB8 = p->m_40CBA.s = p->m_40CBE = 0;
                    b_FDB0_8 = 0;
                    lam_diag_step_rdy = 0;
                }
                if (flt_o2_heat_up_b1 || b_FDB4_9 || flt_o2_up_bank1 || flt_o2_up_b1_diag || flt_o2_up_b1_stuck ||
                    b_FDBC_14 || flt_o2_heat_dn_b1 || b_FDB6_0 || b_FDB4_15 || b_FDB4_14 ||
                    !b_FDAE_6 || p->m_40D60 >= c_700D0 || (FMON(FLT_035).st & FMON_ST_CYCLED) ||
                    p->m_40DCA.w >= c_70816 || b_FDB6_4 || (teg_dew_energy_b1 >> 8) <= (uint16)c_70D2C) {
                    b_FDB0_8 = 0;
                    lam_diag_step_rdy = 0;
                }
        } else if (b_FDB0_8) {
                if (flt_o2_dn_bank2 || flt_o2_dn_bank2 || b_FDC2_2 || b_FDC2_0 || b_FDC2_4) {
                    p->m_40CB8 = p->m_40CBA.s = p->m_40CBE = 0;
                    b_FDB0_8 = 0;
                    lam_diag_step_rdy = 0;
                }
            if (flt_o2_heat_up_b2 || b_FDB4_11 || flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck ||
                b_FDBC_15 || flt_o2_heat_dn_b2 || b_FDB6_10 || b_FDB6_9 || b_FDB6_8 ||
                !b_FDAE_6 || p->m_40D60 >= c_700D0 || (FMON(FLT_044).st & FMON_ST_CYCLED) ||
                p->m_40DCA.w >= c_70816 || b_FDB6_5 || (teg_dew_energy_b2 >> 8) <= (uint16)c_70D2C) {
                b_FDB0_8 = 0;
                lam_diag_step_rdy = 0;
            }
        }

        if (b_FDAE_3 && !b_FDB0_4 && !scratch_bit1)
            p->m_40CC4 = add_u16_sat(p->m_40CC4, x_E324 >> 2);
        else
            p->m_40CC4 = 0;

        if (b_FDB0_8) {
            if (b_FDAE_3 && !scratch_bit1 && !b_FDAE_14 && !b_FDB0_4) {
                tab_axis_x_u8(TB_f5A376_1, v_4007F);
                if (tab_curve_u16(VSEL(0x001E2D52UL, 0x001E29D8UL)) > x_E33A &&
                    tab_curve_u16(VSEL(0x001E2D5EUL, 0x001E29E4UL)) < x_E33A &&
                    lam_mv_dif_cp > c_7070C) {
                    if (b_FDA8_2 && b_FDA8_9 && (p->m_40C94 & 0x1000) == 0x1000) {
                        if (p->m_40CC6 > c_70744) {
                            if (c_70800 > c_70802) {
                                if (p->m_40CB2 > c_70800)
                                    lam_diag_step_rdy = 0;
                                else if (p->m_40CB2 <= c_70802)
                                    lam_diag_step_rdy = 1;
                            } else {
                                lam_diag_step_rdy = 1;
                            }
                            p->m_40CB2 = add_u16_sat(p->m_40CB2, x_E349);
                            if (p->m_40CB2 > 0) {
                                if (++p->m_40D11 > c_70C42) {
                                    p->m_40D11 = 0;
                                    p->m_40CB2 = sub_u16_sat(p->m_40CB2, c_70C41);
                                }
                            }
                        } else {
                            lam_diag_step_rdy = 0;
                        }
                    } else {
                        lam_diag_step_rdy = 0;
                        p->m_40CB2 = 0;
                        p->m_40CC6 = 0;
                    }
                } else {
                    lam_diag_step_rdy = 0;
                    p->m_40CB2 = 0;
                }

                if (b_FDB0_5) {
                    if (p->m_40CC4 > c_7074A) {
                        b_FDB0_5 = 0;
                        p->m_40CC4 = 0xFFFF;
                    } else {
                        lam_diag_step_rdy = 0;
                    }
                } else {
                    if (p->m_40CC4 > c_70748) {
                        b_FDB0_8 = 1;
                    } else {
                        b_FDB0_8 = 0;
                        lam_diag_step_rdy = 0;
                    }
                }
            } else {
                b_FDB0_8 = 0;
                lam_diag_step_rdy = 0;
            }
        }

        if (!b_FDB0_8)
            p->m_40D2A.w = (uint16)p->m_40D28 << 8;
        if (!b_FDAE_8 && (uint8)(p->m_40D2F - p->m_40D38) >= 2)
            b_FDAE_8 = 1;

        p->m_40C6E = i_FDAE;
        p->m_40C70 = i_FDB0;
    }
}


/* lam_cat_monitor_fsm (037 f37_1EBCA): rear O2 / catalyst monitor state machine on current bank (v_40C68). */
#if SW_VERSION == 430037
extern uint32 add_u32_sat_v37(uint32 a, uint32 b);
extern uint16 f37_2DDA0(uint16 a, uint16 b);
#define F1E3B0_ADD_U32_SAT add_u32_sat_v37
#define F1E3B0_MUL_U16_SAT f37_2DDA0
#else
extern uint32 add_u32_sat(uint32 a, uint32 b);
extern uint16 mul_u16_sat(uint16 a, uint16 b);
#define F1E3B0_ADD_U32_SAT add_u32_sat
#define F1E3B0_MUL_U16_SAT mul_u16_sat
#endif
extern uint16 f_51B12(sint16 a);
extern uint16 f_51184(uint16 a, uint16 b);
extern void f_50060(uint32 tab, uint16 x);
extern uint8 f_50262(uint32 tab);
extern void f_50114(uint32 tab, uint16 x);
extern uint16 f_5022A(uint32 tab);
extern void lam_cat_osc_ratio_eval(void);
extern void lam_cat_osc_thresh_calc(void);
extern void f_2B46E(uint8 *a, const uint8 *b);

extern const uint8 c_70DB3, c_70DB4;
extern const uint16 c_70836, c_700D4;
extern uint16 x_E324;
extern uint8 v_410DA;
extern uint16 v_40508, v_4050A, v_40530, v_40532;
extern bit b_FDB0_2, b_FDB0_8, b_FDB0_10, b_FDB0_11;
extern bit b_FDAE_3, b_FDB4_12, b_FDB6_6;

#define F1E3B0_NMASK(n) ((uint16)~(1u << ((n) & 0x0F)))

#pragma c166cc swtab 6C58E
/* Catalyst efficiency monitor state machine. */
void lam_cat_monitor_fsm(void) /* 430069: 0x1E3B0 */
{
    struct bank_b *p = v_40C68;

    if (b_FDB0_2) {
        if (!lam_cat_mon_active) {
            p->m_40D68 = F1E3B0_ADD_U32_SAT(p->m_40D68, (uint32)f_51BD0(p->m_40C72.w, p->m_40C8A) * x_E324);
            if (p == bkb_40C6A) {
                f_50060(VSEL(0x001D075C, 0x001D06B5), p->m_40D28);
                p->m_40D70 = f_50262(VSEL(0x001D3CC3, 0x001D3AE8));
            } else {
                f_50060(VSEL(0x001D075C, 0x001D06B5), p->m_40D28);
                p->m_40D70 = f_50262(VSEL(0x001D3CC9, 0x001D3AEE));
            }
        }
        switch (p->m_40D26) {
        case 0:
            p->m_40C9E = 0;
            p->m_40CA0 = 0;
#pragma c166cc lzero
            p->m_40D68 = 0;
#pragma c166cc lzero off
            p->m_40D56 = 0;
            p->m_40D58 = 0;
            b_FDB0_11 = 0;
            p->m_40D6F = 0;
            if (!b_FDB0_8) {
                if (p->m_40D12 > c_70DB4) {
                    p->m_40C9E = p->m_40C9E + 1;
                    p->m_40D26 = 2;
                }
            } else {
                if (p->m_40D12 < c_70DB3) {
                    p->m_40D26 = 1;
                    p->m_40CA0 = p->m_40CA0 + 1;
                }
            }
            break;
        case 1:
            if (p->m_40D12 > c_70DB4) {
                p->m_40D26 = 4;
                p->m_40C9E = p->m_40C9E + 1;
                if (p->m_40D46 < 0)
                    p->m_40CB6 = f_51B12(p->m_40D46);
                else
                    p->m_40CB6 = 0;
            } else {
                p->m_40CA0 = p->m_40CA0 + 1;
            }
            break;
        case 2:
            if (p->m_40D12 < c_70DB3) {
                p->m_40D26 = 3;
                p->m_40CA0 = p->m_40CA0 + 1;
                if (p->m_40D46 > 0)
                    p->m_40CB4 = p->m_40D46;
                else
                    p->m_40CB4 = 0;
            } else {
                p->m_40C9E = p->m_40C9E + 1;
            }
            break;
        case 4:
            if (p->m_40D12 < c_70DB3) {
                if (p->m_40D46 > 0)
                    p->m_40CB4 = p->m_40D46;
                else
                    p->m_40CB4 = 0;
                if (!b_FDB0_10)
                    lam_cat_osc_ratio_eval();
                if (!lam_cat_mon_active)
                    lam_cat_osc_thresh_calc();
                p->m_40C9E = 0;
                p->m_40CA0 = 0;
                p->m_40D26 = 1;
                p->m_40CA0 = p->m_40CA0 + 1;
            } else {
                p->m_40C9E = p->m_40C9E + 1;
            }
            break;
        case 3:
            if (p->m_40D12 > c_70DB4) {
                if (p->m_40D46 < 0)
                    p->m_40CB6 = f_51B12(p->m_40D46);
                else
                    p->m_40CB6 = 0;
                if (!b_FDB0_10)
                    lam_cat_osc_ratio_eval();
                if (!lam_cat_mon_active)
                    lam_cat_osc_thresh_calc();
                p->m_40C9E = 0;
                p->m_40CA0 = 0;
                p->m_40D26 = 2;
                p->m_40C9E = p->m_40C9E + 1;
            } else {
                p->m_40CA0 = p->m_40CA0 + 1;
            }
            break;
        default:
            p->m_40D26 = 0;
        }

        if (!b_FDB0_11 && p->m_40D6C > 0) {
            switch (p->m_40D6F) {
            case 0:
                if (p->m_40D70 > p->m_40D6C)
                    p->m_40D6F = 1;
                else if (p->m_40D70 < p->m_40D6C)
                    p->m_40D6F = 2;
                else
                    b_FDB0_11 = 1;
                break;
            case 1:
                if (p->m_40D70 <= p->m_40D6C)
                    b_FDB0_11 = 1;
                break;
            case 2:
                if (p->m_40D70 >= p->m_40D6C)
                    b_FDB0_11 = 1;
                break;
            default:
                p->m_40D6F = 0;
            }
        }

        p->m_40D56 = f_51184(p->m_40D56,
            div_u32_u16_sat((uint32)F1E3B0_MUL_U16_SAT(absdiff_s16(p->m_40D70, p->m_40D6C), x_E324), 0x0050));
        p->m_40D58 = f_51184(p->m_40D58, p->m_40D70);
    } else {
        p->m_40D26 = 0;
    }

    if (b_FDB0_8) {
        if (p->m_40D12 < c_70DB3)
            b_FDB0_8 = 0;
    } else {
        if (p->m_40D12 > c_70DB4)
            b_FDB0_8 = 1;
    }

    if (p->m_40D5C > c_70836 && !lam_cat_mon_active) {
        lam_cat_mon_active = 1;
        f_50114(VSEL(0x001D0D64, 0x001D0C96), p->m_40D60);
        p->m_40CC8 = f_5022A(VSEL(0x001E2080, 0x001E1D72));
        b_FDAE_3 = 0;
        if (p->m_40D60 > c_700D4) {
            fmon_fault_type = 1;
        } else if (p == bkb_40C6A) {
            v_4110E &= F1E3B0_NMASK(FLT_028);
        } else {
            v_41110 &= F1E3B0_NMASK(FLT_038);
        }
        if (p == bkb_40C6A) {
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT_028), c_6D08E + 22 * FLT_028);
                b_FDB4_12 = fmon_fault_active;
                if (FMON(FLT_028).st & FMON_ST_TESTED)
                    v_410E2 &= F1E3B0_NMASK(FLT_028);
            } else {
                fmon_fault_type = 0;
            }
            v_410DA++;
            v_40508 = p->m_40D60;
            v_4050A = c_700D4;
        } else {
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT_038), c_6D08E + 22 * FLT_038);
                b_FDB6_6 = fmon_fault_active;
                if (FMON(FLT_038).st & FMON_ST_TESTED)
                    v_410E4 &= F1E3B0_NMASK(FLT_038);
            } else {
                fmon_fault_type = 0;
            }
            v_410DB++;
            v_40530 = p->m_40D60;
            v_40532 = c_700D4;
        }
    }
}
#pragma c166cc swtab off

/* lam_cat_monitor_step (037 f37_1E5B4): rear O2 / catalyst monitor enable & readiness conditions on current bank (v_40C68). */
extern uint16 f_51BFE(uint16 a, uint16 b);
extern void vanos_vls_diag_dispatch(void);

extern const uint16 c_70706, c_70716, c_70728, c_70730, c_70746, c_7074A;
extern const uint16 c_70790, c_707A0, c_70804, c_70806, c_70834;
extern const uint8 c_70C40, c_70C43;
extern uint32 x_u32_E1C0, x_u32_E1C4;
extern uint16 x_E1C0, x_E1C2, x_E1C4, x_E1C6;
extern uint16 v_410F8, v_410FA;
extern bit b_FDB2_3;
extern bit b_FDB6_0, b_FDBC_14;
extern bit b_FDB6_4, b_FDB4_15;
extern bit b_FDB6_10, b_FDBC_15;
extern bit b_FDB6_5, b_FDB6_9;
extern bit b_FDB0_1;

/* Top-level catalyst monitor window check and FSM dispatch. */
void lam_cat_monitor_step(void) /* 430069: 0x1DD90 */
{
    uint16 lo, hi;
    struct bank_b *p;

    p = v_40C68;
    i_FDAE = x_E1BE;
    i_FDB0 = p->m_40C94;

    if (flt_tps_plaus || flt_crank_sensor || flt_crank_cam_sync || b_FDB2_3 ||
        flt_tco_plaus || flt_maf_sensor || flag_vs_valid ||
        b_FDBA_3 || b_FDBA_4 || b_FDBA_5 || b_FDBA_6 || b_FDBA_7 || b_FDBA_8 ||
        b_FDC2_13 || b_FDC2_15 || flt_sa_valve_stage || flt_sa_flow_diag ||
        flt_knock_cyl1 || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6)
        scratch_bit2 = 1;

    if (p == bkb_40C6A) {
        if (!(scratch_bit2 || flt_o2_up_bank1 || flt_o2_up_b1_diag || flt_o2_up_b1_stuck ||
              b_FDB6_0 || flt_o2_heat_up_b1 || b_FDB4_5 || b_FDBC_14)) {
            if (flt_o2_dn_bank1 || flt_o2_heat_dn_b1 || b_FDB4_9 || b_FDB6_4 ||
                b_FDB4_14 || b_FDB4_15 || b_FDC2_1 || b_FDC0_15 || b_FDC2_3) {
                if (!lam_cat_mon_active) {
                    lam_cat_mon_active = 1;
                    b_FDAE_3 = 0;
                    v_410F8 &= VSEL(0xEFFF, 0xFEFF);
                }
            }
        } else {
            if (!lam_cat_mon_active) {
                lam_cat_mon_active = 1;
                b_FDAE_3 = 0;
                v_410F8 &= VSEL(0xEFFF, 0xFEFF);
            }
            if (!lam_diag_step_rdy) {
                lam_diag_step_rdy = 1;
                v_410F8 &= VSEL(0xBFFF, 0xFBFF);
            }
            if (!b_FDB0_10) {
                b_FDB0_10 = 1;
                v_410F8 &= VSEL(0x7FFF, 0xF7FF);
            }
        }
    } else {
        if (!(scratch_bit2 || flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck ||
              b_FDB6_10 || flt_o2_heat_up_b2 || b_FDB4_7 || b_FDBC_15)) {
            if (flt_o2_dn_bank2 || flt_o2_heat_dn_b2 || b_FDB4_11 || b_FDB6_5 ||
                b_FDB6_8 || b_FDB6_9 || b_FDC2_2 || b_FDC2_0 || b_FDC2_4) {
                if (!lam_cat_mon_active) {
                    lam_cat_mon_active = 1;
                    b_FDAE_3 = 0;
                    v_410FA &= VSEL(0xFFBF, 0xFFFB);
                }
            }
        } else {
            if (!lam_cat_mon_active) {
                lam_cat_mon_active = 1;
                b_FDAE_3 = 0;
                v_410FA &= VSEL(0xFFBF, 0xFFFB);
            }
            if (!lam_diag_step_rdy) {
                lam_diag_step_rdy = 1;
                v_410FA &= VSEL(0xFEFF, 0xFFEF);
            }
            if (!b_FDB0_10) {
                b_FDB0_10 = 1;
                v_410FA &= VSEL(0xFDFF, 0xFFDF);
            }
        }
    }

    if (p == bkb_40C6A) {
        x_u32_E1C4 = f_51250(x_u32_E1C4, x_E0E4, c_70790);
        if (f_51BD0(x_E0E4, x_E1C6) < c_707A0)
            scratch_bit0 = 1;
        else {
            scratch_bit0 = 0;
            x_E1C6 = x_E0E4;
            x_E1C4 = 0x8000;
        }

        x_u32_E1C0 = f_51250(x_u32_E1C0, x_E33A, c_70728);
        if (f_51BD0(x_E33A, x_E1C2) < c_70730)
            scratch_bit1 = 1;
        else {
            scratch_bit1 = 0;
            ((uint16 *)&x_u32_E1C0)[1] = x_vol_u16_E33A;
            x_E1C0 = 0x8000;
        }
    }

    p->m_40C9A.l = f_51250(p->m_40C9A.l, p->m_40C8A, c_70706);
    if (f_51BD0(p->m_40C8A, p->m_40C9A.w.hi) < c_70716)
        b_FDB0_0 = 1;
    else {
        b_FDB0_0 = 0;
        p->m_40C9A.w.hi = p->m_40C8A;
        p->m_40C9A.w.lo = 0x8000;
    }

    b_FDAE_3 = 1;
    if (scratch_bit0 && scratch_bit1 && b_FDB0_0) {
        if (p->m_40D66 > c_70746) {
            if (c_70804 > c_70806) {
                if (p->m_40CB0 > c_70804)
                    b_FDB0_1 = 0;
                else if (p->m_40CB0 <= c_70806)
                    b_FDB0_1 = 1;
            } else
                b_FDB0_1 = 1;

            p->m_40CB0 = f_51184(p->m_40CB0, x_E349);
            if (p->m_40CB0 > 0) {
                if (++p->m_40D10 > c_70C43) {
                    p->m_40D10 = 0;
                    p->m_40CB0 = f_51BFE(p->m_40CB0, c_70C40);
                }
            }
        } else
            b_FDB0_1 = 0;
    } else {
        b_FDB0_1 = 0;
        p->m_40CB0 = 0;
        p->m_40D66 = 0;
    }

    if ((p->m_40C6E & 5) == 1 && b_FDB0_1 && p->m_40D25 == 0 && !b_FDB0_4 &&
        p->m_40CC4 > c_7074A && p->m_40CB0 < c_70804
#if SW_VERSION != 430037
        && vb > c_obd_vb_min
#endif
       ) {
        f_50060(VSEL(0x001D066F, 0x001D0605), v_4007F);
        lo = f_5022A(VSEL(0x001E2D46, 0x001E29CC));
        hi = f_5022A(VSEL(0x001E2D3A, 0x001E29C0));
        if (hi > x_E33A && lo < x_E33A)
            b_FDB0_2 = 1;
        else
            b_FDB0_2 = 0;
    } else
        b_FDB0_2 = 0;

    if (!lam_cat_mon_active || !b_FDB0_10)
        lam_cat_monitor_fsm();

    if (!lam_diag_step_rdy && (p->m_40DA0 <= c_70834 || p->m_40D9E <= c_70834))
        vanos_vls_diag_dispatch();

    i_FDA6 = v_4011E;
    if (p == bkb_40C6A)
        b_FDA6_0 = b_FDB0_1;
    else
        b_FDA6_1 = b_FDB0_1;
    v_4011E = (uint8)i_FDA6;
    p->m_40C94 = i_FDB0;
    x_E1BE = i_FDAE;
}

/* lam_cat_osc_ratio_eval (037 f37_1F43E): pre-cat O2 sensor response-time / switching asymmetry diagnostic on current bank (v_40C68). */
extern uint16 muldiv_u32_norm(uint16 a, uint16 b, uint32 c);
extern const uint16 c_70832, c_70694, c_70696, c_70698, c_70A02, c_70A04;
extern const uint8 c_70DB6;
extern uint16 x_E1D4;
extern uint16 v_40588, v_4058A, v_40596, v_40598;
extern uint16 w_4050C, w_4050E, w_40514, w_40516;
extern uint16 w_40534, w_40536, w_4053C, w_4053E;

/* Evaluate post-cat O2 oscillation ratio and report catalyst fault. */
void lam_cat_osc_ratio_eval(void) /* 430069: 0x1EC24 */
{
    struct bank_b *p;

    p = v_40C68;
    if (p->m_40D5E < c_70832) {
        p->m_40D84 = f_51184(p->m_40D84, p->m_40CA0);
        p->m_40D86 = f_51184(p->m_40D86, p->m_40C9E);
        tab_axis_x_u8(TB_f1EC24_1, n_32);
        tab_axis_y_u16(TB_f1EC24_2, maf);
        p->m_40D88 = f_51184(
            f_51184(tab_map_u8(TB_f1EC24_3), mul_u16_q15_sat(p->m_40CB6, c_70694) >> 8),
            p->m_40D88);
        p->m_40D8A = f_51184(
            f_51184(tab_map_u8(TB_f1EC24_4), mul_u16_q15_sat(p->m_40CB4, c_70696) >> 8),
            p->m_40D8A);
        p->m_40CB4 = 0;
        p->m_40CB6 = 0;
#pragma c166cc zxind
        p->m_40D8C = muldiv_u32_norm(p->m_40D86, 0xFFFF, (uint32)p->m_40D8A << 8);
        p->m_40D8E = muldiv_u32_norm(p->m_40D84, 0xFFFF, (uint32)p->m_40D88 << 8);
#pragma c166cc zxind off
        p->m_40D5E++;
    } else {
        b_FDB0_10 = 1;
        if (p == bkb_40C6A + 1) {
            p->m_40D8E = mul_u16_q15_sat(p->m_40D8E, c_70698);
            p->m_40D8C = mul_u16_q15_sat(p->m_40D8C, c_70698);
        }
        if (p->m_40D8E <= c_70A02) {
            if (p->m_40D8C <= c_70A04) {
                if (p == bkb_40C6A)
                    v_4110E &= F1E3B0_NMASK(FLT_031);
                else
                    v_41110 &= F1E3B0_NMASK(FLT_041);
            } else {
                fmon_fault_type = 2;
            }
        } else if (p->m_40D8C <= c_70A04) {
            fmon_fault_type = 1;
        } else {
            fmon_fault_type = 4;
        }
        if (p == bkb_40C6A) {
            x_E1D4 = f_51184(BANK_B(0).m_40D8E >> 1, BANK_B(0).m_40D8C >> 1);
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT_031), c_6D08E + 22 * FLT_031);
                b_FDB4_15 = fmon_fault_active;
                if (FMON(FLT_031).st & FMON_ST_TESTED)
                    v_410E2 &= F1E3B0_NMASK(FLT_031);
            } else {
                fmon_fault_type = 0;
            }
            v_40588 = mul_u16_shr8_sat(p->m_40D8C, c_70DB6);
            v_4058A = mul_u16_shr8_sat(c_70A04, c_70DB6);
            w_4050C = p->m_40D8E;
            w_4050E = p->m_40D8C;
            w_40514 = c_70A02;
            w_40516 = c_70A04;
        } else {
            x_E1D6 = f_51184(BANK_B(1).m_40D8E >> 1, BANK_B(1).m_40D8C >> 1);
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT_041), c_6D08E + 22 * FLT_041);
                b_FDB6_9 = fmon_fault_active;
                if (FMON(FLT_041).st & FMON_ST_TESTED)
                    v_410E4 &= F1E3B0_NMASK(FLT_041);
            } else {
                fmon_fault_type = 0;
            }
            v_40596 = mul_u16_shr8_sat(p->m_40D8C, c_70DB6);
            v_40598 = mul_u16_shr8_sat(c_70A04, c_70DB6);
            w_40536 = p->m_40D8C;
            w_40534 = p->m_40D8E;
            w_4053E = c_70A04;
            w_4053C = c_70A02;
        }
    }
}

/* lam_cat_osc_thresh_calc (037 f37_1F6D8): per-cycle ratio diagnostic on current bank (v_40C68). */
extern const uint8 c_70C34, c_70C35, c_70C36;
extern bit b_FDB0_11;
extern uint16 tab_map_u16_idx(uint32 p);

/* Compute catalyst monitor oscillation threshold from load/temp maps. */
void lam_cat_osc_thresh_calc(void) /* 430069: 0x1EEBE */
{
    uint16 m;
    struct bank_b *p;

    p = v_40C68;
    p->m_40D6E = p->m_40D6C;
    if (p->m_40C9E != 0 || p->m_40CA0 != 0) {
#pragma c166cc zxind
        p->m_40D6C = div_u32_u16_sat((uint32)p->m_40D58, add_u16_sat(p->m_40C9E, p->m_40CA0));
#pragma c166cc zxind off
    } else {
        p->m_40D6C = 0xFF;
    }
    if (b_FDB0_11 && p->m_40D6C < c_70C35 && p->m_40D6C > c_70C36 &&
        absdiff_s16(p->m_40D6C, p->m_40D6E) < c_70C34) {
        tab_axis_x_u8_idx(TB_f1EEBE_1, v_4007F);
        tab_axis_y_u8_idx(TB_f1EEBE_2, x_E33B);
        if (cfg_trans_auto)
            m = tab_map_u16_idx(TB_f1EEBE_3);
        else
            m = tab_map_u16_idx(TB_f1EEBE_4);
        tab_axis_x_u16(TB_f1EEBE_5, ((union w32w *)&p->m_40D68)->w.hi);
        p->m_40D64 = div_frac_u16_sat(p->m_40D56, m);
#pragma c166cc zxind
        p->m_40D64 = div_u32_u16_sat((uint32)p->m_40D64, tab_curve_u8(TB_f1EEBE_6));
#pragma c166cc zxind off
        if (p->m_40D64 > 0x0200)
            p->m_40D64 = 0x0200;
        if (p->m_40D6E > 0)
            p->m_40D5C++;
        p->m_40D5A = add_u16_sat(p->m_40D5A, p->m_40D64);
        if (p->m_40D5C != 0)
            p->m_40D60 = p->m_40D5A / p->m_40D5C;
        else
            p->m_40D60 = 0xFF;
    }
    p->m_40D56 = 0;
    p->m_40D58 = 0;
#pragma c166cc lzero
    p->m_40D68 = 0;
#pragma c166cc lzero off
    b_FDB0_11 = 0;
    p->m_40D6F = 0;
}

extern const uint8 c_70D93;
extern volatile uint16 x_vol_u16_E378, x_vol_u16_E37C;
extern uint8 y_40402;
/* lsh_duty_calc (037 f37_3D2A8): compute battery-voltage-scaled O2 heater duty cycle for slot y_40402
   (upstream < 2 vs downstream >= 2), using (c_70D93 / vb_adc_raw)^2 * curve(teg_dew_temp_est + 0x80), clamped to 0xFF. */
uint8 lsh_duty_calc(void) /* 430069: 0x3B020; name inferred */
{
#pragma c166cc lshr16z
	x_vol_u16_E378 = div_u32_u16_sat((uint32)c_70D93 << 8, vb_adc_raw);
	if (y_40402 < 2) {
		tab_axis_x_u8(VSEL(0x001D0808UL, 0x001D076FUL), (uint8)(teg_dew_temp_est + 0x80));
		x_vol_u16_E37C = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)x_vol_u16_E378, x_vol_u16_E378),
			tab_curve_u8(VSEL(0x001E02A3UL, 0x001E00CEUL))) >> 16);
	} else {
		tab_axis_x_u8(VSEL(0x001D0801UL, 0x001D0768UL), (uint8)(teg_dew_temp_est + 0x80));
		x_vol_u16_E37C = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)x_vol_u16_E378, x_vol_u16_E378),
			tab_curve_u8(VSEL(0x001E029DUL, 0x001E00C8UL))) >> 16);
	}
#pragma c166cc lshr16z off
	if (x_vol_u16_E37C < 0x00FF)
		return (uint8)x_vol_u16_E37C;
	return 0xFF;
}

#if SW_VERSION == 430069
/* lsh_duty_vb_scale (430069 only): battery-voltage-scale a given O2 heater duty cycle a by (c_70D93 / vb_adc_raw)^2, clamped to 0xFF. */
uint8 lsh_duty_vb_scale(uint8 a) /* 430069: 0x3B45C; name inferred */
{
	uint16 r, t;
	r = div_u32_u16_sat((uint32)c_70D93 << 8, vb_adc_raw);
#pragma c166cc lshr16z
	t = (uint16)(mul_u32_u16_sat(mul_u32_u16_sat((uint32)r, r), a) >> 16);
#pragma c166cc lshr16z off
	if (t < 0x00FF)
		return (uint8)t;
	return 0xFF;
}
#endif

extern const uint8 c_70BB6, c_70BB7, c_70BB8;
extern uint8 f_51174(uint8 a, uint8 b), sub_u8_sat(uint16 a, uint16 b);
extern bit b_FD40_5, b_FDA8_1, b_FDAE_10, b_FDAE_11, b_FDAE_15;
extern const uint8 c_70D96, c_70D99, c_70D9A, c_70D9D, c_70DA3, c_70DBD;
extern bit b_FD3C_14, b_FD3C_15, b_FDAE_6;

/* lam_up_o2_ready_env (037 f37_428C8): per-bank upstream O2 sensor readiness and min/max envelope
   tracking (m_40C90/m_40C92 filtered via f_511B6, bounds m_40D17/m_40D18). */
uint16 lam_up_o2_ready_env(struct bank_b *p) /* 430069: 0x5BD0C; name inferred */
{
#if SW_VERSION == 430069
	uint8 skip;
#endif
	uint8 ret = 0;
	uint8 x = p->m_40D12;
#if SW_VERSION == 430069
#pragma c166cc bitwb
	if (p == bkb_40C6A)
		skip = b_FD3C_14;
	else
		skip = b_FD3C_15;
#pragma c166cc bitwb off
	if (skip == 0) {
#endif
		if (!scratch_bit5 && b_FD40_14 && (x > c_70D9D || x < c_70D99))
			i_FDAE |= 0x0220;
		if (scratch_bit5 && (x < p->m_40D17 || x > p->m_40D18) && b_FDAE_3) {
			if (x < p->m_40D17) {
				p->m_40C92.w = f_511B6(p->m_40C92.w, (uint16)x << 8, (uint16)c_70DA3 << 6);
				p->m_40D17 = f_51174(p->m_40C92.b.hi, c_70DBD);
			} else {
				p->m_40C90.w = f_511B6(p->m_40C90.w, (uint16)x << 8, (uint16)c_70DA3 << 6);
				p->m_40D18 = sub_u8_sat(p->m_40C90.b.hi, c_70DBD);
			}
			if (p->m_40D17 >= p->m_40D18) {
				p->m_40D18 = ((uint16)p->m_40C90.b.hi + (uint16)p->m_40C92.b.hi) >> 1;
				p->m_40D17 = p->m_40D18;
			}
			ret = 1;
		}
#if SW_VERSION == 430069
	} else {
		i_FDAE |= 0x0220;
	}
#endif
	return ret;
}

/* lam_dn_o2_ready_chk (037 f37_42998): per-bank downstream O2 sensor readiness check (sets b_FDAE_6). */
void lam_dn_o2_ready_chk(struct bank_b *p) /* 430069: 0x5BE12; name inferred */
{
#if SW_VERSION == 430069
	uint8 skip;
#pragma c166cc bitwb
	if (p == bkb_40C6A)
		skip = b_FD3E_0;
	else
		skip = b_FD3E_1;
#pragma c166cc bitwb off
	if (skip == 0) {
#endif
		if (!b_FDAE_6 && b_FD40_13 && (p->m_40D28 > c_70D9A || p->m_40D28 < c_70D96))
			b_FDAE_6 = 1;
#if SW_VERSION == 430069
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
				t = (uint16)tab_map_u8(TB_f5BE52_1) * c_70BB7;
			else
				t = (uint16)tab_map_u8(TB_f5BE52_2) * c_70BB6;
			if (b_FDA8_1 && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			p->m_40C76 = t;
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
		} else {
			b_FDAE_15 = 1;
			p->m_40D2F++;
			t = (uint16)tab_map_u8(TB_f5BE52_3) * c_70BB8;
			if (b_FDA8_1 && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
			b_FDAE_11 = 1;
		}
	} else if (!b_FDAE_11) {
		b_FDAE_15 = 0;
		if (b_FD40_5)
			t = (uint16)tab_map_u8(TB_f5BE52_1) * c_70BB7;
		else
			t = (uint16)tab_map_u8(TB_f5BE52_2) * c_70BB6;
		if (b_FDA8_1 && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		p->m_40C76 = t;
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
	} else {
		b_FDAE_15 = 1;
		p->m_40D2F++;
		t = (uint16)tab_map_u8(TB_f5BE52_4) * c_70BB8;
		if (b_FDA8_1 && fac_lam_pu < 0xFF)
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
				t = (uint16)tab_map_u8(TB_f5BFEA_1) * c_70BB7;
			else
				t = (uint16)tab_map_u8(TB_f5BFEA_2) * c_70BB6;
			if (b_FDA8_1 && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			p->m_40C76 = t;
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
		} else {
			b_FDAE_15 = 1;
			p->m_40D2F++;
			t = (uint16)tab_map_u8(TB_f5BFEA_3) * c_70BB8;
			if (b_FDA8_1 && fac_lam_pu < 0xFF)
				t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
			lam_ramp_step_clamped(t, 1, (uint16 *)p);
			b_FDAE_11 = 1;
		}
	} else if (!b_FDAE_11) {
		b_FDAE_15 = 0;
		if (b_FD40_5)
			t = (uint16)tab_map_u8(TB_f5BFEA_1) * c_70BB7;
		else
			t = (uint16)tab_map_u8(TB_f5BFEA_2) * c_70BB6;
		if (b_FDA8_1 && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		p->m_40C76 = t;
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
	} else {
		b_FDAE_15 = 1;
		p->m_40D2F++;
		t = (uint16)tab_map_u8(TB_f5BFEA_4) * c_70BB8;
		if (b_FDA8_1 && fac_lam_pu < 0xFF)
			t = mulfrac_u16(t, (uint16)fac_lam_pu << 8);
		lam_ramp_step_clamped(t, 0, (uint16 *)p);
		b_FDAE_11 = 0;
	}
}

extern bit b_FDAE_12;
extern uint16 x_E324, x_E0E4;
extern uint8 x_E33B;
extern sint16 mul_s16_q15_sat(sint16 a, uint16 b);

/* lam_adapt_target_upd (037 438DE): per-bank lambda/trim adaptation target and offset update */
void lam_adapt_target_upd(struct bank_b *p, uint8 k) /* 430069: 0x5CD9E; name inferred */
{
	uint16 r;
	uint16 old;

	if (b_FDAE_12) {
		p->m_40D40 = 0x8000;
		if (p == bkb_40C6A)
			p->m_40D42 = r = v_40C38;
		else
			p->m_40D42 = r = v_40C3A;
	} else {
		p->m_40D42 = 0x8000;
		if (p == bkb_40C6A)
			p->m_40D40 = r = v_40C3C;
		else
			p->m_40D40 = r = v_40C3E;
	}
	BANK_B(0).m_40D44 = 0x4000;
	BANK_B(1).m_40D44 = 0x4000;
	if (b_FDB0_4 && !scratch_bit1) {
		tab_axis_x_u16(TB_f5CD9E_1, x_E324);
		if (p == bkb_40C6A) {
			if (b_FD3E_7)
				BANK_B(0).m_40D44 = tab_curve_u16(TB_f5CD9E_2);
			else if (b_FD3E_9 || b_FD3E_11)
				BANK_B(0).m_40D44 = tab_curve_u16(TB_f5CD9E_3);
			else if (b_FD3E_5)
				BANK_B(0).m_40D44 = tab_curve_u16(TB_f5CD9E_4);
		} else {
			if (b_FD3E_8)
				BANK_B(1).m_40D44 = tab_curve_u16(TB_f5CD9E_2);
			else if (b_FD3E_12 || b_FD3E_10)
				BANK_B(1).m_40D44 = tab_curve_u16(TB_f5CD9E_3);
			else if (b_FD3E_6)
				BANK_B(1).m_40D44 = tab_curve_u16(TB_f5CD9E_4);
		}
	}
	if (k == 1) {
		p->m_40D46 = p->m_40D3E - 0x8000;
		p->m_40D48 = 0;
		p->m_40CC2 = sat_s32_s16((sint32)(sint16)p->m_40CB8 + (sint32)((sint16)p->m_40CBA.w.hi >> 2) + (sint32)(p->m_40CBE >> 2));
		tab_axis_x_u16(TB_f5CD9E_5, x_E0E4);
		tab_axis_y_u8(TB_f5CD9E_6, x_E33B);
		p->m_40CC2 = mul_s16_q15_sat(p->m_40CC2, tab_map_u16(TB_f5CD9E_7));
		p->m_40D3E = add_u16_s16_sat(0x8000, sat_s32_s16((sint32)(sint16)p->m_40CC2 + (sint32)(sint16)(p->m_40D44 - 0x3FFF) +
							     (sint32)(sint16)(r - 0x8000)));
		if (!b_FDAE_10) {
			if (p->m_40D3E >= 0x8000) {
				p->m_40D4A = 0;
				p->m_40D3E = 0x8000;
			} else {
				p->m_40D4A = absdiff_u16(p->m_40D3E, 0x8000) >> 7;
			}
		} else {
			if (p->m_40D3E < 0x8000) {
				p->m_40D4A = 0;
				p->m_40D3E = 0x8000;
			} else {
				p->m_40D4A = (p->m_40D3E - 0x8000) >> 7;
			}
		}
	} else {
		old = p->m_40D3E;
		p->m_40D3E = add_u16_s16_sat(0x8000, sat_s32_s16((sint32)(sint16)p->m_40CC2 + (sint32)(sint16)(p->m_40D44 - 0x3FFF) +
							     (sint32)(sint16)(r - 0x8000)));
		if ((old <= 0x8000 && p->m_40D3E > 0x8000) || (old > 0x8000 && p->m_40D3E <= 0x8000))
			p->m_40D4A = 0;
		else
			p->m_40D4A = absdiff_u16(p->m_40D3E, 0x8000) >> 7;
	}
}

static inline bit nzw(uint16 x) { return x != 0; }
extern uint16 v_40720;
extern uint8 v_40F50;
/* lam_dn_o2_diag_bank: per-bank check over a block-B bank (p = &BANK_B(0) or &BANK_B(1)), called from f_59830 for each bank.
   Bank 1 reports FLT_039, bank 0 FLT_029; x_E316 collects a per-bank step code (bank 1 in the high nibble). */
extern const uint8 c_70A79, c_70AC4, c_70C32, c_70C38, c_70D9F, c_70DB8, c_70DBC, c_70DC0;
extern const uint16 c_7077E, c_70818, c_7081E, c_70920, c_70752;
extern uint16 x_E316, x_E33A;
extern const uint8 c_6D3E8[], c_6D30C[];
extern bit b_FD2C_12, b_FD3C_2, b_FD3C_3, b_FD3E_0, b_FD3E_1, b_FD42_6, b_FD46_7, b_FD78_6, b_FDA0_6, b_FDB4_13,
	b_FDB6_7, b_FDB6_13, b_FDB6_14, b_FDB6_15, b_FDB8_0, b_FDB8_1, b_FDB8_2, b_FDB8_3;
#define B395_1          (p == bkb_40C6A + 1)
#define B395_0          (p == bkb_40C6A)
#define B395_ST5        (B395_0 ? (v_40FA9 == 5 ? (uint8)1 : (uint8)0) : (v_40FC1 == 5 ? (uint8)1 : (uint8)0))
#define B395_STEP(c)    x_E316 |= B395_1 ? (c) << 12 : (c) << 8
#define B395_DEC(p)     if (p->m_40CD4 >= 1) p->m_40CD4--; else p->m_40CD4 = 0
#define B395_INH        (opst_puc || flt_maf_sensor || flt_cp_valve_stage || b_FDB6_14 || b_FDB6_15 || b_FDB8_0 || b_FDB8_1 || b_FDB8_2 || b_FDB8_3)
#if SW_VERSION == 430069
#define B395_FBD5       && vb_adc_raw > c_70C38
#define B395_ST5A       (B395_ST5 && vb_adc_raw > c_70C38)
#define B395_HI         c_70DC0
#define B395_CLR        if (B395_1) b_FD3E_1 = 0; else b_FD3E_0 = 0
#define B395_RESET1 \
	if (!b_FD3C_3) { \
		v_40FC5 = 0; v_40FCC = 0; v_40FCE = 0; v_40FD0 = 0; v_40FD2 = 0; v_40FC6 = 0; v_40FD4 = 0; \
		BANK_B(1).m_40DB3 = c_70C32; BANK_B(1).m_40DC2 = BANK_B(1).m_40DCA.w; BANK_B(1).m_40DB1 = 0; \
	}
#define B395_RESET0 \
	if (!b_FD3C_2) { \
		v_40FAD = 0; v_40FB4 = 0; v_40FB6 = 0; v_40FB8 = 0; v_40FBA = 0; v_40FAE = 0; v_40FBC = 0; \
		BANK_B(0).m_40DB3 = c_70C32; BANK_B(0).m_40DC2 = BANK_B(0).m_40DCA.w; BANK_B(0).m_40DB1 = 0; \
	}
#else
/* 430037: no supply-voltage gate, no b_FD3E_0/1 state, and a shorter reset of the bank records.
   v37_* and c37_* names take native 430037 addresses without v37-addrs.json remapping. */
extern uint8 v37_40F00, v37_40EF0;
extern uint16 v37_40EFC, v37_40EFE, v37_40F02, v37_40EEC, v37_40EEE, v37_40EF2;
extern const uint8 c37_70CAB;
#define B395_HI         c37_70CAB
#define B395_FBD5
#define B395_ST5A       (B395_0 ? (v_40FA9 == 5 ? 1 : 0) : (v_40FC1 == 5 ? 1 : 0))
#define B395_CLR
#define B395_RESET1 \
	{ v37_40F00 = 0; v37_40EFC = 0; v37_40EFE = 0; v37_40F02 = 0; BANK_B(1).m_40DB3 = c_70C32; }
#define B395_RESET0 \
	{ v37_40EF0 = 0; v37_40EEC = 0; v37_40EEE = 0; v37_40EF2 = 0; BANK_B(0).m_40DB3 = c_70C32; }
#endif
/* lam_up_o2_diag_bank: per-bank upstream O2 check over a block-B bank (p = &BANK_B(0) or &BANK_B(1)), called from f_59830.
   Bank 1 reports FLT_018, bank 0 FLT_014; x_E316 collects a per-bank step code (bank 1 in bits 4..7, bank 0 in 0..3). */
extern const uint8 c_70A7C, c_70AC7, c_70C33, c_70D9E, c_70DB9, c_70DBB, c_70DBF;
extern const uint16 c_706F6, c_706FA, c_706FE, c_7081A, c_70820, c_70922, c_70924;
extern const uint8 c_6D1C2[], c_6D21A[];
extern volatile uint16 ONES_FF1E;
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
#define B37F_ST5        (B395_0 ? (v_40F69 == 5 ? (uint8)1 : (uint8)0) : (v_40F81 == 5 ? (uint8)1 : (uint8)0))
#define B37F_STEP(c)    x_E316 |= B395_1 ? (c) << 4 : (c)
#define B37F_DEC_C(p)   if (p->m_40CD6 >= 1) p->m_40CD6--; else p->m_40CD6 = 0
#define B37F_DEC_D(p)   if (p->m_40CD8 >= 1) p->m_40CD8--; else p->m_40CD8 = 0
#if SW_VERSION == 430069
#define B37F_ST5A       (B37F_ST5 && vb_adc_raw > c_70C38)
#define B37F_CLR        if (B395_1) b_FD3C_15 = 0; else b_FD3C_14 = 0
#define B37F_RESET1 	if (!b_FD3C_1) { 		v_40F85 = 0; v_40F8C = 0; v_40F8E = 0; v_40F90 = 0; v_40F92 = 0; v_40F86 = 0; v_40F94 = 0; 		BANK_B(1).m_40DB2 = c_70C33; BANK_B(1).m_40DC0 = BANK_B(1).m_40DC8.w; BANK_B(1).m_40DB0 = 0; 	}
#define B37F_RESET0 	if (!b_FD3C_0) { 		v_40F6D = 0; v_40F74 = 0; v_40F76 = 0; v_40F78 = 0; v_40F7A = 0; v_40F6E = 0; v_40F7C = 0; 		BANK_B(0).m_40DB2 = c_70C33; BANK_B(0).m_40DC0 = BANK_B(0).m_40DC8.w; BANK_B(0).m_40DB0 = 0; 	}
#else
extern uint8 v37_40ED0, v37_40EC0;
extern uint16 v37_40ECC, v37_40ECE, v37_40ED2, v37_40EBC, v37_40EBE, v37_40EC2;
#define B37F_ST5A       (B395_0 ? (v_40F69 == 5 ? 1 : 0) : (v_40F81 == 5 ? 1 : 0))
#define B37F_CLR
#define B37F_RESET1 	{ v37_40ED0 = 0; v37_40ECC = 0; v37_40ECE = 0; v37_40ED2 = 0; BANK_B(1).m_40DB2 = c_70C33; }
#define B37F_RESET0 	{ v37_40EC0 = 0; v37_40EBC = 0; v37_40EBE = 0; v37_40EC2 = 0; BANK_B(0).m_40DB2 = c_70C33; }
#endif
void lam_up_o2_diag_bank(struct bank_b *p) /* 430069: 0x37FD8, 430037: 0x3ADCE; name inferred */
{
#if SW_VERSION == 430069
	uint8 had_flt;
#endif
	if (B395_0)
		x_E316 = 0;
	if (p->m_40D16 > c_70DB9) {
		B37F_DEC_C(p);
		B37F_DEC_D(p);
		if (B37F_ST5A) {
			if (B395_1) {
				x_E316 |= 0x0010;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_018, c_6D21A, c_70A7C, c_70AC7, flt_o2_up_bank2)
			} else {
				x_E316 |= 0x0001;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_014, c_6D1C2, c_70A7C, c_70AC7, flt_o2_up_bank1)
			}
		} else
			B37F_STEP(2);
		B37F_CLR;
		goto tail;
	}
	if (p->m_40D16 < c_70DBB) {
		B37F_DEC_C(p);
		if (p->m_40DC8.w < c_7081A && B37F_ST5 && p->m_40DB4 == 0
		    && (p->m_40C6E & 8) == 8 && (p->m_40C6E & 0x4000) == 0
		    && !B395_INH && x_E33A > c_7077E B395_FBD5) {
			if (p->m_40CD8 >= c_70922) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
					x_E316 |= 0x0030;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_018, c_6D21A, c_70AC7, c_70AC7, flt_o2_up_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
					x_E316 |= 0x0003;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_014, c_6D1C2, c_70AC7, c_70AC7, flt_o2_up_bank1)
				}
			} else {
				B37F_STEP(4);
				p->m_40CD8++;
			}
		} else if (((p->m_40C6E & 8) == 8 && (p->m_40C6E & 0x4000) == 0)
		           || (B395_0 ? !flt_o2_up_bank1 : !flt_o2_up_bank2)) {
			B37F_STEP(5);
			B37F_DEC_D(p);
		} else
			B37F_STEP(6);
		B37F_CLR;
	} else if (p->m_40D16 < c_70DBF && p->m_40D16 > c_70D9E) {
		B37F_DEC_D(p);
		if (p->m_40C6A.b9 && p->m_40DB4 == 0 B395_FBD5 && p->m_40DC8.w > c_70820) {
#if SW_VERSION == 430069
#pragma c166cc bitwb
			if (B395_1) {
				b_FD3C_15 = 1;
				B37F_RESET1;
				had_flt = flt_o2_up_bank2;
			} else {
				b_FD3C_14 = 1;
				B37F_RESET0;
				had_flt = flt_o2_up_bank1;
			}
#pragma c166cc bitwb off
			if (p->m_40C82.w > OFS16_ZERO) {
				p->m_40CAE = sub_u16_s16_sat(c_706FA, p->m_40C82.w) + OFS16_ZERO;
				p->m_40CAC = c_706FE;
			} else {
				p->m_40CAE = c_706FA;
				p->m_40CAC = sub_u16_s16_sat(c_706FE, p->m_40C82.w) + OFS16_ZERO;
			}
			if (p->m_40C72.w <= add_u16_sat(p->m_40CAC, c_706F6)
			    || p->m_40C72.w >= sub_u16_sat(p->m_40CAE, c_706F6)) {
				if (p->m_40CD6 >= c_70924) {
					if (B395_1) {
						if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
						x_E316 |= 0x0070;
						fmon_fault_type = 4;
						FLT_REPORT4C(FLT_018, c_6D21A, c_70AC7, c_70AC7, flt_o2_up_bank2)
					} else {
						if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
						x_E316 |= 0x0007;
						fmon_fault_type = 4;
						FLT_REPORT4C(FLT_014, c_6D1C2, c_70AC7, c_70AC7, flt_o2_up_bank1)
					}
				} else {
					p->m_40CD6++;
					if (p->m_40CD6 < 1)
						p->m_40CD6 = ONES_FF1E;
				}
			} else if (had_flt == 0) {
				B37F_DEC_C(p);
			}
#else
			if (p->m_40CD6 >= c_70924) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_018);
					x_E316 |= 0x0070;
					fmon_fault_type = 4;
					FLT_REPORT4C(FLT_018, c_6D21A, c_70AC7, c_70AC7, flt_o2_up_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_014);
					x_E316 |= 0x0007;
					fmon_fault_type = 4;
					FLT_REPORT4C(FLT_014, c_6D1C2, c_70AC7, c_70AC7, flt_o2_up_bank1)
				}
			} else {
				B37F_STEP(8);
				p->m_40CD6++;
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
						FLT_REPORT4(FLT_018, c_6D21A, c_70A7C, c_70AC7, flt_o2_up_bank2)
					} else
						x_E316 |= 0x00D0;
				} else if (nzw(FMON(FLT_018).flags & 2)) {
					if (B37F_ST5 && p->m_40DB4 == 0
					    && (p->m_40C6E & 8) == 8 && (p->m_40C6E & 0x4000) == 0
					    && !B395_INH && x_E33A > c_7077E B395_FBD5) {
						x_E316 |= 0x00B0;
						if (p->m_40CD8 == 0) {
							FLT_REPORT4(FLT_018, c_6D21A, c_70A7C, c_70AC7, flt_o2_up_bank2)
						}
					} else
						x_E316 |= 0x00E0;
				} else if (nzw(FMON(FLT_018).flags & 4)) {
					if (p->m_40C6A.b9 && p->m_40DB4 == 0 B395_FBD5) {
						x_E316 |= 0x00C0;
						if (p->m_40CD6 == 0) {
							f_2B954(FMON_REC(FLT_018));
							flt_o2_up_bank2 = fmon_fault_active;
						}
					} else
						x_E316 |= 0x00F0;
				}
			} else {
				FLT_REPORT4(FLT_018, c_6D21A, c_70A7C, c_70AC7, flt_o2_up_bank2)
			}
		} else {
			if (flt_o2_up_bank1) {
				if (nzw(FMON(FLT_014).flags & 1)) {
					if (B37F_ST5A) {
						x_E316 |= 0x000A;
						FLT_REPORT4(FLT_014, c_6D1C2, c_70A7C, c_70AC7, flt_o2_up_bank1)
					} else
						x_E316 |= 0x000D;
				} else if (nzw(FMON(FLT_014).flags & 2)) {
					if (B37F_ST5 && p->m_40DB4 == 0
					    && (p->m_40C6E & 8) == 8 && (p->m_40C6E & 0x4000) == 0
					    && !B395_INH && x_E33A > c_7077E B395_FBD5) {
						x_E316 |= 0x000B;
						if (p->m_40CD8 == 0) {
							FLT_REPORT4(FLT_014, c_6D1C2, c_70A7C, c_70AC7, flt_o2_up_bank1)
						}
					} else
						x_E316 |= 0x000E;
				} else if (nzw(FMON(FLT_014).flags & 4)) {
					if (p->m_40C6A.b9 && p->m_40DB4 == 0 B395_FBD5) {
						x_E316 |= 0x000C;
						if (p->m_40CD6 == 0) {
							f_2B954(FMON_REC(FLT_014));
							flt_o2_up_bank1 = fmon_fault_active;
						}
					} else
						x_E316 |= 0x000F;
				}
			} else {
				FLT_REPORT4(FLT_014, c_6D1C2, c_70A7C, c_70AC7, flt_o2_up_bank1)
			}
		}
		B37F_CLR;
	}
	p->m_40D12 = p->m_40D16;
tail:
	if (B395_1) {
		if (flt_o2_up_bank2 && !b_FD3C_1) B37F_RESET1;
	} else {
		if (flt_o2_up_bank1 && !b_FD3C_0) B37F_RESET0;
	}
}

void lam_dn_o2_diag_bank(struct bank_b *p) /* 430069: 0x395A4; name inferred */
{
	if (p->m_40D27 > c_70DB8) {
		B395_DEC(p);
		if (B395_ST5A) {
			if (B395_1) {
				x_E316 |= 0x1000;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
			} else {
				x_E316 |= 0x0100;
				fmon_fault_type = 1;
				FLT_REPORT4C(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
			}
		} else
			B395_STEP(2);
		B395_CLR;
		goto tail;
	}
	if (p->m_40D27 < c_70DBC) {
		/* LONGBR: stock keeps jmpa cc_ULE at 0x3975C (e=248=lim); estimator would make jmpr. */
#pragma c166cc longbr ULE
	if (p->m_40DCA.w < c_70818 && (p->m_40C70 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
		    && x_E33A > c_7077E B395_FBD5) {
			if (p->m_40CD4 >= c_70920) {
				if (B395_1) {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_039);
					x_E316 |= 0x3000;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_039, c_6D3E8, c_70AC4, c_70AC4, flt_o2_dn_bank2)
				} else {
					if (fmon_obd_cycle_en) fmon_mark_tested_slot(FLT_029);
					x_E316 |= 0x0300;
					fmon_fault_type = 2;
					FLT_REPORT4C(FLT_029, c_6D30C, c_70AC4, c_70AC4, flt_o2_dn_bank1)
				}
			} else {
				B395_STEP(4);
				p->m_40CD4++;
			}
		} else if ((p->m_40C70 & 0x0100) || (B395_0 ? !flt_o2_dn_bank1 : !flt_o2_dn_bank2)) {
			B395_STEP(5);
			B395_DEC(p);
		} else
			B395_STEP(6);
		B395_CLR;
#pragma c166cc longbr off
		} else if (p->m_40D27 > c_70D9F && p->m_40D27 < B395_HI) {
		B395_DEC(p);
#if SW_VERSION == 430069
		if (p->m_40C6A.b8 && p->m_40DB5 == 0 B395_FBD5 && p->m_40DCA.w > c_7081E) {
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
		if (p->m_40C6A.b8 && opst_puc && v_40FEA >= c_70752 && p->m_40DB5 == 0 B395_FBD5
		    && p->m_40DCA.w > c_7081E) {
			if (B395_1) {
				x_E316 |= 0x7000;
				fmon_fault_type = 4;
				FLT_REPORT4C(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
			} else {
				x_E316 |= 0x0700;
				fmon_fault_type = 4;
				FLT_REPORT4C(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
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
						FLT_REPORT4(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
					} else
						x_E316 |= 0xD000;
				} else if (nzw(FMON(FLT_039).flags & 2)) {
					if ((p->m_40C70 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
					    && x_E33A > c_7077E B395_FBD5) {
						x_E316 |= 0xB000;
						if (p->m_40CD4 == 0) {
							FLT_REPORT4(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
						}
					} else
						x_E316 |= 0xE000;
				} else if (nzw(FMON(FLT_039).flags & 4)) {
					if (p->m_40C6A.b8 && opst_puc && v_40FEA >= c_70752 && p->m_40DB5 == 0 B395_FBD5) {
						x_E316 |= 0xC000;
						FLT_REPORT4(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
					} else
						x_E316 |= 0xF000;
				}
			} else {
				FLT_REPORT4(FLT_039, c_6D3E8, c_70A79, c_70AC4, flt_o2_dn_bank2)
			}
		} else {
			if (flt_o2_dn_bank1) {
				if (nzw(FMON(FLT_029).flags & 1)) {
					if (B395_ST5A) {
						x_E316 |= 0x0A00;
						FLT_REPORT4(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
					} else
						x_E316 |= 0x0D00;
				} else if (nzw(FMON(FLT_029).flags & 2)) {
					if ((p->m_40C70 & 0x0100) && B395_ST5 && p->m_40DB5 == 0 && !B395_INH
					    && x_E33A > c_7077E B395_FBD5) {
						x_E316 |= 0x0B00;
						if (p->m_40CD4 == 0) {
							FLT_REPORT4(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
						}
					} else
						x_E316 |= 0x0E00;
				} else if (nzw(FMON(FLT_029).flags & 4)) {
					if (p->m_40C6A.b8 && opst_puc && v_40FEA >= c_70752 && p->m_40DB5 == 0 B395_FBD5) {
						x_E316 |= 0x0C00;
						FLT_REPORT4(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
					} else
						x_E316 |= 0x0F00;
				}
			} else {
				FLT_REPORT4(FLT_029, c_6D30C, c_70A79, c_70AC4, flt_o2_dn_bank1)
			}
		}
		B395_CLR;
	}
	p->m_40D28 = p->m_40D27;
tail:
	if (B395_1) {
		if (flt_o2_dn_bank2 && !b_FD3C_3) B395_RESET1;
	} else {
		if (flt_o2_dn_bank1 && !b_FD3C_2) B395_RESET0;
	}
}

/* lam_bank_ctrl_step copies the bank flag words i_FDAE/i_FDB0 in and out of each bank record. Stock does not keep the
   register just stored to i_FDAE (the next load reuses r4), as for an address-taken variable: */
extern uint16 i_FDAE, i_FDB0;
#pragma c166cc aliased i_FDAE
extern bit b_FD40_2, b_FD40_5, b_FDAE_3, b_FDAE_10, b_FDAE_12, b_FDAE_13, b_FDAE_14;
extern const uint8 c_70DB3, c_70DB4, c_70BBF, c_70D26;
extern void lam_bank_ctrl_init_step(struct bank_b *p), lam_ctrl_map_a(struct bank_b *p), lam_ctrl_map_b(struct bank_b *p);
extern void lam_adapt_target_upd(struct bank_b *p, uint8 k);
extern uint16 f_516E8(uint16 a, uint16 b);

void lam_bank_ctrl_step(void) /* 430069: 0x59630; name inferred */
{
	struct bank_b *p;
	uint8 i;

	if (!flag_eol_mode_active)
		return;
	if (v_403E9 > 0)
		v_403E9--;
	i = 1;
	b_FD40_5 = 0;
	while (i <= eol_test_mode) {
		if (b_FD40_5) {
			p = bkb_40C6A + 1;
			i_FDAE = p->m_40C6E;
			i_FDB0 = p->m_40C70;
		} else {
			p = bkb_40C6A;
			i_FDAE = p->m_40C6E;
			i_FDB0 = p->m_40C70;
		}
		lam_bank_ctrl_init_step(p);
		if (!opst_stop && ((b_FD40_5 && !flt_o2_up_bank2) || (!b_FD40_5 && !flt_o2_up_bank1))) {
			b_FD40_2 = 0;
			if (p->m_40D48 >= p->m_40D4A) {
				if (b_FDAE_10) {
					if (p->m_40D12 < c_70DB3) {
						b_FDAE_10 = 0;
						lam_adapt_target_upd(p, 1);
						p->m_40D2E++;
						b_FD40_2 = 1;
					}
				} else if (p->m_40D12 > c_70DB4) {
					b_FDAE_10 = 1;
					lam_adapt_target_upd(p, 1);
					p->m_40D2E++;
					b_FD40_2 = 1;
				}
			} else if (p->m_40D12 > c_70DB4) {
				b_FDAE_10 = 1;
				b_FD40_2 = 1;
			} else if (p->m_40D12 < c_70DB3) {
				b_FDAE_10 = 0;
				b_FD40_2 = 1;
			}
		}
		if (p->m_40D48 >= p->m_40D4A) {
			if (!b_FDAE_14) {
				if (opst_idle && (b_FD92_8 || (!b_FD94_9 && !b_FD94_10 && !b_FD94_11))) {
					if (b_FDAE_12) {
						if (b_FDAE_3)
							lam_ctrl_map_a(p);
					} else {
						if (b_FDAE_13) {
							if ((uint8)(p->m_40D2F - p->m_40D19) > c_70BBF)
								b_FDAE_12 = 1;
						} else {
							if (c_70BBF == 0)
								b_FDAE_12 = 1;
							else
								p->m_40D19 = p->m_40D2F;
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
			p->m_40D48++;
		}
		if (p->m_40C72.w >= 0x8000)
			p->m_40C86 = f_51184(p->m_40C72.w - 0x8000, cp_lam_adapt_err);
		else
			p->m_40C86 = f_51BFE(cp_lam_adapt_err, 0x8000 - p->m_40C72.w);
		if (tco >= c_70D26)
			p->m_40C84 = (p->m_40C82.w >> 4) + (p->m_40C86 >> 4);
		else
			p->m_40C84 = ((uint16)(f_516E8(p->m_40C82.w + 0x8000, (uint16)p->ti_ad_fac_fac << 8) + 0x8000) >> 4)
			             + (p->m_40C86 >> 4);
		p->m_40C6E = i_FDAE;
		p->m_40C70 = i_FDB0;
		i++;
		b_FD40_5 = 1;
	}
	lam_bank_diag_pass();
}

/* lam_adapt_limit_diag (037 f37_43304): fault pair FLT_042 / FLT_032 (lam_bank_sel picks which) for the block at p.  Twin: in both
   link orders between lam_up_o2_stuck_diag/f37_4304A and lam_adapt_ready_check/f37_43548, and both are called twice from the same spot of
   lam_ctrl_main_step / f37_4049C (after the FMON(42)/FMON(32) st & 0x10 test, bclr b_FDB0_2 otherwise).  430037 has no
   b_FD40_3 guard and its block counters sit 6 bytes lower. */
extern bit b_FDAE_3, b_FDB6_10, b_FDB6_0, b_FDB0_2;
extern const uint8 c_6D42A[], c_6D34E[], c_70B59, c_70C1B, c_70BD4;
extern const sint8 c_70E37;
extern const uint16 c_70714, c_706FC, c_70702, c_7090A, c_70904, c_70908;
extern uint8 fac_cp, cru_main_switch(void);
extern void fmem_entry_env_capture(uint8 k);
extern uint16 x_u16_E42E, x_u16_E430;
#define F5C7A4_NA   VSEL(0xA1, 0x9E)    /* word index of the "above" counter */
#define F5C7A4_NB   VSEL(0xA2, 0x9F)    /* word index of the "below" counter */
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
#if SW_VERSION == 430069
	    !b_FD40_3 &&
#endif
	    (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) && !b_FD94_6 && !b_FD94_3 && !b_FD94_5 && !b_FD94_1 && !b_FD94_4
	    && (b_FD94_0 || (fac_cp > c_70B59 && v_40C60 > c_70714))
	    && (sint8)cru_main_switch() > c_70E37) {
		b_FDB0_2 = 1;
		t = add_s16_sat(p[4] + 0x8000, p[0xC] + 0x8000);
		if (v_4007F > c_70C1B && x_E33B > c_70BD4)
			t = add_s16_sat(t, p[0xB]);
		t += 0x8000;
		if (t > c_706FC || t < c_70702) {
			if (!lam_bank_sel && x_u16_E42E == 0)
				x_u16_E42E = c_7090A;
			else if (lam_bank_sel && x_u16_E430 == 0)
				x_u16_E430 = c_7090A;
			if (t > c_706FC) {
				p[F5C7A4_NA]++;
				fmon_fault_type = 1;
			} else {
				p[F5C7A4_NB]++;
				fmon_fault_type = 2;
			}
			if (!b_FDA8_8)
				flt_env_box_update(&v_40F50);
			if (p[F5C7A4_NA] > c_70904 || p[F5C7A4_NB] > c_70908) {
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
extern bit b_FDAE_7, b_FDB0_12, b_FDB0_15;
extern const uint8 c_6D1EE[], c_6D1D8[], c_70DB1, c_70DB2, c_70DBD, c_70A95, c_70BB5;
extern const uint16 c_706F0;
extern uint8 add_u8_sat(uint16 a, uint16 b), sub_u8_sat(uint16 a, uint16 b);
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
	uint8 pad2A[VSEL(0x83, 0x7E)];
	uint8 ad, ae, padAF, dly, b1;   /* +0xAD.. */
	uint8 padB2[9];
	uint8 fl;                   /* +0xBB */
	uint8 padBC[VSEL(8, 7)];
	uint8 c4, c5, padC6, c7;    /* +0xC4.. */
	uint8 padC8[6];
	uint8 ce;                   /* +0xCE */
};
#define F5C4E4_FLT(n, def, flag) \
	FLT_REPORT4(n, def, c_70A95, c_70A95, flag) \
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
		FLT_REPORT4(n, def, 1, c_70A95, flag) \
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
				if (v_40720 == 0)
					p->dly_w--;
				if (!b_FDA8_8)
					flt_env_box_update(&v_40F50);
			} else {
				scratch_bit2 = 1;
				scratch_bit4 = 1;
				lam_cat_mon_active = 0;
				p->w26.w = (uint16)c_70DB1 << 8;
				p->w28.w = (uint16)c_70DB2 << 8;
				p->ad = add_u8_sat(p->w28.b.hi, c_70DBD);
				p->ae = sub_u8_sat(p->w26.b.hi, c_70DBD);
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
			p->dly = c_70BB5;
			p->dly_w = c_706F0;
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
extern uint16 w_40DD4, w_40DD6, w_40F42, w_40F44, x_E324;
extern uint8 y_40D0E, y_40E7C;
extern volatile uint8 i_FBC0, i_FBC4, i_FBC8, i_FBCC;
extern const uint8 y_70C4C;
extern const uint16 w_707B8, w_70768;
extern uint16 f_51BD0(uint16 a, uint16 b), f_517EA(sint16 a, uint16 b), f_51380(uint16 a, sint16 b, uint16 c),
	f_51B12(uint16 a);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern uint16 f_515C2(uint16 a, uint16 b, uint16 c);
extern void f_37B40(uint8 i);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern uint16 abs_s16_to_u16(sint16 x);

struct bp3a { const uint8 *p0, *p2, *p4; const uint16 *p6, *p8; const uint8 *pA; };
extern const struct bp3a c_6CC14[];
extern bit b_FD1A_5, b_FD1A_6, b_FD1A_8, b_FD1A_9, b_FD12_1, b_FD12_2, b_FD26_0, b_FD42_3, b_FD42_4, b_FD42_5,
	b_FD8C_14, b_FD8C_15, b_FD8E_0, b_FD8E_1, b_FD40_13, b_FD40_14, b_FD3C_10, b_FD3C_11, b_FD3C_13;
extern uint8 y_40433, y_40402, y_403FD, y_40D0F, y_40E7D, y_403DB;
struct bf3a { uint16 lo:10, b10:1, b11:1, hi:4; };
extern struct bf3a s_40C6A, s_40DD8;
extern uint16 w_40C6A, w_40DD8, w_40C20, w_40C22, w_40C24, w_40C26, x_E3E4;
extern const uint8 y_70CED, y_70CA0, y_70B70, y_70B36, y_70B35;
extern const uint16 w_7093E, w_70940, w_70888;
extern uint8 lsh_duty_calc(void), lsh_duty_vb_scale(uint8 a);
extern void lam_ch_cal_limit_load(uint16 n);
extern uint32 sub_u32_sat(uint32 a, uint32 b);
struct bp36 {
	const uint16 *p0; const sint16 *p2; const uint16 *p4; const sint16 *p6; const uint16 *p8; const uint8 *pA;
	const uint16 *pC; const uint8 *pE; const uint8 *p10; const uint16 *p12; const uint16 *p14; uint16 *p16;
	uint16 *p18; const uint16 *p1A; uint8 *p1C; uint16 *p1E; uint8 *p20; const uint8 *p22; uint16 *p24;
	const uint16 *p26; const uint16 *p28; const uint16 *p2A; const uint16 *p2C; uint16 *p2E; uint8 *p30;
	uint8 *p32; uint8 *p34;
};
extern const struct bp36 c_6CB1C[];
extern bit b_FD2C_12, b_FD3E_0, b_FD3E_1, b_FD3E_2, b_FD3E_3, b_FD3E_4, b_FD78_0, b_FD78_1, b_FD78_2, b_FD78_3,
	b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD3C_3, b_FD3C_14, b_FD3C_15, flt_o2_up_bank2, b_FDB4_4, b_FDB4_6, b_FDB4_8,
	b_FDB4_10, b_FDB4_13, flt_o2_up_bank1, b_FDB6_7;
struct bf36 { uint16 lo:4, b4:1, b5:1, b6:1, b7:1, hi:8; };
extern struct bf36 t_40C6A, t_40DD8;
extern uint16 v_40C6E, v_40DDC, x_E0E4;
extern uint8 v_4007F;
extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
static inline bit any2(bit a, bit b) { return a || b; }
static inline bit nzb(uint8 x) { return x != 0; }

/* lam_bank_diag_pass: per-bank pass over the four rows of the pointer table c_6CB1C (54 bytes, 27 near pointers per row),
   bank range and step from b_FD1A_x; status bits 4-7 of v_40C6A/v_40DD8 written back per bank. */
#if SW_VERSION == 430069
#define AND69(x) && (x)
#else
#define AND69(x)
#endif
#define F36_RESET(k) { *c_6CB1C[k].p1C = 0; *c_6CB1C[k].p20 = 0; b_FD3E_3 = 0; \
	*c_6CB1C[k].p24 = *c_6CB1C[k].p2A; *c_6CB1C[k].p2E = *c_6CB1C[k].p2C; *c_6CB1C[k].p1E = *c_6CB1C[k].pC; }
#define F36_START(k) { *c_6CB1C[k].p1C = *c_6CB1C[k].pE; *c_6CB1C[k].p20 = *c_6CB1C[k].p22; \
	if ((k) == 0) y_40D0E = 3; else if ((k) == 1) y_40E7C = 3; \
	switch (k) { \
	case 0: b_FD78_0 = 1; i_FBC0 = 0; break; \
	case 1: b_FD78_2 = 1; i_FBC8 = 0; break; \
	case 2: b_FD78_1 = 1; i_FBC4 = 0; break; \
	case 3: b_FD78_3 = 1; i_FBCC = 0; break; \
	} \
	b_FD3E_3 = 1; *c_6CB1C[k].p24 = *c_6CB1C[k].p2A; *c_6CB1C[k].p2E = *c_6CB1C[k].p2C; }
void lam_bank_diag_pass(void) /* 430069: 0x36E88; name inferred */
{
	uint8 i, step, last;
	sint16 s;
	auto uint8 q;
	if (!opst_puc && y_40433 > y_70C4C && x_E0E4 < w_707B8 && x_E324 < w_70768) {
		if (cfg_cat_2bank_4o2) { step = 1; last = 3; }
		else if (cfg_cat_2bank_2o2) { step = 1; last = 1; }
		else if (cfg_cat_1bank_2o2) { step = 2; last = 2; }
		else if (b_FD1A_5) { step = 1; last = 0; }
		else { step = 0; last = 0; }
		for (i = 0; i <= last; i += step) {
			switch (i) {
			case 0:
				b_FD3E_2 = b_FD78_0;
				b_FD3E_3 = nzw((w_40C6A >> 4) & 1);
				b_FD3E_4 = nzw((w_40C6A >> 6) & 1);
				break;
			case 1:
				b_FD3E_2 = b_FD78_2;
				b_FD3E_3 = nzw((w_40DD8 >> 4) & 1);
				b_FD3E_4 = nzw((w_40DD8 >> 6) & 1);
				break;
			case 2:
				b_FD3E_2 = b_FD78_1;
				b_FD3E_3 = nzw((w_40C6A >> 5) & 1);
				b_FD3E_4 = nzw((w_40C6A >> 7) & 1);
				break;
			case 3:
				b_FD3E_2 = b_FD78_3;
				b_FD3E_3 = nzw((w_40DD8 >> 5) & 1);
				b_FD3E_4 = nzw((w_40DD8 >> 7) & 1);
				break;
			}
			if (*c_6CB1C[i].p10 == 5) {
				if (!b_FD3E_2) {
					if (b_FD3E_3) {
						switch (i) {
						case 0: if (!b_FD78_0) w_40DD4 = x_E522 & 0x03FF; break;
						case 1: if (!b_FD78_2) w_40F42 = x_E524 & 0x03FF; break;
						case 2: if (!b_FD78_1) w_40DD6 = x_E52E & 0x03FF; break;
						case 3: if (!b_FD78_3) w_40F44 = x_E52C & 0x03FF; break;
						}
						*c_6CB1C[i].p18 = f_51BD0(*c_6CB1C[i].p8, *c_6CB1C[i].p14);
						if (*c_6CB1C[i].p18 < *c_6CB1C[i].p1A) {
							if ((s = f_51B8E(*c_6CB1C[i].p12, (*c_6CB1C[i].p14 + *c_6CB1C[i].p8) >> 1)) >= 0) {
								if (*c_6CB1C[i].p12 > *c_6CB1C[i].p14)
									*c_6CB1C[i].p16 = f_51380(0x15E0, s,
										f_51BFE(0x03DB, f_51184(*c_6CB1C[i].p12, f_517EA(s, 0x0793))));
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
#if SW_VERSION == 430069
									if (i == 0) v_40DC4 = v_40DC8;
									else if (i == 1) v_40F32 = v_40F36;
									else if (i == 2) v_40DC6 = v_40DCA;
									else if (i == 3) v_40F34 = v_40F38;
#endif
								} else if (i == 0 && !b_FD3C_0 && !flt_o2_heat_up_b1 && !flt_o2_up_bank1 AND69(!b_FD3C_14))
									f_37B40(i);
								else if (i == 1 && !b_FD3C_1 && !flt_o2_heat_up_b2 && !flt_o2_up_bank2 AND69(!b_FD3C_15))
									f_37B40(i);
								else if (i == 2 && !b_FD3C_2 && !flt_o2_heat_dn_b1 && !flt_o2_dn_bank1 AND69(!b_FD3E_0))
									f_37B40(i);
								else if (i == 3 && !b_FD3C_3 && !flt_o2_heat_dn_b2 && !flt_o2_dn_bank2 AND69(!b_FD3E_1))
									f_37B40(i);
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

extern uint8 v_403FE, v_403FF, v_40400, v_40401, v_40180;
extern uint16 v_40F96, v_40F98, v_40F9A, v_40F9C, v_40F9E, v_40FA0, v_40FA2, v_40FA4, v_407EA;
extern const uint8 c_70D93;
extern volatile uint16 x_vol_u16_E378, x_vol_u16_E37C;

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
   m_40C76 = map * c_70BB7 (b_FD40_5) or map * c_70BB6, scaled by fac_lam_pu/256 when b_FDA8_1 and fac_lam_pu < 0xFF,
   then lam_ramp_step_clamped(t, b_FDAE_10, p); on (1,0) or (0,1) set b_FDAE_15, count m_40D2F, take map * c_70BB8 (same scaling)
   into lam_ramp_step_clamped without storing it, and copy b_FDAE_10 into b_FDAE_11. */
extern const uint8 c_70BB6, c_70BB7, c_70BB8;
extern uint16 n_engine;
extern bit b_FDAE_10, b_FDAE_11, b_FDAE_15, b_FD40_5, b_FDA8_1;
extern void lam_ramp_step_clamped(uint16 a, uint8 b, uint16 *p);
extern const uint8 c_70C2E, c_70C2F;

void lam_bank_ctrl_init_step(struct bank_b *p) /* 430069: 0x5BAAC; name inferred */
{
	uint8 i;
	uint16 t;

	if (p->m_40C6E & 0x0020) {
		p->m_40CDA = f_51B8E((uint16)p->m_40D12 << 7, (uint16)p->m_40D0A << 7);
		p->m_40D0A = p->m_40D12;
		if (p->m_40D0B >= c_70C2F) {
			p->m_40C6A.b0 = 1;
			p->m_40D0B = 0;
		}
		p->m_40CDE[p->m_40D0B] = p->m_40CDA;
		if (p->m_40C6A.b0) {
			p->m_40CDC = 0;
			for (i = 0; i < c_70C2F; i++)
				p->m_40CDC += p->m_40CDE[i];
			p->m_40CEE = p->m_40CDC / c_70C2F;
		}
		p->m_40D0B++;
		p->m_40CF0 = 0;
		for (i = 0; i < c_70C2F; i++) {
			t = abs_s16_to_u16(p->m_40CDE[i]);
			if (t > p->m_40CF0)
				p->m_40CF0 = t;
		}
	} else {
		p->m_40CDA = 0;
		p->m_40CDC = 0;
		p->m_40CEE = 0;
		p->m_40CF0 = 0;
		p->m_40D0A = 0;
		p->m_40D0B = 0;
		p->m_40C6A.b0 = 0;
	}
	if (cfg_cat_2bank_4o2 || cfg_cat_1bank_2o2) {
		if (p->m_40C6E & 0x0040) {
			p->m_40CF2 = f_51B8E((uint16)p->m_40D28 << 7, (uint16)p->m_40D0C << 7);
			p->m_40D0C = p->m_40D28;
			if (p->m_40D0D >= c_70C2E) {
				p->m_40C6A.b1 = 1;
				p->m_40D0D = 0;
			}
			p->m_40CF6[p->m_40D0D] = p->m_40CF2;
			if (p->m_40C6A.b1) {
				p->m_40CF4 = 0;
				for (i = 0; i < c_70C2E; i++)
					p->m_40CF4 += p->m_40CF6[i];
				p->m_40D06 = p->m_40CF4 / c_70C2E;
			}
			p->m_40D0D++;
			p->m_40D08 = 0;
			i = 0;
			goto max2_cond;
		} else {
			p->m_40CF2 = 0;
			p->m_40CF4 = 0;
			p->m_40D06 = 0;
			p->m_40D08 = 0;
			p->m_40D0C = 0;
			p->m_40D0D = 0;
			p->m_40C6A.b1 = 0;
			return;
		}
	max2_body:
		t = abs_s16_to_u16(p->m_40CF6[i]);
		if (t > p->m_40D08)
			p->m_40D08 = t;
		i++;
	max2_cond:
		if (i < c_70C2E)
			goto max2_body;
	}
}


void lam_adapt_ready_check(void) /* 430069: 0x5C9F0; name inferred */
{
	if (b_FDA8_8) {
		return;
	}
	if (v_40C6E & 2) {
		return;
	}
	if (v_40DDC & 2) {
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

extern volatile uint16 ONES_FF1E;


/* lam_bank_ramp_update (037 f37_492F0): two-bank ramp of BANK_B(k).m_40DA8.  Per bank k (enable b_FD4C_9 / b_FD4C_10) the
 * curve position v_41180 / v_41182 (high byte = segment 1..5, low byte = fraction) selects two of the five
 * maps on the axes set from v_4007F and x_E33B; the interpolated step goes to v_4116E / v_41170.  The ramp
 * value v_4117A / v_4117C rises by tab_dmap_bb_u8 steps up to it, v_41176 / v_41178 by c_70D3B up to
 * v_41184, and the sum (optionally scaled by two near curves when knk_ad_ee_loaded) is the bank's m_40DA8.
 * Below c_70D3B .. c_70D3C the bank is reset as in hw_init. */
extern uint16 v_41180, v_41182, v_41184;
extern uint8 v_u8_41180, v_u8_41181, v_u8_41182, v_u8_41183, v_4021D, v_4021E;
extern const uint8 c_70D39, c_70D3B, c_70D3C;
extern const uint8 c_6CF38[], c_6CF44[], c_6D02C[], c_6D034[];

#define F44_RESET0() { \
	if (b_FD9A_6) \
		v_4046B = 0; \
	v_4117A = 0; v_4116E = 0; v_41176 = 0; v_4045A = 0; BANK_B(0).m_40DA8 = 0; \
	b_FD4C_11 = 0; b_FD4C_7 = 0; b_FD4C_9 = 0; b_FD9A_6 = 0; b_FD4E_6 = 0; b_FD4E_8 = 0; }
#define F44_RESET1() { \
	if (b_FD9A_9) \
		v_4046C = 0; \
	v_4117C = 0; v_41170 = 0; v_41178 = 0; v_4045B = 0; BANK_B(1).m_40DA8 = 0; \
	b_FD4C_12 = 0; b_FD4C_8 = 0; b_FD4C_10 = 0; b_FD9A_9 = 0; b_FD4E_7 = 0; b_FD4E_9 = 0; }
#define F44_SEG(dst, frac, m0, m1) { a = tab_map_u8(m0); dst = ((sint16)(tab_map_u8(m1) - a) * frac + (a << 8)) >> 4; }

#pragma c166cc swtab 6D06A,6D074
void lam_bank_ramp_update(void) /* 430069: 0x44BA6; 430037: 0x492F0; name inferred */
{
	uint16 a;

	if (b_FD4C_9)
		v_41180 = tab_curve_near_u16(c_6CF44, (uint8)v_4021D);
	if (b_FD4C_10)
		v_41182 = tab_curve_near_u16(c_6CF44, (uint8)v_4021E);
	if ((b_FD4C_9 && !b_FD4E_6) || (b_FD4C_10 && !b_FD4E_7)) {
		tab_axis_x_u8(VSEL(0x001D067F, 0x001D0615), v_4007F);
		tab_axis_y_u8(VSEL(0x001D08CD, 0x001D0834), x_E33B);
		if (b_FD4C_9) {
			switch (v_u8_41181) {
			case 1: F44_SEG(v_4116E, v_u8_41180, VSEL(0x001E07B3, 0x001E05D2), VSEL(0x001E0853, 0x001E0672)); break;
			case 2: F44_SEG(v_4116E, v_u8_41180, VSEL(0x001E0853, 0x001E0672), VSEL(0x001E08F3, 0x001E0712)); break;
			case 3: F44_SEG(v_4116E, v_u8_41180, VSEL(0x001E08F3, 0x001E0712), VSEL(0x001E0993, 0x001E07B2)); break;
			case 4: F44_SEG(v_4116E, v_u8_41180, VSEL(0x001E0993, 0x001E07B2), VSEL(0x001E0A33, 0x001E0852)); break;
			case 5: v_4116E = tab_map_u8(VSEL(0x001E0A33, 0x001E0852)) << 4; break;
			default: v_4116E = 0; break;
			}
		}
		if (b_FD4C_10) {
			switch (v_u8_41183) {
			case 1: F44_SEG(v_41170, v_u8_41182, VSEL(0x001E0803, 0x001E0622), VSEL(0x001E08A3, 0x001E06C2)); break;
			case 2: F44_SEG(v_41170, v_u8_41182, VSEL(0x001E08A3, 0x001E06C2), VSEL(0x001E0943, 0x001E0762)); break;
			case 3: F44_SEG(v_41170, v_u8_41182, VSEL(0x001E0943, 0x001E0762), VSEL(0x001E09E3, 0x001E0802)); break;
			case 4: F44_SEG(v_41170, v_u8_41182, VSEL(0x001E09E3, 0x001E0802), VSEL(0x001E0A83, 0x001E08A2)); break;
			case 5: v_41170 = tab_map_u8(VSEL(0x001E0A83, 0x001E08A2)) << 4; break;
			default: v_41170 = 0; break;
			}
		}
		if (b_FD4C_11 || b_FD4C_12)
			v_41184 = tab_map_u8(VSEL(0x001E0703, 0x001E0522)) << 4;
		else
			v_41184 = 0;
	} else
		v_41184 = 0;

	if (b_FD4C_9) {
		if (b_FD4E_6) {
			BANK_B(0).m_40DA8 = f_51BFE(BANK_B(0).m_40DA8, (uint16)c_70D39 << 4);
			if (((uint16)c_70D3C << 4) > BANK_B(0).m_40DA8)
				F44_RESET0()
		} else {
			if (b_FD4E_8) {
				v_4117A += tab_dmap_bb_u8((uint16)c_6CF38, (uint8)v_4021D, v_4046B) << 1;
				if (v_4117A > v_4116E) {
					v_4117A = v_4116E;
					b_FD4E_8 = 0;
				}
			} else
				v_4117A = v_4116E;
			if (b_FD4C_11) {
				if (b_FD4C_7) {
					v_41176 += (uint16)c_70D3B << 4;
					if (v_41176 > v_41184) {
						v_41176 = v_41184;
						b_FD4C_7 = 0;
					}
				} else
					v_41176 = v_41184;
			} else
				v_41176 = 0;
			if (!knk_ad_ee_loaded)
				BANK_B(0).m_40DA8 = v_4117A + v_41176;
			else
				BANK_B(0).m_40DA8 = f_51184(mul_u16_q15_sat(v_4117A + v_41176, tab_curve_near_u16(c_6D02C, (uint8)v_4021D)),
							    tab_curve_near_u16(c_6D034, (uint8)v_4021D));
			if (((uint16)c_70D3C << 4) <= BANK_B(0).m_40DA8)
				b_FD9A_6 = 1;
			else if (b_FD9A_6)
				F44_RESET0()
			else
				BANK_B(0).m_40DA8 = 0;
		}
	}
	if (b_FD4C_10) {
		if (b_FD4E_7) {
			BANK_B(1).m_40DA8 = f_51BFE(BANK_B(1).m_40DA8, (uint16)c_70D39 << 4);
			if (((uint16)c_70D3C << 4) > BANK_B(1).m_40DA8)
				F44_RESET1()
		} else {
			if (b_FD4E_9) {
				v_4117C += tab_dmap_bb_u8((uint16)c_6CF38, (uint8)v_4021E, v_4046C) << 1;
				if (v_4117C > v_41170) {
					v_4117C = v_41170;
					b_FD4E_9 = 0;
				}
			} else
				v_4117C = v_41170;
			if (b_FD4C_12) {
				if (b_FD4C_8) {
					v_41178 += (uint16)c_70D3B << 4;
					if (v_41178 > v_41184) {
						v_41178 = v_41184;
						b_FD4C_8 = 0;
					}
				} else
					v_41178 = v_41184;
			} else
				v_41178 = 0;
			if (!knk_ad_ee_loaded)
				BANK_B(1).m_40DA8 = v_4117C + v_41178;
			else
				BANK_B(1).m_40DA8 = f_51184(mul_u16_q15_sat(v_4117C + v_41178, tab_curve_near_u16(c_6D02C, (uint8)v_4021E)),
							    tab_curve_near_u16(c_6D034, (uint8)v_4021E));
			if (((uint16)c_70D3C << 4) <= BANK_B(1).m_40DA8)
				b_FD9A_9 = 1;
			else if (b_FD9A_9)
				F44_RESET1()
			else
				BANK_B(1).m_40DA8 = 0;
		}
	}
}
#pragma c166cc swtab off
