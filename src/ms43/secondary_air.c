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
extern const uint8 c_conf_sav_diag;
extern const uint8 c_sum_rest_max_sa; /* 430069: 0x70C6B */
extern const uint8 c_t_n_diag_sa;     /* 430069: 0x70CB1 */
extern const uint8 c_tco_dif_min_sa;  /* 430069: 0x70CDE */
extern sint16 x_E110;
extern uint16 x_u16_E110, x_E11A;
extern uint8 v_u8_arr_40C6A[], v_u8_arr_40DD8[];
extern uint8 * x_E35E;

extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);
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
extern const uint16 c_70822, c_70824, c_7082A, c_7082C, c_7082E, c_7087A, c_7087C;
extern const uint8 c_70BCC, c_70BF7;
extern uint16 v_u16_40580, v_u16_40582, v_u16_40584, v_u16_40586;
extern uint8 v_4007F;
extern void sa_diag_abort_cleanup(void);
extern uint16 x_E120, x_E122, x_E124, x_E13A, x_E140, x_E324;
extern uint32 xl_E130, xl_E134;
extern uint8 x_E33B;
extern bit b_FD7C_2;
extern bit b_FDC2_10, b_FDC2_11, b_FDC2_12, b_FDC2_14;
extern void sa_signal_minmax_track(void);
extern uint16 abs_s16_to_u16(sint16 x);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);


