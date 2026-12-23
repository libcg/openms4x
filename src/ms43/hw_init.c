/* hw_init.c - peripheral and port initialisation, timers, warm restart, software reset */
#include "ms43.h"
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

inline bit nzw(uint16 x) { return x != 0; }

#define CLR(st, k) if (!((st) & 4)) { for (i = 0; i < 6; i++) *(v_4019A + i) &= ~c_6C6A8[k]; v_4019A[k] = 0; }

#define OFF(ic, ccm, m, b, x) ic = 0; _bfld(ccm, m, 0); e_F1C2_##b = 0; P2_FFC0_##b = 1; DP2_FFC2_##b = 1; x = 0;

extern const sint8 c_cor_cam_ex_ref; /* 430069: 0x70E24 */
extern const sint8 c_cor_cam_in_ref;
extern const uint16 c_6C6A8[6], c_t_max_ecu;
extern const uint8 c_6E870;
extern const uint8 c_cam_ini_ex;
extern const uint8 c_cam_ini_in;
extern const uint8 c_cam_op_ex;    /* 430069: 0x70B0A */
extern const uint8 c_cam_op_in;    /* 430069: 0x70B0B */
extern const uint8 c_conf_can_cal; /* 430069: 0x70B18 */
extern const uint8 c_conf_cat;
extern const uint8 c_conf_ecf;            /* 430069: 0x70B1D */
extern const uint8 c_conf_ef;             /* 430069: 0x70B1E */
extern const uint8 c_conf_mil;            /* 430069: 0x70B21 */
extern const uint8 c_conf_mil_eu2;        /* 430069: 0x70B22 */
extern const uint8 c_conf_tco_ex;         /* 430069: 0x70B27 */
extern const uint8 c_ivvtpwm_adc_ex;      /* 430069: 0x70BB0 */
extern const uint8 c_ivvtpwm_rtd_in;      /* 430069: 0x70BB3 */
extern const uint8 c_sum_cyc_cam_ex_diag; /* 430069: 0x70C5B */
extern const uint8 c_t_efp_prev;          /* 430069: 0x70C94 */
extern const uint8 c_t_n_ecf_ast;
extern bit e_F164_6, e_F16E_6, e_F1C2_0, e_F1C2_1, e_F1C2_2, e_F1C2_3, e_F1C2_4, e_F1C2_5, e_F1C2_6, e_F1C2_7;
extern bit e_F1C2_8, e_F1C2_9, e_F1C2_10, e_F1C2_11, b_FDE8_14, b_FDE8_15, T78CON_FF20_6, PWMCON0_FF30_0;
extern bit PWMCON0_FF30_1, PWMCON1_FF32_0, PWMCON1_FF32_1, T5CON_FF46_6, T6CON_FF48_6, T01CON_FF50_6, S0TIC_FF6C_7;
extern bit S0RIC_FF6E_6, S0RIC_FF6E_7, S0EIC_FF70_6, S0EIC_FF70_7, CC12IC_FF90_6, SSCCON_FFB2_15, P2_FFC0_0;
extern bit P2_FFC0_1, P2_FFC0_2, P2_FFC0_3, P2_FFC0_4, P2_FFC0_5, P2_FFC0_6, P2_FFC0_7, P2_FFC0_8, P2_FFC0_9;
extern bit P2_FFC0_10, P2_FFC0_11, P2_FFC0_12, DP2_FFC2_0, DP2_FFC2_1, DP2_FFC2_2, DP2_FFC2_3, DP2_FFC2_4, DP2_FFC2_5;
extern bit DP2_FFC2_6, DP2_FFC2_7, DP2_FFC2_8, DP2_FFC2_9, DP2_FFC2_10, DP2_FFC2_11, P3_FFC4_3, P3_FFC4_9, P3_FFC4_13;
extern bit DP3_FFC6_8, DP3_FFC6_9, DP3_FFC6_13, P4_FFC8_7, P7_FFD0_0, P7_FFD0_1, P7_FFD0_2, P7_FFD0_3, P8_FFD4_2;
extern bit P8_FFD4_3, P8_FFD4_7, DP8_FFD6_2;
extern uint16 n_engine, maf_flow, eng_load, x_u16_arr_E53E[8], x_E54E[8], x_E57A, e_F052, e_F164, e_F1C2, e_F1C6, e_F1CE;
extern uint16 e_F1D2, e_F1D6, i_FD94, i_FD98, s_FE30, s_FE32, CC18_FE64, S0BG_FEB4, CCM4_FF22, CCM6_FF26;
extern uint16 PWMCON0_FF30, PWMCON1_FF32, CCM0_FF52, CCM1_FF54, CCM2_FF56, CCM3_FF58, P3_FFC4, DP3_FFC6, P4_FFC8;
extern uint16 DP4_FFCA, P6_FFCC, DP6_FFCE, P7_FFD0, DP7_FFD2, P8_FFD4, DP8_FFD6, v_40C6A, ti_bank_1, v_40DD8, fv_80000;
extern uint8 x_E1E4, x_E1E8, e_F160, eb_F162, eb_F168, e_F16C, e_F170, e_F172, e_F176, e_F17E, e_F184, CC7IC_u8_F186;
extern uint8 XP0IC_F186, e_F196, e_F19E, i_u8_arr_FBAB[6], T3CON_FF42, T4CON_FF44, T3IC_FF62, T4IC_FF64, T5IC_FF66;
extern uint8 T6IC_FF68, CRIC_FF6A, S0TIC_FF6C, S0RIC_FF6E, S0EIC_FF70, SSCTIC_FF72, SSCRIC_FF74, SSCEIC_FF76;
extern uint8 CC0IC_FF78, CC1IC_FF7A, CC2IC_FF7C, CC3IC_FF7E, CC4IC_FF80, CC5IC_FF82, CC6IC_FF84, CC7IC_FF86;
extern uint8 CC8IC_FF88, CC9IC_FF8A, CC10IC_FF8C, CC11IC_FF8E, CC13IC_FF92, CC14IC_FF94, CC15IC_FF96, v_40101;
extern uint8 v_4019A[6], v_404C0;
extern volatile bit b_FD7E_13;
extern volatile uint16 e_F162, e_F168, i_FDCC, i_FDEA, i_FDEC, T4_FE44, T1_FE52, S0RBUF_vol_u16_FEB2, ONES_FF1E;
extern volatile uint16 CCM5_FF24, CCM7_FF28, T4CON_vol_u16_FF44, T4IC_vol_u16_FF64, ADCIC_FF98, ADCON_FFA0;
extern volatile uint16 S0CON_FFB0;

extern uint8 add_u8_sat(uint8 a, uint8 b);
extern void flagrec_load(uint8 *o);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

/* Debounce ignition/key state transitions across v_40056 states. */
void hw_key_debounce_fsm(void) /* 430069: 0x11896 */
{
    switch (v_40056) {
    case 0:
        if (!b_FDD6_11) {
            v_40052 = 1;
            v_40053 = 0;
            v_40055 = 1;
            v_404F0 = 0;
            v_40056 = 1;
        }
        break;
    case 1:
        if (hw_key_debounce_step() == 1) {
            if (v_404F2 == 1)
                v_40056 = 0;
            else {
                v_404F0 = (v_404F0 | v_404F2) << 1;
                v_40054 = 1;
                v_40056 = 2;
            }
        }
        break;
    case 2:
        if (hw_key_debounce_step() == 1) {
            v_404F0 |= v_404F2;
            v_40054++;
            if (v_40054 < 10)
                v_404F0 = v_404F0 << 1;
            else if (v_404F0 == 0x0199) {
                ds2_session_mode_reset();
                asc0_rx_restart();
                i_FBF5 = 3;
                i_FBF2 = 1;
                b_FD80_12 = 0;
                b_FD80_11 = 0;
                b_FD80_10 = 0;
                b_FD80_9 = 1;
                asc0_init();
                x_E3BA = 9;
                v_40056 = 0;
            } else
                v_40056 = 0;
        }
        break;
    }
}

void asc0_init(void) /* 430069: 0x1195E; name inferred */
{
    S0BG_FEB4 = 0x47;
    S0CON_FFB0 = 0x80D1;
    S0TIC_FF6C = 0x39;
    S0EIC_FF70 = 0x57;
    S0RIC_FF6E = 0x4E;
}

extern bit S0CON_FFB0_9, S0CON_FFB0_10;
extern uint8 *i_F912;
extern uint8 x_E600, i_FBF1, i_FBF4;
extern volatile uint16 S0TBUF_FEB0;

void obd_tx_start(void) /* 430069: 0x11992; name inferred */
{
    if (!b_FD80_12) {
        i_F912 = &x_E600;
        i_FBF1 = obd_tx_len - 1;
        i_FBF4 = *i_F912;
        i_FBF5 = 9;
        i_F902 = 0;
        b_FD80_11 = 0;
        i_FBF2 = 1;
        S0TIC_FF6C_7 = 0;
        S0CON_FFB0_9 = 0;
        S0CON_FFB0_10 = 0;
        S0TBUF_FEB0 = *i_F912;
    }
}

uint16 hw_key_debounce_step(void) /* 430069: 0x119D6 */
{
    v_40055++;
    if (!b_FDD6_11)
        v_40052++;
    else
        v_40053++;
    if (v_40055 < 10)
        return 0;
    if (v_40053 > 5)
        v_404F2 = 1;
    else
        v_404F2 = 0;
    v_40055 = 0;
    v_40052 = 0;
    v_40053 = 0;
    return 1;
}

/* Reset engine speed (n_32, n_engine) and cranking-angle accumulators. */
void rpm_crank_vars_reset(void) /* 430069: 0x1279C */
{
    sint16 i;
    n_32 = 0;
    n_engine = 0;
    v_40080 = 0;
    x_E0E6 = 0;
    for (i = 0; i < 6; i++)
        cyl_period_ticks[i] = 0xFFFF;
    x_E0E8 = 0xFFFF;
    x_E0F8 = 0xFFFF;
    x_E0F6 = 0xFFFF;
    v_40083 = 0;
    eng_rpm_accel = 0;
}

void rpm_crank_vars_reset_cb(void) /* 430069: 0x127D4 */ { rpm_crank_vars_reset(); }

void opst_x_e13c_reset_max_b(void) /* 430069: 0x16BAA */            /* an identical second copy (both programs) */
{
    x_E13C = x_E13E = S16_MAX;
}

void wall_temp_avg_update(void) /* 430069: 0x188D4 */
{
    v_405C4 = (temp_mmv_sub_wall_up_1 >> 1) + (teg_dew_acc_dn_b2 >> 1);
    v_405C2 = (temp_mmv_sub_wall_down_1 >> 1) + (teg_dew_acc_dn_b1 >> 1);
    v_405B2 = (teg_dew_energy_b1 >> 1) + (teg_dew_energy_b2 >> 1);
    v_405B4 = (teg_dew_acc_up_b1 >> 1) + (teg_dew_acc_up_b2 >> 1);
}

void conf_init(void) /* 430069: 0x1DB3E; name inferred */
{
    switch (c_conf_cat) {
    case 0:
        if (!flag_vb_low_supply) {
            cat_conf_variant = 0;
            cat_conf_submode = 0;
            b_FD1A_5 = 1;
            b_FD1A_7 = 1;
            cfg_cat_obd_en = 1;
        }
        ee_load_cat_variant();
        break;
    case 1:
        if (!flag_vb_low_supply) {
            cat_conf_variant = 0;
            cat_conf_submode = 0;
            cfg_cat_2bank_2o2 = 1;
            b_FD1A_10 = 1;
            cfg_cat_obd_en = 1;
        }
        ee_load_cat_variant();
        break;
    case 2:
        cat_conf_variant = 3;
        cat_conf_submode = 3;
        eol_test_mode = 1;
        flag_eol_mode_active = 1;
        cfg_cat_1bank_2o2 = 1;
        break;
    case 4:
        if (!flag_vb_low_supply) {
            cat_conf_variant = 0;
            cat_conf_submode = 0;
            cfg_cat_2bank_4o2 = 1;
            b_FD1A_11 = 1;
            cfg_cat_obd_en = 1;
        }
        ee_load_cat_variant();
        break;
    default:
        cat_conf_variant = 5;
        cat_conf_submode = 5;
        eol_test_mode = 2;
        flag_eol_mode_active = 1;
        cfg_cat_2bank_4o2 = 1;
    }
    mil_conf_select();
    if (c_conf_ecf == 0)
        cfg_o2_dn_present = 0;
    else
        cfg_o2_dn_present = 1;
    if (c_conf_ef == 0)
        b_FD1C_1 = 0;
    else
        b_FD1C_1 = 1;
    if (c_conf_tco_ex == 0)
        b_FD1C_4 = 0;
    else
        b_FD1C_4 = 1;
    if (c_conf_can_cal == 0)
        b_FD1C_5 = 0;
    else
        b_FD1C_5 = 1;
    ee_load_rec_bfd9c();
    ee_load_rec_v406b2();
}

