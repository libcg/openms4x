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

#define EE15714_PAYLOAD VSEL(4, 6)   /* payload bytes before the checksum word */

#define EE15714_CHK     VSEL(2, 3)   /* word index of the checksum */

/* switch whose case-6 then-block sits after the last case (1D968).
   The block placement is written with a goto; the compiler policy behind it is not derived. */

/* EEPROM record of ee_store_rec_v40766: the word comes first in 430069 and after the three bytes in 430037 */
struct ee_rec_40766 {
#if SW_VERSION == 430037
    uint8 b4015F, b40160, b40154, pad;
    uint16 w40766;
#else
    uint16 w40766;
    uint8 b4015F, b40160, b40154, pad;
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
extern const sint8 c_cor_cam_in_ref; /* 430069: 0x70E25 */
extern const uint16 c_6C106[];
extern const uint16 c_crk_dif_max_er;
extern const uint16 c_km_ctr_sub; /* 430069: 0x706EA */
extern const uint16 c_t_dly_stop_refu;
extern const uint16 c_t_ena_dr_dmtl_max;
extern const uint16 c_t_v_dmtl_max_diag;
extern const uint16 c_ti_ad_add_max;
extern const uint16 c_ti_ad_add_min;
extern const uint16 c_ti_ad_fac_max; /* 430069: 0x70952 */
extern const uint16 c_ti_ad_fac_min; /* 430069: 0x70954 */
extern const uint8 c_6FFB2[8];
extern const uint8 c_cam_ini_ex;
extern const uint8 c_cam_ini_in;
extern const uint8 c_cha_cdn_bat_ini; /* 430069: 0x70B10 */
extern const uint8 c_conf_cat;        /* 430069: 0x70B19 */
extern const uint8 c_conf_dmtl;
extern const uint8 c_conf_sap;            /* 430069: 0x70B25 */
extern const uint8 c_fac_isapwm_accin_ad; /* 430069: 0x70B6E */
extern const uint8 c_iga_inc_ad;          /* 430069: 0x70B9B */
extern const uint8 c_n_sp_add_max_sif;
extern const uint8 c_n_sp_add_min_sif;
extern const uint8 c_v_tps_ad_bol_ini_1; /* 430069: 0x70D76 */
extern const uint8 c_v_tps_ad_bol_ini_2; /* 430069: 0x70D77 */
extern const uint8 c_v_tps_sp_lih_1;     /* 430069: 0x70D7F */
extern const uint8 c_v_tps_sp_lih_2;     /* 430069: 0x70D80 */
extern sint16 v_s16_40CBE, v_s16_40E2C;
extern struct init20 v_init20_40508, v_init20_40530;
extern struct init24 v_init24_40558;
extern uint16 x_E092, x_E094, x_E0A2, x_E172, x_E174, x_E176, x_E178, x_E1D4, x_u16_arr_E1D4[2], x_E20E, fac_ron_ad;
extern uint16 i_F9C0[24], v_404E6, v_404E8, v_404EA, v_404EC, v_404EE, v_406B2, v_406B4, v_4074E[6], v_4075A;
extern uint16 v_u16_arr_4075A[6], v_40766, v_40830, v_40882, v_4088C, v_40894, v_40C0A, v_40C0C, ti_ad_add_1;
extern uint16 ti_ad_fac_1, ti_ad_add_2, ti_ad_fac_2, v_40F58, v_40F5A, v_40F5C, v_40F5E, v_40F60, v_40F62, v_40F64, v_41AF4;
extern uint16 v_41AF6, v_41AF8, v_41AFA, v_41B5C, v_41B62;
extern uint32 x_u32_E1E0;
extern uint8 knk_ad_idx_1[0x180], v_40508[40], v_40530[40], v_40558[48], v_40588[14], v_40596[14], v_40A85[6], v_40BF3[6];
extern uint8 vb_40C0A, vb_40C0C, v_410DA[6];

extern uint16 tab_curve_near_u16(const uint16 *tbl, uint8 x);
extern uint8 ee_read_block(uint16 a, uint16 b, uint16 c);
extern uint8 ee_write_block(uint16 a, uint16 b, uint16 c);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern void tab_axis_x_u8_idx(uint16 t, uint16 n, uint16 x);
extern uint8 tab_curve_u8_idx(uint16 t, uint16 n);
extern uint8 sub_u8_sat(uint8 a, uint8 b);

#if SW_VERSION == 430037
inline bit any2(bit a, bit b) { return a || b; }
#define ANY_REQ(a, b)   any2(a, b)
#else   /* 430069 also ORs in fcut_all_req_ign / fcut_all_req_km */
#define ANY_REQ(a, b)   any4(a, b, fcut_all_req_ign, fcut_all_req_km)
#endif

#if SW_VERSION == 430037   /* 430037 record: bytes before w14, no w20/w22 */
struct cal43 { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 w10; uint16 w12;
               uint8 b16; uint8 b17; uint8 b18; uint8 b19; uint16 w14; uint16 chk; };
#else
struct cal43 { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 w10; uint16 w12; uint16 w14;
               uint8 b16; uint8 b17; uint8 b18; uint8 b19; uint16 w20; uint16 w22; uint16 chk; };
#endif

/* ee_load_limit_calc (037 f37_10DF4): task table fp_6E3BE slot after pedal_adc_read_and_limp (037 fp_6DEFE, after f37_12A36); ee_tco_st_curve_init below
 * resets its filter state.  A load-based limit chain: x_E05A/x_E05C scale amb_press_norm by maf_add_tia_fac * fac_tco_tqi,
 * x_E072 low-passes a n_32 / x_E336 map (separate tps_av curves for b_FD16_9), x_E044 adds the clamped correction
 * x_E086, x_E08A is the larger of two saturated sums (069 also takes x_E0BA + c_709D0 when that is not smaller),
 * x_E046 follows it up at once and decays by c_709CE after c_70918 - 1 cycles; x_E09C, the positive excess, counts
 * x_E090/x_E094 and captures the environment at a new maximum x_E0A2.  Fault 115 (037 109): the excess stays above
 * c_709CC for c_7091A cycles.  x_E040 = x_E0A8 >> 5 is the sum of four terms (069: + c_709AA when b_FD20_4, capped). */
extern bit b_FD08_14, b_FD16_4, b_FD16_9, b_FD20_4, b_FDC0_3;
extern uint8 v_40026, v_401EB;
extern uint16 x_E02A, x_E03C, x_E040, x_E042, x_E05A, x_E05C, x_E062, x_E06A, x_E078, x_E07E, x_E080, x_E086, x_E088;
extern uint16 x_E08A, x_E08C, x_E096, x_E098, x_E09E, x_E0A0, x_E0A4, x_E0A8, x_E0AC, x_E0AE, x_E0B0, x_E0B2, x_E336;
extern sint16 x_E09C;
extern uint16 tps_av, pvs_av, amb_press, isapwm_cor_isa;
extern const uint16 c_70918, c_7091A, c_709AA, c_709CC, c_709CE, c_709D0, c_70E8C, c_70E8E, c_70E90, c_70E92;
extern const uint16 c_6C0C2[];
extern const uint8 c_6DA70[];
extern void fmon_report(struct fmon *p, const uint8 *c);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern uint16 tab_dmap_bw_u16(uint16 t, uint16 x, uint16 y);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern sint16 f_51B8E(uint16 a, uint16 b), add_s16_sat(uint16 a, uint16 b), clamp_s16(uint16 x, uint16 lo, uint16 hi);
extern uint16 sub_u16_sat(uint16 a, uint16 b), f_51962(uint16 a, uint16 b);
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern uint16 tab_curve_u16(uint32 p);

/* Compute air-mass/load limit terms x_E05A, x_E05C, and x_E06E. */
void ee_load_limit_calc(void) /* 430069: 0x10F24 */
{
    uint16 a, b;
    x_E05A = mulfrac_u16(amb_press_norm, (uint16)maf_add_tia_fac * fac_tco_tqi);
    x_E05C = mulfrac_u16(x_E05A, x_E02A);
    x_E06E = tab_dmap_bb_u16(VSEL(0x405A, 0x4042), n_32, x_E336 >> 8);
    if (b_FD16_9)
        x_E072 = lerp_u16(x_E072, x_E06E << 6, tab_dcurve_w_u8(VSEL(0x40B2, 0x409A), tps_av) << 8);
    else
        x_E072 = lerp_u16(x_E072, x_E06E << 6, tab_dcurve_w_u8(VSEL(0x40BA, 0x40A2), tps_av) << 8);
    if (flag_igk_on && !opst_stop && !opst_start)
        x_E070 = x_E072 >> 6;
    x_E074 = mul_u16_shr13_sat(x_E070, x_E05C);
    x_E078 = mulfrac_u16(x_E03C, x_E02A);
    x_E07E = f_51B8E(x_E078 << 5, x_E044);
    tab_axis_x_u16(VSEL(0x001D185A, 0x001D160E), x_E07E + 0x8000);
    x_E080 = tab_curve_u16(VSEL(0x001F2814, 0x001F1AC8)) - 0x8000;
    x_E082 = clamp_s16(add_s16_sat(x_E082, tab_curve_u16(VSEL(0x001F2804, 0x001F1AB8)) - 0x8000), c_70E8E, c_70E8C);
    x_E084 = add_s16_sat(x_E080, x_E082);
    a = tab_curve_near_u16(c_6C0C2, n_32);
    x_E086 = clamp_s16(x_E084, -a, a);
    x_E044 = add_u16_s16_sat(x_E074 << 5, x_E086);
    if (x_E044 > 0x7FFF)
        x_E044 = 0x7FFF;
    if (x_E088 > x_E062)
        a = add_u16_sat(x_E088, c_709D0);
    else
        a = add_u16_sat(x_E062, c_709D0);
    b = add_u16_sat(add_u16_sat(x_E040, tab_dmap_bw_u16(VSEL(0x40CA, 0x40B2), n_32, v_41008)),
                    tab_dcurve_w_u16(VSEL(0x40D6, 0x40BE), t_ast));
    if (a > b)
        x_E08A = a;
    else
        x_E08A = b;
#if SW_VERSION == 430069
    if (add_u16_sat(x_E0BA, c_709D0) < x_E08A) {
    } else
        x_E08A = add_u16_sat(x_E0BA, c_709D0);
#endif
    if (x_E08A > 0x03FF)
        x_E08A = 0x03FF;
    if (x_E08A >= x_E046) {
        x_E046 = x_E08A;
        x_E08C = x_E08A << 6;
        x_E08E = c_70918 - 1;
    } else if (x_E08E != 0)
        x_E08E--;
    else {
        if (x_E08C >= c_709CE)
            x_E08C = x_E08C - c_709CE;
        else
            x_E08C = 0;
        x_E046 = x_E08C >> 6;
        if (x_E046 < x_E08A)
            x_E046 = x_E08A;
    }
    x_E096 = sub_s16_sat(x_E046 << 5, x_E044);
    tab_axis_x_u16(VSEL(0x001D186C, 0x001D1620), x_E096 + 0x8000);
    x_E098 = tab_curve_u16(VSEL(0x001F2834, 0x001F1AE8)) - 0x8000;
    x_E09A = clamp_s16(add_s16_sat(x_E09A, tab_curve_u16(VSEL(0x001F2824, 0x001F1AD8)) - 0x8000), c_70E92, c_70E90);
    x_E09C = add_s16_sat(x_E098, x_E09A) >> 5;
    if (x_E09C > 0) {
        if (!b_FD08_14) {
            x_E094++;
            if (x_E094 < 1)
                x_E094 = 0xFFFF;
            x_E090 = 0;
        }
        x_E09E = x_E09C;
        if (x_E09E > x_E0A2) {
            x_E0A2 = x_E09E;
            v_40027 = n_32;
            v_40028 = tco;
            v_404E6 = pvs_av;
            v_404E8 = tps_av;
            v_404EA = isapwm_cor_isa;
            v_404EC = maf_kgh;
            v_404EE = amb_press;
        }
        b_FD08_14 = 1;
        x_E090++;
        if (x_E090 < 1)
            x_E090 = 0xFFFF;
        if (x_E090 > x_E092)
            x_E092 = x_E090;
    } else {
        x_E09E = 0;
        b_FD08_14 = 0;
    }
    if (!b_FD16_4) {
        if (x_E09E >= c_709CC) {
            if (x_E0B2 >= c_7091A) {
                fmon_fault_type = 1;
                FLT_REPORT(FLT_115, c_6DA70, b_FDC0_3)
            } else
                x_E0B2++;
        } else {
            x_E0B2 = 0;
            if (b_FDC0_3) {
                FLT_REPORT(FLT_115, c_6DA70, b_FDC0_3)
            }
        }
    } else
        x_E0B2 = 0;
    x_E0A0 = div_u32_u16_sat((uint32)x_E09E << 13, x_E05C);
    if (x_E0A0 > 0x03FF)
        x_E0A0 = 0x03FF;
    x_E042 = sub_u16_sat(x_E06A, x_E0A0);
    x_E0A4 = tab_dmap_bw_u16(VSEL(0x40DE, 0x40C6), n_32, maf);
    if (flag_ac_delay_armed) {
        if (!b_FD08_15) {
            v_40026 = 0;
            b_FD08_15 = flag_ac_delay_armed;
        }
        x_E0AA = f_51962(tab_dmap_bb_u16(VSEL(0x40EA, 0x40D2), n_32, v_401EB),
                         tab_dcurve_b_u8(VSEL(0x40F6, 0x40DE), v_40026) << 1) > 0x7FFF ? 0x7FFF :
                 f_51962(tab_dmap_bb_u16(VSEL(0x40EA, 0x40D2), n_32, v_401EB),
                         tab_dcurve_b_u8(VSEL(0x40F6, 0x40DE), v_40026) << 1);
        if (v_40026 != 0xFF)
            v_40026++;
    } else {
        if (b_FD08_15) {
            v_40026 = 0;
            b_FD08_15 = flag_ac_delay_armed;
            x_E0AC = x_E0AA;
        }
        if (v_40026 != 0xFF) {
            x_E0AA = f_51962(x_E0AC, tab_dcurve_b_u8(VSEL(0x40FE, 0x40E6), v_40026) << 1) > 0x7FFF ? 0x7FFF :
                     f_51962(x_E0AC, tab_dcurve_b_u8(VSEL(0x40FE, 0x40E6), v_40026) << 1);
            v_40026++;
        } else
            x_E0AA = 0;
    }
#if SW_VERSION == 430069
    a = add_u16_sat(x_E0B0, add_u16_sat(x_E0A6, add_u16_sat(x_E0AE, add_u16_sat(x_E0A4, x_E0AA))));
    if (b_FD20_4)
        a = add_u16_sat(a, c_709AA << 5);
    x_E0A8 = a > 0x7FFF ? 0x7FFF : a;
#else
    x_E0A8 = add_u16_sat(x_E0B0, add_u16_sat(x_E0A6, add_u16_sat(x_E0AE, add_u16_sat(x_E0A4, x_E0AA)))) > 0x7FFF ? 0x7FFF :
             add_u16_sat(x_E0B0, add_u16_sat(x_E0A6, add_u16_sat(x_E0AE, add_u16_sat(x_E0A4, x_E0AA))));
#endif
    x_E040 = x_E0A8 >> 5;
}

/* Initialize x_E0A6 from startup coolant temperature curve and clear x_E0AA. */
void ee_tco_st_curve_init(void) /* 430069: 0x114B2 */
{
    x_E0A6 = tab_curve_near_u16(c_6C106, tco_st);
    x_E0AA = 0;
    b_FD08_15 = flag_ac_delay_armed;
}

/* ee_load_tco_term_calc (037 f37_115BE): x_E0B0, the coolant-temperature term of the load-limit sum in ee_load_limit_calc (carved) */
extern uint16 x_E0B0;

void ee_load_tco_term_calc(void) /* 430069: 0x116FE */
{
    x_E0B0 = tab_dmap_bb_u16(VSEL(0x4116, 0x40FE), tco, v_40434);
}

void ee_load_rec_xe092(void) /* 430069: 0x114CC */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE092, 20, 9)) {
        x_E092 = *p;
        x_E094 = p[1];
        x_E0A2 = p[2];
        v_404E6 = p[3];
        v_404E8 = p[4];
        v_404EA = p[5];
        v_404EC = p[6];
        v_404EE = p[7];
        v_40027 = ((uint8 *)p)[16];
        v_40028 = ((uint8 *)p)[17];
    } else {
        x_E092 = 0;
        x_E094 = 0;
        x_E0A2 = 0;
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
    p = i_F9C0;
    p[0] = x_E092;
    p[1] = x_E094;
    p[2] = x_E0A2;
    p[3] = v_404E6;
    p[4] = v_404E8;
    p[5] = v_404EA;
    p[6] = v_404EC;
    p[7] = v_404EE;
    ((uint8 *)p)[16] = v_40027;
    ((uint8 *)p)[17] = v_40028;
    EE_STORE(EE_REC_XE092, 20, 9);
}

