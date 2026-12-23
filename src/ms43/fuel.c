/* fuel.c - fuel: injection time, adaptations, warm-up enrichment, fuel cut */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "e4bc.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

/* b_FD4E_4/5: v_4046D valid (below U8_MAX) and its sub_u8_sat threshold reached by tco; shared by tipr_calc and warmup_enrich */
#define UPDATE_FD4E_45() \
    if (v_4046D < U8_MAX && sub_u8_sat(v_4046D, c_tco_dif_max_rest) <= tco) \
    { \
        b_FD4E_4 = 1; \
        b_FD4E_5 = 1; \
    } \
    else \
    { \
        b_FD4E_4 = 0; \
        b_FD4E_5 = 0; \
    }

#define U8_SQ   0xFE01      /* U8_MAX * U8_MAX: 1.0 * 1.0 in 8-bit fractions */

/* inline bit functions. the terms are written as the bits themselves;
   bits known from a BSET/BCLR just before are folded by the compiler. */
inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

/* long arithmetic with MD read-backs */
struct ab { uint32 a; uint32 b; };

struct ch5a {
    uint16 w0, w2, w4, w6;
    uint16 w8;
    uint16 wA;
    uint16 wC;
    uint16 wE, w10, w12, w14;
    uint16 w16;
    uint8 pad18[VSEL(0xB1, 0xAC) - 0x18];
    uint8 bB1;
    uint8 pad[VSEL(0xC4, 0xBE) - VSEL(0xB2, 0xAD)];
    uint8 bC4;
    uint8 bC5;
    uint8 pad2[0xCE - 0xC6];
    uint8 bCE;
};

struct ch5d { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 wA; uint16 wC; uint16 wE; uint16 w10;
              uint16 w12; uint16 w14; uint8 pad16[VSEL(0x9F, 0x9A)]; uint8 bB5; };

struct ch59 { uint16 w[9]; uint16 w12; uint16 pad14[VSEL(0x28, 0x26)]; uint16 w64; uint16 pad66[VSEL(0x32, 0x31)]; uint16 wCA;
              uint16 padCC[0x38]; uint16 w13C; };

extern const far_uint16 id_pat_fcut__nr_pat[]; /* 430069: 0x7930A */
extern const struct ab c_6FDBE[3], c_6FDCE[3];
extern const uint16 c_crlc_sum_ti_ad_add;      /* 430069: 0x70100 */
extern const uint16 c_cycnr_hys_puc;           /* 430069: 0x70122 */
extern const uint16 c_cycnr_hys_puc_st;        /* 430069: 0x70124 */
extern const uint16 c_cycnr_st_tipr_fac_st_es; /* 430069: 0x70126 */
extern const uint16 c_lam_max;                 /* 430069: 0x706FA */
extern const uint16 c_lam_min;                 /* 430069: 0x706FE */
extern const uint16 c_lam_min_cp;              /* 430069: 0x70700 */
extern const uint16 c_n_ti_ad_add_max;
extern const uint16 c_t_max_ecu; /* 430069: 0x708D2 */
extern const uint16 c_ti_ad_add_max;
extern const uint16 c_ti_ad_add_min;
extern const uint16 c_ti_ad_add_mmv_dif; /* 430069: 0x7094E */
extern const uint32 c_6FDB2, c_6FDB8;
extern const uint8 c_6CFD4[];
extern const uint8 c_6CFE0[];
extern const uint8 c_6CFE8[];
extern const uint8 c_6CFF0[];
extern const uint8 c_6D008[];
extern const uint8 c_6D014[];
extern const uint8 c_6D03C[];
extern const uint8 c_conf_cru_main_swi;
extern const uint8 c_conf_tipr_end;     /* 430069: 0x70B29 */
extern const uint8 c_crlc_saf_kgh;      /* 430069: 0x70B39 */
extern const uint8 c_fac_egy_dew_stop;  /* 430069: 0x70B67 */
extern const uint8 c_n_hys_max_puc;     /* 430069: 0x70BE8 */
extern const uint8 c_n_hys_max_puc_dri; /* 430069: 0x70BE9 */
extern const uint8 c_n_hys_puc_st;      /* 430069: 0x70BEA */
extern const uint8 c_t_mtc_isa_off;     /* 430069: 0x70CAE */
extern const uint8 c_t_n_ecf_ast;       /* 430069: 0x70CB3 */
extern const uint8 c_tco_dif_max_rest;  /* 430069: 0x70CDD */
extern const uint8 c_tco_min_puc_st;    /* 430069: 0x70D07 */
extern const uint8 c_tco_st_min_ron;    /* 430069: 0x70D18 */
extern const uint8 c_tco_ti_ad_min;     /* 430069: 0x70D26 */
extern const uint8 c_tco_tipr_syn;      /* 430069: 0x70D27 */
extern const uint8 c_v_fuc_h;           /* 430069: 0x70D6C */
extern const uint8 c_v_fuc_l;           /* 430069: 0x70D6D */
extern const uint8 c_t_tqi_mon;         /* 430069: 0x71303 */
extern bit P8_FFD4_2, DP8_FFD6_2;
extern sint8 v_s8_400EC;
extern uint16 n_engine, x_E13A, e_F164, i_F9C0[0x42], CC18_FE64, CCM4_FF22;
extern uint8 x_u8_E000, v_40101, tia, v_404C0;
extern volatile uint16 e_F052, i_FD98;

extern uint8 sub_u8_sat(uint16 v, uint16 n);
extern uint8 tab_dcurve_b_u8(const uint8 *t, uint16 x);
extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);
extern uint8 ee_read_block(uint16 a, uint16 b, uint16 c);
extern uint16 fuel_adapt_ratio_scale(struct ch5a *p);
extern void lam_ctl_limit(struct ch5a *p);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern sint16 clamp_s16(uint16 a, uint16 b, uint16 c);

#if SW_VERSION == 430037
inline bit any2(bit a, bit b) { return a || b; }
#endif

void crlc_saf_calc(void) /* 430069: 0x16B3A; name inferred */
{
    if (b_FD78_4) {
        x_E138 = (uint16)(x_E512 / x_E51A);
        x_E512 = 0;
        x_E51A = 0;
    } else {
        x_E138 = (uint16)(x_E516 / x_E51C);
        x_E516 = 0;
        x_E51C = 0;
    }
    x_E13A = lerp_u16(x_E13A, x_E138, (uint16)c_crlc_saf_kgh << 8);
}

/* fuel_rpm_accum_event_push (430069: 0x1887A; 430037: 0x1809E): adds the engine speed >> 4 (saturated) to v_40676, then, unless
   opst_start, stores 0x23 in the task_q_lo_buf ring at task_q_lo_wr, advances task_q_lo_wr (mod 32) and, when it catches task_q_lo_rd,
   sets b_FD84_8 and advances task_q_lo_rd.  Always ends with x_E3FE = 5. */
void fuel_rpm_accum_event_push(void) /* 430069: 0x1887A */
{
	if (!opst_stop) {
		v_40676 = f_51184(v_40676, x_E324 >> 4);
		if (!opst_start) {
			task_q_lo_buf[task_q_lo_wr] = 0x23;
			task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
			if (task_q_lo_wr == task_q_lo_rd) {
				b_FD84_8 = 1;
				task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
			}
		}
	}
	x_E3FE = 5;
}

/* Set fuel sub-state x_E3FE to 5. */
void fuel_state_xe3fe_set5(void) /* 430069: 0x188CC */
{
    x_E3FE = 5;
}

void dew_egy_fac_calc(void) /* 430069: 0x18FB4; name inferred */
{
    if (teg_dew_b2_dry)
        v_4068A = 0;
    else
        v_4068A = add_u16_sat(v_4068A, mulfrac_u16(v_4069C, (uint16)c_fac_egy_dew_stop << 8));
    if (teg_dew_b1_dry)
        v_40688 = 0;
    else
        v_40688 = add_u16_sat(v_40688, mulfrac_u16(v_40690, (uint16)c_fac_egy_dew_stop << 8));
}

void fuc_v_range_check(void) /* 430069: 0x2449A; name inferred */
{
    v_40170 = ADC_BYTE(adc_v_fuc);
    if (v_40170 > c_v_fuc_h)
        b_FD28_0 = 0;
    else if (v_40170 < c_v_fuc_l)
        b_FD28_0 = 1;
}

