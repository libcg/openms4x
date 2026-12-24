/* protos.h - prototypes of functions declared identically across modules, grouped by defining module.
 * A function whose prototype differs between modules is declared locally. */
#ifndef PROTOS_H
#define PROTOS_H

/* ---- can_msg_service.c ---- */
extern uint8 msg_service_fsm(uint8 *q);
extern uint8 can_obj_config(uint8 *p);

/* ---- can_objects.c ---- */
extern uint8 can_obj_load(uint8 *p);

/* ---- can.c ---- */
extern uint8 can_ch_tx_service(uint8 n);
extern void can_cyl_data_select(void);
extern void can_comm_cmd_dispatch(uint8 *q);
extern void can_reinit(void);
extern void can_init(void);
extern void can_enter_init(uint8 *p);
extern uint8 can_busoff_check(uint8 *p);
extern uint8 can_slot_prio_claim(uint16 *q);
extern uint8 can_slot_desc_fetch(uint8 *p);
extern uint8 can_msg_entry_tx_load(uint8 *p);
extern uint8 can_msg_buf_enqueue(uint8 *p);
extern void can_v4200e_state_init(void);
extern void can_v4287c_proto_fsm(uint8 *m);
extern void can_v41bb8_buf_clear(void);
extern void can_v41b74_msg_send(void);

/* ---- dmtl.c ---- */
extern void dmtl_lam_diff_snapshot(void);
extern void dmtl_main(void);
extern void dmtl_eol_cp_test(void);
extern void dmtl_es_time_check(void);
extern void dmtl_timeout(void);
extern void dmtl_pump_flags_reset(void);

/* ---- ds2_diag.c ---- */
extern bit ds2_flag_fd2c9_get(void);
extern void ds2_bank0_flt028_031_clr(void);
extern void ds2_diag_state_reset(void);
extern void ds2_reply_rejected(void);
extern void ds2_reply_param_err(void);
extern void ds2_reply_ack(void);
extern void ds2_reply_busy(void);
extern void v40133_mask_clr(uint8 a);
extern void ds2_put_addr24(uint32 p, uint16 n);
extern void ds2_cmd_clear_e092_adapt(void);
extern void ds2_cmd_clear_v40154_adapt(void);
extern void ds2_cmd_clear_v40f5c_adapt(void);
extern bit ds2_lam_ch0_ready_check(void);
extern void ds2_flash_timer_start(void);
extern void fmon_mark_tested_slot(uint16 c);
extern void ds2_clr_fd66_45_v41b64(void);
extern bit ds2_check_fd2c7_fd6415(void);
extern void can_xef00_tx_init(void);
extern void ds2_i_f8f8_state_step(void);
extern void diag_session_fsm(uint8 *m);
extern void ds2_v4287a_proto_fsm(uint8 *m);
extern void ds2_node_table_reset(void);
extern void ds2_retry_ctr_inc_sat(uint8 *p);
extern void ds2_node_retry_step(void);
extern void ds2_can_buf_reset_cb(void);

/* ---- ds2_session_tx.c ---- */
extern void sess_tx_hold(void);
extern void sess_tx_stop(void);

/* ---- ee_records.c ---- */
extern void ee_tco_st_curve_init(void);
extern void ee_init20_init24_zero(void);
extern void ee_load_rec_v406b2(void);
extern void ee_load_cat_variant(void);
extern void ee_cp_fault_flag_set(uint8 m);
extern void ee_v41fe2_buf_clear(void);
extern void ee_load_rec_bfd9c(void);

/* ---- eeprom.c ---- */
extern void ee_read_word(void);
extern uint8 ee_u16_seq_check(uint16 *p, uint16 n);
extern void ee_cmd_write(uint16 a, uint16 w);
extern void ee_cmd_read(uint16 a);
extern void ee_cmd_ewen(void);
extern void ee_cmd_ewds(void);

