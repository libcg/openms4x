/* Free page register after FARLRD indirect long read. */
#include "../../../ms43/ms43.h"
typedef unsigned long far_uint32;
extern far_uint32 *p_F800;
uint32 test_farlrd_seg(uint32 a) /* 430069: 0x10000 */
{
    return a + *p_F800;
}
