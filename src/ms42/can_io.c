/* DRAFT: f_13716 (2,572B on 0110C6).
 * Only 3 tiny diffs left on 0110C6:
 * 1) 0x13934 & 0x13ED6: empty if (cond) ; emits dead jmpr cc_EQ to next line
 * 2) 0x14088: mov [0xFD36], r5 instead of mov [0xFD36], ZEROS (r5 cached as 0 from long.c widen)
 */
/* can_task.c - MS42 CAN bus-off, RX message/timeout monitor, and TX packer (f_13716). */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define CAN_CLR_BOFF w_CFEA &= 0xF7FF
#define CAN_CLR_EGS  w_CFEA &= 0xEFFF
#define CAN_CLR_ASC  w_CFEA &= 0x7FFF
#define CAN_CLR_LWS  w_CFEC &= 0xFFFE
#else
#if SW_GEN >= 0x0110AB
#define CAN_CLR_BOFF w_CFEA &= 0xFBFF
#define CAN_CLR_EGS  w_CFEA &= 0xF7FF
#define CAN_CLR_ASC  w_CFEA &= 0xBFFF
#define CAN_CLR_LWS  w_CFEA &= 0x7FFF
#else
#define CAN_CLR_BOFF w_CFEA &= 0xEFFF
#define CAN_CLR_EGS  w_CFEA &= 0xDFFF
#define CAN_CLR_ASC  w_CFEC &= 0xFFFE
#endif
#endif
#if SW_GEN >= 0x0110C6
#define CAN_COOL_LIM c_483DA
#define CAN_GEAR_2   c_4831C
#elif SW_GEN >= 0x0110AD && SW_GEN < 0x0110C6
extern const uint8 c_483AF, c_482FD;
#define CAN_COOL_LIM c_483AF
#define CAN_GEAR_2   c_482FD
#else
extern const uint8 c_ab_cool_arr[]; /* 0110AB: 0x483AF */
extern const uint8 c_482FD;
#define CAN_COOL_LIM c_ab_cool_arr[-1]
#define CAN_GEAR_2   c_482FD
#endif


extern uint8 f_1360E(uint8 slot);                       /* 0110C6: 0x1360E */
extern void f_1369E(void);                              /* 0110C6: 0x1369E */
extern void f_149BA(void);                              /* 0110C6: 0x149BA */
extern void f_149E4(void);                              /* 0110C6: 0x149E4 */
extern void f_149F2(void);                              /* 0110C6: 0x149F2 */
extern void f_24548(uint8 *o, const uint8 *t, uint8 a, uint8 b); /* 0110C6: 0x24548 */
extern uint8 f_601F8(uint8 a, uint8 b);                 /* 0110C6: 0x601F8 */
extern uint8 f_603AA(uint16 a, uint16 b);               /* 0110C6: 0x603AA */
extern uint16 f_60578(uint16 a, uint16 b);              /* 0110C6: 0x60578 */
extern void f_60882(const void *ax, uint8 v);           /* 0110C6: 0x60882 */
extern uint16 f_609D8(const void *tbl);                 /* 0110C6: 0x609D8 */
extern void f_717F0(void);                              /* 0110C6: 0x717F0 */
extern uint32 f_74C78(void);                            /* 0110C6: 0x74C78 */

/* C167 CAN controller registers (0xEF00..0xEFFF) */
extern volatile uint8 v_EF00, v_EF01;
extern volatile uint16 w_EF10, w_EF12, w_EF16;
extern volatile uint16 w_EF20, w_EF30;
extern volatile uint16 w_EF40, w_EF42, w_EF46;
extern volatile uint16 w_EF50, w_EF52, w_EF56;
extern volatile uint16 w_EFC0, w_EFC8, w_EFCC, w_EFCE;
extern volatile uint8 v_EFC6, v_EFC7, v_EFCA, v_EFCB;
extern volatile uint16 w_EFD0, w_EFDE;
extern volatile uint8 v_EFD6, v_EFD7, v_EFD8, v_EFD9, v_EFDA, v_EFDB, v_EFDC, v_EFDD;
extern volatile uint16 w_EFE0;
extern volatile uint8 v_EFE6, v_EFE7, v_EFE8, v_EFE9, v_EFEA, v_EFEB, v_EFEC, v_EFED, v_EFEE, v_EFEF;
#if SW_GEN < 0x0110AB
extern volatile uint16 w_EFEE;
extern uint8 v25_E047, v25_D0F8;
extern uint16 w25_C962;
#define w_E072 w25_C962
#define v_C9F0 v25_D0F8
extern bit b25_FD5E_14, b25_FD5E_15, b25_FD78_4;
#endif

