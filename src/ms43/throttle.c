/* throttle.c - throttle and pedal: TPS/PVS processing, adaptation, plausibility */
#include "ms43.h"
#include "calapi.h"
#include "fmemrec.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"
#include "ramcheck.h"

inline bit nzw(uint16 x) { return x != 0; }

inline bit and2(bit a, bit b) { return a && b; }

inline bit or2(bit a, bit b) { return a || b; }

extern const uint8 c_v_tps_lih_chk_hys;    /* 430069: 0x70D7C */
extern const uint8 c_t_dyw_tps_lih_chk;    /* 430069: 0x70C92 */
extern const uint8 c_t_max_tps_sp_rst_chk; /* 430069: 0x70CA8 */
extern const uint8 c_v_tps_ad_hys;         /* 430069: 0x70D78 */
extern const uint8 c_t_tps_ad_hys;         /* 430069: 0x70CC9 */
extern const uint8 c_v_tps_ad_win_lih; /* 430069: 0x70D7B */
extern const uint8 c_tps_sp_rst_chk_lgrd; /* 430069: 0x70D66 */
extern const uint8 c_tps_sp_rst_chk_hys;  /* 430069: 0x70D65 */
extern const uint8 c_tps_sp_bol_lgrd;     /* 430069: 0x70D64 */
extern const uint8 c_v_tps_sp_bol_1;      /* 430069: 0x70D7D */
extern const uint8 c_v_tps_ad_win_bol;    /* 430069: 0x70D7A */
extern const uint8 c_v_tps_sp_bol_2;      /* 430069: 0x70D7E */
extern const uint8 c_v_tps_ad_win_2_bol;  /* 430069: 0x70D79 */
extern const uint8 c_abc_inc_tps_ad_bol;  /* 430069: 0x70A72 */
extern const uint8 c_abc_max_tps_ad_bol;  /* 430069: 0x70ABD */

#define ERRA(n) \
    fmon_fault_type = n; \
    FLT_REPORT(FLT_114, c_6DA5A, b_FDC0_2)

#define ERRB(n) \
    fmon_fault_type = n; \
    FLT_REPORT(FLT_110, c_6DA02, b_FDBE_14)

#define QPUSH(v) { task_q_med_buf[task_q_med_wr] = (v); task_q_med_wr = (task_q_med_wr + 1) & 0x1F; \
                   if (task_q_med_wr == task_q_med_rd) { flag_task_q_med_ovf = 1; task_q_med_rd = (task_q_med_rd + 1) & 0x1F; } }

extern const uint16 c_pvs_av_bls_plaus;         /* 430069: 0x707D8 */
extern const uint16 c_pvs_av_bls_plaus_hys;     /* 430069: 0x707DA */
extern const uint16 c_temp_min_mmv_sub_cat_eol; /* 430069: 0x7093C */
extern const uint16 c_tps_av_tol_is_ad;         /* 430069: 0x7097A */
extern const uint16 c_tps_max;                  /* 430069: 0x7098A */
extern const uint16 c_tps_sp_rst_chk;           /* 430069: 0x7099E */
extern const uint16 c_tps_sp_rst_chk_bas;       /* 430069: 0x709A0 */
extern const uint16 c_tps_sp_spr_chk_up;        /* 430069: 0x709A2 */
extern const uint16 c_v_pvs_is_thd_1_mon;       /* 430069: 0x712D2 */
extern const uint16 c_v_pvs_is_thd_2_mon;       /* 430069: 0x712D4 */
extern const uint8 c_pvs_grd_min_aj;     /* 430069: 0x70C45 */
extern const uint8 c_pvs_grd_min_aj_amt; /* 430069: 0x70C46; name inferred */
extern const uint8 c_pvs_grd_min_dri_aj; /* 430069: 0x70C47 */
extern const uint8 c_t_pvs_fac_cs;          /* 430069: 0x70CB7 */
extern const uint8 c_t_pvs_fac_cs_ssg;      /* 430069: 0x70CB8 */
extern const uint8 c_t_pvs_fac_shift;       /* 430069: 0x70CB9; name inferred */
extern const uint8 c_t_pvs_fac_shift_ssg;   /* 430069: 0x70CBA */
extern const uint8 c_t_pvs_grd_min_aj;      /* 430069: 0x70CBB */
extern const uint8 c_tco_min_vls_eol;       /* 430069: 0x70D0E */
extern const uint8 c_v_pvs_thd_hys_kd;      /* 430069: 0x70D74 */
extern const uint8 c_abc_inc_pvs_ratio_mon; /* 430069: 0x712E2 */
extern const uint8 c_abc_max_pvs_ratio_mon; /* 430069: 0x712EC */
extern const uint8 c_pvs_lih_max_mon;       /* 430069: 0x712F8 */
extern const uint8 c_v_pvs_slop_1_mon;      /* 430069: 0x7130F */
extern const uint8 c_v_pvs_slop_2_mon;      /* 430069: 0x71310 */
extern uint16 v_41246[1];
extern uint8 v_u8_arr_4000B[], v_u8_arr_4000C[], tia;

extern void flagrec_load(uint16 a);
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern void fmon_report(uint8 *p, const uint8 *c);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern void flagrec_load(uint16 *p);

#if SW_GEN >= 430055
#define FAULTS() \
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock; \
    ecu_diag_mode_flags &= 0xDF;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
#define FAULTS() \
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock; \
    ecu_diag_mode_flags &= 0xDF;
#endif

void thr_x_e06e_vars_init(void) /* 430069: 0x1165E */
{
    tqi_tps_av_ref = 0;
    x_E072 = 0;
    tqi_tps_av_ref_mmv = 0;
    tqi_tps_av_mmv_cor = 0;
    tqi_ctl_dif_i = 0;
}

/* thr_ecfpwm_ramp_step (037 f37_11534): tqfr_st counts down by c_tqfr_dec_st; tq_loss_ecf slews (step c_lgrd_tq_loss_ecf) toward the duty from the
   curve over ecfpwm_igk_off (0x410E; 430037 0x40F6) scaled by n_32, capped at 0x7FFF (the cap macro evaluates
   the slew twice); 0 while ecu_sys_state == 4 or ecfpwm_igk_off is 0 */
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x), ecfpwm_igk_off, n_32;
extern const uint16 c_tqfr_dec_st; /* 430069: 0x709B2 */
extern const uint16 c_lgrd_tq_loss_ecf; /* 430069: 0x70724 */
#define F11674_CAP(e) ((e) > 0x7FFF ? 0x7FFF : (e))
void thr_ecfpwm_ramp_step(void) /* 430069: 0x11674 */
{
    tqfr_st = sub_u16_sat(tqfr_st, c_tqfr_dec_st);
    if (ecu_sys_state == 4 || ecfpwm_igk_off == 0) {
        tq_loss_ecf = 0;
        return;
    }
    tq_loss_ecf = F11674_CAP(slew_u16(muldiv_u16_sat(tab_dcurve_b_u8(DTAB_410E, ecfpwm_igk_off), 0xBF3F,
                                                (uint16)n_32 << 8), tq_loss_ecf, c_lgrd_tq_loss_ecf));
}

/* Reset TPS differential diagnostic flag lv_mtcpwm_diag_cur_off and reload timer i_FB41. */
void tps_dif_diag_reset(void) /* 430069: 0x11FC6 */
{
    lv_mtcpwm_diag_cur_off = 0;
    i_FB40 = 0;
    i_FB41 = c_t_tps_dif_diag;
}

/* Initialize TPS differential diagnostic state and sync readiness flag b_FDBE_15. */
void tps_dif_diag_init(void) /* 430069: 0x11FD6 */
{
    i_FB40 = 0;
    i_FB41 = c_t_tps_dif_diag;
    flagrec_load(FLAGREC_970E);
    b_FDBE_15 = fmon_fault_active;
    flagrec_load(FLAGREC_971A);
    b_FDC0_0 = fmon_fault_active;
    flagrec_load(FLAGREC_9726);
    b_FDC0_1 = fmon_fault_active;
    flagrec_load(FLAGREC_96EA);
    b_FDBE_12 = fmon_fault_active;
    lv_mtc_ctl_1_err = 0;
    lv_mtc_ctl_2_err = 0;
    lv_mtc_ctl_3_err = 0;
}

void pvs_err_check(void) /* 430069: 0x12A50; name inferred */
{
    x_E104 = (uint16)sub_u8_sat(c_v_pvs_thd_kd, c_v_pvs_thd_hys_kd) << 2;
    i_FB44 = c_t_is_pvs_err;
    i_FB45 = c_t_is_pvs_err;
    i_FB43 = c_t_is_pvs_err;
    b_FD0E_7 = 0;
    b_FD0E_3 = 0;
    b_FD0E_4 = 0;
}

void tps_calc(void) /* 430069: 0x190C6; name inferred */
{
    b_FD12_10 = 0;
    throttle_pos = c_tps_max;
    tps_ad_cond();
    tps_flagrec_update();
    tps_dif_diag_init();
    tps_av_ctl = c_tps_max;
    b_FD12_10 = 0;
}

