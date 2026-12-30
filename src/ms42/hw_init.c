/* hw_init.c - MS42 engine-stop / stall state and hardware reset (f_22E08). */
#include "ms42.h"

extern void f_197E0(void);                              /* 0110C6: 0x197E0 */
extern void f_19836(void);                              /* 0110C6: 0x19836 */
extern void f_1A262(void);                              /* 0110C6: 0x1A262 */
extern void f_1D6DE(void);                              /* 0110C6: 0x1D6DE */
extern void f_1D70A(void);                              /* 0110C6: 0x1D70A */
extern void f_1F64E(void);                              /* 0110C6: 0x1F64E */
extern void f_24AEC(void);                              /* 0110C6: 0x24AEC */
extern void f_24BD6(uint8 *p);                          /* 0110C6: 0x24BD6 */
extern void f_2DB92(void);                              /* 0110C6: 0x2DB92 */
extern void f_3006E(void);                              /* 0110C6: 0x3006E */
extern void f_31882(void);                              /* 0110C6: 0x31882 */
extern void f_3BC46(void);                              /* 0110C6: 0x3BC46 */
extern void f_3C438(void);                              /* 0110C6: 0x3C438 */
extern void f_3C62E(void);                              /* 0110C6: 0x3C62E */
extern void f_3DCC8(void);                              /* 0110C6: 0x3DCC8 */
extern uint16 f_601AE(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern uint16 f_60220(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern uint8 f_606E2(uint8 a, uint8 b);                 /* 0110C6: 0x606E2 */
extern void f_60882(const void *ax, uint8 v);           /* 0110C6: 0x60882 */
extern void f_608CA(const void *ax, uint8 v);           /* 0110C6: 0x608CA */
extern uint8 f_60A0C(const void *map);                  /* 0110C6: 0x60A0C */
extern void f_60B40(const void *ax, uint8 v);           /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(const void *tbl);                  /* 0110C6: 0x60BDE */
extern void f_75608(void);                              /* 0110C6: 0x75608 */
extern void f_75CCC(uint16 *a, uint16 *b, uint16 c, uint16 d); /* 0110C6: 0x75CCC */

extern volatile uint16 CCM4_FF22, CCM5_FF24, CC18_FE64;
extern volatile uint16 pw0_FE30, pw1_FE32;
extern volatile uint16 w_F162, w_F168, e_F162, e_F164, e_F168, e_F052;
extern bit P7_FFD0_0, P7_FFD0_1, P8_FFD4_0, P8_FFD4_1, P8_FFD4_4, P8_FFD4_5;
extern bit PWMCON0_FF30_0, PWMCON0_FF30_1, PWMCON1_FF32_0, PWMCON1_FF32_1;
extern bit e_F160_6;

extern volatile uint16 w_FD3C;
extern uint16 w_FD3E, w_FD40, w_FD44, w_FD46, w_FD48, w_FD4A;
extern uint16 w_FD50, w_FD52, w_FD56, w_FD60, w_FD66, w_FD68, w_FD6A;

extern bit b_FD02_8, b_FD02_9;
extern bit b_FD04_0;
extern bit b_FD06_8, b_FD06_10, b_FD06_14, b_FD06_15;
extern bit b_FD08_0, b_FD08_15;
extern bit b_FD0A_0, b_FD0A_1, b_FD0A_2, b_FD0A_4, b_FD0A_5, b_FD0A_6;
extern bit b_FD0C_6, b_FD0C_7, b_FD0C_8, b_FD0C_9, b_FD0C_10, b_FD0C_12, b_FD0C_13, b_FD0C_14, b_FD0C_15;
extern bit b_FD0E_1, b_FD0E_4, b_FD0E_5, b_FD0E_9, b_FD0E_10, b_FD0E_11, b_FD0E_12, b_FD0E_13, b_FD0E_15;
extern bit b_FD10_0, b_FD10_7, b_FD10_8, b_FD10_9;
extern bit b_FD12_10, b_FD12_11, b_FD12_14;
extern bit b_FD14_12;
extern bit b_FD16_11, b_FD16_13, b_FD16_14, b_FD16_15;
extern bit b_FD18_2, b_FD18_3;
extern bit b_FD1C_5, b_FD1C_7, b_FD1C_8;
extern bit b_FD26_0, b_FD26_3, b_FD26_6, b_FD26_9, b_FD26_12;
extern bit b_FD2C_0;
extern bit b_FD2E_12, b_FD2E_13;
extern bit b_FD3A_6, b_FD3A_10;
extern bit b_FD40_4, b_FD40_5, b_FD40_6, b_FD40_9, b_FD40_10, b_FD40_11, b_FD40_14, b_FD40_15;
extern bit b_FD42_12, b_FD42_13, b_FD42_14;
extern bit b_FD44_0, b_FD44_1, b_FD44_3, b_FD44_4, b_FD44_5, b_FD44_6;
extern bit b_FD44_8, b_FD44_9, b_FD44_10, b_FD44_12, b_FD44_13, b_FD44_14;
extern bit b_FD46_3, b_FD46_14;
extern bit b_FD4A_0, b_FD4A_1, b_FD4A_6, b_FD4A_8;
extern bit b_FD54_10, b_FD54_11;
extern bit b_FD56_0, b_FD56_3, b_FD56_4, b_FD56_6, b_FD56_11;
extern bit b_FD62_0;
extern bit b_FD66_2, b_FD66_4;
extern bit b_FD76_13, b_FD78_2, b_FD78_8, b_FD7A_0, b_FD7A_1, b_FD7E_13;
extern bit b_FD82_6;
extern bit b_FD8C_3, b_FD8C_4, b_FD8C_5, b_FD8C_6, b_FD8C_7, b_FD8C_8, b_FD8C_13;
extern bit b_FDA4_8, b_FDA4_9, b_FDA4_12, b_FDA4_13;
extern bit b_FDA6_1, b_FDA6_13, b_FDA6_14;
extern bit b_FDA8_1, b_FDA8_13, b_FDA8_14;

extern uint8 v_C17F, v_C188, v_C191, v_C192, v_C193, v_C198, v_C199, v_C1A6, v_C1AA, v_C1AB;
extern uint8 v_C1C0, v_C1C4, v_C1C8, v_C1C9, v_C1CA, v_C1CB, v_C1D3;
extern uint16 w_C1EA, w_C1F4;
extern uint8 v_C1EE, v_C1F0, v_C1F1, v_C1F8, v_C1FA, v_C1FB;
extern uint8 v_C309, v_C30A, v_C323, v_C324, v_C325, v_C327, v_C328, v_C332;
extern uint8 v_C338, v_C33A, v_C33B, v_C33E, v_C341, v_C37A, v_C37C;
extern uint8 v_C424, v_C427, v_C43B, v_C45A, v_C461;
extern uint8 v_C611, v_C624;
extern uint8 v_C956[], v_C962[], v_C96E[], v_C97A[], v_C986[], v_C992[];
extern uint8 v_CE48, v_CE49, v_CE64;
extern uint8 v_CE89;
extern uint16 w_CE60, w_CE8A, w_CE8C, w_CE8E, w_CE90, w_CE92, w_CEA0, w_CEA2;
extern uint16 w_CF24, w_CF3C, w_CF46;
extern uint8 v_CF40, v_CF42, v_CF43, v_CF4A, v_CF4C, v_CF4D;
extern uint16 w_D044, w_D068, w_D072, w_D076, w_D078, w_D07A;
extern uint8 v_D08D, v_D08E, v_D090, v_D091, v_D092;
extern uint8 v_D196, v_D197, v_D19F, v_D1AE, v_D1AF;
extern uint16 w_D1B2, w_D1D6, w_D1E0, w_D1E4, w_D1E6, w_D1E8;
extern uint8 v_D1FB, v_D1FC, v_D1FE, v_D1FF, v_D200;
extern uint8 v_D304, v_D305, v_D30D, v_D31C, v_D31D;
extern uint16 w_D31E, w_D340;
extern uint16 w_E082, w_E084, w_E08A, w_E08E, w_E090;
extern uint16 w_E1DC, w_E1E2, w_E1E4, w_E1E6, w_E1EC, w_E1EE, w_E1F0;
extern uint8 v_E277;
extern uint16 w_E328, w_E32A, w_E33C, w_E39C, w_E39E;
extern uint16 w_E426, w_E486, w_E488;
extern uint16 w_E510;
extern uint8 v_E53C, v_E53D, v_E53E, v_E53F, v_E540, v_E541, v_E542, v_E569, v_E56D;
extern uint8 v_F919;
extern uint16 w_F97C, w_F97E, w_F980, w_F988, w_F98A, w_F992, w_F996, w_F998;
extern uint16 w_F99C, w_F99E, w_F9A0, w_F9A6, w_F9A8, w_F9AA, w_F9AC, w_F9AE;
extern uint16 w_F9C2, w_F9C4, w_F9C8, w_F9CA, w_F9CC, w_F9D0;
extern uint16 w_F9E2, w_F9E4, w_F9EA, w_F9EC, w_F9F2, w_F9F4, w_F9FE;
extern uint16 w_FA26, w_FA3E, w_FA44, w_FA48, w_FA4A, w_FA5E, w_FA60, w_FA68;
extern uint16 w_FA72, w_FA74, w_FA76, w_FA78, w_FA7A, w_FA7C;
extern uint16 w_FBE4, w_FBE6, w_FC88, w_FC8A;

extern const uint8 c_4830A, c_4830B, c_4830C, c_4830D, c_48355, c_48372, c_48375;
extern const uint16 c_4875C;
extern const sint8 c_48847, c_48848;
extern const uint8 c_48BD8[], c_48D66[], c_48D6D[];
extern const uint8 c_4DEC7[], c_4F6E0[];

/* Engine-stop / stall state and actuator reset (counterpart of MS43 hw_init.c). */
#if SW_GEN >= 0x0110AB
void f_22E08(void) /* 0110C6: 0x22E08 */
{
    w_FD3C = 1;
    w_FD40 = w_FD40 & 0x0240;
    w_FD44 = 0;
    w_FD46 = 0;
    w_FD3E = w_FD3E;
    f_1A262();
    b_FD02_8 = 0;
    b_FD02_9 = 0;
    f_75608();
    w_FA44 = 0;
    w_FA3E = 0;
    w_FA26 = 0;
    w_FA48 = 0;
    w_FA4A = 0;
    w_CE60 = 0;
    w_FA60 = w_FA5E = 0x4F00;
    v_E53D = 0xB0;
    v_E53E = 0xB0;
    v_E53F = 0xB0;
    v_E540 = 0xB0;
    v_E541 = 0xB0;
    v_E542 = 0xB0;
    w_E39E = 0;
    w_E488 = 0;
    v_E569 = 0;
    v_C309 = 0;
    w_FD66 &= 0xFFE1;
    w_F9C8 = 0;
    w_F9CA = 0;
    b_FD14_12 = 0;
    b_FD66_4 = 0;
    w_D076 = 0;
    w_D078 = 0;
    w_D07A = 0;
    v_D08E = c_4830B;
    v_D08D = c_4830B;
    v_D1AE = 0;
    v_D092 = 0;
    v_D090 = c_4830B;
#if SW_GEN >= 0x0110C6
    v_D091 = c_4830B;
#endif
    v_D1AF = 0;
    w_D072 = 0;
    w_FD68 = 0;
    w_D068 = c_48848 + 0x0200;
    w_D044 = 0;
    w_D1E4 = 0;
    w_D1E6 = 0;
    w_D1E8 = 0;
    v_D1FB = c_4830A;
    v_D31C = 0;
    v_D200 = 0;
    v_D31D = 0;
    w_D1E0 = 0;
    v_D1FC = c_4830A;
    v_D1FE = c_4830A;
#if SW_GEN >= 0x0110C6
    v_D1FF = c_4830A;
#endif
    w_FD6A = 0;
    w_D1D6 = c_48847 + 0x0558;
    w_D1B2 = 0;
    f_24BD6(v_C956);
    b_FD8C_3 = b_FD82_6;
    f_24BD6(v_C96E);
    b_FD8C_5 = b_FD82_6;
    f_24BD6(v_C962);
    b_FD8C_4 = b_FD82_6;
    f_24BD6(v_C97A);
    b_FD8C_6 = b_FD82_6;
    f_24BD6(v_C992);
    b_FD8C_8 = b_FD82_6;
    f_24BD6(v_C986);
    b_FD8C_7 = b_FD82_6;
    b_FD66_2 = 0;
    if (w_F162 != 0) {
        _bfld(CCM4_FF22, 0x00F0, 0x0000);
        _bfld(e_F162, 0x00FF, 0x0000);
        P7_FFD0_0 = 0;
        PWMCON1_FF32_0 = 1;
        PWMCON0_FF30_0 = 1;
        b_FD2E_12 = 1;
    }
    v_D196 = c_48375;
    if (!b_FD7A_0)
        v_D197 = f_606E2(v_D196, v_C30A);
    else
        v_D197 = v_D19F;
    pw0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3) >> 16);
    _bfld(w_FD68, 0x0007, 0x0002);
    if (w_F168 != 0) {
        _bfld(CCM5_FF24, 0x000F, 0x0000);
        _bfld(e_F168, 0x00FF, 0x0000);
        P7_FFD0_1 = 0;
        PWMCON1_FF32_1 = 1;
        PWMCON0_FF30_1 = 1;
        b_FD2E_13 = 1;
    }
    v_D304 = c_48372;
    if (!b_FD7A_1)
        v_D305 = f_606E2(v_D304, v_C30A);
    else
        v_D305 = v_D30D;
    pw1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3) >> 16);
    _bfld(w_FD6A, 0x0007, 0x0002);
    w_D31E = f_60220(f_60220(f_601AE(f_601AE(c_4830D, c_4830C) >> 1, 0x0093), c_4830B), c_4830A);
    f_2DB92();
    f_3DCC8();
    w_F9CC = 0;
    v_C341 = 0;
    v_C191 = 0;
    _bfld(w_FD48, 0x0300, 0x0000);
    _bfld(w_FD48, 0x00FF, 0x0000);
    w_F9F2 = 0;
    f_1F64E();
    b_FD40_14 = 0;
    v_C332 &= 0xFD;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
    v_C43B = 0;
    f_1F64E();
    b_FD40_15 = 0;
    w_FA44 = 0;
    w_FD60 = 0;
    w_F988 = 0;
    w_F98A = 0;
    w_F9C4 = 0;
    v_CE49 = 0;
    b_FD10_9 = 0;
    b_FD1C_7 = 0;
