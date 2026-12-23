/* BTERN (support): a ternary choosing between two bits, used as a condition, moves the chosen bit to PSW.6
   (bmovn for a negated bit) and tests PSW.6.  Off: not supported (error).  Checked by make check. */
typedef unsigned int uint16;
extern bit b_FD00_1, b_FD00_2;
extern uint16 x_E100, x_E102;

void f_10000(void)
{
	if (x_E102 == 3 ? !b_FD00_1 : !b_FD00_2)
		x_E100 = 1;
}
