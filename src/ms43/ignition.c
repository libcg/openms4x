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
extern const uint16 c_t_iga_lgrd_puc_msr; /* 430069: 0x708C2 */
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
extern uint16 x_u16_arr_E2B8[], x_u16_arr_E2F8[6];
extern uint8 x_u8_E38C, v_u8_arr_403A2[6];

extern uint16 tab_curve_near_u16(uint16 t, uint8 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);

/* near tables of ram_td over vb (tab_curve_near_u16) */

void igc_cur_fac_calc(void) /* 430069: 0x2BBB4; name inferred */
{
    register uint16 i;
#if SW_GEN >= 430055
    if (lv_ign_coil)
        ram_td = tab_curve_near_u16(TAB_E4B8_FD32, vb);
    else
        ram_td = tab_curve_near_u16(TAB_E4B8, vb);
    ign_xe4bc_update();
#else   /* one table; the td_mpl request (ign_xe4bc_update in 430069) is written inline */
    ram_td = tab_curve_near_u16(TAB_E4B8, vb);
    E4BC_UPDATE()
#endif
    if (flag_vb_low_supply)
        x_E4B6 = 0x8000;
    else
        x_E4B6 = 0xA000;
    v_401CB = (uint8)(c_cur_igc_cycnr * 6);
    b_FD32_10 = 0;
    misfire_cyl_metric[0] = 0x8000;
    cur_igc_cor_by_firing_order[0] = 0x8000;
    for (i = 1; i < 6; i++) {
        ((uint8 *)cur_igc_cor_by_firing_order)[i * 2] = 0;
        misfire_cyl_metric[i] = clamp_u16(cur_igc_cor_by_firing_order[i], c_cur_igc_fac_min, c_cur_igc_fac_max);
    }
}

extern const uint16 c_iga_lgrd_2; /* 430069: 0x706AC */
extern const uint16 c_iga_n_lgrd; /* 430069: 0x706C4 */
extern const uint16 c_iga_lgrd_3; /* 430069: 0x706AE */
extern const uint8 fc_70B9F;
extern const uint16 c_iga_lgrd_1; /* 430069: 0x706AA */
extern uint8 iga_ch_3; /* 430069: 0xE383 */
extern uint8 iga_cs_is_target; /* 430069: 0x401D5 */
extern bit b_FD38_3;
extern volatile uint16 v_vol_40926, x_vol_E2B4;
extern uint8 x_u8_E2B3;
#if SW_GEN < 430066
extern uint8 x_u8_E2AB;
extern volatile uint8 x_vol_E2AB;  /* 430037: the stored limit byte at 0xE28D */
#endif
extern volatile uint8 x_vol_E2A9;
extern uint8 x_u8_E2A9;
extern volatile uint8 x_vol_E383, v_vol_40849, v_vol_4083F;
#if SW_GEN < 430055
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
extern const uint16 c_iga_crk_diag_inc; /* 430069: 0x706A6 */
extern const uint16 c_iga_isapwm_min_is_lgrd; /* 430069: 0x706A8 */
extern const uint16 c_iga_lgrd_cs_is; /* 430069: 0x706B2 */
extern const uint16 cal_c_iga_lgrd_cs_is; /* 430069: 0x706B4 */
extern const uint16 c_706BC;
extern const uint16 c_706BE;
extern const uint16 c_iga_lgrd_pste; /* 430069: 0x706C2 */
extern const uint16 c_n_min_tra_cs; /* 430069: 0x707B6 */
extern const uint16 c_708C0;
extern const uint16 c_708C6;
extern const uint16 c_70B42;
extern const uint16 c_70BA3;
extern const uint16 c_70BA6;
extern const uint16 c_70BA7;
extern const uint8 c_n_max_iga_cor_cam_dif; /* 430069: 0x70C03 */
extern const uint8 c_t_dly_iga_tra; /* 430069: 0x70C8E */
extern const uint8 c_tco_min_iga_cor_cam_dif; /* 430069: 0x70D00 */
extern const uint8 c_70DCC;
extern uint8 v_401BF;
extern uint8 ov_fac_tia_tco; /* 430069: 0x401C2 */
extern uint8 ov_igab_adc; /* 430069: 0x401C3 */
extern uint8 v_401C5;
extern uint8 iga_ofs_max_is; /* 430069: 0x401C6 */
extern uint8 v_401C8;
extern uint8 iga_tot_ofs; /* 430069: 0x401CC */
extern uint8 v_401CD;
extern uint8 iga_tia_tco; /* 430069: 0x401D0 */
extern uint8 igab_ivvt; /* 430069: 0x401D3 */
extern uint8 iga_cycnr_tra_knk; /* 430069: 0x401D4 */
extern uint8 ov_iga_tco_st; /* 430069: 0x401D6 */
extern uint8 v_401DA;
extern uint8 ov_iga_fac_is; /* 430069: 0x401DE */
extern uint8 ov_iga_tco_is; /* 430069: 0x40437 */
extern uint8 v_4083F;
extern uint16 v_40842;
extern uint16 v_40844;
extern uint16 v_4084A;
extern uint16 v_4084C;
extern sint8 v_s8_400DC;
extern uint16 x_E2AA;
extern uint16 x_E2C8;

extern uint8 tab_dcurve_b_u8(uint16 rate, uint16 x);
extern uint8 tab_dmap_bw_u8(const uint8 *rate, uint16 x, uint16 y);
extern uint8 tab_dcurve_b_u8_idx(const uint8 *rate, uint16 x);
extern uint16 sub_s16_sat_pos(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint16 a, uint16 b);
extern void ign_angle_main_calc(void);

extern bit b_FD2E_14, b_FD30_0, b_FD30_1, b_FD32_15;
extern bit b_FD98_7, b_FD98_10, b_FD98_11, b_FD98_13;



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
            igab_ivvt = tab_dcurve_w_u8(c_6C7D0, n_engine);
            if (cycnr_st > 0xFF)
                rate = 0xFF;
            else
                rate = cycnr_st;
            acc = CTR(tab_dcurve_b_u8((uint16)c_6C714, (uint8)(amb_press_norm >> 8)))
                + (igab_ivvt + CTR(scale_centered_u8(ov_iga_tco_st, tab_dmap_bb_u8((uint16)c_6C700, tco, (uint8)rate))));
#if SW_GEN >= 430055   /* 430037: no c_70BA3 correction here */
            if (b_FD50_12)
                acc += CTR(LO_BYTE(c_70BA3));
#endif
        break;
        case 2:
            if (vanos_bank_a_state == 3)
                igab_ivvt = tab_dmap_ww_u8(c_6C7E8, n_engine, ram_maf_iga);
            else if (vanos_bank_a_state != 2)
                igab_ivvt = tab_dmap_ww_u8(c_6C7F4, n_engine, ram_maf_iga);
            else {
                tab_axis_x_u16(ldpm_n_2, n_engine);
                tab_axis_y_u16(ldpm_maf_iga_3, ram_maf_iga);
                igab_ivvt = lerp_u8_q5(tab_map_u8(ip_iga_tco_1_is_ivvt__n__maf), tab_map_u8(ip_iga_tco_2_is_ivvt__n__maf), v_s8_4020A);
            }
            acc = igab_ivvt + CTR(ov_iga_tco_is) + CTR(iga_tia_tco_is) + CTR(iga_toil_is_correction);
#if SW_GEN >= 430055
            if (isa_pwm_ctrl_active || !lv_iscl) {
#else
            if (isa_pwm_ctrl_active || lv_iscl) {
#endif
#if SW_GEN >= 430064
                if (cfg_trans_smg)
                    goto alt_corr;
                if (cfg_trans_auto)
                    goto alt_corr;
                    if (flag_clutch_pressed)
                        v_4084C = c_708C6;
                    else
                        v_4084C = sub_u16_sat(v_4084C, TICK5);
                    if (flag_clutch_pressed || v_4084C > 0) {
                        if (vehicle_speed_u8 > c_70DCC)
                            acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C8A8, isa_rpm_err_corr + 0x8000), ov_iga_fac_is), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                        else
                            acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C8A8, isa_rpm_err_corr + 0x8000), ov_iga_fac_is));
                    } else {
                        if (vehicle_speed_u8 > c_vs_iga_is_cor)
                            acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                        else
                            acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is));
                    }
                goto corr_done;
alt_corr:
                    if (vehicle_speed_u8 > c_vs_iga_is_cor)
                        acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                    else
                        acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is));
corr_done:
                ;
#else
                if (vehicle_speed_u8 > c_vs_iga_is_cor)
                    acc += CTR((uint8)clamp_u16(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is), LO_BYTE(c_70BA7), LO_BYTE(c_70BA6)));
                else
                    acc += CTR(scale_centered_u8(tab_dcurve_w_u8(c_6C7E0, isa_rpm_err_corr + 0x8000), ov_iga_fac_is));
