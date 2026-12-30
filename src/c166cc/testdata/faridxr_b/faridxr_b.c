/* Handle 1-byte register indices in FARIDXR far byte pointer loads. */
#include "../../../ms43/ms43.h"
extern uint8 f_callee(uint8 x); /* 430069: 0x10100 */
uint8 test_faridxr_b(const far_uint8 *p, uint8 n) /* 430069: 0x10000 */
{
    uint8 i, s = 0;
    for (i = 0; i < n; i++)
        s += f_callee(p[i]);
    return s;
}
