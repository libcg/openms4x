/* Skip IND2IND direct mem-to-mem copy for far/huge pointer sources. */
#include "../../../ms43/ms43.h"
struct Holder { const far_uint16 *src; uint16 *dst; };
void test_far_ind2ind(struct Holder *h, uint16 i, uint16 j) /* 430069: 0x10000 */
{
    h->dst[i] = h->src[j];
}
