/* Test for f_45474 (069 0x45474, 037 0x49BBE): STKARG, LSHR1, and 32-bit RVSTORE. */
typedef unsigned short uint16;
typedef signed long sint32;

extern sint32 f_45C3A(sint32 a, sint32 b, uint16 c, uint16 d);
extern sint32 x_E378, x_E364;
extern uint16 v_40DA6;

void f_45474(void)
{
    sint32 d;
    d = f_45C3A(x_E378, x_E364, v_40DA6, 0x0200);
    x_E378 = d >> 1;
#pragma c166cc rvstore
    x_E364 = d;
#pragma c166cc rvstore off
}
