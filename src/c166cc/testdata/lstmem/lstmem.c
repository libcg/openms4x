/* LSTMEM (wrong-code fix): a long stored into a long member at offset 0 of a frame struct or union is written
   to the frame words ([r0], [r0+#2]). Off: the frame address is taken as a register (`mov [r65536], r4`, an
   assemble error). Checked by `make check`. */
typedef unsigned int uint16; typedef unsigned long uint32;
extern uint16 x_E4AE, x_E4B0;
extern uint32 x_u32_E4C0;
struct fp { uint16 ofs, seg; };
union fpu { uint32 l; struct fp w; };
struct s2 { uint32 l; uint16 a; };
void f_40100(void)
{
	union fpu u;
	u.l = 0x1D195CUL;
	x_E4AE = u.w.ofs;
	x_E4B0 = u.w.seg;
}
void f_40200(void)
{
	struct s2 s;
	s.l = x_u32_E4C0;
	s.a = 1;
	x_E4AE = (uint16)s.l + s.a;
}
