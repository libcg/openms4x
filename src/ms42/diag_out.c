/*
 * diag_out.c - MS42 output-stage fault diagnostics (f_1A50A)
 */
#include "ms42.h"
#if SW_GEN < 0x0110AB
extern bit b25_FD0C_3, b25_FD12_8;
#endif

extern const uint8 c_4819A, c_481A0, c_481A1, c_481A2, c_481A7, c_481A9, c_481AA, c_481AB;
extern const uint8 c_481AD, c_481AE, c_481BF, c_481C0, c_481C1, c_481C3, c_481C4, c_481C8;
extern const uint8 c_481D9, c_481DA;
extern const uint8 c_481DD, c_481E5, c_481E6, c_481E7, c_481EC, c_481EF, c_481F0, c_481F1;
extern const uint8 c_481F3, c_481F4, c_48207, c_48208, c_48209, c_4820B, c_4820C, c_48210;
extern const uint8 c_48223, c_48224;
extern const uint8 c_4840C;

extern const uint8 c_522D8[], c_522F8[], c_52318[], c_52338[];
extern const uint8 c_52468[], c_52478[], c_52488[], c_52498[], c_524A8[], c_524B8[], c_524C8[];
extern const uint8 c_52578[], c_52588[], c_525A8[], c_525B8[], c_525C8[], c_525F8[], c_52628[];
extern const uint8 c_52748[], c_52758[], c_52798[];
extern const uint8 c_528F8[], c_52908[], c_52918[], c_52958[], c_52A08[];

extern uint8  v_C178, v_C179, v_C194, v_C1C5, v_C1C6, v_C1C7;
extern uint8  v_C422, v_C42E, v_C62E;
extern uint8  v_C722[], v_C72C, v_C73A[], v_C744, v_C752[], v_C75C, v_C76A[], v_C774;
extern uint8  v_C84E[], v_C858, v_C85A[], v_C864, v_C866[], v_C870;
extern uint8  v_C872[], v_C87C, v_C87E[], v_C888, v_C88A[], v_C894;
extern uint8  v_C896[], v_C8A0;
extern uint8  v_C91A[], v_C924, v_C926[], v_C930;
extern uint8  v_C93E[], v_C948, v_C94A[], v_C954, v_C956[], v_C960, v_C97A[], v_C984;
extern uint8  v_C99E[], v_C9A8;
extern uint8  v_CA76[], v_CA80, v_CA82[], v_CA8C, v_CAB2[], v_CABC;
extern uint8  v_CBBA[], v_CBC4, v_CBC6[], v_CBD0, v_CBD2[], v_CBDC;
extern uint8  v_CC02[], v_CC0C, v_CC86[], v_CC90;
extern uint8  v_CE55, v_CE56;
extern uint16 w_CFE4, w_CFE6, w_CFE8, w_CFEA, w_CFEC, w_CFEE, w_CFF0[0][2], w_CFF2;

extern uint8  v_D348, v_D349, v_D34A, v_D34B, v_D34C, v_D34D, v_D34E, v_D34F;
extern uint8  v_D350, v_D351, v_D352, v_D353, v_D354, v_D355, v_D356, v_D357;
extern uint8  v_D359, v_D35B, v_D35C, v_D35D, v_D35E, v_D35F;
extern uint8  v_D360, v_D361, v_D362, v_D363;
extern uint8  v_E516, v_E56D;

extern bit b_FD04_0, b_FD04_1, b_FD04_2, b_FD04_8, b_FD04_9, b_FD04_10, b_FD04_11, b_FD04_12;
extern bit b_FD0C_6, b_FD0E_1;
extern bit b_FD14_14, b_FD14_15, b_FD16_14, b_FD26_0, b_FD42_3, b_FD42_4, b_FD48_10;
extern bit b_FD82_6;
extern bit b_FD86_4, b_FD86_6, b_FD86_8, b_FD86_10;
extern bit b_FD88_13, b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3, b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_1, b_FD8C_2, b_FD8C_3, b_FD8C_6, b_FD8C_9;
extern bit b_FD8E_11, b_FD8E_12;
extern bit b_FD90_0;
extern bit b_FD92_6, b_FD92_7, b_FD92_8, b_FD92_12;
extern bit b_FD94_7, b_FD98_4;
extern bit b_FDA2_15;
extern bit b_FDA8_0, b_FDA8_1, b_FDA8_4, b_FDA8_5, b_FDA8_9, b_FDA8_10, b_FDA8_13, b_FDA8_14;
extern bit b_FDAC_0, b_FDAC_1, b_FDAC_2, b_FDAC_3, b_FDAC_4, b_FDAC_5, b_FDAC_6, b_FDAC_7;
extern bit b_FDAC_8, b_FDAC_9, b_FDAC_10, b_FDAC_11, b_FDAC_12, b_FDAC_13, b_FDAC_14, b_FDAC_15;
extern bit b_FDAE_0, b_FDAE_1, b_FDAE_2, b_FDAE_3, b_FDAE_4, b_FDAE_5, b_FDAE_6, b_FDAE_7;
extern bit b_FDAE_8, b_FDAE_9, b_FDAE_10, b_FDAE_11, b_FDAE_12, b_FDAE_13, b_FDAE_14, b_FDAE_15;
extern bit b_FDB0_0, b_FDB0_1, b_FDB0_2, b_FDB0_3, b_FDB0_4, b_FDB0_5, b_FDB0_6, b_FDB0_7;
extern bit b_FDB0_8, b_FDB0_9, b_FDB0_10, b_FDB0_11, b_FDB0_12, b_FDB0_13, b_FDB0_14, b_FDB0_15;
extern bit b_FDB4_0, b_FDB4_1, b_FDB4_2, b_FDB4_4, b_FDB4_5, b_FDB4_6, b_FDB4_9, b_FDB4_10;
extern bit b_FDB4_13, b_FDB4_14, b_FDB4_15;
extern bit b_FDB6_0, b_FDB6_1, b_FDB6_2, b_FDB6_4, b_FDB6_5, b_FDB6_6, b_FDB6_9, b_FDB6_10;
extern bit b_FDB6_13, b_FDB6_14, b_FDB6_15;
extern bit b_FDB8_0, b_FDB8_1, b_FDB8_4, b_FDB8_5, b_FDB8_9, b_FDB8_10, b_FDB8_13, b_FDB8_14;

