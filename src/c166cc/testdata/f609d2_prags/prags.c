/* Tests for single-family scoped pragmas introduced for f_609D2 / f37_559F8:
 * noxrnp, novolb, swsort. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef signed short sint16;

extern uint8 x_E010, x_E011, x_E01B, x_E00B, x_E00C;
extern volatile uint8 i_FC2B, i_FC35, i_FC36, i_FC37;
extern volatile sint16 i_FDD2;
extern uint16 x_E68C, x_E68E;
extern uint16 f_6128A(uint16 a), f_61412(uint16 a), f_61502(uint16 a), f_616B6(uint16 a);

void f_60900(void) {
#pragma c166cc noxrnp
    x_E010 = i_FC2B;
    x_E011 = (uint8)~x_E010;
#pragma c166cc noxrnp off
}

void f_60920(void) {
#pragma c166cc novolb
    i_FC35 = (uint8)(i_FDD2 >> 8);
    i_FC36 = x_E00B;
    x_E00B = 0;
    i_FC37 = x_E00C;
#pragma c166cc novolb off
}

void f_60940(void) {
#pragma c166cc swsort
    switch (x_E01B) {
    case 2: x_E68C = f_61502(x_E68E); break;
    case 3: x_E68C = f_616B6(x_E68E); break;
    case 0: x_E68C = f_6128A(x_E68E); break;
    case 1: x_E68C = f_61412(x_E68E);
    }
#pragma c166cc swsort off
}
