/* Support huge-pointer long compound +=/-= via --far-long-helper. */
#include "../../../ms43/ms43.h"
typedef unsigned long huge_uint32;
extern uint32 l_F800;
void test_huge_ladd(void) /* 430069: 0x10000 */
{
    *(huge_uint32 *)&l_F800 += 5;
}
