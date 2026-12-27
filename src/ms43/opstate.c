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
extern uint8 v_401A6, v_401A7, x_E321, x_E323;
extern uint8 n_sp_ch_2_update_countdown; /* 430069: 0x401F5 */
extern uint16 n_end_is; /* 430069: 0x408E0 */
extern uint16 maf_int_puc; /* 430069: 0x40C2E */
extern uint16 lam_mv_dif_cp; /* 430069: 0x40C5E */
extern uint16 sum_crlc_ti_ad_fac_clc_1; /* 430069: 0x40D36 */
extern uint16 sum_crlc_ti_ad_add_clc_2; /* 430069: 0x40EA2 */
extern uint16 t_tooth_max; /* 430069: 0xE580 */
extern uint16 v_40C2C, x_E3C2, x_E406, x_E582, x_E584;
extern uint16 n_sp_ch_2_target; /* 430069: 0x4090E */
extern uint16 n_sp_ch_2_add; /* 430069: 0x40910 */
extern uint16 n_sp_ch_2_step; /* 430069: 0x40912 */
extern uint16 t_ch_2_n_sp; /* 430069: 0xE40C */
extern uint16 isapwm_slow_pu; /* 430069: 0x40858 */
extern const uint8 c_accin_dly_4; /* 430069: 0x70ACA */
extern const uint8 c_cycnr_supp_dyn_dly_er; /* 430069: 0x70B44 */
extern const uint8 c_fac_cam_sp_in_isapwm_min; /* 430069: 0x70B52 */
extern const uint8 c_fac_ch_2_n_sp_red; /* 430069: 0x70B54 */
extern const uint8 c_fac_iga_isapwm_min_is; /* 430069: 0x70B6C */
extern const uint8 c_maf_dif_min_pu; /* 430069: 0x70BC5 */
extern const uint8 c_n_hys_max_puc; /* 430069: 0x70BE8 */
extern const uint8 c_n_hys_max_puc_dri; /* 430069: 0x70BE9 */
extern const uint8 c_n_max_bol_st; /* 430069: 0x70BF2 */
extern const uint8 c_n_min_lgrd_pu; /* 430069: 0x70C16 */
extern const uint8 c_n_min_puc_diag; /* 430069: 0x70C18 */
extern const uint8 c_n_min_slow_pu; /* 430069: 0x70C19 */
extern const uint8 c_n_sp_lgrd_is; /* 430069: 0x70C25 */
extern const uint8 c_t_max_rest; /* 430069: 0x70CA5 */
extern const uint8 c_t_puc_dly_min; /* 430069: 0x70CB6 */
extern const uint8 c_t_ti_tra_pas; /* 430069: 0x70CC8 */
extern const uint8 c_tco_min_pu; /* 430069: 0x70D06 */
extern const uint8 c_tco_min_slow_pu; /* 430069: 0x70D08 */
extern const uint8 c_vs_max_ch_2; /* 430069: 0x70DD4 */
extern const uint8 c_vs_min_slow_pu; /* 430069: 0x70DE7 */
extern const uint16 c_cycnr_hys_puc; /* 430069: 0x70122 */
extern const uint16 c_gr_max_slow_pu_at; /* 430069: 0x7069E */
extern const uint16 c_gr_max_slow_pu_mt; /* 430069: 0x706A0 */
extern const uint16 c_maf_kgh_diag_ini; /* 430069: 0x7075A */
extern const uint16 c_t_ast_ivvt; /* 430069: 0x70846 */
extern const uint16 c_t_cp_1; /* 430069: 0x70850 */
extern const uint16 c_t_dly_fsd_pu; /* 430069: 0x70882 */
extern const uint16 c_t_dly_reac_fsd; /* 430069: 0x70892 */
extern const uint16 c_t_mis_min_puc; /* 430069: 0x708EE */
extern const uint16 c_t_tia_tco_diag; /* 430069: 0x70912 */
extern const uint16 c_tia_tco_ex_diag; /* 430069: 0x70970 */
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
    iga_max_puc_target = 0; iga_lgrd_max_puc = 0; iga_puc_blend_step = 0
