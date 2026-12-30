/* lambda.c - MS42 lambda control limits. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

struct lam_ch {
    uint16 w0;
    uint16 w2;
    uint16 w4;
    uint16 w6;
    uint16 w8;
    uint16 wA;
    uint16 wC;
    uint16 wE;
    uint16 w10;
    uint16 w12;
    uint16 w14;
    uint16 w16;
};

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 x);                   /* 0110C6: 0x608CA */
extern uint16 f_60AA4(uint16 map);                          /* 0110C6: 0x60AA4 */
extern sint16 f_601E8(sint16 a, sint16 b);                  /* 0110C6: 0x601E8 */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */
extern uint16 f_601AE(uint16 a, uint16 b);                  /* 0110C6: 0x601AE */

extern uint16 w_FD50;                   /* 0110C6: 0xFD50 */
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern sint16 w_E514;                   /* 0110C6: 0xE514 */

extern const uint16 c_48668;            /* 0110C6: 0x48668 */
extern const uint16 c_4866A;            /* 0110C6: 0x4866A */
extern const uint16 c_4866C;            /* 0110C6: 0x4866C */
extern const uint8 c_48A13[];           /* 0110C6: 0x48A13 */
extern const uint8 c_48A19[];           /* 0110C6: 0x48A19 */
extern const uint16 c_49CF6[];          /* 0110C6: 0x49CF6 */

/* Lambda control limits for one channel (counterpart of MS43 lam_ctl_limit). */
void f_3357C(struct lam_ch *p) /* 0110C6: 0x3357C */
{
    uint16 v;

    if (w_FD50 & 0x0008) {
        p->wE = c_48668;
        f_60882((uint16)c_48A13, v_C42E);
        f_608CA((uint16)c_48A19, v_FA45);
        p->wC = f_601E8(c_4866C + 0x8000, f_601E8(f_60AA4((uint16)c_49CF6), w_E514 + 0x8000)) + 0x8000;
    } else {
        v = p->w16 + 0x8000;
        if (v <= 0x5000) {
            if ((v = f_60220(c_48668, v)) < 0x8000)
                p->wE = 0x8000;
            else
                p->wE = v;
            p->wC = c_4866A;
        } else {
            v = -v;
            if ((v = f_601AE(c_4866A, v)) > 0x8000)
                p->wC = 0x8000;
            else
                p->wC = v;
            p->wE = c_48668;
        }
    }
}


struct lam_ctl_ch {
    uint8 pad00[6];
    uint16 w6;
    uint8 pad08[0x0A - 0x08];
    uint16 wA;
    uint8 pad0C[0x14 - 0x0C];
    uint16 w14;
#if SW_GEN >= 0x0110AB
    uint8 pad16[0xBD - 0x16];
    uint8 bBD;
    uint8 padBE[0xD0 - 0xBE];
    uint8 bD0;
    uint8 bD1;
    uint8 padD2[0xDA - 0xD2];
    uint8 bDA;
#else
    uint8 pad16[0xB2 - 0x16];
    uint8 bBD;
    uint8 padBE[0xC4 - 0xB3];
    uint8 bD0;
    uint8 bD1;
    uint8 padD2[0xCB - 0xC6];
    uint8 bDA;
#endif
};

extern bit b_FD36_0, b_FD36_2, b_FD36_4, b_FD36_5, b_FD36_8, b_FD36_9;
#if SW_GEN >= 0x0110C6
#define LAM_CH_ACTIVE b_FD36_9
#else
#define LAM_CH_ACTIVE b_FD36_5
#endif
extern bit b_FD38_0, b_FD38_4, b_FD38_5;
extern bit b_FD4A_6, b_FD4C_10;
extern bit b_FD0A_11, b_FD0A_12, b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2;
extern bit b_FD84_13, b_FD84_14;
extern uint16 w_FA00;                   /* 0110C6: 0xFA00 */
extern uint16 fuel_adapt_ratio_scale(uint16 *p);            /* 0110C6: 0x3174E */
extern void fuel_lam_trim_ramp_neutral(uint16 *p, uint16 k); /* 0110C6: 0x33836 */
extern void f_3357C(struct lam_ch *p);                      /* 0110C6: 0x3357C */

/* Lambda channel control step (counterpart of MS43 fuel_lam_ch_ctrl_step). */
uint16 f_31398(struct lam_ctl_ch *p) /* 0110C6: 0x31398 */
{
    uint8 r;
    if (!b_FD36_0) {
        p->bBD = p->bDA = p->bD1;
        b_FD36_8 = 0;
        b_FD38_0 = 1;
    }
    r = 0;
    if (LAM_CH_ACTIVE)
        r = 1;
#if SW_GEN < 0x0110C6
    else if (b_FD36_9)
        fuel_lam_trim_ramp_neutral(&p->w6, p->wA);
#endif
    if (r == 1) {
        if (b_FD4A_6)
            b_FD4A_6 = 0;
#if SW_GEN >= 0x0110AB
        if (b_FD4C_10) {
            if (!b_FD0A_12 && (b_FD0C_0 || b_FD0C_1 || b_FD0C_2)) {
                b_FD38_4 = 1;
                b_FD38_5 = 1;
                if (b_FD0C_0) {
                    w_FA00 = 0;
                    if (b_FD0C_1)
                        b_FD0C_1 = 0;
                }
            }
        } else {
            if (!b_FD0A_11 && (b_FD0A_13 || b_FD0A_14 || b_FD0A_15)) {
                b_FD38_4 = 1;
                b_FD38_5 = 1;
                if (b_FD0A_13) {
                    w_FA00 = 0;
                    if (b_FD0A_14)
                        b_FD0A_14 = 0;
                }
            }
        }
#endif
        if (b_FD36_2) {
            if (p->bD0 != p->bD1 || (b_FD4C_10 && !b_FD84_14) || (!b_FD4C_10 && !b_FD84_13)) {
                b_FD36_4 = 0;
                b_FD36_2 = 0;
                p->w14 = fuel_adapt_ratio_scale((uint16 *)p);
                if (!LAM_CH_ACTIVE)
                    goto done;
                goto tail;
            } else {
                r = 0;
                if (b_FD36_4)
                    fuel_lam_trim_ramp_neutral(&p->w6, p->wA);
            }
        } else {
            p->w14 = fuel_adapt_ratio_scale((uint16 *)p);
            if (LAM_CH_ACTIVE)
                f_3357C((struct lam_ch *)p);
        }
    }
    goto done;
tail:
    f_3357C((struct lam_ch *)p);
done:
    if (r == 1) {
        b_FD36_0 = 1;
        if (b_FD4C_10)
            b_FD0A_12 = 1;
        else
            b_FD0A_11 = 1;
    } else
        b_FD36_0 = 0;
    return r;
}

struct cat_osc {
    uint8 pad00[0x32];
    uint16 w32;
    uint16 w34;
#if SW_GEN >= 0x0110AB
    uint8 pad36[0x96 - 0x36];
    uint16 w96;
    uint16 w98;
    uint16 w9A;
    uint16 w9C;
    uint8 pad9E[0xA0 - 0x9E];
    uint16 wA0;
    uint16 wA2;
    uint8 padA4[0xAC - 0xA4];
    uint16 wAC;
    uint8 bAE;
    uint8 bAF;
    uint8 bB0;
    uint8 bB1;
#else
    uint8 pad36[0x92 - 0x36];
    uint16 w96;
    uint16 w98;
    uint16 w9A;
    uint16 w9C;
    uint8 pad9A[0x9C - 0x9A];
    uint16 wA0;
    uint16 wA2;
    uint8 padA0[0xA6 - 0xA0];
    uint8 bAE;
    uint8 bAF;
    uint8 bB0;
    uint8 bB1;
#endif
};

extern struct cat_osc *p_E50E;          /* 0110C6: 0xE50E */
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern bit b_FD38_11, b_FD42_0;
extern const uint8 c_4825A;             /* 0110C6: 0x4825A */
extern const uint8 c_4825B;             /* 0110C6: 0x4825B */
extern const uint8 c_48259;             /* 0110C6: 0x48259 */
extern const uint8 c_48FEB[];            /* 0110C6: 0x48FEB */
extern const uint8 c_48FF2[];            /* 0110C6: 0x48FF2 */
extern const uint8 c_4CBE2[];            /* 0110C6: 0x4CBE2 */
extern const uint8 c_4CC2A[];            /* 0110C6: 0x4CC2A */
extern const uint8 c_49350[];            /* 0110C6: 0x49350 */
extern const uint8 c_4DAF0[];            /* 0110C6: 0x4DAF0 */
extern uint16 add_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern uint16 div_u32_u16_sat(uint32 a, uint16 b);          /* 0110C6: 0x603C4 */
extern uint8 f_60266(uint8 a, uint8 b);                     /* 0110C6: 0x60266 */
extern void f_60B40(uint16 a, uint8 b);                     /* 0110C6: 0x60B40 */
extern void f_60B66(uint16 a, uint8 b);                     /* 0110C6: 0x60B66 */
extern uint16 f_60C10(uint16 map);                          /* 0110C6: 0x60C10 */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);         /* 0110C6: 0x6034A */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */

#if SW_GEN < 0x0110C6
extern uint8 f_60BF6(uint16 map);                           /* 0110C6: 0x60BF6 */
#endif
/* Catalyst oxygen oscillation threshold calculation
 * (counterpart of MS43 lam_cat_osc_thresh_calc). */
void f_1629C(void) /* 0110C6: 0x1629C */
{
#if SW_GEN >= 0x0110C6
    uint16 m;
#else
    uint8 m;
#endif
    struct cat_osc *p;

    p = p_E50E;
#if SW_GEN < 0x0110C6
    if (p->bAE != 0) {
        if (p->w32 != 0 || p->w34 != 0)
            p->bAF = p->w96 / add_u16_sat(p->w32, p->w34);
        else
            p->bAF = 0xFF;
    }
#endif
    p->bB0 = p->bAE;
    if (p->w32 != 0 || p->w34 != 0) {
#if SW_GEN >= 0x0110C6
        p->bAE = div_u32_u16_sat((uint32)p->w98, add_u16_sat(p->w32, p->w34));
#else
        p->bAE = p->w98 / add_u16_sat(p->w32, p->w34);
#endif
    } else {
        p->bAE = 0xFF;
    }
    if (b_FD38_11 && p->bAE < c_4825A && p->bAE > c_4825B &&
        f_60266(p->bAE, p->bB0) < c_48259) {
        f_60B40((uint16)c_48FEB, v_C42E);
        f_60B66((uint16)c_48FF2, v_FA45);
#if SW_GEN >= 0x0110C6
        if (b_FD42_0)
            m = f_60C10((uint16)c_4CBE2);
        else
            m = f_60C10((uint16)c_4CC2A);
        f_60916((uint16)c_49350, p->wAC);
        p->wA2 = div_frac_u16_sat(p->w96, m);
        p->wA2 = div_u32_u16_sat((uint32)p->wA2, f_609A4((uint16)c_4DAF0));
        if (p->wA2 > 0x0200)
            p->wA2 = 0x0200;
#elif SW_GEN >= 0x0110AB
        if (b_FD42_0)
            m = f_60BF6((uint16)c_4CBE2);
        else
            m = f_60BF6((uint16)c_4CC2A);
        f_60916((uint16)c_49350, p->wAC);
        p->wA2 = div_frac_u16_sat(p->bAF, (uint16)((sint16)f_609A4((uint16)c_4DAF0) * (sint16)m)) >> 1;
#else
        if (b_FD42_0)
            m = f_60BF6((uint16)c_4CBE2);
        else
            m = f_60BF6((uint16)c_4CC2A);
        p->wA2 = div_frac_u16_sat(p->bAF, (uint16)m << 8);
#endif
        if (p->bB0 > 0)
            p->w9C++;
        p->w9A = add_u16_sat(p->w9A, p->wA2);
        if (p->w9C != 0)
            p->wA0 = p->w9A / p->w9C;
        else
            p->wA0 = 0xFF;
    }
    p->w96 = 0;
    p->w98 = 0;
#if SW_GEN >= 0x0110AB
    *(uint32 *)((uint8 *)p + 0xAA) = 0;
#endif
    b_FD38_11 = 0;
    p->bB1 = 0;
}

