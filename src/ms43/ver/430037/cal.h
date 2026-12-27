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
#define ldp_isapwm__pvs_isa_isapwm                             (0x001D1292)   /* isa_load_and_pvs_calc */
#define ip_pvs_isa_isapwm__isapwm                              (0x001E31D8)   /* isa_load_and_pvs_calc */
#define ldp_pvs_cor_rpl__fac_pvs_isa                           (0x001D0DF0)   /* isa_load_and_pvs_calc */
#define ldp_n_32__fac_pvs_isa                                  (0x001D0390)   /* isa_load_and_pvs_calc */
#define ip_fac_pvs_isa__pvs_cor_rpl__n                         (0x001D2989)   /* isa_load_and_pvs_calc: map over pvs_cor_rpl x v_40080 */
#define ldp_isapwm__fac_pq_isa                                 (0x001D0DD0)   /* isa_load_and_pvs_calc */
#define ip_fac_pq_isa__isapwm                                  (0x001D2985)   /* isa_load_and_pvs_calc */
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
#define ip_ti_amp_cor__fac_amp                                 (0x001F0838)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define ldp_n_grd__isapwm_d_is                                 (0x001D054D)   /* isa_idle_pid_update axis over (eng_rpm_accel + 0x80) */
#define ip_isapwm_d_is__n_grd                                  (0x001D37F9)   /* isa_idle_pid_update curve read into isapwm_d_is */
#define ldpm_n_dif_cor_2                                       (0x001D101E)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_neg_i_is__n_dif_kor                          (0x001E22C2)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ip_isapwm_pos_i_is__n_dif_cor                          (0x001E22D2)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ldp_n_dif_cor__isapwm_p_is                             (0x001D1030)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_p_is__n_dif_cor                              (0x001D3803)   /* isa_idle_pid_update curve read into isapwm_p_is */
#define ldpm_tco_2                                             (0x001D05BF)   /* teg_model_update axis over tco */
#define ip_lamb_ch_max_sa__tco                                 (0x001E26D4)   /* teg_model_update curve, the lamb_ch upper limit */
#define ip_lamb_ch_min_sa__tco                                 (0x001E26E4)   /* teg_model_update curve, the lamb_ch lower limit */
#define ldp_n__tps_max_tps_ratio_diag                          (0x001D09B2)   /* thr_pos_plaus_diag axis over n_32 */
#define ip_tps_max_tps_ratio_diag__n                           (0x001F16F8)   /* thr_pos_plaus_diag curve, the tps_av_1_lo_u8/tps_av_2_lo_u8 limit */
#define ldpm_n_32_28                                           (0x001D01AA)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldpm_maf_sub_diag_1                                    (0x001D01B7)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define id_tco_sp_ect_acin__n__maf_sub                         (0x001D1E0B)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define id_tco_sp_ect__n__maf_sub                              (0x001D1DC3)   /* eng_thermal_rpm_limit map read into tco_sp */
#define ldp_n_32__ectpwm_add                                   (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldp_n__thd_er_is_diag                                  (0x001D14CE)   /* eng_rough_run_segment_calc map axis over n_engine */
#define ldp_maf__thd_er_is_diag                                (0x001D081C)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define ip_thd_er_is_diag__n__maf                              (0x001F06D8)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define ldp_tco_sp__ectpwm_add                                 (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define id_ectpwm_add__n__tco_sp                               (0x001D16AE)   /* eng_thermal_rpm_limit map read into v_40181 */
#define ldp_tco_dif__ectpwm_p                                  (0x001D02D1)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define ip_ectpwm_p__tco_dif                                   (0x001D24E4)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define ip_ectpwm_i__tco_dif                                   (0x001D24DC)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define ldp_n_32_mon__maf_sub_mon                              (0x001F1E76)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_av_mon__maf_sub_mon                            (0x001F1E7F)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_maf_sub_mon                                         (0x001F1F68)   /* mon_l2_maf_error_check map */
#define ldp_tps_av_mon__fac_tps_isa_mon                        (0x001F1E53)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_fac_tps_isa_mon                                     (0x001F1F20)   /* mon_l2_maf_error_check curve (divisor scale) */
#define ldp_n_32_mon__pq_main_col_tq                           (0x001F1E88)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_sum_av_mon__pq_main_col                        (0x001F1E91)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_pq_main_col_tq_mon                                  (0x001F1FA8)   /* mon_l2_maf_error_check map */
#define ldp_isapwm__fac_pq_isa_mon                             (0x001F1F0A)   /* mon_l2_maf_error_check axis over idle_tq_reserve */
#define ip_fac_pq_isa_mon                                      (0x001F1F1C)   /* mon_l2_maf_error_check curve (read twice) */
#define ldp_pq_turb_sys_mon__fac_pq_isa                        (0x001F1E6C)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_maf_max_isa_mon                                     (0x001F20BE)   /* mon_l2_maf_error_check curve (muldiv factor) */
#define ldp_maf_sub__maf_sub_mmv_thd_mon                       (0x001F1E73)   /* mon_l2_maf_error_check axis over the high byte */
#define ip_maf_sub_mmv_thd_mon                                 (0x001F1F66)   /* mon_l2_maf_error_check curve (subtracted from the high byte) */
#define ldp_n_32__iga_ref_mon                                  (0x001F1E5A)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__iga_ref_mon                                   (0x001F1E63)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_iga_ref_mon                                         (0x001F1F26)   /* mon_l2_ign_tq_limit map */
#define ldp_iga_dif_av__eff_iga_mon                            (0x001F1E4A)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define ip_eff_iga_mon                                         (0x001F1F14)   /* mon_l2_ign_tq_limit curve */
#define ldp_n_32__tqi_ref_mon                                  (0x001F1EF3)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__tqi_ref_mon                                   (0x001F1F04)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_tqi_ref_mon                                         (0x001F207E)   /* mon_l2_ign_tq_limit map, the factor */
#define ldp_n_32__tqi_dif_max_mon                              (0x001F1EE9)   /* mon_l2_tqi_av_check axis over mon_l2_rpm_cmp */
#define ldp_tqi_sp__tqi_dif_max_mon                            (0x001F1EEE)   /* mon_l2_tqi_av_check axis over v_406AD */
#define ip_tqi_dif_max_mon                                     (0x001F206E)   /* mon_l2_tqi_av_check map, the threshold tqi_dif_max_mon */
#define ldp_n_32_mon__tqi_max_mon                              (0x001F1EC5)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_pvs_max_mon__tqi_max_mon                           (0x001F1ECE)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define ip_tq_max_mon                                          (0x001F202E)   /* mon_l2_load_limit_step first map */
#define ldp_n_32_mon__tq_loss_mon                              (0x001F1EA1)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_tco_mon__tq_loss_mon                               (0x001F1EAA)   /* mon_l2_load_limit_step axis over tco_mon */
#define ip_tq_loss_mon                                         (0x001F1FEE)   /* mon_l2_load_limit_step second map */
#define ip_lam_i_is_2__n__maf                                  (0x001D38AF)   /* f_5BE52 map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ip_lam_i_is_1__n__maf                                  (0x001D38AB)   /* f_5BE52 map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p_is__n__maf                                (0x001D38F3)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ldpm_n_32_30                                           (0x001D064A)   /* lam_adapt_limits_update axis over n_32 */
#define ip_maf_ti_ad_max__n                                    (0x001D3A63)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define ip_maf_ti_ad_min__n                                    (0x001D3A69)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define ip_lam_pos_p_is__n__maf                                (0x001D3937)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ip_lam_i_2__n__maf                                     (0x001D386B)   /* f_5BFEA map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ldpm_n_32_21                                           (0x001D05E7)   /* lam_bank_trim_clamp_step axis over n_32 */
#define ip_maf_dly_ad_min__n                                   (0x001E298C)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define ip_maf_dly_ad_max__n                                   (0x001E2980)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define ip_lam_i_1__n__maf                                     (0x001D382B)   /* f_5BFEA map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p__n__maf                                   (0x001D38B3)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ip_lam_pos_p__n__maf                                   (0x001D38F7)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ldp_n_32__iga_ch_is                                    (0x001D0473)   /* iga_corr_curve_update curve axis over n_32 */
#define ip_iga_ch_is__n                                        (0x001D2E16)   /* iga_corr_curve_update curve over n_32 */
#define ldpm_n_32_26                                           (0x001D044F)   /* iga_corr_curve_update map axis over n_32 */
#define ldpm_maf_10                                            (0x001D0458)   /* iga_corr_curve_update map axis over maf_hi8 */
#define ip_iga_ch__n__maf                                      (0x001D2D56)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define ip_iga_ch_cat_var__n__maf                              (0x001D2DD6)   /* iga_corr_curve_update map read */
#define ldp_tco_st__t_ch_dew_max                               (0x001D072E)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define ip_t_ch_dew_max__tco_st                                (0x001E33EA)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define ldpm_n_32_27                                           (0x001D0705)   /* opstate_fan_or_aux_req axis over n_32 */
#define ip_pvs_min_at_2_ef__n_32                               (0x001D3C59)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define ip_pvs_min_at_3_ef__n_32                               (0x001D3C5E)   /* ... gear_ef 3 */
#define ip_pvs_min_at_4_ef__n_32                               (0x001D3C63)   /* ... gear_ef 4 */
#define ip_pvs_min_at_5_ef__n_32                               (0x001D3C68)   /* ... gear_ef 5 and 6 */
#define ip_pvs_min_at_1_ef__n_32                               (0x001D3C54)   /* ... other gear_ef */
#define ip_pvs_min_mt_2_ef__n_32                               (0x001D3C72)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define ip_pvs_min_mt_3_ef__n_32                               (0x001D3C77)   /* ... gear 3 */
#define ip_pvs_min_mt_4_ef__n_32                               (0x001D3C7C)   /* ... gear 4 */
#define ip_pvs_min_mt_5_ef__n_32                               (0x001D3C81)   /* ... gear 5 */
#define ip_pvs_min_mt_1_ef__n_32                               (0x001D3C6D)   /* ... other gear */
#define ldp_n_32__n_max_cycnr_diag                             (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define id_n_max_cycnr_diag__n                                 (0x001D1C6B)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define ldp_tia__n_vim_tia                                     (0x001D06A6)   /* disa_flap_ctrl_update axis over tia */
#define ip_n_vim_tia__tia                                      (0x001E30F8)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define ldp_n_vim__pvs_fl_vim                                  (0x001D0AEA)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define id_pvs_fl_vim__n_vim                                   (0x001D1CC3)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define ldpm_n_vim_1                                           (0x001D0AFC)   /* disa_flap_ctrl_update y axis over v_411BC */
#define ldp_maf__vim_pl                                        (0x001D0B0E)   /* disa_flap_ctrl_update x axis over v_411BA */
#define id_vim_pl__n_vim__maf                                  (0x001D1E8B)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define id_vim_fl__n_vim                                       (0x001D1E83)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define ldpm_n_32_6                                            (0x001D05C8)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define ldp_tps_av__maf_1_diag                                 (0x001D10CC)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define ip_maf_1_diag__n__tps_av                               (0x001E2774)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define id_saf_kgh_diag_min__n__maf                            (0x001D1D13)   /* sa_diag_flow_fsm */
#define id_saf_kgh_diag_max__n__maf                            (0x001D1CD3)   /* sa_diag_flow_fsm */
#define ldpm_maf_kgh_6                                         (0x001D1368)   /* f_5CD9E axis over maf_kgh */
#define ip_t_dly_puc__maf_kgh                                  (0x001E34FC)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define ip_t_dly_sap__maf_kgh                                  (0x001E350C)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define ip_t_dly_hst__maf_kgh                                  (0x001E34BC)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define ip_fac_lam_dly__n__maf                                 (0x001E1E72)   /* f_5CD9E map read */
#define ip_t_vls_cyc_afl_max__n__maf                           (0x001E019C)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ip_t_vls_cyc_afr_max__n__maf                           (0x001E01DC)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ldp_n__o2_int_max_at                                   (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define ldp_maf__o2_int_max_at                                 (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over maf_high_byte */
#define id_o2_int_max_at__n__maf                               (0x001E1074)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define id_o2_int_max_mt__n__maf                               (0x001E10BC)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define ldp_vls_cat_o2_sum__o2_cat_int_m                       (0x001D11DA)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define ip_o2_cat_int_max__vls_cat_o2_su                       (0x001D3AF4)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define ldpm_n_32_24                                           (0x001D02AD)
#define ldpm_n_32_22                                           (0x001D031B)
#define ldpm_cam_dif_ctl_x_1                                   (0x001D0739)
#define ldpm_dly_ivvt_y_1                                      (0x001D0742)
#define ldpm_n_32_47                                           (0x001D0905)
#define ip_toil_max_ivvt_diag__n                               (0x001E0DE8)
#define ip_toil_min_ivvt_diag__n                               (0x001E0DEC)
#define ldp_vel_drift__ivvthpwm_cor_ad                         (0x001D0092)
#define id_ivvthpwm_cor_ad__vel_drift                          (0x001D18CA)