#if SW_GEN >= 430055
#define FLTACC      fcut_req_misfire_cat
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#else
#define FLTACC      fcut_req_ign_coil
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#endif
#define ST_ADAPT \
    iga_isapwm_lgrd = scale_centered_u8(iga_isapwm_lgrd, c_fac_iga_isapwm_min_is); \
    cam_sp_in_lgrd = mul_s16_shr8_s8((sint8)(cam_sp_in_lgrd - 0x80), c_fac_cam_sp_in_isapwm_min) + 0x80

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
        ram_n_min_puc = c_n_min_puc_diag;
    if (!b_FD2C_13) {
        if (b_FD2C_14)
            n_hys_puc = n_hys_min_puc;
        else if (flag_at_in_gear)
            n_hys_puc = c_n_hys_max_puc_dri;
        else
            n_hys_puc = c_n_hys_max_puc;
    }
    if (opst_part_load) {
        if (n_32 < c_n_max_bol_st) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            i_FD98 = 2;
            iga_tra_knk = 0x80;
            lv_tra_iga = 0; ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; b_FD32_8 = 0; b_FD32_7 = 0; b_FD32_14 = 0;
            t_dly_iga_tra = 0;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            ti_ast = 0;
            ti_bank_decay_1 = 0; ti_bank_decay_2 = 0;
            cp_phase_timer = 0;
            cps_flags = 0;
            i_FD92 = 0;
            lam_mv_dif_cp = 0x8000;
            sum_ld = 0;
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
                idle_entry_pending = 1;
                idle_dri_acin_hold = 0;
                b_FD2E_12 = 1;
                cat_ch3_idle_timer_reset();
            } else {
                tab_axis_x_u8(ldp_n_32__maf_mmv_pu, n_32);
                if (ST_NOTB20 pvs_grd_pu_reached && tco > c_tco_min_pu && x_E323 >= c_maf_dif_min_pu &&
                    tab_curve_u8(ip_maf_mmv_pu__n) < x_E321) {
                    if (n_32 >= c_n_min_lgrd_pu || b_FD2E_11) {
                        b_FD2C_1 = 1;
                        if (n_32 >= ram_n_min_puc)
                            b_FD2C_4 = 1;
                        tab_axis_x_u8_idx(tbl_ldp_n_32__deacc_n, n_32);
                        b_FD2E_13 = nzw(tab_curve_u8_idx(id_deacc_n__n));
                        tab_axis_x_u16(ldpm_n_10, n_engine);
                        iga_max_puc_target = iga_mv_both_banks + (tab_curve_u8(ip_iga_max_puc__n) - 0x80);
                        if (iga_max_puc_target >= 0x8000)
                            iga_max_puc_target = 0;
                        else
                            iga_max_puc_target = iga_max_puc_target << 8;
                        if (flag_ac_clutch_on)
                            iga_lgrd_max_puc = (uint16)tab_curve_u8(ip_iga_lgrd_max_puc_accin__n) << 8;
                        else
                            iga_lgrd_max_puc = (uint16)tab_curve_u8(ip_iga_lgrd_max_puc__n) << 8;
                        iga_puc_blend_step = muldiv_u16_sat(iga_lgrd_max_puc, 0x8000 - iga_trim_blend, 0x8000 - iga_max_puc_target);
                    } else
                        b_FD2C_0 = 1;
                }
                if (!b_FD2C_1) {
                    if (cfg_trans_auto)
                        w = c_gr_max_slow_pu_at;
                    else
                        w = c_gr_max_slow_pu_mt;
                    if (n_32 > c_n_min_slow_pu && vehicle_speed_u8 > c_vs_min_slow_pu && tco > c_tco_min_slow_pu && w > n_vs_cru) {
                        ign_ramp_init_flag = 1;
                        tab_axis_x_u8_idx(ldpm_n_32_45, n_32);
                        t_slow_pu_iga = tab_curve_u8_idx(id_t_slow_pu_iga__n);
                        t_slow_pu_isa = tab_curve_u8_idx(id_t_slow_pu_isa__n);
                        isapwm_slow_pu = tab_curve_u16_idx(id_isapwm_slow_pu__n);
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
            t_dly_iga_tra = 0;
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
                    (!(n_32 < n_hys_puc + ram_n_min_puc || isa_d_active) &&
                     (n_32 >= v_401AA || (n_32 < v_401AA && c_n_grd_min <= eng_rpm_accel)))) {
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
                                n_hys_puc = c_n_hys_max_puc_dri;
                            else
                                n_hys_puc = c_n_hys_max_puc;
                            b_FD2C_14 = 0;
                            cycnr_puc = c_cycnr_hys_puc;
                        }
                        b_FD3E_15 = 0; lv_cat_afr_puc_2 = 0; lv_cat_afr_puc_1 = 0; lv_cat_afr_hst_1 = 0; lv_cat_afr_ch_1 = 0; lv_cat_afr_sap_1 = 0;
                        lv_cat_afr_hst_2 = 0; lv_cat_afr_ch_2 = 0; lv_cat_afr_sap_2 = 0;
                        v_40C2C = 0; maf_int_puc = 0; maf_int_dly_sap_ch = 0; maf_int_dly_hst = 0;
                        lam_state_2_bank_1 &= 0xFFEF;
                        lam_state_2_bank_2 &= 0xFFEF;
                        t_puc_dly_min = c_t_puc_dly_min;
                        t_mis_min_puc = c_t_mis_min_puc;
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
                t_slow_pu_iga = 0;
                t_slow_pu_isa = 0;
                idle_entry_pending = 1;
                idle_dri_acin_hold = 0;
                ST_CLRDIAG;
                ign_ramp_init_flag = 0;
                iga_ramp_decay_tmr = 0;
                b_FD2A_15 = 0;
                b_FD2C_5 = 0;
                b_FD2C_6 = 0;
                b_FD2E_12 = 1;
                if (tco < c_tco_min_fsd_pu)
                    fsd_pu_reac_timer = c_t_dly_fsd_pu;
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
            t_slow_pu_iga = 0;
            t_slow_pu_isa = 0;
            ST_CRANKSTOP;
            ST_CLRDIAG;
            ign_ramp_init_flag = 0;
            iga_ramp_decay_tmr = 0;
            b_FD2A_15 = 0;
            b_FD2C_5 = 0;
            b_FD2C_6 = 0;
            if (tco < c_tco_min_fsd_pu)
                fsd_pu_reac_timer = c_t_dly_fsd_pu;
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
            t_mis_min_puc = 0;
            ST_CLRDIAG;
            ign_ramp_init_flag = 0;
            iga_ramp_decay_tmr = 0;
            b_FD2A_15 = 0;
            lam_bank_d4c_bit4_latch();
            fsd_pu_reac_timer = c_t_dly_reac_fsd;
            cat_ch3_pl_timer_reset();
            b_FD30_6 = 0;
            iga_ramp_decay_tmr = 0;
        } else {
            if ((ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2) || isa_d_active || n_32 < ram_n_min_puc) {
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
                    idle_entry_pending = 1;
                    idle_dri_acin_hold = 0;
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
                t_mis_min_puc = 0;
                ST_CLRDIAG;
                ign_ramp_init_flag = 0;
                iga_ramp_decay_tmr = 0;
                b_FD2A_15 = 0;
                lam_bank_d4c_bit4_latch();
                fsd_pu_reac_timer = c_t_dly_reac_fsd;
                b_FD30_6 = 0;
                iga_ramp_decay_tmr = 0;
            }
        }
    } else if (opst_idle) {
        if (n_32 < c_n_max_bol_st) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            _bfld(sys_flags_fd9a, 0x0007, 0x0001);
            i_FD98 = 8;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            ti_ast = 0;
            ti_bank_decay_1 = 0; ti_bank_decay_2 = 0;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            cp_phase_timer = 0;
            cps_flags = 0;
            i_FD92 = 0;
            lam_mv_dif_cp = 0x8000;
            sum_ld = 0;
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
            idle_dri_acin_hold = 0;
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
            wall_film_enabled = 1;
            x_E3C2 = 0;
            idle_dri_acin_hold = 0;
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
            wall_film_enabled = 1;
            x_E3C2 = 0;
            idle_dri_acin_hold = 0;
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
                wall_film_enabled = 1;
                x_E3C2 = 0;
            } else {
                ST_SET(0, 0, 1, 0, 0, 0);
                warmup_enrich_stage = 4;
                _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                i_FD98 = 4;
                b_FD34_15 = 1;
                isa_tracking_min_rpm = 0;
                idle_entry_pending = 1;
                idle_dri_acin_hold = 0;
                cat_ch3_idle_timer_reset();
                wall_film_enabled = 0;
                x_E3C2 = c_t_ti_tra_pas;
            }
            lv_ast = 1;
            fuel_wallfilm_start_init();
            b_FD4C_14 = 0;
            x_E416 = c_t_max_rest;
            cycnr_st = 0;
            x_E3D0 = c_t_tia_tco_diag;
            maf_ign = maf;
            ram_maf_iga = maf;
            b_FD42_7 = 0;
            if (cfg_o2_dn_present)
                x_E406 = c_tia_tco_ex_diag;
            t_ast = 0;
            cp_phase_timer = c_t_cp_1;
            state_t_sdl_cp = 1;
            b_FD94_13 = 1;
            cp_phase_active = 1;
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
            sum_ld = 0;
            v_4012D = 0;
            sum_p_ramp_intr_1 = sum_p_jump_1;
            sum_p_ramp_intr_2 = sum_p_jump_2;
            sum_crlc_ti_ad_fac_clc_1 = 0;
            sum_crlc_ti_ad_add_clc_2 = 0;
            sum_crlc_ti_ad_fac_clc_1 = 0;
            sum_crlc_ti_ad_add_clc_2 = 0;
            sum_t_cp_2 = 0;
            ov_fac_ramp_cp = 0x10;
            b_FD24_13 = 0;
            tab_axis_x_u8_idx(ldpm_toil_3, toil);
            x_E3FA = tab_curve_u8_idx(id_dly_st_ivvt__toil);
            tab_axis_x_u8(ldpm_tco_st_6, tco_st);
            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
