/* tabcalc_load_torque_step (037 f37_168C8): table-driven correction calculations. */
#include "ms43.h"
#include "globals.h"
#include "protos.h"
#include "calapi.h"

extern uint16 muldiv_s16_rnd_sat(uint16 a, uint16 b, uint16 c);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint16 abs_s16(sint16 a);

extern uint8 temp_fac_toil; /* 430069: 0x400A3 */
extern uint8 temp_wall_fac_toil; /* 430069: 0x400A7 */
extern sint8 tam; /* 430069: 0x40101 */
extern uint16 temp_dif_tco; /* 430069: 0x405D0 */
extern uint16 temp_dif_toil; /* 430069: 0x405D2 */
extern uint16 temp_sp_toil_dif; /* 430069: 0x40682 */
extern uint16 crlc_inc_up_1; /* 430069: 0x40618 */
extern uint16 crlc_inc_up_2; /* 430069: 0x4061A */
extern uint16 crlc_wall_inc_up_1; /* 430069: 0x40628 */
extern uint16 crlc_wall_inc_up_2; /* 430069: 0x4062A */
extern uint16 temp_sub_level; /* 430069: 0x40644 */
extern uint16 temp_sub_level_rezi; /* 430069: 0x40646 */
extern uint16 temp_sub_puc_up_1; /* 430069: 0x4064C */
extern uint16 temp_sub_puc_up_2; /* 430069: 0x4064E */
extern uint16 temp_sub_wall_puc_up_1; /* 430069: 0x4066C */
extern uint16 temp_sub_wall_puc_up_2; /* 430069: 0x4066E */
extern const uint8 c_toil_temp_sub_level_min; /* 430069: 0x70D5F */


