/* ignition.c - ignition: base advance, corrections, coil and knock related limits */
#include "ms43.h"
#include "calapi.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "ds2.h"
#include "e4bc.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

/* byte value plus a signed map offset: a negative sum (S16_MIN and up as unsigned) becomes 0, else it moves to the high byte */
#define NEG0_SHL8(x) \
    if ((x) >= S16_MIN) \
        (x) = 0; \
    else \
        (x) = (x) << 8

inline bit nzb(uint8 x) { return x != 0; }

inline bit or3(bit a, bit b, bit c) { return a || b || c; }

extern const uint16 c_6C854[];
extern const uint16 c_6C860[];
extern const uint16 c_6C86C[];
extern const uint16 c_6C878[];
extern const uint16 c_6C884[];
extern const uint16 c_cur_igc_fac_max;    /* 430069: 0x70116 */
extern const uint16 c_cur_igc_fac_min;    /* 430069: 0x70118 */
extern const uint16 c_iga_lgrd_ch;        /* 430069: 0x706B0 */
extern const uint16 c_t_iga_lgrd_puc_msr; /* 430069: 0x708C2 */
extern const uint16 c_t_min_ch_3_act_pl;  /* 430069: 0x708E4 */
extern const uint16 c_t_puc_deacc_vs;     /* 430069: 0x708F2 */
extern const uint16 c_v_var_ign_coil_pc;  /* 430069: 0x709F6 */
extern const uint16 c_t_iga_ch_mon;       /* 430069: 0x712CE */
extern const uint32 c_6CAB4[6], c_6CACC[6];
extern const uint8 c_cycnr_ad_adc_knk; /* 430069: 0x7011C */
extern const uint8 c_cycnr_ad_rtd_knk; /* 430069: 0x7011E */
extern const uint8 c_cur_igc_cycnr;    /* 430069: 0x70B3F */
extern const uint8 c_fac_ron_ad_cold;  /* 430069: 0x70B71 */
extern const uint8 c_fac_ron_ad_hot;   /* 430069: 0x70B72 */
extern const uint8 c_t_max_cs;         /* 430069: 0x70CA1 */
extern const uint8 c_tco_fac_ron_max;  /* 430069: 0x70CE8 */
extern const uint8 c_tco_fac_ron_min;  /* 430069: 0x70CE9 */
extern uint16 n_engine, x_u16_arr_E2B8[], x_u16_arr_E2F8[6], fac_ron_ad;
extern uint8 x_u8_E38C, v_u8_arr_403A2[6];

extern uint16 tab_curve_near_u16(uint16 t, uint8 x);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);
extern sint16 add_s16_sat(sint16 a, sint16 b);

/* near tables of x_E4B8 over vb (tab_curve_near_u16) */
#if SW_VERSION == 430037
#define TAB_E4B8       0x4568
#else
#define TAB_E4B8_FD32  0x4724                     /* b_FD32_3 set */
#define TAB_E4B8       0x471C
#endif

void igc_cur_fac_calc(void) /* 430069: 0x2BBB4; name inferred */
{
    register uint16 i;
#if SW_VERSION == 430037   /* one table; the x_E4BC request (ign_xe4bc_update in 430069) is written inline */
    x_E4B8 = tab_curve_near_u16(TAB_E4B8, vb);
    E4BC_UPDATE()
#else
    if (b_FD32_3)
        x_E4B8 = tab_curve_near_u16(TAB_E4B8_FD32, vb);
    else
        x_E4B8 = tab_curve_near_u16(TAB_E4B8, vb);
    ign_xe4bc_update();
#endif
    if (flag_vb_low_supply)
        x_E4B6 = 0x8000;
    else
        x_E4B6 = 0xA000;
    v_401CB = (uint8)(c_cur_igc_cycnr * 6);
    b_FD32_10 = 0;
    misfire_cyl_metric[0] = 0x8000;
    x_u16_arr_E2B8[0] = 0x8000;
    for (i = 1; i < 6; i++) {
        ((uint8 *)x_u16_arr_E2B8)[i * 2] = 0;
        misfire_cyl_metric[i] = clamp_u16(x_u16_arr_E2B8[i], c_cur_igc_fac_min, c_cur_igc_fac_max);
    }
}

extern const uint16 c_706AC;
extern const uint16 c_706C4;
extern const uint16 c_706AE;
extern const uint8 fc_70B9F;
extern bit b_FD42_15;
extern const uint16 c_706AA;
extern bit b_FD2E_12;
extern uint8 x_E383;
extern bit b_FD54_2;
extern uint8 v_4042F;
extern uint8 v_401D5;
extern bit b_FD38_3;
extern uint8 v_40405;
extern uint8 v_401CA;
extern bit b_FD42_14;
extern uint8 v_4007F;
extern sint8 v_s8_4020B;
extern uint8 v_4086F;
extern uint8 v_40847;
extern const uint8 c_70DCB;
extern uint8 v_4047F;
extern uint8 v_40425;
extern bit b_FD16_13;
extern sint8 v_s8_4020A;
extern uint16 x_E32C;
extern bit b_FD50_12;
extern uint8 v_40433;
extern volatile uint16 v_vol_40926, x_vol_E2B4;
extern uint8 x_u8_E2B3;
#if SW_VERSION == 430037
extern uint8 x_u8_E2AB;
extern volatile uint8 x_vol_E2AB;  /* 430037: the stored limit byte at 0xE28D */
#endif
extern volatile uint8 x_vol_E2A9;
extern uint8 x_u8_E2A9;
extern volatile uint8 x_vol_E383, v_vol_40849, v_vol_4083F;
#if SW_VERSION == 430037
extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
#endif
extern const uint8 c_6C700[];
extern const uint8 c_6C70C[];
extern const uint8 c_6C714[];
extern const uint8 c_6C754[];
extern const uint8 c_6C75C[];
extern const uint8 c_6C764[];
extern const uint8 c_6C76C[];
extern const uint8 c_6C774[];
extern const uint8 c_6C780[];
extern const uint8 c_6C78C[];
extern const uint8 c_6C798[];
extern const uint8 c_6C7A0[];
extern const uint8 c_6C7A8[];
extern const uint8 c_6C7B0[];
extern const uint8 c_6C7C4[];
extern const uint8 c_6C7D0[];
extern const uint8 c_6C7D8[];
extern const uint8 c_6C7E0[];
extern const uint8 c_6C7E8[];
extern const uint8 c_6C7F4[];
extern const uint8 c_6C800[];
extern const uint8 c_6C80C[];
extern const uint8 c_6C818[];
extern const uint8 c_6C824[];
extern const uint8 c_6C830[];
extern const uint8 c_6C83C[];
extern const uint8 c_6C848[];
extern const uint8 c_6C890[];
extern const uint8 c_6C89C[];
extern const uint8 c_6C8A8[];
extern const uint16 c_706A6;
extern const uint16 c_706A8;
extern const uint16 c_706B2;
extern const uint16 c_706B4;
extern const uint16 c_706BC;
extern const uint16 c_706BE;
extern const uint16 c_706C2;
extern const uint16 c_707B6;
extern const uint16 c_708C0;
extern const uint16 c_708C6;
extern const uint16 c_70B42;
extern const uint16 c_70BA3;
extern const uint16 c_70BA6;
extern const uint16 c_70BA7;
extern const uint8 c_70C03;
extern const uint8 c_70C8E;
extern const uint8 c_70D00;
extern const uint8 c_70DCC;
extern uint8 v_401BF;
extern uint8 v_401C1;
extern uint8 v_401C2;
extern uint8 v_401C3;
extern uint8 v_401C5;
extern uint8 v_401C6;
extern uint8 v_401C8;
extern uint8 v_401CC;
extern uint8 v_401CD;
extern uint8 v_401D0;
extern uint8 v_401D3;
extern uint8 v_401D4;
extern uint8 v_401D6;
extern uint8 v_401DA;
extern uint8 v_401DE;
extern uint8 v_4040D;
extern uint8 v_40437;
extern uint8 v_4083F;
extern uint16 v_40842;
extern uint16 v_40844;
extern uint16 v_4084A;
extern uint16 v_4084C;
extern uint16 x_E0E4;
extern sint8 v_s8_400DC;
extern uint16 x_E2AA;
extern uint16 x_E2C8;
extern uint8 x_E305;

extern uint8 tab_dcurve_b_u8(uint16 rate, uint16 x);
extern uint8 tab_dmap_bw_u8(const uint8 *rate, uint16 x, uint16 y);
extern uint8 tab_dcurve_b_u8_idx(const uint8 *rate, uint16 x);
extern uint8 lerp_u8_q5(uint16 a, uint16 b, sint16 f);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern uint16 slew_u16(uint16 rate, uint16 v, uint16 d);
extern uint16 sub_s16_sat_pos(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint16 a, uint16 b);
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern void tab_axis_y_u16(uint32 p, uint16 v);
extern uint8 tab_map_u8(uint32 p);
extern void ign_angle_main_calc(void);

extern bit b_FD0A_1, b_FD2E_14, b_FD30_0, b_FD30_1, b_FD32_15;
extern bit b_FD98_7, b_FD98_10, b_FD98_11, b_FD98_13;

extern const uint16 c_706A6, c_706A8, c_706B2, c_706B4, c_706BC, c_706BE, c_706C2;
extern const uint16 c_707B6, c_708C0, c_708C6, c_70B42, c_70BA3, c_70BA6, c_70BA7;
extern const uint8 c_70C03, c_70C8E, c_70D00, c_70DCC;

extern uint8 v_401BF, v_401C1, v_401C2, v_401C3, v_401C5, v_401C6, v_401C8;
extern uint8 v_401CC, v_401CD, v_401D0, v_401D3, v_401D4, v_401D6, v_401DA, v_401DE;
extern uint8 v_4040D, v_40437;

extern uint16 v_40842, v_40844, v_4084A, v_4084C;
extern uint16 x_E0E4;
extern sint8 v_s8_400DC;
extern uint16 x_E2AA, x_E2C8;
extern uint8 v_s8_40A91;

#define CTR(x)  ((uint16)(x) - 0x80)
#define TICK5   (cyl_period_ticks[cyl_idx_cur] >> (uint8)(5 - v_40425))

/* ignition angle: base value, corrections, torque intervention and ramps */
void ign_angle_ramp_limit(void) /* 430069: 0x2C2E0; 430037: f37_307DC */
{
    uint16 rate;
    uint16 step;
    uint16 lim;
    uint16 acc;

    if (!flag_igk_on) {
        if (v_401C9 < LO_BYTE(c_70B42))
            v_401C9++;
        else {
            fcut_cyl1_ign_req = 1;
            fcut_cyl2_ign_req = 1;
            fcut_cyl3_ign_req = 1;
            fcut_cyl4_ign_req = 1;
            fcut_cyl5_ign_req = 1;
            fcut_cyl6_ign_req = 1;
            fcut_cyl1_active = 1;
            fcut_cyl2_active = 1;
            fcut_cyl3_active = 1;
            fcut_cyl4_active = 1;
            fcut_cyl5_active = 1;
            fcut_cyl6_active = 1;
        }
    }
    if (!b_FD48_0) {
        switch (sys_flags_fd9a & 7) {
        case 1:
            v_401D3 = tab_dcurve_w_u8(c_6C7D0, x_E0E4);
            if (v_4119C > 0xFF)
                rate = 0xFF;
            else
                rate = v_4119C;
            acc = CTR(tab_dcurve_b_u8((uint16)c_6C714, (uint8)(amb_press_norm >> 8)))
                + (v_401D3 + CTR(scale_centered_u8(v_401D6, tab_dmap_bb_u8((uint16)c_6C700, v_40433, (uint8)rate))));
#if SW_VERSION == 430069   /* 430037: no c_70BA3 correction here */
            if (b_FD50_12)
                acc += CTR(LO_BYTE(c_70BA3));
#endif
        break;
        case 2:
            if (vanos_bank_a_state == 3)
                v_401D3 = tab_dmap_ww_u8(c_6C7E8, x_E0E4, x_E32C);
            else if (vanos_bank_a_state != 2)
                v_401D3 = tab_dmap_ww_u8(c_6C7F4, x_E0E4, x_E32C);
            else {
                tab_axis_x_u16(VSEL(0x001D106E, 0x001D0F78), x_E0E4);
                tab_axis_y_u16(VSEL(0x001D107C, 0x001D0F86), x_E32C);
                v_401D3 = lerp_u8_q5(tab_map_u8(VSEL(0x001D3470, 0x001D3473)), tab_map_u8(VSEL(0x001D35D4, 0x001D35D7)), v_s8_4020A);
            }
            acc = v_401D3 + CTR(v_40437) + CTR(v_401D1) + CTR(v_401D2);
#if SW_VERSION == 430069
            if (isa_pwm_ctrl_active || !b_FD16_13) {
#else
            if (isa_pwm_ctrl_active || b_FD16_13) {
#endif
#if SW_VERSION == 430069
                if (cfg_trans_smg)
                    goto alt_corr;
                if (cfg_trans_auto)
                    goto alt_corr;
                    if (flag_clutch_pressed)
                        v_4084C = c_708C6;
                    else
                        v_4084C = sub_u16_sat(v_4084C, TICK5);
                    if (flag_clutch_pressed || v_4084C > 0) {
                        if (v_4047F > c_70DCC)
                            acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C8A8, isa_rpm_err_corr + 0x8000), v_401DE), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                        else
                            acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C8A8, isa_rpm_err_corr + 0x8000), v_401DE));
                    } else {
                        if (v_4047F > c_70DCB)
                            acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                        else
                            acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE));
                    }
                goto corr_done;
alt_corr:
                    if (v_4047F > c_70DCB)
                        acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                    else
                        acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE));
corr_done:
                ;
#else
                if (v_4047F > c_70DCB)
                    acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                else
                    acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), v_401DE));