#endif
            } else {
                if (b_FD36_8)
                    acc += CTR(tab_dcurve_w_u8(c_6C7D8, isa_rpm_err_corr + 0x8000));
            }
            if (b_FD30_5) {
                acc += CTR(iga_isapwm_lgrd);
                b_FD30_5 = 0;
            } else {
                v_40844 = tab_dmap_bb_u8((uint16)c_6C7C4, v_4086F, maf_high_byte) << 8;
                if (absdiff_u16(v_40844, v_40846) < c_iga_isapwm_min_is_lgrd)
                    v_40846 = v_40844;
                else if (v_40844 < v_40846)
                    v_40846 = sub_u16_sat(v_40846, c_iga_isapwm_min_is_lgrd);
                else
                    v_40846 = add_u16_sat(v_40846, c_iga_isapwm_min_is_lgrd);
                acc += CTR(iga_isapwm_lgrd);
            }
        break;
        default:
        if ((opst_part_load || ign_ramp_init_flag || (b_FD2C_4 && !b_FD30_3))) {
#if SW_GEN >= 430055
            if (!b_FD2C_4 || opst_puc) {
#else
            if (!b_FD2C_4) {
#endif
                if (vanos_bank_a_state != 3) {
                    if (vanos_bank_a_state != 2)
                        igab_ivvt = tab_dmap_ww_u8(c_6C80C, n_engine, ram_maf_iga);
                    else {
                    tab_axis_x_u16(ldpm_n_14, n_engine);
                    tab_axis_y_u16(ldpm_maf_iga_2, ram_maf_iga);
                    rate = tab_map_u8(ip_iga_ron_98_pl_ivvt__n__maf);
                    v_401C8 = (uint16)muldiv_s16_sat(fac_ron_ad_hi, (uint16)tab_map_u8(ip_iga_ron_91_pl_ivvt__n__maf) - (uint8)rate, 0xFF) + rate;
                    igab_ivvt = lerp_u8_q5(tab_map_u8(ip_iga_tco_1_pl_ivvt__n__maf), v_401C8, v_s8_4020B);
                    }
                } else
                    igab_ivvt = tab_dmap_ww_u8(c_6C800, n_engine, ram_maf_iga);
            }
            iga_tia_tco = scale_centered_u8(tab_dmap_bb_u8((uint16)c_6C774, n_32, HI_BYTE(ram_maf_iga)), ov_fac_tia_tco);
            acc = igab_ivvt + CTR(iga_tia_tco);
            if (acc >= 0x8000)
                v_401C5 = 0;
            else if (acc > 0xFF)
                v_401C5 = 0xFF;
            else
                v_401C5 = acc;
            if (opst_part_load) {
                if (tq_limit_mode == 0) {
                    if (!b_FD32_7 && !b_FD32_14 && !map_grd_decreasing && (pvs_grd_above_iga_tra || map_grd_above_iga_tra)) {
                        b_FD32_7 = 1;
                        b_FD32_8 = 1;
                        v_401CD = tab_dcurve_b_u8_idx(c_6C798, n_32);
                        b_FD2E_14 = flag_clutch_pressed;
                    }
                } else {
                    iga_tra_knk = 0x80;
                    lv_tra_iga = 0;
                    ign_tq_red_req_b = 0;
                    ign_tq_red_req_a = 0;
                    b_FD32_8 = 0;
                    b_FD32_7 = 0;
                    b_FD32_14 = 0;
                    t_dly_iga_tra = 0;
                }
                if (v_401CD >= (1 << v_40425))
                    v_401CD -= 1 << v_40425;
                else
                    v_401CD = 0;
                if (b_FD32_7 && v_401CD == 0) {
                    lv_tra_iga = 1;
                    lim = scale_centered_u8(scale_centered_u8(tab_dmap_bb_u8((uint16)c_6C780, n_32, HI_BYTE(ram_maf_iga)), v_401BF), fac_iga_tra_gear);
                    if ((b_FD32_8 || (!b_FD32_14 && !map_grd_decreasing && (pvs_grd_above_iga_tra || map_grd_above_iga_tra))) && (uint8)lim < iga_tra_knk) {
                        if (b_FD32_8) {
                            b_FD32_8 = 0;
                            if (c_t_dly_iga_tra != 0) {
                                b_FD32_14 = 1;
                                t_dly_iga_tra = c_t_dly_iga_tra;
                            }
                        }
                        iga_tra_knk = lim;
                        iga_cycnr_tra_knk = tab_dcurve_b_u8_idx(c_6C7A0, n_32);
                        ign_tq_red_req_a = 1;
                    }
                }
                if (lv_tra_iga) {
                    if (n_engine < c_n_min_tra_cs && flag_clutch_pressed != b_FD2E_14) {
                        iga_tra_knk = 0x80;
                        lv_tra_iga = 0;
                        ign_tq_red_req_b = 0;
                        ign_tq_red_req_a = 0;
                        b_FD32_8 = 0;
                        b_FD32_7 = 0;
                        b_FD32_14 = 0;
                        t_dly_iga_tra = 0;
                    }
                    if (iga_cycnr_tra_knk == 0) {
                        iga_tra_knk = 0x80;
                        lv_tra_iga = 0;
                        ign_tq_red_req_b = 1;
                    } else {
                        if (iga_cycnr_tra_knk >= (1 << v_40425))
                            iga_cycnr_tra_knk -= 1 << v_40425;
                        else
                            iga_cycnr_tra_knk = 0;
                        acc += CTR(iga_tra_knk);
                    }
                }
                if (n_32 <= c_n_max_iga_cor_cam_dif && tco >= c_tco_min_iga_cor_cam_dif) {
                    acc += CTR(tab_dcurve_b_u8((uint16)c_6C7A8, (uint8)(BANK_A(0).cam_dif + 0x80)));
                    acc += CTR(tab_dcurve_b_u8((uint16)c_6C7B0, (uint8)(BANK_A(1).cam_dif + 0x80)));
                }
                acc += CTR(scale_centered_u8(tab_dmap_ww_u8(c_6C818, n_engine, maf), (uint16)tab_dmap_wb_u8(c_6C824, idle_tq_reserve, pq_turb_sys)));
            }
        } else {
            if (b_FD2C_3) {
                if (!flag_ac_clutch_on)
                    igab_ivvt = tab_dmap_wb_u8(c_6C848, n_engine, tco);
                else
                    igab_ivvt = tab_dmap_wb_u8(c_6C83C, n_engine, tco);
            } else
                igab_ivvt = tab_dmap_wb_u8(c_6C830, n_engine, tco);
            acc = igab_ivvt;
            v_401C5 = igab_ivvt;
        }

        }
        /* common corrections */
        if (idle_cs_targets_latched && !vanos_ex_timer_done) {
#if SW_GEN >= 430064
            b_FD32_15 = 1;
#endif
            iga_cs_is_ramp = sub_u16_sat(iga_cs_is_ramp, c_iga_lgrd_cs_is << v_40425);
            if (HI_BYTE(iga_cs_is_ramp) <= iga_cs_is_target) {
                HI_BYTE(iga_cs_is_ramp) = iga_cs_is_target;
                LO_BYTE(iga_cs_is_ramp) = 0;
            }
#if SW_GEN >= 430064
            v_4084A = c_708C0;
#endif
            iga_cs_is = mul_s16_shr8_sat(iga_cs_is_ramp + 0x8000, tab_dcurve_w_u8(c_6C70C, idle_rpm_err + 0x8000) << 1) + 0x8000;
#if SW_GEN >= 430064
        } else if (v_4084A == 0) {
            b_FD32_15 = 0;
#else
        } else {
#endif
            if (iga_cs_is_ramp < 0x8000) {
                iga_cs_is_ramp = add_u16_sat(iga_cs_is_ramp, cal_c_iga_lgrd_cs_is << v_40425);
                if (iga_cs_is_ramp > 0x8000) {
                    iga_cs_is = iga_cs_is_ramp = 0x8000;
                } else
                    iga_cs_is = mul_s16_shr8_sat(iga_cs_is_ramp + 0x8000, tab_dcurve_w_u8(c_6C70C, idle_rpm_err + 0x8000) << 1) + 0x8000;
            } else {
                iga_cs_is = iga_cs_is_ramp = 0x8000;
            }
        }
#if SW_GEN >= 430064   /* 430037: no v_4084A / x_E2C6 / v_40848 block */
        v_4084A = sub_u16_sat(v_4084A, TICK5);
        v_401DA = tab_dmap_bw_u8(c_6C89C, v_4040D, n_engine);
        if (v_401DA > HI_BYTE(x_E2C6))
            rate = c_706BE;
        else
            rate = c_706BC;
        x_E2C6 = slew_u16((uint16)v_401DA << 8, x_E2C6, rate);
        acc += CTR(HI_BYTE(x_E2C6));
#endif
#if SW_GEN >= 430055
        if (lv_dev_pste) {
            if (opst_idle)
                rate = tab_dmap_wb_u8(c_6C890, ang_pste + 0x8000, toil) << 8;
            else
                rate = 0x8000;
            v_40848 = slew_u16(rate, v_40848, c_iga_lgrd_pste << v_40425);
        } else
            v_40848 = 0x8000;
