/* Test for f_1E3B0 (069 0x1E3B0, 037 0x1EBCA): LZERO (scoped pragma) and ZXCALL (one-family rule). */
typedef unsigned int uint16;
typedef unsigned long uint32;
struct s { uint16 a; uint32 b; };
extern uint16 f_51840(uint16 x, uint16 y);
extern uint16 f_51480(uint32 x, uint16 y);

void f_10000(struct s *p)
{
    p->a = 0;
#pragma c166cc lzero
    p->b = 0;
#pragma c166cc lzero off
}

uint16 f_10001(uint16 a, uint16 b)
{
    return f_51480((uint32)f_51840(a, b), 0x0050);
}
