/* opstate_mode_update (037 f37_2C630): engine operating state machine (start / run / after-run states in opst_stop..12, with the
 * state code in warmup_enrich_stage, i_FD98 and the low bits of sys_flags_fd9a) */
#include "ms43.h"
#include "protos.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#include "bankst.h"
#include "calobj.h"
#include "e4bc.h"
#include "globals.h"


extern uint8 ov_fac_ramp_cp; /* 430069: 0x4012B */
extern uint8 n_max_tol_st; /* 430069: 0x401A5 */
extern uint8 ram_n_min_puc; /* 430069: 0x401AB */
extern uint8 cam_sp_add_in_ch_2_is; /* 430069: 0x40A93 */
extern uint8 cam_sp_add_ex_ch_2_is; /* 430069: 0x40C01 */
extern uint8 sum_p_jump_1; /* 430069: 0x40D2F */
extern uint8 sum_p_ramp_intr_1; /* 430069: 0x40D30 */
extern uint8 sum_p_jump_2; /* 430069: 0x40E9D */
extern uint8 sum_p_ramp_intr_2; /* 430069: 0x40E9E */
extern uint8 v_401A6, v_401A7, v_401F5, x_E321, x_E323;
extern uint16 n_end_is; /* 430069: 0x408E0 */
extern uint16 maf_int_puc; /* 430069: 0x40C2E */
extern uint16 lam_mv_dif_cp; /* 430069: 0x40C5E */
extern uint16 sum_crlc_ti_ad_fac_clc_1; /* 430069: 0x40D36 */
extern uint16 sum_crlc_ti_ad_add_clc_2; /* 430069: 0x40EA2 */
extern uint16 t_tooth_max; /* 430069: 0xE580 */
extern uint16 v_40858, v_4090E, v_40910, v_40912, v_40C2C, x_E3C2, x_E406, x_E40C, x_E582, x_E584;
extern const uint8 c_70ACA, c_70B44, c_70B52, c_70B54, c_70B6C, c_70BC5, c_70BE8, c_70BE9, c_70BF2, c_70C16, c_70C18, c_70C19, c_70C25, c_70CA5, c_70CB6, c_70CC8, c_70D06, c_70D08, c_70DD4, c_70DE7;
extern const uint16 c_70122, c_7069E, c_706A0, c_7075A, c_70846, c_70850, c_70882, c_70892, c_708EE, c_70912, c_70970;
extern bit b_FD36_6, b_FD36_7, b_FD38_2, b_FD38_4, b_FD38_5, b_FD38_8, b_FD44_0;
/* mixed byte/word use:  */


#if SW_GEN < 430055
extern uint16 x37_E384;
extern const uint16 c37_7012E;
extern bit b37_FD28_8;
#endif
extern const uint8 c_6C6CC[];
extern uint8 tab_dcurve_b_u8(const uint8 *t, uint16 x);
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern void opst_x_e13c_reset_max(void), iga_puc_deacc(void), isa_ad_limit(void), isapwm_i_limit(void), map_calc_tco(void), lam_bank_d52_reset(void), lam_bank_d4c_bit3_latch(void), lam_bank_d4c_bit4_latch(void), ds2_adapt_init_and_reset(void), tco_st_diag_reset(void), tco_diag_bounds_init_b(void), fuel_wallfilm_start_init(void), fuel_wf_flag_fd4c13_set(void), opst_flag_fd5c1_set(void), fsd_stop_max(void), maf_int_dly_puc_max_calc(void), ch_2_time_calc(void), cat_ch3_idle_timer_reset(void), cat_ch3_pl_timer_reset(void);

inline bit nzw(uint16 x) { return x != 0; }

#if SW_GEN >= 430055
#define ST_ON       (lv_ct && tq_limit_mode != 2 && tq_limit_mode != 5)
#else
#define ST_ON       (lv_ct && tq_limit_mode != 2)
#endif

#if SW_GEN >= 430055
#define ST_NOTB20   !cfg_trans_smg &&
#else
#define ST_NOTB20
#endif

#define ST_SET(a, b, c, d, e, f) opst_stop = a; opst_start = b; opst_idle = c; opst_part_load = d; opst_overrun = e; opst_puc = f
#define ST_CRANKSTOP  ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; ign_ramp_hold_flag = 0
#define ST_CLRDIAG \
    b_FD2C_0 = 0; b_FD2C_1 = 0; b_FD2C_4 = 0; b_FD30_3 = 0; b_FD2E_11 = 0; b_FD2E_13 = 0; \
    x_E2B0 = 0; x_E2AE = 0; x_E2AC = 0
#if SW_GEN >= 430055
#define FLTACC      fcut_req_misfire_cat
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#else
#define FLTACC      fcut_req_ign_coil
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#endif
#define ST_ADAPT \
    iga_isapwm_lgrd = scale_centered_u8(iga_isapwm_lgrd, c_70B6C); \
    cam_sp_in_lgrd = mul_s16_shr8_s8((sint8)(cam_sp_in_lgrd - 0x80), c_70B52) + 0x80

