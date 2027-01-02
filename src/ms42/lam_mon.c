/* lam_mon.c - MS42 lambda sensor monitor and trim enable state machine (f_30986). */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

struct lam_mon_bank {
    uint16 w0;
    uint16 w2;
    uint16 w4;
    uint8 pad06[0x25 - 0x06];
    uint8 b25;
    uint8 pad26;
    uint8 b27;
    uint16 w28;
    uint8 pad2A[0x70 - 0x2A];
    uint16 w70;
    uint8 pad72[0x78 - 0x72];
    uint16 w78;
    sint32 l7A;
#if SW_GEN >= 0x0110AB
    sint16 w7E;
    uint8 pad80[0x84 - 0x80];
    uint16 w84;
    uint16 w86;
    uint8 pad88[0xA0 - 0x88];
    uint16 wA0;
    uint8 padA2[0xB6 - 0xA2];
    uint8 bB6;
    uint8 padB7[0xBD - 0xB7];
    uint8 bBD;
    uint8 padBE[0xD1 - 0xBE];
    uint8 bD1;
    uint8 padD2[0xDA - 0xD2];
    uint8 bDA;
    uint8 padDB[0xEA - 0xDB];
#else
    sint32 l7E;
    uint8 pad82[0x84 - 0x82];
    uint16 w84;
    uint16 w86;
    uint8 pad88[0x9C - 0x88];
    uint16 wA0;
    uint8 pad9E[0xAB - 0x9E];
    uint8 bB6;
    uint8 padAC[0xB2 - 0xAC];
    uint8 bBD;
    uint8 padB3[0xC5 - 0xB3];
    uint8 bD1;
    uint8 padC6[0xCB - 0xC6];
    uint8 bDA;
    uint8 padCC[0xD2 - 0xCC];
#endif
};

extern void f_327C2(struct lam_mon_bank *p);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern void f_60882(uint16 tab, uint8 x);
extern uint16 f_609D8(uint16 map);
extern void f_60B90(uint16 tab, uint16 x);
extern uint8 f_60BDE(uint16 map);
#if SW_GEN < 0x0110AB
extern uint8 f_60C2C(uint16 map);
#endif
extern void fmon_report(struct fmon *rec, uint16 cfg);
extern uint8 fmon_fault_type;

extern bit b_FD06_12, b_FD0A_8, b_FD0A_10, b_FD14_12;
extern bit b_FD22_6, b_FD22_7, b_FD26_0;
extern bit b_FD36_1, b_FD36_3, b_FD36_4, b_FD36_5, b_FD36_6, b_FD36_8, b_FD36_14;
extern bit b_FD38_4, b_FD38_5, b_FD38_8, b_FD38_9;
extern bit b_FD42_3, b_FD4C_2, b_FD4C_9;
extern bit b_FD82_6;
extern bit b_FD84_1, b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_5, b_FD86_6, b_FD86_7, b_FD86_8, b_FD86_9;
extern bit b_FD86_10, b_FD86_11, b_FD86_13, b_FD86_14, b_FD86_15;
extern bit b_FD88_0, b_FD88_1, b_FD88_6, b_FD88_7, b_FD88_8, b_FD88_9, b_FD88_10, b_FD88_13;
extern bit b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10, b_FD8E_13, b_FD8E_14, b_FD8E_15;
extern bit b_FD92_12, b_FD92_13, b_FD92_14, b_FD92_15;
extern bit b_FD94_0, b_FD94_1, b_FD94_2, b_FD94_4, b_FD94_9, b_FD94_10, b_FD94_11, b_FD94_12, b_FD94_13, b_FD94_14, b_FD94_15;
extern bit b_FD96_0;

extern uint16 w_FD36, w_FD38;
extern uint8 v_C42E, v_C7EC, v_C84C;
extern uint8 v_E223, v_E277;
extern struct lam_mon_bank v_E33A[2];
extern uint16 w_E33E, w_E428;
extern uint16 w_E510;
extern uint8 v_E516;
extern volatile uint16 w_FA44;
extern uint16 w_FA48;
extern uint8 v_FAB5;

