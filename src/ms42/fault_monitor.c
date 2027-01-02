/* fault_monitor.c - MS42 diagnostic fault monitors. */
#include "ms42.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

extern bit P2_FFC0_14;
extern bit b_FD02_11, b_FD02_13;
extern bit b_FD16_6;
extern bit b_FD1E_13, b_FD1E_15;
extern bit b_FD24_11;
extern bit b_FD26_0;
extern bit b_FD28_4;
extern bit b_FD2A_7, b_FD2A_8;
extern bit b_FD3C_0, b_FD3C_1;
extern bit b_FD64_14;
extern bit b_FD82_6;
extern bit b_FD84_1, b_FD84_3;
extern bit b_FD94_8;

#define flag_brake_sw           b_FD02_11
#define flag_brake_test_sw      b_FD02_13
#define opst_stop               b_FD3C_0
#define opst_start              b_FD3C_1
#define flt_crank_sensor        b_FD84_1
#define flt_crank_cam_sync      b_FD84_1
#define flt_brake_sw_plaus      b_FD94_8
#define flag_task_q_hi_ovf      b_FD24_11

extern uint8 v_C1DD;                    /* 0110C6: 0xC1DD */
extern uint8 t_bts_plaus;               /* 0110C6: 0xC1DE */
extern uint8 v_C1DF;                    /* 0110C6: 0xC1DF */
extern sint8 v_s8_C1DF;                 /* 0110C6: 0xC1DF */
extern uint8 igk_adc_raw;               /* 0110C6: 0xC422 */
extern uint8 cam_pulse_diag_cnt;        /* 0110C6: 0xC429 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint8 v_E1C3;                    /* 0110C6: 0xE1C3 */
extern uint8 v_E1C4;                    /* 0110C6: 0xE1C4 */
extern volatile uint8 v_E52F;           /* 0110C6: 0xE52F */
extern uint8 task_q_hi_rd;              /* 0110C6: 0xE5D2 */
extern uint8 task_q_hi_wr;              /* 0110C6: 0xE5D3 */
extern uint8 task_q_hi_buf[];           /* 0110C6: 0xE5D8 */
extern uint16 v_E7F4;                   /* 0110C6: 0xE7F4 */
extern uint16 v_E7F6;                   /* 0110C6: 0xE7F6 */
extern uint16 v_E7F8;                   /* 0110C6: 0xE7F8 */
extern uint16 v_E7FA;                   /* 0110C6: 0xE7FA */
extern uint16 v_E7FC;                   /* 0110C6: 0xE7FC */
extern uint16 v_E7FE;                   /* 0110C6: 0xE7FE */

extern const uint8 c_abc_inc_bls;       /* 0110C6: 0x4819B */
extern const uint8 c_abc_inc_cam_ex;    /* 0110C6: 0x481BA */
extern const uint8 c_abc_max_bls;       /* 0110C6: 0x481E0 */
extern const uint8 c_abc_max_cam_ex;    /* 0110C6: 0x48202 */
extern const uint8 c_t_bts_plaus_max;   /* 0110C6: 0x48333 */
extern const uint8 c_vb_min_diag;       /* 0110C6: 0x48406 */
extern const sint8 c_abc_max_bts_1;     /* 0110C6: 0x4883F */
extern const sint8 c_abc_max_bts_2;     /* 0110C6: 0x48840 */

extern const uint8 fl_521C8[];          /* 0110C6: 0x521C8 */
extern const uint8 fl_52A18[];          /* 0110C6: 0x52A18 */

extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */
extern void fmon_report(struct fmon *o, const uint8 *t);                           /* 0110C6: 0x24722 */

/* Count camshaft sensor pulses and enqueue high-priority diagnostic tasks. */
void fmon_cam_pulse_count(void) /* 0110C6: 0x1A272 */
{
#if SW_GEN >= 0x0110C6
    if (!flt_crank_cam_sync && !b_FD1E_13 && !b_FD28_4 && b_FD1E_15) {
        if (cam_pulse_diag_cnt == 0 || cam_pulse_diag_cnt == 3) {
            if (b_FD2A_7) {
                if (v_E7F8 != v_E7FA) {
                    v_E7F8 = v_E7F8 + 1;
                    if (v_E7F8 != v_E7FA) {
                        v_E7F4 += v_E7FA - v_E7F8;
                        v_E7F8 = v_E7FA;
                    }
                }
            } else
                v_E7F6++;
        }
    }
#endif
    if (v_E1C3 == 0) {
        if (cam_pulse_diag_cnt == 0 || cam_pulse_diag_cnt == 3) {
            task_q_hi_buf[task_q_hi_wr] = TASK_CAM_PULSE_HI;
            task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
            if (task_q_hi_wr == task_q_hi_rd) {
                flag_task_q_hi_ovf = 1;
                task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
            }
        }
    } else if (cam_pulse_diag_cnt == 2 || cam_pulse_diag_cnt == 5) {
        uint8 st = cam_pulse_diag_cnt;

        v_E1C4 = st;
        if (P2_FFC0_14) {
            st |= 0x80;
            v_E1C4 = st;
        }
        if (!opst_start)
            v_E1C3--;
    }
    if (cam_pulse_diag_cnt == 1 || cam_pulse_diag_cnt == 4) {
        task_q_hi_buf[task_q_hi_wr] = 0x11;
        task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
        if (task_q_hi_wr == task_q_hi_rd) {
            flag_task_q_hi_ovf = 1;
            task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
        }
    }
}

/* Brake switch vs brake test switch plausibility diagnostic. */
void fmon_brake_sw_plaus_diag(void) /* 0110C6: 0x1B70C */
{
    if (igk_adc_raw < c_vb_min_diag || opst_stop) {
        t_bts_plaus = 0xFF;
        return;
    }
    if (flag_brake_test_sw) {
        if (flag_brake_sw) {
            if (t_bts_plaus < 0xFF) {
                if (v_s8_C1DF < 0)
                    v_s8_C1DF++;
                else
                    v_C1DF = 0;
                t_bts_plaus = 0xFF;
            }
            if (v_C1DD != 0)
                v_C1DD--;
            if (flt_brake_sw_plaus && v_C1DD == 0 && v_C1DF == 0) {
                FLT_REPORT(FLT_BRAKE_SW_PLAUS, fl_52A18, flt_brake_sw_plaus)
            }
        } else {
            v_C1DD = add_u8_sat(v_C1DD, c_abc_inc_bls);
            if (v_C1DD >= c_abc_max_bls) {
                v_C1DD = c_abc_max_bls;
                fmon_fault_type = 1;
                FLT_REPORT(FLT_BRAKE_SW_PLAUS, fl_52A18, flt_brake_sw_plaus)
                b_FD64_14 = 1;
            }
        }
    } else if (flag_brake_sw) {
        if (t_bts_plaus < 0xFE) {
            t_bts_plaus++;
            if (t_bts_plaus > c_t_bts_plaus_max) {
                if (v_s8_C1DF >= 0) {
                    v_s8_C1DF++;
                    if (v_s8_C1DF >= c_abc_max_bts_1) {
                        v_s8_C1DF = c_abc_max_bts_2;
                        fmon_fault_type = 2;
                        FLT_REPORT(FLT_BRAKE_SW_PLAUS, fl_52A18, flt_brake_sw_plaus)
                        b_FD64_14 = 1;
                    }
                }
                t_bts_plaus = 0xFE;
            }
        }
    } else
        t_bts_plaus = 0;
}

/* Exhaust camshaft sensor phase plausibility diagnostic. */
void fmon_cam_sensor_diag(void) /* 0110C6: 0x1C168 */
{
    if (flt_crank_sensor || b_FD1E_13 || b_FD28_4)
        return;
    if (b_FD2A_7) {
        if (b_FD2A_8) {
            if (v_E52F < 0x0E || v_E52F > 0x1A) {
#if SW_GEN >= 0x0110C6
                v_E7FE++;
                b_FD16_6 = 1;
#endif
                fmon_fault_type = 8;
            }
        } else {
            if (v_E52F < 0x4A || v_E52F > 0x56) {
#if SW_GEN >= 0x0110C6
                v_E7FC++;
                b_FD16_6 = 1;
#endif
                fmon_fault_type = 8;
            }
        }
    } else {
#if SW_GEN >= 0x0110C6
        b_FD16_6 = 1;
#endif
        fmon_fault_type = 4;
    }
    FLT_REPORT4(FLT_CAM_EX, fl_521C8, c_abc_inc_cam_ex, c_abc_max_cam_ex, b_FD84_3)
}

/* Per-cylinder misfire metric diagnostic (counterpart of MS43 fmon_misfire_cyl_diag). */
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);          /* 0110C6: 0x605F6 */
extern uint16 clamp_u16(uint16 v, uint16 lo, uint16 hi);    /* 0110C6: 0x6085A */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y);                   /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */

extern bit b_FD56_8;
extern bit b_FD84_2;
extern bit b_FD8A_10, b_FD8A_11;

extern uint8 v_C428;                    /* 0110C6: 0xC428 */
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern uint8 v_C607;                    /* 0110C6: 0xC607 */
extern uint8 v_C608;                    /* 0110C6: 0xC608 */
extern volatile uint8 v_FA45;           /* 0110C6: 0xFA45 */
extern volatile uint8 v_E54F[];                  /* 0110C6: 0xE54F */
extern uint16 w_FA9A[];                 /* 0110C6: 0xFA9A */
extern uint16 w_FC08[];                 /* 0110C6: 0xFC08 */
extern uint16 w_FC14[];                 /* 0110C6: 0xFC14 */
extern uint16 w_FD84[];                 /* 0110C6: 0xFD84 */

extern const uint8 c_482F8;             /* 0110C6: 0x482F8 */
extern const uint8 c_48439;             /* 0110C6: 0x48439 */
extern const uint16 c_48812;            /* 0110C6: 0x48812 */
extern const uint16 c_48814;            /* 0110C6: 0x48814 */
extern const uint16 c_48816;            /* 0110C6: 0x48816 */
extern const uint16 c_48818;            /* 0110C6: 0x48818 */
extern const uint8 c_48EC0[];           /* 0110C6: 0x48EC0 */
extern const uint8 c_48EC7[];           /* 0110C6: 0x48EC7 */
extern const uint8 c_4E950[];           /* 0110C6: 0x4E950 */

#if SW_GEN >= 0x0110C6
#define FLT_MIS_CYL_BASE    (0x34)
#elif SW_GEN >= 0x0110AB
#define FLT_MIS_CYL_BASE    (0x33)
#else
#define FLT_MIS_CYL_BASE    (0x35)
#endif

void f_26596(void) /* 0110C6: 0x26596 */
{
	uint16 i;

	if (opst_start)
		v_C608 = c_48439 * 6;
	else if (v_C608 != 0)
		v_C608--;
	if (v_C42E > c_482F8) {
		b_FD56_8 = 1;
	} else if (b_FD56_8 && v_C42E < c_482F8) {
		b_FD56_8 = 0;
		for (i = 1; i < 6; i++)
			w_FC08[i] = clamp_u16(mul_u16_q15_sat(w_FA9A[i], w_FC08[0]), c_48816, c_48814);
	}
	if ((uint16)v_C428 == 4) {
		f_60882((uint16)c_48EC0, v_C42E);
		f_608CA((uint16)c_48EC7, v_FA45);
		v_C607 = f_60A0C((uint16)c_4E950);
	}
	i = v_C428 - 2;
	if (i > v_C428)
		i += 6;
	if (!b_FD26_0)
		return;
	if (w_FC14[i] & 0x8000)
		return;
	if (v_C608 != 0)
		return;
	if (!b_FD84_1 && !b_FD84_2 && !b_FD8A_10 && !b_FD8A_11 &&
	    !(w_FD84[(FLT_MIS_CYL_BASE + i) >> 4] & (1 << ((FLT_MIS_CYL_BASE + i) & 0x0F)))) {
		if (i == 0 || !b_FD56_8) {
			if (v_E54F[i] == v_C607)
				goto div;
			if (v_E54F[i] > v_C607) {
				w_FC08[i] = sub_u16_sat(w_FC08[i], c_48812);
				if (w_FC08[i] >= c_48816)
					goto div;
				goto low;
			}
			w_FC08[i] = add_u16_sat(w_FC08[i], c_48818);
			if (w_FC08[i] > c_48814)
				w_FC08[i] = c_48814;
			goto div;
		}
		w_FC08[i] = clamp_u16(mul_u16_q15_sat(w_FA9A[i], w_FC08[0]), c_48816, c_48814);
	} else if (w_FC08[i] > 0x8000) {
		w_FC08[i] = sub_u16_sat(w_FC08[i], c_48812);
		if (w_FC08[i] < 0x8000)
			w_FC08[i] = 0x8000;
	} else if (w_FC08[i] < 0x8000) {
		w_FC08[i] = add_u16_sat(w_FC08[i], c_48818);
		if (w_FC08[i] > 0x8000)
			w_FC08[i] = 0x8000;
	}
	return;
low:
	w_FC08[i] = c_48816;
	div:
	w_FA9A[i] = div_frac_u16_sat(w_FC08[i] >> 1, w_FC08[0]);
}

/* Crank/camshaft synchronization diagnostic step (counterpart of MS43 fmon_crank_cam_sync_diag). */
extern bit b_FD28_1, b_FD28_6;
extern bit b_FD1E_14;
extern bit b_FD2A_15;
extern uint8 v_E1C2;                    /* 0110C6: 0xE1C2 */
extern volatile uint8 v_E52E;           /* 0110C6: 0xE52E */
extern uint16 v_E7E8;                   /* 0110C6: 0xE7E8 */
extern uint16 v_E7EA;                   /* 0110C6: 0xE7EA */
extern uint16 v_E7EC;                   /* 0110C6: 0xE7EC */
extern uint16 v_E7EE;                   /* 0110C6: 0xE7EE */
extern uint16 v_E7F0;                   /* 0110C6: 0xE7F0 */
extern uint16 v_E7F2;                   /* 0110C6: 0xE7F2 */
extern const uint8 c_abc_inc_cam;       /* 0110C6: 0x481B9 */
extern const uint8 c_abc_max_cam;       /* 0110C6: 0x48201 */
extern const uint8 fl_521B8[];          /* 0110C6: 0x521B8 */

void f_1BFAE(void) /* 0110C6: 0x1BFAE */
{
	if (flt_crank_sensor || b_FD1E_13)
		return;
	if (!b_FD28_4) {
#if SW_GEN >= 0x0110C6
		if (!b_FD28_1)
			v_E7EA++;
		else {
			v_E7EC++;
			if (v_E7EC != v_E7EE) {
				v_E7E8 += v_E7EE - v_E7EC;
				v_E7EC = v_E7EE;
			}
		}
#endif
		if (v_E1C3 == 0) {
			if (b_FD28_1) {
				if (b_FD28_6) {
					if (v_E52E < 0x1F || v_E52E > 0x2E) {
#if SW_GEN >= 0x0110C6
						v_E7F2++;
#endif
						fmon_fault_type = 8;
					}
				} else if (v_E52E < 0x5B || v_E52E > 0x6A) {
#if SW_GEN >= 0x0110C6
					v_E7F0++;
#endif
					fmon_fault_type = 8;
				}
			} else
				fmon_fault_type = 4;
		} else {
#if SW_GEN >= 0x0110C6
			b_FD16_6 = 1;
#endif
			if (v_E1C4 != 2 && v_E1C4 != 0x85)
				fmon_fault_type = 8;
		}
	} else
		fmon_fault_type = 8;
	if (fmon_fault_type == 0) {
		if (v_E1C2 != 0) {
			v_E1C2--;
			if (v_E1C2 == 0) {
				FLT_REPORT(2, fl_521B8, b_FD84_2)
				b_FD1E_14 = 1;
			}
		} else {
			FLT_REPORT(2, fl_521B8, b_FD84_2)
		}
	} else {
		if (v_E1C2 < c_abc_max_cam) {
			if ((v_E1C2 = add_u8_sat(v_E1C2, c_abc_inc_cam)) >= c_abc_max_cam) {
				FLT_REPORT(2, fl_521B8, b_FD84_2)
			} else {
	#if SW_GEN >= 0x0110C6
			b_FD16_6 = 1;
#endif
				fmon_fault_type = 0;
			}
		} else {
			FLT_REPORT(2, fl_521B8, b_FD84_2)
		}
		if (!b_FD1E_14 && b_FD84_2) {
			b_FD2A_15 = 1;
			b_FD28_4 = 1;
			b_FD1E_14 = 1;
		}
	}
}

#if SW_GEN >= 0x0110AB
extern bit b_FD46_0, b_FD46_1;
extern bit b_FD82_4;
extern bit b_FD04_15, b_FD06_0;
extern bit b_FD80_2, b_FD7E_11, b_FD08_5, b_FD1C_0;
extern uint8 v_C62F;                    /* 0110C6: 0xC62F */
extern uint8 fmem_active_ids[];         /* 0110C6: 0xCD18 */
extern uint8 v_C378;                    /* 0110C6: 0xC378 */
extern const uint16 *const c_5219A[];   /* 0110C6: 0x5219A */

