/* MS43 main foreground scheduler loop (task_dispatcher_loop; 430069: 0x60090, 430037: 0x54E44).
 *
 * Driven by the base tick flag b_FD84_9: services software timers (fast, 10 ms,
 * 100 ms, 1 s) calling their ROM callback tables, feeds the watchdog, enqueues
 * periodic tasks into the three priority rings (task_q_hi_buf high, task_q_med_buf mid,
 * task_q_lo_buf low), dispatches bit-mask immediate events (i_FDEE -> c_6E4BE) and
 * ring-queued tasks (-> c_6E3BE), and runs the idle counter/hook rom_crc_report.
 */
#include "ms43.h"
#include "globals.h"

typedef void (*sched_fn_t)(void);

#define ENQ_HI(code) { task_q_hi_buf[task_q_hi_wr] = (code); task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F; if (task_q_hi_wr == task_q_hi_rd) { flag_task_q_hi_ovf = 1; task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F; } }
#define ENQ_MID(code) { task_q_med_buf[task_q_med_wr] = (code); task_q_med_wr = (task_q_med_wr + 1) & 0x1F; if (task_q_med_wr == task_q_med_rd) { flag_task_q_med_ovf = 1; task_q_med_rd = (task_q_med_rd + 1) & 0x1F; } }
#define ENQ_LO(code) { task_q_lo_buf[task_q_lo_wr] = (code); task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F; if (task_q_lo_wr == task_q_lo_rd) { flag_task_q_lo_ovf = 1; task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F; } }

#if SW_GEN < 430055
extern uint8 c37_70A48;
#endif

/* x_E7DD and x_E378 are shared across task/ISR boundaries, matching stock's fresh reloads */
extern volatile uint8 x_E7DD;
extern volatile uint16 x_E378;
extern uint16 cat_diag_sf_1; /* 430069: 0x40C94 */
extern uint16 cat_diag_sf_2; /* 430069: 0x40E02 */
extern uint16 v_40C68, v_411C8;
extern uint16 x_u16_arr_E39A[2], x_E39E[0x13], x_u16_arr_E3C4[0x26], x_u16_arr_E410[0x13];
extern uint16 x_E5EA, x_E5FE, i_FDEE;
extern uint16 sched_idle_count; /* 430069: 0xE64E */
extern uint16 sched_idle_scaled_neg; /* 430069: 0xE650 */
extern sched_fn_t c_6E286[], c_6E28E[], c_6E2DA[], c_6E372[], c_6E3BE[], c_6E4BE[];

extern void cal_blk_chk_bank0(void), cal_blk_chk_bank1(void), cal_blk_chk_next_slot(void), rom_crc_report(void);
extern void iga_puc_limit(void), immo_main(void), immo_run_check(void), is_ad_tps_cond(void);
extern void task_ring_push_2e(void), can_ch6_pend_set(void), can_tx_service_poll(void);
extern uint8 can_ch_tx_service(uint16);
extern void adc_mux_sample_update(void), lam_adc_channels_sample(void);
extern sint16 f_5135C(uint16, uint16);

