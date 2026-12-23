/* TERNBWJ: a byte ternary passed to a word parameter whose arms are both byte arithmetic meets in one byte
   register and is widened once after the join (`addb rl4, #0x80` in each arm, then `movbz r13, rl4`;
   stock 069 f_16BB8 0x16BFE). Off: each arm widens into r13 (TERNBW). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 f_51C00(uint16 t, uint16 x);
extern const uint8 c_70B1B, c_70B1C;
extern uint8 v_40101, v_40098;

void f_16BB8(void)
{
	v_40098 = f_51C00(0x1234, c_70B1B == 0 ? (uint8)(v_40101 + 0x80) : (uint8)(c_70B1C + 0x80));
}
