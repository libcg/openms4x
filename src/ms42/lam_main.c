/*
 * lambda_main.c - MS42 per-bank lambda / O2 main coordinator (f_303F6)
 */
#include "ms42.h"


struct w_pair { uint16 lo; uint16 hi; };
union u32_pair { unsigned long u32; struct w_pair w; };
struct b_pair { uint8 lo; uint8 hi; };
union u16_pair { uint16 u16; struct b_pair b; };

struct lam_main_bank {
    uint8  pad00[0x02];
    uint16 f02;             /* +0x02 -> w_FD36 */
    uint16 f04;             /* +0x04 -> w_FD38 */
    uint8  pad06[0x18];
    uint16 f1e;             /* +0x1E */
    uint8  pad20[0x08];
    uint16 f28;             /* +0x28 */
    uint8  pad2a[0x4E];
    uint16 f78;             /* +0x78 */
    long f7a;             /* +0x7A */
#if SW_GEN >= 0x0110AB
    uint16 f7e;             /* +0x7E */
    uint8  pad80[0x08];
#else
    long   f7e;             /* +0x7E */
    uint8  pad82[0x06];
#endif
    uint16 f88;             /* +0x88 */
    union u32_pair f8a;           /* +0x8A */
#if SW_GEN >= 0x0110AB
    uint8  pad8e[0x3C];
    uint8  fca;             /* +0xCA */
    uint8  padcb;
    union u16_pair fcc;           /* +0xCC */
    uint8  padce[0x03];
    uint8  fd1;             /* +0xD1 */
    uint8  padd2[0x02];
    uint8  fd4;             /* +0xD4 */
    uint8  padd5[0x06];
    uint8  fdb;             /* +0xDB */
    uint8  paddc;
    uint8  fdd;             /* +0xDD */
    uint8  padde[0x0C];
#else
    uint8  pad8e[0x31];
    uint8  fca;             /* +0xBF */
    union u16_pair fcc;           /* +0xC0 */
    uint8  padc2[0x03];
    uint8  fd1;             /* +0xC5 */
    uint8  padc6[0x02];
    uint8  fd4;             /* +0xC8 */
    uint8  padc9[0x03];
    uint8  fdb;             /* +0xCC */
    uint8  padcd;
    uint8  fdd;             /* +0xCE */
    uint8  padcf[0x03];
#endif
};

/* Bank structs */
extern struct lam_main_bank s_E33A;
extern struct lam_main_bank s_E424;

/* Active bank pointers & misc RAM */
extern struct lam_main_bank *p_E50E;
extern struct lam_main_bank *p_FB3C;
extern uint8  v_E516;
extern uint8  v_E3F1, v_E3F2, v_E3FC;
extern uint8  v_E4DB, v_E4DC, v_E4E6;
extern uint16 w_CF3A, w_CF44;
extern uint16 w_FD36, w_FD38;

extern union u32_pair u_E51A;
extern union u32_pair u_E51E;
extern uint16 w_FA22, w_FA48;
extern volatile uint16 w_FA44;
extern uint8  v_FA45;
extern uint8  v_C1BF, v_C424, v_C42E;
extern uint8  v_C7C8, v_C834;
extern uint16 w_E1D8, w_E51E;
extern volatile uint16 w_E520;
extern uint16 w_E20C, w_E20E, w_E210;
extern uint16 w_E214, w_E216, w_E21A, w_E21C, w_E222;

/* Calibration scalars & tables */
extern const uint8  c_4826C, c_48274, c_48275, c_483C5;
extern const uint16 k_4860C, k_48610, k_48632, k_48636, k_4863A, k_48642;
extern const uint16 k_48684, k_48686;
extern const sint32 k_4886C, k_48870;
extern const uint8  c_48CB9[], c_48E7E[], c_48E83[], c_491F8[];
extern const uint8  c_49BF2[], c_4AF84[], c_4B63E[], c_4B856[];
extern const uint8  c_4E8B1[];

