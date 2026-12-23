/* R12 BFBIT: a one-bit field of a global structure set from a bit variable is one read-modify-write of the
   container, the shifted bit formed first (the shape of f_3A61A 069 0x3AE36 / f_36E88 0x37786). Checked by `make check`. */
typedef unsigned int uint16;
typedef int bit;

struct w16 { uint16 lo:10, b10:1, b11:1, hi:4; };
extern struct w16 s_40C6A;
extern bit b_FD42_5;

void f_10000(void)
{
	s_40C6A.b10 = b_FD42_5;
}