#endif
            } else {
                if (b_FD36_8)
                    acc += CTR(tab_dcurve_w_u8(c_6C7D8, isa_rpm_err_corr + 0x8000));
            }
            if (b_FD30_5) {
                acc += CTR(v_40847);
                b_FD30_5 = 0;
            } else {
                v_40844 = tab_dmap_bb_u8((uint16)c_6C7C4, v_4086F, x_E33B) << 8;
                if (absdiff_u16(v_40844, v_40846) < c_706A8)
                    v_40846 = v_40844;
                else if (v_40844 < v_40846)
                    v_40846 = sub_u16_sat(v_40846, c_706A8);
                else
                    v_40846 = add_u16_sat(v_40846, c_706A8);
                acc += CTR(v_40847);
            }
        break;
        default:
        if ((opst_part_load || ign_ramp_init_flag || (b_FD2C_4 && !b_FD30_3))) {
#if SW_VERSION == 430069
            if (!b_FD2C_4 || opst_puc) {
#else
            if (!b_FD2C_4) {
#endif
                if (vanos_bank_a_state != 3) {
                    if (vanos_bank_a_state != 2)
                        v_401D3 = tab_dmap_ww_u8(c_6C80C, x_E0E4, x_E32C);
                    else {
                    tab_axis_x_u16(VSEL(0x001D101A, 0x001D0F24), x_E0E4);
                    tab_axis_y_u16(VSEL(0x001D1044, 0x001D0F4E), x_E32C);
                    rate = tab_map_u8(VSEL(0x001D3315, 0x001D3318));
                    v_401C8 = (uint16)muldiv_s16_sat(x_E305, (uint16)tab_map_u8(VSEL(0x001D31D5, 0x001D31D8)) - (uint8)rate, 0xFF) + rate;
                    v_401D3 = lerp_u8_q5(tab_map_u8(VSEL(0x001D3494, 0x001D3497)), v_401C8, v_s8_4020B);
                    }
                } else
                    v_401D3 = tab_dmap_ww_u8(c_6C800, x_E0E4, x_E32C);
            }
            v_401D0 = scale_centered_u8(tab_dmap_bb_u8((uint16)c_6C774, v_4007F, HI_BYTE(x_E32C)), v_401C2);
            acc = v_401D3 + CTR(v_401D0);
            if (acc >= 0x8000)
                v_401C5 = 0;
            else if (acc > 0xFF)
                v_401C5 = 0xFF;
            else
                v_401C5 = acc;
            if (opst_part_load) {
                if (tq_limit_mode == 0) {
                    if (!b_FD32_7 && !b_FD32_14 && !b_FD42_10 && (b_FD42_14 || b_FD42_8)) {
                        b_FD32_7 = 1;
                        b_FD32_8 = 1;
                        v_401CD = tab_dcurve_b_u8_idx(c_6C798, v_4007F);
                        b_FD2E_14 = flag_clutch_pressed;
                    }
                } else {
                    v_40220 = 0x80;
                    b_FD30_4 = 0;
                    ign_tq_red_req_b = 0;
                    ign_tq_red_req_a = 0;
                    b_FD32_8 = 0;
                    b_FD32_7 = 0;
                    b_FD32_14 = 0;
                    x_E3BE = 0;
                }
                if (v_401CD >= (1 << v_40425))
                    v_401CD -= 1 << v_40425;
                else
                    v_401CD = 0;
                if (b_FD32_7 && v_401CD == 0) {
                    b_FD30_4 = 1;
                    lim = scale_centered_u8(scale_centered_u8(tab_dmap_bb_u8((uint16)c_6C780, v_4007F, HI_BYTE(x_E32C)), v_401BF), v_401CA);
                    if ((b_FD32_8 || (!b_FD32_14 && !b_FD42_10 && (b_FD42_14 || b_FD42_8))) && (uint8)lim < v_40220) {
                        if (b_FD32_8) {
                            b_FD32_8 = 0;
                            if (c_70C8E != 0) {
                                b_FD32_14 = 1;
                                x_E3BE = c_70C8E;
                            }
                        }
                        v_40220 = lim;
                        v_401D4 = tab_dcurve_b_u8_idx(c_6C7A0, v_4007F);
                        ign_tq_red_req_a = 1;
                    }
                }
                if (b_FD30_4) {
                    if (x_E0E4 < c_707B6 && flag_clutch_pressed != b_FD2E_14) {
                        v_40220 = 0x80;
                        b_FD30_4 = 0;
                        ign_tq_red_req_b = 0;
                        ign_tq_red_req_a = 0;
                        b_FD32_8 = 0;
                        b_FD32_7 = 0;
                        b_FD32_14 = 0;
                        x_E3BE = 0;
                    }
                    if (v_401D4 == 0) {
                        v_40220 = 0x80;
                        b_FD30_4 = 0;
                        ign_tq_red_req_b = 1;
                    } else {
                        if (v_401D4 >= (1 << v_40425))
                            v_401D4 -= 1 << v_40425;
                        else
                            v_401D4 = 0;
                        acc += CTR(v_40220);
                    }
                }
                if (v_4007F <= c_70C03 && v_40433 >= c_70D00) {
                    acc += CTR(tab_dcurve_b_u8((uint16)c_6C7A8, (uint8)(BANK_A(0).m_40A91 + 0x80)));
                    acc += CTR(tab_dcurve_b_u8((uint16)c_6C7B0, (uint8)(BANK_A(1).m_40A91 + 0x80)));
                }
                acc += CTR(scale_centered_u8(tab_dmap_ww_u8(c_6C818, x_E0E4, x_E33A), (uint16)tab_dmap_wb_u8(c_6C824, idle_tq_reserve, v_40405)));
            }
        } else {
            if (b_FD2C_3) {
                if (!flag_ac_clutch_on)
                    v_401D3 = tab_dmap_wb_u8(c_6C848, x_E0E4, v_40433);
                else
                    v_401D3 = tab_dmap_wb_u8(c_6C83C, x_E0E4, v_40433);
            } else
                v_401D3 = tab_dmap_wb_u8(c_6C830, x_E0E4, v_40433);
            acc = v_401D3;
            v_401C5 = v_401D3;
        }

        }
        /* common corrections */
        if (b_FD38_3 && !vanos_ex_timer_done) {
#if SW_VERSION == 430069
            b_FD32_15 = 1;
#endif
            v_40840 = sub_u16_sat(v_40840, c_706B2 << v_40425);
            if (HI_BYTE(v_40840) <= v_401D5) {
                HI_BYTE(v_40840) = v_401D5;
                LO_BYTE(v_40840) = 0;
            }
#if SW_VERSION == 430069
            v_4084A = c_708C0;
#endif
            v_4083E = mul_s16_shr8_sat(v_40840 + 0x8000, tab_dcurve_w_u8(c_6C70C, idle_rpm_err + 0x8000) << 1) + 0x8000;
#if SW_VERSION == 430069
        } else if (v_4084A == 0) {
            b_FD32_15 = 0;
#else
        } else {
#endif
            if (v_40840 < 0x8000) {
                v_40840 = add_u16_sat(v_40840, c_706B4 << v_40425);
                if (v_40840 > 0x8000) {
                    v_4083E = v_40840 = 0x8000;
                } else
                    v_4083E = mul_s16_shr8_sat(v_40840 + 0x8000, tab_dcurve_w_u8(c_6C70C, idle_rpm_err + 0x8000) << 1) + 0x8000;
            } else {
                v_4083E = v_40840 = 0x8000;
            }
        }
#if SW_VERSION == 430069   /* 430037: no v_4084A / x_E2C6 / v_40848 block */
        v_4084A = sub_u16_sat(v_4084A, TICK5);
        v_401DA = tab_dmap_bw_u8(c_6C89C, v_4040D, x_E0E4);
        if (v_401DA > HI_BYTE(x_E2C6))
            rate = c_706BE;
        else
            rate = c_706BC;
        x_E2C6 = slew_u16((uint16)v_401DA << 8, x_E2C6, rate);
        acc += CTR(HI_BYTE(x_E2C6));
        if (b_FD22_0) {
            if (opst_idle)
                rate = tab_dmap_wb_u8(c_6C890, x_E1AC + 0x8000, v_4042F) << 8;
            else
                rate = 0x8000;
            v_40848 = slew_u16(rate, v_40848, c_706C2 << v_40425);
        } else
            v_40848 = 0x8000;
#endif
        b_FD54_2 = 0;
        if (opst_idle) {
            v_401C6 = (uint16)(v_4049C + ((uint16)v_4049D - 0x80));
            if (x_vol_E383 < v_401C6)
                v_401C6 = x_vol_E383;
            if (v_vol_40849 < v_401C6)
                v_401C6 = v_vol_40849;
#if SW_VERSION != 430069
            else if (v_401C6 < 0x80)
                b_FD54_2 = 1;
#endif
#if SW_VERSION == 430069
            if (v_vol_4083F < v_401C6)
                v_401C6 = v_vol_4083F;
            else if (v_401C6 < 0x80)
                b_FD54_2 = 1;
#endif
            acc += CTR(v_401C6);
        } else {
            v_401C6 = 0x80;
            if (vanos_in_timer_done && !b_FD42_13 && v_4049C < 0x80) {
                acc += CTR(v_4049C);
                b_FD54_2 = 1;
            }
            if (vanos_ex_timer_done && v_4049D < 0x80) {
                acc += CTR(v_4049D);
                b_FD54_2 = 1;
            }
            if (flag_iga_overrun_act && x_E383 < 0x80) {
                acc += CTR(x_vol_E383);
                b_FD54_2 = 1;
            }
            acc += CTR(v_4083F);
        }

        if (opst_overrun || opst_puc) {
            if (!b_FD2C_4 || b_FD30_3) {
                if (!ign_ramp_init_flag) {
                    step = div_frac_u16_sat(TICK5, iga_ramp_decay_tmr);
                    lim = (uint16)v_401D3 << 8;
                    if (lim < iga_ramp_filt && iga_ramp_decay_tmr > 0) {
                        iga_ramp_filt = sub_u16_sat(iga_ramp_filt, mulfrac_u16(iga_ramp_filt - lim, step));
                        acc = x_u8_E2B3;
                        if (acc <= v_401D3)
                            acc = v_401D3;
                        iga_trim_blend = 0x8000 - mulfrac_u16(0x8000 - iga_trim_blend, 0xFFFF - step);
                    } else if (b_FD2C_5) {
                        iga_ramp_filt = add_u16_sat(iga_ramp_filt, mulfrac_u16(lim - iga_ramp_filt, step));
                        acc = x_u8_E2B3;
                        if (acc >= v_401D3) {
                            acc = v_401D3;
                            b_FD2C_5 = 0;
                        }
                        iga_trim_blend = 0x8000 - mulfrac_u16(0x8000 - iga_trim_blend, 0xFFFF - step);
                    } else if (b_FD2C_6) {
                        step = tab_curve_near_u16(c_6C76C, (uint8)(eng_rpm_accel + 0x80));
                        iga_ramp_filt = add_u16_sat(iga_ramp_filt, step);
                        acc = x_u8_E2B3;
                        if (acc >= v_401D3) {
                            acc = v_401D3;
                            b_FD2C_6 = 0;
                        }
                        iga_trim_blend = 0x8000 - sub_u16_sat(0x8000 - iga_trim_blend,
                            muldiv_u16_sat(step, 0x80 - HI_BYTE(iga_trim_blend), sub_s16_sat_pos(v_401D3, acc - 0x3F)));
                    } else {
                        acc = v_401D3;
                        iga_ramp_filt = (uint16)v_401D3 << 8;
                        if (!b_FD98_10)
                            iga_trim_blend = 0x8000;
                    }
                    if (b_FD2C_3 && HI_BYTE(iga_ramp_lim) <= v_401D3 && iga_ramp_decay_tmr == 0)
                        b_FD30_2 = 1;
                } else {
                    lim = v_4049C + CTR(v_4049D) + CTR(x_E383);
                    if (lim >= 0x8000)
                        iga_trim_blend = 0;
                    else if (lim > 0x80) {
                        iga_trim_blend = 0x8000;
                    } else {
                        HI_BYTE(iga_trim_blend) = lim;
                        LO_BYTE(iga_trim_blend) = 0;
                    }
                }
            } else {
                if ((iga_ramp_filt = sub_u16_sat(iga_ramp_filt, x_E2AE << v_40425)) <= x_E2B0) {
                    iga_ramp_filt = x_E2B0;
#if SW_VERSION == 430037
                    if (!b_FD2E_13)
#endif
                    b_FD30_3 = 1;
                    b_FD30_2 = b_FD2C_3;
                }
                acc = x_u8_E2B3;
                iga_trim_blend = 0x8000 - sub_u16_sat(0x8000 - iga_trim_blend, x_E2AC);
            }
        } else {
            lim = v_4049C + CTR(v_4049D) + CTR(x_E383);
            if (lim >= 0x8000)
                lim = 0;
            else if (lim > 0x80)
                lim = 0x80;
            if (ign_ramp_hold_flag || b_FD30_0) {
                if (HI_BYTE(iga_ramp_lim) >= v_401CC) {
                    x_vol_E2A9 = add_u8_sat((uint8)lim, (uint8)(HI_BYTE(iga_ramp_lim) - v_401CC));
                    if (HI_BYTE(iga_trim_blend) > 0x80)
                        HI_BYTE(iga_trim_blend) = 0x80;
                    LO_BYTE(iga_trim_blend) = 0;
                }
            } else if (b_FD32_11 || b_FD30_1) {
                iga_trim_blend = sub_u16_sat(iga_trim_blend, v_40842);
                if (HI_BYTE(iga_trim_blend) <= lim) {
                    b_FD32_11 = 0;
                    b_FD30_1 = 0;
                    HI_BYTE(iga_trim_blend) = lim;
                    LO_BYTE(iga_trim_blend) = 0;
                }
            } else {
                HI_BYTE(iga_trim_blend) = lim;
                LO_BYTE(iga_trim_blend) = 0;
            }
        }

