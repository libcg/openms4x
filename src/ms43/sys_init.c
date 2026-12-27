/* sys_init.c - main cold/warm system initialization (sys_powerup_state_init). */
#include "ms43.h"
#include "protos.h"
#include "calobj.h"
#include "calapi.h"
#include "faults.h"
#include "fmemrec.h"
#include "bankst.h"
#include "c167.h"
#include "globals.h"
#include "fltrep.h"

extern uint8 tia;
extern sint16 cha_cdn_bat_grd; /* 430069: 0x40900 */


extern uint8 tia_tco_bol_check(void);

extern void asr_scc_state_init(void), sys_e044_filter_init(void), pvs_diag_state_init(void), teg_adc_convert(void), adc_e534_e536_latch_init(void);
extern void vs_max_limit(void), filter_first_order(void), cppwm_calc(void), ee_load_rec_v40766(void);
extern void spi_diag(void), fuc_v_range_check(void), sys_x_e424_init(void), warm_reinit(void), ee_load_rec_xe2a0(void);
extern void igc_cur_fac_calc(void), fmon_misfire_delay_init(void), ign_trim_state_init(void), ee_load_rec_v401d8(void);
extern void immo_rom_record_select(void), immo_ee_read(void), ee_load_rec_xe2dc(void), tipr_syn_ee_check(void), isa_diag(void);
extern void ee_load_battery_charge_condition(void), ee_load_idle_heat_request(void), knk_ron_ad(void), lam_ls_diag_banks_init(void), map_calc_tco(void);
extern void lam_bank_d4c_bit3_init(void), lam_bank_d4c_bit4_init(void), pvs_fac_shift_calc(void), fmon_flt157_flag_sync(void);
extern void tco_diag_bounds_init_a(void), tia_plaus_diag(void);
extern void tco_plaus_diag(void), toil_diag(void), tco_raw_diag(void), map_sched_rr(void), fuel_ti_banks_init(void);
extern void tipr_calc(void), amb_press_read(void), fmem_immo_codeword_diag(void), can_amt_state_init(void);
extern void er_calc(void), ivvt_pwm_vb_cor(void), lam_ctl_init(void);
extern void tco_ex_plaus_dly_b(void);

/* Power-up initialization of CAN/AMT, ASR/SCC, ADC latches, and diagnostic timers. */
void sys_powerup_state_init(void) /* 430069: 0x30030 */
{
    can_amt_state_init();
#if SW_GEN >= 430066
    flt_tco_model_ok = 0;
    b_FD4A_12 = 0;
    v_4043E = c_abc_max_tco;
    b_FD4A_3 = 1;
    b_FD4A_2 = 1;
    b_FD48_6 = 0;
    v_4044F = 0x14;
#else
    b_FD4A_3 = 1;
    b_FD4A_2 = 1;
    b_FD48_6 = 0;
    v_4044F = 0x14;
    v_4043E = c_abc_max_tco;
#endif
    tia = c_tia_sub_tol;
    tia_plaus_diag();
    tco = tia_tco_bol_check();
    tco_plaus_diag();
    tco_model_est = tco;
    if (cfg_o2_dn_present) {
        tco_raw = tco;
        tco_raw_diag();
    }
    toil = tco;
    toil_diag();
    b_FD34_10 = 1;
    map_sched_rr();
    map_sched_rr();
    map_sched_rr();
    map_sched_rr();
    map_sched_rr();
    tipr_syn_ee_check();
    immo_rom_record_select();
    immo_ee_read();
    ee_load_rec_xe2dc();
    if ((uint8)(ecu_diag_mode_flags & 2) || b_FD34_3) {
        immo_isn_cur = ~immo_isn_inv;
        x_E402 = c_tout_imob;
        b_FD34_0 = 1;
        FMON(FLT_083).deb = 1;
        FLT_REPORT4(FLT_083, c_6D7B0, c_abc_inc_imob, c_abc_max_imob, b_FDBC_3)
        FMON(FLT_084).deb = 1;
        FLT_REPORT4C(FLT_084, c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob, flt_immo_timeout)
        immo_cc_rx_arm();
    }
    fuc_v_range_check();
    gear = 0;
#if SW_GEN >= 430055
    fmem_immo_codeword_diag();
#endif
    amb_press_read();
    adc_e534_e536_latch_init();
    pvs_fac_shift_calc();
    pvs_diag_state_init();
    teg_adc_convert();
#if SW_GEN >= 430055
    ee_load_rec_v401d8();
    if (c_conf_cru_main_swi != 0)
        ee_load_idle_heat_request();
#endif
    diag_timers_floor_2();
    if (i_FC19 <= 2)
        i_FC19 = 2;
    if (i_FC1A <= 2)
        i_FC1A = 2;
    if (i_FC1B <= 2)
        i_FC1B = 2;
    ee_load_rec_v40766();
    if (c_conf_cha_cdn_bat == 3 || (c_conf_cha_cdn_bat == 2 && cfg_trans_auto) ||
        (c_conf_cha_cdn_bat == 1 && !cfg_trans_auto)) {
        ee_load_battery_charge_condition();
        f_50060(ldpm_cha_cdn_bat_1, bat_charge_cond);
        acin_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_acin_n_sp_add_ccb__cha_cdn_ba);
        f_50060(ldpm_cha_cdn_bat_1, bat_charge_cond);
        dri_acin_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_dri_acin_n_sp_add_ccb__cha_cd);
        f_50060(ldpm_cha_cdn_bat_1, bat_charge_cond);
        dri_n_sp_add_cha_cdn_bat = tab_curve_u16(ip_dri_n_sp_add_cha_cdn_bat__cha);
        f_50060(ldpm_cha_cdn_bat_1, bat_charge_cond);
        n_sp_add_cha_cdn_bat = tab_curve_u16(ip_n_sp_add_cha_cdn_bat__cha_cdn);
    } else {
        bat_charge_cond = 0;
        bat_charge_hyst = 0;
        bat_charge_accum = 0;
        cha_cdn_bat_grd = 0;
        acin_n_sp_add_cha_cdn_bat = 0;
        dri_acin_n_sp_add_cha_cdn_bat = 0;
        dri_n_sp_add_cha_cdn_bat = 0;
        n_sp_add_cha_cdn_bat = 0;
    }
    vb_mmv = 0x89D0;
    pedal_etc_predrive_diag();
