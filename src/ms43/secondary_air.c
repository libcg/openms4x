/* secondary_air.c - secondary air injection: valve and pump control, diagnosis */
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
#include "globals.h"
#include "protos.h"
#include "sess.h"

extern const uint16 c_6CEC2[];
extern const uint16 c_maf_kgh_max_sa; /* 430069: 0x70760 */
extern const uint16 c_t_diag_sa;      /* 430069: 0x7086C */
extern const uint16 c_t_dly_diag_sa;  /* 430069: 0x70878 */
extern const uint16 c_t_dly_sa;       /* 430069: 0x70896 */
extern const uint8 c_6D8CE[];
extern const uint8 c_conf_lam_sav_diag; /* 430069: 0x70B20 */
extern const uint8 c_sum_rest_max_sa; /* 430069: 0x70C6B */
extern const uint8 c_t_n_diag_sa;     /* 430069: 0x70CB1 */
extern const uint8 c_tco_dif_min_sa;  /* 430069: 0x70CDE */
extern uint16 x_u16_E110, x_E11A;
extern uint8 * x_E35E;

extern void fmon_report(uint8 *a, const uint8 *b);
extern uint16 tab_curve_near_u16(const uint16 *tbl, uint8 x);
extern uint8 sub_u8_sat(uint8 a, uint8 b);

typedef struct {
    const uint16 *p0;
    const uint16 *p2;
    const uint8  *p4;
    const uint16 *p6;
    const uint16 *p8;
    const uint16 *pA;
    const uint16 *pC;
} SaTabEntry;

extern const SaTabEntry c_6C172[];
extern const uint8 c_6DC6A[], c_6DC80[], c_6DC96[], c_6DCAC[], c_6DCC2[], c_6DCD8[];
extern const uint16 c_saf_diag_max; /* 430069: 0x70822 */
extern const uint16 c_saf_diag_min; /* 430069: 0x70824 */
extern const uint16 c_saf_kgh_dif; /* 430069: 0x7082A */
extern const uint16 c_saf_kgh_dif_sav_diag; /* 430069: 0x7082C */
extern const uint16 c_saf_mes_thd; /* 430069: 0x7082E */
extern const uint16 c_t_dly_diag_safm; /* 430069: 0x7087A */
extern const uint16 c_t_dly_diag_safm_intr; /* 430069: 0x7087C */
extern const uint8 c_maf_max_diag_sa; /* 430069: 0x70BCC */
extern const uint8 c_n_max_diag_sa; /* 430069: 0x70BF7 */
extern uint16 v_u16_40580, v_u16_40582, v_u16_40584, v_u16_40586;
extern void sa_diag_abort_cleanup(void);
extern uint16 saf_diag_quo_max; /* 430069: 0xE120 */
extern uint16 saf_diag_quo_min; /* 430069: 0xE122 */
extern uint16 saf_kgh_dif; /* 430069: 0xE124 */
extern uint32 xl_E130, xl_E134;
extern uint8 x_E33B;
extern bit b_FDC2_11, b_FDC2_12, b_FDC2_14;
extern void sa_signal_minmax_track(void);
extern uint16 abs_s16_to_u16(sint16 x);


