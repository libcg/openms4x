/* torque_pid.c - MS42 drivetrain damping / torque-error PID controller (f_711BC). */
#include "ms42.h"
#include "globals.h"


extern uint8 v_C19B, v_C19C, v_C19D;
extern uint8 v_C1B8;
extern uint8 v_C424, v_C42E, v_C431;
extern uint8 v_C60A;
extern uint8 v_FA45;

extern uint16 w_E0CE;
extern uint16 w_E1F6, w_E1F8;
extern sint16 s_E1FA, s_E1FC, s_E1FE;
extern uint16 w_E200, w_E202;
extern sint16 s_E204;
extern uint16 w_E39A, w_E484;
extern uint16 w_F956;
extern sint32 l_F958, l_F95C, l_F960;
extern uint16 w_F962;
extern uint16 w_F964, w_F966;
extern sint32 l_F968, l_F96C;
extern volatile sint16 s_F968, s_F96C;
extern volatile uint16 w_F968, w_F96C;
extern uint16 w_F96A, w_F96E;
extern uint16 w_FAB4;

extern const uint8 c_48138, c_48139;
extern const uint8 c_4839D, c_4839E;
extern const uint16 c_48482, c_487E8;
extern const uint8 c_48AA5[];
extern const uint8 c_48D87[], c_48D9D[], c_48DBC[];
extern const uint8 c_4DFA7[], c_4DFAF[], c_4DFFD[];
extern const uint8 c_4E05D[], c_4E065[], c_4E07D[], c_4E0BD[];
extern const uint8 c_4E54B[], c_4E58B[], c_4E5CB[], c_4E60B[];

extern bit b_FD08_8, b_FD08_9, b_FD08_10, b_FD08_11, b_FD08_12, b_FD08_13;
extern bit b_FD12_3, b_FD12_14;
extern bit b_FD3C_2, b_FD3C_4, b_FD3C_5;
extern bit b_FD3E_0, b_FD3E_2;
extern bit b_FD4C_1;