/* Bit flags */
extern bit b_FD06_7, b_FD06_12;
extern bit b_FD0A_10, b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD0C_4;
extern bit b_FD14_12;
extern bit b_FD22_10;
extern bit b_FD26_0;
extern bit b_FD36_0, b_FD36_2, b_FD36_3, b_FD36_6, b_FD36_14;
extern bit b_FD38_1, b_FD38_2, b_FD38_3, b_FD38_4, b_FD38_8, b_FD38_9;
extern bit b_FD3C_0, b_FD3C_4;
extern bit b_FD42_3;
extern bit b_FD4C_2, b_FD4C_5, b_FD4C_9, b_FD4C_10;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD84_2, b_FD84_3, b_FD84_6, b_FD84_10, b_FD84_11, b_FD84_12;
extern bit b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_6, b_FD86_8, b_FD86_10;
extern bit b_FD88_13, b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3;
extern bit b_FD8E_11, b_FD8E_13, b_FD8E_14, b_FD8E_15;
extern bit b_FD94_4;
extern bit b_FD98_2;

/* Callees */
extern void   f_328D6(uint8 val, struct lam_main_bank *p);
extern void   f_32EDE(struct lam_main_bank *p);
extern void   f_32EBA(struct lam_main_bank *p);
extern void   f_32802(struct lam_main_bank *p);
extern uint8  f_30F56(struct lam_main_bank *p);
extern void   f_338D2(struct lam_main_bank *p);
extern void   f_33B82(struct lam_main_bank *p);
extern void   f_337C6(struct lam_main_bank *p);
extern void   f_33778(struct lam_main_bank *p);
extern void   f_33DEC(struct lam_main_bank *p);
extern void   f_33646(struct lam_main_bank *p, uint16 val);

extern unsigned long f_60774(unsigned long acc, uint16 inp, uint16 k);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_6075C(uint16 acc, uint16 inp, uint16 k);
extern uint8  f_6022C(uint8 a, uint8 b);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern void   f_608CA(const uint8 *tbl, uint8 y);
extern uint8  f_60A0C(const uint8 *map);
extern uint16 f_609D8(const uint8 *map);
extern void   f_60916(const uint8 *tbl, uint16 x);
extern uint16 f_60578(uint16 a, uint16 b);
extern uint16 f_605B4(uint16 a, uint16 b);
extern long f_606F4(uint16 a, uint16 b);
extern long f_60116(long a, long b);

#if SW_GEN < 0x0110AB
extern const uint16 c25_484B4;
extern const sint32 c25_486C6, c25_486CA;
extern const uint8  c25_48894[], c25_4A2BC[], c25_4A2C8[];
extern long f25_2CC5A(long a, uint16 b);
#endif

inline bit lam_rdy(void) { return b_FD36_0 && !b_FD36_2 && !b_FD36_14; }

