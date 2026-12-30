/* Use memory-to-memory word move when storing through r9. */
#include "../../../ms43/ms43.h"
extern uint16 w_F800;
extern void touch(uint16 *q); /* 430069: 0x10100 */
void test_r9memmove(uint16 *a, uint16 *b) /* 430069: 0x10000 */
{
    touch(a);
    *b = w_F800;
    touch(b);
}