/* ---- fault_memory.c ---- */
extern void fmem_v40588_buf_clear(void);
extern void fmem_bank_b_state_clear(void);
extern void fmon_report_ee(uint16 m);
extern void fmem_bank_b_flags_clear(void);
extern void fmem_bank_b_flags_reload(void);
extern void fmem_readiness_masks_init(void);
extern void fmem_clear(void);
extern void fmem_snapshot_mask_init(void);
extern void fmem_record_clear(uint8 k);
extern void fmon_capture_env(uint8 k);
extern uint8 fmem_env_slot_find(uint8 a);
extern void fmem_v4041a_clear(void);
extern void fmem_v40dac_state_clear(void);

/* ---- fault_monitor.c ---- */
extern void fmon_cycle_update(void);
extern void fmon_list_remove(uint8 *list, uint8 n, uint8 k);
extern void fmem_heal(void);
extern void fault_rec_startup_clear(void);

/* ---- fault_report.c ---- */
extern void fmon_report_tstinit(uint8 *a, const uint8 *b, uint16 c, uint16 d);
extern void fmon_report_notype(uint8 *p, const uint8 *c, uint16 a, uint16 b);
extern void dtc_clear_all(void);

/* ---- flash.c ---- */
extern uint16 flash_count_ff_words(const far_uint16 *p, uint16 n);
extern void flash_block_scan(uint8 *d, uint32 a, uint16 n);
extern void flash_tail_restore(void);

/* ---- fuel.c ---- */
extern void fuel_state_xe3fe_set5(void);
extern void dew_egy_fac_calc(void);
extern void tipr_syn_calc(void);
extern uint8 fuel_u8_seq_check(uint8 *p, uint8 n);
extern void fuel_v404c0_latch(void);
extern void fuel_trans_state_clear(void);
extern void tqi_mon(void);
extern void fcut_pattern(void);
extern uint16 ti_ad_add_update(uint16 a, uint16 b, uint16 c, uint16 *p);
extern void ti_ad_add_limit(uint16 *p, uint16 t);
extern void fuel_lam_trim_ramp_neutral(uint16 *p, uint16 k);

/* ---- hw_init.c ---- */
extern void hw_key_debounce_fsm(void);
extern void asc0_init(void);
extern uint16 hw_key_debounce_step(void);
extern void rpm_crank_vars_reset(void);
extern void rpm_crank_vars_reset_cb(void);
extern void opst_x_e13c_reset_max_b(void);
extern void wall_temp_avg_update(void);
extern void mil_conf_select(void);
extern void asc0_rx_restart(void);
extern void v40135_mask_set(uint16 n);
extern void cam_ex_diag_cyc_init(void);
extern void ds2_session_mode_reset(void);
extern void warm_reinit(void);
extern void lam_ch_e412_clear(uint16 n);
extern void lam_ch_ctrl_flags_init(void);
extern void lam_ch0_diag_state_reset(void);
extern void lam_ch1_diag_state_reset(void);
extern void lam_ch2_diag_state_reset(void);
extern void lam_ch3_diag_state_reset(void);
extern void tam_v404c1_latch(void);
extern void fmon_flt012_state_reset(void);
extern void fmon_flt086_088_clr(void);
extern void task_ring_push_17(void);
extern void can_v41162_max_update(void);
extern void hw_cam_vanos_vars_init(void);
extern void lam_bank_accum_init(void);
extern void adc_stop(void);
extern void timer_irq_init(void);
extern void xp0_isr_frame_check(void);
extern void xp0_frame_checksum_step(void);
extern void xp0_status_latch_clear(void);
extern void hw_capcom_pwm_init(void);
extern void hw_ign_capcom_all_off(void);
extern void hw_ign_mask_e7e8_load(void);
extern void hw_ign_capcom_ch_arm(uint16 k, uint16 v);
extern void hw_ign_capcom_ch_off(uint16 k);
extern void hw_cc16_stop(void);
extern void hw_cc_ch5_ch7_disable_a(void);
extern void hw_cc_ch5_ch7_disable_b(void);
extern void port_init(void);
extern void ssc_init(void);
extern void t4_stop(void);
extern void pwm_init(void);
extern void hw_cc_ccm5_ch2_stop(void);
extern void hw_relay_pin_clear(void);
extern void ram_mirror_u8_store(uint8 *a, uint8 *b, uint8 v);
extern void diag_session_dispatch(uint16 a);
extern void periph_reinit(void);
extern void hw_relay_pin_config(void);

