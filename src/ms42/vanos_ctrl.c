/*
 * vanos_ctrl.c - MS42 dual-VANOS (intake PW0 / exhaust PW1) camshaft control
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

/* SFR / ESFR registers */
extern volatile uint16 CCM4_FF22, CCM5_FF24;
extern volatile uint16 PW0_FE30, PW1_FE32;
extern volatile uint16 T1_FE52, CC17_FE62, CC20_FE68;
extern volatile uint16 e_F052, e_F162, e_F168;
extern volatile uint16 w_F162, w_F168;
extern bit P7_FFD0_0, P7_FFD0_1;
extern bit PWMCON0_FF30_0, PWMCON0_FF30_1, PWMCON1_FF32_0, PWMCON1_FF32_1;

/* Bit-addressable RAM words & bits */
extern volatile uint16 w_FD66, w_FD68, w_FD6A;
extern bit b_FD10_0;
extern bit b_FD14_11, b_FD14_12, b_FD14_13, b_FD14_14, b_FD14_15;
extern bit b_FD16_0, b_FD16_1, b_FD16_2, b_FD16_3, b_FD16_4, b_FD16_5, b_FD16_6;
extern bit b_FD24_10, b_FD26_0;
extern bit b_FD2E_12, b_FD2E_13;
extern bit b_FD3A_6, b_FD3C_1, b_FD3C_2;
extern bit b_FD42_3, b_FD42_8, b_FD44_4, b_FD46_13, b_FD48_10;
extern bit b_FD5C_7;
extern bit b_FD66_1, b_FD66_2, b_FD66_3, b_FD66_4;
extern bit b_FD68_1, b_FD68_2, b_FD68_4, b_FD68_6, b_FD68_7, b_FD68_12, b_FD68_13, b_FD68_15;
extern bit b_FD6A_1, b_FD6A_2, b_FD6A_4, b_FD6A_6, b_FD6A_7, b_FD6A_12, b_FD6A_13, b_FD6A_15;
extern bit b_FD78_14, b_FD78_15;
extern bit b_FD7A_0, b_FD7A_1;
extern bit b_FD82_6;
extern bit b_FD84_1, b_FD84_2, b_FD84_3;
extern bit b_FD8C_0, b_FD8C_3, b_FD8C_4, b_FD8C_5, b_FD8C_6, b_FD8C_7, b_FD8C_8;
extern bit b_FD90_10;

/* RAM variables */
extern sint8  sb_C302, sb_C303;
#if SW_GEN < 0x0110C6
extern uint8  v_C187;
extern const uint8 c_vanos_ad_B91[];    /* 0110AD: 0x48B91 */
extern const uint8 c_vanos_ad_4C7[];    /* 0110AD: 0x4D4C7 */
extern const uint8 c_vanos_ad_4BF[];    /* 0110AD: 0x4D4BF */
#endif
extern uint8  v_C308, v_C309, v_C30A, v_C30B, v_C30C, v_C30D, v_C30E, v_C30F, v_C310;
extern sint8  sb_C312, sb_C313, sb_C314, sb_C315;
extern uint8  v_C316, v_C317, v_C318, v_C319, v_C31A;
extern uint8  v_C422, v_C426, v_C42E, v_C442;
extern uint8  v_C62E;
extern uint8  v_C957, v_C962[], v_C96C, v_C96E[], v_C978, v_C97B, v_C986[], v_C990, v_C992[], v_C99C;
extern uint16 w_CFEA;

extern volatile uint16 w_D03C;
extern uint16 w_D03A, w_D03E, w_D040, w_D042;
extern uint8  v_D043;
extern sint16 sw_D044;
extern uint8  v_D046[];
extern uint32 ul_D04A, ul_D04E, ul_D056;
extern uint16 w_D05A, w_D05C, w_D062;
extern sint16 sw_D068;
extern uint16 w_D06A;
extern sint16 sw_D06C;
extern sint8  sb_D06D;
extern uint16 w_D06E, w_D070, w_D072;
extern sint16 sw_D074, sw_D076;
extern uint16 w_D078, w_D07A, w_D07C, w_D080;
extern uint8  v_D082, v_D083, v_D084, v_D085, v_D087, v_D088;
extern uint8  v_D08D, v_D08E, v_D08F, v_D090, v_D091, v_D092, v_D093;
extern uint8  v_D094[];

extern uint8  v_D196, v_D197, v_D199, v_D19A, v_D19B, v_D19C, v_D19F;
extern uint8  v_D1A0;
extern uint8  v_D1A3[];
extern uint8  v_D1A9, v_D1AA;
extern sint8  sb_D1AB, sb_D1AC, sb_D1AE;
extern uint8  v_D1AF;
extern uint16 w_D1B0;
extern uint8  v_D1B1;
extern sint16 sw_D1B2;
extern uint8  v_D1B4[];
extern uint32 ul_D1B8, ul_D1BC, ul_D1C4;
extern uint16 w_D1C8, w_D1CA, w_D1D0;
extern sint16 sw_D1D6;
extern uint16 w_D1D8;
extern sint16 sw_D1DA;
extern sint8  sb_D1DB;
extern uint16 w_D1DC, w_D1DE, w_D1E0;
extern sint16 sw_D1E2, sw_D1E4;
extern uint16 w_D1E6, w_D1E8, w_D1EA, w_D1EE;
extern uint8  v_D1F0, v_D1F1, v_D1F2, v_D1F3, v_D1F5, v_D1F6;
extern uint8  v_D1FB, v_D1FC, v_D1FD, v_D1FE, v_D1FF, v_D200, v_D201;
extern uint8  v_D202[];

extern uint8  v_D304, v_D305, v_D307, v_D308, v_D309, v_D30A, v_D30D;
extern uint8  v_D30E;
extern uint8  v_D311[];
extern uint8  v_D317, v_D318;
extern sint8  sb_D319, sb_D31A, sb_D31C;
extern uint8  v_D31D;
extern uint16 w_D31E;
extern uint8  v_D356, v_D357;

extern uint16 w_E07E, w_E084;
extern uint8  v_E085;
extern uint16 w_E086, w_E08C;
extern uint8  v_E10F, v_E1C3;
extern sint8  sb_E5BC, sb_E5BD;

extern uint16 w_F972, w_F9C6;
extern uint8  v_FA0F;
extern uint16 w_FA22;
extern uint8  v_FA45;
extern uint16 w_FA46;
extern uint8  v_FA47;
extern volatile uint16 w_FBB8;
extern uint32 ul_FC26, ul_FC2A;
extern volatile uint16 w_FC28, w_FC2C;
extern uint16 w_FC26, w_FC2A;

/* Calibration constants (DPP0: 0x48000..0x4BFFF, DPP1: 0x50000..0x53FFF, DPP2: 0x4C000..0x4FFFF) */
extern const uint8  c_481C2, c_4820A, c_48223, c_48229, c_48233, c_4823D;
extern const uint8  c_482BF, c_482C0, c_482C1, c_482DF;
extern const uint8  c_48306, c_48307, c_48308, c_48309, c_4830A, c_4830B, c_4830C, c_4830D;
extern const uint8  c_48310, c_48311, c_48312, c_48359, c_4835A, c_4835B;
extern const uint8  c_48372, c_48373, c_48374, c_48375;
extern const uint8  c_483E6, c_483ED, c_483F6, c_48404, c_4840B;
extern const uint16 c_486FA;
extern const sint8  sc_48847, sc_48848, sc_48851;
extern const uint8  c_48991[], c_48998[], c_48C11[], c_48C17[];
extern const uint8  c_48C9C[], c_48CA0[], c_48CC6[], c_48CCA[], c_48CD1[];
extern const uint8  c_48E6A[], c_48F86[], c_492F8[], c_49306[], c_49314[], c_49336[];

extern const sint8  sc_5210A;
extern const uint8  c_525D8[], c_525E8[], c_52608[], c_52618[];
extern const uint8  c_52B4E[], c_52B60[];

extern const uint8  c_4D269[], c_4D616[], c_4D720[], c_4D744[], c_4D768[], c_4D828[];
extern const uint8  c_4D8E8[], c_4D8F8[], c_4D908[], c_4D92C[], c_4D950[], c_4DA10[];
extern const uint8  c_4DAD0[], c_4DAE0[], c_4DD14[], c_4DD1D[], c_4DD26[], c_4DD2F[];
extern const uint8  c_4DE18[], c_4DE1B[], c_4E79F[], c_4F3D1[];

/* Helper functions */
extern uint16 f_1FB62(uint16 a, uint16 b);
extern void   f_24548(uint8 *rec, const uint8 *cfg, uint8 a, uint8 b);
extern void   f_24722(uint8 *rec, const uint8 *cfg);
extern void   f_2DB92(void);
extern void   f_2DC24(void);
extern void   f_2DFAA(uint8 *st, const uint8 *cfg, volatile uint16 *flg);

extern uint16 f_60000(sint16 x);
extern sint16 f_60148(sint16 a, sint16 b);
extern sint8  f_60158(sint16 a, sint16 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern sint8  f_6022C(uint8 a, uint8 b);
extern sint8  f_60494(sint8 a, uint8 b);
extern uint8  f_60580(uint16 a, uint16 b, sint8 f);
extern uint8  f_606E2(uint8 a, uint8 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern uint8  f_60846(sint16 x, sint16 lo, sint16 hi);
extern uint8  f_6086E(uint8 x, uint8 lo, uint8 hi);
extern void   f_60882(const void *tab, uint8 x);
extern void   f_608CA(const void *tab, uint8 x);
extern void   f_60916(const void *tab, uint16 x);
extern void   f_6095A(const void *tab, uint16 x);
extern uint8  f_609A4(const void *tab);
extern uint8  f_60A0C(const void *tab);
extern void   f_60B40(const void *tab, uint8 x);
extern uint8  f_60BDE(const void *tab);

#define VANOS_IN_PWM_ON() { \
    if (w_F162 != 0) { \
        _bfld(CCM4_FF22, 0x00F0, 0x0000); \
        _bfld(e_F162, 0x00FF, 0x0000); \
        P7_FFD0_0 = 0; \
        PWMCON1_FF32_0 = 1; \
        PWMCON0_FF30_0 = 1; \
        b_FD2E_12 = 1; \
    } \
}

#define VANOS_EX_PWM_ON() { \
    if (w_F168 != 0) { \
        _bfld(CCM5_FF24, 0x000F, 0x0000); \
        _bfld(e_F168, 0x00FF, 0x0000); \
        P7_FFD0_1 = 0; \
        PWMCON1_FF32_1 = 1; \
        PWMCON0_FF30_1 = 1; \
        b_FD2E_13 = 1; \
    } \
}