#if SW_VARIANT_70
    f70_1C942();
#endif
    ee_load_rec_xe2a0();
    fmem_readiness_masks_init();
    fmem_snapshot_mask_init();
    fmon_flt086_088_clr();
    n_max = 0xFF;
    n_max_lim_tmr = 0xFFFF;
    n_max_av = 0xFF;
    n_max_max = 0xFF;
    v_403F0 = 0xFF;
    v_403F3 = 1;
    v_403F4 = 1;
    v_403EF = c_n_max_hys;
    v_403F5 = c_n_max_hys_ti_cor;
    v_403F1 = 0xFF;
    vs_max_limit();
    spi_diag();
    x_E3D4 = 1;
    fmon_misfire_delay_init();
    ign_trim_state_init();
    knk_ron_ad();
    igc_cur_fac_calc();
    iga_base();
    b_FD46_11 = 1;
    er_calc();
    hw_cam_vanos_vars_init();
    v_407E8 = (uint16)(((uint32)100 * 0x1900) >> 16);
    b_FD28_13 = 1;
    v_40180 = 0;
    x_E1D8[0] = 0x8000;
    x_E1D8[1] = 0x8000;
    x_E1DC[0] = 0x8000;
    x_E1DC[1] = 0x8000;
    v40133_mask_clr(1);
    b_FD3C_13 = 0;
    b_FD3C_12 = 0;
    lv_vls_down_afl_1 = 0;
    lv_vls_down_afl_2 = 0;
    lv_vls_down_afr_1 = 0;
    lv_vls_down_afr_2 = 0;
    lv_vls_down_maf_int_puc = 0;
    lv_vls_down_maf_int = 0;
    vls_eol_ti_factor_1 = 0x80;
    vls_eol_ti_factor_2 = 0x80;
    v_403DB = 0;
    maf_int_puc_vls_down = 0;
    maf_int_vls_down = 0;
    maf_int_diag_afl = 0;
    maf_int_diag_afr = 0;
    v40133_mask_clr(2);
    vls_eol_test_state = 0;
    ds2_act_thr_state = 0;
    vls_eol_ti_factor_1 = 0x80;
    vls_eol_ti_factor_2 = 0x80;
    lam_bank_d4c_bit3_init();
    lam_bank_d4c_bit4_init();
    fmem_bank_b_flags_clear();
    ivvt_pwm_vb_cor();
    x_E3D2 = 2;
    tipr_calc();
    fuel_ti_banks_init();
    map_calc_tco();
    lam_ctl_init();
    lam_bank_accum_init();
    lam_ls_diag_banks_init();
#if SW_GEN >= 430064
    lam_bank_accum_zero();
#endif
    filter_first_order();
    isa_diag();
    cppwm_calc();
    if (cfg_o2_dn_present)
        x_E404 = 2;
    asr_scc_state_init();
    sys_e044_filter_init();
    sys_x_e424_init();
