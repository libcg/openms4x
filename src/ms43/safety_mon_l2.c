/* Level-2 monitoring controller torque-plausibility and checkword update. */
#include "ms43.h"
#include "globals.h"
#include "protos.h"
#include "calobj.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "ramcheck.h"


/* mon_l2_torque_check (430069: 0x11A1A, 430037: 0x118DA): monitoring controller torque-plausibility and checkword update. */
extern uint8 pvs_av_mon2; /* 430069: 0x40064 */
extern uint8 pvs_cru_mon2; /* 430069: 0x40065 */
extern uint8 n_32_mon2; /* 430069: 0x40066 */
extern uint8 tqi_msr_mon2; /* 430069: 0x40067 */
extern uint8 tqi_amt_mon2; /* 430069: 0x40068 */
extern uint8 t_tqi_mon2; /* 430069: 0x40069 */
extern uint8 tco_mon2; /* 430069: 0x4006A */
extern uint8 maf_mon2; /* 430069: 0x4006B */
extern uint8 iga_igc_mon2; /* 430069: 0x4006C */
extern uint8 iga_egr_mon2; /* 430069: 0x4006D */
extern uint8 abc_tqi_av_mon2; /* 430069: 0x4006E */
extern uint8 abc_tqi_n_max_mon2; /* 430069: 0x4006F */
extern uint8 pvs_max_mon2; /* 430069: 0x40070 */
extern uint8 tqi_av_mon2; /* 430069: 0x40072 */
extern uint8 tqi_dif_mon2; /* 430069: 0x40073 */
extern volatile uint8 tqi_req_tot_mon2; /* 430069: 0x40071 */
extern uint8 tqi_dif_max_mon2; /* 430069: 0x40074 */
extern uint8 v_40075, v_40076, v_40077, v_40078;
extern uint16 t_iga_ch_mon2; /* 430069: 0x404FC */
extern uint16 v_404FE;
extern uint8 v_u8_404FE, v_404FF;
extern uint16 ans_mon2_test; /* 430069: 0xE0C2 */
extern uint16 sf_1_mon2; /* 430069: 0xFD86 */
extern uint16 sf_2_mon2; /* 430069: 0xFD88 */
extern uint16 state_iv_mon2; /* 430069: 0xFD8A */
extern const uint8 c_abc_inc_tqi_av_mon2; /* 430069: 0x70A74 */
extern const uint8 c_abc_inc_tqi_n_max_mon2; /* 430069: 0x70A75 */
extern const uint8 c_abc_max_tqi_av_mon2; /* 430069: 0x70ABF */
extern const uint8 c_abc_max_tqi_n_max_mon2; /* 430069: 0x70AC0 */
extern const uint8 c_eff_iga_lim_mon2; /* 430069: 0x70B4D */
extern const uint8 c_mon2; /* 430069: 0x70BDD */
extern const uint8 c_n_max_mtc_lih_thd_mon2; /* 430069: 0x70C08 */
extern const uint8 c_t_tqi_mon2; /* 430069: 0x70CCD */
extern const uint8 c_tqi_msr_ofs_mon2; /* 430069: 0x70D69 */
extern const uint8 c_tqi_sp_dec_max_mon2; /* 430069: 0x70D6A */
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_5, b_FD86_6, b_FD86_7;
extern bit b_FD86_8, b_FD86_9, b_FD86_10, b_FD86_11, b_FD86_13, b_FD86_14, b_FD86_15;
extern bit b_FD88_10, b_FD88_11, b_FD88_12, b_FD88_13, b_FD88_14, b_FD88_15;

extern uint8 tab_curve_u8_idx(uint32 tab);
extern uint8 tab_map_u8(uint32 tab);
extern uint8 f_5115E(uint8 a, sint8 b);
extern uint8 f_51A16(uint8 a, uint8 b);
extern bit add_sat_u8_flag(uint8 *p, uint16 pad, uint8 inc, uint8 lim);
extern void dec_u8_sat(uint8 *p, uint16 pad);

