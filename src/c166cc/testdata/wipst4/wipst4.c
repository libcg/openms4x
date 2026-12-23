/* WIPST4: a byte widened to a word right after a word store from r4 (r4 holds the stored variable) is widened in
   place: movbz r5, rl5 (f_543F4 069 0x54434, 037 0x1D372). Off: movbz r4, rl5. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;
extern uint8 v_401F3, v_40110;
extern const uint8 c_70B10, c_70B1A;
extern uint16 v_4090C, x_EF10[2];
extern uint32 v_408FC;
extern bit b_FD9C_0, b_FD20_8, b_FD1E_2, b_FD1C_15;
extern void f_5437C(void);
void f_10000(void) {
	uint8 t;
	uint16 w;
	if (!b_FD1E_2 || b_FD1C_15) {
	if (!b_FD9C_0 && !b_FD20_8) {
		if ((x_EF10[0] & 0x0300) == 0x0200) {
			b_FD9C_0 = 1;
			if (c_70B1A == 2) {
				v_401F3 = c_70B10;
				v_4090C = (uint16)v_401F3 << 8;
				v_408FC = (uint32)v_401F3 * 0x0708;
			}
		}
	}
	}
}