#pragma c166cc liveness on
#pragma c166cc swtab 6C18E
/* Secondary-air injection diagnostic flow state machine. */
void sa_diag_flow_fsm(void) /* 430069: 0x13876 */
{
    if (b_FDC2_5 || flt_sa_pump_stage || flt_sa_valve_stage || flt_crank_sensor || flt_maf_sensor || flt_tps_plaus || b_FD7C_2
        || (!opst_idle && sa_diag_state == 1 && x_E110 < 3)) {
        b_FD10_13 = 1;
        sa_diag_abort_cleanup();
        return;
    }

#pragma c166cc cmpromxb
    b_FD10_12 = (x_E33B >= c_70BCC || v_4007F >= c_70BF7);
#pragma c166cc cmpromxb off

    if (!b_FD10_11) {
        if (b_FD10_12) {
            b_FD10_11 = 1;
            v_40500 = x_E3F4;
            x_E3F4 = 0;
        }
    } else if (!b_FD10_12) {
        if (x_E3C0 == 0) {
            b_FD10_11 = 0;
            x_E3F4 = v_40500;
        }
    } else {
        x_E3C0 = c_7087C;
    }

    b_FD10_15 = sa_diag_latch_set && sa_diag_flow_done;
    if (b_FD10_11)
        return;

    switch (x_u16_E110) {
    case 0:
        if (b_FD46_15) {
            sa_diag_abort_cleanup();
            return;
        }
        if (!b_FD10_15)
            return;
        x_u16_E110 = 1;
        x_E3F4 = c_7087A;
        b_FD10_14 = 1;
        return;

    case 1:
        if (!b_FD10_15) {
            sa_diag_abort_cleanup();
            return;
        }
        if (b_FD10_14)
            return;
        if (*c_6C172[v_40091].p6 > x_E11E) {
            x_E11E++;
            sa_signal_minmax_track();
            return;
        }
        x_E124 = sub_u16_sat(x_E128, x_E12A);
        x_E12A = 0;
        x_E128 = 0;
        if (x_E124 == 0) {
            x_E10E = 1;
            if (b_FDC2_10 && FMON(FLT_138).count < 0xFF)
                FMON(FLT_138).count++;
            fmon_fault_type = 8;
            FLT_REPORT(FLT_138, c_6DC6A, b_FDC2_10)
            FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
            FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
            FLT_CLR2(v_4110C, FLT_139, FLT_140);
            sa_diag_phase_tmr = 0;
            x_E3EA = 0;
            sa_diag_b1_active = 0;
            sa_diag_b2_active = 0;
            x_E3F4 = 0;
            x_u16_E110 = 5;
            flag_sa_diag_done = 1;
            if (sa_diag_state != 1)
                return;
            sa_diag_state = 2;
            x_E118 = x_E114;
            x_E116 = x_E112;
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
        FLT_CLR(v_4110C, FLT_138);
        if (x_E138 < c_7082E) {
            if (x_E124 < c_7082A) {
                x_E10E = 6;
                if (b_FDC2_11 && FMON(FLT_139).count < 0xFF)
                    FMON(FLT_139).count++;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
                FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
                FLT_CLR(v_4110C, FLT_140);
            } else {
                x_E10E = 2;
                if (b_FDC2_12 && FMON(FLT_140).count < 0xFF)
                    FMON(FLT_140).count++;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
                FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
                FLT_CLR(v_4110C, FLT_139);
            }
            x_u16_E110 = 3;
            return;
        }
        FLT_REPORT(FLT_139, c_6DC80, b_FDC2_11)
        FLT_CLR(v_4110C, FLT_139);
        FLT_REPORT(FLT_140, c_6DC96, b_FDC2_12)
        FLT_CLR(v_4110C, FLT_140);
        x_u16_E110 = 2;
        return;

    case 2:
        if (!b_FD10_15) {
            sa_diag_abort_cleanup();
            return;
        }
        tab_axis_x_u8_idx(TB_f13876_1, v_4007F);
        tab_axis_y_u8_idx(TB_f13876_2, x_E33B);
        x_E11C = sub_u16_s16_sat(x_E140, x_E13A);
        if ((sint16)x_E11C >= 0) {
#pragma c166cc pdcmppre
            if (++x_E12E < *c_6C172[v_40091].p2) {
#pragma c166cc pdcmppre off
                xl_E134 += (x_E122 = div_frac_u16_sat(x_E11C >> 4, (uint16)tab_map_u8_idx(TB_f13876_3) << 8));
                return;
            }
            x_E112 = div_u32_u16_sat(xl_E134, x_E12E);
            if (x_E112 > c_70824) {
                if (b_FDC2_13 && FMON(FLT_141).count < 0xFF)
                    FMON(FLT_141).count++;
                x_E10E = 4;
                fmon_fault_type = 8;
                FLT_REPORT(FLT_141, c_6DCAC, b_FDC2_13)
                if (FMON(FLT_141).st & FMON_ST_MIL)
                    FLT_CLR(v_4110C, FLT_142);
            } else {
                FLT_REPORT(FLT_141, c_6DCAC, b_FDC2_13)
                FLT_CLR2(v_4110C, FLT_141, FLT_142);
            }
            x_E11C = 0;
            x_u16_E110 = 3;
            if (sa_diag_state == 1) {
                sa_valve_cmd = 0;
                if (!ds2_act_sa_valve_ovr)
                    sa_valve_out = 0;
                sa_n_curve();
                sa_diag_latch_set = 0;
                sa_diag_flow_done = 0;
                sa_diag_sched_rdy = 0;
            }
            v_u16_40580 = x_E112;
            v_u16_40582 = c_70824;
            return;
        }
#pragma c166cc pdcmppre
        if (++x_E12C < *c_6C172[v_40091].p0) {
#pragma c166cc pdcmppre off
            xl_E130 += (x_E120 = div_frac_u16_sat(abs_s16_to_u16((sint16)x_E11C) >> 4, (uint16)tab_map_u8_idx(TB_f13876_4) << 8));
            return;
        }
        x_E114 = div_u32_u16_sat(xl_E130, x_E12C);
        if (x_E114 > c_70822) {
            if (b_FDC2_14 && FMON(FLT_142).count < 0xFF)
                FMON(FLT_142).count++;
            x_E10E = 5;
            fmon_fault_type = 8;
            FLT_REPORT(FLT_142, c_6DCC2, b_FDC2_14)
            if (FMON(FLT_142).st & FMON_ST_MIL)
                FLT_CLR(v_4110C, FLT_141);
            x_E3F4 = 0;
            x_u16_E110 = 5;
            flag_sa_diag_done = 1;
            if (sa_diag_state == 1) {
                sa_diag_state = 2;
                x_E118 = x_E114;
                x_E116 = x_E112;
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
            FLT_CLR2(v_4110C, FLT_141, FLT_142);
            x_u16_E110 = 3;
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
        x_E11C = 0;
        v_u16_40584 = x_E114;
        v_u16_40586 = c_70822;
        return;

    case 3:
        if (b_FD10_14)
            return;
        if (sa_diag_latch_set)
            return;
        if (sa_diag_flow_done)
            return;
        if (!b_FD12_0) {
#pragma c166cc memmmsi
            x_E3F4 = *c_6C172[v_40091].p8;
#pragma c166cc memmmsi off
            b_FD10_14 = 1;
            b_FD12_0 = 1;
            return;
        }
        x_u16_E110 = 4;
#pragma c166cc memmmsi
        x_E3F4 = *c_6C172[v_40091].pA;
#pragma c166cc memmmsi off
        b_FD10_14 = 1;
        return;

    case 4:
        if (b_FD10_14) {
            if (*c_6C172[v_40091].pC >= x_E324)
                return;
            if (*c_6C172[v_40091].p4 > v_40092) {
                v_40092++;
                sa_signal_minmax_track();
                return;
            }
            x_E3F4 = 0;
            b_FD10_14 = 0;
            return;
        }
        x_E126 = sub_u16_sat(x_E128, x_E12A);
        x_E12A = 0;
        x_E128 = 0;
        if (x_E126 > c_7082C) {
            sa_n_curve();
            if (b_FDC2_15 && FMON(FLT_143).count < 0xFF)
                FMON(FLT_143).count++;
            x_E10E = 3;
            fmon_fault_type = 8;
        } else {
            FLT_CLR(v_4110C, FLT_143);
        }
        FLT_REPORT(FLT_143, c_6DCD8, b_FDC2_15)
        flag_sa_diag_done = 1;
        x_E3F4 = 0;
        x_u16_E110 = 5;
        if (sa_diag_state == 1) {
            sa_diag_state = 2;
            x_E118 = x_E114;
            x_E116 = x_E112;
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
#pragma c166cc swtab off
#pragma c166cc liveness off

/* Reset secondary-air diagnostic accumulators and flags. */
void sa_diag_state_reset(void) /* 430069: 0x140B4 */
{
    x_E11E = 0;
    v_40092 = 0;
    b_FD10_11 = 0;
    b_FD10_12 = 0;
    b_FD10_13 = 0;
    b_FD10_14 = 0;
    flag_sa_diag_done = 0;
    b_FD12_0 = 0;
    x_E11C = 0;
    x_E126 = 0;
    x_E128 = 0;
    x_E12A = 0;
    x_u16_E110 = 0;
    x_E10E = 0;
    x_E12C = 0;
    x_E12E = 0;
    x_E134 = 0;
    x_E136 = 0;
    v_40500 = 0;
    x_E3C0 = 0;
    x_E3F4 = 0;
}

/* sa_noop_cb_0..sa_noop_cb_5 (037 f37_13F70..): six empty far-table callbacks */
void sa_noop_cb_0(void) /* 430069: 0x140FE */ { }
void sa_noop_cb_1(void) /* 430069: 0x14100 */ { }
void sa_noop_cb_2(void) /* 430069: 0x14102 */ { }
void sa_noop_cb_3(void) /* 430069: 0x14104 */ { }
void sa_noop_cb_4(void) /* 430069: 0x14106 */ { }
void sa_noop_cb_5(void) /* 430069: 0x14108 */ { }

/* sa_signal_minmax_track (037 f37_13F7C): track peak (x_E128) and trough (x_E12A) of x_E13A */
#pragma c166cc liveness on
/* Track peak (x_E128) and trough (x_E12A) of x_E13A. */
void sa_signal_minmax_track(void) /* 430069: 0x1410A */
{
    if (x_E128 == 0 && x_E12A == 0) {
        x_E12A = x_E128 = x_E13A;
        return;
    }
    if (x_E13A > x_E128) {
        x_E128 = x_E13A;
        return;
    }
    if (x_E13A < x_E12A)
        x_E12A = x_E13A;
}
#pragma c166cc liveness off

/* Abort secondary-air diagnostic, clear pending faults, and reset curve. */
void sa_diag_abort_cleanup(void) /* 430069: 0x14144 */
{
    if (x_E110 <= 1) {
        FLT_CLR(v_410F6, FLT_138);
        FLT_CLR2(v_410F6, FLT_139, FLT_140);
    }
    if (x_E110 <= 2) {
        FLT_CLR(v_410F6, FLT_141);
        FLT_CLR(v_410F6, FLT_142);
    }
    FLT_CLR(v_410F6, FLT_143);
    x_E110 = 6;
    x_E3F4 = 0;
    flag_sa_diag_done = 1;
    b_FD10_15 = 0;
    x_E128 = 0;
    x_E12A = 0;
    if (sa_diag_state == 1) {
        sa_diag_state = 2;
        x_E118 = x_E114;
        x_E116 = x_E112;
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
                            v_41156 = 0;
                            v_41152 = c_t_dly_diag_sa;
                            b_FDAA_3 = 0;
                            tab_axis_x_u8_idx(ldp_tco__t_wait_diag_sa, tco);
                            t_wait_diag_sa = tab_curve_u16_idx(id_t_wait_diag_sa__tco);
                            if (b < a) {
                                flag_sa_diag_done = 1;
                                b_FDAA_15 = 1;
                            } else {
                                flag_sa_diag_done = 0;
                                b_FDAA_15 = 0;
                            }
                        }
                    } else
                        sa_pump_on_tmr = 0;
                } else {
                    t_sav_on = 0;
                    sa_diag_active = 1;
                    flag_sa_timer_running = 0;
                    flag_sa_diag_done = 1;
                    b_FDAA_15 = 1;
                }
            } else {
                FLT_CLR_094_096(v_410F6);
                sa_diag_active = 1;
                flag_sa_timer_running = 0;
                flag_sa_diag_done = 1;
                b_FDAA_15 = 1;
                if (sa_diag_state == 1)
                    sa_diag_state = 2;
            }
            if (!flag_sa_diag_done || !c_conf_sav_diag || sa_diag_state == 1) {
                v_4114E = 0;
                if (!c_conf_sav_diag && sa_diag_state != 1) {
                    flag_sa_diag_done = 1;
                    FLT_REPORT(FLT_096, c_6D8CE, flt_sa_flow_diag)
                    FLT_CLR(v_410E0, FLT_096);
                    FLT_CLR(v_410F6, FLT_096);
                    FLT_CLR(v_4110C, FLT_096);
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
                    if (v_40420 < c_sum_rest_max_sa) {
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
#if SW_VERSION == 430037   /* 430037: plausibility also run when b_FD1C_8 alone */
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
            b_FDAA_15 = 1;
        } else
#endif
        {
            sa_diag_active = 1;
            flag_sa_diag_done = 1;
            b_FDAA_15 = 1;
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
        b_FDAA_9 = 0;
        b_FDAA_3 = 0;
        b_FDAA_10 = 0;
        b_FDAA_14 = 0;
        b_FDAA_13 = 0;
        sa_diag_active = 0;
        flag_sa_diag_done = 0;
        b_FDAA_15 = 0;
        flag_sa_timer_running = 0;
        v_41150 = 0;
        t_wait_diag_sa = 0;
        v_40CA8 = 0;
        v_40E16 = 0;
        BANK_B(0).m_40D2D = 0;
        BANK_B(1).m_40D2D = 0;
        BANK_B(0).m_40CA6 &= 0xFFFC;
        BANK_B(1).m_40CA6 &= 0xFFFC;
        v_40422 = 0;
        v_4114E = 0;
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
        if (v_40420 != 0xFF)
            v_40420++;
    } else
        v_40420 = 0;
}

/* sa_valve_pump_ctrl_step (037 0x46F14): secondary air valve sequencing. A running pulse (sa_diag_flow_done) ends: sa_pump_on_tmr = 0, and
 * after a requested valve test (b_FDAA_10/11) the timer and on-time words are reset, else t_ast is latched into
 * v_41156 once (flag_sa_timer_running). A request (sa_diag_flow_abort) starts a pulse of v_4114A with sa_pump_delay_arm and the on-times
 * c_708FE / c_708FC when released. Otherwise sa_n_curve, and the test request flag_sa_diag_done/15 while v_40422 is below
 * c_70C67. With cfg_sa_diag_dis the same without the test handling. */
extern const uint16 c_708FC, c_708FE;
extern const uint8 c_70C67;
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
            if (b_FDAA_10 || sa_diag_active) {
                sa_valve_on_timer();
                sa_diag_phase_tmr = 0;
                x_E3EA = 0;
                sa_diag_b1_active = 0;
                sa_diag_b2_active = 0;
            } else if (!flag_sa_timer_running) {
                flag_sa_timer_running = 1;
                v_41156 = t_ast;
            }
        } else if (sa_diag_flow_abort) {
            sa_diag_flow_done = 1;
            sa_pump_on_tmr = v_4114A;
            sa_pump_delay_arm();
            if (!flt_sa_pump_stage && !flt_sa_valve_stage && sa_diag_ee_ready) {
                sa_diag_phase_tmr = c_708FE;
                x_E3EA = c_708FC;
            }
        } else {
            sa_n_curve();
            if (!b_FDAA_14 && v_40422 < c_70C67) {
                flag_sa_diag_done = 1;
                b_FDAA_15 = 1;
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
                sa_diag_phase_tmr = c_708FE;
                x_E3EA = c_708FC;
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
    if (!b_FDAA_10)
        sa_diag_active = 1;
    if (tco <= lam_tco_min) {
        flag_sa_diag_done = 1;
        b_FDAA_15 = 1;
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
extern const uint16 c_706F4, c_7071C, c_70830, c_7095C, c_70E84;
extern const uint8 c_70C68, c_70D26, c_70D98, c_70D9C, c_70DB3;
extern const uint8 c_6CECA[];
extern uint8 v_4041E, v_4041F, v_40423, v_40424;
extern uint16 v_u16_4051C, v_4051E, v_u16_40544, v_40546;
extern uint16 x_E29E, x_E3F0, x_E3F2;
extern uint16 i_FDAE;
#pragma c166cc aliased i_FDAE
extern struct bank_b *x_E35C;

extern bit b_FD4A_8;
extern bit b_FDB6_0, b_FDB6_10;
extern bit b_FDBC_14, b_FDBC_15;

extern void tab_axis_x_u16(uint32 tab, uint16 x);
extern uint16 tab_curve_u16(uint32 tab);
extern uint8 tab_curve_u8(uint32 tab);
extern uint8 tab_dcurve_b_u8(const uint8 *tab, uint16 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);

#define TB_f3E464_1 VSEL(0x001D1234UL, 0x001D10FCUL)
#define TB_f3E464_2 VSEL(0x001D3CA1UL, 0x001D3AC6UL)
#define TB_f3E464_3 VSEL(0x001E2D2EUL, 0x001E29B4UL)
#define TB_f3E464_4 VSEL(0x001D3A94UL, 0x001D3A09UL)

/* Secondary-air O2-sensor response diagnostic monitor. */
void sa_o2_response_diag(void) /* 430069: 0x3E464 */
{
    struct bank_b *p;
    uint16 tmp;

    p = x_E35C;
    i_FDAE = p->m_40CA6;

    if (p == bkb_40C6A) {
        if (!flag_igk_on || flt_crank_sensor || flt_maf_sensor || flt_tps_plaus || flt_tco_plaus ||
            flt_sa_pump_stage || flt_sa_valve_stage || b_FDC2_5 || b_FD7C_2 ||
            flt_knock_cyl1 || flt_knock_cyl2 || flt_knock_cyl3 || flt_knock_cyl4 || flt_knock_cyl5 || flt_knock_cyl6 ||
            (b_FD4A_8 && sa_diag_state != 1) ||
            (sa_diag_state == 1 && (!opst_idle || tco <= c_70D26))) {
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
            tmp = (uint16)(c_t_diag_sa - v_41150 + c_t_dly_diag_sa) / 5;
            if (tmp > x_E3F0 || tmp > x_E3F2) {
                sa_valve_on_timer();
                sa_diag_phase_tmr = 0;
                x_E3EA = 0;
                sa_diag_b1_active = 0;
                sa_diag_b2_active = 0;
                if (flag_sa_timer_running) {
                    v_41156 = x_E29E - v_41156;
                    flag_sa_timer_running = 0;
                }
                x_E3F2 = 0;
                x_E3F0 = 0;
            }
        }
        if (sa_diag_state != 1) {
            tab_axis_x_u16(TB_f3E464_1, amb_press_norm);
            if (sa_diag_b2_active) {
                if (b_FDAA_3) {
                    if (!b_FDAA_10) {
                        if (b_FDAA_7) {
                            if (sa_pump_relay_cmd) {
                                if (v_4007F < c_70BF7) {
                                    if (tab_curve_u8(TB_f3E464_2) < v_4007F) {
                                        if (tab_curve_u16(TB_f3E464_3) > x_E324) {
                                            if (tab_curve_u8(TB_f3E464_4) < x_E33B) {
#pragma c166cc cmpwreg
                                                if ((sint16)v_41174 <= (sint16)c_7095C) {
                                                    if ((sint16)v_41174 >= (sint16)c_70E84) {
#pragma c166cc cmpwreg off
                                                        if (tab_dcurve_b_u8(c_6CECA, v_4007F) > x_E33B) {
                                                            if (bkb_40C6A[0].m_40D12 > c_70D9C || bkb_40C6A[0].m_40D12 < c_70D98) {
                                                                if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
                                                                    if (bkb_40C6A[1].m_40D12 > c_70D9C || bkb_40C6A[1].m_40D12 < c_70D98)
                                                                        v_40423 = 0;
                                                                    else
                                                                        v_40423 = 14;
                                                                } else
                                                                    v_40423 = 0;
                                                            } else
                                                                v_40423 = 13;
                                                        } else
                                                            v_40423 = 12;
                                                    } else
                                                        v_40423 = 11;
                                                } else
                                                    v_40423 = 10;
                                            } else
                                                v_40423 = 9;
                                        } else
                                            v_40423 = 8;
                                    } else
                                        v_40423 = 7;
                                } else
                                    v_40423 = 6;
                            } else
                                v_40423 = 5;
                        } else
                            v_40423 = 4;
                    } else
                        v_40423 = 3;
                } else
                    v_40423 = 2;
            } else
                v_40423 = 1;
        } else
            v_40423 = 0;

        if (v_40423 == 0) {
            if (v_41152 == 0) {
                b_FDAA_9 = 1;
                if (!b_FDAA_10) {
                    if (++v_41150 >= c_t_diag_sa) {
                        b_FDAA_10 = 1;
                        if (flag_sa_timer_running) {
                            sa_valve_on_timer();
                            sa_diag_phase_tmr = 0;
                            x_E3EA = 0;
                            sa_diag_b1_active = 0;
                            sa_diag_b2_active = 0;
                        }
                        if (flag_sa_timer_running) {
                            v_41156 = x_E29E - v_41156;
                            flag_sa_timer_running = 0;
                        }
                        x_E3F2 = 0;
                        x_E3F0 = 0;
                        v_4041F = vb_adc_raw;
                        v_4041E = v_4007F;
                        bkb_40C6A[0].m_40D2D = bkb_40C6A[0].m_40D2F;
                        if (eol_test_mode == 2)
                            bkb_40C6A[1].m_40D2D = bkb_40C6A[1].m_40D2F;
                    }
                }
            } else {
                v_41152--;
                b_FDAA_9 = 0;
            }
        } else {
            v_41152 = c_t_dly_diag_sa;
            b_FDAA_9 = 0;
        }
    } else {
        if (flt_o2_up_bank2 || flt_o2_up_b2_diag || flt_o2_up_b2_stuck || b_FDB6_10 || flt_o2_heat_up_b2 || b_FDB4_7)
            scratch_bit1 = 1;
    }

    if (!sa_diag_active) {
        if (!scratch_bit1) {
            if (!b_FDAA_10) {
                if (!b_FDAA_9 || p->m_40D12 >= c_70DB3)
                    goto after_11;
                p->m_40CA8++;
                if (bkb_40C6A[0].m_40CA8 < c_70830 || (eol_test_mode == 2 && bkb_40C6A[1].m_40CA8 < c_70830))
                    goto after_11;
                b_FDAA_10 = 1;
                if (flag_sa_timer_running) {
                    sa_valve_on_timer();
                    sa_diag_phase_tmr = 0;
                    x_E3EA = 0;
                    sa_diag_b1_active = 0;
                    sa_diag_b2_active = 0;
                }
                if (flag_sa_timer_running) {
                    v_41156 = x_E29E - v_41156;
                    flag_sa_timer_running = 0;
                }
                x_E3F2 = 0;
                x_E3F0 = 0;
                v_4041F = vb_adc_raw;
                v_4041E = v_4007F;
                bkb_40C6A[0].m_40D2D = bkb_40C6A[0].m_40D2F;
                if (eol_test_mode != 2)
                    goto after_11;
                goto copy_b2;
            } else {
                if (p->m_40CA8 < c_70830 && !flag_sa_diag_done) {
                    flag_sa_diag_done = 1;
                    b_FDAA_15 = 1;
                    FLT_CLR(v_410F6, FLT_096);
                }
                if (!scratch_bit0 && (uint8)(p->m_40D2F - p->m_40D2D) >= c_70C67) {
                    scratch_bit0 = 1;
                    if (p->m_40CA8 < c_70830) {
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
                            FLT_CLR(v_4110C, FLT_094);
                        else
                            FLT_CLR(v_4110C, FLT_095);
                    }
                    if (p == bkb_40C6A) {
                        FLT_REPORT(FLT_094, FDEF_SA(FLT_094), b_FDBC_14)
                        v_410DC++;
                        v_u16_4051C = p->m_40CA8;
                        v_4051E = c_70830;
                    } else {
                        FLT_REPORT(FLT_095, FDEF_SA(FLT_095), b_FDBC_15)
                        v_410DD++;
                        v_u16_40544 = p->m_40CA8;
                        v_40546 = c_70830;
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
                v_41156 = x_E29E - v_41156;
                flag_sa_timer_running = 0;
            }
            x_E3F2 = 0;
            x_E3F0 = 0;
            sa_diag_active = 1;
        }
        goto after_11;
copy_b2:
        bkb_40C6A[1].m_40D2D = bkb_40C6A[1].m_40D2F;
    }
after_11:

    if (p == (struct bank_b *)x_E35E && !flag_sa_diag_done) {
        if (!scratch_bit1) {
            if (sa_diag_flow_abort)
                goto after_12;
            if (p->m_40C6E & 8) {
                x_E3EE = 0;
                if (sa_diag_state != 1) {
                    tab_axis_x_u16(TB_f3E464_1, amb_press_norm);
                    if (opst_idle || opst_part_load) {
                        if (v_4007F < c_70BF7) {
                            if (tab_curve_u16(TB_f3E464_3) > x_E324) {
#pragma c166cc cmpwreg
                                if ((sint16)v_41174 <= (sint16)c_7095C) {
                                    if ((sint16)v_41174 >= (sint16)c_70E84) {
#pragma c166cc cmpwreg off
                                        v_40424 = 0;
                                        if (v_40422 == 0)
                                            v_40422 = p->m_40D2F;
                                    } else
                                        v_40424 = 5;
                                } else
                                    v_40424 = 4;
                            } else
                                v_40424 = 3;
                        } else
                            v_40424 = 2;
                    } else
                        v_40424 = 1;
                } else {
                    if (opst_idle) {
                        if (tco > c_70D26) {
                            v_40424 = 0;
                            if (v_40422 == 0)
                                v_40422 = p->m_40D2F;
                        } else
                            v_40424 = 7;
                    } else
                        v_40424 = 6;
                }
                if (v_40424 == 0) {
                    if (!b_FDAA_14 && p->m_40C72.w <= c_7071C) {
                        if (sa_pump_on_tmr != 0) {
                            if ((uint8)(p->m_40D2F - v_40422) >= c_70C68) {
                                FLT_REPORT(FLT_096, FDEF_SA(FLT_096), flt_sa_flow_diag)
                                FLT_CLR(v_4110C, FLT_096);
                                flag_sa_diag_done = 1;
                                v_410DE++;
                            }
                        } else {
                            flag_sa_diag_done = 1;
                            b_FDAA_15 = 1;
                        }
                    } else {
                        b_FDAA_14 = 1;
                        sa_pump_on_tmr = 0;
                        sa_n_curve();
                        if (p->m_40C72.w > v_4114E) {
                            v_4114E = p->m_40C72.w;
                            v_40422 = p->m_40D2F;
                        } else if ((uint8)(p->m_40D2F - v_40422) >= c_70C67) {
                            if ((uint16)add_s16_sat((sint16)(v_4114E + 0x8000), -(p->m_40C8A + 0x8000)) > c_706F4)
                                fmon_fault_type = 8;
                            else
                                FLT_CLR(v_4110C, FLT_096);
                            FLT_REPORT(FLT_096, FDEF_SA(FLT_096), flt_sa_flow_diag)
                            flag_sa_diag_done = 1;
                            v_410DE++;
                        }
                    }
                } else {
                    flag_sa_diag_done = 1;
                    b_FDAA_15 = 1;
                }
            } else {
                if (x_E3EE <= 0) {
                    flag_sa_diag_done = 1;
                    b_FDAA_15 = 1;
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
extern const uint16 c_maf_kgh_max_sa, c_t_dly_sa;
extern const uint8 c_70C0A, c_sum_rest_max_sa, c_t_n_diag_sa, c_tco_ti_ad_min;
extern void sa_valve_on_timer(void), sa_post_run_clear(void);
void sa_diag_release_ctrl(void) /* 430069: 0x3E2BA; name inferred */
{
	uint8 ok;

	if (n_32 > c_70C0A) {
		if (v_40421 != 0xFF)
			v_40421 = v_40421 + 1;
	} else
		v_40421 = 0;
	if (!cfg_sa_diag_dis) {
		if (sa_diag_sched_rdy) {
			if (sa_diag_state != 1) {
				if (v_40421 <= c_t_n_diag_sa && maf_kgh <= c_maf_kgh_max_sa && !flag_vb_low_supply
				    && v_40420 < c_sum_rest_max_sa && !flt_sa_valve_stage)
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
				b_FDAA_15 = 1;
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
			v_41146 = v_40CA8;
			v_41148 = v_40E16;
			v_41144 = i_FDAA;
		}
	} else if (sa_diag_sched_rdy) {
		if (flt_sa_valve_stage || v_40421 > c_t_n_diag_sa || maf_kgh > c_maf_kgh_max_sa || flag_vb_low_supply || x_E10E != 0) {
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


extern void init_sa_xe3e6_latch(void), f_3EF8C(void);


void sa_diag_active_step(void) /* 430069: 0x3ED54; name inferred */
{
	if (!cfg_sa_diag_dis) {
		if (sa_diag_latch_set) {
			if (b_FDAA_10 || sa_diag_active) {
				f_3EF8C();
				return;
			}
			if (!flag_sa_timer_running) {
				flag_sa_timer_running = 1;
				v_41156 = t_ast;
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
extern const uint16 c_7086E;   /* 430069: 0x7086E */
extern const uint8  c_70CBE;   /* 430069: 0x70CBE */
extern void f_3EC4C(void);

/* Set secondary-air flag sa_diag_b1_active. */
void sa_flag_b_fdaa4_set(void) /* 430069: 0x3EDAC */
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
            b_FD3E_12 = 1;
            b_FD3E_9 = 1;
            x_E41C = c_70CBE;
            if (!flag_sa_diag_done) {
                b_FDAA_13 = 1;
                sa_pump_on_tmr = c_7086E;
                x_E3EE = c_7086E;
            }
        } else {
            f_3EC4C();
        }
    } else {
        sa_diag_flow_abort = 0;
        b_FD3E_12 = 1;
        b_FD3E_9 = 1;
        x_E41C = c_70CBE;
    }
}

/* Compute x_E29E - x_41156 secondary-air elapsed time (callback A). */
void sa_timer_delta_cb_a(void) /* 430069: 0x3EE10 */
{
    if (flag_sa_timer_running) {
        x_41156 = x_E29E - x_41156;
        flag_sa_timer_running = 0;
    }
    x_E3F2 = 0;
    x_E3F0 = 0;
    f_3EF8C();
    sa_diag_phase_tmr = 0;
    x_E3EA = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
}

/* Compute x_E29E - x_41156 secondary-air elapsed time (callback B). */
void sa_timer_delta_cb_b(void) /* 430069: 0x3EE3C */
{
    if (flag_sa_timer_running) {
        x_41156 = x_E29E - x_41156;
        flag_sa_timer_running = 0;
    }
    x_E3F2 = 0;
    x_E3F0 = 0;
    f_3EF8C();
    sa_diag_phase_tmr = 0;
    x_E3EA = 0;
    sa_diag_b1_active = 0;
    sa_diag_b2_active = 0;
}
