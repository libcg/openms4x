/* LMDPROT: a long product stored from MDL (R10.16c) keeps the MDL read-back R4 and the high word R5 against word
   allocations up to a label or a call (f_3A296: the next word load goes to R2); a byte load may take RL4 (f_5E538) */
extern unsigned long xl_E378;
extern unsigned x_E0E4, x_E584, v_40F58;
extern unsigned char v_403F6, c_70A3F;
void f_10000(void) {
	xl_E378 = (unsigned long)(unsigned)(x_E0E4 << 3) * 0xCCCC;
	v_40F58 = x_E584;
	v_403F6 = c_70A3F;
}
