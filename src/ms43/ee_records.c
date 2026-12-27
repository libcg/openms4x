/* ee_records.c - checksummed EEPROM records: load and store of the adaptation and counter records */
#include "ms43.h"
#include "adc.h"
#include "adrec.h"
#include "bankst.h"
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

inline bit nzb(uint8 x) { return x != 0; }

inline bit nzw(uint16 x) { return x != 0; }

struct init20 { sint16 w00, w02, w04, w06, w08, w0A, w0C, w0E, w10, w12, w14, w16, w18, w1A, w1C, w1E, w20, w22, w24, w26; };

struct init24 { sint16 w00, w02, w04, w06, w08, w0A, w0C, w0E, w10, w12, w14, w16, w18, w1A, w1C, w1E, w20, w22, w24, w26, w28, w2A, w2C, w2E; };



/* switch whose case-6 then-block sits after the last case (1D968).
   The block placement is written with a goto; the compiler policy behind it is not derived. */

/* EEPROM record of ee_store_rec_v40766: the word comes first in 430069 and after the three bytes in 430037 */
struct ee_rec_40766 {
#if SW_GEN >= 430066
    uint16 w40766;
    uint8 b4015F, b40160, b40154, pad;
#else
    uint8 b4015F, b40160, b40154, pad;
    uint16 w40766;
#endif
    uint16 chk;
};

#define EE_REC_40766_PAYLOAD 6   /* bytes before chk */

/* EE_REC_V41972: the stored fault memory (ee_load_fault_store restores it) */
struct cal2b { uint16 w0; uint16 w2; uint8 ids[FMON_SAVE_MAX]; uint8 tab[110]; uint8 n; uint8 pad7d; uint16 chk; };   /* tab: FMON_SAVE_LEN bytes per id */

struct cal2d { uint8 mode; uint8 pad; uint16 chk; };

inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

/* The six combined bits fcut_cyl1_active..fcut_cyl6_active, each from its b_FD30_x / b_FD30_x+6 pair (comma expression) */
#define UPDATE_ANY_REQ() \
    (fcut_cyl1_active = ANY_REQ(fcut_cyl1_ign_req, fcut_cyl1_req), \
     fcut_cyl2_active = ANY_REQ(fcut_cyl2_ign_req, fcut_cyl2_req), \
     fcut_cyl3_active = ANY_REQ(fcut_cyl3_ign_req, fcut_cyl3_req), \
     fcut_cyl4_active = ANY_REQ(fcut_cyl4_ign_req, fcut_cyl4_req), \
     fcut_cyl5_active = ANY_REQ(fcut_cyl5_ign_req, fcut_cyl5_req), \
     fcut_cyl6_active = ANY_REQ(fcut_cyl6_ign_req, fcut_cyl6_req))

#define V401D9_ALL      0x3F    /* fcut_req_ign_coil: all six request bits */

struct cal22 { uint16 w0; uint16 w1; uint16 w2; uint16 w3; uint16 w4; uint16 w5; uint16 w6; uint16 w7; uint16 chk; };

struct cal5c { uint16 a; uint16 b; uint16 c; uint16 d; uint16 e; uint16 chk; };

#define SETB(w, b, m) if (b) w |= (m); else w &= ~(m)

struct cal57 { uint16 w0; uint16 w1; uint16 w2; uint16 w3; uint16 w4; uint16 w5; uint16 w6; uint16 w7; uint16 w8; uint16 w9; uint16 w10; uint16 w11; uint16 w12; uint16 w13; uint16 w14; uint16 w15; uint16 w16; uint32 l22; uint16 w26; uint8 b28; uint8 pad29; uint16 chk; };

/* The EEPROM buffer read as the adaptation record */
#define REC ((struct adapt_rec *)p)

extern const sint16 c_t_dly_ad_max;  /* 430069: 0x70E7C */
extern const sint16 c_t_dly_ad_min;  /* 430069: 0x70E7E */
extern const uint16 c_6C106[];
extern const uint8 c_6FFB2[8];
extern const uint8 c_cha_cdn_bat_ini; /* 430069: 0x70B10 */
extern const uint8 c_conf_sap;            /* 430069: 0x70B25 */
extern const uint8 c_fac_isapwm_accin_ad; /* 430069: 0x70B6E */
extern const uint8 c_iga_inc_ad;          /* 430069: 0x70B9B */
extern struct init20 v_init20_40508, v_init20_40530;
extern struct init24 v_init24_40558;
extern uint16 x_u16_arr_E1D4[2];
extern uint16 i_F9C0[24];
extern uint16 fac_gr_mmv_av; /* 430069: 0x40830 */
extern uint16 v_u16_arr_4075A[6];
extern uint16 dist_dmtl; /* 430069: 0x41B5C */
extern uint16 vb_dmtl_fil; /* 430069: 0x41B62 */
extern uint32 x_u32_E1E0;
extern uint8 v_40508[40], v_40530[40], v_40558[48], v_40588[14], v_40596[14];
extern uint8 v_410DA[6];

extern uint16 tab_curve_near_u16(const uint16 *tbl, uint8 x);
extern uint8 ee_read_block(uint16 a, uint16 b, uint16 c);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern void tab_axis_x_u8_idx(uint16 t, uint16 n, uint16 x);
extern uint8 tab_curve_u8_idx(uint16 t, uint16 n);
extern uint8 sub_u8_sat(uint8 a, uint8 b);

#if SW_GEN >= 430055   /* 430069 also ORs in fcut_all_req_ign / fcut_all_req_km */
#define ANY_REQ(a, b)   any4(a, b, fcut_all_req_ign, fcut_all_req_km)
#else
inline bit any2(bit a, bit b) { return a || b; }
#define ANY_REQ(a, b)   any2(a, b)
#endif

#if SW_GEN >= 430055
struct cal43 { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 w10; uint16 w12; uint16 w14;
               uint8 b16; uint8 b17; uint8 b18; uint8 b19; uint16 w20; uint16 w22; uint16 chk; };
#else   /* 430037 record: bytes before w14, no w20/w22 */
struct cal43 { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 w10; uint16 w12;
               uint8 b16; uint8 b17; uint8 b18; uint8 b19; uint16 w14; uint16 chk; };
#endif

/* ee_load_limit_calc (037 f37_10DF4): task table fp_6E3BE slot after pedal_adc_read_and_limp (037 fp_6DEFE, after f37_12A36); ee_tco_st_curve_init below
 * resets its filter state.  A load-based limit chain: fac_tqi_cor/fac_tqi_cor_iga scale amb_press_norm by maf_add_tia_fac * fac_tco_tqi,
 * x_E072 low-passes a n_32 / maf_sub_diag_ref map (separate tps_av curves for lv_tps_close_dir), tqi_tps_av_cor adds the clamped correction
 * tqi_ctl_dif_lim, tqi_lim_max_1 is the larger of two saturated sums (069 also takes tqi_amt + c_tqi_msr_cru_ad_ofs when that is not smaller),
 * tqi_lim_max follows it up at once and decays by c_tqi_lim_max_dec after c_t_tqi_lim - 1 cycles; tqi_lim_dif_ctl, the positive excess, counts
 * x_E090/tqi_lim_ctr and captures the environment at a new maximum tqi_lim_dif_ctl_act_max.  Fault 115 (037 109): the excess stays above
 * c_tqi_lim_dif_ctl_act_thd for c_t_tqi_lim_act_thd cycles.  x_E040 = tq_loss >> 5 is the sum of four terms (069: + c_tq_loss_hpa when lv_hpa, capped). */
extern bit b_FDC0_3;
extern uint8 t_acc; /* 430069: 0x40026 */
extern uint16 tqi_tps_maf_iga_cor; /* 430069: 0xE078 */
extern uint16 tqi_dif; /* 430069: 0xE07E */
extern uint16 tqi_ctl_dif_p; /* 430069: 0xE080 */
extern uint16 tqi_ctl_dif_lim; /* 430069: 0xE086 */
extern uint16 x_E088;
extern uint16 tqi_lim_max_1; /* 430069: 0xE08A */
extern uint16 tqi_lim_dif; /* 430069: 0xE096 */
extern uint16 tqi_lim_dif_p; /* 430069: 0xE098 */
extern uint16 tqi_lim_dif_ctl_act; /* 430069: 0xE09E */
extern uint16 tqi_lim_dif_ctl_act_ref; /* 430069: 0xE0A0 */
extern uint16 tqfr; /* 430069: 0xE0A4 */
extern uint16 tq_loss; /* 430069: 0xE0A8 */
extern uint16 tqfr_add; /* 430069: 0xE0B0 */
extern uint16 x_E08C, x_E0AC;
extern sint16 tqi_lim_dif_ctl; /* 430069: 0xE09C */
extern const uint16 c_t_tqi_lim; /* 430069: 0x70918 */
extern const uint16 c_t_tqi_lim_act_thd; /* 430069: 0x7091A */
extern const uint16 c_tq_loss_hpa; /* 430069: 0x709AA */
extern const uint16 c_tqi_lim_dif_ctl_act_thd; /* 430069: 0x709CC */
extern const uint16 c_tqi_lim_max_dec; /* 430069: 0x709CE */
extern const uint16 c_tqi_msr_cru_ad_ofs; /* 430069: 0x709D0 */
extern const uint16 c_tqi_dif_i_max; /* 430069: 0x70E8C */
extern const uint16 c_tqi_dif_i_min; /* 430069: 0x70E8E */
extern const uint16 c_tqi_lim_dif_i_max; /* 430069: 0x70E90 */
extern const uint16 c_tqi_lim_dif_i_min; /* 430069: 0x70E92 */
extern const uint16 c_6C0C2[];
extern const uint8 c_6DA70[];
extern void fmon_report(struct fmon *p, const uint8 *c);
extern uint16 tab_dmap_bw_u16(uint16 t, uint16 x, uint16 y);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern sint16 add_s16_sat(uint16 a, uint16 b), clamp_s16(uint16 x, uint16 lo, uint16 hi);