/* from ee_records.c */
#define ldpm_n_15                                              (0x001D110A)
#define ip_maf_max_cyl_lam__n                                  (0x001D3971)
#define ip_maf_max_cyl_lam_ad__n                               (0x001D3977)
#define ip_maf_min_cyl_lam__n                                  (0x001D39FD)
#define ip_maf_min_cyl_lam_ad__n                               (0x001D3A03)

/* from fault_monitor.c */
#define ip_gain_knk__n                                         (0x001D2B52)

/* from fuel.c */
#define ldpm_n_2                                               (0x001D0F78)
#define ldpm_maf_3                                             (0x001D156C)
#define ip_ti_tco_2_is_ivvt__n__maf                            (0x001F0E30)
#define ip_ti_tco_1_is_ivvt__n__maf                            (0x001F0AE8)
#define ldpm_n_11                                              (0x001D0AC8)
#define ldpm_maf_8                                             (0x001D157A)
#define ip_ti_tco_2_pl_ivvt_1__n__maf                          (0x001F0E78)
#define ip_ti_tco_1_pl_ivvt_1__n__maf                          (0x001F0B30)
#define ip_ti_tco_2_pl_ivvt_2__n__maf                          (0x001F0FF8)
#define ip_ti_tco_1_pl_ivvt_2__n__maf                          (0x001F0CB0)
#define ldpm_ti_tot_2                                          (0x001D1332)
#define ip_soi_tco_2_is__n__ti                                 (0x001D3D22)
#define ip_soi_tco_1_is__n__ti                                 (0x001D3CAE)
#define ldpm_n_1                                               (0x001D1340)
#define ldpm_ti_tot_1                                          (0x001D1352)
#define ip_soi_tco_2_pl__n__ti                                 (0x001D3D46)
#define ip_soi_tco_1_pl__n__ti                                 (0x001D3CD2)
#define ldpm_tco_21                                            (0x001D01CC)
#define id_ti_tco_neg_wf__tco                                  (0x001D1E53)
#define id_ti_tco_pos_wf__tco                                  (0x001D1E5B)
#define ldpm_n_32_49                                           (0x001D01C3)
#define id_ti_inc_wf__n                                        (0x001E1250)
#define id_ti_dec_wf__n                                        (0x001E1240)
#define ldp_tco_ex__n_ecf                                      (0x001D0681)
#define ip_n_ecf__tco_ex                                       (0x001D3AA3)
#define ldp_n_ecf__n_ecf_min_accin                             (0x001D00C2)
#define id_n_ecf_min_accin__n_ecf                              (0x001D1C10)
#define tbl_ldpm_temp_mmv_sub_cat_1                            (0x001D0040)
#define ip_n_ecf_temp_cat__temp_cat                            (0x001D3AA9)
#define ldp_vs__n_ecf_vs_cor                                   (0x001D0688)
#define ip_n_ecf_vs_cor__vs                                    (0x001D3AAF)
#define ldp_n_ecf_cor_fil__n_perc_ecf                          (0x001D0696)
#define ip_n_perc_ecf__n_ecf_cor_fil                           (0x001D3AD2)
#define ldp_ecfpwm_ecf__isapwm_ecf_add                         (0x001D0552)
#define ip_isapwm_ecf_add__ecfpwm                              (0x001E2286)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D10BE)
#define ip_759C6                                               (0x001D393B)

