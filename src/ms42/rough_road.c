/*
 * rough_road.c - MS42 rough-road oscillation & misfire suppression detector (f_2588C)
 */
#include "ms42.h"

extern void f_2587A(void);

struct rr_bf { uint16 b0:1, b1:1, b2:1, b3:2, b5:1, b6:1, b7:1, hi:8; };
extern struct rr_bf s_FAD8;
extern uint16 w_FAD8;

extern uint16 w_E00E;
extern sint16 w_E036, w_E03A, w_E03C, w_E03E, w_FAF2[];
extern uint8  v_E033, v_E034, v_E038, v_E040, v_E041, v_E042, v_E043, v_E044, v_E045, v_E046, v_E048;
extern sint8  v_E018, v_E032, v_FAF0;

extern const sint16 c_480C4, c_480C6, c_480C8, c_480F0, c_480FA, c_4811E;
extern const uint16 c_484C2, c_484C4;
extern const uint8  c_48843;
extern const sint8  c_48841, c_48842, c_4884D, c_4884E, c_48850;

/* Track wheel/crank acceleration half-wave peaks and classify rough-road excitation. */
void f_2588C(void) /* 0110C6: 0x2588C */
{
    uint8 i;

    if (w_E00E != 0)
        f_2587A();

    v_E046++;
    v_E046++;

    i = 2;
    do {
        i--;
        if (w_FAF2[i] > w_E03A) {
            w_E03A = w_FAF2[i];
        } else {
            if (w_FAF2[i] < w_E03C)
                w_E03C = w_FAF2[i];
            if (!s_FAD8.b2) {
                if (w_FAF2[i] < -w_E03A / 2 || w_FAF2[i] < c_480FA)
                    w_FAD8 |= 4;
            }
        }

        if (s_FAD8.b2 && w_FAF2[i] > 0) {
            if (w_E03A - w_E03C > c_480C4) {
                v_E045 = v_E044;
                v_E044 = v_E046 - i;
                if (v_E038 == 0) {
                    v_E040 = c_48843;
                    v_E043 = 0;
                    v_E038 = 1;
                    w_E03A = 0;
                    w_E03C = 0;
                    w_E03E = 0;
                    w_E036 = 0;
                    v_E042 = 0;
                } else {
                    if (w_E03E < w_E03A)
                        w_E03E = w_E03A;
                    else if (-w_E03C > w_E03E)
                        w_E03E = -w_E03C;
                    w_E036 = w_E036 + w_E03A - w_E03C;
                    v_E042 = v_E042 + v_E044 - v_E045;
                    v_E041 = v_E044 - v_E045;
                    v_E043++;
                    if (v_E041 > c_484C4 && v_E041 < c_484C2) {
                        v_E040++;
                    } else if (v_E040 > 0) {
                        v_E040--;
                    }
                    w_E03A = 0;
                    w_E03C = 0;
                }
            } else {
                w_E03A = 0;
                w_E03C = 0;
            }
            w_FAD8 &= 0xFFFB;
        }
    } while (i > 0);

    if ((sint16)v_E038 >= c_4811E || ((sint16)v_E043 >= c_480F0 && w_E036 > c_480C8)) {
        if ((sint16)v_E040 >= c_48842) {
            w_E036 = (w_E036 - (w_E03E << 1)) / (v_E040 - 9);
            v_E042 = v_E042 / (v_E040 - 8);
            if (w_E036 < 0)
                w_E036 = 0;
            if (w_E036 > c_480C6) {
                if (w_E036 < 0xFF)
                    v_E034 = (uint8)w_E036;
                else
                    v_E034 = 0xFF;
            } else {
                w_FAD8 &= 0xFFDF;
            }
        } else {
            if ((w_E03E << 1) < w_E036)
                w_E036 -= (w_E03E << 1);
            else
                w_E036 = 0;
            if (w_E036 > c_480C6 && (sint16)v_E043 >= c_48850) {
                w_E036 = w_E036 / (v_E043 - 1);
                v_E042 = v_E042 / v_E043;
                if (w_E036 < 0xFF)
                    v_E034 = (uint8)w_E036;
                else
                    v_E034 = 0xFF;
            } else {
                w_FAD8 &= 0xFFDF;
            }
        }
        f_2587A();
    } else if (v_E038 > 0) {
        v_E038++;
    }

    if (v_E038 >= 1) {
        if (v_E038 == 2) {
            v_E033 = 0;
            v_E032 = 0;
            if (v_FAF0 >= 0)
                w_FAD8 |= 0x0080;
            else
                w_FAD8 &= 0xFF7F;
        }
        if (s_FAD8.b7 && v_FAF0 <= -(sint16)c_48841) {
            v_E033++;
            w_FAD8 &= 0xFF7F;
        }
        if (!s_FAD8.b7 && v_FAF0 >= c_48841) {
            v_E033++;
            w_FAD8 |= 0x0080;
        }
        if (v_FAF0 >= 0) {
            if (v_FAF0 > v_E032)
                v_E032 = v_FAF0;
        } else if (v_FAF0 < -(sint16)v_E032) {
            v_E032 = -v_FAF0;
        }
    }

    if ((v_E018 > c_4884D && v_FAF0 < -(sint16)c_4884E) ||
        (v_FAF0 > c_4884E && v_E018 < -(sint16)c_4884D)) {
        if (v_E048 == 0 || v_E048 == 1 || v_E048 == 2 || v_E048 == 3) {
            w_FAD8 |= 0x0020;
            f_2587A();
        }
    }
}

extern sint16 w_E052, w_E054, w_FAE2, w_FAF4;
extern sint32 l_FAFA;
extern const sint16 c_480CA, c_48134, c_48136;

/* Evaluate roughness/gradient signals against symmetric thresholds and update
 * state flags in w_FAD8 (bits 0 and 1). */
void f_26208(void) /* 0110C6: 0x26208 */
{
    if (w_FAE2 < c_48136 && w_FAE2 > c_48134 &&
        (l_FAFA >> 16) < (sint32)w_E054 &&
        (l_FAFA >> 16) > (sint32)-w_E054 &&
        (w_FAF4 > 1 || w_FAF4 < -1)) {
        if (s_FAD8.b1) {
            if (w_E054 > w_E052) {
                w_FAD8 |= 1;
                if (w_FAF4 < c_480CA && (sint16)-c_480CA < w_FAF4)
                    w_FAD8 &= 0xFFFD;
            }
        } else if ((l_FAFA >> 16) > (sint32)w_E052 ||
                   (l_FAFA >> 16) < (sint32)-w_E052 ||
                   w_FAF4 > c_480CA || (sint16)-c_480CA > w_FAF4) {
            w_FAD8 |= 3;
        }
    }
}
