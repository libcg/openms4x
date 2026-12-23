/* R12 BFBIT2: two one-bit fields of one global structure set from bit variables, one write directly after
   the other; the second reads the container into R2 (the shape of f_36E88 069 0x37786). Checked by `make check`. */
typedef unsigned int uint16;
typedef int bit;

struct w16 { uint16 lo:4, b4:1, b5:1, b6:1, hi:9; };
extern struct w16 s_40C6A;
extern bit b_FD3E_3, b_FD3E_4;

void f_10000(void)
{
	s_40C6A.b4 = b_FD3E_3;
	s_40C6A.b6 = b_FD3E_4;
}