/* far calibration objects read by warmup_enrich (start-up initialisation) */
void warmup_enrich(void) /* 430069: 0x2A1F2; name inferred */
{
#if SW_VERSION == 430069
    b_FD2A_14 = 1;
#endif
    b_FD2E_2 = 1;
    opst_stop = 0;
    opst_start = 1;
    opst_idle = 0;
    opst_part_load = 0;
    opst_overrun = 0;
    opst_puc = 0;
    warmup_enrich_stage = 2;
    _bfld(sys_flags_fd9a, 0x07, 0x01);
    i_FD98 = i_FD98;
    sa_tco_dif_check();
    v_408F8 = 0x89D0;
    v_40430 = toil;
    tco_st = tco;
    v_401A4 = tia;
    b_FD2C_15 = flt_tco_model_ok;
    if (b_FD1C_4)
        v_4043A = tco_raw;
    km_ctr_update();
    tab_axis_x_u8(ldpm_tco_14, tco);
    tab_axis_y_u8(ldpm_tco_st_10, tco_st);
    ti_tco_wup = tab_map_u8(ip_ti_tco_wup__tco__tco_st);
    ti_tco_wup_is = tab_map_u8(ip_ti_tco_wup_is__tco__tco_st);
    b_FD9A_4 = 1;
    tab_axis_x_u8_idx(ldpm_tco_st_8, tco_st);
    lam_tco_min = tab_curve_u8_idx(id_lam_tco_min__tco_st);
    tab_axis_x_u8_idx(ldpm_tco_st_8, tco_st);
    t_max_ls = tab_curve_u8_idx(id_t_max_ls__tco_st);
    lam_ctl_init();
    lam_bank_accum_init();
    ch_time_calc();
    ds2_diag_state_reset();
    UPDATE_FD4E_45();
    if (tco_st > lam_tco_min) {
        b_FD3E_6 = 1;
        b_FD3E_5 = 1;
    }
    if (tco < c_tco_min_puc_st) {
        v_401A9 = c_n_hys_puc_st;
        x_E2A2 = c_cycnr_hys_puc_st;
        b_FD2C_13 = 1;
    } else {
        if (flag_at_in_gear)
            v_401A9 = c_n_hys_max_puc_dri;
        else
            v_401A9 = c_n_hys_max_puc;
        b_FD2C_14 = 0;
        x_E2A2 = c_cycnr_hys_puc;
    }
    tab_axis_x_u8_idx(ldpm_vs_2, vs);
    tab_axis_y_u8_idx(ldpm_gear_2, gear);
    if (flag_at_in_gear)
        v_401A8 = tab_map_u8_idx(id_n_hys_min_puc_dri__vs__gear);
    else
        v_401A8 = tab_map_u8_idx(id_n_hys_min_puc__vs__gear);
    b_FD4C_14 = 1;
    fuel_trans_state_clear();
    v_411BE = 0;
    v_411C0 = 0;
    dist_min_calc();
    lsh_down_cur_timer();
    fuel_state_xe3fe_set5();
    teg_dew_model();
    ee_tco_st_curve_init();
    x_E410 = 0x0168;
    b_FD38_6 = 1;
    if (tco_st < c_tco_st_min_ron)
        knk_ad_ee_loaded = 0;
    x_E314 = 0;
#if SW_VERSION == 430069   /* 430037 ends here */
    if (c_conf_cru_main_swi)
        idle_n_sp_heat();
    tco_ex_plaus_dly();
    fuel_v404c0_latch();
    tco_model_est = tco;
#endif
}

void tipr_syn_ee_check(void) /* 430069: 0x2F9F8; name inferred */
{
    uint16 *p;
    scratch_bit0 = 0;
    p = i_F9C0;
    if (ee_read_block(6, 4, 1) == 1) {
        if (fuel_u8_seq_check((uint8 *)p, 1) == 1) {
            tipr_syn_ee_code = *(uint8 *)p;
            scratch_bit0 = 1;
        } else
            tipr_syn_ee_code = 0;
    } else
        tipr_syn_ee_code = 0;
    if (scratch_bit0 && tipr_syn_ee_code == x_E7DF && (tipr_syn_ee_code ^ 0x01) == x_E7E0 && (tipr_syn_ee_code ^ 0x02) == x_E7E1 &&
        (tipr_syn_ee_code ^ 0x04) == x_E7E2 && (tipr_syn_ee_code ^ 0x08) == x_E7E3 && (tipr_syn_ee_code ^ 0x10) == x_E7E4 &&
        (tipr_syn_ee_code ^ 0x20) == x_E7E5 && (tipr_syn_ee_code ^ 0x40) == x_E7E6 && (tipr_syn_ee_code ^ 0x80) == x_E7E7) {
        if (tco >= c_tco_tipr_syn
#if SW_VERSION == 430069
            && !b_FD50_11
#endif
            )
            b_FD70_8 = 0;
        else
            b_FD70_8 = 1;
    } else {
        tipr_syn_calc();
#if SW_VERSION == 430069
        x_E7D8 = 0;
        x_E7DB = 0xFF;
        x_E7D9 = 0;
        x_E7DC = 0xFF;
        x_E7DA = 0x55;
#endif
    }
}

void tipr_syn_calc(void) /* 430069: 0x2FB22; name inferred */
{
    if (tco >= c_tco_tipr_syn
#if SW_VERSION == 430069
        && !b_FD50_11
#endif
        ) {
        b_FD70_8 = 0;
        b_FD34_3 = 0;
        fcut_req_overrun = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
        fcut_cyl1_req = 0;
        fcut_cyl2_req = 0;
        fcut_cyl3_req = 0;
        fcut_cyl4_req = 0;
        fcut_cyl5_req = 0;
        fcut_cyl6_req = 0;
#if SW_VERSION == 430037
        fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req);
        fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req);
        fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req);
        fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req);
        fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req);
        fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req);
#else
        fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
#endif
        ecu_diag_mode_flags |= 2;
    } else {
        b_FD70_8 = 1;
        b_FD34_3 = 1;
        fcut_req_overrun = 0x3F;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
        cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
        fcut_cyl1_req = 1;
        fcut_cyl2_req = 1;
        fcut_cyl3_req = 1;
        fcut_cyl4_req = 1;
        fcut_cyl5_req = 1;
        fcut_cyl6_req = 1;
#if SW_VERSION == 430037
        fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req);
        fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req);
        fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req);
        fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req);
        fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req);
        fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req);
#else
        fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
        fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
#endif
    }
}

/* Verify n consecutive bytes in p satisfy monotonic step sequence. */
uint8 fuel_u8_seq_check(uint8 *p, uint8 n) /* 430069: 0x3DCE4 */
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

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void fuel_v404c0_latch(void) /* 430069: 0x3F938 */ { v_404C0 = v_40101; }
#endif

void tipr_calc(void) /* 430069: 0x4403C; name inferred */
{
    uint16 t;
    UPDATE_FD4E_45();
    if (c_conf_tipr_end)
        b_FD70_9 = 1;
    else
        b_FD70_9 = 0;
    if (b_FD1E_8 && !b_FD48_4) {
        b_FD4E_15 = 1;
        v_4046F = (U8_SQ - tab_dmap_wb_u8(c_6D008, x_E2A0, tco_start_ee_snap) * tab_dcurve_w_u8(c_6D014, v_406FA)) >> 8;
    } else {
        b_FD4E_15 = 0;
        if (b_FD4E_4)
            v_4046F = tab_dcurve_b_u8(c_6CFE8, tco);
        else
            v_4046F = U8_MAX;
    }
    if (b_FD4C_14 && (tco >= c_tco_tipr_syn || v_4119C >= c_cycnr_st_tipr_fac_st_es) 
#if SW_VERSION == 430069
&& !b_FD50_11
#endif
)
        t = (uint16)tab_dcurve_b_u8(c_6D03C, tco) * v_4046F;
    else
        t = v_4046F << 8;
    t = mul_u16_shr8_sat_b(t, tab_dcurve_b_u8(c_6CFE0, (uint8)(amb_press_norm >> 8)) << 1);
    v_41172 = tab_curve_near_u16(c_6CFF0, (uint8)(amb_press_norm >> 8));
    tab_axis_x_u8(ldpm_tco_3, tco);
    x_E46E = mul_u16_shr12_sat(mul_u16_q15_sat(mulfrac_u16(tab_curve_u16(ip_tipr_cst__tco), t), v_41172), x_E470);
    eoi_tipr = tab_curve_u8(ip_eoi_tipr__tco);
    i_FB98 = clamp_u16(add_u8_s16_sat(tab_dmap_ww_u8(c_6CFD4, n_engine, x_E46E), (sint8)v_s8_400EC), 1, 0x72);
}

/* fuel_bank_adapt_step (037 f37_4893A): per-call injection base: bank factors m_40DA6 / m_40DAA, the
   correction chain v_411B0 / tipr_ti_filt with its ramp state v_40472, the per-bank loop, the
   start values i_FB96 / i_FB97 / i_FB98 and the per-cylinder result v_411A4. */
extern uint8 v_4042F, v_40432, v_40462, v_40463, v_40464, v_40465, v_40466, v_40467, v_40468, v_40469,
	v_40471, v_40972;
extern uint16 v_40FD6, v_41192, v_41194, v_411B0, v_411B2, v_411B4, x_E374, x_E46A, x_E46C,
	x_E480, x_E482, x_E484, x_E486;
extern uint16 v_411A4[], x_u16_E470[];
extern sint8 v_s8_4020A, v_s8_4020B;
extern const uint16 c_70960, c_70962, c_70964, c_7096E;
extern const uint8 c_70B0D, c_70BF9, c_70C4D, c_70D3A;
extern const uint8 c_6CFA4[], c_6D044[], c_6D05C[], c_6D050[], c_6CFB0[], c_6CF58[], c_6CFC8[], c_6CF90[],
	c_6CFBC[], c_6CF9C[], c_6CF7C[], c_6CF84[], c_6D01C[], c_6CF4C[], c_6CFF8[], c_6CF64[], c_6D064[];
extern const uint16 c_6CF70[];
extern bit b_FD7C_2, b_FD42_15, b_FD4E_10, b_FD70_7, b_FD9A_7, b_FDAC_1;
extern uint16 sub_u16_sat(uint16 a, uint16 b), mul_u16_shr14_sat(sint16 a, uint16 b),
	lerp_u16_q5(uint16 a, uint16 b, sint16 f), abs_s16_to_u16(sint16 x), clamp_u16_bounds(uint16 x, uint16 lo, uint16 hi);
