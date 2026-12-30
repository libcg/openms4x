/* dmtl_diag.c - MS42 DMTL / EVAP tank-leak diagnosis state machine. */
#include "ms42.h"
#include "fltrep.h"

#if SW_GEN >= 0x0110C6

#define FLT_DMTL_0  125
#define FLT_DMTL_1  126
#define FLT_DMTL_2  127
#define FLT_DMTL_3  128
#define FLT_DMTL_4  129
#define FLT_DMTL_5  130
#define FLT_DMTL_6  131

extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint16 w_D004, w_D006;
extern uint16 w_D018, w_D01A;

extern sint8 v_C1FD;                    /* 0110C6: 0xC1FD */
extern uint8 v_C1FE, v_C1FF, v_C200, v_C201, v_C202, v_C203;
extern uint8 v_C205, v_C206, v_C207, v_C208, v_C209, v_C20A, v_C20B, v_C20C;
extern uint8 v_C20D, v_C20E, v_C20F, v_C210, v_C211, v_C212;
extern uint8 v_C17F, v_C187, v_C1CC, v_C1D1, v_C2D1, v_C309, v_C373;
extern sint8 sb_C37A;                   /* 0110C6: 0xC37A */
extern uint8 v_C404, v_C422, v_C424, v_C425, v_C42E, v_C442;
extern uint8 v_E56D, v_F8F6, v_FA45;
extern sint8 sb_E5C4;                   /* 0110C6: 0xE5C4 */

extern uint16 w_CEF2, w_CEF4;
extern uint16 w_CF5C, w_CF5E, w_CF60, w_CF62, w_CF64, w_CF66, w_CF68, w_CF6A;
extern uint16 w_CF6C, w_CF6E, w_CF70, w_CF72, w_CF74, w_CF76, w_CF78, w_CF7A;
extern uint16 w_CF7C, w_CF7E, w_CF80, w_CF82, w_CF84, w_CF86, w_CF88, w_CF8A;
extern uint16 w_CF8C, w_CF8E, w_CF90, w_CF92, w_CF94;
extern sint16 sw_CF96, sw_CF98, sw_CF9A, sw_CF9C, sw_CF9E;
extern uint16 w_CFA0;
union { uint32 l; struct { uint16 lo; sint16 hi; } w; } extern u_CFA2; /* 0110C6: 0xCFA2 */
extern uint16 w_CFA6;
extern uint16 w_E064, w_E242, w_E24C, w_E252;
extern uint16 w_F970, w_F972, w_FA36, w_FA38, w_FA5C;
extern uint16 w_FB14, w_FB1A, w_FB28, w_FC3A, w_FC84;

extern bit b_FD06_7, b_FD06_12, b_FD1A_14, b_FD1C_6;
extern bit b_FD22_11, b_FD22_12, b_FD22_14, b_FD26_0;
extern bit b_FD3C_0, b_FD3C_1, b_FD42_0, b_FD50_2, b_FD50_8, b_FD50_13;
extern bit b_FD54_11, b_FD5C_7, b_FD76_10;
extern bit b_FD7C_0, b_FD7C_5, b_FD7C_6, b_FD7C_7, b_FD7C_8, b_FD7C_9, b_FD7C_11;
extern bit b_FD82_6;
extern bit b_FD84_2, b_FD84_3, b_FD84_4, b_FD84_6;
extern bit b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_6;
extern bit b_FD88_13, b_FD8A_14, b_FD8A_15, b_FD8C_0, b_FD8C_12;
extern bit b_FD90_10, b_FD92_7, b_FD92_13, b_FD92_14, b_FD92_15;
extern bit b_FD94_0, b_FD94_1, b_FD94_2, b_FD94_3;
extern bit b_FDA0_15;

extern const uint8 c_48175, c_48176, c_48184, c_481DE, c_481DF, c_482BA;
extern const uint8 c_48346, c_4836A, c_4836D, c_4836E, c_4836F;
extern const uint8 c_48380, c_48382, c_48383, c_48384, c_483B1, c_483BA, c_483C6;
extern const uint8 c_483F5, c_48407, c_4842A, c_4842E;
extern const sint8 sc_48854, sc_48855;
extern const uint16 c_48464, c_484A6, c_484B0, c_48700, c_48734, c_48736, c_48738;
extern const uint16 c_48740, c_4874A, c_48752, c_48754, c_48756;
extern const uint16 c_4876C, c_4876E, c_48774, c_48776, c_48778, c_4877A, c_4877C;
extern const uint16 c_487A8, c_487AA, c_487B2, c_48806;

extern const uint8 c_48A1F[], c_48A2A[], c_48B8E[], c_48C7A[], c_48C87[], c_48E71[];
extern const uint16 c_49206[], c_49214[], c_49288[], c_494DE[], c_4972A[], c_49796[];
extern const uint16 c_49C0E[], c_4AC80[], c_4ACC8[], c_4B3BA[];
extern const uint16 c_4C0F0[], c_4C0FA[];
extern const uint8 c_4C1EA[];
extern const uint16 c_4CAD4[], c_4CCFE[], c_4CD0A[], c_4CE22[];
extern const uint8 c_4F3D7[], c_4F3DD[];

extern const uint8 fl_52968[], fl_52978[], fl_52988[], fl_52998[];
extern const uint8 fl_529A8[], fl_529B8[], fl_529C8[];

extern uint16 f_60000(sint16 x);                            /* 0110C6: 0x60000 */
extern uint16 f_60174(uint16 a, sint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_601AE(uint16 a, uint16 b);                  /* 0110C6: 0x601AE */
extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */
extern uint16 f_6034A(uint16 a, uint16 b);                  /* 0110C6: 0x6034A */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x60362 */
extern uint16 f_60578(uint16 a, uint16 b);                  /* 0110C6: 0x60578 */
extern uint32 f_60774(uint32 acc, uint16 x, uint16 k);      /* 0110C6: 0x60774 */
extern void f_60882(const void *tab, uint8 x);              /* 0110C6: 0x60882 */
extern void f_608CA(const void *tab, uint8 x);              /* 0110C6: 0x608CA */
extern void f_60916(const void *tab, uint16 x);             /* 0110C6: 0x60916 */
extern void f_6095A(const void *tab, uint16 x);             /* 0110C6: 0x6095A */
extern uint16 f_609D8(const void *tab);                     /* 0110C6: 0x609D8 */
extern uint16 f_60AA4(const void *map);                     /* 0110C6: 0x60AA4 */
extern void f_60B90(const void *tab, uint16 x);             /* 0110C6: 0x60B90 */
extern uint8 f_60BDE(const void *tab);                      /* 0110C6: 0x60BDE */
extern uint16 f_60BEA(const void *tab);                     /* 0110C6: 0x60BEA */

extern void f_16898(void);                                  /* 0110C6: 0x16898 */
extern void f_16FCE(uint8 m);                               /* 0110C6: 0x16FCE */
extern uint16 f_170C8(void);                                /* 0110C6: 0x170C8 */
extern void f_197E0(void);                                  /* 0110C6: 0x197E0 */
extern void f_19836(void);                                  /* 0110C6: 0x19836 */
extern void fmon_report(struct fmon *o, const uint8 *t);    /* 0110C6: 0x24722 */

#define DMTL_ABORT_CNT2() do { \
    if (v_C209 >= c_481DF) { \
        v_C205 = 2; \
        v_C206 = v_FA45; \
        v_C207 = v_C42E; \
        v_C208 = v_C425; \
        v_C209 = 0; \
        v_C1FD = (sint8)0xF8; \
    } else { \
        v_C209++; \
        w_CF68 = w_CF6E = w_CF66; \
        w_CF74 = 0; \
    } \
} while (0)

