/* TERNLNZ: a word ternary whose condition is an order compare of a long loads its constant arms as immediates
   (mov r4, #0xFFFF), not from ONES/ZEROS.  Off: the constant arm comes from ONES.  Checked by make check. */
typedef unsigned int uint16;
typedef long sint32;
extern uint16 x_E100;
extern sint32 f_50000(void);

void f_10000(void)
{
	sint32 s;
	s = f_50000();
	x_E100 = s > 0xFFFF ? 0xFFFF : (uint16)s;
}
