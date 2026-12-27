# MS43 Z3 EU4 (430069) code area: link order.  Shared memory map, pins and ROM check fixups: link/ms43.ld;
# statement reference: tools/ms43_ld.py.  Objects are named, never addressed: each one follows the one before it.

include ms43.ld

# ROM check ranges of the program (link/ms43.ld `fixup`; the boot sector's are in link/boot.ld): start and end of the objects that bound each checked range
symbol __prg0_start start tq_limit_init_step
symbol __prg0_end end ds2_cmd_reset_ack -1
symbol __prg1_start start v40135_mask_set
symbol __prg1_end end abs_s16_to_u16 -1
symbol __prg2_start start sys_startup_module_init
symbol __prg2_end end rt_ldivu -1
symbol __prg3_start start ee_load_rec_v410da
symbol __prg3_end end flash_scan_erased_flags -1
symbol __prg4_start start pc_50000
symbol __prg4_end end isr_cc22_port_latch -1
symbol __prg5_start start task_queue_hi_push
symbol __prg5_end end f_6EE00 -1
symbol __mon0_start start pc_50000
symbol __mon0_end end mon_l2_load_limit_step
symbol __mon1_start start pc_6E876
symbol __mon1_end end pc_6E876
symbol romchk_seed_prog start pc_6FFB6
symbol __prog_part_num start pc_6FE80
symbol __prog_hw_ident start pc_6FEAA
symbol __prog_sw_num start pc_6FFCC

# Link order
# ---- boot sector 0x00000-0x0FFFF
include boot.ld

# ---- segment 1
tq_limit.c tq_limit_init_step
ee_records.c ee_load_limit_calc ee_tco_st_curve_init ee_load_rec_xe092 ee_store_rec_xe092
util.c asr_scc_state_init sys_e044_filter_init
throttle.c thr_x_e06e_vars_init thr_ecfpwm_ramp_step
ee_records.c ee_load_tco_term_calc
state_helpers.c cb_clear_tqi_limit_timer
obd.c iso9141_tx_fsm task_queue_hi_push_iso
hw_init.c hw_key_debounce_fsm asc0_init
obd.c iso9141_state_reset
hw_init.c obd_tx_start
hw_init.c hw_key_debounce_step
safety_mon_l2.c mon_l2_torque_check
asm/helpers_misc.s add_sat_u8_flag
util.c dec_u8_sat
throttle.c tps_dif_diag_reset tps_dif_diag_init
pedal_diag.c thr_pos_plaus_diag thr_safety_fault_diag
state_helpers.c cb_reset_mtc_ctl_1_error
state_helpers.c cb_reset_mtc_ctl_2_error cb_reset_mtc_ctl_3_error_timer
throttle_pid.c thr_pid_pwm_step
hw_init.c rpm_crank_vars_reset rpm_crank_vars_reset_cb
sensors.c engine_speed_calc sens_period_to_rpm_calc
throttle.c pvs_err_check
pedal_diag.c pedal_stuck_limit_diag
pedal_diag.c pedal_adc_read_and_limp
pedal_diag.c pedal_supply_plaus_diag
pedal_diag.c pvs_diag
util.c pvs_diag_state_init
ee_records.c ee_load_pvs_h_r_flags ee_store_pvs_h_r_flags
init_copy.c init_sa_bank1_defaults
init_copy.c init_sa_bank2_defaults
flag_bits.c flag_clear_v_ref_1_error
bit_leaves.c cb_clear_v_ref_2_error
bit_leaves.c cb_clr_fd10_8_fd0e_15
bit_leaves.c cb_noop_1386e
bit_leaves.c cb_noop_13870
bit_leaves.c cb_clear_sa_diag_start
secondary_air.c sa_diag_flow_fsm
ds2_diag.c ds2_is_idle
secondary_air.c sa_diag_state_reset sa_noop_cb_0 sa_noop_cb_1 sa_noop_cb_2 sa_noop_cb_3 sa_noop_cb_4 sa_noop_cb_5
secondary_air.c sa_signal_minmax_track
secondary_air.c sa_diag_abort_cleanup
obd.c obd_frame_rx_dispatch
obd.c obd_dtc_count obd_mask_has_multi_bits
obd.c obd_reply_prepend_byte
obd.c obd_service_dispatch
obd.c obd_m01_pid_supp_01_20
obd_pid01.c obd_pid01_monitor_status
obd.c obd_m02_freeze_dtc
obd.c obd_pid_fuel_sys
obd.c obd_pid_reply_u8
obd.c obd_pid_reply_temp obd_pid_reply_fuel_trim obd_pid_reply_rpm
obd.c obd_pid_reply_speed
obd.c obd_pid_reply_ign_adv obd_pid_reply_maf obd_pid_reply_tps
obd.c obd_pid_reply_air_stat obd_pid_reply_o2_present
obd.c obd_pid_o2_sensor
init_copy.c init_obd_xe605_default
obd_mon_bytes.c obd_pid_reply_mon_bytes
obd.c obd_m01_pid_supp_21_40
obd.c obd_m01_pid_supp_41_60
obd.c obd_m02_pid_supp_01_20
obd.c obd_reply_empty
ee_records.c ee_load_rec_v40588 ee_store_rec_v40588
fault_memory.c fmem_v40588_buf_clear
ee_records.c ee_load_rec_v40508 ee_store_rec_v40508 ee_init20_init24_zero ee_load_rec_v405a4 ee_store_rec_v405a4
obd.c obd_m05_tid_supp_01_20
obd.c obd_m05_tid_supp_21_40
obd.c obd_m05_tid_supp_41_60
obd.c obd_m05_reply_bytes obd_m05_reply_time_x5 obd_m05_reply_period_half obd_m06_tid_supp_01_20 obd_m06_tid_supp_21_40 obd_m06_tid_supp_41_60
obd.c obd_m06_tid01_reply
obd.c obd_m06_tid02_reply
obd.c obd_m06_tid_cat_reply
obd.c obd_m06_tid03_reply obd_m06_tid05_reply
obd.c obd_m09_inf_supp obd_m09_vin_count obd_m09_calid_count
obd_calid.c obd_mode9_calid_reply
state_helpers.c obd_m09_cvn_count_reply obd_m09_cvn_reply
obd_vin.c obd_mode9_vin_reply
util.c base36_to_ascii
fuel.c crlc_saf_calc
util.c opst_x_e13c_reset_max
hw_init.c opst_x_e13c_reset_max_b
sensors.c teg_model_factors_calc teg_model_update
sensors.c sens_teg_diag_step
sensors.c teg_adc_convert
call_stubs.c stub_noop_1709e l_170A0 l_170A2
tabcalc.c tabcalc_load_torque_step
fuel.c fuel_rpm_accum_event_push
fuel.c fuel_state_xe3fe_set5
hw_init.c wall_temp_avg_update
sensors.c sens_load_diff_accum teg_dew_model
fuel.c dew_egy_fac_calc
util.c scale_u16_knee_0842 scale_u32_knee_0842
throttle.c tps_calc
util.c adc_e534_e536_latch_init
throttle.c tps_dual_ch_filter
state_helpers.c cb_clr_fd12_9
throttle_adapt.c tps_ad_cond
state_helpers.c cb_clr_fd14_347_fb51
throttle.c tps_ad_main tps_diag_flags_init
throttle_adapt.c tps_flagrec_update
throttle.c tps_dual_ch_plaus_diag
throttle_adapt.c thr_adapt_airflow_step
ee_records.c ee_load_tps_ad_bol ee_store_tps_ad_bol
speed_limits.c vlim_cruise_ctrl_fsm
scheduler.c sched_task_flag_debounce
speed_limits.c vs_max_limit vs_max_toil_limit
ee_records.c ee_load_rec_v406b2 ee_store_rec_v406b2
speed_limits.c vlim_cruise_pid_step
idle.c idle_acr_state_0_or_5 idle_acr_rpm_below_max idle_acr_rpm_and_stopped
throttle.c thr_idle_or_gear_cond_a
throttle.c thr_idle_or_gear_cond_b
throttle.c thr_idle_rpm_below_lim
throttle.c thr_idle_or_overrun_below_lim
idle.c idle_acr_idle_stopped acr_cond_vs_fil idle_acr_rpm_timer_dec idle_acr_stopped_timer_dec idle_acr_diag_cond_check idle_acr_flag_timer_dec acr_cond_ivvt idle_acr_slot_bit2_check idle_acr_slot_bit3_check acr_test_dispatch idle_ac_clutch_delay_update
idle.c ac_delay
ac_callbacks.c cb_ac_delay_curve_arm
ac_callbacks.c cb_ac_noop_1d2d6
ac_callbacks.c cb_ac_relay_engage
ac_callbacks.c cb_ac_relay_release
ac_callbacks.c cb_ac_event_16_enqueue
ac_callbacks.c cb_clr_fd9e_14
opstate.c anti_jerk_ignition_step
opstate.c anti_jerk_end_sequence
opstate.c anti_jerk_end_intervention
throttle.c anti_jerk_arm_pedal_window
flag_bits.c anti_jerk_end_pedal_window
state_helpers.c anti_jerk_end_trigger_delay
state_helpers.c anti_jerk_end_ignition_delay
ee_records.c ee_load_cat_variant ee_store_rec_v400f7
util.c rom_cal_ident_check
hw_init.c conf_init
vanos.c vanos_ti_as_timer_init
util.c cal_blk_chk_slot cal_blk_chk_bank0 cal_blk_chk_bank1 cal_blk_chk_next_slot
hw_init.c mil_conf_select
lambda.c lam_cat_monitor_step
hw_init.c lam_bank_d25_bit4_check
util.c filter_first_order
ds2_diag.c ds2_bank0_flt028_031_clr
fault_memory.c fmem_bank_b_state_clear
lambda.c lam_cat_monitor_fsm
vanos.c vanos_vls_diag_dispatch vls_diag
lambda.c lam_cat_osc_ratio_eval lam_cat_osc_thresh_calc
idle.c isa_load_slew_update
scheduler.c task_queue_lo_push_2f
fuel.c fuel_ecf_pwm_temp_step
sfr_leaves.c sfr_cc18_p82_disable
purge.c cp_diag_pwm_dispatch
ds2_diag.c ds2_diag_state_reset
flag_bits.c flag_request_cp_diag_step
sensors.c cps_diag_tco_cond
purge.c cps_diag_stuck_check
purge.c cps_diag_flow_check
scheduler.c task_queue_hi_push_2b task_queue_lo_push_2c
hw_init.c asc0_rx_reset ds2_rx_timeout_check asc0_rx_restart
ds2_diag.c ds2_cmd_dispatch
hw_init.c ds2_tx_pec1_start
util.c xor_checksum_store
ds2_diag.c ds2_read_fault_memory
fault_memory.c fmon_reset_all
ds2_diag.c ds2_reply_rejected ds2_reply_param_err ds2_reply_nak ds2_reply_ack ds2_reply_busy ds2_reply_ack_set_e42c
hw_init.c ds2_cmd_reset_ack v40135_mask_set