void mil_conf_select(void) /* 430069: 0x1DD58; name inferred */
{
    switch (cat_conf_submode == 4 ? c_conf_mil_eu2 : c_conf_mil) {
    case 0: b_FD1A_14 = 0; b_FD1A_15 = 1; break;
    case 2: b_FD1A_14 = 1; b_FD1A_15 = 0; break;
    case 3: b_FD1A_14 = 1; b_FD1A_15 = 1; break;
    default: b_FD1A_14 = 0; b_FD1A_15 = 0; break;
    }
}

/* lam_bank_d25_bit4_check (037 f37_1E974): hysteresis flag 0x10 in v_40D25 (copied to v_40E93) for x_E14B against the band
 * c_70D2D..c_70D2B: cleared inside the band, set outside the band widened by c_70D2A */
extern uint8 v_40D25, v_40E93;
extern volatile uint8 x_E14B;   /* reread for each compare */
extern const uint8 c_70D2A, c_70D2B, c_70D2D;
extern uint8 sub_u8_sat(uint8 a, uint8 b), f_51174(uint8 a, uint8 b);
void lam_bank_d25_bit4_check(void) /* 430069: 0x1E15A */
{
    if (v_40D25 & 0x10) {
        if (x_E14B > c_70D2D && x_E14B < c_70D2B) {
            v_40D25 &= 0xEF;
            v_40E93 &= 0xEF;
        }
    } else if (sub_u8_sat(c_70D2D, c_70D2A) > x_E14B || f_51174(c_70D2B, c_70D2A) < x_E14B) {
        v_40D25 |= 0x10;
        v_40E93 |= 0x10;
    }
}

#if SW_VERSION == 430069
#pragma c166cc cpu21 on
#endif
void asc0_rx_reset(void) /* 430069: 0x1FA82; name inferred */
{
    _bfld(S0CON_FFB0, 0x0718, 0x0010);
    b_FD00_1 = 0;
    b_FD00_3 = 0;
    b_FD00_6 = 0;
    b_FD00_2 = 0;
    b_FD00_7 = 0;
    S0RBUF_vol_u16_FEB2;
    S0RBUF_vol_u16_FEB2;
    S0RIC_FF6E_7 = 0;
    S0EIC_FF70_7 = 0;
    S0TIC_FF6C_7 = 0;
    S0RIC_FF6E_6 = 1;
    S0EIC_FF70_6 = 1;
    b_FD00_4 = 0;
}

/* ds2_rx_timeout_check (037 0x1FD12): the ASC0 receive step, skipped while b_FD80_9 is set. Once b_FD00_4 is armed (by b_FD00_2):
   while b_FD00_1 is clear or i_F902 is below 25 it runs ds2_cmd_dispatch (and ds2_tx_pec1_start when b_FD00_3 && !b_FD00_6), or copies
   i_F910 to i_F904 when b_FD00_0 is clear; otherwise it stops the receiver (S0EIC/S0RIC.6, S0REN), runs both, and sets
   x_E42C = 30. Then x_E3AE = i_F904, limited to 49. The goto keeps stock's layout (the not-armed test between the two arms). */
extern bit S0CON_FFB0_4;
extern uint8 i_F6CF, i_F7CD;
extern void ds2_cmd_dispatch(void), ds2_tx_pec1_start(void);
/* Check DS2 ASC0 receive timeout and restart RX when idle. */
void ds2_rx_timeout_check(void) /* 430069: 0x1FAAE */
{
    if (!b_FD80_9) {
        if (b_FD00_4) {
            if (b_FD00_1 && i_F902 >= 0x0019)
                goto stop_rx;
            if (!b_FD00_0)
                i_F904 = i_F910;
            else {
                ds2_cmd_dispatch();
                if (b_FD00_3 && !b_FD00_6)
                    ds2_tx_pec1_start();
            }
        } else if (b_FD00_2)
            b_FD00_4 = 1;
        goto done;
    stop_rx:
        S0EIC_FF70_6 = 0;
        S0RIC_FF6E_6 = 0;
        S0CON_FFB0_4 = 0;
        if (!b_FD00_0)
            i_F7CD = i_F6CF;
        b_FD00_3 = 1;
        ds2_cmd_dispatch();
        if (b_FD00_3) {
            ds2_tx_pec1_start();
            b_FD00_1 = 0;
        }
        if (!b_FD00_0)
            i_F904 = i_F910;
        x_E42C = 0x001E;
    }
done:
    if (i_F904 >= 0x0031)
        i_F904 = 0x0031;
    x_E3AE = i_F904;
}

void asc0_rx_restart(void) /* 430069: 0x1FB3E; name inferred */
{
    x_E42C = 0;
    b_FD00_4 = 0;
    _bfld(S0CON_FFB0, 0x0718, 0x0010);
    b_FD00_1 = 0;
    b_FD00_3 = 0;
    b_FD00_6 = 0;
    b_FD00_2 = 0;
    b_FD00_7 = 0;
    S0RBUF_vol_u16_FEB2;
    S0RBUF_vol_u16_FEB2;
    S0RIC_FF6E_7 = 0;
    S0EIC_FF70_7 = 0;
    S0TIC_FF6C_7 = 0;
    S0RIC_FF6E_6 = 1;
    S0EIC_FF70_6 = 1;
    i_FD00 = 0;
    b_FD1C_0 = 0;
    flag_acr_abort = 1;
}

/* ds2_tx_pec1_start: send the DS2 reply: ASC0 receive / error interrupts and the receiver off, address byte 0x12 and the XOR
   checksum stored, b_FD00_3 cleared / b_FD00_6 set, transmit mode on (S0CON.3); PEC channel 1 moves the telegram
   (source DS2_REPLY, destination S0TBUF 0xFEB0, count DS2_REPLY.len, byte transfers with source increment) and the
   transmit interrupt is enabled with its request set to start it */
extern volatile uint16 SRCP1_FCE4, DSTP1_FCE6;   /* PEC channel 1 pointers, read by the PEC hardware */
extern volatile uint16 PECC1_FEC2;
extern bit S0CON_FFB0_3, S0CON_FFB0_4, S0TIC_FF6C_6;
/* Arm PEC channel 1 to transmit the DS2_REPLY buffer over ASC0. */
void ds2_tx_pec1_start(void) /* 430069: 0x1FCAE */
{
    S0EIC_FF70_6 = 0;
    S0RIC_FF6E_6 = 0;
    S0CON_FFB0_4 = 0;
    DS2_REPLY.addr = 0x12;
    xor_checksum_store();
    b_FD00_3 = 0;
    b_FD00_6 = 1;
    S0CON_FFB0_3 = 1;
    SRCP1_FCE4 = (uint16)&DS2_REPLY;
    DSTP1_FCE6 = 0xFEB0;
    PECC1_FEC2 = DS2_REPLY.len | 0x0500;
    S0TIC_FF6C_7 = 1;
    S0TIC_FF6C_6 = 1;
}

#if SW_VERSION == 430069
#pragma c166cc cpu21 off
#endif
void ds2_cmd_reset_ack(void) /* 430069: 0x1FFF0 */ { ds2_session_mode_reset(); asc0_rx_restart(); b_FD00_3 = 1; ds2_reply_ack(); }

void v40135_mask_set(uint8 m) /* 430069: 0x20000 */
{
    v_40135 |= m;
}

void cam_ex_diag_cyc_init(void) /* 430069: 0x223F4 */ { v_40153 = add_u8_sat(c_sum_cyc_cam_ex_diag, 1); }

void ds2_session_mode_reset(void) /* 430069: 0x29022 */
{
    if (ds2_act_purge_state != 0) {
        if (ds2_act_purge_state != 2) {
            if (ds2_act_purge_state != 1)
                b_FD96_10 = 1;
            ds2_session_active = 0;
        }
        ds2_act_purge_state = 0;
    }
    if (cfg_sa_diag_dis) {
        if (sa_diag_state != 0) {
            if (sa_diag_state != 2)
                sa_diag_timers();
            sa_diag_state = 0;
        }
    } else {
        if (sa_diag_state != 0) {
            if (sa_diag_state != 2)
                sa_diag_timers();
            sa_diag_state = 0;
        }
    }
    ds2_clr_fd66_45_v41b64();
    dmtl_diag_result = 0;
    v_40179 = 0;
    v_4017A = 0;
    if (ds2_act_etc_state != 0) {
        if (ds2_act_etc_state != 2) {
            v40133_mask_clr(2);
            v_403DA = 0;
            ds2_act_thr_state = 0;
            BANK_B(0).m_40D0F = 0x80;
            BANK_B(1).m_40D0F = 0x80;
        }
        ds2_act_etc_state = 0;
    }
    ds2_act_test_active = 0;
}

/* warm_reinit: warm-start re-initialisation (flags, adaptation copies, PWM outputs, ignition/diag state) */
/* far calibration objects read by warm_reinit */
void warm_reinit(void) /* 430069: 0x29B6A; name inferred */
{
    uint16 i;
    opst_stop = 1;
    opst_start = 0;
    opst_idle = 0;
    opst_part_load = 0;
    opst_overrun = 0;
    opst_puc = 0;
    warmup_enrich_stage = 1;
    sys_flags_fd9a = sys_flags_fd9a & 0x0240;
    b_FD2A_15 = 0;
    b_FD2C_0 = 0;
    b_FD48_2 = 0;
    b_FD2C_1 = 0;
    ign_ramp_init_flag = 0;
    i_FD9E = 0;
    i_FD98 = i_FD98;
    cam_ex_diag_cyc_init();
    b_FD48_1 = 0;
    b_FD48_0 = 0;
    rpm_crank_vars_reset_cb();
    maf = 0;
    x_E31E = 0;
    eng_load = 0;
    maf_kgh = 0;
    maf_flow = 0;
    isa_rpm_err_corr = 0;
    x_E2B4 = iga_ramp_lim = 0x4F00;
    v_403D3 = 0x4F;
    v_403D4 = 0x4F;
    for (i = 0; i < 6; i++)
        iga_cyl_1_u8_arr[i] = 0xB0;
    for (i = 0; i < 12; i++)
        v_403A8[i] = 0xB0;
    v_403B4 = 0x4F;
    ti_bank_1 = 0;
    v_40F18 = 0;
    i_FB96 = 0;
    vanos_bank_a_state = 0;
    b_FD38_15 = 0;
    vanos_cam_ctrl_en = 0;
    b_FD3A_1 = 0;
    b_FD3A_2 = 0;
    x_E3FC = 0;
    b_FD3A_2 = 0;
    BANK_A(0).m_4095A = 0;
    BANK_A(0).m_4095C = 0;
    BANK_A(0).m_4095E = 0;
    BANK_A(0).m_40970 = c_cam_ini_in;
    BANK_A(0).m_4096F = c_cam_ini_in;
    BANK_A(0).m_40A91 = 0;
    BANK_A(0).m_40974 = 0;
    BANK_A(0).m_40972 = c_cam_ini_in;
    BANK_A(0).m_40A92 = 0;
    BANK_A(0).m_40956 = 0;
    i_FDA2 = 0;
    v_4094A = c_cor_cam_in_ref + 0x0200;
    v_40C06 = 0;
    BANK_A(1).m_4095A = 0;
    BANK_A(1).m_4095C = 0;
    BANK_A(1).m_4095E = 0;
    BANK_A(1).m_4096F = c_cam_ini_ex;
    BANK_A(1).m_40A91 = 0;
    BANK_A(1).m_40974 = 0;
    BANK_A(1).m_40A92 = 0;
    BANK_A(1).m_40956 = 0;
    BANK_A(1).m_40970 = c_cam_ini_ex;
    BANK_A(1).m_40972 = c_cam_ini_ex;
    i_FDA4 = 0;
    BANK_A(0).m_40AB8 = c_cor_cam_ex_ref + 0x0558;
    v_40C04 = 0;
    flagrec_load(FMON_REC(FLT_067));
    b_FDBA_3 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_069));
    b_FDBA_5 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_068));
    b_FDBA_4 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_070));
    b_FDBA_6 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_072));
    b_FDBA_8 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_071));
    b_FDBA_7 = fmon_fault_active;
    vanos_cam_ctrl_en = 0;
    if (e_F162 != 0) {
        _bfld(CCM4_FF22, CCM_CH1, 0);
        eb_F162 = 0;
        P7_FFD0_0 = 0;
        PWMCON1_FF32_0 = 1;
        PWMCON0_FF30_0 = 1;
        b_FD82_3 = 1;
    }
    BANK_A(0).m_40A78 = c_ivvtpwm_rtd_in;
    if (!b_FD8E_8)
        BANK_A(0).m_40A79 = mul_hi_shr7_u8(BANK_A(0).m_40A78, fac_ivvtpwm_vb);
    else
        BANK_A(0).m_40A79 = BANK_A(0).m_40A81;
    s_FE30 = ((uint32)((uint16)BANK_A(0).m_40A79 << 8) * 0x0753) >> 16;
