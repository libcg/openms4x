/* Remap l_ 32-bit global addresses through the active version data map. */
#include "../../../ms43/ms43.h"
extern uint32 l_FDB0;
uint32 test_lmap(void) /* 430069: 0x10000 */
{
    return l_FDB0;
}
