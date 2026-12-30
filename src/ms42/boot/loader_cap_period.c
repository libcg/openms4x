/* loader_cap_period.c - MS42 boot loader CAPCOM/GPT period measurement (08A72). */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 T78CON_FF20, T3CON_FF42, T2CON_FF40, T2_FE40, T3_FE42, T4CON_FF44;
extern volatile uint16 T5CON_FF46, T5_FE46, T6CON_FF48, T6_FE48, T01CON_FF50, T0REL_FE54, T0_FE50;
extern volatile uint16 T8_F052;
extern volatile uint16 CC0IC_FF78, CRIC_FF6A, T0IC_FF9C, T2IC_FF60, T3IC_FF62;
extern volatile uint16 PECC4_FEC8, PECC5_FECA, PECC6_FECC;
extern volatile uint16 *volatile SRCP4_FCF0, *volatile DSTP4_FCF2, *volatile SRCP5_FCF4, *volatile DSTP5_FCF6;
extern volatile uint16 *volatile SRCP6_FCF8, *volatile DSTP6_FCFA;
extern volatile uint16 P2_FFC0, P3_FFC4, P8_FFD4, P1H_FF06, P7_FFD0, P5_FFA2, ONES_FF1E, CCM4_FF22;
extern volatile bit T5CON_FF46_7, T6CON_FF48_7, T3CON_FF42_6, T3CON_FF42_7;
extern volatile bit T8IC_F17C_7;

extern _near uint16 w_49800;                            /* 0110C6: 0x49800 */
extern _near uint8 ldr_tx_len;                          /* 0110C6: 0x48300 */
extern _near uint8 ldr_tx_data[];                       /* 0110C6: 0x48303 */
extern uint16 ldr_cap_buf[];                            /* 0110C6: 0xF600 */
#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
extern volatile uint16 *const ldr_cap_ic_E50A[];        /* 0110C6: 0xE50A */
#else
extern struct { uint16 pad; volatile uint16 *ic[1]; } ldr_cap_ic_E50A_s; /* 0110C6: 0xE508 */
#define ldr_cap_ic_E50A ldr_cap_ic_E50A_s.ic
#endif

void ldr_capcom_period_meas(uint16 ch) /* 0110C6: 0x08A72 */
{
    volatile uint16 *ctl;
    sint16 level;
    volatile uint16 *ic;
    sint16 n;

    _bfld(T78CON_FF20, 0xFF00, 0x4000);
    T78CON_FF20 |= w_49800 << 8;
    T3CON_FF42 = w_49800;
    T2CON_FF40 = 0x0027;
    T2_FE40 = 0;
    T5CON_FF46 = 0x00C8;
    T5_FE46 = 0;
    T6CON_FF48 = 0x00C8;
    T6_FE48 = 0;
    if (ch < 0x20) {
        ic = &CC0IC_FF78;
        ctl = &T01CON_FF50 + 1;
        level = P2_FFC0;
        if (ch >= 0x10) {
            ic = (volatile uint16 *)0xF140;
            if (ch >= 0x1D)
                ic = ldr_cap_ic_E50A[ch];
            ctl = &CCM4_FF22 - 4;
            level = P8_FFD4;
            if (ch >= 0x18)
                level = P1H_FF06 << 4;
            if (ch >= 0x1C)
                level = P7_FFD0 << 8;
        }
        ic += ch;
        ctl += ch >> 2;
        level >>= ch;
        ch <<= 2;
        *ctl &= _rol(0xFFF0, ch);
    } else if (ch == 0x20) {
        ic = &CRIC_FF6A;
        ctl = &T5CON_FF46;
        ch = 12;
        level = P3_FFC4 >> 2;
    } else if (ch == 0x21) {
        ic = &T0IC_FF9C;
        ctl = &T01CON_FF50;
        ch = 0;
        level = P3_FFC4;
        _bfld(T01CON_FF50, 0xFF, 0x48);
        T0REL_FE54 = 0xFFFF;
        T0_FE50 = 0xFFFF;
    } else {
        ic = &T2IC_FF60 - 0x22 + ch;
        ctl = &T2CON_FF40 - 0x22 + ch;
        level = P3_FFC4 >> (0x29 - ch);
        if (ch == 0x22) {
            T2CON_FF40 = 0x0020;
            T2_FE40 = 0xFFFF;
        }
        if (ch == 0x23)
            T3CON_FF42 = 0x00C8;
        T4CON_FF44 = 0x0028;
        if (ch >= 0x25)
            level = P5_FFA2 >> (0x32 - ch);
        ch = 0;
    }
    n = 0;
    do {
        ldr_cap_buf[n] = (((1 & n) + 1) << ch) | *ctl;
        T5CON_FF46_7 ^= 1;
        T6CON_FF48_7 ^= 1;
    } while (n++ < 5);
    ldr_cap_buf[6] = *ctl;
    SRCP4_FCF0 = &ONES_FF1E;
    DSTP4_FCF2 = &T3_FE42;
    PECC4_FEC8 = 0x00FF;
    *ic = 0x007C;
    SRCP5_FCF4 = &T8_F052;
    DSTP5_FCF6 = ldr_cap_buf + 0;
    PECC5_FECA = 0x02FF;
    T3IC_FF62 = 0x007D;
    SRCP6_FCF8 = ldr_cap_buf + 1;
    DSTP6_FCFA = ctl;
    PECC6_FECC = 0x04FF;
    T2IC_FF60 = 0x007E;
    T8_F052 = 0;
    T8IC_F17C_7 = 0;
    T3_FE42 = 0;
    T3CON_FF42_6 = 1;
    *ctl = ldr_cap_buf[0];
    do {
        _srvwdt();
    } while (DSTP5_FCF6 < ldr_cap_buf + 6 && (!T8IC_F17C_7 || !T3CON_FF42_7) && T3_FE42 + 1 < 0xFF00);
    *ic = 0;
    T2IC_FF60 = 0;
    T3IC_FF62 = 0;
    T6CON_FF48 = 0x80C0;
    T6_FE48 = 0;
    ch = -(1 & level);
    if (DSTP5_FCF6 >= ldr_cap_buf + 6) {
        ch = ldr_cap_buf[5] - ldr_cap_buf[4];
        ch = (uint16)(((uint32)(uint16)(0x0064 << w_49800) * ch) / 0x00C8U);
    }
    ldr_tx_len = 5;
    ldr_tx_data[0] = ch >> 8;
    ldr_tx_data[1] = ch;
}