/* ---- idle.c ---- */
extern bit idle_acr_state_0_or_5(void);
extern bit idle_acr_rpm_below_max(void);
extern bit idle_acr_rpm_and_stopped(void);
extern bit idle_acr_idle_stopped(void);
extern bit acr_cond_vs_fil(void);
extern bit idle_acr_rpm_timer_dec(void);
extern bit idle_acr_stopped_timer_dec(void);
extern bit idle_acr_diag_cond_check(void);
extern bit idle_acr_flag_timer_dec(void);
extern bit acr_cond_ivvt(void);
extern bit idle_acr_slot_bit2_check(uint8 *a, uint8 *b);
extern bit idle_acr_slot_bit3_check(uint8 *a, uint8 *b);
extern void acr_test_dispatch(void);
extern void isapwm_tps_cor(void);
extern void idle_n_sp_heat(void);

/* ---- ignition_aux.c ---- */
extern void ign_xe4bc_update(void);

/* ---- ignition.c ---- */
extern void ign_coil_v_check(void);
extern void iga_ch_mon(void);
extern void iga_tco_ch(void);
extern void fac_iga_ch_2_calc(void);
extern void iga_lgrd_ch(void);

/* ---- immobilizer_ee.c ---- */
extern uint8 immo_ee_write_b(uint16 a);

/* ---- immobilizer.c ---- */
extern void immo_stored_code_verify(void);
extern void immo_ee_read(void);
extern void immo_cutout_flags_update(void);
extern void immo_cc_rx_arm(void);
extern void immo_cc_rx_disable(void);

/* ---- init_copy.c ---- */
extern void init_obd_xe605_default(void);

/* ---- lambda_limits.c ---- */
extern uint16 lam_limit(uint16 a, uint16 b);

/* ---- lambda.c ---- */
extern void lam_mv_dif_cp_calc(uint16 a);
extern void lam_ti_update(uint16 a);
extern void lsh_down_cur_timer(void);
extern void lam_ctl_init(void);

/* ---- main_loop.c ---- */
extern void task_dispatcher_loop(void);

/* ---- obd_calid.c ---- */
extern void obd_mode9_calid_reply(void);

/* ---- obd_mon_bytes.c ---- */
extern void obd_pid_reply_mon_bytes(void);

/* ---- obd_pid01.c ---- */
extern void obd_pid01_monitor_status(void);

/* ---- obd_vin.c ---- */
extern void obd_mode9_vin_reply(void);

/* ---- obd.c ---- */
extern void obd_dtc_count(void);
extern bit obd_mask_has_multi_bits(uint8 m);
extern void obd_reply_prepend_byte(uint16 v);
extern void obd_m01_pid_supp_01_20(void);
extern void obd_m02_freeze_dtc(void);
extern void obd_pid_fuel_sys(uint16 a, uint16 b, uint16 c, uint16 d);
extern void obd_pid_reply_temp(uint8 a);
extern void obd_pid_reply_fuel_trim(uint16 a);
extern void obd_pid_reply_rpm(uint16 a);
extern void obd_pid_reply_speed(uint8 a);
extern void obd_pid_reply_ign_adv(uint8 a);
extern void obd_pid_reply_maf(uint16 a);
extern void obd_pid_reply_tps(uint16 a);
extern void obd_pid_reply_o2_present(void);
extern void obd_pid_o2_sensor(uint16 arg1, uint16 arg2);
extern void obd_m01_pid_supp_21_40(void);
extern void obd_m01_pid_supp_41_60(void);
extern void obd_m02_pid_supp_01_20(void);
extern void obd_m05_tid_supp_01_20(void);
extern void obd_m05_tid_supp_21_40(void);
extern void obd_m05_tid_supp_41_60(void);
extern void obd_m05_reply_bytes(uint8 a, uint8 b, uint8 c);
extern void obd_m05_reply_time_x5(uint16 a, uint16 b, uint16 c);
extern void obd_m05_reply_period_half(uint16 a, uint16 b, uint16 c);
extern void obd_m06_tid_supp_01_20(void);
extern void obd_m06_tid_supp_21_40(void);
extern void obd_m06_tid_supp_41_60(void);
extern void obd_m06_tid01_reply(void);
extern void obd_m06_tid02_reply(void);
extern void obd_m06_tid_cat_reply(void);
extern void obd_m06_tid03_reply(void);
extern void obd_m06_tid05_reply(void);
extern void obd_m09_inf_supp(void);
extern void obd_m09_vin_count(void);
extern void obd_m09_calid_count(void);

