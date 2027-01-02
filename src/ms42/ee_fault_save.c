/*
 * ee_fault_save.c - MS42 EEPROM fault memory record writer (f_24D6C)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
#define EE_FCNT_OFF   0x0084
#define EE_FLIST_OFF  0x0085
#define EE_FREC_OFF   0x008F
#define EE_FREC_SZ    11
#define EE_CD16_OFF   0x00FE
#define EE_E1DA_OFF   0x0100
#define EE_CRC_LEN    0x007E
#define EE_CRC_OFF    0x0102
#else
#define EE_FCNT_OFF   0x0082
#define EE_FLIST_OFF  0x0083
#define EE_FREC_OFF   0x008D
#define EE_FREC_SZ    12
#define EE_CD16_OFF   0x0106
#define EE_E1DA_OFF   0x0108
#define EE_CRC_LEN    0x0088
#define EE_CRC_OFF    0x010A
#endif

extern far_uint8 *fv_0F94A;

extern uint8  v_C62F;
extern uint8  v_C632[];
extern uint16 w_CD16;
extern uint8  v_CD18[];
extern uint16 w_E1DA;

extern uint16 crc16_far(const far_uint8 *p, uint16 len);    /* 0110C6: 0x75DB2 */
extern void   f_75DD0(huge_uint8 *dst, const void *src, uint16 len);

/* Persist active fault count, fault code list, fault records,
 * status words, and CRC16 into the current EEPROM record. */
void f_24D6C(void) /* 0110C6: 0x24D6C */
{
    uint8  b;
    uint16 crc;
    uint8  i;
    uint8 *p;

    if (v_C62F <= 10) {
        f_75DD0((huge_uint8 *)(fv_0F94A + EE_FCNT_OFF), &v_C62F, 1);
    } else {
        b = 10;
        f_75DD0((huge_uint8 *)(fv_0F94A + EE_FCNT_OFF), &b, 1);
    }

    for (i = 0; i < fv_0F94A[EE_FCNT_OFF]; i++) {
        f_75DD0((huge_uint8 *)(fv_0F94A + EE_FLIST_OFF + i), v_CD18 + i, 1);
        p = v_C632 + v_CD18[i] * 12;
        b = 0;
        do {
            f_75DD0((huge_uint8 *)(fv_0F94A + EE_FREC_OFF + (uint16)(b + i * EE_FREC_SZ)), p + (uint16)b, 1);
#if SW_GEN >= 0x0110AB
        } while ((sint16)(b = b + 1) < EE_FREC_SZ);
#else
            b++;
        } while (b < EE_FREC_SZ);
#endif
    }

    f_75DD0((huge_uint8 *)(fv_0F94A + EE_CD16_OFF), &w_CD16, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_E1DA_OFF), &w_E1DA, 2);
    crc = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + EE_FCNT_OFF), EE_CRC_LEN);
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_CRC_OFF), &crc, 2);
}