extern const uint16 c_dew_wall; /* 430069: 0x70128 */
extern const uint8 c_fac_crlc_dec_down_1; /* 430069: 0x70B5A */
extern const uint8 c_fac_crlc_dec_down_2; /* 430069: 0x70B5B */
extern const uint8 c_fac_crlc_dec_puc_down_1; /* 430069: 0x70B5C */
extern const uint8 c_fac_crlc_dec_puc_down_2; /* 430069: 0x70B5D */
extern const uint8 c_fac_crlc_inc_down_1; /* 430069: 0x70B5E */
extern const uint8 c_fac_crlc_inc_down_2; /* 430069: 0x70B5F */
extern const uint8 c_fac_crlc_wall_dec_down_1; /* 430069: 0x70B60 */
extern const uint8 c_fac_crlc_wall_dec_down_2; /* 430069: 0x70B61 */
extern const uint8 c_fac_crlc_wall_dec_puc_down_1; /* 430069: 0x70B62 */
extern const uint8 c_fac_crlc_wall_dec_puc_down_2; /* 430069: 0x70B63 */
extern const uint8 c_fac_crlc_wall_inc_down_1; /* 430069: 0x70B64 */
extern const uint8 c_fac_crlc_wall_inc_down_2; /* 430069: 0x70B65 */
extern const uint8 c_fac_temp_ecf_down_1; /* 430069: 0x70B75 */
extern const uint8 c_fac_temp_ecf_down_2; /* 430069: 0x70B76 */
extern const uint8 c_fac_temp_iga_dif_down; /* 430069: 0x70B77 */
extern const uint8 c_fac_temp_sap_down; /* 430069: 0x70B78 */
extern const uint8 c_fac_temp_sub_down_1; /* 430069: 0x70B79 */
extern const uint8 c_fac_temp_sub_down_2; /* 430069: 0x70B7A */
extern const uint8 c_fac_temp_sub_ivvt_fl_down_1; /* 430069: 0x70B7B */
extern const uint8 c_fac_temp_sub_ivvt_fl_down_2; /* 430069: 0x70B7C */
extern const uint8 c_fac_temp_sub_puc_down; /* 430069: 0x70B7D */
extern const uint8 c_fac_temp_sub_vs_down_1; /* 430069: 0x70B7E */
extern const uint8 c_fac_temp_sub_vs_down_2; /* 430069: 0x70B7F */
extern const uint8 c_fac_temp_sub_wall_down_1; /* 430069: 0x70B80 */
extern const uint8 c_fac_temp_sub_wall_down_2; /* 430069: 0x70B81 */
extern const uint8 c_fac_temp_sub_wall_ivvt_fl_down; /* 430069: 0x70B82 */
extern const uint8 c_fac_temp_sub_wall_ivvt_fl_dow1; /* 430069: 0x70B83 */
extern const uint8 c_fac_temp_sub_wall_puc_down; /* 430069: 0x70B84 */
extern const uint8 c_fac_temp_sub_wall_vs_down_1; /* 430069: 0x70B85 */
extern const uint8 c_fac_temp_sub_wall_vs_down_2; /* 430069: 0x70B86 */
extern const uint8 c_fac_temp_ti_dif_down; /* 430069: 0x70B87 */
extern const uint8 c_fac_temp_wall_ecf_down_1; /* 430069: 0x70B88 */
extern const uint8 c_fac_temp_wall_ecf_down_2; /* 430069: 0x70B89 */
extern const uint8 c_fac_temp_wall_iga_dif_down; /* 430069: 0x70B8A */
extern const uint8 c_fac_temp_wall_sap_down; /* 430069: 0x70B8B */
extern const uint8 c_fac_temp_wall_ti_dif_down; /* 430069: 0x70B8C */
extern const uint8 c_toil_temp_sub_ex_dif_min; /* 430069: 0x70D5E */
extern const sint8 c_ref_tam; /* 430069: 0x70E31 */
extern uint8 v_4009D;
extern uint8 fac_ti_dif_1; /* 430069: 0x4009E */
extern uint8 fac_ti_dif_2; /* 430069: 0x4009F */
extern uint8 temp_fac_maf_fac_ti_dif; /* 430069: 0x400A0 */
extern uint8 temp_fac_maf_iga_dif; /* 430069: 0x400A1 */
extern uint8 v_400A2;
extern uint8 v_400A4;
extern uint8 v_400A5;
extern uint8 v_400A6;
extern uint16 temp_sub_ex_up_1; /* 430069: 0x405C6 */
extern uint16 temp_sub_ex_up_2; /* 430069: 0x405C8 */
extern sint16 temp_sub_vs_up_1; /* 430069: 0x405D4 */
extern sint16 temp_sub_vs_up_2; /* 430069: 0x405D6 */
extern sint16 temp_sub_vs_down_1; /* 430069: 0x405D8 */
extern sint16 temp_sub_vs_down_2; /* 430069: 0x405DA */
extern sint16 temp_sub_wall_vs_up_1; /* 430069: 0x405DC */
extern sint16 temp_sub_wall_vs_up_2; /* 430069: 0x405DE */
extern sint16 temp_sub_wall_vs_down_1; /* 430069: 0x405E0 */
extern sint16 temp_sub_wall_vs_down_2; /* 430069: 0x405E2 */
extern uint16 ti_dif_1; /* 430069: 0x405E4 */
extern uint16 ti_dif_2; /* 430069: 0x405E6 */
extern uint16 ti_without_tra_1; /* 430069: 0x405E8 */
extern uint16 ti_without_tra_2; /* 430069: 0x405EA */
extern sint16 temp_sub_ecf_down_1; /* 430069: 0x405EC */
extern sint16 temp_sub_ecf_down_2; /* 430069: 0x405EE */
extern sint16 temp_sub_ecf_up_1; /* 430069: 0x405F0 */
extern sint16 temp_sub_ecf_up_2; /* 430069: 0x405F2 */
extern sint16 temp_sub_fac_ti_dif_down_1; /* 430069: 0x405F4 */
extern sint16 temp_sub_fac_ti_dif_down_2; /* 430069: 0x405F6 */
extern sint16 temp_sub_fac_ti_dif_up_1; /* 430069: 0x405F8 */
extern sint16 temp_sub_fac_ti_dif_up_2; /* 430069: 0x405FA */
extern sint16 temp_sub_wall_ecf_down_1; /* 430069: 0x405FC */
extern sint16 temp_sub_wall_ecf_down_2; /* 430069: 0x405FE */
extern sint16 temp_sub_wall_ecf_up_1; /* 430069: 0x40600 */
extern sint16 temp_sub_wall_ecf_up_2; /* 430069: 0x40602 */
extern sint16 temp_sub_wall_fac_ti_dif_down_1; /* 430069: 0x40604 */
extern sint16 temp_sub_wall_fac_ti_dif_down_2; /* 430069: 0x40606 */
extern sint16 temp_sub_wall_fac_ti_dif_up_1; /* 430069: 0x40608 */
extern sint16 temp_sub_wall_fac_ti_dif_up_2; /* 430069: 0x4060A */
extern uint16 crlc_dec_down_1; /* 430069: 0x4060C */
extern uint16 crlc_dec_down_2; /* 430069: 0x4060E */
extern uint16 crlc_dec_up_1; /* 430069: 0x40610 */
extern uint16 crlc_dec_up_2; /* 430069: 0x40612 */
extern uint16 crlc_inc_down_1; /* 430069: 0x40614 */
extern uint16 crlc_inc_down_2; /* 430069: 0x40616 */
extern uint16 crlc_wall_dec_down_1; /* 430069: 0x4061C */
extern uint16 crlc_wall_dec_down_2; /* 430069: 0x4061E */
extern uint16 crlc_wall_dec_up_1; /* 430069: 0x40620 */
extern uint16 crlc_wall_dec_up_2; /* 430069: 0x40622 */
extern uint16 crlc_wall_inc_down_1; /* 430069: 0x40624 */
extern uint16 crlc_wall_inc_down_2; /* 430069: 0x40626 */
extern uint16 temp_sub_down_1; /* 430069: 0x4062C */
extern uint16 temp_sub_down_2; /* 430069: 0x4062E */
extern uint16 temp_sub_ex_dif_down_1; /* 430069: 0x40630 */
extern uint16 temp_sub_ex_dif_down_2; /* 430069: 0x40632 */
extern uint16 temp_sub_ex_dif_up_1; /* 430069: 0x40634 */
extern uint16 temp_sub_ex_dif_up_2; /* 430069: 0x40636 */
extern uint16 temp_sub_ex_down_1; /* 430069: 0x40638 */
extern uint16 temp_sub_ex_down_2; /* 430069: 0x4063A */
extern uint16 temp_sub_iga_dif_down_1; /* 430069: 0x4063C */
extern uint16 temp_sub_iga_dif_down_2; /* 430069: 0x4063E */
extern uint16 temp_sub_iga_dif_up_1; /* 430069: 0x40640 */
extern uint16 temp_sub_iga_dif_up_2; /* 430069: 0x40642 */
extern uint16 temp_sub_puc_down_1; /* 430069: 0x40648 */
extern uint16 temp_sub_puc_down_2; /* 430069: 0x4064A */
extern uint16 temp_sub_up_1; /* 430069: 0x40650 */
extern uint16 temp_sub_up_2; /* 430069: 0x40652 */
extern uint16 temp_sub_wall_down_1; /* 430069: 0x40654 */
extern uint16 temp_sub_wall_down_2; /* 430069: 0x40656 */
extern uint16 temp_sub_wall_up_1; /* 430069: 0x40658 */
extern uint16 temp_sub_wall_up_2; /* 430069: 0x4065A */
extern uint16 temp_sub_sap_down; /* 430069: 0x4065C */
extern uint16 temp_sub_sap_up; /* 430069: 0x4065E */
extern uint16 temp_sub_wall_iga_dif_down_1; /* 430069: 0x40660 */
extern uint16 temp_sub_wall_iga_dif_down_2; /* 430069: 0x40662 */
extern uint16 temp_sub_wall_iga_dif_up_1; /* 430069: 0x40664 */
extern uint16 temp_sub_wall_iga_dif_up_2; /* 430069: 0x40666 */
extern uint16 temp_sub_wall_puc_down_1; /* 430069: 0x40668 */
extern uint16 temp_sub_wall_puc_down_2; /* 430069: 0x4066A */
extern uint16 temp_sub_wall_sap_down; /* 430069: 0x40670 */
extern uint16 temp_sub_wall_sap_up; /* 430069: 0x40672 */
extern uint16 temp_wall_down_1; /* 430069: 0x4067A */
extern uint16 temp_wall_down_2; /* 430069: 0x4067C */
extern uint16 temp_wall_up_1; /* 430069: 0x4067E */
extern uint16 temp_wall_up_2; /* 430069: 0x40680 */
extern uint16 lam_1; /* 430069: 0x40C72 */
extern uint16 ti_ad_fac_mmv_1; /* 430069: 0x40C82 */
extern uint16 ti_lam_1; /* 430069: 0x40C84 */
extern uint16 ti_bank_1; /* 430069: 0x40DAA */
extern uint16 lam_2; /* 430069: 0x40DE0 */
extern uint16 ti_ad_fac_mmv_2; /* 430069: 0x40DF0 */
extern uint16 ti_lam_2; /* 430069: 0x40DF2 */
extern sint32 x_s32_E378;
extern sint16 add_s16_sat_hi(uint16 a0, uint16 a1);
extern uint16 div_frac_s16_rnd_sat(uint16 a0, uint16 a1);
extern uint16 scale_u16_knee_0842(uint16 a0, uint16 a1);
extern uint16 scale_u32_knee_0842(sint32 a, uint16 b);
extern uint16 mul_u16_shr5_sat(uint16 a0, uint16 a1);
extern sint16 mulfrac_s16(sint16 a, uint16 b);

