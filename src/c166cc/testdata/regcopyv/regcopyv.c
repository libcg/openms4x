/* REGCOPYV: a byte stored to a volatile from a scratch copy of a byte register variable in R8/R9 is not kept for it
   against the copy of the same variable for its complement, so the mirror store reuses the register
   (`mov r4, r8; movb [0x80B3], rl4; mov r4, r8; cplb rl4; movb [0x80B4], rl4`; stock 069 f_53A3A 0x53B14).
   Off: R5. Checked by `make check`. */
typedef unsigned char uint8;
extern volatile uint8 v_400B3, v_400B4;
extern uint8 f_5029A(void);
extern bit b_FD80_1;

void f_53A3A(void)
{
	uint8 a, b, v;
	a = f_5029A();
	b = f_5029A();
	v = f_5029A();
	v_400B3 = v;
	v_400B4 = ~v;
	if (v != v_400B3)
		b_FD80_1 = 1;
	v_400B3 = a;
	v_400B3 = b;
}
