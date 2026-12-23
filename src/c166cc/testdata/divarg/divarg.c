/* R5 DIVARG: a quotient passed as a call argument is formed in its parameter register; the dividend, a member
   read through a pointer, is loaded there (the shape of f_3A61A 069 0x3AD64). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;

struct rec { uint16 a, b; };
extern struct rec *w_40C72;
extern uint16 w_40C70;
extern const uint8 y_70B70;
extern uint16 f_51840(uint16 a, uint16 b);

void f_10000(void)
{
	struct rec *p = w_40C72;
	w_40C70 = f_51840(p->b / 100, y_70B70);
}