/* Update engine operating-state flags, timers, and catalyst/adaptation modes. */
void opstate_mode_update(void) /* 430069: 0x2A3EC */
{
    uint16 w;

    if (!flt_vanos_any) {
        if (flag_ac_clutch_on)
            ram_n_min_puc = v_401A6;
        else
            ram_n_min_puc = v_401A7;
    } else
        ram_n_min_puc = c_70C18;
    if (!b_FD2C_13) {
        if (b_FD2C_14)
            n_hys_puc = n_hys_min_puc;
        else if (flag_at_in_gear)
            n_hys_puc = c_70BE9;
        else
            n_hys_puc = c_70BE8;
    }
    if (opst_part_load) {
        if (n_32 < c_70BF2) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            i_FD98 = 2;
            iga_tra_knk = 0x80;
            lv_tra_iga = 0; ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; b_FD32_8 = 0; b_FD32_7 = 0; b_FD32_14 = 0;
            x_E3BE = 0;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            ti_ast = 0;
            b_FD4E_2 = 0; b_FD4E_3 = 0;
            x_E3C8 = 0;
            cps_flags = 0;
            i_FD92 = 0;
            lam_mv_dif_cp = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            ov_fac_ramp_cp = 0x10;
            b_FD24_13 = 0;
            b_FDCE_9 = 0;
            if (!b_FD8C_12)
                b_FDCC_9 = 0;
            x_E3A8 = 0; x_E3CC = 0; x_E3AA = 0; x_E41A = 0;
            flag_ac_clutch_on = 0; ac_delay_curve_armed = 0; ac_delay_curve_armed = 0; flag_ac_delay_armed = 0; b_FD9E_14 = 0;
            ch_2_timer_reset();
            iga_lgrd_ch();
        } else if (ST_ON) {
            if (n_engine < n_end_is) {
                ST_SET(0, 0, 1, 0, 0, 0);
                warmup_enrich_stage = 4;
                _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                i_FD98 = 0x20;
                b_FD34_14 = 1;
                b_FD38_8 = 0;
                b_FD2E_12 = 1;
                cat_ch3_idle_timer_reset();
            } else {
                tab_axis_x_u8(TB_f2A3EC_1, n_32);
                if (ST_NOTB20 b_FD44_0 && tco > c_70D06 && x_E323 >= c_70BC5 &&
                    tab_curve_u8(TB_f2A3EC_2) < x_E321) {
                    if (n_32 >= c_70C16 || b_FD2E_11) {
                        b_FD2C_1 = 1;
                        if (n_32 >= ram_n_min_puc)
                            b_FD2C_4 = 1;
                        tab_axis_x_u8_idx(TB_f2A3EC_3, n_32);
                        b_FD2E_13 = nzw(tab_curve_u8_idx(TB_f2A3EC_4));
                        tab_axis_x_u16(TB_f2A3EC_5, n_engine);
                        x_E2B0 = v_401C0 + (tab_curve_u8(TB_f2A3EC_6) - 0x80);
                        if (x_E2B0 >= 0x8000)
                            x_E2B0 = 0;
                        else
                            x_E2B0 = x_E2B0 << 8;
                        if (flag_ac_clutch_on)
                            x_E2AE = (uint16)tab_curve_u8(TB_f2A3EC_7) << 8;
                        else
                            x_E2AE = (uint16)tab_curve_u8(TB_f2A3EC_8) << 8;
                        x_E2AC = muldiv_u16_sat(x_E2AE, 0x8000 - iga_trim_blend, 0x8000 - x_E2B0);
                    } else
                        b_FD2C_0 = 1;
                }
                if (!b_FD2C_1) {
                    if (cfg_trans_auto)
                        w = c_7069E;
                    else
                        w = c_706A0;
                    if (n_32 > c_70C19 && v_4047F > c_70DE7 && tco > c_70D08 && w > n_vs_cru) {
                        ign_ramp_init_flag = 1;
                        tab_axis_x_u8_idx(TB_f2A3EC_9, n_32);
                        x_E3DC = tab_curve_u8_idx(TB_f2A3EC_10);
                        x_E3DE = tab_curve_u8_idx(TB_f2A3EC_11);
                        v_40858 = tab_curve_u16_idx(TB_f2A3EC_12);
                        b_FD34_13 = 1;
                    }
                }
                ST_SET(0, 0, 0, 0, 1, 0);
                warmup_enrich_stage = 0x10;
                _bfld(sys_flags_fd9a, 0x0007, 0x0004);
                i_FD98 = 0x400;
                if (!ign_ramp_init_flag)
                    iga_puc_deacc();
                else
                    b_FD2A_15 = 1;
            }
            iga_tra_knk = 0x80;
            lv_tra_iga = 0; ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; b_FD32_8 = 0; b_FD32_7 = 0; b_FD32_14 = 0;
            x_E3BE = 0;
        }
    } else if (opst_overrun) {
        if (ST_ON) {
            ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2;
            if (n_engine >= n_end_is) {
                if (flag_clutch_pressed)
                    ign_ramp_init_flag = 0;
                if (b_FD2A_15 && !ign_ramp_init_flag) {
                    b_FD2A_15 = 0;
                    iga_puc_deacc();
                }
                if ((b_FD2C_1 && n_32 >= ram_n_min_puc) ||
                    (!(n_32 < n_hys_puc + ram_n_min_puc || b_FD36_10) &&
                     (n_32 >= v_401AA || (n_32 < v_401AA && c_70E2F <= eng_rpm_accel)))) {
                    if (!b_FD2C_13) {
                        n_hys_puc = n_hys_min_puc;
                        b_FD2C_14 = 1;
                        cycnr_puc = 0;
                    }
                    b_FD2C_4 = b_FD2C_1;
                    b_FD2C_3 = !ign_ramp_init_flag;
                    b_FD2C_6 = 0;
                    if (b_FD2E_13 || b_FD30_2) {
                        ST_SET(0, 0, 0, 0, 0, 1);
                        warmup_enrich_stage = 0x20;
                        _bfld(sys_flags_fd9a, 0x0007, 0x0005);
                        i_FD98 = 0x100;
                        FLTACC |= 0x3F;
                        ST_FLTOR;
                        if (!b_FD2C_13) {
                            if (flag_at_in_gear)
                                n_hys_puc = c_70BE9;
                            else
                                n_hys_puc = c_70BE8;
                            b_FD2C_14 = 0;
                            cycnr_puc = c_70122;
                        }
                        b_FD3E_15 = 0; lv_cat_afr_puc_2 = 0; lv_cat_afr_puc_1 = 0; lv_cat_afr_hst_1 = 0; lv_cat_afr_ch_1 = 0; lv_cat_afr_sap_1 = 0;
                        lv_cat_afr_hst_2 = 0; lv_cat_afr_ch_2 = 0; lv_cat_afr_sap_2 = 0;
                        v_40C2C = 0; maf_int_puc = 0; maf_int_dly_sap_ch = 0; maf_int_dly_hst = 0;
                        v_40C70 &= 0xFFEF;
                        v_40DDE &= 0xFFEF;
                        x_E3E0 = c_70CB6;
                        x_E400 = c_708EE;
                        b_FD2C_5 = 0;
                        if (lv_cop_1)
                            t_cop_not_act_bank1 = 0;
                        ti_cop_1 = 0; ov_ti_cop_1 = 0; ti_cop_step_2_add_1 = 0;
                        ctr_t_cop_step_2_1 = 0;
                        ti_cop_cbk_1 = 0;
                        lv_t_cop_step2_1 = 0; lv_ci_cop_step2_1 = 0; lv_cop_cdn_beg_1 = 0; lv_cop_1 = 0; lv_cd_cop_1 = 0; lv_ci_cop_1 = 0;
                        if (lv_cop_2)
                            t_cop_not_act_bank2 = 0;
                        ti_cop_2 = 0; ov_ti_cop_2 = 0; ti_cop_step_2_add_2 = 0;
                        ctr_t_cop_step_2_2 = 0;
                        ti_cop_cbk_2 = 0;
                        lv_t_cop_step2_2 = 0; lv_ci_cop_step2_2 = 0; lv_cop_cdn_beg_2 = 0; lv_cop_2 = 0; lv_cd_cop_2 = 0; lv_ci_cop_2 = 0;
                        lam_bank_d4c_bit3_latch();
                        lam_bank_d52_reset();
                    }
                } else {
                    if (b_FD2C_3) {
                        b_FD2C_6 = 1;
                        b_FD2C_3 = 0;
                    }
                    b_FD30_2 = 0;
                    if (!b_FD2C_0) {
                        ST_CLRDIAG;
                    }
                }
            } else {
                ST_SET(0, 0, 1, 0, 0, 0);
                warmup_enrich_stage = 4;
                _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                i_FD98 = 0x80;
                b_FD2C_3 = 0;
                b_FD30_2 = 0;
                x_E3DC = 0;
                x_E3DE = 0;
                b_FD34_14 = 1;
                b_FD38_8 = 0;
                ST_CLRDIAG;
                ign_ramp_init_flag = 0;
                iga_ramp_decay_tmr = 0;
                b_FD2A_15 = 0;
                b_FD2C_5 = 0;
                b_FD2C_6 = 0;
                b_FD2E_12 = 1;
                if (tco < c_70CFF)
                    v_40F4E = c_70882;
                cat_ch3_idle_timer_reset();
                b_FD30_6 = 0;
                iga_ramp_decay_tmr = 0;
            }
        } else {
            ST_SET(0, 0, 0, 1, 0, 0);
            warmup_enrich_stage = 8;
            _bfld(sys_flags_fd9a, 0x0007, 0x0003);
            i_FD98 = 0x800;
            b_FD2C_3 = 0;
            b_FD30_2 = 0;
            x_E3DC = 0;
            x_E3DE = 0;
            ST_CRANKSTOP;
            ST_CLRDIAG;
            ign_ramp_init_flag = 0;
            iga_ramp_decay_tmr = 0;
            b_FD2A_15 = 0;
            b_FD2C_5 = 0;
            b_FD2C_6 = 0;
            if (tco < c_70CFF)
                v_40F4E = c_70882;
            cat_ch3_pl_timer_reset();
            b_FD30_6 = 0;
            iga_ramp_decay_tmr = 0;
        }
    } else if (opst_puc) {
        if (!ST_ON) {
            ST_SET(0, 0, 0, 1, 0, 0);
            warmup_enrich_stage = 8;
            _bfld(sys_flags_fd9a, 0x0007, 0x0003);
            i_FD98 = 0x2000;
            FLTACC &= 0xC0;
            ST_FLTOR;
            b_FD2C_3 = 0;
            b_FD30_2 = 0;
            lv_reac = 1;
            fuel_wf_flag_fd4c13_set();
            maf_int_dly_puc_max_calc();
            x_E400 = 0;
            ST_CLRDIAG;
            ign_ramp_init_flag = 0;
            iga_ramp_decay_tmr = 0;
            b_FD2A_15 = 0;
            lam_bank_d4c_bit4_latch();
            v_40F4E = c_70892;
            cat_ch3_pl_timer_reset();
            b_FD30_6 = 0;
            iga_ramp_decay_tmr = 0;
        } else {
            if ((ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2) || b_FD36_10 || n_32 < ram_n_min_puc) {
                if (n_engine >= n_end_is) {
                    ST_SET(0, 0, 0, 0, 1, 0);
                    warmup_enrich_stage = 0x10;
                    _bfld(sys_flags_fd9a, 0x0007, 0x0004);
                    i_FD98 = 0x200;
                } else {
                    ST_SET(0, 0, 1, 0, 0, 0);
                    warmup_enrich_stage = 4;
                    _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                    i_FD98 = 0x1000;
                    b_FD34_14 = 1;
                    b_FD38_8 = 0;
                    b_FD2E_12 = 1;
                    cat_ch3_idle_timer_reset();
                }
                FLTACC &= 0xC0;
                ST_FLTOR;
                b_FD2C_3 = 0;
                b_FD30_2 = 0;
                ign_ramp_hold_flag = 1;
                lv_reac = 1;
                fuel_wf_flag_fd4c13_set();
                maf_int_dly_puc_max_calc();
                x_E400 = 0;
                ST_CLRDIAG;
                ign_ramp_init_flag = 0;
                iga_ramp_decay_tmr = 0;
                b_FD2A_15 = 0;
                lam_bank_d4c_bit4_latch();
                v_40F4E = c_70892;
                b_FD30_6 = 0;
                iga_ramp_decay_tmr = 0;
            }
        }
    } else if (opst_idle) {
        if (n_32 < c_70BF2) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            _bfld(sys_flags_fd9a, 0x0007, 0x0001);
            i_FD98 = 8;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            ti_ast = 0;
            b_FD4E_2 = 0; b_FD4E_3 = 0;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            x_E3C8 = 0;
            cps_flags = 0;
            i_FD92 = 0;
            lam_mv_dif_cp = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            ov_fac_ramp_cp = 0x10;
            b_FD24_13 = 0;
            b_FDCE_9 = 0;
            if (!b_FD8C_12)
                b_FDCC_9 = 0;
            x_E3A8 = 0; x_E3CC = 0; x_E3AA = 0; x_E41A = 0;
            flag_ac_clutch_on = 0; ac_delay_curve_armed = 0; ac_delay_curve_armed = 0; flag_ac_delay_armed = 0; b_FD9E_14 = 0;
            ch_2_timer_reset();
            iga_lgrd_ch();
            ST_ADAPT;
            b_FD30_5 = 1;
            b_FD38_8 = 0;
        } else if (!ST_ON) {
            ST_SET(0, 0, 0, 1, 0, 0);
            warmup_enrich_stage = 8;
            _bfld(sys_flags_fd9a, 0x0007, 0x0003);
            i_FD98 = 0x10;
            ST_CRANKSTOP;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            cat_ch3_pl_timer_reset();
            b_FD76_13 = 0;
            i_FBA4 = 0;
            td_mpl = 0;
            x_E4BA = 0;
            ST_ADAPT;
            b_FD30_5 = 1;
            b_FD2E_12 = 1;
            b_FD4E_0 = 1;
            x_E3C2 = 0;
            b_FD38_8 = 0;
#if SW_GEN >= 430055
            v_40189 = 0;
#endif
        } else if (n_engine >= n_end_is) {
            ST_SET(0, 0, 0, 0, 1, 0);
            warmup_enrich_stage = 0x10;
            _bfld(sys_flags_fd9a, 0x0007, 0x0004);
            i_FD98 = 0x40;
            ST_CRANKSTOP;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            b_FD76_13 = 0;
            i_FBA4 = 0;
            td_mpl = 0;
            x_E4BA = 0;
            iga_puc_deacc();
            b_FD2C_5 = 1;
            ST_ADAPT;
            b_FD30_5 = 1;
            b_FD4E_0 = 1;
            x_E3C2 = 0;
            b_FD38_8 = 0;
#if SW_GEN >= 430055
            v_40189 = 0;
#endif
        } else if (lv_reac)
            ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2;
    } else if (opst_start) {
        if (n_32 >= n_max_tol_st) {
            if (!ST_ON) {
                ST_SET(0, 0, 0, 1, 0, 0);
                warmup_enrich_stage = 8;
                _bfld(sys_flags_fd9a, 0x0007, 0x0003);
                i_FD98 = 1;
                isapwm_i_limit();
                b_FD76_13 = 0;
                i_FBA4 = 0;
                td_mpl = 0;
                x_E4BA = 0;
                cat_ch3_pl_timer_reset();
                b_FD4E_0 = 1;
                x_E3C2 = 0;
            } else {
                ST_SET(0, 0, 1, 0, 0, 0);
                warmup_enrich_stage = 4;
                _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                i_FD98 = 4;
                b_FD34_15 = 1;
                b_FD38_2 = 0;
                b_FD34_14 = 1;
                b_FD38_8 = 0;
                cat_ch3_idle_timer_reset();
                b_FD4E_0 = 0;
                x_E3C2 = c_70CC8;
            }
            lv_ast = 1;
            fuel_wallfilm_start_init();
            b_FD4C_14 = 0;
            x_E416 = c_70CA5;
            cycnr_st = 0;
            x_E3D0 = c_70912;
            maf_ign = maf;
            ram_maf_iga = maf;
            b_FD42_7 = 0;
            if (cfg_o2_dn_present)
                x_E406 = c_70970;
            t_ast = 0;
            x_E3C8 = c_70850;
            state_t_sdl_cp = 1;
            b_FD94_13 = 1;
            b_FD94_7 = 1;
#if SW_GEN >= 430055
            _atomic(1);
#endif
            _bfld(cps_flags, 0x007F, 0x0001);
#if SW_GEN >= 430055
            _atomic(1);
#endif
            _bfld(cps_flags, 0x0F00, 0x0100);
            cppwm = 0;
            cp_purge_fac = 0;
            cp_lam_adapt_err = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            sum_p_ramp_intr_1 = sum_p_jump_1;
            sum_p_ramp_intr_2 = sum_p_jump_2;
            sum_crlc_ti_ad_fac_clc_1 = 0;
            sum_crlc_ti_ad_add_clc_2 = 0;
            sum_crlc_ti_ad_fac_clc_1 = 0;
            sum_crlc_ti_ad_add_clc_2 = 0;
            v_4012A = 0;
            ov_fac_ramp_cp = 0x10;
            b_FD24_13 = 0;
            tab_axis_x_u8_idx(TB_f2A3EC_13, toil);
            x_E3FA = tab_curve_u8_idx(TB_f2A3EC_14);
            tab_axis_x_u8(TB_f2A3EC_15, tco_st);
            tab_axis_y_u16(TB_f2A3EC_16, km_ctr);
#if SW_GEN >= 430055
            if (cfg_trans_auto) {
                cam_sp_add_in_ch_2_is = tab_map_u8(TB_f2A3EC_17) - 0x80;
                cam_sp_add_ex_ch_2_is = tab_map_u8(TB_f2A3EC_18) - 0x80;
            } else {
                cam_sp_add_in_ch_2_is = tab_map_u8(TB_f2A3EC_19) - 0x80;
                cam_sp_add_ex_ch_2_is = tab_map_u8(TB_f2A3EC_20) - 0x80;
            }
#else
            cam_sp_add_in_ch_2_is = tab_map_u8(TB_f2A3EC_17) - 0x80;
            cam_sp_add_ex_ch_2_is = tab_map_u8(TB_f2A3EC_18) - 0x80;
#endif
            v_4020C = tab_map_u8(TB_f2A3EC_21) - 0x80;
            x_E3FC = c_70846;
            ac_delay_curve_armed = 1;
            x_E3CC = c_70ACA;
#if SW_GEN >= 430055
            v_40189 = c_70B44;
            if ((v_40188 = tab_dcurve_b_u8(c_6C6CC, tco_st)) == 0)
                lv_er_delay_st = 0;
            else
                lv_er_delay_st = 1;
#else
            b37_FD28_9 = 1;
            if (x37_E384 < c37_7012E) {
                x37_E384 = c37_7012E;
                b37_FD28_8 = 1;
            }
#endif
            sa_diag();
            if (cfg_sa_diag_dis)
                opst_x_e13c_reset_max();
            fsd_stop_max();
            ds2_adapt_init_and_reset();
            maf_kgh_diag = c_7075A;
            b_FD48_3 = 1;
            ch_2_time_calc();
            if (v_4047F <= c_70DD4) {
                tab_axis_x_u8(TB_f2A3EC_22, tco_st);
                tab_axis_y_u16(TB_f2A3EC_16, km_ctr);
                if ((x_E40C = tab_map_u16(TB_f2A3EC_23)) != 0) {
                    tab_axis_x_u8(TB_f2A3EC_24, tco_st);
                    tab_axis_y_u16(TB_f2A3EC_16, km_ctr);
                    if (flag_at_in_gear)
                        v_4090E = tab_map_u16(TB_f2A3EC_25);
                    else
                        v_4090E = tab_map_u16(TB_f2A3EC_26);
                    b_FD38_9 = 1;
                    if (v_4047F > c_70DD5) {
                        b_FD38_4 = 1;
                        v_4090E = mulfrac_u16(v_4090E, (uint16)c_70B54 << 8);
                    } else
                        b_FD38_4 = 0;
                    v_40912 = (uint16)c_70C25 << 3;
                    v_401F5 = 0;
                    b_FD38_5 = 0;
                }
            } else {
                v_4090E = 0;
                b_FD38_9 = 0;
                b_FD38_4 = 0;
            }
            v_40910 = v_4090E;
            opst_flag_fd5c1_set();
#if SW_GEN >= 430055
            b_FD50_12 = 0;
#endif
#if SW_GEN >= 430064
            lam_bank_accum_zero();
#endif
#if SW_GEN >= 430066
            tco_st_diag_reset();
            tco_diag_bounds_init_b();
#endif
#if SW_GEN >= 430056
            x_u32_E582 = (uint32)(t_tooth_max = c_70914) * 20;
            x_E586 = c_70914 >> 13;
            lv_ebr_det_act = 0;
            crk_vld_teeth = c_70B2B;
            v_40157 = f_51174(v_40157, sub_u8_sat(c_70C2C, i_FBE0));
            v_40156 = c_70C2D;
            i_FBE0 = c_70C2C;
#endif
        } else
            map_calc_tco();
    }
    b_FD2E_0 = tq_limit_mode == 2;
