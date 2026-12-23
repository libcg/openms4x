typedef unsigned char uint8;
typedef unsigned int uint16;
struct row { const uint16 *a, *b, *c; uint8 pad[48]; };
extern const struct row c_6CB1C[];
extern uint8 y_40402;
extern uint16 w_40C20;
extern void f_10100(uint8 *q);
void f_10000(void)
{
	auto uint8 q;
	f_10100(&q);
	if (q <= *c_6CB1C[y_40402].a) w_40C20 = *c_6CB1C[y_40402].b;
}
extern uint16 f_51B8E(uint16 a, uint16 b);
void f_10200(void)
{
	w_40C20 = f_51B8E(*c_6CB1C[y_40402].a, (*c_6CB1C[y_40402].b + *c_6CB1C[y_40402].c) >> 1);
}
