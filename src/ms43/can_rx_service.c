/* can_rx_service.c - CAN service can_rx_service_poll (430037 f37_1D336): start-up latches of the message-object states,
 * receive handling of messages 0, 5, 3/4 and 6 with their timeout faults, then the transmit frames x_EFE6.. / x_EFC6..
 * Its own translation unit because it declares draft-local views that other modules declare differently:
 * i_FDAE, x_EFD6 and x_EFD7 volatile, x_E1A6 as a word (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "globals.h"
#include "fltrep.h"
#include "calapi.h"
#include "protos.h"
extern uint32 vl_40700;
extern sint32 x_E378;
/* volatile (file-local): stock reloads the low byte after storing i_FDAE (069 "mov [0xFDAE], r4; movb rl4, [0xFDAE];
   movb [0xEFDA], rl4"), and the store keeps rl4 busy for the following loads of the message data (069 0xFDAE <- x_E1A8).
   Without volatile: the reload is dropped and rl5/rl4 are swapped (both versions differ from stock). */
extern volatile uint16 i_FDAE;
/* Message data bytes 0xE1A6..0xE1AA: 430069 0xE1A6 is also the boot loader's ldr_crc_tab (RAM reused after start-up),
   which stays at 0xE1A6 in 430037, so no address map (as in can.c): 430037 names its own addresses. */
#if SW_GEN >= 430055
#define RX_E1A9 x_E1A9
#define RX_E1A6 x_E1A6
#else
extern uint8 x37_E19F;
#define RX_E1A9 x37_E19F
#define RX_E1A6 x37_E19C
#endif

extern void can_rx_amt_timeout_reset(void);
extern void can_rx_amt_state_reset(void);
extern void can_reset_wheel_and_asr_msr_plausibility(void);
extern void can_clear_esp_control_plausibility(void);
extern void can_clear_steering_angle(void);
extern void tq_limit_init_step(void);
extern void f37_10210(void);
extern void fmon_report_tstinit(uint8 *o, const uint8 *t, uint8 c, uint8 d);
extern const uint8 c_6D08E[];
#define FDEF_543F4(n)   (c_6D08E + 22 * (n))
extern uint8 sub_u8_sat(uint16 v, uint16 n);
extern uint32 tick_delta_u16(void);

extern uint8 i_FB61, i_FB62;
extern uint8 v_40105, v_40106, v_40109, v_4010B, v_4010C, v_4010D, v_40112, v_40113;
extern uint16 v_40700, v_4070E;
extern uint16 t_state_clu_amt_diag; /* 430069: 0xE1B4 */
extern uint16 x_E1BC;
#if SW_GEN >= 430055
extern uint8 x_E1A7, x_E1AA;
#define RX_E1A7 x_E1A7
#define RX_E1AA x_E1AA
#else
extern uint8 x37_E19D, x37_E1A0;
#define RX_E1A7 x37_E19D
#define RX_E1AA x37_E1A0
#endif
extern volatile uint16 x_EF12, x_EF16, x_EF20, x_EF30, x_EF40, x_EF42, x_EF46, x_EF50, x_EF52, x_EF56,
    x_EF60, x_EF62, x_EF66, x_EF70, x_EF72, x_EF76;
extern uint16 x_EFC0, x_EFCC, x_EFDE, x_EFD0, x_EFE0;
extern uint8 x_EFC6, x_EFC7, x_EFCA, x_EFCB, x_EFCE, x_EFCF, x_EFD7, x_EFD8, x_EFD9, x_EFDA, x_EFDB,
    x_EFDC, x_EFDD, x_EFE6, x_EFE7, x_EFE8, x_EFE9, x_EFEA, x_EFEB, x_EFEC, x_EFED, x_EFEE, x_EFEF;

extern const uint16 c_t_max_state_amt_1_diag; /* 430069: 0x708D8 */
extern const uint16 c_t_max_state_amt_2_diag; /* 430069: 0x708DA */
extern const uint16 c_t_max_state_amt_3_diag; /* 430069: 0x708DC */
extern const uint16 c_t_max_state_clu_amt_diag; /* 430069: 0x708DE */
extern const uint16 c_t_max_tqi_amt_diag; /* 430069: 0x708E0 */
extern const uint16 c_t_max_tqr_etcu_diag; /* 430069: 0x708E2 */
extern const uint16 c_tqi_amt_cond_diag; /* 430069: 0x709B8 */
extern const uint16 c_tqi_amt_diag; /* 430069: 0x709BA */
extern const uint16 c_vs_fil_amt; /* 430069: 0x70A1C */
extern const uint8 c_abc_inc_can_boff; /* 430069: 0x70A3D */
extern const uint8 c_abc_inc_tout_amt_1; /* 430069: 0x70A68 */
extern const uint8 c_abc_inc_tout_asr_1; /* 430069: 0x70A69 */
extern const uint8 c_abc_inc_tout_asr_3; /* 430069: 0x70A6A */
extern const uint8 c_abc_inc_tout_etcu_1; /* 430069: 0x70A6B */
extern const uint8 c_abc_inc_tout_pste_1; /* 430069: 0x70A6F */
extern const uint8 c_abc_inc_tqi_amt_1; /* 430069: 0x70A73 */
extern const uint8 c_abc_max_can_boff; /* 430069: 0x70A82 */
extern const uint8 c_abc_max_tout_amt_1; /* 430069: 0x70AB3 */
extern const uint8 c_abc_max_tout_asr_1; /* 430069: 0x70AB4 */
extern const uint8 c_abc_max_tout_asr_3; /* 430069: 0x70AB5 */
extern const uint8 c_abc_max_tout_etcu_1; /* 430069: 0x70AB6 */
extern const uint8 c_abc_max_tout_pste_1; /* 430069: 0x70ABA */
extern const uint8 c_abc_max_tqi_amt_1; /* 430069: 0x70ABE */
extern const uint8 c_amt_1_cycnr_max; /* 430069: 0x70AF8 */
extern const uint8 c_asr_1_cycnr_max; /* 430069: 0x70AF9 */
extern const uint8 c_asr_3_cycnr_max; /* 430069: 0x70AFA */
extern const uint8 c_cha_cdn_bat_ini; /* 430069: 0x70B10 */
extern const uint8 c_etcu_1_cycnr_max; /* 430069: 0x70B4E */
extern const uint8 c_n_max_amt_add; /* 430069: 0x70BF0 */
extern const uint8 c_n_max_amt_gp; /* 430069: 0x70BF1 */
extern const uint8 c_pste_1_cycnr_max; /* 430069: 0x70C3D */
extern const uint8 c_state_clu_amt_close; /* 430069: 0x70C4F */
extern const uint8 c_state_clu_amt_crp; /* 430069: 0x70C50 */
extern const uint8 c_state_clu_amt_open; /* 430069: 0x70C52 */
extern const uint8 c_state_clu_amt_st; /* 430069: 0x70C53 */
extern const uint8 c_t_err_wheel; /* 430069: 0x70C95 */
extern const uint8 c_t_min_can_diag; /* 430069: 0x70CA9 */
extern const uint8 c_tco_swi_wup; /* 430069: 0x70D22 */
extern const uint8 c_tco_tmot_sta; /* 430069: 0x70D28 */
extern const uint8 c_tmot_sum_hys; /* 430069: 0x70D52 */
extern const uint8 c_tps_can_diag; /* 430069: 0x70D63 */
extern const uint8 c_tqi_amt_can_es; /* 430069: 0x70D68 */
extern const uint8 c_vb_min_can_diag; /* 430069: 0x70D88 */
extern const uint8 s_wk_auf; /* 430069: 0x70E0D */
extern const uint8 s_wk_reg; /* 430069: 0x70E0F */
extern const uint8 s_wk_zu; /* 430069: 0x70E10 */

