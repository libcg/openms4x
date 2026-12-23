/* DIVFIRSTR: a dividend that is a word register variable (R6-R15), or one shifted left by a constant, is evaluated
   after the divisor (stock 069 f_369DA 0x36B04: mov r4, #6; mov r5, r8; mov MDL, r5; divu r4; 0x36A2A: the call
   first, then mov r9, r8; shl r9, #7; stock 069 f_35C84 0x3692E: mov r4, #12; mov r5, r7; mov MDL, r5; divu r4).
   Off: dividend first.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 f_50262(uint16 a, uint16 b);
extern uint16 v_403A2[6];
extern uint16 v_40C1C, v_40C1E;
extern uint8 v_403B4;

void f_369DA(void)
{
	uint16 t, s;
	s = 0;
	for (t = 0; t < 6; t++)
		s += v_403A2[t];
	t = (s << 7) / f_50262(0x1D, 0x3CBB);
	v_40C1C = t;
	s = s / 6;
	v_40C1E = s;
}

void f_35C84(void)
{
	uint16 a, b, v, d;
	a = f_50262(0, 0);
	b = v_40C1E;
	v = 0;
	for (d = 0; d < 6; d++)
		v += v_403A2[d];
	v_403B4 = ~(v / 12);
	v_40C1C = a + b;
}
