typedef unsigned int uint16;
typedef unsigned long uint32;

extern uint32 f_5D73E(uint32 num, uint16 den);
extern uint16 v_411BE, v_411C6;
extern const uint16 c_70A1A;
extern uint32 x_u32_E378;

void f_5D12C(void)
{
    x_u32_E378 = f_5D73E((uint32)v_411C6 * 1000UL + v_411BE, c_70A1A);
}