void ee_load_rec_bfd10(void) /* 430069: 0x13748 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD10, 4, 1)) {
        b_FD10_2 = nzb(*(uint8 *)p);
        b_FD10_3 = nzb(((uint8 *)p)[1]);
    } else {
        b_FD10_2 = 0;
        b_FD10_3 = 0;
    }
}

void ee_store_rec_bfd10(void) /* 430069: 0x137A6 */
{
    uint16 *p;
    p = i_F9C0;
    if (b_FD10_2 && b_FD10_4)
        *(uint8 *)p = 1;
    else
        *(uint8 *)p = 0;
    if (b_FD10_3 && b_FD10_5)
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
    p = i_F9C0;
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
    p = i_F9C0;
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
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40508, VSEL(130, 122), VSEL(64, 60))) {
        d = v_40508;
        s = (uint8 *)p;
        for (i = 0; i < VSEL(0x28, 0x24); i++) {
            *d = *s;
            d++;
            s++;
        }
        d = v_40530;
        s = (uint8 *)p + VSEL(0x28, 0x24);
        for (i = 0; i < VSEL(0x28, 0x24); i++) {
            *d = *s;
            d++;
            s++;
        }
        d = v_40558;
        s = (uint8 *)p + VSEL(0x50, 0x48);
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
    p = i_F9C0;
    s = v_40508;
    d = (uint8 *)p;
    for (i = 0; i < VSEL(40, 36); i++) {
        *d = *s;
        s++;
        d++;
    }
    s = v_40530;
    d = (uint8 *)p + VSEL(40, 36);
    for (i = 0; i < VSEL(40, 36); i++) {
        *d = *s;
        s++;
        d++;
    }
    s = v_40558;
    d = (uint8 *)p + VSEL(80, 72);
    for (i = 0; i < 48; i++) {
        *d = *s;
        s++;
        d++;
    }
    EE_STORE(EE_REC_V40508, VSEL(130, 122), VSEL(64, 60));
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
#if SW_VERSION == 430037   /* 430037: 18-word records, the tails differ */
    p->w20 = -1;
    p->w22 = 0;
#else
    p->w20 = 0;
    p->w24 = -1;
    p->w22 = -1;
    p->w26 = 0;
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
#if SW_VERSION == 430037
    p->w20 = 0;
    p->w22 = -1;
#else
    p->w20 = 0;
    p->w24 = -1;
    p->w22 = -1;
    p->w26 = 0;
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
    p = i_F9C0;
#if SW_VERSION == 430037   /* 430037 record: two words, a byte (v_403F6), checksum at +6 */
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V405A4, 8, 3)) {
        v_405A4 = *p;
        v_405A6 = p[1];
        v_403F6 = ((uint8 *)p)[4];
    } else {
        v_405A4 = 0;
        v_405A6 = 0;
        v_403F6 = 0;
    }
