/* eeprom.c - Microwire EEPROM driver: command routines and block read/write */
#include "ms43.h"
#include "fmemrec.h"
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

extern uint16 i_F9C0;
extern uint16 * x_E356;
extern volatile bit b_FDE8_3, b_FDE8_11;

/* ee_read_block: read a block of EEPROM words into ee_record_scratch (polled), result 0 busy, 1 done, 2 error, 3 not ready */
/* ee_store_all_records (037 0x3F2FE): store every EEPROM record. Mode 4 only reports 1 (never stored, i_FB69 == 0) or 3; the
   other modes store all records and set i_FB69, and the return value is left unset as in stock (the only caller,
   sys_ee_fault_flags_update, passes 6 and ignores it). 037 stores v405a4 in v40f5c's slot and has no v401d8, v404c1 or bfd1c12 store. */
extern void ee_store_ambient_pressure(void), ee_store_knk_ad(void), ee_store_pvs_h_r_flags(void), ee_store_tps_ad_bol(void),
    ee_store_rec_xe2bb(void), ee_store_ti_ad(void), ee_store_dly_ad(void), ee_store_idle_pwm_adaptation(void),
    ee_store_rec_v4046d(void), ee_store_rec_v410da(void), ee_store_rec_v40706(void), ee_store_rec_v40f5c(void),
    ee_store_rec_v400f7(void), ee_store_rec_v406b2(void), ee_store_sa_diag(void), ee_store_rec_v40c0c(void),
    ee_store_fsd_stop_counter(void), ee_store_rec_bfd9c(void), ee_store_rec_xe238(void), ee_store_rec_v40588(void),
    ee_store_rec_v40508(void), ee_store_rec_v405a4(void), ee_store_ds2_command_triplet(void), ee_store_rec_xe092(void),
    ee_store_rec_xe1d4(void), ee_store_rec_xe2a0(void), ee_store_rec_adapt(void), ee_store_rec_v40766(void),
    ee_store_rec_v41fe2(void), ee_store_battery_charge_condition(void), ee_store_rec_v40492(void), ee_store_rec_v40164(void),
    ee_store_fac_gr_mmv_av(void), ee_store_rec_v401d8(void), ee_store_rec_v404c1(void), ee_store_idle_heat_request(void),
    ee_store_fault_store(void), fmem_ee_save(void);
/* Store all adaptation and fault records to EEPROM for given shutdown mode. */
uint8 ee_store_all_records(uint8 mode) /* 430069: 0x3D6EC */
{
    uint8 r;
    if (mode == 4) {
        if (!i_FB69)
            r = 1;
        else
            r = 3;
    } else {
        ee_store_ambient_pressure();
        ee_store_knk_ad();
        ee_store_pvs_h_r_flags();
        ee_store_tps_ad_bol();
        ee_store_rec_xe2bb();
        ee_store_ti_ad();
        ee_store_dly_ad();
        ee_store_idle_pwm_adaptation();
        ee_store_rec_v4046d();
        ee_store_rec_v410da();
        ee_store_rec_v40706();
#if SW_GEN >= 430055
        ee_store_rec_v40f5c();
#else
        ee_store_rec_v405a4();
#endif
        ee_store_rec_v400f7();
        ee_store_rec_v406b2();
        ee_store_sa_diag();
        ee_store_rec_v40c0c();
        ee_store_fsd_stop_counter();
        ee_store_rec_bfd9c();
        ee_store_rec_xe238();
        ee_store_rec_v40588();
        ee_store_rec_v40508();
#if SW_GEN >= 430055
        ee_store_rec_v405a4();
#endif
        ee_store_ds2_command_triplet();
        ee_store_rec_xe092();
        ee_store_rec_xe1d4();
        ee_store_rec_xe2a0();
        ee_store_rec_adapt();
        ee_store_rec_v40766();
        ee_store_rec_v41fe2();
        ee_store_battery_charge_condition();
        ee_store_rec_v40492();
        ee_store_rec_v40164();
        ee_store_fac_gr_mmv_av();
#if SW_GEN >= 430055
        ee_store_rec_v401d8();
#endif
#if SW_GEN >= 430066
        ee_store_rec_v404c1();
#endif
#if SW_GEN >= 430055
        if (c_conf_cru_main_swi)
            ee_store_idle_heat_request();
#endif
        ee_store_fault_store();
        fmem_ee_save();
        i_FB69 = 1;
    }
    return r;
}

