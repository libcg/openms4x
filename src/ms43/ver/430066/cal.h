/* cal.h - MS430066 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430066_CAL_H
#define VER_430066_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D164C)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco                                      (0x001E046C)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1                                            (0x001D0600)
#define ldp_v_tia__tia                                         (0x001D098F)   /* axis of v_tia */
#define ldpm_vb_1                                              (0x001D0288)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb                                 (0x001D03A3)
#define ldp_vb__ivvthpwm                                       (0x001D0607)
#define ldpm_n_32_12                                           (0x001D0472)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is                                    (0x001D0504)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is                            (0x001D050E)   /* iga_base */
#define ldpm_n_32_7                                            (0x001D0263)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp                               (0x001D060C)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldp_isapwm__pvs_isa_isapwm                             (0x001D149C)   /* isa_load_and_pvs_calc */
#define ip_pvs_isa_isapwm__isapwm                              (0x001E3A22)   /* isa_load_and_pvs_calc */
#define ldp_pvs_cor_rpl__fac_pvs_isa                           (0x001D0EBA)   /* isa_load_and_pvs_calc */
#define ldp_n_32__fac_pvs_isa                                  (0x001D03C5)   /* isa_load_and_pvs_calc */
#define ip_fac_pvs_isa__pvs_cor_rpl__n                         (0x001D2AD8)   /* isa_load_and_pvs_calc: map over pvs_cor_rpl x v_40080 */
#define ldp_isapwm__fac_pq_isa                                 (0x001D0E9A)   /* isa_load_and_pvs_calc */
#define ip_fac_pq_isa__isapwm                                  (0x001D2AD4)   /* isa_load_and_pvs_calc */
#define ldpm_n_32_1                                            (0x001D0825)   /* vls_diag */
#define ldpm_tam_dew_1                                         (0x001D0843)   /* teg_dew_model */
#define ldp_n_dif_spi__isapwm_n_sp_add_s                       (0x001D05B5)   /* map_sched_rr */
#define ldpm_maf_add_cor_1                                     (0x001D027B)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr                               (0x001D0B1A)   /* rough_road_detect */
#define ldp_toil__tmag                                         (0x001D09A0)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron                              (0x001D043E)   /* map_sched_rr */
#define ldpm_toil_2                                            (0x001D02EB)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra                                   (0x001D0377)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco                                   (0x001D042D)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag                                  (0x001D03A7)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max                              (0x001D03DF)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is                                (0x001D0439)   /* map_sched_rr */
#define ldp_tia__isapwm_tia_add                                (0x001D05DF)   /* map_sched_rr */
#define ldpm_tia_1                                             (0x001D05E4)   /* map_sched_rr */
#define ldpm_tco_17                                            (0x001D0338)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8                                             (0x001D04D0)   /* map_sched_rr */
#define ldp_tco__n_max_inf                                     (0x001D071D)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2                                (0x001D073F)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco                                   (0x001D0426)   /* map_sched_rr */
#define ldp_tco__tmag                                          (0x001D09AB)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu                                    (0x001D03BA)   /* map_sched_rr */
#define ldpm_tco_10                                            (0x001D06A6)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag                        (0x001D041A)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag                                  (0x001D03AC)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max                              (0x001D03E4)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is                                (0x001D0434)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi                                   (0x001D03EE)   /* map_sched_rr */
#define ldpm_tco_16                                            (0x001D05F2)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var                                (0x001D0423)   /* map_sched_rr */
#define ldpm_tco_7                                             (0x001D090B)   /* map_sched_rr */
#define ldpm_tco_1                                             (0x001D092F)   /* map_sched_rr */
#define ldpm_tco_4                                             (0x001D01FD)   /* map_sched_rr */
#define ldpm_tco_9                                             (0x001D08C2)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa                                (0x001D01A8)   /* sa_diag */
#define ldpm_tco_18                                            (0x001D094A)   /* map_sched_rr */
#define ldp_tco__thd_er                                        (0x001D0400)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc                               (0x001D0195)   /* iga_puc_deacc */
#define ldpm_tco_19                                            (0x001D0535)   /* iga_tco_ch */
#define ldpm_tco_6                                             (0x001D0365)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add                              (0x001D05EB)   /* map_sched_rr */
#define ldpm_tco_st_9                                          (0x001D0318)   /* teg_dew_model */
#define ldp_tco_st__dist                                       (0x001D02D9)   /* dist_min_calc */
#define ldpm_tco_st_4                                          (0x001D0341)   /* map_sched_rr, t_dly_tco_calc */
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0D3C)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0D4E)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D16AC)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D03D2)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D10F8)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D17A2)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D1178)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D137A)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D1222)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0ED4)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D1720)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D173E)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D11A8)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0E1C)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0F78)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0F0C)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1770)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D1782)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D1086)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0DBC)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D07C8)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0F02)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D037C)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D166E)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0DAA)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D0509)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D0515)   /* iga_base */
#define ldpm_maf_13                                            (0x001D163A)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D0612)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D04D5)   /* iga_base */
#define ldpm_maf_20                                            (0x001D0618)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D03B1)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D0204)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F2BE6)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D1678)
#define ip_teg__v_teg                                          (0x001F0934)
#define ip_cps_vb_add__vb                                      (0x001E195E)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D28D4)
#define ip_tia__v_tia                                          (0x001E0FA9)
#define ip_ti_add_dly__vb                                      (0x001E074E)
#define ldp_v_toil__toil                                       (0x001D09B6)
#define ip_toil__v_toil                                        (0x001E1025)
#define ldpm_tco_3                                             (0x001D032F)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001E0138)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D018C)
#define id_t_sav_on__tco_st                                    (0x001E1470)
#define ldp_tco__t_sap_on                                      (0x001D0183)
#define id_t_sap_on__tco_st                                    (0x001E1460)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001F06FE)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001F06BE)
#define ldpm_tco_st_7                                          (0x001D07F3)
#define ldpm_km_ctr_1                                          (0x001D0C02)
#define ldp_cppwm__cppwm_cps                                   (0x001D0C64)
#define ip_cppwm_cps__cppwm                                    (0x001E1594)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D1366)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D0719)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D3C91)
#define ip_n_max_diag__pvs_av                                  (0x001D3C8B)
#define ip_ivvthpwm__tmag__vb                                  (0x001D3854)
#define id_n_max_lgrd__gear                                    (0x001E1240)
#define id_n_max_lgrd_at__gear                                 (0x001E124C)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E054C)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E057C)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E0494)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E04C4)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D2B68)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3C93)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3C97)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3CA3)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D3C8E)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D3CAF)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D280E)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2C23)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D3822)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2F1D)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2F0D)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2F5D)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D36BA)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2E2F)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D3850)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D266F)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D26EF)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D26AF)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D272F)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D2862)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2A94)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0FC1)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D2A67)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3AE2)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2C15)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1E6B)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D2A57)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D39CE)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2BB1)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2C47)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2C57)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D36B4)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D1942)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2C01)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0D31)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0D39)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0F21)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0F19)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0F29)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2C1D)   /* map_sched_rr */
#define ip_ti_tco_ch__tco                                      (0x001E0D89)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco                                   (0x001E0D91)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr                           (0x001E0E99)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr                        (0x001E0EB9)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down (0x001E1F72)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up     (0x001E1FF2)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf                              (0x001E29FE)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh                                 (0x001E20A6)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh                                 (0x001E20E2)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor                                  (0x001E290E)   /* cp_lam_cor */
#define ip_dist_min__tco_st                                    (0x001E1E5A)   /* dist_min_calc */
#define ip_isapwm_at__tco                                      (0x001E243E)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia                                 (0x001E282E)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo                              (0x001E284E)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb                                   (0x001D28A8)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps                          (0x001E2522)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil                               (0x001E2842)   /* map_sched_rr */
#define ip_isapwm__tco                                         (0x001E22D2)   /* map_sched_rr */
#define ip_isapwm_acin__tco                                    (0x001E234E)   /* map_sched_rr */
#define ip_isapwm_dri__tco                                     (0x001E2532)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco                                (0x001E253E)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco                                   (0x001E1550)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco                            (0x001E25B2)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco                            (0x001E25BE)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia                                 (0x001E2836)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av                                 (0x001D2C67)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F28CC)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F28C4)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D2A8E)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E25DE)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1F02)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1F5A)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1EF6)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1F66)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E362A)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E1544)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E3666)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001E0268)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001E0288)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001E0280)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001E0260)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int                        (0x001E2D04)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf                            (0x001E3EC6)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf                            (0x001E3ECE)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf                            (0x001F0100)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf                            (0x001F0108)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf                               (0x001E3DC6)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf                               (0x001E3E46)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf                               (0x001F0000)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf                               (0x001F0080)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh                               (0x001E2A30)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st                                (0x001D1E1F)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E06E5)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E06CC)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F2B74)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E14D0)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D28A2)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D383E)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F164C)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F1634)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F163C)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F1434)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F14B4)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F1534)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F15B4)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E2286)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2ED5)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2ED9)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2F81)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2FC5)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E1480)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E3C9E)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3CB7)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E3682)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D18CE)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D35F4)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D3674)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D3634)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D27CA)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E136C)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E3CA6)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E137C)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001F0310)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E135C)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E3C14)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001F0350)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001F0390)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F1E64)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D2667)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E03EC)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E042C)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E186E)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D18E6)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D0094)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E0488)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F2D34)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2BC1)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D087F)
#define ldpm_tco_14                                            (0x001D0978)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D0878)
#define ldpm_tco_st_10                                         (0x001D0981)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0ED9)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0EF1)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E0634)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D18F0)
#define id_n_hys_min_puc__vs__gear                             (0x001D1CF8)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1D10)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1C98)
#define id_t_max_ls__tco_st                                    (0x001D1E59)
#define ldp_f3BD0C                                             (0x001D08D1)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define ip_ti_amp_cor__fac_amp                                 (0x001F13A4)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define ldp_n_grd__isapwm_d_is                                 (0x001D05A4)   /* isa_idle_pid_update axis over (eng_rpm_accel + 0x80) */
#define ip_isapwm_d_is__n_grd                                  (0x001D383A)   /* isa_idle_pid_update curve read into isapwm_d_is */
#define ldpm_n_dif_cor_2                                       (0x001D111E)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_neg_i_is__n_dif_kor                          (0x001E260E)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ip_isapwm_pos_i_is__n_dif_cor                          (0x001E261E)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ldp_n_dif_cor__isapwm_p_is                             (0x001D1130)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_p_is__n_dif_cor                              (0x001D3844)   /* isa_idle_pid_update curve read into isapwm_p_is */
#define ldpm_tco_2                                             (0x001D061B)   /* teg_model_update axis over tco */
#define ip_lamb_ch_max_sa__tco                                 (0x001E2A40)   /* teg_model_update curve, the lamb_ch upper limit */
#define ip_lamb_ch_min_sa__tco                                 (0x001E2A50)   /* teg_model_update curve, the lamb_ch lower limit */
#define ldp_n__tps_max_tps_ratio_diag                          (0x001D0A80)   /* thr_pos_plaus_diag axis over n_32 */
#define ip_tps_max_tps_ratio_diag__n                           (0x001F2264)   /* thr_pos_plaus_diag curve, the tps_av_1_lo_u8/tps_av_2_lo_u8 limit */
#define ldpm_n_32_28                                           (0x001D01B8)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldpm_maf_sub_diag_1                                    (0x001D01C5)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define id_tco_sp_ect_acin__n__maf_sub                         (0x001D1ED3)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define id_tco_sp_ect__n__maf_sub                              (0x001D1E8B)   /* eng_thermal_rpm_limit map read into tco_sp */
#define ldp_n_32__ectpwm_add                                   (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldp_n__thd_er_is_diag                                  (0x001D1716)   /* eng_rough_run_segment_calc map axis over n_engine */
#define ldp_maf__thd_er_is_diag                                (0x001D08B0)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define ip_thd_er_is_diag__n__maf                              (0x001F1244)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define ldp_tco_sp__ectpwm_add                                 (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define id_ectpwm_add__n__tco_sp                               (0x001D18F6)   /* eng_thermal_rpm_limit map read into v_40181 */
#define ldp_tco_dif__ectpwm_p                                  (0x001D0306)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define ip_ectpwm_p__tco_dif                                   (0x001D2633)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define ip_ectpwm_i__tco_dif                                   (0x001D262B)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define ldp_n_32_mon__maf_sub_mon                              (0x001F2BC2)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_av_mon__maf_sub_mon                            (0x001F2BCB)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_maf_sub_mon                                         (0x001F2CB4)   /* mon_l2_maf_error_check map */
#define ldp_tps_av_mon__fac_tps_isa_mon                        (0x001F2B9F)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_fac_tps_isa_mon                                     (0x001F2C6C)   /* mon_l2_maf_error_check curve (divisor scale) */
#define ldp_n_32_mon__pq_main_col_tq                           (0x001F2BD4)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_sum_av_mon__pq_main_col                        (0x001F2BDD)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_pq_main_col_tq_mon                                  (0x001F2CF4)   /* mon_l2_maf_error_check map */
#define ldp_isapwm__fac_pq_isa_mon                             (0x001F2C56)   /* mon_l2_maf_error_check axis over idle_tq_reserve */
#define ip_fac_pq_isa_mon                                      (0x001F2C68)   /* mon_l2_maf_error_check curve (read twice) */
#define ldp_pq_turb_sys_mon__fac_pq_isa                        (0x001F2BB8)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_maf_max_isa_mon                                     (0x001F2E0A)   /* mon_l2_maf_error_check curve (muldiv factor) */
#define ldp_maf_sub__maf_sub_mmv_thd_mon                       (0x001F2BBF)   /* mon_l2_maf_error_check axis over the high byte */
#define ip_maf_sub_mmv_thd_mon                                 (0x001F2CB2)   /* mon_l2_maf_error_check curve (subtracted from the high byte) */
#define ldp_n_32__iga_ref_mon                                  (0x001F2BA6)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__iga_ref_mon                                   (0x001F2BAF)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_iga_ref_mon                                         (0x001F2C72)   /* mon_l2_ign_tq_limit map */
#define ldp_iga_dif_av__eff_iga_mon                            (0x001F2B96)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define ip_eff_iga_mon                                         (0x001F2C60)   /* mon_l2_ign_tq_limit curve */
#define ldp_n_32__tqi_ref_mon                                  (0x001F2C3F)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__tqi_ref_mon                                   (0x001F2C50)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_tqi_ref_mon                                         (0x001F2DCA)   /* mon_l2_ign_tq_limit map, the factor */
#define ldp_n_32__tqi_dif_max_mon                              (0x001F2C35)   /* mon_l2_tqi_av_check axis over mon_l2_rpm_cmp */
#define ldp_tqi_sp__tqi_dif_max_mon                            (0x001F2C3A)   /* mon_l2_tqi_av_check axis over v_406AD */
#define ip_tqi_dif_max_mon                                     (0x001F2DBA)   /* mon_l2_tqi_av_check map, the threshold tqi_dif_max_mon */
#define ldp_n_32_mon__tqi_max_mon                              (0x001F2C11)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_pvs_max_mon__tqi_max_mon                           (0x001F2C1A)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define ip_tq_max_mon                                          (0x001F2D7A)   /* mon_l2_load_limit_step first map */
#define ldp_n_32_mon__tq_loss_mon                              (0x001F2BED)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_tco_mon__tq_loss_mon                               (0x001F2BF6)   /* mon_l2_load_limit_step axis over tco_mon */
#define ip_tq_loss_mon                                         (0x001F2D3A)   /* mon_l2_load_limit_step second map */
#define ip_lam_i_is_2__n__maf                                  (0x001D38F0)   /* f_5BE52 map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ip_lam_i_is_1__n__maf                                  (0x001D38EC)   /* f_5BE52 map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p_is__n__maf                                (0x001D3934)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ldpm_n_32_30                                           (0x001D06AF)   /* lam_adapt_limits_update axis over n_32 */
#define ip_maf_ti_ad_max__n                                    (0x001D3AEA)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define ip_maf_ti_ad_min__n                                    (0x001D3AF0)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define ip_lam_pos_p_is__n__maf                                (0x001D3978)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ip_lam_i_2__n__maf                                     (0x001D38AC)   /* f_5BFEA map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ldpm_n_32_21                                           (0x001D064C)   /* lam_bank_trim_clamp_step axis over n_32 */
#define ip_maf_dly_ad_min__n                                   (0x001E2CF8)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define ip_maf_dly_ad_max__n                                   (0x001E2CEC)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define ip_lam_i_1__n__maf                                     (0x001D386C)   /* f_5BFEA map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p__n__maf                                   (0x001D38F4)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ip_lam_pos_p__n__maf                                   (0x001D3938)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ldp_n_32__iga_ch_is                                    (0x001D04B2)   /* iga_corr_curve_update curve axis over n_32 */
#define ip_iga_ch_is__n                                        (0x001D2DFD)   /* iga_corr_curve_update curve over n_32 */
#define ldpm_n_32_26                                           (0x001D048E)   /* iga_corr_curve_update map axis over n_32 */
#define ldpm_maf_10                                            (0x001D0497)   /* iga_corr_curve_update map axis over maf_hi8 */
#define ip_iga_ch__n__maf                                      (0x001D2D3D)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define ip_iga_ch_cat_var__n__maf                              (0x001D2DBD)   /* iga_corr_curve_update map read */
#define ldp_tco_st__t_ch_dew_max                               (0x001D07C2)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define ip_t_ch_dew_max__tco_st                                (0x001E3C94)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define ldpm_n_32_27                                           (0x001D0799)   /* opstate_fan_or_aux_req axis over n_32 */
#define ip_pvs_min_at_2_ef__n_32                               (0x001D3E5C)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define ip_pvs_min_at_3_ef__n_32                               (0x001E0000)   /* ... gear_ef 3 */
#define ip_pvs_min_at_4_ef__n_32                               (0x001E0005)   /* ... gear_ef 4 */
#define ip_pvs_min_at_5_ef__n_32                               (0x001E000A)   /* ... gear_ef 5 and 6 */
#define ip_pvs_min_at_1_ef__n_32                               (0x001D3E57)   /* ... other gear_ef */
#define ip_pvs_min_mt_2_ef__n_32                               (0x001E0014)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define ip_pvs_min_mt_3_ef__n_32                               (0x001E0019)   /* ... gear 3 */
#define ip_pvs_min_mt_4_ef__n_32                               (0x001E001E)   /* ... gear 4 */
#define ip_pvs_min_mt_5_ef__n_32                               (0x001E0023)   /* ... gear 5 */
#define ip_pvs_min_mt_1_ef__n_32                               (0x001E000F)   /* ... other gear */
#define ldp_n_32__n_max_cycnr_diag                             (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define id_n_max_cycnr_diag__n                                 (0x001D1D33)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define ldp_tia__n_vim_tia                                     (0x001D0748)   /* disa_flap_ctrl_update axis over tia */
#define ip_n_vim_tia__tia                                      (0x001E3672)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define ldp_n_vim__pvs_fl_vim                                  (0x001D0B8A)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define id_pvs_fl_vim__n_vim                                   (0x001D1D8B)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define ldpm_n_vim_1                                           (0x001D0B9C)   /* disa_flap_ctrl_update y axis over v_411BC */
#define ldp_maf__vim_pl                                        (0x001D0BAE)   /* disa_flap_ctrl_update x axis over v_411BA */
#define id_vim_pl__n_vim__maf                                  (0x001D1F5D)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define id_vim_fl__n_vim                                       (0x001D1F55)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define ldpm_n_32_6                                            (0x001D062D)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define ldp_tps_av__maf_1_diag                                 (0x001D1200)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define ip_maf_1_diag__n__tps_av                               (0x001E2AE0)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define id_saf_kgh_diag_min__n__maf                            (0x001D1DDB)   /* sa_diag_flow_fsm */
#define id_saf_kgh_diag_max__n__maf                            (0x001D1D9B)   /* sa_diag_flow_fsm */
#define ldpm_maf_kgh_6                                         (0x001D15A2)   /* f_5CD9E axis over maf_kgh */
#define ip_t_dly_puc__maf_kgh                                  (0x001E3DA6)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define ip_t_dly_sap__maf_kgh                                  (0x001E3DB6)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define ip_t_dly_hst__maf_kgh                                  (0x001E3D66)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define ip_fac_lam_dly__n__maf                                 (0x001E2172)   /* f_5CD9E map read */
#define ip_t_vls_cyc_afl_max__n__maf                           (0x001E036C)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ip_t_vls_cyc_afr_max__n__maf                           (0x001E03AC)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ldp_n__o2_int_max_at                                   (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define ldp_maf__o2_int_max_at                                 (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over maf_high_byte */
#define id_o2_int_max_at__n__maf                               (0x001E1274)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define id_o2_int_max_mt__n__maf                               (0x001E12BC)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define ldp_vls_cat_o2_sum__o2_cat_int_m                       (0x001D138C)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define ip_o2_cat_int_max__vls_cat_o2_su                       (0x001D3CCB)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define ldpm_n_32_24                                           (0x001D02E2)
#define ldpm_n_32_22                                           (0x001D0350)
#define ldpm_cam_dif_ctl_x_1                                   (0x001D07CD)
#define ldpm_dly_ivvt_y_1                                      (0x001D07D6)
#define ldpm_n_32_47                                           (0x001D09C7)
#define ip_toil_max_ivvt_diag__n                               (0x001E103B)
#define ip_toil_min_ivvt_diag__n                               (0x001E103F)
#define ldp_vel_drift__ivvthpwm_cor_ad                         (0x001D008D)
#define id_ivvthpwm_cor_ad__vel_drift                          (0x001D1992)

