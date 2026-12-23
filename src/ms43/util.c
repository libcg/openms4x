/* util.c - small shared helpers: filters, interpolation wrappers, bit and copy utilities */
#include "ms43.h"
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
#include "sess.h"

/* ROM identity check: 6 calibration bytes against the program-area copy */

#define SETUP(w, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, Z1, Z2) \
    w &= 0xFF03; a = c_nr_r_ls_diag_mes; b = c_t_cur_on_up_ls; c = c_t_cur_dly_ls_up; d = c_t_cur_off_up_ls; e = c_t_cur_dly_r_up_ls_mes_max; f = c_t_cur_dly_r_up_ls_mes_max_max; \
    g = 0xFFFF; h = 0xFF; i = c_nr_r_ls_diag_mes; j = Z1; k = c_t_cur_dly_ls_down; l = Z2; m = c_t_cur_dly_r_down_ls_mes_max; n = c_t_cur_dly_r_down_ls_mes_max_ma; o = 0xFFFF; p = 0xFF;

/* 226FE */
#define MIN2(x) if ((x) <= 2) (x) = 2;

extern const uint16 c_6E520[25];   /* 5 records of 5 words; word 2 is a pointer into x_EE10 */
extern uint8 i_F74D[];             /* DS2 reply buffer as bytes (DS2_REPLY, ds2.h) */

/* fault entry stubs: record the arguments, then call through the far code pointer in flash */

extern const uint16 c_iga_lgrd_ch;
extern const uint16 c_t_cur_dly_r_down_ls_mes_max;
extern const uint16 c_t_cur_dly_r_down_ls_mes_max_ma;
extern const uint16 c_t_cur_dly_r_up_ls_mes_max;
extern const uint16 c_t_cur_dly_r_up_ls_mes_max_max;
extern const uint16 c_t_cur_off_down_ls;
extern const uint16 c_t_cur_off_up_ls;
extern const uint16 c_t_iga_amt;          /* 430069: 0x708BE */
extern const uint16 c_t_max_ctr_amt_diag; /* 430069: 0x708CC */
extern const uint16 c_t_min_ch_3_act_pl;
extern const uint16 c_t_min_is_ch_3; /* 430069: 0x708EA */
extern const uint8 c_6E5D2[], c_6FFB0, c_6FFBA, c_6FFBB, c_6FFBC, c_6FFBD, c_6FFBE, c_6FFBF, c_70008, c_70009;
extern const uint8 c_7000A;
extern const uint8 c_7000B;
extern const uint8 c_7000C;
extern const uint8 c_7000D;
extern const uint8 c_abc_max_pvs_h_r_1;
extern const uint8 c_abc_max_pvs_h_r_2;
extern const uint8 c_conf_dmtl;
extern const uint8 c_nr_r_ls_diag_mes;
extern const uint8 c_stop_max_fsd; /* 430069: 0x70C56 */
extern const uint8 c_t_cur_dly_ls_down;
extern const uint8 c_t_cur_dly_ls_up;
extern const uint8 c_t_cur_on_down_ls;
extern const uint8 c_t_cur_on_up_ls;
extern const uint8 c_t_err_wheel; /* 430069: 0x70C95 */
extern const uint8 c_t_scc_asr;   /* 430069: 0x70CBF */
extern const uint8 c_tq_conv_can; /* 430069: 0x70D67 */
extern const uint8 c_tam_sub;
extern uint16 i_u16_F8DE, v_40C6A, v_40CC0, ti_bank_1, v_40DC8, v_40DCA, v_40DD8, v_40E2E, v_40F36, v_40F38, v_428C0[];
extern uint16 * x_E35C;
extern uint8 v_40101, tia, v_u8_arr_4102E[36], fv_41CEA, fv_41CE8;
extern volatile uint16 i_vol_u16_FDAE, S0BG_FEB4, S0TIC_vol_u16_FF6C, S0RIC_vol_u16_FF6E, S0EIC_vol_u16_FF70;
extern volatile uint16 S0CON_FFB0;

extern void flagrec_load(uint8 *p);
extern uint16 tab_axis_x_u8(uint16 a, uint16 b, uint8 c);
extern void tab_axis_y_u8(uint16 a, uint16 b, uint8 c);
extern uint16 tab_map_u16(uint16 a, uint16 b);
extern void (*fc_0020C)(void);
extern void (*fc_00208)(void);
/* a value saved across a call */
extern uint8 add_u8_sat(uint16 v, uint16 n);
extern uint8 sub_u8_sat(uint16 v, uint16 n);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern uint8 add_u8_sat(uint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

void asr_scc_state_init(void) /* 430069: 0x11614 */
{
    x_E0B4 = 0x3FF;
    x_E0B6 = 0x3FF;
    x_E0B8 = 0x3FF;
    v_40024 = 0;
    v_40029 = c_t_scc_asr;
}

void sys_e044_filter_init(void) /* 430069: 0x1163A */
{
    x_E084 = 0;
    x_E044 = x_E074 << 5;
    x_E046 = 0;
    x_E08E = 0;
    x_E090 = 0;
    x_E082 = 0;
    x_E09A = 0;
}

void pvs_diag_state_init(void) /* 430069: 0x1371A */
{
    flagrec_load(FMON_REC(FLT_106));
    b_FDBE_10 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_107));
    b_FDBE_11 = fmon_fault_active;
    b_FD0E_12 = 0;
    b_FD0E_13 = 0;
    v_4008E = c_abc_max_pvs_h_r_1;
    v_4008F = c_abc_max_pvs_h_r_2;
}

#if SW_VERSION == 430069   /* 430069 only: no 430037 code has the '0'..'Z' case bodies */
#pragma c166cc swtab 6C26A
/* base36_to_ascii: base-36 digit n (0..35) as its ASCII character '0'..'9', 'A'..'Z'; out of range gives '0' */
uint8 base36_to_ascii(uint8 n) /* 430069: 0x16A36 */
{
    uint8 c;
    switch (n) {
    case 0: c = '0'; break;
    case 1: c = '1'; break;
    case 2: c = '2'; break;
    case 3: c = '3'; break;
    case 4: c = '4'; break;
    case 5: c = '5'; break;
    case 6: c = '6'; break;
    case 7: c = '7'; break;
    case 8: c = '8'; break;
    case 9: c = '9'; break;
    case 10: c = 'A'; break;
    case 11: c = 'B'; break;
    case 12: c = 'C'; break;
    case 13: c = 'D'; break;
    case 14: c = 'E'; break;
    case 15: c = 'F'; break;
    case 16: c = 'G'; break;
    case 17: c = 'H'; break;
    case 18: c = 'I'; break;
    case 19: c = 'J'; break;
    case 20: c = 'K'; break;
    case 21: c = 'L'; break;
    case 22: c = 'M'; break;
    case 23: c = 'N'; break;
    case 24: c = 'O'; break;
    case 25: c = 'P'; break;
    case 26: c = 'Q'; break;
    case 27: c = 'R'; break;
    case 28: c = 'S'; break;
    case 29: c = 'T'; break;
    case 30: c = 'U'; break;
    case 31: c = 'V'; break;
    case 32: c = 'W'; break;
    case 33: c = 'X'; break;
    case 34: c = 'Y'; break;
    case 35: c = 'Z'; break;
    default: c = '0'; break;
    }
    return c;
}
#pragma c166cc swtab off
#endif

