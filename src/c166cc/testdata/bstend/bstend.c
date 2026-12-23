/* BSTEND (scoped pragma): a byte variable stored straight from a call result stops protecting its register after the
   statement that stored it when the variable is not read again, so the next byte load reuses rl4 (f_543F4 069
   0x554C0: x_EFEC = f_51434(...); i_FDAE = 0; if (i_FB54 == 3)). Without the pragma, or off: rl5. */
extern unsigned char f_51434(unsigned int a, unsigned char b);
extern unsigned int x_E040;
extern const unsigned char c_709B0;
extern unsigned char x_EFEC, i_FB54;
extern unsigned int i_FDAE;
#pragma c166cc bstend on
void f_10000(void) {
	x_EFEC = f_51434(x_E040, c_709B0);
	i_FDAE = 0;
	if (i_FB54 == 3)
		x_EFEC = 1;
}
