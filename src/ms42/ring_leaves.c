/* ring_leaves.c - MS42 ring-buffer enqueue, clamp, and countdown leaves. */
#include "ms42.h"
#include "globals.h"

extern uint8 v_E5D5, v_E5D4, v_E5F8[];
extern bit b_FD24_12;
extern uint8 v_E5D7, v_E5D6, v_E618[];
extern bit b_FD24_13;
extern sint16 w_E14E, w_E158;
extern const sint16 c_4810C, c_48106;
extern uint8 v_C213, v_C624, v_C192, v_C193, v_CE64, v_F919, v_E56D, v_C214;

void f_11138(void) /* 0110C6: 0x11138 */
{
#if SW_GEN >= 0x0110AB
    v_E5F8[v_E5D5] = 0x14;
#else
    v_E5F8[v_E5D5] = 0x15;
#endif
    v_E5D5 = (v_E5D5 + 1) & 0x1F;
    if (v_E5D5 == v_E5D4) {
        b_FD24_12 = 1;
        v_E5D4 = (v_E5D4 + 1) & 0x1F;
    }
}

void f_1FF74(void) /* 0110C6: 0x1FF74 */
{
#if SW_GEN >= 0x0110AB
    v_E618[v_E5D7] = 0x19;
#else
    v_E618[v_E5D7] = 0x20;
#endif
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
}

void f_2BA96(void) /* 0110C6: 0x2BA96 */
{
    if (c_4810C > w_E158)
        w_E14E = c_4810C;
    else if (c_48106 < w_E158)
        w_E14E = c_48106;
    else
        w_E14E = w_E158;
}

void f_1F018(void) /* 0110C6: 0x1F018 */
{
    if (v_C213 == 0) {
        v_C624 = 0;
        v_E56D = v_C192 | v_C193 | v_CE64 | v_F919;
        v_C214 = 0;
    } else
        v_C213--;
}

extern uint16 w_F9D2, w_F9A4;

#if SW_GEN >= 0x0110AB
#define RING_CODE_28 0x28
#else
#define RING_CODE_28 0x23
#endif

void f_164CA(void) /* 0110C6: 0x164CA */
{
    w_F9D2 = 2;
    v_E618[v_E5D7] = RING_CODE_28;
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
}

void f_2FF12(void) /* 0110C6: 0x2FF12 */
{
#if SW_GEN >= 0x0110AB
    v_E618[v_E5D7] = 0x16;
#else
    v_E618[v_E5D7] = 0x17;
#endif
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
    w_F9A4 = 5;
}

extern uint16 w_F9C2;                   /* 0110C6: 0xF9C2 */
extern bit b_FD62_0, b_FD62_2;

/* Queue task 0x1F in the low-priority task ring and flag the cycle. */
void f_2B158(void) /* 0110C6: 0x2B158 */
{
#if SW_GEN >= 0x0110AB
    v_E618[v_E5D7] = 0x1F;
#else
    v_E618[v_E5D7] = 0x1A;
#endif
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
    w_F9C2 = 1;
    b_FD62_0 = 1;
    b_FD62_2 = 1;
}

extern uint8 v_E5D3, v_E5D2, v_E5D8[];
extern bit b_FD24_11;
extern uint16 w_F9A2;

/* Enqueue event code 0x2A into the ring buffer (counterpart of MS43
 * cb_ac_event_16_enqueue). */
void f_7236C(void) /* 0110C6: 0x7236C */
{
#if SW_GEN >= 0x0110AB
    v_E5D8[v_E5D3] = 0x2A;
#else
    v_E5D8[v_E5D3] = 0x28;
#endif
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
}

/* Enqueue event code 0x15 into the ring buffer (counterpart of MS43
 * task_ring_push_17). */
