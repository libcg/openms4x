/* LTRUE (wrong-code fix): a long other than a memory variable, used as a truth value (if, while, !x, the
   condition of ?:, an operand of && or ||), tests all 32 bits: the low word is copied to a scratch register
   and the high word is ORed in (mov rT, lo; or rT, hi; jmpr), as for an explicit != 0 (LZOR).  Covers a
   computed long, a long local, a long parameter and a long call result.  Before, only the low word was
   tested, so a value whose low word was zero and whose high word was not counted as false.  A 32-bit memory
   variable keeps the LZTRUE form (each word loaded and tested, high word first).  A cast to a word, and a
   long ANDed with a low mask (LANDLO), still test the low word only.  Off: the old code.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;

extern uint32 f_5F09A(void);
extern uint32 xl_E378;
extern uint32 xl_E37C;
extern uint16 v_4070C;
extern uint8 v_40100;

void f_10000(void)
{
	if (f_5F09A() + xl_E37C)
		v_4070C = 1;
}

void f_10040(void)
{
	if (!(xl_E378 & f_5F09A()))
		v_4070C = 1;
}

void f_10080(void)
{
	while (xl_E378 - f_5F09A())
		v_4070C = 1;
}

void f_100C0(void)
{
	if (f_5F09A())
		v_4070C = 1;
}

void f_10100(void)
{
	uint32 d;

	d = f_5F09A();
	if (d)
		v_4070C = 1;
}

void f_10140(uint32 a)
{
	if (a)
		v_4070C = 1;
}

void f_10180(void)
{
	v_4070C = (xl_E378 | f_5F09A()) ? 1 : 2;
}

void f_101C0(void)
{
	if ((xl_E378 ^ f_5F09A()) && v_40100)
		v_4070C = 1;
}

void f_10200(void)
{
	if (xl_E378 || f_5F09A())
		v_4070C = 1;
}

void f_10240(void)
{
	if (xl_E378)
		v_4070C = 1;
}

void f_10280(void)
{
	if ((uint16)(xl_E378 + f_5F09A()))
		v_4070C = 1;
}

void f_102C0(void)
{
	if (f_5F09A() & 0xFF)
		v_4070C = 1;
}
