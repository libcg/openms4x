/* throttle_pid.c - MS42 electronic throttle PID position controller (f_24F80). */
#include "ms42.h"

extern const sint16 c_480BE, c_480C0, c_480F2, c_480F4;
extern const uint8 c_48238;
extern const uint16 c_48496, c_48498, c_484B2;
extern const sint16 c_4849C;
extern const sint32 c_48858, c_4885C, c_48860, c_48864, c_48868;

extern uint16 w_E00E;
extern sint16 w_E010;
extern uint16 w_E012;
extern sint8 v_E014, v_E018;
extern uint8 v_E047, v_E049, v_E04A;
extern sint16 w_E04E;

extern uint16 w_FAA6, w_FAA8;
extern sint16 w_FAAA;
extern uint8 v_FAC0;
struct fad8_bits { uint16 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, hi:4; };
struct fad8_rec { struct fad8_bits w; };
extern uint16 w_FAD8;
#define BF(n) (((struct fad8_rec *)&w_FAD8)->w.n)
extern sint16 w_FAE8;
extern sint8 v_FAF0;
extern sint16 w_FAF2, w_FAF4, w_FAF6;
extern uint8 v_FAF8;
extern sint32 l_FAFA;
extern sint16 w_FB02;

void f_24F80(void) /* 0110C6: 0x24F80 */
{
    sint32 acc;
    sint32 ff;

    if (v_FAC0 != 0) {

    if (w_FAA6 > 0x03FF)
        w_FAA6 = 0x03FF;

    if (!BF(b4)) {
        l_FAFA = (sint32)w_FAE8 << (c_48498 + 2);
        w_E012 = w_FAA8;
        w_E010 = 0;
        v_E047 = 0xFF;
        w_E00E = c_484B2;
        w_FAD8 |= 0x0010;
    }

    w_E010 = (sint16)(w_FAA6 - w_E012) + (sint16)(((sint32)c_4849C * (sint32)w_E010) >> 10);
    if (w_E010 < 0)
        w_E010++;

    w_FB02 = (sint16)(w_FAA6 - w_E010);
    w_E012 = w_FAA6;
    w_FAF2 = w_FB02 - w_FAA8;

    acc = (sint32)w_FAF6 * c_48860;
    acc -= (sint32)w_FAF4 * c_4885C;
    acc += (sint32)w_FAF2 * c_48858;
    acc >>= c_48496;

    l_FAFA += (sint32)(sint16)(w_FAF2 + w_FAF4) * c_48864;
    if (l_FAFA > c_48868)
        l_FAFA = c_48868;
    else if (-c_48868 > l_FAFA)
        l_FAFA = -c_48868;

    if (BF(b0) && BF(b1) && c_48238 != 0) {
        if (w_FAF2 > 0 && (sint16)(l_FAFA >> 16) < w_E04E)
            l_FAFA = (sint32)w_E04E << 16;
        if (w_FAF2 < 0 && (sint16)(l_FAFA >> 16) > -w_E04E)
            l_FAFA = -((sint32)w_E04E << 16);
        w_FAD8 &= 0xFFFE;
    }

    if (BF(b0) && !BF(b1) && c_48238 != 0) {
        if (w_FAF2 > 0 && l_FAFA < 0)
            l_FAFA = 0;
        if (w_FAF2 < 0 && l_FAFA > 0)
            l_FAFA = 0;
        w_FAD8 &= 0xFFFE;
    }

    acc += l_FAFA >> c_48498;

    if (v_E018 <= -c_480C0 && v_FAF0 <= -c_480C0 && v_E014 == 0)
        v_E014 = v_FAF0;
    if (v_FAF0 < v_E014 && v_E014 != 0 && v_FAF0 < -c_480C0)
        v_E014 = v_FAF0;
    if (v_E018 >= c_480C0 && v_FAF0 >= c_480C0 && v_E014 == 0)
        v_E014 = v_FAF0;
    if (v_FAF0 > v_E014 && v_E014 != 0 && v_FAF0 > c_480C0)
        v_E014 = v_FAF0;

    if ((v_E014 > 0 && (sint8)((v_E014 * c_480BE) / 100) >= v_FAF0)
        || (v_E014 < 0 && (sint8)((v_E014 * c_480BE) / 100) <= v_FAF0)) {
        v_E014 = 0;
        w_FAD8 &= 0xFBFF;
    }

    if (v_E014 != 0) {
        if (v_E04A < v_FAF8)
            v_E04A++;
    } else {
        v_E04A = 0;
    }

    if ((sint16)(w_FAA6 - w_FAA8) != 0) {
        if ((sint16)(w_FAA6 - w_FAA8) < 0)
            ff = (sint32)(-c_480F4) * (uint32)v_E049;
        else
            ff = (uint32)v_E049 * (sint32)c_480F4;
    } else {
        ff = 0;
    }

    ff >>= c_48496;
    acc += ff;
    acc = ((sint32)(sint16)v_E047 * acc) / 256;

    if ((sint32)c_480F2 < acc)
        acc = c_480F2;
    if ((sint32)(-c_480F2) > acc)
        acc = (sint32)(-c_480F2);

    w_FAAA = (sint16)acc;
    w_FAF6 = w_FAF4;
    w_FAF4 = w_FAF2;
    } else {
        w_FAAA = 0;
        w_FAF6 = 0;
        w_FAF4 = 0;
        w_FAF2 = 0;
        l_FAFA = 0;
        w_FAD8 &= 0xFFEF;
        w_E00E = c_484B2;
        w_E04E = 0;
    }
}
