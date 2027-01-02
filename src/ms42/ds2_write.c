/* ds2_write.c - MS42 DS2 memory-write and coding/diagnostic subcommand handler (f_20A50). */
#include "ms42.h"

extern void (*fl_03BA0)(void);
extern void (*fl_03BD4)(void);
#if SW_GEN >= 0x0110C6
extern void f_1BE7A(void);
#endif
extern void f_1D216(void);
extern void f_1D226(void);
extern void f_1D252(void);
extern void f_75BFC(void);

extern volatile uint16 DPP0_FE00;

extern bit b_FD04_5, b_FD1E_3, b_FD20_2, b_FD20_3, b_FD20_4;
extern bit b_FD26_0, b_FD3C_0, b_FD8E_1, b_FD8E_2;

extern uint8 v_C1E3;
extern uint16 w_E1C6;
extern uint8 v_E57B, v_E57C;
extern uint8 v_E5BB, v_E5D2;
extern const huge_uint8 h_48092;
extern huge_uint8 h_0E57B, h_0E5BB;
extern uint16 w_F72E;
extern uint8 v_F737, v_F73B;
extern uint8 v_F776, v_F777, v_F778, v_F779;
extern uint32 l_F776;
extern uint8 v_F7A1, v_F7A2, v_F7A3, v_F7A4, v_F7A5, v_F7A6, v_F7A7;
extern uint8 v_F81F, v_F820, v_F821, v_F822, v_F823, v_F824, v_F825, v_F826;
extern uint8 v_F917, v_F918;

void f_20A50(void) /* 0110C6: 0x20A50 */
{
    uint8 i;
    volatile uint8 *dst;
    uint8 *src;
    uint16 saved_dpp0;

    v_F776 = v_F7A4;
    v_F777 = v_F7A3;
    v_F778 = v_F7A2;
    v_F779 = 0;
    v_F820 = 0xA0;

    if ((sint16)v_F7A5 < 0x77) {
        if (v_F7A1 == 2 || v_F7A1 == 6 || v_F7A1 == 0x0F) {
            if (v_F737 == 2 && (v_F73B == 0 || v_F73B == 5)) {
                if (v_F7A1 == 0x0F) {
                    fl_03BD4();
                    if (b_FD20_4 && b_FD20_2 && b_FD20_3) {
                        v_F81F = 10;
                        v_F820 = 0xA0;
                        if ((w_F72E & 0x0020) == 0)
                            v_F826 = 12;
                        else if ((w_F72E & 1) == 0)
                            v_F826 = 15;
                    } else {
                        f_1D252();
                    }
                } else {
                    w_F72E &= 0xFC00;
                    f_75BFC();
                    fl_03BA0();
                }
            } else {
                f_1D216();
            }
        } else {
            switch (v_F7A1) {
            case 0:
                if (l_F776 == (uint32)&h_0E57B) {
                    if (v_F7A5 == 2) {
                        v_E57B = v_F7A6;
                        v_E57C = v_F7A7;
                        v_F821 = 0;
                        v_F822 = v_F778;
                        v_F823 = v_F777;
                        v_F824 = v_F776;
                        v_F825 = 2;
                        v_F826 = 1;
                        v_F81F = 10;
                    } else {
                        f_1D226();
                    }
                } else {
                    l_F776 = (uint16)l_F776 - (uint16)(uint32)&h_48092 + (uint16)(uint32)&h_0E5BB;
                    saved_dpp0 = DPP0_FE00;
                    DPP0_FE00 = ((uint16)v_F778 << 2) | ((v_F777 & 0xC0) >> 6);
                    _nop();
                    dst = (volatile uint8 *)((((uint16)v_F777 << 8) | v_F776) & 0x3FFF);
                    if ((uint32)&v_E5BB <= l_F776 && (uint32)v_F7A5 + l_F776 <= (uint32)&v_E5D2) {
                        src = &v_F7A6;
                        for (i = 0; i < v_F7A5; i++) {
                            *dst = *src;
                            l_F776++;
                            if (*dst != *src) {
                                v_F826 = 2;
                                break;
                            }
                            dst++;
                            src++;
                            v_F826 = 1;
                        }
                        b_FD04_5 = 1;
                        v_F821 = 0;
                        v_F822 = v_F778;
                        v_F823 = v_F777;
                        v_F824 = v_F776;
                        v_F825 = i;
                        v_F81F = 10;
                    } else if (v_F737 == 0x20 && (v_F73B == 0 || v_F73B == 5)) {
                        fl_03BD4();
                    } else {
                        f_1D216();
                    }
                    DPP0_FE00 = saved_dpp0;
                    _nop();
                }
                break;
            case 0x11:
                if (v_F737 == 2) {
                    w_E1C6 = 0;
                    v_C1E3 = 0;
                    v_F821 = 0x11;
                    v_F822 = 0;
                    v_F823 = 0;
                    v_F824 = 0;
                    v_F825 = 0;
                    v_F826 = 1;
                    v_F81F = 10;
                } else {
                    f_1D216();
                }
                break;
#if SW_GEN >= 0x0110C6
            case 0x12:
                if (v_F737 == 2) {
                    f_1BE7A();
                    v_F821 = 0x12;
                    v_F822 = 0;
                    v_F823 = 0;
                    v_F824 = 0;
                    v_F825 = 0;
                    v_F826 = 1;
                    v_F81F = 10;
                } else {
                    f_1D216();
                }
                break;
#endif
            case 0x10:
                if (v_F737 == 2 && b_FD26_0 && b_FD3C_0 && (b_FD8E_1 || b_FD8E_2)) {
                    if (!b_FD1E_3) {
                        v_F917 = v_F7A6 & 3;
                        v_F918 = v_F7A7;
                    }
                    v_F821 = 0x10;
                    v_F822 = 0;
                    v_F823 = 0;
                    v_F824 = 0;
                    v_F825 = 0;
                    v_F826 = 1;
                    v_F81F = 10;
                } else {
                    f_1D216();
                }
                break;
            default:
                f_1D226();
                break;
            }
        }
    } else {
        f_1D226();
    }
}