extern bit b_FD1E_15, b_FD20_3, b_FD20_5, cfg_trans_smg, b_FD20_13, b_FD20_14, b_FD22_2, b_FD22_4, b_FD22_5, b_FD22_6, b_FD22_7, b_FD22_8, b_FD22_11, b_FD24_1, b_FD24_2, flag_clutch_pressed, flt_maf_sensor, fmon_obd_cycle_en, flag_igk_on, cfg_trans_auto, fmon_fault_active, b_FDBA_11, b_FDBC_0, b_FDBC_2;


/* fault numbers of this function: 430037 numbers are 4 lower (fltrep.h records, faults.h neighbours) */
#define FLT_NMASK(n) ((uint16)~(1u << ((n) & 0x0F)))
#define FLT_RPT4X(n, k1, k2, b, fw, mask) \
    if (flag_igk_on) { \
        fmon_report_tstinit(FMON_REC(n), FDEF_543F4(n), k1, k2); \
        b = fmon_fault_active; \
        if (FMON(n).st & FMON_ST_TESTED) \
            fw &= mask; \
    } else \
        fmon_fault_type = 0;

#define FLT_RPTX(n, b, fw, mask) \
    if (flag_igk_on) { \
        fmon_report(FMON_REC(n), FDEF_543F4(n)); \
        b = fmon_fault_active; \
        if (FMON(n).st & FMON_ST_TESTED) \
            fw &= mask; \
    } else \
        fmon_fault_type = 0;

inline bit or2(bit a, bit b) { return a || b; }
/* volatile (file-local): the stores to the transmit bytes x_EFD6/x_EFD7 end rl4's use, so the following loads and
   constants take rl4 as stock does (x_EFD6 = 0x88 then v_40105/v_40106 loaded into rl4; x_EFD7 = ... then
   v_40106 = 2/3 via rl4). Without volatile those use rl5/rl3 (both versions differ from stock). */
extern volatile uint8 x_EFD6;
extern volatile uint8 x_EFD7;
/* 430037 counterparts whose 069 names map elsewhere in link/v37-addrs.json (c_tq_stnd -> 708E9, c_tmot_sum_hys -> 70C84) */
#if SW_GEN < 430055
extern const uint8 c37_70C3E;
#define c_tq_stnd c37_708F0
#define c_tmot_sum_hys c37_70C3E
#endif

#if SW_GEN < 430055
extern bit b37_FD1C_14, b37_FD1E_0;
extern uint16 x37_EFCE;   /* 430037 bits at 0xFD1C.14 / 0xFD1E.0 (the 069 names b_FD1C_14, b_FD1E_0 map elsewhere) */
#endif
/* Poll and unpack incoming CAN receive frames. */
void can_rx_service_poll(void) /* 430069: 0x543F4 */
{
    uint8 t;
    uint16 w;

    if (!b_FD1E_2 || b_FD1C_15) {
#if SW_GEN >= 430055
        if (!cfg_trans_auto && !cfg_trans_smg) {
#else
        if (!cfg_trans_auto) {
#endif
            if ((x_EF10[0] & 0x0300) == 0x0200) {
                cfg_trans_auto = 1;
                if (c_conf_cha_cdn_bat == 2) {
                    bat_charge_cond = c_cha_cdn_bat_ini;
                    bat_charge_hyst = (uint16)bat_charge_cond << 8;
                    bat_charge_accum = (uint32)bat_charge_cond * 0x0708;
                    tab_axis_x_u8(ldpm_cha_cdn_bat_1, bat_charge_cond);
                    acin_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_acin_n_sp_add_ccb__cha_cdn_ba);
                    tab_axis_x_u8(ldpm_cha_cdn_bat_1, bat_charge_cond);
                    dri_acin_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_dri_acin_n_sp_add_ccb__cha_cd);
                    tab_axis_x_u8(ldpm_cha_cdn_bat_1, bat_charge_cond);
                    dri_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_dri_n_sp_add_cha_cdn_bat__cha);
                    tab_axis_x_u8(ldpm_cha_cdn_bat_1, bat_charge_cond);
                    n_sp_add_cha_cdn_bat = tab_curve_u16(ip_n_sp_add_cha_cdn_bat__cha_cdn);
                }
            }
#if SW_GEN >= 430055
            if ((x_EF60 & 0x0300) == 0x0200)
                cfg_trans_smg = 1;
#endif
        }
        if (!b_FD9C_1) {
            if ((x_EF20 & 0x0300) == 0x0200 || (x_EF30 & 0x0300) == 0x0200)
                b_FD9C_1 = 1;
        }
        if (!cfg_can_asc_present) {
            if ((x_EF40 & 0x0300) == 0x0200 || (x_EF50 & 0x0300) == 0x0200)
                cfg_can_asc_present = 1;
        }