#endif
        lv_ch_act_iga = 0;
        if (opst_idle) {
            iga_ofs_max_is = (uint16)(iga_ch + ((uint16)iga_ch_2 - 0x80));
            if (iga_ch_3_vol < iga_ofs_max_is)
                iga_ofs_max_is = iga_ch_3_vol;
            if (iga_add_pste_vol < iga_ofs_max_is)
                iga_ofs_max_is = iga_add_pste_vol;
#if SW_GEN < 430055
            else if (iga_ofs_max_is < 0x80)
                lv_ch_act_iga = 1;
#endif
#if SW_GEN >= 430055
            if (v_vol_4083F < iga_ofs_max_is)
                iga_ofs_max_is = v_vol_4083F;
            else if (iga_ofs_max_is < 0x80)
                lv_ch_act_iga = 1;
#endif
            acc += CTR(iga_ofs_max_is);
        } else {
            iga_ofs_max_is = 0x80;
            if (vanos_in_timer_done && !pvs_at_full_load_threshold && iga_ch < 0x80) {
                acc += CTR(iga_ch);
                lv_ch_act_iga = 1;
            }
            if (vanos_ex_timer_done && iga_ch_2 < 0x80) {
                acc += CTR(iga_ch_2);
                lv_ch_act_iga = 1;
            }
            if (flag_iga_overrun_act && iga_ch_3 < 0x80) {
                acc += CTR(iga_ch_3_vol);
                lv_ch_act_iga = 1;
            }
            acc += CTR(v_4083F);
        }

        if (opst_overrun || opst_puc) {
            if (!b_FD2C_4 || b_FD30_3) {
                if (!ign_ramp_init_flag) {
                    step = div_frac_u16_sat(TICK5, iga_ramp_decay_tmr);
                    lim = (uint16)igab_ivvt << 8;
                    if (lim < iga_ramp_filt && iga_ramp_decay_tmr > 0) {
                        iga_ramp_filt = sub_u16_sat(iga_ramp_filt, mulfrac_u16(iga_ramp_filt - lim, step));
                        acc = x_u8_E2B3;
                        if (acc <= igab_ivvt)
                            acc = igab_ivvt;
                        iga_trim_blend = 0x8000 - mulfrac_u16(0x8000 - iga_trim_blend, 0xFFFF - step);
                    } else if (b_FD2C_5) {
                        iga_ramp_filt = add_u16_sat(iga_ramp_filt, mulfrac_u16(lim - iga_ramp_filt, step));
                        acc = x_u8_E2B3;
                        if (acc >= igab_ivvt) {
                            acc = igab_ivvt;
                            b_FD2C_5 = 0;
                        }
                        iga_trim_blend = 0x8000 - mulfrac_u16(0x8000 - iga_trim_blend, 0xFFFF - step);
                    } else if (b_FD2C_6) {
                        step = tab_curve_near_u16(c_6C76C, (uint8)(eng_rpm_accel + 0x80));
                        iga_ramp_filt = add_u16_sat(iga_ramp_filt, step);
                        acc = x_u8_E2B3;
                        if (acc >= igab_ivvt) {
                            acc = igab_ivvt;
                            b_FD2C_6 = 0;
                        }
                        iga_trim_blend = 0x8000 - sub_u16_sat(0x8000 - iga_trim_blend,
                            muldiv_u16_sat(step, 0x80 - HI_BYTE(iga_trim_blend), sub_s16_sat_pos(igab_ivvt, acc - 0x3F)));
                    } else {
                        acc = igab_ivvt;
                        iga_ramp_filt = (uint16)igab_ivvt << 8;
                        if (!b_FD98_10)
                            iga_trim_blend = 0x8000;
                    }
                    if (b_FD2C_3 && HI_BYTE(iga_ramp_lim) <= igab_ivvt && iga_ramp_decay_tmr == 0)
                        b_FD30_2 = 1;
                } else {
                    lim = iga_ch + CTR(iga_ch_2) + CTR(iga_ch_3);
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
                if ((iga_ramp_filt = sub_u16_sat(iga_ramp_filt, iga_lgrd_max_puc << v_40425)) <= iga_max_puc_target) {
                    iga_ramp_filt = iga_max_puc_target;
#if SW_GEN < 430055
                    if (!b_FD2E_13)
#endif
                    b_FD30_3 = 1;
                    b_FD30_2 = b_FD2C_3;
                }
                acc = x_u8_E2B3;
                iga_trim_blend = 0x8000 - sub_u16_sat(0x8000 - iga_trim_blend, iga_puc_blend_step);
            }
        } else {
            lim = iga_ch + CTR(iga_ch_2) + CTR(iga_ch_3);
            if (lim >= 0x8000)
                lim = 0;
            else if (lim > 0x80)
                lim = 0x80;
            if (ign_ramp_hold_flag || b_FD30_0) {
                if (HI_BYTE(iga_ramp_lim) >= iga_tot_ofs) {
                    iga_ch_ofs_vol = add_u8_sat((uint8)lim, (uint8)(HI_BYTE(iga_ramp_lim) - iga_tot_ofs));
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

#if SW_GEN >= 430055
        if (!opst_idle) {
            if (b_FD2E_12) {
                rate = HI_BYTE(iga_trim_blend) + CTR(v_4083F) + CTR(iga_add_pste);
                if (HI_BYTE(x_E2AA) < rate) {
                    x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (rate << 8) - x_E2AA, absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                    if (HI_BYTE(x_E2AA) >= rate) {
                        HI_BYTE(x_E2AA) = rate;
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                } else {
                    x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (uint16)x_E2AA - (rate << 8), absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                    if (HI_BYTE(x_E2AA) <= rate) {
                        HI_BYTE(x_E2AA) = rate;
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                }
            } else {
                { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(v_4083F) + CTR(iga_add_pste); HI_BYTE(x_E2AA) = w; }
                LO_BYTE(x_E2AA) = 0;
            }
        } else if (b_FD2E_12) {
            if (HI_BYTE(x_E2AA) < iga_ofs_max_is) {
                x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    ((uint16)iga_ofs_max_is << 8) - x_E2AA, absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                if (HI_BYTE(x_E2AA) >= iga_ofs_max_is) {
                    HI_BYTE(x_E2AA) = iga_ofs_max_is;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            } else {
                x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    (uint16)x_E2AA - ((uint16)iga_ofs_max_is << 8), absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                if (HI_BYTE(x_E2AA) <= iga_ofs_max_is) {
                    HI_BYTE(x_E2AA) = iga_ofs_max_is;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            }
#else
        if (!opst_idle) {
            if (b_FD2E_12) {
                
                if (x_u8_E2AB < (HI_BYTE(iga_trim_blend) + CTR(iga_add_pste))) {
                    x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        ((uint16)(HI_BYTE(iga_trim_blend) + CTR(iga_add_pste)) << 8) - x_E2AA, absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                    if (x_u8_E2AB >= (HI_BYTE(iga_trim_blend) + CTR(iga_add_pste))) {
                        { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(iga_add_pste); x_u8_E2AB = w; }
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                } else {
                    x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                        (uint16)x_E2AA - ((uint16)(HI_BYTE(iga_trim_blend) + CTR(iga_add_pste)) << 8), absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                    if (x_u8_E2AB <= (HI_BYTE(iga_trim_blend) + CTR(iga_add_pste))) {
                        { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(iga_add_pste); x_u8_E2AB = w; }
                        LO_BYTE(x_E2AA) = 0;
                        b_FD2E_12 = 0;
                    }
                }
            } else {
                { uint16 w; w = HI_BYTE(iga_trim_blend) + CTR(iga_add_pste); x_u8_E2AB = w; }
                LO_BYTE(x_E2AA) = 0;
            }
        } else if (b_FD2E_12) {
            if (x_u8_E2AB < iga_ofs_max_is) {
                x_E2AA = add_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    ((uint16)iga_ofs_max_is << 8) - x_E2AA, absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                if (x_vol_E2AB >= iga_ofs_max_is) {
                    x_u8_E2AB = iga_ofs_max_is;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            } else {
                x_E2AA = sub_u16_sat(x_E2AA, muldiv_u16_sat(absdiff_u16(iga_ramp_lim, lim),
                    (uint16)x_E2AA - ((uint16)iga_ofs_max_is << 8), absdiff_u16((uint16)iga_tot_ofs << 8, iga_ramp_lim)));
                if (x_vol_E2AB <= iga_ofs_max_is) {
                    x_u8_E2AB = iga_ofs_max_is;
                    LO_BYTE(x_E2AA) = 0;
                    b_FD2E_12 = 0;
                }
            }
#endif
        } else {
            HI_BYTE(x_E2AA) = iga_ofs_max_is;
            LO_BYTE(x_E2AA) = 0;
        }

        if (acc >= 0x8000)
            acc = 0;
        else if (acc > 0xFF)
            acc = 0xFF;
        iga_tot_ofs = acc;
    }

    acc = (uint16)iga_tot_ofs << 8;
    if (ign_tq_red_req_b) {
        step = tab_dcurve_b_u16_idx(c_6C75C, n_32);
        x_E2C8 = add_u16_sat(x_E2C8, step);
        if (acc < x_E2C8) {
            x_E2C8 = acc;
            b_FD32_7 = 0;
        }
    } else if (ign_tq_red_req_a) {
        step = tab_dcurve_b_u16_idx(c_6C764, n_32);
        x_E2C8 = sub_u16_sat(x_E2C8, step);
        if (acc > x_E2C8)
            x_E2C8 = acc;
    } else
        x_E2C8 = acc;

    if (opst_start || b_FD2C_4 || b_FD30_2 || b_FD30_6 || b_FD36_8
        || (isa_pwm_ctrl_active && !ign_ramp_hold_flag)
#if SW_GEN >= 430055
        || !lv_iscl
#else
        || lv_iscl
#endif
        || lv_tqr_iga_act || b_FD2C_6
        || (tq_limit_mode == 2 && opst_part_load)) {
        lim = acc;
        ign_tq_red_req_b = 0;
        ign_tq_red_req_a = 0;
        ign_ramp_hold_flag = 0;
        ign_ramp_en_flag = 0;
        iga_ramp_lim_active = 0;
    } else if ((uint8)iga_ramp_lim_active == 1 && iga_ramp_lim <= x_E2C8) {
        t_iga_inc_aj_resi = sub_u16_sat(t_iga_inc_aj_resi, cyl_period_ticks[cyl_idx_cur] >> 3);
        lim = add_u16_sat(iga_ramp_lim, mulfrac_u16(sub_u16_sat(acc, iga_ramp_lim),
            div_frac_u16_sat(cyl_period_ticks[cyl_idx_cur] >> 3, t_iga_inc_aj_resi)));
        if (lim > x_E2C8)
            lim = x_E2C8;
        if (t_iga_inc_aj_resi == 0 || (lim >> 8) >= (acc >> 8)) {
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
        lim = (uint16)ov_igab_adc << 8;
        ign_tq_red_req_b = 0;
        ign_tq_red_req_a = 0;
        ign_ramp_hold_flag = 0;
        iga_ramp_lim_active = 0;
    } else if (ign_ramp_en_flag) {
        if (acc < iga_ramp_lim) {
            lim = sub_u16_sat(iga_ramp_lim, c_iga_lgrd_1);
            if (lim <= acc) {
                lim = acc;
                ign_ramp_en_flag = 0;
            }
        } else {
            lim = add_u16_sat(iga_ramp_lim, c_iga_lgrd_1);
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
            v_40842 = tab_curve_near_u16(c_6C754, n_32);
            lim = add_u16_sat(iga_ramp_lim, v_40842);
        } else {
            v_40842 = tab_curve_near_u16(c_6C76C, (uint8)(eng_rpm_accel + 0x80));
            lim = add_u16_sat(iga_ramp_lim, v_40842);
        }
        if (lim > acc || (isa_pwm_ctrl_active && (vehicle_speed_u8 == 0 || flag_clutch_pressed || (cfg_trans_auto && !flag_at_in_gear)))
#if SW_GEN >= 430055
            || !pvs_grd_below_bol_or_falling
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
        if (maf_high_byte >= cal_c_iga_maf_lgrd)
            rate = c_iga_lgrd_3;
        else if (n_engine >= c_iga_n_lgrd)
            rate = c_iga_lgrd_2;
        else
            rate = c_iga_lgrd_1;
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
        if (b_FD98_13 && pvs_grd_below_bol_or_falling && tq_limit_mode != 2) {
            step = (uint16)add_u8_s16_sat(igab_ivvt, (sint8)(tab_dmap_bb_u8((uint16)c_6C78C, n_32, tco) - 0x80)) << 8;
            ign_ramp_hold_flag = 1;
            if (step < lim)
                lim = step;
        } else if (b_FD98_7 || b_FD98_11)
            b_FD30_0 = 1;
        if (lv_aj_act && tq_limit_mode == 0) {
            step = (uint16)add_u8_s16_sat(igab_ivvt, (sint16)iga_aj_cor_s8) << 8;
            if (step < lim)
                lim = step;
        }
    }
    iga_ramp_lim = lim;
    iga_end_mw_knk = sub_u8_sat(HI_BYTE(iga_ramp_lim), (uint8)(0x80 - iga_mv_knk));
    if ((opst_overrun || opst_puc) && !b_FD2A_15) {
        iga_ramp_decay_tmr = sub_u16_sat(iga_ramp_decay_tmr, cyl_period_ticks[cyl_idx_cur] >> 5);
        if (iga_ramp_decay_tmr == 0)
            b_FD30_6 = 0;
    }
    if (flt_crank_sensor && v_40926 < 0x8000) {
        x_vol_E2B4 = sub_u16_sat(iga_ramp_lim, 0x8000 - v_vol_40926);
        v_vol_40926 = v_vol_40926 + c_iga_crk_diag_inc;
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
    iga_tia_tco_is = scale_centered_u8(tab_map_u8(ip_iga_maf_n_is__n__maf), fac_tia_tco_is);
    tab_axis_x_u8(ldp_n_32__iga_maf_n_toil_is, n_32);
    tab_axis_y_u8(ldp_maf__iga_maf_n_toil_is, maf_iga);
    iga_toil_is_correction = scale_centered_u8(tab_map_u8(ip_iga_maf_n_toil_is__n__maf), fac_toil_facron);
    tab_axis_x_u8(ldpm_n_32_12, n_32);
    tab_axis_y_u8(ldpm_maf_14, maf_hi8);
    iga_knk_diag_correction = scale_centered_u8(tab_map_u8(ip_iga_maf_n_knk_diag__n__maf), fac_knk_diag);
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
                iga_max_puc_target = iga_mv_both_banks + (tab_curve_u8(ip_iga_max_puc__n) - OFS8_ZERO);
                NEG0_SHL8(iga_max_puc_target);
                if (flag_ac_clutch_on)
                    iga_lgrd_max_puc = tab_curve_u8(ip_iga_lgrd_max_puc_accin__n) << 8;
                else
                    iga_lgrd_max_puc = tab_curve_u8(ip_iga_lgrd_max_puc__n) << 8;
                iga_puc_blend_step = muldiv_u16_sat(iga_lgrd_max_puc, OFS16_ZERO - iga_trim_blend, OFS16_ZERO - iga_max_puc_target);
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
            iga_max_puc_target = 0;
            iga_lgrd_max_puc = 0;
            iga_puc_blend_step = 0;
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
#if SW_GEN >= 430055   /* 430037: no b_FD2A_15 request here */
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
        iga_ramp_filt = iga_mv_both_banks + (tab_curve_u8(ip_iga_min_puc__n) - OFS8_ZERO);
    } else
        iga_ramp_filt = iga_mv_both_banks;
    NEG0_SHL8(iga_ramp_filt);
    b_FD30_6 = 1;
}

/* ign_coil_v_check: immobilizer: start-up timeout, set the release bits and collect the fault bytes */
#if SW_GEN >= 430055   /* no counterpart in 430037 */
void ign_coil_v_check(void) /* 430069: 0x2DB9E; name inferred */
{
    if (v_401DB < 10) {
        v_401DB++;
#if SW_VARIANT_70
        if ((uint16)0 >= c_v_var_ign_coil_pc) {
#else
        if ((ADC_VALUE(x_E54A)) >= c_v_var_ign_coil_pc) {
#endif
            v_401DC++;
            if (v_401DC >= 7) {
                lv_ign_coil = 1;
                v_401D8 = 2;
                fcut_all_req_ign = 0;
                fcut_cyl1_active = or3(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_km);
                fcut_cyl2_active = or3(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_km);
                fcut_cyl3_active = or3(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_km);
                fcut_cyl4_active = or3(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_km);
                fcut_cyl5_active = or3(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_km);
                fcut_cyl6_active = or3(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_km);
                fcut_req_ign_coil = 0;
#if SW_GEN >= 430055
                cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
                cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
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
#if SW_GEN >= 430055
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
    }
}
#endif

void knk_ron_ad(void) /* 430069: 0x35B78; name inferred */
{
    uint16 i;
    knk_pwm = 0x8000;
    tab_axis_x_u8(ldpm_n_32_12, n_32);
    nl_fac_mmv = (uint16)tab_curve_u8(ip_nl_sp__n) << 8;
    n_knk = n_32;
    maf_knk = maf_hi8;
    cycnr_ad_adc_knk = c_cycnr_ad_adc_knk;
    cycnr_ad_rtd_knk = c_cycnr_ad_rtd_knk;
    iga_mv_knk = knk_ron_adapt_idx = 0x80;
    knk_ad_initial_reads_left = 6;
    tab_axis_x_u8_idx(ldpm_n_32_8, n_knk);
    tab_axis_y_u8_idx(ldpm_maf_5, maf_knk);
    for (i = 0; i < 6; i++) {
        nl_by_firing_order[i] = nl_fac_mmv;
        iga_knk_by_firing_order_u8[i] = 0x80;
        iga_inc_knk_remainder[i] = 0;
        knk_ad_cell_by_cyl[i] = 0;
        i_FC45[i] = tab_map_u8_idx(c_6CAB4[i]);
        i_FC3F[i] = tab_map_u8_idx(c_6CACC[i]);
    }
    if (tco < c_tco_fac_ron_min)
        fac_ron_ad = mul_u16_shr8_sat_b(fac_ron_ad, (uint16)c_fac_ron_ad_cold << 1);
    else if (tco > c_tco_fac_ron_max)
        fac_ron_ad = mul_u16_shr8_sat_b(fac_ron_ad, (uint16)c_fac_ron_ad_hot << 1);
}


/* Declarations for ign_angle_main_calc (430069: 0x35C84-0x369D9; 430037: f37_38D2E 0x38D2E-0x399C9) */
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 tco; /* 430069: 0x40433 */
extern uint8 v_401C5;
extern uint8 iga_knk_lih; /* 430069: 0x403C2 */
extern uint8 iga_dec_knk_1; /* 430069: 0x403C0 */
extern uint8 iga_dec_knk_2; /* 430069: 0x403C1 */
extern uint8 iga_knk_floor; /* 430069: 0x403D6 */
extern uint8 knk_load_transient_cycles; /* 430069: 0x4021C */
extern uint8 knk_ad_cell; /* 430069: 0x403BF */
extern uint8 knk_ad_min_rpm_idx_at; /* 430069: 0x403A1 */
extern uint8 knk_ad_back_span; /* 430069: 0x403C9 */
extern uint8 diag_stat_knk; /* 430069: 0x403D8 */
extern uint8 v_40974, v_40AE2;
extern uint8 knk_rpm_transient_cycles; /* 430069: 0x403D7 */
extern uint8 iga_knk_ad_floor; /* 430069: 0x403D2 */
extern sint8 v_s8_400E1, v_s8_400E2, v_s8_400E3, v_s8_400E4, v_s8_400E5, v_s8_400E6;
extern uint8 x_E305;
extern uint8 iga_asr; /* 430069: 0x40020 */
extern uint8 iga_dif_1; /* 430069: 0x4021D */
extern uint8 iga_dif_2; /* 430069: 0x4021E */
extern uint8 v_40021;
extern uint8 iga_optm_tco_2; /* 430069: 0x40022 */
extern uint8 iga_1___6; /* 430069: 0x403B5 */
extern uint8 v_40438;
extern uint8 v_u8_arr_403A2[6], i_u8_arr_FBAB[6];
extern uint8 v_40221[384], i_arr_FC39[6];
extern uint8 knk_ad_back_span_by_cyl[6]; /* 430069: 0x403CA */
extern uint8 iga_1; /* 430069: 0xFBAB */
extern uint8 iga_5; /* 430069: 0xFBAC */
extern uint8 iga_3; /* 430069: 0xFBAD */
extern uint8 iga_6; /* 430069: 0xFBAE */
extern uint8 iga_2; /* 430069: 0xFBAF */
extern uint8 iga_4; /* 430069: 0xFBB0 */
extern uint8 i_FB6C, x_E2B5;
extern volatile uint8 iga_ch_ofs; /* 430069: 0xE2A9 */
extern volatile uint8 x_E33B;
extern uint16 fac_ron_ad; /* 430069: 0xE304 */
extern uint16 x_u16_arr_E2F8[6];
extern const uint32 c_6CAE4[6];
extern const uint16 c_nl_crlc; /* 430069: 0x707C8 */
extern const uint16 c_nl_crlc_tra; /* 430069: 0x707CA */
extern const uint16 c_nl_max; /* 430069: 0x707CC */
extern const uint16 c_nl_min; /* 430069: 0x707CE */
extern const uint16 c_iga_lgrd_3; /* 430069: 0x706AE */
extern const uint16 c_6CA9C[6], c_6CAA8[6], c_6CA84[6], c_6CA90[6], c_6CA78[6];
extern const uint8 c_6CA72[6], c_6CAFC[];
extern const uint8 c_n_iga_hys_knk; /* 430069: 0x70BEB */
extern const uint8 c_maf_iga_hys_knk; /* 430069: 0x70BC9 */
extern const uint8 c_maf_min_is_knk; /* 430069: 0x70BD3 */
extern const uint8 c_deac_fct; /* 430069: 0x70B46 */
extern const uint8 c_n_min_knk_diag; /* 430069: 0x70C15 */
extern const uint8 c_iga_knk_ad_max_ron; /* 430069: 0x70B9D */
extern const uint8 c_iga_knk_ad_max; /* 430069: 0x70B9C */
extern const uint8 c_fac_tra_knk; /* 430069: 0x70B8D */
extern const uint8 c_iga_knk_dif_max_min; /* 430069: 0x70B9E */
extern const uint8 c_cam_dif_ad_max_knk; /* 430069: 0x70B01 */
extern const uint8 c_iga_ad_dif_max; /* 430069: 0x70B98 */
extern const uint8 c_tco_ad_min_knk; /* 430069: 0x70CD7 */
extern const uint8 c_iga_sas; /* 430069: 0x70BA5 */
extern const uint8 c_iga_dif_max_er; /* 430069: 0x70B9A */
extern const uint8 c_iga_dif_cycnr_er; /* 430069: 0x70B99 */
extern const uint8 c_cycnr_fac_ron; /* 430069: 0x70B41 */
extern bit b_FD9E_2, b_FDB8_12, b_FDB8_13;
extern bit b_FD7C_2, b_FD9E_13, b_FD44_10;
extern bit b_FD9E_8, b_FD3A_15;
extern bit b_FD9E_10, b_FD9E_11;
extern bit b_FD16_8, b_FD3A_11, b_FD3A_12;
#if SW_GEN < 430055
extern uint8 tab_curve_u8_idx_v37(uint32 p);
#endif
extern uint16 mul_u16_shr10_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);

/* ign_angle_main_calc: 430069 0x35C84-0x369D9; 430037 f37_38D2E 0x38D2E-0x399C9 */
void ign_angle_main_calc(void) /* 430069: 0x35C84 */
{
    uint16 t, c, v, d;

    if (!b_FD48_0) {
        if (n_32 > n_knk) {
            d = n_32;
            d -= n_knk;
        }
        else
            d = n_knk - n_32;
        if ((uint8)d >= c_n_iga_hys_knk)
            n_knk = n_32;
        if (maf_high_byte > maf_knk) {
            d = maf_high_byte;
            d -= maf_knk;
        }
        else
            d = maf_knk - (uint16)maf_high_byte;
        if ((uint8)d >= c_maf_iga_hys_knk)
            maf_knk = maf_high_byte;
        tab_axis_x_u8(ldpm_n_32_12, n_32);
        tab_axis_y_u8(ldpm_tco_24, tco);
        if (knk_ad_ee_loaded)
            d = tab_map_u8(ip_maf_min_knk_ron__n__tco);
        else
            d = tab_map_u8(ip_maf_min_knk__n__tco);
        if (opst_idle && c_maf_min_is_knk > d)
            d = c_maf_min_is_knk;
        if ((uint8)d <= maf_knk && !opst_start && !opst_stop) {
            lv_knk_act = 1;
            if (!b_FDB8_12 && !b_FDB8_13 && (!b_FD7C_1 || c_deac_fct == 2) && !b_FD7C_2 && !b_FDBA_0 && !b_FDAC_10)
                lv_knk_lih = 0;
            else
                lv_knk_lih = 1;
            tab_axis_x_u8_idx(0x001D0076, n_knk);
            iga_dec_knk_1 = tab_curve_u8_idx(id_iga_dec_knk_1__n);
            iga_dec_knk_2 = tab_curve_u8_idx(id_iga_dec_knk_2__n);
            tab_axis_x_u8(ldpm_n_32_12, n_32);
            tab_axis_y_u8(ldpm_maf_14, maf_high_byte);
            if (knk_ad_ee_loaded)
                d = tab_map_u8(ip_iga_knk_diag_ron__n__maf) + ((uint16)iga_knk_diag_correction - 0x80);
            else
                d = tab_map_u8(ip_iga_knk_diag__n__maf) + ((uint16)iga_knk_diag_correction - 0x80);
            if (d >= 0x8000)
                iga_knk_lih = 0;
            else if (d > 0xFF)
                iga_knk_lih = 0xFF;
            else
                iga_knk_lih = d;
            d = -sub_u8_sat(v_401C5, iga_knk_lih);
            d += 0x80;
            d += 0x80 - (uint16)iga_ch_ofs;
            if (d > 0x80)
                iga_knk_floor = 0x80;
            else
                iga_knk_floor = d;
        } else {
            lv_knk_act = 0;
            lv_knk_lih = 0;
        }
    }
    c = v_40086;
    if (pvs_grd_above_tra_knk || map_grd_above_tra_knk) {
        tab_axis_x_u8_idx(0x001D0071, n_32);
        knk_load_transient_cycles = tab_curve_u8_idx(id_fac_tra_n_cycnr_knk);
    }
    tab_axis_x_u8(0x001D000B, n_32);
    tab_axis_y_u8(ldpm_maf_5, maf_high_byte);
    t = tab_map_u8(c_6CAE4[c]);
    tab_axis_x_u8_idx(0x001D000B, n_knk);
    tab_axis_y_u8_idx(ldpm_maf_5, maf_knk);
    /* Each cylinder has 64 cells with four load columns per speed row.
     * Below the automatic gearbox threshold the same correction is
     * written back along this column through the lower speed rows. */
    knk_ad_cell = (i_FB6B << 2) + i_FB6C;
    if (i_FB6B < knk_ad_min_rpm_idx_at)
        knk_ad_back_span = i_FB6B << 2;
    else
        knk_ad_back_span = 0;
    i_FC45[v_40085] = tab_map_u8_idx(c_6CAB4[v_40085]);
    i_FC3F[v_40085] = tab_map_u8_idx(c_6CACC[v_40085]);
    /* Speed and load transients independently select the transient noise
     * filter and inhibit writes to the learned ignition map. */
    if (knk_rpm_transient_cycles != 0) {
        knk_rpm_transient_cycles--;
        d = c_nl_crlc_tra;
    } else {
        if (eng_rpm_accel < 0)
            d = -eng_rpm_accel;
        else
            d = eng_rpm_accel;
        if ((uint8)d >= tab_curve_u8_idx(id_n_grd_max_knk__n)) {
            lv_n_dyn = 1;
            knk_rpm_transient_cycles = tab_curve_u8_idx(id_cycnr_n_grd_tra_knk__n);
            d = c_nl_crlc_tra;
        } else {
            lv_n_dyn = 0;
            d = c_nl_crlc;
        }
    }
    if (knk_load_transient_cycles != 0) {
        lv_tra_knk = 1;
        knk_load_transient_cycles--;
        d = c_nl_crlc_tra;
    } else
        lv_tra_knk = 0;
    d = lerp_u16(nl_by_firing_order[c], (uint16)knks_by_firing_order[c] << 8, d);
    if (d > c_nl_max)
        d = c_nl_max;
    if (d < c_nl_min) {
        d = c_nl_min;
        if (n_32 > c_n_min_knk_diag && lv_knk_act && !b_FD7C_2 && !b_FD7C_1)
            diag_stat_knk |= c_6CA9C[c];
        else
            diag_stat_knk &= c_6CAA8[c];
    } else
        diag_stat_knk &= c_6CAA8[c];
    nl_by_firing_order[c] = d;
    if (knk_ad_ee_loaded)
        iga_knk_ad_floor = c_iga_knk_ad_max_ron;
    else
        iga_knk_ad_floor = c_iga_knk_ad_max;
    if (lv_knk_act) {
        if (!lv_knk_lih) {
            #if SW_GEN >= 430055
            d = add_u16_s16_sat(d, (sint16)(sint8)tab_curve_u8_idx(id_add_knk__n) << 8);
#else
            d = add_u16_s16_sat(d, (sint16)(sint8)tab_curve_u8_idx_v37(0x001E0FE3) << 8);
#endif
            if (lv_tra_knk)
                d = mul_u16_shr10_sat(d, (uint16)c_fac_tra_knk * t) >> 8;
            else
                d = mul_u16_shr13_sat(d, t << 8) >> 8;
            if (knk_ad_initial_reads_left == 0)
                v = iga_knk_by_firing_order_u8[c];
            else {
                v = iga_ad_0__n__maf[knk_ad_cell + c * 64];
                knk_ad_cell_by_cyl[c] = knk_ad_cell;
                knk_ad_back_span_by_cyl[c] = knk_ad_back_span;
                knk_ad_initial_reads_left--;
            }
            if (knks_by_firing_order[c] >= d) {
                v_40C1E |= c_6CA84[c];
                v_40C1E |= c_6CA72[c];
                if (knks_by_firing_order[c] > mul_u16_q15_sat(d, (uint16)v_40438 << 8))
                    v = add_u16_s16_sat(v, iga_dec_knk_2);
                else
                    v = add_u16_s16_sat(v, iga_dec_knk_1);
            } else {
                v_40C1E &= c_6CA90[c];
                if (!lv_tra_iga && !lv_tqr_iga_act) {
                    d = iga_inc_knk_remainder[c] + tab_curve_u16_idx(id_iga_inc_knk__n);
                    iga_inc_knk_remainder[c] = d;
                    v += d >> 8;
                    if (v > 0x80) {
                        v = 0x80;
                        v_40C1E &= c_6CA78[c];
                    }
                }
            }
            if ((uint8)v < iga_knk_floor)
                v = iga_knk_floor;
            if ((uint8)v > knk_ron_adapt_idx) {
                if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_iga_knk_dif_max_min)
                    v = knk_ron_adapt_idx + c_iga_knk_dif_max_min;
            } else if ((uint8)(knk_ron_adapt_idx - (uint8)v) > c_iga_knk_dif_max_min)
                v = knk_ron_adapt_idx - c_iga_knk_dif_max_min;
            if (b_FDB8_12 || b_FDB8_13 || opst_idle || opst_start || lv_tra_knk || lv_n_dyn ||
                flt_tps_plaus || flt_maf_sensor || flt_tco_plaus || flt_tia_plaus || lv_tqr_iga_act ||
                flt_vanos_any || flt_crank_sensor || flt_crank_cam_sync || flt_misfire_cyl1 || flt_misfire_cyl2 || flt_misfire_cyl3 ||
                flt_misfire_cyl4 || flt_misfire_cyl5 || flt_misfire_cyl6 || b_FDB6_14 || b_FDB6_15 || b_FDB8_0 ||
                b_FDB8_1 || b_FDB8_2 || b_FDB8_3 || lv_mis_a_state ||
                (vanos_in_timer_done && !pvs_at_full_load_threshold) || vanos_ex_timer_done || flag_iga_overrun_act || c_deac_fct == 0 ||
                flt_o2_heat_up_b1 || b_FDB4_5 || flt_o2_heat_up_b2 || b_FDB4_7 || vanos_bank_a_state == 3 ||
                v_40974 > c_cam_dif_ad_max_knk || v_40AE2 > c_cam_dif_ad_max_knk || lv_aj_act || iga_ramp_lim_active) {
                knk_ad_circuit_1 = 0;
                knk_ad_ron = 0;
            } else {
                if (tab_curve_u8_idx(id_maf_min_knk_ad__n) > maf_high_byte)
                    knk_ad_circuit_1 = 0;
                else {
                    knk_ad_circuit_1 = 1;
                    if (knk_ad_back_span_by_cyl[c] == 0) {
                        if ((uint8)v < iga_knk_ad_floor)
                            iga_ad_0__n__maf[knk_ad_cell_by_cyl[c] + (c << 6)] = iga_knk_ad_floor;
                        else
                            iga_ad_0__n__maf[knk_ad_cell_by_cyl[c] + (c << 6)] = v;
                    } else {
                        for (d = 0; d <= knk_ad_back_span_by_cyl[c]; d += 4) {
                            if ((uint8)v < iga_knk_ad_floor)
                                iga_ad_0__n__maf[(knk_ad_cell_by_cyl[c] - d) + (c << 6)] = iga_knk_ad_floor;
                            else
                                iga_ad_0__n__maf[(knk_ad_cell_by_cyl[c] - d) + (c << 6)] = v;
                        }
                    }
                }
                if (tab_curve_u8_idx(id_maf_min_knk_ad_2__n) > maf_high_byte || tco <= c_tco_ad_min_knk)
                    knk_ad_ron = 0;
                else
                    knk_ad_ron = 1;
            }
            if (knk_ad_cell_by_cyl[c] != knk_ad_cell) {
                d = iga_ad_0__n__maf[knk_ad_cell + c * 64];
                if (absdiff_u16(d, v) > c_iga_ad_dif_max) {
                    if (d > v)
                        v += c_iga_ad_dif_max;
                    else
                        v -= c_iga_ad_dif_max;
                    if ((uint8)v < iga_knk_floor)
                        v = iga_knk_floor;
                    if ((uint8)v > knk_ron_adapt_idx) {
                        if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_iga_knk_dif_max_min)
                            v = knk_ron_adapt_idx + c_iga_knk_dif_max_min;
                    } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_iga_knk_dif_max_min)
                        v = knk_ron_adapt_idx - c_iga_knk_dif_max_min;
                    if (knk_ad_circuit_1) {
                        if (knk_ad_back_span == 0) {
                            if ((uint8)v < iga_knk_ad_floor)
                                iga_ad_0__n__maf[knk_ad_cell + c * 64] = iga_knk_ad_floor;
                            else
                                iga_ad_0__n__maf[knk_ad_cell + c * 64] = v;
                        } else {
                            for (d = 0; d <= knk_ad_back_span; d += 4) {
                                if ((uint8)v < iga_knk_ad_floor)
                                    iga_ad_0__n__maf[(knk_ad_cell - d) + (c << 6)] = iga_knk_ad_floor;
                                else
                                    iga_ad_0__n__maf[(knk_ad_cell - d) + (c << 6)] = v;
                            }
                        }
                    }
                } else {
                    v = d;
                    if ((uint8)d < iga_knk_floor)
                        v = iga_knk_floor;
                    if ((uint8)v > knk_ron_adapt_idx) {
                        if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_iga_knk_dif_max_min)
                            v = knk_ron_adapt_idx + c_iga_knk_dif_max_min;
                    } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_iga_knk_dif_max_min)
                        v = knk_ron_adapt_idx - c_iga_knk_dif_max_min;
                }
                knk_ad_cell_by_cyl[c] = knk_ad_cell;
                knk_ad_back_span_by_cyl[c] = knk_ad_back_span;
            }
        } else {
            if ((uint8)(v = add_u16_s16_sat(iga_knk_by_firing_order_u8[c], iga_dec_knk_1)) < iga_knk_floor)
                v = iga_knk_floor;
            if ((uint16)(uint8)v > (uint16)knk_ron_adapt_idx) {
                if ((sint16)((uint8)v - knk_ron_adapt_idx) > (sint16)c_iga_knk_dif_max_min)
                    v = knk_ron_adapt_idx + c_iga_knk_dif_max_min;
            } else if ((sint16)(knk_ron_adapt_idx - (uint8)v) > (sint16)c_iga_knk_dif_max_min)
                v = knk_ron_adapt_idx - c_iga_knk_dif_max_min;
            knk_ad_circuit_1 = 0;
            v_40C1E |= c_6CA72[c];
        }
        iga_knk_by_firing_order_u8[c] = v;
    } else {
        d = iga_knk_by_firing_order_u8[c];
        v = iga_inc_knk_remainder[c] + c_iga_lgrd_3;
        iga_inc_knk_remainder[c] = v;
        d += v >> 8;
        if (d > 0x80) {
            d = 0x80;
            v_40C1E &= c_6CA78[c];
            iga_inc_knk_remainder[c] = 0;
        }
        if ((uint8)d > iga_mv_knk) {
            if ((sint16)((uint8)d - iga_mv_knk) > (sint16)c_iga_knk_dif_max_min)
                d = iga_mv_knk + c_iga_knk_dif_max_min;
        } else if ((sint16)(iga_mv_knk - (uint8)d) > (sint16)c_iga_knk_dif_max_min)
            d = iga_mv_knk - c_iga_knk_dif_max_min;
        if (d > 0x80)
            d = 0x80;
        knk_ad_circuit_1 = 0;
        knk_ad_ron = 0;
        v_40C1E &= c_6CA90[c];
        iga_knk_by_firing_order_u8[c] = d;
    }

    if (!opst_overrun && !opst_puc) {
        iga_1 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[0] - 0x80), iga_as_0_s8));
        iga_5 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[1] - 0x80), iga_as_1_s8));
        iga_3 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[2] - 0x80), iga_as_2_s8));
        iga_6 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[3] - 0x80), iga_as_3_s8));
        iga_2 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[4] - 0x80), iga_as_4_s8));
        iga_4 = ~add_u8_s16_sat(x_E2B5, add_s8_sat((sint8)(iga_knk_by_firing_order_u8[5] - 0x80), iga_as_5_s8));
    } else {
        iga_1 = ~add_u8_s16_sat(x_E2B5, iga_as_0_s8);
        iga_5 = ~add_u8_s16_sat(x_E2B5, iga_as_1_s8);
        iga_3 = ~add_u8_s16_sat(x_E2B5, iga_as_2_s8);
        iga_6 = ~add_u8_s16_sat(x_E2B5, iga_as_3_s8);
        iga_2 = ~add_u8_s16_sat(x_E2B5, iga_as_4_s8);
        iga_4 = ~add_u8_s16_sat(x_E2B5, iga_as_5_s8);
    }
    if (lv_iga_cor_asr_act) {
        d = (uint8)~iga_asr;
        if (d > iga_1)
            iga_1 = d;
        if (d > iga_5)
            iga_5 = d;
        if (d > iga_3)
            iga_3 = d;
        if (d > iga_6) {
            iga_6 = d;
            if (d > iga_2) {
                iga_2 = d;
                if (d > iga_4)
                    iga_4 = d;
            }
        }
    }
