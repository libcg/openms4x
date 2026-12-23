/* LMULDIV: (uint16)((uint32)a * K_mul / K_div) emits inline mulu + divlu r10. */
#include "../../../ms43/ms43.h"
#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2
extern uint8 rx[]; /* 430069: 0xF600 */
extern volatile uint16 PW3_FE36;
#pragma c166cc run E000
void test_lmuldiv(void) /* 430069: 0x08874 */
{
    PW3_FE36 = (uint16)((uint32)rx[3] * 0x12C0U / 0x00FFU);
}
