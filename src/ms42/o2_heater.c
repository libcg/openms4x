/*
 * o2_heater.c - MS42 dual-bank pre-cat and post-cat O2 sensor heater control
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

/* SFR / ESFR registers */
extern volatile uint16 CCM4_FF22;
extern volatile uint16 e_F160;
extern volatile bit b_F160_6;
extern bit b_FDA4_8, b_FDA4_9, b_FDA4_12, b_FDA4_13;
extern bit b_FFD4_0, b_FFD4_1, b_FFD4_4, b_FFD4_5;

/* Bit-addressable flags */
extern bit b_FD02_10;
extern bit b_FD04_9, b_FD04_10, b_FD04_11, b_FD04_12;
extern bit b_FD0C_6, b_FD0C_7, b_FD0C_8, b_FD0C_9, b_FD0C_10, b_FD0C_11, b_FD0C_12;
extern bit b_FD0C_13, b_FD0C_14, b_FD0C_15;
extern bit b_FD0E_0, b_FD0E_1, b_FD0E_2, b_FD0E_3, b_FD0E_4, b_FD0E_5, b_FD0E_6, b_FD0E_7;
extern bit b_FD0E_9, b_FD0E_10, b_FD0E_11;
extern bit b_FD18_2, b_FD18_3;
extern bit b_FD26_0, b_FD26_3, b_FD26_6, b_FD26_9, b_FD26_12;
extern bit b_FD3C_0, b_FD3C_5;
extern bit b_FD82_6;
extern bit b_FD86_4, b_FD86_5, b_FD86_6, b_FD86_7, b_FD86_8, b_FD86_9, b_FD86_10, b_FD86_11;

/* RAM state */
extern uint8  v_C1C0, v_C1C2, v_C1C4, v_C1C8, v_C1C9;
extern uint8  v_C1E8, v_C1E9, v_C1EE, v_C1EF, v_C1F0, v_C1F1;
extern uint8  v_C1F2, v_C1F3, v_C1F8, v_C1F9, v_C1FA, v_C1FB;
extern uint16 w_C1EA, w_C1EC, w_C1F4, w_C1F6;
extern uint8  v_C37C, v_C422, v_C42E;
extern uint8  fmon_fault_type; /* 0xC62E */
extern uint8  v_C722, v_C72E, v_C738, v_C73A, v_C746, v_C750;
extern uint8  v_C752, v_C75E, v_C768, v_C76A, v_C776, v_C780;
extern uint16 w_CECA, w_CECC, w_CECE, w_CED0, w_CEEA, w_CEEC, w_CEEE, w_CEF0;
extern uint16 w_CF32, w_CF34, w_CF36, w_CF38;
extern uint8  v_CF3A, v_CF3B, v_CF40, v_CF41, v_CF42, v_CF43;
extern uint8  v_CF44, v_CF45, v_CF4A, v_CF4B, v_CF4C, v_CF4D;
extern uint16 w_CF3C, w_CF3E, w_CF46, w_CF48;
extern uint16 w_CFE4, w_D00C;
extern uint16 w_E33C, w_E426;
extern uint8  v_E5A0, v_E5A1;
extern sint8  sb_E5C0, sb_E5C1, sb_E5C2, sb_E5C3;
extern uint8  v_E63C, v_E63D, v_E63E, v_E63F;
extern volatile uint16 w_F968;
extern uint16 w_F9E2, w_F9EC, w_F9F4;
extern uint8  v_FA45;
extern uint16 w_FA48;
extern uint16 w_FB56, w_FB5A, w_FB5E, w_FB62;

/* Calibration constants */
extern const uint8  c_48187, c_48188;
extern const uint8  c_48230, c_48231, c_4823F;
extern const uint8  c_48343, c_4834F;
extern const uint8  c_4838F, c_48390, c_48391, c_48392, c_48393, c_48394, c_48395, c_48396, c_48397, c_48398;
extern const uint16 c_4868E, c_4871A, c_4871C, c_48722, c_487A6;
extern const uint8  c_48D46[], c_48D4D[], c_4907D[], c_49086[];
extern const uint8  c_4DE83[], c_4DE89[], c_4F70C[], c_4F73C[], c_4F76C[];
extern const uint8  c_522E8[], c_52308[], c_52328[], c_52348[];

/* Helpers */
extern void   f_24722(uint8 *rec, const uint8 *cfg);
extern void   f_361F2(uint8 *p, uint8 tgt, uint8 up, uint8 dn);
extern uint16 f_36242(uint16 x);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_605EC(uint8 a, uint8 b);
extern uint8  f_606E2(uint8 a, uint8 b);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern uint8  f_609A4(const uint8 *tbl);
extern void   f_60B40(const uint8 *tbl, uint8 x);
extern void   f_60B66(const uint8 *tbl, uint8 x);
extern uint8  f_60BDE(const uint8 *tbl);
extern uint8  f_60BF6(const uint8 *tbl);

#define CLAMP_DUTY(v, out) { \
    if ((v) < 3) \
        (v) = 3; \
    else if ((v) > 0xFE) \
        (v) = 0xFE; \
    (out) = (uint16)(((uint32)((uint16)(v) << 8) * 100U) >> 16); \
}

#define PRECAT_T2_OFF() { \
    _bfld(CCM4_FF22, 0x000F, 0x0000); \
    b_F160_6 = 0; \
    b_F160_6 = 0; \
    b_FDA4_12 = 0; \
    b_FFD4_4 = 1; \
    b_FDA4_13 = 0; \
    b_FFD4_5 = 1; \
}

#define PRECAT_SHUTDOWN() { \
    v_C1C0 = 0; \
    v_C37C = 0; \
    b_FD0C_6 = 0; \
    b_FD0C_7 = 0; \
    b_FD0E_9 = 0; \
    b_FD0C_12 = 0; \
    b_FD0C_10 = 0; \
    b_FD0C_9 = 0; \
    b_FD0C_8 = 0; \
    b_FD0E_10 = 0; \
    v_C1C4 = 0; \
    b_FD26_3 = 0; \
    b_FDA4_12 = 0; \
    b_FFD4_4 = 1; \
    v_CF40 = 0; \
    v_CF42 = 0; \
    v_CF43 = 0; \
    w_CF3C = 0; \
    w_E33C &= 0xFFDF; \
    w_F9EC = 0; \
    w_F9E2 = 0; \
    PRECAT_T2_OFF(); \
    b_FD0C_15 = 0; \
    b_FD0C_14 = 0; \
    b_FD0C_13 = 0; \
    b_FD26_9 = 0; \
    b_FDA4_13 = 0; \
    b_FFD4_5 = 1; \
    v_CF4A = 0; \
    v_CF4C = 0; \
    v_CF4D = 0; \
    w_CF46 = 0; \
    w_E426 &= 0xFFDF; \
}

#define POSTCAT_SHUTDOWN() { \
    v_C1C9 = 0; \
    b_FD0E_1 = 0; \
    b_FD0E_11 = 0; \
    b_FD26_6 = 0; \
    b_FDA4_8 = 0; \
    b_FFD4_0 = 1; \
    v_C1EE = 0; \
    v_C1F0 = 0; \
    v_C1F1 = 0; \
    w_C1EA = 0; \
    w_E33C &= 0xFFBF; \
    v_C1C8 = 0; \
    w_F9F4 = 0; \
    b_FD0E_4 = 0; \
    b_FD0E_5 = 0; \
    b_FD26_12 = 0; \
    b_FDA4_9 = 0; \
    b_FFD4_1 = 1; \
    v_C1F8 = 0; \
    v_C1FA = 0; \
    v_C1FB = 0; \
    w_C1F4 = 0; \
    w_E426 &= 0xFFBF; \
    b_FD0E_4 = 0; \
}

#if SW_GEN >= 0x0110C6