#if SW_GEN >= 430055
    if ((lv_n_lim_etc_lih || b_FDC0_0 || b_FDC0_1) && (opst_idle || opst_overrun || opst_puc)) {
        d = (uint8)~c_iga_sas;
        iga_1 = d;
        iga_5 = d;
        iga_3 = d;
        iga_6 = d;
        iga_2 = d;
        iga_4 = d;
    }
#endif
    iga_mv_1 = ((uint8)~iga_1 + (uint8)~iga_2 + (uint8)~iga_3) / 3;
    if (iga_asr < v_40021 && iga_mv_1 < v_40021)
        iga_dif_1 = sub_u8_sat(iga_optm_tco_2, v_40021);
    else
        iga_dif_1 = sub_u8_sat(iga_optm_tco_2, iga_mv_1);
    iga_mv_2 = ((uint8)~iga_6 + (uint8)~iga_5 + (uint8)~iga_4) / 3;
    if (iga_asr < v_40021 && iga_mv_2 < v_40021)
        iga_dif_2 = sub_u8_sat(iga_optm_tco_2, v_40021);
    else
        iga_dif_2 = sub_u8_sat(iga_optm_tco_2, iga_mv_2);
    iga_mv_both_banks = ((uint16)iga_mv_1 + iga_mv_2) >> 1;
