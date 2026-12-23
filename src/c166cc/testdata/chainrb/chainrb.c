/* CHAINRB: 'm = v = e', m a byte in memory and v a word register variable (R8-R15), stores m from the scratch
   the value was computed in (stock 069 f_369DA 0x36B0E: movbz r4, rl5; mov r8, r4; movb [0x821F], rl4).
   Off: the compiler stops ("chained assignment produced no register").  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 v_403A2[6];
extern uint8 v_4021F, v_403B6;

void f_369DA(void)
{
	uint16 t, s;
	s = 0;
	for (t = 0; t < 6; t++)
		s += v_403A2[t];
	v_4021F = s = (uint16)(uint8)(s / 6);
	if (s > 0x80)
		s = 0x80;
	v_403B6 = s;
}