extern void f_2490E(void *a, const void *b, uint8 c, uint8 d);

#if SW_GEN >= 0x0110C6
#define CFE4_FBFF_W w_CFE4
#define CFE4_FBFF_M 0xFBFF
#define CFE4_FEFF_W w_CFE4
#define CFE4_FEFF_M 0xFEFF
#define CFE4_FFBF_W w_CFE4
#define CFE4_FFBF_M 0xFFBF
#define CFE4_FFEF_W w_CFE4
#define CFE4_FFEF_M 0xFFEF
#define CFE6_7FFF_W w_CFE6
#define CFE6_7FFF_M 0x7FFF
#define CFE6_BFFF_W w_CFE6
#define CFE6_BFFF_M 0xBFFF
#define CFE6_DFFF_W w_CFE6
#define CFE6_DFFF_M 0xDFFF
#define CFE8_7FFF_W w_CFE8
#define CFE8_7FFF_M 0x7FFF
#define CFE8_BFFF_W w_CFE8
#define CFE8_BFFF_M 0xBFFF
#define CFE8_FFF7_W w_CFE8
#define CFE8_FFF7_M 0xFFF7
#define CFE8_FFFB_W w_CFE8
#define CFE8_FFFB_M 0xFFFB
#define CFE8_FFFD_W w_CFE8
#define CFE8_FFFD_M 0xFFFD
#define CFE8_FFFE_W w_CFE8
#define CFE8_FFFE_M 0xFFFE
#define CFEA_FDFF_W w_CFEA
#define CFEA_FDFF_M 0xFDFF
#define CFEA_FFBF_W w_CFEA
#define CFEA_FFBF_M 0xFFBF
#define CFEA_FFF7_W w_CFEA
#define CFEA_FFF7_M 0xFFF7
#define CFEA_FFFB_W w_CFEA
#define CFEA_FFFB_M 0xFFFB
#define CFEA_FFFD_W w_CFEA
#define CFEA_FFFD_M 0xFFFD
#define CFEC_EFFF_W w_CFEC
#define CFEC_EFFF_M 0xEFFF
#define CFEC_F7FF_W w_CFEC
#define CFEC_F7FF_M 0xF7FF
#define CFEE_FFFE_W w_CFEE
#define CFEE_FFFE_M 0xFFFE
#define CFF0_EFFF_W w_CFF0[0]
#define CFF0_EFFF_M 0xEFFF
#define CFF0_FEFF_W w_CFF0[0]
#define CFF0_FEFF_M 0xFEFF
#define CFF0_FF7F_W w_CFF0[0]
#define CFF0_FF7F_M 0xFF7F
#define CFF0_FFBF_W w_CFF0[0]
#define CFF0_FFBF_M 0xFFBF
#define CFF2_FF7F_W w_CFF2
#define CFF2_FF7F_M 0xFF7F
#elif SW_GEN >= 0x0110AB
#define CFE4_FBFF_W w_CFE4
#define CFE4_FBFF_M 0xFDFF
#define CFE4_FEFF_W w_CFE4
#define CFE4_FEFF_M 0xFF7F
#define CFE4_FFBF_W w_CFE4
#define CFE4_FFBF_M 0xFFDF
#define CFE4_FFEF_W w_CFE4
#define CFE4_FFEF_M 0xFFF7
#define CFE6_7FFF_W w_CFE6
#define CFE6_7FFF_M 0xBFFF
#define CFE6_BFFF_W w_CFE6
#define CFE6_BFFF_M 0xDFFF
#define CFE6_DFFF_W w_CFE6
#define CFE6_DFFF_M 0xEFFF
#define CFE8_7FFF_W w_CFE8
#define CFE8_7FFF_M 0xBFFF
#define CFE8_BFFF_W w_CFE8
#define CFE8_BFFF_M 0xDFFF
#define CFE8_FFF7_W w_CFE8
#define CFE8_FFF7_M 0xFFFB
#define CFE8_FFFB_W w_CFE8
#define CFE8_FFFB_M 0xFFFD
#define CFE8_FFFD_W w_CFE8
#define CFE8_FFFD_M 0xFFFE
#define CFE8_FFFE_W w_CFE6
#define CFE8_FFFE_M 0x7FFF
#define CFEA_FDFF_W w_CFEA
#define CFEA_FDFF_M 0xFEFF
#define CFEA_FFBF_W w_CFEA
#define CFEA_FFBF_M 0xFFDF
#define CFEA_FFF7_W w_CFEA
#define CFEA_FFF7_M 0xFFFB
#define CFEA_FFFB_W w_CFEA
#define CFEA_FFFB_M 0xFFFD
#define CFEA_FFFD_W w_CFEA
#define CFEA_FFFD_M 0xFFFE
#define CFEC_EFFF_W w_CFEC
#define CFEC_EFFF_M 0xF7FF
#define CFEC_F7FF_W w_CFEC
#define CFEC_F7FF_M 0xFBFF
#define CFEE_FFFE_W w_CFEC
#define CFEE_FFFE_M 0x7FFF
#define CFF0_EFFF_W w_CFF0[1]
#define CFF0_EFFF_M 0xFBFF
#define CFF0_FEFF_W w_CFF0[1]
#define CFF0_FEFF_M 0xFFBF
#define CFF0_FF7F_W w_CFF0[1]
#define CFF0_FF7F_M 0xFFDF
#define CFF0_FFBF_W w_CFF0[1]
#define CFF0_FFBF_M 0xFFEF
#define CFF2_FF7F_W w_CFF2
#define CFF2_FF7F_M 0xFFEF
#else
#define CFE4_FBFF_W w_CFE4
#define CFE4_FBFF_M 0xFDFF
#define CFE4_FEFF_W w_CFE4
#define CFE4_FEFF_M 0xFF7F
#define CFE4_FFBF_W w_CFE4
#define CFE4_FFBF_M 0xFFDF
#define CFE4_FFEF_W w_CFE4
#define CFE4_FFEF_M 0xFFF7
#define CFE6_7FFF_W w_CFE8
#define CFE6_7FFF_M 0xFFFE
#define CFE6_BFFF_W w_CFE6
#define CFE6_BFFF_M 0x7FFF
#define CFE6_DFFF_W w_CFE6
#define CFE6_DFFF_M 0xBFFF
#define CFE8_7FFF_W w_CFEA
#define CFE8_7FFF_M 0xFFFE
#define CFE8_BFFF_W w_CFE8
#define CFE8_BFFF_M 0x7FFF
#define CFE8_FFF7_W w_CFE8
#define CFE8_FFF7_M 0xFFEF
#define CFE8_FFFB_W w_CFE8
#define CFE8_FFFB_M 0xFFF7
#define CFE8_FFFD_W w_CFE8
#define CFE8_FFFD_M 0xFFFB
#define CFE8_FFFE_W w_CFE8
#define CFE8_FFFE_M 0xFFFD
#define CFEA_FDFF_W w_CFEA
#define CFEA_FDFF_M 0xFBFF
#define CFEA_FFBF_W w_CFEA
#define CFEA_FFBF_M 0xFF7F
#define CFEA_FFF7_W w_CFEA
#define CFEA_FFF7_M 0xFFEF
#define CFEA_FFFB_W w_CFEA
#define CFEA_FFFB_M 0xFFF7
#define CFEA_FFFD_W w_CFEA
#define CFEA_FFFD_M 0xFFFB
#define CFEC_EFFF_W w_CFEC
#define CFEC_EFFF_M 0xF7FF
#define CFEC_F7FF_W w_CFEC
#define CFEC_F7FF_M 0xFBFF
#define CFEE_FFFE_W w_CFEC
#define CFEE_FFFE_M 0x7FFF
#define CFF0_EFFF_W w_CFF0[1]
#define CFF0_EFFF_M 0xF7FF
#define CFF0_FEFF_W w_CFF0[1]
#define CFF0_FEFF_M 0xFFBF
#define CFF0_FF7F_W w_CFF0[1]
#define CFF0_FF7F_M 0xFFDF
#define CFF0_FFBF_W w_CFF0[1]
#define CFF0_FFBF_M 0xFFEF
#define CFF2_FF7F_W w_CFF2
#define CFF2_FF7F_M 0xFFDF
#endif

