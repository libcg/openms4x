/*
 * can_cluster_rx.c - MS42 CAN instrument cluster / AC message decoder (f_14122)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define CFEA_CAN1_MASK 0x2000U
#define CFEA_CAN2_MASK 0x4000U
#else
#if SW_GEN >= 0x0110AB
#define CFEA_CAN1_MASK 0x1000U
#define CFEA_CAN2_MASK 0x2000U
#else
#define CFEA_CAN1_MASK 0x4000U
#define CFEA_CAN2_MASK 0x8000U
extern const sint8 c25_486A7;
#endif
#endif

extern const uint8  c_481CC, c_481CD, c_48214, c_48215, c_48240, c_48241;
extern const uint8  c_483A5, c_483B7, c_483E4, c_483F3;
extern const sint8  c_48856;
extern const uint8  c_488C3[], c_48D66[], c_48D6D[];
extern const uint8  c_4CEF2[], c_4DEC7[];
extern const uint8  fl_52668[], fl_52678[];

extern uint8  v_C17F, v_C323, v_C324, v_C332, v_C333, v_C334, v_C335, v_C336;
extern uint8  v_C36A, v_C36B;
extern sint8  v_C37A;
extern uint8  v_C424, v_C427, v_C60D, v_C62E;
extern uint8  v_C9CE[], v_C9D8, v_C9DA[], v_C9E4;
extern uint8  v_CE3E, v_CE52, v_CE89;
extern uint16 w_CFEA, w_D340;
extern volatile uint16 w_EF22, w_EF26, w_EF32, w_EF36;
extern uint16 w_F972, w_F9D8;
extern uint8  v_FB41, v_FB42, v_FB43, v_FB44, v_FB46;
extern uint16 w_FB44;
extern uint16 w_FD36;
extern uint8  v_FD36;

extern bit b_FD12_9, b_FD16_11;
extern bit b_FD1A_3, b_FD1A_4, b_FD1A_13, b_FD1A_14, b_FD1A_15;
extern bit b_FD1C_3, b_FD1C_6, b_FD1C_8;
extern bit b_FD26_0, b_FD36_0, b_FD36_5, b_FD36_6, b_FD36_7;
extern bit b_FD42_1, b_FD42_4, b_FD42_6, b_FD42_7;
extern bit b_FD76_13, b_FD82_6, b_FD8C_13, b_FD8C_14;
extern bit b_FDA6_13, b_FDA8_13;

extern uint8 f_1360E(uint16 id);
extern void  f_144E2(void);
extern void  f_144EC(void);
extern void  f_24548(uint8 *o, const uint8 *t, uint8 inc, uint8 lim);
extern sint8 f_60136(uint8 a, sint8 b);                     /* 0110C6: 0x60136 */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x601F8 */
extern void  f_60882(const void *ax, uint8 x);
extern void  f_608CA(const void *ax, uint8 x);
extern uint8 f_609A4(const void *tbl);
extern uint8 f_60A0C(const void *map);

static inline bit bit7_nz(void) { return (((uint16)v_FB43 & 0x80U) >> 7) != 0; }