/* Scan active faults and update the MIL and its request flag (counterpart of MS43 fmon_mil_status_scan). */
void f_2FE32(void) /* 0110C6: 0x2FE32 */
{
#if SW_GEN >= 0x0110C6
    uint8 i;
    uint8 m;
#else
    uint8 m;
    uint16 i;
#endif

    b_FD46_1 = 0;
    b_FD46_0 = 0;
    m = 0;
#if SW_GEN >= 0x0110C6
    for (i = 0; i < v_C62F; i++) {
        if (*c_5219A[fmem_active_ids[i] * 8] & 0x8000)
            m |= v_C632[fmem_active_ids[i]].st;
        i_FD82 = v_C632[fmem_active_ids[i]].flags;
        if (b_FD82_6) {
            if (!b_FD82_4)
                b_FD46_0 = 1;
            else
                b_FD46_1 = 1;
        }
    }
#else
    for (i = v_C62F - 1; (sint16)i >= 0; i--) {
        m |= v_C632[fmem_active_ids[i]].st;
        i_FD82 = v_C632[fmem_active_ids[i]].flags;
        if (b_FD82_6) {
            if (!b_FD82_4)
                b_FD46_0 = 1;
            else
                b_FD46_1 = 1;
        }
    }
#endif
    if (b_FD26_0 && (b_FD04_15 || !b_FD06_0)) {
        if (!b_FD3C_0) {
            if (b_FD04_15) {
#if SW_GEN >= 0x0110C6
                if (b_FD80_2 || (uint8)(8 & m) || b_FD7E_11)
                    b_FD08_5 = 1;
                else
                    b_FD08_5 = 0;
#endif
                if (b_FD80_2)
                    b_FD1C_0 ^= 1;
                else if ((uint8)(8 & m) || (uint8)(v_C378 & 8) || b_FD7E_11)
                    b_FD1C_0 = 1;
                else
                    b_FD1C_0 = 0;
            } else {
#if SW_GEN >= 0x0110C6
                b_FD08_5 = 0;
#endif
                if (b_FD46_1 || b_FD46_0 || (uint8)(v_C378 & 8))
                    b_FD1C_0 = 1;
                else
                    b_FD1C_0 = 0;
            }
        } else
            b_FD1C_0 = 1;
    } else
        b_FD1C_0 = 0;
}
#endif

extern bit b_FD3A_10;
extern uint8 v_C62F;                    /* 0110C6: 0xC62F */
extern uint8 fmem_stored_cnt;           /* 0110C6: 0xC630 */
extern uint8 fmem_active_ids[];         /* 0110C6: 0xCD18 */
extern uint8 fmem_stored_ids[];         /* 0110C6: 0xCDAB */
extern const uint8 c_52199[];           /* 0110C6: 0x52199 */
extern void f_3B980(uint8 k);           /* 0110C6: 0x3B980 */
extern void f_24F46(uint8 *ids, uint8 n, uint8 i); /* 0110C6: 0x24F46 */

#if SW_GEN < 0x0110AB
struct fenv6_25 {
    uint8 f0, f1, f2, f3, f4, f5;
};
extern struct fenv6_25 s25_D500[];
extern uint8 v25_D4FD, v25_D4FE;
extern bit b25_FD5E_4, b25_FD5E_5, b25_FD5E_6;
extern uint16 f_3BB70(uint8 id);
#endif
/* Age tested inactive faults and drop them when their aging counter expires. */
void f_24AEC(void) /* 0110C6: 0x24AEC */
{
    struct fmon *o;
#if SW_GEN < 0x0110AB
    uint8 i;
    uint8 k;
    uint8 j;
#else
    uint8 i;
    uint8 j;
#endif

    i = 0;
    if (b_FD3A_10 && v_C62F > 0) {
        while (i < v_C62F) {
            o = v_C632 + fmem_active_ids[i];
            if (!(uint8)(o->flags & 0x40) && (uint8)(o->st & 0x20) && !(uint8)(o->st & 0x10) &&
                (!(uint8)(o->st & 0x08) || !c_52199[fmem_active_ids[i] * 16])) {
                if (--o->age == 0) {
#if SW_GEN >= 0x0110AB
                    f_3B980(fmem_active_ids[i]);
#else
                    o->st &= 0x70;
                    if (fmem_active_ids[i] == v25_D4FD) {
                        b25_FD5E_4 = 0;
                        b25_FD5E_5 = 0;
                        b25_FD5E_6 = 0;
                        v25_D4FE = 0;
                    }
                    if ((k = f_3BB70(fmem_active_ids[i])) != 0xFF)
                        s25_D500[k].f4 &= 0xCF;
                    if ((k = f_3BB70(fmem_active_ids[i])) != 0xFF) {
                        s25_D500[k].f4 &= 0xFC;
                        s25_D500[k].f5 = 0;
                        s25_D500[k].f3 = 0;
                        s25_D500[k].f2 = 0;
                        s25_D500[k].f1 = 0;
                        s25_D500[k].f0 = 0;
                    }
#endif
                    for (j = 0; j < 12; j++)
                        ((uint8 *)o)[j] = 0;
                    for (j = 0; v_C632 + fmem_stored_ids[j] != o; j++)
                        ;
                    f_24F46(fmem_active_ids, v_C62F, i);
                    v_C62F--;
                    f_24F46(fmem_stored_ids, fmem_stored_cnt, j);
                    fmem_stored_cnt--;
                } else
                    i++;
            } else
                i++;
        }
    }
}

extern void f_1A0EE(void);              /* 0110C6: 0x1A0EE */
extern void f_1BFAE(void);              /* 0110C6: 0x1BFAE */
extern void f_74920(void);              /* 0110C6: 0x74920 */
extern bit b_FD1E_15, b_FD28_1;
extern uint16 w_E7EE, w_E7EC, w_E7FA, w_E7F8;

/* Crank/cam diagnostic step: the first pass latches two working words and
 * marks itself started; every later pass runs the two follow-up steps and
 * drops a status bit (counterpart of MS43 fmon_crank_cam_step). */
void f_1A368(void) /* 0110C6: 0x1A368 */
{
    f_1A0EE();
    if (b_FD1E_15) {
        f_1BFAE();
        f_74920();
        b_FD28_1 = 0;
    } else {
        b_FD1E_15 = 1;
#if SW_GEN >= 0x0110C6
        w_E7EC = w_E7EE;
        w_E7F8 = w_E7FA;
#endif
    }
}

/* f_36AE0: air mass correction plausibility diagnosis
 * (counterpart of MS43 fmon_maf_corr_plaus_diag). */
extern bit b_FD26_0;
extern bit b_FD50_7;
extern bit b_FD08_13;
extern bit b_FD84_0;
extern bit b_FD84_6;
extern bit b_FD5C_7;
extern bit b_FD90_10;
extern bit b_FD90_12;
extern bit b_FD92_5;
extern bit b_FD88_13;
extern bit b_FD84_2;
extern bit b_FD84_3;
extern bit b_FD8A_14;
extern bit b_FD8A_15;
extern bit b_FD8C_0;
extern bit b_FD84_13;
extern bit b_FD84_14;
extern bit b_FD94_6;
extern bit b_FD82_6;
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern volatile uint8 v_FA45;           /* 0110C6: 0xFA45 */
extern uint16 w_E33E;                   /* 0110C6: 0xE33E */
extern uint16 w_E428;                   /* 0110C6: 0xE428 */
extern uint8 v_C309;                    /* 0110C6: 0xC309 */
extern uint16 w_FA52;                   /* 0110C6: 0xFA52 */
extern uint16 w_D036;                   /* 0110C6: 0xD036 */
extern uint8 v_C2DE;                    /* 0110C6: 0xC2DE */
extern uint8 v_C2DD;                    /* 0110C6: 0xC2DD */
extern uint8 v_CC84;                    /* 0110C6: 0xCC84 */
extern uint16 w_CFF2;                   /* 0110C6: 0xCFF2 */
extern struct fmon v_CC7A;              /* 0110C6: 0xCC7A */
extern const uint8 c_529F8[];
extern const uint8 c_482D1, c_482D9, c_482B2, c_482B4, c_48174, c_48173;
extern const uint16 c_484A0, c_4849E;

