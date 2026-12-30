/* Support register-allocated local bit variables. */
#include "../../../ms43/ms43.h"
extern void touch(void); /* 430069: 0x10100 */
uint8 test_regbit(uint16 a) /* 430069: 0x10000 */
{
    bit flag = 0;
    if (a > 10)
        flag = 1;
    touch();
    if (flag)
        return 1;
    return 0;
}
