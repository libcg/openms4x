/* cal.h - MS430037 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430037_CAL_H
#define VER_430037_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D1404)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco                                      (0x001E029C)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1                                            (0x001D05A4)
#define ldp_v_tia__tia                                         (0x001D08CD)   /* axis of v_tia */
#define ldpm_vb_1                                              (0x001D026A)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb                                 (0x001D036E)
#define ldp_vb__ivvthpwm                                       (0x001D05AB)
#define ldpm_n_32_12                                           (0x001D0438)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is                                    (0x001D04C5)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is                            (0x001D04CF)   /* iga_base */
#define ldpm_n_32_7                                            (0x001D0245)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp                               (0x001D05B0)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define AX_v_408A6                                             (0x001D1292)   /* idle_torque_reserve_calc */
#define TB_v_408C6                                             (0x001E31D8)   /* idle_torque_reserve_calc */
#define AX_v_41008                                             (0x001D0DF0)   /* idle_torque_reserve_calc */
#define AX_v_40080                                             (0x001D0390)   /* idle_torque_reserve_calc */
#define TB_v_401EC                                             (0x001D2989)   /* idle_torque_reserve_calc: map over pvs_cor_rpl x v_40080 */
#define AX_v_4086E                                             (0x001D0DD0)   /* idle_torque_reserve_calc */
#define TB_x_E2F6                                              (0x001D2985)   /* idle_torque_reserve_calc */
#define ldpm_n_32_1                                            (0x001D0798)   /* vls_diag */
#define ldpm_tam_dew_1                                         (0x001D07AF)   /* teg_dew_model */
#define ldp_n_dif_spi__isapwm_n_sp_add_s                       (0x001D0559)   /* map_sched_rr */
#define ldpm_maf_add_cor_1                                     (0x001D025D)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr                               (0x001D0A4C)   /* rough_road_detect */
#define ldp_toil__tmag                                         (0x001D08DE)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron                              (0x001D0409)   /* map_sched_rr */
#define ldpm_toil_2                                            (0x001D02B6)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra                                   (0x001D0342)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco                                   (0x001D03F8)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag                                  (0x001D0372)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max                              (0x001D03AA)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is                                (0x001D0404)   /* map_sched_rr */
#define ldp_tia__isapwm_tia_add                                (0x001D0583)   /* map_sched_rr */
#define ldpm_tia_1                                             (0x001D0588)   /* map_sched_rr */
#define ldpm_tco_17                                            (0x001D0303)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8                                             (0x001D0491)   /* map_sched_rr */
#define ldp_tco__n_max_inf                                     (0x001D0692)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2                                (0x001D069D)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco                                   (0x001D03F1)   /* map_sched_rr */
#define ldp_tco__tmag                                          (0x001D08E9)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu                                    (0x001D0385)   /* map_sched_rr */
#define ldpm_tco_10                                            (0x001D0641)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag                        (0x001D03E5)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag                                  (0x001D0377)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max                              (0x001D03AF)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is                                (0x001D03FF)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi                                   (0x001D03B9)   /* map_sched_rr */
#define ldpm_tco_16                                            (0x001D0596)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var                                (0x001D03EE)   /* map_sched_rr */
#define ldpm_tco_7                                             (0x001D0877)   /* map_sched_rr */
#define ldpm_tco_1                                             (0x001D0889)   /* map_sched_rr */
#define ldpm_tco_4                                             (0x001D01EF)   /* map_sched_rr */
#define ldpm_tco_9                                             (0x001D082E)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa                                (0x001D019A)   /* sa_diag */
#define ldpm_tco_18                                            (0x001D0892)   /* map_sched_rr */
#define ldp_tco__thd_er                                        (0x001D03CB)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc                               (0x001D0195)   /* iga_puc_deacc */
#define ldpm_tco_19                                            (0x001D04F6)   /* iga_tco_ch */
#define ldpm_tco_6                                             (0x001D0330)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add                              (0x001D058F)   /* map_sched_rr */
#define ldpm_tco_st_9                                          (0x001D02E3)   /* teg_dew_model */
#define ldp_tco_st__dist                                       (0x001D02A4)   /* dist_min_calc */
#define ldpm_tco_st_4                                          (0x001D030C)   /* map_sched_rr, t_dly_tco_calc */
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0C72)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0C84)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D1464)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D039D)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D0FF8)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D155A)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D1078)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D11C8)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D10EE)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0E0A)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D14D8)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D14F6)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D1094)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0D52)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0EA0)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0E42)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1528)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D153A)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D0F94)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0CF2)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D0734)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0E38)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D0347)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D1426)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0CE0)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D04CA)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D04D6)   /* iga_base */
#define ldpm_maf_13                                            (0x001D13F2)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D05B6)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D0496)   /* iga_base */
#define ldpm_maf_20                                            (0x001D05BC)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D037C)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D01F6)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F1E9A)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D1430)
#define ip_teg__v_teg                                          (0x001E3CDE)
#define ip_cps_vb_add__vb                                      (0x001E16A6)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D2785)
#define ip_tia__v_tia                                          (0x001E0D56)
#define ip_ti_add_dly__vb                                      (0x001E0572)
#define ldp_v_toil__toil                                       (0x001D08F4)
#define ip_toil__v_toil                                        (0x001E0DD2)
#define ldpm_tco_3                                             (0x001D02FA)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001D3D96)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D018C)
#define id_t_sav_on__tco_st                                    (0x001E1210)
#define ldp_tco__t_sap_on                                      (0x001D0183)
#define id_t_sap_on__tco_st                                    (0x001E1200)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001E3BB8)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001E3B78)
#define ldpm_tco_st_7                                          (0x001D075F)
#define ldpm_km_ctr_1                                          (0x001D0B38)
#define ldp_cppwm__cppwm_cps                                   (0x001D0B9A)
#define ip_cppwm_cps__cppwm                                    (0x001E12DC)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D11C2)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D068E)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D3ABA)
#define ip_n_max_diag__pvs_av                                  (0x001D3AB4)
#define ip_ivvthpwm__tmag__vb                                  (0x001D3813)
#define id_n_max_lgrd__gear                                    (0x001E1040)
#define id_n_max_lgrd_at__gear                                 (0x001E104C)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E0370)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E03A0)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E02B8)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E02E8)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D2A19)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3ABC)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3AC0)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3ACC)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D3AB7)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D3AD8)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D26BF)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2AD4)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D37E1)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2F30)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2F20)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2F70)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D36C1)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2E42)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D380F)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D2520)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D25A0)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D2560)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D25E0)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D2713)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2945)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0D6E)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D2918)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3A5B)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2AC6)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1DA3)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D2908)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D3947)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2A62)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2AF8)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2B08)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D36BB)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D16FA)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2AB2)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0AEE)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0AF6)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0CCE)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0CC6)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0CD6)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2ACE)   /* map_sched_rr */
#define ip_ti_tco_ch__tco                                      (0x001E0B46)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco                                   (0x001E0B4E)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr                           (0x001E0C56)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr                        (0x001E0C76)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down (0x001E1C72)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up     (0x001E1CF2)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf                              (0x001E2692)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh                                 (0x001E1DA6)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh                                 (0x001E1DE2)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor                                  (0x001E25A2)   /* cp_lam_cor */
#define ip_dist_min__tco_st                                    (0x001E1B5A)   /* dist_min_calc */
#define ip_isapwm_at__tco                                      (0x001E20FA)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia                                 (0x001E24E2)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo                              (0x001E2502)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb                                   (0x001D2759)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps                          (0x001E21DE)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil                               (0x001E24F6)   /* map_sched_rr */
#define ip_isapwm__tco                                         (0x001E1FCA)   /* map_sched_rr */
#define ip_isapwm_acin__tco                                    (0x001E2046)   /* map_sched_rr */
#define ip_isapwm_dri__tco                                     (0x001E21EE)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco                                (0x001E21FA)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco                                   (0x001E12A8)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco                            (0x001E226E)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco                            (0x001E227A)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia                                 (0x001E24EA)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av                                 (0x001D2B18)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F1B80)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F1B78)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D293F)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E2292)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1C02)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1C5A)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1BF6)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1C66)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E30E0)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E129C)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E30EC)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001E0098)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001E00B8)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001E00B0)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001E0090)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int                        (0x001E2998)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf                            (0x001E361C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf                            (0x001E3624)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf                            (0x001E372C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf                            (0x001E3734)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf                               (0x001E351C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf                               (0x001E359C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf                               (0x001E362C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf                               (0x001E36AC)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh                               (0x001E26C4)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st                                (0x001D1D57)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E0509)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E04F0)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F1E28)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E1228)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D2753)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D37FD)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F0AE0)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F0AC8)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F0AD0)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F08C8)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F0948)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F09C8)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F0A48)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E1F86)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2EE8)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2EEC)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2F94)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2FD8)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E1220)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E33F4)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3AE0)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E3108)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D1686)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D35FB)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D367B)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D363B)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D267B)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E116C)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E33FC)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E117C)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001E393C)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E115C)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E336A)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001E397C)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001E39BC)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F12F8)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D2518)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E021C)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E025C)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E15B6)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D169E)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D008D)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E02AC)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F1FE8)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2A72)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D07EB)
#define ldpm_tco_14                                            (0x001D08C0)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D07E4)
#define ldpm_tco_st_10                                         (0x001D08C9)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0C96)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0CAE)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E0458)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D16A8)
#define id_n_hys_min_puc__vs__gear                             (0x001D1C30)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1C48)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1BD0)
#define id_t_max_ls__tco_st                                    (0x001D1D91)
#define ldp_f3BD0C                                             (0x001D083D)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define TB_f3BD0C                                              (0x001F0838)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define TB_f317D8_1                                            (0x001D01F6)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2                                            (0x001F1B80)   /* isa_adapt_limit_diag curve, the tqi_min_isa_diag limit */
#define TB_f317D8_3                                            (0x001F1B78)   /* isa_adapt_limit_diag curve, the tqi_max_isa_diag limit */
#define TB_f31C86_1                                            (0x001D054D)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2                                            (0x001D37F9)   /* isa_pwm_ctrl_update curve read into isapwm_d_is */
#define TB_f31C86_3                                            (0x001D101E)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4                                            (0x001E22C2)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5                                            (0x001E22D2)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6                                            (0x001D1030)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7                                            (0x001D3803)   /* isa_pwm_ctrl_update curve read into isapwm_p_is */
#define TB_f16C0A_1                                            (0x001D05BF)   /* teg_model_update axis over tco */
#define TB_f16C0A_2                                            (0x001E26D4)   /* teg_model_update curve, the lamb_ch upper limit */
#define TB_f16C0A_3                                            (0x001E26E4)   /* teg_model_update curve, the lamb_ch lower limit */
#define TB_f1201A_1                                            (0x001D09B2)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2                                            (0x001F16F8)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1                                            (0x001D01AA)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2                                            (0x001D01B7)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define TB_f293DC_3                                            (0x001D1E0B)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define TB_f293DC_4                                            (0x001D1DC3)   /* eng_thermal_rpm_limit map read into tco_sp */
#define TB_f293DC_5                                            (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1                                            (0x001D14CE)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2                                            (0x001D081C)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3                                            (0x001F06D8)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6                                            (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define TB_f293DC_7                                            (0x001D16AE)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8                                            (0x001D02D1)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9                                            (0x001D24E4)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define TB_f293DC_10                                           (0x001D24DC)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define TB_f52E70_1                                            (0x001F1E76)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_2                                            (0x001F1E7F)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_3                                            (0x001F1F68)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_4                                            (0x001F1E53)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_5                                            (0x001F1F20)   /* mon_l2_fd0a_10_check curve (divisor scale) */
#define TB_f52E70_6                                            (0x001F1E88)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_7                                            (0x001F1E91)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_8                                            (0x001F1FA8)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_9                                            (0x001F1F0A)   /* mon_l2_fd0a_10_check axis over idle_tq_reserve */
#define TB_f52E70_10                                           (0x001F1F1C)   /* mon_l2_fd0a_10_check curve (read twice) */
#define TB_f52E70_11                                           (0x001F1E6C)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_12                                           (0x001F20BE)   /* mon_l2_fd0a_10_check curve (muldiv factor) */
#define TB_f52E70_13                                           (0x001F1E73)   /* mon_l2_fd0a_10_check axis over the high byte */
#define TB_f52E70_14                                           (0x001F1F66)   /* mon_l2_fd0a_10_check curve (subtracted from the high byte) */
#define TB_f523AE_1                                            (0x001F1E5A)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_2                                            (0x001F1E63)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_3                                            (0x001F1F26)   /* mon_l2_ign_tq_limit map */
#define TB_f523AE_4                                            (0x001F1E4A)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define TB_f523AE_5                                            (0x001F1F14)   /* mon_l2_ign_tq_limit curve */
#define TB_f523AE_6                                            (0x001F1EF3)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_7                                            (0x001F1F04)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_8                                            (0x001F207E)   /* mon_l2_ign_tq_limit map, the factor */
#define TB_f52518_1                                            (0x001F1EE9)   /* mon_l2_fd08_9_check axis over mon_l2_rpm_cmp */
#define TB_f52518_2                                            (0x001F1EEE)   /* mon_l2_fd08_9_check axis over v_406AD */
#define TB_f52518_3                                            (0x001F206E)   /* mon_l2_fd08_9_check map, the threshold tqi_dif_max_mon */
#define TB_f53A3A_1                                            (0x001F1EC5)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_2                                            (0x001F1ECE)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define TB_f53A3A_3                                            (0x001F202E)   /* mon_l2_load_limit_step first map */
#define TB_f53A3A_4                                            (0x001F1EA1)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_5                                            (0x001F1EAA)   /* mon_l2_load_limit_step axis over tco_mon */
#define TB_f53A3A_6                                            (0x001F1FEE)   /* mon_l2_load_limit_step second map */
#define TB_f5BE52_1                                            (0x001D38AF)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2                                            (0x001D38AB)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3                                            (0x001D38F3)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1                                            (0x001D064A)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2                                            (0x001D3A63)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3                                            (0x001D3A69)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4                                            (0x001D3937)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1                                            (0x001D386B)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1                                            (0x001D05E7)   /* lam_bank_trim_clamp_step axis over n_32 */
#define TB_f5A376_2                                            (0x001E298C)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define TB_f5A376_3                                            (0x001E2980)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define TB_f5BFEA_2                                            (0x001D382B)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3                                            (0x001D38B3)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4                                            (0x001D38F7)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1                                            (0x001D0473)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2                                            (0x001D2E16)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3                                            (0x001D044F)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4                                            (0x001D0458)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5                                            (0x001D2D56)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6                                            (0x001D2DD6)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1                                            (0x001D072E)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define TB_f5DD0E_2                                            (0x001E33EA)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define TB_f297F6_1                                            (0x001D0705)   /* opstate_fan_or_aux_req axis over n_32 */
#define TB_f297F6_2                                            (0x001D3C59)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define TB_f297F6_3                                            (0x001D3C5E)   /* ... gear_ef 3 */
#define TB_f297F6_4                                            (0x001D3C63)   /* ... gear_ef 4 */
#define TB_f297F6_5                                            (0x001D3C68)   /* ... gear_ef 5 and 6 */
#define TB_f297F6_6                                            (0x001D3C54)   /* ... other gear_ef */
#define TB_f297F6_7                                            (0x001D3C72)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define TB_f297F6_8                                            (0x001D3C77)   /* ... gear 3 */
#define TB_f297F6_9                                            (0x001D3C7C)   /* ... gear 4 */
#define TB_f297F6_10                                           (0x001D3C81)   /* ... gear 5 */
#define TB_f297F6_11                                           (0x001D3C6D)   /* ... other gear */
#define TB_f3A296_1                                            (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define TB_f3A296_2                                            (0x001D1C6B)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1                                            (0x001D06A6)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2                                            (0x001E30F8)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3                                            (0x001D0AEA)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4                                            (0x001D1CC3)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5                                            (0x001D0AFC)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6                                            (0x001D0B0E)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7                                            (0x001D1E8B)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define TB_f2FED6_8                                            (0x001D1E83)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define TB_f1A8BA_1                                            (0x001D05C8)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define TB_f1A8BA_2                                            (0x001D10CC)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define TB_f1A8BA_3                                            (0x001E2774)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_3                                            (0x001D1D13)   /* sa_diag_flow_fsm */
#define TB_f13876_4                                            (0x001D1CD3)   /* sa_diag_flow_fsm */
#define TB_f5CD9E_1                                            (0x001D1368)   /* f_5CD9E axis over maf_kgh */
#define TB_f5CD9E_2                                            (0x001E34FC)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define TB_f5CD9E_3                                            (0x001E350C)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define TB_f5CD9E_4                                            (0x001E34BC)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define TB_f5CD9E_5                                            (0x001D0D52)   /* f_5CD9E map axis over n_engine */
#define TB_f5CD9E_6                                            (0x001D037C)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7                                            (0x001E1E72)   /* f_5CD9E map read */
#define TB_f1EC24_1                                            (0x001D0798)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2                                            (0x001D13F2)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3                                            (0x001E019C)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4                                            (0x001E01DC)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1                                            (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define TB_f1EEBE_2                                            (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3                                            (0x001E1074)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4                                            (0x001E10BC)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5                                            (0x001D11DA)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define TB_f1EEBE_6                                            (0x001D3AF4)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define TB_f34C8C_1                                            (0x001D02AD)
#define TB_f34C8C_2                                            (0x001D02B6)
#define TB_f34C8C_3                                            (0x001D031B)
#define TB_f34C8C_4                                            (0x001D0739)
#define TB_f34C8C_5                                            (0x001D0742)
#define TB_f34C8C_6                                            (0x001D0905)
#define TB_f34C8C_7                                            (0x001E0DE8)
#define TB_f34C8C_8                                            (0x001E0DEC)
#define TB_f34C8C_9                                            (0x001D0092)
#define TB_f34C8C_10                                           (0x001D18CA)
#define TB_f34C8C_11                                           (0x001D05A4)

