/*
 * opstate_step.c - MS42 engine operating-state machine step (f_23720)
 */
#include "ms42.h"


extern void   f_60882(const uint8 *ax, uint8 v);
extern uint8  f_609A4(const uint8 *tbl);
extern void   f_60916(const uint16 *ax, uint16 v);
extern void   f_6095A(const uint16 *ax, uint16 v);
extern uint16 f_609D8(const uint16 *tbl);
extern uint16 f_60AA4(const uint16 *tbl);
extern void   f_60B40(const uint8 *ax, uint8 v);
extern uint8  f_60BDE(const uint8 *tbl);
extern uint16 f_60BEA(const uint16 *tbl);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern sint8  f_60494(sint8 a, uint8 b);
extern uint8  f_2642C(uint8 a, uint8 b);

extern void   f_1F64E(void);
extern void   f_29330(void);
extern void   f_2BA0A(void);
extern void   f_2BA96(void);
extern void   f_318D6(void);
extern void   f_319F6(void);
extern void   f_36AA6(void);
extern void   f_3818C(void);
extern void   f_381A6(void);
extern void   f_381D8(void);
extern void   f_3B6DC(void);
extern void   f_3D114(void);
extern void   f_71164(void);
extern void   f_711B8(void);

extern uint16 i_FD3C, i_FD3E, i_FD40, i_FD4A, i_FD50, i_FD52, i_FD56;
#if SW_GEN >= 0x0110AB
#define OPST_FD56_MASK 0x0803
#else
#define OPST_FD56_MASK 0x0003
extern uint16 i25_FD32, w25_C900, w25_C270, w25_E422;
#define i_FD40 i25_FD32
#define w_FA6E w25_C900
#define w_E170 w25_C270
extern uint8 v25_F9CD, v25_F9D2, v25_E275, v25_E276, v25_E347, v25_E348;
#define v_C432 v25_F9CD
#define v_C433 v25_F9D2
extern bit b25_FD48_3, b25_FD0E_6;
extern uint16 w25_C2AC, w25_C2AE, w25_C2B2;
extern const uint16 c25_48654;
#endif
extern uint16 w_CF24, w_CF26, w_E08A, w_E08C, w_E08E, w_E090, w_E13C, w_E170, w_E1BE, w_E1D8;
extern uint16 w_E1E2, w_E1E4, w_E1E6, w_E1EC, w_E1EE, w_E1F0;
extern uint16 w_E20A, w_E20E, w_E210, w_E212, w_E226, w_E252;
extern uint16 w_E33E, w_E39C, w_E412, w_E428, w_E486, w_E4FA, w_E510, w_E514;
extern uint16 w_F970, w_F97E, w_F980, w_F986, w_F992, w_F998, w_F99C, w_F9A0;
extern uint16 w_F9A6, w_F9A8, w_F9AA, w_F9AC, w_F9AE, w_F9B0, w_F9C6, w_F9C8;
extern uint16 w_F9CC, w_F9D4, w_F9E4, w_F9EA, w_F9F8;
extern uint16 w_FA22, w_FA24, w_FA40, w_FA54, w_FA62, w_FA68, w_FA6A, w_FA6C;
extern uint16 w_FA6E, w_FA72, w_FA74, w_FA76, w_FA78, w_FA7C;
extern volatile uint16 w_FA7A;
extern uint16 w_FBE4, w_FBE6;

extern uint8  v_C187, v_C18B, v_C192, v_C193, v_C198, v_C199;
#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
extern uint8  v_C189, v_C18A;
#else
extern uint8  v_C189_a[2];              /* 0110C6: 0xC189 */
#define v_C189 v_C189_a[0]
#define v_C18A v_C189_a[1]
#endif
extern uint8  v_C1A9, v_C1AA, v_C1AB, v_C1CA, v_C1CB, v_C1D0, v_C1D3;
extern uint8  v_C314, v_C424, v_C426, v_C42E, v_C432, v_C433, v_C434, v_C442, v_C44C;
extern uint8  v_C45A, v_C461, v_C624, v_CE64, v_D1AB, v_D319, v_D34F, v_DFF1;
extern uint8  v_E083, v_E085, v_E40B, v_E40C, v_E4F5, v_E4F6, v_E53C, v_E56D;
extern uint8  v_F919, v_FA41, v_FA43, v_FA63;
extern sint8  v_C42F;

