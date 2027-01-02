/* safety_spi.c - Safety monitor / EGAS watchdog SPI state machine (f_36D3E). */
#include "ms42.h"

extern bit b_FD02_11;
extern bit b_FD18_4, b_FD18_7;
extern bit b_FD20_5;
extern bit b_FD36_0, b_FD36_1, b_FD36_4, b_FD36_8, b_FD36_9, b_FD36_12;
extern bit b_FD5A_10;
extern bit b_FD5C_4;
extern bit b_FD64_7;
extern bit b_FD74_2, b_FD74_3, b_FD74_4, b_FD74_7, b_FD74_8, b_FD74_9, b_FD74_12;
extern bit b_FD8C_10;
extern bit b_FD9E_4, b_FD9E_12;
extern bit b_FDA4_4;
extern bit b_FDAA_6, b_FDAA_14;
extern bit P7_FFD0_4;

extern uint16 w_FD36, w_FD3C, w_FD72;
extern uint8  v_FD74;
extern volatile uint8 v_FDAA;
extern uint16 w_F968;
extern uint8  v_F968, v_F969;
extern uint8  v_E576, v_E577, v_E578, v_E579, v_E57A, v_E57B, v_E57C;
extern uint8  v_E5B2, v_E5B3, v_E5B4, v_E5B5, v_E5B6, v_E5B7, v_E5B8;
extern uint16 w_E1DA;
extern uint16 w_E0C0, w_E0C2, w_E0E2, w_E0E4;
extern uint8  v_D334, v_D335;
extern sint16 s_D336;
extern uint8  v_CE3F, v_CE68;
extern uint8  v_C35A, v_C35B, v_C35C, v_C35D, v_C35E, v_C35F, v_C360, v_C361, v_C362;
extern volatile _far uint8 v_10000;

extern const uint16 c_4846E, c_4870A, c_48720;
extern const uint8  c_500A0, c_500A1, c_500A2, c_500A3;
extern const uint16 c_52C08[];

extern uint16 f_60000(sint16 x);
extern uint8  f_603AA(uint16 a, uint16 b);
extern void   f_376AC(uint16 code);
#if SW_GEN >= 0x0110C6
extern void   f_37A52(void);
#endif
extern void   f_3A1B2(void);
extern void   f_7544C(void);
extern uint16 f_77464(uint16 seed);
extern uint16 f_775EA(uint16 seed);
extern uint16 f_776DA(uint16 seed);
extern uint16 f_7788C(uint16 seed);

