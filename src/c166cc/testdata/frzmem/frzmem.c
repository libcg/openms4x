/* FRZMEM (wrong-code fix): a zero store or an ALU compound assignment to a member of a frame struct (R3.6) at an
   offset was emitted as a memory form that the C166 does not have (movb [r0+#0x0001], ZEROS; subb [r0+#0x0001],
   rl6) and did not assemble.  The zero goes through a register, and the compound assignment reads, operates and
   writes back through a register.  Off: the old forms (assembler error).  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 x_E000, x_E002;
struct fr { uint8 m, b; uint16 w; };
void f_401E0(void)
{
	auto struct fr f;
	uint8 avg;
	avg = x_E000;
	f.b = x_E002;
	if (avg > f.b)
		f.b = 0;
	else
		f.b -= avg;
	x_E002 = f.b;
}