#if SW_GEN >= 430066
    tco_ex_plaus_dly_b();
    fmon_flt157_flag_sync();
    tco_diag_bounds_init_a();
#endif
    v_401AF &= 0xFE;
    if (v_401AF == 0) {
        flag_afterrun_req = 1;
        if (!flag_ds2_relay_ovr)
            flag_afterrun_out = 1;
    } else {
        flag_afterrun_req = 0;
        if (!flag_ds2_relay_ovr)
            flag_afterrun_out = 0;
    }
    x_E3C4 = c_t_efp_prev;
    warm_reinit();
    b_FD34_9 = 1;
}


struct t22w { uint8 b0; uint8 b1; uint16 *q2; uint16 *q4; uint16 *q6; uint16 *q8; uint8 pad[12]; };
extern const struct t22w c_6D08E[];
extern const uint16 c_t_efp; /* 430069: 0x708A6 */
extern uint16 v_40508, v_40530, w_4051C, w_4051E, w_40544, w_40546, w_40510, w_40512, w_40518, w_4051A, w_40528, w_4052A, w_4052C, w_4052E, w_40538, w_4053A, w_40540, w_40542, w_40550, w_40552, w_40554, w_40556, w_40558, w_4055A, w_4055C, w_4055E, w_40560, w_40562, w_40564, w_40566, w_40568, w_4056A, w_40570, w_40572, w_40574, w_40576, w_40578, w_4057A, w_4057C, w_4057E;
extern uint8 y_4056C, y_4056E;
extern void asc0_uart_hw_init(void), asc0_rx_reset(void), can_i_f8dc_status_check(void), sys_powerup_state_init(void);


void sys_startup_module_init(void) /* 430069: 0x30000; name inferred */
{
	can_xef00_ctrl_init();
	ds2_flash_timer_start();
	asc0_uart_hw_init();
	asc0_rx_reset();
	i_F904 = 1;
	i_F910 = 4;
	x_E3AE = 1;
	can_i_f8dc_status_check();
	if (b_FD1A_12)
		sys_powerup_state_init();
}


void sys_state_main_relay_on(void) /* 430069: 0x49646; name inferred */
{
	crk_diag();
	x_E3C4 = 0;
	v_401AF &= 0xFE;
	if (v_401AF == 0) {
		flag_afterrun_req = 1;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 1;
	} else {
		flag_afterrun_req = 0;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 0;
	}
	x_E3D2 = 0;
	x_E41E = 0;
}

/* sys_state_afterrun_seed - run two fixed steps; if the enable bit is set and the working word
 * is still zero, seed it from calibration; then run a final step. Both programs
 * build from this file. */
void sys_state_afterrun_seed(void) /* 430069: 0x49678; name inferred */
{
    hw_cc_ch5_ch7_disable_b();
    hw_relay_pin_clear();
    if (flag_afterrun_req && x_E3C4 == 0) x_E3C4 = c_t_efp;
    hw_cc_ch5_ch7_disable_a();
}

/* sys_state_crank_warmup (037 0x4EC62): clears ecu_diag_mode_flags bit 3, counts v_41FE8, runs the crank diagnosis and warm-up
   enrichment, then sets the base value t_tooth_max (430069: map over vb and tco; 430037: c37_7085C) with
   x_E582 = t_tooth_max * 20 (32 bits) and x_E586 = t_tooth_max >> 13. */
extern uint16 t_tooth_max; /* 430069: 0xE580 */
extern void crk_diag(void), warmup_enrich(void);
#if SW_GEN < 430055
extern const uint16 c37_7085C;
#elif SW_GEN < 430056
extern const uint16 c55_708C0;
#endif
/* sys_state_run_step (037 f37_4EC24, called from the init sequence 069 0x61A20 / 037 0x56DC0; carved as l_496AC): start-up
   values: ECU time limit x100 into x_E39E, (069) the c_t_mtc_isa_off default, x_E3C4 from c_t_efp, and clears. */
extern const uint16 c_t_max_ecu; /* 430069: 0x708D2 */
extern uint16 x_E39E;
extern void dmtl_evap_flags_reset(void);

/* sys_state_crank_entry (037 f37_4EB6A): as sys_state_run_step, the ECU time limit set-up only while bit 0 of ecu_diag_mode_flags is clear (else x_E39E = 1),
   and x_E3C4 from c_t_efp only when flag_afterrun_req is set and x_E3C4 is still 0 */
