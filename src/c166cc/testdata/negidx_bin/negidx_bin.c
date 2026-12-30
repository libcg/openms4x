/* Extend NEGIDX arg-register targeting to (-p->m) +/- x. */
#include "../../../ms43/ms43.h"
struct S { sint16 a; sint16 m; };
extern void sink(sint16 v); /* 430069: 0x10100 */
void test_negidx_bin(struct S *p, sint16 x) /* 430069: 0x10000 */
{
    sink((-p->m) + x);
}