/* from ee_records.c */
#define ldpm_n_15                                              (0x001D123E)
#define ip_maf_max_cyl_lam__n                                  (0x001D39F8)
#define ip_maf_max_cyl_lam_ad__n                               (0x001D39FE)
#define ip_maf_min_cyl_lam__n                                  (0x001D3A84)
#define ip_maf_min_cyl_lam_ad__n                               (0x001D3A8A)

/* from fault_monitor.c */
#define ip_gain_knk__n                                         (0x001D2CA1)

/* from fuel.c */
#define ldpm_n_2                                               (0x001D106A)
#define ldpm_maf_3                                             (0x001D17B4)
#define ip_ti_tco_2_is_ivvt__n__maf                            (0x001F199C)
#define ip_ti_tco_1_is_ivvt__n__maf                            (0x001F1654)
#define ldpm_n_11                                              (0x001D0B68)
#define ldpm_maf_8                                             (0x001D17C2)
#define ip_ti_tco_2_pl_ivvt_1__n__maf                          (0x001F19E4)
#define ip_ti_tco_1_pl_ivvt_1__n__maf                          (0x001F169C)
#define ip_ti_tco_2_pl_ivvt_2__n__maf                          (0x001F1B64)
#define ip_ti_tco_1_pl_ivvt_2__n__maf                          (0x001F181C)
#define ldpm_ti_tot_2                                          (0x001D156C)
#define ip_soi_tco_2_is__n__ti                                 (0x001E00C4)
#define ip_soi_tco_1_is__n__ti                                 (0x001E0050)
#define ldpm_n_1                                               (0x001D157A)
#define ldpm_ti_tot_1                                          (0x001D158C)
#define ip_soi_tco_2_pl__n__ti                                 (0x001E00E8)
#define ip_soi_tco_1_pl__n__ti                                 (0x001E0074)
#define ldpm_tco_21                                            (0x001D01DA)
#define id_ti_tco_neg_wf__tco                                  (0x001D1F1B)
#define id_ti_tco_pos_wf__tco                                  (0x001D1F23)
#define ldpm_n_32_49                                           (0x001D01D1)
#define id_ti_inc_wf__n                                        (0x001E14F8)
#define id_ti_dec_wf__n                                        (0x001E14E8)
#define ldp_tco_ex__n_ecf                                      (0x001D070C)
#define ip_n_ecf__tco_ex                                       (0x001D3C7A)
#define ldp_n_ecf__n_ecf_min_accin                             (0x001D00C2)
#define id_n_ecf_min_accin__n_ecf                              (0x001D1CD8)
#define tbl_ldpm_temp_mmv_sub_cat_1                            (0x001D0040)
#define ip_n_ecf_temp_cat__temp_cat                            (0x001D3C80)
#define ldp_vs__n_ecf_vs_cor                                   (0x001D0713)
#define ip_n_ecf_vs_cor__vs                                    (0x001D3C86)
#define ldp_n_ecf_cor_fil__n_perc_ecf                          (0x001D0733)
#define ip_n_perc_ecf__n_ecf_cor_fil                           (0x001D3CA9)
#define ldp_ecfpwm_ecf__isapwm_ecf_add                         (0x001D05A9)
#define ip_isapwm_ecf_add__ecfpwm                              (0x001E25CA)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11F2)
#define ip_759C6                                               (0x001D39C2)