# ---- segment 2
state_helpers.c v40135_mask_clr
state_helpers.c v40134_mask_set
state_helpers.c v40134_mask_clr
ee_records.c ee_cp_fault_flag_set
ds2_diag.c v40133_mask_clr
state_helpers.c v40132_mask_set
state_helpers.c v40132_mask_clr
dmtl.c dmtl_lam_diff_snapshot
purge.c cppwm_calc
purge.c cp_ctrl_main_step
purge.c cp_diag_flags_clear cp_switch_purge_phase
purge.c cp_fac_ramp
util.c cps_flow_map_lookup
util_interp.c util_maf_corr_div_map
purge.c cp_flow_scale_clamp cp_lam_tra
lambda.c lam_mv_dif_cp_calc lam_ti_update
purge.c cp_lam_cor cp_adapt_state_clear cp_ramp_map cp_diag
purge_adapt.c cp_lam_adapt
purge.c cp_lam_tra_limit
ee_records.c ee_cyl_adapt_step ee_load_rec_xe1d4 ee_store_rec_xe1d4
sensors.c crk_diag
fault_monitor.c fmon_crank_flag_sync
hw_init.c cam_ex_diag_cyc_init
fault_monitor.c fmon_cam_pulse_count
fault_monitor.c fmon_crank_cam_step
fault_monitor.c fmon_cam_sensor_step
fault_monitor.c fmon_crank_cnt_half_seed
ee_records.c ee_v41fe2_buf_clear ee_load_rec_v41fe2 ee_store_rec_v41fe2
util.c diag_timers_floor_2
fault_monitor.c fmon_output_stage_diag
fault_monitor.c fmon_brake_sw_plaus_diag
ee_records.c ee_load_rec_v40766 ee_store_rec_v40766
rom_check.c rom_crc_report
vanos.c vanos_nmax_flags_update
fault_monitor.c fmon_update_active_flags
flag_bits.c flag_clr_fd26_10
fault_monitor.c fmon_load_cond_fsm_diag fmon_ee_fault_debounce
sensors.c spi_diag
state_helpers.c cb_clear_v40480_pair
util.c fmon_flt097_diff_diag
state_helpers.c fmon_flt097_reset_hook
sensors.c adc_oil_or_sw_debounce
fuel.c fuc_v_range_check
util.c sys_x_e424_init
ee_records.c ee_reset_cause_report ee_load_rec_v40164 ee_store_rec_v40164
ee_records.c ee_cal_cb5_latch
fault_monitor.c fmon_crank_req_latch
sensors.c crk_sync_check
throttle.c pvs_bls_plaus
call_stubs.c fmon_mil_select_and_lambda_reset
fault_monitor.c fmon_crank_cam_sync_diag fmon_cam_sensor_diag
ds2_diag.c ds2_ident_reply ds2_prog_request ds2_boot_entry_check ds2_put_rom_cal_addrs ds2_put_addr24
ee_records.c ee_load_ds2_command_triplet ee_store_ds2_command_triplet
util.c ds2_reply_saved_command_triplet
ds2_diag.c ds2_store_command_triplet ds2_read_adaptations ds2_write_adaptations ds2_cmd_lam_adapt_ctrl ds2_reset_adaptations ds2_cmd_clear_e092_adapt ds2_clear_pvs_bls_counters
ds2_diag.c ds2_cmd_boot_jump_check ds2_clear_amt_n_max_counters ds2_crc_status ds2_read_values ds2_read_memory ds2_write_memory
ds2_diag.c ds2_actuator_control req_code_handler ds2_read_fault_status
hw_init.c ds2_session_mode_reset
ds2_diag.c ds2_cmd_read_e2d0_status ds2_cmd_check_fd28_12 ds2_cmd_adapt_reset_sel
sensors.c temp_adc_sample
opstate.c eng_thermal_rpm_limit
sensors.c dist_min_calc
opstate.c opstate_fan_or_aux_req
opstate.c eng_rough_run_segment_calc
hw_init.c warm_reinit
fuel.c warmup_enrich
opstate.c opstate_mode_update
ee_records.c ee_load_rec_xe2a0 ee_store_rec_xe2a0
fault_monitor.c fmon_confirm
fault_report.c fmon_report_tstinit
fault_monitor.c fmon_report
fault_memory.c fmon_report_ee
fault_report.c fmon_report_notype
fault_monitor.c fmon_cycle_update
util_interp.c flagrec_load
call_stubs.c stub_noop_2b972
ee_records.c ee_load_fault_store ee_store_fault_store
fault_monitor.c fmon_list_remove
asm/helpers_misc.s scale_centered_u8
ignition.c igc_cur_fac_calc
fault_monitor.c fmon_misfire_cyl_diag
util.c fmon_misfire_delay_init
util.c fmon_misfire_cyl_check
util.c ign_trim_state_init
ignition.c ign_angle_ramp_limit
ignition.c iga_base
ee_records.c ee_load_rec_xe2bb ee_store_rec_xe2bb
flag_bits.c flag_clr_fd32_14
ignition.c iga_puc_limit ign_deacc_puc_dispatch iga_puc_deacc
ignition_aux.c ign_xe4bc_update
ee_records.c ee_load_rec_v401d8 ee_store_rec_v401d8
ignition.c ign_coil_v_check
immobilizer.c immo_main immo_timeout_fault_handle
asm/immo_code.s immo_code_next
immobilizer.c immo_exchange_start immo_state_machine immo_stored_code_verify immo_run_check
opstate.c opstate_start_seq_update
immobilizer.c immo_rom_record_select immo_flash_record_program immo_ee_read
immobilizer_ee.c immo_ee_write_a immo_ee_write_b
ee_records.c ee_load_rec_xe2dc ee_store_rec_xe2dc
fuel.c tipr_syn_ee_check
ee_records.c ee_store_rec_v401df
fuel.c tipr_syn_calc
immobilizer.c immo_cutout_flags_update
fault_monitor.c fmon_mil_status_scan
scheduler.c task_queue_lo_push_18
opstate.c disa_flap_ctrl_update
call_stubs.c cb_boot_prog_noop
purge_adapt.c abs_s16_to_u16
align 0x10000

