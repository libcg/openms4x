/* fuel_adapt.c - MS42 multiplicative fuel trim adaptation and ratio scaling. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern bit b_FD38_6;

extern const uint8 c_48190;               /* 0110C6: 0x48190 */
extern const uint16 c_crlc_sum_ti_ad_fac; /* 0110C6: 0x486D0 */
extern const uint16 c_ti_ad_fac_mmv_dif;  /* 0110C6: 0x487E2 */
extern const uint16 c_ti_ad_fac_max;      /* 0110C6: 0x487E4 */
extern const uint16 c_ti_ad_fac_min;      /* 0110C6: 0x487E6 */

struct ch5a {
    uint8 pad0[0x16];
    uint16 w16;
    uint8 pad1[0x78];
    uint16 w90;
    uint8 pad2[0x38];
    uint8 bCA;
    uint8 pad3[0x0D];
    uint16 wD8;
};

#define ABS_LIM 0x5000
#define NEG_LIM 0xB000

/* Update multiplicative fuel trim factor p->w16 with weighted error a and gain k. */
uint16 ti_ad_fac_update(struct ch5a *p, uint16 a, uint8 k) /* 0110C6: 0x31620 */
{
    uint16 v;
    uint16 res;
    a += OFS16_ZERO;
    if (a > S16_MAX) {
        a = -a;
        v = mulfrac_u16(a, (uint16)k << 8);
        res = sub_u16_sat(p->w16, v);
        if (res < c_ti_ad_fac_min)
            res = c_ti_ad_fac_min;
#if SW_GEN >= 0x0110AB
        else if (p->wD8 <= c_crlc_sum_ti_ad_fac)
            p->wD8 += k;
#else
        else if (p->bCA < c_48190)
            p->bCA++;
#endif
        v += OFS16_ZERO;
    } else {
        v = mulfrac_u16(a, (uint16)k << 8);
        res = add_u16_sat(p->w16, v);
        if (res > c_ti_ad_fac_max)
            res = c_ti_ad_fac_max;
#if SW_GEN >= 0x0110AB
        else if (p->wD8 <= c_crlc_sum_ti_ad_fac)
            p->wD8 += k;
#else
        else if (p->bCA < c_48190)
            p->bCA++;
#endif
        v = -(OFS16_ZERO + v);
    }
    p->w16 = res;
#if SW_GEN >= 0x0110AB
    if (p->wD8 < 0xFFFF && p->wD8 > c_crlc_sum_ti_ad_fac) {
#else
    if (p->bCA == c_48190) {
#endif
        if (absdiff_u16(p->w16, p->w90) > c_ti_ad_fac_mmv_dif)
            b_FD38_6 = 0;
        else
            b_FD38_6 = 1;
#if SW_GEN >= 0x0110AB
        p->wD8 = 0xFFFF;
#else
        p->bCA++;
#endif
    }
    return v;
}

/* Compute scaled fuel adaptation fraction from channel record p[9] / p[0x30]. */
uint16 fuel_adapt_ratio_scale(uint16 *p) /* 0110C6: 0x3174E */
{
    uint16 v;
    v = p[9];
    if (v != 0) {
        if (v <= ABS_LIM) {
            v = div_frac_u16_sat(v, p[0x30]);
            if (v > ABS_LIM)
                v = ABS_LIM;
        } else {
            v = -v;
            v = div_frac_u16_sat(v, p[0x30]);
            if (v <= ABS_LIM)
                v = -v;
            else
                v = NEG_LIM;
        }
    }
    return v;
}
