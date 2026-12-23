/* BITCALLASG: assigning a non-inlined bit-returning function call to a bit variable emits calls + bmov dst, PSW.6. */
typedef unsigned short uint16;
extern bit b37_FD4A_14;
extern bit f37_3FC24(uint16 a);

void f37_3FA8C(void)
{
    b37_FD4A_14 = f37_3FC24(1);
}