#if SW_GEN >= 0x0110C6
    b_FD10_7 = 0;
#endif
    v_CE48 = 0;
    b_FD10_8 = 0;
    _bfld(w_FD56, 0x0800, 0x0000);
    _bfld(w_FD56, 0x0003, 0x0000);
    b_FD2C_0 = 0;
#if SW_GEN >= 0x0110C6
    v_E53C = 0;
    w_FBE6 = 0;
    w_FBE4 = 0;
#endif
    b_FD40_11 = 0;
    b_FD4A_8 = 0;
    w_CF24 = 0;
    b_FD4A_0 = 0;
    b_FD4A_1 = 0;
    w_E1DC = 0;
    v_C461 = 0x80;
    b_FD56_4 = 0;
    b_FD56_0 = 0;
    b_FD56_11 = 0;
#if SW_GEN >= 0x0110C6
    b_FD06_15 = 0;
    b_FD06_14 = 0;
    b_FD08_0 = 0;
    w_F992 = 0;
#else
    b_FD06_10 = 0;
#endif
    b_FD40_4 = 0;
    w_E32A = 0x1000;
    b_FD40_10 = 0;
    w_E328 = 0;
    b_FD3A_6 = 0;
    b_FD4A_6 = 0;
    b_FD40_5 = 0;
    w_F99E = 0;
    w_F996 = 0;
    w_F9A6 = 0;
    b_FD44_4 = 0;
    w_E08A = 0;
    b_FD44_5 = 0;
    b_FD46_3 = 0;
    v_C45A = 0x80;
    w_FA68 = 0;
    w_E08E = 0;
    b_FD44_9 = 0;
    b_FD44_10 = 0;
    b_FD44_8 = 0;
    w_FA7A = 0x8000;
    w_F9A8 = 0;
    b_FD44_13 = 0;
    b_FD44_14 = 0;
    b_FD44_12 = 0;
    w_E090 = 0;
    w_F9AA = 0;
    w_FA7C = w_FA7A;
    b_FD12_10 = 0;
    b_FD12_11 = 0;
    f_3006E();
    v_C1C0 = 0;
    v_C37C = 0;
    b_FD0C_6 = 0;
    b_FD0C_7 = 0;
    b_FD0E_9 = 0;
    b_FD0C_12 = 0;
    b_FD0C_10 = 0;
    b_FD0C_9 = 0;
    b_FD0C_8 = 0;
    b_FD0E_10 = 0;
    v_C1C4 = 0;
    b_FD26_3 = 0;
    b_FDA4_12 = 0;
    P8_FFD4_4 = 1;
    v_CF40 = 0;
    v_CF42 = 0;
    v_CF43 = 0;
    w_CF3C = 0;
    (w_E33C &= 0xFFDF,
     w_F9EC = 0, w_F9E2 = 0,
     _bfld(CCM4_FF22, 0x000F, 0x0000),
     e_F160_6 = 0, e_F160_6 = 0,
     b_FDA4_12 = 0, P8_FFD4_4 = 1,
     b_FDA4_13 = 0, P8_FFD4_5 = 1,
     b_FD0C_15 = 0, b_FD0C_14 = 0, b_FD0C_13 = 0, b_FD26_9 = 0,
     b_FDA4_13 = 0, P8_FFD4_5 = 1,
     v_CF4A = 0, v_CF4C = 0, v_CF4D = 0, w_CF46 = 0,
     w_E426 &= 0xFFDF);
    v_C1C9 = 0;
    b_FD0E_1 = 0;
    b_FD0E_11 = 0;
    b_FD26_6 = 0;
    b_FDA4_8 = 0;
    P8_FFD4_0 = 1;
    v_C1EE = 0;
    v_C1F0 = 0;
    v_C1F1 = 0;
    w_C1EA = 0;
    (w_E33C &= 0xFFBF,
     v_C1C8 = 0, w_F9F4 = 0,
     b_FD0E_4 = 0, b_FD0E_5 = 0, b_FD26_12 = 0, b_FDA4_9 = 0, P8_FFD4_1 = 1,
     v_C1F8 = 0, v_C1FA = 0, v_C1FB = 0, w_C1F4 = 0,
     w_E426 &= 0xFFBF);
    b_FD0E_4 = 0;
    w_F97C = 0;
    w_F998 = 0;
    w_FD50 = 0;
    w_FD52 = 0;
    w_E510 = 0x8000;
    v_C1CA = 0;
    v_C1CB = 0;
    v_C1D3 = 0x10;
    b_FD0E_12 = 0;
    b_FD54_11 = 0;
    if (b_FD40_6)
        v_C1AA = 0;
    w_E1E4 = 0;
    w_E1E2 = 0;
    w_E1E6 = 0;
    v_C198 = 0;
    w_E39C = 0;
    b_FD0A_0 = 0;
    b_FD0A_1 = 0;
    b_FD0A_2 = 0;
    b_FD40_6 = 0;
    w_FD4A &= 0xF5FF;
    if (b_FD40_9)
        v_C1AB = 0;
    w_E1EE = 0;
    w_E1EC = 0;
    w_E1F0 = 0;
    v_C199 = 0;
    w_E486 = 0;
    b_FD0A_4 = 0;
    b_FD0A_5 = 0;
    b_FD0A_6 = 0;
    b_FD40_9 = 0;
    w_FD4A &= 0xEBFF;
    b_FD62_0 = 0;
    w_F9C2 = 0;
    b_FD12_14 = 0;
    w_F9A0 = 0;
