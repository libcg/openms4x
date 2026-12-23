/* tq_limit_init_step (037 f37_10210): torque / load intervention limits and factors (inferred from its data flow). */
#include "ms43.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
extern bit b_FD08_12, b_FD08_13, b_FD08_14, b_FD0A_0, b_FD0A_1, b_FD0A_2, b_FD0A_3, b_FD0A_4, b_FD0A_5, b_FD0A_6, b_FD16_4, b_FD16_9, b_FD1E_11, b_FD1E_12, b_FD1E_13, b_FD1E_14, b_FD20_10, b_FD20_6, b_FD20_9, b_FD2E_1, b_FD7E_13, b_FDBC_1;

extern uint8 v_40020, v_40021, v_40022, v_40025, v_4007F;
extern uint8 v_40118, v_40119, v_4011A, v_4011B, v_401AC, v_401C1;
extern sint8 v_s8_4020B;
extern uint8 v_4042E, v_40433;
#if SW_VERSION != 430037   /* fcut_req_misfire_cat, fcut_req_mon_l2_b: 430069 only */
extern uint8 fcut_req_misfire_cat, fcut_req_mon_l2_b;
#endif
extern uint8 vb_404E0, vb_404E2, vb_404E4;
extern uint16 v_404D6, v_404D8, v_404DA, v_404DC, v_404DE, v_404E0, v_404E2, v_404E4;
extern uint8 v_404D7, v_404D9, v_404DB, v_404E1, v_404E3, v_404E5;
extern uint16 v_406A4, v_406A6, v_406A8, v_40FFA;
extern uint8 v_40FF1;
extern uint8 i_FB5A, i_FB5D, i_FB5E;
extern uint16 x_E02A, x_E02C, x_E02E, x_E030, x_E032, x_E034, x_E036, x_E038, x_E03A, x_E03C, x_E03E;
extern uint16 x_E040, x_E042, x_E048, x_E04A, x_E04C, x_E04E, x_E050, x_E052, x_E054, x_E056, x_E058;
extern uint16 x_E05A, x_E05C, x_E05E, x_E060, x_E062, x_E064, x_E068, x_E06A, x_E06C, x_E076, x_E07A, x_E07C;
extern uint16 x_E0BC, x_E0BE, x_E0C0, x_E0E4, x_E15E, x_E2F6, x_E32C, x_E336;
extern uint8 x_E33B;
extern const uint16 c_709B4, c_709B6, c_709BC, c_709AC, c_709AE, c_70726, c_706A4, c_708BE, c_709B0;
extern const uint8 c_70B2A, c_70CBF, c_70E06, c_70D0A, c_70D0B;
extern const uint16 c_700FE;

extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern uint16 slew_u16(uint16 a, uint16 b, uint16 c);
extern uint16 tab_dmap_bw_u16(uint16 t, uint8 x, uint16 y);
extern uint8 tab_dmap_bw_u8(uint16 t, uint8 x, uint16 y);
extern uint16 tab_curve_near_u16(uint16 t, uint8 x);
extern uint8 tab_dcurve_b_u8(uint16 t, uint8 x);
extern uint8 tab_dcurve_w_u8_idx(uint16 t, uint16 x);
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern void tab_axis_y_u16(uint32 p, uint16 v);
extern uint8 tab_map_u8(uint32 p);
extern uint16 tab_map_u16(uint32 p);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr10_sat(uint16 a, uint16 b);
extern uint8 lerp_u8_q5(uint16 a, uint16 b, sint16 f);
extern void f_5844A(void);

