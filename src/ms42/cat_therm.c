/*
 * cat_therm.c - MS42 per-bank catalyst thermal / readiness state machine (f_70E60)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

extern uint8  v_C198, v_C199, v_C1AA, v_C1AB;
extern uint8  v_C42E, v_CE89, v_FA45;
extern sint8  v_C457, v_C458;
extern uint16 w_E1E2, w_E1E4, w_E1E6;
extern uint16 w_E1EC, w_E1EE, w_E1F0;
extern uint16 w_E39C, w_E486;
extern uint16 w_FD4A;

extern const uint8 c_482AE, c_4833D;
extern const uint8 c_48A87[], c_48A92[];
extern const uint8 c_4D4E1[];

extern bit b_FD0A_0, b_FD0A_1, b_FD0A_2;
extern bit b_FD0A_4, b_FD0A_5, b_FD0A_6;
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_5;
extern bit b_FD40_6, b_FD40_9;
extern bit b_FD4A_9, b_FD4A_10, b_FD4A_11, b_FD4A_12;

extern bit b_FD0A_3;
#if SW_GEN >= 0x0110C6
extern volatile uint8 v_E1E8, v_E1F2;
extern const uint8 c_48D74[], c_4DEF3[];
extern bit b_FD0A_7;
extern uint8 f_609A4(const uint8 *tbl);
#define CAT_RDY_B2 b_FD0A_7
#else
extern const uint8 c_48377;
#define CAT_RDY_B2 b_FD0A_3
#endif

extern uint8 f_601F8(uint8 a, uint8 b);
extern void  f_60882(const uint8 *tbl, uint8 x);
extern void  f_608CA(const uint8 *tbl, uint8 y);
extern uint8 f_60A0C(const uint8 *map);

#define RESET_B1() do { \
    if (b_FD40_6) v_C1AA = 0; \
    w_E1E4 = 0; w_E1E2 = 0; w_E1E6 = 0; \
    v_C198 = 0; w_E39C = 0; \
    b_FD0A_0 = 0; b_FD0A_1 = 0; b_FD0A_2 = 0; b_FD40_6 = 0; \
    w_FD4A &= 0xF5FF; \
} while (0)

#define RESET_B2() do { \
    if (b_FD40_9) v_C1AB = 0; \
    w_E1EE = 0; w_E1EC = 0; w_E1F0 = 0; \
    v_C199 = 0; w_E486 = 0; \
    b_FD0A_4 = 0; b_FD0A_5 = 0; b_FD0A_6 = 0; b_FD40_9 = 0; \
    w_FD4A &= 0xEBFF; \
} while (0)

void f_70E60(void) /* 0110C6: 0x70E60 */
{
    if (!b_FD40_6 && v_C1AA < 0xFF)
        v_C1AA++;
    if (!b_FD40_9 && v_C1AB < 0xFF)
        v_C1AB++;

    if (!b_FD3C_5 && !b_FD3C_0 && !b_FD3C_1) {
#if SW_GEN >= 0x0110C6
        f_60882(c_48D74, (uint8)v_C457);
        v_E1E8 = f_609A4(c_4DEF3);
        if (v_CE89 > v_E1E8)
            b_FD0A_3 = 1;
        else
            b_FD0A_3 = 0;

        f_60882(c_48D74, (uint8)v_C458);
        v_E1F2 = f_609A4(c_4DEF3);
        if (v_CE89 > v_E1F2)
            b_FD0A_7 = 1;
        else
            b_FD0A_7 = 0;
#else
        if (v_CE89 > c_48377)
            b_FD0A_3 = 1;
        else
            b_FD0A_3 = 0;
#endif

        f_60882(c_48A87, v_C42E);
        f_608CA(c_48A92, (uint8)v_C457);

        if (b_FD40_6) {
            if (!b_FD4A_9 && (!b_FD0A_3 || f_601F8(f_60A0C(c_4D4E1), c_482AE) > v_FA45)) {
                b_FD4A_9 = 1;
                b_FD4A_11 = 0;
                b_FD0A_0 = 0;
                b_FD0A_1 = 0;
                v_C198 = 0;
                w_E1E4 = 0;
                w_E1E2 = 0;
                w_E1E6 = 0;
            }
            if (!b_FD4A_9 && !b_FD0A_0) {
                if (v_C198 >= c_4833D) {
                    b_FD0A_0 = 1;
                    b_FD0A_1 = 1;
                } else {
                    v_C198++;
                }
            }
        } else if (b_FD0A_2) {
            if (f_601F8(f_60A0C(c_4D4E1), c_482AE) > v_FA45 || !b_FD0A_3) {
                RESET_B1();
            }
        } else {
            if (f_60A0C(c_4D4E1) <= v_FA45 && b_FD0A_3) {
                b_FD4A_9 = 0;
                b_FD4A_11 = 1;
                w_E39C = 0;
                v_C198 = 0;
                b_FD0A_0 = 0;
                b_FD0A_2 = 1;
            }
        }

        f_608CA(c_48A92, (uint8)v_C458);

        if (b_FD40_9) {
            if (!b_FD4A_10 && (!CAT_RDY_B2 || f_601F8(f_60A0C(c_4D4E1), c_482AE) > v_FA45)) {
                b_FD4A_10 = 1;
                b_FD4A_12 = 0;
                b_FD0A_4 = 0;
                b_FD0A_5 = 0;
                v_C199 = 0;
                w_E1EE = 0;
                w_E1EC = 0;
                w_E1F0 = 0;
            }
            if (!b_FD4A_10 && !b_FD0A_4) {
                if (v_C199 >= c_4833D) {
                    b_FD0A_4 = 1;
                    b_FD0A_5 = 1;
                } else {
                    v_C199++;
                }
            }
        } else if (b_FD0A_6) {
            if (f_601F8(f_60A0C(c_4D4E1), c_482AE) > v_FA45 || !CAT_RDY_B2) {
                RESET_B2();
            }
        } else {
            if (f_60A0C(c_4D4E1) <= v_FA45 && CAT_RDY_B2) {
                b_FD4A_10 = 0;
                b_FD4A_12 = 1;
                w_E486 = 0;
                v_C199 = 0;
                b_FD0A_4 = 0;
                b_FD0A_6 = 1;
            }
        }
    } else {
        RESET_B1();
        RESET_B2();
    }
}


