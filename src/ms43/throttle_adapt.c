/* throttle_adapt.c - throttle and pedal: TPS/PVS processing, adaptation, plausibility (continued).
   Its own translation unit because it calls flagrec_load through a different prototype than throttle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

extern const uint8 c_vb_min_tps_ad, c_n_max_tps_ad, c_vs_max_tps_ad, c_tco_min_tps_ad, c_tco_max_tps_ad, c_tia_min_tps_ad, c_v_tps_ad_bol_ini_1, c_v_tps_ad_bol_ini_2, c_v_tps_sp_lih_1, c_v_tps_sp_lih_2,
    c_t_max_tps_ad, c_t_max_tps_lih_chk;

extern const uint16 c_tps_slop;
extern bit b_FD7E_13;
extern uint16 x_E172, x_E174, x_E176, x_E178, v_406A0, v_406A2;
extern uint8 tia;

extern void fmon_report(uint8 *p, uint16 k), flagrec_load(uint8 *p);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

/* tps_ad_cond: entry/initialisation of the two-sensor plausibility state machine (same structure as tps_ad_main in throttle.c) */
void tps_ad_cond(void) /* 430069: 0x19896; name inferred */
{
    if (!b_FD14_6 || (flag_igk_on && vb > c_vb_min_tps_ad && n_32 < c_n_max_tps_ad && vs <= c_vs_max_tps_ad &&
                      tco >= c_tco_min_tps_ad && tco <= c_tco_max_tps_ad && tia >= c_tia_min_tps_ad && !flt_tps_plaus &&
                      !b_FD16_0 && !b_FD08_2 && !b_FD7E_13 && (tps_ad_bol_req || !b_FD14_13))) {
        fcut_req_tps_adapt = 0x3F;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock | 0x3F;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock | 0x3F;
#endif
        if (!b_FD70_8)
            ecu_diag_mode_flags |= 0x20;
        b_FD14_2 = 1;
        v_406A0 = c_v_tps_ad_bol_ini_1 << 2;
        v_406A2 = c_v_tps_ad_bol_ini_2 << 2;
        if (tps_ad_bol_req) {
            tps_ad_state = 1;
            i_FB50 = 1;
            tps_ad_reset_tmr = c_t_max_tps_ad;
            b_FD14_3 = 0;
            b_FD14_4 = 0;
            b_FD16_1 = 0;
            b_FD14_15 = 0;
            tps_dif_diag_reset();
            x_E176 = c_v_tps_ad_bol_ini_1 << 2;
            x_E178 = c_v_tps_ad_bol_ini_2 << 2;
            x_E172 = c_v_tps_sp_lih_1 << 2;
            x_E174 = c_v_tps_sp_lih_2 << 2;
        } else {
            b_FD14_1 = 1;
            tps_ad_state = 10;
            tps_ad_reset_tmr = c_t_max_tps_lih_chk;
        }
        tps_ad_lih_tmr = 0;
        i_FB4E = 0;
        flagrec_load(FMON_REC(FLT_114));
        b_FDC0_2 = fmon_fault_active;
        flagrec_load(FMON_REC(FLT_109));
        b_FDBE_13 = fmon_fault_active;
        flagrec_load(FMON_REC(FLT_110));
        b_FDBE_14 = fmon_fault_active;
        tps_sp_cmd = tps_ad_sp_target = x_E152 = x_E154 = tps_filt_raw =
            mul_u16_shr12_sat(add_u16_sat(sub_u16_sat(x_E172, v_406A0), sub_u16_sat(v_406A2, x_E174)), c_tps_slop);
    } else {
        if (tps_ad_bol_req) {
            fmon_fault_type = 1;
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_114), VSEL(0x5A5A, 0x5632));
                b_FDC0_2 = fmon_fault_active;
                if (!(FMON(FLT_114).st & FMON_ST_TESTED))
                    goto set7;
            } else {
                fmon_fault_type = 0;
                goto set7;
            }
            FLT_CLR(v_410E0, FLT_114);
        }
    set7:
        tps_ad_state = 7;
    }
    b_FD14_5 = 1;
    b_FD14_6 = 1;
    b_FD14_7 = 0;
    tps_ad_bol_cnt = 0;
}

extern void flagrec_load(uint16 a);   /* result in bit FDA0.6 */
void tps_flagrec_update(void) /* 430069: 0x1A884; name inferred */
{
    flagrec_load(VSEL(0x9696, 0x955C));
    b_FDBE_5 = fmon_fault_active;
    flagrec_load(VSEL(0x96A2, 0x9568));
    b_FDBE_6 = fmon_fault_active;
    flagrec_load(VSEL(0x96AE, 0x9574));
    b_FDBE_7 = fmon_fault_active;
    flagrec_load(VSEL(0x96BA, 0x9580));
    b_FDBE_8 = fmon_fault_active;
    thr_fd14_flags_init();
}

