/* loader_pwm.c - MS42 boot loader PWM/CAPCOM frequency & duty setup helper. */
#include "ms42.h"
#include "boot.h"

extern bit PSW_FF10_1;

extern _near uint16 ldr_pwm_high;                       /* 0110C6: 0x49800 */
extern _near uint16 ldr_pwm_low;                        /* 0110C6: 0x49802 */
extern _near uint16 w_49804;                            /* 0110C6: 0x49804 */
extern _near uint16 *ldr_pwm_dir;                       /* 0110C6: 0x49806 */
extern _near uint16 ldr_pwm_bit;                        /* 0110C6: 0x49808 */
extern _near uint16 ldr_pwm_saved;                      /* 0110C6: 0x4980A */
extern _near uint16 ldr_pwm_dir_saved;                  /* 0110C6: 0x4980C */
extern _near uint16 ldr_pwm_ctl_saved;                  /* 0110C6: 0x4980E */
extern _near uint8 ldr_rx_addr_hi;                      /* 0110C6: 0x48203 */

struct ldr_hook_box {
    uint16 pad;
    uint16 hook;
};
extern _near struct ldr_hook_box ldr_hook_box;          /* 0110C6: 0x483FE */

/* PWM/CAPCOM frequency & duty setup helper (run=0xE07E) */
uint16 ldr_pwm_freq_set(uint16 high, uint16 low) /* 0110C6: 0x087DA */
{
    uint16 *r;
    uint16 start;
    r = ldr_pwm_dir;
    ldr_pwm_dir_saved = *r;
    low += high;
    if (PSW_FF10_1)
        return 0;
    if (high == 0 || low == high) {
        if (low != 0xFFFF)
            return 0;
        if (high == 0)
            *r = *r & ~ldr_pwm_saved;
        else
            *r |= ldr_pwm_saved;
    } else {
        r = (uint16 *)(uint16)(((uint32)200 * low) >> 16);
        if ((uint16)r != 0)
            r = (uint16 *)(16 - _prior((uint16)r));
        if ((uint16)r > 7)
            return 0;
        ldr_pwm_high = (uint16)r;
        low -= high;
        w_49804 = (uint32)2000 * low / (10u << (uint16)r);
        ldr_pwm_low = (uint32)2000 * high / (10u << (uint16)r);
        start = 0;
        r = (uint16 *)(uint16)ldr_rx_addr_hi;
        if ((0xF0 & (uint16)r) == 0x20 || ((uint16)r >= 0x74 && (uint16)r < 0x80))
            start = 0xE1B6;
        if ((0xFC & (uint16)r) == 0x70 && ldr_pwm_high <= 3)
            start = 0xE252;
        if (start == 0)
            return 0;
        *ldr_pwm_dir |= ldr_pwm_saved;
        ((void (*)(void))start)();
        ldr_hook_box.hook = 0xE060;
    }
    r = (uint16 *)ldr_pwm_bit;
    ldr_pwm_ctl_saved = *r;
    *r |= ldr_pwm_saved;
    return 1;
}

extern volatile uint16 PP3_F03E, PW3_FE36, PT3_F036, PWMCON0_FF30, PWMCON1_FF32;
extern bit P8_FFD0_3;
extern _near uint8 ldr_rx_len;                          /* 0110C6: 0x48200 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */

/* Loader routine: configure PWM channel 3 duty cycle from rx byte 3. */
void ldr_pwm3_duty_set(void) /* 0110C6: 0x08CA6 */
{
    if (ldr_rx_len != 4) {
        ldr_tx_status = 0xB3;
        return;
    }
    PP3_F03E = 0x0C7F;
    PW3_FE36 = (uint32)ldr_rx_addr_hi * 0x0C80 / 0x00FF;
    PT3_F036 = 0;
    PWMCON0_FF30 &= 0xF77F;
    PWMCON0_FF30 |= 0x0008;
    PWMCON1_FF32 |= 0x0008;
    P8_FFD0_3 = 1;
}
