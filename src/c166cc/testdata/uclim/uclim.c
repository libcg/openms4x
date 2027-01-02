/* R6.1e (UCLIM2): the jump over the else part is a forward unconditional jmpr whose estimated distance E is
   244 in f_3D6B0 (stays short) and 246 in f_244C0 (becomes jmpa). Checked by `make -C src/c166cc check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef int bit;

extern uint8 x_E605, x_E606, x_E60C;
extern bit b_FD4C_13;
extern volatile uint8 i_FBF3;

void f_3D6B0(void)
{
	if (i_FBF3 == 0) {
		x_E606 = 7;
	} else {
		x_E605 = 1;
		x_E605 = 2;
		x_E605 = 3;
		x_E605 = 4;
		x_E605 = 5;
		x_E605 = 6;
		x_E605 = 7;
		x_E605 = 8;
		x_E605 = 9;
		x_E605 = 10;
		x_E605 = 11;
		x_E605 = 12;
		x_E605 = 13;
		x_E605 = 14;
		x_E605 = 15;
		x_E605 = 16;
		x_E605 = 17;
		x_E605 = 18;
		x_E605 = 19;
		x_E605 = 20;
		x_E605 = 21;
		x_E605 = 22;
		x_E605 = 23;
		x_E605 = 24;
		x_E605 = 25;
		x_E605 = 26;
		x_E605 = 27;
		x_E605 = 28;
		x_E605 = 29;
		x_E605 = 30;
		x_E605 = 31;
		x_E605 = 32;
		x_E605 = 33;
		x_E605 = 34;
		b_FD4C_13 = 0;
	}
	x_E60C = 11;
}

void f_244C0(void)
{
	if (i_FBF3 == 0) {
		x_E606 = 7;
	} else {
		x_E605 = 1;
		x_E605 = 2;
		x_E605 = 3;
		x_E605 = 4;
		x_E605 = 5;
		x_E605 = 6;
		x_E605 = 7;
		x_E605 = 8;
		x_E605 = 9;
		x_E605 = 10;
		x_E605 = 11;
		x_E605 = 12;
		x_E605 = 13;
		x_E605 = 14;
		x_E605 = 15;
		x_E605 = 16;
		x_E605 = 17;
		x_E605 = 18;
		x_E605 = 19;
		x_E605 = 20;
		x_E605 = 21;
		x_E605 = 22;
		x_E605 = 23;
		x_E605 = 24;
		x_E605 = 25;
		x_E605 = 26;
		x_E605 = 27;
		x_E605 = 28;
		x_E605 = 29;
		x_E605 = 30;
		x_E605 = 31;
		x_E605 = 32;
		x_E605 = 33;
		x_E605 = 34;
		b_FD4C_13 = 0;
		b_FD4C_13 = 1;
	}
	x_E60C = 11;
}
