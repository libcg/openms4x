/* R10 LCMPCALL: a long compare whose right side is a call runs the call first, then loads the left side into
   another register pair (the shape of 069 0x3AA6C / 037 0x3CDF6). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;

extern uint16 w_40C6E;
extern uint8 y_40C70;
extern uint32 f_51BDA(uint32 a, uint32 b);

void f_10000(void)
{
	if ((uint32)w_40C6E > f_51BDA(5, 0x842))
		y_40C70 = 1;
}