/* from ee_records.c */
#define TB_215D2_AX                                            (0x001D110A)
#define TB_215D2_C1                                            (0x001D3971)
#define TB_215D2_C2                                            (0x001D3977)
#define TB_215D2_C3                                            (0x001D39FD)
#define TB_215D2_C4                                            (0x001D3A03)

/* from fault_monitor.c */
#define TB_f369DA_0                                            (0x001D0438)   /* n_32 axis */
#define TB_f369DA_1                                            (0x001D3AE0)
#define TB_f369DA_2                                            (0x001D2B52)

/* from fuel.c */
#define TB_f441EC_0                                            (0x001D0F78)
#define TB_f441EC_1                                            (0x001D156C)
#define TB_f441EC_2                                            (0x001F0E30)
#define TB_f441EC_3                                            (0x001F0AE8)
#define TB_f441EC_4                                            (0x001D0AC8)
#define TB_f441EC_5                                            (0x001D157A)
#define TB_f441EC_6                                            (0x001F0E78)
#define TB_f441EC_7                                            (0x001F0B30)
#define TB_f441EC_8                                            (0x001F0FF8)
#define TB_f441EC_9                                            (0x001F0CB0)
#define TB_f441EC_10                                           (0x001D1332)
#define TB_f441EC_11                                           (0x001D3D22)
#define TB_f441EC_12                                           (0x001D3CAE)
#define TB_f441EC_13                                           (0x001D1340)
#define TB_f441EC_14                                           (0x001D1352)
#define TB_f441EC_15                                           (0x001D3D46)
#define TB_f441EC_16                                           (0x001D3CD2)
#define TB_f441EC_17                                           (0x001D01CC)
#define TB_f441EC_18                                           (0x001D1E53)
#define TB_f441EC_19                                           (0x001D1E5B)
#define TB_f441EC_20                                           (0x001D01C3)
#define TB_f441EC_21                                           (0x001E1250)
#define TB_f441EC_22                                           (0x001E1240)
#define TB_f1F0AE_1                                            (0x001D0681)
#define TB_f1F0AE_2                                            (0x001D3AA3)
#define TB_f1F0AE_3                                            (0x001D00C2)
#define TB_f1F0AE_4                                            (0x001D1C10)
#define TB_f1F0AE_5                                            (0x001D0040)
#define TB_f1F0AE_6                                            (0x001D3AA9)
#define TB_f1F0AE_7                                            (0x001D0688)
#define TB_f1F0AE_8                                            (0x001D3AAF)
#define TB_f1F0AE_9                                            (0x001D0696)
#define TB_f1F0AE_10                                           (0x001D3AD2)
#define TB_f1F0AE_11                                           (0x001D0552)
#define TB_f1F0AE_12                                           (0x001E2286)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D10BE)
#define ip_759C6                                               (0x001D393B)

