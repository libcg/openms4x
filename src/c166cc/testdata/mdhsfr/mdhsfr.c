/* Store high word of a 32-bit product to an even SFR in short form. */
#include "../../../ms43/ms43.h"
extern volatile uint16 T1_FE52;
void test_mdhsfr(uint16 a, uint16 b) /* 430069: 0x10000 */
{
    T1_FE52 = (uint16)(((uint32)a * (uint32)b) >> 16);
}