void f_7015A(void) /* 0110C6: 0x7015A */
{
#if SW_GEN >= 0x0110AB
    v_E5F8[v_E5D5] = 0x15;
#else
    v_E5F8[v_E5D5] = 0x16;
#endif
    v_E5D5 = (v_E5D5 + 1) & 0x1F;
    if (v_E5D5 == v_E5D4) {
        b_FD24_12 = 1;
        v_E5D4 = (v_E5D4 + 1) & 0x1F;
    }
    w_F9A2 = 2;
}

extern uint16 w_FAB6;                   /* 0110C6: 0xFAB6 */
extern const uint16 c_486BC;             /* 0110C6: 0x486BC */
extern const uint8 c_48371;              /* 0110C6: 0x48371 */
extern bit b_FD12_14, b_FD3C_0, b_FD3C_1;
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern uint16 w_E10C;                   /* 0110C6: 0xE10C */
extern bit b_FD60_10;
extern uint8 v_CE51;                    /* 0110C6: 0xCE51 */
extern uint16 w_F972;                   /* 0110C6: 0xF972 */
extern bit b_FD62_14, b_FD72_4, b_FD72_12;

#define QPUSH(v) \
    v_E5F8[v_E5D5] = (v); \
    v_E5D5 = (v_E5D5 + 1) & 0x1F; \
    if (v_E5D5 == v_E5D4) { \
        b_FD24_12 = 1; \
        v_E5D4 = (v_E5D4 + 1) & 0x1F; \
    }

/* Idle speed adaptation throttle condition and task enqueue
 * (counterpart of MS43 is_ad_tps_cond). */
void f_2AEB8(void) /* 0110C6: 0x2AEB8 */
{
    if (!b_FD3C_0 && !b_FD3C_1 && w_FAB6 <= c_486BC) {
        if (w_F9C2 == 0) {
            w_F9C2 = c_48371;
            b_FD62_2 = 0;
        }
    } else {
        b_FD62_0 = 0;
        w_F9C2 = 0;
        b_FD12_14 = 0;
    }
    if (w_FA22 <= w_E10C) {
        QPUSH(3);
        b_FD60_10 = 0;
        v_CE51 = 0;
        if ((w_F972 & 3) == 3)
            b_FD60_10 = 1;
        QPUSH(4);
    } else {
        if (b_FD62_14) {
            v_E5F8[v_E5D5] = 3;
            v_E5D5 = (v_E5D5 + 1) & 0x1F;
            if (v_E5D5 == v_E5D4) {
                b_FD24_12 = 1;
                v_E5D4 = (v_E5D4 + 1) & 0x1F;
            }
        }
        if ((w_F972 & 3) == 0) {
            v_CE51 = 2;
            b_FD60_10 = 1;
            v_E5F8[v_E5D5] = 4;
            v_E5D5 = (v_E5D5 + 1) & 0x1F;
            if (v_E5D5 == v_E5D4) {
                b_FD24_12 = 1;
                v_E5D4 = (v_E5D4 + 1) & 0x1F;
            }
        }
    }
    b_FD72_4 = !b_FD72_12;
}

extern bit b_FD24_15, b_FD66_2, b_FD3C_0;
extern uint8 v_C429;
extern void fmon_cam_pulse_count(void); /* 0110C6: 0x1A272 */

