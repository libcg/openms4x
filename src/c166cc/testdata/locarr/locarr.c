/* LOCARR (wrong-code fix): a local array is a frame variable; a variable index adds the frame pointer r0.
   Off: no frame, the elements are addressed through r12 / an unbased index register. Checked by `make check`. */
typedef unsigned char uint8; typedef unsigned int uint16; typedef unsigned long uint32;
extern uint16 x_E4AE;
extern uint32 x_u32_E4C0;
void f_40100(void)
{
	uint32 a[2];
	a[0] = x_u32_E4C0;
	a[1] = 5;
	x_E4AE = (uint16)a[1] + (uint16)a[0];
}
void f_40300(uint16 i)
{
	uint16 b[4];
	uint16 k = 7;
	b[i] = x_E4AE;
	b[3] = k;
	x_E4AE = b[i] + b[3];
}
void f_40400(uint16 i)
{
	uint32 a[3];
	uint8 c[4];
	a[i] = x_u32_E4C0;
	c[i] = 1;
	x_E4AE = (uint16)a[i] + c[i];
}