void f_34A1C(void) /* 0110C6: 0x34A1C */
{
    uint8 r6;

    if (!b_FD02_10) {
        switch (v_C1C0) {
        case 0:
            if (!b_FD3C_0) {
                if (b_FD18_2) {
                    PRECAT_T2_OFF();
                    if (!b_FD0C_11)
                        v_CF40 = 0xFF;
                    else
                        v_CF40 = v_CF43;
                    CLAMP_DUTY(v_CF40, w_FB56);
                    b_FD26_3 = 1;
                    v_E63C = 0;
                    if (b_FD04_10 || b_FD04_12) {
                        if (!b_FD0E_0)
                            v_CF4A = 0xFF;
                        else
                            v_CF4A = v_CF4D;
                        CLAMP_DUTY(v_CF4A, w_FB5E);
                        b_FD26_9 = 1;
                        v_E63E = 0x19;
                    }
                    v_C1C4 = c_48343;
                    if (v_C1C4 <= 1) {
                        v_C1C0 = 5;
                        b_FD0C_12 = 0;
                        w_F9E2 = c_487A6 + 1;
                        w_F9EC = (uint16)c_4834F + 1;
                    } else {
                        v_C1C0 = 4;
                    }
                } else {
                    _trap(0x65);
                    _bfld(CCM4_FF22, 0x000F, 0x000E);
                    _bfld(e_F160, 0x00FF, 0x00D8);
                    v_CF40 = v_CF42 = 0x80;
                    v_CF4A = v_CF4C = 0x80;
                    v_C1C0 = 2;
                }
            }
            break;

        case 2:
            if (b_FD18_2) {
                PRECAT_T2_OFF();
                if (!b_FD0C_11)
                    v_CF40 = 0xFF;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                b_FD26_3 = 1;
                v_E63C = 0;
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = 0xFF;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                    b_FD26_9 = 1;
                    v_E63E = 0x19;
                }
                v_C1C4 = c_48343;
                if (v_C1C4 <= 1) {
                    v_C1C0 = 5;
                    b_FD0C_12 = 0;
                    w_F9E2 = c_487A6 + 1;
                    w_F9EC = (uint16)c_4834F + 1;
                } else {
                    v_C1C0 = 4;
                }
            } else {
                if (v_E5A0 < c_4823F && (!(b_FD04_10 || b_FD04_12) || v_E5A1 < c_4823F)) {
                    PRECAT_T2_OFF();
                    f_60B40(c_4907D, v_C42E);
                    f_60B66(c_49086, v_FA45);
                    v_CF42 = f_60BF6(c_4F73C);
                    v_CF41 = f_605EC(v_CF42, c_48231);
                    f_60B40(c_48D4D, v_C422);
                    v_CF40 = v_CF41 = f_606E2(v_CF41, f_60BDE(c_4DE89));
                    CLAMP_DUTY(v_CF40, w_FB56);
                    b_FD26_3 = 1;
                    v_E63C = 0;
                    if (b_FD04_10 || b_FD04_12) {
                        f_60B40(c_4907D, v_C42E);
                        f_60B66(c_49086, v_FA45);
                        v_CF4C = f_60BF6(c_4F76C);
                        v_CF4B = f_605EC(v_CF4C, c_48231);
                        f_60B40(c_48D4D, v_C422);
                        v_CF4A = v_CF4B = f_606E2(v_CF4B, f_60BDE(c_4DE89));
                        CLAMP_DUTY(v_CF4A, w_FB5E);
                        b_FD26_9 = 1;
                        v_E63E = 0x19;
                    }
                    b_FD0C_12 = 1;
                    v_C1C0 = 3;
                }
            }
            break;

        case 3:
            b_FD0C_6 = 1;
            if (b_FD18_2) {
                if (!b_FD0C_11)
                    v_CF40 = 0xFF;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = 0xFF;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
                v_C1C4 = c_48343;
                if (v_C1C4 <= 1) {
                    v_C1C0 = 5;
                    b_FD0C_12 = 0;
                    w_F9E2 = c_487A6 + 1;
                    w_F9EC = (uint16)c_4834F + 1;
                } else {
                    v_C1C0 = 4;
                }
            } else {
                if (!b_FD0C_11) {
                    f_60B40(c_4907D, v_C42E);
                    f_60B66(c_49086, v_FA45);
                    v_CF42 = f_60BF6(c_4F73C);
                    v_CF41 = f_605EC(v_CF42, c_48231);
                    f_60B40(c_48D4D, v_C422);
                    v_CF41 = f_606E2(v_CF41, f_60BDE(c_4DE89));
                    if (!b_FD0C_12)
                        v_CF40 = v_CF41;
                    else
                        f_361F2(&v_CF40, v_CF41, c_48394, c_48391);
                } else {
                    v_CF40 = v_CF43;
                }
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0) {
                        f_60B40(c_4907D, v_C42E);
                        f_60B66(c_49086, v_FA45);
                        v_CF4C = f_60BF6(c_4F76C);
                        v_CF4B = f_605EC(v_CF4C, c_48231);
                        f_60B40(c_48D4D, v_C422);
                        v_CF4B = f_606E2(v_CF4B, f_60BDE(c_4DE89));
                        if (!b_FD0C_12)
                            v_CF4A = v_CF4B;
                        else
                            f_361F2(&v_CF4A, v_CF4B, c_48394, c_48391);
                    } else {
                        v_CF4A = v_CF4D;
                    }
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
                b_FD0C_12 = 1;
            }
            break;

        case 4:
            b_FD0C_6 = 1;
            if (v_C1C4 <= 1) {
                v_C1C0 = 5;
                f_60B40(c_4907D, v_C42E);
                f_60B66(c_49086, v_FA45);
                v_CF41 = v_CF42 = f_60188(f_60BF6(c_4F73C), sb_E5C2);
                if (!b_FD0C_11)
                    v_CF40 = v_CF42;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    v_CF4B = v_CF4C = f_60188(f_60BF6(c_4F76C), sb_E5C3);
                    if (!b_FD0E_0)
                        v_CF4A = v_CF4C;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
                b_FD0C_12 = 1;
                w_F9E2 = c_487A6;
                if (c_4834F == 0)
                    b_FD0E_9 = 1;
                else
                    w_F9EC = c_4834F;
            } else {
                v_C1C4--;
                if (!b_FD0C_11)
                    v_CF40 = 0xFF;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = 0xFF;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
            }
            break;

        case 5:
            b_FD0C_6 = 1;
            if (b_FD3C_5) {
                f_60882(c_48D46, v_C42E);
                v_C1C2 = f_609A4(c_4DE83);
            }
            f_60B40(c_4907D, v_C42E);
            f_60B66(c_49086, v_FA45);
            v_CF41 = f_60188(f_60BF6(c_4F73C), sb_E5C2);
            if (b_FD0C_12)
                f_361F2(&v_CF42, v_CF41, c_48393, c_48390);
            if (b_FD3C_5)
                f_361F2(&v_CF40, c_48397, v_C1C2, v_C1C2);
            else
                v_CF40 = v_CF42;
            if (b_FD0C_11)
                v_CF40 = v_CF43;
            CLAMP_DUTY(v_CF40, w_FB56);
            if (b_FD04_10 || b_FD04_12) {
                v_CF4B = f_60188(f_60BF6(c_4F76C), sb_E5C3);
                if (b_FD0C_12)
                    f_361F2(&v_CF4C, v_CF4B, c_48393, c_48390);
                if (b_FD3C_5)
                    f_361F2(&v_CF4A, c_48398, v_C1C2, v_C1C2);
                else
                    v_CF4A = v_CF4C;
                if (b_FD0E_0)
                    v_CF4A = v_CF4D;
                CLAMP_DUTY(v_CF4A, w_FB5E);
            }
            b_FD0C_12 = 1;
            if (b_FD26_0) {
                if (!b_FD86_4) {
                    w_F968 = w_CF32;
                    w_CF32 = 0xFFFF;
                    if (w_F968 != 0xFFFF) {
                        b_FD0C_8 = 1;
                        w_CF3E = w_F968;
                        w_CF3C = f_36242(w_F968);
                        v_C37C = 2;
                        b_FD0C_9 = 1;
                        if (w_CF3C >= c_48722)
                            b_FD0C_10 = 1;
                        else
                            b_FD0C_10 = 0;
                    } else {
                        b_FD0C_8 = 0;
                    }
                } else {
                    if (v_C722 & 6)
                        w_CF3C = 0xFFFF;
                    else if (v_C722 & 1)
                        w_CF3C = 0;
                }
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD86_6) {
                        w_F968 = w_CF34;
                        w_CF34 = 0xFFFF;
                        if (w_F968 != 0xFFFF) {
                            b_FD0C_13 = 1;
                            w_CF48 = w_F968;
                            w_CF46 = f_36242(w_F968);
                            b_FD0C_14 = 1;
                            if (w_CF46 >= c_48722)
                                b_FD0C_15 = 1;
                            else
                                b_FD0C_15 = 0;
                        } else {
                            b_FD0C_13 = 0;
                        }
                    } else {
                        if (v_C73A & 6)
                            w_CF46 = 0xFFFF;
                        else if (v_C73A & 1)
                            w_CF46 = 0;
                    }
                }
                if (b_FD0C_8 && v_CF3A < c_48187) {
                    if (!b_FD86_4 && b_FD0E_10 && w_FA48 < c_4868E && v_CF40 > c_48395) {
                        if (w_CF3C < c_4871C || w_CF3C > c_4871A)
                            v_CF3B++;
                        v_CF3A++;
                        if (v_CF3B > c_48188) {
                            fmon_fault_type = 8;
                            if (!b_FD26_0)
                                goto b1_pre_clr;
                            f_24722(&v_C72E, c_522E8);
                            b_FD86_5 = b_FD82_6;
                            if (v_C738 & 0x20)
                                w_CFE4 &= 0xFFDF;
                            goto b1_pre_done;
                        } else if (v_CF3A >= c_48187) {
                            if (b_FD26_0) {
                                f_24722(&v_C72E, c_522E8);
                                b_FD86_5 = b_FD82_6;
                                if (v_C738 & 0x20)
                                    w_CFE4 &= 0xFFDF;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_D00C &= 0xFFDF;
                            w_CECA = v_CF3B;
                            w_CECE = c_48188;
                        }
                    } else {
                        v_CF3B = 0;
                        v_CF3A = 0;
                    }
                    goto b1_pre_end;
                b1_pre_clr:
                    fmon_fault_type = 0;
                b1_pre_done:
                    w_CECA = v_CF3B;
                    w_CECE = c_48188;
                    v_CF3A = 0xFF;
                b1_pre_end:;
                }
                if ((b_FD04_10 || b_FD04_12) && b_FD0C_13 && v_CF44 < c_48187) {
                    if (!b_FD86_6 && b_FD0E_10 && w_FA48 < c_4868E && v_CF4A > c_48395) {
                        if (w_CF46 < c_4871C || w_CF46 > c_4871A)
                            v_CF45++;
                        v_CF44++;
                        if (v_CF45 > c_48188) {
                            fmon_fault_type = 8;
                            if (b_FD26_0) {
                                f_24722(&v_C746, c_52308);
                                b_FD86_7 = b_FD82_6;
                                if (v_C750 & 0x20)
                                    w_CFE4 &= 0xFF7F;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_CEEA = v_CF45;
                            w_CEEE = c_48188;
                            v_CF44 = 0xFF;
                        } else if (v_CF44 >= c_48187) {
                            if (b_FD26_0) {
                                f_24722(&v_C746, c_52308);
                                b_FD86_7 = b_FD82_6;
                                if (v_C750 & 0x20)
                                    w_CFE4 &= 0xFF7F;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_D00C &= 0xFF7F;
                            w_CEEA = v_CF45;
                            w_CEEE = c_48188;
                        }
                    } else {
                        v_CF45 = 0;
                        v_CF44 = 0;
                    }
                }
            }
            break;

        default:
            PRECAT_SHUTDOWN();
        }
    } else {
        PRECAT_SHUTDOWN();
    }

    if (b_FD04_11 || b_FD04_12) {
        if ((!b_FD02_10 && b_FD0E_5) || (!b_FD02_10 && b_FD18_3)) {
            if (!b_FD3C_0) {
                switch (v_C1C9) {
                case 0:
                    if (b_FD18_3) {
                        v_C1C8 = c_48343 - 1;
                        if (v_C1C8 > 1)
                            v_C1C9 = 4;
                        else
                            v_C1C9 = 5;
                        v_C1EE = 0xFF;
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        b_FD26_6 = 1;
                        v_E63D = 0x32;
                        if (b_FD04_12) {
                            v_C1F8 = 0xFF;
                            CLAMP_DUTY(v_C1F8, w_FB62);
                            b_FD26_12 = 1;
                            v_E63F = 0x4B;
                        }
                    } else {
                        v_C1C9 = 3;
                        f_60B40(c_4907D, v_C42E);
                        f_60B66(c_49086, v_FA45);
                        v_C1EF = v_C1F9 = f_60BF6(c_4F70C);
                        v_C1F0 = f_60188(f_605EC(v_C1EF, c_48230), sb_E5C0);
                        f_60B40(c_48D4D, v_C422);
                        v_C1EE = v_C1F0 = f_606E2(v_C1F0, f_60BDE(c_4DE89));
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        b_FD26_6 = 1;
                        v_E63D = 0x32;
                        if (b_FD04_12) {
                            v_C1FA = f_60188(f_605EC(v_C1F9, c_48230), sb_E5C1);
                            f_60B40(c_48D4D, v_C422);
                            v_C1F8 = v_C1FA = f_606E2(v_C1FA, f_60BDE(c_4DE89));
                            CLAMP_DUTY(v_C1F8, w_FB62);
                            b_FD26_12 = 1;
                            v_E63F = 0x4B;
                        }
                    }
                    break;

                case 3:
                    if (b_FD18_3) {
                        v_C1C8 = c_48343 - 1;
                        if (v_C1C8 > 1)
                            v_C1C9 = 4;
                        else
                            v_C1C9 = 5;
                        v_C1EE = 0xFF;
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        if (b_FD04_12) {
                            v_C1F8 = 0xFF;
                            CLAMP_DUTY(v_C1F8, w_FB62);
                        }
                    } else {
                        f_60B40(c_4907D, v_C42E);
                        f_60B66(c_49086, v_FA45);
                        v_C1EF = v_C1F9 = f_60BF6(c_4F70C);
                        v_C1F0 = v_C1FA = f_605EC(v_C1EF, c_48230);
                        v_C1F0 = f_60188(v_C1F0, sb_E5C0);
                        f_60B40(c_48D4D, v_C422);
                        v_C1F0 = f_606E2(v_C1F0, f_60BDE(c_4DE89));
                        f_361F2(&v_C1EE, v_C1F0, c_48392, c_4838F);
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        if (b_FD04_12) {
                            v_C1FA = f_60188(v_C1FA, sb_E5C1);
                            f_60B40(c_48D4D, v_C422);
                            v_C1FA = f_606E2(v_C1FA, f_60BDE(c_4DE89));
                            f_361F2(&v_C1F8, v_C1FA, c_48392, c_4838F);
                            CLAMP_DUTY(v_C1F8, w_FB62);
                        }
                    }
                    break;

                case 4:
                    if (!b_FD0E_2)
                        v_C1EE = 0xFF;
                    else
                        v_C1EE = v_C1F1;
                    CLAMP_DUTY(v_C1EE, w_FB5A);
                    if (b_FD04_12) {
                        if (!b_FD0E_6)
                            v_C1F8 = 0xFF;
                        else
                            v_C1F8 = v_C1FB;
                        CLAMP_DUTY(v_C1F8, w_FB62);
                    }
                    if (v_C1C8 <= 1)
                        v_C1C9 = 5;
                    else
                        v_C1C8--;
                    break;

                case 5:
                    f_60B40(c_4907D, v_C42E);
                    f_60B66(c_49086, v_FA45);
                    r6 = f_60BF6(c_4F70C);
                    v_C1EF = f_60188(r6, sb_E5C0);
                    if (!b_FD0E_1) {
                        w_F9F4 = c_487A6;
                        if (!b_FD0E_2)
                            v_C1EE = v_C1F0 = v_C1EF;
                        else
                            v_C1EE = v_C1F1;
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        b_FD26_6 = 1;
                        v_E63D = 0x32;
                    } else {
                        f_361F2(&v_C1F0, v_C1EF, c_48392, c_4838F);
                    }
                    if (b_FD3C_5)
                        f_361F2(&v_C1EE, c_48396, v_C1C2, v_C1C2);
                    else
                        v_C1EE = v_C1F0;
                    if (b_FD0E_2)
                        v_C1EE = v_C1F1;
                    CLAMP_DUTY(v_C1EE, w_FB5A);
                    if (b_FD04_12) {
                        v_C1F9 = f_60188(r6, sb_E5C1);
                        if (!b_FD0E_1) {
                            if (!b_FD0E_6)
                                v_C1F8 = v_C1FA = v_C1F9;
                            else
                                v_C1F8 = v_C1FB;
                            CLAMP_DUTY(v_C1F8, w_FB62);
                            b_FD26_12 = 1;
                            v_E63F = 0x4B;
                        } else {
                            f_361F2(&v_C1FA, v_C1F9, c_48392, c_4838F);
                        }
                        if (b_FD3C_5)
                            f_361F2(&v_C1F8, c_48396, v_C1C2, v_C1C2);
                        else
                            v_C1F8 = v_C1FA;
                        if (b_FD0E_6)
                            v_C1F8 = v_C1FB;
                        CLAMP_DUTY(v_C1F8, w_FB62);
                    }
                    b_FD0E_1 = 1;
                    if (b_FD26_0) {
                        if (!b_FD86_8) {
                            w_F968 = w_CF36;
                            w_CF36 = 0xFFFF;
                            if (w_F968 != 0xFFFF) {
                                b_FD0E_3 = 1;
                                w_C1EC = w_F968;
                                w_C1EA = f_36242(w_F968);
                            } else {
                                b_FD0E_3 = 0;
                            }
                        } else {
                            if (v_C752 & 6)
                                w_C1EA = 0xFFFF;
                            else if (v_C752 & 1)
                                w_C1EA = 0;
                        }
                        if (b_FD0E_3 && v_C1E8 < c_48187) {
                            if (!b_FD86_8 && b_FD0E_11 && w_FA48 < c_4868E && v_C1EE > c_48395) {
                                if (w_C1EA < c_4871C || w_C1EA > c_4871A)
                                    v_C1E9++;
                                v_C1E8++;
                                if (v_C1E9 > c_48188) {
                                    fmon_fault_type = 8;
                                    if (!b_FD26_0)
                                        goto b1_post_clr;
                                    f_24722(&v_C75E, c_52328);
                                    b_FD86_9 = b_FD82_6;
                                    if (v_C768 & 0x20)
                                        w_CFE4 &= 0xFDFF;
                                    goto b1_post_done;
                                } else if (v_C1E8 >= c_48187) {
                                    if (b_FD26_0) {
                                        f_24722(&v_C75E, c_52328);
                                        b_FD86_9 = b_FD82_6;
                                        if (v_C768 & 0x20)
                                            w_CFE4 &= 0xFDFF;
                                    } else {
                                        fmon_fault_type = 0;
                                    }
                                    w_D00C &= 0xFDFF;
                                    w_CECC = v_C1E9;
                                    w_CED0 = c_48188;
                                }
                            } else {
                                v_C1E9 = 0;
                                v_C1E8 = 0;
                            }
                            goto b1_post_end;
                        b1_post_clr:
                            fmon_fault_type = 0;
                        b1_post_done:
                            w_CECC = v_C1E9;
                            w_CED0 = c_48188;
                            v_C1E8 = 0xFF;
                        b1_post_end:;
                        }
                        if (b_FD04_12) {
                            if (!b_FD86_10) {
                                w_F968 = w_CF38;
                                w_CF38 = 0xFFFF;
                                if (w_F968 != 0xFFFF) {
                                    b_FD0E_7 = 1;
                                    w_C1F6 = w_F968;
                                    w_C1F4 = f_36242(w_F968);
                                } else {
                                    b_FD0E_7 = 0;
                                }
                            } else {
                                if (v_C76A & 6)
                                    w_C1F4 = 0xFFFF;
                                else if (v_C76A & 1)
                                    w_C1F4 = 0;
                            }
                            if (b_FD0E_7 && v_C1F2 < c_48187) {
                                if (!b_FD86_10 && b_FD0E_11 && w_FA48 < c_4868E && v_C1F8 > c_48395) {
                                    if (w_C1F4 < c_4871C || w_C1F4 > c_4871A)
                                        v_C1F3++;
                                    v_C1F2++;
                                    if (v_C1F3 > c_48188) {
                                        fmon_fault_type = 8;
                                        if (b_FD26_0) {
                                            f_24722(&v_C776, c_52348);
                                            b_FD86_11 = b_FD82_6;
                                            if (v_C780 & 0x20)
                                                w_CFE4 &= 0xF7FF;
                                        } else {
                                            fmon_fault_type = 0;
                                        }
                                        w_CEEC = v_C1F3;
                                        w_CEF0 = c_48188;
                                        v_C1F2 = 0xFF;
                                    } else if (v_C1F2 >= c_48187) {
                                        if (b_FD26_0) {
                                            f_24722(&v_C776, c_52348);
                                            b_FD86_11 = b_FD82_6;
                                            if (v_C780 & 0x20)
                                                w_CFE4 &= 0xF7FF;
                                        } else {
                                            fmon_fault_type = 0;
                                        }
                                        w_D00C &= 0xF7FF;
                                        w_CEEC = v_C1F3;
                                        w_CEF0 = c_48188;
                                    }
                                } else {
                                    v_C1F3 = 0;
                                    v_C1F2 = 0;
                                }
                            }
                        }
                    }
                    break;

                default:
                    POSTCAT_SHUTDOWN();
                }
            }
        } else {
            POSTCAT_SHUTDOWN();
        }
    }
}