/* Secondary-air injection diagnostic flow state machine. */
void sa_diag_flow_fsm(void) /* 430069: 0x13876 */
{
    if (lv_err_amp || flt_sa_pump_stage || flt_sa_valve_stage || flt_crank_sensor || flt_maf_sensor || flt_tps_plaus || b_FD7C_2
        || (!opst_idle && sa_diag_state == 1 && state_sa_diag < 3)) {
        lv_sa_diag_glob_err = 1;
        sa_diag_abort_cleanup();
        return;
    }

    lv_diag_safm_intr_cdn = (maf_high_byte >= c_maf_max_diag_sa || n_32 >= c_n_max_diag_sa);

    if (!lv_diag_safm_intr) {
        if (lv_diag_safm_intr_cdn) {
            lv_diag_safm_intr = 1;
            v_40500 = x_E3F4;
            x_E3F4 = 0;
        }
    } else if (!lv_diag_safm_intr_cdn) {
        if (ctr_dly_safm_diag_intr == 0) {
            lv_diag_safm_intr = 0;
            x_E3F4 = v_40500;
        }
    } else {
        ctr_dly_safm_diag_intr = c_t_dly_diag_safm_intr;
    }

    lv_sap_sav_act = sa_diag_latch_set && sa_diag_flow_done;
    if (lv_diag_safm_intr)
        return;

    switch (state_sa_diag_u16) {
    case 0:
        if (b_FD46_15) {
            sa_diag_abort_cleanup();
            return;
        }
        if (!lv_sap_sav_act)
            return;
        state_sa_diag_u16 = 1;
        x_E3F4 = c_t_dly_diag_safm;
        lv_sa_t_diag_start = 1;
        return;

    case 1:
        if (!lv_sap_sav_act) {
            sa_diag_abort_cleanup();
            return;
        }
        if (lv_sa_t_diag_start)
            return;
        if (*c_6C172[v_40091].p6 > ctr_safm_diag) {
            ctr_safm_diag++;
            sa_signal_minmax_track();
            return;
        }
        saf_kgh_dif = sub_u16_sat(saf_kgh_max_diag, saf_kgh_min_diag);
        saf_kgh_min_diag = 0;
        saf_kgh_max_diag = 0;
        if (saf_kgh_dif == 0) {
            state_sa_diag_err = 1;
            if (b_FDC2_10 && FMON(FLT_138).count < 0xFF)
                FMON(FLT_138).count++;
            fmon_fault_type = 8;
            FLT_REPORT(FLT_138, c_6DC6A, b_FDC2_10)
            FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
            FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
            FLT_CLR2(fault_bits_2, FLT_139, FLT_140);
            sa_diag_phase_tmr = 0;
            x_E3EA = 0;
            sa_diag_b1_active = 0;
            sa_diag_b2_active = 0;
            x_E3F4 = 0;
            state_sa_diag_u16 = 5;
            flag_sa_diag_done = 1;
            if (sa_diag_state != 1)
                return;
            sa_diag_state = 2;
            x_E118 = saf_diag_max;
            x_E116 = saf_diag_min;
            x_E11A = 5;
            sa_diag_flow_abort = 0;
            sa_diag_latch_set = 0;
            sa_diag_flow_done = 0;
            sa_diag_sched_rdy = 0;
            sa_valve_cmd = 0;
            if (!ds2_act_sa_valve_ovr)
                sa_valve_out = 0;
            sa_n_curve();
            return;
        }
        FLT_REPORT(FLT_138, c_6DC6A, b_FDC2_10)
        FLT_CLR(fault_bits_2, FLT_138);
        if (saf_mes < c_saf_mes_thd) {
            if (saf_kgh_dif < c_saf_kgh_dif) {
                state_sa_diag_err = 6;
                if (b_FDC2_11 && FMON(FLT_139).count < 0xFF)
                    FMON(FLT_139).count++;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
                FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
                FLT_CLR(fault_bits_2, FLT_140);
            } else {
                state_sa_diag_err = 2;
                if (b_FDC2_12 && FMON(FLT_140).count < 0xFF)
                    FMON(FLT_140).count++;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
                FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
                FLT_CLR(fault_bits_2, FLT_139);
            }
            state_sa_diag_u16 = 3;
            return;
        }
        FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
        FLT_CLR(fault_bits_2, FLT_139);
        FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
        FLT_CLR(fault_bits_2, FLT_140);
        state_sa_diag_u16 = 2;
        return;

    case 2:
        if (!lv_sap_sav_act) {
            sa_diag_abort_cleanup();
            return;
        }
        tab_axis_x_u8_idx(TB_f13876_1, n_32);
        tab_axis_y_u8_idx(TB_f13876_2, maf_high_byte);
        saf_kgh_diag = sub_u16_s16_sat(saf_mdl, saf_kgh);
        if ((sint16)saf_kgh_diag >= 0) {
            if (++sum_saf_diag_min < *c_6C172[v_40091].p2) {
                xl_E134 += (saf_diag_quo_min = div_frac_u16_sat(saf_kgh_diag >> 4, (uint16)tab_map_u8_idx(id_saf_kgh_diag_min__n__maf) << 8));
                return;
            }
            saf_diag_min = div_u32_u16_sat(xl_E134, sum_saf_diag_min);
            if (saf_diag_min > c_saf_diag_min) {
                if (b_FDC2_13 && FMON(FLT_141).count < 0xFF)
                    FMON(FLT_141).count++;
                state_sa_diag_err = 4;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_141, c_6DCAC, b_FDC2_13)
                if (FMON(FLT_141).st & FMON_ST_MIL)
                    FLT_CLR(fault_bits_2, FLT_142);
            } else {
                FLT_REPORT(FLT_141, c_6DCAC, b_FDC2_13)
                FLT_CLR2(fault_bits_2, FLT_141, FLT_142);
            }
            saf_kgh_diag = 0;
            state_sa_diag_u16 = 3;
            if (sa_diag_state == 1) {
                sa_valve_cmd = 0;
                if (!ds2_act_sa_valve_ovr)
                    sa_valve_out = 0;
                sa_n_curve();
                sa_diag_latch_set = 0;
                sa_diag_flow_done = 0;
                sa_diag_sched_rdy = 0;
            }
            v_u16_40580 = saf_diag_min;
            v_u16_40582 = c_saf_diag_min;
            return;
        }
        if (++sum_saf_diag_max < *c_6C172[v_40091].p0) {
            xl_E130 += (saf_diag_quo_max = div_frac_u16_sat(abs_s16_to_u16((sint16)saf_kgh_diag) >> 4, (uint16)tab_map_u8_idx(id_saf_kgh_diag_max__n__maf) << 8));
            return;
        }
        saf_diag_max = div_u32_u16_sat(xl_E130, sum_saf_diag_max);
        if (saf_diag_max > c_saf_diag_max) {
            if (b_FDC2_14 && FMON(FLT_142).count < 0xFF)
                FMON(FLT_142).count++;
            state_sa_diag_err = 5;
            fmon_fault_type = 8;
            FLT_REPORT(FLT_142, c_6DCC2, b_FDC2_14)
            if (FMON(FLT_142).st & FMON_ST_MIL)
                FLT_CLR(fault_bits_2, FLT_141);
            x_E3F4 = 0;
            state_sa_diag_u16 = 5;
            flag_sa_diag_done = 1;
            if (sa_diag_state == 1) {
                sa_diag_state = 2;
                x_E118 = saf_diag_max;
                x_E116 = saf_diag_min;
                x_E11A = 5;
                sa_diag_flow_abort = 0;
                sa_diag_latch_set = 0;
                sa_diag_flow_done = 0;
                sa_diag_sched_rdy = 0;
                sa_valve_cmd = 0;
                if (!ds2_act_sa_valve_ovr)
                    sa_valve_out = 0;
                sa_n_curve();
            }
        } else {
            FLT_REPORT(FLT_142, c_6DCC2, b_FDC2_14)
            FLT_CLR2(fault_bits_2, FLT_141, FLT_142);
            state_sa_diag_u16 = 3;
            if (sa_diag_state == 1) {
                sa_valve_cmd = 0;
                if (!ds2_act_sa_valve_ovr)
                    sa_valve_out = 0;
                sa_n_curve();
                sa_diag_latch_set = 0;
                sa_diag_flow_done = 0;
                sa_diag_sched_rdy = 0;
            }
        }
        saf_kgh_diag = 0;
        v_u16_40584 = saf_diag_max;
        v_u16_40586 = c_saf_diag_max;
        return;

    case 3:
        if (lv_sa_t_diag_start)
            return;
        if (sa_diag_latch_set)
            return;
        if (sa_diag_flow_done)
            return;
        if (!b_FD12_0) {
            x_E3F4 = *c_6C172[v_40091].p8;
            lv_sa_t_diag_start = 1;
            b_FD12_0 = 1;
            return;
        }
        state_sa_diag_u16 = 4;
        x_E3F4 = *c_6C172[v_40091].pA;
        lv_sa_t_diag_start = 1;
        return;

    case 4:
        if (lv_sa_t_diag_start) {
            if (*c_6C172[v_40091].pC >= maf_kgh)
                return;
            if (*c_6C172[v_40091].p4 > ctr_sav_thd) {
                ctr_sav_thd++;
                sa_signal_minmax_track();
                return;
            }
            x_E3F4 = 0;
            lv_sa_t_diag_start = 0;
            return;
        }
        saf_kgh_dif_sav_diag = sub_u16_sat(saf_kgh_max_diag, saf_kgh_min_diag);
        saf_kgh_min_diag = 0;
        saf_kgh_max_diag = 0;
        if (saf_kgh_dif_sav_diag > c_saf_kgh_dif_sav_diag) {
            sa_n_curve();
            if (b_FDC2_15 && FMON(FLT_143).count < 0xFF)
                FMON(FLT_143).count++;
            state_sa_diag_err = 3;
            fmon_fault_type = 8;
        } else {
            FLT_CLR(fault_bits_2, FLT_143);
        }
        FLT_REPORT(FLT_143, c_6DCD8, b_FDC2_15)
        flag_sa_diag_done = 1;
        x_E3F4 = 0;
        state_sa_diag_u16 = 5;
        if (sa_diag_state == 1) {
            sa_diag_state = 2;
            x_E118 = saf_diag_max;
            x_E116 = saf_diag_min;
            x_E11A = 5;
            sa_diag_flow_abort = 0;
            sa_diag_latch_set = 0;
            sa_diag_flow_done = 0;
            sa_diag_sched_rdy = 0;
            sa_valve_cmd = 0;
            if (!ds2_act_sa_valve_ovr)
                sa_valve_out = 0;
            sa_n_curve();
        }
        break;
    }
}

