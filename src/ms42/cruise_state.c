/* cruise_state.c - MS42 MFL cruise-control switch decoder & state machine (f_1116E). */
#include "ms42.h"

extern void f_11B72(void);                                          /* 0110C6: 0x11B72 */
extern void f_24548(uint8 *o, const uint8 *t, uint8 a, uint8 b);    /* 0110C6: 0x24548 */
extern void f_24722(uint8 *o, const uint8 *t);                      /* 0110C6: 0x24722 */
extern uint16 f_60000(sint16 v);                                    /* 0110C6: 0x60000 */
extern uint8 f_6019E(uint8 a, uint8 b);                             /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);                          /* 0110C6: 0x601AE */
extern uint16 f_60204(uint16 a, uint16 b);                          /* 0110C6: 0x60204 */
extern uint16 f_60220(uint16 a, uint16 b);                          /* 0110C6: 0x60220 */
extern uint8 f_603AA(uint16 a, uint16 b);                           /* 0110C6: 0x603AA */
extern void f_75438(void);                                          /* 0110C6: 0x75438 */

extern const sint16 c_48130, c_48132;
extern const uint8 c_48179, c_48196, c_481B2, c_481B6, c_481B7, c_481B8;
extern const uint8 c_481F9, c_481FD, c_481FE, c_481FF;
extern const uint8 c_4828B, c_482DD, c_482E7;
extern const uint8 c_48331, c_48332, c_4833A, c_48344, c_48345, c_48351, c_48352;
extern const uint8 c_48406[], c_4842F, c_48434;
extern const uint16 c_48446, c_48494, c_4870C, c_48798, c_48804, c_4880E, c_48810;
extern const uint8 c_52928[], c_52938[], c_52948[];

extern uint8 v_C372, v_C422, v_C42E, v_C60B, v_C62E;
extern uint8 v_CBDE, v_CBE8, v_CBEA, v_CBF4, v_CBF6, v_CC00;
extern uint8 v_CE68, v_CE69, v_CE6A, v_CE6B, v_CE6C, v_CE6D, v_CE6E, v_CE6F;
extern uint8 v_CE70, v_CE71, v_CE72, v_CE73, v_CE75, v_CE76, v_CE77, v_CE78;
extern uint16 w_CFF0[];
extern uint16 w_E0A4, w_E0A8;
extern uint16 w_E1A8, w_E1AA, w_E1B0;
extern sint16 s_E1B4, s_E1BA;
extern uint16 w_E1BC, w_E1BE, w_E1C0;
extern uint8 v_E5B1;
extern uint16 w_FA5C, w_FAB0, w_FAB2, w_FAB6;
extern uint8 v_FAB3;

extern uint16 w_FD36;
extern volatile uint16 T2_FE40;
extern bit T2IC_FF60_7;

extern bit b_FD02_11, b_FD02_13, b_FD02_14;
extern bit b_FD14_4, b_FD14_7, b_FD14_8, b_FD14_9, b_FD14_10;
extern bit b_FD26_0;
extern bit b_FD36_0, b_FD36_1;
extern bit b_FD3C_0;
extern bit b_FD40_15;
extern bit b_FD42_0, b_FD42_5;
extern bit b_FD5C_7;
extern bit b_FD64_0, b_FD64_1, b_FD64_2, b_FD64_3, b_FD64_6, b_FD64_7;
extern bit b_FD64_9, b_FD64_10, b_FD64_13, b_FD64_14, b_FD64_15;
extern bit b_FD74_8, b_FD74_9, b_FD74_12, b_FD74_13;
extern bit b_FD82_6;
extern bit b_FD84_4;
extern bit b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_0, b_FD8C_12, b_FD8C_15;
extern bit b_FD90_10, b_FD90_11;
extern bit b_FD92_9, b_FD92_10, b_FD92_11;
extern bit b_FD96_1;
#if SW_GEN < 0x0110C6
extern bit b_FD94_8;
#endif