extern uint8 lerp_u8_q5(uint16 a, uint16 b, sint16 f);
#define TB_f441EC_0   VSEL(0x001D106E, 0x001D0F78)
#define TB_f441EC_1   VSEL(0x001D17B8, 0x001D156C)
#define TB_f441EC_2   VSEL(0x001F199C, 0x001F0E30)
#define TB_f441EC_3   VSEL(0x001F1654, 0x001F0AE8)
#define TB_f441EC_4   VSEL(0x001D0B6C, 0x001D0AC8)
#define TB_f441EC_5   VSEL(0x001D17C6, 0x001D157A)
#define TB_f441EC_6   VSEL(0x001F19E4, 0x001F0E78)
#define TB_f441EC_7   VSEL(0x001F169C, 0x001F0B30)
#define TB_f441EC_8   VSEL(0x001F1B64, 0x001F0FF8)
#define TB_f441EC_9   VSEL(0x001F181C, 0x001F0CB0)
#define TB_f441EC_10  VSEL(0x001D1570, 0x001D1332)
#define TB_f441EC_11  VSEL(0x001E00C9, 0x001D3D22)
#define TB_f441EC_12  VSEL(0x001E0055, 0x001D3CAE)
#define TB_f441EC_13  VSEL(0x001D157E, 0x001D1340)
#define TB_f441EC_14  VSEL(0x001D1590, 0x001D1352)
#define TB_f441EC_15  VSEL(0x001E00ED, 0x001D3D46)
#define TB_f441EC_16  VSEL(0x001E0079, 0x001D3CD2)
#define TB_f441EC_17  VSEL(0x001D01DF, 0x001D01CC)
#define TB_f441EC_18  VSEL(0x001D1F1F, 0x001D1E53)
#define TB_f441EC_19  VSEL(0x001D1F27, 0x001D1E5B)
#define TB_f441EC_20  VSEL(0x001D01D6, 0x001D01C3)
#define TB_f441EC_21  VSEL(0x001E1506, 0x001E1250)
#define TB_f441EC_22  VSEL(0x001E14F6, 0x001E1240)
#define B441_BBX(tb)  tab_dmap_bb_u8((uint16)(tb), n_32, maf_hi8)
#define B441_STEP(lim, other) \
	if (lim) { v_40472 = 0; tipr_ti_filt = t2; } \
	else if (main_loop_tick - v_41192 >= 10) { \
		tipr_ti_filt = other(tipr_ti_filt, c_70D3A << 1); \
		if (lim) { v_40472 = 0; tipr_ti_filt = t2; } \
		else v_41192 += 10; \
	}

/* Dual-bank fuel adaptation and load-trim update step. */
void fuel_bank_adapt_step(void) /* 430069: 0x441EC */
{
	uint16 t, t2;
	struct bank_b *p;
	uint8 k;
	auto struct bank_b *q;
	auto uint16 w, avg;

	if (!b_FD48_0) {
		if (opst_start) {
			x_E374 = 0;
			v_40471 = tab_dmap_wb_u8(c_6CFA4, v_4119C, tco);
#if SW_VERSION == 430069
			if (!b_FD50_11)
#endif
			{
				v_4119C++;
				if (v_4119C < 1)
					v_4119C = 0xFFFF;
			}
			if (b_FD1E_8 && !b_FD48_4) {
				b_FD4E_15 = 1;
				v_4046F = (U8_SQ - tab_dmap_wb_u8(c_6D008, x_E2A0, tco_start_ee_snap) * tab_dcurve_w_u8(c_6D014, v_406FA)) >> 8;
			} else if (b_FD4E_4)
				v_4046F = tab_dcurve_b_u8(c_6CFE8, tco);
			else
				v_4046F = U8_MAX;
			t = mul_u16_q15_sat(mul_u16_shr8_sat_b(mulfrac_u16(tab_dmap_wb_u16((uint16)c_6CF64, n_engine, tco),
					v_40471 * v_4046F), tab_dcurve_b_u8(c_6CFE0, (uint8)(amb_press_norm >> 8)) << 1), v_41172);
			t = t > c_7096E ? t : c_7096E;
			BANK_B(0).m_40DAA = t;
			BANK_B(1).m_40DAA = t;
			goto tail;
		}
		x_E374 = mulfrac_u16(tab_dmap_bb_u8((uint16)c_6D050, v_40432, v_4042F) << 8,
				B441_BBX(c_6D044) * tab_dcurve_b_u8(c_6D05C, tco));
		if (!b_FD38_15)
			BANK_B(0).m_40DA6 = BANK_B(1).m_40DA6 = mul_u16_q15_sat(tab_dmap_ww_u16(c_6CF70, n_engine, maf),
					add_u16_sat(0x8000, x_E374));
		else if (opst_idle) {
			tab_axis_x_u16(TB_f441EC_0, n_engine);
			tab_axis_y_u16(TB_f441EC_1, maf);
			BANK_B(0).m_40DA6 = BANK_B(1).m_40DA6 = mul_u16_q15_sat(lerp_u16_q5(tab_map_u16(TB_f441EC_3),
					tab_map_u16(TB_f441EC_2), v_s8_4020A), add_u16_sat(0x8000, x_E374));
		} else {
			tab_axis_x_u16(TB_f441EC_4, n_engine);
			tab_axis_y_u16(TB_f441EC_5, maf);
			BANK_B(0).m_40DA6 = mul_u16_q15_sat(lerp_u16_q5(tab_map_u16(TB_f441EC_7),
					tab_map_u16(TB_f441EC_6), v_s8_4020B), add_u16_sat(0x8000, x_E374));
			BANK_B(1).m_40DA6 = mul_u16_q15_sat(lerp_u16_q5(tab_map_u16(TB_f441EC_9),
					tab_map_u16(TB_f441EC_8), v_s8_4020B), add_u16_sat(0x8000, x_E374));
		}
		b_FD4E_10 = 0;
		if (b_FD4E_1) {
			k = tab_dmap_wb_u8(c_6CFB0, v_4119E, v_4047A);
			if (v_4119E != 0xFFFF) {
				if (!opst_puc)
					v_4119E = add_u16_sat(v_4119E, B441_BBX(c_6CF58));
				else
					v_4119E = add_u16_sat(v_4119E, c_70B0D);
			}
			if (k == 0) {
				b_FD4E_1 = 0;
				v_4119A = 0;
			} else {
				t2 = v_4046E * k;
				if (b_FD4E_5)
					t2 = (t2 >> 8) * v_40470;
				v_4119A = t2 >> 2;
			}
		}
		v_411B0 = v_4119A;
		if (!cfg_sa_diag_dis && sa_diag_state == 1 && sa_valve_cmd)
			v_411B0 = add_u16_sat(v_411B0, c_70962);
		if (sa_diag_b2_active || (sa_diag_b1_active && opst_idle)) {
			b_FD9A_7 = 1;
			if (!opst_idle)
				tipr_ti_filt = v_40466 * v_40462;
			else
				tipr_ti_filt = v_40467 * v_40462;
			tipr_ti_filt = (mul_u16_shr14_sat(B441_BBX(c_6CFC8), tipr_ti_filt) << 4) + v_41198;
		} else {
			b_FD9A_7 = 0;
			if (b_FD52_14) {
				if (!opst_idle)
					tipr_ti_filt = v_40464 * v_40462;
				else
					tipr_ti_filt = v_40465 * v_40462;
				tipr_ti_filt = (mul_u16_shr14_sat(B441_BBX(c_6CF90), tipr_ti_filt) << 4) + v_41196;
				v_40472 = 1;
			} else if (b_FD9A_4) {
				t2 = (mul_u16_shr14_sat(B441_BBX(c_6CFBC), (opst_idle ? v_40469 : v_40468) * v_40462) << 4) + 0x1000;
				if (v_40472 == 1) {
					v_41192 = main_loop_tick - 10;
					if (t2 > tipr_ti_filt)
						v_40472 = 3;
					else
						v_40472 = 2;
				}
				switch (v_40472) {
				case 2:
					B441_STEP(t2 >= tipr_ti_filt, sub_u16_sat)
					break;
				case 3:
					B441_STEP(t2 <= tipr_ti_filt, add_u16_sat)
					break;
				default:
					tipr_ti_filt = t2;
				}
			} else
				tipr_ti_filt = 0x1000;
		}
		v_411B0 = add_u16_sat(v_411B0, tipr_ti_filt);
		if (isa_pwm_ctrl_active)
			v_411B0 = add_u16_s16_sat(v_411B0, (sint16)(sint8)(tab_dcurve_w_u8(c_6CF9C, isa_rpm_err_corr + 0x8000) + 0x80) << 4);
		else if (b_FD9A_10)
			v_411A0 = (tab_dcurve_w_u8(c_6CF7C, n_engine) - 0x80) << 4;
		if (!flag_eol_mode_active && !b_FD9A_10)
			t2 = mulfrac_u16(tab_dmap_bb_u16((uint16)c_6CF84, n_32, maf_hi8), v_40463 << 8);
		else
			t2 = 0;
		if ((cyl_fuel_cut_mask & 0x3F) || (x_E47E & 0x1FFF) || b_FDAC_9) {
			v_411B0 = tab_dcurve_b_u16_idx(c_6D01C, n_32);
			if (b_FDAC_1 && c_70964 > v_411B0)
				v_411B0 = c_70964;
			if ((b_FD9A_6 || b_FD9A_9) && c_70960 > v_411B0)
				v_411B0 = c_70960;
			v_411B0 = 0x1000 - v_411B0;
			b_FD4E_10 = 1;
		} else if (b_FDAC_1) {
			v_411B0 = 0x1000 - c_70964;
			b_FD4E_10 = 1;
		}
		q = p = bkb_40C6A;
		for (k = 0; k < 2; k++) {
			t = mul_u16_shr12_sat(p->m_40DA6, sub_u16_sat(q->m_40C84, t2));
			t = add_u16_s16_sat(t, q->m_40C7E);
			if (isa_pwm_ctrl_active || b_FD4E_10)
				w = v_411B0;
			else if (abs_s16_to_u16(v_411A0) > p->m_40DA8)
				w = add_u16_s16_sat(v_411B0, v_411A0);
			else
				w = p->m_40DA8 + v_411B0;
			t = mul_u16_shr12_sat(t, w);
			if (b_FD4E_0)
				t = add_u16_s16_sat(t, v_41174);
			t = mul_u16_q15_sat(t, v_41172);
			if (q->m_40D0F != 0x80)
				t = mul_u16_shr8_sat_b(t, (uint16)q->m_40D0F << 1);
			if (cfg_sa_diag_dis)
				t = mul_u16_q15_sat(t, x_E13C);
			t = t > c_7096E ? t : c_7096E;
			if ((k == 0 && b_FD4E_2) || (k == 1 && b_FD4E_3)) {
				p->m_40DAA = sub_u16_sat(p->m_40DAA, v_41194);
				if (t >= p->m_40DAA) {
					if (k == 0)
						b_FD4E_2 = 0;
					else
						b_FD4E_3 = 0;
					p->m_40DAA = t;
				}
			} else
				p->m_40DAA = t;
			if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2)
				q = p = bkb_40C6A + 1;
			else
				p = bkb_40C6A + 1;
		}
tail:
		x_E46A = BANK_B(0).m_40DAA;
		x_E46C = BANK_B(1).m_40DAA;
		t = x_E46A;
		t >>= 1;
		t += x_E46C >> 1;
		v_411B4 = add_u16_sat(t, x_E47C);
		if (!b_FD7C_2) {
			if (opst_start) {
				i_FB97 = 0x3C;
				t2 = tab_dmap_ww_u8(c_6CFD4, n_engine, v_411B4);
			} else {
				if (n_32 <= c_70BF9)
					i_FB97 = clamp_u16_bounds(tab_dmap_bb_u8((uint16)c_6CF4C, n_32, v_40972), 0x14, 0x3C);
				else
					i_FB97 = 0x3C;
				if (opst_idle) {
					tab_axis_x_u16(TB_f441EC_0, n_engine);
					tab_axis_y_u16(TB_f441EC_10, v_411B4);
					t2 = lerp_u8_q5(tab_map_u8(TB_f441EC_12), tab_map_u8(TB_f441EC_11), v_s8_4020A);
				} else {
					tab_axis_x_u16(TB_f441EC_13, n_engine);
					tab_axis_y_u16(TB_f441EC_14, v_411B4);
					t2 = lerp_u8_q5(tab_map_u8(TB_f441EC_16), tab_map_u8(TB_f441EC_15), v_s8_4020B);
				}
			}
		} else {
			i_FB97 = 0x3C;
			t2 = c_70C4D;
		}
		i_FB96 = clamp_u16(add_u8_s16_sat(t2, (sint8)v_s8_400EC), 0, 0x72);
		if (x_E7E8)
			i_FB98 = clamp_u16(add_u8_s16_sat(tab_dmap_ww_u8(c_6CFD4, n_engine, x_E46E), (sint8)v_s8_400EC), 1, 0x72);
		avg = (BANK_B(0).m_40DA6 >> 1) + (BANK_B(1).m_40DA6 >> 1);
		tab_axis_x_u8_idx(TB_f441EC_17, tco);
		x_E480 = mul_u16_shr8_sat_b(avg, tab_curve_u8_idx(TB_f441EC_18) << 2);
		x_E482 = mulfrac_u16(tab_dcurve_w_u8(c_6CFF8, v_40FD6), mul_u16_shr8_sat_b(avg, tab_curve_u8_idx(TB_f441EC_19) << 2) << 8);
		tab_axis_x_u8_idx(TB_f441EC_20, n_32);
		x_E484 = tab_curve_u16_idx(TB_f441EC_21);
		x_E486 = tab_curve_u16_idx(TB_f441EC_22);
		if (b_FD4C_13 && b_FD42_15 && !b_FD9A_10 && !ign_ramp_en_flag)
			b_FD70_7 = 1;
		else {
			b_FD70_7 = 0;
			b_FD4C_13 = 0;
		}
	}
	_trap(0x67);
	if (!c_6D064[cyl_idx_cur])
		v_411A4[cyl_idx_cur] = v_411B2 = mul_u16_shr12_sat(BANK_B(0).m_40DAA, x_u16_E470[cyl_idx_cur]);
	else
		v_411A4[cyl_idx_cur] = v_411B2 = mul_u16_shr12_sat(BANK_B(1).m_40DAA, x_u16_E470[cyl_idx_cur]);
}

