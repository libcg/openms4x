/* MS43 main foreground scheduler loop (task_dispatcher_loop; 430069: 0x60090, 430037: 0x54E44).
 *
 * Driven by the base tick flag b_FD84_9: services software timers (fast, 10 ms,
 * 100 ms, 1 s) calling their ROM callback tables, feeds the watchdog, enqueues
 * periodic tasks into the three priority rings (task_q_hi_buf high, task_q_med_buf mid,
 * task_q_lo_buf low), dispatches bit-mask immediate events (i_FDEE -> c_6E4BE) and
 * ring-queued tasks (-> c_6E3BE), and runs the idle counter/hook f_23F00.
 */
#include "ms43.h"

typedef void (*sched_fn_t)(void);

#define ENQ_HI(code) { task_q_hi_buf[task_q_hi_wr] = (code); task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F; if (task_q_hi_wr == task_q_hi_rd) { b_FD84_6 = 1; task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F; } }
#define ENQ_MID(code) { task_q_med_buf[task_q_med_wr] = (code); task_q_med_wr = (task_q_med_wr + 1) & 0x1F; if (task_q_med_wr == task_q_med_rd) { b_FD84_7 = 1; task_q_med_rd = (task_q_med_rd + 1) & 0x1F; } }
#define ENQ_LO(code) { task_q_lo_buf[task_q_lo_wr] = (code); task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F; if (task_q_lo_wr == task_q_lo_rd) { b_FD84_8 = 1; task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F; } }

extern bit b_FD1C_5, b_FD2C_7, b_FD2C_8, b_FD34_0, b_FD34_9, b_FD6E_1;
extern bit b_FD78_5, b_FD7A_5, b_FD80_12, b_FD84_4, b_FD84_6, b_FD84_7, b_FD84_8, b_FD84_9;
extern bit b_FD96_10, b_FDDA_6;
#if SW_VERSION == 430037
extern bit b37_FD4A_8, b37_FD4A_12;
extern uint8 c37_70A48;
#endif

extern uint8 vb_adc_raw, igk_adc_raw, task_q_hi_rd, task_q_hi_wr, task_q_med_rd, task_q_med_wr, task_q_lo_rd, task_q_lo_wr;
extern uint8 task_q_hi_buf[32], task_q_med_buf[32], task_q_lo_buf[32], i_FCB5, i_FCB6;
extern uint8 v_40171, eol_test_mode, x_E7DE, x_E7E9, fv_41CEA;
/* x_E7DD and x_E378 are shared across task/ISR boundaries, matching stock's fresh reloads */
extern volatile uint8 x_E7DD;
extern volatile uint16 x_E378;
extern uint16 v_40C68, v_40C94, v_40E02, v_411C6, v_411C8;
extern uint16 x_E29E, main_loop_tick, x_E39A[2], x_E39E[0x13], x_E3BA, x_E3C4[0x26], x_E410[0x13];
extern uint16 x_E5EA, x_E5FE, x_E64E, x_E650, x_E652, i_FDEE;
extern volatile uint16 WDTCON_FFAE;
extern sched_fn_t c_6E286[], c_6E28E[], c_6E2DA[], c_6E372[], c_6E3BE[], c_6E4BE[];

extern void cal_blk_chk_bank0(void), cal_blk_chk_bank1(void), cal_blk_chk_next_slot(void), f_23F00(void);
extern void f_2D63C(void), f_2DD6C(void), f_2EAD8(void), f_31558(void);
extern void task_ring_push_2e(void), can_ch6_pend_set(void), can_tx_service_poll(void);
extern uint8 can_ch_tx_service(uint16);
extern void adc_mux_sample_update(void), lam_adc_channels_sample(void);
extern sint16 f_5135C(uint16, uint16);

