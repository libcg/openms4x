/* speed_limits.c - vehicle and engine speed limits, cruise control */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "e4bc.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"
#include "ramcheck.h"
#include "sess.h"

/* FDAE bit-register building and a jump-table switch (n_max_limit) */

/* complement-checked bytes; mon_l2_fault_latch is the error flag */
inline bit nzw(uint16 x) { return x != 0; }

/* inline bit functions. the terms are written as the bits themselves;
   bits known from a BSET/BCLR just before are folded by the compiler. */
inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

extern const uint16 c_km_ctr_supp_st;  /* 430069: 0x706EC */
extern const uint16 c_n_max_lgrd_dec;  /* 430069: 0x707AC */
extern const uint16 c_n_max_lgrd_diag; /* 430069: 0x707AE */
extern const uint16 c_vs_sp_cru_max;   /* 430069: 0x70A2C */
extern const uint16 t_km_ctr_as;       /* 430069: 0x70EA4 */
extern const uint8 c_abc_max_msw_tog;  /* 430069: 0x70A9C */
extern const uint8 c_conf_bts;         /* 430069: 0x70B17 */
extern const uint8 c_fac_vs_fil;            /* 430069: 0x70B91 */
extern const uint8 c_n_max_etc_lih;         /* 430069: 0x70BFA */
extern const uint8 c_n_max_hys_diag;        /* 430069: 0x70BFE */
extern const uint8 c_n_max_hys_ti_cor_diag; /* 430069: 0x70C02 */
extern const uint8 c_n_max_max_add;         /* 430069: 0x70C06 */
extern const uint8 c_n_max_min_diag;        /* 430069: 0x70C07 */
extern const uint8 c_vs_max_add;             /* 430069: 0x70DCF */
extern const uint8 c_vs_max_amt;             /* 430069: 0x70DD1 */
extern const uint8 c_vs_max_at_1;            /* 430069: 0x70DD2 */
extern const uint8 c_vs_max_hys_1;           /* 430069: 0x70DDA */
extern const uint8 c_vs_max_mt_1;            /* 430069: 0x70DDC */
extern const uint8 c_vs_max_toil_max;        /* 430069: 0x70DDE */
extern const uint8 c_tam_sub;                /* 430069: 0x70E3C */
extern const uint8 c_abc_inc_cru_mon;        /* 430069: 0x712DE */
extern const uint8 c_abc_max_cru_mon;        /* 430069: 0x712E8 */
extern const uint8 c_n_max_etc_lih_mon;      /* 430069: 0x712F3 */
extern const uint8 c_t_cru_inh_mon;          /* 430069: 0x712FA */
extern const uint8 c_t_max_ctr_amt_diag_mon; /* 430069: 0x712FB */
extern const uint8 c_vs_min_cru_mon;         /* 430069: 0x71315 */
extern uint16 i_FDAE;
extern uint8 tam; /* 430069: 0x40101 */
extern uint8 v_u8_arr_4004E[], v_u8_arr_40051[];

extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint16 v, uint16 n);

void vs_max_limit(void) /* 430069: 0x1BCA8; name inferred */
{
    lv_cru_off_irr = 0;
    vs_max_lim_u16 = ((cfg_trans_auto ? (sint16)c_vs_max_at_1 : (sint16)c_vs_max_mt_1) < (sint16)vs_lim_kph ?
               (cfg_trans_auto ? (sint16)c_vs_max_at_1 : (sint16)c_vs_max_mt_1) : (sint16)vs_lim_kph) << 7;
#if SW_GEN >= 430055
    if (lv_gp && ((uint16)c_vs_max_amt << 7) < vs_max_lim_u16)
        vs_max_lim_u16 = (uint16)c_vs_max_amt << 7;
#endif
    v_406B8 = add_u16_sat(vs_max_lim_u16, (uint16)c_vs_max_add << 4);
    v_400B9 = 0;
    cruise_fsm_state = 0;
    v_400C1 = 5;
    v_400C5 = 1;
    if (b_FDC0_12)
        v_400B5 = c_abc_max_msw_tog;
    vs_max_toil_limit();
}

void vs_max_toil_limit(void) /* 430069: 0x1BD2C; name inferred */
{
    register uint16 x;
    if (sub_u8_sat(c_toil_max, c_toil_hys_max) > toil) {
        if (cfg_trans_auto) {
            if (c_vs_max_at_1 < vs_lim_kph)
                x = c_vs_max_at_1;
            else
                x = vs_lim_kph;
            x <<= 7;
        } else {
            if (c_vs_max_mt_1 < vs_lim_kph)
                x = c_vs_max_mt_1;
            else
                x = vs_lim_kph;
            x <<= 7;
        }
#if SW_GEN >= 430055
        if (lv_gp) {
            if (x < (uint16)c_vs_max_amt << 7)
                ;
            else
                x = (uint16)c_vs_max_amt << 7;
        }
#endif
    } else
        x = (uint16)c_vs_max_toil_max << 7;
    x = sub_u16_sat(sub_u16_sat(x, (uint16)c_vs_max_hys_1 << 4), 1);
    if (x > c_vs_sp_cru_max)
        vs_toil_lim_u16 = c_vs_sp_cru_max;
    else
        vs_toil_lim_u16 = x;
}

/* Read brake/clutch switch configuration and update b_FD2E flags. */
void vlim_brake_switch_read(void) /* 430069: 0x3051E */
{
    i_FDAE = c_conf_bts;
    b_FD1A_13 = scratch_bit0;
    b_FD2E_5 = b_FDD6_5 ^ b_FD1A_13;
    flag_brake_sw = b_FDD6_1;
    flag_brake_test_sw = b_FD2E_5;
    flag_clutch_pressed = !cfg_trans_auto & b_FD70_6;
#if SW_GEN >= 430055
    v_401B5 = (uint8)flag_clutch_pressed;
#endif
    fmon_load_fsm_state = 0;
    ctr_t_diag_cs = 0;
    ctr_abc_cs = 0;
    lv_cs_diag = 0;
}

/* far calibration objects of n_max_limit (limit of eng_n_max_lim and its ramp rate) */
void n_max_limit(void) /* 430069: 0x39F78; name inferred */
{
    uint8 t;
    if (lv_n_lim_etc_lih || lv_n_lim_etc_lih_rev || (flt_maf_sensor && ((flag_brake_sw | flag_brake_test_sw) || flt_brake_sw_plaus)) ||
        ((lv_tps_lih_1_act || lv_tps_lih_2_act) && pvs_av == 0))
        eng_n_max_lim = c_n_max_etc_lih;
    else
        eng_n_max_lim = 0xFF;
    if (lv_mtc_lih_cur_off) {
        if (b_FD14_7 && pvs_av > 0) {
            tab_axis_x_u16(ldp_pvs_av__n_max_mtc_cur_off, pvs_av);
            t = tab_curve_u8(ip_n_max_mtc_cur_off__pvs_av);
            if (t < eng_n_max_lim)
                eng_n_max_lim = t;
        } else if (c_n_max_etc_lih < eng_n_max_lim)
            eng_n_max_lim = c_n_max_etc_lih;
    }
    if (lv_n_lim_req_mon && c_n_max_etc_lih_mon < eng_n_max_lim)
        eng_n_max_lim = c_n_max_etc_lih_mon;
    if (flt_vanos_any) {
        tab_axis_x_u8(ldpm_pvs_av_3, HI_BYTE(pvs_av));
        t = tab_curve_u8(ip_n_max_diag__pvs_av);
        if (t < eng_n_max_lim)
            eng_n_max_lim = t;
    }
#if SW_GEN >= 430055   /* no cfg_trans_smg record in 430037 */
    if (cfg_trans_smg && n_max_amt < eng_n_max_lim) {
        eng_n_max_lim = n_max_amt;
        if (v_403FC == 0) {
            ctr_n_max_amt_gs++;
            if (ctr_n_max_amt_gs < 1)
                ctr_n_max_amt_gs = 0xFFFF;
            v_40F5E = pvs_av;
            v_40F60 = tps_av;
            v_40F62 = idle_tq_reserve;
            v_40F64 = tqi_amt;
            v_403F8 = n_32;
            v_403F9 = i_FB5F;
            i_FDAE = 0;
            if (lv_amt_es)
                i_FDAE |= 1;
            if (can_rx_cruise_btn)
                i_FDAE |= 2;
            v_403FA = (uint8)i_FDAE;
            i_FDAE = 0;
            switch (state_amt) {
            case 1: i_FDAE = 1; break;
            case 2: i_FDAE = 2; break;
            case 3: i_FDAE = 3; break;
            }
            switch (state_clu_amt) {
            case 1: i_FDAE |= 4; break;
            case 2: i_FDAE |= 8; break;
            case 3: i_FDAE |= 12; break;
            }
            switch (tq_limit_mode) {
            case 1: i_FDAE |= 0x10; break;
            case 2: i_FDAE |= 0x20; break;
            case 3: i_FDAE |= 0x30; break;
            case 4: i_FDAE |= 0x40; break;
            case 5: i_FDAE |= 0x50; break;
            }
            v_403FB = (uint8)i_FDAE;
            v_403FC = 1;
        }
    } else
        v_403FC = 0;
#endif
    if (eng_n_max_lim != HI_BYTE(n_max_lim_tmr)) {
        if (eng_n_max_lim > HI_BYTE(n_max_lim_tmr)) {
            tab_axis_x_u8_idx(ldpm_gear_1, gear);
            if (cfg_trans_auto) {
                if (b_FDBA_12)
                    scratch_u32_u16 = c_n_max_lgrd_diag;
                else
                    scratch_u32_u16 = tab_curve_u16_idx(id_n_max_lgrd_at__gear);
            } else {
                if (flag_vs_valid)
                    scratch_u32_u16 = c_n_max_lgrd_diag;
                else
                    scratch_u32_u16 = tab_curve_u16_idx(id_n_max_lgrd__gear);
            }
            n_max_lim_tmr = add_u16_sat(n_max_lim_tmr, scratch_u32_u16);
            if (eng_n_max_lim <= HI_BYTE(n_max_lim_tmr)) {
                HI_BYTE(n_max_lim_tmr) = eng_n_max_lim;
                LO_BYTE(n_max_lim_tmr) = 0;
            }
        } else if (!b_FD40_8) {
            if (n_max > eng_n_max_lim) {
                b_FD40_8 = 1;
                if (n_32 >= eng_n_max_lim)
                    HI_BYTE(n_max_lim_tmr) = n_32;
                else
                    HI_BYTE(n_max_lim_tmr) = eng_n_max_lim;
                LO_BYTE(n_max_lim_tmr) = 0;
            }
        } else {
            scratch_u32_u16 = sub_u16_sat(n_max_lim_tmr, c_n_max_lgrd_dec);
            if (n_32 > eng_n_max_lim)
                t = n_32;
            else
                t = eng_n_max_lim;
            if (t > HI_BYTE(scratch_u32_u16)) {
                HI_BYTE(scratch_u32_u16) = t;
                LO_BYTE(scratch_u32_u16) = 0;
            }
            if (scratch_u32_u16 < n_max_lim_tmr)
                n_max_lim_tmr = scratch_u32_u16;
        }
    }
    if (b_FD40_8) {
        v_403EF = c_n_max_hys_diag;
        v_403F5 = c_n_max_hys_ti_cor_diag;
        v_403F1 = c_n_max_min_diag;
        v_403F0 = add_u8_sat(HI_BYTE(n_max_lim_tmr), c_n_max_max_add);
        if (v_403F0 > n_max_max)
            v_403F0 = n_max_max;
    }
}

