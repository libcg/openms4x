/*
 * cat_diag.c - MS42 catalyst / tank-leak diagnosis phase initializer (f_3D114)
 */
#include "ms42.h"


extern uint8  v_C187, v_C345, v_C424, v_C62E, v_CAA6, v_CAB0, v_E516;
extern uint16 w_CEA4, w_CFEC, w_D014, w_D028;
#if SW_GEN >= 0x0110C6
extern uint16 w_D000;
#define CAT_FLT_W1     w_D000
#define CAT_FLT_CLR    0x7FFF
#else
extern uint16 w_CF78;
#define CAT_FLT_W1     w_CF78
#define CAT_FLT_CLR    0xBFFF
#endif
#if SW_GEN >= 0x0110AD || SW_GEN < 0x0110AB
#define CAT_T1_BIAS    1
#else
#define CAT_T1_BIAS    2
#endif
extern uint16 w_D322, w_D324, w_D326, w_D32E, w_D330;
extern uint16 w_E33A, w_E424;
extern uint16 w_F9B4, w_F9B6, w_F9BE, w_F9C0, w_FB3E;
extern uint16 w_FD6C;

extern const uint8  c_48292, c_48293;
extern const uint8  c_49034[], c_4903D[], c_49046[], c_4904F[];
extern const uint8  c_52788[];
extern const uint16 c_4873A, c_48792;
extern const uint16 c_4CD1E[], c_4CD2E[], c_4CD3E[], c_4CD4E[], c_4CD5E[], c_4CD6E[], c_4CD7E[];

extern bit b_FD06_7;
extern bit b_FD26_0;
extern bit b_FD6C_3, b_FD6C_8, b_FD6C_11, b_FD6C_12, b_FD6C_15;
extern bit b_FD76_9, b_FD82_6, b_FD8E_15;
extern bit b_FDA6_9, b_FDA8_9;
#if SW_GEN >= 0x0110AB
#define CAT_T_AXIS v_C187
#endif
#if SW_GEN < 0x0110AB
extern bit b25_FD1A_0, b25_FD1A_1;
extern const uint8 c25_48E05[];
#define CAT_T_AXIS v_C424
#endif

extern void   f_3DD6E(void);                                /* 0110C6: 0x3DD6E */
extern void   f_24722(uint8 *o, const uint8 *t);            /* 0110C6: 0x24722 */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */
extern uint16 f_6085A(uint16 v, uint16 lo, uint16 hi);      /* 0110C6: 0x6085A */
extern void   f_60B40(const void *ax, uint8 v);             /* 0110C6: 0x60B40 */
extern uint16 f_60BEA(const void *tbl);                     /* 0110C6: 0x60BEA */