void tps_ad_main(void) /* 430069: 0x19A86 */
{
    uint16 t;
    if (b_FD14_5) {
        if (!flag_igk_on || vb <= c_vb_min_tps_ad || n_32 >= c_n_max_tps_ad || vs > c_vs_max_tps_ad || tco < c_tco_min_tps_ad ||
            tco > c_tco_max_tps_ad || tia < c_tia_min_tps_ad || flt_tps_plaus || lv_n_lim_etc_lih_rev || lv_n_lim_req_mon || lv_err_mu ||
            (!tps_ad_bol_req && lv_tps_ratio_err)) {
            if (tps_ad_bol_req) {
                fmon_fault_type = 1;
                if (flag_igk_on) {
                    fmon_report(FMON_REC(FLT_114), c_6DA5A);
                    b_FDC0_2 = fmon_fault_active;
                    if (!(FMON(FLT_114).st & FMON_ST_TESTED))
                        goto set7;
                } else {
                    fmon_fault_type = 0;
                    goto set7;
                }
                FLT_CLR(fault_bits_1, FLT_114);
            }
        set7:
            tps_ad_state = 7;
        }
        if (!b_FD7E_10 && !b_FD7E_11) {
            if (!tps_ad_bol_req) {
                switch (tps_ad_state) {
                case 10:
                    if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(v_tps_ad_lih_1, tps_ch1_adc) <= c_v_tps_lih_chk_hys && absdiff_u16(v_tps_ad_lih_2, tps_ch2_adc) <= c_v_tps_lih_chk_hys) {
                            tps_ad_lih_tmr++;
                            if (tps_ad_lih_tmr >= c_t_dyw_tps_lih_chk) {
                                tps_ad_state = 11;
                                tps_ad_reset_tmr = c_t_max_tps_sp_rst_chk;
                                tps_ad_lih_tmr = 0;
                                i_FB4E = 0;
                                lv_tps_ad_cur_off = 0;
                                fcut_req_tps_adapt = 0;
                                FAULTS()
                            }
                            if (i_FB4E == 0) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                            } else if (absdiff_u16(tps_ad_ch1_latch, tps_ch1_adc) > c_v_tps_ad_hys || absdiff_u16(tps_ad_ch2_latch, tps_ch2_adc) > c_v_tps_ad_hys) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                                i_FB4E = 0;
                            }
                            if (i_FB4E < U8_MAX) {
                                i_FB4E++;
                                if (i_FB4E >= c_t_tps_ad_hys) {
                                    t = (tps_ad_ch1_latch + tps_ch1_adc) >> 1;
                                    if (t >= c_v_tps_sp_lih_1 << 2)
                                        v_tps_ad_lih_1 = t < add_u16_sat(c_v_tps_sp_lih_1 << 2, c_v_tps_ad_win_lih << 1) ? t :
                                                 add_u16_sat(c_v_tps_sp_lih_1 << 2, c_v_tps_ad_win_lih << 1);
                                    else
                                        v_tps_ad_lih_1 = t > sub_u16_sat(c_v_tps_sp_lih_1 << 2, c_v_tps_ad_win_lih << 1) ? t :
                                                 sub_u16_sat(c_v_tps_sp_lih_1 << 2, c_v_tps_ad_win_lih << 1);
                                    t = (tps_ad_ch2_latch + tps_ch2_adc) >> 1;
                                    if (t >= c_v_tps_sp_lih_2 << 2)
                                        v_tps_ad_lih_2 = t < add_u16_sat(c_v_tps_sp_lih_2 << 2, c_v_tps_ad_win_lih << 1) ? t :
                                                 add_u16_sat(c_v_tps_sp_lih_2 << 2, c_v_tps_ad_win_lih << 1);
                                    else
                                        v_tps_ad_lih_2 = t > sub_u16_sat(c_v_tps_sp_lih_2 << 2, c_v_tps_ad_win_lih << 1) ? t :
                                                 sub_u16_sat(c_v_tps_sp_lih_2 << 2, c_v_tps_ad_win_lih << 1);
                                    i_FB4E = 0xFF;
                                }
                            }
                        } else {
                            tps_ad_lih_tmr = 0;
                            i_FB4E = 0;
                        }
                    } else {
                        tps_ad_state = 11;
                        tps_ad_reset_tmr = c_t_max_tps_sp_rst_chk;
                        tps_ad_lih_tmr = 0;
                        i_FB4E = 0;
                        lv_tps_ad_cur_off = 0;
                    }
                    break;
                case 11:
                    if (!opst_stop && fcut_req_tps_adapt == 0) {
                        tps_ad_state = 7;
                        break;
                    }
                    if (tps_ad_sp_target < c_tps_sp_rst_chk_bas) {
                        tps_ad_sp_target += c_tps_sp_rst_chk_lgrd;
                        if (tps_ad_sp_target > c_tps_sp_rst_chk_bas)
                            tps_ad_sp_target = c_tps_sp_rst_chk_bas;
                    } else if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(c_tps_sp_rst_chk_bas, throttle_pos) <= c_tps_sp_rst_chk_hys) {
                            tps_ad_state = 12;
                            tps_ad_reset_tmr = c_t_max_tps_lih_chk;
                            tps_ad_lih_tmr = 0;
                            lv_tps_ad_cur_off = 1;
                            tps_ad_sp_target = tps_filt_raw;
                        }
                    } else {
                        ERRB(1)
                        tps_ad_state = 7;
                    }
                    break;
                case 12:
                    if (!opst_stop && fcut_req_tps_adapt == 0) {
                        tps_ad_state = 7;
                        break;
                    }
                    if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(v_tps_ad_lih_1, tps_ch1_adc) <= c_v_tps_lih_chk_hys && absdiff_u16(v_tps_ad_lih_2, tps_ch2_adc) <= c_v_tps_lih_chk_hys) {
                            tps_ad_lih_tmr++;
                            if (tps_ad_lih_tmr >= c_t_dyw_tps_lih_chk)
                                tps_ad_state = 7;
                        } else {
                            tps_ad_lih_tmr = 0;
                        }
                    } else if (fcut_req_tps_adapt == 0) {
                        ERRB(1)
                        tps_ad_state = 7;
                    } else {
                        fmon_fault_type = 1;
                        if (flag_igk_on) {
                            fmon_report(FMON_REC(FLT_109), c_6D9EC);
                            b_FDBE_13 = fmon_fault_active;
                            if (FMON(FLT_109).st & FMON_ST_TESTED)
                                FLT_CLR(fault_bits_1, FLT_109);
                        } else
                            fmon_fault_type = 0;
                        tps_ad_bol_req = 1;
                        tps_ad_cond();
                    }
                    break;
                default:
                    tps_ad_state = 7;
                    break;
                }
            } else {
                switch (tps_ad_state) {
                case 1:
                    tps_ad_step = 2;
                    if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(c_v_tps_sp_lih_1 << 2, tps_ch1_adc) <= c_v_tps_ad_win_lih << 1 && absdiff_u16(c_v_tps_sp_lih_2 << 2, tps_ch2_adc) <= c_v_tps_ad_win_lih << 1) {
                            if (tps_ad_lih_tmr == 0) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                            } else if (absdiff_u16(tps_ad_ch1_latch, tps_ch1_adc) > c_v_tps_ad_hys || absdiff_u16(tps_ad_ch2_latch, tps_ch2_adc) > c_v_tps_ad_hys) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                                tps_ad_lih_tmr = 0;
                            }
                            tps_ad_lih_tmr++;
                            if (tps_ad_lih_tmr >= c_t_tps_ad_hys) {
                                v_tps_ad_lih_1 = (tps_ad_ch1_latch + tps_ch1_adc) >> 1;
                                v_tps_ad_lih_2 = (tps_ad_ch2_latch + tps_ch2_adc) >> 1;
                                tps_ad_state = 2;
                                tps_ad_reset_tmr = c_t_max_tps_sp_rst_chk;
                                tps_ad_lih_tmr = 0;
                                lv_tps_ad_cur_off = 0;
                            }
                        } else {
                            tps_ad_lih_tmr = 0;
                        }
                    } else {
                        ERRA(2)
                        tps_ad_state = 7;
                    }
                    break;
                case 2:
                    if (tps_ad_sp_target < c_tps_sp_rst_chk) {
                        tps_ad_step = 3;
                        tps_ad_sp_target += c_tps_sp_rst_chk_lgrd;
                        if (tps_ad_sp_target > c_tps_sp_rst_chk)
                            tps_ad_sp_target = c_tps_sp_rst_chk;
                    } else if (tps_ad_reset_tmr != 0) {
                        tps_ad_step = 4;
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(c_tps_sp_rst_chk, throttle_pos) <= c_tps_sp_rst_chk_hys) {
                            tps_ad_state = 3;
                            tps_ad_reset_tmr = c_t_max_tps_lih_chk;
                            tps_ad_lih_tmr = 0;
                            lv_tps_ad_cur_off = 1;
                            tps_ad_sp_target = tps_filt_raw;
                        }
                    } else {
                        ERRA(4)
                        tps_ad_state = 7;
                    }
                    break;
                case 3:
                case 6:
                    if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(v_tps_ad_lih_1, tps_ch1_adc) <= c_v_tps_lih_chk_hys && absdiff_u16(v_tps_ad_lih_2, tps_ch2_adc) <= c_v_tps_lih_chk_hys) {
                            tps_ad_lih_tmr++;
                            if (tps_ad_lih_tmr >= c_t_dyw_tps_lih_chk) {
                                if (tps_ad_state == 3) {
                                    tps_ad_state = 4;
                                    lv_tps_ad_cur_off = 0;
                                } else {
                                    tps_ad_state = 7;
                                    tps_ad_bol_req = 0;
                                }
                            }
                        } else {
                            tps_ad_lih_tmr = 0;
                        }
                    } else {
                        ERRA(4)
                        tps_ad_state = 7;
                    }
                    break;
                case 4:
                    if (tps_ad_sp_target > 0) {
                        tps_ad_step = 5;
                        tps_ad_sp_target = sub_u16_sat(tps_ad_sp_target, c_tps_sp_bol_lgrd);
                    } else {
                        tps_ad_state = 5;
                        tps_ad_step = 6;
                        tps_ad_reset_tmr = c_t_max_tps_ad;
                        tps_ad_lih_tmr = 0;
                    }
                    break;
                case 5:
                    if (tps_ad_reset_tmr != 0) {
                        tps_ad_reset_tmr--;
                        if (absdiff_u16(c_v_tps_sp_bol_1 << 2, tps_ch1_adc) <= c_v_tps_ad_win_bol << 1 && absdiff_u16(c_v_tps_sp_bol_2 << 2, tps_ch2_adc) <= c_v_tps_ad_win_bol << 1) {
                            if (tps_ad_lih_tmr == 0) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                            } else if (absdiff_u16(tps_ad_ch1_latch, tps_ch1_adc) > c_v_tps_ad_hys && absdiff_u16(tps_ad_ch2_latch, tps_ch2_adc) > c_v_tps_ad_hys) {
                                tps_ad_ch1_latch = tps_ch1_adc;
                                tps_ad_ch2_latch = tps_ch2_adc;
                                tps_ad_lih_tmr = 0;
                            }
                            tps_ad_lih_tmr++;
                            if (tps_ad_lih_tmr >= c_t_tps_ad_hys) {
                                v_tps_ad_bol_1 = (tps_ad_ch1_latch + tps_ch1_adc) >> 1;
                                v_tps_ad_bol_2 = (tps_ad_ch2_latch + tps_ch2_adc) >> 1;
                                tps_ad_state = 9;
                                tps_ad_reset_tmr = c_t_max_tps_lih_chk;
                                tps_ad_lih_tmr = 0;
                            }
                        } else {
                            tps_ad_lih_tmr = 0;
                        }
                    } else {
                        ERRA(8)
                        tps_ad_state = 7;
                    }
                    break;
                case 9:
                    if (tps_ad_sp_target < c_tps_sp_spr_chk_up) {
                        tps_ad_step = 7;
                        tps_ad_sp_target += c_tps_sp_rst_chk_lgrd;
                        if (tps_ad_sp_target > c_tps_sp_spr_chk_up)
                            tps_ad_sp_target = c_tps_sp_spr_chk_up;
                    } else {
                        tps_ad_state = 6;
                        tps_ad_step = 8;
                        tps_ad_reset_tmr = c_t_max_tps_lih_chk;
                        tps_ad_lih_tmr = 0;
                        lv_tps_ad_cur_off = 1;
                        tps_ad_sp_target = tps_filt_raw;
                    }
                    break;
                default:
                    tps_ad_state = 7;
                    break;
                }
            }
        }
        if (tps_ad_state == 7) {
            b_FD14_5 = 0;
            b_FD14_1 = 0;
            tps_ad_reset_tmr = c_t_max_tps_ad;
            tps_ad_lih_tmr = 0;
            lv_tps_ad_cur_off = 0;
            fcut_req_tps_adapt = 0;
            FAULTS()
            v_tps_ad_el_bol_1 = v_tps_ad_bol_1;
            v_tps_ad_el_bol_2 = v_tps_ad_bol_2;
            tps_lih_1 = mul_u16_shr11_sat(sub_u16_sat(v_tps_ad_lih_1, v_tps_ad_el_bol_1), c_tps_slop);
            tps_lih_2 = mul_u16_shr11_sat(sub_u16_sat(v_tps_ad_el_bol_2, v_tps_ad_lih_2), c_tps_slop);
            if (b_FDC0_2 || b_FDBE_14)
                tps_ad_bol_req = 1;
            lv_tps_ad_diag_cur_off = and2(b_FDC0_2, nzw(FMON(FLT_114).flags & 0x0008));
            lv_n_lim_tps_ad = or2(b_FDC0_2 && (uint8)(FMON(FLT_114).flags & 7), b_FDBE_14);
        }
    } else {
        if (!b_FD7E_10 && !b_FD7E_11 && !lv_tps_ad_mec_bol && tps_ad_reset_tmr != 0 && !lv_tps_ratio_err && !(flt_tps_ch1_latch && flt_tps_ch2_latch) &&
            !b_FD16_3 && lv_mtcpwm_close_act && flag_igk_on && vb > c_vb_min_tps_ad && tco >= c_tco_min_tps_ad && tco <= c_tco_max_tps_ad &&
            tia >= c_tia_min_tps_ad) {
            tps_ad_reset_tmr--;
            if (flt_tps_ch1_latch) {
                if (absdiff_u16(c_v_tps_sp_bol_2 << 2, tps_ch2_adc) <= c_v_tps_ad_win_bol << 1 && absdiff_u16(v_tps_ad_bol_2, tps_ch2_adc) <= c_v_tps_ad_win_2_bol << 1) {
                    if (tps_ad_bol_cnt >= 1)
                        tps_ad_bol_cnt--;
                    else
                        tps_ad_bol_cnt = 0;
                    if (tps_ad_lih_tmr == 0)
                        tps_ad_ch2_latch = tps_ch2_adc;
                    else if (absdiff_u16(tps_ad_ch2_latch, tps_ch2_adc) > c_v_tps_ad_hys) {
                        tps_ad_ch2_latch = tps_ch2_adc;
                        tps_ad_lih_tmr = 0;
                    }
                    tps_ad_lih_tmr++;
                    if (tps_ad_lih_tmr >= c_t_tps_ad_hys) {
                        v_tps_ad_bol_2 = (tps_ad_ch2_latch + tps_ch2_adc) >> 1;
                        lv_tps_ad_mec_bol = 1;
                        v_tps_ad_el_bol_2 = v_tps_ad_bol_2;
                        tps_ad_lih_tmr = 0;
                        tps_ad_reset_tmr = c_t_max_tps_ad;
                    }
                } else {
                    tps_ad_bol_cnt = add_u8_sat(tps_ad_bol_cnt, c_abc_inc_tps_ad_bol);
                    tps_ad_lih_tmr = 0;
                    if (tps_ad_bol_cnt >= c_abc_max_tps_ad_bol) {
                        ERRA(8)
                        lv_tps_ad_diag_cur_off = 1;
                        tps_ad_bol_req = 1;
                    }
                }
            } else if (flt_tps_ch2_latch) {
                if (absdiff_u16(c_v_tps_sp_bol_1 << 2, tps_ch1_adc) <= c_v_tps_ad_win_bol << 1 && absdiff_u16(v_tps_ad_bol_1, tps_ch1_adc) <= c_v_tps_ad_win_2_bol << 1) {
                    if (tps_ad_bol_cnt >= 1)
                        tps_ad_bol_cnt--;
                    else
                        tps_ad_bol_cnt = 0;
                    if (tps_ad_lih_tmr == 0)
                        tps_ad_ch1_latch = tps_ch1_adc;
                    else if (absdiff_u16(tps_ad_ch1_latch, tps_ch1_adc) > c_v_tps_ad_hys) {
                        tps_ad_ch1_latch = tps_ch1_adc;
                        tps_ad_lih_tmr = 0;
                    }
                    tps_ad_lih_tmr++;
                    if (tps_ad_lih_tmr >= c_t_tps_ad_hys) {
                        v_tps_ad_bol_1 = (tps_ad_ch1_latch + tps_ch1_adc) >> 1;
                        lv_tps_ad_mec_bol = 1;
                        v_tps_ad_el_bol_1 = v_tps_ad_bol_1;
                        tps_ad_lih_tmr = 0;
                        tps_ad_reset_tmr = c_t_max_tps_ad;
                    }
                } else {
                    tps_ad_bol_cnt = add_u8_sat(tps_ad_bol_cnt, c_abc_inc_tps_ad_bol);
                    tps_ad_lih_tmr = 0;
                    if (tps_ad_bol_cnt >= c_abc_max_tps_ad_bol) {
                        ERRA(8)
                        lv_tps_ad_diag_cur_off = 1;
                        tps_ad_bol_req = 1;
                    }
                }
            } else {
                if (absdiff_u16(c_v_tps_sp_bol_1 << 2, tps_ch1_adc) <= c_v_tps_ad_win_bol << 1 && absdiff_u16(c_v_tps_sp_bol_2 << 2, tps_ch2_adc) <= c_v_tps_ad_win_bol << 1 && absdiff_u16(v_tps_ad_bol_1, tps_ch1_adc) <= c_v_tps_ad_win_2_bol << 1 && absdiff_u16(v_tps_ad_bol_2, tps_ch2_adc) <= c_v_tps_ad_win_2_bol << 1) {
                    if (tps_ad_bol_cnt >= 1)
                        tps_ad_bol_cnt--;
                    else
                        tps_ad_bol_cnt = 0;
                    if (tps_ad_lih_tmr == 0) {
                        tps_ad_ch1_latch = tps_ch1_adc;
                        tps_ad_ch2_latch = tps_ch2_adc;
                    } else if (absdiff_u16(tps_ad_ch1_latch, tps_ch1_adc) > c_v_tps_ad_hys || absdiff_u16(tps_ad_ch2_latch, tps_ch2_adc) > c_v_tps_ad_hys) {
                        tps_ad_ch1_latch = tps_ch1_adc;
                        tps_ad_ch2_latch = tps_ch2_adc;
                        tps_ad_lih_tmr = 0;
                    }
                    tps_ad_lih_tmr++;
                    if (tps_ad_lih_tmr >= c_t_tps_ad_hys) {
                        v_tps_ad_bol_1 = (tps_ad_ch1_latch + tps_ch1_adc) >> 1;
                        v_tps_ad_bol_2 = (tps_ad_ch2_latch + tps_ch2_adc) >> 1;
                        lv_tps_ad_mec_bol = 1;
                        v_tps_ad_el_bol_1 = v_tps_ad_bol_1;
                        v_tps_ad_el_bol_2 = v_tps_ad_bol_2;
                        tps_ad_lih_tmr = 0;
                        tps_ad_reset_tmr = c_t_max_tps_ad;
                    }
                } else {
                    tps_ad_bol_cnt = add_u8_sat(tps_ad_bol_cnt, c_abc_inc_tps_ad_bol);
                    tps_ad_lih_tmr = 0;
                    if (tps_ad_bol_cnt >= c_abc_max_tps_ad_bol) {
                        ERRA(8)
                        lv_tps_ad_diag_cur_off = 1;
                        tps_ad_bol_req = 1;
                    }
                }
            }
        } else {
            tps_ad_reset_tmr = c_t_max_tps_ad;
            tps_ad_lih_tmr = 0;
            tps_ad_bol_cnt = 0;
        }
        if (lv_mtc_lih_cur_off && !b_FD14_7) {
            if (absdiff_u16(v_tps_ad_lih_1, tps_ch1_adc) <= c_v_tps_lih_chk_hys && absdiff_u16(v_tps_ad_lih_2, tps_ch2_adc) <= c_v_tps_lih_chk_hys) {
                i_FB4F++;
                if (i_FB4F >= c_t_dyw_tps_lih_chk)
                    b_FD14_7 = 1;
            } else {
                i_FB4F = 0;
            }
        } else
            i_FB4F = 0;
    }
}

void tps_diag_flags_init(void) /* 430069: 0x1A858 */
{
    lv_n_lim_tps_ad = 0;
    lv_tps_ad_diag_cur_off = 0;
    lv_tps_diag_cur_off = 0;
    lv_tps_err = 0;
    flt_tps_ch1_latch = 0;
    lv_tps_maf_err_1 = 0;
    flt_tps_ch2_latch = 0;
    lv_tps_maf_err_2 = 0;
    lv_tps_ratio_err = 0;
    b_FD16_6 = 0;
    b_FD16_7 = 0;
    v_400AD = 0;
    tps_maf_dif_int_1 = 0;
    tps_maf_dif_int_2 = 0;
    tps_maf_dif_mmv_1 = 0;
    tps_maf_dif_mmv_2 = 0;
}

void anti_jerk_arm_pedal_window(void) /* 430069: 0x1D912; name inferred */
{
    if (cfg_trans_smg) {
        if (pvs_grd_hi > c_pvs_grd_min_aj_amt) {
            aj_pedal_window_active = 1;
            aj_pedal_window_timer = c_t_pvs_grd_min_aj;
        }
    }
#if SW_GEN >= 430055   /* 430037 has no flag_at_in_gear branch */
    else if (flag_at_in_gear) {
        if (pvs_grd_hi > c_pvs_grd_min_dri_aj) {
            aj_pedal_window_active = 1;
            aj_pedal_window_timer = c_t_pvs_grd_min_aj;
        }
    }
#endif
    else if (pvs_grd_hi > c_pvs_grd_min_aj) {
        aj_pedal_window_active = 1;
        aj_pedal_window_timer = c_t_pvs_grd_min_aj;
    }
}