#elif SW_GEN >= 0x0110AB

extern void   f_608CA(const uint8 *tbl, uint8 x);
extern uint8  f_60A0C(const uint8 *tbl);
extern uint16 f_601AE(uint16 a, uint16 b);
extern void   f_60B90(const uint16 *tbl, uint16 x);
extern uint16 f_60BEA(const uint16 *tbl);
extern uint16 f_60C10(const uint16 *tbl);
extern uint16 f_60220(uint16 a, uint16 b);

extern bit b_FD84_6, b_FD06_7;
extern uint8 v_C424, v_C425;

extern const uint8  c_ad_o2_cal[];     /* 0110AD: 0x4831C */
extern const uint16 c_ad_o2_wcal[];    /* 0110AD: 0x48692 */
#define c_ad_o2_t2_cnt   c_ad_o2_cal[4]
#if SW_GEN >= 0x0110AD
#define c_ad_o2_dew_t    c_ad_o2_cal[0x3B]
#define c_ad_o2_dew_lim  c_ad_o2_cal[0x5C]
#define c_ad_o2_r_hi     c_ad_o2_wcal[31]
#else
#define c_ad_o2_dew_t    c_ad_o2_cal[0x3A]
#define c_ad_o2_dew_lim  c_ad_o2_cal[0x5B]
#define c_ad_o2_r_hi     c_ad_o2_wcal[30]
#endif
extern const uint8  c_ad_o2_48CF8[];  /* 0110AD: 0x48CF8 0110AB: 0x48CF8 */
extern const uint8  c_ad_o2_48CFF[];  /* 0110AD: 0x48CFF 0110AB: 0x48CFF */
extern const uint8  c_ad_o2_48FF3[];  /* 0110AD: 0x48FF3 0110AB: 0x48FF3 */
extern const uint8  c_ad_o2_48FF8[];  /* 0110AD: 0x48FF8 0110AB: 0x48FF8 */
extern const uint8  c_ad_o2_49014[];  /* 0110AD: 0x49014 0110AB: 0x49014 */
extern const uint16 c_ad_o2_496F0[];  /* 0110AD: 0x496F0 0110AB: 0x496F0 */
extern const uint16 c_ad_o2_4CC64[];  /* 0110AD: 0x4CC64 0110AB: 0x4CC64 */
extern const uint16 c_ad_o2_4CC70[];  /* 0110AD: 0x4CC70 0110AB: 0x4CC70 */
extern const uint8  c_ad_o2_4DDA6[];  /* 0110AD: 0x4DDA6 0110AB: 0x4DDA6 */
extern const uint8  c_ad_o2_4F6BB[];  /* 0110AD: 0x4F6BB 0110AB: 0x4F6BB */
extern const uint8  c_ad_o2_4F761[];  /* 0110AD: 0x4F761 0110AB: 0x4F761 */