/* from load_model.c */
#define F_1D_002C                                              (0x001D002CUL)
#define F_1D_06BB                                              (0x001D0651UL)
#define F_1D_1250                                              (0x001D1118UL)
#define F_1F_2B84                                              (0x001F1E38UL)
#define F_1F_2B8C                                              (0x001F1E40UL)
#define F_MAP1                                                 (0x001E29FCUL)
#define F_MAP2                                                 (0x001E2ABCUL)
#define F_MAP3                                                 (0x001E2B7CUL)
#define F_MAP4                                                 (0x001E2C3CUL)
#define F_MAP5                                                 (0x001E2CFCUL)
#define F_MAP6                                                 (0x001E2DBCUL)
#define F_MAP7                                                 (0x001E2E7CUL)
#define F_MAP8                                                 (0x001E2F3CUL)

/* from opstate.c */
#define TB_f2A3EC_1                                            (0x001D063A)
#define TB_f2A3EC_2                                            (0x001D3A55)
#define TB_f2A3EC_3                                            (0x001D0031)
#define TB_f2A3EC_4                                            (0x001D169E)
#define TB_f2A3EC_5                                            (0x001D0EA0)
#define TB_f2A3EC_6                                            (0x001D2F94)
#define TB_f2A3EC_7                                            (0x001D2EEC)
#define TB_f2A3EC_8                                            (0x001D2EE8)
#define TB_f2A3EC_9                                            (0x001D0086)
#define TB_f2A3EC_10                                           (0x001D1D97)
#define TB_f2A3EC_11                                           (0x001D1D9D)
#define TB_f2A3EC_12                                           (0x001E1034)
#define TB_f2A3EC_13                                           (0x001D0036)
#define TB_f2A3EC_14                                           (0x001D16A2)
#define TB_f2A3EC_15                                           (0x001D0217)
#define TB_f2A3EC_16                                           (0x001D0B38)
#define TB_f2A3EC_17                                           (0x001D1F0B)
#define TB_f2A3EC_18                                           (0x001D1EEB)
#define TB_f2A3EC_19                                           (0x001D2056)
#define TB_f2A3EC_20                                           (0x001D2016)
#define TB_f2A3EC_21                                           (0x001D1ECB)
#define TB_f2A3EC_22                                           (0x001D0161)
#define TB_f2A3EC_23                                           (0x001E33AA)
#define TB_f2A3EC_24                                           (0x001D02BF)
#define TB_f2A3EC_25                                           (0x001E1C0E)
#define TB_f2A3EC_26                                           (0x001E3088)
#define TB_f3D3AA_0                                            (0x001D0AC8)
#define TB_f3D3AA_1                                            (0x001D1CB3)
#define TB_f3D3AA_2                                            (0x001D1CA3)
#define TB_f3D3AA_5                                            (0x001D06FE)
#define TB_f3D3AA_6                                            (0x001D3C48)
#define TB_f3D3AA_7                                            (0x001D002C)
#define TB_f3D3AA_8                                            (0x001D1CCB)
#define TB_f3D3AA_9                                            (0x001D0071)
#define TB_f3D3AA_10                                           (0x001D1CCF)
#define TB_f3D3AA_11                                           (0x001D3C4E)

