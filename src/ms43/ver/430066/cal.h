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
#define AX_v_408A6                                             (0x001D149C)   /* idle_torque_reserve_calc */
#define TB_v_408C6                                             (0x001E3A22)   /* idle_torque_reserve_calc */
#define AX_v_41008                                             (0x001D0EBA)   /* idle_torque_reserve_calc */
#define AX_v_40080                                             (0x001D03C5)   /* idle_torque_reserve_calc */
#define TB_v_401EC                                             (0x001D2AD8)   /* idle_torque_reserve_calc: map over pvs_cor_rpl x v_40080 */
#define AX_v_4086E                                             (0x001D0E9A)   /* idle_torque_reserve_calc */
#define TB_x_E2F6                                              (0x001D2AD4)   /* idle_torque_reserve_calc */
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
#define TB_f3BD0C                                              (0x001F13A4)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define TB_f317D8_1                                            (0x001D0204)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2                                            (0x001F28CC)   /* isa_adapt_limit_diag curve, the tqi_min_isa_diag limit */
#define TB_f317D8_3                                            (0x001F28C4)   /* isa_adapt_limit_diag curve, the tqi_max_isa_diag limit */
#define TB_f31C86_1                                            (0x001D05A4)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2                                            (0x001D383A)   /* isa_pwm_ctrl_update curve read into isapwm_d_is */
#define TB_f31C86_3                                            (0x001D111E)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4                                            (0x001E260E)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5                                            (0x001E261E)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6                                            (0x001D1130)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7                                            (0x001D3844)   /* isa_pwm_ctrl_update curve read into isapwm_p_is */
#define TB_f16C0A_1                                            (0x001D061B)   /* teg_model_update axis over tco */
#define TB_f16C0A_2                                            (0x001E2A40)   /* teg_model_update curve, the lamb_ch upper limit */
#define TB_f16C0A_3                                            (0x001E2A50)   /* teg_model_update curve, the lamb_ch lower limit */
#define TB_f1201A_1                                            (0x001D0A80)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2                                            (0x001F2264)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1                                            (0x001D01B8)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2                                            (0x001D01C5)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define TB_f293DC_3                                            (0x001D1ED3)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define TB_f293DC_4                                            (0x001D1E8B)   /* eng_thermal_rpm_limit map read into tco_sp */
#define TB_f293DC_5                                            (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1                                            (0x001D1716)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2                                            (0x001D08B0)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3                                            (0x001F1244)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6                                            (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define TB_f293DC_7                                            (0x001D18F6)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8                                            (0x001D0306)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9                                            (0x001D2633)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define TB_f293DC_10                                           (0x001D262B)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define TB_f52E70_1                                            (0x001F2BC2)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_2                                            (0x001F2BCB)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_3                                            (0x001F2CB4)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_4                                            (0x001F2B9F)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_5                                            (0x001F2C6C)   /* mon_l2_fd0a_10_check curve (divisor scale) */
#define TB_f52E70_6                                            (0x001F2BD4)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_7                                            (0x001F2BDD)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_8                                            (0x001F2CF4)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_9                                            (0x001F2C56)   /* mon_l2_fd0a_10_check axis over idle_tq_reserve */
#define TB_f52E70_10                                           (0x001F2C68)   /* mon_l2_fd0a_10_check curve (read twice) */
#define TB_f52E70_11                                           (0x001F2BB8)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_12                                           (0x001F2E0A)   /* mon_l2_fd0a_10_check curve (muldiv factor) */
#define TB_f52E70_13                                           (0x001F2BBF)   /* mon_l2_fd0a_10_check axis over the high byte */
#define TB_f52E70_14                                           (0x001F2CB2)   /* mon_l2_fd0a_10_check curve (subtracted from the high byte) */
#define TB_f523AE_1                                            (0x001F2BA6)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_2                                            (0x001F2BAF)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_3                                            (0x001F2C72)   /* mon_l2_ign_tq_limit map */
#define TB_f523AE_4                                            (0x001F2B96)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define TB_f523AE_5                                            (0x001F2C60)   /* mon_l2_ign_tq_limit curve */
#define TB_f523AE_6                                            (0x001F2C3F)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_7                                            (0x001F2C50)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_8                                            (0x001F2DCA)   /* mon_l2_ign_tq_limit map, the factor */
#define TB_f52518_1                                            (0x001F2C35)   /* mon_l2_fd08_9_check axis over mon_l2_rpm_cmp */
#define TB_f52518_2                                            (0x001F2C3A)   /* mon_l2_fd08_9_check axis over v_406AD */
#define TB_f52518_3                                            (0x001F2DBA)   /* mon_l2_fd08_9_check map, the threshold tqi_dif_max_mon */
#define TB_f53A3A_1                                            (0x001F2C11)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_2                                            (0x001F2C1A)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define TB_f53A3A_3                                            (0x001F2D7A)   /* mon_l2_load_limit_step first map */
#define TB_f53A3A_4                                            (0x001F2BED)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_5                                            (0x001F2BF6)   /* mon_l2_load_limit_step axis over tco_mon */
#define TB_f53A3A_6                                            (0x001F2D3A)   /* mon_l2_load_limit_step second map */
#define TB_f5BE52_1                                            (0x001D38F0)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2                                            (0x001D38EC)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3                                            (0x001D3934)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1                                            (0x001D06AF)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2                                            (0x001D3AEA)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3                                            (0x001D3AF0)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4                                            (0x001D3978)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1                                            (0x001D38AC)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1                                            (0x001D064C)   /* lam_bank_trim_clamp_step axis over n_32 */
#define TB_f5A376_2                                            (0x001E2CF8)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define TB_f5A376_3                                            (0x001E2CEC)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define TB_f5BFEA_2                                            (0x001D386C)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3                                            (0x001D38F4)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4                                            (0x001D3938)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1                                            (0x001D04B2)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2                                            (0x001D2DFD)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3                                            (0x001D048E)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4                                            (0x001D0497)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5                                            (0x001D2D3D)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6                                            (0x001D2DBD)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1                                            (0x001D07C2)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define TB_f5DD0E_2                                            (0x001E3C94)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define TB_f297F6_1                                            (0x001D0799)   /* opstate_fan_or_aux_req axis over n_32 */
#define TB_f297F6_2                                            (0x001D3E5C)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define TB_f297F6_3                                            (0x001E0000)   /* ... gear_ef 3 */
#define TB_f297F6_4                                            (0x001E0005)   /* ... gear_ef 4 */
#define TB_f297F6_5                                            (0x001E000A)   /* ... gear_ef 5 and 6 */
#define TB_f297F6_6                                            (0x001D3E57)   /* ... other gear_ef */
#define TB_f297F6_7                                            (0x001E0014)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define TB_f297F6_8                                            (0x001E0019)   /* ... gear 3 */
#define TB_f297F6_9                                            (0x001E001E)   /* ... gear 4 */
#define TB_f297F6_10                                           (0x001E0023)   /* ... gear 5 */
#define TB_f297F6_11                                           (0x001E000F)   /* ... other gear */
#define TB_f3A296_1                                            (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define TB_f3A296_2                                            (0x001D1D33)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1                                            (0x001D0748)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2                                            (0x001E3672)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3                                            (0x001D0B8A)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4                                            (0x001D1D8B)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5                                            (0x001D0B9C)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6                                            (0x001D0BAE)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7                                            (0x001D1F5D)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define TB_f2FED6_8                                            (0x001D1F55)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define TB_f1A8BA_1                                            (0x001D062D)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define TB_f1A8BA_2                                            (0x001D1200)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define TB_f1A8BA_3                                            (0x001E2AE0)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_3                                            (0x001D1DDB)   /* sa_diag_flow_fsm */
#define TB_f13876_4                                            (0x001D1D9B)   /* sa_diag_flow_fsm */
#define TB_f5CD9E_1                                            (0x001D15A2)   /* f_5CD9E axis over maf_kgh */
#define TB_f5CD9E_2                                            (0x001E3DA6)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define TB_f5CD9E_3                                            (0x001E3DB6)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define TB_f5CD9E_4                                            (0x001E3D66)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define TB_f5CD9E_5                                            (0x001D0E1C)   /* f_5CD9E map axis over n_engine */
#define TB_f5CD9E_6                                            (0x001D03B1)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7                                            (0x001E2172)   /* f_5CD9E map read */
#define TB_f1EC24_1                                            (0x001D0825)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2                                            (0x001D163A)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3                                            (0x001E036C)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4                                            (0x001E03AC)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1                                            (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define TB_f1EEBE_2                                            (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3                                            (0x001E1274)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4                                            (0x001E12BC)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5                                            (0x001D138C)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define TB_f1EEBE_6                                            (0x001D3CCB)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define TB_f34C8C_1                                            (0x001D02E2)
#define TB_f34C8C_2                                            (0x001D02EB)
#define TB_f34C8C_3                                            (0x001D0350)
#define TB_f34C8C_4                                            (0x001D07CD)
#define TB_f34C8C_5                                            (0x001D07D6)
#define TB_f34C8C_6                                            (0x001D09C7)
#define TB_f34C8C_7                                            (0x001E103B)
#define TB_f34C8C_8                                            (0x001E103F)
#define TB_f34C8C_9                                            (0x001D008D)
#define TB_f34C8C_10                                           (0x001D1992)
#define TB_f34C8C_11                                           (0x001D0600)

