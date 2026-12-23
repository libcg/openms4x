/* R5.9c (TERNRELOAD): after a compare of two non-constant operands the true arm of a ?: reads its memory
   operand again instead of reusing the compare register (stock: 069 f_16C0A 0x16C30 and 0x16C5C into r12,
   037 twin f37_16318; 069 f_19102 0x1935E and 0x193D6 into r4, 037 twin f37_18922 0x18B7C/0x18BF4; 069
   f_543F4 0x54BB2 and 0x54CEA; 069 f_58BE2 0x58E4E, f_1B3FC 0x1BABC and f_5D12C 0x5D39C into rl6). A compare
   with a constant keeps the register (069 f_5D12C 0x5D5E2, `cmp r4, #0xFFFF; ...; mov r9, r4`).
   Checked by `make check`. */
typedef unsigned short uint16;

extern uint16 v_405AE, v_405B0, x_E148;
extern uint16 f_51BFE(uint16 a, uint16 b);   /* sub_u16_sat */

void f_16C0A(void)
{
	x_E148 = f_51BFE(v_405AE < v_405B0 ? v_405AE : v_405B0, 0x0842);
}