/* Initialize catalyst diagnosis phase timers, thresholds, and bank pointer. */
void f_3D114(void) /* 0110C6: 0x3D114 */
{
    uint16 t1;
    uint16 t2;

    b_FDA8_9 = 0;
    if (!b_FD76_9)
        b_FDA6_9 = 0;

    f_3DD6E();

#if SW_GEN < 0x0110AB
    b_FD6C_11 = 1;
    b_FD6C_12 = 1;
    b_FD6C_15 = 1;
    b25_FD1A_0 = 0;
    b25_FD1A_1 = 0;
    if (c_48292 == 0 || v_E516 == 1)
        w_FB3E = (uint16)&w_E33A;
    else
        w_FB3E = (uint16)&w_E424;
#endif

    if (!b_FD06_7) {
        if (v_C345 != 1) {
            f_60B40(c_49046, CAT_T_AXIS);
            w_F9B4 = f_60BEA(c_4CD5E);
            f_60B40(c_49034, CAT_T_AXIS);
            t1 = f_60BEA(c_4CD4E);
        } else {
            w_F9B4 = 1;
            t1 = (uint16)(c_4873A + c_48792) / 5 + CAT_T1_BIAS;
        }

        if ((w_D32E = f_60220(t1, w_F9B4)) != 0) {
            w_FD6C |= 0x0044;
            if (v_C345 != 1) {
                f_60B40(c_4903D, CAT_T_AXIS);
                w_F9B6 = f_6085A(f_60BEA(c_4CD2E), w_F9B4, 0xFFFF);
                #if SW_GEN >= 0x0110AB
                f_60B40(c_49034, CAT_T_AXIS);
#else
                f_60B40(c25_48E05, CAT_T_AXIS);
#endif
                t2 = f_60BEA(c_4CD1E);
            } else {
                w_F9B6 = 1;
                t2 = (uint16)(c_4873A + c_48792) / 5 + 1;
            }

#if SW_GEN >= 0x0110AB
            if ((w_D330 = f_60220(t2, w_F9B6)) != 0) {
                if (!b_FD6C_11 || v_C345 == 1) {
                    b_FD6C_11 = 0;
#if SW_GEN >= 0x0110AD
                    if (v_C345 != 1) {
                        f_60B40(c_49034, v_C187);
                        w_F9BE = f_60BEA(c_4CD3E);
                        w_F9C0 = f_60BEA(c_4CD6E);
                    }
#else
                    f_60B40(c_49034, v_C187);
                    w_F9BE = f_60BEA(c_4CD3E);
                    w_F9C0 = f_60BEA(c_4CD6E);
#endif
                    w_CEA4 = 0;
                    w_D322 = c_48792;
                    b_FD6C_3 = 0;
#if SW_GEN >= 0x0110AB
                    f_60B40(c_4904F, v_C424);
                    w_D324 = f_60BEA(c_4CD7E);
                    if (t2 < t1) {
                        b_FD6C_12 = 1;
                        b_FD6C_15 = 1;
                    } else {
                        b_FD6C_12 = 0;
                        b_FD6C_15 = 0;
                    }
                }
            } else {
                w_F9B6 = 0;
            }
        } else {
            w_F9B4 = 0;
            b_FD6C_11 = 1;
            b_FD6C_8 = 0;
            b_FD6C_12 = 1;
            b_FD6C_15 = 1;
        }
    } else {
#if SW_GEN >= 0x0110C6
        CAT_FLT_W1 &= 0x1FFF;
#else
        CAT_FLT_W1 &= 0x8FFF;
#endif
        b_FD6C_11 = 1;
        b_FD6C_8 = 0;
        b_FD6C_12 = 1;
        b_FD6C_15 = 1;
        if (v_C345 == 1)
            v_C345 = 2;
    }

    if (!b_FD6C_12 || c_48293 == 0 || v_C345 == 1) {
        w_D326 = 0;
        if (c_48293 == 0 && v_C345 != 1) {
            b_FD6C_12 = 1;
            if (b_FD26_0) {
                f_24722(&v_CAA6, c_52788);
                b_FD8E_15 = b_FD82_6;
                if (v_CAB0 & 0x20)
                    w_CFEC &= CAT_FLT_CLR;
            } else {
                v_C62E = 0;
            }
            w_CFEC &= CAT_FLT_CLR;
            CAT_FLT_W1 &= CAT_FLT_CLR;
            w_D014 &= CAT_FLT_CLR;
            w_D028 &= CAT_FLT_CLR;
        } else if (c_48292 == 0 || v_E516 == 1) {
            w_FB3E = (uint16)&w_E33A;
        } else {
            w_FB3E = (uint16)&w_E424;
        }
    }
#else
                    f_60B40(c_4904F, CAT_T_AXIS);
                    w_D324 = f_60BEA(c_4CD7E);
                    if (t2 >= t1) {
                        b_FD6C_12 = 0;
                        b_FD6C_15 = 0;
                    }
                }
            } else {
                w_F9B6 = 0;
            }
        } else {
            w_F9B4 = 0;
        }
    } else {
        CAT_FLT_W1 &= 0x8FFF;
        if (v_C345 == 1)
            v_C345 = 2;
    }

    w_D326 = 0;
    if (c_48293 == 0 && v_C345 != 1) {
        b_FD6C_12 = 1;
        if (b_FD26_0) {
            f_24722(&v_CAA6, c_52788);
            b_FD8E_15 = b_FD82_6;
            if (v_CAB0 & 0x20)
                w_CFEC &= CAT_FLT_CLR;
        } else {
            v_C62E = 0;
        }
        w_CFEC &= CAT_FLT_CLR;
        CAT_FLT_W1 &= CAT_FLT_CLR;
        w_D014 &= CAT_FLT_CLR;
        w_D028 &= CAT_FLT_CLR;
    }
#endif
#else
            if ((w_D330 = f_60220(t2, w_F9B6)) == 0) {
                w_F9B6 = 0;
            } else {
                b_FD6C_11 = 0;
                w_D322 = c_48792;
                b_FD6C_3 = 0;
                f_60B40(c_4904F, CAT_T_AXIS);
                w_D324 = f_60BEA(c_4CD7E);
                if (t2 >= t1) {
                    b_FD6C_12 = 0;
                    b_FD6C_15 = 0;
                }
            }
        } else {
            w_F9B4 = 0;
        }
    } else {
        CAT_FLT_W1 &= 0x8FFF;
        if (v_C345 == 1)
            v_C345 = 2;
    }

    w_D326 = 0;
    if (c_48293 == 0 && v_C345 != 1) {
        b_FD6C_12 = 1;
        if (b_FD26_0) {
            f_24722(&v_CAA6, c_52788);
            b_FD8E_15 = b_FD82_6;
            if (v_CAB0 & 0x20)
                w_CFEC &= CAT_FLT_CLR;
        } else {
            v_C62E = 0;
        }
        w_CFEC &= CAT_FLT_CLR;
        CAT_FLT_W1 &= CAT_FLT_CLR;
        w_D014 &= CAT_FLT_CLR;
        w_D028 &= CAT_FLT_CLR;
    }
#endif
}
