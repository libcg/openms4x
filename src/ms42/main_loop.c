/* main_loop.c - MS42 foreground task scheduler and timer dispatcher (f_76C9C). */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

typedef void (*sched_fn_t)(void);

#if SW_GEN >= 0x0110C6
#define SCHED_10MS_TIMERS 0x0F
#else
#define SCHED_10MS_TIMERS 0x0E
#endif

#define ENQ_HI(code)  { v_E5D8[v_E5D3] = (code); v_E5D3 = (v_E5D3 + 1) & 0x1F; if (v_E5D3 == v_E5D2) { b_FD24_11 = 1; v_E5D2 = (v_E5D2 + 1) & 0x1F; } }
#define ENQ_MID(code) { v_E5F8[v_E5D5] = (code); v_E5D5 = (v_E5D5 + 1) & 0x1F; if (v_E5D5 == v_E5D4) { b_FD24_12 = 1; v_E5D4 = (v_E5D4 + 1) & 0x1F; } }
#define ENQ_LO(code)  { v_E618[v_E5D7] = (code); v_E5D7 = (v_E5D7 + 1) & 0x1F; if (v_E5D7 == v_E5D6) { b_FD24_13 = 1; v_E5D6 = (v_E5D6 + 1) & 0x1F; } }

extern void f_135B2(void);                      /* 0110C6: 0x135B2 */
extern void f_135C4(void);                      /* 0110C6: 0x135C4 */
extern void f_135D6(void);                      /* 0110C6: 0x135D6 */
extern void f_282AC(void);                      /* 0110C6: 0x282AC */
extern void f_283BA(void);                      /* 0110C6: 0x283BA */
extern void f_290A8(void);                      /* 0110C6: 0x290A8 */
extern void f_2AEB8(void);                      /* 0110C6: 0x2AEB8 */
extern void f_30000(void);                      /* 0110C6: 0x30000 */
extern void f_36D3E(void);                      /* 0110C6: 0x36D3E */
extern void f_37434(void);                      /* 0110C6: 0x37434 */
extern void f_38F92(void);                      /* 0110C6: 0x38F92 */
extern uint16 f_6034A(uint16 a, uint16 b);      /* 0110C6: 0x6034A */
extern void f_751B8(void);                      /* 0110C6: 0x751B8 */

extern sched_fn_t c_503AA[];
extern sched_fn_t c_503E6[];
extern sched_fn_t c_5047A[];
extern sched_fn_t c_504C2[];
extern sched_fn_t c_5056E[];

extern uint8 v_C176, v_C1A9, v_CE3F;
extern uint16 w_CF0E, w_CF52;
extern uint8 v_E00A;
extern uint16 w_E26A, w_E362, w_E44C;
extern uint8 v_E424;
extern uint8 *p_E50E;
extern uint8 v_E516;
extern uint8 v_E5D2, v_E5D3, v_E5D4, v_E5D5, v_E5D6, v_E5D7;
extern uint8 v_E5D8[], v_E5F8[], v_E618[];
extern uint8 v_F904;
extern volatile uint16 w_F968;
extern uint16 w_F970, w_F972, w_F976[], w_F990, w_F994[], w_F9DE[], w_FA22;
extern uint8 *p_FB3C;
extern uint8 v_FB6B, v_FB6C, v_FB6D;
extern volatile uint16 w_FC6A, w_FC6C;
#if SW_GEN >= 0x0110C6
extern uint16 w_FC82;
#define SCHED_SNAP_SRC w_FC82
#else
extern uint16 w_FC78;
#define SCHED_SNAP_SRC w_FC78
#endif
extern uint16 w_FDBA;
extern volatile uint16 WDTCON_FFAE;

extern bit b_FD08_8;
extern bit b_FD1C_15, b_FD1E_8, b_FD1E_9, b_FD1E_10;
extern bit b_FD24_11, b_FD24_12, b_FD24_13, b_FD24_15;
extern bit b_FD28_0, b_FD28_5, b_FD32_11, b_FD3A_3;
extern bit b_FD3C_0, b_FD3C_1, b_FD42_3, b_FD54_10;
extern bit b_FD6C_11, b_FD6C_12;

