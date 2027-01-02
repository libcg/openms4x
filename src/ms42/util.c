/* util.c - shared MS42 utility and fault-memory helper routines. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* Step p[3] down (b!=0) or up (b==0) by a, clamped to [p[6], p[7]]. */
void lam_ramp_step_clamped(uint16 a, uint8 b, uint16 *p) /* 0110C6: 0x3371A */
{
    if (b) {
        p[3] = sub_u16_sat(p[3], a);
        if (p[3] < p[6])
            p[3] = p[6];
    } else {
        p[3] = add_u16_sat(p[3], a);
        if (p[3] > p[7])
            p[3] = p[7];
    }
}

#if SW_GEN >= 0x0110AB
extern bit b_FD80_15;

/* Initialise a misfire window record from its source limits, once. */
void n_3CECC(uint8 *d, uint8 *s) /* 0110C6: 0x3CECC */
{
    if (!(d[4] & 0x40)) {
        d[4] |= 0x40;
        if (s[2] - s[0] > 0x16) {
            d[0] = add_u8_sat(s[0], 11);
            d[2] = sub_u8_sat(s[2], 11);
        } else
            d[2] = d[0] = (uint16)(*s + s[2]) >> 1;
        if ((d[3] = mul_hi_shr7_u8(s[3], 0x66)) <= (d[1] = mul_hi_shr7_u8(s[1], 0x99)))
            d[3] = d[1] = (uint16)(s[1] + s[3]) >> 1;
        if (b_FD80_15)
            d[4] |= 0x80;
        d[5] = 0x50;
    }
}
#else
extern bit b25_FD5E_3;
extern uint8 v_C248[];

void n_3CECC(uint8 j, uint8 *s) /* 0110C6: 0x3CECC */
{
    uint8 *d = v_C248 + j * 6;
    if (d[2] == 0) {
        d[2] = s[2];
        *d = *s;
        d[3] = s[3];
        d[1] = s[1];
        d[4] |= 2;
    }
    d[4] |= 1;
    if (b25_FD5E_3)
        d[4] |= 0x20;
    else
        d[4] |= 0x10;
}
#endif

extern uint8 n_32;                      /* 0110C6: 0xC42E */
extern uint8 maf_hi8;                   /* 0110C6: 0xFA45 */

/* Expand a fault environment box to include the current engine speed and MAF. */
void flt_env_box_update(uint8 *p) /* 0110C6: 0x1FBAC */
{
    if (p[2] != 0) {
        if (p[2] < n_32)
            p[2] = n_32;
        else if (p[0] > n_32)
            p[0] = n_32;
        if (p[3] < maf_hi8)
            p[3] = maf_hi8;
        else if (p[1] > maf_hi8)
            p[1] = maf_hi8;
    } else {
        uint8 t = n_32;
        p[2] = t;
        p[0] = p[2];
        p[3] = maf_hi8;
        p[1] = p[3];
    }
}

/* Compare the calibration identification bytes with the stored copy. */
extern const uint8 c_48008, c_48009, c_4800A, c_4800B, c_4800C, c_4800D;
extern const uint8 c_50036, c_50037, c_50038, c_50039, c_5003A, c_5003B;
extern const uint8 c_5002C;              /* 0110C6: 0x5002C */
extern bit b_FD04_4;
extern uint16 w_E1DA;                   /* 0110C6: 0xE1DA */

void f_13390(void) /* 0110C6: 0x13390 */
{
    if (c_48008 == c_50036 && c_48009 == c_50037 && c_4800A == c_50038 &&
        c_4800B == c_50039 && c_4800C == c_5003A && c_4800D == c_5003B) {
        b_FD04_4 = 1;
        w_E1DA &= ~0x2000;
    } else if (c_5002C != 0xA8) {
        b_FD04_4 = 1;
        w_E1DA |= 0x2000;
    } else {
        b_FD04_4 = 0;
        w_E1DA |= 0x2000;
    }
}

extern sint32 f_60446(sint32 a, uint16 b);                  /* 0110C6: 0x60446 */
extern sint32 f_60116(sint32 a, sint32 b);                  /* 0110C6: 0x60116 */