#if SW_GEN >= 430055
    if (flt_crank_sensor) {
        v = iga_dif_1 + ((uint16)tab_dcurve_b_u8((uint16)c_6CAFC, n_32) - 0x80);
        if (v >= 0x8000)
            iga_dif_1 = 0;
        else if (v > 0xFF)
            iga_dif_1 = 0xFF;
        else
            iga_dif_1 = v;
        v = iga_dif_2 + ((uint16)tab_dcurve_b_u8((uint16)c_6CAFC, n_32) - 0x80);
        if (v >= 0x8000)
            iga_dif_2 = 0;
        else if (v > 0xFF)
            iga_dif_2 = 0xFF;
        else
            iga_dif_2 = v;
    }
#endif
    if (
#if SW_GEN >= 430055
        v_40189 == 0 &&
#endif
        sub_u8_sat(iga_cyl_1_u8_arr[cyl_idx_cur], iga_1___6) > c_iga_dif_max_er && cycnr_dly_er < c_iga_dif_cycnr_er)
        cycnr_dly_er = c_iga_dif_cycnr_er;
    iga_history_12[cyl_idx_bank_ofs] = iga_cyl_1_u8_arr[cyl_idx_cur];
    v = 0;
    for (d = 0; d < 12; d++)
        v += iga_history_12[d];
    iga_mv_12 = ~(v / 12);
    iga_1___6 = iga_cyl_1_u8_arr[cyl_idx_cur];
    if (fac_ron_inc_req) {
        tab_axis_x_u8(ldpm_n_32_52, n_32);
        fac_ron_ad = add_u16_sat(fac_ron_ad, tab_curve_u16(ip_fac_ron_inc__n) / c_cycnr_fac_ron);
    } else if (fac_ron_dec_req) {
        tab_axis_x_u8(ldpm_n_32_52, n_32);
        fac_ron_ad = sub_u16_sat(fac_ron_ad, tab_curve_u16(ip_fac_ron_dec__n) / c_cycnr_fac_ron);
    }
    if (fac_ron_ad_hi > fac_ron_ad_max) {
        fac_ron_ad = 0xFFFF;
        fac_ron_ad_inhibit = 1;
    }
}