/* Main foreground task dispatcher and 10 ms / 100 ms / 1 s timer loop. */
void f_76C9C(void) /* 0110C6: 0x76C9C */
{
    uint16 n;
    uint8 i;

    while (1) {
        if (b_FD28_0) {
            b_FD28_0 = 0;
            if (b_FD3A_3) {
                f_38F92();
                if (b_FD1C_15)
                    f_283BA();
                if (b_FD1E_8)
                    f_290A8();
            }
            v_FB6B--;
            if (v_FB6B == 0) {
                v_FB6B = 2;
                w_F972++;
                WDTCON_FFAE = 0xF101;
                _srvwdt();
                b_FD24_15 = 1;
                ENQ_HI(9);
                ENQ_MID(0x26);
                if (b_FD3A_3) {
                    f_135B2();
                    ENQ_MID(5);
                    ENQ_HI(0x18);
                    ENQ_HI(0x17);
                    f_2AEB8();
                    f_30000();
                    ENQ_MID(10);
                    ENQ_MID(0x1B);
                    if ((w_E362 & w_E44C & 0x0608) != 0x0608 &&
                        (v_E516 == 2 || p_E50E == &v_E424))
                        ENQ_MID(0x21);
                    if (b_FD42_3)
                        ENQ_MID(0x22);
                    if ((!b_FD6C_11 || !b_FD6C_12) && !b_FD3C_0 &&
                        (v_E516 == 2 || p_FB3C == &v_E424))
                        ENQ_MID(0x27);
                    if (!b_FD28_5)
                        f_135D6();
                    if (!b_FD3C_0 && !b_FD3C_1 && !b_FD08_8) {
                        if (v_C1A9 != 0)
                            v_C1A9--;
                        else
                            b_FD08_8 = 1;
                    }
                    ENQ_MID(0x1A);
                    f_282AC();
                    if (!b_FD54_10 && (w_F972 & 1) == 1)
                        ENQ_LO(0x29);
                    f_37434();
                    if (v_CE3F == 5 || v_CE3F == 6 || v_CE3F == 7)
                        f_36D3E();
                    if (b_FD32_11) {
                        b_FD32_11 = 0;
                        w_F990 = SCHED_SNAP_SRC;
                    }
                }
                for (i = 0; i < SCHED_10MS_TIMERS; i++) {
                    n = w_F976[i];
                    if (n != 0) {
                        if (--n == 0) {
                            w_F976[i] = n;
                            c_503AA[(uint16)i]();
                        } else {
                            w_F976[i] = n;
                        }
                    }
                }
            }
            v_FB6C--;
            if (v_FB6C == 0) {
                v_FB6C = 0x14;
                w_CF52 = -f_6034A(w_E26A, 0x02C5);
                w_E26A = 0;
                if (b_FD3A_3) {
                    f_135C4();
                    if (!b_FD3C_0 && !b_FD3C_1 && w_F970 < 0xFFFF)
                        w_F970++;
                    ENQ_LO(2);
                    ENQ_LO(6);
                    ENQ_LO(11);
                    ENQ_LO(0x1C);
                    ENQ_LO(0x1D);
                    if (v_F904 < 0x33) {
                        if (w_FA22 > 0x05DC) {
                            v_F904++;
                            v_E00A++;
                            v_C176++;
                        } else {
                            v_C176 = 0;
                            v_E00A = 0;
                            v_F904 = 0;
                        }
                        if (v_F904 == 0x33) {
                            b_FD1E_10 = 1;
                            b_FD1E_9 = 0;
                        }
                    }
                }
                for (i = 0; i < 0x25; i++) {
                    n = w_F994[i];
                    if (n != 0) {
                        if (--n == 0) {
                            w_F994[i] = n;
                            c_503E6[(uint16)i]();
                        } else {
                            w_F994[i] = n;
                        }
                    }
                }
            }
            v_FB6D--;
            if (v_FB6D == 0) {
                v_FB6D = 0xC8;
                if (b_FD3A_3) {
                    ENQ_LO(7);
                    ENQ_LO(8);
                    w_F968 = w_FC6A;
                    w_CF0E = w_F968 - w_FC6C;
                    w_FC6C = w_F968;
                    if ((w_E362 & w_E44C & 0x0200) == 0)
                        ENQ_LO(0x20);
                }
                for (i = 0; i < 0x12; i++) {
                    n = w_F9DE[i];
                    if (n != 0) {
                        if (--n == 0) {
                            w_F9DE[i] = n;
                            c_5047A[(uint16)i]();
                        } else {
                            w_F9DE[i] = n;
                        }
                    }
                }
            }
        }
        while (w_FDBA != 0) {
            n = _prior(w_FDBA);
            w_FDBA &= _ror(0x7FFF, n);
            c_5056E[n]();
        }
        i = v_E5D2;
        if (i != v_E5D3) {
            v_E5D2 = (1 + i) & 0x1F;
            c_504C2[v_E5D8[i]]();
        } else if ((i = v_E5D4) != v_E5D5) {
            v_E5D4 = (1 + i) & 0x1F;
            c_504C2[v_E5F8[i]]();
        } else if ((i = v_E5D6) != v_E5D7) {
            v_E5D6 = (1 + i) & 0x1F;
            c_504C2[v_E618[i]]();
        } else {
            w_E26A++;
            f_751B8();
        }
    }
}

