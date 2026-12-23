typedef unsigned int uint16;
typedef int sint16;
struct r { sint16 a, b; };
extern uint16 f_2FFEE(uint16 a);
extern uint16 w_40C20;
void f_10000(struct r *p, struct r *q, uint16 *st)
{
	uint16 d, e;
	d = f_2FFEE(q->a); e = f_2FFEE(d);
	if (f_2FFEE(p->a) > f_2FFEE(p->b))
		p->a -= p->b;
	else
		p->a = 0;
	if (f_2FFEE(q->a) < f_2FFEE(*st))
		d++;
	w_40C20 = d + e + q->b;
	*st = d;
}
