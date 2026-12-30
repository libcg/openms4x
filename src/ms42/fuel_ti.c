/* fuel_ti.c - MS42 fuel injection time (ti) calculation. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern bit b_FD02_9;
extern bit b_FD04_10, b_FD04_12;
extern bit b_FD08_7;
extern bit b_FD28_4;
extern bit b_FD30_10;
extern bit b_FD3C_1, b_FD3C_2, b_FD3C_5;
extern bit b_FD40_4, b_FD40_6, b_FD40_7, b_FD40_9, b_FD40_10, b_FD40_11;
extern bit b_FD42_3;
extern bit b_FD48_1, b_FD48_9;
extern bit b_FD4A_7, b_FD4A_8;
extern bit b_FD5A_7;
extern bit b_FD60_1;
extern bit b_FD66_1;
extern bit b_FD70_4;
extern bit b_FDA8_9;

extern uint16 f_60174(uint16 a, sint16 b);              /* 0110C6: 0x60174 */
extern uint16 f_601AE(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern uint16 f_60220(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern uint16 f_6054C(uint16 a, uint16 b);              /* 0110C6: 0x6054C */
extern uint16 f_60578(uint16 a, uint16 b);              /* 0110C6: 0x60578 */
extern uint8  f_60580(uint16 a, uint16 b, sint8 f);     /* 0110C6: 0x60580 */
extern uint16 f_605F6(uint16 a, uint16 b);              /* 0110C6: 0x605F6 */
extern uint16 f_60642(uint16 a, uint16 b);              /* 0110C6: 0x60642 */
extern uint16 f_60658(uint16 a, uint16 b);              /* 0110C6: 0x60658 */
extern uint16 f_6071A(uint16 a, uint16 b, sint16 k);    /* 0110C6: 0x6071A */
extern uint8  f_6086E(uint8 a, uint16 b, uint16 c);     /* 0110C6: 0x6086E */
extern void   f_60882(const void *ax, uint8 v);         /* 0110C6: 0x60882 */
extern void   f_608CA(const void *ax, uint8 v);         /* 0110C6: 0x608CA */
extern void   f_60916(const void *ax, uint16 v);        /* 0110C6: 0x60916 */
extern void   f_6095A(const void *ax, uint16 v);        /* 0110C6: 0x6095A */
extern uint8  f_609A4(const void *tbl);                 /* 0110C6: 0x609A4 */
extern uint8  f_60A0C(const void *map);                 /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(const void *map);                 /* 0110C6: 0x60AA4 */
extern void   f_60B40(const void *ax, uint8 v);         /* 0110C6: 0x60B40 */
extern uint8  f_60BDE(const void *tbl);                 /* 0110C6: 0x60BDE */
extern uint16 f_60BEA(const void *tbl);                 /* 0110C6: 0x60BEA */

extern const uint8  c_48198;                            /* 0110C6: 0x48198 */
extern const uint8  c_48286;                            /* 0110C6: 0x48286 */
extern const uint8  c_482ED;                            /* 0110C6: 0x482ED */
extern const uint16 c_487EC;                            /* 0110C6: 0x487EC */
extern const uint16 c_487EE;                            /* 0110C6: 0x487EE */
extern const uint16 c_487F0;                            /* 0110C6: 0x487F0 */
extern const uint16 c_487F2;                            /* 0110C6: 0x487F2 */

extern const uint8 c_488C8[], c_488E7[], c_488EC[], c_488F3[];
extern const uint8 c_489FE[], c_48A05[], c_48DC5[], c_48DCE[];
extern const uint8 c_48DE1[], c_48DEA[], c_48DF3[], c_48DFA[];
extern const uint8 c_48E10[], c_49094[], c_4909D[], c_490A2[];
extern const uint8 c_49114[], c_4911E[], c_4912C[], c_4913A[];
extern const uint8 c_4914C[], c_491DC[], c_494BA[], c_49520[];
extern const uint8 c_4952E[], c_49586[], c_49594[], c_495A2[], c_495C4[];
extern const uint8 c_52104[]; /* 0110C6: 0x52104 */
extern const uint8 c_4C40A[], c_4C452[], c_4C49E[], c_4C4E6[];
extern const uint8 c_4C52E[], c_4C6AE[], c_4C82E[], c_4CDFA[];
extern const uint8 c_4CE0A[], c_4CE1A[], c_4CF27[], c_4CF37[];
extern const uint8 c_4CF5B[], c_4CFAB[], c_4CFCF[], c_4D01F[];
extern const uint8 c_4D265[], c_4D3BD[], c_4DF57[], c_4DF87[];
extern const uint8 c_4E0FD[], c_4E14D[], c_4E517[], c_4E51D[];
extern const uint8 c_4E523[], c_4E663[], c_4E6C3[], c_4F7A2[], c_4F7AA[];

extern uint8  v_C186, v_C195, v_C196, v_C197, v_C19A;
extern uint8  v_C19E, v_C19F, v_C1A0, v_C1A1, v_C1A2, v_C1A8;
extern sint8  s_C306, s_C307;
extern uint8  v_C345, v_C424, v_C428, v_C42E;
extern uint16 w_CE60, w_CF28, w_CF2C, w_CF2E;
extern uint8  v_D090;
extern uint16 w_E064, w_E1F4, w_E324, w_E326;
extern uint16 w_E32C[];
extern uint16 w_E338, w_E39A, w_E484;
extern uint8  v_E569, v_E56D;
extern sint8  s_E5BB;
extern uint8  v_E5CC[];
extern uint16 w_F968, w_F96A;
extern uint16 w_FA22, w_FA36, w_FA44;
extern uint8  v_FA45;
extern volatile uint16 w_FC2E, w_FC30;
extern uint16 w_FC34, w_FC3A;
extern uint16 w_FC40, w_FC42, w_FC44, w_FC46;
extern uint16 w_FD4A;

struct ti_bank {
    uint8  pad0[0x12];
    uint16 w12;
    uint8  pad1[0x04];
    uint16 w18;
    uint8  pad2[0x46];
    uint16 w60;
    uint16 w62;
    uint16 w64;
};

extern struct ti_bank s_E33A;                           /* 0110C6: 0xE33A */
extern struct ti_bank s_E424;                           /* 0110C6: 0xE424 */

#if SW_GEN < 0x0110AB
extern sint16 s25_C2AE;
extern uint16 w25_C2AC, w25_C2B0, w25_C2B2;
extern const uint8 c25_48369, c25_4836A;
extern const uint8 c25_48E81[];
extern const uint16 c25_4F232[], c25_4F252[];
extern const uint16 c25_4C510[], c25_4C690[];
extern bit b25_FD2E_3, b25_FD36_2, b25_FD48_3, b25_FD48_4;
extern sint16 f_60148(sint16 a, sint16 b);
extern sint16 f_60C38(const uint16 *tab);
extern uint8 f_60904(uint8 v, uint8 lo, uint8 hi);
#endif

/* Fuel injection time (ti) calculation for both banks. */
void f_70192(void)
{
    uint16 ti;
    sint16 tmp;
    struct ti_bank *p;
    uint8  fac8;
    auto uint16 fac;
    auto struct ti_bank *q;
#if SW_GEN >= 0x0110AB
    auto uint16 ti_avg;
#endif

#if SW_GEN < 0x0110AB
    if (b25_FD48_3) {
        w25_C2B2++;
        if (b25_FD48_4) {
            f_60B40(c25_48E81, v_C424);
            if (b25_FD36_2) {
                s25_C2AE = f_60148(s25_C2AE, f_60C38(c25_4F232));
                s25_C2AE = f_60148(s25_C2AE, -(sint16)w25_C2B0);
                b25_FD48_4 = 0;
                w25_C2B2 = 0;
            } else if (b25_FD2E_3) {
                s25_C2AE = f_60148(s25_C2AE, f_60C38(c25_4F252));
                s25_C2AE = f_60148(s25_C2AE, -(sint16)w25_C2B0);
                b25_FD48_4 = 0;
                w25_C2B2 = 0;
            }
        }
        if (w25_C2B2 >= 6) {
            if (b25_FD48_4)
                tmp = c25_4836A;
            else
                tmp = c25_48369;
            if (s25_C2AE < 0) {
                s25_C2AE = s25_C2AE + tmp;
                if (s25_C2AE >= 0) {
                    b25_FD48_3 = 0;
                    s25_C2AE = 0;
                    w25_C2AC = 0;
                }
            } else {
                s25_C2AE -= tmp;
                if (s25_C2AE <= 0) {
                    b25_FD48_3 = 0;
                    s25_C2AE = 0;
                    w25_C2AC = 0;
                }
            }
            w25_C2B2 = 0;
        }
    }
#endif

    if (!b_FD02_9) {
        if (b_FD3C_1) {
            f_60916(c_4952E, w_CF26);
            f_608CA(c_488C8, v_C424);
            v_C195 = f_60A0C(c_4DF87);
            if (b_FD4A_5) {
                f_60882(c_488C8, v_C424);
                fac8 = f_609A4(c_4E523);
            } else {
                fac8 = 0xFF;
            }
            f_60916(c_494BA, w_FA22);
            f_608CA(c_488C8, v_C424);
            ti = f_60578(f_60AA4(c_4C452), (uint16)(v_C195 * fac8));
            if (w_CF26 != 0xFFFF)
                w_CF26++;
            f_60882(c_48E10, (uint8)(w_FA36 >> 8));
            ti = f_60658(ti, (uint16)f_609A4(c_4E517) << 1);
            ti = f_605F6(ti, w_E1F4);
            if (ti < c_487F2)
                ti = c_487F2;
            w_E39E = ti;
            w_E488 = ti;
        } else {
            if (!b_FD66_1) {
                f_60916(c_495A2, w_FA22);
                f_6095A(c_495C4, w_FA44);
#if SW_GEN >= 0x0110AB
                w_E39A = w_E484 = f_60AA4(c_4C82E);
#else
                w_E39A = w_E484 = f_60AA4(c25_4C690);
#endif
            } else if (b_FD3C_2) {
                f_60916(c_4911E, w_FA22);
                f_6095A(c_49594, w_FA44);
                w_E39A = w_E484 = f_6071A(f_60AA4(c_4C49E), f_60AA4(c_4C4E6), s_C306);
            } else {
                f_60916(c_495A2, w_FA22);
                f_6095A(c_495C4, w_FA44);
#if SW_GEN >= 0x0110AB
                w_F968 = f_60AA4(c_4C82E);
                w_E39A = f_6071A(w_F968, f_60AA4(c_4C52E), s_C307);
                w_E484 = f_6071A(w_F968, f_60AA4(c_4C6AE), s_C307);
#else
                w_E39A = f_6071A(f_60AA4(c_4C52E), f_60AA4(c_4C82E), s_C307);
                w_E484 = f_6071A(f_60AA4(c_4C6AE), f_60AA4(c25_4C510), s_C307);
#endif
            }

            b_FD08_7 = 0;
            if (b_FD4A_8) {
                f_60916(c_49520, w_CF28);
                f_608CA(c_488C8, v_C186);
                fac8 = f_60A0C(c_4DF57);
                if (w_CF28 != 0xFFFF) {
                    if (!b_FD3C_5) {
                        f_60882(c_489FE, v_C42E);
                        f_608CA(c_48A05, v_FA45);
                        w_CF28 = f_601AE(w_CF28, f_60A0C(c_4D3BD));
                    } else {
                        w_CF28 = f_601AE(w_CF28, c_48286);
                    }
                }
                if (fac8 == 0) {
                    b_FD4A_8 = 0;
                    w_CF24 = 0;
                } else {
                    tmp = v_C196 * fac8;
                    if (b_FD4A_7)
                        tmp = ((uint16)tmp >> 8) * v_C197;
                    w_CF24 = (uint16)tmp >> 2;
                }
            }

            w_E326 = w_CF24;
            if (v_C345 == 1 && b_FDA8_9)
                w_E326 = f_601AE(w_E326, c_487F0);

            if (b_FD6C_5 || (b_FD6C_4 && b_FD3C_2)) {
                b_FD40_7 = 1;
                f_60882(c_48DC5, v_C42E);
                f_608CA(c_48DCE, v_FA45);
                if (!b_FD3C_2)
                    w_E32A = v_C1A1 * v_C19A;
                else
                    w_E32A = v_C1A2 * v_C19A;
                w_E32A = (f_6054C(f_60A0C(c_4E0FD), w_E32A) << 4) + w_CF2C;
            } else {
                b_FD40_7 = 0;
                if (b_FD4A_6) {
                    f_60882(c_48DE1, v_C42E);
                    f_608CA(c_48DEA, v_FA45);
                    if (!b_FD3C_2)
                        w_E32A = v_C19F * v_C19A;
                    else
                        w_E32A = v_C1A0 * v_C19A;
                    w_E32A = (f_6054C(f_60A0C(c_4E14D), w_E32A) << 4) + w_CF2A;
                } else if (b_FD40_4) {
                    f_60882(c_48DE1, v_C42E);
                    f_608CA(c_48DEA, v_FA45);
                    w_E32A = (f_6054C(f_60A0C(c_4E6C3), v_C19E * v_C19A) << 4) + 0x1000;
                } else {
                    w_E32A = 0x1000;
                }
            }

            w_E326 = f_601AE(w_E326, w_E32A);

            if (b_FD60_1) {
                f_60916(c_49586, w_CE60 + 0x8000);
                w_E326 = f_60174(w_E326, (sint16)(sint8)(f_609A4(c_4E51D) + 0x80) << 4);
            } else if (b_FD40_10) {
                f_60916(c_495A2, w_FA22);
                w_E328 = (uint16)f_609A4(c_4E663) << 4;
            }

            if (!b_FD42_3 && !b_FD40_10) {
                f_60882(c_48DF3, v_C42E);
                f_608CA(c_48DFA, v_FA45);
                tmp = f_60578(f_60AA4(c_4C40A), (uint16)v_C1A8 << 8);
            } else {
                tmp = 0;
            }

            if ((v_E56D & 0x3F) || (w_FC3A & 0x1FFF) || b_FD48_9) {
                f_60B40(c_4909D, v_C42E);
                w_E326 = f_60BEA(c_4CE1A);
                if (b_FD48_1 && c_487EE > w_E326)
                    w_E326 = c_487EE;
                if ((b_FD40_6 || b_FD40_9) && c_487EC > w_E326)
                    w_E326 = c_487EC;
                w_E326 = 0x1000 - w_E326;
                b_FD08_7 = 1;
            } else if (b_FD48_1) {
                w_E326 = 0x1000 - c_487EE;
                b_FD08_7 = 1;
            }

            q = p = &s_E33A;
            for (fac8 = 0; fac8 < 2; fac8++) {
                ti = f_60642(p->w60, f_60220(q->w18, tmp));
                ti = f_60174(ti, q->w12);
                if (b_FD60_1 || b_FD08_7) {
                    fac = w_E326;
                } else if (p->w62 < w_E328) {
                    fac = w_E326 + w_E328;
                } else {
                    fac = p->w62 + w_E326;
                }
                ti = f_60642(ti, fac);
#if SW_GEN < 0x0110AB
                ti = f_60174(ti, s25_C2AE);
#endif
                if (b_FD08_8)
                    ti = f_60174(ti, w_E204);
                ti = f_605F6(ti, w_E1F4);
                if (ti < c_487F2)
                    ti = c_487F2;
                if ((1 << fac8) & w_FD4A) {
                    p->w64 = f_60220(p->w64, w_CF2E);
                    if (ti >= p->w64) {
                        w_FD4A = ~(1 << fac8) & w_FD4A;
                        p->w64 = ti;
                    }
                } else {
                    p->w64 = ti;
                }
                if (b_FD04_10 || b_FD04_12)
                    q = p = &s_E424;
                else
                    p = &s_E424;
            }
        }

        w_FC2E = w_E39E;
        w_FC30 = w_E488;
        ti = (w_FC2E >> 1) + (w_FC30 >> 1);
        w_E324 = f_601AE(ti, w_FC34);

        if (!b_FD28_4) {
            if (b_FD3C_1) {
                v_E568 = 0x3C;
                f_60882(c_488E7, v_C42E);
                f_6095A(c_49114, w_E324);
                tmp = f_60A0C(c_4CF27);
            } else {
                if (v_C42E <= c_482ED) {
                    f_60882(c_488EC, v_C42E);
                    f_608CA(c_488F3, v_D090);
#if SW_GEN >= 0x0110AB
                    v_E568 = f_6086E(f_60A0C(c_4D01F), 0x14, 0x3C);
#else
                    v_E568 = f_60904(f_60A0C(c_4D01F), 0x14, 0x3C);
#endif
                } else {
                    v_E568 = 0x3C;
                }
                if (b_FD3C_2) {
                    f_60916(c_4911E, w_FA22);
                    f_6095A(c_4912C, w_E324);
                    tmp = f_60580(f_60A0C(c_4CF37), f_60A0C(c_4CFAB), s_C306);
                } else {
                    f_60916(c_4913A, w_FA22);
                    f_6095A(c_4914C, w_E324);
                    tmp = f_60580(f_60A0C(c_4CF5B), f_60A0C(c_4CFCF), s_C307);
                }
            }
        } else {
            v_E568 = 0x3C;
            tmp = c_48198;
        }

        tmp += s_E5BB;
#if SW_GEN >= 0x0110AB
        if (tmp < 0)
            v_E569 = 0;
        else if (tmp > 0x72)
            v_E569 = 0x72;
        else
            v_E569 = (uint8)tmp;

        ti_avg = (w_E39A >> 1) + (w_E484 >> 1);
        f_60B40(c_490A2, v_C424);
        w_FC40 = f_60658(ti_avg, (uint16)f_60BDE(c_4F7A2) << 2);
#if SW_GEN >= 0x0110C6
        w_F96A = f_60658(ti_avg, (uint16)f_60BDE(c_4F7AA) << 2);
        f_60916(c_491DC, w_E064);
        w_FC42 = f_60578(w_F96A, (uint16)f_609A4(c_4D265) << 8);
#else
        w_FC42 = f_60658(ti_avg, (uint16)f_60BDE(c_4F7AA) << 2);
#endif
        f_60B40(c_49094, v_C42E);
        w_FC44 = f_60BEA(c_4CE0A);
        w_FC46 = f_60BEA(c_4CDFA);

        if (b_FD08_15 && b_FD5A_7 && !b_FD40_10 && !b_FD40_11) {
            b_FD30_10 = 1;
        } else {
            b_FD30_10 = 0;
            b_FD08_15 = 0;
        }
#else
        if (tmp >= 0) {
            if (tmp > 0x72)
                v_E569 = 0x72;
            else
                v_E569 = (uint8)tmp;
        } else {
            v_E569 = 0;
        }
#endif
    }

    b_FD70_4 = 1;
    _trap(0x62);
    if (!c_52104[v_C428]) {
        w_E338 = f_605F6(w_E39E, (uint16)v_E5CC[v_C428] << 8);
        w_E32C[v_C428] = w_E338;
    } else {
        w_E338 = f_605F6(w_E488, (uint16)v_E5CC[v_C428] << 8);
        w_E32C[v_C428] = w_E338;
    }
}

