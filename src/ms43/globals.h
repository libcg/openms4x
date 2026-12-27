/* globals.h - RAM globals that every module declares with the same type.
 * Names keep the 430069 address identity; a global with module-specific views is declared locally.
 * Calibration constants (c_/fl_) are declared in the modules, where the cal scanner reads them. */
#ifndef GLOBALS_H
#define GLOBALS_H

/* ==========================================================================
 * Named RAM Globals by Subsystem
 * Each entry binds its 430069 address via the 430069 address comment and remaps
 * automatically for 430037 through link/v37-addrs.json.
 * ========================================================================== */

/* ---- System & Scheduler ---- */
extern uint8 ecu_sys_state;                  /* 430069: 0xF900; ECU lifecycle state machine (0=run, 1..3=afterrun, 4=off/crank, 5=init) */
extern uint8 ecu_diag_mode_flags;            /* 430069: 0xFC4D; bit 0 = ROM/cal ident mismatch, bit 5 = TPS adapt active */
extern uint8 igk_adc_raw;                    /* 430069: 0xFBD6; ignition key supply ADC >> 2 */
extern uint16 main_loop_tick;                /* 430069: 0xE2A6; main-loop free-running tick counter */
extern uint8 task_q_hi_rd;                   /* 430069: 0xFC4E; high-priority 32-entry task ring read index */
extern uint8 task_q_hi_wr;                   /* 430069: 0xFC4F; high-priority 32-entry task ring write index */
extern uint8 task_q_hi_buf[32];              /* 430069: 0xFC54; high-priority 32-entry task ring buffer */
extern uint8 task_q_med_wr;                  /* 430069: 0xFC51; medium-priority 32-entry task ring task_q_med_buf write index */
extern uint8 task_q_lo_rd;                   /* 430069: 0xFC52; low-priority 32-entry task ring task_q_lo_buf read index */
extern uint8 task_q_lo_wr;                   /* 430069: 0xFC53; low-priority 32-entry task ring task_q_lo_buf write index */
extern volatile uint16 hw_port_shadow_fdca;  /* 430069: 0xFDCA; shadow word written to fv_80000 external output latch */
extern uint8 task_q_med_rd;                  /* 430069: 0xFC50; medium-priority 32-entry task ring read index */
extern uint8 task_q_med_buf[32];             /* 430069: 0xFC74; medium-priority 32-entry task ring buffer */
extern uint8 task_q_lo_buf[32];              /* 430069: 0xFC94; low-priority 32-entry task ring buffer */
extern uint8 vb_adc_raw;                     /* 430069: 0xFBD5; battery voltage ADC >> 2 */
extern uint8 adc_mux_slot_idx;               /* 430069: 0xFBD0; ADC mux channel / sampling slot index */
extern uint8 flash_unlock_key0;              /* 430069: 0xF8FA; flash/immo program unlock sequence byte 0 (0x65) */
extern uint8 flash_unlock_key1;              /* 430069: 0xF8FB; flash/immo program unlock sequence byte 1 (0xAC) */
extern uint8 flash_unlock_key2;              /* 430069: 0xF8FC; flash/immo program unlock sequence byte 2 (0xCA) */
extern uint8 flash_unlock_key3;              /* 430069: 0xF8FD; flash/immo program unlock sequence byte 3 (0x35) */
extern uint16 ee_word_addr;                  /* 430069: 0xE358; EEPROM block read/write current word address */
extern uint32 flash_scan_sig;                /* 430069: 0xE44A; flash block scan marker signature word */
extern uint16 eng_run_time_ee;               /* 430069: 0x40824; EEPROM-persisted engine run-time counter */
extern uint16 sys_flags_fd9a;                /* 430069: 0xFD9A; bit-addressable system/warmup/VANOS status word */
extern uint8 sw_reset_cnt;                   /* 430069: 0xE7EA; counted software reset counter (mirrored at x_E7EE) */
extern uint8 km_ctr_ee_flags;                /* 430069: 0x40122; EEPROM km-counter status/flags byte */

/* ---- Fault Monitor & ROM Check ---- */
extern uint8 fmon_fault_type;                /* 430069: 0x401BD; fault-type code passed into fmon_report (0=none, 1/2/4/8) */
extern uint8 fmem_active_ids[];              /* 430069: 0x41974; active fault index table */
extern uint8 fmem_active_cnt;                /* 430069: 0x401BB; active fault count in fmem_active_ids */
extern uint16 sys_ee_fault_flags;            /* 430069: 0x4083C; EEPROM / cal-ident / TPS fault status bitfield */
extern uint16 rom_crc_status;                /* 430069: 0xF8F4; boot/prog/cal ROM CRC state flags */
extern uint8 eol_test_mode;                  /* 430069: 0x40C64; EOL / output-stage diagnostic test mode (0/1/2) */
extern uint8 fmem_stored_cnt;                /* 430069: 0x401BC; stored fault count in fmem_stored_ids */
extern uint8 fmem_stored_ids[];              /* 430069: 0x41A16; stored fault index table */
extern uint8 fmon_load_fsm_state;            /* 430069: 0x40162; load-condition diagnostic FSM state (0..7) */
extern uint16 misfire_cyl_metric[];          /* 430069: 0xE4CC; per-cylinder misfire roughness metric array */
extern uint8 fmem_env_slot_idx;              /* 430069: 0x4104F; fault memory freeze-frame / environment capture slot index */
extern uint8 immo_codeword_diag;             /* 430069: 0x4001A; immobilizer codeword diagnostic status byte (0x55/0xAA) */
extern uint8 cam_pulse_diag_cnt;             /* 430069: 0x40084; camshaft sensor pulse diagnostic counter */

/* ---- Cylinder Fuel-Cut Masks ---- */
extern uint8 cyl_fuel_cut_mask;              /* 430069: 0xFB9A; combined 6-cylinder fuel-cut bitmask (0x3F) */
extern uint8 fcut_req_ign_coil;              /* 430069: 0x401D9; cylinder fuel-cut request: ignition coil / misfire */
extern uint8 fcut_req_ds2_acr;               /* 430069: 0x4045C; cylinder fuel-cut request: DS2 actuator test / ACR */
extern uint8 fcut_req_misfire_cat;           /* 430069: 0x4045D; cylinder fuel-cut request: catalyst-damaging misfire (430069) */
extern uint8 fcut_req_knock;                 /* 430069: 0x40473; cylinder fuel-cut request: knock diagnostic */
extern uint8 fcut_req_tps_adapt;             /* 430069: 0x40474; cylinder fuel-cut request: TPS adaptation */
extern uint8 fcut_req_tq_limit;              /* 430069: 0x40475; cylinder fuel-cut request: torque limiter */
extern uint8 fcut_req_mon_l2_b;              /* 430069: 0x40477; cylinder fuel-cut request: Level-2 safety monitor B (430069) */
extern uint8 fcut_req_mon_l2_a;              /* 430069: 0x40478; cylinder fuel-cut request: Level-2 safety monitor A / speed limit */
extern uint8 fcut_req_overrun;               /* 430069: 0x40479; cylinder fuel-cut request: overrun / start sequence */

/* ---- Engine, Sensors & Ignition ---- */
extern uint8 cyl_idx_cur;                    /* 430069: 0x40089; current firing cylinder index from i_FBE1 */
extern uint8 cyl_idx_misfire;                /* 430069: 0x40087; mapped cylinder index c_6E5D5[cyl_idx_cur] for misfire diag */
extern uint8 tq_limit_mode;                  /* 430069: 0x40023; torque-limit / overrun intervention mode (0..5) */
extern uint16 amb_press_norm;                /* 430069: 0x404CA; normalized ambient pressure */
extern uint16 load_airmass_filt;             /* 430069: 0xE320; filtered air-mass load */
extern uint16 iga_ramp_lim;                  /* 430069: 0xE2B6; ignition angle ramp limit word */
extern uint16 iga_trim_blend;                /* 430069: 0xE2A8; ignition trim blend factor (OFS16_ZERO centered) */
extern uint8 vanos_bank_a_state;             /* 430069: 0x4020D; VANOS bank A control state (0..3) */
extern uint8 cyl_idx_bank_ofs;               /* 430069: 0x40186; firing cylinder index with bank offset (0..5 or 6..11) */
extern uint8 cyl_idx_knock;                  /* 430069: 0x40088; mapped cylinder index c_6E5D6[cyl] for knock window */
extern sint8 eng_rpm_accel;                  /* 430069: 0x40082; engine speed derivative / acceleration (signed) */
extern sint8 teg_dew_temp_est;               /* 430069: 0x400A8; exhaust gas dew-point model temperature estimate */
extern uint16 teg_dew_energy_b1;             /* 430069: 0x405B6; bank 1 exhaust dew-point energy accumulator */
extern uint16 teg_dew_energy_b2;             /* 430069: 0x405B8; bank 2 exhaust dew-point energy accumulator */
extern uint8 knk_ron_adapt_idx;              /* 430069: 0x403B6; knock octane (RON) adaptation index (0x80 default) */
extern uint16 iga_ramp_decay_tmr;            /* 430069: 0xE2C4; ignition angle ramp-limit decay timer */
extern uint8 eng_therm_lim_stage;            /* 430069: 0x4017D; engine thermal RPM-limit protection stage */
extern uint8 tco_start_ee_snap;              /* 430069: 0x40454; coolant temperature snapshot saved with km counter */
extern uint8 tipr_syn_ee_code;               /* 430069: 0x401DF; EEPROM sync fuel-cut / injection check code */
extern uint16 tipr_ti_filt;                  /* 430069: 0x411A2; filtered base injection time word */
extern uint16 cyl_period_ticks[6];           /* 430069: 0xE0EA; per-cylinder 6-element firing period timer ticks */
extern uint16 iga_ramp_filt;                 /* 430069: 0xE2B2; filtered ignition angle ramp-limit value */
extern uint16 amb_press_adc;                 /* 430069: 0x404D0; 10-bit ambient pressure sensor ADC sample */
extern uint8 tco_model_est;                  /* 430069: 0x4044E; coolant temperature plausibility model estimate */
extern uint16 teg_dew_acc_up_b1;             /* 430069: 0x405AE; bank 1 upstream exhaust dew-point energy accumulator */
extern uint16 teg_dew_acc_up_b2;             /* 430069: 0x405B0; bank 2 upstream exhaust dew-point energy accumulator */
extern uint16 teg_dew_acc_dn_b1;             /* 430069: 0x405BC; bank 1 downstream exhaust dew-point energy accumulator */
extern uint16 teg_dew_acc_dn_b2;             /* 430069: 0x405C0; bank 2 downstream exhaust dew-point energy accumulator */
extern uint8 warmup_enrich_stage;            /* 430069: 0xFB6A; warmup fuel enrichment state/stage byte */
extern uint8 t_iga_inc_aj;                   /* 430069: 0x400DA; gear-dependent anti-jerk ignition recovery time */
extern uint8 opstate_rpm_win_st;             /* 430069: 0x403EB; operating-state RPM window FSM state */
extern uint16 ac_load_delay_tmr;             /* 430069: 0xE3B0; A/C compressor engage / load-compensation delay timer */

/* ---- Throttle, Idle & Safety Monitor ---- */
extern uint16 tps_ch1_adc;                   /* 430069: 0xE15A; 10-bit TPS channel 1 ADC sample */
extern uint16 tps_ch2_adc;                   /* 430069: 0xE15C; 10-bit TPS channel 2 ADC sample */
extern uint16 tps_ad_state;                  /* 430069: 0xE17A; TPS adaptation state machine */
extern uint8 tps_ad_reset_tmr;               /* 430069: 0xFB4C; TPS spring-return check timer */
extern uint8 tps_ad_lih_tmr;                 /* 430069: 0xFB4D; TPS limp-home check debounce timer */
extern uint16 idle_air_mass_sp;              /* 430069: 0x408B8; idle air-mass setpoint */
extern sint16 idle_rpm_err;                  /* 430069: 0x408D4; signed idle speed error */
extern volatile uint8 mon_l2_rpm_cmp;        /* 430069: 0x40004; Level-2 safety monitor RPM comparison byte */
extern uint8 mon_l2_wdg_state;               /* 430069: 0xE027; Level-2 safety monitor watchdog state byte (0x12/0x3B/0xCF) */
extern uint16 pvs_ch1_adc;                   /* 430069: 0xE0FA; 10-bit pedal position sensor channel 1 ADC sample */
extern uint16 pvs_ch2_adc;                   /* 430069: 0xE0FC; 10-bit pedal position sensor channel 2 ADC sample */
extern uint16 tps_sp_cmd;                    /* 430069: 0xE14E; throttle position setpoint command */
extern uint16 tps_slew_filt;                 /* 430069: 0xE164; slew-rate-limited throttle target word */
extern uint16 tps_ad_ch1_latch;              /* 430069: 0xE17C; latched TPS channel 1 ADC during adaptation */
extern uint16 tps_ad_ch2_latch;              /* 430069: 0xE17E; latched TPS channel 2 ADC during adaptation */
extern uint8 tps_ad_bol_cnt;                 /* 430069: 0xFB51; TPS bottom-of-limit adaptation debounce counter */
extern uint16 tps_ad_sp_target;              /* 430069: 0x4069E; TPS adaptation test setpoint target */
extern uint8 is_ad_tps_shift;                /* 430069: 0x401E9; idle air-flow shift scale from TPS adaptation state */
extern uint8 idle_sp_mode;                   /* 430069: 0x401F6; idle RPM setpoint mode selector (0..6) */
extern uint16 idle_tq_reserve;               /* 430069: 0x4086E; idle torque reserve air-mass offset */
extern uint16 isa_rpm_err_corr;              /* 430069: 0x408DE; corrected idle speed error fed to ISA PWM controller */
extern uint8 bat_charge_cond;                /* 430069: 0x401F3; battery charge condition state for idle/alternator load */
extern uint16 tps_filt_raw;                  /* 430069: 0xE150; dual-channel filtered TPS position word */
extern uint8 pedal_limp_state;               /* 430069: 0xFB42; pedal position sensor limp-home diagnostic state */
extern uint16 idle_air_flow_out;             /* 430069: 0x408B0; idle air-flow controller output word */
extern uint8 ds2_act_thr_state;              /* 430069: 0x403D9; DS2 actuator throttle test state byte */

/* ---- Vehicle Speed & Cruise Control ---- */
extern uint16 vs_filt_u16;                   /* 430069: 0xE376; filtered vehicle speed (vs << 7) */
extern uint8 vs_lim_kph;                     /* 430069: 0x401B0; active vehicle speed limit in km/h */
extern uint8 cruise_fsm_state;               /* 430069: 0x400B7; cruise control FSM state */
extern uint8 cruise_cmd_state;               /* 430069: 0x400B6; cruise control command state */
extern uint16 cruise_set_speed;              /* 430069: 0x406C6; cruise control target speed word */
extern uint16 cruise_pid_out;                /* 430069: 0x40FF4; cruise control PID output */
extern uint8 eng_n_max_lim;                  /* 430069: 0x403F2; active maximum engine speed limit (n_32 scale) */
extern uint8 can_rx_gear_sel;                /* 430069: 0x400FA; CAN received transmission gear selector (0..7) */
extern uint8 can_rx_amt_state;               /* 430069: 0x400FE; CAN received AMT/SMG gearbox intervention state */
extern uint8 can_rx_asc_mode;                /* 430069: 0xFB54; CAN received ASC/DSC intervention mode byte */
extern uint8 can_rx_egs_status;              /* 430069: 0xFB59; CAN received EGS transmission status byte */
extern uint16 vs_max_lim_u16;                /* 430069: 0x406B6; active vehicle speed limit (vs << 7 scale) */
extern uint16 vs_toil_lim_u16;               /* 430069: 0x406D2; oil-temperature-derated speed limit word */
extern uint16 n_max_lim_tmr;                 /* 430069: 0xE318; engine overspeed limit hold/ramp timer */

/* ---- Emissions & Immobilizer ---- */
extern uint16 cp_lam_adapt_err;              /* 430069: 0x40C62; canister purge lambda trim error (OFS16_ZERO centered) */
extern uint8 sa_diag_state;                  /* 430069: 0x40177; secondary-air diagnostic flow FSM state */
extern uint8 dmtl_fsm_state;                 /* 430069: 0x404A6; DMTL tank-leak diagnostic FSM state */
extern uint16 immo_code_word;                /* 430069: 0xE2DA; immobilizer verification status/code word */
extern uint8 cat_conf_submode;               /* 430069: 0x400F6; catalyst / O2 layout sub-mode (0..5) */
extern uint8 cat_conf_variant;               /* 430069: 0x400F7; catalyst / O2 EEPROM variant code (0, 6..9) */
extern uint16 lsh_diag_res_tmp;              /* 430069: 0xE37A; O2 heater diagnostic resistance / measurement scratch word */
extern uint16 lam_cyl_ad_trim;               /* 430069: 0xE37E; cylinder-individual lambda adaptation trim word */
extern uint16 cp_purge_fac;                  /* 430069: 0x40718; canister purge flow ramp factor */
extern uint16 sa_pump_on_tmr;                /* 430069: 0xE3E8; secondary-air pump run-time countdown timer */
extern volatile uint16 dmtl_pump_cur_adc;    /* 430069: 0x41B52; DMTL pump motor current ADC sample */
extern uint16 dmtl_ref_cur_lim;              /* 430069: 0x41B00; DMTL reference leak current threshold */
extern uint8 can_rx_fuel_level;              /* 430069: 0x40102; CAN received fuel tank level (7-bit, 0x7F=invalid) */
extern uint32 immo_isn_cur;                  /* 430069: 0xE2CA; immobilizer current 32-bit rolling/ISN codeword */
extern uint32 immo_isn_inv;                  /* 430069: 0xE2D2; bitwise-inverted complement of immo_isn_cur */
extern uint8 cp_ramp_state;                  /* 430069: 0x40137; canister purge ramp controller state */
extern uint8 cp_ctrl_mode;                   /* 430069: 0x40138; canister purge main control mode (0..7) */
extern uint8 dmtl_cp_pwm_cmd;                /* 430069: 0x4012E; canister purge PWM command forwarded to DMTL */
extern uint8 ds2_act_cp_pwm_ovr;             /* 430069: 0x4012F; DS2 actuator override PWM duty for purge valve */
extern uint16 dmtl_cur_baseline;             /* 430069: 0x41B02; DMTL pump baseline current sample */
extern uint16 dmtl_cur_delta;                /* 430069: 0x41AFE; DMTL reference minus baseline current delta */
extern uint16 dmtl_phase_tmr;                /* 430069: 0x41B0A; DMTL diagnostic phase elapsed timer */
extern uint8 dmtl_diag_result;               /* 430069: 0x40178; DMTL diagnostic test result / status byte */
extern uint16 sa_diag_phase_tmr;             /* 430069: 0xE3EC; secondary-air flow diagnostic phase timer */
extern uint32 immo_isn_inv_bak;              /* 430069: 0xE2F0; redundant mirror of immo_isn_inv (~immo_isn_cur) */
extern uint16 immo_auth_magic;               /* 430069: 0xE2D0; immobilizer authorization magic word (0x55AA/0xAA55) */
extern uint16 immo_flash_prog_sig;           /* 430069: 0xE2D8; immobilizer flash record program signature (0xFEFE) */

/* ---- OBD-II, DS2 & CCP Diagnostics ---- */
extern uint8 obd_tx_d0;                      /* 430069: 0xE605; OBD-II reply payload byte 0 */
extern uint8 obd_tx_d1;                      /* 430069: 0xE606; OBD-II reply payload byte 1 */
extern uint8 obd_tx_d2;                      /* 430069: 0xE607; OBD-II reply payload byte 2 */
extern uint8 obd_tx_d3;                      /* 430069: 0xE608; OBD-II reply payload byte 3 */
extern uint8 obd_tx_d4;                      /* 430069: 0xE609; OBD-II reply payload byte 4 */
extern uint8 obd_tx_len;                     /* 430069: 0xE60C; OBD-II reply frame length */
extern volatile uint8 obd_tx_more;           /* 430069: 0xFBF3; OBD-II multi-frame continuation flag */
extern uint8 ds2_rx_cmd;                     /* 430069: 0xF6D0; DS2 request command byte */
extern uint8 ds2_rx_arg2;                    /* 430069: 0xF6D2; DS2 request argument byte 2 */
extern uint8 ccp_err_code;                   /* 430069: 0x41B8F; CCP command error code */
extern volatile uint8 obd_tx_buf[];          /* 430069: 0xE604; OBD-II response frame buffer (header + payload) */
extern uint8 ds2_rx_arg1;                    /* 430069: 0xF6D1; DS2 request argument byte 1 */
extern uint8 ds2_act_purge_state;            /* 430069: 0x40176; DS2 actuator test state for purge / emissions test */
extern uint8 ds2_act_test_active;            /* 430069: 0x4017C; DS2 actuator test active flag */
extern uint8 ccp_can_tx_state;               /* 430069: 0x41B96; CCP CAN transmit / session status byte */
extern uint8 ds2_mem_write_tmr;              /* 430069: 0x401E4; DS2 memory write / unlock countdown timer */
extern uint8 ds2_act_etc_state;              /* 430069: 0x4017B; DS2 actuator ETC/throttle test state flag */
extern uint8 ccp_tx_payload_b1;              /* 430069: 0x41B91; CCP CAN transmit response payload byte 1 */
extern uint32 ccp_mta_addr;                  /* 430069: 0x41AB8; CCP Memory Transfer Address (MTA0) pointer */

/* ==========================================================================
 * Named Bit Flags by Subsystem
 * Aliases for the underlying b_FDxx_N bit declarations below so c166cc
 * resolves each bit address and 430037 remap with zero codegen change.
 * ========================================================================== */