/* thr_adapt_airflow_step (430037 f37_1A5EE; same place after tps_flagrec_update in both link orders, called from lam_postcat_trim_update /
 * f37_3E7BE): the two adapted throttle gains x_E194/x_E198 (with step sizes x_E192/x_E196) are set from the
 * learning maps when the learning window is open and decay otherwise, then the plausibility sums v_406A4..v_406AA and
 * the deviation flags b_FD16_10/11 (430069 also b_FD16_12) and their OR b_FD16_8. 430069 counts the hold time x_E19A
 * down at the start and blocks on v_40896; 430037 counts it down in the decay branch and keeps its state in b_FD18_1. */
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern void tab_axis_y_u8(uint32 p, uint16 v), tab_axis_x_u16(uint32 p, uint16 v);
extern uint16 tab_map_u16(uint32 p);
extern uint8 tab_curve_u8(uint32 p);
extern uint16 x_E190, x_E192, x_E194, x_E196, x_E198, x_E19A, x_E19C, x_E19E, x_E1A0, x_E0E4, x_E0FE;
extern uint16 x_E02E, x_E030, x_E036, x_E03A, x_E03E, x_E042, x_E0BC, x_E14C, x_E15E, x_E34A;
extern uint16 v_406A4, v_406A6, v_406A8, v_40902;
extern sint16 v_40896;
extern uint8 v_4047F, v_4042F, v_4007F;
extern const uint16 c_707E6, c_7086A, c_708C4, c_708EC, c_70916, c_7097E, c_70980, c_70982, c_709BE, c_709C0, c_709C2;
extern const uint16 c_709C4, c_709C6, c_709C8;
extern const sint16 c_70E52, c_70E72;
extern const uint8 c_70DCB, c_70DCD;
extern const sint8 c_70E2E;
extern bit b_FD16_8, b_FD16_9, b_FD16_10, b_FD16_11, b_FD16_12, b_FD16_13, b_FD1E_11, b_FD20_6, b_FD2E_1;
extern bit b_FD0A_2;
#define TB_f1AF9A_1 VSEL(0x001D05C6, 0x001D0565)   /* axis over v_4007F */
#define TB_f1AF9A_2 VSEL(0x001D1810, 0x001D15C4)   /* axis over x_E34A */
#define TB_f1AF9A_3 VSEL(0x001F24DC, 0x001F1790)   /* map, added to x_E194 */
#define TB_f1AF9A_4 VSEL(0x001D114E, 0x001D104A)   /* axis over x_E34A */
#define TB_f1AF9A_5 VSEL(0x001E263C, 0x001E22E2)   /* map, added to x_E198 */
#define TB_f1AF9A_6 VSEL(0x001D0F10, 0x001D0E42)   /* axis over x_E15E */
#define TB_f1AF9A_7 VSEL(0x001D2C6B, 0x001D2B18)   /* curve, the divisor */
#if SW_VERSION == 430037
#define F1AF9A_REP 1
#else
#define F1AF9A_REP flag_igk_on
#endif
/* Update throttle airflow adaptation and offset terms. */
void thr_adapt_airflow_step(void) /* 430069: 0x1AF9A */
{
    uint16 t;

#if SW_VERSION != 430037
    if (x_E19A >= 1)
        x_E19A = x_E19A - 1;
    else
        x_E19A = 0;
    if (v_40896 > c_70E52)
        b_FD16_13 = 0;
    else
#endif
    if (flag_clutch_pressed && v_4047F <= c_70DCD && eng_rpm_accel <= c_70E2E && x_E0FE <= c_707E6 && (sint16)idle_rpm_err >= c_70E72 && F1AF9A_REP) {
        x_E194 = mulfrac_u16(tab_dmap_wb_u16(VSEL(0x4450, 0x42E4), idle_rpm_err + 0x8000, (uint8)(eng_rpm_accel + 0x80)),
                             tab_dcurve_b_u8(VSEL(0x4448, 0x42DC), v_4042F) << 8);
        x_E192 = x_E194 / c_7086A;
        if (x_E192 == 0)
            x_E192 = 1;
        x_E198 = mulfrac_u16(tab_dmap_wb_u16(VSEL(0x445C, 0x42F0), idle_rpm_err + 0x8000, (uint8)(eng_rpm_accel + 0x80)),
                             tab_dcurve_b_u8(VSEL(0x4448, 0x42DC), v_4042F) << 8);
        x_E196 = x_E198 / c_7086A;
        if (x_E196 == 0)
            x_E196 = 1;
#if SW_VERSION == 430037
        b_FD16_13 = 1;
#else
        b_FD16_13 = 0;
#endif
        x_E19A = c_70916;
    } else {
        if (x_E194)
            x_E194 = sub_u16_sat(x_E194, x_E192);
        if (x_E198)
            x_E198 = sub_u16_sat(x_E198, x_E196);
#if SW_VERSION == 430037
        if (x_E19A > 0)
            x_E19A = x_E19A - 1;
        else {
            if (b_FD16_13 && opst_idle) {
                if (v_4047F >= c_70DCB)
                    x_E3A0 = c_708C4;
                else
                    x_E3A0 = c_708EC;
                v_40902 = x_E0E4;
            }
            b_FD16_13 = 0;
        }
#else
        if (x_E19A <= 0) {
            if (!b_FD16_13 && opst_idle) {
                if (v_4047F >= c_70DCB)
                    x_E3A0 = c_708C4;
                else
                    x_E3A0 = c_708EC;
                v_40902 = x_E0E4;
            }
            if (flag_igk_on)
                b_FD16_13 = 1;
        }
#endif
    }
    tab_axis_y_u8(TB_f1AF9A_1, v_4007F);
    tab_axis_x_u16(TB_f1AF9A_2, x_E34A);
    v_406A4 = add_u16_sat(tab_map_u16(TB_f1AF9A_3), x_E194);
    if (v_406A4 > x_E190)
        b_FD16_9 = 0;
    else
        b_FD16_9 = 1;
    tab_axis_x_u16(TB_f1AF9A_4, x_E34A);
    tab_axis_y_u8(TB_f1AF9A_1, v_4007F);
    v_406AA = add_u16_s16_sat(add_u16_sat(tab_map_u16(TB_f1AF9A_5), x_E198), (sint8)v_400E7 << 8);
    tab_axis_x_u16(TB_f1AF9A_6, x_E15E);
    t = div_frac_u16_sat(v_406AA >> 8, tab_curve_u8(TB_f1AF9A_7) << 7);
    v_406A6 = add_u16_sat(x_E15E, t);
    v_406A8 = add_u16_sat(v_406A4, t);
    if (b_FD1E_11) {
        if (sub_u16_sat(x_E15E, v_406A4) >= c_7097E || x_E036 + c_709BE <= x_E19C)
            b_FD16_10 = 1;
        else if (sub_u16_sat(x_E03A, x_E03E) < c_709C4)
            b_FD16_10 = 0;
    } else
        b_FD16_10 = 0;
    x_E19C = x_E036;
    if (b_FD0A_2) {
        if (sub_u16_sat(x_E15E, v_406A4) >= c_70982 || x_E042 + c_709C2 <= x_E19E)
            b_FD16_11 = 1;
        else if (sub_u16_sat(x_E03A, x_E03E) < c_709C8)
            b_FD16_11 = 0;
    } else
        b_FD16_11 = 0;
    x_E19E = x_E042;
#if SW_VERSION == 430037
    if (b_FD16_10 || b_FD16_11 || x_E030 < 0xFFFF || x_E02E < 0xFFFF)
#else
    if (b_FD20_6) {
        if (sub_u16_sat(x_E14C, v_406A4) >= c_70980 || x_E0BC + c_709C0 <= x_E1A0)
            b_FD16_12 = 1;
        else if (sub_u16_sat(x_E03A, x_E03E) < c_709C6 && (tq_limit_mode == 5 || !b_FD2E_1))
            b_FD16_12 = 0;
    } else if (tq_limit_mode == 5 || !b_FD2E_1)
        b_FD16_12 = 0;
    x_E1A0 = x_E0BC;
    if (b_FD16_10 || b_FD16_11 || b_FD16_12 || x_E030 < 0xFFFF || x_E02E < 0xFFFF)
#endif
        b_FD16_8 = 1;
    else
        b_FD16_8 = 0;
}