extern const uint8 c_6C2DE[];
extern const uint8 c_6C2E6[];
extern const uint8 c_6C2EE[];
extern const uint8 c_6C2F6[];
extern const uint8 c_6C2FE[];
extern const uint8 c_6C306[];
#if SW_GEN < 430055
/* f37_168C0..f37_168C6: four empty far-table callbacks preceding tabcalc_load_torque_step (430037 only). */
void f37_168C0(void) { }
void f37_168C2(void) { }
void f37_168C4(void) { }
void f37_168C6(void) { }
#endif

/* Main load/torque table interpolation and torque-limit calculation step. */
void tabcalc_load_torque_step(void) /* 430069: 0x170A4 */
{
    uint8 t;

    if (!flt_tco_model_ok) {
        tab_axis_x_u16(ldpm_n_17, n_engine);
        tab_axis_y_u16(ldpm_maf_17, maf);
        t = tab_map_u8(ip_temp_sp_tco__n__maf);
        temp_dif_tco = muldiv_s16_rnd_sat(sub_u16_s16_sat(t, tco), 0x200, sub_u16_s16_sat(t, 0x41));
    } else
        temp_dif_tco = 0;
    if (!b_FDB2_5) {
        t = tab_map_u8(ip_temp_sp_toil__n__maf);
        temp_sp_toil_dif = t - (uint16)toil;
        temp_dif_toil = muldiv_s16_rnd_sat(temp_sp_toil_dif, 0x200, sub_u16_s16_sat(t, 0x3C));
        tab_axis_x_u16(ldpm_temp_sp_toil_dif_1, temp_sp_toil_dif + 0xFF);
        temp_fac_toil = tab_curve_u8(ip_temp_fac_toil__temp_sp_toil_d);
        temp_wall_fac_toil = tab_curve_u8(ip_temp_wall_fac_toil__temp_sp_t);
        crlc_inc_up_1 = crlc_inc_up_2 = tab_curve_u8(ip_crlc_fac_toil__tempsptoildif);
        crlc_wall_inc_up_1 = crlc_wall_inc_up_2 = tab_curve_u8(ip_crlc_wall_fac_toil__tmptoildi);
    } else {
        temp_dif_toil = 0;
        temp_sp_toil_dif = 0;
        temp_fac_toil = temp_wall_fac_toil = 0x80;
        crlc_inc_up_1 = crlc_inc_up_2 = crlc_wall_inc_up_1 = crlc_wall_inc_up_2 = 0x20;
    }
    if (!flt_tco_model_ok && !b_FDB2_5 && toil > c_toil_temp_sub_level_min) {
        if (add_s16_sat(temp_dif_tco, temp_dif_toil) < 0)
            temp_sub_level = div_frac_u16_sat(0x40, add_u16_sat(0x200, abs_s16(add_s16_sat(temp_dif_tco, temp_dif_toil))));
        else
            temp_sub_level = mul_u16_shr8_sat_b(add_u16_sat(0x200, abs_s16(add_s16_sat(temp_dif_tco, temp_dif_toil))), 0xFF0);
    } else
        temp_sub_level = 0x2000;
    temp_sub_level_rezi = div_frac_u16_sat(0x400, temp_sub_level);
    if (!can_rx_slot1_valid && c_conf_cru_main_swi == 0)
        teg_dew_temp_est = tam;
    if (!opst_puc) goto L_172C2;
    tab_axis_x_u16(ldpm_maf_kgh_17, maf_kgh);
    temp_sub_puc_up_1 = tab_curve_u16(ip_temp_sub_puc_up_1__maf_kgh);
    temp_sub_puc_up_2 = tab_curve_u16(ip_temp_sub_puc_up_2__maf_kgh);
    temp_sub_wall_puc_up_1 = tab_curve_u16(ip_temp_sub_wall_puc_up_1__maf_k);
    temp_sub_wall_puc_up_2 = tab_curve_u16(ip_temp_sub_wall_puc_up_2__maf_k);
    goto L_17378;
L_172C2:
    if (!pvs_above_ivvt_full_load_threshold) goto L_17318;
    tab_axis_x_u16(ldpm_n_11, n_engine);
    temp_sub_up_1 = tab_curve_u16(ip_temp_sub_ivvt_fl_up_1__n);
    temp_sub_up_2 = tab_curve_u16(ip_temp_sub_ivvt_fl_up_2__n);
    temp_wall_up_1 = tab_curve_u16(ip_temp_sub_wall_ivvt_fl_up_1__n);
    temp_wall_up_2 = tab_curve_u16(ip_temp_sub_wall_ivvt_fl_up_2__n);
    goto L_17378;
L_17318:
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u16(ldpm_maf_17, maf);
    temp_sub_up_1 = tab_map_u16(ip_temp_sub_up_1__n__maf);
    temp_sub_up_2 = tab_map_u16(ip_temp_sub_up_2__n__maf);
    temp_wall_up_1 = tab_map_u16(ip_temp_sub_wall_up_1__n__maf);
    temp_wall_up_2 = tab_map_u16(ip_temp_sub_wall_up_2__n__maf);
L_17378:
    tab_axis_x_u16(ldpm_maf_17, maf);
    temp_fac_maf_iga_dif = tab_curve_u8(ip_temp_fac_maf_iga_dif__maf);
    temp_fac_maf_fac_ti_dif = tab_curve_u8(ip_temp_fac_maf_fac_ti_dif__maf);
    v_400A2 = tab_curve_u8(ip_temp_fac_maf_vs__maf);
    v_400A5 = tab_curve_u8(ip_temp_wall_fac_maf_iga_dif__ma);
    v_400A4 = tab_curve_u8(ip_temp_wall_fac_maf_fac_ti_dif_);
    v_400A6 = tab_curve_u8(ip_temp_wall_fac_maf_vs__maf);
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u8(ldpm_iga_dif_1, iga_dif_1);
    temp_sub_iga_dif_up_1 = mul_u16_shr8_sat_b(tab_map_u16(ip_temp_iga_dif_up__n__iga_dif_i), temp_fac_maf_iga_dif << 1);
    temp_sub_wall_iga_dif_up_1 = mul_u16_shr8_sat_b(tab_map_u16(ip_temp_wall_iga_dif_up__n__iga_), v_400A5 << 1);
    tab_axis_y_u8(ldpm_iga_dif_1, iga_dif_2);
    temp_sub_iga_dif_up_2 = mul_u16_shr8_sat_b(tab_map_u16(ip_temp_iga_dif_up__n__iga_dif_i), temp_fac_maf_iga_dif << 1);
    temp_sub_wall_iga_dif_up_2 = mul_u16_shr8_sat_b(tab_map_u16(ip_temp_wall_iga_dif_up__n__iga_), v_400A5 << 1);
    if (!lv_wup) goto L_174AE;
    if (lv_sawup) goto L_174AE;
    if (lv_ti_ch) goto L_174AE;
    ti_dif_1 = 0;
    fac_ti_dif_1 = 128;
    ti_dif_2 = 0;
    fac_ti_dif_2 = 128;
    goto L_17572;
L_174AE:
    ti_dif_1 = sub_u16_s16_sat(ti_bank_1, add_u16_s16_sat(mul_u16_shr12_sat(tib_1, ti_lam_1), ti_ad_add_mmv_es_1));
    ti_without_tra_1 = add_s16_sat_hi(mul_u16_shr12_sat(tib_1, (ti_ad_fac_mmv_1 >> 4) + (lam_1 >> 4)), ti_ad_add_mmv_es_1);
    fac_ti_dif_1 = add_u8_s16_sat(128, (sint8)(((sint16)(div_frac_s16_rnd_sat(ti_dif_1, ti_without_tra_1))) >> 8));
    ti_dif_2 = sub_u16_s16_sat(ti_bank_2, add_u16_s16_sat(mul_u16_shr12_sat(tib_2, ti_lam_2), ti_ad_add_mmv_es_2));
    ti_without_tra_2 = add_s16_sat_hi(mul_u16_shr12_sat(tib_2, (ti_ad_fac_mmv_2 >> 4) + (lam_2 >> 4)), ti_ad_add_mmv_es_2);
    fac_ti_dif_2 = add_u8_s16_sat(128, (sint8)(((sint16)(div_frac_s16_rnd_sat(ti_dif_2, ti_without_tra_2))) >> 8));
L_17572:
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u8(ldpm_fac_ti_dif_i_1, fac_ti_dif_1);
    temp_sub_fac_ti_dif_up_1 = mul_s16_shr8_sat((tab_map_u16(ip_temp_fac_ti_dif_up__n__fac_ti)) - 32768, temp_fac_maf_fac_ti_dif << 2);
    temp_sub_wall_fac_ti_dif_up_1 = mul_s16_shr8_sat((tab_map_u16(ip_temp_wall_fac_ti_dif_up__n__f)) - 32768, v_400A4 << 2);
    tab_axis_y_u8(ldpm_fac_ti_dif_i_1, fac_ti_dif_2);
    temp_sub_fac_ti_dif_up_2 = mul_s16_shr8_sat((tab_map_u16(ip_temp_fac_ti_dif_up__n__fac_ti)) - 32768, temp_fac_maf_fac_ti_dif << 2);
    temp_sub_wall_fac_ti_dif_up_2 = mul_s16_shr8_sat((tab_map_u16(ip_temp_wall_fac_ti_dif_up__n__f)) - 32768, v_400A4 << 2);
    if (!sa_pump_relay_cmd) goto L_17674;
    tab_axis_x_u16(ldp_saf_kgh__temp_sap_up, (b_FDC2_10 || !cfg_sa_diag_dis) ? 0 : saf_kgh);
    tab_axis_y_u16(ldpm_maf_kgh_18, maf_kgh);
    temp_sub_sap_up = tab_map_u16(ip_temp_sap_up__saf_kgh__maf_kgh);
    temp_sub_wall_sap_up = tab_map_u16(ip_temp_wall_sap_up__saf_kgh__ma);
    goto L_1767C;
L_17674:
    temp_sub_sap_up = 0;
    temp_sub_wall_sap_up = 0;
L_1767C:
    tab_axis_y_u16(ldpm_maf_kgh_18, maf_kgh);
    tab_axis_x_u8(ldp_ecfpwm_ecf__temp_ecf_up_1, (uint8)((b_FDC0_7 || !cfg_o2_dn_present) ? 0 : ecfpwm_ecf));
    temp_sub_ecf_up_1 = (tab_map_u16(ip_temp_ecf_up_1__ecfpwm_ecf__ma)) - 32768;
    temp_sub_wall_ecf_up_1 = (tab_map_u16(ip_temp_wall_ecf_up_1__ecfpwm_ec)) - 32768;
    tab_axis_x_u8(ldp_ecfpwm_ecf__temp_ecf_up_2, (uint8)((b_FDC0_7 || !cfg_o2_dn_present) ? 0 : ecfpwm_ecf));
    temp_sub_ecf_up_2 = (tab_map_u16(ip_temp_ecf_up_2__ecfpwm_ecf__ma)) - 32768;
    temp_sub_wall_ecf_up_2 = (tab_map_u16(ip_temp_wall_ecf_up_2__ecfpwm_ec)) - 32768;
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u8(ldpm_vs_17, vehicle_speed_u8);
    temp_sub_vs_up_1 = mul_s16_shr8_sat((tab_map_u16(ip_temp_sub_vs_up_1__n__vs)) - 32768, v_400A2 << 1);
    temp_sub_vs_up_2 = mul_s16_shr8_sat((tab_map_u16(ip_temp_sub_vs_up_2__n__vs)) - 32768, v_400A2 << 1);
    temp_sub_wall_vs_up_1 = mul_s16_shr8_sat((tab_map_u16(ip_temp_sub_wall_vs_up_1__n__vs)) - 32768, v_400A6 << 1);
    temp_sub_wall_vs_up_2 = mul_s16_shr8_sat((tab_map_u16(ip_temp_sub_wall_vs_up_2__n__vs)) - 32768, v_400A6 << 1);
    x_s32_E378 = x_s32_E37C = -(sint32)temp_sub_sap_up;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_energy_b1) << 8)) + x_s32_E378) + temp_sub_vs_up_1) + ((sint32)temp_sub_ecf_up_1 << 1);
    if (!opst_puc) goto L_17838;
    x_s32_E378 += temp_sub_puc_up_1;
    goto L_17862;