#if SW_GEN >= 430055
    b_FD2E_1 = tq_limit_mode == 5;
#endif
}

extern uint8 tab_dcurve_b_u8_idx(uint16 t, uint16 x);
/* eng_thermal_rpm_limit: eng_therm_lim_stage from the v_4017E stage sequence, the maps into tco_sp/v_40181 and the ectpwm_tco_i
   integrator; v_407E8 is eng_therm_lim_stage scaled by 100/256. */
extern const uint8 c_70CD3, c_70CD8, c_70CE3, c_70CE4, c_70CFD, c_70D12, c_70D13, c_70D14, c_70D42, c_70D44, c_70D46, c_70D47, c_70E1E, c_70E1F, c_70E20;
extern const sint8 c_70E36, c_tam_sub;
extern sint8 tam; /* 430069: 0x40101 */
extern sint8 ectpwm_tco_p; /* 430069: 0x40182 */
extern sint8 v_40183;
extern uint8 tco_sp; /* 430069: 0x40184 */
extern uint8 v_4017E, v_40181, tia;
extern sint8 sub_s8_sat_lo(sint8 a, uint8 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);
void eng_thermal_rpm_limit(void) /* 430069: 0x293DC; name inferred */
{
	sint16 w, t;
	sint8 s;

	if (v_411C0 < dist_min) {
		if (!b_FD28_14 && tco < c_70CFD)
			eng_therm_lim_stage = 3;
		else {
			eng_therm_lim_stage = 0xFF;
			b_FD28_14 = 1;
		}
	} else {
		if (!c_conf_cru_main_swi) {
			if (b_FDBA_14)
				s = tam;
			else if (can_rx_slot1_valid)
				s = c_tam_sub;
			else
				s = tam;
		} else
			s = c_tam_sub;
		if (toil < c_70E20 || s < c_70E36 || tia < c_70D46) {
			if (v_4017E == 4)
				v_4017E = 1;
			else {
				tco_sp = c_70D14;
				v_4017E = 0;
			}
		} else
			v_4017E = 4;
		switch (v_4017E) {
		case 1:
			if (sub_u8_sat(c_70E20, c_70E1E) > toil) {
				tco_sp = c_70D14;
				break;
			}
			v_4017E = 2;
		case 2:
			if (s < sub_s8_sat_lo(c_70E36, c_70CD3)) {
				tco_sp = c_70D14;
				break;
			}
			v_4017E = 3;
		case 3:
			if (sub_u8_sat(c_70D46, c_70D47) > tia) {
				tco_sp = c_70D14;
				break;
			}
			v_4017E = 4;
		case 4:
			tab_axis_x_u8_idx(TB_f293DC_1, n_32);
			tab_axis_y_u8_idx(TB_f293DC_2, (uint8)(maf_sub_diag >> 8));
			if (cfg_can_egs_present)
				tco_sp = tab_map_u8_idx(TB_f293DC_3);
			else
				tco_sp = tab_map_u8_idx(TB_f293DC_4);
		}
		if (v_40434 >= c_70E1F || (v_40434 >= c_70E20 && tia > c_70D44))
			b_FD28_15 = 1;
		else if (sub_u8_sat(c_70E1F, c_70E1E) > v_40434 || (v_40434 >= c_70E20 && sub_u8_sat(c_70D44, c_70D42) > tia)
			 || sub_u8_sat(c_70E20, c_70E1E) > v_40434)
			b_FD28_15 = 0;
		if (b_FD28_15 && tco_sp > c_70D13)
			tco_sp = c_70D13;
		if (cfg_o2_dn_present) {
			if (tco_raw > c_70CE4)
				b_FD2A_0 = 1;
			else if (sub_u8_sat(c_70CE4, c_70CE3) > tco_raw)
				b_FD2A_0 = 0;
		} else
			b_FD2A_0 = 0;
		if (b_FD2A_0 && tco_sp > c_70D12)
			tco_sp = c_70D12;
		if (b_FD1C_14 && tco_sp > c_70CD8)
			tco_sp = c_70CD8;
		tab_axis_x_u8_idx(TB_f293DC_5, n_32);
		tab_axis_y_u8_idx(TB_f293DC_6, tco_sp);
		v_40181 = tab_map_u8_idx(TB_f293DC_7);
		if (!b_FDC0_9) {
			v_40183 = sub_s8_sat(tco_sp, tco);
			tab_axis_x_u8(TB_f293DC_8, (uint8)(v_40183 + 0x80));
			ectpwm_tco_p = tab_curve_u8(TB_f293DC_9) + 0x80;
			ectpwm_tco_i = add_s16_sat(ectpwm_tco_i, (sint16)(sint8)(tab_curve_u8(TB_f293DC_10) + 0x80) << 5);
			w = v_40181 + ectpwm_tco_p;
		} else
			w = v_40181;
		if (w < 3) {
			if (!b_FDC0_9 && (sint16)ectpwm_tco_i < 0)
				ectpwm_tco_i = 0;
			eng_therm_lim_stage = 3;
		} else if (w > 0xFF) {
			if (!b_FDC0_9 && (sint16)ectpwm_tco_i > 0)
				ectpwm_tco_i = 0;
			eng_therm_lim_stage = 0xFF;
		} else if (!b_FDC0_9) {
			t = ((sint16)ectpwm_tco_i >> 8) + w;
			if (t < 3) {
				ectpwm_tco_i = (3 - w) << 8;
				eng_therm_lim_stage = 3;
			} else if (t > 0xFF) {
				ectpwm_tco_i = (0xFF - w) << 8;
				eng_therm_lim_stage = 0xFF;
			} else
				eng_therm_lim_stage = t;
		} else
			eng_therm_lim_stage = w;
	}
	if (eng_therm_lim_stage > 6)
		b_FD2A_1 = 1;
	if (b_FD8C_2) {
		if (v_4017F >= 3) {
			if (v_4017F > 0xFF)
				eng_therm_lim_stage = 0xFF;
			else
				eng_therm_lim_stage = v_4017F;
		} else
			eng_therm_lim_stage = 3;
	}
	v_407E8 = (uint16)(((uint32)((uint16)eng_therm_lim_stage << 8) * 0x64) >> 16);
}