#if SW_GEN >= 0x0110C6
    if (b_FD16_11) {
        v_C324 = v_CE89;
        f_60882(c_48D66, v_C424);
        f_608CA(c_48D6D, (uint8)(v_C37A + 0x80));
        v_CE89 = f_60A0C(c_4DEC7);
        if (v_C324 > v_CE89)
            v_CE89 = v_C324;
    }
#endif
    if (b_FD04_0) {
        v_C327 = c_48355;
        v_C328 = 0;
        b_FD16_15 = 0;
#if SW_GEN < 0x0110C6
        if (b_FD16_11) {
            v_C324 = v_CE89;
            f_60882(c_48D66, v_C424);
            f_608CA(c_48D6D, (uint8)(v_C37A + 0x80));
            v_CE89 = f_60A0C(c_4DEC7);
            if (v_C324 > v_CE89)
                v_CE89 = v_C324;
        }
#endif
        if (b_FD16_14) {
            b_FD16_14 = 0;
            w_CE8A = 0;
            f_60B40(c_48BD8, (uint8)v_CE89);
            v_C325 = f_60BDE(c_4F6E0);
            if (!b_FD16_13) {
                f_75CCC(&w_FC8A, &w_FC88, 0x61A8, (uint16)v_C325 << 8);
                e_F164 = 0x0054;
                CC18_FE64 = e_F052;
                _bfld(CCM4_FF22, 0x0F00, 0x0D00);
                b_FD16_13 = 1;
            }
            f_75CCC(&w_FC8A, &w_FC88, 0x61A8, (uint16)v_C325 << 8);
            w_F9FE = c_4875C + 1;
        } else {
            w_F9FE = 0;
        }
    }
    if (b_FD06_8) {
#if SW_GEN >= 0x0110C6
        b_FD06_8 = 0;
        v_C17F = v_C424;
        v_C323 = v_C427;
        v_C33E = v_E277;
        if (b_FD18_2) {
            b_FD18_2 = 0;
            v_C33A = 0;
        } else if (v_C33A < 0x0A) {
            v_C33A++;
        }
        if (b_FD18_3) {
            b_FD18_3 = 0;
            v_C33B = 0;
        } else if (v_C33B < 0x0A) {
            v_C33B++;
        }
        if (!b_FD8C_13 && b_FD1C_8)
            w_CE92 = w_D340;
        else
            w_CE92 = w_CE90;
#else
        v_C17F = v_C424;
        v_C323 = v_C427;
        b_FD06_8 = 0;
#endif
    }