extern const uint8  c_48228, c_48237, c_4825C, c_48284, c_482A8, c_482C8, c_482C9, c_482CA, c_482CB;
extern const uint8  c_482D7, c_482DC, c_482F7, c_482FB, c_482FD, c_48348, c_48363;
extern const uint8  c_483C5, c_483CA, c_483CC, c_483FE;
extern const sint8  c_4884A;
extern const uint16 c_484B6, c_484B8, c_4868C, c_48748, c_4875E, c_48764, c_48766, c_48768;
extern const uint16 c_48772, c_4877E, c_48780, c_48784, c_48794, c_48796, c_487B0, c_487FC, c_48836;

extern const uint8  c_48A5D[], c_48C08[], c_48CA4[], c_48F86[], c_49028[], c_4902D[], c_490B5[];
extern const uint16 c_493F4[], c_49402[], c_49644[], c_4B5F6[], c_4B626[];
extern const uint16 c_4CD16[], c_4CDEE[];
extern const uint8  c_4D4AD[], c_4D5FE[], c_4D606[], c_4D60E[], c_4E984[], c_4E988[], c_4ED76[];
extern const uint8  c_4F6B6[], c_4F6BC[], c_4F7D2[], c_4F7DC[];

extern bit P6_FFCC_7;
#if SW_GEN >= 0x0110C6
#define OPST_C483CA c_483CA
#define OPST_C483FE c_483FE
#else
extern uint8  v_E273;                   /* 0110C6: 0xE273 */
extern uint16 w_F9CA;
extern const uint8  c_4900D[];          /* 0110C6: 0x4900D */
extern const uint8  c_4F75B[];          /* 0110C6: 0x4F75B */
extern const uint8  c_48F91[];          /* 0110C6: 0x48F91 */
extern const uint16 c_4CB44[];          /* 0110C6: 0x4CB44 */
extern bit b_FD16_0;
extern uint16 w_F9C4_a[2]; /* 0110C6: 0xF9C4 */
extern bit b_FD06_10;
extern const uint8  c_482DF_ad;         /* 0110C6: 0x482DF */
extern const uint8  c_483C9_a[2];       /* 0110C6: 0x483C9 */
extern const uint8  c_483FD_a[2];       /* 0110C6: 0x483FD */
extern const uint16 c_48782_a[2];       /* 0110C6: 0x48782 */
#define OPST_C483CA c_483C9_a[1]
#define OPST_C483FE c_483FD_a[1]
#define c_48730_ad  c_48782_a[1]
#if SW_GEN < 0x0110AD
extern uint16 w_FA28, w_FA2A;
extern uint16 w_FA44;
extern bit b_FD06_11;
#endif
#endif
extern bit b_FD02_14, b_FD04_0;
extern bit b_FD06_8, b_FD06_9, b_FD06_10, b_FD06_14, b_FD06_15;
extern bit b_FD08_0, b_FD08_6, b_FD08_8;
extern bit b_FD0A_0, b_FD0A_1, b_FD0A_2, b_FD0A_4, b_FD0A_5, b_FD0A_6, b_FD0A_9, b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD0C_4;
extern bit b_FD0E_12, b_FD0E_13, b_FD0E_15;
extern bit b_FD10_0, b_FD10_1, b_FD10_2;
extern bit b_FD12_10, b_FD12_11, b_FD12_12;
extern bit b_FD24_6, b_FD2C_0;
extern bit b_FD3C_1, b_FD3C_2, b_FD3C_3, b_FD3C_4, b_FD3C_5;
extern bit b_FD40_3, b_FD40_5, b_FD40_6, b_FD40_9, b_FD40_11, b_FD40_12;
extern bit b_FD42_0, b_FD42_8, b_FD42_12, b_FD42_13, b_FD42_14;
extern bit b_FD44_0, b_FD44_1, b_FD44_2, b_FD44_3, b_FD44_4, b_FD44_5, b_FD44_6;
extern bit b_FD44_8, b_FD44_9, b_FD44_10, b_FD44_12, b_FD44_13, b_FD44_14;
extern bit b_FD46_3, b_FD46_4, b_FD46_14;
extern bit b_FD4A_0, b_FD4A_1, b_FD4A_8;
extern bit b_FD50_7, b_FD50_13;
extern bit b_FD56_0, b_FD56_2, b_FD56_3, b_FD56_4, b_FD56_5, b_FD56_6, b_FD56_7, b_FD56_9, b_FD56_11;
extern bit b_FD5A_0, b_FD5A_8, b_FD5A_10;
extern bit b_FD60_0, b_FD60_2, b_FD60_7, b_FD60_8, b_FD62_8;
extern bit b_FD76_8, b_FD78_8, b_FD7E_8, b_FD7E_12;
extern bit b_FD8A_14, b_FD8A_15, b_FD8C_0;
extern bit b_FDA2_15, b_FDA6_1, b_FDA8_1;

