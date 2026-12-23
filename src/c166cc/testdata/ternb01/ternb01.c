/* TERNB01 (R8.2b): a byte ternary with two constant arms loads both as immediates, `movb rl4, #1 / movb rl4, #0`,
   not 0 from ZEROS (stock: 069 f_3F716 0x3F7E4, f_5C4E4 0x5C6C8, 037 0x4322A; the ZEROS form occurs nowhere).
   Off: `movb rl4, [0xFF1C]`. Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 f_51BBA(uint16 a, uint16 b);
extern uint8 v_404BD, v_404C0;
extern const uint8 c_70CD0, c_70CD1;
extern bit b_FD6A_11;

void f_3F7BA(void)
{
	if (v_404BD > c_70CD0 || (uint8)(f_51BBA(v_404BD, v_404C0) > c_70CD1 ? 1 : 0))
		b_FD6A_11 = 1;
}
