/* Scoped pragma test for f_3E464 (069 0x3E464, 037 0x46708): cmpwreg. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef signed short sint16;

extern uint16 v_41174;
extern const uint16 c_7095C, c_70E84;
extern uint8 v_40423;

void f_3E464(void)
{
#pragma c166cc cmpwreg
    if ((sint16)v_41174 <= (sint16)c_7095C) {
        if ((sint16)v_41174 >= (sint16)c_70E84) {
#pragma c166cc cmpwreg off
            v_40423 = 0;
        } else {
            v_40423 = 11;
        }
    } else {
        v_40423 = 10;
    }
}
