/* R7.7b (POPLATE): with more than one call-containing argument the pushed ones are popped after the
   call-free arguments are in place (stock: 069 f_16C0A 0x16D50 and 0x16D86, `mov r13, r4; mov r12, [0xE144];
   mov r14, [r0+]`, 037 twin f37_16318 0x1648A/0x164C0; 069 f_2C2E0 0x2C42C, `movbz r12, rl4;
   movbs r14, [0x820A]; mov r13, [r0+]`, 037 twin f37_307DC 0x30914). No stock site pops before a call-free
   argument. Here the third argument is pushed, the second is the last call, and x_E144 goes to r12 before the
   pop into r14. Checked by `make check`. */
typedef unsigned short uint16;

extern uint16 x_E13A, x_E144, x_E148;
extern uint16 f_51184(uint16 a, uint16 b), f_51380(uint16 a, uint16 b, uint16 c);   /* add_u16_sat, muldiv_u16_sat */
extern uint16 f_5049A(const uint16 *t, uint16 x, uint16 y);                          /* tab_dmap_ww_u16 */
extern const uint16 c_6C2D2[];

uint16 f_16C0A(void)
{
	return f_51380(x_E144, f_5049A(c_6C2D2, x_E144, x_E148), f_51184(x_E144, x_E13A >> 4));
}