/* from ee_records.c */
#define TB_215D2_AX                                            (0x001D123E)
#define TB_215D2_C1                                            (0x001D39F8)
#define TB_215D2_C2                                            (0x001D39FE)
#define TB_215D2_C3                                            (0x001D3A84)
#define TB_215D2_C4                                            (0x001D3A8A)

/* from fault_monitor.c */
#define TB_f369DA_0                                            (0x001D0472)   /* n_32 axis */
#define TB_f369DA_1                                            (0x001D3CB7)
#define TB_f369DA_2                                            (0x001D2CA1)

/* from fuel.c */
#define TB_f441EC_0                                            (0x001D106A)
#define TB_f441EC_1                                            (0x001D17B4)
#define TB_f441EC_2                                            (0x001F199C)
#define TB_f441EC_3                                            (0x001F1654)
#define TB_f441EC_4                                            (0x001D0B68)
#define TB_f441EC_5                                            (0x001D17C2)
#define TB_f441EC_6                                            (0x001F19E4)
#define TB_f441EC_7                                            (0x001F169C)
#define TB_f441EC_8                                            (0x001F1B64)
#define TB_f441EC_9                                            (0x001F181C)
#define TB_f441EC_10                                           (0x001D156C)
#define TB_f441EC_11                                           (0x001E00C4)
#define TB_f441EC_12                                           (0x001E0050)
#define TB_f441EC_13                                           (0x001D157A)
#define TB_f441EC_14                                           (0x001D158C)
#define TB_f441EC_15                                           (0x001E00E8)
#define TB_f441EC_16                                           (0x001E0074)
#define TB_f441EC_17                                           (0x001D01DA)
#define TB_f441EC_18                                           (0x001D1F1B)
#define TB_f441EC_19                                           (0x001D1F23)
#define TB_f441EC_20                                           (0x001D01D1)
#define TB_f441EC_21                                           (0x001E14F8)
#define TB_f441EC_22                                           (0x001E14E8)
#define TB_f1F0AE_1                                            (0x001D070C)
#define TB_f1F0AE_2                                            (0x001D3C7A)
#define TB_f1F0AE_3                                            (0x001D00C2)
#define TB_f1F0AE_4                                            (0x001D1CD8)
#define TB_f1F0AE_5                                            (0x001D0040)
#define TB_f1F0AE_6                                            (0x001D3C80)
#define TB_f1F0AE_7                                            (0x001D0713)
#define TB_f1F0AE_8                                            (0x001D3C86)
#define TB_f1F0AE_9                                            (0x001D0733)
#define TB_f1F0AE_10                                           (0x001D3CA9)
#define TB_f1F0AE_11                                           (0x001D05A9)
#define TB_f1F0AE_12                                           (0x001E25CA)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11F2)
#define ip_759C6                                               (0x001D39C2)