void iga_ch_mon(void) /* 430069: 0x5237E; name inferred */
{
    tqi_av_mon = 0;
    v_40014 = 0xFF;
    if (tqi_av_mon != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    t_iga_ch_mon = c_t_iga_ch_mon;
    v_404C4 = ~c_t_iga_ch_mon;
    if (t_iga_ch_mon != c_t_iga_ch_mon) {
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
extern uint16 sub_u16_sat(uint16 a, uint16 b), add_u16_sat(uint16 a, uint16 b), add_u16_s16_sat(uint16 a, sint16 b), mul_u16_shr8_sat15(uint16 a, uint16 b);
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);
extern sint16 mulfrac_s16(sint16 a, sint16 b);
extern uint16 i_FDD4;
static inline bit nzw(uint16 x) { return x != 0; }
/* iga_ch3_delay_step: x_E3DA = c_t_min_ch_3_pas_pl - c_t_min_ch_3_act_pl (saturated) once, b_FD52_12/b_FD54_3. */
extern const uint16 c_t_min_ch_3_pas_pl; /* 430069: 0x708E6 */
extern const uint16 c_t_min_ch_3_act_pl;
void iga_ch3_delay_step(void) /* 430069: 0x5DA44; name inferred */
{
	if (!b_FD52_12) {
		x_E3DA = sub_u16_sat(c_t_min_ch_3_pas_pl, c_t_min_ch_3_act_pl);
		if (x_E3DA == 0)
			b_FD54_3 = 1;
		else
			b_FD52_12 = 1;
	} else {
		b_FD52_12 = 0;
		b_FD54_3 = 1;
	}
}

/* iga_corr_curve_update: ignition corrections iga_ch, iga_ch_2 and iga_ch_3 from curves and maps over n_32. */
extern const uint8 c_fac_iga_ch_3; /* 430069: 0x70B6B */
extern uint8 iga_ch_3; /* 430069: 0xE383 */
extern uint8 ov_fac_iga_ch_2_is; /* 430069: 0xE38B */
extern uint8 x_E38F, x_u8_E382;
extern uint8 iga_prev_pvs_av_hi; /* 430069: 0x4049E */
extern uint8 tab_dcurve_w_u8_idx(uint16 t, uint16 x);
void iga_corr_curve_update(void) /* 430069: 0x5DA6A; name inferred */
{
	uint8 t;

	if (vanos_in_timer_done) {
		if (opst_idle) {
			tab_axis_x_u8(ldp_n_32__iga_ch_is, n_32);
			iga_ch = scale_centered_u8(scale_centered_u8(tab_curve_u8(ip_iga_ch_is__n),
				(uint16)tab_dcurve_w_u8_idx(DTAB_61B4, km_ctr)), iga_tco_ch_is);
		} else {
			tab_axis_x_u8(ldpm_n_32_26, n_32);
			tab_axis_y_u8(ldpm_maf_10, maf_hi8);
			if (flag_eol_mode_active)
				t = scale_centered_u8(tab_map_u8(ip_iga_ch__n__maf), (uint16)tab_dcurve_w_u8_idx(DTAB_61AC, km_ctr));
			else
				t = tab_map_u8(ip_iga_ch_cat_var__n__maf);
			iga_ch = scale_centered_u8(t, iga_tco_ch_at);
		}
		if (!b_FD52_13 && (iga_ch == 0x80 || pvs_at_full_load_threshold)) {
			vanos_in_timer_done = 0;
			iga_ch = 0x80;
		}
	}
	if (vanos_ex_timer_done) {
		t = scale_centered_u8(scale_centered_u8(scale_centered_u8(
			tab_dmap_bb_u8(DTAB_61C4, n_32, pvs_av_hi),
			(uint16)tab_dcurve_w_u8_idx(DTAB_61BC, km_ctr)), x_E38F), ov_fac_iga_ch_2_is);
		if (!opst_part_load || (t > iga_ch_2 && iga_prev_pvs_av_hi <= pvs_av_hi))
			iga_ch_2 = t;
		if (iga_ch_2 < 0x80)
			lv_ch_2_iga = 1;
		else
			lv_ch_2_iga = 0;
		if (!b_FD52_10 && iga_ch_2 == 0x80)
			vanos_ex_timer_done = 0;
	}
	iga_prev_pvs_av_hi = pvs_av_hi;
	if (flag_iga_overrun_act && !iga_lgrd_ramp_dir && !iga_lgrd_ramp_done) {
		tab_axis_x_u8(ldp_n_32__iga_ch_is, n_32);
		x_u8_E382 = 0;
		iga_ch_3 = scale_centered_u8(tab_curve_u8(ip_iga_ch_is__n), c_fac_iga_ch_3);
	}
}

/* iga_corr_ramp_step (037 0x4C1F8): ramps of the ignition-change corrections. With vanos_in_timer_done (and not
   b_FD52_13) both E386 words ramp down by c_iga_lgrd_fac_ch; with vanos_ex_timer_done x_E38E ramps down by c_iga_lgrd_fac_ch_2, or up
   by c_iga_lgrd_fac_2_ch_2 to x_E38C, and with lv_ch_2_red_act x_E38A ramps down with its high byte held at
   c_fac_iga_ch_2_is; with flag_iga_overrun_act x_E382 ramps from the n_32 curve towards 0x8000. */
extern const uint16 c_iga_lgrd_fac_2_ch_2; /* 430069: 0x706B6 */
extern const uint16 c_iga_lgrd_fac_ch; /* 430069: 0x706B8 */
extern const uint16 c_iga_lgrd_fac_ch_2; /* 430069: 0x706BA */
extern const uint8 c_fac_iga_ch_2_is;
extern uint16 x_u16_E386, x_u16_E388, x_E38C;
/* stock rereads x_E38E / x_E382 after storing each saturated sum before clamping it */
extern volatile uint16 x_vol_E38E, x_vol_E382;
void iga_corr_ramp_step(void) /* 430069: 0x5DBFC; name inferred */
{
	uint16 lim;

	if (vanos_in_timer_done && !b_FD52_13) {
		x_u16_E386 = sub_u16_sat(x_u16_E386, c_iga_lgrd_fac_ch);
		x_u16_E388 = sub_u16_sat(x_u16_E388, c_iga_lgrd_fac_ch);
	}
	if (vanos_ex_timer_done) {
		if (!b_FD52_10 || lv_ch_2_intr)
			x_vol_E38E = sub_u16_sat(x_vol_E38E, c_iga_lgrd_fac_ch_2);
		else {
			x_vol_E38E = add_u16_sat(x_vol_E38E, c_iga_lgrd_fac_2_ch_2);
			if (x_vol_E38E >= x_E38C)
				x_vol_E38E = x_E38C;
		}
		if (lv_ch_2_red_act) {
			x_E38A = sub_u16_sat(x_E38A, c_iga_lgrd_fac_ch_2);
			if (HI_BYTE(x_E38A) < c_fac_iga_ch_2_is) {
				HI_BYTE(x_E38A) = c_fac_iga_ch_2_is;
				LO_BYTE(x_E38A) = 0;
			}
		}
	}
	if (flag_iga_overrun_act) {
		if (iga_lgrd_ramp_dir) {
			tab_axis_x_u8(ldp_n_32__iga_ch_is, n_32);
			lim = (uint16)scale_centered_u8(tab_curve_u8(ip_iga_ch_is__n), c_fac_iga_ch_3) << 8;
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
extern uint16 n_sp_is; /* 430069: 0x40878 */
extern uint16 x_E1F0, x_E260;
extern sint16 x_arr_E236[];
extern const uint16 c_n_min_er; /* 430069: 0x707B4 */
extern const uint16 c_n_max_er; /* 430069: 0x707AA */
extern const uint8 c_n_min_t_seg_ad_er; /* 430069: 0x70C1A */
extern const uint8 c_n_max_t_seg_ad_er; /* 430069: 0x70C0B */
extern const uint8 c_abc_inc_t_seg_diag; /* 430069: 0x70A60 */
extern const uint8 c_abc_max_t_seg_diag; /* 430069: 0x70AAB */
extern const uint8 c_6D7DC[];
extern const uint16 c_t_seg_ad_crlc_er_raw; /* 430069: 0x70902 */
extern const uint16 c_t_seg_ad_crlc_er; /* 430069: 0x70900 */
extern const uint16 c_crk_dif_max_er; /* 430069: 0x700E4 */
extern const uint16 c_dyn_max_t_seg_ad_er; /* 430069: 0x7067E */
extern const uint16 c_dif_max_t_seg_ad_er; /* 430069: 0x7012A */
extern sint16 seg_ad_dif_0_3; /* 430069: 0xE270 */
extern sint16 seg_ad_dif_1_4; /* 430069: 0xE272 */
extern sint16 seg_ad_dif_2_5; /* 430069: 0xE274 */
extern sint16 x_arr_E242[];
extern bit b_FD2A_9, b_FD2A_11, b_FDBC_5;
extern uint16 abs_s16_to_u16(sint16 x);
extern uint8 state_mis_er; /* 430069: 0x4018A */
extern uint8 mis_nr_off_iv; /* 430069: 0x40199 */
extern uint8 mis_a_obd_ctr; /* 430069: 0x40197 */
extern uint8 mis_nr_puc; /* 430069: 0x401A0 */
extern uint8 v_401DD, v_40196, v_40194, v_40195, v_401A1, fcut_req_knock, fcut_req_ign_coil, fcut_req_misfire_cat, fcut_req_ds2_acr, fcut_req_tps_adapt, fcut_req_mon_l2_b, fcut_req_mon_l2_a, fcut_req_tq_limit, fcut_req_overrun, x_u8_E1E4, x_u8_E1E8, v_4019A[];
extern const uint8 c_mis_nr_off_iv_igcfb; /* 430069: 0x70BDC */
extern const uint8 c_mis_max_nr_off_iv; /* 430069: 0x70BDA */
extern const uint8 c_mis_min_nr_puc; /* 430069: 0x70BDB */
extern const uint8 n_ftp_max; /* 430069: 0x70E0A */
extern const uint8 lm_ftp_max; /* 430069: 0x70E09 */
extern const uint8 c_abc_max_mis; /* 430069: 0x70A99 */
extern const uint8 c_6D7F2[], c_6D808[], c_6D81E[], c_6D834[], c_6D84A[], c_6D860[];
extern const uint16 c_mis_a_thd; /* 430069: 0x70786 */
extern const uint16 anz_a_ftp_min; /* 430069: 0x700AA */
extern const uint16 c_mis_a_min_nr; /* 430069: 0x70784 */
extern uint16 er_igcfb_iv_sum; /* 430069: 0xE268 */
extern uint16 x_arr_E284[], x_arr_E290[], x_arr_E20E[];
extern bit b_FDB8_11, b_FD2A_8;
extern void fault_entry_flags_a(uint8 n);
extern void fault_entry_flags_b(uint8 n);
extern const uint16 schw_auss_b4; /* 430069: 0x70A36 */
extern const uint16 schw_auss_b1; /* 430069: 0x70A34 */
extern const uint16 c_mis_b_min_nr; /* 430069: 0x70788 */
extern bit fmem_env_slot_bit4_get(uint8 a);
extern uint8 argmax_u16(uint16 *p, uint16 n);
extern void flt_env_box_update(uint8 *p);


extern uint16 drv2_mmv_er; /* 430069: 0xE266 */
extern uint16 er_1_6; /* 430069: 0xE234 */
extern uint16 x_E25C, x_E25E, x_arr_E276[], x_arr_E202[];
extern sint16 x_arr_E228[];
extern uint32 x_l_E1E0;
extern uint8 state_mis_er; /* 430069: 0x4018A */
extern uint16 drv0_er; /* 430069: 0xE262 */
extern uint16 drv1_er; /* 430069: 0xE264 */
extern uint16 tors_er; /* 430069: 0xE226 */
extern uint16 x_E1EC, x_arr_E1F6[];
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b), mul_s16_u16_sat(uint16 a, uint16 b);
extern uint16 n_engine; /* 430069: 0xE0E4 */
extern uint16 maf; /* 430069: 0xE33A */
extern uint16 ip_thd_er; /* 430069: 0xE282 */
extern uint16 ov_fac_thd_er; /* 430069: 0xE1EE */
extern sint16 x_arr_E24E[];
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 v_4018B, v_u8_arr_4018C[], x_u8_E383;
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern bit b_FD2A_7, b_FD2A_10;
extern uint16 mulfrac_s16(uint16 a, uint16 b);
#if SW_GEN >= 430055
#define KNK_WIN() (n_engine > n_min_er && n_engine < c_n_max_er)
#define KNK_FLAGS i_FC1C
#else
/* 430037: the load window is tested on the byte v37_40061 against two byte limits (f37_2A082 0x2A150); the
   per-cylinder flags come from the RAM byte v37_4015A where 430069 reads i_FC1C */
extern uint8 v37_40061, v37_4015A;
extern const uint8 c37_70B2B, c37_70B13;
#define KNK_WIN() (v37_40061 > c37_70B2B && v37_40061 < c37_70B13)
#define KNK_FLAGS v37_4015A
#endif
/* the knock reference tables of one cylinder: axes over n_32 and maf_high_byte, the map (offset-binary) and the curve */
#define KNK_SEL(ax, ay, mp, cv) { tab_axis_x_u8(ax, n_32); tab_axis_y_u8(ay, maf_high_byte); tors_er = tab_map_u16(mp) + 0x8000; x_E1EC = tab_curve_u16(cv); }
/* the knock fault report (FLT_085) */
#define KNK_REPORT() { \
        if (flag_igk_on) { \
            fmon_report_tstinit(FMON_REC(FLT_085), c_6D7DC, c_abc_inc_t_seg_diag, c_abc_max_t_seg_diag); \
            b_FDBC_5 = fmon_fault_active; \
            if (FMON(FLT_085).st & FMON_ST_TESTED) \
                FLT_CLR(fault_bits_1, FLT_085); \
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
/* report cylinder fault n with the debounce function fn (increment and limit c_abc_max_mis) */
#define KNK_REP(fn, n, t, tb) \
        if (flag_igk_on) { \
            fn(FMON_REC(n), t, c_abc_max_mis, c_abc_max_mis); \
            tb = fmon_fault_active; \
            if (FMON(n).st & FMON_ST_TESTED) \
                FLT_CLR(fault_bits_1, n); \
        } else \
            fmon_fault_type = 0;
/* cylinder i's knock fault: entered when its count passed c_mis_a_min_nr or it is the cylinder found */
#define KNK_CYL(i, n, t, tb) { \
        if (mis_a_by_firing_order[i] > c_mis_a_min_nr || b == (i)) { \
            fault_entry_flags_a(n); \
            if (FMON(n).st & FMON_ST_MIL) \
                v_401A1 |= (uint8)c_6C6A8[i]; \
            if (fmem_env_slot_bit4_get(n)) { \
                lv_mis_a_state = 1; \
                fmon_fault_type = (FMON(n).flags & 0x0F) | 1; \
                if (b_FD1C_10) \
                    fmon_fault_type = fmon_fault_type | 0x08; \
                else \
                    fmon_fault_type &= 0xF7; \
            } \
        } \
        KNK_REP(fmon_report_notype, n, t, tb) }
/* cylinder i's second knock check (every 3000 calls): its count passed c_mis_b_min_nr or it is the cylinder found */
#define KNK_CYL2(i, n, t, tb) { \
        if (mis_b_by_firing_order[i] > c_mis_b_min_nr || b == (i)) { \
            fault_entry_flags_b(n); \
            if (FMON(n).st & FMON_ST_MIL) \
                v_401A2 |= (uint8)c_6C6A8[i]; \
            if (lv_er_carb_b4) \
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
#define KNK_ANY42() ((FMON(KNK_REC0).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 1).flags & 0x42) == 0x42 || \
                     (FMON(KNK_REC0 + 2).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 3).flags & 0x42) == 0x42 || \
                     (FMON(KNK_REC0 + 4).flags & 0x42) == 0x42 || (FMON(KNK_REC0 + 5).flags & 0x42) == 0x42)
void knk_diag_window_update(void) /* 430069: 0x5640E; name inferred */
{
    sint16 a;
    uint16 b, d, w;
#if SW_GEN >= 430055
    if (!opst_stop) {
        if (!opst_start) {
            if (v_40189 > 0)
                v_40189--;
            if (v_40188 > 0)
                v_40188--;
            else
                lv_er_delay_st = 0;
        }
        if (cycnr_dly_er > 0)
            cycnr_dly_er--;
        if (lv_er_n_min_const == 0) {
            n_min_er = sub_u16_sat(n_sp_is, tab_dmap_bb_u16(c_6C6B4, tco, v_40192));
            if (n_min_er < c_n_min_er) {
                n_min_er = c_n_min_er;
                lv_er_n_min_const = 1;
            }
            v_40192++;
            if (v_40192 < 1)
                v_40192 = 0xFF;
        }
    }
#endif
    lv_er_fade_out = !nzw((1 << cyl_idx_cur) & x_E1F0);
    d = c_6C69C[cyl_idx_bank_ofs];
    if (b_FD26_1)
        lv_t_seg_tooth_err = 1;
    if (!flt_crank_sensor && x_E1F2 != 0xFFFF)
        x_E260 = add_u16_s16_sat(x_E1F2, -((sint16)mulfrac_s16(seg_ad_by_firing_order[cyl_idx_knock], x_E1F2) >> 6));
    else if ((sint16)cycnr_dly_er < 7)
        cycnr_dly_er = 7;
    if ((uint8)c_6C6A8[cyl_idx_knock] & i_FDD4) {
        v_4018B &= ~c_6C6A8[cyl_idx_knock];
        if (iv_off_count_er_by_firing_order[cyl_idx_knock] == 0) {
            tab_axis_x_u8(ldp_n_32__maf_min_er, n_32);
            if (!b_FD2A_12 && !flt_crank_cam_sync && !flt_maf_sensor && vanos_bank_a_state != 3 && KNK_WIN() &&
                tab_curve_u8(ip_maf_min_er__n_32) < maf_high_byte && cycnr_dly_er == 0) {
                x_E1F0 |= c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
                if (opst_idle) {
                    tab_axis_x_u16(ldp_n__thd_er_is, n_engine);
                    tab_axis_y_u16(ldp_maf__thd_er_is, maf);
                    ip_thd_er = tab_map_u16(ip_thd_er_is__n__maf);
                } else if (cfg_trans_auto) {
                    tab_axis_x_u8(ldp_n_32__thd_at_er, n_32);
                    tab_axis_y_u16(ldpm_maf_2, maf);
                    ip_thd_er = tab_map_u16(ip_thd_at_er__n_32__maf);
                } else {
                    tab_axis_x_u8(ldp_n_32__thd_mt_er, n_32);
                    tab_axis_y_u16(ldpm_maf_2, maf);
                    ip_thd_er = tab_map_u16(ip_thd_mt_er__n_32__maf);
                }
                a = mul_u16_shr8_sat15(ip_thd_er, ov_fac_thd_er);
                if (opst_idle) {
                    tab_axis_x_u8(ldp_iga_mv_12__fac_thd_er_is, iga_mv_12);
                    a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(ip_fac_thd_er_is__iga_mv_12) << 1);
                    if (vanos_ex_timer_done) {
                        tab_axis_x_u8(ldp_iga_ch_2__fac_thd_er_ch_2, iga_ch_2);
                        a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(ip_fac_thd_er_ch_2__iga_ch_2) << 1);
                    }
                    if (flag_iga_overrun_act) {
                        tab_axis_x_u8(ldp_iga_ch_3__fac_thd_er_ch_3, iga_ch_3_u8);
                        a = mul_s16_shr8_sat(a, (uint16)tab_curve_u8(ip_fac_thd_er_ch_3__iga_ch_3) << 1);
                    }
                }
                if (!lv_seg_ad_state)
                    a = add_s16_sat(a, mulfrac_u16(x_E260, thd_er_ad));
                if ((v_4018B & 0x3F) && !lv_n_max && !lv_vs_max_fcut) {
                    tab_axis_x_u8(ldp_n_32__mis_fac_thd_iv_er, n_32);
                    a = mulfrac_s16(a, tab_curve_u16(ip_mis_fac_thd_iv_er__n_32));
                }
                thd_er_by_firing_order[cyl_idx_knock] = -a;
            } else {
                x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
                thd_er_by_firing_order[cyl_idx_knock] = 0x8000;
            }
        } else {
            iv_off_count_er_by_firing_order[cyl_idx_knock]--;
            x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
            thd_er_by_firing_order[cyl_idx_knock] = 0x8000;
        }
    } else {
        if (iv_off_count_er_by_firing_order[cyl_idx_knock] == 2)
            v_4018B |= c_6C6A8[cyl_idx_knock];
        else
            iv_off_count_er_by_firing_order[cyl_idx_knock] = 2;
        x_E1F0 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
        thd_er_by_firing_order[cyl_idx_knock] = 0x8000;
    }
    drv0_er = mul_s16_u16_sat(sub_u16_s16_sat(x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]], x_arr_E1F6[tab_6C678[cyl_idx_bank_ofs]]), 6);
    drv1_er = sub_u16_s16_sat(x_arr_E1F6[c_6C684[cyl_idx_bank_ofs]], x_E260);
    switch (d) {
    case 0:
        if (cfg_trans_auto)
            goto sel0_fd9c;   /* the stock places this branch after case 5 */
        KNK_SEL(ldpm_n_32_32, ldp_maf__tors_0_mt_er, ip_tors_0_mt_er__n_32__maf, ip_tors_0_mt__n_32)
        break;
    case 1:
        if (cfg_trans_auto)
            KNK_SEL(ldpm_n_32_33, ldp_maf__tors_1_at_er, ip_tors_1_at_er__n_32__maf, ip_tors_1_at__n_32)
        else
            KNK_SEL(ldpm_n_32_34, ldp_maf__tors_1_mt_er, ip_tors_1_mt_er__n_32__maf, ip_tors_1_mt__n_32)
        break;
    case 2:
        if (cfg_trans_auto)
            KNK_SEL(ldpm_n_32_35, ldp_maf__tors_2_at_er, ip_tors_2_at_er__n_32__maf, ip_tors_2_at__n_32)
        else
            KNK_SEL(ldpm_n_32_36, ldp_maf__tors_2_mt_er, ip_tors_2_mt_er__n_32__maf, ip_tors_2_mt__n_32)
        break;
    case 3:
        if (cfg_trans_auto)
            KNK_SEL(ldpm_n_32_37, ldp_maf__tors_3_at_er, ip_tors_3_at_er__n_32__maf, ip_tors_3_at__n_32)
        else
            KNK_SEL(ldpm_n_32_38, ldp_maf__tors_3_mt_er, ip_tors_3_mt_er__n_32__maf, ip_tors_3_mt__n_32)
        break;
    case 4:
        if (cfg_trans_auto)
            KNK_SEL(ldpm_n_32_39, ldp_maf__tors_4_at_er, ip_tors_4_at_er__n_32__maf, ip_tors_4_at__n_32)
        else
            KNK_SEL(ldpm_n_32_40, ldp_maf__tors_4_mt_er, ip_tors_4_mt_er__n_32__maf, ip_tors_4_mt__n_32)
        break;
    case 5:
        if (cfg_trans_auto)
            KNK_SEL(ldpm_n_32_41, ldp_maf__tors_5_at_er, ip_tors_5_at_er__n_32__maf, ip_tors_5_at__n_32)
        else
            KNK_SEL(ldpm_n_32_42, ldp_maf__tors_5_mt_er, ip_tors_5_mt_er__n_32__maf, ip_tors_5_mt__n_32)
        break;
    sel0_fd9c:
        KNK_SEL(ldpm_n_32_31, ldp_maf__tors_0_at_er, ip_tors_0_at_er__n_32__maf, ip_tors_0_at__n_32)
    }
    a = add_s16_sat(sub_u16_s16_sat(x_arr_E1F6[c_6C690[cyl_idx_bank_ofs]], x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]]),
                    sub_u16_s16_sat(x_E260, x_arr_E1F6[c_6C66C[cyl_idx_bank_ofs]]));
    if (cfg_trans_auto) {
        tab_axis_x_u8(ldpm_n_32_43, n_32);
        x_E25C = tab_curve_u16(ip_crlc_drv2_at_er__n_32);
        if (a > 0) {
            x_E25E = tab_curve_u16(ip_fac_drv2_at_er__n_32);
            a = mul_u16_shr8_sat15(x_E25E, a);
        } else
            a = 0;
    } else {
        tab_axis_x_u8(ldpm_n_32_44, n_32);
        x_E25C = tab_curve_u16(ip_crlc_drv2_mt_er__n_32);
        if (a > 0) {
            x_E25E = tab_curve_u16(ip_fac_drv2_mt_er__n_32);
            a = mul_u16_shr8_sat15(x_E25E, a);
        } else
            a = 0;
    }
    drv2_mmv_er = lerp_u16(drv2_mmv_er, a, x_E25C);
    x_arr_E276[v_40085] = drv2_mmv_er;
    a = sub_s16_sat(sub_s16_sat(drv0_er, drv1_er), tors_er);
    if (a == (sint16)0x8000)
        a++;
    if (a < 0)
        a = -mul_u16_shr8_sat15(x_E1EC, -a);
    else
        a = mul_u16_shr8_sat15(x_E1EC, a);
    er_1_6 = er_by_firing_order[d] = add_s16_sat(a, drv2_mmv_er);
    if (c_6C6A8[c_6C66C[cyl_idx_bank_ofs]] & x_E1F0) {
        mis_det_l++;
        if (er_by_firing_order[d] < thd_er_by_firing_order[d]) {
            id_mis_by_firing_order[d]++;
            state_mis_er |= c_6C6A8[d];
        } else
            state_mis_er &= ~c_6C6A8[d];
    } else
        state_mis_er &= ~c_6C6A8[d];
    if (cyl_idx_knock == 0) {
        lv_seg_ad_act_state = 0;
        if (lv_t_seg_tooth_err)
            goto knk_reset;   /* the stock places this branch at the end of the block */
        if (opst_puc && v_4018B == 0x3F && !b_FD2A_12 && !flt_crank_sensor && !flt_crank_cam_sync && !flt_maf_sensor && !flt_cp_valve_stage &&
                   vanos_bank_a_state != 3 && !flt_cp_purge_flow && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 &&
                   !b_FDB8_3 && n_32 > c_n_min_t_seg_ad_er && n_32 < c_n_max_t_seg_ad_er && cycnr_dly_er == 0) {
            a = sub_u16_s16_sat(x_E1F2, x_E21A[0]);
            w = a / 6;
            for (b = 1; b < 6; b++) {
                KNK_DEV(a, b, w)
#if SW_GEN >= 430055
                a = lerp_s16(seg_ad_raw_by_firing_order[b], a, c_t_seg_ad_crlc_er_raw);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
                a = lerp_u16(seg_ad_raw_by_firing_order[b] + OFS16_ZERO, a + OFS16_ZERO, c_t_seg_ad_crlc_er_raw) + OFS16_ZERO;
#endif
                seg_ad_raw_by_firing_order[b] = a;
            }
            seg_ad_dif_0_3 = sub_s16_sat(seg_ad_raw_by_firing_order[0], seg_ad_raw_by_firing_order[3]);
            seg_ad_dif_1_4 = sub_s16_sat(seg_ad_raw_by_firing_order[1], seg_ad_raw_by_firing_order[4]);
            seg_ad_dif_2_5 = sub_s16_sat(seg_ad_raw_by_firing_order[2], seg_ad_raw_by_firing_order[5]);
            a = sub_u16_s16_sat(x_E1F2, x_E21A[0]);
            if (abs_s16_to_u16(a) < c_dyn_max_t_seg_ad_er && abs_s16_to_u16(seg_ad_dif_0_3) < c_dif_max_t_seg_ad_er << 6 && abs_s16_to_u16(seg_ad_dif_1_4) < c_dif_max_t_seg_ad_er << 6 &&
                abs_s16_to_u16(seg_ad_dif_2_5) < c_dif_max_t_seg_ad_er << 6) {
                lv_seg_ad_act_state = 1;
                lv_t_seg_ad_err = 0;
                for (b = 1; b < 6; b++) {
                    KNK_DEV(a, b, w)
#if SW_GEN >= 430055
                    a = lerp_s16(seg_ad_by_firing_order[b], a, c_t_seg_ad_crlc_er);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
                    a = lerp_u16(seg_ad_by_firing_order[b] + OFS16_ZERO, a + OFS16_ZERO, c_t_seg_ad_crlc_er) + OFS16_ZERO;
#endif
                    if (a > (sint16)(c_crk_dif_max_er << 6)) {
                        a = c_crk_dif_max_er << 6;
                        lv_t_seg_ad_err = 1;
                        fmon_fault_type = 1;
                    } else if (a < -(sint16)(c_crk_dif_max_er << 6)) {
                        a = -(c_crk_dif_max_er << 6);
                        lv_t_seg_ad_err = 1;
                        fmon_fault_type = 1;
                    }
                    seg_ad_by_firing_order[b] = a;
                }
                if (!lv_seg_ad_state) {
                    thd_er_ad = sub_u16_sat(thd_er_ad, x_E25A);
                    if (thd_er_ad == 0)
                        lv_seg_ad_state = 1;
                }
                KNK_REPORT();
            }
        }
        if (0) {
        knk_reset:
            fmon_fault_type = 2;
            KNK_REPORT();
        }
        lv_t_seg_tooth_err = 0;
    }
    x_arr_E1F6[c_6C690[cyl_idx_bank_ofs]] = x_E260;
    if (!lv_er_delay_st) {
        if (state_mis_er & (uint8)c_6C6A8[cyl_idx_cur]) {
            tab_axis_x_u8(ldp_n_32__fac_er, n_32);
            tab_axis_y_u8(ldp_maf__fac_er, maf_high_byte);
            b = tab_map_u8(ip_fac_er__n__maf);
        } else
            b = 0;
        if (v_401DD & (uint8)c_6C6A8[cyl_idx_cur] && (v_401DD & 0x3F) != 0x3F && !b_FDB8_11) {
            if (mis_nr_off_iv < c_mis_nr_off_iv_igcfb) {
                tab_axis_x_u8(ldp_n_32__fac_igcfb, n_32);
                tab_axis_y_u8(ldp_maf__fac_igcfb, maf_high_byte);
                b += tab_map_u8(ip_fac_igcfb__n__maf);
            } else
                b += 100;
        }
        if (KNK_FLAGS & (uint8)c_6C6A8[cyl_idx_cur]) {
            b += 100;
            KNK_FLAGS &= ~c_6C6A8[cyl_idx_cur];
        }
        if ((er_igcfb_iv_sum = b) >= 100) {
            tab_axis_x_u8(ldp_n_32__mis_a_fac, n_32);
            tab_axis_y_u8(ldp_maf__mis_a_fac, maf_high_byte);
            mis_a_by_firing_order[cyl_idx_cur] += tab_map_u8(ip_mis_a_fac__n__maf);
            mis_b_by_firing_order[cyl_idx_cur]++;
            mis_sum_b++;
            mis_sum_carb_by_firing_order[cyl_idx_cur]++;
            flt_env_box_update(&mis_a_win_n_32_bol_u8);
            flt_env_box_update(&mis_b_win_n_32_bol_u8);
        }
        if (n_32 <= n_ftp_max && maf_high_byte <= lm_ftp_max)
            v_407F0++;
        mis_nr_tdc_a++;
        if (mis_nr_tdc_a == 600) {
            b_FD2A_5 = 0;
            b = 0;
            a = 0;
            do
                b = add_u16_sat(b, mis_a_by_firing_order[a]);
            while (a++ < 5);
            if (b > c_mis_a_thd) {
                b = argmax_u16(mis_a_by_firing_order, 6);
                lv_mis_state = 1;
                if (v_407F0 < anz_a_ftp_min)
                    mis_a_obd_ctr = 3;
                else {
                    mis_a_obd_ctr++;
                    tab_axis_y_u16_idx(ldp_temp_sub_cat__mis_a_obd, ram_temp_mmv_sub_cat);
                    mis_a_obd_ctr += tab_curve_u8_idx(id_mis_a_obd_cat__temp_sub_cat);
#if SW_GEN >= 430066
                    if (mis_a_obd_ctr >= 3)
#else   /* 430037/430056 limit with a strict compare */
                    if (mis_a_obd_ctr > 3)
#endif
                        mis_a_obd_ctr = 3;
                }
                v_40196 = mis_a_win_n_32_tol;
                v_40194 = mis_a_win_maf_bol;
                v_40195 = mis_a_win_maf_tol;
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
                if (lv_mis_a_state) {
                    if (!(fcut_req_knock & (uint8)c_6C6A8[b])) {
                        if (mis_nr_off_iv < c_mis_max_nr_off_iv) {
                            fcut_req_knock |= c_6C6A8[b];
#if SW_GEN >= 430055
                            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun |
                                     fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
                            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
                            mis_nr_off_iv++;
                            mis_nr_puc = c_mis_min_nr_puc;
                            if (KNK_ANY42())
                                b_FD2A_5 = 1;
                        } else
                            b_FD2A_5 = 1;
                    } else if (KNK_ANY42())
                        b_FD2A_5 = 1;
                }
            } else {
                lv_mis_state = 0;
                if (fcut_req_knock == 0)
                    lv_mis_a_state = 0;
                KNK_REP(fmon_report_tstinit, FLT_086, c_6D7F2, flt_knock_cyl1)
                KNK_REP(fmon_report_tstinit, FLT_087, c_6D808, flt_knock_cyl2)
                KNK_REP(fmon_report_tstinit, FLT_088, c_6D81E, flt_knock_cyl3)
                KNK_REP(fmon_report_tstinit, FLT_089, c_6D834, flt_knock_cyl4)
                KNK_REP(fmon_report_tstinit, FLT_090, c_6D84A, flt_knock_cyl5)
                KNK_REP(fmon_report_tstinit, FLT_091, c_6D860, flt_knock_cyl6)
            }
            v_407F0 = 0;
            mis_nr_tdc_a = 0;
            mis_a_win_n_32_bol_u8 = 0;
            mis_a_win_n_32_tol = 0;
            mis_a_win_maf_bol = 0;
            mis_a_win_maf_tol = 0;
            mis_a_by_firing_order[0] = 0;
            mis_a_by_firing_order[1] = 0;
            mis_a_by_firing_order[2] = 0;
            mis_a_by_firing_order[3] = 0;
            mis_a_by_firing_order[4] = 0;
            mis_a_by_firing_order[5] = 0;
        }
        lv_mis_state_off_iv = mis_nr_off_iv > 0;
        mis_nr_tdc_b++;
        if (mis_nr_tdc_b == 3000) {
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
                if ((lv_er_carb_b4 && mis_sum_b > schw_auss_b4) || (!lv_er_carb_b4 && mis_sum_b > schw_auss_b1)) {
                    b = argmax_u16(mis_b_by_firing_order, 6);
                    lv_mis_state = 1;
                    mis_nr_b++;
                    if (lv_er_carb_b4 && mis_b4_obd_ctr < 4)
                        mis_b4_obd_ctr++;
                    if (!lv_er_carb_b4 || mis_b4_obd_ctr >= 4) {
                        v_40196 = mis_b_win_n_32_tol;
                        v_40194 = mis_b_win_maf_bol;
                        v_40195 = mis_b_win_maf_tol;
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
                    lv_mis_state = 0;
                    KNK_REP(fmon_report_tstinit, FLT_086, c_6D7F2, flt_knock_cyl1)
                    KNK_REP(fmon_report_tstinit, FLT_087, c_6D808, flt_knock_cyl2)
                    KNK_REP(fmon_report_tstinit, FLT_088, c_6D81E, flt_knock_cyl3)
                    KNK_REP(fmon_report_tstinit, FLT_089, c_6D834, flt_knock_cyl4)
                    KNK_REP(fmon_report_tstinit, FLT_090, c_6D84A, flt_knock_cyl5)
                    KNK_REP(fmon_report_tstinit, FLT_091, c_6D860, flt_knock_cyl6)
                }
            }
            lv_er_carb_b4 = 1;
            mis_nr_tdc_b = 0;
            mis_b_win_n_32_bol_u8 = 0;
            mis_b_win_n_32_tol = 0;
            mis_b_win_maf_bol = 0;
            mis_b_win_maf_tol = 0;
            mis_sum_b = 0;
            mis_b_by_firing_order[0] = 0;
            mis_b_by_firing_order[1] = 0;
            mis_b_by_firing_order[2] = 0;
            mis_b_by_firing_order[3] = 0;
            mis_b_by_firing_order[4] = 0;
            mis_b_by_firing_order[5] = 0;
        }
    }
}