extern void flagrec_load(uint16 a);   /* hand-written helper: result left in bit FDA0.6 */
#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
/* Reload throttle fault records 0x992A and 0x9936 and reset adaptation flags. */
void thr_flt992a_9936_reload(void) /* 430069: 0x3F6B6 */
{
    flagrec_load(0x992A);
    b_FDC4_12 = fmon_fault_active;
    flagrec_load(0x9936);
    b_FDC4_13 = fmon_fault_active;
    b_FD6A_6 = 0;
    b_FD6A_10 = 0;
    b_FD6A_9 = 0;
    b_FD6A_8 = 0;
    b_FD6A_7 = 0;
    v_41B6E = 0;
    v_404BF = 0;
    v_404BE = 0;
    v_404BD = 0;
    b_FD6A_11 = 0;
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
/* thr_flt9936_reload: the second half of thr_flt992a_9936_reload (the FLT 0x9936 record load and the resets) on its own */
void thr_flt9936_reload(void) /* 430069: 0x3F6EC */
{
    flagrec_load(0x9936);
    b_FDC4_13 = fmon_fault_active;
    b_FD6A_6 = 0;
    b_FD6A_10 = 0;
    b_FD6A_9 = 0;
    b_FD6A_8 = 0;
    b_FD6A_7 = 0;
    v_41B6E = 0;
    v_404BF = 0;
    v_404BE = 0;
    v_404BD = 0;
    b_FD6A_11 = 0;
}
#endif