uint8 ee_read_block(uint16 a, uint16 n, uint8 poll) /* 430069: 0x3D7B0 */
{
    uint16 res;
    if (i_FB69 == 0)
        i_FB69 = 1;
    if (i_FB69 == 1) {
        if (!b_FD44_13) {
            b_FD44_13 = 1;
            b_FD44_15 = 0;
            b_FD44_14 = 0;
            x_E356 = &ee_record_scratch;
            ee_word_addr = a >> 1;
            x_E35A = add_u16_sat(a >> 1, n >> 1);
            if (poll == 1) {
                while (ee_word_addr <= x_E35A && !b_FD44_15) {
                    ee_cmd_read(ee_word_addr);
                    while (b_FDE8_11)
                        ;
                    if (!b_FDE8_3) {
                        *x_E356++ = x_E62E;
                        ee_word_addr++;
                    } else
                        b_FD44_15 = 1;
                }
                b_FD44_13 = 0;
                if (b_FD44_15)
                    res = 2;
                else
                    res = 1;
            } else {
                ee_read_word();
                if (b_FD44_15) {
                    res = 2;
                    b_FD44_13 = 0;
                } else if (b_FD44_14) {
                    res = 1;
                    b_FD44_13 = 0;
                } else
                    res = 0;
            }
        } else if (b_FD44_15) {
            res = 2;
            b_FD44_13 = 0;
        } else if (b_FD44_14) {
            res = 1;
            b_FD44_13 = 0;
        } else
            res = 0;
        if (res != 0)
            i_FB69 = 0;
    } else
        res = 3;
    return res;
}

void ee_read_word(void) /* 430069: 0x3D88E; name inferred */
{
    uint8 n;
    x_E39A = 1;
    n = 0;
    while (n < 3 && !b_FD44_15 && !b_FD44_14) {
        if (ee_word_addr <= x_E35A) {
            ee_cmd_read(ee_word_addr);
            while (b_FDE8_11)
                ;
            if (!b_FDE8_3) {
                *x_E356++ = x_E62E;
                ee_word_addr++;
                n++;
            } else {
                b_FD44_15 = 1;
                x_E39A = 0;
            }
        } else {
            b_FD44_14 = 1;
            x_E39A = 0;
        }
    }
}

