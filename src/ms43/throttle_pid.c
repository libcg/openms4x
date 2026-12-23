/* throttle_pid.c - electronic throttle PID controller and PWM output (thr_pid_pwm_step). */
#include "ms43.h"
#include "globals.h"
#include "calapi.h"

extern bit b_FD0C_10, b_FD0C_11, b_FD0C_14, b_FD0C_15;
extern bit b_FD0E_0;
extern bit b_FD6C_6, b_FD7E_12, b_FD7E_13, b_FD7E_14, b_FD82_11, b_FDD8_7;
extern volatile bit P6_FFCC_7, PWMCON0_FF30_2;

extern volatile uint16 e_F034, s_FE34;
extern uint16 x_E0CA, x_E0CC, x_E0DA, x_E0DC, x_E0DE, x_E14C;
extern sint16 x_E0C4, x_E0C6, x_E0C8, x_E0CE, x_E0D4, x_E0D6, x_E0E0;
extern sint32 x_s32_E0D0;
extern volatile sint32 x_s32_E378;

extern const uint8 c_70BDE, c_70DF0;
extern const uint16 c_708F0, c_70994, c_70998, c_709A4, c_709A6, c_70A32, c_70E6A;
extern const sint16 c_7078C, c_70E66, c_70E68, c_70E6C, c_70E6E, c_70E70, c_70E8A;

extern uint16 abs_s16_to_u16(sint16 x);
extern sint32 f_510EC(sint32 a, sint32 b);
extern sint16 f_5111E(sint16 a, sint16 b);
extern sint16 f_51584(sint16 a, sint16 b, sint16 c);
extern sint32 f_5164C(sint32 a, uint16 b);
extern uint16 f_516E8(sint16 a, uint16 b);
extern sint16 f_51716(sint16 a, uint16 b);
extern sint16 f_518BA(sint16 a, uint16 b);
extern uint16 f_51B12(sint16 a);
extern sint16 f_51BAA(sint16 a, sint16 b);
extern uint16 f_51BFE(uint16 a, uint16 b);

inline bit throt_inh(void)
{
    return b_FD14_3 || b_FD14_14 || b_FD0C_4 || b_FD16_3 || b_FD08_1 || b_FD7E_14 || b_FD7E_13;
}

inline bit throt_off(void)
{
    return (b_FD0C_10 = throt_inh()) || b_FD14_2 || b_FD7E_10 || b_FD7E_11 || b_FD12_10 ||
           ((b_FD0E_0 = b_FD2C_7 & !b_FD14_5) & (c_70DF0 != 1) & (ecu_sys_state != 4) & !b_FD8C_13);
}