#define VANOS_IN_FALLBACK() { \
    VANOS_IN_PWM_ON(); \
    v_D196 = c_48375; \
    if (!b_FD7A_0) \
        v_D197 = f_606E2(v_D196, v_C30A); \
    else \
        v_D197 = v_D19F; \
    PW0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3U) >> 16); \
    _bfld(w_FD68, 0x0007, 0x0002); \
}

#define VANOS_EX_FALLBACK() { \
    VANOS_EX_PWM_ON(); \
    v_D304 = c_48372; \
    if (!b_FD7A_1) \
        v_D305 = f_606E2(v_D304, v_C30A); \
    else \
        v_D305 = v_D30D; \
    PW1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3U) >> 16); \
    _bfld(w_FD6A, 0x0007, 0x0002); \
}

#if SW_GEN >= 0x0110C6
#define VANOS_IN_FMASK  0xFFEF
#define VANOS_EX_FMASK  0xFF7F
#define VANOS_IN_FMASK2 0xFFDF
#define VANOS_EX_FMASK2 0xFEFF
#define VANOS_C48404    c_48404
#define VANOS_C482DF    c_482DF
#define VANOS_RESET_EX_C6() v_D1FF = c_4830A;
#define VANOS_RESET_IN_C6() v_D091 = c_4830B;
#else
#define VANOS_IN_FMASK  0xFFF7
#define VANOS_EX_FMASK  0xFFBF
#define VANOS_IN_FMASK2 0xFFEF
#define VANOS_EX_FMASK2 0xFF7F
extern const uint8 c_vanos_cal[];       /* 0110AD: 0x48000 0110AB: 0x48000 */
#if SW_GEN >= 0x0110AD
#define VANOS_C48404    c_vanos_cal[0x03D7]
#define VANOS_C482DF    c_vanos_cal[0x02C1]
#else
#define VANOS_C48404    c_vanos_cal[0x03D6]
#define VANOS_C482DF    c_vanos_cal[0x02C1]
#endif
#define VANOS_RESET_EX_C6()
#define VANOS_RESET_IN_C6()
#endif

#define VANOS_RESET_EX() { \
    sw_D1E4 = 0; \
    w_D1E6 = 0; \
    w_D1E8 = 0; \
    v_D1FB = c_4830A; \
    sb_D31C = 0; \
    v_D200 = 0; \
    v_D31D = 0; \
    w_D1E0 = 0; \
    v_D1FC = c_4830A; \
    v_D1FE = c_4830A; \
    VANOS_RESET_EX_C6() \
    w_FD6A = 0; \
    sw_D1D6 = (sint16)sc_48847 + 0x0558; \
    sw_D1B2 = 0; \
}

#define VANOS_RESET_IN() { \
    sw_D076 = 0; \
    w_D078 = 0; \
    w_D07A = 0; \
    v_D08E = c_4830B; \
    v_D08D = c_4830B; \
    sb_D1AE = 0; \
    v_D092 = 0; \
    v_D090 = c_4830B; \
    VANOS_RESET_IN_C6() \
    v_D1AF = 0; \
    w_D072 = 0; \
    w_FD68 = 0; \
    sw_D068 = (sint16)sc_48848 + 0x0200; \
    sw_D044 = 0; \
}

#define SNAP_T1(hi, lo) { \
    hi = w_FBB8; \
    lo = T1_FE52; \
    if (w_FBB8 != hi) { \
        hi = w_FBB8; \
        lo = T1_FE52; \
    } \
}

static inline bit vanos_adapt_busy(void) { return b_FD16_4 || b_FD16_3; }