#if SW_VERSION == 430069   /* 430037: no CPU.21 bypass */
    _atomic(1);
#endif
    _bfld(i_FDA2, 0x07, 0x02);
    if (e_F168 != 0) {
        _bfld(CCM5_FF24, CCM_CH0, 0);
        eb_F168 = 0;
        P7_FFD0_1 = 0;
        PWMCON1_FF32_1 = 1;
        PWMCON0_FF30_1 = 1;
        b_FD82_4 = 1;
    }
    BANK_A(1).m_40A78 = c_ivvtpwm_adc_ex;
    if (!b_FD8E_9)
        BANK_A(1).m_40A79 = mul_hi_shr7_u8(BANK_A(1).m_40A78, fac_ivvtpwm_vb);
    else
        BANK_A(1).m_40A79 = BANK_A(1).m_40A81;
    s_FE32 = ((uint32)((uint16)BANK_A(1).m_40A79 << 8) * 0x0753) >> 16;
#if SW_VERSION == 430069
    _atomic(1);
#endif
    _bfld(i_FDA4, 0x07, 0x02);
    vo = sub_u16_sat(sub_u16_sat(add_u16_sat(add_u16_sat(c_cam_op_in, c_cam_op_ex) >> 1, 0x93), c_cam_ini_in), c_cam_ini_ex);
    vo_cor_calc();
    sa_diag_timers();
    if (cfg_sa_diag_dis)
        opst_x_e13c_reset_max_b();
    x_E400 = 0;
    v_4047D = 0;
    _bfld(i_FDAC, 0x0300, 0);
    _bfld(i_FDAC, MASK_LO8, 0);
    x_E422 = 0;
    fcut_pattern();
    b_FD9A_14 = 0;
    v_401AF &= 0xFD;
    if (v_401AF == 0) {
        flag_afterrun_req = 1;
        if (!flag_ds2_relay_ovr)
            flag_afterrun_out = 1;
    } else {
        flag_afterrun_req = 0;
        if (!flag_ds2_relay_ovr)
            flag_afterrun_out = 0;
    }
    opstate_rpm_win_st = 0;
    fcut_pattern();
    b_FD9A_15 = 0;
    maf = 0;
    isa_pwm_ctrl_active = 0;
    b_FD36_10 = 0;
    b_FD36_11 = 0;
    b_FD36_12 = 0;
    b_FD36_13 = 0;
    b_FD36_14 = 0;
    b_FD34_14 = 0;
    b_FD34_15 = 0;
    b_FD36_15 = 0;
    b_FD38_0 = 0;
    b_FD38_1 = 0;
    x_E3B2 = 0;
    x_E3B4 = 0;
    x_E3F8 = 0;
    v_400DD = 0;
    iga_ramp_lim_active = 0;
    b_FD1A_3 = 0;
    b_FD18_15 = 0;
    v_400DC = 0;
    b_FD1A_2 = 0;
    ign_tq_red_req_b = 0;
    ign_tq_red_req_a = 0;
    ign_ramp_hold_flag = 0;
    b_FD76_13 = 0;
    i_FBA4 = 0;
    x_E4BC = 0;
    x_E4BA = 0;
    ign_ramp_en_flag = 0;
    b_FD4E_1 = 0;
    v_4119A = 0;
    b_FD4E_2 = 0;
    b_FD4E_3 = 0;
    v_4117E = 0;
    v_40220 = 0x80;
    b_FD30_4 = 0;
    ign_tq_red_req_b = 0;
    ign_tq_red_req_a = 0;
    b_FD32_8 = 0;
    b_FD32_7 = 0;
    b_FD32_14 = 0;
    x_E3BE = 0;
    b_FD9A_4 = 0;
    tipr_ti_filt = 0x1000;
    v_40472 = 0;
    b_FD9A_10 = 0;
    v_411A0 = 0;
    ch_timers_reset();
    ch_2_timer_reset();
    iga_lgrd_ch();
    b_FD52_6 = 0;
#if SW_VERSION == 430069
    b_FD44_4 = 0;
    b_FD44_5 = 0;
#endif
    lam_ctl_init();
    lam_bank_accum_init();
    lam_ch_ctrl_flags_init();
    x_E3A6 = 0;
    x_E3C8 = 0;
    i_FD94 = 0;
    i_FD92 = 0;
    lam_mv_dif_cp = OFS16_ZERO;
    v_4012C = 0;
    v_4012D = 0;
    fac_ramp_cp = 0x10;
    b_FD24_13 = 0;
    ds2_session_active = 0;
    if (b_FD9A_6)
        v_4046B = 0;
    v_4117A = 0;
    v_4116E = 0;
    v_41176 = 0;
    v_4045A = 0;
    BANK_B(0).m_40DA8 = 0;
    b_FD4C_11 = 0;
    b_FD4C_7 = 0;
    b_FD4C_9 = 0;
    b_FD9A_6 = 0;
    b_FD4E_6 = 0;
    b_FD4E_8 = 0;
    if (b_FD9A_9)
        v_4046C = 0;
    v_4117C = 0;
    v_41170 = 0;
    v_41178 = 0;
    v_4045B = 0;
    BANK_B(1).m_40DA8 = 0;
    b_FD4C_12 = 0;
    b_FD4C_8 = 0;
    b_FD4C_10 = 0;
    b_FD9A_9 = 0;
    b_FD4E_7 = 0;
    b_FD4E_9 = 0;
    b_FD36_0 = 0;
    x_E3F6 = 0;
    b_FD34_11 = 0;
    x_E3D0 = 0;
    if (b_FD24_7) {
        km_ctr_ee_flags = temp_mmv_sub_cat;
        tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
        tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(v_40101 + 0x80));
        temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
        if (km_ctr_ee_flags > temp_mmv_sub_cat)
            temp_mmv_sub_cat = km_ctr_ee_flags;
    }
    if (cfg_o2_dn_present) {
        v_40120 = c_t_n_ecf_ast;
        v_4011F = 0;
        b_FD24_9 = 0;
        if (b_FD24_8) {
            b_FD24_8 = 0;
            v_40712 = 0;
            tab_axis_x_u8_idx(ldpm_temp_mmv_sub_cat_1, (uint8)temp_mmv_sub_cat);
            ecfpwm_igk_off = tab_curve_u8_idx(id_ecfpwm_igk_off__temp_cat);
            pwm_set_period_duty(&x_E63E, &x_E63C, 0x493E, (uint16)ecfpwm_igk_off << 8);
            if (!b_FD24_10) {
                P8_FFD4_2 = 1;
                b_F1D6_2 = 0;
                DP8_FFD6_2 = 1;
                e_F164 = 0x54;
                CC18_FE64 = x_E63E - x_E63C + e_F052;
                _bfld(CCM4_FF22, CCM_CH2, 0x0D00);
                b_FD24_10 = 1;
            }
            x_E432 = c_t_max_ecu + 1;
        }
    }
    dmtl_es_time_check();
    if (b_FD48_3) {
        tco_start_ee_snap = tco;
        v_4043C = v_40434;
        v_40706 = v_406F6;
        x_E2A0 = t_ast;
        b_FD48_3 = 0;
        b_FD1E_9 = 0;
        wall_temp_avg_update();
        dew_egy_fac_calc();
#if SW_VERSION == 430069
        fmon_flt012_state_reset();
#endif
    }
    b_FDCE_9 = 0;
    if (!b_FD8C_12)
        b_FDCC_9 = 0;
    x_E3A8 = 0;
    x_E3CC = 0;
    x_E3AA = 0;
    x_E41A = 0;
    flag_ac_clutch_on = 0;
    ac_delay_curve_armed = 0;
    ac_delay_curve_armed = 0;
    flag_ac_delay_armed = 0;
    b_FD9E_14 = 0;
    if (x_E416 > 0) {
        v_4046D = tco;
        x_E416 = 0;
    }
    v_40453 = tco;
    b_FD1E_1 = 0;
    v_40117 = 0xFF;
    b_FD2C_0 = 0;
    b_FD2C_1 = 0;
    b_FD2C_4 = 0;
    b_FD30_3 = 0;
    b_FD2E_11 = 0;
    b_FD2E_13 = 0;
    x_E2B0 = 0;
    x_E2AE = 0;
    x_E2AC = 0;
    ign_ramp_init_flag = 0;
    x_E3DC = 0;
    x_E3DE = 0;
    x_E410 = 0;
    iga_ramp_decay_tmr = 0;
    b_FD2A_15 = 0;
    b_FDCE_6 = 0;
    if (!b_FD8C_7)
        b_FDCC_6 = 0;
    VSEL(fcut_req_misfire_cat, fcut_req_ign_coil) &= 0xC0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
    b_FD4C_13 = 0;
    v_411BC = 0;
    v_411BA = 0;
    v_40C1A = v_40846 = 0x8000;   /* one chained statement */
    b_FD30_5 = 0;
    er_calc();
    can_v41162_max_update();
    if (!b_FD34_0)
        x_E41E = c_t_max_ecu + 2;
    if (!flag_igk_on) {
        b_FD96_10 = 0;
        fmem_v40dac_state_clear();
        fmem_heal();
        fmon_cycle_update();
        b_FD4A_1 = 0;
        b_FD2A_2 = 0;
        hw_cam_vanos_vars_init();
        fmon_flt086_088_clr();
        fault_rec_startup_clear();
        if (flt_dmtl_pump_stage && nzw(FMON(FLT_152).flags & 1)) {
            flagrec_load(FMON_REC(FLT_152));
            flt_dmtl_pump_stage = fmon_fault_active;
        }
        if (flt_dmtl_valve_stage && nzw(FMON(FLT_153).flags & 1)) {
            flagrec_load(FMON_REC(FLT_153));
            flt_dmtl_valve_stage = fmon_fault_active;
        }
#if SW_VERSION == 430069   /* two more records and tam_v404c1_latch in 430069 only */
        if (flt_sa_valve_stage && nzw(FMON(FLT_092).flags & 1)) {
            flagrec_load(FMON_REC(FLT_092));
            flt_sa_valve_stage = fmon_fault_active;
        }
        if (flt_sa_pump_stage && nzw(FMON(FLT_093).flags & 1)) {
            flagrec_load(FMON_REC(FLT_093));
            flt_sa_pump_stage = fmon_fault_active;
        }
#endif
    }
#if SW_VERSION == 430069
    if (b_FD2E_2)
        tam_v404c1_latch();
#endif
}

void lam_ch_e412_clear(uint8 c) /* 430069: 0x3AF14 */
{
    switch (c) {
    case 0:
        x_E412 = 0;
        v_40C6A &= 0xFDFF;
        return;
    case 1:
        x_E414 = 0;
        v_40DD8 &= 0xFDFF;
        return;
    case 2:
        x_E428 = 0;
        v_40C6A &= 0xFEFF;
        return;
    case 3:
        x_E42A = 0;
        v_40DD8 &= 0xFEFF;
        break;
    }
}

void lam_ch_ctrl_flags_init(void) /* 430069: 0x3AF88 */
{
    v_403FD = 0;
    b_FD40_9 = 0;
    b_FD40_10 = 0;
    b_FD40_11 = 0;
    b_FD40_12 = 0;
    lam_ch0_diag_state_reset();
    lam_ch1_diag_state_reset();
    lam_ch2_diag_state_reset();
    lam_ch3_diag_state_reset();
}

void lam_ch_bank_reset_sel(void) /* 430069: 0x3AFA6 */
{
    switch (cat_conf_variant) {
    case 7:
    case 9:
        lam_ch2_diag_state_reset();
        lam_ch3_diag_state_reset();
        break;
    case 6:
        lam_ch1_diag_state_reset();
        lam_ch2_diag_state_reset();
        lam_ch3_diag_state_reset();
        break;
    }
}