void amt_ctr_mon(void) /* 430069: 0x525BE; name inferred */
{
    CHK(lv_msr_inh_mon, lv_msr_inh_mon_inv)
    CLR_INV(t_msr_inh_mon, v_4003B);
    if (t_msr_inh_mon != 0) COPY_CHECK_FAIL();
    CLR_INV(tqi_msr_mon, v_4003C);
    CLR_INV(abc_msr_mon, abc_msr_mon_inv);
    if (abc_msr_mon != 0) COPY_CHECK_FAIL();
#if SW_GEN >= 430055
    CHK(lv_amt_inh_mon, lv_amt_inh_mon_inv)
    CHK(b_FD0A_7, b_FDFC_13)
    CLR_INV(t_amt_inh_mon, v_40042);
    CLR_INV(tqi_amt_mon, v_40041);
    CLR_INV(abc_amt_mon, abc_amt_mon_inv);
    CLR_INV(v_4002D, v_40043);
    v_4002E = c_t_max_ctr_amt_diag_mon;
    v_40044 = ~c_t_max_ctr_amt_diag_mon;
    if (v_4002E != c_t_max_ctr_amt_diag_mon) COPY_CHECK_FAIL();
    CLR_INV(v_4002F, v_40045);
    CLR_INV(state_err_amt_mon, v_40046);
    CLR_INV(v_40031, v_40047);
    CLR_INV(v_40032, v_40048);
    CLR_INV(v_40033, v_40049);
    CLR_INV(v_40034, v_4004A);
    CLR_INV(v_40035, v_4004B);
#endif
}

/* vlim_l2_speed_monitor (037 f37_52588): amount-counter / clock-plausibility monitor step on the complement-checked state that
   amt_ctr_mon clears.  Every byte pair v / inv is checked on entry (CHECK_INV) and written back with its inverted
   copy and read back (STORE_INV); a broken pair fails the copy check.  Part 1 (both versions): the counter a
   (t_msr_inh_mon) and the result b (tqi_msr_mon) of f_518F6 over tqi_msr_can; with lv_tqi_mon_act_mon and lv_msr_act the counter reloads from
   c_t_msr_inh_mon and the debounce mon_l2_ctr_inc_check latches lv_msr_inh_mon when the tqi_asr_can/tqi_msr_can pair is not a valid complement pair
   (or vb_adc_raw is above c_can_vb_min_diag_mon with lv_boff_mon); otherwise the counter runs down.  430069 then runs a second state
   machine (part 2: the selector state_amt against its last value v_4002F, the error code state_err_amt_mon/v_40046, the debounce
   counters v_40031..v_40035) and a third debounce (lv_amt_inh_mon, mon_l2_ctr_inc_check over abc_amt_mon/abc_amt_mon_inv).  x_E006 marks entry
   (+7) and exit (doubled). */
extern bit b_FD0A_8;
extern const uint8 c_tqi_stnd_mon; /* 430069: 0x7130C */
extern const uint8 c_t_msr_inh_mon; /* 430069: 0x71301 */
extern const uint8 c_can_vb_min_diag_mon; /* 430069: 0x712F0 */
extern const uint8 c_abc_inc_msr_mon; /* 430069: 0x712E0 */
extern const uint8 c_abc_max_msr_mon; /* 430069: 0x712EA */
#if SW_GEN >= 430055
extern const uint16 c_vs_fil_amt_mon; /* 430069: 0x712DA */
extern const uint8 c_t_max_ctr_amt_diag_mon; /* 430069: 0x712FB */
extern const uint8 c_tqi_amt_can_es_mon; /* 430069: 0x71307 */
extern const uint8 c_tqi_amt_cond_diag_mon; /* 430069: 0x71308 */
extern const uint8 c_t_max_state_amt_1_diag_mon; /* 430069: 0x712FC */
extern const uint8 c_tqi_amt_diag_mon; /* 430069: 0x71309 */
extern const uint8 c_t_max_tqi_amt_diag_mon; /* 430069: 0x71300 */
extern const uint8 c_t_max_state_amt_2_diag_mon; /* 430069: 0x712FD */
extern const uint8 c_t_max_state_clu_amt_diag_mon; /* 430069: 0x712FF */
extern const uint8 c_t_max_state_amt_3_diag_mon; /* 430069: 0x712FE */
extern const uint8 c_t_amt_inh_mon; /* 430069: 0x712F9 */
extern const uint8 c_abc_inc_amt_mon; /* 430069: 0x712DC */
extern const uint8 c_abc_max_amt_mon; /* 430069: 0x712E6 */
#endif
#define CHECK_INV(v, inv) if ((uint8)~inv != v) COPY_CHECK_FAIL();
#define STORE_INV(v, inv, e) { v = e; inv = ~(e); if ((e) != v) COPY_CHECK_FAIL(); }
#define SET_ERR(code) { state_err_amt_mon = code; v_40046 = ~(uint8)(code); }
/* Level-2 safety monitor for vehicle speed and inverted mirror checks. */
void vlim_l2_speed_monitor(void) /* 430069: 0x52684 */
{
#if SW_GEN >= 430055
    uint8 d, c; /* the part 2 debounce counters (430069 only) */
#endif
    uint8 b, a;
    x_E006 += 7;
#if SW_GEN >= 430055
    if (x_u8_EF01 & 0x80)
        lv_boff_mon = 1;
    else
        lv_boff_mon = 0;
#endif
    a = t_msr_inh_mon;
    CHECK_INV(t_msr_inh_mon, v_4003B)
    CHECK_INV(tqi_msr_mon, v_4003C)
    if (lv_msr_inh_mon ^ !lv_msr_inh_mon_inv)
        COPY_CHECK_FAIL();
#if SW_GEN < 430055
    if (x_u8_EF01 & 0x80)
        lv_boff_mon = 1;
    else
        lv_boff_mon = 0;
#endif
    b = f_518F6(c_tqi_stnd_mon, tqi_msr_can);
    if (lv_tqi_mon_act_mon) {
        if (lv_msr_act && !b_FD0A_0) {
            if (!lv_msr_inh_mon) {
                a = c_t_msr_inh_mon;
                if (lv_plaus_asr || !lv_plaus_msr || tqi_msr_can == 0 || tqi_asr_can + tqi_msr_can != 0xFF ||
                    (vb_adc_raw > c_can_vb_min_diag_mon && lv_boff_mon)) {
                    if (mon_l2_ctr_inc_check(&abc_msr_mon, &abc_msr_mon_inv, c_abc_inc_msr_mon, c_abc_max_msr_mon)) {
                        lv_msr_inh_mon = 1;
                        lv_msr_inh_mon_inv = 0;
                        if (!lv_msr_inh_mon)
                            COPY_CHECK_FAIL();
                    }
                }
            } else
                b = 0;
        } else if (a != 0)
            a--;
        else
            b = 0;
    }
    STORE_INV(t_msr_inh_mon, v_4003B, a)
    STORE_INV(tqi_msr_mon, v_4003C, b)
#if SW_GEN >= 430055
    if (b_FD0A_7 ^ !b_FDFC_13)
        COPY_CHECK_FAIL();
    STORE_INV(tqi_amt_mon, v_40041, f_518F6(c_tqi_stnd_mon, i_FB5B))
    if (b_FD0A_7) {
        a = v_4002D;
        CHECK_INV(v_4002D, v_40043)
        b = v_4002E;
        CHECK_INV(v_4002E, v_40044)
        if (a != i_FB55) {
            a = i_FB55;
            b = c_t_max_ctr_amt_diag_mon;
        }
        if (b != 0)
            b--;
        STORE_INV(v_4002D, v_40043, a)
        STORE_INV(v_4002E, v_40044, b)
        b = v_4002F;
        CHECK_INV(v_4002F, v_40045)
        a = state_amt;
        switch (a) {
        case 0:
            if (can_rx_cruise_btn) {
                if (lv_amt_es) {
                    if (i_FB5B <= c_tqi_amt_can_es_mon && vs_filt_u16 < c_vs_fil_amt_mon)
                        SET_ERR(0)
                    else
                        SET_ERR(0x10)
                } else
                    SET_ERR(0x11)
            } else if (tqi_amt_mon < c_tqi_amt_cond_diag_mon)
                SET_ERR(0)
            else
                SET_ERR(1)
            break;
        case 1:
            c = v_40031;
            CHECK_INV(v_40031, v_40047)
            d = v_40034;
            CHECK_INV(v_40034, v_4004A)
            if (can_rx_cruise_btn) {
                if (b == 1) {
                    c++;
                    if (c < 1)
                        c = (uint8)ONES_FF1E;
                } else {
                    c = 0;
                    d = 0;
                }
                if (c > c_t_max_state_amt_1_diag_mon)
                    SET_ERR(0x20)
                else {
                    if (tqi_amt_mon > (tqi_max_mon > v_400AE ? (sint16)tqi_max_mon : (sint16)v_400AE) + c_tqi_amt_diag_mon) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_t_max_tqi_amt_diag_mon)
                        SET_ERR(0x21)
                    else
                        SET_ERR(0)
                }
            } else
                SET_ERR(1)
            STORE_INV(v_40031, v_40047, c)
            STORE_INV(v_40034, v_4004A, d)
            break;
        case 2:
            c = v_40032;
            CHECK_INV(v_40032, v_40048)
            d = v_40035;
            CHECK_INV(v_40035, v_4004B)
            if (can_rx_cruise_btn) {
                if (b == 2) {
                    c++;
                    if (c < 1)
                        c = (uint8)ONES_FF1E;
                } else {
                    c = 0;
                    d = 0;
                }
                if (c > c_t_max_state_amt_2_diag_mon)
                    SET_ERR(0x20)
                else {
                    if (state_clu_amt == 3) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_t_max_state_clu_amt_diag_mon)
                        SET_ERR(0x22)
                    else
                        SET_ERR(0)
                }
            } else
                SET_ERR(1)
            STORE_INV(v_40032, v_40048, c)
            STORE_INV(v_40035, v_4004B, d)
            break;
        case 3:
            c = v_40033;
            CHECK_INV(v_40033, v_40049)
            d = v_40034;
            CHECK_INV(v_40034, v_4004A)
            if (can_rx_cruise_btn) {
                if (b == 3) {
                    c++;
                    if (c < 1)
                        c = (uint8)ONES_FF1E;
                } else {
                    c = 0;
                    d = 0;
                }
                if (c > c_t_max_state_amt_3_diag_mon)
                    SET_ERR(0x20)
                else {
                    if (tqi_amt_mon > (tqi_max_mon > v_400AE ? (sint16)tqi_max_mon : (sint16)v_400AE) + c_tqi_amt_diag_mon) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_t_max_tqi_amt_diag_mon)
                        SET_ERR(0x21)
                    else
                        SET_ERR(0)
                }
            } else
                SET_ERR(1)
            STORE_INV(v_40033, v_40049, c)
            STORE_INV(v_40034, v_4004A, d)
            break;
        }
        STORE_INV(v_4002F, v_40045, a)
        b_FD0A_7 = 0;
        b_FDFC_13 = 1;
        if (b_FD0A_7)
            COPY_CHECK_FAIL();
    }
    if (lv_amt_inh_mon ^ !lv_amt_inh_mon_inv)
        COPY_CHECK_FAIL();
    CHECK_INV(state_err_amt_mon, v_40046)
    a = t_amt_inh_mon;
    CHECK_INV(t_amt_inh_mon, v_40042)
    if (lv_tqi_mon_act_mon) {
        if (lv_amt_act && !b_FD0A_4) {
            if (!lv_amt_inh_mon) {
                a = c_t_amt_inh_mon;
                if (state_err_amt_mon != 0 || v_4002E == 0 || (uint8)~add_u8_sat(i_FB5B, i_FB55) != i_FB5C ||
                    (vb_adc_raw > c_can_vb_min_diag_mon && lv_boff_mon)) {
                    if (mon_l2_ctr_inc_check(&abc_amt_mon, &abc_amt_mon_inv, c_abc_inc_amt_mon, c_abc_max_amt_mon)) {
                        lv_amt_inh_mon = 1;
                        lv_amt_inh_mon_inv = 0;
                        if (!lv_amt_inh_mon)
                            COPY_CHECK_FAIL();
                    }
                } else
                    mon_l2_ctr_dec_check(&abc_amt_mon, &abc_amt_mon_inv);
            } else {
                CLR_INV(tqi_amt_mon, v_40041);
            }
        } else if (a != 0)
            a--;
        else {
            CLR_INV(tqi_amt_mon, v_40041);
        }
    }
    STORE_INV(t_amt_inh_mon, v_40042, a)
