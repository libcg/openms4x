/*
 * idle_adapt.c - MS42 idle air adaptation update & clamping (f_2AFD4)
 */
#include "ms42.h"

extern uint8  v_C424, v_C442, v_CE4E;
extern sint16 s_E146, s_E14E;
extern uint16 w_E182;

extern const uint8 c_48169, c_483A9;

extern bit b_FD06_7, b_FD06_12, b_FD3C_2, b_FD5C_2, b_FD5C_3, b_FD7E_11;
extern bit b_FD84_4, b_FD84_6, b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3;
extern bit b_FD88_13, b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3, b_FD8A_4, b_FD8A_5, b_FD8A_6, b_FD8A_7;
extern bit b_FD8A_8, b_FD8A_9, b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_0, b_FD8C_1, b_FD94_4;

extern sint16 f_60148(sint16 a, sint16 b);                  /* 0110C6: 0x60148 */
extern sint16 f_6030E(sint16 a, uint16 b);                  /* 0110C6: 0x6030E */
extern sint16 f_604AE(sint16 a, uint16 b);                  /* 0110C6: 0x604AE */

/* Update idle air adaptation value from the integrator residual when all
 * enable conditions are met and no inhibiting faults are active. */
sint16 f_2AFD4(sint16 val, sint16 lo, sint16 hi, volatile uint8 min_t) /* 0110C6: 0x2AFD4 */
{
    if (!(b_FD5C_3 && b_FD5C_2) && !b_FD06_12 && !b_FD84_6 && !b_FD06_7 &&
        !b_FD84_10 && !b_FD84_11 && !b_FD84_12 && !b_FD86_1 && !b_FD86_2 &&
        !b_FD86_3 && !b_FD84_15 && !b_FD86_0 && !b_FD84_13 && !b_FD84_14 &&
        !b_FD88_14 && !b_FD88_15 && !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 &&
        !b_FD8A_3 && min_t < v_C424 && v_C424 < c_483A9 && v_C442 == 0 &&
        !b_FD84_4 && !b_FD8C_1 && !b_FD88_13 && w_E182 == 0 &&
        !b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0 && !b_FD94_4 && !b_FD7E_11 &&
        !b_FD8A_4 && !b_FD8A_5 && !b_FD8A_6 && !b_FD8A_7 && !b_FD8A_8 &&
        !b_FD8A_9) {
        val = f_60148(val, f_604AE(s_E146, (uint16)c_48169 << 8));
        if (val < lo)
            val = lo;
        else if (val > hi)
            val = hi;
        if (!b_FD3C_2)
            s_E14E = f_604AE(f_6030E(s_E146, (uint16)v_CE4E << 8) >> 1,
                             (uint16)(0xFF - c_48169) << 8);
    } else if (!b_FD3C_2) {
        s_E14E = f_6030E(s_E146, (uint16)v_CE4E << 8) >> 1;
    }
    s_E146 = 0;
    return val;
}
