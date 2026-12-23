/* MDHPROT: storing MDH from a 32-bit product shifted right by 16 protects r4:r5 against subsequent
   word allocations up to a label or call (f_30030 0x302FE / 037 f37_2EF2C 0x2F1E4). */
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint16 v_407E8, x_E1D8[2], x_E1DC[2];
void f_5AF00(void)
{
    v_407E8 = (uint16)(((uint32)100 * 0x1900) >> 16);
    x_E1D8[0] = 0x8000;
    x_E1D8[1] = 0x8000;
    x_E1DC[0] = 0x8000;
    x_E1DC[1] = 0x8000;
}