void f_2BF32(void) /* 0110C6: 0x2BF32 */
{
    uint16 r9;

    v_D1A0 = (uint8)sc_5210A;
    _bfld(w_FD68, 0x0C90, 0x0000);
    v_D30E = (uint8)sc_48851;
    _bfld(w_FD6A, 0x0C90, 0x0000);

    if (b_FD84_2 || b_FD8C_3 || b_FD8C_5 || b_FD8C_4 || b_FD84_3 || b_FD8C_6 ||
        b_FD8C_8 || b_FD8C_7 || b_FD5C_7 || b_FD90_10 || b_FD84_1 || b_FD46_13 ||
        b_FD8C_0 || b_FD48_10) {
        if (v_C309 != 3) {
            r9 = f_6022C(v_D08E, c_4830B);
            if ((sint8)r9 < 0)
                w_E07E = (uint16)((sint16)(sint8)r9 + 0x0080) << 8;
            else
                w_E07E = 0x8000;
            v_C309 = 3;
            b_FD14_14 = 0;
            if (v_D357 <= 2)
                v_D357 = 2;
            b_FD14_15 = 0;
            if (v_D356 <= 2)
                v_D356 = 2;
            VANOS_RESET_EX();
            VANOS_RESET_IN();
            b_FD66_2 = 0;
            VANOS_IN_FALLBACK();
            VANOS_EX_FALLBACK();
            f_2DC24();
#if SW_GEN >= 0x0110C6
            w_D31E = f_60220(f_60220(f_601AE(f_601AE(c_4830D, c_4830C) >> 1, 0x0093), c_4830B), c_4830A);
            f_2DB92();
#endif
            if (b_FD8C_3 || b_FD8C_6)
                b_FD14_12 = 1;
        }
    } else {
        switch (v_C309) {
        case 0:
#if SW_GEN >= 0x0110AD
        if (!b_FD3C_1 && b_FD66_3 && v_E1C3 == 0 && v_C426 >= c_483ED &&
#else
        if (!b_FD3C_1 && b_FD66_3 && v_C426 >= c_483ED &&
#endif
            v_C422 >= c_4840B && v_C422 <= VANOS_C48404) {
            v_C309 = 1;
            f_60B40(c_48F86, v_C426);
            v_C319 = v_C30F = f_60BDE(c_4F3D1);
            v_C308 = 0;
        } else if (b_FD66_2 & b_FD14_11) {
            v_D090 = f_60846((sint16)v_D091 + sw_D074, 0, 0x00FF);
            sb_D1AE = f_6022C(v_D08E, v_D090);
            v_D092 = (uint8)f_60000(sb_D1AE);
            v_D1FE = f_60846((sint16)v_D1FF + sw_D1E2, 0, 0x00FF);
            sb_D31C = f_6022C(v_D1FC, v_D1FE);
            v_D200 = (uint8)f_60000(sb_D31C);
        }
            break;
        case 1:
        if (f_601F8(c_483ED, c_483E6) > v_C426 || v_C422 < c_4840B || v_C422 > VANOS_C48404) {
            v_C309 = 0;
            b_FD66_2 = 0;
            VANOS_IN_FALLBACK();
            VANOS_EX_FALLBACK();
            VANOS_RESET_IN();
            VANOS_RESET_EX();
            w_FD66 &= 0xFFFD;
        } else {
            f_60882(c_48E6A, v_C42E);
            if (((v_C42E > VANOS_C482DF && b_FD16_1 && b_FD16_2) || (v_C30F == 0 && v_C319 == 0)) &&
                f_601F8(f_609A4(c_4E79F), c_483E6) > v_C426) {
                v_C309 = 2;
#if SW_GEN >= 0x0110C6
                b_FD16_4 = 0;
                b_FD16_3 = 0;
                b_FD16_5 = 0;
#endif
                f_60882(c_48CC6, v_C422);
                v_C30A = f_609A4(c_4DE18);
                f_60882(c_48CCA, v_C30B);
                f_608CA(c_48CD1, v_C422);
                v_D197 = f_60188(f_60188(f_60A0C(c_4DE1B), (sint8)v_D1A0), (sint8)(v_D1A3[v_FA0F] - 0x80));
                PW0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3U) >> 16);
                v_D305 = f_60188(f_60188(f_60A0C(c_4DE1B), (sint8)v_D30E), (sint8)(v_D311[v_FA0F] - 0x80));
                PW1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3U) >> 16);
                v_C308 = 0;
                v_D084 = 0;
                v_D1F2 = 0;
                w_D05C = w_F972;
                w_D1CA = w_F972;
                v_D1A9 = v_D090;
                v_D1AA = 0;
                w_D062 = 0;
                w_D06E = (uint16)v_D08E << 8;
                v_D08F = v_D08E;
                w_D070 = (uint16)v_D08E << 8;
                v_D085 = 0xFF;
                w_D07C = 0x8001;
                v_D317 = v_D090;
                v_D318 = 0;
                w_D1D0 = 0;
                w_D1DC = (uint16)v_D1FC << 8;
                v_D1FD = v_D1FC;
                w_D1DE = (uint16)v_D1FC << 8;
                v_D1F3 = 0xFF;
                w_D1EA = 0x8001;
                b_FD68_12 = 1;
                b_FD6A_12 = 1;
                b_FD14_14 = 1;
                b_FD14_15 = 1;
                v_D093 = 0;
                v_D201 = 0;
                r9 = 0x0100;
                do {
                    r9--;
                    v_D094[r9] = v_D08E;
                    v_D202[r9] = v_D1FC;
                } while (r9 != 0);
                b_FD66_1 = 1;
                if (b_FD26_0) {
                    f_24722(v_C962, c_525D8);
                    b_FD8C_4 = b_FD82_6;
                    if (v_C96C & 0x20)
                        w_CFEA &= VANOS_IN_FMASK;
                } else {
                    v_C62E = 0;
                }
                if (b_FD26_0) {
                    f_24722(v_C986, c_52608);
                    b_FD8C_7 = b_FD82_6;
                    if (v_C990 & 0x20)
                        w_CFEA &= VANOS_EX_FMASK;
                } else {
                    v_C62E = 0;
                }
                v_D082 = c_4830B - c_48308;
                v_D083 = c_4830B - c_48311 + c_48308;
                v_D1F0 = c_4830A - c_48308;
                v_D1F1 = c_4830A - c_48310 + c_48308;
#if SW_GEN >= 0x0110C6
                sb_C315 = 0;
                b_FD16_5 = 0;
                b_FD16_4 = 0;
                sb_D1AC = 0;
                b_FD16_3 = 0;
                sb_D31A = 0;
                b_FD24_10 = 0;
                b_FD16_0 = 0;
#endif
            } else {
                if (v_C308 >= 2) {
                    if (v_C42E <= VANOS_C482DF) {
                        sw_D044 = (sint16)v_D091 - (sint16)v_C30D;
                        if ((uint8)f_60000(sw_D044) < c_48307) {
                            b_FD68_4 = 1;
                            if (b_FD66_2) {
                                if (v_C30F > 0) {
                                    w_D042 = f_6075C(w_D042, (uint16)v_D091 << 8, (uint16)c_482C1 << 8);
                                    sw_D074 = c_4830B - (sint16)v_D043;
                                    if (f_601F8(c_4830B, c_48309) <= v_D043 && f_6019E(c_4830B, c_48309) >= v_D043) {
                                        if (b_FD26_0) {
                                            f_24548(v_C962, c_525D8, c_481C2, c_4820A);
                                            b_FD8C_4 = b_FD82_6;
                                            if (v_C96C & 0x20)
                                                w_CFEA &= VANOS_IN_FMASK;
                                        } else {
                                            v_C62E = 0;
                                        }
                                    } else {
                                        if (f_60000(sw_D074) > c_4823D) {
                                            v_C62E = 8;
                                            if (b_FD26_0) {
                                                f_24548(v_C962, c_525D8, c_481C2, c_4820A);
                                                b_FD8C_4 = b_FD82_6;
                                                if (v_C96C & 0x20)
                                                    w_CFEA &= VANOS_IN_FMASK;
                                            } else {
                                                v_C62E = 0;
                                            }
                                        }
                                        if (v_D091 > c_4830B)
                                            sw_D074 = -(sint16)c_48309;
                                        else
                                            sw_D074 = c_48309;
                                    }
                                    if (!b_FD8C_4) {
                                        if (sw_D06C < -32512)
                                            sw_D06C = (sint16)0x8100;
                                        sw_D06C = f_60148(sw_D06C, (sint16)f_60158(f_6022C(v_D091, v_C30C), (sint8)-sb_D06D) * (sint16)c_482BF);
                                        v_C30F--;
                                        if (v_C30F == 0)
                                            b_FD16_1 = 1;
                                    }
                                }
                                if (!b_FD8C_4) {
                                    v_D090 = f_60846((sint16)v_D091 + sw_D074, 0, 0x00FF);
                                    sb_D1AE = f_6022C(v_D08E, v_D090);
                                    v_D092 = (uint8)f_60000(sb_D1AE);
                                }
                            }
                        }

                        sw_D1B2 = v_C317 - (sint16)v_D1FF;
                        if ((uint8)f_60000(sw_D1B2) < c_48307) {
                            b_FD6A_4 = 1;
                            if (b_FD66_2) {
                                if (v_C319 > 0) {
                                    w_D1B0 = f_6075C(w_D1B0, (uint16)v_D1FF << 8, (uint16)c_482C1 << 8);
                                    sw_D1E2 = c_4830A - (sint16)v_D1B1;
                                    if (f_601F8(c_4830A, c_48309) <= v_D1B1 && f_6019E(c_4830A, c_48309) >= v_D1B1) {
                                        if (b_FD26_0) {
                                            f_24548(v_C986, c_52608, c_481C2, c_4820A);
                                            b_FD8C_7 = b_FD82_6;
                                            if (v_C990 & 0x20)
                                                w_CFEA &= VANOS_EX_FMASK;
                                        } else {
                                            v_C62E = 0;
                                        }
                                    } else {
                                        if (f_60000(sw_D1E2) > c_4823D) {
                                            v_C62E = 8;
                                            if (b_FD26_0) {
                                                f_24548(v_C986, c_52608, c_481C2, c_4820A);
                                                b_FD8C_7 = b_FD82_6;
                                                if (v_C990 & 0x20)
                                                    w_CFEA &= VANOS_EX_FMASK;
                                            } else {
                                                v_C62E = 0;
                                            }
                                        }
                                        if (v_D1FF > c_4830A)
                                            sw_D1E2 = -(sint16)c_48309;
                                        else
                                            sw_D1E2 = c_48309;
                                    }
                                    if (!b_FD8C_7) {
                                        if (sw_D1DA < -32512)
                                            sw_D1DA = (sint16)0x8100;
                                        sw_D1DA = f_60148(sw_D1DA, (sint16)f_60158(f_6022C(v_D1FF, v_C316), (sint8)-sb_D1DB) * (sint16)c_482BF);
                                        v_C319--;
                                        if (v_C319 == 0)
                                            b_FD16_2 = 1;
                                    }
                                }
                                if (!b_FD8C_7) {
                                    v_D1FE = f_60846((sint16)v_D1FF + sw_D1E2, 0, 0x00FF);
                                    sb_D31C = f_6022C(v_D1FC, v_D1FE);
                                    v_D200 = (uint8)f_60000(sb_D31C);
                                }
                            }
                        }
                    }
                } else {
                    v_C308++;
                }
                v_C30D = v_C30C;
                v_C30C = v_D091;
                v_C317 = v_C316;
                v_C316 = v_D1FF;
            }
        }
            break;
        case 2:
        if (f_601F8(c_483ED, c_483E6) > v_C426 || v_C422 > VANOS_C48404 || v_C422 < c_4840B) {
            v_C309 = 0;
            b_FD66_2 = 0;
            VANOS_IN_FALLBACK();
            VANOS_EX_FALLBACK();
            VANOS_RESET_IN();
            VANOS_RESET_EX();
            w_FD66 &= 0xFFFD;
        } else {
            f_60882(c_48E6A, v_C42E);
            if (f_609A4(c_4E79F) < v_C426) {
                v_C309 = 1;
                v_D08E = c_4830B;
                w_FD68 = 0;
                w_E07E = 0x8000;
                v_D1FC = c_4830A;
                w_FD6A = 0;
                w_F9C6 = 0;
                VANOS_IN_FALLBACK();
                VANOS_EX_FALLBACK();
                v_C308 = 0;
                w_FD66 &= 0xFFFD;
            } else {
                if (b_FD3C_2) {
#if SW_GEN >= 0x0110C6
                    b_FD16_5 = 0;
#endif
                    f_60916(c_492F8, w_FA22);
                    f_6095A(c_49306, w_FA46);
                    v_C30E = f_60580(f_60A0C(c_4D744), f_60A0C(c_4D92C), sb_C312);
                    v_C318 = f_60580(f_60A0C(c_4D720), f_60A0C(c_4D908), sb_C302);
#if SW_GEN < 0x0110C6
                    if (b_FD16_0 && b_FD66_4) {
                        f_60882(c_vanos_ad_B91, v_C187);
                        v_C30E = f_60188(v_C30E, (sint8)(f_609A4(c_vanos_ad_4C7) - 0x80));
                        v_C318 = f_60188(v_C318, (sint8)-(sint8)(f_609A4(c_vanos_ad_4BF) - 0x80));
                    }
#endif
                    if (b_FD10_0) {
                        v_C30E = f_60188(v_C30E, (sint8)(v_E085 - 0x80));
                        b_FD10_0 = 0;
                    } else {
                        f_60882(c_48C11, v_E10F);
                        f_608CA(c_48C17, v_FA45);
                        w_E086 = (uint16)f_60A0C(c_4D616) << 8;
                        if (f_60204(w_E086, w_E084) < c_486FA)
                            w_E084 = w_E086;
                        else if (w_E086 < w_E084)
                            w_E084 = f_60220(w_E084, c_486FA);
                        else
                            w_E084 = f_601AE(w_E084, c_486FA);
                        v_C30E = f_60188(v_C30E, (sint8)(v_E085 - 0x80));
                    }
                } else {
                    f_60916(c_49314, w_FA22);
                    if (b_FD14_13) {
#if SW_GEN >= 0x0110C6
                        b_FD16_5 = 0;
#endif
                        v_C30E = f_60580(f_609A4(c_4D8F8), f_609A4(c_4DAE0), sb_C313);
                        v_C318 = f_60580(f_609A4(c_4D8E8), f_609A4(c_4DAD0), sb_C303);
                    } else {
                        f_6095A(c_49336, w_FA46);
                        if (b_FD42_3) {
                            v_C30E = f_60580(f_60A0C(c_4D828), f_60A0C(c_4DA10), sb_C313);
                            v_C318 = f_60580(f_60A0C(c_4D768), f_60A0C(c_4D950), sb_C303);
#if SW_GEN >= 0x0110C6
                            if (b_FD3A_6) {
                                if (b_FD42_8) {
                                    f_60882(c_48991, v_C42E);
                                    f_608CA(c_48998, v_FA47);
                                    sb_C315 = f_60494(sb_C314, f_60A0C(c_4D269));
                                    v_C318 = f_60188(v_C318, sb_C315);
                                    w_D03E = w_F972;
                                    b_FD16_5 = 1;
                                } else {
                                    b_FD16_5 = 0;
                                }
                            } else if (b_FD16_5) {
                                if (sb_C315 != 0) {
                                    while ((uint16)(w_F972 - w_D03E) >= c_4835A && sb_C315 != 0) {
                                        w_D03E += c_4835A;
                                        if (sb_C315 < 0)
                                            sb_C315++;
                                        else
                                            sb_C315--;
                                    }
                                } else {
                                    b_FD16_5 = 0;
                                }
                                v_C318 = f_60188(v_C318, sb_C315);
                            }
#endif
                        } else {
                            v_C30E = f_60580(
                                f_60A0C(c_4D828),
                                (uint8)(c_4830B - (uint8)((uint16)(((sint16)c_4830B - (sint16)f_60A0C(c_4DA10)) * c_48229) >> 8)),
                                sb_C313);
                            v_C318 = f_60580(
                                f_60A0C(c_4D768),
                                (uint8)(c_4830A - (uint8)((uint16)(((sint16)c_4830A - (sint16)f_60A0C(c_4D950)) * c_48229) >> 8)),
                                sb_C303);
                        }
#if SW_GEN >= 0x0110C6
                        if (b_FD3A_6) {
                            if (b_FD42_8) {
                                f_60882(c_48991, v_C42E);
                                f_608CA(c_48998, v_FA47);
                                sb_C315 = f_60494(sb_C314, f_60A0C(c_4D269));
                                v_C318 = f_60188(v_C318, sb_C315);
                                w_D03E = w_F972;
                                b_FD16_5 = 1;
                            } else {
                                b_FD16_5 = 0;
                            }
                        } else if (b_FD16_5) {
                            if (sb_C315 != 0) {
                                while ((uint16)(w_F972 - w_D03E) >= c_4835A && sb_C315 != 0) {
                                    w_D03E += c_4835A;
                                    if (sb_C315 < 0)
                                        sb_C315++;
                                    else
                                        sb_C315--;
                                }
                            } else {
                                b_FD16_5 = 0;
                            }
                            v_C318 = f_60188(v_C318, sb_C315);
                        }
#endif
                    }
                }

#if SW_GEN >= 0x0110C6
                if (v_C442 > c_483F6 || b_FD42_8)
                    b_FD24_10 = 1;
                if (v_C442 <= c_483F6 && w_E08C != 0 && b_FD44_4 && b_FD66_4) {
                    b_FD16_0 = 1;
                    if (!b_FD24_10)
                        r9 = sb_D1AB;
                    else
                        r9 = f_60494(sb_D1AB, c_48233);
                    if (!b_FD16_4) {
                        w_D080 = w_F972;
                        b_FD16_4 = 1;
                    }
                    if ((sint8)r9 != sb_D1AC) {
                        while ((uint16)(w_F972 - w_D080) >= c_4835B && (sint8)r9 != sb_D1AC) {
                            w_D080 += c_4835B;
                            if ((sint8)r9 > sb_D1AC)
                                sb_D1AC++;
                            else
                                sb_D1AC--;
                        }
                    } else {
                        w_D080 = w_F972;
                    }
                    v_C30E = f_60188(v_C30E, sb_D1AC);

                    if (!b_FD24_10)
                        r9 = sb_D319;
                    else
                        r9 = f_60494(sb_D319, c_48233);
                    if (!b_FD16_3) {
                        w_D1EE = w_F972;
                        b_FD16_3 = 1;
                    }
                    if ((sint8)r9 != sb_D31A) {
                        while ((uint16)(w_F972 - w_D1EE) >= c_4835B && (sint8)r9 != sb_D31A) {
                            w_D1EE += c_4835B;
                            if ((sint8)r9 > sb_D31A)
                                sb_D31A++;
                            else
                                sb_D31A--;
                        }
                    } else {
                        w_D1EE = w_F972;
                    }
                    v_C318 = f_60188(v_C318, sb_D31A);
                } else {
                    if (b_FD16_4) {
                        if (sb_D1AC != 0) {
                            while ((uint16)(w_F972 - w_D080) >= c_4835B && sb_D1AC != 0) {
                                w_D080 += c_4835B;
                                if (sb_D1AC < 0)
                                    sb_D1AC++;
                                else
                                    sb_D1AC--;
                            }
                        } else {
                            b_FD16_4 = 0;
                        }
                        v_C30E = f_60188(v_C30E, sb_D1AC);
                    }
                    if (b_FD16_3) {
                        if (sb_D31A != 0) {
                            while ((uint16)(w_F972 - w_D1EE) >= c_4835B && sb_D31A != 0) {
                                w_D1EE += c_4835B;
                                if (sb_D31A < 0)
                                    sb_D31A++;
                                else
                                    sb_D31A--;
                            }
                        } else {
                            b_FD16_3 = 0;
                        }
                        v_C318 = f_60188(v_C318, sb_D31A);
                    }
                    b_FD16_0 = vanos_adapt_busy();
                }
#endif

                if (b_FD78_14 || b_FD68_15 || b_FD68_13) {
                    if (b_FD68_13) {
                        switch (v_D199) {
                        case 0:
                            v_D19A = v_D19B;
                            v_D199 = 1;
                            break;
                        case 2:
                            if ((uint16)(w_F972 - w_D05A) > 0x01F4) {
                                v_D19A = v_D19C;
                                w_D05A = w_F972;
                                v_D199 = 3;
                            }
                            break;
                        case 4:
                            if ((uint16)(w_F972 - w_D05A) > 0x01F4) {
                                v_D19A = v_D19B;
                                w_D05A = w_F972;
                                v_D199 = 5;
                            }
                        }
                    }
                    v_D08F = v_D19A;
                } else {
                    v_C30E = f_60188(v_C30E, sb_E5BD);
                    if (b_FD68_12) {
                        while ((uint16)(w_F972 - w_D05C) >= c_48359) {
                            w_D05C += c_48359;
                            v_D08D--;
                            if (v_D08D <= v_C30E) {
                                b_FD68_12 = 0;
                                v_D08D = v_C30E;
                                break;
                            }
                        }
                        v_C30E = v_D08D;
                    }
                    if (v_D084 == 3 || (uint8)f_60000(f_6022C(v_C30E, v_D08F)) > c_48312)
                        v_D08F = v_C30E;
                }
                v_D08F = f_6086E(v_D08F, (uint8)(c_4830B - c_48311), c_4830B);

                if (b_FD78_15 || b_FD6A_15 || b_FD6A_13) {
                    if (b_FD6A_13) {
                        switch (v_D307) {
                        case 0:
                            v_D308 = v_D309;
                            v_D307 = 1;
                            break;
                        case 2:
                            if ((uint16)(w_F972 - w_D1C8) > 0x01F4) {
                                v_D308 = v_D30A;
                                w_D1C8 = w_F972;
                                v_D307 = 3;
                            }
                            break;
                        case 4:
                            if ((uint16)(w_F972 - w_D1C8) > 0x01F4) {
                                v_D308 = v_D309;
                                w_D1C8 = w_F972;
                                v_D307 = 5;
                            }
                        }
                    }
                    v_D1FD = v_D308;
                } else {
                    v_C318 = f_60188(v_C318, sb_E5BC);
                    if (b_FD6A_12) {
                        while ((uint16)(w_F972 - w_D1CA) >= c_48359) {
                            w_D1CA += c_48359;
                            v_D1FB--;
                            if (v_D1FB <= v_C318) {
                                b_FD6A_12 = 0;
                                v_D1FB = v_C318;
                                break;
                            }
                        }
                        v_C318 = v_D1FB;
                    }
                    if (v_D1F2 == 3 || (uint8)f_60000(f_6022C(v_C318, v_D1FD)) > c_48312)
                        v_D1FD = v_C318;
                }
                v_D1FD = f_6086E(v_D1FD, (uint8)(c_4830A - c_48310), c_4830A);

                f_60882(c_48C9C, v_C42E);
                f_608CA(c_48CA0, v_C426);
                v_D087 = f_60A0C(c_4DD1D);
                v_D088 = f_60A0C(c_4DD2F);
                v_D1F5 = f_60A0C(c_4DD26);
                v_D1F6 = f_60A0C(c_4DD14);

                if (b_FD2E_12) {
                    b_FD68_6 = 1;
                    b_FD2E_12 = 0;
                    ul_D056 = ul_FC26;
                }
                SNAP_T1(w_D03C, w_D03A);
                f_2DFAA(v_D046, c_52B4E, &w_FD68);
                if (b_FD68_7 && (v_C978 & 0x20))
                    w_CFEA &= VANOS_IN_FMASK2;

                if (b_FD2E_13) {
                    b_FD6A_6 = 1;
                    b_FD2E_13 = 0;
                    ul_D1C4 = ul_FC2A;
                }
                SNAP_T1(w_D03C, w_D03A);
                f_2DFAA(v_D1B4, c_52B60, &w_FD6A);
                if (b_FD6A_7 && (v_C99C & 0x20))
                    w_CFEA &= VANOS_EX_FMASK2;

                if (v_C308 >= 2) {
                    sw_D044 = (sint16)v_D090 - (sint16)v_C30D;
                    if ((uint8)f_60000(sw_D044) < c_48306)
                        b_FD68_4 = 1;
                    sw_D1B2 = v_C317 - (sint16)v_D1FE;
                    if ((uint8)f_60000(sw_D1B2) < c_48306)
                        b_FD6A_4 = 1;
                } else {
                    v_C308++;
                }
                v_C30D = v_C30C;
                v_C30C = v_D090;
                v_C317 = v_C316;
                v_C316 = v_D1FE;

                if (!b_FD7A_0) {
                    if (b_FD68_2) {
                        if (w_F162 != 0) {
                            VANOS_IN_PWM_ON();
                            SNAP_T1(w_FC28, w_FC26);
                        }
                    } else {
                        r9 = f_1FB62(f_60220(f_60000(sw_D076), w_D06A), 0x009C);
                        if (v_D084 == 4) {
                            if (w_F162 != 0) {
                                VANOS_IN_PWM_ON();
                                SNAP_T1(w_FC28, w_FC26);
                            }
                            if (b_FD68_1) {
                                v_D196 = c_48375;
                                if (!b_FD7A_0)
                                    v_D197 = f_606E2(v_D196, v_C30A);
                                else
                                    v_D197 = v_D19F;
                            } else {
                                v_D197 = v_D196 = c_48373;
                            }
                            PW0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3U) >> 16);
                            _bfld(CCM4_FF22, 0x00F0, 0x0000);
                            _bfld(e_F162, 0x00FF, 0x0000);
                            CC17_FE62 = e_F052 + r9;
                            _bfld(CCM4_FF22, 0x00F0, 0x00E0);
                            _bfld(e_F162, 0x00FF, 0x0052);
                            if ((sint16)r9 >= 0 && (sint16)(CC17_FE62 - e_F052) <= 0)
                                _bfld(e_F162, 0x0080, 0x0080);
                            if (b_FD14_14) {
                                b_FD14_14 = 0;
                                if (v_D357 <= 2)
                                    v_D357 = 2;
                                v_C957 = c_48223 >> 1;
                            } else if (v_C957 == 0) {
                                v_C62E = 8;
                                if (b_FD26_0) {
                                    f_24722(v_C96E, c_525E8);
                                    b_FD8C_5 = b_FD82_6;
                                    if (v_C978 & 0x20)
                                        w_CFEA &= VANOS_IN_FMASK2;
                                } else {
                                    v_C62E = 0;
                                }
                            }
                        } else {
                            b_FD14_14 = 1;
                            if (b_FD68_1) {
                                _bfld(CCM4_FF22, 0x00F0, 0x0000);
                                _bfld(e_F162, 0x00FF, 0x0000);
                                PWMCON1_FF32_0 = 0;
                                PWMCON0_FF30_0 = 0;
                                CC17_FE62 = e_F052 + r9;
                                P7_FFD0_0 = 1;
                                _bfld(CCM4_FF22, 0x00F0, 0x00E0);
                                _bfld(e_F162, 0x00FF, 0x0052);
                                if ((sint16)r9 >= 0 && (sint16)(CC17_FE62 - e_F052) <= 0)
                                    _bfld(e_F162, 0x0080, 0x0080);
                            } else {
                                _bfld(CCM4_FF22, 0x00F0, 0x0000);
                                _bfld(e_F162, 0x00FF, 0x0000);
                                PWMCON1_FF32_0 = 0;
                                PWMCON0_FF30_0 = 0;
                                CC17_FE62 = e_F052 + r9;
                                P7_FFD0_0 = 0;
                                _bfld(CCM4_FF22, 0x00F0, 0x00E0);
                                _bfld(e_F162, 0x00FF, 0x0052);
                                if ((sint16)r9 >= 0 && (sint16)(CC17_FE62 - e_F052) <= 0)
                                    _bfld(e_F162, 0x0080, 0x0080);
                            }
                        }
                    }
                } else {
                    if (w_F162 != 0) {
                        VANOS_IN_PWM_ON();
                        SNAP_T1(w_FC28, w_FC26);
                    }
                    v_D197 = v_D19F;
                    PW0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3U) >> 16);
                }

                if (!b_FD7A_1) {
                    if (b_FD6A_2) {
                        if (w_F168 != 0) {
                            VANOS_EX_PWM_ON();
                            SNAP_T1(w_FC2C, w_FC2A);
                        }
                    } else {
                        r9 = f_1FB62(f_60220(f_60000(sw_D1E4), w_D1D8), 0x009C);
                        if (v_D1F2 == 4) {
                            if (w_F168 != 0) {
                                VANOS_EX_PWM_ON();
                                SNAP_T1(w_FC2C, w_FC2A);
                            }
                            if (b_FD6A_1) {
                                v_D304 = c_48372;
                                if (!b_FD7A_1)
                                    v_D305 = f_606E2(v_D304, v_C30A);
                                else
                                    v_D305 = v_D30D;
                            } else {
                                v_D305 = v_D304 = c_48374;
                            }
                            PW1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3U) >> 16);
                            _bfld(CCM5_FF24, 0x000F, 0x0000);
                            _bfld(e_F168, 0x00FF, 0x0000);
                            CC20_FE68 = e_F052 + r9;
                            _bfld(CCM5_FF24, 0x000F, 0x000E);
                            _bfld(e_F168, 0x00FF, 0x0051);
                            if ((sint16)r9 >= 0 && (sint16)(CC20_FE68 - e_F052) <= 0)
                                _bfld(e_F168, 0x0080, 0x0080);
                            if (b_FD14_15) {
                                b_FD14_15 = 0;
                                if (v_D356 <= 2)
                                    v_D356 = 2;
                                v_C97B = c_48223 >> 1;
                            } else if (v_C97B == 0) {
                                v_C62E = 8;
                                if (b_FD26_0) {
                                    f_24722(v_C992, c_52618);
                                    b_FD8C_8 = b_FD82_6;
                                    if (v_C99C & 0x20)
                                        w_CFEA &= VANOS_EX_FMASK2;
                                } else {
                                    v_C62E = 0;
                                }
                            }
                        } else {
                            b_FD14_15 = 1;
                            if (b_FD6A_1) {
                                _bfld(CCM5_FF24, 0x000F, 0x0000);
                                _bfld(e_F168, 0x00FF, 0x0000);
                                PWMCON1_FF32_1 = 0;
                                PWMCON0_FF30_1 = 0;
                                CC20_FE68 = e_F052 + r9;
                                P7_FFD0_1 = 1;
                                _bfld(CCM5_FF24, 0x000F, 0x000E);
                                _bfld(e_F168, 0x00FF, 0x0051);
                                if ((sint16)r9 >= 0 && (sint16)(CC20_FE68 - e_F052) <= 0)
                                    _bfld(e_F168, 0x0080, 0x0080);
                            } else {
                                _bfld(CCM5_FF24, 0x000F, 0x0000);
                                _bfld(e_F168, 0x00FF, 0x0000);
                                PWMCON1_FF32_1 = 0;
                                PWMCON0_FF30_1 = 0;
                                CC20_FE68 = e_F052 + r9;
                                P7_FFD0_1 = 0;
                                _bfld(CCM5_FF24, 0x000F, 0x000E);
                                _bfld(e_F168, 0x00FF, 0x0051);
                                if ((sint16)r9 >= 0 && (sint16)(CC20_FE68 - e_F052) <= 0)
                                    _bfld(e_F168, 0x0080, 0x0080);
                            }
                        }
                    }
                } else {
                    if (w_F168 != 0) {
                        VANOS_EX_PWM_ON();
                        SNAP_T1(w_FC2C, w_FC2A);
                    }
                    v_D305 = v_D30D;
                    PW1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3U) >> 16);
                }

                if ((v_D084 == 1 || v_D084 == 2) && b_FD68_4) {
                    if (v_C310 == 0) {
                        if (b_FD66_2)
                            sw_D06C = f_60148(sw_D06C, (sint16)f_6022C(v_C30C, v_C30D) * (sint16)c_482C0);
                    } else {
                        v_C310--;
                    }
                } else {
                    v_C310 = 3;
                }

                if ((v_D1F2 == 1 || v_D1F2 == 2) && b_FD6A_4) {
                    if (v_C31A == 0) {
                        if (b_FD66_2)
                            sw_D1DA = f_60148(sw_D1DA, (sint16)f_6022C(v_C316, v_C317) * (sint16)c_482C0);
                    } else {
                        v_C31A--;
                    }
                } else {
                    v_C31A = 3;
                }
            }
        }
        }
    }

    if (b_FD66_1 || b_FD66_2) {
        r9 = f_601AE(f_601AE(c_4830D, c_4830C) >> 1, 0x0093);
        w_D040 = f_60220(f_60220(r9, v_D08E), v_D1FC);
#if SW_GEN >= 0x0110C6
        if (!b_FD16_6)
            w_D31E = f_60220(f_60220(r9, v_D090), v_D1FE);
        else
            b_FD16_6 = 0;
#else
        w_D31E = f_60220(f_60220(r9, v_D090), v_D1FE);
#endif
        f_2DB92();
    }

    b_FD66_2 = 0;
    ul_D04E = ul_D04A;
    b_FD68_6 = 0;
    ul_D1BC = ul_D1B8;
    b_FD6A_6 = 0;
}


