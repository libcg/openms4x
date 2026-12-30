/* idle_air.c - MS42 idle air-mass target, ramp, and AC/load compensation (f_2A41C). */
#include "ms42.h"

extern uint16 f_60174(uint16 a, sint16 b);                      /* 0110C6: 0x60174 */
extern uint16 f_601AE(uint16 a, uint16 b);                      /* 0110C6: 0x601AE */
extern uint16 f_60204(uint16 a, uint16 b);                      /* 0110C6: 0x60204 */
extern uint16 f_60220(uint16 a, uint16 b);                      /* 0110C6: 0x60220 */
extern uint16 f_60578(uint16 a, uint16 b);                      /* 0110C6: 0x60578 */
extern uint16 f_605F6(uint16 a, uint16 b);                      /* 0110C6: 0x605F6 */
extern uint16 f_60642(uint16 a, uint16 b);                      /* 0110C6: 0x60642 */
extern void f_60882(const uint8 *ax, uint8 x);                  /* 0110C6: 0x60882 */
extern void f_608CA(const uint8 *ax, uint8 x);                  /* 0110C6: 0x608CA */
extern void f_60916(const uint16 *ax, uint16 x);                /* 0110C6: 0x60916 */
extern void f_6095A(const uint16 *ax, uint16 x);                /* 0110C6: 0x6095A */
extern uint16 f_609D8(const uint16 *tbl);                       /* 0110C6: 0x609D8 */
extern uint16 f_60AA4(const uint16 *tbl);                       /* 0110C6: 0x60AA4 */

extern const uint8 c_4838B;
extern const uint16 c_484AC, c_487B8, c_487BE, c_487C0, c_487C6, c_487C8;
extern const uint8 c_488C3[], c_48A7B[], c_48C35[], c_48CF9[];
extern const uint8 c_48D0F[], c_48D18[], c_48D29[], c_48D2C[];
extern const uint16 c_491B6[], c_4941E[], c_49428[], c_49436[], c_49480[];
extern const uint16 c_49B6A[], c_4B8A6[], c_4B91E[], c_4B92E[], c_4B98E[];
extern const uint16 c_4B9EE[], c_4BA0E[], c_4BA16[], c_4BAA6[];
extern const uint16 c_4BCA6[], c_4BCAE[], c_4BD92[];

extern uint8 v_C424, v_C425, v_C42E, v_C439, v_C442;
extern uint8 v_CE41, v_CE51, v_CE52;
extern uint16 w_CE58;
#if SW_GEN < 0x0110C6
#if SW_GEN >= 0x0110AB
extern uint8 v_E07D;
#define IDLE_ALT_LOAD v_E07D
#else
extern uint8 v_E01B;
#define IDLE_ALT_LOAD v_E01B
#endif
#endif
extern uint16 w_E106, w_E116, w_E11C, w_E11E, w_E120;
extern uint16 w_E122, w_E124, w_E126, w_E128, w_E12A;
extern uint16 w_E130, w_E136, w_E138, w_E13A, w_E13C;
extern sint16 s_E108, s_E132, s_E134, s_E142, s_E148, s_E14A, s_E14C;
extern sint16 s_E152, s_E15A, s_E15C;
extern uint16 w_E15E, w_E160, w_E164, w_E16C, w_E182, w_E18A, w_E190;
extern sint16 s_E19A;
extern uint16 w_FA22;
extern uint8 v_FA65;
extern uint16 w_FD42;

extern bit b_FD02_14, b_FD04_0, b_FD12_12;
extern bit b_FD3C_1, b_FD3C_2, b_FD3C_4, b_FD3C_5;
extern bit b_FD40_5;
extern bit b_FD42_6, b_FD42_8, b_FD42_10, b_FD42_12;
#if SW_GEN >= 0x0110AB
extern bit b_FD42_9, b_FD42_11;
#define B_IDLE_AC_PREV   b_FD42_9
#define B_IDLE_DASH_PREV b_FD42_11
#else
extern bit b_FD34_9, b_FD34_11;
#define B_IDLE_AC_PREV   b_FD34_9
#define B_IDLE_DASH_PREV b_FD34_11
#endif
extern bit b_FD46_3, b_FD46_4;
extern bit b_FD62_9, b_FD62_10;
extern bit b_FDA8_0;