#else
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V405A4, 6, 2)) {
        v_405A4 = *p;
        v_405A6 = p[1];
    } else {
        v_405A4 = 0;
        v_405A6 = 0;
    }
#endif
}

void ee_store_rec_v405a4(void) /* 430069: 0x15714 */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = v_405A4;
    p[1] = v_405A6;
#if SW_VERSION == 430037   /* 430037 adds v_403F6 and a zero pad byte to the record */
    ((uint8 *)p)[4] = v_403F6;
    ((uint8 *)p)[5] = 0;
#endif
    p[EE15714_CHK] = crc16_far((const far_uint8 *)i_F9C0, EE15714_PAYLOAD);
    ee_write_block(EE_REC_V405A4, EE15714_PAYLOAD + 2, 1);
}

void ee_load_tps_ad_bol(void) /* 430069: 0x1B2F2; name inferred */
{
    register uint16 *p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE176, 12, 5)) {
        x_E176 = *p;
        x_E178 = p[1];
        x_E172 = p[2];
        x_E174 = p[3];
        if (p[4] == EE_FLAG_OFF)
            tps_ad_bol_req = 0;
        else
            tps_ad_bol_req = 1;
    } else {
        x_E176 = (uint16)c_v_tps_ad_bol_ini_1 << 2;
        x_E178 = (uint16)c_v_tps_ad_bol_ini_2 << 2;
        x_E172 = (uint16)c_v_tps_sp_lih_1 << 2;
        x_E174 = (uint16)c_v_tps_sp_lih_2 << 2;
        tps_ad_bol_req = 1;
    }
}

void ee_store_tps_ad_bol(void) /* 430069: 0x1B38C; name inferred */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = x_E176;
    p[1] = x_E178;
    p[2] = x_E172;
    p[3] = x_E174;
    if ((uint8)tps_ad_bol_req == 1)
        p[4] = EE_FLAG_ON;
    else
        p[4] = EE_FLAG_OFF;
    EE_STORE(EE_REC_XE176, 12, 5);
}

void ee_load_rec_v406b2(void) /* 430069: 0x1BDBE */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V406B2, 8, 3)) {
#if SW_VERSION == 430037   /* 430037 record: flag byte first, words at +2 / +4 */
        if (*(uint8 *)p == 0x40)
            b_FD9C_5 = 1;
        else
            b_FD9C_5 = 0;
        v_406B2 = p[1];
        v_406B4 = p[2];
#else
        if (((uint8 *)p)[4] == 0x40)
            b_FD9C_5 = 1;
        else
            b_FD9C_5 = 0;
        v_406B2 = *p;
        v_406B4 = p[1];
#endif
    } else
        b_FD9C_5 = 0;
}

void ee_store_rec_v406b2(void) /* 430069: 0x1BE20 */
{
    uint16 *p;
    p = i_F9C0;
#if SW_VERSION == 430037   /* 430037 record: flag byte, 0, two words, checksum */
    if (b_FD9C_5)
        ((uint8 *)p)[0] = 0x40;
    else
        ((uint8 *)p)[0] = 2;
    ((uint8 *)p)[1] = 0;
    p[1] = v_406B2;
    p[2] = v_406B4;
#else
    if (b_FD9C_5)
        ((uint8 *)p)[4] = 0x40;
    else
        ((uint8 *)p)[4] = 2;
    ((uint8 *)p)[5] = 0;
    p[0] = v_406B2;
    p[1] = v_406B4;
#endif
    EE_STORE(EE_REC_V406B2, 8, 3);
}

