/* can_ident.c - MS42 CAN ident / ZUSB broadcast state machine (f_73E74). */
#include "ms42.h"

#if SW_GEN >= 0x0110C6

extern void (*fl_03BCC)(void);

extern const uint8 c_5006C, c_5006D, c_5006E, c_5006F;
extern const uint8 c_50070, c_50071, c_50072;

extern uint8 v_C402;
extern uint8 v_E57E;
extern volatile uint8 v_E597, v_E598, v_E599, v_E59A, v_E59B, v_E59E;
extern uint8 v_F776, v_F777, v_F778, v_F779;
extern uint16 w_F776, w_F778;
extern huge_uint8 *l_F776;
extern uint8 v_F823, v_F824, v_F825;
extern uint8 v_F85D, v_F85E, v_F85F;

void f_73E74(void) /* 0110C6: 0x73E74 */
{
    uint32 val;
    huge_uint8 *p;
    uint8 cnt[1];

    if (v_E57E == 0)
        v_C402 = 0;

    switch (v_C402) {
    case 0:
        v_E597 = v_C402 + 1;
        v_E598 = c_5006C;
        v_E599 = c_5006D;
        v_E59A = c_5006E;
        v_E59B = c_5006F;
        v_E57E = 1;
        v_C402++;
        break;
    case 1:
        v_E597 = v_C402 + 1;
        v_E598 = c_50070;
        v_E599 = c_50071;
        v_E59A = c_50072;
        v_E59B = 0;
        v_E57E = 1;
        v_C402++;
        break;
    case 2:
    case 3:
        v_E597 = v_C402 + 1;
        v_E598 = 0;
        v_E599 = 0;
        v_E59A = 0;
        v_E59B = 0;
        v_E57E = 1;
        v_C402++;
        break;
    case 4:
        v_E597 = v_C402 + 1;
        fl_03BCC();
        v_F776 = v_F85F;
        v_F777 = v_F85E;
        v_F778 = v_F85D;
        v_F779 = 0;
        p = l_F776 + 0x0267;
        cnt[0] = 14;
        do {
            if (*p != 0xFF) {
                l_F776 = p;
                break;
            }
            if (cnt[0] > 1)
                p -= 0x002E;
            else
                l_F776 = 0;
        } while (--cnt[0] > 0);
        if (w_F776 | w_F778) {
            val = ((uint32)(((uint16)p[1] << 8) | p[2])) | ((uint32)p[0] << 16);
            v_E598 = (uint8)(val / 1000000UL);
            val -= (uint32)v_E598 * 1000000UL;
            v_E598 |= 0x30;
            v_E599 = (uint8)(val / 100000UL);
            val -= (uint32)v_E599 * 100000UL;
            v_E599 |= 0x30;
            v_E59A = (uint8)(val / 10000UL);
            val -= (uint32)v_E59A * 10000UL;
            v_E59A |= 0x30;
            v_E59B = (uint8)(val / 1000UL);
            val -= (uint32)v_E59B * 1000UL;
            v_E59B |= 0x30;
            v_F823 = (uint8)(val / 100UL);
            val -= (uint32)v_F823 * 100UL;
            v_F824 = (uint8)(val / 10UL);
            val -= (uint32)v_F824 * 10UL;
            v_F825 = (uint8)val;
        } else {
            v_E598 = 0x30;
            v_E599 = 0x30;
            v_E59A = 0x30;
            v_E59B = 0x30;
        }
        v_E57E = 1;
        v_C402++;
        break;
    case 5:
        v_E597 = v_C402 + 1;
        if (w_F776 | w_F778) {
            v_E598 = v_F823;
            v_E598 |= 0x30;
            v_E599 = v_F824;
            v_E599 |= 0x30;
            v_E59A = v_F825;
            v_E59A |= 0x30;
            v_E59B = 0;
        } else {
            v_E598 = 0x30;
            v_E599 = 0x30;
            v_E59A = 0x30;
            v_E59B = 0;
        }
        v_E57E = 1;
        v_C402++;
        break;
    case 6:
    case 7:
        v_E597 = v_C402 + 1;
        v_E598 = 0;
        v_E599 = 0;
        v_E59A = 0;
        v_E59B = 0;
        if (v_C402 < 7) {
            v_E57E = 1;
            v_C402++;
        } else {
            v_E57E = 0;
        }
        break;
    }
    v_E59E = 11;
}

#endif
