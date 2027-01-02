/* fuel.c - MS42 fuel trim adaptation and lambda neutral ramp. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern bit b_FD36_4;
extern bit b_FD38_6, b_FD38_7;
extern bit b_FD42_3;
extern bit b_FD4C_10;

#define scratch_bit4        b_FD36_4
#define flag_eol_mode_active b_FD42_3
#define lam_bank_sel        b_FD4C_10

extern uint8 tco;                       /* 0110C6: 0xC424 */
extern uint16 n_engine;                 /* 0110C6: 0xFA22 */

extern const uint8 c_tco_ti_ad_min;     /* 0110C6: 0x483DB */
extern const uint16 c_lam_max;          /* 0110C6: 0x48668 */
extern const uint8 c_4818F;             /* 0110C6: 0x4818F */
extern const uint16 c_crlc_sum_ti_ad_add; /* 0110C6: 0x486CE */
extern const uint16 c_n_ti_ad_add_max;  /* 0110C6: 0x486EE */
extern const uint16 c_ti_ad_add_mmv_dif; /* 0110C6: 0x487DC */
extern const uint16 c_ti_ad_add_max;    /* 0110C6: 0x487DE */
extern const uint16 c_ti_ad_add_min;    /* 0110C6: 0x487E0 */

struct ch59 {
    uint8 pad0[0x10];
    uint16 w10;
    uint8 pad1[0x4E];
    uint16 w60;
    uint8 pad2[0x2C];
    uint16 w8E;
    uint8 pad3[0x39];
    uint8 bC9;
    uint8 pad4[0x0C];
    uint16 wD6;
};

struct ch5d {
    uint8 pad0[0x10];
    uint16 w10;
    uint16 w12;
#if SW_GEN >= 0x0110AB
    uint8 pad1[0xAD];
#else
    uint8 pad1[0xA2];
#endif
    uint8 bC1;
};

struct bank_b {
    uint16 lam_old;
    uint8 pad0[0x12];
    uint16 m_14;
    uint16 m_16;
#if SW_GEN >= 0x0110AB
    uint8 pad1[0xD2];
#else
    uint8 pad1[0xBA];
#endif
};

extern struct bank_b bank_b_arr[2];     /* 0110C6: 0xE342 */
#define BANK_B(i) (bank_b_arr[i])

