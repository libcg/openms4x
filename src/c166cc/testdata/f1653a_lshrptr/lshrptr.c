/* LSHRPTR (scoped pragma, 069 f_1653A): '#pragma c166cc lshrptr' lowers unsigned 32-bit
   memory >>= k (1..31) to mov r10, #k; mov r4, #addr; calls rt_lshr_ptr (0x0B:0xFB78).
   Off (C166CC_LSHRPTR=0): falls back to inline LCSH x = x >> k. */
typedef unsigned long uint32;
extern uint32 x_u32_E378;

void f_10000(void)
{
#pragma c166cc lshrptr
    x_u32_E378 >>= 2;
#pragma c166cc lshrptr off
}
