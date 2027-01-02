/*
 * sys_init.c - MS42 main ECU startup and peripheral initialization (f_29E6E)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
#define INIT_CFEC_MASK1  0xFFF7
#define INIT_CFEC_MASK2  0xFFFD
#define INIT_CFEC_MASK3  0xFFFB
#define INIT_FLT_ID1     0x0071
#define INIT_FLT_ID2     0x0070
#else
#define INIT_CFEC_MASK1  0xFFFB
#define INIT_CFEC_MASK2  0xFFFE
#define INIT_CFEC_MASK3  0xFFFD
#define INIT_FLT_ID1     0x006F
#define INIT_FLT_ID2     0x006E
#endif


extern const uint8  c_481A3, c_481A5, c_481E8, c_481E9, c_481EA;
extern const uint8  c_482EE, c_482F2, c_48335, c_4837A, c_483A6;
extern const uint16 c_486FC;
extern const uint8  c_48E46[], c_48E4B[], c_4E77B[];
extern const uint8  c_526A8[], c_526B8[], c_526C8[];

extern uint8  v_C184, v_C18E, v_C18F, v_C190, v_C202;
extern uint8  v_C326, v_C332, v_C373;
extern uint8  v_C424, v_C425, v_C426;
extern uint8  v_C43A, v_C43C, v_C43D, v_C43E, v_C43F, v_C440;
extern uint8  v_C62E;
extern uint8  v_C9FE[], v_C9FF, v_CA08;
extern uint8  v_CA0A[], v_CA0B, v_CA14;
extern uint8  v_CA16[], v_CA1A, v_CA1B, v_CA1C, v_CA1D, v_CA20;
extern uint16 w_CFEC;
extern uint8  v_D34F, v_D363;
extern uint8  v_DFDE, v_DFDF, v_DFE0, v_DFE1, v_DFE2;
extern uint16 w_E06E, w_E094, w_E100, w_E114;
extern uint8  v_E640;
extern uint32 l_F8F8, l_F900;
extern uint16 w_F994, w_F9A2, w_F9A4, w_F9CE, w_F9D2, w_F9E0;
extern uint16 w_FA5A, w_FB66, w_FC84, w_FC86;

extern volatile uint16 e_F030, e_F032, e_F034, e_F036;
extern volatile uint16 e_F038, e_F03A, e_F03C, e_F03E;
extern volatile uint16 e_F052, e_F16E;
extern volatile uint16 PW0_FE30, PW1_FE32, PW2_FE34, PW3_FE36;
extern volatile uint16 T1_FE52, CC23_FE6E, CC12_FE98;
extern volatile uint16 CCM5_FF24, PWMCON0_FF30, PWMCON1_FF32;
extern volatile uint16 CCM3_FF58, CC12IC_FF90;

extern bit b_FD04_0, b_FD04_2, b_FD06_6;
extern bit b_FD1C_15, b_FD1E_2, b_FD1E_11;
extern bit b_FD24_0, b_FD26_0, b_FD26_15;
extern bit b_FD32_13, b_FD32_14;
extern bit b_FD3A_3, b_FD3A_12, b_FD3A_14;
extern bit b_FD4A_15, b_FD76_8, b_FD76_13, b_FD76_15;
extern bit b_FD82_6, b_FD8E_1, b_FD8E_2, b_FD8E_3;
extern bit b_FDA2_15, b_FDA6_0, b_FDA6_13, b_FDA8_0, b_FDA8_13;
extern bit P6_FFCC_7, P7_FFD0_0, P7_FFD0_1, P7_FFD0_2, P7_FFD0_3;

extern void  f_11A02(void);
extern void  f_13600(void);
extern void  f_14ED8(void);
extern void  f_168B6(void);
extern void  f_197D8(void);
extern void  f_19FC6(void);
extern void  f_1A3AA(void);
extern void  f_1D6DE(void);
extern void  f_1D70A(void);
extern void  f_1F6CA(void);
extern void  f_22E08(void);
extern void  f_24548(void *a, const void *b, uint8 c, uint8 d);
extern void  f_2490E(void *a, const void *b, uint8 c, uint8 d);
extern void  f_2633C(void);
extern void  f_2643E(void);
extern void  f_267E4(void);
extern void  f_26BAA(void);
extern void  f_27EA2(void);
extern void  f_2AD96(void);
extern void  f_2EC42(void);
extern void  f_3006E(void);
extern void  f_36AA6(void);
extern void  f_373A4(void);
extern void  f_380C0(void);
extern void  f_380D2(void);
extern void  f_380E4(void);
extern void  f_38496(void);
extern void  f_38AC4(void);
extern void  f_3B79E(void);
extern void  f_3B8FE(void);
extern void  f_3C62E(void);
extern void  f_3CDB4(uint16 x);
extern uint8 f_3E44A(void);
extern void  f_3E46A(void);
extern void  f_3E552(void);
extern void  f_3E964(void);
extern void  f_3EAB6(void);
extern void  f_3EB9E(void);
extern void  f_60882(const void *ax, uint8 x);
extern void  f_608CA(const void *ax, uint8 y);
extern uint8 f_60A0C(const void *tbl);
extern void  f_70000(void);
extern void  f_70042(void);
extern void  f_74C6E(void);
extern void  f_75202(void);
extern void  f_75558(void);
extern void  f_7585A(void);
extern void  f_75B7A(void);

#if SW_GEN < 0x0110AB
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern void f25_2FC96(void);
extern const uint8 c_4830A, c_4830B;
extern const uint8 c25_481E8, c25_482E4, c25_482E5;
extern uint8 v_CB7C, v_CB88, v25_CA28;
extern uint16 w_D31E, w25_FB60;
#define w_FC84 w25_FB60
extern bit b_FD64_14, b_FD94_8;
#define f_38496 f25_2FC96
#endif

void f_29E6E(void) /* 0110C6: 0x29E6E */
{
#if SW_GEN >= 0x0110AB
    if (b_FD1E_11) {
        v_C62E = v_DFDE & 0x0F;
        if (b_FD26_0) {
            f_2490E(v_CA16, c_526C8, c_481E9, c_481E9);
            b_FD8E_3 = b_FD82_6;
            if (v_CA20 & 0x20)
                w_CFEC &= INIT_CFEC_MASK1;
        } else {
            v_C62E = 0;
        }
        v_CA1A = v_DFDF;
        v_CA1B = v_DFE0;
        v_CA1C = v_DFE1;
        v_CA1D = v_DFE2;
    }
#endif

    if (b_FD1E_2) {
        l_F8F8 = ~l_F900;
        b_FD32_13 = 0;
        b_FD32_14 = 0;
        w_F9CE = c_483A6;
        b_FD1C_15 = 1;
        v_C9FF = 1;
        if (b_FD26_0) {
            f_24548(v_C9FE, c_526A8, c_481A3, c_481E8);
            b_FD8E_1 = b_FD82_6;
            if (v_CA08 & 0x20)
                w_CFEC &= INIT_CFEC_MASK2;
        } else {
            v_C62E = 0;
        }
        v_CA0B = 1;
        if (b_FD26_0) {
            f_2490E(v_CA0A, c_526B8, c_481A5, c_481EA);
            b_FD8E_2 = b_FD82_6;
            if (v_CA14 & 0x20)
                w_CFEC &= INIT_CFEC_MASK3;
        } else {
            v_C62E = 0;
        }
        f_75B7A();
    }

#if SW_GEN >= 0x0110AB
    f_13600();
#endif
    b_FD3A_14 = 1;
    b_FD3A_12 = 1;
    b_FD06_6 = 0;
    v_C184 = 0x14;
    v_C425 = c_4837A;
    f_3E46A();
    v_C424 = f_3E44A();
    f_3E552();
    if (b_FD04_0) {
        v_C326 = v_C424;
        f_3EAB6();
    }
    v_C426 = v_C424;
    f_3E964();
    v_C202 = 0xFF;
    f_60882(c_48E46, v_C424);
    f_608CA(c_48E4B, v_C425);
    w_E100 = (uint16)f_60A0C(c_4E77B) << 8;
    b_FD4A_15 = 1;
    f_3EB9E();
    f_3EB9E();
    f_3EB9E();
    f_3EB9E();
    f_3EB9E();
    f_26BAA();
    f_2EC42();
    f_27EA2();
#if SW_GEN >= 0x0110AB
    f_1D6DE();
    f_1D70A();
#else
    f_1D70A();
#endif
    f_267E4();
    f_1F6CA();
    w_F9A2 = 2;
    f_70042();
    f_38496();
    f_2AD96();
    f_38AC4();
    f_2633C();
    f_168B6();
    f_70000();
    w_E06E = c_486FC;
    f_36AA6();
#if SW_GEN < 0x0110AB
    w_D31E = f_60220(f_60220(f_601AE(f_601AE(c25_482E5, c25_482E4) >> 1, 0x0093), c_4830B), c_4830A);
#endif
    f_3006E();
    if (b_FD04_2) {
        b_FDA8_0 = 1;
        if (!b_FD76_15)
            b_FDA6_0 = 0;
    }
    f_1A3AA();
    if (v_D363 <= 2)
        v_D363 = 2;
#if SW_GEN >= 0x0110AB
    f_19FC6();
#else
    if (b_FD94_8) {
        v25_CA28 = c25_481E8;
        b_FD64_14 = 1;
    }
#endif
    f_373A4();
    f_14ED8();
    f_2643E();
    w_F9E0 = 0x0168;
    w_F9A4 = 1;
    v_C43C = 0xFF;
    w_FA5A = 0xFFFF;
    v_C43A = 0xFF;
    v_C43D = 0xFF;
    v_C43E = 0xFF;
    v_C18F = 1;
    v_C18E = 1;
    v_C43F = c_482EE;
    v_C190 = c_482F2;
    v_C440 = 0xFF;
    f_75558();
    f_75202();
    f_11A02();
    f_197D8();
    b_FD24_0 = 1;
    f_3B79E();
    f_3B8FE();
#if SW_GEN >= 0x0110AB
    f_3C62E();
    f_3CDB4(INIT_FLT_ID1);
    f_3CDB4(INIT_FLT_ID2);
#else
    v_CB88 |= 0x20;
    v_CB7C |= 0x20;
#endif
    if (b_FD04_0)
        w_F9D2 = 2;
#if SW_GEN >= 0x0110AB
    f_380C0();
    f_380D2();
    f_380E4();
    v_C373 = 1;
#endif
    f_7585A();

    P7_FFD0_2 = 0;
    PW2_FE34 = (uint16)(((uint32)0x682B * 0x00C4) >> 16);
    e_F034 = 0;
    e_F03C = 0x6829;
    PWMCON1_FF32 |= 0x0004;
    PWMCON0_FF30 |= 0x0004;

    P7_FFD0_3 = 1;
    PW3_FE36 = (uint16)(((uint32)w_E094 * 0x0C81) >> 16);
    e_F036 = 0;
    e_F03E = 0x0C7F;
    PWMCON1_FF32 |= 0x0008;
    PWMCON0_FF30 |= 0x0008;

    P7_FFD0_0 = 0;
    PW0_FE30 = (uint16)(((uint32)0x04E3 * 0x0041) >> 16);
    e_F030 = 0;
    e_F038 = 0x04E1;
    PWMCON1_FF32 |= 0x0001;
    PWMCON0_FF30 |= 0x0011;

    P7_FFD0_1 = 0;
    PW1_FE32 = (uint16)(((uint32)0x04E3 * 0x0083) >> 16);
    e_F032 = 0;
    e_F03A = 0x04E1;
    PWMCON1_FF32 |= 0x0002;
    PWMCON0_FF30 |= 0x0022;

#if SW_GEN >= 0x0110AB
    w_FC84 = (uint16)(((uint32)0x61A8 * 0x028F) >> 16);
#else
    w_FC84 = (uint16)(((uint32)0x61A8 * 0x0200) >> 16);
#endif
    e_F16E = 0x004F;
    CC23_FE6E = e_F052 + 0x04E2;
    _bfld(CCM5_FF24, 0xF000, 0xD000);

    w_FC86 = (uint16)(((uint32)w_E114 * 0x09C4) >> 16);
    CC12IC_FF90 = 0x0057;
    CC12_FE98 = T1_FE52 + 0x00AF;
    _bfld(CCM3_FF58, 0x000F, 0x000D);

    w_FB66 = (uint16)(((uint32)0x0064 * 0x1900) >> 16);
    b_FD26_15 = 1;
    v_E640 = 0;
    v_C332 &= 0xFE;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
    f_74C6E();
    b_FDA2_15 = 1;
    if (!b_FD76_8)
        P6_FFCC_7 = 0;
    if (v_D34F <= 2)
        v_D34F = 2;
    w_F994 = c_48335;
    f_22E08();
    b_FD3A_3 = 1;
}

