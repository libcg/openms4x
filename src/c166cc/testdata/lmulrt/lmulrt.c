/* LMULRT: a product with a 32-bit cast operand is multiplied at run time with mulu, not folded.  Stock: 069 f_30030
   0x302F4 `mov r4,#0x0064; mov r2,#0x1900; mulu r4,r2; mov r5,[MDH]; mov r4,[MDL]; mov [0x87E8],MDH` (037 0x2F1DA)
   and f_5E538 0x5E5A4 `mov r4,#0x0014; mov r2,#0x186A; mulu r4,r2` into the x_E582 pair (037 0x53B62).
   Off -> the folded constant. */
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint16 v_407E8;
extern uint32 x_E582;
void f_5AF00(void)
{
	v_407E8 = (uint16)(((uint32)100 * 0x1900) >> 16);
}
void f_5AF10(void)
{
	x_E582 = (uint32)20 * 0x186A;
}