extern uint8 y_40433;


extern uint16 t_ast; /* 430069: 0xE29E */
extern uint16 x_E3C6, x_E384, x_E3D6;
extern uint8 tco_st; /* 430069: 0x40450 */
extern uint8 v_4047F;
extern const uint8 c_vs_max_ch_2; /* 430069: 0x70DD4 */
extern const uint8 c_vs_max_ch_2_intr; /* 430069: 0x70DD5 */
extern const uint8 c_vs_max_ch_3; /* 430069: 0x70DD6 */
extern const uint8 c_tco_min_ch_3; /* 430069: 0x70CF8 */
extern const uint8 c_tco_min_ch_3_cat_var; /* 430069: 0x70CF9 */
extern const uint8 c_n_max_ch_3; /* 430069: 0x70BF3 */
extern const uint8 c_maf_max_ch_3; /* 430069: 0x70BCB */
extern const uint8 c_iga_maf_lgrd; /* 430069: 0x70B9F */
extern const uint16 c_t_max_pl_ch_2; /* 430069: 0x708D6 */
extern const uint16 c_iga_lgrd_1; /* 430069: 0x706AA */
extern const uint16 c_iga_lgrd_2; /* 430069: 0x706AC */
extern const uint16 c_iga_lgrd_3; /* 430069: 0x706AE */
extern const uint16 c_iga_lgrd_ch; /* 430069: 0x706B0 */
extern const uint16 c_iga_lgrd_pl_ch_3; /* 430069: 0x706C0 */
extern const uint16 c_iga_n_lgrd; /* 430069: 0x706C4 */

