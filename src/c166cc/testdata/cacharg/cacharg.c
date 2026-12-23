/* CACHARG: a variable just stored from a scratch register and used with a constant operand for an argument is
   copied into the argument register first, as a call result is (stock 0x10FE6, 0x10FFE, 0x111A8; 0x211F8 unary) */
typedef unsigned short uint16;
typedef signed short sint16;
typedef unsigned long uint32;
extern uint16 x_E078, x_E07E, x_E044, x_E03C, x_E02A;
extern uint16 f_51838(uint16 a, uint16 b);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern void f_50114(uint32 p, uint16 v);
void f_10000(void)
{
    x_E078 = f_51838(x_E03C, x_E02A);
    x_E07E = f_51B8E(x_E078 << 5, x_E044);
    f_50114(0x001D185A, x_E07E + 0x8000);
}
