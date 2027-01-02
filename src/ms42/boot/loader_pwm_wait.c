#include "ms42.h"
#include "boot.h"

extern volatile uint16 T1_FE52;
extern _near uint8 ldr_rx_b3;                           /* 0110C6: 0x48203 */
extern _near uint16 w_49800;                            /* 0110C6: 0x49800 */
extern _near uint16 w_49802;                            /* 0110C6: 0x49802 */
extern _near uint16 w_49804;                            /* 0110C6: 0x49804 */
extern _near uint16 *volatile p_49810;                  /* 0110C6: 0x49810 */
extern _near volatile uint16 w_49812;                   /* 0110C6: 0x49812 */

void ldr_pwm_start_08912(void) /* 0110C6: 0x08912 */
{
    uint16 ch;
    uint16 *tcon;
    uint16 *treg;
    uint16 *cc;

    tcon = (uint16 *)0xFF50;
    treg = (uint16 *)0xFE50;
    cc = (uint16 *)0xFE80;
    ch = ldr_rx_b3 & 0x1F;
    if (ch >= 0x10) {
        tcon = (uint16 *)0xFF20;
        treg = (uint16 *)0xF050;
        cc = (uint16 *)0xFE60;
        ch ^= 0x18;
    }
    cc += ch;
    ch <<= 2;
    *tcon &= 0xFF00;
    p_49810 = tcon + (ch >> 4) + 1;
    w_49812 = _rol(0xFFF0, ch);
    *p_49810 &= w_49812;
    treg[2] = -w_49802 - w_49804;
    *treg = ~w_49802;
    *cc = -w_49802;
    *p_49810 |= 7 << ch;
    *tcon |= w_49800 | 0x40;
}

uint16 ldr_flash_wait_toggle_0B2EE(uint16 timeout) /* 0110C6: 0x0B2EE */
{
    volatile huge_uint16 *p;

    T1_FE52 = 0;
    p = (volatile huge_uint16 *)0x80000L;
    do {
        _srvwdt();
        if (*p == *p)
            return 1;
    } while (timeout > T1_FE52);
    *(volatile huge_uint16 *)0x100000L = 0x00F0;
    return 0;
}