/* Named bit flags. The compiler remaps the 430069 word and bit together. */
#define lv_err_conv_mon                          b_FD08_0
#define lv_off_mtc_mon                           b_FD08_1
#define lv_n_lim_req_mon                         b_FD08_2
#define lv_off_iv_mon                            b_FD08_3
#define lv_iv_trans_mon                          b_FD08_4
#define lv_err_tqi_n_max_mon                     b_FD08_5
#define lv_err_n_32_mon                          b_FD08_6
#define lv_err_pvs_mon                           b_FD08_7
#define lv_err_pvs_ratio_mon                     b_FD08_8
#define lv_err_tqi_av_mon                        b_FD08_9
#define lv_tqi_lim                               b_FD08_14
#define lv_tqr_iga_act                           b_FD0A_1
#define lv_tqi_lim_act                           b_FD0A_2
#define lv_msr_inh_mon                           b_FD0A_5
#define lv_amt_inh_mon                           b_FD0A_6
#define lv_boff_mon                              b_FD0A_8
#define lv_cru_inh_mon                           b_FD0A_9
#define lv_err_maf_mon                           b_FD0A_10
#define lv_err_tps_mon                           b_FD0A_11
#define lv_n_lim_etc_mon                         b_FD0A_12
#define lv_tqi_mon_act_mon                       b_FD0A_13
#define lv_brake_mon                             b_FD0A_14
#define lv_err_v_ref_1_mon                       b_FD0A_15
#define lv_err_v_ref_2_mon                       b_FD0C_0
#define lv_err_tq_loss_mon                       b_FD0C_1
#define lv_err_tqi_isc_mon                       b_FD0C_2
#define lv_igk_mon                               b_FD0C_3
#define lv_mtcpwm_diag_cur_off                   b_FD0C_4
#define lv_mtc_ctl_1_err                         b_FD0C_6
#define lv_mtc_ctl_2_err                         b_FD0C_7
#define lv_mtc_ctl_3_err                         b_FD0C_8
#define lv_mtc_cur_off                           b_FD0C_9
#define lv_mtc_diag_cur_off                      b_FD0C_10
#define lv_mtcpwm_hys_act                        b_FD0C_11
#define lv_tps_ad_mec_bol                        b_FD0C_12
#define lv_mtcpwm_close_act                      b_FD0C_13
#define lv_tps_sp_pos                            b_FD0C_14
#define lv_tps_chg_pos                           b_FD0C_15
#define lv_kd                                    b_FD0E_1
#define lv_pvs_err                               b_FD0E_2
#define lv_pvs_av_stat                           b_FD0E_8
#define lv_pvs_bls_bts_not_plaus                 b_FD0E_9
#define lv_err_v_ref_1                           b_FD0E_12
#define lv_err_v_ref_2                           b_FD0E_13
#define lv_pvs_err_pred                          b_FD0E_14
#define lv_pvs_ratio_err                         b_FD0E_15
#define lv_pvs_srcl_1                            b_FD10_0
#define lv_pvs_srcl_2                            b_FD10_1
#define lv_pvs_h_r_1                             b_FD10_2
#define lv_pvs_h_r_2                             b_FD10_3
#define lv_pvs_err_1                             b_FD10_6
#define lv_pvs_err_2                             b_FD10_7
#define lv_diag_safm_intr                        b_FD10_11
#define lv_diag_safm_intr_cdn                    b_FD10_12
#define lv_sa_diag_glob_err                      b_FD10_13
#define lv_sa_t_diag_start                       b_FD10_14
#define lv_sap_sav_act                           b_FD10_15
#define lv_teg_up_mes_grd_max_1                  b_FD12_4
#define lv_teg_up_mes_grd_max_2                  b_FD12_5
#define lv_teg_down_mes_grd_max_2                b_FD12_6
#define lv_tps_ad_cur_off                        b_FD14_2
#define lv_tps_ad_diag_cur_off                   b_FD14_3
#define lv_n_lim_tps_ad                          b_FD14_4
#define lv_tps_err                               b_FD14_8
#define lv_tps_maf_err_1                         b_FD14_11
#define lv_tps_maf_err_2                         b_FD14_12
#define lv_tps_ratio_err                         b_FD14_13
#define lv_tps_diag_cur_off                      b_FD14_14
#define lv_n_lim_etc_lih                         b_FD14_15
#define lv_n_lim_etc_lih_rev                     b_FD16_0
#define lv_mtc_lih_cur_off                       b_FD16_1
#define lv_iga_cor_asr_act                       b_FD16_8
#define lv_tps_close_dir                         b_FD16_9
#define dyn_zw_eingriff                          b_FD16_10
#define lv_iga_cor_lim_dyn                       b_FD16_11
#define lv_iscl                                  b_FD16_13
#define lv_err_wheel                             b_FD16_14
#define lv_cru_fatal_err                         b_FD16_15
#define lv_cru_vlimit_act                        b_FD18_0
#define lv_cru_main_swi                          b_FD18_1
#define lv_cru_off_by_asr_esp_ctl                b_FD18_5
#define lv_cru_overt_act                         b_FD18_7
#define lv_cru_off_irr                           b_FD18_12
#define lv_aj_act                                b_FD18_15
#define lv_mil_on                                b_FD1C_9
#define lv_req_shiftlock                         b_FD1C_13
#define lv_teng_state                            b_FD1E_3
#define state_cc_aj                              b_FD1E_7
#define lv_t_rel_can_rec                         b_FD1E_8
#define lv_tam_rec                               b_FD1E_10
#define lv_asr_act                               b_FD1E_11
#define lv_msr_act                               b_FD1E_12
#define lv_swi_wup                               b_FD1E_15
#define lv_eng_stop                              b_FD20_1
#define lv_city                                  b_FD20_3
#define lv_hpa                                   b_FD20_4
#define lv_amt_act                               b_FD20_6
#define lv_amt_es                                b_FD20_7
#define lv_gp                                    b_FD20_12
#define lv_dev_pste                              b_FD22_0
#define lv_plaus_asr                             b_FD22_12
#define lv_plaus_msr                             b_FD22_13
#define lv_plaus_asr_ctl                         b_FD22_14
#define lv_plaus_esp_ctl                         b_FD22_15
#define lv_ecf_act                               b_FD24_8
#define lv_ld_fsd                                b_FD24_14
#define lv_dyn_lim_1_act                         b_FD26_12
#define lv_dyn_lim_2_act                         b_FD26_13
#define lv_tps_lih_1_act                         b_FD26_14
#define lv_tps_lih_2_act                         b_FD26_15
#define lv_cs_diag                               b_FD28_1
#define lv_ebr_det_act                           b_FD28_2
#define lv_er_carb_b4                            b_FD2A_2
#define lv_mis_state                             b_FD2A_3
#define lv_mis_a_state                           b_FD2A_4
#define lv_seg_ad_state                          b_FD2A_6
#define lv_er_fade_out                           b_FD2A_7
#define lv_mis_state_off_iv                      b_FD2A_8
#define lv_seg_ad_act_state                      b_FD2A_9
#define lv_t_seg_tooth_err                       b_FD2A_10
#define lv_t_seg_ad_err                          b_FD2A_11
#define lv_er_delay_st                           b_FD2A_13
#define lv_tra_iga                               b_FD30_4
#define lv_ign_coil                              b_FD32_3
#define lv_cycnr_is                              b_FD36_0
#define lv_n_dyw                                 b_FD36_2
#define lv_isapwm_dyw                            b_FD36_3
#define lv_ivvt_act                              b_FD38_15
#define lv_ch_2_ivvt                             b_FD3A_6
#define lv_tra_knk                               b_FD3A_15
#define lv_vls_down_afl_1                        b_FD3C_6
#define lv_vls_down_afl_2                        b_FD3C_7
#define lv_vls_down_afr_1                        b_FD3C_8
#define lv_vls_down_afr_2                        b_FD3C_9
#define lv_vls_down_maf_int_puc                  b_FD3C_10
#define lv_vls_down_maf_int                      b_FD3C_11
#define lv_cat_afr_hst_1                         b_FD3E_5
#define lv_cat_afr_hst_2                         b_FD3E_6
#define lv_cat_afr_puc_1                         b_FD3E_7
#define lv_cat_afr_puc_2                         b_FD3E_8
#define lv_cat_afr_sap_1                         b_FD3E_9
#define lv_cat_afr_ch_2                          b_FD3E_10
#define lv_cat_afr_ch_1                          b_FD3E_11
#define lv_cat_afr_sap_2                         b_FD3E_12
#define lv_fsd_pu_puc_reac                       b_FD40_1
#define lv_rly_acc_trig_vl                       b_FD44_2
#define lv_ct                                    b_FD44_3
#define lv_state_rr                              b_FD46_12
#define lv_ci_cop_step2_1                        b_FD4C_7
#define lv_ci_cop_step2_2                        b_FD4C_8
#define lv_cop_cdn_beg_1                         b_FD4C_9
#define lv_cop_cdn_beg_2                         b_FD4C_10
#define lv_t_cop_step2_1                         b_FD4C_11
#define lv_t_cop_step2_2                         b_FD4C_12
#define lv_rest                                  b_FD4E_4
#define lv_cd_cop_1                              b_FD4E_6
#define lv_cd_cop_2                              b_FD4E_7
#define lv_ci_cop_1                              b_FD4E_8
#define lv_ci_cop_2                              b_FD4E_9
#define lv_diag_vplaus                           b_FD50_10
#define lv_supp_st_act                           b_FD50_11
#define lv_ch_2_red_act                          b_FD52_6
#define lv_ch_2_intr                             b_FD52_7
#define lv_ch_2_iga                              b_FD52_8
#define lv_ti_ch                                 b_FD52_14
#define lv_ch_act_iga                            b_FD54_2
#define lv_req_pwl_dmtl                          b_FD54_9
#define lv_ena_leak_dmtl                         b_FD54_10
#define lv_fuc_can                               b_FD54_14
#define lv_clr_fsp_dmtl                          b_FD56_4
#define lv_clr_ftl                               b_FD56_6
#define lv_cps_closed                            b_FD56_7
#define lv_cur_dmtl_cor_fil                      b_FD56_8
#define lv_cur_dmtl_ref_dif_max                  b_FD56_9
#define lv_cyc_dmtl                              b_FD56_10
#define lv_cyc_rough_leak                        b_FD56_11
#define lv_cyc_rough_leak_mode6                  b_FD56_12
#define lv_cyc_rough_leak_susp                   b_FD56_13
#define lv_cyc_small_leak                        b_FD58_0
#define lv_cyc_small_leak_mode6                  b_FD58_1
#define lv_det_fuc_open                          b_FD58_3
#define lv_det_refu                              b_FD58_4
#define lv_dist_det_rough_leak                   b_FD58_5
#define lv_dist_dmtl_min                         b_FD58_7
#define lv_dmtl_act                              b_FD58_8
#define lv_dmtl_pump_on                          b_FD58_11
#define lv_dmtl_rst_rough_leak                   b_FD58_12
#define lv_dmtl_stop                             b_FD58_13
#define lv_dmtls_on                              b_FD58_14
#define lv_dr_dmtl                               b_FD58_15
#define lv_dr_dmtl_pump                          b_FD5A_0
#define lv_dr_dmtls                              b_FD5A_1
#define lv_ena_fco_diag                          b_FD5A_2
#define lv_ena_ftl_diag                          b_FD5A_3
#define lv_ena_ftl_ini                           b_FD5A_4
#define lv_ena_main_dmtl                         b_FD5A_5
#define lv_ena_osc_rough_leak_mes                b_FD5A_6
#define lv_ena_osc_small_leak_mes                b_FD5A_7
#define lv_ena_rough_leak_1                      b_FD5A_8
#define lv_ena_rough_leak_2                      b_FD5A_9
#define lv_ena_rough_leak_3                      b_FD5A_10
#define lv_ena_rough_leak_4                      b_FD5A_12
#define lv_ena_rough_leak_mes                    b_FD5A_13
#define lv_ena_rough_leak_mes_only               b_FD5A_14
#define lv_ena_small_leak_1                      b_FD5C_0
#define lv_ena_small_leak_mes                    b_FD5C_2
#define lv_ena_small_leak_mes_end                b_FD5C_3
#define lv_ena_small_leak_refu                   b_FD5C_5
#define lv_ena_small_leak_refu_1                 b_FD5C_6
#define lv_ena_small_leak_refu_2                 b_FD5C_7
#define lv_err_det_dmtl_max                      b_FD5C_9
#define lv_err_det_dmtl_min                      b_FD5C_10
#define lv_err_det_rough_leak_min                b_FD5C_11
#define lv_err_det_small_leak_min                b_FD5C_12
#define lv_err_dr_dmtl                           b_FD5C_13
#define lv_err_rough_leak                        b_FD5C_14
#define lv_err_small_leak                        b_FD5C_15
#define lv_fco_diag_max                          b_FD5E_0
#define lv_fco_diag_min                          b_FD5E_1
#define lv_fco_h_ftl                             b_FD5E_2
#define lv_ftl_dec                               b_FD5E_5
#define lv_ftl_dec_igk_on                        b_FD5E_6
#define lv_ftl_diag                              b_FD5E_7
#define lv_ftl_dif_ign_off                       b_FD5E_8
#define lv_ftl_dmtl_max                          b_FD5E_9
#define lv_ftl_dmtl_min                          b_FD5E_10
#define lv_ftl_dyn                               b_FD5E_12
#define lv_ftl_inc                               b_FD5E_13
#define lv_ftl_inc_igk_on                        b_FD5E_14
#define lv_rd_ftl                                b_FD60_9
#define lv_ref_leak_rough_leak_susp              b_FD62_1
#define lv_refu                                  b_FD62_2
#define lv_refu_1                                b_FD62_3
#define lv_refu_dmtl                             b_FD62_4
#define lv_refu_end                              b_FD62_5
#define lv_refu_rls_diag                         b_FD62_7
#define lv_refu_val                              b_FD62_8
#define lv_refu_val_1                            b_FD62_9
#define lv_req_cps_close_rough                   b_FD62_11
#define lv_req_ena_rough_leak                    b_FD62_13
#define lv_req_pwl_rough_leak                    b_FD62_14
#define lv_req_pwl_small_leak                    b_FD62_15
#define lv_rough_leak_susp_1                     b_FD64_1
#define lv_rough_leak_susp_2                     b_FD64_3
#define lv_rough_leak_susp_3                     b_FD64_4
#define lv_rough_leak_susp_4                     b_FD64_5
#define lv_rough_leak_susp_set                   b_FD64_6
#define lv_sdr_dmtl                              b_FD64_7
#define lv_t_dly_dmtl_pwl                        b_FD64_11
#define lv_thd_cur_dmtl_dif_mes                  b_FD64_12
#define lv_vb_dif_max                            b_FD64_13
#define lv_vb_dmtl_fil                           b_FD64_14
#define lv_vb_range_dmtl                         b_FD64_15
#define lv_dmtl_eol                              b_FD66_5
#define lv_err_sig_dmtl                          b_FD66_11
#define lv_rough_leak_mes_len                    b_FD66_12
#define lv_small_leak_mes_len                    b_FD66_13
#define lv_chk_dmtl_vld                          b_FD66_14
#define lv_ctr_cnl_small_leak_mes                b_FD66_15
#define lv_ena_main_dmtl_fuc                     b_FD68_12
#define lv_req_rough_leak                        b_FD68_13
#define lv_ena_fuc                               b_FD68_14
#define lv_req_obd_diag                          b_FD68_15
#define lv_fuc_open                              b_FD6A_3
#define lv_fuc_int                               b_FD6A_4
#define lv_knk_1___6                             b_FD6A_14
#define lv_knk_1                                 b_FD6A_15
#define lv_knk_5                                 b_FD6C_0
#define lv_knk_3                                 b_FD6C_1
#define lv_knk_6                                 b_FD6C_2
#define lv_knk_2                                 b_FD6C_3
#define lv_knk_4                                 b_FD6C_4
#define lv_run_eng                               b_FD7A_3
#define lv_syn_eng                               b_FD7A_4
#define lv_cru_new_data                          b_FD7E_4
#define lv_err_mu                                b_FD7E_13
#define lv_err_tmp_mu                            b_FD7E_14
#define lv_off_mtc_iv_mu_mon                     b_FD80_2
#define lv_tqi_mon_act_mon2                      b_FD86_0
#define lv_n_lim_etc_mon2                        b_FD86_1
#define lv_err_conv_mon2                         b_FD86_2
#define lv_err_n_32_mon2                         b_FD86_3
#define lv_err_tqi_isc_mon2                      b_FD86_4
#define lv_err_tq_loss_mon2                      b_FD86_5
#define lv_err_pvs_mon2                          b_FD86_6
#define lv_err_tps_mon2                          b_FD86_7
#define lv_err_maf_mon2                          b_FD86_8
#define lv_err_tran_ena_mon2                     b_FD86_11
#define lv_ch_act_iga_mon2                       b_FD86_13
#define lv_es_mon2                               b_FD86_14
#define lv_st_mon2                               b_FD86_15
#define lv_n_lim_req_mon2                        b_FD88_10
#define lv_off_mtc_iv_mu_mon2                    b_FD88_11
#define lv_off_iv_mon2                           b_FD88_12
#define lv_off_mtc_mon2                          b_FD88_13
#define lv_err_tqi_av_mon2                       b_FD88_14
#define lv_err_tqi_n_max_mon2                    b_FD88_15
#define lv_ld                                    b_FD94_3
#define lv_ast                                   b_FD9A_3
#define lv_wup                                   b_FD9A_4
#define lv_cop_1                                 b_FD9A_6
#define lv_sawup                                 b_FD9A_7
#define lv_cop_2                                 b_FD9A_9
#define lv_fl                                    b_FD9A_10
#define lv_reac                                  b_FD9A_12
#define lv_vs_max_fcut                           b_FD9A_14
#define lv_n_max                                 b_FD9A_15
#define lv_accin                                 b_FD9C_7
#define lv_err_diag                              b_FD9E_0
#define lv_err_carb                              b_FD9E_1
#define lv_knk_act                               b_FD9E_2
#define lv_n_dyn                                 b_FD9E_8
#define knk_ad_circuit_1                         b_FD9E_10
#define knk_ad_ron                               b_FD9E_11
#define lv_knk_lih                               b_FD9E_13
#define lv_cam_grd_in                            b_FDA2_4
#define lv_ivvt_ad_t_in                          b_FDA2_7
#define lv_cam_grd_ex                            b_FDA4_4
#define lv_ivvt_ad_t_ex                          b_FDA4_7
#define lv_lam_slow                              b_FDA8_1
#define lv_fsd_lock                              b_FDA8_5
#define lv_sa_diag_cdn                           b_FDAA_9
#define lv_t_diag_sa                             b_FDAA_10
#define lv_sav_diag_cnl                          b_FDAA_15
#define lv_err_vls_down_act_chk_1                b_FDB6_4
#define lv_err_vls_down_act_chk_2                b_FDB6_5
#define lv_err_rly_main                          b_FDBE_1
#define lv_err_tqi_lim                           b_FDC0_3
#define lv_err_amp                               b_FDC2_5
#define lv_err_cs                                b_FDC4_2
#define lv_err_dmtlm                             b_FDC4_10
#define lv_hdmtl_on                              b_FDCE_4
#define lv_im_ef                                 b_FDCE_6
#define lv_vim                                   b_FDCE_13

/* Idle setpoint selection, intake switching and canister purge. */
#define idle_cs_targets_latched                  b_FD38_3
#define idle_ch_2_reduced                        b_FD38_4
#define idle_ch_2_reduction_pending              b_FD38_5
#define idle_dri_acin_hold                       b_FD38_8
#define idle_ch_2_enabled                        b_FD38_9
#define idle_bat_drive_hold                      b_FD38_10
#define idle_heat_drive_hold                     b_FD38_11
#define idle_speed_diag_override                 b_FD8C_9
#define idle_entry_pending                       b_FD34_14
#define vim_diag_override                        b_FD8C_6
#define vim_output_cmd                           b_FDCC_13
#define cp_phase_active                          b_FD94_7

/* Fuel film, lambda delay correction and sensor plausibility. */
#define tia_diag_span_reached                    b_FD4C_2
#define tia_plaus_speed_met                      b_FD4C_3
#define tia_plaus_idle_met                       b_FD4C_4
#define tia_plaus_load_met                       b_FD4C_6
#define tco_span_test_done                       b_FD4A_10
#define wall_film_enabled                        b_FD4E_0
#define ti_bank_decay_1                          b_FD4E_2
#define ti_bank_decay_2                          b_FD4E_3
#define n_dly_stable                             b_FDA8_2
#define maf_dly_stable                           b_FDA8_9
#define lam_dly_p_in_range                       b_FD40_6
#define fsd_low_maf_inhibit                      b_FD40_3

/* Pedal gradient thresholds and anti-jerk timing. */
#define pvs_grd_above_tra_knk                    b_FD44_10
#define pvs_grd_above_iga_tra                    b_FD42_14
#define pvs_grd_below_bol_or_falling             b_FD42_15
#define pvs_grd_pu_reached                       b_FD44_0
#define aj_ignition_delay_active                 b_FD1A_1
#define aj_pedal_window_active                   b_FD1A_2
#define aj_gear_hold                             b_FD1A_3
#define aj_trigger_delay_active                  b_FD1A_4

/* Idle controller timing, transition history and load compensation. */
#define flag_at_in_gear_prev                     b_FD9C_9
#define flag_ac_req_prev                         b_FD9C_10
#define flag_ac_delay_armed_prev                 b_FD9C_11
#define isa_d_active                             b_FD36_10
#define isa_d_triggered                          b_FD36_11
#define isa_i_boost_applied                      b_FD36_12
#define isa_use_moving_i_limits                  b_FD36_13
#define isa_moving_timer_started                 b_FD36_14
#define idle_rpm_err_filter_latched              b_FD36_15
#define isa_40ms_update                          b_FD38_0
#define isa_first_idle_update                    b_FD38_1
#define isa_tracking_min_rpm                     b_FD38_2
#define isa_sap_transient_loaded                 b_FD46_14

/* ---- System & Scheduler ---- */
#define flag_igk_on              b_FD78_6    /* ignition key KL15 / ECU supply active */
#define flag_task_q_hi_ovf       b_FD84_6    /* high-priority task ring overflow */
#define flag_task_q_med_ovf      b_FD84_7    /* medium-priority task ring overflow */
#define flag_task_q_lo_ovf       b_FD84_8    /* low-priority task ring overflow */

/* Manifold pressure gradient tests and MAF accumulator selection. */
#define map_grd_above_iga_tra            b_FD42_8
#define map_grd_above_tra_knk            b_FD42_9
#define map_grd_decreasing               b_FD42_10
#define maf_read_buffer_a                b_FD78_11

/* Knock adaptation requests and lambda sampling inhibits. */
#define fac_ron_inc_req                  b_FD3A_11
#define fac_ron_dec_req                  b_FD3A_12
#define fac_ron_ad_inhibit               b_FD3A_13
#define vls_up_sample_inhibit_1          b_FD78_0
#define vls_down_sample_inhibit_1        b_FD78_1
#define vls_up_sample_inhibit_2          b_FD78_2
#define vls_down_sample_inhibit_2        b_FD78_3

#define flag_ds2_relay_ovr       b_FD8C_3    /* DS2 actuator override active for afterrun relay */
#define flag_afterrun_req        b_FDCE_5    /* afterrun / cooling fan relay request */
#define flag_afterrun_out        b_FDCC_5    /* afterrun / cooling fan relay output mirror */
#define scratch_bit0            b_FDAE_0     /* bit 0 of shared bit-addressable scratch word i_FDAE */
#define scratch_bit1            b_FDAE_1     /* bit 1 of shared bit-addressable scratch word i_FDAE */
#define scratch_bit2            b_FDAE_2     /* bit 2 of shared bit-addressable scratch word i_FDAE */
#define scratch_bit4            b_FDAE_4     /* bit 4 of shared bit-addressable scratch word i_FDAE */
#define scratch_bit5            b_FDAE_5     /* bit 5 of shared bit-addressable scratch word i_FDAE */
#define ds2_session_active      b_FD96_11    /* DS2 diagnostic session / override active */
#define flag_vb_low_supply      b_FD78_7     /* battery supply voltage below threshold */
#define scratch_bit9            b_FDAE_9     /* bit 9 of shared bit-addressable scratch word i_FDAE */
#define fmon_entry_latch        b_FDA0_5     /* fault-entry helper latch flag */

