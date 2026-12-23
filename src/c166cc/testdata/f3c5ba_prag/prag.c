/* scoped pragmas of f_3C5BA: shapes of the v_41004 test (069 and 037 twin f37_3E7BE) */
typedef unsigned int uint16;
typedef int sint16;
extern volatile uint16 v_40FF6;
extern uint16 v_41004, x_E34C, v_41002, v_41020;
extern uint16 f_51210(uint16 a, sint16 b);
extern uint16 f_5114A(uint16 a, sint16 b);
void f_20008(void)
{
#if SW_VERSION == 430037
#pragma c166cc kcmpany
#endif
#if SW_VERSION == 430037
    v_40FF6 = f_5114A(x_E34C, -v_41002);
#else
    v_40FF6 = f_51210(x_E34C, -v_41002);
#endif
#if SW_VERSION == 430037
#pragma c166cc ifreload
#endif
    if ((sint16)v_41004 >= 0 && x_E34C >= v_40FF6) {
        v_40FF6 = x_E34C;
        v_41002 = 0;
    }
    if (v_41020 >= 1)
        v_41020--;
}
