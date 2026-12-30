/*
 * ee_knock_save.c - MS42 EEPROM knock adaptation table writer (f_2FCEA)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
#define KNOCK_EE_OFF 0x18
#else
#define KNOCK_EE_OFF 0x16
#endif

extern far_uint8 *fv_0F94A;
extern uint8  v_C486[];
extern uint16 w_FA98;
extern uint8  v_CAFC;
extern const uint8 c_4843C;
extern bit b_FD58_13;

extern uint16 crc16_far(const far_uint8 *p, uint16 len);            /* 0110C6: 0x75DB2 */
extern void   f_75DD0(far_uint8 *dst, const void *src, uint16 n);  /* 0110C6: 0x75DD0 */

/* Average the 6-cylinder knock adaptation map across cylinders, clamp to 0x80,
 * write the 64-byte table + w_FA98 + CRC16 into the active EEPROM record. */
void f_2FCEA(void) /* 0110C6: 0x2FCEA */
{
    uint16 sum, crc;
    uint16 cyl;
    uint8 i;

    for (i = 0; i < 64; i++) {
        sum = 0;
        for (cyl = 0; cyl < 6; cyl++)
            sum += v_C486[i + (cyl << 6)];
        sum /= 6;
        if (b_FD58_13)
            sum += c_4843C;
        if (sum > 0x80) {
            sum = 0x80;
            f_75DD0((huge_uint8 *)((far_uint8 *)(fv_0F94A + KNOCK_EE_OFF) + i), &sum, 1);
        } else {
            f_75DD0((huge_uint8 *)((far_uint8 *)(fv_0F94A + KNOCK_EE_OFF) + i), &sum, 1);
        }
    }
#if SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + (KNOCK_EE_OFF + 0x40)), &w_FA98, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + (KNOCK_EE_OFF + 0x40)), &v_CAFC, 1);
#endif
    crc = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + KNOCK_EE_OFF), 0x42);
    f_75DD0((huge_uint8 *)(fv_0F94A + (KNOCK_EE_OFF + 0x42)), &crc, 2);
}