/* Compute air-mass/load limit terms fac_tqi_cor, fac_tqi_cor_iga, and tqi_tps_av_ref. */
void ee_load_limit_calc(void) /* 430069: 0x10F24 */
{
    uint16 a, b;
    fac_tqi_cor = mulfrac_u16(amb_press_norm, (uint16)maf_add_tia_fac * fac_tco_tqi);
    fac_tqi_cor_iga = mulfrac_u16(fac_tqi_cor, fac_iga_tqr);
    tqi_tps_av_ref = tab_dmap_bb_u16(DTAB_405A, n_32, maf_sub_diag_ref >> 8);
    if (lv_tps_close_dir)
        x_E072 = lerp_u16(x_E072, tqi_tps_av_ref << 6, tab_dcurve_w_u8(DTAB_40B2, tps_av) << 8);
    else
        x_E072 = lerp_u16(x_E072, tqi_tps_av_ref << 6, tab_dcurve_w_u8(DTAB_40BA, tps_av) << 8);
    if (flag_igk_on && !opst_stop && !opst_start)
        tqi_tps_av_ref_mmv = x_E072 >> 6;
    tqi_tps_av_mmv_cor = mul_u16_shr13_sat(tqi_tps_av_ref_mmv, fac_tqi_cor_iga);
    tqi_tps_maf_iga_cor = mulfrac_u16(tqi_tps_maf, fac_iga_tqr);
    tqi_dif = sub_u16_s16_sat(tqi_tps_maf_iga_cor << 5, tqi_tps_av_cor);
    tab_axis_x_u16(ldpm_tqi_dif_1, tqi_dif + 0x8000);
    tqi_ctl_dif_p = tab_curve_u16(ip_tqi_dif_p__tqi_dif) - 0x8000;
    tqi_ctl_dif_i = clamp_s16(add_s16_sat(tqi_ctl_dif_i, tab_curve_u16(ip_tqi_dif_i__tqi_dif) - 0x8000), c_tqi_dif_i_min, c_tqi_dif_i_max);
    tqi_ctl_dif = add_s16_sat(tqi_ctl_dif_p, tqi_ctl_dif_i);
    a = tab_curve_near_u16(c_6C0C2, n_32);
    tqi_ctl_dif_lim = clamp_s16(tqi_ctl_dif, -a, a);
    tqi_tps_av_cor = add_u16_s16_sat(tqi_tps_av_mmv_cor << 5, tqi_ctl_dif_lim);
    if (tqi_tps_av_cor > 0x7FFF)
        tqi_tps_av_cor = 0x7FFF;
    if (x_E088 > tqi_msr)
        a = add_u16_sat(x_E088, c_tqi_msr_cru_ad_ofs);
    else
        a = add_u16_sat(tqi_msr, c_tqi_msr_cru_ad_ofs);
    b = add_u16_sat(add_u16_sat(x_E040, tab_dmap_bw_u16(DTAB_40CA, n_32, pvs_cor_rpl)),
                    tab_dcurve_w_u16(DTAB_40D6, t_ast));
    if (a > b)
        tqi_lim_max_1 = a;
    else
        tqi_lim_max_1 = b;
#if SW_GEN >= 430055
    if (add_u16_sat(tqi_amt, c_tqi_msr_cru_ad_ofs) < tqi_lim_max_1) {
    } else
        tqi_lim_max_1 = add_u16_sat(tqi_amt, c_tqi_msr_cru_ad_ofs);
#endif
    if (tqi_lim_max_1 > 0x03FF)
        tqi_lim_max_1 = 0x03FF;
    if (tqi_lim_max_1 >= tqi_lim_max) {
        tqi_lim_max = tqi_lim_max_1;
        x_E08C = tqi_lim_max_1 << 6;
        x_E08E = c_t_tqi_lim - 1;
    } else if (x_E08E != 0)
        x_E08E--;
    else {
        if (x_E08C >= c_tqi_lim_max_dec)
            x_E08C = x_E08C - c_tqi_lim_max_dec;
        else
            x_E08C = 0;
        tqi_lim_max = x_E08C >> 6;
        if (tqi_lim_max < tqi_lim_max_1)
            tqi_lim_max = tqi_lim_max_1;
    }
    tqi_lim_dif = sub_s16_sat(tqi_lim_max << 5, tqi_tps_av_cor);
    tab_axis_x_u16(ldpm_tqi_lim_dif_1, tqi_lim_dif + 0x8000);
    tqi_lim_dif_p = tab_curve_u16(ip_tqi_lim_dif_p__tqi_lim_dif) - 0x8000;
    tqi_lim_dif_i = clamp_s16(add_s16_sat(tqi_lim_dif_i, tab_curve_u16(ip_tqi_lim_dif_i__tqi_lim_dif) - 0x8000), c_tqi_lim_dif_i_min, c_tqi_lim_dif_i_max);
    tqi_lim_dif_ctl = add_s16_sat(tqi_lim_dif_p, tqi_lim_dif_i) >> 5;
    if (tqi_lim_dif_ctl > 0) {
        if (!lv_tqi_lim) {
            tqi_lim_ctr++;
            if (tqi_lim_ctr < 1)
                tqi_lim_ctr = 0xFFFF;
            x_E090 = 0;
        }
        tqi_lim_dif_ctl_act = tqi_lim_dif_ctl;
        if (tqi_lim_dif_ctl_act > tqi_lim_dif_ctl_act_max) {
            tqi_lim_dif_ctl_act_max = tqi_lim_dif_ctl_act;
            v_40027 = n_32;
            v_40028 = tco;
            v_404E6 = pvs_av;
            v_404E8 = tps_av;
            v_404EA = isapwm_cor_isa;
            v_404EC = maf_kgh;
            v_404EE = amb_press;
        }
        lv_tqi_lim = 1;
        x_E090++;
        if (x_E090 < 1)
            x_E090 = 0xFFFF;
        if (x_E090 > t_tqi_lim_max_save)
            t_tqi_lim_max_save = x_E090;
    } else {
        tqi_lim_dif_ctl_act = 0;
        lv_tqi_lim = 0;
    }
    if (!b_FD16_4) {
        if (tqi_lim_dif_ctl_act >= c_tqi_lim_dif_ctl_act_thd) {
            if (t_tqi_lim_act >= c_t_tqi_lim_act_thd) {
                fmon_fault_type = 1;
                FLT_REPORT(FLT_115, c_6DA70, lv_err_tqi_lim)
            } else
                t_tqi_lim_act++;
        } else {
            t_tqi_lim_act = 0;
            if (lv_err_tqi_lim) {
                FLT_REPORT(FLT_115, c_6DA70, lv_err_tqi_lim)
            }
        }
    } else
        t_tqi_lim_act = 0;
    tqi_lim_dif_ctl_act_ref = div_u32_u16_sat((uint32)tqi_lim_dif_ctl_act << 13, fac_tqi_cor_iga);
    if (tqi_lim_dif_ctl_act_ref > 0x03FF)
        tqi_lim_dif_ctl_act_ref = 0x03FF;
    tqi_lim = sub_u16_sat(tqi_pvs_ref, tqi_lim_dif_ctl_act_ref);
    tqfr = tab_dmap_bw_u16(DTAB_40DE, n_32, maf);
    if (flag_ac_delay_armed) {
        if (!b_FD08_15) {
            t_acc = 0;
            b_FD08_15 = flag_ac_delay_armed;
        }
        tq_loss_acc = mul_u16_shr8_sat_b(tab_dmap_bb_u16(DTAB_40EA, n_32, tq_accin_can),
                         tab_dcurve_b_u8(DTAB_40F6, t_acc) << 1) > 0x7FFF ? 0x7FFF :
                 mul_u16_shr8_sat_b(tab_dmap_bb_u16(DTAB_40EA, n_32, tq_accin_can),
                         tab_dcurve_b_u8(DTAB_40F6, t_acc) << 1);
        if (t_acc != 0xFF)
            t_acc++;
    } else {
        if (b_FD08_15) {
            t_acc = 0;
            b_FD08_15 = flag_ac_delay_armed;
            x_E0AC = tq_loss_acc;
        }
        if (t_acc != 0xFF) {
            tq_loss_acc = mul_u16_shr8_sat_b(x_E0AC, tab_dcurve_b_u8(DTAB_40FE, t_acc) << 1) > 0x7FFF ? 0x7FFF :
                     mul_u16_shr8_sat_b(x_E0AC, tab_dcurve_b_u8(DTAB_40FE, t_acc) << 1);
            t_acc++;
        } else
            tq_loss_acc = 0;
    }
#if SW_GEN >= 430055
    a = add_u16_sat(tqfr_add, add_u16_sat(tqfr_st, add_u16_sat(tq_loss_ecf, add_u16_sat(tqfr, tq_loss_acc))));
    if (lv_hpa)
        a = add_u16_sat(a, c_tq_loss_hpa << 5);
    tq_loss = a > 0x7FFF ? 0x7FFF : a;
#else
    tq_loss = add_u16_sat(tqfr_add, add_u16_sat(tqfr_st, add_u16_sat(tq_loss_ecf, add_u16_sat(tqfr, tq_loss_acc)))) > 0x7FFF ? 0x7FFF :
             add_u16_sat(tqfr_add, add_u16_sat(tqfr_st, add_u16_sat(tq_loss_ecf, add_u16_sat(tqfr, tq_loss_acc))));
#endif
    x_E040 = tq_loss >> 5;
}

/* Initialize tqfr_st from startup coolant temperature curve and clear tq_loss_acc. */
void ee_tco_st_curve_init(void) /* 430069: 0x114B2 */
{
    tqfr_st = tab_curve_near_u16(c_6C106, tco_st);
    tq_loss_acc = 0;
    b_FD08_15 = flag_ac_delay_armed;
}

/* ee_load_tco_term_calc (037 f37_115BE): tqfr_add, the coolant-temperature term of the load-limit sum in ee_load_limit_calc (carved) */

void ee_load_tco_term_calc(void) /* 430069: 0x116FE */
{
    tqfr_add = tab_dmap_bb_u16(DTAB_4116, tco, v_40434);
}

void ee_load_rec_xe092(void) /* 430069: 0x114CC */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE092, 20, 9)) {
        t_tqi_lim_max_save = *p;
        tqi_lim_ctr = p[1];
        tqi_lim_dif_ctl_act_max = p[2];
        v_404E6 = p[3];
        v_404E8 = p[4];
        v_404EA = p[5];
        v_404EC = p[6];
        v_404EE = p[7];
        v_40027 = ((uint8 *)p)[16];
        v_40028 = ((uint8 *)p)[17];
    } else {
        t_tqi_lim_max_save = 0;
        tqi_lim_ctr = 0;
        tqi_lim_dif_ctl_act_max = 0;
        v_404E6 = 0;
        v_404E8 = 0;
        v_404EA = 0;
        v_404EC = 0;
        v_404EE = 0;
        v_40027 = 0;
        v_40028 = 0;
    }
    ee_tco_st_curve_init();
}

void ee_store_rec_xe092(void) /* 430069: 0x1158C */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = t_tqi_lim_max_save;
    p[1] = tqi_lim_ctr;
    p[2] = tqi_lim_dif_ctl_act_max;
    p[3] = v_404E6;
    p[4] = v_404E8;
    p[5] = v_404EA;
    p[6] = v_404EC;
    p[7] = v_404EE;
    ((uint8 *)p)[16] = v_40027;
    ((uint8 *)p)[17] = v_40028;
    EE_STORE(EE_REC_XE092, 20, 9);
}

void ee_load_pvs_h_r_flags(void) /* 430069: 0x13748 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD10, 4, 1)) {
        lv_pvs_h_r_1 = nzb(*(uint8 *)p);
        lv_pvs_h_r_2 = nzb(((uint8 *)p)[1]);
    } else {
        lv_pvs_h_r_1 = 0;
        lv_pvs_h_r_2 = 0;
    }
}

void ee_store_pvs_h_r_flags(void) /* 430069: 0x137A6 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (lv_pvs_h_r_1 && b_FD10_4)
        *(uint8 *)p = 1;
    else
        *(uint8 *)p = 0;
    if (lv_pvs_h_r_2 && b_FD10_5)
        ((uint8 *)p)[1] = 1;
    else
        ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_BFD10, 4, 1);
}

void ee_load_rec_v40588(void) /* 430069: 0x1525A */
{
    uint8 *d, *s;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40588, 30, 14)) {
        d = v_40588;
        s = (uint8 *)p;
        for (i = 0; i < 14; i++) {
            *d = *s;
            d++;
            s++;
        }
        if (eol_test_mode == 2) {
            d = v_40596;
            s = (uint8 *)p + 14;
            for (i = 0; i < 14; i++) {
                *d = *s;
                d++;
                s++;
            }
        }
    }
}

void ee_store_rec_v40588(void) /* 430069: 0x152E4 */
{
    uint8 *s, *d;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    s = v_40588;
    d = (uint8 *)p;
    for (i = 0; i < 14; i++) {
        *d = *s;
        s++;
        d++;
    }
    s = v_40596;
    d = (uint8 *)p + 14;
    for (i = 0; i < 14; i++) {
        *d = *s;
        s++;
        d++;
    }
    EE_STORE(EE_REC_V40588, 30, 14);
}

void ee_load_rec_v40508(void) /* 430069: 0x15388 */
{
    uint8 *d;
    uint8 *s;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40508, EE_V40508_LEN, FLT_064)) {
        d = v_40508;
        s = (uint8 *)p;
        for (i = 0; i < EE_V40508_WORDS; i++) {
            *d = *s;
            d++;
            s++;
        }
        d = v_40530;
        s = (uint8 *)p + EE_V40508_WORDS;
        for (i = 0; i < EE_V40508_WORDS; i++) {
            *d = *s;
            d++;
            s++;
        }
        d = v_40558;
        s = (uint8 *)p + EE_V40508_OFS_50;
        for (i = 0; i < 0x30; i++) {
            *d = *s;
            d++;
            s++;
        }
    } else
        ee_init20_init24_zero();
}

void ee_store_rec_v40508(void) /* 430069: 0x1542A */
{
    uint8 *s, *d;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    s = v_40508;
    d = (uint8 *)p;
    for (i = 0; i < FLT_040; i++) {
        *d = *s;
        s++;
        d++;
    }
    s = v_40530;
    d = (uint8 *)p + FLT_040;
    for (i = 0; i < FLT_040; i++) {
        *d = *s;
        s++;
        d++;
    }
    s = v_40558;
    d = (uint8 *)p + EE_V40508_OFS_80;
    for (i = 0; i < 48; i++) {
        *d = *s;
        s++;
        d++;
    }
    EE_STORE(EE_REC_V40508, EE_V40508_LEN, FLT_064);
}

/* Zero the v_init20_40508 and init24 diagnostic record structures. */
void ee_init20_init24_zero(void) /* 430069: 0x154BA */
{
    struct init20 *p;
    struct init24 *q;
    p = &v_init20_40508;
    p->w00 = 0;
    p->w02 = -1;
    p->w04 = 0;
    p->w06 = 0;
    p->w08 = 0;
    p->w0A = 0;
    p->w0C = -1;
    p->w0E = -1;
    p->w10 = -1;
    p->w12 = -1;
    p->w14 = -1;
    p->w16 = 0;
    p->w18 = 0;
    p->w1A = 0;
    p->w1C = -1;
    p->w1E = -1;
#if SW_GEN >= 430066
    p->w20 = 0;
    p->w24 = -1;
    p->w22 = -1;
    p->w26 = 0;
#else   /* 430037: 18-word records, the tails differ */
    p->w20 = -1;
    p->w22 = 0;
#endif
    p = &v_init20_40530;
    p->w00 = 0;
    p->w02 = -1;
    p->w04 = 0;
    p->w06 = 0;
    p->w08 = 0;
    p->w0A = 0;
    p->w0C = -1;
    p->w0E = -1;
    p->w10 = -1;
    p->w12 = -1;
    p->w14 = -1;
    p->w16 = 0;
    p->w18 = 0;
    p->w1A = 0;
    p->w1C = -1;
    p->w1E = -1;
#if SW_GEN >= 430066
    p->w20 = 0;
    p->w24 = -1;
    p->w22 = -1;
    p->w26 = 0;
#else
    p->w20 = 0;
    p->w22 = -1;
#endif
    q = &v_init24_40558;
    q->w1C = -1;
    q->w1E = 0;
    q->w20 = -1;
    q->w22 = 0;
    q->w24 = 0;
    q->w26 = -1;
    q->w00 = -1;
    q->w02 = 0;
    q->w04 = 0;
    q->w06 = -1;
    q->w08 = 0;
    q->w0A = -1;
    q->w0C = -1;
    q->w0E = 0;
    q->w10 = -1;
    q->w12 = 0;
    q->w14 = 0;
    q->w16 = -1;
    q->w18 = -1;
    q->w1A = 0;
    q->w28 = 0;
    q->w2A = -1;
    q->w2C = 0;
    q->w2E = -1;
}