/* Level-2 safety monitor torque/load plausibility check. */
void mon_l2_torque_check(void) /* 430069: 0x11A1A */
{
    uint16 cnt;
    uint16 avg;
    uint8 lim;
    uint8 dif;
#if SW_GEN >= 430055
    auto uint8 a;
    auto uint8 b;
#else
    auto uint8 b;
    auto uint8 a;
#endif
    auto uint16 ramp;
    auto uint8 tmr;

    tab_axis_x_u8_idx(0x001D0000UL, tst_rec_idx_mon2);
    pvs_av_mon2 = tab_curve_u8_idx(id_pvs_av_mon2__idx);
    pvs_cru_mon2 = tab_curve_u8_idx(id_pvs_cru_mon2__idx);
    n_32_mon2 = tab_curve_u8_idx(id_n_32_mon2__idx);
    tqi_msr_mon2 = tab_curve_u8_idx(id_tqi_msr_mon2__idx);
#if SW_GEN >= 430055
    tqi_amt_mon2 = tab_curve_u8_idx(id_tqi_amt_mon2__idx);
#endif
    v_404FF = tab_curve_u8_idx(id_tqi_sp_mon2__idx);
    tqi_sp_mon2_u8 = 0;
    t_tqi_mon2 = tab_curve_u8_idx(id_t_tqi_mon2__idx);
    tco_mon2 = tab_curve_u8_idx(id_tco_mon2__idx);
    maf_mon2 = tab_curve_u8_idx(id_maf_mon2__idx);
    iga_igc_mon2 = tab_curve_u8_idx(id_iga_igc_mon2__idx);
    iga_egr_mon2 = tab_curve_u8_idx(id_iga_egr_mon2__idx);
    t_iga_ch_mon2 = f_50454(id_t_iga_ch_mon2__idx);
    abc_tqi_av_mon2 = tab_curve_u8_idx(id_abc_tqi_av_mon2__idx);
    abc_tqi_n_max_mon2 = tab_curve_u8_idx(id_abc_tqi_n_max_mon2__idx);
    state_iv_mon2 = f_50454(id_state_iv_mon2__idx);
    sf_1_mon2 = f_50454(id_sf_1_mon2__idx);
    sf_2_mon2 = f_50454(id_sf_2_mon2__idx);

    ramp = v_404FE;
    tmr = t_tqi_mon2;

    if (lv_tqi_mon_act_mon2) {
        if (pvs_cru_mon2 > pvs_av_mon2) {
            f_50060(ldp_n_32_mon__tqi_max_mon2, n_32_mon2);
            tab_axis_y_u8(ldp_pvs_max_mon__tqi_max_mon2, pvs_cru_mon2);
            a = tab_map_u8(ip_tq_max_mon2);
            pvs_max_mon2 = pvs_cru_mon2;
        } else {
            f_50060(ldp_n_32_mon__tqi_max_mon2, n_32_mon2);
            tab_axis_y_u8(ldp_pvs_max_mon__tqi_max_mon2, pvs_av_mon2);
            a = tab_map_u8(ip_tq_max_mon2);
            pvs_max_mon2 = pvs_av_mon2;
        }

        f_50060(ldp_n_32_mon__tq_loss_mon2, n_32_mon2);
        tab_axis_y_u8(ldp_tco_mon__tq_loss_mon2, tco_mon2);
        a = add_u8_sat(a, tab_map_u8(ip_tq_loss_mon2));

        if (a > add_u8_sat(tqi_msr_mon2, c_tqi_msr_ofs_mon2))
            ;
        else
            a = add_u8_sat(tqi_msr_mon2, c_tqi_msr_ofs_mon2);
        tqi_req_tot_mon2 = a;
#if SW_GEN >= 430055
        if (a > add_u8_sat(tqi_amt_mon2, c_tqi_msr_ofs_mon2))
            ;
        else
            a = add_u8_sat(tqi_amt_mon2, c_tqi_msr_ofs_mon2);
        tqi_req_tot_mon2 = a;
#endif

        if (((uint16)a << 8) >= ramp) {
            ramp = (uint16)a << 8;
            tmr = c_t_tqi_mon2;
        } else if (tmr != 0) {
            tmr--;
        } else {
            ramp = sub_u16_sat(ramp, (uint16)c_tqi_sp_dec_max_mon2 << 4);
            if (ramp < ((uint16)a << 8))
                ramp = (uint16)a << 8;
        }
        v_404FE = ramp;
        t_tqi_mon2 = tmr;
    }

    cnt = t_iga_ch_mon2;
    if (lv_tqi_mon_act_mon2) {
        f_50060(ldp_n_32__iga_ref_mon2, n_32_mon2);
        tab_axis_y_u8(ldp_maf__iga_ref_mon2, maf_mon2);
        b = f_5115E(tab_map_u8(ip_iga_ref_mon2), (sint8)(iga_egr_mon2 - 0x80));

        v_40077 = (uint8)(avg = ~((uint16)(iga_igc_mon2 + iga_igc_mon2 + iga_igc_mon2 + iga_igc_mon2 + iga_igc_mon2 + iga_igc_mon2) / 6));
        v_40078 = b;
        if ((uint8)avg > b)
            b = 0;
        else
            b -= (uint8)avg;
        v_40075 = b;

        f_50060(ldp_iga_dif_av__eff_iga_mon2, b);
        b = tab_curve_u8(ip_eff_iga_mon2);
        v_40076 = b;

        if (cnt == 0 || !lv_ch_act_iga_mon2) {
            if (b > c_eff_iga_lim_mon2)
                ;
            else
                b = c_eff_iga_lim_mon2;
        }
        if (cnt != 0 && !lv_es_mon2 && !lv_st_mon2)
            cnt--;

        f_50060(ldp_n_32__tqi_ref_mon2, n_32_mon2);
        tab_axis_y_u8(ldp_maf__tqi_ref_mon2, maf_mon2);
        b = f_51A16(b, tab_map_u8(ip_tqi_ref_mon2));
        tqi_av_mon2 = b;
        t_iga_ch_mon2 = cnt;
    }

    if (lv_tqi_mon_act_mon2) {
        tqi_dif_mon2 = dif = sub_u8_sat(tqi_av_mon2, v_404FF);
        f_50060(ldp_n_32__tqi_dif_max_mon2, n_32_mon2);
        tab_axis_y_u8(ldp_tqi_sp__tqi_dif_max_mon2, v_404FF);
        tqi_dif_max_mon2 = lim = tab_map_u8(ip_tqi_dif_max_mon2);
        if (dif > lim) {
            if (add_sat_u8_flag(&abc_tqi_av_mon2, 0, c_abc_inc_tqi_av_mon2, c_abc_max_tqi_av_mon2))
                lv_err_tqi_av_mon2 = 1;
        } else {
            dec_u8_sat(&abc_tqi_av_mon2, 0);
        }
    }

    if (lv_n_lim_etc_mon2 && (state_iv_mon2 & 0x003F) && n_32_mon2 > c_n_max_mtc_lih_thd_mon2) {
        if (add_sat_u8_flag(&abc_tqi_n_max_mon2, 0, c_abc_inc_tqi_n_max_mon2, c_abc_max_tqi_n_max_mon2))
            lv_err_tqi_n_max_mon2 = 1;
    } else {
        dec_u8_sat(&abc_tqi_n_max_mon2, 0);
    }

    if ((lv_err_pvs_mon2 | lv_err_maf_mon2) || (lv_err_n_32_mon2 | lv_err_tqi_n_max_mon2) ||
        (lv_err_tqi_isc_mon2 | lv_err_tqi_av_mon2) || (lv_err_conv_mon2 | lv_err_tq_loss_mon2) ||
        (lv_err_tps_mon2 | b_FD86_9)) {
        lv_off_mtc_mon2 = 1;
        if ((lv_err_tqi_n_max_mon2 | b_FD86_9) || b_FD86_10) {
            lv_off_iv_mon2 = 1;
            if (lv_err_tqi_n_max_mon2)
                lv_off_mtc_iv_mu_mon2 = 1;
        } else {
            lv_n_lim_req_mon2 = 1;
        }
    } else if (b_FD86_10) {
        lv_err_tran_ena_mon2 = 1;
        lv_off_mtc_mon2 = 1;
        lv_off_iv_mon2 = 1;
    } else if (lv_err_tran_ena_mon2) {
        lv_off_mtc_mon2 = 0;
        lv_off_iv_mon2 = 0;
        lv_err_tran_ena_mon2 = 0;
    }

    if (c_mon2) {
        ans_mon2 = (v_404FE - tqi_av_mon2 + pvs_max_mon2 + pvs_cru_mon2 + tqi_msr_mon2
#if SW_GEN >= 430055
                  + tqi_amt_mon2
#endif
                  + abc_tqi_av_mon2 + ((uint16)abc_tqi_n_max_mon2 << 8)) ^ sf_2_mon2;
    } else {
        ans_mon2 = tst_rec_idx_mon2;
        ans_mon2_test = (v_404FE - tqi_av_mon2 + pvs_max_mon2 + pvs_cru_mon2 + tqi_msr_mon2
#if SW_GEN >= 430055
                  + tqi_amt_mon2
#endif
                  + abc_tqi_av_mon2 + ((uint16)abc_tqi_n_max_mon2 << 8)) ^ sf_2_mon2;
    }
}

