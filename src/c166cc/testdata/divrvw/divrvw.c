/* DIVRVW: a plain word register variable divided into another word register variable goes to MDL straight from its
   register (stock 069 f_5640E 0x56E14: mov r4, #6; mov [0xFE0E], r9; div r4; mov r6, [0xFE0E]).
   Off: the dividend is first copied into the result register. Checked by make check. */
typedef unsigned short uint16;
typedef signed short sint16;
extern sint16 f_51480(sint16 a);
extern uint16 x_E1F2, x_E270;

void f_5640E(void)
{
    sint16 a;
    uint16 w;
    a = f_51480(x_E1F2);
    w = a / 6;
    x_E270 = f_51480(w);
    x_E1F2 = a;
}
