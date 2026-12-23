/* CHAINREG: `m = local = e`, the local a register variable, stores the register the value was computed in (the
   local gets a copy), and that register is not described as holding m (stock: 069 f_53A3A 0x53AEE
   `movb rl6, rl4; movb [0x80AE], rl4`, then `mov r4, r8` for the next argument). Off: an error, as before. Checked
   by `make check`. */
typedef unsigned char uint8;
extern volatile uint8 v_400AE;
extern uint8 f_5029A(void), f_51174(uint8 a, uint8 b);
extern uint8 v_400B0;

void f_53A3A(void)
{
	uint8 w, a, v;
	a = f_5029A();
	v = f_5029A();
	v_400AE = w = f_5029A();
	v = f_51174(v, w);
	v_400B0 = v;
	v_400B0 = a;
}
