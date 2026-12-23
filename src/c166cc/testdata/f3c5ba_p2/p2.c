/* kcmpall / reloadpref (scoped pragmas, 069 f_3C5BA tail test): the tail condition and the reload of v_41020 after its store. */
typedef unsigned int uint16;
typedef int sint16;
typedef unsigned char uint8;
extern uint16 v_4102C, v_40FF6, v_41020, v_41022;
extern const sint16 c_707E2;
extern const uint16 c_707F6;
extern bit b_FD2E_6, b_FD44_9;
void f_20012(void)
{
    uint16 rate, mapv;
#pragma c166cc kcmpall
#pragma c166cc reloadpref
    rate = v_41022;
    mapv = v_40FF6;
    if (v_4102C > 0 && (sint16)c_707E2 >= v_4102C && !b_FD2E_6 && rate < v_40FF6 && v_40FF6 <= c_707F6 && v_41020 == 0) {
        b_FD44_9 = 1;
        v_41020 = mapv;
        v_41022 = v_41020;
    }
}