/* ---- pedal_diag.c ---- */
extern void pvs_diag(void);
extern void pedal_flt007_tco_latch(void);

/* ---- purge.c ---- */
extern void cp_fac_ramp(uint16 a);
extern uint16 cp_flow_scale_clamp(uint16 a);
extern void cp_lam_tra(uint16 a);
extern void cp_lam_cor(void);
extern void cp_adapt_state_clear(void);
extern void cp_lam_tra_limit(void);

/* ---- rom_check.c ---- */
extern void rom_crc_check(void);

/* ---- scheduler.c ---- */
extern void mon_l2_fd08_0_init(void);
extern void mon_l2_fd08_123_init(void);
extern void mon_l2_fd08_5_init(void);
extern void mon_l2_fd08_6_init(void);
extern void mon_l2_fd08_78_init(void);
extern void mon_l2_fault_flag_clear(void);
extern void mon_l2_tco_mirror_init(void);
extern void mon_l2_fd08_9_init(void);
extern void mon_l2_fd0a_9_init(void);
extern void mon_l2_fd0a_10_init(void);
extern void func_mon_run(void);
extern void mon_l2_v40079_zero_cb(void);
extern void task_queue_hi_push(uint8 task_id);
extern void task_queue_mid_push(uint8 task_id);
extern void task_queue_lo_push(uint8 task_id);
extern void sched_timers_init(void);

/* ---- secondary_air_curve.c ---- */
extern void sa_n_curve(void);

/* ---- secondary_air.c ---- */
extern void sa_diag_state_reset(void);
extern void sa_diag(void);
extern void sa_diag_timers(void);
extern void sa_pump_delay_arm(void);
extern void sa_tco_dif_check(void);

/* ---- sensors.c ---- */
extern void teg_dew_model(void);
extern void crk_sync_check(void);
extern uint16 temp_adc_sample(uint8 n);
extern void dist_min_calc(void);
extern void maf_diag(void);
extern void rough_road_detect(void);
extern void tia_plaus_diag(void);
extern void tco_plaus_diag(void);
extern void toil_diag(void);
extern void tco_diag_select(void);
extern void tco_raw_diag(void);
extern uint8 sens_signed_u8_scale_4_3(sint16 a);
extern void er_calc(void);
extern void t_dly_tco_calc(void);
extern void tco_ex_plaus_dly(void);
extern void sens_cyl_byte_copy_dispatch(uint16 a, uint16 b);

/* ---- speed_limits.c ---- */
extern void vs_max_toil_limit(void);
extern void n_max_limit(void);
extern void amt_ctr_mon(void);
extern void km_ctr_update(void);
extern void vs_filter(void);

/* ---- state_helpers.c ---- */
extern void obd_m09_cvn_count_reply(void);
extern void obd_m09_cvn_reply(void);

/* ---- throttle_adapt.c ---- */
extern void tps_ad_cond(void);
extern void tps_flagrec_update(void);
extern void thr_flt992a_9936_reload(void);

/* ---- throttle.c ---- */
extern void thr_x_e06e_vars_init(void);
extern void tps_dif_diag_reset(void);
extern void tps_dif_diag_init(void);
extern void pvs_err_check(void);
extern void tps_calc(void);
extern void thr_fd14_flags_init(void);
extern void pvs_bls_plaus(void);
extern bit eol_test_cond(void);
extern void fmon_v41246_flag_sync(void);
extern void thr_clr_fd5e11_v404ab(void);
extern bit mon_l2_ctr_inc_check(uint8 *a, uint8 *b, uint16 c, uint16 d);
extern void mon_l2_ctr_dec_check(uint8 *a, uint8 *b);