void f_303F6(void) /* 0110C6: 0x303F6 */
{
    uint16 diff;
    struct lam_main_bank *bp;
    uint16 *cfp;
    uint8 st;

    if (b_FD42_3) {
#if SW_GEN >= 0x0110AB
        if (!b_FD86_4 && !b_FD14_12 && b_FD26_0)
#else
        if (!b_FD86_4 && !b_FD14_12)
#endif
            f_328D6(v_E3F2, &s_E33A);
        else
            v_E3F1 = v_E3F2;

        if (v_E516 == 2) {
#if SW_GEN >= 0x0110AB
            if (!b_FD86_6 && !b_FD14_12 && b_FD26_0)
#else
            if (!b_FD86_6 && !b_FD14_12)
#endif
                f_328D6(v_E4DC, &s_E424);
            else
                v_E4DB = v_E4DC;
        }

        if (!b_FD4C_10)
            v_E3FC = v_E3F1;
        else
            v_E4E6 = v_E4DB;
    }

    if ((b_FD4C_10 = !b_FD4C_10)) {
        p_E50E = &s_E424;
        p_FB3C = &s_E424;
    } else {
        p_E50E = &s_E33A;
        p_FB3C = &s_E33A;
    }

    if (v_E516 != 2 && b_FD4C_10)
        goto done;

    if (b_FD4C_10) {
        bp = &s_E424;
        cfp = &w_CF44;
        w_FD36 = s_E424.f02;
        w_FD38 = s_E424.f04;
    } else {
        bp = &s_E33A;
        cfp = &w_CF3A;
        w_FD36 = s_E33A.f02;
        w_FD38 = s_E33A.f04;
    }

    if (b_FD42_3) {
        b_FD36_3 = lam_rdy();
        b_FD38_1 = 0;

#if SW_GEN >= 0x0110AB
        if (b_FD26_0)
#endif
            f_32EDE(bp);
        f_32EBA(bp);

        if (!b_FD3C_0
            && !(b_FD4C_10 && (b_FD86_1 || b_FD86_2 || b_FD86_3))
            && !(!b_FD4C_10 && (b_FD84_10 || b_FD84_11 || b_FD84_12)))
            f_32802(bp);

        st = f_30F56(bp);

        if (!b_FD4C_10) {
            u_E51A.u32 = f_60774(u_E51A.u32, w_FA22, k_4863A);
            if (f_60204(w_FA22, u_E51A.w.hi) < k_48642) {
                b_FD4C_2 = 1;
            } else {
                b_FD4C_2 = 0;
                u_E51A.w.hi = w_FA22;
                u_E51A.w.lo = 0x8000;
            }

            u_E51E.u32 = f_60774(u_E51E.u32, w_FA44, k_48636);
            diff = f_60204(w_FA44, u_E51E.w.hi);
            if (diff < k_48610) {
                b_FD4C_9 = 1;
            } else {
                b_FD4C_9 = 0;
                w_E520 = w_FA44;
                w_E51E = 0x8000;
            }
        }

        *(uint32 *)&bp->f8a = f_60774(*(uint32 *)&bp->f8a, bp->f1e, k_48632);
        if (f_60204(bp->f1e, bp->f8a.w.hi) < k_4860C) {
            bp->f28 |= 0x1000;
        } else {
            bp->f28 &= 0xEFFF;
            bp->f8a.w.hi = bp->f1e;
            bp->f8a.w.lo = 0x8000;
        }

        if (b_FD38_4) {
#if SW_GEN >= 0x0110AB
            if (b_FD36_6 && bp->fca > c_48274 && v_C1BF == 0) {
                if (b_FD4C_10)
                    b_FD0C_4 = 0;
                else
                    b_FD0C_3 = 0;
                if (!b_FD0C_3 && !b_FD0C_4)
                    w_E20C = 0;
            } else if (w_E20C == 0) {
                b_FD0C_4 = 0;
                b_FD0C_3 = 0;
            }

            if (b_FD36_6 && bp->fca > c_48275) {
                if (b_FD4C_10) {
                    b_FD0C_1 = 0;
                    b_FD0C_0 = 0;
                } else {
                    b_FD0A_14 = 0;
                    b_FD0A_13 = 0;
                }
            } else if (w_E20E >= k_48686) {
                b_FD0C_1 = 0;
                b_FD0A_14 = 0;
                b_FD0C_0 = 0;
                b_FD0A_13 = 0;
            }

            if (b_FD36_6 && bp->fca > c_4826C) {
                if (b_FD4C_10)
                    b_FD0C_2 = 0;
                else
                    b_FD0A_15 = 0;
            } else if (w_E210 >= k_48684) {
                b_FD0C_2 = 0;
                b_FD0A_15 = 0;
            }

            if (b_FD4C_10) {
                if (!b_FD0C_4 && !b_FD0C_1 && !b_FD0C_0 && !b_FD0C_2)
                    b_FD38_4 = 0;
            } else {
                if (!b_FD0C_3 && !b_FD0A_14 && !b_FD0A_13 && !b_FD0A_15)
                    b_FD38_4 = 0;
            }
#else
            if (w_E20E >= w_E210 || bp->fca > c_48274)
                b_FD38_4 = 0;
#endif
        }

        if (b_FD38_8) {
            f_60882(c_48E7E, v_C42E);
            f_608CA(c_48E83, v_FA45);
            bp->fdd = f_60A0C(c_4E8B1);
            bp->fcc.u16 = f_6075C(bp->fcc.u16, (uint16)bp->fca << 8, w_E222);
            bp->fdb = f_6022C(bp->fdd, bp->fcc.b.hi) + 0x80;
            f_60882(c_48CB9, bp->fdb);
            w_E21A = f_609D8(c_4B856) + 0x8000;
            if (b_FD38_9)
                w_E21C = f_609D8(c_4B63E) + 0x8000;
            f_60916(c_491F8, w_FA48);
            w_E214 = f_609D8(c_49BF2);
            if (b_FD38_9)
                w_E216 = f_609D8(c_4AF84);

            if (b_FD0A_10)
                bp->f78 = f_605B4(w_E21A, f_60578(w_E214, bp->f88));
            else
                bp->f78 = 0;

            if (b_FD38_9) {
                *(sint32 *)&bp->f7a = f_60116(f_606F4(w_E21C, w_E216), *(sint32 *)&bp->f7a);
                if (*(sint32 *)&bp->f7a > k_4886C)
                    *(sint32 *)&bp->f7a = k_4886C;
                else if (*(sint32 *)&bp->f7a < k_48870)
                    *(sint32 *)&bp->f7a = k_48870;
#if SW_GEN < 0x0110AB
                f_60882(c25_48894, v_C42E);
                if (f_609D8(c25_4A2C8) <= w_FA44 && f_609D8(c25_4A2BC) >= w_FA44) {
                    bp->f28 |= 0x2000;
                    *(sint32 *)&bp->f7e = f_60116(f25_2CC5A(*(sint32 *)&bp->f7a, c25_484B4),
                                                  *(sint32 *)&bp->f7e);
                    if (*(sint32 *)&bp->f7e > c25_486C6)
                        *(sint32 *)&bp->f7e = c25_486C6;
                    else if (*(sint32 *)&bp->f7e < c25_486CA)
                        *(sint32 *)&bp->f7e = c25_486CA;
                } else {
                    bp->f28 &= 0xDFFF;
                }
            } else {
                *(sint32 *)&bp->f7a = 0;
#endif
            }
        } else {
            bp->f78 = 0;
#if SW_GEN < 0x0110AB
            *(sint32 *)&bp->f7a = 0;
#endif
            if ((b_FD4C_10 && (b_FD86_6 || b_FD86_10))
                || (!b_FD4C_10 && (b_FD86_4 || b_FD86_8)))
#if SW_GEN >= 0x0110AB
                bp->f7e = 0;
#else
                *(sint32 *)&bp->f7e = 0;
#endif
        }

#if SW_GEN >= 0x0110C6
        if (w_E1D8 > 0) {
            w_E1D8--;
            b_FD22_10 = 1;
        } else {
            b_FD22_10 = 0;
        }
#endif

        if (st == 1 && !b_FD14_12) {
#if SW_GEN >= 0x0110C6
            if (!b_FD22_10
                && !(b_FD3C_4 && v_C424 < c_483C5)
                && !b_FD4C_5
                && !b_FD88_14 && !b_FD88_15
                && !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3
                && !(b_FD5C_3 && b_FD5C_2)
                && !b_FD06_12 && !b_FD06_7
                && !b_FD84_2 && !b_FD84_3 && !b_FD84_6
                && !b_FD88_13 && !b_FD94_4
                && !b_FD8E_11 && !b_FD8E_15
                && ((b_FD4C_10 && !b_FD8E_14) || (!b_FD4C_10 && !b_FD8E_13))) {
#else
            if (!b_FD4C_5
                && !(b_FD5C_3 && b_FD5C_2)
                && !b_FD84_6 && !b_FD84_2 && !b_FD06_12
                && !b_FD88_14 && !b_FD88_15
                && !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3
                && !b_FD06_7 && !b_FD88_13 && !b_FD94_4) {
#endif
                f_338D2(bp);
                if (bp == &s_E33A) {
                    if (v_C7C8 & 0x10)
                        b_FD38_2 = 0;
                    else
                        f_33B82(bp);
                } else {
                    if (v_C834 & 0x10)
                        b_FD38_2 = 0;
                    else
                        f_33B82(bp);
                }
            }
#if SW_GEN >= 0x0110C6
            else {
                b_FD38_2 = 0;
            }
#endif

            if (bp->fd1 != bp->fd4) {
                bp->fd4 = bp->fd1;
                f_337C6(bp);
                f_33778(bp);
                f_33DEC(bp);
            }
        } else {
            b_FD38_3 = 0;
#if SW_GEN >= 0x0110C6
            b_FD38_2 = 0;
#endif
        }
    } else {
        f_33646(bp, w_FA22);
    }

    bp->f02 = w_FD36;
    bp->f04 = w_FD38;

done:
    b_FD98_2 = 1;
}