/* from load_model.c */
#define ldpm_n_32_16                                           (0x001D002CUL)
#define ldpm_n_32_10                                           (0x001D06B6UL)
#define ldpm_map_1                                             (0x001D124CUL)
#define id_map_grd_iga_tra__n                                  (0x001F2B84UL)
#define id_map_grd_tra_knk__n                                  (0x001F2B8CUL)
#define ip_maf_vo_1__map__n                                    (0x001E2D68UL)
#define ip_maf_vo_2__map__n                                    (0x001E2E28UL)
#define ip_maf_vo_3__map__n                                    (0x001E2EE8UL)
#define ip_maf_vo_4__map__n                                    (0x001E2FA8UL)
#define ip_maf_vo_5__map__n                                    (0x001E3068UL)
#define ip_maf_vo_6__map__n                                    (0x001E3128UL)
#define ip_maf_vo_7__map__n                                    (0x001E31E8UL)
#define ip_maf_vo_8__map__n                                    (0x001E32A8UL)

/* from opstate.c */
#define ldp_n_32__maf_mmv_pu                                   (0x001D069F)
#define ip_maf_mmv_pu__n                                       (0x001D3ADC)
#define tbl_ldp_n_32__deacc_n                                  (0x001D0031)
#define ldpm_n_32_45                                           (0x001D0086)
#define id_t_slow_pu_iga__n                                    (0x001D1E5F)
#define id_t_slow_pu_isa__n                                    (0x001D1E65)
#define id_isapwm_slow_pu__n                                   (0x001E1234)
#define ldpm_toil_3                                            (0x001D0036)
#define id_dly_st_ivvt__toil                                   (0x001D18EA)
#define ldpm_tco_st_6                                          (0x001D0235)
#define ip_cam_sp_add_in_ch_2_is_at__tco                       (0x001D2032)
#define ip_cam_sp_add_ex_ch_2_is_at__tco                       (0x001D1FF2)
#define ip_cam_sp_add_in_ch_2_is_mt__tco                       (0x001D2052)
#define ip_cam_sp_add_ex_ch_2_is_mt__tco                       (0x001D2012)
#define ip_cam_sp_add_cat_pl_ex__tco_st_                       (0x001D1FD2)
#define tbl_ldpm_tco_st_2                                      (0x001D0161)
#define ip_t_ch_2_n_sp__tco_st__km_ctr                         (0x001E3C54)
#define ldpm_tco_st_3                                          (0x001D02F4)
#define ip_dri_n_sp_add_ch_2__tco_st__km                       (0x001E1F0E)
#define ip_n_sp_add_ch_2__tco_st__km_ctr                       (0x001E35C6)
#define id_pvs_fl_ivvt__n                                      (0x001D1D7B)
#define id_pvs_fl__n                                           (0x001D1D6B)
#define ldpm_pvs_max_2                                         (0x001D0792)
#define ip_pvs_grd_max_neg_er__pvs_max                         (0x001D3E4B)
#define tbl_ldpm_n_32_16                                       (0x001D002C)
#define id_pvs_grd_iga_tra__n                                  (0x001D1D93)
#define ldpm_n_32_23                                           (0x001D0071)
#define id_pvs_grd_tra_knk__n                                  (0x001D1D97)
#define ip_pvs_grd_max_pos_er__pvs_max                         (0x001D3E51)