extern const uint8  c_483A2, c_483A3, c_483A4;
extern const uint8  c_48BF9[], c_48DD7[], c_48DDC[], c_48E07[];
extern const uint16 c_4AFB0[];
extern const uint8  c_4E13D[], c_4E1A7[], c_4E1F7[], c_4E247[], c_4E297[];
extern const uint8  c_4E2E7[], c_4E337[], c_4E387[], c_4E3D7[], c_4E427[];
extern const uint8  c_4E477[], c_4E4C7[];

extern uint16 w_E1DE, w_E1E0, w_E1EA;
extern uint8  v_E1E0, v_E1E1, v_E1EA, v_E1EB;

extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_609D8(const uint16 *tbl);
#if SW_GEN < 0x0110C6
extern uint8  f_60BF6(const uint8 *map);
#endif

#define CAT_INTERP(m0, m1, frac, dst) do { \
    prev = f_60A0C(m0); \
    dst = (uint16)((sint16)((sint16)f_60A0C(m1) - (sint16)prev) * (sint16)frac + (prev << 8)) >> 4; \
} while (0)

void f_7099E(void) /* 0110C6: 0x7099E */
{
    uint16 prev;

    if (b_FD0A_2) {
        f_60882(c_48BF9, (uint8)v_C457);
        w_E1E0 = f_609D8(c_4AFB0);
    }
    if (b_FD0A_6) {
        f_60882(c_48BF9, (uint8)v_C458);
        w_E1EA = f_609D8(c_4AFB0);
    }

    if ((b_FD0A_2 && !b_FD4A_9) || (b_FD0A_6 && !b_FD4A_10)) {
        f_60882(c_48A87, v_C42E);
        f_608CA(c_48E07, v_FA45);

        if (b_FD0A_2) {
            switch (v_E1E1) {
            case 1:
                CAT_INTERP(c_4E1A7, c_4E247, v_E1E0, w_E1E2);
                break;
            case 2:
                CAT_INTERP(c_4E247, c_4E2E7, v_E1E0, w_E1E2);
                break;
            case 3:
                CAT_INTERP(c_4E2E7, c_4E387, v_E1E0, w_E1E2);
                break;
            case 4:
                CAT_INTERP(c_4E387, c_4E427, v_E1E0, w_E1E2);
                break;
            case 5:
                w_E1E2 = (uint16)f_60A0C(c_4E427) << 4;
                break;
            default:
                w_E1E2 = 0;
                break;
            }
        }

        if (b_FD0A_6) {
            switch (v_E1EB) {
            case 1:
                CAT_INTERP(c_4E1F7, c_4E297, v_E1EA, w_E1EC);
                break;
            case 2:
                CAT_INTERP(c_4E297, c_4E337, v_E1EA, w_E1EC);
                break;
            case 3:
                CAT_INTERP(c_4E337, c_4E3D7, v_E1EA, w_E1EC);
                break;
            case 4:
                CAT_INTERP(c_4E3D7, c_4E477, v_E1EA, w_E1EC);
                break;
            case 5:
                w_E1EC = (uint16)f_60A0C(c_4E477) << 4;
                break;
            default:
                w_E1EC = 0;
                break;
            }
        }

        if (b_FD0A_0 || b_FD0A_4)
            #if SW_GEN >= 0x0110C6
            w_E1DE = (uint16)f_60A0C(c_4E4C7) << 4;
#else
            w_E1DE = (uint16)f_60BF6(c_4E4C7) << 4;
#endif
        else
            w_E1DE = 0;
    } else {
        w_E1DE = 0;
    }

    if (b_FD0A_2) {
        if (b_FD4A_9) {
            w_E39C = f_60220(w_E39C, (uint16)c_483A2 << 4);
            if (((uint16)c_483A4 << 4) > w_E39C)
                RESET_B1();
        } else {
            if (b_FD4A_11) {
                f_60882(c_48DD7, (uint8)v_C457);
                f_608CA(c_48DDC, v_C1AA);
                w_E1E4 += (uint16)f_60A0C(c_4E13D) << 1;
                if (w_E1E4 > w_E1E2) {
                    w_E1E4 = w_E1E2;
                    b_FD4A_11 = 0;
                }
            } else {
                w_E1E4 = w_E1E2;
            }

            if (b_FD0A_0) {
                if (b_FD0A_1) {
                    w_E1E6 += (uint16)c_483A3 << 4;
                    if (w_E1E6 > w_E1DE) {
                        w_E1E6 = w_E1DE;
                        b_FD0A_1 = 0;
                    }
                } else {
                    w_E1E6 = w_E1DE;
                }
            } else {
                w_E1E6 = 0;
            }

            if ((uint16)(w_E1E4 + w_E1E6) >= ((uint16)c_483A4 << 4)) {
                b_FD40_6 = 1;
                w_E39C = w_E1E4 + w_E1E6;
            } else if (b_FD40_6) {
                RESET_B1();
            }
        }
    }

    if (b_FD0A_6) {
        if (b_FD4A_10) {
            w_E486 = f_60220(w_E486, (uint16)c_483A2 << 4);
            if (((uint16)c_483A4 << 4) > w_E486)
                RESET_B2();
        } else {
            if (b_FD4A_12) {
                f_60882(c_48DD7, (uint8)v_C458);
                f_608CA(c_48DDC, v_C1AB);
                w_E1EE += (uint16)f_60A0C(c_4E13D) << 1;
                if (w_E1EE > w_E1EC) {
                    w_E1EE = w_E1EC;
                    b_FD4A_12 = 0;
                }
            } else {
                w_E1EE = w_E1EC;
            }

            if (b_FD0A_4) {
                if (b_FD0A_5) {
                    w_E1F0 += (uint16)c_483A3 << 4;
                    if (w_E1F0 > w_E1DE) {
                        w_E1F0 = w_E1DE;
                        b_FD0A_5 = 0;
                    }
                } else {
                    w_E1F0 = w_E1DE;
                }
            } else {
                w_E1F0 = 0;
            }

            if ((uint16)(w_E1EE + w_E1F0) >= ((uint16)c_483A4 << 4)) {
                b_FD40_9 = 1;
                w_E486 = w_E1EE + w_E1F0;
            } else if (b_FD40_9) {
                RESET_B2();
            }
        }
    }
}

