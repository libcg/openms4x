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

extern uint8 x_E00D;
extern uint16 x_E68A;

/* mon_l2_torque_check (430069: 0x11A1A, 430037: 0x118DA): monitoring controller torque-plausibility and checkword update. */
extern uint8 v_40064, v_40065, v_40066, v_40067, v_40068, v_40069, v_4006A, v_4006B;
extern uint8 v_4006C, v_4006D, v_4006E, v_4006F, v_40070, v_40072, v_40073;
extern volatile uint8 v_40071;
extern uint8 v_40074, v_40075, v_40076, v_40077, v_40078;
extern uint16 v_404FC, v_404FE;
extern uint8 v_u8_404FE, v_404FF;
extern uint16 x_E0C2;
extern uint16 i_FD86, i_FD88, i_FD8A;
extern const uint8 c_70A74, c_70A75, c_70ABF, c_70AC0, c_70B4D, c_70BDD, c_70C08, c_70CCD, c_70D69, c_70D6A;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_5, b_FD86_6, b_FD86_7;
extern bit b_FD86_8, b_FD86_9, b_FD86_10, b_FD86_11, b_FD86_13, b_FD86_14, b_FD86_15;
extern bit b_FD88_10, b_FD88_11, b_FD88_12, b_FD88_13, b_FD88_14, b_FD88_15;

extern void f_50462(uint32 tab, uint16 x);
extern uint8 f_5042E(uint32 tab);
extern sint16 f_50454(uint32 tab);
extern void f_50060(uint32 tab, uint16 x);
extern void f_50002(uint32 tab, uint16 x);
extern uint8 f_5029A(uint32 tab);
extern uint8 f_50262(uint32 tab);
extern uint8 f_51174(uint8 a, uint8 b);
extern uint8 f_5115E(uint8 a, sint8 b);
extern uint16 f_51BFE(uint16 a, uint16 b);
extern uint8 f_51A16(uint8 a, uint8 b);
extern uint8 f_51BC4(uint8 a, uint8 b);
extern bit f_11F94(uint8 *p, uint16 pad, uint8 inc, uint8 lim);
extern void dec_u8_sat(uint8 *p, uint16 pad);