/* u8_ramp_toward_sat: step *p toward tgt by up (add_u8_sat) or dn (sub_u8_sat), stopping at tgt */
void u8_ramp_toward_sat(uint8 *p, uint8 tgt, uint8 up, uint8 dn) /* 430069: 0x3AFD0 */
{
    if (tgt != *p) {
        if (tgt > *p) {
            if ((*p = add_u8_sat(*p, up)) < tgt)
                return;
        } else {
            if ((*p = sub_u8_sat(*p, dn)) > tgt)
                return;
            *p = tgt;
            return;
        }
        *p = tgt;
    }
}

void lam_ch0_diag_state_reset(void) /* 430069: 0x3B2DA */
{
    v_40179 = 0;
    v_40F6B = 0;
    v_40F69 = 0;
    b_FD40_15 = 0;
    b_FDD0_0 = 0;
    if (!b_FD6C_13)
        b_FDD2_0 = 1;
    v_40F6C = 0;
    v_40F67 = 0;
    BANK_B(0).m_40C6E &= 0xFFDF;
    lam_ch_e412_clear(0);
    b_FD40_14 = 0;
    v40135_mask_set(1);
#if SW_VERSION == 430069
    v_40F70 = 0;
    v_40F72 = 0;
#endif
}

void lam_ch1_diag_state_reset(void) /* 430069: 0x3B318 */
{
    v_40179 = 0;
    v_40F83 = 0;
    v_40F81 = 0;
    b_FD42_0 = 0;
    b_FDD0_1 = 0;
    if (!b_FD6C_14)
        b_FDD2_1 = 1;
    v_40F84 = 0;
    v_40F7F = 0;
    BANK_B(1).m_40C6E &= 0xFFDF;
    lam_ch_e412_clear(1);
    b_FD40_14 = 0;
    v40135_mask_set(1);
#if SW_VERSION == 430069
    v_40F88 = 0;
    v_40F8A = 0;
#endif
}

void lam_ch2_diag_state_reset(void) /* 430069: 0x3B356 */
{
    v_40179 = 0;
    v_40FAB = 0;
    v_40FA9 = 0;
    b_FD42_1 = 0;
    b_FDD0_2 = 0;
    if (!b_FD6C_15)
        b_FDD2_2 = 1;
    v_40FAC = 0;
    v_40FA7 = 0;
    BANK_B(0).m_40C6E &= 0xFFBF;
    lam_ch_e412_clear(2);
    b_FD40_13 = 0;
#if SW_VERSION == 430069
    v_40FB0 = 0;
    v_40FB2 = 0;
#endif
}

void lam_ch3_diag_state_reset(void) /* 430069: 0x3B38E */
{
    v_40179 = 0;
    v_40FC3 = 0;
    v_40FC1 = 0;
    b_FD42_2 = 0;
    b_FDD0_3 = 0;
    if (!b_FD6E_0)
        b_FDD2_3 = 1;
    v_40FC4 = 0;
    v_40FBF = 0;
    BANK_B(1).m_40C6E &= 0xFFBF;
    lam_ch_e412_clear(3);
    b_FD40_13 = 0;
#if SW_VERSION == 430069
    v_40FC8 = 0;
    v_40FCA = 0;
#endif
}

/* lam_ch_cal_limit_load (037 f37_3D62E): per channel c, copies the calibration value c_7088A/c_7088C into x_E412/x_E414/x_E428/x_E42A,
 * or flags it missing (zero) in v_40C6A/v_40DD8 (the mirror of lam_ch_e412_clear); any other c clears all four flags */
extern const uint16 c_7088A, c_7088C;
void lam_ch_cal_limit_load(uint8 c) /* 430069: 0x3B3C6 */
{
    switch (c) {
    case 0:
        if (c_7088A == 0)
            v_40C6A |= 0x0200;
        else
            x_E412 = c_7088A;
        return;
    case 1:
        if (c_7088A == 0)
            v_40DD8 |= 0x0200;
        else
            x_E414 = c_7088A;
        return;
    case 2:
        if (c_7088C == 0)
            v_40C6A |= 0x0100;
        else
            x_E428 = c_7088C;
        return;
    case 3:
        if (c_7088C == 0)
            v_40DD8 |= 0x0100;
        else
            x_E42A = c_7088C;
        return;
    default:
        v_40C6A &= 0xFDFF;
        v_40DD8 &= 0xFDFF;
        v_40C6A &= 0xFEFF;
        v_40DD8 &= 0xFEFF;
    }
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void tam_v404c1_latch(void) /* 430069: 0x3F942 */ { v_404C1 = v_40101; }
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void fmon_flt012_state_reset(void) /* 430069: 0x3F98E */ { b_FD6A_12 = 0; b_FD6A_13 = 0; v_41B70 = 0; v_41B72 = 0; }
#endif

void fmon_flt086_088_clr(void) /* 430069: 0x41C80 */
{
    uint8 i;
    CLR(FMON(FLT_086).st, 0)
    CLR(FMON(FLT_087).st, 1)
    CLR(FMON(FLT_088).st, 2)
    CLR(FMON(FLT_089).st, 3)
    CLR(FMON(FLT_090).st, 4)
    CLR(FMON(FLT_091).st, 5)
}

void task_ring_push_17(void) /* 430069: 0x441B4 */
{
    task_q_med_buf[task_q_med_wr] = 0x17;
    task_q_med_wr = (task_q_med_wr + 1) & 0x1F;
    if (task_q_med_wr == task_q_med_rd) {
        flag_task_q_med_ovf = 1;
        task_q_med_rd = (task_q_med_rd + 1) & 0x1F;
    }
    x_E3D2 = 2;
}

void hw_shutdown_outputs_seq(void) /* 430069: 0x49A78 */
{
    hw_cc_ch5_ch7_disable_b();
    hw_relay_pin_clear();
    hw_ign_mask_e7e8_load();
    task_ring_push_17();
    x_E3C4 = c_t_efp_prev;
    warm_reinit();
    hw_cc_ch5_ch7_disable_a();
}

void can_v41162_max_update(void) /* 430069: 0x5610E */
{
    if (!flt_vs_sensor && !b_FDBA_13 && b_FD20_0 && v_406FC != 0xFFFF && (b_FD4A_5 || v_406FC >= v_41162))
        v_41162 = v_406FC;
    b_FD20_0 = 0;
}

void hw_cam_vanos_vars_init(void) /* 430069: 0x5631C */
{
    x_E26A = 0;
    x_E26C = 2;
    x_E1E4 = 0;
    x_E1E6 = 0;
    x_E1E5 = 0;
    x_E1E7 = 0;
    x_E1E8 = 0;
    x_E1EA = 0;
    x_E1E9 = 0;
    x_E1EB = 0;
    x_E284 = 0;
    x_E286 = 0;
    x_E288 = 0;
    x_E26E = 0;
    x_E290 = 0;
    x_E292 = 0;
    x_E294 = 0;
    v_407F0 = 0;
    v_40197 = 0;
    v_40198 = 0;
    v_401A3 = 0;
    b_FD2A_5 = 0;
    b_FD2A_3 = 0;
    b_FD2A_4 = 0;
    fcut_req_knock = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun;
#else
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun;
#endif
    v_40199 = 0;
    flagrec_load(FMON_REC(FLT_086));
    flt_knock_cyl1 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_087));
    flt_knock_cyl2 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_088));
    flt_knock_cyl3 = fmon_fault_active;
    x_E28A = 0;
    x_E296 = 0;
    flagrec_load(FMON_REC(FLT_089));
    flt_knock_cyl4 = fmon_fault_active;
    x_E28C = 0;
    x_E298 = 0;
    flagrec_load(FMON_REC(FLT_090));
    flt_knock_cyl5 = fmon_fault_active;
    x_E28E = 0;
    x_E29A = 0;
    flagrec_load(FMON_REC(FLT_091));
    flt_knock_cyl6 = fmon_fault_active;
    v_401A1 = 0;
    v_401A2 = 0;
}

