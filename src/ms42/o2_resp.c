/*
 * o2_resp.c - MS42 upstream O2 sensor response-time diagnostic (f_15B2A)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define O2RESP_B1_CLR_MASK 0xDFFF
#define O2RESP_B2_CLR_MASK 0xFFBF
#define O2RESP_B1_CFG_OFF  0x1D0
#define O2RESP_B2_CFG_OFF  0x260
#else
#if SW_GEN >= 0x0110AB
#define O2RESP_B1_CLR_MASK 0xEFFF
#define O2RESP_B2_CLR_MASK 0xFFDF
#define O2RESP_B1_CFG_OFF  0x1C0
#define O2RESP_B2_CFG_OFF  0x250
#else
#define O2RESP_B1_CLR_MASK 0xEFFF
#define O2RESP_B2_CLR_MASK 0xFFBF
#define O2RESP_B1_CFG_OFF  0x1C0
#define O2RESP_B2_CFG_OFF  0x260
#endif
#endif

struct o2_resp_st {
    uint8  pad0[0x2A];
    uint16 cnt_up;      /* +0x2A */
    uint16 cnt_dn;      /* +0x2C */
    uint8  pad1[0x1E];
    uint16 avg_up;      /* +0x4C */
    uint16 avg_dn;      /* +0x4E */
    uint16 last_up;     /* +0x50 */
    uint16 last_dn;     /* +0x52 */
    uint16 sum_up;      /* +0x54 */
    uint16 sum_dn;      /* +0x56 */
    uint16 n_up;        /* +0x58 */
    uint16 n_dn;        /* +0x5A */
#if SW_GEN >= 0x0110AB
    uint8  pad2[0x67];
#else
    uint8  pad2[0x5C];
#endif
    uint8  state;       /* +0xC3 */
    uint8  prev_v;      /* +0xC4 */
    uint8  thr_hi;      /* +0xC5 */
    uint8  thr_lo;      /* +0xC6 */
};

#if SW_GEN < 0x0110AB
struct o2_resp_out {
    uint16 pad0[2];
    uint16 up;
    uint16 dn;
    uint16 lim_up;
    uint16 lim_dn;
    uint8  thr_hi;
    uint8  thr_lo;
};
extern struct o2_resp_out v25_CAC6, v25_CAD4;
extern const uint16 c25_48662;
#endif

extern struct o2_resp_st *p_E50E;                   /* 0110C6: 0xE50E */
extern struct o2_resp_st v_E33A;                    /* 0110C6: 0xE33A */
extern struct o2_resp_st v_E424;                    /* 0110C6: 0xE424 */

extern uint8  v_C42E, v_C62E;
extern uint16 w_C40A, w_C40C, w_C40E, w_C410;
extern uint8  v_C412, v_C413;
extern uint16 w_C418, w_C41A, w_C41C, w_C41E;
extern uint8  v_C420, v_C421;
extern uint8  v_C78E[], v_C798, v_C7FA[], v_C804;
extern uint16 w_CEBA, w_CEBC, w_CEC2, w_CEC4;
extern uint16 w_CEDA, w_CEDC, w_CEE2, w_CEE4;
extern uint16 w_CFE4, w_CFE6;
extern uint16 w_D00A[]; /* 0110C6: 0xD00A */
extern uint16 w_FA44;

extern const uint8  c_48272, c_48413;
extern const uint16 c_48600, c_48650, c_48652, c_48800;
extern const uint8  c_48E75[];
extern const uint16 c_49632[];
extern const uint8  c_4E7F1[], c_4E871[];
extern const uint8  c_52198[]; /* 0110C6: 0x52198 */

extern bit b_FD26_0, b_FD38_9, b_FD82_6, b_FD86_13, b_FD88_6;

extern uint8  f_6019E(uint8 a, uint8 b);            /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);          /* 0110C6: 0x601AE */
extern uint8  f_601F8(uint8 a, uint8 b);            /* 0110C6: 0x601F8 */
extern uint16 f_6034A(uint16 a, uint16 b);          /* 0110C6: 0x6034A */
extern uint16 f_60562(uint16 a, uint16 b);          /* 0110C6: 0x60562 */
extern uint16 f_605F6(uint16 a, uint16 b);          /* 0110C6: 0x605F6 */
extern void   f_60882(const uint8 *ax, uint8 v);    /* 0110C6: 0x60882 */
extern void   f_6095A(const uint16 *ax, uint16 v);  /* 0110C6: 0x6095A */
extern uint8  f_60A0C(const uint8 *map);            /* 0110C6: 0x60A0C */
extern void   f_24722(uint8 *rec, const uint8 *cfg);/* 0110C6: 0x24722 */

