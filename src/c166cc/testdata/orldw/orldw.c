/* ORLDW: on the right of ||, a word register loaded for a CMP with an immediate is kept,
   so the next operand's load takes a fresh register (f_1AF9A 0x1B2DE / f37_1A5EE 0x1A8AA:
   x_E030 < 0xFFFF || x_E02E < 0xFFFF -> mov r5,[E030]; cmp; jcc; mov r2,[E02E]).
   Contrast: && chains are ANDLDD / not ORLDW (v_40824 <= 10 && x_E2DA still reuses). */
extern unsigned x_E030, x_E02E, v_40824, x_E2DA, v_40300;
extern bit b_FD16_10, b_FD16_11;
void f_10000(void) {
	if (b_FD16_10 || b_FD16_11 || x_E030 < 0xFFFF || x_E02E < 0xFFFF)
		v_40300 = 1;
	else
		v_40300 = 0;
	if (v_40824 <= 10 && x_E2DA != 0xFFFF)
		v_40300 = 0;
}
