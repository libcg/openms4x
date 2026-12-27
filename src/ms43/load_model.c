/* Intake manifold pressure / air-mass load model and cam-phase map interpolation (load_model_airmass_calc; 037 f37_3D7EC). */
#include "ms43.h"
#include "globals.h"

#include "protos.h"

extern uint8 maf_sub_ivvt; /* 430069: 0x40406 */
extern uint8 v_40403;
extern sint16 map_grd; /* 430069: 0x40FD8 */
extern sint16 map_delta; /* 430069: 0x40FDA */
extern sint16 map_grd_prev; /* 430069: 0x40FE4 */
extern volatile uint16 maf_mes; /* 430069: 0xE31E */
extern volatile uint16 x_E330;
extern uint16 maf_mmv_dif; /* 430069: 0xE322 */
extern uint16 x_E31A, x_E32E;
extern uint16 maf_add_isa_sub_diag; /* 430069: 0xE332 */
extern uint16 maf_sub_diag_ivvt; /* 430069: 0xE338 */
extern uint16 x_E33E, x_E340, x_E342, x_E344, x_E346;
extern sint16 maf_kgh_delta; /* 430069: 0xE33C */
extern uint8 x_u8_E31C, x_E31D, x_E31F, x_E33B;

extern const uint16 c_maf_dif_dly_er; /* 430069: 0x7072C */
extern const uint16 c_maf_iga_hys; /* 430069: 0x70734 */
extern const uint16 c_maf_iga_pas; /* 430069: 0x70736 */
extern const uint16 c_maf_inc_hys; /* 430069: 0x70738 */
extern const uint16 c_map_grd_dly_er; /* 430069: 0x70782 */
extern const uint8 c_crlc_maf_ivvt; /* 430069: 0x70B33 */
extern const uint8 c_maf_mmv_dif_crlc; /* 430069: 0x70BD5 */
extern const uint8 c_maf_mmv_hys; /* 430069: 0x70BD6 */

extern uint16 tab_map_u16(uint32 tab);
#if SW_GEN >= 430055
#define CURVE_IDX f_50454
#else
extern sint16 f37_504D6(uint32 tab);
#define CURVE_IDX f37_504D6
#endif
extern uint8 tab_dmap_bb_u8(uint16 tab, uint16 x, uint16 y);
extern uint8 tab_dcurve_b_u8(uint16 tab, uint16 x);
extern uint16 tab_dmap_bw_u16(uint16 tab, uint16 x, uint16 y);
extern sint16 f_50AC8(uint16 tab, uint16 x);
extern uint16 tab_dmap_bb_u16(uint16 tab, uint16 x, uint16 y);
extern uint16 tab_curve_near_u16(uint16 tab, uint16 x);
extern uint16 f_5114A(uint16 a, sint16 b);
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern uint16 f_516E8(sint16 a, uint16 b);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);




#define INTERP_MAP(m_lo, m_hi) \
    (maf = add_u16_sat( \
        mul_u16_q15_sat(tab_map_u16(m_hi), nr_ip_maf_fraction * v_40403), \
        mul_u16_q15_sat(tab_map_u16(m_lo), (0xFF - nr_ip_maf_fraction) * v_40403)))