/* Update additive fuel trim c using weighted error a, gain k, and bank record p. */
uint16 ti_ad_add_update(uint16 a, uint8 k, uint16 c, struct ch59 *p) /* 0110C6: 0x314B6 */
{
    uint16 v;
    uint16 m;
    m = muldiv_u16_sat(p->w60, n_engine, c_n_ti_ad_add_max);
    a += OFS16_ZERO;
    if (a > S16_MAX) {
        a = -a;
        v = mulfrac_u16(a, (uint16)k << 8);
        c = sub_u16_sat(c, mulfrac_u16(v, m));
        if (c < c_ti_ad_add_min)
            c = c_ti_ad_add_min;
#if SW_GEN >= 0x0110AB
        else if (b_FD38_6 && p->wD6 <= c_crlc_sum_ti_ad_add)
            p->wD6 += k;
#else
        else if (b_FD38_6 && p->bC9 < c_4818F)
            p->bC9++;
#endif
    } else {
        v = mulfrac_u16(a, (uint16)k << 8);
        c = add_u16_sat(c, mulfrac_u16(v, m));
        if (c > c_ti_ad_add_max)
            c = c_ti_ad_add_max;
#if SW_GEN >= 0x0110AB
        else if (b_FD38_6 && p->wD6 <= c_crlc_sum_ti_ad_add)
            p->wD6 += k;
#else
        else if (b_FD38_6 && p->bC9 < c_4818F)
            p->bC9++;
#endif
    }
#if SW_GEN >= 0x0110AB
    if (p->wD6 < 0xFFFF && p->wD6 > c_crlc_sum_ti_ad_add) {
#else
    if (p->bC9 == c_4818F) {
#endif
        if (absdiff_u16(p->w10, p->w8E) > c_ti_ad_add_mmv_dif)
            b_FD38_7 = 0;
        else
            b_FD38_7 = 1;
#if SW_GEN >= 0x0110AB
        p->wD6 = 0xFFFF;
#else
        p->bC9++;
#endif
    }
    return c;
}

/* Scale and clamp additive fuel trim for engine speed n. */
void ti_ad_add_limit(struct ch5d *p, uint16 n) /* 0110C6: 0x33646 */
{
    sint16 v;
    if (n > 0) {
        if (tco >= c_tco_ti_ad_min)
            v = p->w10 + OFS16_ZERO;
        else
            v = mulfrac_s16(p->w10 + OFS16_ZERO, (uint16)p->bC1 << 8);
        if (v > 0) {
            p->w12 = muldiv_u16_sat(v, c_n_ti_ad_add_max, n);
            if (p->w12 >= c_lam_max + OFS16_ZERO)
                p->w12 = c_lam_max + OFS16_ZERO;
        } else {
            v = -v;
            p->w12 = muldiv_u16_sat(v, c_n_ti_ad_add_max, n);
            if (p->w12 >= c_lam_max + OFS16_ZERO)
                p->w12 = c_lam_max + OFS16_ZERO;
            p->w12 = -p->w12;
        }
        if (flag_eol_mode_active && n < c_n_ti_ad_add_max)
            p->w12 = clamp_s16(p->w12, c_ti_ad_add_min + OFS16_ZERO, c_ti_ad_add_max + OFS16_ZERO);
    }
}

/* Ramp lambda trim word *p toward neutral 0x8000 by step k. */
void fuel_lam_trim_ramp_neutral(uint16 *p, uint16 k) /* 0110C6: 0x33836 */
{
    if (*p > 0x8000) {
        *p = sub_u16_sat(*p, k);
        if (*p <= 0x8000) {
            *p = 0x8000;
            scratch_bit4 = 0;
            if (lam_bank_sel) {
                BANK_B(1).lam_old = BANK_B(1).m_16 = BANK_B(1).m_14 = 0x8000;
            } else {
                BANK_B(0).lam_old = BANK_B(0).m_16 = BANK_B(0).m_14 = 0x8000;
            }
        }
    } else if (*p < 0x8000) {
        *p = add_u16_sat(*p, k);
        if (*p >= 0x8000) {
            *p = 0x8000;
            scratch_bit4 = 0;
            if (lam_bank_sel) {
                BANK_B(1).lam_old = BANK_B(1).m_16 = BANK_B(1).m_14 = 0x8000;
            } else {
                BANK_B(0).lam_old = BANK_B(0).m_16 = BANK_B(0).m_14 = 0x8000;
            }
        }
    } else
        scratch_bit4 = 0;
}

extern uint16 ti_ad_add_update(uint16 a, uint8 k, uint16 c, struct ch59 *p); /* 0110C6: 0x314B6 */
extern uint16 fuel_adapt_ratio_scale(uint16 *p);            /* 0110C6: 0x3174E */

/* Step additive fuel trim and return its change
 * (counterpart of MS43 ti_ad_add_step). */
uint16 f_315D2(uint16 *p, uint8 b) /* 0110C6: 0x315D2 */
{
    uint16 d, n;
    p[8] = ti_ad_add_update(p[15], b, p[8], p);
    ti_ad_add_limit(p, n_engine);
    n = fuel_adapt_ratio_scale(p);
    d = p[10] - n + OFS16_ZERO;
    p[10] = n;
    return d;
}

extern uint8 v_C1A6, v_C424, v_E5CC, v_E56A, v_E56B;
extern uint8 v_E5BB;
extern const uint8 c_483B0, c_4822A;
extern const uint8 c_488C8[], c_48E10[], c_48E1C[], c_488E7[];
extern const uint8 c_4E523[], c_4E517[], c_4D043[], c_4CF27[];
extern const uint16 c_4C48A[], c_4CB6A[], c_49114[];
extern uint16 w_FA36, w_E1F4, w_FC32;
extern bit b_FD4A_5, b_FD4A_7, b_FD08_6;
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern void f_60882(uint16 tab, uint8 x);
extern void f_608CA(uint16 tab, uint8 x);
extern uint8 f_609A4(uint16 curve);
extern uint16 f_609D8(uint16 curve);
extern uint16 f_6095A(uint16 tab, uint16 x);
extern uint8 f_60A0C(uint16 map);
extern uint16 f_60658(uint16 a, uint16 b);
extern uint16 mulfrac_u16(uint16 a, uint16 b);
extern uint16 f_605F6(uint16 a, uint16 b);
extern uint8 f_60188(uint8 a, sint8 b);
extern uint8 f_6085A(uint8 x, uint8 lo, uint8 hi);

/* Fuel injection quantity correction and output. */
void f_70042(void) /* 0110C6: 0x70042 */
{
    uint16 v;

    if (v_C1A6 < 0xFF && sub_u8_sat(v_C1A6, c_483B0) <= v_C424) {
        b_FD4A_5 = 1;
        b_FD4A_7 = 1;
    } else {
        b_FD4A_5 = 0;
        b_FD4A_7 = 0;
    }
    if (b_FD4A_5) {
        f_60882((uint16)c_488C8, v_C424);
        v = f_609A4((uint16)c_4E523);
    } else
        v = 0xFF;
    if (b_FD08_6)
        v *= c_4822A;
    else
        v <<= 8;
    f_60882((uint16)c_48E10, (uint8)(w_FA36 >> 8));
    v = f_60658(v, (uint16)f_609A4((uint16)c_4E517) << 1);
    f_60882((uint16)c_48E1C, (uint8)(w_FA36 >> 8));
    w_E1F4 = f_609D8((uint16)c_4C48A);
    f_60882((uint16)c_488C8, v_C424);
    w_FC32 = f_605F6(f_605F6(mulfrac_u16(f_609D8((uint16)c_4CB6A), v), w_E1F4), (uint16)v_E5CC << 8);
    v_E56A = f_609A4((uint16)c_4D043);
    f_60882((uint16)c_488E7, 0);
    f_6095A((uint16)c_49114, w_FC32);
    v_E56B = f_6085A(f_60188(f_60A0C((uint16)c_4CF27), (sint8)(uint8)v_E5BB), 1, 0x72);
}

extern const uint8 c_48D3D[], c_4E683[], c_4E67B[], c_4E673[], c_4E075[];
extern const uint16 c_494C2[], c_49550[], c_492E6[], c_4AFA0[], c_4BD12[];
extern void f_60916(uint16 tab, uint16 x);
extern uint16 f_60AA4(uint16 map);
extern uint8 v_C424, v_C19A, v_C19B, v_C19C, v_C19D;
extern uint16 w_D31E, w_FA4E, w_E13A;

/* Look up the fuel correction tables. */
void f_2DB92(void) /* 0110C6: 0x2DB92 */
{
    f_60882((uint16)c_48D3D, v_C424);
    f_6095A((uint16)c_494C2, w_D31E);
    v_C19A = f_60A0C((uint16)c_4E683);
    f_60916((uint16)c_49550, w_D31E);
    v_C19B = f_609A4((uint16)c_4E67B);
    v_C19C = f_609A4((uint16)c_4E673);
    v_C19D = f_609A4((uint16)c_4E075);
    f_60916((uint16)c_492E6, w_D31E);
    w_FA4E = f_609D8((uint16)c_4AFA0);
    f_60882((uint16)c_48D3D, v_C424);
    f_6095A((uint16)c_494C2, w_D31E);
    w_E13A = f_60AA4((uint16)c_4BD12);
}


extern uint16 w_FCB6, w_FCB8, w_FCA2, w_FCA0, w_FCA6, w_FCA4, w_CE7A, w_CE7C;
extern uint16 c_4870A, c_48730, c_4872E, c_4872C, c_4872A;
extern uint8 v_C2F9, v_C2FA, v_C2F5, v_C2F6, v_C2F7, v_C2F8;
extern uint16 f_60536(uint16 a, uint16 b);  /* 0110C6: 0x60536 */

/* Scale the pedal and throttle ADC values and update their counters. */
void f_3A1B2(void) /* 0110C6: 0x3A1B2 */
{
    uint16 a, b;

    b = w_FCB6 & 0x03FF;
    a = w_FCB8 & 0x03FF;
    if (b > 0x02FF)
        w_CE7A = 0xFF80;
    else
        w_CE7A = b << 7;
    if (a > 0x02FF)
        w_CE7C = 0xFF80;
    else
        w_CE7C = a << 7;
    b = f_60536(w_FCA2 & 0x03FF, c_4870A);
    a = f_60536(w_FCA0 & 0x03FF, c_4870A);
    if (b > c_48730 || a < c_4872E) {
        v_C2F9++;
        v_C2F5 = b >> 8;
        v_C2F6 = a >> 8;
    } else
        v_C2F9--;
    b = f_60536(w_FCA6 & 0x03FF, c_4870A);
    a = f_60536(w_FCA4 & 0x03FF, c_4870A);
    if (b > c_4872C || a < c_4872A) {
        v_C2FA++;
        v_C2F7 = b >> 8;
        v_C2F8 = a >> 8;
    } else
        v_C2FA--;
}
