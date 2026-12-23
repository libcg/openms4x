/* ROLPRIOR: _rol(v, _prior(v)) of one variable: the count _prior(v) is evaluated first, then v is copied into a
   scratch register and rotated, "prior r4, r8; mov r5, r8; rol r5, r4" (069 f_45D28 0x465EC, 037 f37_4A9EA 0x4B2AE).
   Off: v is copied first, "mov r4, r8; prior r5, r8; rol r4, r5". Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 x_E000;
uint16 f_45D28(void)
{
	uint16 i = x_E000;
	if ((_rol(i, _prior(i)) << 1) == 0)
		return 1;
	return i;
}
