extern unsigned char v_401D3, v_401D6;
extern unsigned int v_40840;
extern unsigned char f_105B2(unsigned int a, unsigned char b);
extern unsigned char f_2BBA2(unsigned char a, unsigned char b);
void f_10000(void) {
	unsigned int acc;
	acc = ((unsigned int)f_105B2(0x4700, 1) - 0x80)
	    + (v_401D3 + ((unsigned int)f_2BBA2(v_401D6, 3) - 0x80));
	v_40840 = acc;
}