/* Main engine load and cylinder air-mass model calculation. */
void load_model_airmass_calc(void) /* 430069: 0x3B5DA */
{
    uint16 t, prev_load;

    prev_load = maf;
    if (b_FD42_6) {
        maf_mes = maf_sub_diag;
        maf_kgh = muldiv_u16_sat(maf_mes, n_engine, 0x8000) >> 1;
    } else {
        maf_mes = x_E330;
        maf_kgh = x_E32E;
    }
    maf_kgh_delta = sub_u16_s16_sat(maf_kgh, muldiv_u16_sat(maf, n_engine, 0x8000) >> 1);

    if (b_FD2C_9 || b_FD2C_11) {
        if (map_grd >= 0)
            t = tab_dmap_bb_u16(desc_ip_vol_im_is__n__maf_mes, n_32, maf_mes_hi);
        else
            t = tab_dmap_bb_u16(desc_ip_vol_im_neg_is__n__maf_mes, n_32, maf_mes_hi);
    } else {
        if (map_grd >= 0)
            t = tab_dmap_bb_u16(desc_ip_vol_im__n__maf_mes, n_32, maf_mes_hi);
        else
            t = tab_dmap_bb_u16(desc_ip_vol_im_neg__n__maf_mes, n_32, maf_mes_hi);
    }

    map_delta = f_516E8(f_51516(((uint16)tia + 0x012C) << 6, maf_kgh_delta, t),
                      cyl_period_ticks[cyl_idx_cur] << v_40425);
    map_prev_4 = map_prev_3;
    map_prev_3 = map_prev_2;
    map_prev_2 = map_prev_1;
    map_prev_1 = map_;
    map_ = f_5114A(map_, map_delta);
    map_grd_prev = map_grd;
    if (!b_FD48_0)
        map_grd = sub_u16_s16_sat(map_ >> 1, map_prev_4 >> 1);
    else
        map_grd = sub_u16_s16_sat(map_ >> 1, map_prev_2 >> 1);
    if (map_grd < map_grd_prev)
        map_grd_decreasing = 1;
    else
        map_grd_decreasing = 0;

    tab_axis_x_u8_idx(ldpm_n_32_16, n_32);
    if (CURVE_IDX(id_map_grd_iga_tra__n) < map_grd)
        map_grd_above_iga_tra = 1;
    else
        map_grd_above_iga_tra = 0;
    if (CURVE_IDX(id_map_grd_tra_knk__n) < map_grd)
        map_grd_above_tra_knk = 1;
    else
        map_grd_above_tra_knk = 0;

#if SW_GEN >= 430055
    if (v_40189 == 0)
#endif
    {
        if (map_grd < 0) {
            if (f_50AC8(T_4CD4, map_) > map_grd && ac_load_delay_tmr < c_map_grd_dly_er) {
                ac_load_delay_tmr = c_map_grd_dly_er;
                b_FD2A_12 = 1;
            }
        } else if (map_grd > 0) {
            if (f_50AC8(T_4CDC, map_) < map_grd && ac_load_delay_tmr < c_map_grd_dly_er) {
                ac_load_delay_tmr = c_map_grd_dly_er;
                b_FD2A_12 = 1;
            }
        }
    }

    tab_axis_x_u16(ldpm_map_1, map_);
    tab_axis_y_u8(ldpm_n_32_10, n_32);
    switch (nr_ip_maf_index) {
    case 1: INTERP_MAP(ip_maf_vo_1__map__n, ip_maf_vo_2__map__n); break;
    case 2: INTERP_MAP(ip_maf_vo_2__map__n, ip_maf_vo_3__map__n); break;
    case 3: INTERP_MAP(ip_maf_vo_3__map__n, ip_maf_vo_4__map__n); break;
    case 4: INTERP_MAP(ip_maf_vo_4__map__n, ip_maf_vo_5__map__n); break;
    case 5: INTERP_MAP(ip_maf_vo_5__map__n, ip_maf_vo_6__map__n); break;
    case 6: INTERP_MAP(ip_maf_vo_6__map__n, ip_maf_vo_7__map__n); break;
    case 7: INTERP_MAP(ip_maf_vo_7__map__n, ip_maf_vo_8__map__n); break;
    case 8: maf = mul_u16_q15_sat(tab_map_u16(ip_maf_vo_8__map__n), (uint16)v_40403 << 8);
    }

    x_E340 = muldiv_u16_sat(maf, n_engine, 0x8000) >> 1;
    pq_main_col = div_frac_u8_sat(map_, amp_mes);
    pq_turb_sys = div_frac_u8_sat(sub_u16_sat((uint16)pq_main_col + fac_pq_isa, 0x0100), fac_pq_isa);
    x_E31A = tab_curve_near_u16(T_4C9C, pq_turb_sys);
    maf_add_isa_sub_diag = muldiv_u16_sat(v_406AA, x_E31A, n_engine);
    if (!b_FD14_9 || !b_FD14_10)
        maf_sub_diag_ivvt = add_u16_sat(tab_dmap_bw_u16(T_4CC8, n_32, tps_av_prj), maf_add_isa_sub_diag);
    else
        maf_sub_diag_ivvt = add_u16_sat((uint16)tab_dcurve_b_u8(T_4CC0, n_32) << 8, maf_add_isa_sub_diag);

    maf_sub_diag = mul_u16_shr13_sat(maf_sub_diag_ivvt, fac_tqi_cor);
    if (b_FD42_6)
        maf_kgh = muldiv_u16_sat(maf_sub_diag, n_engine, 0x8000) >> 1;

    maf_sub_ivvt = (uint8)(f_5114A(maf_sub_diag_ivvt,
        f_516E8(sub_u16_s16_sat(maf_mes, maf_sub_diag_ivvt), (uint16)tab_dcurve_b_u8(T_4CAC, maf_sub_diag >> 8) << 8)) >> 8);
    if (b_FD2C_11)
        t = c_crlc_maf_ivvt;
    else
        t = tab_dmap_bb_u8(T_4CB4, n_32, maf_sub_ivvt);
    maf_ivvt = lerp_u16(maf_ivvt, (uint16)maf_sub_ivvt << 8, t << 8);

    if (!b_FD42_6 && (!b_FD98_2 || !b_FD98_0)) {
        maf_ign = lerp_u16(maf_ign, maf_mes, (uint16)tab_dmap_bb_u8(T_4C60, n_32, maf_mes_hi) << 8);
        if (sub_u16_sat(maf_ign, maf) > c_maf_iga_hys)
            b_FD42_7 = 1;
        else if (sub_u16_sat(maf_ign, maf) < c_maf_iga_pas)
            b_FD42_7 = 0;
        if (b_FD42_7)
            ram_maf_iga = maf_ign;
        else
            ram_maf_iga = maf;
    } else {
        maf_ign = maf;
        ram_maf_iga = maf;
        b_FD42_7 = 0;
    }

    x_E33E = absdiff_u16(maf, prev_load);
#if SW_GEN >= 430055
    if (v_40189 == 0)
#endif
    {
        if (tab_curve_near_u16(T_4CA4, maf_high_byte) < x_E33E && ac_load_delay_tmr < c_maf_dif_dly_er) {
            ac_load_delay_tmr = c_maf_dif_dly_er;
            b_FD2A_12 = 1;
        }
    }

    if (add_u16_sat(x_E342, c_maf_inc_hys) < maf || (i_FD98 & 0x2810)) {
        load_airmass_filt = maf;
    } else {
        load_airmass_filt = lerp_u16(load_airmass_filt, maf, (uint16)c_maf_mmv_dif_crlc << 8);
        t = sub_u16_sat(maf, c_maf_mmv_hys);
        if (t > load_airmass_filt)
            load_airmass_filt = t;
    }

    x_E342 = x_E344;
    x_E344 = x_E346;
    x_E346 = maf;
    maf_mmv_dif = sub_u16_sat(load_airmass_filt, maf_mes);
}
