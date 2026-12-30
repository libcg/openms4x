/* bankst.h - the two-instance (per-bank) RAM records.
 * Two RAM blocks hold the same variables twice; copy 1 sits STRIDE bytes above copy 0.  The same
 * calibration maps feed both copies and the code updates both alike, so each block is one record per
 * bank: BANK_A(k) / BANK_B(k), k = 0 or 1.  Named members describe the same field in both banks.
 * Remaining m_ names give the first copy's 430069 address.  430037 has the
 * same members at shifted offsets (block B is 0x10 shorter).  Only members whose two copies are used
 * are listed; the rest is padding. */
#ifndef BANKST_H
#define BANKST_H

/* union w16b (a word whose bytes are also read on their own) is in ms43.h */
union w32w { uint32 l; sint32 s; struct { uint16 lo, hi; } w; };

#define BANK_A_STRIDE       0x16E                /* block A, both versions */

struct bank_a {
    uint16  m_40950;
    uint8 pad0[0x4];
    uint16  vel_drift_ivvthpwm;
    uint8 pad1[0x2];
    uint16  t_sum_ivvt;
    uint16  t_ctl_ivvt;
    uint16  t_ivvt;
    uint8 pad2[0xB];
    uint8   m_4096B;
    uint8   m_4096C;
    uint8 pad3[0x2];
    uint8   m_4096F;
    uint8   cam_sp;
    uint8 pad4[0x1];
    uint8   cam_av;
    uint8   cam_av_raw;
    uint8   m_40974;
    uint8 pad5[0x103];
    uint8   m_40A78;
    uint8   ivvtpwm;
    uint8 pad6[0x1];
    uint8   m_40A7B;
    uint8   m_40A7C;
    uint8   m_40A7D;
    uint8   m_40A7E;
    uint8   t_cam_late_early;
    uint8   t_cam_early_late;
    uint8   m_40A81;
    uint8   m_40A82;
    uint8   m_40A83;
    uint8   m_40A84;
    uint8 pad7[0xC];
    uint8   cam_dif;
    uint8   cam_sp_dif;
    uint8 pad8[0x2];
    uint8   cam_dif_thick;
    uint8 pad9[0x20];
    uint16  m_40AB6;
    uint16  m_40AB8;
    uint8 pad10[0x4];
};
extern struct bank_a bka_40950[2];
#define BANK_A(k)           (bka_40950[k])