/* ee_event_3e_enqueue (037 f37_3F4E2): queues event code 0x3E/0x3F in the task_q_lo_buf ring (head task_q_lo_wr, tail task_q_lo_rd, flag_task_q_lo_ovf = overrun) */
void ee_event_3e_enqueue(void) /* 430069: 0x3D8E6 */
{
    task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_3E;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

uint8 ee_write_block(uint16 a, uint16 n, uint8 poll) /* 430069: 0x3D918 */
{
    uint8 res;
    if (!b_FD44_13) {
        b_FD44_13 = 1;
        b_FD46_1 = 0;
        b_FD46_2 = 0;
        b_FD46_0 = 0;
        x_E356 = &ee_record_scratch;
        ee_word_addr = a >> 1;
        x_E35A = add_u16_sat(a >> 1, n >> 1);
        ee_cmd_ewen();
        if (poll == 1) {
            res = 1;
            while (b_FDE8_11)
                ;
            while (ee_word_addr < x_E35A) {
                if (!b_FD46_3) {
                    if (ee_word_addr < x_E35A) {
                        ee_cmd_read(ee_word_addr);
                        while (b_FDE8_11)
                            ;
                        if (*x_E356 != x_E62E || b_FDE8_3) {
                            ee_cmd_write(ee_word_addr, *x_E356);
                            b_FD46_3 = 1;
                            i_FC4C = 0;
                            WDTCON_FFAE = 0x9201;
                            _srvwdt();
                        } else {
                            x_E356++;
                            ee_word_addr++;
                        }
                    } else {
                        b_FD44_13 = 0;
                        b_FD46_1 = 0;
                    }
                } else if (i_FC4C > 3) {
                    ee_cmd_read(ee_word_addr);
                    while (b_FDE8_11)
                        ;
                    if (!b_FDE8_3) {
                        if (*x_E356 != x_E62E) {
                            if (!b_FD46_4) {
                                ee_cmd_write(ee_word_addr, *x_E356);
                                i_FC4C = 0;
                                b_FD46_4 = 1;
                            } else {
                                b_FD46_4 = 0;
                                b_FD46_3 = 0;
                                res = 2;
                                x_E356++;
                                ee_word_addr++;
                                sys_ee_fault_flags &= 0x0800;
                                if (sys_ee_fault_flags == 0)
                                    sys_ee_fault_flags |= 0x0040;
                            }
                        } else {
                            b_FD46_4 = 0;
                            b_FD46_3 = 0;
                            x_E356++;
                            ee_word_addr++;
                            sys_ee_fault_flags &= 0xFFBF;
                        }
                    } else if (i_FC4C >= 0x0B) {
                        res = 2;
                        x_E356++;
                        ee_word_addr++;
                        sys_ee_fault_flags &= 0x0800;
                        if (sys_ee_fault_flags == 0)
                            sys_ee_fault_flags |= 0x0040;
                    }
                }
            }
            ee_cmd_ewds();
            while (b_FDE8_11)
                ;
            b_FD44_13 = 0;
            if (res == 1)
                b_FD46_0 = 1;
            fmon_report_ee(0x0040);
            b_FDBA_10 = fmon_fault_active;
            if (FMON(FLT_074).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_074);
        } else {
            x_E39C = 1;
            res = 0;
        }
    } else if (b_FD46_1) {
        res = 2;
        b_FD44_13 = 0;
        sys_ee_fault_flags &= 0x0800;
        if (sys_ee_fault_flags == 0) {
            sys_ee_fault_flags |= 0x0040;
            fmon_report_ee(0x0040);
            b_FDBA_10 = fmon_fault_active;
            if (FMON(FLT_074).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_074);
        }
    } else if (b_FD46_0) {
        res = 1;
        b_FD44_13 = 0;
        sys_ee_fault_flags &= 0xFFBF;
        fmon_report_ee(0x0040);
        b_FDBA_10 = fmon_fault_active;
        if (FMON(FLT_074).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, FLT_074);
    } else
        res = 0;
    return res;
}

/* ee_event_3f_enqueue (037 f37_3F7F6): queues event code 0x3F/0x40 in the task_q_lo_buf ring, as ee_event_3e_enqueue */
void ee_event_3f_enqueue(void) /* 430069: 0x3DBFA */
{
    task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_3F;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

/* Verify n consecutive 16-bit words in p satisfy monotonic step sequence. */
uint8 ee_u16_seq_check(uint16 *p, uint8 n) /* 430069: 0x3DD3C */
{
    uint8 r;
    r = 1;
    while (n != 0) {
        if (p[0] != p[1] - 1 && p[0] != p[2] - 2) {
            if (p[1] == p[2] - 1)
                p[0] = p[1] - 1;
            else
                r = 2;
        }
        p += 3;
        n--;
    }
    return r;
}

/* ee_block_write_step (037 0x3F724): one step of the interrupt-driven block write (x_E39C = 1 while busy): without a write
 * pending (b_FD46_3), read the next word and write it when it differs or the read failed; at the end ewds and
 * b_FD46_1 (error, b_FD46_2) or b_FD46_0. With a write pending, read back: equal ends it, a second mismatch flags
 * b_FD46_2 and moves on, a failed read for 0x0B steps (i_FC4C) ends the block with b_FD46_1. */
void ee_block_write_step(void) /* 430069: 0x3DB28 */
{
    x_E39C = 1;
    if (!b_FD46_3) {
        if (ee_word_addr < x_E35A) {
            ee_cmd_read(ee_word_addr);
            while (b_FDE8_11)
                ;
            if (*x_E356 != x_E62E || b_FDE8_3) {
                ee_cmd_write(ee_word_addr, *x_E356);
                b_FD46_3 = 1;
                i_FC4C = 0;
            } else {
                x_E356++;
                ee_word_addr++;
            }
        } else {
            x_E39C = 0;
            ee_cmd_ewds();
            while (b_FDE8_11)
                ;
            if (b_FD46_2)
                b_FD46_1 = 1;
            else
                b_FD46_0 = 1;
        }
    } else {
        while (b_FDE8_11)
            ;
        ee_cmd_read(ee_word_addr);
        while (b_FDE8_11)
            ;
        if (!b_FDE8_3) {
            if (*x_E356 != x_E62E) {
                if (!b_FD46_4) {
                    ee_cmd_write(ee_word_addr, *x_E356);
                    i_FC4C = 0;
                    b_FD46_4 = 1;
                } else {
                    b_FD46_4 = 0;
                    b_FD46_2 = 1;
                    b_FD46_3 = 0;
                    x_E356++;
                    ee_word_addr++;
                }
            } else {
                b_FD46_4 = 0;
                b_FD46_3 = 0;
                x_E356++;
                ee_word_addr++;
            }
        } else if (i_FC4C >= 0x0B) {
            x_E39C = 0;
            b_FD46_1 = 1;
        }
    }
}

void ee_cmd_write(uint16 a, uint16 b) /* 430069: 0x5F616 */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1400 | a;
    x_E632 = b;
    b_FDE8_3 = 0;
    b_FD82_7 = 1;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_read(uint16 a) /* 430069: 0x5F63A */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1800 | a;
    x_E632 = 0;
    b_FD82_6 = 1;
    b_FD82_7 = 1;
    b_FDE8_3 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_eral: 93C46 ERAL (erase all) command, as ee_cmd_ewen */
void ee_cmd_eral(void) /* 430069: 0x5F660 */
{
    x_E630 = 0x1200;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_wral: 93C46 WRAL (write all) command with the data word b */
void ee_cmd_wral(uint16 b) /* 430069: 0x5F67A */
{
    x_E630 = 0x1100;
    x_E632 = b;
    b_FDE8_3 = 0;
    b_FD82_7 = 1;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_erase: 93C46 ERASE command for word address a (hangs on an address beyond the part, as ee_cmd_write) */
void ee_cmd_erase(uint16 a) /* 430069: 0x5F694 */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1C00 | a;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_ewen(void) /* 430069: 0x5F6B8 */
{
    x_E630 = 0x1300;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_ewds(void) /* 430069: 0x5F6D2 */
{
    x_E630 = 0x1000;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

extern void ee_load_rec_c6ffb2(void), ee_load_fault_store(void), rom_cal_ident_check(void), conf_init(void), ee_load_engine_run_time(void), ee_load_ambient_pressure(void), ee_load_rec_v40c0c(void), ee_load_knk_ad(void), ee_load_pvs_h_r_flags(void), ee_load_tps_ad_bol(void), ee_load_rec_xe2bb(void), ee_load_ti_ad(void), ee_load_dly_ad(void), ee_load_idle_pwm_adaptation(void), ee_load_rec_v4046d(void), ee_load_rec_v410da(void), ee_load_km_ctr(void), km_ctr_supp_check(void), ee_load_er(void), ee_load_fsd_stop_counter(void), ee_load_rpm_limit_counters(void), ee_load_rec_v40588(void), ee_load_rec_v40508(void), ee_load_rec_v405a4(void), ee_load_rec_v41fe2(void), ee_load_ds2_command_triplet(void), ee_load_rec_xe092(void), ee_load_rec_v40492(void), flash_tail_restore_call(void), ee_load_rec_xe1d4(void), ee_load_coding_block(void), ee_load_sa_diag(void), ee_load_rec_v40164(void), ee_load_fac_gr_mmv_av(void), ee_load_rec_v404c1(void), fmem_ee_restore(void), vlim_brake_switch_read(void);

/* ee_startup_restore_all (037 0x2F2EE): start-up restore. Loads the EEPROM records (the full set only when b_FD1A_12
   is set), marks a missing 0xA8 ROM tag in sys_ee_fault_flags, latches the coolant ADC and runs the start checks.
   037 has no n_lim / tam_latched_ee records or km_ctr_supp_check here, and loads v_405A4 earlier. */
void ee_startup_restore_all(void) /* 430069: 0x30418; name inferred */
{
	ee_load_rec_c6ffb2();
	ee_load_fault_store();
	sys_ee_fault_flags &= 0xFFE0;
	sys_ee_fault_flags |= i_F8DC & 0x1F;
	rom_cal_ident_check();
	if (b_FD1A_12) {
		conf_init();
		vanos_ti_as_timer_init();
		ee_load_engine_run_time();
		ee_load_ambient_pressure();
		ee_load_rec_v40c0c();
		ee_load_knk_ad();
		ee_load_pvs_h_r_flags();
		ee_load_tps_ad_bol();
		ee_load_rec_xe2bb();
		ee_load_ti_ad();
		ee_load_dly_ad();
		ee_load_idle_pwm_adaptation();
		ee_load_rec_v4046d();
		ee_load_rec_v410da();
		ee_load_km_ctr();
#if SW_GEN >= 430055
		km_ctr_supp_check();
#endif
		ee_load_er();
		ee_load_fsd_stop_counter();
#if SW_GEN >= 430055
		ee_load_rpm_limit_counters();
#else
		ee_load_rec_v405a4();
#endif
		ee_load_rec_v40588();
		ee_load_rec_v40508();
#if SW_GEN >= 430055
		ee_load_rec_v405a4();
#endif
		ee_load_rec_v41fe2();
		ee_load_ds2_command_triplet();
		ee_load_rec_xe092();
		ee_load_rec_v40492();
		flash_tail_restore_call();
		ee_load_rec_xe1d4();
		ee_load_coding_block();
		ee_load_sa_diag();
		ee_load_rec_v40164();
		ee_load_fac_gr_mmv_av();
#if SW_GEN >= 430066
		ee_load_rec_v404c1();
#endif
		fmem_ee_restore();
	}
	if (c_6FFB0 != 0xA8)
		sys_ee_fault_flags &= 0xFFFE;
	sys_flags_fd9a = 0;
	opst_stop = 1;
	v_tco = adc_v_tco & 0x3FF;
	v_40456 = v_tco >> 2;
	fmon_report_ee(0x3F);
	b_FDBA_10 = fmon_fault_active;
	if (v_4155C & 0x20)
		v_410E8 &= FLT_W410E8_KEEP_MASK;
	rom_crc_status |= 0x1084;
	vlim_brake_switch_read();
	fcut_pattern();
}

uint8 ee_store_critical_recs(uint8 a) /* 430069: 0x3D6B2; name inferred */
{
    uint8 r;
    if (a == 4) {
        if (i_FB69 == 0)
            r = 1;
        else
            r = 3;
    } else {
        ee_store_engine_run_time();
        ee_store_rec_v401df();
        immo_ee_write_a();
        ee_store_rec_xe2dc();
        ee_store_rec_c6ffb2();
        i_FB69 = 1;
    }
    return r;
}