/* Calibration constants & tables */
extern uint8 c_48189, c_4818A, c_48199, c_4819D;
extern uint8 c_481C9, c_481CA, c_481CB, c_481E2;
extern uint8 c_48211, c_48212, c_48213, c_4828B;
extern uint8 c_48319, c_4831A, c_4831B, c_4831C, c_4834B;
extern uint8 c_483DA, c_483DD, c_483E1;
extern uint8 c_48405, c_48437;
extern uint16 c_486AA, c_4875A, c_48770, c_48790;
extern const uint8 c_48A0C[], c_49CEA[];
extern const uint8 c_52648[], c_52658[], c_52688[], c_52698[];

/* RAM globals */
extern uint8 v_C17F, v_C246;
extern uint8 v_C369, v_C36C, v_C36D, v_C36E, v_C36F, v_C370;
extern uint8 v_C371, v_C372, v_C376, v_C377, v_C378, v_C379;
extern uint8 v_C422, v_C424, v_C438;
extern uint8 v_C60E, v_C60F, v_C610, v_C611, v_C612, v_C62E;
extern uint8 v_C9B6, v_C9C0, v_C9C2, v_C9CC, v_C9E6, v_C9F0, v_C9F2, v_C9FC;
extern uint8 v_CE6B, v_CE6D;
extern uint16 w_CFEA, w_CFEC;
extern uint16 w_D338, w_D33A, w_D33C;
extern uint16 w_E072, w_E0A4, w_E0AC, w_E1A0;
extern uint32 l_F968;
extern uint16 w_F968, w_F96A, w_F970, w_F972;
extern uint16 w_FA22, w_FB14, w_FB16, w_FB18, w_FB1E, w_FB28;
extern volatile uint8 v_FB41, v_FB42, v_FB43, v_FB44, v_FB45, v_FB47;

/* Bit-addressable words and flags */
extern volatile uint16 w_FD36;
extern uint16 w_FD64;
extern uint8 v_FD36;
extern bit b_FD02_11, b_FD02_13, b_FD02_14;
extern bit b_FD04_6;
extern bit b_FD06_12;
extern bit b_FD10_8, b_FD10_12;
extern bit b_FD14_0, b_FD14_1, b_FD14_2, b_FD14_3, b_FD14_4;
extern bit b_FD1A_2, b_FD1A_5, b_FD1A_6, b_FD1A_7, b_FD1A_8, b_FD1A_9, b_FD1A_10, b_FD1A_11, b_FD1A_12;
extern bit b_FD1C_0, b_FD1C_1, b_FD1C_2, b_FD1C_3, b_FD1C_4, b_FD1C_5, b_FD1C_9;
extern bit b_FD26_0;
extern bit b_FD36_0, b_FD36_1, b_FD36_2, b_FD36_3, b_FD36_4, b_FD36_5, b_FD36_7;
extern bit b_FD3A_3, b_FD3A_10;
extern bit b_FD3C_0;
extern bit b_FD42_0, b_FD42_1, b_FD42_2, b_FD42_8;
extern bit b_FD5A_9, b_FD5A_10, b_FD5A_11, b_FD5A_12, b_FD5A_13;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD5E_7, b_FD5E_10, b_FD5E_11;
extern bit b_FD64_3, b_FD64_14;
extern bit b_FD78_5, b_FD78_6;
extern bit b_FD80_4, b_FD80_13;
extern bit b_FD82_6;
extern bit b_FD84_1;
extern bit b_FD8C_11, b_FD8C_12, b_FD8C_15;
extern bit b_FD8E_0;
extern bit b_FD98_3;

