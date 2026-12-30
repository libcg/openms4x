/* acr_dispatch.c - MS42 DS2 actuator override / output-test dispatchers (f_126FC, f_2243C). */
#include "ms42.h"

extern bit f_124A8(void);                               /* 0110C6: 0x124A8 */
extern bit f_124BE(void);                               /* 0110C6: 0x124BE */
extern bit f_124D0(void);                               /* 0110C6: 0x124D0 */
extern bit f_1254E(void);                               /* 0110C6: 0x1254E */
extern bit f_1256A(void);                               /* 0110C6: 0x1256A */
extern bit f_1258C(void);                               /* 0110C6: 0x1258C */
extern bit f_125B8(void);                               /* 0110C6: 0x125B8 */
extern bit f_125DC(void);                               /* 0110C6: 0x125DC */
extern bit f_12606(void);                               /* 0110C6: 0x12606 */
extern bit f_12644(void);                               /* 0110C6: 0x12644 */
extern bit f_1269C(void);                               /* 0110C6: 0x1269C */
extern bit f_126C0(void);                               /* 0110C6: 0x126C0 */
extern uint16 f_60174(uint16 a, sint16 b);              /* 0110C6: 0x60174 */
extern uint16 f_60220(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern void f_60882(const void *ax, uint8 v);           /* 0110C6: 0x60882 */
extern void f_60916(const void *ax, uint16 v);          /* 0110C6: 0x60916 */
extern uint16 f_609D8(const void *tbl);                 /* 0110C6: 0x609D8 */
extern void f_74CA6(uint16 ch, uint16 val);             /* 0110C6: 0x74CA6 */
extern void f_74E1E(uint16 ch);                         /* 0110C6: 0x74E1E */
extern void f_1D226(void);                              /* 0110C6: 0x1D226 */
extern void f_1D242(void);                              /* 0110C6: 0x1D242 */
extern void f_3DCC8(void);                              /* 0110C6: 0x3DCC8 */

extern volatile uint16 CCM4_FF22;
extern bit P6_FFCC_7, P8_FFD4_2, e_F164_6;

extern uint16 w_FD76, w_FD78, w_FD7A;

extern bit b_FD04_0, b_FD04_1, b_FD04_2, b_FD04_15;
extern bit b_FD06_0;
extern bit b_FD0C_11;
extern bit b_FD0E_0, b_FD0E_2, b_FD0E_6;
extern bit b_FD16_13;
extern bit b_FD1A_12;
extern bit b_FD1C_1, b_FD1C_4;
extern bit b_FD22_2, b_FD22_3;
extern bit b_FD24_14;
extern bit b_FD26_0;
extern bit b_FD42_3;
extern bit b_FD50_13;
extern bit b_FD54_10, b_FD54_11;
extern bit b_FD68_13, b_FD68_14, b_FD68_15;
extern bit b_FD6A_13, b_FD6A_14, b_FD6A_15;
extern bit b_FD76_0, b_FD76_1, b_FD76_2, b_FD76_3, b_FD76_4, b_FD76_5;
extern bit b_FD76_6, b_FD76_7, b_FD76_8, b_FD76_9, b_FD76_10, b_FD76_11;
extern bit b_FD76_12, b_FD76_13, b_FD76_14, b_FD76_15;
extern bit b_FD78_0, b_FD78_1, b_FD78_2, b_FD78_3, b_FD78_4, b_FD78_5;
extern bit b_FD78_6, b_FD78_7, b_FD78_8, b_FD78_9, b_FD78_10, b_FD78_11;
extern bit b_FD78_12, b_FD78_13, b_FD78_14, b_FD78_15;
extern bit b_FD7A_0, b_FD7A_1;
extern bit b_FD7C_0, b_FD7C_6;
extern bit b_FDA2_15;
extern bit b_FDA6_0, b_FDA6_1, b_FDA6_4, b_FDA6_5, b_FDA6_9, b_FDA6_10, b_FDA6_13, b_FDA6_14;
extern bit b_FDA8_0, b_FDA8_1, b_FDA8_4, b_FDA8_5, b_FDA8_9, b_FDA8_10, b_FDA8_13, b_FDA8_14;

extern uint8 v_C192, v_C193;
extern uint8 v_C1AC, v_C1AD, v_C1AE, v_C1AF, v_C1B0, v_C1B1;
extern uint8 v_C1B2, v_C1B3, v_C1B4, v_C1B5, v_C1B6, v_C1B7;
extern uint8 v_C1D1, v_C1DB, v_C1E4, v_C1E5, v_C1E6, v_C1F1, v_C1FB, v_C1FD;
extern uint8 v_C200, v_C20A;
extern uint8 v_C320, v_C325, v_C32C, v_C345, v_C37B;
extern uint8 v_C422;
extern uint8 v_C624;
extern uint8 v_CE64;
extern uint16 w_CF18, w_CF1A, w_CF1C, w_CF1E, w_CF20, w_CF22;
extern uint8 v_CF43, v_CF4D;
extern uint16 w_CF56, w_CF58, w_CF5A, w_CF82;
extern uint8 v_D199, v_D1A1, v_D1A2;
extern uint8 v_D307, v_D30F, v_D310;
extern uint16 w_E064, w_E10C, w_E16E, w_E252;
extern uint8 v_E56D;
extern uint8 v_F73B, v_F7A1, v_F919;
extern uint16 w_FA38, w_FC84;
#if SW_GEN < 0x0110AB
extern uint16 w_25_C9EA;                                /* 011025: 0xC9EA */
extern uint16 w_25_C9F0;                                /* 011025: 0xC9F0 */
extern uint16 w_25_FB60;                                /* 011025: 0xFB60 */
#endif

extern const uint16 c_48464, c_48700;
extern const uint8 c_48C87[], c_494DE[], c_4C0F0[], c_4C1EA[];

static inline bit any_inj_cut(void)
{
    return b_FD76_0 || b_FD76_1 || b_FD76_2 || b_FD76_3 || b_FD76_4 || b_FD76_5;
}

#if SW_GEN >= 0x0110AB
/* Pending DS2 actuator override / output-test dispatcher (counterpart of MS43 idle.c:acr_test_dispatch). */
void f_126FC(void) /* 0110C6: 0x126FC */
{
    uint16 pwm;

    if (w_FD76 != 0 || w_FD78 != 0 || w_FD7A != 0) {
        b_FD22_3 |= !b_FD26_0;
        b_FD22_2 = 1;
        w_E10C = 0x0DAC;
        if (b_FD76_0) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_0 = 0;
                f_74E1E(0);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B2--;
                if (v_C1B2 == 0) {
                    v_C1B2 = v_C1AC;
                    if (v_F73B == 5)
                        f_74CA6(0, w_CF18);
                }
            }
        }
        if (b_FD76_1) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_1 = 0;
                f_74E1E(1);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B3--;
                if (v_C1B3 == 0) {
                    v_C1B3 = v_C1AD;
                    if (v_F73B == 5)
                        f_74CA6(1, w_CF1A);
                }
            }
        }
        if (b_FD76_2) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_2 = 0;
                f_74E1E(2);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B4--;
                if (v_C1B4 == 0) {
                    v_C1B4 = v_C1AE;
                    if (v_F73B == 5)
                        f_74CA6(2, w_CF1C);
                }
            }
        }
        if (b_FD76_3) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_3 = 0;
                f_74E1E(3);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B5--;
                if (v_C1B5 == 0) {
                    v_C1B5 = v_C1AF;
                    if (v_F73B == 5)
                        f_74CA6(3, w_CF1E);
                }
            }
        }
        if (b_FD76_4) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_4 = 0;
                f_74E1E(4);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B6--;
                if (v_C1B6 == 0) {
                    v_C1B6 = v_C1B0;
                    if (v_F73B == 5)
                        f_74CA6(4, w_CF20);
                }
            }
        }
        if (b_FD76_5) {
            if (b_FD22_3 || !f_124A8()) {
                b_FD76_5 = 0;
                f_74E1E(5);
                b_FD24_14 = any_inj_cut();
            } else {
                v_C1B7--;
                if (v_C1B7 == 0) {
                    v_C1B7 = v_C1B1;
                    if (v_F73B == 5)
                        f_74CA6(5, w_CF22);
                }
            }
        }
        if (b_FD76_6 && (b_FD22_3 || !f_1258C())) {
            b_FD76_6 = 0;
            v_C1E4 = 0;
        }
        if (b_FD76_7 && (b_FD22_3 || !f_125B8())) {
            b_FD76_7 = 0;
            w_CF58 = 0;
            b_FDA6_4 = b_FDA8_4;
        }
        if (b_FD76_9 && (b_FD22_3 || !f_124BE())) {
            b_FD76_9 = 0;
            b_FDA6_9 = b_FDA8_9;
        }
        if (b_FD76_8 && (b_FD22_3 || !f_124BE())) {
            b_FD76_8 = 0;
            P6_FFCC_7 = !b_FDA2_15;
        }
        if (b_FD76_10 && (b_FD22_3 || !f_124BE())) {
            b_FD76_10 = 0;
            v_C1D1 = 0;
            if (w_CF82 < c_48464) {
                if (f_60220(w_FA38, w_E064) >= c_48700) {
                    if (b_FD54_11) {
                        uint16 q = w_E252;
                        q /= 0x0140;
                        w_CF82 += q;
                        if (w_E252 / 0x0140 > w_CF82)
                            w_CF82 = 0xFFFF;
                    } else {
                        w_CF82 += w_E252 >> 6;
                        if ((w_E252 >> 6) > w_CF82)
                            w_CF82 = 0xFFFF;
                    }
                }
            } else {
                v_C200 = 7;
            }
            if (b_FD76_10) {
                pwm = (uint16)v_C1D1 << 4;
            } else {
                f_60916(c_494DE, w_E252);
                pwm = f_609D8(c_4C0F0);
                f_60882(c_48C87, v_C422);
                pwm = f_60174(pwm, f_609D8(c_4C1EA) - 0x0800);
            }
            if (pwm > 0x0FD6)
                pwm = 0x0FD6;
#if SW_GEN >= 0x0110AD
            if (pwm >= 0x0028 && b_FD26_0)
#else
            if (pwm >= 0x028F && b_FD26_0)
#endif
                w_FC84 = (uint16)(((uint32)(uint16)(pwm << 4) * 0x61A8) >> 16);
            else
                w_FC84 = (uint16)(((uint32)0x61A8 * 0x028F) >> 16);
        }
        if (b_FD76_11 && (b_FD22_3 || !f_1256A())) {
            b_FD76_11 = 0;
            v_C193 = 0;
            v_E56D = v_C192 | v_CE64 | v_F919 | v_C624;
        }
        if (b_FD76_12 && (b_FD22_3 || !f_124BE())) {
            b_FD76_12 = 0;
            v_C320 = 0;
        }
        if (b_FD76_13 && (b_FD22_3 || !f_125DC())) {
            b_FD76_13 = 0;
            w_CF5A = 0;
            b_FDA6_13 = b_FDA8_13;
        }
        if (b_FD76_14 && (b_FD22_3 || !f_1269C())) {
            b_FD76_14 = 0;
            w_CF56 = 0;
            b_FDA6_10 = b_FDA8_10;
        }
        if (b_FD76_15 && (b_FD22_3 || !f_124D0())) {
            b_FD76_15 = 0;
            b_FDA6_0 = !b_FDA8_0;
        }
        if (b_FD78_0 && (b_FD22_3 || !f_124BE())) {
            b_FD78_0 = 0;
            b_FDA6_5 = b_FDA8_5;
        }
        if (b_FD78_1 && (b_FD22_3 || !f_1254E())) {
            b_FD78_1 = 0;
        }
        if (b_FD78_2 && (b_FD22_3 || !f_124BE())) {
            b_FD78_2 = 0;
            b_FDA6_14 = b_FDA8_14;
        }
        if (b_FD78_3 && (b_FD22_3 || !f_124BE())) {
            b_FD78_3 = 0;
            v_C325 = 0;
            v_C32C = 0;
            _bfld(CCM4_FF22, 0x0F00, 0x0000);
            e_F164_6 = 0;
            P8_FFD4_2 = 1;
            b_FD16_13 = 0;
        }
        if (b_FD78_4 && (b_FD22_3 || !f_12606())) {
            b_FD78_4 = 0;
            w_E16E = 0;
        }
        if (b_FD78_5 && (b_FD22_3 || !f_124BE())) {
            b_FD78_5 = 0;
            b_FD1C_1 = 0;
        }
        if (b_FD78_6 && (b_FD22_3 || !f_124BE())) {
            b_FD78_6 = 0;
            v_C1E6 = 0;
            b_FD1A_12 = 0;
        }
        if (b_FD78_7 && (b_FD22_3 || !f_12644())) {
            b_FD78_7 = 0;
            b_FD0C_11 = 0;
            v_CF43 = 0;
            b_FD0E_0 = 0;
            v_CF4D = 0;
            b_FD0E_2 = 0;
            v_C1F1 = 0;
            b_FD0E_6 = 0;
            v_C1FB = 0;
        }
        if (b_FD78_8 && (b_FD22_3 || !f_124BE())) {
            b_FD78_8 = 0;
            b_FDA6_1 = b_FDA8_1;
        }
        if (b_FD78_9 && (b_FD22_3 || !f_1258C())) {
            b_FD78_9 = 0;
            v_C1E5 = 0;
        }
        if (b_FD78_10 && (b_FD22_3 || !f_126C0())) {
            b_FD78_10 = 0;
            v_D1A1 = 0;
            b_FD68_13 = 0;
            v_D199 = 0;
        }
        if (b_FD78_12 && (b_FD22_3 || !f_126C0())) {
            b_FD78_12 = 0;
            v_D1A2 = 0;
            b_FD68_15 = 0;
            b_FD68_14 = 0;
        }
        if (b_FD78_14 && (b_FD22_3 || !f_126C0())) {
            b_FD78_14 = 0;
        }
        if (b_FD7A_0 && (b_FD22_3 || !f_124D0())) {
            b_FD7A_0 = 0;
        }
        if (b_FD78_11 && (b_FD22_3 || !f_126C0())) {
            b_FD78_11 = 0;
            v_D30F = 0;
            b_FD6A_13 = 0;
            v_D307 = 0;
        }
        if (b_FD78_13 && (b_FD22_3 || !f_126C0())) {
            b_FD78_13 = 0;
            v_D310 = 0;
            b_FD6A_15 = 0;
            b_FD6A_14 = 0;
        }
        if (b_FD78_15 && (b_FD22_3 || !f_126C0())) {
            b_FD78_15 = 0;
        }
        if (b_FD7A_1 && (b_FD22_3 || !f_124D0())) {
            b_FD7A_1 = 0;
        }
    } else {
        w_E10C = 0x09C4;
    }
    if (!b_FD76_6 && !b_FD78_4 && !b_FD78_9)
        b_FD1C_4 = 0;
    b_FD22_3 = 0;
}