/* from scheduler.c */
#define ldp_vs__fac_iga_tra_gear                               (0x001D0380)   /* vs axis (y) of ip_fac_iga_tra_gear__gear__vs */
#define ip_fac_iga_tra_gear__gear__vs                          (0x001D281A)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define ldpm_fac_amp_1                                         (0x001D1230UL)
#define ip_n_min_diag_sa__fac_amp                              (0x001D3C9DUL)
#define ip_maf_kgh_max_diag_sa__fac_amp                        (0x001E2D20UL)
#define ip_maf_min_diag_sa__fac_amp                            (0x001D3A90UL)

/* from speed_limits.c */
#define ldpm_gear_3                                            (0x001D00DF)   /* axis over gear */
#define id_n_max_at__gear                                      (0x001D1D28)   /* automatic: curve into n_max */
#define id_n_max_max_at__gear                                  (0x001D1D37)   /* automatic: curve into n_max_max */
#define id_n_max_mt__gear                                      (0x001D1D43)   /* manual: curve into n_max */
#define id_n_max_max_mt__gear                                  (0x001D1D3D)   /* manual: curve into n_max_max */
#define ldp_n_vs_cru__gear                                     (0x001D0B2E)   /* axis over v_4082A */
#define id_gear__n_vs_cru                                      (0x001D196C)   /* curve: detected gear */
#define id_n_max_vs_max_at__gear                               (0x001E1258)   /* automatic: rpm ceiling curve */
#define id_n_max_vs_max_mt__gear                               (0x001E1264)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define ldp_ecfpwm_ecf__temp_ecf_up_1                          (0x001D0835)
#define ldp_ecfpwm_ecf__temp_ecf_up_2                          (0x001D083C)
#define ldp_saf_kgh__temp_sap_up                               (0x001D16D0)
#define ldpm_n_17                                              (0x001D0C94)
#define ldpm_maf_17                                            (0x001D0CA6)
#define ip_temp_sp_tco__n__maf                                 (0x001E05AC)
#define ip_temp_sp_toil__n__maf                                (0x001E05EC)
#define ldpm_temp_sp_toil_dif_1                                (0x001D0CD4)
#define ip_temp_fac_toil__temp_sp_toil_d                       (0x001E0544)
#define ip_temp_wall_fac_toil__temp_sp_t                       (0x001E06B0)
#define ip_crlc_fac_toil__tempsptoildif                        (0x001D24A0)
#define ip_crlc_wall_fac_toil__tmptoildi                       (0x001D24D4)
#define ldpm_maf_kgh_17                                        (0x001D0C82)
#define ip_temp_sub_puc_up_1__maf_kgh                          (0x001F0B8C)
#define ip_temp_sub_puc_up_2__maf_kgh                          (0x001F0B9C)
#define ip_temp_sub_wall_puc_up_1__maf_k                       (0x001F0DAC)
#define ip_temp_sub_wall_puc_up_2__maf_k                       (0x001F0DBC)
#define ldpm_fac_ti_dif_i_1                                    (0x001D085A)
#define ldpm_iga_dif_1                                         (0x001D0867)
#define ldpm_vs_17                                             (0x001D0886)
#define ldpm_maf_int_puc_temp_sub_1                            (0x001D0C70)
#define ldpm_maf_kgh_18                                        (0x001D0CB8)
#define ip_crlc_dew_wall_down__maf_kgh                         (0x001D2494)
#define ip_crlc_dew_wall_up__maf_kgh                           (0x001D249A)
#define ip_temp_fac_maf_fac_ti_dif__maf                        (0x001E04F4)
#define ip_temp_fac_maf_iga_dif__maf                           (0x001E04FC)
#define ip_temp_fac_maf_vs__maf                                (0x001E0504)
#define ip_temp_wall_fac_maf_fac_ti_dif_                       (0x001E0660)
#define ip_temp_wall_fac_maf_iga_dif__ma                       (0x001E0668)
#define ip_temp_wall_fac_maf_vs__maf                           (0x001E0670)
#define ip_crlc_dec_puc_up_1__maf_int_pu                       (0x001E196E)
#define ip_crlc_dec_puc_up_2__maf_int_pu                       (0x001E198E)
#define ip_crlc_dec_up_1__n__maf                               (0x001E19AE)
#define ip_crlc_dec_up_2__n__maf                               (0x001E1A2E)
#define ip_crlc_inc_up_1__n__maf                               (0x001E1ACA)
#define ip_crlc_inc_up_2__n__maf                               (0x001E1B4A)
#define ip_crlc_wall_dec_puc_up_1__maf_i                       (0x001E1BCA)
#define ip_crlc_wall_dec_puc_up_2__maf_i                       (0x001E1BEA)
#define ip_crlc_wall_dec_up_1__n__maf                          (0x001E1C0A)
#define ip_crlc_wall_dec_up_2__n__maf                          (0x001E1C8A)
#define ip_crlc_wall_inc_up_1__n__maf                          (0x001E1D0A)
#define ip_crlc_wall_inc_up_2__n__maf                          (0x001E1D8A)
#define ip_temp_ecf_up_1__ecfpwm_ecf__ma                       (0x001F0954)
#define ip_temp_ecf_up_2__ecfpwm_ecf__ma                       (0x001F099C)
#define ip_temp_fac_ti_dif_up__n__fac_ti                       (0x001F09E4)
#define ip_temp_iga_dif_up__n__iga_dif_i                       (0x001F0AA4)
#define ip_temp_sap_up__saf_kgh__maf_kgh                       (0x001F0B04)
#define ip_temp_sub_ivvt_fl_up_1__n                            (0x001F0B4C)
#define ip_temp_sub_ivvt_fl_up_2__n                            (0x001F0B6C)
#define ip_temp_sub_up_1__n__maf                               (0x001F0BAC)
#define ip_temp_sub_up_2__n__maf                               (0x001F0C2C)
#define ip_temp_sub_vs_up_1__n__vs                             (0x001F0CAC)
#define ip_temp_sub_vs_up_2__n__vs                             (0x001F0D0C)
#define ip_temp_sub_wall_ivvt_fl_up_1__n                       (0x001F0D6C)
#define ip_temp_sub_wall_ivvt_fl_up_2__n                       (0x001F0D8C)
#define ip_temp_sub_wall_up_1__n__maf                          (0x001F0DCC)
#define ip_temp_sub_wall_up_2__n__maf                          (0x001F0E4C)
#define ip_temp_sub_wall_vs_up_1__n__vs                        (0x001F0ECC)
#define ip_temp_sub_wall_vs_up_2__n__vs                        (0x001F0F2C)
#define ip_temp_wall_ecf_up_1__ecfpwm_ec                       (0x001F0F8C)
#define ip_temp_wall_ecf_up_2__ecfpwm_ec                       (0x001F0FD4)
#define ip_temp_wall_fac_ti_dif_up__n__f                       (0x001F101C)
#define ip_temp_wall_iga_dif_up__n__iga_                       (0x001F10DC)
#define ip_temp_wall_sap_up__saf_kgh__ma                       (0x001F113C)