/* from load_model.c */
#define ldpm_n_32_16                                           (0x001D002CUL)
#define ldpm_n_32_10                                           (0x001D0651UL)
#define ldpm_map_1                                             (0x001D1118UL)
#define id_map_grd_iga_tra__n                                  (0x001F1E38UL)
#define id_map_grd_tra_knk__n                                  (0x001F1E40UL)
#define ip_maf_vo_1__map__n                                    (0x001E29FCUL)
#define ip_maf_vo_2__map__n                                    (0x001E2ABCUL)
#define ip_maf_vo_3__map__n                                    (0x001E2B7CUL)
#define ip_maf_vo_4__map__n                                    (0x001E2C3CUL)
#define ip_maf_vo_5__map__n                                    (0x001E2CFCUL)
#define ip_maf_vo_6__map__n                                    (0x001E2DBCUL)
#define ip_maf_vo_7__map__n                                    (0x001E2E7CUL)
#define ip_maf_vo_8__map__n                                    (0x001E2F3CUL)

/* from opstate.c */
#define ldp_n_32__maf_mmv_pu                                   (0x001D063A)
#define ip_maf_mmv_pu__n                                       (0x001D3A55)
#define tbl_ldp_n_32__deacc_n                                  (0x001D0031)
#define ldpm_n_32_45                                           (0x001D0086)
#define id_t_slow_pu_iga__n                                    (0x001D1D97)
#define id_t_slow_pu_isa__n                                    (0x001D1D9D)
#define id_isapwm_slow_pu__n                                   (0x001E1034)
#define ldpm_toil_3                                            (0x001D0036)
#define id_dly_st_ivvt__toil                                   (0x001D16A2)
#define ldpm_tco_st_6                                          (0x001D0217)
#define ip_cam_sp_add_in_ch_2_is_at__tco                       (0x001D1F0B)
#define ip_cam_sp_add_ex_ch_2_is_at__tco                       (0x001D1EEB)
#define ip_cam_sp_add_in_ch_2_is_mt__tco                       (0x001D2056)
#define ip_cam_sp_add_ex_ch_2_is_mt__tco                       (0x001D2016)
#define ip_cam_sp_add_cat_pl_ex__tco_st_                       (0x001D1ECB)
#define tbl_ldpm_tco_st_2                                      (0x001D0161)
#define ip_t_ch_2_n_sp__tco_st__km_ctr                         (0x001E33AA)
#define ldpm_tco_st_3                                          (0x001D02BF)
#define ip_dri_n_sp_add_ch_2__tco_st__km                       (0x001E1C0E)
#define ip_n_sp_add_ch_2__tco_st__km_ctr                       (0x001E3088)
#define id_pvs_fl_ivvt__n                                      (0x001D1CB3)
#define id_pvs_fl__n                                           (0x001D1CA3)
#define ldpm_pvs_max_2                                         (0x001D06FE)
#define ip_pvs_grd_max_neg_er__pvs_max                         (0x001D3C48)
#define tbl_ldpm_n_32_16                                       (0x001D002C)
#define id_pvs_grd_iga_tra__n                                  (0x001D1CCB)
#define ldpm_n_32_23                                           (0x001D0071)
#define id_pvs_grd_tra_knk__n                                  (0x001D1CCF)
#define ip_pvs_grd_max_pos_er__pvs_max                         (0x001D3C4E)

/* from scheduler.c */
#define ldp_vs__fac_iga_tra_gear                               (0x001D034B)   /* vs axis (y) of ip_fac_iga_tra_gear__gear__vs */
#define ip_fac_iga_tra_gear__gear__vs                          (0x001D26CB)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define ldpm_fac_amp_1                                         (0x001D10FCUL)
#define ip_n_min_diag_sa__fac_amp                              (0x001D3AC6UL)
#define ip_maf_kgh_max_diag_sa__fac_amp                        (0x001E29B4UL)
#define ip_maf_min_diag_sa__fac_amp                            (0x001D3A09UL)