#pragma c166cc aliased i_FD88
#pragma c166cc frpackb on
#pragma c166cc wrbcmp on
/* Level-2 safety monitor torque/load plausibility check. */
void mon_l2_torque_check(void) /* 430069: 0x11A1A */
{
    uint16 cnt;
    uint16 avg;
    uint8 lim;
    uint8 dif;
#if SW_VERSION == 430037
    auto uint8 b;
    auto uint8 a;
#else
    auto uint8 a;
    auto uint8 b;
#endif
    auto uint16 ramp;
    auto uint8 tmr;

    f_50462(0x001D0000UL, x_E00D);
    v_40064 = f_5042E(VSEL(0x001D1D5BUL, 0x001D1C8FUL));
    v_40065 = f_5042E(VSEL(0x001D1D65UL, 0x001D1C99UL));
    v_40066 = f_5042E(VSEL(0x001D1CD2UL, 0x001D1C06UL));
    v_40067 = f_5042E(VSEL(0x001D1F45UL, 0x001D1E6FUL));
#if SW_VERSION != 430037
    v_40068 = f_5042E(0x001D1F3BUL);
#endif
    v_404FF = f_5042E(VSEL(0x001D1F4FUL, 0x001D1E79UL));
    v_u8_404FE = 0;
    v_40069 = f_5042E(VSEL(0x001D1E75UL, 0x001D1DA9UL));
    v_4006A = f_5042E(VSEL(0x001D1E85UL, 0x001D1DB9UL));
    v_4006B = f_5042E(VSEL(0x001D1CC2UL, 0x001D1BF6UL));
    v_4006C = f_5042E(VSEL(0x001D1984UL, 0x001D1738UL));
    v_4006D = f_5042E(VSEL(0x001D197AUL, 0x001D172EUL));
    v_404FC = f_50454(VSEL(0x001E1392UL, 0x001E118CUL));
    v_4006E = f_5042E(VSEL(0x001D18BEUL, 0x001D1672UL));
    v_4006F = f_5042E(VSEL(0x001D18C8UL, 0x001D167CUL));
    i_FD8A = f_50454(VSEL(0x001E134EUL, 0x001E1148UL));
    i_FD86 = f_50454(VSEL(0x001E1326UL, 0x001E1120UL));
    i_FD88 = f_50454(VSEL(0x001E133AUL, 0x001E1134UL));

    ramp = v_404FE;
    tmr = v_40069;

    if (b_FD86_0) {
        if (v_40065 > v_40064) {
            f_50060(VSEL(0x001F2C23UL, 0x001F1ED7UL), v_40066);
            f_50002(VSEL(0x001F2C2CUL, 0x001F1EE0UL), v_40065);
            a = f_5029A(VSEL(0x001E10A1UL, 0x001E0E30UL));
            v_40070 = v_40065;
        } else {
            f_50060(VSEL(0x001F2C23UL, 0x001F1ED7UL), v_40066);
            f_50002(VSEL(0x001F2C2CUL, 0x001F1EE0UL), v_40064);
            a = f_5029A(VSEL(0x001E10A1UL, 0x001E0E30UL));
            v_40070 = v_40064;
        }

        f_50060(VSEL(0x001F2BFFUL, 0x001F1EB3UL), v_40066);
        f_50002(VSEL(0x001F2C08UL, 0x001F1EBCUL), v_4006A);
        a = f_51174(a, f_5029A(VSEL(0x001E1061UL, 0x001E0DF0UL)));

        if (a > f_51174(v_40067, c_70D69))
            ;
        else
            a = f_51174(v_40067, c_70D69);
        v_40071 = a;
#if SW_VERSION != 430037
        if (a > f_51174(v_40068, c_70D69))
            ;
        else
            a = f_51174(v_40068, c_70D69);
        v_40071 = a;
#endif

        if (((uint16)a << 8) >= ramp) {
            ramp = (uint16)a << 8;
            tmr = c_70CCD;
        } else if (tmr != 0) {
            tmr--;
        } else {
            ramp = f_51BFE(ramp, (uint16)c_70D6A << 4);
            if (ramp < ((uint16)a << 8))
                ramp = (uint16)a << 8;
        }
        v_404FE = ramp;
        v_40069 = tmr;
    }

    cnt = v_404FC;
    if (b_FD86_0) {
        f_50060(VSEL(0x001D0521UL, 0x001D04DDUL), v_40066);
        f_50002(VSEL(0x001D052AUL, 0x001D04E6UL), v_4006B);
        b = f_5115E(f_5029A(VSEL(0x001D3195UL, 0x001D3198UL)), (sint8)(v_4006D - 0x80));

        v_40077 = (uint8)(avg = ~((uint16)(v_4006C + v_4006C + v_4006C + v_4006C + v_4006C + v_4006C) / 6));
        v_40078 = b;
        if ((uint8)avg > b)
            b = 0;
        else
            b -= (uint8)avg;
        v_40075 = b;

        f_50060(VSEL(0x001D0314UL, 0x001D02DAUL), b);
        b = f_50262(VSEL(0x001D263FUL, 0x001D24ECUL));
        v_40076 = b;

        if (cnt == 0 || !b_FD86_13) {
            if (b > c_70B4D)
                ;
            else
                b = c_70B4D;
        }
        if (cnt != 0 && !b_FD86_14 && !b_FD86_15)
            cnt--;

        f_50060(VSEL(0x001D0AE9UL, 0x001D0A16UL), v_40066);
        f_50002(VSEL(0x001D0AFAUL, 0x001D0A27UL), v_4006B);
        b = f_51A16(b, f_5029A(VSEL(0x001E1121UL, 0x001E0EA4UL)));
        v_40072 = b;
        v_404FC = cnt;
    }

    if (b_FD86_0) {
        v_40073 = dif = f_51BC4(v_40072, v_404FF);
        f_50060(VSEL(0x001D0ACDUL, 0x001D09FAUL), v_40066);
        f_50002(VSEL(0x001D0AD2UL, 0x001D09FFUL), v_404FF);
        v_40074 = lim = f_5029A(VSEL(0x001E10E1UL, 0x001E0E70UL));
        if (dif > lim) {
            if (f_11F94(&v_4006E, 0, c_70A74, c_70ABF))
                b_FD88_14 = 1;
        } else {
            dec_u8_sat(&v_4006E, 0);
        }
    }

    if (b_FD86_1 && (i_FD8A & 0x003F) && v_40066 > c_70C08) {
        if (f_11F94(&v_4006F, 0, c_70A75, c_70AC0))
            b_FD88_15 = 1;
    } else {
        dec_u8_sat(&v_4006F, 0);
    }

    if ((b_FD86_6 | b_FD86_8) || (b_FD86_3 | b_FD88_15) ||
        (b_FD86_4 | b_FD88_14) || (b_FD86_2 | b_FD86_5) ||
        (b_FD86_7 | b_FD86_9)) {
        b_FD88_13 = 1;
        if ((b_FD88_15 | b_FD86_9) || b_FD86_10) {
            b_FD88_12 = 1;
            if (b_FD88_15)
                b_FD88_11 = 1;
        } else {
            b_FD88_10 = 1;
        }
    } else if (b_FD86_10) {
        b_FD86_11 = 1;
        b_FD88_13 = 1;
        b_FD88_12 = 1;
    } else if (b_FD86_11) {
        b_FD88_13 = 0;
        b_FD88_12 = 0;
        b_FD86_11 = 0;
    }

    if (c_70BDD) {
        x_E68A = (v_404FE - v_40072 + v_40070 + v_40065 + v_40067
#if SW_VERSION != 430037
                  + v_40068
#endif
                  + v_4006E + ((uint16)v_4006F << 8)) ^ i_FD88;
    } else {
        x_E68A = x_E00D;
        x_E0C2 = (v_404FE - v_40072 + v_40070 + v_40065 + v_40067
#if SW_VERSION != 430037
                  + v_40068
#endif
                  + v_4006E + ((uint16)v_4006F << 8)) ^ i_FD88;
    }
}
#pragma c166cc wrbcmp off
#pragma c166cc frpackb off