void sys_state_crank_entry(void) /* 430069: 0x495DC; name inferred */
{
	hw_cc_ch5_ch7_disable_b();
	hw_relay_pin_clear();
	if ((uint8)(ecu_diag_mode_flags & 1) == 0) {
#if SW_GEN >= 430055
		x_E39E = mul_u16_sat(c_t_max_ecu, 100);
		if (c_t_mtc_isa_off == 0)
			isa_shutdown_state = 1;
		else
			x_E434 = c_t_mtc_isa_off;
#else
		x_E39E = f37_2DDA0(c_t_max_ecu, 100);
#endif
		dmtl_evap_flags_reset();
		hw_ign_mask_e7e8_load();
		if (flag_afterrun_req && x_E3C4 == 0)
			x_E3C4 = c_t_efp;
	} else
		x_E39E = 1;
	x_E2D6 = 0;
	x_E2F4 = 0;
	v_40852 = 0;
	b_FD34_7 = 0;
	b_FD34_6 = 0;
}

void sys_state_run_step(void) /* 430069: 0x496AC; name inferred */
{
	hw_cc_ch5_ch7_disable_b();
	hw_relay_pin_clear();
#if SW_GEN >= 430055
	x_E39E = mul_u16_sat(c_t_max_ecu, 100);
	if (c_t_mtc_isa_off == 0)
		isa_shutdown_state = 1;
	else
		x_E434 = c_t_mtc_isa_off;
#else
	x_E39E = f37_2DDA0(c_t_max_ecu, 100);
#endif
	dmtl_evap_flags_reset();
	hw_ign_mask_e7e8_load();
	task_ring_push_17();
	x_E3C4 = c_t_efp;
	x_E2D6 = 0;
	x_E2F4 = 0;
	v_40852 = 0;
	b_FD34_7 = 0;
	b_FD34_6 = 0;
}

void sys_state_crank_warmup(void) /* 430069: 0x49700; name inferred */
{
#if SW_GEN >= 430056
	uint16 r;
#endif

	ecu_diag_mode_flags &= 0xF7;
	v_41FE8++;
	crk_diag();
	warmup_enrich();
#if SW_GEN >= 430056
	r = tab_dmap_bb_u16(DTAB_64E6, vb, tco);
	t_tooth_max = r;
	{
		uint16 q = r;

		x_u32_E582 = (uint32)q * 20;
	}
	x_E586 = r >> 13;
	lv_ebr_det_act = 1;
#elif SW_GEN >= 430055
	t_tooth_max = c55_708C0;
	x_u32_E582 = (uint32)t_tooth_max * 20;
	x_E586 = c55_708C0 >> 13;
#else
	t_tooth_max = c37_7085C;
	x_u32_E582 = (uint32)t_tooth_max * 20;
	x_E586 = c37_7085C >> 13;
#endif
}

void sys_state_hw_reinit(void) /* 430069: 0x49752; name inferred */
{
	hw_cc_ch5_ch7_disable_b();
	hw_relay_pin_clear();
	warm_reinit();
	task_ring_push_17();
	x_E3C4 = c_t_efp;
	hw_cc_ch5_ch7_disable_a();
}

/* sys_state_crank_reinit (037 0x4ECBE): sys_state_hw_reinit with the crank diagnosis (crk_diag) before the last step. 430069 then, with
 * lv_ebr_det_act and b_FD7C_7, reloads the sync state: ctr_t_sync_lock = c_t_sync_lock, ctr_t_es_sync_max = c_t_es_sync_max, and while
 * ctr_t_sync_lock > 0 the sync-lock tooth count (crk_vld_teeth, ecu_diag_mode_flags bit 6) as in crk_diag; v_40158 counts up and sticks at 0xFF. */
extern const uint8 c_t_sync_lock; /* 430069: 0x70CC2 */
void sys_state_crank_reinit(void) /* 430069: 0x49770; name inferred */
{
	hw_cc_ch5_ch7_disable_b();
	hw_relay_pin_clear();
	warm_reinit();
	task_ring_push_17();
	x_E3C4 = c_t_efp;
	crk_diag();
	hw_cc_ch5_ch7_disable_a();
#if SW_GEN >= 430056
	if (lv_ebr_det_act && b_FD7C_7) {
		ctr_t_sync_lock = c_t_sync_lock;
		ctr_t_es_sync_max = c_t_es_sync_max;
		if (ctr_t_sync_lock > 0) {
			crk_vld_teeth = c_crk_vld_tooth_sync_lock;
			ecu_diag_mode_flags |= 0x40;
		}
		v_40158++;
		if (v_40158 < 1)
			v_40158 = 0xFF;
	}
#endif
}