/* from load_model.c */
#define F_1D_002C                                              (0x001D002CUL)
#define F_1D_06BB                                              (0x001D06B6UL)
#define F_1D_1250                                              (0x001D124CUL)
#define F_1F_2B84                                              (0x001F2B84UL)
#define F_1F_2B8C                                              (0x001F2B8CUL)
#define F_MAP1                                                 (0x001E2D68UL)
#define F_MAP2                                                 (0x001E2E28UL)
#define F_MAP3                                                 (0x001E2EE8UL)
#define F_MAP4                                                 (0x001E2FA8UL)
#define F_MAP5                                                 (0x001E3068UL)
#define F_MAP6                                                 (0x001E3128UL)
#define F_MAP7                                                 (0x001E31E8UL)
#define F_MAP8                                                 (0x001E32A8UL)

/* from opstate.c */
#define TB_f2A3EC_1                                            (0x001D069F)
#define TB_f2A3EC_2                                            (0x001D3ADC)
#define TB_f2A3EC_3                                            (0x001D0031)
#define TB_f2A3EC_4                                            (0x001D18E6)
#define TB_f2A3EC_5                                            (0x001D0F78)
#define TB_f2A3EC_6                                            (0x001D2F81)
#define TB_f2A3EC_7                                            (0x001D2ED9)
#define TB_f2A3EC_8                                            (0x001D2ED5)
#define TB_f2A3EC_9                                            (0x001D0086)
#define TB_f2A3EC_10                                           (0x001D1E5F)
#define TB_f2A3EC_11                                           (0x001D1E65)
#define TB_f2A3EC_12                                           (0x001E1234)
#define TB_f2A3EC_13                                           (0x001D0036)
#define TB_f2A3EC_14                                           (0x001D18EA)
#define TB_f2A3EC_15                                           (0x001D0235)
#define TB_f2A3EC_16                                           (0x001D0C02)
#define TB_f2A3EC_17                                           (0x001D2032)
#define TB_f2A3EC_18                                           (0x001D1FF2)
#define TB_f2A3EC_19                                           (0x001D2052)
#define TB_f2A3EC_20                                           (0x001D2012)
#define TB_f2A3EC_21                                           (0x001D1FD2)
#define TB_f2A3EC_22                                           (0x001D0161)
#define TB_f2A3EC_23                                           (0x001E3C54)
#define TB_f2A3EC_24                                           (0x001D02F4)
#define TB_f2A3EC_25                                           (0x001E1F0E)
#define TB_f2A3EC_26                                           (0x001E35C6)
#define TB_f3D3AA_0                                            (0x001D0B68)
#define TB_f3D3AA_1                                            (0x001D1D7B)
#define TB_f3D3AA_2                                            (0x001D1D6B)
#define TB_f3D3AA_5                                            (0x001D0792)
#define TB_f3D3AA_6                                            (0x001D3E4B)
#define TB_f3D3AA_7                                            (0x001D002C)
#define TB_f3D3AA_8                                            (0x001D1D93)
#define TB_f3D3AA_9                                            (0x001D0071)
#define TB_f3D3AA_10                                           (0x001D1D97)
#define TB_f3D3AA_11                                           (0x001D3E51)

/* from scheduler.c */
#define TB_f58740_1                                            (0x001D0380)   /* vs axis (y) of TB_f58740_2 */
#define TB_f58740_2                                            (0x001D281A)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define TB_f3E464_1                                            (0x001D1230UL)
#define TB_f3E464_2                                            (0x001D3C9DUL)
#define TB_f3E464_3                                            (0x001E2D20UL)
#define TB_f3E464_4                                            (0x001D3A90UL)