#else /* SW_GEN < 0x0110AB */

typedef void (*sched_fn_t)(void);

#define ENQ25_HI(code)  { v25_E47E[v25_E47B] = (code); v25_E47B = (v25_E47B + 1) & 0x1F; if (v25_E47B == v25_E47A) { b_FD24_11 = 1; v25_E47A = (v25_E47A + 1) & 0x1F; } }
#define ENQ25_MID(code) { v25_E49E[v25_E47D] = (code); v25_E47D = (v25_E47D + 1) & 0x1F; if (v25_E47D == v25_E47C) { b_FD24_12 = 1; v25_E47C = (v25_E47C + 1) & 0x1F; } }
#define ENQ25_LO(code)  { v25_E4C0[v25_E4BF] = (code); v25_E4BF = (v25_E4BF + 1) & 0x1F; if (v25_E4BF == v25_E4BE) { b_FD24_13 = 1; v25_E4BE = (v25_E4BE + 1) & 0x1F; } }

extern void f_135B2(void);
extern void f_135C4(void);
extern void f_135D6(void);
extern void f_282AC(void);
extern void f_283BA(void);
extern void f_2AEB8(void);
extern void f_30000(void);
extern void f_36D3E(void);
extern void f_37434(void);
extern void f_38F92(void);

extern uint8 v_C176, v_C1A9, v_CE3F, v_E00A, v_E424, v_E516, v_F904;
extern uint8 *p_E50E, *p_FB3C;
extern uint16 w_CF0E, w_E362, w_E44C, w_F970, w_F972, w_F990, w_FA22, w25_FB5E;
extern volatile uint16 w_F968, w_FC6A, w_FC6C;
extern volatile uint16 WDTCON_FFAE;

extern bit b_FD08_8, b_FD1C_15, b_FD24_11, b_FD24_12, b_FD24_13, b_FD24_15;
extern bit b_FD28_5, b_FD32_11, b_FD3A_3, b_FD3C_0, b_FD3C_1, b_FD54_10;
extern bit b_FD6C_11, b_FD6C_12;

void f_3E4FC(void);
void f_3E50E(void);
void f_3E7DA(void);
void f_3E918(void);
extern void f_3E170(void);
extern uint16 f_6034A(uint16 a, uint16 b);
extern void f_751B8(void);

extern sched_fn_t c25_5039E[];
extern const uint8 c25_503A6;
extern sched_fn_t c25_503A8[];
extern const uint8 c25_503E0;
extern sched_fn_t c25_503E2[];
extern const uint8 c25_50462;
extern sched_fn_t c25_50464[];
extern const uint8 c25_504A4;
extern sched_fn_t c25_504B2[];

