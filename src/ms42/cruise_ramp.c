/* cruise_ramp.c - MS42 cruise-control / speed-limiter state machine & torque ramp (f_11F1C). */
#include "ms42.h"

extern uint16 f_60000(sint16 v);                        /* 0110C6: 0x60000 */
extern uint8 f_6019E(uint8 a, uint8 b);                 /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern sint16 f_601CC(uint16 a, uint16 b);              /* 0110C6: 0x601CC */
extern uint16 f_60220(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern uint8 f_603AA(uint16 a, uint16 b);               /* 0110C6: 0x603AA */
extern uint8 f_605EC(uint8 a, uint8 b);                 /* 0110C6: 0x605EC */
extern uint16 f_605F6(uint16 a, uint16 b);              /* 0110C6: 0x605F6 */
extern void f_60882(const void *ax, uint8 v);           /* 0110C6: 0x60882 */
extern void f_608CA(const void *ax, uint8 v);           /* 0110C6: 0x608CA */
extern void f_60916(const void *ax, uint16 v);          /* 0110C6: 0x60916 */
extern uint8 f_609A4(const void *tbl);                  /* 0110C6: 0x609A4 */
extern uint16 f_60AA4(const void *map);                 /* 0110C6: 0x60AA4 */

extern bit b_FD14_5, b_FD14_6;
extern bit b_FD64_0, b_FD64_1, b_FD64_2, b_FD64_10;

extern uint8 v_C376, v_C42E;
extern uint8 v_CE65, v_CE66, v_CE67, v_CE69, v_CE6D, v_CE74;
extern uint16 w_E0A4;
extern uint16 w_E1A6, w_E1A8, w_E1AC, w_E1AE, w_E1B0;
extern sint16 s_E1B4;                                   /* 0110C6: 0xE1B4 */
extern sint16 s_E1B8;                                   /* 0110C6: 0xE1B8 */
extern uint16 w_E1BE, w_E1C0;
extern uint16 w_FA5C;

extern const sint16 c_48126, c_48128;
extern const uint8 c_4813A, c_4834E, c_48425, c_48426, c_48428;
extern const uint16 c_48448[], c_4844A, c_4844C[], c_4844E, c_48450, c_48452, c_4880E;
extern const uint8 c_48896[], c_4889A[], c_488D1[], c_490F6[];
extern const uint8 c_499A6[], c_499B8[];
extern const uint8 c_4CEF6[], c_4CEFB[], c_4CF08[], c_4CF0D[];
extern const uint8 c_4E8D5[], c_4E8DA[], c_4E8DF[];

/* Cruise-control / speed-limiter state machine and torque ramp controller. */
void f_11F1C(void) /* 0110C6: 0x11F1C */
{
    uint8 prev_state;
    uint8 fac;

    prev_state = v_CE6D;
    if (v_CE69 == 0 || b_FD64_0 || b_FD64_2 || v_CE69 == 1) {
        v_CE6D = 0;
    } else if (v_CE6D == 0) {
        if (v_CE69 == 2 || v_CE69 == 4) {
            w_E1A8 = w_E1A6 = w_FA5C;
#if SW_GEN >= 0x0110AB
            if (c_4834E != 0) {
                v_CE6D = 1;
                b_FD14_5 = 1;
                b_FD14_6 = 1;
            } else {
                v_CE6D = 3;
                b_FD14_5 = 0;
                b_FD14_6 = 0;
            }
#else
            v_CE6D = 3;
            b_FD14_5 = 0;
#endif
        } else if (v_CE69 == 5) {
            w_E1A6 = w_FA5C;
            v_CE6D = 4;
            b_FD14_5 = 1;
#if SW_GEN >= 0x0110AB
            b_FD14_6 = 0;
#endif
        }
    } else if (b_FD14_5) {
        if (v_CE6D == 4) {
            if (v_CE69 == 2) {
                v_CE6D = 3;
                b_FD14_5 = 0;
            } else if (v_CE69 == 3 && !b_FD64_1) {
                w_E1A8 = w_FA5C;
                v_CE6D = 5;
            }
#if SW_GEN >= 0x0110AB
        } else if (b_FD14_6 && (v_CE69 == 2 || v_CE69 == 4)) {
            if (v_CE74 >= c_4834E) {
                b_FD14_6 = 0;
                v_CE6D = 3;
                b_FD14_5 = 0;
            }
        } else {
            b_FD14_6 = 0;
#else
        } else {
#endif
            if (v_CE69 == 2) {
                if (b_FD64_10) {
                    w_E1A8 = f_601AE(w_E1A8, 0x0080);
                    if (w_E1A8 > w_E1B0)
                        w_E1A8 = w_E1B0;
                    if (f_60000(s_E1B4) >= ((uint16)c_48428 << 4))
                        v_CE6D = 2;
                    else if (v_CE6D == 1)
                        w_E1A6 = w_E1A8;
                    b_FD64_10 = 0;
                }
            } else if (v_CE69 == 3) {
                if (b_FD64_10) {
                    w_E1A8 = f_60220(w_E1A8, 0x0080);
                    if (w_E1A8 < c_4880E)
                        w_E1A8 = c_4880E;
                    if (f_60000(s_E1B4) >= ((uint16)c_48428 << 4))
                        v_CE6D = 2;
                    else if (v_CE6D == 1)
                        w_E1A6 = w_E1A8;
                    b_FD64_10 = 0;
                }
            } else if (v_CE69 == 4) {
                v_CE6D = 3;
                b_FD14_5 = 0;
            } else if (v_CE69 == 6) {
                v_CE6D = 5;
                b_FD14_5 = 0;
            } else if (w_E1A8 > w_E1B0) {
                w_E1A8 = w_E1B0;
                v_CE6D = 4;
            }
        }
    } else {
        if (v_CE6D == 3) {
            if (v_CE69 != 4 && v_CE69 != 2) {
                w_E1A8 = w_FA5C;
                b_FD14_5 = 1;
            }
        } else if (v_CE6D == 5) {
            if (v_CE69 != 6) {
                if (w_FA5C < c_4880E)
                    w_E1A8 = c_4880E;
                else
                    w_E1A8 = w_FA5C;
                b_FD14_5 = 1;
            }
        } else {
            b_FD14_5 = 1;
        }
    }

    if (prev_state != v_CE6D) {
        w_E1C0 = w_E1BE;
        v_CE67 = 0;
    }
    v_CE66 = 0x80;
    v_CE65 = 0xFF;
    s_E1B8 = 0;
    if (v_CE6D == 0) {
        if (!b_FD64_2)
            w_E1A6 = 0;
        v_CE67 = 0;
        v_CE74 = 0;
        return;
    }
    if (v_CE6D == 1) {
        v_CE67 = 0;
        if (v_CE74 < 0xFF)
            v_CE74++;
        return;
    }
    s_E1B8 = f_601CC(w_E1A6, w_E1A8);
    switch (v_CE6D) {
    case 4: goto ramp_st4;
    case 3:
        w_E1AE = c_4844C[0];
#if SW_GEN >= 0x0110C6
        f_60882(c_48896, v_C42E);
        f_608CA(c_4889A, w_E0A4 >> 8);
        w_E1AC = f_60AA4(c_499A6);
#else
        w_E1AC = c_48448[-1];
#endif
        break;
    case 2:
        w_E1AE = c_4844E;
        w_E1AC = c_48448[0];
        break;
    case 5:
        w_E1AE = c_48450;
        w_E1AC = c_4844A;
        break;
    ramp_st4:
        w_E1AE = c_48452;
#if SW_GEN >= 0x0110C6
        f_60882(c_48896, v_C42E);
        f_608CA(c_4889A, w_E0A4 >> 8);
        w_E1AC = f_60AA4(c_499B8);
#else
        w_E1AC = c_4844C[-1];
#endif
        break;
    }
    f_60882(c_488D1, v_CE67);
    switch (v_CE6D) {
    case 5:
        if (v_C376 == 0)
            goto fac_st5_zero;
        v_CE66 = f_609A4(c_4E8D5);
        break;
    case 4:
        v_CE66 = f_609A4(c_4E8DF);
        break;
    case 3:
        if (v_C376 == 0)
            v_CE66 = f_609A4(c_4CF0D);
        else
            v_CE66 = f_609A4(c_4CF08);
        break;
    fac_st5_zero:
        v_CE66 = f_609A4(c_4E8DA);
        break;
    }
    if (v_CE6D == 3 || v_CE6D == 4) {
        v_CE65 = f_6019E(c_4813A,
                         f_605EC((uint8)(0xFF - c_4813A),
                                 f_603AA(f_60220(c_48425, w_E1A6 >> 7),
                                         c_48425 - c_48426)));
    }
    if (v_CE6D == 2 || v_CE6D == 4) {
        f_60916(c_490F6, s_E1B8 + 0x8000);
        if (v_CE6D == 4)
            fac = f_609A4(c_4CEFB);
        else
            fac = f_609A4(c_4CEF6);
        v_CE65 = f_605EC(v_CE65, fac);
    }
    if ((b_FD14_5 && w_E1A8 > w_E1A6) || (!b_FD14_5 && v_CE6D == 3)) {
        if (s_E1B4 <= c_48126) {
            if (b_FD14_5 && f_60000(s_E1B8) <= w_E1AE) {
                w_E1AE = w_E1AE >> 2;
                if (f_60000(s_E1B8) > w_E1AE) {
                    w_E1A6 = f_601AE(w_E1A6, w_E1AE);
                } else {
                    w_E1A6 = w_E1A8;
                    v_CE6D = 1;
                }
            } else {
                w_E1A6 = f_601AE(w_E1A6, f_605F6(w_E1AE, (uint16)v_CE66 * (uint16)v_CE65));
                if (w_E1A6 > w_E1B0)
                    w_E1A6 = w_E1B0;
            }
        }
    } else {
        if (s_E1B4 >= c_48128) {
            if (b_FD14_5 && f_60000(s_E1B8) <= w_E1AC) {
                w_E1AC = w_E1AC >> 2;
                if (f_60000(s_E1B8) > w_E1AC) {
                    w_E1A6 = f_60220(w_E1A6, w_E1AC);
                } else {
                    w_E1A6 = w_E1A8;
                    v_CE6D = 1;
                }
            } else {
                w_E1A6 = f_60220(w_E1A6, f_605F6(w_E1AC, (uint16)v_CE66 * (uint16)v_CE65));
                if (w_E1A6 < c_4880E)
                    w_E1A6 = c_4880E;
            }
        }
    }
    if (v_CE67 < 0xFF)
        v_CE67++;
    v_CE74 = 0;
}