#if SW_GEN >= 430055
            if (cfg_trans_auto) {
                cam_sp_add_in_ch_2_is = tab_map_u8(ip_cam_sp_add_in_ch_2_is_at__tco) - 0x80;
                cam_sp_add_ex_ch_2_is = tab_map_u8(ip_cam_sp_add_ex_ch_2_is_at__tco) - 0x80;
            } else {
                cam_sp_add_in_ch_2_is = tab_map_u8(ip_cam_sp_add_in_ch_2_is_mt__tco) - 0x80;
                cam_sp_add_ex_ch_2_is = tab_map_u8(ip_cam_sp_add_ex_ch_2_is_mt__tco) - 0x80;
            }
#else
            cam_sp_add_in_ch_2_is = tab_map_u8(ip_cam_sp_add_in_ch_2_is_at__tco) - 0x80;
            cam_sp_add_ex_ch_2_is = tab_map_u8(ip_cam_sp_add_ex_ch_2_is_at__tco) - 0x80;
#endif
            v_4020C = tab_map_u8(ip_cam_sp_add_cat_pl_ex__tco_st_) - 0x80;
            x_E3FC = c_t_ast_ivvt;
            ac_delay_curve_armed = 1;
            x_E3CC = c_accin_dly_4;
#if SW_GEN >= 430055
            v_40189 = c_cycnr_supp_dyn_dly_er;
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
            maf_kgh_diag = c_maf_kgh_diag_ini;
            b_FD48_3 = 1;
            ch_2_time_calc();
            if (vehicle_speed_u8 <= c_vs_max_ch_2) {
                tab_axis_x_u8(tbl_ldpm_tco_st_2, tco_st);
                tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                if ((t_ch_2_n_sp = tab_map_u16(ip_t_ch_2_n_sp__tco_st__km_ctr)) != 0) {
                    tab_axis_x_u8(ldpm_tco_st_3, tco_st);
                    tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                    if (flag_at_in_gear)
                        n_sp_ch_2_target = tab_map_u16(ip_dri_n_sp_add_ch_2__tco_st__km);
                    else
                        n_sp_ch_2_target = tab_map_u16(ip_n_sp_add_ch_2__tco_st__km_ctr);
                    idle_ch_2_enabled = 1;
                    if (vehicle_speed_u8 > c_vs_max_ch_2_intr) {
                        idle_ch_2_reduced = 1;
                        n_sp_ch_2_target = mulfrac_u16(n_sp_ch_2_target, (uint16)c_fac_ch_2_n_sp_red << 8);
                    } else
                        idle_ch_2_reduced = 0;
                    n_sp_ch_2_step = (uint16)c_n_sp_lgrd_is << 3;
                    n_sp_ch_2_update_countdown = 0;
                    idle_ch_2_reduction_pending = 0;
                }
            } else {
                n_sp_ch_2_target = 0;
                idle_ch_2_enabled = 0;
                idle_ch_2_reduced = 0;
            }
            n_sp_ch_2_add = n_sp_ch_2_target;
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
            x_u32_E582 = (uint32)(t_tooth_max = c_t_tooth_max) * 20;
            x_E586 = c_t_tooth_max >> 13;
            lv_ebr_det_act = 0;
            crk_vld_teeth = c_crk_vld_tooth;
            v_40157 = add_u8_sat(v_40157, sub_u8_sat(c_nr_cam_1_cam_2_ebr_det, i_FBE0));
            v_40156 = c_nr_cam_1_edge_ebr_det;
            i_FBE0 = c_nr_cam_1_cam_2_ebr_det;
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
extern const uint8 c_tam_min_hys_ect; /* 430069: 0x70CD3 */
extern const uint8 c_tco_bol_ect; /* 430069: 0x70CD8 */
extern const uint8 c_tco_ex_hys_ect; /* 430069: 0x70CE3 */
extern const uint8 c_tco_ex_max_ect; /* 430069: 0x70CE4 */
extern const uint8 c_tco_min_ect; /* 430069: 0x70CFD */
extern const uint8 c_tco_sp_tco_ex_max; /* 430069: 0x70D12 */
extern const uint8 c_tco_sp_tia_max; /* 430069: 0x70D13 */
extern const uint8 c_tco_sp_toil_min; /* 430069: 0x70D14 */
extern const uint8 c_tia_hys_ect; /* 430069: 0x70D42 */
extern const uint8 c_tia_max_ect; /* 430069: 0x70D44 */
extern const uint8 c_tia_min_ect; /* 430069: 0x70D46 */
extern const uint8 c_tia_min_hys_ect; /* 430069: 0x70D47 */
extern const uint8 toel_kfk_hys; /* 430069: 0x70E1E */
extern const uint8 toel_kfk_max; /* 430069: 0x70E1F */
extern const uint8 toel_kfk_min; /* 430069: 0x70E20 */
extern const sint8 c_tam_min_ect; /* 430069: 0x70E36 */
extern const sint8 c_tam_sub;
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
		if (!b_FD28_14 && tco < c_tco_min_ect)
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
		if (toil < toel_kfk_min || s < c_tam_min_ect || tia < c_tia_min_ect) {
			if (v_4017E == 4)
				v_4017E = 1;
			else {
				tco_sp = c_tco_sp_toil_min;
				v_4017E = 0;
			}
		} else
			v_4017E = 4;
		switch (v_4017E) {
		case 1:
			if (sub_u8_sat(toel_kfk_min, toel_kfk_hys) > toil) {
				tco_sp = c_tco_sp_toil_min;
				break;
			}
			v_4017E = 2;
		case 2:
			if (s < sub_s8_sat_lo(c_tam_min_ect, c_tam_min_hys_ect)) {
				tco_sp = c_tco_sp_toil_min;
				break;
			}
			v_4017E = 3;
		case 3:
			if (sub_u8_sat(c_tia_min_ect, c_tia_min_hys_ect) > tia) {
				tco_sp = c_tco_sp_toil_min;
				break;
			}
			v_4017E = 4;
		case 4:
			tab_axis_x_u8_idx(ldpm_n_32_28, n_32);
			tab_axis_y_u8_idx(ldpm_maf_sub_diag_1, (uint8)(maf_sub_diag >> 8));
			if (cfg_can_egs_present)
				tco_sp = tab_map_u8_idx(id_tco_sp_ect_acin__n__maf_sub);
			else
				tco_sp = tab_map_u8_idx(id_tco_sp_ect__n__maf_sub);
		}
		if (v_40434 >= toel_kfk_max || (v_40434 >= toel_kfk_min && tia > c_tia_max_ect))
			b_FD28_15 = 1;
		else if (sub_u8_sat(toel_kfk_max, toel_kfk_hys) > v_40434 || (v_40434 >= toel_kfk_min && sub_u8_sat(c_tia_max_ect, c_tia_hys_ect) > tia)
			 || sub_u8_sat(toel_kfk_min, toel_kfk_hys) > v_40434)
			b_FD28_15 = 0;
		if (b_FD28_15 && tco_sp > c_tco_sp_tia_max)
			tco_sp = c_tco_sp_tia_max;
		if (cfg_o2_dn_present) {
			if (tco_raw > c_tco_ex_max_ect)
				b_FD2A_0 = 1;
			else if (sub_u8_sat(c_tco_ex_max_ect, c_tco_ex_hys_ect) > tco_raw)
				b_FD2A_0 = 0;
		} else
			b_FD2A_0 = 0;
		if (b_FD2A_0 && tco_sp > c_tco_sp_tco_ex_max)
			tco_sp = c_tco_sp_tco_ex_max;
		if (b_FD1C_14 && tco_sp > c_tco_bol_ect)
			tco_sp = c_tco_bol_ect;
		tab_axis_x_u8_idx(ldp_n_32__ectpwm_add, n_32);
		tab_axis_y_u8_idx(ldp_tco_sp__ectpwm_add, tco_sp);
		v_40181 = tab_map_u8_idx(id_ectpwm_add__n__tco_sp);
		if (!b_FDC0_9) {
			v_40183 = sub_s8_sat(tco_sp, tco);
			tab_axis_x_u8(ldp_tco_dif__ectpwm_p, (uint8)(v_40183 + 0x80));
			ectpwm_tco_p = tab_curve_u8(ip_ectpwm_p__tco_dif) + 0x80;
			ectpwm_tco_i = add_s16_sat(ectpwm_tco_i, (sint16)(sint8)(tab_curve_u8(ip_ectpwm_i__tco_dif) + 0x80) << 5);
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
   and er_quo_by_firing_order[k] filtered towards v_4080C[k] / v_40800[k] while the cylinder's bit is set in v_407F2.
   Otherwise the bit is cleared and v_40800[cyl_idx_knock] = 0x8000. */
extern uint16 v_407F2, v_40818[];
extern sint16 v_40800[];
extern sint16 v_4080C[];
extern const uint8 c_crlc_is_er_diag; /* 430069: 0x70B31 */
extern const uint8 c_6C69C[], c_6C690[], c_6C66C[], c_6C684[], tab_6C678[12];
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
		tab_axis_x_u16(ldp_n__thd_er_is_diag, n_engine);
		tab_axis_y_u8(ldp_maf__thd_er_is_diag, maf_hi8);
		v_40800[cyl_idx_knock] = -mul_u16_shr8_sat15(tab_map_u16(ip_thd_er_is_diag__n__maf), fac_thd_er_is_diag << 1);
		d = mul_s16_u16_sat(sub_u16_s16_sat(v_40818[c_6C66C[cyl_idx_bank_ofs]], v_40818[tab_6C678[cyl_idx_bank_ofs]]), 6);
		e = sub_u16_s16_sat(v_40818[c_6C684[cyl_idx_bank_ofs]], s);
		v_4080C[k] = sub_s16_sat(d, e);
		if (c_6C6A8[c_6C66C[cyl_idx_bank_ofs]] & v_407F2) {
#if SW_GEN >= 430055
			er_quo_by_firing_order[k] = lerp_s16(er_quo_by_firing_order[k], div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]), (uint16)c_crlc_is_er_diag << 8);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
			er_quo_by_firing_order[k] = lerp_u16(er_quo_by_firing_order[k] + OFS16_ZERO, div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]) + OFS16_ZERO,
				(uint16)c_crlc_is_er_diag << 8) + OFS16_ZERO;