/* eng_rough_run_segment_calc: per-cylinder step (k = c_6C69C[cyl_idx_bank_ofs]) unless flt_crank_sensor, flt_crank_cam_sync, flt_maf_sensor or x_E1F2 = 0xFFFF:
   v_40800[cyl_idx_knock] from the map over n_engine and maf_hi8, v_4080C[k] from the differences of the samples v_40818,
   and v_407F4[k] filtered towards v_4080C[k] / v_40800[k] while the cylinder's bit is set in v_407F2.
   Otherwise the bit is cleared and v_40800[cyl_idx_knock] = 0x8000. */
extern uint16 v_407F2, v_40818[];
extern sint16 v_40800[];
extern sint16 v_4080C[];
extern const uint8 c_6C69C[], c_6C690[], c_6C66C[], c_6C684[], tab_6C678[12], c_70B31;
extern uint16 mul_u16_shr8_sat15(uint16 a, uint16 b);
extern sint16 mul_s16_u16_sat(uint16 a, uint16 b);
void eng_rough_run_segment_calc(void) /* 430069: 0x29A00; name inferred */
{
	uint16 s;
	sint16 d, e;
	uint8 k;

	k = c_6C69C[cyl_idx_bank_ofs];
	if (!flt_crank_sensor && !flt_crank_cam_sync && !flt_maf_sensor && x_E1F2 != 0xFFFF) {
		v_407F2 |= c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
		s = x_E1F2;
		tab_axis_x_u16(TB_f29A00_1, n_engine);
		tab_axis_y_u8(TB_f29A00_2, maf_hi8);
		v_40800[cyl_idx_knock] = -mul_u16_shr8_sat15(tab_map_u16(TB_f29A00_3), fac_thd_er_is_diag << 1);
		d = mul_s16_u16_sat(sub_u16_s16_sat(v_40818[c_6C66C[cyl_idx_bank_ofs]], v_40818[tab_6C678[cyl_idx_bank_ofs]]), 6);
		e = sub_u16_s16_sat(v_40818[c_6C684[cyl_idx_bank_ofs]], s);
		v_4080C[k] = sub_s16_sat(d, e);
		if (c_6C6A8[c_6C66C[cyl_idx_bank_ofs]] & v_407F2) {
#if SW_GEN >= 430055
			v_407F4[k] = lerp_s16(v_407F4[k], div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]), (uint16)c_70B31 << 8);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
			v_407F4[k] = lerp_u16(v_407F4[k] + OFS16_ZERO, div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]) + OFS16_ZERO,
				(uint16)c_70B31 << 8) + OFS16_ZERO;
