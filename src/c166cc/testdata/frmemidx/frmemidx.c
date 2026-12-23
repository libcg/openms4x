/* FRMEM refinement: byte 0 of a byte-indexed view of a frame local at [r0], ((uint8 *)&x)[0], copied to or from a
   plain memory byte is one memory-to-memory move, movb [r0], [m] / movb [m], [r0] (069 f_45D28 0x45E28, 0x464EC,
   0x468A2 and 0x4633C). Off (C166CC_FRMEM=0): through a register. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 x_E000, x_E002;
void f_45D28(void)
{
	auto uint16 t0;
	((uint8 *)&t0)[0] = x_E000;
	x_E002 = ((uint8 *)&t0)[0];
}