void ee_load_rec_v405a4(void) /* 430069: 0x156BC */
{
    uint16 *p;
    p = ee_record_scratch;
#if SW_GEN >= 430055
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V405A4, 6, 2)) {
        v_405A4 = *p;
        v_405A6 = p[1];
    } else {
        v_405A4 = 0;
        v_405A6 = 0;
    }
#else   /* 430037 record: two words, a byte (n_lim_ctr), checksum at +6 */
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V405A4, 8, 3)) {
        v_405A4 = *p;
        v_405A6 = p[1];
        n_lim_ctr = ((uint8 *)p)[4];
    } else {
        v_405A4 = 0;
        v_405A6 = 0;
        n_lim_ctr = 0;
    }
#endif
}

void ee_store_rec_v405a4(void) /* 430069: 0x15714 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = v_405A4;
    p[1] = v_405A6;
#if SW_GEN < 430055   /* 430037 adds n_lim_ctr and a zero pad byte to the record */
    ((uint8 *)p)[4] = n_lim_ctr;
    ((uint8 *)p)[5] = 0;
#endif
    p[EE15714_CHK] = crc16_far((const far_uint8 *)ee_record_scratch, EE15714_PAYLOAD);
    ee_write_block(EE_REC_V405A4, EE15714_PAYLOAD + 2, 1);
}

void ee_load_tps_ad_bol(void) /* 430069: 0x1B2F2; name inferred */
{
    register uint16 *p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE176, 12, 5)) {
        v_tps_ad_bol_1 = *p;
        v_tps_ad_bol_2 = p[1];
        v_tps_ad_lih_1 = p[2];
        v_tps_ad_lih_2 = p[3];
        if (p[4] == EE_FLAG_OFF)
            tps_ad_bol_req = 0;
        else
            tps_ad_bol_req = 1;
    } else {
        v_tps_ad_bol_1 = (uint16)c_v_tps_ad_bol_ini_1 << 2;
        v_tps_ad_bol_2 = (uint16)c_v_tps_ad_bol_ini_2 << 2;
        v_tps_ad_lih_1 = (uint16)c_v_tps_sp_lih_1 << 2;
        v_tps_ad_lih_2 = (uint16)c_v_tps_sp_lih_2 << 2;
        tps_ad_bol_req = 1;
    }
}

void ee_store_tps_ad_bol(void) /* 430069: 0x1B38C; name inferred */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = v_tps_ad_bol_1;
    p[1] = v_tps_ad_bol_2;
    p[2] = v_tps_ad_lih_1;
    p[3] = v_tps_ad_lih_2;
    if ((uint8)tps_ad_bol_req == 1)
        p[4] = EE_FLAG_ON;
    else
        p[4] = EE_FLAG_OFF;
    EE_STORE(EE_REC_XE176, 12, 5);
}

void ee_load_rec_v406b2(void) /* 430069: 0x1BDBE */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V406B2, 8, 3)) {
#if SW_GEN >= 430066
        if (((uint8 *)p)[4] == 0x40)
            b_FD9C_5 = 1;
        else
            b_FD9C_5 = 0;
        v_406B2 = *p;
        v_406B4 = p[1];
#else   /* 430037 record: flag byte first, words at +2 / +4 */
        if (*(uint8 *)p == 0x40)
            b_FD9C_5 = 1;
        else
            b_FD9C_5 = 0;
        v_406B2 = p[1];
        v_406B4 = p[2];
#endif
    } else
        b_FD9C_5 = 0;
}

void ee_store_rec_v406b2(void) /* 430069: 0x1BE20 */
{
    uint16 *p;
    p = ee_record_scratch;
#if SW_GEN >= 430066
    if (b_FD9C_5)
        ((uint8 *)p)[4] = 0x40;
    else
        ((uint8 *)p)[4] = 2;
    ((uint8 *)p)[5] = 0;
    p[0] = v_406B2;
    p[1] = v_406B4;
#else   /* 430037 record: flag byte, 0, two words, checksum */
    if (b_FD9C_5)
        ((uint8 *)p)[0] = 0x40;
    else
        ((uint8 *)p)[0] = 2;
    ((uint8 *)p)[1] = 0;
    p[1] = v_406B2;
    p[2] = v_406B4;
#endif
    EE_STORE(EE_REC_V406B2, 8, 3);
}

void ee_load_cat_variant(void) /* 430069: 0x1D968; name inferred */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && ee_read_block(EE_REC_V400F7, 4, 1) == 1 && p[1] == crc16_far((const far_uint8 *)ee_record_scratch, 2)) {
        switch (*(uint8 *)p) {
        case 6:
            if (c_conf_cat == 0)
                goto ok6;
            cat_conf_variant = 0;
            cat_conf_submode = 0;
            break;
        case 7:
            if (c_conf_cat == 1) {
                cat_conf_variant = 7;
                cat_conf_submode = 4;
                flag_eol_mode_active = 1;
                cfg_cat_obd_en = 0;
                eol_test_mode = 2;
            } else {
                cat_conf_variant = 0;
                cat_conf_submode = 0;
            }
            break;
        case 8:
            if (c_conf_cat == 4) {
                cat_conf_variant = 8;
                cat_conf_submode = 5;
                flag_eol_mode_active = 1;
                cfg_cat_obd_en = 0;
                eol_test_mode = 2;
            } else {
                cat_conf_variant = 0;
                cat_conf_submode = 0;
            }
            break;
        case 9:
            if (c_conf_cat == 4) {
                cat_conf_variant = 9;
                cat_conf_submode = 4;
                flag_eol_mode_active = 1;
                cfg_cat_obd_en = 0;
                eol_test_mode = 2;
                cfg_cat_2bank_4o2 = 0;
                cfg_cat_2bank_2o2 = 1;
            } else {
                cat_conf_variant = 0;
                cat_conf_submode = 0;
            }
            break;
        case 0:
            cat_conf_variant = 0;
            cat_conf_submode = 0;
            break;
        ok6:
            cat_conf_variant = 6;
            cat_conf_submode = 2;
            flag_eol_mode_active = 1;
            cfg_cat_obd_en = 0;
            eol_test_mode = 1;
        }
    }
}

void ee_store_rec_v400f7(void) /* 430069: 0x1DA76 */
{
    uint16 *p;
    uint8 x;
    if (cfg_cat_obd_en || b_FD1E_0 || !flag_eol_mode_active)
        x = 0;
    else
        x = cat_conf_variant;
    p = ee_record_scratch;
    *(uint8 *)p = x;
    ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_V400F7, 4, 1);
}

/* Set canister-purge status bits m in v_40133, clear cppwm, and ramp cp_fac. */
void ee_cp_fault_flag_set(uint8 m) /* 430069: 0x20024 */
{
    v_40133 |= m;
    if (b_FD94_2)
        b_FD94_15 = 1;
    cppwm = 0;
    cp_fac_ramp(0);
}

extern uint8 vls_up_1_6; /* 430069: 0x4014F */
extern uint8 v_4013D[6], v_u8_arr_40143[6], v_40149[6];
extern uint8 v_40719, v_40D0E, v_40E7C;
extern uint16 vls_dif_val_1_1; /* 430069: 0xE1C8 */
extern uint16 vls_dif_val_1_2; /* 430069: 0xE1CA */
extern uint16 vls_dif_val_1_3; /* 430069: 0xE1CC */
extern uint16 vls_dif_val_2_4; /* 430069: 0xE1CE */
extern uint16 vls_dif_val_2_5; /* 430069: 0xE1D0 */
extern uint16 vls_dif_val_2_6; /* 430069: 0xE1D2 */
extern uint16 x_E45E[6];
extern uint8 x_E33B, x_u8_E37C, x_u8_E37D;
extern volatile uint8 x_u8_E378;
extern volatile uint16 x_u16_E37C;
extern sint32 x_s32_E378;
extern uint8 i_FB8C[6];
extern const uint16 c_ti_ad_max_cyl_lam; /* 430069: 0x70958 */
extern const uint16 c_ti_ad_min_cyl_lam; /* 430069: 0x7095A */
extern const uint16 c_ti_max_cyl_lam; /* 430069: 0x7096A */
extern const uint16 c_ti_min_cyl_lam; /* 430069: 0x7096C */
extern const uint16 c_vls_cyc_ratio_mv_max; /* 430069: 0x70A06 */
extern const uint8 c_fac_cp_cyl_lam_ad_max; /* 430069: 0x70B58 */
extern const uint8 c_toil_min_cyl_lam; /* 430069: 0x70D59 */
extern const uint8 c_vls_dif_max_cyl_lam; /* 430069: 0x70DA9 */
extern const uint8 c_vls_max_cyl_lam; /* 430069: 0x70DB7 */
extern const uint8 c_vls_min_cyl_lam; /* 430069: 0x70DBA */
extern const uint8 c_EC598[6], c_EC59E[], c_EC5AA[], c_EC5B2[], c_EC5BA[], c_EC5C2[], c_EC5CA[], c_EC5D2[], c_EC5DE[];
extern uint16 mul_u16_shr6_sat(uint16 a, uint16 b);