void f_36D3E(void) /* 0110C6: 0x36D3E */
{
    uint16 seed;
    uint8  idx;
    uint8  b;
    uint8  diff;

    if (b_FD18_4) {
        b_FD18_4 = 0;
        goto tail_check;
    }
    if (!b_FD9E_12 && !b_FD9E_4) {
        if (v_E57B == 0 && v_E57C == 0x51U && (v_CE3F == 5 || v_CE3F == 6)) {
            if (v_E5B7 == v_D335 && v_E5B8 == v_D334) {
                if (s_D336 >= 0) {
                    s_D336++;
                } else {
                    s_D336 = 1;
                    b_FD20_5 = 1;
                }
            } else if (v_E5B7 == 0 && v_E5B8 == 0) {
                if (s_D336 < 0)
                    s_D336--;
                else
                    s_D336 = -1;
            } else {
                v_C35D = 0x61U;
            }
            if (f_60000(s_D336) > 0x03E8U)
                f_376AC(0x0070U);
        }

        if (v_CE3F == 6) {
            if (v_E5B2 == 0x84U &&
                (v_E5B3 != 0 || v_E5B4 != 0 || v_E5B5 != 0 || v_E5B6 != 0))
                #if SW_GEN >= 0x0110C6
                f_37A52();
#else
                f_376AC(0x006FU);
#endif
            v_E576 = 0x84U;
        } else if (v_E5B2 == 0x84U) {
            #if SW_GEN >= 0x0110C6
                f_37A52();
#else
                f_376AC(0x006FU);
#endif
        } else if (v_CE3F == 5) {
            if (v_E5B2 == 0xADU) {
                b = v_E5B3;
                w_F968 = w_FD72;
                v_E577 = v_F968;
                v_F968 &= (uint8)~(diff = v_F969 ^ b);
                v_F968 |= (uint8)(diff & b);
                v_F969 = b;
                w_FD72 = w_F968;
                if ((diff & 3) != 3) {
                    if ((sint16)v_C35A >= 0x001E)
                        f_376AC(0x006BU);
                    else
                        v_C35A += 10;
                } else if (v_C35A != 0) {
                    v_C35A--;
                }

                b = v_E5B5 & 0x3FU;
                if (b < 0x28U) {
                    idx = b >> 2;
                    b &= 3;
                    seed = c_52C08[idx];
                    switch (b) {
                    case 1: seed = f_775EA(seed); break;
                    case 2: seed = f_776DA(seed); break;
                    case 3: seed = f_7788C(seed); break;
                    case 0: seed = f_77464(seed); break;
                    }
                    v_E578 = (uint8)(seed >> 8);
                    v_E579 = (uint8)seed;
                }

                if (v_C35F == 0) {
                    if (v_E5B4 == v_C35E) {
                        if ((sint16)v_C35C >= 0x0014)
                            f_376AC(0x0066U);
                        else
                            v_C35C += 4;
                    } else if (v_C35C <= 1) {
                        v_C35C = 0;
                        v_C35F = 0x64U;
                    } else {
                        v_C35C--;
                    }
                } else {
                    v_C35F--;
                }

                if (v_C35C != 0 || v_C35F == 2) {
                    if (v_E5B4 == 0) {
                        v_E578 = 0;
                        v_E579 = v_E5B5;
                    }
                    v_C35E = v_E5B4;
                }

                w_FD36 = (uint16)v_C360 << 8;
                v_C360 = v_E5B6;
                w_FD36 |= v_C360;
                if (!(b_FD36_1 ^ b_FD36_9))
                    b_FD74_9 = b_FD36_1;
                if (!(b_FD36_0 ^ b_FD36_8))
                    b_FD74_8 = b_FD36_0;
                if (!(b_FD36_4 ^ b_FD36_12))
                    b_FD74_12 = b_FD36_4;
                if (!b_FD5A_10 && (w_FD3C & 0x0034U))
                    b_FD74_7 = 1;
                else
                    b_FD74_7 = 0;
                b_FD74_4 = b_FD02_11;
                if (v_CE68 == 1)
                    b_FD74_3 = 1;
                else
                    b_FD74_3 = 0;
                b_FD74_2 = b_FD64_7;
                v_E57A = v_FD74;
            } else if (v_E5B2 == 0x12U) {
                v_C361++;
                if (v_C361 >= 4) {
                    f_376AC(0x006CU);
                } else {
                    v_E577 = f_603AA(w_E0E2, c_4870A);
                    v_E578 = f_603AA(w_E0E4, c_4870A);
                    v_E579 = f_603AA(w_E0C0, c_4870A);
                    v_E57A = f_603AA(w_E0C2, c_4870A);
                    v_C362 = 0;
                    v_E576 = 0x17U;
                    v_CE3F = 7;
                }
            } else {
                v_C35D = 0x62U;
            }
        } else if (v_CE3F == 7) {
            if (v_E5B2 == 0xADU) {
                v_E576 = 0xADU;
                w_FD72 = 0x80FFU;
                v_E577 = 0;
                w_F968 = f_77464(c_52C08[0]);
                v_E578 = v_F969;
                v_E579 = v_F968;
                s_D336 = 1;
                b_FD20_5 = 0;
                v_CE3F = 5;
            } else if (v_E5B2 == 0x17U) {
                if (v_C362 >= 5)
                    f_376AC(0x0071U);
                else
                    v_C362++;
            } else {
                v_C35D = 0x62U;
            }
        } else {
            v_E576 = 0xCFU;
            switch (v_CE3F) {
            case 0:
                if (v_E5B2 == 0x12U) {
                    v_D335 = v_E5B7;
                    v_D334 = v_E5B8;
                    if (v_E5B3 == c_500A0 && v_E5B4 == c_500A1) {
                        v_CE3F = 1;
                        v_E577 = f_603AA(w_E0E2, c_4870A);
                        v_E578 = f_603AA(w_E0E4, c_4870A);
                        v_E579 = f_603AA(w_E0C0, c_4870A);
                        v_E57A = f_603AA(w_E0C2, c_4870A);
                    } else {
                        f_376AC(0x006AU);
                    }
                } else {
                    v_E576 = 0x12U;
                    v_E577 = c_500A0;
                    v_E578 = c_500A1;
                    v_E579 = c_500A2;
                    v_E57A = c_500A3;
                    v_E57B = 0;
                    v_E57C = 0x51U;
                    b_FD18_4 = 1;
                }
                b_FD5C_4 = 0;
                break;
            case 1:
                if (v_E5B2 == 0x63U) {
                    b_FD18_7 = 1;
                    v_CE3F = 2;
                    b_FD5C_4 = 1;
                } else if (v_E5B2 != 0xCFU) {
                    f_376AC(0x0065U);
                }
                break;
            case 2:
                if (b_FD18_7) {
                    v_E576 = 0x63U;
                    b_FD18_7 = 0;
                }
                if (v_E5B2 == 0x59U) {
                    b_FD18_7 = 1;
                    v_CE3F = 3;
                    b_FD5C_4 = 0;
                } else if (v_E5B2 != 0xCFU) {
                    f_376AC(0x0065U);
                    b_FD5C_4 = 0;
                }
                break;
            case 3:
                f_3A1B2();
                if (b_FD18_7) {
                    v_E576 = 0x59U;
                    b_FD18_7 = 0;
                }
                if (v_E5B2 == 0xBCU) {
                    b_FD5C_4 = 1;
                    v_CE3F = 4;
                    b_FDA4_4 = 1;
                    P7_FFD0_4 = 1;
                } else if (v_E5B2 != 0xCFU) {
                    f_376AC(0x0065U);
                }
                break;
            case 4:
                if (v_E5B2 == 0xADU) {
                    b_FD18_4 = 1;
                    v_CE3F = 5;
                    v_E576 = 0xADU;
                    w_FD72 = 0x80FFU;
                    v_E577 = 0;
                    w_F968 = f_77464(c_52C08[0]);
                    v_E578 = v_F969;
                    v_E579 = v_F968;
                    s_D336 = 1;
                    b_FD20_5 = 0;
                } else if (v_E5B2 != 0xCFU) {
                    f_376AC(0x0065U);
                }
                b_FD5C_4 = 0;
                break;
            default:
                f_376AC(0x00C8U);
                break;
            }
        }
    } else {
        b_FD9E_12 = 0;
        b_FDAA_14 = 0;
        b_FDAA_6 = 1;
        _atomic(3);
        v_10000 = v_FDAA;
        v_C35D = 0x63U;
    }

    if (v_C35D != 0) {
        if ((sint16)v_C35B >= 0x008C)
            f_376AC(v_C35D);
        else
            v_C35B += 10;
        v_C35D = 0;
    } else if (v_C35B != 0) {
        v_C35B--;
    }

    if (v_CE3F == 5 && b_FD8C_10 && (w_E1DA & 0x01FEU)) {
        v_CE3F = 6;
        v_E576 = 0x84U;
    }

tail_check:
    if (c_4846E == 0x9ABCU) {
        v_E57B = (uint8)(c_48720 >> 8);
        v_E57C = (uint8)c_48720;
    }
    if (!b_FD18_4)
        f_7544C();
}
