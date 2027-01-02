/*
 * hw_ign_init.c - MS42 CAPCOM ignition/injection timer hardware init (f_74AC0)
 */
#include "ms42.h"
#if SW_GEN >= 0x0110AB

extern volatile uint16 CC0ICW_FF78, CC1ICW_FF7A, CC2ICW_FF7C, CC3ICW_FF7E, CC4ICW_FF80, CC5ICW_FF82;
extern volatile uint16 CC0_FE80, CC1_FE82, CC2_FE84, CC3_FE86, CC4_FE88, CC5_FE8A;
extern volatile uint16 CCM0_FF52, CCM1_FF54;
extern volatile uint16 CC25_FE72, CCM6_FF26;
extern volatile uint16 CC25IC_F172, CC27IC_F18E;
extern bit b_FD30_0, b_FD30_1, b_FD30_2, b_FD30_3, b_FD30_4, b_FD30_5, b_FD30_6, b_FD30_7;
extern bit b_FD30_8, b_FD30_9, b_FD30_14, b_FD30_15;
extern bit b_FD32_1, b_FD32_2, b_FD32_4, b_FD32_5;
extern bit b_FD9A_0, b_FD9A_1, b_FD9A_2, b_FD9A_3, b_FD9A_4, b_FD9A_5;
extern bit b_FD9A_6, b_FD9A_7, b_FD9A_8, b_FD9A_9, b_FD9A_10, b_FD9A_11;
extern uint8  v_C424, v_E56C, v_E56E, v_E56F, v_E570, v_E571, v_E572, v_E573;
extern uint16 w_FC36, w_FC38, w_FC56, w_FC58, w_FC5A, w_FC5C, w_FC5E, w_FC60;
extern uint16 w_FC62, w_FC64, w_FC66, w_FC68;
extern const uint8 c_48290, c_483DF;
extern const uint8 c_4F455[], c_4F465[];

void f_74AC0(void) /* 0110C6: 0x74AC0 */
{
    b_FD30_0 = 1;
    b_FD30_3 = 0;
    if (v_C424 >= c_483DF)
        b_FD30_1 = 0;
    else
        b_FD30_1 = 1;
    if (c_48290 != 0)
        b_FD30_2 = 1;
    else
        b_FD30_2 = 0;
    if (v_E56C != 0)
        v_E56C = 0x3FU;
    w_FC38 = 0;
    w_FC36 = 0x1000U;
    w_FC62 = _pof(c_4F465);
    w_FC64 = _pag(c_4F465);
    w_FC66 = _pof(c_4F455);
    w_FC68 = _pag(c_4F455);

    b_FD9A_6 = 1;
    b_FD9A_0 = 1;
    b_FD30_4 = 0;
    b_FD30_7 = 0;
    w_FC56 = 0;
    v_E56E = 0;

    b_FD9A_7 = 1;
    b_FD9A_1 = 1;
    b_FD30_5 = 0;
    b_FD30_8 = 0;
    w_FC58 = 0;
    v_E56F = 0;

    b_FD9A_8 = 1;
    b_FD9A_2 = 1;
    b_FD30_6 = 0;
    b_FD30_9 = 0;
    w_FC5A = 0;
    v_E570 = 0;

    b_FD9A_9 = 1;
    b_FD9A_3 = 1;
    b_FD30_14 = 0;
    b_FD30_15 = 0;
    w_FC5C = 0;
    v_E571 = 0;

    b_FD9A_10 = 1;
    b_FD9A_4 = 1;
    b_FD32_1 = 0;
    b_FD32_2 = 0;
    w_FC5E = 0;
    v_E572 = 0;

    b_FD9A_11 = 1;
    b_FD9A_5 = 1;
    b_FD32_4 = 0;
    b_FD32_5 = 0;
    w_FC60 = 0;
    v_E573 = 0;

    CC25_FE72 = 0x0FFFU;
    _bfld(CC25IC_F172, 0x00FF, 0x005A);
    _bfld(CCM6_FF26, 0x00F0, 0x0050);
    _bfld(CC27IC_F18E, 0x00FF, 0x0053);

    CC0ICW_FF78 = 0x005CU;
    CC0_FE80 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x000F, 0x0000);

    CC4ICW_FF80 = 0x005DU;
    CC4_FE88 = 0x0FFFU;
    _bfld(CCM1_FF54, 0x000F, 0x0000);

    CC2ICW_FF7C = 0x005EU;
    CC2_FE84 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x0F00, 0x0000);

    CC5ICW_FF82 = 0x005FU;
    CC5_FE8A = 0x0FFFU;
    _bfld(CCM1_FF54, 0x00F0, 0x0000);

    CC1ICW_FF7A = 0x0060U;
    CC1_FE82 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x00F0, 0x0000);

    CC3ICW_FF7E = 0x0061U;
    CC3_FE86 = 0x0FFFU;
    _bfld(CCM0_FF52, 0xF000, 0x0000);
}