/* Per-cylinder fuel/air adaptation update step. */
void ee_cyl_adapt_step(void) /* 430069: 0x215D2, 430037: 0x21B8C */
{
    if (c_EC598[cyl_idx_cur] == 0) {
        if (v_40D0E != 0 && !vls_up_sample_inhibit_1)
            v_40D0E--;
    } else {
        if (v_40E7C != 0 && !vls_up_sample_inhibit_2)
            v_40E7C--;
    }

    if (c_EC598[cyl_idx_cur] == 0) {
        x_u8_E37C = tab_dcurve_w_u8((uint16)c_EC5AA, vls_cyc_ratio_mv_1);
        x_u8_E37D = tab_dcurve_w_u8((uint16)c_EC5BA, maf_kgh);
    } else {
        x_u8_E37C = tab_dcurve_w_u8((uint16)c_EC5B2, vls_cyc_ratio_mv_2);
        x_u8_E37D = tab_dcurve_w_u8((uint16)c_EC5C2, maf_kgh);
    }

    x_u8_E378 = add_u16_sat(
        sub_u16_sat(0x03C0 - ((uint16)cam_av_ex + 0x00A0), ((uint16)c_cam_op_ex + 0x01D2) >> 1),
        mul_u16_shr6_sat(
            tab_dmap_ww_u16(c_EC59E, n_engine, maf),
            ((uint16)(x_u8_E37C * x_u8_E37D) >> 8) + 0x0040)) >> 4;

    if (x_u8_E378 > 0x78)
        crk_cyl_lam_by_firing_order[cyl_idx_cur] = 0x78;
    else
        crk_cyl_lam_by_firing_order[cyl_idx_cur] = x_u8_E378;

    if (x_E45E[cyl_idx_cur] > 0x00FF)
        vls_up_1_6 = vls_by_firing_order[cyl_idx_cur] = 0xFF;
    else
        vls_up_1_6 = vls_by_firing_order[cyl_idx_cur] = (uint8)x_E45E[cyl_idx_cur];

    if (flt_cp_valve_stage || flt_crank_cam_sync || b_FDB2_3 || vanos_bank_a_state == 3 || flt_crank_sensor
        || flt_tco_plaus || flt_maf_sensor || flt_tps_plaus || flt_sa_valve_stage || b_FDC2_15
        || b_FDC2_13 || b_FDB6_1 || flt_cp_purge_flow || flt_sa_flow_diag || flt_knock_cyl1
        || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6) {
        ti_cyl_lam_by_firing_order[cyl_idx_cur] = OFS16_ZERO;
        if (c_EC598[cyl_idx_cur] == 0) {
            x_E1DC[0] = OFS16_ZERO;
            return;
        } else {
            x_E1DC[1] = OFS16_ZERO;
            return;
        }
    }

    tab_axis_x_u16(ldpm_n_15, n_engine);
    if (toil > c_toil_min_cyl_lam
        && tab_curve_u8(ip_maf_max_cyl_lam__n) > maf_high_byte
        && tab_curve_u8(ip_maf_min_cyl_lam__n) < maf_high_byte) {
        if ((c_EC598[cyl_idx_cur] == 0 && (lam_state_1_bank_1 & 8) != 0 && vls_cyc_ratio_mv_1 < c_vls_cyc_ratio_mv_max
             && !flt_misfire_cyl1 && !flt_misfire_cyl3 && !flt_misfire_cyl5 && !flt_o2_heat_up_b1 && !b_FDB4_5
             && !b_FDBC_14 && !flt_o2_up_b1_stuck && !b_FDB6_0 && !flt_o2_up_bank1 && !b_FDB4_15
             && !b_FDB4_14 && !flt_o2_up_b1_diag)
            || (c_EC598[cyl_idx_cur] != 0 && (lam_state_1_bank_2 & 8) != 0 && vls_cyc_ratio_mv_2 < c_vls_cyc_ratio_mv_max
                && !flt_misfire_cyl2 && !flt_misfire_cyl4 && !flt_misfire_cyl6 && !flt_o2_heat_up_b2 && !b_FDB4_7
                && !b_FDBC_15 && !flt_o2_up_b2_stuck && !b_FDB6_10 && !flt_o2_up_bank2 && !b_FDB6_9
                && !b_FDB6_8 && !flt_o2_up_b2_diag)) {
            if (c_EC598[cyl_idx_cur] == 0) {
                if (absdiff_s16(v_40149[cyl_idx_cur], vls_by_firing_order[cyl_idx_cur]) < c_vls_dif_max_cyl_lam
                    && vls_by_firing_order[cyl_idx_cur] < c_vls_max_cyl_lam
                    && vls_by_firing_order[cyl_idx_cur] > c_vls_min_cyl_lam
                    && v_40D0E == 0) {
                    v_u8_arr_40143[cyl_idx_misfire] = sub_s8_sat((uint8)(((uint16)vls_by_firing_order[cyl_idx_cur] + (uint16)vls_by_firing_order[v_40085]) >> 1), vls_by_firing_order[cyl_idx_misfire]);
                    switch (cyl_idx_misfire) {
                    case 0:
                        vls_dif_val_1_1 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                        break;
                    case 2:
                        vls_dif_val_1_3 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                        break;
                    case 4:
                        vls_dif_val_1_2 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                    }
                    switch (cyl_idx_misfire) {
                    case 0:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_1_1 + OFS16_ZERO);
                        break;
                    case 2:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_1_3 + OFS16_ZERO);
                        break;
                    case 4:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_1_2 + OFS16_ZERO);
                    }
                    x_s32_E37C = (sint32)(sint16)(ti_cyl_lam_by_firing_order[cyl_idx_misfire] - OFS16_ZERO)
                               + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                               - (sint32)(sint16)(x_E1DC[0] - OFS16_ZERO)
                               + OFS16_ZERO;
                    if (x_s32_E37C < 0)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_min_cyl_lam;
                    else if (x_s32_E37C > 0xFFFF)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_max_cyl_lam;
                    else if (x_u16_E37C < c_ti_min_cyl_lam)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_min_cyl_lam;
                    else if (x_u16_E37C > c_ti_max_cyl_lam)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_max_cyl_lam;
                    else
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = x_u16_E37C;

                    tab_axis_x_u16(ldpm_n_15, n_engine);
                    if (tab_curve_u8(ip_maf_min_cyl_lam_ad__n) < maf_high_byte
                        && tab_curve_u8(ip_maf_max_cyl_lam_ad__n) > maf_high_byte
                        && v_40719 < c_fac_cp_cyl_lam_ad_max)
#if SW_GEN >= 430064
                        if (vb_adc_raw > c_70C38)
#endif
                    {
                        ti_cyl_lam_by_firing_order[0] = OFS16_ZERO;
                        ti_cyl_lam_by_firing_order[2] = OFS16_ZERO;
                        ti_cyl_lam_by_firing_order[4] = OFS16_ZERO;
                        switch (cyl_idx_misfire) {
                        case 0:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_1_1 + OFS16_ZERO);
                            break;
                        case 2:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_1_3 + OFS16_ZERO);
                            break;
                        case 4:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_1_2 + OFS16_ZERO);
                        }
                        x_u16_E37C = x_E1D8[0];
                        x_s32_E378 = (sint32)(sint16)(ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] - OFS16_ZERO)
                                   + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                                   - (sint32)(sint16)(x_u16_E37C - OFS16_ZERO)
                                   + OFS16_ZERO;
                        if (x_s32_E378 < 0)
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_ad_min_cyl_lam;
                        else if (x_s32_E378 > 0xFFFF)
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_ad_max_cyl_lam;
                        else
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = clamp_u16((uint16)x_s32_E378, c_ti_ad_min_cyl_lam, c_ti_ad_max_cyl_lam);
                    }
                    if (cyl_idx_cur == 0) {
                        x_E1DC[0] = div_u32_u16_sat((uint32)ti_cyl_lam_by_firing_order[0] + ti_cyl_lam_by_firing_order[2] + ti_cyl_lam_by_firing_order[4], 3);
                        x_E1D8[0] = div_u32_u16_sat((uint32)ti_ad_cyl_lam_by_firing_order[0] + ti_ad_cyl_lam_by_firing_order[2] + ti_ad_cyl_lam_by_firing_order[4], 3);
                    }
                } else {
                    vls_dif_val_1_1 = 0;
                    vls_dif_val_1_3 = 0;
                    vls_dif_val_1_2 = 0;
                }
            } else {
                if (absdiff_s16(v_40149[cyl_idx_cur], vls_by_firing_order[cyl_idx_cur]) < c_vls_dif_max_cyl_lam
                    && vls_by_firing_order[cyl_idx_cur] < c_vls_max_cyl_lam
                    && vls_by_firing_order[cyl_idx_cur] > c_vls_min_cyl_lam
                    && v_40E7C == 0) {
                    v_u8_arr_40143[cyl_idx_misfire] = sub_s8_sat((uint8)(((uint16)vls_by_firing_order[cyl_idx_cur] + (uint16)vls_by_firing_order[v_40085]) >> 1), vls_by_firing_order[cyl_idx_misfire]);
                    switch (cyl_idx_misfire) {
                    case 1:
                        vls_dif_val_2_5 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                        break;
                    case 3:
                        vls_dif_val_2_6 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                        break;
                    case 5:
                        vls_dif_val_2_4 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, n_engine, maf) << 8);
                    }
                    switch (cyl_idx_misfire) {
                    case 1:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_2_5 + OFS16_ZERO);
                        break;
                    case 3:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_2_6 + OFS16_ZERO);
                        break;
                    case 5:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, vls_dif_val_2_4 + OFS16_ZERO);
                    }
                    x_s32_E37C = (sint32)(sint16)(ti_cyl_lam_by_firing_order[cyl_idx_misfire] - OFS16_ZERO)
                               + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                               - (sint32)(sint16)(x_E1DC[1] - OFS16_ZERO)
                               + OFS16_ZERO;
                    if (x_s32_E37C < 0)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_min_cyl_lam;
                    else if (x_s32_E37C > 0xFFFF)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_max_cyl_lam;
                    else if (x_u16_E37C < c_ti_min_cyl_lam)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_min_cyl_lam;
                    else if (x_u16_E37C > c_ti_max_cyl_lam)
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_max_cyl_lam;
                    else
                        ti_cyl_lam_by_firing_order[cyl_idx_misfire] = x_u16_E37C;

                    tab_axis_x_u16(ldpm_n_15, n_engine);
                    if (tab_curve_u8(ip_maf_min_cyl_lam_ad__n) < maf_high_byte
                        && tab_curve_u8(ip_maf_max_cyl_lam_ad__n) > maf_high_byte
                        && v_40719 < c_fac_cp_cyl_lam_ad_max)
#if SW_GEN >= 430064
                        if (vb_adc_raw > c_70C38)
#endif
                    {
                        ti_cyl_lam_by_firing_order[1] = OFS16_ZERO;
                        ti_cyl_lam_by_firing_order[3] = OFS16_ZERO;
                        ti_cyl_lam_by_firing_order[5] = OFS16_ZERO;
                        switch (cyl_idx_misfire) {
                        case 1:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_2_5 + OFS16_ZERO);
                            break;
                        case 3:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_2_6 + OFS16_ZERO);
                            break;
                        case 5:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, vls_dif_val_2_4 + OFS16_ZERO);
                        }
                        x_u16_E37C = x_E1D8[1];
                        x_s32_E378 = (sint32)(sint16)(ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] - OFS16_ZERO)
                                   + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                                   - (sint32)(sint16)(x_u16_E37C - OFS16_ZERO)
                                   + OFS16_ZERO;
                        if (x_s32_E378 < 0)
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_ad_min_cyl_lam;
                        else if (x_s32_E378 > 0xFFFF)
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = c_ti_ad_max_cyl_lam;
                        else
                            ti_ad_cyl_lam_by_firing_order[cyl_idx_misfire] = clamp_u16((uint16)x_s32_E378, c_ti_ad_min_cyl_lam, c_ti_ad_max_cyl_lam);
                    }
                    if (cyl_idx_cur == 1) {
                        x_E1DC[1] = div_u32_u16_sat((uint32)ti_cyl_lam_by_firing_order[1] + ti_cyl_lam_by_firing_order[5] + ti_cyl_lam_by_firing_order[3], 3);
                        x_E1D8[1] = div_u32_u16_sat((uint32)ti_ad_cyl_lam_by_firing_order[1] + ti_ad_cyl_lam_by_firing_order[3] + ti_ad_cyl_lam_by_firing_order[5], 3);
                    }
                } else {
                    vls_dif_val_2_5 = 0;
                    vls_dif_val_2_6 = 0;
                    vls_dif_val_2_4 = 0;
                }
            }
            v_40149[cyl_idx_cur] = vls_by_firing_order[cyl_idx_cur];
            return;
        } else {
            ti_cyl_lam_by_firing_order[cyl_idx_cur] = OFS16_ZERO;
            if (c_EC598[cyl_idx_cur] == 0) {
                x_E1DC[0] = OFS16_ZERO;
                return;
            } else {
                x_E1DC[1] = OFS16_ZERO;
                return;
            }
        }
    } else {
        ti_cyl_lam_by_firing_order[cyl_idx_cur] = OFS16_ZERO;
        if (c_EC598[cyl_idx_cur] == 0) {
            x_E1DC[0] = OFS16_ZERO;
            return;
        } else {
            x_E1DC[1] = OFS16_ZERO;
            return;
        }
    }
}

void ee_load_rec_xe1d4(void) /* 430069: 0x220AC */
{
    struct cal22 *p;
    p = (struct cal22 *)ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_XE1D4, 18, p)) {
        vls_cyc_ratio_mv_by_bank[0] = p->w0;
        vls_cyc_ratio_mv_by_bank[1] = p->w1;
        ti_ad_cyl_lam_by_firing_order[0] = p->w2;
        ti_ad_cyl_lam_by_firing_order[1] = p->w3;
        ti_ad_cyl_lam_by_firing_order[2] = p->w4;
        ti_ad_cyl_lam_by_firing_order[3] = p->w5;
        ti_ad_cyl_lam_by_firing_order[4] = p->w6;
        ti_ad_cyl_lam_by_firing_order[5] = p->w7;
    } else {
        vls_cyc_ratio_mv_by_bank[0] = 0;
        vls_cyc_ratio_mv_by_bank[1] = 0;
        ti_ad_cyl_lam_by_firing_order[0] = OFS16_ZERO;
        ti_ad_cyl_lam_by_firing_order[1] = OFS16_ZERO;
        ti_ad_cyl_lam_by_firing_order[2] = OFS16_ZERO;
        ti_ad_cyl_lam_by_firing_order[3] = OFS16_ZERO;
        ti_ad_cyl_lam_by_firing_order[4] = OFS16_ZERO;
        ti_ad_cyl_lam_by_firing_order[5] = OFS16_ZERO;
    }
    ti_cyl_lam_by_firing_order[0] = OFS16_ZERO;
    ti_cyl_lam_by_firing_order[1] = OFS16_ZERO;
    ti_cyl_lam_by_firing_order[2] = OFS16_ZERO;
    ti_cyl_lam_by_firing_order[3] = OFS16_ZERO;
    ti_cyl_lam_by_firing_order[4] = OFS16_ZERO;
    ti_cyl_lam_by_firing_order[5] = OFS16_ZERO;
    x_E1DC[0] = OFS16_ZERO;
    x_E1DC[1] = OFS16_ZERO;
    x_E1D8[0] = div_u32_u16_sat((uint32)ti_ad_cyl_lam_by_firing_order[0] + ti_ad_cyl_lam_by_firing_order[2] + ti_ad_cyl_lam_by_firing_order[4], 3);
    x_E1D8[1] = div_u32_u16_sat((uint32)ti_ad_cyl_lam_by_firing_order[1] + ti_ad_cyl_lam_by_firing_order[3] + ti_ad_cyl_lam_by_firing_order[5], 3);
}

void ee_store_rec_xe1d4(void) /* 430069: 0x221EC */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = vls_cyc_ratio_mv_1;
    p[1] = vls_cyc_ratio_mv_2;
    p[2] = ti_ad_cyl_lam_1_1;
    p[3] = ti_ad_cyl_lam_2_5;
    p[4] = ti_ad_cyl_lam_1_3;
    p[5] = ti_ad_cyl_lam_2_6;
    p[6] = ti_ad_cyl_lam_1_2;
    p[7] = ti_ad_cyl_lam_2_4;
    EE_STORE(EE_REC_XE1D4, 18, 8);
}

/* Clear EEPROM mirror buffer words v_41FE2..v_41FE8 and related fields. */
void ee_v41fe2_buf_clear(void) /* 430069: 0x2253C */
{
    v_41FE2 = 0;
    v_41FE4 = 0;
    v_41FE6 = 0;
    v_41FE8 = 0;
    x_E5AE = 0;
    v_41FEA = 0;
    v_41FEC = 0;
    v_41FF0 = 0;
    v_41FF2 = 0;
    v_41FF4 = 0;
    v_41FF6 = 0;
    v_41FFA = 0;
    v_41FFC = 0;
#if SW_GEN >= 430056
    v_40155 = 0;
    v_40157 = 0;
    v_40158 = 0;
#endif
}