#if SW_GEN >= 430055
        if (!lv_dev_pste) {
            if ((x_EF70 & 0x0300) == 0x0200)
                lv_dev_pste = 1;
        }
#endif
        if (b_FD1C_15) {
            if (!cfg_trans_auto || !b_FD9C_1 || !cfg_can_asc_present)
                goto after_FD1C_15;
            goto clr_FD1C_15;
        } else if (main_loop_tick >= 0x03E8)
            b_FD1E_2 = 1;
        goto after_FD1C_15;
clr_FD1C_15:
        b_FD1C_15 = 0;
after_FD1C_15:
        ;
    }

    if (x_u8_EF01 & 0x80) {
        if (b_FD22_11) {
            can_xef00_ctrl_init();
            b_FD22_11 = 0;
        } else {
            b_FD22_11 = 1;
            x_u8_EF00 &= 0x41;
        }
        fmon_fault_type = 8;
    } else if (b_FD22_11) {
        can_xef00_ctrl_init();
        b_FD22_11 = 0;
    }
    FLT_RPT4X(FLT_075, c_abc_inc_can_boff, c_abc_max_can_boff, b_FDBA_11, v_410E8, FLT_NMASK(FLT_075))

    if (igk_adc_raw >= c_vb_min_can_diag) {
        if (v_40109 < c_t_min_can_diag)
            v_40109++;
        else
            b_FD22_3 = 1;
    } else {
        v_40109 = 0;
        b_FD22_3 = 0;
    }

    if (b_FD34_9) {
        /* message 0 */
        if (!cfg_trans_auto)
            goto call_5622C;
        else if (can_xef10_slot_read(0) == 0) {
            v_4010D = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_076, c_abc_inc_tout_etcu_1, c_abc_max_tout_etcu_1, b_FDBA_12, v_410E8, FLT_NMASK(FLT_076))
            }
            if (b_FDBA_12)
                can_rx_amt_timeout_reset();
            else {
                can_rx_gear_sel = x_E1A3 & 7;
#if SW_GEN >= 430064 || SW_VARIANT_70
                if (can_rx_gear_sel == 6)
                    can_rx_gear_sel = 5;
#endif
                state_cc = x_E1A3 >> 6;
                if (!flag_at_in_gear || !aj_pedal_window_active || state_cc_aj) {
                    switch (state_cc) {
                    case 0:
                        state_cc_aj = s_wk_auf != 0;
                        break;
                    case 1:
                        state_cc_aj = s_wk_reg != 0;
                        break;
                    case 2:
                        state_cc_aj = s_wk_zu != 0;
                        break;
                    default:
                        state_cc_aj = s_wk_nd != 0;
                        break;
                    }
                }
                gear_sel_disp = x_E1A4 & 0x0F;
                if (gear_sel_disp == 0 || gear_sel_disp == 6 || gear_sel_disp == 8)
                    flag_at_in_gear = 0;
                else
                    flag_at_in_gear = 1;
                can_rx_amt_state &= 0x67;
                t = x_E1A4 & 0xF0;
                if (t < 0xC0) {
                    v_40110 = (v_40110 >> 4) | t;
                    switch (v_40110 & 0x10) { }   /* reproduces stock's discarded test "and r4, #0x0010" (069 0x546FA, 0x548AC; 037 0x1D60A) */
                    can_rx_amt_state |= (v_40110 & 0x40) >> 3;
                    t = v_40110 & 0x22;
                    switch (t) {
                    case 0x20:
                        can_rx_amt_state |= 0x22;
                        break;
                    case 0x02:
                        can_rx_amt_state |= 0x42;
                        break;
                    }
                }
                if (!b_FD1E_1) {
                    tqi_etcu_can = RX_E1A6;
                    if (tqi_etcu_can < 0xFF) {
                        v_4070E++;
                        if (v_4070E >= c_t_max_tqr_etcu_diag)
                            b_FD1E_1 = 1;
                    } else
                        v_4070E = 0;
                }
                tq_conv_can = RX_E1AA;
            }
        } else if (b_FD22_8 && x_EF12 == 0xE087) {
            if (b_FD22_3) {
                v_4010D++;
                if (v_4010D == c_etcu_1_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_076, c_abc_inc_tout_etcu_1, c_abc_max_tout_etcu_1, b_FDBA_12, v_410E8, FLT_NMASK(FLT_076))
                    v_4010D = 0;
                    if (b_FDBA_12)
                        can_rx_amt_timeout_reset();
                }
            } else
                v_4010D = 0;
        } else {
            x_EF12 = 0xE087;
            x_EF16 &= 0xFF00;
            x_EF16 |= 0x0080;
            if (main_loop_tick >= 0x0D)
                b_FD22_8 = 1;
        }
        goto end_msg0;
call_5622C:
        can_rx_amt_timeout_reset();
end_msg0:
        ;


#if SW_GEN >= 430055
    /* message 5 */
    if (cfg_trans_smg) {
        if (can_xef10_slot_read(5) == 5) {
            v_40112 = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_081, c_abc_inc_tout_amt_1, c_abc_max_tout_amt_1, b_FDBC_1, CAN_RX_FLT_WORD, FLT_NMASK(FLT_081))
            }
            if (b_FDBC_1)
#if SW_GEN >= 430055
                can_rx_amt_state_reset();