extern uint16 w25_E022, w25_E024;
extern uint16 w25_E3E2[], w25_E3E6[], w25_E402[], w25_E442[];
extern uint8 v25_E47A, v25_E47B, v25_E47C, v25_E47D, v25_E4BE, v25_E4BF;
extern uint8 v25_E47E[], v25_E49E[], v25_E4C0[];
extern uint8 v25_FA79, v25_FA7A, v25_FA7B;
extern bit b25_FD1C_9, b25_FD28_3;

void f_76C9C(void) /* 0110C6: 0x76C9C */
{
    uint16 n;
    uint8 i;

    while (1) {
        if (b25_FD1C_9) {
            b25_FD1C_9 = 0;
            f_3E4FC();
            for (i = 0; i < c25_503A6; i++) {
                n = w25_E3E2[i];
                if (n != 0) {
                    n--;
                    if (n == 0) {
                        w25_E3E2[i] = n;
                        c25_5039E[(uint16)i]();
                    } else {
                        w25_E3E2[i] = n;
                    }
                }
            }
            v25_FA79--;
            if (v25_FA79 == 0) {
                v25_FA79 = 2;
                f_3E50E();
                for (i = 0; i < c25_503E0; i++) {
                    n = w25_E3E6[i];
                    if (n != 0) {
                        n--;
                        if (n == 0) {
                            w25_E3E6[i] = n;
                            c25_503A8[(uint16)i]();
                        } else {
                            w25_E3E6[i] = n;
                        }
                    }
                }
            }
            v25_FA7A--;
            if (v25_FA7A == 0) {
                v25_FA7A = 0x14;
                w25_E024 = -f_6034A(w25_E022, 0x04CE);
                w25_E022 = 0;
                f_3E7DA();
                for (i = 0; i < c25_50462; i++) {
                    n = w25_E402[i];
                    if (n != 0) {
                        n--;
                        if (n == 0) {
                            w25_E402[i] = n;
                            c25_503E2[(uint16)i]();
                        } else {
                            w25_E402[i] = n;
                        }
                    }
                }
            }
            v25_FA7B--;
            if (v25_FA7B == 0) {
                v25_FA7B = 0xC8;
                f_3E918();
                for (i = 0; i < c25_504A4; i++) {
                    n = w25_E442[i];
                    if (n != 0) {
                        n--;
                        if (n == 0) {
                            w25_E442[i] = n;
                            c25_50464[(uint16)i]();
                        } else {
                            w25_E442[i] = n;
                        }
                    }
                }
            }
        }
        if (b25_FD28_3) {
            b25_FD28_3 = 0;
            f_3E170();
        }
        if ((i = v25_E47A) != v25_E47B) {
            v25_E47A = (uint8)(1 + i) & 0x1F;
            c25_504B2[v25_E47E[i]]();
        } else if ((i = v25_E47C) != v25_E47D) {
            v25_E47C = (uint8)(1 + i) & 0x1F;
            c25_504B2[v25_E49E[i]]();
        } else if ((i = v25_E4BE) != v25_E4BF) {
            v25_E4BE = (uint8)(1 + i) & 0x1F;
            c25_504B2[v25_E4C0[i]]();
        } else {
            f_751B8();
            w25_E022++;
        }
    }
}
void f_3E4FC(void) /* 011025: 0x3E4FC */
{
    if (b_FD3A_3) {
        f_38F92();
        if (b_FD1C_15)
            f_283BA();
    }
}