/* sys_state_start_defaults (037 0x4ECE0): start values: x_E3C4 = c_t_efp, both banks' vls_down_scg_diag_cnt..vls_up_scg_diag_cnt cleared, t_tooth_max = 6250
   with x_E582 = 20 * t_tooth_max (32 bits) and x_E586 = 0 (the same three words sys_state_crank_warmup sets from its map). */
void sys_state_start_defaults(void) /* 430069: 0x497D2; name inferred */
{
	x_E3C4 = c_t_efp;
	BANK_B(0).vls_up_ol_diag_cnt = 0;
	BANK_B(0).vls_up_scg_diag_cnt = 0;
	BANK_B(0).vls_down_scg_diag_cnt = 0;
	BANK_B(1).vls_up_ol_diag_cnt = 0;
	BANK_B(1).vls_up_scg_diag_cnt = 0;
	BANK_B(1).vls_down_scg_diag_cnt = 0;
	t_tooth_max = 0x186A;
	x_u32_E582 = 20 * (uint32)t_tooth_max;
	x_E586 = 0;
}


/* sys_state_afterrun_enter (037 0x4ED24): the fixed steps, x_E39E = mul_u16_sat(c_t_max_ecu, 100), (430069: isa_shutdown_state = 1 when
   c_t_mtc_isa_off is 0, else x_E434 = c_t_mtc_isa_off), three more steps and warm_reinit, then xb_E2D6, xb_E2F4, v_40852,
   b_FD34_7 and b_FD34_6 cleared; 430069 then reloads the sync state as sys_state_crank_reinit does. */
void sys_state_afterrun_enter(void) /* 430069: 0x49816; name inferred */
{
	hw_cc_ch5_ch7_disable_b();
	hw_relay_pin_clear();
	task_ring_push_17();
#if SW_GEN >= 430055
	x_E39E = mul_u16_sat(c_t_max_ecu, 100);
#else
	x_E39E = f37_2DDA0(c_t_max_ecu, 100);
#endif
#if SW_GEN >= 430055
	if (c_t_mtc_isa_off == 0)
		isa_shutdown_state = 1;
	else
		x_E434 = c_t_mtc_isa_off;
#endif
	dmtl_evap_flags_reset();
	hw_ign_mask_e7e8_load();
	warm_reinit();
	xb_E2D6 = 0;
	xb_E2F4 = 0;
	v_40852 = 0;
	b_FD34_7 = 0;
	b_FD34_6 = 0;
#if SW_GEN >= 430056
	if (lv_ebr_det_act && b_FD7C_7) {
		ctr_t_sync_lock = c_t_sync_lock;
		ctr_t_es_sync_max = c_t_es_sync_max;
		if (ctr_t_sync_lock > 0) {
			crk_vld_teeth = c_crk_vld_tooth_sync_lock;
			ecu_diag_mode_flags |= 0x40;
		}
		v_40158++;
		if (v_40158 < 1)
			v_40158 = 0xFF;
	}
#endif
}

/* sys_state_afterrun_exit (037 0x4EDC4): leave the state sys_state_main_relay_on enters: clear x_E39E, v_400FD and bit 3 of v_401AF (flag_afterrun_req,
 * and flag_afterrun_out unless flag_ds2_relay_ovr, follow its being 0), then x_EFC8, fco, v_4070C; unless bit 0 of ecu_diag_mode_flags,
 * x_E3C4 = c_t_efp_prev, bit 0 of v_401AF likewise, and with b_FDBA_10 fault FLT_074 marked tested and confirmed.
 * 430069 also clears lv_eng_stop, isa_shutdown_state and x_E434 at the end. */
extern const uint8 c_t_efp_prev; /* 430069: 0x70C94 */
extern void fmon_confirm(struct fmon *o, const struct t22w *t);
void sys_state_afterrun_exit(void) /* 430069: 0x4994C; name inferred */
{
	x_E39E = 0;
	v_400FD = 0;
	v_401AF &= 0xF7;
	if (v_401AF == 0) {
		flag_afterrun_req = 1;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 1;
	} else {
		flag_afterrun_req = 0;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 0;
	}
	x_EFC8 = 0;
	fco = 0;
	v_4070C = 0;
	if (!(uint8)(ecu_diag_mode_flags & 1)) {
		x_E3C4 = c_t_efp_prev;
		v_401AF &= 0xFE;
		if (v_401AF == 0) {
			flag_afterrun_req = 1;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 1;
		} else {
			flag_afterrun_req = 0;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 0;
		}
		if (b_FDBA_10) {
			FMON(FLT_074).st |= FMON_ST_TESTED;
			fmon_confirm(FMON_REC(FLT_074), c_6D08E + FLT_074);
		}
	}
	hw_cc_ch5_ch7_disable_a();
#if SW_GEN >= 430055
	lv_eng_stop = 0;
	isa_shutdown_state = 0;
	x_E434 = 0;
#endif
}