/* mon_l2_ign_tq_limit: the mirrored pair v_40013/v_40014 and v_404C2/v_404C4 (a mismatch sets mon_l2_fault_latch, clears mon_l2_fault_latch_inv);
   with b_FD0A_13 the byte from the maps over mon_l2_rpm_cmp/v_40059, less the mean of iga_cyl_1_u8_arr, its limit c_712F1 and
   countdown v_404C2; x_E007 marks entry (+5) and exit (<<1). */
extern uint8 x_E007, i_u8_arr_FBAB[6];
extern const uint8 c_712F1;
extern bit b_FD0A_13, b_FD54_2;
void mon_l2_ign_tq_limit(void) /* 430069: 0x523AE; name inferred */
{
	uint16 n;
	uint8 m, a;

	x_E007 += 5;
	if ((uint8)~v_40014 != v_40013) {
		mon_l2_fault_latch = 1;
		mon_l2_fault_latch_inv = 0;
	}
	n = v_404C2;
	if (~v_404C4 != v_404C2) {
		mon_l2_fault_latch = 1;
		mon_l2_fault_latch_inv = 0;
	}
	if (b_FD0A_13) {
		tab_axis_x_u8(TB_f523AE_1, mon_l2_rpm_cmp);
		tab_axis_y_u8(TB_f523AE_2, v_40059);
		a = add_u8_s16_sat(tab_map_u8(TB_f523AE_3), 0);
		m = ~((uint16)(iga_cyl_1_u8_arr[0] + iga_cyl_1_u8_arr[1] + iga_cyl_1_u8_arr[2] + iga_cyl_1_u8_arr[3] +
		       iga_cyl_1_u8_arr[4] + iga_cyl_1_u8_arr[5]) / 6);
		if (m > a)
			a = 0;
		else
			a -= m;
		tab_axis_x_u8(TB_f523AE_4, a);
		a = tab_curve_u8(TB_f523AE_5);
		if (n == 0 || !b_FD54_2) {
			if (a > c_712F1) {
			} else
				a = c_712F1;
		}
		if (n != 0 && !opst_stop && !opst_start)
			n--;
		tab_axis_x_u8(TB_f523AE_6, mon_l2_rpm_cmp);
		tab_axis_y_u8(TB_f523AE_7, v_40059);
		a = mul_hi_shr7_u8(a, tab_map_u8(TB_f523AE_8));
		v_40013 = a;
		v_40014 = ~a;
		if (a != v_40013) {
			mon_l2_fault_latch = 1;
			mon_l2_fault_latch_inv = 0;
		}
		v_404C2 = n;
		v_404C4 = ~n;
		if (n != v_404C2) {
			mon_l2_fault_latch = 1;
			mon_l2_fault_latch_inv = 0;
		}
	}
	x_E007 = x_E007 << 1;
}