extern uint8  v_ad_o2_t2_rem;           /* 0110AD: 0xC1C1 0110AB: 0xC1C1 */
extern uint16 w_ad_o2_ram[];           /* 0110AD: 0xCEB0 */
#define w_ad_o2_ramp_cnt w_ad_o2_ram[6]
#define w_ad_o2_dew_acc  w_ad_o2_ram[0x15]
extern volatile uint8 v_ad_o2_dew_hi;  /* 0110AD: 0xCEDB */

void f_34A1C(void) /* 0110C6: 0x34A1C */
{
    uint8 r6;

    if (!b_FD02_10) {
        switch (v_C1C0) {
        case 0:
            if (!b_FD3C_0) {
                if (!b_FD84_6)
                    r6 = v_C425;
                else
                    r6 = c_ad_o2_dew_t;
                f_608CA(c_ad_o2_48CFF, r6);
                if (!b_FD06_7)
                    r6 = v_C424;
                f_60882(c_ad_o2_48CF8, r6);
                w_ad_o2_dew_acc = (uint16)f_60A0C(c_ad_o2_4DDA6) << 8;
                if (v_ad_o2_dew_hi > c_ad_o2_dew_lim) {
                    _trap(0x65);
                    _bfld(CCM4_FF22, 0x000F, 0x000E);
                    _bfld(e_F160, 0x00FF, 0x00D8);
                    v_CF40 = v_CF42 = 0x80;
                    v_CF4A = v_CF4C = 0x80;
                    v_ad_o2_t2_rem = c_ad_o2_t2_cnt;
                    v_C1C0 = 2;
                } else {
                    v_C1C0 = 1;
                }
            }
            break;

        case 1:
            if (!b_FD84_6)
                r6 = v_C425;
            else
                r6 = c_ad_o2_dew_t;
            f_60B40(c_ad_o2_49014, r6);
            w_ad_o2_dew_acc = f_601AE(w_ad_o2_dew_acc, (uint16)f_60BDE(c_ad_o2_4F761) << 5);
            if (v_ad_o2_dew_hi > c_ad_o2_dew_lim) {
                _trap(0x65);
                _bfld(CCM4_FF22, 0x000F, 0x000E);
                _bfld(e_F160, 0x00FF, 0x00D8);
                v_CF40 = v_CF42 = 0x80;
                v_CF4A = v_CF4C = 0x80;
                v_ad_o2_t2_rem = c_ad_o2_t2_cnt;
                v_C1C0 = 2;
            }
            break;

        case 2:
            v_ad_o2_t2_rem--;
            if (v_ad_o2_t2_rem == 0 ||
                (v_E5A0 < c_4823F && (!(b_FD04_10 || b_FD04_12) || v_E5A1 < c_4823F))) {
                PRECAT_T2_OFF();
                f_60B40(c_ad_o2_48FF3, v_C425);
                f_60B66(c_ad_o2_48FF8, v_C424);
                r6 = f_60BF6(c_ad_o2_4F6BB);
                v_CF40 = v_CF42 = f_60188(r6, sb_E5C2);
                CLAMP_DUTY(v_CF40, w_FB56);
                b_FD26_3 = 1;
                v_E63C = 0;
                if (b_FD04_10 || b_FD04_12) {
                    v_CF4A = v_CF4C = f_60188(r6, sb_E5C3);
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                    b_FD26_9 = 1;
                    v_E63E = 0x19;
                }
                w_ad_o2_ramp_cnt = f_60C10(c_ad_o2_4CC70);
                b_FD0C_6 = 1;
                v_C1C0 = 3;
            }
            break;

        case 3:
            f_60B90(c_ad_o2_496F0, w_FA48);
            if ((w_ad_o2_ramp_cnt = f_60220(w_ad_o2_ramp_cnt, f_60BEA(c_ad_o2_4CC64))) == 0) {
                if (!b_FD0C_11)
                    v_CF40 = 0xFF;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = 0xFF;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
                v_C1C4 = c_48343;
                if (v_C1C4 <= 1) {
                    v_C1C0 = 5;
                    b_FD0C_12 = 0;
                    w_F9E2 = c_487A6 + 1;
                    w_F9EC = (uint16)c_4834F + 1;
                } else {
                    v_C1C0 = 4;
                }
            } else {
                if (!b_FD0C_11)
                    v_CF40 = v_CF42;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = v_CF4C;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
            }
            break;

        case 4:
            if (v_C1C4 <= 1) {
                v_C1C0 = 5;
                f_60B40(c_4907D, v_C42E);
                f_60B66(c_49086, v_FA45);
                v_CF41 = v_CF42 = f_60188(f_60BF6(c_4F73C), sb_E5C2);
                if (!b_FD0C_11)
                    v_CF40 = v_CF42;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    v_CF4B = v_CF4C = f_60188(f_60BF6(c_4F76C), sb_E5C3);
                    if (!b_FD0E_0)
                        v_CF4A = v_CF4C;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
                b_FD0C_12 = 1;
                w_F9E2 = c_487A6;
                if (c_4834F == 0)
                    b_FD0E_9 = 1;
                else
                    w_F9EC = c_4834F;
            } else {
                v_C1C4--;
                if (!b_FD0C_11)
                    v_CF40 = 0xFF;
                else
                    v_CF40 = v_CF43;
                CLAMP_DUTY(v_CF40, w_FB56);
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD0E_0)
                        v_CF4A = 0xFF;
                    else
                        v_CF4A = v_CF4D;
                    CLAMP_DUTY(v_CF4A, w_FB5E);
                }
            }
            break;

        case 5:
            if (b_FD3C_5) {
                f_60882(c_48D46, v_C42E);
                v_C1C2 = f_609A4(c_4DE83);
            }
            f_60B40(c_4907D, v_C42E);
            f_60B66(c_49086, v_FA45);
            v_CF41 = f_60188(f_60BF6(c_4F73C), sb_E5C2);
            if (b_FD0C_12)
                f_361F2(&v_CF42, v_CF41, c_48393, c_48390);
            if (b_FD3C_5)
                f_361F2(&v_CF40, c_48397, v_C1C2, v_C1C2);
            else
                v_CF40 = v_CF42;
            if (b_FD0C_11)
                v_CF40 = v_CF43;
            CLAMP_DUTY(v_CF40, w_FB56);
            if (b_FD04_10 || b_FD04_12) {
                v_CF4B = f_60188(f_60BF6(c_4F76C), sb_E5C3);
                if (b_FD0C_12)
                    f_361F2(&v_CF4C, v_CF4B, c_48393, c_48390);
                if (b_FD3C_5)
                    f_361F2(&v_CF4A, c_48398, v_C1C2, v_C1C2);
                else
                    v_CF4A = v_CF4C;
                if (b_FD0E_0)
                    v_CF4A = v_CF4D;
                CLAMP_DUTY(v_CF4A, w_FB5E);
            }
            b_FD0C_12 = 1;
            if (b_FD26_0) {
                if (!b_FD86_4) {
                    w_F968 = w_CF32;
                    w_CF32 = 0xFFFF;
                    if (w_F968 != 0xFFFF) {
                        b_FD0C_8 = 1;
                        w_CF3E = w_F968;
                        w_CF3C = f_36242(w_F968);
                        v_C37C = 2;
                        b_FD0C_9 = 1;
                        if (w_CF3C >= c_48722)
                            b_FD0C_10 = 1;
                        else
                            b_FD0C_10 = 0;
                    } else {
                        b_FD0C_8 = 0;
                    }
                } else {
                    if (v_C722 & 6)
                        w_CF3C = 0xFFFF;
                    else if (v_C722 & 1)
                        w_CF3C = 0;
                }
                if (b_FD04_10 || b_FD04_12) {
                    if (!b_FD86_6) {
                        w_F968 = w_CF34;
                        w_CF34 = 0xFFFF;
                        if (w_F968 != 0xFFFF) {
                            b_FD0C_13 = 1;
                            w_CF48 = w_F968;
                            w_CF46 = f_36242(w_F968);
                            b_FD0C_14 = 1;
                            if (w_CF46 >= c_48722)
                                b_FD0C_15 = 1;
                            else
                                b_FD0C_15 = 0;
                        } else {
                            b_FD0C_13 = 0;
                        }
                    } else {
                        if (v_C73A & 6)
                            w_CF46 = 0xFFFF;
                        else if (v_C73A & 1)
                            w_CF46 = 0;
                    }
                }
                if (b_FD0C_8 && v_CF3A < c_48187) {
                    if (!b_FD86_4 && b_FD0E_10 && w_FA48 < c_4868E && v_CF40 > c_48395) {
                        if (w_CF3C < c_4871C || w_CF3C > c_ad_o2_r_hi)
                            v_CF3B++;
                        v_CF3A++;
                        if (v_CF3B > c_48188) {
                            fmon_fault_type = 8;
                            if (!b_FD26_0)
                                goto b1_pre_clr;
                            f_24722(&v_C72E, c_522E8);
                            b_FD86_5 = b_FD82_6;
                            if (v_C738 & 0x20)
                                w_CFE4 &= 0xFFEF;
                            goto b1_pre_done;
                        } else if (v_CF3A >= c_48187) {
                            if (b_FD26_0) {
                                f_24722(&v_C72E, c_522E8);
                                b_FD86_5 = b_FD82_6;
                                if (v_C738 & 0x20)
                                    w_CFE4 &= 0xFFEF;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_D00C &= 0xFFEF;
                            w_CECA = v_CF3B;
                            w_CECE = c_48188;
                        }
                    } else {
                        v_CF3B = 0;
                        v_CF3A = 0;
                    }
                    goto b1_pre_end;
                b1_pre_clr:
                    fmon_fault_type = 0;
                b1_pre_done:
                    w_CECA = v_CF3B;
                    w_CECE = c_48188;
                    v_CF3A = 0xFF;
                b1_pre_end:;
                }
                if ((b_FD04_10 || b_FD04_12) && b_FD0C_13 && v_CF44 < c_48187) {
                    if (!b_FD86_6 && b_FD0E_10 && w_FA48 < c_4868E && v_CF4A > c_48395) {
                        if (w_CF46 < c_4871C || w_CF46 > c_ad_o2_r_hi)
                            v_CF45++;
                        v_CF44++;
                        if (v_CF45 > c_48188) {
                            fmon_fault_type = 8;
                            if (b_FD26_0) {
                                f_24722(&v_C746, c_52308);
                                b_FD86_7 = b_FD82_6;
                                if (v_C750 & 0x20)
                                    w_CFE4 &= 0xFFBF;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_CEEA = v_CF45;
                            w_CEEE = c_48188;
                            v_CF44 = 0xFF;
                        } else if (v_CF44 >= c_48187) {
                            if (b_FD26_0) {
                                f_24722(&v_C746, c_52308);
                                b_FD86_7 = b_FD82_6;
                                if (v_C750 & 0x20)
                                    w_CFE4 &= 0xFFBF;
                            } else {
                                fmon_fault_type = 0;
                            }
                            w_D00C &= 0xFFBF;
                            w_CEEA = v_CF45;
                            w_CEEE = c_48188;
                        }
                    } else {
                        v_CF45 = 0;
                        v_CF44 = 0;
                    }
                }
            }
            break;

        default:
            PRECAT_SHUTDOWN();
        }
    } else {
        PRECAT_SHUTDOWN();
    }


    if (b_FD04_11 || b_FD04_12) {
        if (!b_FD02_10 && b_FD0E_5) {
            if (!b_FD3C_0) {
                switch (v_C1C9) {
                case 0:
                    v_C1C9 = 3;
                    f_60B40(c_4907D, v_C42E);
                    f_60B66(c_49086, v_FA45);
                    r6 = f_60BF6(c_4F70C);
                    v_C1EE = f_60188(f_605EC(r6, c_48230), sb_E5C0);
                    CLAMP_DUTY(v_C1EE, w_FB5A);
                    b_FD26_6 = 1;
                    v_E63D = 0x32;
                    if (b_FD04_12) {
                        v_C1F8 = f_60188(f_605EC(r6, c_48230), sb_E5C1);
                        CLAMP_DUTY(v_C1F8, w_FB62);
                        b_FD26_12 = 1;
                        v_E63F = 0x4B;
                    }
                    break;

                case 3:
                    if (b_FD0E_4) {
                        v_C1C8 = c_48343 - 1;
                        if (v_C1C8 > 1)
                            v_C1C9 = 4;
                        else
                            v_C1C9 = 5;
                        v_C1EE = 0xFF;
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        if (b_FD04_12) {
                            v_C1F8 = 0xFF;
                            CLAMP_DUTY(v_C1F8, w_FB62);
                        }
                    } else {
                        f_60B40(c_4907D, v_C42E);
                        f_60B66(c_49086, v_FA45);
                        r6 = f_605EC(f_60BF6(c_4F70C), c_48230);
                        f_361F2(&v_C1EE, r6, c_48392, c_4838F);
                        v_C1EE = f_60188(v_C1EE, sb_E5C0);
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        if (b_FD04_12) {
                            f_361F2(&v_C1F8, r6, c_48392, c_4838F);
                            v_C1F8 = f_60188(v_C1F8, sb_E5C1);
                            CLAMP_DUTY(v_C1F8, w_FB62);
                        }
                    }
                    break;

                case 4:
                    if (!b_FD0E_2)
                        v_C1EE = 0xFF;
                    else
                        v_C1EE = v_C1F1;
                    CLAMP_DUTY(v_C1EE, w_FB5A);
                    if (b_FD04_12) {
                        if (!b_FD0E_6)
                            v_C1F8 = 0xFF;
                        else
                            v_C1F8 = v_C1FB;
                        CLAMP_DUTY(v_C1F8, w_FB62);
                    }
                    if (v_C1C8 <= 1)
                        v_C1C9 = 5;
                    else
                        v_C1C8--;
                    break;

                case 5:
                    f_60B40(c_4907D, v_C42E);
                    f_60B66(c_49086, v_FA45);
                    r6 = f_60BF6(c_4F70C);
                    v_C1EF = f_60188(r6, sb_E5C0);
                    if (!b_FD0E_1) {
                        w_F9F4 = c_487A6;
                        if (!b_FD0E_2)
                            v_C1EE = v_C1F0 = v_C1EF;
                        else
                            v_C1EE = v_C1F1;
                        CLAMP_DUTY(v_C1EE, w_FB5A);
                        b_FD26_6 = 1;
                        v_E63D = 0x32;
                    } else {
                        f_361F2(&v_C1F0, v_C1EF, c_48392, c_4838F);
                    }
                    if (b_FD3C_5)
                        f_361F2(&v_C1EE, c_48396, v_C1C2, v_C1C2);
                    else
                        v_C1EE = v_C1F0;
                    if (b_FD0E_2)
                        v_C1EE = v_C1F1;
                    CLAMP_DUTY(v_C1EE, w_FB5A);
                    if (b_FD04_12) {
                        v_C1F9 = f_60188(r6, sb_E5C1);
                        if (!b_FD0E_1) {
                            if (!b_FD0E_6)
                                v_C1F8 = v_C1FA = v_C1F9;
                            else
                                v_C1F8 = v_C1FB;
                            CLAMP_DUTY(v_C1F8, w_FB62);
                            b_FD26_12 = 1;
                            v_E63F = 0x4B;
                        } else {
                            f_361F2(&v_C1FA, v_C1F9, c_48392, c_4838F);
                        }
                        if (b_FD3C_5)
                            f_361F2(&v_C1F8, c_48396, v_C1C2, v_C1C2);
                        else
                            v_C1F8 = v_C1FA;
                        if (b_FD0E_6)
                            v_C1F8 = v_C1FB;
                        CLAMP_DUTY(v_C1F8, w_FB62);
                    }
                    b_FD0E_1 = 1;
                    if (b_FD26_0) {
                        if (!b_FD86_8) {
                            w_F968 = w_CF36;
                            w_CF36 = 0xFFFF;
                            if (w_F968 != 0xFFFF) {
                                b_FD0E_3 = 1;
                                w_C1EC = w_F968;
                                w_C1EA = f_36242(w_F968);
                            } else {
                                b_FD0E_3 = 0;
                            }
                        } else {
                            if (v_C752 & 6)
                                w_C1EA = 0xFFFF;
                            else if (v_C752 & 1)
                                w_C1EA = 0;
                        }
                        if (b_FD0E_3 && v_C1E8 < c_48187) {
                            if (!b_FD86_8 && b_FD0E_11 && w_FA48 < c_4868E && v_C1EE > c_48395) {
                                if (w_C1EA < c_4871C || w_C1EA > c_ad_o2_r_hi)
                                    v_C1E9++;
                                v_C1E8++;
                                if (v_C1E9 > c_48188) {
                                    fmon_fault_type = 8;
                                    if (!b_FD26_0)
                                        goto b1_post_clr;
                                    f_24722(&v_C75E, c_52328);
                                    b_FD86_9 = b_FD82_6;
                                    if (v_C768 & 0x20)
                                        w_CFE4 &= 0xFEFF;
                                    goto b1_post_done;
                                } else if (v_C1E8 >= c_48187) {
                                    if (b_FD26_0) {
                                        f_24722(&v_C75E, c_52328);
                                        b_FD86_9 = b_FD82_6;
                                        if (v_C768 & 0x20)
                                            w_CFE4 &= 0xFEFF;
                                    } else {
                                        fmon_fault_type = 0;
                                    }
                                    w_D00C &= 0xFEFF;
                                    w_CECC = v_C1E9;
                                    w_CED0 = c_48188;
                                }
                            } else {
                                v_C1E9 = 0;
                                v_C1E8 = 0;
                            }
                            goto b1_post_end;
                        b1_post_clr:
                            fmon_fault_type = 0;
                        b1_post_done:
                            w_CECC = v_C1E9;
                            w_CED0 = c_48188;
                            v_C1E8 = 0xFF;
                        b1_post_end:;
                        }
                        if (b_FD04_12) {
                            if (!b_FD86_10) {
                                w_F968 = w_CF38;
                                w_CF38 = 0xFFFF;
                                if (w_F968 != 0xFFFF) {
                                    b_FD0E_7 = 1;
                                    w_C1F6 = w_F968;
                                    w_C1F4 = f_36242(w_F968);
                                } else {
                                    b_FD0E_7 = 0;
                                }
                            } else {
                                if (v_C76A & 6)
                                    w_C1F4 = 0xFFFF;
                                else if (v_C76A & 1)
                                    w_C1F4 = 0;
                            }
                            if (b_FD0E_7 && v_C1F2 < c_48187) {
                                if (!b_FD86_10 && b_FD0E_11 && w_FA48 < c_4868E && v_C1F8 > c_48395) {
                                    if (w_C1F4 < c_4871C || w_C1F4 > c_ad_o2_r_hi)
                                        v_C1F3++;
                                    v_C1F2++;
                                    if (v_C1F3 > c_48188) {
                                        fmon_fault_type = 8;
                                        if (b_FD26_0) {
                                            f_24722(&v_C776, c_52348);
                                            b_FD86_11 = b_FD82_6;
                                            if (v_C780 & 0x20)
                                                w_CFE4 &= 0xFBFF;
                                        } else {
                                            fmon_fault_type = 0;
                                        }
                                        w_CEEC = v_C1F3;
                                        w_CEF0 = c_48188;
                                        v_C1F2 = 0xFF;
                                    } else if (v_C1F2 >= c_48187) {
                                        if (b_FD26_0) {
                                            f_24722(&v_C776, c_52348);
                                            b_FD86_11 = b_FD82_6;
                                            if (v_C780 & 0x20)
                                                w_CFE4 &= 0xFBFF;
                                        } else {
                                            fmon_fault_type = 0;
                                        }
                                        w_D00C &= 0xFBFF;
                                        w_CEEC = v_C1F3;
                                        w_CEF0 = c_48188;
                                    }
                                } else {
                                    v_C1F3 = 0;
                                    v_C1F2 = 0;
                                }
                            }
                        }
                    }
                    break;

                default:
                    POSTCAT_SHUTDOWN();
                }
            }
        } else {
            POSTCAT_SHUTDOWN();
        }
    }
}

