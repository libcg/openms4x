#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define SSC_DIAG2_CLR_MASK 0xFBFFU
#elif SW_GEN >= 0x0110AB
#define SSC_DIAG2_CLR_MASK 0xFDFFU
#else
#define SSC_DIAG2_CLR_MASK 0xF7FFU
#endif

extern bit b_FD20_1;
extern bit b_FD26_1;
extern bit b_FD32_8;
extern bit b_FD82_6;
extern bit b_FD8C_10;
extern bit b_FD9E_6, b_FD9E_14;
extern bit b_FDAC_0, b_FDAC_1, b_FDAC_2, b_FDAC_3, b_FDAC_4, b_FDAC_5;
extern bit b_FDAE_0, b_FDAE_1, b_FDAE_2, b_FDAE_3, b_FDAE_4, b_FDAE_5;
extern bit b_FDB0_0, b_FDB0_1, b_FDB0_2, b_FDB0_3, b_FDB0_4, b_FDB0_5;

extern uint8  v_C614, v_C623, v_C9B4;
extern uint16 w_CFEA;
extern uint16 w_E1DA;
extern uint8  v_E5AC, v_E5AD, v_E5AE, v_E5AF, v_E5B0;
extern uint16 w_FB50;
extern uint16 w_FDAC, w_FDAE, w_FDB0, w_FDB2;
extern volatile uint16 SSCTIC_FF72;

extern const uint8 c_481C5, c_4820D;

extern uint8 f_6019E(uint8 a, uint8 b);
extern void  f_2482C(uint16 mask);
extern void  f_751DA(void);
extern void  f_7521A(void);

void f_75284(void) /* 0110C6: 0x75284 */
{
    uint16 prev;
    uint16 a;
    uint16 b;
    uint16 inv_ab;

    if (b_FD9E_6 || b_FD9E_14 || v_E5B0 != 0x96U) {
        b_FD20_1 = 1;
        v_C614 = f_6019E(v_C614, c_481C5);
        if (v_C614 >= c_4820D) {
            v_C614 = c_4820D;
            w_E1DA |= 0x0400U;
            f_2482C(0x0400U);
            b_FD8C_10 = b_FD82_6;
            if (v_C9B4 & 0x20)
                w_CFEA &= SSC_DIAG2_CLR_MASK;
        }
        if (b_FD9E_14) {
            f_7521A();
            f_751DA();
            b_FD9E_6 = 0;
        }
        b_FD26_1 = 0;
    } else {
        b_FD20_1 = 0;
        if (v_C614 != 0) {
            v_C614--;
            if (v_C614 == 0) {
                w_E1DA &= 0xFBFFU;
                f_2482C(0x0400U);
                b_FD8C_10 = b_FD82_6;
                if (v_C9B4 & 0x20)
                    w_CFEA &= SSC_DIAG2_CLR_MASK;
            }
        }
        prev = w_FDB2;
        if (b_FD26_1) {
            a = ((v_E5AC | ((uint16)v_E5AE << 8)) & 0x5555U) |
                ((((uint16)v_E5AD << 1) | ((uint16)v_E5AF << 9)) & 0xAAAAU);
            b = v_E5AC >> 1;
            b |= ((uint16)v_E5AE << 7);
            b &= 0x5555U;
            b |= (v_E5AD | ((uint16)v_E5AF << 8)) & 0xAAAAU;
            inv_ab = ~(a & b);
            w_FDAC = (inv_ab & a) | w_FDAC;
            w_FDAE = ~(a | b) | w_FDAE;
            #if SW_GEN >= 0x0110AD
            w_FDB0 = ((uint16)(inv_ab & b) & (w_FB50 & prev)) | w_FDB0;
#else
            w_FDB0 = ((uint16)(inv_ab & b) & (w_FB50 | prev)) | w_FDB0;
#endif
        } else {
            b_FD26_1 = 1;
        }
        w_FB50 = prev;
    }
    w_FDB2 |= 0xFFFFU;
    prev = 0;
    if (b_FDAE_3 || b_FDAC_3 || b_FDB0_3)
        prev = 1;
    if (b_FDAE_0 || b_FDAC_0 || b_FDB0_0)
        prev |= 2;
    if (b_FDAE_5 || b_FDAC_5 || b_FDB0_5)
        prev |= 4;
    if (b_FDAE_4 || b_FDAC_4 || b_FDB0_4)
        prev |= 8;
    if (b_FDAE_1 || b_FDAC_1 || b_FDB0_1)
        prev |= 0x10;
    if (b_FDAE_2 || b_FDAC_2 || b_FDB0_2)
        prev |= 0x20;
    v_C623 |= (uint8)prev;
    b_FD9E_14 = 1;
    if (!b_FD32_8)
        _bfld(SSCTIC_FF72, 0x0080, 0x0080);
}