/* Clear transient fuel-enrichment state variables x_E364..x_E36A. */
void fuel_trans_state_clear(void) /* 430069: 0x453F0 */
{
    x_E364 = 0;
    x_E366 = 0;
    x_E368 = 0;
    x_E36A = 0;
    x_E36C = 0;
    x_E36E = 0;
    x_E370 = 0;
    x_E372 = 0;
    v_41174 = 0;
    b_FD4E_14 = 0;
    b_FD4E_13 = 0;
    b_FD4E_12 = 0;
    b_FD4E_11 = 0;
    b_FD4E_0 = 0;
    v_4118E = 0;
    v_4118C = 0;
    v_4118A = 0;
    v_41186 = 0;
    v_41188 = 0;
}

void ecf_afterrun(void) /* 430069: 0x49BEE; name inferred */
{
    fcut_pattern();
    x_E420 = 0;
    b_FD26_10 = 0;
    x_E2A4 = 0;
    b_FD34_12 = 0;
    if (b_FD24_7) {
        km_ctr_ee_flags = temp_mmv_sub_cat;
        tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
        tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(v_40101 + 0x80));
        temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
        if (km_ctr_ee_flags > temp_mmv_sub_cat)
            temp_mmv_sub_cat = km_ctr_ee_flags;
    }
    if (cfg_o2_dn_present) {
        v_40120 = c_t_n_ecf_ast;
        v_4011F = 0;
        b_FD24_9 = 0;
        if (b_FD24_8) {
            b_FD24_8 = 0;
            v_40712 = 0;
            tab_axis_x_u8_idx(ldpm_temp_mmv_sub_cat_1, (uint8)temp_mmv_sub_cat);
            ecfpwm_igk_off = tab_curve_u8_idx(id_ecfpwm_igk_off__temp_cat);
            pwm_set_period_duty(&x_E63E, &x_E63C, 0x493E, (uint16)ecfpwm_igk_off << 8);
            if (!b_FD24_10) {
                P8_FFD4_2 = 1;
                b_F1D6_2 = 0;
                DP8_FFD6_2 = 1;
                e_F164 = 0x54;
                CC18_FE64 = x_E63E - x_E63C + e_F052;
                _bfld(CCM4_FF22, CCM_CH2, 0x0D00);
                b_FD24_10 = 1;
            }
            x_E432 = c_t_max_ecu + 1;
        }
    }
    if (b_FD0C_9) {
        x_E16E = 0;
        b_FD12_11 = 1;
    } else {
        x_E16E = (sint16)c_t_mtc_isa_off * 100;
        x_E16A = 0;
        b_FD12_11 = 0;
    }
}

