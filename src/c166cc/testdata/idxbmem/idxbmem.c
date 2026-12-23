/* IDXBMEM: a byte variable used as an array index is widened into a register (movbz) before it is added to the
   base address.  Off: it was added as a word (add rX, [byte]), which also reads the next byte.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
struct rec { uint16 w; uint8 a[6]; };
extern uint8 x_E101, x_E102;

void f_10000(struct rec *p)
{
	x_E102 = p->a[x_E101];
}