/* Lambda adaptation limit diagnosis (counterpart of MS43 lam_adapt_limit_diag). */
extern bit b_FD36_3, b_FD80_13, b_FD4C_10, b_FD88_10, b_FD88_1, b_FD26_0, b_FD82_6;
extern bit b_FD50_6, b_FD50_3, b_FD50_5, b_FD50_1, b_FD50_4, b_FD50_0;
extern bit b_FD38_2, b_FD4C_8, b_FD1C_6;
extern void f_3CDB4(uint8 k);                               /* 0110C6: 0x3CDB4 */
extern void fmon_report(struct fmon *o, const uint8 *t);    /* 0110C6: 0x24722 */
extern void flt_env_box_update(uint8 *p);                   /* 0110C6: 0x1FBAC */
extern sint16 add_s16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60148 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint8 v_E227;                    /* 0110C6: 0xE227 */
extern uint16 w_E512;                   /* 0110C6: 0xE512 */
extern uint16 w_F9FA;                   /* 0110C6: 0xF9FA */
extern uint16 w_F9FC;                   /* 0110C6: 0xF9FC */
extern const uint8 c_48232;             /* 0110C6: 0x48232 */
extern const uint16 c_48676;            /* 0110C6: 0x48676 */
extern const uint8 c_48296;             /* 0110C6: 0x48296 */
extern const uint8 c_48295;             /* 0110C6: 0x48295 */
extern const uint16 c_48654;            /* 0110C6: 0x48654 */
extern const uint16 c_48656;            /* 0110C6: 0x48656 */
extern const uint16 c_4874C;            /* 0110C6: 0x4874C */
extern const uint16 c_4874E;            /* 0110C6: 0x4874E */
extern const uint16 c_48750;            /* 0110C6: 0x48750 */
#if SW_GEN >= 0x0110C6
#define LAM_ADAPT_FLT_B2    0x2A
#define LAM_ADAPT_FLT_B1    0x21
extern const uint8 fl_52438[];          /* 0110C6: 0x52438 */
extern const uint8 fl_523A8[];          /* 0110C6: 0x523A8 */
#define LAM_ADAPT_DEF_B2    fl_52438
#define LAM_ADAPT_DEF_B1    fl_523A8
#elif SW_GEN >= 0x0110AB
#define LAM_ADAPT_FLT_B2    0x29
#define LAM_ADAPT_FLT_B1    0x20
extern const uint8 fl_52428[];          /* 0110AD: 0x52428 */
extern const uint8 fl_52398[];          /* 0110AD: 0x52398 */
#define LAM_ADAPT_DEF_B2    fl_52428
#define LAM_ADAPT_DEF_B1    fl_52398
extern bit b_FD4C_5, b_FD8E_11, b_FD8E_15, b_FD8E_14, b_FD8E_13, b_FD84_3;
extern uint16 w_E1D8;                   /* 0110AD: 0xE1D8 */
#else
#define LAM_ADAPT_FLT_B2    0x2B
#define LAM_ADAPT_FLT_B1    0x21
extern const uint8 fl25_52404[];
extern const uint8 fl25_52364[];
#define LAM_ADAPT_DEF_B2    fl25_52404
#define LAM_ADAPT_DEF_B1    fl25_52364
extern bit b_FD4C_5, b_FD8E_11, b_FD8E_15, b_FD8E_14, b_FD8E_13, b_FD84_3;
extern void f25_36D28(uint8 k);
#endif

void f_33B82(uint16 *p) /* 0110C6: 0x33B82 */
{
    uint16 t;

    if (b_FD36_3 && b_FD80_13) {
        if (b_FD4C_10) {
#if SW_GEN >= 0x0110AB
            f_3CDB4(LAM_ADAPT_FLT_B2);
#else
            FMON(LAM_ADAPT_FLT_B2).st |= FMON_ST_TESTED;
#endif
            if (b_FD88_10) {
                FLT_REPORT(LAM_ADAPT_FLT_B2, LAM_ADAPT_DEF_B2, b_FD88_10)
            }
        } else {
#if SW_GEN >= 0x0110AB
            f_3CDB4(LAM_ADAPT_FLT_B1);
#else
            FMON(LAM_ADAPT_FLT_B1).st |= FMON_ST_TESTED;
#endif
            if (b_FD88_1) {
                FLT_REPORT(LAM_ADAPT_FLT_B1, LAM_ADAPT_DEF_B1, b_FD88_1)
            }
        }
    }
#if SW_GEN < 0x0110C6 && SW_GEN >= 0x0110AB
    if (w_E1D8 > 0)
        w_E1D8--;
#endif
    if (
#if SW_GEN < 0x0110C6 && SW_GEN >= 0x0110AB
        !b_FD4C_5 && !b_FD8E_11 && !b_FD8E_15 &&
        ((b_FD4C_10 && !b_FD8E_14) || (!b_FD4C_10 && !b_FD8E_13)) && !b_FD84_3 &&
#elif SW_GEN < 0x0110AB
        !b_FD4C_5 && !b_FD8E_11 && !b_FD84_3 && !b_FD8E_15 &&
        ((b_FD4C_10 && !b_FD8E_14) || (!b_FD4C_10 && !b_FD8E_13)) &&
#endif
        !b_FD50_6 && !b_FD50_3 && !b_FD50_5 && !b_FD50_1 && !b_FD50_4
        && (b_FD50_0 || (v_E227 > c_48232 && w_E512 > c_48676))
#if SW_GEN < 0x0110C6 && SW_GEN >= 0x0110AB
        && w_E1D8 == 0
#endif
        ) {
        b_FD38_2 = 1;
        t = add_s16_sat(p[3] + 0x8000, p[0xB] + 0x8000);
        if (v_C42E > c_48296 && v_FA45 > c_48295)
            t = add_s16_sat(t, p[0xA]);
        t += 0x8000;
        if (t > c_48654 || t < c_48656) {
            if (!b_FD4C_10 && w_F9FA == 0)
                w_F9FA = c_4874C;
            else if (b_FD4C_10 && w_F9FC == 0)
                w_F9FC = c_4874C;
            if (t > c_48654) {
                p[0x33]++;
                fmon_fault_type = 1;
            } else {
                p[0x34]++;
                fmon_fault_type = 2;
            }
            if (!b_FD4C_8)
                flt_env_box_update(v_u8_arr_E1D4);
            if (p[0x33] > c_4874E || p[0x34] > c_48750) {
                b_FD4C_8 = 1;
                if (b_FD4C_10) {
                    FLT_REPORT(LAM_ADAPT_FLT_B2, LAM_ADAPT_DEF_B2, b_FD88_10)
#if SW_GEN >= 0x0110C6
                    if (b_FD1C_6)
                        FMON(LAM_ADAPT_FLT_B2).flags |= 8;
                    else
                        FMON(LAM_ADAPT_FLT_B2).flags &= ~8;
#endif
#if SW_GEN >= 0x0110AB
                    fmem_entry_env_capture(LAM_ADAPT_FLT_B2);
#else
                    f25_36D28(LAM_ADAPT_FLT_B2);
#endif
                } else {
                    FLT_REPORT(LAM_ADAPT_FLT_B1, LAM_ADAPT_DEF_B1, b_FD88_1)
#if SW_GEN >= 0x0110C6
                    if (b_FD1C_6)
                        FMON(LAM_ADAPT_FLT_B1).flags |= 8;
                    else
                        FMON(LAM_ADAPT_FLT_B1).flags &= ~8;
#endif
#if SW_GEN >= 0x0110AB
                    fmem_entry_env_capture(LAM_ADAPT_FLT_B1);
#else
                    f25_36D28(LAM_ADAPT_FLT_B1);
#endif
                }
            } else
                fmon_fault_type = 0;
        }
    } else
        b_FD38_2 = 0;
}


extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */
extern void lam_ramp_step_clamped(uint16 a, uint8 b, uint16 *p); /* 0110C6: 0x3371A */
extern bit b_FD36_10, b_FD36_11, b_FD36_15, b_FD0A_8;
extern uint8 v_C1BD;                    /* 0110C6: 0xC1BD */
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern const uint8 c_491E6[];           /* 0110C6: 0x491E6 */
extern const uint8 c_489B1[];           /* 0110C6: 0x489B1 */
extern const uint8 c_4D3E1[];           /* 0110C6: 0x4D3E1 */
extern const uint8 c_4D421[];           /* 0110C6: 0x4D421 */
extern const uint8 c_4D461[];           /* 0110C6: 0x4D461 */
extern const uint8 c_4829C;             /* 0110C6: 0x4829C */
extern const uint8 c_4829D;             /* 0110C6: 0x4829D */
extern const uint8 c_4829E;             /* 0110C6: 0x4829E */

#if SW_GEN >= 0x0110AB
#define LAM_P_JUMP_OFF 0xD1
#else
#define LAM_P_JUMP_OFF 0xC5
#endif

void f_33404(uint16 *p) /* 0110C6: 0x33404 */
{
    uint16 t;
    f_60916((uint16)c_491E6, w_FA22);
    f_608CA((uint16)c_489B1, v_FA45);
    if (b_FD36_10) {
        if (b_FD36_11) {
            b_FD36_15 = 0;
            if (b_FD0A_8)
                t = (uint16)f_60A0C((uint16)c_4D3E1) * c_4829D;
            else
                t = (uint16)f_60A0C((uint16)c_4D3E1) * c_4829C;
            if (b_FD4C_1 && v_C1BD < 0xFF)
                t = mulfrac_u16(t, (uint16)v_C1BD << 8);
            p[5] = t;
            lam_ramp_step_clamped(t, 1, p);
        } else {
            b_FD36_15 = 1;
            ((uint8 *)p)[LAM_P_JUMP_OFF]++;
            t = (uint16)f_60A0C((uint16)c_4D421) * c_4829E;
            if (b_FD4C_1 && v_C1BD < 0xFF)
                t = mulfrac_u16(t, (uint16)v_C1BD << 8);
            lam_ramp_step_clamped(t, 1, p);
            b_FD36_11 = 1;
        }
    } else if (!b_FD36_11) {
        b_FD36_15 = 0;
        if (b_FD0A_8)
            t = (uint16)f_60A0C((uint16)c_4D3E1) * c_4829D;
        else
            t = (uint16)f_60A0C((uint16)c_4D3E1) * c_4829C;
        if (b_FD4C_1 && v_C1BD < 0xFF)
            t = mulfrac_u16(t, (uint16)v_C1BD << 8);
        p[5] = t;
        lam_ramp_step_clamped(t, 0, p);
    } else {
        b_FD36_15 = 1;
        ((uint8 *)p)[LAM_P_JUMP_OFF]++;
        t = (uint16)f_60A0C((uint16)c_4D461) * c_4829E;
        if (b_FD4C_1 && v_C1BD < 0xFF)
            t = mulfrac_u16(t, (uint16)v_C1BD << 8);
        lam_ramp_step_clamped(t, 0, p);
        b_FD36_11 = 0;
    }
}

extern const uint8 c_482A0;             /* 0110C6: 0x482A0 */
extern const uint8 c_482A1;             /* 0110C6: 0x482A1 */
extern const uint8 c_482A3;             /* 0110C6: 0x482A3 */
extern const uint8 c_482A4;             /* 0110C6: 0x482A4 */

void f_332C8(uint16 *p) /* 0110C6: 0x332C8 */
{
    uint16 t;
    if (b_FD36_10) {
        if (b_FD36_11) {
            b_FD36_15 = 0;
            if (b_FD0A_8)
                t = (uint16)c_482A0 * c_4829D;
            else
                t = (uint16)c_482A0 * c_4829C;
            if (b_FD4C_1 && v_C1BD < 0xFF)
                t = mulfrac_u16(t, (uint16)v_C1BD << 8);
            p[5] = t;
            lam_ramp_step_clamped(t, 1, p);
        } else {
            b_FD36_15 = 1;
            ((uint8 *)p)[LAM_P_JUMP_OFF]++;
            t = (uint16)c_482A1 * c_4829E;
            if (b_FD4C_1 && v_C1BD < 0xFF)
                t = mulfrac_u16(t, (uint16)v_C1BD << 8);
            lam_ramp_step_clamped(t, 1, p);
            b_FD36_11 = 1;
        }
    } else if (!b_FD36_11) {
        b_FD36_15 = 0;
        if (b_FD0A_8)
            t = (uint16)c_482A3 * c_4829D;
        else
            t = (uint16)c_482A3 * c_4829C;
        if (b_FD4C_1 && v_C1BD < 0xFF)
            t = mulfrac_u16(t, (uint16)v_C1BD << 8);
        p[5] = t;
        lam_ramp_step_clamped(t, 0, p);
    } else {
        b_FD36_15 = 1;
        ((uint8 *)p)[LAM_P_JUMP_OFF]++;
        t = (uint16)c_482A4 * c_4829E;
        if (b_FD4C_1 && v_C1BD < 0xFF)
            t = mulfrac_u16(t, (uint16)v_C1BD << 8);
        lam_ramp_step_clamped(t, 0, p);
        b_FD36_11 = 0;
    }
}

