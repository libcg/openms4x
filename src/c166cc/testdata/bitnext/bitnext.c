/* R6.1h (BITNEXT): in the all-long estimate of branch relaxation (R6.1c) a JB/JNB whose target is the next
   instruction counts 6 bytes, not 8 (stock: 037 f37_32306 0x3232E jnb short at E = 242 instead of 254, and
   037 f37_32932 0x32940 jmpr short at E = 238 instead of 250, both spanning six such jumps; 069 f_5D668
   0x5D680 stays jmpa at E = 256). Here b_FD6C_2 = any2(b_FD2E_1, b_FD2E_7) with b_FD2E_7 just set gives
   `jb 0xFD2E.1, next`; the jnb over the then part is at E = 242 with the toggle on (short) and 244 off (long).
   Checked by `make check`. */
typedef unsigned char uint8;
typedef int bit;

extern uint8 x_E605, x_E60C;
extern bit b_FD4C_13, b_FD2E_1, b_FD2E_7, b_FD6C_2, b_FD4C_0, b_FD4C_1;

inline bit any2(bit a, bit b) { return a || b; }

void f_32930(void)
{
	if (b_FD4C_13) {
		b_FD2E_7 = 1;
		b_FD6C_2 = any2(b_FD2E_1, b_FD2E_7);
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
		b_FD4C_0 = 1;
		b_FD4C_1 = 1;
	}
	x_E60C = 11;
}