/* Reset secondary-air diagnostic accumulators and flags. */
void sa_diag_state_reset(void) /* 430069: 0x140B4 */
{
    ctr_safm_diag = 0;
    ctr_sav_thd = 0;
    lv_diag_safm_intr = 0;
    lv_diag_safm_intr_cdn = 0;
    lv_sa_diag_glob_err = 0;
    lv_sa_t_diag_start = 0;
    flag_sa_diag_done = 0;
    b_FD12_0 = 0;
    saf_kgh_diag = 0;
    saf_kgh_dif_sav_diag = 0;
    saf_kgh_max_diag = 0;
    saf_kgh_min_diag = 0;
    state_sa_diag_u16 = 0;
    state_sa_diag_err = 0;
    sum_saf_diag_max = 0;
    sum_saf_diag_min = 0;
    x_E134 = 0;
    x_E136 = 0;
    v_40500 = 0;
    ctr_dly_safm_diag_intr = 0;
    x_E3F4 = 0;
}

/* sa_noop_cb_0..sa_noop_cb_5 (037 f37_13F70..): six empty far-table callbacks */
void sa_noop_cb_0(void) /* 430069: 0x140FE */ { }
void sa_noop_cb_1(void) /* 430069: 0x14100 */ { }
void sa_noop_cb_2(void) /* 430069: 0x14102 */ { }
void sa_noop_cb_3(void) /* 430069: 0x14104 */ { }
void sa_noop_cb_4(void) /* 430069: 0x14106 */ { }
void sa_noop_cb_5(void) /* 430069: 0x14108 */ { }

/* sa_signal_minmax_track (037 f37_13F7C): track peak (saf_kgh_max_diag) and trough (saf_kgh_min_diag) of saf_kgh */
/* Track peak (saf_kgh_max_diag) and trough (saf_kgh_min_diag) of saf_kgh. */
void sa_signal_minmax_track(void) /* 430069: 0x1410A */
{
    if (saf_kgh_max_diag == 0 && saf_kgh_min_diag == 0) {
        saf_kgh_min_diag = saf_kgh_max_diag = saf_kgh;
        return;
    }
    if (saf_kgh > saf_kgh_max_diag) {
        saf_kgh_max_diag = saf_kgh;
        return;
    }
    if (saf_kgh < saf_kgh_min_diag)
        saf_kgh_min_diag = saf_kgh;
}

/* Abort secondary-air diagnostic, clear pending faults, and reset curve. */
void sa_diag_abort_cleanup(void) /* 430069: 0x14144 */
{
    if (state_sa_diag <= 1) {
        FLT_CLR(v_410F6, FLT_138);
        FLT_CLR2(v_410F6, FLT_139, FLT_140);
    }
    if (state_sa_diag <= 2) {
        FLT_CLR(v_410F6, FLT_141);
        FLT_CLR(v_410F6, FLT_142);
    }
    FLT_CLR(v_410F6, FLT_143);
    state_sa_diag = 6;
    x_E3F4 = 0;
    flag_sa_diag_done = 1;
    lv_sap_sav_act = 0;
    saf_kgh_max_diag = 0;
    saf_kgh_min_diag = 0;
    if (sa_diag_state == 1) {
        sa_diag_state = 2;
        x_E118 = saf_diag_max;
        x_E116 = saf_diag_min;
        x_E11A = 6;
        sa_diag_flow_abort = 0;
        sa_diag_latch_set = 0;
        sa_diag_flow_done = 0;
        sa_diag_sched_rdy = 0;
        sa_valve_cmd = 0;
        if (!ds2_act_sa_valve_ovr)
            sa_valve_out = 0;
        sa_n_curve();
    }
}

