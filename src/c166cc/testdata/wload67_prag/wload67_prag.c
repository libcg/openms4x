/* #pragma c166cc wload67: indirect byte struct fields assigned to r6/r7 load via scratch rl4. */
#include "../../../ms43/ms43.h"
#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2
struct ent { uint8 a, b, c, d; };
extern struct ent *cur_p; /* 430069: 0xF902 */
void sink(uint16 x, uint16 y); /* 430069: 0x08D20 */
#pragma c166cc run E000
void test_wload67_prag(void) /* 430069: 0x08C6E */
{
    struct ent *p;
    uint16 x, y, z;
#pragma c166cc wload67
    p = cur_p;
    y = p->a;
    x = p->c;
    z = p->d;
    sink(y, z);
    sink(x, z);
#pragma c166cc wload67 off
}