#if SW_GEN >= 0x0110C6
    w_CEA0 = 0;
    w_CEA2 = 0;
    v_C338 = 0;
#endif
    b_FDA8_1 = 0;
    if (!b_FD78_8)
        b_FDA6_1 = 0;
    w_F97E = 0;
    w_F99C = 0;
    w_F980 = 0;
    w_F9EA = 0;
    b_FD42_13 = 0;
    b_FD42_14 = 0;
    b_FD42_14 = 0;
    b_FD42_12 = 0;
    b_FD46_14 = 0;
    if (w_F9E4 > 0) {
        v_C1A6 = v_C424;
        w_F9E4 = 0;
    }
    v_C188 = v_C424;
    b_FD1C_5 = 0;
    v_C611 = 0xFF;
    b_FD44_1 = 0;
    b_FD44_3 = 0;
    b_FD56_6 = 0;
    b_FD56_3 = 0;
    b_FD0E_15 = 0;
    b_FD0E_13 = 0;
    w_FA72 = 0;
    w_FA74 = 0;
    w_FA76 = 0;
    b_FD44_6 = 0;
    w_F9AC = 0;
    w_F9AE = 0;
    w_F9D0 = 0;
    w_FA78 = 0;
    b_FD44_0 = 0;
    b_FDA8_14 = 0;
    if (!b_FD78_2)
        b_FDA6_14 = 0;
    v_C192 &= 0xC0;
    v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
    b_FD08_15 = 0;
    w_CE8C = 0;
    w_CE8E = 0;
    w_E084 = w_E082 = 0x8000;
    b_FD10_0 = 0;
    f_1D6DE();
    if (!b_FD26_0) {
        b_FD54_10 = 0;
        f_197E0();
        f_31882();
        f_3BC46();
        f_24AEC();
        b_FD3A_10 = 0;
        b_FD7E_13 = 0;
        f_1D70A();
        f_3C62E();
        f_3C438();
    } else {
        f_19836();
    }
}

