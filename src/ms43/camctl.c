/* camctl_position_ctrl (037 f37_37D3E): per-cam position controller, called once per cam with the cam's control record, its
 * calibration block and its flag word (copied to i_FDAE for the run and written back at the end) */
#include "ms43.h"
#include "globals.h"
#include "bankst.h"
#include "calobj.h"

struct camctl_rec {
    uint32 m_40928, m_4092C, m_40930, m_40934, m_40938;
    uint16 m_4093C, m_4093E, m_40940, m_40942, m_40944, m_40946, m_40948, m_4094A, m_4094C, m_4094E;
    uint8 m_40950;
    sint8 m_40951;
    union w16b m_40952, m_40954;
    sint16 m_40956;
    uint16 m_40958;
    sint16 m_4095A, m_4095C, m_4095E, m_40960, m_40962;
    uint8 m_40964, m_40965, m_40966, m_40967, m_40968, m_40969, m_4096A, m_4096B, m_4096C, m_4096D, m_4096E,
        m_4096F, m_40970, m_40971, m_40972, m_40973, m_40974, m_40975;
    uint8 m_40976[256];
    uint8 m_40A76, m_40A77, m_40A78, m_40A79, m_40A7A, m_40A7B, m_40A7C, m_40A7D, m_40A7E, m_40A7F, m_40A80,
        m_40A81, m_40A82, m_40A83, m_40A84;
    uint8 m_40A85[6];
    uint8 m_40A8B, m_40A8C, m_40A8D, m_40A8E, m_40A8F;
    sint8 m_40A90, m_40A91, m_40A92;
    uint8 m_40A93, m_40A94;
    sint8 m_40A95;
};

struct camctl_cal {
    uint16 m_0, m_2, m_4;
    const uint8 *m_6, *m_8, *m_A;
    uint8 *m_C;
    uint32 t_E, t_12, t_16, t_1A, t_1E, t_22, t_26;
};

#define TB_f34C8C_1     VSEL(0x001D02E7, 0x001D02AD)
#define TB_f34C8C_2     VSEL(0x001D02F0, 0x001D02B6)
#define TB_f34C8C_3     VSEL(0x001D0355, 0x001D031B)
#define TB_f34C8C_4     VSEL(0x001D07D2, 0x001D0739)
#define TB_f34C8C_5     VSEL(0x001D07DB, 0x001D0742)
#define TB_f34C8C_6     VSEL(0x001D09CC, 0x001D0905)
#define TB_f34C8C_7     VSEL(0x001E1040, 0x001E0DE8)
#define TB_f34C8C_8     VSEL(0x001E1044, 0x001E0DEC)
#define TB_f34C8C_9     VSEL(0x001D008D, 0x001D0092)
#define TB_f34C8C_10    VSEL(0x001D1996, 0x001D18CA)
#define TB_f34C8C_11    VSEL(0x001D0605, 0x001D05A4)

#if SW_VERSION == 430069
#pragma c166cc cpu21s on
#endif
#pragma c166cc lstdirect on

extern uint16 i_FDAE;
#pragma c166cc aliased i_FDAE
extern volatile uint16 T8_F052;
extern uint8 v_4007F, v_4020E, v_4042F;
extern uint32 v_u32_40C16;
extern bit b_FDAE_2, b_FDAE_3, b_FDAE_5, b_FDAE_6, b_FDAE_7, b_FDAE_8, b_FDAE_9, b_FDAE_10, b_FDAE_11, b_FDAE_13,
    b_FDAE_14, b_FDAE_15;