#endif
		}
		v_40818[cyl_idx_knock] = s;
	} else {
		v_407F2 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
		v_40800[cyl_idx_knock] = 0x8000;
	}
}

/* disa_flap_ctrl_update (037 0x4A3DA): a tia-corrected engine speed and maf, each latched into n_vim_hyst / maf_vim_hyst once it
   moves by more than its threshold, select a map that sets or clears lv_vim (copied to vim_output_cmd unless
   vim_diag_override holds it); cleared during start (opst_stop / opst_start) or below the c_tco_min_vim coolant threshold. */
extern const uint16 c_n_hys_vim; /* 430069: 0x707A4 */
extern const uint8 c_maf_hys_vim; /* 430069: 0x70BC8 */
extern const uint8 c_tco_min_vim; /* 430069: 0x70D0D */
extern void tab_axis_x_u16_idx(uint32 p, uint16 v);
void disa_flap_ctrl_update(void) /* 430069: 0x2FED6; name inferred */
{
	uint16 n;

	tab_axis_x_u8(ldp_tia__n_vim_tia, tia);
	n = add_u16_s16_sat(n_engine, tab_curve_u16(ip_n_vim_tia__tia) - 0x400);
	if (absdiff_u16(n, n_vim_hyst) > c_n_hys_vim)
		n_vim_hyst = n;
	if (absdiff_u16(maf, maf_vim_hyst) > (uint16)c_maf_hys_vim << 8)
		maf_vim_hyst = maf;
	if (opst_stop || opst_start || tco < c_tco_min_vim) {
		lv_vim = 0;
		if (!vim_diag_override)
			vim_output_cmd = 0;
	} else {
		tab_axis_y_u16_idx(ldp_n_vim__pvs_fl_vim, n);
		if (tab_curve_u8_idx(id_pvs_fl_vim__n_vim) > pvs_hi) {
			tab_axis_y_u16_idx(ldpm_n_vim_1, n_vim_hyst);
			tab_axis_x_u16_idx(ldp_maf__vim_pl, maf_vim_hyst);
			if (tab_map_u8_idx(id_vim_pl__n_vim__maf) == 0) {
				lv_vim = 0;
				if (!vim_diag_override)
					vim_output_cmd = 0;
			} else {
				lv_vim = 1;
				if (!vim_diag_override)
					vim_output_cmd = 1;
			}
		} else {
			tab_axis_y_u16_idx(ldpm_n_vim_1, n_vim_hyst);
			if (tab_curve_u8_idx(id_vim_fl__n_vim) == 0) {
				lv_vim = 0;
				if (!vim_diag_override)
					vim_output_cmd = 0;
			} else {
				lv_vim = 1;
				if (!vim_diag_override)
					vim_output_cmd = 1;
			}
		}
	}
}

