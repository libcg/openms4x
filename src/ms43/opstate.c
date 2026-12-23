/* opstate_mode_update (037 f37_2C630): engine operating state machine (start / run / after-run states in opst_stop..12, with the
 * state code in warmup_enrich_stage, i_FD98 and the low bits of sys_flags_fd9a) */
#include "ms43.h"
#include "protos.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#if SW_VERSION == 430069
#pragma c166cc cpu21s on
#endif
#include "bankst.h"
#include "calobj.h"
#include "e4bc.h"
#include "globals.h"

#define TB_f2A3EC_1     VSEL(0x001D06A4, 0x001D063A)
#define TB_f2A3EC_2     VSEL(0x001D3AE0, 0x001D3A55)
#define TB_f2A3EC_3     VSEL(0x001D0031, 0x001D0031)
#define TB_f2A3EC_4     VSEL(0x001D18EA, 0x001D169E)
#define TB_f2A3EC_5     VSEL(0x001D0F7C, 0x001D0EA0)
#define TB_f2A3EC_6     VSEL(0x001D2F85, 0x001D2F94)
#define TB_f2A3EC_7     VSEL(0x001D2EDD, 0x001D2EEC)
#define TB_f2A3EC_8     VSEL(0x001D2ED9, 0x001D2EE8)
#define TB_f2A3EC_9     VSEL(0x001D0086, 0x001D0086)
#define TB_f2A3EC_10    VSEL(0x001D1E63, 0x001D1D97)
#define TB_f2A3EC_11    VSEL(0x001D1E69, 0x001D1D9D)
#define TB_f2A3EC_12    VSEL(0x001E123A, 0x001E1034)
#define TB_f2A3EC_13    VSEL(0x001D0036, 0x001D0036)
#define TB_f2A3EC_14    VSEL(0x001D18EE, 0x001D16A2)
#define TB_f2A3EC_15    VSEL(0x001D023A, 0x001D0217)
#define TB_f2A3EC_16    VSEL(0x001D0C06, 0x001D0B38)
#define TB_f2A3EC_17    VSEL(0x001D2036, 0x001D1F0B)
#define TB_f2A3EC_18    VSEL(0x001D1FF6, 0x001D1EEB)
#define TB_f2A3EC_19    VSEL(0x001D2056, 0x001D2056)
#define TB_f2A3EC_20    VSEL(0x001D2016, 0x001D2016)
#define TB_f2A3EC_21    VSEL(0x001D1FD6, 0x001D1ECB)
#define TB_f2A3EC_22    VSEL(0x001D0161, 0x001D0161)
#define TB_f2A3EC_23    VSEL(0x001E3C62, 0x001E33AA)
#define TB_f2A3EC_24    VSEL(0x001D02F9, 0x001D02BF)
#define TB_f2A3EC_25    VSEL(0x001E1F1C, 0x001E1C0E)
#define TB_f2A3EC_26    VSEL(0x001E35D4, 0x001E3088)

extern uint8 i_FBE0, v_4007F, v_4012B, v_401A5, v_401A6, v_401A7, v_401AA, v_401AB, v_401F5, v_4042F, v_40433, v_40450, v_4047F, v_40847, v_40A93, v_40C01, v_40C1B, v_40D2F, v_40D30, v_40E9D, v_40E9E, x_E321, x_E323;
extern sint8 v_4020C;
extern uint16 i_FD94, i_FD98, v_406B0, v_406FE, v_40720, v_40858, v_408E0, v_4090E, v_40910, v_40912, v_40C2C, v_40C2E, v_40C5E, v_40C70, v_40D36, v_40DA8, v_40DDE, v_40EA2, v_40F16, x_E0E4, x_E29E, x_E32A, x_E32C, x_E33A, x_E3C2, x_E3FA, x_E406, x_E40C, x_E580, x_E582, x_E584, x_E586;
extern const uint8 c_70ACA, c_70B2B, c_70B44, c_70B52, c_70B54, c_70B6C, c_70BC5, c_70BE8, c_70BE9, c_70BF2, c_70C16, c_70C18, c_70C19, c_70C25, c_70C2C, c_70C2D, c_70CA5, c_70CB6, c_70CC8, c_70CFF, c_70D06, c_70D08, c_70DD4, c_70DD5, c_70DE7;
extern const uint16 c_70122, c_7069E, c_706A0, c_7075A, c_70846, c_70850, c_70882, c_70892, c_708EE, c_70912, c_70914, c_70970;
extern bit b_FD2E_1, b_FD2E_12, b_FD34_13, b_FD36_6, b_FD36_7, b_FD38_2, b_FD38_4, b_FD38_5, b_FD38_8, b_FD38_9, b_FD42_7, b_FD44_0, b_FD50_12, b_FD94_7, b_FD9A_12, b_FD9A_3;
/* mixed byte/word use:  */


extern const sint8 c_70E2F;
#if SW_VERSION == 430037
extern uint16 x37_E384;
extern const uint16 c37_7012E;
extern bit b37_FD28_8, b37_FD28_9;
#endif
extern uint32 x_u32_E582;
extern const uint8 c_6C6CC[];
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern void tab_axis_y_u16(uint32 p, uint16 v);
extern void tab_axis_x_u8_idx(uint32 p, uint16 v);
extern uint8 tab_curve_u8(uint32 p), tab_curve_u8_idx(uint32 p), tab_map_u8(uint32 p);
extern uint16 tab_curve_u16_idx(uint32 p), tab_map_u16(uint32 p);
extern uint8 tab_dcurve_b_u8(const uint8 *t, uint16 x);
extern sint8 mul_s16_shr8_s8(sint16 a, uint16 b);
extern uint8 sub_u8_sat(uint8 a, uint8 b), f_51174(uint8 a, uint8 b);
extern void opst_x_e13c_reset_max(void), iga_puc_deacc(void), isa_ad_limit(void), isapwm_i_limit(void), map_calc_tco(void),
    lam_bank_d52_reset(void), lam_bank_d4c_bit3_latch(void), lam_bank_d4c_bit4_latch(void), sa_diag(void), ds2_adapt_init_and_reset(void), tco_st_diag_reset(void), tco_diag_bounds_init_b(void),
    fuel_wallfilm_start_init(void), fuel_wf_flag_fd4c13_set(void), opst_flag_fd5c1_set(void), lam_bank_accum_zero(void), fsd_stop_max(void), maf_int_dly_puc_max_calc(void),
    ch_2_timer_reset(void), ch_2_time_calc(void), iga_lgrd_ch(void), cat_ch3_idle_timer_reset(void), cat_ch3_pl_timer_reset(void);

inline bit nzw(uint16 x) { return x != 0; }

