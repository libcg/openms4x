extern unsigned char v_401D3, v_403C3[6];
extern unsigned v_40300, v_40302;
unsigned char f_2FFEE(void);
void f_10000(void) {
	unsigned k, i, a, w;
	k = f_2FFEE(); i = f_2FFEE();
	w = v_401D3 + (f_2FFEE() - 0x80);
	a = v_403C3[i] + f_2FFEE();
	v_40300 = w + k;
	v_40302 = a + i;
}