/* sys_state_afterrun_clear (037 0x4ED5E): x_E3C4 = 0 and bit 0 of v_401AF cleared (flag_afterrun_req, and flag_afterrun_out unless flag_ds2_relay_ovr,
   follow its being 0), the FLT_074 confirmation while b_FDBA_10, then the base value t_tooth_max with
   x_E582 = t_tooth_max * 20 (32 bits) and x_E586 = t_tooth_max >> 13: from the vb/tco map when lv_ebr_det_act (430069 only,
   as sys_state_crank_warmup), otherwise the constant c_t_tooth_max (430037 c37_7085C). */
#if SW_GEN >= 430055
#define C_E580_BASE c_t_tooth_max
#else
#define C_E580_BASE c37_7085C
#endif
void sys_state_afterrun_clear(void) /* 430069: 0x498A6; name inferred */
{
#if SW_GEN >= 430056
	uint16 r;
#endif

	x_E3C4 = 0;
	v_401AF &= 0xFE;
	if (v_401AF == 0) {
		flag_afterrun_req = 1;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 1;
	} else {
		flag_afterrun_req = 0;
		if (!flag_ds2_relay_ovr)
			flag_afterrun_out = 0;
	}
	if (b_FDBA_10) {
		FMON(FLT_074).st |= FMON_ST_TESTED;
		fmon_confirm(FMON_REC(FLT_074), c_6D08E + FLT_074);
	}
#if SW_GEN >= 430056
	if (lv_ebr_det_act) {
		r = tab_dmap_bb_u16(DTAB_64E6, vb, tco);
		t_tooth_max = r;
		{
			uint16 q = r;

			x_u32_E582 = (uint32)q * 20;
		}
		x_E586 = r >> 13;
	} else
#endif
	{
		t_tooth_max = C_E580_BASE;
		x_u32_E582 = (uint32)t_tooth_max * 20;
		x_E586 = C_E580_BASE >> 13;
	}
}
#undef C_E580_BASE

void sys_state_vb_gate_check(void) /* 430069: 0x499D8; name inferred */
{
	crk_diag();
	if (vb_adc_raw < c_vb_min_sync)
		ecu_diag_mode_flags |= 8;
	else
		ecu_diag_mode_flags &= 0xF7;
	if (b_FD7A_5) {
		x_E3C4 = 0;
		v_401AF &= 0xFE;
		if (v_401AF == 0) {
			flag_afterrun_req = 1;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 1;
		} else {
			flag_afterrun_req = 0;
			if (!flag_ds2_relay_ovr)
				flag_afterrun_out = 0;
		}
	}
}

/* sys_ee_fault_flags_update: with b_FD26_2..4 set and lv_req_pwl_dmtl clear: sys_ee_fault_flags bits 7..9 follow b_FD26_5..7, fault 74 reported
   (fmon_report_ee); in DME states 2 and 3 (i_F8F8) the shutdown: final writes, interrupts on, the FDCA word to
   page 0, then 0x753 T1 ticks and the wait for b_FD78_14 serving the watchdog, then a software reset.
   Otherwise b_FD84_5 is set. x_E39E = 1 at the end. The goto gives stock's layout: the else block sits
   between the T1 wait and the b_FD78_14 wait. */