#pragma c166cc swtab 6C478
void ee_load_cat_variant(void) /* 430069: 0x1D968; name inferred */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && ee_read_block(VSEL(0x004A, 0x0048), 4, 1) == 1 && p[1] == crc16_far((const far_uint8 *)i_F9C0, 2)) {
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
    p = i_F9C0;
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

extern uint8 v_4013D[6], v_u8_arr_40143[6], v_40149[6], v_4014F;
extern uint8 v_4042F, v_40719, v_40AE0, v_40D0E, v_40E7C;
extern uint16 v_40C6E, v_40DDC;
extern uint16 x_E0E4, x_E1C8, x_E1CA, x_E1CC, x_E1CE, x_E1D0, x_E1D2;
extern uint16 x_E324, x_E33A, x_E45E[6];
extern uint8 x_E33B, x_u8_E37C, x_u8_E37D;
extern volatile uint8 x_u8_E378;
extern volatile uint16 x_u16_E37C;
extern sint32 x_s32_E378, x_s32_E37C;
extern uint8 i_FB8C[6];
extern const uint16 c_70958, c_7095A, c_7096A, c_7096C, c_70A06;
extern const uint8 c_70B0A, c_70B58, c_70C38, c_70D59, c_70DA9, c_70DB7, c_70DBA;
extern const uint8 c_EC598[6], c_EC59E[], c_EC5AA[], c_EC5B2[], c_EC5BA[], c_EC5C2[], c_EC5CA[], c_EC5D2[], c_EC5DE[];
extern bit b_FDB2_3;
extern bit b_FDB4_15;
extern bit b_FDB6_0, b_FDB6_9, b_FDB6_10;
extern bit b_FDBC_14, b_FDBC_15;
extern uint8 tab_curve_u8(uint32 p);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr6_sat(uint16 a, uint16 b);
extern uint16 clamp_u16(uint16 x, uint16 lo, uint16 hi);

#define TB_215D2_AX   VSEL(0x001D1242, 0x001D110A)
#define TB_215D2_C1   VSEL(0x001D39FC, 0x001D3971)
#define TB_215D2_C2   VSEL(0x001D3A02, 0x001D3977)
#define TB_215D2_C3   VSEL(0x001D3A88, 0x001D39FD)
#define TB_215D2_C4   VSEL(0x001D3A8E, 0x001D3A03)

/* Per-cylinder fuel/air adaptation update step. */
void ee_cyl_adapt_step(void) /* 430069: 0x215D2, 430037: 0x21B8C */
{
    if (c_EC598[cyl_idx_cur] == 0) {
        if (v_40D0E != 0 && !b_FD78_0)
            v_40D0E--;
    } else {
        if (v_40E7C != 0 && !b_FD78_2)
            v_40E7C--;
    }

    if (c_EC598[cyl_idx_cur] == 0) {
        x_u8_E37C = tab_dcurve_w_u8((uint16)c_EC5AA, x_E1D4);
        x_u8_E37D = tab_dcurve_w_u8((uint16)c_EC5BA, x_E324);
    } else {
        x_u8_E37C = tab_dcurve_w_u8((uint16)c_EC5B2, x_E1D6);
        x_u8_E37D = tab_dcurve_w_u8((uint16)c_EC5C2, x_E324);
    }

    x_u8_E378 = add_u16_sat(
        sub_u16_sat(0x03C0 - ((uint16)v_40AE0 + 0x00A0), ((uint16)c_70B0A + 0x01D2) >> 1),
        mul_u16_shr6_sat(
            tab_dmap_ww_u16(c_EC59E, x_E0E4, x_E33A),
            ((uint16)(x_u8_E37C * x_u8_E37D) >> 8) + 0x0040)) >> 4;

    if (x_u8_E378 > 0x78)
        i_FB8C[cyl_idx_cur] = 0x78;
    else
        i_FB8C[cyl_idx_cur] = x_u8_E378;

    if (x_E45E[cyl_idx_cur] > 0x00FF)
        v_4014F = v_4013D[cyl_idx_cur] = 0xFF;
    else
        v_4014F = v_4013D[cyl_idx_cur] = (uint8)x_E45E[cyl_idx_cur];

    if (flt_cp_valve_stage || flt_crank_cam_sync || b_FDB2_3 || vanos_bank_a_state == 3 || flt_crank_sensor
        || flt_tco_plaus || flt_maf_sensor || flt_tps_plaus || flt_sa_valve_stage || b_FDC2_15
        || b_FDC2_13 || b_FDB6_1 || flt_cp_purge_flow || flt_sa_flow_diag || flt_knock_cyl1
        || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6) {
        v_4074E[cyl_idx_cur] = OFS16_ZERO;
        if (c_EC598[cyl_idx_cur] == 0) {
            x_E1DC[0] = OFS16_ZERO;
            return;
        } else {
            x_E1DC[1] = OFS16_ZERO;
            return;
        }
    }

    tab_axis_x_u16(TB_215D2_AX, x_E0E4);
    if (v_4042F > c_70D59
        && tab_curve_u8(TB_215D2_C1) > x_E33B
        && tab_curve_u8(TB_215D2_C3) < x_E33B) {
        if ((c_EC598[cyl_idx_cur] == 0 && (v_40C6E & 8) != 0 && x_E1D4 < c_70A06
             && !flt_misfire_cyl1 && !flt_misfire_cyl3 && !flt_misfire_cyl5 && !flt_o2_heat_up_b1 && !b_FDB4_5
             && !b_FDBC_14 && !flt_o2_up_b1_stuck && !b_FDB6_0 && !flt_o2_up_bank1 && !b_FDB4_15
             && !b_FDB4_14 && !flt_o2_up_b1_diag)
            || (c_EC598[cyl_idx_cur] != 0 && (v_40DDC & 8) != 0 && x_E1D6 < c_70A06
                && !flt_misfire_cyl2 && !flt_misfire_cyl4 && !flt_misfire_cyl6 && !flt_o2_heat_up_b2 && !b_FDB4_7
                && !b_FDBC_15 && !flt_o2_up_b2_stuck && !b_FDB6_10 && !flt_o2_up_bank2 && !b_FDB6_9
                && !b_FDB6_8 && !flt_o2_up_b2_diag)) {
            if (c_EC598[cyl_idx_cur] == 0) {
                if (absdiff_s16(v_40149[cyl_idx_cur], v_4013D[cyl_idx_cur]) < c_70DA9
                    && v_4013D[cyl_idx_cur] < c_70DB7
                    && v_4013D[cyl_idx_cur] > c_70DBA
                    && v_40D0E == 0) {
                    v_u8_arr_40143[cyl_idx_misfire] = sub_s8_sat((uint8)(((uint16)v_4013D[cyl_idx_cur] + (uint16)v_4013D[v_40085]) >> 1), v_4013D[cyl_idx_misfire]);
                    switch (cyl_idx_misfire) {
                    case 0:
                        x_E1C8 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                        break;
                    case 2:
                        x_E1CC = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                        break;
                    case 4:
                        x_E1CA = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                    }
                    switch (cyl_idx_misfire) {
                    case 0:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1C8 + OFS16_ZERO);
                        break;
                    case 2:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1CC + OFS16_ZERO);
                        break;
                    case 4:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1CA + OFS16_ZERO);
                    }
                    x_s32_E37C = (sint32)(sint16)(v_4074E[cyl_idx_misfire] - OFS16_ZERO)
                               + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                               - (sint32)(sint16)(x_E1DC[0] - OFS16_ZERO)
                               + OFS16_ZERO;
                    if (x_s32_E37C < 0)
                        v_4074E[cyl_idx_misfire] = c_7096C;
                    else if (x_s32_E37C > 0xFFFF)
                        v_4074E[cyl_idx_misfire] = c_7096A;
                    else if (x_u16_E37C < c_7096C)
                        v_4074E[cyl_idx_misfire] = c_7096C;
                    else if (x_u16_E37C > c_7096A)
                        v_4074E[cyl_idx_misfire] = c_7096A;
                    else
                        v_4074E[cyl_idx_misfire] = x_u16_E37C;

                    tab_axis_x_u16(TB_215D2_AX, x_E0E4);
#if SW_VERSION != 430037
                    #pragma c166cc ifreload
#endif
                    if (tab_curve_u8(TB_215D2_C4) < x_E33B
                        && tab_curve_u8(TB_215D2_C2) > x_E33B
                        && v_40719 < c_70B58)
#if SW_VERSION != 430037
                        if (vb_adc_raw > c_70C38)
#endif
                    {
                        v_4074E[0] = OFS16_ZERO;
                        v_4074E[2] = OFS16_ZERO;
                        v_4074E[4] = OFS16_ZERO;
                        switch (cyl_idx_misfire) {
                        case 0:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1C8 + OFS16_ZERO);
                            break;
                        case 2:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1CC + OFS16_ZERO);
                            break;
                        case 4:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1CA + OFS16_ZERO);
                        }
                        x_u16_E37C = x_E1D8[0];
                        x_s32_E378 = (sint32)(sint16)(v_u16_arr_4075A[cyl_idx_misfire] - OFS16_ZERO)
                                   + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                                   - (sint32)(sint16)(x_u16_E37C - OFS16_ZERO)
                                   + OFS16_ZERO;
                        if (x_s32_E378 < 0)
                            v_u16_arr_4075A[cyl_idx_misfire] = c_7095A;
                        else if (x_s32_E378 > 0xFFFF)
                            v_u16_arr_4075A[cyl_idx_misfire] = c_70958;
                        else
                            v_u16_arr_4075A[cyl_idx_misfire] = clamp_u16((uint16)x_s32_E378, c_7095A, c_70958);
                    }
                    if (cyl_idx_cur == 0) {
                        x_E1DC[0] = div_u32_u16_sat((uint32)v_4074E[0] + v_4074E[2] + v_4074E[4], 3);
                        x_E1D8[0] = div_u32_u16_sat((uint32)v_u16_arr_4075A[0] + v_u16_arr_4075A[2] + v_u16_arr_4075A[4], 3);
                    }
                } else {
                    x_E1C8 = 0;
                    x_E1CC = 0;
                    x_E1CA = 0;
                }
            } else {
                if (absdiff_s16(v_40149[cyl_idx_cur], v_4013D[cyl_idx_cur]) < c_70DA9
                    && v_4013D[cyl_idx_cur] < c_70DB7
                    && v_4013D[cyl_idx_cur] > c_70DBA
                    && v_40E7C == 0) {
                    v_u8_arr_40143[cyl_idx_misfire] = sub_s8_sat((uint8)(((uint16)v_4013D[cyl_idx_cur] + (uint16)v_4013D[v_40085]) >> 1), v_4013D[cyl_idx_misfire]);
                    switch (cyl_idx_misfire) {
                    case 1:
                        x_E1D0 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                        break;
                    case 3:
                        x_E1D2 = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                        break;
                    case 5:
                        x_E1CE = mulfrac_s16((sint16)(sint8)v_u8_arr_40143[cyl_idx_misfire] << 8, (uint16)tab_dmap_ww_u8(c_EC5D2, x_E0E4, x_E33A) << 8);
                    }
                    switch (cyl_idx_misfire) {
                    case 1:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1D0 + OFS16_ZERO);
                        break;
                    case 3:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1D2 + OFS16_ZERO);
                        break;
                    case 5:
                        lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5DE, x_E1CE + OFS16_ZERO);
                    }
                    x_s32_E37C = (sint32)(sint16)(v_4074E[cyl_idx_misfire] - OFS16_ZERO)
                               + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                               - (sint32)(sint16)(x_E1DC[1] - OFS16_ZERO)
                               + OFS16_ZERO;
                    if (x_s32_E37C < 0)
                        v_4074E[cyl_idx_misfire] = c_7096C;
                    else if (x_s32_E37C > 0xFFFF)
                        v_4074E[cyl_idx_misfire] = c_7096A;
                    else if (x_u16_E37C < c_7096C)
                        v_4074E[cyl_idx_misfire] = c_7096C;
                    else if (x_u16_E37C > c_7096A)
                        v_4074E[cyl_idx_misfire] = c_7096A;
                    else
                        v_4074E[cyl_idx_misfire] = x_u16_E37C;

                    tab_axis_x_u16(TB_215D2_AX, x_E0E4);
#if SW_VERSION != 430037
                    #pragma c166cc ifreload
#endif
                    if (tab_curve_u8(TB_215D2_C4) < x_E33B
                        && tab_curve_u8(TB_215D2_C2) > x_E33B
                        && v_40719 < c_70B58)
#if SW_VERSION != 430037
                        if (vb_adc_raw > c_70C38)
#endif
                    {
                        v_4074E[1] = OFS16_ZERO;
                        v_4074E[3] = OFS16_ZERO;
                        v_4074E[5] = OFS16_ZERO;
                        switch (cyl_idx_misfire) {
                        case 1:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1D0 + OFS16_ZERO);
                            break;
                        case 3:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1D2 + OFS16_ZERO);
                            break;
                        case 5:
                            lam_cyl_ad_trim = tab_dcurve_w_u16((uint16)c_EC5CA, x_E1CE + OFS16_ZERO);
                        }
                        x_u16_E37C = x_E1D8[1];
                        x_s32_E378 = (sint32)(sint16)(v_u16_arr_4075A[cyl_idx_misfire] - OFS16_ZERO)
                                   + (sint32)(sint16)(lam_cyl_ad_trim - OFS16_ZERO)
                                   - (sint32)(sint16)(x_u16_E37C - OFS16_ZERO)
                                   + OFS16_ZERO;
                        if (x_s32_E378 < 0)
                            v_u16_arr_4075A[cyl_idx_misfire] = c_7095A;
                        else if (x_s32_E378 > 0xFFFF)
                            v_u16_arr_4075A[cyl_idx_misfire] = c_70958;
                        else
                            v_u16_arr_4075A[cyl_idx_misfire] = clamp_u16((uint16)x_s32_E378, c_7095A, c_70958);
                    }
                    if (cyl_idx_cur == 1) {
                        x_E1DC[1] = div_u32_u16_sat((uint32)v_4074E[1] + v_4074E[5] + v_4074E[3], 3);
                        x_E1D8[1] = div_u32_u16_sat((uint32)v_u16_arr_4075A[1] + v_u16_arr_4075A[3] + v_u16_arr_4075A[5], 3);
                    }
                } else {
                    x_E1D0 = 0;
                    x_E1D2 = 0;
                    x_E1CE = 0;
                }
            }
            v_40149[cyl_idx_cur] = v_4013D[cyl_idx_cur];
            return;
        } else {
            v_4074E[cyl_idx_cur] = OFS16_ZERO;
            if (c_EC598[cyl_idx_cur] == 0) {
                x_E1DC[0] = OFS16_ZERO;
                return;
            } else {
                x_E1DC[1] = OFS16_ZERO;
                return;
            }
        }
    } else {
        v_4074E[cyl_idx_cur] = OFS16_ZERO;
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
    p = (struct cal22 *)i_F9C0;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_XE1D4, 18, p)) {
        x_u16_arr_E1D4[0] = p->w0;
        x_u16_arr_E1D4[1] = p->w1;
        v_u16_arr_4075A[0] = p->w2;
        v_u16_arr_4075A[1] = p->w3;
        v_u16_arr_4075A[2] = p->w4;
        v_u16_arr_4075A[3] = p->w5;
        v_u16_arr_4075A[4] = p->w6;
        v_u16_arr_4075A[5] = p->w7;
    } else {
        x_u16_arr_E1D4[0] = 0;
        x_u16_arr_E1D4[1] = 0;
        v_u16_arr_4075A[0] = OFS16_ZERO;
        v_u16_arr_4075A[1] = OFS16_ZERO;
        v_u16_arr_4075A[2] = OFS16_ZERO;
        v_u16_arr_4075A[3] = OFS16_ZERO;
        v_u16_arr_4075A[4] = OFS16_ZERO;
        v_u16_arr_4075A[5] = OFS16_ZERO;
    }
    v_4074E[0] = OFS16_ZERO;
    v_4074E[1] = OFS16_ZERO;
    v_4074E[2] = OFS16_ZERO;
    v_4074E[3] = OFS16_ZERO;
    v_4074E[4] = OFS16_ZERO;
    v_4074E[5] = OFS16_ZERO;
    x_E1DC[0] = OFS16_ZERO;
    x_E1DC[1] = OFS16_ZERO;
    x_E1D8[0] = div_u32_u16_sat((uint32)v_u16_arr_4075A[0] + v_u16_arr_4075A[2] + v_u16_arr_4075A[4], 3);
    x_E1D8[1] = div_u32_u16_sat((uint32)v_u16_arr_4075A[1] + v_u16_arr_4075A[3] + v_u16_arr_4075A[5], 3);
}

