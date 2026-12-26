#include "ms43.h"
#include "globals.h"
#include "generated/tables_c_data.h"

/* Segment 5 (physical 0xD0000-0xDFFFF) is not in the default DPP set; DPP3 is unused by the program tables. */
/* Zero sentinel word at the start of segment 5 (0x50000), where the program ROM-check range 4 and the
   code monitor range 0 start */
const uint16 seg5_start_zero[1] = {   /* 430069: 0x50000 */
	0x0000
};

/* Zero sentinel word after mon_l2_load_limit_step (0x53BF8), in front of the erased fill */
const uint16 mon0_end_zero[1] = {   /* 430069: 0x53BF8 */
	0x0000
};


typedef void (*tab_fn)(void);
extern _far void ds2_msg_service_poll(void); /* 430069: 0x62BCE */
extern _far void ds2_status_bits_latch(void); /* 430069: 0x62C36 */
#if SW_GEN < 430055
extern _far void f37_57FD2(void);
extern _far void f37_5803A(void);
#endif
struct tab_ccp { uint16 addr; uint8 seg; uint8 idx; uint16 flags; };
struct tab_fn_u16 { tab_fn fn; uint16 arg; };
struct tab_can_svc { tab_fn fn; uint16 w4; uint16 w6; uint8 b8; uint8 b9; uint8 b10; uint8 b11; };
struct tab_can_svc_tail { tab_fn fn; uint16 w4; uint16 w6; };
extern _far void cb_clear_x_e0b2(void); /* 430069: 0x11714 */
extern _far void cb_clr_fd0c_6_fb40(void); /* 430069: 0x1227E */
extern _far void cb_clr_fd0c_7_fb40(void); /* 430069: 0x12286 */
extern _far void cb_clr_fd0c_8_load_fb41(void); /* 430069: 0x1228E */
extern _far void init_sa_bank1_defaults(void); /* 430069: 0x13808 */
extern _far void init_sa_bank2_defaults(void); /* 430069: 0x13834 */
extern _far void flag_clr_fd0e_12(void); /* 430069: 0x13860 */
extern _far void cb_clr_fd0e_13(void); /* 430069: 0x13864 */
extern _far void cb_clr_fd10_8_fd0e_15(void); /* 430069: 0x13868 */
extern _far void cb_noop_1386e(void); /* 430069: 0x1386E */
extern _far void sa_noop_cb_0(void); /* 430069: 0x140FE */
extern _far void sa_noop_cb_1(void); /* 430069: 0x14100 */
extern _far void sa_noop_cb_2(void); /* 430069: 0x14102 */
extern _far void sa_noop_cb_3(void); /* 430069: 0x14104 */
extern _far void sa_noop_cb_4(void); /* 430069: 0x14106 */
extern _far void sa_noop_cb_5(void); /* 430069: 0x14108 */
extern _far void stub_noop_1709e(void); /* 430069: 0x1709E */
extern _far void f_170A0(void);
extern _far void f_170A2(void);
extern _far void cb_clr_fd14_347_fb51(void); /* 430069: 0x19A7A */
extern _far void cb_clear_v40480_pair(void); /* 430069: 0x243BC */
extern _far void fmon_flt097_reset_hook(void); /* 430069: 0x24436 */
extern _far void cb_lam_b0_clr_40cd4(void); /* 430069: 0x37FAC */
extern _far void cb_lam_b1_clr_40e42(void); /* 430069: 0x37FB2 */
extern _far void cb_lam_b0_clr_40cd6_8(void); /* 430069: 0x37FB8 */
extern _far void cb_lam_b1_clr_40e44_6(void); /* 430069: 0x37FC2 */
extern _far void cb_lam_noop_37fcc(void); /* 430069: 0x37FCC */
extern _far void cb_lam_noop_37fce(void); /* 430069: 0x37FCE */
extern _far void cb_lam_noop_37fd0(void); /* 430069: 0x37FD0 */
extern _far void cb_lam_noop_37fd2(void); /* 430069: 0x37FD2 */
extern _far void cb_lam_noop_37fd4(void); /* 430069: 0x37FD4 */
extern _far void cb_lam_noop_37fd6(void); /* 430069: 0x37FD6 */
extern _far void fmon_flt116_reset_hook(void); /* 430069: 0x3BED4 */
extern _far void fmon_noop_cb_3c458(void); /* 430069: 0x3C458 */
extern _far void fmon_noop_cb_3c45a(void); /* 430069: 0x3C45A */
extern _far void fmon_noop_cb_3c45c(void); /* 430069: 0x3C45C */
extern _far void fmon_noop_cb_3c45e(void); /* 430069: 0x3C45E */
extern _far void fmon_reset_cb_a(void); /* 430069: 0x3C460 */
extern _far void fmon_reset_cb_b(void); /* 430069: 0x3C466 */
extern _far void thr_flt9936_reload(void); /* 430069: 0x3F6EC */
extern _far void fmon_flt1210_reset_hook(void); /* 430069: 0x4262A */
extern _far void cb_clr_fd4a_9(void); /* 430069: 0x426CA */
extern _far void tco_v40450_diag_reset(void); /* 430069: 0x42722 */
extern _far void cb_clr_fd4a_11(void); /* 430069: 0x42748 */
extern _far void cb_clr_fd4a_12(void); /* 430069: 0x4274C */
extern _far void dmtl_diag_state_clear(void); /* 430069: 0x492FC */
extern _far void mon_l2_init_mirrors(void); /* 430069: 0x5353A */
extern _far void mon_l2_v40079_zero_cb(void); /* 430069: 0x53554 */
extern _far void init_xe1ae_can_defaults(void); /* 430069: 0x5613A */
extern _far void sens_tco_ex_plaus_reset(void); /* 430069: 0x5DF7C */
extern _far void ee_load_limit_calc(void); /* 430069: 0x10F24 */
extern _far void iso9141_tx_fsm(void); /* 430069: 0x1171A */
extern _far void task_queue_hi_push_iso(void); /* 430069: 0x11864 */
extern _far void mon_l2_torque_check(void); /* 430069: 0x11A1A */
extern _far void sens_period_to_rpm_calc(void); /* 430069: 0x129F6 */
extern _far void pedal_adc_read_and_limp(void); /* 430069: 0x12BC4 */
extern _far void pedal_supply_plaus_diag(void); /* 430069: 0x13162 */
extern _far void cb_noop_13870(void); /* 430069: 0x13870 */
extern _far void cb_clr_fd10_14(void); /* 430069: 0x13872 */
extern _far void tabcalc_load_torque_step(void); /* 430069: 0x170A4 */
extern _far void fuel_rpm_accum_event_push(void); /* 430069: 0x1887A */
extern _far void cb_clr_fd12_9(void); /* 430069: 0x19892 */
extern _far void vlim_cruise_ctrl_fsm(void); /* 430069: 0x1B3FC */
extern _far void cb_ac_delay_curve_arm(void); /* 430069: 0x1D296 */
extern _far void cb_ac_noop_1d2d6(void); /* 430069: 0x1D2D6 */
extern _far void cb_ac_relay_engage(void); /* 430069: 0x1D2D8 */
extern _far void cb_ac_relay_release(void); /* 430069: 0x1D2F8 */
extern _far void cb_ac_event_16_enqueue(void); /* 430069: 0x1D30C */
extern _far void cb_clr_fd9e_14(void); /* 430069: 0x1D33E */
extern _far void opstate_overrun_exit_a(void); /* 430069: 0x1D872 */
extern _far void opstate_overrun_exit_b(void); /* 430069: 0x1D8BE */
extern _far void flag_clr_fd1a_2(void); /* 430069: 0x1D95C */
extern _far void cb_clr_fd1a_4(void); /* 430069: 0x1D960 */
extern _far void cb_clr_fd1a_1(void); /* 430069: 0x1D964 */
extern _far void cal_blk_chk_slot(void); /* 430069: 0x1DCC8 */
extern _far void lam_cat_monitor_step(void); /* 430069: 0x1DD90 */
extern _far void f_1E1B8(void);
extern _far void task_queue_lo_push_2f(void); /* 430069: 0x1F076 */
extern _far void fuel_ecf_pwm_temp_step(void); /* 430069: 0x1F0AE */
extern _far void sfr_cc18_p82_disable(void); /* 430069: 0x1F444 */
extern _far void cp_diag_pwm_dispatch(void); /* 430069: 0x1F456 */
extern _far void flag_set_fd96_3(void); /* 430069: 0x1F5DA */
extern _far void ds2_rx_timeout_check(void); /* 430069: 0x1FAAE */
extern _far void f_1FB3E(void);
extern _far void cp_ctrl_main_step(void); /* 430069: 0x201AC */
extern _far void cp_diag_flags_clear(void); /* 430069: 0x20718 */
extern _far void cp_lam_diff_latch(void); /* 430069: 0x20756 */
extern _far void ee_cyl_adapt_step(void); /* 430069: 0x215D2 */
extern _far void fmon_crank_cam_step(void); /* 430069: 0x224FA */
extern _far void fmon_cam_sensor_step(void); /* 430069: 0x22522 */
extern _far void fmon_output_stage_diag(void); /* 430069: 0x22842 */
extern _far void flag_clr_fd26_10(void); /* 430069: 0x240B2 */
extern _far void ee_reset_cause_report(void); /* 430069: 0x244C8 */
extern _far void ign_angle_ramp_limit(void); /* 430069: 0x2C2E0 */
extern _far void flag_clr_fd32_14(void); /* 430069: 0x2D638 */
extern _far void ign_deacc_puc_dispatch(void); /* 430069: 0x2D7A8 */
extern _far void immo_timeout_fault_handle(void); /* 430069: 0x2E2DE */
extern _far void immo_exchange_start(void); /* 430069: 0x2E358 */
extern _far void fmon_mil_status_scan(void); /* 430069: 0x2FDB4 */
extern _far void task_queue_lo_push_18(void); /* 430069: 0x2FE9E */
extern _far void sys_startup_module_init(void); /* 430069: 0x30000 */
extern _far void sys_powerup_state_init(void); /* 430069: 0x30030 */
extern _far void task_queue_lo_push_21(void); /* 430069: 0x3179C */
extern _far void isa_adapt_limit_diag(void); /* 430069: 0x317D8 */
extern _far void sched_chain_isa_pwm_ctrl(void); /* 430069: 0x31916 */
extern _far void cb_clr_fd34_13(void); /* 430069: 0x31924 */
extern _far void idle_rpm_setpoint_calc(void); /* 430069: 0x32230 */
extern _far void isa_load_ref_gate(void); /* 430069: 0x32848 */
extern _far void flag_clr_fd36_10(void); /* 430069: 0x32884 */
extern _far void cb_set_fd36_13_clr_14(void); /* 430069: 0x32888 */
extern _far void vanos_bank_a_ctrl_init(void); /* 430069: 0x32C92 */
extern _far void flag_set_fd3a_1(void); /* 430069: 0x34BA2 */
extern _far void flag_set_fd3a_2(void); /* 430069: 0x34BA6 */
extern _far void flag_set_fd3c_13(void); /* 430069: 0x395A0 */
extern _far void cb_lam_b0_set_40c6a_b9(void); /* 430069: 0x3AF60 */
extern _far void cb_lam_b1_set_40dd8_b9(void); /* 430069: 0x3AF6A */
extern _far void cb_lam_b0_set_40c6a_b8(void); /* 430069: 0x3AF74 */
extern _far void cb_set_v40dd8_b8(void); /* 430069: 0x3AF7E */
extern _far void fmon_o2_heater_diag(void); /* 430069: 0x3BF6A */
extern _far void lam_postcat_trim_update(void); /* 430069: 0x3C5BA */
extern _far void cb_set_fd44_6(void); /* 430069: 0x3D6AC */
extern _far void f_3D88E(void);
extern _far void ee_event_3e_enqueue(void); /* 430069: 0x3D8E6 */
extern _far void ee_block_write_step(void); /* 430069: 0x3DB28 */
extern _far void ee_event_3f_enqueue(void); /* 430069: 0x3DBFA */
extern _far void sa_o2_response_diag(void); /* 430069: 0x3E464 */
extern _far void sa_valve_pump_ctrl_step(void); /* 430069: 0x3EC70 */
extern _far void sa_diag_active_step(void); /* 430069: 0x3ED54 */
extern _far void cb_sai_clr_e3ec_set_fdaa45(void); /* 430069: 0x3EDA2 */
extern _far void sa_flag_b_fdaa4_set(void); /* 430069: 0x3EDAC */
extern _far void sa_pump_relay_enable(void); /* 430069: 0x3EDB0 */
extern _far void sa_valve_diag_step(void); /* 430069: 0x3EDCC */
extern _far void sa_timer_delta_cb_a(void); /* 430069: 0x3EE10 */
extern _far void sa_timer_delta_cb_b(void); /* 430069: 0x3EE3C */
extern _far void task_queue_hi_push_sync(void); /* 430069: 0x3F044 */
extern _far void trace_event_14_enqueue(void); /* 430069: 0x3F290 */
extern _far void sched_task_slow_diag(void); /* 430069: 0x3F2C0 */
extern _far void sched_task_cyl_diag(void); /* 430069: 0x3F43E */
extern _far void sched_chain_ign_lam_diag(void); /* 430069: 0x3F53E */
extern _far void ds2_flash_timer_step(void); /* 430069: 0x3FAAC */
extern _far void flag_set_fd4a_14(void); /* 430069: 0x433D4 */
extern _far void f_433D8(void);
extern _far void flag_set_fd4a_15(void); /* 430069: 0x43D56 */
extern _far void f_4403C(void);
extern _far void task_ring_push_17(void); /* 430069: 0x441B4 */
extern _far void fuel_bank_adapt_step(void); /* 430069: 0x441EC */
extern _far void cb_v4046d_ff_clr_fd4e4(void); /* 430069: 0x453E8 */
extern _far void flag_set_fd4e_0(void); /* 430069: 0x45C36 */
extern _far void ccp_cmd_dispatch(void); /* 430069: 0x45D28 */
extern _far void task_queue_push_can_evt(void); /* 430069: 0x46BEC */
extern _far void can_ch_cur_pend_set(void); /* 430069: 0x46D08 */
extern _far void can_ch6_pend_set(void); /* 430069: 0x46D24 */
extern _far void can_tx_service_poll(void); /* 430069: 0x46D38 */
extern _far void can_pend_mask_dispatch(void); /* 430069: 0x46D88 */
extern _far void mon_l2_sched_round_robin(void); /* 430069: 0x5326E */
extern _far void can_rx_service_poll(void); /* 430069: 0x543F4 */
extern _far void can_rx_slot1_process(void); /* 430069: 0x5599C */
extern _far void cb_req_flags_delay_collect(void); /* 430069: 0x57E78 */
extern _far void cb_clr_fd2a12_fd4612(void); /* 430069: 0x57EB2 */
extern _far void sched_set_relay_hold_bit(void); /* 430069: 0x580BE */
extern _far void sched_o2_heater_pwm_task(void); /* 430069: 0x580DE */
extern _far void sys_ee_fault_flags_update(void); /* 430069: 0x582DE */
extern _far void sched_task_watchdog_tick(void); /* 430069: 0x584D8 */
extern _far void f_58504(void);
extern _far void sched_task_100ms_engine(void); /* 430069: 0x58740 */
extern _far void sched_task_air_load(void); /* 430069: 0x58A18 */
extern _far void sched_task_o2_heater_env(void); /* 430069: 0x58A56 */
extern _far void cb_thr_tps_filter_and_pid(void); /* 430069: 0x58B00 */
extern _far void cb_thr_safety_fault_diag(void); /* 430069: 0x58B0A */
extern _far void cb_thr_tps_pos_plaus_diag(void); /* 430069: 0x58B10 */
extern _far void lam_bank_ctrl_step(void); /* 430069: 0x59630 */
extern _far void lam_ctrl_main_step(void); /* 430069: 0x59842 */
extern _far void lam_sensor_diag_step(void); /* 430069: 0x59E68 */
extern _far void lam_bank_trim_clamp_step(void); /* 430069: 0x5A376 */
extern _far void cb_clr_fd3e_9_12(void); /* 430069: 0x5A844 */
extern _far void cb_clr_fda8_1(void); /* 430069: 0x5A84A */
extern _far void cb_clr_fda8_4(void); /* 430069: 0x5AC70 */
extern _far void cb_clr_v40dac_if_idle(void); /* 430069: 0x5AD7A */
extern _far void cb_clr_v40f1a_if_idle(void); /* 430069: 0x5AD8E */
extern _far void flag_set_fd3e_15(void); /* 430069: 0x5ADE6 */
extern _far void cb_clr_fdac_5(void); /* 430069: 0x5D668 */
extern _far void cb_clr_fd52_13_14_e3c6(void); /* 430069: 0x5D81E */
extern _far void flag_clr_fd52_14(void); /* 430069: 0x5D828 */
extern _far void flag_clr_fd52_10(void); /* 430069: 0x5D976 */
extern _far void flag_set_fd52_11(void); /* 430069: 0x5DA40 */
extern _far void iga_ch3_delay_step(void); /* 430069: 0x5DA44 */
extern _far void fuel_rom_chk_step(void); /* 430069: 0x5FB80 */
extern _far void mon_l2_watchdog_step(void); /* 430069: 0x609D2 */
extern _far void sched_task_supply_mon(void); /* 430069: 0x6184E */
extern _far void can_service_e436_step(void); /* 430069: 0x61B7C */
extern _far void can_startup_timer_1f(void); /* 430069: 0x62AD6 */
extern _far void can_send_msg_30(void); /* 430069: 0x62C42 */
#if SW_GEN >= 430055
extern _far void f_2DB9E(void);
extern _far void idle_set_v401f1_1(void); /* 430069: 0x31A30 */
extern _far void cb_clr_fd38_9(void); /* 430069: 0x328BA */
#endif
#if SW_GEN < 430055
extern _far void f37_35A7A(void);
extern _far void f37_3FA8C(void);
#endif

