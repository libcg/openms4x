/* cond_leaves.c - MS42 conditional flag, selection, and state leaves. */
#include "ms42.h"
#include "globals.h"

extern bit b_FDA8_1, b_FDA6_1, b_FD78_8, b_FD42_13, b_FD7E_8;
extern uint16 w_F986;
extern const uint16 c_487F8;
extern uint8 v_C332;
extern bit b_FDA8_13, b_FDA6_13, b_FD76_13;
extern bit b_FD62_9, b_FD6C_6, b_FDA8_4, b_FDA6_4, b_FD76_7;
extern bit b_FD42_0;
extern void f_60B40(uint16 a, uint8 b);
extern const uint8 c_4890C[];
extern const uint8 c_482DA;
extern uint8 v_FA0F, v_C479;
extern bit b_FD84_6;
extern const uint8 c_483B5, c_483B4, c_48379;
extern uint8 v_C425;
extern uint8 v_E597, v_E59E;
extern uint8 v_F73B, v_F739;
extern void f_75BFC(void);
extern uint8 v_F81F, v_F820, v_F821, v_F822, v_F823;
extern uint8 v_C3F8, v_C3F9, v_C3FA;

void f_11104(void) /* 0110C6: 0x11104 */
{
    b_FDA8_1 = 1;
    if (!b_FD78_8)
        b_FDA6_1 = 1;
    b_FD42_13 = 1;
    if (w_F986 < c_487F8) {
        w_F986 = c_487F8;
        b_FD7E_8 = 1;
    }
}

void f_1F4AE(void) /* 0110C6: 0x1F4AE */
{
    v_C332 |= 1;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
}

void f_3DF0E(void) /* 0110C6: 0x3DF0E */
{
    if (b_FD62_9) {
        if (b_FD6C_6) {
            b_FDA8_4 = 1;
            if (!b_FD76_7)
                b_FDA6_4 = 1;
        }
    } else {
        b_FDA8_4 = 0;
        if (!b_FD76_7)
            b_FDA6_4 = 0;
    }
}

void f_1FC1A(void) /* 0110C6: 0x1FC1A */
{
    if (b_FD42_0) {
        f_60B40((uint16)c_4890C, c_482DA);
        v_C479 = v_FA0F;
    } else
        v_C479 = 0;
}

uint8 f_3E44A(void) /* 0110C6: 0x3E44A */
{
    if (b_FD84_6)
        return c_483B5;
    if (v_C425 < c_48379)
        return c_483B4;
    return c_483B5;
}

void f_7315E(void) /* 0110C6: 0x7315E */
{
    if (b_FDA8_4)
        v_E597 = 1;
    else
        v_E597 = 4;
    v_E59E = 7;
}

void f_1FF58(void) /* 0110C6: 0x1FF58 */
{
    if (v_F73B == 0 || v_F73B == 5) {
        v_F739 = 0;
        f_75BFC();
    } else
        v_F739 = 1;
}

void f_1D0C2(void) /* 0110C6: 0x1D0C2 */
{
    v_F81F = 7;
    v_F820 = 0xA0;
    v_F821 = v_C3F8;
    v_F822 = v_C3F9;
    v_F823 = v_C3FA;
}

extern uint8 v_C82A, v_C7BE;
extern uint16 w_E48A, w_E48C, w_E3A0, w_E3A2;

/* Clear two bank words while bit 6 of the bank state is clear. */
void f_318C2(void) /* 0110C6: 0x318C2 */
{
    if ((uint8)(v_C82A & 0x40) == 0) {
        w_E48A = 0;
        w_E48C = 0;
    }
}

void f_318AE(void) /* 0110C6: 0x318AE */
{
    if ((uint8)(v_C7BE & 0x40) == 0) {
        w_E3A0 = 0;
        w_E3A2 = 0;
    }
}

extern bit b_FD04_2, b_FD42_0, b_FD42_8, b_FD8C_12, b_FD76_15, b_FDA8_0, b_FDA6_0;
extern uint8 v_C42E, v_C424;
extern uint8 c_482E5, c_483CD;
extern uint8 c_4831F, c_48320, c_48321, c_48322, c_48323, c_48324;