void ee_store_rec_xe1d4(void) /* 430069: 0x221EC */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = x_E1D4;
    p[1] = x_E1D6;
    p[2] = v_4075A;
    p[3] = v_4075C;
    p[4] = v_4075E;
    p[5] = v_40760;
    p[6] = v_40762;
    p[7] = v_40764;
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
#if SW_VERSION == 430069
    v_40155 = 0;
    v_40157 = 0;
    v_40158 = 0;
#endif
}

void ee_load_rec_v41fe2(void) /* 430069: 0x2257E */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V41FE2, VSEL(32, 28), VSEL(15, 13))) {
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
#if SW_VERSION == 430069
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
    p = i_F9C0;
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
#if SW_VERSION == 430037   /* 430037 record: no v_40155 / v_40157 / v_40158, checksum at p[13] */
    EE_STORE(EE_REC_V41FE2, 28, 13);
#else
    ((uint8 *)p)[26] = v_40155;
    ((uint8 *)p)[27] = v_40157;
    ((uint8 *)p)[28] = v_40158;
    EE_STORE(EE_REC_V41FE2, 32, 15);
#endif
}

void ee_load_rec_v40766(void) /* 430069: 0x23E0C */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40766, 8, 3)) {
#if SW_VERSION == 430037   /* 430037 record: three bytes, then the word */
        v_4015F = *(uint8 *)p;
        v_40160 = ((uint8 *)p)[1];
        v_40154 = ((uint8 *)p)[2];
        v_40766 = p[2];
#else
        v_4015F = ((uint8 *)p)[2];
        v_40160 = ((uint8 *)p)[3];
        v_40154 = ((uint8 *)p)[4];
        v_40766 = *p;
#endif
    } else {
        v_40154 = 0;
        v_40766 = 0;
    }
    v_40161 = 0xFF;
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
    r = (struct ee_rec_40766 *)i_F9C0;
    r->b4015F = v_4015F;
    r->b40160 = v_40160;
    r->b40154 = v_40154;
    r->w40766 = v_40766;
    r->chk = crc16_far((const far_uint8 *)i_F9C0, EE_REC_40766_PAYLOAD);
    ee_write_block(EE_REC_V40766, EE_REC_40766_PAYLOAD + 2, 1);
}

/* ee_reset_cause_report (037 f37_249FA): EEPROM job error state. A nonzero x_E7E9 / x_E00E is kept in v_40164 / v_40165 with
   sys_ee_fault_flags bit 12 set (cleared when both are 0); the EEPROM fault 0x1000 is reported (fmon_report_ee) into
   b_FDBA_10, its v_410E8 bit cleared once tested. 430069 also reports fault 159 (error type 1) while x_E7E9 == 4. */
extern uint8 x_E00E, v_4155C;
#if SW_VERSION == 430069
extern bit b_FDC4_15;
extern const uint8 c_6DE38[];
#endif
/* Latch reset cause x_E7E9/x_E00E and report EEPROM fault monitor status. */
void ee_reset_cause_report(void) /* 430069: 0x244C8 */
{
    if (x_E7E9 != 0 || x_E00E != 0) {
        v_40164 = x_E7E9;
        v_40165 = x_E00E;
        sys_ee_fault_flags |= 0x1000;
    } else
        sys_ee_fault_flags &= 0xEFFF;
    fmon_report_ee(0x1000);
    b_FDBA_10 = fmon_fault_active;
    if (v_4155C & 0x20)
        v_410E8 &= VSEL(0xFBFF, 0xFFBF);
#if SW_VERSION == 430069
    if (x_E7E9 == 4) {
        fmon_fault_type = 1;
        FLT_REPORT(FLT_159, c_6DE38, b_FDC4_15)
    }
#endif
}

void ee_load_rec_v40164(void) /* 430069: 0x24550 */
{
    uint16 *p;
    p = i_F9C0;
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
    p = i_F9C0;
    *(uint8 *)p = v_40164;
    ((uint8 *)p)[1] = v_40165;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_V40164, 4, 1);
}

#if SW_VERSION == 430069
/* ee_cal_cb5_latch (430069 only): copy calibration byte c_70CB5 to v_40171 and latch vb_adc_raw/igk_adc_raw unless x_E7E9 == 4 */
extern const uint8 c_70CB5;
extern uint8 v_40171, x_E7DD, x_E7DE, igk_adc_raw;
#pragma c166cc bytekeep on
void ee_cal_cb5_latch(void) /* 430069: 0x245EC */
{
#pragma c166cc noxrnp
    v_40171 = c_70CB5;
    if (x_E7E9 != 4) {
        x_E7DD = vb_adc_raw;
        x_E7DE = igk_adc_raw;
    }
#pragma c166cc noxrnp off
}
#pragma c166cc bytekeep off
#endif

void ee_load_rec_v40172(void) /* 430069: 0x24C16 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40172, 6, 2)) {
        v_40172 = *(uint8 *)p;
        v_40173 = ((uint8 *)p)[1];
        v_40174 = ((uint8 *)p)[2];
        v_40175 = ((uint8 *)p)[3];
    } else {
        v_40172 = 0xFF;
        v_40173 = 0xFF;
        v_40174 = 0xFF;
        v_40175 = 0;
    }
}

void ee_store_rec_v40172(void) /* 430069: 0x24C86 */
{
    uint16 *p;
    p = i_F9C0;
    *(uint8 *)p = v_40172;
    ((uint8 *)p)[1] = v_40173;
    ((uint8 *)p)[2] = v_40174;
    ((uint8 *)p)[3] = v_40175;
    EE_STORE(EE_REC_V40172, 6, 2);
}

void ee_load_rec_xe2a0(void) /* 430069: 0x2B112 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_XE2A0, 4, 1))
        x_E2A0 = *p;
    else
        x_E2A0 = 0;
}

void ee_store_rec_xe2a0(void) /* 430069: 0x2B15E */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = x_E2A0;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_XE2A0, 4, 1);
}

void ee_load_fault_store(void) /* 430069: 0x2B974 */
{
    struct cal2b *p;
    uint16 i;
    struct fmon *o;
    uint8 j;
    p = (struct cal2b *)i_F9C0;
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
    p = i_F9C0;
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
    p[63] = crc16_far((const far_uint8 *)i_F9C0, 0x007E);
    ee_write_block(VSEL(0x0056, 0x0054), 0x0080, 1);
}

void ee_load_rec_xe2bb(void) /* 430069: 0x2D556 */
{
    uint16 *p;
    p = i_F9C0;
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
    p = i_F9C0;
    *(uint8 *)p = x_E2BB;
    ((uint8 *)p)[1] = x_E2BD;
    ((uint8 *)p)[2] = x_E2BF;
    ((uint8 *)p)[3] = x_E2C1;
    ((uint8 *)p)[4] = x_E2C3;
    ((uint8 *)p)[5] = 0;
    EE_STORE(EE_REC_XE2BB, 8, 3);
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_load_rec_v401d8(void) /* 430069: 0x2DA30 */
{
    struct cal2d *p;
    p = (struct cal2d *)i_F9C0;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V401D8, 4, p))
        v_401D8 = p->mode;
    else
        v_401D8 = 0;
    if (v_401D8 != 1) {
        if (v_401D8 == 2)
            b_FD32_3 = 1;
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

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_store_rec_v401d8(void) /* 430069: 0x2DB62 */
{
    uint16 *p;
    p = i_F9C0;
    *(uint8 *)p = v_401D8;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(0x03E2, 4, 1);
}
#endif

void ee_load_rec_xe2dc(void) /* 430069: 0x2F8FC */
{
    uint16 *p;
    p = i_F9C0;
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
    p = i_F9C0;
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

void ee_load_rec_v40882(void) /* 430069: 0x31928 */
{
    register uint16 *p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40882, 10, 4)) {
        v_40882 = *p;
        v_4088C = p[1];
        v_40894 = p[2];
        if (((uint8 *)p)[6] > c_n_sp_add_min_sif && ((uint8 *)p)[6] <= c_n_sp_add_max_sif) {
            v_401EE = ((uint8 *)p)[6];
            n_dif_spi = v_401EE;
        } else {
            v_401EE = 0x80;
            n_dif_spi = v_401EE;
        }
    } else {
        v_40882 = 0;
        v_4088C = 0;
        v_40894 = 0;
        v_401EE = 0x80;
        n_dif_spi = v_401EE;
    }
}

void ee_store_rec_v40882(void) /* 430069: 0x319C6 */
{
    uint16 *p;
    uint16 t;
    t = mulfrac_s16(v_40894, (uint16)c_fac_isapwm_accin_ad << 8);
    p = i_F9C0;
    p[0] = v_40882;
    p[1] = v_4088C;
    p[2] = t;
    ((uint8 *)p)[6] = v_401EE;
    ((uint8 *)p)[7] = 0;
    EE_STORE(EE_REC_V40882, 10, 4);
}

