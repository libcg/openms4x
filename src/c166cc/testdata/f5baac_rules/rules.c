/* BFWPTR, PIDXBASE, ADDIND (f_5BAAC 069 0x5BAAC / 037 0x42668). Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef signed int sint16;

struct w0 { uint16 b0:1, b1:1, rest:14; };
struct rec {
	struct w0 fl;
	sint16 sum;
	sint16 buf[8];
};
extern uint16 f_2FFEE(sint16 x);

void f_10000(struct rec *p)
{
	uint8 i;
	uint16 m = 0;

	p->fl.b0 = 1;
	for (i = 0; i < 4; i++)
		p->sum += p->buf[i];
	for (i = 0; i < 4; i++)
		m += f_2FFEE(p->buf[i]);
	p->fl.b0 = 0;
}
