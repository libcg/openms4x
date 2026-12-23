/* boot_rx.c - boot sector: serial boot loader, block transfer and the boot-area interrupt handlers (continued).
   Its own translation unit because it calls boot_poll_irqs through a different prototype than boot.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "globals.h"
#include "protos.h"

/* boot-module serial loader, 081B4-08302 (near functions, DPP0=0 / DPP2=2 as loaded by the boot
   interrupt frames). */
#pragma c166cc dpp 0 0

#pragma c166cc dpp 2 2

uint8 boot_rx_byte(void);

uint8 boot_rx_frame(void);

extern volatile uint16 T5_FE46, S0TBUF_FEB0, S0BG_FEB4;

extern uint16 boot_poll_irqs(void);
extern uint16 boot_frame_cks(uint8 *p, sint16 n);

uint8 boot_rx_byte(void) /* 430069: 0x081B4 */
{
    uint16 i;
    while (!(boot_poll_irqs() & 1))
        ;
    i = i_FCA2;
    i_FCA2 = (1 + i) & 0x001F;
    return i_FCA4[i];
}

uint8 boot_rx_frame(void) /* 430069: 0x0826E */
{
    uint16 n, st, t0;
    S0BG_FEB4 = i_F804;
    b_FFB0_13 = (i_F806 != 0);
    i_FCC4 = 0;
    n = 0;
    st = 0;
    do {
        if (boot_poll_irqs() & 1) {
            i_F600[n] = boot_rx_byte();
            n++;
            t0 = T5_FE46;
            if (n > i_F600[0])
                st = 1;
        }
        if (n != 0 && (uint16)(T5_FE46 - t0) >= 0x14)
            st = 2;
    } while (st == 0 && i_FCC4 == 0);
    if (i_FCC4 != 0)
        return 0xB4;
    if (st == 2)
        return 0xB5;
    if (boot_frame_cks(i_F600, n) != 0)
        return 0xB2;
    if (n <= 3)
        return 0xB3;
    return 0xA0;
}

uint16 boot_block_sum(uint16 *p, sint16 n) /* 430069: 0x083D8; name inferred */
{
    uint16 s;
    s = 0;
    while (--n >= 0)
        s ^= *p++;
    return s;
}