#else /* SW_GEN < 0x0110AB */

extern bit f_124E8(void);
extern bit f_1250E(void);
extern bit f25_12478(void);
extern bit f25_124BE(void);
extern bit f25_124D4(void);

extern uint16 w25_FD72, w25_FD74, w25_FD76;
extern bit b25_FD04_11;
extern bit b25_FD06_0, b25_FD06_2, b25_FD06_5;
extern bit b25_FD0C_0;
extern bit b25_FD16_15;
extern bit b25_FD18_0, b25_FD18_1, b25_FD18_3;
extern bit b25_FD1A_7, b25_FD1A_9;
extern bit b25_FD5A_13, b25_FD5A_14, b25_FD5A_15;
extern bit b25_FD5C_13, b25_FD5C_14, b25_FD5C_15;
extern bit b25_FD70_11;
extern bit b25_FD72_0, b25_FD72_1, b25_FD72_2, b25_FD72_3, b25_FD72_4, b25_FD72_5;
extern bit b25_FD72_6, b25_FD72_7, b25_FD72_8, b25_FD72_9, b25_FD72_10, b25_FD72_11;
extern bit b25_FD72_12, b25_FD72_13, b25_FD72_14, b25_FD72_15;
extern bit b25_FD74_0, b25_FD74_1, b25_FD74_2, b25_FD74_3, b25_FD74_4, b25_FD74_5;
extern bit b25_FD74_6, b25_FD74_7, b25_FD74_8, b25_FD74_9, b25_FD74_10, b25_FD74_11;
extern bit b25_FD74_12, b25_FD74_13, b25_FD74_14, b25_FD74_15;
extern bit b25_FD76_0, b25_FD76_1;
extern bit b25_FD94_15;
extern bit b25_FD98_0, b25_FD98_1, b25_FD98_4, b25_FD98_5, b25_FD98_9, b25_FD98_10, b25_FD98_13, b25_FD98_14;
extern bit b25_FD9A_0, b25_FD9A_1, b25_FD9A_4, b25_FD9A_5, b25_FD9A_9, b25_FD9A_10, b25_FD9A_13, b25_FD9A_14;

