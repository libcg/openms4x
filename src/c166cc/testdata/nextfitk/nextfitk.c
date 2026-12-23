/* R1.3c2 (NEXTFITK): NEXTFIT moves the word allocation past the register of the `op [mem], rX` just emitted only
   while that register still holds a known constant (the mask of the op). Here r5 holds a computed difference, so
   the copy after `add [0x9FEA], r5` takes r5 again (stock: 069 f_24758 0x2478A, f_22404 0x22444; f_543F4 0x558A0
   for r2). Checked by `make check`. */
typedef unsigned short uint16;

extern uint16 v_41FEA, v_41FEE, x_E5AA;

void f_24770(void)
{
	v_41FEE++;
	if (v_41FEE != x_E5AA) {
		v_41FEA += x_E5AA - v_41FEE;
		v_41FEE = x_E5AA;
	}
}