#if SW_VERSION == 430069
        if (!opst_idle) {
            if (b_FD2E_12) {
                rate = HI_BYTE(iga_trim_blend) + CTR(v_4083F) + CTR(v_40849);
                if (HI_BYTE(x_E2AA) < rate) {
                    x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (rate << 8) - x_E2AA, absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                    if (HI_BYTE(x_E2AA) >= rate) {
                        HI_BYTE(x_E2AA) = rate;
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                } else {
                    x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (uint16)x_E2AA - (rate << 8), absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                    if (HI_BYTE(x_E2AA) <= rate) {
                        HI_BYTE(x_E2AA) = rate;
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                }
            } else {
                { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(v_4083F) + CTR(v_40849); HI_BYTE(x_E2AA) = w; }
                LO_BYTE(x_E2AA) = 0;
            }
        } else if (b_FD2E_12) {
            if (HI_BYTE(x_E2AA) < v_401C6) {
                x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    ((uint16)v_401C6 << 8) - x_E2AA, absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                if (HI_BYTE(x_E2AA) >= v_401C6) {
                    HI_BYTE(x_E2AA) = v_401C6;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            } else {
                x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    (uint16)x_E2AA - ((uint16)v_401C6 << 8), absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                if (HI_BYTE(x_E2AA) <= v_401C6) {
                    HI_BYTE(x_E2AA) = v_401C6;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            }
#else
        if (!opst_idle) {
            if (b_FD2E_12) {
                
                if (x_u8_E2AB < (HI_BYTE(iga_trim_blend) + CTR(v_40849))) {
                    x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        ((uint16)(HI_BYTE(iga_trim_blend) + CTR(v_40849)) << 8) - x_E2AA, absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                    if (x_u8_E2AB >= (HI_BYTE(iga_trim_blend) + CTR(v_40849))) {
                        { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(v_40849); x_u8_E2AB = w; }
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                } else {
                    x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (uint16)x_E2AA - ((uint16)(HI_BYTE(iga_trim_blend) + CTR(v_40849)) << 8), absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                    if (x_u8_E2AB <= (HI_BYTE(iga_trim_blend) + CTR(v_40849))) {
                        { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(v_40849); x_u8_E2AB = w; }
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                }
            } else {
                { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(v_40849); x_u8_E2AB = w; }
                LO_BYTE(x_E2AA) = 0;
            }
        } else if (b_FD2E_12) {
            if (x_u8_E2AB < v_401C6) {
                x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    ((uint16)v_401C6 << 8) - x_E2AA, absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                if (x_vol_E2AB >= v_401C6) {
                    x_u8_E2AB = v_401C6;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            } else {
                x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    (uint16)x_E2AA - ((uint16)v_401C6 << 8), absdiff_u16((uint16)v_401CC << 8, iga_ramp_lim)));
                if (x_vol_E2AB <= v_401C6) {
                    x_u8_E2AB = v_401C6;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            }
#endif
        } else {
            HI_BYTE(x_E2AA) = v_401C6;
            LO_BYTE(x_E2AA) = 0;
        }

        if (acc >= 0x8000)
            acc = 0;
        else if (acc > 0xFF)
            acc = 0xFF;
        v_401CC = acc;
    }

    acc = (uint16)v_401CC << 8;
    if (ign_tq_red_req_b) {
        step = tab_dcurve_b_u16_idx(c_6C75C, v_4007F);
        x_E2C8 = add_u16_sat(x_E2C8, step);
        if (acc < x_E2C8) {
            x_E2C8 = acc;
            b_FD32_7 = 0;
        }
    } else if (ign_tq_red_req_a) {
        step = tab_dcurve_b_u16_idx(c_6C764, v_4007F);
        x_E2C8 = sub_u16_sat(x_E2C8, step);
        if (acc > x_E2C8)
            x_E2C8 = acc;
    } else
        x_E2C8 = acc;

    if (opst_start || b_FD2C_4 || b_FD30_2 || b_FD30_6 || b_FD36_8
        || (isa_pwm_ctrl_active && !ign_ramp_hold_flag)
#if SW_VERSION == 430037
        || b_FD16_13
#else
        || !b_FD16_13
#endif
        || b_FD0A_1 || b_FD2C_6
        || (tq_limit_mode == 2 && opst_part_load)) {
        lim = acc;
        ign_tq_red_req_b = 0;
        ign_tq_red_req_a = 0;
        ign_ramp_hold_flag = 0;
        ign_ramp_en_flag = 0;
        iga_ramp_lim_active = 0;
    } else if ((uint8)iga_ramp_lim_active == 1 && iga_ramp_lim <= x_E2C8) {
        v_406EA = sub_u16_sat(v_406EA, cyl_period_ticks[cyl_idx_cur] >> 3);
        lim = add_u16_sat(iga_ramp_lim, mulfrac_u16(sub_u16_sat(acc, iga_ramp_lim),
            div_frac_u16_sat(cyl_period_ticks[cyl_idx_cur] >> 3, v_406EA)));
        if (lim > x_E2C8)
            lim = x_E2C8;
        if (v_406EA == 0 || (lim >> 8) >= (acc >> 8)) {
            lim = acc;
            iga_ramp_lim_active = 0;
        }
    } else if (ign_tq_red_req_b) {
        if (iga_ramp_lim < x_E2C8)
            lim = add_u16_sat(iga_ramp_lim, step);
        else
            lim = x_E2C8;
        if (lim >= acc) {
            lim = acc;
            ign_tq_red_req_b = 0;
            ign_tq_red_req_a = 0;
            ign_ramp_hold_flag = 0;
        }
        iga_ramp_lim_active = 0;
    } else if (ign_tq_red_req_a && acc <= iga_ramp_lim) {
        lim = sub_u16_sat(iga_ramp_lim, step);
        if (lim <= acc) {
            lim = acc;
            ign_tq_red_req_b = 0;
            ign_tq_red_req_a = 0;
            ign_ramp_hold_flag = 0;
        }
        iga_ramp_lim_active = 0;
    } else if ((v_40C1E & 0x3F) != 0 && acc <= iga_ramp_lim) {
        lim = acc;
    } else if (b_FD48_2 && ign_ramp_en_flag) {
        lim = (uint16)v_401C3 << 8;
        ign_tq_red_req_b = 0;
        ign_tq_red_req_a = 0;
        ign_ramp_hold_flag = 0;
        iga_ramp_lim_active = 0;
    } else if (ign_ramp_en_flag) {
        if (acc < iga_ramp_lim) {
            lim = sub_u16_sat(iga_ramp_lim, c_706AA);
            if (lim <= acc) {
                lim = acc;
                ign_ramp_en_flag = 0;
            }
        } else {
            lim = add_u16_sat(iga_ramp_lim, c_706AA);
            if (lim >= acc) {
                lim = acc;
                ign_ramp_en_flag = 0;
            }
        }
        iga_ramp_lim_active = 0;
    } else if (b_FD98_13) {
        lim = acc;
        iga_ramp_lim_active = 0;
    } else if (ign_ramp_hold_flag) {
        if (opst_part_load) {
            v_40842 = tab_curve_near_u16(c_6C754, v_4007F);
            lim = add_u16_sat(iga_ramp_lim, v_40842);
        } else {
            v_40842 = tab_curve_near_u16(c_6C76C, (uint8)(eng_rpm_accel + 0x80));
            lim = add_u16_sat(iga_ramp_lim, v_40842);
        }
        if (lim > acc || (isa_pwm_ctrl_active && (v_4047F == 0 || flag_clutch_pressed || (cfg_trans_auto && !flag_at_in_gear)))
#if SW_VERSION != 430037
            || !b_FD42_15
#endif
            ) {
            lim = acc;
            ign_tq_red_req_b = 0;
            ign_tq_red_req_a = 0;
            ign_ramp_hold_flag = 0;
            b_FD32_11 = 1;
        }
        iga_ramp_lim_active = 0;
    } else {
        if (x_E33B >= fc_70B9F)
            rate = c_706AE;
        else if (x_E0E4 >= c_706C4)
            rate = c_706AC;
        else
            rate = c_706AA;
        if (acc > iga_ramp_lim) {
            lim = add_u16_sat(iga_ramp_lim, rate);
            if (lim > acc) {
                lim = acc;
                if (b_FD30_0) {
                    b_FD30_0 = 0;
                    b_FD30_1 = 1;
                    v_40842 = rate;
                }
            }
        } else {
            lim = sub_u16_sat(iga_ramp_lim, rate);
            if (lim < acc) {
                lim = acc;
                if (b_FD30_0) {
                    b_FD30_0 = 0;
                    b_FD30_1 = 1;
                    v_40842 = rate;
                }
            }
        }
    }

    if (!ign_ramp_en_flag) {
        if (b_FD98_13 && b_FD42_15 && tq_limit_mode != 2) {
            step = (uint16)add_u8_s16_sat(v_401D3, (sint8)(tab_dmap_bb_u8((uint16)c_6C78C, v_4007F, v_40433) - 0x80)) << 8;
            ign_ramp_hold_flag = 1;
            if (step < lim)
                lim = step;
        } else if (b_FD98_7 || b_FD98_11)
            b_FD30_0 = 1;
        if (b_FD18_15 && tq_limit_mode == 0) {
            step = (uint16)add_u8_s16_sat(v_401D3, (sint16)v_s8_400DC) << 8;
            if (step < lim)
                lim = step;
        }
    }
    iga_ramp_lim = lim;
    v_401C1 = sub_u8_sat(HI_BYTE(iga_ramp_lim), (uint8)(0x80 - v_4021F));
    if ((opst_overrun || opst_puc) && !b_FD2A_15) {
        iga_ramp_decay_tmr = sub_u16_sat(iga_ramp_decay_tmr, cyl_period_ticks[cyl_idx_cur] >> 5);
        if (iga_ramp_decay_tmr == 0)
            b_FD30_6 = 0;
    }
    if (flt_crank_sensor && v_40926 < 0x8000) {
        x_vol_E2B4 = sub_u16_sat(iga_ramp_lim, 0x8000 - v_vol_40926);
        v_vol_40926 = v_vol_40926 + c_706A6;
        if (v_vol_40926 > 0x8000)
            v_vol_40926 = 0x8000;
    } else
        x_E2B4 = iga_ramp_lim;
    ign_angle_main_calc();
}

void iga_base(void) /* 430069: 0x2D4A6; name inferred */
{
    tab_axis_x_u8(ldp_n__iga_maf_n_is, n_32);
    tab_axis_y_u8(ldp_maf_iga__iga_maf_n_is, maf_iga);
    v_401D1 = scale_centered_u8(tab_map_u8(ip_iga_maf_n_is__n__maf), fac_tia_tco_is);
    tab_axis_x_u8(ldp_n_32__iga_maf_n_toil_is, n_32);
    tab_axis_y_u8(ldp_maf__iga_maf_n_toil_is, maf_iga);
    v_401D2 = scale_centered_u8(tab_map_u8(ip_iga_maf_n_toil_is__n__maf), fac_toil_facron);
    tab_axis_x_u8(ldpm_n_32_12, n_32);
    tab_axis_y_u8(ldpm_maf_14, maf_hi8);
    v_401C7 = scale_centered_u8(tab_map_u8(ip_iga_maf_n_knk_diag__n__maf), fac_knk_diag);
}

void iga_puc_limit(void) /* 430069: 0x2D63C; name inferred */
{
    if (b_FD2C_0) {
        if (v_401C4 <= c_t_max_cs) {
            v_401C4++;
            if (flag_clutch_pressed && !b_FD32_6) {
                b_FD2C_1 = 1;
                ign_ramp_init_flag = 0;
                tab_axis_x_u8_idx(ldp_n_32__deacc_n, n_32);
                b_FD2E_13 = nzb(tab_curve_u8_idx(id_deacc_n__n));
                tab_axis_x_u16(ldpm_n_10, n_engine);
                x_E2B0 = v_401C0 + (tab_curve_u8(ip_iga_max_puc__n) - OFS8_ZERO);
                NEG0_SHL8(x_E2B0);
                if (flag_ac_clutch_on)
                    x_E2AE = tab_curve_u8(ip_iga_lgrd_max_puc_accin__n) << 8;
                else
                    x_E2AE = tab_curve_u8(ip_iga_lgrd_max_puc__n) << 8;
                x_E2AC = muldiv_u16_sat(x_E2AE, OFS16_ZERO - iga_trim_blend, OFS16_ZERO - x_E2B0);
                if (!b_FD2E_13) {
                    tab_axis_x_u16(ldpm_n_10, n_engine);
                    iga_ramp_filt = (iga_ramp_filt >> 8) + (tab_curve_u8(ip_iga_min_puc__n) - OFS8_ZERO);
                    NEG0_SHL8(iga_ramp_filt);
                }
            }
        } else {
            b_FD2C_0 = 0;
            b_FD2C_1 = 0;
            b_FD2C_4 = 0;
            b_FD30_3 = 0;
            b_FD2E_11 = 0;
            b_FD2E_13 = 0;
            x_E2B0 = 0;
            x_E2AE = 0;
            x_E2AC = 0;
        }
    } else if (flag_clutch_pressed) {
        if (v_401C4 <= c_t_max_cs) {
            v_401C4++;
            b_FD2E_11 = 1;
        } else
            b_FD2E_11 = 0;
    } else {
        v_401C4 = 0;
        b_FD2E_11 = 0;
    }
    b_FD32_6 = flag_clutch_pressed;
}

/* ign_deacc_puc_dispatch (037 f37_31AEE, same task-table slot): once b_FD2A_15 and ign_ramp_init_flag are both set, clear b_FD2A_15 and run
   iga_puc_deacc; ign_ramp_init_flag is always cleared.  430037 only clears ign_ramp_init_flag */
void iga_puc_deacc(void);
/* Dispatch decel/PUC ignition intervention when b_FD2A_15 and ign_ramp_init_flag hold. */
void ign_deacc_puc_dispatch(void) /* 430069: 0x2D7A8 */
{
#if SW_VERSION == 430069   /* 430037: no b_FD2A_15 request here */
    if (b_FD2A_15 && ign_ramp_init_flag) {
        b_FD2A_15 = 0;
        iga_puc_deacc();
    }
#endif
    ign_ramp_init_flag = 0;
}

void iga_puc_deacc(void) /* 430069: 0x2D7BA; name inferred */
{
    uint16 t;
    if (vs == 0)
        iga_ramp_decay_tmr = c_t_puc_deacc_vs;
    else {
        tab_axis_x_u8_idx(ldp_tco__t_tco_puc_deacc, tco);
        iga_ramp_decay_tmr = tab_curve_u16_idx(id_t_tco_puc_deacc__tco) - OFS16_ZERO;
        if (vanos_in_timer_done || vanos_ex_timer_done || flag_iga_overrun_act) {
            tab_axis_x_u8(ldp_iga_cat__t_ch_puc_deacc, iga_cat);
            iga_ramp_decay_tmr = add_s16_sat(iga_ramp_decay_tmr, tab_curve_u16(ip_t_ch_puc_deacc__iga_cat) - OFS16_ZERO);
        }
        switch (gear) {
        case 2:
            t = tab_dmap_ww_u16(c_6C860, n_engine, load_airmass_filt);
            break;
        case 3:
            t = tab_dmap_ww_u16(c_6C86C, n_engine, load_airmass_filt);
            break;
        case 4:
            t = tab_dmap_ww_u16(c_6C878, n_engine, load_airmass_filt);
            break;
        case 5:
            t = tab_dmap_ww_u16(c_6C884, n_engine, load_airmass_filt);
            break;
        default:
            t = tab_dmap_ww_u16(c_6C854, n_engine, load_airmass_filt);
        }
        iga_ramp_decay_tmr = add_u16_s16_sat(t, iga_ramp_decay_tmr);
    }
    if (b_FD2E_0 && c_t_iga_lgrd_puc_msr < iga_ramp_decay_tmr)
        iga_ramp_decay_tmr = c_t_iga_lgrd_puc_msr;
    if (b_FD2C_1 && !b_FD2E_13) {
        tab_axis_x_u16(ldpm_n_10, n_engine);
        iga_ramp_filt = v_401C0 + (tab_curve_u8(ip_iga_min_puc__n) - OFS8_ZERO);
    } else
        iga_ramp_filt = v_401C0;
    NEG0_SHL8(iga_ramp_filt);
    b_FD30_6 = 1;
}

/* ign_coil_v_check: immobilizer: start-up timeout, set the release bits and collect the fault bytes */
#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ign_coil_v_check(void) /* 430069: 0x2DB9E; name inferred */
{
    if (v_401DB < 10) {
        v_401DB++;
        if ((ADC_VALUE(x_E54A)) >= c_v_var_ign_coil_pc) {
            v_401DC++;
            if (v_401DC >= 7) {
                b_FD32_3 = 1;
                v_401D8 = 2;
                fcut_all_req_ign = 0;
                fcut_cyl1_active = or3(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_km);
                fcut_cyl2_active = or3(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_km);
                fcut_cyl3_active = or3(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_km);
                fcut_cyl4_active = or3(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_km);
                fcut_cyl5_active = or3(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_km);
                fcut_cyl6_active = or3(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_km);
                fcut_req_ign_coil = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
                cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
                cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
            } else
                x_E40E = 1;
        } else
            x_E40E = 1;
    } else {
        v_401D8 = 1;
        fcut_all_req_ign = 0;
        fcut_cyl1_active = or3(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_km);
        fcut_cyl2_active = or3(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_km);
        fcut_cyl3_active = or3(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_km);
        fcut_cyl4_active = or3(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_km);
        fcut_cyl5_active = or3(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_km);
        fcut_cyl6_active = or3(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_km);
        fcut_req_ign_coil = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
    }
}
#endif

void knk_ron_ad(void) /* 430069: 0x35B78; name inferred */
{
    uint16 i;
    v_40C1C = 0x8000;
    tab_axis_x_u8(ldpm_n_32_12, n_32);
    x_E306 = (uint16)tab_curve_u8(ip_nl_sp__n) << 8;
    v_403B8 = n_32;
    v_403B7 = maf_hi8;
    v_403D0 = c_cycnr_ad_adc_knk;
    v_403D1 = c_cycnr_ad_rtd_knk;
    v_4021F = knk_ron_adapt_idx = 0x80;
    v_403D5 = 6;
    tab_axis_x_u8_idx(ldpm_n_32_8, v_403B8);
    tab_axis_y_u8_idx(ldpm_maf_5, v_403B7);
    for (i = 0; i < 6; i++) {
        x_u16_arr_E2F8[i] = x_E306;
        v_u8_arr_403A2[i] = 0x80;
        v_403C3[i] = 0;
        v_403B9[i] = 0;
        i_FC45[i] = tab_map_u8_idx(c_6CAB4[i]);
        i_FC3F[i] = tab_map_u8_idx(c_6CACC[i]);
    }
    if (tco < c_tco_fac_ron_min)
        fac_ron_ad = mul_u16_shr8_sat_b(fac_ron_ad, (uint16)c_fac_ron_ad_cold << 1);
    else if (tco > c_tco_fac_ron_max)
        fac_ron_ad = mul_u16_shr8_sat_b(fac_ron_ad, (uint16)c_fac_ron_ad_hot << 1);
}


/* Declarations for ign_angle_main_calc (430069: 0x35C84-0x369D9; 430037: f37_38D2E 0x38D2E-0x399C9) */
extern uint8 v_4007F, v_40433, v_401C5;
extern uint8 v_403C0, v_403C1, v_403C2, v_403D6, v_4021C, v_403BF, v_403A1, v_403C9;
extern uint8 v_403D7, v_403D8, v_403D2, v_40974, v_40AE2;
extern sint8 v_s8_400E1, v_s8_400E2, v_s8_400E3, v_s8_400E4, v_s8_400E5, v_s8_400E6;
extern uint8 x_E305;
extern uint8 v_40020, v_40021, v_40022, v_4021D, v_4021E;
extern uint8 v_403B5, v_40431, v_40438;
extern uint8 v_u8_arr_403A2[6], i_u8_arr_FBAB[6];
extern uint8 v_403CA[6], v_40221[384], i_arr_FC39[6];
extern uint8 i_FB6C, x_E2B5, i_FBAB, i_FBAC, i_FBAD, i_FBAE, i_FBAF, i_FBB0;
extern volatile uint8 x_E33B, x_E2A9;
extern uint16 x_E304, x_u16_arr_E2F8[6];
extern const uint32 c_6CAE4[6];
extern const uint16 c_707C8, c_707CA, c_707CC, c_707CE, c_706AE;
extern const uint16 c_6CA9C[6], c_6CAA8[6], c_6CA84[6], c_6CA90[6], c_6CA78[6];
extern const uint8 c_6CA72[6], c_6CAFC[];
extern const uint8 c_70BEB, c_70BC9, c_70BD3, c_70B46, c_70C15, c_70B9D, c_70B9C, c_70B8D;
extern const uint8 c_70B9E, c_70B01, c_70B98, c_70CD7, c_70BA5, c_70B9A, c_70B99, c_70B41;
extern bit b_FD9E_2, b_FDB8_12, b_FDB8_13;
extern bit b_FD7C_2, b_FD9E_13, b_FD44_10;
extern bit b_FD9E_8, b_FD3A_15;
extern bit b_FD9E_10, b_FD9E_11;
extern bit b_FD16_8, b_FD3A_11, b_FD3A_12;
#if SW_VERSION == 430037
extern uint8 tab_curve_u8_idx_v37(uint32 p);
#endif
extern uint16 mul_u16_shr10_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);

/* ign_angle_main_calc: 430069 0x35C84-0x369D9; 430037 f37_38D2E 0x38D2E-0x399C9 */
void ign_angle_main_calc(void) /* 430069: 0x35C84 */
{
    uint16 t, c, v, d;

    if (!b_FD48_0) {
        if (v_4007F > v_403B8) {
            d = v_4007F;
            d -= v_403B8;
        }
        else
            d = v_403B8 - v_4007F;
        if ((uint8)d >= c_70BEB)
            v_403B8 = v_4007F;
        if (x_E33B > v_403B7) {
            d = x_E33B;
            d -= v_403B7;
        }
        else
            d = v_403B7 - (uint16)x_E33B;
        if ((uint8)d >= c_70BC9)
            v_403B7 = x_E33B;
        tab_axis_x_u8(VSEL(0x001D0477, 0x001D0438), v_4007F);
        tab_axis_y_u8(VSEL(0x001D069F, 0x001D0635), v_40433);
        if (knk_ad_ee_loaded)
            d = tab_map_u8(VSEL(0x001D3AC0, 0x001D3A35));
        else
            d = tab_map_u8(VSEL(0x001D3AA0, 0x001D3A15));
        if (opst_idle && c_70BD3 > d)
            d = c_70BD3;
        if ((uint8)d <= v_403B7 && !opst_start && !opst_stop) {
            b_FD9E_2 = 1;
            if (!b_FDB8_12 && !b_FDB8_13 && (!b_FD7C_1 || c_70B46 == 2) && !b_FD7C_2 && !b_FDBA_0 && !b_FDAC_10)
                b_FD9E_13 = 0;
            else
                b_FD9E_13 = 1;
            tab_axis_x_u8_idx(0x001D0076, v_403B8);
            v_403C0 = tab_curve_u8_idx(VSEL(0x001E11F9, 0x001E0FF3));
            v_403C1 = tab_curve_u8_idx(VSEL(0x001E11FF, 0x001E0FF9));
            tab_axis_x_u8(VSEL(0x001D0477, 0x001D0438), v_4007F);
            tab_axis_y_u8(VSEL(0x001D04DA, 0x001D0496), x_E33B);
            if (knk_ad_ee_loaded)
                d = tab_map_u8(VSEL(0x001D2E81, 0x001D2E90)) + ((uint16)v_401C7 - 0x80);
            else
                d = tab_map_u8(VSEL(0x001D2E41, 0x001D2E50)) + ((uint16)v_401C7 - 0x80);
            if (d >= 0x8000)
                v_403C2 = 0;
            else if (d > 0xFF)
                v_403C2 = 0xFF;
            else
                v_403C2 = d;
            d = -sub_u8_sat(v_401C5, v_403C2);
            d += 0x80;
            d += 0x80 - (uint16)x_E2A9;
            if (d > 0x80)
                v_403D6 = 0x80;
            else
                v_403D6 = d;
        } else {
            b_FD9E_2 = 0;
            b_FD9E_13 = 0;
        }
    }
    c = v_40086;
    if (b_FD44_10 || b_FD42_9) {
        tab_axis_x_u8_idx(0x001D0071, v_4007F);
        v_4021C = tab_curve_u8_idx(VSEL(0x001D196C, 0x001D1720));
    }
    tab_axis_x_u8(0x001D000B, v_4007F);
    tab_axis_y_u8(VSEL(0x001D0094, 0x001D008D), x_E33B);
    t = tab_map_u8(c_6CAE4[c]);
    tab_axis_x_u8_idx(0x001D000B, v_403B8);
    tab_axis_y_u8_idx(VSEL(0x001D0094, 0x001D008D), v_403B7);
    v_403BF = (i_FB6B << 2) + i_FB6C;
    if (i_FB6B < v_403A1)
        v_403C9 = i_FB6B << 2;
    else
        v_403C9 = 0;
    i_FC45[v_40085] = tab_map_u8_idx(c_6CAB4[v_40085]);
    i_FC3F[v_40085] = tab_map_u8_idx(c_6CACC[v_40085]);
    if (v_403D7 != 0) {
        v_403D7--;
        d = c_707CA;
    } else {
        if (eng_rpm_accel < 0)
            d = -eng_rpm_accel;
        else
            d = eng_rpm_accel;
        if ((uint8)d >= tab_curve_u8_idx(VSEL(0x001D1CEC, 0x001D1C20))) {
            b_FD9E_8 = 1;
            v_403D7 = tab_curve_u8_idx(VSEL(0x001D18DA, 0x001D168E));
            d = c_707CA;
        } else {
            b_FD9E_8 = 0;
            d = c_707C8;
        }
    }
    if (v_4021C != 0) {
        b_FD3A_15 = 1;
        v_4021C--;
        d = c_707CA;
    } else
        b_FD3A_15 = 0;
    d = lerp_u16(x_u16_arr_E2F8[c], (uint16)i_arr_FC39[c] << 8, d);
    if (d > c_707CC)
        d = c_707CC;
    if (d < c_707CE) {
        d = c_707CE;
        if (v_4007F > c_70C15 && b_FD9E_2 && !b_FD7C_2 && !b_FD7C_1)
            v_403D8 |= c_6CA9C[c];
        else
            v_403D8 &= c_6CAA8[c];
    } else
        v_403D8 &= c_6CAA8[c];
    x_u16_arr_E2F8[c] = d;
    if (knk_ad_ee_loaded)
        v_403D2 = c_70B9D;
    else
        v_403D2 = c_70B9C;
    if (b_FD9E_2) {
        if (!b_FD9E_13) {
            #if SW_VERSION == 430037
            d = add_u16_s16_sat(d, (sint16)(sint8)tab_curve_u8_idx_v37(0x001E0FE3) << 8);
#else
            d = add_u16_s16_sat(d, (sint16)(sint8)tab_curve_u8_idx(0x001E11E9) << 8);
#endif
            if (b_FD3A_15)
                d = mul_u16_shr10_sat(d, (uint16)c_70B8D * t) >> 8;
            else
                d = mul_u16_shr13_sat(d, t << 8) >> 8;
            if (v_403D5 == 0)
                v = v_u8_arr_403A2[c];
            else {
                v = v_40221[v_403BF + c * 64];
                v_403B9[c] = v_403BF;
                v_403CA[c] = v_403C9;
                v_403D5--;
            }
            if (i_arr_FC39[c] >= d) {
                v_40C1E |= c_6CA84[c];
                v_40C1E |= c_6CA72[c];
                if (i_arr_FC39[c] > mul_u16_q15_sat(d, (uint16)v_40438 << 8))
                    v = add_u16_s16_sat(v, v_403C1);
                else
                    v = add_u16_s16_sat(v, v_403C0);
            } else {
                v_40C1E &= c_6CA90[c];
                if (!b_FD30_4 && !b_FD0A_1) {
                    d = v_403C3[c] + tab_curve_u16_idx(VSEL(0x001E120A, 0x001E1004));
                    v_403C3[c] = d;
                    v += d >> 8;
                    if (v > 0x80) {
                        v = 0x80;
                        v_40C1E &= c_6CA78[c];
                    }
                }
            }
            if ((uint8)v < v_403D6)
                v = v_403D6;
            if ((uint8)v > knk_ron_adapt_idx) {
                if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_70B9E)
                    v = knk_ron_adapt_idx + c_70B9E;
            } else if ((uint8)(knk_ron_adapt_idx - (uint8)v) > c_70B9E)
                v = knk_ron_adapt_idx - c_70B9E;
            if (b_FDB8_12 || b_FDB8_13 || opst_idle || opst_start || b_FD3A_15 || b_FD9E_8 ||
                flt_tps_plaus || flt_maf_sensor || flt_tco_plaus || flt_tia_plaus || b_FD0A_1 ||
                flt_vanos_any || flt_crank_sensor || flt_crank_cam_sync || flt_misfire_cyl1 || flt_misfire_cyl2 || flt_misfire_cyl3 ||
                flt_misfire_cyl4 || flt_misfire_cyl5 || flt_misfire_cyl6 || b_FDB6_14 || b_FDB6_15 || b_FDB8_0 ||
                b_FDB8_1 || b_FDB8_2 || b_FDB8_3 || b_FD2A_4 ||
                (vanos_in_timer_done && !b_FD42_13) || vanos_ex_timer_done || flag_iga_overrun_act || c_70B46 == 0 ||
                flt_o2_heat_up_b1 || b_FDB4_5 || flt_o2_heat_up_b2 || b_FDB4_7 || vanos_bank_a_state == 3 ||
                v_40974 > c_70B01 || v_40AE2 > c_70B01 || b_FD18_15 || iga_ramp_lim_active) {
                b_FD9E_10 = 0;
                b_FD9E_11 = 0;
            } else {
                if (tab_curve_u8_idx(VSEL(0x001D1CA2, 0x001D1BD6)) > x_E33B)
                    b_FD9E_10 = 0;
                else {
                    b_FD9E_10 = 1;
                    if (v_403CA[c] == 0) {
                        if ((uint8)v < v_403D2)
                            v_40221[v_403B9[c] + (c << 6)] = v_403D2;
                        else
                            v_40221[v_403B9[c] + (c << 6)] = v;
                    } else {
                        for (d = 0; d <= v_403CA[c]; d += 4) {
                            if ((uint8)v < v_403D2)
                                v_40221[(v_403B9[c] - d) + (c << 6)] = v_403D2;
                            else
                                v_40221[(v_403B9[c] - d) + (c << 6)] = v;
                        }
                    }
                }
                if (tab_curve_u8_idx(VSEL(0x001D1CB2, 0x001D1BE6)) > x_E33B || v_40433 <= c_70CD7)
                    b_FD9E_11 = 0;
                else
                    b_FD9E_11 = 1;
            }
            if (v_403B9[c] != v_403BF) {
                d = v_40221[v_403BF + c * 64];
                if (absdiff_u16(d, v) > c_70B98) {
                    if (d > v)
                        v += c_70B98;
                    else
                        v -= c_70B98;
                    if ((uint8)v < v_403D6)
                        v = v_403D6;
                    if ((uint8)v > knk_ron_adapt_idx) {
                        if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_70B9E)
                            v = knk_ron_adapt_idx + c_70B9E;
                    } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_70B9E)
                        v = knk_ron_adapt_idx - c_70B9E;
                    if (b_FD9E_10) {
                        if (v_403C9 == 0) {
                            if ((uint8)v < v_403D2)
                                v_40221[v_403BF + c * 64] = v_403D2;
                            else
                                v_40221[v_403BF + c * 64] = v;
                        } else {
                            for (d = 0; d <= v_403C9; d += 4) {
                                if ((uint8)v < v_403D2)
                                    v_40221[(v_403BF - d) + (c << 6)] = v_403D2;
                                else
                                    v_40221[(v_403BF - d) + (c << 6)] = v;
                            }
                        }
                    }
                } else {
                    v = d;
                    if ((uint8)d < v_403D6)
                        v = v_403D6;
                    if ((uint8)v > knk_ron_adapt_idx) {
                        if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_70B9E)
                            v = knk_ron_adapt_idx + c_70B9E;
                    } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_70B9E)
                        v = knk_ron_adapt_idx - c_70B9E;
                }
                v_403B9[c] = v_403BF;
                v_403CA[c] = v_403C9;
            }
        } else {
            if ((uint8)(v = add_u16_s16_sat(v_u8_arr_403A2[c], v_403C0)) < v_403D6)
                v = v_403D6;
            if ((uint16)(uint8)v > (uint16)knk_ron_adapt_idx) {
                if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_70B9E)
                    v = knk_ron_adapt_idx + c_70B9E;
            } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_70B9E)
                v = knk_ron_adapt_idx - c_70B9E;
            b_FD9E_10 = 0;
            v_40C1E |= c_6CA72[c];
        }
        v_u8_arr_403A2[c] = v;
    } else {
        d = v_u8_arr_403A2[c];
        v = v_403C3[c] + c_706AE;
        v_403C3[c] = v;
        d += v >> 8;
        if (d > 0x80) {
            d = 0x80;
            v_40C1E &= c_6CA78[c];
            v_403C3[c] = 0;
        }
        if ((uint8)d > v_4021F) {
            if ((sint16)((uint8)d - v_4021F) > (sint16)c_70B9E)
                d = v_4021F + c_70B9E;
        } else if ((sint16)(v_4021F - (uint8)d) > (sint16)c_70B9E)
            d = v_4021F - c_70B9E;
        if (d > 0x80)
            d = 0x80;
        b_FD9E_10 = 0;
        b_FD9E_11 = 0;
        v_40C1E &= c_6CA90[c];
        v_u8_arr_403A2[c] = d;
    }

    if (!opst_overrun && !opst_puc) {
        i_FBAB = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[0] - 0x80), v_s8_400E1));
        i_FBAC = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[1] - 0x80), v_s8_400E2));
        i_FBAD = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[2] - 0x80), v_s8_400E3));
        i_FBAE = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[3] - 0x80), v_s8_400E4));
        i_FBAF = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[4] - 0x80), v_s8_400E5));
        i_FBB0 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(v_u8_arr_403A2[5] - 0x80), v_s8_400E6));
    } else {
        i_FBAB = ~add_u8_s16_sat(x_E2B5, v_s8_400E1);
        i_FBAC = ~add_u8_s16_sat(x_E2B5, v_s8_400E2);
        i_FBAD = ~add_u8_s16_sat(x_E2B5, v_s8_400E3);
        i_FBAE = ~add_u8_s16_sat(x_E2B5, v_s8_400E4);
        i_FBAF = ~add_u8_s16_sat(x_E2B5, v_s8_400E5);
        i_FBB0 = ~add_u8_s16_sat(x_E2B5, v_s8_400E6);
    }
    if (b_FD16_8) {
        d = (uint8)~v_40020;
        if (d > i_FBAB)
            i_FBAB = d;
        if (d > i_FBAC)
            i_FBAC = d;
        if (d > i_FBAD)
            i_FBAD = d;
        if (d > i_FBAE) {
            i_FBAE = d;
            if (d > i_FBAF) {
                i_FBAF = d;
                if (d > i_FBB0)
                    i_FBB0 = d;
            }
        }
    }