/* ---- util.c ---- */
extern void diag_timers_floor_2(void);
extern uint16 ccp_bus_window_set(uint32 x);
extern void ccp_bus_window_default(void);
extern uint32 ccp_bus_window_get(uint32 x);
extern bit flt_env_box_contains(uint8 *a, uint8 *b);

/* ---- vanos.c ---- */
extern void vanos_nmax_flags_update(void);
extern void vo_cor_calc(void);
extern void vanos_xe470_scale_calc(void);
extern void vls_ini_check(uint8 *p);
extern void ch_timers_reset(void);
extern void ch_time_calc(void);
extern void ch_2_timer_reset(void);

/* ---- external / assembly ---- */
extern uint8 scale_centered_u8(uint8 a, uint8 f); /* asm/helpers_misc.s */
extern uint32 immo_code_next(uint32 x, uint16 k); /* asm/immo_code.s */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);
extern uint8 tab_map_u8_idx(uint32 p);
extern uint16 tab_dmap_ww_u16(const uint16 *t, uint16 x, uint16 y);
extern uint8 tab_dmap_bb_u8(uint16 t, uint16 x, uint16 y);
extern uint16 tab_dmap_wb_u16(uint16 m, uint16 a, uint8 b);
extern uint16 tab_dcurve_w_u16(uint16 a, uint16 b);
extern uint16 tab_dmap_bb_u16(uint16 t, uint16 x, uint16 y);
extern uint8 tab_dmap_wb_u8(const uint8 *t, uint16 x, uint16 y);
extern uint8 tab_dcurve_w_u8(const uint8 *t, uint16 x);
extern uint8 tab_dmap_ww_u8(const uint8 *t, uint16 x, uint16 y);
extern uint16 tab_dcurve_b_u16_idx(const uint8 *t, uint16 x);
extern sint32 add_s32_sat(sint32 a, sint32 b);
extern sint8 add_s8_sat(uint8 a, sint8 b);
extern uint16 add_u16_s16_sat(uint16 a, sint16 b);
extern uint8 add_u8_s16_sat(uint16 a, sint16 b);
extern uint16 add_u16_sat(uint16 a, uint16 b);
extern uint16 lerp_u16(uint16 a, uint16 b, uint16 c);
extern uint16 lerp_s16(uint16 a, uint16 b, uint16 c);
extern uint32 lerp_u16_q16(uint32 a, uint16 b, uint16 c);
extern sint16 div_frac_s16_sat(uint16 a, uint16 b);
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern uint8 div_frac_u8_sat(uint16 a, uint16 b);
extern uint16 div_u32_u16_sat(uint32 a, uint16 b);
extern uint16 muldiv_s16_sat(uint16 a, uint16 b, uint16 c);
extern uint32 mul_u32_u16_sat(uint32 a, uint16 b);
extern sint32 mul_s32_u16_sat(sint32 x, uint16 n);
extern uint16 mul_u16_shr11_sat(uint16 a, uint16 b);
extern uint16 mul_ss16_shr5_sat(uint16 a, sint16 b);
extern uint16 mul_u16_shr8_sat(uint16 a, uint16 b);
extern uint16 mulfrac_u16(uint16 a, uint16 b);
extern uint16 mul_u16_sat(uint16 a, uint16 b);
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr12_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr8_sat_b(uint16 a, uint16 b);
extern uint8 mul_hi_shr7_u8(uint16 v, uint16 n);
extern uint16 mul_u16_shr9_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shrn_sat(uint16 a, uint16 b, uint16 sh);
extern uint32 shr_u32(uint32 a, uint16 n);
extern sint16 sat_s32_s16(sint32 x);
extern uint16 shr_u32_u16_sat(uint16 lo, uint16 hi, uint16 n);
extern uint8 sat_u16_u8(uint16 a);
extern uint32 shl_u32(uint32 x, uint16 n);
extern uint16 sub_s16_sat(uint16 a, uint16 b);
extern uint16 absdiff_u16(uint16 a, uint16 b);
extern sint8 sub_s8_sat(uint8 a, uint8 b);
extern uint8 absdiff_s16(uint16 a, uint16 b);
extern void pwm_set_period_duty(uint16 *period, uint16 *duty, uint16 p, uint16 d); /* asm/pwm_update.s */


