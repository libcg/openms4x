/* SCRLONG: a 4-byte local in a call-free inner block takes a scratch register pair (r4:r5). */
#include "../../../ms43/ms43.h"
#pragma c166cc leqlo on
extern const far_uint32 prog_end_marker; /* 430069: 0xEFFF0 */

_near uint8 test_scrlong(void) /* 430069: 0x022D0 */
{
    {
        uint32 m;
        m = prog_end_marker;
        return (m == 0x42244890L) ? 1 : (m == 0xFFFFFFFFL) ? 2 : 0;
    }
}