void pvs_bls_plaus(void) /* 430069: 0x246D4; name inferred */
{
    if (flag_igk_on && !opst_stop && !flt_brake_sw_plaus && c_pvs_av_bls_plaus < 0xFFFF && flag_brake_sw && flag_brake_test_sw) {
        if (pvs_av > c_pvs_av_bls_plaus) {
            if (!b_FD28_6) {
                b_FD28_6 = 1;
                ctr_pvs_bls++;
                if (ctr_pvs_bls < 1)
                    ctr_pvs_bls = 0xFF;
                if (b_FD20_0 && v_406FC != 0xFFFF)
                    km_ctr_pvs_bls = v_406FC;
                else
                    km_ctr_pvs_bls = v_41162;
            }
        } else if (sub_u16_sat(c_pvs_av_bls_plaus, c_pvs_av_bls_plaus_hys) > pvs_av)
            b_FD28_6 = 0;
    } else
        b_FD28_6 = 0;
}

void is_ad_tps_cond(void) /* 430069: 0x31558; name inferred */
{
    if (!opst_stop && !opst_start && tps_av <= c_tps_av_tol_is_ad) {
        if (isa_ad_cycle_timer == 0) {
            isa_ad_cycle_timer = c_t_cycnr_is;
            b_FD36_1 = 0;
        }
    } else {
        lv_cycnr_is = 0;
        isa_ad_cycle_timer = 0;
        b_FD34_11 = 0;
    }
    QPUSH(3);
    if (n_engine <= isa_fast_update_rpm_limit) {
        isa_40ms_update = 0;
        is_ad_tps_shift = 0;
        if ((main_loop_tick & 3) == 3)
            isa_40ms_update = 1;
        QPUSH(4);
    } else if ((main_loop_tick & 3) == 0) {
        is_ad_tps_shift = 2;
        isa_40ms_update = 1;
        QPUSH(4);
    }
}

bit eol_test_cond(void) /* 430069: 0x38B26; name inferred */
{
    sint16 ok;
    if (!opst_idle || tco <= c_tco_min_vls_eol || ram_temp_mmv_sub_cat <= c_temp_min_mmv_sub_cat_eol || flt_o2_heat_up_b1 || state_lsh_up_1 < 5)
        ok = 0;
    else {
        ok = -1;
        if ((cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) && (flt_o2_heat_up_b2 || state_lsh_up_2 < 5))
            ok = 0;
        if (ok != 0 && (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2)) {
            if (flt_o2_heat_dn_b1 || state_lsh_down_1 < 5)
                ok = 0;
            else if (cfg_cat_2bank_4o2 && (flt_o2_heat_dn_b2 || state_lsh_down_2 < 5))
                ok = 0;
        }
    }
    return ok != 0;
}

/* vls_eol_rich_lean_test_step (037 f37_3B7CC): EOL test sequence step, run from the main task while ds2_act_etc_state == 1.  Twin: link
   order (right after eol_test_cond, before lam_postcat_active_fsm / d_3BB5A) and the shared caller in functions.c; the two
   versions differ only in addresses.  vls_eol_maf_integral.w is the word sum of maf_kgh / 4 (globals.h). */
extern uint8 v_403DC;
extern const uint16 c_ti_fac_vls_afl_eol; /* 430069: 0x70966 */
extern const uint16 c_ti_fac_vls_afr_eol; /* 430069: 0x70968 */
extern const uint16 c_maf_int_min_vls_eol; /* 430069: 0x7074C */
extern const uint8 c_vls_afl_eol; /* 430069: 0x70D97 */
extern const uint8 c_vls_afr_eol; /* 430069: 0x70D9B */

void vls_eol_rich_lean_test_step(void) /* 430069: 0x38BA6 */
{
    switch (vls_eol_test_state) {
    case 0:
        vls_eol_test_cycle = 0;
        vls_eol_maf_integral.w = 0;
        ds2_act_thr_state = 1;
        vls_eol_test_state = 1;
        break;
    case 1:
        vls_eol_test_cycle++;
        vls_eol_ti_factor_1 = (uint8)((c_ti_fac_vls_afr_eol >> 9) - 0x40) + 0x80;
        vls_eol_ti_factor_2 = (uint8)((c_ti_fac_vls_afl_eol >> 9) - 0x40) + 0x80;
        ee_cp_fault_flag_set(2);
        vls_eol_test_state = 2;
        break;
    case 2:
        vls_eol_maf_integral.w = add_u16_sat(vls_eol_maf_integral.w, maf_kgh >> 2);
        if (vls_eol_maf_integral.w >= c_maf_int_min_vls_eol) {
            vls_up_afr_1_eol = vls_up_1;
            vls_down_afr_1_eol = vls_down_1;
            vls_up_afl_2_eol = vls_up_2;
            vls_down_afl_2_eol = vls_down_2;
            vls_eol_maf_integral.w = 0;
            vls_eol_test_state = 3;
        }
        break;
    case 3:
        vls_eol_ti_factor_2 = (uint8)((c_ti_fac_vls_afr_eol >> 9) - 0x40) + 0x80;
        vls_eol_ti_factor_1 = (uint8)((c_ti_fac_vls_afl_eol >> 9) - 0x40) + 0x80;
        ee_cp_fault_flag_set(2);
        vls_eol_test_state = 4;
        break;
    case 4:
        vls_eol_maf_integral.w = add_u16_sat(vls_eol_maf_integral.w, maf_kgh >> 2);
        if (vls_eol_maf_integral.w >= c_maf_int_min_vls_eol) {
            vls_up_afr_2_eol = vls_up_2;
            vls_down_afr_2_eol = vls_down_2;
            vls_up_afl_1_eol = vls_up_1;
            vls_down_afl_1_eol = vls_down_1;
            vls_eol_maf_integral.w = 0;
            if (vls_eol_test_cycle < 2) {
                if ((vls_down_afr_1_eol < c_vls_afr_eol && vls_down_afr_1_eol > c_vls_afl_eol) || (vls_down_afr_2_eol < c_vls_afr_eol && vls_down_afr_2_eol > c_vls_afl_eol)
                    || (vls_down_afl_1_eol < c_vls_afr_eol && vls_down_afl_1_eol > c_vls_afl_eol) || (vls_down_afl_2_eol < c_vls_afr_eol && vls_down_afl_2_eol > c_vls_afl_eol)) {
                    ds2_act_thr_state = 2;
                    vls_eol_test_state = 1;
                } else
                    vls_eol_test_state = 5;
            } else
                vls_eol_test_state = 5;
        }
        break;
    case 5:
        if (vls_up_afr_1_eol > c_vls_afr_eol && vls_up_afr_2_eol > c_vls_afr_eol && vls_down_afr_1_eol > c_vls_afr_eol && vls_down_afr_2_eol > c_vls_afr_eol
            && vls_up_afl_1_eol < c_vls_afl_eol && vls_up_afl_2_eol < c_vls_afl_eol && vls_down_afl_1_eol < c_vls_afl_eol && vls_down_afl_2_eol < c_vls_afl_eol)
            ds2_act_thr_state = 0x10;
        else if (vls_up_afr_1_eol < c_vls_afr_eol && vls_up_afr_2_eol < c_vls_afr_eol && vls_down_afr_1_eol > c_vls_afr_eol && vls_down_afr_2_eol > c_vls_afr_eol
            && vls_up_afl_1_eol > c_vls_afl_eol && vls_up_afl_2_eol > c_vls_afl_eol && vls_down_afl_1_eol < c_vls_afl_eol && vls_down_afl_2_eol < c_vls_afl_eol)
            ds2_act_thr_state = 0x11;
        else if (vls_up_afr_1_eol > c_vls_afr_eol && vls_up_afr_2_eol > c_vls_afr_eol && vls_down_afr_1_eol < c_vls_afr_eol && vls_down_afr_2_eol < c_vls_afr_eol
            && vls_up_afl_1_eol < c_vls_afl_eol && vls_up_afl_2_eol < c_vls_afl_eol && vls_down_afl_1_eol > c_vls_afl_eol && vls_down_afl_2_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x12;
        else if (vls_up_afr_1_eol < c_vls_afr_eol && vls_up_afr_2_eol < c_vls_afr_eol && vls_down_afr_1_eol < c_vls_afr_eol && vls_down_afr_2_eol < c_vls_afr_eol
            && vls_up_afl_1_eol > c_vls_afl_eol && vls_up_afl_2_eol > c_vls_afl_eol && vls_down_afl_1_eol > c_vls_afl_eol && vls_down_afl_2_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x13;
        else if (vls_up_afr_1_eol < c_vls_afr_eol || vls_up_afl_1_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x14;
        else if (vls_up_afr_2_eol < c_vls_afr_eol || vls_up_afl_2_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x15;
        else if (vls_down_afr_1_eol < c_vls_afr_eol || vls_down_afl_1_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x16;
        else if (vls_down_afr_2_eol < c_vls_afr_eol || vls_down_afl_2_eol > c_vls_afl_eol)
            ds2_act_thr_state = 0x17;
        else
            ds2_act_thr_state = 0x18;
        vls_eol_test_state = 0;
        ds2_act_etc_state = 2;
        vls_eol_ti_factor_1 = 0x80;
        vls_eol_ti_factor_2 = 0x80;
        v40133_mask_clr(2);
        break;
    }
}

void lam_bank_d4c_bit3_latch(void) /* 430069: 0x3C552 */
{
    BANK_B(0).state_down_diag &= 0xEF;
    BANK_B(0).state_down_diag |= 0x08;
    BANK_B(0).vls_cat_tran_puc = BANK_B(0).vls_down_prev_diag;
    BANK_B(1).state_down_diag &= 0xEF;
    BANK_B(1).state_down_diag |= 0x08;
    BANK_B(1).vls_cat_tran_puc = BANK_B(1).vls_down_prev_diag;
    maf_int_down_puc = 0;
}

void lam_bank_d4c_bit4_latch(void) /* 430069: 0x3C584 */
{
    BANK_B(0).state_down_diag &= 0xF7;
    BANK_B(0).state_down_diag |= 0x10;
    BANK_B(0).vls_cat_end_puc = BANK_B(0).vls_down_prev_diag;
    BANK_B(1).state_down_diag &= 0xF7;
    BANK_B(1).state_down_diag |= 0x10;
    BANK_B(1).vls_cat_end_puc = BANK_B(1).vls_down_prev_diag;
    maf_int_down_puc_post = 0;
}

/* lam_postcat_trim_update: 430069 0x3C5BA-0x3D327; 430037 f37_3E7BE 0x3E7BE-0x3EF6F */
#if SW_GEN >= 430055
#define TCOMIN t_tco_min
#else
extern uint8 v37_40428;
#define TCOMIN v37_40428
#endif
extern volatile uint16 v_4100E, v_40FFC, v_4100C, v_4100A;  /* volatile: stock reloads these words instead of reusing a cached register copy */
extern uint16 pvs; /* 430069: 0xE34A */
extern const uint8 c_t_pvs_fac_cs; /* 430069: 0x70CB7 */
extern const uint8 c_t_pvs_fac_cs_ssg; /* 430069: 0x70CB8 */
extern const uint8 c_t_pvs_fac_shift; /* 430069: 0x70CB9 */
extern const uint8 c_t_pvs_fac_shift_ssg; /* 430069: 0x70CBA */
extern bit b_FD44_8;
extern const uint16 c_pvs_cor_bol_at; /* 430069: 0x707F0 */
extern const uint16 c_pvs_av_bol_at; /* 430069: 0x707DC */
extern const uint16 c_pvs_av_tol_at; /* 430069: 0x707EA */
extern const uint16 c_pvs_cor_bol_ssg; /* 430069: 0x707F4 */
extern const uint16 c_pvs_av_bol_ssg; /* 430069: 0x707E0 */
extern const uint16 c_pvs_av_tol_ssg; /* 430069: 0x707EE */
extern const uint16 c_pvs_cor_bol_mt; /* 430069: 0x707F2 */
extern const uint16 c_pvs_av_bol_mt; /* 430069: 0x707DE */
extern const uint16 c_pvs_av_tol_mt; /* 430069: 0x707EC */
extern uint16 v_4101E, v_41018, v_4101A, v_4101C;
extern uint8 pvs_fac_gen; /* 430069: 0x40416 */
extern uint8 pvs_fac_cor; /* 430069: 0x40413 */
extern uint8 pvs_fac_cs; /* 430069: 0x40415 */
extern uint8 pvs_fac_shift; /* 430069: 0x40414 */
extern uint8 v_40417;
extern const uint16 c_vs_max_pvs_fac_ssg; /* 430069: 0x70A24 */
extern const uint16 c_vs_max_pvs_fac; /* 430069: 0x70A22 */
extern const uint16 c_pvs_grd_gen_ssg; /* 430069: 0x707FC */
extern const uint16 c_pvs_grd_gen; /* 430069: 0x707FA */
extern bit b_FD44_12;
extern uint8 v_4040C, v_4040E, v_4040F, v_40411, v_40412, v_40410;
extern const uint8 c_70D19, c_70DEC, c_70D11;
extern uint16 pvs_dif; /* 430069: 0x41004 */
extern uint16 x_E354, x_E34E, x_E350, x_E352, v_41028, v_4102A, v_41026, v_41024, v_41002;
extern volatile uint16 pvs_cor; /* 430069: 0x40FF6 */  /* volatile: stock reloads these words instead of reusing a cached register copy */
extern const uint16 c_thr_is_hys; /* 430069: 0x70948 */
extern const uint16 c_70810, c_7080E;
extern bit b_FD44_9, b_FD44_7;
extern uint8 v_40FFF;
extern const uint8 lc_dhp_ltc; /* 430069: 0x70E00 */
extern volatile uint16 pvs_driv; /* 430069: 0x40FF0 */  /* volatile: stock reloads these words instead of reusing a cached register copy */
extern sint16 pvs_av_grd; /* 430069: 0x4102C */
extern uint16 pvs_driv_max; /* 430069: 0x40FFE */
extern uint16 v_41020, v_41022;
extern volatile uint16 v_41000;  /* volatile: stock reloads these words instead of reusing a cached register copy */
extern const uint16 c_pvs_av_grd_max_rpl; /* 430069: 0x707E2 */
extern const uint16 c_pvs_cor_max_rpl; /* 430069: 0x707F6 */
extern const uint16 c_t_dly_pvs_cor_rpl; /* 430069: 0x70890 */

extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint16 tab_dmap_bw_u16(uint16 t, uint16 x, uint16 y);
extern sint16 mul_s8_q8_sat(sint16 a, uint16 b);
extern sint16 add_s16_sat(uint16 a, uint16 b);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern sint16 mul_s16_shr12_sat(sint16 a, uint16 b);
extern void thr_adapt_airflow_step(void);

#if SW_VARIANT_70
#define TB(x) ((const uint8 *)((x) + 0x2B0))
#define TW(x) ((const uint16 *)((x) + 0x2B0))
#define T16(x) ((uint16)((x) + 0x2B0))
#else
#if SW_GEN >= 430064 && SW_GEN < 430066
#define TB(x) ((const uint8 *)((x) - 0x78))
#define TW(x) ((const uint16 *)((x) - 0x78))
#define T16(x) ((uint16)((x) - 0x78))
#elif SW_GEN >= 430055 && SW_GEN < 430064
#define TB(x) ((const uint8 *)((x) - 0xA4))
#define TW(x) ((const uint16 *)((x) - 0xA4))
#define T16(x) ((uint16)((x) - 0xA4))
#else
#define TB(x) ((const uint8 *)(x))
#define TW(x) ((const uint16 *)(x))
#define T16(x) ((uint16)(x))
#endif
#endif


void lam_postcat_trim_update(void) /* 430069: 0x3C5BA */
{
#if SW_GEN >= 430064
    sint16 trim;
#endif
#if SW_GEN >= 430055
    uint16 rate;
#endif
    uint16 mapv;
    uint16 prev;
#if SW_GEN >= 430064
    auto sint16 tmp9;
#else
    sint16 tmp9;
#endif

    b_FD44_1 = 1;
    pvs_history_3 = pvs_history_2;
    pvs_history_2 = pvs_history_1;
    pvs_history_1 = pvs_history_0;
    pvs_history_0 = pvs;
    prev = pvs_max;
#if SW_GEN >= 430055
    if (cfg_trans_smg) {
        v_41014 = mul_u16_shrn_sat(c_t_pvs_fac_cs_ssg, 100, 0);
        v_41016 = mul_u16_shrn_sat(c_t_pvs_fac_shift_ssg, 100, 0);
    } else {
#endif
        v_41014 = mul_u16_shrn_sat(c_t_pvs_fac_cs, 100, 0);
        v_41016 = mul_u16_shrn_sat(c_t_pvs_fac_shift, 100, 0);
#if SW_GEN >= 430055
    }
#endif
    if (cfg_trans_auto) {
        v_4101E = c_pvs_cor_bol_at;
        pvs_fac_gen = tab_dmap_ww_u8(TB(DTAB_4D0C), vs_filt_u16, n_vs_cru);
        v_41018 = c_pvs_av_bol_at;
        v_4101A = c_pvs_av_tol_at;
        v_4101C = c_pvs_av_tol_at - c_pvs_av_bol_at;
        v_40417 = 6;
#if SW_GEN >= 430055
    } else if (cfg_trans_smg) {
        v_4101E = c_pvs_cor_bol_ssg;
        pvs_fac_gen = tab_dmap_ww_u8(TB(0x4E14), vs_filt_u16, n_vs_cru);
        v_41018 = c_pvs_av_bol_ssg;
        v_4101A = c_pvs_av_tol_ssg;
        v_4101C = c_pvs_av_tol_ssg - c_pvs_av_bol_ssg;
        if (lv_err_cs) {
            v_40417 = 6;
        } else if (v_40417 != 5) {
            if (flag_clutch_pressed) {
                b_FD44_8 = flag_clutch_pressed;
                if (vs_filt_u16 >= c_vs_max_pvs_fac_ssg) {
                    if (v_40417 == 1 || v_40417 == 7)
                        v_40417 = 7;
                    else
                        v_40417 = 2;
                } else {
                    v_40417 = 1;
                }
            } else if (b_FD44_8) {
                if (v_40417 == 7 || v_40417 == 3) {
                    v_40417 = 3;
                } else if (vs_filt_u16 >= c_vs_max_pvs_fac_ssg) {
                    v_40417 = 4;
                } else {
                    v_40417 = 3;
                }
            } else {
                v_40417 = 6;
            }
        }
#endif
    } else {
        v_4101E = c_pvs_cor_bol_mt;
        pvs_fac_gen = tab_dmap_ww_u8(TB(DTAB_4D18), vs_filt_u16, n_vs_cru);
        v_41018 = c_pvs_av_bol_mt;
        v_4101A = c_pvs_av_tol_mt;
        v_4101C = c_pvs_av_tol_mt - c_pvs_av_bol_mt;
        if (lv_err_cs) {
            v_40417 = 6;
        } else if (v_40417 != 5) {
            if (flag_clutch_pressed) {
                b_FD44_8 = flag_clutch_pressed;
                if (vs_filt_u16 >= c_vs_max_pvs_fac) {
                    if (v_40417 == 1 || v_40417 == 7)
                        v_40417 = 7;
                    else
                        v_40417 = 2;
                } else {
                    v_40417 = 1;
                }
            } else if (b_FD44_8) {
                if (v_40417 == 7 || v_40417 == 3) {
                    v_40417 = 3;
                } else if (vs_filt_u16 >= c_vs_max_pvs_fac) {
                    v_40417 = 4;
                } else {
                    v_40417 = 3;
                }
            } else {
                v_40417 = 6;
            }
        }
    }
#if SW_GEN >= 430055
    if (cfg_trans_smg) {
        if (pvs_grd > c_pvs_grd_gen_ssg && v_40417 != 1 && v_40417 != 3)
            v_40417 = 5;
        if (v_40417 == 4 || v_40417 == 3) {
            if (x_vol_u16_E0FE > v_4101A) {
                pvs_fac_cor = 0xFF;
            } else if (x_vol_u16_E0FE < v_41018) {
                pvs_fac_cor = pvs_fac_gen;
            } else {
                pvs_fac_cor = (uint8)(mulfrac_u16(div_frac_u16_sat(sub_u16_sat(x_vol_u16_E0FE, v_41018), v_4101C), (uint16)sub_u8_sat(0xFF, pvs_fac_gen) << 8) >> 8);
                pvs_fac_cor = add_u8_sat(pvs_fac_cor, pvs_fac_gen);
            }
        }
        if (opst_idle || opst_overrun) {
            if (v_40417 == 5)
                v_40417 = 6;
        }
    } else {
#endif
        if (pvs_grd > THR_AD_LIMIT && v_40417 != 1 && v_40417 != 3)
            v_40417 = 5;
        if (v_40417 == 4 || v_40417 == 3) {
            if (x_vol_u16_E0FE > v_4101A) {
                pvs_fac_cor = 0xFF;
            } else if (x_vol_u16_E0FE < v_41018) {
                pvs_fac_cor = pvs_fac_gen;
            } else {
                pvs_fac_cor = (uint8)(mulfrac_u16(div_frac_u16_sat(sub_u16_sat(x_vol_u16_E0FE, v_41018), v_4101C), (uint16)sub_u8_sat(0xFF, pvs_fac_gen) << 8) >> 8);
                pvs_fac_cor = add_u8_sat(pvs_fac_cor, pvs_fac_gen);
            }
        }
        if (opst_idle || opst_overrun) {
            if (v_40417 == 5)
                v_40417 = 6;
        }
#if SW_GEN >= 430055
    }
#endif
    switch (v_40417) {
    case 1:
    case 7:
#if SW_GEN >= 430055
        if (cfg_trans_smg)
            pvs_fac_cs = tab_dmap_ww_u8(TB(0x4E2C), idle_rpm_err - 0x8000, x_vol_u16_E0FE);
        else
#endif
            pvs_fac_cs = tab_dmap_ww_u8(TB(DTAB_4CF4), idle_rpm_err - 0x8000, x_vol_u16_E0FE);
        pvs_fac_cor = pvs_fac_cs;
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), (uint16)pvs_fac_cor << 8));
        v_41010 = 0;
        break;
    case 2:
#if SW_GEN >= 430055
        if (cfg_trans_smg)
            pvs_fac_shift = tab_dmap_ww_u8(TB(0x4E20), vs_filt_u16, x_vol_u16_E0FE);
        else
#endif
            pvs_fac_shift = tab_dmap_ww_u8(TB(DTAB_4D00), vs_filt_u16, x_vol_u16_E0FE);
        pvs_fac_cor = pvs_fac_shift;
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), (uint16)pvs_fac_cor << 8));
        v_41012 = 0;
        break;
    case 3:
#if SW_GEN >= 430055
        if (cfg_trans_smg)
            pvs_fac_cs = tab_dmap_ww_u8(TB(0x4E2C), idle_rpm_err - 0x8000, x_vol_u16_E0FE);
        else
#endif
            pvs_fac_cs = tab_dmap_ww_u8(TB(DTAB_4CF4), idle_rpm_err - 0x8000, x_vol_u16_E0FE);
        if (v_41010 == v_41014) {
            b_FD44_8 = 0;
            v_40417 = 6;
            v_41010 = 0;
            break;
        }
        v_41010++;
        pvs_fac_cor = (uint8)((add_s32_sat((sint32)(sint16)pvs_fac_cs << 12,
            mul_s16_u16_s32(div_frac_s16_sat(sub_u16_s16_sat(pvs_fac_cor, pvs_fac_cs), v_41014 << 4), v_41010)) >> 12));
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), (uint16)pvs_fac_cor << 8));
        break;
    case 4:
#if SW_GEN >= 430055
        if (cfg_trans_smg)
            pvs_fac_shift = tab_dmap_ww_u8(TB(0x4E20), vs_filt_u16, x_vol_u16_E0FE);
        else
#endif
            pvs_fac_shift = tab_dmap_ww_u8(TB(DTAB_4D00), vs_filt_u16, x_vol_u16_E0FE);
        if (v_41012 == v_41016) {
            b_FD44_8 = 0;
            v_40417 = 6;
            v_41012 = 0;
            break;
        }
        v_41012++;
        pvs_fac_cor = (uint8)((add_s32_sat((sint32)(sint16)pvs_fac_shift << 12,
            mul_s16_u16_s32(div_frac_s16_sat(sub_u16_s16_sat(pvs_fac_cor, pvs_fac_shift), v_41016 << 4), v_41012)) >> 12));
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), (uint16)pvs_fac_cor << 8));
        break;
    case 6:
        if (x_vol_u16_E0FE > v_4101A) {
            pvs_fac_cor = 0xFF;
        } else if (x_vol_u16_E0FE < v_41018) {
            pvs_fac_cor = pvs_fac_gen;
        } else {
            pvs_fac_cor = (uint8)(mulfrac_u16(div_frac_u16_sat(sub_u16_sat(x_vol_u16_E0FE, v_41018), v_4101C), (uint16)sub_u8_sat(0xFF, pvs_fac_gen) << 8) >> 8);
                pvs_fac_cor = add_u8_sat(pvs_fac_cor, pvs_fac_gen);
        }
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), (uint16)pvs_fac_cor << 8));
        break;
    case 5:
        b_FD44_8 = 0;
        pvs_fac_cor = 0xFF;
        pvs_av_cor = add_u16_sat(v_4101E, mulfrac_u16(sub_u16_sat(x_vol_u16_E0FE, v_4101E), 0xFF00));
        break;
    }
    if (x_vol_u16_E0FE <= v_4101E)
        pvs_av_cor = x_vol_u16_E0FE;
#if SW_GEN >= 430064
    if (!opst_stop && !opst_start) {
        if (!b_FD44_5) {
            if (vanos_in_timer_done) {
                b_FD44_12 = 1;
            } else if (b_FD44_12) {
                b_FD44_5 = 1;
                b_FD44_12 = 0;
            } else if (flag_iga_overrun_act) {
                b_FD44_12 = 1;
            } else if (b_FD44_12) {
                b_FD44_5 = 1;
                b_FD44_12 = 0;
            } else if (lv_ch_act_iga) {
                b_FD44_12 = 1;
            } else if (b_FD44_12) {
                b_FD44_5 = 1;
                b_FD44_12 = 0;
            } else if (lv_ch_2_iga) {
                b_FD44_12 = 1;
            } else if (b_FD44_12) {
                b_FD44_5 = 1;
                b_FD44_12 = 0;
            } else {
                b_FD44_12 = 0;
            }
        }
        if (tco_st < c_70D19) {
            if (!b_FD44_5) {
                if (!vanos_in_timer_done && !flag_iga_overrun_act && !lv_ch_act_iga && !lv_ch_2_iga) {
                    b_FD44_4 = 1;
                } else {
                    b_FD44_4 = 0;
                }
            } else {
                b_FD44_4 = 1;
            }
        } else {
            b_FD44_4 = 1;
        }
    }
    if (!cfg_trans_auto && !cfg_trans_smg && opst_part_load && flag_clutch_pressed && !lv_err_cs && vehicle_speed_u8 < c_70DEC && tco > c_70D11 && b_FD44_4) {
        v_4040C = tab_dmap_ww_u8(TB(0x4E38), n_engine, x_vol_u16_E0FE);
        x_E354 = tab_dmap_bb_u16(T16(0x4E50), (uint8)(eng_rpm_accel + 0x80), v_4040C);
        v_4040E = clamp_s16((sint16)(v_4040C + x_E354 - 0xFF), 0, 0xFF);
        v_4040D = v_4040C;
    } else {
        v_4040D = 0;
        v_4040E = 0xFF;
    }
    x_E34E = tab_dmap_bw_u16(T16(0x4E44), v_4040E, n_engine);
    v_4040F = tab_dmap_wb_u8(TB(0x4E5C), n_engine, v_4040E);
    v_40411 = tab_dmap_wb_u8(TB(0x4E74), amp_mes, v_4040E);
    v_40412 = tab_dmap_bb_u8(TB(0x4E68), toil, v_4040E);
    v_40410 = mul_s8_q8_sat((sint8)(v_40411 - 0x80), (uint16)v_4040F << 1) + 0x80;
    trim = add_s16_sat((sint8)(v_40410 - 0x80), (sint8)(v_40412 - 0x80));
    x_E350 = add_u16_s16_sat(x_E34E, trim << 5);
    rate = x_E350 > x_E352 ? c_70810 : c_7080E;
    x_E352 = slew_u16(x_E350, x_E352, rate);
    pvs_av_cor = add_u16_sat(pvs_av_cor, x_E352);
#endif

    v_4102A = v_41028;
    v_41028 = v_41026;
    v_41026 = v_41024;
    v_41024 = x_vol_u16_E0FE;
    pvs_av_grd = sub_u16_s16_sat(x_vol_u16_E0FE, v_4102A);
    if (lv_cru_vlimit_act) {
        if (cruise_active_latch || cruise_pid_out < pvs_av_cor)
            pvs_max = cruise_pid_out;
        else
            pvs_max = pvs_av_cor;
    } else {
        if (cruise_pid_out > pvs_av_cor)
            pvs_max = cruise_pid_out;
        else
            pvs_max = pvs_av_cor;
    }
    if (pvs_max >= c_thr_is) {
        lv_ct = 0;
    } else if (sub_u16_sat(c_thr_is, c_thr_is_hys) >= pvs_max) {
        lv_ct = 1;
    }
    pvs_dif = sub_u16_s16_sat(pvs_max, prev);
    tab_axis_x_u16(ldpm_pvs_max_1, pvs_max);
    tab_axis_y_u8(ldpm_n_32_25, n_32);
    mapv = tab_map_u8(ip_pvs_dif_cr_neg__pvs_max__n);
    v_41002 = mulfrac_s16(v_41002, -((uint16)mapv << 7));
    tmp9 = mul_s16_shr12_sat(pvs_dif, mulfrac_u16((uint16)tab_map_u8(ip_pvs_dif_neg_fac__pvs_max__n) << 8, (uint16)(uint8)mapv << 7));
    v_41002 = add_s16_sat(v_41002, tmp9);
    if (v_41002 == 0x8000)
        v_41002 = v_41002 + 1;
    pvs_cor = add_u16_s16_sat(pvs_max, -v_41002);
#if SW_GEN >= 430055
    if ((lc_dhp_ltc != 0 && flag_clutch_pressed && (opst_overrun || opst_puc)) ||
        ((sint16)pvs_dif >= 0 && pvs_max >= pvs_cor)) {
#else
    if ((sint16)pvs_dif >= 0 && pvs_max >= pvs_cor) {
#endif
        pvs_cor = pvs_max;
        v_41002 = 0;
    }
    if (v_41020 >= 1)
        v_41020--;
    else
        v_41020 = 0;
    if (b_FD44_9) {
#if SW_GEN >= 430055
        switch (gear_req_ltc) {
        case 0:
            mapv = tab_dmap_ww_u16(TW(0x4D84), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4DCC), n_engine, pvs_cor);
            break;
        case 2:
            mapv = tab_dmap_ww_u16(TW(0x4D9C), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4DE4), n_engine, pvs_cor);
            break;
        case 3:
            mapv = tab_dmap_ww_u16(TW(0x4DA8), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4DF0), n_engine, pvs_cor);
            break;
        case 4:
            mapv = tab_dmap_ww_u16(TW(0x4DB4), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4DFC), n_engine, pvs_cor);
            break;
        case 5:
            mapv = tab_dmap_ww_u16(TW(0x4DC0), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4E08), n_engine, pvs_cor);
            break;
        default:
            mapv = tab_dmap_ww_u16(TW(0x4D90), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4DD8), n_engine, pvs_cor);
            break;
        }
#else
        mapv = tab_dmap_bw_u16(0x4AE4, TCOMIN, pvs_cor);
#endif
        if (mapv < v_41022) {
            v_41020 = sub_u16_sat(mapv, sub_u16_sat(v_41022, v_41020));
            v_41022 = mapv;
        }
#if SW_GEN >= 430055
        pvs_cor_rpl = slew_u16(pvs_cor, pvs_cor_rpl, rate);
