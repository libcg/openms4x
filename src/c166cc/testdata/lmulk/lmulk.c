/* LMULK (wrong-code fix): cval folded a product with a 32-bit operand in 16 bits, so `(uint32)100 * 0x1900`
   (0x9C400) became 0xC400 and its high word 0.  Checked with C166CC_LMULRT=0 (fold kept): on -> 9 through the
   32-bit fold, off -> the wrong `mov [m], ZEROS`. */
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint16 v_407E8;
void f_5AF00(void)
{
	v_407E8 = (uint16)(((uint32)100 * 0x1900) >> 16);
}
