/* tick_isr.c - two timer-tick interrupt handlers. Each increments a 16-bit
 * XRAM counter and returns. These program-area ISRs return with a bare RETI
 * (no PSW interrupt-level restore), unlike the boot ISRs, so the unit sets
 * "isrpsw off" (R15.2). Both software versions build from this file; the
 * counter address is remapped per version by the shared version map. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern volatile uint16 x_E640, x_E642;

#pragma c166cc isr nobank
#pragma c166cc isrpsw off
/* T3INT overflow handler: increment 16-bit high-word counter x_E640. */
void isr_t3_ovf_tick(void) /* 430069: 0x5FFE2 */ { x_E640++; }
/* T8INT overflow handler: increment 16-bit high-word counter x_E642. */
void isr_t8_ovf_tick(void) /* 430069: 0x5FFE8 */ { x_E642++; }
#pragma c166cc isr off
