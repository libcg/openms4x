/*
 * rpm_calc.c - MS42 cylinder-segment engine speed & acceleration calculator (f_75658)
 */
#include "ms42.h"

extern uint8  v_C428, v_C429, v_C42A, v_C42B, v_C42C, v_C42D, v_C42E, v_C42F, v_C430;
extern uint8  v_C618, v_E52C;
extern uint16 w_E27A, w_E27C[];
extern uint16 w_FA12[], w_FA1E, w_FA20, w_FA22;
extern uint16 w_FB80, w_FB82, w_FBC2;
extern uint32 vl_FB80;                  /* 0110C6: 0xFB80 */

extern volatile uint16 ONES_FF1E;
extern const uint8 c_5037F[];

extern bit b_FD22_13, b_FD70_0;

extern uint16 f_607D0(uint32 v, uint16 n);                  /* 0110C6: 0x607D0 */
extern uint32 f_607BA(uint32 v, uint16 n);                  /* 0110C6: 0x607BA */
extern uint16 div_u32_u16_sat(uint32 a, uint16 b);          /* 0110C6: 0x603C4 */
extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern sint16 f_603DE(uint16 a, sint16 diff, uint16 scale); /* 0110C6: 0x603DE */
extern sint16 clamp_s16(sint16 v, sint16 lo, sint16 hi);    /* 0110C6: 0x60846 */

/* Update firing-order cylinder ring, segment RPM, half-rev sums, and speed gradient. */
void f_75658(void) /* 0110C6: 0x75658 */
{
    uint16 idx;
    uint32 acc;

    v_C428 = v_E52C;
    idx = v_C428;
    v_C429 = c_5037F[idx];
    v_C42A = c_5037F[idx + 1];
    v_C42B = c_5037F[idx + 2];
    v_C42C = c_5037F[idx + 3];
    v_C42D = c_5037F[idx + 4];

    if (v_C428 == 0)
        b_FD22_13 ^= 1;

    if (b_FD22_13)
        v_C618 = v_C428 + 6;
    else
        v_C618 = v_C428;

    if (w_FB82 != 0) {
        idx = 16 - _prior(w_FB82);
        w_FA22 = div_u32_u16_sat(f_607BA(0x004C4B40UL, idx), f_607D0(vl_FB80, idx));
        w_FA12[v_C428] = ONES_FF1E;
    } else {
        w_FA22 = div_u32_u16_sat(0x004C4B40UL, w_FB80);
        w_FA12[v_C428] = w_FB80;
    }

    if (w_FA22 > 0x1FE0)
        v_C42E = 0xFF;
    else
        v_C42E = (uint8)(w_FA22 >> 5);

    {
        uint16 prev = w_E27A;
        w_E27C[v_C42C] = prev;
        w_E27A = w_FBC2;
    }
    v_C430 = v_C42F;

    acc = w_FA12[idx];
    acc += w_FA12[v_C42D];
    acc += w_FA12[v_C42C];
    if (acc > 0xFFFFUL)
        w_FA1E = 0xFFFF;
    else
        w_FA1E = (uint16)acc;

    acc = w_FA12[v_C42B];
    acc += w_FA12[v_C42A];
    acc += w_FA12[v_C429];
    if (acc > 0xFFFFUL)
        w_FA20 = 0xFFFF;
    else
        w_FA20 = (uint16)acc;

    acc = (uint32)((w_FA1E >> 1) + (w_FA20 >> 1));
    idx = (uint16)f_601CC(w_FA20, w_FA1E);
    v_C42F = (uint8)clamp_s16(
        f_603DE(
            div_u32_u16_sat(
                f_607BA((uint32)div_u32_u16_sat(0x07270E00UL, w_FA1E) * 0x7A12U, 5),
                w_FA20),
            (sint16)idx,
            (uint16)acc),
        -128,
        127);
    b_FD70_0 = 1;
}
