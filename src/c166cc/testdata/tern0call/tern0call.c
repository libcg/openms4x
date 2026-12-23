/* TERN0CALL: word ternary (cond ? 0 : f()) loads 0 as immediate (#0), not ZEROS. */
#include "../../../ms43/ms43.h"
#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2
extern uint8 seen[0x80]; /* 430069: 0xF92A */
extern uint8 out_b; /* 430069: 0xF900 */
uint16 helper(uint16 x); /* 430069: 0x08D20 */
#pragma c166cc run E000
void test_tern0call(uint16 idx) /* 430069: 0x08C6E */
{
    out_b = (uint16)(seen[idx] ? 0 : helper(idx));
}