#endif
    x_E006 += x_E006;
}

void cru_mon(void) /* 430069: 0x52D08, 430037: 0x526D4; name inferred */
{
    uint16 e;
    uint8 c, a;
    x_E006 += 13;
    e = (uint16)lv_cru_inh_mon;
    if (lv_cru_inh_mon ^ !lv_cru_inh_mon_inv) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if ((uint8)~v_4004F != pvs_cru_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    c = t_cru_inh_mon;
    if ((uint8)~v_40050 != t_cru_inh_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (lv_tqi_mon_act_mon) {
        a = cruise_pid_out >> 8;
        if (cruise_active_latch) {
            if (e == 0) {
                c = c_t_cru_inh_mon;
                if (!lv_cru_main_swi || lv_brake_mon || x_E377 < c_vs_min_cru_mon) {
                    if (mon_l2_ctr_inc_check(v_u8_arr_4004E, v_u8_arr_40051, c_abc_inc_cru_mon, c_abc_max_cru_mon))
                        e = 1;
                } else
                    mon_l2_ctr_dec_check(v_u8_arr_4004E, v_u8_arr_40051);
            }
        } else if (c != 0)
            c--;
        else
            a = 0;
        if (e != 0)
            a = 0;
        lv_cru_inh_mon = e != 0;
        lv_cru_inh_mon_inv = !nzw(e);
        if (lv_cru_inh_mon ^ nzw(e)) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        pvs_cru_mon = a;
        v_4004F = ~a;
        if (a != pvs_cru_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        t_cru_inh_mon = c;
        v_40050 = ~c;
        if (c != t_cru_inh_mon) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
    x_E006 = x_E006 >> 2;
}

/* vlim_can_speed_latch (037 f37_1E4D8): latches the CAN value v_406F6 into t_rel_can_st and its change against t_rel_can_es into t_es;
 * sets b_FD1E_9 unless opst_stop (069 also opst_start) */
extern uint16 t_rel_can_st; /* 430069: 0x40704 */
void vlim_can_speed_latch(void) /* 430069: 0x560A0 */
{
    t_rel_can_st = v_406F6;
    t_es = t_rel_can_st - t_rel_can_es;
#if SW_GEN >= 430069
    if (!opst_stop && !opst_start)
#else
    if (!opst_stop)
#endif
        b_FD1E_9 = 1;
}

void km_ctr_update(void) /* 430069: 0x560BC; name inferred */
{
    if (!flt_vs_sensor && !b_FDBA_13 && b_FD20_0 && v_406FC != 0xFFFF && (b_FD4A_5 || v_406FC >= v_41162))
        km_ctr = v_406FC;
    else if (!b_FD4A_5)
        km_ctr = v_41162;
    else
        km_ctr = c_km_ctr_sub;
    km_ctr = add_u16_s16_sat(km_ctr, t_km_ctr_as);
}

void vs_filter(void) /* 430069: 0x59192; name inferred */
{
#if SW_GEN < 430055
    register uint16 r;   /* unused; keeps r9 saved as in 430037 */
#endif
    b_FD2E_5 = b_FDD6_5 ^ b_FD1A_13;
    if (b_FDD6_1 != flag_brake_sw) {
        if (v_401B6 >= 4) {
            flag_brake_sw = b_FDD6_1;
            v_401B6 = 0;
        } else
            v_401B6++;
    } else
        v_401B6 = 0;
    if (b_FD2E_5 != flag_brake_test_sw) {
        if (v_401B7 >= 4) {
            flag_brake_test_sw = b_FD2E_5;
            v_401B7 = 0;
        } else
            v_401B7++;
    } else
        v_401B7 = 0;
#if SW_GEN >= 430055   /* no cfg_trans_smg branch in 430037 */
    if (cfg_trans_smg) {
        if (state_clu_amt == 3)
            flag_clutch_pressed = 0;
        else
            flag_clutch_pressed = 1;
        lv_cs_diag = 1;
    } else
#endif
    {
#if SW_GEN >= 430055
        if (((!cfg_trans_auto & b_FD70_6) && v_401B5 == 0) || (!(!cfg_trans_auto & b_FD70_6) && v_401B5 != 0))
#else   /* 430037 compares the bit itself, no v_401B5 copy */
        if ((!cfg_trans_auto & b_FD70_6) != flag_clutch_pressed)
#endif
        {
            if (v_401B8 >= 4) {
                flag_clutch_pressed = !cfg_trans_auto & b_FD70_6;
#if SW_GEN >= 430055
                v_401B5 = (uint8)flag_clutch_pressed;
#endif
                lv_cs_diag = 1;
                v_401B8 = 0;
            } else
                v_401B8++;
        } else
            v_401B8 = 0;
        if (lv_err_cs)
            flag_clutch_pressed = 0;
    }
    if (!cfg_can_asc_present || flt_can_rx_slot3) {
        b_FD2E_7 = 0;
        if (flt_vs_sensor) {
            flag_vs_valid = 1;
            vs_filt_u16 = 0;
            vs = 0;
        } else
            vs_filt_u16 = vs << 7;
        v_40836 = vs_filt_u16;
    } else if (lv_err_wheel) {
        if (vs <= 3)
            b_FD2E_7 = 1;
        if (flt_vs_sensor) {
            flag_vs_valid = 1;
            vs_filt_u16 = 0;
            vs = 0;
        } else if (b_FD2E_7)
            vs_filt_u16 = vs << 7;
        else
            vs_filt_u16 = 0;
        v_40836 = vs_filt_u16;
    } else {
        b_FD2E_7 = 0;
        v_40832 = div_frac_u16_sat(1, c_fac_vs_fil + 1);
        v_40834 = div_frac_u16_sat(c_fac_vs_fil - 1, c_fac_vs_fil + 1);
        vs_filt_u16 = add_u16_sat(mulfrac_u16(wheel, v_40832),
                         add_u16_sat(mulfrac_u16(v_40836, v_40832), mulfrac_u16(vs_filt_u16, v_40834)));
        v_40836 = wheel;
    }
    if (v_400BD == 0) {
        v_400BD = 3;
        ac_cru = sub_u16_s16_sat(vs_filt_u16, v_406BC);
        v_406BC = vs_filt_u16;
    } else
        v_400BD--;
}

uint8 cru_main_switch(void) /* 430069: 0x5D106; name inferred */
{
    if (c_conf_cru_main_swi == 0) {
        if (b_FDBA_14)
            return tam;
        if (can_rx_slot1_valid)
            return c_tam_sub;
        return tam;
    }
    return c_tam_sub;
}

#if SW_GEN >= 430055   /* no counterpart in 430037 */
void km_ctr_supp_check(void) /* 430069: 0x5D66C; name inferred */
{
    km_ctr_supp_st = v_411D0;
    v_411CE = 0;
    v_411CC = 0;
    if (km_ctr_supp_st < c_km_ctr_supp_st) {
        lv_supp_st_act = 1;
        fcut_req_mon_l2_a = 0x3F;
#if SW_GEN >= 430055
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
        fcut_all_req_km = 1;
        fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
    }
}
#endif

/* vlim_gear_ratio_calc (037 f37_2DE7C): vehicle-speed limit set-up for the current gear (called by sched_task_100ms_engine / f37_2DA3C).
   The speed/engine-speed ratio n_vs_cru (clamped to 0x1FE0, its change in n_vs_cru_grd) selects the gear window
   n_max / n_max_max (automatic cfg_trans_auto: from can_rx_gear_sel), the n-window step values when b_FD40_8 is clear, the
   detected gear (gear, gear_ef) and the rpm-based ceiling vs_lim_kph; then the limits vs_max_lim_u16 / v_406B8
   (vs_max_toil_limit in between).  430069 only: the lv_gp clamp to c_vs_max_amt, the cfg_trans_smg gear map
   from can_rx_gear_sel (jump table 6C6F0) and the gear_req_ltc / state_gear_req_ltc gear report. */
#if SW_GEN >= 430055
#define VS_MAX_GEAR(g)                                                         \
    {                                                                          \
        if (cfg_trans_auto)                                                          \
            g = c_vs_max_at_1 < vs_lim_kph ? c_vs_max_at_1 : vs_lim_kph;             \
        else                                                                   \
            g = c_vs_max_mt_1 < vs_lim_kph ? c_vs_max_mt_1 : vs_lim_kph;             \
        if (lv_gp && g > c_vs_max_amt)                                     \
            g = c_vs_max_amt;                                                  \
    }
#else
#define VS_MAX_GEAR(g)                                                         \
    {                                                                          \
        if (cfg_trans_auto)                                                          \
            g = c_vs_max_at_1 < vs_lim_kph ? c_vs_max_at_1 : vs_lim_kph;             \
        else                                                                   \
            g = c_vs_max_mt_1 < vs_lim_kph ? c_vs_max_mt_1 : vs_lim_kph;             \
    }
#endif
extern uint16 gr_rax_av; /* 430069: 0x40828 */
extern uint16 fac_gr_mmv_av; /* 430069: 0x40830 */
extern uint16 vs_sp_cru; /* 430069: 0x4115A */
extern uint16 v_4082A;
extern sint16 n_vs_cru_grd; /* 430069: 0x4082C */
extern uint32 vl_4082E;
extern uint8 state_gear_req_ltc; /* 430069: 0xFB68 */
extern const uint8 c_n_max_dri_rvl; /* 430069: 0x70BF8 */
extern const uint8 c_n_max_hys_max; /* 430069: 0x70BFF */
extern const uint8 c_n_max_vs_diag; /* 430069: 0x70C0D */
extern const uint8 c_crlc_fac_gr; /* 430069: 0x70B30 */
extern const uint16 c_gr_rax_sp; /* 430069: 0x706A2 */
extern const uint16 c_n_max_vs_max_hys; /* 430069: 0x707B2 */
extern const uint16 c_n_vs_cru_gear2_puc_sp; /* 430069: 0x707C4 */
extern const uint16 c_n_vs_cru_grd_fac_gr_max; /* 430069: 0x707C6 */
extern const uint16 c_vs_min_gear_1; /* 430069: 0x70A28 */
extern uint16 abs_s16_to_u16(uint16 a);

/* Compute current gear from engine-to-vehicle speed ratio and max gear limits. */
void vlim_gear_ratio_calc(void) /* 430069: 0x58BE2 */
{
    uint16 t;
    uint8 g;

    t = muldiv_u16_sat(n_engine, 0x80, vs_filt_u16);
    if (t > 0x1FE0)
        t = 0x1FE0;
    n_vs_cru_grd = sub_u16_s16_sat(t, n_vs_cru);
    n_vs_cru = t;
    if (cfg_trans_auto) {
        if (can_rx_gear_sel == 7)
            n_max = n_max_max = c_n_max_dri_rvl;
        else {
            tab_axis_x_u8_idx(ldpm_gear_3, gear);
            n_max = tab_curve_u8_idx(id_n_max_at__gear);
            n_max_max = tab_curve_u8_idx(id_n_max_max_at__gear);
        }
    } else {
        tab_axis_x_u8_idx(ldpm_gear_3, gear);
        n_max = tab_curve_u8_idx(id_n_max_mt__gear);
        n_max_max = tab_curve_u8_idx(id_n_max_max_mt__gear);
    }
    if (flt_vs_sensor && flag_vs_valid && n_max > c_n_max_vs_diag)
        n_max = c_n_max_vs_diag;
    if (b_FD40_8 && n_max < x_E319)
        b_FD40_8 = 0;
    if (!b_FD40_8) {
        n_max_av = n_max;
        v_403EF = c_n_max_hys;
        v_403F5 = c_n_max_hys_ti_cor;
        v_403F1 = sub_u8_sat(n_max_av, c_n_max_hys_max);
        v_403F0 = n_max_max;
        v_403F3 = v_403F4;
    }
    g = gear;
    if (cfg_trans_auto) {
        if (can_rx_gear_sel > 6)
            gear = 1;
        else
            gear = can_rx_gear_sel;
        gear_ef = gear;
    } else {
        if (opst_stop || opst_start)
            gear = 0;
        else {
            v_4082A = muldiv_u16_sat(n_vs_cru, 0x100, fac_gr_mmv_av);
            tab_axis_y_u16_idx(ldp_n_vs_cru__gear, v_4082A);
            gear = tab_curve_u8_idx(id_gear__n_vs_cru);
            if (opst_puc && !flag_clutch_pressed && !lv_err_cs && !flag_brake_sw && !flt_brake_sw_plaus && gear == 2
                && abs_s16_to_u16(n_vs_cru_grd) < c_n_vs_cru_grd_fac_gr_max) {
                fac_gr = muldiv_u16_sat(n_vs_cru, 0x100, c_n_vs_cru_gear2_puc_sp);
                vl_4082E = lerp_u16_q16(vl_4082E, fac_gr, (uint16)c_crlc_fac_gr << 8);
                gr_rax_av = mul_u16_shr8_sat(fac_gr_mmv_av, c_gr_rax_sp);
            }
        }
        if (!flag_clutch_pressed)
            gear_ef = gear;
    }
    tab_axis_x_u8_idx(ldpm_gear_3, gear);
    if (cfg_trans_auto)
        t = tab_curve_u16_idx(id_n_max_vs_max_at__gear);
    else
        t = tab_curve_u16_idx(id_n_max_vs_max_mt__gear);
    if (flag_clutch_pressed || g != gear || sub_u16_sat(t, c_n_max_vs_max_hys) >= n_engine)
        vs_lim_kph = 0xFF;
    else if (vs_lim_kph == 0xFF && t < n_engine)
        vs_lim_kph = vs_filt_u16 >> 7;
    vs_max_toil_limit();
    if (b_FD50_9)
        g = c_vs_max_toil_max;
    else
        VS_MAX_GEAR(g)
    vs_max_lim_u16 = (uint16)g << 7;
    if (lv_cru_fatal_err)
        v_406B8 = vs_max_lim_u16;
    else {
        if (lv_cru_vlimit_act)
            v_406B8 = vs_sp_cru;
        else {
            VS_MAX_GEAR(g)
            v_406B8 = (uint16)g << 7;
        }
        v_406B8 = add_u16_sat(v_406B8, (uint16)c_vs_max_add << 4);
    }
    if (!aj_gear_hold) {
#if SW_GEN >= 430055
        if (!cfg_trans_smg)
            gear_aj = gear;
        else {
            switch (can_rx_gear_sel) {
            case 0:
                gear_aj = 0;
                break;
            case 1:
                gear_aj = 1;
                break;
            case 2:
                gear_aj = 2;
                break;
            case 3:
                gear_aj = 3;
                break;
            case 4:
                gear_aj = 4;
                break;
            case 5:
            case 6:
                gear_aj = 5;
                break;
            case 7:
                gear_aj = 1;
                break;
            default:
                gear_aj = 1;
            }
        }
#else
        gear_aj = gear;
#endif
    }
#if SW_GEN >= 430055
    if (cfg_trans_auto) {
        gear_req_ltc = gear;
        state_gear_req_ltc = 2;
    } else if (vs_filt_u16 < c_vs_min_gear_1) {
        gear_req_ltc = 0;
        state_gear_req_ltc = 0;
    } else if (flag_clutch_pressed) {
        if (state_gear_req_ltc == 0) {
            gear_req_ltc = 1;
            state_gear_req_ltc = 1;
        }
    } else {
        gear_req_ltc = gear;
        state_gear_req_ltc = 2;
    }
#endif
}

extern uint16 abs_s16_to_u16(sint16 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern sint16 add_s16_sat_hi(uint16 a, sint16 b);
extern sint16 div_s16_u16_sat(sint16 a, uint16 b);
extern sint16 mulfrac_s16(sint16 a, uint16 b);
extern sint16 mul_s16_u16_sat(sint16 a, uint16 b);
extern sint16 mul_s16_shr5_sat(sint16 a, uint16 b);

extern uint8 fac_vs_lgrd_cru; /* 430069: 0x400BF */
extern uint8 fac_vs_ctl_cru; /* 430069: 0x400C0 */
extern uint8 req_cru; /* 430069: 0x400C2 */
extern uint8 t_ctl_cru; /* 430069: 0x400C3 */
extern uint8 v_400C4;
extern uint16 vs_sp_dif_cru; /* 430069: 0x406C8 */
extern uint16 v_406BE, v_406CA, v_406CE, v_406D4;
extern sint16 vs_dif_cru; /* 430069: 0x406C2 */
extern sint16 vs_dif_i_cru; /* 430069: 0x406C4 */
extern volatile uint16 x_E378;
extern const uint16 c_ac_neg_cru_deacc; /* 430069: 0x700AE */
extern const uint16 c_ac_neg_cru_tip; /* 430069: 0x700B0 */
extern const uint16 c_ac_pos_cru_ac; /* 430069: 0x700B2 */
extern const uint16 c_ac_pos_cru_deacc; /* 430069: 0x700B4 */
extern const uint16 c_ac_pos_cru_resu; /* 430069: 0x700B6 */
extern const uint16 c_ac_pos_cru_tip; /* 430069: 0x700B8 */
extern const uint16 c_pvs_lgrd_cru; /* 430069: 0x7080C */
extern const uint16 c_vs_dif_rng_cru; /* 430069: 0x70A18 */
extern const uint16 c_vs_min_cru; /* 430069: 0x70A26 */
extern const sint16 c_vs_i_ac_max_fgr; /* 430069: 0x70A1E */
extern const sint16 c_vs_dif_max_ac_cru; /* 430069: 0x70E98 */
extern const sint16 c_vs_dif_max_is_cru; /* 430069: 0x70E9A */
extern const sint16 c_vs_dif_min_ac_cru; /* 430069: 0x70E9C */
extern const sint16 c_vs_dif_min_is_cru; /* 430069: 0x70E9E */
extern const uint8 c_fac_ac_pos_cru; /* 430069: 0x70B4F */
extern const uint8 c_fac_vs_dif_rng_cru; /* 430069: 0x70B90 */
extern const uint8 c_t_min_sa_cru; /* 430069: 0x70CAD */
extern const uint8 c_vs_ac_max_cru; /* 430069: 0x70DC1 */
extern const uint8 c_vs_ac_min_cru; /* 430069: 0x70DC2 */
extern const uint8 c_vs_dif_delta_i; /* 430069: 0x70DC3 */
extern const uint8 c_vs_dif_max_cru; /* 430069: 0x70DC4 */
extern const uint8 c_vs_i_fac_max_cru; /* 430069: 0x70DC8 */
extern const uint8 c_vs_i_fac_max_cru_vs_lim; /* 430069: 0x70DC9 */
extern const uint8 t_min_fgr_const; /* 430069: 0x70E1D */
extern const sint8 c_ac_neg_cru_ac; /* 430069: 0x70E23 */
extern bit b_FD18_7, b_FD18_8, b_FD18_9, b_FD18_11, b_FD18_13;

extern uint8 i_FB52, i_FB53;
extern uint8 v_400C6, v_400C7, v_400C9;
extern uint16 pvs_cru_overtake; /* 430069: 0x406C0 */
extern uint16 v_406D0;
extern const uint16 c_ac_max_cru; /* 430069: 0x700AC */
extern const uint16 c_pvs_hys_cru; /* 430069: 0x70808 */
extern const uint16 c_t_dly_max_cru; /* 430069: 0x7088E */
extern const uint16 c_vs_min_plaus_cru; /* 430069: 0x70A2A */
extern const sint16 c_vs_dif_dly_cru_neg; /* 430069: 0x70E94 */
extern const sint16 c_vs_dif_dly_cru_pos; /* 430069: 0x70E96 */
extern const sint16 c_vs_sp_dif_max_cru; /* 430069: 0x70EA0 */
extern const sint16 c_vs_sp_dif_min_cru; /* 430069: 0x70EA2 */
extern const uint8 c_abc_inc_msw_2; /* 430069: 0x70A51 */
extern const uint8 c_abc_inc_msw_3; /* 430069: 0x70A52 */
extern const uint8 c_abc_inc_msw_tog; /* 430069: 0x70A53 */
extern const uint8 c_abc_max_msw_2; /* 430069: 0x70A9A */
extern const uint8 c_abc_max_msw_3; /* 430069: 0x70A9B */
extern const uint8 c_n_vs_max_cru; /* 430069: 0x70C27 */
extern const uint8 c_t_crus; /* 430069: 0x70C7D */
extern const uint8 c_t_crus_on; /* 430069: 0x70C7E */
extern const uint8 c_t_max_msw_bit_diag; /* 430069: 0x70CA4 */
extern const uint8 c_t_min_msw_bit_diag; /* 430069: 0x70CAB */
extern const uint8 c_t_ready_cru; /* 430069: 0x70CBC */
extern const uint8 c_vb_min_msw_diag; /* 430069: 0x70D8C */
extern const uint8 c_vs_max_amt; /* 430069: 0x70DD1 */
extern const uint8 c_vs_max_at_1; /* 430069: 0x70DD2 */
extern const uint8 c_vs_max_hys_1; /* 430069: 0x70DDA */
extern const uint8 c_vs_max_mt_1; /* 430069: 0x70DDC */
extern const uint16 c_6DB0A[], c_6DB20[], c_6DB36[];
extern bit b_FD18_3, b_FD18_4;
extern bit b_FD18_10;
extern bit b_FD50_10;
extern bit b_FDC0_10, b_FDC0_11;

extern void fmon_report(struct fmon *rec, const uint16 *def);


#if SW_VARIANT_70
void f70_1C942(void)
{
    b70_FD1A_3 = 1;
}

void f70_1C946(void)
{
    if (flag_igk_on) {
        if (b70_FD2E_9) {
            b70_FD1A_3 = 1;
            x70_E1B2 = 0;
            return;
        }
        if (i_FBD5 > c70_70D12)
            b70_FD1A_4 = 1;
        if (b70_FD1A_4) {
            if (i_FBD5 < c70_70D11) {
                if (x70_E1B2 < 0xFFFF)
                    x70_E1B2++;
            } else
                x70_E1B2 = 0;
            if (x70_E1B2 > c70_708CE)
                b70_FD1A_3 = 1;
            else
                b70_FD1A_3 = 0;
        } else {
            b70_FD1A_3 = 1;
            x70_E1B2 = 0;
        }
    } else {
        if (!b70_FD2E_9 && i_FBD5 > c70_70D12)
            b70_FD1A_4 = 1;
        else
            b70_FD1A_4 = 0;
        b70_FD1A_3 = 0;
        x70_E1B2 = 0;
    }
}
#endif

extern void vlim_cruise_pid_step(void);

/* Cruise-control and road-speed-limiter diagnostic and mode state machine. */
void vlim_cruise_ctrl_fsm(void) /* 430069: 0x1B3FC, 430037: 0x1A9C8 */
{
    sint16 diff;
    uint8 vmax;

    if (b_FD9C_5) {
        if (igk_adc_raw <= c_vb_min_msw_diag) {
            v_400BA = 0;
            v_400BB = 0;
            lv_cru_main_swi = 0;
            v_400B8 = 0;
            v_400C7 = 0;
            b_FD18_10 = 0;
        }
        if (v_400BA >= c_t_ready_cru) {
            if (lv_cru_new_data) {
                i_FB52 = ~i_FBEB;
                b_FD18_4 = (i_FB52 & 1) != 0;
                i_FB52 |= 1;
                if (i_FB52 == i_FB53) {
                    if (v_400C9 != 0) {
                        v_400C9--;
                    } else {
                        i_FDAE = 0;
                        i_FB53 = i_FB52;
                        v_400C9 = 4;
                        if ((i_FB52 & 0xFC) != 0) {
                            if (((i_FB52 ^ (i_FB52 >> 3)) & 0x1C) != 0) {
                                scratch_bit1 = 1;
                                fmon_fault_type = 8;
                            }
                            FLT_REPORT4(FLT_122, c_6DB0A, c_abc_inc_msw_2, c_abc_max_msw_2, b_FDC0_10)
                        }
                        if ((i_FB52 & 0x4A) != 0) {
                            if ((i_FB52 & 0x4A) == 0x4A) {
                                scratch_bit1 = 1;
                                fmon_fault_type = 8;
                            }
                            FLT_REPORT4(FLT_123, c_6DB20, c_abc_inc_msw_3, c_abc_max_msw_3, b_FDC0_11)
                        }
                        if (b_FD7E_5 || scratch_bit1) {
                            b_FD7E_5 = 0;
                        } else {
                            if (v_400BB != i_FB52) {
                                v_400BB = i_FB52;
                                v_400C6 = 0;
                            }
                            if ((v_400BB & 0x24) != 0) {
                                cruise_cmd_state = 1;
                                state_msw_can = 4;
                                if (!lv_cru_off_irr && v_400C6 >= c_t_crus_on && v_400BB == 0x25 && v_400B8 > c_t_crus) {
                                    lv_cru_main_swi ^= 1;
                                    v_400B8 = 0;
                                }
                            } else if ((v_400BB & 2) != 0) {
                                cruise_cmd_state = 3;
                                state_msw_can = 2;
                            } else if ((v_400BB & 0x48) != 0) {
                                cruise_cmd_state = 2;
                                state_msw_can = 1;
                            } else if ((v_400BB & 0x90) != 0) {
                                cruise_cmd_state = 5;
                                state_msw_can = 3;
                            } else {
                                cruise_cmd_state = 7;
                                state_msw_can = 0;
                                b_FD18_11 = 1;
                            }
                        }
                    }
                } else {
                    v_400C9 = 4;
                    i_FB53 = i_FB52;
                }
            }
            lv_cru_new_data = 0;
            if (b_FD18_4 != b_FD18_3) {
                if (b_FD18_10) {
                    if (v_400C7 < c_t_max_msw_bit_diag) {
                        if (v_400C7 < c_t_min_msw_bit_diag) {
                            v_400B5 = add_u8_sat(v_400B5, c_abc_inc_msw_tog);
                            if (v_400B5 >= c_abc_max_msw_tog) {
                                fmon_fault_type = 8;
                                FLT_REPORT(FLT_124, c_6DB36, b_FDC0_12)
                                v_400B5 = c_abc_max_msw_tog;
                            }
                        } else {
                            if (v_400B5 != 0)
                                v_400B5--;
                            if (b_FDC0_12 && v_400B5 == 0) {
                                FLT_REPORT(FLT_124, c_6DB36, b_FDC0_12)
                            }
                        }
                    }
                } else {
                    b_FD18_10 = 1;
                }
                b_FD18_3 = b_FD18_4;
                v_400C7 = 0;
            }
            if (v_400C7 > c_t_max_msw_bit_diag) {
                v_400B5 = c_abc_max_msw_tog;
                fmon_fault_type = 8;
                if (flag_igk_on) {
                    fmon_report(FMON_REC(FLT_124), c_6DB36);
                    b_FDC0_12 = fmon_fault_active;
                    if ((FMON(FLT_124).st & FMON_ST_TESTED) == 0)
                        goto done_124;
                    goto clr_124;
                } else {
                    fmon_fault_type = 0;
                    goto done_124;
                clr_124:
                    FLT_CLR(fault_bits_1, FLT_124);
                }
            done_124:;
            }
            if (v_400C7 != 0xFF)
                v_400C7++;
            if (b_FDC0_12 || b_FDC0_10 || b_FDC0_11)
                b_FD18_6 = 1;
            if (b_FD18_6) {
                v_400BB = 0;
                lv_cru_main_swi = 0;
                v_400B8 = 0;
                cruise_cmd_state = 0;
                state_msw_can = 7;
            } else {
                if (lv_cru_off_irr) {
                    lv_cru_main_swi = 0;
                    v_400B8 = 0;
                } else if (c_conf_cru_main_swi != 0) {
                    lv_cru_main_swi = 1;
                } else if (cruise_cmd_state != 1) {
                    if (cruise_active_latch) {
                        v_400B8 = 0;
                    } else if (v_400B8 != 0xFF) {
                        v_400B8++;
                    }
                }
                if (v_400C6 != 0xFF)
                    v_400C6++;
                if (v_400C6 >= 50) {
                    if (cruise_cmd_state == 3)
                        cruise_cmd_state = 6;
                    else if (cruise_cmd_state == 2)
                        cruise_cmd_state = 4;
                }
            }
        } else {
            v_400BA++;
            cruise_cmd_state = 0;
            state_msw_can = 0;
        }
    } else {
        if (lv_cru_new_data) {
            lv_cru_new_data = 0;
            b_FD9C_5 = 1;
        }
        cruise_cmd_state = 0;
        state_msw_can = 0;
    }

    b_FD7E_5 = 0;
    i_FBEC = 0;
    i_FDAE = 0;
    i_FDB0 = 0;
    b_FDAE_14 = lv_mtcpwm_diag_cur_off;
    b_FDAE_13 = flt_can_rx_slot3;
    b_FDAE_12 = flt_vs_sensor;
    b_FDAE_11 = flt_tps_plaus;
    b_FDAE_10 = flt_vanos_any;
    scratch_bit9 = lv_diag_vplaus;
    b_FDAE_8 = b_FDC4_4 | b_FDC4_5 | b_FDC4_6;
    scratch_bit5 = b_FD26_8;
    scratch_bit4 = b_FDBA_12;
    b_FDAE_3 = b_FD18_6;
    scratch_bit2 = lv_err_cs;
    scratch_bit0 = lv_dyn_lim_1_act;
    scratch_bit1 = lv_dyn_lim_2_act;
#if SW_GEN >= 430055
    b_FDAE_6 = b_FDC4_14 || b_FDBC_1;
#endif
    if (lv_err_wheel)
        b_FDB0_8 = 1;
    else
        b_FDB0_8 = 0;
    b_FDB0_12 = vs_filt_u16 < c_vs_min_plaus_cru;
    b_FDB0_13 = lv_n_max;
    b_FDB0_14 = flt_brake_sw_plaus;
    b_FDB0_15 = cruise_cmd_state == 0;
    b_FDB0_11 = lv_cru_overt_act & lv_cru_vlimit_act;
    if (cruise_active_latch || v_400B9 == 1) {
        lam_diag_step_rdy = !lv_cru_overt_act && abs_s16_to_u16(ac_cru) > c_ac_max_cru;
        b_FDB0_10 = !cfg_trans_auto
#if SW_GEN >= 430055
            && !cfg_trans_smg
#endif
            && div_frac_u8_sat(absdiff_u16(n_vs_cru, v_406D4), v_406D4) > c_n_vs_max_cru;
    }
    if ((cruise_active_latch || v_400B9 == 1) && cruise_active_latch && req_cru != 0) {
        b_FDB0_4 = cruise_cmd_state == 1;
        lam_cat_mon_active = lv_cru_off_by_asr_esp_ctl;
        b_FDB0_2 = v_400BC >= c_t_dly_vs_sp_cru_max;
        if (lv_cru_overt_act) {
            v_406D0++;
            diff = sub_u16_s16_sat(cruise_set_speed, vs_filt_u16);
            b_FDB0_1 = v_406D0 > c_t_dly_max_cru || diff < c_vs_dif_dly_cru_pos || diff > c_vs_dif_dly_cru_neg;
        } else {
            v_406D0 = 0;
            b_FDB0_0 = vs_dif_cru > c_vs_sp_dif_max_cru || vs_dif_cru < c_vs_sp_dif_min_cru;
        }
    }
    if ((i_FDAE & VLIM_MON_MASK) != 0) {
        lv_cru_off_irr = 1;
        v_406B2 |= i_FDAE;
    }
    if ((i_FDB0 & 0xFF00) != 0 || (i_FDB0 & 0x001F) != 0) {
        v_406B4 |= i_FDB0;
    }
    lv_cru_fatal_err = (i_FDAE & 0x7F00) != 0;
    if ((i_FDB0 & 0xFF00) != 0
        || (flag_brake_sw | flag_brake_test_sw)
        || (flag_clutch_pressed
#if SW_GEN >= 430055
            && !cfg_trans_smg
#endif
        )
        || lv_cru_off_irr
        || !lv_cru_main_swi
        || opst_stop
        || ((cfg_trans_auto
#if SW_GEN >= 430055
            || cfg_trans_smg
#endif
        ) && (can_rx_gear_sel == 0 || can_rx_gear_sel >= 6))) {
        req_cru = 0;
    } else if ((i_FDB0 & 0x001F) != 0) {
        req_cru = 1;
    } else {
        req_cru = 7;
    }

    if (req_cru != 7) {
        cruise_active_latch = 0;
        lv_cru_overt_act = 0;
        pvs_cru_overtake = 0;
        b_FD18_11 = 0;
        if (lv_cru_vlimit_act) {
            if (lv_cru_fatal_err)
                lv_cru_vlimit_act = 0;
            else
                req_cru = 7;
        }
    } else if (cruise_active_latch) {
        if (lv_cru_vlimit_act) {
            if (cruise_cmd_state == 3 || cruise_cmd_state == 6)
                req_cru = cruise_cmd_state;
            else
                req_cru = 7;
        } else if (lv_cru_overt_act) {
            if (sub_u16_sat(pvs_cru_overtake, c_pvs_hys_cru) > pvs_av_cor || pvs_av_cor < c_thr_is) {
                req_cru = 5;
            } else if (cruise_cmd_state == 3 || cruise_cmd_state == 5 || cruise_cmd_state == 6) {
                req_cru = 7;
            } else {
                req_cru = cruise_cmd_state;
            }
            if (req_cru != 7) {
                lv_cru_overt_act = 0;
                vlim_cruise_pid_step();
            }
        } else if (cruise_fsm_state == 1 && cruise_cmd_state != 2 && cruise_cmd_state != 4 && pvs_av_cor > cruise_pid_out && pvs_av_cor > c_thr_is) {
            lv_cru_overt_act = 1;
            pvs_cru_overtake = cruise_pid_out;
            req_cru = 0;
        } else {
            req_cru = cruise_cmd_state;
        }
    } else {
        if (!lv_cru_vlimit_act)
            v_406CC = cruise_set_speed;
        if (cfg_trans_auto)
            vmax = (c_vs_max_at_1 < vs_lim_kph) ? c_vs_max_at_1 : vs_lim_kph;
        else
            vmax = (c_vs_max_mt_1 < vs_lim_kph) ? c_vs_max_mt_1 : vs_lim_kph;
#if SW_GEN >= 430055
        if (lv_gp && vmax > c_vs_max_amt)
            vmax = c_vs_max_amt;
#endif
        if (b_FD18_11 && vs_filt_u16 >= c_vs_min_cru
            && (cruise_cmd_state == 2 || cruise_cmd_state == 4 || (cruise_cmd_state == 5 && v_406CC >= c_vs_min_cru && ((uint16)vmax << 7) >= v_406CC))) {
            cruise_active_latch = 1;
            b_FD18_11 = 0;
            if (lv_cru_vlimit_act) {
                if (cruise_cmd_state == 5 && v_406CC < cruise_set_speed) {
                    cruise_set_speed = v_406CC;
                    req_cru = 5;
                    cruise_fsm_state = 0;
                    v_400B9 = 0;
                    vlim_cruise_pid_step();
                } else {
                    req_cru = 7;
                }
            } else if (vs_filt_u16 <= vs_toil_lim_u16) {
                req_cru = cruise_cmd_state;
                vlim_cruise_pid_step();
            }
        } else {
            req_cru = 7;
        }
    }

    if (req_cru == 0 || req_cru == 1 || v_400C1 == 0)
        vlim_cruise_pid_step();
    else
        v_400C1--;

    if (lv_cru_vlimit_act) {
        if (sub_u16_sat(vs_max_lim_u16, (uint16)c_vs_max_hys_1 << 4) > vs_filt_u16 || n_32 < c_n_min_vs_max) {
            lv_cru_vlimit_act = 0;
            if (!cruise_active_latch) {
                cruise_set_speed = v_406CC;
                req_cru = 0;
                vlim_cruise_pid_step();
            }
        } else if (cruise_active_latch) {
            v_406CC = cruise_set_speed;
        }
    } else if (!lv_cru_fatal_err && vs_filt_u16 >= vs_max_lim_u16 && n_32 > c_n_min_vs_max) {
        lv_cru_vlimit_act = 1;
        if (lv_cru_overt_act) {
            v_406CC = cruise_set_speed;
            cruise_set_speed = vs_max_lim_u16;
            cruise_active_latch = 0;
            lv_cru_overt_act = 0;
            pvs_cru_overtake = 0;
            b_FD18_11 = 0;
        } else if (!cruise_active_latch || cruise_set_speed >= vs_max_lim_u16) {
            v_406CC = cruise_set_speed;
            cruise_set_speed = vs_max_lim_u16;
        }
        req_cru = 5;
        cruise_fsm_state = 0;
        v_400B9 = 0;
        vlim_cruise_pid_step();
    }
}

/* Cruise-control PID torque/speed regulation step. */
void vlim_cruise_pid_step(void) /* 430069: 0x1BE7E, 430037: 0x1B3F2 */
{
    sint16 err;
    uint16 out;
    uint16 tmp;
    uint8 st;

    st = cruise_fsm_state;
    if (req_cru == 0 || lv_cru_fatal_err || lv_cru_overt_act || req_cru == 1) {
        cruise_fsm_state = 0;
    } else if (cruise_fsm_state == 0) {
        if (req_cru == 2 || req_cru == 4) {
            cruise_set_speed = vs_sp_cru = vs_filt_u16;
            if (t_min_fgr_const != 0) {
                cruise_fsm_state = 1;
                b_FD18_8 = 1;
                b_FD18_9 = 1;
            } else {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
                b_FD18_9 = 0;
            }
        } else if (req_cru == 5) {
            vs_sp_cru = vs_filt_u16;
            cruise_fsm_state = 4;
            b_FD18_8 = 1;
            b_FD18_9 = 0;
        }
    } else if (b_FD18_8) {
        if (cruise_fsm_state == 4) {
            if (req_cru == 2) {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
                if (vs_toil_lim_u16 < vs_filt_u16)
                    cruise_set_speed = vs_toil_lim_u16;
                else
                    cruise_set_speed = vs_filt_u16;
                vs_sp_cru = cruise_set_speed;
            } else if (req_cru == 3 && !lv_cru_vlimit_act) {
                if (vs_toil_lim_u16 < vs_filt_u16)
                    cruise_set_speed = vs_toil_lim_u16;
                else
                    cruise_set_speed = vs_filt_u16;
                cruise_fsm_state = 5;
            }
        } else if (b_FD18_9 && (req_cru == 2 || req_cru == 4)) {
            if (v_400C4 >= t_min_fgr_const) {
                b_FD18_9 = 0;
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
            }
        } else {
            b_FD18_9 = 0;
            if (req_cru == 2) {
                if (b_FD18_11) {
                    cruise_set_speed = add_u16_sat(cruise_set_speed, 0x0080);
                    if (cruise_set_speed > vs_toil_lim_u16)
                        cruise_set_speed = vs_toil_lim_u16;
                    if (abs_s16_to_u16(vs_dif_cru) >= (uint16)c_vs_dif_max_cru << 4)
                        cruise_fsm_state = 2;
                    else if (cruise_fsm_state == 1)
                        vs_sp_cru = cruise_set_speed;
                    b_FD18_11 = 0;
                }
            } else if (req_cru == 3) {
                if (b_FD18_11) {
                    cruise_set_speed = sub_u16_sat(cruise_set_speed, 0x0080);
                    if (cruise_set_speed < c_vs_min_cru)
                        cruise_set_speed = c_vs_min_cru;
                    if (abs_s16_to_u16(vs_dif_cru) >= (uint16)c_vs_dif_max_cru << 4)
                        cruise_fsm_state = 2;
                    else if (cruise_fsm_state == 1)
                        vs_sp_cru = cruise_set_speed;
                    b_FD18_11 = 0;
                }
            } else if (req_cru == 4) {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
            } else if (req_cru == 6) {
                cruise_fsm_state = 5;
                b_FD18_8 = 0;
            } else {
                if (lv_cru_vlimit_act)
                    out = vs_max_lim_u16;
                else
                    out = vs_toil_lim_u16;
                if (out < cruise_set_speed) {
                    cruise_set_speed = out;
                    cruise_fsm_state = 4;
                }
            }
        }
    } else if (cruise_fsm_state == 3) {
        if (req_cru != 4 && req_cru != 2) {
            if (vs_toil_lim_u16 < vs_filt_u16)
                cruise_set_speed = vs_toil_lim_u16;
            else
                cruise_set_speed = vs_filt_u16;
            b_FD18_8 = 1;
        }
    } else if (cruise_fsm_state == 5) {
        if (req_cru != 6) {
            if (vs_filt_u16 < c_vs_min_cru)
                cruise_set_speed = c_vs_min_cru;
            else
                cruise_set_speed = vs_filt_u16;
            b_FD18_8 = 1;
        }
    } else {
        b_FD18_8 = 1;
    }

    if (st != cruise_fsm_state) {
        v_406D4 = n_vs_cru;
        t_ctl_cru = 0;
    }
    fac_vs_ctl_cru = 0x80;
    fac_vs_lgrd_cru = 0xFF;
    vs_sp_dif_cru = 0;

    if (cruise_fsm_state == 0) {
        if (!lv_cru_overt_act)
            vs_sp_cru = 0;
        t_ctl_cru = 0;
        v_400C4 = 0;
    } else if (cruise_fsm_state == 1) {
        t_ctl_cru = 0;
        if (v_400C4 < 0xFF)
            v_400C4++;
    } else {
        vs_sp_dif_cru = sub_u16_s16_sat(vs_sp_cru, cruise_set_speed);
        switch (cruise_fsm_state) {
        case 4:
            goto st_4;
        case 3:
            v_406CE = c_ac_pos_cru_ac;
            tab_axis_x_u8(ldpm_n_21, n_32);
            tab_axis_y_u8(ldpm_pvs_cru_1, cruise_pid_out >> 8);
            v_406CA = tab_map_u16(ip_ac_neg_cru_ac__n__pvs_cru);
            break;
        case 2:
            v_406CE = c_ac_pos_cru_tip;
            v_406CA = c_ac_neg_cru_tip;
            break;
        case 5:
            v_406CE = c_ac_pos_cru_deacc;
            v_406CA = c_ac_neg_cru_deacc;
            break;
        st_4:
            v_406CE = c_ac_pos_cru_resu;
            tab_axis_x_u8(ldpm_n_21, n_32);
            tab_axis_y_u8(ldpm_pvs_cru_1, cruise_pid_out >> 8);
            v_406CA = tab_map_u16(ip_ac_neg_cru_resu__n__pvs_cru);
            break;
        }
        tab_axis_x_u8(ldpm_t_ctl_cru_1, t_ctl_cru);
        switch (cruise_fsm_state) {
        case 5:
            if (state_cc == 0)
                goto dec_c0;
            fac_vs_ctl_cru = tab_curve_u8(ip_fac_ctl_cru_deacc__t_ctl_cru);
            break;
        case 4:
            fac_vs_ctl_cru = tab_curve_u8(ip_fac_ctl_cru_rest__t_ctl_cru);
            break;
        case 3:
            if (state_cc == 0)
                fac_vs_ctl_cru = tab_curve_u8(ip_fac_ctl_cc_cru_ac__t_ctl_cru);
            else
                fac_vs_ctl_cru = tab_curve_u8(ip_fac_ctl_cru_ac__t_ctl_cru);
            break;
        dec_c0:
            fac_vs_ctl_cru = tab_curve_u8(ip_fac_ctl_cc_cru_deacc__tctlcru);
            break;
        }
        if (cruise_fsm_state == 3 || cruise_fsm_state == 4) {
            fac_vs_lgrd_cru = add_u8_sat(c_fac_ac_pos_cru, mul_u16_shr8((uint8)(0xFF - c_fac_ac_pos_cru),
                div_frac_u8_sat(sub_u16_sat(c_vs_ac_max_cru, vs_sp_cru >> 7), c_vs_ac_max_cru - c_vs_ac_min_cru)));
        }
        if (cruise_fsm_state == 2 || cruise_fsm_state == 4) {
            tab_axis_x_u16(ldpm_vs_sp_dif_cru_1, vs_sp_dif_cru + 0x8000);
            if (cruise_fsm_state != 4)
                fac_vs_lgrd_cru = mul_u16_shr8(fac_vs_lgrd_cru, tab_curve_u8(ip_fac_lgrd_cru_tip__vs_sp_dif));
            else
                fac_vs_lgrd_cru = mul_u16_shr8(fac_vs_lgrd_cru, tab_curve_u8(ip_fac_lgrd_cru_rest__vs_sp_dif));
        }
        if ((b_FD18_8 && cruise_set_speed > vs_sp_cru) || (!b_FD18_8 && cruise_fsm_state == 3)) {
            if (vs_dif_cru <= c_vs_dif_max_ac_cru) {
                if (b_FD18_8 && abs_s16_to_u16(vs_sp_dif_cru) <= v_406CE) {
                    v_406CE = v_406CE >> 2;
                    if (abs_s16_to_u16(vs_sp_dif_cru) > v_406CE) {
                        vs_sp_cru = add_u16_sat(vs_sp_cru, v_406CE);
                    } else {
                        vs_sp_cru = cruise_set_speed;
                        cruise_fsm_state = 1;
                    }
                } else {
                    vs_sp_cru = add_u16_sat(vs_sp_cru, mul_u16_q15_sat(v_406CE, (uint16)fac_vs_ctl_cru * fac_vs_lgrd_cru));
                    if (vs_toil_lim_u16 > vs_max_lim_u16 || lv_cru_vlimit_act) {
                        if (vs_sp_cru > vs_max_lim_u16)
                            vs_sp_cru = vs_max_lim_u16;
                    } else {
                        if (vs_sp_cru > vs_toil_lim_u16)
                            vs_sp_cru = vs_toil_lim_u16;
                    }
                }
            }
        } else {
            if (vs_dif_cru >= c_vs_dif_min_ac_cru) {
                if (b_FD18_8 && abs_s16_to_u16(vs_sp_dif_cru) <= v_406CA) {
                    v_406CA = v_406CA >> 2;
                    if (abs_s16_to_u16(vs_sp_dif_cru) > v_406CA) {
                        vs_sp_cru = sub_u16_sat(vs_sp_cru, v_406CA);
                    } else {
                        vs_sp_cru = cruise_set_speed;
                        cruise_fsm_state = 1;
                    }
                } else {
                    vs_sp_cru = sub_u16_sat(vs_sp_cru, mul_u16_q15_sat(v_406CA, (uint16)fac_vs_ctl_cru * fac_vs_lgrd_cru));
                    if (vs_sp_cru < c_vs_min_cru)
                        vs_sp_cru = c_vs_min_cru;
                }
            }
        }
        if (t_ctl_cru < 0xFF)
            t_ctl_cru++;
        v_400C4 = 0;
    }

    if (req_cru == 0 || lv_cru_fatal_err || lv_cru_overt_act) {
        vs_dif_cru = 0;
        vs_dif_i_cru = 0;
        v_400B9 = 0;
        cruise_pid_out = 0;
        b_FD18_13 = 0;
    } else {
        tab_axis_x_u16(ldp_vs_fil__pvs_max_cru, vs_filt_u16);
        v_406BE = tab_curve_u16(ip_pvs_max_cru__vs_fil);
        err = sub_u16_s16_sat(vs_sp_cru, vs_filt_u16);
        if (abs_s16_to_u16(err) < c_vs_dif_rng_cru) {
            vs_dif_cru = mulfrac_s16(err, (uint16)c_fac_vs_dif_rng_cru << 8);
        } else {
            tmp = sub_u16_sat(c_vs_dif_rng_cru, mulfrac_u16(c_vs_dif_rng_cru, (uint16)c_fac_vs_dif_rng_cru << 8));
            if (err > 0)
                vs_dif_cru = sub_s16_sat_lo(err, tmp);
            else
                vs_dif_cru = add_s16_sat_hi(tmp, err);
        }
        tab_axis_x_u16(ldpm_vs_sp_cru_1, vs_sp_cru);
        tab_axis_y_u16(ldp_vs_dif_cru, vs_dif_cru + 0x8000);
        st = 0;
        if (v_400B9 == 2) {
            if (req_cru == 1) {
                v_400B9 = 1;
            } else {
                err = add_s16_sat(div_s16_u16_sat(vs_dif_i_cru, tab_curve_u16(ip_t_rst_cru__vs_sp_cru)),
                                  vs_dif_cru >> 5);
                err = add_s16_sat_hi(c_vs_dif_delta_i, err);
                if ((cruise_fsm_state == 1 && cruise_pid_out < v_406BE && cruise_pid_out > c_thr_is)
                    || (cruise_fsm_state == 5 && err >= 0)) {
                    vs_dif_i_cru = add_s16_sat(vs_dif_cru >> 4, vs_dif_i_cru);
                }
            }
        } else if (cruise_fsm_state != 0) {
            v_400B9 = 2;
            if (c_vs_i_ac_max_fgr < ac_cru) {
                tmp = 0;
            } else {
                if (lv_cru_vlimit_act)
                    tmp = (uint16)c_vs_i_fac_max_cru_vs_lim << 8;
                else
                    tmp = (uint16)c_vs_i_fac_max_cru << 8;
                if ((sint16)ac_cru > 0)
                    tmp = sub_u16_sat(tmp, muldiv_u16_sat(tmp, ac_cru, c_vs_i_ac_max_fgr));
            }
            lsh_diag_res_tmp = tab_curve_u16(ip_t_rst_cru__vs_sp_cru);
            x_E378 = tab_map_u16(ip_fac_prop_cru__vs_sp_cru__vs_d);
            tmp = muldiv_u16_sat(mulfrac_u16(pvs_max, tmp), lsh_diag_res_tmp, x_E378);
            if (tmp > 0x7FFF) {
                vs_dif_i_cru = 0x7FFF;
            } else {
                vs_dif_i_cru = (sint16)tmp;
            }
            st = 1;
        } else {
            vs_dif_i_cru = 0;
        }

        if (v_400B9 == 2) {
            tmp = tab_map_u16(ip_fac_prop_cru__vs_sp_cru__vs_d);
            err = mul_s16_shr5_sat(vs_dif_cru, tmp);
            err = add_s16_sat(err, muldiv_s16_sat(tmp, vs_dif_i_cru, tab_curve_u16(ip_t_rst_cru__vs_sp_cru)));
            if (err > 0)
                out = err << 1;
            else
                out = 0;
            if (st != 0) {
                if (c_ac_neg_cru_ac > ac_cru && (!opst_puc || vs_sp_cru >= vs_filt_u16)) {
                    tmp = tab_curve_u16(ip_pvs_min_set_cru__vs_sp_cru);
                    if (out < tmp) {
                        out = tmp;
                        vs_dif_i_cru = sub_s16_sat(muldiv_s16_sat(lsh_diag_res_tmp, tmp >> 1, x_E378),
                                              mul_s16_u16_sat(vs_dif_cru, lsh_diag_res_tmp) >> 5);
                    }
                }
            } else {
                if (out > cruise_pid_out) {
                    tmp = add_u16_sat(cruise_pid_out, c_pvs_lgrd_cru);
                    if (tmp < out)
                        out = tmp;
                } else {
                    tmp = sub_u16_sat(cruise_pid_out, c_pvs_lgrd_cru);
                    if (tmp > out)
                        out = tmp;
                }
            }
            if (out > v_406BE)
                out = v_406BE;
            if (cruise_fsm_state == 1) {
                if (v_400C4 < c_t_min_sa_cru) {
                    b_FD18_13 = 0;
                    if (out < c_thr_is)
                        cruise_pid_out = c_thr_is;
                    else
                        cruise_pid_out = out;
                } else if (!b_FD18_13) {
                    if (vs_dif_cru < c_vs_dif_min_is_cru && out < c_thr_is) {
                        cruise_pid_out = 0;
                        b_FD18_13 = 1;
                    } else if (out < c_thr_is) {
                        cruise_pid_out = c_thr_is;
                    } else {
                        cruise_pid_out = out;
                    }
                } else if (vs_dif_cru > c_vs_dif_max_is_cru) {
                    b_FD18_13 = 0;
                    if (out < c_thr_is)
                        cruise_pid_out = c_thr_is;
                    else
                        cruise_pid_out = out;
                }
            } else {
                b_FD18_13 = 0;
                if (cruise_fsm_state == 2 && cruise_set_speed <= vs_sp_cru && out < c_thr_is && cruise_pid_out > c_thr_is)
                    cruise_pid_out = c_thr_is;
                else
                    cruise_pid_out = out;
            }
        } else {
            b_FD18_13 = 0;
            if (v_400B9 == 1) {
                if (cruise_pid_out > pvs_av_cor) {
                    tab_axis_x_u8(ldp_n_32, n_32);
                    cruise_pid_out = sub_u16_sat(cruise_pid_out, tab_curve_u16(ip_pvs_dec_cru__n_32));
                } else {
                    cruise_pid_out = 0;
                    v_400B9 = 0;
                }
            } else {
                cruise_pid_out = 0;
                vs_dif_cru = 0;
                vs_dif_i_cru = 0;
            }
        }
    }
    v_400C1 = 9;
}

extern uint32 divmod_u32_u16(uint32 num, uint16 den);
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern uint16 f_5114A(uint16 a, uint16 b);
extern const uint16 c_6D0E6[];
extern const uint16 c_acr_diag_vs_fil_max; /* 430069: 0x700C4 */
extern const uint16 c_t_vs_min_diag; /* 430069: 0x70926 */
extern const uint16 c_vs_fac; /* 430069: 0x70A1A */
extern const uint16 c_vs_max_diag; /* 430069: 0x70A20 */
extern const uint8 c_maf_vs_min_diag; /* 430069: 0x70BD9 */
extern const uint8 c_n_vs_min_diag; /* 430069: 0x70C28 */
extern const uint8 c_vs_max_cat; /* 430069: 0x70DD3 */
extern const uint8 c_vs_max_cycnr; /* 430069: 0x70DD7 */
extern const uint8 c_vs_max_hys; /* 430069: 0x70DD9 */
extern const uint8 c_vs_min_cat; /* 430069: 0x70DE2 */
extern uint16 v_411D4;
extern volatile uint16 v_411C4;
extern uint8 x_E33B;
extern uint32 x_u32_E378;
extern bit b_FDAC_2, b_FDAC_3, b_FDAC_4;

/* Compute filtered vehicle speed and odometer distance from wheel pulses. */
void vlim_wheel_speed_calc(void) /* 430069: 0x5D12C */
{
#if SW_GEN >= 430055
    uint16 km;
#endif
    uint8 lim;

    if (vs_mes >= 3) {
        vs = clamp_u16(muldiv_u16_sat(vs_mes, 0x0E10, c_vs_fac), 0, 0x00FF);
        x_u32_E378 = divmod_u32_u16((uint32)vs_mes * 1000UL + v_411BE, c_vs_fac);
        v_411C0 = add_u16_sat(v_411C0, lsh_diag_res_tmp);
        v_411BE = x_E378;
#if SW_GEN >= 430055
        if (opst_stop) {
            v_411CE = add_u16_sat(v_411CE, lsh_diag_res_tmp);
            if (v_411CE >= 1000) {
                v_411CE = v_411CE - 1000;
                v_411D2++;
                if (v_411D2 < 1)
                    v_411D2 = 0xFFFF;
            }
        } else {
            v_411CC = add_u16_sat(v_411CC, lsh_diag_res_tmp);
            if (v_411CC >= 1000) {
                v_411CC = v_411CC - 1000;
                v_411D0++;
                if (v_411D0 < 1)
                    v_411D0 = 0xFFFF;
            }
        }
#endif
        if (flag_igk_on && !opst_stop) {
            if (b_FD42_11) {
                x_u32_E378 = divmod_u32_u16((uint16)(vs_mes + v_411C2), c_vs_fac);
                v_411C4 = add_u16_sat(v_411C4, lsh_diag_res_tmp);
                v_411C2 = x_E378;
            } else {
                v_411C2 = 0;
            }
        }
    } else {
        vs = 0;
    }

    if (flag_igk_on) {
        if (vs == 0) {
            if (n_32 >= c_n_vs_min_diag && maf_high_byte >= c_maf_vs_min_diag &&
                (cyl_fuel_cut_mask & 0x003F) == 0 && (inh_swi_iv & 0x1FFF) == 0) {
                if (v_411D4 >= c_t_vs_min_diag) {
                    fmon_fault_type = 8;
                    FLT_REPORT(FLT_004, c_6D0E6, flt_vs_sensor)
                } else {
                    v_411D4++;
                }
            } else {
                v_411D4 = 0;
            }
        } else {
            v_411D4 = 0;
            FLT_REPORT(FLT_004, c_6D0E6, flt_vs_sensor)
        }
    } else {
        v_411D4 = 0;
    }

    if (!cfg_can_asc_present || flt_can_rx_slot3 || lv_err_wheel) {
        if (flt_vs_sensor) {
            flag_vs_valid = 1;
            vs_filt_u16 = 0;
            vs = 0;
        } else {
            flag_vs_valid = 0;
        }
    } else if (flt_vs_sensor) {
        flag_vs_valid = 0;
        if (vs_filt_u16 >= 0x7F80)
            vs = 0xFF;
        else if (vs_filt_u16 < c_acr_diag_vs_fil_max)
            vs = 0;
        else
            vs = vs_filt_u16 >> 7;
    } else {
        if (absdiff_u16(vs_filt_u16, (uint16)vs << 7) > c_vs_max_diag) {
            lv_diag_vplaus = 1;
            flag_vs_valid = 1;
        } else {
            lv_diag_vplaus = 0;
            flag_vs_valid = 0;
        }
    }

    tab_axis_x_u8_idx(0x001D00E6UL, vs);
    v_403F4 = tab_curve_u8_idx(id_n_max_cycnr__vs);

    if (b_FD50_9) {
        lim = c_vs_max_toil_max;
    } else if (cfg_trans_auto) {
        lim = (c_vs_max_at_1 < vs_lim_kph) ? c_vs_max_at_1 : vs_lim_kph;
    } else {
        lim = (c_vs_max_mt_1 < vs_lim_kph) ? c_vs_max_mt_1 : vs_lim_kph;
    }
#if SW_GEN >= 430055
    if (lv_gp) {
        if (lim < c_vs_max_amt)
            ;
        else
            lim = c_vs_max_amt;
    }
#endif
    vs_max_lim_u16 = (uint16)lim << 7;

    if (lv_cru_fatal_err) {
        v_406B8 = vs_max_lim_u16;
    } else {
        if (lv_cru_vlimit_act) {
            v_406B8 = vs_sp_cru;
        } else {
            if (cfg_trans_auto)
                lim = (c_vs_max_at_1 < vs_lim_kph) ? c_vs_max_at_1 : vs_lim_kph;
            else
                lim = (c_vs_max_mt_1 < vs_lim_kph) ? c_vs_max_mt_1 : vs_lim_kph;
#if SW_GEN >= 430055
            if (lv_gp) {
                if (lim < c_vs_max_amt)
                    ;
                else
                    lim = c_vs_max_amt;
            }
#endif
            v_406B8 = (uint16)lim << 7;
        }
        v_406B8 = add_u16_sat(v_406B8, (uint16)c_vs_max_add << 4);
    }

    if (n_32 > c_n_min_vs_max && ((uint16)vs << 7) > v_406B8) {
        lv_vs_max_fcut = 1;
        if (!b_FDAC_4) {
            x_E422 = 0;
            b_FDAC_5 = 0;
            b_FDAC_4 = 1;
        }
        if (!b_FDAC_5) {
            switch (i_FDAC & 0x000F) {
            case 0:
            case 1:
                b_FDAC_1 = 1;
                b_FDAC_6 = 1;
                x_E422 = c_vs_max_cycnr;
                b_FDAC_5 = 1;
                break;
            case 2:
            case 3:
                b_FDAC_2 = 1;
                v_4047D++;
                x_E422 = c_vs_max_cycnr;
                b_FDAC_5 = 1;
                break;
            case 6:
            case 7:
                if (v_4047D == 0x0D) {
                    b_FDAC_3 = 1;
                    v_401AF |= 2;
                    if (v_401AF == 0) {
                        flag_afterrun_req = 1;
                        if (!flag_ds2_relay_ovr)
                            flag_afterrun_out = 1;
                    } else {
                        flag_afterrun_req = 0;
                        if (!flag_ds2_relay_ovr)
                            flag_afterrun_out = 0;
                    }
                } else {
                    v_4047D++;
                    x_E422 = c_vs_max_cycnr;
                    b_FDAC_5 = 1;
                }
                break;
            }
        }
    } else if (lv_vs_max_fcut && ((uint16)vs << 7) < sub_u16_sat(v_406B8, (uint16)c_vs_max_hys << 7)) {
        if (b_FDAC_4) {
            x_E422 = 0;
            b_FDAC_5 = 0;
            b_FDAC_4 = 0;
        }
        if (!b_FDAC_5) {
            switch (i_FDAC & 0x000F) {
            case 1:
            case 2:
            case 3:
                lv_vs_max_fcut = 0;
#if SW_GEN >= 430055
                _atomic(1);
#endif
                _bfld(i_FDAC, 0x003F, 0);
                x_E422 = 0;
                b_FDAC_6 = 0;
                break;
            case 6:
            case 7:
                v_4047D--;
                if (v_4047D == 0)
                    b_FDAC_2 = 0;
                x_E422 = c_vs_max_cycnr;
                b_FDAC_5 = 1;
                break;
            case 14:
            case 15:
                v_401AF &= ~2;
                if (v_401AF == 0) {
                    flag_afterrun_req = 1;
                    if (!flag_ds2_relay_ovr)
                        flag_afterrun_out = 1;
                } else {
                    flag_afterrun_req = 0;
                    if (!flag_ds2_relay_ovr)
                        flag_afterrun_out = 0;
                }
                v_4047D--;
                b_FDAC_3 = 0;
                x_E422 = c_vs_max_cycnr;
                b_FDAC_5 = 1;
                break;
            }
        }
    }

    fcut_pattern();
    if (vs <= c_vs_max_cat && vs >= c_vs_min_cat) {
        cat_diag_err_1 &= 0xDF;
        cat_diag_err_2 &= ~0x20;
    } else {
        cat_diag_err_1 |= 0x20;
        cat_diag_err_2 |= 0x20;
    }

#if SW_GEN >= 430055
    if (b_FD20_0 && v_406FC != 0xFFFF)
        km = v_406FC;
    else
        km = v_41162;
    km = ((uint32)f_5114A(km, t_km_ctr_as) * 10UL < 0xFFFFUL)
        ? (uint16)((uint32)f_5114A(km, t_km_ctr_as) * 10UL) : 0xFFFF;
    if (absdiff_u16(km, add_u16_sat(v_411D2, v_411D0)) >= 11) {
        v_411CE = 0;
        v_411CC = 0;
        v_411D2 = 0;
        v_411D0 = km;
    }
    km_ctr_supp_st = v_411D0;
#endif
}