/* Shared prototypes consolidated from module translation units */
extern uint8 can_obj_pack_and_send(uint16 p, uint16 idx, uint16 cnt);
extern uint8 can_request(uint8 *m);
extern void can_xef00_ctrl_init(void);
extern uint8 can_xef10_slot_read(uint8 n);
extern uint32 cap_time32_t8(volatile uint16 *t);
extern uint16 clamp_u16(uint16 x, uint16 lo, uint16 hi);
extern uint16 clamp_u16_bounds(uint16 x, uint16 lo, uint16 hi);
extern uint8 ee_write_block(uint16 a, uint16 b, uint16 c);
extern void f_22264(void);
extern void f_2D4A6(void);
extern void f_50002(uint32 tab, uint16 x);
extern void f_50060(uint32 tab, uint16 x);
extern void f_50114(uint32 tab, uint16 x);
extern uint16 f_5022A(uint32 tab);
extern uint8 f_50262(uint32 tab);
extern void f_50462(uint32 tab, uint16 x);
extern sint32 f_510EC(sint32 a, sint32 b);
extern uint8 f_51174(uint8 a, uint8 b);
extern uint16 f_511B6(uint16 a, uint16 b, uint16 c);
extern uint32 f_51250(uint32 a, uint16 b, uint16 f);
extern sint16 f_51516(uint16 a, sint16 b, uint16 c);
extern uint8 f_518F6(uint8 a, uint8 b);
extern uint16 f_51962(uint16 a, uint16 b);
extern uint8 f_51BC4(uint8 a, uint8 b);
extern uint16 f_51BD0(uint16 a, uint16 b);
extern void f_5844A(void);
extern void f_5E646(void);
extern void f_62FAE(void);
extern void hw_digital_inputs_debounce(void);
extern void lam_bank_accum_zero(void);
extern void lam_ch_cal_limit_load(uint16 n);
extern uint8 lerp_u8_q5(uint16 a, uint16 b, sint16 f);
extern uint8 lsh_duty_calc(void);
extern uint8 lsh_duty_vb_scale(uint8 a);
extern sint16 mul_s16_q15_sat(sint16 a, uint16 b);
extern sint8 mul_s16_shr8_s8(sint16 a, uint16 b);
extern sint32 mul_s16_u16_s32(sint16 a, uint16 b);
extern uint8 mul_u16_shr8(uint16 a, uint16 b);
extern void n_424EC(void);
extern void n_425D2(uint8 *p);
extern void pedal_etc_predrive_diag(void);
extern uint16 slew_u16(uint16 rate, uint16 v, uint16 d);
extern sint16 sub_s16_sat_lo(sint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint32 sub_u32_sat(uint32 a, uint32 b);
extern void sw_reset_counted(uint8 v);
extern void tab_axis_y_u16_idx(uint32 p, uint16 v);
extern void vanos_ti_as_timer_init(void);
extern uint32 add_u32_sat(uint32 a, uint32 b);
extern uint16 f37_2DDA0(uint16 a, uint16 b);
extern void f_2B46E(uint8 *a, const uint8 *b);
extern sint16 f_50454(uint32 tab);
extern uint16 f_51184(uint16 a, uint16 b);
extern sint16 f_51308(sint16 a, uint16 b);
extern uint8 f_51434(uint16 a, uint16 b);
extern uint16 f_51822(uint16 a, uint16 b);
extern uint16 f_51838(uint16 a, uint16 b);
extern uint16 f_51900(uint16 a, uint16 b);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern uint16 f_51BFE(uint16 a, uint16 b);
extern void flash_rom_call_4arg(huge_uint16 *dst, uint16 *src, uint16 n);
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern uint16 boot_frame_cks(uint8 *p, sint16 n);
extern uint8 boot_rx_byte(void);
extern uint8 boot_rx_frame(void);
#endif