void ee_load_rec_v41fe2(void) /* 430069: 0x2257E */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V41FE2, EE_V41FE2_LEN, EE_V41FE2_CHK)) {
        v_41FE2 = *p;
        v_41FE4 = p[1];
        v_41FE6 = p[2];
        v_41FE8 = p[3];
        x_E5AE = p[4];
        v_41FEA = p[5];
        v_41FEC = p[6];
        v_41FF0 = p[7];
        v_41FF2 = p[8];
        v_41FF4 = p[9];
        v_41FF6 = p[10];
        v_41FFA = p[11];
        v_41FFC = p[12];
#if SW_GEN >= 430056
        v_40155 = ((uint8 *)p)[26];
        v_40157 = ((uint8 *)p)[27];
        v_40158 = ((uint8 *)p)[28];
#endif
    } else
        ee_v41fe2_buf_clear();
}

void ee_store_rec_v41fe2(void) /* 430069: 0x22646 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = v_41FE2;
    p[1] = v_41FE4;
    p[2] = v_41FE6;
    p[3] = v_41FE8;
    p[4] = x_E5AE;
    p[5] = v_41FEA;
    p[6] = v_41FEC;
    p[7] = v_41FF0;
    p[8] = v_41FF2;
    p[9] = v_41FF4;
    p[10] = v_41FF6;
    p[11] = v_41FFA;
    p[12] = v_41FFC;
#if SW_GEN >= 430056
    ((uint8 *)p)[26] = v_40155;
    ((uint8 *)p)[27] = v_40157;
    ((uint8 *)p)[28] = v_40158;
    EE_STORE(EE_REC_V41FE2, 32, 15);
#else   /* 430037 record: no v_40155 / v_40157 / v_40158, checksum at p[13] */
    EE_STORE(EE_REC_V41FE2, 28, 13);
#endif
}

void ee_load_rec_v40766(void) /* 430069: 0x23E0C */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40766, 8, 3)) {
#if SW_GEN >= 430066
        v_4015F = ((uint8 *)p)[2];
        v_40160 = ((uint8 *)p)[3];
        ctr_pvs_bls = ((uint8 *)p)[4];
        km_ctr_pvs_bls = *p;
#else   /* 430037 record: three bytes, then the word */
        v_4015F = *(uint8 *)p;
        v_40160 = ((uint8 *)p)[1];
        ctr_pvs_bls = ((uint8 *)p)[2];
        km_ctr_pvs_bls = p[2];
#endif
    } else {
        ctr_pvs_bls = 0;
        km_ctr_pvs_bls = 0;
    }
    t_bts_plaus = 0xFF;
    if (flt_brake_sw_plaus)
        b_FD26_8 = 1;
    if (flt_dmtl_valve_stage && (nzw(FMON(FLT_153).flags & 2) || nzw(FMON(FLT_153).flags & 4)))
        ee_cp_fault_flag_set(4);
    else
        v40133_mask_clr(4);
}

void ee_store_rec_v40766(void) /* 430069: 0x23EAC */
{
    struct ee_rec_40766 *r;
    r = (struct ee_rec_40766 *)ee_record_scratch;
    r->b4015F = v_4015F;
    r->b40160 = v_40160;
    r->b40154 = ctr_pvs_bls;
    r->w40766 = km_ctr_pvs_bls;
    r->chk = crc16_far((const far_uint8 *)ee_record_scratch, EE_REC_40766_PAYLOAD);
    ee_write_block(EE_REC_V40766, EE_REC_40766_PAYLOAD + 2, 1);
}

/* ee_reset_cause_report (037 f37_249FA): EEPROM job error state. A nonzero err_code_mu_mu / err_cod_1_mc_mu is kept in v_40164 / v_40165 with
   sys_ee_fault_flags bit 12 set (cleared when both are 0); the EEPROM fault 0x1000 is reported (fmon_report_ee) into
   b_FDBA_10, its v_410E8 bit cleared once tested. 430069 also reports fault 159 (error type 1) while err_code_mu_mu == 4. */
#if SW_GEN >= 430055
extern bit b_FDC4_15;
extern const uint8 c_6DE38[];
#endif
/* Latch reset cause err_code_mu_mu/err_cod_1_mc_mu and report EEPROM fault monitor status. */
void ee_reset_cause_report(void) /* 430069: 0x244C8 */
{
    if (err_code_mu_mu != 0 || err_cod_1_mc_mu != 0) {
        v_40164 = err_code_mu_mu;
        v_40165 = err_cod_1_mc_mu;
        sys_ee_fault_flags |= 0x1000;
    } else
        sys_ee_fault_flags &= 0xEFFF;
    fmon_report_ee(0x1000);
    b_FDBA_10 = fmon_fault_active;
    if (v_4155C & 0x20)
        v_410E8 &= FLT_W410E8_KEEP_MASK;
#if SW_GEN >= 430055
    if (err_code_mu_mu == 4) {
        fmon_fault_type = 1;
        FLT_REPORT(FLT_159, c_6DE38, b_FDC4_15)
    }
#endif
}

void ee_load_rec_v40164(void) /* 430069: 0x24550 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40164, 4, 1)) {
        v_40164 = *(uint8 *)p;
        v_40165 = ((uint8 *)p)[1];
    } else {
        v_40164 = 0;
        v_40165 = 0;
    }
}

void ee_store_rec_v40164(void) /* 430069: 0x245A8 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = v_40164;
    ((uint8 *)p)[1] = v_40165;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V40164, 4, 1);
}

#if SW_GEN >= 430055
/* ee_cal_cb5_latch (430069 only): copy calibration byte c_t_predrive_dly_max to predrive_delay_timer and latch vb_adc_raw/igk_adc_raw unless err_code_mu_mu == 4 */
extern const uint8 c_t_predrive_dly_max; /* 430069: 0x70CB5 */
extern uint8 x_E7DD;
void ee_cal_cb5_latch(void) /* 430069: 0x245EC */
{
    predrive_delay_timer = c_t_predrive_dly_max;
    if (err_code_mu_mu != 4) {
        x_E7DD = vb_adc_raw;
        x_E7DE = igk_adc_raw;
    }
}
#endif

void ee_load_ds2_command_triplet(void) /* 430069: 0x24C16 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40172, 6, 2)) {
        ds2_saved_cmd = *(uint8 *)p;
        ds2_saved_arg1 = ((uint8 *)p)[1];
        ds2_saved_arg2 = ((uint8 *)p)[2];
        v_40175 = ((uint8 *)p)[3];
    } else {
        ds2_saved_cmd = 0xFF;
        ds2_saved_arg1 = 0xFF;
        ds2_saved_arg2 = 0xFF;
        v_40175 = 0;
    }
}

void ee_store_ds2_command_triplet(void) /* 430069: 0x24C86 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = ds2_saved_cmd;
    ((uint8 *)p)[1] = ds2_saved_arg1;
    ((uint8 *)p)[2] = ds2_saved_arg2;
    ((uint8 *)p)[3] = v_40175;
    EE_STORE(EE_REC_V40172, 6, 2);
}

void ee_load_rec_xe2a0(void) /* 430069: 0x2B112 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE2A0, 4, 1))
        t_ast_rest = *p;
    else
        t_ast_rest = 0;
}

void ee_store_rec_xe2a0(void) /* 430069: 0x2B15E */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = t_ast_rest;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_XE2A0, 4, 1);
}

void ee_load_fault_store(void) /* 430069: 0x2B974 */
{
    struct cal2b *p;
    uint16 i;
    struct fmon *o;
    uint8 j;
    p = (struct cal2b *)ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V41972, 128, p)) {
        v_41972 = p->w0;
        sys_ee_fault_flags = p->w2;
        if (p->n <= FMON_SAVE_MAX) {
            fmem_active_cnt = p->n;
            fmem_stored_cnt = p->n;
        } else {
            fmem_active_cnt = FMON_SAVE_MAX;
            fmem_stored_cnt = FMON_SAVE_MAX;
        }
        for (i = 0; i < fmem_active_cnt; i++) {
            fmem_active_ids[i] = p->ids[i];
            fmem_stored_ids[i] = p->ids[i];
            o = v_411DA + fmem_active_ids[i];
            for (j = 0; (int)j < FMON_SAVE_LEN; j++)
                ((uint8 *)o)[j] = p->tab[j + FMON_SAVE_LEN * i];
            if (o->flags & FMON_FL_ACTIVE) {
                j = fmem_active_ids[i];
                FLT_SETI(i_FDB2, j);
            }
        }
    } else
        v_41972 = eng_run_time_ee;
}

void ee_store_fault_store(void) /* 430069: 0x2BA94; name inferred */
{
    uint16 *p;
    uint8 *q;
    uint8 i;
    uint8 j;
    p = ee_record_scratch;
    *p = v_41972;
    p[1] = sys_ee_fault_flags;
    if (fmem_active_cnt <= 10)
        v_401BE = fmem_active_cnt;
    else
        v_401BE = 10;
    ((uint8 *)p)[0x7C] = v_401BE;
    for (i = 0; i < v_401BE; i++) {
        *((uint8 *)p + 4 + i) = fmem_active_ids[i];
        q = (uint8 *)FMON_REC(fmem_active_ids[i]);
        for (j = 0; (sint16)j < 11; j++)
            *((uint8 *)p + 14 + (j + i * 11)) = *(q + j);
    }
    ((uint8 *)p)[0x7D] = 0;
    p[63] = crc16_far((const far_uint8 *)ee_record_scratch, 0x007E);
    ee_write_block(EE_REC_V41972, 0x0080, 1);
}

void ee_load_rec_xe2bb(void) /* 430069: 0x2D556 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE2BB, 8, 3)) {
        x_E2BB = *(uint8 *)p;
        x_E2BD = ((uint8 *)p)[1];
        x_E2BF = ((uint8 *)p)[2];
        x_E2C1 = ((uint8 *)p)[3];
        x_E2C3 = ((uint8 *)p)[4];
    } else {
        x_E2BB = 0x80;
        x_E2BD = 0x80;
        x_E2BF = 0x80;
        x_E2C1 = 0x80;
        x_E2C3 = 0x80;
    }
}

void ee_store_rec_xe2bb(void) /* 430069: 0x2D5D6 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = x_E2BB;
    ((uint8 *)p)[1] = x_E2BD;
    ((uint8 *)p)[2] = x_E2BF;
    ((uint8 *)p)[3] = x_E2C1;
    ((uint8 *)p)[4] = x_E2C3;
    ((uint8 *)p)[5] = 0;
    EE_STORE(EE_REC_XE2BB, 8, 3);
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_load_rec_v401d8(void) /* 430069: 0x2DA30 */
{
    struct cal2d *p;
    p = (struct cal2d *)ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V401D8, 4, p))
        v_401D8 = p->mode;
    else
        v_401D8 = 0;
    if (v_401D8 != 1) {
        if (v_401D8 == 2)
            lv_ign_coil = 1;
        else {
            fcut_all_req_ign = 1;
            UPDATE_ANY_REQ();
            fcut_req_ign_coil = V401D9_ALL;
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
            ign_coil_v_check();
        }
    }
}
#endif

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_store_rec_v401d8(void) /* 430069: 0x2DB62 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = v_401D8;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V401D8, 4, 1);
}
#endif

void ee_load_rec_xe2dc(void) /* 430069: 0x2F8FC */
{
    uint16 *p;
    p = ee_record_scratch;
    if (EE_LOAD(EE_REC_XE2DC, 12, 5)) {
        x_E2DC = ((uint32 *)p)[0];
        x_E2E0 = ((uint32 *)p)[1];
        x_E2E4 = p[4];
    } else {
        x_E2DC = 0;
        x_E2E0 = 0;
        x_E2E4 = 0;
    }
}

void ee_store_rec_xe2dc(void) /* 430069: 0x2F976 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (x_E2E4 == 0x55AA) {
        *(uint32 *)p = x_E2DC;
        ((uint32 *)p)[1] = x_E2E0;
        p[4] = x_E2E4;
    } else {
        *(uint32 *)p = 0;
        ((uint32 *)p)[1] = 0;
        p[4] = 0;
    }
    EE_STORE(EE_REC_XE2DC, 12, 5);
}

void ee_store_rec_v401df(void) /* 430069: 0x2FAEA; name inferred */
{
    uint8 *p;
    tipr_syn_ee_code++;
    p = (uint8 *)0xF9C0;
    p[0] = tipr_syn_ee_code;
    p[1] = tipr_syn_ee_code + 1;
    p[2] = tipr_syn_ee_code + 2;
    p[3] = 0;
    ee_write_block(6, 4, 1);
}

void ee_load_idle_pwm_adaptation(void) /* 430069: 0x31928 */
{
    register uint16 *p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40882, 10, 4)) {
        isapwm_ad_mmv_is = *p;
        isapwm_dri_ad_mmv_is = p[1];
        isapwm_accin_ad_mmv_is = p[2];
        if (((uint8 *)p)[6] > c_n_sp_add_min_sif && ((uint8 *)p)[6] <= c_n_sp_add_max_sif) {
            v_401EE = ((uint8 *)p)[6];
            n_dif_spi = v_401EE;
        } else {
            v_401EE = 0x80;
            n_dif_spi = v_401EE;
        }
    } else {
        isapwm_ad_mmv_is = 0;
        isapwm_dri_ad_mmv_is = 0;
        isapwm_accin_ad_mmv_is = 0;
        v_401EE = 0x80;
        n_dif_spi = v_401EE;
    }
}

