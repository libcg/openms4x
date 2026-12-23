/* LONGBR (support): '#pragma c166cc longbr ULE' keeps the next ULE/UGT conditional as jmpa even when
   the short form fits (f_395A4 0x3975C: stock jmpa cc_ULE at e=248=lim). Bare longbr marks the next
   non-UC jmpr. Checked by make check. */
typedef unsigned int uint16;
extern uint16 x_E100, x_E102, x_E104;
extern const uint16 c_70000;

void f_10000(void)
{
#pragma c166cc longbr ULE
	if (x_E100 > c_70000)
		x_E102 = 1;
	x_E104 = 2;
}

void f_10100(void)
{
	if (x_E100 > c_70000)
		x_E102 = 1;
	x_E104 = 2;
}
