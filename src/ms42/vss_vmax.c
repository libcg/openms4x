/*
 * vss_vmax.c - MS42 vehicle speed, odometer, and Vmax limiter (f_3F944)
 */
#include "ms42.h"

extern const uint8 c_483CA;
extern bit b_FD16_0;
extern uint8  v_C18E, v_C191, v_C332, v_C42E, v_C442, v_C62E;
extern uint8  v_C662[], v_C66C;
extern uint16 w_CF0C, w_CF0E, w_CF10, w_CF14;
extern volatile uint16 w_CF12, w_CF16;
extern uint16 w_CFE2;
extern uint16 w_E1A6, w_E1B0, w_E1B2;
extern uint8  v_E56D;
extern volatile uint8 v_E401, v_E4EB;
extern uint32 l_F968;
extern volatile uint16 w_F968;
extern uint16 w_F96A, w_F9F2;
extern uint8  v_FA45;
extern uint16 w_FA5C, w_FC3A;
extern volatile uint16 i_FD48; /* 0110C6: 0xFD48 */

extern const uint8  c_4826A, c_482B8, c_482DD, c_482E6;
#if SW_GEN >= 0x0110C6
extern const uint8  c_4826B;
#else
extern const uint8  c_48251;
#define c_4826B c_48251
#endif
extern const uint8  c_4842F, c_48430, c_48431, c_48432, c_48433, c_48435, c_48436;
extern const uint16 c_48454, c_4879C, c_487FE, c_4880A;
extern const uint8  c_48FE0[];
extern const uint8  c_4F6A1[];
extern const uint8  c_521D8[];

extern bit b_FD08_3, b_FD08_4, b_FD08_5;
extern bit b_FD14_4, b_FD26_0, b_FD3C_0;
extern bit b_FD40_14, b_FD42_2;
extern bit b_FD48_0, b_FD48_1, b_FD48_2, b_FD48_3, b_FD48_4, b_FD48_5, b_FD48_6;
#if SW_GEN < 0x0110AB
extern bit b25_FD3C_5;
#define b_FD48_5 b25_FD3C_5
#endif
extern bit b_FD5E_13, b_FD5E_14;
extern bit b_FD64_0, b_FD64_1, b_FD64_6;
extern bit b_FD76_13;
extern bit b_FD82_6, b_FD84_4, b_FD8C_15, b_FD98_15;
extern bit b_FDA6_13, b_FDA8_13;

extern void   f_1F64E(void);                                /* 0110C6: 0x1F64E */
extern void   f_24722(uint8 *rec, const uint8 *cfg);        /* 0110C6: 0x24722 */
extern uint32 f_3FD2E(uint32 num, uint16 den);              /* 0110C6: 0x3FD2E */
extern uint16 f_601AE(uint16 a, uint16 b);                  /* 0110C6: 0x601AE */
extern uint16 f_60204(uint16 a, uint16 b);                  /* 0110C6: 0x60204 */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x60362 */
extern uint16 f_6085A(uint16 v, uint16 lo, uint16 hi);      /* 0110C6: 0x6085A */
extern void   f_60B40(const uint8 *ax, uint8 v);            /* 0110C6: 0x60B40 */
extern uint8  f_60BDE(const uint8 *map);                    /* 0110C6: 0x60BDE */

