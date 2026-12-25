/* MEMSETLEAF: inline constant-count memset keeps the function a leaf and avoids cached r2. */
#include "../../../ms43/ms43.h"
void *memset(void *d, int c, uint16 n);
extern uint8 rx[]; /* 430069: 0xF600 */
extern uint8 buf[0x80]; /* 430069: 0xF92A */
extern uint16 tab[]; /* 430069: 0xE6B0 */
extern uint16 *out_a; /* 430069: 0xF900 */
extern uint16 *out_b; /* 430069: 0xF904 */
void test_memsetleaf(void) /* 430069: 0x08BA2 */
{
    uint16 a, b;
    a = rx[3] - 1;
    b = rx[4] - 1;
    out_a = &tab[a];
    out_b = &tab[b];
    memset(buf, 0, 0x80);
}