#define FAULT_CALL(rec, cfg, c1, c2, flg, st, w, msk) { \
    f_2490E(rec, cfg, c1, c2); \
    flg = b_FD82_6; \
    if (st & 0x20) \
        w &= msk; \
}

#define SET_STAGE_CODE(b1, b2, b4) \
    if (b1) \
        v_C62E = 1; \
    else if (b2) \
        v_C62E = 2; \
    else if (b4) \
        v_C62E = 4

#define INJ_DIAG(bitm, dly, b1, b2, b4, rec, cfg, flg, st, w, msk) \
    if (!(v_E56D & bitm)) { \
        if (dly == 0) { \
            SET_STAGE_CODE(b1, b2, b4); \
            FAULT_CALL(rec, cfg, c_481A2, c_481E7, flg, st, w, msk); \
        } else { \
            dly--; \
        } \
    } else if (dly <= 2) { \
        dly = 2; \
    }

#define RELAY_DIAG(dly, b_cmd, b_hi, b_lo, b_latch, rec, cfg, c1, c2, flg, st, w, msk) \
    if (dly == 0) { \
        if (b_cmd) { \
            if (b_hi) { \
                v_C62E = 1; \
                FAULT_CALL(rec, cfg, c1, c2, flg, st, w, msk); \
                b_latch = 1; \
            } else if (rec[0] & 1) { \
                FAULT_CALL(rec, cfg, c1, c2, flg, st, w, msk); \
            } \
        } else if (b_lo) { \
            v_C62E = 2; \
            FAULT_CALL(rec, cfg, c1, c2, flg, st, w, msk); \
        } else if (rec[0] & 2) { \
            FAULT_CALL(rec, cfg, c1, c2, flg, st, w, msk); \
        } \
    } else { \
        dly--; \
    }