#else
;
#endif
            else {
                i_FDAE = x_E1A3;
                can_rx_gear_sel = x_E1A3 & 7;
#if SW_GEN >= 430064 || SW_VARIANT_70
                if (can_rx_gear_sel == 6)
                    can_rx_gear_sel = 5;
#endif
                can_rx_cruise_btn = b_FDAE_3;
                state_amt = (x_E1A3 >> 5) & 3;
                lv_amt_es = b_FDAE_7;
                can_rx_amt_state &= 0x67;
                t = x_E1A4 & 0xF0;
                if (t < 0xC0) {
                    v_40110 = (v_40110 >> 4) | t;
                    switch (v_40110 & 0x10) { }   /* reproduces stock's discarded test "and r4, #0x0010" (069 0x546FA, 0x548AC; 037 0x1D60A) */
                    can_rx_amt_state |= (v_40110 & 0x40) >> 3;
                    t = v_40110 & 0x22;
                    switch (t) {
                    case 0x20:
                        can_rx_amt_state |= 0x22;
                        break;
                    case 0x02:
                        can_rx_amt_state |= 0x42;
                        break;
                    }
                }
                i_FDAE = x_E1A5;
                lv_city = b_FDAE_3;
                lv_hpa = scratch_bit5;
                b_FD20_5 = b_FDAE_6;
                i_FB5B = RX_E1A6;
                x_E1BC = mulfrac_u16(c_tq_stnd, (uint16)i_FB5B << 8);
                if (!b_FD0A_4)
                    tqi_amt_can = i_FB5B;
                i_FB5E = RX_E1A7;
                if (!b_FD0A_4 && x_E1BA != 0)
                    tqi_maf_amt_can = i_FB5E;
                i_FDAE = x_E1A8;
                lv_gp = scratch_bit0;
                i_FB55 = (x_E1A8 >> 2) & 0x0F;
                state_clu_amt = x_E1A8 >> 6;
                if (can_rx_gear_sel == 0 || !aj_pedal_window_active || state_cc_aj) {
                    switch (state_clu_amt) {
                    case 0:
                        state_cc_aj = c_state_clu_amt_open != 0;
                        break;
                    case 1:
                        state_cc_aj = c_state_clu_amt_crp != 0;
                        break;
                    case 2:
                        state_cc_aj = c_state_clu_amt_st != 0;
                        break;
                    case 3:
                        state_cc_aj = c_state_clu_amt_close != 0;
                        break;
                    default:
                        state_cc_aj = c_state_clu_amt_dft != 0;
                        break;
                    }
                }
                i_FB5C = RX_E1A9;
                i_FB5F = RX_E1AA;
                b_FD20_13 = 1;
                b_FD0A_7 = 1;
                b_FDFC_13 = 0;
                if (can_rx_cruise_btn && ac_load_delay_tmr < c_amt_gs_dly_er) {
                    ac_load_delay_tmr = c_amt_gs_dly_er;
                    b_FD2A_12 = 1;
                }
            }
        } else if (b_FD24_1 && x_EF62 == 0xA087) {
            if (b_FD22_3) {
                v_40112++;
                if (v_40112 == c_amt_1_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_081, c_abc_inc_tout_amt_1, c_abc_max_tout_amt_1, b_FDBC_1, CAN_RX_FLT_WORD, FLT_NMASK(FLT_081))
                    v_40112 = 0;
                    if (b_FDBC_1)
#if SW_GEN >= 430055
                        can_rx_amt_state_reset();
#else
;
#endif
                }
            } else
                v_40112 = 0;
        } else {
            x_EF62 = 0xA087;
            x_EF66 &= 0xFF00;
            x_EF66 |= 0x0080;
            if (main_loop_tick >= 0x0D)
                b_FD24_1 = 1;
        }
    } else
#if SW_GEN >= 430055
        can_rx_amt_state_reset();
