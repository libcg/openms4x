/* loader_isr.c - boot sector, serial loader module: the timer T6 interrupt and the trap handlers */
#include "ms43.h"


extern volatile bit TFR_FFAC_15;
#define TFR_NMI     TFR_FFAC_15         /* trap flag: non-maskable interrupt */
extern volatile uint16 ldr_ticks;       /* 430069: 0xF808; counted up by loader_t6_isr (name inferred) */

/* timer T6 interrupt: clear the NMI trap flag and count a tick */
_interrupt(0x26) void loader_t6_isr(void) /* 430069: 0x080C8; name inferred */
{
    TFR_NMI = 0;
    ldr_ticks++;
}

/* traps the loader does not expect: software reset */
_interrupt(0) void loader_trap_reset(void) /* 430069: 0x080D4; name inferred */
{
    _srst();
}

_interrupt(0) void loader_trap_reset_b(void) /* 430069: 0x080DE; name inferred */
{
    _srst();
}

_interrupt(0) void loader_trap_reset_c(void) /* 430069: 0x080E8; name inferred */
{
    _srst();
}