/* from speed_limits.c */
#define TB_f58BE2_1                                            (0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2                                            (0x001D1D28)   /* automatic: curve into n_max */
#define TB_f58BE2_3                                            (0x001D1D37)   /* automatic: curve into n_max_max */
#define TB_f58BE2_4                                            (0x001D1D43)   /* manual: curve into n_max */
#define TB_f58BE2_5                                            (0x001D1D3D)   /* manual: curve into n_max_max */
#define TB_f58BE2_6                                            (0x001D0B2E)   /* axis over v_4082A */
#define TB_f58BE2_7                                            (0x001D196C)   /* curve: detected gear */
#define TB_f58BE2_8                                            (0x001E1258)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9                                            (0x001E1264)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define CAL_1D083A                                             (0x001D0835)
#define CAL_1D0841                                             (0x001D083C)
#define CAL_1D16D4                                             (0x001D16D0)
#define CAL_1D0C98                                             (0x001D0C94)
#define CAL_1D0CAA                                             (0x001D0CA6)
#define CAL_1E05B1                                             (0x001E05AC)
#define CAL_1E05F1                                             (0x001E05EC)
#define CAL_1D0CD8                                             (0x001D0CD4)
#define CAL_1E0549                                             (0x001E0544)
#define CAL_1E06B5                                             (0x001E06B0)
#define CAL_1D24A4                                             (0x001D24A0)
#define CAL_1D24D8                                             (0x001D24D4)
#define CAL_1D0C86                                             (0x001D0C82)
#define CAL_1F0B8C                                             (0x001F0B8C)
#define CAL_1F0B9C                                             (0x001F0B9C)
#define CAL_1F0DAC                                             (0x001F0DAC)
#define CAL_1F0DBC                                             (0x001F0DBC)
#define CAL_1D085F                                             (0x001D085A)
#define CAL_1D086C                                             (0x001D0867)
#define CAL_1D088B                                             (0x001D0886)
#define CAL_1D0B6C                                             (0x001D0B68)
#define CAL_1D0C74                                             (0x001D0C70)
#define CAL_1D0CBC                                             (0x001D0CB8)
#define CAL_1D2498                                             (0x001D2494)
#define CAL_1D249E                                             (0x001D249A)
#define CAL_1E04F9                                             (0x001E04F4)
#define CAL_1E0501                                             (0x001E04FC)
#define CAL_1E0509                                             (0x001E0504)
#define CAL_1E0665                                             (0x001E0660)
#define CAL_1E066D                                             (0x001E0668)
#define CAL_1E0675                                             (0x001E0670)
#define CAL_1E197C                                             (0x001E196E)
#define CAL_1E199C                                             (0x001E198E)
#define CAL_1E19BC                                             (0x001E19AE)
#define CAL_1E1A3C                                             (0x001E1A2E)
#define CAL_1E1AD8                                             (0x001E1ACA)
#define CAL_1E1B58                                             (0x001E1B4A)
#define CAL_1E1BD8                                             (0x001E1BCA)
#define CAL_1E1BF8                                             (0x001E1BEA)
#define CAL_1E1C18                                             (0x001E1C0A)
#define CAL_1E1C98                                             (0x001E1C8A)
#define CAL_1E1D18                                             (0x001E1D0A)
#define CAL_1E1D98                                             (0x001E1D8A)
#define CAL_1F0954                                             (0x001F0954)
#define CAL_1F099C                                             (0x001F099C)
#define CAL_1F09E4                                             (0x001F09E4)
#define CAL_1F0AA4                                             (0x001F0AA4)
#define CAL_1F0B04                                             (0x001F0B04)
#define CAL_1F0B4C                                             (0x001F0B4C)
#define CAL_1F0B6C                                             (0x001F0B6C)
#define CAL_1F0BAC                                             (0x001F0BAC)
#define CAL_1F0C2C                                             (0x001F0C2C)
#define CAL_1F0CAC                                             (0x001F0CAC)
#define CAL_1F0D0C                                             (0x001F0D0C)
#define CAL_1F0D6C                                             (0x001F0D6C)
#define CAL_1F0D8C                                             (0x001F0D8C)
#define CAL_1F0DCC                                             (0x001F0DCC)
#define CAL_1F0E4C                                             (0x001F0E4C)
#define CAL_1F0ECC                                             (0x001F0ECC)
#define CAL_1F0F2C                                             (0x001F0F2C)
#define CAL_1F0F8C                                             (0x001F0F8C)
#define CAL_1F0FD4                                             (0x001F0FD4)
#define CAL_1F101C                                             (0x001F101C)
#define CAL_1F10DC                                             (0x001F10DC)
#define CAL_1F113C                                             (0x001F113C)

/* from throttle_adapt.c */
#define TB_f1AF9A_1                                            (0x001D05C1)   /* axis over n_32 */
#define TB_f1AF9A_2                                            (0x001D180C)   /* axis over pvs */
#define TB_f1AF9A_3                                            (0x001F24DC)   /* map, added to tps_sp_pvs_add_low_n */
#define TB_f1AF9A_4                                            (0x001D114A)   /* axis over pvs */
#define TB_f1AF9A_5                                            (0x001E262E)   /* map, added to isapwm_pvs_add_low_n */
#define TB_f1AF9A_6                                            (0x001D0F0C)   /* axis over tps_av_prj */
#define TB_f1AF9A_7                                            (0x001D2C67)   /* curve, the divisor */

/* from vanos.c */
#define CURVE_E4B8_FD32                                        (0x001F0924)   /* lv_ign_coil set */
#define CURVE_E4B8                                             (0x001F08F4)

