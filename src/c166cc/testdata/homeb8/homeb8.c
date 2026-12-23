/* HOMEB8 (support): a live homed word parameter in r8-r15 on the right of a byte read-modify-write through a
   pointer is copied first (mov r4, r13), then the byte is read and operated into (movb rl5, [r9]; addb rl5, rl4).
   Shape of f_6121E.  Off: no byte form of r13.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern void f_61192(uint8 c);
void f_40180(uint8 *p, uint16 inc, uint8 lim, uint8 code)
{
	if (*p < lim)
		*p += inc;
	if (*p >= lim)
		f_61192(code);
}