#if SW_VERSION != 430037
    if ((b_FD14_15 || b_FDC0_0 || b_FDC0_1) && (opst_idle || opst_overrun || opst_puc)) {
        d = (uint8)~c_70BA5;
        i_FBAB = d;
        i_FBAC = d;
        i_FBAD = d;
        i_FBAE = d;
        i_FBAF = d;
        i_FBB0 = d;
    }
#endif
    v_403D3 = ((uint8)~i_FBAB + (uint8)~i_FBAF + (uint8)~i_FBAD) / 3;
    if (v_40020 < v_40021 && v_403D3 < v_40021)
        v_4021D = sub_u8_sat(v_40022, v_40021);
    else
        v_4021D = sub_u8_sat(v_40022, v_403D3);
    v_403D4 = ((uint8)~i_FBAE + (uint8)~i_FBAC + (uint8)~i_FBB0) / 3;
    if (v_40020 < v_40021 && v_403D4 < v_40021)
        v_4021E = sub_u8_sat(v_40022, v_40021);
    else
        v_4021E = sub_u8_sat(v_40022, v_403D4);
    v_401C0 = ((uint16)v_403D3 + v_403D4) >> 1;
#if SW_VERSION != 430037
    if (flt_crank_sensor) {
        v = v_4021D + ((uint16)tab_dcurve_b_u8((uint16)c_6CAFC, v_4007F) - 0x80);
        if (v >= 0x8000)
            v_4021D = 0;
        else if (v > 0xFF)
            v_4021D = 0xFF;
        else
            v_4021D = v;
        v = v_4021E + ((uint16)tab_dcurve_b_u8((uint16)c_6CAFC, v_4007F) - 0x80);
        if (v >= 0x8000)
            v_4021E = 0;
        else if (v > 0xFF)
            v_4021E = 0xFF;
        else
            v_4021E = v;
    }
