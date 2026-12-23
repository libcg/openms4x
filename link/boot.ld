# MS43 boot sector, flash 0x00000-0x0FFFF: link order.  Included by link/ms<version>.ld before the program.
# The flash map of the AM29F400BB (https://www.ms4x.net/index.php?title=Siemens_MS43#Memory_Layout): 0x00000-0x0FFFF
# boot loader and identification, 0x10000-0x6FFFF program, 0x70000-0x7FFFF calibration.
# Sources: src/ms43/boot (C) and src/ms43/boot/asm (assembly, tools/ms43_ds.py language); statement reference:
# tools/ms43_ld.py.  `org` starts the next part of the sector at its address; the space before an `org` is erased
# flash (fill).  `reserve` is an area written per ECU: it is never built from this source.

section boot 0x00000 0x10000

# ROM checks of the boot sector (link/ms43.ld fixup boot_crc; loader_sum below)
symbol __boot_start start .vectors
symbol __boot_end end boot_trap -1
symbol __loader_start start loader_header
symbol __loader_end start loader_sum
fixup loader_sum wsum32 store=loader_sum seed=0 ranges=__loader_start:__loader_end ends=excl

# ---- sector 0 (16 KB): vectors, boot services, the DS2 programming boot code, identification
vectors.asm .. .vectors                     # the C167 fetches the reset vector at 0x00000
boot_tables.c .. boot_flash_sectors         # far entry points at 0x00200: the program calls the boot code through them
org 0x00400                                 # boot code (0x002C8-0x003FF erased)
ds2_boot.c boot_asc0_init boot_reply_rejected boot_reply_param_err boot_reply_nak boot_reply_ack boot_reply_busy
ds2_boot.c ds2_svc_security ds2_svc_ident ds2_svc_boot_ident ds2_svc_read_memory ds2_svc_program
ds2_boot.c ds2_svc_flash_status ds2_svc_part_numbers ds2_dispatch
serial.c ds2_request_done asc0_receive ds2_reply_start asc0_transmit ds2_svc_baud_rate asc0_reset
serial.c ds2_reply_addr24 ds2_reply_checksum ds2_reply_zero ds2_reply_word diag_session_start diag_session_tick
flash_rw.c flash_job_start flash_erase_start romchk_step crc16_update flash_write flash_erase
flash.asm .. flash_erase_ram
flash_rw.c flash_write_none flash_erase_none flash_poll_hook boot_service_none
boot_main.c boot_main boot_ret_pad timer1_init
boot_main.asm .. adc_supply_sample
boot_main.c checksum_region boot_compat_check read_triplicate ident_match boot_cal_marker_state boot_prog_marker_state
flash_job.c flash_area_erase flash_job_open flash_job_write flash_job_close flash_job_finish flash_request_check
flash_job.c flash_job_clear flash_erase_sectors page_buf_fill page_buf_flush flash_job_hook_a flash_job_hook_b
flash_job.c flash_job_hook_c flash_job_hook_d ident_block_save ident_block_build flash_job_hook_e flash_job_hook_f
flash_job.c ident_block_address
boot_start.c boot_select
reset.asm .. boot_trap
org 0x03C24                                 # boot ROM check table and identification: read at these addresses by testers and the program
boot_tables.c .. boot_ident
reserve ecu_ident 922                       # 0x03C40-0x03FD9: per-ECU identification, programming history and counters, immobilizer and user information fields; written in production and by each programming run
boot_tables.c .. boot_sw_number                 # ends the 16 KB sector

# ---- sectors 1 and 2 (2 x 8 KB, 0x04000-0x07FFF): erased

