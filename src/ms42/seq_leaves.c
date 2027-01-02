/* seq_leaves.c - MS42 state reset and flag setup sequences. */
#include "ms42.h"
#include "globals.h"

extern uint8 v_C372, v_C371, v_C378, v_C377, v_C376;
extern bit b_FD42_8, b_FD42_0, b_FD10_12;
extern const uint8 c_4831A;
extern uint8 v_C1D7, v_C1D8, v_C1DB;
extern uint16 w_E258, w_FD54;
extern bit b_FD54_7, b_FD54_8, b_FD54_13;
extern uint16 w_FD36, w_E33C, w_E426;
extern bit b_FD36_4, b_FD4C_10, b_FD38_3;

void f_149BA(void) /* 0110C6: 0x149BA */
{
    v_C372 = 0;
    v_C371 = 0;
    b_FD42_8 = 0;
    v_C378 = 0;
    v_C377 = 0;
    v_C376 = 3;
#if SW_GEN >= 0x0110AB
    if (b_FD42_0 && c_4831A == 0)
        b_FD10_12 = 0;
    else
        b_FD10_12 = 1;
#endif
}

void f_19B4E(void) /* 0110C6: 0x19B4E */
{
    v_C1D7 = 0;
    v_C1D8 = 0;
    w_E258 = 0;
    w_FD54 &= 0xC440;
    if (v_C1DB != 1) {
        b_FD54_7 = 1;
        return;
    }
    b_FD54_8 = 1;
    b_FD54_13 = 1;
}

uint16 f_31490(void) /* 0110C6: 0x31490 */
{
    w_FD36 &= 0x8FF8;
    b_FD36_4 = 1;
    if (b_FD4C_10)
        w_E33C &= 0xBFFF;
    else
        w_E426 &= 0xBFFF;
    b_FD38_3 = 0;
    return 0;
}