void f_3F944(void) /* 0110C6: 0x3F944 */
{
    uint8 lim;

    if (w_CF0E >= 3) {
        v_C442 = (uint8)f_6085A(f_60362(w_CF0E, 0x0E10, c_487FE), 0, 0x00FF);
        l_F968 = f_3FD2E((uint32)w_CF0E * 1000u + w_CF10, c_487FE);
        w_CF12 = f_601AE(w_CF12, w_F96A);
        w_CF10 = w_F968;
#if SW_GEN >= 0x0110C6
        if (b_FD26_0 && !b_FD3C_0) {
            if (b_FD08_5) {
                l_F968 = f_3FD2E((uint32)(w_CF0E + w_CF14), c_487FE);
                w_CF16 = f_601AE(w_CF16, w_F96A);
                w_CF14 = w_F968;
            } else {
                w_CF14 = 0;
            }
        }
#endif
    } else {
        v_C442 = 0;
    }

    if (b_FD26_0) {
        if (v_C442 == 0) {
            if (v_C42E >= c_482E6 && v_FA45 >= c_482B8
#if SW_GEN >= 0x0110AB
                && (v_E56D & 0x3F) == 0 && (w_FC3A & 0x1FFF) == 0
#endif
            ) {
                if (w_CF0C >= c_4879C) {
                    v_C62E = 8;
                    if (b_FD26_0) {
                        f_24722(v_C662, c_521D8);
                        b_FD84_4 = b_FD82_6;
                        if (v_C66C & 0x20)
                            w_CFE2 &= 0xFFEF;
                    } else {
                        v_C62E = 0;
                    }
                } else {
                    w_CF0C++;
                }
            } else {
                w_CF0C = 0;
            }
        } else {
            w_CF0C = 0;
            if (b_FD26_0) {
                f_24722(v_C662, c_521D8);
                b_FD84_4 = b_FD82_6;
                if (v_C66C & 0x20)
                    w_CFE2 &= 0xFFEF;
            } else {
                v_C62E = 0;
            }
        }
    } else {
        w_CF0C = 0;
    }

    b_FD98_15 = 1;
#if SW_GEN >= 0x0110AB
    if (!b_FD42_2 || b_FD8C_15 || b_FD14_4) {
        if (b_FD84_4) {
            b_FD08_4 = 1;
            w_FA5C = 0;
            v_C442 = 0;
        } else {
            b_FD08_4 = 0;
        }
    } else if (b_FD84_4) {
        b_FD08_4 = 0;
        if (w_FA5C >= 0x7F80)
            v_C442 = 0xFF;
        else if (w_FA5C < c_48454)
            v_C442 = 0;
        else
            v_C442 = (uint8)(w_FA5C >> 7);
    } else if (f_60204(w_FA5C, (uint16)v_C442 << 7) > c_4880A) {
        b_FD64_6 = 1;
        b_FD08_4 = 1;
    } else {
        b_FD64_6 = 0;
        b_FD08_4 = 0;
    }
#else
    if (b_FD42_2 && !b_FD8C_15 && !b_FD14_4) {
        if (b_FD84_4) {
            if (w_FA5C > 0x7F7F)
                v_C442 = 0xFF;
            else
                v_C442 = (uint8)(w_FA5C >> 7);
        } else if (f_60204(w_FA5C, (uint16)v_C442 << 7) > c_4880A) {
            b_FD64_6 = 1;
        } else {
            b_FD64_6 = 0;
        }
    }
#endif

    f_60B40(c_48FE0, v_C442);
    v_C18E = f_60BDE(c_4F6A1);
#if SW_GEN >= 0x0110AD && SW_GEN < 0x0110C6
    if (v_C442 > c_483CA)
        b_FD16_0 = 0;
#endif

    if (b_FD5E_13)
        lim = c_48432;
    else if (b_FD5E_14)
        lim = c_48431;
    else if (b_FD08_3)
        lim = c_48435;
    else
        lim = c_4842F;

    w_E1B0 = (uint16)lim << 7;
    if (b_FD64_0) {
        w_E1B2 = w_E1B0;
    } else {
        if (b_FD64_1)
            w_E1B2 = w_E1A6;
        else
            w_E1B2 = (uint16)c_4842F << 7;
        w_E1B2 = f_601AE(w_E1B2, (uint16)c_48430 << 4);
    }

    if (v_C42E > c_482DD && ((uint16)v_C442 << 7) > w_E1B2) {
        b_FD40_14 = 1;
        if (!b_FD48_4) {
            w_F9F2 = 0;
            b_FD48_5 = 0;
            b_FD48_4 = 1;
        }
        if (!b_FD48_5) {
            switch (i_FD48 & 0x000F) {
            case 0:
            case 1:
                b_FD48_1 = 1;
                b_FD48_6 = 1;
                w_F9F2 = c_48436;
                b_FD48_5 = 1;
                break;
            case 2:
            case 3:
                b_FD48_2 = 1;
                v_C191++;
                w_F9F2 = c_48436;
                b_FD48_5 = 1;
                break;
            case 6:
            case 7:
                if (v_C191 == 13) {
                    b_FD48_3 = 1;
                    v_C332 |= 2;
                    if (v_C332 == 0) {
                        b_FDA8_13 = 1;
                        if (!b_FD76_13)
                            b_FDA6_13 = 1;
                    } else {
                        b_FDA8_13 = 0;
                        if (!b_FD76_13)
                            b_FDA6_13 = 0;
                    }
                } else {
                    v_C191++;
                    w_F9F2 = c_48436;
                    b_FD48_5 = 1;
                }
                break;
            }
        }
    } else if (b_FD40_14) {
        if (((uint16)v_C442 << 7) < f_60220(w_E1B2, (uint16)c_48433 << 7)) {
            if (b_FD48_4) {
                w_F9F2 = 0;
                b_FD48_5 = 0;
                b_FD48_4 = 0;
            }
            if (!b_FD48_5) {
                switch (i_FD48 & 0x000F) {
                case 1:
                case 2:
                case 3:
                    b_FD40_14 = 0;
                    _bfld(i_FD48, 0x003F, 0x0000);
                    w_F9F2 = 0;
                    b_FD48_6 = 0;
                    break;
                case 6:
                case 7:
                    v_C191--;
                    if (v_C191 == 0)
                        b_FD48_2 = 0;
                    w_F9F2 = c_48436;
                    b_FD48_5 = 1;
                    break;
                case 14:
                case 15:
                    v_C332 &= 0xFD;
                    if (v_C332 == 0) {
                        b_FDA8_13 = 1;
                        if (!b_FD76_13)
                            b_FDA6_13 = 1;
                    } else {
                        b_FDA8_13 = 0;
                        if (!b_FD76_13)
                            b_FDA6_13 = 0;
                    }
                    v_C191--;
                    b_FD48_3 = 0;
                    w_F9F2 = c_48436;
                    b_FD48_5 = 1;
                    break;
                }
            }
        }
    }

    f_1F64E();
    if (v_C442 <= c_4826A && v_C442 >= c_4826B) {
        v_E401 &= 0xDF;
        v_E4EB &= ~0x20;
    } else {
        v_E401 |= 0x20;
        v_E4EB |= 0x20;
    }
}

