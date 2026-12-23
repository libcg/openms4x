/* lambda_limits.c - lambda control: controller init, limits, sensor heating, adaptation banks (continued).
   Its own translation unit because it calls add_s16_sat through a different prototype than lambda.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "calapi.h"
#include "bankst.h"
#include "globals.h"
#include "protos.h"
#include "calobj.h"

extern const uint16 c_lam_max, c_lam_min;

extern sint16 add_s16_sat(uint16 a, uint16 b);
extern uint16 clamp_u16(uint16 a, uint16 b, uint16 c);

uint16 lam_limit(uint16 a, uint16 b) /* 430069: 0x5ABE8; name inferred */
{
    return clamp_u16(add_u16_s16_sat(0x8000, add_s16_sat(a + OFS16_ZERO, b + OFS16_ZERO)), c_lam_min, c_lam_max);
}

void lam_clamp(uint16 *p) /* 430069: 0x5D086; name inferred */
{
    uint16 k;
    k = clamp_u16(add_u16_s16_sat(0x8000, add_s16_sat(p[11], p[12] + OFS16_ZERO)), c_lam_min, c_lam_max);
    p[12] = OFS16_ZERO;
    p[9] = 0x8000;
    p[11] = 0;
    p[4] = lam_limit(p[4], k);
    p[5] = lam_limit(p[5], k);
    p[16] = lam_limit(p[16], k);
    p[15] = lam_limit(p[15], k);
}

/* lam_adapt_limits_update (037 f37_43586): lambda adaptation step for the bank block at p (called by lam_ctrl_main_step / f37_4049C after
   lam_lch_avg_check and lam_lch_delta_check whenever the byte at C5 changes).  If a blocking condition holds, it recentres the block like
   lam_clamp.  Otherwise, once the byte has moved far enough from its last value, it runs either the factor
   adaptation (ti_ad_fac_update) or the additive one (ti_ad_add_step) and limits the four lambda words by the result. */
#define LA_B2   VSEL(0xB2, 0xAD)
#define LA_C5   VSEL(0xC5, 0xBF)
extern const uint16 c_70780, c_707C2, c_n_ti_ad_add_max;
extern const uint8 c_tco_ti_ad_min, c_70D51, c_70BBD, c_70BBC, c_70BD8, c_70BD7, c_70D33, c_70D34, c_70D35;
extern uint16 n_engine;
extern uint8 tia;
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern uint8 tab_curve_u8(uint32 p);
extern uint16 ti_ad_fac_update(uint16 *p, uint16 a, uint8 k);
extern uint16 ti_ad_add_step(uint16 *p, uint8 b);
extern bit b_FDB0_10, b_FDB0_11, b_FDB0_13, b_FD3C_14, b_FD3C_15;

