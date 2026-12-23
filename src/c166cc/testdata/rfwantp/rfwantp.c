/* RFWANTP: '#pragma c166cc rfwantp' passes parameter want to the left operand of a right-first binary op. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;
extern volatile uint8 i_FBDC;
extern uint32 x_E590;
extern uint16 v_4094A;
uint16 f_20000(uint32 x);
uint16 f_20010(uint16 a, uint16 b);
void f_10000(void) {
#pragma c166cc rfwantp
    v_4094A = f_20010(((uint16)i_FBDC << 4) + (f_20000(x_E590) >> 12), v_4094A);
#pragma c166cc rfwantp off
    v_4094A = f_20010(((uint16)i_FBDC << 4) + (f_20000(x_E590) >> 12), v_4094A);
}