#if SW_GEN < 0x0110AB
extern uint16 f_601CC(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60578(uint16 a, uint16 b);
extern const uint8 c25_482E9;
extern uint8 v25_CA80, v25_CA81, v25_CA82;
extern uint16 w25_C962, w25_C966, w25_C974, w25_C976, w25_C98A, w25_C98C;
extern bit b25_FD02_11, b25_FD64_3, b25_FD64_11;
extern bit b25_FD92_1, b25_FD92_4, b25_FD92_5;
#endif

/* MFL cruise-control switch frame decoder, toggle/plausibility fault diagnosis,
 * T2 telegram watchdog, and cruise engage/resume/disengage state machine. */
void f_1116E(void) /* 0110C6: 0x1116E */
{
    uint8 sw;

#if SW_GEN < 0x0110AB
    w25_C974 = w25_C962 << 3;
    w25_C98A = f_6034A(1, (uint16)c25_482E9 + 1);
    w25_C98C = f_6034A((uint16)c25_482E9 - 1, (uint16)c25_482E9 + 1);
    w_FA5C = f_601AE(f_60578(w25_C974, w25_C98A),
                     f_601AE(f_60578(w25_C976, w25_C98A),
                             f_60578(w25_C966, w25_C98C)));
    s_E1BA = (sint16)f_601CC(w_FA5C, w25_C966);
    w25_C976 = w25_C974;
    w25_C966 = w_FA5C;
#endif

    if (b_FD42_5) {
        w_FD36 = 0;
        if (v_C422 > c_48406[2]) {
#if SW_GEN >= 0x0110AB
            if (c_4833A <= v_CE6E) {
#else
            if (c_4833A == v_CE6E) {
#endif
                if (v_CE70 == 0 && v_CE78 == 0) {
                    sw = v_E5B1;
                    if (sw & 1)
                        b_FD36_0 = 1;
                    else
                        sw |= 1;

                    if (!b_FD14_7) {
                        b_FD64_15 = b_FD36_0;
                        b_FD14_7 = 1;
                    } else if (b_FD36_0 != b_FD64_15) {
                        if (b_FD14_8) {
                            if (v_CE71 < c_48344) {
                                if (v_CE71 < c_48351) {
                                    v_CE77 = f_6019E(v_CE77, c_481B8);
                                    if (v_CE77 >= c_481FF) {
                                        v_C62E = 8;
                                        if (b_FD26_0) {
                                            f_24722(&v_CBF6, c_52948);
                                            b_FD92_11 = b_FD82_6;
                                            if (v_CC00 & 0x20)
#if SW_GEN >= 0x0110C6
                                                w_CFF0[0] &= 0xF7FF;
#elif SW_GEN >= 0x0110AB
                                                w_CFF0[1] &= 0xFDFF;
#else
                                                w_CFF0[1] &= 0xFBFF;
#endif
                                        } else {
                                            v_C62E = 0;
                                        }
                                        v_CE77 = c_481FF;
                                    }
                                } else {
                                    if (v_CE77 != 0)
                                        v_CE77--;
                                    if (b_FD92_11 && v_CE77 == 0) {
                                        if (b_FD26_0) {
                                            f_24722(&v_CBF6, c_52948);
                                            b_FD92_11 = b_FD82_6;
                                            if (v_CC00 & 0x20)
#if SW_GEN >= 0x0110C6
                                                w_CFF0[0] &= 0xF7FF;
#elif SW_GEN >= 0x0110AB
                                                w_CFF0[1] &= 0xFDFF;
#else
                                                w_CFF0[1] &= 0xFBFF;
#endif
                                        } else {
                                            v_C62E = 0;
                                        }
                                    }
                                }
                            }
                        } else {
                            b_FD14_8 = 1;
                        }
                        b_FD64_15 = !b_FD64_15;
                        v_CE71 = 0;
                    }

                    if (sw & 0xFC) {
                        if ((sw ^ (sw >> 3)) & 0x1C) {
                            b_FD36_1 = 1;
                            v_C62E = 8;
                        }
                        if (b_FD26_0) {
                            f_24548(&v_CBDE, c_52928, c_481B6, c_481FD);
                            b_FD92_9 = b_FD82_6;
                            if (v_CBE8 & 0x20)
#if SW_GEN >= 0x0110C6
                                w_CFF0[0] &= 0xFDFF;
#elif SW_GEN >= 0x0110AB
                                w_CFF0[1] &= 0xFF7F;
#else
                                w_CFF0[1] &= 0xFEFF;
#endif
                        } else {
                            v_C62E = 0;
                        }
                    }

                    if (sw & 0x4A) {
                        if ((sw & 0x4A) == 0x4A) {
                            b_FD36_1 = 1;
                            v_C62E = 8;
                        }
                        if (b_FD26_0) {
                            f_24548(&v_CBEA, c_52938, c_481B7, c_481FE);
                            b_FD92_10 = b_FD82_6;
                            if (v_CBF4 & 0x20)
#if SW_GEN >= 0x0110C6
                                w_CFF0[0] &= 0xFBFF;
#elif SW_GEN >= 0x0110AB
                                w_CFF0[1] &= 0xFEFF;
#else
                                w_CFF0[1] &= 0xFDFF;
#endif
                        } else {
                            v_C62E = 0;
                        }
                    }

                    if (!b_FD36_1 && !b_FD64_9) {
                        if (sw != v_CE6F) {
                            v_CE6F = sw;
                            v_CE72 = 0;
                        }
                        if (v_CE6F & 0x24) {
                            v_CE6A = 1;
#if SW_GEN >= 0x0110C6
                            v_CE6B = 4;
                            if (!b_FD14_10 && v_CE72 >= c_48331 && v_CE6F == 0x25) {
#else
                            if (v_CE72 >= c_48331 && v_CE6F == 0x25) {
#endif
                                if (v_CE73 <= c_48332)
                                    goto after_sw;
                                goto toggle_cruise;
                            }
                        } else if (v_CE6F & 0x02) {
                            v_CE6A = 3;
#if SW_GEN >= 0x0110C6
                            v_CE6B = 2;
#endif
                        } else if (v_CE6F & 0x48) {
                            v_CE6A = 2;
#if SW_GEN >= 0x0110C6
                            v_CE6B = 1;
#endif
                        } else if (v_CE6F & 0x90) {
                            v_CE6A = 5;
#if SW_GEN >= 0x0110C6
                            v_CE6B = 3;
#endif
                        } else {
                            v_CE6A = 7;
#if SW_GEN >= 0x0110C6
                            v_CE6B = 0;
#endif
                            b_FD64_10 = 1;
                        }
                        goto after_sw;
                    toggle_cruise:
                        b_FD64_3 = !b_FD64_3;
                        v_CE73 = 0;
                    after_sw:;
                    }
                }

                if (v_CE71 > c_48344) {
                    v_CE77 = c_481FF;
                    v_C62E = 8;
                    if (b_FD26_0) {
                        f_24722(&v_CBF6, c_52948);
                        b_FD92_11 = b_FD82_6;
                        if ((v_CC00 & 0x20) == 0)
                            goto after_to;
                        goto clr_cff0;
                    } else {
                        v_C62E = 0;
                        goto after_to;
                    }
                clr_cff0:
#if SW_GEN >= 0x0110C6
                    w_CFF0[0] &= 0xF7FF;
#elif SW_GEN >= 0x0110AB
                    w_CFF0[1] &= 0xFDFF;
#else
                    w_CFF0[1] &= 0xFBFF;
#endif
                after_to:;
                }

                if (v_CE71 != 0xFF)
                    v_CE71++;

                if (b_FD92_11 || b_FD92_9 || b_FD92_10 || b_FD64_9) {
                    v_CE6F = 0;
                    b_FD64_9 = 1;
                    b_FD64_3 = 0;
                    v_CE73 = 0;
                    v_CE6A = 0;
#if SW_GEN >= 0x0110C6
                    v_CE6B = 7;
#endif
                } else {
#if SW_GEN >= 0x0110C6
                    if (b_FD14_10) {
                        b_FD64_3 = 0;
                        v_CE73 = 0;
                    } else if (c_4828B != 0) {
                        b_FD64_3 = 1;
                    } else if (v_CE6A != 1) {
#elif SW_GEN >= 0x0110AD
                    if (c_4828B != 0) {
                        b_FD64_3 = 1;
                    } else if (v_CE6A != 1) {
#else
                    if (v_CE6A != 1) {
#endif
                        if (b_FD64_7)
                            v_CE73 = 0;
                        else if (v_CE73 != 0xFF)
                            v_CE73++;
                    }

                    if (v_CE72 != 0xFF)
                        v_CE72++;
                    if (v_CE72 >= 0x32) {
                        if (v_CE6A == 3)
                            v_CE6A = 6;
                        else if (v_CE6A == 2)
                            v_CE6A = 4;
                    }
                }
            } else {
                v_CE6E++;
#if SW_GEN >= 0x0110C6
                b_FD64_3 = 0;
                v_CE73 = 0;
                v_CE6A = 0;
                v_CE6B = 0;
#else
                v_CE6A = 0;
#endif
            }
        } else {
            v_CE6E = 0;
            v_CE6F = 0;
            b_FD64_3 = 0;
            v_CE73 = 0;
            b_FD14_7 = 0;
            v_CE71 = 0;
            b_FD14_8 = 0;
            v_CE6A = 0;
#if SW_GEN >= 0x0110C6
            v_CE6B = 0;
#endif
        }

        if (T2IC_FF60_7) {
            if (v_C60B != 0) {
                f_75438();
                v_CE70 = 0;
                if (v_CE78 != 0)
                    v_CE78--;
            }
            T2IC_FF60_7 = 0;
            T2_FE40 = 0;
        } else if (v_CE70 >= 0x2D) {
            f_75438();
            v_CE70 = 0;
            v_CE78 = 2;
        } else {
            v_CE70++;
        }
    } else {
        if (T2IC_FF60_7) {
            if (v_C60B == 0 || v_CE70 <= c_48352) {
                v_CE76 = 0;
            } else {
                f_75438();
                if (v_CE70 >= c_48345) {
                    v_CE76 = 0;
                } else {
                    v_CE76++;
                    if (v_CE76 >= c_48179)
                        b_FD42_5 = 1;
                }
            }
            v_CE70 = 0;
            T2IC_FF60_7 = 0;
            T2_FE40 = 0;
        } else {
            if (v_CE70 >= c_48345)
                v_CE76 = 0;
            else
                v_CE70++;
        }
        v_CE6A = 0;
#if SW_GEN >= 0x0110C6
        v_CE6B = 0;
#endif
    }

#if SW_GEN >= 0x0110AB
    if (b_FD42_0 && (b_FD8C_12 || v_C372 == 0 || v_C372 >= 6))
        b_FD64_13 = 1;
    else
        b_FD64_13 = 0;
#else
    if (b25_FD92_1 ^ b_FD02_11) {
        if (v25_CA81 >= 4) {
            b_FD02_11 = b25_FD92_1;
            v25_CA81 = 0;
        } else {
            v25_CA81++;
        }
    } else {
        v25_CA81 = 0;
    }

    if ((b25_FD92_5 ^ b25_FD02_11) != b_FD02_13) {
        if (v25_CA82 >= 4) {
            b_FD02_13 = b25_FD92_5 ^ b25_FD02_11;
            v25_CA82 = 0;
        } else {
            v25_CA82++;
        }
    } else {
        v25_CA82 = 0;
    }

    if (b_FD42_0) {
        if (b_FD8C_12 || v_C372 == 0 || v_C372 >= 6)
            b_FD64_13 = 1;
        else
            b_FD64_13 = 0;
        b_FD02_14 = 0;
    } else {
        if (b25_FD92_4 ^ b_FD02_14) {
            if (v25_CA80 >= 4) {
                b_FD02_14 = b25_FD92_4;
                v25_CA80 = 0;
            } else {
                v25_CA80++;
            }
        } else {
            v25_CA80 = 0;
        }
        b_FD64_13 = 0;
    }

    b25_FD64_3 = !b25_FD64_11;
#endif

    v_CE69 = 7;

#if SW_GEN >= 0x0110C6
    if (!b_FD26_0 || b_FD5C_7 || b_FD90_10 || b_FD90_11 || b_FD8C_15
        || b_FD14_4 || b_FD84_4 || b_FD64_6 || b_FD8A_14 || b_FD8A_15
        || b_FD8C_0) {
        b_FD64_0 = 1;
        v_CE69 = 0;
        b_FD14_10 = 1;
    } else {
        b_FD64_0 = 0;
        if (b_FD14_10 || b_FD64_14 || b_FD64_9 || b_FD8C_12
            || (b_FD96_1 && !b_FD42_0)) {
            v_CE69 = 0;
            b_FD14_10 = 1;
        } else if (!b_FD64_3 || v_CE6A == 0 || (b_FD02_11 | b_FD02_13)
                   || b_FD02_14 || b_FD64_13 || b_FD74_12 || b_FD74_13
                   || b_FD40_15 || b_FD3C_0 || w_FA5C < c_48810) {
            v_CE69 = 0;
        } else if (b_FD64_7 || v_CE68 == 1) {
#else
    if (b_FD5C_7 || b_FD90_10 || b_FD90_11 || b_FD8C_15
        || b_FD14_4 || b_FD84_4 || b_FD64_6) {
        b_FD64_0 = 1;
        v_CE69 = 0;
    } else {
        b_FD64_0 = 0;
        if (!b_FD64_3 || v_CE6A == 0 || (b_FD02_11 | b_FD02_13)
            || b_FD64_14 || b_FD02_14 || b_FD64_13 || b_FD94_8
            || b_FD74_12 || b_FD74_13 || b_FD40_15 || b_FD3C_0
            || w_FA5C < c_48810) {
            v_CE69 = 0;
        } else if (b_FD64_7 || v_CE68 == 1) {
#endif
            if (!b_FD74_9 && !b_FD74_8) {
                v_CE69 = 0;
            } else if ((!b_FD42_0 && f_603AA(f_60204(w_E1BE, w_E1C0), w_E1C0) > c_482E7)
                       || (!b_FD64_2 && f_60000(s_E1BA) > c_48446)) {
                v_CE69 = 0;
            } else if (f_601AE(w_FAB0, c_48494) < w_FAB6) {
                v_CE75 += c_481B2;
                if (v_CE75 < c_481B2)
                    v_CE75 = 0xFF;
                if (v_CE75 >= c_481F9)
                    v_CE69 = 0;
            } else if (v_CE75 != 0) {
                v_CE75--;
            }

            if (b_FD64_7 && v_CE69 != 0) {
#if SW_GEN >= 0x0110AB
                if (v_CE6A == 1 || (b_FD74_9 && !b_FD74_8) || b_FD14_9) {
#else
                if (v_CE6A == 1 || (b_FD74_9 && !b_FD74_8)) {
#endif
                    v_CE69 = 1;
                } else if (b_FD64_2) {
                    w_E1BC++;
                    if (w_E1BC > c_48798 || f_60204(w_E1A8, w_FA5C) > c_48804)
                        v_CE69 = 1;
                } else {
                    w_E1BC = 0;
                    if (s_E1B4 > c_48130 || s_E1B4 < c_48132)
                        v_CE69 = 1;
                }
            }
        }
    }

    if (v_CE69 != 7) {
        b_FD64_7 = 0;
        b_FD64_2 = 0;
        w_E0A8 = 0;
        b_FD64_10 = 0;
        v_CE75 = 0;
        if (b_FD64_1) {
            if (b_FD64_0)
                b_FD64_1 = 0;
            else
                v_CE69 = 7;
        }
    } else if (b_FD64_7) {
        if (b_FD64_1) {
            if (v_CE6A == 3 || v_CE6A == 6)
                v_CE69 = v_CE6A;
            else
                v_CE69 = 7;
        } else if (b_FD64_2) {
            if (f_60220(w_E0A8, c_4870C) > w_FAB2 || v_FAB3 < c_48196)
                v_CE69 = 5;
            else if (v_CE6A == 3 || v_CE6A == 5 || v_CE6A == 6)
                v_CE69 = 7;
            else
                v_CE69 = v_CE6A;
            if (v_CE69 != 7) {
                b_FD64_2 = 0;
                f_11B72();
            }
        } else {
            if (v_CE6D == 1 && v_CE6A != 2 && v_CE6A != 4
                && w_FAB2 > w_E0A4 && v_FAB3 > c_48196) {
                b_FD64_2 = 1;
                w_E0A8 = w_E0A4;
                v_CE69 = 0;
            } else {
                v_CE69 = v_CE6A;
            }
        }
    } else {
        if (!b_FD64_1)
            w_E1AA = w_E1A8;
        if (b_FD74_8 && b_FD64_10 && w_FA5C >= c_4880E
            && (v_CE6A == 2 || v_CE6A == 4
                || (v_CE6A == 5 && w_E1AA >= c_4880E && ((uint16)c_4842F << 7) >= w_E1AA))) {
            b_FD64_7 = 1;
            b_FD64_10 = 0;
            if (b_FD64_1) {
                if (v_CE6A == 5 && w_E1AA < w_E1A8) {
                    w_E1A8 = w_E1AA;
                    v_CE69 = 5;
                    v_CE6D = 0;
                    v_CE68 = 0;
                    f_11B72();
                } else {
                    v_CE69 = 7;
                }
            } else {
                v_CE69 = v_CE6A;
                f_11B72();
            }
        } else {
            v_CE69 = 7;
        }
    }

    if (v_CE69 == 0 || v_CE69 == 1 || v_CE6C == 0)
        f_11B72();
    else
        v_CE6C--;

    if (b_FD64_1) {
        if (f_60220(w_E1B0, (uint16)c_48434 << 4) > w_FA5C || v_C42E < c_482DD) {
            b_FD64_1 = 0;
            if (!b_FD64_7) {
                w_E1A8 = w_E1AA;
                v_CE69 = 0;
                f_11B72();
            }
        } else if (b_FD64_7) {
            w_E1AA = w_E1A8;
        }
    } else if (!b_FD64_0 && w_FA5C >= w_E1B0 && v_C42E > c_482DD) {
        b_FD64_1 = 1;
#if SW_GEN >= 0x0110C6
        if (b_FD64_2) {
            w_E1AA = w_E1A8;
            w_E1A8 = w_E1B0;
            b_FD64_7 = 0;
            b_FD64_2 = 0;
            w_E0A8 = 0;
            b_FD64_10 = 0;
        } else if (!b_FD64_7 || w_E1A8 >= w_E1B0) {
            w_E1AA = w_E1A8;
            w_E1A8 = w_E1B0;
        }
#else
        b_FD64_2 = 0;
        w_E0A8 = 0;
        if (!b_FD64_7 || w_E1A8 >= w_E1B0) {
            w_E1AA = w_E1A8;
            w_E1A8 = w_E1B0;
        }
#endif
        v_CE69 = 5;
        v_CE6D = 0;
        v_CE68 = 0;
        f_11B72();
    }
}