extern uint16 w25_C1E4, w25_C26E, w25_C386, w25_C424;
extern uint8  v25_C3AF, v25_C3B9;
extern uint8  v25_C677, v25_C67F, v25_C680, v25_C8D7, v25_C8DF, v25_C8E0;
extern uint16 w25_C9C8, w25_C9EA, w25_C9EC, w25_C9EE, w25_C9F0;
extern uint8  v25_CA96, v25_CAE3, v25_CAE4;
extern uint8  v25_CCC2, v25_CCC3, v25_CCC4, v25_CCC5, v25_CCC6, v25_CCC7;
extern uint8  v25_CCC8, v25_CCC9, v25_CCCA, v25_CCCB, v25_CCCC, v25_CCCD;
extern uint8  v25_CCD7, v25_CCE1, v25_CCF2;
extern uint8  v25_E048, v25_E101, v25_E39D, v25_F73B;
extern uint16 w25_F942, w25_F944, w25_F946, w25_F948, w25_F94A, w25_F94C, w25_F972;
extern uint8  v25_F9F2, v25_F9F3, v25_F9F4, v25_F9F5, v25_F9FC;
extern uint16 w25_FB60;

extern const uint16 c25_48416, c25_4856E;
extern const uint8  c25_48AAD[], c25_492B8[], c25_4BD2E[], c25_4BE28[];