void f_36AE0(void) /* 0110C6: 0x36AE0 */
{
    if (b_FD26_0) {
        if (v_C42E < c_482D1 && v_C42E > c_482D9 &&
            v_FA45 < c_482B2 && v_FA45 > c_482B4 &&
            !b_FD50_7 && ((w_E33E | w_E428) & 1) == 1 &&
            !b_FD08_13 && !b_FD84_0 && !b_FD84_6 && !b_FD5C_7 &&
            !b_FD90_10 && !b_FD90_12 && !b_FD92_5 && !b_FD88_13 &&
            v_C309 != 3 && !b_FD84_2 && !b_FD84_3 &&
            !b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0) {
            w_D036 = div_frac_u16_sat(v_FA45, w_FA52);
            if (w_D036 <= c_484A0 || w_D036 >= c_4849E)
                v_C2DE++;
            v_C2DD++;
            if (v_C2DD >= c_48174) {
                if (v_C2DE >= c_48173) {
                    if (b_FD84_13 || b_FD84_14) {
                        fmon_fault_type = 1;
                        if (b_FD26_0) {
                            fmon_report(&v_CC7A, c_529F8);
                            b_FD94_6 = b_FD82_6;
                            if (v_CC84 & 0x20)
#if SW_GEN >= 0x0110C6
                                w_CFF2 &= 0xFFBF;
#elif SW_GEN >= 0x0110AB
                                w_CFF2 &= 0xFFF7;
#else
                                w_CFF2 &= 0xFFEF;
#endif
                        } else
                            fmon_fault_type = 0;
                    }
                } else {
                    if (b_FD26_0) {
                        fmon_report(&v_CC7A, c_529F8);
                        b_FD94_6 = b_FD82_6;
                        if (v_CC84 & 0x20)
#if SW_GEN >= 0x0110C6
                            w_CFF2 &= 0xFFBF;
#elif SW_GEN >= 0x0110AB
                            w_CFF2 &= 0xFFF7;
#else
                            w_CFF2 &= 0xFFEF;
#endif
                    } else
                        fmon_fault_type = 0;
                }
                v_C2DE = 0;
                v_C2DD = 0;
            }
        }
    } else {
        v_C2DE = 0;
        v_C2DD = 0;
    }
}

extern void f_14F52(void);               /* 0110C6: 0x14F52 */
extern void f_38116(void);               /* 0110C6: 0x38116 */
extern void f_3C7D6(void);               /* 0110C6: 0x3C7D6 */
extern void f_3B79E(void);               /* 0110C6: 0x3B79E */
extern void f_24BD6(uint8 *p);           /* 0110C6: 0x24BD6 */
extern uint8 v_CF3B, v_CF3A, v_CF45, v_CF44;
extern uint8 v_C1E9, v_C1E8, v_C1F3, v_C1F2;
extern uint8 v_C7CA[], v_C6B6[], v_C6AA[], v_C6C2[], v_C70A[], v_C6FE[], v_C716[];
extern uint8 v_C7A6[], v_C79A[], v_C812[], v_C806[], v_C7D6[], v_C7E2[];
extern uint8 v_C836[], v_C842[];
extern uint8 v_E418, v_E419, v_E502, v_E503;
extern bit b_FD88_2, b_FD84_11, b_FD84_10, b_FD84_12, b_FD86_2, b_FD86_1, b_FD86_3;
extern bit b_FD86_15, b_FD86_14, b_FD88_8, b_FD88_7, b_FD88_3, b_FD88_4, b_FD88_11, b_FD88_12;
extern struct s12b v_C63C[FAULT_RECORDS];
extern uint8 v_C24C[], v_C270[], v_C294[], v_C2B8[];
extern bit b_FD10_6, b_FD24_2, b_FD24_1;

/* Start-up clearing of the fault records (counterpart of MS43 fault_rec_startup_clear). */
#if SW_GEN >= 0x0110AB
void f_3C438(void) /* 0110C6: 0x3C438 */
{
    uint8 i;
#if SW_GEN >= 0x0110C6
    uint8 j;
#endif

    f_14F52();
    v_CF3B = 0;
    v_CF3A = 0;
    v_CF45 = 0;
    v_CF44 = 0;
    v_C1E9 = 0;
    v_C1E8 = 0;
    v_C1F3 = 0;
    v_C1F2 = 0;
    f_38116();
    f_3C7D6();
    f_3B79E();
    f_24BD6(v_C7CA);
    b_FD88_2 = b_FD82_6;
    f_24BD6(v_C6B6);
    b_FD84_11 = b_FD82_6;
    f_24BD6(v_C6AA);
    b_FD84_10 = b_FD82_6;
    f_24BD6(v_C6C2);
    b_FD84_12 = b_FD82_6;
    f_24BD6(v_C70A);
    b_FD86_2 = b_FD82_6;
    f_24BD6(v_C6FE);
    b_FD86_1 = b_FD82_6;
    f_24BD6(v_C716);
    b_FD86_3 = b_FD82_6;
    f_24BD6(v_C7A6);
    b_FD86_15 = b_FD82_6;
    f_24BD6(v_C79A);
    b_FD86_14 = b_FD82_6;
    f_24BD6(v_C812);
    b_FD88_8 = b_FD82_6;
    f_24BD6(v_C806);
    b_FD88_7 = b_FD82_6;
    f_24BD6(v_C7D6);
    b_FD88_3 = b_FD82_6;
    f_24BD6(v_C7E2);
    b_FD88_4 = b_FD82_6;
    v_E418 = 0;
    v_E419 = 0;
    f_24BD6(v_C836);
    b_FD88_11 = b_FD82_6;
    f_24BD6(v_C842);
    b_FD88_12 = b_FD82_6;
    v_E502 = 0;
    v_E503 = 0;
    for (i = 0; i < FAULT_RECORDS; i++) {
        v_C63C[i].a &= 0x8F;
        v_C63C[i].b = 0;
    }
    for (i = 0; i < 6; i++) {
        v_C24C[i * 6] &= 0xCF;
        v_C270[i * 6] &= 0xCF;
        v_C294[i * 6] &= 0xCF;
    }
    for (i = 0; i < 4; i++)
        v_C2B8[i * 6] &= 0xCF;
#if SW_GEN >= 0x0110C6
    i = 0;
    for (j = 0; j < v_C62F; j++)
        if (*c_5219A[fmem_active_ids[j] * 8] & 0x8000)
            i |= v_C63C[fmem_active_ids[j]].a;
    if (!b_FD80_2 && !(uint8)(4 & i) && !b_FD7E_11) {
        w_CF14 = 0;
        w_CF16 = 0;
    }
    b_FD10_6 = 0;
    b_FD24_2 = 0;
    b_FD24_1 = 0;
#else
    b_FD10_6 = 0;
#endif
}
#else
extern uint8 v25_D4E3;
extern bit b25_FD5E_3, b25_FD5E_13;
extern bit b25_FD40_6, b25_FD7C_2, b25_FD7C_3, b25_FD7C_4, b25_FD7C_12, b25_FD7C_13;
extern uint16 w25_D496;
extern uint8 v25_E27B, v25_E27C, v25_E34D, v25_E34E;
extern const uint8 c25_52154[];

void f_3C438(void) /* 0110C6: 0x3C438 */
{
    struct fmon *p;
    uint8 i;

    v25_D4E3 = 0;
    b25_FD5E_3 = 0;
    b25_FD5E_13 = 0;
    fmon_report(v_C632 + 34, c25_52154 + 34 * 16);
    b25_FD7C_2 = b25_FD40_6;
    if (v_C632[34].st & 0x20)
        w25_D496 &= 0xFFFB;
    fmon_report(v_C632 + 35, c25_52154 + 35 * 16);
    b25_FD7C_3 = b25_FD40_6;
    if (v_C632[35].st & 0x20)
        w25_D496 &= 0xFFF7;
    fmon_report(v_C632 + 36, c25_52154 + 36 * 16);
    b25_FD7C_4 = b25_FD40_6;
    if (v_C632[36].st & 0x20)
        w25_D496 &= 0xFFEF;
    v25_E27B = 0;
    v25_E27C = 0;
    fmon_report(v_C632 + 44, c25_52154 + 44 * 16);
    b25_FD7C_12 = b25_FD40_6;
    if (v_C632[44].st & 0x20)
        w25_D496 &= 0xEFFF;
    fmon_report(v_C632 + 45, c25_52154 + 45 * 16);
    b25_FD7C_13 = b25_FD40_6;
    if (v_C632[45].st & 0x20)
        w25_D496 &= 0xDFFF;
    v25_E34D = 0;
    v25_E34E = 0;
    for (i = 0; i < 0x87; i++) {
        p = v_C632 + i;
        p->st &= 0x8F;
        ((uint8 *)p)[0x0B] = 0;
    }
}
#endif

extern uint16 v_CFF6[];                 /* 0110C6: 0xCFF6 */
extern const uint8 c_48293;              /* 0110C6: 0x48293 */
extern const uint8 c_48175;              /* 0110C6: 0x48175 */
extern bit b_FD04_11, b_FD04_12;

/* Set the readiness bits of the active fault definitions and clear the bits of
 * disabled diagnoses (counterpart of MS43 fmem_clear). */
