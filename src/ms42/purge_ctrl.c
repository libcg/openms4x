/* purge_ctrl.c - MS42 canister purge main state machine & valve PWM driver (f_16A04). */
#include "ms42.h"
#if SW_GEN < 0x0110AB
extern uint16 w25_FB60;
#define w_FC84 w25_FB60
#endif

struct purge_ax {
    uint16 w0;
    uint16 w2;
    uint16 w4;
#if SW_GEN >= 0x0110AB
    uint8 pad06[0xBF - 6];
    uint8 bBF;
    uint8 padC0[0xD1 - 0xC0];
    uint8 bD1;
#else
    uint8 pad06[0xB4 - 6];
    uint8 bBF;
    uint8 padB5[0xC5 - 0xB5];
    uint8 bD1;
#endif
    uint8 bD2;
};

extern void f_16898(void);                              /* 0110C6: 0x16898 */
extern void f_16FCE(uint8 mode);                        /* 0110C6: 0x16FCE */
extern uint16 f_170C8(void);                            /* 0110C6: 0x170C8 */
extern uint16 f_170EA(uint16 x);                        /* 0110C6: 0x170EA */
extern uint16 f_17128(uint16 x);                        /* 0110C6: 0x17128 */
extern void f_1714C(uint8 flag);                        /* 0110C6: 0x1714C */
extern void f_172B8(uint16 q);                          /* 0110C6: 0x172B8 */
extern void f_17338(void);                              /* 0110C6: 0x17338 */
extern void f_1750E(void);                              /* 0110C6: 0x1750E */
extern void f_175FC(void);                              /* 0110C6: 0x175FC */
extern void f_178A4(void);                              /* 0110C6: 0x178A4 */