void f_3E50E(void) /* 011025: 0x3E50E */
{
    WDTCON_FFAE = 0xF101;
    _srvwdt();
    w_F972++;
    b_FD24_15 = 1;
    ENQ25_HI(9);
    ENQ25_MID(0x21);
    if (b_FD3A_3) {
        f_135B2();
        ENQ25_MID(5);
        ENQ25_HI(0x19);
        ENQ25_HI(0x18);
        f_2AEB8();
        f_30000();
        ENQ25_MID(10);
        ENQ25_MID(0x26);
        if ((w_E362 & w_E44C & 0x0608) != 0x0608 &&
            (v_E516 == 2 || p_E50E == &v_E424))
            ENQ25_MID(0x1C);
        if ((!b_FD6C_11 || !b_FD6C_12) && !b_FD3C_0 &&
            (v_E516 == 2 || p_FB3C == &v_E424))
            ENQ25_MID(0x22);
        if (!b_FD28_5)
            f_135D6();
        if (!b_FD3C_0 && !b_FD3C_1 && !b_FD08_8) {
            if (v_C1A9 != 0)
                v_C1A9--;
            else
                b_FD08_8 = 1;
        }
        ENQ25_MID(0x24);
        f_282AC();
        if (!b_FD54_10 && (w_F972 & 1) == 1)
            ENQ25_LO(0x25);
        f_37434();
        if (v_CE3F == 5 || v_CE3F == 6 || v_CE3F == 7)
            f_36D3E();
        if (b_FD32_11) {
            b_FD32_11 = 0;
            w_F990 = w25_FB5E;
        }
    }
}

void f_3E7DA(void) /* 011025: 0x3E7DA */
{
    if (b_FD3A_3) {
        f_135C4();
        if (!b_FD3C_0 && !b_FD3C_1) {
            if (w_F970 < 0xFFFF)
                w_F970++;
        }
        ENQ25_LO(2);
        ENQ25_LO(6);
        ENQ25_LO(11);
        ENQ25_LO(0x27);
        ENQ25_LO(0x29);
        if (v_F904 < 0x33) {
            if (w_FA22 > 0x05DC) {
                v_F904++;
                v_E00A++;
                v_C176++;
            } else {
                v_C176 = 0;
                v_E00A = 0;
                v_F904 = 0;
            }
        }
    }
}

void f_3E918(void) /* 011025: 0x3E918 */
{
    if (b_FD3A_3) {
        ENQ25_LO(7);
        ENQ25_LO(8);
        w_F968 = w_FC6A;
        w_CF0E = w_F968 - w_FC6C;
        w_FC6C = w_F968;
        if (!(w_E362 & w_E44C & 0x0200))
            ENQ25_LO(0x1B);
    }
}

extern uint16 w25_E3E2[], w25_E3E6[], w25_E402[], w25_E442[];
extern const uint8 c25_503A6, c25_503E0, c25_50462, c25_504A4;
extern void (*const c25_5039E[])(void);
extern void (*const c25_503A8[])(void);
extern void (*const c25_503E2[])(void);
extern void (*const c25_50464[])(void);
extern uint8 v25_FA79, v25_FA7A, v25_FA7B;

void f_3F84E(void) /* 011025: 0x3F84E */
{
    uint16 n;
    uint8 i;

    f_3E4FC();
    for (i = 0; i < c25_503A6; i++) {
        n = w25_E3E2[i];
        if (n != 0) {
            if (--n == 0) {
                w25_E3E2[i] = n;
                c25_5039E[(uint16)i]();
            } else {
                w25_E3E2[i] = n;
            }
        }
    }
    v25_FA79--;
    if (v25_FA79 == 0) {
        v25_FA79 = 2;
        f_3E50E();
        for (i = 0; i < c25_503E0; i++) {
            n = w25_E3E6[i];
            if (n != 0) {
                if (--n == 0) {
                    w25_E3E6[i] = n;
                    c25_503A8[(uint16)i]();
                } else {
                    w25_E3E6[i] = n;
                }
            }
        }
    }
    v25_FA7A--;
    if (v25_FA7A == 0) {
        v25_FA7A = 0x14;
        f_3E7DA();
        for (i = 0; i < c25_50462; i++) {
            n = w25_E402[i];
            if (n != 0) {
                if (--n == 0) {
                    w25_E402[i] = n;
                    c25_503E2[(uint16)i]();
                } else {
                    w25_E402[i] = n;
                }
            }
        }
    }
    v25_FA7B--;
    if (v25_FA7B == 0) {
        v25_FA7B = 0xC8;
        f_3E918();
        for (i = 0; i < c25_504A4; i++) {
            n = w25_E442[i];
            if (n != 0) {
                if (--n == 0) {
                    w25_E442[i] = n;
                    c25_50464[(uint16)i]();
                } else {
                    w25_E442[i] = n;
                }
            }
        }
    }
}
#endif