/* Update and clamp additive/multiplicative lambda adaptation limits for bank p. */
void lam_adapt_limits_update(uint16 *p) /* 430069: 0x5CA2E */
{
    uint16 k;
    uint8 s, lo, hi;

    if (!flt_maf_sensor
        && ((lam_bank_sel && !flt_o2_up_b2_stuck && !flt_o2_up_bank2 && !flt_o2_up_b2_diag) || (!lam_bank_sel && !flt_o2_up_b1_stuck && !flt_o2_up_bank1 && !flt_o2_up_b1_diag))
        && !flt_cp_valve_stage && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 && !flt_misfire_cyl5 && !flt_misfire_cyl6
        && !b_FDB6_14 && !b_FDB6_15 && !b_FDB8_0 && !b_FDB8_1 && !b_FDB8_2 && !b_FDB8_3 && !flt_cp_purge_flow && !b_FD2A_4) {
        if (b_FDB0_13 && maf_kgh < c_70780 && tco > c_tco_ti_ad_min && tia < c_70D51 && b_FDB0_10 && b_FDB0_11
            && !flt_tps_plaus && !flt_tia_plaus && !flt_crank_cam_sync && !flt_vanos_in_stage && !flt_vanos_ex_stage
            && !flt_tco_plaus && !b_FDC2_15 && !b_FDC2_13 && !flt_sa_valve_stage && !flt_sa_flow_diag && flag_sa_diag_done
            && ((lam_bank_sel && !flt_o2_heat_up_b2 && !b_FDB4_7 && !b_FDB4_11) || (!lam_bank_sel && !flt_o2_heat_up_b1 && !b_FDB4_5 && !b_FDB4_9))
#if SW_VERSION == 430069
            && ((lam_bank_sel && !b_FD3C_15) || (!lam_bank_sel && !b_FD3C_14))
#endif
            ) {
            if (opst_idle) {
                if ((uint8)(((uint8 *)p)[LA_C5] - ((uint8 *)p)[LA_B2]) >= c_70BBD)
                    goto step;
                return;
            } else if ((uint8)(((uint8 *)p)[LA_C5] - ((uint8 *)p)[LA_B2]) < c_70BBC)
                return;
            step: {
                ((uint8 *)p)[LA_B2] = ((uint8 *)p)[LA_C5];
                tab_axis_x_u8(TB_f5CA2E_1, n_32);
                hi = tab_curve_u8(TB_f5CA2E_2);
                lo = tab_curve_u8(TB_f5CA2E_3);
                if (((maf_hi8 > c_70BD8 || n_engine > c_707C2) && lo < maf_hi8 && hi > maf_hi8)
                    || (maf_hi8 < c_70BD7 && n_engine < c_n_ti_ad_add_max)) {
                    lam_cat_mon_active = 1;
                    if (b_FD94_2 && cppwm > 0)
                        s = c_70D34;
                    else if (opst_idle)
                        s = c_70D35;
                    else
                        s = c_70D33;
                    if ((maf_hi8 > c_70BD8 || n_engine > c_707C2) && lo < maf_hi8 && hi > maf_hi8) {
                        k = ti_ad_fac_update(p, p[16], s);
                        goto limit;
                    }
                } else {
                    lam_cat_mon_active = 0;
                    return;
                }
            }
        } else {
            lam_cat_mon_active = 0;
            ((uint8 *)p)[LA_B2] = ((uint8 *)p)[LA_C5];
            return;
        }
        k = ti_ad_add_step(p, s);
    } else {
        lam_cat_mon_active = 0;
        ((uint8 *)p)[LA_B2] = ((uint8 *)p)[LA_C5];
        k = clamp_u16(add_u16_s16_sat(0x8000, add_s16_sat(p[11], p[12] + OFS16_ZERO)), c_lam_min, c_lam_max);
        p[9] = p[12] = 0x8000;
        p[11] = 0;
    }
limit:
    p[4] = lam_limit(p[4], k);
    p[5] = lam_limit(p[5], k);
    p[16] = lam_limit(p[16], k);
    p[15] = lam_limit(p[15], k);
}

static inline bit nzw(uint16 x) { return x != 0; }
extern uint8 f_51174(uint8 a, uint8 b);
extern uint16 f_511B6(uint16 a, uint16 b, uint16 c);
extern void v40135_mask_clr(void);
struct bk3a { uint8 b0, b1, cnt, st3, nxt, st, v6, b7; uint16 w8, wA, wC; };
struct bp3a { const uint8 *p0, *p2, *p4; const uint16 *p6, *p8; const uint8 *pA; };
extern struct bk3a v_40F66, v_40F7E, v_40FA6, v_40FBE;
extern const struct bp3a c_6CC14[];
extern bit b_FD1A_5, b_FD1A_6, b_FD1A_8, b_FD1A_9, b_FD12_1, b_FD12_2, b_FD26_0, b_FD42_3, b_FD42_4, b_FD42_5,
	b_FD8C_14, b_FD8C_15, b_FD8E_0, b_FD8E_1, b_FD40_13, b_FD40_14, b_FD3C_10, b_FD3C_11, b_FD3C_13,
	opst_puc, b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD3C_3, b_FD3E_0, b_FD3E_1, b_FDB4_4, b_FDB4_6, b_FDB4_8, b_FDB4_10;
extern uint8 y_40433, y_40402, y_403FD, y_40D0F, y_40E7D, y_403DB, v_4007F;
struct bf3a { uint16 lo:10, b10:1, b11:1, hi:4; };
extern struct bf3a s_40C6A, s_40DD8;
extern uint16 w_40C6A, w_40DD8, w_40C20, w_40C22, w_40C24, w_40C26, x_E3E4, v_40C6E, v_40DDC, x_E0E4;
extern const uint8 y_70CED, y_70CA0, y_70B70, y_70B36, y_70B35;
extern const uint16 w_7093E, w_70940, w_70888;
extern uint8 lsh_duty_calc(void), lsh_duty_vb_scale(uint8 a);
extern void lsh_pwm_duty_store(uint8 *p), lsh_pwm_slot_start(uint8 *p), lam_ch_cal_limit_load(uint16 n);
extern uint32 sub_u32_sat(uint32 a, uint32 b);

/* lsh_heater_bank_fsm: per-bank state machine over the four 24-byte bank records at 0x8F66/0x8F7E/0x8FA6/0x8FBE,
   bank range and step from b_FD1A_x, bank parameters from the pointer table c_6CC14. */