#if SW_GEN >= 0x0110AB
struct o2_bank {
    uint8 pad00[2];
    uint16 w2;
    uint16 w4;
    uint8 pad06[0x28 - 0x06];
    uint16 w28;
    uint8 pad2A[0x7C - 0x2A];
    sint16 w7C;
    uint8 pad7E[2];
    sint16 w80;
    uint8 pad82[0xEA - 0x82];
};
extern struct o2_bank o2_bank_arr[];    /* 0110C6: 0xE33A */
extern uint8 eol_test_mode;             /* 0110C6: 0xE516 */
extern uint16 w_FD36;                   /* 0110C6: 0xFD36 */
extern uint16 w_FD38;                   /* 0110C6: 0xFD38 */
extern volatile uint16 w_FA44;                   /* 0110C6: 0xFA44 */
extern bit b_FD42_3, b_FD38_8, b_FD38_9;
extern uint16 f_609D8(uint16 curve);    /* 0110C6: 0x609D8 */
extern const uint8 c_48A6B[];           /* 0110C6: 0x48A6B */
extern const uint8 c_4A694[];           /* 0110C6: 0x4A694 */
extern const uint8 c_4A688[];           /* 0110C6: 0x4A688 */
extern const uint16 c_4863E;            /* 0110C6: 0x4863E */
extern const sint16 c_480E8;            /* 0110C6: 0x480E8 */
extern const sint16 c_480E6;            /* 0110C6: 0x480E6 */

void f_30E66(void) /* 0110C6: 0x30E66 */
{
    uint8 i;
    struct o2_bank *p;
    if (b_FD42_3) {
        for (i = 1, b_FD0A_8 = 0; i <= eol_test_mode; i++, b_FD0A_8 = 1) {
            if (b_FD0A_8) {
                p = o2_bank_arr + 1;
                w_FD36 = p->w2;
                w_FD38 = p->w4;
            } else {
                p = o2_bank_arr;
                w_FD36 = p->w2;
                w_FD38 = p->w4;
            }
            if (b_FD38_8 && b_FD38_9) {
                f_60882((uint16)c_48A6B, v_C42E);
                if (f_609D8((uint16)c_4A694) <= w_FA44 && f_609D8((uint16)c_4A688) >= w_FA44) {
                    p->w28 |= 0x2000;
                    p->w80 = clamp_s16(add_s16_sat(p->w80, mulfrac_s16(f_601E8(p->w7C, p->w80), c_4863E)),
                                       c_480E8, c_480E6);
                } else
                    p->w28 &= ~0x2000;
            } else
                p->w28 &= ~0x2000;
            p->w2 = w_FD36;
            p->w4 = w_FD38;
        }
    }
}
#endif

/* f_338D2: upstream O2 sensor stuck diagnosis for one bank record
 * (counterpart of MS43 lam_up_o2_stuck_diag). */
struct lam_stuck_rec {
    uint16 dly_w;               /* +0x00 */
    uint8 pad02[4];
    uint16 val;                 /* +0x06 */
    uint8 pad08[4];
    uint16 lo;                  /* +0x0C */
    uint16 hi;                  /* +0x0E */
    uint8 pad10[0x14];
    union w16b w24, w26;        /* +0x24, +0x26 */
#if SW_GEN >= 0x0110AB
    uint8 pad28[0xB9 - 0x28];
    uint8 bB9, bBA, padBB, dly, bBD;
    uint8 padBE[0xC7 - 0xBE];
    uint8 fl;                   /* +0xC7 */
    uint8 padC8[0xD0 - 0xC8];
    uint8 c4, c5, padD2, c7;    /* +0xD0.. */
    uint8 padD4[6];
    uint8 ce;                   /* +0xDA */
#else
    uint8 pad28[0xAE - 0x28];
    uint8 bB9, bBA, padB0, dly, bBD;
    uint8 padB3[0xBC - 0xB3];
    uint8 fl;                   /* +0xBC */
    uint8 padBD[0xC4 - 0xBD];
    uint8 c4, c5, padC6, c7;    /* +0xC4.. */
    uint8 padC8[3];
    uint8 ce;                   /* +0xCB */
#endif
};

extern bit b_FD38_12, b_FD38_15, b_FD36_1, b_FD36_7, b_FD38_3;
extern const uint8 c_48415, c_48416, c_48412;
extern const uint8 c_4829F;
extern const uint16 c_48670;
extern const uint8 c_481EE;
extern const uint8 fl_52278[], fl_52268[];
extern uint16 w_E252;                    /* 0110C6: 0xE252 */
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */

#if SW_GEN >= 0x0110C6
#define LAM_STUCK_B1 14
#define LAM_STUCK_B2 13
#define LAM_DEF_B1 fl_52278
#define LAM_DEF_B2 fl_52268
#define LAM_STUCK_FL8(n) if (b_FD1C_6) FMON(n).flags |= 8; else FMON(n).flags &= ~8;
#define LAM_STUCK_MARK(n) f_3CDB4(n)
#elif SW_GEN >= 0x0110AB
#define LAM_STUCK_B1 13
#define LAM_STUCK_B2 12
#define LAM_DEF_B1 ((const uint8 *)0x6268)
#define LAM_DEF_B2 ((const uint8 *)0x6258)
#define LAM_STUCK_FL8(n)
#define LAM_STUCK_MARK(n) f_3CDB4(n)
#else
#define LAM_STUCK_B1 13
#define LAM_STUCK_B2 12
#define LAM_DEF_B1 ((const uint8 *)0x6224)
#define LAM_DEF_B2 ((const uint8 *)0x6214)
#define LAM_STUCK_FL8(n)
#define LAM_STUCK_MARK(n) (FMON(n).st |= 0x20)
#endif
#if SW_GEN >= 0x0110AB
#define LAM_STUCK_CAP(n) fmem_entry_env_capture(n)
#else
#define LAM_STUCK_CAP(n) f25_36D28(n)
#endif
#define LAM_STUCK_FLT(n, def, flag) \
    FLT_REPORT4(n, def, c_481EE, c_481EE, flag) \
    LAM_STUCK_FL8(n) \
    b_FD36_7 = 0; \
    b_FD4C_8 = 1; \
    if (b_FD36_3 && b_FD80_13) \
        LAM_STUCK_MARK(n); \
    LAM_STUCK_CAP(n);
#define LAM_STUCK_CHG(n, def, flag) \
    if (flag) { \
        FLT_REPORT4(n, def, 1, c_481EE, flag) \
    } else { \
        b_FD36_7 = 0; \
        p->fl &= ~1; \
        if (b_FD36_3 && b_FD80_13) \
            LAM_STUCK_MARK(n); \
    }

void f_338D2(struct lam_stuck_rec *p) /* 0110C6: 0x338D2 */
{
    b_FD38_12 = 0;
    b_FD38_15 = 0;
    if (p->val >= p->hi)
        b_FD38_12 = 1;
    else if (p->val <= p->lo)
        b_FD38_15 = 1;
    if (b_FD38_12 || b_FD38_15) {
        if (b_FD36_1) {
            if (p->dly > 0)
                p->dly--;
            else
                b_FD36_7 = 1;
            if (p->dly_w > 0) {
                if (w_E252 == 0)
                    *(uint16 *)p -= 1;
                if (!b_FD4C_8)
                    flt_env_box_update(v_u8_arr_E1D4);
            } else {
                b_FD36_2 = 1;
                b_FD36_4 = 1;
                b_FD38_3 = 0;
                p->w24.w = (uint16)c_48415 << 8;
                p->w26.w = (uint16)c_48416 << 8;
                p->bB9 = add_u8_sat(p->w26.b.hi, c_48412);
                p->bBA = sub_u8_sat(p->w24.b.hi, c_48412);
                p->c7 = p->bBD = p->c4 = p->ce = p->c5;
                b_FD36_8 = 0;
                if (b_FD38_12)
                    fmon_fault_type = 1;
                else
                    fmon_fault_type = 2;
                if (b_FD4C_10) {
                    LAM_STUCK_FLT(LAM_STUCK_B1, LAM_DEF_B1, b_FD84_14)
                } else {
                    LAM_STUCK_FLT(LAM_STUCK_B2, LAM_DEF_B2, b_FD84_13)
                }
            }
        } else {
            b_FD36_1 = 1;
            p->fl |= 1;
            p->dly = c_4829F;
            p->dly_w = c_48670;
        }
    } else {
        b_FD36_1 = 0;
        if ((uint8)(p->c5 != p->c7 ? 1 : 0)) {
            p->c7 = p->c5;
            if (b_FD4C_10) {
                LAM_STUCK_CHG(LAM_STUCK_B1, LAM_DEF_B1, b_FD84_14)
            } else {
                LAM_STUCK_CHG(LAM_STUCK_B2, LAM_DEF_B2, b_FD84_13)
            }
        }
        if (v_E1D6 && !b_FD4C_8)
            flt_env_box_update(v_u8_arr_E1D4);
    }
}

extern uint16 lam_limit(uint16 old_err, uint16 err); /* 0110C6: 0x3171C */
extern uint16 w_E340;                   /* 0110C6: 0xE340 */
extern uint16 w_E342;                   /* 0110C6: 0xE342 */
extern uint16 w_E356;                   /* 0110C6: 0xE356 */
extern uint16 w_E358;                   /* 0110C6: 0xE358 */
extern uint16 w_E42A;                   /* 0110C6: 0xE42A */
extern uint16 w_E42C;                   /* 0110C6: 0xE42C */
extern uint16 w_E440;                   /* 0110C6: 0xE440 */
extern uint16 w_E442;                   /* 0110C6: 0xE442 */
extern bit b_FD04_10, b_FD04_12;

/* Limit the lambda integrator values of both banks to the given bound
 * (counterpart of MS43 lam_ti_update). */
void f_172B8(uint16 k) /* 0110C6: 0x172B8 */
{
    w_E340 = lam_limit(w_E340, k);
    w_E342 = lam_limit(w_E342, k);
    w_E358 = lam_limit(w_E358, k);
    w_E356 = lam_limit(w_E356, k);
    if (b_FD04_10 || b_FD04_12) {
        w_E42A = lam_limit(w_E42A, k);
        w_E42C = lam_limit(w_E42C, k);
        w_E442 = lam_limit(w_E442, k);
        w_E440 = lam_limit(w_E440, k);
    }
}

extern sint16 add_s16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60148 */
extern uint16 f_60834(uint16 a, uint16 b);                  /* 0110C6: 0x60834 */
extern uint16 cp_lam_adapt_err;         /* 0110C6: 0xE514 */
extern uint16 lam_mv_dif_cp;            /* 0110C6: 0xE510 */
extern uint16 lam_cp;                   /* 0110C6: 0xE23C */
extern uint16 lam_cp_latched;           /* 0110C6: 0xE23E */
extern uint16 cppwm_clc;                /* 0110C6: 0xE248 */
extern uint16 cppwm_clc_latched;        /* 0110C6: 0xE24A */
extern const uint16 c_lam_mv_dif_max_cp_1; /* 0110C6: 0x480EA */

/* Add a purge lambda difference to the canister purge lambda adaptation
 * error, clamp it, and latch the purge lambda and PWM values
 * (counterpart of MS43 lam_mv_dif_cp_calc). */