extern uint16 f_60174(uint16 a, sint16 b);              /* 0110C6: 0x60174 */
extern uint16 f_60220(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern void f_60882(const void *ax, uint8 v);           /* 0110C6: 0x60882 */
extern void f_608CA(const void *ax, uint8 v);           /* 0110C6: 0x608CA */
extern void f_60916(const void *ax, uint16 v);          /* 0110C6: 0x60916 */
extern uint16 f_609D8(const void *tbl);                 /* 0110C6: 0x609D8 */
extern uint8 f_60A0C(const void *tbl);                  /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(const void *tbl);                 /* 0110C6: 0x60AA4 */

extern const uint8 c_48294, c_48342, c_483CE;
extern const uint16 c_48464, c_484A8, c_48664, c_48700, c_487CE, c_487D0;
extern const uint8 c_48948[], c_48A1F[], c_48A2A[], c_48C87[];
extern const uint16 c_491AE[], c_494DE[], c_49D38[], c_4BEEA[];
extern const uint16 c_4C000[], c_4C0F0[], c_4C1EA[], c_4D1E4[];

extern struct purge_ax *v_E232;
extern uint8 v_C1CC, v_C1CE, v_C1D1, v_C1D3, v_C200;
extern uint8 v_C422, v_C424, v_C42E;
extern uint8 v_CC18, v_CC24, v_CC30;
extern uint16 w_CF82;
extern uint16 w_E064;
extern uint8 v_E227;
extern uint16 w_E23C, w_E23E, w_E242, w_E248, w_E24A, w_E24C, w_E252, w_E256;
extern uint16 w_E33C, w_E33E, w_E426, w_E428;
extern uint16 w_E510, w_E514;
extern uint8 v_E56D;
extern sint8 v_E5C4;
extern uint16 w_F9E8, w_FA36, w_FA38;
extern uint16 w_FC3A, w_FC84;

extern uint16 w_FD36, w_FD38;
extern volatile uint16 i_FD50;

extern bit b_FD04_9, b_FD04_11;
extern bit b_FD06_7, b_FD06_12;
extern bit b_FD0A_11, b_FD0A_12;
extern bit b_FD0E_12;
extern bit b_FD26_0;
extern bit b_FD38_11;
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2;
extern bit b_FD40_3;
extern bit b_FD42_3;
extern bit b_FD50_2, b_FD50_3, b_FD50_6, b_FD50_7, b_FD50_9, b_FD50_11, b_FD50_13, b_FD50_15;
extern bit b_FD52_1, b_FD52_2, b_FD52_3, b_FD52_4, b_FD52_5, b_FD52_6, b_FD52_7;
extern bit b_FD54_11;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD6C_12;
extern bit b_FD76_10;
extern bit b_FD7C_6;
extern bit b_FD7E_11;
extern bit b_FD84_6, b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3;
extern bit b_FD88_13;
extern bit b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_0;

/* Canister purge main controller: entry gating, purge flow/learning state
 * machine dispatch, cumulative purge air integration, and PWM duty output. */
void f_16A04(void) /* 0110C6: 0x16A04 */
{
#if SW_GEN >= 0x0110AB
    uint16 target;
#endif
    uint16 pwm;

    if (b_FD76_10 || b_FD54_11 || !b_FD6C_12 || b_FD7C_6)
        return;

    if (b_FD3C_0 || b_FD3C_1 || b_FD40_3 || v_C424 <= c_483CE) {
        if (b_FD50_2)
            b_FD50_15 = 1;
        w_E252 = 0;
        f_16FCE(0);
    } else if ((((v_E56D & 0x3F) != 0 || (w_FC3A & 0x1FFF) != 0) && !b_FD50_3)
               || (b_FD3C_2 && w_FA36 < c_484A8)
               || (v_CC18 & 0x10)
               || (v_CC24 & 0x10)
               || (v_CC30 & 0x10)) {
        if (b_FD50_2)
            b_FD50_15 = 1;
        w_E252 = 0;
        f_16FCE(1);
    } else {
        b_FD50_15 = 0;
        w_E242 = f_170C8();
        if (b_FD42_3)
            w_E256 = f_60AA4(c_4BEEA);
        else
            w_E256 = f_60AA4(c_4C000);
        w_E24C = f_170EA(w_E242);
        if (!b_FD50_7) {
            f_16FCE(0);
        } else if (b_FD88_13 || (w_E33C & 0x80) || (w_E426 & 0x80)) {
            b_FD50_13 = 1;
            f_16FCE(0);
        } else if (!b_FD42_3) {
            f_1750E();
        } else if (b_FD06_7 || b_FD84_6 || b_FD8A_14 || b_FD8A_15 || b_FD8C_0
                   || (b_FD5C_3 && b_FD5C_2)
                   || b_FD06_12 || b_FD84_10 || b_FD84_11 || b_FD84_12
                   || b_FD86_1 || b_FD86_2 || b_FD86_3
                   || b_FD84_13 || b_FD84_14 || b_FD84_15 || b_FD86_0
                   || b_FD7E_11) {
            b_FD50_13 = 1;
            f_1750E();
        } else {
            f_60882(c_48A1F, v_C42E);
            f_608CA(c_48A2A, v_C1CC);
            w_E23C = f_60AA4(c_49D38);
            w_FD36 = v_E232->w2;
            w_FD38 = v_E232->w4;
            if (b_FD0A_11 && b_FD0A_12) {
                if (b_FD50_13) {
                    if ((w_E33C & 0x25) == 0x21
                       && ((w_E426 & 0x25) == 0x21 || b_FD04_9 || b_FD04_11)
                       && b_FD38_11
                       && w_E24C < c_487CE
                       && w_E24C > c_487D0
                       && w_E23C >= c_48664) {
                if (b_FD50_3) {
                    f_175FC();
                    if (!b_FD52_4 && !b_FD52_6) {
                        if (b_FD52_5 || b_FD52_7) {
                            w_F9E8 = 0;
                            {
                                struct purge_ax *p = v_E232;
                                p->bD2 = p->bD1;
                                w_E33C &= 0xBFFF;
                                w_E426 &= 0xBFFF;
                            }
                            if (b_FD52_5) {
                                b_FD50_9 = 1;
                                b_FD52_5 = 0;
                            } else {
                                b_FD50_11 = 1;
                                b_FD52_7 = 0;
                            }
                        }
                        w_E252 = f_17128(w_E24C);
                    }
                } else {
                    w_E33E &= 0xDFFF;
                    w_E428 &= 0xDFFF;
#if SW_GEN >= 0x0110AB
                    target = f_60174(w_E256, (sint16)v_E5C4 << 4);
                    if (target < w_E252) {
                        if (!b_FD50_6) {
                            _bfld(i_FD50, 0x007F, 0x0040);
                            if (b_FD0E_12) {
                                f_60916(c_491AE, w_E510);
                                f_608CA(c_48948, v_E227);
                                v_C1D3 = f_60A0C(c_4D1E4);
                                b_FD0E_12 = 0;
                            }
                        }
                        f_17338();
                    }
                    if (target >= w_E252) {
                        w_E252 = target;
#else
                    if (f_60174(w_E256, (sint16)v_E5C4 << 4) >= w_E252) {
#endif
                        _bfld(i_FD50, 0x007F, 0x0008);
                        _bfld(i_FD50, 0x0F00, 0x0200);
                        w_F9E8 = 0;
                        w_E33C &= 0xBFFF;
                        w_E426 &= 0xBFFF;
                        if (b_FD52_1)
                            v_C1CE = c_48294;
                        f_172B8(w_E514);
                        w_E514 = 0x8000;
                        w_E510 = 0x8000;
                        w_E23E = w_E23C;
                        w_E24A = w_E248;
                        b_FD52_2 = 0;
                        b_FD52_3 = 0;
                        f_175FC();
                        w_E252 = f_17128(w_E24C);
                    }
#if SW_GEN < 0x0110AB
                    else {
                        if (!b_FD50_6) {
                            _bfld(i_FD50, 0x007F, 0x0040);
                            if (b_FD0E_12) {
                                f_60916(c_491AE, w_E510);
                                f_608CA(c_48948, v_E227);
                                v_C1D3 = f_60A0C(c_4D1E4);
                            }
                        }
                        f_17338();
                    }
#endif
                }
            } else if (b_FD50_3 && (b_FD50_9 || b_FD50_11)) {
                if (b_FD50_9) {
                    b_FD50_9 = 0;
                    b_FD52_5 = 1;
                } else {
                    b_FD50_11 = 0;
                    b_FD52_7 = 1;
                    v_E232->bBF = v_E232->bD1;
                }
                w_F9E8 = c_48342;
                if ((v_E56D & 0x3F) != 0 || (w_FC3A & 0x1FFF) != 0) {
                    w_E252 = 0;
                    w_E514 = 0x8000;
                } else {
                    w_E252 = f_17128(w_E24C);
                }
            } else if (b_FD50_3) {
                if (b_FD52_4 || b_FD52_6 || b_FD52_5 || b_FD52_7) {
                    {
                        struct purge_ax *p2 = v_E232;
                        p2->bBF = p2->bD1;
                        if ((v_E56D & 0x3F) == 0 && (w_FC3A & 0x1FFF) == 0)
                            goto purge_run;
                    }
                    w_E252 = 0;
                    w_E514 = 0x8000;
                    goto purge_done;
                purge_run:
                    f_1714C(1);
                    w_E252 = f_17128(w_E24C);
                }
                    } else {
                        f_1750E();
                    }
                } else {
                    f_178A4();
                }
            } else {
                f_16FCE(0);
            }
        }
    }

purge_done:
    f_16898();
#if SW_GEN < 0x0110AB
    if (b_FD76_10)
        w_E252 = (uint16)v_C1D1 << 4;
#endif

    if (w_CF82 < c_48464) {
        if (f_60220(w_FA38, w_E064) >= c_48700) {
            if (b_FD54_11) {
                uint16 q = w_E252;
                q /= 0x140;
                w_CF82 += q;
                if (w_E252 / 0x140 > w_CF82)
                    w_CF82 = 0xFFFF;
            } else {
                w_CF82 += w_E252 >> 6;
                if ((w_E252 >> 6) > w_CF82)
                    w_CF82 = 0xFFFF;
            }
        }
    } else {
        v_C200 = 7;
    }

#if SW_GEN >= 0x0110AB
    if (b_FD76_10) {
        pwm = (uint16)v_C1D1 << 4;
    } else {
        f_60916(c_494DE, w_E252);
        pwm = f_609D8(c_4C0F0);
        f_60882(c_48C87, v_C422);
        pwm = f_60174(pwm, (sint16)(f_609D8(c_4C1EA) - 0x0800));
    }
    if (pwm > 0x0FD6)
        pwm = 0x0FD6;
#if SW_GEN >= 0x0110AD
    if (pwm >= 0x0028 && b_FD26_0)
#else
    if (pwm >= 0x028F && b_FD26_0)
#endif
#else
    f_60916(c_494DE, w_E252);
    pwm = f_609D8(c_4C0F0);
    f_60882(c_48C87, v_C422);
    pwm = f_60174(pwm, (sint16)(f_609D8(c_4C1EA) - 0x0800));
    if (pwm > 0x0FFF)
        pwm = 0x0FFF;
    if (pwm >= 0x0020 && b_FD26_0)
#endif
        w_FC84 = (uint16)(((uint32)(uint16)(pwm << 4) * 25000U) >> 16);
#if SW_GEN >= 0x0110AB
    else
        w_FC84 = (uint16)(((uint32)25000U * 0x028FU) >> 16);
#else
    else
        w_FC84 = (uint16)(((uint32)25000U * 0x0200U) >> 16);
#endif
}