#else /* SW_GEN < 0x0110AB */

extern void f_14F52(void);
extern void f25_1F83C(void);
extern void f25_20000(void);
extern void f_3B79E(void);
extern void f25_367A2(void);
extern void f_3C7D6(void);
extern uint8 f_60C2C(const void *tbl);

extern volatile uint16 w25_FD2E;
extern uint16 w25_FD30, w25_FD32, w25_FD36, w25_FD38, w25_FD3C, w25_FD42, w25_FD48, w25_FD4A, w25_FD4C;
extern uint16 w25_FD52, w25_FD58, w25_FD5A, w25_FD5C;

extern bit b25_FD02_8, b25_FD02_14;
extern bit b25_FD04_6, b25_FD04_7, b25_FD04_8, b25_FD04_9, b25_FD04_10, b25_FD04_12, b25_FD04_13, b25_FD04_14, b25_FD04_15;
extern bit b25_FD06_1, b25_FD06_4, b25_FD06_8, b25_FD06_9, b25_FD06_10;
extern bit b25_FD08_11, b25_FD08_12, b25_FD08_13;
extern bit b25_FD0C_3, b25_FD0C_10, b25_FD0C_12, b25_FD0C_15;
extern bit b25_FD0E_0, b25_FD0E_10;
extern bit b25_FD10_10;
extern bit b25_FD12_9, b25_FD12_11, b25_FD12_13, b25_FD12_14;
extern bit b25_FD18_15;
extern bit b25_FD1A_9, b25_FD1A_12, b25_FD1A_15;
extern bit b25_FD1C_2, b25_FD1C_5;
extern bit b25_FD20_9;
extern bit b25_FD32_4, b25_FD32_5, b25_FD32_6, b25_FD32_9, b25_FD32_10, b25_FD32_11, b25_FD32_14, b25_FD32_15;
extern bit b25_FD34_12, b25_FD34_13, b25_FD34_14;
extern bit b25_FD36_0, b25_FD36_1, b25_FD36_3, b25_FD36_4, b25_FD36_5, b25_FD36_6;
extern bit b25_FD36_8, b25_FD36_9, b25_FD36_10, b25_FD36_12, b25_FD36_13, b25_FD36_14;
extern bit b25_FD38_3, b25_FD38_14;
extern bit b25_FD3A_6, b25_FD3A_10;
extern bit b25_FD40_6;
extern bit b25_FD44_0;
extern bit b25_FD48_0, b25_FD48_1, b25_FD48_3, b25_FD48_6, b25_FD48_8;
extern bit b25_FD52_0, b25_FD52_3, b25_FD52_4, b25_FD52_6;
extern bit b25_FD58_2, b25_FD58_4;
extern bit b25_FD70_11;
extern bit b25_FD72_13, b25_FD74_2, b25_FD74_8, b25_FD76_0, b25_FD76_1;
extern bit b25_FD80_4, b25_FD80_5, b25_FD80_6, b25_FD80_7, b25_FD80_8, b25_FD80_9;
extern bit b25_FD96_8, b25_FD96_9, b25_FD96_12, b25_FD96_13;
extern bit b25_FD98_1, b25_FD98_13, b25_FD98_14;
extern bit b25_FD9A_1, b25_FD9A_13, b25_FD9A_14;