#else

extern uint8  v_C1AA, v_C1AB;
extern uint8  v_C42E, v_FA45;
extern sint8  v_CA91, v_CA92;
extern uint16 w_E39C, w_E486;
extern uint16 w_FD4A;

extern const uint8 c25_48288, c25_48368;
extern const uint8 c25_488B0[], c25_488B9[], c25_48BF3[], c25_48BF8[], c25_48C23[];
extern const uint8 c25_4D27E[], c25_4DDFC[], c25_4DE66[], c25_4DEA6[], c25_4DEE6[];

extern bit b_FD3C_0, b_FD3C_1, b_FD3C_5;
extern bit b_FD40_6, b_FD40_9;
extern bit b_FD4A_9, b_FD4A_10, b_FD4A_11, b_FD4A_12;

extern uint8  f_60188(uint8 a, sint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern void   f_608CA(const uint8 *tbl, uint8 y);
extern uint8  f_609A4(const uint8 *tbl);
extern uint8  f_60A0C(const uint8 *map);

void f_7099E(void) /* 0110C6: 0x7099E */
{
    uint16 tmp;

    if (b_FD40_6) {
        if (b_FD4A_9) {
            w_E39C = f_60220(w_E39C, (uint16)c25_48368 << 4);
            if (w_E39C == 0) {
                if (b_FD40_6)
                    v_C1AA = 0;
                w_E39C = 0;
                b_FD40_6 = 0;
                w_FD4A &= 0xF5FF;
            }
        } else {
            f_60882(c25_488B0, v_C42E);
            f_608CA(c25_48C23, v_FA45);
            tmp = f_60A0C(c25_4DE66);
            f_60882(c25_488B9, (uint8)v_CA91);
            tmp = (uint16)f_60188((uint8)tmp, (sint8)(f_609A4(c25_4DEE6) + 0x80)) << 4;
            if (tmp > 0x0800)
                tmp = 0x0800;
            if (b_FD4A_11) {
                f_60882(c25_48BF3, (uint8)v_CA91);
                f_608CA(c25_48BF8, v_C1AA);
                w_E39C = f_601AE(w_E39C, (uint16)f_60A0C(c25_4DDFC) << 1);
                if (tmp < w_E39C) {
                    w_E39C = tmp;
                    b_FD4A_11 = 0;
                }
            } else {
                w_E39C = tmp;
            }
        }
    }

    if (b_FD40_9) {
        if (b_FD4A_10) {
            w_E486 = f_60220(w_E486, (uint16)c25_48368 << 4);
            if (w_E486 == 0) {
                if (b_FD40_9)
                    v_C1AB = 0;
                w_E486 = 0;
                b_FD40_9 = 0;
                w_FD4A &= 0xEBFF;
            }
        } else {
            f_60882(c25_488B0, v_C42E);
            f_608CA(c25_48C23, v_FA45);
            tmp = f_60A0C(c25_4DEA6);
            f_60882(c25_488B9, (uint8)v_CA92);
            tmp = (uint16)f_60188((uint8)tmp, (sint8)(f_609A4(c25_4DEE6) + 0x80)) << 4;
            if (tmp > 0x0800)
                tmp = 0x0800;
            if (b_FD4A_12) {
                f_60882(c25_48BF3, (uint8)v_CA92);
                f_608CA(c25_48BF8, v_C1AB);
                w_E486 = f_601AE(w_E486, (uint16)f_60A0C(c25_4DDFC) << 1);
                if (tmp < w_E486) {
                    w_E486 = tmp;
                    b_FD4A_12 = 0;
                }
            } else {
                w_E486 = tmp;
            }
        }
    }
}

void f_70E60(void) /* 0110C6: 0x70E60 */
{
    if (!b_FD3C_5 && !b_FD3C_0 && !b_FD3C_1) {
        f_60882(c25_488B0, v_C42E);
        f_608CA(c25_488B9, (uint8)v_CA91);
        if (b_FD40_6) {
            if (!b_FD4A_9 && f_601F8(f_60A0C(c25_4D27E), c25_48288) > v_FA45) {
                b_FD4A_9 = 1;
                b_FD4A_11 = 0;
            }
        } else {
            if (v_C1AA < 0xFF)
                v_C1AA++;
            if (f_60A0C(c25_4D27E) <= v_FA45) {
                b_FD40_6 = 1;
                b_FD4A_9 = 0;
                b_FD4A_11 = 1;
                w_E39C = 0;
            }
        }

        f_608CA(c25_488B9, (uint8)v_CA92);
        if (b_FD40_9) {
            if (!b_FD4A_10 && f_601F8(f_60A0C(c25_4D27E), c25_48288) > v_FA45) {
                b_FD4A_10 = 1;
                b_FD4A_12 = 0;
            }
        } else {
            if (v_C1AB < 0xFF)
                v_C1AB++;
            if (f_60A0C(c25_4D27E) <= v_FA45) {
                b_FD40_9 = 1;
                b_FD4A_10 = 0;
                b_FD4A_12 = 1;
                w_E486 = 0;
            }
        }
    } else {
        if (!b_FD40_6 && v_C1AA < 0xFF)
            v_C1AA++;
        if (b_FD40_6)
            v_C1AA = 0;
        w_E39C = 0;
        b_FD40_6 = 0;
        w_FD4A &= 0xF5FF;

        if (!b_FD40_9 && v_C1AB < 0xFF)
            v_C1AB++;
        if (b_FD40_9)
            v_C1AB = 0;
        w_E486 = 0;
        b_FD40_9 = 0;
        w_FD4A &= 0xEBFF;
    }
}

#endif