void ee_load_rec_v401f3(void) /* 430069: 0x32A94 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V401F3, 4, 1))
        bat_charge_cond = *(uint8 *)p;
    else
        bat_charge_cond = c_cha_cdn_bat_ini;
    v_4090C = (uint16)bat_charge_cond << 8;
    v_408FC = (uint32)bat_charge_cond * 0x0708;
}

void ee_store_rec_v401f3(void) /* 430069: 0x32B08 */
{
    uint16 *p;
    p = i_F9C0;
    *(uint8 *)p = bat_charge_cond;
    ((uint8 *)p)[1] = 0;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_V401F3, 4, 1);
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_load_rec_bfd1c12(void) /* 430069: 0x32B98 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD1C12, 4, 1)) {
        if (*(uint8 *)p)
            flag_idle_heat_req = 1;
        else
            flag_idle_heat_req = 0;
    } else
        flag_idle_heat_req = 0;
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_store_rec_bfd1c12(void) /* 430069: 0x32BE8 */
{
    uint16 *p;
    p = i_F9C0;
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
    p = i_F9C0;
    if (!ee_load_inhibit && ee_read_block(VSEL(0x028A, 0x0276), 0x0016, 1) == 1 && p[10] == crc16_far((const far_uint8 *)i_F9C0, 0x0014)) {
        v_40C0C = *p;
        v_40951 = ((uint8 *)p)[4];
        for (i = 0; i < 6; i++)
            v_40A85[i] = v_40200[i] = ((uint8 *)p + 6)[i];
        if (((uint8 *)p)[0x12] == 1)
            b_FD3A_4 = 1;
        else
            b_FD3A_4 = 0;
        v_40C0A = p[1];
        v_40ABF = ((uint8 *)p)[5];
        for (i = 0; i < 6; i++)
            v_40BF3[i] = v_401FA[i] = ((uint8 *)p + 0x0C)[i];
        if (((uint8 *)p)[0x13] == 1)
            b_FD3A_5 = 1;
        else
            b_FD3A_5 = 0;
    } else {
        v_40C0D = c_cam_ini_in;
        vb_40C0C = 0;
        BANK_A(0).m_40950 = 0;
        for (i = 0; i < 6; i++)
            v_40A85[i] = v_40200[i] = 0x80;
        b_FD3A_4 = 0;
        v_40C0B = c_cam_ini_ex;
        vb_40C0A = 0;
        BANK_A(1).m_40950 = 0;
        for (i = 0; i < 6; i++)
            v_40BF3[i] = v_401FA[i] = 0x80;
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
    i_FBDE = (c_cor_cam_in_ref + 0x02A0 - v_40958 - (sint8)v_40951 + 0x18) / 16;
    i_FBDD = (c_cor_cam_in_ref + 0x0660 - v_40958 + 0x18) / 16;
}

void ee_store_rec_v40c0c(void) /* 430069: 0x34AE8 */
{
    uint16 *p;
    uint8 i;
    if (vanos_bank_a_state != 3) {
        p = i_F9C0;
        *p = v_40C0C;
        *(uint16 *)((uint8 *)p + 2) = v_40C0A;
        *((uint8 *)p + 4) = v_40951;
        *((uint8 *)p + 5) = v_40ABF;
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
    p = i_F9C0;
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
    p = i_F9C0;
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

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_load_rec_v40f58(void) /* 430069: 0x3A4C0 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40F58, 22, 10)) {
        v_40F58 = p[7];
        v_40F5A = p[8];
        v_403F6 = ((uint8 *)p)[18];
        v_403FC = 0;
        v_40F5C = *p;
        v_40F5E = p[1];
        v_40F60 = p[2];
        v_40F62 = p[3];
        v_40F64 = p[4];
        v_403F8 = ((uint8 *)p)[10];
        v_403F9 = ((uint8 *)p)[11];
        v_403FA = ((uint8 *)p)[12];
        v_403FB = ((uint8 *)p)[13];
    } else {
        v_40F58 = 0;
        v_40F5A = 0;
        v_403F6 = 0;
        v_403FC = 0;
        ds2_cmd_clear_v40f5c_adapt();
    }
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_store_rec_v40f5c(void) /* 430069: 0x3A57C */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = v_40F5C;
    p[1] = v_40F5E;
    p[2] = v_40F60;
    p[3] = v_40F62;
    p[4] = v_40F64;
    ((uint8 *)p)[10] = v_403F8;
    ((uint8 *)p)[11] = v_403F9;
    ((uint8 *)p)[12] = v_403FA;
    ((uint8 *)p)[13] = v_403FB;
    p[7] = v_40F58;
    p[8] = v_40F5A;
    ((uint8 *)p)[18] = v_403F6;
    ((uint8 *)p)[19] = 0;
    p[10] = crc16_far((const far_uint8 *)i_F9C0, 0x0014);
    ee_write_block(0x0304, 0x0016, 1);
}
#endif

void ee_load_rec_v404ca(void) /* 430069: 0x3BEDE */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V404CA, 4, 1))
        amb_press_norm = *p;
    else
        amb_press_norm = 0x7FFF;
}

void ee_store_rec_v404ca(void) /* 430069: 0x3BF2E */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = amb_press_norm;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_V404CA, 4, 1);
}

void ee_load_rec_c6ffb2(void) /* 430069: 0x3DC2C */
{
    uint16 *p;
    uint8 i;
    p = i_F9C0;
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
    p = i_F9C0;
    for (i = 0; i < 8; i++)
        ((uint8 *)p)[i] = c_6FFB2[i];
    EE_STORE(EE_REC_C6FFB2, 10, 4);
}

#pragma c166cc swtab off
void ee_load_sa_diag(void) /* 430069: 0x3EE68; name inferred */
{
    register uint16 *p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40420, 4, 1)) {
        v_40420 = *(uint8 *)p;
        v_400F5 = ((uint8 *)p)[1];
    } else {
        v_40420 = 0;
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
    p = i_F9C0;
    *(uint8 *)p = v_40420;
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
    p = i_F9C0;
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
    p = i_F9C0;
    *(uint8 *)p = v_40492;
    ((uint8 *)p)[1] = v_40493;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_V40492, 4, 1);
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_load_rec_v404c1(void) /* 430069: 0x3F8E6 */
{
    uint16 *p;
    uint16 id;
    p = i_F9C0;
    id = EE_REC_V404C1;
    if (!ee_load_inhibit && EE_LOAD(id, 4, 1))
        v_404C1 = *(uint8 *)p;
    else
        v_404C1 = 0;
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ee_store_rec_v404c1(void) /* 430069: 0x3F94C */
{
    uint16 *p;
    p = i_F9C0;
    *(uint8 *)p = v_404C1;
    ((uint8 *)p)[1] = 0;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(0x03EA, 4, 1);
}
#endif

void ee_load_rec_v410da(void) /* 430069: 0x40000 */
{
    uint8 *d, *s;
    uint16 *p;
    uint8 i;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V410DA, 8, 3)) {
        d = v_410DA;
        s = (uint8 *)i_F9C0;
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
    p = i_F9C0;
    s = v_410DA;
    d = (uint8 *)i_F9C0;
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
    p = i_F9C0;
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
    p = i_F9C0;
    *(uint8 *)p = v_4046D;
    ((uint8 *)p)[1] = v_40453;
    p[1] = crc16_far((const far_uint8 *)i_F9C0, 2);
    ee_write_block(EE_REC_V4046D, 4, 1);
}

void ee_load_km_ctr(void) /* 430069: 0x43DF6; name inferred */
{
    struct cal43 *p;
    p = (struct cal43 *)i_F9C0;
    if (!ee_load_inhibit && ee_read_block(VSEL(0x032E, 0x030C), VSEL(0x1A, 0x16), 1) == 1 && p->chk == crc16_far((const far_uint8 *)i_F9C0, VSEL(0x18, 0x14))) {
        v_40706 = p->w0;
        v_405C4 = p->w2;
        v_405C2 = p->w4;
        v_405B2 = p->w6;
        v_405B4 = p->w8;
        v_4068A = p->w10;
        v_40688 = p->w12;
        tco_start_ee_snap = p->b16;
        v_4043C = p->b17;
        km_ctr_ee_flags = p->b18;
        v_4043F = p->b19;
        km_ctr = v_41162 = p->w14;
#if SW_VERSION == 430069
        v_411D0 = p->w20;
        v_411D2 = p->w22;
#endif
        if (v_41162 == 0xFFFF)
            b_FD4A_5 = 1;
    } else {
        b_FD48_4 = 1;
        v_405C4 = 0;
        v_405C2 = 0;
        v_405B2 = 0;
        v_405B4 = 0;
        v_4068A = 0;
        v_40688 = 0;
        tco_start_ee_snap = 0xFF;
        v_4043C = 0xFF;
        km_ctr_ee_flags = 0;
        b_FD4A_6 = 1;
        km_ctr = c_km_ctr_sub;
        v_41162 = 0xFFFF;
        b_FD4A_5 = 1;
#if SW_VERSION == 430069
        v_411D0 = 0;
        v_411D2 = 0;
#endif
    }
}

void ee_store_rec_v40706(void) /* 430069: 0x43EF8 */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = v_40706;
    p[3] = v_405B2;
    p[4] = v_405B4;
    p[1] = v_405C4;
    p[2] = v_405C2;
    p[5] = v_4068A;
    p[6] = v_40688;
    ((uint8 *)p)[VSEL(16, 14)] = tco_start_ee_snap;
    ((uint8 *)p)[VSEL(17, 15)] = v_4043C;
    ((uint8 *)p)[VSEL(18, 16)] = km_ctr_ee_flags;
    ((uint8 *)p)[VSEL(19, 17)] = v_4043F;