#endif
		}
		v_40818[cyl_idx_knock] = s;
	} else {
		v_407F2 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
		v_40800[cyl_idx_knock] = 0x8000;
	}
}

/* disa_flap_ctrl_update (037 0x4A3DA): a tia-corrected engine speed and maf, each latched into v_411BC / v_411BA once it
   moves by more than its threshold, select a map that sets or clears lv_vim (copied to b_FDCC_13 unless
   b_FD8C_6 holds it); cleared during start (opst_stop / opst_start) or below the c_70D0D coolant threshold. */
extern const uint16 c_707A4;
extern const uint8 c_70BC8, c_70D0D;
extern void tab_axis_x_u16_idx(uint32 p, uint16 v);
void disa_flap_ctrl_update(void) /* 430069: 0x2FED6; name inferred */
{
	uint16 n;

	tab_axis_x_u8(TB_f2FED6_1, tia);
	n = add_u16_s16_sat(n_engine, tab_curve_u16(TB_f2FED6_2) - 0x400);
	if (absdiff_u16(n, v_411BC) > c_707A4)
		v_411BC = n;
	if (absdiff_u16(maf, v_411BA) > (uint16)c_70BC8 << 8)
		v_411BA = maf;
	if (opst_stop || opst_start || tco < c_70D0D) {
		lv_vim = 0;
		if (!b_FD8C_6)
			b_FDCC_13 = 0;
	} else {
		tab_axis_y_u16_idx(TB_f2FED6_3, n);
		if (tab_curve_u8_idx(TB_f2FED6_4) > x_E34B) {
			tab_axis_y_u16_idx(TB_f2FED6_5, v_411BC);
			tab_axis_x_u16_idx(TB_f2FED6_6, v_411BA);
			if (tab_map_u8_idx(TB_f2FED6_7) == 0) {
				lv_vim = 0;
				if (!b_FD8C_6)
					b_FDCC_13 = 0;
			} else {
				lv_vim = 1;
				if (!b_FD8C_6)
					b_FDCC_13 = 1;
			}
		} else {
			tab_axis_y_u16_idx(TB_f2FED6_5, v_411BC);
			if (tab_curve_u8_idx(TB_f2FED6_8) == 0) {
				lv_vim = 0;
				if (!b_FD8C_6)
					b_FDCC_13 = 0;
			} else {
				lv_vim = 1;
				if (!b_FD8C_6)
					b_FDCC_13 = 1;
			}
		}
	}
}

/* opstate_ac_load_fsm (037 f37_3EFC8): per-call checks of thr against the curves TB_f3D3AA_1/2 (b_FD38_14, b_FD42_13
   with ac_delay on its rising edge, lv_rly_acc_trig_vl at c_70C3E), the five-state machine v_4117E (0 wait for
   !b_FD34_10, 1 armed, 2 release lv_fl / gear-dependent limit t_max_fl, 3 holding, 4 done) and the difference
   pvs_grd of pvs and v_40FFC with its limit flags (b_FD42_14/15, b_FD44_0/10, lv_lam_slow, b_FD2A_12).  Twin by its
   caller sched_task_slow_diag's C (both versions) and link order; the only real difference is the v_40189 gate, 430069 only. */
