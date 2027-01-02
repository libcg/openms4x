/* loader_blocks.c - MS42 boot loader service blocks. */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 T01CON_FF50, T0_FE50, CC0_FE80, T78CON_FF20, T7_F050, CC16_FE60;
extern bit PSW_FF10_1;
#define PSW_C           PSW_FF10_1      /* carry of the operation before it */

extern _near uint8 ldr_rx_addr_hi;            /* 0110C6: 0x48203 */
extern _near uint8 ldr_status;                /* 0110C6: 0x48302 */
extern _near uint16 ldr_pwm_high;             /* 0110C6: 0x49800 */
extern _near uint16 ldr_pwm_low;              /* 0110C6: 0x49802 */
extern _near uint16 * volatile ldr_pwm_ctl;             /* 0110C6: 0x4980E */
extern _near volatile uint16 ldr_pwm_mask;             /* 0110C6: 0x49810 */

struct capcom_ctl {                     /* timer control and compare mode registers of one CAPCOM unit */
    uint16 tcon;                        /* T01CON / T78CON */
    uint16 ccm[4];                      /* CCM0-3 / CCM4-7: 4 bits per channel */
};
struct capcom_timer {                   /* the unit's first timer */
    uint16 t;                           /* T0 / T7 */
    uint16 t_second;                    /* T1 / T8 */
    uint16 rel;                         /* T0REL / T7REL */
};

/* CAPCOM pin: compare channel in double-register mode on T0 (CAPCOM1) or T7 (CAPCOM2) */
void n_08DFA(void) /* 0110C6: 0x08DFA */
{
    uint16 ch;
    volatile struct capcom_ctl *ctl = (volatile struct capcom_ctl *)&T01CON_FF50;
    volatile struct capcom_timer *tmr = (volatile struct capcom_timer *)&T0_FE50;
    volatile uint16 *cc = &CC0_FE80;
    uint16 period;
    ch = ldr_rx_addr_hi & 0x1F;
    if (ch >= 0x10) {
        ctl = (volatile struct capcom_ctl *)&T78CON_FF20;
        tmr = (volatile struct capcom_timer *)&T7_F050;
        cc = &CC16_FE60;
        ch ^= 0x18;
    }
    cc += ch;
    ch <<= 2;
    ctl->tcon &= 0xFF00;
    ldr_pwm_ctl = &ctl->ccm[ch >> 4];
    ldr_pwm_mask = _rol(0xFFF0, ch);
    *ldr_pwm_ctl &= ldr_pwm_mask;
    period = ldr_pwm_high + ldr_pwm_low;
    if (PSW_C) {
        ldr_status = 0xB0;
    } else {
        tmr->rel = -period;
        tmr->t = ~ldr_pwm_high;
        *cc = -ldr_pwm_high;
        *ldr_pwm_ctl |= 7 << ch;
        ctl->tcon |= 0x41;
    }
}

extern volatile uint16 MDH_FE0C;
extern _near uint8 ldr_rx_len[];          /* 0110C6: 0x48200 */
extern _near uint16 ldr_rx_word2;       /* 0110C6: 0x48204 */
extern _near uint16 ldr_baud_reload;    /* 0110C6: 0x48402 */
extern _near uint16 ldr_baud_div;       /* 0110C6: 0x48404 */

/* baud rate reload values for the two ASC0 baud modes, from the requested rate */
void n_08402(void) /* 0110C6: 0x08402 */
{
    uint16 baud, r2, r1, q1, q2, *p;
    if (ldr_rx_len[0] != 8) {
        ldr_status = 0xB3;
        return;
    }
    p = &ldr_rx_word2;
    baud = _rol(*p, 8);
    if (baud > 0xC350 || baud <= 6) {
        ldr_status = 0xB0;
        return;
    }
    q1 = 0xC350U / baud - 1;
    r1 = MDH_FE0C;
    q2 = 0x8235U / baud - 1;
    r2 = MDH_FE0C;
    if (r1 > (baud >> 1)) {
        q1++;
        r1 = baud - r1;
    }
    if (r2 > (baud >> 1)) {
        q2++;
        r2 = baud - r2;
    }
    ldr_baud_reload = q1;
    ldr_baud_div = 0;
    if (r1 > (r2 >> 1) + r2) {
        ldr_baud_reload = q2;
        ldr_baud_div++;
    }
}

extern bit PSW_FF10_6;
#define PSW_USR0        PSW_FF10_6      /* general flag in PSW */
extern volatile uint16 PWMCON0_FF30, PWMCON1_FF32, PT0_F030[], PP0_F038[], PW0_FE30[];

/* PWM pin: channel request byte 3 & 3, in edge-aligned mode at fCPU or burst mode at fCPU/64 for long periods */
void n_08EA4(void) /* 0110C6: 0x08EA4 */
{
    uint16 ch = ldr_rx_addr_hi & 3;
    uint16 period;
    uint16 high;
    uint16 mode;
    PWMCON0_FF30 &= _rol(0xFEEE, ch);
    high = ldr_pwm_high;
    period = ldr_pwm_low;
    period += high;
    PSW_USR0 = PSW_C;
    if (period < 0x1000 && !PSW_USR0) {
        mode = 1;
        high <<= 4;
        period <<= 4;
    } else {
        mode = 0x11;
        high >>= 2;
        period >>= 2;
        if (PSW_USR0)
            period += 0x4000;
    }
    mode <<= ch;
    PP0_F038[ch] = period - 1;
    PW0_FE30[ch] = high;
    PT0_F030[ch] = 0;
    PWMCON0_FF30 |= mode;
    PWMCON1_FF32 |= 1 << ch;
    ldr_pwm_ctl = &PWMCON1_FF32;
    ldr_pwm_mask = _rol(0xFFFE, ch);
}

extern _near uint8 ldr_rx_b3;           /* 0110C6: 0x48203 */
extern _near uint8 ldr_rx_b4;           /* 0110C6: 0x48204 */
extern _near uint8 ldr_rx_data[];       /* 0110C6: 0x48205 */
extern uint8 ldr_ssc_data[];            /* 0110C6: 0xF602 */
extern uint8 ldr_ram[];                 /* 0110C6: 0xE000 */
extern uint16 ldr_ram_word_96;          /* 0110C6: 0xE096 */
extern uint16 ldr_ssc_word;             /* 0110C6: 0xF600 */

/* write a word-aligned block from the request into loader RAM */
void n_0B3D8(void) /* 0110C6: 0x0B3D8 */
{
    uint16 a;
    sint16 n;
    const uint8 *s;
    n = ldr_rx_len[0] - 5;
    if (n < 2 || (1 & n)) {
        ldr_status = 0xB3;
        return;
    }
    a = (ldr_rx_b3 << 8) | ldr_rx_b4;
    if ((1 & a) || n + a > 0x0800) {
        ldr_status = 0xB0;
        return;
    }
    s = ldr_rx_data;
    do {
        if (a < 0x0096)
            ldr_ssc_data[a] = *s++;
        else
            ldr_ram[a] = *s++;
        a++;
        n--;
    } while (n);
    ldr_ssc_word = ldr_ram_word_96;
}

