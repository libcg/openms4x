/* R6 PDCMPL: a compare of a plain operand (a frame local, or p->m with p a register variable) with
   `*x`, x a near pointer read from a table or a member: the pointer is loaded first, then the plain operand,
   then `cmp rL, [rP]` (the shape of f_34C8C 069 0x355B4 and f_36E88 0x372FE). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;
struct rec { uint8 pad[0x164]; uint8 a, b, c, d; };
struct pt { const uint8 *p0, *p2, *p4, *p6; };
extern uint8 y_40433, y_40402;
extern const uint16 *const c_6CC20[];

extern void f_10100(uint16 *q);

void f_10000(struct rec *r, const struct pt *t)
{
	if (r->a < *t->p6) y_40402 = 1;
	auto uint16 q;
	q = r->b;
	f_10100(&q);
	if (q <= *c_6CC20[y_40433]) y_40402 = 2;
}
