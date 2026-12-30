# MS43 firmware architecture

See [MS43 firmware](ms43.md) for setup and build commands.

Overview of the firmware as reconstructed in this repository, for all seven versions:
**430037**, **430055**, **430056**, **430064**, **430066**, **430069** (default build), and **430070**. Names are the
names used in the sources; 430069 addresses are in parentheses.
*(inferred)* marks a conclusion that was not read directly from the code.

## 1. Hardware and build facts

| Item | Value |
|---|---|
| CPU | Infineon C167-class (C166 core): CAPCOM1/2, GPT1/GPT2, ADC, ASC0, SSC, CAN, PWM |
| Flash | 512 KiB external flash (AM29F400BB), image `0x00000-0x7FFFF` |
| Original compiler | Likely TASKING C166 "classic", small memory model (parameters in R12-R15, `bit` results in PSW.6) |
| Calls | Almost all calls are far (`calls seg:off` / `rets`) |
| Hand-written assembly | Math and runtime library, CRC helpers, flash copy, DS2 fault memory reply, fault-list delete, immobilizer code step, PWM period/duty write (`src/ms43/asm/`) |
| Boot assembly | Vectors, reset/trap stubs, flash routines, loader module header and entry (`src/ms43/boot/asm/`) |

Assembly files are extracted locally from your MS43 stock dump by `make ms43-extract`.

## 2. Memory map

### 2.1 Flash image