/* from throttle_adapt.c */
#define ldpm_n_32_3                                            (0x001D05C1)   /* axis over n_32 */
#define ldpm_pvs_3                                             (0x001D180C)   /* axis over pvs */
#define ip_tps_sp_pvs__pvs__n                                  (0x001F24DC)   /* map, added to tps_sp_pvs_add_low_n */
#define ldpm_pvs_2                                             (0x001D114A)   /* axis over pvs */
#define ip_isapwm_pvs__pvs__n                                  (0x001E262E)   /* map, added to isapwm_pvs_add_low_n */

/* from vanos.c */
#define ip_td_pc__vb                                           (0x001F0924)   /* lv_ign_coil set */
#define ip_td_300__vb                                          (0x001F08F4)

/* from vanos_main.c */
#define id_sum_cam_ad__toil                                    (0x001D1E23)
#define ldpm_n_13                                              (0x001D0C2E)
#define ldpm_maf_ivvt_1                                        (0x001D0C3C)
#define ip_cam_sp_tco_2_in_is__n__maf_iv                       (0x001D2368)
#define ip_cam_sp_tco_1_in_is__n__maf_iv                       (0x001D2180)
#define ip_cam_sp_tco_2_ex_is__n__maf_iv                       (0x001D2274)
#define ip_cam_sp_tco_1_ex_is__n__maf_iv                       (0x001D208C)
#define ldpm_n_5                                               (0x001D0C0C)
#define ip_cam_sp_tco_2_in_fl__n                               (0x001D2358)
#define ip_cam_sp_tco_1_in_fl__n                               (0x001D2170)
#define ip_cam_sp_tco_2_ex_fl__n                               (0x001D2264)
#define ip_cam_sp_tco_1_ex_fl__n                               (0x001D207C)
#define ldpm_maf_ivvt_2                                        (0x001D0C4A)
#define ip_cam_sp_tco_2_in_pl__n__maf_iv                       (0x001D238C)
#define ip_cam_sp_tco_1_in_pl__n__maf_iv                       (0x001D21A4)
#define ip_cam_sp_tco_2_ex_pl__n__maf_iv                       (0x001D2298)
#define ip_cam_sp_tco_1_ex_pl__n__maf_iv                       (0x001D20B0)
#define ldpm_n_32_50                                           (0x001D081A)
#define ldpm_toil_4                                            (0x001D081E)
#define ip_t_sum_min_ivvt_adc_in__n__toi                       (0x001E034D)
#define ip_t_sum_min_ivvt_rtd_in__n__toi                       (0x001E0363)
#define ip_t_sum_min_ivvt_rtd_ex__n__toi                       (0x001E035A)
#define ip_t_sum_min_ivvt_adc_ex__n__toi                       (0x001E0344)

