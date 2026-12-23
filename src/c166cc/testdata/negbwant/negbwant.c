extern signed char v_40C01;
extern unsigned char v_401C5;
extern unsigned v_40300;
unsigned char f_2FFEE(void);
void f_10000(void) {
	unsigned k, i, a, w;
	k = f_2FFEE();
	w = -v_40C01;
	a = -f_2FFEE();
	i = -v_401C5 + 0x80;
	v_40300 = w + a + i + k;
}
