/* BFPTR (wrong-code fix): a bit-field reached through a pointer was read as its whole container word.  It is now
   extracted from the container; a one-bit field in a condition tests its bit in the loaded word (jnb rN.b).
   Off: the whole word (wrong code).  Checked by make check. */
typedef unsigned int uint16;
struct w0 { uint16 lo:8, b8:1, hi:7; };
struct rec { struct w0 w; uint16 v; };
extern uint16 x_E100, x_E102;

void f_10000(struct rec *p)
{
	if (p->w.b8)
		x_E100 = 1;
	x_E102 = p->w.hi;
}