#else
;
#endif


    /* state machine, while a message 5 frame was received */
    if (b_FD20_13) {
        if (i_FB55 != i_FB56) {
            i_FB56 = i_FB55;
            amt_diag_counter_timer = c_t_max_ctr_amt_diag;
        }
        if (amt_diag_counter_timer != 0) {
            amt_diag_counter_timer--;
            if (i_FB64 >= c_abc_inc_tqi_amt_1)
                i_FB64 = i_FB64 - c_abc_inc_tqi_amt_1;
            else
                i_FB64 = 0;
        } else {
            i_FB64 += c_abc_inc_tqi_amt_1;
            if (i_FB64 < c_abc_inc_tqi_amt_1)
                i_FB64 = 0xFF;
        }
        switch (state_amt) {
        case 0:
            if (can_rx_cruise_btn) {
                if (lv_amt_es) {
                    if (i_FB5B <= c_tqi_amt_can_es && vs_filt_u16 < c_vs_fil_amt) {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                        lv_eng_stop = 1;
                    } else {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x10;
                    }
                } else {
                    can_rx_asc_mode = 2;
                    can_rx_egs_status = 0x11;
                }
            } else if (x_E1BC < c_tqi_amt_cond_diag) {
                can_rx_asc_mode = 0;
                can_rx_egs_status = 0;
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 1:
            if (can_rx_cruise_btn) {
                if (state_amt_old == 1) {
                    t_state_amt_1_diag++;
                    if (t_state_amt_1_diag < 1)
                        t_state_amt_1_diag = 0xFFFF;
                } else {
                    t_state_amt_1_diag = 0;
                    t_tqi_amt_diag = 0;
                }
                if (t_state_amt_1_diag > c_t_max_state_amt_1_diag) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if ((tqi > x_E040 ? tqi : x_E040) + c_tqi_amt_diag < x_E1BC) {
                        t_tqi_amt_diag++;
                        if (t_tqi_amt_diag < 1)
                            t_tqi_amt_diag = 0xFFFF;
                    }
                    if (t_tqi_amt_diag > c_t_max_tqi_amt_diag) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x21;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 2:
            if (can_rx_cruise_btn) {
                if (state_amt_old == 2) {
                    t_state_amt_2_diag++;
                    if (t_state_amt_2_diag < 1)
                        t_state_amt_2_diag = 0xFFFF;
                } else {
                    t_state_amt_2_diag = 0;
                    t_state_clu_amt_diag = 0;
                }
                if (t_state_amt_2_diag > c_t_max_state_amt_2_diag) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if (state_clu_amt == 3) {
                        t_state_clu_amt_diag++;
                        if (t_state_clu_amt_diag < 1)
                            t_state_clu_amt_diag = 0xFFFF;
                    }
                    if (t_state_clu_amt_diag > c_t_max_state_clu_amt_diag) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x22;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 3:
            if (can_rx_cruise_btn) {
                if (state_amt_old == 3) {
                    t_state_amt_3_diag++;
                    if (t_state_amt_3_diag < 1)
                        t_state_amt_3_diag = 0xFFFF;
                } else {
                    t_state_amt_3_diag = 0;
                    t_tqi_amt_diag = 0;
                }
                state_amt_old = 3;
                if (t_state_amt_3_diag > c_t_max_state_amt_3_diag) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if ((tqi > x_E040 ? tqi : x_E040) + c_tqi_amt_diag < x_E1BC) {
                        t_tqi_amt_diag++;
                        if (t_tqi_amt_diag < 1)
                            t_tqi_amt_diag = 0xFFFF;
                    }
                    if (t_tqi_amt_diag > c_t_max_tqi_amt_diag) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x21;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        }
        state_amt_old = state_amt;
        if (can_rx_egs_status > 0 && can_rx_egs_status < 0x30) {
            i_FB65 += c_abc_inc_tqi_amt_1;
            if (i_FB65 < c_abc_inc_tqi_amt_1)
                i_FB65 = 0xFF;
        } else {
            if (i_FB65 >= c_abc_inc_tqi_amt_1)
                i_FB65 = i_FB65 - c_abc_inc_tqi_amt_1;
            else
                i_FB65 = 0;
        }
        if ((uint8)~add_u8_sat((uint8)RX_E1A6, i_FB55) != i_FB5C) {
            i_FB66 += c_abc_inc_tqi_amt_1;
            if (i_FB66 < c_abc_inc_tqi_amt_1)
                i_FB66 = 0xFF;
            can_rx_asc_mode = 2;
            can_rx_egs_status = 0x30;
        } else {
            if (i_FB66 >= c_abc_inc_tqi_amt_1)
                i_FB66 = i_FB66 - c_abc_inc_tqi_amt_1;
            else
                i_FB66 = 0;
        }
    }
    if (b_FDBC_1) {
        can_rx_asc_mode = 1;
        can_rx_egs_status = 0x40;
    }
    if (i_FB64 >= c_abc_max_tqi_amt_1) {
        can_rx_asc_mode = 2;
        can_rx_egs_status = 0x50;
        i_FB61 = tqi >> 2;
        i_FB62 = tqi_amt >> 2;
        fmon_fault_type = 4;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    } else if (i_FB66 >= c_abc_max_tqi_amt_1) {
        i_FB61 = tqi >> 2;
        i_FB62 = tqi_amt >> 2;
        fmon_fault_type = 2;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    } else if (i_FB65 >= c_abc_max_tqi_amt_1) {
        i_FB61 = tqi >> 2;
        i_FB62 = tqi_amt >> 2;
        fmon_fault_type = 1;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
#if SW_GEN >= 430064
    } else if (!can_rx_cruise_btn && i_FB64 == 0 && i_FB66 == 0 && i_FB65 == 0) {
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
#endif
    }
    if (can_rx_asc_mode == 0 && !b_FDC4_14) {
        if (can_rx_cruise_btn && state_amt != 0) {
            lv_amt_act = 1;
            if (state_amt == 2)
                n_max_amt = add_u8_sat(muldiv_u16_sat(i_FB5F, 0x23E7, 0x2710), c_n_max_amt_add);
            else
                n_max_amt = 0xFF;
        } else {
            n_max_amt = 0xFF;
            if (!b_FD0A_4 && !lv_amt_inh_mon)
                lv_amt_act = 0;
        }
    } else
        n_max_amt = 0xFF;
    if (lv_gp) {
        if (n_max_amt < c_n_max_amt_gp)
            ;
        else
            n_max_amt = c_n_max_amt_gp;
    }
    b_FD20_13 = 0;


    /* messages 3 and 4 */
    if (cfg_can_asc_present) {
        if (can_xef10_slot_read(3) == 3) {
            v_4010B = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_079, c_abc_inc_tout_asr_1, c_abc_max_tout_asr_1, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
            }
            b_FD22_4 = 1;
            if (flt_can_rx_slot3)
                can_reset_wheel_and_asr_msr_plausibility();
            else {
                i_FDAE = x_E1A3;
                lv_plaus_asr = scratch_bit0;
                lv_plaus_msr = scratch_bit1;
                if (!lv_plaus_asr && !lv_plaus_msr && (uint8)RX_E1A6 == 0xFF && RX_E1A7 == 0) {
                    lv_asr_act = 0;
                    lv_msr_act = 0;
                    b_FD1E_13 = 1;
                    b_FD1E_14 = 0;
                } else if (lv_plaus_asr && !lv_plaus_msr && (uint8)RX_E1A6 < 0xFF && RX_E1A7 == 0) {
                    lv_asr_act = 1;
                    lv_msr_act = 0;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else if (!lv_plaus_asr && lv_plaus_msr && RX_E1A7 > 0 && (uint8)~((uint8 *)&RX_E1A7)[0] == ((uint8 *)&RX_E1A6)[0]) {
                    lv_asr_act = 0;
                    lv_msr_act = 1;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else
                    b_FD1E_14 = 1;
                if (!b_FD0A_0) {
                    tqi_asr_can = RX_E1A6;
                    tqi_msr_can = RX_E1A7;
                    tqi_maf_asr_can = RX_E1A9;
                }
                i_FDAE = x_E1A4;
                lv_plaus_asr_ctl = scratch_bit1;
                if (b_FD24_0 = scratch_bit2) {
                    if (wheel_error_timer == 0) {
                        lv_err_wheel = 1;
                        wheel = 0;
                    } else
                        wheel_error_timer--;
                } else {
                    wheel_error_timer = c_t_err_wheel;
                    lv_err_wheel = 0;
                    wheel = (((uint16)x_E1A5 << 5) + (x_E1A4 >> 3)) << 3;
                }
            }
        } else if (b_FD22_5 && x_EF42 == 0x602A) {
            if (b_FD22_3) {
                v_4010B++;
                if (v_4010B == c_asr_1_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_079, c_abc_inc_tout_asr_1, c_abc_max_tout_asr_1, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
                    v_4010B = 0;
                    if (flt_can_rx_slot3)
                        can_reset_wheel_and_asr_msr_plausibility();
                }
            } else
                v_4010B = 0;
            if (b_FD24_0 && !flt_can_rx_slot3) {
                if (wheel_error_timer == 0) {
                    lv_err_wheel = 1;
                    wheel = 0;
                } else
                    wheel_error_timer--;
            }
        } else {
            x_EF42 = 0x602A;
            x_EF46 &= 0xFF00;
            x_EF46 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD22_5 = 1;
        }
        if (flt_can_rx_slot3)
            goto call_56272;
        else if (can_xef10_slot_read(4) == 4) {
            v_4010C = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_080, c_abc_inc_tout_asr_3, c_abc_max_tout_asr_3, b_FDBC_0, CAN_RX_FLT_WORD, FLT_NMASK(FLT_080))
            }
            if (b_FDBC_0)
                can_clear_esp_control_plausibility();
            else {
                i_FDAE = RX_E1A7;
                lv_plaus_esp_ctl = scratch_bit2;
            }
        } else if (b_FD22_6 && x_EF52 == 0x603E) {
            if (b_FD22_3) {
                v_4010C++;
                if (v_4010C == c_asr_3_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_080, c_abc_inc_tout_asr_3, c_abc_max_tout_asr_3, b_FDBC_0, CAN_RX_FLT_WORD, FLT_NMASK(FLT_080))
                    v_4010C = 0;
                    if (b_FDBC_0)
                        can_clear_esp_control_plausibility();
                }
            } else
                v_4010C = 0;
        } else {
            x_EF52 = 0x603E;
            x_EF56 &= 0xFF00;
            x_EF56 |= 0x0050;
            if (main_loop_tick >= 0x31)
                b_FD22_6 = 1;
        }
        goto end_msg4;
call_56272:
        can_clear_esp_control_plausibility();
end_msg4:
        ;
    } else {
        can_reset_wheel_and_asr_msr_plausibility();
        can_clear_esp_control_plausibility();
    }

    /* message 6 */
    if (lv_dev_pste) {
        if (can_xef10_slot_read(6) == 6) {
            v_40113 = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_082, c_abc_inc_tout_pste_1, c_abc_max_tout_pste_1, b_FDBC_2, CAN_RX_FLT_WORD, FLT_NMASK(FLT_082))
            }
            if (b_FDBC_2)
                #if SW_GEN >= 430055
                can_clear_steering_angle();
#else
                can_clear_esp_control_plausibility();
#endif
            else if ((uint8)(x_E1A8 & 0x0F) == 1 && (uint16)(x_E1A3 + (x_E1A4 << 8)) != 0x8000) {
                if ((uint16)(x_E1A3 + (x_E1A4 << 8)) > 0x7FFF)
                    ang_pste = 0x7FFF - (uint16)(x_E1A3 + (x_E1A4 << 8));
                else
                    ang_pste = x_E1A3 + (x_E1A4 << 8);
            } else
                ang_pste = 0;
        } else if (b_FD24_2 && x_EF72 == 0xA03E) {
            if (b_FD22_3) {
                v_40113++;
                if (v_40113 == c_pste_1_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_082, c_abc_inc_tout_pste_1, c_abc_max_tout_pste_1, b_FDBC_2, CAN_RX_FLT_WORD, FLT_NMASK(FLT_082))
                    v_40113 = 0;
                    if (b_FDBC_2)
                        #if SW_GEN >= 430055
                        can_clear_steering_angle();
#else
                        can_clear_esp_control_plausibility();
#endif
                }
            } else
                v_40113 = 0;
        } else {
            x_EF72 = 0xA03E;
            x_EF76 &= 0xFF00;
            x_EF76 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD24_2 = 1;
        }
    } else
        #if SW_GEN >= 430055
        can_clear_steering_angle();