#endif

#else /* SW_GEN < 0x0110AB */

/* SFR / ESFR registers */
extern volatile uint16 CCM4_FF22;
extern volatile uint16 e_F160;
extern volatile bit b_F160_6;
extern bit b25_FD96_8, b25_FD96_9, b25_FD96_12, b25_FD96_13;
extern bit b_FFD4_0, b_FFD4_1, b_FFD4_4, b_FFD4_5;

/* Bit-addressable flags (011025 addresses) */
extern bit b25_FD04_4, b25_FD04_6, b25_FD04_7, b25_FD04_8, b25_FD04_9, b25_FD04_10;
extern bit b25_FD04_11, b25_FD04_12, b25_FD04_13, b25_FD04_14, b25_FD04_15;
extern bit b25_FD06_0, b25_FD06_1, b25_FD06_2, b25_FD06_3, b25_FD06_4, b25_FD06_5, b25_FD06_6;
extern bit b25_FD06_8, b25_FD06_9, b25_FD06_10;
extern bit b25_FD0C_13;
extern bit b25_FD18_8, b25_FD18_9, b25_FD18_10;
extern bit b25_FD1A_9, b25_FD1A_12, b25_FD1A_15;
extern bit b25_FD1C_2, b25_FD1C_5;
extern bit b25_FD2E_0, b25_FD2E_5;
extern bit b25_FD40_6;
extern bit b25_FD78_6;
extern bit b25_FD7A_3, b25_FD7A_4, b25_FD7A_5, b25_FD7A_6;
extern bit b25_FD7A_7, b25_FD7A_8, b25_FD7A_9, b25_FD7A_10;