/* opstate_full_load_and_ac_step (037 f37_3EFC8): per-call checks of thr against the curves id_pvs_fl_ivvt__n/2 (pvs_above_ivvt_full_load_threshold, pvs_at_full_load_threshold
   with ac_delay on its rising edge, lv_rly_acc_trig_vl at c_pvs_fl_accin), the five-state machine full_load_state (0 wait for
   !b_FD34_10, 1 armed, 2 release lv_fl / gear-dependent limit t_max_fl, 3 holding, 4 done) and the difference
   pedal change over three samples and the ignition, knock and overrun thresholds. Twin by its
   caller sched_task_slow_diag's C (both versions) and link order; the only real difference is the v_40189 gate, 430069 only. */
extern uint8 v_40418;
extern uint16 t_max_fl; /* 430069: 0xE426 */
extern uint16 t_lam_pu; /* 430069: 0xE3E2 */
extern volatile uint16 pvs; /* 430069: 0xE34A */   /* volatile: the stock reuses r4 after `cmp r4, [0x8FFC]` (no R1.2l hold) */
extern const uint8 c_pvs_fl_accin; /* 430069: 0x70C3E */
extern const uint8 c_n_min_fl; /* 430069: 0x70C12 */
extern const uint8 c_n_max_cp_fl; /* 430069: 0x70BF4 */
extern const uint8 c_vs_max_fl; /* 430069: 0x70DD8 */
extern const uint8 c_n_max_fl; /* 430069: 0x70BFB */
extern const uint8 c_pvs_grd_pu; /* 430069: 0x70C48 */
extern const uint8 c_pvs_grd_lam_pu; /* 430069: 0x70C44 */
extern const uint8 c_t_lam_pu; /* 430069: 0x70C9D */
extern const uint8 c_pvs_grd_bol_rpl; /* 430069: 0x70C3F */
extern const uint16 c_lam_mv_dif_cp_fl; /* 430069: 0x70712 */
extern const uint16 c_pvs_grd_dly_er; /* 430069: 0x707F8 */
extern bit b_FD44_10, b_FD44_2;
extern void ac_delay(void), anti_jerk_arm_pedal_window(void);
#if SW_GEN >= 430055
#define F3D3AA_GATE   (!v_40189)
#else
#define F3D3AA_GATE   1
#endif
void opstate_full_load_and_ac_step(void) /* 430069: 0x3D3AA; name inferred */
{
	pvs_grd_above_tra_knk = 0;
	pvs_grd_above_iga_tra = 0;
	pvs_grd_below_bol_or_falling = 0;
	pvs_grd_pu_reached = 0;
	if (!lv_ct) {
		tab_axis_y_u16_idx(ldpm_n_11, n_engine);
		if (tab_curve_u8_idx(id_pvs_fl_ivvt__n) < thr)
			pvs_above_ivvt_full_load_threshold = 1;
		else
			pvs_above_ivvt_full_load_threshold = 0;
		if (tab_curve_u8_idx(id_pvs_fl__n) <= thr) {
			if (!pvs_at_full_load_threshold)
				ac_delay();
			pvs_at_full_load_threshold = 1;
		} else
			pvs_at_full_load_threshold = 0;
		if (thr >= c_pvs_fl_accin) {
			if (!lv_rly_acc_trig_vl) {
				ac_delay();
				lv_rly_acc_trig_vl = 1;
			}
		} else
			lv_rly_acc_trig_vl = 0;
		switch (full_load_state) {
		case 0:
			if (!b_FD34_10)
				full_load_state = 1;
			break;
		case 1:
			if (pvs_at_full_load_threshold && n_32 >= c_n_min_fl && (lam_mv_dif_cp >= c_lam_mv_dif_cp_fl || n_32 >= c_n_max_cp_fl)) {
				lv_fl = 1;
				full_load_state = 2;
			}
			break;
		case 2:
			if (!pvs_at_full_load_threshold || n_32 < c_n_min_fl) {
				lv_fl = 0;
				ti_fl = 0;
				full_load_state = 1;
			} else if (vehicle_speed_u8 > c_vs_max_fl && n_32 < c_n_max_fl) {
				if (cfg_trans_auto)
					t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_3, gear);
				else
					t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_4, gear);
				b_FD44_6 = 0;
				full_load_state = 3;
				if (cfg_trans_auto)
					v_40418 = gear;
			}
			break;
		case 3:
			if (!pvs_at_full_load_threshold || n_32 < c_n_min_fl) {
				lv_fl = 0;
				ti_fl = 0;
				full_load_state = 1;
			} else if (n_32 > c_n_max_fl) {
				t_max_fl = 0;
				full_load_state = 2;
			} else if (cfg_trans_auto && v_40418 != gear) {
				t_max_fl = tab_dcurve_b_u8_idx(TB_f3D3AA_4, gear);
				b_FD44_6 = 0;
				v_40418 = gear;
			} else if (b_FD44_6) {
				lv_fl = 0;
				ti_fl = 0;
				full_load_state = 4;
			}
			break;
		case 4:
			if (!pvs_at_full_load_threshold || n_32 < c_n_min_fl)
				full_load_state = 1;
			else if (n_32 > c_n_max_fl) {
				full_load_state = 2;
				lv_fl = 1;
			}
			break;
		}
	} else {
		lv_fl = 0;
		ti_fl = 0;
	}
	if (pvs < pvs_history_3) {
		pvs_grd_below_bol_or_falling = 1;
		pvs_grd = pvs_history_3 - pvs;
		if (pvs_grd_hi >= c_pvs_grd_pu)
			pvs_grd_pu_reached = 1;
		if (pvs_grd_hi > c_pvs_grd_lam_pu && !lv_lam_slow) {
			lv_lam_slow = 1;
			t_lam_pu = c_t_lam_pu;
		}
		if (F3D3AA_GATE) {
			tab_axis_x_u8(ldpm_pvs_max_2, pvs_max_hi);
			if (tab_curve_u8(ip_pvs_grd_max_neg_er__pvs_max) <= pvs_grd_hi && ac_load_delay_tmr < c_pvs_grd_dly_er) {
				ac_load_delay_tmr = c_pvs_grd_dly_er;
				b_FD2A_12 = 1;
			}
		}
	} else {
		pvs_grd = pvs - pvs_history_3;
		tab_axis_x_u8_idx(tbl_ldpm_n_32_16, n_32);
		if (tab_curve_u8_idx(id_pvs_grd_iga_tra__n) <= pvs_grd_hi)
			pvs_grd_above_iga_tra = 1;
		if (pvs_grd_hi < c_pvs_grd_bol_rpl)
			pvs_grd_below_bol_or_falling = 1;
		else
			pvs_grd_below_bol_or_falling = 0;
		tab_axis_x_u8_idx(ldpm_n_32_23, n_32);
		if (tab_curve_u8_idx(id_pvs_grd_tra_knk__n) <= pvs_grd_hi)
			pvs_grd_above_tra_knk = 1;
		anti_jerk_arm_pedal_window();
		if (F3D3AA_GATE) {
			tab_axis_x_u8(ldpm_pvs_max_2, pvs_max_hi);
			if (tab_curve_u8(ip_pvs_grd_max_pos_er__pvs_max) <= pvs_grd_hi && ac_load_delay_tmr < c_pvs_grd_dly_er) {
				ac_load_delay_tmr = c_pvs_grd_dly_er;
				b_FD2A_12 = 1;
			}
		}
	}
}