/* from scheduler.c */
#define TB_f58740_1                                            (0x001D034B)   /* vs axis (y) of TB_f58740_2 */
#define TB_f58740_2                                            (0x001D26CB)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define TB_f3E464_1                                            (0x001D10FCUL)
#define TB_f3E464_2                                            (0x001D3AC6UL)
#define TB_f3E464_3                                            (0x001E29B4UL)
#define TB_f3E464_4                                            (0x001D3A09UL)

/* from speed_limits.c */
#define TB_f58BE2_1                                            (0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2                                            (0x001D1C60)   /* automatic: curve into n_max */
#define TB_f58BE2_3                                            (0x001D1C6F)   /* automatic: curve into n_max_max */
#define TB_f58BE2_4                                            (0x001D1C7B)   /* manual: curve into n_max */
#define TB_f58BE2_5                                            (0x001D1C75)   /* manual: curve into n_max_max */
#define TB_f58BE2_6                                            (0x001D0A8E)   /* axis over v_4082A */
#define TB_f58BE2_7                                            (0x001D1724)   /* curve: detected gear */
#define TB_f58BE2_8                                            (0x001E1058)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9                                            (0x001E1064)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define CAL_1D083A                                             (0x001D07A1)
#define CAL_1D0841                                             (0x001D07A8)
#define CAL_1D16D4                                             (0x001D1488)
#define CAL_1D0C98                                             (0x001D0BCA)
#define CAL_1D0CAA                                             (0x001D0BDC)
#define CAL_1E05B1                                             (0x001E03D0)
#define CAL_1E05F1                                             (0x001E0410)
#define CAL_1D0CD8                                             (0x001D0C0A)
#define CAL_1E0549                                             (0x001E0368)
#define CAL_1E06B5                                             (0x001E04D4)
#define CAL_1D24A4                                             (0x001D2359)
#define CAL_1D24D8                                             (0x001D238D)
#define CAL_1D0C86                                             (0x001D0BB8)
#define CAL_1F0B8C                                             (0x001F0020)
#define CAL_1F0B9C                                             (0x001F0030)
#define CAL_1F0DAC                                             (0x001F0240)
#define CAL_1F0DBC                                             (0x001F0250)
#define CAL_1D085F                                             (0x001D07C6)
#define CAL_1D086C                                             (0x001D07D3)
#define CAL_1D088B                                             (0x001D07F2)
#define CAL_1D0B6C                                             (0x001D0AC8)
#define CAL_1D0C74                                             (0x001D0BA6)
#define CAL_1D0CBC                                             (0x001D0BEE)
#define CAL_1D2498                                             (0x001D234D)
#define CAL_1D249E                                             (0x001D2353)
#define CAL_1E04F9                                             (0x001E0318)
#define CAL_1E0501                                             (0x001E0320)
#define CAL_1E0509                                             (0x001E0328)
#define CAL_1E0665                                             (0x001E0484)
#define CAL_1E066D                                             (0x001E048C)
#define CAL_1E0675                                             (0x001E0494)
#define CAL_1E197C                                             (0x001E16B6)
#define CAL_1E199C                                             (0x001E16D6)
#define CAL_1E19BC                                             (0x001E16F6)
#define CAL_1E1A3C                                             (0x001E1776)
#define CAL_1E1AD8                                             (0x001E1812)
#define CAL_1E1B58                                             (0x001E1892)
#define CAL_1E1BD8                                             (0x001E1912)
#define CAL_1E1BF8                                             (0x001E1932)
#define CAL_1E1C18                                             (0x001E1952)
#define CAL_1E1C98                                             (0x001E19D2)
#define CAL_1E1D18                                             (0x001E1A52)
#define CAL_1E1D98                                             (0x001E1AD2)
#define CAL_1F0954                                             (0x001E3CFE)
#define CAL_1F099C                                             (0x001E3D46)
#define CAL_1F09E4                                             (0x001E3D8E)
#define CAL_1F0AA4                                             (0x001E3E4E)
#define CAL_1F0B04                                             (0x001E3EAE)
#define CAL_1F0B4C                                             (0x001E3EF6)
#define CAL_1F0B6C                                             (0x001F0000)
#define CAL_1F0BAC                                             (0x001F0040)
#define CAL_1F0C2C                                             (0x001F00C0)
#define CAL_1F0CAC                                             (0x001F0140)
#define CAL_1F0D0C                                             (0x001F01A0)
#define CAL_1F0D6C                                             (0x001F0200)
#define CAL_1F0D8C                                             (0x001F0220)
#define CAL_1F0DCC                                             (0x001F0260)
#define CAL_1F0E4C                                             (0x001F02E0)
#define CAL_1F0ECC                                             (0x001F0360)
#define CAL_1F0F2C                                             (0x001F03C0)
#define CAL_1F0F8C                                             (0x001F0420)
#define CAL_1F0FD4                                             (0x001F0468)
#define CAL_1F101C                                             (0x001F04B0)
#define CAL_1F10DC                                             (0x001F0570)
#define CAL_1F113C                                             (0x001F05D0)