/* from vanos_main.c */
#define TB_f32C92_AXISIDX                                      (0x001D0036)
#define TB_f32C92_CURVEIDX                                     (0x001D1E23)
#define TB_f32C92_AXVB                                         (0x001D03A3)
#define TB_f32C92_FACVB                                        (0x001D28D4)
#define TB_f32C92_AXTMAG                                       (0x001D0600)
#define TB_f32C92_AXVB2                                        (0x001D0607)
#define TB_f32C92_HPWM                                         (0x001D3854)
#define TB_f32C92_X1                                           (0x001D0C2E)
#define TB_f32C92_Y1                                           (0x001D0C3C)
#define TB_f32C92_M1A                                          (0x001D2368)
#define TB_f32C92_M1B                                          (0x001D2180)
#define TB_f32C92_M1C                                          (0x001D2274)
#define TB_f32C92_M1D                                          (0x001D208C)
#define TB_f32C92_X2                                           (0x001D0C0C)
#define TB_f32C92_C2A                                          (0x001D2358)
#define TB_f32C92_C2B                                          (0x001D2170)
#define TB_f32C92_C2C                                          (0x001D2264)
#define TB_f32C92_C2D                                          (0x001D207C)
#define TB_f32C92_Y2                                           (0x001D0C4A)
#define TB_f32C92_M3A                                          (0x001D238C)
#define TB_f32C92_M3B                                          (0x001D21A4)
#define TB_f32C92_M3C                                          (0x001D2298)
#define TB_f32C92_M3D                                          (0x001D20B0)
#define TB_f32C92_AXN                                          (0x001D081A)
#define TB_f32C92_AXL                                          (0x001D081E)
#define TB_f32C92_MAP1                                         (0x001E034D)
#define TB_f32C92_MAP2                                         (0x001E0363)
#define TB_f32C92_MAP3                                         (0x001E035A)
#define TB_f32C92_MAP4                                         (0x001E0344)