void f_1724E(sint16 d) /* 0110C6: 0x1724E */
{
    sint16 t;
    t = add_s16_sat(cp_lam_adapt_err + OFS16_ZERO, d);
    if (t < 0) {
        if (t < 0xB000)
            t = 0xB000;
    } else if (t > 0x5000)
        t = 0x5000;
    cp_lam_adapt_err = f_60834(t, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
    lam_mv_dif_cp = f_60834(t, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
    lam_cp_latched = lam_cp;
    cppwm_clc_latched = cppwm_clc;
}

extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */
extern uint8 add_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x6019E */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x601F8 */
extern bit b_FD36_5, b_FD36_3;
extern uint16 w_FD36;
extern uint8 v_C1C0;
extern const uint8 c_48411, c_4841B, c_4841F, c_48412;

struct lam_bank {
    uint8 pad00[0x24];
    uint16 w24;
    uint16 w26;
};

#if SW_GEN >= 0x0110C6
#define LAM_CRLC_SH 6
#else
#define LAM_CRLC_SH 8
#endif
#if SW_GEN >= 0x0110AB
#define LB_VLS_UP   0xB7
#define LB_TOL_UP   0xB9
#define LB_BOL_UP   0xBA
#else
#define LB_VLS_UP   0xAC
#define LB_TOL_UP   0xAE
#define LB_BOL_UP   0xAF
#endif

#define LB(p, o) (((uint8 *)(p))[o])

/* Upstream oxygen sensor readiness and switching threshold adaptation for one bank
 * (counterpart of MS43 lam_up_o2_ready_env). */
uint16 f_32802(struct lam_bank *p) /* 0110C6: 0x32802 */
{
    uint8 ret = 0;
    uint8 x = LB(p, LB_VLS_UP);

    if (!b_FD36_5 && v_C1C0 == 5 && (x > c_48411 || x < c_4841B))
        w_FD36 |= 0x0220;
    if (b_FD36_5 && (x < LB(p, LB_TOL_UP) || x > LB(p, LB_BOL_UP)) && b_FD36_3) {
        if (x < LB(p, LB_TOL_UP)) {
            p->w26 = f_6075C(p->w26, (uint16)x << 8, (uint16)c_4841F << LAM_CRLC_SH);
            LB(p, LB_TOL_UP) = add_u8_sat(LB(p, 0x27), c_48412);
        } else {
            p->w24 = f_6075C(p->w24, (uint16)x << 8, (uint16)c_4841F << LAM_CRLC_SH);
            LB(p, LB_BOL_UP) = sub_u8_sat(LB(p, 0x25), c_48412);
        }
        if (LB(p, LB_TOL_UP) >= LB(p, LB_BOL_UP)) {
            LB(p, LB_BOL_UP) = ((uint16)LB(p, 0x25) + (uint16)LB(p, 0x27)) >> 1;
            LB(p, LB_TOL_UP) = LB(p, LB_BOL_UP);
        }
        ret = 1;
    }
    return ret;
}

extern bit b_FD42_3;
extern uint8 eol_test_mode;             /* 0110C6: 0xE516 */
struct lam_bank_ctl {
    uint8 pad00[2];
    uint16 w2;
    uint16 w4;
    uint16 w6;
    uint8 pad08[0x16 - 0x08];
    uint16 w16;
    uint16 w18;
    uint16 w1A;
    uint8 pad1C[0x72 - 0x1C];
    uint16 w72;
    uint16 w74;
    uint16 w76;
    sint16 w78;
    uint8 pad7A[2];
    sint16 w7C;
    sint16 w7E;
    sint16 w80;
    sint16 w82;
    uint8 pad84[0x92 - 0x84];
    uint16 w92;
    uint16 w94;
#if SW_GEN >= 0x0110AB
    uint8 pad96[0xB7 - 0x96];
#else
    uint8 pad96[0xAC - 0x96];
#endif
    uint8 bB7;
    uint8 padB8[3];
    uint8 bBB;
    uint8 padBC[4];
    uint8 bC0;
#if SW_GEN >= 0x0110AB
    uint8 padC1[0xD0 - 0xC1];
#else
    uint8 padC1[0xC4 - 0xB6];
#endif
    uint8 bD0;
    uint8 bD1;
#if SW_GEN >= 0x0110AB
    uint8 padD2[0xEA - 0xD2];
#else
    uint8 padD2[0xD2 - 0xC6];
#endif
};
extern struct lam_bank_ctl lam_bank_ctl_arr[];  /* 0110C6: 0xE33A */
extern uint8 v_C1BF;                    /* 0110C6: 0xC1BF */
extern uint8 v_C424;
extern bit b_FD3C_0, b_FD3C_2;
extern bit b_FD86_1, b_FD86_2, b_FD86_3;
extern bit b_FD84_10, b_FD84_11, b_FD84_12;
extern bit b_FD52_8, b_FD50_9, b_FD50_10, b_FD50_11;
extern bit b_FD36_12, b_FD36_13, b_FD36_14;
extern const uint8 c_48417, c_48418, c_4829B, c_483DB;
extern void f_3412C(struct lam_bank_ctl *p);                /* 0110C6: 0x3412C */
extern void f_332C8(uint16 *p);
extern void f_33404(uint16 *p);

/* Lambda bank control step for both banks: oxygen sensor switching detection,
 * P-jump idle control and the lambda correction output
 * (counterpart of MS43 lam_bank_ctrl_step). */
void f_30200(void) /* 0110C6: 0x30200 */
{
    struct lam_bank_ctl *p;
    uint8 i;

    if (!b_FD42_3)
        return;
#if SW_GEN >= 0x0110AB
    if (v_C1BF > 0)
        v_C1BF--;
#endif
    i = 1;
    b_FD0A_8 = 0;
    while (i <= eol_test_mode) {
        if (b_FD0A_8) {
            p = lam_bank_ctl_arr + 1;
            w_FD36 = p->w2;
            w_FD38 = p->w4;
        } else {
            p = lam_bank_ctl_arr;
            w_FD36 = p->w2;
            w_FD38 = p->w4;
        }
        if (!b_FD3C_0 && ((b_FD0A_8 && !b_FD86_1 && !b_FD86_2 && !b_FD86_3)
                          || (!b_FD0A_8 && !b_FD84_10 && !b_FD84_11 && !b_FD84_12))) {
            if (p->w72 == 0) {
                if (b_FD36_10) {
                    if (p->bB7 < c_48418) {
                        b_FD36_10 = 0;
                        f_3412C(p);
                        p->bD0++;
                    }
                } else if (p->bB7 > c_48417) {
                    b_FD36_10 = 1;
                    f_3412C(p);
                    p->bD0++;
                }
            } else if (p->bB7 > c_48417) {
                b_FD36_10 = 1;
            } else if (p->bB7 < c_48418) {
                b_FD36_10 = 0;
            }
        }
        if (p->w72 == 0) {
            if (!b_FD36_14) {
                if (b_FD3C_2 && (b_FD52_8 || (!b_FD50_9 && !b_FD50_10 && !b_FD50_11))) {
                    if (b_FD36_12) {
                        if (b_FD36_3)
                            f_332C8((uint16 *)p);
                    } else {
                        if (b_FD36_13) {
                            if ((uint8)(p->bD1 - p->bBB) > c_4829B)
                                b_FD36_12 = 1;
                        } else {
                            if (c_4829B == 0)
                                b_FD36_12 = 1;
                            else
                                p->bBB = p->bD1;
                            b_FD36_13 = 1;
                        }
                        if (b_FD36_3)
                            f_33404((uint16 *)p);
                    }
                } else {
                    b_FD36_12 = 0;
                    b_FD36_13 = 0;
                    if (b_FD36_3)
                        f_33404((uint16 *)p);
                }
            }
        } else {
            p->w72--;
        }
        if (p->w6 >= 0x8000)
            p->w1A = add_u16_sat(p->w6 - 0x8000, w_E514);
        else
            p->w1A = sub_u16_sat(w_E514, 0x8000 - p->w6);
        if (v_C424 >= c_483DB)
            p->w18 = (p->w16 >> 4) + (p->w1A >> 4);
        else
            p->w18 = ((uint16)(mulfrac_s16(p->w16 + 0x8000, (uint16)p->bC0 << 8) + 0x8000) >> 4)
                     + (p->w1A >> 4);
        p->w2 = w_FD36;
        p->w4 = w_FD38;
        i++;
        b_FD0A_8 = 1;
    }
}

#if SW_GEN >= 0x0110AB
extern bit b_FD36_1, b_FD38_4;
extern bit b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD0C_4;
extern uint16 w_FA22, w_FA48;
extern const uint16 c_487AC, c_487AE;
extern const uint8 c_491E6[], c_489B1[], c_4940C[];
extern const uint16 c_4B62E[], c_4B656[], c_4B6D6[], c_4B756[], c_4B7D6[];
extern const uint16 c_49B72[], c_4B86E[], c_4B87E[];
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern sint16 f_60148(sint16 a, sint16 b);                  /* 0110C6: 0x60148 */
extern sint16 f_601BC(sint16 a, sint16 b);                  /* 0110C6: 0x601BC */
extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern sint16 f_605B4(sint16 a, uint16 b);                  /* 0110C6: 0x605B4 */

/* Compute lambda sensor switching delay times (rich/lean) for one bank. */
void f_3412C(struct lam_bank_ctl *p) /* 0110C6: 0x3412C */
{
    if (b_FD36_12) {
        p->w92 = c_487AE;
        if (!b_FD36_10)
            p->w94 = c_487AC;
    } else {
        f_60916((uint16)c_491E6, w_FA22);
        f_608CA((uint16)c_489B1, v_FA45);
        if (p == lam_bank_ctl_arr)
            p->w92 = f_60AA4((uint16)c_4B756);
        else
            p->w92 = f_60AA4((uint16)c_4B7D6);
        if (!b_FD36_10) {
            if (p == lam_bank_ctl_arr)
                p->w94 = f_60AA4((uint16)c_4B656);
            else
                p->w94 = f_60AA4((uint16)c_4B6D6);
        }
    }

    p->w82 = f_60148(f_60148(p->w78, p->w7C), p->w7E);
    f_60916((uint16)c_491E6, w_FA22);
    f_608CA((uint16)c_489B1, v_FA45);
    p->w82 = f_605B4(p->w82, f_60AA4((uint16)c_49B72)) >> 2;

    if (b_FD38_4 && !b_FD36_1) {
        f_60916((uint16)c_4940C, w_FA48);
        if (p == lam_bank_ctl_arr) {
            if (b_FD0C_3) {
                lam_bank_ctl_arr[0].w82 = f_601BC((sint16)f_609D8((uint16)c_4B86E), lam_bank_ctl_arr[0].w82);
            } else if (b_FD0A_13 || b_FD0A_14) {
#if SW_GEN >= 0x0110C6
                lam_bank_ctl_arr[0].w82 = f_60148(f_601CC(f_609D8((uint16)c_4B87E), 0x4000), lam_bank_ctl_arr[0].w82);
#else
                lam_bank_ctl_arr[0].w82 = f_601BC((sint16)f_609D8((uint16)c_4B87E), lam_bank_ctl_arr[0].w82);
#endif
            } else if (b_FD0A_15) {
                lam_bank_ctl_arr[0].w82 = f_601BC((sint16)f_609D8((uint16)c_4B62E), lam_bank_ctl_arr[0].w82);
            }
        } else {
            if (b_FD0C_4) {
                lam_bank_ctl_arr[1].w82 = f_601BC((sint16)f_609D8((uint16)c_4B86E), lam_bank_ctl_arr[1].w82);
            } else if (b_FD0C_0 || b_FD0C_1) {
#if SW_GEN >= 0x0110C6
                lam_bank_ctl_arr[1].w82 = f_60148(f_601CC(f_609D8((uint16)c_4B87E), 0x4000), lam_bank_ctl_arr[1].w82);
#else
                lam_bank_ctl_arr[1].w82 = f_601BC((sint16)f_609D8((uint16)c_4B87E), lam_bank_ctl_arr[1].w82);
#endif
            } else if (b_FD0C_2) {
                lam_bank_ctl_arr[1].w82 = f_601BC((sint16)f_609D8((uint16)c_4B62E), lam_bank_ctl_arr[1].w82);
            }
        }
    }

    if (p->w82 >= 0) {
        if ((uint16)p->w82 < p->w94) {
            if (!b_FD36_10)
                p->w76 = p->w94 - p->w82;
            else
                p->w74 = p->w92;
        } else {
            if (!b_FD36_10)
                p->w76 = 0;
            else
                {
                uint16 d = p->w82 - p->w94;
                p->w74 = p->w92 + d;
            }
        }
    } else {
        if ((uint16)(-p->w82) < p->w92) {
            if (!b_FD36_10)
                p->w76 = p->w94;
            else
                p->w74 = p->w92 + p->w82;
        } else {
            if (!b_FD36_10)
                {
                uint16 d = p->w82 + p->w92;
                p->w76 = p->w94 - d;
            }
            else
                p->w74 = 0;
        }
    }

    if (b_FD36_10)
        p->w72 = p->w74 >> 7;
    else
        p->w72 = p->w76 >> 7;
}
#else
extern bit b_FD36_1, b_FD38_4;
extern uint16 w_FA22, w_FA48;
extern const uint16 c25_4860C, c25_4860E;
extern const uint8 c25_48FFA[], c25_487DA[], c25_491E6[];
extern const uint16 c25_4B35E[], c25_4B3DE[], c25_4B25E[], c25_4B2DE[], c25_497F6[], c25_4B476[];
extern void f_60916(uint16 tab, uint16 x);                   /* 0110C6: 0x60916 */
extern void f_608CA(uint16 tab, uint8 y);                    /* 0110C6: 0x608CA */
extern uint16 f_60AA4(uint16 map);                           /* 0110C6: 0x60AA4 */
extern uint16 f_609D8(uint16 curve);                         /* 0110C6: 0x609D8 */
extern sint16 f_60148(sint16 a, sint16 b);                   /* 0110C6: 0x60148 */
extern sint16 f_605B4(sint16 a, uint16 b);                   /* 0110C6: 0x605B4 */
extern sint16 f_601BC(sint16 a, sint16 b);                   /* 0110C6: 0x601BC */

void f_3412C(struct lam_bank_ctl *p) /* 0110C6: 0x3412C */
{
    sint16 d;
    uint16 tmp;

    if (b_FD36_12) {
        tmp = c25_4860E;
        if (!b_FD36_10)
            p->w76 = c25_4860C;
    } else {
        f_60916((uint16)c25_48FFA, w_FA22);
        f_608CA((uint16)c25_487DA, v_FA45);
        if (p == lam_bank_ctl_arr)
            tmp = f_60AA4((uint16)c25_4B35E);
        else
            tmp = f_60AA4((uint16)c25_4B3DE);
        if (!b_FD36_10) {
            if (p == lam_bank_ctl_arr)
                p->w76 = f_60AA4((uint16)c25_4B25E);
            else
                p->w76 = f_60AA4((uint16)c25_4B2DE);
        }
    }

    p->w82 = f_60148(f_60148(p->w78, p->w7C), p->w80);
    f_60916((uint16)c25_48FFA, w_FA22);
    f_608CA((uint16)c25_487DA, v_FA45);
    p->w82 = f_605B4(p->w82, f_60AA4((uint16)c25_497F6));
    d = f_601BC((sint16)tmp, p->w82 >> 2);
    if (b_FD36_10) {
        if (b_FD38_4 && !b_FD36_1) {
            f_60916((uint16)c25_491E6, w_FA48);
            d = f_601BC((sint16)f_609D8((uint16)c25_4B476), d);
        }
        if (d >= 0)
            p->w74 = d;
        else
            p->w74 = 0;
        p->w72 = p->w74 >> 7;
    } else {
        if (d < 0) {
            if (d == -32768)
                d++;
            p->w76 = add_u16_sat(p->w76, (uint16)(-d));
        }
        p->w72 = p->w76 >> 7;
    }
}
#endif

/* Filter update for the lambda correction factor, with a curve lookup of the result. */
extern void f_60882(uint16 tab, uint8 x);                    /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 curve);                          /* 0110C6: 0x609A4 */
extern uint16 f_609D8(uint16 curve);                         /* 0110C6: 0x609D8 */
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);          /* 0110C6: 0x6034A */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);         /* 0110C6: 0x6075C */
extern uint16 clamp_u16(uint16 v, uint16 lo, uint16 hi);     /* 0110C6: 0x6085A */
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);           /* 0110C6: 0x605F6 */
extern bit b_FD8A_14, b_FD8A_15, b_FD8C_0, b_FD08_13, b_FD06_12, b_FD84_6, b_FD5C_3, b_FD5C_2;
extern uint16 w_FA44, w_FA52, w_FA36, w_FA38, w_E1F4, w_E06E;
extern const uint8 c_48AA0[], c_4D523[], c_48E1C[], c_4C48A[];
extern const uint16 c_48702, c_484A4, c_484A2;