extern sint16 f_60000(sint16 x);
extern sint32 f_6000E(sint32 x);
extern sint32 f_60116(sint32 a, sint32 b);
extern sint16 f_60148(sint16 a, sint16 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern sint32 f_60446(sint32 a, uint16 b);
extern sint16 f_604C6(sint16 a, uint16 b);
extern sint16 f_605B4(uint16 a, uint16 b);
extern sint32 f_606F4(sint16 a, uint16 b);
extern uint32 f_60774(uint32 acc, uint16 x, uint16 k);
extern sint32 f_607F6(sint32 a, uint16 sh);
extern void f_60882(const uint8 *axis, uint16 x);
extern void f_608CA(const uint8 *axis, uint16 x);
extern uint8 f_609A4(const uint8 *tbl);
extern uint8 f_60A0C(const uint8 *map);
extern sint32 f_717AA(sint32 a, sint32 b, uint16 k, uint16 scale);

void f_711BC(void) /* 0110C6: 0x711BC */
{
    uint16 gain;
    sint32 term;
    sint16 sum;

    gain = (w_E39A >> 1) + (w_E484 >> 1);
    if (b_FD3E_0 || b_FD3E_2)
        w_F956 = gain;
    s_E1FC = f_601CC(gain, w_F956);
    w_F956 = gain;

    if (b_FD08_8) {
        f_60882(c_48D87, v_C42E);
        f_608CA(c_48AA5, v_C424);
        if (s_E204 >= 0)
            gain = f_60A0C(c_4E5CB);
        else
            gain = f_60A0C(c_4E60B);
        term = f_606F4(s_E1FC, gain);

        if (s_E1FC < 0)
            gain = f_60A0C(c_4E54B);
        else
            gain = f_60A0C(c_4E58B);
        l_F968 = f_606F4(s_E1FC, gain) >> 1;

        if (f_6000E(term) <= f_6000E(l_F968)) {
            l_F96C = 0;
            l_F968 = term;
        } else {
            l_F96C = term - l_F968;
        }

        if (b_FD3C_4 || b_FD3C_5) {
            if (b_FD3C_4)
                gain = c_48138;
            else
                gain = c_48139;
            term = l_F96C;
            l_F96C = f_607F6(f_60446(l_F96C, gain), 8);
            l_F968 = f_60116(l_F968, f_60116(term, -l_F96C));
        }

        f_60882(c_48D87, v_C42E);
        if (l_F968 < 0)
            gain = f_609A4(c_4DFA7);
        else
            gain = f_609A4(c_4DFAF);
        if (b_FD3C_2)
            gain = f_60220(gain, c_4839E);
        l_F968 = f_717AA(l_F968, l_F958, gain, 0x0200);
        if (l_F968 < 0)
            l_F968 = l_F968 + 0x0200;
        l_F958 = f_607F6(l_F968, 9);

        l_F96C = f_717AA(l_F96C, l_F95C, c_4839D, 0x0800);
        if (l_F96C < 0)
            l_F96C = l_F96C + 0x0800;
        l_F95C = f_607F6(l_F96C, 11);

        f_60882(c_48D9D, v_C60A);
        f_608CA(c_48D87, v_C42E);
        gain = (uint16)f_60A0C(c_4DFFD) << 5;
        sum = f_601CC(gain, w_F964);
        w_F964 = gain;
        if (w_FAB4 <= c_48482)
            s_E1FE = 0;
        else
            s_E1FE = f_604C6(sum, (uint16)v_C1B8 << 8);

        f_60882(c_48D87, v_C42E);
        if (v_C60A > (f_601AE(w_E0CE, c_48482) >> 8)) {
            w_F966 = (uint16)f_609A4(c_4E05D) << 8;
            b_FD4C_1 = 0;
        } else if (v_C60A < (f_60220(w_E0CE, c_48482) >> 8)) {
            w_F966 = (uint16)f_609A4(c_4E065) << 8;
        }
        l_F960 = (sint32)(f_60774((uint32)l_F960 + 0x80000000UL,
                                  (uint16)s_E1FE + 0x8000U,
                                  w_F966) + 0x80000000UL);

        f_60882(c_48DBC, v_FA45);
        f_608CA(c_48D87, v_C42E);
        w_F968 = f_60A0C(c_4E0BD);
        w_F96C = f_60A0C(c_4E07D);
        l_F968 = f_60446(l_F958, (uint16)(w_F968 * v_C19B) >> 6);
        l_F96C = f_60446(l_F95C, (uint16)(w_F96C * v_C19C) >> 6);
        s_E1FA = f_605B4(w_F962, (uint16)v_C19D << 8);

        if (l_F968 > 0x007FFFFFL)
            s_F968 = 0x7FFF;
        else if (l_F968 < -0x007FFFFFL)
            s_F968 = (sint16)0x8000;
        else
            w_F968 = (w_F96A << 8) | (w_F968 >> 8);

        if (l_F96C > 0x007FFFFFL)
            s_F96C = 0x7FFF;
        else if (l_F96C < -0x007FFFFFL)
            s_F96C = (sint16)0x8000;
        else
            w_F96C = (w_F96E << 8) | (w_F96C >> 8);

        sum = f_60148(f_60148(s_F968, s_F96C), s_E1FA);
        if (sum != 0) {
            if ((uint16)(f_60000(s_F968) >> v_C431) >= w_E200) {
                if (s_F968 >= 0) {
                    b_FD08_9 = 1;
                    b_FD08_10 = 0;
                } else {
                    b_FD08_10 = 1;
                    b_FD08_9 = 0;
                }
                w_E1F6 = s_F968;
            } else if (b_FD08_9) {
                if (s_F968 <= 0) {
                    b_FD08_9 = 0;
                    w_E1F6 = 0;
                } else if (s_F968 < (sint16)w_E1F6) {
                    w_E1F6 = s_F968;
                }
            } else if (b_FD08_10) {
                if (s_F968 >= 0) {
                    b_FD08_10 = 0;
                    w_E1F6 = 0;
                } else if (s_F968 > (sint16)w_E1F6) {
                    w_E1F6 = s_F968;
                }
            } else {
                w_E1F6 = 0;
            }

            if ((uint16)(f_60000(s_F96C) >> v_C431) >= w_E202) {
                if (s_F96C >= 0) {
                    b_FD08_11 = 1;
                    b_FD08_12 = 0;
                } else {
                    b_FD08_12 = 1;
                    b_FD08_11 = 0;
                }
                w_E1F8 = s_F96C;
            } else if (b_FD08_11) {
                if (s_F96C <= 0) {
                    b_FD08_11 = 0;
                    w_E1F8 = 0;
                } else if (s_F96C < (sint16)w_E1F8) {
                    w_E1F8 = s_F96C;
                }
            } else if (b_FD08_12) {
                if (s_F96C >= 0) {
                    b_FD08_12 = 0;
                    w_E1F8 = 0;
                } else if (s_F96C > (sint16)w_E1F8) {
                    w_E1F8 = s_F96C;
                }
            } else {
                w_E1F8 = 0;
            }

            s_E204 = f_60148(f_60148(w_E1F6, w_E1F8), s_E1FA);
        } else {
            s_E204 = sum;
        }
    }

    if (s_E204 == (sint16)0x8000)
        s_E204++;
    if ((uint16)f_60000(s_E204) >= c_487E8) {
        b_FD08_13 = 1;
        b_FD12_14 = 0;
        b_FD12_3 = 0;
    } else {
        b_FD08_13 = 0;
        b_FD12_3 = 1;
    }
}