#else

extern volatile uint16 CC0ICW_FF78, CC1ICW_FF7A, CC2ICW_FF7C, CC3ICW_FF7E, CC4ICW_FF80, CC5ICW_FF82;
extern volatile uint16 CC0_FE80, CC1_FE82, CC2_FE84, CC3_FE86, CC4_FE88, CC5_FE8A;
extern volatile uint16 CCM0_FF52, CCM1_FF54;
extern volatile uint16 CC25_FE72, CCM6_FF26;
extern volatile uint16 CC25IC_F172, CC27IC_F18E;
extern bit b25_FD24_7, b25_FD24_8, b25_FD24_9, b25_FD24_10;
extern bit b25_FD24_11, b25_FD24_12, b25_FD24_13, b25_FD24_14, b25_FD24_15;
extern bit b25_FD26_0, b25_FD26_1, b25_FD26_2, b25_FD26_3, b25_FD26_4, b25_FD26_5, b25_FD26_6;
extern bit b25_FD8C_0, b25_FD8C_1, b25_FD8C_2, b25_FD8C_3, b25_FD8C_4, b25_FD8C_5;
extern bit b25_FD8C_6, b25_FD8C_7, b25_FD8C_8, b25_FD8C_9, b25_FD8C_10, b25_FD8C_11;
extern uint8  v25_E049, v25_E39C;
extern uint16 w25_FB3C, w25_FB3E;
extern const uint8 c25_4826B, c25_4839A;

void f_74AC0(void) /* 0110C6: 0x74AC0 */
{
    b25_FD24_7 = 1;
    b25_FD24_10 = 0;
    if (v25_E049 >= c25_4839A)
        b25_FD24_8 = 0;
    else
        b25_FD24_8 = 1;
    if (c25_4826B != 0)
        b25_FD24_9 = 1;
    else
        b25_FD24_9 = 0;
    if (v25_E39C != 0)
        v25_E39C = 0x3FU;
    w25_FB3E = 0;
    w25_FB3C = 0x1000U;

    b25_FD8C_6 = 1;
    b25_FD8C_0 = 1;
    b25_FD24_11 = 0;
    b25_FD24_14 = 0;

    b25_FD8C_7 = 1;
    b25_FD8C_1 = 1;
    b25_FD24_12 = 0;
    b25_FD24_15 = 0;

    b25_FD8C_8 = 1;
    b25_FD8C_2 = 1;
    b25_FD24_13 = 0;
    b25_FD26_0 = 0;

    b25_FD8C_9 = 1;
    b25_FD8C_3 = 1;
    b25_FD26_1 = 0;
    b25_FD26_2 = 0;

    b25_FD8C_10 = 1;
    b25_FD8C_4 = 1;
    b25_FD26_3 = 0;
    b25_FD26_4 = 0;

    b25_FD8C_11 = 1;
    b25_FD8C_5 = 1;
    b25_FD26_5 = 0;
    b25_FD26_6 = 0;

    CC25_FE72 = 0x0FFFU;
    _bfld(CC25IC_F172, 0x00FF, 0x005A);
    _bfld(CCM6_FF26, 0x00F0, 0x0050);
    _bfld(CC27IC_F18E, 0x00FF, 0x0053);

    CC0ICW_FF78 = 0x005CU;
    CC0_FE80 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x000F, 0x0000);

    CC4ICW_FF80 = 0x005DU;
    CC4_FE88 = 0x0FFFU;
    _bfld(CCM1_FF54, 0x000F, 0x0000);

    CC2ICW_FF7C = 0x005EU;
    CC2_FE84 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x0F00, 0x0000);

    CC5ICW_FF82 = 0x005FU;
    CC5_FE8A = 0x0FFFU;
    _bfld(CCM1_FF54, 0x00F0, 0x0000);

    CC1ICW_FF7A = 0x0060U;
    CC1_FE82 = 0x0FFFU;
    _bfld(CCM0_FF52, 0x00F0, 0x0000);

    CC3ICW_FF7E = 0x0061U;
    CC3_FE86 = 0x0FFFU;
    _bfld(CCM0_FF52, 0xF000, 0x0000);
}

#endif