#else /* SW_GEN < 0x0110AB */

/* SFR registers */
extern volatile uint16 PW0_FE30, PW1_FE32;

/* Bit-addressable RAM words & bits (011025 addresses) */
extern volatile uint16 w25_FD58, w25_FD5A, w25_FD5C;
extern bit b25_FD10_9, b25_FD10_10, b25_FD10_11;
extern bit b25_FD1A_9;
extern bit b25_FD2E_1, b25_FD2E_2;
extern bit b25_FD34_3;
extern bit b25_FD36_5;
extern bit b25_FD38_13;
extern bit b25_FD3C_10;
extern bit b25_FD40_6;
extern bit b25_FD58_1, b25_FD58_2, b25_FD58_3, b25_FD58_4;
extern bit b25_FD5A_1, b25_FD5A_2, b25_FD5A_4, b25_FD5A_6, b25_FD5A_7;
extern bit b25_FD5A_10, b25_FD5A_11, b25_FD5A_12, b25_FD5A_13, b25_FD5A_15;
extern bit b25_FD5C_1, b25_FD5C_2, b25_FD5C_4, b25_FD5C_6, b25_FD5C_7;
extern bit b25_FD5C_10, b25_FD5C_11, b25_FD5C_12, b25_FD5C_13, b25_FD5C_15;
extern bit b25_FD6A_7;
extern bit b25_FD74_14, b25_FD74_15;
extern bit b25_FD76_0, b25_FD76_1;
extern bit b25_FD78_1, b25_FD78_2, b25_FD78_3;
extern bit b25_FD80_1, b25_FD80_4, b25_FD80_5, b25_FD80_6, b25_FD80_7, b25_FD80_8, b25_FD80_9;
extern bit b25_FD84_9;

