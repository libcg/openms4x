/* LZHICALL (wrong-code fix): a word call result zero-extended into a long whose high register held a cached zero
   from an earlier widening reused that register after the call, although the call clobbers it.  The high word is
   loaded with 0 again after the call.  Off: the stale register (wrong code).  Checked by make check. */
typedef unsigned int uint16;
typedef long sint32;
extern uint16 f_51BD0(uint16 a);
extern uint16 f_51BFE(uint16 a);
extern uint16 x_E100;

void f_10000(void)
{
	sint32 l;
	l = f_51BD0(1);
	l += f_51BFE(2);
	x_E100 = (uint16)(l >> 2);
}
