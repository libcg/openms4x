/* HUGERFDDB: byte compare of two reads through huge pointer register variables evaluates RHS first (cmpb rl5, rl4).
   Off: evaluates LHS first (cmpb rl4, rl5). Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned char huge_uint8;
uint16 f(volatile huge_uint8 *d) /* 430069: 0x0B6A4 */
{
    while (*d != *d)
        ;
    return 0;
}
