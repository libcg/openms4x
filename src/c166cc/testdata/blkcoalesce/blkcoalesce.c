/* Coalesce non-overlapping block-scoped locals into shared saved regs. */
#include "../../../ms43/ms43.h"
extern uint16 getv(void); /* 430069: 0x10100 */
extern void usev(uint16 v); /* 430069: 0x10110 */
void test_blkcoalesce(void) /* 430069: 0x10000 */
{
    {
        uint16 a = getv();
        usev(a);
        usev(a);
    }
    {
        uint16 b = getv();
        usev(b);
        usev(b);
    }
}
