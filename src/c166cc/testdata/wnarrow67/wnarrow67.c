extern unsigned char v_403B8, v_403D6, v_403C2;
extern const unsigned char c_70BEB;
unsigned char f_2FFEE(void);
void f_10000(void) {
	unsigned k, i, a, w;
	k = f_2FFEE(); i = f_2FFEE(); a = f_2FFEE(); w = f_2FFEE();
	if ((unsigned char)w >= c_70BEB)
		v_403B8 = 1;
	if ((unsigned char)a < v_403D6)
		a = v_403D6;
	v_403C2 = w;
	if ((unsigned char)w >= f_2FFEE())
		v_403C2 = a;
	v_403C2 = k + i + a + w;
}