/* calibration addresses (far) used by the plausibility checks below */
void sa_diag(void) /* 430069: 0x3DEB6 */
{
    uint16 a;
    uint16 b;
    if (sa_diag_ee_ready) {
        if (!cfg_sa_diag_dis) {
            sa_valve_cmd = 0;
            if (!ds2_act_sa_valve_ovr)
                sa_valve_out = 0;
            sa_n_curve();
            if (!flt_tco_plaus) {
                if (sa_diag_state != 1) {
                    tab_axis_x_u8_idx(ldp_tco__t_sav_on, tco_st);
                    t_sav_on = tab_curve_u16_idx(id_t_sav_on__tco_st);
                    tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                    tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                    a = tab_map_u16(ip_t_sav_off__tco_st__km_ctr);
                } else {
                    t_sav_on = 1;
                    a = (c_t_diag_sa + c_t_dly_diag_sa) / 5 + 1;
                }
                v_4114C = sub_u16_sat(a, t_sav_on);
                if (v_4114C != 0) {
                    sa_diag_flow_abort = 1;
                    sa_diag_sched_rdy = 1;
                    if (sa_diag_state != 1) {
                        tab_axis_x_u8_idx(ldp_tco__t_sap_on, tco_st);
                        sa_pump_on_tmr = clamp_u16(tab_curve_u16_idx(id_t_sap_on__tco_st), t_sav_on, 0xFFFF);
                        tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                        tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                        b = tab_map_u16(ip_t_sap_off__tco_st__km_ctr);
                    } else {
                        sa_pump_on_tmr = 1;
                        b = (c_t_diag_sa + c_t_dly_diag_sa) / 5 + 1;
                    }
                    v_4114A = sub_u16_sat(b, sa_pump_on_tmr);
                    if (v_4114A != 0) {
                        if (!sa_diag_active || sa_diag_state == 1) {
                            sa_diag_active = 0;
                            if (sa_diag_state != 1) {
                                tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                                tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                                t_max_diag_sap = tab_map_u16(ip_t_max_diag_sap__tco_st__km_ct);
                                t_max_diag_sav = tab_map_u16(ip_t_max_diag_sav__tco_st__km_ct);
                            }
                            t_sa_dur = 0;
                            t_dly_sa_diag = c_t_dly_diag_sa;
                            b_FDAA_3 = 0;
                            tab_axis_x_u8_idx(ldp_tco__t_wait_diag_sa, tco);
                            t_wait_diag_sa = tab_curve_u16_idx(id_t_wait_diag_sa__tco);
                            if (b < a) {
                                flag_sa_diag_done = 1;
                                lv_sav_diag_cnl = 1;
                            } else {
                                flag_sa_diag_done = 0;
                                lv_sav_diag_cnl = 0;
                            }
                        }
                    } else
                        sa_pump_on_tmr = 0;
                } else {
                    t_sav_on = 0;
                    sa_diag_active = 1;
                    flag_sa_timer_running = 0;
                    flag_sa_diag_done = 1;
                    lv_sav_diag_cnl = 1;
                }
            } else {
                FLT_CLR_094_096(v_410F6);
                sa_diag_active = 1;
                flag_sa_timer_running = 0;
                flag_sa_diag_done = 1;
                lv_sav_diag_cnl = 1;
                if (sa_diag_state == 1)
                    sa_diag_state = 2;
            }
            if (!flag_sa_diag_done || !c_conf_sav_diag || sa_diag_state == 1) {
                lam_diag_sav_max = 0;
                if (!c_conf_sav_diag && sa_diag_state != 1) {
                    flag_sa_diag_done = 1;
                    FLT_REPORT(FLT_096, c_6D8CE, flt_sa_flow_diag)
                    FLT_CLR(fault_bits_1, FLT_096);
                    FLT_CLR(v_410F6, FLT_096);
                    FLT_CLR(fault_bits_2, FLT_096);
                    FLT_CLR(v_41122, FLT_096);
                } else if (!c_conf_lam_sav_diag || eol_test_mode == 1)
                    x_E35E = v_u8_arr_40C6A;
                else
                    x_E35E = v_u8_arr_40DD8;
            }
        } else {
            sa_valve_cmd = 0;
            if (!ds2_act_sa_valve_ovr)
                sa_valve_out = 0;
            sa_n_curve();
            b_FD46_15 = 1;
            if (!flt_tco_plaus && !flt_sa_valve_stage && v_40421 <= c_t_n_diag_sa && maf_kgh <= c_maf_kgh_max_sa && !flag_vb_low_supply) {
                if (sa_diag_state != 1) {
                    v_40091 = 0;
                    if (ctr_rest_sa < c_sum_rest_max_sa) {
                        tab_axis_x_u8_idx(ldp_tco__t_sav_on, tco_st);
                        t_sav_on = tab_curve_u16_idx(id_t_sav_on__tco_st);
                        tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                        tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                        a = tab_map_u16(ip_t_sav_off__tco_st__km_ctr);
                        v_4114C = sub_u16_sat(a, t_sav_on);
                        if (v_4114C != 0) {
                            sa_diag_flow_abort = 1;
                            sa_diag_sched_rdy = 1;
                            tab_axis_x_u8_idx(ldp_tco__t_sap_on, tco_st);
                            sa_pump_on_tmr = clamp_u16(tab_curve_u16_idx(id_t_sap_on__tco_st), t_sav_on, 0xFFFF);
                            tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                            tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                            b = tab_map_u16(ip_t_sap_off__tco_st__km_ctr);
                            v_4114A = sub_u16_sat(b, sa_pump_on_tmr);
                            if (v_4114A != 0)
                                b_FD46_15 = 0;
                            else
                                sa_pump_on_tmr = 0;
                        } else
                            t_sav_on = 0;
                    }
                } else {
                    v_40091 = 1;
                    sa_diag_flow_done = 1;
                    sa_diag_latch_set = 1;
                    sa_diag_flow_abort = 1;
                    sa_diag_sched_rdy = 1;
                    sa_pump_delay_arm();
                    b_FD46_15 = 0;
                }
            }
        }
    } else {
#if SW_GEN < 430055   /* 430037: plausibility also run when b_FD1C_8 alone */
        if (b_FD1C_8) {
            sa_valve_cmd = 0;
            if (!ds2_act_sa_valve_ovr)
                sa_valve_out = 0;
            sa_n_curve();
            if (!flt_tco_plaus) {
                tab_axis_x_u8_idx(ldp_tco__t_sav_on, tco_st);
                t_sav_on = tab_curve_u16_idx(id_t_sav_on__tco_st);
                tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                a = tab_map_u16(ip_t_sav_off__tco_st__km_ctr);
                v_4114C = sub_u16_sat(a, t_sav_on);
                if (v_4114C != 0) {
                    sa_diag_flow_abort = 1;
                    sa_diag_sched_rdy = 1;
                    tab_axis_x_u8_idx(ldp_tco__t_sap_on, tco_st);
                    sa_pump_on_tmr = clamp_u16(tab_curve_u16_idx(id_t_sap_on__tco_st), t_sav_on, 0xFFFF);
                    tab_axis_x_u8(ldpm_tco_st_7, tco_st);
                    tab_axis_y_u16(ldpm_km_ctr_1, km_ctr);
                    b = tab_map_u16(ip_t_sap_off__tco_st__km_ctr);
                    v_4114A = sub_u16_sat(b, sa_pump_on_tmr);
                    /* goto form: keeps the 430037 block order */
                    if (v_4114A != 0)
                        goto y;
                    goto z;
                } else
                    t_sav_on = 0;
                goto y;
z:              sa_pump_on_tmr = 0;
y:              ;
            }
            sa_diag_active = 1;
            flag_sa_diag_done = 1;
            lv_sav_diag_cnl = 1;
        } else
#endif
        {
            sa_diag_active = 1;
            flag_sa_diag_done = 1;
            lv_sav_diag_cnl = 1;
        }
    }
}

void sa_diag_timers(void) /* 430069: 0x3EB94; name inferred */
{
    t_sav_on = 0;
    sa_pump_on_tmr = 0;
    x_E3EA = 0;
    sa_diag_phase_tmr = 0;
    x_E3EE = 0;
    sa_diag_latch_set = 0;
    sa_diag_flow_done = 0;
    sa_diag_flow_abort = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
    sa_diag_sched_rdy = 0;
    sa_valve_cmd = 0;
    if (!ds2_act_sa_valve_ovr)
        sa_valve_out = 0;
    sa_n_curve();
    if (!cfg_sa_diag_dis) {
        if (!flag_igk_on || sa_diag_state == 1 || (!sa_diag_active && (!flag_sa_diag_done || c_conf_sav_diag == 0))) {
        b_FDAA_7 = 0;
        lv_sa_diag_cdn = 0;
        b_FDAA_3 = 0;
        lv_t_diag_sa = 0;
        b_FDAA_14 = 0;
        b_FDAA_13 = 0;
        sa_diag_active = 0;
        flag_sa_diag_done = 0;
        lv_sav_diag_cnl = 0;
        flag_sa_timer_running = 0;
        t_diag_sa = 0;
        t_wait_diag_sa = 0;
        sum_afl_vls_sa_diag_1 = 0;
        sum_afl_vls_sa_diag_2 = 0;
        BANK_B(0).m_40D2D = 0;
        BANK_B(1).m_40D2D = 0;
        BANK_B(0).m_40CA6 &= 0xFFFC;
        BANK_B(1).m_40CA6 &= 0xFFFC;
        sum_p_diag_sav = 0;
        lam_diag_sav_max = 0;
            t_max_diag_sav = 0;
            t_max_diag_sap = 0;
        }
    } else
        sa_diag_state_reset();
}

/* Arm secondary-air pump delay timer x_E3AC from engine speed curve. */
void sa_pump_delay_arm(void) /* 430069: 0x3EC2E */
{
    if (!sa_pump_relay_cmd && x_E3AC == 0) {
        b_FD46_13 = 1;
        x_E3AC = tab_curve_near_u16(c_6CEC2, n_32);
    }
}