/* Compute ramped idle air-mass target, load compensations, and dashpot/AC reserve. */
void f_2A41C(void) /* 0110C6: 0x2A41C */
{
    uint16 tgt;
    sint16 stmp;
    uint16 tmp, base;

    if (!b_FD3C_1) {
        switch (w_FD42 & 0x0141) {
        case 0x0040:
            base = w_E126;
            break;
        case 0x0001:
            base = f_601AE(w_E122, w_E12A);
            break;
        case 0x0041:
            base = f_601AE(w_E126, w_E12A);
            break;
        case 0x0101:
            if (v_C442 == 0) {
                base = w_E124;
            } else {
                f_60882(c_48CF9, v_C442);
                f_6095A(c_4941E, w_CE58 - 0x8000);
                base = f_60220(w_E124, f_60AA4(c_4B8A6));
            }
            break;
        case 0x0141:
            if (v_C442 == 0) {
                base = w_E128;
            } else {
                f_60882(c_48CF9, v_C442);
                f_6095A(c_4941E, w_CE58 - 0x8000);
                base = f_60220(w_E128, f_60AA4(c_4B8A6));
            }
            break;
        default:
            base = w_E122;
            break;
        }
    } else {
        base = 0;
    }

#if SW_GEN >= 0x0110AB
    if (!b_FD42_8)
        s_E142 = s_E148 >> 2;
    else
        s_E142 = s_E14A >> 2;
    base = f_60174(base, s_E142);
#endif

    if (!b_FD42_8 && B_IDLE_AC_PREV && b_FD42_6 && !b_FD42_10) {
        if (base < w_E116)
            s_E152 = -w_E15E;
        else
            s_E152 = c_487BE;
    } else if (b_FD42_8 && !B_IDLE_AC_PREV && b_FD42_6 && !b_FD42_10) {
        s_E152 = w_E160 + c_487BE;
    } else if (b_FD42_8 && !B_IDLE_AC_PREV && !b_FD42_6 && b_FD42_10) {
        if (base >= w_E116)
            s_E152 = w_E160;
        else
            s_E152 = -c_487BE;
    } else if (!b_FD42_8 && B_IDLE_AC_PREV && !b_FD42_6 && b_FD42_10) {
        s_E152 = -(w_E15E + c_487BE);
    } else if (b_FD42_8 && !B_IDLE_AC_PREV) {
        if (base >= w_E116) {
            if (s_E152 > 0)
                s_E152 = w_E160 + c_487BE;
            else
                s_E152 = w_E160;
        } else {
            s_E152 = -c_487BE;
        }
    } else if (!b_FD42_8 && B_IDLE_AC_PREV) {
        if (base < w_E116) {
            if (s_E152 < 0)
                s_E152 = -(w_E15E + c_487BE);
            else
                s_E152 = -w_E15E;
        } else {
            s_E152 = c_487BE;
        }
    } else if (b_FD42_6 && !b_FD42_10) {
        if (base >= w_E116) {
            if (s_E152 > 0)
                s_E152 = w_E160 + c_487BE;
            else
                s_E152 = c_487BE;
        } else {
            s_E152 = -w_E15E;
        }
    } else if (!b_FD42_6 && b_FD42_10) {
        if (base < w_E116) {
            if (s_E152 < 0)
                s_E152 = -(c_487BE + w_E15E);
            else
                s_E152 = -c_487BE;
        } else {
            s_E152 = w_E160;
        }
    }

    if (s_E152 != 0) {
        if (s_E152 >= 0) {
            tmp = (uint16)(s_E152 << v_CE51) + w_E116;
            if (tmp < base && tmp > w_E116) {
                w_E116 = tmp;
            } else {
                w_E116 = base;
                s_E152 = 0;
            }
        } else {
            tmp = w_E116 - (uint16)((-s_E152) << v_CE51);
            if (tmp > base && tmp < w_E116) {
                w_E116 = tmp;
            } else {
                w_E116 = base;
                s_E152 = 0;
            }
        }
    } else {
        w_E116 = base;
    }

    w_E106 = w_E116;
    f_60882(c_48D0F, v_C424);
    if (b_FD3C_2 && w_E190 > 0) {
        f_6095A(c_49428, w_E190);
        if (b_FD42_8)
            tgt = f_60AA4(c_4BD92);
        else
            tgt = f_60AA4(c_4B98E);
        w_E106 = f_601AE(w_E106, tgt);
    }

    tmp = v_FA65;
#if SW_GEN < 0x0110C6
    tmp += (uint16)IDLE_ALT_LOAD - 0x0080;
#endif
#if SW_GEN >= 0x0110AB
    if (b_FD3C_2)
        tmp += (uint16)v_CE41 - 0x0080;
#endif
    if (tmp >= 0x8000)
        tmp = 0;
    else if (tmp > 0x0080)
        tmp = 0x0080;

    if (w_E130 != 0 || tmp != 0) {
        f_608CA(c_48C35, (uint8)tmp);
        tgt = f_60AA4(c_4B92E);
#if SW_GEN >= 0x0110AB
        if (tgt >= w_E130 || ((b_FD40_5 || b_FD46_3 || b_FD46_4) && (b_FD3C_5 || b_FD3C_4))) {
#else
        if (tgt >= w_E130) {
#endif
            w_E130 = tgt;
        } else {
            tmp = f_60220(w_E130, f_609D8(c_4B91E) << v_CE51);
            if (tmp <= tgt)
                w_E130 = tgt;
            else
                w_E130 = tmp;
        }
        w_E106 = f_601AE(w_E106, w_E130);
    }

    w_E106 = f_60174(w_E106, s_E134);
    w_E106 = f_60174(w_E106, s_E108);

    if (w_E182 > 0) {
        f_60882(c_48D29, v_C42E);
        f_6095A(c_49480, w_E182);
        w_E106 = f_601AE(w_E106, f_60AA4(c_4BAA6));
    }

    w_E106 = f_60174(w_E106, (sint16)(w_E13A + 0x8000));

    if (b_FD62_9) {
        if (b_FD3C_2)
            f_60882(c_48D2C, (uint8)(w_E16C >> 5));
        else
            f_60882(c_48D2C, v_C42E);
        w_E120 = f_609D8(c_4BCA6);
        if (b_FD62_9 && !b_FD62_10) {
            s_E15C = f_609D8(c_4BCAE) + 0x8000;
            b_FD62_10 = 1;
        } else if (s_E15C != 0) {
            if (s_E15C > 0) {
                stmp = s_E15C - (sint16)(c_487C8 << v_CE51);
                if (stmp > 0)
                    s_E15C = stmp;
                else
                    s_E15C = 0;
            } else {
                stmp = (sint16)(c_487C8 << v_CE51) + s_E15C;
                if (stmp < 0)
                    s_E15C = stmp;
                else
                    s_E15C = 0;
            }
        }
        w_E106 = f_601AE(w_E106, f_60174(w_E120, s_E15C));
    }

    if (w_E13C > 0) {
        if (!b_FD02_14 && (b_FD3C_4 || b_FD3C_5)) {
            if (!b_FD12_12)
#if SW_GEN >= 0x0110AB
                w_E13C = f_60220(w_E13C, c_487C6 << v_CE51);
#else
                w_E13C = f_60220(w_E13C, c_487C6);
#endif
        } else {
            w_E13C = 0;
        }
        w_E106 = f_601AE(w_E106, w_E13C);
    }

    w_E106 = f_60174(w_E106, s_E132);

    if (b_FD04_0) {
        tmp = c_487B8 << v_CE51;
        if (f_60204(w_E136, w_E138) < tmp) {
            w_E138 = w_E136;
        } else if (w_E136 < w_E138) {
            w_E138 -= tmp;
        } else {
            w_E138 += tmp;
        }
        w_E106 = f_601AE(w_E106, w_E138);
    }

    if (b_FDA8_0)
        w_E106 = f_60174(w_E106, s_E19A);

    if (b_FD42_12) {
        f_60882(c_488C3, v_CE52);
        f_608CA(c_48D18, v_C425);
        tgt = f_60AA4(c_4B9EE);
        if (!B_IDLE_DASH_PREV) {
            w_E11E = tgt;
            w_E164 = c_484AC;
        } else {
            if (tgt > w_E11E) {
                tmp = ((uint16)c_4838B << v_CE51) + w_E11E;
                if (tmp < tgt && tmp > w_E11E)
                    w_E11E = tmp;
                else
                    w_E11E = tgt;
            } else {
                tmp = w_E11E - ((uint16)c_4838B << v_CE51);
                if (tmp > tgt && tmp < w_E11E)
                    w_E11E = tmp;
                else
                    w_E11E = tgt;
            }
            if (w_E164 < 0xFFFF) {
                f_60916(c_491B6, w_FA22);
                w_E164 = f_601AE(w_E164, f_609D8(c_49B6A) << v_CE51);
            }
        }
        f_608CA(c_48A7B, v_C439);
        if (b_FD3C_2)
            f_60916(c_49436, w_E16C);
        else
            f_60916(c_49436, w_FA22);
        w_E11C = f_60578(f_60642(f_60174(w_E11E, s_E14C >> 2), f_60AA4(c_4BA16)), w_E164);
        if (!B_IDLE_DASH_PREV) {
            s_E15A = f_609D8(c_4BA0E) + 0x8000;
        } else if (s_E15A != 0) {
            if (s_E15A > 0) {
                stmp = s_E15A - (sint16)(c_487C0 << v_CE51);
                if (stmp > 0)
                    s_E15A = stmp;
                else
                    s_E15A = 0;
            } else {
                stmp = (sint16)(c_487C0 << v_CE51) + s_E15A;
                if (stmp < 0)
                    s_E15A = stmp;
                else
                    s_E15A = 0;
            }
        }
        w_E11C = f_60174(w_E11C, s_E15A);
        w_E11C = f_605F6(w_E11C, w_E18A);
    } else {
        w_E11C = 0;
    }
}