#define COND_FLAG_APPLY(c) \
    if (c) { \
        b_FDA8_0 = 0; \
        if (!b_FD76_15) \
            b_FDA6_0 = 1; \
    } else { \
        b_FDA8_0 = 1; \
        if (!b_FD76_15) \
            b_FDA6_0 = 0; \
    } \
    return

void f_3F770(void) /* 0110C6: 0x3F770 */
{
    if (!b_FD04_2)
        return;
    if (v_C42E > c_482E5 || v_C424 < c_483CD || b_FD8C_12) {
        b_FDA8_0 = 1;
        if (b_FD76_15)
            return;
        goto clear;
    }
    if (b_FD42_0) {
        if (b_FD42_13) {
            if (b_FD42_8) {
                COND_FLAG_APPLY(c_48322);
            }
            COND_FLAG_APPLY(c_48321);
        }
        if (b_FD42_8) {
            COND_FLAG_APPLY(c_48320);
        }
        COND_FLAG_APPLY(c_4831F);
    }
    if (b_FD42_13) {
        COND_FLAG_APPLY(c_48324);
    }
    COND_FLAG_APPLY(c_48323);
clear:
    b_FDA6_0 = 0;
}

extern bit b_FD88_13, b_FD84_4, b_FD06_12, b_FD84_6, b_FD8C_0, b_FD5C_7, b_FD90_10;
extern bit b_FD8A_14, b_FD8A_15, b_FD92_13, b_FD92_14, b_FD92_15;
extern bit b_FD50_0, b_FD3C_2, b_FD62_7, b_FD7C_6;
extern bit b_FD54_2, b_FD54_3, b_FD54_10, b_FD54_11;
extern bit PSW_FF10_6;
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint8 v_C1DB;                    /* 0110C6: 0xC1DB */
extern uint8 v_C442;                    /* 0110C6: 0xC442 */
extern uint16 w_F9D6;                   /* 0110C6: 0xF9D6 */
extern uint16 w_D006;                   /* 0110C6: 0xD006 */
extern const uint8 c_483C1;             /* 0110C6: 0x483C1 */

void f_19B78(void) /* 0110C6: 0x19B78 */
{
#if SW_GEN >= 0x0110AB
    if (!b_FD88_13 && !b_FD84_4 && !b_FD06_12 && !b_FD84_6 && !b_FD8C_0 && !b_FD5C_7 &&
        !b_FD90_10 && !b_FD8A_14 && !b_FD8A_15 && !b_FD92_13 && !b_FD92_14 && !b_FD92_15) {
#else
    if (!b_FD88_13 && !b_FD84_4 && !b_FD06_12 && !b_FD84_6 && !b_FD8C_0 && !b_FD5C_7 &&
        !b_FD90_10 && !b_FD8A_14 && !b_FD8A_15) {
#endif
#if SW_GEN >= 0x0110AB
        if ((v_C424 <= c_483C1 || b_FD50_0 || !b_FD3C_2) && v_C1DB != 1)
            goto no;
        if (v_C442 != 0)
            goto no;
#else
        if ((v_C424 <= c_483C1 || b_FD50_0) && v_C1DB != 1)
            goto no;
        if (v_C442 != 0)
            goto no;
        if (!b_FD3C_2)
            goto no;
#endif
        if (!b_FD62_7)
            goto no;
        if (b_FD7C_6)
            goto no;
        b_FD54_11 = 1;
        PSW_FF10_6 = 1;
        return;
no:
        b_FD54_11 = 0;
        PSW_FF10_6 = 0;
        return;
    }
    b_FD54_2 = 0;
    b_FD54_3 = 0;
    w_F9D6 = 0;
    if (v_C1DB != 1)
        b_FD54_10 = 1;
    b_FD54_11 = 0;
#if SW_GEN >= 0x0110C6
    w_D006 &= 0xFFEF;
#elif SW_GEN >= 0x0110AB
    w_D006 &= 0xFFFD;
#else
    w_D006 &= 0xFFFB;
#endif
    PSW_FF10_6 = 0;
}