#else
        can_clear_esp_control_plausibility();
#endif

#if SW_GEN >= 430064
    if (flag_at_in_gear != b_FD20_14)
        b_FD20_15 = 1;
    b_FD20_14 = flag_at_in_gear;
#endif
#else
    /* 430037: messages 3 and 4 (1D70C-1D9FC) */
    /* messages 3 and 4 */
    if (cfg_can_asc_present) {
        if (can_xef10_slot_read(3) == 3) {
            v_4010B = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_079, c_abc_inc_tout_asr_1, c_abc_max_tout_asr_1, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
            }
            b_FD22_4 = 1;
            if (flt_can_rx_slot3)
                can_reset_wheel_and_asr_msr_plausibility();
            else {
                i_FDAE = x_E1A3;
                lv_plaus_asr = scratch_bit0;
                lv_plaus_msr = scratch_bit1;
                if (!lv_plaus_asr && !lv_plaus_msr && (uint8)RX_E1A6 == 0xFF && RX_E1A7 == 0) {
                    lv_asr_act = 0;
                    lv_msr_act = 0;
                    b_FD1E_13 = 1;
                    b_FD1E_14 = 0;
                } else if (lv_plaus_asr && !lv_plaus_msr && (uint8)RX_E1A6 < 0xFF && RX_E1A7 == 0) {
                    lv_asr_act = 1;
                    lv_msr_act = 0;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else if (!lv_plaus_asr && lv_plaus_msr && RX_E1A7 > 0 && (uint8)~((uint8 *)&RX_E1A7)[0] == ((uint8 *)&RX_E1A6)[0]) {
                    lv_asr_act = 0;
                    lv_msr_act = 1;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else
                    b_FD1E_14 = 1;
                if (!b_FD0A_0) {
                    tqi_asr_can = RX_E1A6;
                    tqi_msr_can = RX_E1A7;
                    tqi_maf_asr_can = RX_E1A9;
                }
                i_FDAE = x_E1A4;
                lv_plaus_asr_ctl = scratch_bit1;
                if (b_FD24_0 = scratch_bit2) {
                    if (wheel_error_timer == 0) {
                        lv_err_wheel = 1;
                        wheel = 0;
                    } else
                        wheel_error_timer--;
                } else {
                    wheel_error_timer = c_t_err_wheel;
                    lv_err_wheel = 0;
                    wheel = (((uint16)x_E1A5 << 5) + (x_E1A4 >> 3)) << 3;
                }
            }
        } else if (b_FD22_5 && x_EF42 == 0x602A) {
            if (b_FD22_3) {
                v_4010B++;
                if (v_4010B == c_asr_1_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_079, c_abc_inc_tout_asr_1, c_abc_max_tout_asr_1, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
                    v_4010B = 0;
                    if (flt_can_rx_slot3)
                        can_reset_wheel_and_asr_msr_plausibility();
                }
            } else
                v_4010B = 0;
            if (b_FD24_0 && !flt_can_rx_slot3) {
                if (wheel_error_timer == 0) {
                    lv_err_wheel = 1;
                    wheel = 0;
                } else
                    wheel_error_timer--;
            }
        } else {
            x_EF42 = 0x602A;
            x_EF46 &= 0xFF00;
            x_EF46 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD22_5 = 1;
        }
        if (flt_can_rx_slot3)
            goto call_56272;
        else if (can_xef10_slot_read(4) == 4) {
            v_4010C = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_080, c_abc_inc_tout_asr_3, c_abc_max_tout_asr_3, b_FDBC_0, CAN_RX_FLT_WORD, FLT_NMASK(FLT_080))
            }
            if (b_FDBC_0)
                can_clear_esp_control_plausibility();
            else {
                i_FDAE = RX_E1A7;
                lv_plaus_esp_ctl = scratch_bit2;
            }
        } else if (b_FD22_6 && x_EF52 == 0x603E) {
            if (b_FD22_3) {
                v_4010C++;
                if (v_4010C == c_asr_3_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_080, c_abc_inc_tout_asr_3, c_abc_max_tout_asr_3, b_FDBC_0, CAN_RX_FLT_WORD, FLT_NMASK(FLT_080))
                    v_4010C = 0;
                    if (b_FDBC_0)
                        can_clear_esp_control_plausibility();
                }
            } else
                v_4010C = 0;
        } else {
            x_EF52 = 0x603E;
            x_EF56 &= 0xFF00;
            x_EF56 |= 0x0050;
            if (main_loop_tick >= 0x31)
                b_FD22_6 = 1;
        }
        goto end_msg4;
