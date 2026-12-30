/*
 * fan_ctrl.c - MS42 electric cooling fan PWM controller (f_16502)
 */
#include "ms42.h"

extern const uint8  c_4823E, c_482E0, c_482E1, c_48356;
extern const uint8  c_48376[];
extern const uint8  c_48378;
#if SW_GEN >= 0x0110C6
extern const uint8  c_48399, c_4839A;
#endif
extern const uint8  c_48403, c_4840D;
extern const uint8  c_48BD1[], c_48BD8[], c_48BDF[], c_48BE5[];
extern const uint8  c_48D08[], c_48FCF[];
extern const uint16 c_4B8C6[];
extern const uint8  c_4D5C3[], c_4D5C9[], c_4D5CF[], c_4D5DA[], c_4F669[];

extern uint8  v_C325, v_C326, v_C327, v_C328, v_C329, v_C32A, v_C32B, v_C32C;
extern uint8  v_C32E, v_C32F, v_C330;
extern uint8  v_C422, v_C442;
extern uint8  v_CE3E;
extern sint8  v_CE89;
extern uint16 w_CE8A;
extern uint8  v_D35F;
extern uint16 w_E136;
extern uint8  v_E5CB;
extern uint16 w_FC88, w_FC8A;
extern volatile uint16 e_F052, e_F164, CC18_FE64, CCM4_FF22;

extern bit b_FD16_13, b_FD16_14, b_FD16_15;
extern bit b_FD18_0;
#if SW_GEN >= 0x0110C6
extern bit b_FD18_1;
#endif
extern bit b_FD26_0, b_FD3C_0, b_FD3C_1, b_FD78_3;

extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  add_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x6019E */
extern uint8  sub_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x601F8 */
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern void   f_60882(const void *ax, uint8 x);
extern uint8  f_609A4(const void *tbl);
extern uint16 f_609D8(const void *tbl);
extern void   f_60B40(const void *ax, uint8 x);
extern uint8  f_60BDE(const void *tbl);
extern void   f_75CCC(uint16 *a, uint16 *b, uint16 c, uint16 d);
#if SW_GEN < 0x0110AB
extern uint8  f_60C2C(const void *tbl);
extern uint8  v25_CA4C, v25_CA58;
extern bit    b25_FD12_8, b25_FD12_10;
extern volatile uint16 MDH_FE0C;
#define FAN_OUT v25_CA4C
#define FAN_OVR v_C325
#else
#define FAN_OUT v_C325
#define FAN_OVR v_C32C
#endif

