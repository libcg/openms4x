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

extern const uint16 c_km_ctr_sub;
extern const uint16 c_km_ctr_supp_st;  /* 430069: 0x706EC */
extern const uint16 c_n_max_lgrd_dec;  /* 430069: 0x707AC */
extern const uint16 c_n_max_lgrd_diag; /* 430069: 0x707AE */
extern const uint16 c_vs_sp_cru_max;   /* 430069: 0x70A2C */
extern const uint16 t_km_ctr_as;       /* 430069: 0x70EA4 */
extern const uint8 c_abc_max_msw_tog;  /* 430069: 0x70A9C */
extern const uint8 c_conf_bts;         /* 430069: 0x70B17 */
extern const uint8 c_conf_cru_main_swi;
extern const uint8 c_fac_vs_fil;            /* 430069: 0x70B91 */
extern const uint8 c_n_max_etc_lih;         /* 430069: 0x70BFA */
extern const uint8 c_n_max_hys_diag;        /* 430069: 0x70BFE */
extern const uint8 c_n_max_hys_ti_cor_diag; /* 430069: 0x70C02 */
extern const uint8 c_n_max_max_add;         /* 430069: 0x70C06 */
extern const uint8 c_n_max_min_diag;        /* 430069: 0x70C07 */
extern const uint8 c_toil_hys_max;
extern const uint8 c_toil_max;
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
extern bit b_FD0A_13, b_FD0A_14, b_FD0A_15, b_FD0C_0, b_FD0C_3;
extern uint16 pvs_av; /* 430069: 0xE0FE */
extern uint16 tps_av;
extern uint16 x_u16_E378;
extern uint16 i_FDAE;
extern uint16 v_40F5C;
extern uint16 v_40F5E;
extern uint16 v_40F60;
extern uint16 v_40F62;
extern uint16 v_40F64;
extern uint8 v_u8_arr_4004E[], v_u8_arr_40051[], v_40101;

extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint16 v, uint16 n);