static inline bit opst_u8_nz(uint8 x) { return x != 0; }

#define INIT_FA78() do { \
    f_60916(c_493F4, w_FA22); \
    f_6095A(c_49402, w_FA40); \
    w_FA78 = f_60AA4(c_4B5F6); \
    f_60B40(c_49028, v_C424); \
    w_FA78 = f_601AE(w_FA78, f_60BEA(c_4CD16)); \
    if (b_FD40_5 || b_FD46_3 || b_FD46_4) { \
        f_60882(c_48CA4, v_FA63); \
        w_FA78 = f_60220(w_FA78, f_609D8(c_4B626)); \
    } \
    if (b_FD24_6 && c_487B0 < w_FA78) \
        w_FA78 = c_487B0; \
    w_FA6E = (uint16)v_C44C << 8; \
} while (0)

#define CLR_DECEL_ADAPT() do { \
    b_FD44_1 = 0; \
    b_FD44_3 = 0; \
    b_FD56_6 = 0; \
    b_FD56_3 = 0; \
    b_FD0E_15 = 0; \
    b_FD0E_13 = 0; \
    w_FA72 = 0; \
    w_FA74 = 0; \
    w_FA76 = 0; \
} while (0)

void f_23720(void) /* 0110C6: 0x23720 */
{
    uint16 thr;

    if (!b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0) {
        if (b_FD42_13)
            v_C432 = v_C18B;
        else
            v_C432 = v_C18A;
    } else {
        #if SW_GEN >= 0x0110C6
        v_C432 = c_482FD;
#else
        v_C432 = c_482DF_ad;
#endif
    }

#if SW_GEN >= 0x0110C6
    if (!b_FD06_9) {
        if (b_FD06_10) {
            if (b_FD42_8)
                v_C434 = c_482CB;
            else
                v_C434 = c_482CA;
        } else {
            if (b_FD42_8)
                v_C434 = c_482C9;
            else
                v_C434 = c_482C8;
        }
    }
#endif

    if (b_FD3C_3) {
        if (v_C42E < c_482F7) {
            _bfld(i_FD3C, 0x003F, 0x0002);
            _bfld(i_FD40, 0x0007, 0x0001);
            i_FD3E = 2;
            v_C461 = 0x80;
            b_FD56_4 = 0;
            b_FD56_0 = 0;
#if SW_GEN >= 0x0110C6
            b_FD56_11 = 0;
            b_FD06_15 = 0;
#elif SW_GEN >= 0x0110AB
            b_FD56_11 = 0;
            b_FD06_10 = 0;
#else
            b25_FD48_3 = 0;
            w25_C2AE = 0;
            w25_C2AC = 0;
#endif
#if SW_GEN >= 0x0110C6
            b_FD06_14 = 0;
            b_FD08_0 = 0;
            w_F992 = 0;
#endif
            _bfld(i_FD56, OPST_FD56_MASK, 0x0000);
            b_FD40_11 = 0;
            b_FD4A_8 = 0;
            w_CF24 = 0;
            b_FD4A_0 = 0;
            b_FD4A_1 = 0;
            w_F998 = 0;
            i_FD50 = 0;
            i_FD52 = 0;
            w_E510 = 0x8000;
            v_C1CA = 0;
            v_C1CB = 0;
            v_C1D3 = 0x10;
            b_FD0E_12 = 0;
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
            b_FDA2_15 = 1;
            if (!b_FD76_8)
                P6_FFCC_7 = 0;
            if (v_D34F <= 2)
                v_D34F = 2;
            w_F9A6 = 0;
            b_FD44_4 = 0;
            w_E08A = 0;
            b_FD44_5 = 0;
            b_FD46_3 = 0;
            v_C45A = 0x80;
            w_FA68 = 0;
            b_FD44_13 = 0;
            b_FD44_14 = 0;
            b_FD44_12 = 0;
            w_E090 = 0;
            w_F9AA = 0;
            w_FA7C = 0x8000;
#if SW_GEN < 0x0110C6
            f_60B40(c_4900D, v_C187);
            v_E273 = f_60BDE(c_4F75B);
#endif
        } else if (!b_FD5A_0 && !b_FD5A_10) {
            if (w_FA22 < w_E170) {
                _bfld(i_FD3C, 0x003F, 0x0004);
                _bfld(i_FD40, 0x0007, 0x0002);
                i_FD3E = 0x0020;
                b_FD60_7 = 1;
                w_F9A8 = 1;
#if SW_GEN >= 0x0110C6
                b_FD10_1 = 1;
#endif
            } else {
                f_60882(c_48A5D, v_C42E);
                if (b_FD5A_8 && v_C424 > OPST_C483CA && v_FA43 >= c_482A8 && f_609A4(c_4D4AD) < v_FA41) {
                    if (v_C42E >= c_482D7 || b_FD0E_15) {
                        b_FD44_3 = 1;
                        if (v_C42E >= v_C432)
                            b_FD56_6 = 1;
                        f_60B40(c_490B5, v_C42E);
                        b_FD0E_13 = opst_u8_nz(f_60BDE(c_4F7DC));
                        f_60916(c_49644, w_FA22);
                        w_FA72 = (uint16)v_C44C + ((uint16)f_609A4(c_4ED76) - 0x0080);
                        if (w_FA72 >= 0x8000)
                            w_FA72 = 0;
                        else
                            w_FA72 = w_FA72 << 8;
#if SW_GEN >= 0x0110C6
                        if (b_FD42_13)
                            w_FA74 = (uint16)f_609A4(c_4E988) << 8;
                        else
                            w_FA74 = (uint16)f_609A4(c_4E984) << 8;
#else
                        w_FA74 = (uint16)f_609A4(c_4E984) << 8;
#endif
                        w_FA76 = f_60362(w_FA74, 0x8000 - w_FA62, 0x8000 - w_FA72);
                    } else {
                        b_FD44_1 = 1;
                    }
                }
                if (!b_FD44_3) {
                    if (b_FD42_0)
                        thr = c_484B6;
                    else
                        thr = c_484B8;
                    if (v_C42E > c_482DC && v_C442 > OPST_C483FE && v_C424 > c_483CC && thr > w_E1BE) {
                        b_FD44_6 = 1;
                        f_60B40(c_4902D, v_C42E);
                        w_F9AC = f_60BDE(c_4F6BC);
                        w_F9AE = f_60BDE(c_4F6B6);
                        w_E13C = f_60BEA(c_4CDEE);
                        b_FD12_12 = 1;
                    }
                }
                _bfld(i_FD3C, 0x003F, 0x0010);
                _bfld(i_FD40, 0x0007, 0x0004);
                i_FD3E = 0x0400;
                if (!b_FD44_6) {
                    INIT_FA78();
                } else {
                    b_FD44_0 = 1;
                }
            }
            v_C461 = 0x80;
            b_FD56_4 = 0;
            b_FD56_0 = 0;
#if SW_GEN >= 0x0110C6
            b_FD56_11 = 0;
            b_FD06_15 = 0;
#elif SW_GEN >= 0x0110AB
            b_FD56_11 = 0;
            b_FD06_10 = 0;
#endif
#if SW_GEN >= 0x0110C6
            b_FD06_14 = 0;
            b_FD08_0 = 0;
            w_F992 = 0;
#endif
            w_E08C = 0xFFFF;
            b_FD44_13 = 0;
            b_FD44_14 = 0;
            if (w_E090 < c_48766)
                w_E090 = 0;
            else
                w_E090 = c_48768;
            w_F9AA = 0;
        }
    } else if (b_FD3C_4) {
        if (!b_FD5A_0 && !b_FD5A_10) {
            b_FD40_11 = b_FD40_11 | b_FD44_2;
            if (w_FA22 >= w_E170) {
                if (b_FD02_14)
                    b_FD44_6 = 0;
                if (b_FD44_0 && !b_FD44_6) {
                    b_FD44_0 = 0;
                    INIT_FA78();
                }
                if ((b_FD44_3 && v_C42E >= v_C432) ||
                    (v_C42E >= v_C434 + v_C432 &&
                     !b_FD60_2 &&
                     (v_C42E >= v_C433 || (v_C42E < v_C433 && c_4884A <= v_C42F)))) {
#if SW_GEN >= 0x0110AB
                    if (!b_FD06_9) {
#if SW_GEN >= 0x0110C6
                        if (b_FD42_8)
                            v_C434 = c_482CB;
                        else
                            v_C434 = c_482CA;
                        b_FD06_10 = 1;
#else
                        v_C434 = c_482CA;
#endif
                        w_FA24 = 0;
                    }
#else
                    v_C434 = c_482CA;
                    w_FA24 = 0;
#endif
                    b_FD56_6 = b_FD44_3;
                    b_FD56_5 = !b_FD44_6;
                    b_FD56_9 = 0;
                    if (b_FD0E_13 || (b_FD56_2 && (v_C42E < c_482FB || !b_FD60_0))) {
                        _bfld(i_FD3C, 0x003F, 0x0020);
                        _bfld(i_FD40, 0x0007, 0x0005);
                        i_FD3E = 0x0100;
                        v_C192 |= 0x3F;
                        v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
#if SW_GEN >= 0x0110AB
                        if (!b_FD06_9) {
#if SW_GEN >= 0x0110C6
                            if (b_FD42_8)
                                v_C434 = c_482C9;
                            else
                                v_C434 = c_482C8;
                            b_FD06_10 = 0;
#else
                            v_C434 = c_482C8;
#endif
                            w_FA24 = c_48836;
                        }
#else
                        v_C434 = c_482C8;
                        w_FA24 = c_48836;
#endif
#if SW_GEN >= 0x0110AB
                        b_FD0A_15 = 0;
                        b_FD0A_14 = 0;
                        b_FD0A_13 = 0;
                        b_FD0C_4 = 0;
                        b_FD0C_3 = 0;
                        b_FD0A_9 = 0;
                        b_FD0C_2 = 0;
                        b_FD0C_0 = 0;
                        b_FD0C_1 = 0;
                        w_E212 = 0;
                        w_E20A = 0;
                        w_E20E = 0;
                        w_E210 = 0;
#else
                        b25_FD48_3 = 0;
                        w25_C2AE = 0;
                        w25_C2AC = 0;
                        w25_C2B2 = c25_48654;
                        b25_FD0E_6 = 0;
                        w_E210 = 0;
                        w_E20E = 0;
                        w_E20A = 0;
#endif
                        w_E33E &= 0xFFEF;
                        w_E428 &= 0xFFEF;
                        w_F9B0 = c_4825C;
                        f_1F64E();
                        w_F9CC = c_48764;
#if SW_GEN < 0x0110C6
                        w_F9A6 = 0;
                        b_FD44_4 = 0;
                        w_E08A = 0;
                        b_FD44_5 = 0;
#endif
                        b_FD56_7 = 0;
#if SW_GEN >= 0x0110AB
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
                        i_FD4A &= 0xF5FF;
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
                        i_FD4A &= 0xEBFF;
                        if (v_DFF1 == 0x5A)
                            f_29330();
                        f_381A6();
                        f_3818C();
#endif
                    }
                } else {
                    if (b_FD56_5) {
                        b_FD56_9 = 1;
                        b_FD56_5 = 0;
                    }
                    b_FD56_2 = 0;
                    if (!b_FD44_1) {
                        CLR_DECEL_ADAPT();
                    }
                }
            } else {
                _bfld(i_FD3C, 0x003F, 0x0004);
                _bfld(i_FD40, 0x0007, 0x0002);
                i_FD3E = 0x0080;
                b_FD56_5 = 0;
                b_FD56_2 = 0;
                w_F9AC = 0;
                w_F9AE = 0;
                b_FD60_7 = 1;
                CLR_DECEL_ADAPT();
                b_FD44_6 = 0;
                w_F9A8 = 1;
                w_FA78 = 0;
                b_FD44_0 = 0;
                b_FD56_7 = 0;
                b_FD56_9 = 0;
#if SW_GEN >= 0x0110C6
                b_FD10_1 = 1;
                if (v_C424 < c_483C5)
                    w_E1D8 = c_48794;
#endif
            }
        } else {
            _bfld(i_FD3C, 0x003F, 0x0008);
            _bfld(i_FD40, 0x0007, 0x0003);
            i_FD3E = 0x0800;
            b_FD56_5 = 0;
            b_FD56_2 = 0;
            w_F9AC = 0;
            w_F9AE = 0;
            _bfld(i_FD56, OPST_FD56_MASK, 0x0000);
            CLR_DECEL_ADAPT();
            b_FD44_6 = 0;
            w_E08C = c_4875E;
            if (w_E08C == 0) {
                w_F9A6 = 0;
                b_FD44_4 = 0;
                w_E08A = 0;
                b_FD44_5 = 0;
            }
            w_FA78 = 0;
            b_FD44_0 = 0;
            b_FD56_7 = 0;
            b_FD56_9 = 0;
#if SW_GEN >= 0x0110C6
            if (v_C424 < c_483C5)
                w_E1D8 = c_48794;
#endif
        }
    } else if (b_FD3C_5) {
        if (b_FD5A_0 || b_FD5A_10) {
            _bfld(i_FD3C, 0x003F, 0x0008);
            _bfld(i_FD40, 0x0007, 0x0003);
            i_FD3E = 0x2000;
            v_C192 &= 0xC0;
            v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
            b_FD56_5 = 0;
            b_FD56_2 = 0;
            b_FD40_12 = 1;
            f_711B8();
            f_1F64E();
            f_319F6();
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
            w_E1D8 = c_48796;
#endif
            w_F9CC = 0;
            CLR_DECEL_ADAPT();
            b_FD44_6 = 0;
            w_FA78 = 0;
            b_FD44_0 = 0;
#if SW_GEN >= 0x0110AB
            f_381D8();
#endif
#if SW_GEN >= 0x0110C6
            w_E1D8 = c_48796;
#endif
        } else {
            if ((b_FD40_11 = b_FD40_11 | b_FD44_2) || b_FD60_2 || v_C42E < v_C432) {
                if (w_FA22 >= w_E170) {
                    _bfld(i_FD3C, 0x003F, 0x0010);
                    _bfld(i_FD40, 0x0007, 0x0004);
                    i_FD3E = 0x0200;
                    b_FD56_9 = 1;
                } else {
                    _bfld(i_FD3C, 0x003F, 0x0004);
                    _bfld(i_FD40, 0x0007, 0x0002);
                    i_FD3E = 0x1000;
                    b_FD60_7 = 1;
                    w_F9A8 = 1;
#if SW_GEN >= 0x0110C6
                    b_FD10_1 = 1;
#endif
                }
                v_C192 &= 0xC0;
                v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
                b_FD56_5 = 0;
                b_FD56_2 = 0;
                _bfld(i_FD56, OPST_FD56_MASK, 0x0002);
                b_FD40_12 = 1;
                f_711B8();
                f_1F64E();
                f_319F6();
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
                w_E1D8 = c_48796;
#endif
                w_F9CC = 0;
                CLR_DECEL_ADAPT();
                b_FD44_6 = 0;
                w_FA78 = 0;
                b_FD44_0 = 0;
#if SW_GEN >= 0x0110AB
                f_381D8();
#if SW_GEN >= 0x0110C6
                w_E1D8 = c_48796;
#endif
            } else if (v_DFF1 == 0x5A) {
                f_29330();
#endif
            }
        }
    } else if (b_FD3C_2) {
        if (v_C42E < c_482F7) {
            _bfld(i_FD3C, 0x003F, 0x0002);
            _bfld(i_FD40, 0x0007, 0x0001);
            i_FD3E = 8;
#if SW_GEN < 0x0110AB
            b25_FD48_3 = 0;
            w25_C2AE = 0;
            w25_C2AC = 0;
#endif
            _bfld(i_FD56, OPST_FD56_MASK, 0x0000);
            b_FD40_11 = 0;
            b_FD4A_8 = 0;
            w_CF24 = 0;
            b_FD4A_0 = 0;
            b_FD4A_1 = 0;
            f_2BA0A();
            b_FD60_8 = 0;
            b_FD12_10 = 0;
            b_FD12_11 = 0;
            w_F998 = 0;
            i_FD50 = 0;
            i_FD52 = 0;
            w_E510 = 0x8000;
            v_C1CA = 0;
            v_C1CB = 0;
            v_C1D3 = 0x10;
            b_FD0E_12 = 0;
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
            b_FDA2_15 = 1;
            if (!b_FD76_8)
                P6_FFCC_7 = 0;
            if (v_D34F <= 2)
                v_D34F = 2;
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
#if SW_GEN < 0x0110C6
            f_60B40(c_4900D, v_C187);
            v_E273 = f_60BDE(c_4F75B);
#endif
#if SW_GEN >= 0x0110AB
            v_E083 = f_2642C(v_E083, c_48237);
            v_E085 = (uint8)(f_60494((sint8)(v_E085 - 0x80), c_48228) + 0x80);
            b_FD10_0 = 1;
#endif
        } else if (b_FD5A_0 || b_FD5A_10) {
            _bfld(i_FD3C, 0x003F, 0x0008);
            _bfld(i_FD40, 0x0007, 0x0003);
            i_FD3E = 0x0010;
            _bfld(i_FD56, OPST_FD56_MASK, 0x0000);
            f_2BA0A();
            b_FD60_8 = 0;
            b_FD12_10 = 0;
            b_FD12_11 = 0;
            w_E08C = c_4875E;
            if (w_E08C == 0) {
                w_F9A6 = 0;
                b_FD44_4 = 0;
                w_E08A = 0;
                b_FD44_5 = 0;
            }
            b_FD44_9 = 0;
            b_FD44_10 = 0;
            b_FD44_8 = 0;
            w_FA7A = 0x8000;
            w_F9A8 = 0;
            if (c_48766 < c_48768 && w_E090 < c_48768)
                w_F9AA = 1;
            b_FD2C_0 = 0;
#if SW_GEN >= 0x0110C6
            v_E53C = 0;
            w_FBE6 = 0;
            w_FBE4 = 0;
#endif
#if SW_GEN >= 0x0110AB
            v_E083 = f_2642C(v_E083, c_48237);
            v_E085 = (uint8)(f_60494((sint8)(v_E085 - 0x80), c_48228) + 0x80);
            b_FD10_0 = 1;
#endif
#if SW_GEN >= 0x0110C6
            b_FD10_1 = 1;
#endif
        } else if (w_FA22 >= w_E170) {
            _bfld(i_FD3C, 0x003F, 0x0010);
            _bfld(i_FD40, 0x0007, 0x0004);
            i_FD3E = 0x0040;
            _bfld(i_FD56, OPST_FD56_MASK, 0x0000);
            f_2BA0A();
            b_FD60_8 = 0;
            b_FD12_10 = 0;
            b_FD12_11 = 0;
            b_FD44_9 = 0;
            b_FD44_10 = 0;
            b_FD44_8 = 0;
            w_FA7A = 0x8000;
            w_F9A8 = 0;
            b_FD2C_0 = 0;
#if SW_GEN >= 0x0110C6
            v_E53C = 0;
            w_FBE6 = 0;
            w_FBE4 = 0;
#endif
            INIT_FA78();
            b_FD56_7 = 1;
#if SW_GEN >= 0x0110AB
            v_E083 = f_2642C(v_E083, c_48237);
            v_E085 = (uint8)(f_60494((sint8)(v_E085 - 0x80), c_48228) + 0x80);
            b_FD10_0 = 1;
#endif
        } else if (b_FD40_12) {
            b_FD40_11 = b_FD40_11 | b_FD44_2;
        }
    } else if (b_FD3C_1) {
        if (v_C42E >= v_C189) {
            if (b_FD5A_0 || b_FD5A_10) {
                _bfld(i_FD3C, 0x003F, 0x0008);
                _bfld(i_FD40, 0x0007, 0x0003);
                i_FD3E = 1;
                f_2BA96();
                w_E08C = c_4875E;
            if (w_E08C == 0) {
                    w_F9A6 = 0;
                    b_FD44_4 = 0;
                    w_E08A = 0;
                    b_FD44_5 = 0;
                }
                if (w_E08A != 0) {
                    b_FD46_3 = 1;
                    b_FD44_4 = 1;
                    if (b_FD42_8) {
                        w_FA68 = 0;
                    } else {
                        b_FD44_5 = 1;
#if SW_GEN >= 0x0110C6
                        w_FA6C = 0xFFFF;
                        w_FA68 = w_FA6A;
#endif
                    }
                }
#if SW_GEN >= 0x0110C6
                b_FD10_2 = 0;
#endif
                b_FD2C_0 = 0;
#if SW_GEN >= 0x0110C6
                v_E53C = 0;
                w_FBE6 = 0;
                w_FBE4 = 0;
#endif
            } else {
                _bfld(i_FD3C, 0x003F, 0x0004);
                _bfld(i_FD40, 0x0007, 0x0002);
                i_FD3E = 4;
                b_FD60_8 = 1;
                b_FD62_8 = 0;
                b_FD60_7 = 1;
                if (w_E08A != 0) {
                    b_FD46_3 = 1;
                    b_FD44_4 = 1;
                    if (b_FD42_8) {
                        w_FA68 = 0;
                    } else {
                        b_FD44_5 = 1;
#if SW_GEN >= 0x0110C6
                        w_FA6C = 0xFFFF;
                        w_FA68 = w_FA6A;
#endif
                    }
                }
#if SW_GEN >= 0x0110C6
                b_FD10_2 = 0;
#endif
                w_E08E = 0;
                w_F9A8 = 1;
            }
            b_FD40_3 = 1;
            f_71164();
            b_FD08_6 = 0;
            w_F9E4 = c_48348;
            w_CF26 = 0;
            w_F9A0 = c_48780;
#if SW_GEN < 0x0110AD
            w_FA2A = w_FA44;
            w_FA28 = w_FA44;
            b_FD06_11 = 0;
#endif
            if (b_FD04_0)
                w_F9D4 = c_4877E;
            w_F970 = 0;
            b_FD08_8 = 0;
            v_C1A9 = c_48363;
            #if SW_GEN >= 0x0110C6
            w_F998 = c_48784;
#else
            w_F998 = c_48730_ad;
#endif
            b_FD50_13 = 1;
            b_FD50_7 = 1;
            _bfld(i_FD50, 0x007F, 0x0001);
            _bfld(i_FD50, 0x0F00, 0x0100);
            w_E252 = 0;
            w_E226 = 0;
            w_E514 = 0x8000;
            v_C1CA = 0;
            v_C1CB = 0;
            v_E40C = v_E40B;
            v_E4F6 = v_E4F5;
#if SW_GEN >= 0x0110AB
            w_E412 = 0;
            w_E4FA = 0;
            w_E412 = 0;
            w_E4FA = 0;
#else
            v25_E275 = 0;
            v25_E276 = 0;
            v25_E347 = 0;
            v25_E348 = 0;
#endif
            v_C1D0 = 0;
            v_C1D3 = 0x10;
            b_FD0E_12 = 0;
            f_60B40(c_48F86, v_C426);
                        #if SW_GEN >= 0x0110C6
            w_F9C6 = f_60BDE(c_4F7D2);
#elif SW_GEN >= 0x0110AB
            w_F9C4_a[1] = f_60BDE(c_4F7D2);
#else
            w25_E422 = f_60BDE(c_4F7D2);
#endif
#if SW_GEN >= 0x0110C6
            f_60882(c_48C08, v_C187);
            v_D1AB = f_609A4(c_4D60E) - 0x80;
            v_D319 = f_609A4(c_4D606) - 0x80;
            v_C314 = f_609A4(c_4D5FE) - 0x80;
            w_F9C8 = c_48772;
#elif SW_GEN >= 0x0110AB
            f_60B40(c_48F91, v_C187);
            w_F9CA = f_60BEA(c_4CB44);
            b_FD16_0 = 1;
            w_F9C8 = c_48772;
#else
            w_F9C8 = c_48772;
#endif
            b_FD42_14 = 1;
            w_F99C = c_48284;
            if (w_F9F8 < c_48748)
                w_F9F8 = c_48748;
#if SW_GEN >= 0x0110AB
            b_FD7E_12 = 1;
#endif
            if (w_F986 < c_487FC) {
                w_F986 = c_487FC;
                b_FD7E_8 = 1;
            }
            f_3D114();
            f_318D6();
            f_3B6DC();
            w_FA54 = c_4868C;
            b_FD06_8 = 1;
        } else {
            f_36AA6();
        }
    }

    b_FD24_6 = b_FD5A_10;
}
