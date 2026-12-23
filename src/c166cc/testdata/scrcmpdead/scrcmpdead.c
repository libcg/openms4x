/* SCRCMPDEAD: block scratch locals that only feed the == compare of the block's if are free once the compare
   is evaluated, so the arm reuses r4 (stock 069 f_15CA8 0x15CD2: mov r4, [lim]; mov r5, [cal]; cmp r4, r5;
   movb rl4, #0x80).  Off: the locals stay held to the end of the block and the arm takes rl3.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern const uint16 c_7081C;
extern uint16 v_40524;
extern uint8 x_E605;

void f_15CA8(void)
{
	{ uint16 l_ = v_40524, c_ = c_7081C;
	if (l_ == c_)
		x_E605 = 0x80;
	else
		x_E605 = 0; }
	x_E605 |= 1;
}