#if SW_VERSION == 430069
#define ST_ON       (b_FD44_3 && tq_limit_mode != 2 && tq_limit_mode != 5)
#else
#define ST_ON       (b_FD44_3 && tq_limit_mode != 2)
#endif

#if SW_VERSION == 430069
#define ST_NOTB20   !cfg_trans_smg &&
#else
#define ST_NOTB20
#endif

#define ST_SET(a, b, c, d, e, f) opst_stop = a; opst_start = b; opst_idle = c; opst_part_load = d; opst_overrun = e; opst_puc = f
#define ST_CRANKSTOP  ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; ign_ramp_hold_flag = 0
#define ST_CLRDIAG \
    b_FD2C_0 = 0; b_FD2C_1 = 0; b_FD2C_4 = 0; b_FD30_3 = 0; b_FD2E_11 = 0; b_FD2E_13 = 0; \
    x_E2B0 = 0; x_E2AE = 0; x_E2AC = 0
#if SW_VERSION == 430069
#define FLTACC      fcut_req_misfire_cat
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#else
#define FLTACC      fcut_req_ign_coil
#define ST_FLTOR    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock
#endif
#define ST_ADAPT \
    v_40847 = scale_centered_u8(v_40847, c_70B6C); \
    v_40C1B = mul_s16_shr8_s8((sint8)(v_40C1B - 0x80), c_70B52) + 0x80