/* Constant tables of the program area (typed, read by their address): the linker places each at the slot of the
   carved data it replaces (link/ms43<version>.ld, `tables_c.c .. pc_<HEX>`). */


#if SW_GEN >= 430055
const uint8 tab_6C000[346] = {   /* 430069: 0x6C000 */
	GEN_tab_6C000
};
#else
const uint8 tab_6C000[286] = {   /* 430069: 0x6C000 */
	GEN_tab_6C000
};
#endif

#if SW_VARIANT_70
const struct {
	uint8 b_0[24];
	uint32 u_1;
	uint8 b_2[102];
} tab_6DE7C = {   /* 430069: 0x6DE7C */
	{ GEN_tab_6DE7A_b_0 },
	GEN_tab_6DE7A_u_1,
	{ GEN_tab_6DE7A_b_2 },
};

const struct tab_ccp tab_6E0FE[7] = {   /* 430069: 0x6E0FE */
	GEN_tab_6E0FE
};

const uint16 tab_6E128[27] = {   /* 430069: 0x6E128 */
	GEN_tab_6E128
};

const uint8 tab_6E15E[8] = {   /* 430069: 0x6E15E */
	GEN_tab_6E15E
};

const uint32 tab_6E1AC[9] = {   /* 430069: 0x6E1AC */
	GEN_tab_6E1AC_69
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C16A[36] = {   /* 430069: 0x6C16A */
	GEN_tab_6C16A
};
#else
const uint8 tab_6C16A[36] = {   /* 430069: 0x6C16A */
	GEN_tab_6C16A
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C198[26] = {   /* 430069: 0x6C198 */
	GEN_tab_6C198
};
#else
const uint8 tab_6C198[26] = {   /* 430069: 0x6C198 */
	GEN_tab_6C198
};
#endif

#if SW_GEN >= 430066
const uint8 tab_6C206[12] = {   /* 430069: 0x6C206 */
	GEN_tab_6C206
};
#else
const uint8 tab_6C206[10] = {   /* 430069: 0x6C206 */
	GEN_tab_6C206
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C212[9] = {   /* 430069: 0x6C212 */
	GEN_tab_6C212
};
#else
const uint8 tab_6C212[9] = {   /* 430069: 0x6C212 */
	GEN_tab_6C212
};
#endif

#if SW_GEN >= 430066
const uint8 tab_6C21B[9] = {   /* 430069: 0x6C21B */
	GEN_tab_6C21B
};
#else
const uint8 tab_6C21B[7] = {   /* 430069: 0x6C21B */
	GEN_tab_6C21B
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C2B2[364] = {   /* 430069: 0x6C2B2 */
	GEN_tab_6C2B2
};
#else
const uint8 tab_6C2B2[184] = {   /* 430069: 0x6C2B2 */
	GEN_tab_6C2B2
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C448[32] = {   /* 430069: 0x6C448 */
	GEN_tab_6C448
};
#else
const uint8 tab_6C448[32] = {   /* 430069: 0x6C448 */
	GEN_tab_6C448
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C48C[248] = {   /* 430069: 0x6C48C */
	GEN_tab_6C48C
};
#else
const uint8 tab_6C48C[248] = {   /* 430069: 0x6C48C */
	GEN_tab_6C48C
};
#endif

/* 0x6C598: three words (0x0200, 0x0800, 0x2000), then 18 far pointers into the calibration area; the switch table
   of fmon_load_cond_fsm_diag follows. */
#if SW_GEN >= 430055
const uint8 tab_6C598[78] = {   /* 430069: 0x6C598 */
	GEN_tab_6C598
};
#else
const uint8 tab_6C598[78] = {   /* 430069: 0x6C598 */
	GEN_tab_6C598
};
#endif

const uint8 tab_6C66C[12] = {   /* 430069: 0x6C66C */
	GEN_tab_6C66C
};

const uint8 tab_6C678[12] = {   /* 430069: 0x6C678 */
	GEN_tab_6C678
};

const uint8 tab_6C684[12] = {   /* 430069: 0x6C684 */
	GEN_tab_6C684
};

const uint8 tab_6C690[12] = {   /* 430069: 0x6C690 */
	GEN_tab_6C690
};

const uint8 tab_6C69C[12] = {   /* 430069: 0x6C69C */
	GEN_tab_6C69C
};

const uint16 tab_6C6A8[5] = {   /* 430069: 0x6C6A8 */
	GEN_tab_6C6A8
};

#if SW_GEN >= 430055
const uint8 tab_6C6B2[14] = {   /* 430069: 0x6C6B2 */
	GEN_tab_6C6B2
};

/* 0x6C6C0: knk_diag_window_update jump table (12 bytes) */

#if SW_GEN >= 430055 && SW_GEN < 430066
const uint8 tab_6C6CC[16] = {   /* 430069: 0x6C6CC */
	GEN_tab_6C6CC
};
#else
const uint8 tab_6C6CC[36] = {   /* 430069: 0x6C6CC */
	GEN_tab_6C6CC
};
#endif

/* 0x6C6F0: vlim_gear_ratio_calc jump table (16 bytes) */

#if SW_GEN >= 430055 && SW_GEN < 430064
const uint8 tab_6C700[412] = {   /* 430069: 0x6C700 */
	GEN_tab_6C700
};
#else
const uint8 tab_6C700[432] = {   /* 430069: 0x6C700 */
	GEN_tab_6C700
};
#endif

/* 0x6C8B0: fmon_misfire_cyl_check jump table (12 bytes) */

const uint8 tab_6C8BC[12] = {   /* 430069: 0x6C8BC */
	GEN_tab_6C8BC
};

const uint32 tab_6C8C8[37] = {   /* 430069: 0x6C8C8 */
	GEN_tab_6C8C8
};
#else
const uint8 tab_6C6B2[2] = {   /* 430069: 0x6C6B2 */
	GEN_tab_6C6B2
};

/* 430037 0x6C538: f37_2A082 (knk_diag_window_update) jump table (12 bytes) */

const uint8 tab_6C6CC[372] = {   /* 430069: 0x6C6CC; 430037 0x6C544 */
	GEN_tab_6C6CC
};

/* 0x6C8B0 (430037 0x6C6B8): fmon_misfire_cyl_check jump table (12 bytes) */

const uint8 tab_6C8BC[360] = {   /* 430069: 0x6C8BC */
	GEN_tab_6C8BC
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6C96A[252] = {   /* 430069: 0x6C96A */
	GEN_tab_6C96A
};
#endif

const uint8 tab_6CA66[2] = {   /* 430069: 0x6CA66 */
	GEN_tab_6CA66
};

const uint8 tab_6CA72[6] = {   /* 430069: 0x6CA72 */
	GEN_tab_6CA72
};

const uint16 tab_6CA78[18] = {   /* 430069: 0x6CA78 */
	GEN_tab_6CA78
};

const uint16 tab_6CA9C[6] = {   /* 430069: 0x6CA9C */
	GEN_tab_6CA9C
};

const uint16 tab_6CAA8[6] = {   /* 430069: 0x6CAA8 */
	GEN_tab_6CAA8
};

#if SW_GEN >= 430055
const uint16 tab_6CAB4[1] = {   /* 430069: 0x6CAB4 */
	GEN_tab_6CAB4
};
#else
const uint16 tab_6CAB4[1] = {   /* 430069: 0x6CAB4 */
	GEN_tab_6CAB4
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6CAB6[11] = {   /* 430069: 0x6CAB6 */
	GEN_tab_6CAB6
};
#else
const uint16 tab_6CAB6[11] = {   /* 430069: 0x6CAB6 */
	GEN_tab_6CAB6
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6CACC[1] = {   /* 430069: 0x6CACC */
	GEN_tab_6CACC
};
#else
const uint16 tab_6CACC[1] = {   /* 430069: 0x6CACC */
	GEN_tab_6CACC
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6CACE[11] = {   /* 430069: 0x6CACE */
	GEN_tab_6CACE
};
#else
const uint16 tab_6CACE[11] = {   /* 430069: 0x6CACE */
	GEN_tab_6CACE
};
#endif

#if SW_GEN >= 430064
const uint16 tab_6CAE4[136] = {   /* 430069: 0x6CAE4 */
	GEN_tab_6CAE4
};
#elif SW_GEN >= 430055
const uint16 tab_6CAE4[124] = {   /* 430069: 0x6CAE4 */
	GEN_tab_6CAE4
};
#else
const uint16 tab_6CAE4[120] = {   /* 430069: 0x6CAE4 */
	GEN_tab_6CAE4
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6CC14[24] = {   /* 430069: 0x6CC14 */
	GEN_tab_6CC14
};
#else
const uint16 tab_6CC14[24] = {   /* 430069: 0x6CC14 */
	GEN_tab_6CC14
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6CC60[66] = {   /* 430069: 0x6CC60 */
	GEN_tab_6CC60
};
#else
const uint16 tab_6CC60[66] = {   /* 430069: 0x6CC60 */
	GEN_tab_6CC60
};
#endif

#if SW_GEN >= 430064
const uint16 tab_6CCF4[198] = {   /* 430069: 0x6CCF4 */
	GEN_tab_6CCF4
};
#elif SW_GEN >= 430055
const uint16 tab_6CCF4[162] = {   /* 430069: 0x6CCF4 */
	GEN_tab_6CCF4
};
#else
const uint16 tab_6CCF4[54] = {   /* 430069: 0x6CCF4 */
	GEN_tab_6CCF4
};
#endif

#if SW_GEN >= 430069
const uint8 tab_6CEB0[50] = {   /* 430069: 0x6CEB0 */
	GEN_tab_6CEB0
};
#else
const uint8 tab_6CEB0[42] = {   /* 430069: 0x6CEB0 */
	GEN_tab_6CEB0
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6CEEC[376] = {   /* 430069: 0x6CEEC */
	GEN_tab_6CEEC
};
#else
const uint8 tab_6CEEC[376] = {   /* 430069: 0x6CEEC */
	GEN_tab_6CEEC
};
#endif

const uint8 tab_6D064[6] = {   /* 430069: 0x6D064 */
	GEN_tab_6D064
};

#if SW_GEN >= 430055
const uint8 tab_6D08E[20] = {   /* 430069: 0x6D08E */
	GEN_tab_6D08E
};
#else
const uint8 tab_6D08E[20] = {   /* 430069: 0x6D08E */
	GEN_tab_6D08E
};
#endif

#if SW_GEN >= 430066
const uint16 tab_6D0A2[65] = {   /* 430069: 0x6D0A2 */
	GEN_tab_6D0A2
};
#else
const uint16 tab_6D0A2[109] = {   /* 430069: 0x6D0A2 */
	GEN_tab_6D0A2
};
#endif


#if SW_GEN >= 430066
const struct {
	tab_fn fn_0;
	uint8 b_1[18];
	tab_fn fn_2;
	uint8 b_3[18];
	tab_fn fn_4;
	uint8 b_5[18];
	tab_fn fn_6;
	uint8 b_7[18];
	tab_fn fn_8;
	uint8 b_9[62];
	tab_fn fn_10;
	uint8 b_11[18];
	tab_fn fn_12;
	uint8 b_13[84];
	tab_fn fn_14;
	uint8 b_15[62];
	tab_fn fn_16;
	uint8 b_17[40];
	tab_fn fn_18;
	uint8 b_19[40];
	tab_fn fn_20;
	uint8 b_21[40];
	tab_fn fn_22;
	uint8 b_23[40];
	tab_fn fn_24;
	uint8 b_25[150];
	tab_fn fn_26;
	uint8 b_27[18];
	tab_fn fn_28;
	uint8 b_29[40];
	tab_fn fn_30;
} tab_6D124 = {   /* 430069: 0x6D124 */
	cb_clr_fd4a_12,
	{ GEN_tab_6D124_b_1 },
	tco_v40450_diag_reset,
	{ GEN_tab_6D124_b_3 },
	cb_clr_fd4a_11,
	{ GEN_tab_6D124_b_5 },
	fmon_flt1210_reset_hook,
	{ GEN_tab_6D124_b_7 },
	cb_clr_fd4a_9,
	{ GEN_tab_6D124_b_9 },
	sens_tco_ex_plaus_reset,
	{ GEN_tab_6D124_b_11 },
	cb_lam_b0_clr_40cd6_8,
	{ GEN_tab_6D124_b_13 },
	cb_lam_b1_clr_40e44_6,
	{ GEN_tab_6D124_b_15 },
	cb_lam_noop_37fcc,
	{ GEN_tab_6D124_b_17 },
	cb_lam_noop_37fce,
	{ GEN_tab_6D124_b_19 },
	cb_lam_noop_37fd0,
	{ GEN_tab_6D124_b_21 },
	cb_lam_noop_37fd2,
	{ GEN_tab_6D124_b_23 },
	cb_lam_b0_clr_40cd4,
	{ GEN_tab_6D124_b_25 },
	cb_lam_noop_37fd4,
	{ GEN_tab_6D124_b_27 },
	cb_lam_noop_37fd6,
	{ GEN_tab_6D124_b_29 },
	cb_lam_b1_clr_40e42,
};
#elif SW_GEN >= 430055
const struct {
	tab_fn fn_0;
	uint8 b_1[84];
	tab_fn fn_2;
	uint8 b_3[62];
	tab_fn fn_4;
	uint8 b_5[40];
	tab_fn fn_6;
	uint8 b_7[40];
	tab_fn fn_8;
	uint8 b_9[40];
	tab_fn fn_10;
	uint8 b_11[40];
	tab_fn fn_12;
	uint8 b_13[150];
	tab_fn fn_14;
	uint8 b_15[18];
	tab_fn fn_16;
	uint8 b_17[40];
	tab_fn fn_18;
} tab_6D124 = {   /* 430069: 0x6D124 */
	cb_lam_b0_clr_40cd6_8,
	{ GEN_tab_6D124_b_1 },
	cb_lam_b1_clr_40e44_6,
	{ GEN_tab_6D124_b_3 },
#if SW_GEN >= 430064
	cb_lam_noop_37fcc,
	{ GEN_tab_6D124_b_5 },
	cb_lam_noop_37fce,
	{ GEN_tab_6D124_b_7 },
	cb_lam_noop_37fd0,
	{ GEN_tab_6D124_b_9 },
	cb_lam_noop_37fd2,
	{ GEN_tab_6D124_b_11 },
	cb_lam_b0_clr_40cd4,
	{ GEN_tab_6D124_b_13 },
	cb_lam_noop_37fd4,
	{ GEN_tab_6D124_b_15 },
	cb_lam_noop_37fd6,
#else
	cb_lam_noop_37fce,
	{ GEN_tab_6D124_b_5 },
	cb_lam_noop_37fd0,
	{ GEN_tab_6D124_b_7 },
	cb_lam_noop_37fd2,
	{ GEN_tab_6D124_b_9 },
	cb_lam_noop_37fd4,
	{ GEN_tab_6D124_b_11 },
	cb_lam_b0_clr_40cd4,
	{ GEN_tab_6D124_b_13 },
	cb_lam_noop_37fd6,
	{ GEN_tab_6D124_b_15 },
	cb_lam_noop_37fcc,
#endif
	{ GEN_tab_6D124_b_17 },
	cb_lam_b1_clr_40e42,
};
#else
const struct {
	tab_fn fn_0;
	uint8 b_1[84];
	tab_fn fn_2;
	uint8 b_3[62];
	tab_fn fn_4;
	uint8 b_5[40];
	tab_fn fn_6;
	uint8 b_7[40];
	tab_fn fn_8;
	uint8 b_9[40];
	tab_fn fn_10;
	uint8 b_11[40];
	tab_fn fn_12;
	uint8 b_13[150];
	tab_fn fn_14;
	uint8 b_15[18];
	tab_fn fn_16;
	uint8 b_17[40];
	tab_fn fn_18;
} tab_6D124 = {   /* 430069: 0x6D124 */
	cb_lam_b0_clr_40cd6_8,
	{ GEN_tab_6D124_b_1 },
	cb_lam_b1_clr_40e44_6,
	{ GEN_tab_6D124_b_3 },
	cb_lam_noop_37fcc,
	{ GEN_tab_6D124_b_5 },
	cb_lam_noop_37fce,
	{ GEN_tab_6D124_b_7 },
	cb_lam_noop_37fd0,
	{ GEN_tab_6D124_b_9 },
	cb_lam_noop_37fd2,
	{ GEN_tab_6D124_b_11 },
	cb_lam_b0_clr_40cd4,
	{ GEN_tab_6D124_b_13 },
	cb_lam_noop_37fd4,
	{ GEN_tab_6D124_b_15 },
	cb_lam_noop_37fd6,
	{ GEN_tab_6D124_b_17 },
	cb_lam_b1_clr_40e42,
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6D3FE[749] = {   /* 430069: 0x6D3FE */
	GEN_tab_6D3FE
};
#else
const uint8 tab_6D3FE[749] = {   /* 430069: 0x6D3FE */
	GEN_tab_6D3FE
};
#endif

const uint8 tab_6D6EB[9] = {   /* 430069: 0x6D6EB */
	GEN_tab_6D6EB
};


#if SW_GEN >= 430055
const struct {
	uint8 b_0[8];
	tab_fn fn_1;
	uint8 b_2[502];
	tab_fn fn_3;
	uint8 b_4[18];
	tab_fn fn_5;
	uint8 b_6[18];
	tab_fn fn_7;
	uint8 b_8[18];
	tab_fn fn_9;
	uint8 b_10[106];
	tab_fn fn_11;
	uint8 b_12[18];
	tab_fn fn_13;
	uint8 b_14[18];
	tab_fn fn_15;
	uint8 b_16[40];
	tab_fn fn_17;
	uint8 b_18[18];
	tab_fn fn_19;
	uint8 b_20[18];
	tab_fn fn_21;
	uint8 b_22[18];
	tab_fn fn_23;
	uint8 b_24[40];
	tab_fn fn_25;
	uint8 b_26[18];
	tab_fn fn_27;
	uint8 b_28[18];
	tab_fn fn_29;
	uint8 b_30[238];
	tab_fn fn_31;
	uint8 b_32[18];
	tab_fn fn_33;
	uint8 b_34[18];
	tab_fn fn_35;
	uint8 b_36[18];
	tab_fn fn_37;
	uint8 b_38[18];
	tab_fn fn_39;
	uint8 b_40[18];
	tab_fn fn_41;
	uint8 b_42[62];
	tab_fn fn_43;
	uint8 b_44[18];
	tab_fn fn_45;
	uint8 b_46[18];
	tab_fn fn_47;
	uint8 b_48[18];
	tab_fn fn_49;
	uint8 b_50[18];
	tab_fn fn_51;
	uint8 b_52[18];
	tab_fn fn_53;
	uint8 b_54[18];
	tab_fn fn_55;
	uint8 b_56[18];
	tab_fn fn_57;
	uint8 b_58[18];
	tab_fn fn_59;
	uint8 b_60[106];
	tab_fn fn_61;
	uint8 b_62[18];
	tab_fn fn_63;
	uint8 b_64[18];
	tab_fn fn_65;
	uint8 b_66[18];
	tab_fn fn_67;
	uint8 b_68[84];
	tab_fn fn_69;
#if SW_GEN >= 430055 && SW_GEN < 430066
	uint8 b_70[18];
	tab_fn fn_73;
	uint8 b_74[22];
#else
	uint8 b_70[40];
	tab_fn fn_71;
	uint8 b_72[18];
	tab_fn fn_73;
	uint8 b_74[66];
#endif
} tab_6D6F4 = {   /* 430069: 0x6D6F4 */
	{ GEN_tab_6D6F4_b_0 },
	cb_clear_v40480_pair,
	{ GEN_tab_6D6F4_b_2 },
	fmon_flt097_reset_hook,
	{ GEN_tab_6D6F4_b_4 },
	init_sa_bank1_defaults,
	{ GEN_tab_6D6F4_b_6 },
	init_sa_bank2_defaults,
	{ GEN_tab_6D6F4_b_8 },
	cb_noop_1386e,
	{ GEN_tab_6D6F4_b_10 },
	cb_clr_fd10_8_fd0e_15,
	{ GEN_tab_6D6F4_b_12 },
	flag_clr_fd0e_12,
	{ GEN_tab_6D6F4_b_14 },
	cb_clr_fd0e_13,
	{ GEN_tab_6D6F4_b_16 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_18 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_20 },
	cb_clr_fd0c_6_fb40,
	{ GEN_tab_6D6F4_b_22 },
	cb_clr_fd0c_7_fb40,
	{ GEN_tab_6D6F4_b_24 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_26 },
	cb_clear_x_e0b2,
	{ GEN_tab_6D6F4_b_28 },
	fmon_flt116_reset_hook,
	{ GEN_tab_6D6F4_b_30 },
	fmon_noop_cb_3c458,
	{ GEN_tab_6D6F4_b_32 },
	fmon_noop_cb_3c45a,
	{ GEN_tab_6D6F4_b_34 },
	fmon_noop_cb_3c45c,
	{ GEN_tab_6D6F4_b_36 },
	fmon_noop_cb_3c45e,
	{ GEN_tab_6D6F4_b_38 },
	fmon_reset_cb_a,
	{ GEN_tab_6D6F4_b_40 },
	fmon_reset_cb_b,
	{ GEN_tab_6D6F4_b_42 },
	stub_noop_1709e,
	{ GEN_tab_6D6F4_b_44 },
	f_170A0,
	{ GEN_tab_6D6F4_b_46 },
	f_170A2,
	{ GEN_tab_6D6F4_b_48 },
	sa_noop_cb_0,
	{ GEN_tab_6D6F4_b_50 },
	sa_noop_cb_1,
	{ GEN_tab_6D6F4_b_52 },
	sa_noop_cb_2,
	{ GEN_tab_6D6F4_b_54 },
	sa_noop_cb_3,
	{ GEN_tab_6D6F4_b_56 },
	sa_noop_cb_4,
	{ GEN_tab_6D6F4_b_58 },
	sa_noop_cb_5,
	{ GEN_tab_6D6F4_b_60 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_62 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_64 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_66 },
	mon_l2_init_mirrors,
	{ GEN_tab_6D6F4_b_68 },
	dmtl_diag_state_clear,
	{ GEN_tab_6D6F4_b_70 },
#if SW_GEN >= 430066
	thr_flt9936_reload,
	{ GEN_tab_6D6F4_b_72 },
#endif
	init_xe1ae_can_defaults,
	{ GEN_tab_6D6F4_b_74 },
};
#else
const struct {
	uint8 b_0[8];
	tab_fn fn_1;
	uint8 b_2[458];
	tab_fn fn_3;
	uint8 b_4[18];
	tab_fn fn_5;
	uint8 b_6[18];
	tab_fn fn_7;
	uint8 b_8[18];
	tab_fn fn_9;
	uint8 b_10[106];
	tab_fn fn_11;
	uint8 b_12[18];
	tab_fn fn_13;
	uint8 b_14[18];
	tab_fn fn_15;
	uint8 b_16[40];
	tab_fn fn_17;
	uint8 b_18[18];
	tab_fn fn_19;
	uint8 b_20[18];
	tab_fn fn_21;
	uint8 b_22[18];
	tab_fn fn_23;
	uint8 b_24[18];
	tab_fn fn_25;
	uint8 b_26[18];
	tab_fn fn_27;
	uint8 b_28[18];
	tab_fn fn_29;
	uint8 b_30[18];
	tab_fn fn_31;
	uint8 b_32[238];
	tab_fn fn_33;
	uint8 b_34[18];
	tab_fn fn_35;
	uint8 b_36[18];
	tab_fn fn_37;
	uint8 b_38[18];
	tab_fn fn_39;
	uint8 b_40[18];
	tab_fn fn_41;
	uint8 b_42[18];
	tab_fn fn_43;
	uint8 b_44[128];
	tab_fn fn_45;
	uint8 b_46[18];
	tab_fn fn_47;
	uint8 b_48[18];
	tab_fn fn_49;
	uint8 b_50[18];
	tab_fn fn_51;
	uint8 b_52[18];
	tab_fn fn_53;
	uint8 b_54[18];
	tab_fn fn_55;
	uint8 b_56[106];
	tab_fn fn_57;
	uint8 b_58[18];
	tab_fn fn_59;
	uint8 b_60[18];
	tab_fn fn_61;
	uint8 b_62[18];
	tab_fn fn_63;
	uint8 b_64[84];
	tab_fn fn_65;
} tab_6D6F4 = {   /* 430069: 0x6D6F4 */
	{ GEN_tab_6D6F4_b_0 },
	cb_clear_v40480_pair,
	{ GEN_tab_6D6F4_b_2 },
	fmon_flt097_reset_hook,
	{ GEN_tab_6D6F4_b_4 },
	init_sa_bank1_defaults,
	{ GEN_tab_6D6F4_b_6 },
	init_sa_bank2_defaults,
	{ GEN_tab_6D6F4_b_8 },
	cb_noop_1386e,
	{ GEN_tab_6D6F4_b_10 },
	cb_clr_fd10_8_fd0e_15,
	{ GEN_tab_6D6F4_b_12 },
	flag_clr_fd0e_12,
	{ GEN_tab_6D6F4_b_14 },
	cb_clr_fd0e_13,
	{ GEN_tab_6D6F4_b_16 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_18 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_20 },
	cb_clr_fd0c_6_fb40,
	{ GEN_tab_6D6F4_b_22 },
	cb_clr_fd0c_7_fb40,
	{ GEN_tab_6D6F4_b_24 },
	cb_clr_fd0c_8_load_fb41,
	{ GEN_tab_6D6F4_b_26 },
	cb_clr_fd14_347_fb51,
	{ GEN_tab_6D6F4_b_28 },
	cb_clear_x_e0b2,
	{ GEN_tab_6D6F4_b_30 },
	fmon_flt116_reset_hook,
	{ GEN_tab_6D6F4_b_32 },
	fmon_noop_cb_3c458,
	{ GEN_tab_6D6F4_b_34 },
	fmon_noop_cb_3c45a,
	{ GEN_tab_6D6F4_b_36 },
	fmon_noop_cb_3c45c,
	{ GEN_tab_6D6F4_b_38 },
	fmon_noop_cb_3c45e,
	{ GEN_tab_6D6F4_b_40 },
	fmon_reset_cb_a,
	{ GEN_tab_6D6F4_b_42 },
	fmon_reset_cb_b,
	{ GEN_tab_6D6F4_b_44 },
	sa_noop_cb_0,
	{ GEN_tab_6D6F4_b_46 },
	sa_noop_cb_1,
	{ GEN_tab_6D6F4_b_48 },
	sa_noop_cb_2,
	{ GEN_tab_6D6F4_b_50 },
	sa_noop_cb_3,
	{ GEN_tab_6D6F4_b_52 },
	sa_noop_cb_4,
	{ GEN_tab_6D6F4_b_54 },
	sa_noop_cb_5,
	{ GEN_tab_6D6F4_b_56 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_58 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_60 },
	mon_l2_v40079_zero_cb,
	{ GEN_tab_6D6F4_b_62 },
	mon_l2_init_mirrors,
	{ GEN_tab_6D6F4_b_64 },
	dmtl_diag_state_clear,
};
#endif

#if SW_VARIANT_70
const uint16 tab_6DE7A[1] = {   /* 430069: 0x6DE7A */
	0x03DA
};

const uint32 tab_6E1D0[15] = {   /* 430069: 0x6E1D0 */
	GEN_tab_6E1D0_70
};
#else
#if SW_GEN >= 430055
const struct {
	uint8 b_0[26];
	uint32 u_1;
	uint8 b_2[102];
} tab_6DE7A = {   /* 430069: 0x6DE7A */
	{ GEN_tab_6DE7A_b_0 },
	GEN_tab_6DE7A_u_1,
	{ GEN_tab_6DE7A_b_2 },
};
#else
const struct {
	uint8 b_0[26];
	uint32 u_1;
	uint8 b_2[102];
} tab_6DE7A = {   /* 430069: 0x6DE7A */
	{ GEN_tab_6DE7A_b_0 },
	GEN_tab_6DE7A_u_1,
	{ GEN_tab_6DE7A_b_2 },
};
#endif

const struct tab_ccp tab_6E0FE[7] = {   /* 430069: 0x6E0FE */
	GEN_tab_6E0FE
};

const uint16 tab_6E128[27] = {   /* 430069: 0x6E128 */
	GEN_tab_6E128
};

#if SW_GEN >= 430055
const uint8 tab_6E15E[8] = {   /* 430069: 0x6E15E */
	GEN_tab_6E15E
};

/* 0x6E166: ccp_cmd_dispatch jump table (70 bytes); the table runs on to 0x6E1AC, over carved objects wt_6E18E .. s_6E1A3 */

#if SW_GEN >= 430055 && SW_GEN < 430066
const uint32 tab_6E1AC[24] = {   /* 430069: 0x6E1AC */
	GEN_tab_6E1AC_69
};
#else
const uint32 tab_6E1AC[27] = {   /* 430069: 0x6E1AC */
	GEN_tab_6E1AC_69
};
#endif
#else
const uint8 tab_6E15E[8] = {   /* 430069: 0x6E15E */
	GEN_tab_6E15E
};

/* 0x6E166 (430037 0x6DCBA): ccp_cmd_dispatch jump table (70 bytes) */

const uint8 tab_6E1AC[88] = {   /* 430069: 0x6E1AC; 430037 0x6DD00 */
	GEN_tab_6E1AC_37
};
#endif
#endif

const uint16 tab_6E27A[6] = {   /* 430069: 0x6E27A */
	GEN_tab_6E27A
};

const tab_fn tab_6E286[2] = {   /* 430069: 0x6E286 */
	ee_event_3e_enqueue, ee_event_3f_enqueue
};

const tab_fn tab_6E28E[19] = {   /* 430069: 0x6E28E */
	sys_ee_fault_flags_update, isa_load_ref_gate, flag_clr_fd36_10, cb_set_fd36_13_clr_14,
	cb_clr_fda8_4, cb_ac_relay_engage, cb_ac_relay_release, sa_pump_relay_enable,
	ds2_rx_timeout_check, cb_clr_fd2a12_fd4612, opstate_overrun_exit_a, opstate_overrun_exit_b,
	cb_clr_fd1a_4, cb_clr_fd1a_1, task_queue_hi_push_iso, cb_clr_fd12_9,
	flag_clr_fd32_14, cb_noop_13870, flag_set_fd4e_0
};

#if SW_GEN >= 430055
const tab_fn tab_6E2DA[38] = {   /* 430069: 0x6E2DA */
	sched_set_relay_hold_bit, flag_clr_fd52_14, cp_lam_diff_latch, cb_ac_noop_1d2d6,
	cb_ac_event_16_enqueue, cb_clr_fd52_13_14_e3c6, flag_set_fd4a_15, task_ring_push_17,
	task_queue_lo_push_18, flag_clr_fd52_10, flag_set_fd52_11, iga_ch3_delay_step,
	ign_deacc_puc_dispatch, cb_clr_fd34_13, flag_set_fd3e_15, cb_clr_fda8_1,
	flag_set_fd3c_13, sa_diag_active_step, sa_valve_pump_ctrl_step, cb_sai_clr_e3ec_set_fdaa45,
	sa_flag_b_fdaa4_set, sa_valve_diag_step, sa_timer_delta_cb_a, sa_timer_delta_cb_b,
	cb_clr_fd10_14, task_queue_lo_push_21, flag_clr_fd1a_2, flag_set_fd3a_1,
	flag_set_fd3a_2, fuel_rpm_accum_event_push, cb_req_flags_delay_collect, immo_timeout_fault_handle,
	task_queue_lo_push_2f, flag_set_fd4a_14, flag_set_fd96_3, can_rx_slot1_process,
	cb_clr_fd38_9, f_2DB9E
};
#else
const tab_fn tab_6E2DA[37] = {   /* 430069: 0x6E2DA */
	sched_set_relay_hold_bit, flag_clr_fd52_14, cp_lam_diff_latch, cb_ac_noop_1d2d6,
	cb_ac_event_16_enqueue, cb_clr_fd52_13_14_e3c6, flag_set_fd4a_15, task_ring_push_17,
	task_queue_lo_push_18, flag_clr_fd52_10, flag_set_fd52_11, iga_ch3_delay_step,
	ign_deacc_puc_dispatch, cb_clr_fd34_13, flag_set_fd3e_15, cb_clr_fda8_1,
	flag_set_fd3c_13, sa_diag_active_step, sa_valve_pump_ctrl_step, cb_sai_clr_e3ec_set_fdaa45,
	sa_flag_b_fdaa4_set, sa_valve_diag_step, sa_timer_delta_cb_a, sa_timer_delta_cb_b,
	cb_clr_fd10_14, task_queue_lo_push_21, flag_clr_fd1a_2, flag_set_fd3a_1,
	flag_set_fd3a_2, fuel_rpm_accum_event_push, cb_req_flags_delay_collect, immo_timeout_fault_handle,
	task_queue_lo_push_2f, flag_set_fd4a_14, flag_set_fd96_3, can_rx_slot1_process,
	f37_35A7A
};
#endif

#if SW_GEN >= 430055
const tab_fn tab_6E372[19] = {   /* 430069: 0x6E372 */
	sched_task_watchdog_tick, cb_lam_b0_set_40c6a_b9, cb_lam_b1_set_40dd8_b9, cb_v4046d_ff_clr_fd4e4,
	cp_diag_flags_clear, cb_clr_fd9e_14, cb_clr_fd3e_9_12, immo_exchange_start,
	flag_clr_fd26_10, cb_clr_fdac_5, ee_reset_cause_report, cb_set_fd44_6,
	cb_lam_b0_set_40c6a_b8, cb_set_v40dd8_b8, f_1FB3E, cb_clr_v40dac_if_idle,
	cb_clr_v40f1a_if_idle, sfr_cc18_p82_disable, idle_set_v401f1_1
};
#else
const tab_fn tab_6E372[18] = {   /* 430069: 0x6E372 */
	sched_task_watchdog_tick, cb_lam_b0_set_40c6a_b9, cb_lam_b1_set_40dd8_b9, cb_v4046d_ff_clr_fd4e4,
	cp_diag_flags_clear, cb_clr_fd9e_14, cb_clr_fd3e_9_12, immo_exchange_start,
	flag_clr_fd26_10, cb_clr_fdac_5, ee_reset_cause_report, cb_set_fd44_6,
	cb_lam_b0_set_40c6a_b8, cb_set_v40dd8_b8, f_1FB3E, cb_clr_v40dac_if_idle,
	cb_clr_v40f1a_if_idle, sfr_cc18_p82_disable
};
#endif

#if SW_GEN >= 430055
const tab_fn tab_6E3BE[64] = {   /* 430069: 0x6E3BE */
	sys_startup_module_init, sys_powerup_state_init, f_433D8, idle_rpm_setpoint_calc,
	sched_chain_isa_pwm_ctrl, f_58504, sched_task_100ms_engine, sched_task_air_load,
	sched_task_o2_heater_env, sched_o2_heater_pwm_task, lam_ctrl_main_step, cp_ctrl_main_step,
	sched_task_supply_mon, sched_task_slow_diag, sens_period_to_rpm_calc, ign_angle_ramp_limit,
	ee_cyl_adapt_step, fuel_bank_adapt_step, cal_blk_chk_slot, fmon_crank_cam_step,
	sched_task_cyl_diag, sched_chain_ign_lam_diag, cb_ac_delay_curve_arm, f_4403C,
	fmon_mil_status_scan, lam_postcat_trim_update, ds2_flash_timer_step, vlim_cruise_ctrl_fsm,
	lam_bank_ctrl_step, lam_sensor_diag_step, lam_bank_trim_clamp_step, fmon_output_stage_diag,
	fmon_cam_sensor_step, isa_adapt_limit_diag, mon_l2_torque_check, tabcalc_load_torque_step,
	mon_l2_watchdog_step, mon_l2_sched_round_robin, fuel_rom_chk_step, f_1E1B8,
	lam_cat_monitor_step, fmon_o2_heater_diag, vanos_bank_a_ctrl_init, ds2_rx_timeout_check,
	f_1FB3E, can_rx_service_poll, sa_o2_response_diag, fuel_ecf_pwm_temp_step,
	cp_diag_pwm_dispatch, iso9141_tx_fsm, pedal_supply_plaus_diag, cb_thr_safety_fault_diag,
	cb_thr_tps_pos_plaus_diag, pedal_adc_read_and_limp, ee_load_limit_calc, can_startup_timer_1f,
	ccp_cmd_dispatch, can_send_msg_30, can_ch_cur_pend_set, can_ch6_pend_set,
	can_tx_service_poll, can_pend_mask_dispatch, f_3D88E, ee_block_write_step
};
#else
const tab_fn tab_6E3BE[65] = {   /* 430069: 0x6E3BE */
	sys_startup_module_init, sys_powerup_state_init, f_433D8, idle_rpm_setpoint_calc,
	sched_chain_isa_pwm_ctrl, f_58504, sched_task_100ms_engine, sched_task_air_load,
	sched_task_o2_heater_env, sched_o2_heater_pwm_task, lam_ctrl_main_step, cp_ctrl_main_step,
	sched_task_supply_mon, sched_task_slow_diag, sens_period_to_rpm_calc, ign_angle_ramp_limit,
	ee_cyl_adapt_step, fuel_bank_adapt_step, cal_blk_chk_slot, fmon_crank_cam_step,
	sched_task_cyl_diag, sched_chain_ign_lam_diag, cb_ac_delay_curve_arm, f_4403C,
	fmon_mil_status_scan, lam_postcat_trim_update, ds2_flash_timer_step, vlim_cruise_ctrl_fsm,
	lam_bank_ctrl_step, lam_sensor_diag_step, lam_bank_trim_clamp_step, fmon_output_stage_diag,
	fmon_cam_sensor_step, isa_adapt_limit_diag, mon_l2_torque_check, tabcalc_load_torque_step,
	mon_l2_watchdog_step, mon_l2_sched_round_robin, fuel_rom_chk_step, f_1E1B8,
	lam_cat_monitor_step, fmon_o2_heater_diag, f37_3FA8C, vanos_bank_a_ctrl_init,
	ds2_rx_timeout_check, f_1FB3E, can_rx_service_poll, sa_o2_response_diag,
	fuel_ecf_pwm_temp_step, cp_diag_pwm_dispatch, iso9141_tx_fsm, pedal_supply_plaus_diag,
	cb_thr_safety_fault_diag, cb_thr_tps_pos_plaus_diag, pedal_adc_read_and_limp, ee_load_limit_calc,
	can_startup_timer_1f, ccp_cmd_dispatch, can_send_msg_30, can_ch_cur_pend_set,
	can_ch6_pend_set, can_tx_service_poll, can_pend_mask_dispatch, f_3D88E,
	ee_block_write_step
};
#endif

const tab_fn tab_6E4BE[5] = {   /* 430069: 0x6E4BE */
	cb_thr_tps_filter_and_pid, task_queue_hi_push_sync, trace_event_14_enqueue, can_service_e436_step,
	task_queue_push_can_evt
};

#if SW_GEN >= 430056
const uint16 tab_6E4D2[16] = {   /* 430069: 0x6E4D2 */
	GEN_tab_6E4D2
};
#else
const uint16 tab_6E4D2[10] = {   /* 430069: 0x6E4D2 */
	GEN_tab_6E4D2
};
#endif

const uint16 tab_6E4FE[1] = {   /* 430069: 0x6E4FE */
	GEN_tab_6E4FE
};

#if SW_GEN >= 430055
const uint16 tab_6E500[43] = {   /* 430069: 0x6E500 */
	GEN_tab_6E500
};
#else
const uint16 tab_6E500[43] = {   /* 430069: 0x6E500 */
	GEN_tab_6E500
};
#endif

#if SW_GEN >= 430055
const struct tab_fn_u16 tab_6E556 = {   /* 430069: 0x6E556 */
	ds2_msg_service_poll, 0x0001
};
#else
const struct tab_fn_u16 tab_6E556 = {   /* 430069: 0x6E556 */
	f37_57FD2, 0x0001
};
#endif

#if SW_GEN >= 430055
const uint16 tab_6E55C[9] = {   /* 430069: 0x6E55C */
	GEN_tab_6E55C
};
#else
const uint16 tab_6E55C[9] = {   /* 430069: 0x6E55C */
	GEN_tab_6E55C
};
#endif

#if SW_GEN >= 430069
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ ds2_status_bits_latch, 0x0001, 0x6534, 0x03, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x653E, 0x04, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6548 }
};
#elif SW_GEN >= 430066
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ ds2_status_bits_latch, 0x0001, 0x652C, 0x03, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6536, 0x04, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6540 }
};
#elif SW_GEN >= 430064
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ ds2_status_bits_latch, 0x0001, 0x63F8, 0x03, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6402, 0x04, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x640C }
};
#elif SW_GEN >= 430056
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ ds2_status_bits_latch, 0x0001, 0x6384, 0x03, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x638E, 0x04, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6398 }
};
#elif SW_GEN >= 430055
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ ds2_status_bits_latch, 0x0001, 0x6378, 0x03, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x6382, 0x04, 0x03, 0x01, 0x08 },
	{ ds2_status_bits_latch, 0x0001, 0x638C }
};
#else
const struct {
	struct tab_can_svc e0;
	struct tab_can_svc e1;
	struct tab_can_svc_tail e2;
} tab_6E56E = {   /* 430069: 0x6E56E */
	{ f37_5803A, 0x0001, 0x6064, 0x03, 0x03, 0x01, 0x08 },
	{ f37_5803A, 0x0001, 0x606E, 0x04, 0x03, 0x01, 0x08 },
	{ f37_5803A, 0x0001, 0x6078 }
};
#endif

const uint16 tab_6E58E[4] = {   /* 430069: 0x6E58E */
	GEN_tab_6E58E
};

#if SW_GEN >= 430055
const uint8 tab_6E596[10] = {   /* 430069: 0x6E596 */
	GEN_tab_6E596
};
#else
const uint8 tab_6E596[10] = {   /* 430069: 0x6E596 */
	GEN_tab_6E596
};
#endif

#if SW_GEN >= 430055
const uint8 tab_6E5A0[48] = {   /* 430069: 0x6E5A0 */
	GEN_tab_6E5A0
};
#else
const uint8 tab_6E5A0[48] = {   /* 430069: 0x6E5A0 */
	GEN_tab_6E5A0
};
#endif

const uint8 tab_6E5D0[12] = {   /* 430069: 0x6E5D0 */
	GEN_tab_6E5D0
};

#if SW_GEN >= 430055
const uint16 tab_6E5DC[68] = {   /* 430069: 0x6E5DC */
	GEN_tab_6E5DC
};
#else
const uint16 tab_6E5DC[68] = {   /* 430069: 0x6E5DC */
	GEN_tab_6E5DC
};
#endif

const uint8 tab_6E664[5] = {   /* 430069: 0x6E664 */
	GEN_tab_6E664
};

const uint8 tab_6E669[17] = {   /* 430069: 0x6E669 */
	GEN_tab_6E669
};

const uint8 tab_6E67A[16] = {   /* 430069: 0x6E67A */
	GEN_tab_6E67A
};

const uint8 tab_6E80A[12] = {   /* 430069: 0x6E80A */
	GEN_tab_6E80A
};

const uint8 tab_6E870[6] = {   /* 430069: 0x6E870 */
	GEN_tab_6E870
};

const uint16 tab_6E876[1] = {   /* 430069: 0x6E876 */
	GEN_tab_6E876
};

const uint16 tab_6E878[1] = {   /* 430069: 0x6E878 */
	GEN_tab_6E878
};

/* Reflected CRC-16 lookup table, polynomial 0xA001 (read by crc16_table_update) */
const uint16 crc16_a001_tab[256] = {   /* 430069: 0x6E87A */
	GEN_crc16_a001_tab
};

/* Boot-to-program hook and ident interface table (0x6ED00..0x6ED49, 74 B) */
extern _far void sys_prog_startup_main(void); /* 430069: 0x6366A */
extern _far void cb_acr_state_reset(void); /* 430069: 0x3FB40 */
#if SW_GEN >= 430055
extern _far void cb_noop_3fb3c(void); /* 430069: 0x3FB3C */
extern _far void cb_noop_3fb3e(void); /* 430069: 0x3FB3E */
#else
extern _far void f37_3FF68(void);
extern _far void f37_3FF6A(void);
#endif
extern _far void flash_hdr_block_erase_write(void); /* 430069: 0x4A314 */
extern _far void hw_t4_start_and_maf_read(void); /* 430069: 0x6386E */
extern _far void f_6387A(void);
extern _far void f_5E444(void);
extern _far void ds2_i_f8f8_state_step(void); /* 430069: 0x61156 */
extern _far void cb_boot_prog_noop(void); /* 430069: 0x2FFEC */
extern const uint8 __prog_part_num[];
extern const uint8 __prog_hw_ident[];
extern const uint8 __prog_sw_num[];

struct boot_prog_iface {
	uint16 w0, w2, w4;
	tab_fn fn_6366A;
	tab_fn fn_3FB40;
	tab_fn fn_3FB3C;
	tab_fn fn_3FB3E;
	tab_fn fn_4A314;
	tab_fn fn_6386E;
	tab_fn fn_6387A;
	tab_fn fn_5E444;
	tab_fn fn_61156;
	tab_fn fn_2FFEC[3];
	const far_uint8 *p_hw_ident;
	const far_uint8 *p_part_num;
	uint16 w3E, w40, w42, w44;
	const far_uint8 *p_sw_num;
};

const struct boot_prog_iface boot_prog_iface = {   /* 430069: 0x6ED00 */
	0xFDFE, 0xE7D6, 0x9FFE,
	sys_prog_startup_main,
	cb_acr_state_reset,
#if SW_GEN >= 430055
	cb_noop_3fb3c,
	cb_noop_3fb3e,
#else
	f37_3FF68,
	f37_3FF6A,
#endif
	flash_hdr_block_erase_write,
	hw_t4_start_and_maf_read,
	f_6387A,
	f_5E444,
	ds2_i_f8f8_state_step,
	{ cb_boot_prog_noop, cb_boot_prog_noop, cb_boot_prog_noop },
	__prog_hw_ident,
	__prog_part_num,
	0xFE95, 0x000E, 0xFFB6, 0x000E,
	__prog_sw_num
};

/* Pinned calibration sector pointers (0x70000, 0x7000C, 0x70010 as offset:seg words) */
const uint16 boot_cal_ptrs[6] = {   /* 430069: 0x6ED56 */
	GEN_boot_cal_ptrs
};

/* The ROM-check block of the linker trailer (0x6FDAE-0x6FDDF; the code monitor sum at 0x6FDAE in front of it is
   filled in by the link, fixup mon_sum). The code monitor (fuel_rom_chk_step) and its set-up in fuel.c sum the code-monitor
   ranges and the calibration-monitor ranges in steps, each starting from its seed. */
struct romchk_seed { uint32 seed; uint16 k; };
struct romchk_range { uint32 a; uint32 b; };   /* a 24-bit physical start and end (exclusive) */
extern const uint8 __mon0_start[], __mon0_end[], __mon1_start[], __mon1_end[];

const struct romchk_seed romchk_mon_seed[2] = {   /* 430069: 0x6FDB2 */
	GEN_romchk_mon_seed
};

/* the two code-monitor ranges: the link script's mon0/mon1 symbols, also the ranges of fixup mon_sum */
const struct romchk_range romchk_mon_ranges[2] = {   /* 430069: 0x6FDBE */
	{ (uint32)__mon0_start, (uint32)__mon0_end },
	{ (uint32)__mon1_start, (uint32)__mon1_end }
};

/* the two calibration-monitor ranges (low alias of the calibration area, which is pinned) */
const struct romchk_range romchk_cal_ranges[2] = {   /* 430069: 0x6FDCE */
	GEN_romchk_cal_ranges
};

/* End-of-table sentinel after romchk_cal_ranges */
const uint16 romchk_cal_end[1] = {   /* 430069: 0x6FDDE */
	GEN_romchk_cal_end
};

/* Program ident block in .trailer (0x6FE80..0x6FEB3): 6x 7-char BMW part number + 10-char HW/build ident */
struct prog_str42 { uint8 s[42]; };
struct prog_str10 { uint8 s[10]; };
struct prog_str2  { uint8 s[2]; };
struct prog_str20 { uint8 s[20]; };
struct prog_str12 { uint8 s[12]; };

const struct prog_str42 prog_part_num_6x = {   /* 430069: 0x6FE80 */
	GEN_prog_part_num_6x
};

const struct prog_str10 prog_hw_ident = {   /* 430069: 0x6FEAA */
	GEN_prog_hw_ident
};

/* Program trailer ident & CRC seed block (0x6FFB0..0x6FFF3) */
const uint8 prog_trailer_hdr[6] = {   /* 430069: 0x6FFB0 */
	GEN_prog_trailer_hdr
};

/* Initial CRC-16/ARC seed word for prog_crc (fixup seed=romchk_seed_prog) */
const struct prog_str2 prog_crc_seed = {   /* 430069: 0x6FFB6 */
	GEN_prog_crc_seed
};

const struct prog_str20 prog_sw_ident = {   /* 430069: 0x6FFB8 */
	GEN_prog_sw_ident
};

const struct prog_str12 prog_sw_num_0 = {   /* 430069: 0x6FFCC */
	GEN_prog_sw_num_0
};

const struct prog_str12 prog_sw_num_1 = {   /* 430069: 0x6FFD8 */
	GEN_prog_sw_num_1
};

const struct prog_str12 prog_sw_num_2 = {   /* 430069: 0x6FFE4 */
	GEN_prog_sw_num_2
};

/* Program-present marker (90 48 24 42) at top of code area */
const uint16 prog_trailer_marker[2] = {   /* 430069: 0x6FFF0 */
	GEN_prog_trailer_marker
};