#endif
    if (
#if SW_VERSION != 430037
        v_40189 == 0 &&
#endif
        sub_u8_sat(i_u8_arr_FBAB[cyl_idx_cur], v_403B5) > c_70B9A && v_40187 < c_70B99)
        v_40187 = c_70B99;
    v_403A8[cyl_idx_bank_ofs] = i_u8_arr_FBAB[cyl_idx_cur];
    v = 0;
    for (d = 0; d < 12; d++)
        v += v_403A8[d];
    v_403B4 = ~(v / 12);
    v_403B5 = i_u8_arr_FBAB[cyl_idx_cur];
    if (b_FD3A_11) {
        tab_axis_x_u8(VSEL(0x001D03EE, 0x001D03B4), v_4007F);
        x_E304 = add_u16_sat(x_E304, tab_curve_u16(VSEL(0x001E2270, 0x001E1F62)) / c_70B41);
    } else if (b_FD3A_12) {
        tab_axis_x_u8(VSEL(0x001D03EE, 0x001D03B4), v_4007F);
        x_E304 = sub_u16_sat(x_E304, tab_curve_u16(VSEL(0x001E2268, 0x001E1F5A)) / c_70B41);
    }
    if (x_E305 > v_40431) {
        x_E304 = 0xFFFF;
        b_FD3A_13 = 1;
    }
}

