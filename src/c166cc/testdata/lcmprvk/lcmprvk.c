/* LCMPRVK: a signed order compare of a long local register variable with a constant copies the register pair,
   subtracts the constant with sub/subc immediates and reads the flags with one signed jump.  Off: high-word compare,
   then low-word compare.  Checked by make check. */
typedef unsigned int uint16;
typedef long sint32;
extern uint16 x_E100;
extern sint32 f_50000(void);

void f_10000(void)
{
	sint32 s;
	s = f_50000();
	x_E100 = s > 0xFFFF ? 0xFFFF : (uint16)s;
	if (s < 0)
		x_E100 = 0;
}