/* mon_l2_ign_tq_limit: the mirrored pair tqi_av_mon/v_40014 and t_iga_ch_mon/v_404C4 (a mismatch sets mon_l2_fault_latch, clears mon_l2_fault_latch_inv);
   with lv_tqi_mon_act_mon the byte from the maps over mon_l2_rpm_cmp/maf_mon, less the mean of iga_cyl_1_u8_arr, its limit c_eff_iga_lim_mon and
   countdown t_iga_ch_mon; x_E007 marks entry (+5) and exit (<<1). */
extern const uint8 c_eff_iga_lim_mon; /* 430069: 0x712F1 */
void mon_l2_ign_tq_limit(void) /* 430069: 0x523AE; name inferred */
{
	uint16 n;
	uint8 m, a;

	x_E007 += 5;
	if ((uint8)~v_40014 != tqi_av_mon) {
		mon_l2_fault_latch = 1;
		mon_l2_fault_latch_inv = 0;
	}
	n = t_iga_ch_mon;
	if (~v_404C4 != t_iga_ch_mon) {
		mon_l2_fault_latch = 1;
		mon_l2_fault_latch_inv = 0;
	}
	if (lv_tqi_mon_act_mon) {
		tab_axis_x_u8(ldp_n_32__iga_ref_mon, mon_l2_rpm_cmp);
		tab_axis_y_u8(ldp_maf__iga_ref_mon, maf_mon);
		a = add_u8_s16_sat(tab_map_u8(ip_iga_ref_mon), 0);
		m = ~((uint16)(iga_cyl_1_u8_arr[0] + iga_cyl_1_u8_arr[1] + iga_cyl_1_u8_arr[2] + iga_cyl_1_u8_arr[3] +
		       iga_cyl_1_u8_arr[4] + iga_cyl_1_u8_arr[5]) / 6);
		if (m > a)
			a = 0;
		else
			a -= m;
		tab_axis_x_u8(ldp_iga_dif_av__eff_iga_mon, a);
		a = tab_curve_u8(ip_eff_iga_mon);
		if (n == 0 || !lv_ch_act_iga) {
			if (a > c_eff_iga_lim_mon) {
			} else
				a = c_eff_iga_lim_mon;
		}
		if (n != 0 && !opst_stop && !opst_start)
			n--;
		tab_axis_x_u8(ldp_n_32__tqi_ref_mon, mon_l2_rpm_cmp);
		tab_axis_y_u8(ldp_maf__tqi_ref_mon, maf_mon);
		a = mul_hi_shr7_u8(a, tab_map_u8(ip_tqi_ref_mon));
		tqi_av_mon = a;
		v_40014 = ~a;
		if (a != tqi_av_mon) {
			mon_l2_fault_latch = 1;
			mon_l2_fault_latch_inv = 0;
		}
		t_iga_ch_mon = n;
		v_404C4 = ~n;
		if (n != t_iga_ch_mon) {
			mon_l2_fault_latch = 1;
			mon_l2_fault_latch_inv = 0;
		}
	}
	x_E007 = x_E007 << 1;
}