/* from throttle_adapt.c */
#define TB_f1AF9A_1                                            (0x001D0565)   /* axis over n_32 */
#define TB_f1AF9A_2                                            (0x001D15C4)   /* axis over pvs */
#define TB_f1AF9A_3                                            (0x001F1790)   /* map, added to tps_sp_pvs_add_low_n */
#define TB_f1AF9A_4                                            (0x001D104A)   /* axis over pvs */
#define TB_f1AF9A_5                                            (0x001E22E2)   /* map, added to isapwm_pvs_add_low_n */
#define TB_f1AF9A_6                                            (0x001D0E42)   /* axis over tps_av_prj */
#define TB_f1AF9A_7                                            (0x001D2B18)   /* curve, the divisor */

/* from vanos.c */
#define CURVE_E4B8                                             0x001E3CBE

/* from vanos_main.c */
#define TB_f32C92_AXISIDX                                      (0x001D0036)
#define TB_f32C92_CURVEIDX                                     (0x001D1D5B)
#define TB_f32C92_AXVB                                         (0x001D036E)
#define TB_f32C92_FACVB                                        (0x001D2785)
#define TB_f32C92_AXTMAG                                       (0x001D05A4)
#define TB_f32C92_AXVB2                                        (0x001D05AB)
#define TB_f32C92_HPWM                                         (0x001D3813)
#define TB_f32C92_X1                                           (0x001D0B64)
#define TB_f32C92_Y1                                           (0x001D0B72)
#define TB_f32C92_M1A                                          (0x001D2221)
#define TB_f32C92_M1B                                          (0x001D2039)
#define TB_f32C92_M1C                                          (0x001D212D)
#define TB_f32C92_M1D                                          (0x001D1F45)
#define TB_f32C92_X2                                           (0x001D0B42)
#define TB_f32C92_C2A                                          (0x001D2211)
#define TB_f32C92_C2B                                          (0x001D2029)
#define TB_f32C92_C2C                                          (0x001D211D)
#define TB_f32C92_C2D                                          (0x001D1F35)
#define TB_f32C92_Y2                                           (0x001D0B80)
#define TB_f32C92_M3A                                          (0x001D2245)
#define TB_f32C92_M3B                                          (0x001D205D)
#define TB_f32C92_M3C                                          (0x001D2151)
#define TB_f32C92_M3D                                          (0x001D1F69)
#define TB_f32C92_AXN                                          (0x001D078D)
#define TB_f32C92_AXL                                          (0x001D0791)
#define TB_f32C92_MAP1                                         (0x001E017D)
#define TB_f32C92_MAP2                                         (0x001E0193)
#define TB_f32C92_MAP3                                         (0x001E018A)
#define TB_f32C92_MAP4                                         (0x001E0174)

