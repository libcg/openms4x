/* camctl_position_ctrl (037 f37_37D3E): per-cam position controller, called once per cam with the cam's control record, its
 * calibration block and its flag word (copied to i_FDAE for the run and written back at the end) */
#include "ms43.h"
#include "protos.h"
#include "globals.h"
#include "bankst.h"
#include "calobj.h"

struct camctl_rec {
    uint32 m_40928, m_4092C, m_40930, m_40934, m_40938;
    uint16 m_4093C, m_4093E, m_40940, m_40942, m_40944, m_40946, m_40948, m_4094A, m_4094C, m_4094E;
    uint8 m_40950;
    sint8 cam_ad;
    union w16b m_40952, m_40954;
    sint16 vel_drift_ivvthpwm;
    uint16 m_40958;
    sint16 t_sum_ivvt, t_ctl_ivvt, t_ivvt, ivvt_dly_valve, t_ctl_ivvt_i;
    uint8 m_40964, m_40965, lv_ivvt_state_act, dly_ivvt, totz_vanos_gem, m_40969, m_4096A, m_4096B, m_4096C, m_4096D, m_4096E,
        m_4096F, cam_sp, m_40971, cam_av, cam_av_raw, m_40974, m_40975;
    uint8 m_40976[256];
    uint8 m_40A76, m_40A77, m_40A78, ivvtpwm, m_40A7A, m_40A7B, m_40A7C, m_40A7D, m_40A7E, t_cam_late_early, t_cam_early_late,
        m_40A81, m_40A82, m_40A83, m_40A84;
    uint8 m_40A85[6];
    uint8 m_40A8B, m_40A8C, m_40A8D, m_40A8E, t_add_min_adh;
    sint8 cam_dif_ctl, cam_dif, cam_sp_dif;
    uint8 cam_sp_add_ch_2_is, m_40A94;
    sint8 cam_dif_thick;
};

struct camctl_cal {
    uint16 m_0, m_2, m_4;
    const uint8 *m_6, *m_8, *m_A;
    uint8 *m_C;
    uint32 t_E, t_12, t_16, t_1A, t_1E, t_22, t_26;
};