extern volatile uint16 SSCRIC_FF74, SSCEIC_FF76, SSCTIC_FF72;
extern bit DP3_FFC6_8, P3_FFC4_9, DP3_FFC6_9, DP3_FFC6_13;
extern bit b_FD32_8;
extern bit b_FD9E_12, b_FD9E_13, b_FD9E_14, b_FD9E_15;
extern bit b_FDAA_3, b_FDAA_4, b_FDAA_6, b_FDAA_7, b_FDAA_11, b_FDAA_12, b_FDAA_14, b_FDAA_15;
extern bit SSCCON_FFB2_15;
extern volatile uint8 v_FDAA;
extern volatile uint8 fv_10000;

void f_7521A(void) /* 0110C6: 0x7521A */
{
    _bfld(SSCRIC_FF74, 0x00FF, 0x0000);
    _bfld(SSCEIC_FF76, 0x00FF, 0x0000);
    _bfld(SSCTIC_FF72, 0x00FF, 0x0000);
    DP3_FFC6_8 = 0;
    P3_FFC4_9 = 1;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    b_FD32_8 = 0;
    b_FD9E_15 = 0; b_FDAA_12 = 0; b_FDAA_4 = 1; _atomic(3); fv_10000 = v_FDAA;
    b_FD9E_14 = 0; b_FDAA_11 = 0; b_FDAA_3 = 1; _atomic(3); fv_10000 = v_FDAA;
    b_FD9E_13 = 0; b_FDAA_15 = 0; b_FDAA_7 = 1; _atomic(3); fv_10000 = v_FDAA;
    b_FD9E_12 = 0; b_FDAA_14 = 0; b_FDAA_6 = 1; _atomic(3); fv_10000 = v_FDAA;
    SSCCON_FFB2_15 = 0;
}

#if SW_GEN >= 0x0110C6
#define SSC_DIAG_CLR_MASK 0xFBFFU
extern uint16 w_FC80;
#define SSC_TX_WORD w_FC80
#elif SW_GEN >= 0x0110AB
#define SSC_DIAG_CLR_MASK 0xFDFFU
extern uint16 w_FC76;
#define SSC_TX_WORD w_FC76
#else
#define SSC_DIAG_CLR_MASK 0xF7FFU
extern uint16 w_FB5C;
#define SSC_TX_WORD w_FB5C
#endif

extern bit b_FD20_0;
extern bit b_FD26_2;
extern bit b_FD82_6;
extern bit b_FD8C_10;
extern bit b_FD9E_7;

extern uint8  v_C615, v_C9B4;
extern uint16 w_CFEA;
extern uint16 w_E1DA;
extern uint16 w_FB52, w_FB54;
extern uint16 w_FCBE, w_FCC0;
extern uint16 w_FDA6, w_FDB4, w_FDB6, w_FDB8;

extern const uint8 c_481C5, c_4820D;

extern uint8 f_6019E(uint8 a, uint8 b);
extern void  f_2482C(uint16 mask);
extern void  f_751DA(void);

void f_75458(void) /* 0110C6: 0x75458 */
{
    if (b_FD9E_7 || b_FD9E_15 || w_FCC0 != 0x8796U) {
        b_FD20_0 = 1;
        v_C615 = f_6019E(v_C615, c_481C5);
        if (v_C615 >= c_4820D) {
            v_C615 = c_4820D;
            w_E1DA |= 0x0200U;
            f_2482C(0x0200U);
            b_FD8C_10 = b_FD82_6;
            if (v_C9B4 & 0x20)
                w_CFEA &= SSC_DIAG_CLR_MASK;
        }
        if (b_FD9E_15) {
            f_7521A();
            f_751DA();
            b_FD9E_7 = 0;
        }
        b_FD26_2 = 0;
    } else {
        b_FD20_0 = 0;
        if (v_C615 != 0) {
            v_C615--;
            if (v_C615 == 0) {
                w_E1DA &= 0xFDFFU;
                f_2482C(0x0200U);
                b_FD8C_10 = b_FD82_6;
                if (v_C9B4 & 0x20)
                    w_CFEA &= SSC_DIAG_CLR_MASK;
            }
        }
        if (b_FD26_2) {
            w_FDB6 = ~(w_FCBE | w_FB52) | w_FDB6;
            w_FDB4 = ((w_FCBE & w_FB52) | w_FDB4) & ~w_FB54;
        } else {
            b_FD26_2 = 1;
        }
    }
    w_FB52 = SSC_TX_WORD;
    SSC_TX_WORD = ~w_FDB8 & w_FDA6;
    w_FB54 = w_FDB8;
    w_FDB8 = 0;
    b_FD9E_15 = 1;
    if (!b_FD32_8)
        _bfld(SSCTIC_FF72, 0x0080, 0x0080);
}