extern _near uint8 ldr_routine;         /* 0110C6: 0x48202 */
extern _near uint8 ldr_tx_data[];       /* 0110C6: 0x48303 */
extern _near uint8 ldr_tx_len;          /* 0110C6: 0x48300 */
extern volatile uint16 ADCON_FFA0, ADDAT_FEA0;
extern bit ADCON_FFA0_8;
#define ADBSY           ADCON_FFA0_8

/* read one ADC channel, or all sixteen, into the reply */
void n_092F0(void) /* 0110C6: 0x092F0 */
{
    sint16 ch;
    uint8 *p;
    uint16 all;
    uint16 v;
    all = 1;
    ch = 0;
    if (ldr_rx_len[2] == 0x42) {
        all = 0;
        ch = ldr_rx_addr_hi;
    }
    if ((uint8)(4 - all) != ldr_rx_len[0]) {
        ldr_status = 0xB3;
        return;
    }
    if (ch > 16 - 1) {
        ldr_status = 0xB0;
        return;
    }
    p = ldr_tx_data;
    do {
        ADCON_FFA0 = 0x0080 | ch;
        while (ADBSY) ;
        v = ADDAT_FEA0;
        p[0] = (v >> 8) & 3;
        p[1] = v;
        p += 2;
        ldr_tx_len += 2;
    } while (ch++ < 16 - 1 && all);
}

/* expected value of a CAN module RAM byte in the loader RAM test */
uint8 n_0A73C(uint16 a, uint16 v) /* 0110C6: 0x0A73C */
{
    a &= 0xFF;
    if (a == 5)
        v &= 0x7F;
    if (a == 7)
        v |= 0x1F;
    if (v != 0x55) {
        if (a == 0xF0)
            v = 0x99;
        if (a == 0xF1)
            v = 0x59;
    }
    if ((0xFB & a) == 0x0B)
        v &= 0xF8;
    if (a >= 0x10) {
        a &= 0x0F;
        if (a <= 1 && v == 0xFF)
            v = 0xAA;
        if (a == 5)
            v &= 0xF8;
        if (a == 6)
            v &= 0xFC;
        if (a == 0x0F)
            v = 0xFF;
    }
    return v;
}

extern uint8 n_0E146(uint16 a, uint16 v); /* 0110C6: 0x0E146 */

/* write one CAN module RAM cell and check it and its address-line neighbours */
uint16 n_0A6A6(uint8 *p, uint8 v) /* 0110C6: 0x0A6A6 */
{
    uint16 m;
    uint8 *q;
    uint8 got;
    *p = v;
    got = *p;
    ldr_tx_len = 7;
    ldr_tx_data[0] = (uint16)p >> 8;
    ldr_tx_data[1] = (uint16)p;
    ldr_tx_data[2] = v;
    ldr_tx_data[3] = got;
    if (got != n_0E146((uint16)p, v)) {
        ldr_status = 0xB8;
        return 1;
    }
    m = 0x80;
    do {
        q = (uint8 *)((uint16)p ^ m);
        got = *q;
        if (q >= (uint8 *)0xEF04 && got != n_0E146((uint16)q, 0x55)) {
            ldr_status = 0xB7;
            ldr_tx_data[3] = got;
            m = 0;
        }
    } while (m >>= 1);
    if (ldr_status != 0xA0)
        return 1;
    return 0;
}

extern volatile uint16 T1_FE52, T3_FE42, T3CON_FF42;
extern volatile bit DP3_FFC6_6, DP3_FFC6_3, P3_FFC4_6;
extern void n_0E0A4(void);              /* 0110C6: 0x0E0A4 */
extern void n_0E0D4(uint8 *p);          /* 0110C6: 0x0E0D4 */

/* pulse width on port 3 pin 6, with ADC samples before and after */
void n_0866C(void) /* 0110C6: 0x0866C */
{
    uint16 t;
    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    DP3_FFC6_6 = 0;
    DP3_FFC6_3 = 1;
    T1_FE52 = 0;
    n_0E0A4();
    T3CON_FF42 = 0x005C;
    T3_FE42 = 0;
    do {
        _srvwdt();
    } while (!P3_FFC4_6 && T1_FE52 < 100);
    do {
        _srvwdt();
    } while (P3_FFC4_6 && T1_FE52 < 100);
    t = T3_FE42;
    ldr_tx_data[4] = t >> 8;
    ldr_tx_data[5] = t;
    n_0E0D4(&ldr_tx_data[0]);
    t = T1_FE52 + 2;
    while (t >= T1_FE52)
        ;
    n_0E0D4(&ldr_tx_data[2]);
    n_0E0A4();
    n_0E0D4(&ldr_tx_data[6]);
    if (T1_FE52 >= 100) {
        ldr_status = 0xF0;
        return;
    }
    ldr_tx_len = 11;
}

extern volatile uint16 T5CON_FF46, T6CON_FF48, T1REL_FE56, T0REL_FE54, T0_FE50, T2_FE40;
extern volatile uint16 T5_FE46, T6_FE48, T2CON_FF40, T4CON_FF44, CAPREL_FE4A;
extern volatile uint16 CC0IC_FF78, CRIC_FF6A, T0IC_FF9C, T2IC_FF60, T6IC_FF68, T1IC_FF9E;
extern volatile uint16 PECC4_FEC8, PECC5_FECA, PECC6_FECC;
extern volatile uint16 *volatile SRCP4_FCF0, *volatile DSTP4_FCF2, *volatile SRCP5_FCF4, *volatile DSTP5_FCF6;
extern volatile uint16 *volatile SRCP6_FCF8, *volatile DSTP6_FCFA;
extern volatile uint16 P2_FFC0, P3_FFC4, P8_FFD4, P1H_FF06, P7_FFD0, P5_FFA2, ONES_FF1E, CCM4_FF22;
extern volatile bit T5CON_FF46_6, T6CON_FF48_6, T6CON_FF48_15, T5IC_FF66_7;
/* The capture interrupt-control table (indexed by channel) and the capture
 * mode bytes keep their boot RAM addresses 0xE20C and 0xE24C in all four
 * versions. The program variables that sit at those addresses in 0110C6 move
 * in the older versions, so the older versions declare the tables at the
 * 0110C6 address that each version map carries to the boot address. */