#define T_4122 VSEL(0x4122, 0x410A)
#define T_412E VSEL(0x412E, 0x4116)
#define T_401E VSEL(0x401E, 0x4006)
#define T_4032 VSEL(0x4032, 0x401A)
#define T_403E VSEL(0x403E, 0x4026)
#define T_4052 VSEL(0x4052, 0x403A)
#define T_4066 VSEL(0x4066, 0x404E)
#define T_4136 VSEL(0x4136, 0x4122)
#define T_4076 VSEL(0x4076, 0x405E)
#define T_406E VSEL(0x406E, 0x4056)
#define T_413E VSEL(0x413E, 0x412A)
#define T_407E VSEL(0x407E, 0x4066)
#define T_4086 VSEL(0x4086, 0x406E)
#define T_408E VSEL(0x408E, 0x4076)
#define T_4146 VSEL(0x4146, 0x4132)
#define T_4096 VSEL(0x4096, 0x407E)
#define T_414E VSEL(0x414E, 0x4086)
#define T_409E VSEL(0x409E, 0x408A)
#define T_40AA VSEL(0x40AA, 0x4092)
#define T_402A VSEL(0x402A, 0x4012)

/* 430037 counterparts whose 069 names map elsewhere in link/v37-addrs.json (c_709B0 -> 708E9) */
#if SW_VERSION == 430037
extern const uint16 c37_708F0;
#define c_709B0 c37_708F0
#endif

