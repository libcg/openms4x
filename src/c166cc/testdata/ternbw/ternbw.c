/* TERNBW (support fix): a byte ternary passed as a word argument (R12-R15, no byte form) widens each arm
   straight into the argument register, `movbz r13, [m]` / `movbz r13, rl4` (stock: 069 f_52E70 0x52EC4 and
   0x52EE8, 037 f37_5283C).  Off: the compiler stops with "no byte form of r13".  Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 f_51BFE(uint16 a, uint16 b);
extern uint16 v_406A0, x_E536;
extern const uint8 c_71311;
extern uint8 v_40057;

void f_52E70(void)
{
	v_40057 = f_51BFE((uint8)((x_E536 & 0x3FF) >> 2),
	                      (uint8)(v_406A0 >> 2) > c_71311 ? c_71311 : (uint8)(v_406A0 >> 2));
}
