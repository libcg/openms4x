/* MDLRB: the MDL read-back after a long product store goes to the pair's low register, here R2 (f_497D2:
   R4 still holds the c_708A6 copy, so the product takes R2:R3) */
extern unsigned long x_u32_E582;
extern unsigned x_E580, x_E586, x_E3C4;
extern const unsigned c_708A6;
void f_497D2(void) {
	x_E3C4 = c_708A6;
	x_E580 = 0x186A;
	x_u32_E582 = 20 * (unsigned long)x_E580;
	x_E586 = 0;
}