void f_15B2A(uint8 v_in) /* 0110C6: 0x15B2A */
{
    uint8 v = v_in;
    struct o2_resp_st *p;
#if SW_GEN < 0x0110AB
    struct o2_resp_out *q;
#endif
    uint16 k;

    p = p_E50E;
    switch (p->state) {
    case 2:
        if (v < p->thr_lo) {
            p->cnt_up = 0;
        } else if (p->n_up <= c_48800) {
            if (v > p->thr_hi) {
                f_60882(c_48E75, v_C42E);
                f_6095A(c_49632, w_FA44);
                k = (uint16)f_60A0C(c_4E871) << 8;
                p->last_up = f_6034A(++p->cnt_up, k);
                p->sum_up = f_601AE(p->sum_up, p->last_up);
                p->n_up = p->n_up + 1;
                p->avg_up = p->sum_up / p->n_up;
                p->cnt_dn = 0;
                p->state = 1;
            } else if (f_6019E(v, c_48413) > p->prev_v) {
                p->cnt_up++;
            } else {
                p->cnt_up = 0;
                p->cnt_dn = 0;
                p->state = 0;
            }
        } else {
            p->cnt_up = 0;
            p->state = 0;
        }
        p->prev_v = v;
        break;
    case 1:
        if (v > p->thr_hi) {
            p->cnt_dn = 0;
        } else if (p->n_dn <= c_48800) {
            if (v < p->thr_lo) {
                f_60882(c_48E75, v_C42E);
                f_6095A(c_49632, w_FA44);
                p->last_dn = f_6034A(++p->cnt_dn, (uint16)f_60A0C(c_4E7F1) << 8);
                p->sum_dn = f_601AE(p->sum_dn, p->last_dn);
                p->n_dn = p->n_dn + 1;
                p->avg_dn = p->sum_dn / p->n_dn;
                p->cnt_up = 0;
                p->state = 2;
            } else if (f_601F8(v, c_48413) < p->prev_v) {
                p->cnt_dn++;
            } else {
                p->cnt_dn = 0;
                p->cnt_up = 0;
                p->state = 0;
            }
        } else {
            p->cnt_dn = 0;
            p->state = 0;
        }
        p->prev_v = v;
        break;
    default:
        p->prev_v = v;
        p->cnt_up = 0;
        p->cnt_dn = 0;
        if (v > p->thr_hi)
            p->state = 1;
        else if (v < p->thr_lo)
            p->state = 2;
        break;
    }

    if (p->n_dn > c_48800 && p->n_up > c_48800) {
        b_FD38_9 = 1;
        if (p == &v_E424) {
            p->avg_up = f_605F6(p->avg_up, c_48600);
            p->avg_dn = f_605F6(p->avg_dn, c_48600);
        }
        if (p->avg_up >= c_48652) {
            if (p->avg_dn >= c_48650)
                v_C62E = 2;
            else
                v_C62E = 8;
        } else if (p->avg_dn >= c_48650) {
            v_C62E = 4;
        } else if (p == &v_E33A) {
            w_D00A[1] &= O2RESP_B1_CLR_MASK;
        } else {
            w_D00A[2] &= O2RESP_B2_CLR_MASK;
        }

        if (p == &v_E33A) {
            if (b_FD26_0) {
                f_24722(v_C78E, c_52198 + O2RESP_B1_CFG_OFF);
                b_FD86_13 = b_FD82_6;
                if (v_C798 & 0x20)
                    w_CFE4 &= O2RESP_B1_CLR_MASK;
            } else {
                v_C62E = 0;
            }
#if SW_GEN >= 0x0110AB
            w_C40A = f_60562(p->avg_up, c_48272 >> 1);
            w_C40C = f_60562(p->avg_dn, c_48272 >> 1);
            w_C40E = f_60562(c_48652, c_48272 >> 1);
            w_C410 = f_60562(c_48650, c_48272 >> 1);
            v_C412 = p->thr_hi;
            v_C413 = p->thr_lo;
            w_CEBC = p->avg_up;
            w_CEBA = p->avg_dn;
            w_CEC4 = c_48652;
            w_CEC2 = c_48650;
#endif
        } else {
            if (b_FD26_0) {
                f_24722(v_C7FA, c_52198 + O2RESP_B2_CFG_OFF);
                b_FD88_6 = b_FD82_6;
                if (v_C804 & 0x20)
                    w_CFE6 &= O2RESP_B2_CLR_MASK;
            } else {
                v_C62E = 0;
            }
#if SW_GEN >= 0x0110AB
            w_C418 = f_60562(p->avg_up, c_48272 >> 1);
            w_C41A = f_60562(p->avg_dn, c_48272 >> 1);
            w_C41C = f_60562(c_48652, c_48272 >> 1);
            w_C41E = f_60562(c_48650, c_48272 >> 1);
            v_C420 = p->thr_hi;
            v_C421 = p->thr_lo;
            w_CEDC = p->avg_up;
            w_CEDA = p->avg_dn;
            w_CEE4 = c_48652;
            w_CEE2 = c_48650;
#endif
        }
#if SW_GEN < 0x0110AB
        if (p == &v_E33A)
            q = &v25_CAC6;
        else
            q = &v25_CAD4;
        if (c25_48662 != 0) {
            q->up = f_60562(p->avg_up, c_48272 >> 1);
            q->dn = f_60562(p->avg_dn, c_48272 >> 1);
            q->lim_up = f_60562(c_48652, c_48272 >> 1);
            q->lim_dn = f_60562(c_48650, c_48272 >> 1);
            q->thr_hi = p->thr_hi;
            q->thr_lo = p->thr_lo;
        } else {
            q->up = 0;
            q->dn = 0;
            q->lim_up = 0;
            q->lim_dn = 0;
            q->thr_hi = 0;
            q->thr_lo = 0;
        }
#endif
    }
}

