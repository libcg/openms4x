extern unsigned int v_4084A, v_40840;
extern unsigned int c_706B4;
extern unsigned char v_40425;
extern unsigned int f_11184(unsigned int a, unsigned int b);
void f_10000(void) {
	if (v_4084A == 0) {
		if (v_40840 < 0x8000)
			v_40840 = f_11184(v_40840, c_706B4 << v_40425);
	}
}