void vs_max_limit(void) /* 430069: 0x1BCA8; name inferred */
{
    b_FD18_12 = 0;
    vs_max_lim_u16 = ((cfg_trans_auto ? (sint16)c_vs_max_at_1 : (sint16)c_vs_max_mt_1) < (sint16)vs_lim_kph ?
               (cfg_trans_auto ? (sint16)c_vs_max_at_1 : (sint16)c_vs_max_mt_1) : (sint16)vs_lim_kph) << 7;
#if SW_VERSION == 430069
    if (b_FD20_12 && ((uint16)c_vs_max_amt << 7) < vs_max_lim_u16)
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
#if SW_VERSION == 430069
        if (b_FD20_12) {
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
#if SW_VERSION == 430069
    v_401B5 = (uint8)flag_clutch_pressed;
#endif
    fmon_load_fsm_state = 0;
    v_4076A = 0;
    v_40163 = 0;
    b_FD28_1 = 0;
}

#pragma c166cc swtab 6CC0A
/* far calibration objects of n_max_limit (limit of eng_n_max_lim and its ramp rate) */
void n_max_limit(void) /* 430069: 0x39F78; name inferred */
{
    uint8 t;
    if (b_FD14_15 || b_FD16_0 || (flt_maf_sensor && ((flag_brake_sw | flag_brake_test_sw) || flt_brake_sw_plaus)) ||
        ((b_FD26_14 || b_FD26_15) && pvs_av == 0))
        eng_n_max_lim = c_n_max_etc_lih;
    else
        eng_n_max_lim = 0xFF;
    if (b_FD16_1) {
        if (b_FD14_7 && pvs_av > 0) {
            tab_axis_x_u16(ldp_pvs_av__n_max_mtc_cur_off, pvs_av);
            t = tab_curve_u8(ip_n_max_mtc_cur_off__pvs_av);
            if (t < eng_n_max_lim)
                eng_n_max_lim = t;
        } else if (c_n_max_etc_lih < eng_n_max_lim)
            eng_n_max_lim = c_n_max_etc_lih;
    }
    if (b_FD08_2 && c_n_max_etc_lih_mon < eng_n_max_lim)
        eng_n_max_lim = c_n_max_etc_lih_mon;
    if (flt_vanos_any) {
        tab_axis_x_u8(ldpm_pvs_av_3, HI_BYTE(pvs_av));
        t = tab_curve_u8(ip_n_max_diag__pvs_av);
        if (t < eng_n_max_lim)
            eng_n_max_lim = t;
    }
#if SW_VERSION == 430069   /* no cfg_trans_smg record in 430037 */
    if (cfg_trans_smg && i_FB60 < eng_n_max_lim) {
        eng_n_max_lim = i_FB60;
        if (v_403FC == 0) {
            v_40F5C++;
            if (v_40F5C < 1)
                v_40F5C = 0xFFFF;
            v_40F5E = pvs_av;
            v_40F60 = tps_av;
            v_40F62 = idle_tq_reserve;
            v_40F64 = x_E0BA;
            v_403F8 = n_32;
            v_403F9 = i_FB5F;
            i_FDAE = 0;
            if (b_FD20_7)
                i_FDAE |= 1;
            if (can_rx_cruise_btn)
                i_FDAE |= 2;
            v_403FA = (uint8)i_FDAE;
            i_FDAE = 0;
            switch (i_FB58) {
            case 1: i_FDAE = 1; break;
            case 2: i_FDAE = 2; break;
            case 3: i_FDAE = 3; break;
            }
            switch (i_FB57) {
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
            if (v_403ED > eng_n_max_lim) {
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
        if (v_403F0 > v_403EE)
            v_403F0 = v_403EE;
    }
}

void amt_ctr_mon(void) /* 430069: 0x525BE; name inferred */
{
    CHK(b_FD0A_5, b_FDFC_11)
    CLR_INV(v_40036, v_4003B);
    if (v_40036 != 0) COPY_CHECK_FAIL();
    CLR_INV(v_4002A, v_4003C);
    CLR_INV(v_40037, v_4003D);
    if (v_40037 != 0) COPY_CHECK_FAIL();
#if SW_VERSION == 430069
    CHK(b_FD0A_6, b_FDFC_12)
    CHK(b_FD0A_7, b_FDFC_13)
    CLR_INV(v_40040, v_40042);
    CLR_INV(v_4002C, v_40041);
    CLR_INV(v_4003E, v_4003F);
    CLR_INV(v_4002D, v_40043);
    v_4002E = c_t_max_ctr_amt_diag_mon;
    v_40044 = ~c_t_max_ctr_amt_diag_mon;
    if (v_4002E != c_t_max_ctr_amt_diag_mon) COPY_CHECK_FAIL();
    CLR_INV(v_4002F, v_40045);
    CLR_INV(v_40030, v_40046);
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
   (v_40036) and the result b (v_4002A) of f_518F6 over v_4011B; with b_FD0A_13 and b_FD1E_12 the counter reloads from
   c_71301 and the debounce mon_l2_ctr_inc_check latches b_FD0A_5 when the v_40119/v_4011B pair is not a valid complement pair
   (or vb_adc_raw is above c_712F0 with b_FD0A_8); otherwise the counter runs down.  430069 then runs a second state
   machine (part 2: the selector i_FB58 against its last value v_4002F, the error code v_40030/v_40046, the debounce
   counters v_40031..v_40035) and a third debounce (b_FD0A_6, mon_l2_ctr_inc_check over v_4003E/v_4003F).  x_E006 marks entry
   (+7) and exit (doubled). */
extern uint8 f_518F6(uint8 a, uint8 b);
extern volatile uint8 x_u8_EF01;
extern uint8 i_FB55, i_FB5C, v_40119, v_4011B;
extern volatile uint8 v_400AE;
extern volatile uint16 ONES_FF1E;
extern bit b_FD1E_12, b_FD0A_0, b_FD0A_4, b_FD0A_8, b_FD20_6, b_FD22_13;
extern const uint8 c_7130C, c_71301, c_712F0, c_712E0, c_712EA;
#if SW_VERSION == 430069
extern const uint16 c_712DA;
extern const uint8 c_712FB, c_71307, c_71308, c_712FC, c_71309, c_71300, c_712FD, c_712FF, c_712FE, c_712F9, c_712DC,
    c_712E6;
#endif
#define CHECK_INV(v, inv) if ((uint8)~inv != v) COPY_CHECK_FAIL();
#define STORE_INV(v, inv, e) { v = e; inv = ~(e); if ((e) != v) COPY_CHECK_FAIL(); }
#define SET_ERR(code) { v_40030 = code; v_40046 = ~(uint8)(code); }
#pragma c166cc bytekeep on
/* Level-2 safety monitor for vehicle speed and inverted mirror checks. */
void vlim_l2_speed_monitor(void) /* 430069: 0x52684 */
{
#if SW_VERSION == 430069
    uint8 d, c; /* the part 2 debounce counters (430069 only) */
#endif
    uint8 b, a;
    x_E006 += 7;
#if SW_VERSION == 430069
    if (x_u8_EF01 & 0x80)
        b_FD0A_8 = 1;
    else
        b_FD0A_8 = 0;
#endif
    a = v_40036;
    CHECK_INV(v_40036, v_4003B)
    CHECK_INV(v_4002A, v_4003C)
    if (b_FD0A_5 ^ !b_FDFC_11)
        COPY_CHECK_FAIL();
#if SW_VERSION == 430037
    if (x_u8_EF01 & 0x80)
        b_FD0A_8 = 1;
    else
        b_FD0A_8 = 0;
#endif
    b = f_518F6(c_7130C, v_4011B);
    if (b_FD0A_13) {
        if (b_FD1E_12 && !b_FD0A_0) {
            if (!b_FD0A_5) {
                a = c_71301;
                if (b_FD22_12 || !b_FD22_13 || v_4011B == 0 || v_40119 + v_4011B != 0xFF ||
                    (vb_adc_raw > c_712F0 && b_FD0A_8)) {
                    if (mon_l2_ctr_inc_check(&v_40037, &v_4003D, c_712E0, c_712EA)) {
                        b_FD0A_5 = 1;
                        b_FDFC_11 = 0;
                        if (!b_FD0A_5)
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
    STORE_INV(v_40036, v_4003B, a)
    STORE_INV(v_4002A, v_4003C, b)
#if SW_VERSION == 430069
    if (b_FD0A_7 ^ !b_FDFC_13)
        COPY_CHECK_FAIL();
    STORE_INV(v_4002C, v_40041, f_518F6(c_7130C, i_FB5B))
    if (b_FD0A_7) {
        a = v_4002D;
        CHECK_INV(v_4002D, v_40043)
        b = v_4002E;
        CHECK_INV(v_4002E, v_40044)
        if (a != i_FB55) {
            a = i_FB55;
            b = c_712FB;
        }
        if (b != 0)
            b--;
        STORE_INV(v_4002D, v_40043, a)
        STORE_INV(v_4002E, v_40044, b)
        b = v_4002F;
        CHECK_INV(v_4002F, v_40045)
        a = i_FB58;
        switch (a) {
        case 0:
            if (can_rx_cruise_btn) {
                if (b_FD20_7) {
                    if (i_FB5B <= c_71307 && vs_filt_u16 < c_712DA)
                        SET_ERR(0)
                    else
                        SET_ERR(0x10)
                } else
                    SET_ERR(0x11)
            } else if (v_4002C < c_71308)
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
                if (c > c_712FC)
                    SET_ERR(0x20)
                else {
                    if (v_4002C > (v_400B3 > v_400AE ? (sint16)v_400B3 : (sint16)v_400AE) + c_71309) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_71300)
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
                if (c > c_712FD)
                    SET_ERR(0x20)
                else {
                    if (i_FB57 == 3) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_712FF)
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
                if (c > c_712FE)
                    SET_ERR(0x20)
                else {
                    if (v_4002C > (v_400B3 > v_400AE ? (sint16)v_400B3 : (sint16)v_400AE) + c_71309) {
                        d++;
                        if (d < 1)
                            d = (uint8)ONES_FF1E;
                    }
                    if (d > c_71300)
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
    if (b_FD0A_6 ^ !b_FDFC_12)
        COPY_CHECK_FAIL();
    CHECK_INV(v_40030, v_40046)
    a = v_40040;
    CHECK_INV(v_40040, v_40042)
    if (b_FD0A_13) {
        if (b_FD20_6 && !b_FD0A_4) {
            if (!b_FD0A_6) {
                a = c_712F9;
                if (v_40030 != 0 || v_4002E == 0 || (uint8)~f_51174(i_FB5B, i_FB55) != i_FB5C ||
                    (vb_adc_raw > c_712F0 && b_FD0A_8)) {
                    if (mon_l2_ctr_inc_check(&v_4003E, &v_4003F, c_712DC, c_712E6)) {
                        b_FD0A_6 = 1;
                        b_FDFC_12 = 0;
                        if (!b_FD0A_6)
                            COPY_CHECK_FAIL();
                    }
                } else
                    mon_l2_ctr_dec_check(&v_4003E, &v_4003F);
            } else {
                CLR_INV(v_4002C, v_40041);
            }
        } else if (a != 0)
            a--;
        else {
            CLR_INV(v_4002C, v_40041);
        }
    }
    STORE_INV(v_40040, v_40042, a)
#endif
    x_E006 += x_E006;
}
#pragma c166cc bytekeep off

void cru_mon(void) /* 430069: 0x52D08, 430037: 0x526D4; name inferred */
{
    uint16 e;
    uint8 c, a;
    x_E006 += 13;
    e = (uint16)b_FD0A_9;
    if (b_FD0A_9 ^ !b_FDFC_14) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if ((uint8)~v_4004F != v_4004C) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    c = v_4004D;
    if ((uint8)~v_40050 != v_4004D) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    if (b_FD0A_13) {
        a = cruise_pid_out >> 8;
        if (cruise_active_latch) {
            if (e == 0) {
                c = c_t_cru_inh_mon;
                if (!b_FD18_1 || b_FD0A_14 || x_E377 < c_vs_min_cru_mon) {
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
        b_FD0A_9 = e != 0;
        b_FDFC_14 = !nzw(e);
        if (b_FD0A_9 ^ nzw(e)) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        v_4004C = a;
        v_4004F = ~a;
        if (a != v_4004C) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
        v_4004D = c;
        v_40050 = ~c;
        if (c != v_4004D) {
            mon_l2_fault_latch = 1;
            mon_l2_fault_latch_inv = 0;
        }
    }
    x_E006 = x_E006 >> 2;
}

/* vlim_can_speed_latch (037 f37_1E4D8): latches the CAN value v_406F6 into v_40704 and its change against v_40706 into v_406FA;
 * sets b_FD1E_9 unless opst_stop (069 also opst_start) */
extern uint16 v_40704;
void vlim_can_speed_latch(void) /* 430069: 0x560A0 */
{
    v_40704 = v_406F6;
    v_406FA = v_40704 - v_40706;
#if SW_VERSION == 430069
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
#if SW_VERSION == 430037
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
#if SW_VERSION == 430069   /* no cfg_trans_smg branch in 430037 */
    if (cfg_trans_smg) {
        if (i_FB57 == 3)
            flag_clutch_pressed = 0;
        else
            flag_clutch_pressed = 1;
        b_FD28_1 = 1;
    } else
#endif
    {
#if SW_VERSION == 430037   /* 430037 compares the bit itself, no v_401B5 copy */
        if ((!cfg_trans_auto & b_FD70_6) != flag_clutch_pressed)
#else
        if (((!cfg_trans_auto & b_FD70_6) && v_401B5 == 0) || (!(!cfg_trans_auto & b_FD70_6) && v_401B5 != 0))
#endif
        {
            if (v_401B8 >= 4) {
                flag_clutch_pressed = !cfg_trans_auto & b_FD70_6;
#if SW_VERSION == 430069
                v_401B5 = (uint8)flag_clutch_pressed;
#endif
                b_FD28_1 = 1;
                v_401B8 = 0;
            } else
                v_401B8++;
        } else
            v_401B8 = 0;
        if (b_FDC4_2)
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
    } else if (b_FD16_14) {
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
        vs_filt_u16 = add_u16_sat(mulfrac_u16(v_406F4, v_40832),
                         add_u16_sat(mulfrac_u16(v_40836, v_40832), mulfrac_u16(vs_filt_u16, v_40834)));
        v_40836 = v_406F4;
    }
    if (v_400BD == 0) {
        v_400BD = 3;
        v_406BA = sub_u16_s16_sat(vs_filt_u16, v_406BC);
        v_406BC = vs_filt_u16;
    } else
        v_400BD--;
}

#pragma c166cc swtab off
uint8 cru_main_switch(void) /* 430069: 0x5D106; name inferred */
{
    if (c_conf_cru_main_swi == 0) {
        if (b_FDBA_14)
            return v_40101;
        if (can_rx_slot1_valid)
            return c_tam_sub;
        return v_40101;
    }
    return c_tam_sub;
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void km_ctr_supp_check(void) /* 430069: 0x5D66C; name inferred */
{
    v_411CA = v_411D0;
    v_411CE = 0;
    v_411CC = 0;
    if (v_411CA < c_km_ctr_supp_st) {
        b_FD50_11 = 1;
        fcut_req_mon_l2_a = 0x3F;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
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
   The speed/engine-speed ratio v_406B0 (clamped to 0x1FE0, its change in v_4082C) selects the gear window
   v_403ED / v_403EE (automatic cfg_trans_auto: from can_rx_gear_sel), the n-window step values when b_FD40_8 is clear, the
   detected gear (gear, v_401AE) and the rpm-based ceiling vs_lim_kph; then the limits vs_max_lim_u16 / v_406B8
   (vs_max_toil_limit in between).  430069 only: the b_FD20_12 clamp to c_vs_max_amt, the cfg_trans_smg gear map
   from can_rx_gear_sel (jump table 6C6F0) and the i_FB67 / i_FB68 gear report. */
#define TB_f58BE2_1   VSEL(0x001D00DF, 0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2   VSEL(0x001D1D2C, 0x001D1C60)   /* automatic: curve into v_403ED */
#define TB_f58BE2_3   VSEL(0x001D1D3B, 0x001D1C6F)   /* automatic: curve into v_403EE */
#define TB_f58BE2_4   VSEL(0x001D1D47, 0x001D1C7B)   /* manual: curve into v_403ED */
#define TB_f58BE2_5   VSEL(0x001D1D41, 0x001D1C75)   /* manual: curve into v_403EE */
#define TB_f58BE2_6   VSEL(0x001D0B32, 0x001D0A8E)   /* axis over v_4082A */
#define TB_f58BE2_7   VSEL(0x001D1970, 0x001D1724)   /* curve: detected gear */
#define TB_f58BE2_8   VSEL(0x001E125E, 0x001E1058)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9   VSEL(0x001E126A, 0x001E1064)   /* manual: rpm ceiling curve */
#if SW_VERSION == 430069
#define VS_MAX_GEAR(g)                                                         \
    {                                                                          \
        if (cfg_trans_auto)                                                          \
            g = c_vs_max_at_1 < vs_lim_kph ? c_vs_max_at_1 : vs_lim_kph;             \
        else                                                                   \
            g = c_vs_max_mt_1 < vs_lim_kph ? c_vs_max_mt_1 : vs_lim_kph;             \
        if (b_FD20_12 && g > c_vs_max_amt)                                     \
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
extern uint16 v_406B0, v_4082A, v_40828, v_40830, v_4115A, n_engine;
extern sint16 v_4082C;
extern uint32 vl_4082E;
extern uint8 v_403EA, v_403F3, v_403F4, v_401AD, v_401AE, i_FB67, i_FB68, x_E319;
extern const uint8 c_70BF8, c_70BFD, c_70BFF, c_70C01, c_70C0D, c_70B30;
extern const uint16 c_706A2, c_707B2, c_707C4, c_707C6, c_70A28;
extern bit b_FD16_15, b_FD18_0;
extern sint16 f_51B8E(uint16 a, uint16 b);
extern uint16 abs_s16_to_u16(uint16 a), sub_u16_sat(uint16 a, uint16 b);
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);

#if SW_VERSION == 430069
#pragma c166cc swtab 6C6F0
#endif
/* Compute current gear from engine-to-vehicle speed ratio and max gear limits. */
void vlim_gear_ratio_calc(void) /* 430069: 0x58BE2 */
{
    uint16 t;
    uint8 g;

    t = muldiv_u16_sat(n_engine, 0x80, vs_filt_u16);
    if (t > 0x1FE0)
        t = 0x1FE0;
    v_4082C = f_51B8E(t, v_406B0);
    v_406B0 = t;
    if (cfg_trans_auto) {
        if (can_rx_gear_sel == 7)
            v_403ED = v_403EE = c_70BF8;
        else {
            tab_axis_x_u8_idx(TB_f58BE2_1, gear);
            v_403ED = tab_curve_u8_idx(TB_f58BE2_2);
            v_403EE = tab_curve_u8_idx(TB_f58BE2_3);
        }
    } else {
        tab_axis_x_u8_idx(TB_f58BE2_1, gear);
        v_403ED = tab_curve_u8_idx(TB_f58BE2_4);
        v_403EE = tab_curve_u8_idx(TB_f58BE2_5);
    }
    if (flt_vs_sensor && flag_vs_valid && v_403ED > c_70C0D)
        v_403ED = c_70C0D;
    if (b_FD40_8 && v_403ED < x_E319)
        b_FD40_8 = 0;
    if (!b_FD40_8) {
        v_403EA = v_403ED;
        v_403EF = c_70BFD;
        v_403F5 = c_70C01;
        v_403F1 = sub_u8_sat(v_403EA, c_70BFF);
        v_403F0 = v_403EE;
        v_403F3 = v_403F4;
    }
    g = gear;
    if (cfg_trans_auto) {
        if (can_rx_gear_sel > 6)
            gear = 1;
        else
            gear = can_rx_gear_sel;
        v_401AE = gear;
    } else {
        if (opst_stop || opst_start)
            gear = 0;
        else {
            v_4082A = muldiv_u16_sat(v_406B0, 0x100, v_40830);
            tab_axis_y_u16_idx(TB_f58BE2_6, v_4082A);
            gear = tab_curve_u8_idx(TB_f58BE2_7);
            if (opst_puc && !flag_clutch_pressed && !b_FDC4_2 && !flag_brake_sw && !flt_brake_sw_plaus && gear == 2
                && abs_s16_to_u16(v_4082C) < c_707C6) {
                v_40826 = muldiv_u16_sat(v_406B0, 0x100, c_707C4);
                vl_4082E = lerp_u16_q16(vl_4082E, v_40826, (uint16)c_70B30 << 8);
                v_40828 = mul_u16_shr8_sat(v_40830, c_706A2);
            }
        }
        if (!flag_clutch_pressed)
            v_401AE = gear;
    }
    tab_axis_x_u8_idx(TB_f58BE2_1, gear);
    if (cfg_trans_auto)
        t = tab_curve_u16_idx(TB_f58BE2_8);
    else
        t = tab_curve_u16_idx(TB_f58BE2_9);
    if (flag_clutch_pressed || g != gear || sub_u16_sat(t, c_707B2) >= n_engine)
        vs_lim_kph = 0xFF;
    else if (vs_lim_kph == 0xFF && t < n_engine)
        vs_lim_kph = vs_filt_u16 >> 7;
    vs_max_toil_limit();
    if (b_FD50_9)
        g = c_vs_max_toil_max;
    else
        VS_MAX_GEAR(g)
    vs_max_lim_u16 = (uint16)g << 7;
    if (b_FD16_15)
        v_406B8 = vs_max_lim_u16;
    else {
        if (b_FD18_0)
            v_406B8 = v_4115A;
        else {
            VS_MAX_GEAR(g)
            v_406B8 = (uint16)g << 7;
        }
        v_406B8 = add_u16_sat(v_406B8, (uint16)c_vs_max_add << 4);
    }
    if (!b_FD1A_3) {
#if SW_VERSION == 430069
        if (!cfg_trans_smg)
            v_401AD = gear;
        else {
            switch (can_rx_gear_sel) {
            case 0:
                v_401AD = 0;
                break;
            case 1:
                v_401AD = 1;
                break;
            case 2:
                v_401AD = 2;
                break;
            case 3:
                v_401AD = 3;
                break;
            case 4:
                v_401AD = 4;
                break;
            case 5:
            case 6:
                v_401AD = 5;
                break;
            case 7:
                v_401AD = 1;
                break;
            default:
                v_401AD = 1;
            }
        }
#else
        v_401AD = gear;
#endif
    }
#if SW_VERSION == 430069
    if (cfg_trans_auto) {
        i_FB67 = gear;
        i_FB68 = 2;
    } else if (vs_filt_u16 < c_70A28) {
        i_FB67 = 0;
        i_FB68 = 0;
    } else if (flag_clutch_pressed) {
        if (i_FB68 == 0) {
            i_FB67 = 1;
            i_FB68 = 1;
        }
    } else {
        i_FB67 = gear;
        i_FB68 = 2;
    }
#endif
}
#if SW_VERSION == 430069
#pragma c166cc swtab off
#endif

extern uint16 abs_s16_to_u16(sint16 x);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern sint16 add_s16_sat_hi(uint16 a, sint16 b);
extern sint16 div_s16_u16_sat(sint16 a, uint16 b);
extern sint16 mulfrac_s16(sint16 a, uint16 b);
extern sint16 mul_s16_u16_sat(sint16 a, uint16 b);
extern uint8 mul_u16_shr8(uint16 a, uint16 b);
extern sint16 mul_s16_shr5_sat(sint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 sub_s16_sat_lo(sint16 a, uint16 b);

extern uint8 v_4007F, v_400BF, v_400C0, v_400C2, v_400C3, v_400C4, v_400FC;
extern uint16 v_406B0, v_406BE, v_406C8, v_406CA, v_406CE, v_406D4;
extern sint16 v_406C2, v_406C4;
extern uint16 v_41006, v_4115A, x_E34C;
extern volatile uint16 x_E378;
extern const uint16 c_700AE, c_700B0, c_700B2, c_700B4, c_700B6, c_700B8;
extern const uint16 c_7080C, c_70946, c_70A18, c_70A26;
extern const sint16 c_70A1E, c_70E98, c_70E9A, c_70E9C, c_70E9E;
extern const uint8 c_70B4F, c_70B90, c_70CAD, c_70DC1, c_70DC2, c_70DC3, c_70DC4, c_70DC8, c_70DC9, c_70E1D;
extern const sint8 c_70E23;
extern bit b_FD16_15, b_FD18_0, b_FD18_7, b_FD18_8, b_FD18_9, b_FD18_11, b_FD18_13;

extern uint8 i_FB52, i_FB53, i_FBEB, i_FBEC;
extern uint16 i_FDB0;
extern uint8 v_400C6, v_400C7, v_400C9, v_40100;
extern uint16 v_406B2, v_406B4, v_406C0, v_406D0;
extern const uint16 c_700AC, c_70808, c_7088E, c_70A2A;
extern const sint16 c_70E94, c_70E96, c_70EA0, c_70EA2;
extern const uint8 c_70A51, c_70A52, c_70A53, c_70A9A, c_70A9B, c_70B1B, c_70C1C, c_70C27;
extern const uint8 c_70C7D, c_70C7E, c_70CA4, c_70CAB, c_70CBC, c_70D8C, c_70DD1, c_70DD2, c_70DDA, c_70DDC;
extern const uint16 c_6DB0A[], c_6DB20[], c_6DB36[];
extern bit b_FD18_3, b_FD18_4;
extern bit b_FD18_10;
extern bit b_FD50_10, b_FD7E_4, b_FD7E_5;
extern bit b_FDAE_3, b_FDAE_6, b_FDAE_10, b_FDAE_11, b_FDAE_12, b_FDAE_13, b_FDAE_14;
extern bit b_FDB0_1, b_FDB0_2, b_FDB0_8, b_FDB0_10, b_FDB0_11, b_FDB0_12, b_FDB0_13, b_FDB0_14, b_FDB0_15;
extern bit b_FDBC_1, b_FDC0_10, b_FDC0_11;
extern bit b_FDC4_4, b_FDC4_5, b_FDC4_6;

extern void fmon_report(struct fmon *rec, const uint16 *def);

#define FLT_122 VSEL(122, 116)
#define FLT_123 VSEL(123, 117)
#define FLT_124 VSEL(124, 118)

extern const uint8 c_70C91;
extern void vlim_cruise_pid_step(void);

/* Cruise-control and road-speed-limiter diagnostic and mode state machine. */
void vlim_cruise_ctrl_fsm(void) /* 430069: 0x1B3FC, 430037: 0x1A9C8 */
{
    sint16 diff;
    uint8 vmax;

    if (b_FD9C_5) {
        if (igk_adc_raw <= c_70D8C) {
            v_400BA = 0;
            v_400BB = 0;
            b_FD18_1 = 0;
            v_400B8 = 0;
            v_400C7 = 0;
            b_FD18_10 = 0;
        }
        if (v_400BA >= c_70CBC) {
            if (b_FD7E_4) {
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
                            FLT_REPORT4(FLT_122, c_6DB0A, c_70A51, c_70A9A, b_FDC0_10)
                        }
                        if ((i_FB52 & 0x4A) != 0) {
                            if ((i_FB52 & 0x4A) == 0x4A) {
                                scratch_bit1 = 1;
                                fmon_fault_type = 8;
                            }
                            FLT_REPORT4(FLT_123, c_6DB20, c_70A52, c_70A9B, b_FDC0_11)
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
                                v_40100 = 4;
                                if (!b_FD18_12 && v_400C6 >= c_70C7E && v_400BB == 0x25 && v_400B8 > c_70C7D) {
                                    b_FD18_1 ^= 1;
                                    v_400B8 = 0;
                                }
                            } else if ((v_400BB & 2) != 0) {
                                cruise_cmd_state = 3;
                                v_40100 = 2;
                            } else if ((v_400BB & 0x48) != 0) {
                                cruise_cmd_state = 2;
                                v_40100 = 1;
                            } else if ((v_400BB & 0x90) != 0) {
                                cruise_cmd_state = 5;
                                v_40100 = 3;
                            } else {
                                cruise_cmd_state = 7;
                                v_40100 = 0;
                                b_FD18_11 = 1;
                            }
                        }
                    }
                } else {
                    v_400C9 = 4;
                    i_FB53 = i_FB52;
                }
            }
            b_FD7E_4 = 0;
            if (b_FD18_4 != b_FD18_3) {
                if (b_FD18_10) {
                    if (v_400C7 < c_70CA4) {
                        if (v_400C7 < c_70CAB) {
                            v_400B5 = add_u8_sat(v_400B5, c_70A53);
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
            if (v_400C7 > c_70CA4) {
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
                    FLT_CLR(v_410E0, FLT_124);
                }
            done_124:;
            }
            if (v_400C7 != 0xFF)
                v_400C7++;
            if (b_FDC0_12 || b_FDC0_10 || b_FDC0_11)
                b_FD18_6 = 1;
            if (b_FD18_6) {
                v_400BB = 0;
                b_FD18_1 = 0;
                v_400B8 = 0;
                cruise_cmd_state = 0;
                v_40100 = 7;
            } else {
                if (b_FD18_12) {
                    b_FD18_1 = 0;
                    v_400B8 = 0;
                } else if (c_70B1B != 0) {
                    b_FD18_1 = 1;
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
            v_40100 = 0;
        }
    } else {
        if (b_FD7E_4) {
            b_FD7E_4 = 0;
            b_FD9C_5 = 1;
        }
        cruise_cmd_state = 0;
        v_40100 = 0;
    }

    b_FD7E_5 = 0;
    i_FBEC = 0;
    i_FDAE = 0;
    i_FDB0 = 0;
    b_FDAE_14 = b_FD0C_4;
    b_FDAE_13 = flt_can_rx_slot3;
    b_FDAE_12 = flt_vs_sensor;
    b_FDAE_11 = flt_tps_plaus;
    b_FDAE_10 = flt_vanos_any;
    scratch_bit9 = b_FD50_10;
    b_FDAE_8 = b_FDC4_4 | b_FDC4_5 | b_FDC4_6;
    scratch_bit5 = b_FD26_8;
    scratch_bit4 = b_FDBA_12;
    b_FDAE_3 = b_FD18_6;
    scratch_bit2 = b_FDC4_2;
    scratch_bit0 = b_FD26_12;
    scratch_bit1 = b_FD26_13;
#if SW_VERSION == 430069
    b_FDAE_6 = b_FDC4_14 || b_FDBC_1;
#endif
    if (b_FD16_14)
        b_FDB0_8 = 1;
    else
        b_FDB0_8 = 0;
    b_FDB0_12 = vs_filt_u16 < c_70A2A;
    b_FDB0_13 = b_FD9A_15;
    b_FDB0_14 = flt_brake_sw_plaus;
    b_FDB0_15 = cruise_cmd_state == 0;
    b_FDB0_11 = b_FD18_7 & b_FD18_0;
    if (cruise_active_latch || v_400B9 == 1) {
        lam_diag_step_rdy = !b_FD18_7 && abs_s16_to_u16(v_406BA) > c_700AC;
        b_FDB0_10 = !cfg_trans_auto
#if SW_VERSION == 430069
            && !cfg_trans_smg
#endif
            && div_frac_u8_sat(absdiff_u16(v_406B0, v_406D4), v_406D4) > c_70C27;
    }
    if ((cruise_active_latch || v_400B9 == 1) && cruise_active_latch && v_400C2 != 0) {
        b_FDB0_4 = cruise_cmd_state == 1;
        lam_cat_mon_active = b_FD18_5;
        b_FDB0_2 = v_400BC >= c_70C91;
        if (b_FD18_7) {
            v_406D0++;
            diff = sub_u16_s16_sat(cruise_set_speed, vs_filt_u16);
            b_FDB0_1 = v_406D0 > c_7088E || diff < c_70E96 || diff > c_70E94;
        } else {
            v_406D0 = 0;
            b_FDB0_0 = v_406C2 > c_70EA0 || v_406C2 < c_70EA2;
        }
    }
    if ((i_FDAE & VSEL(0x7F7F, 0x7F3F)) != 0) {
        b_FD18_12 = 1;
        v_406B2 |= i_FDAE;
    }
    if ((i_FDB0 & 0xFF00) != 0 || (i_FDB0 & 0x001F) != 0) {
        v_406B4 |= i_FDB0;
    }
    b_FD16_15 = (i_FDAE & 0x7F00) != 0;
    if ((i_FDB0 & 0xFF00) != 0
        || (flag_brake_sw | flag_brake_test_sw)
        || (flag_clutch_pressed
#if SW_VERSION == 430069
            && !cfg_trans_smg
#endif
        )
        || b_FD18_12
        || !b_FD18_1
        || opst_stop
        || ((cfg_trans_auto
#if SW_VERSION == 430069
            || cfg_trans_smg
#endif
        ) && (can_rx_gear_sel == 0 || can_rx_gear_sel >= 6))) {
        v_400C2 = 0;
    } else if ((i_FDB0 & 0x001F) != 0) {
        v_400C2 = 1;
    } else {
        v_400C2 = 7;
    }

    if (v_400C2 != 7) {
        cruise_active_latch = 0;
        b_FD18_7 = 0;
        v_406C0 = 0;
        b_FD18_11 = 0;
        if (b_FD18_0) {
            if (b_FD16_15)
                b_FD18_0 = 0;
            else
                v_400C2 = 7;
        }
    } else if (cruise_active_latch) {
        if (b_FD18_0) {
            if (cruise_cmd_state == 3 || cruise_cmd_state == 6)
                v_400C2 = cruise_cmd_state;
            else
                v_400C2 = 7;
        } else if (b_FD18_7) {
            if (sub_u16_sat(v_406C0, c_70808) > v_41006 || v_41006 < c_70946) {
                v_400C2 = 5;
            } else if (cruise_cmd_state == 3 || cruise_cmd_state == 5 || cruise_cmd_state == 6) {
                v_400C2 = 7;
            } else {
                v_400C2 = cruise_cmd_state;
            }
            if (v_400C2 != 7) {
                b_FD18_7 = 0;
                vlim_cruise_pid_step();
            }
        } else if (cruise_fsm_state == 1 && cruise_cmd_state != 2 && cruise_cmd_state != 4 && v_41006 > cruise_pid_out && v_41006 > c_70946) {
            b_FD18_7 = 1;
            v_406C0 = cruise_pid_out;
            v_400C2 = 0;
        } else {
            v_400C2 = cruise_cmd_state;
        }
    } else {
        if (!b_FD18_0)
            v_406CC = cruise_set_speed;
        if (cfg_trans_auto)
            vmax = (c_70DD2 < vs_lim_kph) ? c_70DD2 : vs_lim_kph;
        else
            vmax = (c_70DDC < vs_lim_kph) ? c_70DDC : vs_lim_kph;
#if SW_VERSION == 430069
        if (b_FD20_12 && vmax > c_70DD1)
            vmax = c_70DD1;
#endif
#pragma c166cc widprot
        if (b_FD18_11 && vs_filt_u16 >= c_70A26
            && (cruise_cmd_state == 2 || cruise_cmd_state == 4 || (cruise_cmd_state == 5 && v_406CC >= c_70A26 && ((uint16)vmax << 7) >= v_406CC))) {
#pragma c166cc widprot off
            cruise_active_latch = 1;
            b_FD18_11 = 0;
            if (b_FD18_0) {
                if (cruise_cmd_state == 5 && v_406CC < cruise_set_speed) {
                    cruise_set_speed = v_406CC;
                    v_400C2 = 5;
                    cruise_fsm_state = 0;
                    v_400B9 = 0;
                    vlim_cruise_pid_step();
                } else {
                    v_400C2 = 7;
                }
            } else if (vs_filt_u16 <= vs_toil_lim_u16) {
                v_400C2 = cruise_cmd_state;
                vlim_cruise_pid_step();
            }
        } else {
            v_400C2 = 7;
        }
    }

    if (v_400C2 == 0 || v_400C2 == 1 || v_400C1 == 0)
        vlim_cruise_pid_step();
    else
        v_400C1--;

    if (b_FD18_0) {
        if (sub_u16_sat(vs_max_lim_u16, (uint16)c_70DDA << 4) > vs_filt_u16 || v_4007F < c_70C1C) {
            b_FD18_0 = 0;
            if (!cruise_active_latch) {
                cruise_set_speed = v_406CC;
                v_400C2 = 0;
                vlim_cruise_pid_step();
            }
        } else if (cruise_active_latch) {
            v_406CC = cruise_set_speed;
        }
    } else if (!b_FD16_15 && vs_filt_u16 >= vs_max_lim_u16 && v_4007F > c_70C1C) {
        b_FD18_0 = 1;
        if (b_FD18_7) {
            v_406CC = cruise_set_speed;
            cruise_set_speed = vs_max_lim_u16;
            cruise_active_latch = 0;
            b_FD18_7 = 0;
            v_406C0 = 0;
            b_FD18_11 = 0;
        } else if (!cruise_active_latch || cruise_set_speed >= vs_max_lim_u16) {
            v_406CC = cruise_set_speed;
            cruise_set_speed = vs_max_lim_u16;
        }
        v_400C2 = 5;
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
    if (v_400C2 == 0 || b_FD16_15 || b_FD18_7 || v_400C2 == 1) {
        cruise_fsm_state = 0;
    } else if (cruise_fsm_state == 0) {
        if (v_400C2 == 2 || v_400C2 == 4) {
            cruise_set_speed = v_4115A = vs_filt_u16;
            if (c_70E1D != 0) {
                cruise_fsm_state = 1;
                b_FD18_8 = 1;
                b_FD18_9 = 1;
            } else {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
                b_FD18_9 = 0;
            }
        } else if (v_400C2 == 5) {
            v_4115A = vs_filt_u16;
            cruise_fsm_state = 4;
            b_FD18_8 = 1;
            b_FD18_9 = 0;
        }
    } else if (b_FD18_8) {
        if (cruise_fsm_state == 4) {
            if (v_400C2 == 2) {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
                if (vs_toil_lim_u16 < vs_filt_u16)
                    cruise_set_speed = vs_toil_lim_u16;
                else
                    cruise_set_speed = vs_filt_u16;
                v_4115A = cruise_set_speed;
            } else if (v_400C2 == 3 && !b_FD18_0) {
                if (vs_toil_lim_u16 < vs_filt_u16)
                    cruise_set_speed = vs_toil_lim_u16;
                else
                    cruise_set_speed = vs_filt_u16;
                cruise_fsm_state = 5;
            }
        } else if (b_FD18_9 && (v_400C2 == 2 || v_400C2 == 4)) {
            if (v_400C4 >= c_70E1D) {
                b_FD18_9 = 0;
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
            }
        } else {
            b_FD18_9 = 0;
            if (v_400C2 == 2) {
                if (b_FD18_11) {
                    cruise_set_speed = add_u16_sat(cruise_set_speed, 0x0080);
                    if (cruise_set_speed > vs_toil_lim_u16)
                        cruise_set_speed = vs_toil_lim_u16;
                    if (abs_s16_to_u16(v_406C2) >= (uint16)c_70DC4 << 4)
                        cruise_fsm_state = 2;
                    else if (cruise_fsm_state == 1)
                        v_4115A = cruise_set_speed;
                    b_FD18_11 = 0;
                }
            } else if (v_400C2 == 3) {
                if (b_FD18_11) {
                    cruise_set_speed = sub_u16_sat(cruise_set_speed, 0x0080);
                    if (cruise_set_speed < c_70A26)
                        cruise_set_speed = c_70A26;
                    if (abs_s16_to_u16(v_406C2) >= (uint16)c_70DC4 << 4)
                        cruise_fsm_state = 2;
                    else if (cruise_fsm_state == 1)
                        v_4115A = cruise_set_speed;
                    b_FD18_11 = 0;
                }
            } else if (v_400C2 == 4) {
                cruise_fsm_state = 3;
                b_FD18_8 = 0;
            } else if (v_400C2 == 6) {
                cruise_fsm_state = 5;
                b_FD18_8 = 0;
            } else {
                if (b_FD18_0)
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
        if (v_400C2 != 4 && v_400C2 != 2) {
            if (vs_toil_lim_u16 < vs_filt_u16)
                cruise_set_speed = vs_toil_lim_u16;
            else
                cruise_set_speed = vs_filt_u16;
            b_FD18_8 = 1;
        }
    } else if (cruise_fsm_state == 5) {
        if (v_400C2 != 6) {
            if (vs_filt_u16 < c_70A26)
                cruise_set_speed = c_70A26;
            else
                cruise_set_speed = vs_filt_u16;
            b_FD18_8 = 1;
        }
    } else {
        b_FD18_8 = 1;
    }

    if (st != cruise_fsm_state) {
        v_406D4 = v_406B0;
        v_400C3 = 0;
    }
    v_400C0 = 0x80;
    v_400BF = 0xFF;
    v_406C8 = 0;

    if (cruise_fsm_state == 0) {
        if (!b_FD18_7)
            v_4115A = 0;
        v_400C3 = 0;
        v_400C4 = 0;
    } else if (cruise_fsm_state == 1) {
        v_400C3 = 0;
        if (v_400C4 < 0xFF)
            v_400C4++;
    } else {
        v_406C8 = sub_u16_s16_sat(v_4115A, cruise_set_speed);
        switch (cruise_fsm_state) {
        case 4:
            goto st_4;
        case 3:
            v_406CE = c_700B2;
            tab_axis_x_u8(VSEL(0x001D01EF, 0x001D01DC), v_4007F);
            tab_axis_y_u8(VSEL(0x001D01F3, 0x001D01E0), cruise_pid_out >> 8);
            v_406CA = tab_map_u16(VSEL(0x001E1516, 0x001E1260));
            break;
        case 2:
            v_406CE = c_700B8;
            v_406CA = c_700B0;
            break;
        case 5:
            v_406CE = c_700B4;
            v_406CA = c_700AE;
            break;
        st_4:
            v_406CE = c_700B6;
            tab_axis_x_u8(VSEL(0x001D01EF, 0x001D01DC), v_4007F);
            tab_axis_y_u8(VSEL(0x001D01F3, 0x001D01E0), cruise_pid_out >> 8);
            v_406CA = tab_map_u16(VSEL(0x001E1528, 0x001E1272));
            break;
        }
        tab_axis_x_u8(VSEL(0x001D034F, 0x001D0315), v_400C3);
        switch (cruise_fsm_state) {
        case 5:
            if (v_400FC == 0)
                goto dec_c0;
            v_400C0 = tab_curve_u8(VSEL(0x001D2782, 0x001D262F));
            break;
        case 4:
            v_400C0 = tab_curve_u8(VSEL(0x001D2787, 0x001D2634));
            break;
        case 3:
            if (v_400FC == 0)
                v_400C0 = tab_curve_u8(VSEL(0x001D2773, 0x001D2620));
            else
                v_400C0 = tab_curve_u8(VSEL(0x001D277D, 0x001D262A));
            break;
        dec_c0:
            v_400C0 = tab_curve_u8(VSEL(0x001D2778, 0x001D2625));
            break;
        }
        if (cruise_fsm_state == 3 || cruise_fsm_state == 4) {
            v_400BF = add_u8_sat(c_70B4F, mul_u16_shr8((uint8)(0xFF - c_70B4F),
                div_frac_u8_sat(sub_u16_sat(c_70DC1, v_4115A >> 7), c_70DC1 - c_70DC2)));
        }
        if (cruise_fsm_state == 2 || cruise_fsm_state == 4) {
            tab_axis_x_u16(VSEL(0x001D0E32, 0x001D0D64), v_406C8 + 0x8000);
            if (cruise_fsm_state != 4)
                v_400BF = mul_u16_shr8(v_400BF, tab_curve_u8(VSEL(0x001D2A73, 0x001D2920)));
            else
                v_400BF = mul_u16_shr8(v_400BF, tab_curve_u8(VSEL(0x001D2A6E, 0x001D291B)));
        }
        if ((b_FD18_8 && cruise_set_speed > v_4115A) || (!b_FD18_8 && cruise_fsm_state == 3)) {
            if (v_406C2 <= c_70E98) {
                if (b_FD18_8 && abs_s16_to_u16(v_406C8) <= v_406CE) {
                    v_406CE = v_406CE >> 2;
                    if (abs_s16_to_u16(v_406C8) > v_406CE) {
                        v_4115A = add_u16_sat(v_4115A, v_406CE);
                    } else {
                        v_4115A = cruise_set_speed;
                        cruise_fsm_state = 1;
                    }
                } else {
                    v_4115A = add_u16_sat(v_4115A, mul_u16_q15_sat(v_406CE, (uint16)v_400C0 * v_400BF));
                    if (vs_toil_lim_u16 > vs_max_lim_u16 || b_FD18_0) {
                        if (v_4115A > vs_max_lim_u16)
                            v_4115A = vs_max_lim_u16;
                    } else {
                        if (v_4115A > vs_toil_lim_u16)
                            v_4115A = vs_toil_lim_u16;
                    }
                }
            }
        } else {
            if (v_406C2 >= c_70E9C) {
                if (b_FD18_8 && abs_s16_to_u16(v_406C8) <= v_406CA) {
                    v_406CA = v_406CA >> 2;
                    if (abs_s16_to_u16(v_406C8) > v_406CA) {
                        v_4115A = sub_u16_sat(v_4115A, v_406CA);
                    } else {
                        v_4115A = cruise_set_speed;
                        cruise_fsm_state = 1;
                    }
                } else {
                    v_4115A = sub_u16_sat(v_4115A, mul_u16_q15_sat(v_406CA, (uint16)v_400C0 * v_400BF));
                    if (v_4115A < c_70A26)
                        v_4115A = c_70A26;
                }
            }
        }
        if (v_400C3 < 0xFF)
            v_400C3++;
        v_400C4 = 0;
    }

    if (v_400C2 == 0 || b_FD16_15 || b_FD18_7) {
        v_406C2 = 0;
        v_406C4 = 0;
        v_400B9 = 0;
        cruise_pid_out = 0;
        b_FD18_13 = 0;
    } else {
        tab_axis_x_u16(VSEL(0x001D14C4, 0x001D12B6), vs_filt_u16);
        v_406BE = tab_curve_u16(VSEL(0x001E3A50, 0x001E31F8));
        err = sub_u16_s16_sat(v_4115A, vs_filt_u16);
        if (abs_s16_to_u16(err) < c_70A18) {
            v_406C2 = mulfrac_s16(err, (uint16)c_70B90 << 8);
        } else {
            tmp = sub_u16_sat(c_70A18, mulfrac_u16(c_70A18, (uint16)c_70B90 << 8));
            if (err > 0)
                v_406C2 = sub_s16_sat_lo(err, tmp);
            else
                v_406C2 = add_s16_sat_hi(tmp, err);
        }
        tab_axis_x_u16(VSEL(0x001D0EA8, 0x001D0DDA), v_4115A);
        tab_axis_y_u16(VSEL(0x001D0EB4, 0x001D0DE6), v_406C2 + 0x8000);
        st = 0;
        if (v_400B9 == 2) {
            if (v_400C2 == 1) {
                v_400B9 = 1;
            } else {
                err = add_s16_sat(div_s16_u16_sat(v_406C4, tab_curve_u16(VSEL(0x001F06B4, 0x001E3B6E))),
                                  v_406C2 >> 5);
                err = add_s16_sat_hi(c_70DC3, err);
                if ((cruise_fsm_state == 1 && cruise_pid_out < v_406BE && cruise_pid_out > c_70946)
                    || (cruise_fsm_state == 5 && err >= 0)) {
                    v_406C4 = add_s16_sat(v_406C2 >> 4, v_406C4);
                }
            }
        } else if (cruise_fsm_state != 0) {
            v_400B9 = 2;
            if (c_70A1E < (sint16)v_406BA) {
                tmp = 0;
            } else {
                if (b_FD18_0)
                    tmp = (uint16)c_70DC9 << 8;
                else
                    tmp = (uint16)c_70DC8 << 8;
                if ((sint16)v_406BA > 0)
                    tmp = sub_u16_sat(tmp, muldiv_u16_sat(tmp, v_406BA, c_70A1E));
            }
            lsh_diag_res_tmp = tab_curve_u16(VSEL(0x001F06B4, 0x001E3B6E));
            x_E378 = tab_map_u16(VSEL(0x001E2240, 0x001E1F32));
            tmp = muldiv_u16_sat(mulfrac_u16(x_E34C, tmp), lsh_diag_res_tmp, x_E378);
            if (tmp > 0x7FFF) {
                v_406C4 = 0x7FFF;
            } else {
#pragma c166cc rvstore
                v_406C4 = (sint16)tmp;
#pragma c166cc rvstore off
            }
            st = 1;
        } else {
            v_406C4 = 0;
        }

        if (v_400B9 == 2) {
            tmp = tab_map_u16(VSEL(0x001E2240, 0x001E1F32));
            err = mul_s16_shr5_sat(v_406C2, tmp);
            err = add_s16_sat(err, muldiv_s16_sat(tmp, v_406C4, tab_curve_u16(VSEL(0x001F06B4, 0x001E3B6E))));
            if (err > 0)
                out = err << 1;
            else
                out = 0;
            if (st != 0) {
                if (c_70E23 > (sint16)v_406BA && (!opst_puc || v_4115A >= vs_filt_u16)) {
                    tmp = tab_curve_u16(VSEL(0x001E3A58, 0x001E3200));
                    if (out < tmp) {
                        out = tmp;
                        v_406C4 = sub_s16_sat(muldiv_s16_sat(lsh_diag_res_tmp, tmp >> 1, x_E378),
                                              mul_s16_u16_sat(v_406C2, lsh_diag_res_tmp) >> 5);
                    }
                }
            } else {
                if (out > cruise_pid_out) {
                    tmp = add_u16_sat(cruise_pid_out, c_7080C);
                    if (tmp < out)
                        out = tmp;
                } else {
                    tmp = sub_u16_sat(cruise_pid_out, c_7080C);
                    if (tmp > out)
                        out = tmp;
                }
            }
            if (out > v_406BE)
                out = v_406BE;
            if (cruise_fsm_state == 1) {
                if (v_400C4 < c_70CAD) {
                    b_FD18_13 = 0;
                    if (out < c_70946)
                        cruise_pid_out = c_70946;
                    else
                        cruise_pid_out = out;
                } else if (!b_FD18_13) {
                    if (v_406C2 < c_70E9E && out < c_70946) {
                        cruise_pid_out = 0;
                        b_FD18_13 = 1;
                    } else if (out < c_70946) {
                        cruise_pid_out = c_70946;
                    } else {
                        cruise_pid_out = out;
                    }
                } else if (v_406C2 > c_70E9A) {
                    b_FD18_13 = 0;
                    if (out < c_70946)
                        cruise_pid_out = c_70946;
                    else
                        cruise_pid_out = out;
                }
            } else {
                b_FD18_13 = 0;
                if (cruise_fsm_state == 2 && cruise_set_speed <= v_4115A && out < c_70946 && cruise_pid_out > c_70946)
                    cruise_pid_out = c_70946;
                else
                    cruise_pid_out = out;
            }
        } else {
            b_FD18_13 = 0;
            if (v_400B9 == 1) {
                if (cruise_pid_out > v_41006) {
                    tab_axis_x_u8(VSEL(0x001D0788, 0x001D06EF), v_4007F);
                    cruise_pid_out = sub_u16_sat(cruise_pid_out, tab_curve_u16(VSEL(0x001E3A26, 0x001E31CE)));
                } else {
                    cruise_pid_out = 0;
                    v_400B9 = 0;
                }
            } else {
                cruise_pid_out = 0;
                v_406C2 = 0;
                v_406C4 = 0;
            }
        }
    }
    v_400C1 = 9;
}

extern uint32 divmod_u32_u16(uint32 num, uint16 den);
extern uint16 f_51380(uint16 a, uint16 b, uint16 c);
extern uint16 clamp_u16(uint16 x, uint16 lo, uint16 hi);
extern uint16 f_5114A(uint16 a, uint16 b);
extern void f_5844A(void);
extern const uint16 c_6D0E6[];
extern const uint16 c_700C4, c_70926, c_70A1A, c_70A20;
extern const uint8 c_70BD9, c_70C28, c_70DD3, c_70DD7, c_70DD9, c_70DE2;
extern uint16 v_411C6, v_411D4;
extern volatile uint16 v_411C4;
extern uint8 v_40D25, v_40E93, x_E33B;
extern uint32 x_u32_E378;
extern bit b_FD42_11;
extern bit b_FDAC_1, b_FDAC_2, b_FDAC_3, b_FDAC_4, b_FDAC_5, b_FDAC_6;

#pragma c166cc swtab 6D07E
/* Compute filtered vehicle speed and odometer distance from wheel pulses. */
void vlim_wheel_speed_calc(void) /* 430069: 0x5D12C */
{
#if SW_VERSION == 430069
    uint16 km;
#endif
    uint8 lim;

    if (v_411C6 >= 3) {
        vs = clamp_u16(f_51380(v_411C6, 0x0E10, c_70A1A), 0, 0x00FF);
        x_u32_E378 = divmod_u32_u16((uint32)v_411C6 * 1000UL + v_411BE, c_70A1A);
        v_411C0 = add_u16_sat(v_411C0, lsh_diag_res_tmp);
        v_411BE = x_E378;
#if SW_VERSION == 430069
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
                x_u32_E378 = divmod_u32_u16((uint16)(v_411C6 + v_411C2), c_70A1A);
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
            if (v_4007F >= c_70C28 && x_E33B >= c_70BD9 &&
                (cyl_fuel_cut_mask & 0x003F) == 0 && (x_E47E & 0x1FFF) == 0) {
                if (v_411D4 >= c_70926) {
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

    if (!cfg_can_asc_present || flt_can_rx_slot3 || b_FD16_14) {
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
        else if (vs_filt_u16 < c_700C4)
            vs = 0;
        else
            vs = vs_filt_u16 >> 7;
    } else {
        if (absdiff_u16(vs_filt_u16, (uint16)vs << 7) > c_70A20) {
            b_FD50_10 = 1;
            flag_vs_valid = 1;
        } else {
            b_FD50_10 = 0;
            flag_vs_valid = 0;
        }
    }

    tab_axis_x_u8_idx(0x001D00E6UL, vs);
    v_403F4 = tab_curve_u8_idx(VSEL(0x001D1D32UL, 0x001D1C66UL));

    if (b_FD50_9) {
        lim = c_vs_max_toil_max;
    } else if (cfg_trans_auto) {
        lim = (c_vs_max_at_1 < vs_lim_kph) ? c_vs_max_at_1 : vs_lim_kph;
    } else {
        lim = (c_vs_max_mt_1 < vs_lim_kph) ? c_vs_max_mt_1 : vs_lim_kph;
    }
#if SW_VERSION == 430069
    if (b_FD20_12) {
        if (lim < c_vs_max_amt)
            ;
        else
            lim = c_vs_max_amt;
    }
#endif
    vs_max_lim_u16 = (uint16)lim << 7;

    if (b_FD16_15) {
        v_406B8 = vs_max_lim_u16;
    } else {
        if (b_FD18_0) {
            v_406B8 = v_4115A;
        } else {
            if (cfg_trans_auto)
                lim = (c_vs_max_at_1 < vs_lim_kph) ? c_vs_max_at_1 : vs_lim_kph;
            else
                lim = (c_vs_max_mt_1 < vs_lim_kph) ? c_vs_max_mt_1 : vs_lim_kph;
#if SW_VERSION == 430069
            if (b_FD20_12) {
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

    if (v_4007F > c_70C1C && ((uint16)vs << 7) > v_406B8) {
        b_FD9A_14 = 1;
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
                x_E422 = c_70DD7;
                b_FDAC_5 = 1;
                break;
            case 2:
            case 3:
                b_FDAC_2 = 1;
                v_4047D++;
                x_E422 = c_70DD7;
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
                    x_E422 = c_70DD7;
                    b_FDAC_5 = 1;
                }
                break;
            }
        }
    } else if (b_FD9A_14 && ((uint16)vs << 7) < sub_u16_sat(v_406B8, (uint16)c_70DD9 << 7)) {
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
                b_FD9A_14 = 0;
#if SW_VERSION == 430069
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
                x_E422 = c_70DD7;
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
                x_E422 = c_70DD7;
                b_FDAC_5 = 1;
                break;
            }
        }
    }

    f_5844A();
    if (vs <= c_70DD3 && vs >= c_70DE2) {
        v_40D25 &= 0xDF;
        v_40E93 &= ~0x20;
    } else {
        v_40D25 |= 0x20;
        v_40E93 |= 0x20;
    }

#if SW_VERSION == 430069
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
    v_411CA = v_411D0;
#endif
}
#pragma c166cc swtab off