void iga_ch_mon(void) /* 430069: 0x5237E; name inferred */
{
    v_40013 = 0;
    v_40014 = 0xFF;
    if (v_40013 != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    v_404C2 = c_t_iga_ch_mon;
    v_404C4 = ~c_t_iga_ch_mon;
    if (v_404C2 != c_t_iga_ch_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
}

void iga_tco_ch(void) /* 430069: 0x5D82C; name inferred */
{
    if (b_FD52_13) {
        tab_axis_x_u8(ldpm_tco_6, tco);
        tab_axis_y_u16(ldpm_t_ast_1, t_ast);
        x_E388 = 0;
        iga_tco_ch_is = tab_map_u8(ip_iga_tco_ch_is__tco__t_ast);
        tab_axis_x_u8(ldpm_tco_19, tco);
        tab_axis_y_u16(ldpm_t_ast_2, t_ast);
        x_E386 = 0;
        if (cfg_trans_auto)
            iga_tco_ch_at = tab_map_u8(ip_iga_tco_ch_at__tco__t_ast);
        else
            iga_tco_ch_at = tab_map_u8(ip_iga_tco_ch_mt__tco__t_ast);
    }
}

void fac_iga_ch_2_calc(void) /* 430069: 0x5D97A; name inferred */
{
    if (b_FD52_10) {
        tab_axis_x_u8(ldpm_tco_6, tco);
        tab_axis_y_u16(ldpm_t_ast_1, t_ast);
        x_u8_E38C = 0;
        fac_iga_ch_2 = tab_map_u8(ip_fac_iga_ch_2__tco__t_ast);
    }
    tab_axis_x_u8(ldp_tco__n_sp_lgrd_ch_2, tco);
    n_sp_lgrd_ch_2 = tab_curve_u8(ip_n_sp_lgrd_ch_2__tco);
}

void iga_lgrd_ch(void) /* 430069: 0x5D9D4; name inferred */
{
    b_FD52_11 = 0;
    b_FD52_12 = 0;
    b_FD54_3 = 0;
    b_FD54_1 = 0;
    iga_lgrd_ramp_dir = 0;
    iga_lgrd_ramp_done = 0;
    x_E382 = 0x8000;
    x_E380 = c_iga_lgrd_ch;
    x_E3D8 = 0;
    x_E3DA = 0;
}

extern const uint8 c_6C69C[];
extern const uint16 c_6C6A8[6];
extern const uint8 c_6C690[], c_6C66C[], c_6C684[], tab_6C678[12];
extern uint16 f_51BFE(uint16 a, uint16 b), f_51184(uint16 a, uint16 b), add_u16_s16_sat(uint16 a, sint16 b), mul_u16_shr8_sat15(uint16 a, uint16 b);
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);
extern sint16 mulfrac_s16(sint16 a, sint16 b);
extern uint16 i_FDD4;
static inline bit nzw(uint16 x) { return x != 0; }
/* iga_ch3_delay_step: x_E3DA = c_708E6 - c_t_min_ch_3_act_pl (saturated) once, b_FD52_12/b_FD54_3. */
extern const uint16 c_708E6, c_t_min_ch_3_act_pl;
void iga_ch3_delay_step(void) /* 430069: 0x5DA44; name inferred */
{
	if (!b_FD52_12) {
		x_E3DA = sub_u16_sat(c_708E6, c_t_min_ch_3_act_pl);
		if (x_E3DA == 0)
			b_FD54_3 = 1;
		else
			b_FD52_12 = 1;
	} else {
		b_FD52_12 = 0;
		b_FD54_3 = 1;
	}
}

/* iga_corr_curve_update: ignition corrections v_4049C, v_4049D and x_E383 from curves and maps over n_32. */
extern const uint8 c_70B6B;
extern uint8 v_4049E, x_E383, x_E38B, x_E38F, x_u8_E382;
extern uint8 tab_dcurve_w_u8_idx(uint16 t, uint16 x);
void iga_corr_curve_update(void) /* 430069: 0x5DA6A; name inferred */
{
	uint8 t;

	if (vanos_in_timer_done) {
		if (opst_idle) {
			tab_axis_x_u8(TB_f5DA6A_1, n_32);
			v_4049C = scale_centered_u8(scale_centered_u8(tab_curve_u8(TB_f5DA6A_2),
				(uint16)tab_dcurve_w_u8_idx(VSEL(0x61B4, 0x5D08), km_ctr)), iga_tco_ch_is);
		} else {
			tab_axis_x_u8(TB_f5DA6A_3, n_32);
			tab_axis_y_u8(TB_f5DA6A_4, maf_hi8);
			if (flag_eol_mode_active)
				t = scale_centered_u8(tab_map_u8(TB_f5DA6A_5), (uint16)tab_dcurve_w_u8_idx(VSEL(0x61AC, 0x5D00), km_ctr));
			else
				t = tab_map_u8(TB_f5DA6A_6);
			v_4049C = scale_centered_u8(t, iga_tco_ch_at);
		}
		if (!b_FD52_13 && (v_4049C == 0x80 || b_FD42_13)) {
			vanos_in_timer_done = 0;
			v_4049C = 0x80;
		}
	}
	if (vanos_ex_timer_done) {
		t = scale_centered_u8(scale_centered_u8(scale_centered_u8(
			tab_dmap_bb_u8(VSEL(0x61C4, 0x5D18), n_32, x_E0FF),
			(uint16)tab_dcurve_w_u8_idx(VSEL(0x61BC, 0x5D10), km_ctr)), x_E38F), x_E38B);
		if (!opst_part_load || (t > v_4049D && v_4049E <= x_E0FF))
			v_4049D = t;
		if (v_4049D < 0x80)
			b_FD52_8 = 1;
		else
			b_FD52_8 = 0;
		if (!b_FD52_10 && v_4049D == 0x80)
			vanos_ex_timer_done = 0;
	}
	v_4049E = x_E0FF;
	if (flag_iga_overrun_act && !iga_lgrd_ramp_dir && !iga_lgrd_ramp_done) {
		tab_axis_x_u8(TB_f5DA6A_1, n_32);
		x_u8_E382 = 0;
		x_E383 = scale_centered_u8(tab_curve_u8(TB_f5DA6A_2), c_70B6B);
	}
}

/* iga_corr_ramp_step (037 0x4C1F8): ramps of the ignition-change corrections. With vanos_in_timer_done (and not
   b_FD52_13) both E386 words ramp down by c_706B8; with vanos_ex_timer_done x_E38E ramps down by c_706BA, or up
   by c_706B6 to x_E38C, and with b_FD52_6 x_E38A ramps down with its high byte held at
   c_fac_iga_ch_2_is; with flag_iga_overrun_act x_E382 ramps from the n_32 curve towards 0x8000. */
extern const uint16 c_706B6, c_706B8, c_706BA;
extern const uint8 c_fac_iga_ch_2_is;
extern uint16 x_u16_E386, x_u16_E388, x_E38C;
/* stock rereads x_E38E / x_E382 after storing each saturated sum before clamping it */
extern volatile uint16 x_vol_E38E, x_vol_E382;
void iga_corr_ramp_step(void) /* 430069: 0x5DBFC; name inferred */
{
	uint16 lim;

	if (vanos_in_timer_done && !b_FD52_13) {
		x_u16_E386 = sub_u16_sat(x_u16_E386, c_706B8);
		x_u16_E388 = sub_u16_sat(x_u16_E388, c_706B8);
	}
	if (vanos_ex_timer_done) {
		if (!b_FD52_10 || b_FD52_7)
			x_vol_E38E = sub_u16_sat(x_vol_E38E, c_706BA);
		else {
			x_vol_E38E = add_u16_sat(x_vol_E38E, c_706B6);
			if (x_vol_E38E >= x_E38C)
				x_vol_E38E = x_E38C;
		}
		if (b_FD52_6) {
			x_E38A = sub_u16_sat(x_E38A, c_706BA);
			if (HI_BYTE(x_E38A) < c_fac_iga_ch_2_is) {
				HI_BYTE(x_E38A) = c_fac_iga_ch_2_is;
				LO_BYTE(x_E38A) = 0;
			}
		}
	}
	if (flag_iga_overrun_act) {
		if (iga_lgrd_ramp_dir) {
			tab_axis_x_u8(TB_f5DA6A_1, n_32);
			lim = (uint16)scale_centered_u8(tab_curve_u8(TB_f5DA6A_2), c_70B6B) << 8;
			x_vol_E382 = sub_u16_sat(x_vol_E382, x_E380);
			if (lim > x_vol_E382) {
				x_vol_E382 = lim;
				iga_lgrd_ramp_dir = 0;
			}
		} else if (iga_lgrd_ramp_done) {
			x_vol_E382 = add_u16_sat(x_vol_E382, x_E380);
			if (x_vol_E382 > 0x8000) {
				x_vol_E382 = 0x8000;
				iga_lgrd_ramp_done = 0;
				flag_iga_overrun_act = 0;
			}
		}
	}
}

/* knk_diag_window_update (037 f37_2A082): per-cylinder knock / misfire step */
extern const uint16 c_6C6B4[];
extern uint16 x_E1F0, x_E260, v_40878;
extern sint16 x_arr_E236[];
extern const uint16 c_707B4, c_707AA;
extern const uint8 c_70C1A, c_70C0B, c_70A60, c_70AAB, c_6D7DC[];
extern const uint16 c_70902, c_70900, c_700E4, c_7067E, c_7012A;
extern sint16 x_arr_E242[], x_E270, x_E272, x_E274;
extern bit b_FD2A_9, b_FD2A_11, b_FDBC_5;
extern uint16 abs_s16_to_u16(sint16 x);
extern uint8 v_4018A, v_401DD, v_40199, v_40197, v_40196, v_40194, v_40195, v_401A1, v_401A0, fcut_req_knock, fcut_req_ign_coil, fcut_req_misfire_cat,
    fcut_req_ds2_acr, fcut_req_tps_adapt, fcut_req_mon_l2_b, fcut_req_mon_l2_a, fcut_req_tq_limit, fcut_req_overrun, x_u8_E1E4, x_u8_E1E8, v_4019A[];
extern const uint8 c_70BDC, c_70BDA, c_70BDB, c_70E0A, c_70E09, c_70A99, c_6D7F2[], c_6D808[], c_6D81E[], c_6D834[],
    c_6D84A[], c_6D860[];
extern const uint16 c_70786, c_700AA, c_70784;
extern uint16 x_E268, x_arr_E284[], x_arr_E290[], x_arr_E20E[];
extern bit b_FDB8_11, b_FD2A_8;
extern void f_41F08(uint8 n);
extern void f_4209A(uint8 n);
extern const uint16 c_70A36, c_70A34, c_70788;
extern bit fmem_env_slot_bit4_get(uint8 a);
extern uint8 f_51AA6(uint16 *p, uint16 n);
extern void flt_env_box_update(uint8 *p);


extern uint16 x_E25C, x_E25E, x_E266, x_arr_E276[], x_E234, x_arr_E202[];
extern sint16 x_arr_E228[];
extern uint32 x_l_E1E0;
extern uint8 v_4018A;
extern uint16 x_E262, x_E264, x_E226, x_E1EC, x_arr_E1F6[];
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b), mul_s16_u16_sat(uint16 a, uint16 b);
extern uint16 x_E0E4, x_E33A, x_E282, x_E1EE;
extern sint16 x_arr_E24E[];
extern uint8 v_4018B, v_u8_arr_4018C[], v_4007F, x_u8_E383;
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern bit b_FD2A_7, b_FD2A_10;
extern uint16 mulfrac_s16(uint16 a, uint16 b);
#if SW_VERSION == 430037
/* 430037: the load window is tested on the byte v37_40061 against two byte limits (f37_2A082 0x2A150); the
   per-cylinder flags come from the RAM byte v37_4015A where 430069 reads i_FC1C */
extern uint8 v37_40061, v37_4015A;
extern const uint8 c37_70B2B, c37_70B13;
#define KNK_WIN() (v37_40061 > c37_70B2B && v37_40061 < c37_70B13)
#define KNK_FLAGS v37_4015A
#else
#define KNK_WIN() (x_E0E4 > x_E29C && x_E0E4 < c_707AA)
#define KNK_FLAGS i_FC1C
#endif
#pragma c166cc swtab 6C6C0
/* the knock reference tables of one cylinder: axes over v_4007F and x_E33B, the map (offset-binary) and the curve */
#define KNK_SEL(ax, ay, mp, cv) { tab_axis_x_u8(ax, v_4007F); tab_axis_y_u8(ay, x_E33B); x_E226 = tab_map_u16(mp) + 0x8000; x_E1EC = tab_curve_u16(cv); }
/* the knock fault report (FLT_085) */
#define KNK_REPORT() { \
        if (flag_igk_on) { \
            fmon_report_tstinit(FMON_REC(FLT_085), c_6D7DC, c_70A60, c_70AAB); \
            b_FDBC_5 = fmon_fault_active; \
            if (FMON(FLT_085).st & FMON_ST_TESTED) \
                FLT_CLR(v_410E0, FLT_085); \
        } else \
            fmon_fault_type = 0; }
/* a: the deviation of cylinder i's segment time from the linear trend (step s per cylinder), clamped to +-0x1FF,
   scaled by 64 and taken as a saturated fraction of the first segment */
#define KNK_DEV(a, i, s) { \
        a = sub_s16_sat(sub_u16_s16_sat(x_E21A[i], x_E21A[0]), (i) * (s)); \
        if (a > 0x1FF) \
            a = 0x7FC0; \
        else if (a < -0x1FF) \
            a = (sint16)0x8040; \
        else \
            a <<= 6; \
        a = div_frac_s16_sat(a, x_E21A[0]); }
/* report cylinder fault n with the debounce function fn (increment and limit c_70A99) */
#define KNK_REP(fn, n, t, tb) \
        if (flag_igk_on) { \
            fn(FMON_REC(n), t, c_70A99, c_70A99); \
            tb = fmon_fault_active; \
            if (FMON(n).st & FMON_ST_TESTED) \
                FLT_CLR(v_410E0, n); \
        } else \
            fmon_fault_type = 0;
/* cylinder i's knock fault: entered when its count passed c_70784 or it is the cylinder found */
#define KNK_CYL(i, n, t, tb) { \
        if (x_arr_E284[i] > c_70784 || b == (i)) { \
            f_41F08(n); \
            if (FMON(n).st & FMON_ST_MIL) \
                v_401A1 |= (uint8)c_6C6A8[i]; \
            if (fmem_env_slot_bit4_get(n)) { \
                b_FD2A_4 = 1; \
                fmon_fault_type = (FMON(n).flags & 0x0F) | 1; \
                if (b_FD1C_10) \
                    fmon_fault_type = fmon_fault_type | 0x08; \
                else \
                    fmon_fault_type &= 0xF7; \
            } \
        } \
        KNK_REP(fmon_report_notype, n, t, tb) }
/* cylinder i's second knock check (every 3000 calls): its count passed c_70788 or it is the cylinder found */
#define KNK_CYL2(i, n, t, tb) { \
        if (x_arr_E290[i] > c_70788 || b == (i)) { \
            f_4209A(n); \
            if (FMON(n).st & FMON_ST_MIL) \
                v_401A2 |= (uint8)c_6C6A8[i]; \
            if (b_FD2A_2) \
                fmon_fault_type = (FMON(n).flags & 0x0F) | 4; \
            else \
                fmon_fault_type = (FMON(n).flags & 0x0F) | 2; \
            if (b_FD1C_10) \
                fmon_fault_type |= 0x08; \
            else \
                fmon_fault_type &= 0xF7; \
        } \
        KNK_REP(fmon_report_notype, n, t, tb) }
/* six consecutive fault records, read for both flag bits 0x42 (no FLT names for them in the tree): 430069 records
   46..51 (0x9402..0x943E), 430037 records 42..47 (f37_2A082 0x2B25C: [0x92E0]..[0x931C]) */