void f_369B8(void) /* 0110C6: 0x369B8 */
{
    if (!b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0) {
        f_60882((uint16)c_48AA0, v_C42E);
        if (f_609A4((uint16)c_4D523) < v_FA45 && !b_FD08_13 && !b_FD06_12 && !b_FD84_6 &&
            (!b_FD5C_3 || !b_FD5C_2))
#if SW_GEN >= 0x0110C6
            w_FA36 = clamp_u16(f_6075C(w_FA36, div_frac_u16_sat(w_FA44 >> 1, w_FA52), c_48702), c_484A4, c_484A2);
#else
            w_FA36 = f_6075C(w_FA36, div_frac_u16_sat(w_FA44 >> 1, w_FA52), c_48702);
#endif
    } else
        w_FA36 = 0x7FFF;
    f_60882((uint16)c_48E1C, (uint8)(w_FA36 >> 8));
    w_E1F4 = f_609D8((uint16)c_4C48A);
    w_FA38 = mul_u16_q15_sat(w_E06E, w_FA36);
}

/* Rear/pre-cat O2 sensor voltage range and stuck-signal diagnosis per bank. */
struct o2_diag_bank {
    uint8 pad00[2];
    uint16 w2;
    uint8 pad04[0x6A - 0x04];
    uint16 w6A;
    uint16 w6C;
#if SW_GEN >= 0x0110AB
    uint8 pad6E[0xB7 - 0x6E];
#else
    uint8 pad6E[0xAC - 0x6E];
#endif
    uint8 bB7;
};

#if SW_GEN >= 0x0110C6
#define FLT_O2D_B1_HI   10
#define FLT_O2D_B1_LO   11
#define FLT_O2D_B1_MID  12
#define FLT_O2D_B2_HI   17
#define FLT_O2D_B2_LO   18
#define FLT_O2D_B2_MID  19
#else
#define FLT_O2D_B1_HI   9
#define FLT_O2D_B1_LO   10
#define FLT_O2D_B1_MID  11
#define FLT_O2D_B2_HI   16
#define FLT_O2D_B2_LO   17
#define FLT_O2D_B2_MID  18
#endif

extern struct o2_diag_bank o2_diag_bank2;   /* 0110C6: 0xE424 */
extern uint8 fmon_fault_type;               /* 0110C6: 0xC62E */
extern volatile uint16 w_FA44;                       /* 0110C6: 0xFA44 */
extern void fmon_report(struct fmon *o, const uint8 *t);    /* 0110C6: 0x24722 */
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */
#if SW_GEN >= 0x0110AB
extern void f_3CDB4(uint16 n);              /* 0110C6: 0x3CDB4 */
#endif

extern bit b_FD06_12, b_FD0A_8, b_FD0C_6, b_FD0C_9, b_FD0C_10, b_FD0C_14, b_FD0C_15;
#if SW_GEN >= 0x0110AB
extern bit b_FD0E_10;
#else
extern bit b_FD06_9;
#endif
extern bit b_FD26_0, b_FD80_13, b_FD82_6;
extern bit b_FD84_10, b_FD84_11, b_FD84_12, b_FD86_1, b_FD86_2, b_FD86_3;
extern bit b_FD88_13, b_FD88_14, b_FD88_15, b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3;

extern const uint8 c_481D3, c_481D8, c_4821D, c_48222;
extern const uint8 c_4841D, c_4841E, c_48423, c_48424;
extern const uint16 c_48696, c_487A0, c_487A4;
extern const uint8 fl_52238[], fl_52248[], fl_52258[];
extern const uint8 fl_522A8[], fl_522B8[], fl_522C8[];

