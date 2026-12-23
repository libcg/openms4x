/* fuel_adapt.c - fuel: injection time, adaptations, warm-up enrichment, fuel cut (continued).
   Its own translation unit because it calls fuel_adapt_ratio_scale through a different prototype than fuel.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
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

extern /* fuel_adapt_ratio_scale scales p[10] by div_frac_u16_sat, keeping the sign and limiting the size to ABS_LIM (meaning of the scale unknown) */
#define ABS_LIM 0x5000

#define NEG_LIM 0xB000      /* -ABS_LIM as uint16 */
uint16 fuel_adapt_ratio_scale(uint16 *p);

struct ch5a { uint16 w[0x0C]; uint16 w18; uint16 pad1a[VSEL(0x26, 0x24)]; uint16 w66; uint16 pad68[VSEL(0x32, 0x31)]; uint16 wCC; };

extern const uint16 c_crlc_sum_ti_ad_fac; /* 430069: 0x70102 */
extern const uint16 c_ti_ad_fac_max;
extern const uint16 c_ti_ad_fac_min;
extern const uint16 c_ti_ad_fac_mmv_dif; /* 430069: 0x70956 */
extern uint16 n_engine;

extern uint16 sub_u16_sat(uint16 a, uint16 b);

uint16 ti_ad_add_step(uint16 *p, uint8 b) /* 430069: 0x5AA9E; name inferred */
{
    uint16 d, n;
    p[9] = ti_ad_add_update(p[16], b, p[9], p);
    ti_ad_add_limit(p, n_engine);
    n = fuel_adapt_ratio_scale(p);
    d = p[11] - n + OFS16_ZERO;
    p[11] = n;
    return d;
}

uint16 ti_ad_fac_update(struct ch5a *p, uint16 a, uint8 k) /* 430069: 0x5AAEC */
{
    uint16 v;
    uint16 res;
    a += OFS16_ZERO;
    if (a > S16_MAX) {          /* negative as a signed value */
        a = -a;
        v = mulfrac_u16(a, (uint16)k << 8);
        res = sub_u16_sat(p->w18, v);
        if (res < c_ti_ad_fac_min)
            res = c_ti_ad_fac_min;
        else if (p->wCC <= c_crlc_sum_ti_ad_fac)
            p->wCC += k;
        v += OFS16_ZERO;
    } else {
        v = mulfrac_u16(a, (uint16)k << 8);
        res = add_u16_sat(p->w18, v);
        if (res > c_ti_ad_fac_max)
            res = c_ti_ad_fac_max;
        else if (p->wCC <= c_crlc_sum_ti_ad_fac)
            p->wCC += k;
        v = -(OFS16_ZERO + v);
    }
    p->w18 = res;
    if (p->wCC < 0xFFFF && p->wCC > c_crlc_sum_ti_ad_fac) {
        if (absdiff_u16(p->w18, p->w66) > c_ti_ad_fac_mmv_dif)
            b_FDB0_6 = 0;
        else
            b_FDB0_6 = 1;
        p->wCC = 0xFFFF;
    }
    return v;
}

/* Compute scaled fuel adaptation fraction from channel record p[10]. */
uint16 fuel_adapt_ratio_scale(uint16 *p) /* 430069: 0x5AC1A */
{
    uint16 v;
    v = p[10];
    if (v != 0) {
        if (v <= ABS_LIM) {
            v = div_frac_u16_sat(v, p[VSEL(0x9E, 0x9B)]);
            if (v > ABS_LIM)
                v = ABS_LIM;
        } else {
            v = -v;
            v = div_frac_u16_sat(v, p[VSEL(0x9E, 0x9B)]);
            if (v <= ABS_LIM)
                v = -v;
            else
                v = NEG_LIM;
        }
    }
    return v;
}