#if SW_GEN >= 0x0110C6
extern volatile uint16 *const ldr_cap_ic_hi[];   /* 0110C6: 0xE20C */
extern const uint8 ldr_cap_modes[];              /* 0110C6: 0xE24C */
#elif SW_GEN >= 0x0110AB
extern volatile uint16 *const ldr_cap_ic_hi_ab[]; /* 0110C6: 0xE210 */
extern const uint8 ldr_cap_modes_ab[];            /* 0110C6: 0xE250 */
#define ldr_cap_ic_hi   ldr_cap_ic_hi_ab
#define ldr_cap_modes   ldr_cap_modes_ab
#else
extern volatile uint16 *const ldr_cap_ic_hi_25[]; /* 0110C6: 0xE39A */
extern const uint8 ldr_cap_modes_25[];            /* 0110C6: 0xE3DE */
#define ldr_cap_ic_hi   ldr_cap_ic_hi_25
#define ldr_cap_modes   ldr_cap_modes_25
#endif
extern uint16 ldr_cap_buf[];                     /* 0110C6: 0xF600 */

/* Loader capture measurement: high and low time of an input (CAPCOM channel
 * 0-0x17, 0x1C-0x1F, CAPREL 0x20, T0 0x21, T2-T6 0x22-0x26 except T5), with
 * the GPT2 timer prescale in pre. Counterpart of MS43 ldr_cap_measure. */