/* Weighted interpolation of two signed 32-bit values
 * (counterpart of MS43 lerp_weighted_s32_sat). */
sint32 f_717AA(sint32 a, sint32 b, uint16 c, uint16 d) /* 0110C6: 0x717AA */
{
    return f_60116(f_60446(a, c), f_60446(b, d - c));
}
extern bit b_FD42_3;
extern uint16 w_FC92;                   /* 0110C6: 0xFC92 */
extern uint16 w_FC9E;                   /* 0110C6: 0xFC9E */
extern uint16 w_FC94;                   /* 0110C6: 0xFC94 */
extern uint16 w_FC9C;                   /* 0110C6: 0xFC9C */
extern uint8 v_E3F2;                    /* 0110C6: 0xE3F2 */
extern uint8 v_E403;                    /* 0110C6: 0xE403 */
extern uint8 v_E4DC;                    /* 0110C6: 0xE4DC */
extern uint8 v_E4ED;                    /* 0110C6: 0xE4ED */

/* Sample the four lambda ADC channels into bytes, saturating at 0xFF
 * (counterpart of MS43 lam_adc_channels_sample). */
void f_30000(void) /* 0110C6: 0x30000 */
{
    uint16 t;
    if (b_FD42_3) {
        t = w_FC92 & 0x03FF;
        if (t > 0x00FF)
            v_E3F2 = 0xFF;
        else
            v_E3F2 = t;
        t = w_FC9E & 0x03FF;
        if (t > 0x00FF)
            v_E403 = 0xFF;
        else
            v_E403 = t;
        t = w_FC94 & 0x03FF;
        if (t > 0x00FF)
            v_E4DC = 0xFF;
        else
            v_E4DC = t;
        t = w_FC9C & 0x03FF;
        if (t > 0x00FF)
            v_E4ED = 0xFF;
        else
            v_E4ED = t;
    }
}

/* Return 1 if bounding box p[0..3] encloses box q[0..3] (counterpart of MS43
 * flt_env_box_contains). */
bit f_3CE78(uint8 *p, uint8 *q) /* 0110C6: 0x3CE78 */
{
    return p[0] <= q[0] && p[1] <= q[1] && p[2] >= q[2] && p[3] >= q[3];
}

/* Index of the first even byte, or n when every byte is odd. */
uint16 f_764B0(uint8 *p, uint16 n) /* 0110C6: 0x764B0 */
{
    uint16 i;
    for (i = 0; i < n && (p[i] & 1); i++)
        ;
    return i;
}

/* Index of the first odd byte, or n when every byte is even (counterpart
 * of MS43 first_odd_index). */
uint16 f_76496(uint8 *p, uint16 n) /* 0110C6: 0x76496 */
{
    uint16 i;
    for (i = 0; i < n && !(p[i] & 1); i++)
        ;
    return i;
}

/* Clamp x to the range lo..hi (counterpart of MS43 clamp_u16_bounds). */
uint16 f_6086E(uint16 x, uint16 lo, uint16 hi) /* 0110C6: 0x6086E */
{
    if (x >= hi)
        goto rethi;
    if (x < lo)
        goto retlo;
    return x;
rethi:
    return hi;
retlo:
    return lo;
}

/* Absolute value of a 32-bit signed value (counterpart of MS43 abs_s32). */
sint32 f_6000E(sint32 x) /* 0110C6: 0x6000E */
{
    return x < 0 ? -x : x;
}

/* Clear six bytes at p. */
_near void f_3CF92(uint8 *p) /* 0110C6: 0x3CF92 */
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
}

/* Clear the 28-byte block at C22C and its state bits. */
extern uint8 v_u8_arr_C22C[];
extern bit b_FD80_4, b_FD80_5, b_FD80_6;
_near void f_3CEAC(void) /* 0110C6: 0x3CEAC */
{
    uint8 i;
    uint8 *p;

    p = v_u8_arr_C22C;
    i = 0;
    do {
        *p = 0;
        p++;
        i++;
    } while (i < 28);
    b_FD80_4 = 0;
    b_FD80_5 = 0;
    b_FD80_6 = 0;
}
