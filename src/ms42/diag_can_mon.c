/*
 * diag_can_mon.c - MS42 CAN/sensor pulse diagnostic monitor (f_1A0EE)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
#define PULSE_FAULT_CODE  0x61A8
#else
#define PULSE_FAULT_CODE  0x6164
#endif

extern uint8  v_C62E, v_C63E, v_C648;
extern volatile uint8  v_FB7E, v_FB7F;
extern uint8  c_481A8, c_481ED;
extern uint16 w_CFE2, w_E7DE, w_E7E0, w_E7E2;
extern volatile uint16 w_FB7E;

extern bit b_FD1E_13, b_FD26_0, b_FD28_2, b_FD28_3, b_FD28_8;
extern bit b_FD3C_0, b_FD3C_1, b_FD82_6, b_FD84_1;

extern void f_24548(uint8 *slot, uint16 code, uint8 inc, uint8 lim);

/* Monitor pulse counts in w_FB7E (v_FB7E/v_FB7F), accumulate counters on
 * 0110C6+, and debounce fault slot v_C63E. */
void f_1A0EE(void) /* 0110C6: 0x1A0EE */
{
#if SW_GEN >= 0x0110C6
    if (!b_FD28_3) {
        if (w_FB7E != 0x8084) {
            w_E7DE += v_FB7E;
            w_E7E2 += v_FB7F;
        } else {
            w_E7E0++;
        }
    }
#endif

    if (b_FD28_8)
        v_C62E = 8;
    else
        v_C62E = 4;

    if (b_FD28_3) {
        if (b_FD26_0) {
            f_24548(&v_C63E, PULSE_FAULT_CODE, c_481ED, c_481ED);
            b_FD84_1 = b_FD82_6;
            if (v_C648 & 0x20)
                w_CFE2 &= 0xFFFD;
        } else {
            v_C62E = 0;
        }
        b_FD1E_13 = 1;
    } else {
        if (b_FD3C_0 || b_FD3C_1) {
            if (v_FB7F >= 2 || v_FB7E >= 2) {
                if (b_FD26_0) {
                    f_24548(&v_C63E, PULSE_FAULT_CODE, 1, c_481ED);
                    b_FD84_1 = b_FD82_6;
                    if (v_C648 & 0x20)
                        w_CFE2 &= 0xFFFD;
                } else {
                    v_C62E = 0;
                }
            } else {
                v_C62E = 0;
            }
        } else if (w_FB7E == 0) {
            v_C62E = 0;
            if (b_FD26_0) {
                f_24548(&v_C63E, PULSE_FAULT_CODE, c_481A8, c_481ED);
                b_FD84_1 = b_FD82_6;
                if (v_C648 & 0x20)
                    w_CFE2 &= 0xFFFD;
            } else {
                v_C62E = 0;
            }
        } else if (v_FB7F >= 2 || v_FB7E >= 2) {
            if (b_FD26_0) {
                f_24548(&v_C63E, PULSE_FAULT_CODE, c_481A8, c_481ED);
                b_FD84_1 = b_FD82_6;
                if (v_C648 & 0x20)
                    w_CFE2 &= 0xFFFD;
            } else {
                v_C62E = 0;
            }
        } else {
            v_C62E = 0;
        }

        if (w_FB7E != 0) {
            w_FB7E = 0;
            b_FD1E_13 = 1;
        } else {
            b_FD1E_13 = 0;
        }
    }

    b_FD28_2 = b_FD84_1;
}