void n_0A00A(uint16 ch, uint16 pre) /* 0110C6: 0x0A00A */
{
    sint16 level;
    volatile uint16 *ctl;
    sint16 n;
    volatile uint16 *ic;
    T5CON_FF46 = pre;
    T5CON_FF46_6 = 1;
    T6CON_FF48 = pre;
    T1REL_FE56 = 0xFFFF;
    T1_FE52 = 0xFFFF;
    if (ch < 0x20) {
        ic = &CC0IC_FF78;
        ctl = &T01CON_FF50 + 1;
        level = P2_FFC0;
        if (ch >= 0x10) {
            ic = (volatile uint16 *)0xF140;
            if (ch >= 0x1D)
                ic = ldr_cap_ic_hi[ch];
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
        T2CON_FF40 = 0x28;
        if (ch == 0x23) {
            T2CON_FF40 = 0x27;
            T2_FE40 = 0;
            T3CON_FF42 = 0xC8;
            T3_FE42 = 0;
        }
        T4CON_FF44 = 0x28;
        if (ch == 0x26) {
            level = P5_FFA2 >> 12;
            T6CON_FF48 = 0x80C8;
            CAPREL_FE4A = 0;
        }
        ch = 0;
    }
    n = 0;
    do {
        ldr_cap_buf[n] = (ldr_cap_modes[n] << ch) | *ctl;
    } while (n++ < 3);
    SRCP4_FCF0 = &ONES_FF1E;
    DSTP4_FCF2 = &T6_FE48;
    PECC4_FEC8 = 0x00FF;
    *ic = 0x7C;
    SRCP5_FCF4 = &T5_FE46;
    DSTP5_FCF6 = ldr_cap_buf + 4;
    PECC5_FECA = 0x02FF;
    T6IC_FF68 = 0x7D;
    SRCP6_FCF8 = ldr_cap_buf + 1;
    DSTP6_FCFA = ctl;
    PECC6_FECC = 0x04FF;
    T1IC_FF9E = 0x7E;
    T5_FE46 = 0;
    T5IC_FF66_7 = 0;
    T6_FE48 = 0;
    T6CON_FF48_6 = 1;
    *ctl = ldr_cap_buf[0];
    do {
        _srvwdt();
    } while (DSTP5_FCF6 < ldr_cap_buf + 7 && T6_FE48 + 1 < 0xFF00 && (!T6CON_FF48_15 || !T5IC_FF66_7));
    *ic = 0;
    T6IC_FF68 = 0;
    T1IC_FF9E = 0;
    level &= 1;
    n = 1 - level;
    if (DSTP5_FCF6 >= ldr_cap_buf + 7) {
        level = ldr_cap_buf[5] - ldr_cap_buf[4];
        n = ldr_cap_buf[6] - ldr_cap_buf[5];
    }
    ldr_tx_len = 7;
    ldr_tx_data[0] = n >> 8;
    ldr_tx_data[1] = n;
    ldr_tx_data[2] = level >> 8;
    ldr_tx_data[3] = level;
    T6CON_FF48 = 0x80C0;
    CAPREL_FE4A = 0x0F9F;
    T6_FE48 = 0;
    T1REL_FE56 = 0;
}

struct ldr_port {
    volatile uint8 *lo;
    volatile uint8 *hi;
};
extern _near uint8 ldr_rx_data3;        /* 0110C6: 0x48203 */
/* The boot port table keeps its boot RAM address 0xE046 in all four versions.
 * The program variables at 0xE046 in 0110C6 move in 011025, so 011025 declares
 * the table at the 0110C6 address that its map carries to 0xE046. */
#if SW_GEN >= 0x0110AB
extern const struct ldr_port ldr_ports_E046[8]; /* 0110C6: 0xE046 */
#else
extern const struct ldr_port ldr_ports_25[8];   /* 0110C6: 0xC430 */
#define ldr_ports_E046 ldr_ports_25
#endif

/* Loader routine: read the two bytes of the port selected by the high nibble
 * of request byte 3 (counterpart of MS43 ldr_port_bytes_read). */
void n_093E2(void) /* 0110C6: 0x093E2 */
{
    uint16 n;
    if (ldr_rx_len[0] != 4) {
        ldr_status = 0xB3;
        return;
    }
    n = ldr_rx_data3;
    n >>= 4;
    if (n > 7) {
        ldr_status = 0xB0;
        return;
    }
    ldr_tx_len = 5;
    ldr_tx_data[0] = *ldr_ports_E046[n].hi;
    ldr_tx_data[1] = *ldr_ports_E046[n].lo;
}

/* Receive a telegram into the loader request buffer: its length byte, then that
 * many bytes and the checksum (XOR of all is 0) (counterpart of MS43 ldr_fl_rx). */
uint16 n_0AEF8(void) /* 0110C6: 0x0AEF8 */
{
    uint16 n;
    uint16 sum;
    n = 0;
    sum = 0;
    do {
        _srvwdt();
        if (S0RIR) {
            S0RIR = 0;
            sum ^= ldr_rx_len[n] = S0RBUF_FEB2;
            n++;
            T1_FE52 = 0;
        }
        if (n != 0 && T1_FE52 >= 0x14)
            return 0xB5;
        if (S0CON_FFB0 & 0x0700) {
            S0CON_FFB0 &= 0xF8FF;
            return 0xB4;
        }
    } while (n <= ldr_rx_len[0]);
    if (sum != 0)
        return 0xB2;
    if (n <= 3)
        return 0xB3;
    return 0xA0;
}

extern const uint8 ldr_pin_list[];      /* 0110C6: 0xE072 */
/* The port byte pointer table keeps its boot RAM address 0xE052 in all four
 * versions. The program variable at 0xE052 in 0110C6 moves in 011025, so
 * 011025 declares the table at the 0110C6 address that its map carries to
 * 0xE052. */
#if SW_GEN >= 0x0110AB
extern volatile uint8 *const ldr_port_bytes[]; /* 0110C6: 0xE052 */
#else
extern volatile uint8 *const ldr_port_bytes_25[]; /* 0110C6: 0xC432 */
#define ldr_port_bytes ldr_port_bytes_25
#endif

/* Loader routine: the pins of the pin list as a bit string (LSB first), one reply
 * byte per 8 pins (counterpart of MS43 ldr_pin_list_read). */
void n_0935E(void) /* 0110C6: 0x0935E */
{
    uint16 mask;
    const uint8 *pin;
    uint8 *out;
    uint16 n;
    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    pin = ldr_pin_list;
    out = ldr_tx_data;
    mask = 1;
    do {
        n = *pin++;
        if ((uint8)(_rol(0x0101, n) & *ldr_port_bytes[n >> 3]))
            *out |= mask;
        mask <<= 1;
        if (mask == 0x100) {
            mask = 1;
            out++;
            ldr_tx_len++;
        }
    } while (*pin);
}

extern volatile uint16 T3CON_FF42, T2CON_FF40, T4CON_FF44, T2_FE40, T4_FE44, T3_FE42;
extern bit T3CON_FF42_6;

/* P3.3: T3 toggles its output, reloaded from T2 (high time) and T4 (low time)
 * (counterpart of MS43 ldr_pwm_t3). */
void n_08F24(void) /* 0110C6: 0x08F24 */
{
    T3CON_FF42 = 0x0681;
    T2CON_FF40 = 0x0025;
    T4CON_FF44 = 0x0026;
    T2_FE40 = ldr_pwm_high - 1;
    T4_FE44 = ldr_pwm_low - 1;
    T3_FE42 = T2_FE40;
    T3CON_FF42_6 = 1;
    ldr_pwm_ctl = &T3CON_FF42;
    ldr_pwm_mask = 0;
}

struct ldr_part_text {
    uint8 c[12];
};
/* The part number keeps its boot RAM address 0xE02E in all four versions. The
 * program variable at 0xE02E in 0110C6 moves in 011025, so 011025 declares the
 * part number at the 0110C6 address that its map carries to 0xE02E. */
#if SW_GEN >= 0x0110AB
extern const uint8 ldr_part_number[];   /* 0110C6: 0xE02E */
#else
extern const uint8 ldr_part_number_25[]; /* 0110C6: 0xC433 */
#define ldr_part_number ldr_part_number_25
#endif

/* Loader routine 2: the software part number (counterpart of MS43
 * ldr_part_number_read). */
void n_0849E(void) /* 0110C6: 0x0849E */
{
    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    *(struct ldr_part_text *)ldr_tx_data = *(const struct ldr_part_text *)ldr_part_number;
    ldr_tx_len = 15;
}

extern uint8 ldr_reloc[];               /* 0110C6: 0xF698 */
/* The restore routine keeps its boot RAM addresses 0xE038 and 0xE05A in all
 * four versions. The program variables at those addresses in 0110C6 move in
 * 011025, so 011025 declares the routine at 0110C6 addresses that its map
 * carries to the boot addresses. */
#if SW_GEN >= 0x0110AB
extern void ldr_ram_restore(void);      /* 0110C6: 0xE038 */
extern void ldr_ram_restore_end(void);  /* 0110C6: 0xE05A */
#else
extern void ldr_ram_restore_25(void);   /* 0110C6: 0xC434 */
extern void ldr_ram_restore_end_25(void); /* 0110C6: 0xC2E2 */
#define ldr_ram_restore ldr_ram_restore_25
#define ldr_ram_restore_end ldr_ram_restore_end_25
#endif

/* Loader routine 121: once the SSC buffer word equals the loader RAM word at
 * 0x96, copy the restore routine out of loader RAM and run it there
 * (counterpart of MS43 ldr_loader_ram_exec). */
void n_0B440(void) /* 0110C6: 0x0B440 */
{
    if (ldr_cap_buf[0] != ldr_ram_word_96) {
        ldr_status = 0x90;
        return;
    }
    {
        uint8 *d = ldr_reloc;
        const uint8 *s = (const uint8 *)ldr_ram_restore;
        uint16 c = (uint16)ldr_ram_restore_end - (uint16)ldr_ram_restore;
        while (c--) {
            *d++ = *s++;
        }
    }
    ((void (*)(void))ldr_reloc)();
}

extern volatile uint16 SP_FE12;

/* Loader routine: copy the 0x96-byte shadow back into loader RAM and set
 * the stack pointer's target to the start of loader RAM (counterpart of
 * MS43 ldr_ram_restore). */
void n_0B478(void) /* 0110C6: 0x0B478 */
{
    {
        uint8 *d = ldr_ram;
        const uint8 *s = (const uint8 *)(ldr_cap_buf + 1);
        uint16 c = 0x96;
        while (c--)
            *d++ = *s++;
    }
    *(uint16 *)SP_FE12 = (uint16)ldr_ram;
}

/* Loader routine: write n words to flash memory with the bytes swapped.
 * An odd destination offset is rejected with 0xB7 (counterpart of MS43
 * ldr_fl_write_words). */
uint16 n_0B1D4(huge_uint16 *d, const uint16 *s, uint16 n) /* 0110C6: 0x0B1D4 */
{
    if (n != 0) {
        if (_sof(d) & 1)
            return 0xB7;
        do {
            *d++ = _rol(*s++, 8);
            n--;
        } while (n);
    }
    return 0xA0;
}

/* Stop timer 1 and clear its interrupt control (counterpart of MS43
 * timer1_init). */
_near void n_0109E(void) /* 0110C6: 0x0109E */
{
    T1REL_FE56 = 0;
    T1IC_FF9E = 0;
    T01CON_FF50 &= 0x00FF;
    T01CON_FF50 |= 0x4300;
}

/* Send the flash unlock sequence, then the command word if it is nonzero. */
void n_0AC98(uint16 cmd) /* 0110C6: 0x0AC98 */
{
    huge_uint16 *p = (huge_uint16 *)0x10AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x105554L = 0x55;
    if (cmd != 0)
        *p = cmd;
}

/* Send the flash unlock sequence, then the command word. */
void n_0ADCA(uint16 cmd) /* 0110C6: 0x0ADCA */
{
    huge_uint16 *p = (huge_uint16 *)0x10AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x105554L = 0x55;
    *p = cmd;
}

/* Send the flash unlock sequence, then the command word if it is nonzero. */
void n_0B2C4(uint16 cmd) /* 0110C6: 0x0B2C4 */
{
    huge_uint16 *p = (huge_uint16 *)0x10AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x105554L = 0x55;
    if (cmd != 0)
        *p = cmd;
}

extern volatile uint16 v_EF00, v_EF10, v_EF12, v_EF14, v_EF20, v_EF22, v_EF24;
extern volatile uint8 v_EF16, v_EF17[], v_EF26, v_EF27[];
extern const uint8 v_0E19E[][2];
extern const uint8 v_0E19C[][2];
extern void n_0E18C(uint16 code, uint16 obj);
extern void n_0E18A(uint16 code, uint16 obj);
extern void n_0E09A(sint16 n);          /* 0110C6: 0x0E09A */
extern _near uint8 ldr_tx_data[];       /* 0110C6: 0x48303 */

/* Send each of the eight patterns from message object 2 to object 1 and check the reception. */
void n_0A7B0(void) /* 0110C6: 0x0A7B0 */
{
    sint16 n;
    sint16 i;

    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    n_0E18C(0, 0);
    if (v_EF00 & 1) {
        n_0E18C(1, 0);
        return;
    }
    n = 0;
    do {
        v_EF16 = 4;
        v_EF10 = 0xFDBF;
        i = 0;
        do {
            v_EF27[i] = v_0E19E[n][1 & i];
        } while (i++ < 7);
        v_EF24 = _rol(n, 11);
        v_EF22 = 0;
        v_EF26 = 0x8C;
        v_EF20 = 0xEFBF;
        n_0E09A(n);
        v_EF10 = 0xFF7F;
        v_EF20 = 0xFF7F;
    } while (n++ < 7 && ldr_tx_data[0] == 0);
}

extern void n_0E098(sint16 n);          /* 0110C6: 0x0E098 */

void n_0A95E(void) /* 0110C6: 0x0A95E */
{
    sint16 n;
    sint16 i;

    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    n_0E18A(0, 0);
    if (v_EF00 & 1) {
        n_0E18A(1, 0);
        return;
    }
    n = 0;
    do {
        v_EF16 = 0;
        v_EF10 = 0xFDBF;
        i = 0;
        do {
            v_EF27[i] = v_0E19C[n][1 & i];
        } while (i++ < 7);
        v_EF24 = 0;
        v_EF22 = _ror(n, 3);
        v_EF26 = 0x88;
        v_EF20 = 0xEFBF;
        n_0E098(n);
        v_EF10 = 0xFF7F;
        v_EF20 = 0xFF7F;
    } while (n++ < 7 && ldr_tx_data[0] == 0);
}

/* Wait for message object 2 to finish sending pattern n and object 1 to receive it
 * with identifier n + 8, then compare the received data with the inverted pattern. */

void n_0A84A(sint16 n) /* 0110C6: 0x0A84A */
{
    sint16 i;

    T1_FE52 = 0;
    for (;;) {
        _srvwdt();
        if (v_EF20 & 0x1000)
            break;
        if (T1_FE52 > 0x32)
            break;
    }
    if (v_EF00 & 0x0700) {
        n_0E18C(4, n);
        return;
    }
    if (T1_FE52 > 0x32) {
        n_0E18C(2, n);
        return;
    }
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while ((v_EF10 & 0x0100) && T1_FE52 <= 0x32);
    if (v_EF00 & 0x0700) {
        n_0E18C(7, 8 + n);
        return;
    }
    if (T1_FE52 > 0x32) {
        n_0E18C(5, 8 + n);
        return;
    }
    if (_rol(8 + n, 11) != v_EF14) {
        n_0E18C(8, 8 + n);
        return;
    }
    if ((uint16)v_EF16 != 0x84) {
        n_0E18C(6, 8 + n);
        return;
    }
    i = 0;
    do {
        if (v_EF17[i] != (uint8)~v_0E19E[n][1 & i])
            n_0E18C(6, 8 + n);
    } while (i++ < 7);
}


void n_0A9F6(sint16 n) /* 0110C6: 0x0A9F6 */
{
    sint16 i;

    T1_FE52 = 0;
    for (;;) {
        _srvwdt();
        if (v_EF20 & 0x1000)
            break;
        if (T1_FE52 > 0x1F4)
            break;
    }
    if (v_EF00 & 0x0700) {
        n_0E18A(4, n);
        return;
    }
    if (T1_FE52 > 0x1F4) {
        n_0E18A(2, n);
        return;
    }
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while ((v_EF10 & 0x0100) && T1_FE52 <= 0x1F4);
    if (v_EF00 & 0x0700) {
        n_0E18A(7, 8 + n);
        return;
    }
    if (T1_FE52 > 0x1F4) {
        n_0E18A(5, 8 + n);
        return;
    }
    if (_ror(8 + n, 3) != v_EF12) {
        n_0E18A(8, 8 + n);
        return;
    }
    if ((uint16)v_EF16 != 0x80) {
        n_0E18A(6, 8 + n);
        return;
    }
    i = 0;
    do {
        if (v_EF17[i] != (uint8)~v_0E19C[n][1 & i])
            n_0E18A(6, 8 + n);
    } while (i++ < 7);
}

extern _near uint16 w_49800;              /* 0110C6: 0x49800 */
extern _near uint16 w_49802;              /* 0110C6: 0x49802 */
extern _near uint16 w_49804;              /* 0110C6: 0x49804 */
extern _near volatile uint16 w_49812;     /* 0110C6: 0x49812 */

/* PWM pin: channel request byte 3 & 3, scaled by the shift count at 0x1800 for long periods */
void n_089AE(void) /* 0110C6: 0x089AE */
{
    uint16 ch = ldr_rx_addr_hi & 3;
    uint16 mode;
    uint16 period;
    uint16 high;
    PWMCON0_FF30 &= _rol(0xFEEE, ch);
    high = w_49802;
    period = w_49804;
    period += high;
    PSW_USR0 = PSW_C;
    if (period < 0x2000 && !PSW_USR0) {
        mode = 1;
        high <<= 3;
        period <<= 3;
    } else {
        mode = 3 - w_49800;
        high >>= mode;
        period >>= mode;
        if (PSW_USR0)
            period += _ror(1, mode);
        mode = 0x11;
    }
    mode <<= ch;
    PP0_F038[ch] = period - 1;
    PW0_FE30[ch] = high;
    PT0_F030[ch] = 0;
    PWMCON0_FF30 |= mode;
    PWMCON1_FF32 |= 1 << ch;
    ldr_pwm_mask = (uint16)&PWMCON1_FF32;
    w_49812 = _rol(0xFFFE, ch);
}

extern volatile uint16 SSCCON_FFB2, S0BG_F0B4;
extern uint8 n_0E0BA(uint16 mask);       /* 0110C6: 0x0E0BA */
extern uint8 n_0E116(void);              /* 0110C6: 0x0E116 */
extern _near uint8 ldr_tx_len;           /* 0110C6: 0x48300 */
extern _near uint8 ldr_tx_data[];        /* 0110C6: 0x48303 */

/* Loader routine: build five pin descriptors, pulse four pins, read the SSC device before and after */
void n_09E1C(void) /* 0110C6: 0x09E1C */
{
    sint16 i;
    uint16 mask;
    uint16 ok;

    if (ldr_rx_len[0] != 10) {
        ldr_status = 0xB3;
        return;
    }
    ok = 1;
    i = 0;
    do {
        ok &= ((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_len[i + 4], &((uint8 *)0x1800)[(((i << 2) - i) << 1)]);
    } while (i++ < 4);
    if (!ok) {
        ldr_status = 0xB0;
        return;
    }
    _bfld(T01CON_FF50, 0x00FF, 0x0040);
    SSCCON_FFB2 = 0;
    S0BG_F0B4 = 0x000F;
    SSCCON_FFB2 = 0xC607;
    n_0E0BA(0);
    ldr_tx_data[0] = n_0E116();
    if (ldr_status != 0xA0)
        return;
    mask = ldr_rx_len[9] & 0x000F;
    n_0E0BA(mask);
    i = 1;
    do {
        if ((i & mask) == 0)
            n_0E0BA(i);
        i <<= 1;
    } while (i <= 8);
    ldr_tx_data[1] = n_0E116();
    if (ldr_status == 0xA0)
        ldr_tx_len = 5;
}

extern volatile bit BUSCON1_FF14_10, PSW_FF10_11;
extern void n_0E0F2(uint16 cmd);         /* 0110C6: 0x0E0F2 */
extern uint16 n_0E0AC(huge_uint16 *d, uint16 w); /* 0110C6: 0x0E0AC */

/* Loader routine: program an even number of words from the request into flash */
void n_0ACD8(void) /* 0110C6: 0x0ACD8 */
{
    sint16 n;
    const uint16 *p;
    huge_uint16 *d;

    n = ldr_rx_len[0] - 6;
    if (n < 0 || (1 & n)) {
        ldr_status = 0xB3;
        return;
    }
    p = (const uint16 *)&ldr_rx_len[4];
    d = _mkhp(_rol(*p++, 8), (ldr_rx_len[3] & 7) + 0x10);
    if ((uint8)(ldr_rx_len[5] & 1)) {
        ldr_status = 0xB7;
        return;
    }
    BUSCON1_FF14_10 = 1;
    PSW_FF10_11 = 0;
    n_0E0F2(0x90);
    if (*(volatile huge_uint16 *)0x80000L != 1) {
        ldr_status = 0xD0;
    } else {
        n_0E0F2(0xF0);
        while ((n -= 2) >= 0) {
            if (n_0E0AC(d, _rol(*p++, 8))) {
                ldr_status = 0xD2;
                n = 0;
            }
            d++;
        }
    }
    n_0E0F2(0xF0);
    BUSCON1_FF14_10 = 0;
    PSW_FF10_11 = 1;
}



extern void n_0E0C8(uint16 cmd);         /* 0110C6: 0x0E0C8 */
extern _near uint16 ldr_sector_addr[];   /* 0110C6: 0xE0F2 */

/* Loader routine: erase one flash sector selected by request byte 3 */
void n_0ABD0(void) /* 0110C6: 0x0ABD0 */
{
    uint16 sec;
    huge_uint16 *d;

    if (ldr_rx_len[0] != 4) {
        ldr_status = 0xB3;
        return;
    }
    sec = ldr_rx_addr_hi;
    if (sec >= 11) {
        ldr_status = 0xB0;
        return;
    }
    BUSCON1_FF14_10 = 1;
    PSW_FF10_11 = 0;
    n_0E0C8(0x90);
    if (*(volatile huge_uint16 *)0x80000L != 1) {
        ldr_status = 0xD0;
    } else {
        sec = ldr_sector_addr[sec];
        d = _mkhp(sec << 12, sec >> 4);
        n_0E0C8(0xF0);
        n_0E0C8(0x80);
        n_0E0C8(0);
        *d = 0x30;
        d -= 0x40000;
        T1_FE52 = 0;
        do {
            _srvwdt();
        } while (T1_FE52 < 0x2710 && *d != 0xFFFF);
        if (T1_FE52 >= 0x2710)
            ldr_status = 0xD1;
    }
    n_0E0C8(0xF0);
    BUSCON1_FF14_10 = 0;
    PSW_FF10_11 = 1;
}

extern volatile uint16 CC24_FE70;
extern volatile uint8 XL_D000;

/* read one multiplexed ADC channel, or all eight, into the reply */
void n_09272(void) /* 0110C6: 0x09272 */
{
    sint16 ch;
    uint16 all;
    uint8 *p;
    uint16 v;
    all = 1;
    ch = 0;
    if (ldr_rx_len[2] == 0x3D) {
        all = 0;
        ch = ldr_rx_addr_hi;
    }
    if ((uint8)(4 - all) != ldr_rx_len[0]) {
        ldr_status = 0xB3;
        return;
    }
    if (ch > 8 - 1) {
        ldr_status = 0xB0;
        return;
    }
    p = ldr_tx_data;
    do {
        CC24_FE70 &= 0xFFF8;
        CC24_FE70 |= ch;
        XL_D000 = CC24_FE70;
        T1_FE52 = 0;
        while (T1_FE52 <= 2) ;
        ADCON_FFA0 = 0x008D;
        while (ADBSY) ;
        v = ADDAT_FEA0;
        p[0] = (v >> 8) & 3;
        p[1] = v;
        p += 2;
        ldr_tx_len += 2;
    } while (ch++ < 8 - 1 && all);
}

extern volatile uint16 P2_FFC0, DP2_FFC2, P3_FFC4, DP3_FFC6, P4_FFC8, DP4_FFCA;
extern volatile uint16 P6_FFCC, DP6_FFCE, P7_FFD0, DP7_FFD2, P8_FFD4, DP8_FFD6;
extern volatile uint16 CC25_FE72, XP3_F1C4, T1_FE52;
/* The boot RAM word at near 0x0406 keeps its address in all four versions;
 * use the native 42_ prefix so it is never remapped as the 0x48406 cal byte. */
extern _near uint16 w42_48406;
#define w_48406 w42_48406
extern void n_0E074(void);               /* 0110C6: 0x0E074 */

/* Loader routine: set the port directions and levels for the loader, pulse
 * the multiplex latch through the ESFR port 3, and run the RAM routine at
 * 0xE074 once when the word at 0x48406 is zero. */
void n_0B49C(void) /* 0110C6: 0x0B49C */
{
    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    P2_FFC0 = 0x1FFE;
    DP2_FFC2 = 0x1FFF;
    P3_FFC4 = 0x2600;
    DP3_FFC6 = 0x2608;
    P4_FFC8 = 0x0000;
    DP4_FFCA = 0x00C0;
    P6_FFCC = 0x00E0;
    DP6_FFCE = 0x00E0;
    P7_FFD0 = 0x0033;
    DP7_FFD2 = 0x00BF;
    P8_FFD4 = 0x00BF;
    DP8_FFD6 = 0x00BF;
    CC24_FE70 = 0x00F8;
    XL_D000 = CC24_FE70;
    CC25_FE72 = 0x00FF;
    XP3_F1C4 = 0x00CF;
    if (w_48406 == 0) {
        n_0E074();
        w_48406++;
    }
    T1_FE52 = 0;
    while (T1_FE52 <= 1) ;
    P2_FFC0 = 0x1FFF;
}

extern volatile uint16 SSCCON_FFB2, CC24_FE70, T1_FE52, SSCTB_F0B0;
extern volatile uint8 SSCRB_F0B2;
extern volatile bit DP3_FFC6_8, DP3_FFC6_9, DP3_FFC6_13, P3_FFC4_8, P3_FFC4_9, P3_FFC4_13, SSCRIC_FF74_7;
extern volatile uint8 v_D000, CC24B_FE70;

/* Clock eight words out over the SSC and store the received bytes from 0x0303. */
void n_0A252(uint16 w) /* 0110C6: 0x0A252 */
{
    sint16 i;
    uint8 *p;

    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    p = (uint8 *)0x0303;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = w;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            *p = SSCRB_F0B2;
            if (i != 0)
                p++;
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

/* As n_0A252, after waiting until timer T1 passes 0x0A. */
void n_0A2F4(uint16 w) /* 0110C6: 0x0A2F4 */
{
    sint16 i;
    uint8 *p;

    T1_FE52 = 0;
    while (T1_FE52 <= 0x0A) ;
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    p = (uint8 *)0x0303;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = w;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            *p = SSCRB_F0B2;
            if (i != 0)
                p++;
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

/* As n_0A252, after waiting until timer T1 passes 0x0A. */
void n_0A3A4(uint16 w) /* 0110C6: 0x0A3A4 */
{
    sint16 i;
    uint8 *p;

    T1_FE52 = 0;
    while (T1_FE52 <= 0x0A) ;
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    p = (uint8 *)0x0303;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = w;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            *p = SSCRB_F0B2;
            if (i != 0)
                p++;
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

/* After waiting until timer T1 passes 0x0A, clock eight bytes out over the
 * SSC, starting with w and then the bytes from 0x0203, and store the
 * received bytes from 0x0303. */
void n_0A454(uint16 w) /* 0110C6: 0x0A454 */
{
    sint16 i;
    uint8 *p;
    const uint8 *s;

    T1_FE52 = 0;
    while (T1_FE52 <= 0x0A) ;
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    s = (const uint8 *)0x0203;
    p = (uint8 *)0x0303;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = w;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            *p = SSCRB_F0B2;
            if (i != 0)
                p++;
            w = *s++;
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

/* After waiting until timer T1 passes 0x0A, clock eight bytes out over the
 * SSC: 2 for the first five transfers, then the high and low bytes of w and
 * the high byte again. The received bytes are stored from 0x1800. */
void n_0A566(uint16 w) /* 0110C6: 0x0A566 */
{
    sint16 i;
    uint16 t;
    uint8 *p;

    T1_FE52 = 0;
    while (T1_FE52 <= 0x0A) ;
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    t = 2;
    p = (uint8 *)0x1800;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = t;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            *p = SSCRB_F0B2;
            p++;
            if (i >= 4) {
                t = w >> 8;
                w <<= 8;
            }
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

extern void n_0E10C(uint16 b);           /* 0110C6: 0x0E10C */
/* The boot RAM table is at 0xE11C in 0110C6 and at 0xE11A in the older
 * versions. Each version declares the address it uses. */
#if SW_GEN >= 0x0110C6
extern _near uint8 ldr_b_E11C[];         /* 0110C6: 0xE11C */
#else
extern _near uint8 ldr_b_E11A[];         /* 0110AD: 0xE11A */
#define ldr_b_E11C ldr_b_E11A
#endif
extern _near uint8 ldr_b_8408[];         /* 0110C6: 0x48408 */

/* Send 0x19 through n_0E10C, then clock 0x85 out over the SSC eight times and
 * store the received bytes from 0x0408. Then send three bytes from the table
 * at 0xE11C through n_0E10C, toggling CC24.5 after each. */
void n_0B510(void) /* 0110C6: 0x0B510 */
{
    sint16 i;

    n_0E10C(0x19);
    SSCCON_FFB2 = 0;
    DP3_FFC6_8 = 1;
    DP3_FFC6_9 = 0;
    DP3_FFC6_13 = 0;
    P3_FFC4_8 = 1;
    SSCCON_FFB2 = 0x8747;
    i = 0;
    do {
        CC24_FE70 |= 0x0040;
        v_D000 = CC24B_FE70;
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = 0x85;
        CC24_FE70 &= 0xFFBF;
        v_D000 = CC24B_FE70;
        if (i < 7) {
            T1_FE52 = 0;
#if SW_GEN >= 0x0110C6
            while (!SSCRIC_FF74_7 && T1_FE52 <= 0x14)
                ;
#else
            while (!SSCRIC_FF74_7 && T1_FE52 <= 2)
                ;
#endif
            if (!SSCRIC_FF74_7 || (SSCCON_FFB2 & 0x0500)) {
                ldr_status = 0xFD;
                return;
            }
            ldr_b_8408[i] = SSCRB_F0B2;
        }
    } while (i++ < 7);
    SSCCON_FFB2 = 0;
    i = 0;
    do {
        n_0E10C(ldr_b_E11C[i]);
        CC24_FE70 ^= 0x0020;
        v_D000 = CC24B_FE70;
    } while (i++ < 2);
    DP3_FFC6_8 = 0;
    DP3_FFC6_9 = 1;
    DP3_FFC6_13 = 1;
    P3_FFC4_9 = 1;
    P3_FFC4_13 = 1;
}

extern volatile uint16 T2CON_FF40;
extern volatile bit T2IC_FF60_7;

/* Loader routine: wait for the timer 2 interrupt, then clock one byte over
 * the serial interface configured as SSC and put the received byte in the reply. */
void n_091EE(void) /* 0110C6: 0x091EE */
{
    if (ldr_rx_len[0] != 3) {
        ldr_status = 0xB3;
        return;
    }
    T2CON_FF40 = 0x0029;
    T2IC_FF60_7 = 0;
    T1_FE52 = 0;
    do {
        _srvwdt();
        if (T1_FE52 >= 0x01F4) {
            ldr_status = 0xDC;
            return;
        }
    } while (!T2IC_FF60_7);
    SSCCON_FFB2 = 0;
    S0BG_F0B4 = 0x031F;
    SSCCON_FFB2 = 0xC627;
    CC24_FE70 &= 0xFF7F;
    v_D000 = CC24B_FE70;
    SSCRIC_FF74_7 = 0;
    SSCTB_F0B0 = 0;
    while (!SSCRIC_FF74_7)
        ;
    CC24_FE70 |= 0x0080;
    v_D000 = CC24B_FE70;
    if (SSCCON_FFB2 & 0x0600) {
        ldr_status = 0xFC;
        return;
    }
    ldr_tx_len = 4;
    ldr_tx_data[0] = SSCRB_F0B2;
}

extern uint16 n_0E1A0(uint16 b);         /* 0110C6: 0x0E1A0 */
extern volatile uint16 w_F0B2;           /* 0110C6: 0xF0B2 */

/* Loader routine: clock a command byte and then zero bytes over the SSC,
 * keeping the word received after the selected position. */
uint16 n_09F32(void) /* 0110C6: 0x09F32 */
{
    uint16 n;
    uint16 pos;
    uint16 r;

    n = ldr_rx_addr_hi;
    pos = 0x0F;
    pos &= n;
    n >>= 4;
    if (n == 0 || pos == 0 || pos > n) {
        ldr_status = 0xB0;
        return 0;
    }
    {
        uint16 m = ~w_49804;
        *(uint16 *)w_49800 &= m;
    }
    v_D000 = CC24B_FE70;
    n_0E1A0(0x5A);
    do {
        if (--pos == 0)
            r = w_F0B2;
        n_0E1A0(0);
    } while (--n != 0);
    *(uint16 *)w_49800 |= w_49804;
    v_D000 = CC24B_FE70;
    if ((SSCCON_FFB2 & 0x0400) || SSCRB_F0B2 != 0x5A)
        ldr_status = 0xFA;
    return r;
}

/* ------------------------------------------------------------------------
 * Frequency-mode T3 helper (n_08A36)
 * ------------------------------------------------------------------------ */
extern volatile uint16 T2CON_FF40, T2_FE40, T4CON_FF44, T4_FE44;
extern volatile bit T3CON_FF42_6;
extern _near uint16 ldr_pwm2_low;            /* 0110C6: 0x49804 */
extern _near volatile uint16 ldr_pwm2_mask;  /* 0110C6: 0x49812 */

/* T3 pin (P3.3) for frequency-mode pulse generator */
void n_08A36(void) /* 0110C6: 0x08A36 */
{
    T3CON_FF42 = ldr_pwm_high | 0x0680;
    T2CON_FF40 = 0x0025;
    T4CON_FF44 = 0x0026;
    T2_FE40 = ldr_pwm_low - 1;
    T4_FE44 = ldr_pwm2_low - 1;
    T3_FE42 = T2_FE40;
    T3CON_FF42_6 = 1;
    ldr_pwm_mask = (uint16)&T3CON_FF42;
    ldr_pwm2_mask = 0;
}

struct ldr_crc_ram {
    uint8 pad[0x160];
    const uint16 basis[8];
    uint16 tab[256];
};
extern struct ldr_crc_ram ldr_crc_ram;        /* 0110C6: 0xE002 */
extern uint16 ldr_crc_areas(huge_uint16 *q, uint16 seed); /* 0110C6: 0x0E0D0 */

/* routine 75: build the CRC-16 byte table and verify each 6-byte request group */
void n_09500(void) /* 0110C6: 0x09500 */
{
    sint16 i;
    uint16 w;
    uint16 m;
    const uint16 *b;
    i = 0;
    do {
        m = i;
        b = ldr_crc_ram.basis;
        w = 0;
        do {
            if (1 & m)
                w ^= *b;
            b++;
        } while (m >>= 1);
        ldr_crc_ram.tab[i] = w;
    } while (i++ < 0xFF);
    i = 3;
    w = 1;
    while (i <= ldr_rx_len[0] - 6) {
        if ((uint8)((ldr_rx_len[i + 2] | ldr_rx_len[i + 5]) & 1)) {
            ldr_status = 0xB7;
            return;
        }
        if (ldr_crc_areas(_mkhp((ldr_rx_len[i + 4] << 8) | ldr_rx_len[i + 5], (ldr_rx_len[i + 3] & 7) | 8),
                          *(huge_uint16 *)_mkhp((ldr_rx_len[i + 1] << 8) | ldr_rx_len[i + 2], (ldr_rx_len[i] & 7) | 8)) != 0)
            ldr_tx_data[0] |= w;
        i += 6;
        w <<= 1;
    }
    if (i != ldr_rx_len[0]) {
        ldr_status = 0xB3;
        return;
    }
    ldr_tx_len = 4;
}

/* routine 74: verify the 32-bit word sum of [p, e) against the long stored at e */
void n_09448(void) /* 0110C6: 0x09448 */
{
    huge_uint16 *p;
    huge_uint16 *e;
    uint32 sum;
    if (ldr_rx_len[0] != 9) {
        ldr_status = 0xB3;
        return;
    }
    p = _mkhp((ldr_rx_len[4] << 8) + ldr_rx_len[5], ldr_rx_len[3] + 8);
    e = _mkhp((ldr_rx_len[7] << 8) + ldr_rx_len[8], ldr_rx_len[6] + 8);
    if ((uint8)((ldr_rx_len[5] | ldr_rx_len[8]) & 1) || !(p < e) || e > (huge_uint16 *)0x000FFFFCUL) {
        ldr_status = 0xB7;
        return;
    }
    sum = 0;
    do {
        _srvwdt();
        sum += *p;
        p++;
    } while (p < e);
    ldr_tx_len = 4;
    p++;
    if ((*e | (uint32)*p << 16) != sum)
        ldr_tx_data[0] = 1;
}

struct ldr_hook_box {
    uint16 pad;
    uint16 hook;
};
extern _near struct ldr_hook_box ldr_hook_box; /* 0110C6: 0x483FE */
extern _near uint16 *ldr_pwm_dir;              /* 0110C6: 0x49806 */
extern _near uint16 ldr_pwm_bit;               /* 0110C6: 0x49808 */
extern _near uint16 ldr_pwm_saved;             /* 0110C6: 0x4980A */
extern _near uint16 ldr_pwm_dir_saved;         /* 0110C6: 0x4980C */

/* routine 32: drive the requested pin with pulses from CAPCOM, PWM, or T3 */
void n_08CFE(void) /* 0110C6: 0x08CFE */
{
    uint16 pin;
    uint16 *reg;
    uint16 start;
    const uint16 *s;
    if (ldr_rx_len[0] != 8) {
        ldr_status = 0xB3;
        return;
    }
    pin = ldr_rx_addr_hi;
    ((void (*)(uint16, void *))0x01C4)(pin, &w_49804);
    s = &ldr_rx_word2;
    ldr_pwm_low = _rol(*s++, 8);
    ldr_pwm_high = _rol(*s, 8);
    start = 0;
    if ((0xF0 & pin) == 0x20 || (pin >= 0x74 && pin < 0x80))
        start = 0xE0FC;
    if ((0xFC & pin) == 0x70)
        start = 0xE1A6;
    if (pin == 0x33)
        start = 0xE226;
    if (start != 0 && (ldr_pwm_high | ldr_pwm_low) != 0) {
        reg = (uint16 *)w_49804;
        ldr_pwm_saved = *reg;
        if (ldr_pwm_high == 0) {
            *reg = *reg & ~ldr_pwm_bit;
        } else {
            *reg |= ldr_pwm_bit;
            if (ldr_pwm_low != 0) {
                ((void (*)(void))start)();
                ldr_hook_box.hook = 0xE0DE;
            }
        }
        reg = ldr_pwm_dir;
        ldr_pwm_dir_saved = *reg;
        *reg |= ldr_pwm_bit;
    } else {
        ldr_status = 0xB0;
    }
}