L_17838:
    x_s32_E378 = ((temp_sub_fac_ti_dif_up_1 + x_s32_E378) + temp_sub_up_1) + temp_sub_iga_dif_up_1;
L_17862:
    if (x_s32_E378 > 0) goto L_17876;
    temp_sub_ex_up_1 = 0;
    goto L_1788A;
L_17876:
    temp_sub_ex_up_1 = scale_u32_knee_0842(x_s32_E378, temp_fac_toil);
L_1788A:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_energy_b2) << 8)) + x_s32_E37C) + temp_sub_vs_up_2) + ((sint32)temp_sub_ecf_up_2 << 1);
    if (!opst_puc) goto L_178EE;
    x_s32_E37C += temp_sub_puc_up_2;
    goto L_17918;
L_178EE:
    x_s32_E37C = ((temp_sub_fac_ti_dif_up_2 + x_s32_E37C) + temp_sub_up_2) + temp_sub_iga_dif_up_2;
L_17918:
    if (x_s32_E37C > 0) goto L_1792C;
    temp_sub_ex_up_2 = 0;
    goto L_17940;
L_1792C:
    temp_sub_ex_up_2 = scale_u32_knee_0842(x_s32_E37C, temp_fac_toil);
L_17940:
    x_s32_E378 = x_s32_E37C = -(sint32)temp_sub_wall_sap_up;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2E6, temp_mmv_sub_wall_up_1) << 8)) + x_s32_E378) + temp_sub_wall_vs_up_1) + ((sint32)temp_sub_wall_ecf_up_1 << 1);
    if (!opst_puc) goto L_179C0;
    x_s32_E378 += temp_sub_wall_puc_up_1;
    goto L_179EA;
