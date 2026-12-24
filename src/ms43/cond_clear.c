/* cond_clear.c - small conditional-reset helpers: when a status flag bit is
 * clear, zero a 32-bit RAM working variable (two words); otherwise leave it. Both programs
 * build from this file; per-version symbol addresses come from the shared
 * version map. Symbol names keep the v_%05X form where the purpose is not
 * otherwise evidenced. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern uint8 v_4135A, v_413D2;

/* Clear v_40DAC when bit 6 of v_4135A is zero. */
void cb_clr_v40dac_if_idle(void) /* 430069: 0x5AD7A */
{
    if ((uint8)(v_4135A & 0x40) == 0) { v_40DAC = 0; }
}

/* Clear v_40F1A when bit 6 of v_413D2 is zero. */
void cb_clr_v40f1a_if_idle(void) /* 430069: 0x5AD8E */
{
    if ((uint8)(v_413D2 & 0x40) == 0) { v_40F1A = 0; }
}

/* decrement a byte counter through a pointer, with a floor of zero:
 * values of 0 or 1 snap to 0, larger values decrement by one. */
void dec_u8_ptr_floor0(uint8 *p) /* 430069: 0x61250 */
{
    if (*p > 1) (*p)--; else *p = 0;
}