/* RAM variables (011025 addresses) */
extern uint16 w25_C178, w25_C184;
extern volatile uint16 w25_C194;
extern uint16 w25_C3A4;
extern uint16 w25_C42A, w25_C42C;
extern uint8  v25_C42D;
extern sint16 sw25_C42E;
extern uint8  v25_C430[];
extern uint32 ul25_C434, ul25_C438;
extern uint16 w25_C440, w25_C444;
extern uint16 w25_C54C;
extern sint16 sw25_C54E;
extern sint8  sb25_C54F;
extern uint8  v25_C551, v25_C553;
extern uint16 w25_C554, w25_C556, w25_C558;
extern sint16 sw25_C55A;
extern sint16 sw25_C55C;
extern uint16 w25_C55E, w25_C560;
extern uint8  v25_C562, v25_C563;
extern uint8  v25_C56A, v25_C56B, v25_C56C, v25_C56D, v25_C56E, v25_C56F, v25_C570;
extern uint8  v25_C571[];
extern uint8  v25_C673, v25_C674, v25_C677, v25_C678, v25_C679, v25_C67A, v25_C67D;
extern uint8  v25_C67E;
extern uint8  v25_C681[];
extern sint8  sb25_C689;
extern uint8  v25_C68A;
extern uint16 w25_C68C;
extern uint8  v25_C68D;
extern sint16 sw25_C68E;
extern uint8  v25_C690[];
extern uint32 ul25_C694, ul25_C698;
extern uint16 w25_C6A0, w25_C6A4;
extern uint16 w25_C7AC;
extern sint16 sw25_C7AE;
extern sint8  sb25_C7AF;
extern uint8  v25_C7B1, v25_C7B3;
extern uint16 w25_C7B4, w25_C7B6, w25_C7B8;
extern sint16 sw25_C7BA;
extern sint16 sw25_C7BC;
extern uint16 w25_C7BE, w25_C7C0;
extern uint8  v25_C7C2, v25_C7C3;
extern uint8  v25_C7CA, v25_C7CB, v25_C7CC, v25_C7CD, v25_C7CE, v25_C7CF, v25_C7D0;
extern uint8  v25_C7D1[];
extern uint8  v25_C8D3, v25_C8D4, v25_C8D7, v25_C8D8, v25_C8D9, v25_C8DA, v25_C8DD;
extern uint8  v25_C8DE;
extern uint8  v25_C8E1[];
extern sint8  sb25_C8E9;
extern uint8  v25_C8EA;
extern sint8  sb25_C8EC, sb25_C8ED;
extern uint8  v25_CAAE;
extern uint8  v25_CAE9, v25_CAEA, v25_CAEB, v25_CAEC, v25_CAED, v25_CAEE, v25_CAEF, v25_CAF0, v25_CAF1;
extern sint8  sb25_CAF3, sb25_CAF4;
extern uint8  v25_CAF5, v25_CAF6, v25_CAF7, v25_CAF8, v25_CAF9;
extern uint8  v25_CCAB;
extern uint8  v25_D06A[], v25_D074, v25_D076[], v25_D080;
extern uint8  v25_D08E[], v25_D098, v25_D09A[], v25_D0A4;
extern uint16 w25_D49A;
extern uint16 w25_E01C;
extern uint8  v25_E044, v25_E048, v25_E04C, v25_E04F;
extern uint16 w25_E3E2, w25_E3E4, w25_E422;
extern sint8  sb25_E464, sb25_E465;
extern uint8  v25_F917;

