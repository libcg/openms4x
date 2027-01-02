#include "ms42.h"

#if SW_GEN >= 0x0110AB
extern far_uint8 *fp_F94A;
#define EE_FP fp_F94A
#define EE_W_CRC 0x81
#define EE_W_CD16 0x7F
#define EE_W_E1DA 0x80
#define EE_OFF_CNT 0x84
#define EE_CRC_LEN 0x7E
#define EE_OFF_IDS 0x85
#define EE_OFF_DAT 0x8F
#define EE_REC_LEN 11
#else
extern far_uint8 *fv_0F94A;
#define EE_FP fv_0F94A
#define EE_W_CRC 0x85
#define EE_W_CD16 0x83
#define EE_W_E1DA 0x84
#define EE_OFF_CNT 0x82
#define EE_CRC_LEN 0x88
#define EE_OFF_IDS 0x83
#define EE_OFF_DAT 0x8D
#define EE_REC_LEN 12
#endif

extern uint16 crc16_far(const far_uint8 *p, uint16 n); /* 0110C6: 0x75DB2 */

extern bit b_FD18_8, b_FD18_10;
extern uint16 w_CD16, w_E1DA, w_CF04;
extern uint8 v_C62F, v_C630;
extern uint8 v_CD18[], v_CDAB[];
extern uint8 v_C632[];
extern uint16 w_FD84[];

void f_24BF6(void) /* 0110C6: 0x24BF6 */
{
    uint16 i;
    uint8 *dst;
    uint8 j;

    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)EE_FP)[EE_W_CRC] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(EE_FP + EE_OFF_CNT), EE_CRC_LEN)) {
        w_CD16 = ((far_uint16 *)EE_FP)[EE_W_CD16];
        w_E1DA = ((far_uint16 *)EE_FP)[EE_W_E1DA];
        if (EE_FP[EE_OFF_CNT] <= 0x0A) {
            v_C62F = EE_FP[EE_OFF_CNT];
            v_C630 = EE_FP[EE_OFF_CNT];
        } else {
            v_C62F = 0x0A;
            v_C630 = 0x0A;
        }
        for (i = 0; i < EE_FP[EE_OFF_CNT]; i++) {
            v_CD18[i] = (EE_FP + EE_OFF_IDS)[i];
            v_CDAB[i] = (EE_FP + EE_OFF_IDS)[i];
            dst = v_C632 + v_CD18[i] * 12;
            j = 0;
            do {
                dst[j] = (EE_FP + EE_OFF_DAT)[(uint16)(j + i * EE_REC_LEN)];
                j++;
#if SW_GEN >= 0x0110AB
            } while ((sint16)j < EE_REC_LEN);
#else
            } while (j < EE_REC_LEN);
#endif
            if (*dst & 0x40) {
                j = v_CD18[i];
                *(w_FD84 + (j >> 4)) |= (uint16)(1 << (j & 0x0F));
            }
        }
    } else {
        w_CD16 = w_CF04;
    }
}
