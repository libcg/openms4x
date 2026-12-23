extern unsigned char v_403A2[6], v_40186;
extern unsigned v_40300, v_40302;
unsigned char f_2FFEE(void);
void f_2FFF0(unsigned x);
void f_10000(void) {
	unsigned k, i, a, w;
	k = f_2FFEE(); i = f_2FFEE();
	a = v_403A2[i];
	w = v_403A2[v_40186];
	f_2FFF0(a + w + i + k);
	v_40300 = a;
	v_40302 = w;
}