/* 430069 passes these values through lsh_duty_vb_scale; 430037 uses them directly */
#if SW_VERSION == 430069
#define V69_3B45C(x) lsh_duty_vb_scale(x)
#else
#define V69_3B45C(x) (x)
#endif
#define ldp_751F6 VSEL(0x001D11F6, 0x001D10BE)
#define ip_759C6 VSEL(0x001D39C6, 0x001D393B)
#pragma c166cc swtab 6CC44,6CC52
void lsh_heater_bank_fsm(void) /* 430069: 0x3A61A; name inferred */
{
	uint8 mask, step, last;
	struct bk3a *p;
	if (!flag_vb_low_supply && !opst_start && !opst_stop) {
		if (cfg_cat_2bank_4o2) { step = 1; last = 3; mask = 15; }
		else if (cfg_cat_2bank_2o2) { step = 1; last = 1; mask = 3; }
		else if (cfg_cat_1bank_2o2) { step = 2; last = 2; mask = 5; }
		else if (b_FD1A_5) { step = 1; last = 0; mask = 1; }
		else { step = 0; last = 0; }
		if (y_40433 >= y_70CED && (!teg_dew_b2_dry || !teg_dew_b1_dry))
			y_403FD = f_51174(y_403FD, 1);
		for (y_40402 = 0; last >= y_40402; y_40402 += step) {
			switch (y_40402) {
			case 0:
				b_FD42_3 = b_FD8C_14; p = &v_40F66; b_FD42_4 = teg_dew_b2_dry;
				b_FD42_5 = nzw((w_40C6A >> 10) & 1);
				break;
			case 1:
				b_FD42_3 = b_FD8C_15; p = &v_40F7E; b_FD42_4 = teg_dew_b2_dry;
				b_FD42_5 = nzw((w_40DD8 >> 10) & 1);
				break;
			case 2:
				b_FD42_3 = b_FD8E_0; p = &v_40FA6; b_FD42_4 = teg_dew_b1_dry;
				b_FD42_5 = nzw((w_40C6A >> 11) & 1);
				break;
			case 3:
				b_FD42_3 = b_FD8E_1; p = &v_40FBE; b_FD42_4 = teg_dew_b1_dry;
				b_FD42_5 = nzw((w_40DD8 >> 11) & 1);
				break;
			}
			switch (p->st) {
			case 0:
				lsh_pwm_slot_start(&p->v6);
				if (cfg_cat_obd_en) break;
				if (b_FD42_4) {
					if (y_70CA0 == 0) p->nxt = 5; else p->nxt = 4;
				} else if (y_40433 < y_70CED) {
					p->nxt = 1;
				} else if (*c_6CC14[y_40402].p4 >= y_403FD && *c_6CC14[y_40402].pA < *c_6CC14[y_40402].p0
					   && *c_6CC14[y_40402].pA > *c_6CC14[y_40402].p2) {
					p->nxt = 2;
				} else
					p->nxt = 3;
				break;
			case 1:
				if (y_40433 < y_70CED) {
					if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
					lsh_pwm_duty_store(&p->v6);
				} else if (!b_FD42_4) {
					if (*c_6CC14[y_40402].p4 >= y_403FD && *c_6CC14[y_40402].pA < *c_6CC14[y_40402].p0
					    && *c_6CC14[y_40402].pA > *c_6CC14[y_40402].p2)
						p->nxt = 2;
					else
						p->nxt = 3;
				} else {
					if (y_70CA0 == 0) p->nxt = 5; else p->nxt = 4;
				}
				break;
			case 2:
				if (!b_FD42_4) {
#if SW_VERSION == 430069
					if (*c_6CC14[y_40402].p4 >= y_403FD && *c_6CC14[y_40402].pA < *c_6CC14[y_40402].p0
					    && *c_6CC14[y_40402].pA > *c_6CC14[y_40402].p2) {
						p->v6 = lsh_duty_vb_scale(0xFF);
						lsh_pwm_duty_store(&p->v6);
					} else
						p->nxt = 3;
#else
					if (!(*c_6CC14[y_40402].p4 >= y_403FD && *c_6CC14[y_40402].pA < *c_6CC14[y_40402].p0
					      && *c_6CC14[y_40402].pA > *c_6CC14[y_40402].p2))
						p->nxt = 3;
#endif
				} else {
					if (y_70CA0 == 0) p->nxt = 5; else p->nxt = 4;
				}
				break;
			case 3:
				if (b_FD42_4) {
					if (y_70CA0 == 0) p->nxt = 5; else p->nxt = 4;
				} else {
					if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
					lsh_pwm_duty_store(&p->v6);
				}
				break;
			case 4:
				if (p->cnt < y_70CA0) {
					p->cnt++;
#if SW_VERSION == 430069
					p->v6 = lsh_duty_vb_scale(0xFF);
					lsh_pwm_duty_store(&p->v6);
#endif
				} else
					p->nxt = 5;
				break;
			case 5:
				if (*c_6CC14[y_40402].p6 < w_7093E && b_FD42_5) {
					p->nxt = 6;
					break;
				}
				if (*c_6CC14[y_40402].p6 >= w_7093E) b_FD42_5 = 1;
				if (!b_FD42_3) {
					tab_axis_x_u16(ldp_751F6, *c_6CC14[y_40402].p8);
					p->v6 = V69_3B45C(tab_curve_u8(ip_759C6));
				} else
					p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				break;
			case 6:
				if ((uint32)*c_6CC14[y_40402].p6 > sub_u32_sat((uint32)w_7093E + w_70940, 0x842)) {
					if (y_70CA0 == 0) p->nxt = 5; else p->nxt = 7;
				} else {
					if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
					lsh_pwm_duty_store(&p->v6);
				}
				break;
			}
			switch (p->nxt) {
			case 1:
				if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 1;
				break;
			case 2:
				if (!b_FD42_3) p->v6 = V69_3B45C(0xFF); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 2;
				break;
			case 3:
				if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 3;
				break;
			case 4:
				p->cnt = 0;
				if (!b_FD42_3) p->v6 = V69_3B45C(0xFF); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 4;
				break;
			case 5:
				if (!b_FD42_3) {
					tab_axis_x_u16(ldp_751F6, *c_6CC14[y_40402].p8);
					p->v6 = V69_3B45C(tab_curve_u8(ip_759C6));
				} else
					p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 5;
				b_FD42_5 = 0;
				lam_ch_cal_limit_load(y_40402);
				if (y_40402 < 2) {
					if ((v_40F66.st == 5 || !(uint8)(1 & mask)) && (v_40F7E.st == 5 || !(uint8)(2 & mask))) {
						v40135_mask_clr(1);
						b_FD40_14 = 1;
					}
				} else if ((v_40FA6.st == 5 || !(uint8)(4 & mask)) && (v_40FBE.st == 5 || !(uint8)(8 & mask))) {
					if (w_70888 == 0) b_FD3C_13 = 1; else x_E3E4 = w_70888;
					b_FD40_13 = 1;
				}
				break;
			case 6:
				if (!b_FD42_3) p->v6 = lsh_duty_calc(); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st3 = p->st = 6;
				lam_ch_e412_clear(y_40402);
				if (y_40402 < 2) {
					v40135_mask_set(1);
					b_FD40_14 = 0;
				} else {
					x_E3E4 = 0;
					v40133_mask_clr(1);
					y_40D0F = 0x80;
					y_40E7D = 0x80;
					if (!b_FD3C_10) w_40C20 = 0;
					if (!b_FD3C_11) w_40C22 = 0;
					w_40C24 = 0;
					w_40C26 = 0;
					y_403DB = 0;
					b_FD40_13 = 0;
					b_FD3C_13 = 0;
				}
				break;
			case 7:
				p->cnt = 0;
				if (!b_FD42_3) p->v6 = V69_3B45C(0xFF); else p->v6 = p->b1;
				lsh_pwm_duty_store(&p->v6);
				p->st = 4;
				p->st3 = 6;
				lam_ch_e412_clear(y_40402);
				if (y_40402 < 2) {
					v40135_mask_set(1);
					b_FD40_14 = 0;
				} else
					b_FD40_13 = 0;
				break;
			}
			p->nxt = 8;
#if SW_VERSION == 430069
			p->wA = mulfrac_u16(vb_adc_raw * vb_adc_raw, (uint16)p->v6 << 8);
			switch (y_40402) {
			case 0: p->wC = f_511B6(p->wC, mul_u16_sat(p->wA / 100, y_70B70), (uint16)y_70B36 << 8); break;
			case 1: p->wC = f_511B6(p->wC, mul_u16_sat(p->wA / 100, y_70B70), (uint16)y_70B36 << 8); break;
			case 2: p->wC = f_511B6(p->wC, mul_u16_sat(p->wA / 100, y_70B70), (uint16)y_70B35 << 8); break;
			case 3: p->wC = f_511B6(p->wC, mul_u16_sat(p->wA / 100, y_70B70), (uint16)y_70B35 << 8); break;
			}
#endif
			switch (y_40402) {
			case 0: s_40C6A.b10 = b_FD42_5; break;
			case 1: s_40DD8.b10 = b_FD42_5; break;
			case 2: s_40C6A.b11 = b_FD42_5; break;
			case 3: s_40DD8.b11 = b_FD42_5; break;
			}
		}
	} else {
		lam_ch0_diag_state_reset(); lam_ch1_diag_state_reset(); lam_ch2_diag_state_reset(); lam_ch3_diag_state_reset();
	}
}
#pragma c166cc swtab off