extern uint8 v_40418;
extern uint16 t_max_fl; /* 430069: 0xE426 */
extern uint16 x_E3E2;
extern volatile uint16 pvs; /* 430069: 0xE34A */   /* volatile: the stock reuses r4 after `cmp r4, [0x8FFC]` (no R1.2l hold) */
extern const uint8 c_70C3E, c_70C12, c_70BF4, c_70DD8, c_70BFB, c_70C48, c_70C44, c_70C9D, c_70C3F;
extern const uint16 c_70712, c_707F8;
extern bit b_FD44_10, b_FD44_2;
extern void ac_delay(void), pvs_grd_min_adapt(void);
#if SW_GEN >= 430055
#define F3D3AA_GATE   (!v_40189)
#else
#define F3D3AA_GATE   1
#endif
void opstate_ac_load_fsm(void) /* 430069: 0x3D3AA; name inferred */
{
	b_FD44_10 = 0;
	b_FD42_14 = 0;
	b_FD42_15 = 0;
	b_FD44_0 = 0;
	if (!lv_ct) {
		tab_axis_y_u16_idx(TB_f3D3AA_0, n_engine);
		if (tab_curve_u8_idx(TB_f3D3AA_1) < thr)
			b_FD38_14 = 1;
		else
			b_FD38_14 = 0;
		if (tab_curve_u8_idx(TB_f3D3AA_2) <= thr) {
			if (!b_FD42_13)
				ac_delay();
			b_FD42_13 = 1;
		} else
			b_FD42_13 = 0;
		if (thr >= c_70C3E) {
			if (!lv_rly_acc_trig_vl) {
				ac_delay();
				lv_rly_acc_trig_vl = 1;
			}
		} else
			lv_rly_acc_trig_vl = 0;
		switch (v_4117E) {
		case 0:
			if (!b_FD34_10)
				v_4117E = 1;
			break;
		case 1:
			if (b_FD42_13 && n_32 >= c_70C12 && (lam_mv_dif_cp >= c_70712 || n_32 >= c_70BF4)) {
				lv_fl = 1;
				v_4117E = 2;
			}
			break;
		case 2:
			if (!b_FD42_13 || n_32 < c_70C12) {
				lv_fl = 0;
				ti_fl = 0;
				v_4117E = 1;
			} else if (v_4047F > c_70DD8 && n_32 < c_70BFB) {
				if (cfg_trans_auto)
					t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_3, gear);
				else
					t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_4, gear);
				b_FD44_6 = 0;
				v_4117E = 3;
				if (cfg_trans_auto)
					v_40418 = gear;
			}
			break;
		case 3:
			if (!b_FD42_13 || n_32 < c_70C12) {
				lv_fl = 0;
				ti_fl = 0;
				v_4117E = 1;
			} else if (n_32 > c_70BFB) {
				t_max_fl = 0;
				v_4117E = 2;
			} else if (cfg_trans_auto && v_40418 != gear) {
				t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_4, gear);
				b_FD44_6 = 0;
				v_40418 = gear;
			} else if (b_FD44_6) {
				lv_fl = 0;
				ti_fl = 0;
				v_4117E = 4;
			}
			break;
		case 4:
			if (!b_FD42_13 || n_32 < c_70C12)
				v_4117E = 1;
			else if (n_32 > c_70BFB) {
				v_4117E = 2;
				lv_fl = 1;
			}
			break;
		}
	} else {
		lv_fl = 0;
		ti_fl = 0;
	}
	if (pvs < v_40FFC) {
		b_FD42_15 = 1;
		pvs_grd = v_40FFC - pvs;
		if (x_E349 >= c_70C48)
			b_FD44_0 = 1;
		if (x_E349 > c_70C44 && !lv_lam_slow) {
			lv_lam_slow = 1;
			x_E3E2 = c_70C9D;
		}
		if (F3D3AA_GATE) {
			tab_axis_x_u8(TB_f3D3AA_5, x_E34D);
			if (tab_curve_u8(TB_f3D3AA_6) <= x_E349 && ac_load_delay_tmr < c_707F8) {
				ac_load_delay_tmr = c_707F8;
				b_FD2A_12 = 1;
			}
		}
	} else {
		pvs_grd = pvs - v_40FFC;
		tab_axis_x_u8_idx(TB_f3D3AA_7, n_32);
		if (tab_curve_u8_idx(TB_f3D3AA_8) <= x_E349)
			b_FD42_14 = 1;
		if (x_E349 < c_70C3F)
			b_FD42_15 = 1;
		else
			b_FD42_15 = 0;
		tab_axis_x_u8_idx(TB_f3D3AA_9, n_32);
		if (tab_curve_u8_idx(TB_f3D3AA_10) <= x_E349)
			b_FD44_10 = 1;
		pvs_grd_min_adapt();
		if (F3D3AA_GATE) {
			tab_axis_x_u8(TB_f3D3AA_5, x_E34D);
			if (tab_curve_u8(TB_f3D3AA_11) <= x_E349 && ac_load_delay_tmr < c_707F8) {
				ac_load_delay_tmr = c_707F8;
				b_FD2A_12 = 1;
			}
		}
	}
}

static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
static inline bit any2(bit a, bit b) { return a || b; }

extern const uint8 c_70DF1, c_70DF2, c_70B1F;
extern uint8 f_51A16(uint16 a, uint16 b);
extern uint8 ZEROS_FF1C;

extern uint8 v_400D9;
extern sint8 iga_aj; /* 430069: 0x400DB */
extern sint16 t_seg_grd; /* 430069: 0x406EC */
extern sint16 t_seg_grd_end_thd; /* 430069: 0x406EE */
extern sint16 t_seg_grd_st_thd; /* 430069: 0x406F0 */
extern uint16 x_E3B6;
extern const uint16 c_70774;
extern const uint8 c_70B68, c_70B69, c_70BEF, c_70C0E, c_70C26, c_70C70, c_70C88, c_70CA2, c_70CF6, c_70DD0, c_70DE0;
#if SW_GEN >= 430055
extern const uint8 c_70B16, c_70DE1;
#endif
extern sint8 f_5169A(sint8 a, uint8 b);
extern sint8 f_51BEC(sint8 a, uint8 b);

