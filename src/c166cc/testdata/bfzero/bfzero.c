/* R12 BFZERO: a bit-field of a global structure set to 0 is only the clear of the field, `mov rT, #~m;
   and [c], rT`, each write loading its own mask (the reset path of f_36E88 069 0x37900). Checked by `make check`. */
typedef unsigned int uint16;

struct w16 { uint16 lo:2, f2:2, f4:2, f6:2, hi:8; };
extern struct w16 s_40C6A, s_40DD8;

void f_10000(void)
{
	s_40C6A.f4 = 0; s_40DD8.f4 = 0;
	s_40C6A.f6 = 0; s_40DD8.f6 = 0;
}