/* thr_pid_pwm_step (430069: 0x1229A, 430037: 0x1210C): throttle PID control and PWM duty/direction update. */
void thr_pid_pwm_step(void) /* 430069: 0x1229A */
{
    uint16 pwm;
    uint16 v8;
    sint16 v7;
    sint16 v6;

    b_FD0C_9 = throt_off();

    x_E0DA = x_E14C - tps_filt_raw + 0x4000;
    x_E0DC = tps_sp_cmd - tps_filt_raw + 0x4000;

    if (b_FD0C_9) {
        v8 = 0x3FFF;
        x_E0CA = v8;
        x_E0E0 = c_709A4;
        x_E0CC = v8;
        x_E0C4 = 0;
        x_E0C6 = 0;
        x_E0CE = 0;
        x_s32_E0D0 = 0;
        x_E0D4 = 0;
        if (!b_FD7E_12) {
            b_FDD8_7 = 1;
            if (!b_FD6C_6)
                P6_FFCC_7 = 0;
        } else {
            b_FDD8_7 = 0;
            if (!b_FD6C_6)
                P6_FFCC_7 = 1;
        }
        x_E0DE = 0;
        x_E0C8 = 0;
        b_FD0C_11 = 1;
        b_FD0C_13 = 0;
    } else {
        b_FDD8_7 = 0;
        if (!b_FD6C_6)
            P6_FFCC_7 = 1;

        if (tps_sp_cmd > c_709A4) {
            x_E0E0 = c_709A4;
            v6 = tps_sp_cmd;
            v6 -= x_E14C;
        } else {
            x_E0E0 -= c_70994 >> 1;
            if (x_E0E0 < c_70E8A)
                x_E0E0 = c_70E8A;
            v6 = f_51BAA(x_E0E0, x_E160);
        }

        v8 = 0x3FFF + v6;
        x_E0CC = v8 - x_E0CA + 0x3FFF;
        x_E0CA = v8;

        tab_axis_x_u16(VSEL(0x001D1358UL, 0x001D11B0UL), x_E0CA);
        x_E0C4 = tab_curve_u16(VSEL(0x001E3544UL, 0x001E3078UL)) - 0x8000;

        if ((uint16)(c_70998 + 0x4000) < x_E0DC) {
            if (!b_FD0C_14) {
                b_FD0C_15 = 1;
                if (c_7078C >= x_E0C6)
                    x_E0D6 = c_7078C;
            } else {
                b_FD0C_15 = 0;
                x_E0D6 = x_E0C6;
            }
            b_FD0C_14 = 1;
        } else if ((uint16)(0x4000 - c_70998) > x_E0DC) {
            if (b_FD0C_14) {
                b_FD0C_15 = 1;
                if (-c_7078C <= x_E0C6)
                    x_E0D6 = -c_7078C;
            } else {
                b_FD0C_15 = 0;
                x_E0D6 = x_E0C6;
            }
            b_FD0C_14 = 0;
        } else {
            b_FD0C_15 = 0;
            x_E0D6 = x_E0C6;
        }

        if (tps_sp_cmd > c_709A4 && x_E0DE > 0) {
            x_E0C6 = c_70E6C;
            x_E0DE = 0;
            x_E0CC = x_E0CA;
        } else {
            tab_axis_x_u16(VSEL(0x001D1334UL, 0x001D118CUL), x_E0CA);
            v7 = tab_curve_u16(VSEL(0x001E3534UL, 0x001E3068UL)) - 0x8000;
            tab_axis_x_u16(VSEL(0x001D1346UL, 0x001D119EUL), x_E0DA);
            v7 = f_51716(v7, (uint16)tab_curve_u8(VSEL(0x001D3C6EUL, 0x001D3A93UL)) << 8);
            v7 = f_5111E(x_E0D6, v7);
            x_E0C6 = f_51584(v7, c_70E6E, c_70E70);
        }

        tab_axis_x_u16(VSEL(0x001D1322UL, 0x001D117AUL), x_E0CC);
        x_E0CE = tab_curve_u16(VSEL(0x001E3524UL, 0x001E3058UL)) - 0x8000;

        if ((x_s32_E0D0 = f_510EC(((sint32)x_E0C4 << 1) << 1, f_510EC((sint32)x_E0C6, ((sint32)x_E0CE << 1) << 1))) < -131072L)
            x_s32_E0D0 = -131072L;
        else if (x_s32_E0D0 > 131071L)
            x_s32_E0D0 = 131071L;

        tab_axis_x_u16(VSEL(0x001D12EEUL, 0x001D1146UL), x_E0DC);
        x_E0D4 = f_5111E(x_E0D4,
                         f_516E8(f_51BAA(tab_curve_u16(VSEL(0x001E34F4UL, 0x001E3028UL)) - 0x8000, x_E0D4),
                                 (uint16)c_70BDE << 8));

        tab_axis_x_u8(VSEL(0x001D0708UL, 0x001D0678UL), vb_adc_raw);
        v8 = tab_curve_u8(VSEL(0x001D3C76UL, 0x001D3A9BUL));

        if (tps_sp_cmd <= c_709A6) {
            if (abs_s16_to_u16(x_E0C8) >= f_51BFE(abs_s16_to_u16(f_518BA(c_70E66, v8 << 8)), c_70E6A)) {
                if (x_E0DE != 0xFFFF)
                    x_E0DE++;
            }
        } else {
            x_E0DE = 0;
            b_FD0C_12 = 0;
        }

        if (x_E0DE > c_708F0) {
            x_E0C8 = f_518BA(c_70E66, v8 << 8);
            b_FD0C_13 = 1;
        } else {
            x_s32_E378 = f_5164C(f_510EC(x_s32_E0D0, (sint32)x_E0D4), v8) >> 7;
            if (x_s32_E378 < -32768L)
                x_E0C8 = -32768;
            else if (x_s32_E378 > 32767L)
                x_E0C8 = 32767;
            else
                x_E0C8 = (sint16)x_s32_E378;

            v7 = f_518BA(c_70E68, v8 << 8);
            if (x_E0DE != 0 && f_51B12(x_E0C8) > f_51B12(v7))
                x_E0C8 = v7;
            else
                b_FD0C_13 = 0;
        }
    }

    if (c_70DF0 == 2)
        x_E0C8 = c_70A32;

    pwm = ((uint32)(uint16)(x_E0C8 << 1) * (uint16)0xEA60) >> 16;
    #pragma c166cc kcmpany
    if (e_F034 < s_FE34 && (x_E0C8 < 0) != b_FD82_11) {
    #pragma c166cc kcmpany off
        PWMCON0_FF30_2 = 0;
        s_FE34 = pwm;
        PWMCON0_FF30_2 = 1;
    } else {
        s_FE34 = pwm;
    }

    if (x_E0C8 < 0)
        b_FD82_11 = 0;
    else
        b_FD82_11 = 1;
}