/* ---- Engine Operating States ---- */
#define opst_stop                b_FD2C_7    /* engine stopped */
#define opst_start               b_FD2C_8    /* engine cranking / start */
#define opst_idle                b_FD2C_9    /* idle operating state */
#define opst_part_load           b_FD2C_10   /* part-load operating state */
#define opst_overrun             b_FD2C_11   /* overrun / deceleration */
#define opst_puc                 b_FD2C_12   /* fuel-cut overrun (PUC) */
#define fcut_cyl1_req           b_FD30_13    /* cylinder 1 fuel-cut request flag */
#define fcut_cyl2_req           b_FD30_14    /* cylinder 2 fuel-cut request flag */
#define fcut_cyl3_req           b_FD30_15    /* cylinder 3 fuel-cut request flag */
#define fcut_cyl4_req           b_FD32_0     /* cylinder 4 fuel-cut request flag */
#define fcut_cyl5_req           b_FD32_1     /* cylinder 5 fuel-cut request flag */
#define fcut_cyl6_req           b_FD32_2     /* cylinder 6 fuel-cut request flag */
#define fcut_all_req_ign        b_FD32_4     /* all-cylinder fuel-cut request (EEPROM / ignition supply check) */
#define fcut_all_req_km         b_FD32_5     /* all-cylinder fuel-cut request (km-counter / speed suppression) */
#define iga_ramp_lim_active     b_FD1A_0     /* ignition angle ramp limiter active */
#define isa_pwm_ctrl_active     b_FD36_9     /* idle speed actuator PWM closed-loop control active */
#define vanos_in_timer_done     b_FD9A_5     /* intake VANOS cam-channel timer expired */
#define vanos_ex_timer_done     b_FD9E_3     /* exhaust VANOS cam-channel timer expired */
#define fcut_cyl1_ign_req       b_FD30_7     /* cylinder 1 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl2_ign_req       b_FD30_8     /* cylinder 2 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl3_ign_req       b_FD30_9     /* cylinder 3 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl4_ign_req       b_FD30_10    /* cylinder 4 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl5_ign_req       b_FD30_11    /* cylinder 5 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl6_ign_req       b_FD30_12    /* cylinder 6 ignition/ramp/pedal fuel-cut request */
#define fcut_cyl1_active        b_FD72_14    /* cylinder 1 combined active fuel-cut output flag */
#define fcut_cyl2_active        b_FD72_15    /* cylinder 2 combined active fuel-cut output flag */
#define fcut_cyl3_active        b_FD74_0     /* cylinder 3 combined active fuel-cut output flag */
#define fcut_cyl4_active        b_FD74_1     /* cylinder 4 combined active fuel-cut output flag */
#define fcut_cyl5_active        b_FD74_2     /* cylinder 5 combined active fuel-cut output flag */
#define fcut_cyl6_active        b_FD74_3     /* cylinder 6 combined active fuel-cut output flag */
#define iga_lgrd_ramp_done      b_FD54_0     /* ignition angle gradient ramp step complete */
#define iga_lgrd_ramp_dir       b_FD52_15    /* ignition angle gradient ramp direction/active flag */
#define ign_ramp_init_flag      b_FD2C_2     /* ignition angle ramp initialization flag */
#define ign_ramp_hold_flag      b_FD2E_15    /* ignition angle ramp hold flag */
#define ign_tq_red_req_a        b_FD32_12    /* ignition torque-reduction request flag A */
#define ign_tq_red_req_b        b_FD32_13    /* ignition torque-reduction request flag B */
#define ign_ramp_en_flag        b_FD9A_11    /* ignition angle ramp enable flag */
#define vanos_cam_ctrl_en       b_FD3A_0     /* VANOS camshaft position control enable flag */
#define knk_ad_ee_loaded        b_FD3A_14    /* knock adaptation table loaded from EEPROM */
#define teg_dew_b1_dry          b_FD12_1     /* bank 1 exhaust dew-point threshold reached (sensor dry) */
#define teg_dew_b2_dry          b_FD12_2     /* bank 2 exhaust dew-point threshold reached (sensor dry) */
#define tps_ad_bol_req          b_FD14_0     /* TPS bottom-of-limit adaptation reset/relearn request */

/* ---- Drivetrain & A/C ---- */
#define cfg_trans_auto           b_FD9C_0    /* automatic transmission present */
#define cfg_trans_smg            b_FD20_8    /* SMG / automated manual transmission present */
#define flag_at_in_gear          b_FD9C_8    /* AT/SMG drive gear engaged */
#define flag_clutch_pressed      b_FD2E_6    /* manual clutch pedal pressed */
#define flag_ac_req              b_FD9C_6    /* A/C compressor request */
#define flag_ac_delay_armed      b_FD9C_12   /* A/C engagement delay curve armed */
#define flag_ac_clutch_on        b_FD9C_13   /* A/C clutch relay engaged */
#define flag_brake_sw           b_FD2E_3     /* primary brake light switch active */
#define flag_brake_test_sw      b_FD2E_4     /* secondary brake test switch active */
#define flag_vs_valid           b_FD50_8     /* filtered vehicle speed signal valid */
#define cfg_can_asc_present     b_FD9C_2     /* CAN ASC/DSC module present / detected */
#define cfg_can_egs_present     b_FD9C_4     /* CAN EGS transmission module present / detected */
#define can_rx_slot1_valid      b_FD1E_6     /* CAN RX slot 1 message valid flag */
#define can_rx_cruise_btn       b_FD20_2     /* CAN RX cruise control status/button bit */
#define cruise_active_latch     b_FD18_2     /* cruise control FSM active engagement latch */
#define ac_delay_curve_armed    b_FD9C_14    /* A/C compressor engage delay curve armed flag */

/* ---- Fault Monitor & Safety ---- */
#define fmon_fault_active        b_FDA0_6    /* bit 6 of i_u16_FDA0: fault active in current check */
#define mon_l2_fault_latch       b_FD80_1    /* Level-2 safety monitor fault latch */
#define mon_l2_fault_latch_inv   b_FDFE_9    /* inverted mirror of mon_l2_fault_latch */
#define ee_load_inhibit          b_FD46_5    /* inhibit EEPROM record restore on startup */
#define fmon_obd_cycle_en        b_FD46_7    /* OBD drive-cycle diagnostic test enable */
#define flag_eol_mode_active     b_FD9C_3    /* EOL / output-stage diagnostic test active */
#define flash_ee_block_found     b_FD6E_15   /* valid emulated EEPROM flash block found */
#define flt_tps_plaus            b_FD16_2    /* TPS dual-channel plausibility fault active */
#define flt_crank_sensor        b_FDB2_1     /* FLT_001 crankshaft position sensor fault active */
#define flt_crank_cam_sync      b_FDB2_2     /* FLT_002 crank/cam synchronization fault active */
#define flt_o2_up_b1_stuck      b_FDB2_15    /* FLT_015 upstream O2 bank 1 stuck/slow fault active */
#define flt_o2_up_b2_stuck      b_FDB4_0     /* FLT_016 upstream O2 bank 2 stuck/slow fault active */
#define flt_o2_heat_up_b1       b_FDB4_4     /* FLT_020 upstream O2 heater bank 1 fault active */
#define flt_o2_heat_up_b2       b_FDB4_6     /* FLT_022 upstream O2 heater bank 2 fault active */
#define flt_o2_dn_bank1         b_FDB4_13    /* FLT_029 downstream O2 sensor bank 1 fault active */
#define flt_o2_dn_bank2         b_FDB6_7     /* FLT_039 downstream O2 sensor bank 2 fault active */
#define flt_cp_valve_stage      b_FDB6_13    /* FLT_045 canister purge valve output-stage fault active */
#define flt_can_rx_slot3        b_FDBA_15    /* FLT_079 CAN RX slot 3 (ASC/DSC) timeout fault active */
#define flt_sa_valve_stage      b_FDBC_12    /* FLT_092 secondary-air valve output-stage fault active */
#define flt_cp_purge_flow       b_FDC0_13    /* canister purge flow diagnostic fault active */
#define flt_tco_plaus           b_FD48_5     /* coolant temperature plausibility fault active */
#define flt_vanos_any           b_FD26_9     /* composite VANOS fault inhibit flag (b_FDBA_0 || b_FDB8_14 || b_FDB8_15) */
#define flt_tps_ch1_latch       b_FD14_9     /* TPS channel 1 fault latch */
#define flt_tps_ch2_latch       b_FD14_10    /* TPS channel 2 fault latch */
#define flt_vs_sensor           b_FDB2_4     /* FLT_004 vehicle speed sensor fault active */
#define flt_o2_up_b1_diag       b_FDB4_1     /* FLT_017 upstream O2 bank 1 diagnostic fault active */
#define flt_o2_up_b2_diag       b_FDB4_3     /* FLT_019 upstream O2 bank 2 diagnostic fault active */
#define flt_o2_heat_dn_b1       b_FDB4_8     /* FLT_024 downstream O2 heater bank 1 fault active */
#define flt_o2_heat_dn_b2       b_FDB4_10    /* FLT_026 downstream O2 heater bank 2 fault active */
#define flt_misfire_cyl1        b_FDB8_4     /* FLT_052 cylinder 1 misfire fault active */
#define flt_misfire_cyl2        b_FDB8_5     /* FLT_053 cylinder 2 misfire fault active */
#define flt_misfire_cyl3        b_FDB8_6     /* FLT_054 cylinder 3 misfire fault active */
#define flt_misfire_cyl4        b_FDB8_7     /* FLT_055 cylinder 4 misfire fault active */
#define flt_misfire_cyl5        b_FDB8_8     /* FLT_056 cylinder 5 misfire fault active */
#define flt_misfire_cyl6        b_FDB8_9     /* FLT_057 cylinder 6 misfire fault active */
#define flt_vanos_in_stage      b_FDB8_14    /* FLT_062 intake VANOS solenoid output-stage fault active */
#define flt_vanos_ex_stage      b_FDB8_15    /* FLT_063 exhaust VANOS solenoid output-stage fault active */
#define flt_immo_timeout        b_FDBC_4     /* FLT_084 immobilizer EWS timeout fault active */
#define flt_knock_cyl1          b_FDBC_6     /* FLT_086 cylinder 1 knock diagnostic fault active */
#define flt_knock_cyl2          b_FDBC_7     /* FLT_087 cylinder 2 knock diagnostic fault active */
#define flt_knock_cyl3          b_FDBC_8     /* FLT_088 cylinder 3 knock diagnostic fault active */
#define flt_knock_cyl4          b_FDBC_9     /* FLT_089 cylinder 4 knock diagnostic fault active */
#define flt_knock_cyl5          b_FDBC_10    /* FLT_090 cylinder 5 knock diagnostic fault active */
#define flt_knock_cyl6          b_FDBC_11    /* FLT_091 cylinder 6 knock diagnostic fault active */
#define flt_sa_pump_stage       b_FDBC_13    /* FLT_093 secondary-air pump relay output-stage fault active */
#define flt_sa_flow_diag        b_FDBE_0     /* FLT_096 secondary-air flow diagnostic fault active */
#define flt_brake_sw_plaus      b_FDC0_5     /* FLT_117 brake switch plausibility fault active */
#define flt_dmtl_pump_stage     b_FDC4_8     /* FLT_152 DMTL pump output-stage fault active */
#define flt_dmtl_valve_stage    b_FDC4_9     /* FLT_153 DMTL changeover valve output-stage fault active */
#define flt_tia_plaus           b_FD4A_9     /* intake air temperature plausibility fault active */
#define flt_tco_model_ok        b_FD4A_11    /* coolant temperature plausibility model check flag */

/* ---- Subsystems ---- */
#define lam_bank_sel             b_FDA8_10   /* lambda controller active bank toggle (0/1) */
#define flt_o2_up_bank1          b_FDB2_14   /* upstream O2 sensor bank 1 fault */
#define flt_o2_up_bank2          b_FDB4_2    /* upstream O2 sensor bank 2 fault */
#define flt_maf_sensor           b_FD42_6    /* MAF sensor fault active */
#define flag_acr_abort           b_FD18_14   /* DS2 actuator / ACR test abort flag */
#define flag_idle_heat_req       b_FD1C_12   /* idle setpoint heater/load lift request */
#define cfg_sa_diag_dis          b_FD1C_3    /* secondary-air diagnostic disable flag */
#define flag_sa_diag_done        b_FDAA_12   /* secondary-air flow diagnostic completed */
#define flag_sa_timer_running    b_FDAA_8    /* secondary-air elapsed-time measurement active */
#define flag_iga_overrun_act     b_FD9E_4    /* ignition overrun/phase correction active */
#define cfg_cat_1bank_2o2       b_FD1A_6     /* catalyst config: 1-bank / 2-O2-sensor layout */
#define cfg_cat_2bank_2o2       b_FD1A_8     /* catalyst config: 2-bank / 2-upstream-O2 layout */
#define cfg_cat_2bank_4o2       b_FD1A_9     /* catalyst config: 2-bank / 4-O2-sensor OBD-II layout */
#define lam_cat_mon_active      b_FDB0_3     /* catalyst oxygen-storage monitor test active */
#define lam_diag_step_rdy       b_FDB0_9     /* lambda sensor diagnostic step ready/active */
#define cp_diag_step_req        b_FD96_3     /* canister purge diagnostic PWM step request */
#define sa_valve_cmd            b_FDCE_1     /* secondary-air switching valve command */
#define sa_valve_out            b_FDCC_1     /* secondary-air switching valve output bit */
#define ds2_act_sa_valve_ovr    b_FD90_1     /* DS2 actuator override for secondary-air valve */
#define sa_pump_relay_cmd       b_FDCE_12    /* secondary-air pump relay command */
#define sa_diag_ee_ready        b_FD1C_7     /* secondary-air diagnostic EEPROM readiness flag */
#define sa_diag_latch_set       b_FDAA_0     /* secondary-air flow diagnostic latch flag */
#define sa_diag_flow_done       b_FDAA_1     /* secondary-air flow diagnostic cycle complete */
#define sa_diag_b1_active       b_FDAA_4     /* secondary-air bank 1 diagnostic window active */
#define sa_diag_b2_active       b_FDAA_5     /* secondary-air bank 2 diagnostic window active */
#define sa_diag_sched_rdy       b_FDAA_6     /* secondary-air diagnostic scheduler ready flag */
#define ds2_act_dmtl_valve_ovr  b_FD8C_5     /* DS2 actuator override for DMTL changeover valve */
#define dmtl_eol_test_req       b_FD66_4     /* DMTL end-of-line / purge test active request */
#define dmtl_leak_chk_done      b_FD66_8     /* DMTL tank leak check phase complete */
#define dmtl_ref_chk_done       b_FD66_9     /* DMTL reference orifice check complete */
#define dmtl_pump_chk_done      b_FD66_10    /* DMTL pump current check complete */
#define ds2_act_inj1_cut        b_FD8E_10    /* DS2 actuator test cylinder 1 injector cut override */
#define ds2_act_inj2_cut        b_FD8E_11    /* DS2 actuator test cylinder 2 injector cut override */
#define ds2_act_inj3_cut        b_FD8E_12    /* DS2 actuator test cylinder 3 injector cut override */
#define ds2_act_inj4_cut        b_FD8E_13    /* DS2 actuator test cylinder 4 injector cut override */
#define ds2_act_inj5_cut        b_FD8E_14    /* DS2 actuator test cylinder 5 injector cut override */
#define ds2_act_inj6_cut        b_FD8E_15    /* DS2 actuator test cylinder 6 injector cut override */
#define cfg_cat_obd_en          b_FD26_0     /* catalyst / OBD-II diagnostic monitoring enabled */
#define cfg_o2_dn_present       b_FD1C_2     /* downstream O2 sensors configured/present */
#define sa_diag_flow_abort      b_FDAA_2     /* secondary-air flow diagnostic abort/inhibit flag */
#define sa_diag_active          b_FDAA_11    /* secondary-air diagnostic cycle active flag */
#define dmtl_valve_cmd          b_FDCE_0     /* DMTL changeover valve command */
#define dmtl_valve_out          b_FDCC_0     /* DMTL changeover valve output bit */
#define ds2_act_dmtl_pump_ovr   b_FD8C_4     /* DS2 actuator override for DMTL pump */
#define dmtl_ref_phase_en       b_FD54_12    /* DMTL reference orifice measurement phase active */
#define dmtl_fault_latched      b_FD54_13    /* DMTL leak/system fault condition latched */
#define dmtl_run_inhibit        b_FD5E_11    /* DMTL diagnostic run inhibit flag */
#define dmtl_afterrun_req       b_FD64_0     /* DMTL afterrun diagnostic test request */
#define dmtl_pump_on_req        b_FD66_7     /* DMTL pump motor energize request */

/* ==========================================================================
 * Remaining Address-Named & Subsystem Globals
 * ========================================================================== */