L_179C0:
    x_s32_E378 = ((temp_sub_wall_fac_ti_dif_up_1 + x_s32_E378) + temp_wall_up_1) + temp_sub_wall_iga_dif_up_1;
L_179EA:
    if (x_s32_E378 > 0) goto L_179FE;
    temp_sub_wall_up_1 = 0;
    goto L_17A12;
L_179FE:
    temp_sub_wall_up_1 = scale_u32_knee_0842(x_s32_E378, temp_wall_fac_toil);
L_17A12:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2E6, teg_dew_acc_dn_b2) << 8)) + x_s32_E37C) + temp_sub_wall_vs_up_2) + ((sint32)temp_sub_wall_ecf_up_2 << 1);
    if (!opst_puc) goto L_17A76;
    x_s32_E37C += temp_sub_wall_puc_up_2;
    goto L_17AA0;
L_17A76:
    x_s32_E37C = ((temp_sub_wall_fac_ti_dif_up_2 + x_s32_E37C) + temp_wall_up_2) + temp_sub_wall_iga_dif_up_2;
L_17AA0:
    if (x_s32_E37C > 0) goto L_17AB4;
    temp_sub_wall_up_2 = 0;
    goto L_17AC8;
L_17AB4:
    temp_sub_wall_up_2 = scale_u32_knee_0842(x_s32_E37C, temp_wall_fac_toil);
L_17AC8:
    if (b_FDB2_5) goto L_17B38;
    if (toil <= c_toil_temp_sub_ex_dif_min) goto L_17B38;
    temp_sub_ex_dif_up_1 = div_frac_u16_sat(((absdiff_u16(temp_sub_ex_up_1, teg_dew_energy_b1)) >> 3) + 8, absdiff_u16(temp_sub_wall_up_1, temp_mmv_sub_wall_up_1) + 0x40);
    temp_sub_ex_dif_up_2 = div_frac_u16_sat(((absdiff_u16(temp_sub_ex_up_2, teg_dew_energy_b2)) >> 3) + 8, absdiff_u16(temp_sub_wall_up_2, teg_dew_acc_dn_b2) + 0x40);
    goto L_17B48;
L_17B38:
    temp_sub_ex_dif_up_1 = 8192;
    temp_sub_ex_dif_up_2 = 8192;
L_17B48:
    if (opst_puc) goto L_17BA6;
    maf_int_puc_temp_sub = 0;
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u16(ldpm_maf_17, maf);
    crlc_dec_up_1 = mul_u16_shr5_sat(tab_map_u16(ip_crlc_dec_up_1__n__maf), crlc_inc_up_1);
    crlc_dec_up_2 = mul_u16_shr5_sat(tab_map_u16(ip_crlc_dec_up_2__n__maf), crlc_inc_up_2);
    goto L_17C14;
L_17BA6:
    maf_int_puc_temp_sub += maf_kgh >> 4;
    tab_axis_x_u16(ldpm_maf_int_puc_temp_sub_1, maf_int_puc_temp_sub);
    crlc_dec_up_1 = mul_u16_shr5_sat(crlc_inc_up_1, tab_curve_u16(ip_crlc_dec_puc_up_1__maf_int_pu));
    crlc_dec_up_2 = mul_u16_shr5_sat(crlc_inc_up_2, tab_curve_u16(ip_crlc_dec_puc_up_2__maf_int_pu));
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u16(ldpm_maf_17, maf);
L_17C14:
    crlc_inc_up_1 = mul_u16_shr5_sat(crlc_inc_up_1, tab_map_u16(ip_crlc_inc_up_1__n__maf));
    crlc_inc_up_2 = mul_u16_shr5_sat(crlc_inc_up_2, tab_map_u16(ip_crlc_inc_up_2__n__maf));
    crlc_inc_down_1 = mul_u16_shr8_sat_b(crlc_inc_up_1, c_fac_crlc_inc_down_1 << 1);
    crlc_inc_down_2 = mul_u16_shr8_sat_b(crlc_inc_up_2, c_fac_crlc_inc_down_2 << 1);
    if (temp_sub_ex_up_1 <= teg_dew_energy_b1) goto L_17CA0;
    teg_dew_energy_b1 = lerp_u16(teg_dew_energy_b1, temp_sub_ex_up_1, mul_u16_shr13_sat(temp_sub_level_rezi, mul_u16_shr13_sat(crlc_inc_up_1, temp_sub_ex_dif_up_1)));
    goto L_17CC8;
L_17CA0:
    teg_dew_energy_b1 = lerp_u16(teg_dew_energy_b1, temp_sub_ex_up_1, mul_u16_shr13_sat(temp_sub_level, mul_u16_shr13_sat(crlc_dec_up_1, temp_sub_ex_dif_up_1)));
L_17CC8:
    if (temp_sub_ex_up_2 <= teg_dew_energy_b2) goto L_17CFC;
    teg_dew_energy_b2 = lerp_u16(teg_dew_energy_b2, temp_sub_ex_up_2, mul_u16_shr13_sat(temp_sub_level_rezi, mul_u16_shr13_sat(crlc_inc_up_2, temp_sub_ex_dif_up_2)));
    goto L_17D24;
L_17CFC:
    teg_dew_energy_b2 = lerp_u16(teg_dew_energy_b2, temp_sub_ex_up_2, mul_u16_shr13_sat(temp_sub_level, mul_u16_shr13_sat(crlc_dec_up_2, temp_sub_ex_dif_up_2)));
L_17D24:
    if (opst_puc) goto L_17D7E;
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u16(ldpm_maf_17, maf);
    crlc_wall_dec_up_1 = mul_u16_shr5_sat(tab_map_u16(ip_crlc_wall_dec_up_1__n__maf), crlc_wall_inc_up_1);
    crlc_wall_dec_up_2 = mul_u16_shr5_sat(tab_map_u16(ip_crlc_wall_dec_up_2__n__maf), crlc_wall_inc_up_2);
    goto L_17DE2;
L_17D7E:
    tab_axis_x_u16(ldpm_maf_int_puc_temp_sub_1, maf_int_puc_temp_sub);
    crlc_wall_dec_up_1 = mul_u16_shr5_sat(crlc_wall_inc_up_1, tab_curve_u16(ip_crlc_wall_dec_puc_up_1__maf_i));
    crlc_wall_dec_up_2 = mul_u16_shr5_sat(crlc_wall_inc_up_2, tab_curve_u16(ip_crlc_wall_dec_puc_up_2__maf_i));
    tab_axis_x_u16(ldpm_n_17, n_engine);
    tab_axis_y_u16(ldpm_maf_17, maf);