# ---- segment 3
sys_init.c sys_startup_module_init
sys_init.c sys_powerup_state_init
eeprom.c ee_startup_restore_all
speed_limits.c vlim_brake_switch_read
idle.c idle_air_flow_ctrl_step isa_load_and_pvs_calc
idle.c isa_diag
throttle.c is_ad_tps_cond
idle.c isa_tco_cor
scheduler.c task_queue_lo_push_21
idle.c isa_adapt_limit_diag
call_stubs.c sched_chain_isa_pwm_ctrl
state_helpers.c cb_clr_fd34_13
ee_records.c ee_load_idle_pwm_adaptation ee_store_idle_pwm_adaptation
state_helpers.c isa_shutdown_enter_state_1
idle_adapt.c isa_ad_update
idle.c isapwm_tps_cor
asm/helpers_misc.s shl1_s16_sat
call_stubs.c stub_noop_31c10
idle.c isa_state_slew_up
init_copy.c isa_shutdown_init
idle.c isa_state_slew_down isa_state_finish
state_helpers.c isa_shutdown_enter_state_6
idle.c isa_idle_pid_update
idle_adapt_limit.c isa_ad_limit
idle.c isapwm_i_limit
idle.c isa_speed_err_update
idle.c idle_rpm_setpoint_calc
idle.c isa_load_ref_gate
flag_bits.c isa_end_derivative_action
state_helpers.c isa_select_moving_i_limits
idle.c isa_vb_filter_step
bit_leaves.c idle_end_ch_2_lift
idle.c battery_charge_idle_lift_update
ee_records.c ee_load_battery_charge_condition ee_store_battery_charge_condition
idle.c idle_n_sp_heat
ee_records.c ee_load_idle_heat_request ee_store_idle_heat_request
idle.c isapwm_lgrd
vanos_main.c vanos_bank_a_ctrl_init
vanos.c vo_cor_calc
ee_records.c ee_load_rec_v40c0c ee_store_rec_v40c0c
flag_bits.c flag_set_fd3a_1
flag_bits.c flag_set_fd3a_2
vanos_main.c vanos_intake_target_step vanos_exhaust_target_step
fault_monitor.c fmon_seed_cnt_414ff fmon_seed_cnt_41523
camctl.c camctl_position_ctrl
ignition.c knk_ron_ad ign_angle_main_calc
fault_monitor.c fmon_ign_coil_bank_diag
ee_records.c ee_load_knk_ad ee_store_knk_ad
lambda.c lam_bank_diag_pass
lambda.c lsh_down_cur_timer
util.c lam_ls_diag_banks_init
lambda.c lsh_diag
state_helpers.c cb_clear_vls_down_scg_count_1
state_helpers.c cb_clear_vls_down_scg_count_2
state_helpers.c cb_clear_vls_up_diag_counts_1
state_helpers.c cb_clear_vls_up_diag_counts_2 cb_lam_noop_37fcc cb_lam_noop_37fce cb_lam_noop_37fd0 cb_lam_noop_37fd2 cb_lam_noop_37fd4 cb_lam_noop_37fd6
lambda.c lam_up_o2_diag_bank
ds2_diag.c ds2_lam_ch0_ready_check
throttle.c eol_test_cond
throttle.c vls_eol_rich_lean_test_step
throttle.c lam_postcat_active_fsm
flag_bits.c flag_set_fd3c_13
lambda.c lam_dn_o2_diag_bank
speed_limits.c n_max_limit
opstate.c opstate_rpm_window_fsm
ee_records.c ee_load_rpm_limit_counters ee_store_rec_v40f5c
lambda_limits.c lsh_heater_bank_fsm
lambda.c lsh_heater_fault_reset
hw_init.c lam_ch_e412_clear
state_helpers.c cb_set_lam_1_word1_bit9
state_helpers.c cb_set_lam_2_word1_bit9
state_helpers.c cb_set_lam_1_word1_bit8
bit_leaves.c cb_set_lam_2_word1_bit8
hw_init.c lam_ch_ctrl_flags_init lam_ch_bank_reset_sel u8_ramp_toward_sat
lambda.c lsh_duty_calc
lambda.c lsh_pwm_duty_store lsh_pwm_slot_start
hw_init.c lam_ch0_diag_state_reset lam_ch1_diag_state_reset lam_ch2_diag_state_reset lam_ch3_diag_state_reset lam_ch_cal_limit_load
lambda.c lsh_duty_vb_scale
sensors.c eng_load_calc maf_diag
load_model.c load_model_airmass_calc
opstate.c opstate_amb_press_corr opstate_alt_load_corr
sensors_map.c map_calc_tco
fault_monitor.c fmon_maf_corr_plaus_diag
state_helpers.c fmon_flt116_reset_hook
ee_records.c ee_load_ambient_pressure ee_store_ambient_pressure
fault_monitor.c fmon_o2_heater_diag
util.c fmon_noop_cb_3c454 fmon_noop_cb_3c456 fmon_noop_cb_3c458 fmon_noop_cb_3c45a fmon_noop_cb_3c45c fmon_noop_cb_3c45e fmon_reset_cb_a fmon_reset_cb_b lam_bank_d4c_bit3_init lam_bank_d4c_bit4_init
fault_memory.c fmem_bank_b_flags_clear fmem_bank_b_flags_reload
util.c lam_bank_d52_reset
throttle.c lam_bank_d4c_bit3_latch lam_bank_d4c_bit4_latch
throttle.c lam_postcat_trim_update
throttle.c pvs_fac_shift_calc
opstate.c opstate_full_load_and_ac_step
state_helpers.c cb_set_fd44_6
util.c flash_tab_noop_hook
eeprom.c ee_store_critical_recs
eeprom.c ee_store_all_records ee_read_block ee_read_word ee_event_3e_enqueue ee_write_block
eeprom.c ee_block_write_step ee_event_3f_enqueue
ee_records.c ee_load_rec_c6ffb2 ee_store_rec_c6ffb2
fuel.c fuel_u8_seq_check
eeprom.c ee_u16_seq_check
sensors.c rough_road_detect
secondary_air.c sa_diag
secondary_air.c sa_diag_release_ctrl
secondary_air.c sa_o2_response_diag
secondary_air.c sa_diag_timers sa_pump_delay_arm
secondary_air_curve.c sa_n_curve
secondary_air.c sa_valve_pump_ctrl_step
secondary_air.c sa_diag_active_step
state_helpers.c cb_start_both_sa_diag_banks
secondary_air.c sa_diag_activate_bank_1
secondary_air.c sa_pump_relay_enable
secondary_air.c sa_valve_diag_step
secondary_air.c sa_timer_delta_cb_a
secondary_air.c sa_timer_delta_cb_b
ee_records.c ee_load_sa_diag ee_store_sa_diag
secondary_air.c sa_tco_dif_check
init_copy.c init_sa_xe3e6_latch
secondary_air.c sa_valve_on_timer sa_post_run_clear
util.c task_ring_push_2e
scheduler.c task_queue_hi_push_sync
trace_ring.c trace_event_14_enqueue
scheduler.c sched_task_slow_diag sched_task_cyl_diag
call_stubs.c sched_chain_ign_lam_diag
ret_const.c ret_const_deet
ret_const.c ret_const_one_a
ret_const.c ret_const_one_b
ret_const.c ret_const_one_c
util.c ccp_bus_window_set
util.c ccp_bus_window_default
util.c ccp_bus_window_get
ee_records.c ee_load_rec_v40492 ee_store_rec_v40492
util.c fmon_flt157_flag_sync
throttle_adapt.c thr_flt992a_9936_reload thr_flt9936_reload
fault_monitor.c fmon_tam_tco_plaus_diag
ee_records.c ee_load_rec_v404c1
fuel.c fuel_v404c0_latch
hw_init.c tam_v404c1_latch
ee_records.c ee_store_rec_v404c1
hw_init.c fmon_flt012_state_reset
util.c fmon_flt012_cycle_diag
ds2_diag.c ds2_flash_timer_start ds2_flash_timer_step
util.c flash_rom_call_4arg flash_rom_call_2arg
call_stubs.c cb_noop_3fb3c
call_stubs.c cb_noop_3fb3e
call_stubs.c cb_acr_state_reset
util.c abs_s32
asm/rtlib_3FBB4.s rt_lshr_ptr
asm/helpers_misc.s call_far_indirect
asm/rtlib_3FBB4.s rt_lload_far rt_lmul rt_ldivs rt_ldivu
align 0x10000
ee_records.c ee_load_rec_v410da ee_store_rec_v410da
fault_memory.c fmem_ee_restore fmem_ee_save
ds2_session_ctl.c ds2_adapt_init_and_reset
fault_memory.c fmem_readiness_masks_init fmem_clear fmem_snapshot_mask_init fmem_record_clear fmon_capture_env fmem_env_slot_find