extern uint8 ee_store_critical_recs(uint8 a);
extern void fault_rec_startup_clear(void), periph_reinit(void), immo_flash_record_program(void), flash_cal_ident_verify_write(void), hw_t4_start_and_maf_read(void);
extern uint8 ee_store_all_records(uint8 mode);
#if SW_GEN >= 430066
extern void fmem_immo_codeword_program(void);
#endif
extern uint16 i_F8E8;
extern bit b_FD6C_7, b_FD6C_9, b_FDC8_5, b_FDCA_5;
extern volatile bit P6_FFCC_6, PSW_FF10_11;
void sys_ee_fault_flags_update(void) /* 430069: 0x582DE; name inferred */
{
	uint16 t;

	if (b_FD26_4 && b_FD26_3 && b_FD26_2 && !lv_req_pwl_dmtl) {
		if (b_FD26_2) {
			if (!b_FD26_5)
				sys_ee_fault_flags &= 0xFF7F;
			else
				sys_ee_fault_flags |= 0x0080;
		}
		if (b_FD26_4) {
			if (!b_FD26_7)
				sys_ee_fault_flags &= 0xFEFF;
			else
				sys_ee_fault_flags |= 0x0100;
		}
		if (b_FD26_3) {
			if (!b_FD26_6)
				sys_ee_fault_flags &= 0xFDFF;
			else
				sys_ee_fault_flags |= 0x0200;
		}
		fmon_report_ee(0x0380);
		b_FDBA_10 = fmon_fault_active;
		if (FMON(FLT_074).st & FMON_ST_TESTED)
			FLT_CLR(fault_bits_1, FLT_074);
		ds2_i_f8f8_state_step();
		if (i_F8F8 == 2 || i_F8F8 == 3) {
			fault_rec_startup_clear();
			if (b_FD1A_12) {
				ee_store_critical_recs(6);
				x_E7D8 = 0;
				x_E7DB = 0xFF;
				x_E7D9 = 0;
				x_E7DC = 0xFF;
				x_E7DA = 0x55;
				ee_store_all_records(6);
			}
			periph_reinit();
			b_FDD8_6 = 0;
			if (!b_FD6C_9)
				P6_FFCC_6 = 1;
			i_F8E8 = T1_FE52 - 0x0753;
			if (b_FD1A_12)
				immo_flash_record_program();
#if SW_GEN >= 430055   /* 430037: no fmem_immo_codeword_program call */
			fmem_immo_codeword_program();
#endif
			flash_cal_ident_verify_write();
			x_E7DF = 0;
			x_E7E0 = 0;
			x_E7E1 = 0;
			x_E7E2 = 0;
			x_E7E3 = 0;
			x_E7E4 = 0;
			x_E7E5 = 0;
			x_E7E6 = 0;
			x_E7E7 = 0;
			PSW_FF10_11 = 1;
			hw_t4_start_and_maf_read();
			b_FDC8_5 = 0;
			if (!b_FD6C_7)
				b_FDCA_5 = 0;
			_atomic(3);
			fv_80000 = hw_port_shadow_fdca;
			t = T1_FE52;
			while ((uint16)(T1_FE52 - t) <= 0x0753) {
				WDTCON_FFAE = 0xEA01;
				_srvwdt();
			}
		} else {
			b_FD84_5 = 1;
			goto out;
		}
		while (b_FD78_14) {
			WDTCON_FFAE = 0xEA01;
			_srvwdt();
		}
		_srst();
	}
out:
	x_E39E = 1;
}

void sys_io_diag_init(void) /* 430069: 0x5E772; name inferred */
{
	b_FD82_9 = 0;
	i_FDE2 = 0;
	i_FDE0 = 0;
	i_FDE4 = 0;
	i_FDE6 = 0xFFFF;
	x_E62A = 0xFFFF;
	x_E62C = 0xFFFF;
	i_FC22 = 0x96;
}

/* sys_prog_startup_main: program start-up after the boot hand-over (037 twin f37_58A6E). Runs the init chain of the modules,
   then sets IEN. hw_ram_mirror_pair_a / hw_ram_mirror_pair_b report in USR0 whether hw_ram_mirror_zero_all must run. The two A/D results x_E528 / x_E520
   (top 8 of 10 bits) set the supply-voltage flags b_FD78_8/9 (low) and flag_vb_low_supply (high) against the constants, or
   against 9 and 14 with ecu_diag_mode_flags bit 0. It then waits for the first A/D tick (b_FD84_9, set by the T4 ISR),
   puts code 0 in the trace ring and derives main_loop_tick from the watchdog count.
   Twin evidence for 037: in both link orders it sits right after crc16_table_update and in front of hw_t4_start_and_maf_read /
   f37_58C52 (the code-map pair), both start with calls to the can_clear_phase_check pair (f37_582BE) and the BUSCON4 set-up
   under b_FD06_6, and the 037 body has the same calls in the same order (the 22 shared ones by name), the same
   USR0 tests, the same flag and trace-ring code and the same watchdog division. 037 does not copy c_crk_vld_tooth /
   c_nr_cam_1_edge_ebr_det / c_nr_cam_1_cam_2_ebr_det and does not call fmon_crank_flag_sync / ee_cal_cb5_latch. The ecu_diag_mode_flags test is a byte AND, spelled with the
   (uint8) cast as in diag_timers_floor_if_ok. */
