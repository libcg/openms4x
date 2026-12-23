/* NOLASTPARP: parameter at its last use on the RHS of a pointer dereference store (*p = v - k)
   is copied to a scratch register instead of mutating the argument register in place. */
typedef unsigned short uint16;

void f_5FDEA(uint16 *a, uint16 *b, uint16 v)
{
    *a = v;
    *b = v - 0x6393;
}