# ---- segment 4
fault_memory.c fmem_readiness_snapshot_update
fault_monitor.c fmem_heal fault_rec_startup_clear
hw_init.c fmon_flt086_088_clr
fault_report.c dtc_clear_all
fault_memory.c fmem_v4041a_clear fmem_idle_adapt_diag
fault_entry_flags.c fault_entry_flags_a fault_entry_flags_b fmem_entry_env_capture
fault_memory.c fmem_env_slot_bit4_get
ds2_diag.c fmon_mark_tested_slot
util.c flt_env_box_contains n_424EC n_4250C n_425D2
fault_memory.c n_425EC
throttle.c fmon_flt1210_reset_hook fmon_v41246_flag_sync
util.c tco_diag_bounds_init_a
state_helpers.c cb_clear_tia_plaus_flag
pedal_diag.c pedal_flt007_tco_latch
util.c tco_st_diag_reset tco_reset_diag_to_start_temperature
state_helpers.c cb_clear_tco_model_ok
state_helpers.c cb_clr_fd4a_12
util.c tco_diag_bounds_init_b
sensors.c tia_tco_bol_check tia_plaus_diag tco_plaus_diag toil_diag
sensors.c tco_diag_select
sensors.c tco_raw_diag
flag_bits.c flag_set_fd4a_14
scheduler.c map_sched_rr
flag_bits.c flag_set_fd4a_15
ee_records.c ee_load_rec_v4046d ee_store_rec_v4046d ee_load_km_ctr ee_store_rec_v40706
sensors.c tia_to_tco_scale
sensors.c sens_signed_u8_scale_4_3
util.c fuel_ti_banks_init
fuel.c tipr_calc
hw_init.c task_ring_push_17
fuel.c fuel_bank_adapt_step
lambda.c lam_bank_ramp_update
fuel.c fuel_cat_heat_enrich_step
leaf_sets.c cb_v4046d_ff_clr_fd4e4
fuel.c fuel_trans_state_clear
util.c fuel_wallfilm_start_init fuel_wf_flag_fd4c13_set
fuel.c fuel_wall_film_trans_step
vanos.c vanos_xe470_scale_calc
flag_bits.c fuel_enable_wall_film
util.c lerp_weighted_s32_sat
can.c can_i_f8dc_status_check
ccp.c ccp_cmd_dispatch
scheduler.c task_queue_push_can_evt
can.c can_ch_tx_service can_ch_cur_pend_set
can.c can_ch6_pend_set
can_msg_service.c can_tx_service_poll
can.c can_pend_mask_dispatch
ccp_helpers.c ccp_odt_init ccp_copy_id_segments ccp_check_addr_range
crc16_ccitt.c crc16_ccitt_huge
ccp_helpers.c ccp_find_odt_slot ccp_far_to_near_addr
asm/helpers_misc.s store_u32_huge
dmtl.c dmtl_main
util.c dmtl_evap_flags_reset
ee_records.c ee_store_rec_adapt ee_load_coding_block
dmtl.c dmtl_diag_state_clear dmtl_eol_cp_test
ds2_diag.c ds2_reset_dmtl_eol_test ds2_dmtl_leak_test_ready
util.c opst_flag_fd5c1_set
throttle.c thr_clr_fd5e11_v404ab
dmtl.c dmtl_es_time_check dmtl_timeout dmtl_pump_flags_reset
sys_init.c sys_state_crank_entry
sys_init.c sys_state_main_relay_on
sys_init.c sys_state_afterrun_seed
call_stubs.c sched_disable_cc5_cc7_both
call_stubs.c sched_disable_cc5_cc7_and_clear_relay
sys_init.c sys_state_run_step
sys_init.c sys_state_crank_warmup
sys_init.c sys_state_hw_reinit sys_state_crank_reinit
sys_init.c sys_state_start_defaults sys_state_afterrun_enter sys_state_afterrun_clear
sys_init.c sys_state_afterrun_exit
sys_init.c sys_state_vb_gate_check
cmp_bit.c cb_i_fbd5_thresh_check_full
cmp_bit.c cb_i_fbd5_thresh_check_a
cmp_bit.c cb_i_fbd5_thresh_check_b
hw_init.c hw_shutdown_outputs_seq
util.c rom_ident_fail_flag_get diag_timers_floor_if_ok
pedal_diag.c pedal_etc_predrive_diag
fuel.c ecf_afterrun
asm/crc_49CF8.s crc16_far
flash_table.c flash_table_record_write
flash_table.c flash_table_record_read
flash.c flash_hdr_block_erase_write flash_word_program_irqoff
util.c first_odd_index
flash.c flash_count_ff_words
util.c first_even_index
flash.c flash_block_scan
flash_table.c flash_table_slot_scan
flash.c flash_scan_erased_flags
align 0x10000

