/* MBZASGFL: "(v = f(...)) == 0" where v is a word register variable and f returns a byte: the assignment ends in
   "movbz rV, rl4", which sets the flags, so the zero test branches on them without "cmp r4, #0"
   (069 f_45D28 0x4600A, 0x46500: movbz r9, rl4; jmpr cc_EQ). Off: cmp r4, #0 before the jump. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 x_E000, x_E002, x_E004;
extern uint8 f_46E16(uint8 a, uint8 b, uint8 c);
uint16 f_45D28(void)
{
	uint16 n, r;
	r = 0;
	if ((n = f_46E16(x_E000, x_E002, 0)) == 0 || (x_E004 & n))
		r = 1;
	if ((n = f_46E16(x_E002, x_E000, 0)) != 0)
		r += 2;
	return r + n;
}
