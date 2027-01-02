/*
 * ee_adapt_load.c - MS42 EEPROM adaptation parameter loader (f_1F04A)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
extern far_uint8 *fp_F94A;
#define REC_PTR   fp_F94A
#define ADAPT_OFF 0x10E
#else
extern far_uint8 *fv_0F94A;
#define REC_PTR   fv_0F94A
#define ADAPT_OFF 0x116
#endif

extern uint16 w_E2F2, w_E2F8, w_E2FA, w_E2FC, w_E2FE, w_E300;
extern uint16 c_48658;

extern bit b_FD18_8, b_FD18_10, b_FD7E_1;

extern uint16 crc16_far(const far_uint8 *p, uint16 len);    /* 0110C6: 0x75DB2 */

/* Restore persisted adaptation words and status bit from EEPROM when the
 * CRC16 validates; otherwise initialize w_E2F2 from c_48658 * 24. */
void f_1F04A(void) /* 0110C6: 0x1F04A */
{
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x1E) >> 1] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + ADAPT_OFF), 0x1E)) {
        w_E2F8 = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x10) >> 1];
        w_E2FA = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x12) >> 1];
        w_E2FC = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x14) >> 1];
        w_E2FE = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x16) >> 1];
        w_E300 = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x18) >> 1];
        w_E2F2 = ((far_uint16 *)REC_PTR)[(ADAPT_OFF + 0x1A) >> 1];
        if (REC_PTR[ADAPT_OFF + 0x1C] == 0)
            b_FD7E_1 = 0;
        else
            b_FD7E_1 = 1;
        return;
    }

    w_E2F2 = c_48658 * 24;
}