#if SW_VERSION == 430037   /* 430037: shorter record, no v_411D0/v_411D2 */
    p[9] = v_41162;
    p[10] = crc16_far((const far_uint8 *)i_F9C0, 0x0014);
    ee_write_block(0x030C, 0x0016, 1);
#else
    p[7] = v_41162;
    p[10] = v_411D0;
    p[11] = v_411D2;
    p[12] = crc16_far((const far_uint8 *)i_F9C0, 0x0018);
    ee_write_block(0x032E, 0x001A, 1);
#endif
}

void ee_store_rec_adapt(void) /* 430069: 0x48CEA; name inferred */
{
    uint16 w1;
    struct adapt_rec *p;
    uint16 w2;
    w1 = w2 = 0;
    SETB(w1, b_FD64_13, 0x0001);
    SETB(w1, b_FD5C_5, 0x0002);
    SETB(w1, b_FD62_2, 0x0004);
    SETB(w1, b_FD62_8, 0x0008);
    SETB(w1, b_FD58_3, 0x0010);
    SETB(w1, b_FD58_4, 0x0020);
    SETB(w1, b_FD56_9, 0x0040);
    SETB(w1, b_FD5C_10, 0x0080);
    SETB(w1, b_FD5C_9, 0x0100);
    SETB(w1, b_FD64_7, 0x0200);
    SETB(w1, b_FD5C_12, 0x0400);
    SETB(w1, b_FD62_4, 0x0800);
    SETB(w1, b_FD64_6, 0x1000);
    SETB(w1, b_FD5A_7, 0x2000);
    SETB(w1, b_FD5C_11, 0x4000);
    SETB(w1, b_FD56_1, 0x8000);
    SETB(w2, dmtl_fault_latched, 0x0001);
    SETB(w2, b_FD5A_6, 0x0002);
    SETB(w2, b_FD64_12, 0x0004);
    SETB(w2, b_FD66_15, 0x0008);
    SETB(w2, b_FD66_11, 0x0010);
    SETB(w2, b_FD68_14, 0x0020);
    SETB(w2, b_FD6A_3, 0x0040);
    SETB(w2, b_FD56_0, 0x0080);
    SETB(w2, b_FD54_15, 0x0100);
#if SW_VERSION == 430069
    SETB(w2, dmtl_leak_chk_done, 0x0200);
    SETB(w2, dmtl_ref_chk_done, 0x0400);
    SETB(w2, dmtl_pump_chk_done, 0x0800);
#endif
    p = (struct adapt_rec *)i_F9C0;
    p->w41B32 = v_41B32;
    p->w41B5E = v_41B5E;
    p->flags1 = w1;
    p->flags2 = w2;
    p->b404A8 = v_404A8;
    p->b404A9 = v_404A9;
    p->b404AA = v_404AA;
    p->b404BA = v_404BA;
    p->b404B9 = v_404B9;
    p->w41AF6 = v_41AF6;
    p->w41AF8 = v_41AF8;
    p->w41AF4 = v_41AF4;
    p->w41AFA = v_41AFA;
    p->b404A2 = v_404A2;
    p->b404A4 = v_404A4;
    p->b404A3 = v_404A3;
    p->w41B04 = v_41B04;
    p->w41B06 = v_41B06;
    p->w41B08 = v_41B08;
    p->b404A5 = v_404A5;
    p->b40178 = dmtl_diag_result;
    p->b404B2 = v_404B2;
    p->b404B3 = v_404B3;
    p->b404B4 = v_404B4;
    p->w41B0E = v_41B0E;
    p->w41B10 = v_41B10;
    p->w41B12 = v_41B12;
    p->w41B14 = v_41B14;
    p->chk = crc16_far((const far_uint8 *)i_F9C0, ADREC_CHK_LEN);
    ee_write_block(ADREC_EE_ADDR, ADREC_LEN, 1);
}

void ee_load_coding_block(void) /* 430069: 0x48F84; name inferred */
{
    uint16 *p;
    uint16 a;
    uint16 b;
    if (c_conf_dmtl == 1) {
        p = i_F9C0;
        if (!ee_load_inhibit && ee_read_block(ADREC_EE_ADDR, ADREC_LEN, 1) == 1 && REC->chk == crc16_far((const far_uint8 *)i_F9C0, ADREC_CHK_LEN)) {
            a = REC->flags1;
            if ((1 & a) == 1)
                b_FD64_13 = 1;
            else
                b_FD64_13 = 0;
            if ((2 & a) == 2)
                b_FD5C_5 = 1;
            else
                b_FD5C_5 = 0;
            if ((4 & a) == 4)
                b_FD62_2 = 1;
            else
                b_FD62_2 = 0;
            if ((8 & a) == 8)
                b_FD62_8 = 1;
            else
                b_FD62_8 = 0;
            if ((0x0010 & a) == 0x0010)
                b_FD58_3 = 1;
            else
                b_FD58_3 = 0;
            if ((0x0020 & a) == 0x0020)
                b_FD58_4 = 1;
            else
                b_FD58_4 = 0;
            if ((0x0040 & a) == 0x0040)
                b_FD56_9 = 1;
            else
                b_FD56_9 = 0;
            if ((0x0080 & a) == 0x0080)
                b_FD5C_10 = 1;
            else
                b_FD5C_10 = 0;
            if ((0x0100 & a) == 0x0100)
                b_FD5C_9 = 1;
            else
                b_FD5C_9 = 0;
            if ((0x0200 & a) == 0x0200)
                b_FD64_7 = 1;
            else
                b_FD64_7 = 0;
            if ((0x0400 & a) == 0x0400)
                b_FD5C_12 = 1;
            else
                b_FD5C_12 = 0;
            if ((0x0800 & a) == 0x0800)
                b_FD62_4 = 1;
            else
                b_FD62_4 = 0;
            if ((0x1000 & a) == 0x1000)
                b_FD64_6 = 1;
            else
                b_FD64_6 = 0;
            if ((0x2000 & a) == 0x2000)
                b_FD5A_7 = 1;
            else
                b_FD5A_7 = 0;
            if ((0x4000 & a) == 0x4000)
                b_FD5C_11 = 1;
            else
                b_FD5C_11 = 0;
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
                b_FD5A_6 = 1;
            else
                b_FD5A_6 = 0;
            if ((4 & b) == 4)
                b_FD64_12 = 1;
            else
                b_FD64_12 = 0;
            if ((8 & b) == 8)
                b_FD66_15 = 1;
            else
                b_FD66_15 = 0;
            if ((0x0010 & b) == 0x0010)
                b_FD66_11 = 1;
            else
                b_FD66_11 = 0;
            if ((0x0020 & b) == 0x0020)
                b_FD68_14 = 1;
            else
                b_FD68_14 = 0;
            if ((0x0040 & b) == 0x0040)
                b_FD6A_3 = 1;
            else
                b_FD6A_3 = 0;
            if ((0x0080 & b) == 0x0080)
                b_FD56_0 = 1;
            else
                b_FD56_0 = 0;
            if ((0x0100 & b) == 0x0100)
                b_FD54_15 = 1;
            else
                b_FD54_15 = 0;
#if SW_VERSION == 430069   /* dmtl_leak_chk_done..10 are not in the 430037 record */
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
            v_41AF4 = REC->w41AF4;
            v_404A8 = REC->b404A8;
            v_404A9 = REC->b404A9;
            v_404AA = REC->b404AA;
            v_41AF6 = REC->w41AF6;
            v_41AF8 = REC->w41AF8;
            v_41AFA = REC->w41AFA;
            v_41B5E = REC->w41B5E;
            v_404BA = REC->b404BA;
            v_404B9 = REC->b404B9;
            v_41B5C = 0;
            v_404A2 = REC->b404A2;
            v_404A4 = REC->b404A4;
            v_404A3 = REC->b404A3;
            v_41B34 = v_40702 - *p;   /* REC->w41B32 */
            v_41B32 = v_40702 - v_41B34;
            v_41B04 = REC->w41B04;
            v_41B06 = REC->w41B06;
            v_41B08 = REC->w41B08;
            v_404A5 = REC->b404A5;
            dmtl_diag_result = REC->b40178;
            v_404B2 = REC->b404B2;
            v_404B3 = REC->b404B3;
            v_404B4 = REC->b404B4;
            v_41B0E = REC->w41B0E;
            v_41B10 = REC->w41B10;
            v_41B12 = REC->w41B12;
            v_41B14 = REC->w41B14;
        } else {
            b_FD58_9 = 1;
            b_FD5C_1 = 1;
            b_FD64_4 = 1;
            v_41B34 = v_40702;
            v_41B32 = v_40702 - v_41B34;
        }
        if (!b_FD56_1)
            b_FD56_2 = 1;
        b_FD60_3 = 1;
        v_41B42 = c_t_dly_stop_refu;
        v_41B46 = c_t_v_dmtl_max_diag;
        v_41B0C = c_t_ena_dr_dmtl_max;
        v_41B62 = 0x75B1;
        v_41B60 = 0x8000;
    } else
        b_FD56_10 = 1;
}

/* ee_ac_load_comp_calc (037 0x1E31E): runs before the BFD9C record load. Clears flag_ac_req/7, copies b_FD9C_1 to b_FD1C_14,
   sets the flag_idle_heat_req hysteresis on v_40101 against c_70E3B, and (unless b_FD24_7) seeds temp_mmv_sub_cat from the
   temp_sub_ecf_ini map like ecf_afterrun, keeping km_ctr_ee_flags when tco and v_40434 are both near their references.
   069 only: the flag_idle_heat_req part is skipped when c_conf_cru_main_swi is set, and its branches are laid out the other way. */