/* RAM state (011025 addresses) */
extern uint8  v25_C177;
extern uint16 w25_C17E;
extern uint8  v25_C3A6, v25_C3A7;
extern uint16 w25_C3A8, w25_C3AA;
extern uint8  v25_C3AC, v25_C3AD, v25_C3AE, v25_C3AF;
extern uint8  v25_C3B0, v25_C3B1;
extern uint16 w25_C3B2, w25_C3B4;
extern uint8  v25_C3B6, v25_C3B7, v25_C3B8, v25_C3B9;
extern uint16 w25_C3BA;
extern volatile uint8 v25_C3BB;
extern uint16 w25_C934, w25_C936, w25_C938, w25_C93A, w25_C93C;
extern uint8  v25_CA42, v25_CA43, v25_CA44, v25_CA46, v25_CA47, v25_CA48;
extern uint8  v25_CCCE, v25_CCCF;
extern uint16 w25_CCD0, w25_CCD2;
extern uint8  v25_CCD4, v25_CCD5, v25_CCD6, v25_CCD7;
extern uint8  v25_CCD8, v25_CCD9;
extern uint16 w25_CCDA, w25_CCDC;
extern uint8  v25_CCDE, v25_CCDF, v25_CCE0, v25_CCE1;
extern uint8  v25_CE12, v25_CE1E, v25_CE28, v25_CE2A;
extern uint8  v25_CE36, v25_CE40, v25_CE42, v25_CE4E;
extern uint8  v25_CE58, v25_CE5A, v25_CE66, v25_CE70;
extern uint16 w25_D494, w25_D4B8;
extern volatile uint16 w25_E006;
extern uint8  v25_E044, v25_E049, v25_E04B, v25_E04F, v25_E072;
extern uint16 w25_E1AE, w25_E280;
extern uint8  v25_E3C8, v25_E3C9;
extern uint16 w25_E448, w25_E44A, w25_E45C;
extern sint8  sb25_E468, sb25_E469, sb25_E46A, sb25_E46B;
extern uint8  v25_E4E4, v25_E4E5, v25_E4E6, v25_E4E7;
extern uint16 w25_FA64, w25_FA68, w25_FA6C, w25_FA70;

/* Calibration constants (011025 flash addresses = 0x48000 + DPP_off) */
extern const uint8  c25_48195, c25_48196;
extern const uint8  c25_48239;
extern const uint8  c25_4830D, c25_48314, c25_4831E, c25_48342;
extern const uint8  c25_48358, c25_48359, c25_4835A, c25_4835B, c25_4835C, c25_4835D, c25_4835E, c25_4835F, c25_48362;
extern const uint16 k25_484F8, k25_48588, k25_4858A, k25_48590, k25_48606;
extern const uint8  c25_48B6E[], c25_48B95[], c25_48B9C[];
extern const uint8  c25_48E5B[], c25_48E60[], c25_48E65[], c25_48E6E[], c25_48E7C[];
extern const uint16 k25_4952C[];
extern const uint8  c25_52294[], c25_522B4[], c25_522D4[], c25_522F4[];
extern const uint16 k25_4CBB8[], k25_4CBC4[];
extern const uint8  c25_4DB88[], c25_4DBF2[];
extern const uint8  c25_4F035[], c25_4F045[], c25_4F075[], c25_4F0A5[], c25_4F0DB[];

/* Helpers */
extern void   f_24722(uint8 *rec, const uint8 *cfg);
extern void   f_361F2(uint8 *p, uint8 tgt, uint8 up, uint8 dn);
extern uint16 f_36242(uint16 x);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern void   f_608CA(const uint8 *tbl, uint8 x);
extern uint8  f_609A4(const uint8 *tbl);
extern uint8  f_60A0C(const uint8 *tbl);
extern void   f_60B40(const uint8 *tbl, uint8 x);
extern void   f_60B66(const uint8 *tbl, uint8 x);
extern void   f_60B90(const uint16 *tbl, uint16 x);
extern uint16 f_60BEA(const uint16 *tbl);
extern uint8  f_60BF6(const uint8 *tbl);
extern uint16 f_60C10(const uint16 *tbl);
extern uint8  f_60C2C(const uint8 *tbl);

#define SET_DUTY25(v, out) ((out) = (uint16)(((uint32)((uint16)(v) << 8) * 100U) >> 16))

#define PRECAT_T2_OFF25() { \
    _bfld(CCM4_FF22, 0x000F, 0x0000); \
    b_F160_6 = 0; \
    b25_FD96_12 = 0; \
    b_FFD4_4 = 1; \
    b25_FD96_13 = 0; \
    b_FFD4_5 = 1; \
}

#define PRECAT_SHUTDOWN25() { \
    v25_CA42 = 0; \
    v25_E072 = 0; \
    b25_FD04_6 = 0; \
    b25_FD04_7 = 0; \
    b25_FD06_8 = 0; \
    b25_FD04_12 = 0; \
    b25_FD04_10 = 0; \
    b25_FD04_9 = 0; \
    b25_FD04_8 = 0; \
    b25_FD06_9 = 0; \
    v25_CA46 = 0; \
    b25_FD1A_12 = 0; \
    b25_FD96_12 = 0; \
    b_FFD4_4 = 1; \
    v25_C3AC = 0; \
    v25_C3AE = 0; \
    v25_C3AF = 0; \
    w25_C3A8 = 0; \
    w25_E1AE &= 0xFFDF; \
    w25_E45C = 0; \
    w25_E448 = 0; \
    PRECAT_T2_OFF25(); \
    b25_FD04_15 = 0; \
    b25_FD04_14 = 0; \
    b25_FD04_13 = 0; \
    b25_FD1C_2 = 0; \
    b25_FD96_13 = 0; \
    b_FFD4_5 = 1; \
    v25_C3B6 = 0; \
    v25_C3B8 = 0; \
    v25_C3B9 = 0; \
    w25_C3B2 = 0; \
    w25_E280 &= 0xFFDF; \
}