void tqi_mon(void) /* 430069: 0x539F0; name inferred */
{
    v_406AC = 0;
    v_406AE = 0xFFFF;
    if (v_406AC != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    v_400B1 = c_t_tqi_mon;
    v_400B2 = ~c_t_tqi_mon;
    if (v_400B1 != c_t_tqi_mon) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    v_400B3 = 0;
#if SW_VERSION == 430069   /* 430037 clears one byte here (0x40091); which of v_400AF / v_400B0 it is cannot be told from the bytes; v_400B0 is assumed */
    v_400B4 = 0xFF;
    if (v_400B3 != 0) {
        mon_l2_fault_latch = 1;
        mon_l2_fault_latch_inv = 0;
    }
    v_400AF = 0;
#endif
    v_400B0 = 0;
}

/* fcut_pattern: pick the max of three levels and look up x_E47E in the low-flash far table id_pat_fcut__nr_pat */
void fcut_pattern(void) /* 430069: 0x5844A; name inferred */
{
    register uint16 old;
    old = v_4046A;
    if (!flag_igk_on) {
        v_4046A = 13;
    } else if (opstate_rpm_win_st || v_4047D || v_40024) {
        if (v_4047D > opstate_rpm_win_st)
            v_4046A = v_4047D;
        else
            v_4046A = opstate_rpm_win_st;
        if (v_40024 > v_4046A)
            v_4046A = v_40024;
    } else {
        v_4046A = 0;
    }
    if ((uint8)old < v_4046A)
        x_E47E = id_pat_fcut__nr_pat[v_4046A] | 0x8000;
    else
        x_E47E ^= (id_pat_fcut__nr_pat[v_4046A] ^ x_E47E) & 0x7FFF;
}

/* fuel_lam_ch_ctrl_step (the goto tail keeps the stock block order) */
uint16 fuel_lam_ch_ctrl_step(struct ch5a *p) /* 430069: 0x5A84E */
{
    uint8 r;
    if (!scratch_bit0) {
        p->bB1 = p->bCE = p->bC5;
        b_FDAE_8 = 0;
        b_FDB0_0 = 1;
    }
    r = 0;
    if (scratch_bit5)
        r = 1;
    else if (scratch_bit9)
        fuel_lam_trim_ramp_neutral(&p->w8, p->wC);
    if (r == 1) {
        if (b_FD52_14)
            b_FD52_14 = 0;
        if (lam_bank_sel) {
            if ((b_FD3E_12 || b_FD3E_10 || b_FD3E_6) && !b_FD3E_14) {
                b_FDB0_4 = 1;
                b_FDB0_5 = 1;
                if (b_FD3E_12) {
                    x_E41C = 0;
                    if (b_FD3E_10)
                        b_FD3E_10 = 0;
                }
            }
        } else {
            if ((b_FD3E_9 || b_FD3E_11 || b_FD3E_5) && !b_FD3E_13) {
                b_FDB0_4 = 1;
                b_FDB0_5 = 1;
                if (b_FD3E_9) {
                    x_E41C = 0;
                    if (b_FD3E_11)
                        b_FD3E_11 = 0;
                }
            }
        }
        if (scratch_bit2) {
            if (p->bC4 != p->bC5 || (lam_bank_sel && !flt_o2_up_b2_stuck) || (!lam_bank_sel && !flt_o2_up_b1_stuck)) {
                scratch_bit4 = 0;
                scratch_bit2 = 0;
                p->w16 = fuel_adapt_ratio_scale(p);
                if (!scratch_bit5)
                    goto done;
                goto tail;
            } else {
                r = 0;
                if (scratch_bit4)
                    fuel_lam_trim_ramp_neutral(&p->w8, p->wC);
            }
        } else {
            p->w16 = fuel_adapt_ratio_scale(p);
            if (scratch_bit5)
                lam_ctl_limit(p);
        }
    }
    goto done;
tail:
    lam_ctl_limit(p);
done:
    if (r == 1) {
        scratch_bit0 = 1;
        if (lam_bank_sel)
            b_FD3E_14 = 1;
        else
            b_FD3E_13 = 1;
    } else
        scratch_bit0 = 0;
    return r;
}

uint16 ti_ad_add_update(uint16 a, uint8 k, uint16 c, struct ch59 *p) /* 430069: 0x5A982 */
{
    uint16 v;
    uint16 m;
    m = muldiv_u16_sat(p->w13C, n_engine, c_n_ti_ad_add_max);
    a += OFS16_ZERO;
    if (a > S16_MAX) {          /* negative as a signed value */
        a = -a;
        v = mulfrac_u16(a, (uint16)k << 8);
        c = sub_u16_sat(c, mulfrac_u16(v, m));
        if (c < c_ti_ad_add_min)
            c = c_ti_ad_add_min;
        else if (b_FDB0_6 && p->wCA <= c_crlc_sum_ti_ad_add)
            p->wCA += k;
    } else {
        v = mulfrac_u16(a, (uint16)k << 8);
        c = add_u16_sat(c, mulfrac_u16(v, m));
        if (c > c_ti_ad_add_max)
            c = c_ti_ad_add_max;
        else if (b_FDB0_6 && p->wCA <= c_crlc_sum_ti_ad_add)
            p->wCA += k;
    }
    if (p->wCA < 0xFFFF && p->wCA > c_crlc_sum_ti_ad_add) {
        if (absdiff_u16(p->w12, p->w64) > c_ti_ad_add_mmv_dif)
            b_FDB0_7 = 0;
        else
            b_FDB0_7 = 1;
        p->wCA = 0xFFFF;
    }
    return c;
}

void ti_ad_add_limit(struct ch5d *p, uint16 n) /* 430069: 0x5C258; name inferred */
{
    sint16 v;
    if (n > 0) {
        if (tco >= c_tco_ti_ad_min)
            v = p->w12 + OFS16_ZERO;
        else
            v = mulfrac_s16(p->w12 + OFS16_ZERO, (uint16)p->bB5 << 8);
        if (v > 0) {
            p->w14 = muldiv_u16_sat(v, c_n_ti_ad_add_max, n);
            if (p->w14 >= c_lam_max + OFS16_ZERO)
                p->w14 = c_lam_max + OFS16_ZERO;
        } else {
            v = -v;
            p->w14 = muldiv_u16_sat(v, c_n_ti_ad_add_max, n);
            if (p->w14 >= c_lam_max + OFS16_ZERO)
                p->w14 = c_lam_max + OFS16_ZERO;
            p->w14 = -p->w14;
        }
        if (flag_eol_mode_active && n < c_n_ti_ad_add_max)
            p->w14 = clamp_s16(p->w14, c_ti_ad_add_min + OFS16_ZERO, c_ti_ad_add_max + OFS16_ZERO);
    }
}

/* Ramp lambda trim word *p toward neutral 0x8000 by step k. */
void fuel_lam_trim_ramp_neutral(uint16 *p, uint16 k) /* 430069: 0x5C448 */
{
    if (*p > 0x8000) {
        *p = sub_u16_sat(*p, k);
        if (*p <= 0x8000) {
            *p = 0x8000;
            scratch_bit4 = 0;
            if (lam_bank_sel) {
                BANK_B(1).m_40C74 = BANK_B(1).m_40C8A = BANK_B(1).m_40C88 = 0x8000;
            } else {
                BANK_B(0).m_40C74 = BANK_B(0).m_40C8A = BANK_B(0).m_40C88 = 0x8000;
            }
        }
    } else if (*p < 0x8000) {
        *p = add_u16_sat(*p, k);
        if (*p >= 0x8000) {
            *p = 0x8000;
            scratch_bit4 = 0;
            if (lam_bank_sel) {
                BANK_B(1).m_40C74 = BANK_B(1).m_40C8A = BANK_B(1).m_40C88 = 0x8000;
            } else {
                BANK_B(0).m_40C74 = BANK_B(0).m_40C8A = BANK_B(0).m_40C88 = 0x8000;
            }
        }
    } else
        scratch_bit4 = 0;
}

/* Initialize code/calibration ROM monitor checksum state. */
void fuel_rom_chk_init(void) /* 430069: 0x5FA60 */
{
    uint16 i;
    b_FD7E_9 = 1;
    if (c_6FDBE[0].a != 0xFFFFFFFF) {
        x_E676 = c_6FDBE[0].a;
        x_E672 = c_6FDB2;
        x_u8_E000 = 0;
        x_E67A = 0;
        for (i = 0; i < 2; i++)
            x_E67A += (uint16)(c_6FDBE[i].b - c_6FDBE[i].a);
        x_E67A = x_E67A / 45;
        if (x_E67A & 1)
            x_E67A++;
        else
            x_E67A += 2;
    } else
        x_u8_E000 = 2;
    if (c_6FDCE[0].a != 0xFFFFFFFF) {
        x_E684 = c_6FDCE[0].a;
        x_E680 = c_6FDB8;
        x_E002 = 0;
        x_E688 = 0;
        for (i = 0; i < 2; i++)
            x_E688 += (uint16)(c_6FDCE[i].b - c_6FDCE[i].a);
        x_E688 = x_E688 / 45;
        if (x_E688 & 1)
            x_E688++;
        else
            x_E688 += 2;
    } else
        x_E002 = 2;
}

extern const uint32 c_6FDAE, c_72FFC;
extern const uint8 c_70E07;
extern uint32 x_E67C;
extern uint8 x_E001, x_E008;
extern bit b_FD7E_8, b_FDDC_5, b_FDDC_13;
extern void rom_sum_u16_huge(uint32 addr, uint16 nwords, uint32 *sum);
extern void sw_reset_counted(uint8 v);

/* fuel_rom_chk_step (037 f37_563D0): incremental code- and calibration-monitor checksum step. */
void fuel_rom_chk_step(void) /* 430069: 0x5FB80 */
{
    uint32 rem;
    if (x_E001 == 0 || ((x_E7E9 == 8 || x_E7E9 == 10) && b_FD7E_9)) {
        if (x_u8_E000 < 2) {
            rem = c_6FDBE[x_u8_E000].b;
            rem -= x_E676;
            if ((uint32)x_E67A < rem) {
                rom_sum_u16_huge(x_E676, x_E67A >> 1, &x_E672);
                x_E676 += (uint32)((x_E67A >> 1) << 1);
            } else {
                rom_sum_u16_huge(x_E676, (uint16)rem >> 1, &x_E672);
                x_u8_E000++;
                if (x_u8_E000 < 2)
                    x_E676 = c_6FDBE[x_u8_E000].a;
            }
        }
        if (x_E002 < 2) {
            rem = c_6FDCE[x_E002].b;
            rem -= x_E684;
            if ((uint32)x_E688 < rem) {
                rom_sum_u16_huge(x_E684, x_E688 >> 1, &x_E680);
                x_E684 += (uint32)((x_E688 >> 1) << 1);
            } else {
                rom_sum_u16_huge(x_E684, (uint16)rem >> 1, &x_E680);
                x_E002++;
                if (x_E002 < 2)
                    x_E684 = c_6FDCE[x_E002].a;
            }
        }
        if (x_u8_E000 == 2 && x_E002 == 2) {
            x_E67C = x_E680;
            if (x_E672 != c_6FDAE || (x_E67C != c_72FFC && c_70E07 != 0xA5)) {
                b_FD7E_8 = 1;
                sw_reset_counted(8);
            }
            b_FD7E_9 = 0;
            x_E676 = c_6FDBE[0].a;
            x_E684 = c_6FDCE[0].a;
            x_E672 = c_6FDB2;
            x_E680 = c_6FDB8;
            x_u8_E000 = 0;
            x_E002 = 0;
        }
        if (x_E008 == 3) {
            x_E008 = 3;
            b_FDDC_5 = !b_FDDC_13;
        }
        x_E001 = 3;
    } else
        x_E001--;
}

/* fuel_lam_closed_loop_step (037 f37_4105C): lambda-adaptation state step for the bank block p (called by lam_ctrl_main_step / f37_4049C;
   placed after lam_bank_trim_clamp_step / f37_40F60 in both).  Returns the lam_bank_ctrl_bit14_clr / fuel_lam_ch_ctrl_step result, or 0 while a purge
   phase (b_FD94_3) is being entered.  The two versions differ only in bit and byte-offset positions. */
#define LA_A5   VSEL(0xA5, 0xA1)
#define LA_B3   VSEL(0xB3, 0xAE)
#define LA_C5b  VSEL(0xC5, 0xBF)
#define LA_C6   VSEL(0xC6, 0xC0)
#if SW_VERSION == 430069
#define LA_F021 b_FD3C_4        /* latched with FLT_021 / FLT_023 in lsh_diag (lambda.c) */
#define LA_F023 b_FD3C_5
#else
#define LA_F021 b_FDB4_5        /* 430037 tests the fault bits themselves (FDAC.1 / FDAC.3) */
#define LA_F023 b_FDB4_7
#endif
extern const uint16 c_706F8, c_706EE;
extern const uint8 c_70CA3, c_70BBB;
extern uint8 *v_4071A;
extern uint16 lam_bank_ctrl_bit14_clr(void);
extern void lam_clamp(uint16 *p);
extern uint16 fuel_lam_ch_ctrl_step(struct ch5a *p);
extern bit b_FDB0_1, b_FDAE_14, b_FDAC_9, b_FDAC_6, b_FDA8_3, b_FDA8_4;

/* Closed-loop lambda fuel-control step for channel p. */
uint16 fuel_lam_closed_loop_step(uint16 *p) /* 430069: 0x5A486 */
{
    uint8 r;

    ti_ad_add_limit((struct ch5d *)p, n_engine);
    if (opst_stop || opst_start || b_FD8C_14 || b_FD8C_15 || b_FD8E_0 || b_FD8E_1 || (uint16)t_ast / 10 < (uint16)t_max_ls || sa_diag_flow_abort) {
        r = lam_bank_ctrl_bit14_clr();
        fuel_lam_trim_ramp_neutral(p + 4, p[6]);
    } else if ((lam_bank_sel && (flt_o2_up_bank2 || (flt_o2_heat_up_b2 && maf_kgh <= c_706F8) || (LA_F023 && maf_kgh <= c_706F8)))
               || (!lam_bank_sel && (flt_o2_up_bank1 || (flt_o2_heat_up_b1 && maf_kgh <= c_706F8) || (LA_F021 && maf_kgh <= c_706F8)))
               || b_FD2A_4) {
        b_FDB0_1 = 1;
        r = lam_bank_ctrl_bit14_clr();
        if (!(!flt_maf_sensor
              && ((lam_bank_sel && !flt_o2_up_b2_stuck && !flt_o2_up_bank2 && !flt_o2_up_b2_diag) || (!lam_bank_sel && !flt_o2_up_b1_stuck && !flt_o2_up_bank1 && !flt_o2_up_b1_diag))
              && !flt_cp_valve_stage && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6
              && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 && !flt_cp_purge_flow && !b_FD2A_4))
            lam_clamp(p);
        fuel_lam_trim_ramp_neutral(p + 4, p[6]);
        b_FD3E_15 = 0;
        b_FD3E_8 = 0;
        b_FD3E_7 = 0;
        b_FD3E_5 = 0;
        b_FD3E_11 = 0;
        b_FD3E_9 = 0;
        b_FD3E_6 = 0;
        b_FD3E_10 = 0;
        b_FD3E_12 = 0;
        maf_int_dly_puc_max = 0;
        maf_int_puc = 0;
        v_40C34 = 0;
        v_40C30 = 0;
        BANK_B(0).m_40C70 &= 0xFFEF;
        BANK_B(1).m_40C70 &= 0xFFEF;
    } else {
        if ((lam_bank_sel && (flt_o2_up_b2_stuck || flt_o2_up_b2_diag)) || (!lam_bank_sel && (flt_o2_up_b1_stuck || flt_o2_up_b1_diag)))
            b_FDB0_1 = 1;
        if ((cyl_fuel_cut_mask & 0x3F) || (x_E47E & 0x1FFF) || b_FDAC_9 || b_FD9A_10 || opst_puc || b_FDAC_6 || !b_FD40_14
            || ((uint8 *)p)[LA_A5] != 0x80) {
            if (b_FD94_3 && (b_FD94_9 || b_FD94_11)) {
                b_FDAE_14 = 1;
                if (lam_bank_sel)
                    BANK_B(0).m_40C6E |= 0x4000;
                else
                    BANK_B(1).m_40C6E |= 0x4000;
                if (b_FD94_9) {
                    b_FD94_9 = 0;
                    b_FD92_4 = 1;
                } else {
                    b_FD94_11 = 0;
                    b_FD92_6 = 1;
                    if ((uint16 *)v_4071A == p)
                        v_4071A[LA_B3] = v_4071A[LA_C5b];
                }
                x_E418 = c_70CA3;
                if ((cyl_fuel_cut_mask & 0x3F) || (x_E47E & 0x1FFF)) {
                    cppwm = 0;
                    cp_lam_adapt_err = 0x8000;
                } else
                    cppwm = cp_flow_scale_clamp(v_40724);
                r = 0;
            } else if (b_FD94_3 && (b_FD92_4 || b_FD92_6 || b_FD92_5 || b_FD92_7)) {
                if ((cyl_fuel_cut_mask & 0x3F) || (x_E47E & 0x1FFF)) {
                    cppwm = 0;
                    cp_lam_adapt_err = 0x8000;
                } else
                    cppwm = cp_flow_scale_clamp(v_40724);
                b_FDAE_14 = 1;
                if (lam_bank_sel)
                    BANK_B(0).m_40C6E |= 0x4000;
                else
                    BANK_B(1).m_40C6E |= 0x4000;
                r = 0;
            } else {
                b_FDA8_3 = 1;
                x_E3A6 = 0;
                r = lam_bank_ctrl_bit14_clr();
                if (opst_puc) {
                    cp_lam_adapt_err = 0x8000;
                    BANK_B(0).m_40C72.w = BANK_B(0).m_40C74 = BANK_B(0).m_40C8A = BANK_B(0).m_40C88 = 0x8000;
                    BANK_B(1).m_40C72.w = BANK_B(1).m_40C74 = BANK_B(1).m_40C8A = BANK_B(1).m_40C88 = 0x8000;
                    scratch_bit4 = 0;
                } else {
                    fuel_lam_trim_ramp_neutral(p + 4, p[6]);
                    v_40C30 = 0;
                    v_40C34 = 0;
                    if (lam_bank_sel) {
                        b_FD3E_6 = 0;
                        b_FD3E_10 = 0;
                        b_FD3E_12 = 0;
                    } else {
                        b_FD3E_5 = 0;
                        b_FD3E_11 = 0;
                        b_FD3E_9 = 0;
                    }
                }
            }
        } else {
            if (b_FDA8_3) {
                x_E3A6 = c_706EE;
                b_FDA8_4 = 1;
                b_FDA8_3 = 0;
            }
            if (n_32 > c_70BBB && !b_FDA8_4 && (b_FDB0_0 || tco > lam_tco_min || b_FDB6_1)
                && ((lam_bank_sel && !b_FD9A_9) || (!lam_bank_sel && !b_FD9A_6))) {
                r = fuel_lam_ch_ctrl_step((struct ch5a *)p);
                if (r == 1 && b_FD94_3 && (sint16)(i_FD92 & 0x00F0) > 0) {
                    b_FDAE_14 = 0;
                    if (lam_bank_sel)
                        BANK_B(0).m_40C6E &= 0xBFFF;
                    else
                        BANK_B(1).m_40C6E &= 0xBFFF;
                    if (b_FD92_4) {
                        b_FD94_9 = 1;
                        b_FD92_4 = 0;
                        x_E418 = 0;
                        v_4071A[LA_C6] = v_4071A[LA_C5b];
                    } else if (b_FD92_6) {
                        b_FD94_11 = 1;
                        b_FD92_6 = 0;
                        x_E418 = 0;
                        v_4071A[LA_C6] = v_4071A[LA_C5b];
                    }
                }
            } else {
                r = lam_bank_ctrl_bit14_clr();
                fuel_lam_trim_ramp_neutral(p + 4, p[6]);
            }
        }
    }
    return r;
}

/* fuel_ecf_pwm_temp_step (037 f37_1F8DE): catalyst-heater PWM duty (ecfpwm_igk_off) from tco_raw, temp_mmv_sub_cat, vs and vb,
   applied through pwm_set_period_duty.  Task-table entry (fp table in seg6 between sa_o2_response_diag and cp_diag_pwm_dispatch, the same
   slot as f37_46708 / f37_1F8DE / f37_215C4 in 430037), placed after functions.c task_queue_lo_push_2f / f37_1F8A6 in both. */
#define TB_f1F0AE_1  VSEL(0x001D0711, 0x001D0681)
#define TB_f1F0AE_2  VSEL(0x001D3C7E, 0x001D3AA3)
#define TB_f1F0AE_3  VSEL(0x001D00C2, 0x001D00C2)
#define TB_f1F0AE_4  VSEL(0x001D1CDC, 0x001D1C10)
#define TB_f1F0AE_5  VSEL(0x001D0040, 0x001D0040)
#define TB_f1F0AE_6  VSEL(0x001D3C84, 0x001D3AA9)
#define TB_f1F0AE_7  VSEL(0x001D0718, 0x001D0688)
#define TB_f1F0AE_8  VSEL(0x001D3C8A, 0x001D3AAF)
#define TB_f1F0AE_9  VSEL(0x001D0738, 0x001D0696)
#define TB_f1F0AE_10 VSEL(0x001D3CAD, 0x001D3AD2)
#define TB_f1F0AE_11 VSEL(0x001D05AE, 0x001D0552)
#define TB_f1F0AE_12 VSEL(0x001E25D8, 0x001E2286)
extern const uint8 c_70CE5, c_70CE6, c_70BE7, c_70C1D, c_70CB4, c_70C1E, c_70D94, c_70D85, c_70B49, c_70B4A, c_70B4B;
extern uint8 v_4011D, v_40124, v_40125, v_40126, v_40127, v_40128, v_40129;
extern uint16 v_4085C;
extern bit b_FD24_11, b_FD24_12;
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern uint8 f_51174(uint8 a, uint8 b);
extern uint16 f_51BD0(uint16 a, uint16 b);

#define ECF_PWM_START(v)                                                     \
    {                                                                    \
        pwm_set_period_duty(&x_E63E, &x_E63C, 0x0753, (uint16)(v) << 8);           \
        if (!b_FD24_10) {                                                   \
            P8_FFD4_2 = 1;                                                  \
            b_F1D6_2 = 0;                                                   \
            DP8_FFD6_2 = 1;                                                 \
            e_F164 = 0x54;                                                  \
            CC18_FE64 = x_E63E - x_E63C + e_F052;                           \
            _bfld(CCM4_FF22, CCM_CH2, 0x0D00);                              \
            x_E432 = 0;                                                     \
            b_FD24_10 = 1;                                                  \
        }                                                                   \
    }

/* Compute electric cooling fan PWM request from coolant and catalyst temps. */
void fuel_ecf_pwm_temp_step(void) /* 430069: 0x1F0AE */
{
    uint8 a, b;
    uint16 w;

    if (!opst_stop && !opst_start) {
        if (v_40120 == 0) {
            x_E432 = 0;
            b_FD24_8 = 1;
            tab_axis_x_u8(TB_f1F0AE_1, tco_raw);
            a = tab_curve_u8(TB_f1F0AE_2);
            tab_axis_x_u8_idx(TB_f1F0AE_3, v_4011D);
            b = tab_curve_u8_idx(TB_f1F0AE_4);
            if (a <= b)
                a = b;
            tab_axis_x_u8(TB_f1F0AE_5, (uint8)temp_mmv_sub_cat);
            b = tab_curve_u8(TB_f1F0AE_6);
            if (a <= b)
                a = b;
            if (tco_raw > c_70CE5) {
                v_40124 = a;
                b_FD24_11 = 1;
            } else if (sub_u8_sat(c_70CE5, c_70CE6) <= tco_raw && b_FD24_11)
                v_40124 = a;
            else {
                tab_axis_x_u8(TB_f1F0AE_7, vs);
                v_40124 = (sint16)((sint16)tab_curve_u8(TB_f1F0AE_8) * (sint16)a) >> 8;
                b_FD24_11 = 0;
            }
            a = sub_u8_sat(v_40124, c_70BE7);
            if (a < v_40126)
                a = v_40126;
            if (a < v_40124)
                v_40126 = a;
            else
                v_40126 = v_40124;
            if (v_40124 == 0)
                v_40125 = 0;
            else if (v_40126 != 0)
                v_40125 = f_51174(v_40126, c_70BE7);
            else
                v_40125 = v_40124;
            tab_axis_x_u8(TB_f1F0AE_9, v_40125);
            if ((v_40128 = tab_curve_u8(TB_f1F0AE_10)) >= c_70C1D) {
                if (!b_FD24_9) {
                    v_4011F = c_70CB4;
                    b_FD24_9 = 1;
                }
            } else
                b_FD24_9 = 0;
            if (v_4011F != 0) {
                v_4011F--;
                w = (uint16)c_70C1D << 2;
            } else
                w = (uint16)v_40128 << 2;
            if (f_51BD0(w, v_40712) < c_70C1E)
                v_40712 = w;
            else if (w < v_40712)
                v_40712 -= c_70C1E;
            else
                v_40712 += c_70C1E;
            v_40127 = add_u8_s16_sat((uint8)(v_40712 >> 2), (sint8)(v_400EE + 0x80));
            if (sub_u8_sat(v_40129, vb) > c_70D94 && !b_FD24_12) {
                a = v_40129;
                b_FD24_12 = 1;
            } else {
                a = vb;
                b_FD24_12 = 0;
            }
            w = sub_u16_sat(muldiv_u16_sat(v_40127, c_70D85, a), 0x4C);
            v_40129 = vb;
            if (v_40128 >= c_70C1D && w < c_70B49)
                w = c_70B49;
            if (flag_igk_on) {
                if (w > c_70B4A)
                    ecfpwm_igk_off = c_70B4A;
                else if (w < c_70B4B)
                    ecfpwm_igk_off = c_70B4B;
                else
                    ecfpwm_igk_off = w;
                tab_axis_x_u8(TB_f1F0AE_11, ecfpwm_igk_off);
                v_4085C = tab_curve_u16(TB_f1F0AE_12);
                if (b_FD8C_8)
                    ecfpwm_igk_off = v_40123;
                ECF_PWM_START(ecfpwm_igk_off);
            }
            if ((ecfpwm_igk_off < 5 || ecfpwm_igk_off > 0xFA) && i_FC10 <= 2)
                i_FC10 = 2;
        } else {
            v_40120--;
            if (b_FD8C_8) {
                ecfpwm_igk_off = v_40123;
                ECF_PWM_START(ecfpwm_igk_off);
            }
        }
    } else if (b_FD8C_8) {
        ecfpwm_igk_off = v_40123;
        ECF_PWM_START(ecfpwm_igk_off);
    }
}

/* fuel_wall_film_trans_step (430069: 0x45474, 430037: 0x49BBE): wall-film transient fuel compensation. */
extern uint16 v_40DA6, v_40F14, v_41190, x_E348, x_E362;
extern uint16 x_u16_E378, x_u16_E37C;
extern volatile sint16 x_s16_E378, x_s16_E37C;
extern sint32 x_s32_E364, x_s32_E368, x_s32_E36C, x_s32_E378, x_s32_E37C;
extern uint8 v_40425;
extern const uint16 c_7080A, c_7095E;
extern const uint8 c_70B56, c_70B57, c_70D36, c_70D37, c_70D38;
extern const uint8 c_6CEEC[], c_6CEF4[], c_6CF00[], c_6CF08[], c_6CF14[], c_6CF1C[];
extern bit b_FD4C_15, b_FD98_0, b_FD98_2, b_FDA8_1;

extern sint32 abs_s32(sint32 x);
extern sint32 lerp_weighted_s32_sat(sint32 a, sint32 b, uint16 c, uint16 d);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint32 lerp_s16_q16(sint32 a, sint16 b, uint16 f);
extern uint32 f_51250(uint32 a, uint16 b, uint16 f);
extern sint16 mul_s16_shr13_sat(sint16 a, uint16 b);
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern sint16 mul_s16_q15_sat(sint16 a, uint16 b);
extern sint32 mul_s16_u16_s32(sint16 a, uint16 b);
extern sint32 ashr_s32(sint32 x, uint16 n);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);

