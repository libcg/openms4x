/* B8CALLRF (wrong-code fix): a byte-narrowed operation whose right side contains a call and whose left side
   does not makes the call first, then reads the left byte, then the operation:
   calls; ...; movb rl4, [K]; subb rl4, rl5.  Before, the left byte was loaded into rl4 before the call and
   reused after the call had clobbered it, so the operation used the call result as its left operand.
   Shape of the carved f_32C92 (scale expression, 069 0x33B9A area).  Off: the old order.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 f_5029A(const void *t);
extern const uint8 c_70B09, c_70B53;
extern const uint8 TB_70A00[];
extern uint8 v_E000, v_E002;

void f_10000(void)
{
	v_E000 = (uint8)(c_70B09 - ((uint16)((c_70B09 - f_5029A(TB_70A00)) * c_70B53) >> 8));
	v_E002 = (uint8)(c_70B09 + (uint8)f_5029A(TB_70A00));
}
