extern unsigned int x_E0EA[];
extern unsigned char v_40089, v_40425;
extern unsigned int v_40840;
extern unsigned int f_11184(unsigned int a, unsigned int b);
void f_10000(void) {
	v_40840 = f_11184(v_40840, x_E0EA[v_40089] >> (unsigned char)(5 - v_40425));
}
