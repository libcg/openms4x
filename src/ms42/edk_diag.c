/*
 * edk_diag.c - MS42 electronic throttle (EDK) sensor and plausibility diagnostics (f_395D6)
 */
#include "ms42.h"


#if SW_GEN < 0x0110AB
extern const uint8 c25_4819A, c25_481A9, c25_483B7[];
extern uint16 w25_F93E;
extern uint8 v25_CA33;
#define c_48190 c25_4819A
#define c_4819E c25_481A9
#define c_48401 c25_483B7
#define w_E0F2  w25_F93E
#endif
extern const uint8  c_4817C, c_48190, c_4819E, c_4819F, c_481AF, c_481B1, c_481B3, c_481B4;
extern const uint8  c_481B5, c_481BC, c_481BD, c_481BE, c_481C7;
extern const uint8  c_481E3, c_481E4, c_481F6, c_481F8, c_481FA, c_481FB, c_481FC;
extern const uint8  c_48202[], c_48206, c_4820F;
extern const uint8  c_4834C, c_4834D, c_48350, c_4835F, c_483E0, c_48401[], c_4840A;
extern const uint16 c_48472, c_4847A, c_48484, c_48488;
extern volatile const uint16 c_486B8, c_486BA;
extern const uint16 c_486C2, c_486C6, c_486CC, c_48710, c_48714, c_487E8;
extern const uint8  c_488DC[], c_489F0[], c_489F5[], c_48C90[], c_48C97[];
extern const uint16 c_49102[], c_4910C[], c_49182[], c_491C0[], c_491CE[], c_492A4[];
extern const uint16 c_499D2[], c_499DA[], c_49B2E[], c_49B36[], c_49C9A[];
extern const uint16 c_4AD10[], c_4AD1C[], c_4BDF2[];

extern const uint8  c_527A8[], c_527B8[], c_527C8[], c_527D8[], c_527E8[], c_527F8[];
extern const uint8  c_52808[], c_52818[], c_52828[], c_52838[], c_52848[], c_52858[];
extern const uint8  c_52898[], c_528A8[];

extern const uint8  c_4CF12[], c_4D241[], c_4D395[], c_4D399[], c_4DEA7[];

extern uint8  v_C2E0, v_C2E4, v_C2E6, v_C2E7, v_C2E8, v_C2ED, v_C2EE;
extern sint8  v_C2EF;
extern uint8  v_C2F1, v_C2F2, v_C2F3, v_C2F4, v_C2FB, v_C2FC, v_C301;
extern uint8  v_C422, v_C42E, v_C60B, v_C62E;
extern uint8  v_CABE[], v_CAC8, v_CACA[], v_CAD4, v_CAD6[], v_CAE0, v_CAE2[], v_CAEC;
extern uint8  v_CAEE[], v_CAF8, v_CAFA[], v_CB04, v_CB06[], v_CB10, v_CB12[], v_CB13, v_CB1C;
extern uint8  v_CB1E[], v_CB1F, v_CB28, v_CB2A[], v_CB34, v_CB36[], v_CB40, v_CB42[], v_CB4C;
extern uint8  v_CB72[], v_CB7C, v_CB7E[], v_CB88;
extern uint8  v_CE3F;
extern uint16 w_CE7A, w_CE7C, w_CE82;
extern uint16 *p_CE7E, *p_CE80;
extern uint16 w_CFEE, w_CFF0;
extern uint16 w_D33E;
extern uint16 w_E0AA, w_E0B8, w_E0BA, w_E0BC, w_E0BE;
extern uint16 w_E0D4, w_E0D6, w_E0DE, w_E0E0, w_E0E6, w_E0E8;
extern uint16 w_E0F2, w_E0F4, w_E0F8;
extern volatile uint16 w_E0FE;
extern sint16 w_E0FA, w_E0FC;
extern uint8  v_E101;
extern uint16 w_E102, w_E10E, w_E1DA;
extern sint16 w_E204;
extern uint16 w_FA3A, w_FA48, w_FAB2, w_FAB6, w_FAB8, w_FABC, w_FB1A, w_FB1E;
struct fad8_bf { uint16 lo:11, b11:1, hi:4; };
struct fad8_rec { struct fad8_bf w; };
extern struct fad8_rec w_FAD8;
extern uint16 w_FCB6, w_FCB8;

