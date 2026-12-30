/*
 * ews_diag.c - MS42 EWS/tank-level plausibility & fault monitor (f_290A8)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define CFEC_MASK_A  0xFFFB
#define CFEC_MASK_B  0xFFF7
#else
#define CFEC_MASK_A  0xFFFD
#define CFEC_MASK_B  0xFFFB
#endif

#if SW_GEN >= 0x0110AB

extern uint8  v_C62E, v_CA0A, v_CA0B, v_CA14, v_CA16, v_CA17;
extern uint8  v_CA1A, v_CA1B, v_CA1C, v_CA1D, v_CA20, v_E5A3;
extern uint8  v_DFDE, v_DFDF, v_DFE0, v_DFE1, v_DFE2, v_DFF1;
extern uint16 w_CFEC, w_F910, w_F912, w_F96A, w_F9CE, w_F9D0;
extern volatile uint16 w_F968;

extern const uint8  c_481A4, c_481A5, c_481E9, c_481EA, c_48357, c_483A6;
#if SW_GEN >= 0x0110AD
extern const uint16 c_48602;
#else
extern const uint16 c_48602, c_4871A;
#endif
extern const uint8  c_526B8[], c_526C8[];

extern bit b_FD1E_8, b_FD1E_9, b_FD1E_10, b_FD26_0;
extern bit b_FD32_13, b_FD32_14, b_FD82_6, b_FD8E_2, b_FD8E_3;

extern void   f_2490E(uint8 *o, const uint8 *t, uint8 a, uint8 b);  /* 0110C6: 0x2490E */
extern uint16 f_601AE(uint16 a, uint16 b);                          /* 0110C6: 0x601AE */
extern uint16 f_60220(uint16 a, uint16 b);                          /* 0110C6: 0x60220 */
extern uint8  f_6086E(uint8 a, uint16 b, uint16 c);                 /* 0110C6: 0x6086E */
extern void   f_75B9C(void);                                        /* 0110C6: 0x75B9C */

/* Monitor plausibility and update diagnostic fault entries at v_CA0A/v_CA16,
 * latching shadow freeze-frame bytes at v_DFDE..v_DFE2 on threshold hit. */
void f_290A8(void) /* 0110C6: 0x290A8 */
{
    uint8 ok;

    if (b_FD1E_8 && b_FD26_0) {
        if (b_FD32_14) {
            w_F9CE = c_483A6;
            if ((v_CA0A & 4) == 4) {
                v_CA0B = 1;
                if (b_FD26_0) {
                    f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
                    b_FD8E_2 = b_FD82_6;
                    if (v_CA14 & 0x20)
                        w_CFEC &= CFEC_MASK_A;
                } else {
                    v_C62E = 0;
                }
            }
            v_C62E = 8;
            if (b_FD26_0) {
                f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
                b_FD8E_2 = b_FD82_6;
                if (v_CA14 & 0x20)
                    w_CFEC &= CFEC_MASK_A;
            } else {
                v_C62E = 0;
            }
            b_FD32_14 = 0;
            b_FD32_13 = 0;
        } else if (b_FD32_13) {
            w_F9CE = 0;
            if ((v_CA0A & 4) == 4) {
                v_CA0B = 1;
                if (b_FD26_0) {
                    f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
                    b_FD8E_2 = b_FD82_6;
                    if (v_CA14 & 0x20)
                        w_CFEC &= CFEC_MASK_A;
                } else {
                    v_C62E = 0;
                }
            }
            w_F968 = (uint16)v_E5A3 * 100U;
            ok = 0;
            if (w_F968 != 0) {
                if (c_48602 > 300)
                    w_F96A = 300;
                else
                    w_F96A = c_48602;
                if (f_60220(w_F912, w_F96A) < w_F968 &&
                    f_601AE(w_F910, w_F96A) > w_F968)
                    ok = 1;
                else
                    v_C62E = 1;
            } else {
                v_C62E = 2;
            }
            if (b_FD26_0) {
                f_2490E(&v_CA16, c_526C8, c_481A4, c_481E9);
                b_FD8E_3 = b_FD82_6;
                if (v_CA20 & 0x20)
                    w_CFEC &= CFEC_MASK_B;
            } else {
                v_C62E = 0;
            }
            if (b_FD26_0) {
                f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
                b_FD8E_2 = b_FD82_6;
                if (v_CA14 & 0x20)
                    w_CFEC &= CFEC_MASK_A;
            } else {
                v_C62E = 0;
            }
            if (!b_FD8E_3) {
                if (v_CA17 == 0 && ok == 1) {
                    w_F9CE = 0;
                    w_F9D0 = 0;
                    f_75B9C();
                    b_FD1E_8 = 0;
                    b_FD1E_9 = 0;
                    b_FD1E_10 = 0;
                } else {
#if SW_GEN >= 0x0110AD
    #if SW_GEN >= 0x0110AD
                w_F9D0 = f_6086E(c_48357, 1, 100);
#else
                w_F9D0 = c_4871A;
#endif
#else
                    w_F9D0 = c_4871A;
#endif
                    f_75B9C();
                    b_FD1E_8 = 0;
                    b_FD1E_10 = 1;
                    b_FD1E_9 = 0;
                }
            } else if (ok == 0 && v_CA17 == c_481E9) {
                v_DFF1 = 0x5A;
                v_DFDE = v_CA16;
                v_DFDF = v_CA1A;
                v_DFE0 = v_CA1B;
                v_DFE1 = v_CA1C;
                v_DFE2 = v_CA1D;
                w_F9CE = 0;
                w_F9D0 = 0;
                f_75B9C();
                b_FD1E_8 = 0;
                b_FD1E_9 = 0;
                b_FD1E_10 = 0;
            } else {
#if SW_GEN >= 0x0110AD
                w_F9D0 = f_6086E(c_48357, 1, 100);
#else
                w_F9D0 = c_4871A;
#endif
                f_75B9C();
                b_FD1E_8 = 0;
                b_FD1E_10 = 1;
                b_FD1E_9 = 0;
            }
            b_FD32_13 = 0;
        }
    } else {
        w_F9CE = 0;
    }
}

#endif