#define POSTCAT_SHUTDOWN25() { \
    v25_CA48 = 0; \
    b25_FD06_1 = 0; \
    b25_FD06_10 = 0; \
    b25_FD1A_15 = 0; \
    b25_FD96_8 = 0; \
    b_FFD4_0 = 1; \
    v25_CCD4 = 0; \
    v25_CCD6 = 0; \
    v25_CCD7 = 0; \
    w25_CCD0 = 0; \
    w25_E1AE &= 0xFFBF; \
    v25_CA47 = 0; \
    w25_E44A = 0; \
    b25_FD06_4 = 0; \
    b25_FD1C_5 = 0; \
    b25_FD96_9 = 0; \
    b_FFD4_1 = 1; \
    v25_CCDE = 0; \
    v25_CCE0 = 0; \
    v25_CCE1 = 0; \
    w25_CCDA = 0; \
    w25_E280 &= 0xFFBF; \
    b25_FD06_4 = 0; \
}

void f_34A1C(void)
{
    uint8 r6;

    if (!b25_FD0C_13) {
        switch (v25_CA42) {
        case 0:
            if (!b25_FD2E_0) {
                if (!b25_FD78_6)
                    r6 = v25_E04B;
                else
                    r6 = c25_48342;
                f_608CA(c25_48B9C, r6);
                if (!b25_FD04_4)
                    r6 = v25_E049;
                f_60882(c25_48B95, r6);
                w25_C3BA = (uint16)f_60A0C(c25_4DBF2) << 8;
                if (v25_C3BB > c25_48362) {
                    _trap(0x65);
                    _bfld(CCM4_FF22, 0x000F, 0x000E);
                    _bfld(e_F160, 0x00FF, 0x00D8);
                    v25_C3AC = v25_C3AE = 0x80;
                    v25_C3B6 = v25_C3B8 = 0x80;
                    v25_CA43 = c25_4830D;
                    v25_CA42 = 2;
                } else {
                    v25_CA42 = 1;
                }
            }
            break;

        case 1:
            if (!b25_FD78_6)
                r6 = v25_E04B;
            else
                r6 = c25_48342;
            f_60B40(c25_48E7C, r6);
            w25_C3BA = f_601AE(w25_C3BA, (uint16)f_60C2C(c25_4F0DB) << 5);
            if (v25_C3BB > c25_48362) {
                _trap(0x65);
                _bfld(CCM4_FF22, 0x000F, 0x000E);
                _bfld(e_F160, 0x00FF, 0x00D8);
                v25_C3AC = v25_C3AE = 0x80;
                v25_C3B6 = v25_C3B8 = 0x80;
                v25_CA43 = c25_4830D;
                v25_CA42 = 2;
            }
            break;

        case 2:
            v25_CA43--;
            if (v25_CA43 == 0 ||
                (v25_E3C8 < c25_48239 &&
                 (!(b25_FD18_8 || b25_FD18_10) || v25_E3C9 < c25_48239))) {
                PRECAT_T2_OFF25();
                f_60B40(c25_48E5B, v25_E04B);
                f_60B66(c25_48E60, v25_E049);
                r6 = f_60BF6(c25_4F035);
                if (!b25_FD04_11)
                    v25_C3AC = v25_C3AE = f_60188(r6, sb25_E46A);
                else
                    v25_C3AC = v25_C3AF;
                SET_DUTY25(v25_C3AC, w25_FA64);
                b25_FD1A_12 = 1;
                v25_E4E4 = 0;
                if (b25_FD18_8 || b25_FD18_10) {
                    if (!b25_FD06_0)
                        v25_C3B6 = v25_C3B8 = f_60188(r6, sb25_E46B);
                    else
                        v25_C3B6 = v25_C3B9;
                    SET_DUTY25(v25_C3B6, w25_FA6C);
                    b25_FD1C_2 = 1;
                    v25_E4E6 = 0x19;
                }
                w25_C934 = f_60C10(k25_4CBC4);
                b25_FD04_6 = 1;
                v25_CA42 = 3;
            }
            break;

        case 3:
            f_60B90(k25_4952C, w25_C17E);
            w25_C934 = f_60220(w25_C934, f_60BEA(k25_4CBB8));
            if (w25_C934 == 0) {
                if (!b25_FD04_11)
                    v25_C3AC = 0xFF;
                else
                    v25_C3AC = v25_C3AF;
                SET_DUTY25(v25_C3AC, w25_FA64);
                if (b25_FD18_8 || b25_FD18_10) {
                    if (!b25_FD06_0)
                        v25_C3B6 = 0xFF;
                    else
                        v25_C3B6 = v25_C3B9;
                    SET_DUTY25(v25_C3B6, w25_FA6C);
                }
                v25_CA46 = c25_48314;
                if (v25_CA46 <= 1) {
                    v25_CA42 = 5;
                    b25_FD04_12 = 0;
                    w25_E448 = k25_48606 + 1;
                    w25_E45C = (uint16)c25_4831E + 1;
                } else {
                    v25_CA42 = 4;
                }
            }
            break;

        case 4:
            if (v25_CA46 <= 1) {
                v25_CA42 = 5;
                f_60B40(c25_48E65, v25_E044);
                f_60B66(c25_48E6E, v25_C177);
                v25_C3AD = v25_C3AE = f_60188(f_60BF6(c25_4F075), sb25_E46A);
                if (!b25_FD04_11)
                    v25_C3AC = v25_C3AE;
                else
                    v25_C3AC = v25_C3AF;
                SET_DUTY25(v25_C3AC, w25_FA64);
                if (b25_FD18_8 || b25_FD18_10) {
                    v25_C3B7 = v25_C3B8 = f_60188(f_60BF6(c25_4F0A5), sb25_E46B);
                    if (!b25_FD06_0)
                        v25_C3B6 = v25_C3B8;
                    else
                        v25_C3B6 = v25_C3B9;
                    SET_DUTY25(v25_C3B6, w25_FA6C);
                }
                b25_FD04_12 = 1;
                w25_E448 = k25_48606;
                if (c25_4831E == 0)
                    b25_FD06_8 = 1;
                else
                    w25_E45C = c25_4831E;
            } else {
                v25_CA46--;
            }
            break;

        case 5:
            if (b25_FD2E_5) {
                f_60882(c25_48B6E, v25_E044);
                v25_CA44 = f_609A4(c25_4DB88);
            }
            f_60B40(c25_48E65, v25_E044);
            f_60B66(c25_48E6E, v25_C177);
            v25_C3AD = f_60188(f_60BF6(c25_4F075), sb25_E46A);
            if (b25_FD04_12)
                f_361F2(&v25_C3AE, v25_C3AD, c25_4835B, c25_48359);
            if (b25_FD2E_5)
                f_361F2(&v25_C3AC, c25_4835E, v25_CA44, v25_CA44);
            else
                v25_C3AC = v25_C3AE;
            if (b25_FD04_11)
                v25_C3AC = v25_C3AF;
            SET_DUTY25(v25_C3AC, w25_FA64);
            if (b25_FD18_8 || b25_FD18_10) {
                v25_C3B7 = f_60188(f_60BF6(c25_4F0A5), sb25_E46B);
                if (b25_FD04_12)
                    f_361F2(&v25_C3B8, v25_C3B7, c25_4835B, c25_48359);
                if (b25_FD2E_5)
                    f_361F2(&v25_C3B6, c25_4835F, v25_CA44, v25_CA44);
                else
                    v25_C3B6 = v25_C3B8;
                if (b25_FD06_0)
                    v25_C3B6 = v25_C3B9;
                SET_DUTY25(v25_C3B6, w25_FA6C);
            }
            b25_FD04_12 = 1;
            if (b25_FD1A_9) {
                if (!b25_FD7A_3) {
                    w25_E006 = w25_C936;
                    w25_C936 = 0xFFFFU;
                    if (w25_E006 != 0xFFFFU) {
                        b25_FD04_8 = 1;
                        w25_C3AA = w25_E006;
                        w25_C3A8 = f_36242(w25_E006);
                        v25_E072 = 2;
                        b25_FD04_9 = 1;
                        if (w25_C3A8 >= k25_48590)
                            b25_FD04_10 = 1;
                        else
                            b25_FD04_10 = 0;
                    } else {
                        b25_FD04_8 = 0;
                    }
                } else {
                    if (v25_CE12 & 6)
                        w25_C3A8 = 0xFFFFU;
                    else if (v25_CE12 & 1)
                        w25_C3A8 = 0;
                }
                if (b25_FD18_8 || b25_FD18_10) {
                    if (!b25_FD7A_5) {
                        w25_E006 = w25_C938;
                        w25_C938 = 0xFFFFU;
                        if (w25_E006 != 0xFFFFU) {
                            b25_FD04_13 = 1;
                            w25_C3B4 = w25_E006;
                            w25_C3B2 = f_36242(w25_E006);
                            b25_FD04_14 = 1;
                            if (w25_C3B2 >= k25_48590)
                                b25_FD04_15 = 1;
                            else
                                b25_FD04_15 = 0;
                        } else {
                            b25_FD04_13 = 0;
                        }
                    } else {
                        if (v25_CE2A & 6)
                            w25_C3B2 = 0xFFFFU;
                        else if (v25_CE2A & 1)
                            w25_C3B2 = 0;
                    }
                }
                if (b25_FD04_8 && v25_C3A6 < c25_48195) {
                    if (!b25_FD7A_3 && b25_FD06_9 && w25_C17E < k25_484F8 && v25_C3AC > c25_4835C) {
                        if (w25_C3A8 < k25_4858A || w25_C3A8 > k25_48588)
                            v25_C3A7++;
                        v25_C3A6++;
                        if (v25_C3A7 > c25_48196) {
                            v25_E04F = 8;
                            if (!b25_FD1A_9)
                                goto b1_pre_clr;
                            f_24722(&v25_CE1E, c25_52294);
                            b25_FD7A_4 = b25_FD40_6;
                            if (v25_CE28 & 0x20)
                                w25_D494 &= 0xFFEF;
                            goto b1_pre_done;
                        } else if (v25_C3A6 >= c25_48195) {
                            if (b25_FD1A_9) {
                                f_24722(&v25_CE1E, c25_52294);
                                b25_FD7A_4 = b25_FD40_6;
                                if (v25_CE28 & 0x20)
                                    w25_D494 &= 0xFFEF;
                            } else {
                                v25_E04F = 0;
                            }
                            w25_D4B8 &= 0xFFEF;
                        }
                    } else {
                        v25_C3A7 = 0;
                        v25_C3A6 = 0;
                    }
                    goto b1_pre_end;
                b1_pre_clr:
                    v25_E04F = 0;
                b1_pre_done:
                    v25_C3A6 = 0xFF;
                b1_pre_end:;
                }
                if (b25_FD18_8 || b25_FD18_10) {
                    if (b25_FD04_13 && v25_C3B0 < c25_48195) {
                        if (!b25_FD7A_5 && b25_FD06_9 && w25_C17E < k25_484F8 && v25_C3B6 > c25_4835C) {
                            if (w25_C3B2 < k25_4858A || w25_C3B2 > k25_48588)
                                v25_C3B1++;
                            v25_C3B0++;
                            if (v25_C3B1 > c25_48196) {
                                v25_E04F = 8;
                                if (b25_FD1A_9) {
                                    f_24722(&v25_CE36, c25_522B4);
                                    b25_FD7A_6 = b25_FD40_6;
                                    if (v25_CE40 & 0x20)
                                        w25_D494 &= 0xFFBF;
                                } else {
                                    v25_E04F = 0;
                                }
                                v25_C3B0 = 0xFF;
                            } else if (v25_C3B0 >= c25_48195) {
                                if (b25_FD1A_9) {
                                    f_24722(&v25_CE36, c25_522B4);
                                    b25_FD7A_6 = b25_FD40_6;
                                    if (v25_CE40 & 0x20)
                                        w25_D494 &= 0xFFBF;
                                } else {
                                    v25_E04F = 0;
                                }
                                w25_D4B8 &= 0xFFBF;
                            }
                        } else {
                            v25_C3B1 = 0;
                            v25_C3B0 = 0;
                        }
                    }
                }
            }
            break;

        default:
            PRECAT_SHUTDOWN25();
        }
    } else {
        PRECAT_SHUTDOWN25();
    }

    if (b25_FD18_9 || b25_FD18_10) {
        if (!b25_FD0C_13 && b25_FD06_4) {
            if (!b25_FD2E_0) {
                switch (v25_CA48) {
                case 0:
                    v25_CA47 = c25_48314 - 1;
                    if (v25_CA47 > 1)
                        v25_CA48 = 4;
                    else
                        v25_CA48 = 5;
                    if (!b25_FD06_2)
                        v25_CCD4 = 0xFF;
                    else
                        v25_CCD4 = v25_CCD7;
                    SET_DUTY25(v25_CCD4, w25_FA68);
                    b25_FD1A_15 = 1;
                    v25_E4E5 = 0x32;
                    if (b25_FD18_10) {
                        if (!b25_FD06_5)
                            v25_CCDE = 0xFF;
                        else
                            v25_CCDE = v25_CCE1;
                        SET_DUTY25(v25_CCDE, w25_FA70);
                        b25_FD1C_5 = 1;
                        v25_E4E7 = 0x4B;
                    }
                    break;

                case 4:
                    if (v25_CA47 <= 1)
                        v25_CA48 = 5;
                    else
                        v25_CA47--;
                    break;

                case 5:
                    f_60B40(c25_48E65, v25_E044);
                    f_60B66(c25_48E6E, v25_C177);
                    r6 = f_60BF6(c25_4F045);
                    v25_CCD5 = f_60188(r6, sb25_E468);
                    if (!b25_FD06_1) {
                        w25_E44A = k25_48606;
                        if (!b25_FD06_2)
                            v25_CCD4 = v25_CCD6 = v25_CCD5;
                        else
                            v25_CCD4 = v25_CCD7;
                        SET_DUTY25(v25_CCD4, w25_FA68);
                        b25_FD1A_15 = 1;
                        v25_E4E5 = 0x32;
                    } else {
                        f_361F2(&v25_CCD6, v25_CCD5, c25_4835A, c25_48358);
                    }
                    if (b25_FD2E_5)
                        f_361F2(&v25_CCD4, c25_4835D, v25_CA44, v25_CA44);
                    else
                        v25_CCD4 = v25_CCD6;
                    if (b25_FD06_2)
                        v25_CCD4 = v25_CCD7;
                    SET_DUTY25(v25_CCD4, w25_FA68);
                    if (b25_FD18_10) {
                        v25_CCDF = f_60188(r6, sb25_E469);
                        if (!b25_FD06_1) {
                            if (!b25_FD06_5)
                                v25_CCDE = v25_CCE0 = v25_CCDF;
                            else
                                v25_CCDE = v25_CCE1;
                            SET_DUTY25(v25_CCDE, w25_FA70);
                            b25_FD1C_5 = 1;
                            v25_E4E7 = 0x4B;
                        } else {
                            f_361F2(&v25_CCE0, v25_CCDF, c25_4835A, c25_48358);
                        }
                        if (b25_FD2E_5)
                            f_361F2(&v25_CCDE, c25_4835D, v25_CA44, v25_CA44);
                        else
                            v25_CCDE = v25_CCE0;
                        if (b25_FD06_5)
                            v25_CCDE = v25_CCE1;
                        SET_DUTY25(v25_CCDE, w25_FA70);
                    }
                    b25_FD06_1 = 1;
                    if (b25_FD1A_9) {
                        if (!b25_FD7A_7) {
                            w25_E006 = w25_C93A;
                            w25_C93A = 0xFFFFU;
                            if (w25_E006 != 0xFFFFU) {
                                b25_FD06_3 = 1;
                                w25_CCD2 = w25_E006;
                                w25_CCD0 = f_36242(w25_E006);
                            } else {
                                b25_FD06_3 = 0;
                            }
                        } else {
                            if (v25_CE42 & 6)
                                w25_CCD0 = 0xFFFFU;
                            else if (v25_CE42 & 1)
                                w25_CCD0 = 0;
                        }
                        if (b25_FD06_3 && v25_CCCE < c25_48195) {
                            if (!b25_FD7A_7 && b25_FD06_10 && w25_C17E < k25_484F8 && v25_CCD4 > c25_4835C) {
                                if (w25_CCD0 < k25_4858A || w25_CCD0 > k25_48588)
                                    v25_CCCF++;
                                v25_CCCE++;
                                if (v25_CCCF > c25_48196) {
                                    v25_E04F = 8;
                                    if (!b25_FD1A_9)
                                        goto b1_post_clr;
                                    f_24722(&v25_CE4E, c25_522D4);
                                    b25_FD7A_8 = b25_FD40_6;
                                    if (v25_CE58 & 0x20)
                                        w25_D494 &= 0xFEFF;
                                    goto b1_post_done;
                                } else if (v25_CCCE >= c25_48195) {
                                    if (b25_FD1A_9) {
                                        f_24722(&v25_CE4E, c25_522D4);
                                        b25_FD7A_8 = b25_FD40_6;
                                        if (v25_CE58 & 0x20)
                                            w25_D494 &= 0xFEFF;
                                    } else {
                                        v25_E04F = 0;
                                    }
                                    w25_D4B8 &= 0xFEFF;
                                }
                            } else {
                                v25_CCCF = 0;
                                v25_CCCE = 0;
                            }
                            goto b1_post_end;
                        b1_post_clr:
                            v25_E04F = 0;
                        b1_post_done:
                            v25_CCCE = 0xFF;
                        b1_post_end:;
                        }
                        if (b25_FD18_10) {
                            if (!b25_FD7A_9) {
                                w25_E006 = w25_C93C;
                                w25_C93C = 0xFFFFU;
                                if (w25_E006 != 0xFFFFU) {
                                    b25_FD06_6 = 1;
                                    w25_CCDC = w25_E006;
                                    w25_CCDA = f_36242(w25_E006);
                                } else {
                                    b25_FD06_6 = 0;
                                }
                            } else {
                                if (v25_CE5A & 6)
                                    w25_CCDA = 0xFFFFU;
                                else if (v25_CE5A & 1)
                                    w25_CCDA = 0;
                            }
                            if (b25_FD06_6 && v25_CCD8 < c25_48195) {
                                if (!b25_FD7A_9 && b25_FD06_10 && w25_C17E < k25_484F8 && v25_CCDE > c25_4835C) {
                                    if (w25_CCDA < k25_4858A || w25_CCDA > k25_48588)
                                        v25_CCD9++;
                                    v25_CCD8++;
                                    if (v25_CCD9 > c25_48196) {
                                        v25_E04F = 8;
                                        if (b25_FD1A_9) {
                                            f_24722(&v25_CE66, c25_522F4);
                                            b25_FD7A_10 = b25_FD40_6;
                                            if (v25_CE70 & 0x20)
                                                w25_D494 &= 0xFBFF;
                                        } else {
                                            v25_E04F = 0;
                                        }
                                        v25_CCD8 = 0xFF;
                                    } else if (v25_CCD8 >= c25_48195) {
                                        if (b25_FD1A_9) {
                                            f_24722(&v25_CE66, c25_522F4);
                                            b25_FD7A_10 = b25_FD40_6;
                                            if (v25_CE70 & 0x20)
                                                w25_D494 &= 0xFBFF;
                                        } else {
                                            v25_E04F = 0;
                                        }
                                        w25_D4B8 &= 0xFBFF;
                                    }
                                } else {
                                    v25_CCD9 = 0;
                                    v25_CCD8 = 0;
                                }
                            }
                        }
                    }
                    break;

                default:
                    POSTCAT_SHUTDOWN25();
                }
            }
        } else {
            POSTCAT_SHUTDOWN25();
        }
    }
}

#endif