/* mon_l2_load_limit_step: the mirrored pairs tqi_sp_mon/v_406AE (a 16-bit level) and v_400B1/v_400B2 (its hold counter); with
   lv_tqi_mon_act_mon the byte from two maps (combined by add_u8_sat, then at least add_u8_sat of tqi_msr_mon and, in 430069, of
   tqi_amt_mon with c_tqi_msr_ofs_mon) into tqi_req_tot_mon; the level follows it up at once, holds for c_t_tqi_mon passes, then falls by
   c_tqi_sp_dec_max_mon * 16 per pass, not below it. x_E007 marks entry (+7) and exit (<<1). */
extern const uint8 c_tqi_msr_ofs_mon; /* 430069: 0x7130A */
extern const uint8 c_t_tqi_mon; /* 430069: 0x71303 */
extern const uint8 c_tqi_sp_dec_max_mon; /* 430069: 0x7130B */
/* at least add_u8_sat(a, c_tqi_msr_ofs_mon), spelled as the stock keeps it (an empty then-arm) */
#define MAX_F51174(v, a) if ((v) > add_u8_sat(a, c_tqi_msr_ofs_mon)) { } else (v) = add_u8_sat(a, c_tqi_msr_ofs_mon)
void mon_l2_load_limit_step(void) /* 430069: 0x53A3A; name inferred */
{
	uint16 lim;
#if SW_GEN >= 430055
	uint8 w;
#endif
	uint8 cnt, v;

	x_E007 += 7;
	lim = tqi_sp_mon;
	if ((uint16)~v_406AE != tqi_sp_mon)
		COPY_CHECK_FAIL();
	cnt = v_400B1;
	if ((uint8)~v_400B2 != v_400B1)
		COPY_CHECK_FAIL();
	if (lv_tqi_mon_act_mon) {
		tab_axis_x_u8(ldp_n_32_mon__tqi_max_mon, mon_l2_rpm_cmp);
		if (pvs_cru_mon > pvs_av_mon) {
			tab_axis_y_u8(ldp_pvs_max_mon__tqi_max_mon, pvs_cru_mon);
		} else {
			tab_axis_y_u8(ldp_pvs_max_mon__tqi_max_mon, pvs_av_mon);
		}
		v = tab_map_u8(ip_tq_max_mon);
		tab_axis_x_u8(ldp_n_32_mon__tq_loss_mon, mon_l2_rpm_cmp);
		tab_axis_y_u8(ldp_tco_mon__tq_loss_mon, tco_mon);
#if SW_GEN >= 430055
		v_400AE = w = tab_map_u8(ip_tq_loss_mon);
		v = add_u8_sat(v, w);
		(void)tqi_max_mon;
		if ((uint8)~v_400B4 != tqi_max_mon)
			COPY_CHECK_FAIL();
		tqi_max_mon = v;
		v_400B4 = ~v;
		if (v != tqi_max_mon)
			COPY_CHECK_FAIL();
		MAX_F51174(v, tqi_msr_mon);
		tqi_req_tot_mon = v;
		MAX_F51174(v, tqi_amt_mon);
		tqi_req_tot_mon = v;
#else
		v = add_u8_sat(v, tab_map_u8(ip_tq_loss_mon));
		MAX_F51174(v, tqi_msr_mon);
		tqi_req_tot_mon = v;
#endif
		if (((uint16)v << 8) >= lim) {
			lim = (uint16)v << 8;
			cnt = c_t_tqi_mon;
		} else if (cnt != 0)
			cnt--;
		else {
			lim = sub_u16_sat(lim, (uint16)c_tqi_sp_dec_max_mon << 4);
			if (lim < ((uint16)v << 8))
				lim = (uint16)v << 8;
		}
	}
	tqi_sp_mon = lim;
	v_406AE = ~lim;
	if (lim != tqi_sp_mon)
		COPY_CHECK_FAIL();
	v_400B1 = cnt;
	v_400B2 = ~cnt;
	if (cnt != v_400B1)
		COPY_CHECK_FAIL();
	x_E007 += x_E007;
}
#undef MAX_F51174

