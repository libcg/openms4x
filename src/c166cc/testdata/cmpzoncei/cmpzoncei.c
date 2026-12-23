/* R1.2t3b (CMPZONCEI): a byte global read only for one zero test is not held (CMPZONCE) only when it is in
   internal RAM; an ext-RAM one keeps its register, so the next byte load takes rl5 (stock: 069 f_24758 0x247A6,
   v_40153; f_41E32 0x41E52, v_401B3). Checked by `make check`. */
typedef unsigned char uint8;

extern uint8 v_40153, v_401BD;
extern volatile uint8 i_FBDC;
extern bit b_FD28_3;

void f_24798(void)
{
	if (v_40153 == 0) {
		if (b_FD28_3) {
			if (i_FBDC < 0x1F)
				v_401BD = 8;
		}
	}
}