void sa_tco_dif_check(void) /* 430069: 0x3EF56; name inferred */
{
    if (sub_u8_sat(tco_start_ee_snap, tco) < c_tco_dif_min_sa) {
        if (ctr_rest_sa != 0xFF)
            ctr_rest_sa++;
    } else
        ctr_rest_sa = 0;
}

/* sa_valve_pump_ctrl_step (037 0x46F14): secondary air valve sequencing. A running pulse (sa_diag_flow_done) ends: sa_pump_on_tmr = 0, and
 * after a requested valve test (lv_t_diag_sa/11) the timer and on-time words are reset, else t_ast is latched into
 * t_sa_dur once (flag_sa_timer_running). A request (sa_diag_flow_abort) starts a pulse of v_4114A with sa_pump_delay_arm and the on-times
 * c_t_sawup_on_is / c_t_sawup_on when released. Otherwise sa_n_curve, and the test request flag_sa_diag_done/15 while sum_p_diag_sav is below
 * c_sum_p_sa_diag. With cfg_sa_diag_dis the same without the test handling. */
extern const uint16 c_t_sawup_on; /* 430069: 0x708FC */
extern const uint16 c_t_sawup_on_is; /* 430069: 0x708FE */
extern const uint8 c_sum_p_sa_diag; /* 430069: 0x70C67 */
void sa_valve_on_timer(void);
/* Secondary-air valve and pump control step. */
void sa_valve_pump_ctrl_step(void) /* 430069: 0x3EC70 */
{
    if (!cfg_sa_diag_dis) {
        if (sa_diag_flow_done) {
            if (flag_sa_diag_done && (c_conf_sav_diag || sa_diag_state == 1))
                sa_n_curve();
            sa_pump_on_tmr = 0;
            sa_diag_flow_done = 0;
            if (lv_t_diag_sa || sa_diag_active) {
                sa_valve_on_timer();
                sa_diag_phase_tmr = 0;
                x_E3EA = 0;
                sa_diag_b1_active = 0;
                sa_diag_b2_active = 0;
            } else if (!flag_sa_timer_running) {
                flag_sa_timer_running = 1;
                t_sa_dur = t_ast;
            }
        } else if (sa_diag_flow_abort) {
            sa_diag_flow_done = 1;
            sa_pump_on_tmr = v_4114A;
            sa_pump_delay_arm();
            if (!flt_sa_pump_stage && !flt_sa_valve_stage && sa_diag_ee_ready) {
                sa_diag_phase_tmr = c_t_sawup_on_is;
                x_E3EA = c_t_sawup_on;
            }
        } else {
            sa_n_curve();
            if (!b_FDAA_14 && sum_p_diag_sav < c_sum_p_sa_diag) {
                flag_sa_diag_done = 1;
                lv_sav_diag_cnl = 1;
            }
        }
    } else {
        if (sa_diag_flow_done) {
            sa_n_curve();
            sa_diag_flow_done = 0;
            sa_diag_phase_tmr = 0;
            x_E3EA = 0;
            sa_diag_b1_active = 0;
            sa_diag_b2_active = 0;
        } else if (sa_diag_flow_abort) {
            sa_diag_flow_done = 1;
            sa_pump_on_tmr = v_4114A;
            sa_pump_delay_arm();
            if (!flt_sa_pump_stage && !flt_sa_valve_stage && sa_diag_ee_ready) {
                sa_diag_phase_tmr = c_t_sawup_on_is;
                x_E3EA = c_t_sawup_on;
            }
        } else
            sa_n_curve();
    }
}

void sa_valve_on_timer(void) /* 430069: 0x3EF8C; name inferred */
{
    sa_diag_sched_rdy = 0;
    t_sav_on = 0;
    sa_diag_latch_set = 0;
    sa_valve_cmd = 0;
    if (!ds2_act_sa_valve_ovr)
        sa_valve_out = 0;
    sa_pump_on_tmr = 0;
    sa_diag_flow_done = 0;
    if (flag_sa_diag_done)
        sa_n_curve();
    sa_diag_phase_tmr = 0;
    x_E3EA = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
    if (!lv_t_diag_sa)
        sa_diag_active = 1;
    if (tco <= lam_tco_min) {
        flag_sa_diag_done = 1;
        lv_sav_diag_cnl = 1;
    }
    x_E3EE = c_t_dly_sa;
}

/* Clear post-run secondary-air timers and refresh n-curve. */
void sa_post_run_clear(void) /* 430069: 0x3EFD4 */
{
    if (b_FDAA_13 && !sa_diag_flow_done) {
        sa_pump_on_tmr = 0;
        x_E3EE = 0;
        sa_n_curve();
        b_FDAA_13 = 0;
    }
}

/* sa_o2_response_diag (430069: 0x3E464, 430037: 0x46708): per-bank secondary-air diagnosis
 * monitor (called from the seg 6 task table). */
#define FDEF_SA(n) (c_6D08E + 22 * (n))
extern const uint8 c_6D08E[];
extern const uint16 c_lam_dif_sav_min_diag; /* 430069: 0x706F4 */
extern const uint16 c_lam_thd_sav_diag; /* 430069: 0x7071C */
extern const uint16 c_sum_afl_vls_min; /* 430069: 0x70830 */
extern const uint16 c_ti_add_wf_max_sa_diag; /* 430069: 0x7095C */
extern const uint16 c_ti_add_wf_min_sa_diag; /* 430069: 0x70E84 */
extern const uint8 c_sum_p_sa_diag_1; /* 430069: 0x70C68 */
extern const uint8 c_vls_afl_ready_sa_diag; /* 430069: 0x70D98 */
extern const uint8 c_vls_afr_ready_sa_diag; /* 430069: 0x70D9C */
extern const uint8 c_6CECA[];
extern uint8 sa_diag_cnd; /* 430069: 0x40423 */
extern uint8 sav_diag_cnd; /* 430069: 0x40424 */
extern uint8 v_4041E, v_4041F;
extern uint16 v_u16_4051C, v_4051E, v_u16_40544, v_40546;
extern uint16 x_E3F0, x_E3F2;
extern uint16 i_FDAE;
extern struct bank_b *x_E35C;


extern uint8 tab_dcurve_b_u8(const uint8 *tab, uint16 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);