void f_1A50A(void) /* 0110C6: 0x1A50A */
{
    if (b_FD26_0) {
        if (v_D352 == 0) {
            if (b_FDAC_12)
                v_CE55 = v_C62E = 1;
            else if (b_FDAE_12)
                v_CE55 = v_C62E = 2;
            else if (b_FDB0_12)
                v_CE55 = v_C62E = 4;
            else
                v_CE55 = 0;
            FAULT_CALL(v_C91A, c_52578, c_481AA, c_481F0, b_FD8A_14, v_C924, CFE8_BFFF_W, CFE8_BFFF_M);
        } else {
            v_D352--;
        }

        if (v_D353 == 0) {
            if (b_FDAC_14)
                v_CE56 = v_C62E = 1;
            else if (b_FDAE_14)
                v_CE56 = v_C62E = 2;
            else if (b_FDB0_14)
                v_CE56 = v_C62E = 4;
            else
                v_CE56 = 0;
            FAULT_CALL(v_C926, c_52588, c_481AB, c_481F1, b_FD8A_15, v_C930, CFE8_7FFF_W, CFE8_7FFF_M);
        } else {
            v_D353--;
        }

        if (b_FD8A_14 && ((uint8)(v_C91A[0] & 2)))
            b_FD48_10 = 1;
        else
            b_FD48_10 = 0;

        if (v_C422 > c_4840C) {
#if SW_GEN >= 0x0110AB
            if (!b_FD14_14) {
#endif
                if (v_D357 == 0) {
                    SET_STAGE_CODE(b_FDAC_15, b_FDAE_15, b_FDB0_15);
                    FAULT_CALL(v_C956, c_525C8, c_481D9, c_48223, b_FD8C_3, v_C960, CFEA_FFF7_W, CFEA_FFF7_M);
                } else {
                    v_D357--;
                }
#if SW_GEN >= 0x0110AB
            }
            if (!b_FD14_15) {
#endif
                if (v_D356 == 0) {
                    SET_STAGE_CODE(b_FDAC_13, b_FDAE_13, b_FDB0_13);
                    FAULT_CALL(v_C97A, c_525F8, c_481D9, c_48223, b_FD8C_6, v_C984, CFEA_FFBF_W, CFEA_FFBF_M);
                } else {
                    v_D356--;
                }
#if SW_GEN >= 0x0110AB
            }
#endif
        } else {
            if (v_D357 <= 2)
                v_D357 = 2;
            if (v_D356 <= 2)
                v_D356 = 2;
        }
    }

    b_FD98_4 = 1;
    b_FDB0_15 = 0;
    b_FDAE_15 = 0;
    b_FDAC_15 = 0;
    b_FDB0_13 = 0;
    b_FDAE_13 = 0;
    b_FDAC_13 = 0;
    b_FDB0_12 = 0;
    b_FDAE_12 = 0;
    b_FDAC_12 = 0;
    b_FDB0_14 = 0;
    b_FDAE_14 = 0;
    b_FDAC_14 = 0;

    if (v_C178 != 0) {
        v_C178--;
    } else {
        if (b_FD26_0) {
            if (v_D34B == 0) {
                SET_STAGE_CODE(b_FDAC_6, b_FDAE_6, b_FDB0_6);
                FAULT_CALL(v_C84E, c_52468, c_481C8, c_48210, b_FD88_13, v_C858, CFE6_DFFF_W, CFE6_DFFF_M);
            } else {
                v_D34B--;
            }

            if (v_C42E >= 0x0A && v_C194 == 0) {
                INJ_DIAG(0x01, v_D34D, b_FDAC_3, b_FDAE_3, b_FDB0_3, v_C85A, c_52478, b_FD88_14, v_C864, CFE6_BFFF_W, CFE6_BFFF_M);
                INJ_DIAG(0x02, v_D348, b_FDAC_0, b_FDAE_0, b_FDB0_0, v_C866, c_52488, b_FD88_15, v_C870, CFE6_7FFF_W, CFE6_7FFF_M);
                INJ_DIAG(0x04, v_D34E, b_FDAC_5, b_FDAE_5, b_FDB0_5, v_C872, c_52498, b_FD8A_0,  v_C87C, CFE8_FFFE_W, CFE8_FFFE_M);
                INJ_DIAG(0x08, v_D34A, b_FDAC_4, b_FDAE_4, b_FDB0_4, v_C87E, c_524A8, b_FD8A_1,  v_C888, CFE8_FFFD_W, CFE8_FFFD_M);
                INJ_DIAG(0x10, v_D34C, b_FDAC_1, b_FDAE_1, b_FDB0_1, v_C88A, c_524B8, b_FD8A_2,  v_C894, CFE8_FFFB_W, CFE8_FFFB_M);
                INJ_DIAG(0x20, v_D349, b_FDAC_2, b_FDAE_2, b_FDB0_2, v_C896, c_524C8, b_FD8A_3,  v_C8A0, CFE8_FFF7_W, CFE8_FFF7_M);
            } else {
                if (v_D34D <= 2) v_D34D = 2;
                if (v_D348 <= 2) v_D348 = 2;
                if (v_D34E <= 2) v_D34E = 2;
                if (v_D34A <= 2) v_D34A = 2;
                if (v_D34C <= 2) v_D34C = 2;
                if (v_D349 <= 2) v_D349 = 2;
            }

            if (v_D34F == 0) {
                if (b_FDA2_15) {
                    SET_STAGE_CODE(b_FDAC_7, b_FDAE_7, b_FDB0_7);
                    FAULT_CALL(v_CAB2, c_52798, c_481C1, c_48209, b_FD90_0, v_CABC, CFEE_FFFE_W, CFEE_FFFE_M);
                } else if (b_FDAE_7) {
                    v_C62E = 2;
                    FAULT_CALL(v_CAB2, c_52798, c_481C1, c_48209, b_FD90_0, v_CABC, CFEE_FFFE_W, CFEE_FFFE_M);
                } else if (v_CAB2[0] & 2) {
                    FAULT_CALL(v_CAB2, c_52798, c_481C1, c_48209, b_FD90_0, v_CABC, CFEE_FFFE_W, CFEE_FFFE_M);
                }
            } else {
                v_D34F--;
            }
        } else {
            RELAY_DIAG(v_D363, b_FDA8_13, b_FDB4_13, b_FDB6_13, b_FDB8_13,
                       v_C94A, c_525B8, c_481C0, c_48208, b_FD8C_2, v_C954, CFEA_FFFB_W, CFEA_FFFB_M);
            b_FDB6_13 = 0;
            b_FDB4_13 = 0;
        }

        b_FDB0_6 = 0;
        b_FDAE_6 = 0;
        b_FDAC_6 = 0;
        b_FDB0_3 = 0;
        b_FDAE_3 = 0;
        b_FDAC_3 = 0;
        b_FDB0_0 = 0;
        b_FDAE_0 = 0;
        b_FDAC_0 = 0;
        b_FDB0_5 = 0;
        b_FDAE_5 = 0;
        b_FDAC_5 = 0;
        b_FDB0_4 = 0;
        b_FDAE_4 = 0;
        b_FDAC_4 = 0;
        b_FDB0_1 = 0;
        b_FDAE_1 = 0;
        b_FDAC_1 = 0;
        b_FDB0_2 = 0;
        b_FDAE_2 = 0;
        b_FDAC_2 = 0;
        b_FDB0_7 = 0;
        b_FDAE_7 = 0;
        b_FDAC_7 = 0;
        v_C178 = 2;
    }

    if (v_C179 != 0) {
        v_C179--;
        return;
    }

    if (b_FD26_0) {
        if (b_FD42_3 && b_FD0C_6) {
            if (v_D355 == 0) {
                SET_STAGE_CODE(b_FDAC_11, b_FDAE_11, b_FDB0_11);
                FAULT_CALL(v_C722, c_522D8, c_481AD, c_481F3, b_FD86_4, v_C72C, CFE4_FFEF_W, CFE4_FFEF_M);
            } else {
                v_D355--;
            }

            if (b_FD04_10 || b_FD04_12) {
                if (v_D351 == 0) {
                    SET_STAGE_CODE(b_FDAC_10, b_FDAE_10, b_FDB0_10);
                    FAULT_CALL(v_C73A, c_522F8, c_481AD, c_481F3, b_FD86_6, v_C744, CFE4_FFBF_W, CFE4_FFBF_M);
                } else {
                    v_D351--;
                }
            }

            if (b_FD0E_1 && (b_FD04_11 || b_FD04_12)) {
                if (v_D354 == 0) {
                    SET_STAGE_CODE(b_FDAC_9, b_FDAE_9, b_FDB0_9);
                    FAULT_CALL(v_C752, c_52318, c_481AE, c_481F4, b_FD86_8, v_C75C, CFE4_FEFF_W, CFE4_FEFF_M);
                } else {
                    v_D354--;
                }

                if (b_FD04_12) {
                    if (v_D350 == 0) {
                        SET_STAGE_CODE(b_FDAC_8, b_FDAE_8, b_FDB0_8);
                        FAULT_CALL(v_C76A, c_52338, c_481AE, c_481F4, b_FD86_10, v_C774, CFE4_FBFF_W, CFE4_FBFF_M);
                    } else {
                        v_D350--;
                    }
                }
            }
        } else if (b_FD04_8 && b_FD0C_6) {
            if (v_C1C5 <= 0x0A) {
                v_C1C5++;
                if (!b_FDAC_11 && !b_FDAE_11 && !b_FDB0_11)
                    v_C1C6++;
                if (b_FD04_10 && !b_FDAC_10 && !b_FDAE_10 && !b_FDB0_10)
                    v_C1C7++;
                if (b_FD04_9 && v_C1C6 >= 7) {
                    b_FD42_3 = 1;
                    v_E516 = 1;
                    b_FD04_8 = 0;
                } else if (b_FD04_10 && (v_C1C6 >= 7 || v_C1C7 >= 7)) {
                    b_FD42_3 = 1;
                    v_E516 = 2;
                    b_FD04_8 = 0;
                }
            } else {
                b_FD04_8 = 0;
                b_FD42_3 = 0;
                v_E516 = 0;
                b_FD04_9 = 0;
                b_FD04_10 = 0;
            }
        } else {
            if (v_D355 <= 2) v_D355 = 2;
            if (v_D351 <= 2) v_D351 = 2;
            if (v_D354 <= 2) v_D354 = 2;
            if (v_D350 <= 2) v_D350 = 2;
        }

        RELAY_DIAG(v_D35C, b_FDA8_5, b_FDB4_5, b_FDB6_5, b_FDB8_5,
                   v_CBC6, c_52908, c_481A0, c_481E5, b_FD92_7, v_CBD0, CFF0_FF7F_W, CFF0_FF7F_M);

        b_FDB4_2 |= b_FDB4_6;
        b_FDB6_2 |= b_FDB6_6;
        if (v_D359 == 0) {
            if (b_FDB4_2)
                v_C62E = 1;
            else if (b_FDB6_2)
                v_C62E = 2;
            FAULT_CALL(v_CBD2, c_52918, c_481A7, c_481EC, b_FD92_8, v_CBDC, CFF0_FEFF_W, CFF0_FEFF_M);
        } else {
            v_D359--;
        }

        if (b_FD04_1) {
            RELAY_DIAG(v_D361, b_FDA8_14, b_FDB4_14, b_FDB6_14, b_FDB8_14,
                       v_C99E, c_52628, c_4819A, c_481DD, b_FD8C_9, v_C9A8, CFEA_FDFF_W, CFEA_FDFF_M);
        }

        RELAY_DIAG(v_D363, b_FDA8_13, b_FDB4_13, b_FDB6_13, b_FDB8_13,
                   v_C94A, c_525B8, c_481C0, c_48208, b_FD8C_2, v_C954, CFEA_FFFB_W, CFEA_FFFB_M);
        b_FDB6_13 = 0;
        b_FDB4_13 = 0;

        if (b_FD42_4) {
            RELAY_DIAG(v_D35B, b_FDA8_1, b_FDB4_1, b_FDB6_1, b_FDB8_1,
                       v_C93E, c_525A8, c_481BF, c_48207, b_FD8C_1, v_C948, CFEA_FFFD_W, CFEA_FFFD_M);
        }

        RELAY_DIAG(v_D35E, b_FDA8_4, b_FDB4_4, b_FDB6_4, b_FDB8_4,
                   v_CA82, c_52758, c_481C3, c_4820B, b_FD8E_12, v_CA8C, CFEC_EFFF_W, CFEC_EFFF_M);

        RELAY_DIAG(v_D362, b_FDA8_9, b_FDB4_9, b_FDB6_9, b_FDB8_9,
                   v_CA76, c_52748, c_481C4, c_4820C, b_FD8E_11, v_CA80, CFEC_F7FF_W, CFEC_F7FF_M);

#if SW_GEN >= 0x0110AB
        if (b_FD04_0 && b_FD16_14) {
            if (v_D35F == 0) {
                if (b_FDB4_15 || b_FDB6_15)
                    v_C62E = 1;
                FAULT_CALL(v_CBBA, c_528F8, c_481A1, c_481E6, b_FD92_6, v_CBC4, CFF0_FFBF_W, CFF0_FFBF_M);
            } else {
                v_D35F--;
            }
        }
#else
        if (b_FD04_0) {
            if (b25_FD12_8 && b25_FD0C_3) {
                if (v_D35F == 0) {
                    if (b_FDB4_15 || b_FDB6_15)
                        v_C62E = 1;
                    f_2490E(v_CBBA, c_528F8, c_481A1, c_481E6);
                    b_FD92_6 = b_FD82_6;
                    if (!(v_CBC4 & 0x20))
                        goto done_d35f;
                } else {
                    v_D35F--;
                    goto done_d35f;
                }
                CFF0_FFBF_W &= CFF0_FFBF_M;
            }
        done_d35f:
            b25_FD12_8 = 1;
        }
#endif

        RELAY_DIAG(v_D360, b_FDA8_10, b_FDB4_10, b_FDB6_10, b_FDB8_10,
                   v_CC02, c_52958, c_481A9, c_481EF, b_FD92_12, v_CC0C, CFF0_EFFF_W, CFF0_EFFF_M);

        if (b_FD04_2) {
            if (v_D35D == 0) {
                if (b_FDA8_0) {
                    if (b_FDB6_0) {
                        v_C62E = 2;
                        FAULT_CALL(v_CC86, c_52A08, c_481DA, c_48224, b_FD94_7, v_CC90, CFF2_FF7F_W, CFF2_FF7F_M);
                    } else if (v_CC86[0] & 2) {
                        FAULT_CALL(v_CC86, c_52A08, c_481DA, c_48224, b_FD94_7, v_CC90, CFF2_FF7F_W, CFF2_FF7F_M);
                    }
                } else if (b_FDB4_0) {
                    v_C62E = 1;
                    FAULT_CALL(v_CC86, c_52A08, c_481DA, c_48224, b_FD94_7, v_CC90, CFF2_FF7F_W, CFF2_FF7F_M);
                    b_FDB8_0 = 1;
                } else if (v_CC86[0] & 1) {
                    FAULT_CALL(v_CC86, c_52A08, c_481DA, c_48224, b_FD94_7, v_CC90, CFF2_FF7F_W, CFF2_FF7F_M);
                }
            } else {
                v_D35D--;
            }
        }
    }

    b_FDB0_11 = 0;
    b_FDAE_11 = 0;
    b_FDAC_11 = 0;
    b_FDB0_10 = 0;
    b_FDAE_10 = 0;
    b_FDAC_10 = 0;
    b_FDB0_9 = 0;
    b_FDAE_9 = 0;
    b_FDAC_9 = 0;
    b_FDB0_8 = 0;
    b_FDAE_8 = 0;
    b_FDAC_8 = 0;
    b_FDB6_5 = 0;
    b_FDB4_5 = 0;
    b_FDB6_2 = 0;
    b_FDB4_2 = 0;
    b_FDB6_6 = 0;
    b_FDB4_6 = 0;
    b_FDB6_14 = 0;
    b_FDB4_14 = 0;
    b_FDB6_1 = 0;
    b_FDB4_1 = 0;
    b_FDB6_4 = 0;
    b_FDB4_4 = 0;
    b_FDB6_9 = 0;
    b_FDB4_9 = 0;
#if SW_GEN >= 0x0110AB
    b_FDB6_10 = 0;
    b_FDB4_10 = 0;
    b_FDB6_0 = 0;
    b_FDB4_0 = 0;
    b_FDB6_15 = 0;
    b_FDB4_15 = 0;
#else
    b_FDB6_15 = 0;
    b_FDB4_15 = 0;
    b_FDB6_10 = 0;
    b_FDB4_10 = 0;
    b_FDB6_0 = 0;
    b_FDB4_0 = 0;
#endif
    v_C179 = 0x13;
}