extern bit b37_FD1A_3, b37_FD4A_12, b37_FD4A_13, b37_FD4A_8, b37_FD62_14, b_F166_6, b_F16A_6, b_F18E_6, b_F194_6, b_F1CA_7;
extern bit b_F1D6_2, b_F1D6_3, b_FD00_0, b_FD00_1, b_FD00_2, b_FD00_3, b_FD00_4, b_FD00_6, b_FD00_7, b_FD06_1;
extern bit b_FD06_6, b_FD08_0, b_FD08_1, b_FD08_11, b_FD08_15, b_FD08_2, b_FD08_3, b_FD08_4, b_FD08_5, b_FD08_6;
extern bit b_FD08_7, b_FD08_8, b_FD08_9, b_FD0A_10, b_FD0A_11, b_FD0A_9, b_FD0C_12, b_FD0C_13, b_FD0C_4, b_FD0C_6;
extern bit b_FD0C_7, b_FD0C_8, b_FD0C_9, b_FD0E_12, b_FD0E_13, b_FD0E_14, b_FD0E_15, b_FD0E_2, b_FD0E_3, b_FD0E_4;
extern bit b_FD0E_7, b_FD10_0, b_FD10_1, b_FD10_10, b_FD10_11, b_FD10_12, b_FD10_13, b_FD10_14, b_FD10_15, b_FD10_2;
extern bit b_FD10_3, b_FD10_4, b_FD10_5, b_FD10_6, b_FD10_7, b_FD10_8, b_FD10_9, b_FD12_0, b_FD12_1, b_FD12_10;
extern bit b_FD12_11, b_FD12_2, b_FD12_3, b_FD12_7, b_FD12_8, b_FD14_0, b_FD14_1, b_FD14_10, b_FD14_11, b_FD14_12;
extern bit b_FD14_13, b_FD14_14, b_FD14_15, b_FD14_2, b_FD14_3, b_FD14_4, b_FD14_5, b_FD14_6, b_FD14_7, b_FD14_8;
extern bit b_FD14_9, b_FD16_0, b_FD16_1, b_FD16_14, b_FD16_2, b_FD16_3, b_FD16_6, b_FD16_7, b_FD18_1, b_FD18_12;
extern bit b_FD18_14, b_FD18_15, b_FD18_2, b_FD18_5, b_FD18_6, b_FD1A_0, b_FD1A_10, b_FD1A_11, b_FD1A_12, b_FD1A_13, b_FD1A_14;
extern bit b_FD1A_15, b_FD1A_1, b_FD1A_2, b_FD1A_3, b_FD1A_5, b_FD1A_6, b_FD1A_7, b_FD1A_8, b_FD1A_9, b_FD1C_0, b_FD1C_1;
extern bit b_FD1C_10, b_FD1C_11, b_FD1C_12, b_FD1C_13, b_FD1C_15, b_FD1C_2, b_FD1C_3, b_FD1C_4, b_FD1C_5, b_FD1C_6;
extern bit b_FD1C_7, b_FD1C_8, b_FD1C_9, b_FD1E_0, b_FD1E_1, b_FD1E_10, b_FD1E_2, b_FD1E_3, b_FD1E_4, b_FD1E_5;
extern bit b_FD1E_6, b_FD1E_8, b_FD1E_9, b_FD20_0, b_FD20_1, b_FD20_11, b_FD20_12, b_FD20_2, b_FD20_7, b_FD20_8;
extern bit b_FD22_0, b_FD22_1, b_FD22_12, b_FD22_14, b_FD22_15, b_FD24_0, b_FD24_10, b_FD24_13, b_FD24_15, b_FD24_7, b_FD24_8, b_FD24_9, b_FD26_0;
extern bit b_FD26_1, b_FD26_10, b_FD26_11, b_FD26_12, b_FD26_13, b_FD26_14, b_FD26_15, b_FD26_2, b_FD26_3, b_FD26_4;
extern bit b_FD26_5, b_FD26_6, b_FD26_7, b_FD26_8, b_FD26_9, b_FD28_0, b_FD28_1, b_FD28_10, b_FD28_11, b_FD28_12;
extern bit b_FD28_14, b_FD28_15, b_FD28_2, b_FD28_5, b_FD28_6, b_FD28_7, b_FD28_8, b_FD28_9, b_FD2A_0, b_FD2A_1;
extern bit b_FD2A_12, b_FD2A_13, b_FD2A_14, b_FD2A_15, b_FD2A_2, b_FD2A_3, b_FD2A_4, b_FD2A_5, b_FD2A_6, b_FD2C_0;
extern bit b_FD2C_1, b_FD2C_10, b_FD2C_11, b_FD2C_12, b_FD2C_13, b_FD2C_14, b_FD2C_15, b_FD2C_2, b_FD2C_3, b_FD2C_4;
extern bit b_FD2C_5, b_FD2C_6, b_FD2C_7, b_FD2C_8, b_FD2C_9, b_FD2E_0, b_FD2E_11, b_FD2E_13, b_FD2E_15, b_FD2E_2;
extern bit b_FD2E_3, b_FD2E_4, b_FD2E_5, b_FD2E_6, b_FD2E_7, b_FD2E_8, b_FD30_10, b_FD30_11, b_FD30_12, b_FD30_13;
extern bit b_FD30_14, b_FD30_15, b_FD30_2, b_FD30_3, b_FD30_4, b_FD30_5, b_FD30_6, b_FD30_7, b_FD30_8, b_FD30_9;
extern bit b_FD32_0, b_FD32_1, b_FD32_10, b_FD32_11, b_FD32_12, b_FD32_13, b_FD32_14, b_FD32_2, b_FD32_3, b_FD32_4;
extern bit b_FD32_5, b_FD32_6, b_FD32_7, b_FD32_8, b_FD34_0, b_FD34_1, b_FD34_10, b_FD34_11, b_FD34_12, b_FD34_14;
extern bit b_FD34_15, b_FD34_2, b_FD34_3, b_FD34_4, b_FD34_5, b_FD34_6, b_FD34_7, b_FD36_0, b_FD36_1, b_FD36_10;
extern bit b_FD36_11, b_FD36_12, b_FD36_13, b_FD36_14, b_FD36_15, b_FD36_2, b_FD36_3, b_FD36_4, b_FD36_8, b_FD36_9;
extern bit b_FD38_0, b_FD38_1, b_FD38_12, b_FD38_13, b_FD38_15, b_FD38_6, b_FD3A_0, b_FD3A_1, b_FD3A_13, b_FD3A_14;
extern bit b_FD3A_2, b_FD3A_4, b_FD3A_5, b_FD3C_0, b_FD3C_1, b_FD3C_10, b_FD3C_11, b_FD3C_12, b_FD3C_13, b_FD3C_2;
extern bit b_FD3C_3, b_FD3C_4, b_FD3C_5, b_FD3C_6, b_FD3C_7, b_FD3C_8, b_FD3C_9, b_FD3E_10, b_FD3E_11, b_FD3E_12;
extern bit b_FD3E_13, b_FD3E_14, b_FD3E_15, b_FD3E_5, b_FD3E_6, b_FD3E_7, b_FD3E_8, b_FD3E_9, b_FD40_0, b_FD40_10;
extern bit b_FD40_11, b_FD40_12, b_FD40_13, b_FD40_14, b_FD40_15, b_FD40_3, b_FD40_4, b_FD40_8, b_FD40_9, b_FD42_0;
extern bit b_FD42_1, b_FD42_10, b_FD42_13, b_FD42_2, b_FD42_6, b_FD42_8, b_FD42_9, b_FD44_13, b_FD44_14, b_FD44_15;
extern bit b_FD44_3, b_FD44_4, b_FD44_5, b_FD46_0, b_FD46_1, b_FD46_10, b_FD46_11, b_FD46_12, b_FD46_13, b_FD46_14;
extern bit b_FD46_15, b_FD46_2, b_FD46_3, b_FD46_4, b_FD46_5, b_FD46_6, b_FD46_7, b_FD46_8, b_FD46_9, b_FD48_0;
extern bit b_FD48_1, b_FD48_10, b_FD48_11, b_FD48_12, b_FD48_13, b_FD48_14, b_FD48_15, b_FD48_2, b_FD48_3, b_FD48_4;
extern bit b_FD48_5, b_FD48_6, b_FD48_7, b_FD48_8, b_FD48_9, b_FD4A_0, b_FD4A_1, b_FD4A_10, b_FD4A_11, b_FD4A_12;
extern bit b_FD4A_13, b_FD4A_14, b_FD4A_15, b_FD4A_2, b_FD4A_3, b_FD4A_4, b_FD4A_5, b_FD4A_6, b_FD4A_7, b_FD4A_9;
extern bit b_FD4C_0, b_FD4C_1, b_FD4C_10, b_FD4C_11, b_FD4C_12, b_FD4C_13, b_FD4C_14, b_FD4C_2, b_FD4C_3, b_FD4C_4;
extern bit b_FD4C_5, b_FD4C_6, b_FD4C_7, b_FD4C_8, b_FD4C_9, b_FD4E_0, b_FD4E_1, b_FD4E_11, b_FD4E_12, b_FD4E_13;
extern bit b_FD4E_14, b_FD4E_15, b_FD4E_2, b_FD4E_3, b_FD4E_4, b_FD4E_5, b_FD4E_6, b_FD4E_7, b_FD4E_8, b_FD4E_9;
extern bit b_FD50_11, b_FD50_13, b_FD50_8, b_FD50_9, b_FD52_10, b_FD52_11, b_FD52_12, b_FD52_13, b_FD52_14, b_FD52_15;
extern bit b_FD52_4, b_FD52_6, b_FD52_7, b_FD52_8, b_FD52_9, b_FD54_0, b_FD54_1, b_FD54_10, b_FD54_11, b_FD54_12;
extern bit b_FD54_13, b_FD54_14, b_FD54_15, b_FD54_3, b_FD54_4, b_FD54_5, b_FD54_6, b_FD54_7, b_FD54_8, b_FD54_9;
extern bit b_FD56_0, b_FD56_1, b_FD56_10, b_FD56_11, b_FD56_12, b_FD56_13, b_FD56_14, b_FD56_15, b_FD56_2, b_FD56_3;
extern bit b_FD56_4, b_FD56_5, b_FD56_6, b_FD56_7, b_FD56_8, b_FD56_9, b_FD58_0, b_FD58_1, b_FD58_10, b_FD58_11;
extern bit b_FD58_12, b_FD58_13, b_FD58_14, b_FD58_15, b_FD58_2, b_FD58_3, b_FD58_4, b_FD58_5, b_FD58_6, b_FD58_7;
extern bit b_FD58_8, b_FD58_9, b_FD5A_0, b_FD5A_1, b_FD5A_10, b_FD5A_11, b_FD5A_12, b_FD5A_13, b_FD5A_14, b_FD5A_15;
extern bit b_FD5A_2, b_FD5A_3, b_FD5A_4, b_FD5A_5, b_FD5A_6, b_FD5A_7, b_FD5A_8, b_FD5A_9, b_FD5C_0, b_FD5C_1;
extern bit b_FD5C_10, b_FD5C_11, b_FD5C_12, b_FD5C_13, b_FD5C_14, b_FD5C_15, b_FD5C_2, b_FD5C_3, b_FD5C_4, b_FD5C_5;
extern bit b_FD5C_6, b_FD5C_7, b_FD5C_8, b_FD5C_9, b_FD5E_0, b_FD5E_1, b_FD5E_10, b_FD5E_11, b_FD5E_12, b_FD5E_13;
extern bit b_FD5E_14, b_FD5E_15, b_FD5E_2, b_FD5E_3, b_FD5E_4, b_FD5E_5, b_FD5E_6, b_FD5E_7, b_FD5E_8, b_FD5E_9;
extern bit b_FD60_0, b_FD60_1, b_FD60_10, b_FD60_11, b_FD60_12, b_FD60_13, b_FD60_14, b_FD60_15, b_FD60_2, b_FD60_3;
extern bit b_FD60_4, b_FD60_5, b_FD60_6, b_FD60_7, b_FD60_8, b_FD60_9, b_FD62_0, b_FD62_1, b_FD62_10, b_FD62_11;
extern bit b_FD62_12, b_FD62_13, b_FD62_14, b_FD62_15, b_FD62_2, b_FD62_3, b_FD62_4, b_FD62_5, b_FD62_6, b_FD62_7;
extern bit b_FD62_8, b_FD62_9, b_FD64_0, b_FD64_1, b_FD64_10, b_FD64_11, b_FD64_12, b_FD64_13, b_FD64_14, b_FD64_15;
extern bit b_FD64_2, b_FD64_3, b_FD64_4, b_FD64_5, b_FD64_6, b_FD64_7, b_FD64_8, b_FD64_9, b_FD66_0, b_FD66_1;
extern bit b_FD66_10, b_FD66_11, b_FD66_12, b_FD66_13, b_FD66_14, b_FD66_15, b_FD66_2, b_FD66_3, b_FD66_4, b_FD66_5;
extern bit b_FD66_6, b_FD66_7, b_FD66_8, b_FD66_9, b_FD68_0, b_FD68_1, b_FD68_10, b_FD68_11, b_FD68_12, b_FD68_13;
extern bit b_FD68_14, b_FD68_15, b_FD68_2, b_FD68_3, b_FD68_4, b_FD68_5, b_FD68_6, b_FD68_7, b_FD68_8, b_FD68_9;
extern bit b_FD6A_0, b_FD6A_1, b_FD6A_10, b_FD6A_11, b_FD6A_12, b_FD6A_13, b_FD6A_14, b_FD6A_15, b_FD6A_2, b_FD6A_3;
extern bit b_FD6A_4, b_FD6A_5, b_FD6A_6, b_FD6A_7, b_FD6A_8, b_FD6A_9, b_FD6C_0, b_FD6C_1, b_FD6C_13, b_FD6C_14;
extern bit b_FD6C_15, b_FD6C_2, b_FD6C_3, b_FD6C_4, b_FD6E_0, b_FD6E_10, b_FD6E_14, b_FD6E_15, b_FD6E_2, b_FD6E_3;
extern bit b_FD6E_4, b_FD6E_5, b_FD6E_6, b_FD6E_7, b_FD6E_8, b_FD6E_9, b_FD70_2, b_FD70_3, b_FD70_6, b_FD70_8, b_FD70_9, b_FD72_14;
extern bit b_FD72_15, b_FD74_0, b_FD74_1, b_FD74_10, b_FD74_11, b_FD74_12, b_FD74_13, b_FD74_14, b_FD74_15, b_FD74_2;
extern bit b_FD74_3, b_FD74_4, b_FD74_5, b_FD74_6, b_FD74_7, b_FD74_8, b_FD74_9, b_FD76_0, b_FD76_1, b_FD76_10;
extern bit b_FD76_11, b_FD76_13, b_FD76_14, b_FD76_15, b_FD76_2, b_FD76_3, b_FD76_4, b_FD76_5, b_FD76_6, b_FD76_7;
extern bit b_FD76_8, b_FD76_9, b_FD78_0, b_FD78_1, b_FD78_10, b_FD78_11, b_FD78_12, b_FD78_14, b_FD78_2, b_FD78_3;
extern bit b_FD78_4, b_FD78_5, b_FD78_6, b_FD78_7, b_FD7A_0, b_FD7A_1, b_FD7A_12, b_FD7A_2, b_FD7A_5, b_FD7A_7;
extern bit b_FD7A_9, b_FD7C_1, b_FD7C_4, b_FD7C_5, b_FD7E_1, b_FD7E_10, b_FD7E_11, b_FD7E_15, b_FD7E_9, b_FD80_1, b_FD80_10;
extern bit b_FD80_11, b_FD80_12, b_FD80_13, b_FD80_14, b_FD80_15, b_FD80_2, b_FD80_4, b_FD80_6, b_FD80_9, b_FD82_10;
extern bit b_FD82_15, b_FD82_2, b_FD82_3, b_FD82_4, b_FD82_6, b_FD82_7, b_FD82_8, b_FD82_9, b_FD84_1, b_FD84_8, b_FD84_2;
extern bit b_FD84_6, b_FD84_7, b_FD8C_0, b_FD8C_1, b_FD8C_10, b_FD8C_11, b_FD8C_12, b_FD8C_13, b_FD8C_14, b_FD8C_15, b_FD8C_2;
extern bit b_FD8C_3, b_FD8C_4, b_FD8C_5, b_FD8C_6, b_FD8C_7, b_FD8C_8, b_FD8C_9, b_FD8E_0, b_FD8E_1, b_FD8E_10;
extern bit b_FD8E_11, b_FD8E_12, b_FD8E_13, b_FD8E_14, b_FD8E_15, b_FD8E_2, b_FD8E_3, b_FD8E_4, b_FD8E_5, b_FD8E_6;
extern bit b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD90_0, b_FD90_1, b_FD90_2, b_FD90_3, b_FD92_1, b_FD92_2, b_FD92_3;
extern bit b_FD92_4, b_FD92_5, b_FD92_6, b_FD92_7, b_FD92_8, b_FD94_0, b_FD94_1, b_FD94_10, b_FD94_11, b_FD94_13;
extern bit b_FD94_14, b_FD94_15, b_FD94_2, b_FD94_3, b_FD94_4, b_FD94_5, b_FD94_6, b_FD94_8, b_FD94_9, b_FD96_10;
extern bit b_FD96_11, b_FD96_13, b_FD96_2, b_FD96_3, b_FD96_7, b_FD96_8, b_FD98_4, b_FD9A_10, b_FD9A_11, b_FD9A_14;
extern bit b_FD9A_15, b_FD9A_4, b_FD9A_5, b_FD9A_6, b_FD9A_9, b_FD9C_0, b_FD9C_1, b_FD9C_10, b_FD9C_11, b_FD9C_12;
extern bit b_FD9C_13, b_FD9C_14, b_FD9C_2, b_FD9C_3, b_FD9C_4, b_FD9C_5, b_FD9C_6, b_FD9C_7, b_FD9C_8, b_FD9C_9;
extern bit b_FD9E_14, b_FD9E_3, b_FD9E_4, b_FDA0_2, b_FDA0_3, b_FDA0_4, b_FDA0_5, b_FDA0_6, b_FDA0_7, b_FDA2_13;
extern bit b_FDA2_14, b_FDA2_15, b_FDA2_2, b_FDA4_13, b_FDA4_14, b_FDA4_15, b_FDA4_2, b_FDA6_0, b_FDA6_1, b_FDA8_10;
extern bit b_FDA8_5, b_FDA8_6, b_FDA8_8, b_FDAA_0, b_FDAA_1, b_FDAA_10, b_FDAA_11, b_FDAA_12, b_FDAA_13, b_FDAA_14;
extern bit b_FDAA_15, b_FDAA_2, b_FDAA_3, b_FDAA_4, b_FDAA_5, b_FDAA_6, b_FDAA_7, b_FDAA_8, b_FDAA_9, b_FDAC_10;
extern bit b_FDAE_0, b_FDAE_1, b_FDAE_2, b_FDAE_4, b_FDAE_5, b_FDAE_8, b_FDAE_9, b_FDB0_0, b_FDB0_3, b_FDB0_4;
extern bit b_FDB0_5, b_FDB0_6, b_FDB0_7, b_FDB0_9, b_FDB2_0, b_FDB2_1, b_FDB2_10, b_FDB2_11, b_FDB2_12, b_FDB2_13;
extern bit b_FDB2_14, b_FDB2_15, b_FDB2_2, b_FDB2_4, b_FDB2_5, b_FDB2_6, b_FDB2_7, b_FDB2_8, b_FDB2_9, b_FDB4_0;
extern bit b_FDB4_1, b_FDB4_10, b_FDB4_11, b_FDB4_13, b_FDB4_14, b_FDB4_2, b_FDB4_3, b_FDB4_4, b_FDB4_5, b_FDB4_6;
extern bit b_FDB4_7, b_FDB4_8, b_FDB4_9, b_FDB6_1, b_FDB6_11, b_FDB6_12, b_FDB6_13, b_FDB6_14, b_FDB6_15, b_FDB6_2;
extern bit b_FDB6_3, b_FDB6_7, b_FDB6_8, b_FDB8_0, b_FDB8_1, b_FDB8_14, b_FDB8_15, b_FDB8_2, b_FDB8_3, b_FDB8_4;
extern bit b_FDB8_5, b_FDB8_6, b_FDB8_7, b_FDB8_8, b_FDB8_9, b_FDBA_0, b_FDBA_1, b_FDBA_10, b_FDBA_12, b_FDBA_13;
extern bit b_FDBA_14, b_FDBA_15, b_FDBA_3, b_FDBA_4, b_FDBA_5, b_FDBA_6, b_FDBA_7, b_FDBA_8, b_FDBC_10, b_FDBC_11;
extern bit b_FDBC_12, b_FDBC_13, b_FDBC_3, b_FDBC_4, b_FDBC_6, b_FDBC_7, b_FDBC_8, b_FDBC_9, b_FDBE_0, b_FDBE_10;
extern bit b_FDBE_11, b_FDBE_12, b_FDBE_13, b_FDBE_14, b_FDBE_15, b_FDBE_2, b_FDBE_3, b_FDBE_4, b_FDBE_5, b_FDBE_6;
extern bit b_FDBE_7, b_FDBE_8, b_FDBE_9, b_FDC0_0, b_FDC0_1, b_FDC0_12, b_FDC0_13, b_FDC0_15, b_FDC0_2, b_FDC0_4;
extern bit b_FDC0_5, b_FDC2_0, b_FDC2_1, b_FDC2_13, b_FDC2_15, b_FDC2_2, b_FDC2_3, b_FDC2_4, b_FDC2_5, b_FDC2_6;
extern bit b_FDC4_10, b_FDC4_11, b_FDC4_12, b_FDC4_13, b_FDC4_14, b_FDC4_2, b_FDC4_3, b_FDC4_8, b_FDC4_9, b_FDC6_0;
extern bit b_FDC6_1, b_FDCA_0, b_FDCA_1, b_FDCA_2, b_FDCA_3, b_FDCA_4, b_FDCA_6, b_FDCA_7, b_FDCC_0, b_FDCC_1;
extern bit b_FDCC_12, b_FDCC_13, b_FDCC_2, b_FDCC_4, b_FDCC_5, b_FDCC_6, b_FDCC_9, b_FDCE_0, b_FDCE_1, b_FDCE_12;
extern bit b_FDCE_13, b_FDCE_2, b_FDCE_4, b_FDCE_5, b_FDCE_6, b_FDCE_9, b_FDD0_0, b_FDD0_1, b_FDD0_2, b_FDD0_3;
extern bit b_FDD2_0, b_FDD2_1, b_FDD2_2, b_FDD2_3, b_FDD6_1, b_FDD6_11, b_FDD6_5, b_FDD8_6, b_FDE8_13, b_FDE8_5, b_FDE8_6;
extern bit b_FDE8_7, b_FDEE_12, b_FDF0_12, b_FDF0_15, b_FDF2_12, b_FDFC_0, b_FDFC_1, b_FDFC_10, b_FDFC_11, b_FDFC_12;
extern bit b_FDFC_13, b_FDFC_14, b_FDFC_15, b_FDFC_2, b_FDFC_3, b_FDFC_4, b_FDFC_5, b_FDFC_6, b_FDFC_7, b_FDFC_8;
extern bit b_FDFC_9, b_FDFE_0, b_FDFE_1, b_FDFE_2, b_FDFE_3, b_FDFE_4, b_FDFE_5, b_FDFE_6, b_FDFE_7, b_FDFE_8;
extern bit b_FDFE_9, b_FF10_11, b_FFC8_7, b_FFCA_7, b_FFD0_5, b_FFD4_3, b_FFD6_3;
extern bit b_FDE0_0, b_FDE0_1, b_FDE0_2, b_FDE0_3, b_FDE0_4, b_FDE0_5;
extern bit b_FDE2_0, b_FDE2_1, b_FDE2_2, b_FDE2_3, b_FDE2_4, b_FDE2_5;
extern bit b_FDE4_0, b_FDE4_1, b_FDE4_2, b_FDE4_3, b_FDE4_4, b_FDE4_5;
extern sint16 sa_flags; /* 430069: 0xFDAA */
extern sint16 cur_dmtl_cor_fil_refu_hpf; /* 430069: 0x41B16 */
extern sint16 v_4072C, v_40AC6, x_E51C;
extern sint32 x_E516;
extern sint8 v_404B5, v_404B6, v_404B7;
extern uint16 i_F632, i_F638, i_F63A, i_F63C, i_F802, i_F804, i_F806, i_F808, i_F80A, i_F8E0;
extern uint16 i_F8E2, i_F8E4, i_F8F8, i_F902, i_F904, i_F910, i_FCA0, i_FCA2, i_FD00, i_FD8C;
extern uint16 diag_tev_flags; /* 430069: 0xFD96 */
extern uint16 state_engine_4; /* 430069: 0xFD9E */
extern uint16 ivvt_in_flags; /* 430069: 0xFDA2 */
extern uint16 ivvt_ex_flags; /* 430069: 0xFDA4 */
extern uint16 lam_state_3; /* 430069: 0xFDA8 */
extern uint16 i_FD8E, i_FD90, i_FD92, i_FDA6;
extern uint16 i_FDAC, i_FDB2[], i_FDD2, i_FDE0, i_FDE2, i_FDE4, i_FDE8, v37_40538, v37_40560, v37_40CE8;
extern uint16 v37_40CEA, v37_40E46, v37_40E48, v_404C4, v_404C6, v_404CC, v_404CE, v_404D2;
extern uint16 v_404F0, v_404F2, v_40500, v_40510, v_40512, v_40518, v_4051A, v_40520, v_40522, v_40524;
extern uint16 v_40526, v_40538, v_4053A, v_40540, v_40542, v_40548, v_4054A, v_4054C, v_4054E, v_4055A;
extern uint16 v_4055C, v_4055E, v_40560, v_40562, v_40564, v_40566, v_40568, v_4056A, v_4056C, v_4056E;
extern uint16 v_40570, v_40572, v_4058C, v_4058E;
extern uint16 diagcps_saved_lam_diff; /* 430069: 0x40574 */
extern uint16 diagcps_saved_lam_limit; /* 430069: 0x40576 */
extern uint16 diagcps_saved_sum; /* 430069: 0x40578 */
extern uint16 diagcps_saved_sum_limit; /* 430069: 0x4057A */
extern uint16 diagcps_saved_maf; /* 430069: 0x4057C */
extern uint16 diagcps_saved_maf_limit; /* 430069: 0x4057E */
extern uint16 v_40590;
extern uint16 v_40592;
extern uint16 v_4059A;
extern uint16 v_4059C;
extern uint16 v_4059E;
extern uint16 v_405A0;
extern uint16 v_405A4;
extern uint16 v_405A6;
extern uint16 teg_down_mes_2; /* 430069: 0x405A8 */
extern uint16 teg_up_mes_1;   /* 430069: 0x405AA */
extern uint16 teg_up_mes_2;   /* 430069: 0x405AC */
extern uint16 temp_mmv_sub_ex_stop_up; /* 430069: 0x405B2 */
extern uint16 temp_mmv_sub_ex_stop_down; /* 430069: 0x405B4 */
extern uint16 temp_mmv_sub_wall_down_1; /* 430069: 0x405BA */
extern uint16 temp_mmv_sub_wall_up_1; /* 430069: 0x405BE */
extern uint16 temp_mmv_wall_stop_down; /* 430069: 0x405C2 */
extern uint16 temp_mmv_wall_stop_up; /* 430069: 0x405C4 */
extern uint16 v_teg_up_mes_1;   /* 430069: 0x405CA */
extern uint16 v_teg_up_mes_2;   /* 430069: 0x405CC */
extern uint16 v_teg_down_mes_2; /* 430069: 0x405CE */
extern uint16 maf_int_puc_temp_sub; /* 430069: 0x40674 */
extern uint16 maf_int_temp_down; /* 430069: 0x40676 */
extern uint16 v_40678;
extern uint16 egy_dew_end_st_down; /* 430069: 0x40684 */
extern uint16 egy_dew_end_st_up;   /* 430069: 0x40686 */
extern uint16 egy_dew_stop_down; /* 430069: 0x40688 */
extern uint16 egy_dew_stop_up; /* 430069: 0x4068A */
extern uint16 t_es_dew; /* 430069: 0x4068C */
extern uint16 v_4068E;
extern uint16 v_40690;
extern uint16 v_40692;
extern uint16 v_40694;
extern uint16 v_40696;
extern uint16 v_40698;
extern uint16 v_4069A, v_4069C, v_406AA, v_406B8, v_406BC, v_406CC;
extern sint16 ac_cru; /* 430069: 0x406BA */
extern uint16 v_406D6, v_406D8, v_406DA, v_406DC, v_406DE, v_406E0, v_406E2, v_406E4, v_406E6;
extern uint16 t_iga_inc_aj_resi; /* 430069: 0x406EA */
extern uint16 v_406E8;
extern uint16 wheel; /* 430069: 0x406F4 */
extern uint16 v_406F6;
extern uint16 v_406F8;
extern uint16 t_es; /* 430069: 0x406FA */
extern uint16 v_406FC;
extern uint16 km_ctr; /* 430069: 0x406FE */
extern uint16 v_40702;
extern uint16 t_rel_can_es; /* 430069: 0x40706 */
extern uint16 v_40708;
extern uint16 v_40712;
extern uint16 v_40716;
extern uint16 lam_mv_dif_cp_abs; /* 430069: 0x4071C */
extern uint16 cppwm_max; /* 430069: 0x4071E */
extern uint16 cppwm;     /* 430069: 0x40720 */
extern uint16 cppwm_cps; /* 430069: 0x40722 */
extern uint16 cppwm_max_cor; /* 430069: 0x40724 */
extern uint16 lam_mv_dif_cp_latched_abs; /* 430069: 0x40726 */
extern uint16 cppwm_clc_ref; /* 430069: 0x40728 */
extern uint16 v_4072A;
extern uint16 lam_tra_max_dif; /* 430069: 0x4072E */
extern uint16 lam_mv_dif_cp_cor; /* 430069: 0x40730 */
extern uint16 lammw_te_vers; /* 430069: 0x40736 */
extern uint16 cppwm_min; /* 430069: 0x40738 */
extern uint16 lam_cp; /* 430069: 0x4073A */
extern uint16 lam_cp_ref; /* 430069: 0x4073C */
extern uint16 t_cp; /* 430069: 0x4073E */
extern uint16 cppwm_clc; /* 430069: 0x40740 */
extern uint16 lam_mv_beg; /* 430069: 0x40742 */
extern uint16 t_diagcps_n_3; /* 430069: 0x40744 */
extern uint16 ti_cyl_lam_2_5; /* 430069: 0x40750 */
extern uint16 ti_cyl_lam_1_3; /* 430069: 0x40752 */
extern uint16 ti_cyl_lam_2_6; /* 430069: 0x40754 */
extern uint16 ti_cyl_lam_1_2; /* 430069: 0x40756 */
extern uint16 ti_cyl_lam_2_4; /* 430069: 0x40758 */
extern uint16 ti_ad_cyl_lam_2_5; /* 430069: 0x4075C */
extern uint16 ti_ad_cyl_lam_1_3; /* 430069: 0x4075E */
extern uint16 ti_ad_cyl_lam_2_6; /* 430069: 0x40760 */
extern uint16 ti_ad_cyl_lam_1_2; /* 430069: 0x40762 */
extern uint16 ti_ad_cyl_lam_2_4; /* 430069: 0x40764 */
extern uint16 ctr_t_es_sync_max; /* 430069: 0x40768 */
extern uint16 ctr_t_diag_cs; /* 430069: 0x4076A */
extern uint16 v_407E8;
extern uint16 dist_min; /* 430069: 0x407EC */
extern uint16 ectpwm_tco_i; /* 430069: 0x407EE */
extern uint16 v_407F0;
extern uint16 v_407F4[];
extern uint16 fac_gr; /* 430069: 0x40826 */
extern uint16 v_4082E;
extern uint16 v_40832;
extern uint16 t_sum_rst_fsd_1; /* 430069: 0x40838 */
extern uint16 t_sum_rst_fsd_2; /* 430069: 0x4083A */
extern uint16 v_40834;
extern uint16 v_40836;
extern uint16 iga_cs_is; /* 430069: 0x4083E */
extern uint16 iga_cs_is_ramp; /* 430069: 0x40840 */
extern uint16 v_40846;
extern uint16 v_40848;
extern uint16 isa_ad_stable_cycles_left; /* 430069: 0x40854 */
extern uint16 isapwm_at; /* 430069: 0x4085A */
extern uint16 v_4085E;
extern uint16 isapwm_vo_add; /* 430069: 0x40860 */
extern uint16 v_40864;
extern uint16 isapwm;          /* 430069: 0x40866 */
extern uint16 isapwm_acin;     /* 430069: 0x40868 */
extern uint16 isapwm_dri;      /* 430069: 0x4086A */
extern uint16 isapwm_dri_acin; /* 430069: 0x4086C */
extern uint16 isa_fast_update_rpm_limit; /* 430069: 0x40870 */
extern uint16 acin_n_sp_is;        /* 430069: 0x40876 */
extern uint16 isapwm_dri_lgrd_dec; /* 430069: 0x4087A */
extern uint16 isapwm_dri_lgrd_inc; /* 430069: 0x4087C */
extern uint16 isapwm_tia_fac;      /* 430069: 0x4087E */
extern uint16 isapwm_ad; /* 430069: 0x40880 */
extern uint16 isapwm_ad_is; /* 430069: 0x40886 */
extern sint16 isapwm_d_is; /* 430069: 0x4088A */
extern uint16 isapwm_mmv_is; /* 430069: 0x4088E */
extern uint16 isapwm_p_is; /* 430069: 0x40890 */
extern uint16 isapwm_start_dec; /* 430069: 0x40892 */
extern uint16 isapwm_iga_ch; /* 430069: 0x4089A */
extern uint16 isapwm_tps; /* 430069: 0x408A0 */
extern uint16 isapwm_dif; /* 430069: 0x408A2 */
extern uint16 isapwm_load_1; /* 430069: 0x408A4 */
extern uint16 isapwm_load_tot; /* 430069: 0x408A6 */
extern uint16 isapwm_load_accin; /* 430069: 0x408AC */
extern uint16 isapwm_load_accin_stat; /* 430069: 0x408AE */
extern uint16 isapwm_load_lgrd; /* 430069: 0x408BC */
extern uint16 isapwm_load_accin_tra; /* 430069: 0x408BE */
extern uint16 isapwm_tra_sap_u16; /* 430069: 0x408BA */
extern uint16 tqi_ctl_dif_mmv; /* 430069: 0x408C0 */
extern uint16 isapwm_add_pste; /* 430069: 0x408CE */
extern uint16 isapwm_mmv_diagcps; /* 430069: 0x408D2 */
extern uint16 idle_rpm_err_prev_1; /* 430069: 0x408D6 */
extern uint16 idle_rpm_err_prev_2; /* 430069: 0x408D8 */
extern uint16 idle_rpm_err_prev_3; /* 430069: 0x408DA */
extern sint16 tqi_min_isa_diag; /* 430069: 0x408C2 */
extern sint16 tqi_max_isa_diag; /* 430069: 0x408C4 */
extern sint16 n_dif_mmv; /* 430069: 0x408DC */
extern uint16 n_sp_is_diag; /* 430069: 0x408E2 */
extern uint16 n_sp_add_sif; /* 430069: 0x408E6 */
extern uint16 ov_isapwm_ini_i_st; /* 430069: 0x408E8 */
extern uint16 dri_acin_n_sp_is;       /* 430069: 0x408EA */
extern uint16 dri_n_sp_add_heat;      /* 430069: 0x408EC */
extern uint16 dri_acin_n_sp_add_heat; /* 430069: 0x408EE */
extern uint16 dri_n_sp_is;            /* 430069: 0x408F0 */
extern uint16 n_sp_add_heat;          /* 430069: 0x408F2 */
extern uint16 acin_n_sp_add_heat;     /* 430069: 0x408F4 */
extern uint16 n_sp_is_base;                /* 430069: 0x408F6 */
extern uint16 vb_mmv; /* 430069: 0x408F8 */
extern uint16 n_sp_add_bas; /* 430069: 0x408FA */
extern uint16 bat_charge_hyst; /* 430069: 0x4090C */
extern uint16 v_40926;
extern uint16 v_40948;
extern uint16 v_4094A;
extern uint16 cam_grd_ex; /* 430069: 0x40C04 */
extern uint16 cam_grd_in; /* 430069: 0x40C06 */
extern uint16 vo; /* 430069: 0x40C08 */
extern uint16 v_40C1A;
extern uint16 knk_pwm; /* 430069: 0x40C1C */
extern uint16 v_40C1E;
extern uint16 maf_int_puc_vls_down; /* 430069: 0x40C20 */
extern uint16 maf_int_vls_down; /* 430069: 0x40C22 */
extern uint16 v_40C28;
extern uint16 maf_int_dly_puc_max; /* 430069: 0x40C2C */
extern uint16 maf_int_puc;         /* 430069: 0x40C2E */
extern uint16 maf_int_dly_hst; /* 430069: 0x40C30 */
extern uint16 maf_int_dly_puc; /* 430069: 0x40C32 */
extern uint16 maf_int_dly_sap_ch; /* 430069: 0x40C34 */
extern uint16 v_40C36;
extern uint16 v_40C38;
extern uint16 v_40C3A;
extern uint16 v_40C3C;
extern uint16 v_40C3E;
extern uint16 t_dly_tco_1_is_1; /* 430069: 0x40C40 */
extern uint16 t_dly_tco_1_is_2; /* 430069: 0x40C42 */
extern uint16 t_dly_tco_2_is_1; /* 430069: 0x40C44 */
extern uint16 t_dly_tco_2_is_2; /* 430069: 0x40C46 */
extern uint16 t_dly_tco_1_1;    /* 430069: 0x40C48 */
extern uint16 t_dly_tco_1_2;    /* 430069: 0x40C4A */
extern uint16 t_dly_tco_2_1;    /* 430069: 0x40C4C */
extern uint16 t_dly_tco_2_2;    /* 430069: 0x40C4E */
extern uint16 lam_mv_dif_cp;    /* 430069: 0x40C5E */
extern uint16 lam_mv_dif_cp_ld; /* 430069: 0x40C60 */
extern uint16 ti_ad_add_mmv_es_1; /* 430069: 0x40C7E */
extern uint16 v_40C66;
extern uint16 sum_afl_vls_sa_diag_1; /* 430069: 0x40CA8 */
extern uint16 v_40CBA, v_40CBC;
extern uint16 cat_diag_1; /* 430069: 0x40D60 */
extern uint16 vls_cycnr_afr_ratio_mv_1; /* 430069: 0x40D92 */
extern uint16 vls_cycnr_afl_ratio_mv_1; /* 430069: 0x40D94 */
extern uint16 v_40DC0, v_40DC2, v_40DC4, v_40DC6;
extern uint16 ti_ad_add_mmv_es_2; /* 430069: 0x40DEC */
extern uint16 sum_afl_vls_sa_diag_2; /* 430069: 0x40E16 */
extern uint16 v_40E28, v_40E2A;
extern uint16 cat_diag_2; /* 430069: 0x40ECE */
extern uint16 vls_cycnr_afr_ratio_mv_2; /* 430069: 0x40F00 */
extern uint16 vls_cycnr_afl_ratio_mv_2; /* 430069: 0x40F02 */
extern uint16 ti_bank_2; /* 430069: 0x40F18 */
extern uint16 v_40F2E, v_40F30, v_40F32, v_40F34;
extern uint16 v_40F6E, v_40F70, v_40F72, v_40F74, v_40F76, v_40F78;
extern uint16 fsd_pu_reac_timer; /* 430069: 0x40F4E */
extern uint16 t_dly_reac_fsd_maf; /* 430069: 0x40F54 */
extern uint16 t_maf_min_fsd; /* 430069: 0x40F56 */
extern uint16 v_40F7A, v_40F7C, v_40F86, v_40F88, v_40F8A, v_40F8C, v_40F8E, v_40F90, v_40F92, v_40F94;
extern uint16 v_40FAE, v_40FB0, v_40FB2, v_40FB4, v_40FB6, v_40FB8, v_40FBA, v_40FBC, v_40FC6, v_40FC8;
extern uint16 v_40FCA;
extern uint16 v_40FCC;
extern uint16 v_40FCE;
extern uint16 r_mv_ls_diag_down_2; /* 430069: 0x40FD0 */
extern uint16 v_40FD2;
extern uint16 r_mv_ls_diag_down_1; /* 430069: 0x40FD4 */
extern uint16 map_calc; /* 430069: 0x40FD6 */
extern uint16 map_prev_1; /* 430069: 0x40FDC */
extern uint16 map_prev_2; /* 430069: 0x40FDE */
extern uint16 map_prev_3; /* 430069: 0x40FE0 */
extern uint16 map_prev_4; /* 430069: 0x40FE2 */
extern uint16 maf_int_down_puc; /* 430069: 0x40FEA */
extern uint16 maf_int_down_puc_post; /* 430069: 0x40FEC */
extern uint16 pvs_isa; /* 430069: 0x40FF8 */
extern uint16 pvs_cor_rpl; /* 430069: 0x41008 */
extern uint16 v_40FEE, v_40FFC, v_4100A, v_4100C;
extern uint16 v_4100E, v_41010, v_41012, v_41014, v_41016, v_41030, v_41032, v_41034, v_41036, v_41038;
extern uint16 v_4103A, v_4103C, v_4103E, v_41040, v_41042, v_41044, v_41046, v_410E2, v_410E4, v_410E8;
extern uint16 v_410EA, v_410EC, v_410EE, v_410F0, v_410F2, v_41100, v_41102, v_41104, v_41106, v_41108;
extern uint16 wheel_grd_mmv; /* 430069: 0x4113A */
extern uint16 t_seg_mes_0_rr; /* 430069: 0x4113C */
extern uint16 t_seg_mes_1_rr; /* 430069: 0x4113E */
extern uint16 v_4110E, v_41110, v_41118, v_4111A, v_4111E, v_4112E, v_41138;
extern uint16 sum_rr; /* 430069: 0x41140 */
extern uint16 wheel_grd_mmv_thd_rr; /* 430069: 0x41142 */
extern uint16 v_41144;
extern uint16 v_41146;
extern uint16 v_41148;
extern uint16 v_4114A;
extern uint16 v_4114C;
extern uint16 lam_diag_sav_max; /* 430069: 0x4114E */
extern uint16 t_diag_sa; /* 430069: 0x41150 */
extern uint16 t_dly_sa_diag; /* 430069: 0x41152 */
extern uint16 t_wait_diag_sa; /* 430069: 0x41154 */
extern uint16 t_sa_dur; /* 430069: 0x41156 */
extern uint16 isapwm_n_sp_add_spi; /* 430069: 0x41158 */
extern uint16 v_tco_b; /* 430069: 0x4115C; name inferred */
extern uint16 v_tco;   /* 430069: 0x4115E */
extern uint16 v_41162;
extern uint16 tia_plaus_speed_time; /* 430069: 0x41164 */
extern uint16 tia_plaus_idle_time; /* 430069: 0x41166 */
extern uint16 tia_plaus_load_time; /* 430069: 0x41168 */
extern uint16 ti_slow_wf_thd_min; /* 430069: 0x4116A */
extern uint16 ti_fast_wf_thd_min; /* 430069: 0x4116C */
extern uint16 ov_ti_cop_1; /* 430069: 0x4116E */
extern uint16 ov_ti_cop_2; /* 430069: 0x41170 */
extern uint16 ov_ti_amp_cor; /* 430069: 0x41172 */
extern uint16 ti_add_wf; /* 430069: 0x41174 */
extern uint16 ti_cop_step_2_add_1; /* 430069: 0x41176 */
extern uint16 ti_cop_step_2_add_2; /* 430069: 0x41178 */
extern uint16 ti_cop_1; /* 430069: 0x4117A */
extern uint16 ti_cop_2; /* 430069: 0x4117C */
extern uint16 v_4117E;
extern uint16 ti_dif; /* 430069: 0x41186 */
extern uint16 ti_dif_pvs_wf; /* 430069: 0x41188 */
extern uint16 ti_pvs_wf; /* 430069: 0x4118A */
extern uint16 ti_slow_wf; /* 430069: 0x4118C */
extern uint16 ti_fast_wf; /* 430069: 0x4118E */
extern uint16 ti_lgrd_ast; /* 430069: 0x41194 */
extern uint16 ov_ti_fac_ch; /* 430069: 0x41196 */
extern uint16 ov_ti_fac_sawup; /* 430069: 0x41198 */
extern uint16 ti_ast; /* 430069: 0x4119A */
extern uint16 cycnr_st; /* 430069: 0x4119C */
extern uint16 cycnr_st_ast; /* 430069: 0x4119E */
extern uint16 ti_fl; /* 430069: 0x411A0 */
extern uint16 km_ctr_supp_st; /* 430069: 0x411CA */
extern uint16 v_411BE, v_411C2, v_411CC;
extern uint16 maf_vim_hyst; /* 430069: 0x411BA */
extern uint16 n_vim_hyst; /* 430069: 0x411BC */
extern volatile uint16 v_411C0;
extern uint16 v_411CE, v_411D0, v_411D2, v_4126A, v_41282, v_412B2, v_41372, v_4137E, v_413DE, v_413EA;
extern uint16 cur_dmtl; /* 430069: 0x41AFC */
extern uint16 v_41942, v_4195A, v_41966, v_41972, v_41AEC, v_41AF2;
extern uint16 t_dly_ena_dr_dmtl; /* 430069: 0x41B0C */
extern uint16 ctr_t_dmtl; /* 430069: 0x41B18 */
extern uint16 v_41B04, v_41B06, v_41B08, v_41B0E, v_41B10, v_41B12, v_41B14;
extern uint16 cur_dmtl_comp_rough_leak; /* 430069: 0x41B1A */
extern uint16 cur_dmtl_cor; /* 430069: 0x41B1C */
extern uint16 cur_dmtl_cor_fil_max; /* 430069: 0x41B1E */
extern uint16 cur_dmtl_cor_fil_mes_max; /* 430069: 0x41B20 */
extern uint16 cur_dmtl_cor_fil_min; /* 430069: 0x41B22 */
extern uint16 cur_dmtl_dif; /* 430069: 0x41B24 */
extern uint16 cur_dmtl_ref_dif_max; /* 430069: 0x41B28 */
extern uint16 cur_dmtl_rough_leak_end; /* 430069: 0x41B2A */
extern uint16 cur_dmtl_small_leak_end; /* 430069: 0x41B2C */
extern uint16 v_41B26;
extern uint16 cur_dmtl_thd_rough_leak; /* 430069: 0x41B30 */
extern uint16 fco_av_dmtl; /* 430069: 0x41B32 */
extern uint16 t_act_cur_dmtl_stat; /* 430069: 0x41B38 */
extern uint16 t_act_ref_leak_mes; /* 430069: 0x41B3A */
extern uint16 t_dly_det_refu; /* 430069: 0x41B40 */
extern uint16 v_41B2E, v_41B34, v_41B36, v_41B3C, v_41B3E;
extern uint16 t_dly_stop_refu; /* 430069: 0x41B42 */
extern uint16 t_es_dmtl; /* 430069: 0x41B44 */
extern uint16 t_vb_dly_dmtl; /* 430069: 0x41B48 */
extern uint16 v_dmtl; /* 430069: 0x41B4C */
extern uint16 vb_dmtl_ref; /* 430069: 0x41B4E */
extern uint16 cur_dmtl_cor_fil_refu; /* 430069: 0x41B56 */
extern uint16 cur_dmtl_cor_fil_refu_fil; /* 430069: 0x41B5A */
extern uint16 v_41B46, v_41B4A, v_41B5E;
extern uint16 cur_dmtl_comp_small_leak_len; /* 430069: 0x41B66 */
extern uint16 cur_dmtl_rough_leak_len_end; /* 430069: 0x41B68 */
extern uint16 cur_dmtl_thd_rough_leak_len; /* 430069: 0x41B6A */
extern uint16 v_41B60, v_41B64, v_41B6C, v_41B6E, v_41B70, v_41B72, v_41B78;
extern uint16 v_41FE0, v_41FE2, v_41FE4, v_41FE6, v_41FE8, v_41FEA, v_41FEC, v_41FF0, v_41FF2, v_41FF4;
extern uint16 v_41FF6, v_41FFA, v_41FFC, v_4287A, v_4287C, v_4287E, v_428AC, v_428BC, v_428BE, v_428F0;
extern uint16 tqi_tps_av_cor; /* 430069: 0xE044 */
extern uint16 tqi_lim_max; /* 430069: 0xE046 */
extern uint16 tqi_tps_av_ref; /* 430069: 0xE06E */
extern uint16 tqi_tps_av_ref_mmv; /* 430069: 0xE070 */
extern uint16 tqi_tps_av_mmv_cor; /* 430069: 0xE074 */
extern uint16 tqi_ctl_dif_i; /* 430069: 0xE082 */
extern uint16 tqi_ctl_dif; /* 430069: 0xE084 */
extern uint16 x37_E51A, x_E072, x_E08E;
extern uint16 tqi_lim_dif_i; /* 430069: 0xE09A */
extern uint16 tqfr_st; /* 430069: 0xE0A6 */
extern uint16 tq_loss_acc; /* 430069: 0xE0AA */
extern uint16 fac_tqr_scc_asr; /* 430069: 0xE0B4 */
extern uint16 fac_tqr_scc_asr_mmv; /* 430069: 0xE0B6 */
extern uint16 fac_tqr_scc_asr_mmv_tot; /* 430069: 0xE0B8 */
extern uint16 tqi_amt; /* 430069: 0xE0BA */
extern uint16 x_E090, x_E0E6, x_E0E8;
extern uint16 state_sa_diag_err; /* 430069: 0xE10E */
extern uint16 saf_diag_min; /* 430069: 0xE112 */
extern uint16 saf_diag_max; /* 430069: 0xE114 */
extern uint16 x_E104, x_E116;
extern uint16 t_seg_sum_current; /* 430069: 0xE0F6 */
extern uint16 t_seg_sum_previous; /* 430069: 0xE0F8 */
extern uint16 saf_kgh_diag; /* 430069: 0xE11C */
extern uint16 ctr_safm_diag; /* 430069: 0xE11E */
extern uint16 saf_kgh_dif_sav_diag; /* 430069: 0xE126 */
extern uint16 saf_kgh_max_diag; /* 430069: 0xE128 */
extern uint16 saf_kgh_min_diag; /* 430069: 0xE12A */
extern uint16 sum_saf_diag_max; /* 430069: 0xE12C */
extern uint16 sum_saf_diag_min; /* 430069: 0xE12E */
extern uint16 x_E118, x_E134, x_E136;
extern uint16 saf_mes; /* 430069: 0xE138 */
extern uint16 fac_sa; /* 430069: 0xE13C */
extern uint16 lamb_ch; /* 430069: 0xE13E */
extern uint16 ram_temp_mmv_sub_cat; /* 430069: 0xE14A */
extern uint16 tps_lih_1; /* 430069: 0xE152 */
extern uint16 tps_lih_2; /* 430069: 0xE154 */
extern uint16 tps_av_ctl; /* 430069: 0xE160 */
extern uint16 tps_maf_dif_int_1; /* 430069: 0xE188 */
extern uint16 tps_maf_dif_int_2; /* 430069: 0xE18A */
extern uint16 tps_maf_dif_mmv_1; /* 430069: 0xE18C */
extern uint16 x_E16A, x_E16E;
extern uint16 tps_maf_dif_mmv_2; /* 430069: 0xE18E */
extern uint16 ang_pste; /* 430069: 0xE1AC */
extern uint16 t_state_amt_1_diag; /* 430069: 0xE1AE */
extern uint16 t_state_amt_2_diag; /* 430069: 0xE1B0 */
extern uint16 t_state_amt_3_diag; /* 430069: 0xE1B2 */
extern uint16 t_tqi_amt_diag; /* 430069: 0xE1B6 */
extern uint16 vls_cyc_ratio_mv_2; /* 430069: 0xE1D6 */
extern uint16 x_E1B8, x_E1BA, x_E1BE;
extern uint16 x_E1D8[2];
extern uint16 x_E1DC[2];
extern uint16 x_E1E2;
extern uint16 fac_thd_er; /* 430069: 0xE1EE */
extern uint16 x_E1F2;
extern uint16 thd_er_ad; /* 430069: 0xE1F4 */
extern uint16 x_E1F6;
extern uint16 x_E1F8;
extern uint16 x_E1FA;
extern uint16 x_E1FC;
extern uint16 id_mis_1; /* 430069: 0xE202 */
extern uint16 id_mis_5; /* 430069: 0xE204 */
extern uint16 id_mis_3; /* 430069: 0xE206 */
extern uint16 id_mis_6; /* 430069: 0xE208 */
extern uint16 id_mis_2; /* 430069: 0xE20A */
extern uint16 id_mis_4; /* 430069: 0xE20C */
extern uint16 mis_sum_carb_5; /* 430069: 0xE210 */
extern uint16 mis_sum_carb_3; /* 430069: 0xE212 */
extern uint16 x_E1FE, x_E200;
extern uint16 mis_sum_carb_6; /* 430069: 0xE214 */
extern uint16 mis_sum_carb_2; /* 430069: 0xE216 */
extern uint16 mis_sum_carb_4; /* 430069: 0xE218 */
extern uint16 seg_ad_1; /* 430069: 0xE236 */
extern uint16 seg_ad_5; /* 430069: 0xE238 */
extern uint16 seg_ad_3; /* 430069: 0xE23A */
extern uint16 seg_ad_6; /* 430069: 0xE23C */
extern uint16 seg_ad_2; /* 430069: 0xE23E */
extern uint16 seg_ad_4; /* 430069: 0xE240 */
extern uint16 x_E21A[];
extern uint16 mis_nr_tdc_a; /* 430069: 0xE26A */
extern uint16 mis_nr_tdc_b; /* 430069: 0xE26C */
extern uint16 mis_sum_b; /* 430069: 0xE26E */
extern uint16 mis_a_1; /* 430069: 0xE284 */
extern uint16 mis_a_5; /* 430069: 0xE286 */
extern uint16 mis_a_3; /* 430069: 0xE288 */
extern uint16 mis_a_6; /* 430069: 0xE28A */
extern uint16 mis_a_2; /* 430069: 0xE28C */
extern uint16 mis_a_4; /* 430069: 0xE28E */
extern uint16 x_E25A;
extern uint16 mis_b_1; /* 430069: 0xE290 */
extern uint16 mis_b_5; /* 430069: 0xE292 */
extern uint16 mis_b_3; /* 430069: 0xE294 */
extern uint16 mis_b_6; /* 430069: 0xE296 */
extern uint16 mis_b_2; /* 430069: 0xE298 */
extern uint16 mis_b_4; /* 430069: 0xE29A */
extern uint16 n_min_er; /* 430069: 0xE29C */
extern uint16 t_ast; /* 430069: 0xE29E */
extern uint16 t_ast_rest; /* 430069: 0xE2A0 */
extern uint16 cycnr_puc; /* 430069: 0xE2A2 */
extern uint16 x_E2A4, x_E2B4;
extern uint16 iga_puc_blend_step; /* 430069: 0xE2AC */
extern uint16 iga_lgrd_max_puc; /* 430069: 0xE2AE */
extern uint16 iga_max_puc_target; /* 430069: 0xE2B0 */
extern uint16 nl_3; /* 430069: 0xE2FC */
extern uint16 x_E2C6, x_E2CE, x_E2E4, x_E2E6, x_E2E8, x_E2EA;
extern uint16 nl_6; /* 430069: 0xE2FE */
extern uint16 nl_4; /* 430069: 0xE302 */
extern uint16 nl_fac_mmv; /* 430069: 0xE306 */
extern uint16 cycnr_fac_ron_low; /* 430069: 0xE314 */
extern uint16 nr_ip_maf; /* 430069: 0xE31C */
extern uint16 maf_mes; /* 430069: 0xE31E */
extern uint16 maf_kgh; /* 430069: 0xE324 */
extern uint16 maf_kgh_diag; /* 430069: 0xE326 */
extern uint16 maf; /* 430069: 0xE33A */
extern uint16 x_E35A;
extern uint16 t_puc_int_ect_diag; /* 430069: 0xE360 */
extern uint16 ti_fast_wf_state_lo; /* 430069: 0xE364 */
extern uint16 ti_fast_wf_state_hi; /* 430069: 0xE366 */
extern uint16 ti_slow_wf_state_lo; /* 430069: 0xE368 */
extern uint16 ti_slow_wf_state_hi; /* 430069: 0xE36A */
extern uint16 ti_pvs_wf_state_lo; /* 430069: 0xE36C */
extern uint16 ti_pvs_wf_state_hi; /* 430069: 0xE36E */
extern uint16 x_E380, x_E382, x_E38A, x_E38E, x_E394;
extern uint16 ti_pvs_wf_prev; /* 430069: 0xE370 */
extern uint16 ti_pvs_wf_filter_gain; /* 430069: 0xE372 */
extern uint16 t_seg_cor_1_6; /* 430069: 0xE396 */
extern uint16 nl_1___6; /* 430069: 0xE398 */
extern uint16 x_E39A, x_E39C, x_E3A6, x_E3A8, x_E3AA, x_E3AC, x_E3AE, x_E3D4;
extern uint16 isa_rise_delay; /* 430069: 0xE3A0 */
extern uint16 aj_trigger_window_timer; /* 430069: 0xE3B2 */
extern uint16 aj_intervention_timer; /* 430069: 0xE3B4 */
extern uint16 aj_ignition_delay_timer; /* 430069: 0xE3B8 */
extern uint16 x_E3BA;
extern uint16 t_dly_iga_tra; /* 430069: 0xE3BE */
extern uint16 ctr_dly_safm_diag_intr; /* 430069: 0xE3C0 */
extern uint16 x_E3C4;
extern uint16 t_ch_ti; /* 430069: 0xE3C6; name inferred */
extern uint16 cp_phase_timer; /* 430069: 0xE3C8 */
extern uint16 x_E3CC;
extern uint16 t_iga_ch; /* 430069: 0xE3CE; name inferred */
extern uint16 x_E3D0;
extern uint16 x_E3D2;
extern uint16 t_ch_2; /* 430069: 0xE3D6; name inferred */
extern uint16 x_E3D8;
extern uint16 x_E3DA;
extern uint16 t_slow_pu_iga; /* 430069: 0xE3DC */
extern uint16 t_slow_pu_isa; /* 430069: 0xE3DE */
extern uint16 t_puc_dly_min; /* 430069: 0xE3E0 */
extern uint16 t_sav_on; /* 430069: 0xE3E6 */
extern uint16 x_E3EA;
extern uint16 x_E3EE;
extern uint16 t_max_diag_sap; /* 430069: 0xE3F0 */
extern uint16 t_max_diag_sav; /* 430069: 0xE3F2 */
extern uint16 x_E3F4;
extern uint16 isa_ad_cycle_timer; /* 430069: 0xE3F6 */
extern uint16 aj_pedal_window_timer; /* 430069: 0xE3F8 */
extern uint16 x_E3FC;
extern uint16 x_E3FE;
extern uint16 x_E402, x_E40A, x_E40E, x_E410, x_E412, x_E414, x_E416, x_E404;
extern uint16 diagcps_timer; /* 430069: 0xE408 */
extern uint16 t_max_lam_ld; /* 430069: 0xE418 */
extern uint16 t_mis_min_puc; /* 430069: 0xE400 */
extern uint16 x_E41A, x_E41C, x_E41E, x_E420, x_E422, x_E424, x_E428, x_E42A, x_E42C, x_E432;
extern uint16 tipr_cst; /* 430069: 0xE46E */
extern uint16 ti_add_dly; /* 430069: 0xE47C */
extern uint16 inh_swi_iv; /* 430069: 0xE47E */
extern uint16 x_E434, x_E470, x_E472, x_E474, x_E476, x_E478, x_E47A;
extern uint16 ti_add_reac_scc_1; /* 430069: 0xE48A */
extern uint16 ti_add_reac_scc_5; /* 430069: 0xE48C */
extern uint16 ti_add_reac_scc_3; /* 430069: 0xE48E */
extern uint16 ti_add_reac_scc_6; /* 430069: 0xE490 */
extern uint16 ti_add_reac_scc_2; /* 430069: 0xE492 */
extern uint16 ti_add_reac_scc_4; /* 430069: 0xE494 */
extern uint16 x_E4A2, x_E4A4, x_E4A6, x_E4A8;
extern uint16 ram_td; /* 430069: 0xE4B8 */
extern uint16 td_mpl; /* 430069: 0xE4BC */
extern uint16 x_E4B6, x_E4BA, x_E51A, x_E520, x_E526;
extern uint16 adc_v_ls_up_1; /* 430069: 0xE522 */
extern uint16 adc_v_ls_up_2; /* 430069: 0xE524 */
extern uint16 x_E52A;
extern uint16 adc_v_ls_down_2; /* 430069: 0xE52C */
extern uint16 adc_v_ls_down_1; /* 430069: 0xE52E */
extern uint16 x_E532;
extern uint16 x_E534;
extern uint16 x_E536;
extern uint16 x_E538;
extern uint16 x_E53A;
extern uint16 adc_v_tia;      /* 430069: 0xE540 */
extern uint16 adc_v_toil;     /* 430069: 0xE542 */
extern uint16 adc_v_tco;      /* 430069: 0xE544 */
extern uint16 adc_v_teg_up_1; /* 430069: 0xE546 */
extern uint16 adc_v_teg_up_2; /* 430069: 0xE548 */
extern uint16 x_E54A;
extern uint16 adc_v_teg_down_2; /* 430069: 0xE54C */
extern uint16 x_E554;
extern uint16 x_E558, x_E528;
extern uint16 adc_v_dtml; /* 430069: 0xE556 */
extern uint16 adc_v_fuc;  /* 430069: 0xE558 */
extern uint16 maf_count_a; /* 430069: 0xE56A */
extern uint16 maf_count_b; /* 430069: 0xE56C */
extern uint16 x_E574, x_E576, x_E578, x_E59C, x_E5AE, x_E5E6, x_E5EC[], x_E628, x_E62A, x_E62C;
extern uint16 x_E62E, x_E630, x_E632, x_E638, x_E63A, x_E63C, x_E63E, x_E644, x_E646, x_E648;
extern uint16 x_E654[15], x_E67A, x_E688, x_E7FC, x_E7FE, x_EF10[56];
extern uint32 i_F63E, i_F642, i_F646, v_4084E, v_40DAC, v_40F1A, v_41AEE;
extern uint32 bat_charge_accum; /* 430069: 0x408FC */
extern uint32 x_E2DC, x_E2E0, x_E2EC, x_E42E, x_E44E, x_E452, x_E456, x_E512;
extern uint32 x_E672, x_E676, x_E680, x_E684;
extern uint32 maf_sum_a; /* 430069: 0xE562 */
extern uint32 maf_sum_b; /* 430069: 0xE566 */
extern uint8 i_F600[], i_F602, i_F693, i_F696, i_F697, i_F6B0, i_F6B1, i_F6CD[];
extern uint8 i_F6D3, i_F6D4, i_F6D5, i_F6D6, i_F6D7, i_F6D8, i_F6D9, i_F6DA, i_F6DB, i_F6DC;
extern uint8 i_F6DD, i_F6DE, i_F6DF, i_F6E0, i_F6E1, i_F6E2, i_F6E3, i_F6E4, i_F6E5, i_F6E6;
extern uint8 i_F6E7, i_F6E8, i_F6E9, i_F6EA, i_F6EB, i_F6EC, i_F6ED, i_F6EE, i_F6EF, i_F6F0;
extern uint8 i_F6F1, i_F6F2, i_F6F3, i_F6F4, i_F6F5, i_F6F6, i_F6F7, i_F6F8, i_F6F9, i_F6FA;
extern uint8 i_F6FB, i_F6FC, i_F6FD, i_F6FE, i_F6FF, i_F701, i_F702, i_F703, i_F704, i_F705;
extern uint8 i_F706, i_F707, i_F708, i_F709, i_F70A, i_F70B, i_F70C, i_F70D, i_F70E, i_F70F;
extern uint8 i_F710, i_F711, i_F712, i_F713, i_F714, i_F715, i_F716, i_F717, i_F718, i_F719;
extern uint8 i_F71A, i_F71B, i_F71C, i_F71D, i_F71E, i_F71F, i_F720, i_F721, i_F722, i_F723;
extern uint8 i_F724, i_F725, i_F726, i_F727, i_F74E;
extern uint8 i_FB40, i_FB41;
extern uint8 tps_ad_step; /* 430069: 0xFB50 */
extern uint8 i_FB43, i_FB44, i_FB45, i_FB4E, i_FB4F;
extern uint8 state_clu_amt; /* 430069: 0xFB57 */
extern uint8 state_amt; /* 430069: 0xFB58 */
extern uint8 n_max_amt; /* 430069: 0xFB60 */
extern uint8 state_amt_old; /* 430069: 0xFB63 */
extern uint8 i_FB56, i_FB5B, i_FB5F, i_FB64, i_FB65;
extern uint8 i_FB66;
extern uint8 i_FB69;
extern uint8 i_FB6B;
extern uint8 knk_ret; /* 430069: 0xFB6E */
extern uint8 knks_1_6; /* 430069: 0xFB6F */
extern uint8 i_FB72[8];
extern uint8 i_FB7A[8];
extern uint8 i_FB9B, i_FB9C, i_FB9D, i_FC1C;
extern uint8 soi; /* 430069: 0xFB96 */
extern uint8 i_FB97;
extern uint8 i_FB98;
extern uint8 eoi_tipr; /* 430069: 0xFB99 */
extern uint8 i_FBA4;
extern uint8 i_FBC2;
extern uint8 i_FBC3;
extern uint8 i_FBC6;
extern uint8 i_FBC7;
extern uint8 i_FBCA;
extern uint8 i_FBCB;
extern uint8 i_FBCE;
extern uint8 i_FBCF;
extern uint8 i_FBD2;
extern uint8 vb; /* 430069: 0xFBD5 */
extern uint8 i_FBD7;
extern uint8 i_FBD8;
extern uint8 i_FBD9;
extern uint8 i_FBDA;
extern uint8 crk_vld_teeth; /* 430069: 0xFBE6 */
extern uint8 i_FBDB, i_FBDD, i_FBDE, i_FBE1, i_FBEF, i_FBF0, i_FBF7, i_FBF8, i_FBF9;
extern uint8 i_FBFA, i_FBFB, i_FBFC, i_FBFD, i_FBFE, i_FBFF, i_FC00, i_FC01, i_FC02, i_FC03;
extern uint8 i_FC04, i_FC05, i_FC06, i_FC07, i_FC08, i_FC09, i_FC0A, i_FC0B, i_FC0C, i_FC10;
extern uint8 i_FC11, i_FC13, i_FC14, i_FC15, i_FC16, i_FC17, i_FC18, i_FC1D, i_FC1E, i_FC1F;
extern uint8 knks_1; /* 430069: 0xFC39 */
extern uint8 knks_5; /* 430069: 0xFC3A */
extern uint8 knks_3; /* 430069: 0xFC3B */
extern uint8 knks_6; /* 430069: 0xFC3C */
extern uint8 knks_2; /* 430069: 0xFC3D */
extern uint8 i_FC22, i_FC23, i_FC24, i_FC25, i_FC26;
extern uint8 knks_4; /* 430069: 0xFC3E */
extern uint8 i_FC3F[6], i_FC45[6], i_FC4C, i_FCA4[], i_FCB4;
extern uint8 abc_conv_mon; /* 430069: 0x40000 */
extern uint8 abc_tqi_n_max_mon; /* 430069: 0x40002 */
extern uint8 i_FCC4, i_FCC5, i_FCC6, v37_40425, v37_40426, v37_4045B, v_40001, v_40003;
extern uint8 abc_tqi_av_mon; /* 430069: 0x40017 */
extern uint8 state_lrn_amp_pred; /* 430069: 0x4001B */
extern uint8 v_4000D, v_4000E, v_40018, v_4001C, v_4001D, v_4001E, v_4001F;
extern uint8 tqi_msr_mon; /* 430069: 0x4002A */
extern uint8 tqi_amt_mon; /* 430069: 0x4002C */
extern uint8 v_40024, v_40027, v_40028, v_40029, v_4002D, v_4002E, v_4002F;
extern uint8 state_err_amt_mon; /* 430069: 0x40030 */
extern uint8 abc_amt_mon; /* 430069: 0x4003E */
extern uint8 v_40031, v_40032, v_40033, v_40034, v_40035, v_4003C, v_4003D;
extern uint8 t_amt_inh_mon; /* 430069: 0x40040 */
extern uint8 v_4003F, v_40041, v_40042, v_40043, v_40044, v_40045, v_40046, v_40047, v_40048;
extern uint8 v_40049;
extern uint8 v_4004A;
extern uint8 v_4004B;
extern uint8 v_40052;
extern uint8 v_40053;
extern uint8 v_40054;
extern uint8 v_40055;
extern uint8 v_40056;
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 n_32_idle; /* 430069: 0x40080 */
extern sint8 eng_rpm_accel_prev; /* 430069: 0x40083 */
extern uint8 v_40081, v_40085, v_40086, v_4008E;
extern uint8 v_4008F;
extern uint8 v_40091;
extern uint8 ctr_sav_thd; /* 430069: 0x40092 */
extern uint8 v_40093;
extern uint8 v_40094;
extern uint8 v_40095;
extern uint8 temp_fac_wall_down; /* 430069: 0x400A9 */
extern uint8 temp_fac_wall_up;   /* 430069: 0x400AA */
extern uint8 temp_fac_ex_down;   /* 430069: 0x400AB */
extern uint8 temp_fac_ex_up;     /* 430069: 0x400AC */
extern uint8 v_400AD, v_400B5, v_400B8, v_400B9, v_400BA, v_400BB, v_400BC, v_400BD, v_400C1;
extern uint8 v_400C5, v_400C8, v_400CA, v_400CB, v_400CC, v_400CD, v_400CE, v_400CF, v_400D0, v_400D1, v_400D2;
extern uint8 aj_trig; /* 430069: 0x400DD */
extern uint8 v_400D3, v_400D4, v_400D5, v_400D6, v_400D7, v_400E1;
extern uint8 t_dly_iga_aj; /* 430069: 0x400D8 */
extern sint8 iga_aj_cor; /* 430069: 0x400DC */
extern sint8 v_400DE, v_400DF;   /* cam setpoint offsets, used signed */
extern uint8 v_400E2, v_400E3, v_400E4, v_400E5, v_400E6, v_400E7, v_400E8, v_400E9, v_400EA, v_400EB;
extern uint8 v_400ED, v_400EE, v_400EF, v_400F0, v_400F1, v_400F2, v_400F3, v_400F4, v_400F5;
extern uint8 tco_can; /* 430069: 0x400FF */
extern uint8 tqi_etcu_can; /* 430069: 0x40117 */
extern uint8 tq_conv_can; /* 430069: 0x4011C */
extern uint8 state_ldc_lam; /* 430069: 0x4011E */
extern uint8 v_400F9, v_400FD, v_40111;
extern uint8 v_4011F;
extern uint8 v_40120;
extern uint8 ecfpwm_igk_off; /* 430069: 0x40121 */
extern uint8 v_40123;
extern uint8 sum_t_cp_2; /* 430069: 0x4012A */
extern uint8 fac_ramp_cp; /* 430069: 0x4012B */
extern uint8 sum_ld; /* 430069: 0x4012C */
extern uint8 v_4012D;
extern uint8 state_t_sdl_cp; /* 430069: 0x40136 */
extern uint8 v_40130, v_40132, v_40133, v_40134, v_40135;
extern uint8 fac_inc_cor_cp; /* 430069: 0x40131 */
extern uint8 sum_cppwm_diagcps; /* 430069: 0x40139 */
extern uint8 sum_diag_diagcps; /* 430069: 0x4013B */
extern uint8 ctr_pvs_bls; /* 430069: 0x40154 */
extern uint8 v_4013A, v_4013C, v_40150, v_40151, v_40152, v_40153, v_40155;
extern uint8 ctr_t_sync_lock; /* 430069: 0x40159 */
extern uint8 t_bts_plaus; /* 430069: 0x40161 */
extern uint8 ctr_abc_cs; /* 430069: 0x40163 */
extern uint8 v_40156, v_40157, v_40158, v_4015F, v_40160, v_40164;
extern uint8 v_40165, v_40170, v_40172, v_40173, v_40174, v_40175, v_40179;
extern uint8 v_4016F, v_40142, v_40143;
extern uint8 cycnr_dly_er; /* 430069: 0x40187 */
extern uint8 v_4017A, v_4017F, v_40188, v_40189, v_40192;
extern uint8 lv_er_n_min_const; /* 430069: 0x40193 */
extern uint8 mis_a_obd_ctr; /* 430069: 0x40197 */
extern uint8 mis_b4_obd_ctr; /* 430069: 0x40198 */
extern uint8 mis_nr_off_iv; /* 430069: 0x40199 */
extern uint8 v_401A1;
extern uint8 v_401A2;
extern uint8 v_401A3;
extern uint8 tia_st; /* 430069: 0x401A4 */
extern uint8 n_max_tol_st;    /* 430069: 0x401A5 */
extern uint8 n_min_accin_puc; /* 430069: 0x401A6 */
extern uint8 n_min_puc;       /* 430069: 0x401A7 */
extern uint8 n_hys_min_puc; /* 430069: 0x401A8 */
extern uint8 n_hys_puc; /* 430069: 0x401A9 */
extern uint8 n_max_inf; /* 430069: 0x401AA */
extern uint8 gear;      /* 430069: 0x401AC */
extern uint8 v_401AF;
extern uint8 n_sp_lgrd_ch_2; /* 430069: 0x401B4 */
extern uint8 v_401B5;
extern uint8 v_401B6;
extern uint8 v_401B7;
extern uint8 v_401B8;
extern uint8 v_401B9;
extern uint8 v_401BA;
extern uint8 v_401BE;
extern uint8 fac_iga_tra; /* 430069: 0x401BF */
extern uint8 iga_mv_both_banks; /* 430069: 0x401C0 */
extern uint8 fac_tia_tco; /* 430069: 0x401C2 */
extern uint8 igab_adc;    /* 430069: 0x401C3 */
extern uint8 v_401C4;
extern uint8 iga_knk_diag_correction; /* 430069: 0x401C7 */
extern uint8 v_401C9;
extern uint8 v_401CB;
extern uint8 v_401CF;
extern uint8 iga_tia_tco_is; /* 430069: 0x401D1 */
extern uint8 iga_toil_is_correction; /* 430069: 0x401D2 */
extern uint8 iga_tco_st; /* 430069: 0x401D6 */
extern uint8 v_401D8;
extern uint8 v_401DB;
extern uint8 v_401DC;
extern uint8 iga_fac_is; /* 430069: 0x401DE */
extern uint8 v_401E0;
extern uint8 v_401E1;
extern uint8 v_401E2;
extern uint8 n32_sp_check_mode; /* 430069: 0x401E3 */
extern uint8 v_401E7;
extern uint8 v_401E8;
extern uint8 isapwm_tco_fac_is; /* 430069: 0x401EA */
extern uint8 n_dif_spi;         /* 430069: 0x401ED */
extern uint8 v_401EE;
extern uint8 v_401F1;
extern uint8 idle_duration_ticks; /* 430069: 0x401F9 */
extern uint8 v_401FA[6], v_40200[6], v_4020A, v_4020B;
extern uint8 idle_sp_mode_prev; /* 430069: 0x401F7 */
extern sint8 v_40206, v_40207, v_40208, v_40209;   /* cam setpoint factors, stored as value - 0x80 */
extern uint8 tmag;           /* 430069: 0x4020E */
extern uint8 fac_ivvtpwm_vb; /* 430069: 0x4020F */
extern uint8 iga_mv_knk; /* 430069: 0x4021F */
extern uint8 iga_tra_knk; /* 430069: 0x40220 */
extern uint8 iga_knk_5; /* 430069: 0x403A3 */
extern uint8 iga_knk_3; /* 430069: 0x403A4 */
extern uint8 iga_knk_6; /* 430069: 0x403A5 */
extern uint8 iga_knk_2; /* 430069: 0x403A6 */
extern uint8 iga_knk_4; /* 430069: 0x403A7 */
extern uint8 iga_history_12[12]; /* 430069: 0x403A8 */
extern uint8 iga_mv_12; /* 430069: 0x403B4 */
extern uint8 maf_knk; /* 430069: 0x403B7 */
extern uint8 n_knk; /* 430069: 0x403B8 */
extern uint8 iga_mv_1; /* 430069: 0x403D3 */
extern uint8 iga_mv_2; /* 430069: 0x403D4 */
extern uint8 knk_ad_cell_by_cyl[6]; /* 430069: 0x403B9 */
extern uint8 iga_inc_knk_remainder[6]; /* 430069: 0x403C3 */
extern uint8 cycnr_ad_adc_knk; /* 430069: 0x403D0 */
extern uint8 cycnr_ad_rtd_knk; /* 430069: 0x403D1 */
extern uint8 vls_up_afr_1_eol; /* 430069: 0x403DD */
extern uint8 vls_up_afr_2_eol; /* 430069: 0x403DE */
extern uint8 vls_up_afl_1_eol; /* 430069: 0x403DF */
extern uint8 vls_up_afl_2_eol; /* 430069: 0x403E0 */
extern uint8 vls_down_afr_1_eol; /* 430069: 0x403E1 */
extern uint8 vls_down_afr_2_eol; /* 430069: 0x403E2 */
extern uint8 v_403DA, v_403DB;
extern uint8 knk_ad_initial_reads_left; /* 430069: 0x403D5 */
extern uint8 vls_down_afl_1_eol; /* 430069: 0x403E3 */
extern uint8 vls_down_afl_2_eol; /* 430069: 0x403E4 */
extern uint8 fac_lam_pu;  /* 430069: 0x403E5 */
extern uint8 lam_tco_min; /* 430069: 0x403E6 */
extern uint8 t_max_ls;    /* 430069: 0x403E7 */
extern uint8 t_min_puc_dly; /* 430069: 0x403E9 */
extern uint8 n_max; /* 430069: 0x403ED */
extern uint8 n_max_max; /* 430069: 0x403EE */
extern uint8 v_403EF;
extern uint8 n_lim_ctr; /* 430069: 0x403F6 */
extern uint8 v_403F0, v_403F1, v_403F5, v_403F8, v_403F9, v_403FA, v_403FB, v_403FC;
extern uint8 t_lsh_dew; /* 430069: 0x403FD */
extern uint8 maf_tco_cor; /* 430069: 0x40403 */
extern uint8 maf_add_cor; /* 430069: 0x40407 */
extern uint8 v_40408;
extern uint8 thr; /* 430069: 0x4040B */
extern uint8 v_40419;
extern uint8 v_4041A;
extern uint8 v_4041B;
extern uint8 v_4041C;
extern uint8 v_4041D;
extern uint8 ctr_rest_sa; /* 430069: 0x40420 */
extern uint8 v_40421;
extern uint8 sum_p_diag_sav; /* 430069: 0x40422 */
extern uint8 fac_thd_er_is_diag; /* 430069: 0x40426 */
extern uint8 v_40427;
extern uint8 t_tco_min; /* 430069: 0x40428 */
extern uint8 v_40429;
extern uint8 v_4042A;
extern uint8 v_4042B;
extern uint8 fac_knk_diag; /* 430069: 0x4042C */
extern uint8 v_4042D;
extern uint8 maf_add_tia_fac; /* 430069: 0x4042E */
extern uint8 toil;            /* 430069: 0x4042F */
extern uint8 toil_st; /* 430069: 0x40430 */
extern uint8 fac_ron_ad_max; /* 430069: 0x40431 */
extern uint8 tco;            /* 430069: 0x40433 */
extern uint8 v_40434;
extern uint8 fac_tia_tco_is;  /* 430069: 0x40435 */
extern uint8 fac_toil_facron; /* 430069: 0x40436 */
extern uint8 iga_tco_is;      /* 430069: 0x40437 */
extern uint8 fac_knks_thd;    /* 430069: 0x40438 */
extern uint8 tco_raw;         /* 430069: 0x40439 */
extern uint8 tco_ex_st; /* 430069: 0x4043A */
extern uint8 toil_stop; /* 430069: 0x4043C */
extern uint8 v_4043D;
extern uint8 v_4043E;
extern uint8 tia_st_prev; /* 430069: 0x4043F */
extern uint8 v_40440;
extern uint8 v_40441;
extern uint8 v_40442;
extern uint8 tia_diag_span; /* 430069: 0x40443 */
extern uint8 tco_raw_diag_span; /* 430069: 0x40445 */
extern uint8 tco_raw_diag_min; /* 430069: 0x40446 */
extern uint8 tco_raw_diag_max; /* 430069: 0x40447 */
extern uint8 tco_model_diag_span; /* 430069: 0x40448 */
extern uint8 tco_model_diag_min; /* 430069: 0x40449 */
extern uint8 tco_model_diag_max; /* 430069: 0x4044A */
extern uint8 tia_diag_min; /* 430069: 0x4044B */
extern uint8 tia_diag_max; /* 430069: 0x4044C */
extern uint8 tia_plaus_idle_count; /* 430069: 0x4044D */
extern uint8 v_4044F;
extern uint8 tco_st; /* 430069: 0x40450 */
extern uint8 toil_max; /* 430069: 0x40451 */
extern uint8 v_40452;
extern uint8 v_40453;
extern uint8 v_toil; /* 430069: 0x40455 */
extern uint8 v_40456;
extern uint8 tco_raw_mon; /* 430069: 0x40457 */
extern uint8 v_tia;       /* 430069: 0x40458 */
extern uint8 fac_tco_tqi; /* 430069: 0x40459 */
extern uint8 ctr_t_cop_step_2_1; /* 430069: 0x4045A */
extern uint8 ctr_t_cop_step_2_2; /* 430069: 0x4045B */
extern uint8 ti_pvs_tco_fac;  /* 430069: 0x4045E */
extern uint8 ti_pvs_vo_fac;   /* 430069: 0x4045F */
extern uint8 ti_vo_slow_wf;   /* 430069: 0x40460 */
extern uint8 ti_vo_fast_wf;   /* 430069: 0x40461 */
extern uint8 ti_vo_wup;       /* 430069: 0x40462 */
extern uint8 fac_ti_cat_var;  /* 430069: 0x40463 */
extern uint8 ti_tco_ch;       /* 430069: 0x40464 */
extern uint8 ti_tco_ch_is;    /* 430069: 0x40465 */
extern uint8 ti_tco_sawup;    /* 430069: 0x40466 */
extern uint8 ti_tco_sawup_is; /* 430069: 0x40467 */
extern uint8 ti_tco_wup;      /* 430069: 0x40468 */
extern uint8 ti_tco_wup_is;   /* 430069: 0x40469 */
extern uint8 v_4046A;
extern uint8 t_cop_not_act_bank1; /* 430069: 0x4046B */
extern uint8 t_cop_not_act_bank2; /* 430069: 0x4046C */
extern uint8 ov_ti_cast; /* 430069: 0x4046E */
extern uint8 ti_fac_rest; /* 430069: 0x4046F */
extern uint8 ov_ti_cast_rest; /* 430069: 0x40470 */
extern uint8 v_4046D, v_40472;
extern uint8 tco_ast; /* 430069: 0x4047A */
extern uint8 v_4047D;
extern uint8 vs; /* 430069: 0x4047F */
extern uint8 v_40480;
extern uint8 v_40481;
extern uint8 v_40492;
extern uint8 v_40494;
extern uint8 v_40498;
extern uint8 v_40493;
extern uint8 iga_ch; /* 430069: 0x4049C */
extern uint8 iga_ch_2; /* 430069: 0x4049D */
extern uint8 state_dmtl_eol; /* 430069: 0x404A5 */
extern uint8 v_4049F, v_404A0, v_404A1, v_404A2, v_404A3, v_404A4, v_404A7;
extern uint8 ctr_ena_rough_leak_1; /* 430069: 0x404A8 */
extern uint8 ctr_ena_rough_leak_test_1; /* 430069: 0x404A9 */
extern uint8 ctr_ena_small_leak_test_2; /* 430069: 0x404AA */
extern uint8 ctr_t_dly_igk; /* 430069: 0x404AB */
extern uint8 fac_cur_dmtl; /* 430069: 0x404AE */
extern uint8 t_dly_dmtl_pwl; /* 430069: 0x404AF */
extern uint8 t_dly_dmtls; /* 430069: 0x404B0 */
extern uint8 t_dly_req_pwl_dmtl; /* 430069: 0x404B1 */
extern uint8 v_404AC, v_404AD;
extern uint8 ctr_cnl_small_leak_mes; /* 430069: 0x404B2 */
extern uint8 ctr_cnl_rough_leak_mes_fuc; /* 430069: 0x404B3 */
extern uint8 ctr_rep_rough_leak_mes_fuc; /* 430069: 0x404B4 */
extern uint8 ftl_ini; /* 430069: 0x404B9 */
extern uint8 v_404B8, v_404BA, v_404BB, v_404BC, v_404BD, v_404BE;
extern sint8 v_404C1;          /* a copy of tam (tam_v404c1_latch) */
extern uint8 v_404BF, v_404C9, v_404E7, v_404E9, v_404EB, v_404ED, v_404EF, v_40509, v_4050C;
extern uint8 v_4050D, v_4050E, v_4050F, v_4051C, v_4051D, v_40531, v_40534, v_40535, v_40536, v_40537;
extern uint8 v_40544, v_40545, v_40580, v_40581, v_40584, v_40585, v_40594, v_40595, v_405A2, v_405A3;
extern uint8 v_406A1;
extern uint8 v_406A3;
extern uint8 v_406B3;
extern uint8 v_406B5;
extern uint8 temp_mmv_sub_cat; /* 430069: 0x40711; name inferred */
extern uint8 fac_cp;           /* 430069: 0x40719; name inferred */
extern uint8 v_40767;
extern uint8 v_4076E;
extern uint8 v_4076F[];
extern uint8 v_40825;
extern uint8 iga_add_pste; /* 430069: 0x40849 */
extern uint8 cam_ad_in; /* 430069: 0x40951 */
extern uint8 v_4083D, v_40852, v_40863, v_40883, v_40889, v_4088D, v_40895;
extern uint8 cam_ad_ex; /* 430069: 0x40ABF */
extern uint8 ctr_stop_fsd; /* 430069: 0x40C65 */
extern uint8 v_40C0B, v_40C0D;
extern union w16b v_40C2A;   /* EOL sequence (vls_eol_rich_lean_test_step): maf_kgh / 4 accumulated per step; DS2 sends both bytes */
extern uint8 v_40DAB, v_40DB0;
extern uint8 v_40DB1, v_40DB2, v_40DB3;
extern uint8 v_40F1E, v_40F1F, v_40F20;
extern uint8 v_40F21, v_40F51, v_40F52, v_40F53;
extern uint8 state_lsh_up_1; /* 430069: 0x40F69 */
extern uint8 v_40F59, v_40F5B, v_40F5D, v_40F5F, v_40F61, v_40F63, v_40F65, v_40F67, v_40F6B;
extern uint8 lshwpm_up_1; /* 430069: 0x40F6C */
extern uint8 state_lsh_up_2; /* 430069: 0x40F81 */
extern uint8 lshwpm_up_2; /* 430069: 0x40F84 */
extern uint8 state_lsh_down_1; /* 430069: 0x40FA9 */
extern uint8 v_40F6D, v_40F7F, v_40F83, v_40F85, v_40FA7, v_40FAB;
extern uint8 lshwpm_down_1; /* 430069: 0x40FAC */
extern uint8 state_lsh_down_2; /* 430069: 0x40FC1 */
extern uint8 lshwpm_down_2; /* 430069: 0x40FC4 */
extern uint8 ctr_cycnr_lsh_diag_down_2; /* 430069: 0x40FC5 */
extern uint8 v_40FAD, v_40FBF, v_40FC3, v_41048, v_41049, v_4104A;
extern uint8 v_4104B;
extern uint8 ff_tco_raw; /* 430069: 0x4104C */
extern uint8 ff_tia;     /* 430069: 0x4104D */
extern uint8 v_4104E;
extern uint8 v_41050;
extern uint8 v_410D7;
extern uint8 v_410D8;
extern uint8 v_410D9;
extern uint8 v_410DB;
extern uint8 ctr_sa_diag_1; /* 430069: 0x410DC */
extern uint8 ctr_sa_diag_2; /* 430069: 0x410DD */
extern uint8 mis_nr_b; /* 430069: 0x410DF */
extern uint8 v_410DE, v_411C5, v_411E6[], v_411F0;
extern uint8 v_415BF, v_415C8, v_415CB, v_415D4;
extern uint8 v_41AF5, v_41AF7;
extern uint8 v_41AF9, v_41AFB, v_41B76, v_41B80, v_41B8E, v_41B90, v_41B92, v_41B93;
extern uint8 v_41B94, v_41B95, v_41B98, v_41BA8, v_41BB8[], v_41C78[], v_41CD8[], v_42000, v_42001, v_42002;
extern uint8 v_42003, v_42004[3], v_42006, v_42007, v_42008[2], v_4200A, v_4200C, v_4200D, v_42013, v_42872[3];
extern uint8 v_42880, v_42896[3], v_4289A, v_428AA, v_428AE, v_428AF[8], v_428B8, v_428BA, v_428DE[], v_428E2;
extern uint8 v_428E3[], v_428EC[], v_428EE, v_428FC[2], v_428FE, v_42900[2], v_42902[4], v_42904, x_E002, x_E005;
extern uint8 x_E006, x_E028, x_E093, x_E095, x_E0A3, x_E0E5, x_E0FF, x_E100, x_E101;
extern uint8 x_E102, x_E103, x_E13B, x_E14D, x_E156, x_E157, x_E158, x_E159, x_E15F, x_E173;
extern uint8 x_E175;
extern uint8 x_E177;
extern uint8 x_E179;
extern uint8 mis_a_win_maf_bol; /* 430069: 0xE1E5 */
extern uint8 mis_a_win_n_32_tol; /* 430069: 0xE1E6 */
extern uint8 mis_a_win_maf_tol; /* 430069: 0xE1E7 */
extern uint8 mis_b_win_maf_bol; /* 430069: 0xE1E9 */
extern uint8 mis_b_win_n_32_tol; /* 430069: 0xE1EA */
extern uint8 mis_b_win_maf_tol; /* 430069: 0xE1EB */
extern uint8 iga_cat; /* 430069: 0xE2A9 */
extern uint8 x_E2B9, x_E2BA, x_E2BB, x_E2BC, x_E2BD, x_E2BE, x_E2BF, x_E2C0, x_E2C1, x_E2C2;
extern uint8 x_E2C3;
extern uint8 x_E2D6;
extern uint8 x_E2F4;
extern uint8 x_E2FB;
extern uint8 x_E301;
extern uint8 fac_ron; /* 430069: 0xE305 */
extern uint8 maf_iga; /* 430069: 0xE32D; name inferred */
extern uint8 x_E32F;
extern uint8 x_E331;
extern uint8 maf_hi8; /* 430069: 0xE33B; name inferred */
extern uint8 pvs_grd_hi; /* 430069: 0xE349 */
extern uint8 x_E377;
extern uint8 x_E386;
extern uint8 iga_tco_ch_at; /* 430069: 0xE387; name inferred */
extern uint8 x_E388;
extern uint8 iga_tco_ch_is; /* 430069: 0xE389 */
extern uint8 fac_iga_ch_2;  /* 430069: 0xE38D */
extern uint8 x_E601;
extern uint8 x_E602;
extern uint8 x_E603;
extern uint8 x_E7D8, x_E7D9, x_E7DA, x_E7DB, x_E7DC;
extern uint8 x_E7DF, x_E7E0, x_E7E1, x_E7E2, x_E7E3, x_E7E4, x_E7E5, x_E7E6, x_E7E7, x_E7E8;
extern uint8 err_code_mu_mu; /* 430069: 0xE7E9 */
extern uint8 x_E7EB, x_E7EC, x_E7ED, x_E7EE, x_EE10[];
extern volatile bit lv_n_lim_etc_mon, lv_msr_inh_mon, lv_amt_inh_mon, b_FD0A_7, lv_err_tq_loss_mon, lv_err_tqi_isc_mon, b_FF6E_7, b_FF92_6, b_FF92_7, b_FFB0_13;
extern volatile sint16 v_40958;
extern volatile uint16 t_iga_ch_mon; /* 430069: 0x404C2 */
extern volatile uint16 maf_sub_mmv_mon; /* 430069: 0x404F4 */
extern volatile uint16 tqi_sp_mon; /* 430069: 0x406AC */
extern volatile uint16 i_FDE6, v_404F8, v_406AE, x_E5A6;
extern volatile uint8 abc_n_32_mon; /* 430069: 0x40005 */
extern volatile uint8 tco_mon; /* 430069: 0x4000F */
extern volatile uint8 t_tco_grd_mon; /* 430069: 0x40010 */
extern volatile uint8 i_FBDC, i_FBF2, i_FBF5, v_40007, v_40008;
extern volatile uint8 tqi_av_mon; /* 430069: 0x40013 */
extern volatile uint8 t_msr_inh_mon; /* 430069: 0x40036 */
extern volatile uint8 abc_msr_mon; /* 430069: 0x40037 */
extern volatile uint8 pvs_cru_mon; /* 430069: 0x4004C */
extern volatile uint8 t_cru_inh_mon; /* 430069: 0x4004D */
extern volatile uint8 v_40011, v_40012, v_40014, v_4003B, v_4004F, v_40050;
extern volatile uint8 maf_mon; /* 430069: 0x40059 */
extern volatile uint8 abc_maf_mon; /* 430069: 0x4005A */
extern volatile uint8 abc_tps_ratio_mon; /* 430069: 0x4005B */
extern volatile uint8 envd_0_mon; /* 430069: 0x40079 */
extern volatile uint8 envd_1_mon; /* 430069: 0x4007A */
extern volatile uint8 envd_2_mon; /* 430069: 0x4007B */
extern volatile uint8 envd_3_mon; /* 430069: 0x4007C */
extern volatile uint8 v_4005C, v_4005D, v_4005E;
extern volatile uint8 pvs_av_mon; /* 430069: 0x4007D */
extern volatile uint8 tqi_req_tot_mon; /* 430069: 0x400B0 */
extern volatile uint8 tqi_max_mon; /* 430069: 0x400B3 */
extern volatile uint8 v_4007E, v_400AF, v_400B1, v_400B2, v_400B4, x_E612;
extern volatile uint8 x_EE15E[];
extern const uint16 x_EE27A[6];
extern volatile uint8 x_E613;