void opst_x_e13c_reset_max(void) /* 430069: 0x16B9C */
{
    x_E13C = x_E13E = S16_MAX;
}

void adc_e534_e536_latch_init(void) /* 430069: 0x190E8 */
{
    tps_ch1_adc = x_E536 & 0x3FF;
    tps_ch2_adc = x_E534 & 0x3FF;
}

/* Compare the 6-byte calibration identity against the program-area copy and set b_FD1A_12 / ecu_diag_mode_flags. */
void rom_cal_ident_check(void) /* 430069: 0x1DACE */
{
    if (c_70008 == c_6FFBA && c_70009 == c_6FFBB && c_7000A == c_6FFBC &&
        c_7000B == c_6FFBD && c_7000C == c_6FFBE && c_7000D == c_6FFBF)
    {
        b_FD1A_12 = 1;
        sys_ee_fault_flags &= ~0x0020;
    } else if (c_6FFB0 != 0xA8) {
        b_FD1A_12 = 1;
        sys_ee_fault_flags |= 0x0020;
    } else {
        b_FD1A_12 = 0;
        ecu_diag_mode_flags |= 1;
        sys_ee_fault_flags |= 0x0020;
    }
}

void cal_blk_chk_slot(void) /* 430069: 0x1DCC8 */
{
    sens_cyl_byte_copy_dispatch(0x3000 + (uint16)cyl_idx_cur * 0x56, 0x002B);
    fv_41CE8 = cyl_idx_cur;
}

void cal_blk_chk_bank0(void) /* 430069: 0x1DCF2 */ { sens_cyl_byte_copy_dispatch(0x3204, 0x0102); fv_41CEA = 0x10; }

void cal_blk_chk_bank1(void) /* 430069: 0x1DD0C */ { sens_cyl_byte_copy_dispatch(0x3408, 0x0102); fv_41CEA = 0x20; }

void cal_blk_chk_next_slot(void) /* 430069: 0x1DD26 */
{
    sens_cyl_byte_copy_dispatch(0x3000 + (uint16)v_400F9 * 0x56, 0x002B);
    v_400F9 = c_6E5D2[v_400F9];
    fv_41CEA = v_400F9;
}

/* first-order filters: y += (x - y) * k / 256 */
void filter_first_order(void) /* 430069: 0x1E1B8 */
{
    BANK_B(0).m_40D23 = (uint8)(((uint16)(uint8)(BANK_B(0).m_40C90.b.hi - BANK_B(0).m_40C92.b.hi) * 230) >> 8) + BANK_B(0).m_40C92.b.hi;
    BANK_B(1).m_40D23 = (uint8)(((uint16)(uint8)(BANK_B(1).m_40C90.b.hi - BANK_B(1).m_40C92.b.hi) * 230) >> 8) + BANK_B(1).m_40C92.b.hi;
    BANK_B(0).m_40D24 = (uint8)(((uint16)(uint8)(BANK_B(0).m_40C90.b.hi - BANK_B(0).m_40C92.b.hi) * 25) >> 8) + BANK_B(0).m_40C92.b.hi;
    BANK_B(1).m_40D24 = (uint8)(((uint16)(uint8)(BANK_B(1).m_40C90.b.hi - BANK_B(1).m_40C92.b.hi) * 25) >> 8) + BANK_B(1).m_40C92.b.hi;
}

/* Purge-system (CPS) flow 2D map lookup over engine speed n_32 and load maf_hi8. */
uint16 cps_flow_map_lookup(void) /* 430069: 0x20944 */
{
    tab_axis_x_u8(VSEL(0x0268, 0x0245), 0x001D, n_32);
    tab_axis_y_u8(VSEL(0x0273, 0x0250), 0x001D, maf_hi8);
    return tab_map_u16(VSEL(0x15AC, 0x12E6), 0x001E);
}

/* Enforce a minimum floor of 2 on the 23 diagnostic byte timers i_FBFE..i_FC18. */
void diag_timers_floor_2(void) /* 430069: 0x226FE */
{
    MIN2(i_FC0A)
    MIN2(i_FC0B)
    MIN2(i_FC09)
    MIN2(i_FC08)
    MIN2(i_FC0C)
    MIN2(i_FBFE)
    MIN2(i_FBFF)
    MIN2(i_FC00)
    MIN2(i_FC01)
    MIN2(i_FC02)
    MIN2(i_FC03)
    MIN2(i_FC06)
    MIN2(i_FC07)
    MIN2(i_FC04)
    MIN2(i_FC05)
    MIN2(i_FC14)
    MIN2(i_FC11)
    MIN2(i_FC17)
    MIN2(i_FC13)
    MIN2(i_FC15)
    MIN2(i_FC18)
    MIN2(i_FC10)
    MIN2(i_FC16)
}

void sys_x_e424_init(void) /* 430069: 0x244C0 */ { x_E424 = 3; }

/* Build a 3-byte DS2 ACK reply containing v_40172..v_40174. */
void ds2_reply_v40172_3b(void) /* 430069: 0x24CDA */
{
    DS2_REPLY.len = DS2_LEN(3);
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = v_40172;
    DS2_REPLY.data[1] = v_40173;
    DS2_REPLY.data[2] = v_40174;
}

void fmon_misfire_delay_init(void) /* 430069: 0x2BE88 */ { v_401CF = 0x1E; }

/* fmon_misfire_cyl_check: per-cylinder diagnostic for cylinder cyl_idx_misfire on the x_E4C0 values.  Blocked (and the delay
   v_401CF restarted) while any of the suppressing conditions holds; once the delay has run out: in state
   cyl_idx_cur == 3, b_FD32_9 = every i_FBB1[k] is above c_70B40, and when no x_E4C0 entry carries 0x8000 the
   all-cylinder fault FLT_058 is reported.  Above the temperature c_70D01 the cylinder's value is classified
   (fmon_fault_type 1/2/4, v_401DD bit), its fault FLT_052 + cylinder reported, and FLT_059 reported with type 8
   when three or more of the six per-cylinder flags are set. */