static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
static inline bit any2(bit a, bit b) { return a || b; }

extern const uint8 fak_t_ar_2_at; /* 430069: 0x70DF1 */
extern const uint8 fak_t_ar_2_mt; /* 430069: 0x70DF2 */
extern const uint8 c_conf_eobd; /* 430069: 0x70B1F */
extern uint8 f_51A16(uint16 a, uint16 b);
extern uint8 ZEROS_FF1C;

extern uint8 t_max_aj; /* 430069: 0x400D9 */
extern sint8 iga_aj; /* 430069: 0x400DB */
extern sint16 t_seg_grd; /* 430069: 0x406EC */
extern sint16 t_seg_grd_end_thd; /* 430069: 0x406EE */
extern sint16 t_seg_grd_st_thd; /* 430069: 0x406F0 */
extern uint16 aj_trigger_delay_timer; /* 430069: 0xE3B6 */
extern const uint16 c_maf_min_aj; /* 430069: 0x70774 */
extern const uint8 c_fac_iga_aj_2; /* 430069: 0x70B68 */
extern const uint8 c_fac_iga_aj_3; /* 430069: 0x70B69 */
extern const uint8 c_n_max_aj; /* 430069: 0x70BEF */
extern const uint8 c_n_min_aj; /* 430069: 0x70C0E */
extern const uint8 c_n_thd_aj; /* 430069: 0x70C26 */
extern const uint8 c_sum_trig_aj; /* 430069: 0x70C70 */
extern const uint8 c_t_dly_aj; /* 430069: 0x70C88 */
extern const uint8 c_t_max_ip_aj; /* 430069: 0x70CA2 */
extern const uint8 c_tco_min_aj; /* 430069: 0x70CF6 */
extern const uint8 c_vs_max_aj; /* 430069: 0x70DD0 */
extern const uint8 c_vs_min_aj; /* 430069: 0x70DE0 */
#if SW_GEN >= 430055
extern const uint8 c_conf_aj_maf; /* 430069: 0x70B16 */
extern const uint8 c_vs_min_aj_amt; /* 430069: 0x70DE1 */
#endif
extern sint8 f_5169A(sint8 a, uint8 b);
extern sint8 sub_s8_sat_lo(sint8 a, uint8 b);

/* A fast pedal change opens a window for the first intervention. Segment
   timing selects the triggers. Repeat triggers use a second threshold
   and scale the ignition recovery time. */
