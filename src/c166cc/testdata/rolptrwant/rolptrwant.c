/* Pass wanted argument register into _rol(*p++, n) and _rol(*p, n). */
#include "../../../ms43/ms43.h"
extern void sink(uint16 x); /* 430069: 0x10100 */
void test_rolptr(uint16 *p) /* 430069: 0x10000 */
{
    sink(_rol(*p++, 2));
    sink(_rol(*p, 3));
}
