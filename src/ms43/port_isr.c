/* port_isr.c - port 6 edge interrupt handler. When the P6.7 input is high it
 * latches a status bit and clears the pin, then returns with a bare reti (no
 * PSW interrupt-level restore, R15.2). Both software versions build from this
 * file; the status bit is remapped per version by the shared bit table, while
 * the port bit P6.7 is the same hardware address in both. */
#include "ms43.h"
#include "globals.h"

extern volatile bit b_FFCC_7;   /* P6.7 input pin */
extern bit b_FD80_8;            /* latched status bit */

#pragma c166cc isr nobank
#pragma c166cc isrpsw off
/* CC22INT handler: latch port flag b_FFCC_7 into b_FD80_8. */
void isr_cc22_port_latch(void) /* 430069: 0x5FFEE */
{
    if (b_FFCC_7) {
        b_FD80_8 = 1;
        b_FFCC_7 = 0;
    }
}
#pragma c166cc isr off