/* Torque-limit startup/main calculation entry point (0x10000). */
void tq_limit_init_step(void) /* 430069: 0x10000 */
{
#pragma c166cc callstkeep
#pragma c166cc bcmpiram
    uint16 w9, w8;
    uint8 hi;

    if (b_FD1E_14 || flt_can_rx_slot3 || flt_tps_plaus) b_FD0A_0 = 1; else b_FD0A_0 = 0;
#if SW_VERSION != 430037
    if (b_FDC4_14 || b_FDBC_1 || flt_tps_plaus) b_FD0A_4 = 1; else b_FD0A_4 = 0;
#endif

    if (!cfg_can_asc_present || b_FD0A_0) {
        v_404D6 = add_u16_sat(v_404D6, c_709BC);
        v_40119 = add_u8_sat(v_40119, v_404D7);
        v_4011A = add_u8_sat(v_4011A, v_404D7);
        v_404D7 = 0;
        if (v_40119 >= 0xFF && v_4011A >= 0xFF) b_FD1E_11 = 0;
    }
    if (!cfg_can_asc_present || b_FD0A_0 || b_FD0A_5) {
        v_404D8 = add_u16_sat(v_404D8, c_709BC);
        v_4011B = sub_u8_sat(v_4011B, v_404D9);
        v_404D9 = 0;
        if (!(v_4011B > 0)) b_FD1E_12 = 0;
    }
    if (!b_FD1E_11 && !b_FD1E_12) b_FD1E_13 = 1;
    if (b_FDBA_12 || !cfg_trans_auto || b_FD1E_1) {
        v_404DA = add_u16_sat(v_404DA, c_709BC);
        v_40117 = add_u8_sat(v_40117, v_404DB);
        v_404DB = 0;
    }

#if SW_VERSION != 430037
    if (!cfg_trans_smg || b_FD0A_4 || b_FD0A_6) {
        hi = (uint8)((w9 = div_frac_u16_sat(x_E032, c_709B0)) >> 8);
        if (w9 > v_404E0) w8 = c_709B6; else w8 = c_709B4;
        v_404E0 = slew_u16(w9, v_404E0, w8);
        if (b_FD20_9) {
            if (hi == v_404E1) {
                b_FD20_9 = 0;
                i_FB5A = hi;
            } else {
                i_FB5A = v_404E1;
            }
        } else {
            i_FB5A = hi;
        }
        if (w9 > v_404E2) w8 = c_709B6; else w8 = c_709B4;
        v_404E2 = slew_u16(w9, v_404E2, w8);
        if (b_FD20_10) {
            if (hi == v_404E3) {
                b_FD20_10 = 0;
                i_FB5D = hi;
            } else {
                i_FB5D = v_404E3;
            }
        } else {
            i_FB5D = hi;
        }
        if (!b_FD20_10 && !b_FD20_9) b_FD20_6 = 0;
    } else {
        if (x_E1BA == 0) {
            if (i_FB5A > v_404E3) w8 = c_709B6; else w8 = c_709B4;
            v_404E4 = slew_u16((uint16)i_FB5A << 8, v_404E4, w8);
            if (b_FD20_11) {
                if (v_404E5 == i_FB5A) {
                    b_FD20_11 = 0;
                    i_FB5D = i_FB5A;
                } else {
                    i_FB5D = v_404E5;
                }
            } else {
                i_FB5D = i_FB5A;
            }
        } else {
            b_FD20_11 = 1;
            v_404E5 = i_FB5D;
            vb_404E4 = 0;
        }
        b_FD20_9 = 1;
        b_FD20_10 = 1;
        v_404E1 = i_FB5A;
        vb_404E0 = 0;
        v_404E3 = i_FB5D;
        vb_404E2 = 0;
    }

#endif

    x_E06A = tab_dmap_bb_u16(T_4122, v_4007F, v_40FF1);
    if (x_E06A > c_709B0) x_E06A = c_709B0;
    x_E068 = mul_u16_shr13_sat(x_E06A, x_E05A);
    if (x_E068 > c_709B0) x_E068 = c_709B0;
    tab_axis_x_u16(VSEL(0x001D0FDE, 0x001D0EE8), x_E0E4);
    tab_axis_y_u16(VSEL(0x001D1000, 0x001D0F0A), x_E32C);
    v_40022 = tab_map_u8(VSEL(0x001D30A5, 0x001D30A8));
    if (b_FD38_15) {
        v_40025 = lerp_u8_q5(tab_map_u8(VSEL(0x001D2FE5, 0x001D2FE8)), v_40022, v_s8_4020B);
    } else {
        v_40025 = tab_map_u8(VSEL(0x001D2FE5, 0x001D2FE8));
    }
    x_E02A = tab_curve_near_u16(T_402A, sub_u8_sat(v_40025, v_401C1));

    for (w9 = 0, w8 = 0; w9 < 6; w9++) {
        if ((cyl_fuel_cut_mask & (1u << w9) & 0x3F) != 0) w8++;
    }
    v_404DC = 0xFFFF - div_frac_u16_sat(w8, 6);
    v_404DE = 0xFFFF - div_frac_u16_sat(v_4046A, 13);

    if (!opst_puc) {
        x_E032 = mul_u16_shr13_sat(x_E06A, x_E05C);
        if (x_E032 > c_709B0) x_E032 = c_709B0;
    } else {
        x_E032 = 0;
    }
    x_E060 = mulfrac_u16(c_709B0, (uint16)v_40117 << 8);
    x_E02E = div_frac_u16_sat(x_E060, x_E068);
    w9 = mulfrac_u16(c_709B0, (uint16)v_40119 << 8);
    if (w9 > x_E032) x_E05E = x_E032; else x_E05E = w9;
    w9 = div_u32_u16_sat((uint32)w9 << 13, x_E05C);
    if (w9 > x_E06A) x_E034 = x_E06A; else x_E034 = w9;
    x_E04C = mulfrac_u16(c_709B0, (uint16)v_4011A << 8);
    if (x_E032 < x_E04C) x_E04C = x_E032;
    if (x_E04C < x_E05E) x_E04C = x_E05E;
    if (b_FD1E_13 || !cfg_can_asc_present) {
        x_E036 = c_709B0;
    } else {
        x_E036 = div_u32_u16_sat((uint32)x_E04C << 13, x_E05C);
        if (x_E036 > c_709B0) x_E036 = c_709B0;
    }
    if (b_FD1E_12 && !flt_can_rx_slot3) {
        x_E05E = x_E032;
        x_E036 = c_709B0;
    }
    if (tq_limit_mode == 1) {
        x_E030 = div_frac_u16_sat(x_E05E, x_E04C);
#if SW_VERSION != 430037
    } else if (tq_limit_mode == 5) {
        x_E030 = div_frac_u16_sat(x_E0BA, x_E0BC);
#endif
    } else {
        x_E030 = 0xFFFF;
    }
    x_E062 = mulfrac_u16(c_709B0, (uint16)v_4011B << 8);
    if ((uint16)(c_709AE + x_E040) < x_E062) x_E062 = c_709AE + x_E040;
    x_E064 = div_u32_u16_sat((uint32)x_E062 << 13, x_E05C);
    if (x_E064 > c_709B0) x_E064 = c_709B0;
#if SW_VERSION != 430037
    x_E0BA = mulfrac_u16(c_709B0, (uint16)i_FB5A << 8);
    x_E0BC = mulfrac_u16(c_709B0, (uint16)i_FB5D << 8) > x_E0BA ? mulfrac_u16(c_709B0, (uint16)i_FB5D << 8) : x_E0BA;
    x_E0BE = div_u32_u16_sat((uint32)x_E0BA << 13, x_E05C) < c_709B0 ? div_u32_u16_sat((uint32)x_E0BA << 13, x_E05C) : c_709B0;
    x_E0C0 = div_u32_u16_sat((uint32)x_E0BC << 13, x_E05C) < c_709B0 ? div_u32_u16_sat((uint32)x_E0BC << 13, x_E05C) : c_709B0;

#endif

    if (c_70B2A != 0 && !cfg_trans_auto) {
        x_E048 = c_709AC + x_E040;
        if (x_E048 > 0x03FF) x_E048 = 0x03FF;
        x_E04A = div_u32_u16_sat((uint32)x_E048 << 13, x_E05C);
        if (x_E04A > 0x03FF) x_E04A = 0x03FF;
    } else {
        x_E048 = 0;
        x_E04A = 0;
    }

    hi = tq_limit_mode;
    w9 = w8 = x_E06A;
    tq_limit_mode = 0;
    if (b_FD1E_11 && opst_part_load && w8 > x_E034) {
        w9 = x_E036;
        w8 = x_E034;
        tq_limit_mode = 1;
    }
    if (c_70B2A != 0 && !cfg_trans_auto && v_401AC == 1 && w8 > x_E04A) {
        w9 = w8 = x_E04A;
        tq_limit_mode = 4;
    }
    if (b_FD1E_12 && w8 < x_E064) {
        w9 = w8 = x_E064;
        tq_limit_mode = 2;
    }
    if (flag_igk_on && !opst_stop && !opst_start && !b_FD16_4 && b_FD08_14 && (w8 >= x_E042 || (opst_puc && tq_limit_mode == 0))) {
#if SW_VERSION == 430037
        w9 = x_E042;
#else
        w9 = w8 = x_E042;
#endif
        tq_limit_mode = 3;
        b_FD0A_2 = 1;
    } else {
        b_FD0A_2 = 0;
    }
#if SW_VERSION != 430037
    if (b_FD20_6 && !b_FD20_1 && i_FB58 != 0) {
        if (i_FB58 == 2 || tq_limit_mode == 0 ||
            (((tq_limit_mode == 1 || tq_limit_mode == 4 || tq_limit_mode == 3) && w8 > x_E0BE) ||
             (tq_limit_mode == 2 && w8 < x_E0BE))) {
            w9 = x_E0C0;
            tq_limit_mode = 5;
        }
    }
#endif

    v_40FFA = tab_dmap_bw_u16(T_401E, v_4007F, w9);
    if (tq_limit_mode == 0) {
        if (hi == 1) b_FD0A_3 = 1;
    } else {
        b_FD0A_3 = 0;
    }

    w8 = muldiv_u16_sat(v_406AA, tab_curve_near_u16(T_403E, div_frac_u8_sat(sub_u16_sat((uint16)tab_dmap_bw_u8(T_4032, v_4007F, v_406A6) + x_E2F6, 0x0100), x_E2F6)), x_E0E4);
    if (!flt_tps_ch1_latch || !flt_tps_ch2_latch) {
        tab_axis_x_u8(VSEL(0x001D0632, 0x001D05C8), v_4007F);
        tab_axis_y_u16(VSEL(0x001D1204, 0x001D10CC), x_E15E);
        w9 = tab_map_u16(VSEL(0x001E2AEE, 0x001E2774));
    } else {
        w9 = (uint16)tab_dcurve_b_u8(T_4052, v_4007F) << 8;
        tab_axis_x_u8(VSEL(0x001D0632, 0x001D05C8), v_4007F);
    }
    if (!flag_igk_on || opst_stop || opst_start) {
        x_E336 = 0;
    } else {
        x_E336 = add_u16_sat(w9, w8);
    }
    tab_axis_y_u8(VSEL(0x001D0AD7, 0x001D0A04), (mul_u16_shr13_sat(x_E336, x_E05A) >> 8));
    x_E06C = tab_map_u16(VSEL(0x001F2844, 0x001F1AF8));

    if (b_FD16_9) {
        if (tq_limit_mode == 3) w9 = tab_dcurve_w_u8(T_4066, x_E15E);
#if SW_VERSION != 430037
        else if (tq_limit_mode == 5) w9 = tab_dcurve_w_u8(T_4136, x_E15E);
#endif
        else w9 = tab_dcurve_w_u8(T_4076, x_E15E);
        x_E07C = lerp_u16(x_E07C, x_E06C << 6, w9 << 8);
    } else {
        if (tq_limit_mode == 3) w9 = tab_dcurve_w_u8(T_406E, x_E15E);
#if SW_VERSION != 430037
        else if (tq_limit_mode == 5) w9 = tab_dcurve_w_u8(T_413E, x_E15E);
#endif
        else w9 = tab_dcurve_w_u8(T_407E, x_E15E);
        x_E07C = lerp_u16(x_E07C, x_E06C << 6, w9 << 8);
    }
    x_E03A = x_E07C >> 6;

    w8 = muldiv_u16_sat(v_406AA, tab_curve_near_u16(T_403E, div_frac_u8_sat(sub_u16_sat((uint16)tab_dmap_bw_u8(T_4032, v_4007F, v_406A8) + x_E2F6, 0x0100), x_E2F6)), x_E0E4);
    if (!flt_tps_ch1_latch || !flt_tps_ch2_latch) {
        tab_axis_x_u8(VSEL(0x001D0632, 0x001D05C8), v_4007F);
        tab_axis_y_u16(VSEL(0x001D1204, 0x001D10CC), v_406A4);
        w9 = tab_map_u16(VSEL(0x001E2AEE, 0x001E2774));
    } else {
        w9 = (uint16)tab_dcurve_b_u8(T_4052, v_4007F) << 8;
        tab_axis_x_u8(VSEL(0x001D0632, 0x001D05C8), v_4007F);
    }
    tab_axis_y_u8(VSEL(0x001D0AD7, 0x001D0A04), (mul_u16_shr13_sat(add_u16_sat(w9, w8), x_E05A) >> 8));
    x_E03E = tab_map_u16(VSEL(0x001F2844, 0x001F1AF8));
    tab_axis_y_u8(VSEL(0x001D0AD7, 0x001D0A04), x_E33B);
    x_E03C = tab_map_u16(VSEL(0x001F2844, 0x001F1AF8));
    x_E076 = div_u32_u16_sat((uint32)x_E03C << 6, mulfrac_u16(amb_press_norm, v_4042E));

    x_E050 = div_frac_u16_sat(x_E03E, x_E03A << 6);
    if (x_E050 > 0x03FF && (tq_limit_mode == 1 || tq_limit_mode == 4 || tq_limit_mode == 3)) x_E050 = 0x03FF;
    else if (x_E050 > 0xFFC0) x_E050 = 0xFFC0;
    x_E054 = div_frac_u16_sat(x_E03E, x_E076 << 6);
    if (x_E054 > 0xFFC0) x_E054 = 0xFFC0;

    if (flt_tps_plaus) {
        if (x_E050 < x_E054) x_E056 = x_E050; else x_E056 = x_E054;
        w9 = tab_curve_near_u16(T_4086, x_E0FF);
        if (b_FD08_12) {
            x_E02C = w9;
        } else {
            x_E02C = sub_u16_sat(x_E02C, c_70726);
            if (w9 > x_E02C) {
                x_E02C = w9;
                b_FD08_12 = 1;
            }
        }
        x_E052 = 0x03FF - mulfrac_u16(sub_u16_sat(0x03FF, x_E056), x_E02C);
    } else {
        x_E056 = x_E050;
        if (x_E056 < 0x03FF) {
            if (tq_limit_mode == 3) w9 = tab_dcurve_w_u16(T_408E, x_E042);
#if SW_VERSION != 430037
            else if (tq_limit_mode == 5) w9 = tab_curve_near_u16(T_4146, i_FB5A);
#endif
            else w9 = tab_curve_near_u16(T_4096, v_40119);
            x_E052 = 0x03FF - mulfrac_u16(0x03FF - x_E056, w9);
        } else {
            x_E052 = x_E056;
        }
        x_E02C = 0xFFFF;
        b_FD08_12 = 0;
    }
    x_E058 = mulfrac_u16(x_E052, mulfrac_u16(x_E02A, x_E030));
    if (opst_part_load && x_E02E < 0xFFFF && (x_E02E >> 6) < x_E058 && tq_limit_mode != 2) {
        x_E07A = x_E02E >> 6;
        b_FD08_13 = 1;
    } else {
        x_E07A = x_E058;
        b_FD08_13 = 0;
    }
    b_FD0A_1 = 0;
    v_40118 = 0;
    if (b_FD08_13 || tq_limit_mode == 1 || tq_limit_mode == 3 ||
#if SW_VERSION != 430037
        tq_limit_mode == 5 ||
#endif
        flt_tps_plaus) {
        if ((x_E02A >> 6) > x_E07A) b_FD0A_1 = 1;
#if SW_VERSION == 430037
        w8 = tab_dmap_bb_u8(T_414E, v_4007F, x_E33B);
#else
        if (tq_limit_mode == 5) w8 = tab_dmap_bb_u8(T_414E, v_4007F, x_E33B);
        else w8 = tab_dmap_bb_u8(T_409E, v_4007F, x_E33B);
#endif
        if (b_FD08_13) {
            v_40020 = sub_u8_sat(v_40025, tab_dcurve_w_u8(T_40AA, x_E02E));
            if ((uint8)w8 >= v_40020) {
                v_40020 = w8;
                v_40118 = 1;
            }
            if (tq_limit_mode == 1 || tq_limit_mode == 3 || flt_tps_plaus) {
                v_40021 = sub_u8_sat(v_40025, tab_dcurve_w_u8(T_40AA, mul_u16_shr10_sat(x_E052, mulfrac_u16(x_E02A, x_E030))));
                if ((uint8)w8 >= v_40021) v_40021 = w8;
            } else {
                v_40021 = v_401C1;
            }
        } else {
            v_40020 = sub_u8_sat(v_40025, tab_dcurve_w_u8(T_40AA, mul_u16_shr10_sat(x_E052, mulfrac_u16(x_E02A, x_E030))));
            if ((uint8)w8 >= v_40020) {
                v_40020 = w8;
                v_40118 = 1;
            }
            v_40021 = v_40020;
        }
    } else {
#if SW_VERSION != 430037
        if (tq_limit_mode == 5 || !b_FD2E_1) v_40020 = v_401C1;
#else
        v_40020 = v_401C1;
#endif
        v_40021 = v_40020;
    }
    if (v_40020 < v_401C1)
        x_E04E = tab_curve_near_u16(T_402A, sub_u8_sat(v_40025, v_40020));
    else
        x_E04E = tab_curve_near_u16(T_402A, sub_u8_sat(v_40025, v_401C1));

#if SW_VERSION != 430037
    if (i_FB5B < i_FB5E) {
        if (x_E1BA != 0) x_E1BA = x_E1BA - 1;
    } else {
        x_E1BA = c_708BE;
    }
#endif
#if SW_VERSION == 430037
    if (flt_tps_plaus) {
        w9 = x_E03C;
        w8 = 0x03FF;
    } else if (tq_limit_mode == 3) {
        w9 = x_E042;
        w8 = mulfrac_u16(x_E056, mulfrac_u16(x_E02A, x_E030));
    } else if (b_FD08_13) {
        w9 = x_E060;
        w8 = x_E07A;
    } else {
        if (tq_limit_mode == 2) w9 = x_E062;
        else if (tq_limit_mode == 4) w9 = x_E048;
        else w9 = x_E05E;
        w8 = mulfrac_u16(x_E056, mulfrac_u16(x_E02A, x_E030));
    }
    x_E038 = muldiv_u16_sat(w9, x_E04E >> 6, w8);
    if ((v_404DC & v_404DE) < 0xFFFF) {
        x_E038 = mulfrac_u16(mulfrac_u16(x_E038, v_404DC), v_404DE);
    }
#endif
    hi = v_40118;
    x_E0B4 = div_frac_u16_sat(x_E058, mulfrac_u16(mulfrac_u16(x_E04E >> 6, v_404DC), v_404DE));
    if (x_E0B4 < 0xFFFF) {
        if (v_40029 >= 1) v_40029 = v_40029 - 1;
        else v_40029 = 0;
    } else {
        v_40029 = c_70CBF;
    }
    x_E0B6 = lerp_u16(x_E0B6, x_E0B4, c_700FE);
    if (v_40024 != 0 && x_E0B6 >= 0xFFFF) v_40118 = 0;
    if (absdiff_u16(x_E0B6, x_E0B8) >= c_706A4) x_E0B8 = x_E0B6;
    if (c_70E06 != 0 && tq_limit_mode == 1 && !b_FD08_13 && hi == 1 && x_E0B4 < 0xFFFF && v_40433 >= c_70D0B && v_40029 == 0) {
        v_40024 = tab_dcurve_w_u8_idx(T_412E, x_E0B8);
    } else {
        v_40024 = 0;
    }
    f_5844A();
#if SW_VERSION == 430037
    if (b_FD1E_11 && v_40119 == 0 && v_40433 >= c_70D0B) {
#else
    if ((b_FD1E_11 && v_40119 == 0 && v_40433 >= c_70D0B) ||
        (b_FD20_6 && i_FB5A == 0 && v_40433 > c_70D0A && i_FB58 != 0) ||
        b_FD20_1) {
#endif
        fcut_req_tq_limit = 0x3F;
        v_40118 = 0;
    } else {
        fcut_req_tq_limit = 0;
    }
#if SW_VERSION == 430037   /* fcut_req_misfire_cat, fcut_req_mon_l2_b: 430069 only */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
#if SW_VERSION != 430037
    if ((uint16)fcut_req_tq_limit == 0x3F) {
        x_E038 = 0;
    } else {
        if (flt_tps_plaus) {
            w9 = x_E03C;
            w8 = 0x03FF;
        } else if (tq_limit_mode == 3) {
            w9 = x_E042;
            w8 = mulfrac_u16(x_E056, mulfrac_u16(x_E02A, x_E030));
        } else if (b_FD08_13) {
            w9 = x_E060;
            w8 = x_E07A;
        } else {
            if (tq_limit_mode == 5) w9 = x_E0BA;
            else if (tq_limit_mode == 2) w9 = x_E062;
            else if (tq_limit_mode == 4) w9 = x_E048;
            else w9 = x_E05E;
            w8 = mulfrac_u16(x_E056, mulfrac_u16(x_E02A, x_E030));
        }
        x_E038 = muldiv_u16_sat(w9, x_E04E >> 6, w8);
        if ((v_404DC & v_404DE) < 0xFFFF) {
            x_E038 = mulfrac_u16(mulfrac_u16(x_E038, v_404DC), v_404DE);
        }
    }
#endif
    if (flt_tps_plaus || flt_vanos_any || b_FD7E_13 || b_FD08_1 || b_FD0A_5) {
        v_40118 = 3;
#if SW_VERSION == 430037
    } else if (tq_limit_mode == 3) {
#else
    } else if (tq_limit_mode == 3 || tq_limit_mode == 5) {
#endif
        v_40118 = 1;
    }
}
