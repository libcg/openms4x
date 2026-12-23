typedef unsigned int uint16;
struct r { uint16 a, b, c; };
extern uint16 f_2FFEE(uint16 a);
void f_10000(struct r *p, uint16 d)
{
	p->b += f_2FFEE(d);
	p->c -= f_2FFEE(p->a);
}