The flash has three parts ([ms4x.net, Memory Layout](https://www.ms4x.net/index.php?title=Siemens_MS43#Memory_Layout)):

| Range | Part | Sources |
|---|---|---|
| `0x00000-0x0FFFF` | Boot loader and identification | `src/ms43/boot`, `link/boot.ld` |
| `0x10000-0x6FFFF` | Program | `src/ms43`, `link/ms43<version>.ld` |
| `0x70000-0x7FFFF` | Calibration | `cal/layout`, `tools/ms43cal.py` |

The boot sector is the same across the versions except for three loader routines
(`SW_BOOT_GEN`). Everything except erased flash and the reserved per-ECU
area is built from source.

| Range | Content |
|---|---|
| `0x00000-0x001FF` | Vector table: one `jmps` per slot. Reset goes to `boot_reset` (`0x02D06`); NMI, stack overflow/underflow and class-B traps go to `boot_trap` (`0x03054`); other slots jump to the redirect table at `0x6EE00 + 4*slot` (§4.2) |
| `0x00200-0x002C7` | Boot service table `boot_services`, baud-rate list, flash sectors in erase order |
| `0x00400-0x0308D` | Boot code: DS2 programming services, ASC0, flash erase/write, startup checks, traps. Checked by `boot_crc` (stored at `0x03C24`) |
| `0x03C24-0x03FFF` | Boot ROM check table, boot identification, per-ECU area `ecu_ident` (`0x03C40-0x03FD9`, reserved), part and software numbers |
| `0x04000-0x07FFF`, `0x0C000-0x0FFFF` | Erased |
| `0x08000-0x0BFFF` | Serial loader module (§5), routine table at `0x0BDF8`, module sum at `0x0BFF8` |
| `0x10000-0x6EFFF` | Program: 603 functions in 430037 (639 in 430069), constant tables, far-pointer tables |
| `0x50002-0x51C5x` | Interpolation and saturating-math library (`src/ms43/asm/mathlib_50002.s`) |
| `0x60000-0x609BC` | Task queues and background dispatcher (§4.1) |
| `0x63918-0x6BE82` | Most interrupt service routines (a few more at `0x5FE42-0x5FFEE`) |
| `0x6E0FE-0x6E4F0` | Far-pointer tables, including task table `fp_6E3BE` (50 entries) and event table `fp_6E4BE` (5) |
| `0x6EE00-0x6EFFF` | Interrupt redirect table (unused slots jump to themselves) |
| `0x6FDAE-0x6FFFF` | Trailer: `mon_sum`, ROM-check range tables, `prog_crc`, ident strings, marker `90 48 24 42` |
| `0x70000-0x7EFFF` | Calibration (60 KiB, DPP0 page `0x1C`), see §7 |
| `0x7F000-0x7FFFF` | Tail sector for persistent RAM blocks, written by `flash_tail_save` (`0x63234`) and restored by `flash_tail_restore` (`0x63050`); marker `42 24 48 90` at `0x7FFF0`. Stock images hold `0xFF` here |

In stock 430069 images, `0x00000-0x6FFFF` is identical across files; only the
calibration differs.

### 2.2 RAM and data page pointers

TASKING small model:

| DPP | Value | Near range maps to |
|---|---|---|
| DPP0 | `0x1C` | Calibration page `0x70000-0x73FFF` |
| DPP1 | `0x3B` | Flash `0x6C000-0x6FFFF` (constant window) |
| DPP2 | `0x10` | External RAM `0x40000-0x43FFF` |
| DPP3 | `3` | System page `0xC000-0xFFFF` (XRAM, CAN, IRAM, SFRs) |

Far data uses `EXTP #page`. The interpolation library saves DPP0 on entry and
restores `DPP0 = 0x1C` before returning.

| Region | Address | Prefix | Use |
|---|---|---|---|
| External RAM | `0x40000-0x4FFFF` | `v_4xxxx` | Most state: filtered sensors, adaptation copies, fault table `v_411DA`, EEPROM record images, DS2/OBD buffers |
| XRAM | `0xE000-0xE7FF` | `x_Exxx` | Fast state (`n_engine`, `maf_flow`, `eng_load`, `throttle_pos`); loader runs downloaded blocks from `0xE000` |
| CAN module | `0xEF00-0xEFFF` | `CAN_*` | Message objects |
| IRAM | `0xF600-0xFCFF` | `i_Fxxx` | Register banks, task queues, DS2 telegram, ROM-check state, knock values |
| Bit RAM | `0xFD00-0xFDFF` | `b_FDxx_n` | Status and condition bits |
| SFR/ESFR | `0xF000-0xF1FF`, `0xFE00-0xFFFF` | names in `c167.h` | Peripherals |

Per-bank values are stored as two copies of one block: `BANK_B(k)` /
`struct bank_b` (copy 2 at +0x16E) and the VANOS pair `BANK_A(k)`
(`src/ms43/bankst.h`).

## 3. Naming conventions

**Address symbols** (used for unnamed objects):

| Symbol | Meaning |
|---|---|
| `f_XXXXX`, `n_XXXXX` | Program function, boot function |
| `v_`, `x_`, `i_` | RAM by address |
| `b_WWWW_n` | Bit n of bit-RAM word WWWW |
| `c_7XXXX`, `fl_`, `fc_` | Calibration by flash address |
| `d_`, `fp_`, `wt_`, `l_` | Data objects and labels |
| `f37_`, `v37_`, `b37_`, `c37_` | 430037-only objects |
| `m_<addr>` | Members of per-bank structs |

**Names.** A named function or global carries its 430069 address in a comment,
e.g. `void maf_diag(void) /* 430069: 0x3B518 */`. Names inferred from usage are
marked `name inferred`.

**Calibration names** follow the Siemens/MS4x style: `c_` scalar,
`ip_<out>__<in1>__<in2>` map, `id_<out>__<in>` curve, `ldp_`/`ldpm_` axis arrays.
Common abbreviations: `n` engine speed, `tco` coolant, `tia` intake air,
`toil` oil, `tam` ambient, `vs` vehicle speed, `maf` air mass, `tps`/`pvs`
throttle/pedal, `iga` ignition angle, `ti` injection time, `lam` lambda,
`knk` knock, `isa` idle actuator, `ivvt` VANOS, `cp` canister purge,
`dmtl` tank leak pump, `sa` secondary air, `ls`/`lsh` lambda sensor (heater),
`ecf` cooling fan, `ch` catalyst heating, `vb` battery, `amp` ambient pressure.

**Function names** use `<subsystem>_<role>`, e.g. `ee_load_*`/`ee_store_*`
(EEPROM), `ds2_*` (diagnostic jobs), `obd_*` (SAE J1979), `fmon_*`/`fmem_*`
(fault monitor and memory), `tab_*` (table lookup), `*_sat` (saturating math).

## 4. Scheduling: tasks and interrupts

### 4.1 Background dispatcher and task queues

- Three 32-entry ring buffers in IRAM hold task numbers, one per priority:
  queue 0 at `0xFC54`, queue 1 at `0xFC74`, queue 2 at `0xFC94`.
  `task_queue_hi_push`, `task_queue_mid_push` and `task_queue_lo_push`
  (`0x60000`/`0x60030`/`0x60060`) add a task; on overflow the oldest entry is
  dropped and `b_FD84_6/7/8` is set.
- `task_dispatcher_loop` (`0x60090`, `src/ms43/main_loop.c`) queues tasks for
  pending request bits, then runs the queues in priority order. It calls each
  entry of the 50-entry task table `fp_6E3BE` through `call_far_indirect`
  (`0x3FBAE`). A pending-event word at `0xFDEE` selects entries of `fp_6E4BE`.
  Each pass ends with one slice of the ROM self-test.
- Named tasks include `map_sched_rr` (`0x433D8`), `ivvt_pwm_vb_cor`,
  `tipr_calc`, `filter_first_order` and `asc0_rx_restart`. Most task bodies
  are unnamed.
- Which interrupt or timer schedules which task (e.g. 10 ms, 100 ms) is not identified.
- 430037 has the same structure at shifted RAM addresses *(inferred)*.

### 4.2 Interrupts

- The vector table at `0x0000` is in the boot sector. Every slot except reset
  jumps to `0x6EE00 + 4*slot`, the redirect table owned by the program.
  Slots `0x10-0x1F` (CAPCOM CC0-CC15: crank/cam capture, injection and ignition
  compares) all have handlers. Unused slots jump to themselves.
- Peripheral setup: `port_init`, `timer_irq_init`, the CAPCOM setup functions in
  `hw_init.c`, `pwm_init`, `ssc_init`, `asc0_init`, `can_init`,
  `t4_start`/`t4_stop`, `adc_stop`.
- Loader module interrupts: `boot_asc0_rx_isr` (`0x08074`), `boot_cc13_isr`
  (`0x08040`), `loader_t6_isr` (`0x080C8`) and three software-reset trap stubs
  (`0x080D4`, `0x080DE`, `0x080E8`).

## 5. Boot loader (0x08000-0x0BFFF)

A serial loader on ASC0. Reset (`boot_reset`) enters it when `loader_request`
(`0x0BFFC`) holds the tag `A55A C956`. Sources: `src/ms43/boot/*.c` and
`src/ms43/boot/asm/loader*.asm`.

1. `boot_loader_main` (`0x081F6`) initializes, runs `boot_run_blocks` once,
   then loops: receive a frame, run the requested block if the frame is good,
   append the checksum and send the reply.
2. `boot_rx_frame` (`0x0826E`) receives a length-prefixed frame with an
   inter-byte timeout. Returns `0xA0` ok, `0xB2` checksum error, `0xB3` too
   short, `0xB4` overrun, `0xB5` timeout.
3. `boot_tx_frame` (`0x081D4`) reads back each transmitted byte, so the line
   echoes *(single-wire bus, inferred)*.
4. `boot_run_blocks` (`0x08302`) finds `(id, block)` in `loader_block_table`
   (`0x0BDF8`), copies the routine to XRAM `0xE000`, checks its XOR word sum
   (error `0xB6`) and calls it. Running flash routines from RAM avoids executing
   from the flash being erased *(inferred)*.
5. Program-side flash access goes through the boot routine pointer `fc_0020C`
   after the unlock bytes `53 AC CA 35` are stored in `i_F8FA-i_F8FD`;
   `b_FD06_1` reports success. Users:
   - `cal_flash_write` (`0x63104`): copies `0x70000-0x7EFFF` in `0x80`-byte
     chunks, then writes the `0x7FFF0` marker. With `cal_pages_to_ram`
     (`0x62FAE`, hand-written assembly), this looks like a calibration overlay
     and commit mechanism *(inferred)*.
   - `flash_tail_save` / `flash_tail_restore`: persistent RAM blocks in the tail sector.
   - `flash_block_scan` (`0x4A3F4`): scans 1 KB flash blocks.
6. DS2 programming entry: `ds2_prog_request` (`0x24A22`, sub-code `0xFC`)
   checks the session, calls `periph_reinit` (`0x6387A`) and jumps to the boot
   routine `fc_00200`. `sw_reset_counted` (`0x61192`) stores a reset marker and
   executes `SRST`, at most 7 times.

## 6. Subsystems

### 6.1 Calibration access and math library

Table descriptors are far pointers to a byte count, the breakpoints, and the
values. A lookup is an axis call followed by a read.
(`src/ms43/calapi.h`, `src/ms43/asm/mathlib_50002.s`)

| Role | Byte input | Word input |
|---|---|---|
| x axis | `tab_axis_x_u8` (`0x50060`) | `tab_axis_x_u16` (`0x50114`) |
| y axis | `tab_axis_y_u8` (`0x50002`) | `tab_axis_y_u16` (`0x500B6`) |
| Axis, no interpolation | `tab_axis_x_u8_idx`, `tab_axis_y_u8_idx` | `tab_axis_x_u16_idx`, `tab_axis_y_u16_idx` |
| Curve read | `tab_curve_u8`, `tab_curve_u8_idx` | `tab_curve_u16`, `tab_curve_u16_idx` |
| Map read (bilinear) | `tab_map_u8`, `tab_map_u8_idx` | `tab_map_u16`, `tab_map_u16_idx` |
| Near-descriptor curve | | `tab_curve_near_u16` (`0x50D96`) |

**Descriptor family:** one call per lookup; r12 points to a 12-byte descriptor
(values, x axis, y axis). Names are `tab_dmap_<x><y>_<values>` and
`tab_dcurve_<x>_<values>`, where `b`/`w` is a byte/word axis, e.g.
`tab_dmap_ww_u16`, `tab_dcurve_b_u8`.

**Arithmetic helpers** (hand-written assembly):

- Add/subtract: `add_*_sat`, `sub_*_sat`, `absdiff_*`, `abs_s16`
- Limits: `clamp_u16`, `clamp_s16`, `limit_s16_signed`, `slew_*`, `sat_*`, `argmax_u16`
- Interpolation: `lerp_u16`, `lerp_s16`, `lerp_*_q16`, `lerp_u8_q5`
- Multiply: `mul_*_shrN_sat`, `mul_*_q15_sat`, `mulfrac_*`, `mul_*_sat`
- Divide: `div_frac_*_sat`, `div_*_sat`, `muldiv_*`, `divmod_u32_u16`
- 32-bit shifts: `shl_u32`, `shr_u32`, `ashr_s32`, `shr_u32_u16_sat`, `shl1_s16_sat`

**Runtime library** (TASKING style): `rt_lmul` (`0x3FBC2`), `rt_ldivu`,
`rt_ldivu_long`, `rt_ldivs` (`0x3FBE2`), `rt_lload_far` (`0x3FBB4`),
`call_far_indirect` (`0x3FBAE`).

### 6.2 Fuel: mixture control and adaptation

- Functional monitoring: `func_mon_run` (`0x53234`) runs `iga_ch_mon`,
  `amt_ctr_mon`, `tqi_mon`, `pvs_ratio_mon`, `cru_mon`.
- Closed-loop lambda per bank: `lam_1/2`, `lam_limit` (`0x5ABE8`),
  `lam_ctl_limit` (`0x5C182`), `lam_ctl_init` (`0x59422`).
- Mixture adaptation: additive `ti_ad_add_update` (`0x5A982`), multiplicative
  `ti_ad_fac_update` (`0x5AAEC`); stored by `ee_load_ti_ad`/`ee_store_ti_ad`.
- Warm-up and start: `warmup_enrich` (`0x2A1F2`), `tipr_calc`, fuel-cut
  pattern `fcut_pattern` (`0x5844A`).
- Load: `eng_load_calc` (`0x3B4B2`) from `maf_flow` and `n_engine`.

### 6.3 Ignition and knock

- Base ignition `iga_base` (`0x2D4A6`); post-start `iga_puc_limit`,
  `iga_puc_deacc`; catalyst heating `iga_tco_ch`, `ch_time_calc`.
- Knock: per-cylinder retard `knk_ret`, octane adaptation `knk_ron_ad`
  (`0x35B78`), stored by `ee_load_knk_ad`/`ee_store_knk_ad`.

### 6.4 Air path: throttle, idle, VANOS, speed

- Throttle adaptation `tps_ad_main` (`0x19A86`) with `tps_ad_cond`; results in
  EEPROM via `ee_load_tps_ad_bol`/`ee_store_tps_ad_bol`.
- Idle: `isa_ad_update`, `isa_tco_cor`, `isapwm_tps_cor`, `isa_diag`.
- VANOS: `ivvt_pwm_vb_cor`, initial cam positions `c_cam_ini_in/ex`.
- Limits: `n_max_limit` (`0x39F78`), `vs_filter`, `rough_road_detect`.

### 6.5 Emission subsystems

- Canister purge: `cppwm_calc` (`0x20070`), `cp_fac_ramp`, `cp_lam_cor`, `cp_diag`.
- Tank leak diagnosis (DM-TL): `dmtl_main` (`0x46F40`, the largest function),
  `dmtl_es_time_check`, `dmtl_timeout`, `dmtl_eol_cp_test`.
- Secondary air: `sa_diag` (`0x3DEB6`), `sa_diag_timers`, `sa_valve_on_timer`.
- Lambda sensors: `lsh_diag` (`0x37B40`), `vls_diag` (`0x1E80C`).
- Exhaust temperature model: `teg_dew_model` (`0x189F4`), `teg_adc_convert`.
- Fan after-run: `ecf_afterrun` (`0x49BEE`).

### 6.6 Sensor plausibility

`tco_plaus_diag` (`0x42B2C`), `tco_raw_diag`, `tia_plaus_diag` (`0x4278A`),
`toil_diag`, `maf_diag` (`0x3B518`), `pvs_diag` (`0x135EC`), `pvs_bls_plaus`,
`amb_press_read`, `temp_adc_sample`. Each converts the ADC value through its
sensor curve and reports through the fault monitor.

### 6.7 Fault monitor and fault memory

- Fault table `FMON(n)` = `v_411DA[n]`: one 12-byte `struct fmon` per fault
  (flags, debounce, count, age, environment, status).
- Reporting: `fmon_report` (`0x2B46E`) and variants; `fmon_confirm`
  (`0x2B19A`) captures the freeze frame with `fmon_capture_env` (`0x41010`).
- Fault words and macros: `FLT_SET`/`FLT_CLR` (`src/ms43/faults.h`),
  `FLT_REPORT` (`src/ms43/fltrep.h`).
- EEPROM fault memory: `fmem_ee_restore` (`0x400D0`), `fmem_ee_save`
  (`0x40412`), `fmem_clear` (`0x40DAC`), `fmem_heal` (`0x412AC`).
- Clearing: `dtc_clear_all` (`0x41D76`), `fmon_reset_all` (`0x1FE9A`),
  `fault_rec_startup_clear` (`0x41ABE`).

### 6.8 Diagnostic communication

- **DS2:** telegram `DS2_REPLY` at `0xF74D`. Reply helpers
  `ds2_reply_ack/busy/rejected/param_err/nak`. Jobs include `ds2_read_values`
  (`0x25C1E`), `ds2_read_fault_status`, read/write/reset adaptations,
  read/write memory, `ds2_actuator_control` (`0x27006`), `ds2_crc_status`,
  `ds2_read_fault_memory` (`0x1FD16`, assembly), `ds2_put_addr24`,
  `ds2_ident_reply`, `ds2_prog_request`.
- **OBD-II (SAE J1979):** `obd_service_dispatch` (`0x14324`),
  `obd_pid01_monitor_status` (`0x14C58`), `obd_dtc_count` (`0x14220`).
  Constants in `src/ms43/obd.h`.
- **Session state machine:** `diag_session_fsm` (`0x6258C`), `sess_tx_hold`,
  `sess_tx_stop`, `sess_idle`. The bus protocol is not identified (`src/ms43/sess.h`).
- **CAN:** `can_init` (`0x61ECA`), `can_busoff_check`, `can_obj_config`,
  `can_request`, `can_obj_load` (`0x62034`), `can_reinit`, and
  `msg_service_fsm` (`0x61C5E`). The CAN message set is not decoded.

### 6.9 EEPROM

- External Microwire (93Cxx) serial EEPROM driven by an interrupt-level state
  machine. Commands: `ee_cmd_read` `0x1800|a`, `ee_cmd_write` `0x1400|a`,
  `ee_cmd_ewen` `0x1300`, `ee_cmd_ewds` `0x1000`.
- Blocks: `ee_read_block` (`0x3D7B0`), `ee_write_block` (`0x3D918`).
- Records (`src/ms43/eeslot.h`): `EE_LOAD`/`EE_LOAD_CHK` and `EE_STORE`, with
  CRC from `crc16_far` (`0x49CF8`). Records with known content are named after
  it (`ti_ad`, `knk_ad`, `tps_ad_bol`, ...); others after their slot.

### 6.10 Immobilizer (EWS)

`immo_main` (`0x2DD6C`) handles immobilizer state, with calibration
`c_*_imob` and faults FLT_083/084. `immo_ee_read` and `immo_ee_write_a/b`
access its EEPROM data; 32-bit words are stored as three copies (plain, partly
complemented, fully complemented) and checked the same way. `immo_run_check`
triggers the EEPROM update after the engine runs above 1500 rpm for 51 calls.
The EWS exchange protocol is not decoded.

### 6.11 Self tests

- `rom_crc_check` (`0x63354`) runs in slices from the background loop over
  boot, program and calibration. `rom_crc_report` (`0x23F00`) sets
  `CRC_ERR_BOOT/PROG/CAL` (`src/ms43/crcchk.h`). The CRC is
  `crc16_table_update` (`0x63642`).
- Check values: `boot_crc` `0x03C24`, `prog_crc` `0x6FDE0`, code monitor sum
  `0x6FDAE`, calibration CRC16 `0x73FE0`, calibration monitor sum `0x72FFC`.

## 7. Calibration

- Region `0x70000-0x7EFFF`, read through DPP0 or `EXTP`.
- Header at `0x73FE0`: CRC16, range count, ranges. Version ident at `0x70008` and `0x70042`.
- 287 far table descriptors (`src/ms43/calobj.h`) and about 550 scalars use the
  MS4x calibration names; 284 descriptor addresses map between the versions
  (defined per version in `src/ms43/ver/<SW_VERSION>/cal.h`).
- `make ms430069-build` produces the code region and a zero-cal image; `make ms43-merge DONOR=...`
  adds a calibration ([cal/README.md](../cal/README.md)).

## 8. Data flow

```
ADC / capture ISRs -> raw sensor values -> sensor curves -> tco, tia, toil, maf_flow, ...
crank/cam capture  -> n_engine, n_32
                       |
eng_load_calc (maf_flow, n_engine) -> eng_load
                       |
   +-------------------+--------------------+
   |                   |                    |
fuel: ti x warm-up  ignition: iga_base   air: throttle, idle,
x lambda x adapt.   + knock retard       VANOS, purge
   |                   |                    |
   +------ CAPCOM compare outputs (injection, ignition), PWM ------+

diagnosis:   component checks -> fmon_report -> FMON(n) -> fmon_confirm
             -> fault memory (fmem_ee_save) -> OBD / DS2, MIL
persistence: adaptations and counters -> ee_store_* -> ee_write_block -> EEPROM
```

## 9. 430037 vs 430069

| Aspect | 430037 | 430069 |
| --- | --- | --- |
| Source functions (C + assembly) | 1,358 | 1,420 |
| Functions only in this version | 34 (`native_code` in `link/v37-addrs.json`) | 34 |
| Fault numbers | Reordered below 12; 4 lower for 21-74; 6 lower from 83 up | Reference |
| 430069-only faults | none | FLT_007, 009, 036, 037, 092, 093, 157, 161 |
| Intake-air plausibility | Without these | `tia_plaus_diag` reports FLT_009; extra freeze-frame value `ff_tia` |
| Division/interpolation helpers | Truncate | Round to nearest |
| Table library | Older code with `DPP0` loads in about 12 routines | `EXTP` page access |
| Runtime library | Extra older copies with `_v37` suffix (`rtlib37.s`) | One copy of each helper |
| Per-bank RAM blocks | Block A +0x16E, block B +0x15E | Copy 2 at +0x16E |
| RAM layout | Different addresses for many data symbols and bits | Reference |
| Calibration | To `0x7E0CB`, seed `0x3733` | CRC range to `0x7EE17`, seed `0x3936` |
| 430069-only features | none | Cam sync lock, mileage-counter suppression, ambient-pressure reference, ignition-coil voltage check, cruise monitor, extra EEPROM records |

## 10. Unnamed items

- 220 of 645 indexed program functions keep address names. Most are flag,
  state-machine or task bodies with no calibration, logger or protocol reference
  that would show their purpose.
- Status bits `b_*` are unnamed.
- DS2 job and actuator codes `0x81-0xBB` are left numeric.
- Not identified: the EWS protocol, the CAN message set, task timing, and the
  interrupt service routine bodies (`src/ms43/asm/isr_bank_*.s`).
- EEPROM records with unknown content are named by slot (`ee_load_rec_v...`).

## 11. Verify MS43

```bash
make ms430037-build
make SW_VERSION=430037 ms43-link-test
make ms430037-check
make ms430069-check
make ms43-link ms43-link-test ms43-test
```

See [MS43 commands](ms43.md#ms43-commands) for the meaning of each target.