void f_14122(void) /* 0110C6: 0x14122 */
{
#if SW_GEN >= 0x0110AB
    uint8 rx;
#endif

    if (b_FD42_1) {
        if (f_1360E(1) == 1) {
            v_C36A = 0;
            if (b_FD1C_3) {
                if (b_FD26_0) {
                    f_24548(v_C9CE, fl_52668, c_481CC, c_48214);
                    b_FD8C_13 = b_FD82_6;
                    if (v_C9D8 & 0x20)
                        w_CFEA &= ~CFEA_CAN1_MASK;
                } else {
                    v_C62E = 0;
                }
            }
            if (b_FD8C_13) {
                f_144E2();
            } else {
                b_FD1C_6 = bit7_nz();
#if SW_GEN >= 0x0110C6
                w_D340 = w_FB44;
                b_FD1C_8 = 1;
#endif
            }
        } else if (b_FD1A_3 && w_EF22 == 0x60C2U) {
            if (b_FD1C_3) {
                v_C36A++;
                if (v_C36A == c_48240) {
                    v_C62E = 8;
                    if (b_FD26_0) {
                        f_24548(v_C9CE, fl_52668, c_481CC, c_48214);
                        b_FD8C_13 = b_FD82_6;
                        if (v_C9D8 & 0x20)
                            w_CFEA &= ~CFEA_CAN1_MASK;
                    } else {
                        v_C62E = 0;
                    }
                    v_C36A = 0;
                    if (b_FD8C_13)
                        f_144E2();
                }
            } else {
                v_C36A = 0;
            }
        } else {
            w_EF22 = 0x60C2U;
            w_EF26 &= 0xFF00U;
            w_EF26 |= 0x0080U;
            if (w_F972 >= 13)
                b_FD1A_3 = 1;
        }

        if (f_1360E(2) == 2) {
            v_C36B = 0;
            if (b_FD1C_3) {
                if (b_FD26_0) {
                    f_24548(v_C9DA, fl_52678, c_481CD, c_48215);
                    b_FD8C_14 = b_FD82_6;
                    if (v_C9E4 & 0x20)
                        w_CFEA &= ~CFEA_CAN2_MASK;
                } else {
                    v_C62E = 0;
                }
            }
            if (b_FD8C_14) {
                f_144EC();
            } else {
                w_FD36 = v_FB41;
                v_CE52 = v_FD36 & 0x1F;
                f_60882(c_488C3, v_CE52);
                v_C60D = f_609A4(c_4CEF2);
                if (b_FD36_5)
                    b_FD1A_13 = 1;
                else
                    b_FD1A_13 = 0;
                b_FD42_7 = b_FD36_6;
                b_FD42_6 = b_FD36_7;
                if (!b_FD42_4 && b_FD42_6)
                    b_FD42_4 = 1;
#if SW_GEN >= 0x0110AB
                rx = v_FB44;
                if (rx == 0xFF) {
                    b_FD1A_14 = 1;
#if SW_GEN >= 0x0110C6
                    b_FD1A_15 = 1;
#endif
                } else {
                    b_FD1A_14 = 0;
#if SW_GEN >= 0x0110C6
                    b_FD1A_15 = 0;
#endif
                    if ((sint8)rx < 0)
                        v_C37A = (sint8)(0x80 - rx);
                    else
                        v_C37A = (sint8)rx;
                }
                w_FD36 = v_FB42;
                if (b_FD42_4) {
                    if (b_FD36_0)
                        b_FD12_9 = 1;
                    else
                        b_FD12_9 = 0;
                } else if (v_C37A < c_48856) {
                    b_FD12_9 = 1;
                } else if (f_60136(c_483F3, c_48856) < v_C37A) {
                    b_FD12_9 = 0;
                }
#else
                w_FD36 = v_FB42;
                if (b_FD36_0)
                    b_FD12_9 = 1;
                else
                    b_FD12_9 = 0;
                v_C37A = (sint8)v_FB44;
                if (v_C37A < 0) {
                    if ((uint8)v_C37A == 0xFF) {
                        v_C37A = c25_486A7;
                        b_FD1A_14 = 1;
                    } else {
                        v_C37A = (sint8)(0x80 - (uint8)v_C37A);
                        b_FD1A_14 = 0;
                    }
                } else {
                    b_FD1A_14 = 0;
                }
#endif
                v_CE3E = (uint8)((v_FB42 & 0x00F0) >> 4);
                if (!b_FD16_11) {
                    f_60882(c_48D66, v_C424);
                    f_608CA(c_48D6D, (uint8)(v_C37A + 0x80));
                    v_CE89 = f_60A0C(c_4DEC7);
                    if (sub_u8_sat(v_C17F, c_483B7) <= v_C424 &&
                        sub_u8_sat(v_C323, c_483E4) <= v_C427 &&
                        v_C324 > v_CE89)
                        v_CE89 = v_C324;
                }
#if SW_GEN >= 0x0110AB
                v_C334 = (uint8)((v_FB46 & 0x0018) >> 3);
#endif
            }
        } else if (b_FD1A_4 && w_EF32 == 0xA0C2U) {
            if (b_FD1C_3) {
                v_C36B++;
                if (v_C36B == c_48241) {
                    v_C62E = 8;
                    if (b_FD26_0) {
                        f_24548(v_C9DA, fl_52678, c_481CD, c_48215);
                        b_FD8C_14 = b_FD82_6;
                        if (v_C9E4 & 0x20)
                            w_CFEA &= ~CFEA_CAN2_MASK;
                    } else {
                        v_C62E = 0;
                    }
                    v_C36B = 0;
                    if (b_FD8C_14)
                        f_144EC();
#if SW_GEN < 0x0110AB
                    else
                        f_144EC();
#endif
                }
            } else {
                v_C36B = 0;
            }
        } else {
            w_EF32 = 0xA0C2U;
            w_EF36 &= 0xFF00U;
            w_EF36 |= 0x0050U;
            if (w_F972 >= 13)
                b_FD1A_4 = 1;
        }

#if SW_GEN >= 0x0110AB
        switch (v_C333) {
        case 0:
            if (v_C335 == 0 && v_C334 == 1 && c_483A5 > 0) {
                v_C333 = 1;
                v_C336 = c_483A5 - 1;
            }
            break;
        case 1:
            if (v_C335 == 1 && v_C334 == 3) {
                v_C332 |= 8;
                if (v_C332 == 0) {
                    b_FDA8_13 = 1;
                    if (!b_FD76_13)
                        b_FDA6_13 = 1;
                } else {
                    b_FDA8_13 = 0;
                    if (!b_FD76_13)
                        b_FDA6_13 = 0;
                }
                v_C333 = 2;
            } else if (v_C336 != 0 && v_C334 == 1) {
                v_C336--;
            } else {
                v_C336 = 0;
                v_C333 = 0;
            }
            break;
        case 2:
            break;
        default:
            v_C333 = 0;
            break;
        }
        v_C335 = v_C334;
#endif
    } else {
        f_144E2();
        f_144EC();
    }
    w_F9D8 = 2;
}