/* from speed_limits.c */
#define ldpm_gear_3                                            (0x001D00DF)   /* axis over gear */
#define id_n_max_at__gear                                      (0x001D1C60)   /* automatic: curve into n_max */
#define id_n_max_max_at__gear                                  (0x001D1C6F)   /* automatic: curve into n_max_max */
#define id_n_max_mt__gear                                      (0x001D1C7B)   /* manual: curve into n_max */
#define id_n_max_max_mt__gear                                  (0x001D1C75)   /* manual: curve into n_max_max */
#define ldp_n_vs_cru__gear                                     (0x001D0A8E)   /* axis over v_4082A */
#define id_gear__n_vs_cru                                      (0x001D1724)   /* curve: detected gear */
#define id_n_max_vs_max_at__gear                               (0x001E1058)   /* automatic: rpm ceiling curve */
#define id_n_max_vs_max_mt__gear                               (0x001E1064)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define ldp_ecfpwm_ecf__temp_ecf_up_1                          (0x001D07A1)
#define ldp_ecfpwm_ecf__temp_ecf_up_2                          (0x001D07A8)
#define ldp_saf_kgh__temp_sap_up                               (0x001D1488)
#define ldpm_n_17                                              (0x001D0BCA)
#define ldpm_maf_17                                            (0x001D0BDC)
#define ip_temp_sp_tco__n__maf                                 (0x001E03D0)
#define ip_temp_sp_toil__n__maf                                (0x001E0410)
#define ldpm_temp_sp_toil_dif_1                                (0x001D0C0A)
#define ip_temp_fac_toil__temp_sp_toil_d                       (0x001E0368)
#define ip_temp_wall_fac_toil__temp_sp_t                       (0x001E04D4)
#define ip_crlc_fac_toil__tempsptoildif                        (0x001D2359)
#define ip_crlc_wall_fac_toil__tmptoildi                       (0x001D238D)
#define ldpm_maf_kgh_17                                        (0x001D0BB8)
#define ip_temp_sub_puc_up_1__maf_kgh                          (0x001F0020)
#define ip_temp_sub_puc_up_2__maf_kgh                          (0x001F0030)
#define ip_temp_sub_wall_puc_up_1__maf_k                       (0x001F0240)
#define ip_temp_sub_wall_puc_up_2__maf_k                       (0x001F0250)
#define ldpm_fac_ti_dif_i_1                                    (0x001D07C6)
#define ldpm_iga_dif_1                                         (0x001D07D3)
#define ldpm_vs_17                                             (0x001D07F2)
#define ldpm_maf_int_puc_temp_sub_1                            (0x001D0BA6)
#define ldpm_maf_kgh_18                                        (0x001D0BEE)
#define ip_crlc_dew_wall_down__maf_kgh                         (0x001D234D)
#define ip_crlc_dew_wall_up__maf_kgh                           (0x001D2353)
#define ip_temp_fac_maf_fac_ti_dif__maf                        (0x001E0318)
#define ip_temp_fac_maf_iga_dif__maf                           (0x001E0320)
#define ip_temp_fac_maf_vs__maf                                (0x001E0328)
#define ip_temp_wall_fac_maf_fac_ti_dif_                       (0x001E0484)
#define ip_temp_wall_fac_maf_iga_dif__ma                       (0x001E048C)
#define ip_temp_wall_fac_maf_vs__maf                           (0x001E0494)
#define ip_crlc_dec_puc_up_1__maf_int_pu                       (0x001E16B6)
#define ip_crlc_dec_puc_up_2__maf_int_pu                       (0x001E16D6)
#define ip_crlc_dec_up_1__n__maf                               (0x001E16F6)
#define ip_crlc_dec_up_2__n__maf                               (0x001E1776)
#define ip_crlc_inc_up_1__n__maf                               (0x001E1812)
#define ip_crlc_inc_up_2__n__maf                               (0x001E1892)
#define ip_crlc_wall_dec_puc_up_1__maf_i                       (0x001E1912)
#define ip_crlc_wall_dec_puc_up_2__maf_i                       (0x001E1932)
#define ip_crlc_wall_dec_up_1__n__maf                          (0x001E1952)
#define ip_crlc_wall_dec_up_2__n__maf                          (0x001E19D2)
#define ip_crlc_wall_inc_up_1__n__maf                          (0x001E1A52)
#define ip_crlc_wall_inc_up_2__n__maf                          (0x001E1AD2)
#define ip_temp_ecf_up_1__ecfpwm_ecf__ma                       (0x001E3CFE)
#define ip_temp_ecf_up_2__ecfpwm_ecf__ma                       (0x001E3D46)
#define ip_temp_fac_ti_dif_up__n__fac_ti                       (0x001E3D8E)
#define ip_temp_iga_dif_up__n__iga_dif_i                       (0x001E3E4E)
#define ip_temp_sap_up__saf_kgh__maf_kgh                       (0x001E3EAE)
#define ip_temp_sub_ivvt_fl_up_1__n                            (0x001E3EF6)
#define ip_temp_sub_ivvt_fl_up_2__n                            (0x001F0000)
#define ip_temp_sub_up_1__n__maf                               (0x001F0040)
#define ip_temp_sub_up_2__n__maf                               (0x001F00C0)
#define ip_temp_sub_vs_up_1__n__vs                             (0x001F0140)
#define ip_temp_sub_vs_up_2__n__vs                             (0x001F01A0)
#define ip_temp_sub_wall_ivvt_fl_up_1__n                       (0x001F0200)
#define ip_temp_sub_wall_ivvt_fl_up_2__n                       (0x001F0220)
#define ip_temp_sub_wall_up_1__n__maf                          (0x001F0260)
#define ip_temp_sub_wall_up_2__n__maf                          (0x001F02E0)
#define ip_temp_sub_wall_vs_up_1__n__vs                        (0x001F0360)
#define ip_temp_sub_wall_vs_up_2__n__vs                        (0x001F03C0)
#define ip_temp_wall_ecf_up_1__ecfpwm_ec                       (0x001F0420)
#define ip_temp_wall_ecf_up_2__ecfpwm_ec                       (0x001F0468)
#define ip_temp_wall_fac_ti_dif_up__n__f                       (0x001F04B0)
#define ip_temp_wall_iga_dif_up__n__iga_                       (0x001F0570)
#define ip_temp_wall_sap_up__saf_kgh__ma                       (0x001F05D0)

/* from throttle_adapt.c */
#define ldpm_n_32_3                                            (0x001D0565)   /* axis over n_32 */
#define ldpm_pvs_3                                             (0x001D15C4)   /* axis over pvs */
#define ip_tps_sp_pvs__pvs__n                                  (0x001F1790)   /* map, added to tps_sp_pvs_add_low_n */
#define ldpm_pvs_2                                             (0x001D104A)   /* axis over pvs */
#define ip_isapwm_pvs__pvs__n                                  (0x001E22E2)   /* map, added to isapwm_pvs_add_low_n */

