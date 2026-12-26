/* throttle_pid.c - electronic throttle PID controller and PWM output (thr_pid_pwm_step). */
#include "ms43.h"
#include "protos.h"
#include "globals.h"
#include "calapi.h"

extern bit b_FD0C_11, b_FD0C_14, b_FD0C_15;
extern bit b_FD0E_0;
extern bit b_FD6C_6, b_FDD8_7;
extern volatile bit P6_FFCC_7, PWMCON0_FF30_2;

extern volatile uint16 e_F034, s_FE34;
extern uint16 tps_dif; /* 430069: 0xE0CA */
extern uint16 tps_dif_grd; /* 430069: 0xE0CC */
extern uint16 tps_av_lih_dif; /* 430069: 0xE0DA */
extern uint16 tps_sp_lih_dif; /* 430069: 0xE0DC */
extern uint16 t_mtcpwm_close_act; /* 430069: 0xE0DE */
extern sint16 mtcpwm_p; /* 430069: 0xE0C4 */
extern sint16 mtcpwm_i; /* 430069: 0xE0C6 */
extern sint16 mtcpwm; /* 430069: 0xE0C8 */
extern sint16 mtcpwm_d; /* 430069: 0xE0CE */
extern sint16 mtcpwm_add; /* 430069: 0xE0D4 */
extern sint16 mtcpwm_i_add; /* 430069: 0xE0D6 */
extern sint16 tps_sp_ctl; /* 430069: 0xE0E0 */
extern sint32 x_s32_E0D0;
extern volatile sint32 x_s32_E378;

extern const uint8 c_mtcpwm_add_fil; /* 430069: 0x70BDE */
extern const uint8 dummy_b_2; /* 430069: 0x70DF0 */
extern const uint16 c_t_mtcpwm_close_act_max; /* 430069: 0x708F0 */
extern const uint16 c_tps_sp_lgrd_stop; /* 430069: 0x70994 */
extern const uint16 c_tps_sp_lih_dif_hys; /* 430069: 0x70998 */
extern const uint16 c_tps_sp_stop_hys; /* 430069: 0x709A4 */
extern const uint16 c_tps_sp_stop_max; /* 430069: 0x709A6 */
extern const uint16 dummy_w_1; /* 430069: 0x70A32 */
extern const uint16 c_mtcpwm_hys; /* 430069: 0x70E6A */
extern const sint16 c_mtcpwm_i_add; /* 430069: 0x7078C */
extern const sint16 c_mtcpwm_close; /* 430069: 0x70E66 */
extern const sint16 c_mtcpwm_close_max; /* 430069: 0x70E68 */
extern const sint16 c_mtcpwm_i_ini; /* 430069: 0x70E6C */
extern const sint16 c_mtcpwm_i_max_neg; /* 430069: 0x70E6E */
extern const sint16 c_mtcpwm_i_max_pos; /* 430069: 0x70E70 */
extern const sint16 c_tps_sp_ctl_max; /* 430069: 0x70E8A */

extern uint16 abs_s16_to_u16(sint16 x);
extern sint16 f_5111E(sint16 a, sint16 b);
extern sint16 clamp_s16(sint16 a, sint16 b, sint16 c);
extern sint32 mul_s32_u16_sat(sint32 a, uint16 b);
extern uint16 f_516E8(sint16 a, uint16 b);
extern sint16 mul_s16_shr13_sat(sint16 a, uint16 b);
extern sint16 mul_s16_q15_sat(sint16 a, uint16 b);
extern uint16 f_51B12(sint16 a);
extern sint16 f_51BAA(sint16 a, sint16 b);

inline bit throt_inh(void)
{
    return lv_tps_ad_diag_cur_off || lv_tps_diag_cur_off || lv_mtcpwm_diag_cur_off || b_FD16_3 || lv_off_mtc_mon || lv_err_tmp_mu || lv_err_mu;
}

