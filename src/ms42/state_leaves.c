/* state_leaves.c - MS42 state setup leaves and short sequences. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern uint8 v_E597, v_E598, v_E59E;
extern uint8 v_CF17, v_CF16;
extern uint8 v_E420, v_E41A, v_E50A, v_E504;
extern uint16 w_E1CE;
extern uint16 w_E510, w_F998, w_E240, w_E252;
extern uint8 v_C1CD, v_C1D2;
extern uint8 v_F7A1, v_F7A2, v_F7A3;
extern uint8 v_C3F8, v_C3F9, v_C3FA;
extern void f_1D242(void);
extern void f_22E08(void);
extern void f_7015A(void);
extern const uint16 c_4873E, c_4875C;
extern uint16 w_F994, w_F9EE;
extern bit b_FD1E_9, b_FD1E_8, b_FD32_13, b_FD32_14;
extern void f_75B9C(void);
extern void f_75B7A(void);
extern const uint8 c_483A6;
extern uint16 w_F9CE;
extern bit b_FD32_10, b_FD32_11, b_FD32_12, b_FD32_9;
extern uint8 v_E57D, v_E57F, v_E582;
extern void f_75BA8(void);
extern void f_75BBE(void);

void f_730CE(uint16 x) /* 0110C6: 0x730CE */
{
    x <<= 2;
    v_E597 = (uint8)(x >> 8);
    v_E598 = (uint8)x;
    v_E59E = 8;
}
void f_3818C(void) /* 0110C6: 0x3818C */
{
    v_E420 = 0;
    v_E41A &= 0xDF;
    v_E50A = 0;
    v_E504 &= 0xDF;
    w_E1CE = 0xFFFF;
}
#if SW_GEN < 0x0110AB
extern uint8 v_C1D1;                    /* 0110C6: 0xC1D1 */
extern bit b_FD76_10;
#endif
void f_16898(void) /* 0110C6: 0x16898 */
{
    v_C1CD = (uint8)(w_E510 >> 8);
    w_E240 = w_F998;
#if SW_GEN < 0x0110AB
    if (!b_FD76_10)
#endif
        v_C1D2 = (uint8)(w_E252 >> 4);
#if SW_GEN < 0x0110AB
    else
        v_C1D2 = v_C1D1;
#endif
}
void f_1D0EA(void) /* 0110C6: 0x1D0EA */
{
    v_C3F8 = v_F7A1;
    v_C3F9 = v_F7A2;
    v_C3FA = v_F7A3;
    f_1D242();
}
void f_7446A(void) /* 0110C6: 0x7446A */
{
    f_22E08();
    f_7015A();
    w_F994 = c_4873E;
    w_F9EE = c_4875C + 2;
}
void f_2908E(void) /* 0110C6: 0x2908E */
{
    b_FD1E_9 = 1;
    f_75B9C();
    b_FD32_13 = 0;
    b_FD32_14 = 0;
    b_FD1E_8 = 1;
    w_F9CE = c_483A6;
    f_75B7A();
}
#if SW_GEN < 0x0110C6
extern uint16 w_FC78;
#endif
void f_72466(void) /* 0110C6: 0x72466 */
{
#if SW_GEN >= 0x0110C6
    b_FD32_10 = 0;
    b_FD32_11 = 0;
    b_FD32_12 = 0;
    b_FD32_9 = 0;
    v_E57D = 0;
    v_E57F = 0;
    v_E582 = 0;
#else
    v_E57D = 0;
    b_FD32_10 = 0;
    w_FC78 = 2;
    b_FD32_11 = 1;
#endif
    f_75BA8();
    f_75BBE();
}

extern uint16 w_FD36, w_FD98, w_CF04, w_E1DA;
extern uint16 w_DFE4, w_DFE6, w_DFE8, w_DFEA;
extern uint8 v_DFEC, v_DFED, v_DFEE, v_DFEF, v_DFF0;
extern uint8 v_C42E, v_C422, v_C424;
extern bit b_FD36_5, b_FD36_6, b_FD36_7, b_FD24_11, b_FD24_12, b_FD24_13;

/* Record an operating state snapshot. */
void f_379F4(uint8 kind) /* 0110C6: 0x379F4 */
{
    w_FD36 = 0;
    b_FD36_5 = b_FD24_11;
    b_FD36_6 = b_FD24_12;
    b_FD36_7 = b_FD24_13;
    v_DFEC = kind | w_FD36;
    if (kind != 1)
        w_DFE4 = w_FD98;
    v_DFED++;
    v_DFEE = v_C42E;
    v_DFEF = v_C422;
    v_DFF0 = v_C424;
    w_DFE6 = w_CF04;
    w_DFE8 = w_E1DA;
    w_DFEA = 0xA5C7;
}

/* Clear the downstream diagnostic state of both banks. */
extern uint8 v_E41F, v_E41B, v_E509, v_E505;
extern uint16 w_E422, w_E50C;
void f_380E4(void) /* 0110C6: 0x380E4 */
{
    v_E41A &= 0x5F;
    v_E420 = 0;
    v_E41F = 0;
    v_E41B = 0;
    w_E422 = 0;
    v_E504 &= 0x5F;
    v_E50A = 0;
    v_E509 = 0;
    v_E505 = 0;
    w_E50C = 0;
    w_E1CE = 0xFFFF;
}