extern uint16 i_FDAE;
extern uint32 v_u32_40C16;
extern const uint8 c_cam_dif_min_dly; /* 430069: 0x70B02 */
extern const uint8 c_cam_hys_add_ivvt_adh; /* 430069: 0x70B06 */
extern const uint8 c_fac_cam_dif_ctl_1; /* 430069: 0x70B50 */
extern const uint8 c_fac_cam_dif_ctl_2; /* 430069: 0x70B51 */
extern const uint8 c_fac_dly_ivvt_hld; /* 430069: 0x70B66 */
extern const uint8 c_fac_t_ivvt_adh_1; /* 430069: 0x70B73 */
extern const uint8 c_fac_t_ivvt_adh_2; /* 430069: 0x70B74 */
extern const uint8 c_sum_seg_dly_ivvthpwm; /* 430069: 0x70C6E */
extern uint16 abs_s16_to_u16(sint16 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern sint16 mul_s16_shr14_sat(sint16 a, uint16 b);
extern uint16 f_516E8(uint16 a, uint16 b);

#define CC_AXES     tab_axis_x_u8(ldpm_n_32_24, n_32); tab_axis_y_u8(ldpm_toil_2, toil)
#define CC_HI8(p)   ((uint16)(p)->cam_sp << 8)
#define CC_OPPOSED(p) (((p)->t_ctl_ivvt_i > 0 && (p)->t_ivvt > 0) || ((p)->t_ctl_ivvt_i < 0 && (p)->t_ivvt < 0))
#define CC_HOLD     (scratch_bit2 || b_FDAE_6 || (p->t_sum_ivvt < 0 && scratch_bit9) || (p->t_sum_ivvt >= 0 && !scratch_bit9))

/* Closed-loop VANOS camshaft position controller for intake/exhaust bank. */
void camctl_position_ctrl(struct camctl_rec *p, const struct camctl_cal *c, uint16 *f) /* 430069: 0x34C8C */
{
    uint16 t, u;

    i_FDAE = *f;
    if (p->m_40944 == 0)
        p->m_40946 = main_loop_tick;
    if (b_FDAE_6 || scratch_bit2) {
        if (b_FDAE_6) {
            p->ivvt_dly_valve = -sub_u16_sat(p->ivvt_dly_valve, div_u32_u16_sat(p->m_40938 - p->m_40934, 0x75));
            p->m_40944 = add_u16_sat(p->m_40944, abs_s16_to_u16(sub_s16_sat(p->t_ivvt, p->t_ctl_ivvt_i)));
            p->t_ctl_ivvt_i = 0;
        } else if (CC_OPPOSED(p)) {
            if (abs_s16_to_u16(p->t_ctl_ivvt_i) > abs_s16_to_u16(p->t_ivvt))
                { sint16 d_ = p->t_ivvt; p->t_ctl_ivvt_i -= d_; }
            else
                p->t_ctl_ivvt_i = 0;
        }
        p->ivvt_dly_valve = sub_s16_sat_lo(p->ivvt_dly_valve, div_u32_u16_sat((uint32)v_u32_40C16 - p->m_40938, 0x75));
        p->m_40938 = v_u32_40C16;
        p->m_40952.w = CC_HI8(p);
        p->m_40A8E = 0;
    } else {
        p->ivvt_dly_valve = sub_s16_sat_lo(p->ivvt_dly_valve, div_u32_u16_sat(p->m_4092C - p->m_40934, 0x75));
        if (p->ivvt_dly_valve < 0) {
            t = -p->ivvt_dly_valve;
            p->ivvt_dly_valve = 0;
            if (t > p->m_40A8E) {
                t -= p->m_40A8E;
                p->m_40A8E = 0;
            } else {
                p->m_40A8E -= t;
                t = 0;
            }
            p->m_40944 = add_u16_sat(p->m_40944, t);
        } else
            t = 0;
        if (CC_OPPOSED(p)) {
            if (abs_s16_to_u16(p->t_ctl_ivvt_i) > abs_s16_to_u16(p->t_ivvt)) {
                { sint16 d_ = p->t_ivvt; p->t_ctl_ivvt_i -= d_; }
                p->t_ivvt = 0;
                if (abs_s16_to_u16(p->t_ctl_ivvt_i) > t) {
                    if (p->t_ctl_ivvt_i > 0)
                        p->t_ctl_ivvt_i -= t;
                    else
                        p->t_ctl_ivvt_i += t;
                    t = 0;
                } else {
                    t -= abs_s16_to_u16(p->t_ctl_ivvt_i);
                    p->t_ctl_ivvt_i = 0;
                }
            } else {
                t += abs_s16_to_u16(p->t_ctl_ivvt_i);
                p->t_ctl_ivvt_i = 0;
            }
        } else if (abs_s16_to_u16(p->t_ctl_ivvt_i) > t) {
            if (p->t_ctl_ivvt_i > 0)
                p->t_ctl_ivvt_i -= t;
            else
                p->t_ctl_ivvt_i += t;
            t = 0;
        } else {
            t -= abs_s16_to_u16(p->t_ctl_ivvt_i);
            p->t_ctl_ivvt_i = 0;
        }
        if (abs_s16_to_u16(p->t_ivvt) > t) {
            if (p->t_ivvt > 0) {
                p->m_40952.w += div_frac_u16_sat(t >> 2, p->m_40940);
                if (p->m_40952.b.hi > p->cam_sp)
                    p->m_40952.w = CC_HI8(p);
            } else {
                p->m_40952.w -= div_frac_u16_sat(t >> 2, p->m_40940);
                if (p->m_40952.b.hi < p->cam_sp)
                    p->m_40952.w = CC_HI8(p);
            }
        } else
            p->m_40952.w = CC_HI8(p);
    }
    { uint8 v_ = p->m_40952.b.hi; p->m_40976[++p->m_40975] = v_; }
    p->cam_sp = p->m_40971;
    p->cam_sp_dif = sub_s8_sat(p->cam_sp, p->m_40952.b.hi);
    if (p->cam_sp_dif) {
        CC_AXES;
        if (p->cam_sp_dif > 0) {
            b_FDAE_3 = 0;
            p->m_40940 = tab_map_u16(c->t_E);
        } else {
            b_FDAE_3 = 1;
            p->m_40940 = tab_map_u16(c->t_12);
        }
        p->t_ivvt = mul_s16_shr14_sat((sint16)p->cam_sp_dif << 8, p->m_40940);
        if (p->t_ivvt == 0)
            p->m_40952.w = CC_HI8(p);
    } else
        p->t_ivvt = 0;
    CC_AXES;
    if (b_FDAE_3)
        t = tab_map_u8(c->t_16);
    else
        t = tab_map_u8(c->t_1A);
    t = (t << 8) / div_u32_u16_sat((p->m_4092C - p->m_40930) << 8, 0x753);
    if (t > 0xFF)
        t = 0xFF;
    u = p->m_40976[(uint8)(p->m_40975 - (uint8)t)];
    t = div_frac_u16_sat(div_u32_u16_sat((p->m_4092C - p->m_40930) >> 2, 0x75), p->m_40940);
    if (p->m_40954.b.hi > u) {
        if (p->m_40954.b.hi - u > (t >> 8))
            p->m_40954.w -= t;
        else
            p->m_40954.w = u << 8;
    } else {
        if (u - p->m_40954.b.hi > (t >> 8))
            p->m_40954.w += t;
        else
            p->m_40954.w = u << 8;
    }
    if (vanos_cam_ctrl_en)
        p->cam_av = clamp_s16((uint16)p->cam_av_raw + p->m_40958, 0, 0xFF);
    else
        p->cam_av = clamp_s16((uint16)p->cam_av_raw + p->m_40958 + p->cam_ad, 0, 0xFF);
    p->cam_dif = sub_s8_sat(p->cam_av, p->cam_sp);
    p->m_40974 = abs_s16_to_u16(p->cam_dif);
    p->cam_dif_ctl = sub_s8_sat(p->cam_av, p->m_40954.b.hi);
    if (p->cam_dif_ctl) {
        CC_AXES;
        if (!scratch_bit9)
            p->dly_ivvt = tab_map_u8(c->t_16);
        else
            p->dly_ivvt = tab_map_u8(c->t_1A);
        tab_axis_x_u8(ldpm_n_32_22, n_32);
        t = tab_curve_u8(c->t_26);
        tab_axis_x_u8(ldpm_cam_dif_ctl_x_1, abs_s16_to_u16(p->cam_dif_ctl));
        tab_axis_y_u8(ldpm_dly_ivvt_y_1, p->dly_ivvt);
        if (p->cam_dif_ctl < 0) {
            p->t_ctl_ivvt = -(sint16)(((uint16)tab_map_u8(c->t_22) * t) >> 6);
            if (p->t_ctl_ivvt_i < 0)
                p->t_ctl_ivvt_i = add_s16_sat(p->t_ctl_ivvt_i, p->t_ctl_ivvt);
            else
                p->t_ctl_ivvt_i = p->t_ctl_ivvt;
        } else {
            p->t_ctl_ivvt = ((uint16)tab_map_u8(c->t_1E) * t) >> 6;
            if (p->t_ctl_ivvt_i > 0)
                p->t_ctl_ivvt_i = add_s16_sat(p->t_ctl_ivvt_i, p->t_ctl_ivvt);
            else
                p->t_ctl_ivvt_i = p->t_ctl_ivvt;
        }
        if (p->m_40A8D) {
            CC_AXES;
            if (p->cam_dif_ctl > 0) {
                t = mul_s16_shr8_sat(f_516E8(p->cam_dif_ctl, (uint16)c_fac_cam_dif_ctl_1 << 8), tab_map_u16(c->t_E) << 2);
                { sint16 m_ = p->t_ctl_ivvt_i, s_ = t;
                if (s_ > m_) {
                    m_ = t;
                    p->t_ctl_ivvt_i = m_;
                } }
            } else {
                t = mul_s16_shr8_sat(f_516E8(p->cam_dif_ctl, (uint16)c_fac_cam_dif_ctl_2 << 8), tab_map_u16(c->t_12) << 2);
                { sint16 m_ = p->t_ctl_ivvt_i, s_ = t;
                if (s_ < m_) {
                    m_ = t;
                    p->t_ctl_ivvt_i = m_;
                } }
            }
        }
    } else {
        p->t_ctl_ivvt_i = 0;
        p->t_ctl_ivvt = 0;
    }
    p->t_sum_ivvt = sub_s16_sat(p->t_ivvt, p->t_ctl_ivvt_i);
    if (CC_HOLD) {
        t = abs_s16_to_u16(p->t_sum_ivvt);
        p->m_4094C = 0;
    } else {
        p->m_4094C = div_u32_u16_sat((uint32)v_u32_40C16 - p->m_4092C, 0x75);
        t = sub_u16_sat(abs_s16_to_u16(p->t_sum_ivvt), sub_u16_sat(sub_u16_sat(p->m_4094C, p->ivvt_dly_valve), p->m_40A8E));
    }
    if (p->t_sum_ivvt < 0)
        u = p->m_40969;
    else
        u = p->m_4096A;
    if (t == 0 || (t < u && CC_HOLD) || b_FDAE_14) {
#if SW_GEN >= 430055
        _atomic(1);
#endif
        _bfld(i_FDAE, 0x0007, 0x0004);
    } else {
        if (scratch_bit2 || b_FDAE_6)
            p->m_40A8E = p->t_add_min_adh;
        if (p->t_sum_ivvt < 0) {
            b_FDAE_8 = scratch_bit9;
            scratch_bit9 = 0;
            if (b_FDAE_8)
                p->ivvt_dly_valve = p->m_4096B;
            else {
                if (p->ivvt_dly_valve < 0)
                    p->ivvt_dly_valve = -p->ivvt_dly_valve;
                if ((uint16)p->ivvt_dly_valve > p->m_4096B)
                    p->ivvt_dly_valve = p->m_4096B;
            }
            p->t_sum_ivvt = sub_s16_sat(p->t_sum_ivvt, p->ivvt_dly_valve);
#if SW_GEN >= 430055
            _atomic(1);
#endif
            _bfld(i_FDAE, 0x0007, 0x0001);
        } else {
            b_FDAE_8 = !scratch_bit9;
            scratch_bit9 = 1;
            if (b_FDAE_8)
                p->ivvt_dly_valve = p->m_4096C;
            else {
                if (p->ivvt_dly_valve < 0)
                    p->ivvt_dly_valve = -p->ivvt_dly_valve;
                if ((uint16)p->ivvt_dly_valve > p->m_4096C)
                    p->ivvt_dly_valve = p->m_4096C;
            }
            p->t_sum_ivvt = add_s16_sat(p->t_sum_ivvt, p->ivvt_dly_valve);
#if SW_GEN >= 430055
            _atomic(1);
#endif
            _bfld(i_FDAE, 0x0007, 0x0002);
        }
    }
    if ((p->cam_av <= p->m_40964 && scratch_bit9) || (p->cam_av >= p->m_40965 && !scratch_bit9))
        b_FDAE_10 = 1;
    tab_axis_x_u8(ldpm_n_32_47, n_32);
    if (b_FDAE_8 || p->m_40A8C >= *c->m_6 || (p->m_40974 <= c_cam_hys_add_ivvt_adh && b_FDAE_10) ||
        tab_curve_u8(ip_toil_max_ivvt_diag__n) <= toil || tab_curve_u8(ip_toil_min_ivvt_diag__n) >= toil) {
        p->m_40944 = 0;
        p->m_40A8B = p->cam_av;
        p->m_40A8C = 0;
        p->t_add_min_adh = 0;
        p->m_40A8E = 0;
        b_FDAE_7 = 1;
    } else {
        if (scratch_bit9) {
            if (p->m_40A8B < p->cam_av) {
                if (p->cam_av - p->m_40A8B > 1) {
                    p->m_40A8C = add_u8_sat(p->m_40A8C, (uint8)(p->cam_av - p->m_40A8B));
                    p->m_40A8B = p->cam_av;
                }
            } else
                p->m_40A8B = p->cam_av;
        } else {
            if (p->m_40A8B > p->cam_av) {
                if (p->m_40A8B - p->cam_av > 1) {
                    p->m_40A8C = add_u8_sat(p->m_40A8C, (uint8)(p->m_40A8B - p->cam_av));
                    p->m_40A8B = p->cam_av;
                }
            } else
                p->m_40A8B = p->cam_av;
        }
        if (p->m_40944 > (c_fac_t_ivvt_adh_1 * u) >> 4) {
            if (!scratch_bit2 && (uint16)(main_loop_tick - p->m_40946) > (uint16)(p->dly_ivvt * c_fac_t_ivvt_adh_2) >> 4) {
                if (p->t_add_min_adh < *c->m_A) {
                    p->m_40944 = 0;
                    p->m_40A8B = p->cam_av;
                    p->m_40A8C = 0;
                    p->t_add_min_adh = add_u8_sat(p->t_add_min_adh, *c->m_8);
                    p->m_40A8E = add_u8_sat(p->m_40A8E, *c->m_8);
                } else {
                    p->t_add_min_adh = *c->m_A;
                    p->lv_ivvt_state_act = 4;
                    b_FDAE_11 = 1;
                    scratch_bit5 = 0;
                }
            }
        } else
            p->m_40946 = main_loop_tick;
        if (!scratch_bit2) {
            if (scratch_bit9)
                p->t_sum_ivvt = add_s16_sat(p->t_sum_ivvt, p->m_40A8E);
            else
                p->t_sum_ivvt = sub_s16_sat(p->t_sum_ivvt, p->m_40A8E);
        }
    }
    if (!b_FDAE_14) {
        switch (p->lv_ivvt_state_act) {
        case 0:
            p->m_40928 = main_loop_tick;
            if (scratch_bit2)
                p->lv_ivvt_state_act = 1;
            else {
                p->m_40934 = cap_time32_t8(&T8_F052);
                p->lv_ivvt_state_act = 3;
            }
            break;
        case 1:
        case 2:
            if (scratch_bit2) {
                if (b_FDAE_13) {
                    switch (p->m_40A7B) {
                    case 1:
                        p->m_4093C = main_loop_tick;
                        p->m_40A7B = 2;
                        break;
                    case 3:
                        t = main_loop_tick - p->m_4093C;
                        if (t > 0xFF)
                            p->t_cam_late_early = 0xFF;
                        else
                            p->t_cam_late_early = t;
                        p->m_4093C = main_loop_tick;
                        p->m_40A7B = 4;
                        break;
                    case 5:
                        t = main_loop_tick - p->m_4093C;
                        if (t > 0xFF)
                            p->t_cam_early_late = 0xFF;
                        else
                            p->t_cam_early_late = t;
                        p->m_40A83 = 2;
                        b_FDAE_13 = 0;
                        break;
                    }
                } else if (b_FDAE_15 && p->m_40948 != 0) {
                    p->m_40A7A = p->cam_av;
                    b_FDAE_14 = 1;
                    p->m_4093C = main_loop_tick;
                } else if (p->lv_ivvt_state_act == 1) {
                    if (main_loop_tick - p->m_40928 >= (uint16)(p->dly_ivvt * c_fac_dly_ivvt_hld) >> 4) {
                        p->m_40A77 = c_sum_seg_dly_ivvthpwm;
                        p->m_40928 = p->m_4092C;
                        p->m_4096D = p->cam_av;
                        p->lv_ivvt_state_act = 2;
                    }
                } else if (p->m_40A77 > 0)
                    p->m_40A77--;
                break;
            }
            if (p->lv_ivvt_state_act == 2 && b_FDAE_10) {
                scratch_bit5 = 1;
                p->m_4096E = p->cam_av;
                p->m_40942 = main_loop_tick;
                if (p->m_40A77 == 0 && !b_FDB2_5 && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 &&
                    !flt_misfire_cyl6) {
                    p->m_40928 = p->m_4092C - p->m_40928;
                    if (p->m_40928 <= 0xFFFF)
                        p->vel_drift_ivvthpwm = muldiv_u16_sat(absdiff_s16(p->cam_av, p->m_4096D), 0xB71B, (uint16)(p->m_40928 >> 2));
                    else {
                        p->m_40928 >>= 8;
                        if (p->m_40928 > 0xFFFF)
                            p->m_40928 = 0xFFFF;
                        p->vel_drift_ivvthpwm = muldiv_u16_sat(absdiff_s16(p->cam_av, p->m_4096D), 0x02DC, (uint16)p->m_40928);
                    }
                    if (p->vel_drift_ivvthpwm > 0xFF)
                        p->vel_drift_ivvthpwm = 0xFF;
                    tab_axis_x_u8_idx(ldp_vel_drift__ivvthpwm_cor_ad, (uint8)p->vel_drift_ivvthpwm);
                    t = tab_curve_u8_idx(id_ivvthpwm_cor_ad__vel_drift);
                    if (p->cam_av <= p->m_4096D) {
                        p->vel_drift_ivvthpwm = -p->vel_drift_ivvthpwm;
                        t = -(uint8)t;
                    }
                    tab_axis_x_u8(ldpm_tmag_1, tmag);
                    p->m_40A76 = c->m_C[i_FB6B] = p->m_40A85[i_FB6B] = add_u8_s16_sat(p->m_40A85[i_FB6B], (sint8)t);
                }
            }
            p->m_40934 = cap_time32_t8(&T8_F052);
            p->lv_ivvt_state_act = 3;
            break;
        case 3:
            p->m_40934 = p->m_4092C;
            if (!scratch_bit2) {
                if (b_FDAE_6 || b_FDAE_8)
                    scratch_bit5 = 0;
                else if (scratch_bit5 && (sint16)abs_s16_to_u16((sint16)p->cam_av - p->m_4096E) >= (sint16)c_cam_dif_min_dly) {
                    scratch_bit5 = 0;
                    p->totz_vanos_gem = (uint16)(main_loop_tick - p->m_40942);
                }
            } else {
                p->m_40928 = main_loop_tick;
                scratch_bit5 = 0;
                p->lv_ivvt_state_act = 1;
            }
            break;
        case 4:
            if (scratch_bit2) {
                p->m_40928 = main_loop_tick;
                p->lv_ivvt_state_act = 1;
            } else {
                p->m_40934 = cap_time32_t8(&T8_F052);
                if (!b_FDAE_10) {
                    p->t_ctl_ivvt = 0;
                    p->t_ctl_ivvt_i = 0;
#if SW_GEN >= 430055
                    _atomic(1);
#endif
                    _bfld(i_FDAE, 0x0007, 0x0004);
                }
            }
            break;
        }
    } else {
        p->cam_dif_thick = sub_s8_sat(p->m_40A7A, p->cam_av);
        if ((uint16)(main_loop_tick - p->m_4093C) > p->m_40948) {
            p->m_40948 = 0;
            b_FDAE_14 = 0;
            b_FDAE_15 = 0;
            p->m_40A84 = 2;
        }
    }
    *f = i_FDAE;
}
