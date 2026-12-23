typedef unsigned char uint8;
typedef unsigned int uint16;
struct row { const uint16 *a, *b; uint8 pad[50]; };
extern const struct row c_6CB1C[];
extern uint8 y_40402;
extern uint16 w_40C20;
void f_10000(void)
{
	w_40C20 = *c_6CB1C[y_40402].a + *c_6CB1C[y_40402].b;
}
