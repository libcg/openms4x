#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2
typedef unsigned short uint16;
typedef unsigned long uint32;
typedef uint16 (*fn_t)(uint32 a);
extern void *const ops_E246[3];

uint16 n_0AA94(uint16 k)
{
    uint32 a;
    a = 0x200000UL;
    return ((fn_t)ops_E246[k])(a);
}
