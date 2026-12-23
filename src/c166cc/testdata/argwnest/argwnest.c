typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short uint16;
typedef signed short sint16;
extern uint16 v_411B0, v_408DE;
extern const uint8 c_6CF9C[];
extern uint8 f_50E22(const uint8 *t, uint16 x);
extern uint16 f_5114A(uint16 a, sint16 b);
void f_10000(void)
{
    v_411B0 = f_5114A(v_411B0, (sint16)(sint8)(f_50E22(c_6CF9C, v_408DE + 0x8000) + 0x80) << 4);
}