/* mon_l2_load_limit_step: the mirrored pairs v_406AC/v_406AE (a 16-bit level) and v_400B1/v_400B2 (its hold counter); with
   b_FD0A_13 the byte from two maps (combined by f_51174, then at least f_51174 of v_4002A and, in 430069, of
   v_4002C with c_7130A) into v_400B0; the level follows it up at once, holds for c_71303 passes, then falls by
   c_7130B * 16 per pass, not below it. x_E007 marks entry (+7) and exit (<<1). */
extern volatile uint8 v_400AE;
extern const uint8 c_7130A, c_71303, c_7130B;
/* at least f_51174(a, c_7130A), spelled as the stock keeps it (an empty then-arm) */
#define MAX_F51174(v, a) if ((v) > f_51174(a, c_7130A)) { } else (v) = f_51174(a, c_7130A)
void mon_l2_load_limit_step(void) /* 430069: 0x53A3A; name inferred */
{
	uint16 lim;
#if SW_VERSION == 430069
	uint8 w;
#endif
	uint8 cnt, v;

	x_E007 += 7;
	lim = v_406AC;
	if ((uint16)~v_406AE != v_406AC)
		COPY_CHECK_FAIL();
	cnt = v_400B1;
	if ((uint8)~v_400B2 != v_400B1)
		COPY_CHECK_FAIL();
	if (b_FD0A_13) {
		tab_axis_x_u8(TB_f53A3A_1, mon_l2_rpm_cmp);
		if (v_4004C > v_4007D) {
			tab_axis_y_u8(TB_f53A3A_2, v_4004C);
		} else {
			tab_axis_y_u8(TB_f53A3A_2, v_4007D);
		}
		v = tab_map_u8(TB_f53A3A_3);
		tab_axis_x_u8(TB_f53A3A_4, mon_l2_rpm_cmp);
		tab_axis_y_u8(TB_f53A3A_5, v_4000F);
#if SW_VERSION == 430069
		v_400AE = w = tab_map_u8(TB_f53A3A_6);
		v = f_51174(v, w);
		(void)v_400B3;
		if ((uint8)~v_400B4 != v_400B3)
			COPY_CHECK_FAIL();
		v_400B3 = v;
		v_400B4 = ~v;
		if (v != v_400B3)
			COPY_CHECK_FAIL();
		MAX_F51174(v, v_4002A);
		v_400B0 = v;
		MAX_F51174(v, v_4002C);
		v_400B0 = v;
#else
		v = f_51174(v, tab_map_u8(TB_f53A3A_6));
		MAX_F51174(v, v_4002A);
		v_400B0 = v;
#endif
		if (((uint16)v << 8) >= lim) {
			lim = (uint16)v << 8;
			cnt = c_71303;
		} else if (cnt != 0)
			cnt--;
		else {
			lim = sub_u16_sat(lim, (uint16)c_7130B << 4);
			if (lim < ((uint16)v << 8))
				lim = (uint16)v << 8;
		}
	}
	v_406AC = lim;
	v_406AE = ~lim;
	if (lim != v_406AC)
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

/* mon_l2_fault_env_check: fault environment and safety-bit monitor. Fills the environment bytes v_40079..v_4007C for the pending
   fault reports, reports faults 148..150, then checks every safety bit against its inverted marker in i_FDFE
   (mon_l2_fault_latch / mon_l2_fault_latch_inv on a mismatch), recomputes b_FD0C_3, b_FD0A_12..15, b_FD0C_0..2 with their markers, refreshes
   v_4007D and its inverted copy v_4007E, and ORs the fault-inhibit bytes into cyl_fuel_cut_mask. */
extern uint8 v_40079, v_4007A, v_4007B, v_4007C, v_4007D, v_4007E, v_4002C, v_40030, v_4004D, v_40036, v_4002A,
	mon_l2_rpm_cmp, v_40059, v_404F5, v_40057, v_40058, v_406AD, v_40013, v_40009, fcut_req_mon_l2_b, fcut_req_ign_coil, fcut_req_misfire_cat, fcut_req_ds2_acr,
	fcut_req_tps_adapt, fcut_req_mon_l2_a, fcut_req_tq_limit, fcut_req_overrun, fcut_req_knock, vb_adc_raw, ecu_sys_state, x_E377, x_E0FF, x_E59D, x_E012, x_E010;
extern uint16 x_E14C;
extern sint16 i_FDD4;
extern const uint16 c_712D6, c_712D8;
extern const uint8 c_712F7;
extern const uint8 c_6DD46[], c_6DD5C[], c_6DD72[];
extern bit b_FD0A_12, b_FD0A_13, b_FD0A_14, b_FD0A_15, b_FD0A_5, b_FD0A_6, b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD16_5, b_FDC4_4, b_FDC4_5, b_FDC4_6;
void mon_l2_fault_env_check(void) /* 430069: 0x535D8; name inferred */
{
	uint8 v;

#if SW_VERSION == 430069   /* 430037 has no environment block 8 */
	if (b_FD0A_6) {
		fmon_fault_type = 8;
		v_40079 = 8;
		v_4007A = v_4002C;
		v_4007B = v_40030;
		v_4007C = vb_adc_raw;
	}
#endif
	if (b_FD0A_9) {
		fmon_fault_type = 8;
		v_40079 = 7;
		v_4007A = x_E377;
		v_4007B = v_4004D;
		v_4007C = b_FD0A_14;
	}
	if (b_FD0A_5) {
		fmon_fault_type = 8;
		v_40079 = 6;
		v_4007A = v_40036;
		v_4007B = v_4002A;
		v_4007C = vb_adc_raw;
	}
	if (b_FD0A_10) {
		fmon_fault_type = 8;
		v_40079 = 5;
		v_4007A = mon_l2_rpm_cmp;
		v_4007B = v_40059;
		v_4007C = v_404F5;
	}
	if (b_FD0A_11) {
		fmon_fault_type = 8;
		v_40079 = 4;
		v_4007A = x_E14C >> 6;
		v_4007B = v_40057;
		v_4007C = v_40058;
	}
	if (b_FD08_7) {
		fmon_fault_type = 8;
		v_40079 = 3;
		v_4007A = x_E0FF;
		v_4007B = (x_E532 & 0x03FF) >> 2;
		v_4007C = (x_E52A & 0x03FF) >> 2;
	}
	if (b_FD08_6) {
		fmon_fault_type = 8;
		v_40079 = 2;
		v_4007A = mon_l2_rpm_cmp;
		v_4007B = x_E59D;
		v_4007C = ecu_sys_state;
	}
	if (b_FD08_0) {
		fmon_fault_type = 8;
		v_40079 = 1;
		v_4007A = x_E012;
		v_4007B = x_E010;
		v_4007C = vb_adc_raw;
	}
	FLT_REPORT(FLT_148, c_6DD46, b_FDC4_4)
	if (b_FD08_9) {
		fmon_fault_type = 8;
		v_40079 = mon_l2_rpm_cmp;
		v_4007A = v_406AD;
		v_4007B = v_40013;
		v_4007C = v_4007D;
	}
	FLT_REPORT(FLT_149, c_6DD5C, b_FDC4_5)
	if (b_FD08_5) {
		fmon_fault_type = 8;
		v_40079 = mon_l2_rpm_cmp;
		v_4007A = (i_FDD4 >> 6) & 6;
		v_4007B = v_4007D;
		v_4007C = ecu_sys_state;
	}
	FLT_REPORT(FLT_150, c_6DD72, b_FDC4_6)

	if (b_FD0C_3 ^ !b_FDFE_6)
		COPY_CHECK_FAIL();
	if (b_FD0A_12 ^ !b_FDFE_7)
		COPY_CHECK_FAIL();
	if (b_FD0A_13 ^ !b_FDFE_1)
		COPY_CHECK_FAIL();
	if (flag_igk_on) {
		b_FD0C_3 = 1;
		b_FDFE_6 = 0;
		if (!b_FD0C_3)
			COPY_CHECK_FAIL();
	} else {
		CHK(b_FD0C_3, b_FDFE_6)
	}
	if (!b_FD0C_3 || b_FD08_2 || b_FD14_15 || b_FD16_0
	    || ((b_FD14_8 || flt_vanos_in_stage || flt_vanos_ex_stage || b_FDBA_0 || b_FD0C_9) && v_40009 == 0)
	    || (b_FD0C_9 && ((x_E536 & 0x03FF) > c_712D6 || (x_E534 & 0x03FF) < c_712D8))) {
		b_FD0A_12 = 1;
		b_FDFE_7 = 0;
		if (!b_FD0A_12)
			COPY_CHECK_FAIL();
	} else {
		CHK(b_FD0A_12, b_FDFE_7)
	}
	if (b_FD0C_3 && !b_FD0C_9 && !flt_vanos_any && !b_FDBE_15 && !b_FD16_5) {
		b_FD0A_13 = 1;
		b_FDFE_1 = 0;
		if (!b_FD0A_13)
			COPY_CHECK_FAIL();
	} else {
		CHK(b_FD0A_13, b_FDFE_1)
	}
	if (b_FD0C_2 ^ !b_FDFE_8)
		COPY_CHECK_FAIL();
	CHK(b_FD0C_2, b_FDFE_8)
	if (b_FD0A_14 ^ !b_FDFE_2)
		COPY_CHECK_FAIL();
	if (b_FD0A_15 ^ !b_FDFE_3)
		COPY_CHECK_FAIL();
	if (b_FD0C_0 ^ !b_FDFE_4)
		COPY_CHECK_FAIL();
	if ((uint8)~v_4007E != v_4007D)
		COPY_CHECK_FAIL();
	if (b_FDD6_1 || (b_FDD6_5 ^ b_FD1A_13) || flt_brake_sw_plaus) {
		b_FD0A_14 = 1;
		b_FDFE_2 = 0;
		if (!b_FD0A_14)
			COPY_CHECK_FAIL();
	} else {
		CHK(b_FD0A_14, b_FDFE_2)
	}
	CHK(b_FD0A_15, b_FDFE_3)
	CHK(b_FD0C_0, b_FDFE_4)
	v = mul_hi_shr7_u8(v_40009, c_712F7);
	v_4007D = v;
	v_4007E = ~v;
	if (v != v_4007D)
		COPY_CHECK_FAIL();
	if (b_FD0C_1 ^ !b_FDFE_5)
		COPY_CHECK_FAIL();
	CHK(b_FD0C_1, b_FDFE_5)
#if SW_VERSION == 430037   /* fcut_req_misfire_cat, fcut_req_mon_l2_b: 430069 only; 430037 keeps this inhibit in fcut_req_mon_l2_a */
	if (b_FD08_3)
		fcut_req_mon_l2_a = 0x3F;
	else
		fcut_req_mon_l2_a = 0;
	cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
	if (b_FD08_3)
		fcut_req_mon_l2_b = 0x3F;
	else
		fcut_req_mon_l2_b = 0;
	cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
}
