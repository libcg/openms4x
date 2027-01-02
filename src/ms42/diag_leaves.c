/* diag_leaves.c - MS42 fault-monitor check leaves, timer setup, and small state leaves. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern void f_24BD6(uint8 *p);
extern uint8 v_C7A6[], v_C812[], v_C6B6[], v_C70A[], v_C6C2[], v_C716[];
extern uint16 w_E3E2, w_E4CC, w_E3A6, w_E490, w_E3A4, w_E48E;
extern bit b_FD86_15, b_FD88_8, b_FD84_11, b_FD86_2, b_FD84_12, b_FD86_3, b_FD82_6;
extern const uint8 c_48186;
extern uint8 v_E1C3;
extern uint8 v_E597, v_E59E;
extern const uint8 c_48313;
extern uint8 v_E41A, v_E504;
extern uint16 w_E1D0, w_E1D2;
extern bit b_FDA8_13;
extern uint16 w_F994;
extern const uint16 c_4873E;
extern bit b_FD9E_5, b_FD9E_13, b_FD32_8;
extern volatile uint16 T2IC_FF60, T2_FE40, SSCTIC_FF72;
extern bit T2IC_FF60_7;

void f_3263A(void) /* 0110C6: 0x3263A */ { w_E3E2 = 0; f_24BD6(v_C7A6); b_FD86_15 = b_FD82_6; }
void f_3264C(void) /* 0110C6: 0x3264C */ { w_E4CC = 0; f_24BD6(v_C812); b_FD88_8 = b_FD82_6; }
void f_3265E(void) /* 0110C6: 0x3265E */ { w_E3A6 = 0; f_24BD6(v_C6B6); b_FD84_11 = b_FD82_6; }
void f_32670(void) /* 0110C6: 0x32670 */ { w_E490 = 0; f_24BD6(v_C70A); b_FD86_2 = b_FD82_6; }
void f_32682(void) /* 0110C6: 0x32682 */ { w_E3A4 = 0; f_24BD6(v_C6C2); b_FD84_12 = b_FD82_6; }
void f_32694(void) /* 0110C6: 0x32694 */ { w_E48E = 0; f_24BD6(v_C716); b_FD86_3 = b_FD82_6; }

void f_1A262(void) /* 0110C6: 0x1A262 */ { v_E1C3 = add_u8_sat(c_48186, 1); }

#if SW_GEN >= 0x0110C6
void f_731CE(void) /* 0110C6: 0x731CE */ { v_E597 = c_48313; v_E59E = 7; }
#else
void f_731CE(void) /* 0110C6: 0x731CE */ { v_E597 = 1; v_E59E = 7; }
#endif

void f_380C0(void) /* 0110C6: 0x380C0 */ { v_E41A &= 0xF7; v_E504 &= 0xF7; w_E1D0 = 0; }
void f_380D2(void) /* 0110C6: 0x380D2 */ { v_E41A &= 0xEF; v_E504 &= 0xEF; w_E1D2 = 0; }


void f_74344(void) /* 0110C6: 0x74344 */
{
    if (b_FDA8_13 && w_F994 == 0)
        w_F994 = c_4873E;
}

void f_75438(void) /* 0110C6: 0x75438 */
{
    b_FD9E_5 = 0;
    T2IC_FF60_7 = 0;
    T2_FE40 = 0;
    b_FD9E_13 = 1;
    if (!b_FD32_8)
        _bfld(SSCTIC_FF72, 0x0080, 0x0080);
}

extern uint8 v_E41C, v_E41D, v_E403, v_E506, v_E507, v_E4ED;

void f_381A6(void) /* 0110C6: 0x381A6 */
{
    v_E41A &= 0xEF;
    v_E41A |= 8;
    v_E41C = v_E403;
    v_E504 &= 0xEF;
    v_E504 |= 8;
    v_E506 = v_E4ED;
    w_E1D0 = 0;
}

void f_381D8(void) /* 0110C6: 0x381D8 */
{
    v_E41A &= 0xF7;
    v_E41A |= 0x10;
    v_E41D = v_E403;
    v_E504 &= 0xF7;
    v_E504 |= 0x10;
    v_E507 = v_E4ED;
    w_E1D2 = 0;
}
