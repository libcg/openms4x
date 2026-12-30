/* Divide power-of-two pointer differences by shifting. */
#include "../../../ms43/ms43.h"
sint16 test_ptrdiff(uint16 *a, uint16 *b) /* 430069: 0x10000 */
{
    return a - b;
}