/* Periodic CAN task: message-object presence detection, bus-off recovery,
 * EGS/ASC/DSC/LWS RX decoding and timeout fault recording, and TX packing
 * for DME1/DME2/DME4 frames. */
static inline bit can_tx_flag4(void) { return b_FD5E_11 || b_FD5E_10; }

void f_13716(void) /* 0110C6: 0x13716 */
{
    uint16 rpm;
    uint8 tmp;

    if (!b_FD1A_10 || b_FD04_6) {
        if (!b_FD42_0) {
            if ((w_EF10 & 0x0300) == 0x0200)
                b_FD42_0 = 1;
        }
        if (!b_FD42_1) {
            if ((w_EF20 & 0x0300) == 0x0200 || (w_EF30 & 0x0300) == 0x0200)
                b_FD42_1 = 1;
        }
        if (!b_FD42_2) {
#if SW_GEN >= 0x0110AB
            if ((w_EF40 & 0x0300) == 0x0200 || (w_EF50 & 0x0300) == 0x0200)
#else
            if ((w_EF40 & 0x0300) == 0x0200)
#endif
                b_FD42_2 = 1;
        }
        if (b_FD04_6) {
            if (!b_FD42_0 || !b_FD42_1 || !b_FD42_2)
                goto can_det_end;
            goto can_det_clr;
        } else {
            if (w_F972 >= 1000)
                b_FD1A_10 = 1;
        }
        goto can_det_end;
can_det_clr:
        b_FD04_6 = 0;
can_det_end:;
    }

    if (v_EF01 & 0x80) {
        if (b_FD1A_9) {
            f_1369E();
            b_FD1A_9 = 0;
        } else {
            b_FD1A_9 = 1;
            v_EF00 &= 0x41;
        }
        v_C62E = 8;
    } else if (b_FD1A_9) {
        f_1369E();
        b_FD1A_9 = 0;
    }

    if (b_FD26_0) {
        f_24548(&v_C9B6, c_52648, c_4819D, c_481E2);
        b_FD8C_11 = b_FD82_6;
        if (v_C9C0 & 0x20)
            CAN_CLR_BOFF;
    } else {
        v_C62E = 0;
    }

    if (v_C422 >= c_48405) {
        if (v_C36E < c_4834B)
            v_C36E++;
        else
            b_FD1C_3 = 1;
    } else {
        v_C36E = 0;
        b_FD1C_3 = 0;
    }

    if (b_FD3A_3) {
        /* Slot 0: EGS1 */
        if (b_FD42_0) {
            if (f_1360E(0) == 0) {
                v_C369 = 0;
                if (b_FD1C_3) {
                    if (b_FD26_0) {
                        f_24548(&v_C9C2, c_52658, c_481CB, c_48213);
                        b_FD8C_12 = b_FD82_6;
                        if (v_C9CC & 0x20)
                            CAN_CLR_EGS;
                    } else {
                        v_C62E = 0;
                    }
                }
                if (b_FD8C_12) {
                    f_149BA();
                } else {
                    v_C372 = v_FB41 & 7;
                    v_C376 = v_FB41 >> 6;
#if SW_GEN >= 0x0110AB
                    if (!b_FD42_8 || !b_FD10_8 || b_FD10_12) {
                        switch (v_C376) {
                        case 0:
                            b_FD10_12 = (c_48319 != 0);
                            break;
                        case 1:
                            b_FD10_12 = (c_4831B != 0);
                            break;
                        case 2:
                            b_FD10_12 = (CAN_GEAR_2 != 0);
                            break;
                        default:
                            b_FD10_12 = (c_4831A != 0);
                            break;
                        }
                    }
#endif
                    v_C371 = v_FB42 & 0x0F;
                    if (v_C371 == 0 || v_C371 == 6 || v_C371 == 8)
                        b_FD42_8 = 0;
                    else
                        b_FD42_8 = 1;

                    v_C378 &= 0x67;
                    tmp = v_FB42 & 0xF0;
                    if (tmp < 0xC0) {
                        v_C377 = (v_C377 >> 4) | tmp;
#if SW_GEN >= 0x0110AB
                        v_C377 & 0x10;
#else
                        if (v_C377 & 0x10)
                            b25_FD5E_14 = 1;
                        else
                            b25_FD5E_14 = 0;
#endif
                        v_C378 |= (v_C377 & 0x40) >> 3;
                        tmp = v_C377 & 0x22;
                        switch (tmp) {
                        case 0x20:
                            v_C378 |= 0x22;
                            break;
                        case 2:
                            v_C378 |= 0x42;
                            break;
                        }
                    }
#if SW_GEN < 0x0110AB
                    else if (tmp != 0xF0) {
                        if (tmp == 0xE0)
                            b25_FD5E_15 = 0;
                    } else {
                        b25_FD5E_15 = 1;
                    }
#endif
                    if (!b_FD1C_5) {
                        v_C611 = v_FB44;
                        if (v_C611 < 0xFF) {
                            w_E1A0++;
                            if (w_E1A0 >= c_4875A)
                                b_FD1C_5 = 1;
                        } else {
                            w_E1A0 = 0;
                        }
                    }
                }
            } else if (b_FD1A_2 && w_EF12 == 0xE087) {
                if (b_FD1C_3) {
                    v_C369++;
                    if (v_C369 == c_48199) {
                        v_C62E = 8;
                        if (b_FD26_0) {
                            f_24548(&v_C9C2, c_52658, c_481CB, c_48213);
                            b_FD8C_12 = b_FD82_6;
                            if (v_C9CC & 0x20)
                                CAN_CLR_EGS;
                        } else {
                            v_C62E = 0;
                        }
                        v_C369 = 0;
                        if (b_FD8C_12)
                            f_149BA();
                    }
                } else {
                    v_C369 = 0;
                }
            } else {
                w_EF12 = 0xE087;
                w_EF16 &= 0xFF00;
                w_EF16 |= 0x0050;
                if (w_F972 >= 13)
                    b_FD1A_2 = 1;
            }
        } else {
            f_149BA();
        }

        /* Slots 3 & 4: ASC1 / ASC3 */
        if (b_FD42_2) {
            if (f_1360E(3) == 3) {
                v_C36C = 0;
                if (b_FD1C_3) {
                    if (b_FD26_0) {
                        f_24548(&v_C9E6, c_52688, c_481C9, c_48211);
                        b_FD8C_15 = b_FD82_6;
                        if (v_C9F0 & 0x20)
                            CAN_CLR_ASC;
                    } else {
                        v_C62E = 0;
                    }
                }
                b_FD1A_8 = 1;
                if (b_FD8C_15) {
                    f_149E4();
                } else {
                    w_FD36 = v_FB41;
#if SW_GEN >= 0x0110AB
                    b_FD14_2 = b_FD36_0;
                    b_FD14_3 = b_FD36_1;
                    if (!b_FD14_2 && !b_FD14_3 && v_FB44 == 0xFF && v_FB45 == 0) {
#else
                    if (!b_FD36_0 && !b_FD36_1 && v_FB44 == 0xFF && v_FB45 == 0) {
#endif
                        b_FD5A_9 = 0;
                        b_FD5A_10 = 0;
                        b_FD5A_11 = 1;
                        b_FD5A_12 = 0;
#if SW_GEN >= 0x0110AB
                    } else if (b_FD14_2 && !b_FD14_3 && v_FB44 < 0xFF && v_FB45 == 0) {
#else
                    } else if (b_FD36_0 && !b_FD36_1 && v_FB44 < 0xFF && v_FB45 == 0) {
#endif
                        b_FD5A_9 = 1;
                        b_FD5A_10 = 0;
                        b_FD5A_11 = 0;
                        b_FD5A_12 = 0;
#if SW_GEN >= 0x0110AB
                    } else if (!b_FD14_2 && b_FD14_3 && v_FB45 > 0 && (uint8)~v_FB45 == v_FB44) {
#else
                    } else if (!b_FD36_0 && b_FD36_1 && v_FB45 > 0 && (uint8)~v_FB45 == v_FB44) {
#endif
                        b_FD5A_9 = 0;
                        b_FD5A_10 = 1;
                        b_FD5A_11 = 0;
                        b_FD5A_12 = 0;
                    } else {
                        b_FD5A_12 = 1;
                    }
                    if (!b_FD5A_13) {
                        v_C60E = v_FB44;
                        v_C610 = v_FB45;
                        v_C60F = v_FB47;
                    }
                    w_FD36 = v_FB42;
#if SW_GEN >= 0x0110AB
                    b_FD14_0 = b_FD36_1;
                    if (!(b_FD14_4 = b_FD36_2))
                        w_E072 = (((uint16)v_FB43 << 5) + (v_FB42 >> 3)) << 3;
                    else
                        w_E072 = 0;
#else
                    if (!(b_FD14_4 = b_FD36_2))
                        w_E072 = ((uint16)v_FB43 << 5) + (v_FB42 >> 3);
                    else if (!b25_FD78_4)
                        w_E072 = (uint16)v25_E047 << 4;
                    else
                        w_E072 = 0x1FFF;
#endif
                }
            } else if (b_FD1A_5 && w_EF42 == 0x602A) {
                if (b_FD1C_3) {
                    v_C36C++;
                    if (v_C36C == c_48189) {
                        v_C62E = 8;
                        if (b_FD26_0) {
                            f_24548(&v_C9E6, c_52688, c_481C9, c_48211);
                            b_FD8C_15 = b_FD82_6;
                            if (v_C9F0 & 0x20)
                                CAN_CLR_ASC;
                        } else {
                            v_C62E = 0;
                        }
                        v_C36C = 0;
                        if (b_FD8C_15)
                            f_149E4();
                    }
                } else {
                    v_C36C = 0;
                }
            } else {
                w_EF42 = 0x602A;
                w_EF46 &= 0xFF00;
                w_EF46 |= 0x0080;
                if (w_F972 >= 49)
                    b_FD1A_5 = 1;
            }

#if SW_GEN >= 0x0110AB
            if (!b_FD8C_15) {
                if (f_1360E(4) == 4) {
                    v_C36D = 0;
                    if (b_FD1C_3) {
                        if (b_FD26_0) {
                            f_24548(&v_C9F2, c_52698, c_481CA, c_48212);
                            b_FD8E_0 = b_FD82_6;
                            if (v_C9FC & 0x20)
                                CAN_CLR_LWS;
                        } else {
                            v_C62E = 0;
                        }
                    }
                    if (b_FD8E_0) {
                        f_149F2();
                    } else {
                        w_FD36 = v_FB45;
                        b_FD14_1 = b_FD36_2;
                    }
                } else if (b_FD1A_6 && w_EF52 == 0x603E) {
                    if (b_FD1C_3) {
                        v_C36D++;
                        if (v_C36D == c_4818A) {
                            v_C62E = 8;
                            if (b_FD26_0) {
                                f_24548(&v_C9F2, c_52698, c_481CA, c_48212);
                                b_FD8E_0 = b_FD82_6;
                                if (v_C9FC & 0x20)
                                    CAN_CLR_LWS;
                            } else {
                                v_C62E = 0;
                            }
                            v_C36D = 0;
                            if (b_FD8E_0)
                                f_149F2();
                        }
                    } else {
                        v_C36D = 0;
                    }
                } else {
                    w_EF52 = 0x603E;
                    w_EF56 &= 0xFF00;
                    w_EF56 |= 0x0050;
                    if (w_F972 >= 49)
                        b_FD1A_6 = 1;
                }
            } else {
                f_149F2();
            }
#endif
        } else {
            f_149E4();
#if SW_GEN >= 0x0110AB
            f_149F2();
#endif
        }
    }

    f_717F0();

    if (b_FD1A_7) {
        v_EF01 &= 0xF7;

        /* TX MO 14 (0xEFE0): DME1 */
#if SW_GEN >= 0x0110AB
        v_EFE6 = 0x88;
#else
        v_EFE6 = 0x68;
#endif
        w_FD36 = 0;
        b_FD36_0 = b_FD26_0;
        b_FD36_1 = b_FD84_1;
        w_D338--;
        if (w_D338 == 0) {
            w_D338 = 50;
            if (b_FD1A_8 && !b_FD5A_12)
                b_FD1C_2 = 1;
            else
                b_FD1C_2 = 0;
            b_FD1A_8 = 0;
        }
        b_FD36_2 = b_FD1C_2;
        switch (v_C612) {
        case 2:
            b_FD36_4 = 1;
            break;
        case 1:
            b_FD36_5 = 1;
            break;
        case 3:
            b_FD36_4 = 1;
            b_FD36_5 = 1;
            break;
        }
        b_FD36_7 = b_FD06_12;
        v_EFE7 = v_FD36;
        v_EFEB = f_603AA(w_FB16, c_486AA);
        v_EFE8 = f_603AA(w_FB18, c_486AA);
        rpm = f_60578(w_FA22 << 3, 0xCCCC);
        v_EFE9 = (uint8)rpm;
        v_EFEA = (uint8)(rpm >> 8);
        v_EFEC = f_603AA(w_FB14, c_486AA);
        v_EFED = 0;
#if SW_GEN >= 0x0110C6
        v_EFEE = f_603AA(f_60578(w_FB1E, w_FB28), c_486AA);
        v_EFEF = 0;
#else
#if SW_GEN >= 0x0110AB
        v_EFEE = f_603AA(w_FB1E, c_486AA);
        v_EFEF = 0;
#else
        w_EFEE = 0;
#endif
#endif
        w_EFE0 = 0x6595;

        /* TX MO 13 (0xEFD0): DME2 */
        v_EFD6 = 0x78;
#if SW_GEN < 0x0110AB
        v_C370--;
#endif
        if (v_C370 == 0) {
            v_C370 = 7;
            switch (v_C36F) {
            case 0:
                v_EFD7 = 0x11;
                if (b_FD26_0)
                    v_C36F = 2;
                break;
            case 2:
                w_FD36 = 0;
                b_FD36_0 = b_FD3A_10;
                b_FD36_1 = b_FD80_13;
                b_FD36_2 = b_FD80_13;
                if (b_FD80_4)
                    w_FD36 |= (v_C246 & 7) << 3;
                v_EFD7 = v_FD36 | 0x80;
                if (b_FD26_0)
                    v_C36F = 3;
                break;
            case 3:
                v_EFD7 = (uint8)(c_486AA >> 4) | 0xC0;
                if (b_FD26_0)
                    v_C36F = 0;
                break;
            default:
                v_C36F = 0;
                v_EFD7 = 0x11;
                break;
            }
        }
#if SW_GEN >= 0x0110AB
        else {
            v_C370--;
        }
#endif
        v_EFD8 = v_C379;
        w_FD36 = 0;
        b_FD36_0 = b_FD02_14;
        v_EFDA = v_FD36;
#if SW_GEN >= 0x0110AB
        if (w_F970 > c_48770 || v_C424 > CAN_COOL_LIM) {
            b_FD36_3 = 1;
#if SW_GEN >= 0x0110C6
            b_FD1C_9 = 1;
#endif
        } else {
            b_FD36_3 = 0;
#if SW_GEN >= 0x0110C6
            b_FD1C_9 = 0;
#endif
        }
#if SW_GEN >= 0x0110C6
        w_FD36 = (w_FD36 & 0x001F) | ((uint16)v_CE6B << 5);
#endif
        v_EFDA = v_FD36;
#endif

        if (b_FD5C_3 && b_FD5C_2) {
            tmp = 0xFF;
        } else {
#if SW_GEN >= 0x0110C6
            w_FD64;
            if (w_E0AC < w_E0A4)
                tmp = (uint8)(w_E0A4 >> 8);
            else
                tmp = (uint8)(w_E0AC >> 8);
            if (tmp >= 0xC9)
                tmp = 0xFE;
            else
                tmp = (uint8)(((uint16)tmp * 254U) / 201U);
            if (b_FD5E_7 && v_C612 == 3 && tmp > c_48437)
                tmp = c_48437;
#else
            {
                extern uint8 v_FAA7;
                tmp = (uint8)(((uint16)v_FAA7 * 254U) / 201U);
                if (b_FD5E_7 && v_C612 == 3 && tmp > c_48437)
                    tmp = c_48437;
                else if (v_FAA7 >= 0xC9)
                    tmp = 0xFE;
            }
#endif
        }
        v_EFDC = tmp;

#if SW_GEN < 0x0110AB
        b_FD36_1 = 1;
        b_FD36_0 = 1;
#endif
        w_FD36 = 0;
        if (!b_FD64_14) {
            b_FD36_0 = b_FD02_11 | b_FD02_13;
        } else {
            b_FD36_1 = 1;
            b_FD36_0 = 1;
        }
        switch (v_CE6D) {
        case 1:
        case 2:
            w_FD36 = (w_FD36 & 0xFFC7) | 0x08;
            break;
        case 3:
            w_FD36 = (w_FD36 & 0xFFC7) | 0x28;
            break;
        case 4:
            w_FD36 = (w_FD36 & 0xFFC7) | 0x18;
            break;
        case 5:
            w_FD36 = (w_FD36 & 0xFFC7) | 0x38;
            break;
        default:
            w_FD36 = w_FD36 & 0xFFC7;
            break;
        }
        if (b_FD1C_4)
            w_FD36 = w_FD36 | 0x00C0;
        else
            w_FD36 = w_FD36 & 0xFF3F;
        v_EFDD = v_FD36;
        v_EFD9 = 0;
        v_EFDB = 0;
        w_EFDE = 0;
        w_EFD0 = 0x6595;

        /* TX MO 12 (0xEFC0): DME4 */
        v_EFC6 = 0x48;
        w_FD36 = 0;
        if (!b_FD78_5)
            b_FD36_1 = b_FD1C_0;
        else
            b_FD36_1 = b_FD1C_1;
#if SW_GEN >= 0x0110AD
        if (c_4828B != 0)
            b_FD36_3 = 0;
        else
            b_FD36_3 = b_FD64_3;
#else
        b_FD36_3 = b_FD64_3;
#endif
        b_FD36_4 = can_tx_flag4();
        v_EFC7 = v_FD36;

        f_60882(c_48A0C, v_C438);
        l_F968 = f_74C78() * f_609D8(c_49CEA) + w_D33C;
        w_D33A += w_F96A;
        w_D33C = w_F968;
        w_EFC8 = w_D33A;

        w_FD36 = 0;
        if (b_FD26_0 && v_C424 > c_483DD) {
            if (!b_FD3C_0 || v_C17F >= c_483DD) {
                if (v_C17F < c_483DD || v_C424 > v_C17F) {
                    if (w_F970 > c_48790)
                        b_FD1A_11 = 1;
                } else {
                    b_FD1A_11 = 1;
                }
            }
        } else {
            if (f_601F8(c_483DD, c_483E1) > v_C424)
                b_FD1A_11 = 0;
        }
        if (!b_FD78_6)
            b_FD36_3 = b_FD1A_11;
        else
#if SW_GEN >= 0x0110AB
            b_FD36_3 = b_FD1A_12;
#else
            b_FD36_3 = 0;
#endif
        v_EFCA = v_FD36;
        v_EFCB = 0;
        w_EFCC = 0;
        w_EFCE = 0;
        w_EFC0 = 0x6595;
    } else if (w_F972 >= 11) {
        b_FD1A_7 = 1;
    }

    b_FD98_3 = 1;
}