extern bit b_FD1C_14;
extern uint8 v_401EB, v_4011D, v_40107, v_4010A;
extern sint8 v_40101;
extern const uint8 c_conf_cru_main_swi, c_70CD2, c_70CEC, c_70D54;
extern const sint8 c_70E3B;
extern sint8 add_s8_sat_hi(uint8 a, sint8 b);
/* Compute A/C and accessory load compensation flags and map lookup. */
void ee_ac_load_comp_calc(void) /* 430069: 0x55E96 */
{
    b_FD9C_7 = 0;
    flag_ac_req = 0;
    v_401EB = 0;
    if (b_FD9C_1)
        b_FD1C_14 = 1;
    else
        b_FD1C_14 = 0;
    can_rx_slot1_valid = 1;
#if SW_VERSION == 430069
    if (!c_conf_cru_main_swi) {
        if (!cfg_can_egs_present) {
            if (v_40101 < c_70E3B)
                flag_idle_heat_req = 1;
            else if (add_s8_sat_hi(c_70CD2, c_70E3B) < v_40101)
                flag_idle_heat_req = 0;
        } else
            flag_idle_heat_req = 0;
    }
#else
    if (cfg_can_egs_present)
        flag_idle_heat_req = 0;
    else if (v_40101 < c_70E3B)
        flag_idle_heat_req = 1;
    else if (add_s8_sat_hi(c_70CD2, c_70E3B) < v_40101)
        flag_idle_heat_req = 0;
#endif
    v_4011D = 0;
    if (!b_FD24_7) {
        tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
        tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(v_40101 + 0x80));
        temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
        if (sub_u8_sat(tco_start_ee_snap, c_70CEC) <= tco && sub_u8_sat(v_4043C, c_70D54) <= v_40434 && km_ctr_ee_flags > temp_mmv_sub_cat)
            temp_mmv_sub_cat = km_ctr_ee_flags;
    }
    v_400FD = 0;
    v_40107 = 0;
    v_4010A = 0;
}

void ee_load_rec_bfd9c(void) /* 430069: 0x55F58 */
{
    register uint16 *p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_BFD9C, VSEL(8, 6), VSEL(3, 2))) {
        if (((uint8 *)p)[0] == 0x10)
            cfg_trans_auto = 1;
        if (((uint8 *)p)[1] == 0x20)
            b_FD9C_1 = 1;
        if (((uint8 *)p)[2] == 0x40)
            cfg_can_asc_present = 1;
        cfg_can_egs_present = ((uint8 *)p)[3] == 0x10;
#if SW_VERSION == 430069   /* cfg_trans_smg: b_FD22_0: 430069 only */
        cfg_trans_smg = ((uint8 *)p)[4] == 0x40;
        b_FD22_0 = ((uint8 *)p)[5] == 0x55;
#endif
    } else
        cfg_can_egs_present = 0;
}

void ee_store_rec_bfd9c(void) /* 430069: 0x55FF0 */
{
    uint16 *p;
    p = i_F9C0;
    if (cfg_trans_auto) *(uint8 *)p = 0x10; else *(uint8 *)p = 8;
    if (b_FD9C_1) ((uint8 *)p)[1] = 0x20; else ((uint8 *)p)[1] = 4;
    if (cfg_can_asc_present) ((uint8 *)p)[2] = 0x40; else ((uint8 *)p)[2] = 2;
    if (cfg_can_egs_present) ((uint8 *)p)[3] = 0x10; else ((uint8 *)p)[3] = 2;
#if SW_VERSION == 430069
    if (cfg_trans_smg) ((uint8 *)p)[4] = 0x40; else ((uint8 *)p)[4] = 2;
    if (b_FD22_0) ((uint8 *)p)[5] = 0x55; else ((uint8 *)p)[5] = 0xAA;
#endif
    p[VSEL(3, 2)] = crc16_far((const far_uint8 *)i_F9C0, VSEL(6, 4));
    ee_write_block(0x0042, VSEL(8, 6), 1);
}

void ee_load_er(void) /* 430069: 0x57EB8; name inferred */
{
    struct cal57 *p;
    p = (struct cal57 *)i_F9C0;
    if (!ee_load_inhibit && ee_read_block(VSEL(0x0250, 0x023C), 0x2C, 1) == 1 && p->chk == crc16_far((const far_uint8 *)i_F9C0, 0x2A)) {
        x_E238 = p->w0;
        x_E23A = p->w1;
        x_E23C = p->w2;
        x_E23E = p->w3;
        x_E240 = p->w4;
        x_E202 = p->w5;
        x_E204 = p->w6;
        x_E206 = p->w7;
        x_E208 = p->w8;
        x_E20A = p->w9;
        x_E20C = p->w10;
        x_E20E = p->w11;
        x_E210 = p->w12;
        x_E212 = p->w13;
        x_E214 = p->w14;
        x_E216 = p->w15;
        x_E218 = p->w16;
        x_u32_E1E0 = p->l22;
        x_E1F4 = p->w26;
        if (!p->b28)
            b_FD2A_6 = 0;
        else
            b_FD2A_6 = 1;
    } else
        x_E1F4 = c_crk_dif_max_er * 24;
}

void ee_store_rec_xe238(void) /* 430069: 0x57FB8 */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = x_E238;
    p[1] = x_E23A;
    p[2] = x_E23C;
    p[3] = x_E23E;
    p[4] = x_E240;
    p[5] = x_E202;
    p[6] = x_E204;
    p[7] = x_E206;
    p[8] = x_E208;
    p[9] = x_E20A;
    p[10] = x_E20C;
    p[11] = x_E20E;
    p[12] = x_E210;
    p[13] = x_E212;
    p[14] = x_E214;
    p[15] = x_E216;
    p[16] = x_E218;
    *(uint32 *)(p + 17) = x_u32_E1E0;
    p[19] = x_E1F4;
    if (b_FD2A_6)
        ((uint8 *)p)[40] = 1;
    else
        ((uint8 *)p)[40] = 0;
    ((uint8 *)p)[41] = 0;
    p[21] = crc16_far((const far_uint8 *)i_F9C0, 0x002A);
    ee_write_block(VSEL(0x0250, 0x023C), 0x002C, 1);
}

void ee_load_rec_v40830(void) /* 430069: 0x590F2 */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40830, 4, 1)) {
        v_40830 = *p;
        v_4082E = 0;
    } else {
        v_4082E = 0;
        v_40830 = 0x0100;
    }
    v_40826 = v_40830;
    vs_lim_kph = 0xFF;
}

void ee_store_rec_v40830(void) /* 430069: 0x59156 */
{
    uint16 *p;
    p = i_F9C0;
    p[0] = v_40830;
    EE_STORE(EE_REC_V40830, 4, 1);
}

void ee_load_ti_ad(void) /* 430069: 0x5B310 */
{
    struct cal5c *p;
    p = (struct cal5c *)i_F9C0;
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
    p = i_F9C0;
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
    p[5] = crc16_far((const far_uint8 *)i_F9C0, 10);
    ee_write_block(VSEL(0x02E6, 0x02D2), 12, 1);
}

void ee_load_dly_ad(void) /* 430069: 0x5B4F8; name inferred */
{
    struct ee_rec_v40d60 *p;
    p = (struct ee_rec_v40d60 *)i_F9C0;
    if (!ee_load_inhibit && EE_LOAD_CHK(EE_REC_V40D60, 14, p)) {
        if (p->v40cbe == -1)
            v_s16_40CBE = 0;
        else {
            v_s16_40CBE = p->v40cbe;
            if (v_s16_40CBE > c_t_dly_ad_max)
                v_s16_40CBE = c_t_dly_ad_max;
            else if (v_s16_40CBE < c_t_dly_ad_min)
                v_s16_40CBE = c_t_dly_ad_min;
        }
        if (p->v40d60 == EE_NO_VALUE)
            v_40D60 = 0;
        else
            v_40D60 = p->v40d60;
        if (p->m40cc8[0] == EE_NO_VALUE)
            BANK_B(0).m_40CC8 = EE_NO_VALUE;
        else
            BANK_B(0).m_40CC8 = p->m40cc8[0];
        if (p->m40cc8[1] == EE_NO_VALUE)
            BANK_B(1).m_40CC8 = EE_NO_VALUE;
        else
            BANK_B(1).m_40CC8 = p->m40cc8[1];
        if (p->v40e2c == -1)
            v_s16_40E2C = 0;
        else {
            v_s16_40E2C = p->v40e2c;
            if (v_s16_40E2C > c_t_dly_ad_max)
                v_s16_40E2C = c_t_dly_ad_max;
            else if (v_s16_40E2C < c_t_dly_ad_min)
                v_s16_40E2C = c_t_dly_ad_min;
        }
        if (p->v40ece == EE_NO_VALUE)
            v_40ECE = 0;
        else
            v_40ECE = p->v40ece;
    } else {
        v_s16_40CBE = 0;
        v_40D60 = 0;
        BANK_B(0).m_40CC8 = EE_NO_VALUE;
        v_s16_40E2C = 0;
        v_40ECE = 0;
        BANK_B(1).m_40CC8 = EE_NO_VALUE;
    }
}

void ee_load_rec_v40c65(void) /* 430069: 0x5B79C */
{
    uint16 *p;
    p = i_F9C0;
    if (!ee_load_inhibit && EE_LOAD(EE_REC_V40C65, 4, 1))
        v_40C65 = *(uint8 *)p;
    else
        v_40C65 = 0;
}

void ee_store_rec_v40c65(void) /* 430069: 0x5B7E8 */
{
    uint16 *p;
    p = i_F9C0;
    if (b_FD40_0) {
        tab_axis_x_u8_idx(0x0157, 0x001D, v_40451);
        v_40C65 = sub_u8_sat(v_40C65, tab_curve_u8_idx(VSEL(0x1E1F, 0x1D53), 0x001D));
    }
    *(uint8 *)p = v_40C65;
    ((uint8 *)p)[1] = 0;
    EE_STORE(EE_REC_V40C65, 4, 1);
}
