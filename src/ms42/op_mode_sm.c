/*
 * op_mode_sm.c - MS42 operating mode / ignition-state machine (f_769A2)
 */
#include "ms42.h"

extern uint8 v_F73B;                    /* 0110C6: 0xF73B */
extern uint8 v_C422;                    /* 0110C6: 0xC422 */
extern const uint8 c_48409;             /* 0110C6: 0x48409 */

extern bit b_FD04_4;
extern bit b_FD1E_2;
extern bit b_FD24_14, b_FD24_15;
extern bit b_FD26_0;
extern bit b_FD28_9, b_FD28_10, b_FD28_11;

extern void f_74292(void);
extern void f_742D6(void);
extern void f_74316(void);
extern void f_74344(void);
extern void f_74358(void);
extern void f_7435C(void);
extern void f_74412(void);
extern void f_74456(void);
extern void f_7446A(void);
extern void f_74486(void);
extern void f_744A6(void);
extern void f_744D0(void);
extern void f_74514(void);
extern void f_74552(void);
extern void f_745D8(void);
extern void f_746FE(void);
extern void f_7472C(void);
extern void f_74732(void);
extern void f_74734(void);
extern void f_74736(void);
extern void f_74802(void);
extern void f_748EA(void);
extern void f_74914(void);
extern void f_74AC0(void);
extern void f_74BF8(void);
extern void f_74E78(void);
extern void f_74F00(void);
extern void f_75898(void);
extern void f_758A6(void);

/* Operating mode state machine (0110C6: 0x769A2). */
void f_769A2(void) /* 0110C6: 0x769A2 */
{
    switch (v_F73B) {
    case 5:
        f_74734();
        if (!b_FD26_0) {
            f_74BF8();
            f_74F00();
            f_742D6();
            v_F73B = 4;
        } else if (!b_FD1E_2 && !b_FD24_14 && b_FD04_4 && v_C422 >= c_48409) {
            f_74BF8();
            f_74F00();
            f_74358();
            f_74AC0();
            f_74E78();
            f_74914();
            f_74802();
            v_F73B = 0;
        }
        break;
    case 0:
        f_746FE();
        if (!b_FD26_0) {
            f_748EA();
            f_74BF8();
            f_74F00();
            f_75898();
            f_74292();
            v_F73B = 4;
        } else if (b_FD1E_2 || b_FD24_14 || v_C422 < c_48409) {
            f_748EA();
            f_74BF8();
            f_74F00();
            f_75898();
            f_7435C();
            _trap(0x64);
            _trap(0x66);
            v_F73B = 5;
        } else if (b_FD28_10) {
            f_74316();
            if (b_FD28_11) {
                f_74456();
                v_F73B = 2;
            } else {
                v_F73B = 1;
            }
        } else if (b_FD28_9) {
            f_74344();
            f_74AC0();
            f_74E78();
            f_74802();
        }
        break;
    case 1:
        f_7472C();
        if (!b_FD26_0) {
            f_748EA();
            f_74BF8();
            f_74F00();
            f_75898();
            f_74412();
            v_F73B = 4;
        } else if (b_FD28_11) {
            f_74456();
            v_F73B = 2;
        } else if (b_FD28_9 || v_C422 < c_48409) {
            f_748EA();
            f_74BF8();
            f_74F00();
            f_7446A();
            f_74AC0();
            f_74E78();
            f_74802();
            v_F73B = 0;
        }
        break;
    case 2:
        if (!b_FD26_0) {
            f_744A6();
            v_F73B = 3;
        } else if (b_FD28_9) {
            f_74BF8();
            f_74F00();
            f_75898();
            f_758A6();
            f_74486();
            f_74AC0();
            f_74E78();
            f_74914();
            f_74802();
            v_F73B = 0;
        }
        break;
    case 3:
        if (b_FD26_0) {
            f_74514();
            v_F73B = 2;
        } else if (b_FD28_9) {
            f_74BF8();
            f_74F00();
            f_75898();
            f_758A6();
            f_744D0();
            v_F73B = 4;
        }
        break;
    case 4:
        f_74732();
        if (b_FD26_0) {
            if (b_FD1E_2 || b_FD24_14 || !b_FD04_4 || v_C422 < c_48409) {
                f_745D8();
                _trap(0x64);
                _trap(0x66);
                v_F73B = 5;
            } else {
                f_74552();
                f_74AC0();
                f_74E78();
                f_74914();
                f_74802();
                v_F73B = 0;
            }
        }
        break;
    default:
        f_748EA();
        f_74BF8();
        f_74F00();
        f_74736();
        f_75898();
        f_758A6();
        f_74AC0();
        f_74E78();
        f_74914();
        f_74802();
        v_F73B = 0;
        break;
    }
    b_FD24_15 = 0;
}