# ---- sector 3 (32 KB, 0x08000): the serial loader module
org 0x08000
loader.asm .. loader_services
loader_ssc.c .. sfr_access_map
boot.c boot_cc13_isr boot_asc0_rx_isr
loader_isr.c loader_t6_isr loader_trap_reset loader_trap_reset_b loader_trap_reset_c
loader.asm .. loader_entry
boot.c boot_poll_irqs
boot_rx.c boot_rx_byte
boot.c boot_tx_frame boot_loader_main loader_ret_pad
boot_rx.c boot_rx_frame
boot.c boot_run_blocks
boot_checksum.c boot_frame_cks
boot_rx.c boot_block_sum
loader_ssc.c loader_make_sfr_access loader_ssc_select loader_ssc_transfer
loader_ssc.c loader_ssc_block
loader_blocks.c ldr_asc0_baud_calc run=0xE000
loader_blocks.c ldr_part_number_read ldr_part_number run=0xE000
loader_blocks.c ldr_cc13_pin_toggle ldr_blk6_stop ldr_blk6_isr run=0xE000
loader_blocks.c ldr_p36_pulse_adc_meas ldr_blk10_wait ldr_blk10_adc run=0xE000
loader_blocks.c ldr_pwm3_duty_set run=0xE000
loader_blocks.c ldr_pin_pulse_drive ldr_pwm_stop ldr_pwm_capcom ldr_pwm_pwm ldr_pwm_t3 run=0xE000
loader_blocks.c ldr_dump_list_validate run=0xE000
loader_blocks.c ldr_cc13_pin_seq_play ldr_36_stop ldr_36_isr ldr_36_pin run=0xE000
loader_blocks.c ldr_p74_pulse_word_rx? ldr_pw_edge? run=0xE000
loader_blocks.c ldr_adc_mux_read run=0xE000
loader_blocks.c ldr_adc_chan_read run=0xE000
loader_blocks.c ldr_pin_list_read ldr_pin_list ldr_port_bytes run=0xE000
loader_blocks.c ldr_port_bytes_read ldr_ports run=0xE000
loader_blocks.c ldr_mem_wordsum_verify ldr_sum_74 ldr_addr_74 run=0xE000
loader_blocks.c ldr_mem_crc16_calc ldr_crc_areas ldr_crc_bytes ldr_crc_rx_addr ldr_crc_mem_addr ldr_crc_addr ldr_crc_basis run=0xE000
loader_blocks.c ldr_ram_and_ssc_test ldr_ram_test_all ldr_ram_test ldr_ram_cell_a ldr_ram_cell_b ldr_dev1_test ldr_dev2_test ldr_dev3_test ldr_dev3_read ldr_dev3_write ldr_ram_ranges run=0xE000
loader_blocks.c ldr_ssc_cc13_framed_toggle ldr_77_stop ldr_77_isr ldr_77_xfer ldr_77_weights run=0xE000
loader_blocks.c ldr_ssc_wire_exchange ldr_wire_xfer ldr_wire_reverse ldr_wire_weights run=0xE000
loader_blocks.c ldr_four_pin_pulse_ssc ldr_79_pulse ldr_79_ssc_read ldr_79_ssc_sync run=0xE000
loader_blocks.c ldr_capcom_pulse_meas ldr_cap_measure ldr_cap_ic_hi ldr_cap_modes run=0xE000
loader_blocks.c ldr_ssc_cmd4_exec run=0xE000
loader_blocks.c ldr_ssc_cmd1_exec run=0xE000
loader_blocks.c ldr_ssc_cmd2_exec run=0xE000
loader_blocks.c ldr_ssc_cmd3_exec run=0xE000
loader_blocks.c ldr_ssc_mem_read run=0xE000
loader_blocks.c ldr_can_msg_ram_test ldr_can_ram_test ldr_can_ram_cell ldr_can_ram_expect run=0xE000
loader_blocks.c ldr_can_loopback_test ldr_can_obj_check ldr_can_report ldr_can_patterns run=0xE000
loader_blocks.c ldr_ssc_full_mem_test ldr_ssc_test ldr_ssc_read ldr_ssc_write run=0xE000
loader_blocks.c ldr_ssc_words_write run=0xE000
loader_blocks.c ldr_ssc_words_read run=0xE000
loader_blocks.c ldr_ssc_words_fill run=0xE000
loader_blocks.c ldr_mem_words_write run=0xE000
loader_blocks.c ldr_mem_words_read run=0xE000
loader_blocks.c ldr_flash_sector_erase ldr_115_addr ldr_115_erase_am ldr_115_unlock ldr_115_erase_ifx ldr_115_ifx_cmd ldr_115_ops run=0xE000
loader_blocks.c ldr_flash_ram_server ldr_fl_rx ldr_fl_command ldr_fl_tx ldr_fl_read_words ldr_fl_write_words ldr_fl_read_bytes ldr_fl_erase ldr_fl_program ldr_fl_program_bytes ldr_fl_unlock ldr_fl_wait ldr_fl_crc_table ldr_fl_crc_areas ldr_fl_crc_bytes ldr_fl_area_addr ldr_fl_addr ldr_fl_kind ldr_fl ldr_fl_basis run=0xE000
loader_blocks.c ldr_loader_ram_write run=0xE000
loader_blocks.c ldr_loader_ram_exec ldr_ram_restore ldr_ram_restore_end run=0xE000
loader_blocks.c ldr_flash_program ldr_122_addr ldr_122_prog_am ldr_122_unlock ldr_122_prog_ifx ldr_122_ifx_cmd ldr_122_ops run=0xE000
loader_blocks.c ldr_mem_mode_read ldr_addr_123 run=0xE000
loader_blocks.c ldr_ports_and_ssc_init ldr_ssc_init_a ldr_ssc_init_b ldr_ssc_init_c run=0xE000
org 0x0BDF8                                 # routine table (boot_run_blocks and the module descriptor address it)
boot_tables.c .. loader_block_table_end
org 0x0BFF8                                 # module sum and start request end the module's 16 KB page
boot_tables.c .. loader_request
# 0x0C000-0x0FFFF: erased

section program 0x10000 0x70000