#define KNK_REC0 VSEL(46, 42)
#define KNK_ANY42() ((FMON(KNK_REC0).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 1).flags & 0x42) == 0x42 || \
                     (FMON(KNK_REC0 + 2).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 3).flags & 0x42) == 0x42 || \
                     (FMON(KNK_REC0 + 4).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 5).flags & 0x42) == 0x42)
void knk_diag_window_update(void) /* 430069: 0x5640E; name inferred */
{
    sint16 a;
    uint16 b, d, w;
#if SW_VERSION == 430069
    if (!opst_stop) {
        if (!opst_start) {
            if (v_40189 > 0)
                v_40189--;
            if (v_40188 > 0)
                v_40188--;
            else
                b_FD2A_13 = 0;
        }
        if (v_40187 > 0)
            v_40187--;
        if (v_40193 == 0) {
            x_E29C = f_51BFE(v_40878, tab_dmap_bb_u16(c_6C6B4, v_40433, v_40192));
            if (x_E29C < c_707B4) {
                x_E29C = c_707B4;
                v_40193 = 1;
            }
            v_40192++;
            if (v_40192 < 1)
                v_40192 = 0xFF;
        }
    }
#endif
    b_FD2A_7 = !nzw((1 << cyl_idx_cur) & x_E1F0);
    d = c_6C69C[cyl_idx_bank_ofs];
    if (b_FD26_1)
        b_FD2A_10 = 1;
    if (!flt_crank_sensor && x_E1F2 != 0xFFFF)
        x_E260 = add_u16_s16_sat(x_E1F2, -((sint16)mulfrac_s16(x_arr_E236[cyl_idx_knock], x_E1F2) >> 6));
    else if ((sint16)v_40187 < 7)
        v_40187 = 7;
    if ((uint8)c_6C6A8[cyl_idx_knock] & i_FDD4) {
        v_4018B &= ~c_6C6A8[cyl_idx_knock];
        if (v_u8_arr_4018C[cyl_idx_knock] == 0) {
            tab_axis_x_u8(VSEL(0x001D0698, 0x001D062E), v_4007F);
            if (!b_FD2A_12 && !flt_crank_cam_sync && !flt_maf_sensor && vanos_bank_a_state != 3 && KNK_WIN() &&
                tab_curve_u8(VSEL(0x001D3A9A, 0x001D3A0F)) < x_E33B && v_40187 == 0) {
                x_E1F0 |= c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
                if (opst_idle) {
                    tab_axis_x_u16(VSEL(0x001D1702, 0x001D14B6), x_E0E4);
                    tab_axis_y_u16(VSEL(0x001D170C, 0x001D14C0), x_E33A);
                    x_E282 = tab_map_u16(VSEL(0x001F1214, 0x001F06A8));
                } else if (cfg_trans_auto) {
                    tab_axis_x_u8(VSEL(0x001D08A8, 0x001D080F), v_4007F);
                    tab_axis_y_u16(VSEL(0x001D16F4, 0x001D14A8), x_E33A);
                    x_E282 = tab_map_u16(VSEL(0x001F1184, 0x001F0618));
                } else {
                    tab_axis_x_u8(VSEL(0x001D08BA, 0x001D0821), v_4007F);
                    tab_axis_y_u16(VSEL(0x001D16F4, 0x001D14A8), x_E33A);
                    x_E282 = tab_map_u16(VSEL(0x001F1264, 0x001F06F8));
                }
                a = mul_u16_shr8_sat15(x_E282, x_E1EE);
                if (opst_idle) {
                    tab_axis_x_u8(VSEL(0x001D0418, 0x001D03DE), v_403B4);
                    a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(VSEL(0x001D2C13, 0x001D2AC0)) << 1);
                    if (vanos_ex_timer_done) {
                        tab_axis_x_u8(VSEL(0x001D040E, 0x001D03D4), v_4049D);
                        a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(VSEL(0x001D2C0B, 0x001D2AB8)) << 1);
                    }
                    if (flag_iga_overrun_act) {
                        tab_axis_x_u8(VSEL(0x001D0413, 0x001D03D9), x_u8_E383);
                        a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(VSEL(0x001D2C0F, 0x001D2ABC)) << 1);
                    }
                }
                if (!b_FD2A_6)
                    a = add_s16_sat(a, mulfrac_u16(x_E260, x_E1F4));
                if ((v_4018B & 0x3F) && !b_FD9A_15 && !b_FD9A_14) {
                    tab_axis_x_u8(VSEL(0x001D06DB, 0x001D0671), v_4007F);
                    a = mulfrac_s16(a, tab_curve_u16(VSEL(0x001E3396, 0x001E301C)));
                }
                x_arr_E24E[cyl_idx_knock] = -a;
            } else {
                x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
                x_arr_E24E[cyl_idx_knock] = 0x8000;
            }
        } else {
            v_u8_arr_4018C[cyl_idx_knock]--;
            x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
            x_arr_E24E[cyl_idx_knock] = 0x8000;
        }
    } else {
        if (v_u8_arr_4018C[cyl_idx_knock] == 2)
            v_4018B |= c_6C6A8[cyl_idx_knock];
        else
            v_u8_arr_4018C[cyl_idx_knock] = 2;
        x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
        x_arr_E24E[cyl_idx_knock] = 0x8000;
    }
    x_E262 = mul_s16_u16_sat(sub_u16_s16_sat(x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]], x_arr_E1F6[tab_6C678[cyl_idx_bank_ofs]]), 6);
    x_E264 = sub_u16_s16_sat(x_arr_E1F6[c_6C684[cyl_idx_bank_ofs]], x_E260);
    switch (d) {
    case 0:
        if (cfg_trans_auto)
            goto sel0_fd9c;   /* the stock places this branch after case 5 */
        KNK_SEL(VSEL(0x001D09EB, 0x001D0918), VSEL(0x001D09F2, 0x001D091F), VSEL(0x001F1ED4, 0x001F1368), VSEL(0x001F1EC8, 0x001F135C))
        break;
    case 1:
        if (cfg_trans_auto)
            KNK_SEL(VSEL(0x001D09F9, 0x001D0926), VSEL(0x001D0A00, 0x001D092D), VSEL(0x001F1F28, 0x001F13BC), VSEL(0x001F1F1C, 0x001F13B0))
        else
            KNK_SEL(VSEL(0x001D0A07, 0x001D0934), VSEL(0x001D0A0E, 0x001D093B), VSEL(0x001F1F7C, 0x001F1410), VSEL(0x001F1F70, 0x001F1404))
        break;
    case 2:
        if (cfg_trans_auto)
            KNK_SEL(VSEL(0x001D0A15, 0x001D0942), VSEL(0x001D0A1C, 0x001D0949), VSEL(0x001F1FD0, 0x001F1464), VSEL(0x001F1FC4, 0x001F1458))
        else
            KNK_SEL(VSEL(0x001D0A23, 0x001D0950), VSEL(0x001D0A2A, 0x001D0957), VSEL(0x001F2024, 0x001F14B8), VSEL(0x001F2018, 0x001F14AC))
        break;
    case 3:
        if (cfg_trans_auto)
            KNK_SEL(VSEL(0x001D0A31, 0x001D095E), VSEL(0x001D0A38, 0x001D0965), VSEL(0x001F2078, 0x001F150C), VSEL(0x001F206C, 0x001F1500))
        else
            KNK_SEL(VSEL(0x001D0A3F, 0x001D096C), VSEL(0x001D0A46, 0x001D0973), VSEL(0x001F20CC, 0x001F1560), VSEL(0x001F20C0, 0x001F1554))
        break;
    case 4:
        if (cfg_trans_auto)
            KNK_SEL(VSEL(0x001D0A4D, 0x001D097A), VSEL(0x001D0A54, 0x001D0981), VSEL(0x001F2120, 0x001F15B4), VSEL(0x001F2114, 0x001F15A8))
        else
            KNK_SEL(VSEL(0x001D0A5B, 0x001D0988), VSEL(0x001D0A62, 0x001D098F), VSEL(0x001F2174, 0x001F1608), VSEL(0x001F2168, 0x001F15FC))
        break;
    case 5:
        if (cfg_trans_auto)
            KNK_SEL(VSEL(0x001D0A69, 0x001D0996), VSEL(0x001D0A70, 0x001D099D), VSEL(0x001F21C8, 0x001F165C), VSEL(0x001F21BC, 0x001F1650))
        else
            KNK_SEL(VSEL(0x001D0A77, 0x001D09A4), VSEL(0x001D0A7E, 0x001D09AB), VSEL(0x001F221C, 0x001F16B0), VSEL(0x001F2210, 0x001F16A4))
        break;
    sel0_fd9c:
        KNK_SEL(VSEL(0x001D09DD, 0x001D090A), VSEL(0x001D09E4, 0x001D0911), VSEL(0x001F1E80, 0x001F1314), VSEL(0x001F1E74, 0x001F1308))
    }
    a = add_s16_sat(sub_u16_s16_sat(x_arr_E1F6[c_6C690[cyl_idx_bank_ofs]], x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]]),
                    sub_u16_s16_sat(x_E260, x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]]));
    if (cfg_trans_auto) {
        tab_axis_x_u8(VSEL(0x001D0296, 0x001D0273), v_4007F);
        x_E25C = tab_curve_u16(VSEL(0x001E1AC8, 0x001E1802));
        if (a > 0) {
            x_E25E = tab_curve_u16(VSEL(0x001E20D0, 0x001E1DC2));
            a = mul_u16_shr8_sat15(x_E25E, a);
        } else
            a = 0;
    } else {
        tab_axis_x_u8(VSEL(0x001D029B, 0x001D0278), v_4007F);
        x_E25C = tab_curve_u16(VSEL(0x001E1AD0, 0x001E180A));
        if (a > 0) {
            x_E25E = tab_curve_u16(VSEL(0x001E20D8, 0x001E1DCA));
            a = mul_u16_shr8_sat15(x_E25E, a);
        } else
            a = 0;
    }
    x_E266 = lerp_u16(x_E266, a, x_E25C);
    x_arr_E276[v_40085] = x_E266;
    a = sub_s16_sat(sub_s16_sat(x_E262, x_E264), x_E226);
    if (a == (sint16)0x8000)
        a++;
    if (a < 0)
        a = -mul_u16_shr8_sat15(x_E1EC, -a);
    else
        a = mul_u16_shr8_sat15(x_E1EC, a);
    x_E234 = x_arr_E228[d] = add_s16_sat(a, x_E266);
    if (c_6C6A8[c_6C66C[cyl_idx_bank_ofs]] & x_E1F0) {
        x_l_E1E0++;
        if (x_arr_E228[d] < x_arr_E24E[d]) {
            x_arr_E202[d]++;
            v_4018A |= c_6C6A8[d];
        } else
            v_4018A &= ~c_6C6A8[d];
    } else
        v_4018A &= ~c_6C6A8[d];
    if (cyl_idx_knock == 0) {
        b_FD2A_9 = 0;
        if (b_FD2A_10)
            goto knk_reset;   /* the stock places this branch at the end of the block */
        if (opst_puc && v_4018B == 0x3F && !b_FD2A_12 && !flt_crank_sensor && !flt_crank_cam_sync && !flt_maf_sensor && !flt_cp_valve_stage &&
                   vanos_bank_a_state != 3 && !flt_cp_purge_flow && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 &&
                   !b_FDB8_3 && v_4007F > c_70C1A && v_4007F < c_70C0B && v_40187 == 0) {
            a = sub_u16_s16_sat(x_E1F2, x_E21A[0]);
            w = a / 6;
            for (b = 1; b < 6; b++) {
                KNK_DEV(a, b, w)
#if SW_VERSION == 430037   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
                a = lerp_u16(x_arr_E242[b] + OFS16_ZERO, a + OFS16_ZERO, c_70902) + OFS16_ZERO;
#else
                a = lerp_s16(x_arr_E242[b], a, c_70902);
#endif
                x_arr_E242[b] = a;
            }
            x_E270 = sub_s16_sat(x_arr_E242[0], x_arr_E242[3]);
            x_E272 = sub_s16_sat(x_arr_E242[1], x_arr_E242[4]);
            x_E274 = sub_s16_sat(x_arr_E242[2], x_arr_E242[5]);
            a = sub_u16_s16_sat(x_E1F2, x_E21A[0]);
            if (abs_s16_to_u16(a) < c_7067E && abs_s16_to_u16(x_E270) < c_7012A << 6 && abs_s16_to_u16(x_E272) < c_7012A << 6 &&
                abs_s16_to_u16(x_E274) < c_7012A << 6) {
                b_FD2A_9 = 1;
                b_FD2A_11 = 0;
                for (b = 1; b < 6; b++) {
                    KNK_DEV(a, b, w)
#if SW_VERSION == 430037   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
                    a = lerp_u16(x_arr_E236[b] + OFS16_ZERO, a + OFS16_ZERO, c_70900) + OFS16_ZERO;
#else
                    a = lerp_s16(x_arr_E236[b], a, c_70900);
#endif
                    if (a > (sint16)(c_700E4 << 6)) {
                        a = c_700E4 << 6;
                        b_FD2A_11 = 1;
                        fmon_fault_type = 1;
                    } else if (a < -(sint16)(c_700E4 << 6)) {
                        a = -(c_700E4 << 6);
                        b_FD2A_11 = 1;
                        fmon_fault_type = 1;
                    }
                    x_arr_E236[b] = a;
                }
                if (!b_FD2A_6) {
                    x_E1F4 = f_51BFE(x_E1F4, x_E25A);
                    if (x_E1F4 == 0)
                        b_FD2A_6 = 1;
                }
                KNK_REPORT();
            }
        }
        if (0) {
        knk_reset:
            fmon_fault_type = 2;
            KNK_REPORT();
        }
        b_FD2A_10 = 0;
    }
    x_arr_E1F6[c_6C690[cyl_idx_bank_ofs]] = x_E260;
    if (!b_FD2A_13) {
        if (v_4018A & (uint8)c_6C6A8[cyl_idx_cur]) {
            tab_axis_x_u8(VSEL(0x001D035C, 0x001D0322), v_4007F);
            tab_axis_y_u8(VSEL(0x001D0363, 0x001D0329), x_E33B);
            b = tab_map_u8(VSEL(0x001D27AA, 0x001D2657));
        } else
            b = 0;
        if (v_401DD & (uint8)c_6C6A8[cyl_idx_cur] && (v_401DD & 0x3F) != 0x3F && !b_FDB8_11) {
            if (v_40199 < c_70BDC) {
                tab_axis_x_u8(VSEL(0x001D038C, 0x001D0352), v_4007F);
                tab_axis_y_u8(VSEL(0x001D0393, 0x001D0359), x_E33B);
                b += tab_map_u8(VSEL(0x001D2842, 0x001D26EF));
            } else
                b += 100;
        }
        if (KNK_FLAGS & (uint8)c_6C6A8[cyl_idx_cur]) {
            b += 100;
            KNK_FLAGS &= ~c_6C6A8[cyl_idx_cur];
        }
        if ((x_E268 = b) >= 100) {
            tab_axis_x_u8(VSEL(0x001D06CD, 0x001D0663), v_4007F);
            tab_axis_y_u8(VSEL(0x001D06D4, 0x001D066A), x_E33B);
            x_arr_E284[cyl_idx_cur] += tab_map_u8(VSEL(0x001D3AFA, 0x001D3A6F));
            x_arr_E290[cyl_idx_cur]++;
            x_E26E++;
            x_arr_E20E[cyl_idx_cur]++;
            flt_env_box_update(&x_u8_E1E4);
            flt_env_box_update(&x_u8_E1E8);
        }
        if (v_4007F <= c_70E0A && x_E33B <= c_70E09)
            v_407F0++;
        x_E26A++;
        if (x_E26A == 600) {
            b_FD2A_5 = 0;
            b = 0;
            a = 0;
            do
                b = f_51184(b, x_arr_E284[a]);
            while (a++ < 5);
            if (b > c_70786) {
                b = f_51AA6(x_arr_E284, 6);
                b_FD2A_3 = 1;
                if (v_407F0 < c_700AA)
                    v_40197 = 3;
                else {
                    v_40197++;
                    tab_axis_y_u16_idx(VSEL(0x001D0B40, 0x001D0A9C), x_E14A);
                    v_40197 += tab_curve_u8_idx(VSEL(0x001D1CCC, 0x001D1C00));
#if SW_VERSION == 430037   /* 430037 limits with a strict compare */
                    if (v_40197 > 3)
#else
                    if (v_40197 >= 3)
#endif
                        v_40197 = 3;
                }
                v_40196 = x_E1E6;
                v_40194 = x_E1E5;
                v_40195 = x_E1E7;
                KNK_CYL(0, FLT_086, c_6D7F2, flt_knock_cyl1)
                KNK_CYL(1, FLT_087, c_6D808, flt_knock_cyl2)
                KNK_CYL(2, FLT_088, c_6D81E, flt_knock_cyl3)
                KNK_CYL(3, FLT_089, c_6D834, flt_knock_cyl4)
                KNK_CYL(4, FLT_090, c_6D84A, flt_knock_cyl5)
                KNK_CYL(5, FLT_091, c_6D860, flt_knock_cyl6)
                a = 0;
                do
                    if (v_401A1 & c_6C6A8[a])
                        *(v_4019A + a) |= ~c_6C6A8[a] & v_401A1;   /* the hw_init.c spelling */
                while (a++ < 5);
                v_401A1 = 0;
                if (b_FD2A_4) {
                    if (!(fcut_req_knock & (uint8)c_6C6A8[b])) {
                        if (v_40199 < c_70BDA) {
                            fcut_req_knock |= c_6C6A8[b];
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
                            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
                            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun |
                                     fcut_req_knock;
#endif
                            v_40199++;
                            v_401A0 = c_70BDB;
                            if (KNK_ANY42())
                                b_FD2A_5 = 1;
                        } else
                            b_FD2A_5 = 1;
                    } else if (KNK_ANY42())
                        b_FD2A_5 = 1;
                }
            } else {
                b_FD2A_3 = 0;
                if (fcut_req_knock == 0)
                    b_FD2A_4 = 0;
                KNK_REP(fmon_report_tstinit, FLT_086, c_6D7F2, flt_knock_cyl1)
                KNK_REP(fmon_report_tstinit, FLT_087, c_6D808, flt_knock_cyl2)
                KNK_REP(fmon_report_tstinit, FLT_088, c_6D81E, flt_knock_cyl3)
                KNK_REP(fmon_report_tstinit, FLT_089, c_6D834, flt_knock_cyl4)
                KNK_REP(fmon_report_tstinit, FLT_090, c_6D84A, flt_knock_cyl5)
                KNK_REP(fmon_report_tstinit, FLT_091, c_6D860, flt_knock_cyl6)
            }
            v_407F0 = 0;
            x_E26A = 0;
            x_u8_E1E4 = 0;
            x_E1E6 = 0;
            x_E1E5 = 0;
            x_E1E7 = 0;
            x_arr_E284[0] = 0;
            x_arr_E284[1] = 0;
            x_arr_E284[2] = 0;
            x_arr_E284[3] = 0;
            x_arr_E284[4] = 0;
            x_arr_E284[5] = 0;
        }
        b_FD2A_8 = v_40199 > 0;
        x_E26C++;
        if (x_E26C == 3000) {
            if (v_401A3 >= 4) {
                if (fmon_obd_cycle_en) {
                    fmon_mark_tested_slot(FLT_086);
                    fmon_mark_tested_slot(FLT_087);
                    fmon_mark_tested_slot(FLT_088);
                    fmon_mark_tested_slot(FLT_089);
                    fmon_mark_tested_slot(FLT_090);
                    fmon_mark_tested_slot(FLT_091);
                }
            } else
                v_401A3++;
            if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
                if ((b_FD2A_2 && x_E26E > c_70A36) || (!b_FD2A_2 && x_E26E > c_70A34)) {
                    b = f_51AA6(x_arr_E290, 6);
                    b_FD2A_3 = 1;
                    v_410DF++;
                    if (b_FD2A_2 && v_40198 < 4)
                        v_40198++;
                    if (!b_FD2A_2 || v_40198 >= 4) {
                        v_40196 = x_E1EA;
                        v_40194 = x_E1E9;
                        v_40195 = x_E1EB;
                        KNK_CYL2(0, FLT_086, c_6D7F2, flt_knock_cyl1)
                        KNK_CYL2(1, FLT_087, c_6D808, flt_knock_cyl2)
                        KNK_CYL2(2, FLT_088, c_6D81E, flt_knock_cyl3)
                        KNK_CYL2(3, FLT_089, c_6D834, flt_knock_cyl4)
                        KNK_CYL2(4, FLT_090, c_6D84A, flt_knock_cyl5)
                        KNK_CYL2(5, FLT_091, c_6D860, flt_knock_cyl6)
                        a = 0;
                        do
                            if (v_401A2 & c_6C6A8[a])
                                *(v_4019A + a) |= ~c_6C6A8[a] & v_401A2;
                        while (a++ < 5);
                        v_401A2 = 0;
                    }
                } else {
                    b_FD2A_3 = 0;
                    KNK_REP(fmon_report_tstinit, FLT_086, c_6D7F2, flt_knock_cyl1)
                    KNK_REP(fmon_report_tstinit, FLT_087, c_6D808, flt_knock_cyl2)
                    KNK_REP(fmon_report_tstinit, FLT_088, c_6D81E, flt_knock_cyl3)
                    KNK_REP(fmon_report_tstinit, FLT_089, c_6D834, flt_knock_cyl4)
                    KNK_REP(fmon_report_tstinit, FLT_090, c_6D84A, flt_knock_cyl5)
                    KNK_REP(fmon_report_tstinit, FLT_091, c_6D860, flt_knock_cyl6)
                }
            }
            b_FD2A_2 = 1;
            x_E26C = 0;
            x_u8_E1E8 = 0;
            x_E1EA = 0;
            x_E1E9 = 0;
            x_E1EB = 0;
            x_E26E = 0;
            x_arr_E290[0] = 0;
            x_arr_E290[1] = 0;
            x_arr_E290[2] = 0;
            x_arr_E290[3] = 0;
            x_arr_E290[4] = 0;
            x_arr_E290[5] = 0;
        }
    }
}
#pragma c166cc swtab off