/* Enqueue the periodic task events into the ring buffers. */
void f_3E170(void) /* 0110C6: 0x3E170 */
{
    if (b_FD3C_0 && !b_FD24_15) {
        v_E5D8[v_E5D3] = 12;
        v_E5D3 = (v_E5D3 + 1) & 0x1F;
        if (v_E5D3 == v_E5D2) {
            b_FD24_11 = 1;
            v_E5D2 = (v_E5D2 + 1) & 0x1F;
        }
    }
    v_E5D8[v_E5D3] = 13;
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
#if SW_GEN >= 0x0110AB
    v_E5D8[v_E5D3] = 0x12;
#else
    v_E5D8[v_E5D3] = 0x13;
#endif
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
    v_E5D8[v_E5D3] = 14;
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
    v_E5D8[v_E5D3] = 15;
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
    fmon_cam_pulse_count();
    if (v_C429 == 0) {
#if SW_GEN >= 0x0110AB
        v_E5F8[v_E5D5] = 0x13;
#else
        v_E5F8[v_E5D5] = 0x14;
#endif
        v_E5D5 = (v_E5D5 + 1) & 0x1F;
        if (v_E5D5 == v_E5D4) {
            b_FD24_12 = 1;
            v_E5D4 = (v_E5D4 + 1) & 0x1F;
        }
    }
    if (v_C429 == 1 || v_C429 == 4) {
#if SW_GEN >= 0x0110AB
        if (v_C429 == 1)
#else
        if (v_C429 == 4)
#endif
            b_FD66_2 = 1;
#if SW_GEN >= 0x0110AB
        v_E5D8[v_E5D3] = 0x23;
#else
        v_E5D8[v_E5D3] = 0x1D;
#endif
        v_E5D3 = (v_E5D3 + 1) & 0x1F;
        if (v_E5D3 == v_E5D2) {
            b_FD24_11 = 1;
            v_E5D2 = (v_E5D2 + 1) & 0x1F;
        }
    }
    v_E5D8[v_E5D3] = 0x10;
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
}


extern volatile bit PSW_FF10_11;
extern bit b_FD32_8, b_FD28_0;
extern volatile uint16 w_FE52;
extern uint16 w_FEAE;
extern uint16 w_F972;
extern void f_751C2(void);
extern void f_751DA(void);
extern void f_7474C(void);
extern void f_74A10(void);
extern void f_749EA(void);
extern void f_758A6(void);
extern void f_74A88(void);
extern void f_7557C(void);
extern void f_2A268(void);
extern void f_77396(void);
extern void f_1A254(void);
extern void f_76C9C(void);

#define RING_PUSH(code) \
    v_E5D8[v_E5D3] = (code); \
    v_E5D3 = (v_E5D3 + 1) & 0x1F; \
    if (v_E5D3 == v_E5D2) { \
        b_FD24_11 = 1; \
        v_E5D2 = (v_E5D2 + 1) & 0x1F; \
    }

void f_3FD4E(void) /* 0110C6: 0x3FD4E */
{
    uint16 start;

    f_751C2();
    f_751DA();
    f_7474C();
    f_74A10();
    f_749EA();
    f_758A6();
    PSW_FF10_11 = 1;
    f_74A88();
    start = w_FE52;
    while (b_FD32_8 && (uint16)(w_FE52 - start) < 0x02EE)
        ;
#if SW_GEN >= 0x0110C6
    f_7557C();
#endif
    f_2A268();
    f_77396();
    while (!b_FD28_0)
        ;
    f_1A254();
    RING_PUSH(9)
    RING_PUSH(0)
    w_F972 = (uint16)(w_FEAE - 0xB600) / 0x0271 >> 1;
    f_76C9C();
}


extern void f_1369E(void);
extern void f_75BA8(void);
extern void f_75BBE(void);
extern uint16 w_F76E, w_F79C, w_F984, w_F9E6;
#if SW_GEN < 0x0110C6
extern uint16 w_F990;
#endif
extern uint8 v_F736, v_F737;
extern bit b_FD04_4, b_FD24_11;

void f_29E0A(void) /* 0110C6: 0x29E0A */
{
    f_1369E();
    f_75BA8();
    f_75BBE();
    w_F76E = 1;
    w_F79C = 4;
    w_F984 = 1;
#if SW_GEN < 0x0110C6
    w_F990 = 2;
#endif
    v_F736 = 2;
    v_F737 = 1;
    w_F9E6 = 10;
    if (b_FD04_4) {
        v_E5D8[v_E5D3] = 1;
        v_E5D3 = (v_E5D3 + 1) & 0x1F;
        if (v_E5D3 == v_E5D2) {
            b_FD24_11 = 1;
            v_E5D2 = (v_E5D2 + 1) & 0x1F;
        }
    }
}

