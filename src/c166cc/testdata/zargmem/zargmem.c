/* ZARGMEM: a constant 0 argument between an argument that is a call result and one that is a plain word in memory
   is read from ZEROS (stock 069 f_19102 0x1917A: mov r12, r4; mov r13, [0xFF1C]; mov r14, [0x098A]).
   Off: mov r13, #0.  Checked by make check. */
typedef unsigned short uint16;
extern uint16 f_51480(uint16 a, uint16 b, uint16 c);
extern uint16 f_2FFEE(uint16 a, uint16 b);
extern uint16 x_E166, x_E156, c_7098A;

void f_19102(void)
{
    x_E156 = f_51480(f_2FFEE(x_E166, 3), 0, c_7098A);
}