L_17DE2:
    crlc_wall_inc_up_1 = mul_u16_shr5_sat(crlc_wall_inc_up_1, tab_map_u16(ip_crlc_wall_inc_up_1__n__maf));
    crlc_wall_inc_up_2 = mul_u16_shr5_sat(crlc_wall_inc_up_2, tab_map_u16(ip_crlc_wall_inc_up_2__n__maf));
    if (b_FD12_8) goto L_17E20;
    if (!teg_dew_b2_dry) goto L_17E20;
    b_FD12_8 = 1;
L_17E20:
    if (b_FD12_8) goto L_17E8A;
    tab_axis_x_u16(ldpm_maf_kgh_18, maf_kgh);
    v_4009D = tab_curve_u8(ip_crlc_dew_wall_up__maf_kgh);
    crlc_wall_inc_up_1 = mulfrac_u16(crlc_wall_inc_up_1, (uint16)v_4009D << 8);
    crlc_wall_inc_up_2 = mulfrac_u16(crlc_wall_inc_up_2, v_4009D << 8);
    crlc_wall_dec_up_1 = mulfrac_u16(crlc_wall_dec_up_1, v_4009D << 8);
    crlc_wall_dec_up_2 = mulfrac_u16(crlc_wall_dec_up_2, v_4009D << 8);
L_17E8A:
    if (temp_sub_wall_up_1 <= temp_mmv_sub_wall_up_1) goto L_17EB4;
    temp_mmv_sub_wall_up_1 = lerp_u16(temp_mmv_sub_wall_up_1, temp_sub_wall_up_1, mul_u16_shr13_sat(temp_sub_level_rezi, crlc_wall_inc_up_1));
    goto L_17ED2;
L_17EB4:
    temp_mmv_sub_wall_up_1 = lerp_u16(temp_mmv_sub_wall_up_1, temp_sub_wall_up_1, mul_u16_shr13_sat(temp_sub_level, crlc_wall_dec_up_1));
L_17ED2:
    if (temp_sub_wall_up_2 <= teg_dew_acc_dn_b2) goto L_17EFC;
    teg_dew_acc_dn_b2 = lerp_u16(teg_dew_acc_dn_b2, temp_sub_wall_up_2, mul_u16_shr13_sat(temp_sub_level_rezi, crlc_wall_inc_up_2));
    goto L_17F1A;
L_17EFC:
    teg_dew_acc_dn_b2 = lerp_u16(teg_dew_acc_dn_b2, temp_sub_wall_up_2, mul_u16_shr13_sat(temp_sub_level, crlc_wall_dec_up_2));
L_17F1A:
    if (teg_dew_b2_dry) goto L_17F34;
    if (temp_mmv_sub_wall_up_1 >= c_dew_wall) goto L_17F32;
    if (teg_dew_acc_dn_b2 < c_dew_wall) goto L_17F34;
L_17F32:
    b_FD12_8 = 0;
L_17F34:
    if (maf_int_temp_down < v_40678) goto L_18876;
    temp_sub_puc_down_1 = scale_u16_knee_0842(temp_sub_puc_up_1, c_fac_temp_sub_puc_down);
    temp_sub_puc_down_2 = scale_u16_knee_0842(temp_sub_puc_up_2, c_fac_temp_sub_puc_down);
    temp_sub_wall_puc_down_1 = scale_u16_knee_0842(temp_sub_wall_puc_up_1, c_fac_temp_sub_wall_puc_down);
    temp_sub_wall_puc_down_2 = scale_u16_knee_0842(temp_sub_wall_puc_up_2, c_fac_temp_sub_wall_puc_down);
    if (!pvs_above_ivvt_full_load_threshold) goto L_17FC6;
    temp_sub_down_1 = scale_u16_knee_0842(temp_sub_up_1, c_fac_temp_sub_ivvt_fl_down_1);
    temp_sub_down_2 = scale_u16_knee_0842(temp_sub_up_2, c_fac_temp_sub_ivvt_fl_down_2);
    temp_wall_down_1 = scale_u16_knee_0842(temp_wall_up_1, c_fac_temp_sub_wall_ivvt_fl_down);
    temp_wall_down_2 = scale_u16_knee_0842(temp_wall_up_2, c_fac_temp_sub_wall_ivvt_fl_dow1);
    goto L_18006;
L_17FC6:
    temp_sub_down_1 = scale_u16_knee_0842(temp_sub_up_1, c_fac_temp_sub_down_1);
    temp_sub_down_2 = scale_u16_knee_0842(temp_sub_up_2, c_fac_temp_sub_down_2);
    temp_wall_down_1 = scale_u16_knee_0842(temp_wall_up_1, c_fac_temp_sub_wall_down_1);
    temp_wall_down_2 = scale_u16_knee_0842(temp_wall_up_2, c_fac_temp_sub_wall_down_2);