/* Shared globals consolidated from module translation units */
extern const sint8 c_cor_cam_in_ref; /* 430069: 0x70E25 */
extern const uint16 c_crk_dif_max_er; /* 430069: 0x700E4 */
extern const uint16 c_iga_lgrd_ch; /* 430069: 0x706B0 */
extern const uint16 c_km_ctr_sub; /* 430069: 0x706EA */
extern const uint16 c_lam_max; /* 430069: 0x706FA */
extern const uint16 c_lam_min; /* 430069: 0x706FE */
extern const uint16 c_lam_min_cp; /* 430069: 0x70700 */
extern const uint16 c_lam_mv_dif_max_cp_1; /* 430069: 0x70E64 */
extern const uint16 c_n_ti_ad_add_max; /* 430069: 0x707C0 */
extern const uint16 c_t_cur_dly_r_down_ls_mes_max; /* 430069: 0x70858 */
extern const uint16 c_t_cur_dly_r_down_ls_mes_max_ma; /* 430069: 0x7085A */
extern const uint16 c_t_cur_dly_r_up_ls_mes_max; /* 430069: 0x7085C */
extern const uint16 c_t_cur_dly_r_up_ls_mes_max_max; /* 430069: 0x7085E */
extern const uint16 c_t_cur_off_down_ls; /* 430069: 0x70866 */
extern const uint16 c_t_cur_off_up_ls; /* 430069: 0x70868 */
extern const uint16 c_t_dly_stop_refu; /* 430069: 0x70898 */
extern const uint16 c_t_ena_dr_dmtl_max; /* 430069: 0x708A8 */
extern const uint16 c_t_es_sync_max; /* 430069: 0x708BA */
extern const uint16 c_t_max_ecu; /* 430069: 0x708D2 */
extern const uint16 c_t_min_ch_3_act_pl; /* 430069: 0x708E4 */
extern const uint16 c_t_v_dmtl_max_diag; /* 430069: 0x7091C */
extern const uint16 c_ti_ad_add_max; /* 430069: 0x7094A */
extern const uint16 c_ti_ad_add_min; /* 430069: 0x7094C */
extern const uint16 c_ti_ad_fac_max; /* 430069: 0x70952 */
extern const uint16 c_ti_ad_fac_min; /* 430069: 0x70954 */
extern const uint16 c_tps_slop; /* 430069: 0x70990 */
extern const uint8 c_abc_inc_imob; /* 430069: 0x70A48 */
extern const uint8 c_abc_inc_tout_imob; /* 430069: 0x70A6E */
extern const uint8 c_abc_max_dmtl; /* 430069: 0x70A88 */
extern const uint8 c_abc_max_ect_mec; /* 430069: 0x70A8B */
extern const uint8 c_abc_max_imob; /* 430069: 0x70A8F */
extern const uint8 c_abc_max_pvs_h_r_1; /* 430069: 0x70A9E */
extern const uint8 c_abc_max_pvs_h_r_2; /* 430069: 0x70A9F */
extern const uint8 c_abc_max_tco; /* 430069: 0x70AAD */
extern const uint8 c_abc_max_tout_imob; /* 430069: 0x70AB9 */
extern const uint8 c_cam_ini_ex; /* 430069: 0x70B08 */
extern const uint8 c_cam_ini_in; /* 430069: 0x70B09 */
extern const uint8 c_conf_cat; /* 430069: 0x70B19 */
extern const uint8 c_conf_cru_main_swi; /* 430069: 0x70B1B */
extern const uint8 c_conf_dmtl; /* 430069: 0x70B1C */
extern const uint8 c_conf_sav_diag; /* 430069: 0x70B26 */
extern const uint8 c_crk_vld_tooth; /* 430069: 0x70B2B */
extern const uint8 c_crk_vld_tooth_sync_lock; /* 430069: 0x70B2C */
extern const uint8 c_ivvtpwm_adc_ex; /* 430069: 0x70BB0 */
extern const uint8 c_ivvtpwm_rtd_in; /* 430069: 0x70BB3 */
extern const uint8 c_n_max_tps_ad; /* 430069: 0x70C0C */
extern const uint8 c_n_sp_add_max_sif; /* 430069: 0x70C20 */
extern const uint8 c_n_sp_add_min_sif; /* 430069: 0x70C21 */
extern const uint8 c_nr_r_ls_diag_mes; /* 430069: 0x70C31 */
extern const uint8 c_obd_vb_min; /* 430069: 0x70C38 */
extern const uint8 c_t_cur_dly_ls_down; /* 430069: 0x70C7F */
extern const uint8 c_t_cur_dly_ls_up; /* 430069: 0x70C80 */
extern const uint8 c_t_cur_on_down_ls; /* 430069: 0x70C81 */
extern const uint8 c_t_cur_on_up_ls; /* 430069: 0x70C82 */
extern const uint8 c_t_cycnr_is; /* 430069: 0x70C83 */
extern const uint8 c_t_efp_prev; /* 430069: 0x70C94 */
extern const uint8 c_t_is_pvs_err; /* 430069: 0x70C9B */
extern const uint8 c_t_max_tps_ad; /* 430069: 0x70CA6 */
extern const uint8 c_t_max_tps_lih_chk; /* 430069: 0x70CA7 */
extern const uint8 c_t_n_ecf_ast; /* 430069: 0x70CB3 */
extern const uint8 c_t_tps_dif_diag; /* 430069: 0x70CCA */
extern const uint8 c_tco_ad_max_is; /* 430069: 0x70CD5 */
extern const uint8 c_tco_max_tps_ad; /* 430069: 0x70CF5 */
extern const uint8 c_tco_min_diagcps; /* 430069: 0x70CFC */
extern const uint8 c_tco_min_tps_ad; /* 430069: 0x70D0C */
extern const uint8 c_tco_ti_ad_min; /* 430069: 0x70D26 */
extern const uint8 c_tia_min_tps_ad; /* 430069: 0x70D48 */
extern const uint8 c_tia_sub_tol; /* 430069: 0x70D4F */
extern const uint8 c_toil_hys_max; /* 430069: 0x70D56 */
extern const uint8 c_toil_max; /* 430069: 0x70D57 */
extern const uint8 c_tout_imob; /* 430069: 0x70D61 */
extern const uint8 c_v_pvs_thd_kd; /* 430069: 0x70D75 */
extern const uint8 c_v_tps_ad_bol_ini_1; /* 430069: 0x70D76 */
extern const uint8 c_v_tps_ad_bol_ini_2; /* 430069: 0x70D77 */
extern const uint8 c_v_tps_sp_lih_1; /* 430069: 0x70D7F */
extern const uint8 c_v_tps_sp_lih_2; /* 430069: 0x70D80 */
extern const uint8 c_vb_min_tps_ad; /* 430069: 0x70D92 */
extern const uint8 c_vs_max_tps_ad; /* 430069: 0x70DDF */
extern const uint8 t_cam_sp_as_ex; /* 430069: 0x70092 */
extern uint16 fac_ron_ad; /* 430069: 0xE304 */
extern uint16 isapwm_cor_isa; /* 430069: 0x40862 */
extern uint16 maf_flow; /* 430069: 0xE32E */
extern uint16 n_engine; /* 430069: 0xE0E4 */
extern uint16 pvs_av; /* 430069: 0xE0FE */
extern uint16 throttle_pos; /* 430069: 0xE14C */
extern uint16 ti_ad_add_1; /* 430069: 0x40C7C */
extern uint16 ti_ad_add_2; /* 430069: 0x40DEA */
extern uint16 ti_ad_fac_1; /* 430069: 0x40C82 */
extern uint16 ti_ad_fac_2; /* 430069: 0x40DF0 */
extern uint16 ti_bank_1; /* 430069: 0x40DAA */
extern uint16 lam_1; /* 430069: 0x40C72 */
extern uint16 lam_2; /* 430069: 0x40DE0 */
extern uint16 tps_av; /* 430069: 0xE15E */
extern uint8 iga_cyl_1; /* 430069: 0xFBAB */
extern uint8 knk_ad_idx_1[0x180]; /* 430069: 0x40221 */
extern bit DP8_FFD6_2, P7_FFD0_0, P7_FFD0_1, P8_FFD4_2, PWMCON0_FF30_0, PWMCON0_FF30_1, PWMCON1_FF32_0, PWMCON1_FF32_1;
extern bit b_FD08_14, b_FD0A_0, b_FD0A_1, b_FD0A_2, b_FD0A_3, b_FD0A_4, b_FD0C_10, b_FD0E_1;
extern bit b_FD16_13, b_FD16_15, b_FD16_4, b_FD16_9, b_FD18_0, b_FD1C_14, b_FD1E_11, b_FD1E_12;
extern bit b_FD1E_13, b_FD1E_14, b_FD1E_7, b_FD20_15, b_FD20_6, b_FD22_3, b_FD28_13, b_FD2E_1;
extern bit b_FD2E_12, b_FD38_14, b_FD3A_3, b_FD3C_14, b_FD3C_15, b_FD40_5, b_FD42_11, b_FD42_14;
extern bit b_FD42_15, b_FD42_3, b_FD42_4, b_FD42_5, b_FD44_1, b_FD4A_8, b_FD52_2, b_FD52_3;
extern bit b_FD52_5, b_FD54_2, b_FD70_4, b_FD76_12, b_FD78_8, b_FD78_9, b_FD7A_15, b_FD7A_3;
extern bit b_FD7A_4, b_FD7C_0, b_FD7C_14, b_FD7C_2, b_FD7C_3, b_FD7C_7, b_FD7E_4, b_FD7E_5;
extern bit b_FD80_8, b_FD82_11, b_FD84_5, b_FD9A_12, b_FD9A_3, b_FD9A_7, b_FDA8_1, b_FDA8_4;
extern bit b_FDAC_1, b_FDAC_5, b_FDAC_6, b_FDAC_9, b_FDAE_10, b_FDAE_11, b_FDAE_12, b_FDAE_13;
extern bit b_FDAE_14, b_FDAE_15, b_FDAE_3, b_FDAE_6, b_FDAE_7, b_FDB0_1, b_FDB0_10, b_FDB0_11;
extern bit b_FDB0_12, b_FDB0_13, b_FDB0_14, b_FDB0_15, b_FDB0_2, b_FDB0_8, b_FDB2_3, b_FDB4_12;
extern bit b_FDB4_15, b_FDB6_6, b_FDB6_9, b_FDB8_10, b_FDB8_11, b_FDBC_1, b_FDBC_14, b_FDBC_15;
extern bit b_FDC2_10, b_FDC4_4, b_FDC4_5, b_FDC4_6, b_FDF0_11, e_F164_6, flag_afterrun_out, flag_at_in_gear;
extern bit flag_ds2_relay_ovr, opst_puc, opst_stop;
extern const sint8 c_n_grd_min; /* 430069: 0x70E2F */
extern const sint8 c_tam_n_sp_add_heat; /* 430069: 0x70E3B */
extern const uint16 c_maf_int_vls_cat_post_puc; /* 430069: 0x70750 */
extern const uint16 c_maf_int_vls_cat_puc; /* 430069: 0x70752 */
extern const uint16 c_6C6A8[6], c_6CA86, c_6CA88, c_6CA8A, c_6CA8C, c_6CA8E;
extern const uint16 c_t_iga_amt; /* 430069: 0x708BE */
extern const uint16 c_t_max_ctr_amt_diag; /* 430069: 0x708CC */
extern const uint16 c_t_tco_can_ast; /* 430069: 0x7090C */
extern const uint16 c_thr_is; /* 430069: 0x70946 */
extern const uint16 c_tq_stnd; /* 430069: 0x709B0 */
extern const uint16 w_70888, w_7093E, w_70940;
extern const uint8 c_6D60E[], c_6D7B0[], c_6D7C6[], c_6D9EC[], c_6DA02[], c_6DA5A[], c_6DD9E[], c_6DDB4[];
extern const uint8 c_abc_max_cam; /* 430069: 0x70A80 */
extern const uint8 c_abc_max_ivvt; /* 430069: 0x70A93 */
extern const uint8 c_cam_op_ex; /* 430069: 0x70B0A */
extern const uint8 c_conf_cha_cdn_bat; /* 430069: 0x70B1A */
extern const uint8 c_6DDCA[], c_6DDE0[], c_6E5D2[], c_6FFB0;
extern const uint8 c_n_max_hys; /* 430069: 0x70BFD */
extern const uint8 c_n_max_hys_ti_cor; /* 430069: 0x70C01 */
extern const uint8 c_n_min_vs_max; /* 430069: 0x70C1C */
extern const uint8 c_t_dly_vs_sp_cru_max; /* 430069: 0x70C91 */
extern const uint8 c_t_max_lam_ld; /* 430069: 0x70CA3 */
extern const uint8 c_tam_hys; /* 430069: 0x70CD2 */
extern const uint8 c_70C38;
extern const uint8 c_tco_hys_cat; /* 430069: 0x70CEC */
extern const uint8 c_tco_min_fsd_pu; /* 430069: 0x70CFF */
extern const uint8 c_toil_hys_cat; /* 430069: 0x70D54 */
extern const uint8 c_vb_min_sync; /* 430069: 0x70D91 */
extern const uint8 c_vls_lam_afl; /* 430069: 0x70DB3 */
extern const uint8 c_vs_iga_is_cor; /* 430069: 0x70DCB */
extern const uint8 c_vs_max_ch_2_intr; /* 430069: 0x70DD5 */
extern const uint8 s_wk_nd; /* 430069: 0x70E0E */
extern const uint8 y_70B35, y_70B36, y_70B70, y_70CA0, y_70CED;
extern huge_uint16 * const fc_00250;
extern sint16 state_sa_diag; /* 430069: 0xE110 */
extern sint16 v_s16_40CBE, v_s16_40E2C;
extern sint32 x_s32_E37C;
extern sint8 v_400E0, v_4020C, v_s8_40101, v_s8_4020A, v_s8_4020B;
extern uint16 CC18_FE64, CCM6_FF26, e_F164, fv_80000, i_F8DC, i_FDB0, i_u16_FDA0, v_404E6;
extern uint16 v_404E8, v_404EA, v_404EC, v_404EE, v_4050A, v_40532;
extern uint16 v_tps_ad_el_bol_1; /* 430069: 0x406A0 */
extern uint16 v_tps_ad_el_bol_2; /* 430069: 0x406A2 */
extern uint16 tps_sp_pvs; /* 430069: 0x406A4 */
extern uint16 tps_sum_av; /* 430069: 0x406A6 */
extern uint16 tps_sum_sp; /* 430069: 0x406A8 */
extern uint16 n_vs_cru; /* 430069: 0x406B0 */
extern uint16 v_406B2, v_406B4;
extern uint16 fco; /* 430069: 0x4070A */
extern uint16 ti_ad_cyl_lam_1_1; /* 430069: 0x4075A */
extern uint16 km_ctr_pvs_bls; /* 430069: 0x40766 */
extern uint16 v_4070C, v_407EA;
extern sint16 v_40856;
extern uint16 n_sp_is; /* 430069: 0x40878 */
extern uint16 isapwm_ad_mmv_is; /* 430069: 0x40882 */
extern uint16 isapwm_is; /* 430069: 0x40888 */
extern uint16 isapwm_dri_ad_mmv_is; /* 430069: 0x4088C */
extern uint16 isapwm_accin_ad_mmv_is; /* 430069: 0x40894 */
extern uint16 n_sp_add_cha_cdn_bat; /* 430069: 0x40904 */
extern uint16 dri_n_sp_add_cha_cdn_bat; /* 430069: 0x40906 */
extern uint16 acin_n_sp_add_cha_cdn_bat; /* 430069: 0x40908 */
extern uint16 maf_int_diag_afl; /* 430069: 0x40C24 */
extern uint16 maf_int_diag_afr; /* 430069: 0x40C26 */
extern uint16 lam_1_bitword_1; /* 430069: 0x40C6A */
extern uint16 v_40C0A, v_40C0C, v_40C6E, v_40C70;
extern uint16 dri_acin_n_sp_add_cha_cdn_bat; /* 430069: 0x4090A */
extern uint16 tib_1; /* 430069: 0x40DA6 */
extern uint16 ti_cop_cbk_1; /* 430069: 0x40DA8 */
extern uint16 r_ls_up_1; /* 430069: 0x40DC8 */
extern uint16 r_ls_down_1; /* 430069: 0x40DCA */
extern uint16 lam_2_bitword_1; /* 430069: 0x40DD8 */
extern uint16 tib_2; /* 430069: 0x40F14 */
extern uint16 v_40DDC, v_40DDE;
extern uint16 ti_cop_cbk_2; /* 430069: 0x40F16 */
extern uint16 r_ls_up_2; /* 430069: 0x40F36 */
extern uint16 r_ls_down_2; /* 430069: 0x40F38 */
extern uint16 n_lim; /* 430069: 0x40F58 */
extern uint16 trt_n_lim; /* 430069: 0x40F5A */
extern uint16 ctr_n_max_amt_gs; /* 430069: 0x40F5C */
extern uint16 v_40F5E, v_40F60;
extern uint16 v_40F62, v_40F64, v_40F96, v_40F98, v_40F9A, v_40F9C, v_40F9E, v_40FA0;
extern uint16 pvs_tqi; /* 430069: 0x40FFA */
extern uint16 pvs_av_cor; /* 430069: 0x41006 */
extern uint16 ctr_cur_dmtl_ref_dif_max; /* 430069: 0x41AF4 */
extern uint16 ctr_rough_leak_mes; /* 430069: 0x41AF6 */
extern uint16 ctr_small_leak_mes; /* 430069: 0x41AF8 */
extern uint16 v_40FA2, v_40FA4, v_4102E;
extern uint16 ctr_dmtl_act; /* 430069: 0x41AFA */
extern uint16 v_428C0[], w_4050C, w_4050E, w_40514, w_40516, w_40534, w_40536;
extern uint16 w_4053C, w_4053E, w_40C20, w_40C22, w_40C24, w_40C26, w_40C6A, w_40DD8;
extern uint16 fac_iga_tqr; /* 430069: 0xE02A */
extern uint16 fac_tqd_etcu; /* 430069: 0xE02E */
extern uint16 fac_tqd_iga_asr; /* 430069: 0xE030 */
extern uint16 tqi; /* 430069: 0xE032 */
extern uint16 tqi_maf_cor_asr; /* 430069: 0xE036 */
extern uint16 tqi_tqr; /* 430069: 0xE038 */
extern uint16 tqi_tps_av_mmv; /* 430069: 0xE03A */
extern uint16 tqi_tps_maf; /* 430069: 0xE03C */
extern uint16 tqi_tps_sp; /* 430069: 0xE03E */
extern uint16 tqi_lim; /* 430069: 0xE042 */
extern uint16 fac_tqi_cor_iga; /* 430069: 0xE05C */
extern uint16 tqi_msr; /* 430069: 0xE062 */
extern uint16 tqi_pvs_ref; /* 430069: 0xE06A */
extern uint16 t_tqi_lim_max_save; /* 430069: 0xE092 */
extern uint16 tqi_lim_ctr; /* 430069: 0xE094 */
extern uint16 x_E040;
extern uint16 tqi_lim_dif_ctl_act_max; /* 430069: 0xE0A2 */
extern uint16 tq_loss_ecf; /* 430069: 0xE0AE */
extern uint16 t_tqi_lim_act; /* 430069: 0xE0B2 */
extern uint16 tqi_maf_amt; /* 430069: 0xE0BC */
extern uint16 saf_kgh; /* 430069: 0xE13A */
extern uint16 saf_mdl; /* 430069: 0xE140 */
extern uint16 ram_tps_av; /* 430069: 0xE14C */
extern uint16 v_tps_ad_lih_1; /* 430069: 0xE172 */
extern uint16 v_tps_ad_lih_2; /* 430069: 0xE174 */
extern uint16 v_tps_ad_bol_1; /* 430069: 0xE176 */
extern uint16 v_tps_ad_bol_2; /* 430069: 0xE178 */
extern uint16 vls_cyc_ratio_mv_1; /* 430069: 0xE1D4 */
extern uint16 mis_sum_carb_1; /* 430069: 0xE20E */
extern uint16 nl_5; /* 430069: 0xE2FA */
extern uint16 nl_2; /* 430069: 0xE300 */
extern uint16 x_E1E0;
extern uint16 pvs_grd; /* 430069: 0xE348 */
extern uint16 pvs_max; /* 430069: 0xE34C */
extern uint16 x_E3CA, x_E3E4, x_E3FA, x_E4C0[], x_E53E, x_E586;
extern uint16 x_E626, x_EFC8, x_u16_E378;
extern uint32 x_u32_E582, xl_E378;
extern uint8 T4CON_FF44, T4IC_FF64, e_F160, e_F16C, e_F184, eb_F162, eb_F168, fv_41CE8;
extern uint8 tqi_amt_can; /* 430069: 0xFB5A */
extern uint8 tqi_maf_amt_can; /* 430069: 0xFB5D */
extern uint8 gear_req_ltc; /* 430069: 0xFB67 */
extern uint8 i_F6CF, i_F7CD, i_FB55, i_FB5C, i_FB5E;
extern uint8 i_FBB1[], i_FBE0, i_FBEB, i_FBEC, i_FC19, i_FC1A, i_FC1B, i_u8_arr_FBAB[6];
extern uint8 gear_sel_disp; /* 430069: 0x400FB */
extern uint8 state_cc; /* 430069: 0x400FC */
extern uint8 state_msw_can; /* 430069: 0x40100 */
extern uint8 sf_tqd; /* 430069: 0x40118 */
extern uint8 tqi_asr_can; /* 430069: 0x40119 */
extern uint8 v_40107, v_4010A, v_40110;
extern uint8 tqi_maf_asr_can; /* 430069: 0x4011A */
extern uint8 tqi_msr_can; /* 430069: 0x4011B */
extern uint8 n_ecf; /* 430069: 0x4011D */
extern uint8 ecfpwm_ecf; /* 430069: 0x40121 */
extern uint8 gear_aj; /* 430069: 0x401AD */
extern uint8 v_40180, v_401AA;
extern uint8 gear_ef; /* 430069: 0x401AE */
extern uint8 iga_end_mw_knk; /* 430069: 0x401C1 */
extern uint8 fac_iga_tra_gear; /* 430069: 0x401CA */
extern uint8 tq_accin_can; /* 430069: 0x401EB */
extern uint8 iga_dif_1; /* 430069: 0x4021D */
extern uint8 iga_dif_2; /* 430069: 0x4021E */
extern uint8 n_max_av; /* 430069: 0x403EA */
extern uint8 v_403F3, v_403F4, v_403FE, v_403FF, v_40400, v_40401, v_4040D;
extern uint8 iga_isapwm_lgrd; /* 430069: 0x40847 */
extern uint8 cam_av_in; /* 430069: 0x40972 */
extern uint8 cam_av_ex; /* 430069: 0x40AE0 */
extern uint8 cam_sp_in_lgrd; /* 430069: 0x40C1B */
extern uint8 v_4047F, v_406AD, v_4086F, v_40D0F;
extern uint8 vls_up_1; /* 430069: 0x40D12 */
extern uint8 cat_diag_err_1; /* 430069: 0x40D25 */
extern uint8 vls_down_1; /* 430069: 0x40D28 */
extern uint8 vls_up_2; /* 430069: 0x40E80 */
extern uint8 cat_diag_err_2; /* 430069: 0x40E93 */
extern uint8 vls_down_2; /* 430069: 0x40E96 */
extern uint8 v_40E7D, v_41052[];
extern uint8 v_41056[], v_41076[], v_4107A[], v_4109A[], v_4109E[], v_410BE[], v_410C2[], v_410D6;
extern uint8 v_414FF, v_41523, v_4155C, v_41B74, v_41B84, v_41B85, v_41B86, v_41B87;
extern uint8 v_41B88, v_41B89, v_41B8A, v_41B8B, v_41B8C, v_u8_40824, v_u8_4288A, v_u8_arr_40C6A[];
extern uint8 v_u8_arr_40DD8[], v_u8_arr_41B74[], v_u8_arr_4200B[], vb_40C0A, vb_40C0C, x_E003, x_E004, x_E007;
extern uint8 x_E008, x_E009, x_E00A, x_E1A3, x_E1A4, x_E1A5, x_E1A8, x_E305;
extern uint8 x_E319, x_E600, x_u8_EF00, xb_E2D6, xb_E2F4, y_403DB;
extern uint8 pvs_hi; /* 430069: 0xE34B */
extern uint8 pvs_max_hi; /* 430069: 0xE34D */
extern uint8 y_403FD, y_40402, y_40433, y_40D0F, y_40E7D;
extern volatile uint16 ADCIC_FF98, ADCON_FFA0, CC7IC_F186, DPP0_FE00, ONES_FF1E, S0CON_FFB0, T1_FE52, T8_F052;
extern volatile uint16 e_F162, e_F168, i_FDA0, i_vol_u16_FDAE, s_FE1A, x_vol_u16_E0FE, x_vol_u16_E378;
extern volatile uint8 v_400AE, x_E14B;
extern const uint16 c_amp_ref; /* 430069: 0x700CA */
extern const uint16 c_v_amp_max_diag; /* 430069: 0x709D4 */
extern const uint16 c_v_amp_min_diag; /* 430069: 0x709D6 */
extern uint16 amb_press; /* 430069: 0x404C8 */
extern uint16 eng_load; /* 430069: 0xE330 */
extern bit b37_FD28_9, b37_FDBA_2, b_FD08_10, b_FD12_9, b_FD1A_4, b_FD20_4, b_FD22_13, b_FD24_3;
extern bit b_FD28_3, b_FD34_13, b_FD34_9, b_FD38_9, b_FD3E_0, b_FD3E_1, b_FD42_7, b_FD44_6;
extern bit b_FD50_12, b_FD6E_1, b_FD7A_6, b_FD7E_12, b_FD7E_14, b_FD7E_8, b_FD80_3, b_FD84_4;
extern bit b_FD94_7, b_FD98_0, b_FD98_2, b_FDB6_0, b_FDB6_10, b_FDC0_7, b_FDC0_9, b_FDE8_4;
extern const uint16 c_amp_hys; /* 430069: 0x700C8 */
extern const uint16 c_t_tooth_max; /* 430069: 0x70914 */
extern const uint16 c37_708F0;
extern const uint8 c_state_clu_amt_dft; /* 430069: 0x70C51 */
extern const uint8 c_t_mtc_isa_off; /* 430069: 0x70CAE */
extern const uint8 c_6DC12[], c_6FE80[7];
extern huge_uint8 *i_hp_F906;
extern uint16 amp_mes; /* 430069: 0x404C8 */
extern uint16 map_; /* 430069: 0x40FD6 */
extern uint16 vs_mes; /* 430069: 0x411C6 */
extern uint16 fac_tqi_cor; /* 430069: 0xE05A */
extern uint16 i_FDDC, iw_F906, iw_F908, x37_E19C;
extern uint16 tps_av_prj; /* 430069: 0xE15E */
extern uint16 maf_ivvt; /* 430069: 0xE328 */
extern uint16 maf_ign; /* 430069: 0xE32A */
extern uint16 x_E1A6, x_E2F6;
extern uint16 ram_maf_iga; /* 430069: 0xE32C */
extern uint16 maf_sub_diag; /* 430069: 0xE334 */
extern uint16 maf_sub_diag_ref; /* 430069: 0xE336 */
extern uint16 ans_mon2; /* 430069: 0xE68A */
extern uint16 sched_div_1s; /* 430069: 0xE652 */
extern uint32 vl_404C6;
extern uint8 fv_41CEA, i_F752, i_F753, i_F754, i_F78C, i_F78D, i_F78E, i_F907;
extern uint8 i_F908, i_F909, v_40019, v_40096, v_4016E;
extern uint8 sched_div_10ms; /* 430069: 0xFCB5 */
extern uint8 sched_div_100ms; /* 430069: 0xFCB6 */
extern uint8 pq_main_col; /* 430069: 0x40404 */
extern uint8 pq_turb_sys; /* 430069: 0x40405 */
extern uint8 sum_hfm; /* 430069: 0x40409 */
extern uint8 sum_hfm_diag; /* 430069: 0x4040A */
extern uint8 tia; /* 430069: 0x40432 */
extern uint8 v_40171, v_401B3, v_40425;
extern uint8 tst_rec_idx_mon2; /* 430069: 0xE00D */
extern uint8 err_cod_1_mc_mu; /* 430069: 0xE00E */
extern uint8 x_E010, x_E011, x_E012, x_E014;
extern uint8 x_E1A9, x_E7DE, x_u8_E379, x_u8_E37A, x_u8_E37B;
extern volatile uint16 WDTCON_FFAE;
extern bit b_FDDA_6;
extern uint16 CCM4_FF22;
extern volatile uint16 CCM5_FF24;
extern uint16 CCM7_FF28;
extern uint16 S0BG_FEB4;
extern uint16 T01CON_FF50;
extern uint16 T78CON_FF20;
extern bit b_FD0A_13;
extern bit b_FD0A_14;
extern bit b_FD0A_15;
extern bit b_FD0C_0;
extern bit b_FD0C_3;
extern bit b_FD7E_13;
extern bit b_FD84_9;
extern const uint16 c_amt_gs_dly_er; /* 430069: 0x700CC */