void f_3B79E(void) /* 0110C6: 0x3B79E */
{
    uint8 i;

    if (b_FD04_11 || b_FD04_12) {
#if SW_GEN >= 0x0110AB
        for (i = 0; i < FAULT_RECORDS; i++) {
#else
        for (i = 0; i < 0x87; i++) {
#endif
            if (c_52199[i * 16] & 1) {
                *(fault_bits_1 + (i >> 4)) |= 1 << (i & 0x0F);
                *(v_CFF6 + (i >> 4)) |= 1 << (i & 0x0F);
            }
        }
        if (c_48293 == 0) {
#if SW_GEN >= 0x0110C6
            fault_bits_1[5] &= 0x7FFF;
            v_CFF6[5] &= 0x7FFF;
#else
            fault_bits_1[5] &= 0xBFFF;
            v_CFF6[5] &= 0xBFFF;
#endif
        }
        if (c_48175 == 0) {
#if SW_GEN >= 0x0110C6
            fault_bits_1[8] &= 0xFFFE;
            v_CFF6[8] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            fault_bits_1[7] &= 0xBFFF;
            v_CFF6[7] &= 0xBFFF;
#else
            fault_bits_1[7] &= 0x7FFF;
            v_CFF6[7] &= 0x7FFF;
#endif
        }
    }
    if (b_FD04_11) {
#if SW_GEN >= 0x0110C6
        fault_bits_1[5] &= 0xBFFF;
        v_CFF6[5] &= 0xBFFF;
        fault_bits_1[2] &= 0xFFDF;
        v_CFF6[2] &= 0xFFDF;
        fault_bits_1[2] &= 0xFDFF;
        v_CFF6[2] &= 0xFDFF;
        fault_bits_1[2] &= 0xFFBF;
        v_CFF6[2] &= 0xFFBF;
        fault_bits_1[1] &= 0xFF7F;
        v_CFF6[1] &= 0xFF7F;
        fault_bits_1[1] &= 0xF7FF;
        v_CFF6[1] &= 0xF7FF;
        fault_bits_1[9] &= 0xFFFE;
        v_CFF6[9] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
        fault_bits_1[5] &= 0xDFFF;
        v_CFF6[5] &= 0xDFFF;
        fault_bits_1[2] &= 0xFFEF;
        v_CFF6[2] &= 0xFFEF;
        fault_bits_1[2] &= 0xFEFF;
        v_CFF6[2] &= 0xFEFF;
        fault_bits_1[2] &= 0xFFDF;
        v_CFF6[2] &= 0xFFDF;
        fault_bits_1[1] &= 0xFFBF;
        v_CFF6[1] &= 0xFFBF;
        fault_bits_1[1] &= 0xFBFF;
        v_CFF6[1] &= 0xFBFF;
        fault_bits_1[8] &= 0xDFFF;
        v_CFF6[8] &= 0xDFFF;
#else
        fault_bits_1[5] &= 0xDFFF;
        v_CFF6[5] &= 0xDFFF;
        fault_bits_1[2] &= 0xFFDF;
        v_CFF6[2] &= 0xFFDF;
        fault_bits_1[2] &= 0xFBFF;
        v_CFF6[2] &= 0xFBFF;
        fault_bits_1[2] &= 0xFFBF;
        v_CFF6[2] &= 0xFFBF;
        fault_bits_1[1] &= 0xFFBF;
        v_CFF6[1] &= 0xFFBF;
        fault_bits_1[1] &= 0xFBFF;
        v_CFF6[1] &= 0xFBFF;
#endif
    }
}


#if SW_GEN >= 0x0110C6
/* Load-condition diagnostic state machine (counterpart of MS43 fmon_load_cond_fsm_diag). */
extern uint8 v_C1E1, v_C1E2, v_C42E;
extern volatile uint8 v_FA45;           /* 0110C6: 0xFA45 */
extern uint16 w_CF50;
extern bit b_FD02_15, b_FD96_1;
extern const uint8 c_4818E, c_4818D, c_4818C;
extern const uint16 c_48466;
extern const uint8 fl_52AA8[];

void f_1B86C(void) /* 0110C6: 0x1B86C */
{
	if (v_C1E1 == 7)
		return;
	if (b_FD02_15)
		goto latch;
	switch (v_C1E1) {
	case 0:
		if (v_C42E > c_4818E) {
			if (v_FA45 > c_4818D)
				goto to3;
			v_C1E1 = 1;
		} else {
			if (v_FA45 <= c_4818D)
				break;
			goto to2;
		}
		break;
	case 1:
		if (v_C42E <= c_4818E)
			v_C1E1 = 0;
		else if (v_FA45 > c_4818D)
			v_C1E1 = 3;
		break;
	case 2:
		if (v_FA45 <= c_4818D)
			v_C1E1 = 0;
		else if (v_C42E > c_4818E)
			v_C1E1 = 3;
		break;
	case 3:
		if (v_C42E <= c_4818E) {
			if (v_FA45 <= c_4818D) {
				v_C1E1 = 0;
				w_CF50 = 0;
			} else {
				v_C1E1 = 5;
				w_CF50 = 0;
			}
		} else if (v_FA45 <= c_4818D) {
			v_C1E1 = 6;
			w_CF50 = 0;
		} else {
			w_CF50++;
			if (w_CF50 >= c_48466) {
				v_C1E2++;
				if (v_C1E2 >= c_4818C) {
					fmon_fault_type = 1;
					FLT_REPORT(145, fl_52AA8, b_FD96_1)
					v_C1E1 = 7;
				} else {
					v_C1E1 = 4;
					w_CF50 = 0;
				}
			}
		}
		break;
	case 4:
		if (v_C42E <= c_4818E) {
			if (v_FA45 <= c_4818D)
				v_C1E1 = 0;
			else
				v_C1E1 = 5;
		} else if (v_FA45 <= c_4818D)
			v_C1E1 = 6;
		break;
	case 5:
		if (v_FA45 <= c_4818D)
			v_C1E1 = 0;
		break;
	case 6:
		if (v_C42E <= c_4818E)
			v_C1E1 = 0;
		break;
	}
	return;
to2:
	v_C1E1 = 2;
	return;
latch:
	v_C1E1 = 7;
	FLT_REPORT(145, fl_52AA8, b_FD96_1)
	return;
to3:
	v_C1E1 = 3;
}
#endif

extern struct fmon v_CB5A, v_CB4E, v_CB66;
extern const uint8 c_52878[], c_52868[], c_52888[];
extern uint8 v_C34E, v_C34F, v_CB64, v_CB58, v_CB70, v_CE3F, v_C35F;
extern uint16 w_D332, w_CFEE, w_FD74;
extern bit b_FD90_14, b_FD90_13, b_FD90_15, b_FD82_6;

void f_373A4(void) /* 0110C6: 0x373A4 */
{
    v_C34E = 3;
    v_C34F = 0x1E;
    w_D332 = 0x12C;
#if SW_GEN >= 0x0110C6
    fmon_report(&v_CB5A, c_52878);
    b_FD90_14 = b_FD82_6;
    if (v_CB64 & 0x20)
        w_CFEE &= 0xBFFF;
#endif
    fmon_report(&v_CB4E, c_52868);
    b_FD90_13 = b_FD82_6;
    if (v_CB58 & 0x20)
        w_CFEE &= 0xDFFF;
    fmon_report(&v_CB66, c_52888);
    b_FD90_15 = b_FD82_6;
    if (v_CB70 & 0x20)
#if SW_GEN >= 0x0110C6
        w_CFEE &= 0x7FFF;
#else
        w_CFEE &= 0xEFFF;
#endif
    v_CE3F = 0;
    w_FD74 = 1;
    v_C35F = 0x64;
}

extern uint8 v_C368, v_C62E;
extern uint16 w_E1DA, w_CFEA;
extern uint8 v_C9B4;
extern bit b_FD20_9, b_FD8C_10;
extern void fmon_report_ee(uint16 m);   /* 0110C6: 0x2482C */
extern void f_3771A(void);

extern uint8 v_C60B, v_E576;
extern bit b_FD18_4;
extern uint8 v_E5B3, v_E5B4, v_E5B5, v_E5B6;
extern uint8 v_C367, v_C366, v_C365, v_C364;

void f_376AC(uint8 k) /* 0110C6: 0x376AC */
{
#if SW_GEN >= 0x0110C6
    v_C368 = k;
    v_C62E = 1;
    fmon_report(&v_CB4E, c_52868);
    b_FD90_13 = b_FD82_6;
    if (v_CB58 & 0x20)
        w_CFEE &= 0xDFFF;
    if ((uint16)k == 0x61 || (uint16)k == 0x70) {
        w_E1DA |= 0x0100;
        b_FD20_9 = 1;
        fmon_report_ee(0x0100);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
            w_CFEA &= 0xFBFF;
    }
    f_3771A();
#else
    if (!b_FD90_15)
        v_C368 = k;
    if ((uint16)k == 0x6F) {
        v_C367 = v_E5B3;
        v_C366 = v_E5B4;
        v_C365 = v_E5B5;
        v_C364 = v_E5B6;
        v_C62E = 1;
        fmon_report(&v_CB4E, c_52868);
        b_FD90_13 = b_FD82_6;
        if (v_CB58 & 0x20)
            w_CFEE &= 0xDFFF;
        v_C62E = 2;
    } else {
        v_C62E = 1;
    }
    fmon_report(&v_CB66, c_52888);
    b_FD90_15 = b_FD82_6;
    if (v_CB70 & 0x20)
        w_CFEE &= 0xEFFF;
    if (v_C60B == 0)
        b_FD18_4 = 1;
    v_CE3F = 6;
    v_E576 = 0x84;
    if ((uint16)k == 0x61 || (uint16)k == 0x70 || ((uint16)k == 0x6F && (uint8)(v_E5B3 & 4))) {
        w_E1DA |= 0x0100;
        b_FD20_9 = 1;
        fmon_report_ee(0x0100);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
#if SW_GEN >= 0x0110AB
            w_CFEA &= 0xFDFF;
#else
            w_CFEA &= 0xF7FF;
#endif
    }
#endif
}


#if SW_GEN >= 0x0110C6
void f_3771A(void) /* 0110C6: 0x3771A */
{
    v_CE3F = 6;
    v_E576 = 0x84;
    if (v_C60B == 0)
        b_FD18_4 = 1;
    v_C62E = 1;
    fmon_report(&v_CB66, c_52888);
    b_FD90_15 = b_FD82_6;
    if (v_CB70 & 0x20)
        w_CFEE &= 0x7FFF;
}
#endif

/* Copy four stored bytes and report the related faults. */

void f_37A52(void) /* 0110C6: 0x37A52 */
{
    v_C367 = v_E5B3;
    v_C366 = v_E5B4;
    v_C365 = v_E5B5;
    v_C364 = v_E5B6;
    v_C62E = 1;
    fmon_report(&v_CB5A, c_52878);
    b_FD90_14 = b_FD82_6;
    if (v_CB64 & 0x20)
        w_CFEE &= 0xBFFF;
    if (v_E5B3 & 4) {
        w_E1DA |= 0x0100;
        b_FD20_9 = 1;
        fmon_report_ee(0x0100);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
            w_CFEA &= 0xFBFF;
    }
    f_3771A();
}

extern sint8 v_C2F9, v_C2FA;
extern uint8 v_C62E, v_CB7C, v_CB88;
extern uint16 w_CFF0;
extern struct fmon v_CB72, v_CB7E;
extern const uint8 c_52898[], c_528A8[];
extern bit b_FD92_0, b_FD92_1, b_FD82_6;
extern void fmon_report(struct fmon *o, const uint8 *t);

/* Report the two related faults and clear their status bits. */
void f_3A290(void) /* 0110C6: 0x3A290 */
{
    if (v_C2F9 >= 0)
        v_C62E = 1;
    fmon_report(&v_CB72, c_52898);
    b_FD92_0 = b_FD82_6;
    if (v_CB7C & 0x20)
#if SW_GEN >= 0x0110C6
        w_CFF0 &= 0xFFFE;
#else
        w_CFF0 &= 0xBFFF;
#endif
    if (v_C2FA >= 0)
        v_C62E = 1;
    fmon_report(&v_CB7E, c_528A8);
    b_FD92_1 = b_FD82_6;
    if (v_CB88 & 0x20)
#if SW_GEN >= 0x0110C6
        w_CFF0 &= 0xFFFD;
#else
        w_CFF0 &= 0x7FFF;
#endif
}

/* Per-cylinder knock-sensor background/fault diagnostic monitor. */
extern void f_60B40(uint16 a, uint8 b);                     /* 0110C6: 0x60B40 */
extern void f_60B66(uint16 a, uint8 b);                     /* 0110C6: 0x60B66 */
extern uint16 f_60C10(uint16 map);                          /* 0110C6: 0x60C10 */
extern void fmon_report(struct fmon *o, const uint8 *t);    /* 0110C6: 0x24722 */
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */

extern uint8 v_C42C;                    /* 0110C6: 0xC42C */
extern uint8 v_C622;                    /* 0110C6: 0xC622 */
extern uint8 v_C192;                    /* 0110C6: 0xC192 */
extern uint8 v_C193;                    /* 0110C6: 0xC193 */
extern uint8 v_CE64;                    /* 0110C6: 0xCE64 */
extern uint8 v_F919;                    /* 0110C6: 0xF919 */
extern uint16 w_FC3A;                   /* 0110C6: 0xFC3A */
extern uint8 v_C45D;                    /* 0110C6: 0xC45D */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern const uint8 c_48438;             /* 0110C6: 0x48438 */
extern const uint8 c_481DC;             /* 0110C6: 0x481DC */
extern const uint8 c_48226;             /* 0110C6: 0x48226 */
extern const uint8 c_483D1;             /* 0110C6: 0x483D1 */
extern const uint8 c_482F9;             /* 0110C6: 0x482F9 */
extern const uint8 c_49058[];           /* 0110C6: 0x49058 */
extern const uint8 c_49061[];           /* 0110C6: 0x49061 */
extern const uint16 c_4CD8E[];          /* 0110C6: 0x4CD8E */
extern const uint8 c_481DB;             /* 0110C6: 0x481DB */
extern const uint8 c_48225;             /* 0110C6: 0x48225 */

extern const uint8 fl_524D8[];          /* 0110C6: 0x524D8 */
extern const uint8 fl_524E8[];          /* 0110C6: 0x524E8 */
extern const uint8 fl_524F8[];          /* 0110C6: 0x524F8 */
extern const uint8 fl_52508[];          /* 0110C6: 0x52508 */
extern const uint8 fl_52518[];          /* 0110C6: 0x52518 */
extern const uint8 fl_52528[];          /* 0110C6: 0x52528 */
extern const uint8 fl_52538[];          /* 0110C6: 0x52538 */
extern const uint8 fl_52548[];          /* 0110C6: 0x52548 */

extern bit b_FD3C_0, b_FD3C_1, b_FD2C_0, b_FD10_3;
extern bit b_FD8A_4, b_FD8A_5, b_FD8A_6, b_FD8A_7, b_FD8A_8, b_FD8A_9;

void f_267EE(void) /* 0110C6: 0x267EE */
{
	uint16 cyl = v_C42C;

	v_C622 &= ~(uint8)(1 << cyl);
	if (!((v_C192 | v_C193 | v_CE64 | v_F919) & 0x003F)
	    && !(w_FC3A & 0x1FFF)
	    && !b_FD3C_0 && !b_FD3C_1 && b_FD26_0 && !b_FD84_2 && !b_FD2C_0) {
		if (v_C45D == 0) {
			if (v_C428 == 3) {
				if (v_E54F[0] > c_48438 && v_E54F[1] > c_48438 && v_E54F[2] > c_48438
				    && v_E54F[3] > c_48438 && v_E54F[4] > c_48438 && v_E54F[5] > c_48438)
					b_FD10_3 = 1;
				else
					b_FD10_3 = 0;
				if (!(w_FC14[0] & 0x8000) && !(w_FC14[1] & 0x8000) && !(w_FC14[2] & 0x8000)
				    && !(w_FC14[3] & 0x8000) && !(w_FC14[4] & 0x8000) && !(w_FC14[5] & 0x8000)) {
					if ((uint8)b_FD10_3 == 1)
						fmon_fault_type = 4;
					FLT_REPORT4(FLT_MIS_CYL_BASE + 6, fl_52538, c_481DC, c_48226, b_FD8A_10)
				}
			}
			if (v_C424 >= c_483D1) {
#if SW_GEN >= 0x0110AB
				if (v_C42E < c_482F9 && (w_FC14[cyl] & 0x8000)) {
					if (!b_FD10_3)
						fmon_fault_type = 1;
					else
						cyl = 6;
				}
#else
				if (w_FC14[cyl] & 0x8000) {
					if (v_C42E < c_482F9 && !b_FD10_3 && w_FC14[cyl] != 0xFFFF)
						fmon_fault_type = 1;
					else
						cyl = 6;
				}
#endif
				else if (w_FC14[cyl] == 0) {
					fmon_fault_type = 4;
					v_C622 |= 1 << cyl;
				} else {
					f_60B40((uint16)c_49058, v_C42E);
					f_60B66((uint16)c_49061, v_FA45);
					if (w_FC14[cyl] < f_60C10((uint16)c_4CD8E)) {
						fmon_fault_type = 2;
						v_C622 |= 1 << cyl;
					}
				}
				switch (cyl) {
				case 0:
#if SW_GEN >= 0x0110AB
					if (b_FD26_0) {
						fmon_report_tstinit(FMON_REC(FLT_MIS_CYL_BASE), fl_524D8, c_481DB, c_48225);
						b_FD8A_4 = b_FD82_6;
						if (!(FMON(FLT_MIS_CYL_BASE).st & FMON_ST_TESTED))
							break;
						goto clr0;
					} else
						fmon_fault_type = 0;
#else
					FLT_REPORT4(FLT_MIS_CYL_BASE, fl_524D8, c_481DB, c_48225, b_FD8A_4)
#endif
					break;
				case 1:
					FLT_REPORT4(FLT_MIS_CYL_BASE + 1, fl_524E8, c_481DB, c_48225, b_FD8A_5)
					break;
				case 2:
					FLT_REPORT4(FLT_MIS_CYL_BASE + 2, fl_524F8, c_481DB, c_48225, b_FD8A_6)
					break;
				case 3:
					FLT_REPORT4(FLT_MIS_CYL_BASE + 3, fl_52508, c_481DB, c_48225, b_FD8A_7)
					break;
				case 4:
					FLT_REPORT4(FLT_MIS_CYL_BASE + 4, fl_52518, c_481DB, c_48225, b_FD8A_8)
					break;
				case 5:
					FLT_REPORT4(FLT_MIS_CYL_BASE + 5, fl_52528, c_481DB, c_48225, b_FD8A_9)
					break;
#if SW_GEN >= 0x0110AB
				clr0:
					FLT_CLR(fault_bits_1, FLT_MIS_CYL_BASE);
#endif
				}
				cyl = 0;
				if (b_FD8A_4) cyl = 1;
				if (b_FD8A_5) cyl++;
				if (b_FD8A_6) cyl++;
				if (b_FD8A_7) cyl++;
				if (b_FD8A_8) cyl++;
				if (b_FD8A_9) cyl++;
				if (cyl >= 3) {
					fmon_fault_type = 8;
					FLT_REPORT(FLT_MIS_CYL_BASE + 7, fl_52548, b_FD8A_11)
				} else {
					FLT_REPORT(FLT_MIS_CYL_BASE + 7, fl_52548, b_FD8A_11)
				}
			}
		} else
			v_C45D--;
	} else
		v_C45D = 0x1E;
}

#if SW_GEN >= 0x0110AB
struct fdef_16 {
    uint8 b0;
    uint8 b1;
    uint8 pad[14];
};

struct fenv_s6 {
    uint8 x0, x1, x2, x3, f4, f5;
};

extern const struct fdef_16 c_52198_t[];    /* 0110C6: 0x52198 */
extern struct fenv_s6 v_s6_C248[];          /* 0110C6: 0xC248 */
extern struct fenv_s6 v_s6_C26C[];          /* 0110C6: 0xC26C */
extern struct fenv_s6 v_s6_C290[];          /* 0110C6: 0xC290 */
extern struct fenv_s6 v_s6_C2B4[];          /* 0110C6: 0xC2B4 */
extern uint8 v_C228[];                      /* 0110C6: 0xC228 */
extern uint8 fmem_active_cnt;               /* 0110C6: 0xC62F */
extern uint8 fmem_active_ids[];             /* 0110C6: 0xCD18 */
extern volatile uint16 i_FD82;              /* 0110C6: 0xFD82 */
extern bit b_FD20_2, b_FD20_3, b_FD20_4, b_FD20_5;
extern bit b_FD80_13, b_FD80_14, b_FD80_15;
extern bit b_FD82_2, b_FD82_3, b_FD82_4, b_FD82_5, b_FD82_7;
extern uint8 fmem_env_slot_find(uint8 k);                       /* 0110C6: 0x3BB70 */
extern bit flt_env_box_contains(uint8 *a, uint8 *b);            /* 0110C6: 0x3CE78 */
extern void n_3CF92(uint8 *p);                                  /* 0110C6: 0x3CF92 */

#define HEAL_ENV(T) \
    i_FD82 = T[j].f4; \
    if ((i_FD82 & 0x40) && b_FD82_5 && !b_FD82_4) { \
        if (b_FD82_3) { \
            if (flt_env_box_contains(v_C228, (uint8 *)(T + j)) && \
                    (((i_FD82 & 0x80) == 0 && b_FD80_14) || ((i_FD82 & 0x80) && b_FD80_15))) { \
                i_FD82 = (i_FD82 & 0xFFFC) | ((i_FD82 & 3) - 1); \
                if (!(i_FD82 & 3)) \
                    b_FD82_3 = 0; \
            } \
        } else if (flt_env_box_contains(v_C228, (uint8 *)(T + j)) && \
                   (((i_FD82 & 0x80) == 0 && b_FD80_14) || ((i_FD82 & 0x80) && b_FD80_15))) { \
            i_FD82 = i_FD82 & 0xFFFC; \
            if (!b_FD82_2) { \
                n_3CF92((uint8 *)(T + j)); \
                i_FD82 = T[j].f4; \
            } \
        } else if (!b_FD82_2 && --T[j].f5 == 0) { \
            n_3CF92((uint8 *)(T + j)); \
            i_FD82 = T[j].f4; \
        } \
        T[j].f4 = (uint8)i_FD82; \
    }

/* Fault memory healing step across active fault records and environment frames
 * (counterpart of MS43 fmem_heal). */
void f_3BC46(void) /* 0110C6: 0x3BC46 */
{
    struct fmon *p;
    uint8 j;
    uint8 t;
    uint8 i;

    for (i = 0; i < fmem_active_cnt; i++) {
        t = fmem_active_ids[i];
        p = v_C632 + t;
        if ((c_52198_t[t].b1 & 6) || (c_52198_t[t].b1 & 1) || (c_52198_t[t].b1 & 8)) {
            i_FD82 = p->st;
            if (b_FD82_5 && !b_FD82_4 && !(p->flags & 0x40) &&
                (t != FMEM_ACTIVE_ID_END || (b_FD20_4 && b_FD20_2 && b_FD20_3 && b_FD20_5))) {
                if (b_FD82_3) {
                    i_FD82 = (i_FD82 & 0xFFFC) | ((i_FD82 & 3) - 1);
                    if (!(i_FD82 & 3))
                        b_FD82_3 = 0;
                } else {
                    i_FD82 = i_FD82 & 0xFFFC;
                    if (!b_FD82_2)
                        b_FD82_7 = 0;
                }
                p->st = (uint8)i_FD82;
            }
        } else if (c_52198_t[t].b1 & 0x20) {
            if ((j = fmem_env_slot_find(t)) < 6) {
                HEAL_ENV(v_s6_C248)
                HEAL_ENV(v_s6_C26C)
                HEAL_ENV(v_s6_C290)
                i_FD82 = p->st;
                i_FD82 &= ~0x0F;
#if SW_GEN >= 0x0110C6
                i_FD82 |= (v_s6_C248[j].f4 | v_s6_C26C[j].f4 | v_s6_C290[j].f4) & 0x0C;
                if ((v_s6_C248[j].f4 & 3) > (v_s6_C26C[j].f4 & 3))
                    i_FD82 |= v_s6_C248[j].f4 & 3;
                else
                    i_FD82 |= v_s6_C26C[j].f4 & 3;
                if ((sint16)(i_FD82 & 3) < (v_s6_C290[j].f4 & 3))
                    i_FD82 = (i_FD82 & 0xFFFC) | (v_s6_C290[j].f4 & 3);
#else
                i_FD82 |= (v_s6_C248[j].f4 | v_s6_C26C[j].f4 | v_s6_C290[j].f4) & 0x0F;
#endif
                if (!b_FD82_2)
                    b_FD82_7 = 0;
                p->st = (uint8)i_FD82;
            }
        } else if (c_52198_t[t].b1 & 0x40) {
            if ((j = fmem_env_slot_find(t) - 6) < 4) {
                HEAL_ENV(v_s6_C2B4)
                i_FD82 = p->st;
                i_FD82 &= ~0x0F;
                i_FD82 |= v_s6_C2B4[j].f4 & 0x0F;
                if (!b_FD82_2)
                    b_FD82_7 = 0;
                p->st = (uint8)i_FD82;
            }
        }
    }
    b_FD80_13 = 0;
}
#endif

#if SW_GEN < 0x0110AB
struct fmon_25 {
    uint8 flags;
    uint8 pad[9];
    uint8 st;
    uint8 f0B;
};

extern struct fmon_25 s25_CD2E[];
extern uint8 v25_D384[];
extern uint8 v25_CA24;
extern uint8 v25_D4DA[];
extern uint8 v25_D4E3;
extern uint8 v25_D4FD;
extern uint8 v25_D4FE;
extern volatile uint16 i25_FD40;
extern bit b25_FD40_2, b25_FD40_3, b25_FD40_4, b25_FD40_5, b25_FD40_7;
extern bit b25_FD14_15, b25_FD16_0, b25_FD16_1, b25_FD16_2;
extern bit b25_FD5E_4, b25_FD5E_5, b25_FD5E_6;
extern const uint8 c25_52155[];
extern uint16 f_3BB70(uint8 id);
extern uint8 f_601F8(uint8 a, uint8 b);
extern uint8 f_606E2(uint8 a, uint8 b);

extern bit f_36F12(uint8 *a, struct fenv6_25 *b);

bit f_36F12(uint8 *a, struct fenv6_25 *b) /* 011025: 0x36F12 */
{
    if (b->f2 <= f_601F8(a[2], 12) &&
        a[0] <= f_601F8(b->f0, 12) &&
        b->f3 <= f_606E2(a[3], 0x73) &&
        a[1] <= f_606E2(b->f1, 0x73))
        return 1;
    return 0;
}

void f_3BC46(void) /* 0110C6: 0x3BC46 */
{
    struct fmon_25 *p;
    uint16 j;
    uint8 t;
    uint8 i;

    for (i = 0; i < v25_CA24; i++) {
        t = v25_D384[i];
        p = s25_CD2E + t;
        i25_FD40 = p->st;
        if ((c25_52155[t * 16] & 6) || (c25_52155[t * 16] & 1) || (c25_52155[t * 16] & 8)) {
            if (b25_FD40_5 && !b25_FD40_4 && !(p->flags & 0x40) &&
                (t != 0x4B || (b25_FD16_1 && b25_FD14_15 && b25_FD16_0 && b25_FD16_2))) {
                if (b25_FD40_3) {
                    i25_FD40 = (i25_FD40 & 0xFFFC) | ((i25_FD40 & 3) - 1);
                    if (!(i25_FD40 & 3))
                        b25_FD40_3 = 0;
                } else {
                    i25_FD40 = i25_FD40 & 0xFFFC;
                    if (!b25_FD40_2)
                        b25_FD40_7 = 0;
                }
            }
        } else if (c25_52155[t * 16] & 0x60) {
            j = f_3BB70(t);
            s25_D500[(uint8)j].f4 &= 0xFD;
            if (b25_FD40_5 && !b25_FD40_4 && !(p->flags & 0x40)) {
                if (b25_FD40_3) {
                    if (f_36F12(v25_D4DA, s25_D500 + (uint8)j) &&
                        ((v25_D4E3 & 0x30) == 0x30 || (v25_D4E3 & 0x30) == (s25_D500[(uint8)j].f4 & 0x30))) {
                        i25_FD40 = (i25_FD40 & 0xFFFC) | ((i25_FD40 & 3) - 1);
                        if (!(i25_FD40 & 3))
                            b25_FD40_3 = 0;
                    }
                } else if (f_36F12(v25_D4DA, s25_D500 + (uint8)j) &&
                           ((v25_D4E3 & 0x30) == 0x30 || (v25_D4E3 & 0x30) == (s25_D500[(uint8)j].f4 & 0x30))) {
                    i25_FD40 = i25_FD40 & 0xFFFC;
                    if (!b25_FD40_2) {
                        b25_FD40_7 = 0;
                        if ((uint8)(j = f_3BB70(t)) != 0xFF)
                            s25_D500[(uint8)j].f4 &= 0xCF;
                        if ((uint8)(j = f_3BB70(t)) != 0xFF) {
                            s25_D500[(uint8)j].f4 &= 0xFC;
                            s25_D500[(uint8)j].f0 = s25_D500[(uint8)j].f1 = s25_D500[(uint8)j].f2 = s25_D500[(uint8)j].f3 = s25_D500[(uint8)j].f5 = 0;
                        }
                    }
                } else if (!b25_FD40_2 && --s25_D500[(uint8)j].f5 == 0) {
                    p->st &= 0x70;
                    if (t == v25_D4FD) {
                        b25_FD5E_4 = 0;
                        b25_FD5E_5 = 0;
                        b25_FD5E_6 = 0;
                        v25_D4FE = 0;
                    }
                    if ((uint8)(j = f_3BB70(t)) != 0xFF)
                        s25_D500[(uint8)j].f4 &= 0xCF;
                    if ((uint8)(j = f_3BB70(t)) != 0xFF) {
                        s25_D500[(uint8)j].f4 &= 0xFC;
                        s25_D500[(uint8)j].f0 = s25_D500[(uint8)j].f1 = s25_D500[(uint8)j].f2 = s25_D500[(uint8)j].f3 = s25_D500[(uint8)j].f5 = 0;
                    }
                    i25_FD40 = p->st;
                }
            }
        }
        p->st = (uint8)i25_FD40;
    }
}
#endif

#if SW_GEN < 0x0110AB
struct fdef_16 {
    uint8 b0;
    uint8 b1;
    uint8 pad[14];
};
extern const struct fdef_16 c_52198_t[];    /* 0110C6: 0x52198 */
#endif
extern uint16 w_D00A[];                     /* 0110C6: 0xD00A */
extern bit b_FD06_0, b_FD1C_6;
extern void fmon_capture_env(uint8 n);      /* 0110C6: 0x3BA24 */

void f_24472(uint8 *rec, const struct fdef_16 *cfg) /* 0110C6: 0x24472 */
{
    uint8 st;
    uint8 idx;

    if (((st = rec[0x0A]) & 0x10) == 0 && (st & 0x20) != 0) {
        if ((cfg->b1 & 0x0F) != 0) {
            st |= 0x10;
#if SW_GEN >= 0x0110AB
            if (b_FD1C_6)
                st |= 0x80;
#endif
            idx = (uint8)(cfg - c_52198_t);
            if ((st & 3) == 3) {
                *(w_D00A + (idx >> 4)) &= ~(1 << (idx & 0x0F));
            } else {
                if (b_FD06_0 && (uint8)(cfg->b1 & 4))
                    st = (uint8)((0xFC & st) | 1);
                st |= (uint8)((3 & st) + 1);
                if ((st & 3) == 3) {
                    st |= 0x0C;
                    fmon_capture_env(idx);
                    *(w_D00A + (idx >> 4)) &= ~(1 << (idx & 0x0F));
                }
            }
        } else if (cfg->b1 == 0) {
            st |= 0x10;
        }
        rec[0x0A] = st;
    }
}

#if SW_GEN < 0x0110AB
extern uint8 v25_CA37, v25_CA36, v25_E060, v25_E05C, v25_CA32, v25_CA31, v25_CA30;
extern uint8 v25_CA8B, v25_E05F, v25_CA28, v25_CA2B, v25_CA25;
extern uint8 v25_CD2E[], v25_D40B[];
extern uint8 v25_F9E3, v25_F9F5, v25_F9F2, v25_F9F3, v25_F9F4, v25_F9FC, v25_E39D, v25_CCF6;
extern uint16 w25_C1A8, w25_C1B6, w25_C268, w25_C1E8, w25_D382, w25_FD78[], w25_C1E6;
extern bit b25_FD84_9, b25_FD6A_5, b25_FD68_9, b25_FD68_14, b25_FD80_1, b25_FD02_14, b25_FD3C_10;
extern void f25_2AB16(void);
extern void f25_20000(void);
extern void f25_362A4(void);
extern void f25_1D38C(void);

void f_19ECC(void) /* 011025: 0x19ECC */
{
    uint16 i;
    uint8 *p;

    v25_CA37 = 0;
    v25_CA36 = 0;
    if (b25_FD84_9) {
        b25_FD6A_5 = 1;
        w25_C1B6 = w25_C1A8;
        v25_E060 = 0;
        v25_E05C = 0;
        v25_CA32 = 0;
        v25_CA31 = 0;
        v25_CA30 = 0;
    }
    v25_CA8B = 0;
    b25_FD68_9 = 0;
    v25_E05F = 0;
    v25_CA28 = 0;
    v25_CA2B = 0;
    b25_FD68_14 = 0;
    if (b25_FD80_1) {
        w25_C268 = 0x4000;
        b25_FD02_14 = 0;
    }
    b25_FD3C_10 = 0;
    v25_CA24 = 0;
    v25_CA25 = 0;
    for (p = v25_CD2E; p < v25_D384; p++)
        *p = 0;
    for (i = 0; i < 0x87; i++)
        v25_D384[i] = 0;
    for (i = 0; i < 0x87; i++)
        v25_D40B[i] = 0;
    w25_D382 = w25_C1E8;
    for (i = 0; i < 9; i++)
        w25_FD78[i] = 0;
    w25_C1E6 = 0;
    v25_F9E3 = 0;
    v25_E27B = 0;
    v25_E27C = 0;
    v25_E34D = 0;
    v25_E34E = 0;
    f25_2AB16();
    v25_F9F5 = 0;
    v25_E39D = v25_F9F2 | v25_F9F3 | v25_F9F4 | v25_F9FC;
    v25_CCF6 = 0;
    f25_20000();
    f_3C7D6();
    f25_362A4();
    f25_1D38C();
}
#endif