static inline bit any_inj_cut_25(void)
{
    return b25_FD72_0 || b25_FD72_1 || b25_FD72_2 || b25_FD72_3 || b25_FD72_4 || b25_FD72_5;
}

void f_126FC(void) /* 0110C6: 0x126FC */
{
    uint16 pwm;

    if (w25_FD72 != 0 || w25_FD74 != 0 || w25_FD76 != 0) {
        b25_FD18_0 |= !b25_FD1A_9;
        b25_FD16_15 = 1;
        w25_F972 = 0x0DAC;
        if (b25_FD72_0) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_0 = 0;
                f_74E1E(0);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCC8--;
                if (v25_CCC8 == 0) {
                    v25_CCC8 = v25_CCC2;
                    if (v25_F73B == 5)
                        f_74CA6(0, w25_F942);
                }
            }
        }
        if (b25_FD72_1) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_1 = 0;
                f_74E1E(1);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCC9--;
                if (v25_CCC9 == 0) {
                    v25_CCC9 = v25_CCC3;
                    if (v25_F73B == 5)
                        f_74CA6(1, w25_F944);
                }
            }
        }
        if (b25_FD72_2) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_2 = 0;
                f_74E1E(2);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCCA--;
                if (v25_CCCA == 0) {
                    v25_CCCA = v25_CCC4;
                    if (v25_F73B == 5)
                        f_74CA6(2, w25_F946);
                }
            }
        }
        if (b25_FD72_3) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_3 = 0;
                f_74E1E(3);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCCB--;
                if (v25_CCCB == 0) {
                    v25_CCCB = v25_CCC5;
                    if (v25_F73B == 5)
                        f_74CA6(3, w25_F948);
                }
            }
        }
        if (b25_FD72_4) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_4 = 0;
                f_74E1E(4);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCCC--;
                if (v25_CCCC == 0) {
                    v25_CCCC = v25_CCC6;
                    if (v25_F73B == 5)
                        f_74CA6(4, w25_F94A);
                }
            }
        }
        if (b25_FD72_5) {
            if (b25_FD18_0 || !f_124A8()) {
                b25_FD72_5 = 0;
                f_74E1E(5);
                b25_FD1A_7 = any_inj_cut_25();
            } else {
                v25_CCCD--;
                if (v25_CCCD == 0) {
                    v25_CCCD = v25_CCC7;
                    if (v25_F73B == 5)
                        f_74CA6(5, w25_F94C);
                }
            }
        }
        if (b25_FD72_6 && (b25_FD18_0 || !f_1258C())) {
            b25_FD72_6 = 0;
            v25_CAE3 = 0;
        }
        if (b25_FD72_7 && (b25_FD18_0 || !f_125B8())) {
            b25_FD72_7 = 0;
            w25_C9EE = 0;
            b25_FD98_4 = b25_FD9A_4;
        }
        if (b25_FD72_9 && (b25_FD18_0 || !f25_12478())) {
            b25_FD72_9 = 0;
            b25_FD98_9 = b25_FD9A_9;
        }
        if (b25_FD72_8 && (b25_FD18_0 || !f_125DC())) {
            b25_FD72_8 = 0;
            w25_C9EA = 0;
            P6_FFCC_7 = !b25_FD94_15;
        }
        if (b25_FD72_10 && (b25_FD18_0 || !f_124E8())) {
            b25_FD72_10 = 0;
            v25_CCF2 = 0;
            w25_C424 = 0;
            if (w25_C9C8 < c25_48416) {
                if (f_60220(w25_C1E4, w25_C386) >= c25_4856E) {
                    if (b25_FD70_11) {
                        uint16 q = w25_C424;
                        q /= 0x0140;
                        w25_C9C8 += q;
                        if (w25_C424 / 0x0140 > w25_C9C8)
                            w25_C9C8 = 0xFFFF;
                    } else {
                        w25_C9C8 += w25_C424 >> 6;
                        if ((w25_C424 >> 6) > w25_C9C8)
                            w25_C9C8 = 0xFFFF;
                    }
                }
            } else {
                v25_CA96 = 7;
            }
            f_60916(c25_492B8, w25_C424);
            pwm = f_609D8(c25_4BD2E);
            f_60882(c25_48AAD, v25_E048);
            pwm = f_60174(pwm, f_609D8(c25_4BE28) - 0x0800);
            if (pwm > 0x0FFF)
                pwm = 0x0FFF;
            if (pwm >= 0x0020 && b25_FD1A_9)
                w25_FB60 = (uint16)(((uint32)(uint16)(pwm << 4) * 0x61A8) >> 16);
            else
                w25_FB60 = (uint16)(((uint32)0x61A8 * 0x0200) >> 16);
        }
        if (b25_FD72_11 && (b25_FD18_0 || !f_1256A())) {
            b25_FD72_11 = 0;
            v25_F9F3 = 0;
            v25_E39D = v25_F9F2 | v25_F9F4 | v25_F9FC | v25_F9F5;
        }
        if (b25_FD72_12 && (b25_FD18_0 || !f25_124BE())) {
            b25_FD72_12 = 0;
        }
        if (b25_FD72_13 && (b25_FD18_0 || !f25_124D4())) {
            b25_FD72_13 = 0;
            w25_C9F0 = 0;
            b25_FD98_13 = b25_FD9A_13;
        }
        if (b25_FD72_14 && (b25_FD18_0 || !f_1269C())) {
            b25_FD72_14 = 0;
            w25_C9EC = 0;
            b25_FD98_10 = b25_FD9A_10;
        }
        if (b25_FD72_15 && (b25_FD18_0 || !f_1256A())) {
            b25_FD72_15 = 0;
            b25_FD98_0 = !b25_FD9A_0;
        }
        if (b25_FD74_0 && (b25_FD18_0 || !f_1254E())) {
            b25_FD74_0 = 0;
            b25_FD98_5 = b25_FD9A_5;
        }
        if (b25_FD74_1 && (b25_FD18_0 || !f_1254E())) {
            b25_FD74_1 = 0;
        }
        if (b25_FD74_2 && (b25_FD18_0 || !f_1250E())) {
            b25_FD74_2 = 0;
            b25_FD98_14 = b25_FD9A_14;
        }
        if (b25_FD74_3 && (b25_FD18_0 || !f_124BE())) {
            b25_FD74_3 = 0;
        }
        if (b25_FD74_4 && (b25_FD18_0 || !f_12606())) {
            b25_FD74_4 = 0;
            w25_C26E = 0;
        }
        if (b25_FD74_5 && (b25_FD18_0 || !f_124BE())) {
            b25_FD74_5 = 0;
            b25_FD0C_0 = 0;
        }
        if (b25_FD74_6 && (b25_FD18_0 || !f_124A8())) {
            b25_FD74_6 = 0;
            v25_E101 = 0;
        }
        if (b25_FD74_7 && (b25_FD18_0 || !f_12644())) {
            b25_FD74_7 = 0;
            b25_FD04_11 = 0;
            v25_C3AF = 0;
            b25_FD06_0 = 0;
            v25_C3B9 = 0;
            b25_FD06_2 = 0;
            v25_CCD7 = 0;
            b25_FD06_5 = 0;
            v25_CCE1 = 0;
        }
        if (b25_FD74_8 && (b25_FD18_0 || !f_1254E())) {
            b25_FD74_8 = 0;
            b25_FD98_1 = b25_FD9A_1;
        }
        if (b25_FD74_9 && (b25_FD18_0 || !f_1258C())) {
            b25_FD74_9 = 0;
            v25_CAE4 = 0;
        }
        if (b25_FD74_10 || b25_FD74_12 || b25_FD74_14 || b25_FD76_0 ||
            b25_FD74_11 || b25_FD74_13 || b25_FD74_15 || b25_FD76_1) {
            if (b25_FD18_0 || !f_126C0())
                b25_FD18_1 = 0;
            else
                b25_FD18_1 = 1;
        }
        if (b25_FD74_10 && !b25_FD18_1) {
            b25_FD74_10 = 0;
            v25_C67F = 0;
            b25_FD5A_13 = 0;
            v25_C677 = 0;
        }
        if (b25_FD74_12 && !b25_FD18_1) {
            b25_FD74_12 = 0;
            v25_C680 = 0;
            b25_FD5A_15 = 0;
            b25_FD5A_14 = 0;
        }
        if (b25_FD74_14 && !b25_FD18_1) {
            b25_FD74_14 = 0;
        }
        if (b25_FD76_0 && !b25_FD18_1) {
            b25_FD76_0 = 0;
        }
        if (b25_FD74_11 && !b25_FD18_1) {
            b25_FD74_11 = 0;
            v25_C8DF = 0;
            b25_FD5C_13 = 0;
            v25_C8D7 = 0;
        }
        if (b25_FD74_13 && !b25_FD18_1) {
            b25_FD74_13 = 0;
            v25_C8E0 = 0;
            b25_FD5C_15 = 0;
            b25_FD5C_14 = 0;
        }
        if (b25_FD74_15 && !b25_FD18_1) {
            b25_FD74_15 = 0;
        }
        if (b25_FD76_1 && !b25_FD18_1) {
            b25_FD76_1 = 0;
        }
    } else {
        w25_F972 = 0x09C4;
    }
    if (!b25_FD72_6 && !b25_FD74_4 && !b25_FD74_9)
        b25_FD18_3 = 0;
    b25_FD18_0 = 0;
}
#endif