extern uint8 v_E5D3, v_E5D2, v_E5D8[];
extern bit b_FD24_11;

void f_76C0C(uint8 x) /* 0110C6: 0x76C0C */
{
    v_E5D8[v_E5D3] = x;
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
}

void f_76C3C(uint8 x) /* 0110C6: 0x76C3C */
{
    v_E5F8[v_E5D5] = x;
    v_E5D5 = (v_E5D5 + 1) & 0x1F;
    if (v_E5D5 == v_E5D4) {
        b_FD24_12 = 1;
        v_E5D4 = (v_E5D4 + 1) & 0x1F;
    }
}

void f_76C6C(uint8 x) /* 0110C6: 0x76C6C */
{
    v_E618[v_E5D7] = x;
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
}

extern uint8 v_E5D7, v_E5D6, v_E618[];
extern bit b_FD24_13;

void f_1C414(void) /* 0110C6: 0x1C414 */
{
#if SW_GEN >= 0x0110AB
    v_E5D8[v_E5D3] = 0x24;
#else
    v_E5D8[v_E5D3] = 0x1E;
#endif
    v_E5D3 = (v_E5D3 + 1) & 0x1F;
    if (v_E5D3 == v_E5D2) {
        b_FD24_11 = 1;
        v_E5D2 = (v_E5D2 + 1) & 0x1F;
    }
}

void f_1C446(void) /* 0110C6: 0x1C446 */
{
#if SW_GEN >= 0x0110AB
    v_E618[v_E5D7] = 0x25;
#else
    v_E618[v_E5D7] = 0x1F;
#endif
    v_E5D7 = (v_E5D7 + 1) & 0x1F;
    if (v_E5D7 == v_E5D6) {
        b_FD24_13 = 1;
        v_E5D6 = (v_E5D6 + 1) & 0x1F;
    }
}

#if SW_GEN < 0x0110AB
extern bit b25_FD02_9, b25_FD2E_0, b25_FD2E_1, b25_FD74_2;
extern bit b25_FD9A_14, b25_FD98_14, b25_FD0C_10;
extern uint8 v25_E047, v25_E044, v25_E049, v25_E0EF, v25_C1EF;
extern uint16 w25_C16E;
extern const uint8 c25_48325, c25_483B2, c25_482EB;
extern const uint8 c25_48A66[], c25_48A72[], c25_4D9E2[];
extern void f25_60A38(uint16 ax, uint16 x);
extern void f25_60A88(uint16 ax, uint16 x);
extern uint8 f25_60BB2(uint16 map);
extern uint8 f25_602DC(uint16 a, uint16 b);

void f25_1D69C(void) /* 011025: 0x1D69C */
{
    if (!b25_FD02_9)
        return;
    if (c25_48325 <= w25_C16E && !b25_FD2E_0 && !b25_FD2E_1) {
        if (v25_E047 >= c25_483B2) {
            f25_60A38((uint16)c25_48A66, v25_E044);
            f25_60A88((uint16)c25_48A72, v25_E049);
            v25_E0EF = f25_60BB2((uint16)c25_4D9E2);
            if ((uint8)b25_FD0C_10 == 1) {
                if (v25_C1EF > v25_E0EF) {
                    b25_FD9A_14 = 0;
                    if (!b25_FD74_2) b25_FD98_14 = 0;
                    b25_FD0C_10 = 0;
                }
            } else {
                if (f25_602DC(v25_E0EF, c25_482EB) > v25_C1EF) {
                    b25_FD9A_14 = 1;
                    if (!b25_FD74_2) b25_FD98_14 = 1;
                    b25_FD0C_10 = 1;
                }
            }
        } else {
            b25_FD9A_14 = 1;
            if (!b25_FD74_2) b25_FD98_14 = 1;
            b25_FD0C_10 = 1;
        }
    } else {
        b25_FD9A_14 = 0;
        if (!b25_FD74_2) b25_FD98_14 = 0;
        b25_FD0C_10 = 0;
    }
}
#endif
