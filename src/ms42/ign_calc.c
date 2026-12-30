/*
 * ign_calc.c - MS42 ignition timing calculation and torque-intervention ramping (f_26BFC)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

#define OFF80(x) ((sint16)(uint8)(sint8)(x) - 0x80)

extern const uint8  c_482B3, c_482D2, c_482D6, c_48369, c_483C2, c_483C3;
extern const uint8  c_483D2, c_483F6, c_483F7, c_4843D, c_48440;
extern const uint16 c_48768, c_4881A, c_4881C, c_4881E, c_48826, c_48828;
extern const uint16 c_4882A, c_4882C, c_4882E, c_48830;

extern const uint8  c_48C11[], c_48C17[], c_48ED8[], c_48F04[], c_48F09[];
extern const uint8  c_48F0E[], c_48F17[], c_48F20[], c_48F25[], c_48F2E[];
extern const uint8  c_48F37[], c_48F4B[], c_48F54[], c_48F81[], c_490C3[];
extern const uint8  c_490CF[], c_490D4[];
extern const uint16 c_4911E[], c_493F4[], c_4948A[], c_494BA[], c_49594[];
extern const uint16 c_4964E[], c_49670[], c_496AE[], c_496B8[], c_496E2[];
extern const uint16 c_49716[], c_49720[];

extern const uint16 c_4CB7A[], c_4CE26[], c_4CE4E[], c_4CE56[];
extern const uint8  c_4EBC8[], c_4EBD8[], c_4EC18[], c_4EC58[], c_4EC5C[];
extern const uint8  c_4EC9C[], c_4ECA6[], c_4ECF6[], c_4EDC2[], c_4EDCE[];
extern const uint8  c_4EDD2[], c_4EF12[], c_4F052[], c_4F055[], c_4F12D[];
extern const uint8  c_4F151[], c_4F291[], c_4F2B5[], c_4F379[], c_4F389[];
extern const uint8  c_4F3A1[], c_4F3B9[], c_4F7E8[], c_4F800[], c_4F814[];

extern sint8  v_C306, v_C307;
extern uint8  v_C309;
extern uint8  v_C424, v_C428, v_C42E, v_C42F, v_C431, v_C442, v_C444, v_C447, v_C448;
extern uint8  v_C44A, v_C44B, v_C44F, v_C450, v_C455, v_C456, v_C459, v_C45A, v_C45B;
extern uint8  v_C45C, v_C45F, v_C460, v_C461, v_C462;
extern uint8  v_CE40, v_CE41, v_CE43, v_CE44;
extern sint8  v_CE48;
extern uint16 w_CE60;
extern uint8  v_D1AE, v_D31C;
extern volatile uint16 w_E07C, w_E07E;
extern uint16 w_E07A, w_E082, w_E088, w_E08C, w_E08E, w_E090, w_E092, w_E0A2;
extern volatile uint8 v_E07D;
extern uint8  v_E07B, v_E07C, v_E080, v_E083, v_E10F;
extern uint16 w_F992, w_F9A8, w_F9AA;
extern uint16 w_FA12[];
extern uint16 w_FA22, w_FA28, w_FA44;
extern volatile uint8 v_FA45;
extern uint8  v_FA29;
extern volatile uint16 w_FA5E;
extern volatile uint16 w_FA60;
extern volatile uint16 w_FA64;
extern uint16 w_FA62, w_FA66, w_FA68, w_FA6E, w_FA70;
extern volatile uint16 w_FA7A;
extern uint16 w_FA72, w_FA74, w_FA76, w_FA78, w_FA7C;
extern volatile uint8 v_FA63;
extern volatile uint8 v_FA65;
extern uint8  v_FA5F, v_FA62, v_FA64, v_FA67, v_FA69, v_FA6D;
extern uint8  v_FA6F, v_FA7A, v_FA7B, v_FA7C, v_FA7D, v_FA99, v_FAB3;
extern uint16 w_FD40, w_FD56, w_FD58;

extern bit b_FD02_9;
extern bit b_FD06_13;
#if SW_GEN >= 0x0110C6
extern bit b_FD06_14, b_FD06_15;
#else
extern bit b_FD06_10;
#define b_FD06_14 b_FD06_10
#define b_FD06_15 b_FD08_0
#endif
extern bit b_FD08_0, b_FD08_1;
extern bit b_FD0E_13;
extern bit b_FD10_0, b_FD10_1, b_FD10_2, b_FD10_7, b_FD10_9;
extern bit b_FD3A_6;
extern bit b_FD3C_1, b_FD3C_2, b_FD3C_3, b_FD3C_4, b_FD3C_5;
extern bit b_FD3E_7, b_FD3E_10, b_FD3E_11, b_FD3E_13;
extern bit b_FD40_5, b_FD40_11;
extern bit b_FD42_3, b_FD42_8, b_FD42_13;
extern bit b_FD44_0, b_FD44_2, b_FD44_4, b_FD44_5, b_FD44_6;
extern bit b_FD44_8, b_FD44_9, b_FD44_10, b_FD44_12, b_FD44_13, b_FD44_14;
extern bit b_FD46_3, b_FD46_4, b_FD46_5, b_FD46_6;
extern bit b_FD56_0, b_FD56_1, b_FD56_2, b_FD56_3, b_FD56_4, b_FD56_5;
extern bit b_FD56_6, b_FD56_7, b_FD56_9, b_FD56_10, b_FD56_11, b_FD56_12;
extern bit b_FD56_13, b_FD56_15;
extern bit b_FD58_15;
extern bit b_FD5A_1, b_FD5A_6, b_FD5A_7, b_FD5A_9, b_FD5A_10;
extern bit b_FD60_1;
extern bit b_FD62_12;
extern bit b_FD70_2;
extern bit b_FD84_1;

extern uint8  f_2642C(uint16 a, uint8 b);
extern void   f_2ED48(void);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_6024A(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint16 f_603DE(uint16 a, uint16 b, uint16 c);
extern uint16 f_60578(uint16 a, uint16 b);
extern uint8  f_60580(uint16 a, uint16 b, sint8 f);
extern void   f_60882(const uint8 *ax, uint8 v);
extern void   f_608CA(const uint8 *ax, uint8 v);
extern void   f_60916(const uint16 *ax, uint16 v);
extern void   f_6095A(const uint16 *ax, uint16 v);
extern uint8  f_609A4(const uint8 *tbl);
extern uint16 f_609D8(const uint16 *tbl);
extern uint8  f_60A0C(const uint8 *map);
extern void   f_60B40(const uint8 *ax, uint8 v);
extern void   f_60B66(const uint8 *ax, uint8 v);
extern uint8  f_60BDE(const uint8 *tbl);
extern uint16 f_60BEA(const uint16 *tbl);
extern uint8  f_60BF6(const uint8 *map);

void f_26BFC(void) /* 0110C6: 0x26BFC */
{
    uint16 r9;
    uint16 r8;
    uint16 r7;
    uint16 r6;

    if (!b_FD02_9) {
#if SW_GEN >= 0x0110C6
        v_C45C = 0x80;
#endif
        switch (w_FD40 & 7) {
        case 1:
            f_60916(c_494BA, w_FA22);
            v_C44F = f_609A4(c_4F052);
            r6 = v_C44F + OFF80(v_CE44);
            break;

        case 2:
            if (v_C309 == 3) {
                f_60916(c_49716, w_FA22);
                f_6095A(c_49720, w_FA44);
                v_C44F = f_60A0C(c_4F379);
            } else if (v_C309 != 2) {
                f_60916(c_4911E, w_FA22);
                f_6095A(c_49594, w_FA44);
                v_C44F = f_60A0C(c_4F12D);
            } else {
                f_60916(c_4911E, w_FA22);
                f_6095A(c_49594, w_FA44);
                v_C44F = f_60580(f_60A0C(c_4F12D), f_60A0C(c_4F291), v_C306);
            }
#if SW_GEN >= 0x0110C6
            r6 = v_C44F + OFF80(v_CE40);
            r6 += OFF80(v_CE41);
#else
            r6 = v_C44F + OFF80(v_CE41);
#endif
            if (b_FD60_1) {
                f_60916(c_4948A, w_CE60 + 0x8000);
                r6 += (sint16)f_2642C(f_609A4(c_4EDC2), v_E080) - 0x80;
            } else if (b_FD56_15) {
                f_60916(c_496AE, w_CE60 + 0x8000);
                r6 += (sint16)f_609A4(c_4EDCE) - 0x80;
            }
            if (b_FD40_5) {
                f_60882(c_48F20, v_C42E);
                v_C459 = f_2642C(f_609A4(c_4EC58), v_E07B);
                if (!b_FD3A_6 && v_C459 == 0x80) {
                    b_FD40_5 = 0;
                    w_E07A = 0;
                } else {
#if SW_GEN >= 0x0110C6
                    v_C45C = v_C459;
#endif
                    r6 += OFF80(v_C459);
                }
            }
            if (b_FD44_8 && b_FD44_9) {
                if (b_FD42_3)
                    r7 = c_483C2;
                else
                    r7 = c_483C3;
                if (b_FD42_8 || v_C442 > c_483F7 || (uint8)r7 > v_C424) {
                    b_FD44_9 = 0;
                    b_FD44_10 = 0;
                    b_FD44_8 = 0;
                    w_FA7A = 0x8000;
                    w_F9A8 = 1;
                } else if (b_FD44_10) {
                    if (v_C428 == 0) {
                        if (b_FD3A_6) {
                            r7 = (uint16)f_2642C(v_C459, c_4843D) << 8;
                        } else {
                            f_60882(c_48F20, v_C42E);
                            r7 = (uint16)f_2642C(f_609A4(c_4EC58), c_4843D) << 8;
                        }
                        if (r7 < (uint16)(w_FA7A - c_48826))
                            r7 = w_FA7A - c_48826;
                        else
                            b_FD44_10 = 0;
                        w_FA7A = r7;
                    }
                } else {
                    if (b_FD3A_6) {
                        v_FA7B = f_2642C(v_C459, c_4843D);
                    } else {
                        f_60882(c_48F20, v_C42E);
                        v_FA7B = f_2642C(f_609A4(c_4EC58), c_4843D);
                    }
                    v_FA7A = 0;
                }
            }
            if (b_FD62_12) {
                w_E07C = f_60220(w_E07C, c_48828);
                if (v_E07D <= v_CE43) {
                    v_E07D = v_CE43;
                    v_E07C = 0;
                }
#if SW_GEN >= 0x0110C6
                if (b_FD3C_2) {
                    if (v_E07D < v_C45C) {
                        r6 += (sint16)(0x80 - (v_C45C - (uint16)v_E07D)) - 0x80;
                        v_C45C = v_E07D;
                    }
                } else
#endif
                {
                    r6 += OFF80(v_E07D);
                }
            }
            if (b_FD10_0) {
                r6 += OFF80(v_E083);
                b_FD10_0 = 0;
            } else {
                f_60882(c_48C11, v_E10F);
                f_608CA(c_48C17, v_FA45);
                w_E088 = (uint16)f_60A0C(c_4F055) << 8;
                if (f_60204(w_E088, w_E082) < c_48830) {
                    w_E082 = w_E088;
                } else if (w_E088 < w_E082) {
                    w_E082 = f_60220(w_E082, c_48830);
                } else {
                    w_E082 = f_601AE(w_E082, c_48830);
                }
                r6 += OFF80(v_E083);
            }
            break;

        default:
            if (b_FD3C_3 || b_FD44_6 || (b_FD56_6 && !b_FD56_3)) {
                if (!b_FD56_6) {
                    if (v_C309 == 3)
                        goto L_27030;
                    if (v_C309 == 2)
                        goto L_26FD0;
                    f_60916(c_496B8, w_FA22);
                    f_6095A(c_496E2, w_FA28);
                    v_C44F = f_60A0C(c_4F151);
                    goto L_27054;
                L_26FD0:
                    f_60916(c_496B8, w_FA22);
                    f_6095A(c_496E2, w_FA28);
                    r9 = f_60A0C(c_4EF12);
                    v_C456 = (uint8)(f_603DE(v_FA99, (uint16)f_60A0C(c_4EDD2) - (uint8)r9, 0xFF) + r9);
                    v_C44F = f_60580(f_60A0C(c_4F151), v_C456, v_C307);
                    goto L_27054;
                L_27030:
                    f_60916(c_4964E, w_FA22);
                    f_6095A(c_49670, w_FA28);
                    v_C44F = f_60A0C(c_4F2B5);
                L_27054:;
                }
                f_60882(c_48F4B, v_C42E);
                f_608CA(c_48F54, v_FA29);
                v_C450 = f_2642C(f_60A0C(c_4ECF6), v_C444);
                r6 = v_C44F + ((sint16)v_C450 - 0x80);
                if (r6 >= 0x8000)
                    v_C45F = 0;
                else if (r6 > 0xFF)
                    v_C45F = 0xFF;
                else
                    v_C45F = (uint8)r6;

                if (b_FD3C_3) {
                    if (!b_FD5A_9 && !b_FD5A_10) {
#if SW_GEN >= 0x0110C6
                        if (!b_FD06_14 && !b_FD08_0 && !b_FD06_13 && (b_FD5A_6 || b_FD08_1)) {
#else
                        if (!b_FD06_14 && (b_FD5A_6 || b_FD08_1)) {
#endif
                            b_FD06_14 = 1;
                            b_FD06_15 = 1;
                            f_60B40(c_48F04, v_C42E);
                            v_C455 = f_60BDE(c_4F814);
                        }
                    } else {
                        v_C461 = 0x80;
                        b_FD56_4 = 0;
                        b_FD56_0 = 0;
                        b_FD56_11 = 0;
#if SW_GEN >= 0x0110C6
                        b_FD06_15 = 0;
                        b_FD06_14 = 0;
                        b_FD08_0 = 0;
                        w_F992 = 0;
#else
                        b_FD06_14 = 0;
#endif
                    }
                    if (v_C455 >= (1 << v_C431))
                        v_C455 -= (uint8)(1 << v_C431);
                    else
                        v_C455 = 0;

                    if (b_FD06_14 && v_C455 == 0) {
                        b_FD56_4 = 1;
                        f_60882(c_48F04, v_C42E);
                        f_608CA(c_48F09, v_FA29);
                        r7 = f_2642C(f_60A0C(c_4EBC8), v_C448);
#if SW_GEN >= 0x0110C6
                        if ((b_FD06_15 || (!b_FD08_0 && !b_FD06_13 && (b_FD5A_6 || b_FD08_1))) &&
                            (uint8)r7 < v_C461) {
                            if (b_FD06_15) {
                                b_FD06_15 = 0;
                                if (c_48369 != 0) {
                                    b_FD08_0 = 1;
                                    w_F992 = c_48369;
                                }
                            }
#else
                        if ((b_FD06_15 || b_FD5A_6 || b_FD08_1) &&
                            (uint8)r7 < v_C461) {
                            b_FD06_15 = 0;
#endif
                            v_C461 = (uint8)r7;
                            f_60B40(c_48F04, v_C42E);
                            v_C460 = f_60BDE(c_4F800);
                            _bfld(w_FD56, 0x0803, 0x0800);
                        }
                    }
                    if (b_FD56_4) {
                        if (v_C460 == 0) {
                            v_C461 = 0x80;
                            b_FD56_4 = 0;
                            _bfld(w_FD56, 0x0803, 0x0001);
                        } else {
                            if (v_C460 >= (1 << v_C431))
                                v_C460 -= (uint8)(1 << v_C431);
                            else
                                v_C460 = 0;
                            r6 += OFF80(v_C461);
                        }
                    }
                    if (v_C42E <= c_482D6 && v_C424 >= c_483D2) {
                        f_60882(c_48F37, (uint8)(v_D1AE + 0x80));
                        r6 += (sint16)f_609A4(c_4ECA6) - 0x80;
                        f_60882(c_48F37, (uint8)(v_D31C + 0x80));
                        r6 += (sint16)f_609A4(c_4EC9C) - 0x80;
                    }
                }
            } else {
                f_60916(c_493F4, w_FA22);
                f_608CA(c_48F81, v_C424);
                if (b_FD56_5) {
                    if (!b_FD42_13)
                        v_C44F = f_60A0C(c_4F3A1);
                    else
                        v_C44F = f_60A0C(c_4F3B9);
                } else {
                    v_C44F = f_60A0C(c_4F389);
                }
                r6 = v_C44F;
                v_C45F = v_C44F;
            }
            if (b_FD40_5) {
                f_60882(c_48F0E, v_C42E);
                f_608CA(c_48F17, v_FA45);
                if (b_FD42_3)
                    r7 = f_60A0C(c_4EBD8);
                else
                    r7 = f_60A0C(c_4EC18);
                v_C459 = f_2642C(r7, v_FA67);
                if (!b_FD3A_6 && (b_FD5A_1 || v_C459 == 0x80)) {
                    b_FD40_5 = 0;
                    w_FA66 = 0;
                    v_C459 = 0x80;
                } else if (!b_FD5A_1) {
                    r6 += OFF80(v_C459);
                }
            }
            if (v_C442 > c_483F7) {
                w_E08E = 0;
                b_FD44_9 = 0;
                b_FD44_10 = 0;
                b_FD44_8 = 0;
                w_FA7A = 0x8000;
                w_F9A8 = 0;
            }
        }

        if (b_FD46_3) {
#if SW_GEN >= 0x0110C6
            if (w_E08C == 0) {
                b_FD44_5 = 0;
                b_FD10_2 = 1;
            } else if (!b_FD10_2 && v_C442 > c_483F6) {
                b_FD44_5 = 0;
            } else {
                b_FD44_5 = 1;
            }
            if (v_C442 > c_483F6 || b_FD42_8)
                b_FD46_5 = 1;
#else
            if (b_FD42_8 || b_FD3C_5)
                b_FD44_5 = 0;
#endif
            f_60882(c_48F25, v_C42E);
            f_608CA(c_48F2E, v_FAB3);
#if SW_GEN >= 0x0110C6
            v_C45A = f_2642C(f_2642C(f_60A0C(c_4EC5C), v_FA69), v_FA6D);
            if (v_C45A < 0x80)
                b_FD46_6 = 1;
            else
                b_FD46_6 = 0;
#else
            v_C45A = f_2642C(f_60A0C(c_4EC5C), v_FA69);
#endif
#if SW_GEN >= 0x0110C6
            if (!b_FD44_4 && v_C45A == 0x80) {
#else
            if (!b_FD44_5 && v_C45A == 0x80) {
#endif
                w_FA68 = 0;
                b_FD46_3 = 0;
#if SW_GEN >= 0x0110C6
            } else if (b_FD3C_2) {
                r9 = v_C459 + OFF80(v_C45A);
                if ((uint8)r9 < v_C45C) {
                    r6 += (sint16)(0x80 - (v_C45C - (uint8)r9)) - 0x80;
                    v_C45C = (uint8)r9;
                }
#endif
            } else {
                r6 += OFF80(v_C45A);
            }
        }

        if (b_FD44_12) {
            if (v_FA45 <= c_482B3) {
                if (b_FD44_13) {
                    if (v_C42E > c_482D2) {
                        w_E090 = c_48768;
                        b_FD44_13 = 0;
                        b_FD44_14 = 0;
                        w_F9AA = 0;
                    } else if (b_FD44_14) {
                        if (v_C428 == 0) {
                            f_60882(c_48F20, v_C42E);
                            r7 = (uint16)f_2642C(f_609A4(c_4EC58), c_4843D) << 8;
                            if (r7 < (uint16)(w_FA7C - c_4882A))
                                r7 = w_FA7C - c_4882A;
                            else
                                b_FD44_14 = 0;
                            w_FA7C = r7;
                        }
                    } else {
                        f_60882(c_48F20, v_C42E);
                        v_FA7D = f_2642C(f_609A4(c_4EC58), c_4843D);
                        v_FA7C = 0;
                    }
                }
#if SW_GEN >= 0x0110C6
                if (!b_FD3C_2)
#endif
                    r6 += OFF80(v_FA7D);
            } else {
                w_E090 = c_48768;
                b_FD44_13 = 0;
                b_FD44_14 = 0;
                w_F9AA = 0;
                b_FD44_12 = 0;
                w_FA7C = 0x8000;
            }
        }

        if (b_FD44_8) {
#if SW_GEN < 0x0110C6
            r6 += OFF80(v_FA7B);
#endif
            r7 = (uint16)v_FA7B + OFF80(v_FA7D);
            if (r7 >= 0x8000)
                v_C45B = 0;
            else if (r7 > 0xFF)
                v_C45B = 0xFF;
            else
                v_C45B = (uint8)r7;
        } else {
            v_C45B = v_FA7D;
        }

#if SW_GEN >= 0x0110C6
        if (b_FD3C_2) {
            if (v_C45B < v_C45C) {
                r6 += (sint16)(0x80 - (v_C45C - v_C45B)) - 0x80;
                v_C45C = v_C45B;
            }
        } else {
            r6 += OFF80(v_FA7B);
        }
#endif

        if (w_E07C < 0x8000 && !b_FD62_12) {
            w_E07C = f_601AE(w_E07C, c_48828 << v_C431);
            if (w_E07C > 0x8000)
                w_E07C = 0x8000;
#if SW_GEN >= 0x0110C6
            if (b_FD3C_2) {
                if (v_E07D < v_C45C) {
                    r6 += (sint16)(0x80 - (v_C45C - (uint16)v_E07D)) - 0x80;
                    v_C45C = v_E07D;
                }
            } else
#endif
            {
                r6 += OFF80(v_E07D);
            }
        }

        if (b_FD3C_4 || b_FD3C_5) {
            if (w_FA78 > 0 && !b_FD44_0)
                w_FA78 = f_60220(w_FA78, w_FA12[v_C428] >> (uint8)(5 - v_C431));
            if (!b_FD56_6 || b_FD56_3) {
                if (!b_FD44_6) {
                    r8 = f_6034A(w_FA12[v_C428] >> (uint8)(5 - v_C431), w_FA78);
                    r7 = (uint16)v_C44F << 8;
                    if (r7 < w_FA6E && w_FA78 > 0) {
                        w_FA6E = f_60220(w_FA6E, f_60578(w_FA6E - r7, r8));
                        r6 = v_FA6F;
                        if (r6 <= v_C44F)
                            r6 = v_C44F;
                        w_FA62 = 0x8000 - f_60578(0x8000 - w_FA62, 0xFFFF - r8);
                    } else if (b_FD56_7) {
                        w_FA6E = f_601AE(w_FA6E, f_60578(r7 - w_FA6E, r8));
                        r6 = v_FA6F;
                        if (r6 >= v_C44F) {
                            r6 = v_C44F;
                            b_FD56_7 = 0;
                        }
                        w_FA62 = 0x8000 - f_60578(0x8000 - w_FA62, 0xFFFF - r8);
                    } else if (b_FD56_9) {
                        f_60882(c_48ED8, (uint8)(v_C42F + 0x80));
                        r8 = f_609D8(c_4CB7A);
                        w_FA6E = f_601AE(w_FA6E, r8);
                        r6 = v_FA6F;
                        if (r6 >= v_C44F) {
                            r6 = v_C44F;
                            b_FD56_9 = 0;
                        }
                        w_FA62 = 0x8000 - f_60220(0x8000 - w_FA62, f_60362(r8, 0x80 - v_FA63, f_6024A(v_C44F, r6 - 0x3F)));
                    } else {
                        r6 = v_C44F;
                        w_FA6E = (uint16)v_C44F << 8;
                        if (!b_FD3E_10)
                            w_FA62 = 0x8000;
                    }
                    if (b_FD56_5 && v_FA5F <= v_C44F && w_FA78 == 0)
                        b_FD56_2 = 1;
                } else {
                    r7 = v_C459 + OFF80(v_C45A);
                    r7 += OFF80(v_C45B);
                    if (r7 >= 0x8000) {
                        w_FA62 = 0;
                    } else if (r7 > 0x80) {
                        w_FA62 = 0x8000;
                    } else {
                        v_FA63 = (uint8)r7;
                        v_FA62 = 0;
                    }
                }
            } else {
                w_FA6E = f_60220(w_FA6E, w_FA74 << v_C431);
                if (w_FA6E <= w_FA72) {
                    w_FA6E = w_FA72;
                    if (!b_FD0E_13)
                        b_FD56_3 = 1;
                    b_FD56_2 = b_FD56_5;
                }
                r6 = v_FA6F;
                w_FA62 = 0x8000 - f_60220(0x8000 - w_FA62, w_FA76);
            }
        }

        b_FD46_4 = b_FD44_8 | b_FD44_12;
        if (r6 >= 0x8000)
            r6 = 0;
        else if (r6 > 0xFF)
            r6 = 0xFF;
        v_C44A = (uint8)r6;
    }

    b_FD70_2 = 1;
    r6 = (uint16)v_C44A << 8;
    if (b_FD56_0) {
        f_60B40(c_48F04, v_C42E);
        r8 = f_60BEA(c_4CE56);
        w_FA70 = f_601AE(w_FA70, r8);
        if (r6 < w_FA70) {
            w_FA70 = r6;
            b_FD06_14 = 0;
        }
    } else if (b_FD56_11) {
        f_60B40(c_48F04, v_C42E);
        r8 = f_60BEA(c_4CE4E);
        w_FA70 = f_60220(w_FA70, r8);
        if (r6 > w_FA70)
            w_FA70 = r6;
    } else {
        w_FA70 = r6;
    }

    if (b_FD3C_1 || b_FD56_6 || b_FD56_2 || w_FA78 > 0 ||
        b_FD56_15 || b_FD60_1 || b_FD58_15 || b_FD56_9) {
        r7 = r6;
        _bfld(w_FD56, 0x0803, 0x0000);
        b_FD40_11 = 0;
        b_FD10_9 = 0;
    } else if ((uint8)b_FD10_9 == 1 && w_FA5E <= w_FA70) {
        w_E0A2 = f_60220(w_E0A2, w_FA12[v_C428] >> 3);
        r7 = f_601AE(w_FA5E, f_60578(f_60220(r6, w_FA5E), f_6034A(w_FA12[v_C428] >> 3, w_E0A2)));
        if (r7 > w_FA70)
            r7 = w_FA70;
        if (w_E0A2 == 0 || (r7 >> 8) >= (r6 >> 8)) {
            r7 = r6;
            b_FD10_9 = 0;
        }
    } else if (b_FD56_0) {
        if (w_FA5E < w_FA70)
            r7 = f_601AE(w_FA5E, r8);
        else
            r7 = w_FA70;
        if (r7 >= r6) {
            r7 = r6;
            _bfld(w_FD56, 0x0803, 0x0000);
        }
        b_FD10_9 = 0;
    } else if (b_FD56_11 && r6 <= w_FA5E) {
        r7 = f_60220(w_FA5E, r8);
        if (r7 <= r6) {
            r7 = r6;
            _bfld(w_FD56, 0x0803, 0x0000);
        }
        b_FD10_9 = 0;
    } else if ((w_FD58 & 0x3F) && r6 <= w_FA5E) {
        r7 = r6;
    } else if (b_FD44_2 && b_FD40_11) {
        r7 = (uint16)v_C447 << 8;
        _bfld(w_FD56, 0x0803, 0x0000);
        b_FD10_9 = 0;
    } else if (b_FD40_11) {
        if (r6 < w_FA5E) {
            r7 = f_60220(w_FA5E, c_4881A);
            if (r7 <= r6) {
                r7 = r6;
                b_FD40_11 = 0;
            }
        } else {
            r7 = f_601AE(w_FA5E, c_4881A);
            if (r7 >= r6) {
                r7 = r6;
                b_FD40_11 = 0;
            }
        }
        b_FD10_9 = 0;
    } else if (b_FD3E_13) {
        r7 = r6;
        b_FD10_9 = 0;
    } else if (b_FD56_1) {
        if (b_FD3C_3) {
            f_60B40(c_490C3, v_C42E);
            w_E092 = f_60BEA(c_4CE26);
            r7 = f_601AE(w_FA5E, w_E092);
        } else {
            f_60882(c_48ED8, (uint8)(v_C42F + 0x80));
            w_E092 = f_609D8(c_4CB7A);
            r7 = f_601AE(w_FA5E, w_E092);
        }
        if (r7 > r6) {
            r7 = r6;
            _bfld(w_FD56, 0x0803, 0x0000);
            b_FD56_10 = 1;
        }
        b_FD10_9 = 0;
    } else {
#if SW_GEN >= 0x0110C6
        if (v_FA45 >= c_48440)
            r9 = c_4881E;
        else if (w_FA22 >= c_4882E)
            r9 = c_4881C;
        else
            r9 = c_4881A;
        if (r6 > w_FA5E) {
            r7 = f_601AE(w_FA5E, r9);
            if (r7 > r6) {
                r7 = r6;
                if (b_FD56_12) {
                    b_FD56_12 = 0;
                    b_FD56_13 = 1;
                    w_E092 = r9;
                }
            }
        } else {
            r7 = f_60220(w_FA5E, r9);
            if (r7 < r6) {
                r7 = r6;
                if (b_FD56_12) {
                    b_FD56_12 = 0;
                    b_FD56_13 = 1;
                    w_E092 = r9;
                }
            }
        }
#else
        if (v_FA45 >= c_48440)
            r7 = c_4881E;
        else if (w_FA22 >= c_4882E)
            r7 = c_4881C;
        else
            r7 = c_4881A;
        if (r6 > w_FA5E) {
            r7 = f_601AE(w_FA5E, r7);
            if (r7 > r6)
                r7 = r6;
        } else {
            r7 = f_60220(w_FA5E, r7);
            if (r7 < r6)
                r7 = r6;
        }
#endif
    }

    if (!b_FD40_11) {
        if (b_FD3E_13 && b_FD5A_7) {
            f_60B40(c_490CF, v_C42E);
            f_60B66(c_490D4, v_C424);
            r8 = (uint16)f_60188(v_C44F, (sint8)(f_60BF6(c_4F7E8) - 0x80)) << 8;
            b_FD56_1 = 1;
            if (r8 < r7)
                r7 = r8;
#if SW_GEN >= 0x0110C6
        } else if (b_FD3E_7 || b_FD3E_11) {
            b_FD56_12 = 1;
#endif
        }
        if (b_FD10_7 && !b_FD5A_9 && !b_FD5A_10) {
            r8 = (uint16)f_60188(v_C44F, v_CE48) << 8;
            if (r8 < r7)
                r7 = r8;
        }
    }

#if SW_GEN >= 0x0110C6
    if (!b_FD3C_2) {
        if (b_FD10_1) {
            if (v_FA65 < ((uint16)v_FA63 + OFF80(v_E07D))) {
                w_FA64 = f_601AE(w_FA64, f_60362(f_60204(w_FA5E, r7), (((uint16)v_FA63 + OFF80(v_E07D)) << 8) - w_FA64, f_60204((uint16)v_C44A << 8, w_FA5E)));
                if (v_FA65 >= ((uint16)v_FA63 + OFF80(v_E07D))) {
                    v_FA65 = (uint16)((uint16)v_FA63 + OFF80(v_E07D));
                    v_FA64 = 0;
                    b_FD10_1 = 0;
                }
            } else {
                w_FA64 = f_60220(w_FA64, f_60362(f_60204(w_FA5E, r7), (uint16)(sint16)w_FA64 - (((uint16)v_FA63 + OFF80(v_E07D)) << 8), f_60204((uint16)v_C44A << 8, w_FA5E)));
                if (v_FA65 <= ((uint16)v_FA63 + OFF80(v_E07D))) {
                    v_FA65 = (uint16)((uint16)v_FA63 + OFF80(v_E07D));
                    v_FA64 = 0;
                    b_FD10_1 = 0;
                }
            }
        } else {
            v_FA65 = (uint16)((uint16)v_FA63 + OFF80(v_E07D));
            v_FA64 = 0;
        }
    } else if (b_FD10_1) {
        if (v_FA65 < v_C45C) {
            w_FA64 = f_601AE(w_FA64, f_60362(f_60204(w_FA5E, r7), ((uint16)v_C45C << 8) - w_FA64, f_60204((uint16)v_C44A << 8, w_FA5E)));
            if (v_FA65 >= v_C45C) {
                v_FA65 = v_C45C;
                v_FA64 = 0;
                b_FD10_1 = 0;
            }
        } else {
            w_FA64 = f_60220(w_FA64, f_60362(f_60204(w_FA5E, r7), (uint16)(sint16)w_FA64 - ((uint16)v_C45C << 8), f_60204((uint16)v_C44A << 8, w_FA5E)));
            if (v_FA65 <= v_C45C) {
                v_FA65 = v_C45C;
                v_FA64 = 0;
                b_FD10_1 = 0;
            }
        }
    } else {
        v_FA65 = v_C45C;
        v_FA64 = 0;
    }
#endif

    w_FA5E = r7;
    v_C44B = f_601F8(v_FA5F, (uint8)(0x80 - v_C462));

    if (!b_FD3C_4 && !b_FD3C_5) {
        r7 = v_C459 + OFF80(v_C45A);
        r7 += OFF80(v_C45B);
        if (r7 >= 0x8000)
            r7 = 0;
        else if (r7 > 0x80)
            r7 = 0x80;
#if SW_GEN >= 0x0110C6
        if (b_FD56_1 || b_FD56_12) {
#else
        if (b_FD56_1) {
#endif
            if (v_FA5F < v_C44A)
                goto L_27E4A;
            goto L_27E20;
        }
#if SW_GEN >= 0x0110C6
        if (b_FD56_10 || b_FD56_13) {
#else
        if (b_FD56_10) {
#endif
            w_FA62 = f_60220(w_FA62, w_E092);
            if (v_FA63 <= r7) {
                b_FD56_10 = 0;
#if SW_GEN >= 0x0110C6
                b_FD56_13 = 0;
#endif
                v_FA63 = (uint8)r7;
                v_FA62 = 0;
            }
        } else {
            v_FA63 = (uint8)r7;
            v_FA62 = 0;
        }
        goto L_27E4A;
    L_27E20:
        v_FA63 = f_6019E((uint8)r7, (uint8)(v_FA5F - v_C44A));
        if (v_FA63 > 0x80)
            v_FA63 = 0x80;
        v_FA62 = 0;
    L_27E4A:;
    }

    if (b_FD84_1 && w_E07E < 0x8000) {
        w_FA60 = f_60220(w_FA5E, 0x8000 - w_E07E);
        w_E07E = w_E07E + c_4882C;
        if (w_E07E > 0x8000)
            w_E07E = 0x8000;
    } else {
        w_FA60 = w_FA5E;
    }
    f_2ED48();
}

#else /* SW_GEN < 0x0110AB */

#define OFF80(x) ((sint16)(uint8)(sint8)(x) - 0x80)

extern const uint8  c25_4828C, c25_482A9, c25_482AD, c25_48387, c25_48388;
extern const uint8  c25_48394, c25_483AE, c25_483EF, c25_483F1;
extern const uint16 c25_485CE, c25_4867A, c25_4867C, c25_4867E, c25_48684;
extern const uint16 c25_48686, c25_48688, c25_4868A, c25_4868C;

extern const uint8  c25_48CFA[], c25_48D1D[], c25_48D22[], c25_48D2B[], c25_48D34[];
extern const uint8  c25_48D39[], c25_48D42[], c25_48D4B[], c25_48D8B[], c25_48EC4[];
extern const uint8  c25_48ECD[], c25_48EDE[], c25_48EE3[], c25_48EE8[];
extern const uint16 c25_48F3C[], c25_491CE[], c25_49260[], c25_49294[], c25_4934A[];
extern const uint16 c25_493F2[], c25_49414[], c25_49452[], c25_4946E[], c25_49498[];
extern const uint16 c25_494BA[], c25_494C4[];

extern const uint16 c25_4C9FC[], c25_4CA04[], c25_4CBF0[];
extern const uint8  c25_4E551[], c25_4E591[], c25_4E5D1[], c25_4E5D5[], c25_4E615[];
extern const uint8  c25_4E61F[], c25_4E72B[], c25_4E737[], c25_4E73B[], c25_4E80C[];
extern const uint8  c25_4E830[], c25_4E970[], c25_4E994[], c25_4EAD4[], c25_4EB98[];
extern const uint8  c25_4EBA8[], c25_4EBC0[], c25_4EBD8[], c25_4F1C5[], c25_4F1D9[];
extern const uint8  c25_4F1E9[], c25_4F201[];

extern volatile uint8 v25_C177;
extern uint8  v25_C1F1;
extern uint8  v25_C689, v25_C8E9;
extern uint8  v25_C8F0, v25_C8F1, v25_C8F2, v25_C8F3, v25_C8F4, v25_C8F5, v25_C901;
extern uint8  v25_CA8E, v25_CA8F, v25_CA90;
extern sint8  sb25_CAE7, sb25_CAE8;
extern uint8  v25_CB1E;
extern uint8  v25_CD0E, v25_CD0F, v25_CD12, v25_CD13, v25_CD14, v25_CD16, v25_CD17;
extern uint8  v25_CD1A, v25_CD1B, v25_CD1E, v25_CD1F, v25_CD20, v25_CD24;
extern uint8  v25_E015, v25_E017, v25_E019, v25_E01A, v25_E01F;
extern volatile uint8 v25_E01B;
extern uint8  v25_E044, v25_E045, v25_E047, v25_E049;
extern uint8  v25_F977, v25_F9C2, v25_F9D4;
extern sint8  sb25_F9EF;

extern uint16 w25_C176, w25_C184, w25_C18E;
extern uint16 w25_C8EE, w25_C8F2, w25_C8F4, w25_C8FC, w25_C8FE;
extern volatile uint16 w25_C8F0;
extern uint16 w25_C900, w25_C902, w25_C904, w25_C906;
extern uint16 w25_E012, w25_E014, w25_E016, w25_E018;
extern volatile uint16 w25_E01A, w25_E01C, w25_E01E, w25_E020;
extern uint16 w25_E428, w25_E42A;
extern uint16 w25_F8F8[];
extern uint16 w25_F976;

extern uint16 w25_FD32, w25_FD52, w25_FD54;
extern bit b25_FD08_11, b25_FD08_13;
extern bit b25_FD0E_0;
extern bit b25_FD12_14;
extern bit b25_FD2E_1, b25_FD2E_2, b25_FD2E_3, b25_FD2E_4, b25_FD2E_5;
extern bit b25_FD30_10, b25_FD30_13;
extern bit b25_FD32_5, b25_FD32_11;
extern bit b25_FD34_3, b25_FD34_8, b25_FD34_13;
extern bit b25_FD36_0, b25_FD36_2, b25_FD36_5, b25_FD36_6;
extern bit b25_FD36_8, b25_FD36_9, b25_FD36_10, b25_FD36_12, b25_FD36_13, b25_FD36_14;
extern bit b25_FD38_3, b25_FD38_4;
extern bit b25_FD3A_6;
extern bit b25_FD42_1;
extern bit b25_FD44_12;
extern bit b25_FD46_1, b25_FD46_6, b25_FD46_7, b25_FD46_9, b25_FD46_10;
extern bit b25_FD52_0, b25_FD52_1, b25_FD52_2, b25_FD52_3, b25_FD52_4, b25_FD52_5;
extern bit b25_FD52_6, b25_FD52_7, b25_FD52_9, b25_FD52_10, b25_FD52_15;
extern bit b25_FD54_15;
extern bit b25_FD58_1;
extern bit b25_FD62_2;
extern bit b25_FD78_1;

extern uint8  f_2642C(uint8 a, uint8 b);
extern void   f_2ED48(void);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_6024A(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint16 f_60578(uint16 a, uint16 b);
extern uint8  f_60580(uint16 a, uint16 b, sint8 f);
extern void   f_60882(const uint8 *axis, uint8 val);
extern void   f_608CA(const uint8 *axis, uint8 val);
extern void   f_60916(const uint16 *axis, uint16 val);
extern void   f_6095A(const uint16 *axis, uint16 val);
extern uint8  f_609A4(const uint8 *tab);
extern uint16 f_609D8(const uint16 *tab);
extern uint8  f_60A0C(const uint8 *map);
extern void   f_60B40(const uint8 *axis, uint8 val);
extern void   f_60B66(const uint8 *axis, uint8 val);
extern uint16 f_60BEA(const uint16 *tab);
extern uint8  f_60BF6(const uint8 *map);
extern uint8  f_60C2C(const uint8 *tab);

void f_26BFC(void) /* 0110C6: 0x26BFC */
{
    uint16 r9;
    uint16 r8;
    uint16 r7;

    if (!b25_FD0E_0) {
        switch (w25_FD32 & 7) {
        case 1:
            f_60916(c25_49294, w25_C184);
            v25_CD1A = f_609A4(c25_4E73B);
            r7 = v25_CD1A + OFF80(v25_CD0F);
            break;

        case 2:
            if (!b25_FD58_1) {
                f_60916(c25_494BA, w25_C184);
                f_6095A(c25_494C4, w25_C176);
                v25_CD1A = f_60A0C(c25_4EB98);
            } else {
                f_60916(c25_48F3C, w25_C184);
                f_6095A(c25_4934A, w25_C176);
                v25_CD1A = f_60580(f_60A0C(c25_4E80C), f_60A0C(c25_4E970), sb25_CAE7);
            }
            r7 = v25_CD1A + OFF80(v25_CD0E);
            if (b25_FD42_1) {
                f_60916(c25_49260, w25_C18E + 0x8000);
                r7 += (sint16)f_2642C(f_609A4(c25_4E72B), v25_CD14) - 0x80;
            } else if (b25_FD52_15) {
                f_60916(c25_49452, w25_C18E + 0x8000);
                r7 += (sint16)f_609A4(c25_4E737) - 0x80;
            }
            if (b25_FD32_5) {
                f_60882(c25_48D34, v25_E044);
                v25_CA8E = f_2642C(f_609A4(c25_4E5D1), v25_E017);
                if (!b25_FD3A_6 && v25_CA8E == 0x80) {
                    b25_FD32_5 = 0;
                    w25_E016 = 0;
                } else {
                    r7 += OFF80(v25_CA8E);
                }
            }
            if (b25_FD36_8 && b25_FD36_9) {
                if (b25_FD34_3)
                    r8 = c25_48387;
                else
                    r8 = c25_48388;
                if (b25_FD34_8 || v25_E047 > c25_483AE || (uint8)r8 > v25_E049) {
                    b25_FD36_9 = 0;
                    b25_FD36_10 = 0;
                    b25_FD36_8 = 0;
                    w25_C8F0 = 0x8000;
                    w25_E428 = 1;
                } else if (b25_FD36_10) {
                    if (v25_F9C2 == 0) {
                        if (b25_FD3A_6) {
                            r8 = (uint16)f_2642C(v25_CA8E, c25_483EF) << 8;
                        } else {
                            f_60882(c25_48D34, v25_E044);
                            r8 = (uint16)f_2642C(f_609A4(c25_4E5D1), c25_483EF) << 8;
                        }
                        if (r8 < (uint16)(w25_C8F0 - c25_48684))
                            r8 = w25_C8F0 - c25_48684;
                        else
                            b25_FD36_10 = 0;
                        w25_C8F0 = r8;
                    }
                } else {
                    if (b25_FD3A_6) {
                        v25_C8F1 = f_2642C(v25_CA8E, c25_483EF);
                    } else {
                        f_60882(c25_48D34, v25_E044);
                        v25_C8F1 = f_2642C(f_609A4(c25_4E5D1), c25_483EF);
                    }
                    v25_C8F0 = 0;
                }
            }
            if (b25_FD44_12) {
                w25_E01A = f_60220(w25_E01A, c25_48686);
                if (v25_E01B <= v25_CD24) {
                    v25_E01B = v25_CD24;
                    v25_E01A = 0;
                }
                r7 += OFF80(v25_E01B);
            }
            break;

        default:
            if (b25_FD2E_3 || b25_FD36_6 || (b25_FD52_6 && !b25_FD52_3)) {
                if (!b25_FD52_6) {
                    if (b25_FD58_1) {
                        f_60916(c25_4946E, w25_C184);
                        f_6095A(c25_49498, w25_F976);
                        v25_CD1A = f_60580(f_60A0C(c25_4E830), f_60A0C(c25_4E994), sb25_CAE8);
                    } else {
                        f_60916(c25_493F2, w25_C184);
                        f_6095A(c25_49414, w25_F976);
                        v25_CD1A = f_60A0C(c25_4EAD4);
                    }
                }
                r7 = v25_CD1A + OFF80(v25_CD1B);
                if (r7 >= 0x8000)
                    v25_CB1E = 0;
                else if (r7 > 0x00FF)
                    v25_CB1E = 0xFF;
                else
                    v25_CB1E = (uint8)r7;

                if (b25_FD2E_3) {
                    if (b25_FD52_1 && !b25_FD46_7)
                        _bfld(w25_FD52, 0x0003, 0x0000);
                    if (!b25_FD46_9 && !b25_FD46_10) {
                        if (b25_FD46_6 && !b25_FD52_1) {
                            f_60B40(c25_48D1D, v25_E044);
                            f_60B66(c25_48EDE, v25_F977);
                            r8 = f_2642C(f_60BF6(c25_4F1D9), v25_CD12);
                            f_60B40(c25_48EE3, v25_E044);
                            f_60B66(c25_48EE8, v25_E049);
                            if (!b25_FD30_13 || !b25_FD46_7 || (uint8)r8 <= f_60BF6(c25_4F1E9)) {
                                b25_FD52_4 = 1;
                                if ((uint8)r8 < v25_CD1F) {
                                    v25_CD1F = (uint8)r8;
                                    f_60B40(c25_48D1D, v25_E044);
                                    v25_CD1E = f_60C2C(c25_4F201);
                                    _bfld(w25_FD52, 0x0003, 0x0000);
                                }
                            }
                        }
                        if (b25_FD52_4) {
                            if (v25_CD1E == 0) {
                                v25_CD1F = 0x80;
                                b25_FD52_4 = 0;
                                _bfld(w25_FD52, 0x0003, 0x0001);
                            } else {
                                if ((sint16)v25_CD1E >= (1 << v25_F9D4))
                                    v25_CD1E -= (uint8)(1 << v25_F9D4);
                                else
                                    v25_CD1E = 0;
                                r7 += OFF80(v25_CD1F);
                            }
                        }
                    } else {
                        b25_FD52_4 = 0;
                        b25_FD52_0 = 0;
                    }
                    if (v25_E044 <= c25_482AD && v25_E049 >= c25_48394) {
                        f_60882(c25_48D4B, (uint8)(v25_C689 + 0x80));
                        r7 += (sint16)f_609A4(c25_4E61F) - 0x80;
                        f_60882(c25_48D4B, (uint8)(v25_C8E9 + 0x80));
                        r7 += (sint16)f_609A4(c25_4E615) - 0x80;
                    }
                }
            } else {
                f_60916(c25_491CE, w25_C184);
                f_608CA(c25_48D8B, v25_E049);
                if (b25_FD52_5) {
                    if (!b25_FD34_13)
                        v25_CD1A = f_60A0C(c25_4EBC0);
                    else
                        v25_CD1A = f_60A0C(c25_4EBD8);
                } else {
                    v25_CD1A = f_60A0C(c25_4EBA8);
                }
                r7 = v25_CD1A;
                v25_CB1E = v25_CD1A;
            }
            if (b25_FD32_5) {
                f_60882(c25_48D22, v25_E044);
                f_608CA(c25_48D2B, v25_C177);
                if (b25_FD34_3)
                    r8 = f_60A0C(c25_4E551);
                else
                    r8 = f_60A0C(c25_4E591);
                v25_CA8E = f_2642C(r8, v25_E015);
                if (!b25_FD3A_6 && (b25_FD46_1 || v25_CA8E == 0x80)) {
                    b25_FD32_5 = 0;
                    w25_E014 = 0;
                    v25_CA8E = 0x80;
                } else if (!b25_FD46_1) {
                    r7 += OFF80(v25_CA8E);
                }
            }
            if (v25_E047 > c25_483AE) {
                w25_C8FC = 0;
                b25_FD36_9 = 0;
                b25_FD36_10 = 0;
                b25_FD36_8 = 0;
                w25_C8F0 = 0x8000;
                w25_E428 = 0;
            }
            break;
        }

        if (b25_FD38_3) {
            if (b25_FD34_8 || b25_FD2E_5)
                b25_FD36_5 = 0;
            f_60882(c25_48D39, v25_E044);
            f_608CA(c25_48D42, v25_C1F1);
            v25_CA8F = f_2642C(f_60A0C(c25_4E5D5), v25_E019);
            if (!b25_FD36_5 && v25_CA8F == 0x80) {
                w25_E018 = 0;
                b25_FD38_3 = 0;
            } else {
                r7 += OFF80(v25_CA8F);
            }
        }

        if (b25_FD36_12) {
            if (v25_C177 <= c25_4828C) {
                if (b25_FD36_13) {
                    if (v25_E044 > c25_482A9) {
                        w25_C8FE = c25_485CE;
                        b25_FD36_13 = 0;
                        b25_FD36_14 = 0;
                        w25_E42A = 0;
                    } else if (b25_FD36_14) {
                        if (v25_F9C2 == 0) {
                            f_60882(c25_48D34, v25_E044);
                            r8 = (uint16)f_2642C(f_609A4(c25_4E5D1), c25_483EF) << 8;
                            if (r8 < (uint16)(w25_C8F2 - c25_48688))
                                r8 = w25_C8F2 - c25_48688;
                            else
                                b25_FD36_14 = 0;
                            w25_C8F2 = r8;
                        }
                    } else {
                        f_60882(c25_48D34, v25_E044);
                        v25_C8F3 = f_2642C(f_609A4(c25_4E5D1), c25_483EF);
                        v25_C8F2 = 0;
                    }
                }
                r7 += OFF80(v25_C8F3);
            } else {
                w25_C8FE = c25_485CE;
                b25_FD36_13 = 0;
                b25_FD36_14 = 0;
                w25_E42A = 0;
                b25_FD36_12 = 0;
                w25_C8F2 = 0x8000;
            }
        }

        if (b25_FD36_8) {
            r7 += OFF80(v25_C8F1);
            r8 = (uint16)v25_C8F1 + OFF80(v25_C8F3);
            if (r8 >= 0x8000)
                v25_CA90 = 0;
            else if (r8 > 0x00FF)
                v25_CA90 = 0xFF;
            else
                v25_CA90 = (uint8)r8;
        } else {
            v25_CA90 = v25_C8F3;
        }

        if (w25_E01A < 0x8000 && !b25_FD44_12) {
            w25_E01A = f_601AE(w25_E01A, c25_48686 << v25_F9D4);
            if (w25_E01A > 0x8000)
                w25_E01A = 0x8000;
            r7 += OFF80(v25_E01B);
        }

        if (b25_FD2E_4 || b25_FD2E_5) {
            if (w25_C8EE > 0 && !b25_FD36_0)
                w25_C8EE = f_60220(w25_C8EE, w25_F8F8[v25_F9C2] >> (uint8)(5 - v25_F9D4));
            if (!b25_FD52_6 || b25_FD52_3) {
                if (!b25_FD36_6) {
                    r9 = f_6034A(w25_F8F8[v25_F9C2] >> (uint8)(5 - v25_F9D4), w25_C8EE);
                    r8 = (uint16)v25_CD1A << 8;
                    if (r8 < w25_C900 && w25_C8EE > 0) {
                        w25_C900 = f_60220(w25_C900, f_60578(w25_C900 - r8, r9));
                        r7 = v25_C901;
                        if (r7 <= v25_CD1A)
                            r7 = v25_CD1A;
                        w25_C8F4 = 0x8000 - f_60578(0x8000 - w25_C8F4, 0xFFFF - r9);
                    } else if (b25_FD52_7) {
                        w25_C900 = f_601AE(w25_C900, f_60578(r8 - w25_C900, r9));
                        r7 = v25_C901;
                        if (r7 >= v25_CD1A) {
                            r7 = v25_CD1A;
                            b25_FD52_7 = 0;
                        }
                        w25_C8F4 = 0x8000 - f_60578(0x8000 - w25_C8F4, 0xFFFF - r9);
                    } else if (b25_FD52_9) {
                        f_60882(c25_48CFA, (uint8)(v25_E045 + 0x80));
                        r9 = f_609D8(c25_4C9FC);
                        w25_C900 = f_601AE(w25_C900, r9);
                        r7 = v25_C901;
                        if (r7 >= v25_CD1A) {
                            r7 = v25_CD1A;
                            b25_FD52_9 = 0;
                        }
                        w25_C8F4 = 0x8000 - f_60220(0x8000 - w25_C8F4, f_60362(r9, 0x80 - v25_C8F5, f_6024A(v25_CD1A, r7 - 0x3F)));
                    } else {
                        r7 = v25_CD1A;
                        if (!b25_FD30_10)
                            w25_C8F4 = 0x8000;
                    }
                    if (b25_FD52_5 && v25_E01F <= v25_CD1A && w25_C8EE == 0)
                        b25_FD52_2 = 1;
                } else {
                    r8 = v25_CA8E + OFF80(v25_CA8F);
                    r8 += OFF80(v25_CA90);
                    if (r8 >= 0x8000) {
                        w25_C8F4 = 0;
                    } else if (r8 > 0x0080) {
                        w25_C8F4 = 0x8000;
                    } else {
                        v25_C8F5 = (uint8)r8;
                        v25_C8F4 = 0;
                    }
                }
            } else {
                w25_C900 = f_60220(w25_C900, w25_C904 << v25_F9D4);
                if (w25_C900 <= w25_C902) {
                    w25_C900 = w25_C902;
                    if (!b25_FD12_14)
                        b25_FD52_3 = 1;
                    b25_FD52_2 = b25_FD52_5;
                }
                r7 = v25_C901;
                w25_C8F4 = 0x8000 - f_60220(0x8000 - w25_C8F4, w25_C906);
            }
        } else {
            r8 = v25_CA8E + OFF80(v25_CA8F);
            r8 += OFF80(v25_CA90);
            if (r8 >= 0x8000)
                r8 = 0;
            else if (r8 > 0x0080)
                r8 = 0x8000;
            else
                r8 <<= 8;
            if (b25_FD52_10) {
                if (!b25_FD2E_2 || b25_FD42_1) {
                    b25_FD52_10 = 0;
                    w25_C8F4 = r8;
                } else {
                    f_60882(c25_48CFA, (uint8)(v25_E045 + 0x80));
                    w25_C8F4 = f_60220(w25_C8F4, f_609D8(c25_4C9FC));
                    if (r8 >= w25_C8F4) {
                        b25_FD52_10 = 0;
                        w25_C8F4 = r8;
                    }
                }
            } else {
                w25_C8F4 = r8;
            }
        }

        b25_FD38_4 = b25_FD36_8 | b25_FD36_12;
        if (r7 >= 0x8000)
            r7 = 0;
        else if (r7 > 0x00FF)
            r7 = 0x00FF;
        v25_CD16 = (uint8)r7;
    }

    b25_FD62_2 = 1;
    r7 = (uint16)v25_CD16 << 8;
    if (b25_FD52_0) {
        f_60882(c25_48D1D, v25_E044);
        r9 = f_609D8(c25_4CA04);
        w25_E012 = f_601AE(w25_E012, r9);
        if (r7 < w25_E012)
            w25_E012 = r7;
    } else {
        w25_E012 = r7;
    }

    if (b25_FD2E_1 || b25_FD52_6 || b25_FD52_2 || w25_C8EE > 0 ||
        b25_FD52_15 || b25_FD42_1 || b25_FD54_15 || b25_FD52_9) {
        r8 = r7;
        _bfld(w25_FD52, 0x0003, 0x0000);
        b25_FD32_11 = 0;
        b25_FD08_13 = 0;
    } else if ((uint8)b25_FD08_13 == 1 && w25_E01E <= w25_E012) {
        f_60B40(c25_48EC4, v25_E044);
        r8 = f_601AE(w25_E01E, (uint16)f_60C2C(c25_4F1C5) << 8);
        if (r8 > w25_E012)
            r8 = w25_E012;
        if (r8 >= r7) {
            r8 = r7;
            b25_FD08_13 = 0;
        }
    } else if (b25_FD52_0) {
        if (w25_E01E < w25_E012)
            r8 = f_601AE(w25_E01E, r9);
        else
            r8 = w25_E012;
        if (r8 >= r7) {
            r8 = r7;
            _bfld(w25_FD52, 0x0003, 0x0000);
        }
        b25_FD08_13 = 0;
    } else if (b25_FD46_6 && r7 <= w25_E01E) {
        r8 = r7;
    } else if ((w25_FD54 & 0x003F) != 0 && r7 <= w25_E01E) {
        r8 = r7;
    } else if (b25_FD36_2 && b25_FD32_11) {
        r8 = (uint16)v25_CD13 << 8;
        _bfld(w25_FD52, 0x0003, 0x0000);
        b25_FD08_13 = 0;
    } else if (b25_FD32_11) {
        if (r7 < w25_E01E) {
            r8 = f_60220(w25_E01E, c25_4867A);
            if (r8 <= r7) {
                r8 = r7;
                b25_FD32_11 = 0;
            }
        } else {
            r8 = f_601AE(w25_E01E, c25_4867A);
            if (r8 >= r7) {
                r8 = r7;
                b25_FD32_11 = 0;
            }
        }
        b25_FD08_13 = 0;
    } else if (b25_FD30_13) {
        r8 = r7;
        b25_FD08_13 = 0;
    } else if (b25_FD52_1) {
        if (b25_FD2E_3) {
            f_60B40(c25_48ECD, v25_E044);
            r8 = f_601AE(w25_E01E, f_60BEA(c25_4CBF0));
        } else {
            f_60882(c25_48CFA, (uint8)(v25_E045 + 0x80));
            r8 = f_601AE(w25_E01E, f_609D8(c25_4C9FC));
        }
        if (r8 > r7) {
            r8 = r7;
            _bfld(w25_FD52, 0x0003, 0x0000);
            b25_FD52_10 = b25_FD2E_2;
        }
        b25_FD08_13 = 0;
    } else {
        if (v25_C177 >= c25_483F1)
            r8 = c25_4867E;
        else if (w25_C184 >= c25_4868C)
            r8 = c25_4867C;
        else
            r8 = c25_4867A;
        if (r7 > w25_E01E) {
            r8 = f_601AE(w25_E01E, r8);
            if (r8 > r7)
                r8 = r7;
        } else {
            r8 = f_60220(w25_E01E, r8);
            if (r8 < r7)
                r8 = r7;
        }
    }

    if (!b25_FD32_11) {
        if (b25_FD30_13 && b25_FD46_7) {
            f_60B40(c25_48EE3, v25_E044);
            f_60B66(c25_48EE8, v25_E049);
            r9 = (uint16)f_60188(v25_CD1A, (sint8)(f_60BF6(c25_4F1E9) - 0x80)) << 8;
            b25_FD52_1 = 1;
            if (r9 < r8)
                r8 = r9;
        }
        if (b25_FD08_11 && !b25_FD46_9 && !b25_FD46_10) {
            r9 = (uint16)f_60188(v25_CD1A, sb25_F9EF) << 8;
            if (r9 < r8)
                r8 = r9;
        }
    }

    w25_E01E = r8;
    v25_CD17 = f_601F8(v25_E01F, (uint8)(0x80 - v25_CD20));
    if (b25_FD78_1 && w25_E01C < 0x8000) {
        w25_E020 = f_60220(w25_E01E, 0x8000 - w25_E01C);
        w25_E01C = w25_E01C + c25_4868A;
        if (w25_E01C > 0x8000)
            w25_E01C = 0x8000;
    } else {
        w25_E020 = w25_E01E;
    }
    f_2ED48();
}
#endif /* SW_GEN >= 0x0110AB */
