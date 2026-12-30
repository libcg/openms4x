/* Variable-count 32-bit shifts and bare expression statements. */
#include "../../../ms43/ms43.h"
uint32 test_lshift_var(uint32 x, uint16 n) /* 430069: 0x10000 */
{
    x;
    return (x << n) ^ (x >> n);
}