extern const uint8 c_70B02, c_70B06, c_70B50, c_70B51, c_70B66, c_70B73, c_70B74, c_70C6E;
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern void tab_axis_y_u8(uint32 p, uint16 v);
extern void tab_axis_x_u8_idx(uint32 p, uint16 v);
extern uint8 tab_curve_u8(uint32 p), tab_curve_u8_idx(uint32 p), tab_map_u8(uint32 p);
extern uint16 tab_map_u16(uint32 p);
extern uint16 abs_s16_to_u16(sint16 x);
extern uint16 div_u32_u16_sat(uint32 a, uint16 b), div_frac_u16_sat(uint16 a, uint16 b);
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern uint16 sub_u16_sat(uint16 a, uint16 b), add_u16_sat(uint16 a, uint16 b);
extern uint16 sub_s16_sat(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 sub_s16_sat_lo(sint16 a, uint16 b);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern sint16 mul_s16_shr14_sat(sint16 a, uint16 b);
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern uint16 f_516E8(uint16 a, uint16 b);
extern sint8 sub_s8_sat(uint8 a, uint8 b);
extern uint8 f_51174(uint8 a, uint8 b);
extern uint8 absdiff_s16(uint16 a, uint16 b);
extern uint8 add_u8_s16_sat(uint16 a, sint16 b);
extern uint32 cap_time32_t8(volatile uint16 *t);

#define CC_AXES     tab_axis_x_u8(TB_f34C8C_1, v_4007F); tab_axis_y_u8(TB_f34C8C_2, v_4042F)
#define CC_HI8(p)   ((uint16)(p)->m_40970 << 8)
#define CC_OPPOSED(p) (((p)->m_40962 > 0 && (p)->m_4095E > 0) || ((p)->m_40962 < 0 && (p)->m_4095E < 0))
#define CC_HOLD     (scratch_bit2 || b_FDAE_6 || (p->m_4095A < 0 && scratch_bit9) || (p->m_4095A >= 0 && !scratch_bit9))

#pragma c166cc swtab 6CA68
/* Closed-loop VANOS camshaft position controller for intake/exhaust bank. */
void camctl_position_ctrl(struct camctl_rec *p, const struct camctl_cal *c, uint16 *f) /* 430069: 0x34C8C */
{
    uint16 t, u;

    i_FDAE = *f;
    if (p->m_40944 == 0)
        p->m_40946 = main_loop_tick;
    if (b_FDAE_6 || scratch_bit2) {
        if (b_FDAE_6) {
            p->m_40960 = -sub_u16_sat(p->m_40960, div_u32_u16_sat(p->m_40938 - p->m_40934, 0x75));
            p->m_40944 = add_u16_sat(p->m_40944, abs_s16_to_u16(sub_s16_sat(p->m_4095E, p->m_40962)));
            p->m_40962 = 0;
        } else if (CC_OPPOSED(p)) {
            if (abs_s16_to_u16(p->m_40962) > abs_s16_to_u16(p->m_4095E))
                { sint16 d_ = p->m_4095E; p->m_40962 -= d_; }
            else
                p->m_40962 = 0;
        }
        p->m_40960 = sub_s16_sat_lo(p->m_40960, div_u32_u16_sat((uint32)v_u32_40C16 - p->m_40938, 0x75));
        p->m_40938 = v_u32_40C16;
        p->m_40952.w = CC_HI8(p);
        p->m_40A8E = 0;
    } else {
        p->m_40960 = sub_s16_sat_lo(p->m_40960, div_u32_u16_sat(p->m_4092C - p->m_40934, 0x75));
        if (p->m_40960 < 0) {
            t = -p->m_40960;
            p->m_40960 = 0;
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
            if (abs_s16_to_u16(p->m_40962) > abs_s16_to_u16(p->m_4095E)) {
                { sint16 d_ = p->m_4095E; p->m_40962 -= d_; }
                p->m_4095E = 0;
                if (abs_s16_to_u16(p->m_40962) > t) {
                    if (p->m_40962 > 0)
                        p->m_40962 -= t;
                    else
                        p->m_40962 += t;
                    t = 0;
                } else {
                    t -= abs_s16_to_u16(p->m_40962);
                    p->m_40962 = 0;
                }
            } else {
                t += abs_s16_to_u16(p->m_40962);
                p->m_40962 = 0;
            }
        } else if (abs_s16_to_u16(p->m_40962) > t) {
            if (p->m_40962 > 0)
                p->m_40962 -= t;
            else
                p->m_40962 += t;
            t = 0;
        } else {
            t -= abs_s16_to_u16(p->m_40962);
            p->m_40962 = 0;
        }
        if (abs_s16_to_u16(p->m_4095E) > t) {
            if (p->m_4095E > 0) {
                p->m_40952.w += div_frac_u16_sat(t >> 2, p->m_40940);
                if (p->m_40952.b.hi > p->m_40970)
                    p->m_40952.w = CC_HI8(p);
            } else {
                p->m_40952.w -= div_frac_u16_sat(t >> 2, p->m_40940);
                if (p->m_40952.b.hi < p->m_40970)
                    p->m_40952.w = CC_HI8(p);
            }
        } else
            p->m_40952.w = CC_HI8(p);
    }
    { uint8 v_ = p->m_40952.b.hi; p->m_40976[++p->m_40975] = v_; }
    p->m_40970 = p->m_40971;
    p->m_40A92 = sub_s8_sat(p->m_40970, p->m_40952.b.hi);
    if (p->m_40A92) {
        CC_AXES;
        if (p->m_40A92 > 0) {
            b_FDAE_3 = 0;
            p->m_40940 = tab_map_u16(c->t_E);
        } else {
            b_FDAE_3 = 1;
            p->m_40940 = tab_map_u16(c->t_12);
        }
        p->m_4095E = mul_s16_shr14_sat((sint16)p->m_40A92 << 8, p->m_40940);
        if (p->m_4095E == 0)
            p->m_40952.w = CC_HI8(p);
    } else
        p->m_4095E = 0;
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
        p->m_40972 = clamp_s16((uint16)p->m_40973 + p->m_40958, 0, 0xFF);
    else
        p->m_40972 = clamp_s16((uint16)p->m_40973 + p->m_40958 + p->m_40951, 0, 0xFF);
    p->m_40A91 = sub_s8_sat(p->m_40972, p->m_40970);
    p->m_40974 = abs_s16_to_u16(p->m_40A91);
    p->m_40A90 = sub_s8_sat(p->m_40972, p->m_40954.b.hi);
    if (p->m_40A90) {
        CC_AXES;
        if (!scratch_bit9)
            p->m_40967 = tab_map_u8(c->t_16);
        else
            p->m_40967 = tab_map_u8(c->t_1A);
        tab_axis_x_u8(TB_f34C8C_3, v_4007F);
        t = tab_curve_u8(c->t_26);
        tab_axis_x_u8(TB_f34C8C_4, abs_s16_to_u16(p->m_40A90));
        tab_axis_y_u8(TB_f34C8C_5, p->m_40967);
        if (p->m_40A90 < 0) {
            p->m_4095C = -(sint16)(((uint16)tab_map_u8(c->t_22) * t) >> 6);
            if (p->m_40962 < 0)
                p->m_40962 = add_s16_sat(p->m_40962, p->m_4095C);
            else
                p->m_40962 = p->m_4095C;
        } else {
            p->m_4095C = ((uint16)tab_map_u8(c->t_1E) * t) >> 6;
            if (p->m_40962 > 0)
                p->m_40962 = add_s16_sat(p->m_40962, p->m_4095C);
            else
                p->m_40962 = p->m_4095C;
        }
        if (p->m_40A8D) {
            CC_AXES;
            if (p->m_40A90 > 0) {
                t = mul_s16_shr8_sat(f_516E8(p->m_40A90, (uint16)c_70B50 << 8), tab_map_u16(c->t_E) << 2);
                { sint16 m_ = p->m_40962, s_ = t;
                if (s_ > m_) {
                    m_ = t;
                    p->m_40962 = m_;
                } }
            } else {
                t = mul_s16_shr8_sat(f_516E8(p->m_40A90, (uint16)c_70B51 << 8), tab_map_u16(c->t_12) << 2);
                { sint16 m_ = p->m_40962, s_ = t;
                if (s_ < m_) {
                    m_ = t;
                    p->m_40962 = m_;
                } }
            }
        }
    } else {
        p->m_40962 = 0;
        p->m_4095C = 0;
    }
    p->m_4095A = sub_s16_sat(p->m_4095E, p->m_40962);
    if (CC_HOLD) {
        t = abs_s16_to_u16(p->m_4095A);
        p->m_4094C = 0;
    } else {
        p->m_4094C = div_u32_u16_sat((uint32)v_u32_40C16 - p->m_4092C, 0x75);
        t = sub_u16_sat(abs_s16_to_u16(p->m_4095A), sub_u16_sat(sub_u16_sat(p->m_4094C, p->m_40960), p->m_40A8E));
    }
    if (p->m_4095A < 0)
        u = p->m_40969;
    else
        u = p->m_4096A;
    if (t == 0 || (t < u && CC_HOLD) || b_FDAE_14)
        _bfld(i_FDAE, 0x0007, 0x0004);
    else {
        if (scratch_bit2 || b_FDAE_6)
            p->m_40A8E = p->m_40A8F;
        if (p->m_4095A < 0) {
            b_FDAE_8 = scratch_bit9;
            scratch_bit9 = 0;
            if (b_FDAE_8)
                p->m_40960 = p->m_4096B;
            else {
                if (p->m_40960 < 0)
                    p->m_40960 = -p->m_40960;
                if ((uint16)p->m_40960 > p->m_4096B)
                    p->m_40960 = p->m_4096B;
            }
            p->m_4095A = sub_s16_sat(p->m_4095A, p->m_40960);
            _bfld(i_FDAE, 0x0007, 0x0001);
        } else {
            b_FDAE_8 = !scratch_bit9;
            scratch_bit9 = 1;
            if (b_FDAE_8)
                p->m_40960 = p->m_4096C;
            else {
                if (p->m_40960 < 0)
                    p->m_40960 = -p->m_40960;
                if ((uint16)p->m_40960 > p->m_4096C)
                    p->m_40960 = p->m_4096C;
            }
            p->m_4095A = add_s16_sat(p->m_4095A, p->m_40960);
            _bfld(i_FDAE, 0x0007, 0x0002);
        }
    }
    if ((p->m_40972 <= p->m_40964 && scratch_bit9) || (p->m_40972 >= p->m_40965 && !scratch_bit9))
        b_FDAE_10 = 1;
    tab_axis_x_u8(TB_f34C8C_6, v_4007F);
    if (b_FDAE_8 || p->m_40A8C >= *c->m_6 || (p->m_40974 <= c_70B06 && b_FDAE_10) ||
        tab_curve_u8(TB_f34C8C_7) <= v_4042F || tab_curve_u8(TB_f34C8C_8) >= v_4042F) {
        p->m_40944 = 0;
        p->m_40A8B = p->m_40972;
        p->m_40A8C = 0;
        p->m_40A8F = 0;
        p->m_40A8E = 0;
        b_FDAE_7 = 1;
    } else {
        if (scratch_bit9) {
            if (p->m_40A8B < p->m_40972) {
                if (p->m_40972 - p->m_40A8B > 1) {
                    p->m_40A8C = f_51174(p->m_40A8C, (uint8)(p->m_40972 - p->m_40A8B));
                    p->m_40A8B = p->m_40972;
                }
            } else
                p->m_40A8B = p->m_40972;
        } else {
            if (p->m_40A8B > p->m_40972) {
                if (p->m_40A8B - p->m_40972 > 1) {
                    p->m_40A8C = f_51174(p->m_40A8C, (uint8)(p->m_40A8B - p->m_40972));
                    p->m_40A8B = p->m_40972;
                }
            } else
                p->m_40A8B = p->m_40972;
        }
        if (p->m_40944 > (c_70B73 * u) >> 4) {
            if (!scratch_bit2 && (uint16)(main_loop_tick - p->m_40946) > (uint16)(p->m_40967 * c_70B74) >> 4) {
                if (p->m_40A8F < *c->m_A) {
                    p->m_40944 = 0;
                    p->m_40A8B = p->m_40972;
                    p->m_40A8C = 0;
                    p->m_40A8F = f_51174(p->m_40A8F, *c->m_8);
                    p->m_40A8E = f_51174(p->m_40A8E, *c->m_8);
                } else {
                    p->m_40A8F = *c->m_A;
                    p->m_40966 = 4;
                    b_FDAE_11 = 1;
                    scratch_bit5 = 0;
                }
            }
        } else
            p->m_40946 = main_loop_tick;
        if (!scratch_bit2) {
            if (scratch_bit9)
                p->m_4095A = add_s16_sat(p->m_4095A, p->m_40A8E);
            else
                p->m_4095A = sub_s16_sat(p->m_4095A, p->m_40A8E);
        }
    }
    if (!b_FDAE_14) {
        switch (p->m_40966) {
        case 0:
            p->m_40928 = main_loop_tick;
            if (scratch_bit2)
                p->m_40966 = 1;
            else {
                p->m_40934 = cap_time32_t8(&T8_F052);
                p->m_40966 = 3;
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
                            p->m_40A7F = 0xFF;
                        else
                            p->m_40A7F = t;
                        p->m_4093C = main_loop_tick;
                        p->m_40A7B = 4;
                        break;
                    case 5:
                        t = main_loop_tick - p->m_4093C;
                        if (t > 0xFF)
                            p->m_40A80 = 0xFF;
                        else
                            p->m_40A80 = t;
                        p->m_40A83 = 2;
                        b_FDAE_13 = 0;
                        break;
                    }
                } else if (b_FDAE_15 && p->m_40948 != 0) {
                    p->m_40A7A = p->m_40972;
                    b_FDAE_14 = 1;
                    p->m_4093C = main_loop_tick;
                } else if (p->m_40966 == 1) {
                    if (main_loop_tick - p->m_40928 >= (uint16)(p->m_40967 * c_70B66) >> 4) {
                        p->m_40A77 = c_70C6E;
                        p->m_40928 = p->m_4092C;
                        p->m_4096D = p->m_40972;
                        p->m_40966 = 2;
                    }
                } else if (p->m_40A77 > 0)
                    p->m_40A77--;
                break;
            }
            if (p->m_40966 == 2 && b_FDAE_10) {
                scratch_bit5 = 1;
                p->m_4096E = p->m_40972;
                p->m_40942 = main_loop_tick;
                if (p->m_40A77 == 0 && !b_FDB2_5 && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 &&
                    !flt_misfire_cyl6) {
                    p->m_40928 = p->m_4092C - p->m_40928;
                    if (p->m_40928 <= 0xFFFF)
                        p->m_40956 = muldiv_u16_sat(absdiff_s16(p->m_40972, p->m_4096D), 0xB71B, (uint16)(p->m_40928 >> 2));
                    else {
                        p->m_40928 >>= 8;
                        if (p->m_40928 > 0xFFFF)
                            p->m_40928 = 0xFFFF;
                        p->m_40956 = muldiv_u16_sat(absdiff_s16(p->m_40972, p->m_4096D), 0x02DC, (uint16)p->m_40928);
                    }
                    if (p->m_40956 > 0xFF)
                        p->m_40956 = 0xFF;
                    tab_axis_x_u8_idx(TB_f34C8C_9, (uint8)p->m_40956);
                    t = tab_curve_u8_idx(TB_f34C8C_10);
                    if (p->m_40972 <= p->m_4096D) {
                        p->m_40956 = -p->m_40956;
                        t = -(uint8)t;
                    }
                    tab_axis_x_u8(TB_f34C8C_11, v_4020E);
                    p->m_40A76 = c->m_C[i_FB6B] = p->m_40A85[i_FB6B] = add_u8_s16_sat(p->m_40A85[i_FB6B], (sint8)t);
                }
            }
            p->m_40934 = cap_time32_t8(&T8_F052);
            p->m_40966 = 3;
            break;
        case 3:
            p->m_40934 = p->m_4092C;
            if (!scratch_bit2) {
                if (b_FDAE_6 || b_FDAE_8)
                    scratch_bit5 = 0;
                else if (scratch_bit5 && (sint16)abs_s16_to_u16((sint16)p->m_40972 - p->m_4096E) >= (sint16)c_70B02) {
                    scratch_bit5 = 0;
                    p->m_40968 = (uint16)(main_loop_tick - p->m_40942);
                }
            } else {
                p->m_40928 = main_loop_tick;
                scratch_bit5 = 0;
                p->m_40966 = 1;
            }
            break;
        case 4:
            if (scratch_bit2) {
                p->m_40928 = main_loop_tick;
                p->m_40966 = 1;
            } else {
                p->m_40934 = cap_time32_t8(&T8_F052);
                if (!b_FDAE_10) {
                    p->m_4095C = 0;
                    p->m_40962 = 0;
                    _bfld(i_FDAE, 0x0007, 0x0004);
                }
            }
            break;
        }
    } else {
        p->m_40A95 = sub_s8_sat(p->m_40A7A, p->m_40972);
        if ((uint16)(main_loop_tick - p->m_4093C) > p->m_40948) {
            p->m_40948 = 0;
            b_FDAE_14 = 0;
            b_FDAE_15 = 0;
            p->m_40A84 = 2;
        }
    }
    *f = i_FDAE;
}
#pragma c166cc swtab off
