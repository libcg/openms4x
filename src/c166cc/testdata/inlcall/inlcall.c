/* INLCALL (support fix): a function whose only calls are inline functions keeps its register parameters in their
   argument registers; an inline is expanded in place and clobbers nothing (stock 069 f_46E16: `addr` stays in
   r12:r13 next to `b_FD52_5 = nzb(p->flag)`). Off: the inline counts as a call and a parameter used twice moves
   to a saved pair (here `mov r8, r12; mov r9, r13` with r8/r9 pushed; in f_46E16, with r6/r8/r9 taken, the
   compiler failed with StopIteration). Checked by `make check`. */
typedef unsigned char uint8; typedef unsigned int uint16; typedef unsigned long uint32;
inline bit nzb(uint8 x) { return x != 0; }
extern bit b_FD52_5;
extern uint8 v_40100;
extern uint32 v_40104;
void f_40000(uint32 a, const uint8 *p)
{
	b_FD52_5 = nzb(*p);
	v_40104 = a;
	v_40100 = (uint8)a;
}