/* from vanos.c */
#define ip_td_300__vb                                             0x001E3CBE

/* from vanos_main.c */
#define id_sum_cam_ad__toil                                    (0x001D1D5B)
#define ldpm_n_13                                              (0x001D0B64)
#define ldpm_maf_ivvt_1                                        (0x001D0B72)
#define ip_cam_sp_tco_2_in_is__n__maf_iv                       (0x001D2221)
#define ip_cam_sp_tco_1_in_is__n__maf_iv                       (0x001D2039)
#define ip_cam_sp_tco_2_ex_is__n__maf_iv                       (0x001D212D)
#define ip_cam_sp_tco_1_ex_is__n__maf_iv                       (0x001D1F45)
#define ldpm_n_5                                               (0x001D0B42)
#define ip_cam_sp_tco_2_in_fl__n                               (0x001D2211)
#define ip_cam_sp_tco_1_in_fl__n                               (0x001D2029)
#define ip_cam_sp_tco_2_ex_fl__n                               (0x001D211D)
#define ip_cam_sp_tco_1_ex_fl__n                               (0x001D1F35)
#define ldpm_maf_ivvt_2                                        (0x001D0B80)
#define ip_cam_sp_tco_2_in_pl__n__maf_iv                       (0x001D2245)
#define ip_cam_sp_tco_1_in_pl__n__maf_iv                       (0x001D205D)
#define ip_cam_sp_tco_2_ex_pl__n__maf_iv                       (0x001D2151)
#define ip_cam_sp_tco_1_ex_pl__n__maf_iv                       (0x001D1F69)
#define ldpm_n_32_50                                           (0x001D078D)
#define ldpm_toil_4                                            (0x001D0791)
#define ip_t_sum_min_ivvt_adc_in__n__toi                       (0x001E017D)
#define ip_t_sum_min_ivvt_rtd_in__n__toi                       (0x001E0193)
#define ip_t_sum_min_ivvt_rtd_ex__n__toi                       (0x001E018A)
#define ip_t_sum_min_ivvt_adc_ex__n__toi                       (0x001E0174)