void f_17D14(void) /* 0110C6: 0x17D14 */
{
    uint16 r9_pwm;
    uint16 r8_lim;

    if (v_C1FD > (sint8)0xF0 && !b_FD3C_0 && !b_FD3C_1) {
        if (b_FD26_0) {
            if (v_C1FD > (sint8)0xF8) {
                if (b_FD22_11 || v_C442 > c_4842E || c_4874A == 0)
                    b_FD22_11 = 1;
                else
                    b_FD22_12 = 1;

                f_60916(c_49288, w_FA5C);
                f_608CA(c_48B8E, v_C373);
                if (b_FD42_0)
                    sw_CF9E = (sint16)(f_60AA4(c_4ACC8) - 0x0400);
                else
                    sw_CF9E = (sint16)(f_60AA4(c_4AC80) - 0x0400);

                f_60B90(c_49796, w_FA5C);
                sw_CF9C = (sint16)(f_60BEA(c_4CE22) + 0x8000);

                if (v_C210 == 0) {
                    sw_CF96 = f_601CC(w_FA5C, w_CF76);
                    w_CF76 = w_FA5C;
                    v_C210 = c_4836A;
                } else {
                    v_C210--;
                }

                f_60882(c_48E71, v_C42E);
                w_CFA0 = f_609D8(c_4CAD4);
                if (w_FA5C > w_CFA0) {
                    if (v_C212 < c_4836E)
                        v_C212++;
                } else {
                    v_C212 = 0;
                }

                sw_CF98 = f_601CC(f_60578(w_FB1A, w_FB28), w_FB14);
                u_CFA2.l = f_60774(u_CFA2.l + 0x80000000UL, (uint16)(sw_CF98 + 0x8000), (uint16)c_482BA << 8) + 0x80000000UL;
                sw_CF9A = u_CFA2.w.hi;
                if (sw_CF9A < sw_CF9E) {
                    if (v_C211 < c_4836D)
                        v_C211++;
                } else {
                    v_C211 = 0;
                }

                if (w_FA5C > c_48806 && (v_C212 == c_4836E || (sw_CF96 > sw_CF9C && v_C211 == c_4836D)))
                    b_FD7C_9 = 1;
                else
                    b_FD7C_9 = 0;

                if (b_FD84_6 || b_FD06_7 || b_FD06_12 || (FMON(124).st & 0x10) ||
                    b_FD84_4 || b_FD88_13 || (b_FD42_0 && b_FD8C_12) ||
                    b_FD5C_7 || b_FD90_10 || b_FD92_7 ||
                    b_FD8A_14 || b_FD8A_15 || b_FD8C_0 ||
                    b_FD84_2 || b_FD84_3 || v_C309 == 3) {
                    v_C1FD = (sint8)0xD8;
                } else {
                    if (v_C20A != 1) {
                        if (v_C202 < c_48384)
                            v_C1FD = (sint8)0xD0;
                        else if (v_C203 > c_48184)
                            v_C1FD = (sint8)0xC8;
                        else if (w_FA36 < c_484A6)
                            v_C1FD = (sint8)0xC0;
                        else if (v_C425 < c_48382 || v_C425 > c_48380)
                            v_C1FD = (sint8)0xE8;
                        else if (v_C424 < c_483C6 || v_C424 > c_483BA)
                            v_C1FD = (sint8)0xE0;
                    }
                    if (v_C1FD >= (sint8)0xEA) {
                        if (v_C20A != 1 || v_C422 < c_48407) {
                            if (v_C20A == 1) {
                                w_CF7E++;
                            } else {
                                if (b_FD22_14) {
                                    f_60882(c_48C7A, v_C442);
                                    w_CF84 = f_609D8(c_4B3BA);
                                    if (w_CFA6 > w_CF84)
                                        b_FD7C_11 = 1;
                                    else
                                        b_FD7C_11 = 0;
                                } else {
                                    b_FD7C_11 = 0;
                                }
                                if (v_C1FD >= 0x10) {
                                    if (v_C442 > c_4842A || b_FD7C_11 || b_FD7C_9 ||
                                        v_C422 > c_48407 || w_CF7E >= c_48734)
                                        f_19836();
                                    else
                                        w_CF7E++;
                                }
                            }

                            switch (v_C1FD) {
                            case 0x00:
                                if ((sint16)((uint16)v_C17F - (uint16)v_C187) < (sint16)((uint16)c_483B1 - 0x0040)) {
                                    v_C1FD = (sint8)0xDC;
                                } else if (v_C200 != 7 || w_E252 != 0) {
                                    v_C201 = 0x10;
                                    v_C1FD = 0x08;
                                } else if ((b_FD1A_14 || (sb_C37A >= sc_48855 && sb_C37A < sc_48854) || v_C202 < c_48383) &&
                                           w_F970 >= c_4876C && !b_FD54_11 &&
                                           v_C442 <= c_4842A && !b_FD7C_11 && !b_FD7C_9) {
                                    w_CF6C = w_F972;
                                    w_CF5C = 0;
                                    v_C1FD = 0x10;
                                    b_FD7C_6 = 1;
                                    v_C200 = 0;
                                    w_CF82 = 0;
                                    if (v_C442 > c_4842E || c_4874A == 0) {
                                        b_FD22_12 = 0;
                                        b_FD22_11 = 1;
                                    } else {
                                        b_FD22_12 = 1;
                                        b_FD22_11 = 0;
                                    }
                                }
                                break;

                            case 0x08:
                                if (b_FD84_10 || b_FD84_11 || b_FD84_12 ||
                                    b_FD86_1 || b_FD86_2 || b_FD86_3 ||
                                    b_FD84_15 || b_FD86_0 ||
                                    b_FD84_13 || b_FD84_14 ||
                                    b_FD86_4 || b_FD86_6) {
                                    v_C1FD = (sint8)0xD8;
                                } else if (v_C200 == 7 && w_CF80 > c_487A8 &&
                                           (b_FD7C_6 || (b_FD7C_5 && b_FD50_2)) &&
                                           v_C442 < c_4842A && !b_FD7C_11 && !b_FD54_11 && !b_FD7C_9) {
                                    b_FD7C_6 = 1;
                                    if (w_E252 == 0) {
                                        w_CF7E = 0;
                                        v_C200 = 0;
                                        w_CF82 = 0;
                                        if (v_C442 > c_4842E || c_4874A == 0) {
                                            b_FD22_12 = 0;
                                            b_FD22_11 = 1;
                                        } else {
                                            b_FD22_12 = 1;
                                            b_FD22_11 = 0;
                                        }
                                        switch (v_C201) {
                                        case 0x10:
                                        case 0x18:
                                        case 0x20:
                                            v_C1FD = 0x10;
                                            w_CF6C = w_F972;
                                            w_CF5C = 0;
                                            break;
                                        case 0x28:
                                            v_C1FD = 0x28;
                                            b_FD7C_0 = 1;
                                            w_CF6C = w_F972;
                                            break;
                                        case 0x30:
                                        case 0x32:
                                        case 0x34:
                                        case 0x38:
                                        case 0x40:
                                            b_FD7C_9 = 0;
                                            w_CF6A = 0;
                                            v_C209 = 0;
                                            w_CF5E = c_487B2;
                                            if (b_FD22_11) {
                                                v_C1FD = 0x30;
                                                w_CF88 = 0;
                                            } else {
                                                w_CF90 = c_484B0;
                                                v_C1FD = 0x32;
                                                w_CF8C = 0;
                                                w_CF86 = 0;
                                            }
                                            b_FD7C_0 = 1;
                                            break;
                                        default:
                                            b_FD50_13 = 1;
                                            b_FD7C_6 = 0;
                                            b_FD7C_0 = 0;
                                            v_C1FD = (sint8)0xB8;
                                            break;
                                        }
                                    } else {
                                        v_C1FD = 0x0C;
                                    }
                                } else if (b_FD7C_6) {
                                    b_FD7C_6 = 0;
                                    w_CF80 = 0;
                                    v_C203++;
                                    b_FD50_13 = 1;
                                } else {
                                    w_CF80++;
                                    if (w_CF80 < 1)
                                        w_CF80 = 0xFFFF;
                                }
                                break;

                            case 0x0C:
                                if (b_FD50_8) {
                                    v_C1FD = 0x08;
                                } else {
                                    if ((v_E56D & 0x3F) || (w_FC3A & 0x1FFF)) {
                                        w_E252 = 0;
                                    } else {
                                        w_E242 = f_170C8();
                                        f_60882(c_48A1F, v_C42E);
                                        f_608CA(c_48A2A, v_C1CC);
                                        w_E24C = f_6034A(f_60174(w_E242, (sint16)sb_E5C4 << 4), f_60AA4(c_4C0FA));
                                    }
                                    f_16FCE(0);
                                    f_16898();
                                    if (w_CF82 < c_48464) {
                                        if (f_60220(w_FA38, w_E064) >= c_48700) {
                                            if (b_FD54_11) {
                                                w_CF82 += (uint16)w_E252 / 0x0140U;
                                                if ((uint16)w_E252 / 0x0140U > w_CF82)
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
                                    if (b_FD76_10) {
                                        r9_pwm = (uint16)v_C1D1 << 4;
                                    } else {
                                        f_60916(c_494DE, w_E252);
                                        r9_pwm = f_609D8(c_4C0F0);
                                        f_60882(c_48C87, v_C422);
                                        r9_pwm = f_60174(r9_pwm, (sint16)(f_609D8(c_4C1EA) - 0x0800));
                                    }
                                    if (r9_pwm > 0x0FD6)
                                        r9_pwm = 0x0FD6;
                                    if (r9_pwm >= 0x0028 && b_FD26_0)
                                        w_FC84 = (uint16)(((uint32)(uint16)(r9_pwm << 4) * 0x61A8U) >> 16);
                                    else
                                        w_FC84 = (uint16)(((uint32)0x61A8U * 0x028FU) >> 16);
                                }
                                break;

                            case 0x10:
                                if (b_FD22_11)
                                    b_FD22_12 = 0;
                                if ((uint16)(w_F972 - w_CF6C) > c_48754) {
                                    if (w_CF5C > c_48752) {
                                        if (v_C205 == 1 || v_C20A == 1) {
                                            v_C206 = v_FA45;
                                            v_C207 = v_C42E;
                                            v_C208 = v_C425;
                                            v_C1FD = (sint8)0xF8;
                                            v_C205 = 1;
                                        } else {
                                            v_C205 = 1;
                                            f_19836();
                                        }
                                    } else {
                                        w_CF5E = c_48756 + 1;
                                        b_FD7C_0 = 1;
                                        w_CF66 = 0;
                                        w_CF6E = 0;
                                        w_CF6A = 0;
                                        w_CF68 = 0;
                                        w_CF66 = 0;
                                        v_F8F6 = c_4836F;
                                        v_C1FD = 0x18;
                                    }
                                }
                                break;

                            case 0x18:
                                if (b_FD22_11)
                                    b_FD22_12 = 0;
                                if (w_CF66 != w_CF6E) {
                                    if (w_CF66 == w_CF68) {
                                        w_CF60 = 0xFFFF;
                                        w_CF5E = 0xFFFF;
                                        v_C209 = 0;
                                        v_C1FD = 0x20;
                                    } else if (w_CF6A == 0 || v_C20A == 1) {
                                        if (v_C209 >= c_481DE) {
                                            v_C205 = 2;
                                            v_C206 = v_FA45;
                                            v_C207 = v_C42E;
                                            v_C208 = v_C425;
                                            v_C209 = 0;
                                            v_C1FD = (sint8)0xF8;
                                        } else {
                                            v_C209++;
                                            w_CF68 = w_CF6E = w_CF66;
                                        }
                                    } else if (f_60220(w_FA38, w_E064) < c_48700) {
                                        b_FD7C_0 = 0;
                                        if (v_F8F6 != 0)
                                            v_F8F6--;
                                        else
                                            f_19836();
                                    } else {
                                        w_CF6A = 0;
                                        w_CF68 = w_CF6E = w_CF66;
                                        b_FD7C_0 = 1;
                                        v_F8F6 = c_4836F;
                                    }
                                } else if (!b_FDA0_15) {
                                    w_CF60 = 0xFFFF;
                                    w_CF5E = 0xFFFF;
                                    v_C209 = 0;
                                    v_C1FD = 0x20;
                                }
                                break;

                            case 0x20:
                                if (b_FD22_11)
                                    b_FD22_12 = 0;
                                if (w_CF60 < 0xFFFF) {
                                    w_CF6E = w_CF66;
                                    w_CF64 = 0;
                                    w_CF70 = 0;
                                    w_CF6A = 0;
                                    w_CF6C = w_F972;
                                    v_C1FD = 0x28;
                                } else if ((uint16)(w_F972 - w_CF7C) >= c_487AA) {
                                    if (v_C205 == 3 || v_C20A == 1) {
                                        v_C206 = v_FA45;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
                                        v_C205 = 3;
                                    } else {
                                        v_C205 = 3;
                                        f_19836();
                                    }
                                }
                                break;

                            case 0x28:
                                if (b_FD22_11)
                                    b_FD22_12 = 0;
                                if (c_48175 == 0 || (v_C20A != 1 && (v_C442 > c_483F5 || w_CF6A > 0))) {
                                    b_FD7C_9 = 0;
                                    w_CF6A = 0;
                                    v_C209 = 0;
                                    w_CF5E = c_487B2;
                                    if (b_FD22_11) {
                                        v_C1FD = 0x30;
                                        w_CF88 = 0;
                                    } else {
                                        w_CF90 = c_484B0;
                                        v_C1FD = 0x32;
                                        w_CF8C = 0;
                                        w_CF86 = 0;
                                    }
                                } else if (w_CF66 != w_CF6E) {
                                    if (w_CF66 == w_CF68) {
                                        w_CF6E = w_CF66;
                                    } else {
                                        v_C205 = 2;
                                        v_C206 = v_FA45;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
                                    }
                                } else if (w_CF64 != w_CF70) {
                                    w_CF70 = w_CF64;
                                    if (c_48175 <= w_CF64) {
                                        b_FD7C_7 = 1;
                                        b_FD7C_9 = 0;
                                        w_CF6A = 0;
                                        v_C209 = 0;
                                        w_CF5E = c_487B2;
                                        if (b_FD22_11) {
                                            v_C1FD = 0x30;
                                            w_CF88 = 0;
                                        } else {
                                            w_CF90 = c_484B0;
                                            v_C1FD = 0x32;
                                            w_CF8C = 0;
                                            w_CF86 = 0;
                                        }
                                    } else if (w_CF60 > c_48778) {
                                        v_C205 = 4;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
                                    } else {
                                        w_CF6C = w_F972;
                                    }
                                } else if ((uint16)(w_F972 - w_CF6C) > c_48778) {
                                    v_C205 = 4;
                                    v_C207 = v_C42E;
                                    v_C208 = v_C425;
                                    v_C1FD = (sint8)0xF8;
                                }
                                break;

                            case 0x30:
                            case 0x38:
                            case 0x32:
                            case 0x34:
                                if (b_FD22_12 && b_FD22_11) {
                                    b_FD22_12 = 0;
                                    if (w_CF86 >= c_48740) {
                                        v_C1FD = 0x38;
                                        w_CF8A = w_CF86 - c_48740;
                                        w_CF5E = 0xFFFF;
                                        w_CF6E = w_CF66;
                                        w_CF6A = 0;
                                        w_CF64 = 0;
                                        w_CF70 = 0;
                                    } else {
                                        v_C1FD = 0x30;
                                        w_CF88 = w_CF86;
                                    }
                                }
                                if (b_FD22_11) {
                                    if (v_C1FD == 0x30) {
                                        if (c_48176 < w_CF6A && v_C20A != 1) {
                                            f_19836();
                                            b_FD7C_8 = 0;
                                        } else {
                                            if (v_C20A != 1)
                                                r8_lim = f_601AE(c_48740, f_60362(w_CF6A, c_487B2, 10));
                                            else
                                                r8_lim = c_48740;
                                            w_CF88++;
                                            if (r8_lim <= w_CF88) {
                                                w_CF5E = 0xFFFF;
                                                w_CF6E = w_CF66;
                                                w_CF6A = 0;
                                                w_CF8A = 0;
                                                w_CF64 = 0;
                                                w_CF70 = 0;
                                                v_C1FD = 0x38;
                                            } else if (w_CF66 != w_CF6E) {
                                                if (w_CF66 == w_CF68) {
                                                    w_CF6E = w_CF66;
                                                    b_FD7C_8 = 0;
                                                } else if (b_FD7C_8 && v_C20A != 1) {
                                                    f_19836();
                                                    b_FD7C_8 = 0;
                                                } else {
                                                    DMTL_ABORT_CNT2();
                                                }
                                            }
                                        }
                                    } else {
                                        if (w_CF6A > 0 && v_C20A != 1) {
                                            f_19836();
                                        } else {
                                            w_CF8A++;
                                            if (w_CF8A >= c_4876E) {
                                                w_CF6E = w_CF66;
                                                w_CF72 = 0;
                                                v_C1FF = 0;
                                                w_CF70 = w_CF64;
                                                w_CF6C = w_F972;
                                                v_C1FD = 0x40;
                                            } else if (w_CF66 != w_CF6E) {
                                                if (w_CF66 == w_CF68)
                                                    w_CF6E = w_CF66;
                                                else
                                                    DMTL_ABORT_CNT2();
                                            }
                                        }
                                    }
                                } else {
                                    w_CF86++;
                                    if (v_C1FD == 0x32) {
                                        if (c_48176 < w_CF6A && v_C20A != 1) {
                                            f_19836();
                                            b_FD7C_8 = 0;
                                        } else if (w_CF66 != w_CF6E) {
                                            if (w_CF66 == w_CF68) {
                                                w_CF6E = w_CF66;
                                                b_FD7C_8 = 0;
                                                w_CF8E++;
                                                w_CF8C++;
                                                if (w_CF8E >= w_CF90) {
                                                    v_C1FD = 0x34;
                                                    w_CF5E = 0xFFFF;
                                                    w_CF6E = w_CF66;
                                                    w_CF6A = 0;
                                                    w_CF70 = 0;
                                                    w_CF64 = 0;
                                                    v_C20F = 0;
                                                } else if (w_CF86 >= c_4874A) {
                                                    b_FD22_11 = 1;
                                                }
                                            } else if (b_FD7C_8 && v_C20A != 1) {
                                                f_19836();
                                                b_FD7C_8 = 0;
                                            } else {
                                                DMTL_ABORT_CNT2();
                                            }
                                        }
                                    } else {
                                        if (w_CF6A > 0 && v_C20A != 1) {
                                            f_19836();
                                        } else {
                                            v_C20F++;
                                            if (v_C20F >= c_48346) {
                                                w_CF6E = w_CF66;
                                                w_CF72 = 0;
                                                v_C1FF = 0;
                                                w_CF70 = w_CF64;
                                                w_CF6C = w_F972;
                                                w_CF68 = w_CF66;
                                                v_C1FD = 0x40;
                                            } else if (w_CF66 != w_CF6E) {
                                                if (w_CF66 == w_CF68) {
                                                    if (w_CF60 > c_48774) {
                                                        w_CF6E = w_CF66;
                                                        w_CF72 = 0;
                                                        v_C1FF = 0;
                                                        w_CF70 = w_CF64;
                                                        w_CF6C = w_F972;
                                                        v_C1FD = 0x40;
                                                    } else {
                                                        w_CF8C++;
                                                        w_CF5E = c_487B2;
                                                        w_CF6A = 0;
                                                        w_CF6E = w_CF66;
                                                        f_60916(c_49206, w_CF60);
                                                        f_6095A(c_49214, w_CF8C);
                                                        w_CF90 = f_60AA4(c_49C0E);
                                                        v_C1FD = 0x32;
                                                        w_CF8E = 0;
                                                    }
                                                } else {
                                                    DMTL_ABORT_CNT2();
                                                }
                                            }
                                        }
                                    }
                                }
                                break;

                            case 0x40:
                                if (b_FD22_12 && b_FD22_11) {
                                    b_FD22_12 = 0;
                                    w_CF72 = w_CF60;
                                    v_C1FF = 1;
                                    w_CF6C = w_F972;
                                }
                                if (b_FD22_12) {
                                    if (w_CF6A > 0 && v_C20A != 1) {
                                        f_19836();
                                    } else if (w_CF66 != w_CF6E) {
                                        if (w_CF66 == w_CF68)
                                            w_CF6E = w_CF66;
                                        else
                                            DMTL_ABORT_CNT2();
                                    } else if (w_CF64 != w_CF70) {
                                        w_CF70 = w_CF64;
                                        if (w_CF72 == 0) {
                                            w_CF72 = w_CF60;
                                            f_60916(c_4972A, w_CF72);
                                            w_CF92 = f_60BEA(c_4CCFE);
                                            v_C20D = f_60BDE(c_4F3D7);
                                        }
                                        if (w_CF60 > c_48738 && w_CF64 > 1) {
                                            v_C1FD = (sint8)0xF0;
                                            v_C1FE = (uint8)((uint16)c_48738 / 10U);
                                            w_CF60 = c_48738;
                                            w_CF78 = c_48738;
                                            v_C404 = 1;
                                        } else if (f_60000((sint16)(w_CF72 - w_CF60)) > w_CF92) {
                                            w_CF72 = w_CF60;
                                            v_C1FF = 1;
                                            w_CF6C = w_F972;
                                            f_60916(c_4972A, w_CF72);
                                            w_CF92 = f_60BEA(c_4CCFE);
                                            v_C20D = f_60BDE(c_4F3D7);
                                        } else {
                                            v_C1FF++;
                                            if (v_C1FF >= v_C20D) {
                                                w_CF78 = w_CF72;
                                                v_C404 = 2;
                                                if (w_CF78 <= c_48776) {
                                                    v_C205 = 5;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else if (w_CF78 <= c_4877A) {
                                                    v_C205 = 6;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else if (w_CF78 <= c_4877C) {
                                                    v_C205 = 7;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else {
                                                    v_C1FD = (sint8)0xF0;
                                                }
                                            } else {
                                                w_CF6C = w_F972;
                                            }
                                        }
                                    } else {
                                        w_CF7A = w_F972 - w_CF6C;
                                        if (w_CF7A > c_48738) {
                                            v_C1FD = (sint8)0xF0;
                                            v_C1FE = (uint8)((uint16)c_48738 / 10U);
                                            w_CF60 = c_48738;
                                            w_CF78 = c_48738;
                                            v_C404 = 3;
                                        }
                                    }
                                } else {
                                    if (w_CF6A > 0 && v_C20A != 1) {
                                        f_19836();
                                    } else if (w_CF66 != w_CF6E) {
                                        if (w_CF66 == w_CF68)
                                            w_CF6E = w_CF66;
                                        else
                                            DMTL_ABORT_CNT2();
                                    } else if (w_CF64 != w_CF70) {
                                        w_CF70 = w_CF64;
                                        if (w_CF72 == 0) {
                                            w_CF72 = w_CF60;
                                            f_60916(c_4972A, w_CF72);
                                            w_CF94 = f_60BEA(c_4CD0A);
                                            v_C20E = f_60BDE(c_4F3DD);
                                        }
                                        if (w_CF60 > c_48736 && w_CF64 > 1) {
                                            v_C1FD = (sint8)0xF0;
                                            v_C1FE = (uint8)((uint16)c_48736 / 10U);
                                            w_CF60 = c_48736;
                                            w_CF78 = c_48736;
                                            v_C404 = 1;
                                        } else if (f_60000((sint16)(w_CF72 - w_CF60)) > w_CF94) {
                                            w_CF72 = w_CF60;
                                            v_C1FF = 1;
                                            w_CF6C = w_F972;
                                            f_60916(c_4972A, w_CF72);
                                            w_CF94 = f_60BEA(c_4CD0A);
                                            v_C20E = f_60BDE(c_4F3DD);
                                        } else {
                                            v_C1FF++;
                                            if (v_C1FF >= v_C20E) {
                                                w_CF78 = w_CF72;
                                                v_C404 = 2;
                                                if (w_CF78 <= c_48776) {
                                                    v_C205 = 5;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else if (w_CF78 <= c_4877A) {
                                                    v_C205 = 6;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else {
                                                    v_C1FD = (sint8)0xF0;
                                                }
                                            } else {
                                                w_CF6C = w_F972;
                                            }
                                        }
                                    } else {
                                        w_CF7A = w_F972 - w_CF6C;
                                        if (w_CF7A > c_48736) {
                                            v_C1FD = (sint8)0xF0;
                                            v_C1FE = (uint8)((uint16)c_48736 / 10U);
                                            w_CF60 = c_48736;
                                            w_CF78 = c_48736;
                                            v_C404 = 3;
                                        }
                                    }
                                }
                                break;

                            default:
                                b_FD50_13 = 1;
                                b_FD7C_6 = 0;
                                b_FD7C_0 = 0;
                                v_C1FD = (sint8)0xB8;
                                break;
                            }
                        }
                    }
                }

                if (v_C1FD <= (sint8)0xF8) {
                    b_FD50_13 = 1;
                    b_FD7C_6 = 0;
                    b_FD7C_0 = 0;
                    if (v_C20A == 1) {
                        v_C20C = v_C1FE;
                        w_CF62 = w_CF7E;
                        v_C20B = (uint8)v_C1FD;
                        v_C20A = 2;
                    }
                }
            }

            if (v_C1FD == (sint8)0xF0) {
                FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                FLT_REPORT(FLT_DMTL_6, fl_529C8, b_FD94_3)
                w_D018 &= 0x1FFF;
                w_D01A &= 0xFFF1;
                if (b_FD7C_7) {
                    FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                    w_D01A &= 0xFFFE;
                }
                v_C2D1++;
                if (v_C404 != 0) {
                    switch (v_C404) {
                    case 1:
                        w_CEF2 = w_CF60;
                        break;
                    case 2:
                        w_CEF2 = w_CF78;
                        break;
                    case 3:
                        w_CEF2 = w_CF7A;
                        break;
                    default:
                        w_CEF2 = 0;
                        break;
                    }
                    w_CEF4 = c_4877A;
                }
            } else if (v_C1FD == (sint8)0xF8) {
                if (v_C202 != 0xFF || v_C20A == 2) {
                    if ((c_48384 < v_C202 && v_C202 < c_48383) || v_C20A == 2) {
                        if (v_C205 == 1) {
                            fmon_fault_type = 1;
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            w_D004 &= 0x3FFF;
                            w_D006 &= 0xFFF0;
                            v_C404 = 4;
                        } else {
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            w_D018 &= 0xDFFF;
                            if (v_C205 == 2) {
                                fmon_fault_type = 1;
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                w_D004 &= 0x7FFF;
                                w_D006 &= 0xFFF0;
                                v_C404 = 4;
                            } else {
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                w_D018 &= 0xBFFF;
                                if (v_C205 == 3) {
                                    fmon_fault_type = 1;
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    w_D006 &= 0xFFF0;
                                    v_C404 = 4;
                                } else {
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    w_D018 &= 0x7FFF;
                                    if (v_C205 == 4) {
                                        fmon_fault_type = 1;
                                        FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                        w_D006 &= 0xFFF1;
                                        v_C404 = 4;
                                    } else {
                                        if (b_FD7C_7) {
                                            FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                            w_D01A &= 0xFFFE;
                                        }
                                        if (v_C205 == 5) {
                                            FLT_REPORT(FLT_DMTL_6, fl_529C8, b_FD94_3)
                                            w_D01A &= 0xFFF7;
                                            FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                            w_D01A &= 0xFFFB;
                                            fmon_fault_type = 1;
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                            if (b_FD1C_6)
                                                FMON(FLT_DMTL_4).flags |= 8;
                                            else
                                                FMON(FLT_DMTL_4).flags &= ~8;
                                        } else {
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                            w_D01A &= 0xFFFD;
                                            if (v_C205 == 6) {
                                                FLT_REPORT(FLT_DMTL_6, fl_529C8, b_FD94_3)
                                                w_D01A &= 0xFFF7;
                                                fmon_fault_type = 1;
                                                FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                                if (b_FD1C_6)
                                                    FMON(FLT_DMTL_5).flags |= 8;
                                                else
                                                    FMON(FLT_DMTL_5).flags &= ~8;
                                            } else {
                                                FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                                w_D01A &= 0xFFFB;
                                                if (v_C205 == 7) {
                                                    fmon_fault_type = 1;
                                                    FLT_REPORT(FLT_DMTL_6, fl_529C8, b_FD94_3)
                                                    if (b_FD1C_6)
                                                        FMON(FLT_DMTL_6).flags |= 8;
                                                    else
                                                        FMON(FLT_DMTL_6).flags &= ~8;
                                                } else {
                                                    FLT_REPORT(FLT_DMTL_6, fl_529C8, b_FD94_3)
                                                    w_D01A &= 0xFFF7;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        v_C1FD = (sint8)0xEC;
                        if (v_C20A == 2)
                            v_C20B = 0xEC;
                        v_C2D1++;
                        if (v_C404 != 0) {
                            switch (v_C404) {
                            case 1:
                                w_CEF2 = w_CF60;
                                break;
                            case 2:
                                w_CEF2 = w_CF78;
                                break;
                            case 3:
                                w_CEF2 = w_CF7A;
                                break;
                            default:
                                w_CEF2 = 0;
                                break;
                            }
                            w_CEF4 = c_4877A;
                        }
                    } else {
                        v_C1FD = (sint8)0xEA;
                    }
                }
            }
        } else {
            f_197E0();
        }
    } else if (v_C1FD <= (sint8)0xEA) {
        w_D004 &= 0x1FFF;
        w_D006 &= 0xFFF0;
    }
}

#else

#if SW_GEN >= 0x0110AB
#define FLT_DMTL_0  123
#define FLT_DMTL_1  124
#define FLT_DMTL_2  125
#define FLT_DMTL_3  126
#define FLT_DMTL_4  127
#define FLT_DMTL_5  128
#else
#define FLT_DMTL_0  124
#define FLT_DMTL_1  125
#define FLT_DMTL_2  126
#define FLT_DMTL_3  127
#define FLT_DMTL_4  128
#define FLT_DMTL_5  129
extern bit b25_FD12_0;
extern uint16 w25_FB60;
extern const uint8 c25_483BD;
#endif

extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint16 w_D004, w_D006;
extern uint16 w_D018, w_D01A;

extern sint8 v_C1FD;                    /* 0110C6: 0xC1FD */
extern uint8 v_C1FE, v_C1FF, v_C200, v_C201, v_C202, v_C203;
extern uint8 v_C205, v_C206, v_C207, v_C208, v_C209, v_C20A, v_C20B, v_C20C;
extern uint8 v_C210, v_C211, v_C212;
extern uint8 v_C17F, v_C187, v_C1CC, v_C1D1, v_C2D1, v_C309, v_C373;
extern sint8 sb_C37A;                   /* 0110C6: 0xC37A */
extern uint8 v_C404, v_C422, v_C424, v_C425, v_C42E, v_C442;
extern uint8 v_E56D, v_F8F6, v_FA45;
extern sint8 sb_E5C4;                   /* 0110C6: 0xE5C4 */

extern uint16 w_CEF2, w_CEF4;
extern uint16 w_CF5C, w_CF5E, w_CF60, w_CF62, w_CF64, w_CF66, w_CF68, w_CF6A;
extern uint16 w_CF6C, w_CF6E, w_CF70, w_CF72, w_CF76, w_CF7A;
extern uint16 w_dmtl_cf02;              /* 0110AD: 0xCF02 */
extern uint16 w_CF7C, w_CF7E, w_CF80, w_CF82, w_CF84;
extern uint16 w_CF74;
extern sint16 sw_CF96, sw_CF98, sw_CF9A, sw_CF9C, sw_CF9E;
extern uint16 w_CFA0;
union { uint32 l; struct { uint16 lo; sint16 hi; } w; } extern u_CFA2; /* 0110C6: 0xCFA2 */
extern uint16 w_CFA6;
extern uint16 w_E064, w_E242, w_E24C, w_E252;
extern uint16 w_F970, w_F972, w_FA36, w_FA38, w_FA5C;
extern uint16 w_FB14, w_FB1A, w_FB28, w_FC3A, w_FC84;

extern bit b_FD06_7, b_FD06_12, b_FD1A_14, b_FD1C_6;
extern bit b_FD22_14, b_FD26_0;
extern bit b_FD3C_0, b_FD3C_1, b_FD42_0, b_FD50_2, b_FD50_8, b_FD50_13;
extern bit b_FD54_11, b_FD5C_7, b_FD76_10;
extern bit b_FD7C_0, b_FD7C_5, b_FD7C_6, b_FD7C_7, b_FD7C_8, b_FD7C_9, b_FD7C_11;
extern bit b_FD82_6;
extern bit b_FD84_2, b_FD84_3, b_FD84_4, b_FD84_6;
extern bit b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_6;
extern bit b_FD88_13, b_FD8A_14, b_FD8A_15, b_FD8C_0, b_FD8C_12;
extern bit b_FD90_10, b_FD92_7, b_FD92_13, b_FD92_14, b_FD92_15;
extern bit b_FD94_0, b_FD94_1, b_FD94_2;
extern bit b_FDA0_15;

extern const uint8 c_48175, c_48176, c_48184, c_481DE, c_481DF, c_482BA;
extern const uint8 c_4836A, c_4836D, c_4836E, c_4836F;
extern const uint8 c_48380, c_48382, c_48383, c_48384;
extern const uint8 c_483B1, c_483BA, c_483C6, c_483F5, c_4842A;
#if SW_GEN >= 0x0110AD
extern const uint8 c_dmtl_vlim_ad;      /* 0110AD: 0x483DA */
#define DMTL_VLIM    c_dmtl_vlim_ad
#define DMTL_PWM_MIN 0x0028
#elif SW_GEN >= 0x0110AB
extern const uint8 c_dmtl_vlim_ab;      /* 0110AB: 0x483D9 */
#define DMTL_VLIM    c_dmtl_vlim_ab
#define DMTL_PWM_MIN 0x028F
#else
#define DMTL_VLIM    c25_483BD
#define DMTL_PWM_MIN 0x0020
#endif
extern const sint8 sc_48854;            /* 0110C6: 0x48854 */
extern const sint8 sc_48855;            /* 0110C6: 0x48855 */
extern const uint16 c_48464, c_484A6;
extern const uint16 c_48700, c_48734, c_48738, c_48740;
extern const uint16 c_48752, c_48754, c_48756, c_4876C, c_4876E;
extern const uint16 c_48776, c_48778, c_4877A;
extern const uint16 c_487A8, c_487AA, c_487B2, c_48806;

extern const uint8 c_48A1F[], c_48A2A[], c_48B8E[], c_48C7A[], c_48C87[], c_48E71[];
extern const uint16 c_49288[], c_494DE[], c_4972A[], c_49796[];
extern const uint16 c_4AC80[], c_4ACC8[], c_4B3BA[];
extern const uint16 c_4C0F0[], c_4C0FA[], c_4C1EA[], c_4CAD4[], c_4CCFE[], c_4CE22[];
extern const uint8 c_4F3D7[];
extern const uint8 fl_52968[];          /* 0110C6: 0x52968 */
extern const uint8 fl_52978[];          /* 0110C6: 0x52978 */
extern const uint8 fl_52988[];          /* 0110C6: 0x52988 */
extern const uint8 fl_52998[];          /* 0110C6: 0x52998 */
extern const uint8 fl_529A8[];          /* 0110C6: 0x529A8 */
extern const uint8 fl_529B8[];          /* 0110C6: 0x529B8 */

extern void f_16898(void);
extern void f_16FCE(uint8 mode);
extern uint16 f_170C8(void);
extern void f_197E0(void);
extern void f_19836(void);
extern void fmon_report(struct fmon *rec, const uint8 *def); /* 0110C6: 0x24722 */

extern uint16 f_60000(sint16 x);
extern uint16 f_60174(uint16 a, sint16 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint16 f_60578(uint16 a, uint16 b);
extern uint32 f_60774(uint32 acc, uint16 in, uint16 k);
extern void f_60882(const uint8 *tbl, uint8 val);
extern void f_608CA(const uint8 *tbl, uint8 val);
extern void f_60916(const uint16 *tbl, uint16 val);
extern uint16 f_609D8(const uint16 *tbl);
extern uint16 f_60AA4(const uint16 *tbl);
extern void f_60B90(const uint16 *tbl, uint16 val);
extern uint8 f_60BDE(const uint8 *tbl);
extern uint16 f_60BEA(const uint16 *tbl);

#if SW_GEN >= 0x0110AB
#define DMTL_CNT_CMP >=
#else
#define DMTL_CNT_CMP ==
#endif
#define AD_DMTL_ABORT_CNT2() do { \
    if (v_C209 DMTL_CNT_CMP c_481DF) { \
        v_C205 = 2; \
        v_C206 = v_FA45; \
        v_C207 = v_C42E; \
        v_C208 = v_C425; \
        v_C209 = 0; \
        v_C1FD = (sint8)0xF8; \
    } else { \
        v_C209++; \
        w_CF6A = w_CF70 = w_CF64; \
        w_CF74 = 0; \
    } \
} while (0)

void f_17D14(void) /* 0110C6: 0x17D14 */
{
    uint16 r9_pwm;
    uint16 r8_lim;

    if (v_C1FD > (sint8)0xF0 && !b_FD3C_0 && !b_FD3C_1) {
        if (b_FD26_0) {
            if (v_C1FD > (sint8)0xF8) {
                f_60916(c_49288, w_FA5C);
                f_608CA(c_48B8E, v_C373);
                if (b_FD42_0)
                    sw_CF9E = (sint16)(f_60AA4(c_4ACC8) - 0x0400);
                else
                    sw_CF9E = (sint16)(f_60AA4(c_4AC80) - 0x0400);

                f_60B90(c_49796, w_FA5C);
                sw_CF9C = (sint16)(f_60BEA(c_4CE22) + 0x8000);

                if (v_C210 == 0) {
                    sw_CF96 = f_601CC(w_FA5C, w_CF76);
                    w_CF76 = w_FA5C;
                    v_C210 = c_4836A;
                } else {
                    v_C210--;
                }

                f_60882(c_48E71, v_C42E);
                w_CFA0 = f_609D8(c_4CAD4);
                if (w_FA5C > w_CFA0) {
                    if (v_C212 < c_4836E)
                        v_C212++;
                } else {
                    v_C212 = 0;
                }

                sw_CF98 = f_601CC(f_60578(w_FB1A, w_FB28), w_FB14);
                u_CFA2.l = f_60774(u_CFA2.l + 0x80000000UL, (uint16)(sw_CF98 + 0x8000), (uint16)c_482BA << 8) + 0x80000000UL;
                sw_CF9A = u_CFA2.w.hi;
                if (sw_CF9A < sw_CF9E) {
                    if (v_C211 < c_4836D)
                        v_C211++;
                } else {
                    v_C211 = 0;
                }

                if (w_FA5C > c_48806 && (v_C212 == c_4836E || (sw_CF96 > sw_CF9C && v_C211 == c_4836D)))
                    b_FD7C_9 = 1;
                else
                    b_FD7C_9 = 0;

                if (b_FD84_6 || b_FD06_7 || b_FD06_12 || (FMON(FLT_DMTL_0 - 1).st & 0x10) ||
                    b_FD84_4 || b_FD88_13 || (b_FD42_0 && b_FD8C_12) ||
                    b_FD5C_7 || b_FD90_10 || b_FD92_7 ||
                    b_FD8A_14 || b_FD8A_15 || b_FD8C_0 ||
                    b_FD84_2 || b_FD84_3 || v_C309 == 3) {
                    v_C1FD = (sint8)0xD8;
                } else {
                    if (v_C20A != 1) {
                        if (v_C202 < c_48384)
                            v_C1FD = (sint8)0xD0;
                        else if (v_C203 > c_48184)
                            v_C1FD = (sint8)0xC8;
                        else if (w_FA36 < c_484A6)
                            v_C1FD = (sint8)0xC0;
                        else if (v_C425 < c_48382 || v_C425 > c_48380)
                            v_C1FD = (sint8)0xE8;
                        else if (v_C424 < c_483C6 || v_C424 > c_483BA)
                            v_C1FD = (sint8)0xE0;
                    }
                    if (v_C1FD >= (sint8)0xEA) {
                        if (v_C20A != 1 || v_C422 < DMTL_VLIM) {
                            if (v_C20A == 1) {
                                w_CF7E++;
                            } else {
#if SW_GEN >= 0x0110AB
                                if (b_FD22_14) {
                                    f_60882(c_48C7A, v_C442);
                                    w_CF84 = f_609D8(c_4B3BA);
                                    if (w_CFA6 > w_CF84)
                                        b_FD7C_11 = 1;
                                    else
                                        b_FD7C_11 = 0;
                                } else {
                                    b_FD7C_11 = 0;
                                }
                                if (v_C1FD >= 0x10) {
                                    if (v_C442 > c_4842A || b_FD7C_11 ||
                                        v_C422 > DMTL_VLIM || w_CF7E >= c_48734 || b_FD7C_9)
#else
                                if (b_FD22_14) {
                                    f_60882(c_48C7A, v_C442);
                                    w_CF84 = f_609D8(c_4B3BA);
                                } else {
                                    w_CF84 = 0xFFFF;
                                }
                                if (v_C1FD >= 0x10) {
                                    if (v_C442 > c_4842A || w_CFA6 > w_CF84 ||
                                        v_C422 > DMTL_VLIM || w_CF7E >= c_48734 || b_FD7C_9)
#endif
                                        f_19836();
                                    else
                                        w_CF7E++;
                                }
                            }

                            switch (v_C1FD) {
                            case 0x00:
                                if ((sint16)((uint16)v_C17F - (uint16)v_C187) < (sint16)((uint16)c_483B1 - 0x0040)) {
                                    v_C1FD = (sint8)0xDC;
                                } else if (v_C200 != 7 || w_E252 != 0) {
                                    v_C201 = 0x10;
                                    v_C1FD = 0x08;
                                } else if ((b_FD1A_14 || (sb_C37A >= sc_48855 && sb_C37A < sc_48854) || v_C202 < c_48383) &&
                                           v_C442 <= c_4842A &&
#if SW_GEN >= 0x0110AB
                                    !b_FD7C_11 &&
#else
                                    w_CFA6 <= w_CF84 &&
#endif
                                           w_F970 >= c_4876C && !b_FD54_11 && !b_FD7C_9) {
                                    w_CF6C = w_F972;
                                    w_CF5C = 0;
                                    v_C1FD = 0x10;
                                    b_FD7C_6 = 1;
                                    v_C200 = 0;
                                    w_CF82 = 0;
                                }
                                break;

                            case 0x08:
                                if (b_FD84_10 || b_FD84_11 || b_FD84_12 ||
                                    b_FD86_1 || b_FD86_2 || b_FD86_3 ||
                                    b_FD84_15 || b_FD86_0 ||
                                    b_FD84_13 || b_FD84_14 ||
                                    b_FD86_4 || b_FD86_6) {
                                    v_C1FD = (sint8)0xD8;
                                } else if (v_C200 == 7 && w_CF80 > c_487A8 &&
                                           (b_FD7C_6 || (b_FD7C_5 && b_FD50_2)) &&
                                           v_C442 < c_4842A &&
#if SW_GEN >= 0x0110AB
                                    !b_FD7C_11 &&
#else
                                    w_CFA6 <= w_CF84 &&
#endif
                                    !b_FD54_11 && !b_FD7C_9) {
                                    b_FD7C_6 = 1;
                                    if (w_E252 == 0) {
                                        w_CF7E = 0;
                                        v_C200 = 0;
                                        w_CF82 = 0;
                                        switch (v_C201) {
                                        case 0x10:
                                        case 0x18:
                                        case 0x20:
                                            v_C1FD = 0x10;
                                            w_CF6C = w_F972;
                                            w_CF5C = 0;
                                            break;
                                        case 0x28:
                                            v_C1FD = 0x28;
                                            b_FD7C_0 = 1;
                                            w_CF6C = w_F972;
                                            break;
                                        case 0x30:
                                        case 0x38:
                                        case 0x40:
                                            v_C1FD = 0x30;
                                            w_CF5E = c_487B2;
                                            w_CF68 = 0;
                                            v_C209 = 0;
                                            w_CF6C = w_F970;
                                            b_FD7C_9 = 0;
                                            b_FD7C_0 = 1;
                                            break;
#if SW_GEN >= 0x0110AB
                                        default:
                                            b_FD50_13 = 1;
                                            b_FD7C_6 = 0;
                                            b_FD7C_0 = 0;
                                            v_C1FD = (sint8)0xB8;
                                            break;
#endif
                                        }
                                    } else {
                                        v_C1FD = 0x0C;
                                    }
                                } else if (b_FD7C_6) {
                                    b_FD7C_6 = 0;
                                    w_CF80 = 0;
                                    v_C203++;
                                    b_FD50_13 = 1;
                                } else {
                                    w_CF80++;
                                    if (w_CF80 < 1)
                                        w_CF80 = 0xFFFF;
                                }
                                break;

                            case 0x0C:
                                if (b_FD50_8) {
                                    v_C1FD = 0x08;
                                } else {
                                    if ((v_E56D & 0x3F) || (w_FC3A & 0x1FFF)) {
                                        w_E252 = 0;
                                    } else {
                                        w_E242 = f_170C8();
                                        f_60882(c_48A1F, v_C42E);
                                        f_608CA(c_48A2A, v_C1CC);
                                        w_E24C = f_6034A(f_60174(w_E242, (sint16)sb_E5C4 << 4), f_60AA4(c_4C0FA));
                                    }
                                    f_16FCE(0);
                                    f_16898();
#if SW_GEN < 0x0110AB
                                    if (b_FD76_10)
                                        w_E252 = (uint16)v_C1D1 << 4;
#endif
                                    if (w_CF82 < c_48464) {
                                        if (f_60220(w_FA38, w_E064) >= c_48700) {
                                            if (b_FD54_11) {
                                                w_CF82 += (uint16)w_E252 / 0x0140U;
                                                if ((uint16)w_E252 / 0x0140U > w_CF82)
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
                                        r9_pwm = (uint16)v_C1D1 << 4;
                                    } else {
                                        f_60916(c_494DE, w_E252);
                                        r9_pwm = f_609D8(c_4C0F0);
                                        f_60882(c_48C87, v_C422);
                                        r9_pwm = f_60174(r9_pwm, (sint16)(f_609D8(c_4C1EA) - 0x0800));
                                    }
                                    if (r9_pwm > 0x0FD6)
                                        r9_pwm = 0x0FD6;
                                    if (r9_pwm >= DMTL_PWM_MIN && b_FD26_0)
                                        w_FC84 = (uint16)(((uint32)(uint16)(r9_pwm << 4) * 0x61A8U) >> 16);
                                    else
                                        w_FC84 = (uint16)(((uint32)0x61A8U * 0x028FU) >> 16);
#else
                                    f_60916(c_494DE, w_E252);
                                    r9_pwm = f_609D8(c_4C0F0);
                                    f_60882(c_48C87, v_C422);
                                    r9_pwm = f_60174(r9_pwm, (sint16)(f_609D8(c_4C1EA) - 0x0800));
                                    if (r9_pwm > 0x0FFF)
                                        r9_pwm = 0x0FFF;
                                    if (r9_pwm >= 0x20 && b_FD26_0)
                                        w25_FB60 = (uint16)(((uint32)(uint16)(r9_pwm << 4) * 0x61A8U) >> 16);
                                    else
                                        w25_FB60 = (uint16)(((uint32)0x61A8U * 0x0200U) >> 16);
#endif
                                }
                                break;

                            case 0x10:
                                if ((uint16)(w_F972 - w_CF6C) > c_48754) {
                                    if (w_CF5C > c_48752) {
                                        if (v_C205 == 1 || v_C20A == 1) {
                                            v_C206 = v_FA45;
                                            v_C207 = v_C42E;
                                            v_C208 = v_C425;
                                            v_C1FD = (sint8)0xF8;
                                            v_C205 = 1;
                                        } else {
                                            v_C205 = 1;
                                            f_19836();
                                        }
                                    } else {
                                        w_CF5E = c_48756 + 1;
                                        b_FD7C_0 = 1;
                                        w_CF64 = 0;
                                        w_CF70 = 0;
                                        w_CF68 = 0;
                                        w_CF6A = 0;
                                        w_CF64 = 0;
                                        v_F8F6 = c_4836F;
                                        v_C1FD = 0x18;
                                    }
                                }
                                break;

                            case 0x18:
                                if (w_CF64 != w_CF70) {
                                    if (w_CF64 == w_CF6A) {
                                        w_CF60 = 0xFFFF;
                                        w_CF5E = 0xFFFF;
                                        v_C209 = 0;
                                        v_C1FD = 0x20;
                                    } else if (w_CF68 == 0 || v_C20A == 1) {
                                        if (v_C209 DMTL_CNT_CMP c_481DE) {
                                            v_C205 = 2;
                                            v_C206 = v_FA45;
                                            v_C207 = v_C42E;
                                            v_C208 = v_C425;
                                            v_C209 = 0;
                                            v_C1FD = (sint8)0xF8;
                                        } else {
                                            v_C209++;
                                            w_CF6A = w_CF70 = w_CF64;
                                        }
                                    } else if (f_60220(w_FA38, w_E064) < c_48700) {
                                        b_FD7C_0 = 0;
                                        if (v_F8F6 != 0)
                                            v_F8F6--;
                                        else
                                            f_19836();
                                    } else {
                                        w_CF68 = 0;
                                        w_CF6A = w_CF70 = w_CF64;
                                        b_FD7C_0 = 1;
                                        v_F8F6 = c_4836F;
                                    }
                                } else if (!b_FDA0_15) {
                                    w_CF60 = 0xFFFF;
                                    w_CF5E = 0xFFFF;
                                    v_C209 = 0;
                                    v_C1FD = 0x20;
                                }
                                break;

                            case 0x20:
                                if (w_CF60 < 0xFFFF) {
                                    w_CF70 = w_CF64;
                                    w_CF66 = 0;
                                    w_CF6E = 0;
                                    w_CF68 = 0;
                                    w_CF6C = w_F972;
                                    v_C1FD = 0x28;
                                } else if ((uint16)(w_F972 - w_CF7C) >= c_487AA) {
                                    if (v_C205 == 3 || v_C20A == 1) {
                                        v_C206 = v_FA45;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
#if SW_GEN >= 0x0110AB
                                        v_C205 = 3;
#else
                                        (void)(v_C205 == 3 ? 1 : 0);
#endif
                                    } else {
                                        v_C205 = 3;
                                        f_19836();
                                    }
                                }
                                break;

                            case 0x28:
                                if ((v_C442 > c_483F5 && v_C20A != 1) || c_48175 == 0) {
                                    v_C1FD = 0x30;
                                    w_CF5E = c_487B2;
                                    w_CF68 = 0;
                                    v_C209 = 0;
                                    w_CF6C = w_F970;
                                    b_FD7C_9 = 0;
                                } else if (w_CF68 > 0 && v_C20A != 1) {
                                    v_C1FD = 0x30;
                                    w_CF5E = c_487B2;
                                    w_CF68 = 0;
                                    v_C209 = 0;
                                    w_CF6C = w_F970;
                                    b_FD7C_9 = 0;
                                } else if (w_CF64 != w_CF70) {
                                    if (w_CF64 == w_CF6A) {
                                        w_CF70 = w_CF64;
                                    } else {
                                        v_C205 = 2;
                                        v_C206 = v_FA45;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
                                    }
                                } else if (w_CF66 != w_CF6E) {
                                    w_CF6E = w_CF66;
                                    if (c_48175 <= w_CF66) {
                                        b_FD7C_7 = 1;
                                        v_C1FD = 0x30;
                                        w_CF5E = c_487B2;
                                        w_CF68 = 0;
                                        v_C209 = 0;
                                        w_CF6C = w_F970;
                                        b_FD7C_9 = 0;
                                    } else if (w_CF60 > c_48778) {
                                        v_C205 = 4;
                                        v_C207 = v_C42E;
                                        v_C208 = v_C425;
                                        v_C1FD = (sint8)0xF8;
                                    } else {
                                        w_CF6C = w_F972;
                                    }
                                } else if ((uint16)(w_F972 - w_CF6C) > c_48778) {
                                    v_C205 = 4;
                                    v_C207 = v_C42E;
                                    v_C208 = v_C425;
                                    v_C1FD = (sint8)0xF8;
                                }
                                break;

                            case 0x30:
                                if (c_48176 < w_CF68 && v_C20A != 1) {
                                    f_19836();
                                    b_FD7C_8 = 0;
                                } else {
                                    if (v_C20A != 1)
                                        r8_lim = f_601AE(c_48740, f_60362(w_CF68, c_487B2, 10));
                                    else
                                        r8_lim = c_48740;
                                    if ((uint16)(w_F970 - w_CF6C) >= r8_lim) {
                                        w_CF5E = 0xFFFF;
                                        w_CF70 = w_CF64;
                                        w_CF68 = 0;
                                        w_CF6C = w_F970;
                                        w_CF66 = 0;
                                        w_CF6E = 0;
                                        v_C1FD = 0x38;
                                    } else if (w_CF64 != w_CF70) {
                                        if (w_CF64 == w_CF6A) {
                                            w_CF70 = w_CF64;
                                            b_FD7C_8 = 0;
                                        } else if (b_FD7C_8 && v_C20A != 1) {
                                            f_19836();
                                            b_FD7C_8 = 0;
                                        } else {
                                            AD_DMTL_ABORT_CNT2();
                                        }
                                    }
                                }
                                break;

                            case 0x38:
                                if (w_CF68 > 0 && v_C20A != 1) {
                                    f_19836();
                                } else if ((uint16)(w_F970 - w_CF6C) >= c_4876E) {
                                    w_CF70 = w_CF64;
                                    w_CF72 = 0;
                                    v_C1FF = 0;
                                    w_CF6E = w_CF66;
                                    w_CF6C = w_F972;
                                    v_C1FD = 0x40;
                                } else if (w_CF64 != w_CF70) {
                                    if (w_CF64 == w_CF6A)
                                        w_CF70 = w_CF64;
                                    else
                                        AD_DMTL_ABORT_CNT2();
                                }
                                break;

                            case 0x40:
                                if (w_CF68 > 0 && v_C20A != 1) {
                                    f_19836();
                                } else if (w_CF64 != w_CF70) {
                                    if (w_CF64 == w_CF6A)
                                        w_CF70 = w_CF64;
                                    else
                                        AD_DMTL_ABORT_CNT2();
                                } else if (w_CF66 != w_CF6E) {
                                    w_CF6E = w_CF66;
                                    if (w_CF72 == 0)
                                        w_CF72 = w_CF60;
                                    if (w_CF60 > c_48738 && w_CF66 > 1) {
                                        v_C1FD = (sint8)0xF0;
                                        v_C1FE = (uint8)((uint16)c_48738 / 10U);
#if SW_GEN >= 0x0110AB
                                        w_CF60 = c_48738;
                                        w_dmtl_cf02 = c_48738;
                                        v_C404 = 1;
#endif
                                    } else {
                                        f_60916(c_4972A, w_CF72);
                                        if (f_60000((sint16)(w_CF72 - w_CF60)) > f_60BEA(c_4CCFE)) {
                                            w_CF72 = w_CF60;
                                            v_C1FF = 1;
                                            w_CF6C = w_F972;
                                        } else {
                                            v_C1FF++;
                                            if (f_60BDE(c_4F3D7) <= v_C1FF) {
                                                w_dmtl_cf02 = w_CF72;
#if SW_GEN >= 0x0110AB
                                                v_C404 = 2;
#endif
                                                if (w_dmtl_cf02 <= c_48776) {
                                                    v_C205 = 5;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else if (w_dmtl_cf02 <= c_4877A) {
                                                    v_C205 = 6;
                                                    v_C207 = v_C42E;
                                                    v_C208 = v_C425;
                                                    v_C1FD = (sint8)0xF8;
                                                } else {
                                                    v_C1FD = (sint8)0xF0;
#if SW_GEN < 0x0110AB
                                                    v_C1FE = (uint8)((uint16)c_48738 / 10U);
#endif
                                                }
                                            } else {
                                                w_CF6C = w_F972;
                                            }
                                        }
                                    }
                                } else {
#if SW_GEN >= 0x0110AB
                                    w_CF7A = w_F972 - w_CF6C;
                                    if (w_CF7A > c_48738) {
                                        v_C1FD = (sint8)0xF0;
                                        v_C1FE = (uint8)((uint16)c_48738 / 10U);
                                        w_CF60 = c_48738;
                                        w_dmtl_cf02 = c_48738;
                                        v_C404 = 3;
                                    }
#else
                                    if ((uint16)(w_F972 - w_CF6C) > c_48738) {
                                        v_C1FD = (sint8)0xF0;
                                        v_C1FE = (uint8)((uint16)c_48738 / 10U);
                                    }
#endif
                                }
                                break;

#if SW_GEN >= 0x0110AB
                            default:
                                b_FD50_13 = 1;
                                b_FD7C_6 = 0;
                                b_FD7C_0 = 0;
                                v_C1FD = (sint8)0xB8;
                                break;
#endif
                            }
                        }
                    }
                }

                if (v_C1FD <= (sint8)0xF8) {
                    b_FD50_13 = 1;
                    b_FD7C_6 = 0;
                    b_FD7C_0 = 0;
                    if (v_C20A == 1) {
                        v_C20C = v_C1FE;
                        w_CF62 = w_CF7E;
                        v_C20B = (uint8)v_C1FD;
                        v_C20A = 2;
                    }
                }
            }

#if SW_GEN >= 0x0110AB
            if (v_C1FD == (sint8)0xF0) {
                FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                w_D018 &= 0x47FF;
                w_D01A &= 0xFFFE;
                if (b_FD7C_7) {
                    FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                    w_D018 &= 0xBFFF;
                }
                v_C2D1++;
                if (v_C404 != 0) {
                    switch (v_C404) {
                    case 1:
                        w_CEF2 = w_CF60;
                        break;
                    case 2:
                        w_CEF2 = w_dmtl_cf02;
                        break;
                    case 3:
                        w_CEF2 = w_CF7A;
                        break;
                    default:
                        w_CEF2 = 0;
                        break;
                    }
                    w_CEF4 = c_4877A;
                }
            } else if (v_C1FD == (sint8)0xF8) {
                if (v_C202 != 0xFF || v_C20A == 2) {
                    if ((c_48384 < v_C202 && v_C202 < c_48383) || v_C20A == 2) {
                        if (v_C205 == 1) {
                            fmon_fault_type = 2;
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            w_D004 &= 0x0FFF;
                            w_D006 &= 0xFFFE;
                            v_C404 = 4;
                        } else {
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            w_D018 &= 0xF7FF;
                            if (v_C205 == 2) {
                                fmon_fault_type = 4;
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                w_D004 &= 0x1FFF;
                                w_D006 &= 0xFFFE;
                                v_C404 = 4;
                            } else {
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                w_D018 &= 0xEFFF;
                                if (v_C205 == 3) {
                                    fmon_fault_type = 8;
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    w_D004 &= 0x3FFF;
                                    w_D006 &= 0xFFFE;
                                    v_C404 = 4;
                                } else {
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    w_D018 &= 0xDFFF;
                                    if (v_C205 == 4) {
                                        fmon_fault_type = 8;
                                        FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                        w_D004 &= 0x7FFF;
                                        w_D006 &= 0xFFFE;
                                        v_C404 = 4;
                                    } else {
                                        if (b_FD7C_7) {
                                            FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                            w_D018 &= 0xBFFF;
                                        }
                                        if (v_C205 == 5) {
                                            FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                            w_D01A &= 0xFFFE;
                                            fmon_fault_type = 4;
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                        } else {
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                            w_D018 &= 0x7FFF;
                                            fmon_fault_type = 8;
                                            FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                        }
                                    }
                                }
                            }
                        }
                        v_C1FD = (sint8)0xEC;
                        if (v_C20A == 2)
                            v_C20B = 0xEC;
                        v_C2D1++;
                        if (v_C404 != 0) {
                            switch (v_C404) {
                            case 1:
                                w_CEF2 = w_CF60;
                                break;
                            case 2:
                                w_CEF2 = w_dmtl_cf02;
                                break;
                            case 3:
                                w_CEF2 = w_CF7A;
                                break;
                            default:
                                w_CEF2 = 0;
                                break;
                            }
                            w_CEF4 = c_4877A;
                        }
                    } else {
                        v_C1FD = (sint8)0xEA;
                    }
                }
            }
        } else {
            f_197E0();
        }
    } else if (v_C1FD <= (sint8)0xEA) {
        w_D004 &= 0x07FF;
        w_D006 &= 0xFFFE;
    }
#else
            if (v_C1FD == (sint8)0xF0) {
                FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                w_D018 &= 0x8FFF;
                w_D01A &= 0xFFFC;
                if (!b_FD7C_7)
                    goto L_dmtl25_inc;
                if (!b_FD26_0)
                    goto L_dmtl25_clr;
                fmon_report(FMON_REC(FLT_DMTL_3), fl_52998);
                b_FD94_0 = b_FD82_6;
                if (FMON(FLT_DMTL_3).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_DMTL_3);
                goto L_dmtl25_mask;
            } else if (v_C1FD == (sint8)0xF8) {
                if (v_C202 != 0xFF || v_C20A == 2) {
                    if ((c_48384 < v_C202 && v_C202 < c_48383) || v_C20A == 2) {
                        if (v_C205 == 1) {
                            fmon_fault_type = 2;
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            if (b25_FD12_0) FMON(FLT_DMTL_0).st |= 0x80;
                            w_D004 &= 0x1FFF;
                            w_D006 &= 0xFFFC;
                        } else {
                            FLT_REPORT(FLT_DMTL_0, fl_52968, b_FD92_13)
                            w_D018 &= 0xEFFF;
                            if (v_C205 == 2) {
                                fmon_fault_type = 4;
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                if (b25_FD12_0) FMON(FLT_DMTL_1).st |= 0x80;
                                w_D004 &= 0x3FFF;
                                w_D006 &= 0xFFFC;
                            } else {
                                FLT_REPORT(FLT_DMTL_1, fl_52978, b_FD92_14)
                                w_D018 &= 0xDFFF;
                                if (v_C205 == 3) {
                                    fmon_fault_type = 8;
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    if (b25_FD12_0) FMON(FLT_DMTL_2).st |= 0x80;
                                    w_D004 &= 0x7FFF;
                                    w_D006 &= 0xFFFC;
                                } else {
                                    FLT_REPORT(FLT_DMTL_2, fl_52988, b_FD92_15)
                                    w_D018 &= 0xBFFF;
                                    if (v_C205 == 4) {
                                        fmon_fault_type = 8;
                                        FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                        if (b25_FD12_0) FMON(FLT_DMTL_3).st |= 0x80;
                                        w_D006 &= 0xFFFC;
                                    } else {
                                        if (b_FD7C_7) {
                                            FLT_REPORT(FLT_DMTL_3, fl_52998, b_FD94_0)
                                            w_D018 &= 0x7FFF;
                                        }
                                        if (v_C205 == 5) {
                                            FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                            w_D01A &= 0xFFFD;
                                            fmon_fault_type = 4;
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                            if (b25_FD12_0) FMON(FLT_DMTL_4).st |= 0x80;
                                        } else {
                                            FLT_REPORT(FLT_DMTL_4, fl_529A8, b_FD94_1)
                                            w_D01A &= 0xFFFE;
                                            fmon_fault_type = 8;
                                            FLT_REPORT(FLT_DMTL_5, fl_529B8, b_FD94_2)
                                            if (b25_FD12_0) FMON(FLT_DMTL_5).st |= 0x80;
                                        }
                                    }
                                }
                            }
                        }
                        v_C2D1++;
                        v_C1FD = (sint8)0xEC;
                        if (v_C20A == 2)
                            v_C20B = 0xEC;
                    } else {
                        v_C1FD = (sint8)0xEA;
                    }
                }
            }
        } else {
            f_197E0();
        }
    }
    return;
L_dmtl25_clr:
    fmon_fault_type = 0;
L_dmtl25_mask:
    w_D018 &= 0x7FFF;
L_dmtl25_inc:
    v_C2D1++;
#endif
}
#endif