/* promoted from the C sources */
#define CAL_1D01F7                                             (0x001D01E4)
#define CAL_1E153A                                             (0x001E1284)
#define CAL_1D01FB                                             (0x001D01E8)
#define CAL_1E1546                                             (0x001E1290)
#define CAL_1E1EF8                                             (0x001E1BEA)
#define CAL_1E1F5C                                             (0x001E1C4E)
#define CAL_1E3614                                             (0x001E30C8)
#define CAL_1D0470                                             (0x001D0431)
#define CAL_1E22C4                                             (0x001E1FAE)
#define CAL_1D185A                                             (0x001D160E)
#define CAL_1F2814                                             (0x001F1AC8)
#define CAL_1F2804                                             (0x001F1AB8)
#define CAL_1D186C                                             (0x001D1620)
#define CAL_1F2834                                             (0x001F1AE8)
#define CAL_1F2824                                             (0x001F1AD8)
#define CAL_1D1E1F_OFS                                         (0x1D53)
#define CAL_1D189A                                             (0x001D164E)
#define CAL_1E1161                                             (0x001E0EE4)
#define CAL_1D0900                                             (0x001D0867UL)
#define CAL_1E0E5E                                             (0x001E0C16UL)
#define CAL_1E0DDE                                             (0x001E0B96UL)
#define CAL_1E0D9E                                             (0x001E0B56UL)
#define CAL_1E0E1E                                             (0x001E0BD6UL)
#define CAL_1D0919                                             (0x001D0880UL)
#define CAL_1E0B39                                             (0x001E0958UL)
#define CAL_1E0BB9                                             (0x001E0998UL)
#define CAL_1E0C39                                             (0x001E0A18UL)
#define CAL_1E0BF9                                             (0x001E09D8UL)
#define CAL_1D067F                                             (0x001D0615)
#define CAL_1D0691                                             (0x001D0627)
#define CAL_1D3A4C                                             (0x001D39C1)
#define CAL_1D068A                                             (0x001D0620)
#define CAL_1D3A10                                             (0x001D3985)
#define CAL_1D195C                                             (0x001D1710UL)
#define CAL_1D194C                                             (0x001D1700UL)
#define CAL_1E1540                                             (0x001E128A)
#define CAL_1D0600                                             (0x001D059F)
#define CAL_1D118E                                             (0x001D108A)
#define CAL_1E28DC                                             (0x001E2582)
#define CAL_1D05D8                                             (0x001D0577)
#define CAL_1E277C                                             (0x001E2422)
#define CAL_1E2784                                             (0x001E242A)
#define CAL_1D05C1                                             (0x001D0560)
#define CAL_1D1118                                             (0x001D1014)
#define CAL_1E25FC                                             (0x001E22A2)
#define CAL_1D0594                                             (0x001D0538)
#define CAL_1D10E4                                             (0x001D0FE0)
#define CAL_1E2458                                             (0x001E2106)
#define CAL_1E2558                                             (0x001E2206)
#define CAL_1D059D                                             (0x001D0541)
#define CAL_1E24C8                                             (0x001E2176)
#define CAL_1E24B8                                             (0x001E2166)
#define CAL_1D0EF2                                             (0x001D0E24)
#define CAL_1E2278                                             (0x001E1F6A)
#define CAL_1D0573                                             (0x001D051C)
#define CAL_1D10B0                                             (0x001D0FBA)
#define CAL_1E230C                                             (0x001E1FF6)
#define CAL_1D0217                                             (0x001D0200)
#define CAL_1E233C                                             (0x001E2026)
#define CAL_1D04C7                                             (0x001D0483)
#define CAL_1D2E1F                                             (0x001D2E1F)
#define CAL_1E362C                                             (0x001E362C)
#define CAL_1D2E19                                             (0x001D2E19)
#define CAL_1E3620                                             (0x001E3620)
#define CAL_1E1206                                             (0x001E1000)
#define CAL_1E1276                                             (0x001E1070)
#define CAL_1D107C                                             (0x001D0F86)
#define CAL_1D3470                                             (0x001D3473)
#define CAL_1D35D4                                             (0x001D35D7)
#define CAL_1D101A                                             (0x001D0F24)
#define CAL_1D1044                                             (0x001D0F4E)
#define CAL_1D3315                                             (0x001D3318)
#define CAL_1D31D5                                             (0x001D31D8)
#define CAL_1D3494                                             (0x001D3497)
#define CAL_1D069F                                             (0x001D0635)
#define CAL_1D3AC0                                             (0x001D3A35)
#define CAL_1D3AA0                                             (0x001D3A15)
#define CAL_1E11F9                                             (0x001E0FF3)
#define CAL_1E11FF                                             (0x001E0FF9)
#define CAL_1D2E81                                             (0x001D2E90)
#define CAL_1D2E41                                             (0x001D2E50)
#define CAL_1D196C                                             (0x001D1720)
#define CAL_1D1CEC                                             (0x001D1C20)
#define CAL_1D18DA                                             (0x001D168E)
#define CAL_1E11E9                                             (0x001E11E9)
#define CAL_1E120A                                             (0x001E1004)
#define CAL_1D1CA2                                             (0x001D1BD6)
#define CAL_1D1CB2                                             (0x001D1BE6)
#define CAL_1D03EE                                             (0x001D03B4)
#define CAL_1E2270                                             (0x001E1F62)
#define CAL_1E2268                                             (0x001E1F5A)
#define CAL_1D0698                                             (0x001D062E)
#define CAL_1D3A9A                                             (0x001D3A0F)
#define CAL_1D1702                                             (0x001D14B6)
#define CAL_1D170C                                             (0x001D14C0)
#define CAL_1F1214                                             (0x001F06A8)
#define CAL_1D08A8                                             (0x001D080F)
#define CAL_1D16F4                                             (0x001D14A8)
#define CAL_1F1184                                             (0x001F0618)
#define CAL_1D08BA                                             (0x001D0821)
#define CAL_1F1264                                             (0x001F06F8)
#define CAL_1D0418                                             (0x001D03DE)
#define CAL_1D2C13                                             (0x001D2AC0)
#define CAL_1D040E                                             (0x001D03D4)
#define CAL_1D2C0B                                             (0x001D2AB8)
#define CAL_1D0413                                             (0x001D03D9)
#define CAL_1D2C0F                                             (0x001D2ABC)
#define CAL_1D06DB                                             (0x001D0671)
#define CAL_1E3396                                             (0x001E301C)
#define CAL_1D09EB                                             (0x001D0918)
#define CAL_1D09F2                                             (0x001D091F)
#define CAL_1F1ED4                                             (0x001F1368)
#define CAL_1F1EC8                                             (0x001F135C)
#define CAL_1D09F9                                             (0x001D0926)
#define CAL_1D0A00                                             (0x001D092D)
#define CAL_1F1F28                                             (0x001F13BC)
#define CAL_1F1F1C                                             (0x001F13B0)
#define CAL_1D0A07                                             (0x001D0934)
#define CAL_1D0A0E                                             (0x001D093B)
#define CAL_1F1F7C                                             (0x001F1410)
#define CAL_1F1F70                                             (0x001F1404)
#define CAL_1D0A15                                             (0x001D0942)
#define CAL_1D0A1C                                             (0x001D0949)
#define CAL_1F1FD0                                             (0x001F1464)
#define CAL_1F1FC4                                             (0x001F1458)
#define CAL_1D0A23                                             (0x001D0950)
#define CAL_1D0A2A                                             (0x001D0957)
#define CAL_1F2024                                             (0x001F14B8)
#define CAL_1F2018                                             (0x001F14AC)
#define CAL_1D0A31                                             (0x001D095E)
#define CAL_1D0A38                                             (0x001D0965)
#define CAL_1F2078                                             (0x001F150C)
#define CAL_1F206C                                             (0x001F1500)
#define CAL_1D0A3F                                             (0x001D096C)
#define CAL_1D0A46                                             (0x001D0973)
#define CAL_1F20CC                                             (0x001F1560)
#define CAL_1F20C0                                             (0x001F1554)
#define CAL_1D0A4D                                             (0x001D097A)
#define CAL_1D0A54                                             (0x001D0981)
#define CAL_1F2120                                             (0x001F15B4)
#define CAL_1F2114                                             (0x001F15A8)
#define CAL_1D0A5B                                             (0x001D0988)
#define CAL_1D0A62                                             (0x001D098F)
#define CAL_1F2174                                             (0x001F1608)
#define CAL_1F2168                                             (0x001F15FC)
#define CAL_1D0A69                                             (0x001D0996)
#define CAL_1D0A70                                             (0x001D099D)
#define CAL_1F21C8                                             (0x001F165C)
#define CAL_1F21BC                                             (0x001F1650)
#define CAL_1D0A77                                             (0x001D09A4)
#define CAL_1D0A7E                                             (0x001D09AB)
#define CAL_1F221C                                             (0x001F16B0)
#define CAL_1F2210                                             (0x001F16A4)
#define CAL_1D09DD                                             (0x001D090A)
#define CAL_1D09E4                                             (0x001D0911)
#define CAL_1F1E80                                             (0x001F1314)
#define CAL_1F1E74                                             (0x001F1308)
#define CAL_1D0296                                             (0x001D0273)
#define CAL_1E1AC8                                             (0x001E1802)
#define CAL_1E20D0                                             (0x001E1DC2)
#define CAL_1D029B                                             (0x001D0278)
#define CAL_1E1AD0                                             (0x001E180A)
#define CAL_1E20D8                                             (0x001E1DCA)
#define CAL_1D035C                                             (0x001D0322)
#define CAL_1D0363                                             (0x001D0329)
#define CAL_1D27AA                                             (0x001D2657)
#define CAL_1D038C                                             (0x001D0352)
#define CAL_1D0393                                             (0x001D0359)
#define CAL_1D2842                                             (0x001D26EF)
#define CAL_1D06CD                                             (0x001D0663)
#define CAL_1D06D4                                             (0x001D066A)
#define CAL_1D3AFA                                             (0x001D3A6F)
#define CAL_1D0B40                                             (0x001D0A9C)
#define CAL_1D1CCC                                             (0x001D1C00)
#define CAL_1D0E20_UL                                          (0x001D0D52UL)
#define CAL_1D03B6_UL                                          (0x001D037CUL)
#define CAL_1E11A9                                             (0x001E0F2CUL)
#define CAL_1D07EB                                             (0x001D0752UL)
#define CAL_1E3D9C                                             (0x001E34E4UL)
#define CAL_1E3D84                                             (0x001E34CCUL)
#define CAL_1D0CCA                                             (0x001D0BFCUL)
#define CAL_1E20C4                                             (0x001E1DB6UL)
#define CAL_1E1ABC                                             (0x001E17F6UL)
#define CAL_1D0BC0                                             (0x001D0B1CUL)
#define CAL_1D1F91                                             (0x001D1EBBUL)
#define CAL_1E2D52                                             (0x001E29D8UL)
#define CAL_1E2D5E                                             (0x001E29E4UL)
#define CAL_1D075C                                             (0x001D06B5)
#define CAL_1D3CC3                                             (0x001D3AE8)
#define CAL_1D3CC9                                             (0x001D3AEE)
#define CAL_1D0D64                                             (0x001D0C96)
#define CAL_1E2080                                             (0x001E1D72)
#define CAL_1D066F                                             (0x001D0605)
#define CAL_1E2D46                                             (0x001E29CC)
#define CAL_1E2D3A                                             (0x001E29C0)
#define CAL_1D0808                                             (0x001D076FUL)
#define CAL_1E02A3                                             (0x001E00CEUL)
#define CAL_1D0801                                             (0x001D0768UL)
#define CAL_1E029D                                             (0x001E00C8UL)
#define CAL_1D08CD                                             (0x001D0834)
#define CAL_1E07B3                                             (0x001E05D2)
#define CAL_1E0853                                             (0x001E0672)
#define CAL_1E08F3                                             (0x001E0712)
#define CAL_1E0993                                             (0x001E07B2)
#define CAL_1E0A33                                             (0x001E0852)
#define CAL_1E0803                                             (0x001E0622)
#define CAL_1E08A3                                             (0x001E06C2)
#define CAL_1E0943                                             (0x001E0762)
#define CAL_1E09E3                                             (0x001E0802)
#define CAL_1E0A83                                             (0x001E08A2)
#define CAL_1E0703                                             (0x001E0522)
#define CAL_1D1610                                             (0x001D13C4UL)
#define CAL_1D0815                                             (0x001D0783UL)
#define CAL_1F078E                                             (0x001E3C48UL)
#define CAL_1F073E                                             (0x001E3BF8UL)
#define CAL_1F0752                                             (0x001E3C0CUL)
#define CAL_1D00F1                                             (0x001D00F1UL)
#define CAL_1D1E2D                                             (0x001D1D61UL)
#define CAL_1D1E45                                             (0x001D1D79UL)
#define CAL_1D1E39                                             (0x001D1D6DUL)
#define CAL_1D1E33                                             (0x001D1D67UL)
#define CAL_1D1E4B                                             (0x001D1D7FUL)
#define CAL_1D1E3F                                             (0x001D1D73UL)
#define CAL_1D007D                                             (0x001D007DUL)
#define CAL_1D198E                                             (0x001D1742UL)
#define CAL_1D048A                                             (0x001D0446UL)
#define CAL_1D0F52                                             (0x001D0E76UL)
#define CAL_1D2D0D                                             (0x001D2D22UL)
#define CAL_1D2CDD                                             (0x001D2CF2UL)
#define CAL_1D0781                                             (0x001D06DAUL)
#define CAL_1E36BA                                             (0x001E3132UL)
#define CAL_1E169C                                             (0x001E13D6UL)
#define CAL_1E178C                                             (0x001E14C6UL)
#define CAL_1D1D5B                                             (0x001D1C8FUL)
#define CAL_1D1D65                                             (0x001D1C99UL)
#define CAL_1D1CD2                                             (0x001D1C06UL)
#define CAL_1D1F45                                             (0x001D1E6FUL)
#define CAL_1D1F3B                                             (0x001D1F3BUL)
#define CAL_1D1F4F                                             (0x001D1E79UL)
#define CAL_1D1E75                                             (0x001D1DA9UL)
#define CAL_1D1E85                                             (0x001D1DB9UL)
#define CAL_1D1CC2                                             (0x001D1BF6UL)
#define CAL_1D1984                                             (0x001D1738UL)
#define CAL_1D197A                                             (0x001D172EUL)
#define CAL_1E1392                                             (0x001E118CUL)
#define CAL_1D18BE                                             (0x001D1672UL)
#define CAL_1D18C8                                             (0x001D167CUL)
#define CAL_1E134E                                             (0x001E1148UL)
#define CAL_1E1326                                             (0x001E1120UL)
#define CAL_1E133A                                             (0x001E1134UL)
#define CAL_1F2C23                                             (0x001F1ED7UL)
#define CAL_1F2C2C                                             (0x001F1EE0UL)
#define CAL_1E10A1                                             (0x001E0E30UL)
#define CAL_1F2BFF                                             (0x001F1EB3UL)
#define CAL_1F2C08                                             (0x001F1EBCUL)
#define CAL_1E1061                                             (0x001E0DF0UL)
#define CAL_1D0521                                             (0x001D04DDUL)
#define CAL_1D052A                                             (0x001D04E6UL)
#define CAL_1D3195                                             (0x001D3198UL)
#define CAL_1D0314                                             (0x001D02DAUL)
#define CAL_1D263F                                             (0x001D24ECUL)
#define CAL_1D0AE9                                             (0x001D0A16UL)
#define CAL_1D0AFA                                             (0x001D0A27UL)
#define CAL_1E1121                                             (0x001E0EA4UL)
#define CAL_1D0ACD                                             (0x001D09FAUL)
#define CAL_1D0AD2                                             (0x001D09FFUL)
#define CAL_1E10E1                                             (0x001E0E70UL)
#define CAL_1D06C8_OFS                                         (0x065E)
#define CAL_1E338E_OFS                                         (0x3014)
#define CAL_1D01EF                                             (0x001D01DC)
#define CAL_1D01F3                                             (0x001D01E0)
#define CAL_1E1516                                             (0x001E1260)
#define CAL_1E1528                                             (0x001E1272)
#define CAL_1D034F                                             (0x001D0315)
#define CAL_1D2782                                             (0x001D262F)
#define CAL_1D2787                                             (0x001D2634)
#define CAL_1D2773                                             (0x001D2620)
#define CAL_1D277D                                             (0x001D262A)
#define CAL_1D2778                                             (0x001D2625)
#define CAL_1D0E32                                             (0x001D0D64)
#define CAL_1D2A73                                             (0x001D2920)
#define CAL_1D2A6E                                             (0x001D291B)
#define CAL_1D14C4                                             (0x001D12B6)
#define CAL_1E3A50                                             (0x001E31F8)
#define CAL_1D0EA8                                             (0x001D0DDA)
#define CAL_1D0EB4                                             (0x001D0DE6)
#define CAL_1F06B4                                             (0x001E3B6E)
#define CAL_1E2240                                             (0x001E1F32)
#define CAL_1E3A58                                             (0x001E3200)
#define CAL_1D0788                                             (0x001D06EF)
#define CAL_1E3A26                                             (0x001E31CE)
#define CAL_1D1D32                                             (0x001D1C66UL)
#define CAL_1D13FA                                             (0x001D1228)
#define CAL_1D078E                                             (0x001D06F5)
#define CAL_1D3D27                                             (0x001D3B4C)
#define CAL_1D3D87                                             (0x001D3BAC)
#define CAL_1D1358                                             (0x001D11B0UL)
#define CAL_1E3544                                             (0x001E3078UL)
#define CAL_1D1334                                             (0x001D118CUL)
#define CAL_1E3534                                             (0x001E3068UL)
#define CAL_1D1346                                             (0x001D119EUL)
#define CAL_1D3C6E                                             (0x001D3A93UL)
#define CAL_1D1322                                             (0x001D117AUL)
#define CAL_1E3524                                             (0x001E3058UL)
#define CAL_1D12EE                                             (0x001D1146UL)
#define CAL_1E34F4                                             (0x001E3028UL)
#define CAL_1D0708                                             (0x001D0678UL)
#define CAL_1D3C76                                             (0x001D3A9BUL)
#define CAL_1D0FDE                                             (0x001D0EE8)
#define CAL_1D1000                                             (0x001D0F0A)
#define CAL_1D30A5                                             (0x001D30A8)
#define CAL_1D2FE5                                             (0x001D2FE8)
#define CAL_1D0AD7                                             (0x001D0A04)
#define CAL_1F2844                                             (0x001F1AF8)
#define CAL_1D0268_OFS                                         (0x0245)
#define CAL_1D0273_OFS                                         (0x0250)
#define CAL_1E15AC_OFS                                         (0x12E6)

#endif