/* promoted from the C sources */
#define ldpm_n_32_17                                           (0x001D01E4)
#define ip_accin_dly_2__n                                      (0x001E1284)
#define ldpm_cha_cdn_bat_1                                     (0x001D01E8)
#define ip_acin_n_sp_add_ccb__cha_cdn_ba                       (0x001E1290)
#define ip_dri_acin_n_sp_add_ccb__cha_cd                       (0x001E1BEA)
#define ip_dri_n_sp_add_cha_cdn_bat__cha                       (0x001E1C4E)
#define ip_n_sp_add_cha_cdn_bat__cha_cdn                       (0x001E30C8)
#define ldp_pq_main_col__fco_map_cor                           (0x001D0431)
#define ip_fco_map_cor__pq_main_col                            (0x001E1FAE)
#define ldpm_tqi_dif_1                                         (0x001D160E)
#define ip_tqi_dif_p__tqi_dif                                  (0x001F1AC8)
#define ip_tqi_dif_i__tqi_dif                                  (0x001F1AB8)
#define ldpm_tqi_lim_dif_1                                     (0x001D1620)
#define ip_tqi_lim_dif_p__tqi_lim_dif                          (0x001F1AE8)
#define ip_tqi_lim_dif_i__tqi_lim_dif                          (0x001F1AD8)
#define id_stop_dec_fsd__toil_max_ofs                          (0x1D53)
#define ldp_maf_kgh__vls_cat_max_cycnr                         (0x001D164E)
#define ip_vls_cat_max_cycnr__maf_kgh                          (0x001E0EE4)
#define ldpm_n_32_9                                            (0x001D0867UL)
#define ip_ti_tco_pos_wf__n__tco                               (0x001E0C16UL)
#define ip_ti_tco_neg_wf__n__tco                               (0x001E0B96UL)
#define ip_ti_tco_neg_fast_wf__n__tco                          (0x001E0B56UL)
#define ip_ti_tco_pos_fast_wf__n__tco                          (0x001E0BD6UL)
#define ldpm_maf_7                                             (0x001D0880UL)
#define ip_ti_fac_fast_wf__maf__n                              (0x001E0958UL)
#define ip_ti_fac_neg_fast_wf__maf__n                          (0x001E0998UL)
#define ip_ti_fac_slow_wf__maf__n                              (0x001E0A18UL)
#define ip_ti_fac_neg_slow_wf__maf__n                          (0x001E09D8UL)
#define ldpm_n_32_4                                            (0x001D0615)
#define ldp_iga_dif__maf_min_cop_ron                           (0x001D0627)
#define ip_maf_min_cop_ron__n__iga_dif                         (0x001D39C1)
#define ldp_iga_dif__maf_min_cop                               (0x001D0620)
#define ip_maf_min_cop__n__iga_dif                             (0x001D3985)
#define id_fac_ti_rpl__cycnr                                   (0x001D1710UL)
#define id_fac_ti_ris__cycnr                                   (0x001D1700UL)
#define ip_accin_dly_3__n                                      (0x001E128A)
#define ldp_vs__isapwm_vs_at                                   (0x001D059F)
#define ldp_n_dif__isapwm_vs_at                                (0x001D108A)
#define ip_isapwm_vs_at__vs__n_dif                             (0x001E2582)
#define ldpm_n_32_11                                           (0x001D0577)
#define ip_isapwm_sap__n                                       (0x001E2422)
#define ip_isapwm_sap_tra__n                                   (0x001E242A)
#define ldp_n_32__isapwm_n_sp_min                              (0x001D0560)
#define ldp_n_sp_dif__isapwm_n_sp_min                          (0x001D1014)
#define ip_isapwm_n_sp_min__n__sp_dif_vb                       (0x001E22A2)
#define ldpm_tco_13                                            (0x001D0538)
#define ldpm_n_dif_ch_2_1                                      (0x001D0FE0)
#define ip_isapwm_ch_2_n__tco__n_dif_ch_                       (0x001E2106)
#define ip_isapwm_dri_ch_2_n__tco__n_dif                       (0x001E2206)
#define ldp_iga_dif_ch_1__isapwm_ch_iga                        (0x001D0541)
#define ip_isapwm_ch_iga__tco__igadifch                        (0x001E2176)
#define ip_isapwm_ch_dec__tco                                  (0x001E2166)
#define ldp_n__fac_t_accin_inc                                 (0x001D0E24)
#define ip_fac_t_accin_inc__n                                  (0x001E1F6A)
#define ldpm_pq_turb_sys_1                                     (0x001D051C)
#define ldpm_n_9                                               (0x001D0FBA)
#define ip_isapwm_accin_n_maf__n__pq                           (0x001E1FF6)
#define ldpm_tq_accin_can_1                                    (0x001D0200)
#define ip_isapwm_accin_tra__n__tq_acc                         (0x001E2026)
#define ldpm_toil_6                                            (0x001D0483)
#define ip_iga_cs_is_amt__toil                                 (0x001D2E1F)
#define ip_n_sp_add_cs_amt__toil                               (0x001E362C)
#define ip_iga_cs_is__toil                                     (0x001D2E19)
#define ip_n_sp_add_cs__toil                                   (0x001E3620)
#define id_dri_n_sp_min_vb__vb_mmv                             (0x001E1000)
#define id_n_sp_min_vb__vb_mmv                                 (0x001E1070)
#define ldpm_maf_iga_3                                         (0x001D0F86)
#define ip_iga_tco_1_is_ivvt__n__maf                           (0x001D3473)
#define ip_iga_tco_2_is_ivvt__n__maf                           (0x001D35D7)
#define ldpm_n_14                                              (0x001D0F24)
#define ldpm_maf_iga_2                                         (0x001D0F4E)
#define ip_iga_ron_98_pl_ivvt__n__maf                          (0x001D3318)
#define ip_iga_ron_91_pl_ivvt__n__maf                          (0x001D31D8)
#define ip_iga_tco_1_pl_ivvt__n__maf                           (0x001D3497)
#define ldpm_tco_24                                            (0x001D0635)
#define ip_maf_min_knk_ron__n__tco                             (0x001D3A35)
#define ip_maf_min_knk__n__tco                                 (0x001D3A15)
#define id_iga_dec_knk_1__n                                    (0x001E0FF3)
#define id_iga_dec_knk_2__n                                    (0x001E0FF9)
#define ip_iga_knk_diag_ron__n__maf                            (0x001D2E90)
#define ip_iga_knk_diag__n__maf                                (0x001D2E50)
#define id_fac_tra_n_cycnr_knk                                 (0x001D1720)
#define id_n_grd_max_knk__n                                    (0x001D1C20)
#define id_cycnr_n_grd_tra_knk__n                              (0x001D168E)
#define id_add_knk__n                                          (0x001E11E9)
#define id_iga_inc_knk__n                                      (0x001E1004)
#define id_maf_min_knk_ad__n                                   (0x001D1BD6)
#define id_maf_min_knk_ad_2__n                                 (0x001D1BE6)
#define ldpm_n_32_52                                           (0x001D03B4)
#define ip_fac_ron_inc__n                                      (0x001E1F62)
#define ip_fac_ron_dec__n                                      (0x001E1F5A)
#define ldp_n_32__maf_min_er                                   (0x001D062E)
#define ip_maf_min_er__n_32                                    (0x001D3A0F)
#define ldp_n__thd_er_is                                       (0x001D14B6)
#define ldp_maf__thd_er_is                                     (0x001D14C0)
#define ip_thd_er_is__n__maf                                   (0x001F06A8)
#define ldp_n_32__thd_at_er                                    (0x001D080F)
#define ldpm_maf_2                                             (0x001D14A8)
#define ip_thd_at_er__n_32__maf                                (0x001F0618)
#define ldp_n_32__thd_mt_er                                    (0x001D0821)
#define ip_thd_mt_er__n_32__maf                                (0x001F06F8)
#define ldp_iga_mv_12__fac_thd_er_is                           (0x001D03DE)
#define ip_fac_thd_er_is__iga_mv_12                            (0x001D2AC0)
#define ldp_iga_ch_2__fac_thd_er_ch_2                          (0x001D03D4)
#define ip_fac_thd_er_ch_2__iga_ch_2                           (0x001D2AB8)
#define ldp_iga_ch_3__fac_thd_er_ch_3                          (0x001D03D9)
#define ip_fac_thd_er_ch_3__iga_ch_3                           (0x001D2ABC)
#define ldp_n_32__mis_fac_thd_iv_er                            (0x001D0671)
#define ip_mis_fac_thd_iv_er__n_32                             (0x001E301C)
#define ldpm_n_32_32                                           (0x001D0918)
#define ldp_maf__tors_0_mt_er                                  (0x001D091F)
#define ip_tors_0_mt_er__n_32__maf                             (0x001F1368)
#define ip_tors_0_mt__n_32                                     (0x001F135C)
#define ldpm_n_32_33                                           (0x001D0926)
#define ldp_maf__tors_1_at_er                                  (0x001D092D)
#define ip_tors_1_at_er__n_32__maf                             (0x001F13BC)
#define ip_tors_1_at__n_32                                     (0x001F13B0)
#define ldpm_n_32_34                                           (0x001D0934)
#define ldp_maf__tors_1_mt_er                                  (0x001D093B)
#define ip_tors_1_mt_er__n_32__maf                             (0x001F1410)
#define ip_tors_1_mt__n_32                                     (0x001F1404)
#define ldpm_n_32_35                                           (0x001D0942)
#define ldp_maf__tors_2_at_er                                  (0x001D0949)
#define ip_tors_2_at_er__n_32__maf                             (0x001F1464)
#define ip_tors_2_at__n_32                                     (0x001F1458)
#define ldpm_n_32_36                                           (0x001D0950)
#define ldp_maf__tors_2_mt_er                                  (0x001D0957)
#define ip_tors_2_mt_er__n_32__maf                             (0x001F14B8)
#define ip_tors_2_mt__n_32                                     (0x001F14AC)
#define ldpm_n_32_37                                           (0x001D095E)
#define ldp_maf__tors_3_at_er                                  (0x001D0965)
#define ip_tors_3_at_er__n_32__maf                             (0x001F150C)
#define ip_tors_3_at__n_32                                     (0x001F1500)
#define ldpm_n_32_38                                           (0x001D096C)
#define ldp_maf__tors_3_mt_er                                  (0x001D0973)
#define ip_tors_3_mt_er__n_32__maf                             (0x001F1560)
#define ip_tors_3_mt__n_32                                     (0x001F1554)
#define ldpm_n_32_39                                           (0x001D097A)
#define ldp_maf__tors_4_at_er                                  (0x001D0981)
#define ip_tors_4_at_er__n_32__maf                             (0x001F15B4)
#define ip_tors_4_at__n_32                                     (0x001F15A8)
#define ldpm_n_32_40                                           (0x001D0988)
#define ldp_maf__tors_4_mt_er                                  (0x001D098F)
#define ip_tors_4_mt_er__n_32__maf                             (0x001F1608)
#define ip_tors_4_mt__n_32                                     (0x001F15FC)
#define ldpm_n_32_41                                           (0x001D0996)
#define ldp_maf__tors_5_at_er                                  (0x001D099D)
#define ip_tors_5_at_er__n_32__maf                             (0x001F165C)
#define ip_tors_5_at__n_32                                     (0x001F1650)
#define ldpm_n_32_42                                           (0x001D09A4)
#define ldp_maf__tors_5_mt_er                                  (0x001D09AB)
#define ip_tors_5_mt_er__n_32__maf                             (0x001F16B0)
#define ip_tors_5_mt__n_32                                     (0x001F16A4)
#define ldpm_n_32_31                                           (0x001D090A)
#define ldp_maf__tors_0_at_er                                  (0x001D0911)
#define ip_tors_0_at_er__n_32__maf                             (0x001F1314)
#define ip_tors_0_at__n_32                                     (0x001F1308)
#define ldpm_n_32_43                                           (0x001D0273)
#define ip_crlc_drv2_at_er__n_32                               (0x001E1802)
#define ip_fac_drv2_at_er__n_32                                (0x001E1DC2)
#define ldpm_n_32_44                                           (0x001D0278)
#define ip_crlc_drv2_mt_er__n_32                               (0x001E180A)
#define ip_fac_drv2_mt_er__n_32                                (0x001E1DCA)
#define ldp_n_32__fac_er                                       (0x001D0322)
#define ldp_maf__fac_er                                        (0x001D0329)
#define ip_fac_er__n__maf                                      (0x001D2657)
#define ldp_n_32__fac_igcfb                                    (0x001D0352)
#define ldp_maf__fac_igcfb                                     (0x001D0359)
#define ip_fac_igcfb__n__maf                                   (0x001D26EF)
#define ldp_n_32__mis_a_fac                                    (0x001D0663)
#define ldp_maf__mis_a_fac                                     (0x001D066A)
#define ip_mis_a_fac__n__maf                                   (0x001D3A6F)
#define ldp_temp_sub_cat__mis_a_obd                            (0x001D0A9C)
#define id_mis_a_obd_cat__temp_sub_cat                         (0x001D1C00)
#define cal_ldpm_n_7                                           (0x001D0D52UL)
#define cal_ldpm_maf_4                                         (0x001D037CUL)
#define ip_vls_sp_dly__n__maf                                  (0x001E0F2CUL)
#define ldpm_vls_dif_dly_i_1                                   (0x001D0752UL)
#define ip_t_dly_p__vls_dif_dly_i                              (0x001E34E4UL)
#define ip_t_dly_i__vls_dif_dly_i                              (0x001E34CCUL)
#define ldpm_maf_kgh_3                                         (0x001D0BFCUL)
#define ip_fac_dly_p__maf_kgh                                  (0x001E1DB6UL)
#define ip_crlc_dly_i__maf_kgh                                 (0x001E17F6UL)
#define ldp_maf_kgh__vls_down_crlc                             (0x001D0B1CUL)
#define id_vls_down_crlc__maf_kgh                              (0x001D1EBBUL)
#define ip_maf_lam_dly_i_max__n                                (0x001E29D8UL)
#define ip_maf_lam_dly_i_min__n                                (0x001E29E4UL)
#define ldpm_vls_down_1                                        (0x001D06B5)
#define ip_o2_cat_1__vls_down_1                                (0x001D3AE8)
#define ip_o2_cat_2__vls_down_2                                (0x001D3AEE)
#define ldp_cat_diag__fac_cat_diag                             (0x001D0C96)
#define ip_fac_cat_dly__cat_diag                               (0x001E1D72)
#define ldpm_n_32_29                                           (0x001D0605)
#define ip_maf_lam_cat_min__n                                  (0x001E29CC)
#define ip_maf_lam_cat_max__n                                  (0x001E29C0)
#define ldp_tam_dew_up__t_on_dew_up                            (0x001D076FUL)
#define ip_t_on_dew_up__tam_dew                                (0x001E00CEUL)
#define ldp_tam_dew_down__t_on_dew_down                        (0x001D0768UL)
#define ip_t_on_dew_down__tam_dew                              (0x001E00C8UL)
#define cal_ldpm_maf_11                                        (0x001D0834)
#define ip_ti_cop_nr_1_1__n__maf                               (0x001E05D2)
#define ip_ti_cop_nr_2_1__n__maf                               (0x001E0672)
#define ip_ti_cop_nr_3_1__n__maf                               (0x001E0712)
#define ip_ti_cop_nr_4_1__n__maf                               (0x001E07B2)
#define ip_ti_cop_nr_5_1__n__maf                               (0x001E0852)
#define ip_ti_cop_nr_1_2__n__maf                               (0x001E0622)
#define ip_ti_cop_nr_2_2__n__maf                               (0x001E06C2)
#define ip_ti_cop_nr_3_2__n__maf                               (0x001E0762)
#define ip_ti_cop_nr_4_2__n__maf                               (0x001E0802)
#define ip_ti_cop_nr_5_2__n__maf                               (0x001E08A2)
#define ip_ti_add_cop_step_2__n__maf                           (0x001E0522)
#define ldpm_n_3                                               (0x001D13C4UL)
#define ldpm_maf_12                                            (0x001D0783UL)
#define ip_t_seg_grd_st_2_aj__n__maf                           (0x001E3C48UL)
#define ip_t_seg_grd_end_aj__n                                 (0x001E3BF8UL)
#define ip_t_seg_grd_st_1_aj__n__maf                           (0x001E3C0CUL)
#define cal_ldpm_gear_1                                        (0x001D00F1UL)
#define id_t_dly_iga_aj_at__gear                               (0x001D1D61UL)
#define id_t_max_aj_at__gear                                   (0x001D1D79UL)
#define id_t_iga_inc_aj_at__gear                               (0x001D1D6DUL)
#define id_t_dly_iga_aj_mt__gear                               (0x001D1D67UL)
#define id_t_max_aj_mt__gear                                   (0x001D1D7FUL)
#define id_t_iga_inc_aj_mt__gear                               (0x001D1D73UL)
#define ldpm_n_32_2                                            (0x001D007DUL)
#define id_iga_lgrd_st_aj__n                                   (0x001D1742UL)
#define ldpm_n_32_53                                           (0x001D0446UL)
#define ldpm_maf_19                                            (0x001D0E76UL)
#define ip_iga_aj_ron_98__n__maf                               (0x001D2D22UL)
#define ip_iga_aj_ron_91__n__maf                               (0x001D2CF2UL)
#define ldp_n_32__pvs_av_lih_max                               (0x001D06DAUL)
#define ip_pvs_av_lih_max__n                                   (0x001E3132UL)
#define ip_cppwm_min__n__maf                                   (0x001E13D6UL)
#define ip_cppwm_min_cat_var__n__maf                           (0x001E14C6UL)
#define id_pvs_av_mon2__idx                                    (0x001D1C8FUL)
#define id_pvs_cru_mon2__idx                                   (0x001D1C99UL)
#define id_n_32_mon2__idx                                      (0x001D1C06UL)
#define id_tqi_msr_mon2__idx                                   (0x001D1E6FUL)
#define id_tqi_amt_mon2__idx                                   (0x001D1F3BUL)
#define id_tqi_sp_mon2__idx                                    (0x001D1E79UL)
#define id_t_tqi_mon2__idx                                     (0x001D1DA9UL)
#define id_tco_mon2__idx                                       (0x001D1DB9UL)
#define id_maf_mon2__idx                                       (0x001D1BF6UL)
#define id_iga_igc_mon2__idx                                   (0x001D1738UL)
#define id_iga_egr_mon2__idx                                   (0x001D172EUL)
#define id_t_iga_ch_mon2__idx                                  (0x001E118CUL)
#define id_abc_tqi_av_mon2__idx                                (0x001D1672UL)
#define id_abc_tqi_n_max_mon2__idx                             (0x001D167CUL)
#define id_state_iv_mon2__idx                                  (0x001E1148UL)
#define id_sf_1_mon2__idx                                      (0x001E1120UL)
#define id_sf_2_mon2__idx                                      (0x001E1134UL)
#define ldp_n_32_mon__tqi_max_mon2                             (0x001F1ED7UL)
#define ldp_pvs_max_mon__tqi_max_mon2                          (0x001F1EE0UL)
#define ip_tq_max_mon2                                         (0x001E0E30UL)
#define ldp_n_32_mon__tq_loss_mon2                             (0x001F1EB3UL)
#define ldp_tco_mon__tq_loss_mon2                              (0x001F1EBCUL)
#define ip_tq_loss_mon2                                        (0x001E0DF0UL)
#define ldp_n_32__iga_ref_mon2                                 (0x001D04DDUL)
#define ldp_maf__iga_ref_mon2                                  (0x001D04E6UL)
#define ip_iga_ref_mon2                                        (0x001D3198UL)
#define ldp_iga_dif_av__eff_iga_mon2                           (0x001D02DAUL)
#define ip_eff_iga_mon2                                        (0x001D24ECUL)
#define ldp_n_32__tqi_ref_mon2                                 (0x001D0A16UL)
#define ldp_maf__tqi_ref_mon2                                  (0x001D0A27UL)
#define ip_tqi_ref_mon2                                        (0x001E0EA4UL)
#define ldp_n_32__tqi_dif_max_mon2                             (0x001D09FAUL)
#define ldp_tqi_sp__tqi_dif_max_mon2                           (0x001D09FFUL)
#define ip_tqi_dif_max_mon2                                    (0x001E0E70UL)
#define ldp_tco__map_ini_ast_ofs                               (0x065E)
#define ip_map_ini_ast__tco_ofs                                (0x3014)
#define ldpm_n_21                                              (0x001D01DC)
#define ldpm_pvs_cru_1                                         (0x001D01E0)
#define ip_ac_neg_cru_ac__n__pvs_cru                           (0x001E1260)
#define ip_ac_neg_cru_resu__n__pvs_cru                         (0x001E1272)
#define ldpm_t_ctl_cru_1                                       (0x001D0315)
#define ip_fac_ctl_cru_deacc__t_ctl_cru                        (0x001D262F)
#define ip_fac_ctl_cru_rest__t_ctl_cru                         (0x001D2634)
#define ip_fac_ctl_cc_cru_ac__t_ctl_cru                        (0x001D2620)
#define ip_fac_ctl_cru_ac__t_ctl_cru                           (0x001D262A)
#define ip_fac_ctl_cc_cru_deacc__tctlcru                       (0x001D2625)
#define ldpm_vs_sp_dif_cru_1                                   (0x001D0D64)
#define ip_fac_lgrd_cru_tip__vs_sp_dif                         (0x001D2920)
#define ip_fac_lgrd_cru_rest__vs_sp_dif                        (0x001D291B)
#define ldp_vs_fil__pvs_max_cru                                (0x001D12B6)
#define ip_pvs_max_cru__vs_fil                                 (0x001E31F8)
#define ldpm_vs_sp_cru_1                                       (0x001D0DDA)
#define ldp_vs_dif_cru                                         (0x001D0DE6)
#define ip_t_rst_cru__vs_sp_cru                                (0x001E3B6E)
#define ip_fac_prop_cru__vs_sp_cru__vs_d                       (0x001E1F32)
#define ip_pvs_min_set_cru__vs_sp_cru                          (0x001E3200)
#define ldp_n_32                                               (0x001D06EF)
#define ip_pvs_dec_cru__n_32                                   (0x001E31CE)
#define id_n_max_cycnr__vs                                     (0x001D1C66UL)
#define ldpm_pvs_max_1                                         (0x001D1228)
#define ldpm_n_32_25                                           (0x001D06F5)
#define ip_pvs_dif_cr_neg__pvs_max__n                          (0x001D3B4C)
#define ip_pvs_dif_neg_fac__pvs_max__n                         (0x001D3BAC)
#define ldp_tps_dif_mtcpwm_p                                   (0x001D11B0UL)
#define ip_mtcpwm_p__tps_dif                                   (0x001E3078UL)
#define ldp_tps_dif_mtcpwm_i                                   (0x001D118CUL)
#define ip_mtcpwm_i__tps_dif                                   (0x001E3068UL)
#define ldp_tps_av_lih_dif__mtcpwm_i_fac                       (0x001D119EUL)
#define ip_mtcpwm_i_fac__tps_av_lih_dif                        (0x001D3A93UL)
#define ldp_tps_dif_grd_mtcpwm_d                               (0x001D117AUL)
#define ip_mtcpwm_d__tps_dif_grd                               (0x001E3058UL)
#define ldp_tps_sp_lih_dif__mtcpwm_add                         (0x001D1146UL)
#define ip_mtcpwm_add__tps_sp_lih_dif                          (0x001E3028UL)
#define ldp_vb_mtcpwm_vb_fac                                   (0x001D0678UL)
#define ip_mtcpwm_vb_fac__vb                                   (0x001D3A9BUL)
#define ldpm_n_4                                               (0x001D0EE8)
#define ldpm_maf_iga_1                                         (0x001D0F0A)
#define ip_iga_optm_tco_2__n__maf                              (0x001D30A8)
#define ip_iga_optm_tco_1__n__maf                              (0x001D2FE8)
#define ldp_maf__tqi_maf                                       (0x001D0A04)
#define ip_tqi_maf__n__maf                                     (0x001F1AF8)
#define ldpm_n_32_7_ofs                                        (0x0245)
#define ldpm_maf_1_ofs                                         (0x0250)
#define ip_cppwm_max__n__maf_ofs                               (0x12E6)

#endif