call_56272:
        can_clear_esp_control_plausibility();
end_msg4:
        ;
    } else {
        can_reset_wheel_and_asr_msr_plausibility();
        can_clear_esp_control_plausibility();
    }
#endif
    }

#if SW_GEN >= 430055
    tq_limit_init_step();
#else
    f37_10210();
#endif
    if (b_FD22_7) {
        x_u8_EF01 &= 0xF7;
        x_EFE6 = 0x88;
        i_FDAE = 0;
        scratch_bit0 = flag_igk_on;
        scratch_bit1 = flt_crank_sensor;
        v_40708--;
        if (v_40708 == 0) {
            v_40708 = 0x32;
            if (b_FD22_4 && !b_FD1E_14)
                b_FD22_2 = 1;
            else
                b_FD22_2 = 0;
            b_FD22_4 = 0;
        }
        scratch_bit2 = b_FD22_2;
        switch (sf_tqd) {
        case 2:
            #if SW_GEN >= 430064
            scratch_bit5 = 1;
            #else
            scratch_bit4 = 1;
            #endif
            break;
        case 1:
            #if SW_GEN >= 430064
            scratch_bit4 = 1;
            #else
            scratch_bit5 = 1;
            #endif
            break;
        case 3:
            scratch_bit4 = 1;
            scratch_bit5 = 1;
            break;
        }
        b_FDAE_7 = flt_maf_sensor;
        x_EFE7 = i_FDAE;
        x_EFEB = div_frac_u8_sat(tqi, c_tq_stnd);
        x_EFE8 = div_frac_u8_sat(tqi_tqr, c_tq_stnd);
        w = mulfrac_u16(n_engine << 3, 0xCCCC);
        x_EFE9 = w;
        x_EFEA = w >> 8;
        x_EFEC = div_frac_u8_sat(x_E040, c_tq_stnd);
#if SW_GEN >= 430055
        i_FDAE = 0;
        if (can_rx_asc_mode == 3) {
            b_FDAE_6 = 1;
            b_FDAE_7 = 1;
        } else if (can_rx_asc_mode == 2) {
            b_FDAE_6 = 0;
            b_FDAE_7 = 1;
        } else if (can_rx_asc_mode == 1) {
            b_FDAE_6 = 1;
            b_FDAE_7 = 0;
        } else {
            b_FDAE_6 = 0;
            b_FDAE_7 = 0;
        }
        x_EFED = i_FDAE;
#else
        x_EFED = 0;
#endif
        x_EFEE = div_frac_u8_sat(mulfrac_u16(tqi_tps_av_mmv, fac_iga_tqr), c_tq_stnd);
        x_EFEF = 0;
        x_EFE0 = 0x6595;
        x_EFD6 = 0x88;
        if (v_40105 == 0) {
            v_40105 = 7;
            switch (v_40106) {
            case 0:
                x_EFD7 = 0x11;
                if (flag_igk_on)
                    v_40106 = 2;
                break;
            case 2:
                i_FDAE = 0;
                scratch_bit0 = b_FD4A_1;
                scratch_bit1 = fmon_obd_cycle_en;
                scratch_bit2 = fmon_obd_cycle_en;
                if (b_FD46_6)
                    i_FDAE |= (v_41050 & 7) << 3;
                x_EFD7 = i_FDAE | 0x80;
                if (flag_igk_on)
                    v_40106 = 3;
                break;
            case 3:
                x_EFD7 = (uint8)(c_tq_stnd >> 4) | 0xC0;
                if (flag_igk_on)
                    v_40106 = 0;
                break;
            default:
                v_40106 = 0;
                x_EFD7 = 0x11;
                break;
            }
        } else
            v_40105--;
        x_EFD8 = tco_can;
        if (!lv_err_amp) {
            w = sub_u16_sat(amp_mes, 0x1C43) / 0x18;
            if (w < 0xFE)
                x_EFD9 = w;
            else
                x_EFD9 = 0xFE;
        } else
            x_EFD9 = 0xFF;
        i_FDAE = 0;
        scratch_bit0 = flag_clutch_pressed;
        if (tab_dcurve_w_u16(DTAB_448C, km_ctr) < t_ast || tco > c_tco_swi_wup) {
            b_FDAE_3 = 1;
            lv_swi_wup = 1;
        } else {
            b_FDAE_3 = 0;
            lv_swi_wup = 0;
        }
        i_FDAE = (i_FDAE & 0x1F) | ((uint16)state_msw_can << 5);
        x_EFDA = i_FDAE;
        if (lv_cru_fatal_err)
            t = 0xFF;
        else {
            t = cruise_pid_out >> 8;
            if (t >= 0xC9)
                t = 0xFE;
            else
                t = (uint16)t * 254 / 0xC9;
        }
        x_EFDB = t;
        if (lv_pvs_err)
            t = 0xFF;
        else {
            if (lv_cru_vlimit_act) {
                if (pvs_av_cor < cruise_pid_out)
                    t = cruise_pid_out >> 8;
                else
                    t = pvs_av_cor >> 8;
            } else
                t = pvs_max_hi;
            if (t >= 0xC9)
                t = 0xFE;
            else
                t = (uint16)t * 254 / 0xC9;
            if (b_FD40_8 && sf_tqd == 3 && t > c_tps_can_diag)
                t = c_tps_can_diag;
        }
        x_EFDC = t;
        i_FDAE = 0;
        if (!b_FD26_8)
            scratch_bit0 = flag_brake_sw | flag_brake_test_sw;
        else {
            scratch_bit1 = 1;
            scratch_bit0 = 1;
        }
        if (lv_kd)
            scratch_bit2 = 1;
        else
            scratch_bit2 = 0;
        if (cruise_active_latch && pvs_av_cor > cruise_pid_out)
            i_FDAE = i_FDAE & 0xFFC7;
        else {
            switch ((uint8)(cruise_fsm_state - 1)) {
            case 0:
            case 1:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0008;
                break;
            case 2:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0028;
                break;
            case 3:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0018;
                break;
            case 4:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0038;
                break;
            default:
                i_FDAE = i_FDAE & 0xFFC7;
                break;
            }
        }
        if (lv_req_shiftlock)
            i_FDAE = i_FDAE | 0x00C0;
        else
            i_FDAE = i_FDAE & 0xFF3F;
        x_EFDD = i_FDAE;
        x_EFDE = 0;
        x_EFD0 = 0x6595;
        x_EFC6 = 0x88;
        i_FDAE = 0;
#if SW_GEN >= 430066
        if (!b_FD8C_10)
            scratch_bit1 = or2(lv_mil_on, b_FD22_1);
        else
            scratch_bit1 = b_FD1C_11;
#elif SW_GEN >= 430055
        if (!b_FD8C_10)
            scratch_bit1 = lv_mil_on;
        else
            scratch_bit1 = b_FD1C_11;
#else
        if (!b_FD8C_10)
            scratch_bit1 = b37_FD1C_14;
        else
            scratch_bit1 = b37_FD1E_0;
#endif
        if (c_conf_cru_main_swi)
            b_FDAE_3 = 0;
        else
            b_FDAE_3 = lv_cru_main_swi;
        scratch_bit4 = or2(b_FD26_11, b_FD26_10);
        b_FDAE_6 = or2(b_FD28_0, lv_fuc_can);
        x_EFC7 = i_FDAE;
        tab_axis_x_u8(ldp_pq_main_col__fco_map_cor, pq_main_col);
        xl_E378 = tick_delta_u16() * (uint16)div_u32_u16_sat((uint32)tab_curve_u16(ip_fco_map_cor__pq_main_col) * (uint16)((sint8)(uint8)v_40175 + 0x0400), 0x0400) + v_4070C;
        fco += lsh_diag_res_tmp;
#if SW_GEN >= 430066
        v_4070C = x_E378;
        x_EFC8 = fco;
        vl_40700 += lsh_diag_res_tmp;
#else
        vl_40700 += (uint16)(xl_E378 >> 16);
        v_4070C = x_E378;
        x_EFC8 = fco;
#endif
        i_FDAE = 0;
        if (flag_igk_on && tco > c_tco_tmot_sta) {
            if (!opst_stop || tco_start_ee_snap >= c_tco_tmot_sta) {
                if (tco_start_ee_snap >= c_tco_tmot_sta && tco <= tco_start_ee_snap)
                    goto set_FD1E_3;
                if (t_ast > c_t_tco_can_ast) {
                    lv_teng_state = 1;
                    goto done_FD1E_3;
                }
                goto done_FD1E_3;
set_FD1E_3:
                lv_teng_state = 1;
done_FD1E_3:
                ;
            }
        } else if (sub_u8_sat(c_tco_tmot_sta, c_tmot_sum_hys) > tco)
            lv_teng_state = 0;
        if (!b_FD8C_11)
            b_FDAE_3 = lv_teng_state;
        else
            b_FDAE_3 = b_FD1E_4;
        x_EFCA = i_FDAE;
#if SW_GEN >= 430055
        if (b_FDB2_5)
            x_EFCB = 0xFF;
        else
            x_EFCB = muldiv_u16_sat(toil, 0x1F19, 0x2710);
#if SW_VARIANT_70
        i_FDAE = 0;
        scratch_bit0 = b70_FD1A_3;
        x_EFCC = i_FDAE;
        i_FDAE = (sub_u16_sat(n_sp_is, 0x01F4) >> 4) << 1;
        if ((sint16)i_FDAE > 0x7E)
            i_FDAE = 0x7E;
        b_FDAE_7 = b70_FD4C_0;
        x70_EFCE = i_FDAE;
        x_EFC0 = 0x6595;
        if (v70_40126 == 0) {
            v70_40126 = 100;
            x70_EFB6 = 0x0088;
            x70_EFB8 = 0x0100;
            x70_EFBA = 0;
            x70_EFBC = 0;
            x70_EFBE = 0;
            x70_EFB0 = 0x6595;
        } else
            v70_40126--;
#else
        x_EFCC = 0;
        x_EFCE = (((sub_u16_sat(n_sp_is, 0x01F4) >> 4) < 0x3F) ? (sub_u16_sat(n_sp_is, 0x01F4) >> 4) : 0x3F) << 1;
        x_EFCF = 0;
#endif
#else
        x_EFCB = 0;
        x_EFCC = 0;
        x37_EFCE = 0;   /* 430037: bytes 6 and 7 of the frame cleared as one word */
#endif
#if !SW_VARIANT_70
        x_EFC0 = 0x6595;
#endif
    } else if (main_loop_tick >= 0x0B)
        b_FD22_7 = 1;
}
