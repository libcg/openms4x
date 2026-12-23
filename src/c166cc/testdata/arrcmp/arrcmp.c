/* R6.ARRCMP: an array named on the right of == / != is its address (C: the array decays to a pointer to its
   first element), compared as an immediate (`cmp r7, #0x8C6A` in f_5CD9E 069 0x5CDB4); it was compared with the
   word stored at that address. Checked by `make check`. */
typedef unsigned int uint16;

struct rec { uint16 a; uint16 b; };
extern struct rec bkb_40C6A[2];

void f_10000(struct rec *p)
{
	if (p == bkb_40C6A)
		p->a = 1;
	else
		p->b = 1;
}
