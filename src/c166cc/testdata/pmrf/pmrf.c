/* PMRF: a long / huge pointer compare whose right side is a member read through a pointer (p->f, *p) and whose
   left side is not a memory read (a register variable, a cast, an operator) loads the right side first, then the
   left, then subtracts (stock 069 f_46E16 0x46E32: huge pointer register variable and `addr + len - 1`;
   f_34C8C 0x3585E: a widened word). Off: the left is loaded first. Checked by `make check`. */
typedef unsigned char uint8; typedef unsigned int uint16; typedef unsigned long uint32; typedef unsigned char huge_uint8;
struct rng { const huge_uint8 *lo, *hi; uint8 a; };
struct cnt { uint32 t; uint8 k; };
extern uint8 v_40100;
extern uint16 v_40102;
void f_40000(const huge_uint8 *addr, uint16 len, const struct rng *p)
{
	if (addr >= p->lo && addr + len - 1 <= p->hi)
		v_40100 = p->a;
}
void f_40040(struct cnt *p)
{
	if ((uint32)v_40102 > p->t)
		v_40100 = p->k;
}