inline bit throt_off(void)
{
    return (lv_mtc_diag_cur_off = throt_inh()) || lv_tps_ad_cur_off || b_FD7E_10 || b_FD7E_11 || b_FD12_10 ||
           ((b_FD0E_0 = b_FD2C_7 & !b_FD14_5) & (dummy_b_2 != 1) & (ecu_sys_state != 4) & !b_FD8C_13);
}

/* thr_pid_pwm_step (430069: 0x1229A, 430037: 0x1210C): throttle PID control and PWM duty/direction update. */
void thr_pid_pwm_step(void) /* 430069: 0x1229A */
{
    uint16 pwm;
    uint16 v8;
    sint16 v7;
    sint16 v6;

    lv_mtc_cur_off = throt_off();

    tps_av_lih_dif = ram_tps_av - tps_filt_raw + 0x4000;
    tps_sp_lih_dif = tps_sp_cmd - tps_filt_raw + 0x4000;

    if (lv_mtc_cur_off) {
        v8 = 0x3FFF;
        tps_dif = v8;
        tps_sp_ctl = c_tps_sp_stop_hys;
        tps_dif_grd = v8;
        mtcpwm_p = 0;
        mtcpwm_i = 0;
        mtcpwm_d = 0;
        mtcpwm_ctl_s32 = 0;
        mtcpwm_add = 0;
        if (!b_FD7E_12) {
            b_FDD8_7 = 1;
            if (!b_FD6C_6)
                P6_FFCC_7 = 0;
        } else {
            b_FDD8_7 = 0;
            if (!b_FD6C_6)
                P6_FFCC_7 = 1;
        }
        t_mtcpwm_close_act = 0;
        mtcpwm = 0;
        lv_mtcpwm_hys_act = 1;
        lv_mtcpwm_close_act = 0;
    } else {
        b_FDD8_7 = 0;
        if (!b_FD6C_6)
            P6_FFCC_7 = 1;

        if (tps_sp_cmd > c_tps_sp_stop_hys) {
            tps_sp_ctl = c_tps_sp_stop_hys;
            v6 = tps_sp_cmd;
            v6 -= ram_tps_av;
        } else {
            tps_sp_ctl -= c_tps_sp_lgrd_stop >> 1;
            if (tps_sp_ctl < c_tps_sp_ctl_max)
                tps_sp_ctl = c_tps_sp_ctl_max;
            v6 = f_51BAA(tps_sp_ctl, tps_av_ctl);
        }

        v8 = 0x3FFF + v6;
        tps_dif_grd = v8 - tps_dif + 0x3FFF;
        tps_dif = v8;

        tab_axis_x_u16(ldp_tps_dif_mtcpwm_p, tps_dif);
        mtcpwm_p = tab_curve_u16(ip_mtcpwm_p__tps_dif) - 0x8000;

        if ((uint16)(c_tps_sp_lih_dif_hys + 0x4000) < tps_sp_lih_dif) {
            if (!lv_tps_sp_pos) {
                lv_tps_chg_pos = 1;
                if (c_mtcpwm_i_add >= mtcpwm_i)
                    mtcpwm_i_add = c_mtcpwm_i_add;
            } else {
                lv_tps_chg_pos = 0;
                mtcpwm_i_add = mtcpwm_i;
            }
            lv_tps_sp_pos = 1;
        } else if ((uint16)(0x4000 - c_tps_sp_lih_dif_hys) > tps_sp_lih_dif) {
            if (lv_tps_sp_pos) {
                lv_tps_chg_pos = 1;
                if (-c_mtcpwm_i_add <= mtcpwm_i)
                    mtcpwm_i_add = -c_mtcpwm_i_add;
            } else {
                lv_tps_chg_pos = 0;
                mtcpwm_i_add = mtcpwm_i;
            }
            lv_tps_sp_pos = 0;
        } else {
            lv_tps_chg_pos = 0;
            mtcpwm_i_add = mtcpwm_i;
        }

        if (tps_sp_cmd > c_tps_sp_stop_hys && t_mtcpwm_close_act > 0) {
            mtcpwm_i = c_mtcpwm_i_ini;
            t_mtcpwm_close_act = 0;
            tps_dif_grd = tps_dif;
        } else {
            tab_axis_x_u16(ldp_tps_dif_mtcpwm_i, tps_dif);
            v7 = tab_curve_u16(ip_mtcpwm_i__tps_dif) - 0x8000;
            tab_axis_x_u16(ldp_tps_av_lih_dif__mtcpwm_i_fac, tps_av_lih_dif);
            v7 = mul_s16_shr13_sat(v7, (uint16)tab_curve_u8(ip_mtcpwm_i_fac__tps_av_lih_dif) << 8);
            v7 = f_5111E(mtcpwm_i_add, v7);
            mtcpwm_i = clamp_s16(v7, c_mtcpwm_i_max_neg, c_mtcpwm_i_max_pos);
        }

        tab_axis_x_u16(ldp_tps_dif_grd_mtcpwm_d, tps_dif_grd);
        mtcpwm_d = tab_curve_u16(ip_mtcpwm_d__tps_dif_grd) - 0x8000;

        if ((mtcpwm_ctl_s32 = add_s32_sat(((sint32)mtcpwm_p << 1) << 1, add_s32_sat((sint32)mtcpwm_i, ((sint32)mtcpwm_d << 1) << 1))) < -131072L)
            mtcpwm_ctl_s32 = -131072L;
        else if (mtcpwm_ctl_s32 > 131071L)
            mtcpwm_ctl_s32 = 131071L;

        tab_axis_x_u16(ldp_tps_sp_lih_dif__mtcpwm_add, tps_sp_lih_dif);
        mtcpwm_add = f_5111E(mtcpwm_add,
                         f_516E8(f_51BAA(tab_curve_u16(ip_mtcpwm_add__tps_sp_lih_dif) - 0x8000, mtcpwm_add),
                                 (uint16)c_mtcpwm_add_fil << 8));

        tab_axis_x_u8(ldp_vb_mtcpwm_vb_fac, vb_adc_raw);
        v8 = tab_curve_u8(ip_mtcpwm_vb_fac__vb);

        if (tps_sp_cmd <= c_tps_sp_stop_max) {
            if (abs_s16_to_u16(mtcpwm) >= sub_u16_sat(abs_s16_to_u16(mul_s16_q15_sat(c_mtcpwm_close, v8 << 8)), c_mtcpwm_hys)) {
                if (t_mtcpwm_close_act != 0xFFFF)
                    t_mtcpwm_close_act++;
            }
        } else {
            t_mtcpwm_close_act = 0;
            lv_tps_ad_mec_bol = 0;
        }

        if (t_mtcpwm_close_act > c_t_mtcpwm_close_act_max) {
            mtcpwm = mul_s16_q15_sat(c_mtcpwm_close, v8 << 8);
            lv_mtcpwm_close_act = 1;
        } else {
            x_s32_E378 = mul_s32_u16_sat(add_s32_sat(mtcpwm_ctl_s32, (sint32)mtcpwm_add), v8) >> 7;
            if (x_s32_E378 < -32768L)
                mtcpwm = -32768;
            else if (x_s32_E378 > 32767L)
                mtcpwm = 32767;
            else
                mtcpwm = (sint16)x_s32_E378;

            v7 = mul_s16_q15_sat(c_mtcpwm_close_max, v8 << 8);
            if (t_mtcpwm_close_act != 0 && f_51B12(mtcpwm) > f_51B12(v7))
                mtcpwm = v7;
            else
                lv_mtcpwm_close_act = 0;
        }
    }

    if (dummy_b_2 == 2)
        mtcpwm = dummy_w_1;

    pwm = ((uint32)(uint16)(mtcpwm << 1) * (uint16)0xEA60) >> 16;
    if (e_F034 < s_FE34 && (mtcpwm < 0) != b_FD82_11) {
        PWMCON0_FF30_2 = 0;
        s_FE34 = pwm;
        PWMCON0_FF30_2 = 1;
    } else {
        s_FE34 = pwm;
    }

    if (mtcpwm < 0)
        b_FD82_11 = 0;
    else
        b_FD82_11 = 1;
}
