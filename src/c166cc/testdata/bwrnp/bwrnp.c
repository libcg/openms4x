/* BWRNP: a word read through a pointer and stored to a bit-addressable RAM word (0xFD00-0xFDFF) leaves no
   descriptor, so the next load reuses the register (f_40300: r4 twice). A value from a named word keeps its
   descriptor (f_40100: r4 then r5), as does a store to other RAM (f_40400). Off: f_40300 also takes r5.
   Checked by `make check`. */
typedef unsigned int uint16;
struct s { uint16 a, b, c, d; };
extern uint16 i_FDAE, i_FDB0, x_E404, x_E406, x_E400, x_E402;
void f_40100(void)
{
	i_FDAE = x_E400;
	i_FDB0 = x_E402;
}
void f_40300(struct s *p)
{
	i_FDAE = p->c;
	i_FDB0 = p->d;
}
void f_40400(struct s *p)
{
	x_E404 = p->c;
	x_E406 = p->d;
}