void anti_jerk_ignition_step(void) /* 430069: 0x1D342; name inferred */
{
	sint16 d;
	uint16 a, b;

	if (opst_part_load && !flt_crank_sensor &&
	    !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6 &&
	    !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
	    tco > c_tco_min_aj &&
	    n_32 > c_n_min_aj && n_32 < c_n_max_aj &&
#if SW_GEN >= 430055
	    vehicle_speed_u8 < c_vs_max_aj && (sint16)vehicle_speed_u8 > (cfg_trans_smg ? (sint16)c_vs_min_aj_amt : (sint16)c_vs_min_aj) &&
#else
	    vehicle_speed_u8 > c_vs_min_aj && vehicle_speed_u8 < c_vs_max_aj &&
#endif
	    !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6) {
		if (n_32 <= c_n_thd_aj) {
			a = cyl_period_ticks[cyl_idx_cur];
			b = cyl_period_ticks[cyl_idx_knock];
		} else {
			a = t_seg_sum_current;
			b = t_seg_sum_previous;
		}
		d = sub_u16_s16_sat(a, b);
		if (d >= 0) {
			if (d < 0x1FFF) d <<= 2;
			else d = 0x7FFF;
		} else {
			if (d >= -0x1FFF) d <<= 2;
			else d = -0x8000;
		}
		t_seg_grd = f_51308(d, a);
		tab_axis_x_u16(ldpm_n_3, n_engine);
		if (tq_limit_mode != 0) {
			aj_intervention_timer = 0;
			iga_ramp_lim_active = 0;
			aj_gear_hold = 0;
			lv_aj_act = 0;
			iga_aj_cor = 0;
		} else if (!lv_aj_act) {
			if (!aj_ignition_delay_active && state_cc_aj) {
#if SW_GEN >= 430055
				if (c_conf_aj_maf != 0)
					tab_axis_y_u8(ldpm_maf_12, (uint8)(maf_sub_diag_ref >> 8));
				else
#endif
					tab_axis_y_u8(ldpm_maf_12, maf_high_byte);
				if (aj_trig < c_sum_trig_aj && aj_trig != 0) {
					t_seg_grd_st_thd = tab_map_u16(ip_t_seg_grd_st_2_aj__n__maf) + 0x8000;
					if (t_seg_grd < t_seg_grd_st_thd) {
						t_seg_grd_end_thd = tab_curve_u16(ip_t_seg_grd_end_aj__n) + 0x8000;
						if (t_seg_grd <= t_seg_grd_end_thd) {
							aj_trig++;
							iga_ramp_lim_active = 0;
							lv_aj_act = 1;
							if (cfg_trans_auto)
								aj_intervention_timer = f_51A16(t_max_aj, fak_t_ar_2_at);
							else
								aj_intervention_timer = f_51A16(t_max_aj, fak_t_ar_2_mt);
						}
					}
				} else if (!aj_trigger_delay_active && aj_pedal_window_active) {
					t_seg_grd_st_thd = tab_map_u16(ip_t_seg_grd_st_1_aj__n__maf) + 0x8000;
					if (t_seg_grd < t_seg_grd_st_thd) {
						t_seg_grd_end_thd = tab_curve_u16(ip_t_seg_grd_end_aj__n) + 0x8000;
						if (t_seg_grd <= t_seg_grd_end_thd && maf > c_maf_min_aj) {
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
							aj_gear_hold = 1;
							tab_axis_x_u8_idx(cal_ldpm_gear_1, gear_aj);
							if (cfg_trans_auto) {
								t_dly_iga_aj = tab_curve_u8_idx(id_t_dly_iga_aj_at__gear);
								t_max_aj = tab_curve_u8_idx(id_t_max_aj_at__gear);
								t_iga_inc_aj = tab_curve_u8_idx(id_t_iga_inc_aj_at__gear);
							} else {
								t_dly_iga_aj = tab_curve_u8_idx(id_t_dly_iga_aj_mt__gear);
								t_max_aj = tab_curve_u8_idx(id_t_max_aj_mt__gear);
								t_iga_inc_aj = tab_curve_u8_idx(id_t_iga_inc_aj_mt__gear);
							}
							aj_trigger_window_timer = c_t_max_ip_aj;
							aj_intervention_timer = t_max_aj;
							if (c_t_dly_aj != 0) {
								aj_trigger_delay_active = 1;
								aj_trigger_delay_timer = c_t_dly_aj;
							}
						}
					}
				}
			}
		} else {
			t_seg_grd_end_thd = tab_curve_u16(ip_t_seg_grd_end_aj__n) + 0x8000;
			if (t_seg_grd > t_seg_grd_end_thd || !state_cc_aj) {
				aj_intervention_timer = 0;
				iga_ramp_lim_active = 1;
				lv_aj_act = 0;
				iga_aj_cor = 0;
				if (t_dly_iga_aj != 0) {
					aj_ignition_delay_active = 1;
					aj_ignition_delay_timer = t_dly_iga_aj;
				}
				if (aj_trig > 1) {
					if (cfg_trans_auto)
						t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_at);
					else
						t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_mt);
				}
				t_iga_inc_aj_resi = (uint16)t_iga_inc_aj << 8;
			}
		}
		if (lv_aj_act) {
			tab_axis_x_u8_idx(ldpm_n_32_2, n_32);
			d = sub_s8_sat_lo(iga_aj_cor, tab_curve_u8_idx(id_iga_lgrd_st_aj__n));
			tab_axis_x_u8(ldpm_n_32_53, n_32);
#if SW_GEN >= 430055
			if (c_conf_aj_maf != 0)
				tab_axis_y_u16(ldpm_maf_19, maf_sub_diag_ref);
			else
#endif
				tab_axis_y_u16(ldpm_maf_19, maf);
			a = tab_map_u8(ip_iga_aj_ron_98__n__maf);
			iga_aj = (sint8)(f_51516(fac_ron_ad_hi, (sint16)tab_map_u8(ip_iga_aj_ron_91__n__maf) - (sint16)(uint8)a, 0x00FF) + a);
			iga_aj = iga_aj + 0x80;
			if (aj_trig > 2)
				iga_aj_cor = f_5169A(iga_aj, c_fac_iga_aj_3);
			else if (aj_trig == 2)
				iga_aj_cor = f_5169A(iga_aj, c_fac_iga_aj_2);
			else
				iga_aj_cor = iga_aj;
			if (d > iga_aj_cor)
				iga_aj_cor = (sint8)d;
		}
	} else {
		if (lv_aj_act || iga_ramp_lim_active) {
			aj_trigger_window_timer = 0;
			aj_intervention_timer = 0;
			aj_pedal_window_timer = 0;
			aj_trig = 0;
			iga_ramp_lim_active = 0;
			aj_gear_hold = 0;
			lv_aj_act = 0;
			iga_aj_cor = 0;
			aj_pedal_window_active = 0;
		}
	}
}

void anti_jerk_end_sequence(void) /* 430069: 0x1D872; name inferred */
{
	aj_intervention_timer = 0;
	if (aj_trig > 1) {
		if (cfg_trans_auto)
			t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_at);
		else
			t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_mt);
	}
	t_iga_inc_aj_resi = (uint16)t_iga_inc_aj << 8;
	aj_trig = 0;
	iga_ramp_lim_active = 1;
	lv_aj_act = 0;
	iga_aj_cor = 0;
	aj_gear_hold = 0;
}