extern uint16 w25_C170, w25_C176, w25_C17E, w25_C180, w25_C18E;
extern uint16 w25_C29C, w25_C2A2, w25_C2A8, w25_C2AA, w25_C2AC, w25_C2AE;
extern uint8  v25_C3A6, v25_C3A7, v25_C3AC, v25_C3AE, v25_C3AF, v25_C3B0, v25_C3B1, v25_C3B6, v25_C3B8, v25_C3B9;
extern uint16 w25_C3A8, w25_C3B2, w25_C3CA, w25_C42E;
extern uint16 w25_C54C, w25_C558, w25_C55C, w25_C55E, w25_C560;
extern uint8  v25_C551, v25_C553, v25_C56A, v25_C56B, v25_C56D, v25_C56F;
extern uint8  v25_C673, v25_C674, v25_C67D, v25_C689, v25_C68A;
extern uint16 w25_C68E, w25_C7AC, w25_C7B8, w25_C7BC, w25_C7BE, w25_C7C0;
extern uint8  v25_C7B1, v25_C7B3, v25_C7CA, v25_C7CB, v25_C7CD, v25_C7CF;
extern uint8  v25_C8D3, v25_C8D4, v25_C8DD, v25_C8E9, v25_C8EA;
extern uint16 w25_C8EE, w25_C8F0, w25_C8F2, w25_C8F8, w25_C8FC, w25_C8FE;
extern uint16 w25_C902, w25_C904, w25_C906, w25_C954;
extern uint8  v25_C957;
extern uint16 w25_CA20, w25_CA22;
extern uint8  v25_CA3C, v25_CA42, v25_CA46, v25_CA47, v25_CA48, v25_CA49, v25_CA4C, v25_CA4D, v25_CA4E;
extern uint8  v25_CA53, v25_CA55, v25_CA8F, v25_CAEA, v25_CAEB;
extern uint8  v25_CCAC, v25_CCBC, v25_CCC0, v25_CCC1;
extern uint8  v25_CCCE, v25_CCCF, v25_CCD4, v25_CCD6, v25_CCD7, v25_CCD8, v25_CCD9, v25_CCDE, v25_CCE0, v25_CCE1;
extern uint16 w25_CCD0, w25_CCDA;
extern uint8  v25_CCEB, v25_CCEC, v25_CCF4, v25_CD1F;
extern uint8  v25_D05E[], v25_D06A[], v25_D076[], v25_D082[], v25_D08E[], v25_D09A[];
extern uint16 w25_E018, w25_E01E, w25_E020;
extern uint8  v25_E049, v25_E04D, v25_E070, v25_E072, v25_E0F4, v25_E0FF;
extern uint16 w25_E1AE, w25_E20E, w25_E210, w25_E280, w25_E2E0, w25_E2E2;
extern uint8  v25_E373, v25_E374, v25_E375, v25_E376, v25_E377, v25_E378, v25_E399, v25_E39D;
extern uint16 w25_E3E2, w25_E3E4, w25_E3EC, w25_E3EE, w25_E3F0, w25_E3F8, w25_E3FA;
extern uint16 w25_E404, w25_E406, w25_E40A, w25_E40C, w25_E40E;
extern uint16 w25_E41E, w25_E420, w25_E424, w25_E426, w25_E428, w25_E42A, w25_E42C;
extern uint16 w25_E43A, w25_E43C, w25_E446, w25_E448, w25_E44A, w25_E44C, w25_E45A, w25_E45C;
extern uint16 w25_F974;
extern uint8  v25_F9D6, v25_F9E1, v25_F9EF, v25_F9F0, v25_F9F2, v25_F9F3, v25_F9F4, v25_F9F5, v25_F9FC;
extern uint16 w25_FB64, w25_FB66;

extern const uint8 c25_482E0, c25_482E1, c25_482E2, c25_482E3, c25_48323, c25_4833A, c25_4833D;
extern const sint8 c25_4869B, c25_4869C;
extern const uint8 c25_48A05[], c25_48B87[], c25_48B8E[];
extern const uint8 c25_4DBC6[], c25_4EFE9[];