#else
        pvs_cor_rpl = slew_u16(pvs_cor, pvs_cor_rpl, tab_dmap_bw_u16(0x4AF0, TCOMIN, pvs_cor));
#endif
        if (v_41020 == 0 || (sint16)c_pvs_av_grd_max_rpl < (sint16)pvs_av_grd || pvs_cor_rpl >= pvs_cor) {
            b_FD44_9 = 0;
            v_41020 = c_t_dly_pvs_cor_rpl;
            pvs_cor_rpl = pvs_cor;
        }
    } else {
#if SW_GEN >= 430055
        switch (gear_req_ltc) {
        case 0:
            mapv = tab_dmap_ww_u16(TW(0x4D84), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D3C), n_engine, pvs_cor);
            break;
        case 2:
            mapv = tab_dmap_ww_u16(TW(0x4D9C), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D54), n_engine, pvs_cor);
            break;
        case 3:
            mapv = tab_dmap_ww_u16(TW(0x4DA8), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D60), n_engine, pvs_cor);
            break;
        case 4:
            mapv = tab_dmap_ww_u16(TW(0x4DB4), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D6C), n_engine, pvs_cor);
            break;
        case 5:
            mapv = tab_dmap_ww_u16(TW(0x4DC0), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D78), n_engine, pvs_cor);
            break;
        default:
            mapv = tab_dmap_ww_u16(TW(0x4D90), n_engine, pvs_cor);
            rate = tab_dmap_ww_u16(TW(0x4D48), n_engine, pvs_cor);
            break;
        }
#endif
#if SW_GEN >= 430055
        if (pvs_av_grd > 0 && (sint16)c_pvs_av_grd_max_rpl >= pvs_av_grd && !flag_clutch_pressed && rate < pvs_cor && pvs_cor <= c_pvs_cor_max_rpl && v_41020 == 0) {
            b_FD44_9 = 1;
            v_41020 = mapv;
            v_41022 = v_41020;
        }
#else
        if (pvs_av_grd > 0 && (sint16)c_pvs_av_grd_max_rpl >= pvs_av_grd && !flag_clutch_pressed) {
            if (tab_dmap_bw_u16(0x4AD8, TCOMIN, pvs_cor) < pvs_cor && pvs_cor <= c_pvs_cor_max_rpl && v_41020 == 0) {
                b_FD44_9 = 1;
                v_41020 = tab_dmap_bw_u16(0x4AE4, TCOMIN, pvs_cor);
                v_41022 = v_41020;
            }
        }
#endif
        pvs_cor_rpl = pvs_cor;
    }
    pvs_driv = add_u16_sat(pvs_cor_rpl, pvs_isa);
    if (b_FD44_7 && v_41000 > pvs_driv)
        pvs_driv_max = v_41000;
    else
        pvs_driv_max = pvs_driv;
    if (((tq_limit_mode == 1 || tq_limit_mode == 3 || tq_limit_mode == 4) && pvs_tqi < pvs_driv_max) ||
#if SW_GEN >= 430055
        (tq_limit_mode == 2 && pvs_tqi > pvs_driv_max) || tq_limit_mode == 5) {
#else
        (tq_limit_mode == 2 && pvs_tqi > pvs_driv_max)) {
#endif
        pvs = pvs_tqi;
    } else if (b_FD0A_3 && v_40FFF > pvs_hi) {
        pvs = slew_u16(pvs_driv_max, pvs, tab_dcurve_w_u16(DTAB_4D34, pvs_driv_max));
    } else {
        pvs = pvs_driv_max;
        b_FD0A_3 = 0;
    }
    thr = pvs_hi;
    thr_adapt_airflow_step();
}

