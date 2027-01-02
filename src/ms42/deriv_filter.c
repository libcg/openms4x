#include "ms42.h"
extern sint8 v_FAF0, v_E018;
extern uint16 w_E00E;
extern uint8 v_E048, v_E04A, v_FAF8;
extern void f_2587A(void);

/* deriv_filter.c - MS42 derivative/rate filter and history buffer update (f_2554A). */
struct bf_fad8 {
    uint16 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1;
    uint16 b8:1, b9:1, b10:1, b11:1, hi:4;
};
extern struct bf_fad8 s_FAD8;
extern uint16 w_FAD8;
extern sint16 w_FB02, w_E030, w_FAA8, w_E02E, w_FAE2, w_FAF2, w_E02A;
extern sint16 w_E01A, w_E01C, w_E01E, w_E020, w_E022, w_E024, w_E026, w_E028;
extern sint8 v_E02C;
extern sint32 l_FAFA;
extern const sint16 c_480AA, c_480AC, c_480B0, c_480B6, c_480B8;
extern const sint16 c_480CC, c_480CE, c_480D2, c_480D4, c_480F6, c_480F8;
extern const sint8 c_4883E, c_48849, c_4884F;
extern sint16 w_E016;
extern const sint8 c_4883D;

void f_254FE(void) /* 0110C6: 0x254FE */
{
    if ((v_E02C > c_4883D || (sint16)v_E02C < -(sint16)c_4883D) && !s_FAD8.b8) {
        if (w_E02A >= w_E028)
            w_E016 = w_E02A - w_E028;
        else
            w_E016 = w_E028 - w_E02A;
    } else {
        w_E016 = 0;
    }
    v_E02C = 0;
}

void f_2554A(void) /* 0110C6: 0x2554A */
{
    sint16 filt;
    sint16 delta;

    delta = w_FB02 - w_E030;
    if (delta < c_480F6 && delta > -c_480F6 && v_FAF0 == 0)
        delta = 0;

    filt = c_480B8 * delta + (c_480AC - 1) * v_FAF0 / c_480AC;
    if (v_FAF0 < c_480D4 && v_FAF0 > -c_480D4 &&
        filt < c_480D2 && filt > -c_480D2)
        filt = 0;

    if (filt > 0x7F) {
        if (v_FAF0 < 0x7F && !s_FAD8.b5)
            f_2587A();
        v_FAF0 = 0x7F;
    } else if (filt < -0x7F) {
        if ((sint16)v_FAF0 > -0x7F && !s_FAD8.b5)
            f_2587A();
        v_FAF0 = (sint8)0x81;
    } else {
        v_FAF0 = (sint8)filt;
    }
    w_E030 = w_FB02;

    delta = w_FAA8 - w_E02E;
    if (delta < c_480B0 && delta > -c_480B0 && v_E018 == 0)
        delta = 0;

    filt = c_480B6 * delta + (c_480AA - 1) * v_E018 / c_480AA;
    if (v_E018 < c_480CE && v_E018 > -c_480CE &&
        filt < c_480CC && filt > -c_480CC)
        filt = 0;

    if (filt > 0x7F)
        v_E018 = 0x7F;
    else if (filt < -0x7F)
        v_E018 = (sint8)0x81;
    else
        v_E018 = (sint8)filt;

    if (!s_FAD8.b10) {
        v_E018 = 0;
        v_FAF0 = 0;
        w_FAD8 |= 0x0400;
    }
    w_E02E = w_FAA8;

    if ((w_FAE2 < c_480F8 && -c_480F8 < w_FAE2) || w_E00E != 0) {
        w_FAD8 |= 0x0100;
        w_E02A = l_FAFA >> 16;
        v_E02C = 0;
    }

    if (v_FAF8 == v_E04A) {
        w_FAD8 |= 0x0100;
        if (v_E048 == 0)
            f_2587A();
    }

    if (w_FAF2 >= 0) {
        if (v_E02C < 0)
            f_254FE();
    } else if (v_E02C > 0) {
        f_254FE();
    }

    if (v_E018 <= c_4884F && (sint16)v_E018 >= -(sint16)c_4884F &&
        (c_4883E <= w_FAF2 || -c_4883E >= w_FAF2)) {
        if (v_E02C == 0)
            w_E02A = l_FAFA >> 16;
        if (w_FAF2 >= 0) {
            if (v_E02C < 0x7F)
                v_E02C++;
        } else if ((sint16)v_E02C > -0x7F) {
            v_E02C--;
        }
    } else if (v_E018 >= c_48849 || (sint16)v_E018 <= -(sint16)c_48849) {
        if (v_E02C != 0)
            f_254FE();
        w_E02A = l_FAFA >> 16;
    } else if (v_E02C > 0 && v_E018 < 0) {
        v_E02C = 0;
    } else if (v_E02C < 0 && v_E018 > 0) {
        v_E02C = 0;
    }

    if (v_E04A == 0 && (w_FAE2 >= c_480F8 || -c_480F8 >= w_FAE2))
        w_FAD8 &= 0xFEFF;

    w_E028 = w_E026;
    w_E026 = w_E024;
    w_E024 = w_E022;
    w_E022 = w_E020;
    w_E020 = w_E01E;
    w_E01E = w_E01C;
    w_E01C = w_E01A;
    w_E01A = l_FAFA >> 16;
}