/* Calibration constants (011025 flash addresses) */
extern const uint8 c25_481CD, c25_48211, c25_4822A, c25_48237, c25_48298, c25_48299, c25_4829A;
extern const uint8 c25_482DC, c25_482DD, c25_482DF, c25_482E0, c25_482E1, c25_482E2, c25_482E3;
extern const uint8 c25_482E4, c25_482E5, c25_482E6, c25_482E7, c25_482E8;
extern const uint8 c25_48326, c25_4833A, c25_4833B, c25_4833C, c25_4833D;
extern const uint8 c25_483A1, c25_483A5, c25_483BA, c25_483C0;
extern const sint8 sc25_4869B, sc25_4869C;
extern const sint8 sc25_486A5;
extern const uint8 c25_48A32[], c25_48AF0[], c25_48AF7[], c25_48C96[], c25_48D90[];
extern const uint8 c25_490F4[], c25_49102[], c25_49110[], c25_49132[];
extern const uint8 c25_4D3C6[], c25_4D3CE[];
extern const uint8 c25_4D4D6[], c25_4D4FA[], c25_4D51E[], c25_4D5DE[];
extern const uint8 c25_4D69E[], c25_4D6AE[], c25_4D6BE[], c25_4D6E2[];
extern const uint8 c25_4D706[], c25_4D7C6[], c25_4D886[], c25_4D896[];
extern const uint8 c25_4DB20[], c25_4E184[], c25_4EBF0[];
extern const sint8 sc25_5210A;
extern const uint8 c25_525A4[], c25_525B4[], c25_525D4[], c25_525E4[];
extern const uint8 c25_52A66[], c25_52A7C[];

/* Helpers */
extern void   f_24548(uint8 *rec, const uint8 *cfg, uint8 a, uint8 b);
extern void   f_24722(uint8 *rec, const uint8 *cfg);
extern void   f_2DB92(void);
extern void   f_2DC24(void);
extern void   f_2DFAA(uint8 *st, const uint8 *cfg, volatile uint16 *flags);
extern uint16 f_60000(sint16 x);
extern sint16 f_60148(sint16 a, sint16 b);
extern sint8  f_60158(sint16 a, sint16 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern sint8  f_6022C(uint8 a, uint8 b);
extern uint8  f_60580(uint16 a, uint16 b, sint8 f);
extern uint8  f_606E2(uint8 a, uint8 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern uint8  f_60846(sint16 x, sint16 lo, sint16 hi);
extern void   f_60882(const void *tab, uint8 x);
extern void   f_608CA(const void *tab, uint8 x);
extern uint8  f_60904(uint8 x, uint8 lo, uint8 hi);
extern void   f_60916(const void *tab, uint16 x);
extern void   f_6095A(const void *tab, uint16 x);
extern uint8  f_609A4(const void *tab);
extern uint8  f_60A0C(const void *tab);
extern void   f_60B40(const void *tab, uint8 x);
extern uint8  f_60C2C(const void *tab);

#define VANOS25_IN_FALLBACK() { \
    v25_C673 = c25_4833D; \
    if (!b25_FD76_0) \
        v25_C674 = f_606E2(v25_C673, v25_CAEB); \
    else \
        v25_C674 = v25_C67D; \
    PW0_FE30 = (uint16)(((uint32)((uint16)v25_C674 << 8) * 0x04E3U) >> 16); \
    _bfld(w25_FD5A, 0x0007, 0x0002); \
}

#define VANOS25_EX_FALLBACK() { \
    v25_C8D3 = c25_4833A; \
    if (!b25_FD76_1) \
        v25_C8D4 = f_606E2(v25_C8D3, v25_CAEB); \
    else \
        v25_C8D4 = v25_C8DD; \
    PW1_FE32 = (uint16)(((uint32)((uint16)v25_C8D4 << 8) * 0x04E3U) >> 16); \
    _bfld(w25_FD5C, 0x0007, 0x0002); \
}

#define VANOS25_RESET_EX() { \
    w25_E3E4 = 0; \
    sw25_C7BC = 0; \
    w25_C7BE = 0; \
    w25_C7C0 = 0; \
    v25_C7B1 = c25_482E3; \
    v25_C7B3 = c25_482E0; \
    v25_C7CA = c25_482E0; \
    sb25_C8E9 = 0; \
    v25_C7CF = 0; \
    v25_C8EA = 0; \
    w25_C7B8 = 0; \
    v25_C7CB = c25_482E0; \
    v25_C7CD = c25_482E0; \
    w25_FD5C = 0; \
    w25_C7AC = (uint16)((sint16)sc25_4869B + 0x0558); \
    sw25_C68E = 0; \
}

#define VANOS25_RESET_IN() { \
    w25_E3E2 = 0; \
    sw25_C55C = 0; \
    w25_C55E = 0; \
    w25_C560 = 0; \
    v25_C551 = c25_482E2; \
    v25_C553 = c25_482E1; \
    v25_C56B = c25_482E1; \
    v25_C56A = c25_482E1; \
    sb25_C689 = 0; \
    v25_C56F = 0; \
    v25_C56D = c25_482E1; \
    v25_C68A = 0; \
    w25_C558 = 0; \
    w25_FD5A = 0; \
    w25_C54C = (uint16)((sint16)sc25_4869C + 0x0200); \
    sw25_C42E = 0; \
}