extern uint8 v_401DD;
extern uint8 i_FBB1[];
extern volatile uint8 maf_hi8;
extern uint16 x_E4C0[];
extern bit b_FD32_9;
extern bit b_FDB8_10, b_FDB8_11;
extern const uint8 c_70B40, c_70D01, c_70C04, c_70A58, c_70AA3, c_70A47, c_70A8E;
extern const uint8 c_6D08E[];
extern uint16 v_410E0[];
extern void fmon_report(uint8 *a, const uint8 *b);
extern uint16 tab_dmap_bb_u16_idx(uint16 t, uint16 x, uint16 y);
#define FDEF_2BE92(n)   (c_6D08E + 22 * (n))

#pragma c166cc swtab 6C8B0
void fmon_misfire_cyl_check(void) /* 430069: 0x2BE92 */
{
    uint16 i;   /* the cylinder, then the count of set per-cylinder flags */

    i = cyl_idx_misfire;
    v_401DD &= ~(uint8)(1 << i);
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: 430069 only; 430037 tests fcut_req_ign_coil in its place */
    if (((fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tq_limit | fcut_req_overrun) & 0x3F) == 0 && (x_E47E & 0x1FFF) == 0 &&
#else
    if (((fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tq_limit | fcut_req_overrun) & 0x3F) == 0 && (x_E47E & 0x1FFF) == 0 &&
#endif
        !opst_stop && !opst_start && flag_igk_on && !flt_crank_cam_sync && !b_FD76_13) {
        if (v_401CF == 0) {
            if (cyl_idx_cur == 3) {
                if (i_FBB1[0] > c_70B40 && i_FBB1[1] > c_70B40 && i_FBB1[2] > c_70B40 && i_FBB1[3] > c_70B40 &&
                    i_FBB1[4] > c_70B40 && i_FBB1[5] > c_70B40)
                    b_FD32_9 = 1;
                else
                    b_FD32_9 = 0;
                if ((x_E4C0[0] & 0x8000) == 0 && (x_E4C0[1] & 0x8000) == 0 && (x_E4C0[2] & 0x8000) == 0 &&
                    (x_E4C0[3] & 0x8000) == 0 && (x_E4C0[4] & 0x8000) == 0 && (x_E4C0[5] & 0x8000) == 0) {
                    if ((uint8)b_FD32_9 == 1)
                        fmon_fault_type = 4;
                    FLT_REPORT4(FLT_058, FDEF_2BE92(FLT_058), c_70A58, c_70AA3, b_FDB8_10)
                }
            }
            if (tco >= c_70D01) {
                if (n_32 < c_70C04 && (x_E4C0[i] & 0x8000)) {
                    if (!b_FD32_9 && x_E4C0[i] < 0xFFFF)
                        fmon_fault_type = 1;
                    else
                        i = 6;
                } else if (x_E4C0[i] == 0) {
                    fmon_fault_type = 4;
                    v_401DD |= 1 << i;
                }
#if SW_VERSION == 430037   /* one threshold map (near 0x459C); 430069 picks one of two by b_FD32_3 */
                else if (x_E4C0[i] < tab_dmap_bb_u16_idx(VSEL(0x4738, 0x459C), n_32, maf_hi8)) {
                    fmon_fault_type = 2;
                    v_401DD |= 1 << i;
                }
#else
                else if (b_FD32_3) {
                    if (x_E4C0[i] < tab_dmap_bb_u16_idx(0x4738, n_32, maf_hi8)) {
                        fmon_fault_type = 2;
                        v_401DD |= 1 << i;
                    }
                } else if (x_E4C0[i] < tab_dmap_bb_u16_idx(0x472C, n_32, maf_hi8)) {
                    fmon_fault_type = 2;
                    v_401DD |= 1 << i;
                }
#endif
                switch (i) {
                case 0:
                    if (flag_igk_on) {
                        fmon_report_tstinit(FMON_REC(FLT_052), FDEF_2BE92(FLT_052), c_70A47, c_70A8E);
                        flt_misfire_cyl1 = fmon_fault_active;
                        if (!(FMON(FLT_052).st & FMON_ST_TESTED))
                            break;
                        goto clr0;
                    } else
                        fmon_fault_type = 0;
                    break;
                case 1: FLT_REPORT4(FLT_052 + 1, FDEF_2BE92(FLT_052 + 1), c_70A47, c_70A8E, flt_misfire_cyl2) break;
                case 2: FLT_REPORT4(FLT_052 + 2, FDEF_2BE92(FLT_052 + 2), c_70A47, c_70A8E, flt_misfire_cyl3) break;
                case 3: FLT_REPORT4(FLT_052 + 3, FDEF_2BE92(FLT_052 + 3), c_70A47, c_70A8E, flt_misfire_cyl4) break;
                case 4: FLT_REPORT4(FLT_052 + 4, FDEF_2BE92(FLT_052 + 4), c_70A47, c_70A8E, flt_misfire_cyl5) break;
                case 5: FLT_REPORT4(FLT_052 + 5, FDEF_2BE92(FLT_052 + 5), c_70A47, c_70A8E, flt_misfire_cyl6) break;
                clr0:   /* cylinder 0's clear is placed after the last case (as in 430069 0x2C1D6) */
                    FLT_CLR(v_410E0, FLT_052);
                }
                i = 0;
                if (flt_misfire_cyl1) i = 1;
                if (flt_misfire_cyl2) i++;
                if (flt_misfire_cyl3) i++;
                if (flt_misfire_cyl4) i++;
                if (flt_misfire_cyl5) i++;
                if (flt_misfire_cyl6) i++;
                if (i >= 3) {
                    fmon_fault_type = 8;
                    FLT_REPORT(FLT_059, FDEF_2BE92(FLT_059), b_FDB8_11)
                } else {
                    FLT_REPORT(FLT_059, FDEF_2BE92(FLT_059), b_FDB8_11)
                }
            }
        } else
            v_401CF--;
    } else
        v_401CF = 0x1E;
}
#pragma c166cc swtab off

void ign_trim_state_init(void) /* 430069: 0x2C27C */
{
    ign_tq_red_req_b = 0;
    ign_tq_red_req_a = 0;
    ign_ramp_hold_flag = 0;
    b_FD30_2 = 0;
    b_FD30_3 = 0;
    b_FD30_4 = 0;
    b_FD2C_3 = 0;
    b_FD2C_4 = 0;
    b_FD2C_5 = 0;
    b_FD32_10 = 0;
    b_FD2C_6 = 0;
    b_FD32_11 = 0;
    b_FD36_8 = 0;
    iga_trim_blend = OFS16_ZERO;
    v_40220 = 0x80;
    v_40926 = v_40840 = v_4083E = 0x8000;
    v_4021F = 0x80;
    v_4049C = 0x80;
    v_4049D = 0x80;
#if SW_VERSION == 430069
    x_E2C6 = v_40848 = x_E382 = 0x8000;
#else
    x_E382 = 0x8000;
#endif
}

/* Initialize Bank 0 and Bank 1 lambda-sensor current diagnostic state and timers. */
void lam_ls_diag_banks_init(void) /* 430069: 0x37A4E */
{
    BANK_B(0).m_40D0E = 0;
    BANK_B(1).m_40D0E = 0;
    SETUP(v_40C6A, BANK_B(0).m_40DB4, i_FBC2, i_FBC3, BANK_B(0).m_40DCE, BANK_B(0).m_40DB8, BANK_B(0).m_40DBC, v_40DC8, BANK_B(0).m_40DB6, BANK_B(0).m_40DB5, i_FBC6, i_FBC7,
          BANK_B(0).m_40DCC, BANK_B(0).m_40DBA, BANK_B(0).m_40DBE, v_40DCA, BANK_B(0).m_40DB7, 0, 0)
    if (eol_test_mode == 2) {
        SETUP(v_40DD8, BANK_B(1).m_40DB4, i_FBCA, i_FBCB, BANK_B(1).m_40DCE, BANK_B(1).m_40DB8, BANK_B(1).m_40DBC, v_40F36, BANK_B(1).m_40DB6, BANK_B(1).m_40DB5, i_FBCE, i_FBCF,
              BANK_B(1).m_40DCC, BANK_B(1).m_40DBA, BANK_B(1).m_40DBE, v_40F38, BANK_B(1).m_40DB7, 0, 0)
    }
}

/* fmon_noop_cb_3c454..fmon_reset_cb_b (037 f37_3E658..): empty callbacks and two that run the fault-monitor reset fmem_bank_b_flags_reload */
void fmon_noop_cb_3c454(void) /* 430069: 0x3C454 */ { }
void fmon_noop_cb_3c456(void) /* 430069: 0x3C456 */ { }
void fmon_noop_cb_3c458(void) /* 430069: 0x3C458 */ { }
void fmon_noop_cb_3c45a(void) /* 430069: 0x3C45A */ { }
void fmon_noop_cb_3c45c(void) /* 430069: 0x3C45C */ { }
void fmon_noop_cb_3c45e(void) /* 430069: 0x3C45E */ { }
void fmon_reset_cb_a(void) /* 430069: 0x3C460 */ { fmem_bank_b_flags_reload(); }
void fmon_reset_cb_b(void) /* 430069: 0x3C466 */ { fmem_bank_b_flags_reload(); }
void lam_bank_d4c_bit3_init(void) /* 430069: 0x3C46C */ { BANK_B(0).m_40D4C &= 0xF7; BANK_B(1).m_40D4C &= 0xF7; v_40FEA = 0; }

void lam_bank_d4c_bit4_init(void) /* 430069: 0x3C47E */ { BANK_B(0).m_40D4C &= 0xEF; BANK_B(1).m_40D4C &= 0xEF; v_40FEC = 0; }

void lam_bank_d52_reset(void) /* 430069: 0x3C538 */
{
    BANK_B(0).m_40D52 = 0;
    BANK_B(0).m_40D4C &= 0xDF;
    BANK_B(1).m_40D52 = 0;
    BANK_B(1).m_40D4C &= 0xDF;
    v_40FEE = 0xFFFF;
}

void flash_tab_noop_hook(void) /* 430069: 0x3D6B0 */ { }

/* Push event code VSEL(0x2E, 0x2F) onto the 32-entry task_q_med_buf task ring buffer when enabled. */
void task_ring_push_2e(void) /* 430069: 0x3EFEC */
{
    if (sa_diag_ee_ready && !cfg_sa_diag_dis && !(sa_diag_active && flag_sa_diag_done) && !opst_stop &&
        (eol_test_mode == 2 || x_E35C == &v_40DD8))
    {
        task_q_med_buf[task_q_med_wr] = VSEL(0x2E, 0x2F);
        task_q_med_wr = (task_q_med_wr + 1) & 0x1F;
        if (task_q_med_wr == task_q_med_rd) {
            flag_task_q_med_ovf = 1;
            task_q_med_rd = (task_q_med_rd + 1) & 0x1F;
        }
    }
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void fmon_flt157_flag_sync(void) /* 430069: 0x3F6A8 */ { flagrec_load(FMON_REC(FLT_157)); b_FDC4_13 = fmon_fault_active; }
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
extern const uint8 c_70A5F, c_70AAA, c_70CE1;
extern const uint16 c_7084A, c_708B0;
extern uint16 x_E29E;
extern uint8 v_40450;

/* fmon_flt012_cycle_diag: fault FLT_012, once per cycle (b_FD6A_12 latches it; nothing while opst_start or opst_stop).  Without
   b_FD1E_8 and b_FD1E_9, or with b_FD48_4, it is reported at once with error type 4.  Otherwise, with reporting on,
   b_FD12_3 and x_E29E at c_7084A, it samples v_41B72 = v_406F6 and v_41B70 = v_41B72 - v_40706 and arms b_FD6A_13
   when tco_start_ee_snap - v_40450 (saturated) reaches c_70CE1 and v_41B70 is at most c_708B0; once armed and the sampling
   condition goes away it reports with error type 8.  Not armed, x_E29E above c_7084A ends the cycle unreported. */
void fmon_flt012_cycle_diag(void) /* 430069: 0x3F99C */
{
    if (b_FD6A_12 || opst_start || opst_stop)
        return;
    if (!b_FD1E_8 || !b_FD1E_9 || b_FD48_4) {
        fmon_fault_type = 4;
        FLT_REPORT4(FLT_012, FDEF_2BE92(FLT_012), c_70A5F, c_70AAA, b_FDB2_12)
        if (b_FDB2_12)
            b_FD6A_12 = 1;
    } else if (flag_igk_on && b_FD12_3 && x_E29E == c_7084A) {
        v_41B72 = v_406F6;
        v_41B70 = v_41B72 - v_40706;
        if (sub_u8_sat(tco_start_ee_snap, v_40450) >= c_70CE1 && v_41B70 <= c_708B0)
            b_FD6A_13 = 1;
    } else if (b_FD6A_13) {
        fmon_fault_type = 8;
        FLT_REPORT4(FLT_012, FDEF_2BE92(FLT_012), c_70A5F, c_70AAA, b_FDB2_12)
        if (b_FDB2_12)
            b_FD6A_12 = 1;
    } else if (x_E29E > c_7084A)
        b_FD6A_12 = 1;
}
#endif

void flash_rom_call_4arg(uint16 a, uint16 b, uint16 c, uint16 d) /* 430069: 0x3FAD8 */
{
    i_u16_F8DE = a;
    i_F8E0 = b;
    i_F8E2 = c;
    i_F8E4 = d;
    i_F693 = 0x28;
    fc_0020C();
    if (!b_FD06_1)
        b_FD6E_14 = 1;
}

void flash_rom_call_2arg(uint16 a, uint16 b) /* 430069: 0x3FB14 */
{
    i_u16_F8DE = a;
    i_F8E0 = b;
    i_F693 = 0x28;
    fc_00208();
}

/* 32-bit arithmetic. */
/* 32-bit signed absolute value. */
sint32 abs_s32(sint32 x) /* 430069: 0x3FB5C */
{
    return x < 0 ? -x : x;
}

/* Return 1 if fault-envelope bounding box p[0..3] encloses box q[0..3]. */
bit flt_env_box_contains(uint8 *p, uint8 *q) /* 430069: 0x424B8 */
{
    return p[0] <= q[0] && p[1] <= q[1] && p[2] >= q[2] && p[3] >= q[3];
}

/* Near helpers n_424EC/n_4250C/n_425D2 keep the n_ prefix because c166cc binds near calls above 0x10000 via n_. */
void n_424EC(void)
{
    uint8 *p;
    uint8 i;
    p = v_u8_arr_4102E;
    for (i = 0; i < VSEL(36, 28); i++) {
        *p = 0;
        p++;
    }
    b_FD46_6 = 0;
    b_FD46_8 = 0;
    b_FD46_9 = 0;
}

void n_4250C(uint8 *d, uint8 *s)
{
    if (!(d[4] & 0x40)) {
        d[4] |= 0x40;
        if (s[2] - s[0] > 0x16) {
            d[0] = add_u8_sat(s[0], 11);
            d[2] = sub_u8_sat(s[2], 11);
        } else
            d[2] = d[0] = (uint16)(*s + s[2]) >> 1;
        if ((d[3] = mul_hi_shr7_u8(s[3], 0x66)) <= (d[1] = mul_hi_shr7_u8(s[1], 0x99)))
            d[3] = d[1] = (uint16)(s[1] + s[3]) >> 1;
        if (b_FD4A_0)
            d[4] |= 0x80;
        d[5] = 0x50;
    }
}

void n_425D2(uint8 *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void tco_diag_bounds_init_a(void) /* 430069: 0x426B0 */ { v_4044B = v_4044C = v_401A4; v_40441 = v_40442 = tco; }
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void tco_st_diag_reset(void) /* 430069: 0x426FE */
{
    v_40446 = v_40447 = tco_st;
    v_40449 = v_4044A = tco_st;
    v_40445 = 0;
    v_40448 = 0;
    b_FD4A_10 = 0;
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
/* tco_v40450_diag_reset: tco_st_diag_reset with v_40450 in place of tco_st, and flt_tco_model_ok cleared first */
extern uint8 v_40450;
extern bit b_FD4A_11;
void tco_v40450_diag_reset(void) /* 430069: 0x42722 */
{
    flt_tco_model_ok = 0;
    v_40446 = v_40447 = v_40450;
    v_40449 = v_4044A = v_40450;
    v_40445 = 0;
    v_40448 = 0;
    b_FD4A_10 = 0;
}
#endif

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void tco_diag_bounds_init_b(void) /* 430069: 0x42750 */ { v_4044C = v_4044B = v_401A4; v_40441 = v_40442 = tco; }
#endif

void fuel_ti_banks_init(void) /* 430069: 0x43FFA */
{
    v_41196 = 0x0800;
    BANK_B(0).m_40DA8 = 0;
    ti_bank_1 = 0;
    BANK_B(1).m_40DA8 = 0;
    v_40F18 = 0;
    v_4119A = 0;
    tipr_ti_filt = 0x1000;
    v_411A0 = 0;
    v_4119C = 0;
    i_FB97 = 0x3C;
    v_41174 = 0;
    v_4046B = 0xFF;
    v_4046C = 0xFF;
}

void fuel_wallfilm_start_init(void) /* 430069: 0x45434 */
{
    v_4047A = tco;
    v_4119E = 0;
    v_4046E = tab_dmap_bb_u8(VSEL(0x4F2C, 0x4B88), tia, tco);
    if (b_FD4E_5)
        v_40470 = tab_dcurve_b_u8(VSEL(0x4F24, 0x4B80), tco);
    b_FD4E_1 = 1;
    b_FD4E_2 = 1;
    b_FD4E_3 = 1;
}

void fuel_wf_flag_fd4c13_set(void) /* 430069: 0x45470 */ { b_FD4C_13 = 1; }

/* stack-passed parameters and several calls among the arguments */
/* Saturating weighted blend: a*c + b*(d - c). */
sint32 lerp_weighted_s32_sat(sint32 a, sint32 b, uint16 c, uint16 d) /* 430069: 0x45C3A */
{
    return add_s32_sat(mul_s32_u16_sat(a, c), mul_s32_u16_sat(b, d - c));
}

/* Reset DMTL (c_conf_dmtl == 1) or legacy EVAP diagnostic status flags on state transitions. */
void dmtl_evap_flags_reset(void) /* 430069: 0x48CBE */
{
    if (c_conf_dmtl == 1) {
        b_FD58_4 = 0;
        b_FD58_3 = 0;
        b_FD58_13 = 0;
        b_FD64_13 = 0;
        b_FD62_14 = 0;
        if (b_FD5A_7)
            v_404AA = 0;
    } else {
        b_FD58_1 = 0;
        dmtl_afterrun_req = 0;
        b_FD64_4 = 1;
        b_FD58_8 = 0;
        b_FD56_11 = 1;
        b_FD58_0 = 1;
        b_FD56_10 = 1;
    }
}

void opst_flag_fd5c1_set(void) /* 430069: 0x494AA */ { b_FD5C_1 = 1; }

uint8 rom_ident_fail_flag_get(void) /* 430069: 0x49A9A */ { return ecu_diag_mode_flags & 1; }

void diag_timers_floor_if_ok(void) /* 430069: 0x49AA2 */ { if (!(uint8)(ecu_diag_mode_flags & 1)) diag_timers_floor_2(); }

/* 0x4A3A8: index of the first odd byte in p[0..n-1], or n */
uint16 first_odd_index(uint8 *p, uint16 n) /* 430069: 0x4A3A8 */
{
    uint16 i;
    for (i = 0; i < n && !(p[i] & 1); i++)
        ;
    return i;
}

/* Index of the first even byte in p[0..n-1], or n if all are odd. */
uint16 first_even_index(uint8 *p, uint16 n) /* 430069: 0x4A3DA */
{
    uint16 i;
    for (i = 0; i < n && (p[i] & 1); i++)
        ;
    return i;
}

void can_amt_state_init(void) /* 430069: 0x5427A */
{
    v_40101 = c_tam_sub;
    can_rx_slot1_valid = 1;
    b_FD1E_8 = 0;
    b_FD1E_5 = 0;
    b_FD24_0 = 0;
    v_406F4 = 0;
    v_40111 = c_t_err_wheel;
    v_4011C = c_tq_conv_can;
#if SW_VERSION == 430069   /* 430037 initialises only the part above */
    can_rx_egs_status = 0;
    can_rx_asc_mode = 0;
    x_E1AE = 0;
    x_E1B0 = 0;
    x_E1B2 = 0;
    i_FB63 = 0;
    x_E1B6 = 0;
    b_FD20_1 = 0;
    x_E1BA = c_t_iga_amt;
    x_E1B8 = c_t_max_ctr_amt_diag;
    i_FB56 = 0;
    b_FD20_11 = 0;
    i_FB5B = 0;
    i_FB60 = 0xFF;
    i_FB64 = 0;
    i_FB65 = 0;
    i_FB66 = 0;
    x_E1AC = 0;
#endif
}

/* Expand [min_n32, min_maf, max_n32, max_maf] bounding box p[0..3] with current (n_32, maf_hi8). */
void flt_env_box_update(uint8 *p) /* 430069: 0x58B50 */
{
    if (p[2] != 0) {
        if (p[2] < n_32)
            p[2] = n_32;
        else if (p[0] > n_32)
            p[0] = n_32;
        if (p[3] < maf_hi8)
            p[3] = maf_hi8;
        else if (p[1] > maf_hi8)
            p[1] = maf_hi8;
    } else {
        p[2] = n_32;
        p[0] = p[2];
        p[3] = maf_hi8;
        p[1] = p[3];
    }
}

/* Sample the 4 lambda-sensor ADC channels into BANK_B(0/1) clamped to 0xFF. */
void lam_adc_channels_sample(void) /* 430069: 0x5937A */
{
    uint16 t;
    if (flag_eol_mode_active) {
        t = BANK_B(0).m_40D16;
        if (!b_FD78_0)
            t = ADC_VALUE(x_E522);
        if (t > U8_MAX)
            BANK_B(0).m_40D16 = 0xFF;
        else
            BANK_B(0).m_40D16 = t;
        t = BANK_B(0).m_40D27;
        if (!b_FD78_1)
            t = ADC_VALUE(x_E52E);
        if (t > U8_MAX)
            BANK_B(0).m_40D27 = 0xFF;
        else
            BANK_B(0).m_40D27 = t;
        t = BANK_B(1).m_40D16;
        if (!b_FD78_2)
            t = ADC_VALUE(x_E524);
        if (t > U8_MAX)
            BANK_B(1).m_40D16 = 0xFF;
        else
            BANK_B(1).m_40D16 = t;
        t = BANK_B(1).m_40D27;
        if (!b_FD78_3)
            t = ADC_VALUE(x_E52C);
        if (t > U8_MAX)
            BANK_B(1).m_40D27 = 0xFF;
        else
            BANK_B(1).m_40D27 = t;
    }
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void lam_bank_accum_zero(void) /* 430069: 0x59408 */ { v_40CBA = 0; v_40CBC = 0; v_40CC0 = 0; v_40E28 = 0; v_40E2A = 0; v_40E2E = 0; }
#endif

uint16 lam_bank_ctrl_bit14_clr(void) /* 430069: 0x5A95C */
{
    i_vol_u16_FDAE &= 0x8FF8;
    scratch_bit4 = 1;
    if (lam_bank_sel)
        BANK_B(0).m_40C6E &= 0xBFFF;
    else
        BANK_B(1).m_40C6E &= 0xBFFF;
    lam_cat_mon_active = 0;
    return 0;
}

void fsd_stop_max(void) /* 430069: 0x5ADA2; name inferred */
{
    if (!b_FDA8_6) {
        tab_axis_x_u8_idx(ldp_tco_st, tco_st);
        v_40C65 = add_u8_sat(v_40C65, tab_curve_u8_idx(id_stop_inc_fsd__tco_st));
        b_FDA8_6 = 1;
    }
    b_FDA8_5 = v_40C65 > c_stop_max_fsd;
    b_FD40_0 = 1;
}

/* Step p[4] down (b!=0) or up (b==0) by a, clamped to [p[7], p[8]]. */
void lam_ramp_step_clamped(uint16 a, uint8 b, uint16 *p) /* 430069: 0x5C32C */
{
    if (b) {
        p[4] = sub_u16_sat(p[4], a);
        if (p[4] < p[7])
            p[4] = p[7];
    } else {
        p[4] = add_u16_sat(p[4], a);
        if (p[4] > p[8])
            p[4] = p[8];
    }
}

/* lam_lch_avg_check / lam_lch_delta_check (037 f37_42F3E / f37_42EF0): per-bank lambda channel record checks, called back to back from
   lam_ctrl_main_step with the same record.  lam_lch_avg_check averages w8/wA into w20 and, unless b_FD94_3 && b_FD94_9, compares
   f_51BD0(hi(w20), hi(w1E)) against c_70BBA: below sets b_FDB0_10, otherwise clears it and re-latches w1E/w22/w24
   (and copies bC5 to bB3 when the record is the active one, v_4071A).  lam_lch_delta_check does the same check on the
   x_E33B / x_E0E4 deltas against c_70BC6 / c_7079E with b_FDB0_11. */
struct lch {
    uint16 w0, w2, w4, w6, w8, wA;
    uint8 padC[0x1E - 0xC];
    union w16b w1E, w20;
    uint16 w22;
    union w16b w24;
    uint8 pad26[VSEL(0xB3, 0xAE) - 0x26];
    uint8 bB3;
    uint8 padB4[VSEL(0xC5, 0xBF) - VSEL(0xB4, 0xAF)];
    uint8 bC5;
};
extern struct lch *v_4071A;
extern uint16 x_E0E4, x_E33A;
extern uint8 x_E33B;
extern const uint8 c_70BC6, c_70BBA;
extern const uint16 c_7079E;
extern uint16 f_51BD0(uint16 a, uint16 b);
extern bit b_FDB0_10, b_FDB0_11;

void lam_lch_delta_check(struct lch *p) /* 430069: 0x5C38A */
{
    if (f_51BD0(x_E33B, p->w24.b.hi) < c_70BC6 && f_51BD0(x_E0E4, p->w22) < c_7079E) {
        b_FDB0_11 = 1;
    } else {
        b_FDB0_11 = 0;
        p->w22 = x_E0E4;
        p->w24.w = x_E33A;
        p->w1E.w = p->w20.w;
    }
}

void lam_lch_avg_check(struct lch *p) /* 430069: 0x5C3D8 */
{
    p->w20.w = (p->w8 >> 1) + (p->wA >> 1);
    p->wA = p->w8;
    if (!b_FD94_3 || !b_FD94_9) {
        if (f_51BD0(p->w20.b.hi, p->w1E.b.hi) < c_70BBA) {
            b_FDB0_10 = 1;
        } else {
            b_FDB0_10 = 0;
            p->w1E.w = p->w20.w;
            p->w22 = x_E0E4;
            p->w24.w = x_E33A;
            if (v_4071A == p)
                v_4071A->bB3 = v_4071A->bC5;
        }
    }
}

void cat_ch3_idle_timer_reset(void) /* 430069: 0x5D9FA */ { b_FD52_11 = 0; b_FD52_12 = 0; x_E3D8 = c_t_min_is_ch_3; x_E3DA = 0; }

void cat_ch3_pl_timer_reset(void) /* 430069: 0x5DA0C */
{
    b_FD52_11 = 0;
    b_FD52_12 = 0;
    if (!b_FD54_3)
        x_E3DA = c_t_min_ch_3_act_pl;
    x_E3D8 = 0;
    b_FD54_1 = b_FD98_4 && flag_iga_overrun_act;
}

/* Return 1 if inverted/offset 16-bit RAM mirror pair (*a vs *b + 0x6393) mismatches. */
bit ram_mirror_u16_mismatch(uint16 *a, uint16 *b) /* 430069: 0x5FDF6 */
{
    if (*a == (uint16)(*b + 0x6393))
        return 0;
    return 1;
}

/* Return 1 if inverted/offset 8-bit RAM mirror pair (*a vs *b + 0x93) mismatches. */
bit ram_mirror_u8_mismatch(uint8 *a, uint8 *b) /* 430069: 0x5FE18 */
{
    if (*a == (uint8)(*b + 0x93))
        return 0;
    return 1;
}

/* Configure ASC0 UART baud rate, control register, and TX/RX/ERR interrupt priorities. */
void asc0_uart_hw_init(void) /* 430069: 0x5FE2C */
{
    S0BG_FEB4 = 0x004D;
    S0CON_FFB0 = 0x80F7;
    _bfld(S0TIC_vol_u16_FF6C, MASK_LO8, 0x0039);
    _bfld(S0EIC_vol_u16_FF70, MASK_LO8, 0x0057);
    _bfld(S0RIC_vol_u16_FF6E, MASK_LO8, 0x004E);
}

/* Clear x_E654[0..14] and populate the 5 communication descriptor slots in v_428C0[] / v_428BE. */
void comm_desc_table_init(void) /* 430069: 0x624BE */
{
    uint16 i;
    uint16 k;
    const uint16 *p;
    uint16 m;
    for (i = 0; i < 15; i++)
        x_E654[i] = 0;
    p = c_6E520;
    m = 0;
    for (i = 0; i < 5; i++) {
        k = (((uint8 *)p[2] - x_EE10) & 0x00F0) >> 4;
        v_428C0[k] = (uint16)p;
        p += 5;
        m |= 1 << k;
    }
    v_428BE = m;
    v_428BC = 0;
}

/* byte_copy: byte copy (d, s, n) */
void byte_copy(uint8 *d, const uint8 *s, uint16 n) /* 430069: 0x62526 */
{
    while (n--)
        *d++ = *s++;
}

/* xor_checksum_store (XOR checksum over i_F74D[0..i_F74E-2], stored after the data) */
void xor_checksum_store(void) /* 430069: 0x1FCE8 */
{
    uint8 i, x;
    x = 0;
    for (i = 0; i < DS2_REPLY.len - 1; )
        x ^= i_F74D[i++];
    i_F74D[i] = x;
}

extern volatile uint16 s_FE1A;     /* ADDRSEL2 */

/* ccp_bus_window_set (purpose inferred): set up the external bus window for the limit x: 0x00070000 sets ADDRSEL2 to 0x0406 and ccp_mta_addr to 0,
 * 0x000F0000 sets 0x0405 and 0xFFFE0000 (as ccp_bus_window_get reads them back); returns 1, or 0 for any other x. */
uint16 ccp_bus_window_set(uint32 x) /* 430069: 0x3F566 */
{
    uint16 ok = 1;
    switch (x) {
    case 0x00070000L:
        _atomic(2);
        s_FE1A = 0x0406;
        _nop();
        ccp_mta_addr = 0;
        break;
    case 0x000F0000L:
        _atomic(2);
        s_FE1A = 0x0405;
        _nop();
        ccp_mta_addr = 0xFFFE0000L;
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}

/* ccp_bus_window_default: open the default external bus window (ADDRSEL2 = 0x0406) and clear the
 * 32-bit latch ccp_mta_addr. The unconditional form of the ccp_bus_window_set case 0x00070000 body. */
void ccp_bus_window_default(void) /* 430069: 0x3F5B4 */
{
    _atomic(2);
    s_FE1A = 0x0406;
    _nop();
    ccp_mta_addr = 0;
}

/* ccp_bus_window_get: x, or 0x00070000 when the 32-bit word ccp_mta_addr is 0 and 0x000F0000 when it is 0xFFFE0000
 * (ccp_mta_addr is written by the ADDRSEL2 set-up at ccp_bus_window_set/ccp_bus_window_default). A switch on the 32-bit value (LSWITCH). */
uint32 ccp_bus_window_get(uint32 x) /* 430069: 0x3F5C6 */
{
    switch (ccp_mta_addr) {
    case 0x00000000L:
        x = 0x00070000L;
        break;
    case 0xFFFE0000L:
        x = 0x000F0000L;
        break;
    }
    return x;
}

/* fmon_flt097_diff_diag (037 f37_248F8): fault 97 (037: 91), checked once igk_adc_raw is above c_70D6E for c_70CBD calls (counter
 * v_4016E): error when |igk_adc_raw - vb_adc_raw| exceeds c_70D6B, counting debounce c_70A5B/c_70AA6, result b_FDBE_1 */
extern uint8 v_4016E;
extern const uint8 c_70D6E, c_70CBD, c_70D6B, c_70A5B, c_70AA6;
extern bit b_FDBE_1;
void fmon_flt097_diff_diag(void) /* 430069: 0x243C6 */
{
    if (flag_igk_on && igk_adc_raw > c_70D6E) {
        if (v_4016E >= c_70CBD) {
            if (absdiff_s16(igk_adc_raw, vb_adc_raw) > c_70D6B)
                fmon_fault_type = 1;
            FLT_REPORT4(FLT_097, FDEF_2BE92(FLT_097), c_70A5B, c_70AA6, b_FDBE_1)
        } else
            v_4016E++;
    } else
        v_4016E = 0;
}

#if SW_VERSION == 430069
/* fmon_flt160_diag / fmon_flt161_diag: the 430069-only monitors of faults 160 and 161, enabled by c_70B1C == 1 while fault reporting is
   on (flag_igk_on) and opst_stop / opst_start are clear; 161 also needs c_70E02 and b_FD5E_7.  b_FD24_3 / dmtl_fault_latched give
   error type 8; without dmtl_fault_latched, fault 161 is cleared in the second fault-word array first */
extern bit b_FD24_3;
extern const uint8 c_70B1C, c_70E02, c_70A46, c_70A8D;
extern uint16 v_4110C[];
#define FDEF_56178(n)   (c_6D08E + 22 * (n))
void fmon_flt160_diag(void) /* 430069: 0x56178 */
{
    if (c_70B1C == 1 && flag_igk_on && !opst_stop && !opst_start) {
        if (b_FD24_3)
            fmon_fault_type = 8;
        FLT_REPORT4(FLT_160, FDEF_56178(FLT_160), c_70A46, c_70A8D, b_FDC6_0)
    }
}

void fmon_flt161_diag(void) /* 430069: 0x561CC */
{
    if (c_70B1C == 1 && c_70E02 && flag_igk_on && !opst_stop && !opst_start && b_FD5E_7) {
        if (dmtl_fault_latched)
            fmon_fault_type = 8;
        else
            FLT_CLR(v_4110C, FLT_161);
        FLT_REPORT(FLT_161, FDEF_56178(FLT_161), b_FDC6_1)
    }
}

#endif

/* can_rx_amt_timeout_reset (037 f37_1E56E, called at the same sites of can_rx_service_poll / f37_1D336): clear can_rx_gear_sel/v_400FB/can_rx_amt_state/v_40110
   and set b_FD1E_7 unless cfg_trans_auto with c_70E0E == 0, then clear flag_at_in_gear, v_400FC = 3, v_4011C = c_70D67.  430069
   skips the first part while cfg_trans_smg is set; 430037 has no such guard and stores in another order */
extern bit b_FD1E_7;
extern uint8 v_400FB, v_400FC, v_40110;
extern const uint8 c_70E0E, c_70D67;
void can_rx_amt_timeout_reset(void) /* 430069: 0x5622C */
{
#if SW_VERSION == 430069
    if (!cfg_trans_smg) {
        can_rx_gear_sel = 0;
        v_400FB = 0;
        can_rx_amt_state = 0;
        v_40110 = 0;
        if (cfg_trans_auto && !c_70E0E)
            b_FD1E_7 = 0;
        else
            b_FD1E_7 = 1;
    }
    flag_at_in_gear = 0;
    v_400FC = 3;
#else
    can_rx_gear_sel = 0;
    v_400FB = 0;
    flag_at_in_gear = 0;
    can_rx_amt_state = 0;
    v_40110 = 0;
    v_400FC = 3;
    if (cfg_trans_auto && !c_70E0E)
        b_FD1E_7 = 0;
    else
        b_FD1E_7 = 1;
#endif
    v_4011C = c_70D67;
}

#if SW_VERSION == 430069   /* 430069 only: can_rx_service_poll's 430037 twin f37_1D336 has none of its calls */
/* can_rx_amt_state_reset: reset the E1AE..E1BA counters as the init routine above does, then, unless cfg_trans_auto, the can_rx_amt_timeout_reset
   clears with b_FD1E_7 = !(cfg_trans_smg && c_70C51 == 0) */
extern bit b_FD20_4;
extern const uint8 c_70C51;
void can_rx_amt_state_reset(void) /* 430069: 0x56276 */
{
    can_rx_egs_status = 0;
    can_rx_asc_mode = 0;
    x_E1AE = 0;
    x_E1B0 = 0;
    x_E1B2 = 0;
    i_FB63 = 0;
    x_E1B6 = 0;
    x_E1BA = c_t_iga_amt;
    x_E1B8 = c_t_max_ctr_amt_diag;
    b_FD20_11 = 0;
    b_FD20_4 = 0;
    i_FB5B = 0;
    if (!cfg_trans_auto) {
        can_rx_gear_sel = 0;
        v_400FB = 0;
        can_rx_amt_state = 0;
        v_40110 = 0;
        if (cfg_trans_smg && !c_70C51)
            b_FD1E_7 = 0;
        else
            b_FD1E_7 = 1;
    }
}
#endif

#if SW_VERSION == 430069   /* 430069 only: sched_task_100ms_engine's 430037 twin has no such call */
/* lam_v401ba_map_update: unless opst_stop, v_401BA = f_51A16 of the two lookups (map c_6C6E4 over v_4007F / x_E31E, curve c_6C6DC
   over v_404C8) */
extern const uint8 c_6C6E4[], c_6C6DC[];
extern uint8 v_4007F, v_401BA;
extern uint16 x_E31E, v_404C8;
extern uint8 tab_dmap_bw_u8(const uint8 *t, uint16 x, uint16 y), f_51A16(uint16 a, uint16 b);
void lam_v401ba_map_update(void) /* 430069: 0x59348 */
{
    if (!opst_stop)
        v_401BA = f_51A16(tab_dcurve_w_u8(c_6C6DC, v_404C8), tab_dmap_bw_u8(c_6C6E4, v_4007F, x_E31E));
}
#endif

/* dec_u8_sat - decrement a byte counter through a pointer, stopping at zero.
 * Both programs build from this file. */
void dec_u8_sat(uint8 *p) /* 430069: 0x11FB8; name inferred */
{
    uint8 t = *p;
    if (t != 0) { t--; *p = t; }
}

extern uint16 f_51962(uint16 a, uint16 b), f_51184(uint16 a, uint16 b), f_51BFE(uint16 a, uint16 b);
uint16 scale_u16_knee_0842(uint16 a, uint8 b) /* 430069: 0x19002; name inferred */
{
    uint16 r;
    if (a <= 0x0842) {
        r = f_51962(a, (uint16)b << 1);
    } else {
        r = f_51184(0x0842, f_51962(f_51BFE(a, 0x0842), (uint16)b << 1));
    }
    return r;
}

/* scale_u32_knee_0842 (037 f37_1886A): scale_u16_knee_0842 for a 32-bit a: a * b >> 7 (saturating multiply) up to 0x842; above it the excess
   is scaled and 0x842 added back, the result capped at 0xFFFF */
uint16 scale_u32_knee_0842(uint32 a, uint8 b) /* 430069: 0x1904A; name inferred */
{
    uint16 r;
    uint32 t;
    if (a <= 0x0842) {
        r = (uint16)(mul_u32_u16_sat(a, b) >> 7);
    } else {
        t = mul_u32_u16_sat(a - 0x0842, b);
        t >>= 7;
        t += 0x0842;
        if (t > 0xFFFF)
            r = 0xFFFF;
        else
            r = t;
    }
    return r;
}

uint16 clamp_u16_bounds(uint16 x, uint16 lo, uint16 hi) /* 430069: 0x515F0; name inferred */
{
	if (x >= hi)
		goto rethi;
	if (x < lo)
		goto retlo;
	return x;
rethi:
	return hi;
retlo:
	return lo;
}