void f_22E08(void) /* 0110C6: 0x22E08 */
{
    w25_FD2E = 1;
    w25_FD32 = w25_FD32 & 0x0240;
    w25_FD36 = 0;
    w25_FD38 = 0;
    w25_FD30 = w25_FD30;
    f_1A262();
    b25_FD0C_15 = 0;
    b25_FD0E_0 = 0;
    f_75608();
    w25_C176 = 0;
    w25_C170 = 0;
    w25_F974 = 0;
    w25_C17E = 0;
    w25_C180 = 0;
    w25_C18E = 0;
    w25_E020 = w25_E01E = 0x4F00;
    v25_E373 = 0xB0;
    v25_E374 = 0xB0;
    v25_E375 = 0xB0;
    v25_E376 = 0xB0;
    v25_E377 = 0xB0;
    v25_E378 = 0xB0;
    w25_E210 = 0;
    w25_E2E2 = 0;
    v25_E399 = 0;
    v25_CAEA = 0;
    w25_FD58 &= 0xFFE1;
    w25_E424 = 0;
    b25_FD10_10 = 0;
    b25_FD58_4 = 0;
    w25_E3E2 = 0;
    w25_C55C = 0;
    w25_C55E = 0;
    w25_C560 = 0;
    v25_C551 = c25_482E2;
    v25_C553 = c25_482E1;
    v25_C56B = c25_482E1;
    v25_C56A = c25_482E1;
    v25_C689 = 0;
    v25_C56F = 0;
    v25_C56D = c25_482E1;
    v25_C68A = 0;
    w25_C558 = 0;
    w25_FD5A = 0;
    w25_C54C = c25_4869C + 0x0200;
    w25_C42E = 0;
    w25_E3E4 = 0;
    w25_C7BC = 0;
    w25_C7BE = 0;
    w25_C7C0 = 0;
    v25_C7B1 = c25_482E3;
    v25_C7B3 = c25_482E0;
    v25_C7CA = c25_482E0;
    v25_C8E9 = 0;
    v25_C7CF = 0;
    v25_C8EA = 0;
    w25_C7B8 = 0;
    v25_C7CB = c25_482E0;
    v25_C7CD = c25_482E0;
    w25_FD5C = 0;
    w25_C7AC = c25_4869B + 0x0558;
    w25_C68E = 0;
    f_24BD6(v25_D05E);
    b25_FD80_4 = b25_FD40_6;
    f_24BD6(v25_D076);
    b25_FD80_6 = b25_FD40_6;
    f_24BD6(v25_D06A);
    b25_FD80_5 = b25_FD40_6;
    f_24BD6(v25_D082);
    b25_FD80_7 = b25_FD40_6;
    f_24BD6(v25_D09A);
    b25_FD80_9 = b25_FD40_6;
    f_24BD6(v25_D08E);
    b25_FD80_8 = b25_FD40_6;
    b25_FD58_2 = 0;
    v25_C673 = c25_4833D;
    if (!b25_FD76_0)
        v25_C674 = f_606E2(v25_C673, v25_CAEB);
    else
        v25_C674 = v25_C67D;
    pw0_FE30 = (uint16)(((uint32)((uint16)v25_C674 << 8) * 0x04E3) >> 16);
    _bfld(w25_FD5A, 0x0007, 0x0002);
    v25_C8D3 = c25_4833A;
    if (!b25_FD76_1)
        v25_C8D4 = f_606E2(v25_C8D3, v25_CAEB);
    else
        v25_C8D4 = v25_C8DD;
    pw1_FE32 = (uint16)(((uint32)((uint16)v25_C8D4 << 8) * 0x04E3) >> 16);
    _bfld(w25_FD5C, 0x0007, 0x0002);
    f_3DCC8();
    w25_E42C = 0;
    v25_CA49 = 0;
    v25_F9E1 = 0;
    _bfld(w25_FD3C, 0x0300, 0x0000);
    _bfld(w25_FD3C, 0x00FF, 0x0000);
    w25_E446 = 0;
    f_1F64E();
    b25_FD32_14 = 0;
    v25_E070 &= 0xFD;
    if (v25_E070 == 0) {
        b25_FD9A_13 = 1;
        if (!b25_FD72_13)
            b25_FD98_13 = 1;
    } else {
        b25_FD9A_13 = 0;
        if (!b25_FD72_13)
            b25_FD98_13 = 0;
    }
    v25_F9D6 = 0;
    f_1F64E();
    b25_FD32_15 = 0;
    w25_C176 = 0;
    w25_FD42 = 0;
    b25_FD48_3 = 0;
    w25_C2AE = 0;
    w25_C2AC = 0;
    w25_E3F8 = 0;
    w25_E3FA = 0;
    w25_E420 = 0;
    v25_F9F0 = 0;
    b25_FD08_13 = 0;
    b25_FD08_11 = 0;
    v25_F9EF = 0;
    b25_FD08_12 = 0;
    _bfld(w25_FD52, 0x0003, 0x0000);
    b25_FD20_9 = 0;
    b25_FD32_11 = 0;
    b25_FD48_8 = 0;
    w25_C29C = 0;
    b25_FD48_0 = 0;
    b25_FD48_1 = 0;
    w25_C2AA = 0;
    v25_CD1F = 0x80;
    b25_FD52_4 = 0;
    b25_FD52_0 = 0;
    b25_FD32_4 = 0;
    w25_C2A2 = 0x1000;
    b25_FD32_10 = 0;
    w25_C2A8 = 0;
    b25_FD3A_6 = 0;
    b25_FD48_6 = 0;
    b25_FD32_5 = 0;
    w25_E40C = 0;
    w25_E404 = 0;
    w25_E426 = 0;
    b25_FD36_4 = 0;
    w25_C8F8 = 0;
    b25_FD36_5 = 0;
    b25_FD38_3 = 0;
    v25_CA8F = 0x80;
    w25_E018 = 0;
    w25_C8FC = 0;
    b25_FD36_9 = 0;
    b25_FD36_10 = 0;
    b25_FD36_8 = 0;
    w25_C8F0 = 0x8000;
    w25_E428 = 0;
    b25_FD36_13 = 0;
    b25_FD36_14 = 0;
    b25_FD36_12 = 0;
    w25_C8FE = 0;
    w25_E42A = 0;
    w25_C8F2 = w25_C8F0;
    f_3006E();
    v25_CA42 = 0;
    v25_E072 = 0;
    b25_FD04_6 = 0;
    b25_FD04_7 = 0;
    b25_FD06_8 = 0;
    b25_FD04_12 = 0;
    b25_FD04_10 = 0;
    b25_FD04_9 = 0;
    b25_FD04_8 = 0;
    b25_FD06_9 = 0;
    v25_CA46 = 0;
    b25_FD1A_12 = 0;
    b25_FD96_12 = 0;
    P8_FFD4_4 = 1;
    v25_C3AC = 0;
    v25_C3AE = 0;
    v25_C3AF = 0;
    w25_C3A8 = 0;
    (w25_E1AE &= 0xFFDF,
     w25_E45C = 0, w25_E448 = 0,
     _bfld(CCM4_FF22, 0x000F, 0x0000),
     e_F160_6 = 0,
     b25_FD96_12 = 0, P8_FFD4_4 = 1,
     b25_FD96_13 = 0, P8_FFD4_5 = 1,
     b25_FD04_15 = 0, b25_FD04_14 = 0, b25_FD04_13 = 0, b25_FD1C_2 = 0,
     b25_FD96_13 = 0, P8_FFD4_5 = 1,
     v25_C3B6 = 0, v25_C3B8 = 0, v25_C3B9 = 0, w25_C3B2 = 0,
     w25_E280 &= 0xFFDF);
    v25_CA48 = 0;
    b25_FD06_1 = 0;
    b25_FD06_10 = 0;
    b25_FD1A_15 = 0;
    b25_FD96_8 = 0;
    P8_FFD4_0 = 1;
    v25_CCD4 = 0;
    v25_CCD6 = 0;
    v25_CCD7 = 0;
    w25_CCD0 = 0;
    (w25_E1AE &= 0xFFBF,
     v25_CA47 = 0, w25_E44A = 0,
     b25_FD06_4 = 0, b25_FD1C_5 = 0, b25_FD96_9 = 0, P8_FFD4_1 = 1,
     v25_CCDE = 0, v25_CCE0 = 0, v25_CCE1 = 0, w25_CCDA = 0,
     w25_E280 &= 0xFFBF);
    b25_FD06_4 = 0;
    w25_E3EC = 0;
    w25_E406 = 0;
    w25_FD4A = 0;
    w25_FD4C = 0;
    w25_C3CA = 0x8000;
    v25_CCEB = 0;
    v25_CCEC = 0;
    v25_CCF4 = 0x10;
    b25_FD0E_10 = 0;
    b25_FD70_11 = 0;
    if (b25_FD32_6)
        v25_CCC0 = 0;
    w25_E20E = 0;
    b25_FD32_6 = 0;
    w25_FD48 &= 0xF5FF;
    if (b25_FD32_9)
        v25_CCC1 = 0;
    w25_E2E0 = 0;
    b25_FD32_9 = 0;
    w25_FD48 &= 0xEBFF;
    b25_FD44_0 = 0;
    w25_E41E = 0;
    b25_FD02_14 = 0;
    w25_E40E = 0;
    if (b25_FD02_8) {
        v25_CA4D = c25_48323;
        v25_CA4E = 0;
        b25_FD12_9 = 0;
        if (b25_FD12_11) {
            v25_CA55 = v25_C957;
            f_60882(c25_48B87, v25_E049);
            f_608CA(c25_48B8E, (uint8)(v25_E0FF + 0x80));
            v25_C957 = f_60A0C(c25_4DBC6);
            if (v25_CA55 > v25_C957)
                v25_C957 = v25_CA55;
        }
        if (b25_FD0C_3) {
            b25_FD0C_3 = 0;
            w25_C954 = 0;
            f_60B40(c25_48A05, (uint8)v25_C957);
            v25_CA4C = f_60C2C(c25_4EFE9);
            f_75CCC(&w25_FB66, &w25_FB64, 0x61A8, (uint16)v25_CA4C << 8);
        }
    }
    if (b25_FD18_15) {
        v25_CA3C = v25_E049;
        v25_CA53 = v25_E04D;
        b25_FD18_15 = 0;
    }
    b25_FD9A_1 = 0;
    if (!b25_FD74_8)
        b25_FD98_1 = 0;
    w25_E3EE = 0;
    w25_E40A = 0;
    w25_E3F0 = 0;
    w25_E45A = 0;
    b25_FD34_13 = 0;
    b25_FD34_14 = 0;
    b25_FD34_14 = 0;
    b25_FD34_12 = 0;
    b25_FD38_14 = 0;
    if (w25_E44C > 0) {
        v25_CCBC = v25_E049;
        w25_E44C = 0;
    }
    v25_CCAC = v25_E049;
    b25_FD0C_12 = 0;
    v25_E0F4 = 0xFF;
    b25_FD36_1 = 0;
    b25_FD36_3 = 0;
    b25_FD52_6 = 0;
    b25_FD52_3 = 0;
    b25_FD12_13 = 0;
    b25_FD12_14 = 0;
    w25_C902 = 0;
    w25_C904 = 0;
    w25_C906 = 0;
    b25_FD36_6 = 0;
    w25_E43A = 0;
    w25_E43C = 0;
    w25_C8EE = 0;
    b25_FD36_0 = 0;
    b25_FD9A_14 = 0;
    if (!b25_FD74_2)
        b25_FD98_14 = 0;
    b25_FD0C_10 = 0;
    v25_F9F2 &= 0xC0;
    v25_E39D = v25_F9F2 | v25_F9F3 | v25_F9F4 | v25_F9FC | v25_F9F5;
    w25_CA20 = 0;
    w25_CA22 = 0;
    if (!b25_FD1A_9) {
        f_197E0();
        f_14F52();
        v25_C3A7 = 0;
        v25_C3A6 = 0;
        v25_C3B1 = 0;
        v25_C3B0 = 0;
        v25_CCCF = 0;
        v25_CCCE = 0;
        v25_CCD9 = 0;
        v25_CCD8 = 0;
        f_31882();
        f_3B79E();
        f25_367A2();
        f25_1F83C();
        f25_20000();
        f_3C7D6();
        f_3C438();
        b25_FD3A_10 = 0;
    } else {
        f_19836();
    }
}
#endif