void ee_store_idle_pwm_adaptation(void) /* 430069: 0x319C6 */
{
    uint16 *p;
    uint16 t;
    t = mulfrac_s16(isapwm_accin_ad_mmv_is, (uint16)c_fac_isapwm_accin_ad << 8);
    p = ee_record_scratch;
    p[0] = isapwm_ad_mmv_is;
    p[1] = isapwm_dri_ad_mmv_is;
    p[2] = t;
    ((uint8 *)p)[6] = v_401EE;
    ((uint8 *)p)[7] = 0;
    EE_STORE(EE_REC_V40882, 10, 4);
}

void ee_load_battery_charge_condition(void) /* 430069: 0x32A94 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V401F3, 4, 1))
        bat_charge_cond = *(uint8 *)p;
    else
        bat_charge_cond = c_cha_cdn_bat_ini;
    v_4090C = (uint16)bat_charge_cond << 8;
    v_408FC = (uint32)bat_charge_cond * 0x0708;
}

void ee_store_battery_charge_condition(void) /* 430069: 0x32B08 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = bat_charge_cond;
    ((uint8 *)p)[1] = 0;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V401F3, 4, 1);
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_load_idle_heat_request(void) /* 430069: 0x32B98 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD1C12, 4, 1)) {
        if (*(uint8 *)p)
            flag_idle_heat_req = 1;
        else
            flag_idle_heat_req = 0;
    } else
        flag_idle_heat_req = 0;
}
#endif

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_store_idle_heat_request(void) /* 430069: 0x32BE8 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (flag_idle_heat_req)
        *(uint8 *)p = 1;
    else
        *(uint8 *)p = 0;
    ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_BFD1C12, 4, 1);
}
#endif

void ee_load_rec_v40c0c(void) /* 430069: 0x3496E */
{
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    if (!ee_load_inhibit && ee_read_block(EE_REC_V40C0C, 0x0016, 1) == 1 && p[10] == crc16_far((const far_uint8 *)ee_record_scratch, 0x0014)) {
        v_40C0C = *p;
        cam_ad_in = ((uint8 *)p)[4];
        for (i = 0; i < 6; i++)
            v_40A85[i] = id_ivvthpwm_ad_in__tmag[i] = ((uint8 *)p + 6)[i];
        if (((uint8 *)p)[0x12] == 1)
            b_FD3A_4 = 1;
        else
            b_FD3A_4 = 0;
        v_40C0A = p[1];
        cam_ad_ex = ((uint8 *)p)[5];
        for (i = 0; i < 6; i++)
            v_40BF3[i] = id_ivvthpwm_ad_ex__tmag[i] = ((uint8 *)p + 0x0C)[i];
        if (((uint8 *)p)[0x13] == 1)
            b_FD3A_5 = 1;
        else
            b_FD3A_5 = 0;
    } else {
        v_40C0D = c_cam_ini_in;
        vb_40C0C = 0;
        BANK_A(0).m_40950 = 0;
        for (i = 0; i < 6; i++)
            v_40A85[i] = id_ivvthpwm_ad_in__tmag[i] = 0x80;
        b_FD3A_4 = 0;
        v_40C0B = c_cam_ini_ex;
        vb_40C0A = 0;
        BANK_A(1).m_40950 = 0;
        for (i = 0; i < 6; i++)
            v_40BF3[i] = id_ivvthpwm_ad_ex__tmag[i] = 0x80;
        b_FD3A_5 = 0;
    }
    {
        uint16 t;
        t = v_40C0D;
        v_40958 = c_cam_ini_in - t;
    }
    {
        uint16 t;
        t = v_40C0B;
        v_40AC6 = c_cam_ini_ex - t;
    }
    i_FBDE = (c_cor_cam_in_ref + 0x02A0 - v_40958 - (sint8)cam_ad_in + 0x18) / 16;
    i_FBDD = (c_cor_cam_in_ref + 0x0660 - v_40958 + 0x18) / 16;
}

void ee_store_rec_v40c0c(void) /* 430069: 0x34AE8 */
{
    uint16 *p;
    uint8 i;
    if (vanos_bank_a_state != 3) {
        p = ee_record_scratch;
        *p = v_40C0C;
        *(uint16 *)((uint8 *)p + 2) = v_40C0A;
        *((uint8 *)p + 4) = cam_ad_in;
        *((uint8 *)p + 5) = cam_ad_ex;
        for (i = 0; i < 6; i++)
            *((uint8 *)p + 6 + i) = v_40A85[i];
        for (i = 0; i < 6; i++)
            *((uint8 *)p + 12 + i) = v_40BF3[i];
        if (b_FD3A_4)
            ((uint8 *)p)[18] = 1;
        else
            ((uint8 *)p)[18] = 0;
        if (b_FD3A_5)
            ((uint8 *)p)[19] = 1;
        else
            ((uint8 *)p)[19] = 0;
        EE_STORE(EE_REC_V40C0C, 22, 10);
    }
}

void ee_load_knk_ad(void) /* 430069: 0x36D00 */
{
    uint16 j;
    uint16 *p;
    uint8 i;
    uint8 v;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE304, 70, 34)) {
        fac_ron_ad = *p;
        if (p[1])
            knk_ad_ee_loaded = 1;
        else
            knk_ad_ee_loaded = 0;
        for (i = 0; i < 0x40; i++) {
            v = *((uint8 *)p + 4 + i);
            for (j = 0; j < 6; j++) {
                if (v <= 0x80)
                    knk_ad_idx_1[i + (j << 6)] = v;
                else
                    knk_ad_idx_1[i + (j << 6)] = 0x80;
            }
        }
    } else {
        fac_ron_ad = 0;
        knk_ad_ee_loaded = 0;
        for (i = 0; i < 0x40; i++)
            for (j = 0; j < 6; j++)
                knk_ad_idx_1[i + (j << 6)] = 0x80;
    }
}

void ee_store_knk_ad(void) /* 430069: 0x36DCC */
{
    uint16 *p;
    uint16 sum;
    uint16 j;
    uint8 i;
    p = ee_record_scratch;
    *p = fac_ron_ad;
    if (knk_ad_ee_loaded)
        p[1] = 0xFFFF;
    else
        p[1] = 0;
    for (i = 0; i < 64; i++) {
        sum = 0;
        for (j = 0; j < 6; j++)
            sum += knk_ad_idx_1[i + j * 64];
        sum /= 6;
        if (b_FD48_7)
            sum += c_iga_inc_ad;
        if (sum > 0x80)
            *((uint8 *)p + 4 + i) = 0x80;
        else
            *((uint8 *)p + 4 + i) = (uint8)sum;
    }
    EE_STORE(EE_REC_XE304, 70, 34);
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_load_rpm_limit_counters(void) /* 430069: 0x3A4C0 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40F58, 22, 10)) {
        n_lim = p[7];
        trt_n_lim = p[8];
        n_lim_ctr = ((uint8 *)p)[18];
        v_403FC = 0;
        ctr_n_max_amt_gs = *p;
        v_40F5E = p[1];
        v_40F60 = p[2];
        v_40F62 = p[3];
        v_40F64 = p[4];
        v_403F8 = ((uint8 *)p)[10];
        v_403F9 = ((uint8 *)p)[11];
        v_403FA = ((uint8 *)p)[12];
        v_403FB = ((uint8 *)p)[13];
    } else {
        n_lim = 0;
        trt_n_lim = 0;
        n_lim_ctr = 0;
        v_403FC = 0;
        ds2_clear_amt_n_max_counters();
    }
}
#endif

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ee_store_rec_v40f5c(void) /* 430069: 0x3A57C */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = ctr_n_max_amt_gs;
    p[1] = v_40F5E;
    p[2] = v_40F60;
    p[3] = v_40F62;
    p[4] = v_40F64;
    ((uint8 *)p)[10] = v_403F8;
    ((uint8 *)p)[11] = v_403F9;
    ((uint8 *)p)[12] = v_403FA;
    ((uint8 *)p)[13] = v_403FB;
    p[7] = n_lim;
    p[8] = trt_n_lim;
    ((uint8 *)p)[18] = n_lim_ctr;
    ((uint8 *)p)[19] = 0;
    p[10] = crc16_far((const far_uint8 *)ee_record_scratch, 0x0014);
    ee_write_block(EE_REC_V40F58, 0x0016, 1);
}
#endif

void ee_load_ambient_pressure(void) /* 430069: 0x3BEDE */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V404CA, 4, 1))
        amb_press_norm = *p;
    else
        amb_press_norm = 0x7FFF;
}

void ee_store_ambient_pressure(void) /* 430069: 0x3BF2E */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = amb_press_norm;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V404CA, 4, 1);
}

void ee_load_rec_c6ffb2(void) /* 430069: 0x3DC2C */
{
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    if (EE_LOAD(EE_REC_C6FFB2, 10, 4)) {
        ee_load_inhibit = 0;
        for (i = 0; i < 8; i++)
            if (*((uint8 *)p + i) != c_6FFB2[i])
                ee_load_inhibit = 1;
    } else
        ee_load_inhibit = 1;
}

void ee_store_rec_c6ffb2(void) /* 430069: 0x3DC92 */
{
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    for (i = 0; i < 8; i++)
        ((uint8 *)p)[i] = c_6FFB2[i];
    EE_STORE(EE_REC_C6FFB2, 10, 4);
}

void ee_load_sa_diag(void) /* 430069: 0x3EE68; name inferred */
{
    register uint16 *p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40420, 4, 1)) {
        ctr_rest_sa = *(uint8 *)p;
        v_400F5 = ((uint8 *)p)[1];
    } else {
        ctr_rest_sa = 0;
        v_400F5 = 0;
    }
    switch (c_conf_sap) {
    case 0:
        if (v_400F5 == 2)
            sa_diag_ee_ready = 1;
        else
            b_FD1C_8 = 1;
        break;
    case 1:
        v_400F5 = 0;
        break;
    case 2:
        sa_diag_ee_ready = 1;
        v_400F5 = 0;
        break;
    case 3:
        cfg_sa_diag_dis = 1;
        sa_diag_ee_ready = 1;
        v_400F5 = 0;
        break;
    default:
        v_400F5 = 0;
    }
}

void ee_store_sa_diag(void) /* 430069: 0x3EF00; name inferred */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = ctr_rest_sa;
    if (v_400F5 == 2 && !b_FD1C_6)
        ((uint8 *)p)[1] = 2;
    else
        ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_V40420, 4, 1);
}

void ee_load_rec_v40492(void) /* 430069: 0x3F5F0 */
{
    uint16 *p;
    b_FD52_4 = 0;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40492, 4, 1)) {
        v_40492 = *(uint8 *)p;
        v_40493 = ((uint8 *)p)[1];
        if (v_40492 != 0) {
            b_FD52_4 = 1;
            if (v_40493 == 3) {
                v_40492 = 0;
                v_40493 = 0;
            } else
                v_40493++;
        }
    } else {
        v_40492 = 0;
        v_40493 = 0;
    }
}

void ee_store_rec_v40492(void) /* 430069: 0x3F664 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = v_40492;
    ((uint8 *)p)[1] = v_40493;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V40492, 4, 1);
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
void ee_load_rec_v404c1(void) /* 430069: 0x3F8E6 */
{
    uint16 *p;
    uint16 id;
    p = ee_record_scratch;
    id = EE_REC_V404C1;
    if (!ee_load_inhibit && EE_LOAD(id, 4, 1))
        tam_latched_ee = *(uint8 *)p;
    else
        tam_latched_ee = 0;
}
#endif

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
void ee_store_rec_v404c1(void) /* 430069: 0x3F94C */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = tam_latched_ee;
    ((uint8 *)p)[1] = 0;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(0x03EA, 4, 1);
}
#endif

void ee_load_rec_v410da(void) /* 430069: 0x40000 */
{
    uint8 *d, *s;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V410DA, 8, 3)) {
        d = v_410DA;
        s = (uint8 *)ee_record_scratch;
        for (i = 0; i < 6; i++) {
            *d = *s;
            d++;
            s++;
        }
    } else {
        d = v_410DA;
        for (i = 0; i < 6; i++) {
            *d = 0;
            d++;
        }
    }
}

void ee_store_rec_v410da(void) /* 430069: 0x40078 */
{
    uint8 *s, *d;
    uint16 *p;
    uint8 i;
    p = ee_record_scratch;
    s = v_410DA;
    d = (uint8 *)ee_record_scratch;
    for (i = 0; i < 6; i++) {
        *d = *s;
        s++;
        d++;
    }
    EE_STORE(EE_REC_V410DA, 8, 3);
}

void ee_load_rec_v4046d(void) /* 430069: 0x43D5A */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V4046D, 4, 1)) {
        v_4046D = *(uint8 *)p;
        v_40453 = ((uint8 *)p)[1];
    } else {
        v_4046D = U8_MAX;    /* nothing stored: tipr_calc/warmup_enrich take U8_MAX as no value */
        v_40453 = 0;
    }
}

void ee_store_rec_v4046d(void) /* 430069: 0x43DB2 */
{
    uint16 *p;
    p = ee_record_scratch;
    *(uint8 *)p = v_4046D;
    ((uint8 *)p)[1] = v_40453;
    p[1] = crc16_far((const far_uint8 *)ee_record_scratch, 2);
    ee_write_block(EE_REC_V4046D, 4, 1);
}