extern uint16 x_E7F0, x_E7F2;
extern volatile uint16 BUSCON4_FF1A, WDT_FEAE;
extern volatile bit PSW_FF10_6;
extern void can_clear_phase_check(void), sys_chain_comm_init(void), port_init(void), sfr_t1_t8_start(void), saf_lookup(void), maf_adc_read(void), ssc_init(void), sfr_ssc_irq_init(void), hw_cc16_stop_reload(void), sys_io_diag_init(void), hw_pec2_pec3_spi_init(void), t4_start(void), hw_ram_mirror_zero_all(void), func_mon_run(void), ee_startup_restore_all(void), sfr_cc30_p76_arm(uint16 n), sfr_cc22_p86_init(void), hw_p7_io_and_cc_init(void), sfr_cc28_p74_reset(void), fmon_crank_flag_sync(void), ee_cal_cb5_latch(void), ram_mirror_u16_store(uint16 *a, uint16 *b, uint16 k);
extern bit hw_ram_mirror_pair_a(void), hw_ram_mirror_pair_b(void), ram_mirror_u16_mismatch(uint16 *a, uint16 *b);
void sys_prog_startup_main(void) /* 430069: 0x6366A; name inferred */
{
	can_clear_phase_check();
	if (!(i_F8DC & 0x4000)) {
		if (!b_FD06_6)
			_bfld(BUSCON4_FF1A, 0xFFFF, 0x0648);
		sys_chain_comm_init();
	}
	port_init();
	hw_relay_pin_config();
	sfr_t1_t8_start();
	saf_lookup();
	maf_adc_read();
	ssc_init();
	sfr_ssc_irq_init();
	hw_cc16_stop_reload();
	xp0_status_latch_clear();
	sys_io_diag_init();
	hw_pec2_pec3_spi_init();
	xp0_isr_frame_check();
	t4_start();
	PSW_FF10_11 = 1;
	if (hw_ram_mirror_pair_a() || hw_ram_mirror_pair_b())
		hw_ram_mirror_zero_all();
	func_mon_run();
	timer_irq_init();
#if SW_GEN >= 430056
	crk_vld_teeth = c_crk_vld_tooth;
	v_40156 = c_nr_cam_1_edge_ebr_det;
	i_FBE0 = c_nr_cam_1_cam_2_ebr_det;
#endif
	ecu_sys_state = 5;
	hw_digital_inputs_debounce();
	ee_startup_restore_all();
	hw_capcom_pwm_init();
	x_E4B6 = 0xA000;
	i_FBA4 = 0xFF;
	hw_ign_capcom_all_off();
	if (ram_mirror_u16_mismatch(&x_E7F0, &x_E7F2)) {
		ram_mirror_u16_store(&x_E7F0, &x_E7F2, 0x56A9);
		hw_ign_mask_e7e8_load();
	}
	hw_cc_ch5_ch7_disable_a();
	sfr_cc30_p76_arm(4);
	sfr_cc22_p86_init();
	hw_p7_io_and_cc_init();
	sfr_cc28_p74_reset();
	if (!(i_F8DC & 0x4000)) {
		diag_session_dispatch(0);
		b_FDF0_12 = 1;
		b_FDF0_11 = 1;
	}
	vb_adc_raw = (x_E528 & 0x03FF) >> 2;
	igk_adc_raw = (x_E520 & 0x03FF) >> 2;
	if (!(uint8)(ecu_diag_mode_flags & 1)) {
		if (vb_adc_raw < c_vb_min_obd1 || igk_adc_raw < c_vb_min_obd1)
			b_FD78_8 = 0;
		else
			b_FD78_8 = 1;
		if (vb_adc_raw < c_vb_min_obd2 || igk_adc_raw < c_vb_min_obd2)
			b_FD78_9 = 0;
		else
			b_FD78_9 = 1;
		if (vb_adc_raw > c_vb_min_jump || igk_adc_raw > c_vb_min_jump)
			flag_vb_low_supply = 1;
		else
			flag_vb_low_supply = 0;
	} else {
		if (vb_adc_raw < 9 || igk_adc_raw < 9) {
			b_FD78_8 = 0;
			b_FD78_9 = 0;
		} else {
			b_FD78_8 = 1;
			b_FD78_9 = 1;
		}
		if (vb_adc_raw > 14 || igk_adc_raw > 14)
			flag_vb_low_supply = 1;
		else
			flag_vb_low_supply = 0;
	}
	flag_igk_on = 1;
	sched_timers_init();
	b_FD84_9 = 0;
	while (!b_FD84_9)
		;
#if SW_GEN >= 430055
	fmon_crank_flag_sync();
	ee_cal_cb5_latch();
#endif
	task_q_hi_buf[task_q_hi_wr] = 0;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
	main_loop_tick = (uint16)(WDT_FEAE - 0x9200) / 0x03A9 >> 1;
	task_dispatcher_loop();
}