struct bkb_w0 { uint16 b0:1, b1:1, lo:6, b8:1, b9:1, hi:6; };   /* word 0 of a block-B bank */
#if SW_GEN >= 430066
struct bank_b {
    struct bkb_w0 lam_bitword_1;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  lam_state_1;
    uint16  lam_state_2;
    union w16b lam;   /* b.hi: byte 40C73 */
    uint16  lam_old;
    uint16  lam_i;
    uint16  lam_lim_afl;
    uint16  lam_lim_afr;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  ti_ad_add_mmv_es;
    uint16  ti_ad_add_mmv_pr;
    union w16b ti_ad_fac_mmv;   /* b.hi: byte 40C83 */
    uint16  ti_lam;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  lam_mv;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  cat_diag_sf;
    uint16  t_vls_cycnr_afr;
    uint16  t_vls_cycnr_afl;
    union w32w lam_mv_cat_filter;
    uint16  t_vls_cyc_afr;
    uint16  t_vls_cyc_afl;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  sum_afl_vls_sa_diag;
    uint8 pad8[0x2];
    uint16  m_40CAC;
    uint16  m_40CAE;
    uint16  pvs_grd_sum;
    uint16  pvs_grd_sum_dly;
    uint16  m_40CB4;
    uint16  m_40CB6;
    uint16  t_dly_p;
    union w32w t_dly_i;
    sint16  t_dly_ad;   /* 430069 offset 0x54 */
    uint16 t_dly_ad_mmv;
    uint16  t_lam_dly;
    uint16  maf_int_dly;
    uint16  maf_int_dly_p_i;
    uint16  fac_cat_dly;
    union w32w lam_mv_dly_filter;
    uint16  m_40CCE;
    uint16  m_40CD0;
    uint8 pad13[0x2];
    uint16  vls_down_scg_diag_cnt;
    uint16  vls_up_ol_diag_cnt;
    uint16  vls_up_scg_diag_cnt;
    uint16  m_40CDA;
    sint16  m_40CDC;
    sint16  m_40CDE[8];
    uint16  drv1_vls_up_mmv;
    uint16  drv1_vls_up_abs_max;
    uint16  m_40CF2;
    sint16  m_40CF4;
    sint16  m_40CF6[8];
    uint16  drv1_vls_down_mmv;
    uint16  drv1_vls_down_abs_max;
    uint8   m_40D0A;
    uint8   m_40D0B;
    uint8   m_40D0C;
    uint8   m_40D0D;
    uint8   m_40D0E;
    uint8   m_40D0F;
    uint8   pvs_grd_dec_ctl;
    uint8   m_40D11;
    uint8   vls_up;
    uint8 pad16b[0x3];
    uint8   vls_raw;
    uint8   vls_tol_up;
    uint8   vls_bol_up;
    uint8   ctr_lam_sum_p_is;
    uint8 pad17b[0x1];
    uint8   ctr_lam_afl_afr;
    uint8   sum_lam_p;
    uint8   sum_p_cp;
    uint8   ti_ad_fac_fac;
    uint8   ti_ad_add_fac;
    uint8 pad18[0x1];
    uint8   vls_diag_state;
    uint8 pad19[0x1];
    uint8   vls_cycnr_max;
    uint8   vls_cycnr_min;
    uint8   cat_diag_err;
    uint8   cycnr_cat_diag;
    uint8   vls_down_prev_diag;
    uint8   vls_down;
    uint8 pad20[0x1];
    union w16b vls_down_dly_filtered;
    uint8 pad21[0x1];
    uint8   m_40D2D;
    uint8   sum_afl_afr;
    uint8   sum_p_jump;
    uint8 pad23a[0x2];
    uint8   sum_p_lim_dyn;
    uint8 pad23b[0x1];
    uint16  sum_crlc_ti_ad_add_clc;
    uint16  sum_crlc_ti_ad_fac_clc;
    uint8   sum_p_ls_diag;
    uint8   vls_dif_dly;
    uint8   m_40D3A;
    uint8   vls_sp_dly;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;
    uint8   m_40D3D;
    uint16  t_dly;
    uint16  t_dly_tco;
    uint16  t_dly_tco_is;
    uint16  m_40D44;
    sint16  m_40D46;
    uint16  ctr_lam_dly;
    uint16  m_40D4A;
    uint8   state_down_diag;
    uint8   ctr_vls_cat_diag;
    uint8   vls_cat_tran_puc;
    uint8   vls_cat_end_puc;
    uint8   m_40D50;
    uint8   vls_cat_cycnr;
    uint8   vls_cat_cycnr_av;
    uint8 pad28[0x1];
    uint16  vls_cat_cycnr_quo_sum;
    uint16  o2_cat_dif_sum;
    uint16  o2_cat_sum;
    uint16  o2_cat_quo_sum;
    uint16  sum_cat_diag;
    uint16  sum_cyc;
    uint16  cat_diag;
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad29[0x1];
    uint16  o2_cat_quo;
    uint16  maf_int_cat;
    uint32  vls_cat_o2_sum_long;
    uint8   o2_cat_mv;
    uint8 pad31[0x1];
    uint8   o2_cat_mv_old;
    uint8   m_40D6F;
    uint8   o2_cat;
    uint8 pad32[0x13];
    uint16  t_vls_cyc_afl_sum;
    uint16  t_vls_cyc_afr_sum;
    uint16  t_vls_cyc_afl_max_sum;
    uint16  t_vls_cyc_afr_max_sum;
    uint16  vls_cyc_afr_ratio_mv;
    uint16  vls_cyc_afl_ratio_mv;
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  vls_cycnr_afr_ratio_mv;
    uint16  vls_cycnr_afl_ratio_mv;
    uint16  vls_cycnr_afr_ratio;
    uint16  vls_cycnr_afl_ratio;
    uint16  vls_cycnr_afr_ratio_sum;
    uint16  vls_cycnr_afl_ratio_sum;
    uint16  sum_cycnr_afr;
    uint16  sum_cycnr_afl;
    uint16  vls_max_cycnr_afl;
    uint16  vls_max_cycnr_afr;
    uint16  tib;
    uint16  ti_cop_cbk;
    uint16  ti_bank;
    uint8 pad35[0x2];
    uint16  t_sum_min_fsd;
    uint8   m_40DB0;
    uint8   m_40DB1;   /* 430069 offset 0x147 */
    uint8   m_40DB2;
    uint8   m_40DB3;
    uint8   m_40DB4;
    uint8   m_40DB5;
    uint8   m_40DB6;
    uint8   m_40DB7;
    uint16  m_40DB8;
    uint16  m_40DBA;
    uint16  m_40DBC;
    uint16  m_40DBE;
    uint16  m_40DC0;   /* 430069 offset 0x156 */
    uint16  m_40DC2;   /* 430069 offset 0x158 */
    uint8 pad36b[0x4];
    union w16b r_ls_up;   /* b.hi: byte 40DC9 */
    union w16b r_ls_down;   /* b.hi: byte 40DCB */
    uint16  m_40DCC;
    uint16  m_40DCE;
    uint8 pad38[0x8];
};
#elif SW_GEN >= 430064
struct bank_b {
    struct bkb_w0 lam_bitword_1;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  lam_state_1;
    uint16  lam_state_2;
    union w16b lam;   /* b.hi: byte 40C73 */
    uint16  lam_old;
    uint16  lam_i;
    uint16  lam_lim_afl;
    uint16  lam_lim_afr;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  ti_ad_add_mmv_es;
    uint16  ti_ad_add_mmv_pr;
    union w16b ti_ad_fac_mmv;   /* b.hi: byte 40C83 */
    uint16  ti_lam;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  lam_mv;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  cat_diag_sf;
    uint16  t_vls_cycnr_afr;
    uint16  t_vls_cycnr_afl;
    union w32w lam_mv_cat_filter;
    uint16  t_vls_cyc_afr;
    uint16  t_vls_cyc_afl;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  sum_afl_vls_sa_diag;
    uint8 pad8[0x2];
    uint16  m_40CAC;
    uint16  m_40CAE;
    uint16  pvs_grd_sum;
    uint16  pvs_grd_sum_dly;
    uint16  m_40CB4;
    uint16  m_40CB6;
    uint16  t_dly_p;
    union w32w t_dly_i;
    sint16  t_dly_ad;   /* 430069 offset 0x54 */
    uint16 t_dly_ad_mmv;
    uint16  t_lam_dly;
    uint16  maf_int_dly;
    uint16  maf_int_dly_p_i;
    uint16  fac_cat_dly;
    union w32w lam_mv_dly_filter;
    uint16  m_40CCE;
    uint16  m_40CD0;
    uint8 pad13[0x2];
    uint16  vls_down_scg_diag_cnt;
    uint16  vls_up_ol_diag_cnt;
    uint16  vls_up_scg_diag_cnt;
    uint16  m_40CDA;
    sint16  m_40CDC;
    sint16  m_40CDE[8];
    uint16  drv1_vls_up_mmv;
    uint16  drv1_vls_up_abs_max;
    uint16  m_40CF2;
    sint16  m_40CF4;
    sint16  m_40CF6[8];
    uint16  drv1_vls_down_mmv;
    uint16  drv1_vls_down_abs_max;
    uint8   m_40D0A;
    uint8   m_40D0B;
    uint8   m_40D0C;
    uint8   m_40D0D;
    uint8   m_40D0E;
    uint8   m_40D0F;
    uint8   pvs_grd_dec_ctl;
    uint8   m_40D11;
    uint8   vls_up;
    uint8 pad16b[0x2];
    uint8   vls_raw;
    uint8   vls_tol_up;
    uint8   vls_bol_up;
    uint8   ctr_lam_sum_p_is;
    uint8 pad17b[0x1];
    uint8   ctr_lam_afl_afr;
    uint8   sum_lam_p;
    uint8   sum_p_cp;
    uint8   ti_ad_fac_fac;
    uint8   ti_ad_add_fac;
    uint8 pad18[0x1];
    uint8   vls_diag_state;
    uint8 pad19[0x1];
    uint8   vls_cycnr_max;
    uint8   vls_cycnr_min;
    uint8   cat_diag_err;
    uint8   cycnr_cat_diag;
    uint8   vls_down_prev_diag;
    uint8   vls_down;
    union w16b vls_down_dly_filtered;
    uint8 pad21[0x1];
    uint8   m_40D2D;
    uint8   sum_afl_afr;
    uint8   sum_p_jump;
    uint8 pad23a[0x2];
    uint8   sum_p_lim_dyn;
    uint8 pad23b[0x1];
    uint16  sum_crlc_ti_ad_add_clc;
    uint16  sum_crlc_ti_ad_fac_clc;
    uint8   sum_p_ls_diag;
    uint8   vls_dif_dly;
    uint8   m_40D3A;
    uint8   vls_sp_dly;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;
    uint8   m_40D3D;
    uint16  t_dly;
    uint16  t_dly_tco;
    uint16  t_dly_tco_is;
    uint16  m_40D44;
    sint16  m_40D46;
    uint16  ctr_lam_dly;
    uint16  m_40D4A;
    uint8   state_down_diag;
    uint8   ctr_vls_cat_diag;
    uint8   vls_cat_tran_puc;
    uint8   vls_cat_end_puc;
    uint8   m_40D50;
    uint8   vls_cat_cycnr;
    uint8   vls_cat_cycnr_av;
    uint8 pad28[0x1];
    uint16  vls_cat_cycnr_quo_sum;
    uint16  o2_cat_dif_sum;
    uint16  o2_cat_sum;
    uint16  o2_cat_quo_sum;
    uint16  sum_cat_diag;
    uint16  sum_cyc;
    uint16  cat_diag;
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad29[0x1];
    uint16  o2_cat_quo;
    uint16  maf_int_cat;
    uint32  vls_cat_o2_sum_long;
    uint8   o2_cat_mv;
    uint8 pad31[0x1];
    uint8   o2_cat_mv_old;
    uint8   m_40D6F;
    uint8   o2_cat;
    uint8 pad32[0x13];
    uint16  t_vls_cyc_afl_sum;
    uint16  t_vls_cyc_afr_sum;
    uint16  t_vls_cyc_afl_max_sum;
    uint16  t_vls_cyc_afr_max_sum;
    uint16  vls_cyc_afr_ratio_mv;
    uint16  vls_cyc_afl_ratio_mv;
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  vls_cycnr_afr_ratio_mv;
    uint16  vls_cycnr_afl_ratio_mv;
    uint16  vls_cycnr_afr_ratio;
    uint16  vls_cycnr_afl_ratio;
    uint16  vls_cycnr_afr_ratio_sum;
    uint16  vls_cycnr_afl_ratio_sum;
    uint16  sum_cycnr_afr;
    uint16  sum_cycnr_afl;
    uint16  vls_max_cycnr_afl;
    uint16  vls_max_cycnr_afr;
    uint16  tib;
    uint16  ti_cop_cbk;
    uint16  ti_bank;
    uint8 pad35[0x2];
    uint16  t_sum_min_fsd;
    uint8   m_40DB0;
    uint8   m_40DB1;   /* 430069 offset 0x147 */
    uint8   m_40DB2;
    uint8   m_40DB3;
    uint8   m_40DB4;
    uint8   m_40DB5;
    uint8   m_40DB6;
    uint8   m_40DB7;
    uint16  m_40DB8;
    uint16  m_40DBA;
    uint16  m_40DBC;
    uint16  m_40DBE;
    uint16  m_40DC0;   /* 430069 offset 0x156 */
    uint16  m_40DC2;   /* 430069 offset 0x158 */
    uint8 pad36b[0x4];
    union w16b r_ls_up;   /* b.hi: byte 40DC9 */
    union w16b r_ls_down;   /* b.hi: byte 40DCB */
    uint16  m_40DCC;
    uint16  m_40DCE;
    uint8 pad38[0x8];
};
#else
struct bank_b {
    struct bkb_w0 lam_bitword_1;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  lam_state_1;
    uint16  lam_state_2;
    union w16b lam;   /* b.hi: byte 40C73 */
    uint16  lam_old;
    uint16  lam_i;
    uint16  lam_lim_afl;
    uint16  lam_lim_afr;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  ti_ad_add_mmv_es;
    uint16  ti_ad_add_mmv_pr;
    union w16b ti_ad_fac_mmv;   /* b.hi: byte 40C83 */
    uint16  ti_lam;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  lam_mv;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  cat_diag_sf;
    uint16  t_vls_cycnr_afr;
    uint16  t_vls_cycnr_afl;
    union w32w lam_mv_cat_filter;
    uint16  t_vls_cyc_afr;
    uint16  t_vls_cyc_afl;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  sum_afl_vls_sa_diag;
    uint8 pad8[0x2];
    uint16  pvs_grd_sum;   /* 430069 offset 0x46 */
    uint16  pvs_grd_sum_dly;
    uint16  m_40CB4;   /* 430069 offset 0x4A */
    uint16  m_40CB6;   /* 430069 offset 0x4C */
    uint16  t_dly_p;
    union w32w t_dly_i;
    sint16  t_dly_ad;   /* 430069 offset 0x54 */
    uint16 t_dly_ad_mmv;
    uint16  t_lam_dly;   /* 430069 offset 0x58 */
    uint16  maf_int_dly;
    uint16  maf_int_dly_p_i;   /* 430069 offset 0x5C */
    uint16  fac_cat_dly;   /* 430069 offset 0x5E */
    union w32w lam_mv_dly_filter;
    uint16  m_40CCE;   /* 430069 offset 0x64 */
    uint16  m_40CD0;   /* 430069 offset 0x66 */
    uint8 pad13[0x2];
    uint16  vls_down_scg_diag_cnt;   /* 430069 offset 0x6A */
    uint16  vls_up_ol_diag_cnt;   /* 430069 offset 0x6C */
    uint16  vls_up_scg_diag_cnt;   /* 430069 offset 0x6E */
    uint16  m_40CDA;   /* 430069 offset 0x70 */
    sint16  m_40CDC;   /* 430069 offset 0x72 */
    sint16  m_40CDE[8];
    uint16  drv1_vls_up_mmv;   /* 430069 offset 0x84 */
    uint16  drv1_vls_up_abs_max;   /* 430069 offset 0x86 */
    uint16  m_40CF2;   /* 430069 offset 0x88 */
    sint16  m_40CF4;   /* 430069 offset 0x8A */
    sint16  m_40CF6[8];
    uint16  drv1_vls_down_mmv;   /* 430069 offset 0x9C */
    uint16  drv1_vls_down_abs_max;   /* 430069 offset 0x9E */
    uint8   m_40D0A;   /* 430069 offset 0xA0 */
    uint8   m_40D0B;   /* 430069 offset 0xA1 */
    uint8   m_40D0C;   /* 430069 offset 0xA2 */
    uint8   m_40D0D;   /* 430069 offset 0xA3 */
    uint8   m_40D0E;   /* 430069 offset 0xA4 */
    uint8   m_40D0F;   /* 430069 offset 0xA5 */
    uint8   pvs_grd_dec_ctl;
    uint8   m_40D11;
    uint8   vls_up;   /* 430069 offset 0xA8 */
    uint8 pad16b[0x2];
    uint8   vls_raw;   /* 430069 offset 0xAC */
    uint8   vls_tol_up;
    uint8   vls_bol_up;
    uint8   ctr_lam_sum_p_is;   /* 430069 offset 0xAF */
    uint8 pad17b[0x1];
    uint8   ctr_lam_afl_afr;   /* 430069 offset 0xB1 */
    uint8   sum_lam_p;   /* 430069 offset 0xB2 */
    uint8   sum_p_cp;   /* 430069 offset 0xB3 */
    uint8   ti_ad_fac_fac;   /* 430069 offset 0xB4 */
    uint8   ti_ad_add_fac;   /* 430069 offset 0xB5 */
    uint8 pad18[0x1];
    uint8   vls_diag_state;   /* 430069 offset 0xB7 */
    uint8 pad19[0x1];
    uint8   vls_cycnr_max;   /* 430069 offset 0xB9 */
    uint8   vls_cycnr_min;   /* 430069 offset 0xBA */
    uint8   cat_diag_err;   /* 430069 offset 0xBB */
    uint8   cycnr_cat_diag;   /* 430069 offset 0xBC */
    uint8   vls_down_prev_diag;   /* 430069 offset 0xBD */
    uint8   vls_down;   /* 430069 offset 0xBE */
    union w16b vls_down_dly_filtered;   /* 430069 offset 0xC0 */
    uint8 pad20[0x1];
    uint8   m_40D2D;   /* 430069 offset 0xC3 */
    uint8   sum_afl_afr;   /* 430069 offset 0xC4 */
    uint8   sum_p_jump;   /* 430069 offset 0xC5 */
    uint8 pad22a[0x2];
    uint8   sum_p_lim_dyn;
    uint8 pad22b[0x1];
    uint16  sum_crlc_ti_ad_add_clc;   /* 430069 offset 0xCA */
    uint16  sum_crlc_ti_ad_fac_clc;   /* 430069 offset 0xCC */
    uint8   sum_p_ls_diag;   /* 430069 offset 0xCE */
    uint8   vls_dif_dly;
    uint8   m_40D3A;   /* 430069 offset 0xD0 */
    uint8   vls_sp_dly;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;   /* 430069 offset 0xD2 */
    uint8   m_40D3D;   /* 430069 offset 0xD3 */
    uint16  t_dly;   /* 430069 offset 0xD4 */
    uint16  t_dly_tco;   /* 430069 offset 0xD6 */
    uint16  t_dly_tco_is;   /* 430069 offset 0xD8 */
    uint16  m_40D44;   /* 430069 offset 0xDA */
    sint16  m_40D46;   /* 430069 offset 0xDC */
    uint16  ctr_lam_dly;   /* 430069 offset 0xDE */
    uint16  m_40D4A;   /* 430069 offset 0xE0 */
    uint8   state_down_diag;   /* 430069 offset 0xE2 */
    uint8   ctr_vls_cat_diag;   /* 430069 offset 0xE3 */
    uint8   vls_cat_tran_puc;   /* 430069 offset 0xE4 */
    uint8   vls_cat_end_puc;   /* 430069 offset 0xE5 */
    uint8   m_40D50;   /* 430069 offset 0xE6 */
    uint8   vls_cat_cycnr;   /* 430069 offset 0xE7 */
    uint8   vls_cat_cycnr_av;   /* 430069 offset 0xE8 */
    uint8 pad27[0x1];
    uint16  vls_cat_cycnr_quo_sum;   /* 430069 offset 0xEA */
    uint16  o2_cat_dif_sum;   /* 430069 offset 0xEC */
    uint16  o2_cat_sum;   /* 430069 offset 0xEE */
    uint16  o2_cat_quo_sum;   /* 430069 offset 0xF0 */
    uint16  sum_cat_diag;   /* 430069 offset 0xF2 */
    uint16  sum_cyc;   /* 430069 offset 0xF4 */
    uint16  cat_diag;   /* 430069 offset 0xF6 */
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad28[0x1];
    uint16  o2_cat_quo;   /* 430069 offset 0xFA */
    uint16  maf_int_cat;   /* 430069 offset 0xFC */
    uint32  vls_cat_o2_sum_long;   /* 430069 offset 0xFE */
    uint8   o2_cat_mv;   /* 430069 offset 0x102 */
    uint8 pad30[0x1];
    uint8   o2_cat_mv_old;   /* 430069 offset 0x104 */
    uint8   m_40D6F;   /* 430069 offset 0x105 */
    uint8   o2_cat;   /* 430069 offset 0x106 */
    uint8 pad31[0x13];
    uint16  t_vls_cyc_afl_sum;   /* 430069 offset 0x11A */
    uint16  t_vls_cyc_afr_sum;   /* 430069 offset 0x11C */
    uint16  t_vls_cyc_afl_max_sum;   /* 430069 offset 0x11E */
    uint16  t_vls_cyc_afr_max_sum;   /* 430069 offset 0x120 */
    uint16  vls_cyc_afr_ratio_mv;   /* 430069 offset 0x122 */
    uint16  vls_cyc_afl_ratio_mv;   /* 430069 offset 0x124 */
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  vls_cycnr_afr_ratio_mv;   /* 430069 offset 0x128 */
    uint16  vls_cycnr_afl_ratio_mv;   /* 430069 offset 0x12A */
    uint16  vls_cycnr_afr_ratio;   /* 430069 offset 0x12C */
    uint16  vls_cycnr_afl_ratio;   /* 430069 offset 0x12E */
    uint16  vls_cycnr_afr_ratio_sum;   /* 430069 offset 0x130 */
    uint16  vls_cycnr_afl_ratio_sum;   /* 430069 offset 0x132 */
    uint16  sum_cycnr_afr;   /* 430069 offset 0x134 */
    uint16  sum_cycnr_afl;   /* 430069 offset 0x136 */
    uint16  vls_max_cycnr_afl;   /* 430069 offset 0x138 */
    uint16  vls_max_cycnr_afr;   /* 430069 offset 0x13A */
    uint16  tib;
    uint16  ti_cop_cbk;   /* 430069 offset 0x13E */
    uint16  ti_bank;
    uint8 pad34[0x2];
    uint16  t_sum_min_fsd;
    uint8   m_40DB2;   /* 430069 offset 0x148 */
    uint8   m_40DB3;   /* 430069 offset 0x149 */
    uint8   m_40DB4;   /* 430069 offset 0x14A */
    uint8   m_40DB5;   /* 430069 offset 0x14B */
    uint16  m_40DB8;   /* 430069 offset 0x14E */
    uint16  m_40DBA;   /* 430069 offset 0x150 */
    uint16  m_40DBC;   /* 430069 offset 0x152 */
    uint16  m_40DBE;   /* 430069 offset 0x154 */
    union w16b r_ls_up;   /* b.hi: byte 40DC9 */   /* 430069 offset 0x15F */
    union w16b r_ls_down;   /* b.hi: byte 40DCB */
    uint8   m_40DB6;   /* 430069 offset 0x14C */
    uint8   m_40DB7;   /* 430069 offset 0x14D */
    uint16  m_40DCC;   /* 430069 offset 0x162 */
    uint16  m_40DCE;   /* 430069 offset 0x164 */
    uint8 pad37[0x8];
};
#endif
extern struct bank_b bkb_40C6A[2];
#define BANK_B(k)           (bkb_40C6A[k])

#endif