extern uint8 y_40433;


extern uint16 x_E3C6, x_E384, x_E3D6, x_E29E;
extern uint8 v_40450, v_4047F;
extern const uint8 c_70DD4, c_70DD5, c_70DD6, c_70CF8, c_70CF9, c_70BF3, c_70BCB, c_70B9F;
extern const uint16 c_708D6, c_706AA, c_706AC, c_706AE, c_706B0, c_706C0, c_706C4;

void iga_overrun_and_phase_ctrl(void) /* 430069: 0x5DD0E; name inferred */
{
	uint16 r;
	uint8 t;

	if (flt_maf_sensor) {
		b_FD52_13 = 0;
		b_FD52_14 = 0;
		x_E3C6 = 0;
	}
	if (opst_part_load) {
		x_E384++;
		if (x_E384 < 1)
			x_E384 = 0xFFFF;
	} else {
		x_E384 = 0;
	}
	if (vanos_ex_timer_done) {
		if (v_4047F > c_70DD4) {
			x_E3D6 = 0;
			b_FD52_10 = 0;
			b_FD52_7 = 1;
		} else if (x_E384 > c_708D6) {
			b_FD52_9 = 1;
			b_FD52_7 = 1;
		} else if (!b_FD52_9 && v_4047F > c_70DD5) {
			b_FD52_7 = 1;
		} else {
			b_FD52_7 = 0;
		}
		if (v_4047F > c_70DD5 || flag_at_in_gear)
			b_FD52_6 = 1;
	}
	if (opst_idle) {
		if (v_4047F < c_70DD6 && !vanos_in_timer_done && !vanos_ex_timer_done && (b_FD52_11 || b_FD54_1)) {
			if (teg_dew_b2_dry && teg_dew_b1_dry) {
				if (flag_eol_mode_active)
					t = c_70CF8;
				else
					t = c_70CF9;
				if (t < y_40433 && !flag_at_in_gear) {
					if (!flag_iga_overrun_act) {
						iga_lgrd_ramp_dir = 1;
						iga_lgrd_ramp_done = 0;
						flag_iga_overrun_act = 1;
					}
				} else if (flag_iga_overrun_act && !iga_lgrd_ramp_done) {
					iga_lgrd_ramp_dir = 0;
					iga_lgrd_ramp_done = 1;
				}
			} else {
				tab_axis_x_u8(TB_f5DD0E_1, v_40450);
				if (tab_curve_u16(TB_f5DD0E_2) < x_E29E) {
					if (!flag_iga_overrun_act) {
						iga_lgrd_ramp_dir = 1;
						iga_lgrd_ramp_done = 0;
						flag_iga_overrun_act = 1;
					}
				} else if (flag_iga_overrun_act && !iga_lgrd_ramp_done) {
					iga_lgrd_ramp_dir = 0;
					iga_lgrd_ramp_done = 1;
				}
			}
		} else if (flag_iga_overrun_act && !iga_lgrd_ramp_done) {
			iga_lgrd_ramp_dir = 0;
			iga_lgrd_ramp_done = 1;
		}
	} else if (opst_part_load) {
		if (v_4047F >= c_70DD6)
			b_FD54_1 = 0;
		if (v_4047F == 0 && !vanos_in_timer_done && !vanos_ex_timer_done && !flag_at_in_gear && !b_FD54_3 && v_4007F < c_70BF3 &&
		    x_E33B < c_70BCB && b_FD52_12) {
			if (teg_dew_b2_dry && teg_dew_b1_dry) {
				if (flag_eol_mode_active)
					t = c_70CF8;
				else
					t = c_70CF9;
				if (t < y_40433) {
					if (!flag_iga_overrun_act) {
						iga_lgrd_ramp_dir = 1;
						iga_lgrd_ramp_done = 0;
						flag_iga_overrun_act = 1;
					}
				} else if (flag_iga_overrun_act) {
					iga_lgrd_ramp_dir = 0;
					iga_lgrd_ramp_done = 1;
				}
			} else {
				tab_axis_x_u8(TB_f5DD0E_1, v_40450);
				if (tab_curve_u16(TB_f5DD0E_2) < x_E29E) {
					if (!flag_iga_overrun_act) {
						iga_lgrd_ramp_dir = 1;
						iga_lgrd_ramp_done = 0;
						flag_iga_overrun_act = 1;
					}
				} else if (flag_iga_overrun_act) {
					iga_lgrd_ramp_dir = 0;
					iga_lgrd_ramp_done = 1;
				}
			}
		} else if (flag_iga_overrun_act) {
			iga_lgrd_ramp_dir = 0;
			iga_lgrd_ramp_done = 1;
		}
	} else {
		b_FD54_1 = 0;
		if (flag_iga_overrun_act) {
			iga_lgrd_ramp_dir = 0;
			iga_lgrd_ramp_done = 1;
		}
	}
	if (x_E33B >= c_70B9F)
		r = c_706AE;
	else if (x_E0E4 >= c_706C4)
		r = c_706AC;
	else
		r = c_706AA;
	if (iga_lgrd_ramp_dir) {
		if (opst_idle)
			x_E380 = c_706B0;
		else
			x_E380 = c_706C0;
	} else if (iga_lgrd_ramp_done) {
		if (opst_idle)
			x_E380 = r;
		else if (x_E33B > c_70BCB)
			x_E380 = r;
		else
			x_E380 = c_706C0;
	}
}