void anti_jerk_end_intervention(void) /* 430069: 0x1D8BE; name inferred */
{
	aj_intervention_timer = 0;
	iga_ramp_lim_active = 1;
	lv_aj_act = 0;
	iga_aj_cor = 0;
	if (t_dly_iga_aj != 0) {
		aj_ignition_delay_active = 1;
		aj_ignition_delay_timer = t_dly_iga_aj;
	}
	if (aj_trig > 1) {
		if (cfg_trans_auto)
			t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_at);
		else
			t_iga_inc_aj = f_51A16(t_iga_inc_aj, fak_t_ar_2_mt);
	}
	t_iga_inc_aj_resi = (uint16)t_iga_inc_aj << 8;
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
	ov_ti_amp_cor = tab_curve_u16(ip_ti_amp_cor__fac_amp);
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
	maf_add_cor = add_u8_s16_sat(maf_high_byte, (sint8)v_40FE7);
}

/* opstate_fan_or_aux_req (037 f37_29D62): request flag lv_im_ef, copied to b_FDCC_6 unless b_FD8C_7. Cleared while t_ast is
   below c_t_ef_ast. Otherwise a threshold ov_pvs_min_ef is read from a curve over n_32, the curve picked by gear_ef
   (cfg_trans_auto set) or gear; below the vehicle_speed_u8 limit the flag is the calibration switch (picked by b_FD38_7),
   above it the flag is cleared while pvs_max_hi <= ov_pvs_min_ef and set once pvs_max_hi is below ov_pvs_min_ef - c_pvs_hys_ef. */
extern uint8 ov_pvs_min_ef; /* 430069: 0x40185 */
extern uint8 c_t_ef_ast; /* 430069: 0x70C93 */
extern uint8 c_vs_min_ef_at; /* 430069: 0x70DE3 */
extern uint8 c_vs_min_ef_mt; /* 430069: 0x70DE4 */
extern uint8 c_state_ch_2_ef; /* 430069: 0x70C4E */
extern uint8 c_state_vs_min_ef_at; /* 430069: 0x70C54 */
extern uint8 c_state_vs_min_ef_mt; /* 430069: 0x70C55 */
extern uint8 c_pvs_hys_ef; /* 430069: 0x70C49 */
extern bit b_FD38_7;
extern uint8 sub_u8_sat(uint16 a, uint16 b);
#define F297_SET(v) { lv_im_ef = v; if (!b_FD8C_7) b_FDCC_6 = v; }
void opstate_fan_or_aux_req(void) /* 430069: 0x297F6; name inferred */
{
	if (c_t_ef_ast > t_ast) {
		F297_SET(0)
	} else {
		tab_axis_x_u8(ldpm_n_32_27, n_32);
		if (cfg_trans_auto) {
			switch (gear_ef) {
			case 2: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_at_2_ef__n_32); break;
			case 3: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_at_3_ef__n_32); break;
			case 4: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_at_4_ef__n_32); break;
			case 5:
			case 6: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_at_5_ef__n_32); break;
			default: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_at_1_ef__n_32); break;
			}
			if (vehicle_speed_u8 < c_vs_min_ef_at) {
				if (b_FD38_7) {
					if (!c_state_ch_2_ef)
						F297_SET(0)
					else
						F297_SET(1)
				} else {
					if (!c_state_vs_min_ef_at)
						F297_SET(0)
					else
						F297_SET(1)
				}
			} else if (pvs_max_hi > ov_pvs_min_ef) {
				F297_SET(0)
			} else if (sub_u8_sat(ov_pvs_min_ef, c_pvs_hys_ef) > pvs_max_hi) {
				F297_SET(1)
			}
		} else {
			switch (gear) {
			case 2: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_mt_2_ef__n_32); break;
			case 3: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_mt_3_ef__n_32); break;
			case 4: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_mt_4_ef__n_32); break;
			case 5: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_mt_5_ef__n_32); break;
			default: ov_pvs_min_ef = tab_curve_u8(ip_pvs_min_mt_1_ef__n_32); break;
			}
			if (vehicle_speed_u8 < c_vs_min_ef_mt) {
				if (b_FD38_7) {
					if (!c_state_ch_2_ef)
						F297_SET(0)
					else
						F297_SET(1)
				} else {
					if (!c_state_vs_min_ef_mt)
						F297_SET(0)
					else
						F297_SET(1)
				}
			} else if (pvs_max_hi > ov_pvs_min_ef) {
				F297_SET(0)
			} else if (sub_u8_sat(ov_pvs_min_ef, c_pvs_hys_ef) > pvs_max_hi) {
				F297_SET(1)
			}
		}
	}
}


/* opstate_rpm_window_fsm (037 f37_2F610): engine-speed window state lv_n_max with the step counters opstate_rpm_win_st / v_403EC. With
   b_FD40_8 the step time v_403F3 is read from a curve over n_32 and the limit n_max_av is n_32, or x_E319
   when that is lower or eng_n_max_lim is above n_32. Inside the window (lv_n_max) the counters run down (b_FDAC_7
   / b_FDAC_8 phases) and leave the window, or count up to 13 below v_403F0; outside it, n_32 at v_403F0 or
   n_max_av enters it. While in the window above c_n_lim_min the scaled speed xl_E378 updates the maximum n_lim
   (with eng_run_time_ee in trt_n_lim) and b_FD40_7 counts n_lim_ctr once. Twin: the same link-order slot (after
   n_max_limit, before the ee record pair) and the same caller (sched_task_slow_diag / f37_2FDBA). */
extern uint8 v_403EC;
extern volatile uint16 x_vol_u16_E37A;   /* the high word of xl_E378: the test reads it back from memory */
extern const uint16 c_n_lim_min; /* 430069: 0x707A8 */
extern bit b_FDAC_7, b_FDAC_8, b_FD40_7;
void opstate_rpm_window_fsm(void) /* 430069: 0x3A296; name inferred */
{
	if (b_FD40_8) {
		tab_axis_x_u8_idx(ldp_n_32__n_max_cycnr_diag, n_32);
		v_403F3 = tab_curve_u8_idx(id_n_max_cycnr_diag__n);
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
	fcut_pattern();
	if (lv_n_max) {
		if (n_engine > c_n_lim_min) {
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