/* Secondary-air O2-sensor response diagnostic monitor. */
void sa_o2_response_diag(void) /* 430069: 0x3E464 */
{
    struct bank_b *p;
    uint16 tmp;

    p = x_E35C;
    i_FDAE = p->m_40CA6;

    if (p == bkb_40C6A) {
        if (!flag_igk_on || flt_crank_sensor || flt_maf_sensor || flt_tps_plaus || flt_tco_plaus ||
            flt_sa_pump_stage || flt_sa_valve_stage || lv_err_amp || b_FD7C_2 ||
            flt_knock_cyl1 || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6 ||
            (b_FD4A_8 && sa_diag_state != 1) ||
            (sa_diag_state == 1 && (!opst_idle || tco <= c_tco_ti_ad_min))) {
            scratch_bit1 = 1;
            bkb_40C6A[0].m_40CA6 |= 2;
            bkb_40C6A[1].m_40CA6 |= 2;
        }
        if (flt_o2_up_bank1 || flt_o2_up_b1_diag || flt_o2_up_b1_stuck || b_FDB6_0 || flt_o2_heat_up_b1 || b_FDB4_5)
            scratch_bit1 = 1;

        if (!b_FDAA_3) {
            t_wait_diag_sa--;
            if (!t_wait_diag_sa)
                b_FDAA_3 = 1;
        }
        if (flag_sa_timer_running) {
            tmp = (uint16)(c_t_diag_sa - t_diag_sa + c_t_dly_diag_sa) / 5;
            if (tmp > x_E3F0 || tmp > x_E3F2) {
                sa_valve_on_timer();
                sa_diag_phase_tmr = 0;
                x_E3EA = 0;
                sa_diag_b1_active = 0;
                sa_diag_b2_active = 0;
                if (flag_sa_timer_running) {
                    t_sa_dur = t_ast - t_sa_dur;
                    flag_sa_timer_running = 0;
                }
                x_E3F2 = 0;
                x_E3F0 = 0;
            }
        }
        if (sa_diag_state != 1) {
            tab_axis_x_u16(ldpm_fac_amp_1, amb_press_norm);
            if (sa_diag_b2_active) {
                if (b_FDAA_3) {
                    if (!lv_t_diag_sa) {
                        if (b_FDAA_7) {
                            if (sa_pump_relay_cmd) {
                                if (n_32 < c_n_max_diag_sa) {
                                    if (tab_curve_u8(ip_n_min_diag_sa__fac_amp) < n_32) {
                                        if (tab_curve_u16(ip_maf_kgh_max_diag_sa__fac_amp) > maf_kgh) {
                                            if (tab_curve_u8(ip_maf_min_diag_sa__fac_amp) < maf_high_byte) {
                                                if ((sint16)ti_add_wf <= (sint16)c_ti_add_wf_max_sa_diag) {
                                                    if ((sint16)ti_add_wf >= (sint16)c_ti_add_wf_min_sa_diag) {
                                                        if (tab_dcurve_b_u8(c_6CECA, n_32) > maf_high_byte) {
                                                            if (bkb_40C6A[0].vls_up > c_vls_afr_ready_sa_diag || bkb_40C6A[0].vls_up < c_vls_afl_ready_sa_diag) {
                                                                if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
                                                                    if (bkb_40C6A[1].vls_up > c_vls_afr_ready_sa_diag || bkb_40C6A[1].vls_up < c_vls_afl_ready_sa_diag)
                                                                        sa_diag_cnd = 0;
                                                                    else
                                                                        sa_diag_cnd = 14;
                                                                } else
                                                                    sa_diag_cnd = 0;
                                                            } else
                                                                sa_diag_cnd = 13;
                                                        } else
                                                            sa_diag_cnd = 12;
                                                    } else
                                                        sa_diag_cnd = 11;
                                                } else
                                                    sa_diag_cnd = 10;
                                            } else
                                                sa_diag_cnd = 9;
                                        } else
                                            sa_diag_cnd = 8;
                                    } else
                                        sa_diag_cnd = 7;
                                } else
                                    sa_diag_cnd = 6;
                            } else
                                sa_diag_cnd = 5;
                        } else
                            sa_diag_cnd = 4;
                    } else
                        sa_diag_cnd = 3;
                } else
                    sa_diag_cnd = 2;
            } else
                sa_diag_cnd = 1;
        } else
            sa_diag_cnd = 0;

        if (sa_diag_cnd == 0) {
            if (t_dly_sa_diag == 0) {
                lv_sa_diag_cdn = 1;
                if (!lv_t_diag_sa) {
                    if (++t_diag_sa >= c_t_diag_sa) {
                        lv_t_diag_sa = 1;
                        if (flag_sa_timer_running) {
                            sa_valve_on_timer();
                            sa_diag_phase_tmr = 0;
                            x_E3EA = 0;
                            sa_diag_b1_active = 0;
                            sa_diag_b2_active = 0;
                        }
                        if (flag_sa_timer_running) {
                            t_sa_dur = t_ast - t_sa_dur;
                            flag_sa_timer_running = 0;
                        }
                        x_E3F2 = 0;
                        x_E3F0 = 0;
                        v_4041F = vb_adc_raw;
                        v_4041E = n_32;
                        bkb_40C6A[0].m_40D2D = bkb_40C6A[0].sum_p_jump;
                        if (eol_test_mode == 2)
                            bkb_40C6A[1].m_40D2D = bkb_40C6A[1].sum_p_jump;
                    }
                }
            } else {
                t_dly_sa_diag--;
                lv_sa_diag_cdn = 0;
            }
        } else {
            t_dly_sa_diag = c_t_dly_diag_sa;
            lv_sa_diag_cdn = 0;
        }
    } else {
        if (flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck || b_FDB6_10 || flt_o2_heat_up_b2 || b_FDB4_7)
            scratch_bit1 = 1;
    }

    if (!sa_diag_active) {
        if (!scratch_bit1) {
            if (!lv_t_diag_sa) {
                if (!lv_sa_diag_cdn || p->vls_up >= c_vls_lam_afl)
                    goto after_11;
                p->sum_afl_vls_sa_diag++;
                if (bkb_40C6A[0].sum_afl_vls_sa_diag < c_sum_afl_vls_min || (eol_test_mode == 2 && bkb_40C6A[1].sum_afl_vls_sa_diag < c_sum_afl_vls_min))
                    goto after_11;
                lv_t_diag_sa = 1;
                if (flag_sa_timer_running) {
                    sa_valve_on_timer();
                    sa_diag_phase_tmr = 0;
                    x_E3EA = 0;
                    sa_diag_b1_active = 0;
                    sa_diag_b2_active = 0;
                }
                if (flag_sa_timer_running) {
                    t_sa_dur = t_ast - t_sa_dur;
                    flag_sa_timer_running = 0;
                }
                x_E3F2 = 0;
                x_E3F0 = 0;
                v_4041F = vb_adc_raw;
                v_4041E = n_32;
                bkb_40C6A[0].m_40D2D = bkb_40C6A[0].sum_p_jump;
                if (eol_test_mode != 2)
                    goto after_11;
                goto copy_b2;
            } else {
                if (p->sum_afl_vls_sa_diag < c_sum_afl_vls_min && !flag_sa_diag_done) {
                    flag_sa_diag_done = 1;
                    lv_sav_diag_cnl = 1;
                    FLT_CLR(v_410F6, FLT_096);
                }
                if (!scratch_bit0 && (uint8)(p->sum_p_jump - p->m_40D2D) >= c_sum_p_sa_diag) {
                    scratch_bit0 = 1;
                    if (p->sum_afl_vls_sa_diag < c_sum_afl_vls_min) {
                        if (p == bkb_40C6A) {
                            if (b_FDBC_14 && FMON(FLT_094).count < 0xFF)
                                FMON(FLT_094).count++;
                        } else {
                            if (b_FDBC_15 && FMON(FLT_095).count < 0xFF)
                                FMON(FLT_095).count++;
                        }
                        fmon_fault_type = 8;
                    } else {
                        if (p == bkb_40C6A)
                            FLT_CLR(fault_bits_2, FLT_094);
                        else
                            FLT_CLR(fault_bits_2, FLT_095);
                    }
                    if (p == bkb_40C6A) {
                        FLT_REPORT(FLT_094, FDEF_SA(FLT_094), b_FDBC_14)
                        ctr_sa_diag_1++;
                        v_u16_4051C = p->sum_afl_vls_sa_diag;
                        v_4051E = c_sum_afl_vls_min;
                    } else {
                        FLT_REPORT(FLT_095, FDEF_SA(FLT_095), b_FDBC_15)
                        ctr_sa_diag_2++;
                        v_u16_40544 = p->sum_afl_vls_sa_diag;
                        v_40546 = c_sum_afl_vls_min;
                    }
                }
                if (bkb_40C6A[0].m_40CA6 & 1) {
                    if (eol_test_mode == 1)
                        sa_diag_active = 1;
                    else if (bkb_40C6A[1].m_40CA6 & 1)
                        sa_diag_active = 1;
                }
            }
        } else {
            FLT_CLR2(v_410F6, FLT_094, FLT_095);
            if (flag_sa_timer_running) {
                t_sa_dur = t_ast - t_sa_dur;
                flag_sa_timer_running = 0;
            }
            x_E3F2 = 0;
            x_E3F0 = 0;
            sa_diag_active = 1;
        }
        goto after_11;
copy_b2:
        bkb_40C6A[1].m_40D2D = bkb_40C6A[1].sum_p_jump;
    }