/* Compute transient wall-film fuel enrichment/leaning compensation. */
void fuel_wall_film_trans_step(void) /* 430069: 0x45474 */
{
    uint16 a;
    sint32 d;
    sint16 s;

    a = (v_40DA6 >> 1) + (v_40F14 >> 1);
    if (b_FD98_0 || b_FD98_2)
        x_E362 = a;
    v_41186 = sub_u16_s16_sat(a, x_E362);
    x_E362 = a;

    if (b_FD4E_0) {
        tab_axis_x_u8(VSEL(0x001D0900UL, 0x001D0867UL), n_32);
        tab_axis_y_u8(ldpm_tco_10, tco);
        if ((sint16)v_41174 >= 0)
            a = tab_map_u8(VSEL(0x001E0E5EUL, 0x001E0C16UL));
        else
            a = tab_map_u8(VSEL(0x001E0DDEUL, 0x001E0B96UL));
        d = mul_s16_u16_s32((sint16)v_41186, a);
        v_41190 = sat_s32_s16(d >> 8);

        if ((sint16)v_41186 < 0)
            a = tab_map_u8(VSEL(0x001E0D9EUL, 0x001E0B56UL));
        else
            a = tab_map_u8(VSEL(0x001E0E1EUL, 0x001E0BD6UL));
        x_s32_E378 = mul_s16_u16_s32((sint16)v_41186, a) >> 1;

        if (abs_s32(d) <= abs_s32(x_s32_E378)) {
            x_s32_E37C = 0;
#pragma c166cc rvstore
            x_s32_E378 = d;
#pragma c166cc rvstore off
        } else {
            x_s32_E37C = d - x_s32_E378;
        }

        if (opst_overrun || opst_puc) {
            if (opst_overrun)
                a = c_70B56;
            else
                a = c_70B57;
            d = x_s32_E37C;
            x_s32_E37C = ashr_s32(mul_s32_u16_sat(x_s32_E37C, a), 8);
            x_s32_E378 = add_s32_sat(x_s32_E378, add_s32_sat(d, -x_s32_E37C));
        }

        if (x_s32_E378 < 0)
            a = tab_dcurve_b_u8((uint16)c_6CF14, n_32);
        else
            a = tab_dcurve_b_u8((uint16)c_6CF1C, n_32);
        if (opst_idle)
            a = sub_u16_sat(a, c_70D36);
        x_s32_E378 = lerp_weighted_s32_sat(x_s32_E378, x_s32_E364, a, 0x0200);
        if (x_s32_E378 < 0)
            x_s32_E378 = x_s32_E378 + 0x0200;
        x_s32_E364 = ashr_s32(x_s32_E378, 9);

        if (x_s32_E368 >= 0)
            x_s32_E37C = lerp_weighted_s32_sat(x_s32_E37C, x_s32_E368, c_70D38, 0x0800);
        else
            x_s32_E37C = lerp_weighted_s32_sat(x_s32_E37C, x_s32_E368, c_70D37, 0x0800);
        if (x_s32_E37C < 0)
            x_s32_E37C = x_s32_E37C + 0x0800;
        x_s32_E368 = ashr_s32(x_s32_E37C, 11);

        a = tab_dmap_bb_u8((uint16)c_6CF08, v_4040B, n_32) << 5;
        s = sub_u16_s16_sat(a, x_E370);
        x_E370 = a;
        if (x_E348 <= c_7080A)
            v_41188 = 0;
        else
            v_41188 = mul_s16_shr13_sat(s, (uint16)ti_pvs_tco_fac << 8);

        if (v_4040B > (add_u16_sat(v_40FFC, c_7080A) >> 8)) {
            x_E372 = (uint16)tab_dcurve_b_u8((uint16)c_6CF00, n_32) << 8;
            b_FDA8_1 = 0;
        } else if (v_4040B < (sub_u16_sat(v_40FFC, c_7080A) >> 8)) {
            x_E372 = (uint16)tab_dcurve_b_u8((uint16)c_6CEEC, n_32) << 8;
        }

#if SW_VERSION == 430037
        x_s32_E36C = (sint32)(f_51250((uint32)x_s32_E36C + 0x80000000UL, (uint16)(v_41188 + 0x8000), x_E372) + 0x80000000UL);
#else
        x_s32_E36C = lerp_s16_q16(x_s32_E36C, (sint16)v_41188, x_E372);
#endif

        tab_axis_x_u8(VSEL(0x001D0919UL, 0x001D0880UL), maf_hi8);
        tab_axis_y_u8(VSEL(0x001D0900UL, 0x001D0867UL), n_32);
        if (x_s32_E364 >= 0)
            x_s32_E378 = mul_s32_u16_sat(x_s32_E364, (uint16)((uint16)tab_map_u8(VSEL(0x001E0B39UL, 0x001E0958UL)) * (uint16)ti_vo_fast_wf) >> 6);
        else
            x_s32_E378 = mul_s32_u16_sat(x_s32_E364, (uint16)((uint16)tab_map_u8(VSEL(0x001E0BB9UL, 0x001E0998UL)) * (uint16)ti_vo_fast_wf) >> 6);

        if (x_s32_E368 >= 0)
            x_s32_E37C = mul_s32_u16_sat(x_s32_E368, (uint16)((uint16)tab_map_u8(VSEL(0x001E0C39UL, 0x001E0A18UL)) * (uint16)ti_vo_slow_wf) >> 6);
        else
            x_s32_E37C = mul_s32_u16_sat(x_s32_E368, (uint16)((uint16)tab_map_u8(VSEL(0x001E0BF9UL, 0x001E09D8UL)) * (uint16)ti_vo_slow_wf) >> 6);

        v_4118A = mul_s16_q15_sat((sint16)x_E36E, (uint16)ti_pvs_vo_fac << 8);

        if (x_s32_E378 > 0x007FFFFFL)
            x_s16_E378 = 0x7FFF;
        else if (x_s32_E378 < -0x007FFFFFL)
            x_s16_E378 = (sint16)0x8000;
        else
            x_s16_E378 = (sint16)((lsh_diag_res_tmp << 8) | (x_u16_E378 >> 8));

        if (x_s32_E37C > 0x007FFFFFL)
            x_s16_E37C = 0x7FFF;
        else if (x_s32_E37C < -0x007FFFFFL)
            x_s16_E37C = (sint16)0x8000;
        else
            x_s16_E37C = (sint16)((lam_cyl_ad_trim << 8) | (x_u16_E37C >> 8));

        s = add_s16_sat(add_s16_sat(x_s16_E378, x_s16_E37C), (sint16)v_4118A);
        if (s == 0)
            goto L_zero;
        {
            if ((uint16)((sint16)abs_s16_to_u16(x_s16_E378) >> v_40425) >= ti_fast_wf_thd_min) {
                if (x_s16_E378 >= 0) {
                    b_FD4E_14 = 1;
                    b_FD4E_13 = 0;
                } else {
                    b_FD4E_13 = 1;
                    b_FD4E_14 = 0;
                }
                v_4118E = x_s16_E378;
            } else if (b_FD4E_14) {
#pragma c166cc cmpwreg
                if (x_s16_E378 <= 0) {
                    b_FD4E_14 = 0;
                    v_4118E = 0;
                } else if (x_s16_E378 < (sint16)v_4118E) {
#pragma c166cc cmpwreg off
                    v_4118E = x_s16_E378;
                }
            } else if (b_FD4E_13) {
#pragma c166cc cmpwreg
                if (x_s16_E378 >= 0) {
                    b_FD4E_13 = 0;
                    v_4118E = 0;
                } else if (x_s16_E378 > (sint16)v_4118E) {
#pragma c166cc cmpwreg off
                    v_4118E = x_s16_E378;
                }
            } else {
                v_4118E = 0;
            }

            if ((uint16)((sint16)abs_s16_to_u16(x_s16_E37C) >> v_40425) >= ti_slow_wf_thd_min) {
                if (x_s16_E37C >= 0) {
                    b_FD4E_12 = 1;
                    b_FD4E_11 = 0;
                } else {
                    b_FD4E_11 = 1;
                    b_FD4E_12 = 0;
                }
                v_4118C = x_s16_E37C;
            } else if (b_FD4E_12) {
#pragma c166cc cmpwreg
                if (x_s16_E37C <= 0) {
                    b_FD4E_12 = 0;
                    v_4118C = 0;
                } else if (x_s16_E37C < (sint16)v_4118C) {
#pragma c166cc cmpwreg off
                    v_4118C = x_s16_E37C;
                }
            } else if (b_FD4E_11) {
#pragma c166cc cmpwreg
                if (x_s16_E37C >= 0) {
                    b_FD4E_11 = 0;
                    v_4118C = 0;
                } else if (x_s16_E37C > (sint16)v_4118C) {
#pragma c166cc cmpwreg off
                    v_4118C = x_s16_E37C;
                }
                goto L_mul;
            L_zero:
                v_41174 = s;
                goto L_clamp;
            } else {
                v_4118C = 0;
            }
        L_mul:
            v_41174 = mul_s16_shr8_sat(
                add_s16_sat(add_s16_sat((sint16)v_4118E, (sint16)v_4118C), (sint16)v_4118A),
                (uint16)tab_dmap_bb_u8((uint16)c_6CEF4, tco, v_40432) << 1);
        }
    }
L_clamp:
    if (v_41174 == 0x8000)
        v_41174++;
    if (abs_s16_to_u16((sint16)v_41174) >= c_7095E) {
        b_FD4C_15 = 1;
        b_FD34_11 = 0;
    } else {
        b_FD4C_15 = 0;
    }
}