void f_2BF32(void)
{
    uint16 r9;

    v25_C67E = (uint8)sc25_5210A;
    _bfld(w25_FD5A, 0x0C10, 0x0000);
    v25_C8DE = (uint8)sc25_486A5;
    _bfld(w25_FD5C, 0x0C10, 0x0000);

    if (b25_FD78_2 || b25_FD80_4 || b25_FD80_6 || b25_FD80_5 || b25_FD78_3 || b25_FD80_7 ||
        b25_FD80_9 || b25_FD80_8 || b25_FD6A_7 || b25_FD84_9 || b25_FD78_1 || b25_FD38_13 ||
        b25_FD80_1 || b25_FD3C_10) {
        if (v25_CAEA != 3) {
            r9 = f_6022C(v25_C56B, c25_482E1);
            if ((sint8)r9 < 0)
                w25_E01C = (uint16)((sint16)(sint8)r9 + 0x0080) << 8;
            else
                w25_E01C = 0x8000;
            v25_CAEA = 3;
            VANOS25_RESET_EX();
            VANOS25_RESET_IN();
            b25_FD58_2 = 0;
            VANOS25_IN_FALLBACK();
            VANOS25_EX_FALLBACK();
            f_2DC24();
            if (b25_FD80_4 || b25_FD80_7)
                b25_FD10_10 = 1;
        }
    } else {
        switch (v25_CAEA) {
        case 0:
            if (!b25_FD2E_1 && b25_FD58_3 && v25_CAAE == 0 && v25_E04C >= c25_483A5 &&
                v25_E048 >= c25_483C0 && v25_E048 <= c25_483BA) {
                v25_CAEA = 1;
                f_60B40(c25_48D90, v25_E04C);
                v25_CAF8 = v25_CAF0 = f_60C2C(c25_4EBF0);
                v25_CAE9 = 0;
            } else if (b25_FD58_2 & b25_FD10_9) {
                v25_C56D = f_60846((sint16)v25_C56E + sw25_C55A, 0, 0x00FF);
                sb25_C689 = f_6022C(v25_C56B, v25_C56D);
                v25_C56F = (uint8)f_60000(sb25_C689);
                v25_C7CD = f_60846((sint16)v25_C7CE + sw25_C7BA, 0, 0x00FF);
                sb25_C8E9 = f_6022C(v25_C7CB, v25_C7CD);
                v25_C7CF = (uint8)f_60000(sb25_C8E9);
            }
            break;

        case 1:
            if (f_601F8(c25_483A5, c25_483A1) > v25_E04C ||
                v25_E048 < c25_483C0 || v25_E048 > c25_483BA) {
                v25_CAEA = 0;
                b25_FD58_2 = 0;
                VANOS25_IN_FALLBACK();
                VANOS25_EX_FALLBACK();
                VANOS25_RESET_IN();
                VANOS25_RESET_EX();
                w25_FD58 &= 0xFFFD;
            } else {
                f_60882(c25_48C96, v25_E044);
                if (v25_CAF0 == 0 && v25_CAF8 == 0 &&
                    f_601F8(f_609A4(c25_4E184), c25_483A1) > v25_E04C) {
                    v25_CAEA = 2;
                    v25_CAE9 = 0;
                    v25_C562 = 0;
                    v25_C7C2 = 0;
                    w25_C444 = w25_C194;
                    w25_C6A4 = w25_C194;
                    w25_C554 = (uint16)v25_C56B << 8;
                    v25_C56C = v25_C56B;
                    w25_C556 = (uint16)v25_C56B << 8;
                    v25_C563 = 0xFF;
                    w25_C7B4 = (uint16)v25_C7CB << 8;
                    v25_C7CC = v25_C7CB;
                    w25_C7B6 = (uint16)v25_C7CB << 8;
                    v25_C7C3 = 0xFF;
                    b25_FD5A_12 = 1;
                    b25_FD5C_12 = 1;
                    v25_C570 = 0;
                    v25_C7D0 = 0;
                    r9 = 0x0100;
                    do {
                        r9--;
                        v25_C571[r9] = v25_C56B;
                        v25_C7D1[r9] = v25_C7CB;
                    } while (r9 != 0);
                    b25_FD58_1 = 1;
                    if (b25_FD1A_9) {
                        f_24722(v25_D06A, c25_525A4);
                        b25_FD80_5 = b25_FD40_6;
                        if (v25_D074 & 0x20)
                            w25_D49A &= 0xFFDF;
                    } else {
                        v25_E04F = 0;
                    }
                    if (b25_FD1A_9) {
                        f_24722(v25_D08E, c25_525D4);
                        b25_FD80_8 = b25_FD40_6;
                        if (v25_D098 & 0x20)
                            w25_D49A &= 0xFEFF;
                    } else {
                        v25_E04F = 0;
                    }
                } else {
                    if (v25_CAE9 >= 2) {
                        sw25_C42E = (sint16)v25_C56E - (sint16)v25_CAEE;
                        if ((uint8)f_60000(sw25_C42E) < c25_482DD) {
                            b25_FD5A_4 = 1;
                            if (b25_FD58_2) {
                                if (v25_CAF0 > 0) {
                                    w25_C42C = f_6075C(w25_C42C, (uint16)v25_C56E << 8, (uint16)c25_4829A << 8);
                                    sw25_C55A = c25_482E1 - (sint16)v25_C42D;
                                    if (f_601F8(c25_482E1, c25_482DF) <= v25_C42D &&
                                        f_6019E(c25_482E1, c25_482DF) >= v25_C42D) {
                                        if (b25_FD1A_9) {
                                            f_24548(v25_D06A, c25_525A4, c25_481CD, c25_48211);
                                            b25_FD80_5 = b25_FD40_6;
                                            if (v25_D074 & 0x20)
                                                w25_D49A &= 0xFFDF;
                                        } else {
                                            v25_E04F = 0;
                                        }
                                    } else {
                                        if (f_60000(sw25_C55A) > c25_48237) {
                                            v25_E04F = 8;
                                            if (b25_FD1A_9) {
                                                f_24548(v25_D06A, c25_525A4, c25_481CD, c25_48211);
                                                b25_FD80_5 = b25_FD40_6;
                                                if (v25_D074 & 0x20)
                                                    w25_D49A &= 0xFFDF;
                                            } else {
                                                v25_E04F = 0;
                                            }
                                        }
                                        if (v25_C56E > c25_482E1)
                                            sw25_C55A = -(sint16)c25_482DF;
                                        else
                                            sw25_C55A = c25_482DF;
                                    }
                                    if (!b25_FD80_5) {
                                        if (sw25_C54E < -32512)
                                            sw25_C54E = (sint16)0x8100;
                                        sw25_C54E = f_60148(sw25_C54E, (sint16)f_60158(f_6022C(v25_C56E, v25_CAED), (sint8)-sb25_C54F) * (sint16)c25_48298);
                                        v25_CAF0--;
                                    }
                                }
                                if (!b25_FD80_5) {
                                    v25_C56D = f_60846((sint16)v25_C56E + sw25_C55A, 0, 0x00FF);
                                    sb25_C689 = f_6022C(v25_C56B, v25_C56D);
                                    v25_C56F = (uint8)f_60000(sb25_C689);
                                }
                            }
                        }

                        sw25_C68E = v25_CAF6 - (sint16)v25_C7CE;
                        if ((uint8)f_60000(sw25_C68E) < c25_482DD) {
                            b25_FD5C_4 = 1;
                            if (b25_FD58_2) {
                                if (v25_CAF8 > 0) {
                                    w25_C68C = f_6075C(w25_C68C, (uint16)v25_C7CE << 8, (uint16)c25_4829A << 8);
                                    sw25_C7BA = c25_482E0 - (sint16)v25_C68D;
                                    if (f_601F8(c25_482E0, c25_482DF) <= v25_C68D &&
                                        f_6019E(c25_482E0, c25_482DF) >= v25_C68D) {
                                        if (b25_FD1A_9) {
                                            f_24548(v25_D08E, c25_525D4, c25_481CD, c25_48211);
                                            b25_FD80_8 = b25_FD40_6;
                                            if (v25_D098 & 0x20)
                                                w25_D49A &= 0xFEFF;
                                        } else {
                                            v25_E04F = 0;
                                        }
                                    } else {
                                        if (f_60000(sw25_C7BA) > c25_48237) {
                                            v25_E04F = 8;
                                            if (b25_FD1A_9) {
                                                f_24548(v25_D08E, c25_525D4, c25_481CD, c25_48211);
                                                b25_FD80_8 = b25_FD40_6;
                                                if (v25_D098 & 0x20)
                                                    w25_D49A &= 0xFEFF;
                                            } else {
                                                v25_E04F = 0;
                                            }
                                        }
                                        if (v25_C7CE > c25_482E0)
                                            sw25_C7BA = -(sint16)c25_482DF;
                                        else
                                            sw25_C7BA = c25_482DF;
                                    }
                                    if (!b25_FD80_8) {
                                        if (sw25_C7AE < -32512)
                                            sw25_C7AE = (sint16)0x8100;
                                        sw25_C7AE = f_60148(sw25_C7AE, (sint16)f_60158(f_6022C(v25_C7CE, v25_CAF5), (sint8)-sb25_C7AF) * (sint16)c25_48298);
                                        v25_CAF8--;
                                    }
                                }
                                if (!b25_FD80_8) {
                                    v25_C7CD = f_60846((sint16)v25_C7CE + sw25_C7BA, 0, 0x00FF);
                                    sb25_C8E9 = f_6022C(v25_C7CB, v25_C7CD);
                                    v25_C7CF = (uint8)f_60000(sb25_C8E9);
                                }
                            }
                        }
                    } else {
                        v25_CAE9++;
                    }
                    v25_CAEE = v25_CAED;
                    v25_CAED = v25_C56E;
                    v25_CAF6 = v25_CAF5;
                    v25_CAF5 = v25_C7CE;
                }
            }
            break;

        case 2:
            if (f_601F8(c25_483A5, c25_483A1) > v25_E04C ||
                v25_E048 > c25_483BA || v25_E048 < c25_483C0) {
                v25_CAEA = 0;
                b25_FD58_2 = 0;
                VANOS25_IN_FALLBACK();
                VANOS25_EX_FALLBACK();
                VANOS25_RESET_IN();
                VANOS25_RESET_EX();
                w25_FD58 &= 0xFFFD;
            } else {
                f_60882(c25_48C96, v25_E044);
                if (f_609A4(c25_4E184) < v25_E04C) {
                    v25_CAEA = 1;
                    w25_E3E2 = 0;
                    v25_C56B = c25_482E1;
                    w25_FD5A = 0;
                    w25_E01C = 0x8000;
                    w25_E3E4 = 0;
                    v25_C7CB = c25_482E0;
                    w25_FD5C = 0;
                    w25_E422 = 0;
                    VANOS25_IN_FALLBACK();
                    VANOS25_EX_FALLBACK();
                    v25_CAE9 = 0;
                    w25_FD58 &= 0xFFFD;
                } else {
                    if (b25_FD2E_2) {
                        f_60916(c25_490F4, w25_C184);
                        f_6095A(c25_49102, w25_C178);
                        v25_CAEF = f_60580(f_60A0C(c25_4D4FA), f_60A0C(c25_4D6E2), sb25_CAF3);
                        v25_CAF7 = f_60580(f_60A0C(c25_4D4D6), f_60A0C(c25_4D6BE), sb25_C8EC);
                        if (b25_FD36_5 && b25_FD58_4) {
                            f_60882(c25_48A32, v25_CCAB);
                            v25_CAEF = f_60188(v25_CAEF, (sint8)(f_609A4(c25_4D3CE) - 0x80));
                            v25_CAF7 = f_60188(v25_CAF7, (sint8)-(sint8)(f_609A4(c25_4D3C6) - 0x80));
                        }
                    } else {
                        f_60916(c25_49110, w25_C184);
                        if (b25_FD10_11) {
                            v25_CAEF = f_60580(f_609A4(c25_4D6AE), f_609A4(c25_4D896), sb25_CAF4);
                            v25_CAF7 = f_60580(f_609A4(c25_4D69E), f_609A4(c25_4D886), sb25_C8ED);
                        } else {
                            f_6095A(c25_49132, w25_C178);
                            if (b25_FD34_3) {
                                v25_CAEF = f_60580(f_60A0C(c25_4D5DE), f_60A0C(c25_4D7C6), sb25_CAF4);
                                v25_CAF7 = f_60580(f_60A0C(c25_4D51E), f_60A0C(c25_4D706), sb25_C8ED);
                            } else {
                                v25_CAEF = f_60580(f_60A0C(c25_4D5DE),
                                    (uint8)(c25_482E1 - (uint8)((uint16)(((sint16)c25_482E1 - (sint16)f_60A0C(c25_4D7C6)) * c25_4822A) >> 8)),
                                    sb25_CAF4);
                                v25_CAF7 = f_60580(f_60A0C(c25_4D51E),
                                    c25_482E0 - ((uint16)(((sint16)c25_482E0 - (sint16)f_60A0C(c25_4D706)) * c25_4822A) >> 8),
                                    sb25_C8ED);
                            }
                        }
                    }

                    if (b25_FD74_14 || b25_FD5A_15 || b25_FD5A_13) {
                        if (b25_FD5A_13) {
                            switch (v25_C677) {
                            case 0:
                                v25_C678 = v25_C679;
                                v25_C677 = 1;
                                break;
                            case 2:
                                if ((uint16)(w25_C194 - w25_C440) > 0x01F4) {
                                    v25_C678 = v25_C67A;
                                    w25_C440 = w25_C194;
                                    v25_C677 = 3;
                                }
                                break;
                            case 4:
                                if ((uint16)(w25_C194 - w25_C440) > 0x01F4) {
                                    v25_C678 = v25_C679;
                                    w25_C440 = w25_C194;
                                    v25_C677 = 5;
                                }
                            }
                        }
                        v25_C56C = v25_C678;
                    } else {
                        v25_CAEF = f_60188(v25_CAEF, sb25_E465);
                        if (b25_FD5A_12) {
                            while ((uint16)(w25_C194 - w25_C444) >= c25_48326) {
                                w25_C444 += c25_48326;
                                v25_C56A--;
                                if (v25_C56A <= v25_CAEF) {
                                    b25_FD5A_12 = 0;
                                    v25_C56A = v25_CAEF;
                                    break;
                                }
                            }
                            v25_CAEF = v25_C56A;
                        }
                        if (v25_C562 == 3 || v25_C562 == 4 || v25_C562 == 5 ||
                            (uint8)f_60000(f_6022C(v25_CAEF, v25_C56C)) > c25_482E8)
                            v25_C56C = v25_CAEF;
                    }
                    v25_C56C = f_60904(v25_C56C, (uint8)(c25_482E1 - c25_482E7), c25_482E1);

                    if (b25_FD74_15 || b25_FD5C_15 || b25_FD5C_13) {
                        if (b25_FD5C_13) {
                            switch (v25_C8D7) {
                            case 0:
                                v25_C8D8 = v25_C8D9;
                                v25_C8D7 = 1;
                                break;
                            case 2:
                                if ((uint16)(w25_C194 - w25_C6A0) > 0x01F4) {
                                    v25_C8D8 = v25_C8DA;
                                    w25_C6A0 = w25_C194;
                                    v25_C8D7 = 3;
                                }
                                break;
                            case 4:
                                if ((uint16)(w25_C194 - w25_C6A0) > 0x01F4) {
                                    v25_C8D8 = v25_C8D9;
                                    w25_C6A0 = w25_C194;
                                    v25_C8D7 = 5;
                                }
                            }
                        }
                        v25_C7CC = v25_C8D8;
                    } else {
                        v25_CAF7 = f_60188(v25_CAF7, sb25_E464);
                        if (b25_FD5C_12) {
                            while ((uint16)(w25_C194 - w25_C6A4) >= c25_48326) {
                                w25_C6A4 += c25_48326;
                                v25_C7CA--;
                                if (v25_C7CA <= v25_CAF7) {
                                    b25_FD5C_12 = 0;
                                    (void)(v25_C7CA >= v25_CAF7);
                                    break;
                                }
                            }
                            v25_CAF7 = v25_C7CA;
                        }
                        if (v25_C7C2 == 3 || v25_C7C2 == 4 || v25_C7C2 == 5 ||
                            (uint8)f_60000(f_6022C(v25_CAF7, v25_C7CC)) > c25_482E8)
                            v25_C7CC = v25_CAF7;
                    }
                    v25_C7CC = f_60904(v25_C7CC, (uint8)(c25_482E0 - c25_482E6), c25_482E0);

                    f_2DFAA(v25_C430, c25_52A66, &w25_FD5A);
                    f_2DFAA(v25_C690, c25_52A7C, &w25_FD5C);

                    if (v25_CAE9 >= 2) {
                        sw25_C42E = (sint16)v25_C56D - (sint16)v25_CAEE;
                        if ((uint8)f_60000(sw25_C42E) < c25_482DC)
                            b25_FD5A_4 = 1;
                        sw25_C68E = v25_CAF6 - (sint16)v25_C7CD;
                        if ((uint8)f_60000(sw25_C68E) < c25_482DC)
                            b25_FD5C_4 = 1;
                    } else {
                        v25_CAE9++;
                    }
                    v25_CAEE = v25_CAED;
                    v25_CAED = v25_C56D;
                    v25_CAF6 = v25_CAF5;
                    v25_CAF5 = v25_C7CD;

                    if (b25_FD5A_11) {
                        v25_E04F = 8;
                        if (b25_FD1A_9) {
                            f_24722(v25_D076, c25_525B4);
                            b25_FD80_6 = b25_FD40_6;
                            if (v25_D080 & 0x20)
                                w25_D49A &= 0xFFBF;
                        } else {
                            v25_E04F = 0;
                        }
                    } else if (b25_FD5A_10) {
                        if (b25_FD1A_9) {
                            f_24722(v25_D076, c25_525B4);
                            b25_FD80_6 = b25_FD40_6;
                            if (v25_D080 & 0x20)
                                w25_D49A &= 0xFFBF;
                        } else {
                            v25_E04F = 0;
                        }
                    }

                    if (!b25_FD76_0) {
                        if (b25_FD5A_2) {
                            w25_E3E2 = 0;
                            f_60882(c25_48AF0, v25_CAEC);
                            f_608CA(c25_48AF7, v25_E048);
                            v25_C674 = f_60188(f_60188(f_60A0C(c25_4DB20), (sint8)v25_C67E), (sint8)(v25_C681[v25_F917] - 0x80));
                        } else {
                            if (b25_FD5A_1) {
                                w25_E3E2 = (uint16)sw25_C55C >> 3;
                                v25_C673 = c25_4833D;
                                if (!b25_FD76_0)
                                    v25_C674 = f_606E2(v25_C673, v25_CAEB);
                                else
                                    v25_C674 = v25_C67D;
                            } else {
                                w25_E3E2 = (uint16)(-sw25_C55C) >> 3;
                                v25_C674 = v25_C673 = c25_4833B;
                            }
                            b25_FD5C_7 = 0;
                        }
                    } else {
                        v25_C674 = v25_C67D;
                    }
                    PW0_FE30 = (uint16)(((uint32)((uint16)v25_C674 << 8) * 0x04E3U) >> 16);

                    if (b25_FD5C_11) {
                        v25_E04F = 8;
                        if (b25_FD1A_9) {
                            f_24722(v25_D09A, c25_525E4);
                            b25_FD80_9 = b25_FD40_6;
                            if (v25_D0A4 & 0x20)
                                w25_D49A &= 0xFDFF;
                        } else {
                            v25_E04F = 0;
                        }
                    } else if (b25_FD5C_10) {
                        if (b25_FD1A_9) {
                            f_24722(v25_D09A, c25_525E4);
                            b25_FD80_9 = b25_FD40_6;
                            if (v25_D0A4 & 0x20)
                                w25_D49A &= 0xFDFF;
                        } else {
                            v25_E04F = 0;
                        }
                    }

                    if (!b25_FD76_1) {
                        if (b25_FD5C_2) {
                            w25_E3E4 = 0;
                            f_60882(c25_48AF0, v25_CAEC);
                            f_608CA(c25_48AF7, v25_E048);
                            v25_C8D4 = f_60188(f_60188(f_60A0C(c25_4DB20), (sint8)v25_C8DE), (sint8)(v25_C8E1[v25_F917] - 0x80));
                        } else {
                            if (b25_FD5C_1) {
                                w25_E3E4 = (uint16)sw25_C7BC >> 3;
                                v25_C8D3 = c25_4833A;
                                if (!b25_FD76_1)
                                    v25_C8D4 = f_606E2(v25_C8D3, v25_CAEB);
                                else
                                    v25_C8D4 = v25_C8DD;
                            } else {
                                w25_E3E4 = (uint16)(-sw25_C7BC) >> 3;
                                v25_C8D4 = v25_C8D3 = c25_4833C;
                            }
                            b25_FD5A_7 = 0;
                        }
                    } else {
                        v25_C8D4 = v25_C8DD;
                    }
                    PW1_FE32 = (uint16)(((uint32)((uint16)v25_C8D4 << 8) * 0x04E3U) >> 16);

                    if ((v25_C562 == 1 || v25_C562 == 2) && b25_FD5A_4) {
                        if (v25_CAF1 == 0) {
                            if (b25_FD58_2)
                                sw25_C54E = f_60148(sw25_C54E, (sint16)f_6022C(v25_CAED, v25_CAEE) * (sint16)c25_48299);
                        } else {
                            v25_CAF1--;
                        }
                    } else {
                        v25_CAF1 = 3;
                    }

                    if ((v25_C7C2 == 1 || v25_C7C2 == 2) && b25_FD5C_4) {
                        if (v25_CAF9 == 0) {
                            if (b25_FD58_2)
                                sw25_C7AE = f_60148(sw25_C7AE, (sint16)f_6022C(v25_CAF5, v25_CAF6) * (sint16)c25_48299);
                        } else {
                            v25_CAF9--;
                        }
                    } else {
                        v25_CAF9 = 3;
                    }
                }
            }
        }
    }

    if (b25_FD58_1 || b25_FD58_2) {
        r9 = f_601AE(f_601AE(c25_482E5, c25_482E4) >> 1, 0x0093);
        w25_C42A = f_60220(f_60220(r9, v25_C56B), v25_C7CB);
        w25_C3A4 = f_60220(f_60220(r9, v25_C56D), v25_C7CD);
        f_2DB92();
    }

    b25_FD58_2 = 0;
    ul25_C438 = ul25_C434;
    b25_FD5A_6 = 0;
    ul25_C698 = ul25_C694;
    b25_FD5C_6 = 0;
}