#if SW_GEN < 0x0110AB
extern const uint8 c25_481B7, c25_481B8, c25_481CA, c25_481CB, c25_481CE, c25_481CF;
extern const uint8 c25_481FA, c25_481FB, c25_4820E, c25_4820F, c25_48212, c25_48213;
extern const uint8 c25_52284[], c25_522A4[], c25_522C4[], c25_522E4[];
extern const uint8 c25_52574[], c25_52584[], c25_525F4[], c25_526F4[], c25_52704[];
extern const uint8 c25_52894[], c25_528A4[], c25_528B4[], c25_52904[], c25_529A4[];
extern uint8 v25_CE12[], v25_CE2A[], v25_CE42[], v25_CE5A[];
extern uint8 v25_D046[], v25_D052[], v25_D0A6[], v25_D166[], v25_D172[];
extern uint8 v25_D29E[], v25_D2AA[], v25_D2B6[], v25_D2F2[], v25_D36A[];
extern uint16 w25_D494, w25_D49A, w25_D49C, w25_D4A0, w25_D4A2;
extern bit b25_FD06_1;
extern bit b25_FD18_6, b25_FD18_7, b25_FD18_8, b25_FD18_9, b25_FD18_10, b25_FD1A_9;
extern bit b25_FD34_3, b25_FD34_4;
extern bit b25_FD7A_3, b25_FD7A_5, b25_FD7A_7, b25_FD7A_9;
extern bit b25_FD80_2, b25_FD80_3, b25_FD80_10, b25_FD82_10, b25_FD82_11;
extern bit b25_FD86_4, b25_FD86_5, b25_FD86_6, b25_FD86_11, b25_FD88_5;
extern bit b25_FD9A_0, b25_FD9A_1, b25_FD9A_4, b25_FD9A_5, b25_FD9A_9, b25_FD9A_10, b25_FD9A_13, b25_FD9A_14;
extern bit b25_FD9E_8, b25_FD9E_9, b25_FD9E_10, b25_FD9E_11;
extern bit b25_FDA0_8, b25_FDA0_9, b25_FDA0_10, b25_FDA0_11;
extern bit b25_FDA2_8, b25_FDA2_9, b25_FDA2_10, b25_FDA2_11;
extern bit b25_FDA6_0, b25_FDA6_1, b25_FDA6_2, b25_FDA6_4, b25_FDA6_5, b25_FDA6_6;
extern bit b25_FDA6_9, b25_FDA6_10, b25_FDA6_13, b25_FDA6_14, b25_FDA6_15;
extern bit b25_FDA8_0, b25_FDA8_1, b25_FDA8_2, b25_FDA8_4, b25_FDA8_5, b25_FDA8_6;
extern bit b25_FDA8_9, b25_FDA8_10, b25_FDA8_13, b25_FDA8_14, b25_FDA8_15;
extern bit b25_FDAA_0, b25_FDAA_1, b25_FDAA_4, b25_FDAA_5, b25_FDAA_9, b25_FDAA_10, b25_FDAA_13, b25_FDAA_14;