extern uint16 w_FD36;
extern bit b_FD36_0, b_FD36_1, b_FD36_2, b_FD36_3, b_FD36_4, b_FD36_5, b_FD36_6, b_FD36_7;
extern bit b_FD36_8, b_FD36_9, b_FD36_10, b_FD36_12, b_FD36_13, b_FD36_14;
extern uint16 w_FD5C;
extern bit b_FD06_12, b_FD08_8, b_FD10_13;
extern bit b_FD12_3, b_FD12_4, b_FD12_5, b_FD12_6, b_FD12_15;
extern bit b_FD26_0, b_FD3C_0, b_FD3C_1;
extern bit b_FD5C_0, b_FD5C_1, b_FD5C_2, b_FD5C_3, b_FD5C_5, b_FD5C_6, b_FD5C_7;
extern bit b_FD5C_8, b_FD5C_9, b_FD5C_10, b_FD5C_11, b_FD5C_12, b_FD5C_13, b_FD5C_14;
extern bit b_FD5E_6, b_FD5E_8, b_FD5E_11, b_FD5E_12, b_FD5E_13, b_FD5E_14;
extern bit b_FD72_6, b_FD72_14;
extern bit b_FD82_6, b_FD8A_14, b_FD8A_15, b_FD8C_0, b_FD8C_10;
extern bit b_FD90_1, b_FD90_2, b_FD90_3, b_FD90_4, b_FD90_5, b_FD90_6, b_FD90_7;
extern bit b_FD90_8, b_FD90_9, b_FD90_10, b_FD90_11, b_FD90_12;
extern bit b_FD92_0, b_FD92_1, b_FD92_2, b_FD92_3, b_FD92_4, b_FD92_5;