void adc_mux_sample_update(void) /* 430069: 0x5900E */
{
    if (b_FD7A_0)
        x_u16_arr_E53E[adc_mux_slot_idx] = ADC_VALUE(x_E538);
    if (b_FD7A_1)
        x_E54E[adc_mux_slot_idx] = ADC_VALUE(x_E526);
    v_401B9++;
    v_401B9 = v_401B9 & 0x0F;
    if (v_401B9 & 1) {
        if (b_FDCE_2)
            adc_mux_slot_idx = 4;
        else
            adc_mux_slot_idx = 2;
    } else {
        adc_mux_slot_idx = v_401B9 >> 1;
    }
    if (adc_mux_slot_idx & 1) {
        b_FDCA_0 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_0 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    if (adc_mux_slot_idx & 2) {
        b_FDCA_1 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_1 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    if (adc_mux_slot_idx & 4) {
        b_FDCA_2 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_2 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    b_FD7A_0 = 0;
    b_FD7A_1 = 0;
}

/* adc_mux_sample_step_mod8 (no caller in either program): adc_mux_sample_update with the mux index adc_mux_slot_idx simply stepped (mod 8): store the pending samples, select the next
   channel through hw_port_shadow_fdca bits 0-2 on the external port, then clear both pending flags */
void adc_mux_sample_step_mod8(void) /* 430069: 0x5E45A */
{
    if (b_FD7A_0)
        x_u16_arr_E53E[adc_mux_slot_idx] = ADC_VALUE(x_E538);
    if (b_FD7A_1)
        x_E54E[adc_mux_slot_idx] = ADC_VALUE(x_E526);
    adc_mux_slot_idx++;
    adc_mux_slot_idx = adc_mux_slot_idx & 7;
    if (adc_mux_slot_idx & 1) {
        b_FDCA_0 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_0 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    if (adc_mux_slot_idx & 2) {
        b_FDCA_1 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_1 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    if (adc_mux_slot_idx & 4) {
        b_FDCA_2 = 1;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    } else {
        b_FDCA_2 = 0;
        _atomic(3);
        fv_80000 = hw_port_shadow_fdca;
    }
    b_FD7A_0 = 0;
    b_FD7A_1 = 0;
}

void lam_bank_accum_init(void) /* 430069: 0x5BA3A */
{
    BANK_B(0).m_40CDA = 0;
    BANK_B(0).m_40CDC = 0;
    BANK_B(0).m_40CEE = 0;
    BANK_B(0).m_40CF0 = 0;
    BANK_B(0).m_40CF2 = 0;
    BANK_B(0).m_40CF4 = 0;
    BANK_B(0).m_40D06 = 0;
    BANK_B(0).m_40D08 = 0;
    BANK_B(0).m_40D0A = 0;
    BANK_B(0).m_40D0B = 0;
    BANK_B(0).m_40D0C = 0;
    BANK_B(0).m_40D0D = 0;
    v_40C6A &= 0xFFFC;
    BANK_B(1).m_40CDA = 0;
    BANK_B(1).m_40CDC = 0;
    BANK_B(1).m_40CEE = 0;
    BANK_B(1).m_40CF0 = 0;
    BANK_B(1).m_40CF2 = 0;
    BANK_B(1).m_40CF4 = 0;
    BANK_B(1).m_40D06 = 0;
    BANK_B(1).m_40D08 = 0;
    BANK_B(1).m_40D0A = 0;
    BANK_B(1).m_40D0B = 0;
    BANK_B(1).m_40D0C = 0;
    BANK_B(1).m_40D0D = 0;
    v_40DD8 &= 0xFFFC;
}

void adc_stop(void) /* 430069: 0x5E444; name inferred */
{
    _bfld(ADCIC_FF98, MASK_LO8, 0);
    _bfld(ADCON_FFA0, 0xFFFF, 0);
    _bfld(ADCON_FFA0, 0xFFFF, 0);
}

/* adc_pec7_scan_init: start-up init run before timer_irq_init: clears the crank/sync state bits and counters, x_E5E8 = 3,
   x_E5A8 = c_7089A, raises v_40152 to at least c_70A80 / 2 + 1, i_FBE5 = tooth count - 1, the x_E580 = 6250 base
   words as sys_state_start_defaults, b_FD7A_13 = (c_70A3F == 0); then trap 0x60, arms PEC channel 7 (S0RBUF -> x_E5B4, PECC7 =
   0x0212), the CC24 compare and ASC0 error interrupt when flt_crank_cam_sync or v_411E7 < c_70A84, and starts T0/T5/T6/T7 */
extern bit b_FD7A_3, b_FD7A_4, b_FD7A_6, b_FD7A_8, b_FD7A_9, b_FD7A_13, b_FD7A_15, b_FD7C_0, b_FD7C_1, b_FD7C_2,
    b_FD7C_3, b_FD7C_5, b_FD7C_7, b_FD7C_9, b_FD7C_11, b_FD7C_13, b_FD7C_14, b_FD7C_15, b_FD7E_0, b_FDB2_2;
extern uint8 i_FBE2, i_FBE3, i_FBE4, i_FBE5, i_FBEA, v_411E7;
extern uint16 x_E5E8, x_E5A8, x_E5B4, x_E586;
extern volatile uint16 x_E580;   /* read by the crank ISR (isr_bank_F7D8) */
extern uint32 x_u32_E582;
extern const uint16 c_7089A;
extern const uint8 c_70A80, c_70A3F, c_70A84;
#if SW_VERSION == 430037
extern const uint8 c37_70A4B;
#endif
extern volatile uint16 SRCP7_FCFC, DSTP7_FCFE;   /* PEC channel 7 pointers, read by the PEC hardware */
extern uint16 PECC7_FECE, CC24_FE70, T5CON_FF46, T5_FE46, T6CON_FF48, T0_FE50, T7_F050,
    T01CON_FF50, T78CON_FF20;
void adc_pec7_scan_init(void) /* 430069: 0x5E538 */
{
    b_FD7A_2 = 0;
    b_FD7A_5 = 0;
    b_FD7A_3 = 0;
    b_FD7A_4 = 0;
    b_FD7A_9 = 0;
    b_FD7C_1 = 0;
    b_FD7E_0 = 0;
    i_FBEA = 0;
    b_FD7C_9 = 0;
    b_FD7A_6 = 0;
    b_FD7A_8 = 0;
    b_FD7C_11 = 0;
    b_FD7C_15 = 0;
    b_FD7C_13 = 1;
    b_FD7C_14 = 1;
    b_FD7A_15 = 0;
    b_FD7C_2 = 0;
#if SW_VERSION == 430069
    b_FD7C_7 = 0;
#endif
    i_FBE2 = 0;
    i_FBE3 = 0;
    x_E5E8 = 3;
    x_E5A8 = c_7089A;
    if (v_40152 < (c_70A80 >> 1) + 1)
        v_40152 = (c_70A80 >> 1) + 1;
#if SW_VERSION == 430037
    i_FBE5 = c37_70A4B - 1;
#else
    i_FBE5 = i_FBE6 - 1;
#endif
    b_FD7C_3 = 0;
    x_E580 = 0x186A;
    x_u32_E582 = (uint32)20 * 0x186A;
    x_E586 = 0;
    i_FBE4 = 0;
    if (c_70A3F == 0)
        b_FD7A_13 = 1;
    else
        b_FD7A_13 = 0;
    _trap(0x60);
    SRCP7_FCFC = 0xFE9E;
    DSTP7_FCFE = (uint16)&x_E5B4;
    PECC7_FECE = 0x0212;
    if (flt_crank_cam_sync || v_411E7 < c_70A84) {
        _bfld(CCM3_FF58, CCM_CH3, 0xA000);
        CC24_FE70 = 0x1001;
        _bfld(CCM6_FF26, CCM_CH0, 0x0005);
        e_F170 = 0x72;
    }
    T5CON_FF46 = 0xA002;
    T5_FE46 = 0;
    T5IC_FF66 = 0x76;
    T6CON_FF48 = 0x0085;
    T6IC_FF68 = 0x71;
    _bfld(CCM3_FF58, CCM_CH2, 0x0B00);
    CC14IC_FF94 = 0x6C;
    _bfld(T01CON_FF50, 0x004F, 0x000A);
    T0_FE50 = 0x1000;
    _bfld(T78CON_FF20, 0x004F, 0x000A);
    T7_F050 = 0x1000;
    T78CON_FF20_6 = 1;
    b_FD7C_0 = 0;
    b_FD7C_5 = 0;
    _bfld(CCM3_FF58, CCM_CH1, 0x00B0);
    CC13IC_FF92 = 0x6E;
}

void timer_irq_init(void) /* 430069: 0x5E646; name inferred */
{
    e_F170 = 0;
    T6IC_FF68 = 0;
    CC14IC_FF94 = 0;
    CC15IC_FF96 = 0;
    T5IC_FF66 = 0;
    CRIC_FF6A = 0;
    T6CON_FF48_6 = 0;
    T5CON_FF46_6 = 0;
    T01CON_FF50_6 = 0;
    T78CON_FF20_6 = 0;
    b_FD7A_5 = 0;
    b_FD7A_2 = 1;
    b_FD7E_1 = 0;
    x_E578 = 0xFFFF;
    x_E57A = 0xFFFF;
    b_FD7C_4 = 0;
    x_E5E6 = 0xFFFF;
    x_E59C = 0xFFFF;
    _bfld(CCM3_FF58, CCM_CH1, 0);
    CC13IC_FF92 = 0;
}

/* xp0_req_frame_decode: XP0 request handler (bit-pair decode of i_FC23..i_FC26) */
void xp0_req_frame_decode(void) /* 430069: 0x5E68A */
{
    register uint16 a, b, c, s;
    if (b_FDE8_5 || b_FDE8_13 || i_FC22 != 0x96) {
        b_FD82_9 = 0;
        b_FD82_8 = 1;
        b_FDE8_13;
        b_FDE8_5 = 0;
    } else {
        s = i_FDE6;
        if (b_FD82_9) {
            a = i_FC26;
            a |= i_FC24 << 8;
            a &= 0x5555;
            a |= ((i_FC25 << 1) | (i_FC23 << 9)) & 0xAAAA;
            b = i_FC26 >> 1;
            b |= i_FC24 << 7;
            b &= 0x5555;
            b |= (i_FC25 | (i_FC23 << 8)) & 0xAAAA;
            c = ~(a & b);
            i_FDE0 |= c & a & (i_FDE6 & x_E62A);
            i_FDE2 |= ~(a | b) & (i_FDE6 & x_E62A);
            i_FDE4 |= c & b & (i_FDE6 & x_E62A);
        } else {
            b_FD82_9 = 1;
        }
        x_E628 = i_FDE0 | i_FDE2 | i_FDE4;
        x_E62C = x_E62A;
        x_E62A = s;
    }
    i_FDE6 |= 0xFFFF;
    i_FC22 = 0x69;
    b_FDE8_13 = 1;
    _bfld(XP0IC_F186, 0x80, 0x80);
}

/* xp0_isr_frame_check: XP0 interrupt-side frame check */
void xp0_isr_frame_check(void) /* 430069: 0x5E796 */
{
    register uint16 t;
    if (b_FDE8_7 || b_FDE8_15 || b_FDE8_6 || b_FDE8_14 || i_FC1D != 0xA6) {
        b_FD84_2 = 0;
        b_FD84_1 = 1;
        b_FDE8_15 || b_FDE8_14;
        b_FDE8_7 = 0;
        b_FDE8_6 = 0;
    } else if (b_FD84_2) {
        t = (i_FC1E << 8) | i_FC1F;
        i_FDEC |= ~(x_E648 | t) & 0xFEFF;
        i_FDEA |= x_E648 & t & 0xFEFF;
        x_E644 = i_FDEA | i_FDEC;
    } else {
        b_FD84_2 = 1;
    }
    i_FC1D = 0x59;
    b_FDE8_15 = 1;
    _bfld(XP0IC_F186, 0x80, 0x80);
}

/* xp0_frame_checksum_step: XP0 channel status refresh. For each of six channels whose enable
 * bit is set in i_FB9D, gate the channel mask table x_EE27A[] against the live
 * pair (x_E62C & x_E62A): set the channel's bit in i_FB9B when the gate passes
 * and clear it in i_FB9C regardless; then latch i_FB9C into i_FB9D. Finally fold
 * the three condition words i_FDE2/i_FDE0/i_FDE4 into a six-bit status that is
 * OR'd into i_FC1C. Reached through the program dispatch table. */
void xp0_frame_checksum_step(void) /* 430069: 0x5F306 */
{
    uint16 acc;
    uint16 i;

    xp0_isr_frame_check();
    xp0_req_frame_decode();
    acc = i_FB9D;
    for (i = 0; i < 6; i++) {
        if ((1 << i) & acc) {
            if (x_EE27A[i] & (x_E62C & x_E62A))
                i_FB9B |= (uint8)(1 << i);
            i_FB9C &= ~(uint8)(1 << i);
        }
    }
    i_FB9D = i_FB9C;

    acc = 0;
    if (b_FDE2_3 || b_FDE0_3 || b_FDE4_3) acc = 1;
    if (b_FDE2_0 || b_FDE0_0 || b_FDE4_0) acc |= 2;
    if (b_FDE2_5 || b_FDE0_5 || b_FDE4_5) acc |= 4;
    if (b_FDE2_4 || b_FDE0_4 || b_FDE4_4) acc |= 8;
    if (b_FDE2_1 || b_FDE0_1 || b_FDE4_1) acc |= 0x10;
    if (b_FDE2_2 || b_FDE0_2 || b_FDE4_2) acc |= 0x20;
    i_FC1C |= (uint8)acc;
}

void xp0_status_latch_clear(void) /* 430069: 0x5E812 */
{
    b_FD84_2 = 0;
    i_FDEC = 0;
    i_FDEA = 0;
    x_E646 = i_FDCC;
    x_E648 = i_FDCC;
    i_FC1D = 0xA6;
}

/* hw_t3_timer_init: timer 3 stopped and its interrupt set to level 0x30; i_FBB7 / i_FBB8 and b_FD76_12 cleared; compare
   channels CC6..CC11 parked (interrupt off, mode off, compare value 0x0FFF, interrupt level 0x62..0x67), then the
   e_F176 / e_F19E interrupts (levels 0x59 / 0x58) with CCM6 channel 3 off */
extern uint8 i_FBB7, i_FBB8;
extern bit b_FD76_12;
extern volatile uint16 CC6_FE8C, CC7_FE8E, CC8_FE90, CC9_FE92, CC10_FE94, CC11_FE96;
/* Configure GPT1 timer T3 and its interrupt priority. */
void hw_t3_timer_init(void) /* 430069: 0x5EB76 */
{
    T3IC_FF62 = 0;
    T3CON_FF42 = 0;
    T3IC_FF62 = 0x30;
    i_FBB7 = 0;
    i_FBB8 = 0;
    b_FD76_12 = 0;
    CC6IC_FF84 = 0;
    _bfld(CCM1_FF54, CCM_CH2, 0);
    CC6_FE8C = 0x0FFF;
    CC6IC_FF84 = 0x64;
    CC10IC_FF8C = 0;
    _bfld(CCM2_FF56, CCM_CH2, 0);
    CC10_FE94 = 0x0FFF;
    CC10IC_FF8C = 0x65;
    CC8IC_FF88 = 0;
    _bfld(CCM2_FF56, CCM_CH0, 0);
    CC8_FE90 = 0x0FFF;
    CC8IC_FF88 = 0x66;
    CC11IC_FF8E = 0;
    _bfld(CCM2_FF56, CCM_CH3, 0);
    CC11_FE96 = 0x0FFF;
    CC11IC_FF8E = 0x67;
    CC7IC_FF86 = 0;
    _bfld(CCM1_FF54, CCM_CH3, 0);
    CC7_FE8E = 0x0FFF;
    CC7IC_FF86 = 0x62;
    CC9IC_FF8A = 0;
    _bfld(CCM2_FF56, CCM_CH1, 0);
    CC9_FE92 = 0x0FFF;
    CC9IC_FF8A = 0x63;
    e_F176 = 0;
    _bfld(CCM6_FF26, CCM_CH3, 0);
    e_F176 = 0x59;
    e_F19E = 0;
    e_F19E = 0x58;
}

/* Initialize CAPCOM PWM channels and interrupt control registers. */
void hw_capcom_pwm_init(void) /* 430069: 0x5EC08 */
{
    e_F176 = 0;
    _bfld(CCM6_FF26, CCM_CH3, 0);
    e_F19E = 0;
    CC6IC_FF84 = 0;
    _bfld(CCM1_FF54, CCM_CH2, 0);
    e_F1C2_6 = 0;
    P2_FFC0_6 = 0;
    DP2_FFC2_6 = 1;
    CC10IC_FF8C = 0;
    _bfld(CCM2_FF56, CCM_CH2, 0);
    e_F1C2_10 = 0;
    P2_FFC0_10 = 0;
    DP2_FFC2_10 = 1;
    CC8IC_FF88 = 0;
    _bfld(CCM2_FF56, CCM_CH0, 0);
    e_F1C2_8 = 0;
    P2_FFC0_8 = 0;
    DP2_FFC2_8 = 1;
    CC11IC_FF8E = 0;
    _bfld(CCM2_FF56, CCM_CH3, 0);
    e_F1C2_11 = 0;
    P2_FFC0_11 = 0;
    DP2_FFC2_11 = 1;
    CC7IC_FF86 = 0;
    _bfld(CCM1_FF54, CCM_CH3, 0);
    e_F1C2_7 = 0;
    P2_FFC0_7 = 0;
    DP2_FFC2_7 = 1;
    CC9IC_FF8A = 0;
    _bfld(CCM2_FF56, CCM_CH1, 0);
    e_F1C2_9 = 0;
    P2_FFC0_9 = 0;
    DP2_FFC2_9 = 1;
    T3IC_FF62 = 0;
    T3CON_FF42 = 0;
    b_FD76_6 = 0;
    b_FD76_7 = 0;
    b_FD76_14 = 0;
    b_FD76_8 = 0;
    b_FD76_9 = 0;
    b_FD76_10 = 0;
    b_FD76_11 = 0;
    b_FD76_15 = 0;
    P3_FFC4_3 = 0;
    b_FD76_0 = 0;
    b_FD74_4 = 0;
    b_FD74_10 = 0;
    b_FD76_1 = 0;
    b_FD74_5 = 0;
    b_FD74_11 = 0;
    b_FD76_2 = 0;
    b_FD74_6 = 0;
    b_FD74_12 = 0;
    b_FD76_3 = 0;
    b_FD74_7 = 0;
    b_FD74_13 = 0;
    b_FD76_4 = 0;
    b_FD74_8 = 0;
    b_FD74_14 = 0;
    b_FD76_5 = 0;
    b_FD74_9 = 0;
    b_FD74_15 = 0;
}

/* Disable all 6 ignition CAPCOM output channels and clear their state words. */
void hw_ign_capcom_all_off(void) /* 430069: 0x5EFF0 */
{
    OFF(CC0IC_FF78, CCM0_FF52, CCM_CH0, 0, x_E48A)
    OFF(CC4IC_FF80, CCM1_FF54, CCM_CH0, 4, x_E48C)
    OFF(CC2IC_FF7C, CCM0_FF52, CCM_CH2, 2, x_E48E)
    OFF(CC5IC_FF82, CCM1_FF54, CCM_CH1, 5, x_E490)
    OFF(CC1IC_FF7A, CCM0_FF52, CCM_CH1, 1, x_E492)
    OFF(CC3IC_FF7E, CCM0_FF52, CCM_CH3, 3, x_E494)
    e_F172 = 0;
    _bfld(CCM6_FF26, CCM_CH1, 0);
    e_F196 = 0;
    x_E4A6 = 0;
    x_E4A8 = 0;
    x_E4A2 = 0;
    x_E4A4 = 0;
}

void hw_ign_mask_e7e8_load(void) /* 430069: 0x5F08A */ { x_E7E8 = ~c_6E870 & 0x3F; }

/* hw_cc16_stop_reload: x_E626 = 0, clear b_FD82_5, stop CC16 (CCM4 channel 0) and reload CC16IC = 0x56 */
extern uint16 x_E626;
extern bit b_FD82_5;
void hw_cc16_stop_reload(void) /* 430069: 0x5F2E2 */ { x_E626 = 0; b_FD82_5 = 0; e_F160 = 0; _bfld(CCM4_FF22, CCM_CH0, 0); e_F160 = 0x56; }

void hw_cc16_stop(void) /* 430069: 0x5F2FA */ { e_F160 = 0; _bfld(CCM4_FF22, CCM_CH0, 0); }

void hw_cc_ch5_ch7_disable_a(void) /* 430069: 0x5F3BC */
{
    _bfld(CCM5_FF24, CCM_CH1, 0);
    b_F16A_6 = 0;
    _bfld(CCM7_FF28, CCM_CH3, 0);
    b_F194_6 = 0;
    b_FD82_15 = 0;
    b_FFD0_5 = 1;
}

void hw_cc_ch5_ch7_disable_b(void) /* 430069: 0x5F3D2 */
{
    _bfld(CCM5_FF24, CCM_CH1, 0);
    b_F16A_6 = 0;
    _bfld(CCM7_FF28, CCM_CH3, 0);
    b_F194_6 = 0;
    b_FD82_15 = 0;
    b_FFD0_5 = 1;
}

extern volatile uint16 i_FDD6, i_FDD8, i_FDDA, x_E552;
extern bit b_FD70_5;

/* hw_digital_inputs_debounce (037 f37_549A6): debounce digital inputs on P3/P4/P8 against mirrored state
   (i_FDD6/i_FDD8/i_FDDA) over a 3-tick T1_FE52 delay, and update ADC hysteresis bit b_FD70_5/6. */
void hw_digital_inputs_debounce(void) /* 430069: 0x5F3E8 */
{
    uint16 d3, t;
    uint8 d4, d8;
    d3 = (P3_FFC4 ^ i_FDD6 ^ 0x1000) & 0x1822;
    d4 = (uint8)(uint16)(((uint8)((sint16)i_FDD8 >> 8) ^ P4_FFC8 ^ 0x0030) & 0x0030);
    #pragma c166cc bytezext
    d8 = (uint8)(uint16)(((uint8)i_FDDA ^ P8_FFD4) & 0x0040);
    t = T1_FE52;
    do {
    } while ((uint16)(T1_FE52 - t) < 3);
    if (d3 != 0)
        i_FDD6 = ((P3_FFC4 ^ i_FDD6 ^ 0x1000) & d3 & 0x1822) ^ i_FDD6;
    if (d4 != 0)
        i_FDD8 = ((((uint8)((sint16)i_FDD8 >> 8) ^ P4_FFC8 ^ 0x0030) & d4 & 0x0030) << 8) ^ i_FDD8;
    if (d8 != 0) {
        #pragma c166cc bytezext
        i_FDDA = (((uint8)i_FDDA ^ P8_FFD4) & d8 & 0x0040) ^ i_FDDA;
    }
    if ((x_E552 & 0x03FF) > 0x0332)
        b_FD70_5 = 1;
    else if ((x_E552 & 0x03FF) < 0x0170)
        b_FD70_5 = 0;
    b_FD70_6 = b_FD70_5;
}

void ext_store_fdca(void) /* 430069: 0x5F4BE; name inferred */
{
    fv_80000 = hw_port_shadow_fdca;
}

void wait_e520_t8(void) /* 430069: 0x5F4CC; name inferred */
{
    uint16 t0 = T1_FE52;
    while ((x_E520 & 0x03FF) < 0x00EB && (uint16)(T1_FE52 - t0) < 0x6DDD)
        _srvwdt();
}

void port_init(void) /* 430069: 0x5F4F2; name inferred */
{
    _bfld(i_FDCC, MASK_HI8, 0);
    _bfld(i_FDCC, MASK_LO8, 0);
    _bfld(P3_FFC4, 0x0018, 0x0010);
    _bfld(DP3_FFC6, 0x0018, 0x0018);
    _bfld(P3_FFC4, 0x8400, 0x8400);
    _bfld(DP3_FFC6, 0x8400, 0x8400);
    _bfld(P4_FFC8, 0x0040, 0x0040);
    _bfld(DP4_FFCA, 0x0040, 0x0040);
    _bfld(P6_FFCC, 0x00EF, 0x002F);
    _bfld(DP6_FFCE, 0x00EF, 0x00EF);
    _bfld(P7_FFD0, 0x00A0, 0x00A0);
    _bfld(DP7_FFD2, 0x00A0, 0x00A0);
    _bfld(P8_FFD4, 0x0033, 0x0033);
    _bfld(DP8_FFD6, 0x0033, 0x0033);
    hw_port_shadow_fdca = 0x0078;
    fv_80000 = hw_port_shadow_fdca;
    _bfld(e_F1C2, MASK_LO8, 0);
    _bfld(e_F1C6, MASK_LO8, 0);
    _bfld(e_F1C2, MASK_HI8, 0);
    _bfld(e_F1C6, MASK_HI8, 0);
    _bfld(e_F1CE, MASK_LO8, 0);
    _bfld(e_F1D2, MASK_LO8, 0);
    _bfld(e_F1D6, MASK_LO8, 0);
    _bfld(i_FDD2, MASK_HI8, 0);
    _bfld(i_FDD2, MASK_LO8, 0x000F);
}

void ssc_init(void) /* 430069: 0x5F58C; name inferred */
{
    uint16 t;
    SSCCON_FFB2_15 = 0;
    _atomic(4);
    SSCRIC_FF74 = 0;
    SSCTIC_FF72 = 0;
    SSCEIC_FF76 = 0;
    CC7IC_u8_F186 = 0;
    b_FDCA_4 = 1;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_4 = 1;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_3 = 1;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_6 = 1;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    b_FDCA_7 = 0;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    t = T1_FE52;
    while ((uint16)(T1_FE52 - t) < 5)
        ;
    DP3_FFC6_8 = 0;
    _nop();
    P3_FFC4_9 = 1;
    DP3_FFC6_9 = 1;
    _nop();
    P3_FFC4_13 = 1;
    DP3_FFC6_13 = 1;
    b_FD82_10 = 0;
    i_FDE8 = 0;
}

void t4_start(void) /* 430069: 0x5F746; name inferred */
{
    T4_FE44 = 0x0BB8;
    _bfld(T4CON_vol_u16_FF44, MASK_LO8, 0x00C0);
    _bfld(T4IC_vol_u16_FF64, MASK_LO8, 0x005B);
    i_FCB4 = 9;
}

void t4_stop(void) /* 430069: 0x5F75A */ { T4IC_FF64 = 0; T4CON_FF44 = 0; }

/* hw_p7_io_and_cc_init: the counterpart of pwm_init: PWM channels 0-3 (P7.0-P7.3 push-pull outputs, period registers e_F030..e_F036
   cleared, pulse widths e_F038..e_F03E, PWMCON0/PWMCON1 channel bits set), then P2.12 / CC12 (interrupt level 0x55,
   compare at T1 + 0x0753 - x_E63A, CCM3 channel 0 mode 0x0D) and P8.7 / CC23 (e_F16E = 0x53, compare at
   e_F052 + 0x493E - x_E638, CCM5 channel 3 mode 0x0D) */
extern bit e_F1D2_0, e_F1D2_1, e_F1D2_2, e_F1D2_3, DP7_FFD2_0, DP7_FFD2_1, DP7_FFD2_2, DP7_FFD2_3;
extern bit e_F1C2_12, DP2_FFC2_12, e_F1D6_7, DP8_FFD6_7;
extern uint16 e_F030, e_F032, e_F034, e_F036, e_F038, e_F03A, e_F03C, e_F03E, CC12IC_u16_FF90, e_u16_F16E;
extern volatile uint16 CC12_FE98, CC23_FE6E;
void hw_p7_io_and_cc_init(void) /* 430069: 0x5F7F6 */
{
    e_F17E = 0x52;
    P7_FFD0_0 = 0;
    e_F1D2_0 = 0;
    DP7_FFD2_0 = 1;
    e_F030 = 0;
    e_F038 = 0x0752;
    PWMCON0_FF30 |= 0x0011;
    PWMCON1_FF32 |= 0x0001;
    P7_FFD0_1 = 0;
    e_F1D2_1 = 0;
    DP7_FFD2_1 = 1;
    e_F032 = 0;
    e_F03A = 0x0752;
    PWMCON0_FF30 |= 0x0022;
    PWMCON1_FF32 |= 0x0002;
    b_FDF0_15 = 1;
    e_F1D2_2 = 0;
    P7_FFD0_2 = 1;
    DP7_FFD2_2 = 1;
    e_F034 = 0;
    e_F03C = 0xEA5F;
    PWMCON0_FF30 |= 0x0404;
    PWMCON1_FF32 |= 0x0004;
    P7_FFD0_3 = 1;
    e_F1D2_3 = 0;
    DP7_FFD2_3 = 1;
    e_F036 = 0;
    e_F03E = 0x12BF;
    PWMCON0_FF30 |= 0x0008;
    PWMCON1_FF32 |= 0x0008;
    P2_FFC0_12 = 1;
    e_F1C2_12 = 0;
    DP2_FFC2_12 = 1;
    CC12IC_u16_FF90 = 0x0055;
    CC12_FE98 = 0x0753 - x_E63A + T1_FE52;
    _bfld(CCM3_FF58, CCM_CH0, 0x000D);
    P8_FFD4_7 = 1;
    e_F1D6_7 = 0;
    DP8_FFD6_7 = 1;
    e_u16_F16E = 0x0053;
    CC23_FE6E = 0x493E - x_E638 + e_F052;
    _bfld(CCM5_FF24, CCM_CH3, 0xD000);
}

void pwm_init(void) /* 430069: 0x5F8AA; name inferred */
{
    e_F17E = 0;
    if (e_F162 != 0) {
        _bfld(CCM4_FF22, CCM_CH1, 0);
        eb_F162 = 0;
        P7_FFD0_0 = 0;
        PWMCON1_FF32_0 = 1;
        PWMCON0_FF30_0 = 1;
        b_FD82_3 = 1;
    }
    PWMCON0_FF30 &= 0xEEEE;
    PWMCON1_FF32 &= 0xFFEE;
    P7_FFD0_0 = 1;
    if (e_F168 != 0) {
        _bfld(CCM5_FF24, CCM_CH0, 0);
        eb_F168 = 0;
        P7_FFD0_1 = 0;
        PWMCON1_FF32_1 = 1;
        PWMCON0_FF30_1 = 1;
        b_FD82_4 = 1;
    }
    PWMCON0_FF30 &= 0xDDDD;
    PWMCON1_FF32 &= 0xFFDD;
    P7_FFD0_1 = 1;
    PWMCON0_FF30 &= 0x7777;
    PWMCON1_FF32 &= 0xFF77;
    P7_FFD0_3 = 0;
    b_FDF0_15 = 0;
    PWMCON0_FF30 &= 0xBBBB;
    PWMCON1_FF32 &= 0xFFBB;
    P7_FFD0_2 = 0;
    _bfld(CCM3_FF58, CCM_CH0, 0);
    CC12IC_FF90_6 = 0;
    P2_FFC0_12 = 1;
    _bfld(CCM4_FF22, CCM_CH2, 0);
    e_F164_6 = 0;
    P8_FFD4_2 = 1;
    _bfld(CCM5_FF24, CCM_CH3, 0);
    e_F16E_6 = 0;
    P8_FFD4_7 = 1;
}

void hw_cc_ccm5_ch2_stop(void) /* 430069: 0x5F946 */ { e_F16C = 0; _bfld(CCM5_FF24, CCM_CH2, 0); }

/* hw_pec2_pec3_spi_init (037 f37_558EA): init PEC pointers, safety monitor markers (x_E68E/i_FDDC, x_E003..x_E00A=3, x_E011=~x_E010), call fuel_rom_chk_init */
extern volatile uint16 DSTP3_FCEE, SRCP2_FCE8;
extern bit b_FD7E_12;
extern uint8 x_E68E, x_E68F;
extern uint16 x_u16_E68E;
extern uint8 x_E003, x_E004, x_E007, x_E008, x_E009, x_E00A, x_E010, x_E011;
extern uint16 i_FDDC;
extern void fuel_rom_chk_init(void);
void hw_pec2_pec3_spi_init(void) /* 430069: 0x5F952 */
{
#pragma c166cc noxrnp
    DSTP3_FCEE = 0xF0B0;
    SRCP2_FCE8 = 0xF0B2;
    b_FD7E_10 = 1;
    b_FD7E_12 = 1;
    x_E68E = 0xA5;
    x_E68F = 0xA5;
    i_FDDC = x_u16_E68E;
    x_E003 = 3;
    x_E004 = 3;
    x_E005 = 3;
    x_E006 = 3;
    x_E007 = 3;
    x_E008 = 3;
    x_E009 = 3;
    x_E00A = 3;
    x_E011 = ~x_E010;
    fuel_rom_chk_init();
#pragma c166cc noxrnp off
}

/* hw_ssc_spi_init: SSC disabled (SSCCON.15), its receive / transmit interrupts (levels 0x69 / 0x2A) and XP0IC (0x6A) set under
   one atomic sequence, bit 6 of the external port hw_port_shadow_fdca set, x_E634 = 0x1000, x_E014 cleared, b_FD80_3 / b_FD82_10
   cleared, b_FD80_7 set */
extern uint16 x_E634;
extern uint8 x_E014;
extern bit b_FD80_3, b_FD80_7;
/* Configure synchronous serial interface (SSC/SPI) baud rate and interrupts. */
void hw_ssc_spi_init(void) /* 430069: 0x5F9BE */
{
    SSCCON_FFB2_15 = 0;
    _atomic(3);
    SSCRIC_FF74 = 0x69;
    SSCTIC_FF72 = 0x2A;
    XP0IC_F186 = 0x6A;
    b_FDCA_6 = 1;
    _atomic(3);
    fv_80000 = hw_port_shadow_fdca;
    x_E634 = 0x1000;
    b_FD80_3 = 0;
    x_E014 = 0;
    b_FD82_10 = 0;
    b_FD80_7 = 1;
}

void hw_relay_pin_clear(void) /* 430069: 0x5FDDE */
{
    if (b_FD06_6)
        P8_FFD4_3 = 0;
    else
        P4_FFC8_7 = 0;
}

/* Store v into *a and its offset mirror (v - 0x6393) into *b. */
void ram_mirror_u16_store(uint16 *a, uint16 *b, uint16 v) /* 430069: 0x5FDEA */
{
    *a = v;
    *b = v - 0x6393;
}

/* Store v into *a and its offset mirror (v - 0x93) into *b. */
void ram_mirror_u8_store(uint8 *a, uint8 *b, uint8 v) /* 430069: 0x5FE0A */
{
    *a = v;
    *b = v - 0x93;
}

void sw_reset_counted(uint8 v) /* 430069: 0x61192; name inferred */
{
    if (mon_l2_wdg_state != 0x3B) {
        ram_mirror_u8_store(&x_E7E9, &x_E7EB, v);
        ram_mirror_u8_store(&sw_reset_cnt, &x_E7EE, ++sw_reset_cnt);
        if (sw_reset_cnt <= 7) {
            x_E7FC = 0x0020;
            x_E7FE = ONES_FF1E ^ 0x0020;
            _srst();
        } else {
            b_FD7E_13 = 1;
            mon_l2_wdg_state = 0x3B;
        }
    }
}

void diag_session_dispatch(uint16 a) /* 430069: 0x6255A */
{
    switch (a) {
    case 0:
        v_4289A = 0x2C;
        diag_session_fsm(&v_4289A);
        break;
    case 1:
        v_4289A = 0x2D;
        diag_session_fsm(&v_4289A);
        break;
    }
}

/* hw_t4_start_and_maf_read (037 0x58C52): start T4, enable interrupts (b_FF10_11 = PSW.IEN), read the MAF channel */
extern void maf_adc_read(void);
void hw_t4_start_and_maf_read(void) /* 430069: 0x6386E */
{
    t4_start();
    b_FF10_11 = 1;
    maf_adc_read();
}

void periph_reinit(void) /* 430069: 0x6387A; name inferred */
{
    uint16 t;
    t = T1_FE52;
    while ((b_FDE8_15 || b_FDE8_14) && (uint16)(T1_FE52 - t) < 0x00BB)
        ;
    i_FDCC = 0;
    xp0_status_latch_clear();
    xp0_isr_frame_check();
    t = T1_FE52;
    while ((b_FDE8_15 || b_FDE8_14) && (uint16)(T1_FE52 - t) < 0x00BB)
        ;
    b_FF10_11 = 0;
    port_init();
    hw_relay_pin_config();
    hw_ign_capcom_all_off();
    hw_capcom_pwm_init();
    timer_irq_init();
    pwm_init();
    diag_session_dispatch(1);
    hw_cc_ccm5_ch2_stop();
    hw_cc_ch5_ch7_disable_b();
    hw_relay_pin_clear();
    hw_cc16_stop();
    ssc_init();
    adc_stop();
    t4_stop();
    immo_cc_rx_disable();
}

void hw_relay_pin_config(void) /* 430069: 0x638FC */
{
    if (b_FD06_6) {
        b_FFD4_3 = 0;
        b_F1D6_3 = 0;
        b_FFD6_3 = 1;
        b_FFC8_7 = 1;
        b_F1CA_7 = 0;
        b_FFCA_7 = 1;
    } else {
        b_FFC8_7 = 0;
        b_FFCA_7 = 1;
    }
}

/* Capture/compare output channels 0-5 (CC0..CC5 on P2.0-P2.5), driven by the idle actuator code:
   hw_ign_capcom_ch_arm arms channel ch to switch after t timer-1 ticks, hw_ign_capcom_ch_off switches it off and parks the pin high. */
/* CCxICW: the CCxIC register written as a whole word (mov CCxIC, #data16) next to its byte clear */
extern uint16 CC0ICW_FF78, CC1ICW_FF7A, CC2ICW_FF7C, CC3ICW_FF7E, CC4ICW_FF80, CC5ICW_FF82;
extern volatile uint16 CC0_FE80, CC1_FE82, CC2_FE84, CC3_FE86, CC4_FE88, CC5_FE8A;

/* arm one channel: interrupt off, mode off, pin high; then set the compare value and the mode,
   and back out at once when the compare time has already passed */
#define CC_ARM(ic, icw, icv, ccm, m, on, b, cc) \
        ic = 0; _bfld(ccm, m, 0); e_F1C2_##b = 0; P2_FFC0_##b = 1; DP2_FFC2_##b = 1; \
        icw = icv; P2_FFC0_##b = 0; cc = T1_FE52 + t; _bfld(ccm, m, on); \
        if (t < 0x8000 && (uint16)(T1_FE52 - cc) <= 0x7FFF) { _bfld(ccm, m, 0); P2_FFC0_##b = 1; }

#pragma c166cc swtab 6E262
void hw_ign_capcom_ch_arm(uint8 ch, uint16 t) /* 430069: 0x5F0C8 */
{
    switch (ch) {
    case 0: CC_ARM(CC0IC_FF78, CC0ICW_FF78, 0x5C, CCM0_FF52, 0x000F, 0x000D, 0, CC0_FE80) break;
    case 1: CC_ARM(CC4IC_FF80, CC4ICW_FF80, 0x5D, CCM1_FF54, 0x000F, 0x000D, 4, CC4_FE88) break;
    case 2: CC_ARM(CC2IC_FF7C, CC2ICW_FF7C, 0x5E, CCM0_FF52, 0x0F00, 0x0D00, 2, CC2_FE84) break;
    case 3: CC_ARM(CC5IC_FF82, CC5ICW_FF82, 0x5F, CCM1_FF54, 0x00F0, 0x00D0, 5, CC5_FE8A) break;
    case 4: CC_ARM(CC1IC_FF7A, CC1ICW_FF7A, 0x60, CCM0_FF52, 0x00F0, 0x00D0, 1, CC1_FE82) break;
    case 5: CC_ARM(CC3IC_FF7E, CC3ICW_FF7E, 0x61, CCM0_FF52, 0xF000, 0xD000, 3, CC3_FE86) break;
    }
}

#pragma c166cc swtab 6E26E
void hw_ign_capcom_ch_off(uint8 ch) /* 430069: 0x5F264 */
{
    switch (ch) {
    case 0:
        CC0IC_FF78 = 0;
        _bfld(CCM0_FF52, CCM_CH0, 0);
        e_F1C2_0 = 0;
        P2_FFC0_0 = 1;
        DP2_FFC2_0 = 1;
        break;
    case 1:
        CC4IC_FF80 = 0;
        _bfld(CCM1_FF54, CCM_CH0, 0);
        e_F1C2_4 = 0;
        P2_FFC0_4 = 1;
        DP2_FFC2_4 = 1;
        break;
    case 2:
        CC2IC_FF7C = 0;
        _bfld(CCM0_FF52, CCM_CH2, 0);
        e_F1C2_2 = 0;
        P2_FFC0_2 = 1;
        DP2_FFC2_2 = 1;
        break;
    case 3:
        CC5IC_FF82 = 0;
        _bfld(CCM1_FF54, CCM_CH1, 0);
        e_F1C2_5 = 0;
        P2_FFC0_5 = 1;
        DP2_FFC2_5 = 1;
        break;
    case 4:
        CC1IC_FF7A = 0;
        _bfld(CCM0_FF52, CCM_CH1, 0);
        e_F1C2_1 = 0;
        P2_FFC0_1 = 1;
        DP2_FFC2_1 = 1;
        break;
    case 5:
        CC3IC_FF7E = 0;
        _bfld(CCM0_FF52, CCM_CH3, 0);
        e_F1C2_3 = 0;
        P2_FFC0_3 = 1;
        DP2_FFC2_3 = 1;
        break;
    }
}

#pragma c166cc swtab off

void hw_ign_dwell_schedule(void) /* 430069: 0x5EED2 */
{
    extern uint16 x_E4AC, x_E4AA, x_E4AE, x_E4B0, x_E4B2, x_E4B4, x_E496[6], CC25_FE72;
    extern uint8 i_FB9E[6];
    extern bit b_FD70_10, b_FD70_11, b_FD70_12, b_FD70_13, b_FD70_14, b_FD70_15;
    extern bit b_FD72_0, b_FD72_1, b_FD72_2, b_FD72_3, b_FD72_4, b_FD72_5, b_FD72_6, b_FD72_7;
    extern bit b_FDD4_0, b_FDD4_1, b_FDD4_2, b_FDD4_3, b_FDD4_4, b_FDD4_5;
    extern bit b_FDD4_6, b_FDD4_7, b_FDD4_8, b_FDD4_9, b_FDD4_10, b_FDD4_11;

    b_FD70_10 = 1;
    b_FD70_11 = 0;
    x_E4AC = 0;
    x_E4AA = 0x1000;
#pragma c166cc lconstw
    x_E4AE = (uint16)VSEL(0x001D195CUL, 0x001D1710UL);
    x_E4B0 = (uint16)(VSEL(0x001D195CUL, 0x001D1710UL) >> 16);
    x_E4B2 = (uint16)VSEL(0x001D194CUL, 0x001D1700UL);
    x_E4B4 = (uint16)(VSEL(0x001D194CUL, 0x001D1700UL) >> 16);
#pragma c166cc lconstw off
    b_FDD4_6 = 1; b_FDD4_0 = 1; b_FD70_12 = 0; b_FD70_13 = 0; i_FB9E[0] = 0; x_E496[0] = 0;
    b_FDD4_7 = 1; b_FDD4_1 = 1; b_FD70_14 = 0; b_FD70_15 = 0; i_FB9E[1] = 0; x_E496[1] = 0;
    b_FDD4_8 = 1; b_FDD4_2 = 1; b_FD72_0 = 0; b_FD72_1 = 0; i_FB9E[2] = 0; x_E496[2] = 0;
    b_FDD4_9 = 1; b_FDD4_3 = 1; b_FD72_2 = 0; b_FD72_3 = 0; i_FB9E[3] = 0; x_E496[3] = 0;
    b_FDD4_10 = 1; b_FDD4_4 = 1; b_FD72_4 = 0; b_FD72_5 = 0; i_FB9E[4] = 0; x_E496[4] = 0;
    b_FDD4_11 = 1; b_FDD4_5 = 1; b_FD72_6 = 0; b_FD72_7 = 0; i_FB9E[5] = 0; x_E496[5] = 0;
    CC25_FE72 = 0x0FFF;
    _bfld(e_F172, MASK_LO8, 0x005A);
    _bfld(CCM6_FF26, CCM_CH1, 0x0050);
    _bfld(e_F196, MASK_LO8, 0x004B);
    _bfld(CC0IC_FF78, MASK_LO8, 0); CC0_FE80 = 0x0FFF; _bfld(CCM0_FF52, CCM_CH0, 0); _bfld(CC0IC_FF78, MASK_LO8, 0x005C);
    _bfld(CC4IC_FF80, MASK_LO8, 0); CC4_FE88 = 0x0FFF; _bfld(CCM1_FF54, CCM_CH0, 0); _bfld(CC4IC_FF80, MASK_LO8, 0x005D);
    _bfld(CC2IC_FF7C, MASK_LO8, 0); CC2_FE84 = 0x0FFF; _bfld(CCM0_FF52, CCM_CH2, 0); _bfld(CC2IC_FF7C, MASK_LO8, 0x005E);
    _bfld(CC5IC_FF82, MASK_LO8, 0); CC5_FE8A = 0x0FFF; _bfld(CCM1_FF54, CCM_CH1, 0); _bfld(CC5IC_FF82, MASK_LO8, 0x005F);
    _bfld(CC1IC_FF7A, MASK_LO8, 0); CC1_FE82 = 0x0FFF; _bfld(CCM0_FF52, CCM_CH1, 0); _bfld(CC1IC_FF7A, MASK_LO8, 0x0060);
    _bfld(CC3IC_FF7E, MASK_LO8, 0); CC3_FE86 = 0x0FFF; _bfld(CCM0_FF52, CCM_CH3, 0); _bfld(CC3IC_FF7E, MASK_LO8, 0x0061);
}

extern bit b_FDEE_15;
/* Interrupt handlers that keep the interrupted code's register bank and return with a bare reti (R15.2), as in
 * tick_isr.c and port_isr.c. SSCTINT (vector 0x0B4), CC16INT (0x0C0) and PWMINT (0x0FC). */
extern volatile uint16 CCM4_FF22, CC16IC_F160;
extern volatile bit PWMCON0_FF30_14, P6_FFCC_5;
extern bit b_FDE8_14, b_FD82_11, b_FD82_12, b_FDEE_15, b_FDF2_15;

#pragma c166cc isr nobank
#pragma c166cc isrpsw off
/* isr_ssc_tx_disable - SSCTINT: clears the request and enable flags of SSCTIC (the interrupt switches itself off). */
void isr_ssc_tx_disable(void) /* 430069: 0x6B526; name inferred */
{
    _bfld(SSCTIC_FF72, 0x00C0, 0);
}

/* isr_cc16_trigger_xp0 - CC16INT: disables CC16IC, sets the mode of CC16 to 0 (compare off; the timer select bit stays), sets
 * b_FDE8_14 (job 1 of XP0INT, f_6B076) and requests XP0INT with its enable set. */
void isr_cc16_trigger_xp0(void) /* 430069: 0x6BB16; name inferred */
{
    _bfld(CC16IC_F160, 0x0080, 0);
    _bfld(CCM4_FF22, 0x0007, 0);
    b_FDE8_14 = 1;
    _bfld(XP0IC_F186, 0x00C0, 0x00C0);
}

/* isr_pwm_ch2 - PWMINT: on the channel 2 request (PIR2) toggles b_FD82_12; when it becomes set, b_FDF2_15 takes
 * b_FDEE_15 in and b_FDEE_15 = b_FDF0_15. P6.5 = !b_FD82_11, and the request flag is cleared. */
void isr_pwm_ch2(void) /* 430069: 0x6BB2A; name inferred */
{
    if (PWMCON0_FF30_14) {
        b_FD82_12 ^= 1;
        if (b_FD82_12) {
            b_FDF2_15 |= b_FDEE_15;
            b_FDEE_15 = b_FDF0_15;
        }
        P6_FFCC_5 = !b_FD82_11;
        PWMCON0_FF30_14 = 0;
    }
}
#pragma c166cc isr off



/* Capture/compare output channels 6-11 (CC6..CC11 on P2.6-P2.11), the counterparts of hw_ign_capcom_ch_arm / hw_ign_capcom_ch_off for the
   upper channels with the pin levels the other way round: hw_cc6_11_set_high arms channel ch to switch after t timer-1 ticks,
   hw_cc6_11_set_low switches it off and leaves the pin low. */
extern bit e_F1C2_6, e_F1C2_7, e_F1C2_8, e_F1C2_9, e_F1C2_10, e_F1C2_11;
extern bit P2_FFC0_6, P2_FFC0_7, P2_FFC0_8, P2_FFC0_9, P2_FFC0_10, P2_FFC0_11;
extern bit DP2_FFC2_6, DP2_FFC2_7, DP2_FFC2_8, DP2_FFC2_9, DP2_FFC2_10, DP2_FFC2_11;
extern uint16 CCM1_FF54, CCM2_FF56;
extern uint8 CC6IC_FF84, CC7IC_FF86, CC8IC_FF88, CC9IC_FF8A, CC10IC_FF8C, CC11IC_FF8E;
extern volatile uint16 T1_FE52, CC6_FE8C, CC7_FE8E, CC8_FE90, CC9_FE92, CC10_FE94, CC11_FE96;

/* switch one channel off: interrupt off, mode off, pin low and driven */
#define CC_OFF_HI(ic, ccm, m, b) \
	ic = 0; _bfld(ccm, m, 0); e_F1C2_##b = 0; P2_FFC0_##b = 0; DP2_FFC2_##b = 1;
/* arm one channel: switched off as above, then the interrupt level, pin high, the compare value and the mode;
   back out at once when the compare time has already passed */
#define CC_ARM_HI(ic, icv, ccm, m, on, b, cc) \
	CC_OFF_HI(ic, ccm, m, b) \
	ic = icv; P2_FFC0_##b = 1; cc = T1_FE52 + t; _bfld(ccm, m, on); \
	if (t < 0x8000 && (uint16)(T1_FE52 - cc) <= 0x7FFF) { _bfld(ccm, m, 0); P2_FFC0_##b = 0; }

#pragma c166cc swtab 6E24A
void hw_cc6_11_set_high(uint8 ch, uint16 t) /* 430069: 0x5ECB8; name inferred */
{
	switch (ch) {
	case 0: CC_ARM_HI(CC6IC_FF84, 0x64, CCM1_FF54, CCM_CH2, 0x0D00, 6, CC6_FE8C) break;
	case 1: CC_ARM_HI(CC10IC_FF8C, 0x65, CCM2_FF56, CCM_CH2, 0x0D00, 10, CC10_FE94) break;
	case 2: CC_ARM_HI(CC8IC_FF88, 0x66, CCM2_FF56, CCM_CH0, 0x000D, 8, CC8_FE90) break;
	case 3: CC_ARM_HI(CC11IC_FF8E, 0x67, CCM2_FF56, CCM_CH3, 0xD000, 11, CC11_FE96) break;
	case 4: CC_ARM_HI(CC7IC_FF86, 0x62, CCM1_FF54, CCM_CH3, 0xD000, 7, CC7_FE8E) break;
	case 5: CC_ARM_HI(CC9IC_FF8A, 0x63, CCM2_FF56, CCM_CH1, 0x00D0, 9, CC9_FE92) break;
	}
}

#pragma c166cc swtab 6E256
void hw_cc6_11_set_low(uint8 ch) /* 430069: 0x5EE54; name inferred */
{
	switch (ch) {
	case 0: CC_OFF_HI(CC6IC_FF84, CCM1_FF54, CCM_CH2, 6) break;
	case 1: CC_OFF_HI(CC10IC_FF8C, CCM2_FF56, CCM_CH2, 10) break;
	case 2: CC_OFF_HI(CC8IC_FF88, CCM2_FF56, CCM_CH0, 8) break;
	case 3: CC_OFF_HI(CC11IC_FF8E, CCM2_FF56, CCM_CH3, 11) break;
	case 4: CC_OFF_HI(CC7IC_FF86, CCM1_FF54, CCM_CH3, 7) break;
	case 5: CC_OFF_HI(CC9IC_FF8A, CCM2_FF56, CCM_CH1, 9) break;
	}
}
#pragma c166cc swtab off

void hw_ram_mirror_zero_all(void) /* 430069: 0x5FA34; name inferred */
{
	ram_mirror_u8_store(&x_E7E9, &x_E7EB, 0);
	ram_mirror_u8_store(&x_E7EC, &x_E7ED, 0);
	ram_mirror_u8_store(&sw_reset_cnt, &x_E7EE, 0);
}

#pragma c166cc isrpsw on

/* hw_ram_mirror_pair_a / hw_ram_mirror_pair_b: ram_mirror_u8_mismatch on the pair x_E7EC / x_E7ED, and on x_E7E9 / x_E7EB or sw_reset_cnt / x_E7EE */
extern bit ram_mirror_u8_mismatch(uint8 *a, uint8 *b);
bit hw_ram_mirror_pair_a(void) /* 430069: 0x5F9F4; name inferred */
{
	if (ram_mirror_u8_mismatch(&x_E7EC, &x_E7ED))
		return 1;
	return 0;
}

bit hw_ram_mirror_pair_b(void) /* 430069: 0x5FA0C; name inferred */
{
	if (ram_mirror_u8_mismatch(&x_E7E9, &x_E7EB) || ram_mirror_u8_mismatch(&sw_reset_cnt, &x_E7EE))
		return 1;
	return 0;
}
#pragma c166cc isrpsw off
