/*
 * tq_filt.c - MS42 torque target transition & damping filter (f_3820E)
 */
#include "ms42.h"


extern const uint8  c_4835C;
extern const uint16 c_4880C;
extern const uint8  c_4889E[], c_48C35[], c_48C3C[];
extern const uint16 c_490DC[], c_49370[], c_4937E[];
extern const uint8  c_4CE5E[], c_4DB42[], c_4DBA2[], c_4DBAE[];

extern uint8  v_C2F0, v_C42E, v_C60A;
#if SW_GEN >= 0x0110C6
extern uint8  v_C459, v_C45A, v_C45B;
#endif
extern uint8  v_F968, v_F96A, v_FA63, v_FAAF, v_FAB3;
extern uint16 w_CE58, w_E0A4, w_E0AC, w_E0AE, w_E0B2;
extern volatile uint16 w_E0B4, w_E0B6;
extern volatile uint16 w_E0C8, w_E0CA, w_E0CC, w_E0CE;
extern sint16 w_E0D0, w_E0D2;
extern uint16 w_E104, w_F968, w_F96A, w_FA5C, w_FAAE, w_FAB0, w_FAB2;

extern bit b_FD02_14, b_FD12_8, b_FD3A_4, b_FD3C_3;
#if SW_GEN >= 0x0110C6
extern bit b_FD3C_2, b_FD96_1;
#endif
extern bit b_FD40_5, b_FD46_3, b_FD46_4, b_FD5A_9, b_FD5A_10;
extern bit b_FD64_1, b_FD64_7;

extern void   f_38B50(void);
extern void   f_3A2F2(void);
extern sint16 f_60148(sint16 a, sint16 b);
extern uint16 f_60174(uint16 a, sint16 b);
extern uint8  add_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern sint16 f_604AE(sint16 a, sint16 b);
extern uint16 f_60578(uint16 a, uint16 b);
extern uint16 f_605F6(uint16 a, uint16 b);
extern sint16 f_606AA(sint16 a, uint16 b);
extern void   f_60882(const void *ax, uint8 x);
extern void   f_608CA(const void *ax, uint8 x);
extern void   f_60916(const void *ax, uint16 x);
extern void   f_6095A(const void *ax, uint16 x);
extern uint8  f_60A0C(const void *map);

void f_3820E(void) /* 0110C6: 0x3820E */
{
    uint16 tmp;
    uint16 prev_tq;
    sint16 damp;

    b_FD3A_4 = 1;
    w_E0CE = w_E0CC;
    w_E0CC = w_E0CA;
    w_E0CA = w_E0C8;
    w_E0C8 = w_FAAE;
    prev_tq = w_FAB0;

    f_3A2F2();

#if SW_GEN >= 0x0110AB
#if SW_GEN >= 0x0110C6
    if (b_FD02_14 && !b_FD96_1 && c_4880C > w_FA5C) {
#else
    if (b_FD02_14 && c_4880C > w_FA5C) {
#endif
        b_FD12_8 = 1;
        w_E104 = 0;
    } else if (b_FD12_8) {
        tmp = w_E104;
        w_E104 += 0x02C8U / c_4835C;
        if (tmp > w_E104) {
            w_E104 = 0xFFFFU;
            v_C2F0 = 0xFFU;
            b_FD12_8 = 0;
        }
    }

    if (b_FD12_8) {
        f_60916(c_49370, w_CE58 - 0x8000U);
        f_6095A(c_4937E, w_FAB2);
        w_F968 = f_60A0C(c_4DBAE);
        w_F96A = f_60578(0x00FFU - w_F968, w_E104);
        v_C2F0 = add_u8_sat(v_F96A, v_F968);
        w_E0AC = f_60578(w_FAB2, (uint16)v_C2F0 << 8);
    } else {
        w_E0AC = w_FAB2;
    }
#endif

    if (b_FD40_5 || b_FD46_3 || b_FD46_4) {
#if SW_GEN >= 0x0110C6
        if (b_FD3C_2) {
            tmp = v_C459 + (uint16)((uint16)v_C45A - 0x80U);
            if (tmp >= v_C45B)
                tmp = v_C45B;
        } else {
            tmp = v_FA63;
        }
        f_60882(c_48C35, (uint8)tmp);
#else
        f_60882(c_48C35, v_FA63);
#endif
        f_608CA(c_48C3C, v_FAB3);
#if SW_GEN >= 0x0110AB
        w_E0AC = f_605F6(w_E0AC, (uint16)f_60A0C(c_4DBA2) << 8);
    }
#else
        w_E0AC = f_605F6(w_FAB2, (uint16)f_60A0C(c_4DBA2) << 8);
    } else {
        w_E0AC = w_FAB2;
    }
#endif

    if (b_FD64_1) {
        if (b_FD64_7 || w_E0A4 < w_E0AC)
            w_FAB0 = w_E0A4;
        else
            w_FAB0 = w_E0AC;
    } else {
        if (w_E0A4 > w_E0AC)
            w_FAB0 = w_E0A4;
        else
            w_FAB0 = w_E0AC;
    }

    w_E0D0 = f_601CC(w_FAB0, prev_tq);
    f_60916(c_490DC, w_FAB0);
    f_608CA(c_4889E, v_C42E);
    tmp = f_60A0C(c_4CE5E);
    w_E0D2 = f_604AE(w_E0D2, -(tmp << 7));
    damp = f_606AA(w_E0D0, f_60578((uint16)f_60A0C(c_4DB42) << 8, (uint16)(uint8)tmp << 7));
    w_E0D2 = f_60148(w_E0D2, damp);
    if (w_E0D2 == (sint16)0x8000)
        w_E0D2++;
    w_E0B6 = f_60174(w_FAB0, -w_E0D2);
    if (w_E0D0 >= 0 && w_FAB0 >= w_E0B6) {
        w_E0B6 = w_FAB0;
        w_E0D2 = 0;
    }
    w_E0B4 = f_601AE(w_E0B6, w_E0B2);
    if ((b_FD5A_9 && b_FD3C_3 && w_E0AE < w_E0B4) || (b_FD5A_10 && w_E0AE > w_E0B4))
        w_FAAE = w_E0AE;
    else
        w_FAAE = w_E0B4;
    v_C60A = v_FAAF;
    f_38B50();
}