after_11:

    if (p == (struct bank_b *)x_E35E && !flag_sa_diag_done) {
        if (!scratch_bit1) {
            if (sa_diag_flow_abort)
                goto after_12;
            if (p->lam_state_1 & 8) {
                x_E3EE = 0;
                if (sa_diag_state != 1) {
                    tab_axis_x_u16(ldpm_fac_amp_1, amb_press_norm);
                    if (opst_idle || opst_part_load) {
                        if (n_32 < c_n_max_diag_sa) {
                            if (tab_curve_u16(ip_maf_kgh_max_diag_sa__fac_amp) > maf_kgh) {
                                if ((sint16)ti_add_wf <= (sint16)c_ti_add_wf_max_sa_diag) {
                                    if ((sint16)ti_add_wf >= (sint16)c_ti_add_wf_min_sa_diag) {
                                        sav_diag_cnd = 0;
                                        if (sum_p_diag_sav == 0)
                                            sum_p_diag_sav = p->sum_p_jump;
                                    } else
                                        sav_diag_cnd = 5;
                                } else
                                    sav_diag_cnd = 4;
                            } else
                                sav_diag_cnd = 3;
                        } else
                            sav_diag_cnd = 2;
                    } else
                        sav_diag_cnd = 1;
                } else {
                    if (opst_idle) {
                        if (tco > c_tco_ti_ad_min) {
                            sav_diag_cnd = 0;
                            if (sum_p_diag_sav == 0)
                                sum_p_diag_sav = p->sum_p_jump;
                        } else
                            sav_diag_cnd = 7;
                    } else
                        sav_diag_cnd = 6;
                }
                if (sav_diag_cnd == 0) {
                    if (!b_FDAA_14 && p->lam.w <= c_lam_thd_sav_diag) {
                        if (sa_pump_on_tmr != 0) {
                            if ((uint8)(p->sum_p_jump - sum_p_diag_sav) >= c_sum_p_sa_diag_1) {
                                FLT_REPORT(FLT_096, FDEF_SA(FLT_096), flt_sa_flow_diag)
                                FLT_CLR(fault_bits_2, FLT_096);
                                flag_sa_diag_done = 1;
                                v_410DE++;
                            }
                        } else {
                            flag_sa_diag_done = 1;
                            lv_sav_diag_cnl = 1;
                        }
                    } else {
                        b_FDAA_14 = 1;
                        sa_pump_on_tmr = 0;
                        sa_n_curve();
                        if (p->lam.w > lam_diag_sav_max) {
                            lam_diag_sav_max = p->lam.w;
                            sum_p_diag_sav = p->sum_p_jump;
                        } else if ((uint8)(p->sum_p_jump - sum_p_diag_sav) >= c_sum_p_sa_diag) {
                            if ((uint16)add_s16_sat((sint16)(lam_diag_sav_max + 0x8000), -(p->m_40C8A + 0x8000)) > c_lam_dif_sav_min_diag)
                                fmon_fault_type = 8;
                            else
                                FLT_CLR(fault_bits_2, FLT_096);
                            FLT_REPORT(FLT_096, FDEF_SA(FLT_096), flt_sa_flow_diag)
                            flag_sa_diag_done = 1;
                            v_410DE++;
                        }
                    }
                } else {
                    flag_sa_diag_done = 1;
                    lv_sav_diag_cnl = 1;
                }
            } else {
                if (x_E3EE <= 0) {
                    flag_sa_diag_done = 1;
                    lv_sav_diag_cnl = 1;
                }
            }
            if (!flag_sa_diag_done)
                goto after_12;
            goto call_3efd4;
        } else {
            FLT_CLR(v_410F6, FLT_096);
            sa_post_run_clear();
            flag_sa_diag_done = 1;
        }
        goto after_12;
call_3efd4:
        sa_post_run_clear();
    }
after_12:
    p->m_40CA6 = i_FDAE;
}