void f_16502(void) /* 0110C6: 0x16502 */
{
    uint16 tgt;
    uint8  tmp;

    if (!b_FD3C_0 && !b_FD3C_1) {
        if (v_C327 == 0) {
            b_FD16_14 = 1;
            f_60882(c_48BD1, v_C326);
            tgt = f_609A4(c_4D5C3);
            f_60B40(c_48FCF, v_CE3E);
#if SW_GEN >= 0x0110AB
            tmp = f_60BDE(c_4F669);
#else
            tmp = f_60C2C(c_4F669);
#endif
            if ((uint8)tgt <= tmp)
                tgt = tmp;
            f_60882(c_48BD8, (uint8)v_CE89);
            tmp = f_609A4(c_4D5C9);
            if ((uint8)tgt <= tmp)
                tgt = tmp;

#if SW_GEN >= 0x0110C6
            if (v_C326 > c_48399) {
                v_C32A = (uint8)tgt;
                b_FD18_1 = 1;
            } else if (sub_u8_sat(c_48399, c_4839A) <= v_C326 && b_FD18_1) {
                v_C32A = (uint8)tgt;
            } else {
                f_60882(c_48BDF, v_C442);
                v_C32A = (uint8)(((sint16)f_609A4(c_4D5CF) * (sint16)(uint8)tgt) >> 8);
                b_FD18_1 = 0;
            }
#else
            f_60882(c_48BDF, v_C442);
            v_C32A = (uint8)(((sint16)f_609A4(c_4D5CF) * (sint16)(uint8)tgt) >> 8);
#endif

            if ((tmp = sub_u8_sat(v_C32A, c_4823E)) < v_C329)
                tmp = v_C329;
            if (tmp < v_C32A)
                v_C329 = tmp;
            else
                v_C329 = v_C32A;

            if (v_C32A == 0)
                v_C32B = 0;
            else if (v_C329 != 0)
                v_C32B = add_u8_sat(v_C329, c_4823E);
            else
                v_C32B = v_C32A;

            f_60882(c_48BE5, v_C32B);
            v_C32E = f_609A4(c_4D5DA);
            if (v_C32E >= c_482E1) {
                if (!b_FD16_15) {
                    v_C328 = c_48356;
                    b_FD16_15 = 1;
                }
            } else {
                b_FD16_15 = 0;
            }

            if (v_C328 != 0) {
                v_C328--;
                tgt = (uint16)c_482E1 << 2;
            } else {
                tgt = (uint16)v_C32E << 2;
            }

            if (f_60204(tgt, w_CE8A) < c_482E0)
                w_CE8A = tgt;
            else if (tgt < w_CE8A)
                w_CE8A -= c_482E0;
            else
                w_CE8A += c_482E0;

            v_C32F = f_60188((uint8)(w_CE8A >> 2), (sint8)(v_E5CB + 0x80));
#if SW_GEN >= 0x0110AB
            if (sub_u8_sat(v_C330, v_C422) > c_4840D && !b_FD18_0) {
                tmp = v_C330;
                b_FD18_0 = 1;
            } else {
                tmp = v_C422;
                b_FD18_0 = 0;
            }
            tgt = f_60220(f_60362(v_C32F, c_48403, tmp), 0x004C);
#else
            if (sub_u8_sat(v_C330, v_C422) > c_4840D && !b25_FD12_10) {
                v25_CA58 = v_C330;
                b25_FD12_10 = 1;
            } else {
                v25_CA58 = v_C422;
                b25_FD12_10 = 0;
            }
            tgt = f_60220(f_60362(v_C32F, c_48403, v25_CA58), 0x004C);
#endif
            v_C330 = v_C422;

            if (v_C32E >= c_482E1 && tgt < c_48376[0])
                tgt = c_48376[0];

            if (b_FD26_0) {
                if (tgt > c_48376[1])
                    FAN_OUT = c_48376[1];
                else if (tgt < c_48378)
                    FAN_OUT = c_48378;
                else
                    FAN_OUT = (uint8)tgt;

                f_60882(c_48D08, FAN_OUT);
                w_E136 = f_609D8(c_4B8C6);
                if (b_FD78_3)
                    FAN_OUT = FAN_OVR;
#if SW_GEN < 0x0110AB
                if (FAN_OUT < 5 || FAN_OUT > 0xFA)
                    b25_FD12_8 = 0;
#endif
                if (!b_FD16_13) {
#if SW_GEN >= 0x0110AB
                    f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
#else
                    (void)((uint32)w_FC8A * ((uint16)FAN_OUT << 8));
                    w_FC88 = MDH_FE0C;
#endif
                    e_F164 = 0x0054;
                    CC18_FE64 = e_F052;
                    _bfld(CCM4_FF22, 0x0F00, 0x0D00);
                    b_FD16_13 = 1;
                }
#if SW_GEN < 0x0110AB
                f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
#endif
            }
#if SW_GEN >= 0x0110AB
            f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
            if ((FAN_OUT < 5 || FAN_OUT > 0xFA) && v_D35F <= 2)
                v_D35F = 2;
#endif
        } else {
            v_C327--;
#if SW_GEN >= 0x0110AB
            if (v_D35F <= 2)
                v_D35F = 2;
#else
            b25_FD12_8 = 0;
#endif
            if (b_FD78_3) {
                FAN_OUT = FAN_OVR;
                if (b_FD16_13) {
                    f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
                } else {
#if SW_GEN >= 0x0110AB
                    f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
#else
                    (void)((uint32)w_FC8A * ((uint16)FAN_OUT << 8));
                    w_FC88 = MDH_FE0C;
#endif
                    e_F164 = 0x0054;
                    CC18_FE64 = e_F052;
                    _bfld(CCM4_FF22, 0x0F00, 0x0D00);
                    b_FD16_13 = 1;
                }
            }
        }
    } else {
#if SW_GEN >= 0x0110AB
        if (v_D35F <= 2)
            v_D35F = 2;
#else
        b25_FD12_8 = 0;
#endif
        if (b_FD78_3) {
            FAN_OUT = FAN_OVR;
            if (b_FD16_13) {
                f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
            } else {
#if SW_GEN >= 0x0110AB
                f_75CCC(&w_FC8A, &w_FC88, 0x09C4, (uint16)FAN_OUT << 8);
#else
                (void)((uint32)w_FC8A * ((uint16)FAN_OUT << 8));
                w_FC88 = MDH_FE0C;
#endif
                e_F164 = 0x0054;
                CC18_FE64 = e_F052;
                _bfld(CCM4_FF22, 0x0F00, 0x0D00);
                b_FD16_13 = 1;
            }
        }
    }
}