void task_dispatcher_loop(void) /* 430069: 0x60090; name inferred */
{
    uint16 n;
    uint8 i;

    while (1) {
        if (b_FD84_9) {
            b_FD84_9 = 0;
            b_FD78_5 = 1;
            ENQ_HI(TASKQ_CODE_33);
            if (b_FD34_9) {
                if (b_FD34_0)
                    immo_main();
                adc_mux_sample_update();
            }
            for (i = 0; i < 2; i++) {
                n = x_u16_arr_E39A[i];
                if (n != 0) {
                    if (--n == 0) {
                        x_u16_arr_E39A[i] = n;
                        c_6E286[i]();
                    } else {
                        x_u16_arr_E39A[i] = n;
                    }
                }
            }
            sched_div_10ms--;
            if (sched_div_10ms == 0) {
                sched_div_10ms = 2;
                main_loop_tick++;
                WDTCON_FFAE = 0xEA01;
                _srvwdt();
                b_FD84_4 = 1;
                ENQ_HI(9);
#if SW_GEN >= 430055
                if (predrive_delay_timer == 0) {
                    if (err_code_mu_mu != 4) {
                        x_E7DD = vb_adc_raw;
                        x_E7DE = igk_adc_raw;
                    }
                    ENQ_HI(0x24);
                    ENQ_MID(0x26);
                    ENQ_HI(0x25);
                } else {
                    predrive_delay_timer--;
                    if ((uint8)b_FDDA_6 != 1 || predrive_delay_timer == 0)
                        predrive_delay_timer = 0;
                }
#else
                ENQ_HI(0x24);
                ENQ_MID(0x26);
                ENQ_HI(0x25);
#endif
                ENQ_HI(TASKQ_CODE_35);
                ENQ_MID(TASKQ_CODE_32);
                ENQ_HI(TASKQ_CODE_34);
                ENQ_MID(TASKQ_CODE_2D);
                if (b_FD34_9) {
                    if (b_FD6E_1)
                        cal_blk_chk_bank0();
                    else if (b_FD1C_5)
                        can_ch6_pend_set();
                    ENQ_MID(5);
                    ENQ_HI(0x19);
                    ENQ_MID(TASKQ_CODE_36);
                    is_ad_tps_cond();
                    lam_adc_channels_sample();
                    ENQ_MID(10);
                    ENQ_MID(0x1C);
                    if ((cat_diag_sf_1 & cat_diag_sf_2 & 0x0608) != 0x0608 &&
                        (eol_test_mode == 2 || v_40C68 == EOL_REC_8DD8))
                        ENQ_MID(0x28);
                    ENQ_MID(0x29);
                    task_ring_push_2e();
                    if (!b_FD7A_5) {
                        if (b_FD6E_1)
                            cal_blk_chk_next_slot();
                        else if (b_FD1C_5) {
                            can_ch_tx_service(fv_41CEA);
                            fv_41CEA = (uint8)((uint16)(++fv_41CEA) % 6);
                        }
                    }
                    ENQ_MID(0x1B);
                    iga_puc_limit();
                    if (!b_FD96_10 && (main_loop_tick & 1) == 1)
                        ENQ_LO(TASKQ_CODE_30);
                    if (b_FD80_12) {
                        b_FD80_12 = 0;
                        x_E3BA = x_E5FE;
                    }
                }
                if (!b_FD6E_1 && b_FD1C_5)
                    ENQ_HI(TASKQ_CODE_37);
                for (i = 0; i < 0x13; i++) {
                    n = x_E39E[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_E39E[i] = n;
                            c_6E28E[i]();
                        } else {
                            x_E39E[i] = n;
                        }
                    }
                }
            }
            sched_div_100ms--;
            if (sched_div_100ms == 0) {
                sched_div_100ms = 0x14;
                sched_idle_scaled_neg = -f_5135C(sched_idle_count, 0x4D32);
                sched_idle_count = 0;
                if (b_FD34_9) {
                    if (b_FD6E_1)
                        cal_blk_chk_bank1();
                    else if (b_FD1C_5)
                        can_tx_service_poll();
                    if (!b_FD2C_7 && !b_FD2C_8 && t_ast < 0xFFFF)
                        t_ast++;
                    ENQ_LO(2);
                    ENQ_LO(6);
                    ENQ_LO(11);
                    ENQ_LO(0x1D);
                    ENQ_LO(0x1F);
#if SW_GEN < 430055
                    if (c37_70A48 == 2 && !b37_FD4A_8 && b37_FD4A_12)
                        ENQ_MID(0x2A);
#endif
                    immo_run_check();
                }
                for (i = 0; i < MAIN_LOOP_COUNT_26; i++) {
                    n = x_u16_arr_E3C4[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_u16_arr_E3C4[i] = n;
                            c_6E2DA[i]();
                        } else {
                            x_u16_arr_E3C4[i] = n;
                        }
                    }
                }
            }
            sched_div_1s--;
            if (sched_div_1s == 0) {
                sched_div_1s = 0x00C8;
                if (b_FD34_9) {
                    ENQ_LO(7);
                    ENQ_LO(8);
                    x_E378 = x_E5EA;
                    vs_mes = (uint16)(x_E378 - v_411C8) >> 2;
                    v_411C8 = x_E378;
                    if ((cat_diag_sf_1 & cat_diag_sf_2 & 0x0200) == 0)
                        ENQ_LO(0x27);
                    ENQ_LO(0x1A);
                    ENQ_LO(0x1E);
                }
                for (i = 0; i < MAIN_LOOP_COUNT_13; i++) {
                    n = x_u16_arr_E410[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_u16_arr_E410[i] = n;
                            c_6E372[i]();
                        } else {
                            x_u16_arr_E410[i] = n;
                        }
                    }
                }
            }
        }
        while (i_FDEE != 0) {
            n = _prior(i_FDEE);
            i_FDEE &= _ror(0x7FFF, n);
            c_6E4BE[n]();
        }
        i = task_q_hi_rd;
        if (i != task_q_hi_wr) {
            task_q_hi_rd = (1 + i) & 0x1F;
            c_6E3BE[task_q_hi_buf[i]]();
        } else if ((i = task_q_med_rd) != task_q_med_wr) {
            task_q_med_rd = (1 + i) & 0x1F;
            c_6E3BE[task_q_med_buf[i]]();
        } else if ((i = task_q_lo_rd) != task_q_lo_wr) {
            task_q_lo_rd = (1 + i) & 0x1F;
            c_6E3BE[task_q_lo_buf[i]]();
        } else {
            sched_idle_count++;
            rom_crc_report();
        }
    }
}