#define DOUT25_3(cnt, b1, b2, b3, rec, def, p1, p2, flg, mw, msk) \
    if ((cnt) == 0) { \
        if (b1) v_C62E = 1; \
        else if (b2) v_C62E = 2; \
        else if (b3) v_C62E = 4; \
        f_2490E(rec, def, p1, p2); \
        (flg) = b_FD82_6; \
        if ((rec)[10] & 0x20) (mw) &= (msk); \
    } else { \
        (cnt)--; \
    }

#define DOUT25_4(cnt, en, b1, b2, rec, def, p1, p2, flg, mw, msk, lat) \
    if ((cnt) == 0) { \
        if (en) { \
            if (b1) { \
                v_C62E = 1; \
                f_2490E(rec, def, p1, p2); \
                (flg) = b_FD82_6; \
                if ((rec)[10] & 0x20) (mw) &= (msk); \
                (lat) = 1; \
            } else if ((rec)[0] & 1) { \
                f_2490E(rec, def, p1, p2); \
                (flg) = b_FD82_6; \
                if ((rec)[10] & 0x20) (mw) &= (msk); \
            } \
        } else if (b2) { \
            v_C62E = 2; \
            f_2490E(rec, def, p1, p2); \
            (flg) = b_FD82_6; \
            if ((rec)[10] & 0x20) (mw) &= (msk); \
        } else if ((rec)[0] & 2) { \
            f_2490E(rec, def, p1, p2); \
            (flg) = b_FD82_6; \
            if ((rec)[10] & 0x20) (mw) &= (msk); \
        } \
    } else { \
        (cnt)--; \
    }