void pvs_fac_shift_calc(void) /* 430069: 0x3D328; name inferred */
{
    thr = pvs_av_hi;
    pvs_history_3 = pvs_av_vol_u16;
    pvs_history_2 = pvs_av_vol_u16;
    pvs_history_1 = pvs_av_vol_u16;
    pvs_history_0 = pvs_av_vol_u16;
    lv_ct = 1;
#if SW_GEN >= 430055
    if (cfg_trans_smg) {
        v_41014 = mul_u16_shrn_sat(c_t_pvs_fac_cs_ssg, 100, 0);
        v_41016 = mul_u16_shrn_sat(c_t_pvs_fac_shift_ssg, 100, 0);
    } else {
        v_41014 = mul_u16_shrn_sat(c_t_pvs_fac_cs, 100, 0);
        v_41016 = mul_u16_shrn_sat(c_t_pvs_fac_shift, 100, 0);
    }
    v_41010 = 0;
    v_41012 = 0;
#else   /* no cfg_trans_smg variant in 430037 */
    v_41014 = mul_u16_shrn_sat(c_t_pvs_fac_cs, 100, 0);
    v_41010 = 0;
    v_41016 = mul_u16_shrn_sat(c_t_pvs_fac_shift, 100, 0);
    v_41012 = 0;
#endif
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* fmon_flt1210_reset_hook: fault-record handler (code 0x1210): clear the FD4C_0..6 / FD4A_9 flags and counters, reseed
   tia_diag_min/tia_diag_max from tia_st and v_40441/v_40442 from tco */
void fmon_flt1210_reset_hook(void) /* 430069: 0x4262A */
{
    b_FD4C_1 = 0;
    b_FD4C_0 = 0;
    flt_tia_plaus = 0;
#if SW_GEN >= 430069
    tia_plaus_idle_count = 0;
    tia_plaus_load_time = 0;
    tia_plaus_load_met = 0;
#else
    v_40441 = v_40442 = 0x40;
#endif
    b_FD4C_5 = 0;
    tia_plaus_idle_met = 0;
    tia_plaus_idle_time = 0;
    tia_plaus_speed_met = 0;
    tia_plaus_speed_time = 0;
    tia_diag_span_reached = 0;
    tia_diag_span = 0;
    tia_diag_max = tia_diag_min = tia_st;
#if SW_GEN >= 430069
    v_40441 = v_40442 = tco;
#endif
}

void fmon_v41246_flag_sync(void) /* 430069: 0x42668 */
{
    flagrec_load(v_41246);
    b_FDB2_9 = fmon_fault_active;
    b_FD4C_1 = 0;
    b_FD4C_0 = 0;
#if SW_GEN >= 430069
    v_40441 = v_40442 = tco;
    tia_diag_min = tia_diag_max = tia_st;
    tia_plaus_idle_count = 0;
    tia_plaus_load_time = 0;
    tia_plaus_load_met = 0;
#else
    v_40441 = v_40442 = 0x40;
#endif
    b_FD4C_5 = 0;
    tia_plaus_idle_met = 0;
    tia_plaus_idle_time = 0;
    tia_plaus_speed_met = 0;
    tia_plaus_speed_time = 0;
    tia_diag_span_reached = 0;
    tia_diag_span = 0;
}
#endif

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
void thr_clr_fd5e11_v404ab(void) /* 430069: 0x494AE */ { dmtl_run_inhibit = 0; ctr_t_dly_igk = 0; }
#endif

/* Level-2 mirrored byte counter: verify *a == ~*b, add step clamped to max, return 1 if reached. */
bit mon_l2_ctr_inc_check(uint8 *a, uint8 *b, uint16 add, uint16 max) /* 430069: 0x51C5C */
{
    uint16 v;
    uint8 sat;
    v = *a;
    if (*a != (uint8)~*b)
        COPY_CHECK_FAIL();
    v += add;
    if (v < max)
        sat = 0;
    else {
        v = max;
        sat = 1;
    }
    *a = v;
    *b = ~v;
    if (*a != (uint8)v)
        COPY_CHECK_FAIL();
    return sat != 0;
}

/* Level-2 mirrored byte counter: verify *p == ~*q and decrement toward zero. */
void mon_l2_ctr_dec_check(volatile uint8 *p, volatile uint8 *q) /* 430069: 0x51CA2 */
{
    uint8 c;
    c = *p;
    if (*p != (uint8)~*q) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (c != 0) {
        c--;
        *p = c;
        *q = ~c;
        if (*p != c) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
}

void pvs_ratio_mon(void) /* 430069: 0x52088, 430037: 0x52018 */
{
    uint16 b, a, e;
    uint8 c;
    x_E005 += 5;
    e = (uint16)lv_err_pvs_ratio_mon;
    if (lv_err_pvs_ratio_mon ^ !lv_err_pvs_ratio_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if ((uint8)~v_4000A != pv_av_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_err_pvs_mon ^ !lv_err_pvs_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_igk_mon) {
        a = mulfrac_u16(sub_u16_sat(ADC_VALUE(x_E532), c_v_pvs_is_thd_1_mon), c_v_pvs_slop_1_mon << 8);
        a = a < 0xFF ? a : 0xFF;
        v_4000D = a;
        b = mul_u16_shr8_sat_b(sub_u16_sat(ADC_VALUE(x_E52A), c_v_pvs_is_thd_2_mon), c_v_pvs_slop_2_mon << 1);
        b = b < 0xFF ? b : 0xFF;
        v_4000E = b;
        if (lv_pvs_ratio_err || (lv_pvs_err_1 | lv_pvs_err_2) || (lv_err_v_ref_1_mon | lv_err_v_ref_2_mon))
            e = 1;
        else {
            if (a < b)
                tab_axis_x_u8(ldp_pv_av_min__pvs_ratio_hys_mon, (uint8)a);
            else
                tab_axis_x_u8(ldp_pv_av_min__pvs_ratio_hys_mon, (uint8)b);
            if (absdiff_s16((uint8)a, (uint8)b) > tab_curve_u8(ip_pvs_ratio_hys_mon))
                e |= (uint16)mon_l2_ctr_inc_check(v_u8_arr_4000B, v_u8_arr_4000C, c_abc_inc_pvs_ratio_mon, c_abc_max_pvs_ratio_mon);
            else
                mon_l2_ctr_dec_check(v_u8_arr_4000B, v_u8_arr_4000C);
            if (e != 0) {
                lv_err_pvs_mon = 1;
                lv_err_pvs_mon_inv = 0;
                if (!lv_err_pvs_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        }
        if (e == 0)
            c = a;
        else if (lv_brake_mon)
            c = 0;
        else if (lv_pvs_err_2 | lv_err_v_ref_2_mon) {
            if (lv_pvs_err_1 | lv_err_v_ref_1_mon)
                c = 0;
            else
                c = (uint8)a < c_pvs_lih_max_mon ? a : c_pvs_lih_max_mon;
        } else if (lv_pvs_err_1 | lv_err_v_ref_1_mon)
            c = (uint8)b < c_pvs_lih_max_mon ? b : c_pvs_lih_max_mon;
        else if (a < b)
            c = (uint8)a < c_pvs_lih_max_mon ? a : c_pvs_lih_max_mon;
        else
            c = (uint8)b < c_pvs_lih_max_mon ? b : c_pvs_lih_max_mon;
        lv_err_pvs_ratio_mon = e != 0;
        lv_err_pvs_ratio_mon_inv = !nzw(e);
        if (lv_err_pvs_ratio_mon ^ nzw(e)) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        pv_av_mon = c;
        v_4000A = ~c;
        if (c != pv_av_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
    x_E005 = x_E005 << 1;
}


/* lam_postcat_active_fsm (430069: 0x38F34, 430037: 0x3BB5A): post-cat O2 sensor active check / trim state machine. */
extern uint16 v_40528, v_4052A, v_4052C, v_4052E, v_40550, v_40552, v_40554, v_40556;
extern uint16 maf_int_diag_afl; /* 430069: 0x40C24 */
extern uint16 maf_int_diag_afr; /* 430069: 0x40C26 */
extern uint16 t_ast; /* 430069: 0xE29E */
extern uint16 v_40C6E, v_40DDC;
extern uint8 v_40D13, v_40D14, v_40D15, v_40E81, v_40E82, v_40E83;
extern const uint16 c_maf_int_afl_max_diag; /* 430069: 0x7073A */
extern const uint16 c_maf_int_afr_max_diag; /* 430069: 0x7073C */
extern const uint16 c_maf_int_puc_vls_down; /* 430069: 0x7074E */
extern const uint16 c_maf_int_vls_down; /* 430069: 0x70754 */
extern const uint16 c_t_ast_vls_down_diag; /* 430069: 0x7084E */
extern const uint8 c_ti_vls_down_afl_diag; /* 430069: 0x70D3D */
extern const uint8 c_ti_vls_down_afr_diag; /* 430069: 0x70D3E */
extern const uint8 cal_c_vls_down_thd_afl_diag; /* 430069: 0x70DAC */
extern const uint8 c_vls_down_thd_afr_diag; /* 430069: 0x70DAD */
extern const uint8 c_70C38;
extern const uint8 c_6D08E[];
extern bit b_FDB2_3;
extern bit b_FDB6_0, b_FDB6_4, b_FDB6_5, b_FDB6_10;
extern bit b_FDBC_14, b_FDBC_15;
extern uint16 add_u16_sat(uint16 a, uint16 b);

#if SW_GEN >= 430055
#define ADD_MAF_38F34(a, b) add_u16_sat(a, b)
#else
#define ADD_MAF_38F34(a, b) add_u16_sat(a, b)
#endif

void lam_postcat_active_fsm(void) /* 430069: 0x38F34 */
{
    if (!flt_crank_sensor && !flt_crank_cam_sync && !b_FDB2_3 && !flt_tco_plaus && !flt_maf_sensor && !flag_vs_valid &&
        vanos_bank_a_state != 3 && !flt_tps_plaus &&
        !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6 && !flt_sa_valve_stage &&
        !b_FDC2_13 && !b_FDC2_15 && !flt_sa_flow_diag && !b_FDBC_14 &&
        !b_FDB4_9 && !flt_o2_heat_dn_b1 && !b_FDB6_0 && !flt_o2_up_b1_stuck && !flt_o2_dn_bank1 && !b_FDBC_15 &&
        !b_FDB4_11 && !flt_o2_heat_dn_b2 && !flt_o2_up_b2_diag && !b_FDB6_10 && !flt_o2_up_b2_stuck && !flt_o2_dn_bank2
#if SW_GEN >= 430064
        && vb_adc_raw > c_70C38
#endif
    ) {
        if (vls_down_1 < cal_c_vls_down_thd_afl_diag) {
            lv_vls_down_afl_1 = 1;
#if SW_GEN >= 430066
            v_40D13 = vls_down_1;
#endif
        } else if (vls_down_1 > c_vls_down_thd_afr_diag) {
            lv_vls_down_afr_1 = 1;
            v_40D14 = vls_down_1;
        } else {
            v_40D15 = vls_down_1;
        }

        if (eol_test_mode == 1) {
            lv_vls_down_afl_2 = 1;
            lv_vls_down_afr_2 = 1;
        } else if (vls_down_2 < cal_c_vls_down_thd_afl_diag) {
            lv_vls_down_afl_2 = 1;
#if SW_GEN >= 430066
            v_40E81 = vls_down_2;
#endif
        } else if (vls_down_2 > c_vls_down_thd_afr_diag) {
            lv_vls_down_afr_2 = 1;
            v_40E82 = vls_down_2;
        } else {
            v_40E83 = vls_down_2;
        }

        if (lv_vls_down_afl_1 && lv_vls_down_afl_2 && lv_vls_down_afr_1 && lv_vls_down_afr_2) {
            b_FD3C_12 = 1;
            maf_int_diag_afr = 0;
            maf_int_diag_afl = 0;
            vls_eol_ti_factor_1 = 0x80;
            vls_eol_ti_factor_2 = 0x80;
            v40133_mask_clr(1);
            FLT_REPORT(FLT_036, c_6D08E + 22 * FLT_036, lv_err_vls_down_act_chk_1)
            FLT_CLR(fault_bits_2, FLT_036);
#if SW_GEN >= 430066
            v_4052A = v_40D14;
            v_4052E = c_vls_down_thd_afr_diag;
            v_40528 = v_40D13;
            v_4052C = cal_c_vls_down_thd_afl_diag;
#else
            v_40528 = v_40D14;
            v_4052A = c_vls_down_thd_afr_diag;
#endif
            FLT_REPORT(FLT_037, c_6D08E + 22 * FLT_037, lv_err_vls_down_act_chk_2)
            FLT_CLR(fault_bits_2, FLT_037);
#if SW_GEN >= 430066
            v_40552 = v_40E82;
            v_40556 = c_vls_down_thd_afr_diag;
            v_40550 = v_40E81;
            v_40554 = cal_c_vls_down_thd_afl_diag;
#else
            v_40550 = v_40E82;
            v_40552 = c_vls_down_thd_afr_diag;
#endif
        } else {
            if (opst_puc) {
                if (!lv_vls_down_maf_int)
                    maf_int_vls_down = 0;
                if (!lv_vls_down_maf_int_puc) {
                    if (maf_int_puc_vls_down >= c_maf_int_puc_vls_down)
                        lv_vls_down_maf_int_puc = 1;
                    else
                        maf_int_puc_vls_down = ADD_MAF_38F34(maf_int_puc_vls_down, maf_kgh >> 2);
                }
            } else {
                if (!lv_vls_down_maf_int_puc)
                    maf_int_puc_vls_down = 0;
                if (!lv_vls_down_maf_int) {
                    if (maf_int_vls_down >= c_maf_int_vls_down)
                        lv_vls_down_maf_int = 1;
                    else if ((lam_state_1_bank_1 & 8) && (lam_state_1_bank_2 & 8))
                        maf_int_vls_down = ADD_MAF_38F34(maf_int_vls_down, maf_kgh >> 2);
                    else
                        maf_int_vls_down = 0;
                }
            }

            if (t_ast >= c_t_ast_vls_down_diag && lv_vls_down_maf_int && lv_vls_down_maf_int_puc) {
                switch (v_403DB) {
                case 0:
                    if (!opst_puc)
                        maf_int_diag_afl = ADD_MAF_38F34(maf_int_diag_afl, maf_kgh >> 2);
                    else
                        maf_int_diag_afl = 0;
                    if (!lv_vls_down_afl_1) {
                        vls_eol_ti_factor_1 = c_ti_vls_down_afl_diag;
                        ee_cp_fault_flag_set(1);
                    } else {
                        vls_eol_ti_factor_1 = 0x80;
                        v40133_mask_clr(1);
                    }
                    if (!lv_vls_down_afl_2) {
                        vls_eol_ti_factor_2 = c_ti_vls_down_afl_diag;
                        ee_cp_fault_flag_set(1);
                    } else {
                        vls_eol_ti_factor_2 = 0x80;
                        v40133_mask_clr(1);
                    }
                    if (lv_vls_down_afl_1 && lv_vls_down_afl_2) {
                        v_403DB = 1;
                    } else if (maf_int_diag_afl >= c_maf_int_afl_max_diag) {
                        if (!lv_vls_down_afl_1 && !lv_vls_down_afl_2)
                            v_403DB = 2;
                        else
                            v_403DB = 1;
                    }
                    break;
                case 1:
                    if (!opst_puc)
                        maf_int_diag_afr = ADD_MAF_38F34(maf_int_diag_afr, maf_kgh >> 2);
                    else
                        maf_int_diag_afr = 0;
                    if (!lv_vls_down_afr_1) {
                        vls_eol_ti_factor_1 = c_ti_vls_down_afr_diag;
                        ee_cp_fault_flag_set(1);
                    } else {
                        vls_eol_ti_factor_1 = 0x80;
                        v40133_mask_clr(1);
                    }
                    if (!lv_vls_down_afr_2) {
                        vls_eol_ti_factor_2 = c_ti_vls_down_afr_diag;
                        ee_cp_fault_flag_set(1);
                    } else {
                        vls_eol_ti_factor_2 = 0x80;
                        v40133_mask_clr(1);
                    }
                    if (lv_vls_down_afr_1 && lv_vls_down_afr_2) {
                        v_403DB = 2;
                    } else if (maf_int_diag_afr >= c_maf_int_afr_max_diag) {
                        v_403DB = 2;
                    }
                    break;
                case 2:
                    if (lv_vls_down_afr_1 && lv_vls_down_afl_1) {
                        FLT_REPORT(FLT_036, c_6D08E + 22 * FLT_036, lv_err_vls_down_act_chk_1)
                        FLT_CLR(fault_bits_2, FLT_036);
#if SW_GEN >= 430066
                        v_4052A = v_40D14;
                        v_4052E = c_vls_down_thd_afr_diag;
                        v_40528 = v_40D13;
                        v_4052C = cal_c_vls_down_thd_afl_diag;
#else
                        v_40528 = v_40D14;
                        v_4052A = c_vls_down_thd_afr_diag;
#endif
                    } else if (!lv_vls_down_afl_1) {
                        fmon_fault_type = 1;
                        FLT_REPORT(FLT_036, c_6D08E + 22 * FLT_036, lv_err_vls_down_act_chk_1)
#if SW_GEN >= 430066
                        v_40528 = v_40D15;
                        v_4052C = cal_c_vls_down_thd_afl_diag;
                        v_4052A = 0xFFFF;
                        v_4052E = c_vls_down_thd_afr_diag;
#else
                        v_40528 = v_40D15;
                        v_4052A = cal_c_vls_down_thd_afl_diag;
#endif
                    } else {
                        fmon_fault_type = 2;
                        FLT_REPORT(FLT_036, c_6D08E + 22 * FLT_036, lv_err_vls_down_act_chk_1)
#if SW_GEN >= 430066
                        v_4052A = v_40D15;
                        v_4052E = c_vls_down_thd_afr_diag;
                        v_40528 = 0;
                        v_4052C = cal_c_vls_down_thd_afl_diag;
#else
                        v_40528 = v_40D15;
                        v_4052A = c_vls_down_thd_afr_diag;
#endif
                    }

                    if (lv_vls_down_afr_2 && lv_vls_down_afl_2) {
                        FLT_REPORT(FLT_037, c_6D08E + 22 * FLT_037, lv_err_vls_down_act_chk_2)
                        FLT_CLR(fault_bits_2, FLT_037);
#if SW_GEN >= 430066
                        v_40552 = v_40E82;
                        v_40556 = c_vls_down_thd_afr_diag;
                        v_40550 = v_40E81;
                        v_40554 = cal_c_vls_down_thd_afl_diag;
#else
                        v_40550 = v_40E82;
                        v_40552 = c_vls_down_thd_afr_diag;
#endif
                    } else if (!lv_vls_down_afl_2) {
                        fmon_fault_type = 1;
                        FLT_REPORT(FLT_037, c_6D08E + 22 * FLT_037, lv_err_vls_down_act_chk_2)
#if SW_GEN >= 430066
                        v_40550 = v_40E83;
                        v_40554 = cal_c_vls_down_thd_afl_diag;
                        v_40552 = 0xFFFF;
                        v_40556 = c_vls_down_thd_afr_diag;
#else
                        v_40550 = v_40E83;
                        v_40552 = cal_c_vls_down_thd_afl_diag;
#endif
                    } else {
                        fmon_fault_type = 2;
                        FLT_REPORT(FLT_037, c_6D08E + 22 * FLT_037, lv_err_vls_down_act_chk_2)
#if SW_GEN >= 430066
                        v_40552 = v_40E83;
                        v_40556 = c_vls_down_thd_afr_diag;
                        v_40550 = 0;
                        v_40554 = cal_c_vls_down_thd_afl_diag;
#else
                        v_40550 = v_40E83;
                        v_40552 = c_vls_down_thd_afr_diag;
#endif
                    }

                    if (lv_vls_down_afl_1 && lv_vls_down_afl_2)
                        maf_int_diag_afl = 0;
                    if (lv_vls_down_afr_1 && lv_vls_down_afr_2)
                        maf_int_diag_afr = 0;
                    vls_eol_ti_factor_1 = 0x80;
                    vls_eol_ti_factor_2 = 0x80;
                    v40133_mask_clr(1);
                    b_FD3C_12 = 1;
                    break;
                }
            }
        }
    } else {
        v40133_mask_clr(1);
        vls_eol_ti_factor_1 = 0x80;
        vls_eol_ti_factor_2 = 0x80;
        if (!lv_vls_down_maf_int_puc)
            maf_int_puc_vls_down = 0;
        if (!lv_vls_down_maf_int)
            maf_int_vls_down = 0;
        maf_int_diag_afl = 0;
        maf_int_diag_afr = 0;
        v_403DB = 0;
    }
}


/** mon_l2_maf_error_check (037 f37_5283C): monitor-level plausibility of the two pedal-sensor channels (x_E536 / x_E534, 10-bit
   ADC, read as bytes >> 2) against their limits; computes the monitored load chain v_tps_1_mon..pq_turb_sys_mon, maf_add_isa_sub_diag_mon,
   maf_sub_mon and the limited value maf_sub_mmv_mon (complement-checked in v_404F8), and debounces the channel faults
   lv_err_maf_mon / lv_err_tps_mon through mon_l2_ctr_inc_check / mon_l2_ctr_dec_check.  Program-flow counter x_E005: +7, then doubled. */
extern uint8 v_tps_1_mon; /* 430069: 0x40057 */
extern uint8 v_tps_2_mon; /* 430069: 0x40058 */
extern uint8 maf_sub_tps_mon; /* 430069: 0x4005F */
extern uint8 tps_av_mon; /* 430069: 0x40060 */
extern uint8 tps_sum_av_mon; /* 430069: 0x40061 */
extern uint8 pq_turb_sys_mon; /* 430069: 0x40062 */
extern uint16 maf_add_isa_sub_diag_mon; /* 430069: 0x404FA */
extern uint16 maf_sub_mon; /* 430069: 0x404F6 */
extern uint16 fac_tqi_cor; /* 430069: 0xE05A */
extern const uint8 c_v_tps_ad_el_bol_1_mon; /* 430069: 0x71311 */
extern const uint8 c_v_tps_ad_el_bol_2_mon; /* 430069: 0x71312 */
extern const uint8 c_v_tps_max_mon; /* 430069: 0x71313 */
extern const uint8 c_v_tps_ratio_hys_mon; /* 430069: 0x71314 */
extern const uint8 c_n_min_maf_diag_mon; /* 430069: 0x712F5 */
extern const uint8 c_n_tps_min_diag_mon; /* 430069: 0x712F6 */
extern const uint8 c_abc_inc_maf_mon; /* 430069: 0x712DF */
extern const uint8 c_abc_inc_tps_ratio_mon; /* 430069: 0x712E3 */
extern const uint8 c_abc_max_maf_mon; /* 430069: 0x712E9 */
extern const uint8 c_abc_max_tps_ratio_mon; /* 430069: 0x712ED */
extern const uint16 c_fac_tqi_cor_max_mon; /* 430069: 0x712C8 */
extern const uint16 c_fac_tqi_cor_min_mon; /* 430069: 0x712CA */
extern const uint16 c_maf_sub_mmv_crlc_mon; /* 430069: 0x712CC */
extern const uint16 c_tps_slop_mon; /* 430069: 0x712D0 */
extern uint16 f_515C2(uint16 a, uint16 b, uint16 c), mul_u16_shr13_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern void tab_axis_y_u8(uint32 p, uint16 v);
extern uint8 tab_map_u8(uint32 p);

/* Level-2 safety monitor: check lv_err_maf_mon mirror pair and update x_E005. */
void mon_l2_maf_error_check(void) /* 430069: 0x52E70 */
{
    uint16 c, n;
    uint8 b, a;

    x_E005 += 7;
    if (lv_err_maf_mon ^ !lv_err_maf_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if ((uint8)~v_4005C != maf_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_err_tps_mon ^ !b_FDFE_0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_tqi_mon_act_mon) {
        v_tps_1_mon = a = sub_u16_sat((uint8)(ADC_VALUE(x_E536) >> 2),
                        (uint8)(v_tps_ad_el_bol_1 >> 2) > c_v_tps_ad_el_bol_1_mon ? c_v_tps_ad_el_bol_1_mon : (uint8)(v_tps_ad_el_bol_1 >> 2));
        v_tps_2_mon = b = sub_u16_sat((uint8)(v_tps_ad_el_bol_2 >> 2) < c_v_tps_ad_el_bol_2_mon ? c_v_tps_ad_el_bol_2_mon : (uint8)(v_tps_ad_el_bol_2 >> 2),
                        (uint8)(ADC_VALUE(x_E534) >> 2));
        if (flt_tps_ch2_latch) {
            if (flt_tps_ch1_latch)
                n = mul_u16_shr11_sat(c_v_tps_max_mon, c_tps_slop_mon);
            else
                n = mul_u16_shr11_sat(a, c_tps_slop_mon);
        } else if (flt_tps_ch1_latch)
            n = mul_u16_shr11_sat(b, c_tps_slop_mon);
        else if (lv_tps_ratio_err)
            n = mul_u16_shr11_sat((uint16)a < (uint16)b ? a : b, c_tps_slop_mon);
        else
            n = mul_u16_shr11_sat(((sint16)a + b) >> 1, c_tps_slop_mon);
        if (n <= 0xFF)
            tps_av_mon = n;
        else
            tps_av_mon = n = 0xFF;
        tab_axis_x_u8(ldp_n_32_mon__maf_sub_mon, mon_l2_rpm_cmp);
        tab_axis_y_u8(ldp_tps_av_mon__maf_sub_mon, (uint8)n);
        maf_sub_tps_mon = c = (uint16)tab_map_u8(ip_maf_sub_mon);
        tab_axis_x_u8(ldp_tps_av_mon__fac_tps_isa_mon, (uint8)n);
        tps_sum_av_mon = n = (uint16)add_u8_sat(div_frac_u16_sat(idle_tq_reserve >> 8, tab_curve_u8(ip_fac_tps_isa_mon) << 7) >> 8, (uint8)n);
        tab_axis_x_u8(ldp_n_32_mon__pq_main_col_tq, mon_l2_rpm_cmp);
        tab_axis_y_u8(ldp_tps_sum_av_mon__pq_main_col, (uint8)n);
        n = tab_map_u8(ip_pq_main_col_tq_mon);
        tab_axis_x_u16(ldp_isapwm__fac_pq_isa_mon, idle_tq_reserve);
        pq_turb_sys_mon = n = (uint16)div_frac_u8_sat(sub_u16_sat((tab_curve_u8(ip_fac_pq_isa_mon) << 1) + n, 0x100), tab_curve_u8(ip_fac_pq_isa_mon) << 1);
        tab_axis_x_u8(ldp_pq_turb_sys_mon__fac_pq_isa, (uint8)n);
        maf_add_isa_sub_diag_mon = n = muldiv_u16_sat(idle_tq_reserve, tab_curve_u16(ip_maf_max_isa_mon), mon_l2_rpm_cmp << 5);
        maf_sub_mon = n = mul_u16_shr13_sat(add_u16_sat(n, c << 8), f_515C2(fac_tqi_cor, c_fac_tqi_cor_min_mon, c_fac_tqi_cor_max_mon));
        if (absdiff_s16((uint8)(ADC_VALUE(x_E536) >> 2), (uint8)(0xFF - (uint8)(ADC_VALUE(x_E534) >> 2))) > c_v_tps_ratio_hys_mon
            && mon_l2_rpm_cmp > c_n_tps_min_diag_mon && !flt_tps_ch1_latch && !flt_tps_ch2_latch && !lv_tps_ratio_err) {
            if (mon_l2_ctr_inc_check((uint8 *)&abc_tps_ratio_mon, (uint8 *)&v_4005E, c_abc_inc_tps_ratio_mon, c_abc_max_tps_ratio_mon)) {
                lv_err_tps_mon = 1;
                b_FDFE_0 = 0;
                if (!lv_err_tps_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        } else
            mon_l2_ctr_dec_check((uint8 *)&abc_tps_ratio_mon, (uint8 *)&v_4005E);
        c = maf_sub_mmv_mon;
        if (~v_404F8 != maf_sub_mmv_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        a = maf_hi8;
        if (n > c)
            c = lerp_u16(c, n, c_maf_sub_mmv_crlc_mon);
        else
            c = n;
        tab_axis_x_u8(ldp_maf_sub__maf_sub_mmv_thd_mon, (uint8)(n >> 8));
        if (mon_l2_rpm_cmp > c_n_min_maf_diag_mon && a < sub_u8_sat((uint8)(c >> 8), tab_curve_u8(ip_maf_sub_mmv_thd_mon))) {
            if (mon_l2_ctr_inc_check((uint8 *)&abc_maf_mon, (uint8 *)&v_4005D, c_abc_inc_maf_mon, c_abc_max_maf_mon)) {
                lv_err_maf_mon = 1;
                lv_err_maf_mon_inv = 0;
                if (!lv_err_maf_mon) {
                    mon_l2_fault_latch = 1;
                    mon_l2_fault_latch_inv = 0;
                }
            }
        } else
            mon_l2_ctr_dec_check((uint8 *)&abc_maf_mon, (uint8 *)&v_4005D);
        maf_mon = a;
        v_4005C = ~a;
        if (a != maf_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        maf_sub_mmv_mon = c;
        v_404F8 = ~c;
        if (c != maf_sub_mmv_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    } else {
        maf_sub_mmv_mon = 0;
        v_404F8 = 0xFFFF;
        if (maf_sub_mmv_mon != 0) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
    x_E005 += x_E005;
}


extern const uint8 c_acr_diag_n_max; /* 430069: 0x70AF3 */
extern uint8 n_32; /* 430069: 0x4007F */

/* thr_idle_rpm_below_lim / thr_idle_or_overrun_below_lim - two related predicates: each is true while the monitored
 * byte is still below its calibrated threshold and the relevant enable bits are
 * set. Both programs build from this file. */
bit thr_idle_or_gear_cond_a(void) /* 430069: 0x1C8F8; name inferred */
{
    return (ecu_sys_state == 0 || ecu_sys_state == 5 || opst_idle) && n_32 < c_acr_diag_n_max;
}

bit thr_idle_or_gear_cond_b(void) /* 430069: 0x1C91E; name inferred */
{
    return (ecu_sys_state == 0 || ecu_sys_state == 5 || opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max;
}

bit thr_idle_rpm_below_lim(void) /* 430069: 0x1C948; name inferred */
{
    return opst_idle && n_32 < c_acr_diag_n_max;
}

bit thr_idle_or_overrun_below_lim(void) /* 430069: 0x1C95E; name inferred */
{
    return (opst_idle || opst_part_load) && n_32 < c_acr_diag_n_max;
}

#include "ramcheck.h"

/* tps_dual_ch_plaus_diag: throttle-position sensor plausibility. Range checks of both channels tps_ch1_adc/tps_ch2_adc (faults 101/102, counting
   debounce), the sum check of the two channels (lv_tps_ratio_err), the airflow models tps_maf_dif_1/tps_maf_dif_2 of both channels, the
   integrating comparison against them (faults 103/104, tps_maf_dif_int_1/tps_maf_dif_int_2 with the v_400AD counter), then the combined
   status bits lv_tps_err..15 and lv_n_lim_etc_lih_rev..5. */
extern uint16 tps_maf_dif_1; /* 430069: 0xE180 */
extern uint16 tps_maf_dif_2; /* 430069: 0xE182 */
extern uint16 maf_sub_1; /* 430069: 0xE184 */
extern uint16 maf_sub_2; /* 430069: 0xE186 */
extern uint16 x_u16_E156, x_u16_E158;
extern uint16 maf_add_isa_sub_diag; /* 430069: 0xE332 */
extern uint16 fac_tqi_cor; /* 430069: 0xE05A */
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 x_E31F;
extern const uint16 c_v_tps_max_diag_1; /* 430069: 0x709EA */
extern const uint16 c_v_tps_max_diag_2; /* 430069: 0x709EC */
extern const uint16 c_v_tps_min_diag_1; /* 430069: 0x709EE */
extern const uint16 c_v_tps_min_diag_2; /* 430069: 0x709F0 */
extern const uint16 c_v_tps_ratio_hys; /* 430069: 0x709F2 */
extern const uint16 c_tps_maf_crlc_dif; /* 430069: 0x70984 */
extern const uint16 c_tps_maf_dif_int_thd; /* 430069: 0x70986 */
extern const uint16 c_tps_maf_dif_mmv_thd; /* 430069: 0x70988 */
extern const uint16 c_maf_dif_tps_diag; /* 430069: 0x7072E */
extern const uint8 c_abc_inc_tps_1; /* 430069: 0x70A70 */
extern const uint8 c_abc_inc_tps_2; /* 430069: 0x70A71 */
extern const uint8 c_abc_max_tps_1; /* 430069: 0x70ABB */
extern const uint8 c_abc_max_tps_2; /* 430069: 0x70ABC */
extern const uint8 c_maf_mes_max_stat; /* 430069: 0x70BD0 */
extern const uint8 c_t_tps_dif_int; /* 430069: 0x70CCB */
extern const uint8 c_6D93C[], c_6D952[], c_6D968[], c_6D97E[];
extern bit b_FD16_4, b_FD16_5;
extern uint16 abs_s16_to_u16(sint16 x);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern void tab_axis_y_u16(uint32 p, uint16 v);
extern uint16 tab_map_u16(uint32 p);
extern uint16 tab_curve_u16(uint32 p);

/* any channel or sensor-supply error */
inline bit tps_err_any(void) { return flt_tps_ch1_latch || flt_tps_ch2_latch || lv_mtcpwm_diag_cur_off || b_FDBE_14 || b_FDC0_2; }

void tps_dual_ch_plaus_diag(void) /* 430069: 0x1A8BA; name inferred */
{
	uint16 t;

	if (tps_ch1_adc < c_v_tps_min_diag_1) {
		b_FD16_6 = 1;
		if (!lv_tps_maf_err_1) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_101, c_6D93C, c_abc_inc_tps_1, c_abc_max_tps_1, b_FDBE_5)
		}
	} else if (tps_ch1_adc > c_v_tps_max_diag_1) {
		b_FD16_6 = 1;
		if (!lv_tps_maf_err_1) {
			fmon_fault_type = 1;
			FLT_REPORT4(FLT_101, c_6D93C, c_abc_inc_tps_1, c_abc_max_tps_1, b_FDBE_5)
		}
	} else {
		b_FD16_6 = 0;
		if (!lv_tps_maf_err_1) {
			FLT_REPORT4(FLT_101, c_6D93C, c_abc_inc_tps_1, c_abc_max_tps_1, b_FDBE_5)
		}
	}
	if (tps_ch2_adc < c_v_tps_min_diag_2) {
		b_FD16_7 = 1;
		if (!lv_tps_maf_err_2) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_102, c_6D952, c_abc_inc_tps_2, c_abc_max_tps_2, b_FDBE_6)
		}
	} else if (tps_ch2_adc > c_v_tps_max_diag_2) {
		b_FD16_7 = 1;
		if (!lv_tps_maf_err_2) {
			fmon_fault_type = 1;
			FLT_REPORT4(FLT_102, c_6D952, c_abc_inc_tps_2, c_abc_max_tps_2, b_FDBE_6)
		}
	} else {
		b_FD16_7 = 0;
		if (!lv_tps_maf_err_2) {
			FLT_REPORT4(FLT_102, c_6D952, c_abc_inc_tps_2, c_abc_max_tps_2, b_FDBE_6)
		}
	}
	if (!b_FDBE_5 && !b_FDBE_6 && flag_igk_on) {
		if (absdiff_u16(tps_ch1_adc, 0x03FF - tps_ch2_adc) > c_v_tps_ratio_hys) {
			lv_tps_ratio_err = 1;
		} else {
			lv_tps_ratio_err = 0;
		}
	} else {
		lv_tps_ratio_err = 0;
	}
	tab_axis_x_u8(ldpm_n_32_6, n_32);
	tab_axis_y_u16(ldp_tps_av__maf_1_diag, tps_av_1_u16 << 2);
	maf_sub_1 = mul_u16_shr13_sat(add_u16_sat(tab_map_u16(ip_maf_1_diag__n__tps_av), maf_add_isa_sub_diag), fac_tqi_cor);
	tps_maf_dif_1 = mulfrac_u16(abs_s16_to_u16(sub_u16_s16_sat(maf_mes, maf_sub_1)), c_maf_dif_tps_diag);
	tab_axis_y_u16(ldp_tps_av__maf_1_diag, tps_av_2_u16 << 2);
	maf_sub_2 = mul_u16_shr13_sat(add_u16_sat(tab_map_u16(ip_maf_1_diag__n__tps_av), maf_add_isa_sub_diag), fac_tqi_cor);
	tps_maf_dif_2 = mulfrac_u16(abs_s16_to_u16(sub_u16_s16_sat(maf_mes, maf_sub_2)), c_maf_dif_tps_diag);
	if (flag_igk_on && !opst_stop && !opst_start) {
	if (b_FDBE_5 && b_FDBE_6) {
		goto status;	/* both channels failed: nothing to compare */
	} else if (b_FDBE_5 || lv_tps_maf_err_1) {
		if (maf_mes_hi <= c_maf_mes_max_stat) {
			tps_maf_dif_mmv_2 = lerp_u16(tps_maf_dif_mmv_2, tps_maf_dif_2, c_tps_maf_crlc_dif);
		}
		if (tps_maf_dif_mmv_2 > c_tps_maf_dif_mmv_thd || flt_maf_sensor) {
			if (c_abc_inc_tps_2 != 0) {
				fmon_fault_type = 8;
				FLT_REPORT(FLT_104, c_6D97E, b_FDBE_8)
			}
		} else {
			fmon_mark_tested_slot(FLT_104);
		}
		tps_maf_dif_mmv_1 = tps_maf_dif_1;
	} else if (b_FDBE_6 || lv_tps_maf_err_2) {
		if (maf_mes_hi <= c_maf_mes_max_stat) {
			tps_maf_dif_mmv_1 = lerp_u16(tps_maf_dif_mmv_1, tps_maf_dif_1, c_tps_maf_crlc_dif);
		}
		if (tps_maf_dif_mmv_1 > c_tps_maf_dif_mmv_thd || flt_maf_sensor) {
			if (c_abc_inc_tps_1 != 0) {
				fmon_fault_type = 8;
				FLT_REPORT(FLT_103, c_6D968, b_FDBE_7)
			}
		} else {
			fmon_mark_tested_slot(FLT_103);
		}
		tps_maf_dif_mmv_2 = tps_maf_dif_2;
	} else {
		if (lv_tps_ratio_err) {
			if (flt_maf_sensor) {
				tps_maf_dif_int_1 = 0;
				tps_maf_dif_int_2 = 0;
				if (v_400AD < c_t_tps_dif_int) {
					v_400AD++;
				} else {
					if (c_abc_inc_tps_1 != 0) {
						fmon_fault_type = 8;
						FLT_REPORT(FLT_103, c_6D968, b_FDBE_7)
					}
					if (c_abc_inc_tps_2 != 0) {
						fmon_fault_type = 8;
						FLT_REPORT(FLT_104, c_6D97E, b_FDBE_8)
					}
				}
			} else {
				tab_axis_x_u8(ldp_n__tps_max_tps_ratio_diag, n_32);
				t = tab_curve_u16(ip_tps_max_tps_ratio_diag__n);
				if (maf_mes_hi <= c_maf_mes_max_stat && (t >= tps_av_1_u16 || t >= tps_av_2_u16)) {
				if (v_400AD < c_t_tps_dif_int) {
					v_400AD++;
					tps_maf_dif_int_1 = add_u16_sat(tps_maf_dif_int_1, tps_maf_dif_1);
					if (tps_maf_dif_int_1 > c_tps_maf_dif_int_thd && c_abc_inc_tps_1 != 0) {
						/* FLT_REPORT written out: the stock code places the clear after the else */
						fmon_fault_type = 8;
						if (flag_igk_on) {
							fmon_report(FMON_REC(FLT_103), c_6D968);
							b_FDBE_7 = fmon_fault_active;
							if (!(FMON(FLT_103).st & FMON_ST_TESTED))
								goto sum2;
						} else {
							fmon_fault_type = 0;
							goto sum2;
						}
						FLT_CLR(fault_bits_1, FLT_103);
					}
				sum2:
					tps_maf_dif_int_2 = add_u16_sat(tps_maf_dif_int_2, tps_maf_dif_2);
					if (tps_maf_dif_int_2 > c_tps_maf_dif_int_thd && c_abc_inc_tps_2 != 0) {
						fmon_fault_type = 8;
						FLT_REPORT(FLT_104, c_6D97E, b_FDBE_8)
					}
				} else if (!b_FDBE_7 && !b_FDBE_8) {
					if (tps_maf_dif_int_1 >= tps_maf_dif_int_2) {
						if (c_abc_inc_tps_1 != 0) {
							fmon_fault_type = 8;
							FLT_REPORT(FLT_103, c_6D968, b_FDBE_7)
						}
					} else {
						if (c_abc_inc_tps_2 != 0) {
							fmon_fault_type = 8;
							FLT_REPORT(FLT_104, c_6D97E, b_FDBE_8)
						}
					}
				}
				} else {
					v_400AD = 0;
					tps_maf_dif_int_1 = 0;
					tps_maf_dif_int_2 = 0;
				}
			}
		} else {
			fmon_mark_tested_slot(FLT_103);
			fmon_mark_tested_slot(FLT_104);
			v_400AD = 0;
			tps_maf_dif_int_1 = 0;
			tps_maf_dif_int_2 = 0;
		}
		tps_maf_dif_mmv_1 = tps_maf_dif_1;
		tps_maf_dif_mmv_2 = tps_maf_dif_2;
	}
	} else {
		tps_maf_dif_mmv_1 = tps_maf_dif_1;
		tps_maf_dif_mmv_2 = tps_maf_dif_2;
		v_400AD = 0;
		tps_maf_dif_int_1 = 0;
		tps_maf_dif_int_2 = 0;
	}
status:
	flt_tps_ch1_latch |= b_FDBE_5 | b_FDBE_7;
	flt_tps_ch2_latch |= b_FDBE_6 | b_FDBE_8;
	lv_tps_maf_err_1 |= b_FDBE_7;
	lv_tps_maf_err_2 |= b_FDBE_8;
	if (flt_tps_ch1_latch && flt_tps_ch2_latch) {
		lv_tps_diag_cur_off = 1;
	}
	lv_tps_err = tps_err_any();
	if (lv_tps_diag_cur_off || lv_n_lim_tps_ad) {
		lv_n_lim_etc_lih = 1;
	} else {
		lv_n_lim_etc_lih = 0;
	}
	if (b_FDBE_15 && !b_FDC0_0) {
		lv_n_lim_etc_lih_rev = 1;
	} else {
		lv_n_lim_etc_lih_rev = 0;
	}
	if (lv_mtcpwm_diag_cur_off || lv_tps_ad_diag_cur_off || (sys_ee_fault_flags & 0x039E) != 0) {
		lv_mtc_lih_cur_off = 1;
	} else {
		lv_mtc_lih_cur_off = 0;
	}
	if (lv_tps_lih_1_act || lv_tps_lih_2_act || lv_n_lim_etc_lih || lv_mtc_lih_cur_off || lv_tps_err) {
		flt_tps_plaus = 1;
	} else {
		flt_tps_plaus = 0;
	}
	if (lv_n_lim_etc_lih || lv_mtc_lih_cur_off) {
		b_FD16_3 = 1;
	} else {
		b_FD16_3 = 0;
	}
	if (lv_n_lim_etc_lih || lv_n_lim_etc_lih_rev) {
		b_FD16_4 = 1;
	} else {
		b_FD16_4 = 0;
	}
	if (lv_n_lim_etc_lih || lv_n_lim_etc_lih_rev || lv_mtc_lih_cur_off) {
		b_FD16_5 = 1;
	} else {
		b_FD16_5 = 0;
	}
}


/* tps_dual_ch_filter: two-channel position filter. Masks the two 10-bit inputs x_E536/x_E534 into tps_ch1_adc/tps_ch2_adc (bytes into
   i_FB4A/i_FB4B), runs tps_ad_main, holds each channel in x_E166/x_E168 against single-sample steps (b_FD12_12/13),
   scales both against the learnt stops v_tps_ad_el_bol_1/v_tps_ad_el_bol_2 into tps_av_1_u16/tps_av_2_u16 and the signed tps_av_ctl, picks the channel by
   the fault bits flt_tps_ch1_latch/10/13 and b_FD16_6/7 (state_tps_diag records the choice), then on alternate calls (b_FD12_14) steps
   the target tps_slew_filt against the gear_req_ltc-selected map pair and produces the limited set point tps_sp_cmd. */
extern uint16 ram_tps_av; /* 430069: 0xE14C */
extern uint16 x_u16_E156, x_u16_E158;
extern uint16 tps_av_prj; /* 430069: 0xE15E */
extern uint16 tps_req; /* 430069: 0xE162 */
extern uint16 tps_sp_st; /* 430069: 0xE16C */
extern uint16 n_engine; /* 430069: 0xE0E4 */
extern uint16 pvs_av; /* 430069: 0xE0FE */
extern uint16 x_E166, x_E168, x_E170;
extern uint16 v_tps_ad_el_bol_1; /* 430069: 0x406A0 */
extern uint16 v_tps_ad_el_bol_2; /* 430069: 0x406A2 */
extern uint16 tps_sp_pvs; /* 430069: 0x406A4 */
extern uint8 state_tps_diag; /* 430069: 0xFB49 */
extern uint8 gear_req_ltc; /* 430069: 0xFB67 */
extern uint8 tco; /* 430069: 0x40433 */
extern uint8 gear; /* 430069: 0x401AC */
extern uint8 i_FB4A, i_FB4B;
extern const uint16 c_v_tps_grd_max; /* 430069: 0x709E8 */
extern const uint16 c_tps_slop; /* 430069: 0x70990 */
extern const uint16 c_tps_max; /* 430069: 0x7098A */
extern const uint16 c_tps_max_diag; /* 430069: 0x7098C */
extern const uint16 c_tps_req_ltc_min; /* 430069: 0x7098E */
extern const uint16 c_tps_sp_bol; /* 430069: 0x70992 */
extern const uint16 c_tps_sp_lgrd_stop; /* 430069: 0x70994 */
extern const uint16 c_tps_sp_lgrd_tot; /* 430069: 0x70996 */
extern const uint16 c_tps_sp_max; /* 430069: 0x7099A */
extern const uint16 c_tps_sp_min; /* 430069: 0x7099C */
extern const uint16 c_tps_sp_spr_chk_up; /* 430069: 0x709A2 */
extern const uint16 c_tps_sp_tol; /* 430069: 0x709A8 */
extern const uint16 c_tps_av_bol; /* 430069: 0x70976 */
extern const uint16 c_t_dly_tps_req_ltc; /* 430069: 0x7089C */
extern const uint16 dummy_w_1; /* 430069: 0x70A32 */
extern const uint8 c_tps_sp_rst_chk_lgrd; /* 430069: 0x70D66 */
extern const uint8 dummy_b_2; /* 430069: 0x70DF0 */
extern const uint16 c_6C316[], c_6C322[], c_6C32E[], c_6C336[], c_6C342[], c_6C34E[], c_6C35A[], c_6C366[], c_6C372[];
extern const uint16 c_6C37E[], c_6C38A[], c_6C396[], c_6C3A2[], c_6C3AE[], c_6C3BA[];
extern const uint16 c_6C3C6[], c_6C3D2[], c_6C3DE[], c_6C3EA[], c_6C3F6[], c_6C402[];
extern const uint8 c_6C40E[], c_6C416[];
extern bit b_FD12_12, b_FD12_13, b_FD12_14, b_FD12_15;
extern void tps_ad_main(void);
extern sint16 mul_s16_shr11_sat(sint16 a, uint16 b);
extern uint8 tab_dcurve_b_u8_idx(uint16 t, uint16 x);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint16 slew_u16(uint16 t, uint16 v, uint16 d);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern uint16 tab_dmap_bw_u16(uint16 t, uint8 x, uint16 y);
void tps_dual_ch_filter(void) /* 430069: 0x19102; name inferred */
{
	uint16 a;
#if SW_GEN >= 430055
	uint16 b; /* 430037 has no b: its map selection needs no second value */
#endif
	sint32 l;

	tps_ch1_adc = x_E536 & 0x03FF;
	tps_ch2_adc = x_E534 & 0x03FF;
	i_FB4A = tps_ch1_adc >> 2;
	i_FB4B = tps_ch2_adc >> 2;
	tps_ad_main();
	if (absdiff_u16(tps_ch1_adc, x_E166) > c_v_tps_grd_max) {
		if (b_FD12_12) {
			b_FD12_12 = 0;
			x_E166 = tps_ch1_adc;
		} else {
			b_FD12_12 = 1;
		}
	} else {
		b_FD12_12 = 0;
		x_E166 = tps_ch1_adc;
	}
	tps_av_1_u16 = clamp_u16(mul_u16_shr11_sat(sub_u16_sat(x_E166, v_tps_ad_el_bol_1), c_tps_slop), 0, c_tps_max);
	if (absdiff_u16(tps_ch2_adc, x_E168) > c_v_tps_grd_max) {
		if (b_FD12_13) {
			b_FD12_13 = 0;
			x_E168 = tps_ch2_adc;
		} else {
			b_FD12_13 = 1;
		}
	} else {
		b_FD12_13 = 0;
		x_E168 = tps_ch2_adc;
	}
	tps_av_2_u16 = clamp_u16(mul_u16_shr11_sat(sub_u16_sat(v_tps_ad_el_bol_2, x_E168), c_tps_slop), 0, c_tps_max);
	lv_tps_lih_1_act = 0;
	lv_tps_lih_2_act = 0;
	if (!flt_tps_ch1_latch && !flt_tps_ch2_latch && !lv_tps_ratio_err) {
		ram_tps_av = tps_av_1_u16;
		tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(x_E166, v_tps_ad_el_bol_1), c_tps_slop), -c_tps_max, c_tps_max);
		tps_filt_raw = tps_lih_1;
		state_tps_diag = 0;
	} else if (flt_tps_ch1_latch && flt_tps_ch2_latch) {
		state_tps_diag = 0x18;
	} else if (flt_tps_ch2_latch) {
		ram_tps_av = tps_av_1_u16;
		tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(x_E166, v_tps_ad_el_bol_1), c_tps_slop), -c_tps_max, c_tps_max);
		tps_filt_raw = tps_lih_1;
		state_tps_diag = 1;
		lv_tps_lih_1_act = 1;
	} else if (flt_tps_ch1_latch) {
		ram_tps_av = tps_av_2_u16;
		tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(v_tps_ad_el_bol_2, x_E168), c_tps_slop), -c_tps_max, c_tps_max);
		tps_filt_raw = tps_lih_2;
		state_tps_diag = 2;
		lv_tps_lih_2_act = 1;
	} else {
		if (b_FD16_6 != b_FD16_7) {
			if (b_FD16_6) {
				ram_tps_av = tps_av_2_u16;
				tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(v_tps_ad_el_bol_2, x_E168), c_tps_slop), -c_tps_max, c_tps_max);
				tps_filt_raw = tps_lih_2;
			} else {
				ram_tps_av = tps_av_1_u16;
				tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(x_E166, v_tps_ad_el_bol_1), c_tps_slop), -c_tps_max, c_tps_max);
				tps_filt_raw = tps_lih_1;
			}
		} else {
			ram_tps_av = tps_av_1_u16 > tps_av_2_u16 ? tps_av_1_u16 : tps_av_2_u16;
			if (tps_av_1_u16 > tps_av_2_u16) {
				tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(x_E166, v_tps_ad_el_bol_1), c_tps_slop), -c_tps_max, c_tps_max);
			} else {
				tps_av_ctl = clamp_s16(mul_s16_shr11_sat(sub_u16_s16_sat(v_tps_ad_el_bol_2, x_E168), c_tps_slop), -c_tps_max, c_tps_max);
			}
			tps_filt_raw = tps_lih_1 > tps_lih_2 ? tps_lih_1 : tps_lih_2;
		}
		state_tps_diag = 4;
	}
	tps_av_prj = ram_tps_av << 2;
	if (b_FD14_5) {
		tps_sp_cmd = tps_ad_sp_target;
		tps_slew_filt = tps_req = tps_sp_pvs >> 2;
		b_FD12_14 = 0;
	} else {
		if (!b_FD12_14) {
			tps_req = tps_sp_pvs >> 2;
			if (x_E170 >= 1) {
				x_E170 = x_E170 - 1;
			} else {
				x_E170 = 0;
			}
			if (b_FD12_15) {
#if SW_GEN >= 430055
				switch (gear_req_ltc) {
				case 0:
					a = tab_dmap_ww_u16(c_6C336, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C37E, n_engine, load_airmass_filt);
					break;
				case 2:
					a = tab_dmap_ww_u16(c_6C34E, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C396, n_engine, load_airmass_filt);
					break;
				case 3:
					a = tab_dmap_ww_u16(c_6C35A, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3A2, n_engine, load_airmass_filt);
					break;
				case 4:
					a = tab_dmap_ww_u16(c_6C366, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3AE, n_engine, load_airmass_filt);
					break;
				case 5:
					a = tab_dmap_ww_u16(c_6C372, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3BA, n_engine, load_airmass_filt);
					break;
				case 1:
				default:
					a = tab_dmap_ww_u16(c_6C342, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C38A, n_engine, load_airmass_filt);
					break;
				}
				tps_slew_filt = slew_u16(tps_req, tps_slew_filt, a);
				if (b <= tps_req || x_E170 == 0 || flag_clutch_pressed || tps_slew_filt < tps_req || tq_limit_mode != 0) {
#else
				/* 430037: no map selection by gear_req_ltc - the one map pair is the 430069 case 1 / default pair */
				tps_slew_filt = slew_u16(tps_req, tps_slew_filt, tab_dmap_ww_u16(c_6C342, n_engine, load_airmass_filt));
				if (tab_dmap_ww_u16(c_6C38A, n_engine, load_airmass_filt) <= tps_req || x_E170 == 0 || flag_clutch_pressed || tps_slew_filt < tps_req ||
				    tq_limit_mode != 0) {
#endif
					b_FD12_15 = 0;
					x_E170 = c_t_dly_tps_req_ltc;
					tps_slew_filt = tps_req;
				}
			} else if ((cfg_trans_auto ? (uint16)tab_dcurve_b_u8_idx((uint16)c_6C40E, gear) : (uint16)tab_dcurve_b_u8_idx((uint16)c_6C416, gear)) != 0) {
#if SW_GEN >= 430055
				switch (gear_req_ltc) {
				case 0:
					a = tab_dmap_ww_u16(c_6C37E, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3C6, n_engine, load_airmass_filt);
					break;
				case 2:
					a = tab_dmap_ww_u16(c_6C396, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3DE, n_engine, load_airmass_filt);
					break;
				case 3:
					a = tab_dmap_ww_u16(c_6C3A2, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3EA, n_engine, load_airmass_filt);
					break;
				case 4:
					a = tab_dmap_ww_u16(c_6C3AE, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3F6, n_engine, load_airmass_filt);
					break;
				case 5:
					a = tab_dmap_ww_u16(c_6C3BA, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C402, n_engine, load_airmass_filt);
					break;
				case 1:
				default:
					a = tab_dmap_ww_u16(c_6C38A, n_engine, load_airmass_filt);
					b = tab_dmap_ww_u16(c_6C3D2, n_engine, load_airmass_filt);
					break;
				}
				if (tps_req >= c_tps_req_ltc_min && a > tps_req && a <= tps_slew_filt && x_E170 == 0 && !flag_clutch_pressed && tq_limit_mode == 0) {
					b_FD12_15 = 1;
					x_E170 = b;
					tps_slew_filt = a;
				} else {
					tps_slew_filt = tps_req;
				}
#else
				a = tab_dmap_ww_u16(c_6C38A, n_engine, load_airmass_filt);
				if (tps_req >= c_tps_req_ltc_min && a > tps_req && a <= tps_slew_filt && x_E170 == 0 && !flag_clutch_pressed && tq_limit_mode == 0) {
					b_FD12_15 = 1;
					x_E170 = tab_dmap_ww_u16(c_6C3D2, n_engine, load_airmass_filt);
					tps_slew_filt = a;
				} else {
					tps_slew_filt = tps_req;
				}
#endif
			} else {
				tps_slew_filt = tps_req;
			}
			if (lv_mtc_cur_off) {
				a = tps_filt_raw;
			} else if (dummy_b_2 != 1) {
				if (b_FD8C_13) {
				a = v_406E2;
			} else if (opst_start || (opst_stop && flag_igk_on)) {
				l = tab_dmap_bw_u16((uint16)c_6C316, tco, n_engine);
				l += tab_dmap_bw_u16((uint16)c_6C322, (uint8)(amb_press_norm >> 8), n_engine);
				l += tab_dcurve_w_u16((uint16)c_6C32E, pvs_av);
				l -= 0x8000;
				tps_sp_st = (uint16)(l > 0xFFFF ? 0xFFFF : l < 0 ? 0 : l) >> 2;
				a = tps_sp_st;
				if (opst_stop) {
					x_E16A = tps_sp_cmd;
					b_FD12_10 = 0;
				}
			} else if (opst_stop) {
				if (b_FD12_11) {
					a = tps_filt_raw;
					b_FD12_10 = 1;
				} else if (x_E16E != 0) {
					a = tps_slew_filt;
					b_FD12_10 = 0;
					x_E16E = x_E16E - 1;
				} else if (x_E16A > c_tps_sp_spr_chk_up) {
					a = tps_filt_raw;
					b_FD12_10 = 1;
				} else {
					x_E16A += c_tps_sp_rst_chk_lgrd;
					a = x_E16A;
				}
			} else {
				a = tps_slew_filt;
			}
			} else {
				a = dummy_w_1;
			}
			a = slew_u16(clamp_u16(a, c_tps_sp_min, c_tps_sp_max), tps_sp_cmd, c_tps_sp_lgrd_tot);
			if (a > c_tps_sp_tol) {
				if (tps_sp_cmd < c_tps_sp_tol) {
					a = c_tps_sp_tol;
				} else {
					a = slew_u16(a, tps_sp_cmd, c_tps_sp_lgrd_stop);
				}
			} else if (a < c_tps_sp_bol) {
				if (tps_sp_cmd > c_tps_sp_bol || ram_tps_av > c_tps_av_bol) {
					a = c_tps_sp_bol;
				} else if (a < tps_sp_cmd) {
					a = slew_u16(a, tps_sp_cmd, c_tps_sp_lgrd_stop);
				}
			}
			if (flt_tps_ch1_latch != flt_tps_ch2_latch && a > c_tps_max_diag) {
				tps_sp_cmd = c_tps_max_diag;
			} else {
				tps_sp_cmd = a;
			}
		}
		b_FD12_14 ^= 1;
	}
}

/* ---- Throttle dispatch-table callbacks (0x58B00..0x58B1A in 430069) ---- */

extern void thr_pid_pwm_step(void), thr_safety_fault_diag(void), thr_pos_plaus_diag(void);

/* Run dual-channel TPS filter and throttle PID controller. */
void cb_thr_tps_filter_and_pid(void) /* 430069: 0x58B00 */
{
    tps_dual_ch_filter();
    thr_pid_pwm_step();
}

/* Invoke throttle safety fault diagnostic. */
void cb_thr_safety_fault_diag(void) /* 430069: 0x58B0A */
{
    thr_safety_fault_diag();
}

/* Run dual-channel TPS and throttle position plausibility diagnostics. */
void cb_thr_tps_pos_plaus_diag(void) /* 430069: 0x58B10 */
{
    tps_dual_ch_plaus_diag();
    thr_pos_plaus_diag();
}