void f_27902(void) /* 0110C6: 0x27902 */
{
    b25_FD5A_6 = 1;
    _bfld(w25_FD5A, 0x0007, 0x0004);
    if (!b25_FD76_0) {
        f_60882((uint16)c25_48AF0, v25_CAEC);
        f_608CA((uint16)c25_48AF7, v25_E048);
        v25_C674 = f_60188(f_60188(f_60A0C((uint16)c25_4DB20), (sint8)v25_C67E),
                           (sint8)(v25_C681[v25_F917] - 0x80));
    } else {
        v25_C674 = v25_C67D;
    }
    PW0_FE30 = (uint16)(((uint32)((uint16)v25_C674 << 8) * 0x04E3U) >> 16);
}

void f_27974(void) /* 0110C6: 0x27974 */
{
    b25_FD5C_6 = 1;
    _bfld(w25_FD5C, 0x0007, 0x0004);
    if (!b25_FD76_1) {
        f_60882((uint16)c25_48AF0, v25_CAEC);
        f_608CA((uint16)c25_48AF7, v25_E048);
        v25_C8D4 = f_60188(f_60188(f_60A0C((uint16)c25_4DB20), (sint8)v25_C8DE),
                           (sint8)(v25_C8E1[v25_F917] - 0x80));
    } else {
        v25_C8D4 = v25_C8DD;
    }
    PW1_FE32 = (uint16)(((uint32)((uint16)v25_C8D4 << 8) * 0x04E3U) >> 16);
}

#endif
