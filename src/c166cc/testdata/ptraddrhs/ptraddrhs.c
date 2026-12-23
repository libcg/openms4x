/* PTRADDRHS: a byte store "*p = x + *p" through a pointer register variable, x computed: x is computed first, then
   *p is loaded into a scratch byte register and x is added into it, "movb rl5, [r7]; addb rl5, rl4; movb [r7], rl5"
   (069 f_45D28 0x46944, 037 f37_4A9EA). Off: "addb rl4, rl5; movb [r7], rl4". Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 *x_E000;
void f_45D28(uint16 n)
{
	uint8 *q = x_E000;
	*q = (uint8)(0x10 + n) + *q;
}
