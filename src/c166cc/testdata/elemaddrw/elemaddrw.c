/* ELEMADDRW: &arr[i] of a near struct array scales i first and loads #base into want. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef short sint16;

struct stub { uint16 w[18]; };
extern struct stub pins[5]; /* 430069: 0xF900 */
extern void take(uint16 a, uint16 *p); /* 430069: 0x10100 */

void f_elemaddrw(sint16 i) /* 430069: 0x10000 */
{
    take(1, (uint16 *)&pins[i]);
}
