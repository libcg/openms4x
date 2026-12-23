typedef unsigned char uint8;
typedef unsigned int uint16;
struct s4 { uint16 a, b, c; };
extern uint16 w_40C20;
extern uint16 w_40C22;
extern uint16 f_51B8E(uint16 a, uint16 b);
void f_10000(struct s4 *p)
{
	w_40C20 = f_51B8E(p->a, (p->b + w_40C22) >> 1);
}