void iga_overrun_and_phase_ctrl(void) /* 430069: 0x5DD0E; name inferred */
{
	uint16 r;
	uint8 t;

	if (flt_maf_sensor) {
		b_FD52_13 = 0;
		lv_ti_ch = 0;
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
		if (vehicle_speed_u8 > c_vs_max_ch_2) {
			x_E3D6 = 0;
			b_FD52_10 = 0;
			lv_ch_2_intr = 1;
		} else if (x_E384 > c_t_max_pl_ch_2) {
			b_FD52_9 = 1;
			lv_ch_2_intr = 1;
		} else if (!b_FD52_9 && vehicle_speed_u8 > c_vs_max_ch_2_intr) {
			lv_ch_2_intr = 1;
		} else {
			lv_ch_2_intr = 0;
		}
		if (vehicle_speed_u8 > c_vs_max_ch_2_intr || flag_at_in_gear)
			lv_ch_2_red_act = 1;
	}
	if (opst_idle) {
		if (vehicle_speed_u8 < c_vs_max_ch_3 && !vanos_in_timer_done && !vanos_ex_timer_done && (b_FD52_11 || b_FD54_1)) {
			if (teg_dew_b2_dry && teg_dew_b1_dry) {
				if (flag_eol_mode_active)
					t = c_tco_min_ch_3;
				else
					t = c_tco_min_ch_3_cat_var;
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
				tab_axis_x_u8(ldp_tco_st__t_ch_dew_max, tco_st);
				if (tab_curve_u16(ip_t_ch_dew_max__tco_st) < t_ast) {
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
		if (vehicle_speed_u8 >= c_vs_max_ch_3)
			b_FD54_1 = 0;
		if (vehicle_speed_u8 == 0 && !vanos_in_timer_done && !vanos_ex_timer_done && !flag_at_in_gear && !b_FD54_3 && n_32 < c_n_max_ch_3 &&
		    maf_high_byte < c_maf_max_ch_3 && b_FD52_12) {
			if (teg_dew_b2_dry && teg_dew_b1_dry) {
				if (flag_eol_mode_active)
					t = c_tco_min_ch_3;
				else
					t = c_tco_min_ch_3_cat_var;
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
				tab_axis_x_u8(ldp_tco_st__t_ch_dew_max, tco_st);
				if (tab_curve_u16(ip_t_ch_dew_max__tco_st) < t_ast) {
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
	if (maf_high_byte >= c_iga_maf_lgrd)
		r = c_iga_lgrd_3;
	else if (n_engine >= c_iga_n_lgrd)
		r = c_iga_lgrd_2;
	else
		r = c_iga_lgrd_1;
	if (iga_lgrd_ramp_dir) {
		if (opst_idle)
			x_E380 = c_iga_lgrd_ch;
		else
			x_E380 = c_iga_lgrd_pl_ch_3;
	} else if (iga_lgrd_ramp_done) {
		if (opst_idle)
			x_E380 = r;
		else if (maf_high_byte > c_maf_max_ch_3)
			x_E380 = r;
		else
			x_E380 = c_iga_lgrd_pl_ch_3;
	}
}
