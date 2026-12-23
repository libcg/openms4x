/* R10.21e ZXIND (scoped pragma #pragma c166cc zxind): an unsigned word read through a pointer,
   widened to a long argument, is loaded into the scratch pair (r4:r5), zero-extended there,
   and copied to the argument pair (f_1EC24 069 0x1ECEC / 037 0x1F506). Checked by `make check`. */
typedef unsigned int uint16;
typedef unsigned long uint32;

struct rec { uint16 a; uint16 b; uint16 c; };
extern uint16 f_5127A(uint16 a, uint16 b, uint32 c);

void f_10000(struct rec *p)
{
#pragma c166cc zxind
	p->c = f_5127A(p->a, 0xFFFF, (uint32)p->b << 8);
#pragma c166cc zxind off
}