extern const uint8 c_nr_cam_1_cam_2_ebr_det; /* 430069: 0x70C2C */
extern const uint8 c_nr_cam_1_edge_ebr_det; /* 430069: 0x70C2D */
extern const uint8 c_vb_min_jump; /* 430069: 0x70D8B */
extern const uint8 c_vb_min_obd1; /* 430069: 0x70D8F */
extern const uint8 c_vb_min_obd2; /* 430069: 0x70D90 */
extern const uint16 c_isapwm_accin_max_ad_is; /* 430069: 0x706CA */
extern const uint16 c_isapwm_accin_min_ad_is; /* 430069: 0x70E4C */
extern const uint16 c_isapwm_ad_max_is; /* 430069: 0x706CE */
extern const uint16 c_isapwm_min_ad_is; /* 430069: 0x70E5C */
extern const uint8 c_tco_accin_ad_min_is; /* 430069: 0x70CD4 */
extern const uint8 c_tco_ad_min_is; /* 430069: 0x70CD6 */
extern uint16 e_F052;
extern uint16 cps_flags; /* 430069: 0xFD94 */
extern uint16 i_FD98;
extern volatile uint16 s_FE30;
extern volatile uint16 s_FE32;
extern uint8 pv_av_mon; /* 430069: 0x40009 */
extern uint8 v_4000A;
extern uint8 v_4019A[6];
extern uint16 v_40502[OBD_EXTRA_MAX];
extern uint16 v_4074E[6];
extern uint8 v_40A85[6];
extern uint8 v_40BF3[6];
extern uint8 v_4200E[5];
extern uint8 v_u8_arr_4102E[36];
extern uint16 x_E634;
extern uint16 x_u16_arr_E53E[8];
extern uint8 x_u8_EF01;
#endif
