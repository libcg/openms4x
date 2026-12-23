/* INDWIDEN (wrong-code fix): a byte value stored through a word pointer is widened first, as a store to a word
   variable is.  Stock: 069 f_5AF3C 0x5B162 `shr r4, #4; movbz r4, rl4; mov [r9+#0x0126], r4` (037 f37_41B12).
   Off: the byte register (or a word copy of a byte variable) was stored with a stale high byte. */
typedef unsigned char uint8;
typedef unsigned short uint16;
struct s { uint16 a; uint16 b; uint8 c; };
extern uint16 v_40100, v_40102;
void f_5AF00(struct s *p)
{
	p->b = (uint8)(p->a >> 4);
}
void f_5AF10(uint16 *p)
{
	*p = (uint8)(v_40100 >> 4);
}
void f_5AF20(uint16 *p)
{
	*p = (uint8)v_40100;
}
void f_5AF30(uint16 *p)
{
	*p = (uint8)(v_40100 + 3);
}
