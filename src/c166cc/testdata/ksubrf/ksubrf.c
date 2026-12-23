/* R5.12g2 KSUBRF: `K - x` passed in a parameter register, x a word member read through a pointer, loads x
   first, then `mov r13,#K; sub r13,r4` (the shape of f_59630 069 0x597C2). Checked by `make check`. */
typedef unsigned int uint16;

struct rec { uint16 a, b, c, d, w; };
extern struct rec *w_40C72;
extern uint16 w_40C62, w_40C70;
extern uint16 f_51BFE(uint16 a, uint16 b);

void f_10000(void)
{
	struct rec *p = w_40C72;
	w_40C70 = f_51BFE(w_40C62, 0x8000 - p->w);
}