void f_328D6(uint8 val, struct o2_diag_bank *p) /* 0110C6: 0x328D6 */
{
    if (p == &o2_diag_bank2)
        b_FD0A_8 = 1;
    else
        b_FD0A_8 = 0;

    if (val > c_4841D && b_FD0C_6) {
        fmon_fault_type = 1;
        if (b_FD0A_8) {
            FLT_REPORT4(FLT_O2D_B2_HI, fl_522A8, c_481D8, c_48222, b_FD86_1)
            FLT_REPORT4(FLT_O2D_B2_LO, fl_522B8, c_481D3, c_4821D, b_FD86_2)
            FLT_REPORT(FLT_O2D_B2_MID, fl_522C8, b_FD86_3)
        } else {
            FLT_REPORT4(FLT_O2D_B1_HI, fl_52238, c_481D8, c_48222, b_FD84_10)
            FLT_REPORT4(FLT_O2D_B1_LO, fl_52248, c_481D3, c_4821D, b_FD84_11)
            FLT_REPORT(FLT_O2D_B1_MID, fl_52258, b_FD84_12)
        }
        p->w6A = 0;
        p->w6C = 0;
        return;
    }

    if (val < c_4841E) {
        if (b_FD26_0 && ((b_FD0A_8 && b_FD0C_14) || (!b_FD0A_8 && b_FD0C_9))) {
            if ((b_FD0A_8 && !b_FD0C_15) || (!b_FD0A_8 && !b_FD0C_10)) {
                if (b_FD0C_6) {
                    fmon_fault_type = 2;
                    if (b_FD0A_8) {
                        FLT_REPORT4(FLT_O2D_B2_LO, fl_522B8, c_481D3, c_4821D, b_FD86_2)
                    } else {
                        FLT_REPORT4(FLT_O2D_B1_LO, fl_52248, c_481D3, c_4821D, b_FD84_11)
                    }
                }
                p->w6C = 0;
            } else {
                if ((p->w2 & 0x0008) == 0x0008 && !(p->w2 & 0x4000) && w_FA44 > c_48696 &&
                    !b_FD06_12 && !b_FD88_13 && !b_FD88_14 && !b_FD88_15 &&
                    !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3) {
                    if (p->w6C >= c_487A4) {
                        fmon_fault_type = 2;
                        if (b_FD0A_8) {
                            if (b_FD80_13)
#if SW_GEN >= 0x0110AB
                                f_3CDB4(FLT_O2D_B2_LO);
#else
                                FMON(FLT_O2D_B2_LO).st |= FMON_ST_TESTED;
#endif
                            FLT_REPORT4(FLT_O2D_B2_LO, fl_522B8, c_4821D, c_4821D, b_FD86_2)
                        } else {
                            if (b_FD80_13)
#if SW_GEN >= 0x0110AB
                                f_3CDB4(FLT_O2D_B1_LO);
#else
                                FMON(FLT_O2D_B1_LO).st |= FMON_ST_TESTED;
#endif
                            FLT_REPORT4(FLT_O2D_B1_LO, fl_52248, c_4821D, c_4821D, b_FD84_11)
                        }
                        p->w6C = 0;
                    } else {
                        p->w6C++;
                    }
                } else {
                    p->w6C = 0;
                }
            }
            p->w6A = 0;
            if (b_FD0A_8) {
                FLT_REPORT4(FLT_O2D_B2_HI, fl_522A8, c_481D8, c_48222, b_FD86_1)
                FLT_REPORT(FLT_O2D_B2_MID, fl_522C8, b_FD86_3)
            } else {
                FLT_REPORT4(FLT_O2D_B1_HI, fl_52238, c_481D8, c_48222, b_FD84_10)
                FLT_REPORT(FLT_O2D_B1_MID, fl_52258, b_FD84_12)
            }
        }
    } else {
        p->w6C = 0;
        if (val < c_48423 && val > c_48424) {
#if SW_GEN >= 0x0110AB
            if (b_FD0E_10) {
#else
            if (b_FD06_9) {
#endif
                if (p->w6A >= c_487A0) {
                    fmon_fault_type = 4;
                    if (b_FD0A_8) {
                        FLT_REPORT(FLT_O2D_B2_MID, fl_522C8, b_FD86_3)
                    } else {
                        FLT_REPORT(FLT_O2D_B1_MID, fl_52258, b_FD84_12)
                    }
                    p->w6A = 0;
                } else {
                    p->w6A++;
                }
            } else {
                p->w6A = 0;
            }
        } else {
            p->w6A = 0;
            if (b_FD0A_8) {
                FLT_REPORT(FLT_O2D_B2_MID, fl_522C8, b_FD86_3)
            } else {
                FLT_REPORT(FLT_O2D_B1_MID, fl_52258, b_FD84_12)
            }
        }
        if (b_FD0A_8) {
            FLT_REPORT4(FLT_O2D_B2_HI, fl_522A8, c_481D8, c_48222, b_FD86_1)
            FLT_REPORT4(FLT_O2D_B2_LO, fl_522B8, c_481D8, c_48222, b_FD86_2)
        } else {
            FLT_REPORT4(FLT_O2D_B1_HI, fl_52238, c_481D8, c_48222, b_FD84_10)
            FLT_REPORT4(FLT_O2D_B1_LO, fl_52248, c_481D8, c_48222, b_FD84_11)
        }
    }
    p->bB7 = val;
}

/* Closed-loop lambda controller enable, fault-freeze, and purge-interrupt state machine. */
struct lam_en_ch {
    uint8 pad00[6];
    uint16 w6;
    uint16 w8;
    uint16 wA;
    uint8 pad0C[4];
    uint16 w10;
    uint8 pad12[2];
    sint16 w14;
    uint16 w16;
    uint8 pad18[4];
    uint16 w1C;
    uint16 w1E;
#if SW_GEN >= 0x0110AB
    uint8 pad20[0xBE - 0x20];
    uint8 bBE;
    uint8 bBF;
    uint8 padC0[0xD1 - 0xC0];
#else
    uint8 pad20[0xB3 - 0x20];
    uint8 bBE;
    uint8 bBF;
    uint8 padC0[0xC5 - 0xB5];
#endif
    uint8 bD1;
    uint8 bD2;
};

extern void f_33646(struct lam_en_ch *p, uint16 rpm);       /* 0110C6: 0x33646 */
extern uint8 f_31490(void);                                 /* 0110C6: 0x31490 */
extern void f_33836(uint16 *dst, uint16 val);               /* 0110C6: 0x33836 */
extern uint16 f_3171C(uint16 a, uint16 b);                  /* 0110C6: 0x3171C */
extern uint16 f_17128(uint16 a);                            /* 0110C6: 0x17128 */
extern uint8 f_31398(struct lam_en_ch *p);                  /* 0110C6: 0x31398 */
extern uint16 f_60174(uint16 a, sint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_6085A(uint16 v, uint16 lo, uint16 hi);      /* 0110C6: 0x6085A */

extern uint16 w_E33C, w_E33E, w_E340, w_E342, w_E356, w_E358;
extern uint16 w_E426, w_E428, w_E42A, w_E42C, w_E440, w_E442;
extern struct lam_en_ch *p_E232;        /* 0110C6: 0xE232 */
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern uint16 w_FA48;                   /* 0110C6: 0xFA48 */
extern uint16 w_E24C;                   /* 0110C6: 0xE24C */
extern uint16 w_E252;                   /* 0110C6: 0xE252 */
extern uint16 w_E514;                   /* 0110C6: 0xE514 */
extern uint8 v_E56D;                    /* 0110C6: 0xE56D */
extern uint16 w_F97C;                   /* 0110C6: 0xF97C */
extern uint16 w_F9E8;                   /* 0110C6: 0xF9E8 */
extern uint16 w_FC3A;                   /* 0110C6: 0xFC3A */
extern uint16 w_FD52;                   /* 0110C6: 0xFD52 */
extern uint8 v_C1BB, v_C1BC, v_C424, v_C42E;
#if SW_GEN >= 0x0110AB
extern uint16 w_E20A, w_E20E, w_E210, w_E212;
#endif

extern bit b_FD06_7, b_FD0E_9, b_FD36_4, b_FD36_14, b_FD38_0, b_FD38_1;
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD3C_5;
extern bit b_FD40_6, b_FD40_9, b_FD40_10, b_FD48_6, b_FD48_9;
extern bit b_FD4C_3, b_FD4C_4, b_FD4C_10;
extern bit b_FD50_3, b_FD50_9, b_FD50_11;
extern bit b_FD52_4, b_FD52_5, b_FD52_6, b_FD52_7;
extern bit b_FD6C_2, b_FD78_7, b_FD7E_11;
extern bit b_FD84_13, b_FD84_14, b_FD84_15, b_FD86_0, b_FD86_4, b_FD86_6;
extern bit b_FD88_2, b_FD8A_4, b_FD8A_5, b_FD8A_6, b_FD8A_7, b_FD8A_8, b_FD8A_9, b_FD94_4;
#if SW_GEN >= 0x0110AB
extern bit b_FD0A_9, b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD0C_4;
#endif

extern const uint8 c_482A2, c_48342;
extern const uint16 c_48666, c_48668, c_4866A, c_4866E;

uint16 f_30F56(struct lam_en_ch *p) /* 0110C6: 0x30F56 */
{
    uint8 st;
    uint16 fac;

    f_33646(p, w_FA22);
    if (b_FD3C_0 || b_FD3C_1 || !b_FD0E_9 || b_FD78_7 || b_FD6C_2) {
        st = f_31490();
        f_33836(&p->w6, p->wA);
    } else if ((b_FD4C_10 && (b_FD86_1 || b_FD86_2 || b_FD86_3 || (b_FD86_6 && w_FA48 <= c_48666))) ||
               (!b_FD4C_10 && (b_FD84_10 || b_FD84_11 || b_FD84_12 || (b_FD86_4 && w_FA48 <= c_48666))) ||
               b_FD7E_11) {
        b_FD38_1 = 1;
        st = f_31490();
        if ((b_FD06_12 || !b_FD4C_10 || b_FD86_0 || b_FD84_14 || b_FD86_1 || b_FD86_2 || b_FD86_3) &&
            (b_FD4C_10 || b_FD84_15 || b_FD84_13 || b_FD84_10 || b_FD84_11 || b_FD84_12 ||
             b_FD06_7 || b_FD88_13 || b_FD8A_4 || b_FD8A_5 || b_FD8A_6 || b_FD8A_7 ||
             b_FD8A_8 || b_FD8A_9 || b_FD88_14 || b_FD88_15 || b_FD8A_0 || b_FD8A_1 ||
             b_FD8A_2 || b_FD8A_3 || b_FD94_4 || b_FD7E_11)) {
            fac = f_6085A(f_60174(0x8000, add_s16_sat(p->w14, p->w16 + 0x8000)), c_4866A, c_48668);
            p->w16 = 0x8000;
            p->w10 = 0x8000;
            p->w14 = 0;
            p->w6 = f_3171C(p->w6, fac);
            p->w8 = f_3171C(p->w8, fac);
            p->w1E = f_3171C(p->w1E, fac);
            p->w1C = f_3171C(p->w1C, fac);
        }
        f_33836(&p->w6, p->wA);
#if SW_GEN >= 0x0110AB
        b_FD0A_15 = 0;
        b_FD0A_14 = 0;
        b_FD0A_13 = 0;
        b_FD0C_4 = 0;
        b_FD0C_3 = 0;
        b_FD0A_9 = 0;
        b_FD0C_2 = 0;
        b_FD0C_0 = 0;
        b_FD0C_1 = 0;
        w_E212 = 0;
        w_E20A = 0;
        w_E20E = 0;
        w_E210 = 0;
        w_E33E &= 0xFFEF;
        w_E428 &= 0xFFEF;
#endif
    } else {
        if ((b_FD4C_10 && (b_FD86_0 || b_FD84_14)) || (!b_FD4C_10 && (b_FD84_15 || b_FD84_13)))
            b_FD38_1 = 1;

        if ((v_E56D & 0x003F) || (w_FC3A & 0x1FFF) || b_FD48_9 || b_FD40_10 || b_FD3C_5 || b_FD48_6) {
            if (b_FD50_3 && (b_FD50_9 || b_FD50_11)) {
                b_FD36_14 = 1;
                if (b_FD4C_10)
                    w_E33C |= 0x4000;
                else
                    w_E426 |= 0x4000;
                if (b_FD50_9) {
                    b_FD50_9 = 0;
                    b_FD52_4 = 1;
                } else {
                    b_FD50_11 = 0;
                    b_FD52_6 = 1;
                    if (p_E232 == p)
                        p_E232->bBF = p_E232->bD1;
                }
                w_F9E8 = c_48342;
                if ((v_E56D & 0x003F) || (w_FC3A & 0x1FFF)) {
                    w_E252 = 0;
                    w_E514 = 0x8000;
                } else {
                    w_E252 = f_17128(w_E24C);
                }
                st = 0;
            } else if (b_FD50_3 && (b_FD52_4 || b_FD52_6 || b_FD52_5 || b_FD52_7)) {
                if ((v_E56D & 0x003F) || (w_FC3A & 0x1FFF)) {
                    w_E252 = 0;
                    w_E514 = 0x8000;
                } else {
                    w_E252 = f_17128(w_E24C);
                }
                b_FD36_14 = 1;
                if (b_FD4C_10)
                    w_E33C |= 0x4000;
                else
                    w_E426 |= 0x4000;
                st = 0;
            } else {
                b_FD4C_3 = 1;
                w_F97C = 0;
                st = f_31490();
                if (b_FD3C_5) {
                    w_E514 = 0x8000;
                    w_E340 = w_E342 = w_E358 = w_E356 = 0x8000;
                    w_E42A = w_E42C = w_E442 = w_E440 = 0x8000;
                    b_FD36_4 = 0;
                } else {
                    f_33836(&p->w6, p->wA);
#if SW_GEN >= 0x0110AB
                    w_E210 = 0;
                    w_E20E = 0;
                    if (b_FD4C_10) {
                        b_FD0C_2 = 0;
                        b_FD0C_1 = 0;
                        b_FD0C_0 = 0;
                    } else {
                        b_FD0A_15 = 0;
                        b_FD0A_14 = 0;
                        b_FD0A_13 = 0;
                    }
#endif
                }
            }
        } else {
            if (b_FD4C_3) {
                w_F97C = c_4866E;
                b_FD4C_4 = 1;
                b_FD4C_3 = 0;
            }

            if (v_C42E > c_482A2 && !b_FD4C_4 &&
                (b_FD38_0 || (b_FD3C_2 && v_C424 > v_C1BC) || (!b_FD3C_2 && v_C424 > v_C1BB) || b_FD88_2)) {
                if ((b_FD4C_10 && !b_FD40_9) || (!b_FD4C_10 && !b_FD40_6)) {
                    st = f_31398(p);
                    if (st == 1 && b_FD50_3 && (sint16)(w_FD52 & 0x00F0) > 0) {
                        b_FD36_14 = 0;
                        if (b_FD4C_10)
                            w_E33C &= 0xBFFF;
                        else
                            w_E426 &= 0xBFFF;
                        if (b_FD52_4) {
                            b_FD50_9 = 1;
                            b_FD52_4 = 0;
                            w_F9E8 = 0;
                            p_E232->bD2 = p_E232->bD1;
                        } else if (b_FD52_6) {
                            b_FD50_11 = 1;
                            b_FD52_6 = 0;
                            w_F9E8 = 0;
                            p_E232->bD2 = p_E232->bD1;
                        }
                    }
                } else {
                    st = f_31490();
                    f_33836(&p->w6, p->wA);
                }
            } else {
                st = f_31490();
                f_33836(&p->w6, p->wA);
            }
        }
    }
    return st;
}

union u32w {
    uint32 l;
    struct {
        uint16 lo;
        uint16 hi;
    } w;
};

struct cat_mon {
    uint8 pad00[2];
    uint16 w02;
    uint8 pad04[0x1E - 0x04];
    uint16 w1E;
    uint8 pad20[0x28 - 0x20];
    uint16 w28;
    uint8 pad2A[0x2E - 0x2A];
    uint16 w2E;
    uint16 w30;
    uint8 pad32[0x58 - 0x32];
    uint16 w58;
    uint16 w5A;
    uint8 pad5C[0x6E - 0x5C];
    uint16 w6E;
    uint8 pad70[0x84 - 0x70];
    uint16 w84;
#if SW_GEN >= 0x0110AB
    uint8 pad86[0xA4 - 0x86];
    uint16 wA4;
    uint8 padA6[0xB5 - 0xA6];
    uint8 bB5;
    uint8 padB6[0xC7 - 0xB6];
    uint8 bC7;
#else
    uint8 pad86[0xA0 - 0x86];
    uint16 wA4;
    uint8 padA2[0xAA - 0xA2];
    uint8 bB5;
    uint8 padAB[0xBC - 0xAB];
    uint8 bC7;
#endif
};

extern void f_15756(void);                      /* 0110C6: 0x15756 */
extern void f_15AF2(void);                      /* 0110C6: 0x15AF2 */
extern uint32 f_60774(uint32 acc, uint16 x, uint16 k); /* 0110C6: 0x60774 */

extern bit b_FD06_7, b_FD06_12;
extern bit b_FD36_1, b_FD36_3;
extern bit b_FD38_0, b_FD38_1, b_FD38_2, b_FD38_3, b_FD38_4, b_FD38_9, b_FD38_10;
extern bit b_FD4E_0, b_FD4E_1;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD84_1, b_FD84_2, b_FD84_4, b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_6, b_FD86_8, b_FD86_10, b_FD86_13, b_FD86_14, b_FD86_15;
extern bit b_FD88_0, b_FD88_1, b_FD88_6, b_FD88_7, b_FD88_8, b_FD88_9, b_FD88_10;
extern bit b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_0, b_FD8C_3, b_FD8C_4, b_FD8C_5, b_FD8C_6, b_FD8C_7, b_FD8C_8;
extern bit b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10, b_FD8E_11, b_FD8E_13, b_FD8E_14, b_FD8E_15;
extern bit b_FD94_9, b_FD94_10, b_FD94_11, b_FD94_12, b_FD94_13, b_FD94_14, b_FD94_15;
extern bit b_FD96_0;
#if SW_GEN < 0x0110AB
#define CAT_MON_B1 ((struct cat_mon *)lam_bank_ctl_arr)
#else
#define CAT_MON_B1 ((struct cat_mon *)o2_bank_arr)
#endif

extern uint8 v_C1E7, v_FAB5;
extern uint16 w_CFF8, w_CFFA, w_E26C, w_FA22, w_FD36, w_FD38, w_FD4E;
extern volatile uint16 w_FA44;
extern union u32w u_E26E, u_E272;
extern const uint8 c_48246, c_48247;
extern const uint16 c_484CA, c_484CE, c_4860A, c_4860E, c_48612, c_48616;
extern const uint16 c_48630, c_48634, c_48638, c_48640, c_48800;
extern const uint8 c_48A64[], c_4A04C[], c_4A058[];
extern uint16 f_609D8(uint16 curve);            /* 0110C6: 0x609D8 */

#if SW_GEN >= 0x0110C6
#define CAT_RDY_B1_W1   w_CFF8
#define CAT_RDY_B1_M1   0xEFFF
#define CAT_RDY_B1_M2   0xDFFF
#define CAT_RDY_B1_W3   w_CFFA
#define CAT_RDY_B1_M3   0xFFFE
#define CAT_RDY_B2_M1   0xFFDF
#define CAT_RDY_B2_M2   0xFFBF
#define CAT_RDY_B2_M3   0xFDFF
#elif SW_GEN >= 0x0110AB
#define CAT_RDY_B1_W1   w_CFF8
#define CAT_RDY_B1_M1   0xF7FF
#define CAT_RDY_B1_M2   0xEFFF
#define CAT_RDY_B1_W3   w_CFF8
#define CAT_RDY_B1_M3   0x7FFF
#define CAT_RDY_B2_M1   0xFFEF
#define CAT_RDY_B2_M2   0xFFDF
#define CAT_RDY_B2_M3   0xFEFF
#else
#define CAT_RDY_B1_W1   w_CFF8
#define CAT_RDY_B1_M1   0xF7FF
#define CAT_RDY_B1_M2   0xEFFF
#define CAT_RDY_B1_W3   w_CFFA
#define CAT_RDY_B1_M3   0xFFFE
#define CAT_RDY_B2_M1   0xFFDF
#define CAT_RDY_B2_M2   0xFFBF
#define CAT_RDY_B2_M3   0xFBFF
#endif

/* Per-bank catalyst / post-cat O2 monitor enable, steady-state filter, and fault gating. */
void f_149F6(void) /* 0110C6: 0x149F6 */
{
    uint16 lo, hi;
    struct cat_mon *p;

    p = (struct cat_mon *)p_E50E;
    w_FD36 = w_E26C;
    w_FD38 = p->w28;

#if SW_GEN >= 0x0110C6
    if ((b_FD5C_3 && b_FD5C_2) || b_FD84_1 || b_FD84_2 || b_FD06_7 || b_FD06_12 ||
        b_FD8A_14 || b_FD8A_15 || b_FD8C_0 || b_FD8C_6 || b_FD8C_3 || b_FD8C_4 ||
        b_FD8C_7 || b_FD8C_5 || b_FD8C_8 || b_FD8E_11 || b_FD8E_15 || b_FD8E_13 ||
        b_FD8E_14 || b_FD8E_5 || b_FD8E_6 || b_FD8E_7 || b_FD8E_8 || b_FD8E_9 ||
        b_FD8E_10)
#else
    if ((b_FD5C_3 && b_FD5C_2) || b_FD84_1 || b_FD84_2 || b_FD06_7 || b_FD84_4 ||
        b_FD06_12 || b_FD8E_11 || b_FD8E_15 || b_FD8E_13 || b_FD8E_14 || b_FD8E_5 ||
        b_FD8E_6 || b_FD8E_7 || b_FD8E_8 || b_FD8E_9 || b_FD8E_10)
#endif
        b_FD36_2 = 1;

    if (p == CAT_MON_B1) {
        if (!(b_FD36_2 || b_FD84_10 || b_FD84_11 || b_FD84_12 || b_FD84_15 ||
              b_FD84_13 || b_FD88_1 || b_FD86_4)) {
#if SW_GEN >= 0x0110AB
            if (b_FD86_14 || b_FD86_15 || b_FD86_8 || b_FD86_13 || b_FD88_0 ||
                b_FD94_9 || b_FD94_13 || b_FD94_11 || b_FD94_15) {
#else
            if (b_FD86_14 || b_FD86_15 || b_FD88_0 || b_FD86_8 || b_FD86_13 ||
                b_FD94_9) {
#endif
                if (!b_FD38_3) {
                    b_FD38_3 = 1;
                    b_FD36_3 = 0;
                    CAT_RDY_B1_W1 &= CAT_RDY_B1_M1;
                }
            }
        } else {
            if (!b_FD38_3) {
                b_FD38_3 = 1;
                b_FD36_3 = 0;
                CAT_RDY_B1_W1 &= CAT_RDY_B1_M1;
            }
            if (!b_FD38_9) {
                b_FD38_9 = 1;
                CAT_RDY_B1_W1 &= CAT_RDY_B1_M2;
            }
            if (!b_FD38_10) {
                b_FD38_10 = 1;
                CAT_RDY_B1_W3 &= CAT_RDY_B1_M3;
            }
        }
    } else {
        if (!(b_FD36_2 || b_FD86_1 || b_FD86_2 || b_FD86_3 || b_FD86_0 ||
              b_FD84_14 || b_FD88_10 || b_FD86_6)) {
#if SW_GEN >= 0x0110AB
            if (b_FD88_7 || b_FD88_8 || b_FD86_10 || b_FD88_6 || b_FD88_9 ||
                b_FD94_10 || b_FD94_14 || b_FD94_12 || b_FD96_0) {
#else
            if (b_FD88_7 || b_FD88_8 || b_FD88_9 || b_FD86_10 || b_FD88_6 ||
                b_FD94_10) {
#endif
                if (!b_FD38_3) {
                    b_FD38_3 = 1;
                    b_FD36_3 = 0;
                    w_CFFA &= CAT_RDY_B2_M1;
                }
            }
        } else {
            if (!b_FD38_3) {
                b_FD38_3 = 1;
                b_FD36_3 = 0;
                w_CFFA &= CAT_RDY_B2_M1;
            }
            if (!b_FD38_9) {
                b_FD38_9 = 1;
                w_CFFA &= CAT_RDY_B2_M2;
            }
            if (!b_FD38_10) {
                b_FD38_10 = 1;
                w_CFFA &= CAT_RDY_B2_M3;
            }
        }
    }

    if (p == CAT_MON_B1) {
        u_E26E.l = f_60774(u_E26E.l, w_FA22, c_48638);
        if (absdiff_u16(w_FA22, u_E26E.w.hi) < c_48640) {
            b_FD36_0 = 1;
        } else {
            b_FD36_0 = 0;
            u_E26E.w.hi = w_FA22;
            u_E26E.w.lo = 0x8000;
        }
        u_E272.l = f_60774(u_E272.l, w_FA44, c_48634);
        if (absdiff_u16(w_FA44, u_E272.w.hi) < c_4860E) {
            b_FD36_1 = 1;
        } else {
            b_FD36_1 = 0;
            ((uint16 *)&u_E272)[1] = w_FA44;
            ((uint16 *)&u_E272)[0] = 0x8000;
        }
    }

    *(uint32 *)&p->w2E = f_60774(*(uint32 *)&p->w2E, p->w1E, c_48630);
    if (absdiff_u16(p->w1E, p->w30) < c_4860A) {
        b_FD38_0 = 1;
    } else {
        b_FD38_0 = 0;
        p->w30 = p->w1E;
        p->w2E = 0x8000;
    }

    b_FD36_3 = 1;
    if (b_FD36_0 && b_FD36_1 && b_FD38_0) {
        if (p->wA4 > c_48612) {
            if (c_484CA > c_484CE) {
                if (p->w6E > c_484CA)
                    b_FD38_1 = 0;
                else if (p->w6E <= c_484CE)
                    b_FD38_1 = 1;
            } else {
                b_FD38_1 = 1;
            }
            p->w6E = add_u16_sat(p->w6E, v_FAB5);
            if (p->w6E > 0) {
                if (++p->bB5 > c_48247) {
                    p->bB5 = 0;
                    p->w6E = sub_u16_sat(p->w6E, c_48246);
                }
            }
        } else {
            b_FD38_1 = 0;
        }
    } else {
        b_FD38_1 = 0;
        p->w6E = 0;
        p->wA4 = 0;
    }

    if ((p->w02 & 5) == 1 && b_FD38_1 && p->bC7 == 0 && !b_FD38_4 &&
        p->w84 > c_48616 && p->w6E < c_484CA) {
        f_60882((uint16)c_48A64, v_C42E);
        lo = f_609D8((uint16)c_4A058);
        hi = f_609D8((uint16)c_4A04C);
        if (hi > w_FA44 && lo < w_FA44)
            b_FD38_2 = 1;
        else
            b_FD38_2 = 0;
    } else {
        b_FD38_2 = 0;
    }

    if (!b_FD38_3 || !b_FD38_10)
        f_15756();
    if (!b_FD38_9 && (p->w5A <= c_48800 || p->w58 <= c_48800))
        f_15AF2();

    w_FD4E = v_C1E7;
    if (p == CAT_MON_B1)
        b_FD4E_0 = b_FD38_1;
    else
        b_FD4E_1 = b_FD38_1;
    v_C1E7 = (uint8)w_FD4E;

    p->w28 = w_FD38;
    w_E26C = w_FD36;
}

/* ===================================================================== */
/* f_15F28: per-bank catalyst oxygen-storage / aging diagnostic          */
/* ===================================================================== */
struct cat_osc_diag {
    uint8 pad00[0x32];
    uint16 w32;
    uint16 w34;
    uint8 pad36[0x40 - 0x36];
    uint16 w40;
    uint16 w42;
    uint16 w44;
    uint16 w46;
    uint16 w48;
    uint16 w4A;
#if SW_GEN >= 0x0110AB
    uint8 pad4C[0x82 - 0x4C];
    sint16 s82;
    uint8 pad84[0x92 - 0x84];
    uint16 w92;
    uint16 w94;
    uint8 pad96[0x9E - 0x96];
    uint16 w9E;
#else
    uint8 pad4C[0x9A - 0x4C];
    uint16 w9E;
#endif
};

extern uint16 f_60280(uint16 a, uint16 b, uint32 c);        /* 0110C6: 0x60280 */
extern uint16 f_60562(uint16 a, uint16 b);                  /* 0110C6: 0x60562 */
extern void ip_idx_u8_15f(const void *ax, uint8 x);         /* 0110C6: 0x60882 */
extern void ip_idx2_u16_15f(const void *ax, uint16 x);      /* 0110C6: 0x6095A */
extern uint8 ip_u8_2d_15f(const void *tbl);                 /* 0110C6: 0x60A0C */

extern bit b_FD26_0, b_FD82_6;
#if SW_GEN < 0x0110AB
extern bit b_FD94_9, b_FD94_10;
#endif
extern uint8 v_C62E, v_C7BC, v_C828;
extern struct fmon x_C7B2[];
extern struct fmon x_C81E[];
extern uint16 w_C406, w_C408, w_C414, w_C416;
extern uint16 w_CEB6, w_CEB8, w_CEBE, w_CEC0;
extern uint16 w_CED6, w_CED8, w_CEDE, w_CEE0;
extern uint16 w_CFE6, w_D00E;
#if SW_GEN < 0x0110C6
extern uint16 w_CFE4, w_D010;
extern const uint8 c_52388[], c_52418[];
#else
extern const uint8 c_52398[], c_52428[];
#endif

extern const uint8 c_48273;
extern const uint16 c_484C6, c_485FE, c_48648, c_4864A, c_4864C, c_4864E;
extern const uint8 c_48E75[];
extern const uint16 c_49632[];
extern const uint8 c_4E7B1[], c_4E831[];

void f_15F28(void) /* 0110C6: 0x15F28 */
{
    struct cat_osc_diag *p;
#if SW_GEN < 0x0110AB
    uint16 *q;
#endif

    p = (struct cat_osc_diag *)p_E50E;
    if (p->w9E < c_484C6) {
        p->w40 = add_u16_sat(p->w40, p->w34);
        p->w42 = add_u16_sat(p->w42, p->w32);
        ip_idx_u8_15f(c_48E75, v_C42E);
        ip_idx2_u16_15f(c_49632, w_FA44);
#if SW_GEN >= 0x0110AB
        if (p->s82 >= 0) {
            if ((uint16)p->s82 < p->w94) {
                p->w46 = add_u16_sat(p->w46, ip_u8_2d_15f(c_4E7B1));
                p->w44 = add_u16_sat(sub_u16_sat(ip_u8_2d_15f(c_4E831), mul_u16_q15_sat(p->s82, c_4864A) >> 8), p->w44);
            } else {
                p->w44 = add_u16_sat(p->w44, sub_u16_sat(ip_u8_2d_15f(c_4E831), mul_u16_q15_sat(p->w94, c_4864A) >> 8));
                p->w46 = add_u16_sat(add_u16_sat(p->w46, ip_u8_2d_15f(c_4E7B1)), mul_u16_q15_sat(p->s82 - p->w94, c_48648) >> 8);
            }
        } else {
            if ((uint16)(-p->s82) < p->w92) {
                p->w46 = add_u16_sat(p->w46, f_60174(ip_u8_2d_15f(c_4E7B1), f_605B4(p->s82, c_48648) >> 8));
                p->w44 = add_u16_sat(p->w44, ip_u8_2d_15f(c_4E831));
            } else {
                p->w44 = add_u16_sat(add_u16_sat(p->w44, ip_u8_2d_15f(c_4E831)), mul_u16_q15_sat(-p->s82 - p->w92, c_4864A) >> 8);
                p->w46 = add_u16_sat(sub_u16_sat(ip_u8_2d_15f(c_4E7B1), mul_u16_q15_sat(p->w92, c_48648) >> 8), p->w46);
            }
        }
#else
        p->w44 = add_u16_sat(p->w44, ip_u8_2d_15f(c_4E831));
        p->w46 = add_u16_sat(p->w46, ip_u8_2d_15f(c_4E7B1));
#endif
        p->w48 = f_60280(p->w42, 0xFFFF, (uint32)p->w46 << 8);
        p->w4A = f_60280(p->w40, 0xFFFF, (uint32)p->w44 << 8);
        p->w9E++;
    } else {
        b_FD38_10 = 1;
        if (p == (struct cat_osc_diag *)&o2_diag_bank2) {
            p->w4A = mul_u16_q15_sat(p->w4A, c_485FE);
            p->w48 = mul_u16_q15_sat(p->w48, c_485FE);
        }
        if (p->w4A <= c_4864E) {
            if (p->w48 <= c_4864C) {
                if (p == (struct cat_osc_diag *)CAT_MON_B1)
#if SW_GEN >= 0x0110C6
                    w_D00E &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
                    w_D00E &= 0x7FFF;
#else
                    w_D010 &= 0xFFFE;
#endif
                else
#if SW_GEN >= 0x0110C6
                    w_D00E &= 0xFDFF;
#elif SW_GEN >= 0x0110AB
                    w_D010 &= 0xFEFF;
#else
                    w_D010 &= 0xFBFF;
#endif
            } else {
                v_C62E = 2;
            }
        } else {
            if (p->w48 <= c_4864C)
                v_C62E = 1;
            else
                v_C62E = 4;
        }
        if (p == (struct cat_osc_diag *)CAT_MON_B1) {
            if (b_FD26_0) {
#if SW_GEN >= 0x0110C6
                fmon_report(x_C7B2, c_52398);
                b_FD88_0 = b_FD82_6;
                if (v_C7BC & 0x0020)
                    w_CFE6 &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
                fmon_report(x_C7B2, c_52388);
                b_FD88_0 = b_FD82_6;
                if (v_C7BC & 0x0020)
                    w_CFE4 &= 0x7FFF;
#else
                fmon_report(x_C7B2, c_52388);
                b_FD94_9 = b_FD82_6;
                if (v_C7BC & 0x0020)
                    w_CFE6 &= 0xFFFE;
#endif
            } else {
                v_C62E = 0;
            }
#if SW_GEN >= 0x0110AB
            w_C406 = f_60562(p->w48, c_48273);
            w_C408 = f_60562(c_4864C, c_48273);
            w_CEB6 = p->w4A;
            w_CEB8 = p->w48;
            w_CEBE = c_4864E;
            w_CEC0 = c_4864C;
#endif
        } else {
            if (b_FD26_0) {
#if SW_GEN >= 0x0110C6
                fmon_report(x_C81E, c_52428);
                b_FD88_9 = b_FD82_6;
                if (v_C828 & 0x0020)
                    w_CFE6 &= 0xFDFF;
#elif SW_GEN >= 0x0110AB
                fmon_report(x_C81E, c_52418);
                b_FD88_9 = b_FD82_6;
                if (v_C828 & 0x0020)
                    w_CFE6 &= 0xFEFF;
#else
                fmon_report(x_C81E, c_52418);
                b_FD94_10 = b_FD82_6;
                if (v_C828 & 0x0020)
                    w_CFE6 &= 0xFBFF;
#endif
            } else {
                v_C62E = 0;
            }
#if SW_GEN >= 0x0110AB
            w_C414 = f_60562(p->w48, c_48273);
            w_C416 = f_60562(c_4864C, c_48273);
            w_CED8 = p->w48;
            w_CED6 = p->w4A;
            w_CEE0 = c_4864C;
            w_CEDE = c_4864E;
#endif
        }
#if SW_GEN < 0x0110AB
        if (p == (struct cat_osc_diag *)CAT_MON_B1)
            q = &w_C406;
        else
            q = &w_C414;
        if (c_484C6 != 0) {
            *q = f_60562(p->w48, c_48273);
            q[1] = f_60562(c_4864C, c_48273);
        } else {
            *q = 0;
            q[1] = 0;
        }
#endif
    }
}

/* Draft for f_33DEC (832 B x 4 versions = 3,328 B); 100% matched except home-param [r0+#8] register caching */

extern uint16 f_31620(struct lam_en_ch *p, uint16 a, uint8 k); /* 0110C6: 0x31620 */
extern uint16 f_315D2(struct lam_en_ch *p, uint8 k);           /* 0110C6: 0x315D2 */
extern void f_60882(uint16 tab, uint8 x);                      /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 tab);                              /* 0110C6: 0x609A4 */

extern uint8 v_C425, v_FA45;
extern bit b_FD38_3, b_FD38_10, b_FD38_11, b_FD38_13;
extern bit b_FD50_2, b_FD5C_2, b_FD5C_3, b_FD6C_12;
extern bit b_FD84_2, b_FD84_6, b_FD86_5, b_FD86_7, b_FD86_9, b_FD86_11;
extern bit b_FD8A_14, b_FD8A_15, b_FD8E_11, b_FD8E_15;

extern const uint8 c_48298, c_48299, c_482B6, c_482B7;
extern const uint8 c_48385, c_4839F, c_483A0, c_483A1, c_483DB;
extern const uint16 c_4869A, c_486EE, c_486F0;
extern const uint8 c_48D96[], c_4DFE9[], c_4DFEF[];

void f_33DEC(struct lam_en_ch *p) /* 0110C6: 0x33DEC */
{
    uint16 fac;
    uint8 k;
    uint8 lo;
    uint8 hi;

    if (!b_FD06_12 &&
#if SW_GEN >= 0x0110C6
        ((b_FD4C_10 && !b_FD84_14 && !b_FD86_1 && !b_FD86_2 && !b_FD86_3) ||
         (!b_FD4C_10 && !b_FD84_13 && !b_FD84_10 && !b_FD84_11 && !b_FD84_12)) &&
#else
        ((b_FD4C_10 && !b_FD86_0 && !b_FD84_14 && !b_FD86_1 && !b_FD86_2 && !b_FD86_3) ||
         (!b_FD4C_10 && !b_FD84_15 && !b_FD84_13 && !b_FD84_10 && !b_FD84_11 && !b_FD84_12)) &&
        !b_FD06_7 &&
#endif
        !b_FD88_13 && !b_FD8A_4 && !b_FD8A_5 && !b_FD8A_6 && !b_FD8A_7 &&
        !b_FD8A_8 && !b_FD8A_9 && !b_FD88_14 && !b_FD88_15 && !b_FD8A_0 &&
        !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3 && !b_FD94_4 && !b_FD7E_11) {
        if (b_FD38_13 && w_FA48 < c_4869A && v_C424 > c_483DB && v_C425 < c_48385 &&
            b_FD38_10 && b_FD38_11 && !(b_FD5C_3 && b_FD5C_2) &&
            !b_FD84_6 && !b_FD84_2 && !b_FD8A_14 && !b_FD8A_15 &&
#if SW_GEN >= 0x0110C6
            !b_FD06_7 &&
#endif
            !b_FD8E_11 && !b_FD8E_15 && b_FD6C_12 &&
#if SW_GEN >= 0x0110C6
            ((b_FD4C_10 && !b_FD86_6 && !b_FD86_7 && !b_FD86_11 && !b_FD86_0) ||
             (!b_FD4C_10 && !b_FD86_4 && !b_FD86_5 && !b_FD86_9 && !b_FD84_15)))
#else
            ((b_FD4C_10 && !b_FD86_6 && !b_FD86_7 && !b_FD86_11) ||
             (!b_FD4C_10 && !b_FD86_4 && !b_FD86_5 && !b_FD86_9)))
#endif
        {
            if (b_FD3C_2) {
                if ((uint8)(p->bD1 - p->bBE) >= c_48299)
                    goto do_run;
                return;
            }
            if ((uint8)(p->bD1 - p->bBE) < c_48298)
                return;
            do_run: {
                p->bBE = p->bD1;
                f_60882((uint16)c_48D96, v_C42E);
                hi = f_609A4((uint16)c_4DFE9);
                lo = f_609A4((uint16)c_4DFEF);
                if (((v_FA45 > c_482B7 || w_FA22 > c_486F0) && lo < v_FA45 && hi > v_FA45) ||
                    (v_FA45 < c_482B6 && w_FA22 < c_486EE)) {
                    b_FD38_3 = 1;
                    if (b_FD50_2 && w_E252 > 0)
                        k = c_483A1;
                    else if (b_FD3C_2)
                        k = c_483A0;
                    else
                        k = c_4839F;
                    if ((v_FA45 > c_482B7 || w_FA22 > c_486F0) && lo < v_FA45 && hi > v_FA45) {
                        fac = f_31620(p, p->w1E, k);
                        goto upd;
                    }
                    goto do_315d2;
                }
                b_FD38_3 = 0;
                return;
            }
            return;
        }
        b_FD38_3 = 0;
        p->bBE = p->bD1;
        return;
    do_315d2:
        fac = f_315D2(p, k);
        goto upd;
    } else {
        b_FD38_3 = 0;
        p->bBE = p->bD1;
        fac = f_6085A(f_60174(0x8000, add_s16_sat(p->w14, p->w16 + 0x8000)), c_4866A, c_48668);
        p->w16 = 0x8000;
        p->w10 = 0x8000;
        p->w14 = 0;
    }
upd:
    p->w6 = f_3171C(p->w6, fac);
    p->w8 = f_3171C(p->w8, fac);
    p->w1E = f_3171C(p->w1E, fac);
    p->w1C = f_3171C(p->w1C, fac);
}

extern bit b_FD4C_8;
extern uint16 w_E33C, w_E426, w_E3A2, w_E3A0, w_E48C, w_E48A;
extern uint8 v_E1D4, v_E1D5, v_E1D6, v_E1D7;

void f_33DAE(void) /* 0110C6: 0x33DAE */
{
    if (!b_FD4C_8 && (w_E33C & 2) == 0 && (w_E426 & 2) == 0 &&
        !w_E3A2 && !w_E3A0 && !w_E48C && !w_E48A) {
        v_E1D4 = 0;
        v_E1D5 = 0;
        v_E1D6 = 0;
        v_E1D7 = 0;
    }
}
