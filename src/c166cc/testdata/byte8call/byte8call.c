/* BYTE8CALL: a byte register variable in R8/R9 (read through a scratch copy, R3.7b) compared with a call is
   compared after the call, as WNARROW67 does for R6/R7 words (`calls f; mov r5, r8; cmpb rl5, rl4`; stock 069
   f_53A3A 0x53B3A and 0x53B62). Off: the copy is made before the call, which clobbers it. Checked by `make check`. */
typedef unsigned char uint8;
extern uint8 f_5029A(void), f_51174(uint8 a, uint8 b);
extern uint8 v_4002A, v_400B0;
extern const uint8 c_7130A;

void f_53A3A(void)
{
	uint8 a, b, v;
	a = f_5029A();
	b = f_5029A();
	v = f_5029A();
	if (v > f_51174(v_4002A, c_7130A)) {
	} else
		v = f_51174(v_4002A, c_7130A);
	v_400B0 = v;
	v_400B0 = a;
	v_400B0 = b;
}