/* promoted from the C sources */
#define ldpm_n_32_17                                           (0x001D01F2)
#define ip_accin_dly_2__n                                      (0x001E152C)
#define ldpm_cha_cdn_bat_1                                     (0x001D01F6)
#define ip_acin_n_sp_add_ccb__cha_cdn_ba                       (0x001E1538)
#define ip_dri_acin_n_sp_add_ccb__cha_cd                       (0x001E1EEA)
#define ip_dri_n_sp_add_cha_cdn_bat__cha                       (0x001E1F4E)
#define ip_n_sp_add_cha_cdn_bat__cha_cdn                       (0x001E3606)
#define ldp_pq_main_col__fco_map_cor                           (0x001D046B)
#define ip_fco_map_cor__pq_main_col                            (0x001E22B6)
#define ldpm_tqi_dif_1                                         (0x001D1856)
#define ip_tqi_dif_p__tqi_dif                                  (0x001F2814)
#define ip_tqi_dif_i__tqi_dif                                  (0x001F2804)
#define ldpm_tqi_lim_dif_1                                     (0x001D1868)
#define ip_tqi_lim_dif_p__tqi_lim_dif                          (0x001F2834)
#define ip_tqi_lim_dif_i__tqi_lim_dif                          (0x001F2824)
#define id_stop_dec_fsd__toil_max_ofs                          (0x1E1B)
#define ldp_maf_kgh__vls_cat_max_cycnr                         (0x001D1896)
#define ip_vls_cat_max_cycnr__maf_kgh                          (0x001E115C)
#define ldpm_n_32_9                                            (0x001D08FBUL)
#define ip_ti_tco_pos_wf__n__tco                               (0x001E0E59UL)
#define ip_ti_tco_neg_wf__n__tco                               (0x001E0DD9UL)
#define ip_ti_tco_neg_fast_wf__n__tco                          (0x001E0D99UL)
#define ip_ti_tco_pos_fast_wf__n__tco                          (0x001E0E19UL)
#define ldpm_maf_7                                             (0x001D0914UL)
#define ip_ti_fac_fast_wf__maf__n                              (0x001E0B34UL)
#define ip_ti_fac_neg_fast_wf__maf__n                          (0x001E0BB4UL)
#define ip_ti_fac_slow_wf__maf__n                              (0x001E0C34UL)
#define ip_ti_fac_neg_slow_wf__maf__n                          (0x001E0BF4UL)
#define ldpm_n_32_4                                            (0x001D067A)
#define ldp_iga_dif__maf_min_cop_ron                           (0x001D068C)
#define ip_maf_min_cop_ron__n__iga_dif                         (0x001D3A48)
#define ldp_iga_dif__maf_min_cop                               (0x001D0685)
#define ip_maf_min_cop__n__iga_dif                             (0x001D3A0C)
#define id_fac_ti_rpl__cycnr                                   (0x001D1958UL)
#define id_fac_ti_ris__cycnr                                   (0x001D1948UL)
#define ip_accin_dly_3__n                                      (0x001E1532)
#define ldp_vs__isapwm_vs_at                                   (0x001D05FB)
#define ldp_n_dif__isapwm_vs_at                                (0x001D118A)
#define ip_isapwm_vs_at__vs__n_dif                             (0x001E28CE)
#define ldpm_n_32_11                                           (0x001D05D3)
#define ip_isapwm_sap__n                                       (0x001E276E)
#define ip_isapwm_sap_tra__n                                   (0x001E2776)
#define ldp_n_32__isapwm_n_sp_min                              (0x001D05BC)
#define ldp_n_sp_dif__isapwm_n_sp_min                          (0x001D1114)
#define ip_isapwm_n_sp_min__n__sp_dif_vb                       (0x001E25EE)
#define ldpm_tco_13                                            (0x001D058F)
#define ldpm_n_dif_ch_2_1                                      (0x001D10E0)
#define ip_isapwm_ch_2_n__tco__n_dif_ch_                       (0x001E244A)
#define ip_isapwm_dri_ch_2_n__tco__n_dif                       (0x001E254A)
#define ldp_iga_dif_ch_1__isapwm_ch_iga                        (0x001D0598)
#define ip_isapwm_ch_iga__tco__igadifch                        (0x001E24BA)
#define ip_isapwm_ch_dec__tco                                  (0x001E24AA)
#define ldp_n__fac_t_accin_inc                                 (0x001D0EEE)
#define ip_fac_t_accin_inc__n                                  (0x001E226A)
#define ldpm_pq_turb_sys_1                                     (0x001D056E)
#define ldpm_n_9                                               (0x001D10AC)
#define ip_isapwm_accin_n_maf__n__pq                           (0x001E22FE)
#define ldpm_tq_accin_can_1                                    (0x001D0212)
#define ip_isapwm_accin_tra__n__tq_acc                         (0x001E232E)
#define ldpm_toil_6                                            (0x001D04C2)
#define ip_iga_cs_is_amt__toil                                 (0x001D2E1B)
#define ip_n_sp_add_cs_amt__toil                               (0x001E361E)
#define ip_iga_cs_is__toil                                     (0x001D2E15)
#define ip_n_sp_add_cs__toil                                   (0x001E3612)
#define id_dri_n_sp_min_vb__vb_mmv                             (0x001E1200)
#define id_n_sp_min_vb__vb_mmv                                 (0x001E1270)
#define ldpm_maf_iga_3                                         (0x001D1078)
#define ip_iga_tco_1_is_ivvt__n__maf                           (0x001D346C)
#define ip_iga_tco_2_is_ivvt__n__maf                           (0x001D35D0)
#define ldpm_n_14                                              (0x001D1016)
#define ldpm_maf_iga_2                                         (0x001D1040)
#define ip_iga_ron_98_pl_ivvt__n__maf                          (0x001D3311)
#define ip_iga_ron_91_pl_ivvt__n__maf                          (0x001D31D1)
#define ip_iga_tco_1_pl_ivvt__n__maf                           (0x001D3490)
#define ldpm_tco_24                                            (0x001D069A)
#define ip_maf_min_knk_ron__n__tco                             (0x001D3ABC)
#define ip_maf_min_knk__n__tco                                 (0x001D3A9C)
#define id_iga_dec_knk_1__n                                    (0x001E11F4)
#define id_iga_dec_knk_2__n                                    (0x001E11FA)
#define ip_iga_knk_diag_ron__n__maf                            (0x001D2E7D)
#define ip_iga_knk_diag__n__maf                                (0x001D2E3D)
#define id_fac_tra_n_cycnr_knk                                 (0x001D1968)
#define id_n_grd_max_knk__n                                    (0x001D1CE8)
#define id_cycnr_n_grd_tra_knk__n                              (0x001D18D6)
#define id_add_knk__n                                          (0x001E11E4)
#define id_iga_inc_knk__n                                      (0x001E1204)
#define id_maf_min_knk_ad__n                                   (0x001D1C9E)
#define id_maf_min_knk_ad_2__n                                 (0x001D1CAE)
#define ldpm_n_32_52                                           (0x001D03E9)
#define ip_fac_ron_inc__n                                      (0x001E2262)
#define ip_fac_ron_dec__n                                      (0x001E225A)
#define ldp_n_32__maf_min_er                                   (0x001D0693)
#define ip_maf_min_er__n_32                                    (0x001D3A96)
#define ldp_n__thd_er_is                                       (0x001D16FE)
#define ldp_maf__thd_er_is                                     (0x001D1708)
#define ip_thd_er_is__n__maf                                   (0x001F1214)
#define ldp_n_32__thd_at_er                                    (0x001D08A3)
#define ldpm_maf_2                                             (0x001D16F0)
#define ip_thd_at_er__n_32__maf                                (0x001F1184)
#define ldp_n_32__thd_mt_er                                    (0x001D08B5)
#define ip_thd_mt_er__n_32__maf                                (0x001F1264)
#define ldp_iga_mv_12__fac_thd_er_is                           (0x001D0413)
#define ip_fac_thd_er_is__iga_mv_12                            (0x001D2C0F)
#define ldp_iga_ch_2__fac_thd_er_ch_2                          (0x001D0409)
#define ip_fac_thd_er_ch_2__iga_ch_2                           (0x001D2C07)
#define ldp_iga_ch_3__fac_thd_er_ch_3                          (0x001D040E)
#define ip_fac_thd_er_ch_3__iga_ch_3                           (0x001D2C0B)
#define ldp_n_32__mis_fac_thd_iv_er                            (0x001D06D6)
#define ip_mis_fac_thd_iv_er__n_32                             (0x001E3388)
#define ldpm_n_32_32                                           (0x001D09E6)
#define ldp_maf__tors_0_mt_er                                  (0x001D09ED)
#define ip_tors_0_mt_er__n_32__maf                             (0x001F1ED4)
#define ip_tors_0_mt__n_32                                     (0x001F1EC8)
#define ldpm_n_32_33                                           (0x001D09F4)
#define ldp_maf__tors_1_at_er                                  (0x001D09FB)
#define ip_tors_1_at_er__n_32__maf                             (0x001F1F28)
#define ip_tors_1_at__n_32                                     (0x001F1F1C)
#define ldpm_n_32_34                                           (0x001D0A02)
#define ldp_maf__tors_1_mt_er                                  (0x001D0A09)
#define ip_tors_1_mt_er__n_32__maf                             (0x001F1F7C)
#define ip_tors_1_mt__n_32                                     (0x001F1F70)
#define ldpm_n_32_35                                           (0x001D0A10)
#define ldp_maf__tors_2_at_er                                  (0x001D0A17)
#define ip_tors_2_at_er__n_32__maf                             (0x001F1FD0)
#define ip_tors_2_at__n_32                                     (0x001F1FC4)
#define ldpm_n_32_36                                           (0x001D0A1E)
#define ldp_maf__tors_2_mt_er                                  (0x001D0A25)
#define ip_tors_2_mt_er__n_32__maf                             (0x001F2024)
#define ip_tors_2_mt__n_32                                     (0x001F2018)
#define ldpm_n_32_37                                           (0x001D0A2C)
#define ldp_maf__tors_3_at_er                                  (0x001D0A33)
#define ip_tors_3_at_er__n_32__maf                             (0x001F2078)
#define ip_tors_3_at__n_32                                     (0x001F206C)
#define ldpm_n_32_38                                           (0x001D0A3A)
#define ldp_maf__tors_3_mt_er                                  (0x001D0A41)
#define ip_tors_3_mt_er__n_32__maf                             (0x001F20CC)
#define ip_tors_3_mt__n_32                                     (0x001F20C0)
#define ldpm_n_32_39                                           (0x001D0A48)
#define ldp_maf__tors_4_at_er                                  (0x001D0A4F)
#define ip_tors_4_at_er__n_32__maf                             (0x001F2120)
#define ip_tors_4_at__n_32                                     (0x001F2114)
#define ldpm_n_32_40                                           (0x001D0A56)
#define ldp_maf__tors_4_mt_er                                  (0x001D0A5D)
#define ip_tors_4_mt_er__n_32__maf                             (0x001F2174)
#define ip_tors_4_mt__n_32                                     (0x001F2168)
#define ldpm_n_32_41                                           (0x001D0A64)
#define ldp_maf__tors_5_at_er                                  (0x001D0A6B)
#define ip_tors_5_at_er__n_32__maf                             (0x001F21C8)
#define ip_tors_5_at__n_32                                     (0x001F21BC)
#define ldpm_n_32_42                                           (0x001D0A72)
#define ldp_maf__tors_5_mt_er                                  (0x001D0A79)
#define ip_tors_5_mt_er__n_32__maf                             (0x001F221C)
#define ip_tors_5_mt__n_32                                     (0x001F2210)
#define ldpm_n_32_31                                           (0x001D09D8)
#define ldp_maf__tors_0_at_er                                  (0x001D09DF)
#define ip_tors_0_at_er__n_32__maf                             (0x001F1E80)
#define ip_tors_0_at__n_32                                     (0x001F1E74)
#define ldpm_n_32_43                                           (0x001D0291)
#define ip_crlc_drv2_at_er__n_32                               (0x001E1ABA)
#define ip_fac_drv2_at_er__n_32                                (0x001E20C2)
#define ldpm_n_32_44                                           (0x001D0296)
#define ip_crlc_drv2_mt_er__n_32                               (0x001E1AC2)
#define ip_fac_drv2_mt_er__n_32                                (0x001E20CA)
#define ldp_n_32__fac_er                                       (0x001D0357)
#define ldp_maf__fac_er                                        (0x001D035E)
#define ip_fac_er__n__maf                                      (0x001D27A6)
#define ldp_n_32__fac_igcfb                                    (0x001D0387)
#define ldp_maf__fac_igcfb                                     (0x001D038E)
#define ip_fac_igcfb__n__maf                                   (0x001D283E)
#define ldp_n_32__mis_a_fac                                    (0x001D06C8)
#define ldp_maf__mis_a_fac                                     (0x001D06CF)
#define ip_mis_a_fac__n__maf                                   (0x001D3AF6)
#define ldp_temp_sub_cat__mis_a_obd                            (0x001D0B3C)
#define id_mis_a_obd_cat__temp_sub_cat                         (0x001D1CC8)
#define cal_ldpm_n_7                                           (0x001D0E1CUL)
#define cal_ldpm_maf_4                                         (0x001D03B1UL)
#define ip_vls_sp_dly__n__maf                                  (0x001E11A4UL)
#define ldpm_vls_dif_dly_i_1                                   (0x001D07E6UL)
#define ip_t_dly_p__vls_dif_dly_i                              (0x001E3D8EUL)
#define ip_t_dly_i__vls_dif_dly_i                              (0x001E3D76UL)
#define ldpm_maf_kgh_3                                         (0x001D0CC6UL)
#define ip_fac_dly_p__maf_kgh                                  (0x001E20B6UL)
#define ip_crlc_dly_i__maf_kgh                                 (0x001E1AAEUL)
#define ldp_maf_kgh__vls_down_crlc                             (0x001D0BBCUL)
#define id_vls_down_crlc__maf_kgh                              (0x001D1F8DUL)
#define ip_maf_lam_dly_i_max__n                                (0x001E2D44UL)
#define ip_maf_lam_dly_i_min__n                                (0x001E2D50UL)
#define ldpm_vls_down_1                                        (0x001D0757)
#define ip_o2_cat_1__vls_down_1                                (0x001D3CBF)
#define ip_o2_cat_2__vls_down_2                                (0x001D3CC5)
#define ldp_cat_diag__fac_cat_diag                             (0x001D0D60)
#define ip_fac_cat_dly__cat_diag                               (0x001E2072)
#define ldpm_n_32_29                                           (0x001D066A)
#define ip_maf_lam_cat_min__n                                  (0x001E2D38)
#define ip_maf_lam_cat_max__n                                  (0x001E2D2C)
#define ldp_tam_dew_up__t_on_dew_up                            (0x001D0803UL)
#define ip_t_on_dew_up__tam_dew                                (0x001E029EUL)
#define ldp_tam_dew_down__t_on_dew_down                        (0x001D07FCUL)
#define ip_t_on_dew_down__tam_dew                              (0x001E0298UL)
#define cal_ldpm_maf_11                                        (0x001D08C8)
#define ip_ti_cop_nr_1_1__n__maf                               (0x001E07AE)
#define ip_ti_cop_nr_2_1__n__maf                               (0x001E084E)
#define ip_ti_cop_nr_3_1__n__maf                               (0x001E08EE)
#define ip_ti_cop_nr_4_1__n__maf                               (0x001E098E)
#define ip_ti_cop_nr_5_1__n__maf                               (0x001E0A2E)
#define ip_ti_cop_nr_1_2__n__maf                               (0x001E07FE)
#define ip_ti_cop_nr_2_2__n__maf                               (0x001E089E)
#define ip_ti_cop_nr_3_2__n__maf                               (0x001E093E)
#define ip_ti_cop_nr_4_2__n__maf                               (0x001E09DE)
#define ip_ti_cop_nr_5_2__n__maf                               (0x001E0A7E)
#define ip_ti_add_cop_step_2__n__maf                           (0x001E06FE)
#define ldpm_n_3                                               (0x001D160CUL)
#define ldpm_maf_12                                            (0x001D0810UL)
#define ip_t_seg_grd_st_2_aj__n__maf                           (0x001F078EUL)
#define ip_t_seg_grd_end_aj__n                                 (0x001F073EUL)
#define ip_t_seg_grd_st_1_aj__n__maf                           (0x001F0752UL)
#define cal_ldpm_gear_1                                        (0x001D00F1UL)
#define id_t_dly_iga_aj_at__gear                               (0x001D1E29UL)
#define id_t_max_aj_at__gear                                   (0x001D1E41UL)
#define id_t_iga_inc_aj_at__gear                               (0x001D1E35UL)
#define id_t_dly_iga_aj_mt__gear                               (0x001D1E2FUL)
#define id_t_max_aj_mt__gear                                   (0x001D1E47UL)
#define id_t_iga_inc_aj_mt__gear                               (0x001D1E3BUL)
#define ldpm_n_32_2                                            (0x001D007DUL)
#define id_iga_lgrd_st_aj__n                                   (0x001D198AUL)
#define ldpm_n_32_53                                           (0x001D0485UL)
#define ldpm_maf_19                                            (0x001D0F4EUL)
#define ip_iga_aj_ron_98__n__maf                               (0x001D2D09UL)
#define ip_iga_aj_ron_91__n__maf                               (0x001D2CD9UL)
#define ldp_n_32__pvs_av_lih_max                               (0x001D077CUL)
#define ip_pvs_av_lih_max__n                                   (0x001E36ACUL)
#define ip_cppwm_min__n__maf                                   (0x001E168EUL)
#define ip_cppwm_min_cat_var__n__maf                           (0x001E177EUL)
#define id_pvs_av_mon2__idx                                    (0x001D1D57UL)
#define id_pvs_cru_mon2__idx                                   (0x001D1D61UL)
#define id_n_32_mon2__idx                                      (0x001D1CCEUL)
#define id_tqi_msr_mon2__idx                                   (0x001D1F41UL)
#define id_tqi_amt_mon2__idx                                   (0x001D1F37UL)
#define id_tqi_sp_mon2__idx                                    (0x001D1F4BUL)
#define id_t_tqi_mon2__idx                                     (0x001D1E71UL)
#define id_tco_mon2__idx                                       (0x001D1E81UL)
#define id_maf_mon2__idx                                       (0x001D1CBEUL)
#define id_iga_igc_mon2__idx                                   (0x001D1980UL)
#define id_iga_egr_mon2__idx                                   (0x001D1976UL)
#define id_t_iga_ch_mon2__idx                                  (0x001E138CUL)
#define id_abc_tqi_av_mon2__idx                                (0x001D18BAUL)
#define id_abc_tqi_n_max_mon2__idx                             (0x001D18C4UL)
#define id_state_iv_mon2__idx                                  (0x001E1348UL)
#define id_sf_1_mon2__idx                                      (0x001E1320UL)
#define id_sf_2_mon2__idx                                      (0x001E1334UL)
#define ldp_n_32_mon__tqi_max_mon2                             (0x001F2C23UL)
#define ldp_pvs_max_mon__tqi_max_mon2                          (0x001F2C2CUL)
#define ip_tq_max_mon2                                         (0x001E109CUL)
#define ldp_n_32_mon__tq_loss_mon2                             (0x001F2BFFUL)
#define ldp_tco_mon__tq_loss_mon2                              (0x001F2C08UL)
#define ip_tq_loss_mon2                                        (0x001E105CUL)
#define ldp_n_32__iga_ref_mon2                                 (0x001D051CUL)
#define ldp_maf__iga_ref_mon2                                  (0x001D0525UL)
#define ip_iga_ref_mon2                                        (0x001D3191UL)
#define ldp_iga_dif_av__eff_iga_mon2                           (0x001D030FUL)
#define ip_eff_iga_mon2                                        (0x001D263BUL)
#define ldp_n_32__tqi_ref_mon2                                 (0x001D0AE4UL)
#define ldp_maf__tqi_ref_mon2                                  (0x001D0AF5UL)
#define ip_tqi_ref_mon2                                        (0x001E111CUL)
#define ldp_n_32__tqi_dif_max_mon2                             (0x001D0AC8UL)
#define ldp_tqi_sp__tqi_dif_max_mon2                           (0x001D0ACDUL)
#define ip_tqi_dif_max_mon2                                    (0x001E10DCUL)
#define ldp_tco__map_ini_ast_ofs                               (0x06C3)
#define ip_map_ini_ast__tco_ofs                                (0x3380)
#define ldpm_n_21                                              (0x001D01EA)
#define ldpm_pvs_cru_1                                         (0x001D01EE)
#define ip_ac_neg_cru_ac__n__pvs_cru                           (0x001E1508)
#define ip_ac_neg_cru_resu__n__pvs_cru                         (0x001E151A)
#define ldpm_t_ctl_cru_1                                       (0x001D034A)
#define ip_fac_ctl_cru_deacc__t_ctl_cru                        (0x001D277E)
#define ip_fac_ctl_cru_rest__t_ctl_cru                         (0x001D2783)
#define ip_fac_ctl_cc_cru_ac__t_ctl_cru                        (0x001D276F)
#define ip_fac_ctl_cru_ac__t_ctl_cru                           (0x001D2779)
#define ip_fac_ctl_cc_cru_deacc__tctlcru                       (0x001D2774)
#define ldpm_vs_sp_dif_cru_1                                   (0x001D0E2E)
#define ip_fac_lgrd_cru_tip__vs_sp_dif                         (0x001D2A6F)
#define ip_fac_lgrd_cru_rest__vs_sp_dif                        (0x001D2A6A)
#define ldp_vs_fil__pvs_max_cru                                (0x001D14C0)
#define ip_pvs_max_cru__vs_fil                                 (0x001E3A42)
#define ldpm_vs_sp_cru_1                                       (0x001D0EA4)
#define ldp_vs_dif_cru                                         (0x001D0EB0)
#define ip_t_rst_cru__vs_sp_cru                                (0x001F06B4)
#define ip_fac_prop_cru__vs_sp_cru__vs_d                       (0x001E2232)
#define ip_pvs_min_set_cru__vs_sp_cru                          (0x001E3A4A)
#define ldp_n_32                                               (0x001D0783)
#define ip_pvs_dec_cru__n_32                                   (0x001E3A18)
#define id_n_max_cycnr__vs                                     (0x001D1D2EUL)
#define ldpm_pvs_max_1                                         (0x001D13F6)
#define ldpm_n_32_25                                           (0x001D0789)
#define ip_pvs_dif_cr_neg__pvs_max__n                          (0x001D3D23)
#define ip_pvs_dif_neg_fac__pvs_max__n                         (0x001D3D83)
#define ldp_tps_dif_mtcpwm_p                                   (0x001D1354UL)
#define ip_mtcpwm_p__tps_dif                                   (0x001E3536UL)
#define ldp_tps_dif_mtcpwm_i                                   (0x001D1330UL)
#define ip_mtcpwm_i__tps_dif                                   (0x001E3526UL)
#define ldp_tps_av_lih_dif__mtcpwm_i_fac                       (0x001D1342UL)
#define ip_mtcpwm_i_fac__tps_av_lih_dif                        (0x001D3C6AUL)
#define ldp_tps_dif_grd_mtcpwm_d                               (0x001D131EUL)
#define ip_mtcpwm_d__tps_dif_grd                               (0x001E3516UL)
#define ldp_tps_sp_lih_dif__mtcpwm_add                         (0x001D12EAUL)
#define ip_mtcpwm_add__tps_sp_lih_dif                          (0x001E34E6UL)
#define ldp_vb_mtcpwm_vb_fac                                   (0x001D0703UL)
#define ip_mtcpwm_vb_fac__vb                                   (0x001D3C72UL)
#define ldpm_n_4                                               (0x001D0FDA)
#define ldpm_maf_iga_1                                         (0x001D0FFC)
#define ip_iga_optm_tco_2__n__maf                              (0x001D30A1)
#define ip_iga_optm_tco_1__n__maf                              (0x001D2FE1)
#define ldp_maf__tqi_maf                                       (0x001D0AD2)
#define ip_tqi_maf__n__maf                                     (0x001F2844)
#define ldpm_n_32_7_ofs                                        (0x0263)
#define ldpm_maf_1_ofs                                         (0x026E)
#define ip_cppwm_max__n__maf_ofs                               (0x159E)

#define ldpm_maf_11                                            (0x001D082E)   /* tco_plaus_diag */
#define TB_f42B2C_1                                            (0x001E047C)   /* tco_plaus_diag */
#define TB_f42B2C_2                                            (0x001E0482)   /* tco_plaus_diag */
#endif
