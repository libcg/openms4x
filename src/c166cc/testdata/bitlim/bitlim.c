/* R6.1g (BITLIM2): a forward JB/JNB keeps its short form up to an estimated distance E = 242 (stock: short at
   E = 242 in f_3E2BA, f_35C84, f_38F34, f_41E32, f_6509E, f_1E3B0; long from E = 244, f_3BDB2, f_5B62E).
   Here the jnb over the then part is at E = 242 in f_3E2B0 (stays short) and 244 in f_3BDB0 (becomes long).
   Checked by `make check`. */
typedef unsigned char uint8;
typedef int bit;

extern uint8 x_E605, x_E60C;
extern bit b_FD4C_13, b_FD4C_0;

void f_3E2B0(void)
{
	if (b_FD4C_13) {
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
	}
	x_E60C = 11;
}

void f_3BDB0(void)
{
	if (b_FD4C_13) {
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
		b_FD4C_0 = 1;
	}
	x_E60C = 11;
}
