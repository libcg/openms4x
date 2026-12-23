/* LCSH: a long compound shift through a pointer or on a long in memory shifts the whole long.  >>= 8 through a
   pointer is the byte-move form (high word stored first); other counts, <<= and memory longs are x = x op k.
   Off: only the low word was shifted, and a memory long did not compile (no f_10003 in the off output).
   Checked by make check. */
typedef unsigned int uint16;
typedef unsigned long uint32;
typedef long sint32;
struct rec { uint32 a; sint32 s; };
extern uint32 x_u32_E100;

void f_10000(struct rec *p)
{
	p->a >>= 8;
}

void f_10001(struct rec *p)
{
	p->s >>= 8;
}

void f_10002(struct rec *p)
{
	p->a <<= 3;
}

void f_10003(void)
{
	x_u32_E100 >>= 8;
}
