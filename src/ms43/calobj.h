/* calobj.h - far calibration objects (axis / table descriptors) passed to the f_500xx interpolation helpers.
 * One name per object for the whole tree.  The value is the far address of the descriptor; the object is the
 * same in both programs, only its address differs: VSEL(430069, 430037).  AX_<v> = axis over input v,
 * TB_<v> = table (curve or map) read into v; TB_f<addr> = table read by that function into an expression.
 * Named from the call sites (the axis input or the table output of each call). */
#ifndef CALOBJ_H
#define CALOBJ_H
#include "calapi.h"
#define ldp_v_tco__tco         VSEL(0x001D1650, 0x001D1404)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco        VSEL(0x001E0471, 0x001E029C)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1         VSEL(0x001D0605, 0x001D05A4)   
#define ldp_v_tia__tia         VSEL(0x001D0994, 0x001D08CD)   /* axis of v_tia */
#define ldpm_vb_1          VSEL(0x001D028D, 0x001D026A)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb        VSEL(0x001D03A8, 0x001D036E)   
#define ldp_vb__ivvthpwm        VSEL(0x001D060C, 0x001D05AB)   
#define ldp_n_32__deacc_n         0x001D0031                     /* iga_puc_limit */
#define ldpm_n_32_12     VSEL(0x001D0477, 0x001D0438)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is     VSEL(0x001D0509, 0x001D04C5)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is     VSEL(0x001D0513, 0x001D04CF)   /* iga_base */
#define ldpm_n_32_7     VSEL(0x001D0268, 0x001D0245)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp         VSEL(0x001D0611, 0x001D05B0)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define AX_v_408A6          VSEL(0x001D14A0, 0x001D1292)   /* idle_torque_reserve_calc */
#define TB_v_408C6          VSEL(0x001E3A30, 0x001E31D8)   /* idle_torque_reserve_calc */
#define AX_v_41008          VSEL(0x001D0EBE, 0x001D0DF0)   /* idle_torque_reserve_calc */
#define AX_v_40080          VSEL(0x001D03CA, 0x001D0390)   /* idle_torque_reserve_calc */
#define TB_v_401EC          VSEL(0x001D2ADC, 0x001D2989)   /* idle_torque_reserve_calc: map over v_41008 x v_40080 */
#define AX_v_4086E          VSEL(0x001D0E9E, 0x001D0DD0)   /* idle_torque_reserve_calc */
#define TB_x_E2F6           VSEL(0x001D2AD8, 0x001D2985)   /* idle_torque_reserve_calc */
#define ldpm_n_32_1         VSEL(0x001D082A, 0x001D0798)   /* vls_diag */
#define ldp_n_32__crlc_maf_diag      0x001D0027                     /* maf_diag */
#define ldpm_tam_dew_1           VSEL(0x001D0848, 0x001D07AF)   /* teg_dew_model */
#define ldpm_gear_1           0x001D00F1                     /* n_max_limit */
#define ldp_n_dif_spi__isapwm_n_sp_add_s           VSEL(0x001D05BA, 0x001D0559)   /* map_sched_rr */
#define ldpm_n_32_8           0x001D000B                     /* knk_ron_ad */
#define ldpm_maf_add_cor_1           VSEL(0x001D0280, 0x001D025D)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr           VSEL(0x001D0B1F, 0x001D0A4C)   /* rough_road_detect */
#define ldp_toil__tmag     VSEL(0x001D09A5, 0x001D08DE)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron     VSEL(0x001D0443, 0x001D0409)   /* map_sched_rr */
#define ldpm_toil_2     VSEL(0x001D02F0, 0x001D02B6)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra     VSEL(0x001D037C, 0x001D0342)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco     VSEL(0x001D0432, 0x001D03F8)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag     VSEL(0x001D03AC, 0x001D0372)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max     VSEL(0x001D03E4, 0x001D03AA)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is     VSEL(0x001D043E, 0x001D0404)   /* map_sched_rr */
#define ldp_tia__fac_knks_thd     0x001D0059                     /* map_sched_rr */
#define ldp_tia__isapwm_tia_add     VSEL(0x001D05E4, 0x001D0583)   /* map_sched_rr */
#define ldpm_tia_1     VSEL(0x001D05E9, 0x001D0588)   /* map_sched_rr */
#define ldpm_tco_17         VSEL(0x001D033D, 0x001D0303)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8     VSEL(0x001D04D5, 0x001D0491)   /* map_sched_rr */
#define ldp_tco__n_max_inf     VSEL(0x001D0722, 0x001D0692)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2     VSEL(0x001D0744, 0x001D069D)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco     VSEL(0x001D042B, 0x001D03F1)   /* map_sched_rr */
#define ldp_tco__tmag     VSEL(0x001D09B0, 0x001D08E9)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu     VSEL(0x001D03BF, 0x001D0385)   /* map_sched_rr */
#define ldpm_tco_10     VSEL(0x001D06AB, 0x001D0641)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag     VSEL(0x001D041F, 0x001D03E5)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag     VSEL(0x001D03B1, 0x001D0377)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max     VSEL(0x001D03E9, 0x001D03AF)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is     VSEL(0x001D0439, 0x001D03FF)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi     VSEL(0x001D03F3, 0x001D03B9)   /* map_sched_rr */
#define ldpm_tco_16     VSEL(0x001D05F7, 0x001D0596)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var     VSEL(0x001D0428, 0x001D03EE)   /* map_sched_rr */
#define ldpm_tco_7     VSEL(0x001D0910, 0x001D0877)   /* map_sched_rr */
#define ldpm_tco_1     VSEL(0x001D0934, 0x001D0889)   /* map_sched_rr */
#define ldpm_tco_4     VSEL(0x001D0202, 0x001D01EF)   /* map_sched_rr */
#define ldpm_tco_9     VSEL(0x001D08C7, 0x001D082E)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa     VSEL(0x001D01AD, 0x001D019A)   /* sa_diag */
#define ldpm_tco_18     VSEL(0x001D094F, 0x001D0892)   /* map_sched_rr */
#define ldp_tco__thd_er      VSEL(0x001D0405, 0x001D03CB)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc      VSEL(0x001D019A, 0x001D0195)   /* iga_puc_deacc */
#define ldpm_tco_19      VSEL(0x001D053A, 0x001D04F6)   /* iga_tco_ch */
#define ldpm_tco_6      VSEL(0x001D036A, 0x001D0330)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add           VSEL(0x001D05F0, 0x001D058F)   /* map_sched_rr */
#define ldpm_tco_st_8     0x001D0099                     /* warmup_enrich, ds2_adapt_init_and_reset */
#define ldpm_tco_st_9     VSEL(0x001D031D, 0x001D02E3)   /* teg_dew_model */
#define ldp_tco_st__dist     VSEL(0x001D02DE, 0x001D02A4)   /* dist_min_calc */
#define ldp_tco_st     0x001D015C                     /* fsd_stop_max */
#define ldpm_tco_st_4         VSEL(0x001D0346, 0x001D030C)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_maf_11         0x001D0833                     /* tco_plaus_diag */
#define ldpm_tco_st_5      0x001D016A                     /* ch_time_calc */
#define ldpm_tco_st_2      0x001D0161                     /* ch_time_calc, ch_2_time_calc */
#define ldpm_vs_2           0x001D00D3                     /* warmup_enrich */
#define ldp_temp_mmv_sub_wall_down_1__eg           VSEL(0x001D0D40, 0x001D0C72)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_           VSEL(0x001D0D52, 0x001D0C84)   /* teg_dew_model */
#define ldpm_t_es_dew_1           VSEL(0x001D16B0, 0x001D1464)   /* teg_dew_model */
#define ldpm_temp_mmv_sub_cat_1           0x001D0040                     /* warm_reinit, ecf_afterrun */
#define ldp_fac_cp__fac_ramp_cp           VSEL(0x001D03D7, 0x001D039D)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa           VSEL(0x001D10FC, 0x001D0FF8)   /* isapwm_tps_cor */
#define ldpm_vo_1     VSEL(0x001D17A6, 0x001D155A)   /* vo_cor_calc */
#define ldpm_vo_2     VSEL(0x001D117C, 0x001D1078)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf      VSEL(0x001D137E, 0x001D11C8)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc           VSEL(0x001D1226, 0x001D10EE)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp           VSEL(0x001D0ED8, 0x001D0E0A)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv           VSEL(0x001D1724, 0x001D14D8)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv           VSEL(0x001D1742, 0x001D14F6)   /* map_sched_rr */
#define ldpm_n_20      VSEL(0x001D11AC, 0x001D1094)   /* t_dly_tco_calc */
#define ldpm_n_7      VSEL(0x001D0E20, 0x001D0D52)   /* t_dly_tco_calc */
#define ldpm_n_10       VSEL(0x001D0F7C, 0x001D0EA0)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa            VSEL(0x001D0F10, 0x001D0E42)   /* isapwm_tps_cor */
#define ldpm_t_ast_4      VSEL(0x001D1774, 0x001D1528)   /* map_sched_rr */
#define ldpm_t_ast_3      VSEL(0x001D1786, 0x001D153A)   /* map_sched_rr */
#define ldpm_t_ast_2       VSEL(0x001D108A, 0x001D0F94)   /* iga_tco_ch */
#define ldpm_t_ast_1       VSEL(0x001D0DC0, 0x001D0CF2)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc            VSEL(0x001D07CD, 0x001D0734)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron            VSEL(0x001D0F06, 0x001D0E38)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra            VSEL(0x001D0381, 0x001D0347)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc          VSEL(0x001D1672, 0x001D1426)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1      VSEL(0x001D0DAE, 0x001D0CE0)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is      VSEL(0x001D050E, 0x001D04CA)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is      VSEL(0x001D051A, 0x001D04D6)   /* iga_base */
#define ldpm_maf_13            VSEL(0x001D163E, 0x001D13F2)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp          VSEL(0x001D0617, 0x001D05B6)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14      VSEL(0x001D04DA, 0x001D0496)   /* iga_base */
#define ldpm_maf_20      VSEL(0x001D061D, 0x001D05BC)   /* t_dly_tco_calc */
#define ldpm_maf_4      VSEL(0x001D03B6, 0x001D037C)   /* t_dly_tco_calc */
#define ldpm_isapwm_1          VSEL(0x001D0209, 0x001D01F6)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon          VSEL(0x001F2BE6, 0x001F1E9A)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg     VSEL(0x001D167C, 0x001D1430)   
#define ip_teg__v_teg    VSEL(0x001F0934, 0x001E3CDE)   
#define ip_cps_vb_add__vb   VSEL(0x001E196C, 0x001E16A6)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb        VSEL(0x001D28D8, 0x001D2785)   
#define ip_tia__v_tia        VSEL(0x001E0FAE, 0x001E0D56)   
#define ip_ti_add_dly__vb         VSEL(0x001E0753, 0x001E0572)   
#define ldp_v_toil__toil      VSEL(0x001D09BB, 0x001D08F4)   
#define ip_toil__v_toil     VSEL(0x001E102A, 0x001E0DD2)   
#define ldpm_tco_3     VSEL(0x001D0334, 0x001D02FA)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco    VSEL(0x001E013D, 0x001D3D96)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on     VSEL(0x001D0191, 0x001D018C)   
#define id_t_sav_on__tco_st    VSEL(0x001E147E, 0x001E1210)   
#define ldp_tco__t_sap_on     VSEL(0x001D0188, 0x001D0183)   
#define id_t_sap_on__tco_st    VSEL(0x001E146E, 0x001E1200)   
#define ip_t_sav_off__tco_st__km_ctr          VSEL(0x001F06FE, 0x001E3BB8)   
#define ip_t_sap_off__tco_st__km_ctr          VSEL(0x001F06BE, 0x001E3B78)   
#define ldpm_tco_st_7     VSEL(0x001D07F8, 0x001D075F)   
#define ldpm_km_ctr_1     VSEL(0x001D0C06, 0x001D0B38)   
#define ldp_cppwm__cppwm_cps     VSEL(0x001D0C68, 0x001D0B9A)   
#define ip_cppwm_cps__cppwm    VSEL(0x001E15A2, 0x001E12DC)   
#define ldp_pvs_av__n_max_mtc_cur_off      VSEL(0x001D136A, 0x001D11C2)   /* axis of pvs_av */
#define ldpm_pvs_av_3   VSEL(0x001D071E, 0x001D068E)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av     VSEL(0x001D3C95, 0x001D3ABA)   
#define ip_n_max_diag__pvs_av  VSEL(0x001D3C8F, 0x001D3AB4)   
#define ip_ivvthpwm__tmag__vb        VSEL(0x001D3858, 0x001D3813)   
#define id_n_max_lgrd__gear           VSEL(0x001E1246, 0x001E1040)   
#define id_n_max_lgrd_at__gear      VSEL(0x001E1252, 0x001E104C)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam           VSEL(0x001E0551, 0x001E0370)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam           VSEL(0x001E0581, 0x001E03A0)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam           VSEL(0x001E0499, 0x001E02B8)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam           VSEL(0x001E04C9, 0x001E02E8)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp           VSEL(0x001D2B6C, 0x001D2A19)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco           VSEL(0x001D3C97, 0x001D3ABC)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco           VSEL(0x001D3C9B, 0x001D3AC0)   /* map_sched_rr */
#define ip_n_min_puc__tco           VSEL(0x001D3CA7, 0x001D3ACC)   /* map_sched_rr */
#define ip_n_max_inf__tco           VSEL(0x001D3C92, 0x001D3AB7)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco           VSEL(0x001D3CB3, 0x001D3AD8)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron           VSEL(0x001D2812, 0x001D26BF)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia           VSEL(0x001D2C27, 0x001D2AD4)   /* map_sched_rr */
#define ip_igab_adc__tco           VSEL(0x001D3826, 0x001D37E1)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf           VSEL(0x001D2F21, 0x001D2F30)   /* iga_base */
#define ip_iga_maf_n_is__n__maf           VSEL(0x001D2F11, 0x001D2F20)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf           VSEL(0x001D2F61, 0x001D2F70)   /* iga_base */
#define ip_iga_tco_st__tco           VSEL(0x001D36BE, 0x001D36C1)   /* map_sched_rr */
#define ip_iga_fac_is__tco           VSEL(0x001D2E33, 0x001D2E42)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco           VSEL(0x001D3854, 0x001D380F)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st           VSEL(0x001D2673, 0x001D2520)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st           VSEL(0x001D26F3, 0x001D25A0)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st           VSEL(0x001D26B3, 0x001D2560)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st           VSEL(0x001D2733, 0x001D25E0)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st           VSEL(0x001D2866, 0x001D2713)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st           VSEL(0x001D2A98, 0x001D2945)   /* map_sched_rr */
#define ip_tmag__toil__tco           VSEL(0x001E0FC6, 0x001E0D6E)   /* map_sched_rr */
#define ip_fac_lam_pu__tco           VSEL(0x001D2A6B, 0x001D2918)   /* map_sched_rr */
#define ip_maf_tco_cor__tco           VSEL(0x001D3AE6, 0x001D3A5B)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco           VSEL(0x001D2C19, 0x001D2AC6)   /* map_sched_rr */
#define id_t_tco_min__tco_st           VSEL(0x001D1E6F, 0x001D1DA3)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco           VSEL(0x001D2A5B, 0x001D2908)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia           VSEL(0x001D39D2, 0x001D3947)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco           VSEL(0x001D2BB5, 0x001D2A62)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia           VSEL(0x001D2C4B, 0x001D2AF8)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron           VSEL(0x001D2C5B, 0x001D2B08)   /* map_sched_rr */
#define ip_iga_tco_is__tco           VSEL(0x001D36B8, 0x001D36BB)   /* map_sched_rr */
#define id_fac_knks_thd__tia           VSEL(0x001D1946, 0x001D16FA)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco           VSEL(0x001D2C05, 0x001D2AB2)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco           VSEL(0x001E0D36, 0x001E0AEE)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo           VSEL(0x001E0D3E, 0x001E0AF6)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo           VSEL(0x001E0F26, 0x001E0CCE)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo           VSEL(0x001E0F1E, 0x001E0CC6)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo           VSEL(0x001E0F2E, 0x001E0CD6)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco           VSEL(0x001D2C21, 0x001D2ACE)   /* map_sched_rr */
#define ip_ti_tco_ch__tco           VSEL(0x001E0D8E, 0x001E0B46)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco           VSEL(0x001E0D96, 0x001E0B4E)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr           VSEL(0x001E0E9E, 0x001E0C56)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr           VSEL(0x001E0EBE, 0x001E0C76)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down           VSEL(0x001E1F80, 0x001E1C72)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up           VSEL(0x001E2000, 0x001E1CF2)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf           VSEL(0x001E2A0C, 0x001E2692)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh         VSEL(0x001E20B4, 0x001E1DA6)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh         VSEL(0x001E20F0, 0x001E1DE2)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor           VSEL(0x001E291C, 0x001E25A2)   /* cp_lam_cor */
#define ip_dist_min__tco_st           VSEL(0x001E1E68, 0x001E1B5A)   /* dist_min_calc */
#define ip_isapwm_at__tco           VSEL(0x001E244C, 0x001E20FA)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia           VSEL(0x001E283C, 0x001E24E2)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo           VSEL(0x001E285C, 0x001E2502)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb         VSEL(0x001D28AC, 0x001D2759)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps         VSEL(0x001E2530, 0x001E21DE)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil           VSEL(0x001E2850, 0x001E24F6)   /* map_sched_rr */
#define ip_isapwm__tco           VSEL(0x001E22E0, 0x001E1FCA)   /* map_sched_rr */
#define ip_isapwm_acin__tco           VSEL(0x001E235C, 0x001E2046)   /* map_sched_rr */
#define ip_isapwm_dri__tco           VSEL(0x001E2540, 0x001E21EE)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco           VSEL(0x001E254C, 0x001E21FA)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco           VSEL(0x001E155E, 0x001E12A8)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco           VSEL(0x001E25C0, 0x001E226E)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco           VSEL(0x001E25CC, 0x001E227A)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia           VSEL(0x001E2844, 0x001E24EA)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av           VSEL(0x001D2C6B, 0x001D2B18)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm           VSEL(0x001F28CC, 0x001F1B80)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm           VSEL(0x001F28C4, 0x001F1B78)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco           VSEL(0x001D2A92, 0x001D293F)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco           VSEL(0x001E25EC, 0x001E2292)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco           VSEL(0x001E1F10, 0x001E1C02)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco           VSEL(0x001E1F68, 0x001E1C5A)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco           VSEL(0x001E1F04, 0x001E1BF6)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco           VSEL(0x001E1F74, 0x001E1C66)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco           VSEL(0x001E3638, 0x001E30E0)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco           VSEL(0x001E1552, 0x001E129C)   /* map_sched_rr */
#define ip_n_sp_is__tco           VSEL(0x001E3674, 0x001E30EC)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil           VSEL(0x001E026D, 0x001E0098)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil           VSEL(0x001E028D, 0x001E00B8)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil           VSEL(0x001E0285, 0x001E00B0)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil           VSEL(0x001E0265, 0x001E0090)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int           VSEL(0x001E2D12, 0x001E2998)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf           VSEL(0x001E3ED4, 0x001E361C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf           VSEL(0x001E3EDC, 0x001E3624)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf           VSEL(0x001F0100, 0x001E372C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf           VSEL(0x001F0108, 0x001E3734)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf           VSEL(0x001E3DD4, 0x001E351C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf           VSEL(0x001E3E54, 0x001E359C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf           VSEL(0x001F0000, 0x001E362C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf           VSEL(0x001F0080, 0x001E36AC)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh           VSEL(0x001E2A3E, 0x001E26C4)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st           VSEL(0x001D1E23, 0x001D1D57)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac           VSEL(0x001E06EA, 0x001E0509)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add           VSEL(0x001E06D1, 0x001E04F0)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs           VSEL(0x001F2B74, 0x001F1E28)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco           VSEL(0x001E14DE, 0x001E1228)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco         VSEL(0x001D28A6, 0x001D2753)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si         VSEL(0x001D3842, 0x001D37FD)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco           VSEL(0x001F164C, 0x001F0AE0)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco           VSEL(0x001F1634, 0x001F0AC8)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco           VSEL(0x001F163C, 0x001F0AD0)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast         VSEL(0x001F1434, 0x001F08C8)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast         VSEL(0x001F14B4, 0x001F0948)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast         VSEL(0x001F1534, 0x001F09C8)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast         VSEL(0x001F15B4, 0x001F0A48)   /* map_sched_rr */
#define ip_fac_thd_er__tco            VSEL(0x001E2294, 0x001E1F86)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n          VSEL(0x001D2ED9, 0x001D2EE8)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n          VSEL(0x001D2EDD, 0x001D2EEC)   /* iga_puc_limit */
#define ip_iga_max_puc__n            VSEL(0x001D2F85, 0x001D2F94)   /* iga_puc_limit */
#define ip_iga_min_puc__n            VSEL(0x001D2FC9, 0x001D2FD8)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco          VSEL(0x001E148E, 0x001E1220)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat          VSEL(0x001E3CAC, 0x001E33F4)   /* iga_puc_deacc */
#define ip_nl_sp__n            VSEL(0x001D3CBB, 0x001D3AE0)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo            VSEL(0x001E3690, 0x001E3108)   /* vo_cor_calc */
#define id_crlc_maf_diag__n            VSEL(0x001D18D2, 0x001D1686)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast          VSEL(0x001D35F8, 0x001D35FB)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast          VSEL(0x001D3678, 0x001D367B)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast            VSEL(0x001D3638, 0x001D363B)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast            VSEL(0x001D27CE, 0x001D267B)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st          VSEL(0x001E1372, 0x001E116C)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr          VSEL(0x001E3CB4, 0x001E33FC)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st          VSEL(0x001E1382, 0x001E117C)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr          VSEL(0x001F0310, 0x001E393C)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st          VSEL(0x001E1362, 0x001E115C)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr          VSEL(0x001E3C22, 0x001E336A)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct            VSEL(0x001F0350, 0x001E397C)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct            VSEL(0x001F0390, 0x001E39BC)   /* sa_diag */
#define ip_tipr_cst__tco            VSEL(0x001F1E64, 0x001F12F8)   /* tipr_calc */
#define ip_eoi_tipr__tco            VSEL(0x001D266B, 0x001D2518)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf        VSEL(0x001E03F1, 0x001E021C)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf        VSEL(0x001E0431, 0x001E025C)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor          VSEL(0x001E187C, 0x001E15B6)   /* util_maf_corr_div_map */
#define ldpm_gear_2          0x001D00D8                     /* warmup_enrich */
#define id_deacc_n__n          VSEL(0x001D18EA, 0x001D169E)   /* iga_puc_limit */
#define ldpm_maf_5          VSEL(0x001D0094, 0x001D008D)   /* knk_ron_ad */
#define TB_f42B2C_1        0x001E0481                     /* tco_plaus_diag */
#define TB_f42B2C_2        0x001E0487                     /* tco_plaus_diag */
#define ip_tco_sub_inc__maf_kgh        VSEL(0x001E048D, 0x001E02AC)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon          VSEL(0x001F2D34, 0x001F1FE8)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st          VSEL(0x001D2BC5, 0x001D2A72)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini    VSEL(0x001D0884, 0x001D07EB)   
#define ldpm_tco_14    VSEL(0x001D097D, 0x001D08C0)   
#define ldp_tco__temp_sub_ecf_ini   VSEL(0x001D087D, 0x001D07E4)   
#define ldpm_tco_st_10    VSEL(0x001D0986, 0x001D08C9)   
#define ip_ti_tco_wup__tco__tco_st     VSEL(0x001E0EDE, 0x001E0C96)   
#define ip_ti_tco_wup_is__tco__tco_st     VSEL(0x001E0EF6, 0x001E0CAE)   
#define ip_temp_sub_ecf_ini__tco__tam     VSEL(0x001E0639, 0x001E0458)   
#define id_ecfpwm_igk_off__temp_cat     VSEL(0x001D18F4, 0x001D16A8)   
#define id_n_hys_min_puc__vs__gear     VSEL(0x001D1CFC, 0x001D1C30)   
#define id_n_hys_min_puc_dri__vs__gear VSEL(0x001D1D14, 0x001D1C48)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st     VSEL(0x001D1C9C, 0x001D1BD0)   
#define id_t_max_ls__tco_st     VSEL(0x001D1E5D, 0x001D1D91)   
#define ldp_f3BD0C            VSEL(0x001D08D6, 0x001D083D)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define TB_f3BD0C             VSEL(0x001F13A4, 0x001F0838)   /* opstate_amb_press_corr curve read into v_41172 */
#define TB_f317D8_1           VSEL(0x001D0209, 0x001D01F6)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2           VSEL(0x001F28CC, 0x001F1B80)   /* isa_adapt_limit_diag curve, the v_408C2 limit */
#define TB_f317D8_3           VSEL(0x001F28C4, 0x001F1B78)   /* isa_adapt_limit_diag curve, the v_408C4 limit */
#define TB_f31C86_1           VSEL(0x001D05A9, 0x001D054D)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2           VSEL(0x001D383E, 0x001D37F9)   /* isa_pwm_ctrl_update curve read into v_4088A */
#define TB_f31C86_3           VSEL(0x001D1122, 0x001D101E)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4           VSEL(0x001E261C, 0x001E22C2)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5           VSEL(0x001E262C, 0x001E22D2)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6           VSEL(0x001D1134, 0x001D1030)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7           VSEL(0x001D3848, 0x001D3803)   /* isa_pwm_ctrl_update curve read into v_40890 */
#define TB_f16C0A_1           VSEL(0x001D0620, 0x001D05BF)   /* teg_model_update axis over tco */
#define TB_f16C0A_2           VSEL(0x001E2A4E, 0x001E26D4)   /* teg_model_update curve, the x_E13E upper limit */
#define TB_f16C0A_3           VSEL(0x001E2A5E, 0x001E26E4)   /* teg_model_update curve, the x_E13E lower limit */
#define TB_f1201A_1           VSEL(0x001D0A85, 0x001D09B2)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2           VSEL(0x001F2264, 0x001F16F8)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1           VSEL(0x001D01BD, 0x001D01AA)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2           VSEL(0x001D01CA, 0x001D01B7)   /* eng_thermal_rpm_limit map axis over x_E334 >> 8 */
#define TB_f293DC_3           VSEL(0x001D1ED7, 0x001D1E0B)   /* eng_thermal_rpm_limit map read into v_40184 (cfg_can_egs_present set) */
#define TB_f293DC_4           VSEL(0x001D1E8F, 0x001D1DC3)   /* eng_thermal_rpm_limit map read into v_40184 */
#define TB_f293DC_5           VSEL(0x001D0047, 0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1           VSEL(0x001D171A, 0x001D14CE)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2           VSEL(0x001D08B5, 0x001D081C)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3           VSEL(0x001F1244, 0x001F06D8)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6           VSEL(0x001D0050, 0x001D0050)   /* eng_thermal_rpm_limit map axis over v_40184 */
#define TB_f293DC_7           VSEL(0x001D18FA, 0x001D16AE)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8           VSEL(0x001D030B, 0x001D02D1)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9           VSEL(0x001D2637, 0x001D24E4)   /* eng_thermal_rpm_limit curve read into v_40182 */
#define TB_f293DC_10          VSEL(0x001D262F, 0x001D24DC)   /* eng_thermal_rpm_limit curve added to v_407EE */
#define TB_f52E70_1           VSEL(0x001F2BC2, 0x001F1E76)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_2           VSEL(0x001F2BCB, 0x001F1E7F)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_3           VSEL(0x001F2CB4, 0x001F1F68)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_4           VSEL(0x001F2B9F, 0x001F1E53)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_5           VSEL(0x001F2C6C, 0x001F1F20)   /* mon_l2_fd0a_10_check curve (divisor scale) */
#define TB_f52E70_6           VSEL(0x001F2BD4, 0x001F1E88)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_7           VSEL(0x001F2BDD, 0x001F1E91)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_8           VSEL(0x001F2CF4, 0x001F1FA8)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_9           VSEL(0x001F2C56, 0x001F1F0A)   /* mon_l2_fd0a_10_check axis over idle_tq_reserve */
#define TB_f52E70_10          VSEL(0x001F2C68, 0x001F1F1C)   /* mon_l2_fd0a_10_check curve (read twice) */
#define TB_f52E70_11          VSEL(0x001F2BB8, 0x001F1E6C)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_12          VSEL(0x001F2E0A, 0x001F20BE)   /* mon_l2_fd0a_10_check curve (muldiv factor) */
#define TB_f52E70_13          VSEL(0x001F2BBF, 0x001F1E73)   /* mon_l2_fd0a_10_check axis over the high byte */
#define TB_f52E70_14          VSEL(0x001F2CB2, 0x001F1F66)   /* mon_l2_fd0a_10_check curve (subtracted from the high byte) */
#define TB_f523AE_1           VSEL(0x001F2BA6, 0x001F1E5A)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_2           VSEL(0x001F2BAF, 0x001F1E63)   /* mon_l2_ign_tq_limit axis over v_40059 */
#define TB_f523AE_3           VSEL(0x001F2C72, 0x001F1F26)   /* mon_l2_ign_tq_limit map */
#define TB_f523AE_4           VSEL(0x001F2B96, 0x001F1E4A)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define TB_f523AE_5           VSEL(0x001F2C60, 0x001F1F14)   /* mon_l2_ign_tq_limit curve */
#define TB_f523AE_6           VSEL(0x001F2C3F, 0x001F1EF3)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_7           VSEL(0x001F2C50, 0x001F1F04)   /* mon_l2_ign_tq_limit axis over v_40059 */
#define TB_f523AE_8           VSEL(0x001F2DCA, 0x001F207E)   /* mon_l2_ign_tq_limit map, the factor */
#define TB_f52518_1           VSEL(0x001F2C35, 0x001F1EE9)   /* mon_l2_fd08_9_check axis over mon_l2_rpm_cmp */
#define TB_f52518_2           VSEL(0x001F2C3A, 0x001F1EEE)   /* mon_l2_fd08_9_check axis over v_406AD */
#define TB_f52518_3           VSEL(0x001F2DBA, 0x001F206E)   /* mon_l2_fd08_9_check map, the threshold v_40016 */
#define TB_f53A3A_1           VSEL(0x001F2C11, 0x001F1EC5)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_2           VSEL(0x001F2C1A, 0x001F1ECE)   /* mon_l2_load_limit_step axis over the larger of v_4004C / v_4007D */
#define TB_f53A3A_3           VSEL(0x001F2D7A, 0x001F202E)   /* mon_l2_load_limit_step first map */
#define TB_f53A3A_4           VSEL(0x001F2BED, 0x001F1EA1)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_5           VSEL(0x001F2BF6, 0x001F1EAA)   /* mon_l2_load_limit_step axis over v_4000F */
#define TB_f53A3A_6           VSEL(0x001F2D3A, 0x001F1FEE)   /* mon_l2_load_limit_step second map */
#define TB_f5BE52_1           VSEL(0x001D38F4, 0x001D38AF)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2           VSEL(0x001D38F0, 0x001D38AB)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3           VSEL(0x001D3938, 0x001D38F3)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1           VSEL(0x001D06B4, 0x001D064A)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2           VSEL(0x001D3AEE, 0x001D3A63)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3           VSEL(0x001D3AF4, 0x001D3A69)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4           VSEL(0x001D397C, 0x001D3937)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1           VSEL(0x001D38B0, 0x001D386B)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1           VSEL(0x001D0651, 0x001D05E7)   /* lam_bank_trim_clamp_step axis over v_4007F */
#define TB_f5A376_2           VSEL(0x001E2D06, 0x001E298C)   /* lam_bank_trim_clamp_step curve: x_E33A at or above it */
#define TB_f5A376_3           VSEL(0x001E2CFA, 0x001E2980)   /* lam_bank_trim_clamp_step curve: x_E33A at or below it */
#define TB_f5BFEA_2           VSEL(0x001D3870, 0x001D382B)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3           VSEL(0x001D38F8, 0x001D38B3)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4           VSEL(0x001D393C, 0x001D38F7)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1           VSEL(0x001D04B7, 0x001D0473)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2           VSEL(0x001D2E01, 0x001D2E16)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3           VSEL(0x001D0493, 0x001D044F)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4           VSEL(0x001D049C, 0x001D0458)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5           VSEL(0x001D2D41, 0x001D2D56)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6           VSEL(0x001D2DC1, 0x001D2DD6)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1           VSEL(0x001D07C7, 0x001D072E)   /* iga_overrun_and_phase_ctrl axis over v_40450 */
#define TB_f5DD0E_2           VSEL(0x001E3CA2, 0x001E33EA)   /* iga_overrun_and_phase_ctrl curve, compared with x_E29E */
#define TB_f297F6_1           VSEL(0x001D079E, 0x001D0705)   /* opstate_fan_or_aux_req axis over v_4007F */
#define TB_f297F6_2           VSEL(0x001E0000, 0x001D3C59)   /* opstate_fan_or_aux_req curve into v_40185, b_FD9C_0 set, v_401AE 2 */
#define TB_f297F6_3           VSEL(0x001E0005, 0x001D3C5E)   /* ... v_401AE 3 */
#define TB_f297F6_4           VSEL(0x001E000A, 0x001D3C63)   /* ... v_401AE 4 */
#define TB_f297F6_5           VSEL(0x001E000F, 0x001D3C68)   /* ... v_401AE 5 and 6 */
#define TB_f297F6_6           VSEL(0x001D3E5B, 0x001D3C54)   /* ... other v_401AE */
#define TB_f297F6_7           VSEL(0x001E0019, 0x001D3C72)   /* opstate_fan_or_aux_req curve into v_40185, b_FD9C_0 clear, v_401AC 2 */
#define TB_f297F6_8           VSEL(0x001E001E, 0x001D3C77)   /* ... v_401AC 3 */
#define TB_f297F6_9           VSEL(0x001E0023, 0x001D3C7C)   /* ... v_401AC 4 */
#define TB_f297F6_10          VSEL(0x001E0028, 0x001D3C81)   /* ... v_401AC 5 */
#define TB_f297F6_11          VSEL(0x001E0014, 0x001D3C6D)   /* ... other v_401AC */
#define TB_f3A296_1           VSEL(0x001D00EC, 0x001D00EC)   /* opstate_rpm_window_fsm axis over v_4007F */
#define TB_f3A296_2           VSEL(0x001D1D37, 0x001D1C6B)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1           VSEL(0x001D074D, 0x001D06A6)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2           VSEL(0x001E3680, 0x001E30F8)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3           VSEL(0x001D0B8E, 0x001D0AEA)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4           VSEL(0x001D1D8F, 0x001D1CC3)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5           VSEL(0x001D0BA0, 0x001D0AFC)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6           VSEL(0x001D0BB2, 0x001D0B0E)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7           VSEL(0x001D1F61, 0x001D1E8B)   /* disa_flap_ctrl_update map: nonzero sets b_FDCE_13 */
#define TB_f2FED6_8           VSEL(0x001D1F59, 0x001D1E83)   /* disa_flap_ctrl_update curve: nonzero sets b_FDCE_13 */
#define TB_f1A8BA_1           VSEL(0x001D0632, 0x001D05C8)   /* tps_dual_ch_plaus_diag axis over v_4007F */
#define TB_f1A8BA_2           VSEL(0x001D1204, 0x001D10CC)   /* tps_dual_ch_plaus_diag axis over x_u16_E156 / x_u16_E158 (times 4) */
#define TB_f1A8BA_3           VSEL(0x001E2AEE, 0x001E2774)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_1            0x001D0123                  /* sa_diag_flow_fsm */
#define TB_f13876_2            0x001D012C                  /* sa_diag_flow_fsm */
#define TB_f13876_3            VSEL(0x001D1DDF, 0x001D1D13) /* sa_diag_flow_fsm */
#define TB_f13876_4            VSEL(0x001D1D9F, 0x001D1CD3) /* sa_diag_flow_fsm */
#define TB_f5CD9E_1           VSEL(0x001D15A6, 0x001D1368)   /* f_5CD9E axis over x_E324 */
#define TB_f5CD9E_2           VSEL(0x001E3DB4, 0x001E34FC)   /* f_5CD9E curve (b_FD3E_7 / b_FD3E_8) */
#define TB_f5CD9E_3           VSEL(0x001E3DC4, 0x001E350C)   /* f_5CD9E curve (b_FD3E_9, 11 / 12, 10) */
#define TB_f5CD9E_4           VSEL(0x001E3D74, 0x001E34BC)   /* f_5CD9E curve (b_FD3E_5 / b_FD3E_6) */
#define TB_f5CD9E_5           VSEL(0x001D0E20, 0x001D0D52)   /* f_5CD9E map axis over x_E0E4 */
#define TB_f5CD9E_6           VSEL(0x001D03B6, 0x001D037C)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7           VSEL(0x001E2180, 0x001E1E72)   /* f_5CD9E map read */
#define TB_f1EC24_1           VSEL(0x001D082A, 0x001D0798)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2           VSEL(0x001D163E, 0x001D13F2)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3           VSEL(0x001E0371, 0x001E019C)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4           VSEL(0x001E03B1, 0x001E01DC)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1           VSEL(0x001D00F8, 0x001D00F8)   /* lam_cat_osc_thresh_calc axis over v_4007F */
#define TB_f1EEBE_2           VSEL(0x001D00FF, 0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3           VSEL(0x001E127A, 0x001E1074)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4           VSEL(0x001E12C2, 0x001E10BC)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5           VSEL(0x001D1390, 0x001D11DA)   /* lam_cat_osc_thresh_calc axis over high word of m_40D68 */
#define TB_f1EEBE_6           VSEL(0x001D3CCF, 0x001D3AF4)   /* lam_cat_osc_thresh_calc curve, divisor for m_40D64 */
#endif