L_18006:
    temp_sub_iga_dif_down_1 = mul_u16_shr8_sat_b(temp_sub_iga_dif_up_1, c_fac_temp_iga_dif_down << 1);
    temp_sub_iga_dif_down_2 = mul_u16_shr8_sat_b(temp_sub_iga_dif_up_2, c_fac_temp_iga_dif_down << 1);
    temp_sub_wall_iga_dif_down_1 = mul_u16_shr8_sat_b(temp_sub_wall_iga_dif_up_1, c_fac_temp_wall_iga_dif_down << 1);
    temp_sub_wall_iga_dif_down_2 = mul_u16_shr8_sat_b(temp_sub_wall_iga_dif_up_2, c_fac_temp_wall_iga_dif_down << 1);
    temp_sub_fac_ti_dif_down_1 = mul_s16_shr8_sat(temp_sub_fac_ti_dif_up_1, c_fac_temp_ti_dif_down << 1);
    temp_sub_fac_ti_dif_down_2 = mul_s16_shr8_sat(temp_sub_fac_ti_dif_up_2, c_fac_temp_ti_dif_down << 1);
    temp_sub_wall_fac_ti_dif_down_1 = mul_s16_shr8_sat(temp_sub_wall_fac_ti_dif_up_1, c_fac_temp_wall_ti_dif_down << 1);
    temp_sub_wall_fac_ti_dif_down_2 = mul_s16_shr8_sat(temp_sub_wall_fac_ti_dif_up_2, c_fac_temp_wall_ti_dif_down << 1);
    temp_sub_sap_down = mul_u16_shr8_sat_b(temp_sub_sap_up, c_fac_temp_sap_down << 1);
    temp_sub_wall_sap_down = mul_u16_shr8_sat_b(temp_sub_wall_sap_up, c_fac_temp_wall_sap_down << 1);
    temp_sub_ecf_down_1 = mul_s16_shr8_sat(temp_sub_ecf_up_1, c_fac_temp_ecf_down_1 << 1);
    temp_sub_ecf_down_2 = mul_s16_shr8_sat(temp_sub_ecf_up_2, c_fac_temp_ecf_down_2 << 1);
    temp_sub_wall_ecf_down_1 = mul_s16_shr8_sat(temp_sub_wall_ecf_up_1, c_fac_temp_wall_ecf_down_1 << 1);
    temp_sub_wall_ecf_down_2 = mul_s16_shr8_sat(temp_sub_wall_ecf_up_2, c_fac_temp_wall_ecf_down_2 << 1);
    temp_sub_vs_down_1 = mul_s16_shr8_sat(temp_sub_vs_up_1, c_fac_temp_sub_vs_down_1 << 1);
    temp_sub_vs_down_2 = mul_s16_shr8_sat(temp_sub_vs_up_2, c_fac_temp_sub_vs_down_2 << 1);
    temp_sub_wall_vs_down_1 = mul_s16_shr8_sat(temp_sub_wall_vs_up_1, c_fac_temp_sub_wall_vs_down_1 << 1);
    temp_sub_wall_vs_down_2 = mul_s16_shr8_sat(temp_sub_wall_vs_up_2, c_fac_temp_sub_wall_vs_down_2 << 1);
    x_s32_E378 = x_s32_E37C = -(sint32)temp_sub_sap_down;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_acc_up_b1) << 8)) + x_s32_E378) + ((sint32)temp_sub_ecf_down_1 << 1)) + temp_sub_vs_down_1;
    if (!opst_puc) goto L_181CA;
    x_s32_E378 += temp_sub_puc_down_1;
    goto L_181F6;
L_181CA:
    x_s32_E378 = ((temp_sub_down_1 + x_s32_E378) + temp_sub_iga_dif_down_1) + temp_sub_fac_ti_dif_down_1;
L_181F6:
    if (x_s32_E378 > 0) goto L_1820A;
    temp_sub_ex_down_1 = 0;
    goto L_1821E;
L_1820A:
    temp_sub_ex_down_1 = scale_u32_knee_0842(x_s32_E378, temp_fac_toil);
L_1821E:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_acc_up_b2) << 8)) + x_s32_E37C) + ((sint32)temp_sub_ecf_down_2 << 1)) + temp_sub_vs_down_2;
    if (!opst_puc) goto L_18282;
    x_s32_E37C += temp_sub_puc_down_2;
    goto L_182AE;
L_18282:
    x_s32_E37C = ((temp_sub_down_2 + x_s32_E37C) + temp_sub_iga_dif_down_2) + temp_sub_fac_ti_dif_down_2;
L_182AE:
    if (x_s32_E37C > 0) goto L_182C2;
    temp_sub_ex_down_2 = 0;
    goto L_182D6;
L_182C2:
    temp_sub_ex_down_2 = scale_u32_knee_0842(x_s32_E37C, temp_fac_toil);
L_182D6:
    x_s32_E378 = x_s32_E37C = -(sint32)temp_sub_wall_sap_down;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2E6, temp_mmv_sub_wall_down_1) << 8)) + x_s32_E378) + ((sint32)temp_sub_wall_ecf_down_1 << 1)) + temp_sub_wall_vs_down_1;
    if (!opst_puc) goto L_18356;
    x_s32_E378 += temp_sub_wall_puc_down_1;
    goto L_18382;
L_18356:
    x_s32_E378 = ((temp_wall_down_1 + x_s32_E378) + temp_sub_wall_iga_dif_down_1) + temp_sub_wall_fac_ti_dif_down_1;
L_18382:
    if (x_s32_E378 > 0) goto L_18396;
    temp_sub_wall_down_1 = 0;
    goto L_183AA;
L_18396:
    temp_sub_wall_down_1 = scale_u32_knee_0842(x_s32_E378, temp_wall_fac_toil);
L_183AA:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_ref_tam) << 6, tab_dcurve_w_u8(c_6C2E6, teg_dew_acc_dn_b1) << 8)) + x_s32_E37C) + ((sint32)temp_sub_wall_ecf_down_2 << 1)) + temp_sub_wall_vs_down_2;
    if (!opst_puc) goto L_1840E;
    x_s32_E37C += temp_sub_wall_puc_down_2;
    goto L_1843A;
L_1840E:
    x_s32_E37C = ((temp_wall_down_2 + x_s32_E37C) + temp_sub_wall_iga_dif_down_2) + temp_sub_wall_fac_ti_dif_down_2;
L_1843A:
    if (x_s32_E37C > 0) goto L_1844E;
    temp_sub_wall_down_2 = 0;
    goto L_18462;
L_1844E:
    temp_sub_wall_down_2 = scale_u32_knee_0842(x_s32_E37C, temp_wall_fac_toil);
L_18462:
    if (b_FDB2_5) goto L_184D2;
    if (toil <= c_toil_temp_sub_ex_dif_min) goto L_184D2;
    temp_sub_ex_dif_down_1 = div_frac_u16_sat(((absdiff_u16(temp_sub_ex_down_1, teg_dew_acc_up_b1)) >> 3) + 8, absdiff_u16(temp_sub_wall_down_1, temp_mmv_sub_wall_down_1) + 0x40);
    temp_sub_ex_dif_down_2 = div_frac_u16_sat(((absdiff_u16(temp_sub_ex_down_2, teg_dew_acc_up_b2)) >> 3) + 8, absdiff_u16(temp_sub_wall_down_2, teg_dew_acc_dn_b1) + 0x40);
    goto L_184E2;
L_184D2:
    temp_sub_ex_dif_down_1 = 8192;
    temp_sub_ex_dif_down_2 = 8192;
L_184E2:
    if (!opst_puc) goto L_1850C;
    crlc_dec_down_1 = mul_u16_shr8_sat_b(crlc_dec_up_1, c_fac_crlc_dec_puc_down_1 << 1);
    crlc_dec_down_2 = mul_u16_shr8_sat_b(crlc_dec_up_2, c_fac_crlc_dec_puc_down_2 << 1);
    goto L_18530;
L_1850C:
    crlc_dec_down_1 = mul_u16_shr8_sat_b(crlc_dec_up_1, c_fac_crlc_dec_down_1 << 1);
    crlc_dec_down_2 = mul_u16_shr8_sat_b(crlc_dec_up_2, c_fac_crlc_dec_down_2 << 1);
L_18530:
    if (!sa_pump_relay_cmd) goto L_1856E;
    crlc_inc_down_1 = mul_u16_shr8_sat_b(crlc_inc_down_1, tab_dcurve_w_u8(c_6C2EE, teg_dew_energy_b1) << 3);
    crlc_inc_down_2 = mul_u16_shr8_sat_b(crlc_inc_down_2, tab_dcurve_w_u8(c_6C2EE, teg_dew_energy_b2) << 3);
    goto L_185A6;
