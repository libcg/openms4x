/*
 * load_diag.c - MS42 dual-channel filtered sensor plausibility diagnostic (f_3A874)
 */
#include "ms42.h"


extern uint16 w_E0BC, w_E0BE, w_E0C4, w_E0C6;
extern volatile uint16 w_E0C0, w_E0C2;
extern uint16 w_E102, w_FAB2;
extern uint16 w_CFF0[2];
extern uint8  v_C442, v_C60B, v_C62E;
extern uint8  v_CB96[], v_CBA0, v_CBA2[], v_CBAC;

extern const uint8  c_4818F, c_48196, c_481BB;
#if SW_GEN >= 0x0110AB
#define C_LOAD_FILT c_4818F
#else
#define C_LOAD_FILT c25_48199
#endif
#if SW_GEN >= 0x0110C6
extern const uint8  c_48203;
#define C_DIAG_LIM  c_48203
#define CLR_CH1     (w_CFF0[0] &= 0xFFF7)
#define CLR_CH2     (w_CFF0[0] &= 0xFFEF)
#else
#if SW_GEN >= 0x0110AB
extern const uint8  c_48200;
#define C_DIAG_LIM  c_48200
#else
extern const uint8  c25_48199;
extern const uint8  c25_4820A;
#define C_DIAG_LIM  c25_4820A
extern bit b_FD26_0;
#endif
#define CLR_CH1     (w_CFF0[1] &= 0xFFFD)
#define CLR_CH2     (w_CFF0[1] &= 0xFFFB)
#endif
extern const uint16 k_48478, k_48704, k_48706;
extern const uint8  fl_528C8[], fl_528D8[];

extern bit b_FD82_6, b_FD84_4;
extern bit b_FD92_3, b_FD92_4;
extern bit b_FD98_14;

extern uint16 f_6075C(uint16 acc, uint16 inp, uint16 k);
extern uint16 f_601AE(uint16 a, uint16 b);
extern void   f_24548(uint8 *buf, const uint8 *desc, uint8 a, uint8 b);

void f_3A874(void) /* 0110C6: 0x3A874 */
{
    uint16 lim;

    if (((uint16)c_48196 << 8) > w_FAB2 && v_C60B != 0) {
        if ((w_E102 & 0x0245) == 0) {
            lim = w_E0C4;
            w_E0C0 = f_6075C(w_E0C0, w_E0BC, (uint16)C_LOAD_FILT << 8);
            if (v_C442 == 0 || b_FD84_4) {
                lim = f_601AE(lim, k_48478);
                if (lim < w_E0C0)
                    w_E0C0 = lim;
            } else {
                if (lim < w_E0C0)
                    w_E0C0 = lim;
            }

#if SW_GEN >= 0x0110AB
            if (w_E0C0 > k_48704 || w_E0C0 < k_48706) {
                if (w_E0C0 > k_48704) {
                    w_E0C0 = k_48704;
                    v_C62E = 1;
                } else {
                    w_E0C0 = k_48706;
                    v_C62E = 2;
                }
                f_24548(v_CB96, fl_528C8, c_481BB, C_DIAG_LIM);
                b_FD92_3 = b_FD82_6;
                if ((v_CBA0 & 0x20) == 0)
                    goto ch2;
                goto clr_ch1;
            } else if (w_E0BC >= k_48706) {
                f_24548(v_CB96, fl_528C8, c_481BB, C_DIAG_LIM);
                b_FD92_3 = b_FD82_6;
                if (v_CBA0 & 0x20)
                    CLR_CH1;
            }
#else
            if (w_E0C0 <= k_48704) {
                if (w_E0C0 < k_48706) {
                    w_E0C0 = k_48706;
                    v_C62E = 2;
                }
            } else {
                w_E0C0 = k_48704;
                v_C62E = 1;
            }
            if (b_FD26_0) {
                f_24548(v_CB96, fl_528C8, c_481BB, C_DIAG_LIM);
                b_FD92_3 = b_FD82_6;
                if ((v_CBA0 & 0x20) == 0)
                    goto ch2;
                goto clr_ch1;
            } else {
                v_C62E = 0;
            }
#endif
            goto ch2;
clr_ch1:
            CLR_CH1;
        }

ch2:
        if ((w_E102 & 0x0286) == 0) {
            lim = w_E0C6;
            w_E0C2 = f_6075C(w_E0C2, w_E0BE, (uint16)C_LOAD_FILT << 8);
            if (v_C442 == 0 || b_FD84_4) {
                lim = f_601AE(lim, k_48478);
                if (lim < w_E0C2)
                    w_E0C2 = lim;
            } else {
                if (lim < w_E0C2)
                    w_E0C2 = lim;
            }

#if SW_GEN >= 0x0110AB
            if (w_E0C2 > k_48704 || w_E0C2 < k_48706) {
                if (w_E0C2 > k_48704) {
                    w_E0C2 = k_48704;
                    v_C62E = 1;
                } else {
                    w_E0C2 = k_48706;
                    v_C62E = 2;
                }
                f_24548(v_CBA2, fl_528D8, c_481BB, C_DIAG_LIM);
                b_FD92_4 = b_FD82_6;
                if ((v_CBAC & 0x20) == 0)
                    goto done;
                goto clr_ch2;
            } else if (w_E0BE >= k_48706) {
                f_24548(v_CBA2, fl_528D8, c_481BB, C_DIAG_LIM);
                b_FD92_4 = b_FD82_6;
                if (v_CBAC & 0x20)
                    CLR_CH2;
            }
#else
            if (w_E0C2 <= k_48704) {
                if (w_E0C2 < k_48706) {
                    w_E0C2 = k_48706;
                    v_C62E = 2;
                }
            } else {
                w_E0C2 = k_48704;
                v_C62E = 1;
            }
            if (b_FD26_0) {
                f_24548(v_CBA2, fl_528D8, c_481BB, C_DIAG_LIM);
                b_FD92_4 = b_FD82_6;
                if ((v_CBAC & 0x20) == 0)
                    goto done;
                goto clr_ch2;
            } else {
                v_C62E = 0;
            }
#endif
            goto done;
clr_ch2:
            CLR_CH2;
        }
    }

done:
    b_FD98_14 = 1;
}