/* sa_diag_release_ctrl: secondary air diagnosis release and valve control (sa_diag_sched_rdy, sa_valve_cmd/sa_valve_out), counter v_40421. */
extern const uint8 c_n_max_sa; /* 430069: 0x70C0A */
extern void sa_post_run_clear(void);
void sa_diag_release_ctrl(void) /* 430069: 0x3E2BA; name inferred */
{
	uint8 ok;

	if (n_32 > c_n_max_sa) {
		if (v_40421 != 0xFF)
			v_40421 = v_40421 + 1;
	} else
		v_40421 = 0;
	if (!cfg_sa_diag_dis) {
		if (sa_diag_sched_rdy) {
			if (sa_diag_state != 1) {
				if (v_40421 <= c_t_n_diag_sa && maf_kgh <= c_maf_kgh_max_sa && !flag_vb_low_supply
				    && ctr_rest_sa < c_sum_rest_max_sa && !flt_sa_valve_stage)
					ok = 0xFF;
				else
					ok = 0;
			} else if (opst_idle && tco > c_tco_ti_ad_min)
				ok = 0xFF;
			else
				ok = 0;
			if (ok) {
				if ((!flt_sa_pump_stage && sa_pump_relay_cmd) || (sa_diag_latch_set && opst_idle)) {
					sa_valve_cmd = 1;
					if (!ds2_act_sa_valve_ovr)
						sa_valve_out = 1;
				} else {
					sa_valve_cmd = 0;
					if (!ds2_act_sa_valve_ovr)
						sa_valve_out = 0;
				}
				if (flt_sa_pump_stage || flt_sa_valve_stage || sa_diag_state == 1) {
					sa_diag_phase_tmr = 0;
					x_E3EA = 0;
					sa_diag_b1_active = 0;
					sa_diag_b2_active = 0;
				}
			} else {
				sa_valve_on_timer();
				sa_post_run_clear();
				flag_sa_diag_done = 1;
				lv_sav_diag_cnl = 1;
			}
		} else {
			sa_valve_cmd = 0;
			if (!ds2_act_sa_valve_ovr)
				sa_valve_out = 0;
			if (flag_sa_diag_done)
				sa_n_curve();
		}
		if (sa_diag_state == 1 && flag_sa_diag_done && sa_diag_active) {
			sa_diag_state = 2;
			v_41146 = sum_afl_vls_sa_diag_1;
			v_41148 = sum_afl_vls_sa_diag_2;
			v_41144 = sa_flags;
		}
	} else if (sa_diag_sched_rdy) {
		if (flt_sa_valve_stage || v_40421 > c_t_n_diag_sa || maf_kgh > c_maf_kgh_max_sa || flag_vb_low_supply || state_sa_diag_err != 0) {
			sa_diag_sched_rdy = 0;
			sa_diag_latch_set = 0;
			sa_valve_cmd = 0;
			if (!ds2_act_sa_valve_ovr)
				sa_valve_out = 0;
			t_sav_on = 0;
			sa_diag_flow_done = 0;
			sa_n_curve();
			sa_pump_on_tmr = 0;
		} else {
			if (flt_sa_pump_stage) {
				sa_diag_flow_done = 0;
				sa_n_curve();
			}
			if ((!flt_sa_pump_stage && sa_pump_relay_cmd) || (sa_diag_latch_set && opst_idle)) {
				sa_valve_cmd = 1;
				if (!ds2_act_sa_valve_ovr)
					sa_valve_out = 1;
			} else {
				sa_valve_cmd = 0;
				if (!ds2_act_sa_valve_ovr)
					sa_valve_out = 0;
			}
		}
		if (flt_sa_pump_stage || flt_sa_valve_stage || !sa_diag_sched_rdy) {
			sa_diag_phase_tmr = 0;
			x_E3EA = 0;
			sa_diag_b1_active = 0;
			sa_diag_b2_active = 0;
			x_E3EE = c_t_dly_sa;
		}
	}
}


extern void init_sa_xe3e6_latch(void), sa_valve_on_timer(void);


void sa_diag_active_step(void) /* 430069: 0x3ED54; name inferred */
{
	if (!cfg_sa_diag_dis) {
		if (sa_diag_latch_set) {
			if (lv_t_diag_sa || sa_diag_active) {
				sa_valve_on_timer();
				return;
			}
			if (!flag_sa_timer_running) {
				flag_sa_timer_running = 1;
				t_sa_dur = t_ast;
			}
			sa_diag_latch_set = 0;
			return;
		}
		init_sa_xe3e6_latch();
		return;
	}
	if (sa_diag_latch_set) {
		sa_diag_latch_set = 0;
		sa_valve_cmd = 0;
		if (!ds2_act_sa_valve_ovr)
			sa_valve_out = 0;
		x_E3EE = c_70896;
		sa_diag_sched_rdy = 0;
		return;
	}
	init_sa_xe3e6_latch();
}

/* ---- Secondary-air dispatch-table callbacks (0x3EDAC..0x3EE68 in 430069) ---- */

extern uint16 x_41156;
extern const uint16 c_t_diag_sav; /* 430069: 0x7086E */   /* 430069: 0x7086E */
extern const uint8 c_t_sap_wait_max; /* 430069: 0x70CBE */   /* 430069: 0x70CBE */
extern void sa_n_curve(void);

/* Set secondary-air flag sa_diag_b1_active. */
void sa_diag_activate_bank_1(void) /* 430069: 0x3EDAC */
{
    sa_diag_b1_active = 1;
}

/* Enable secondary-air pump relay flag sa_pump_relay_cmd when armed. */
void sa_pump_relay_enable(void) /* 430069: 0x3EDB0 */
{
    if (b_FD46_13) {
        if (sa_diag_sched_rdy) {
            sa_pump_relay_cmd = 1;
            if (!b_FD8C_0) b_FDCC_12 = 1;
        }
    } else {
        sa_pump_relay_cmd = 0;
        if (!b_FD8C_0) b_FDCC_12 = 0;
    }
}

/* Secondary-air valve diagnostic callback step. */
void sa_valve_diag_step(void) /* 430069: 0x3EDCC */
{
    if (!cfg_sa_diag_dis) {
        if (sa_diag_flow_abort) {
            sa_diag_flow_abort = 0;
            lv_cat_afr_sap_2 = 1;
            lv_cat_afr_sap_1 = 1;
            x_E41C = c_t_sap_wait_max;
            if (!flag_sa_diag_done) {
                b_FDAA_13 = 1;
                sa_pump_on_tmr = c_t_diag_sav;
                x_E3EE = c_t_diag_sav;
            }
        } else {
            sa_n_curve();
        }
    } else {
        sa_diag_flow_abort = 0;
        lv_cat_afr_sap_2 = 1;
        lv_cat_afr_sap_1 = 1;
        x_E41C = c_t_sap_wait_max;
    }
}

/* Compute t_ast - t_sa_dur_x secondary-air elapsed time (callback A). */
void sa_timer_delta_cb_a(void) /* 430069: 0x3EE10 */
{
    if (flag_sa_timer_running) {
        t_sa_dur_x = t_ast - t_sa_dur_x;
        flag_sa_timer_running = 0;
    }
    x_E3F2 = 0;
    x_E3F0 = 0;
    sa_valve_on_timer();
    sa_diag_phase_tmr = 0;
    x_E3EA = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
}

/* Compute t_ast - t_sa_dur_x secondary-air elapsed time (callback B). */
void sa_timer_delta_cb_b(void) /* 430069: 0x3EE3C */
{
    if (flag_sa_timer_running) {
        t_sa_dur_x = t_ast - t_sa_dur_x;
        flag_sa_timer_running = 0;
    }
    x_E3F2 = 0;
    x_E3F0 = 0;
    sa_valve_on_timer();
    sa_diag_phase_tmr = 0;
    x_E3EA = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
}