/* promoted from the C sources */
#define CAL_1D01F7                                             (0x001D01F2)
#define CAL_1E153A                                             (0x001E152C)
#define CAL_1D01FB                                             (0x001D01F6)
#define CAL_1E1546                                             (0x001E1538)
#define CAL_1E1EF8                                             (0x001E1EEA)
#define CAL_1E1F5C                                             (0x001E1F4E)
#define CAL_1E3614                                             (0x001E3606)
#define CAL_1D0470                                             (0x001D046B)
#define CAL_1E22C4                                             (0x001E22B6)
#define CAL_1D185A                                             (0x001D1856)
#define CAL_1F2814                                             (0x001F2814)
#define CAL_1F2804                                             (0x001F2804)
#define CAL_1D186C                                             (0x001D1868)
#define CAL_1F2834                                             (0x001F2834)
#define CAL_1F2824                                             (0x001F2824)
#define CAL_1D1E1F_OFS                                         (0x1E1B)
#define CAL_1D189A                                             (0x001D1896)
#define CAL_1E1161                                             (0x001E115C)
#define CAL_1D0900                                             (0x001D08FBUL)
#define CAL_1E0E5E                                             (0x001E0E59UL)
#define CAL_1E0DDE                                             (0x001E0DD9UL)
#define CAL_1E0D9E                                             (0x001E0D99UL)
#define CAL_1E0E1E                                             (0x001E0E19UL)
#define CAL_1D0919                                             (0x001D0914UL)
#define CAL_1E0B39                                             (0x001E0B34UL)
#define CAL_1E0BB9                                             (0x001E0BB4UL)
#define CAL_1E0C39                                             (0x001E0C34UL)
#define CAL_1E0BF9                                             (0x001E0BF4UL)
#define CAL_1D067F                                             (0x001D067A)
#define CAL_1D0691                                             (0x001D068C)
#define CAL_1D3A4C                                             (0x001D3A48)
#define CAL_1D068A                                             (0x001D0685)
#define CAL_1D3A10                                             (0x001D3A0C)
#define CAL_1D195C                                             (0x001D1958UL)
#define CAL_1D194C                                             (0x001D1948UL)
#define CAL_1E1540                                             (0x001E1532)
#define CAL_1D0600                                             (0x001D05FB)
#define CAL_1D118E                                             (0x001D118A)
#define CAL_1E28DC                                             (0x001E28CE)
#define CAL_1D05D8                                             (0x001D05D3)
#define CAL_1E277C                                             (0x001E276E)
#define CAL_1E2784                                             (0x001E2776)
#define CAL_1D05C1                                             (0x001D05BC)
#define CAL_1D1118                                             (0x001D1114)
#define CAL_1E25FC                                             (0x001E25EE)
#define CAL_1D0594                                             (0x001D058F)
#define CAL_1D10E4                                             (0x001D10E0)
#define CAL_1E2458                                             (0x001E244A)
#define CAL_1E2558                                             (0x001E254A)
#define CAL_1D059D                                             (0x001D0598)
#define CAL_1E24C8                                             (0x001E24BA)
#define CAL_1E24B8                                             (0x001E24AA)
#define CAL_1D0EF2                                             (0x001D0EEE)
#define CAL_1E2278                                             (0x001E226A)
#define CAL_1D0573                                             (0x001D056E)
#define CAL_1D10B0                                             (0x001D10AC)
#define CAL_1E230C                                             (0x001E22FE)
#define CAL_1D0217                                             (0x001D0212)
#define CAL_1E233C                                             (0x001E232E)
#define CAL_1D04C7                                             (0x001D04C2)
#define CAL_1D2E1F                                             (0x001D2E1B)
#define CAL_1E362C                                             (0x001E361E)
#define CAL_1D2E19                                             (0x001D2E15)
#define CAL_1E3620                                             (0x001E3612)
#define CAL_1E1206                                             (0x001E1200)
#define CAL_1E1276                                             (0x001E1270)
#define CAL_1D107C                                             (0x001D1078)
#define CAL_1D3470                                             (0x001D346C)
#define CAL_1D35D4                                             (0x001D35D0)
#define CAL_1D101A                                             (0x001D1016)
#define CAL_1D1044                                             (0x001D1040)
#define CAL_1D3315                                             (0x001D3311)
#define CAL_1D31D5                                             (0x001D31D1)
#define CAL_1D3494                                             (0x001D3490)
#define CAL_1D069F                                             (0x001D069A)
#define CAL_1D3AC0                                             (0x001D3ABC)
#define CAL_1D3AA0                                             (0x001D3A9C)
#define CAL_1E11F9                                             (0x001E11F4)
#define CAL_1E11FF                                             (0x001E11FA)
#define CAL_1D2E81                                             (0x001D2E7D)
#define CAL_1D2E41                                             (0x001D2E3D)
#define CAL_1D196C                                             (0x001D1968)
#define CAL_1D1CEC                                             (0x001D1CE8)
#define CAL_1D18DA                                             (0x001D18D6)
#define CAL_1E11E9                                             (0x001E11E4)
#define CAL_1E120A                                             (0x001E1204)
#define CAL_1D1CA2                                             (0x001D1C9E)
#define CAL_1D1CB2                                             (0x001D1CAE)
#define CAL_1D03EE                                             (0x001D03E9)
#define CAL_1E2270                                             (0x001E2262)
#define CAL_1E2268                                             (0x001E225A)
#define CAL_1D0698                                             (0x001D0693)
#define CAL_1D3A9A                                             (0x001D3A96)
#define CAL_1D1702                                             (0x001D16FE)
#define CAL_1D170C                                             (0x001D1708)
#define CAL_1F1214                                             (0x001F1214)
#define CAL_1D08A8                                             (0x001D08A3)
#define CAL_1D16F4                                             (0x001D16F0)
#define CAL_1F1184                                             (0x001F1184)
#define CAL_1D08BA                                             (0x001D08B5)
#define CAL_1F1264                                             (0x001F1264)
#define CAL_1D0418                                             (0x001D0413)
#define CAL_1D2C13                                             (0x001D2C0F)
#define CAL_1D040E                                             (0x001D0409)
#define CAL_1D2C0B                                             (0x001D2C07)
#define CAL_1D0413                                             (0x001D040E)
#define CAL_1D2C0F                                             (0x001D2C0B)
#define CAL_1D06DB                                             (0x001D06D6)
#define CAL_1E3396                                             (0x001E3388)
#define CAL_1D09EB                                             (0x001D09E6)
#define CAL_1D09F2                                             (0x001D09ED)
#define CAL_1F1ED4                                             (0x001F1ED4)
#define CAL_1F1EC8                                             (0x001F1EC8)
#define CAL_1D09F9                                             (0x001D09F4)
#define CAL_1D0A00                                             (0x001D09FB)
#define CAL_1F1F28                                             (0x001F1F28)
#define CAL_1F1F1C                                             (0x001F1F1C)
#define CAL_1D0A07                                             (0x001D0A02)
#define CAL_1D0A0E                                             (0x001D0A09)
#define CAL_1F1F7C                                             (0x001F1F7C)
#define CAL_1F1F70                                             (0x001F1F70)
#define CAL_1D0A15                                             (0x001D0A10)
#define CAL_1D0A1C                                             (0x001D0A17)
#define CAL_1F1FD0                                             (0x001F1FD0)
#define CAL_1F1FC4                                             (0x001F1FC4)
#define CAL_1D0A23                                             (0x001D0A1E)
#define CAL_1D0A2A                                             (0x001D0A25)
#define CAL_1F2024                                             (0x001F2024)
#define CAL_1F2018                                             (0x001F2018)
#define CAL_1D0A31                                             (0x001D0A2C)
#define CAL_1D0A38                                             (0x001D0A33)
#define CAL_1F2078                                             (0x001F2078)
#define CAL_1F206C                                             (0x001F206C)
#define CAL_1D0A3F                                             (0x001D0A3A)
#define CAL_1D0A46                                             (0x001D0A41)
#define CAL_1F20CC                                             (0x001F20CC)
#define CAL_1F20C0                                             (0x001F20C0)
#define CAL_1D0A4D                                             (0x001D0A48)
#define CAL_1D0A54                                             (0x001D0A4F)
#define CAL_1F2120                                             (0x001F2120)
#define CAL_1F2114                                             (0x001F2114)
#define CAL_1D0A5B                                             (0x001D0A56)
#define CAL_1D0A62                                             (0x001D0A5D)
#define CAL_1F2174                                             (0x001F2174)
#define CAL_1F2168                                             (0x001F2168)
#define CAL_1D0A69                                             (0x001D0A64)
#define CAL_1D0A70                                             (0x001D0A6B)
#define CAL_1F21C8                                             (0x001F21C8)
#define CAL_1F21BC                                             (0x001F21BC)
#define CAL_1D0A77                                             (0x001D0A72)
#define CAL_1D0A7E                                             (0x001D0A79)
#define CAL_1F221C                                             (0x001F221C)
#define CAL_1F2210                                             (0x001F2210)
#define CAL_1D09DD                                             (0x001D09D8)
#define CAL_1D09E4                                             (0x001D09DF)
#define CAL_1F1E80                                             (0x001F1E80)
#define CAL_1F1E74                                             (0x001F1E74)
#define CAL_1D0296                                             (0x001D0291)
#define CAL_1E1AC8                                             (0x001E1ABA)
#define CAL_1E20D0                                             (0x001E20C2)
#define CAL_1D029B                                             (0x001D0296)
#define CAL_1E1AD0                                             (0x001E1AC2)
#define CAL_1E20D8                                             (0x001E20CA)
#define CAL_1D035C                                             (0x001D0357)
#define CAL_1D0363                                             (0x001D035E)
#define CAL_1D27AA                                             (0x001D27A6)
#define CAL_1D038C                                             (0x001D0387)
#define CAL_1D0393                                             (0x001D038E)
#define CAL_1D2842                                             (0x001D283E)
#define CAL_1D06CD                                             (0x001D06C8)
#define CAL_1D06D4                                             (0x001D06CF)
#define CAL_1D3AFA                                             (0x001D3AF6)
#define CAL_1D0B40                                             (0x001D0B3C)
#define CAL_1D1CCC                                             (0x001D1CC8)
#define CAL_1D0E20_UL                                          (0x001D0E1CUL)
#define CAL_1D03B6_UL                                          (0x001D03B1UL)
#define CAL_1E11A9                                             (0x001E11A4UL)
#define CAL_1D07EB                                             (0x001D07E6UL)
#define CAL_1E3D9C                                             (0x001E3D8EUL)
#define CAL_1E3D84                                             (0x001E3D76UL)
#define CAL_1D0CCA                                             (0x001D0CC6UL)
#define CAL_1E20C4                                             (0x001E20B6UL)
#define CAL_1E1ABC                                             (0x001E1AAEUL)
#define CAL_1D0BC0                                             (0x001D0BBCUL)
#define CAL_1D1F91                                             (0x001D1F8DUL)
#define CAL_1E2D52                                             (0x001E2D44UL)
#define CAL_1E2D5E                                             (0x001E2D50UL)
#define CAL_1D075C                                             (0x001D0757)
#define CAL_1D3CC3                                             (0x001D3CBF)
#define CAL_1D3CC9                                             (0x001D3CC5)
#define CAL_1D0D64                                             (0x001D0D60)
#define CAL_1E2080                                             (0x001E2072)
#define CAL_1D066F                                             (0x001D066A)
#define CAL_1E2D46                                             (0x001E2D38)
#define CAL_1E2D3A                                             (0x001E2D2C)
#define CAL_1D0808                                             (0x001D0803UL)
#define CAL_1E02A3                                             (0x001E029EUL)
#define CAL_1D0801                                             (0x001D07FCUL)
#define CAL_1E029D                                             (0x001E0298UL)
#define CAL_1D08CD                                             (0x001D08C8)
#define CAL_1E07B3                                             (0x001E07AE)
#define CAL_1E0853                                             (0x001E084E)
#define CAL_1E08F3                                             (0x001E08EE)
#define CAL_1E0993                                             (0x001E098E)
#define CAL_1E0A33                                             (0x001E0A2E)
#define CAL_1E0803                                             (0x001E07FE)
#define CAL_1E08A3                                             (0x001E089E)
#define CAL_1E0943                                             (0x001E093E)
#define CAL_1E09E3                                             (0x001E09DE)
#define CAL_1E0A83                                             (0x001E0A7E)
#define CAL_1E0703                                             (0x001E06FE)
#define CAL_1D1610                                             (0x001D160CUL)
#define CAL_1D0815                                             (0x001D0810UL)
#define CAL_1F078E                                             (0x001F078EUL)
#define CAL_1F073E                                             (0x001F073EUL)
#define CAL_1F0752                                             (0x001F0752UL)
#define CAL_1D00F1                                             (0x001D00F1UL)
#define CAL_1D1E2D                                             (0x001D1E29UL)
#define CAL_1D1E45                                             (0x001D1E41UL)
#define CAL_1D1E39                                             (0x001D1E35UL)
#define CAL_1D1E33                                             (0x001D1E2FUL)
#define CAL_1D1E4B                                             (0x001D1E47UL)
#define CAL_1D1E3F                                             (0x001D1E3BUL)
#define CAL_1D007D                                             (0x001D007DUL)
#define CAL_1D198E                                             (0x001D198AUL)
#define CAL_1D048A                                             (0x001D0485UL)
#define CAL_1D0F52                                             (0x001D0F4EUL)
#define CAL_1D2D0D                                             (0x001D2D09UL)
#define CAL_1D2CDD                                             (0x001D2CD9UL)
#define CAL_1D0781                                             (0x001D077CUL)
#define CAL_1E36BA                                             (0x001E36ACUL)
#define CAL_1E169C                                             (0x001E168EUL)
#define CAL_1E178C                                             (0x001E177EUL)
#define CAL_1D1D5B                                             (0x001D1D57UL)
#define CAL_1D1D65                                             (0x001D1D61UL)
#define CAL_1D1CD2                                             (0x001D1CCEUL)
#define CAL_1D1F45                                             (0x001D1F41UL)
#define CAL_1D1F3B                                             (0x001D1F37UL)
#define CAL_1D1F4F                                             (0x001D1F4BUL)
#define CAL_1D1E75                                             (0x001D1E71UL)
#define CAL_1D1E85                                             (0x001D1E81UL)
#define CAL_1D1CC2                                             (0x001D1CBEUL)
#define CAL_1D1984                                             (0x001D1980UL)
#define CAL_1D197A                                             (0x001D1976UL)
#define CAL_1E1392                                             (0x001E138CUL)
#define CAL_1D18BE                                             (0x001D18BAUL)
#define CAL_1D18C8                                             (0x001D18C4UL)
#define CAL_1E134E                                             (0x001E1348UL)
#define CAL_1E1326                                             (0x001E1320UL)
#define CAL_1E133A                                             (0x001E1334UL)
#define CAL_1F2C23                                             (0x001F2C23UL)
#define CAL_1F2C2C                                             (0x001F2C2CUL)
#define CAL_1E10A1                                             (0x001E109CUL)
#define CAL_1F2BFF                                             (0x001F2BFFUL)
#define CAL_1F2C08                                             (0x001F2C08UL)
#define CAL_1E1061                                             (0x001E105CUL)
#define CAL_1D0521                                             (0x001D051CUL)
#define CAL_1D052A                                             (0x001D0525UL)
#define CAL_1D3195                                             (0x001D3191UL)
#define CAL_1D0314                                             (0x001D030FUL)
#define CAL_1D263F                                             (0x001D263BUL)
#define CAL_1D0AE9                                             (0x001D0AE4UL)
#define CAL_1D0AFA                                             (0x001D0AF5UL)
#define CAL_1E1121                                             (0x001E111CUL)
#define CAL_1D0ACD                                             (0x001D0AC8UL)
#define CAL_1D0AD2                                             (0x001D0ACDUL)
#define CAL_1E10E1                                             (0x001E10DCUL)
#define CAL_1D06C8_OFS                                         (0x06C3)
#define CAL_1E338E_OFS                                         (0x3380)
#define CAL_1D01EF                                             (0x001D01EA)
#define CAL_1D01F3                                             (0x001D01EE)
#define CAL_1E1516                                             (0x001E1508)
#define CAL_1E1528                                             (0x001E151A)
#define CAL_1D034F                                             (0x001D034A)
#define CAL_1D2782                                             (0x001D277E)
#define CAL_1D2787                                             (0x001D2783)
#define CAL_1D2773                                             (0x001D276F)
#define CAL_1D277D                                             (0x001D2779)
#define CAL_1D2778                                             (0x001D2774)
#define CAL_1D0E32                                             (0x001D0E2E)
#define CAL_1D2A73                                             (0x001D2A6F)
#define CAL_1D2A6E                                             (0x001D2A6A)
#define CAL_1D14C4                                             (0x001D14C0)
#define CAL_1E3A50                                             (0x001E3A42)
#define CAL_1D0EA8                                             (0x001D0EA4)
#define CAL_1D0EB4                                             (0x001D0EB0)
#define CAL_1F06B4                                             (0x001F06B4)
#define CAL_1E2240                                             (0x001E2232)
#define CAL_1E3A58                                             (0x001E3A4A)
#define CAL_1D0788                                             (0x001D0783)
#define CAL_1E3A26                                             (0x001E3A18)
#define CAL_1D1D32                                             (0x001D1D2EUL)
#define CAL_1D13FA                                             (0x001D13F6)
#define CAL_1D078E                                             (0x001D0789)
#define CAL_1D3D27                                             (0x001D3D23)
#define CAL_1D3D87                                             (0x001D3D83)
#define CAL_1D1358                                             (0x001D1354UL)
#define CAL_1E3544                                             (0x001E3536UL)
#define CAL_1D1334                                             (0x001D1330UL)
#define CAL_1E3534                                             (0x001E3526UL)
#define CAL_1D1346                                             (0x001D1342UL)
#define CAL_1D3C6E                                             (0x001D3C6AUL)
#define CAL_1D1322                                             (0x001D131EUL)
#define CAL_1E3524                                             (0x001E3516UL)
#define CAL_1D12EE                                             (0x001D12EAUL)
#define CAL_1E34F4                                             (0x001E34E6UL)
#define CAL_1D0708                                             (0x001D0703UL)
#define CAL_1D3C76                                             (0x001D3C72UL)
#define CAL_1D0FDE                                             (0x001D0FDA)
#define CAL_1D1000                                             (0x001D0FFC)
#define CAL_1D30A5                                             (0x001D30A1)
#define CAL_1D2FE5                                             (0x001D2FE1)
#define CAL_1D0AD7                                             (0x001D0AD2)
#define CAL_1F2844                                             (0x001F2844)
#define CAL_1D0268_OFS                                         (0x0263)
#define CAL_1D0273_OFS                                         (0x026E)
#define CAL_1E15AC_OFS                                         (0x159E)

#define ldpm_maf_11                                            (0x001D082E)   /* tco_plaus_diag */
#define TB_f42B2C_1                                            (0x001E047C)   /* tco_plaus_diag */
#define TB_f42B2C_2                                            (0x001E0482)   /* tco_plaus_diag */
#endif