void ee_load_km_ctr(void) /* 430069: 0x43DF6; name inferred */
{
    struct cal43 *p;
    p = (struct cal43 *)ee_record_scratch;
    if (!ee_load_inhibit && ee_read_block(EE_REC_V40706, EE_V40706_LEN, 1) == 1 && p->chk == crc16_far((const far_uint8 *)ee_record_scratch, EE_V40706_CHKLEN)) {
        t_rel_can_es = p->w0;
        temp_mmv_wall_stop_up = p->w2;
        temp_mmv_wall_stop_down = p->w4;
        temp_mmv_sub_ex_stop_up = p->w6;
        temp_mmv_sub_ex_stop_down = p->w8;
        egy_dew_stop_up = p->w10;
        egy_dew_stop_down = p->w12;
        tco_start_ee_snap = p->b16;
        toil_stop = p->b17;
        km_ctr_ee_flags = p->b18;
        tia_st_prev = p->b19;
        km_ctr = v_41162 = p->w14;
#if SW_GEN >= 430055
        v_411D0 = p->w20;
        v_411D2 = p->w22;
#endif
        if (v_41162 == 0xFFFF)
            b_FD4A_5 = 1;
    } else {
        b_FD48_4 = 1;
        temp_mmv_wall_stop_up = 0;
        temp_mmv_wall_stop_down = 0;
        temp_mmv_sub_ex_stop_up = 0;
        temp_mmv_sub_ex_stop_down = 0;
        egy_dew_stop_up = 0;
        egy_dew_stop_down = 0;
        tco_start_ee_snap = 0xFF;
        toil_stop = 0xFF;
        km_ctr_ee_flags = 0;
        b_FD4A_6 = 1;
        km_ctr = c_km_ctr_sub;
        v_41162 = 0xFFFF;
        b_FD4A_5 = 1;
#if SW_GEN >= 430055
        v_411D0 = 0;
        v_411D2 = 0;
#endif
    }
}

void ee_store_rec_v40706(void) /* 430069: 0x43EF8 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = t_rel_can_es;
    p[3] = temp_mmv_sub_ex_stop_up;
    p[4] = temp_mmv_sub_ex_stop_down;
    p[1] = temp_mmv_wall_stop_up;
    p[2] = temp_mmv_wall_stop_down;
    p[5] = egy_dew_stop_up;
    p[6] = egy_dew_stop_down;
    ((uint8 *)p)[EE_V40706_OFS_16] = tco_start_ee_snap;
    ((uint8 *)p)[EE_V40706_OFS_17] = toil_stop;
    ((uint8 *)p)[EE_V40706_OFS_18] = km_ctr_ee_flags;
    ((uint8 *)p)[EE_V40706_OFS_19] = tia_st_prev;
#if SW_GEN >= 430055
    p[7] = v_41162;
    p[10] = v_411D0;
    p[11] = v_411D2;
    p[12] = crc16_far((const far_uint8 *)ee_record_scratch, 0x0018);
    ee_write_block(EE_REC_V40706, 0x001A, 1);
#else   /* 430037: shorter record, no v_411D0/v_411D2 */
    p[9] = v_41162;
    p[10] = crc16_far((const far_uint8 *)ee_record_scratch, 0x0014);
    ee_write_block(0x030C, 0x0016, 1);
#endif
}

void ee_store_rec_adapt(void) /* 430069: 0x48CEA; name inferred */
{
    uint16 w1;
    struct adapt_rec *p;
    uint16 w2;
    w1 = w2 = 0;
    SETB(w1, lv_vb_dif_max, 0x0001);
    SETB(w1, lv_ena_small_leak_refu, 0x0002);
    SETB(w1, lv_refu, 0x0004);
    SETB(w1, lv_refu_val, 0x0008);
    SETB(w1, lv_det_fuc_open, 0x0010);
    SETB(w1, lv_det_refu, 0x0020);
    SETB(w1, lv_cur_dmtl_ref_dif_max, 0x0040);
    SETB(w1, lv_err_det_dmtl_min, 0x0080);
    SETB(w1, lv_err_det_dmtl_max, 0x0100);
    SETB(w1, lv_sdr_dmtl, 0x0200);
    SETB(w1, lv_err_det_small_leak_min, 0x0400);
    SETB(w1, lv_refu_dmtl, 0x0800);
    SETB(w1, lv_rough_leak_susp_set, 0x1000);
    SETB(w1, lv_ena_osc_small_leak_mes, 0x2000);
    SETB(w1, lv_err_det_rough_leak_min, 0x4000);
    SETB(w1, b_FD56_1, 0x8000);
    SETB(w2, dmtl_fault_latched, 0x0001);
    SETB(w2, lv_ena_osc_rough_leak_mes, 0x0002);
    SETB(w2, lv_thd_cur_dmtl_dif_mes, 0x0004);
    SETB(w2, lv_ctr_cnl_small_leak_mes, 0x0008);
    SETB(w2, lv_err_sig_dmtl, 0x0010);
    SETB(w2, lv_ena_fuc, 0x0020);
    SETB(w2, lv_fuc_open, 0x0040);
    SETB(w2, b_FD56_0, 0x0080);
    SETB(w2, b_FD54_15, 0x0100);
#if SW_GEN >= 430055
    SETB(w2, dmtl_leak_chk_done, 0x0200);
    SETB(w2, dmtl_ref_chk_done, 0x0400);
    SETB(w2, dmtl_pump_chk_done, 0x0800);
#endif
    p = (struct adapt_rec *)ee_record_scratch;
    p->w41B32 = fco_av_dmtl;
    p->w41B5E = v_41B5E;
    p->flags1 = w1;
    p->flags2 = w2;
    p->b404A8 = ctr_ena_rough_leak_1;
    p->b404A9 = ctr_ena_rough_leak_test_1;
    p->b404AA = ctr_ena_small_leak_test_2;
    p->b404BA = v_404BA;
    p->b404B9 = ftl_ini;
    p->w41AF6 = ctr_rough_leak_mes;
    p->w41AF8 = ctr_small_leak_mes;
    p->w41AF4 = ctr_cur_dmtl_ref_dif_max;
    p->w41AFA = ctr_dmtl_act;
    p->b404A2 = v_404A2;
    p->b404A4 = v_404A4;
    p->b404A3 = v_404A3;
    p->w41B04 = v_41B04;
    p->w41B06 = v_41B06;
    p->w41B08 = v_41B08;
    p->b404A5 = state_dmtl_eol;
    p->b40178 = dmtl_diag_result;
    p->b404B2 = ctr_cnl_small_leak_mes;
    p->b404B3 = ctr_cnl_rough_leak_mes_fuc;
    p->b404B4 = ctr_rep_rough_leak_mes_fuc;
    p->w41B0E = v_41B0E;
    p->w41B10 = v_41B10;
    p->w41B12 = v_41B12;
    p->w41B14 = v_41B14;
    p->chk = crc16_far((const far_uint8 *)ee_record_scratch, ADREC_CHK_LEN);
    ee_write_block(ADREC_EE_ADDR, ADREC_LEN, 1);
}

void ee_load_coding_block(void) /* 430069: 0x48F84; name inferred */
{
    uint16 *p;
    uint16 a;
    uint16 b;
    if (c_conf_dmtl == 1) {
        p = ee_record_scratch;
        if (!ee_load_inhibit && ee_read_block(ADREC_EE_ADDR, ADREC_LEN, 1) == 1 && REC->chk == crc16_far((const far_uint8 *)ee_record_scratch, ADREC_CHK_LEN)) {
            a = REC->flags1;
            if ((1 & a) == 1)
                lv_vb_dif_max = 1;
            else
                lv_vb_dif_max = 0;
            if ((2 & a) == 2)
                lv_ena_small_leak_refu = 1;
            else
                lv_ena_small_leak_refu = 0;
            if ((4 & a) == 4)
                lv_refu = 1;
            else
                lv_refu = 0;
            if ((8 & a) == 8)
                lv_refu_val = 1;
            else
                lv_refu_val = 0;
            if ((0x0010 & a) == 0x0010)
                lv_det_fuc_open = 1;
            else
                lv_det_fuc_open = 0;
            if ((0x0020 & a) == 0x0020)
                lv_det_refu = 1;
            else
                lv_det_refu = 0;
            if ((0x0040 & a) == 0x0040)
                lv_cur_dmtl_ref_dif_max = 1;
            else
                lv_cur_dmtl_ref_dif_max = 0;
            if ((0x0080 & a) == 0x0080)
                lv_err_det_dmtl_min = 1;
            else
                lv_err_det_dmtl_min = 0;
            if ((0x0100 & a) == 0x0100)
                lv_err_det_dmtl_max = 1;
            else
                lv_err_det_dmtl_max = 0;
            if ((0x0200 & a) == 0x0200)
                lv_sdr_dmtl = 1;
            else
                lv_sdr_dmtl = 0;
            if ((0x0400 & a) == 0x0400)
                lv_err_det_small_leak_min = 1;
            else
                lv_err_det_small_leak_min = 0;
            if ((0x0800 & a) == 0x0800)
                lv_refu_dmtl = 1;
            else
                lv_refu_dmtl = 0;
            if ((0x1000 & a) == 0x1000)
                lv_rough_leak_susp_set = 1;
            else
                lv_rough_leak_susp_set = 0;
            if ((0x2000 & a) == 0x2000)
                lv_ena_osc_small_leak_mes = 1;
            else
                lv_ena_osc_small_leak_mes = 0;
            if ((0x4000 & a) == 0x4000)
                lv_err_det_rough_leak_min = 1;
            else
                lv_err_det_rough_leak_min = 0;
            if ((0x8000 & a) == 0x8000)
                b_FD56_1 = 1;
            else
                b_FD56_1 = 0;
            b = REC->flags2;
            if ((1 & b) == 1)
                dmtl_fault_latched = 1;
            else
                dmtl_fault_latched = 0;
            if ((2 & b) == 2)
                lv_ena_osc_rough_leak_mes = 1;
            else
                lv_ena_osc_rough_leak_mes = 0;
            if ((4 & b) == 4)
                lv_thd_cur_dmtl_dif_mes = 1;
            else
                lv_thd_cur_dmtl_dif_mes = 0;
            if ((8 & b) == 8)
                lv_ctr_cnl_small_leak_mes = 1;
            else
                lv_ctr_cnl_small_leak_mes = 0;
            if ((0x0010 & b) == 0x0010)
                lv_err_sig_dmtl = 1;
            else
                lv_err_sig_dmtl = 0;
            if ((0x0020 & b) == 0x0020)
                lv_ena_fuc = 1;
            else
                lv_ena_fuc = 0;
            if ((0x0040 & b) == 0x0040)
                lv_fuc_open = 1;
            else
                lv_fuc_open = 0;
            if ((0x0080 & b) == 0x0080)
                b_FD56_0 = 1;
            else
                b_FD56_0 = 0;
            if ((0x0100 & b) == 0x0100)
                b_FD54_15 = 1;
            else
                b_FD54_15 = 0;
#if SW_GEN >= 430055   /* dmtl_leak_chk_done..10 are not in the 430037 record */
            if ((0x0200 & b) == 0x0200)
                dmtl_leak_chk_done = 1;
            else
                dmtl_leak_chk_done = 0;
            if ((0x0400 & b) == 0x0400)
                dmtl_ref_chk_done = 1;
            else
                dmtl_ref_chk_done = 0;
            if ((0x0800 & b) == 0x0800)
                dmtl_pump_chk_done = 1;
            else
                dmtl_pump_chk_done = 0;
#endif
            ctr_cur_dmtl_ref_dif_max = REC->w41AF4;
            ctr_ena_rough_leak_1 = REC->b404A8;
            ctr_ena_rough_leak_test_1 = REC->b404A9;
            ctr_ena_small_leak_test_2 = REC->b404AA;
            ctr_rough_leak_mes = REC->w41AF6;
            ctr_small_leak_mes = REC->w41AF8;
            ctr_dmtl_act = REC->w41AFA;
            v_41B5E = REC->w41B5E;
            v_404BA = REC->b404BA;
            ftl_ini = REC->b404B9;
            dist_dmtl = 0;
            v_404A2 = REC->b404A2;
            v_404A4 = REC->b404A4;
            v_404A3 = REC->b404A3;
            v_41B34 = v_40702 - *p;   /* REC->w41B32 */
            fco_av_dmtl = v_40702 - v_41B34;
            v_41B04 = REC->w41B04;
            v_41B06 = REC->w41B06;
            v_41B08 = REC->w41B08;
            state_dmtl_eol = REC->b404A5;
            dmtl_diag_result = REC->b40178;
            ctr_cnl_small_leak_mes = REC->b404B2;
            ctr_cnl_rough_leak_mes_fuc = REC->b404B3;
            ctr_rep_rough_leak_mes_fuc = REC->b404B4;
            v_41B0E = REC->w41B0E;
            v_41B10 = REC->w41B10;
            v_41B12 = REC->w41B12;
            v_41B14 = REC->w41B14;
        } else {
            b_FD58_9 = 1;
            b_FD5C_1 = 1;
            lv_rough_leak_susp_3 = 1;
            v_41B34 = v_40702;
            fco_av_dmtl = v_40702 - v_41B34;
        }
        if (!b_FD56_1)
            b_FD56_2 = 1;
        b_FD60_3 = 1;
        t_dly_stop_refu = c_t_dly_stop_refu;
        dmtl_voltage_diag_timer = c_t_v_dmtl_max_diag;
        t_dly_ena_dr_dmtl = c_t_ena_dr_dmtl_max;
        vb_dmtl_fil = 0x75B1;
        v_41B60 = 0x8000;
    } else
        lv_cyc_dmtl = 1;
}

