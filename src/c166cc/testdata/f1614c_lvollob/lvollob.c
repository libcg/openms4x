/* LVOLLOB: truncating a volatile 32-bit memory variable to 8 bits still reads both halves
   with movb (f_1614C 0x163E4 / 037 f37_15E46 0x160DE). */
typedef unsigned char uint8;
typedef unsigned long uint32;

extern uint8 i_F754;
extern volatile uint32 x_u32_E378;

void f_1614E(void)
{
    i_F754 = (uint8)x_u32_E378;
}
