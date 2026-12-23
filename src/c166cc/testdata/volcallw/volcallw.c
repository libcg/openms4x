extern volatile unsigned int x_vol_E2B4;
extern volatile unsigned int v_vol_40926;
extern const unsigned int c_706A6;
extern unsigned int f_11BFE(unsigned int a, unsigned int b);
void f_10000(void) {
	x_vol_E2B4 = f_11BFE(0x8000, v_vol_40926);
	v_vol_40926 = v_vol_40926 + c_706A6;
}