# ---- segment 5
tables_c.c .. pc_50000
asm/mathlib_50002.s tab_axis_y_u8 tab_axis_x_u8 tab_axis_y_u16 tab_axis_x_u16 tab_map_u16 tab_curve_u16
asm/mathlib_50002.s tab_curve_u8 tab_map_u8 tab_axis_x_u16_idx tab_axis_y_u16_idx tab_map_u16_idx
asm/mathlib_50002.s tab_axis_y_u8_idx tab_curve_u8_idx tab_map_u8_idx tab_curve_u16_idx tab_axis_x_u8_idx
asm/mathlib_50002.s tab_dmap_ww_u16 tab_dmap_bb_u8 tab_dcurve_b_u8 tab_dmap_bw_u8 tab_dmap_bw_u16
asm/mathlib_50002.s tab_dmap_wb_u16 tab_dcurve_w_u16 tab_dmap_bb_u16 tab_dmap_wb_u8 tab_curve_near_u16
asm/mathlib_50002.s tab_dcurve_w_u8 tab_dmap_ww_u8 tab_dcurve_w_u8_idx tab_dcurve_b_u16_idx
asm/mathlib_50002.s tab_dcurve_b_u8_idx tab_dmap_bb_u16_idx add_s32_sat add_s8_sat_hi add_s16_sat add_s8_sat
asm/mathlib_50002.s add_u16_s16_sat add_u8_s16_sat add_u8_sat add_u16_sat add_u32_sat add_s16_sat_hi lerp_u16
asm/mathlib_50002.s lerp_s16_q16 lerp_s16 lerp_u16_q16 muldiv_u32_norm div_frac_s16_sat div_frac_u16_sat
asm/mathlib_50002.s muldiv_u16_sat
asm/mathlib_50002.s div_frac_s16_rnd_sat div_s16_u16_sat div_frac_u8_sat div_s32_u16_sat_pos div_u32_u16_sat muldiv_s16_rnd_sat
call_stubs.c stub_noop_51514
asm/mathlib_50002.s muldiv_s16_sat
call_stubs.c stub_noop_51570
asm/mathlib_50002.s limit_s16_signed clamp_s16 slew_up_u16 slew_down_u16 clamp_u16 f_515D6
util.c clamp_u16_bounds
asm/mathlib_50002.s slew_u16 mul_u32_u16_sat mul_s32_u16_sat mul_s16_shr8_s8 mul_s16_shr11_sat mulfrac_s16
asm/mathlib_50002.s mul_u16_shr5_sat mul_s16_shr13_sat mul_s16_u16_sat mul_u16_shr11_sat mul_u16_shr10_sat
asm/mathlib_50002.s mul_s8_q8_sat mul_u16_shr14_sat mul_ss16_shr5_sat mul_u16_shr8_sat mulfrac_u16 mul_u16_sat lerp_u8_q5
asm/mathlib_50002.s mul_u16_shr6_sat mul_s16_shr8_sat mul_s16_q15_sat mul_u16_shr8 mul_u16_q15_sat mul_u16_shr13_sat
asm/mathlib_50002.s mul_u16_shr8_sat15 mul_u16_shr12_sat mul_u16_shr8_sat_b mul_s16_shr14_sat mul_s16_shr5_sat
asm/mathlib_50002.s mul_s16_shr12_sat mul_hi_shr7_u8 mul_u16_shr9_sat mul_s16_u16_s32
asm/mathlib_50002.s lerp_u16_q5 argmax_u16 mul_u16_shrn_sat shr_u32 sat_s32_s16 abs_s16 shr_u32_u16_sat sat_u16_u8
asm/mathlib_50002.s ashr_s32 shl_u32 sub_u16_s16_sat sub_s16_sat absdiff_s16_nosat sub_u8_sat absdiff_u16
asm/mathlib_50002.s sub_u32_sat sub_s8_sat_lo sub_u16_sat sub_s8_sat
asm/mathlib_50002.s sub_s16_sat_pos absdiff_s16 sub_s16_sat_lo
throttle.c mon_l2_ctr_inc_check mon_l2_ctr_dec_check
scheduler.c mon_l2_conversion_init mon_l2_conversion_check
scheduler.c mon_l2_mtc_iv_shutdown_init mon_l2_mtc_iv_shutdown_check
scheduler.c mon_l2_tqi_n_max_init mon_l2_tqi_n_max_check
scheduler.c mon_l2_rpm_error_init
scheduler.c mon_l2_rpm_plaus_check
scheduler.c mon_l2_pvs_ratio_init
throttle.c pvs_ratio_mon
scheduler.c mon_l2_fault_flag_clear mon_l2_tco_mirror_init mon_l2_tco_plaus_check
ignition.c iga_ch_mon
safety_mon_l2.c mon_l2_ign_tq_limit
scheduler.c mon_l2_tqi_av_init mon_l2_tqi_av_check
speed_limits.c amt_ctr_mon
speed_limits.c vlim_l2_speed_monitor
scheduler.c mon_l2_cruise_inhibit_init
speed_limits.c cru_mon
scheduler.c mon_l2_maf_error_init
throttle.c mon_l2_maf_error_check
scheduler.c func_mon_run
scheduler.c mon_l2_sched_round_robin
safety_mon_l2.c mon_l2_init_mirrors
scheduler.c mon_l2_reset_and_check_environment
safety_mon_l2.c mon_l2_fault_env_check
fuel.c tqi_mon
safety_mon_l2.c mon_l2_load_limit_step
tables_c.c .. pc_53BF8
seg5.ds .. fill_53BFA
sensors.c amb_press_sensor_update
sensors.c amb_press_read
fault_memory.c fmem_immo_codeword_diag fmem_immo_codeword_program
sensors.c amp_ref_calc
call_stubs.c stub_noop_54276 stub_noop_54278
util.c can_amt_state_init
ds2_diag.c can_xef10_slot_read can_xef00_ctrl_init can_xef00_tx_init
can_rx_service.c can_rx_service_poll
can.c can_rx_slot1_process can_rx_slot1_timeout_reset
ee_records.c ee_ac_load_comp_calc ee_load_rec_bfd9c ee_store_rec_bfd9c
speed_limits.c vlim_can_speed_latch km_ctr_update
hw_init.c can_v41162_max_update
init_copy.c init_xe1ae_can_defaults
util.c fmon_flt160_diag fmon_flt161_diag can_rx_amt_timeout_reset
state_helpers.c can_reset_wheel_and_asr_msr_plausibility
state_helpers.c can_clear_esp_control_plausibility
util.c can_rx_amt_state_reset
state_helpers.c can_clear_steering_angle
sensors.c er_calc
hw_init.c hw_cam_vanos_vars_init
ignition.c knk_diag_window_update
state_helpers.c cb_req_flags_delay_collect cb_clr_fd2a12_fd4612
ee_records.c ee_load_er ee_store_rec_xe238
scheduler.c sched_init_step_gate
scheduler.c sched_set_relay_hold_bit
scheduler.c sched_o2_heater_pwm_task
sys_init.c sys_ee_fault_flags_update
fuel.c fcut_pattern
scheduler.c sched_task_watchdog_tick
vanos.c ivvt_pwm_vb_cor
scheduler.c sched_task_100ms_engine
scheduler.c sched_task_air_load
scheduler.c sched_task_o2_heater_env
throttle.c cb_thr_tps_filter_and_pid
throttle.c cb_thr_safety_fault_diag
throttle.c cb_thr_tps_pos_plaus_diag
asm/helpers_misc.s mul_ss16_q15_sat
call_stubs.c stub_noop_58b4e
util.c flt_env_box_update
scheduler.c sched_knk_axis_idx_update
speed_limits.c vlim_gear_ratio_calc
eeprom_rec0.c ee_load_engine_run_time ee_store_engine_run_time
hw_init.c adc_mux_sample_update
ee_records.c ee_load_fac_gr_mmv_av ee_store_fac_gr_mmv_av
speed_limits.c vs_filter
util.c lam_v401ba_map_update
util.c lam_adc_channels_sample lam_bank_accum_zero
lambda.c lam_ctl_init
lambda.c lam_bank_ctrl_step
lambda.c lam_ctrl_main_step
lambda.c lam_sensor_diag_step
lambda.c lam_bank_trim_clamp_step
fuel.c fuel_lam_closed_loop_step
state_helpers.c cb_clear_cat_afr_sap_both
state_helpers.c cb_clear_lam_slow
fuel.c fuel_lam_ch_ctrl_step
util.c lam_bank_ctrl_bit14_clr
fuel.c ti_ad_add_update
fuel_adapt.c ti_ad_add_step ti_ad_fac_update
lambda_limits.c lam_limit
fuel_adapt.c fuel_adapt_ratio_scale
state_helpers.c cb_clr_fda8_4
scheduler.c lam_b0_adapt_sum_update
fault_memory.c fmem_v40dac_state_clear
cond_clear.c cb_clr_v40dac_if_idle
cond_clear.c cb_clr_v40f1a_if_idle
util.c fsd_stop_max
flag_bits.c flag_set_fd3e_15
sensors.c sens_maf_accum_step
sensors.c maf_int_dly_puc_max_calc
sensors.c sens_o2_heater_diag
ee_records.c ee_load_ti_ad ee_store_ti_ad ee_load_dly_ad
ee_records_dly_ad.c ee_store_dly_ad
ee_records.c ee_load_fsd_stop_counter ee_store_fsd_stop_counter
sensors.c t_dly_tco_calc
hw_init.c lam_bank_accum_init
lambda.c lam_bank_ctrl_init_step
vanos.c vls_ini_check
lambda.c lam_up_o2_ready_env lam_dn_o2_ready_chk
lambda.c lam_ctrl_map_a lam_ctrl_map_b
lambda.c lam_ctl_limit
fuel.c ti_ad_add_limit
util.c lam_ramp_step_clamped lam_lch_delta_check lam_lch_avg_check
fuel.c fuel_lam_trim_ramp_neutral
lambda.c lam_up_o2_stuck_diag
lambda.c lam_adapt_limit_diag
lambda.c lam_adapt_ready_check
lambda_limits.c lam_adapt_limits_update
lambda.c lam_adapt_target_upd
asm/helpers_misc.s mul_s32_u16_hi
lambda_limits.c lam_clamp
speed_limits.c cru_main_switch
speed_limits.c vlim_wheel_speed_calc
state_helpers.c cb_clr_fdac_5
speed_limits.c km_ctr_supp_check
asm/helpers_misc.s divmod_u32_u16
vanos.c ch_timers_reset ch_time_calc
state_helpers.c cb_clr_fd52_13_14_e3c6
flag_bits.c flag_clear_ti_ch
ignition.c iga_tco_ch
vanos.c ch_2_timer_reset ch_2_time_calc
flag_bits.c flag_clr_fd52_10
ignition.c fac_iga_ch_2_calc iga_lgrd_ch
util.c cat_ch3_idle_timer_reset cat_ch3_pl_timer_reset
state_helpers.c cb_clr_fd52_11_e3da
state_helpers.c cb_clr_fd52_12_e3d8
flag_bits.c flag_set_fd52_11
ignition.c iga_ch3_delay_step iga_corr_curve_update
ignition.c iga_corr_ramp_step
ignition.c iga_overrun_and_phase_ctrl
sensors.c sens_tco_ex_plaus_reset tco_ex_plaus_dly tco_ex_plaus_dly_b
fault_monitor.c fmon_cat_warm_diag
sfr_leaves.c sfr_cc28_p74_reset
sfr_leaves.c sfr_cc28_disable
sensors.c maf_adc_read
hw_init.c adc_stop adc_mux_sample_step_mod8
sensors.c saf_lookup
hw_init.c adc_pec7_scan_init timer_irq_init xp0_req_frame_decode
sys_init.c sys_io_diag_init
hw_init.c xp0_isr_frame_check xp0_status_latch_clear
can.c can_cyl_data_select
sensors.c sens_cyl_byte_copy_dispatch
hw_init.c hw_t3_timer_init hw_capcom_pwm_init
hw_init.c hw_cc6_11_set_high
hw_init.c hw_cc6_11_set_low
hw_init.c hw_ign_dwell_schedule
hw_init.c hw_ign_capcom_all_off hw_ign_mask_e7e8_load
asm/helpers_misc.s tick_delta_u16
hw_init.c hw_ign_capcom_ch_arm hw_ign_capcom_ch_off hw_cc16_stop_reload
hw_init.c hw_cc16_stop
hw_init.c xp0_frame_checksum_step
hw_init.c hw_cc_ch5_ch7_disable_a hw_cc_ch5_ch7_disable_b
hw_init.c hw_digital_inputs_debounce
hw_init.c hw_write_port_shadow wait_e520_t8
hw_init.c port_init
sfr_leaves.c sfr_ssc_irq_init
hw_init.c ssc_init
eeprom.c ee_cmd_write ee_cmd_read ee_cmd_eral ee_cmd_wral ee_cmd_erase
eeprom.c ee_cmd_ewen ee_cmd_ewds
sfr_leaves.c sfr_cc30_p76_arm
sfr_leaves.c sfr_cc30_disable
sfr_leaves.c sfr_cc26_t7_arm
sfr_leaves.c sfr_cc26_disable
hw_init.c t4_start t4_stop
asm/captime_5F764.s cap_time32_t1 cap_time32_t8
sfr_leaves.c sfr_t1_t8_start
sfr_leaves.c sfr_t1_t8_disable
hw_init.c hw_p7_io_and_cc_init pwm_init
asm/pwm_update.s pwm_set_period_duty
sfr_leaves.c sfr_cc22_p86_init
hw_init.c hw_cc_ccm5_ch2_stop
hw_init.c hw_pec2_pec3_spi_init
hw_init.c hw_ssc_spi_init
hw_init.c hw_ram_mirror_pair_a hw_ram_mirror_pair_b
hw_init.c hw_ram_mirror_zero_all
fuel.c fuel_rom_chk_init fuel_rom_chk_step
rom_check.c rom_sum_u16_huge
immobilizer.c immo_cc_rx_arm immo_cc_rx_disable
hw_init.c hw_relay_pin_clear
hw_init.c ram_mirror_u16_store
util.c ram_mirror_u16_mismatch
hw_init.c ram_mirror_u8_store
util.c ram_mirror_u8_mismatch asc0_uart_hw_init
asm/isr_bank_F698.s f_5FE42
asm/isr_bank_F7D8.s f_5FEDA
asm/isr_bank_F7D8.s f_5FF92
asm/isr_bank_F7D8.s f_5FFB6
asm/isr_bank_F922.s f_5FFCC
tick_isr.c isr_t3_ovf_tick
tick_isr.c isr_t8_ovf_tick
port_isr.c isr_cc22_port_latch
seg5.ds .. fill_5FFF8