extern const uint8 c_48248, c_48249, c_48257, c_48258, c_48262, c_4829A, c_4840E;
extern const uint16 c_484CC, c_484D0, c_48604, c_48606, c_48614, c_48616, c_4861E, c_48626, c_48628;
extern const uint8 c_48A6B[], c_4979C[], c_4A064[], c_4A070[], c_4F7D8[];
#if SW_GEN >= 0x0110C6
extern const uint8 fl_52288[], fl_52298[];
#define LAM_MON_FLT_B1 15
#define LAM_MON_FLT_B2 16
#define LAM_MON_CFG_B1 fl_52288
#define LAM_MON_CFG_B2 fl_52298
#else
extern const uint8 fl_52278[], fl_52288[];
#define LAM_MON_FLT_B1 14
#define LAM_MON_FLT_B2 15
#define LAM_MON_CFG_B1 fl_52278
#define LAM_MON_CFG_B2 fl_52288
#endif

void f_30986(void) /* 0110C6: 0x30986 */
{
    uint8 bank;
    struct lam_mon_bank *p;

    if (!b_FD42_3)
        return;

    if (!b_FD06_12 && !b_FD84_1 && !b_FD88_13 &&
        !b_FD8E_5 && !b_FD8E_6 && !b_FD8E_7 && !b_FD8E_8 &&
        !b_FD8E_9 && !b_FD8E_10 && !b_FD8E_15 &&
        !b_FD94_4 && !b_FD94_2 && !b_FD94_1 && !b_FD94_0 &&
        !b_FD92_15 && !b_FD92_14 && !b_FD92_13 && !b_FD92_12 &&
        v_E277 > c_48262) {
        w_E33E |= 0x0100;
        w_E428 |= 0x0100;
    } else {
        w_E33E &= ~0x0100U;
        w_E428 &= ~0x0100U;
#if SW_GEN >= 0x0110AB
        w_E33E &= ~0x0200U;
        w_E428 &= ~0x0200U;
#endif
    }

    if (v_C42E <= c_48257 && v_C42E >= c_48258 &&
        w_FA44 <= c_48626 && w_FA44 >= c_48628)
        b_FD0A_10 = 1;
    else
        b_FD0A_10 = 0;

    if (((w_E33E | w_E428) & 0x0100) == 0x0100) {
        f_60B90((uint16)c_4979C, w_FA48);
#if SW_GEN >= 0x0110AB
        v_E223 = f_60BDE((uint16)c_4F7D8);
#else
        v_E223 = f_60C2C((uint16)c_4F7D8);
#endif
    }

    for (bank = 1, b_FD0A_8 = 0; bank <= v_E516; bank++, b_FD0A_8 = 1) {
        if (b_FD0A_8) {
            p = v_E33A + 1;
            w_FD36 = p->w2;
            w_FD38 = p->w4;
        } else {
            p = v_E33A;
            w_FD36 = p->w2;
            w_FD38 = p->w4;
        }

        if (b_FD36_3 && b_FD36_5 && !b_FD14_12 &&
            (uint8)(p->bD1 - p->bBD) >= c_4829A) {
            if (c_4840E > f_60220(p->b25, p->b27)) {
                fmon_fault_type = 1;
                if (b_FD0A_8) {
                    FLT_REPORT(LAM_MON_FLT_B2, (uint16)LAM_MON_CFG_B2, b_FD86_0);
                } else if (b_FD26_0) {
                    fmon_report(FMON_REC(LAM_MON_FLT_B1), (uint16)LAM_MON_CFG_B1);
                    b_FD84_15 = b_FD82_6;
                    if (FMON(LAM_MON_FLT_B1).st & FMON_ST_TESTED)
                        FLT_CLR(fault_bits_1, LAM_MON_FLT_B1);
                } else {
                    goto clr_fault_and_rst;
                }
                goto do_rst;
            } else {
                p->bBD = p->bD1 - c_4829A;
                if (b_FD0A_8) {
                    FLT_REPORT(LAM_MON_FLT_B2, (uint16)LAM_MON_CFG_B2, b_FD86_0);
                } else {
                    FLT_REPORT(LAM_MON_FLT_B1, (uint16)LAM_MON_CFG_B1, b_FD84_15);
                }
                goto after_rst;
            }
clr_fault_and_rst:
            fmon_fault_type = 0;
do_rst:
            f_327C2(p);
            b_FD36_5 = 0;
            b_FD36_4 = 1;
            p->bBD = p->bD1;
after_rst: ;
        }

#if SW_GEN >= 0x0110AB
        if (!b_FD0A_8 && b_FD38_8) {
                if (b_FD86_14 || b_FD86_15 || b_FD94_9 || b_FD94_13 ||
                    b_FD94_11 || b_FD94_15 || (uint8)b_FD22_6 == 1) {
                    p->w78 = *(sint32 *)&p->l7A = p->w7E = 0;
                    b_FD38_8 = 0;
                    b_FD38_9 = 0;
                }
                if (b_FD86_4 ||
#if SW_GEN < 0x0110C6
                    b_FD86_5 ||
#endif
                    b_FD86_9 || b_FD84_10 || b_FD84_11 ||
                    b_FD84_12 ||
#if SW_GEN < 0x0110C6
                    b_FD84_15 ||
#endif
                    b_FD84_13 || b_FD8E_13 || b_FD86_8 ||
                    b_FD88_1 || b_FD88_0 || b_FD86_13 || !b_FD36_6 ||
                    p->wA0 >= c_48604 || (v_C7EC & 0x10) != 0) {
                    b_FD38_8 = 0;
                    b_FD38_9 = 0;
                }
        } else if (b_FD38_8) {
                if (b_FD88_7 || b_FD88_8 || b_FD94_10 || b_FD94_14 ||
                    b_FD94_12 || b_FD96_0 || (uint8)b_FD22_7 == 1) {
                    p->w78 = *(sint32 *)&p->l7A = p->w7E = 0;
                    b_FD38_8 = 0;
                    b_FD38_9 = 0;
                }
                if (b_FD86_6 ||
#if SW_GEN < 0x0110C6
                    b_FD86_7 ||
#endif
                    b_FD86_11 || b_FD86_1 || b_FD86_2 ||
                    b_FD86_3 ||
#if SW_GEN < 0x0110C6
                    b_FD86_0 ||
#endif
                    b_FD84_14 || b_FD8E_14 || b_FD86_10 ||
                    b_FD88_10 || b_FD88_9 || b_FD88_6 || !b_FD36_6 ||
                    p->wA0 >= c_48604 || (v_C84C & 0x10) != 0) {
                    b_FD38_8 = 0;
                    b_FD38_9 = 0;
                }
        }

        if (b_FD36_3 && !b_FD38_4 && !b_FD36_1)
            p->w84 = f_601AE(p->w84, w_FA48 >> 2);
        else
            p->w84 = 0;

        if (b_FD38_8) {
            if (b_FD36_3 && !b_FD36_1 && !b_FD36_14 && !b_FD38_4) {
                f_60882((uint16)c_48A6B, v_C42E);
                if (f_609D8((uint16)c_4A064) > w_FA44 &&
                    f_609D8((uint16)c_4A070) < w_FA44 &&
                    w_E510 > c_48606) {
                    if (b_FD4C_2 && b_FD4C_9 && (p->w28 & 0x1000) == 0x1000) {
                        if (p->w86 > c_4861E) {
                            if (c_484CC > c_484D0) {
                                if (p->w70 > c_484CC)
                                    b_FD38_9 = 0;
                                else if (p->w70 <= c_484D0)
                                    b_FD38_9 = 1;
                            } else {
                                b_FD38_9 = 1;
                            }
                            p->w70 = f_601AE(p->w70, v_FAB5);
                            if (p->w70 > 0) {
                                if (++p->bB6 > c_48248) {
                                    p->bB6 = 0;
                                    p->w70 = f_60220(p->w70, c_48249);
                                }
                            }
                        } else {
                            b_FD38_9 = 0;
                        }
                    } else {
                        b_FD38_9 = 0;
                        p->w86 = p->w70 = 0;
                    }
                } else {
                    b_FD38_9 = 0;
                    p->w70 = 0;
                }
                if (b_FD38_5) {
                    if (p->w84 > c_48616) {
                        b_FD38_5 = 0;
                        p->w84 = 0xFFFF;
                    } else {
                        b_FD38_9 = 0;
                    }
                } else {
                    if (p->w84 > c_48614) {
                        b_FD38_8 = 1;
                    } else {
                        b_FD38_8 = 0;
                        b_FD38_9 = 0;
                    }
                }
            } else {
                b_FD38_8 = 0;
                b_FD38_9 = 0;
            }
        }
#else
        if (!b_FD0A_8 && b_FD38_8) {
            if (b_FD86_14 || b_FD86_15 || b_FD88_0) {
                p->w78 = *(sint32 *)&p->l7A = *(sint32 *)&p->l7E = 0;
                b_FD38_8 = 0;
            }
            if (b_FD86_4 || b_FD86_5 || b_FD86_9 || b_FD84_10 || b_FD84_11 ||
                b_FD84_12 || b_FD84_15 || b_FD84_13 || b_FD8E_13 || b_FD86_8 ||
                b_FD88_1 || b_FD94_9 || b_FD86_13 || !b_FD36_6 ||
                p->wA0 >= c_48604 || (v_C7EC & 0x10) != 0) {
                b_FD38_8 = 0;
            }
        } else if (b_FD38_8) {
            if (b_FD88_7 || b_FD88_8 || b_FD88_9) {
                p->w78 = *(sint32 *)&p->l7A = *(sint32 *)&p->l7E = 0;
                b_FD38_8 = 0;
            }
            if (b_FD86_6 || b_FD86_7 || b_FD86_11 || b_FD86_1 || b_FD86_2 ||
                b_FD86_3 || b_FD86_0 || b_FD84_14 || b_FD8E_14 || b_FD86_10 ||
                b_FD88_10 || b_FD94_10 || b_FD88_6 || !b_FD36_6 ||
                p->wA0 >= c_48604 || (v_C84C & 0x10) != 0) {
                b_FD38_8 = 0;
            }
        }

        if (b_FD36_3 && !b_FD38_4)
            p->w84 = f_601AE(p->w84, w_FA48 >> 2);
        else
            p->w84 = 0;

        if (b_FD38_8) {
            if (b_FD36_3 && !b_FD36_1 && !b_FD36_14) {
                if (b_FD38_5) {
                    if (p->w84 > c_48616) {
                        b_FD38_8 = 1;
                        b_FD38_5 = 0;
                    } else {
                        b_FD38_8 = 0;
                    }
                } else {
                    if (p->w84 > c_48614)
                        b_FD38_8 = 1;
                    else
                        b_FD38_8 = 0;
                }
                if (b_FD38_8) {
                    f_60882((uint16)c_48A6B, v_C42E);
                    if (f_609D8((uint16)c_4A064) > w_FA44 &&
                        f_609D8((uint16)c_4A070) < w_FA44 &&
                        w_E510 > c_48606) {
                        if (b_FD4C_2 && b_FD4C_9 && (p->w28 & 0x1000) == 0x1000) {
                            if (p->w86 > c_4861E) {
                                if (c_484CC > c_484D0) {
                                    if (p->w70 > c_484CC)
                                        b_FD38_9 = 0;
                                    else if (p->w70 <= c_484D0)
                                        b_FD38_9 = 1;
                                } else {
                                    b_FD38_9 = 1;
                                }
                                p->w70 = f_601AE(p->w70, v_FAB5);
                                if (p->w70 > 0) {
                                    if (++p->bB6 > c_48248) {
                                        p->bB6 = 0;
                                        p->w70 = f_60220(p->w70, c_48249);
                                    }
                                }
                            } else {
                                b_FD38_9 = 0;
                            }
                        } else {
                            b_FD38_9 = 0;
                            p->w86 = p->w70 = 0;
                        }
                    } else {
                        b_FD38_9 = 0;
                        p->w70 = 0;
                    }
                }
            } else {
                b_FD38_8 = 0;
            }
        }
#endif

        if (!b_FD36_8 && (uint8)(p->bD1 - p->bDA) >= 2)
            b_FD36_8 = 1;

        p->w2 = w_FD36;
        p->w4 = w_FD38;
    }
}