void opstate_overrun_fuel_adapt(void) /* 430069: 0x1D342; name inferred */
{
	sint16 d;
	uint16 a, b;

	if (opst_part_load && !flt_crank_sensor &&
	    !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6 &&
	    !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
	    tco > c_70CF6 &&
	    n_32 > c_70C0E && n_32 < c_70BEF &&
#if SW_GEN >= 430055
	    v_4047F < c_70DD0 && (sint16)v_4047F > (cfg_trans_smg ? (sint16)c_70DE1 : (sint16)c_70DE0) &&
#else
	    v_4047F > c_70DE0 && v_4047F < c_70DD0 &&
#endif
	    !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6) {
		if (n_32 <= c_70C26) {
			a = cyl_period_ticks[cyl_idx_cur];
			b = cyl_period_ticks[cyl_idx_knock];
		} else {
			a = x_E0F6;
			b = x_E0F8;
		}
		d = f_51B8E(a, b);
		if (d >= 0) {
			if (d < 0x1FFF) d <<= 2;
			else d = 0x7FFF;
		} else {
			if (d >= -0x1FFF) d <<= 2;
			else d = -0x8000;
		}
		t_seg_grd = f_51308(d, a);
		tab_axis_x_u16(CAL_1D1610, n_engine);
		if (tq_limit_mode != 0) {
			x_E3B4 = 0;
			iga_ramp_lim_active = 0;
			b_FD1A_3 = 0;
			lv_aj_act = 0;
			iga_aj_cor = 0;
		} else if (!lv_aj_act) {
			if (!b_FD1A_1 && state_cc_aj) {
#if SW_GEN >= 430055
				if (c_70B16 != 0)
					tab_axis_y_u8(CAL_1D0815, (uint8)(maf_sub_diag_ref >> 8));
				else
#endif
					tab_axis_y_u8(CAL_1D0815, x_E33B);
				if (aj_trig < c_70C70 && aj_trig != 0) {
					t_seg_grd_st_thd = tab_map_u16(CAL_1F078E) + 0x8000;
					if (t_seg_grd < t_seg_grd_st_thd) {
						t_seg_grd_end_thd = tab_curve_u16(CAL_1F073E) + 0x8000;
						if (t_seg_grd <= t_seg_grd_end_thd) {
							aj_trig++;
							iga_ramp_lim_active = 0;
							lv_aj_act = 1;
							if (cfg_trans_auto)
								x_E3B4 = f_51A16(v_400D9, c_70DF1);
							else
								x_E3B4 = f_51A16(v_400D9, c_70DF2);
						}
					}
				} else if (!b_FD1A_4 && b_FD1A_2) {
					t_seg_grd_st_thd = tab_map_u16(CAL_1F0752) + 0x8000;
					if (t_seg_grd < t_seg_grd_st_thd) {
						t_seg_grd_end_thd = tab_curve_u16(CAL_1F073E) + 0x8000;
						if (t_seg_grd <= t_seg_grd_end_thd && maf > c_70774) {
							aj_trig = 1;
							iga_ramp_lim_active = 0;
							lv_aj_act = 1;
#if SW_GEN >= 430055
							if (!cfg_trans_smg) {
#endif
								if (flag_clutch_pressed)
									gear_aj = 0;
								else
									gear_aj = gear;
#if SW_GEN >= 430055
							} else {
								switch (can_rx_gear_sel) {
								case 0: gear_aj = 0; break;
								case 1: gear_aj = 1; break;
								case 2: gear_aj = 2; break;
								case 3: gear_aj = 3; break;
								case 4: gear_aj = 4; break;
								case 5:
								case 6: gear_aj = 5; break;
								case 7: gear_aj = 1; break;
								default: gear_aj = 1; break;
								}
							}
#endif
							b_FD1A_3 = 1;
							tab_axis_x_u8_idx(CAL_1D00F1, gear_aj);
							if (cfg_trans_auto) {
								v_400D8 = tab_curve_u8_idx(CAL_1D1E2D);
								v_400D9 = tab_curve_u8_idx(CAL_1D1E45);
								overrun_fuel_ad_step = tab_curve_u8_idx(CAL_1D1E39);
							} else {
								v_400D8 = tab_curve_u8_idx(CAL_1D1E33);
								v_400D9 = tab_curve_u8_idx(CAL_1D1E4B);
								overrun_fuel_ad_step = tab_curve_u8_idx(CAL_1D1E3F);
							}
							x_E3B2 = c_70CA2;
							x_E3B4 = v_400D9;
							if (c_70C88 != 0) {
								b_FD1A_4 = 1;
								x_E3B6 = c_70C88;
							}
						}
					}
				}
			}
		} else {
			t_seg_grd_end_thd = tab_curve_u16(CAL_1F073E) + 0x8000;
			if (t_seg_grd > t_seg_grd_end_thd || !state_cc_aj) {
				x_E3B4 = 0;
				iga_ramp_lim_active = 1;
				lv_aj_act = 0;
				iga_aj_cor = 0;
				if (v_400D8 != 0) {
					b_FD1A_1 = 1;
					x_E3B8 = v_400D8;
				}
				if (aj_trig > 1) {
					if (cfg_trans_auto)
						overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
					else
						overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
				}
				t_iga_inc_aj_resi = (uint16)overrun_fuel_ad_step << 8;
			}
		}
		if (lv_aj_act) {
			tab_axis_x_u8_idx(CAL_1D007D, n_32);
			d = f_51BEC(iga_aj_cor, tab_curve_u8_idx(CAL_1D198E));
			tab_axis_x_u8(CAL_1D048A, n_32);
#if SW_GEN >= 430055
			if (c_70B16 != 0)
				tab_axis_y_u16(CAL_1D0F52, maf_sub_diag_ref);
			else
#endif
				tab_axis_y_u16(CAL_1D0F52, maf);
			a = tab_map_u8(CAL_1D2D0D);
			iga_aj = (sint8)(f_51516(x_E305, (sint16)tab_map_u8(CAL_1D2CDD) - (sint16)(uint8)a, 0x00FF) + a);
			iga_aj = iga_aj + 0x80;
			if (aj_trig > 2)
				iga_aj_cor = f_5169A(iga_aj, c_70B69);
			else if (aj_trig == 2)
				iga_aj_cor = f_5169A(iga_aj, c_70B68);
			else
				iga_aj_cor = iga_aj;
			if (d > iga_aj_cor)
				iga_aj_cor = (sint8)d;
		}
	} else {
		if (lv_aj_act || iga_ramp_lim_active) {
			x_E3B2 = 0;
			x_E3B4 = 0;
			x_E3F8 = 0;
			aj_trig = 0;
			iga_ramp_lim_active = 0;
			b_FD1A_3 = 0;
			lv_aj_act = 0;
			iga_aj_cor = 0;
			b_FD1A_2 = 0;
		}
	}
}

void opstate_overrun_exit_a(void) /* 430069: 0x1D872; name inferred */
{
	x_E3B4 = 0;
	if (aj_trig > 1) {
		if (cfg_trans_auto)
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
		else
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
	}
	t_iga_inc_aj_resi = (uint16)overrun_fuel_ad_step << 8;
	aj_trig = 0;
	iga_ramp_lim_active = 1;
	lv_aj_act = 0;
	iga_aj_cor = 0;
	b_FD1A_3 = 0;
}

void opstate_overrun_exit_b(void) /* 430069: 0x1D8BE; name inferred */
{
	x_E3B4 = 0;
	iga_ramp_lim_active = 1;
	lv_aj_act = 0;
	iga_aj_cor = 0;
	if (v_400D8 != 0) {
		b_FD1A_1 = 1;
		x_E3B8 = v_400D8;
	}
	if (aj_trig > 1) {
		if (cfg_trans_auto)
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
		else
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
	}
	t_iga_inc_aj_resi = (uint16)overrun_fuel_ad_step << 8;
}


/* opstate_start_seq_update: three-step sequencer in ds2_mem_write_tmr. Step 1 clears the counters v_401E5/v_401E6 and does the same
   bit set-up as tipr_syn_calc's else branch (b_FD34_3, fcut_req_overrun = 0x3F, cyl_fuel_cut_mask, fcut_cyl1_req..fcut_cyl6_req and
   the six ORs), clears ecu_diag_mode_flags bit 1 and goes to step 2. Step 2 counts v_401E5 to 0x50 (then step 3),
   counting v_401E6 while n_engine > 0x1388 and clearing it otherwise. Step 3 sets immo_flash_prog_sig from immo_code_word
   (0xFEFE -> 0xEEEE, 0xECEC -> 0xCCCC) once v_401E6 > 0x28, else 0, and ends at step 4. */
extern uint8 v_401E5, v_401E6;
void opstate_start_seq_update(void) /* 430069: 0x2EB2E; name inferred */
{
	switch (ds2_mem_write_tmr) {
	case 1:
		v_401E5 = 0;
		v_401E6 = 0;
		b_FD34_3 = 1;
		fcut_req_overrun = 0x3F;
#if SW_GEN >= 430055
		cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
		cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
		fcut_cyl1_req = 1;
		fcut_cyl2_req = 1;
		fcut_cyl3_req = 1;
		fcut_cyl4_req = 1;
		fcut_cyl5_req = 1;
		fcut_cyl6_req = 1;
#if SW_GEN >= 430055
		fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
#else
		fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req);
		fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req);
		fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req);
		fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req);
		fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req);
		fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req);
#endif
		ecu_diag_mode_flags &= 0xFD;
		ds2_mem_write_tmr = 2;
		break;
	case 2:
		if (v_401E5 > 0x50) {
			ds2_mem_write_tmr = 3;
		} else {
			v_401E5++;
			if (n_engine > 0x1388)
				v_401E6++;
			else
				v_401E6 = 0;
		}
		break;
	case 3:
		immo_flash_prog_sig = 0;
		if (v_401E6 > 0x28) {
			if (immo_code_word == 0xFEFE)
				immo_flash_prog_sig = 0xEEEE;
			else if (immo_code_word == 0xECEC)
				immo_flash_prog_sig = 0xCCCC;
		}
		ds2_mem_write_tmr = 4;
		break;
	}
}

void opstate_amb_press_corr(void) /* 430069: 0x3BD0C; name inferred */
{
	tab_axis_x_u8(ldp_f3BD0C, (uint8)(amb_press_norm >> 8));
	ov_ti_amp_cor = tab_curve_u16(TB_f3BD0C);
}

/* opstate_alt_load_corr (037 0x3DF38): maf_add = mul_ss16_q15_sat(the n_32 / 0xFFFF map value, 0x7FFF - amb_press_norm (signed,
   saturated)); maf_add_cor = maf_hi8 + the signed high byte of maf_add (saturated). */