# ---- segment 6
scheduler.c task_queue_hi_push
scheduler.c task_queue_mid_push
scheduler.c task_queue_lo_push
main_loop.c task_dispatcher_loop
call_stubs.c stub_noop_609bc
scheduler.c sched_timers_init
safety_monitor.c mon_l2_watchdog_step
ds2_diag.c ds2_i_f8f8_state_step
hw_init.c sw_reset_counted
safety_monitor.c xor_checksum_8
sfr_leaves.c sfr_cc7_irq_enable
safety_monitor.c mon_cnt_bump_or_reset
cond_clear.c dec_u8_ptr_floor0
safety_monitor.c mon_find_code_idx
asm/pswmix_6128A.s f_6128A
asm/pswflg_61412.s f_61412
asm/pswsum_61502.s f_61502
asm/pswchk_616B6.s f_616B6
scheduler.c sched_task_supply_mon
call_stubs.c sys_chain_comm_init
can_msg_service.c can_service_e436_step
can.c can_comm_cmd_dispatch
can_msg_service.c msg_service_fsm
can.c can_reinit can_init can_enter_init
can_objects.c can_obj_load
can_msg_service.c can_obj_config
can.c can_busoff_check can_slot_prio_claim can_slot_desc_fetch can_msg_entry_tx_load can_msg_buf_enqueue
can_objects.c can_request
util.c comm_desc_table_init
can.c can_v4200e_state_init
util.c byte_copy
ds2_diag.c sess_idle
hw_init.c diag_session_dispatch
ds2_diag.c diag_session_fsm ds2_v4287a_proto_fsm
can.c can_v4287c_proto_fsm
can_msg_service.c can_startup_timer_2f
can_msg_service.c can_startup_timer_1f
ds2_session_ctl.c ds2_can_cmd22_dispatch
ds2_diag.c ds2_node_table_reset
ds2_session_tx.c sess_tx_hold sess_tx_stop
ds2_diag.c ds2_retry_ctr_inc_sat ds2_node_retry_step ds2_can_buf_reset_cb ds2_msg_service_poll
ds2_diag.c ds2_status_bits_latch
can_msg_service.c can_send_msg_30
can_objects.c can_obj_pack_and_send
can.c can_v41bb8_buf_clear can_v41b74_msg_send
can_msg_service.c can_clear_phase_check
flash.c flash_tail_restore_call
flash.c flash_cal_ident_verify_write
asm/flcopy_62FAE.s cal_pages_to_ram
flash.c flash_tail_restore cal_flash_write flash_tail_save
rom_check.c rom_crc_check
asm/helpers_misc.s crc16_table_update
sys_init.c sys_prog_startup_main
hw_init.c hw_t4_start_and_maf_read periph_reinit hw_relay_pin_config
asm/isr_bank_F698.s f_63918
asm/isr_bank_F7D8.s f_63D68
asm/isr_bank_F7D8.s f_63D70
asm/isr_bank_F7D8.s f_64E90
asm/isr_bank_F620.s f_64FD8
asm/isr_bank_F69E.s f_65062
asm/isr_bank_F69E.s f_6509E
asm/isr_bank_F69E.s f_6541E
asm/isr_bank_F7F0.s f_654F4
asm/isr_bank_F7F0.s f_6557E
asm/isr_bank_F6A8.s f_656D2
asm/isr_bank_F91A.s f_65744
asm/isr_bank_F922.s f_65804
asm/isr_bank_F922.s f_65A98
asm/isr_bank_F922.s f_65D2C
asm/isr_bank_F922.s f_65FBC
asm/isr_bank_F922.s f_66250
asm/isr_bank_F922.s f_664E4
asm/isr_bank_F922.s f_6677A
asm/isr_bank_F922.s f_66C08
asm/isr_bank_F922.s f_6781A
asm/isr_bank_F93A.s f_683C6
asm/isr_bank_F93A.s f_68AEC
asm/isr_bank_F93A.s f_69218
asm/isr_bank_F93A.s f_69946
asm/isr_bank_F93A.s f_6A06C
asm/isr_bank_F93A.s f_6A79C
asm/isr_bank_F93A.s f_6AECE
asm/isr_bank_F93A.s f_6AF6E
asm/isr_bank_F93A.s f_6B050
asm/isr_bank_F952.s f_6B076
asm/isr_bank_F952.s f_6B2FA
asm/isr_bank_F952.s f_6B470
hw_init.c isr_ssc_tx_disable
asm/isr_bank_F7FA.s f_6B52C
asm/isr_bank_F960.s f_6B58C
asm/isr_bank_F964.s f_6B9F0
asm/isr_bank_F968.s f_6BA34
hw_init.c isr_cc16_trigger_xp0
hw_init.c isr_pwm_ch2
asm/isr_bank_F96E.s f_6BB46
asm/isr_bank_F974.s f_6BB92
asm/isr_bank_F974.s f_6BBE0
asm/isr_bank_F978.s f_6BC2E
asm/isr_bank_FADA.s f_6BD3A
asm/isr_bank_FAE0.s f_6BD82
asm/isr_bank_FAE0.s f_6BE82
align 0x4000
tables_c.c .. pc_6C000
jumptables iso9141_tx_fsm
tables_c.c .. pc_6C16A
jumptables sa_diag_flow_fsm
tables_c.c .. pc_6C198
jumptables obd_service_dispatch
tables_c.c .. pc_6C206
tables_c.c .. pc_6C212
tables_c.c .. pc_6C21B
jumptables obd_m06_tid02_reply obd_m06_tid05_reply obd_mode9_calid_reply obd_mode9_vin_reply base36_to_ascii
tables_c.c .. pc_6C2B2
jumptables tps_dual_ch_filter tps_ad_main
tables_c.c .. pc_6C448
jumptables anti_jerk_ignition_step
jumptables ee_load_cat_variant
tables_c.c .. pc_6C48C
jumptables can_rx_service_poll
jumptables lam_cat_monitor_fsm
tables_c.c .. pc_6C598
jumptables fmon_load_cond_fsm_diag ds2_read_adaptations ds2_write_adaptations ds2_read_values temp_adc_sample opstate_fan_or_aux_req
tables_c.c .. pc_6C66C
tables_c.c .. pc_6C678
tables_c.c .. pc_6C684
tables_c.c .. pc_6C690
tables_c.c .. pc_6C69C
tables_c.c .. pc_6C6A8
tables_c.c .. pc_6C6B2
jumptables knk_diag_window_update
tables_c.c .. pc_6C6CC
jumptables vlim_gear_ratio_calc
tables_c.c .. pc_6C700
jumptables fmon_misfire_cyl_check
tables_c.c .. pc_6C8BC
tables_c.c .. pc_6C8C8
jumptables isa_load_and_pvs_calc
tables_c.c .. pc_6C96A
tables_c.c .. pc_6CA66
jumptables camctl_position_ctrl
tables_c.c .. pc_6CA72
tables_c.c .. pc_6CA78
tables_c.c .. pc_6CA9C
tables_c.c .. pc_6CAA8
tables_c.c .. pc_6CAB4
tables_c.c .. pc_6CAB6
tables_c.c .. pc_6CACC
tables_c.c .. pc_6CACE
tables_c.c .. pc_6CAE4
jumptables vls_eol_rich_lean_test_step sens_o2_heater_diag
jumptables n_max_limit
tables_c.c .. pc_6CC14
jumptables lsh_heater_bank_fsm
tables_c.c .. pc_6CC60
jumptables load_model_airmass_calc
tables_c.c .. pc_6CCF4
jumptables lam_postcat_trim_update
jumptables opstate_full_load_and_ac_step
tables_c.c .. pc_6CEB0
jumptables map_sched_rr
tables_c.c .. pc_6CEEC
tables_c.c .. pc_6D064
jumptables lam_bank_ramp_update
jumptables vlim_wheel_speed_calc
tables_c.c .. pc_6D08E
tables_c.c .. pc_6D0A2
tables_c.c .. pc_6D124
tables_c.c .. pc_6D3FE
tables_c.c .. pc_6D6EB
tables_c.c .. pc_6D6F4
tables_c.c .. pc_6DE7A
crc16_ccitt.c .. pc_6DEFE
tables_c.c .. pc_6E0FE
tables_c.c .. pc_6E128
tables_c.c .. pc_6E15E
jumptables ccp_cmd_dispatch
tables_c.c .. pc_6E1AC
jumptables dmtl_main can_cyl_data_select sens_cyl_byte_copy_dispatch
jumptables hw_cc6_11_set_high hw_cc6_11_set_low hw_ign_capcom_ch_arm hw_ign_capcom_ch_off
tables_c.c .. pc_6E27A
tables_c.c .. pc_6E286
tables_c.c .. pc_6E28E
tables_c.c .. pc_6E2DA
tables_c.c .. pc_6E372
tables_c.c .. pc_6E3BE
tables_c.c .. pc_6E4BE
tables_c.c .. pc_6E4D2
jumptables sched_task_supply_mon
tables_c.c .. pc_6E4FE
tables_c.c .. pc_6E500
tables_c.c .. pc_6E556
tables_c.c .. pc_6E55C
tables_c.c .. pc_6E56E
tables_c.c .. pc_6E58E
tables_c.c .. pc_6E596
tables_c.c .. pc_6E5A0
tables_c.c .. pc_6E5D0
tables_c.c .. pc_6E5DC
tables_c.c .. pc_6E664
tables_c.c .. pc_6E669
tables_c.c .. pc_6E67A
jumptables f_65804 f_65A98 f_65D2C f_65FBC f_66250 f_664E4 f_66C08
jumptables f_683C6 f_68AEC f_69218 f_69946 f_6A06C f_6A79C f_6AECE
tables_c.c .. pc_6E80A
jumptables f_6AF6E f_6B076 f_6B2FA f_6B470 f_6B58C
tables_c.c .. pc_6E870
tables_c.c .. pc_6E876
tables_c.c .. pc_6E878
tables_c.c .. pc_6E87A
seg6.ds .. fill_6EA7A
tables_c.c .. pc_6ED00
seg6.ds .. fill_6ED4A
tables_c.c .. pc_6ED56
seg6.ds .. fill_6ED62
asm/vectors_6EE00.s f_6EE00
seg6.ds .. .trailer
tables_c.c .. pc_6FDDE
seg6.ds .. fill_6FE14
tables_c.c .. pc_6FEAA
seg6.ds .. fill_6FEB4
tables_c.c .. pc_6FFF0
seg6.ds .. fill_6FFF4
