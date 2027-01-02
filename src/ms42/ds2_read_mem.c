/*
 * ds2_read_mem.c - MS42 DS2/KWP read-memory-by-address handler (f_20966)
 */
#include "ms42.h"

extern volatile uint16 w_FE00;
extern uint8  v_F776, v_F777, v_F778, v_F779;
extern uint8  v_F7A1, v_F7A2, v_F7A3, v_F7A4, v_F7A5;
extern uint8  v_F81F, v_F820, v_F821[];
extern uint32 l_F776;

extern void f_1D226(void);

/* Read up to 123 bytes from the 24-bit address in v_F7A2..v_F7A4 into v_F821[],
 * masking the protected 0x003F00..0x003F63 window as 0xFF. */
void f_20966(void) /* 0110C6: 0x20966 */
{
    uint8  *dst;
    uint16 saved_dpp0;
    uint8  *src;
    uint8  cnt;

    if (v_F7A1 == 0) {
        v_F776 = v_F7A4;
        v_F777 = v_F7A3;
        v_F778 = v_F7A2;
        v_F779 = 0;
        if (l_F776 <= 0x0007FFFFUL && v_F7A5 > 0 && (sint16)v_F7A5 < 0x7C) {
            saved_dpp0 = w_FE00;
            w_FE00 = (v_F778 << 2) | ((sint16)(v_F7A3 & 0xC0) >> 6);
            dst = v_F821;
            src = (uint8 *)((uint16)l_F776 & 0x3FFF);
            cnt = v_F7A5;
            while (cnt > 0) {
#if SW_GEN >= 0x0110AB
                if (w_FE00 == 0 && (uint16)src >= 0x3F00 && (uint16)src <= 0x3F63) {
                    *dst++ = 0xFF;
                    src++;
                } else {
                    *dst++ = *src++;
                }
#else
                *dst++ = *src++;
#endif
                if ((uint16)src > 0x3FFF) {
                    src = (uint8 *)0;
                    if (w_FE00 == 0x1F) {
                        cnt--;
                        break;
                    }
                    w_FE00 += 1;
                }
                cnt--;
            }
            w_FE00 = saved_dpp0;
            v_F81F = (uint8)(v_F7A5 - cnt + 4);
            v_F820 = 0xA0;
        } else {
            f_1D226();
        }
    } else {
        f_1D226();
    }
}