void f_18B50(void) /* 011025: 0x18B50 */
{
    if (b25_FD1A_9) {
        if (b25_FD34_3 && b_FD0C_6) {
            DOUT25_3(v_D355, b25_FD9E_11, b25_FDA0_11, b25_FDA2_11,
                     v25_CE12, c25_52284, c25_481B7, c25_481FA, b25_FD7A_3, w25_D494, 0xFFF7)
            if (b25_FD18_8 || b25_FD18_10) {
                DOUT25_3(v_D351, b25_FD9E_10, b25_FDA0_10, b25_FDA2_10,
                         v25_CE2A, c25_522A4, c25_481B7, c25_481FA, b25_FD7A_5, w25_D494, 0xFFDF)
            }
            if (b25_FD06_1 && (b25_FD18_9 || b25_FD18_10)) {
                DOUT25_3(v_D354, b25_FD9E_9, b25_FDA0_9, b25_FDA2_9,
                         v25_CE42, c25_522C4, c25_481B8, c25_481FB, b25_FD7A_7, w25_D494, 0xFF7F)
                if (b25_FD18_10) {
                    DOUT25_3(v_D350, b25_FD9E_8, b25_FDA0_8, b25_FDA2_8,
                             v25_CE5A, c25_522E4, c25_481B8, c25_481FB, b25_FD7A_9, w25_D494, 0xFDFF)
                }
            }
        } else if (b25_FD18_6 && b_FD0C_6) {
            if (v_C1C5 <= 10) {
                v_C1C5++;
                if (!b25_FD9E_11 && !b25_FDA0_11 && !b25_FDA2_11)
                    v_C1C6++;
                if (b25_FD18_8 && !b25_FD9E_10 && !b25_FDA0_10 && !b25_FDA2_10)
                    v_C1C7++;
                if (b25_FD18_7 && v_C1C6 >= 7) {
                    b25_FD34_3 = 1;
                    v_E516 = 1;
                    b25_FD18_6 = 0;
                } else if (b25_FD18_8 && (v_C1C6 >= 7 || v_C1C7 >= 7)) {
                    b25_FD34_3 = 1;
                    v_E516 = 2;
                    b25_FD18_6 = 0;
                }
            } else {
                b25_FD18_6 = 0;
                b25_FD34_3 = 0;
                v_E516 = 0;
                b25_FD18_7 = 0;
                b25_FD18_8 = 0;
            }
        } else {
            if (v_D355 <= 2) v_D355 = 2;
            if (v_D351 <= 2) v_D351 = 2;
            if (v_D354 <= 2) v_D354 = 2;
            if (v_D350 <= 2) v_D350 = 2;
        }

        DOUT25_4(v_D35C, b25_FD9A_5, b25_FDA6_5, b25_FDA8_5,
                 v25_D2AA, c25_528A4, c_481A0, c_481E5, b25_FD86_5, w25_D4A0, 0xFFDF, b25_FDAA_5)

        b25_FDA6_2 |= b25_FDA6_6;
        b25_FDA8_2 |= b25_FDA8_6;
        if (v_D359 == 0) {
            if (b25_FDA6_2) v_C62E = 1;
            else if (b25_FDA8_2) v_C62E = 2;
            f_2490E(v25_D2B6, c25_528B4, c_481A7, c_481EC);
            b25_FD86_6 = b_FD82_6;
            if (v25_D2B6[10] & 0x20) w25_D4A0 &= 0xFFBF;
        } else {
            v_D359--;
        }

        if (b_FD04_1) {
            DOUT25_4(v_D361, b25_FD9A_14, b25_FDA6_14, b25_FDA8_14,
                     v25_D0A6, c25_525F4, c_4819A, c_481DD, b25_FD80_10, w25_D49A, 0xFBFF, b25_FDAA_14)
        }

        DOUT25_4(v_D363, b25_FD9A_13, b25_FDA6_13, b25_FDA8_13,
                 v25_D052, c25_52584, c25_481CB, c25_4820F, b25_FD80_3, w25_D49A, 0xFFF7, b25_FDAA_13)
        b25_FDA8_13 = 0;
        b25_FDA6_13 = 0;

        if (b25_FD34_4) {
            DOUT25_4(v_D35B, b25_FD9A_1, b25_FDA6_1, b25_FDA8_1,
                     v25_D046, c25_52574, c25_481CA, c25_4820E, b25_FD80_2, w25_D49A, 0xFFFB, b25_FDAA_1)
        }

        DOUT25_4(v_D35E, b25_FD9A_4, b25_FDA6_4, b25_FDA8_4,
                 v25_D172, c25_52704, c25_481CE, c25_48212, b25_FD82_11, w25_D49C, 0xF7FF, b25_FDAA_4)

        DOUT25_4(v_D362, b25_FD9A_9, b25_FDA6_9, b25_FDA8_9,
                 v25_D166, c25_526F4, c25_481CF, c25_48213, b25_FD82_10, w25_D49C, 0xFBFF, b25_FDAA_9)

        if (b_FD04_0) {
            if (b25_FD12_8 && b_FD16_14) {
                if (v_D35F == 0) {
                    if (b25_FDA6_15 || b25_FDA8_15)
                        v_C62E = 1;
                    f_2490E(v25_D29E, c25_52894, c_481A1, c_481E6);
                    b25_FD86_4 = b_FD82_6;
                    if (!(v25_D29E[10] & 0x20))
                        goto done_d35f_25;
                } else {
                    v_D35F--;
                    goto done_d35f_25;
                }
                w25_D4A0 &= 0xFFEF;
            }
        done_d35f_25:
            b25_FD12_8 = 1;
        }

        DOUT25_4(v_D360, b25_FD9A_10, b25_FDA6_10, b25_FDA8_10,
                 v25_D2F2, c25_52904, c_481A9, c_481EF, b25_FD86_11, w25_D4A0, 0xF7FF, b25_FDAA_10)

        if (b_FD04_2) {
            if (v_D35D == 0) {
                if (b25_FD9A_0) {
                    if (b25_FDA8_0) {
                        v_C62E = 2;
                        f_2490E(v25_D36A, c25_529A4, c_481DA, c_48224);
                        b25_FD88_5 = b_FD82_6;
                        if (v25_D36A[10] & 0x20) w25_D4A2 &= 0xFFDF;
                    } else if (v25_D36A[0] & 2) {
                        f_2490E(v25_D36A, c25_529A4, c_481DA, c_48224);
                        b25_FD88_5 = b_FD82_6;
                        if (v25_D36A[10] & 0x20) w25_D4A2 &= 0xFFDF;
                    }
                } else if (b25_FDA6_0) {
                    v_C62E = 1;
                    f_2490E(v25_D36A, c25_529A4, c_481DA, c_48224);
                    b25_FD88_5 = b_FD82_6;
                    if (v25_D36A[10] & 0x20) w25_D4A2 &= 0xFFDF;
                    b25_FDAA_0 = 1;
                } else if (v25_D36A[0] & 1) {
                    f_2490E(v25_D36A, c25_529A4, c_481DA, c_48224);
                    b25_FD88_5 = b_FD82_6;
                    if (v25_D36A[10] & 0x20) w25_D4A2 &= 0xFFDF;
                }
            } else {
                v_D35D--;
            }
        }
    }

    b25_FDA2_11 = 0; b25_FDA0_11 = 0; b25_FD9E_11 = 0;
    b25_FDA2_10 = 0; b25_FDA0_10 = 0; b25_FD9E_10 = 0;
    b25_FDA2_9 = 0;  b25_FDA0_9 = 0;  b25_FD9E_9 = 0;
    b25_FDA2_8 = 0;  b25_FDA0_8 = 0;  b25_FD9E_8 = 0;
    b25_FDA8_5 = 0;  b25_FDA6_5 = 0;
    b25_FDA8_2 = 0;  b25_FDA6_2 = 0;
    b25_FDA8_6 = 0;  b25_FDA6_6 = 0;
    b25_FDA8_14 = 0; b25_FDA6_14 = 0;
    b25_FDA8_1 = 0;  b25_FDA6_1 = 0;
    b25_FDA8_4 = 0;  b25_FDA6_4 = 0;
    b25_FDA8_9 = 0;  b25_FDA6_9 = 0;
    b25_FDA8_15 = 0; b25_FDA6_15 = 0;
    b25_FDA8_10 = 0; b25_FDA6_10 = 0;
    b25_FDA8_0 = 0;  b25_FDA6_0 = 0;
    v_C179 = 0x13;
}
#endif
