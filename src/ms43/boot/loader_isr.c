/* loader_isr.c - boot sector, serial loader module: the timer T6 interrupt and the trap handlers */
#include "ms43.h"

#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2

extern volatile bit TFR_FFAC_15;
#define TFR_NMI     TFR_FFAC_15         /* trap flag: non-maskable interrupt */
extern volatile uint16 ldr_ticks;       /* 430069: 0xF808; counted up by loader_t6_isr (name inferred) */

#pragma c166cc isr nobank
/* timer T6 interrupt: clear the NMI trap flag and count a tick */
void loader_t6_isr(void) /* 430069: 0x080C8; name inferred */
{
    TFR_NMI = 0;
    ldr_ticks++;
}

/* traps the loader does not expect: software reset */
void loader_trap_reset(void) /* 430069: 0x080D4; name inferred */
{
    _srst();
}

void loader_trap_reset_b(void) /* 430069: 0x080DE; name inferred */
{
    _srst();
}

void loader_trap_reset_c(void) /* 430069: 0x080E8; name inferred */
{
    _srst();
}
#pragma c166cc isr off