extern const uint8 c_70BC7, c_70C79;
extern uint8 v_4007F, v_4021D, v_4021E;
extern uint16 v_40DA8, v_40F16;

#define F45108_RESET_B1() do { \
    if (b_FD9A_6) \
        v_4046B = 0; \
    v_4117A = 0; \
    v_4116E = 0; \
    v_41176 = 0; \
    v_4045A = 0; \
    v_40DA8 = 0; \
    b_FD4C_11 = 0; \
    b_FD4C_7 = 0; \
    b_FD4C_9 = 0; \
    b_FD9A_6 = 0; \
    b_FD4E_6 = 0; \
    b_FD4E_8 = 0; \
} while (0)

#define F45108_RESET_B2() do { \
    if (b_FD9A_9) \
        v_4046C = 0; \
    v_4117C = 0; \
    v_41170 = 0; \
    v_41178 = 0; \
    v_4045B = 0; \
    v_40F16 = 0; \
    b_FD4C_12 = 0; \
    b_FD4C_8 = 0; \
    b_FD4C_10 = 0; \
    b_FD9A_9 = 0; \
    b_FD4E_7 = 0; \
    b_FD4E_9 = 0; \
} while (0)

/* fuel_cat_heat_enrich_step (037 49852): dual-bank fuel/cat-heating enrichment state machine */
void fuel_cat_heat_enrich_step(void) /* 430069: 0x45108 */
{
    uint8 lim;
    uint8 th1;
    uint8 th2;

    if (!b_FD9A_6 && v_4046B < 0xFF)
        v_4046B++;
    if (!b_FD9A_9 && v_4046C < 0xFF)
        v_4046C++;
    if (!opst_puc && !opst_stop && !opst_start) {
        tab_axis_x_u8(VSEL(0x001D067F, 0x001D0615), v_4007F);
        if (knk_ad_ee_loaded) {
            tab_axis_y_u8(VSEL(0x001D0691, 0x001D0627), v_4021D);
            th1 = tab_map_u8(VSEL(0x001D3A4C, 0x001D39C1));
        } else {
            tab_axis_y_u8(VSEL(0x001D068A, 0x001D0620), v_4021D);
            th1 = tab_map_u8(VSEL(0x001D3A10, 0x001D3985));
        }
        if (b_FD9A_6) {
            if (!b_FD4E_6 && sub_u8_sat(th1, c_70BC7) > x_E33B) {
                b_FD4E_6 = 1;
                b_FD4E_8 = 0;
                b_FD4C_11 = 0;
                b_FD4C_7 = 0;
                v_4045A = 0;
                v_4117A = 0;
                v_4116E = 0;
                v_41176 = 0;
            }
            if (!b_FD4E_6 && !b_FD4C_11) {
                if (v_4045A >= c_70C79) {
                    b_FD4C_11 = 1;
                    b_FD4C_7 = 1;
                } else {
                    v_4045A++;
                }
            }
        } else if (b_FD4C_9) {
            if (sub_u8_sat(th1, c_70BC7) > x_E33B) {
                F45108_RESET_B1();
            }
        } else {
            if (!knk_ad_ee_loaded)
                lim = tab_dcurve_b_u8(VSEL(0x5000, 0x4C5C), v_4021D);
            else
                lim = tab_dcurve_b_u8(VSEL(0x5024, 0x4C80), v_4021D);
            if (th1 <= x_E33B && (uint8)(teg_dew_energy_b1 >> 8) > lim) {
                b_FD4E_6 = 0;
                b_FD4E_8 = 1;
                v_40DA8 = 0;
                v_4045A = 0;
                b_FD4C_11 = 0;
                b_FD4C_9 = 1;
            }
        }
        if (knk_ad_ee_loaded) {
            tab_axis_y_u8(VSEL(0x001D0691, 0x001D0627), v_4021E);
            th2 = tab_map_u8(VSEL(0x001D3A4C, 0x001D39C1));
        } else {
            tab_axis_y_u8(VSEL(0x001D068A, 0x001D0620), v_4021E);
            th2 = tab_map_u8(VSEL(0x001D3A10, 0x001D3985));
        }
        if (b_FD9A_9) {
            if (!b_FD4E_7 && sub_u8_sat(th2, c_70BC7) > x_E33B) {
                b_FD4E_7 = 1;
                b_FD4E_9 = 0;
                b_FD4C_12 = 0;
                b_FD4C_8 = 0;
                v_4045B = 0;
                v_4117C = 0;
                v_41170 = 0;
                v_41178 = 0;
            }
            if (!b_FD4E_7 && !b_FD4C_12) {
                if (v_4045B >= c_70C79) {
                    b_FD4C_12 = 1;
                    b_FD4C_8 = 1;
                } else {
                    v_4045B++;
                }
            }
        } else if (b_FD4C_10) {
            if (sub_u8_sat(th2, c_70BC7) > x_E33B) {
                F45108_RESET_B2();
            }
        } else {
            if (!knk_ad_ee_loaded)
                lim = tab_dcurve_b_u8(VSEL(0x5000, 0x4C5C), v_4021E);
            else
                lim = tab_dcurve_b_u8(VSEL(0x5024, 0x4C80), v_4021E);
            if (th2 <= x_E33B && (uint8)(teg_dew_energy_b2 >> 8) > lim) {
                b_FD4E_7 = 0;
                b_FD4E_9 = 1;
                v_40F16 = 0;
                v_4045B = 0;
                b_FD4C_12 = 0;
                b_FD4C_10 = 1;
            }
        }
    } else {
        F45108_RESET_B1();
        F45108_RESET_B2();
    }
}

#undef F45108_RESET_B1
#undef F45108_RESET_B2