/* ee_ac_load_comp_calc (037 0x1E31E): runs before the BFD9C record load. Clears flag_ac_req/7, copies b_FD9C_1 to b_FD1C_14,
   sets the flag_idle_heat_req hysteresis on tam against c_tam_n_sp_add_heat, and (unless b_FD24_7) seeds temp_mmv_sub_cat from the
   temp_sub_ecf_ini map like ecf_afterrun, keeping km_ctr_ee_flags when tco and v_40434 are both near their references.
   069 only: the flag_idle_heat_req part is skipped when c_conf_cru_main_swi is set, and its branches are laid out the other way. */
extern sint8 tam; /* 430069: 0x40101 */
extern sint8 add_s8_sat_hi(uint8 a, sint8 b);
/* Compute A/C and accessory load compensation flags and map lookup. */
void ee_ac_load_comp_calc(void) /* 430069: 0x55E96 */
{
    lv_accin = 0;
    flag_ac_req = 0;
    tq_accin_can = 0;
    if (b_FD9C_1)
        b_FD1C_14 = 1;
    else
        b_FD1C_14 = 0;
    can_rx_slot1_valid = 1;
#if SW_GEN >= 430055
    if (!c_conf_cru_main_swi) {
        if (!cfg_can_egs_present) {
            if (tam < c_tam_n_sp_add_heat)
                flag_idle_heat_req = 1;
            else if (add_s8_sat_hi(c_tam_hys, c_tam_n_sp_add_heat) < tam)
                flag_idle_heat_req = 0;
        } else
            flag_idle_heat_req = 0;
    }
#else
    if (cfg_can_egs_present)
        flag_idle_heat_req = 0;
    else if (tam < c_tam_n_sp_add_heat)
        flag_idle_heat_req = 1;
    else if (add_s8_sat_hi(c_tam_hys, c_tam_n_sp_add_heat) < tam)
        flag_idle_heat_req = 0;
#endif
    n_ecf = 0;
    if (!b_FD24_7) {
        tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
        tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(tam + 0x80));
        temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
        if (sub_u8_sat(tco_start_ee_snap, c_tco_hys_cat) <= tco && sub_u8_sat(toil_stop, c_toil_hys_cat) <= v_40434 && km_ctr_ee_flags > temp_mmv_sub_cat)
            temp_mmv_sub_cat = km_ctr_ee_flags;
    }
    v_400FD = 0;
    v_40107 = 0;
    v_4010A = 0;
}

void ee_load_rec_bfd9c(void) /* 430069: 0x55F58 */
{
    register uint16 *p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD9C, EE_BFD9C_LEN, EE_BFD9C_CHK)) {
        if (((uint8 *)p)[0] == 0x10)
            cfg_trans_auto = 1;
        if (((uint8 *)p)[1] == 0x20)
            b_FD9C_1 = 1;
        if (((uint8 *)p)[2] == 0x40)
            cfg_can_asc_present = 1;
        cfg_can_egs_present = ((uint8 *)p)[3] == 0x10;
#if SW_GEN >= 430055   /* cfg_trans_smg: lv_dev_pste: 430069 only */
        cfg_trans_smg = ((uint8 *)p)[4] == 0x40;
        lv_dev_pste = ((uint8 *)p)[5] == 0x55;
#endif
    } else
        cfg_can_egs_present = 0;
}

void ee_store_rec_bfd9c(void) /* 430069: 0x55FF0 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (cfg_trans_auto) *(uint8 *)p = 0x10; else *(uint8 *)p = 8;
    if (b_FD9C_1) ((uint8 *)p)[1] = 0x20; else ((uint8 *)p)[1] = 4;
    if (cfg_can_asc_present) ((uint8 *)p)[2] = 0x40; else ((uint8 *)p)[2] = 2;
    if (cfg_can_egs_present) ((uint8 *)p)[3] = 0x10; else ((uint8 *)p)[3] = 2;
#if SW_GEN >= 430055
    if (cfg_trans_smg) ((uint8 *)p)[4] = 0x40; else ((uint8 *)p)[4] = 2;
    if (lv_dev_pste) ((uint8 *)p)[5] = 0x55; else ((uint8 *)p)[5] = 0xAA;
#endif
    p[EE_BFD9C_CHK] = crc16_far((const far_uint8 *)ee_record_scratch, EE_BFD9C_CHKLEN);
    ee_write_block(0x0042, EE_BFD9C_LEN, 1);
}

void ee_load_er(void) /* 430069: 0x57EB8; name inferred */
{
    struct cal57 *p;
    p = (struct cal57 *)ee_record_scratch;
    if (!ee_load_inhibit && ee_read_block(EE_REC_XE238, 0x2C, 1) == 1 && p->chk == crc16_far((const far_uint8 *)ee_record_scratch, 0x2A)) {
        seg_ad_5 = p->w0;
        seg_ad_3 = p->w1;
        seg_ad_6 = p->w2;
        seg_ad_2 = p->w3;
        seg_ad_4 = p->w4;
        id_mis_1 = p->w5;
        id_mis_5 = p->w6;
        id_mis_3 = p->w7;
        id_mis_6 = p->w8;
        id_mis_2 = p->w9;
        id_mis_4 = p->w10;
        mis_sum_carb_1 = p->w11;
        mis_sum_carb_5 = p->w12;
        mis_sum_carb_3 = p->w13;
        mis_sum_carb_6 = p->w14;
        mis_sum_carb_2 = p->w15;
        mis_sum_carb_4 = p->w16;
        mis_det_u32 = p->l22;
        thd_er_ad = p->w26;
        if (!p->b28)
            lv_seg_ad_state = 0;
        else
            lv_seg_ad_state = 1;
    } else
        thd_er_ad = c_crk_dif_max_er * 24;
}

void ee_store_rec_xe238(void) /* 430069: 0x57FB8 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = seg_ad_5;
    p[1] = seg_ad_3;
    p[2] = seg_ad_6;
    p[3] = seg_ad_2;
    p[4] = seg_ad_4;
    p[5] = id_mis_1;
    p[6] = id_mis_5;
    p[7] = id_mis_3;
    p[8] = id_mis_6;
    p[9] = id_mis_2;
    p[10] = id_mis_4;
    p[11] = mis_sum_carb_1;
    p[12] = mis_sum_carb_5;
    p[13] = mis_sum_carb_3;
    p[14] = mis_sum_carb_6;
    p[15] = mis_sum_carb_2;
    p[16] = mis_sum_carb_4;
    *(uint32 *)(p + 17) = mis_det_u32;
    p[19] = thd_er_ad;
    if (lv_seg_ad_state)
        ((uint8 *)p)[40] = 1;
    else
        ((uint8 *)p)[40] = 0;
    ((uint8 *)p)[41] = 0;
    p[21] = crc16_far((const far_uint8 *)ee_record_scratch, 0x002A);
    ee_write_block(EE_REC_XE238, 0x002C, 1);
}

void ee_load_fac_gr_mmv_av(void) /* 430069: 0x590F2 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40830, 4, 1)) {
        fac_gr_mmv_av = *p;
        v_4082E = 0;
    } else {
        v_4082E = 0;
        fac_gr_mmv_av = 0x0100;
    }
    fac_gr = fac_gr_mmv_av;
    vs_lim_kph = 0xFF;
}

void ee_store_fac_gr_mmv_av(void) /* 430069: 0x59156 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = fac_gr_mmv_av;
    EE_STORE(EE_REC_V40830, 4, 1);
}

void ee_load_ti_ad(void) /* 430069: 0x5B310 */
{
    struct cal5c *p;
    p = (struct cal5c *)ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V40C7C, 12, p)) {
        if (p->a == EE_NO_VALUE)
            v_40C36 = v_40C66 = OFS16_ZERO;
        else {
            v_40C66 = p->a;
            v_40C36 = p->a;
        }
        if (p->b >= c_ti_ad_add_min && p->b <= c_ti_ad_add_max)
            ti_ad_add_1 = BANK_B(0).m_40CCE = p->b;
        else {
            ti_ad_add_1 = BANK_B(0).m_40CCE = OFS16_ZERO;
            v_40C36 = v_40C66 = OFS16_ZERO;
        }
        if (p->c >= c_ti_ad_fac_min && p->c <= c_ti_ad_fac_max)
            ti_ad_fac_1 = BANK_B(0).m_40CD0 = p->c;
        else
            ti_ad_fac_1 = BANK_B(0).m_40CD0 = OFS16_ZERO;
        if (p->d >= c_ti_ad_add_min && p->d <= c_ti_ad_add_max)
            ti_ad_add_2 = BANK_B(1).m_40CCE = p->d;
        else
            ti_ad_add_2 = BANK_B(1).m_40CCE = OFS16_ZERO;
        if (p->e >= c_ti_ad_fac_min && p->e <= c_ti_ad_fac_max)
            ti_ad_fac_2 = BANK_B(1).m_40CD0 = p->e;
        else
            ti_ad_fac_2 = BANK_B(1).m_40CD0 = OFS16_ZERO;
    } else {
        v_40C36 = v_40C66 = OFS16_ZERO;
        ti_ad_add_1 = ti_ad_fac_1 = BANK_B(0).m_40CCE = BANK_B(0).m_40CD0 = OFS16_ZERO;
        ti_ad_add_2 = ti_ad_fac_2 = BANK_B(1).m_40CCE = BANK_B(1).m_40CD0 = OFS16_ZERO;
    }
}

void ee_store_ti_ad(void) /* 430069: 0x5B472 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!flag_eol_mode_active) {
        *p = v_40C66;
        p[1] = BANK_B(0).m_40CCE;
        p[2] = BANK_B(0).m_40CD0;
        p[3] = 0x8000;
        p[4] = 0x8000;
    } else {
        *p = 0x8000;
        p[1] = ti_ad_add_1;
        p[2] = ti_ad_fac_1;
        p[3] = ti_ad_add_2;
        p[4] = ti_ad_fac_2;
    }
    p[5] = crc16_far((const far_uint8 *)ee_record_scratch, 10);
    ee_write_block(EE_REC_V40C7C, 12, 1);
}

void ee_load_dly_ad(void) /* 430069: 0x5B4F8; name inferred */
{
    struct ee_rec_v40d60 *p;
    p = (struct ee_rec_v40d60 *)ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V40D60, 14, p)) {
        if (p->v40cbe == -1)
            t_dly_ad_1_s16 = 0;
        else {
            t_dly_ad_1_s16 = p->v40cbe;
            if (t_dly_ad_1_s16 > c_t_dly_ad_max)
                t_dly_ad_1_s16 = c_t_dly_ad_max;
            else if (t_dly_ad_1_s16 < c_t_dly_ad_min)
                t_dly_ad_1_s16 = c_t_dly_ad_min;
        }
        if (p->v40d60 == EE_NO_VALUE)
            cat_diag_1 = 0;
        else
            cat_diag_1 = p->v40d60;
        if (p->m40cc8[0] == EE_NO_VALUE)
            BANK_B(0).m_40CC8 = EE_NO_VALUE;
        else
            BANK_B(0).m_40CC8 = p->m40cc8[0];
        if (p->m40cc8[1] == EE_NO_VALUE)
            BANK_B(1).m_40CC8 = EE_NO_VALUE;
        else
            BANK_B(1).m_40CC8 = p->m40cc8[1];
        if (p->v40e2c == -1)
            t_dly_ad_2_s16 = 0;
        else {
            t_dly_ad_2_s16 = p->v40e2c;
            if (t_dly_ad_2_s16 > c_t_dly_ad_max)
                t_dly_ad_2_s16 = c_t_dly_ad_max;
            else if (t_dly_ad_2_s16 < c_t_dly_ad_min)
                t_dly_ad_2_s16 = c_t_dly_ad_min;
        }
        if (p->v40ece == EE_NO_VALUE)
            cat_diag_2 = 0;
        else
            cat_diag_2 = p->v40ece;
    } else {
        t_dly_ad_1_s16 = 0;
        cat_diag_1 = 0;
        BANK_B(0).m_40CC8 = EE_NO_VALUE;
        t_dly_ad_2_s16 = 0;
        cat_diag_2 = 0;
        BANK_B(1).m_40CC8 = EE_NO_VALUE;
    }
}

void ee_load_fsd_stop_counter(void) /* 430069: 0x5B79C */
{
    uint16 *p;
    p = ee_record_scratch;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40C65, 4, 1))
        ctr_stop_fsd = *(uint8 *)p;
    else
        ctr_stop_fsd = 0;
}

void ee_store_fsd_stop_counter(void) /* 430069: 0x5B7E8 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (b_FD40_0) {
        tab_axis_x_u8_idx(0x0157, 0x001D, toil_max);
        ctr_stop_fsd = sub_u8_sat(ctr_stop_fsd, tab_curve_u8_idx(id_stop_dec_fsd__toil_max_ofs, 0x001D));
    }
    *(uint8 *)p = ctr_stop_fsd;
    ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_V40C65, 4, 1);
}
