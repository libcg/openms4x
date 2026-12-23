/* FRARGNC: loading a frame variable directly into an argument register (r12-r15) does not cache it
   there, so a later argument using the same frame variable reloads it into a scratch register
   (f_5CA2E 0x5CCA8 / 037 f37_43586 0x437E8). */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 f_5029A(uint16 a);
extern uint16 f_5191A(uint16 *p, uint16 a, uint8 k);

void f_5AF00(uint16 *p)
{
    uint16 k;
    uint8 s, lo, hi;
    hi = f_5029A(1);
    lo = f_5029A(2);
    s = (uint8)(hi + lo);
    k = f_5191A(p, p[16], s);
    p[4] = k;
}
