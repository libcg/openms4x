/*
 * io_debounce.c - MS42 digital port input debouncer (f_7557C)
 */
#include "ms42.h"

extern volatile uint16 w_FE52;
extern volatile uint16 w_FFC4, w_FFC8, w_FFCC;
extern volatile uint16 w_FDA0, w_FDA2;

/* Debounce selected discrete input pins on P2 (mask 0x9972, active-low bit 12)
 * and P3/P4 (mask 0x0090, active-low bit 4) across a 2-tick T6 window. */
void f_7557C(void) /* 0110C6: 0x7557C */
{
    uint16 t0;
    uint16 diff0;
    uint16 diff1;

    diff0 = ((w_FFC4 & 0x9972) ^ 0x1000) ^ (w_FDA0 & 0x9972);
    diff1 = ((((w_FFCC << 8) | w_FFC8) & 0x0090) ^ 0x0010) ^ (w_FDA2 & 0x0090);

    t0 = w_FE52;
    while ((uint16)(w_FE52 - t0) < 2)
        ;

    if (diff0 != 0) {
        t0 = ((w_FFC4 & 0x9972) ^ 0x1000) ^ (w_FDA0 & 0x9972);
        w_FDA0 ^= t0 & diff0;
    }
    if (diff1 != 0) {
        t0 = ((((w_FFCC << 8) | w_FFC8) & 0x0090) ^ 0x0010) ^ (w_FDA2 & 0x0090);
        w_FDA2 ^= t0 & diff1;
    }
}