#pragma c166cc liveness on
void task_dispatcher_loop(void) /* 430069: 0x60090; name inferred */
{
    uint16 n;
    uint8 i;

#pragma c166cc noepi
    while (1) {
        if (b_FD84_9) {
            b_FD84_9 = 0;
            b_FD78_5 = 1;
            ENQ_HI(VSEL(0x33, 0x34));
            if (b_FD34_9) {
                if (b_FD34_0)
                    f_2DD6C();
                adc_mux_sample_update();
            }
            for (i = 0; i < 2; i++) {
                n = x_E39A[i];
                if (n != 0) {
                    if (--n == 0) {
                        x_E39A[i] = n;
#pragma c166cc hugefpc
                        c_6E286[i]();
#pragma c166cc hugefpc off
                    } else {
                        x_E39A[i] = n;
                    }
                }
            }
            i_FCB5--;
            if (i_FCB5 == 0) {
                i_FCB5 = 2;
                main_loop_tick++;
                WDTCON_FFAE = 0xEA01;
                _srvwdt();
                b_FD84_4 = 1;
                ENQ_HI(9);
#if SW_VERSION == 430069
                if (v_40171 == 0) {
                    if (x_E7E9 != 4) {
                        x_E7DD = vb_adc_raw;
                        x_E7DE = igk_adc_raw;
                    }
                    ENQ_HI(0x24);
                    ENQ_MID(0x26);
                    ENQ_HI(0x25);
                } else {
                    v_40171--;
                    if ((uint8)b_FDDA_6 != 1 || v_40171 == 0)
                        v_40171 = 0;
                }
#else
                ENQ_HI(0x24);
                ENQ_MID(0x26);
                ENQ_HI(0x25);
#endif
                ENQ_HI(VSEL(0x35, 0x36));
                ENQ_MID(VSEL(0x32, 0x33));
                ENQ_HI(VSEL(0x34, 0x35));
                ENQ_MID(VSEL(0x2D, 0x2E));
                if (b_FD34_9) {
                    if (b_FD6E_1)
                        cal_blk_chk_bank0();
                    else if (b_FD1C_5)
                        can_ch6_pend_set();
                    ENQ_MID(5);
                    ENQ_HI(0x19);
                    ENQ_MID(VSEL(0x36, 0x37));
                    f_31558();
                    lam_adc_channels_sample();
                    ENQ_MID(10);
                    ENQ_MID(0x1C);
                    if ((v_40C94 & v_40E02 & 0x0608) != 0x0608 &&
                        (eol_test_mode == 2 || v_40C68 == VSEL(0x8DD8, 0x8D44)))
                        ENQ_MID(0x28);
                    ENQ_MID(0x29);
                    task_ring_push_2e();
                    if (!b_FD7A_5) {
                        if (b_FD6E_1)
                            cal_blk_chk_next_slot();
                        else if (b_FD1C_5) {
#pragma c166cc farextp
                            can_ch_tx_service(fv_41CEA);
                            fv_41CEA = (uint8)((uint16)(++fv_41CEA) % 6);
#pragma c166cc farextp off
                        }
                    }
                    ENQ_MID(0x1B);
                    f_2D63C();
                    if (!b_FD96_10 && (main_loop_tick & 1) == 1)
                        ENQ_LO(VSEL(0x30, 0x31));
                    if (b_FD80_12) {
                        b_FD80_12 = 0;
                        x_E3BA = x_E5FE;
                    }
                }
                if (!b_FD6E_1 && b_FD1C_5)
                    ENQ_HI(VSEL(0x37, 0x38));
                for (i = 0; i < 0x13; i++) {
                    n = x_E39E[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_E39E[i] = n;
#pragma c166cc hugefpc
                            c_6E28E[i]();
#pragma c166cc hugefpc off
                        } else {
                            x_E39E[i] = n;
                        }
                    }
                }
            }
            i_FCB6--;
            if (i_FCB6 == 0) {
                i_FCB6 = 0x14;
                x_E650 = -f_5135C(x_E64E, 0x4D32);
                x_E64E = 0;
                if (b_FD34_9) {
                    if (b_FD6E_1)
                        cal_blk_chk_bank1();
                    else if (b_FD1C_5)
                        can_tx_service_poll();
                    if (!b_FD2C_7 && !b_FD2C_8 && x_E29E < 0xFFFF)
                        x_E29E++;
                    ENQ_LO(2);
                    ENQ_LO(6);
                    ENQ_LO(11);
                    ENQ_LO(0x1D);
                    ENQ_LO(0x1F);
#if SW_VERSION == 430037
                    if (c37_70A48 == 2 && !b37_FD4A_8 && b37_FD4A_12)
                        ENQ_MID(0x2A);
#endif
                    f_2EAD8();
                }
                for (i = 0; i < VSEL(0x26, 0x25); i++) {
                    n = x_E3C4[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_E3C4[i] = n;
#pragma c166cc hugefpc
                            c_6E2DA[i]();
#pragma c166cc hugefpc off
                        } else {
                            x_E3C4[i] = n;
                        }
                    }
                }
            }
            x_E652--;
            if (x_E652 == 0) {
                x_E652 = 0x00C8;
#pragma c166cc lbrclr
                if (b_FD34_9) {
                    ENQ_LO(7);
                    ENQ_LO(8);
                    x_E378 = x_E5EA;
                    v_411C6 = (uint16)(x_E378 - v_411C8) >> 2;
                    v_411C8 = x_E378;
                    if ((v_40C94 & v_40E02 & 0x0200) == 0)
                        ENQ_LO(0x27);
                    ENQ_LO(0x1A);
                    ENQ_LO(0x1E);
                }
                for (i = 0; i < VSEL(0x13, 0x12); i++) {
                    n = x_E410[i];
                    if (n != 0) {
                        if (--n == 0) {
                            x_E410[i] = n;
#pragma c166cc hugefpc
                            c_6E372[i]();
#pragma c166cc hugefpc off
                        } else {
                            x_E410[i] = n;
                        }
                    }
                }
            }
        }
        while (i_FDEE != 0) {
#pragma c166cc priorreg
            n = _prior(i_FDEE);
#pragma c166cc priorreg off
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
            x_E64E++;
            f_23F00();
        }
    }
}
#pragma c166cc liveness off
