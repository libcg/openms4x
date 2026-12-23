/* KCMPLDW: a word variable loaded and compared with an immediate, followed only by conditional jumps, keeps its
   register against the next load of a variable when it is read again after the current statement (f_29A00,
   f_2EF40); a variable not read again gives its register up (ds2_diag f_26B64: v_40824 then x_E2DA in r4) */
extern unsigned x_E1F2, x_E2DA, v_40824, v_40300;
extern unsigned char v_40186;
extern const unsigned c_6C6A8[];
extern const unsigned char c_6C690[];
void f_10000(void) {
	unsigned s;
	if (x_E1F2 != 0xFFFF) {
		v_40300 |= c_6C6A8[c_6C690[v_40186]];
		s = x_E1F2;
		v_40300 += s;
	}
	if (v_40824 <= 10 && x_E2DA != 0xFFFF)
		v_40300 = 0;
}