extern uint16 tab_dmap_bw_u16(uint16 t, uint8 x, uint16 y);
extern uint16 mul_ss16_q15_sat(uint16 a, uint16 b);
extern uint16 maf_add; /* 430069: 0x40FE6 */
extern uint8 v_40FE7;   /* the high byte of maf_add */
void opstate_alt_load_corr(void) /* 430069: 0x3BD32; name inferred */
{
	maf_add = mul_ss16_q15_sat(tab_dmap_bw_u16(T_4CC8, n_32, 0xFFFF), sub_u16_s16_sat(0x7FFF, amb_press_norm));
	maf_add_cor = add_u8_s16_sat(x_E33B, (sint8)v_40FE7);
}

/* opstate_fan_or_aux_req (037 f37_29D62): request flag lv_im_ef, copied to b_FDCC_6 unless b_FD8C_7. Cleared while t_ast is
   below c_70C93. Otherwise a threshold ov_pvs_min_ef is read from a curve over n_32, the curve picked by gear_ef
   (cfg_trans_auto set) or gear; below the v_4047F limit the flag is the calibration switch (picked by b_FD38_7),
   above it the flag is cleared while x_E34D <= ov_pvs_min_ef and set once x_E34D is below ov_pvs_min_ef - c_70C49. */
extern uint8 ov_pvs_min_ef; /* 430069: 0x40185 */
extern uint8 c_70C93, c_70DE3, c_70DE4, c_70C4E, c_70C54, c_70C55, c_70C49;
extern bit b_FD38_7;
extern uint8 sub_u8_sat(uint16 a, uint16 b);
#define F297_SET(v) { lv_im_ef = v; if (!b_FD8C_7) b_FDCC_6 = v; }
void opstate_fan_or_aux_req(void) /* 430069: 0x297F6; name inferred */
{
	if (c_70C93 > t_ast) {
		F297_SET(0)
	} else {
		tab_axis_x_u8(TB_f297F6_1, n_32);
		if (cfg_trans_auto) {
			switch (gear_ef) {
			case 2: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_2); break;
			case 3: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_3); break;
			case 4: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_4); break;
			case 5:
			case 6: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_5); break;
			default: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_6); break;
			}
			if (v_4047F < c_70DE3) {
				if (b_FD38_7) {
					if (!c_70C4E)
						F297_SET(0)
					else
						F297_SET(1)
				} else {
					if (!c_70C54)
						F297_SET(0)
					else
						F297_SET(1)
				}
			} else if (x_E34D > ov_pvs_min_ef) {
				F297_SET(0)
			} else if (sub_u8_sat(ov_pvs_min_ef, c_70C49) > x_E34D) {
				F297_SET(1)
			}
		} else {
			switch (gear) {
			case 2: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_7); break;
			case 3: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_8); break;
			case 4: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_9); break;
			case 5: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_10); break;
			default: ov_pvs_min_ef = tab_curve_u8(TB_f297F6_11); break;
			}
			if (v_4047F < c_70DE4) {
				if (b_FD38_7) {
					if (!c_70C4E)
						F297_SET(0)
					else
						F297_SET(1)
				} else {
					if (!c_70C55)
						F297_SET(0)
					else
						F297_SET(1)
				}
			} else if (x_E34D > ov_pvs_min_ef) {
				F297_SET(0)
			} else if (sub_u8_sat(ov_pvs_min_ef, c_70C49) > x_E34D) {
				F297_SET(1)
			}
		}
	}
}


/* opstate_rpm_window_fsm (037 f37_2F610): engine-speed window state lv_n_max with the step counters opstate_rpm_win_st / v_403EC. With
   b_FD40_8 the step time v_403F3 is read from a curve over n_32 and the limit n_max_av is n_32, or x_E319
   when that is lower or eng_n_max_lim is above n_32. Inside the window (lv_n_max) the counters run down (b_FDAC_7
   / b_FDAC_8 phases) and leave the window, or count up to 13 below v_403F0; outside it, n_32 at v_403F0 or
   n_max_av enters it. While in the window above c_707A8 the scaled speed xl_E378 updates the maximum n_lim
   (with eng_run_time_ee in trt_n_lim) and b_FD40_7 counts n_lim_ctr once. Twin: the same link-order slot (after
   n_max_limit, before the ee record pair) and the same caller (sched_task_slow_diag / f37_2FDBA). */
extern uint8 v_403EC;
extern volatile uint16 x_vol_u16_E37A;   /* the high word of xl_E378: the test reads it back from memory */
extern const uint16 c_707A8;
extern bit b_FDAC_7, b_FDAC_8, b_FD40_7;
void opstate_rpm_window_fsm(void) /* 430069: 0x3A296; name inferred */
{
	if (b_FD40_8) {
		tab_axis_x_u8_idx(TB_f3A296_1, n_32);
		v_403F3 = tab_curve_u8_idx(TB_f3A296_2);
		if (n_32 >= x_E319 || eng_n_max_lim > n_32)
			n_max_av = x_E319;
		else
			n_max_av = n_32;
	}
	if (lv_n_max) {
		if (n_32 < v_403F1) {
			opstate_rpm_win_st = 0;
			b_FDAC_8 = 0;
			b_FDAC_7 = 0;
			lv_n_max = 0;
			b_FDAC_9 = 0;
		} else if (sub_u8_sat(n_max_av, v_403EF) > n_32 || (n_32 < n_max_av && b_FDAC_7)) {
			if (b_FDAC_7) {
				v_403EC--;
				if (v_403EC == 0) {
					opstate_rpm_win_st--;
					if (opstate_rpm_win_st == 0) {
						b_FDAC_7 = 0;
						lv_n_max = 0;
						if (sub_u8_sat(n_max_av, v_403F5) > n_32)
							b_FDAC_9 = 0;
					} else
						v_403EC = v_403F3;
				}
			} else {
				opstate_rpm_win_st--;
				if (opstate_rpm_win_st == 0) {
				b_FDAC_8 = 0;
				lv_n_max = 0;
				if (sub_u8_sat(n_max_av, v_403F5) > n_32)
					b_FDAC_9 = 0;
				} else {
				v_403EC = v_403F3;
				b_FDAC_7 = 1;
				b_FDAC_8 = 0;
				}
			}
		} else if (n_32 < v_403F0) {
			if (b_FDAC_8) {
				v_403EC = v_403F3;
				b_FDAC_8 = 0;
			} else if (b_FDAC_7) {
				opstate_rpm_win_st++;
				v_403EC = v_403F3;
				b_FDAC_7 = 0;
			} else {
				if (v_403EC)
					v_403EC--;
				if (v_403EC == 0 && opstate_rpm_win_st < 13) {
					opstate_rpm_win_st++;
					v_403EC = v_403F3;
				}
			}
		} else {
			opstate_rpm_win_st = 13;
			v_403EC = 1;
			b_FDAC_7 = 0;
			b_FDAC_8 = 1;
		}
	} else if (n_32 >= v_403F0) {
		opstate_rpm_win_st = 1;
		v_403EC = 1;
		b_FDAC_8 = 1;
		lv_n_max = 1;
		b_FDAC_9 = 1;
		b_FD4C_13 = 0;
	} else if (n_32 >= n_max_av) {
		opstate_rpm_win_st = 1;
		v_403EC = v_403F3;
		lv_n_max = 1;
		b_FDAC_9 = 1;
		b_FD4C_13 = 0;
	} else if (b_FDAC_9 && sub_u8_sat(n_max_av, v_403F5) > n_32)
		b_FDAC_9 = 0;
	f_5844A();
	if (lv_n_max) {
		if (n_engine > c_707A8) {
			xl_E378 = (uint32)(uint16)(n_engine << 3) * 0xCCCC;
			if (x_vol_u16_E37A > n_lim) {
				n_lim = lsh_diag_res_tmp;
				trt_n_lim = eng_run_time_ee;
			}
			if (!b_FD40_7 && n_lim_ctr < 0xFF) {
				b_FD40_7 = 1;
				n_lim_ctr++;
			}
		}
	} else
		b_FD40_7 = 0;
}