void mon_l2_init_mirrors(void) /* 430069: 0x5353A; name inferred */
{
	x_E7D8 = 0;
	x_E7DB = 0xFF;
	x_E7D9 = 0;
	x_E7DC = 0xFF;
	x_E7DA = 0x55;
}

/* mon_l2_fault_env_check: fault environment and safety-bit monitor. Fills the environment bytes envd_0_mon..envd_3_mon for the pending
   fault reports, reports faults 148..150, then checks every safety bit against its inverted marker in i_FDFE
   (mon_l2_fault_latch / mon_l2_fault_latch_inv on a mismatch), recomputes lv_igk_mon, lv_n_lim_etc_mon..15, lv_err_v_ref_2_mon..2 with their markers, refreshes
   pvs_av_mon and its inverted copy v_4007E, and ORs the fault-inhibit bytes into cyl_fuel_cut_mask. */
extern uint8 pvs_av_mon; /* 430069: 0x4007D */
extern uint8 t_cru_inh_mon; /* 430069: 0x4004D */
extern uint8 t_msr_inh_mon; /* 430069: 0x40036 */
extern uint8 maf_mon; /* 430069: 0x40059 */
extern uint8 v_tps_1_mon; /* 430069: 0x40057 */
extern uint8 v_tps_2_mon; /* 430069: 0x40058 */
extern uint8 tqi_av_mon; /* 430069: 0x40013 */
extern uint8 mon_l2_rpm_cmp, v_404F5, x_E59D;
extern sint16 i_FDD4;
extern const uint16 c_v_tps_1_lih_mon; /* 430069: 0x712D6 */
extern const uint16 c_v_tps_2_lih_mon; /* 430069: 0x712D8 */
extern const uint8 c_pv_pvs_slop_mon; /* 430069: 0x712F7 */
extern const uint8 c_6DD46[], c_6DD5C[], c_6DD72[];
extern bit b_FD16_5;
void mon_l2_fault_env_check(void) /* 430069: 0x535D8; name inferred */
{
	uint8 v;

#if SW_GEN >= 430055   /* 430037 has no environment block 8 */
	if (lv_amt_inh_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 8;
		envd_1_mon = tqi_amt_mon;
		envd_2_mon = state_err_amt_mon;
		envd_3_mon = vb_adc_raw;
	}
#endif
	if (lv_cru_inh_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 7;
		envd_1_mon = x_E377;
		envd_2_mon = t_cru_inh_mon;
		envd_3_mon = lv_brake_mon;
	}
	if (lv_msr_inh_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 6;
		envd_1_mon = t_msr_inh_mon;
		envd_2_mon = tqi_msr_mon;
		envd_3_mon = vb_adc_raw;
	}
	if (lv_err_maf_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 5;
		envd_1_mon = mon_l2_rpm_cmp;
		envd_2_mon = maf_mon;
		envd_3_mon = v_404F5;
	}
	if (lv_err_tps_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 4;
		envd_1_mon = ram_tps_av >> 6;
		envd_2_mon = v_tps_1_mon;
		envd_3_mon = v_tps_2_mon;
	}
	if (lv_err_pvs_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 3;
		envd_1_mon = pvs_av_hi;
		envd_2_mon = (x_E532 & 0x03FF) >> 2;
		envd_3_mon = (x_E52A & 0x03FF) >> 2;
	}
	if (lv_err_n_32_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 2;
		envd_1_mon = mon_l2_rpm_cmp;
		envd_2_mon = x_E59D;
		envd_3_mon = ecu_sys_state;
	}
	if (lv_err_conv_mon) {
		fmon_fault_type = 8;
		envd_0_mon = 1;
		envd_1_mon = x_E012;
		envd_2_mon = x_E010;
		envd_3_mon = vb_adc_raw;
	}
	FLT_REPORT(FLT_148, c_6DD46, b_FDC4_4)
	if (lv_err_tqi_av_mon) {
		fmon_fault_type = 8;
		envd_0_mon = mon_l2_rpm_cmp;
		envd_1_mon = v_406AD;
		envd_2_mon = tqi_av_mon;
		envd_3_mon = pvs_av_mon;
	}
	FLT_REPORT(FLT_149, c_6DD5C, b_FDC4_5)
	if (lv_err_tqi_n_max_mon) {
		fmon_fault_type = 8;
		envd_0_mon = mon_l2_rpm_cmp;
		envd_1_mon = (i_FDD4 >> 6) & 6;
		envd_2_mon = pvs_av_mon;
		envd_3_mon = ecu_sys_state;
	}
	FLT_REPORT(FLT_150, c_6DD72, b_FDC4_6)

	if (lv_igk_mon ^ !b_FDFE_6)
		COPY_CHECK_FAIL();
	if (lv_n_lim_etc_mon ^ !b_FDFE_7)
		COPY_CHECK_FAIL();
	if (lv_tqi_mon_act_mon ^ !b_FDFE_1)
		COPY_CHECK_FAIL();
	if (flag_igk_on) {
		lv_igk_mon = 1;
		b_FDFE_6 = 0;
		if (!lv_igk_mon)
			COPY_CHECK_FAIL();
	} else {
		CHK(lv_igk_mon, b_FDFE_6)
	}
	if (!lv_igk_mon || lv_n_lim_req_mon || lv_n_lim_etc_lih || lv_n_lim_etc_lih_rev
	    || ((lv_tps_err || flt_vanos_in_stage || flt_vanos_ex_stage || b_FDBA_0 || lv_mtc_cur_off) && pv_av_mon == 0)
	    || (lv_mtc_cur_off && ((x_E536 & 0x03FF) > c_v_tps_1_lih_mon || (x_E534 & 0x03FF) < c_v_tps_2_lih_mon))) {
		lv_n_lim_etc_mon = 1;
		b_FDFE_7 = 0;
		if (!lv_n_lim_etc_mon)
			COPY_CHECK_FAIL();
	} else {
		CHK(lv_n_lim_etc_mon, b_FDFE_7)
	}
	if (lv_igk_mon && !lv_mtc_cur_off && !flt_vanos_any && !b_FDBE_15 && !b_FD16_5) {
		lv_tqi_mon_act_mon = 1;
		b_FDFE_1 = 0;
		if (!lv_tqi_mon_act_mon)
			COPY_CHECK_FAIL();
	} else {
		CHK(lv_tqi_mon_act_mon, b_FDFE_1)
	}
	if (lv_err_tqi_isc_mon ^ !b_FDFE_8)
		COPY_CHECK_FAIL();
	CHK(lv_err_tqi_isc_mon, b_FDFE_8)
	if (lv_brake_mon ^ !b_FDFE_2)
		COPY_CHECK_FAIL();
	if (lv_err_v_ref_1_mon ^ !b_FDFE_3)
		COPY_CHECK_FAIL();
	if (lv_err_v_ref_2_mon ^ !b_FDFE_4)
		COPY_CHECK_FAIL();
	if ((uint8)~v_4007E != pvs_av_mon)
		COPY_CHECK_FAIL();
	if (b_FDD6_1 || (b_FDD6_5 ^ b_FD1A_13) || flt_brake_sw_plaus) {
		lv_brake_mon = 1;
		b_FDFE_2 = 0;
		if (!lv_brake_mon)
			COPY_CHECK_FAIL();
	} else {
		CHK(lv_brake_mon, b_FDFE_2)
	}
	CHK(lv_err_v_ref_1_mon, b_FDFE_3)
	CHK(lv_err_v_ref_2_mon, b_FDFE_4)
	v = mul_hi_shr7_u8(pv_av_mon, c_pv_pvs_slop_mon);
	pvs_av_mon = v;
	v_4007E = ~v;
	if (v != pvs_av_mon)
		COPY_CHECK_FAIL();
	if (lv_err_tq_loss_mon ^ !b_FDFE_5)
		COPY_CHECK_FAIL();
	CHK(lv_err_tq_loss_mon, b_FDFE_5)
#if SW_GEN >= 430055
	if (lv_off_iv_mon)
		fcut_req_mon_l2_b = 0x3F;
	else
		fcut_req_mon_l2_b = 0;
	cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else   /* fcut_req_misfire_cat, fcut_req_mon_l2_b: 430069 only; 430037 keeps this inhibit in fcut_req_mon_l2_a */
	if (lv_off_iv_mon)
		fcut_req_mon_l2_a = 0x3F;
	else
		fcut_req_mon_l2_a = 0;
	cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
}
