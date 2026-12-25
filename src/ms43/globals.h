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
extern uint8 overrun_fuel_ad_step;           /* 430069: 0x400DA; overrun fuel-cut adaptation lookup step */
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

/* ---- System & Scheduler ---- */
#define flag_igk_on              b_FD78_6    /* ignition key KL15 / ECU supply active */
#define flag_task_q_hi_ovf       b_FD84_6    /* high-priority task ring overflow */
#define flag_task_q_med_ovf      b_FD84_7    /* medium-priority task ring overflow */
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
extern sint16 i_FDAA, v_4072C, v_40AC6, v_41B16, x_E51C;
extern sint32 x_E516;
extern sint8 v_404B5, v_404B6, v_404B7;
extern uint16 i_F632, i_F638, i_F63A, i_F63C, i_F802, i_F804, i_F806, i_F808, i_F80A, i_F8E0;
extern uint16 i_F8E2, i_F8E4, i_F8F8, i_F902, i_F904, i_F910, i_FCA0, i_FCA2, i_FD00, i_FD8C;
extern uint16 i_FD8E, i_FD90, i_FD92, i_FD96, i_FD9E, i_FDA2, i_FDA4, i_FDA6, i_FDA8;
extern uint16 i_FDAC, i_FDB2[], i_FDD2, i_FDE0, i_FDE2, i_FDE4, i_FDE8, v37_40538, v37_40560, v37_40CE8;
extern uint16 v37_40CEA, v37_40E46, v37_40E48, v_404C4, v_404C6, v_404CC, v_404CE, v_404D2;
extern uint16 v_404F0, v_404F2, v_40500, v_40510, v_40512, v_40518, v_4051A, v_40520, v_40522, v_40524;
extern uint16 v_40526, v_40538, v_4053A, v_40540, v_40542, v_40548, v_4054A, v_4054C, v_4054E, v_4055A;
extern uint16 v_4055C, v_4055E, v_40560, v_40562, v_40564, v_40566, v_40568, v_4056A, v_4056C, v_4056E;
extern uint16 v_40570, v_40572, v_40574, v_40576, v_40578, v_4057A, v_4057C, v_4057E, v_4058C, v_4058E;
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
extern uint16 v_405B2;
extern uint16 v_405B4;
extern uint16 temp_mmv_sub_wall_down_1; /* 430069: 0x405BA */
extern uint16 temp_mmv_sub_wall_up_1; /* 430069: 0x405BE */
extern uint16 v_405C2;
extern uint16 v_405C4;
extern uint16 v_teg_up_mes_1;   /* 430069: 0x405CA */
extern uint16 v_teg_up_mes_2;   /* 430069: 0x405CC */
extern uint16 v_teg_down_mes_2; /* 430069: 0x405CE */
extern uint16 v_40674;
extern uint16 v_40676;
extern uint16 v_40678;
extern uint16 egy_dew_end_st_down; /* 430069: 0x40684 */
extern uint16 egy_dew_end_st_up;   /* 430069: 0x40686 */
extern uint16 v_40688;
extern uint16 v_4068A;
extern uint16 t_es_dew; /* 430069: 0x4068C */
extern uint16 v_4068E;
extern uint16 v_40690;
extern uint16 v_40692;
extern uint16 v_40694;
extern uint16 v_40696;
extern uint16 v_40698;
extern uint16 v_4069A, v_4069C, v_406AA, v_406B8, v_406BC, v_406CC;
extern sint16 v_406BA;
extern uint16 v_406D6, v_406D8, v_406DA, v_406DC, v_406DE, v_406E0, v_406E2, v_406E4, v_406E6;
extern uint16 v_406E8, v_406EA;
extern uint16 v_406F4;
extern uint16 v_406F6;
extern uint16 v_406F8;
extern uint16 v_406FA;
extern uint16 v_406FC;
extern uint16 km_ctr; /* 430069: 0x406FE */
extern uint16 v_40702;
extern uint16 v_40706;
extern uint16 v_40708;
extern uint16 v_40712;
extern uint16 v_40716;
extern uint16 v_4071C;
extern uint16 v_4071E;
extern uint16 cppwm;     /* 430069: 0x40720 */
extern uint16 cppwm_cps; /* 430069: 0x40722 */
extern uint16 v_40724;
extern uint16 v_40726;
extern uint16 v_40728;
extern uint16 v_4072A;
extern uint16 v_4072E;
extern uint16 v_40730;
extern uint16 v_40736;
extern uint16 v_40738;
extern uint16 lam_cp; /* 430069: 0x4073A */
extern uint16 v_4073C;
extern uint16 v_4073E;
extern uint16 v_40740;
extern uint16 v_40742;
extern uint16 v_40744;
extern uint16 v_40750, v_40752, v_40754, v_40756, v_40758, v_4075C, v_4075E, v_40760, v_40762, v_40764;
extern uint16 v_40768;
extern uint16 v_4076A;
extern uint16 v_407E8;
extern uint16 dist_min; /* 430069: 0x407EC */
extern uint16 v_407EE;
extern uint16 v_407F0;
extern uint16 v_407F4[];
extern uint16 v_40826;
extern uint16 v_4082E;
extern uint16 v_40832;
extern uint16 v_40838, v_4083A;
extern uint16 v_40834;
extern uint16 v_40836;
extern uint16 v_4083E;
extern uint16 v_40840;
extern uint16 v_40846;
extern uint16 v_40848;
extern uint16 v_40854;
extern uint16 isapwm_at; /* 430069: 0x4085A */
extern uint16 v_4085E;
extern uint16 isapwm_vo_add; /* 430069: 0x40860 */
extern uint16 v_40864;
extern uint16 isapwm;          /* 430069: 0x40866 */
extern uint16 isapwm_acin;     /* 430069: 0x40868 */
extern uint16 isapwm_dri;      /* 430069: 0x4086A */
extern uint16 isapwm_dri_acin; /* 430069: 0x4086C */
extern uint16 v_40870;
extern uint16 acin_n_sp_is;        /* 430069: 0x40876 */
extern uint16 isapwm_dri_lgrd_dec; /* 430069: 0x4087A */
extern uint16 isapwm_dri_lgrd_inc; /* 430069: 0x4087C */
extern uint16 isapwm_tia_fac;      /* 430069: 0x4087E */
extern uint16 v_40880;
extern uint16 v_40886;
extern sint16 v_4088A;
extern uint16 v_4088E;
extern uint16 v_40890;
extern uint16 v_40892;
extern uint16 v_4089A;
extern uint16 isapwm_tps; /* 430069: 0x408A0 */
extern uint16 v_408A2, v_408A4, v_408A6, v_408AC, v_408AE, v_408BA, v_408BC, v_408BE;
extern uint16 v_408C0, v_408CE, v_408D2, v_408D6, v_408D8, v_408DA;
extern sint16 v_408C2, v_408C4, v_408DC;
extern uint16 v_408E2;
extern uint16 v_408E6;
extern uint16 v_408E8;
extern uint16 dri_acin_n_sp_is;       /* 430069: 0x408EA */
extern uint16 dri_n_sp_add_heat;      /* 430069: 0x408EC */
extern uint16 dri_acin_n_sp_add_heat; /* 430069: 0x408EE */
extern uint16 dri_n_sp_is;            /* 430069: 0x408F0 */
extern uint16 n_sp_add_heat;          /* 430069: 0x408F2 */
extern uint16 acin_n_sp_add_heat;     /* 430069: 0x408F4 */
extern uint16 n_sp_is;                /* 430069: 0x408F6 */
extern uint16 v_408F8;
extern uint16 v_408FA;
extern uint16 v_4090C;
extern uint16 v_40926;
extern uint16 v_40948;
extern uint16 v_4094A;
extern uint16 v_40C04;
extern uint16 v_40C06;
extern uint16 vo; /* 430069: 0x40C08 */
extern uint16 v_40C1A;
extern uint16 v_40C1C;
extern uint16 v_40C1E;
extern uint16 v_40C20;
extern uint16 v_40C22;
extern uint16 v_40C28;
extern uint16 maf_int_dly_puc_max; /* 430069: 0x40C2C */
extern uint16 maf_int_puc;         /* 430069: 0x40C2E */
extern uint16 v_40C30;
extern uint16 v_40C32;
extern uint16 v_40C34;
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
extern uint16 v_40C60;
extern uint16 v_40C66, v_40C7E;
extern uint16 v_40CA8, v_40CBA, v_40CBC;
extern uint16 v_40D60;
extern uint16 v_40D92, v_40D94;
extern uint16 v_40DC0, v_40DC2, v_40DC4, v_40DC6;
extern uint16 v_40DEC;
extern uint16 v_40E16, v_40E28, v_40E2A;
extern uint16 v_40ECE, v_40F00;
extern uint16 v_40F02;
extern uint16 v_40F18, v_40F2E, v_40F30, v_40F32, v_40F34;
extern uint16 v_40F4E, v_40F54, v_40F56, v_40F6E, v_40F70, v_40F72, v_40F74, v_40F76, v_40F78;
extern uint16 v_40F7A, v_40F7C, v_40F86, v_40F88, v_40F8A, v_40F8C, v_40F8E, v_40F90, v_40F92, v_40F94;
extern uint16 v_40FAE, v_40FB0, v_40FB2, v_40FB4, v_40FB6, v_40FB8, v_40FBA, v_40FBC, v_40FC6, v_40FC8;
extern uint16 v_40FCA;
extern uint16 v_40FCC;
extern uint16 v_40FCE;
extern uint16 v_40FD0;
extern uint16 v_40FD2;
extern uint16 v_40FD4;
extern uint16 map_calc; /* 430069: 0x40FD6 */
extern uint16 v_40FDC;
extern uint16 v_40FDE;
extern uint16 v_40FE0;
extern uint16 v_40FE2, v_40FEA, v_40FEC, v_40FEE, v_40FF8, v_40FFC, v_41008, v_4100A, v_4100C;
extern uint16 v_4100E, v_41010, v_41012, v_41014, v_41016, v_41030, v_41032, v_41034, v_41036, v_41038;
extern uint16 v_4103A, v_4103C, v_4103E, v_41040, v_41042, v_41044, v_41046, v_410E2, v_410E4, v_410E8;
extern uint16 v_410EA, v_410EC, v_410EE, v_410F0, v_410F2, v_41100, v_41102, v_41104, v_41106, v_41108;
extern uint16 v_4110E, v_41110, v_41118, v_4111A, v_4111E, v_4112E, v_41138, v_4113A, v_4113C, v_4113E;
extern uint16 v_41140;
extern uint16 wheel_grd_mmv_thd_rr; /* 430069: 0x41142 */
extern uint16 v_41144;
extern uint16 v_41146;
extern uint16 v_41148;
extern uint16 v_4114A;
extern uint16 v_4114C;
extern uint16 v_4114E;
extern uint16 v_41150;
extern uint16 v_41152;
extern uint16 t_wait_diag_sa; /* 430069: 0x41154 */
extern uint16 v_41156;
extern uint16 v_41158;
extern uint16 v_tco_b; /* 430069: 0x4115C; name inferred */
extern uint16 v_tco;   /* 430069: 0x4115E */
extern uint16 v_41162;
extern uint16 v_41164;
extern uint16 v_41166;
extern uint16 v_41168;
extern uint16 ti_slow_wf_thd_min; /* 430069: 0x4116A */
extern uint16 ti_fast_wf_thd_min; /* 430069: 0x4116C */
extern uint16 v_4116E;
extern uint16 v_41170;
extern uint16 v_41172;
extern uint16 v_41174;
extern uint16 v_41176;
extern uint16 v_41178;
extern uint16 v_4117A;
extern uint16 v_4117C;
extern uint16 v_4117E;
extern uint16 v_41186;
extern uint16 v_41188;
extern uint16 v_4118A;
extern uint16 v_4118C;
extern uint16 v_4118E;
extern uint16 ti_lgrd_ast; /* 430069: 0x41194 */
extern uint16 v_41196;
extern uint16 v_41198;
extern uint16 v_4119A;
extern uint16 v_4119C;
extern uint16 v_4119E, v_411A0, v_411BA, v_411BC, v_411BE, v_411C2, v_411CA, v_411CC;
extern volatile uint16 v_411C0;
extern uint16 v_411CE, v_411D0, v_411D2, v_4126A, v_41282, v_412B2, v_41372, v_4137E, v_413DE, v_413EA;
extern uint16 v_41942, v_4195A, v_41966, v_41972, v_41AEC, v_41AF2, v_41AFC;
extern uint16 v_41B04, v_41B06, v_41B08, v_41B0C, v_41B0E, v_41B10, v_41B12, v_41B14, v_41B18;
extern uint16 v_41B1A, v_41B1C, v_41B1E, v_41B20, v_41B22, v_41B24, v_41B26, v_41B28, v_41B2A, v_41B2C;
extern uint16 v_41B2E, v_41B30, v_41B32, v_41B34, v_41B36, v_41B38, v_41B3A, v_41B3C, v_41B3E, v_41B40;
extern uint16 v_41B42, v_41B44, v_41B46, v_41B48, v_41B4A, v_41B4C, v_41B4E, v_41B56, v_41B5A, v_41B5E;
extern uint16 v_41B60, v_41B64, v_41B66, v_41B68, v_41B6A, v_41B6C, v_41B6E, v_41B70, v_41B72, v_41B78;
extern uint16 v_41FE0, v_41FE2, v_41FE4, v_41FE6, v_41FE8, v_41FEA, v_41FEC, v_41FF0, v_41FF2, v_41FF4;
extern uint16 v_41FF6, v_41FFA, v_41FFC, v_4287A, v_4287C, v_4287E, v_428AC, v_428BC, v_428BE, v_428F0;
extern uint16 x37_E51A, x_E044, x_E046, x_E06E, x_E070, x_E072, x_E074, x_E082, x_E084, x_E08E;
extern uint16 x_E090, x_E09A, x_E0A6, x_E0AA, x_E0B4, x_E0B6, x_E0B8, x_E0BA, x_E0E6, x_E0E8;
extern uint16 x_E0F6, x_E0F8, x_E104, x_E10E, x_E112, x_E114, x_E116;
extern uint16 x_E118, x_E11C, x_E11E, x_E126, x_E128, x_E12A, x_E12C, x_E12E, x_E134, x_E136;
extern uint16 x_E138, x_E13C, x_E13E, x_E14A, x_E152, x_E154;
extern uint16 x_E160, x_E16A, x_E16E, x_E188, x_E18A, x_E18C;
extern uint16 x_E18E, x_E1AC, x_E1AE, x_E1B0, x_E1B2, x_E1B6, x_E1B8, x_E1BA, x_E1BE, x_E1D6;
extern uint16 x_E1D8[2];
extern uint16 x_E1DC[2];
extern uint16 x_E1E2;
extern uint16 fac_thd_er; /* 430069: 0xE1EE */
extern uint16 x_E1F2;
extern uint16 x_E1F4;
extern uint16 x_E1F6;
extern uint16 x_E1F8;
extern uint16 x_E1FA;
extern uint16 x_E1FC;
extern uint16 x_E1FE, x_E200, x_E202, x_E204, x_E206, x_E208, x_E20A, x_E20C, x_E210, x_E212;
extern uint16 x_E214, x_E216, x_E218, x_E21A[], x_E236, x_E238, x_E23A, x_E23C, x_E23E, x_E240;
extern uint16 x_E25A, x_E26A, x_E26C, x_E26E, x_E284, x_E286, x_E288, x_E28A, x_E28C, x_E28E;
extern uint16 x_E290;
extern uint16 x_E292;
extern uint16 x_E294;
extern uint16 x_E296;
extern uint16 x_E298;
extern uint16 x_E29A;
extern uint16 x_E29C;
extern uint16 t_ast; /* 430069: 0xE29E */
extern uint16 x_E2A0;
extern uint16 x_E2A2;
extern uint16 x_E2A4, x_E2AC, x_E2AE, x_E2B0, x_E2B4;
extern uint16 x_E2C6, x_E2CE, x_E2E4, x_E2E6, x_E2E8, x_E2EA, x_E2FC;
extern uint16 x_E2FE;
extern uint16 x_E302;
extern uint16 x_E306;
extern uint16 x_E314;
extern uint16 nr_ip_maf; /* 430069: 0xE31C */
extern uint16 x_E31E;
extern uint16 maf_kgh; /* 430069: 0xE324 */
extern uint16 x_E326;
extern uint16 maf; /* 430069: 0xE33A */
extern uint16 x_E35A;
extern uint16 x_E360;
extern uint16 x_E364;
extern uint16 x_E366;
extern uint16 x_E368;
extern uint16 x_E36A;
extern uint16 x_E36C;
extern uint16 x_E36E;
extern uint16 x_E370, x_E372, x_E380, x_E382, x_E38A, x_E38E, x_E394;
extern uint16 x_E396, x_E398, x_E39A, x_E39C, x_E3A0, x_E3A6, x_E3A8, x_E3AA, x_E3AC, x_E3AE, x_E3D4;
extern uint16 x_E3B2;
extern uint16 x_E3B4;
extern uint16 x_E3B8;
extern uint16 x_E3BA;
extern uint16 x_E3BE;
extern uint16 x_E3C0;
extern uint16 x_E3C4;
extern uint16 t_ch_ti; /* 430069: 0xE3C6; name inferred */
extern uint16 x_E3C8;
extern uint16 x_E3CC;
extern uint16 t_iga_ch; /* 430069: 0xE3CE; name inferred */
extern uint16 x_E3D0;
extern uint16 x_E3D2;
extern uint16 t_ch_2; /* 430069: 0xE3D6; name inferred */
extern uint16 x_E3D8;
extern uint16 x_E3DA;
extern uint16 x_E3DC;
extern uint16 x_E3DE;
extern uint16 x_E3E0;
extern uint16 t_sav_on; /* 430069: 0xE3E6 */
extern uint16 x_E3EA;
extern uint16 x_E3EE;
extern uint16 t_max_diag_sap; /* 430069: 0xE3F0 */
extern uint16 t_max_diag_sav; /* 430069: 0xE3F2 */
extern uint16 x_E3F4;
extern uint16 x_E3F6;
extern uint16 x_E3F8;
extern uint16 x_E3FC;
extern uint16 x_E3FE;
extern uint16 x_E400, x_E402, x_E408, x_E40A, x_E40E, x_E410, x_E412, x_E414, x_E416, x_E418, x_E404;
extern uint16 x_E41A, x_E41C, x_E41E, x_E420, x_E422, x_E424, x_E428, x_E42A, x_E42C, x_E432;
extern uint16 x_E434, x_E46E, x_E470, x_E472, x_E474, x_E476, x_E478, x_E47A, x_E47C, x_E47E;
extern uint16 x_E48A, x_E48C, x_E48E, x_E490, x_E492, x_E494, x_E4A2, x_E4A4, x_E4A6, x_E4A8;
extern uint16 x_E4B6, x_E4B8, x_E4BA, x_E4BC, x_E51A, x_E520, x_E522, x_E524, x_E526;
extern uint16 x_E52A;
extern uint16 x_E52C;
extern uint16 x_E52E;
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
extern uint16 x_E56A;
extern uint16 x_E56C;
extern uint16 x_E574, x_E576, x_E578, x_E59C, x_E5AE, x_E5E6, x_E5EC[], x_E628, x_E62A, x_E62C;
extern uint16 x_E62E, x_E630, x_E632, x_E638, x_E63A, x_E63C, x_E63E, x_E644, x_E646, x_E648;
extern uint16 x_E654[15], x_E67A, x_E688, x_E7FC, x_E7FE, x_EF10[56];
extern uint32 i_F63E, i_F642, i_F646, v_4084E, v_408FC, v_40DAC, v_40F1A, v_41AEE;
extern uint32 x_E2DC, x_E2E0, x_E2EC, x_E42E, x_E44E, x_E452, x_E456, x_E512;
extern uint32 x_E562, x_E566, x_E672, x_E676, x_E680, x_E684;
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
extern uint8 i_FB43, i_FB44, i_FB45, i_FB4E, i_FB4F, i_FB50;
extern uint8 i_FB56, i_FB57, i_FB58, i_FB5B, i_FB5F, i_FB60, i_FB63, i_FB64, i_FB65;
extern uint8 i_FB66;
extern uint8 i_FB69;
extern uint8 i_FB6B;
extern uint8 knk_ret; /* 430069: 0xFB6E */
extern uint8 i_FB6F;
extern uint8 i_FB72[8];
extern uint8 i_FB7A[8];
extern uint8 i_FB9B, i_FB9C, i_FB9D, i_FC1C;
extern uint8 i_FB96;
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
extern uint8 i_FBDB, i_FBDD, i_FBDE, i_FBE1, i_FBE6, i_FBEF, i_FBF0, i_FBF7, i_FBF8, i_FBF9;
extern uint8 i_FBFA, i_FBFB, i_FBFC, i_FBFD, i_FBFE, i_FBFF, i_FC00, i_FC01, i_FC02, i_FC03;
extern uint8 i_FC04, i_FC05, i_FC06, i_FC07, i_FC08, i_FC09, i_FC0A, i_FC0B, i_FC0C, i_FC10;
extern uint8 i_FC11, i_FC13, i_FC14, i_FC15, i_FC16, i_FC17, i_FC18, i_FC1D, i_FC1E, i_FC1F;
extern uint8 i_FC22, i_FC23, i_FC24, i_FC25, i_FC26, i_FC39, i_FC3A, i_FC3B, i_FC3C, i_FC3D;
extern uint8 i_FC3E, i_FC3F[6], i_FC45[6], i_FC4C, i_FCA4[], i_FCB4;
extern uint8 i_FCC4, i_FCC5, i_FCC6, v37_40425, v37_40426, v37_4045B, v_40000, v_40001, v_40002, v_40003;
extern uint8 v_4000D, v_4000E, v_40017, v_40018, v_4001B, v_4001C, v_4001D, v_4001E, v_4001F;
extern uint8 v_40024, v_40027, v_40028, v_40029, v_4002A, v_4002C, v_4002D, v_4002E, v_4002F;
extern uint8 v_40030, v_40031, v_40032, v_40033, v_40034, v_40035, v_4003C, v_4003D, v_4003E;
extern uint8 v_4003F, v_40040, v_40041, v_40042, v_40043, v_40044, v_40045, v_40046, v_40047, v_40048;
extern uint8 v_40049;
extern uint8 v_4004A;
extern uint8 v_4004B;
extern uint8 v_40052;
extern uint8 v_40053;
extern uint8 v_40054;
extern uint8 v_40055;
extern uint8 v_40056;
extern uint8 n_32; /* 430069: 0x4007F */
extern uint8 v_40080;
extern sint8 v_40083;
extern uint8 v_40081, v_40085, v_40086, v_4008E;
extern uint8 v_4008F;
extern uint8 v_40091;
extern uint8 v_40092;
extern uint8 v_40093;
extern uint8 v_40094;
extern uint8 v_40095;
extern uint8 temp_fac_wall_down; /* 430069: 0x400A9 */
extern uint8 temp_fac_wall_up;   /* 430069: 0x400AA */
extern uint8 temp_fac_ex_down;   /* 430069: 0x400AB */
extern uint8 temp_fac_ex_up;     /* 430069: 0x400AC */
extern uint8 v_400AD, v_400B5, v_400B8, v_400B9, v_400BA, v_400BB, v_400BC, v_400BD, v_400C1;
extern uint8 v_400C5, v_400C8, v_400CA, v_400CB, v_400CC, v_400CD, v_400CE, v_400CF, v_400D0, v_400D1, v_400D2;
extern uint8 v_400D3, v_400D4, v_400D5, v_400D6, v_400D7, v_400D8, v_400DD, v_400E1;
extern sint8 v_400DC;
extern sint8 v_400DE, v_400DF;   /* cam setpoint offsets, used signed */
extern uint8 v_400E2, v_400E3, v_400E4, v_400E5, v_400E6, v_400E7, v_400E8, v_400E9, v_400EA, v_400EB;
extern uint8 v_400ED, v_400EE, v_400EF, v_400F0, v_400F1, v_400F2, v_400F3, v_400F4, v_400F5;
extern uint8 v_400F9, v_400FD, v_400FF, v_40111, v_40117, v_4011C, v_4011E;
extern uint8 v_4011F;
extern uint8 v_40120;
extern uint8 ecfpwm_igk_off; /* 430069: 0x40121 */
extern uint8 v_40123;
extern uint8 v_4012A;
extern uint8 fac_ramp_cp; /* 430069: 0x4012B */
extern uint8 v_4012C;
extern uint8 v_4012D;
extern uint8 v_40130, v_40131, v_40132, v_40133, v_40134, v_40135, v_40136;
extern uint8 v_40139, v_4013A, v_4013B, v_4013C, v_40150, v_40151, v_40152, v_40153, v_40154, v_40155;
extern uint8 v_40156, v_40157, v_40158, v_40159, v_4015F, v_40160, v_40161, v_40163, v_40164;
extern uint8 v_40165, v_40170, v_40172, v_40173, v_40174, v_40175, v_40179;
extern uint8 v_4016F, v_40142, v_40143;
extern uint8 v_4017A, v_4017F, v_40187, v_40188, v_40189, v_40192;
extern uint8 v_40193;
extern uint8 v_40197;
extern uint8 v_40198;
extern uint8 v_40199;
extern uint8 v_401A1;
extern uint8 v_401A2;
extern uint8 v_401A3;
extern uint8 v_401A4;
extern uint8 n_max_tol_st;    /* 430069: 0x401A5 */
extern uint8 n_min_accin_puc; /* 430069: 0x401A6 */
extern uint8 n_min_puc;       /* 430069: 0x401A7 */
extern uint8 v_401A8;
extern uint8 v_401A9;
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
extern uint8 v_401C0;
extern uint8 fac_tia_tco; /* 430069: 0x401C2 */
extern uint8 igab_adc;    /* 430069: 0x401C3 */
extern uint8 v_401C4;
extern uint8 v_401C7;
extern uint8 v_401C9;
extern uint8 v_401CB;
extern uint8 v_401CF;
extern uint8 v_401D1;
extern uint8 v_401D2;
extern uint8 iga_tco_st; /* 430069: 0x401D6 */
extern uint8 v_401D8;
extern uint8 v_401DB;
extern uint8 v_401DC;
extern uint8 iga_fac_is; /* 430069: 0x401DE */
extern uint8 v_401E0;
extern uint8 v_401E1;
extern uint8 v_401E2;
extern uint8 v_401E3;
extern uint8 v_401E7;
extern uint8 v_401E8;
extern uint8 isapwm_tco_fac_is; /* 430069: 0x401EA */
extern uint8 n_dif_spi;         /* 430069: 0x401ED */
extern uint8 v_401EE;
extern uint8 v_401F1;
extern uint8 v_401F9;
extern uint8 v_401F7, v_401FA[6], v_40200[6], v_4020A, v_4020B;
extern sint8 v_40206, v_40207, v_40208, v_40209;   /* cam setpoint factors, stored as value - 0x80 */
extern uint8 tmag;           /* 430069: 0x4020E */
extern uint8 fac_ivvtpwm_vb; /* 430069: 0x4020F */
extern uint8 v_4021F;
extern uint8 v_40220;
extern uint8 v_403A3;
extern uint8 v_403A4;
extern uint8 v_403A5;
extern uint8 v_403A6;
extern uint8 v_403A7;
extern uint8 v_403A8[12];
extern uint8 v_403B4, v_403B7, v_403B8, v_403B9[6], v_403C3[6], v_403D0, v_403D1, v_403D3, v_403D4;
extern uint8 v_403D5, v_403DA, v_403DB, v_403DD, v_403DE, v_403DF, v_403E0, v_403E1, v_403E2;
extern uint8 v_403E3;
extern uint8 v_403E4;
extern uint8 fac_lam_pu;  /* 430069: 0x403E5 */
extern uint8 lam_tco_min; /* 430069: 0x403E6 */
extern uint8 t_max_ls;    /* 430069: 0x403E7 */
extern uint8 v_403E9;
extern uint8 v_403ED;
extern uint8 v_403EE;
extern uint8 v_403EF;
extern uint8 v_403F0, v_403F1, v_403F5, v_403F6, v_403F8, v_403F9, v_403FA, v_403FB, v_403FC;
extern uint8 v_403FD;
extern uint8 maf_tco_cor; /* 430069: 0x40403 */
extern uint8 maf_add_cor; /* 430069: 0x40407 */
extern uint8 v_40408;
extern uint8 v_4040B;
extern uint8 v_40419;
extern uint8 v_4041A;
extern uint8 v_4041B;
extern uint8 v_4041C;
extern uint8 v_4041D;
extern uint8 v_40420;
extern uint8 v_40421;
extern uint8 v_40422;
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
extern uint8 v_40430;
extern uint8 fac_ron_ad_max; /* 430069: 0x40431 */
extern uint8 tco;            /* 430069: 0x40433 */
extern uint8 v_40434;
extern uint8 fac_tia_tco_is;  /* 430069: 0x40435 */
extern uint8 fac_toil_facron; /* 430069: 0x40436 */
extern uint8 iga_tco_is;      /* 430069: 0x40437 */
extern uint8 fac_knks_thd;    /* 430069: 0x40438 */
extern uint8 tco_raw;         /* 430069: 0x40439 */
extern uint8 v_4043A;
extern uint8 v_4043C;
extern uint8 v_4043D;
extern uint8 v_4043E;
extern uint8 v_4043F;
extern uint8 v_40440;
extern uint8 v_40441;
extern uint8 v_40442;
extern uint8 v_40443, v_40445, v_40446, v_40447, v_40448, v_40449, v_4044A, v_4044B, v_4044C, v_4044D;
extern uint8 v_4044F;
extern uint8 tco_st; /* 430069: 0x40450 */
extern uint8 v_40451;
extern uint8 v_40452;
extern uint8 v_40453;
extern uint8 v_toil; /* 430069: 0x40455 */
extern uint8 v_40456;
extern uint8 tco_raw_mon; /* 430069: 0x40457 */
extern uint8 v_tia;       /* 430069: 0x40458 */
extern uint8 fac_tco_tqi; /* 430069: 0x40459 */
extern uint8 v_4045A;
extern uint8 v_4045B;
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
extern uint8 v_4046B;
extern uint8 v_4046C, v_4046D, v_4046E, v_4046F, v_40470, v_40472;
extern uint8 v_4047A;
extern uint8 v_4047D;
extern uint8 vs; /* 430069: 0x4047F */
extern uint8 v_40480;
extern uint8 v_40481;
extern uint8 v_40492;
extern uint8 v_40494;
extern uint8 v_40498;
extern uint8 v_40493;
extern uint8 v_4049C;
extern uint8 v_4049D, v_4049F, v_404A0, v_404A1, v_404A2, v_404A3, v_404A4, v_404A5, v_404A7;
extern uint8 v_404A8, v_404A9, v_404AA, v_404AB, v_404AC, v_404AD, v_404AE, v_404AF, v_404B0, v_404B1;
extern uint8 v_404B2, v_404B3, v_404B4, v_404B8, v_404B9, v_404BA, v_404BB, v_404BC, v_404BD, v_404BE;
extern sint8 v_404C1;          /* a copy of v_40101 (tam_v404c1_latch) */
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
extern uint8 v_4083D, v_40849, v_40852, v_40863, v_40883, v_40889, v_4088D, v_40895, v_40951;
extern uint8 v_40ABF;
extern uint8 v_40C0B, v_40C0D, v_40C65;
extern union w16b v_40C2A;   /* EOL sequence (lam_postcat_v403da_fsm): maf_kgh / 4 accumulated per step; DS2 sends both bytes */
extern uint8 v_40DAB, v_40DB0;
extern uint8 v_40DB1, v_40DB2, v_40DB3;
extern uint8 v_40F1E, v_40F1F, v_40F20;
extern uint8 v_40F21, v_40F51, v_40F52, v_40F53;
extern uint8 v_40F59, v_40F5B, v_40F5D, v_40F5F, v_40F61, v_40F63, v_40F65, v_40F67, v_40F69, v_40F6B;
extern uint8 v_40F6C, v_40F6D, v_40F7F, v_40F81, v_40F83, v_40F84, v_40F85, v_40FA7, v_40FA9, v_40FAB;
extern uint8 v_40FAC, v_40FAD, v_40FBF, v_40FC1, v_40FC3, v_40FC4, v_40FC5, v_41048, v_41049, v_4104A;
extern uint8 v_4104B;
extern uint8 ff_tco_raw; /* 430069: 0x4104C */
extern uint8 ff_tia;     /* 430069: 0x4104D */
extern uint8 v_4104E;
extern uint8 v_41050;
extern uint8 v_410D7;
extern uint8 v_410D8;
extern uint8 v_410D9;
extern uint8 v_410DB;
extern uint8 v_410DC, v_410DD, v_410DE, v_410DF, v_411C5, v_411E6[], v_411F0;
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
extern uint8 x_E1E5;
extern uint8 x_E1E6;
extern uint8 x_E1E7;
extern uint8 x_E1E9;
extern uint8 x_E1EA;
extern uint8 x_E1EB;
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
extern uint8 x_E349;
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
extern uint8 x_E7E9, x_E7EB, x_E7EC, x_E7ED, x_E7EE, x_EE10[];
extern volatile bit b_FD0A_12, b_FD0A_5, b_FD0A_6, b_FD0A_7, b_FD0C_1, b_FD0C_2, b_FF6E_7, b_FF92_6, b_FF92_7, b_FFB0_13;
extern volatile sint16 v_40958;
extern volatile uint16 i_FDE6, v_404C2, v_404F4, v_404F8, v_406AC, v_406AE, x_E5A6;
extern volatile uint8 i_FBDC, i_FBF2, i_FBF5, v_40005, v_40007, v_40008, v_4000F, v_40010;
extern volatile uint8 v_40011, v_40012, v_40013, v_40014, v_40036, v_4003B, v_40037, v_4004C, v_4004D, v_4004F, v_40050;
extern volatile uint8 v_40059, v_4005A, v_4005B, v_4005C, v_4005D, v_4005E, v_40079, v_4007A, v_4007B, v_4007C;
extern volatile uint8 v_4007D, v_4007E, v_400AF, v_400B0, v_400B1, v_400B2, v_400B3, v_400B4, x_E612;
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
extern uint16 ti_lam_1; /* 430069: 0x40C72 */
extern uint16 ti_lam_2; /* 430069: 0x40DE0 */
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
extern const sint8 c_70E2F, c_70E3B;
extern const uint16 c_6C6A8[6], c_6CA86, c_6CA88, c_6CA8A, c_6CA8C, c_6CA8E, c_70750, c_70752;
extern const uint16 c_708BE, c_708CC, c_7090C, c_70946, c_709B0, w_70888, w_7093E, w_70940;
extern const uint8 c_6D60E[], c_6D7B0[], c_6D7C6[], c_6D9EC[], c_6DA02[], c_6DA5A[], c_6DD9E[], c_6DDB4[];
extern const uint8 c_6DDCA[], c_6DDE0[], c_6E5D2[], c_6FFB0, c_70A80, c_70A93, c_70B0A, c_70B1A;
extern const uint8 c_70B1B, c_70BFD, c_70C01, c_70C1C, c_70C38, c_70C91, c_70CA3, c_70CD2;
extern const uint8 c_70CEC, c_70CFF, c_70D26, c_70D54, c_70D91, c_70DB3, c_70DCB, c_70DD5;
extern const uint8 c_70E0E, y_70B35, y_70B36, y_70B70, y_70CA0, y_70CED;
extern huge_uint16 * const fc_00250;
extern sint16 v_s16_40CBE, v_s16_40E2C, x_E110;
extern sint32 x_s32_E37C;
extern sint8 v_400E0, v_4020C, v_s8_40101, v_s8_4020A, v_s8_4020B;
extern uint16 CC18_FE64, CCM6_FF26, e_F164, fv_80000, i_F8DC, i_FDB0, i_u16_FDA0, v_404E6;
extern uint16 v_404E8, v_404EA, v_404EC, v_404EE, v_4050A, v_40532, v_405BA, v_405BE;
extern uint16 v_406A0, v_406A2, v_406A4, v_406A6, v_406A8, v_406B0, v_406B2, v_406B4;
extern uint16 v_406FE, v_4070A, v_4070C, v_40720, v_4075A, v_40766, v_407EA;
extern sint16 v_40856;
extern uint16 v_40878, v_40882, v_40888, v_4088C, v_40894, v_40904, v_40906, v_40908;
extern uint16 v_4090A, v_40C0A, v_40C0C, v_40C24, v_40C26, v_40C6A, v_40C6E, v_40C70;
extern uint16 v_40DA6, v_40DA8, v_40DC8, v_40DCA, v_40DD8, v_40DDC, v_40DDE, v_40F14;
extern uint16 v_40F16, v_40F36, v_40F38, v_40F58, v_40F5A, v_40F5C, v_40F5E, v_40F60;
extern uint16 v_40F62, v_40F64, v_40F96, v_40F98, v_40F9A, v_40F9C, v_40F9E, v_40FA0;
extern uint16 v_40FA2, v_40FA4, v_40FFA, v_41006, v_4102E, v_41AF4, v_41AF6, v_41AF8;
extern uint16 v_41AFA, v_428C0[], w_4050C, w_4050E, w_40514, w_40516, w_40534, w_40536;
extern uint16 w_4053C, w_4053E, w_40C20, w_40C22, w_40C24, w_40C26, w_40C6A, w_40DD8;
extern uint16 x_E02A, x_E02E, x_E030, x_E032, x_E036, x_E038, x_E03A, x_E03C;
extern uint16 x_E03E, x_E040, x_E042, x_E05C, x_E062, x_E06A, x_E092, x_E094;
extern uint16 x_E0A2, x_E0AE, x_E0B2, x_E0BC, x_E13A, x_E140, x_E14C, x_E172;
extern uint16 x_E174, x_E176, x_E178, x_E1D4, x_E1E0, x_E20E, x_E2FA, x_E300;
extern uint16 x_E348, x_E34C, x_E3CA, x_E3E4, x_E3FA, x_E4C0[], x_E53E, x_E586;
extern uint16 x_E626, x_EFC8, x_u16_E378;
extern uint32 x_u32_E582, xl_E378;
extern uint8 T4CON_FF44, T4IC_FF64, e_F160, e_F16C, e_F184, eb_F162, eb_F168, fv_41CE8;
extern uint8 i_F6CF, i_F7CD, i_FB55, i_FB5A, i_FB5C, i_FB5D, i_FB5E, i_FB67;
extern uint8 i_FBB1[], i_FBE0, i_FBEB, i_FBEC, i_FC19, i_FC1A, i_FC1B, i_u8_arr_FBAB[6];
extern uint8 v_400FB, v_400FC, v_40100, v_40107, v_4010A, v_40110, v_40118, v_40119;
extern uint8 v_4011A, v_4011B, v_4011D, v_40121, v_40180, v_401AA, v_401AC, v_401AD;
extern uint8 v_401AE, v_401C1, v_401CA, v_401EB, v_4020E, v_4021D, v_4021E, v_403EA;
extern uint8 v_403F3, v_403F4, v_403FE, v_403FF, v_40400, v_40401, v_4040D, v_4042F;
extern uint8 v_4047F, v_406AD, v_40847, v_4086F, v_40972, v_40AE0, v_40C1B, v_40D0F;
extern uint8 v_40D12, v_40D25, v_40D28, v_40E7D, v_40E80, v_40E93, v_40E96, v_41052[];
extern uint8 v_41056[], v_41076[], v_4107A[], v_4109A[], v_4109E[], v_410BE[], v_410C2[], v_410D6;
extern uint8 v_414FF, v_41523, v_4155C, v_41B74, v_41B84, v_41B85, v_41B86, v_41B87;
extern uint8 v_41B88, v_41B89, v_41B8A, v_41B8B, v_41B8C, v_u8_40824, v_u8_4288A, v_u8_arr_40C6A[];
extern uint8 v_u8_arr_40DD8[], v_u8_arr_41B74[], v_u8_arr_4200B[], vb_40C0A, vb_40C0C, x_E003, x_E004, x_E007;
extern uint8 x_E008, x_E009, x_E00A, x_E1A3, x_E1A4, x_E1A5, x_E1A8, x_E305;
extern uint8 x_E319, x_E34B, x_E34D, x_E600, x_u8_EF00, xb_E2D6, xb_E2F4, y_403DB;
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
extern const uint16 c37_708F0, c_700C8, c_70914;
extern const uint8 c_6DC12[], c_6FE80[7], c_70B1C, c_70C51, c_70CAE;
extern huge_uint8 *i_hp_F906;
extern uint16 i_FDDC, iw_F906, iw_F908, v_404C8, v_40FD6, v_411C6, x37_E19C, x_E05A;
extern uint16 x_E0E4, x_E15E, x_E1A6, x_E29E, x_E2F6, x_E324, x_E328, x_E32A;
extern uint16 x_E32C, x_E334, x_E336, x_E33A, x_E652, x_E68A;
extern uint32 vl_404C6;
extern uint8 fv_41CEA, i_F752, i_F753, i_F754, i_F78C, i_F78D, i_F78E, i_F907;
extern uint8 i_F908, i_F909, i_FCB5, i_FCB6, v_40019, v_4007F, v_40096, v_4016E;
extern uint8 v_40171, v_401B3, v_40404, v_40405, v_40409, v_4040A, v_40425, v_40432;
extern uint8 v_40433, v_40450, x_E00D, x_E00E, x_E010, x_E011, x_E012, x_E014;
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
extern const uint16 c_700CC;
extern const uint8 c_70B2B;
extern const uint8 c_70C2C;
extern const uint8 c_70C2D;
extern const uint8 c_70D8B;
extern const uint8 c_70D8F;
extern const uint8 c_70D90;
extern const uint16 c_isapwm_accin_max_ad_is; /* 430069: 0x706CA */
extern const uint16 c_isapwm_accin_min_ad_is; /* 430069: 0x70E4C */
extern const uint16 c_isapwm_ad_max_is; /* 430069: 0x706CE */
extern const uint16 c_isapwm_min_ad_is; /* 430069: 0x70E5C */
extern const uint8 c_tco_accin_ad_min_is; /* 430069: 0x70CD4 */
extern const uint8 c_tco_ad_min_is; /* 430069: 0x70CD6 */
extern uint16 e_F052;
extern uint16 i_FD94;
extern uint16 i_FD98;
extern volatile uint16 s_FE30;
extern volatile uint16 s_FE32;
extern uint8 v_40009;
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