/* Update engine operating-state flags, timers, and catalyst/adaptation modes. */
void opstate_mode_update(void) /* 430069: 0x2A3EC */
{
    uint16 w;

    if (!flt_vanos_any) {
        if (flag_ac_clutch_on)
            v_401AB = v_401A6;
        else
            v_401AB = v_401A7;
    } else
        v_401AB = c_70C18;
    if (!b_FD2C_13) {
        if (b_FD2C_14)
            v_401A9 = v_401A8;
        else if (flag_at_in_gear)
            v_401A9 = c_70BE9;
        else
            v_401A9 = c_70BE8;
    }
    if (opst_part_load) {
        if (v_4007F < c_70BF2) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            i_FD98 = 2;
            v_40220 = 0x80;
            b_FD30_4 = 0; ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; b_FD32_8 = 0; b_FD32_7 = 0; b_FD32_14 = 0;
            x_E3BE = 0;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            v_4119A = 0;
            b_FD4E_2 = 0; b_FD4E_3 = 0;
            x_E3C8 = 0;
            i_FD94 = 0;
            i_FD92 = 0;
            v_40C5E = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            v_4012B = 0x10;
            b_FD24_13 = 0;
            b_FDCE_9 = 0;
            if (!b_FD8C_12)
                b_FDCC_9 = 0;
            x_E3A8 = 0; x_E3CC = 0; x_E3AA = 0; x_E41A = 0;
            flag_ac_clutch_on = 0; ac_delay_curve_armed = 0; ac_delay_curve_armed = 0; flag_ac_delay_armed = 0; b_FD9E_14 = 0;
            ch_2_timer_reset();
            iga_lgrd_ch();
        } else if (ST_ON) {
            if (x_E0E4 < v_408E0) {
                ST_SET(0, 0, 1, 0, 0, 0);
                warmup_enrich_stage = 4;
                _bfld(sys_flags_fd9a, 0x0007, 0x0002);
                i_FD98 = 0x20;
                b_FD34_14 = 1;
                b_FD38_8 = 0;
                b_FD2E_12 = 1;
                cat_ch3_idle_timer_reset();
            } else {
                tab_axis_x_u8(TB_f2A3EC_1, v_4007F);
                if (ST_NOTB20 b_FD44_0 && v_40433 > c_70D06 && x_E323 >= c_70BC5 &&
                    tab_curve_u8(TB_f2A3EC_2) < x_E321) {
                    if (v_4007F >= c_70C16 || b_FD2E_11) {
                        b_FD2C_1 = 1;
                        if (v_4007F >= v_401AB)
                            b_FD2C_4 = 1;
                        tab_axis_x_u8_idx(TB_f2A3EC_3, v_4007F);
                        b_FD2E_13 = nzw(tab_curve_u8_idx(TB_f2A3EC_4));
                        tab_axis_x_u16(TB_f2A3EC_5, x_E0E4);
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
                    if (v_4007F > c_70C19 && v_4047F > c_70DE7 && v_40433 > c_70D08 && w > v_406B0) {
                        ign_ramp_init_flag = 1;
                        tab_axis_x_u8_idx(TB_f2A3EC_9, v_4007F);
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
            v_40220 = 0x80;
            b_FD30_4 = 0; ign_tq_red_req_b = 0; ign_tq_red_req_a = 0; b_FD32_8 = 0; b_FD32_7 = 0; b_FD32_14 = 0;
            x_E3BE = 0;
        }
    } else if (opst_overrun) {
        if (ST_ON) {
            ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2;
            if (x_E0E4 >= v_408E0) {
                if (flag_clutch_pressed)
                    ign_ramp_init_flag = 0;
                if (b_FD2A_15 && !ign_ramp_init_flag) {
                    b_FD2A_15 = 0;
                    iga_puc_deacc();
                }
                if ((b_FD2C_1 && v_4007F >= v_401AB) ||
                    (!(v_4007F < v_401A9 + v_401AB || b_FD36_10) &&
                     (v_4007F >= v_401AA || (v_4007F < v_401AA && c_70E2F <= eng_rpm_accel)))) {
                    if (!b_FD2C_13) {
                        v_401A9 = v_401A8;
                        b_FD2C_14 = 1;
                        x_E2A2 = 0;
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
                                v_401A9 = c_70BE9;
                            else
                                v_401A9 = c_70BE8;
                            b_FD2C_14 = 0;
                            x_E2A2 = c_70122;
                        }
                        b_FD3E_15 = 0; b_FD3E_8 = 0; b_FD3E_7 = 0; b_FD3E_5 = 0; b_FD3E_11 = 0; b_FD3E_9 = 0;
                        b_FD3E_6 = 0; b_FD3E_10 = 0; b_FD3E_12 = 0;
                        v_40C2C = 0; v_40C2E = 0; v_40C34 = 0; v_40C30 = 0;
                        v_40C70 &= 0xFFEF;
                        v_40DDE &= 0xFFEF;
                        x_E3E0 = c_70CB6;
                        x_E400 = c_708EE;
                        b_FD2C_5 = 0;
                        if (b_FD9A_6)
                            v_4046B = 0;
                        v_4117A = 0; v_4116E = 0; v_41176 = 0;
                        v_4045A = 0;
                        v_40DA8 = 0;
                        b_FD4C_11 = 0; b_FD4C_7 = 0; b_FD4C_9 = 0; b_FD9A_6 = 0; b_FD4E_6 = 0; b_FD4E_8 = 0;
                        if (b_FD9A_9)
                            v_4046C = 0;
                        v_4117C = 0; v_41170 = 0; v_41178 = 0;
                        v_4045B = 0;
                        v_40F16 = 0;
                        b_FD4C_12 = 0; b_FD4C_8 = 0; b_FD4C_10 = 0; b_FD9A_9 = 0; b_FD4E_7 = 0; b_FD4E_9 = 0;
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
                if (v_40433 < c_70CFF)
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
            if (v_40433 < c_70CFF)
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
            b_FD9A_12 = 1;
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
            if ((ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2) || b_FD36_10 || v_4007F < v_401AB) {
                if (x_E0E4 >= v_408E0) {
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
                b_FD9A_12 = 1;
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
        if (v_4007F < c_70BF2) {
            ST_SET(0, 1, 0, 0, 0, 0);
            warmup_enrich_stage = 2;
            _bfld(sys_flags_fd9a, 0x0007, 0x0001);
            i_FD98 = 8;
            ST_CRANKSTOP;
            ign_ramp_en_flag = 0; b_FD4E_1 = 0;
            v_4119A = 0;
            b_FD4E_2 = 0; b_FD4E_3 = 0;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            x_E3C8 = 0;
            i_FD94 = 0;
            i_FD92 = 0;
            v_40C5E = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            v_4012B = 0x10;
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
            x_E4BC = 0;
            x_E4BA = 0;
            ST_ADAPT;
            b_FD30_5 = 1;
            b_FD2E_12 = 1;
            b_FD4E_0 = 1;
            x_E3C2 = 0;
            b_FD38_8 = 0;
#if SW_VERSION == 430069
            v_40189 = 0;
#endif
        } else if (x_E0E4 >= v_408E0) {
            ST_SET(0, 0, 0, 0, 1, 0);
            warmup_enrich_stage = 0x10;
            _bfld(sys_flags_fd9a, 0x0007, 0x0004);
            i_FD98 = 0x40;
            ST_CRANKSTOP;
            isa_ad_limit();
            b_FD34_15 = 0; b_FD36_7 = 0; b_FD36_6 = 0;
            b_FD76_13 = 0;
            i_FBA4 = 0;
            x_E4BC = 0;
            x_E4BA = 0;
            iga_puc_deacc();
            b_FD2C_5 = 1;
            ST_ADAPT;
            b_FD30_5 = 1;
            b_FD4E_0 = 1;
            x_E3C2 = 0;
            b_FD38_8 = 0;
#if SW_VERSION == 430069
            v_40189 = 0;
#endif
        } else if (b_FD9A_12)
            ign_ramp_en_flag = ign_ramp_en_flag | b_FD48_2;
    } else if (opst_start) {
        if (v_4007F >= v_401A5) {
            if (!ST_ON) {
                ST_SET(0, 0, 0, 1, 0, 0);
                warmup_enrich_stage = 8;
                _bfld(sys_flags_fd9a, 0x0007, 0x0003);
                i_FD98 = 1;
                isapwm_i_limit();
                b_FD76_13 = 0;
                i_FBA4 = 0;
                x_E4BC = 0;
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
            b_FD9A_3 = 1;
            fuel_wallfilm_start_init();
            b_FD4C_14 = 0;
            x_E416 = c_70CA5;
            v_4119C = 0;
            x_E3D0 = c_70912;
            x_E32A = x_E33A;
            x_E32C = x_E33A;
            b_FD42_7 = 0;
            if (cfg_o2_dn_present)
                x_E406 = c_70970;
            x_E29E = 0;
            x_E3C8 = c_70850;
            v_40136 = 1;
            b_FD94_13 = 1;
            b_FD94_7 = 1;
            _bfld(i_FD94, 0x007F, 0x0001);
            _bfld(i_FD94, 0x0F00, 0x0100);
            v_40720 = 0;
            cp_purge_fac = 0;
            cp_lam_adapt_err = 0x8000;
            v_4012C = 0;
            v_4012D = 0;
            v_40D30 = v_40D2F;
            v_40E9E = v_40E9D;
            v_40D36 = 0;
            v_40EA2 = 0;
            v_40D36 = 0;
            v_40EA2 = 0;
            v_4012A = 0;
            v_4012B = 0x10;
            b_FD24_13 = 0;
            tab_axis_x_u8_idx(TB_f2A3EC_13, v_4042F);
            x_E3FA = tab_curve_u8_idx(TB_f2A3EC_14);
            tab_axis_x_u8(TB_f2A3EC_15, v_40450);
            tab_axis_y_u16(TB_f2A3EC_16, v_406FE);
#if SW_VERSION == 430069
            if (cfg_trans_auto) {
                v_40A93 = tab_map_u8(TB_f2A3EC_17) - 0x80;
                v_40C01 = tab_map_u8(TB_f2A3EC_18) - 0x80;
            } else {
                v_40A93 = tab_map_u8(TB_f2A3EC_19) - 0x80;
                v_40C01 = tab_map_u8(TB_f2A3EC_20) - 0x80;
            }
#else
            v_40A93 = tab_map_u8(TB_f2A3EC_17) - 0x80;
            v_40C01 = tab_map_u8(TB_f2A3EC_18) - 0x80;
#endif
            v_4020C = tab_map_u8(TB_f2A3EC_21) - 0x80;
            x_E3FC = c_70846;
            ac_delay_curve_armed = 1;
            x_E3CC = c_70ACA;
#if SW_VERSION == 430069
            v_40189 = c_70B44;
            if ((v_40188 = tab_dcurve_b_u8(c_6C6CC, v_40450)) == 0)
                b_FD2A_13 = 0;
            else
                b_FD2A_13 = 1;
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
            x_E326 = c_7075A;
            b_FD48_3 = 1;
            ch_2_time_calc();
            if (v_4047F <= c_70DD4) {
                tab_axis_x_u8(TB_f2A3EC_22, v_40450);
                tab_axis_y_u16(TB_f2A3EC_16, v_406FE);
                if ((x_E40C = tab_map_u16(TB_f2A3EC_23)) != 0) {
                    tab_axis_x_u8(TB_f2A3EC_24, v_40450);
                    tab_axis_y_u16(TB_f2A3EC_16, v_406FE);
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
#if SW_VERSION == 430069
            b_FD50_12 = 0;
            lam_bank_accum_zero();
            tco_st_diag_reset();
            tco_diag_bounds_init_b();
            x_u32_E582 = (uint32)(x_E580 = c_70914) * 20;
            x_E586 = c_70914 >> 13;
            b_FD28_2 = 0;
            i_FBE6 = c_70B2B;
            v_40157 = f_51174(v_40157, sub_u8_sat(c_70C2C, i_FBE0));
            v_40156 = c_70C2D;
            i_FBE0 = c_70C2C;
#endif
        } else
            map_calc_tco();
    }
    b_FD2E_0 = tq_limit_mode == 2;
#if SW_VERSION == 430069
    b_FD2E_1 = tq_limit_mode == 5;
#endif
}

extern uint8 v_401AC;
extern bit b_FDA8_1;
extern uint8 x_E34D;
extern uint8 tab_dcurve_b_u8_idx(uint16 t, uint16 x);
/* eng_thermal_rpm_limit: eng_therm_lim_stage from the v_4017E stage sequence, the maps into v_40184/v_40181 and the v_407EE
   integrator; v_407E8 is eng_therm_lim_stage scaled by 100/256. */
extern const uint8 c_70CD3, c_70CD8, c_70CE3, c_70CE4, c_70CFD, c_70D12, c_70D13, c_70D14, c_70D42, c_70D44,
	c_70D46, c_70D47, c_70E1E, c_70E1F, c_70E20, c_conf_cru_main_swi;
extern const sint8 c_70E36, c_tam_sub;
extern sint8 v_40101, v_40182, v_40183;
extern uint8 v_4017E, v_40181, v_40184, tia;
extern uint16 x_E334;
extern bit b_FD1C_14, b_FDC0_9;
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern sint8 sub_s8_sat_lo(sint8 a, uint8 b), sub_s8_sat(uint8 a, uint8 b);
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
				s = v_40101;
			else if (can_rx_slot1_valid)
				s = c_tam_sub;
			else
				s = v_40101;
		} else
			s = c_tam_sub;
		if (toil < c_70E20 || s < c_70E36 || tia < c_70D46) {
			if (v_4017E == 4)
				v_4017E = 1;
			else {
				v_40184 = c_70D14;
				v_4017E = 0;
			}
		} else
			v_4017E = 4;
		switch (v_4017E) {
		case 1:
			if (sub_u8_sat(c_70E20, c_70E1E) > toil) {
				v_40184 = c_70D14;
				break;
			}
			v_4017E = 2;
		case 2:
			if (s < sub_s8_sat_lo(c_70E36, c_70CD3)) {
				v_40184 = c_70D14;
				break;
			}
			v_4017E = 3;
		case 3:
			if (sub_u8_sat(c_70D46, c_70D47) > tia) {
				v_40184 = c_70D14;
				break;
			}
			v_4017E = 4;
		case 4:
			tab_axis_x_u8_idx(TB_f293DC_1, n_32);
			tab_axis_y_u8_idx(TB_f293DC_2, (uint8)(x_E334 >> 8));
			if (cfg_can_egs_present)
				v_40184 = tab_map_u8_idx(TB_f293DC_3);
			else
				v_40184 = tab_map_u8_idx(TB_f293DC_4);
		}
		if (v_40434 >= c_70E1F || (v_40434 >= c_70E20 && tia > c_70D44))
			b_FD28_15 = 1;
		else if (sub_u8_sat(c_70E1F, c_70E1E) > v_40434 || (v_40434 >= c_70E20 && sub_u8_sat(c_70D44, c_70D42) > tia)
			 || sub_u8_sat(c_70E20, c_70E1E) > v_40434)
			b_FD28_15 = 0;
		if (b_FD28_15 && v_40184 > c_70D13)
			v_40184 = c_70D13;
		if (cfg_o2_dn_present) {
			if (tco_raw > c_70CE4)
				b_FD2A_0 = 1;
			else if (sub_u8_sat(c_70CE4, c_70CE3) > tco_raw)
				b_FD2A_0 = 0;
		} else
			b_FD2A_0 = 0;
		if (b_FD2A_0 && v_40184 > c_70D12)
			v_40184 = c_70D12;
		if (b_FD1C_14 && v_40184 > c_70CD8)
			v_40184 = c_70CD8;
		tab_axis_x_u8_idx(TB_f293DC_5, n_32);
		tab_axis_y_u8_idx(TB_f293DC_6, v_40184);
		v_40181 = tab_map_u8_idx(TB_f293DC_7);
		if (!b_FDC0_9) {
			v_40183 = sub_s8_sat(v_40184, tco);
			tab_axis_x_u8(TB_f293DC_8, (uint8)(v_40183 + 0x80));
			v_40182 = tab_curve_u8(TB_f293DC_9) + 0x80;
			v_407EE = add_s16_sat(v_407EE, (sint16)(sint8)(tab_curve_u8(TB_f293DC_10) + 0x80) << 5);
			w = v_40181 + v_40182;
		} else
			w = v_40181;
		if (w < 3) {
			if (!b_FDC0_9 && (sint16)v_407EE < 0)
				v_407EE = 0;
			eng_therm_lim_stage = 3;
		} else if (w > 0xFF) {
			if (!b_FDC0_9 && (sint16)v_407EE > 0)
				v_407EE = 0;
			eng_therm_lim_stage = 0xFF;
		} else if (!b_FDC0_9) {
			t = ((sint16)v_407EE >> 8) + w;
			if (t < 3) {
				v_407EE = (3 - w) << 8;
				eng_therm_lim_stage = 3;
			} else if (t > 0xFF) {
				v_407EE = (0xFF - w) << 8;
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
extern uint16 n_engine, v_407F2, v_40818[];
extern sint16 v_40800[];
extern sint16 v_4080C[];
extern const uint8 c_6C69C[], c_6C690[], c_6C66C[], c_6C684[], tab_6C678[12], c_70B31;
extern const uint16 c_6C6A8[6];
extern uint16 mul_u16_shr8_sat15(uint16 a, uint16 b);
extern sint16 mul_s16_u16_sat(uint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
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
#if SW_VERSION == 430037   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
			v_407F4[k] = lerp_u16(v_407F4[k] + OFS16_ZERO, div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]) + OFS16_ZERO,
				(uint16)c_70B31 << 8) + OFS16_ZERO;
#else
			v_407F4[k] = lerp_s16(v_407F4[k], div_frac_s16_sat(v_4080C[k] >> 4, -v_40800[k]), (uint16)c_70B31 << 8);
#endif
		}
		v_40818[cyl_idx_knock] = s;
	} else {
		v_407F2 &= ~c_6C6A8[c_6C690[cyl_idx_bank_ofs]];
		v_40800[cyl_idx_knock] = 0x8000;
	}
}

/* disa_flap_ctrl_update (037 0x4A3DA): a tia-corrected engine speed and maf, each latched into v_411BC / v_411BA once it
   moves by more than its threshold, select a map that sets or clears b_FDCE_13 (copied to b_FDCC_13 unless
   b_FD8C_6 holds it); cleared during start (opst_stop / opst_start) or below the c_70D0D coolant threshold. */
extern const uint16 c_707A4;
extern const uint8 c_70BC8, c_70D0D;
extern uint8 x_E34B;
extern void tab_axis_x_u16_idx(uint32 p, uint16 v), tab_axis_y_u16_idx(uint32 p, uint16 v);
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
		b_FDCE_13 = 0;
		if (!b_FD8C_6)
			b_FDCC_13 = 0;
	} else {
		tab_axis_y_u16_idx(TB_f2FED6_3, n);
		if (tab_curve_u8_idx(TB_f2FED6_4) > x_E34B) {
			tab_axis_y_u16_idx(TB_f2FED6_5, v_411BC);
			tab_axis_x_u16_idx(TB_f2FED6_6, v_411BA);
			if (tab_map_u8_idx(TB_f2FED6_7) == 0) {
				b_FDCE_13 = 0;
				if (!b_FD8C_6)
					b_FDCC_13 = 0;
			} else {
				b_FDCE_13 = 1;
				if (!b_FD8C_6)
					b_FDCC_13 = 1;
			}
		} else {
			tab_axis_y_u16_idx(TB_f2FED6_5, v_411BC);
			if (tab_curve_u8_idx(TB_f2FED6_8) == 0) {
				b_FDCE_13 = 0;
				if (!b_FD8C_6)
					b_FDCC_13 = 0;
			} else {
				b_FDCE_13 = 1;
				if (!b_FD8C_6)
					b_FDCC_13 = 1;
			}
		}
	}
}

/* opstate_ac_load_fsm (037 f37_3EFC8): per-call checks of v_4040B against the curves TB_f3D3AA_1/2 (b_FD38_14, b_FD42_13
   with ac_delay on its rising edge, b_FD44_2 at c_70C3E), the five-state machine v_4117E (0 wait for
   !b_FD34_10, 1 armed, 2 release b_FD9A_10 / gear-dependent limit x_E426, 3 holding, 4 done) and the difference
   x_E348 of x_E34A and v_40FFC with its limit flags (b_FD42_14/15, b_FD44_0/10, b_FDA8_1, b_FD2A_12).  Twin by its
   caller sched_task_slow_diag's C (both versions) and link order; the only real difference is the v_40189 gate, 430069 only. */
extern uint8 v_40418;
extern uint16 x_E426, x_E348, x_E3E2;
extern volatile uint16 x_E34A;   /* volatile: the stock reuses r4 after `cmp r4, [0x8FFC]` (no R1.2l hold) */
extern const uint8 c_70C3E, c_70C12, c_70BF4, c_70DD8, c_70BFB, c_70C48, c_70C44, c_70C9D, c_70C3F;
extern const uint16 c_70712, c_707F8;
extern bit b_FD44_10, b_FD42_14, b_FD42_15, b_FD44_0, b_FD38_14, b_FD44_2, b_FD44_6;
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);
extern void ac_delay(void), pvs_grd_min_adapt(void);
#define TB_f3D3AA_0   VSEL(0x001D0B6C, 0x001D0AC8)
#define TB_f3D3AA_1   VSEL(0x001D1D7F, 0x001D1CB3)
#define TB_f3D3AA_2   VSEL(0x001D1D6F, 0x001D1CA3)
#define TB_f3D3AA_3   VSEL(0x4D24, 0x4AC0)
#define TB_f3D3AA_4   VSEL(0x4D2C, 0x4AC8)
#define TB_f3D3AA_5   VSEL(0x001D0797, 0x001D06FE)
#define TB_f3D3AA_6   VSEL(0x001D3E4F, 0x001D3C48)
#define TB_f3D3AA_7   VSEL(0x001D002C, 0x001D002C)
#define TB_f3D3AA_8   VSEL(0x001D1D97, 0x001D1CCB)
#define TB_f3D3AA_9   VSEL(0x001D0071, 0x001D0071)
#define TB_f3D3AA_10  VSEL(0x001D1D9B, 0x001D1CCF)
#define TB_f3D3AA_11  VSEL(0x001D3E55, 0x001D3C4E)
#if SW_VERSION == 430069
#define F3D3AA_GATE   (!v_40189)
#else
#define F3D3AA_GATE   1
#endif
#pragma c166cc swtab 6CEA6
void opstate_ac_load_fsm(void) /* 430069: 0x3D3AA; name inferred */
{
	b_FD44_10 = 0;
	b_FD42_14 = 0;
	b_FD42_15 = 0;
	b_FD44_0 = 0;
	if (!b_FD44_3) {
		tab_axis_y_u16_idx(TB_f3D3AA_0, x_E0E4);
		if (tab_curve_u8_idx(TB_f3D3AA_1) < v_4040B)
			b_FD38_14 = 1;
		else
			b_FD38_14 = 0;
		if (tab_curve_u8_idx(TB_f3D3AA_2) <= v_4040B) {
			if (!b_FD42_13)
				ac_delay();
			b_FD42_13 = 1;
		} else
			b_FD42_13 = 0;
		if (v_4040B >= c_70C3E) {
			if (!b_FD44_2) {
				ac_delay();
				b_FD44_2 = 1;
			}
		} else
			b_FD44_2 = 0;
		switch (v_4117E) {
		case 0:
			if (!b_FD34_10)
				v_4117E = 1;
			break;
		case 1:
			if (b_FD42_13 && v_4007F >= c_70C12 && (lam_mv_dif_cp >= c_70712 || v_4007F >= c_70BF4)) {
				b_FD9A_10 = 1;
				v_4117E = 2;
			}
			break;
		case 2:
			if (!b_FD42_13 || v_4007F < c_70C12) {
				b_FD9A_10 = 0;
				v_411A0 = 0;
				v_4117E = 1;
			} else if (v_4047F > c_70DD8 && v_4007F < c_70BFB) {
				if (cfg_trans_auto)
					x_E426 = tab_dcurve_b_u8_idx(TB_f3D3AA_3, v_401AC);
				else
					x_E426 = tab_dcurve_b_u8_idx(TB_f3D3AA_4, v_401AC);
				b_FD44_6 = 0;
				v_4117E = 3;
				if (cfg_trans_auto)
					v_40418 = v_401AC;
			}
			break;
		case 3:
			if (!b_FD42_13 || v_4007F < c_70C12) {
				b_FD9A_10 = 0;
				v_411A0 = 0;
				v_4117E = 1;
			} else if (v_4007F > c_70BFB) {
				x_E426 = 0;
				v_4117E = 2;
			} else if (cfg_trans_auto && v_40418 != v_401AC) {
				x_E426 = tab_dcurve_b_u8_idx(TB_f3D3AA_4, v_401AC);
				b_FD44_6 = 0;
				v_40418 = v_401AC;
			} else if (b_FD44_6) {
				b_FD9A_10 = 0;
				v_411A0 = 0;
				v_4117E = 4;
			}
			break;
		case 4:
			if (!b_FD42_13 || v_4007F < c_70C12)
				v_4117E = 1;
			else if (v_4007F > c_70BFB) {
				v_4117E = 2;
				b_FD9A_10 = 1;
			}
			break;
		}
	} else {
		b_FD9A_10 = 0;
		v_411A0 = 0;
	}
	if (x_E34A < v_40FFC) {
		b_FD42_15 = 1;
		x_E348 = v_40FFC - x_E34A;
		if (x_E349 >= c_70C48)
			b_FD44_0 = 1;
		if (x_E349 > c_70C44 && !b_FDA8_1) {
			b_FDA8_1 = 1;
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
		x_E348 = x_E34A - v_40FFC;
		tab_axis_x_u8_idx(TB_f3D3AA_7, v_4007F);
		if (tab_curve_u8_idx(TB_f3D3AA_8) <= x_E349)
			b_FD42_14 = 1;
		if (x_E349 < c_70C3F)
			b_FD42_15 = 1;
		else
			b_FD42_15 = 0;
		tab_axis_x_u8_idx(TB_f3D3AA_9, v_4007F);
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
#pragma c166cc swtab off

static inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }
static inline bit any2(bit a, bit b) { return a || b; }

extern const uint8 c_70DF1, c_70DF2, c_70B1F;
extern uint8 f_51A16(uint16 a, uint16 b);
extern uint16 f_51184(uint16 a, uint16 b), f_51BFE(uint16 a, uint16 b);
extern uint8 v_4007F, ZEROS_FF1C;

extern bit b_FD1A_4, b_FD1E_7;
extern uint8 v_400D9, v_401AC, v_401AD, v_40433, v_4047F;
extern sint8 v_400DB;
extern sint16 v_406EC, v_406EE, v_406F0;
extern uint16 x_E3B6;
extern const uint16 c_70774;
extern const uint8 c_70B68, c_70B69, c_70BEF, c_70C0E, c_70C26, c_70C70, c_70C88, c_70CA2, c_70CF6, c_70DD0, c_70DE0;
#if SW_VERSION == 430069
extern uint16 x_E336;
extern const uint8 c_70B16, c_70DE1;
#endif
extern uint8 x_E305;
extern sint16 f_51308(sint16 a, uint16 b);
extern sint16 f_51516(uint16 a, sint16 b, uint16 c);
extern sint8 f_5169A(sint8 a, uint8 b);
extern sint8 f_51BEC(sint8 a, uint8 b);

#if SW_VERSION == 430069
#pragma c166cc swtab 6C468
#endif
void opstate_overrun_fuel_adapt(void) /* 430069: 0x1D342; name inferred */
{
	sint16 d;
	uint16 a, b;

	if (opst_part_load && !flt_crank_sensor &&
	    !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6 &&
	    !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 &&
	    v_40433 > c_70CF6 &&
	    v_4007F > c_70C0E && v_4007F < c_70BEF &&
#if SW_VERSION == 430069
	    v_4047F < c_70DD0 && (sint16)v_4047F > (cfg_trans_smg ? (sint16)c_70DE1 : (sint16)c_70DE0) &&
#else
	    v_4047F > c_70DE0 && v_4047F < c_70DD0 &&
#endif
	    !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6) {
		if (v_4007F <= c_70C26) {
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
		v_406EC = f_51308(d, a);
		tab_axis_x_u16(VSEL(0x001D1610UL, 0x001D13C4UL), x_E0E4);
		if (tq_limit_mode != 0) {
			x_E3B4 = 0;
			iga_ramp_lim_active = 0;
			b_FD1A_3 = 0;
			b_FD18_15 = 0;
			v_400DC = 0;
		} else if (!b_FD18_15) {
			if (!b_FD1A_1 && b_FD1E_7) {
#if SW_VERSION == 430069
				if (c_70B16 != 0)
					tab_axis_y_u8(0x001D0815UL, (uint8)(x_E336 >> 8));
				else
#endif
					tab_axis_y_u8(VSEL(0x001D0815UL, 0x001D0783UL), x_E33B);
				if (v_400DD < c_70C70 && v_400DD != 0) {
					v_406F0 = tab_map_u16(VSEL(0x001F078EUL, 0x001E3C48UL)) + 0x8000;
					if (v_406EC < v_406F0) {
						v_406EE = tab_curve_u16(VSEL(0x001F073EUL, 0x001E3BF8UL)) + 0x8000;
						if (v_406EC <= v_406EE) {
							v_400DD++;
							iga_ramp_lim_active = 0;
							b_FD18_15 = 1;
							if (cfg_trans_auto)
								x_E3B4 = f_51A16(v_400D9, c_70DF1);
							else
								x_E3B4 = f_51A16(v_400D9, c_70DF2);
						}
					}
				} else if (!b_FD1A_4 && b_FD1A_2) {
					v_406F0 = tab_map_u16(VSEL(0x001F0752UL, 0x001E3C0CUL)) + 0x8000;
					if (v_406EC < v_406F0) {
						v_406EE = tab_curve_u16(VSEL(0x001F073EUL, 0x001E3BF8UL)) + 0x8000;
						if (v_406EC <= v_406EE && x_E33A > c_70774) {
							v_400DD = 1;
							iga_ramp_lim_active = 0;
							b_FD18_15 = 1;
#if SW_VERSION == 430069
							if (!cfg_trans_smg) {
#endif
								if (flag_clutch_pressed)
									v_401AD = 0;
								else
									v_401AD = v_401AC;
#if SW_VERSION == 430069
							} else {
								switch (can_rx_gear_sel) {
								case 0: v_401AD = 0; break;
								case 1: v_401AD = 1; break;
								case 2: v_401AD = 2; break;
								case 3: v_401AD = 3; break;
								case 4: v_401AD = 4; break;
								case 5:
								case 6: v_401AD = 5; break;
								case 7: v_401AD = 1; break;
								default: v_401AD = 1; break;
								}
							}
#endif
							b_FD1A_3 = 1;
							tab_axis_x_u8_idx(VSEL(0x001D00F1UL, 0x001D00F1UL), v_401AD);
							if (cfg_trans_auto) {
								v_400D8 = tab_curve_u8_idx(VSEL(0x001D1E2DUL, 0x001D1D61UL));
								v_400D9 = tab_curve_u8_idx(VSEL(0x001D1E45UL, 0x001D1D79UL));
								overrun_fuel_ad_step = tab_curve_u8_idx(VSEL(0x001D1E39UL, 0x001D1D6DUL));
							} else {
								v_400D8 = tab_curve_u8_idx(VSEL(0x001D1E33UL, 0x001D1D67UL));
								v_400D9 = tab_curve_u8_idx(VSEL(0x001D1E4BUL, 0x001D1D7FUL));
								overrun_fuel_ad_step = tab_curve_u8_idx(VSEL(0x001D1E3FUL, 0x001D1D73UL));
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
			v_406EE = tab_curve_u16(VSEL(0x001F073EUL, 0x001E3BF8UL)) + 0x8000;
			if (v_406EC > v_406EE || !b_FD1E_7) {
				x_E3B4 = 0;
				iga_ramp_lim_active = 1;
				b_FD18_15 = 0;
				v_400DC = 0;
				if (v_400D8 != 0) {
					b_FD1A_1 = 1;
					x_E3B8 = v_400D8;
				}
				if (v_400DD > 1) {
					if (cfg_trans_auto)
						overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
					else
						overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
				}
				v_406EA = (uint16)overrun_fuel_ad_step << 8;
			}
		}
		if (b_FD18_15) {
			tab_axis_x_u8_idx(VSEL(0x001D007DUL, 0x001D007DUL), v_4007F);
			d = f_51BEC(v_400DC, tab_curve_u8_idx(VSEL(0x001D198EUL, 0x001D1742UL)));
			tab_axis_x_u8(VSEL(0x001D048AUL, 0x001D0446UL), v_4007F);
#if SW_VERSION == 430069
			if (c_70B16 != 0)
				tab_axis_y_u16(0x001D0F52UL, x_E336);
			else
#endif
				tab_axis_y_u16(VSEL(0x001D0F52UL, 0x001D0E76UL), x_E33A);
			a = tab_map_u8(VSEL(0x001D2D0DUL, 0x001D2D22UL));
			v_400DB = (sint8)(f_51516(x_E305, (sint16)tab_map_u8(VSEL(0x001D2CDDUL, 0x001D2CF2UL)) - (sint16)(uint8)a, 0x00FF) + a);
			v_400DB = v_400DB + 0x80;
			if (v_400DD > 2)
				v_400DC = f_5169A(v_400DB, c_70B69);
			else if (v_400DD == 2)
				v_400DC = f_5169A(v_400DB, c_70B68);
			else
				v_400DC = v_400DB;
			if (d > v_400DC)
				v_400DC = (sint8)d;
		}
	} else {
		if (b_FD18_15 || iga_ramp_lim_active) {
			x_E3B2 = 0;
			x_E3B4 = 0;
			x_E3F8 = 0;
			v_400DD = 0;
			iga_ramp_lim_active = 0;
			b_FD1A_3 = 0;
			b_FD18_15 = 0;
			v_400DC = 0;
			b_FD1A_2 = 0;
		}
	}
}
#if SW_VERSION == 430069
#pragma c166cc swtab off
#endif

void opstate_overrun_exit_a(void) /* 430069: 0x1D872; name inferred */
{
	x_E3B4 = 0;
	if (v_400DD > 1) {
		if (cfg_trans_auto)
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
		else
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
	}
	v_406EA = (uint16)overrun_fuel_ad_step << 8;
	v_400DD = 0;
	iga_ramp_lim_active = 1;
	b_FD18_15 = 0;
	v_400DC = 0;
	b_FD1A_3 = 0;
}

void opstate_overrun_exit_b(void) /* 430069: 0x1D8BE; name inferred */
{
	x_E3B4 = 0;
	iga_ramp_lim_active = 1;
	b_FD18_15 = 0;
	v_400DC = 0;
	if (v_400D8 != 0) {
		b_FD1A_1 = 1;
		x_E3B8 = v_400D8;
	}
	if (v_400DD > 1) {
		if (cfg_trans_auto)
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF1);
		else
			overrun_fuel_ad_step = f_51A16(overrun_fuel_ad_step, c_70DF2);
	}
	v_406EA = (uint16)overrun_fuel_ad_step << 8;
}


/* opstate_start_seq_update: three-step sequencer in ds2_mem_write_tmr. Step 1 clears the counters v_401E5/v_401E6 and does the same
   bit set-up as tipr_syn_calc's else branch (b_FD34_3, fcut_req_overrun = 0x3F, cyl_fuel_cut_mask, fcut_cyl1_req..fcut_cyl6_req and
   the six ORs), clears ecu_diag_mode_flags bit 1 and goes to step 2. Step 2 counts v_401E5 to 0x50 (then step 3),
   counting v_401E6 while x_E0E4 > 0x1388 and clearing it otherwise. Step 3 sets immo_flash_prog_sig from immo_code_word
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
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
		cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
		cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
		fcut_cyl1_req = 1;
		fcut_cyl2_req = 1;
		fcut_cyl3_req = 1;
		fcut_cyl4_req = 1;
		fcut_cyl5_req = 1;
		fcut_cyl6_req = 1;
#if SW_VERSION == 430037
		fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req);
		fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req);
		fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req);
		fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req);
		fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req);
		fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req);
#else
		fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
		fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
#endif
		ecu_diag_mode_flags &= 0xFD;
		ds2_mem_write_tmr = 2;
		break;
	case 2:
		if (v_401E5 > 0x50) {
			ds2_mem_write_tmr = 3;
		} else {
			v_401E5++;
			if (x_E0E4 > 0x1388)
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
	v_41172 = tab_curve_u16(TB_f3BD0C);
}

/* opstate_alt_load_corr (037 0x3DF38): v_40FE6 = mul_ss16_q15_sat(the n_32 / 0xFFFF map value, 0x7FFF - amb_press_norm (signed,
   saturated)); maf_add_cor = maf_hi8 + the signed high byte of v_40FE6 (saturated). */
extern uint16 tab_dmap_bw_u16(uint16 t, uint8 x, uint16 y);
extern uint16 mul_ss16_q15_sat(uint16 a, uint16 b);
extern uint16 v_40FE6;
extern uint8 v_40FE7;   /* the high byte of v_40FE6 */
void opstate_alt_load_corr(void) /* 430069: 0x3BD32; name inferred */
{
	v_40FE6 = mul_ss16_q15_sat(tab_dmap_bw_u16(VSEL(0x4CC8, 0x4A64), n_32, 0xFFFF), sub_u16_s16_sat(0x7FFF, amb_press_norm));
	maf_add_cor = add_u8_s16_sat(x_E33B, (sint8)v_40FE7);
}

/* opstate_fan_or_aux_req (037 f37_29D62): request flag b_FDCE_6, copied to b_FDCC_6 unless b_FD8C_7. Cleared while x_E29E is
   below c_70C93. Otherwise a threshold v_40185 is read from a curve over v_4007F, the curve picked by v_401AE
   (cfg_trans_auto set) or v_401AC; below the v_4047F limit the flag is the calibration switch (picked by b_FD38_7),
   above it the flag is cleared while x_E34D <= v_40185 and set once x_E34D is below v_40185 - c_70C49. */
extern uint8 v_4047F, v_40185, v_401AC, v_401AE, x_E34D, c_70C93, c_70DE3, c_70DE4, c_70C4E, c_70C54, c_70C55,
	c_70C49;
extern uint16 x_E29E;
extern bit b_FD38_7;
extern uint8 sub_u8_sat(uint16 a, uint16 b);
#define F297_SET(v) { b_FDCE_6 = v; if (!b_FD8C_7) b_FDCC_6 = v; }
#pragma c166cc swtab 6C662
void opstate_fan_or_aux_req(void) /* 430069: 0x297F6; name inferred */
{
	if (c_70C93 > x_E29E) {
		F297_SET(0)
	} else {
		tab_axis_x_u8(TB_f297F6_1, v_4007F);
		if (cfg_trans_auto) {
			switch (v_401AE) {
			case 2: v_40185 = tab_curve_u8(TB_f297F6_2); break;
			case 3: v_40185 = tab_curve_u8(TB_f297F6_3); break;
			case 4: v_40185 = tab_curve_u8(TB_f297F6_4); break;
			case 5:
			case 6: v_40185 = tab_curve_u8(TB_f297F6_5); break;
			default: v_40185 = tab_curve_u8(TB_f297F6_6); break;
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
			} else if (x_E34D > v_40185) {
				F297_SET(0)
			} else if (sub_u8_sat(v_40185, c_70C49) > x_E34D) {
				F297_SET(1)
			}
		} else {
			switch (v_401AC) {
			case 2: v_40185 = tab_curve_u8(TB_f297F6_7); break;
			case 3: v_40185 = tab_curve_u8(TB_f297F6_8); break;
			case 4: v_40185 = tab_curve_u8(TB_f297F6_9); break;
			case 5: v_40185 = tab_curve_u8(TB_f297F6_10); break;
			default: v_40185 = tab_curve_u8(TB_f297F6_11); break;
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
			} else if (x_E34D > v_40185) {
				F297_SET(0)
			} else if (sub_u8_sat(v_40185, c_70C49) > x_E34D) {
				F297_SET(1)
			}
		}
	}
}
#pragma c166cc swtab off


/* opstate_rpm_window_fsm (037 f37_2F610): engine-speed window state b_FD9A_15 with the step counters opstate_rpm_win_st / v_403EC. With
   b_FD40_8 the step time v_403F3 is read from a curve over v_4007F and the limit v_403EA is v_4007F, or x_E319
   when that is lower or eng_n_max_lim is above v_4007F. Inside the window (b_FD9A_15) the counters run down (b_FDAC_7
   / b_FDAC_8 phases) and leave the window, or count up to 13 below v_403F0; outside it, v_4007F at v_403F0 or
   v_403EA enters it. While in the window above c_707A8 the scaled speed xl_E378 updates the maximum v_40F58
   (with eng_run_time_ee in v_40F5A) and b_FD40_7 counts v_403F6 once. Twin: the same link-order slot (after
   n_max_limit, before the ee record pair) and the same caller (sched_task_slow_diag / f37_2FDBA). */
extern uint8 x_E319, v_403EA, v_403EC, v_403F3;
extern uint16 v_40F58, v_40F5A;
extern volatile uint16 x_vol_u16_E37A;   /* the high word of xl_E378: the test reads it back from memory */
extern uint32 xl_E378;
extern const uint16 c_707A8;
extern bit b_FDAC_7, b_FDAC_8, b_FDAC_9, b_FD40_7;
extern void f_5844A(void);
void opstate_rpm_window_fsm(void) /* 430069: 0x3A296; name inferred */
{
	if (b_FD40_8) {
		tab_axis_x_u8_idx(TB_f3A296_1, v_4007F);
		v_403F3 = tab_curve_u8_idx(TB_f3A296_2);
		if (v_4007F >= x_E319 || eng_n_max_lim > v_4007F)
			v_403EA = x_E319;
		else
			v_403EA = v_4007F;
	}
	if (b_FD9A_15) {
		if (v_4007F < v_403F1) {
			opstate_rpm_win_st = 0;
			b_FDAC_8 = 0;
			b_FDAC_7 = 0;
			b_FD9A_15 = 0;
			b_FDAC_9 = 0;
		} else if (sub_u8_sat(v_403EA, v_403EF) > v_4007F || (v_4007F < v_403EA && b_FDAC_7)) {
			if (b_FDAC_7) {
				v_403EC--;
				if (v_403EC == 0) {
					opstate_rpm_win_st--;
					if (opstate_rpm_win_st == 0) {
						b_FDAC_7 = 0;
						b_FD9A_15 = 0;
						if (sub_u8_sat(v_403EA, v_403F5) > v_4007F)
							b_FDAC_9 = 0;
					} else
						v_403EC = v_403F3;
				}
			} else {
				opstate_rpm_win_st--;
				if (opstate_rpm_win_st == 0) {
				b_FDAC_8 = 0;
				b_FD9A_15 = 0;
				if (sub_u8_sat(v_403EA, v_403F5) > v_4007F)
					b_FDAC_9 = 0;
				} else {
				v_403EC = v_403F3;
				b_FDAC_7 = 1;
				b_FDAC_8 = 0;
				}
			}
		} else if (v_4007F < v_403F0) {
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
	} else if (v_4007F >= v_403F0) {
		opstate_rpm_win_st = 1;
		v_403EC = 1;
		b_FDAC_8 = 1;
		b_FD9A_15 = 1;
		b_FDAC_9 = 1;
		b_FD4C_13 = 0;
	} else if (v_4007F >= v_403EA) {
		opstate_rpm_win_st = 1;
		v_403EC = v_403F3;
		b_FD9A_15 = 1;
		b_FDAC_9 = 1;
		b_FD4C_13 = 0;
	} else if (b_FDAC_9 && sub_u8_sat(v_403EA, v_403F5) > v_4007F)
		b_FDAC_9 = 0;
	f_5844A();
	if (b_FD9A_15) {
		if (n_engine > c_707A8) {
			xl_E378 = (uint32)(uint16)(n_engine << 3) * 0xCCCC;
			if (x_vol_u16_E37A > v_40F58) {
				v_40F58 = lsh_diag_res_tmp;
				v_40F5A = eng_run_time_ee;
			}
			if (!b_FD40_7 && v_403F6 < 0xFF) {
				b_FD40_7 = 1;
				v_403F6++;
			}
		}
	} else
		b_FD40_7 = 0;
}