extern void   f_24548(void *a, const void *b, uint8 c, uint8 d);
extern void   f_24722(void *a, const void *b);
extern void   f_343C8(void);
#if SW_GEN >= 0x0110C6
extern void   f_3771A(void);
#else
extern void   f_3771A(uint16 a);
#endif
extern void   f_3AC02(void);
extern uint16 f_60000(sint16 a);
extern sint8  f_60136(uint8 a, sint8 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601E8(sint16 a, sint16 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern sint8  f_6020E(sint8 a, uint8 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern sint16 f_604FE(sint16 a, uint16 b);
extern uint16 f_60578(uint16 a, uint16 b);
extern sint16 f_60672(sint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern void   f_608CA(const uint8 *tbl, uint8 x);
extern void   f_60916(const uint16 *tbl, uint16 x);
extern void   f_6095A(const uint16 *tbl, uint16 x);
extern uint8  f_609A4(const uint8 *tbl);
extern uint16 f_609D8(const uint16 *tbl);
extern uint8  f_60A0C(const uint8 *tbl);

#if SW_GEN >= 0x0110C6
#define EDK_CFEE_EFFF_W w_CFEE
#define EDK_CFEE_EFFF_M 0xEFFF
#define EDK_CFEE_F7FF_W w_CFEE
#define EDK_CFEE_F7FF_M 0xF7FF
#define EDK_CFEE_FBFF_W w_CFEE
#define EDK_CFEE_FBFF_M 0xFBFF
#define EDK_CFEE_FDFF_W w_CFEE
#define EDK_CFEE_FDFF_M 0xFDFF
#define EDK_CFEE_FEFF_W w_CFEE
#define EDK_CFEE_FEFF_M 0xFEFF
#define EDK_CFEE_FF7F_W w_CFEE
#define EDK_CFEE_FF7F_M 0xFF7F
#define EDK_CFEE_FFBF_W w_CFEE
#define EDK_CFEE_FFBF_M 0xFFBF
#define EDK_CFEE_FFDF_W w_CFEE
#define EDK_CFEE_FFDF_M 0xFFDF
#define EDK_CFEE_FFEF_W w_CFEE
#define EDK_CFEE_FFEF_M 0xFFEF
#define EDK_CFEE_FFF7_W w_CFEE
#define EDK_CFEE_FFF7_M 0xFFF7
#define EDK_CFEE_FFFB_W w_CFEE
#define EDK_CFEE_FFFB_M 0xFFFB
#define EDK_CFEE_FFFD_W w_CFEE
#define EDK_CFEE_FFFD_M 0xFFFD
#define EDK_CFF0_FFFE_W w_CFF0
#define EDK_CFF0_FFFE_M 0xFFFE
#define EDK_CFF0_FFFD_W w_CFF0
#define EDK_CFF0_FFFD_M 0xFFFD
#else
#define EDK_CFEE_EFFF_W w_CFEE
#define EDK_CFEE_EFFF_M 0xF7FF
#define EDK_CFEE_F7FF_W w_CFEE
#define EDK_CFEE_F7FF_M 0xFBFF
#define EDK_CFEE_FBFF_W w_CFEE
#define EDK_CFEE_FBFF_M 0xFDFF
#define EDK_CFEE_FDFF_W w_CFEE
#define EDK_CFEE_FDFF_M 0xFEFF
#define EDK_CFEE_FEFF_W w_CFEE
#define EDK_CFEE_FEFF_M 0xFF7F
#define EDK_CFEE_FF7F_W w_CFEE
#define EDK_CFEE_FF7F_M 0xFFBF
#define EDK_CFEE_FFBF_W w_CFEE
#define EDK_CFEE_FFBF_M 0xFFDF
#define EDK_CFEE_FFDF_W w_CFEE
#define EDK_CFEE_FFDF_M 0xFFEF
#define EDK_CFEE_FFEF_W w_CFEE
#define EDK_CFEE_FFEF_M 0xFFF7
#define EDK_CFEE_FFF7_W w_CFEE
#define EDK_CFEE_FFF7_M 0xFFFB
#define EDK_CFEE_FFFB_W w_CFEE
#define EDK_CFEE_FFFB_M 0xFFFD
#define EDK_CFEE_FFFD_W w_CFEE
#define EDK_CFEE_FFFD_M 0xFFFE
#define EDK_CFF0_FFFE_W w_CFEE
#define EDK_CFF0_FFFE_M 0xBFFF
#define EDK_CFF0_FFFD_W w_CFEE
#define EDK_CFF0_FFFD_M 0x7FFF
#endif

#define FAULT4(rec, cfg, c1, c2, flg, st, w, msk) { \
    f_24548(rec, cfg, c1, c2); \
    flg = b_FD82_6; \
    if (st & 0x20) \
        w &= msk; \
}

#define FAULT2(rec, cfg, flg, st, w, msk) { \
    f_24722(rec, cfg); \
    flg = b_FD82_6; \
    if (st & 0x20) \
        w &= msk; \
}

void f_395D6(void) /* 0110C6: 0x395D6 */
{
    register sint16 r9;
    register uint16 r8;

    if (v_C60B == 0) {
        b_FD12_6 = 0;
        b_FD5C_8 = 0;
        b_FD5C_9 = 0;
        b_FD5C_10 = 0;
        b_FD5C_11 = 0;
        b_FD5C_12 = 1;
    } else {
        if (b_FD12_6) {
            r8 = w_FCB6 & 0x03FF;
            if (r8 > 0x02FF)
                w_CE7A = 0xFF80;
            else
                w_CE7A = r8 << 7;
            if (f_60204(0x00C4, r8) > c_48401[1]) {
                v_C62E = 8;
                b_FD5C_12 = 1;
            } else {
                b_FD5C_12 = 0;
            }
            FAULT4(v_CAFA, c_527F8, c_4819E, c_481E3, b_FD90_6, v_CB04, EDK_CFEE_FFBF_W, EDK_CFEE_FFBF_M);

            r8 = w_FCB8 & 0x03FF;
            if (r8 > 0x02FF)
                w_CE7C = 0xFF80;
            else
                w_CE7C = r8 << 7;
            if (f_60204(0x00C4, r8) > c_48401[1]) {
                v_C62E = 8;
                b_FD5C_13 = 1;
            } else {
                b_FD5C_13 = 0;
            }
            FAULT4(v_CB06, c_52808, c_4819F, c_481E4, b_FD90_7, v_CB10, EDK_CFEE_FF7F_W, EDK_CFEE_FF7F_M);
            b_FD12_6 = 0;
        }

        if (b_FD5C_8) {
            if ((uint8)(c_48710 >> 8) > v_C2F1)
                v_C62E = 2;
            else
                v_C62E = 1;
        }
        FAULT4(v_CABE, c_527A8, c_481BD, c_48202[3], b_FD90_1, v_CAC8, EDK_CFEE_FFFD_W, EDK_CFEE_FFFD_M);

        if (b_FD5C_9) {
            if ((uint8)(c_48714 >> 8) > v_C2F2)
                v_C62E = 2;
            else
                v_C62E = 1;
        }
        FAULT4(v_CACA, c_527B8, c_481BE, c_48206, b_FD90_2, v_CAD4, EDK_CFEE_FFFB_W, EDK_CFEE_FFFB_M);

        if (!(w_FD5C & 0x3300) && !(w_E102 & 0x00C3)) {
            if (f_60204(w_E0BC, w_E0BE) > c_4847A)
                v_C62E = 8;
            FAULT4(v_CB12, c_52818, c_481BC, c_48202[2], b_FD90_8, v_CB1C, EDK_CFEE_FEFF_W, EDK_CFEE_FEFF_M);
        }

        if (b_FD5C_10) {
            if ((uint8)(c_48484 >> 8) > v_C2F3)
                v_C62E = 2;
            else
                v_C62E = 1;
        }
        FAULT4(v_CAD6, c_527C8, c_481B4, c_481FB, b_FD90_3, v_CAE0, EDK_CFEE_FFF7_W, EDK_CFEE_FFF7_M);

        if (b_FD5C_11) {
            if ((uint8)(c_48488 >> 8) > v_C2F4)
                v_C62E = 2;
            else
                v_C62E = 1;
        }
        FAULT4(v_CAE2, c_527D8, c_481B5, c_481FC, b_FD90_4, v_CAEC, EDK_CFEE_FFEF_W, EDK_CFEE_FFEF_M);

        if (!(w_FD5C & 0x3C00) && !(w_E102 & 0x00D8)) {
            if (f_60204(w_E0DE, w_E0E0) > c_4847A)
                v_C62E = 8;
            FAULT4(v_CB1E, c_52828, c_481B1, c_481F8, b_FD90_9, v_CB28, EDK_CFEE_FDFF_W, EDK_CFEE_FDFF_M);
        }

        if (w_E0B8 > c_486C6 && w_E0BA > c_486C6 &&
            w_E0E6 < c_486C2 && w_E0E8 < c_486C2 &&
            w_E0F4 == 0 && v_C60B == 4 && !b_FD90_10) {
            w_E0FE = f_6075C(w_E0FE, f_6034A((w_E0E6 >> 2) + (w_E0E8 >> 2), w_E0AA), c_486CC);
            if (f_60204(0x8000, w_E0FE) > c_48472) {
                if (w_E0FE > 0x8000)
                    w_E0FE = c_48472 + 0x8000;
                else
                    w_E0FE = 0x8000 - c_48472;
                v_C62E = 8;
            }
            FAULT2(v_CB42, c_52858, b_FD90_12, v_CB4C, EDK_CFEE_EFFF_W, EDK_CFEE_EFFF_M);
        }

        w_FD36 = 0;
        b_FD36_0 = b_FD90_1;
        b_FD36_1 = b_FD90_2;
        b_FD36_2 = b_FD90_8;
        b_FD36_3 = b_FD90_3;
        b_FD36_4 = b_FD90_4;
        b_FD36_5 = b_FD90_9;
        b_FD36_6 = b_FD90_6;
        b_FD36_7 = b_FD90_7;
        b_FD36_8 = b_FD90_12;
        b_FD36_9 = b_FD92_0;
        b_FD36_10 = b_FD92_1;
        b_FD36_12 = b_FD92_5;
        b_FD36_13 = b_FD92_3;
        b_FD36_14 = b_FD92_4;
        w_E102 |= w_FD36;

        b_FD5C_2 = 0;
        b_FD5C_3 = 0;
        if (w_E102 & 0x62C7) {
            b_FD5C_0 = 1;
            if (!(w_E102 & 0x2245))
                p_CE80 = &w_E0B8;
            else if (!(w_E102 & 0x4286))
                p_CE80 = &w_E0BA;
            else {
                b_FD5C_2 = 1;
                p_CE80 = &w_FAB6;
            }
        } else {
            b_FD5C_0 = 0;
        }

        if (w_E102 & 0x04F8) {
            b_FD5C_1 = 1;
            if (!(w_E102 & 0x0468))
                p_CE7E = &w_E0E6;
            else if (!(w_E102 & 0x04B0))
                p_CE7E = &w_E0E8;
            else {
                b_FD5C_3 = 1;
                if (b_FD5C_2) {
                    if (!b_FD06_12) {
                        r8 = f_60220(w_FA48, f_60578(w_FA3A, w_E10E));
                        f_60882(c_488DC, v_C42E);
                        f_6095A(c_4910C, r8);
                        w_CE82 = (uint16)f_60A0C(c_4CF12) << 8;
                    } else {
                        w_CE82 = (uint16)(uint8)(sint8)c_48190 << 8;
                    }
                    p_CE7E = &w_CE82;
                    p_CE80 = &w_CE82;
                } else {
                    p_CE7E = &w_FAB2;
                }
            }
        } else {
            b_FD5C_1 = 0;
        }

        b_FD5C_8 = 0;
        b_FD5C_9 = 0;
        b_FD5C_10 = 0;
        b_FD5C_11 = 0;
    }

    if (b_FD5C_7) {
        if (v_C2FB < 0xFF)
            v_C2FB++;
        if (v_C60B != 0)
#if SW_GEN >= 0x0110C6
            f_3771A();
#else
            f_3771A(0x0072);
#endif
        if (v_C2FB < 0x28) {
            if (b_FD90_1 || b_FD90_2 || b_FD90_6 || b_FD90_7) {
                FAULT2(v_CB72, c_52898, b_FD92_0, v_CB7C, EDK_CFF0_FFFE_W, EDK_CFF0_FFFE_M);
                v_CB13 = 1;
                FAULT4(v_CB12, c_52818, c_481BC, c_48202[2], b_FD90_8, v_CB1C, EDK_CFEE_FEFF_W, EDK_CFEE_FEFF_M);
                w_E102 &= 0xFDFB;
                b_FD5E_13 = 0;
            }
            if (b_FD90_3 || b_FD90_4 || b_FD90_6 || b_FD90_7) {
                FAULT2(v_CB7E, c_528A8, b_FD92_1, v_CB88, EDK_CFF0_FFFD_W, EDK_CFF0_FFFD_M);
                v_CB1F = 1;
                FAULT4(v_CB1E, c_52828, c_481B1, c_481F8, b_FD90_9, v_CB28, EDK_CFEE_FDFF_W, EDK_CFEE_FDFF_M);
                w_E102 &= 0xFBDF;
                b_FD5E_13 = 0;
            }
        }
    }

    f_60882(c_48C90, v_C422);
    f_608CA(c_48C97, v_E101);
    w_E0F8 = (uint16)f_60A0C(c_4DEA7) << 8;

    if (w_FAB6 > w_E0AA) {
        b_FD10_13 = 1;
        w_E0F2 = w_FAB6 - w_E0AA;
    } else {
        b_FD10_13 = 0;
        w_E0F2 = w_E0AA - w_FAB6;
    }

    if (v_C60B == 5) {
        if ((&w_FAD8)->w.b11) {
            v_C2E0 = f_6019E(v_C2E0, c_481AF);
            if (v_C2E0 < c_481F6)
                goto skip_39C3A;
        } else {
            if (v_C2E0 != 0)
                v_C2E0--;
            goto skip_39C3A;
        }
        v_C62E = 2;
        FAULT2(v_CAEE, c_527E8, b_FD90_5, v_CAF8, EDK_CFEE_FFDF_W, EDK_CFEE_FFDF_M);
        v_C2E0 = 0;
    }
skip_39C3A:;

    if (v_C60B == 5) {
        if (v_C301 > c_4817C) {
            v_C62E = 2;
            FAULT2(v_CB36, c_52848, b_FD90_11, v_CB40, EDK_CFEE_F7FF_W, EDK_CFEE_F7FF_M);
            v_C301 = 0;
        } else if (b_FD26_0 && v_E101 >= c_483E0) {
            f_60916(c_49102, w_E0AA);
            if ((b_FD10_13 && f_609D8(c_499D2) < w_E0F2) ||
                (!b_FD10_13 && f_609D8(c_499DA) < w_E0F2)) {
                f_60882(c_489F0, v_E101);
                r9 = (sint16)f_609D8(c_4BDF2);
                r8 = f_609A4(c_4D395);
                if (!b_FD10_13)
                    r9 = -r9;
                f_60916(c_491C0, w_FA48);
                f_6095A(c_491CE, w_FAB6);
                r9 = f_601E8(
                    f_60672(r9, (uint16)f_60A0C(c_4D241) << 8),
                    f_604FE((sint16)f_60A0C(c_4D399) - 0x0080, r8)
                );
                w_E0FC = r9;
                if ((b_FD10_13 && r9 > w_E0FA) || (!b_FD10_13 && r9 < w_E0FA)) {
                    if (!b_FD12_5) {
                        b_FD12_5 = 1;
                        v_C2E6 = 0;
                    }
                } else if (b_FD12_5) {
                    b_FD12_5 = 0;
                    v_C2E6 = 0;
                }
                if (v_C2E6 >= c_4834C) {
                    if (b_FD12_5) {
                        v_C2E7 += c_481C7;
                        if (v_C2E7 < c_481C7)
                            v_C2E7 = 0xFF;
                        if (v_C2E7 >= c_4820F) {
                            v_C62E = 1;
                            FAULT2(v_CB36, c_52848, b_FD90_11, v_CB40, EDK_CFEE_F7FF_W, EDK_CFEE_F7FF_M);
                        }
                    } else if (v_C2E7 != 0) {
                        v_C2E7--;
                    }
                    v_C2E6 = 0;
                } else {
                    v_C2E6++;
                }
            } else {
                v_C2E6 = 0;
            }
        } else {
            v_C2E6 = 0;
        }
    } else {
        v_C2E6 = 0;
    }

    if (b_FD90_10) {
        if (b_FD5C_3) {
            f_3AC02();
        } else {
            f_60882(c_489F5, v_C422);
#if SW_GEN >= 0x0110C6
            if (f_60204(w_E0D6, w_FAB6) >= f_609D8(c_49C9A) &&
                f_601AE(w_FAB8, c_486B8) > w_FAB6) {
#else
            if (f_60204(w_E0D6, w_FAB6) >= f_609D8(c_49C9A)) {
#endif
                FAULT2(v_CB2A, c_52838, b_FD90_10, v_CB34, EDK_CFEE_FBFF_W, EDK_CFEE_FBFF_M);
            }
        }
        if (!b_FD90_10) {
            b_FD5C_5 = 1;
            w_E0D4 = w_FAB6;
            v_C2E4 = 0;
            v_C2ED = 0;
            v_C2E8 = 0;
            v_C2EE = 0;
            v_C2EF = 0;
        }
    } else {
        if (b_FD5C_3) {
            f_3AC02();
        } else {
            if (v_C60B == 5 &&
                w_FABC > w_E0F8 &&
                f_60204(w_E0D4, w_FAB6) < (sint16)c_486BA &&
                f_60204(w_FAB6, w_FAB8) > (sint16)c_486B8 &&
                !b_FD5C_14 &&
                ((b_FD5C_6 && w_FAB8 > w_FAB6) || (!b_FD5C_6 && w_FAB8 < w_FAB6))
#if SW_GEN >= 0x0110C6
                && (v_C422 >= c_4840A || !b_FD3C_0)
                && (v_C422 >= c_4840A || !b_FD3C_1)
#endif
            ) {
                if (v_C2E4 >= c_4835F) {
                    v_C62E = 1;
                    FAULT2(v_CB2A, c_52838, b_FD90_10, v_CB34, EDK_CFEE_FBFF_W, EDK_CFEE_FBFF_M);
                } else {
                    v_C2E4++;
                }
            } else {
                v_C2E4 = 0;
                w_E0D4 = w_FAB6;
            }
            b_FD5C_14 = 0;

            if (w_FABC == 0) {
                if (v_C2E8 != 0xFF)
                    v_C2E8++;
#if SW_GEN >= 0x0110AB
                if (v_C2E8 >= c_48350 && !b_FD5C_2) {
#else
                if (v_C2E8 >= c_48350 && !b_FD5C_2 && w_E0AA < c_486C2) {
#endif
                    f_60916(c_492A4, w_E0AA);
                    if ((b_FD10_13 && f_609D8(c_4AD10) < w_E0F2) ||
                        (!b_FD10_13 && f_609D8(c_4AD1C) < w_E0F2)) {
                        v_C2ED += c_481B3;
                        if (v_C2ED < c_481B3)
                            v_C2ED = 0xFF;
                        if (v_C2ED >= c_481FA) {
                            v_C62E = 2;
                            FAULT2(v_CB2A, c_52838, b_FD90_10, v_CB34, EDK_CFEE_FBFF_W, EDK_CFEE_FBFF_M);
                        }
                    } else if (v_C2ED != 0) {
                        v_C2ED--;
                    }
                }
            } else {
                v_C2E8 = 0;
            }

            if (b_FD5C_7 && b_FD12_15 && v_C2FB >= c_48350 &&
                f_60000(w_E204) < c_487E8 &&
                !b_FD3C_0 && !b_FD3C_1 && b_FD08_8) {
                if (b_FD12_3) {
                    v_C2EE = f_60188(v_C2EE, v_C2EF);
                    v_C2EF = 0;
                    if (v_C2EE >= c_481FA) {
                        v_C62E = 4;
                        FAULT2(v_CB2A, c_52838, b_FD90_10, v_CB34, EDK_CFEE_FBFF_W, EDK_CFEE_FBFF_M);
                        v_C2EE = c_481FA;
                    }
                }
                r8 = f_6034A(w_FB1E, w_FB1A << 6);
                f_60916(c_49182, w_FAB6);
                if (r8 < f_609D8(c_49B2E) || r8 > f_609D8(c_49B36))
                    v_C2EF = f_60136(c_481B3, v_C2EF);
                else
                    v_C2EF = f_6020E(v_C2EF, 1);
            } else {
                v_C2EF = 0;
            }
            b_FD12_3 = 0;
        }
        if (b_FD90_10) {
            v_C2FC = 0;
            w_E0D6 = w_FAB6;
            v_C2EE = c_481FA;
            v_C2EF = 0;
            b_FD12_4 = 1;
        }
    }

    if (v_CE3F == 6 || b_FD5C_0 || b_FD5C_1 || b_FD90_5 ||
        (b_FD8C_10 && (w_E1DA & 0x01FE)))
        b_FD5C_7 = 1;

    if (b_FD8C_0 || b_FD8A_14 || b_FD8A_15)
        b_FD5E_8 = 1;
    else
        b_FD5E_8 = 0;

    if (b_FD5C_7 || b_FD5E_8)
        b_FD5E_12 = 1;
    else
        b_FD5E_12 = 0;

#if SW_GEN >= 0x0110AB
    if (b_FD5E_12 || (w_E102 & 0x77FF) || b_FD90_10 || b_FD90_11 || b_FD92_2)
        b_FD5E_14 = 1;
    else
        b_FD5E_14 = 0;

#if SW_GEN >= 0x0110AD
    if (b_FD5E_14 || (w_E102 & 0x77FF)) {
        if (((uint16)c_4834D << 3) <= w_D33E)
            b_FD5E_11 = 1;
#else
    if (b_FD5E_14 || (w_E102 & 0x77FF) || b_FD5E_6) {
        if (((uint16)c_4834D << 3) <= w_D33E) {
            b_FD5E_11 = 1;
            b_FD5E_6 = 1;
        }
#endif
        else
            w_D33E++;
    } else {
        b_FD5E_11 = 0;
        w_D33E = 0;
    }
#else
    if (b_FD5C_7 || b_FD90_10 || b_FD90_11 || b_FD92_2)
        b_FD5E_14 = 1;
    else
        b_FD5E_14 = 0;

    if (b_FD5E_14 || b_FD5E_8 || (w_E102 & 0x77FF)) {
        if (v25_CA33 >= c_4834D)
            b_FD5E_11 = 1;
        else
            v25_CA33++;
    } else {
        b_FD5E_11 = 0;
        v25_CA33 = 0;
    }
#endif

    if ((b_FD5C_7 &&
        (b_FD90_11 || b_FD90_10 ||
         (b_FD5C_3 && (b_FD5C_0 || b_FD06_12)) ||
         (b_FD5C_1 && b_FD5C_0 && b_FD06_12))) ||
        b_FD5C_2)
        b_FD5E_13 = 1;

    f_343C8();
    b_FD72_6 = !b_FD72_14;
}