L_1856E:
    crlc_inc_down_1 = mul_u16_shr8_sat_b(crlc_inc_down_1, tab_dcurve_w_u8(c_6C2FE, teg_dew_energy_b1) << 3);
    crlc_inc_down_2 = mul_u16_shr8_sat_b(crlc_inc_down_2, tab_dcurve_w_u8(c_6C2FE, teg_dew_energy_b2) << 3);
L_185A6:
    if (temp_sub_ex_down_1 <= teg_dew_acc_up_b1) goto L_185DA;
    teg_dew_acc_up_b1 = lerp_u16(teg_dew_acc_up_b1, temp_sub_ex_down_1, mul_u16_shr13_sat(temp_sub_level_rezi, mul_u16_shr13_sat(crlc_inc_down_1, temp_sub_ex_dif_down_1)));
    goto L_18602;
L_185DA:
    teg_dew_acc_up_b1 = lerp_u16(teg_dew_acc_up_b1, temp_sub_ex_down_1, mul_u16_shr13_sat(temp_sub_level, mul_u16_shr13_sat(crlc_dec_down_1, temp_sub_ex_dif_down_1)));
L_18602:
    if (temp_sub_ex_down_2 <= teg_dew_acc_up_b2) goto L_18636;
    teg_dew_acc_up_b2 = lerp_u16(teg_dew_acc_up_b2, temp_sub_ex_down_2, mul_u16_shr13_sat(temp_sub_level_rezi, mul_u16_shr13_sat(crlc_inc_down_2, temp_sub_ex_dif_down_2)));
    goto L_1865E;
L_18636:
    teg_dew_acc_up_b2 = lerp_u16(teg_dew_acc_up_b2, temp_sub_ex_down_2, mul_u16_shr13_sat(temp_sub_level, mul_u16_shr13_sat(crlc_dec_down_2, temp_sub_ex_dif_down_2)));
L_1865E:
    crlc_wall_inc_down_1 = mul_u16_shr8_sat_b(crlc_wall_inc_up_1, c_fac_crlc_wall_inc_down_1 << 1);
    crlc_wall_inc_down_2 = mul_u16_shr8_sat_b(crlc_wall_inc_up_2, c_fac_crlc_wall_inc_down_2 << 1);
    if (!opst_puc) goto L_186AC;
    crlc_wall_dec_down_1 = mul_u16_shr8_sat_b(crlc_wall_dec_up_1, c_fac_crlc_wall_dec_puc_down_1 << 1);
    crlc_wall_dec_down_2 = mul_u16_shr8_sat_b(crlc_wall_dec_up_2, c_fac_crlc_wall_dec_puc_down_2 << 1);
    goto L_186D0;
L_186AC:
    crlc_wall_dec_down_1 = mul_u16_shr8_sat_b(crlc_wall_dec_up_1, c_fac_crlc_wall_dec_down_1 << 1);
    crlc_wall_dec_down_2 = mul_u16_shr8_sat_b(crlc_wall_dec_up_2, c_fac_crlc_wall_dec_down_2 << 1);
L_186D0:
    if (!sa_pump_relay_cmd) goto L_1870E;
    crlc_wall_inc_down_1 = mul_u16_shr8_sat_b(crlc_wall_inc_down_1, tab_dcurve_w_u8(c_6C2F6, teg_dew_energy_b1) << 3);
    crlc_wall_inc_down_2 = mul_u16_shr8_sat_b(crlc_wall_inc_down_2, tab_dcurve_w_u8(c_6C2F6, teg_dew_energy_b2) << 3);
    goto L_18746;
L_1870E:
    crlc_wall_inc_down_1 = mul_u16_shr8_sat_b(crlc_wall_inc_down_1, tab_dcurve_w_u8(c_6C306, teg_dew_energy_b1) << 3);
    crlc_wall_inc_down_2 = mul_u16_shr8_sat_b(crlc_wall_inc_down_2, tab_dcurve_w_u8(c_6C306, teg_dew_energy_b2) << 3);
L_18746:
    if (b_FD12_7) goto L_18750;
    if (!teg_dew_b1_dry) goto L_18750;
    b_FD12_7 = 1;
L_18750:
    if (b_FD12_7) goto L_187BA;
    tab_axis_x_u16(ldpm_maf_kgh_18, maf_kgh);
    v_4009D = tab_curve_u8(ip_crlc_dew_wall_down__maf_kgh);
    crlc_wall_inc_down_1 = mulfrac_u16(crlc_wall_inc_down_1, (uint16)v_4009D << 8);
    crlc_wall_inc_down_2 = mulfrac_u16(crlc_wall_inc_down_2, v_4009D << 8);
    crlc_wall_dec_down_1 = mulfrac_u16(crlc_wall_dec_down_1, v_4009D << 8);
    crlc_wall_dec_down_2 = mulfrac_u16(crlc_wall_dec_down_2, v_4009D << 8);
L_187BA:
    if (temp_sub_wall_down_1 <= temp_mmv_sub_wall_down_1) goto L_187E4;
    temp_mmv_sub_wall_down_1 = lerp_u16(temp_mmv_sub_wall_down_1, temp_sub_wall_down_1, mul_u16_shr13_sat(temp_sub_level_rezi, crlc_wall_inc_down_1));
    goto L_18802;
L_187E4:
    temp_mmv_sub_wall_down_1 = lerp_u16(temp_mmv_sub_wall_down_1, temp_sub_wall_down_1, mul_u16_shr13_sat(temp_sub_level, crlc_wall_dec_down_1));
L_18802:
    if (temp_sub_wall_down_2 <= teg_dew_acc_dn_b1) goto L_1882C;
    teg_dew_acc_dn_b1 = lerp_u16(teg_dew_acc_dn_b1, temp_sub_wall_down_2, mul_u16_shr13_sat(temp_sub_level_rezi, crlc_wall_inc_down_2));
    goto L_1884A;
L_1882C:
    teg_dew_acc_dn_b1 = lerp_u16(teg_dew_acc_dn_b1, temp_sub_wall_down_2, mul_u16_shr13_sat(temp_sub_level, crlc_wall_dec_down_2));
L_1884A:
    if (teg_dew_b1_dry) goto L_18864;
    if (temp_mmv_sub_wall_down_1 >= c_dew_wall) goto L_18862;
    if (teg_dew_acc_dn_b1 < c_dew_wall) goto L_18864;
L_18862:
    b_FD12_7 = 0;
L_18864:
    ram_temp_mmv_sub_cat = (teg_dew_acc_up_b1 >> 1) + (teg_dew_acc_up_b2 >> 1);
L_18876:
    ;

}
