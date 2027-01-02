/*
 * ee_tps_load.c - MS42 EEPROM throttle/pedal adaptation loader (f_3871A)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
extern far_uint8 *fp_F94A;
#define REC_PTR fp_F94A
#define EE_TPS_OFF 0
#else
extern far_uint8 *fv_0F94A;
#define REC_PTR fv_0F94A
#define EE_TPS_OFF 2
#endif

extern uint8  v_E0ED, v_E0FF;
extern volatile uint16 w_E0C0, w_E0C2, w_E0E2, w_E0E4, w_E0FE;
extern uint16 w_E0C4, w_E0C6, w_E0EC;
extern uint16 w_FCA0, w_FCA4;
extern uint16 c_48490, c_486B0, c_486B2, c_48704, c_48706, c_4870A;

extern bit b_FD12_7, b_FD18_8, b_FD18_10, b_FD5C_15;

extern uint16 crc16_far(const far_uint8 *p, uint16 len);    /* 0110C6: 0x75DB2 */
extern uint16 f_60536(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern uint16 f_60174(uint16 a, sint16 b);

/* Load and range-check persisted throttle/pedal adaptation stops from EEPROM;
 * fall back to ADC-derived initialization when invalid. */
void f_3871A(void) /* 0110C6: 0x3871A */
{
    sint16 diff;
    uint8  flg;

    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[0x37 - (EE_TPS_OFF >> 1)] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + (0x62 - EE_TPS_OFF)), 12)) {
        w_E0C0 = ((far_uint16 *)REC_PTR)[0x33 - (EE_TPS_OFF >> 1)];
        if (w_E0C0 >= c_48706 && w_E0C0 <= c_48704) {
            w_E0C2 = ((far_uint16 *)REC_PTR)[0x34 - (EE_TPS_OFF >> 1)];
            if (w_E0C2 >= c_48706 && w_E0C2 <= c_48704) {
                w_E0E2 = ((far_uint16 *)REC_PTR)[0x31 - (EE_TPS_OFF >> 1)];
                if (w_E0E2 >= c_486B2 && w_E0E2 <= c_486B0) {
                    w_E0E4 = ((far_uint16 *)REC_PTR)[0x32 - (EE_TPS_OFF >> 1)];
                    if (w_E0E4 >= c_486B2 && w_E0E4 <= c_486B0) {
                        v_E0FF = REC_PTR[0x6B - EE_TPS_OFF];
                        v_E0ED = REC_PTR[0x6A - EE_TPS_OFF];
                        flg = REC_PTR[0x6C - EE_TPS_OFF];
                        if (flg != 0)
                            b_FD12_7 = 1;
                        b_FD5C_15 = 1;
                    }
                }
            }
        }
    }

    if (!b_FD5C_15) {
        w_E0C0 = c_48706;
        w_E0C2 = f_60536(w_FCA0 & 0x03FF, c_4870A);
        w_E0E2 = c_486B0;
        w_E0E4 = f_60536(w_FCA4 & 0x03FF, c_4870A);
        diff = f_601CC(w_E0C2, w_E0E4);
        if (w_E0E4 > c_486B0 && (w_E0C2 < c_48704 || diff < 0)) {
            w_E0E4 = c_486B0;
            w_E0C2 = f_60174(c_486B0, diff);
            if (w_E0C2 > c_48704)
                w_E0C2 = c_48704;
        } else if (w_E0C2 > c_48704) {
            w_E0C2 = c_48704;
            w_E0E4 = f_60174(c_48704, -diff);
            if (w_E0E4 > c_486B0)
                w_E0E4 = c_486B0;
        }
        if (w_E0C2 < c_48706)
            w_E0C2 = c_48706;
        if (w_E0E4 < c_486B2)
            w_E0E4 = c_486B2;
        w_E0FE = 0x7FFF;
        w_E0EC = c_48490;
    }

    w_E0C4 = w_E0C0;
    w_E0C6 = w_E0C2;
}
