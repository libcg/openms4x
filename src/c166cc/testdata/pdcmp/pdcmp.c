/* R6 PDCMP: a compare whose right side reads through a pointer taken from a table reads it as a memory operand
   through R2/R3 (the shape of f_3A61A 069 0x3A7A8 / 037 0x3CB62). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;

struct bp { const uint8 *a, *b; const uint16 *w; };
extern const struct bp c_6CC14[];
extern uint8 y_40402, y_40C70;
extern uint16 w_40C6E;

void f_10000(void)
{
	if (*c_6CC14[y_40402].a > *c_6CC14[y_40402].b)
		y_40C70 = 1;
	if (w_40C6E == *c_6CC14[y_40402].w)
		y_40C70 = 2;
}