void f_2243C(void) /* 0110C6: 0x2243C */
{
    uint16 pwm;

    f_1D242();
    switch (v_F7A1) {
    case 1:
        if (v_C1DB != 0) {
            if (v_C1DB != 2) {
                if (v_C1DB != 1)
                    b_FD54_10 = 1;
                b_FD54_11 = 0;
            }
            v_C37B = 0;
            v_C1DB = 0;
        }
        break;
    case 2:
        if (v_C345 != 0) {
            if (v_C345 != 2)
                f_3DCC8();
            v_C37B = 0;
            v_C345 = 0;
        }
        break;
    case 3:
        if (v_C20A != 0) {
            if (v_C20A != 2) {
                v_C1FD = 0xB8;
                b_FD50_13 = 1;
                b_FD7C_6 = 0;
                b_FD7C_0 = 0;
            }
            v_C37B = 0;
            v_C20A = 0;
        }
        break;
    case 4:
        goto done;
    case 5:
        goto done;
    case 0xB1:
        if (b_FD76_0) {
            b_FD76_0 = 0;
            f_74E1E(0);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB2:
        if (b_FD76_4) {
            b_FD76_4 = 0;
            f_74E1E(4);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB3:
        if (b_FD76_2) {
            b_FD76_2 = 0;
            f_74E1E(2);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB4:
        if (b_FD76_5) {
            b_FD76_5 = 0;
            f_74E1E(5);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB5:
        if (b_FD76_1) {
            b_FD76_1 = 0;
            f_74E1E(1);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB6:
        if (b_FD76_3) {
            b_FD76_3 = 0;
            f_74E1E(3);
            b_FD24_14 = any_inj_cut();
        }
        break;
    case 0xB7:
        if (b_FD76_6) {
            b_FD76_6 = 0;
            v_C1E4 = 0;
        }
        break;
    case 0xEA:
        f_1D226();
        break;
    case 0x81:
        if (b_FD76_7) {
            b_FD76_7 = 0;
            w_CF58 = 0;
            b_FDA6_4 = b_FDA8_4;
        }
        break;
    case 0x85:
        if (b_FD76_8) {
            b_FD76_8 = 0;
#if SW_GEN < 0x0110AB
            w_25_C9EA = 0;
#endif
            P6_FFCC_7 = !b_FDA2_15;
        }
        break;
    case 0xBA:
        if (b_FD76_9) {
            b_FD76_9 = 0;
            b_FDA6_9 = b_FDA8_9;
        }
        break;
    case 0xBB:
        if (b_FD76_10) {
            b_FD76_10 = 0;
            v_C1D1 = 0;
#if SW_GEN < 0x0110AB
            w_E252 = 0;
#endif
            if (w_CF82 < c_48464) {
                if (f_60220(w_FA38, w_E064) >= c_48700) {
                    if (b_FD54_11) {
                        uint16 q = w_E252;
                        q /= 0x0140;
                        w_CF82 += q;
                        if (w_E252 / 0x0140 > w_CF82)
                            w_CF82 = 0xFFFF;
                    } else {
                        w_CF82 += w_E252 >> 6;
                        if ((w_E252 >> 6) > w_CF82)
                            w_CF82 = 0xFFFF;
                    }
                }
            } else {
                v_C200 = 7;
            }
#if SW_GEN >= 0x0110AB
            if (b_FD76_10) {
                pwm = (uint16)v_C1D1 << 4;
            } else
#endif
            {
                f_60916(c_494DE, w_E252);
                pwm = f_609D8(c_4C0F0);
                f_60882(c_48C87, v_C422);
                pwm = f_60174(pwm, f_609D8(c_4C1EA) - 0x0800);
            }
#if SW_GEN >= 0x0110AB
            if (pwm > 0x0FD6)
                pwm = 0x0FD6;
#if SW_GEN >= 0x0110AD
            if (pwm >= 0x0028 && b_FD26_0)
#else
            if (pwm >= 0x028F && b_FD26_0)
#endif
                w_FC84 = (uint16)(((uint32)(uint16)(pwm << 4) * 0x61A8) >> 16);
            else
                w_FC84 = (uint16)(((uint32)0x61A8 * 0x028F) >> 16);
#else
            if (pwm > 0x0FFF)
                pwm = 0x0FFF;
            if (pwm >= 0x0020 && b_FD26_0)
                w_25_FB60 = (uint16)(((uint32)(uint16)(pwm << 4) * 0x61A8) >> 16);
            else
                w_25_FB60 = (uint16)(((uint32)0x61A8 * 0x0200) >> 16);
#endif
        }
        break;
    case 0x82:
        if (b_FD76_11) {
            b_FD76_11 = 0;
            v_C193 = 0;
            v_E56D = v_C192 | v_CE64 | v_F919 | v_C624;
        }
        break;
    case 0x83:
        if (b_FD76_12) {
            b_FD76_12 = 0;
            v_C320 = 0;
        }
        break;
    case 0x84:
        if (b_FD76_13) {
            b_FD76_13 = 0;
#if SW_GEN >= 0x0110AB
            w_CF5A = 0;
#else
            w_25_C9F0 = 0;
#endif
            b_FDA6_13 = b_FDA8_13;
        }
        break;
    case 0x86:
        if (b_FD76_14) {
            b_FD76_14 = 0;
            w_CF56 = 0;
            b_FDA6_10 = b_FDA8_10;
        }
        break;
    case 0x87:
#if SW_GEN >= 0x0110AB
        if (b_FD04_2) {
#endif
            if (b_FD76_15) {
                b_FD76_15 = 0;
                b_FDA6_0 = !b_FDA8_0;
            }
#if SW_GEN >= 0x0110AB
        } else {
            f_1D226();
        }
#endif
        break;
    case 0x88:
        if (b_FD78_0) {
            b_FD78_0 = 0;
            b_FDA6_5 = b_FDA8_5;
        }
        break;
    case 0x8B:
        f_1D226();
        break;
    case 0x8A:
#if SW_GEN >= 0x0110AB
        if (b_FD04_1) {
#endif
            if (b_FD78_2) {
                b_FD78_2 = 0;
                b_FDA6_14 = b_FDA8_14;
            }
#if SW_GEN >= 0x0110AB
        } else {
            f_1D226();
        }
#endif
        break;
    case 0x8E:
#if SW_GEN >= 0x0110AB
        if (b_FD04_0) {
            if (b_FD78_3) {
                b_FD78_3 = 0;
                v_C325 = 0;
                v_C32C = 0;
                _bfld(CCM4_FF22, 0x0F00, 0x0000);
                e_F164_6 = 0;
                P8_FFD4_2 = 1;
                b_FD16_13 = 0;
            }
        } else {
            f_1D226();
        }
#else
        if (b_FD78_3) {
            b_FD78_3 = 0;
            v_C325 = 0;
        }
#endif
        break;
    case 0x90:
        if (b_FD78_4) {
            b_FD78_4 = 0;
            w_E16E = 0;
        }
        break;
    case 0x91:
#if SW_GEN >= 0x0110AB
        if (b_FD04_15 || !b_FD06_0) {
#endif
            if (b_FD78_5) {
                b_FD78_5 = 0;
                b_FD1C_1 = 0;
            }
#if SW_GEN >= 0x0110AB
        } else {
            f_1D226();
        }
#endif
        break;
    case 0x92:
        if (b_FD78_6) {
            b_FD78_6 = 0;
            v_C1E6 = 0;
#if SW_GEN >= 0x0110AB
            b_FD1A_12 = 0;
#endif
        }
        break;
    case 0x93:
        if (b_FD42_3) {
            if (b_FD78_7) {
                b_FD78_7 = 0;
                b_FD0C_11 = 0;
                v_CF43 = 0;
                b_FD0E_0 = 0;
                v_CF4D = 0;
                b_FD0E_2 = 0;
                v_C1F1 = 0;
                b_FD0E_6 = 0;
                v_C1FB = 0;
            }
        } else {
            f_1D226();
        }
        break;
    case 0x94:
        if (b_FD78_8) {
            b_FD78_8 = 0;
            b_FDA6_1 = b_FDA8_1;
        }
        break;
    case 0x95:
        if (b_FD78_9) {
            b_FD78_9 = 0;
            v_C1E5 = 0;
        }
        break;
    case 0xEB:
        f_1D226();
        break;
    case 0xA0:
        if (b_FD78_10) {
            b_FD78_10 = 0;
            v_D1A1 = 0;
            b_FD68_13 = 0;
            v_D199 = 0;
        }
        break;
    case 0xA1:
        if (b_FD78_11) {
            b_FD78_11 = 0;
            v_D30F = 0;
            b_FD6A_13 = 0;
            v_D307 = 0;
        }
        break;
    case 0xA2:
        if (b_FD78_12) {
            b_FD78_12 = 0;
            v_D1A2 = 0;
            b_FD68_15 = 0;
            b_FD68_14 = 0;
        }
        break;
    case 0xA3:
        if (b_FD78_13) {
            b_FD78_13 = 0;
            v_D310 = 0;
            b_FD6A_15 = 0;
            b_FD6A_14 = 0;
        }
        break;
    case 0xA4:
        if (b_FD78_14)
            b_FD78_14 = 0;
        break;
    case 0xA5:
        if (b_FD78_15)
            b_FD78_15 = 0;
        break;
    case 0xA6:
        if (b_FD7A_0)
            b_FD7A_0 = 0;
        break;
    case 0xA7:
        if (b_FD7A_1)
            b_FD7A_1 = 0;
        break;
    default:
        f_1D226();
        break;
    }
done:;
}
