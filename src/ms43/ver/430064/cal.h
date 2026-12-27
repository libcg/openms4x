/* cal.h - MS430064 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430064_CAL_H
#define VER_430064_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D160E)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco                                      (0x001E03F8)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1                                            (0x001D05F2)
#define ldp_v_tia__tia                                         (0x001D0971)   /* axis of v_tia */
#define ldpm_vb_1                                              (0x001D0288)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb                                 (0x001D0395)
#define ldp_vb__ivvthpwm                                       (0x001D05F9)
#define ldpm_n_32_12                                           (0x001D0464)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is                                    (0x001D04F6)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is                            (0x001D0500)   /* iga_base */
#define ldpm_n_32_7                                            (0x001D0263)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp                               (0x001D05FE)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldp_isapwm__pvs_isa_isapwm                             (0x001D145E)   /* isa_load_and_pvs_calc */
#define ip_pvs_isa_isapwm__isapwm                              (0x001E395A)   /* isa_load_and_pvs_calc */
#define ldp_pvs_cor_rpl__fac_pvs_isa                           (0x001D0E9C)   /* isa_load_and_pvs_calc */
#define ldp_n_32__fac_pvs_isa                                  (0x001D03B7)   /* isa_load_and_pvs_calc */
#define ip_fac_pvs_isa__pvs_cor_rpl__n                         (0x001D2A9A)   /* isa_load_and_pvs_calc: map over pvs_cor_rpl x v_40080 */
#define ldp_isapwm__fac_pq_isa                                 (0x001D0E7C)   /* isa_load_and_pvs_calc */
#define ip_fac_pq_isa__isapwm                                  (0x001D2A96)   /* isa_load_and_pvs_calc */
#define ldpm_n_32_1                                            (0x001D080E)   /* vls_diag */
#define ldpm_tam_dew_1                                         (0x001D0825)   /* teg_dew_model */
#define ldp_n_dif_spi__isapwm_n_sp_add_s                       (0x001D05A7)   /* map_sched_rr */
#define ldpm_maf_add_cor_1                                     (0x001D027B)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr                               (0x001D0AFC)   /* rough_road_detect */
#define ldp_toil__tmag                                         (0x001D0982)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron                              (0x001D0430)   /* map_sched_rr */
#define ldpm_toil_2                                            (0x001D02DD)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra                                   (0x001D0369)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco                                   (0x001D041F)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag                                  (0x001D0399)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max                              (0x001D03D1)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is                                (0x001D042B)   /* map_sched_rr */
#define ldp_tia__isapwm_tia_add                                (0x001D05D1)   /* map_sched_rr */
#define ldpm_tia_1                                             (0x001D05D6)   /* map_sched_rr */
#define ldpm_tco_17                                            (0x001D032A)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8                                             (0x001D04C2)   /* map_sched_rr */
#define ldp_tco__n_max_inf                                     (0x001D0706)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2                                (0x001D0728)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco                                   (0x001D0418)   /* map_sched_rr */
#define ldp_tco__tmag                                          (0x001D098D)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu                                    (0x001D03AC)   /* map_sched_rr */
#define ldpm_tco_10                                            (0x001D068F)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag                        (0x001D040C)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag                                  (0x001D039E)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max                              (0x001D03D6)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is                                (0x001D0426)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi                                   (0x001D03E0)   /* map_sched_rr */
#define ldpm_tco_16                                            (0x001D05E4)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var                                (0x001D0415)   /* map_sched_rr */
#define ldpm_tco_7                                             (0x001D08ED)   /* map_sched_rr */
#define ldpm_tco_1                                             (0x001D0911)   /* map_sched_rr */
#define ldpm_tco_4                                             (0x001D01FD)   /* map_sched_rr */
#define ldpm_tco_9                                             (0x001D08A4)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa                                (0x001D01A8)   /* sa_diag */
#define ldpm_tco_18                                            (0x001D092C)   /* map_sched_rr */
#define ldp_tco__thd_er                                        (0x001D03F2)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc                               (0x001D0195)   /* iga_puc_deacc */
#define ldpm_tco_19                                            (0x001D0527)   /* iga_tco_ch */
#define ldpm_tco_6                                             (0x001D0357)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add                              (0x001D05DD)   /* map_sched_rr */
#define ldpm_tco_st_9                                          (0x001D030A)   /* teg_dew_model */
#define ldp_tco_st__dist                                       (0x001D02CB)   /* dist_min_calc */
#define ldpm_tco_st_4                                          (0x001D0333)   /* map_sched_rr, t_dly_tco_calc */
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0D1E)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0D30)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D166E)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D03C4)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D10DA)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D1764)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D115A)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D133C)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D11E4)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0EB6)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D16E2)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D1700)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D118A)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0DFE)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0F5A)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0EEE)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1732)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D1744)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D1068)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0D9E)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D07B1)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0EE4)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D036E)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D1630)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0D8C)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D04FB)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D0507)   /* iga_base */
#define ldpm_maf_13                                            (0x001D15FC)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D0604)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D04C7)   /* iga_base */
#define ldpm_maf_20                                            (0x001D060A)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D03A3)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D0204)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F2AD6)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D163A)
#define ip_teg__v_teg                                          (0x001F0824)
#define ip_cps_vb_add__vb                                      (0x001E18DE)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D2896)
#define ip_tia__v_tia                                          (0x001E0F29)
#define ip_ti_add_dly__vb                                      (0x001E06CE)
#define ldp_v_toil__toil                                       (0x001D0998)
#define ip_toil__v_toil                                        (0x001E0FA5)
#define ldpm_tco_3                                             (0x001D0321)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001E00C4)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D018C)
#define id_t_sav_on__tco_st                                    (0x001E13F0)
#define ldp_tco__t_sap_on                                      (0x001D0183)
#define id_t_sap_on__tco_st                                    (0x001E13E0)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001F05EE)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001F05AE)
#define ldpm_tco_st_7                                          (0x001D07DC)
#define ldpm_km_ctr_1                                          (0x001D0BE4)
#define ldp_cppwm__cppwm_cps                                   (0x001D0C46)
#define ip_cppwm_cps__cppwm                                    (0x001E1514)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D1328)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D0702)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D3C0D)
#define ip_n_max_diag__pvs_av                                  (0x001D3C07)
#define ip_ivvthpwm__tmag__vb                                  (0x001D3816)
#define id_n_max_lgrd__gear                                    (0x001E11C0)
#define id_n_max_lgrd_at__gear                                 (0x001E11CC)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E04CC)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E04FC)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E0414)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E0444)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D2B2A)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3C0F)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3C13)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3C1F)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D3C0A)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D3C2B)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D27D0)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2BE5)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D37E4)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2EDF)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2ECF)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2F1F)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D367C)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2DF1)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D3812)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D2631)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D26B1)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D2671)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D26F1)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D2824)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2A56)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0F41)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D2A29)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3A5E)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2BD7)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1E2D)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D2A19)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D394A)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2B73)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2C09)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2C19)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D3676)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D1904)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2BC3)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0CB1)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0CB9)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0EA1)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0E99)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0EA9)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2BDF)   /* map_sched_rr */
#define ip_ti_tco_ch__tco                                      (0x001E0D09)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco                                   (0x001E0D11)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr                           (0x001E0E19)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr                        (0x001E0E39)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down (0x001E1EAA)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up     (0x001E1F2A)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf                              (0x001E2936)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh                                 (0x001E1FDE)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh                                 (0x001E201A)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor                                  (0x001E2846)   /* cp_lam_cor */
#define ip_dist_min__tco_st                                    (0x001E1D92)   /* dist_min_calc */
#define ip_isapwm_at__tco                                      (0x001E2376)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia                                 (0x001E2766)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo                              (0x001E2786)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb                                   (0x001D286A)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps                          (0x001E245A)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil                               (0x001E277A)   /* map_sched_rr */
#define ip_isapwm__tco                                         (0x001E220A)   /* map_sched_rr */
#define ip_isapwm_acin__tco                                    (0x001E2286)   /* map_sched_rr */
#define ip_isapwm_dri__tco                                     (0x001E246A)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco                                (0x001E2476)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco                                   (0x001E14D0)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco                            (0x001E24EA)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco                            (0x001E24F6)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia                                 (0x001E276E)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av                                 (0x001D2C29)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F27BC)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F27B4)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D2A50)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E2516)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1E3A)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1E92)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1E2E)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1E9E)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E3562)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E14C4)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E359E)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001E01F4)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001E0214)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001E020C)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001E01EC)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int                        (0x001E2C3C)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf                            (0x001E3DFE)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf                            (0x001E3E06)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf                            (0x001E3F0E)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf                            (0x001E3F16)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf                               (0x001E3CFE)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf                               (0x001E3D7E)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf                               (0x001E3E0E)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf                               (0x001E3E8E)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh                               (0x001E2968)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st                                (0x001D1DE1)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E0665)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E064C)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F2A64)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E1450)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D2864)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D3800)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F153C)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F1524)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F152C)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F1324)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F13A4)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F1424)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F14A4)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E21BE)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2E97)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2E9B)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2F43)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2F87)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E1400)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E3BD6)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3C33)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E35BA)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D1890)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D35B6)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D3636)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D35F6)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D278C)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E12EC)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E3BDE)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E12FC)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001F0200)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E12DC)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E3B4C)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001F0240)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001F0280)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F1D54)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D2629)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E0378)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E03B8)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E17EE)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D18A8)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D0094)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E0408)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F2C24)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2B83)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D0861)
#define ldpm_tco_14                                            (0x001D095A)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D085A)
#define ldpm_tco_st_10                                         (0x001D0963)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0E59)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0E71)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E05B4)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D18B2)
#define id_n_hys_min_puc__vs__gear                             (0x001D1CBA)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1CD2)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1C5A)
#define id_t_max_ls__tco_st                                    (0x001D1E1B)
#define ldp_f3BD0C                                             (0x001D08B3)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define ip_ti_amp_cor__fac_amp                                 (0x001F1294)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define ldp_n_grd__isapwm_d_is                                 (0x001D0596)   /* isa_idle_pid_update axis over (eng_rpm_accel + 0x80) */
#define ip_isapwm_d_is__n_grd                                  (0x001D37FC)   /* isa_idle_pid_update curve read into isapwm_d_is */
#define ldpm_n_dif_cor_2                                       (0x001D1100)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_neg_i_is__n_dif_kor                          (0x001E2546)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ip_isapwm_pos_i_is__n_dif_cor                          (0x001E2556)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ldp_n_dif_cor__isapwm_p_is                             (0x001D1112)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_p_is__n_dif_cor                              (0x001D3806)   /* isa_idle_pid_update curve read into isapwm_p_is */
#define ldpm_tco_2                                             (0x001D060D)   /* teg_model_update axis over tco */
#define ip_lamb_ch_max_sa__tco                                 (0x001E2978)   /* teg_model_update curve, the lamb_ch upper limit */
#define ip_lamb_ch_min_sa__tco                                 (0x001E2988)   /* teg_model_update curve, the lamb_ch lower limit */
#define ldp_n__tps_max_tps_ratio_diag                          (0x001D0A62)   /* thr_pos_plaus_diag axis over n_32 */
#define ip_tps_max_tps_ratio_diag__n                           (0x001F2154)   /* thr_pos_plaus_diag curve, the tps_av_1_lo_u8/tps_av_2_lo_u8 limit */
#define ldpm_n_32_28                                           (0x001D01B8)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldpm_maf_sub_diag_1                                    (0x001D01C5)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define id_tco_sp_ect_acin__n__maf_sub                         (0x001D1E95)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define id_tco_sp_ect__n__maf_sub                              (0x001D1E4D)   /* eng_thermal_rpm_limit map read into tco_sp */
#define ldp_n_32__ectpwm_add                                   (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldp_n__thd_er_is_diag                                  (0x001D16D8)   /* eng_rough_run_segment_calc map axis over n_engine */
#define ldp_maf__thd_er_is_diag                                (0x001D0892)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define ip_thd_er_is_diag__n__maf                              (0x001F1134)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define ldp_tco_sp__ectpwm_add                                 (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define id_ectpwm_add__n__tco_sp                               (0x001D18B8)   /* eng_thermal_rpm_limit map read into v_40181 */
#define ldp_tco_dif__ectpwm_p                                  (0x001D02F8)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define ip_ectpwm_p__tco_dif                                   (0x001D25F5)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define ip_ectpwm_i__tco_dif                                   (0x001D25ED)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define ldp_n_32_mon__maf_sub_mon                              (0x001F2AB2)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_av_mon__maf_sub_mon                            (0x001F2ABB)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_maf_sub_mon                                         (0x001F2BA4)   /* mon_l2_maf_error_check map */
#define ldp_tps_av_mon__fac_tps_isa_mon                        (0x001F2A8F)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_fac_tps_isa_mon                                     (0x001F2B5C)   /* mon_l2_maf_error_check curve (divisor scale) */
#define ldp_n_32_mon__pq_main_col_tq                           (0x001F2AC4)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_sum_av_mon__pq_main_col                        (0x001F2ACD)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_pq_main_col_tq_mon                                  (0x001F2BE4)   /* mon_l2_maf_error_check map */
#define ldp_isapwm__fac_pq_isa_mon                             (0x001F2B46)   /* mon_l2_maf_error_check axis over idle_tq_reserve */
#define ip_fac_pq_isa_mon                                      (0x001F2B58)   /* mon_l2_maf_error_check curve (read twice) */
#define ldp_pq_turb_sys_mon__fac_pq_isa                        (0x001F2AA8)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_maf_max_isa_mon                                     (0x001F2CFA)   /* mon_l2_maf_error_check curve (muldiv factor) */
#define ldp_maf_sub__maf_sub_mmv_thd_mon                       (0x001F2AAF)   /* mon_l2_maf_error_check axis over the high byte */
#define ip_maf_sub_mmv_thd_mon                                 (0x001F2BA2)   /* mon_l2_maf_error_check curve (subtracted from the high byte) */
#define ldp_n_32__iga_ref_mon                                  (0x001F2A96)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__iga_ref_mon                                   (0x001F2A9F)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_iga_ref_mon                                         (0x001F2B62)   /* mon_l2_ign_tq_limit map */
#define ldp_iga_dif_av__eff_iga_mon                            (0x001F2A86)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define ip_eff_iga_mon                                         (0x001F2B50)   /* mon_l2_ign_tq_limit curve */
#define ldp_n_32__tqi_ref_mon                                  (0x001F2B2F)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__tqi_ref_mon                                   (0x001F2B40)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_tqi_ref_mon                                         (0x001F2CBA)   /* mon_l2_ign_tq_limit map, the factor */
#define ldp_n_32__tqi_dif_max_mon                              (0x001F2B25)   /* mon_l2_tqi_av_check axis over mon_l2_rpm_cmp */
#define ldp_tqi_sp__tqi_dif_max_mon                            (0x001F2B2A)   /* mon_l2_tqi_av_check axis over v_406AD */
#define ip_tqi_dif_max_mon                                     (0x001F2CAA)   /* mon_l2_tqi_av_check map, the threshold tqi_dif_max_mon */
#define ldp_n_32_mon__tqi_max_mon                              (0x001F2B01)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_pvs_max_mon__tqi_max_mon                           (0x001F2B0A)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define ip_tq_max_mon                                          (0x001F2C6A)   /* mon_l2_load_limit_step first map */
#define ldp_n_32_mon__tq_loss_mon                              (0x001F2ADD)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_tco_mon__tq_loss_mon                               (0x001F2AE6)   /* mon_l2_load_limit_step axis over tco_mon */
#define ip_tq_loss_mon                                         (0x001F2C2A)   /* mon_l2_load_limit_step second map */
#define ip_lam_i_is_2__n__maf                                  (0x001D38B2)   /* f_5BE52 map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ip_lam_i_is_1__n__maf                                  (0x001D38AE)   /* f_5BE52 map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p_is__n__maf                                (0x001D38F6)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ldpm_n_32_30                                           (0x001D0698)   /* lam_adapt_limits_update axis over n_32 */
#define ip_maf_ti_ad_max__n                                    (0x001D3A66)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define ip_maf_ti_ad_min__n                                    (0x001D3A6C)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define ip_lam_pos_p_is__n__maf                                (0x001D393A)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ip_lam_i_2__n__maf                                     (0x001D386E)   /* f_5BFEA map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ldpm_n_32_21                                           (0x001D0635)   /* lam_bank_trim_clamp_step axis over n_32 */
#define ip_maf_dly_ad_min__n                                   (0x001E2C30)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define ip_maf_dly_ad_max__n                                   (0x001E2C24)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define ip_lam_i_1__n__maf                                     (0x001D382E)   /* f_5BFEA map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p__n__maf                                   (0x001D38B6)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ip_lam_pos_p__n__maf                                   (0x001D38FA)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ldp_n_32__iga_ch_is                                    (0x001D04A4)   /* iga_corr_curve_update curve axis over n_32 */
#define ip_iga_ch_is__n                                        (0x001D2DBF)   /* iga_corr_curve_update curve over n_32 */
#define ldpm_n_32_26                                           (0x001D0480)   /* iga_corr_curve_update map axis over n_32 */
#define ldpm_maf_10                                            (0x001D0489)   /* iga_corr_curve_update map axis over maf_hi8 */
#define ip_iga_ch__n__maf                                      (0x001D2CFF)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define ip_iga_ch_cat_var__n__maf                              (0x001D2D7F)   /* iga_corr_curve_update map read */
#define ldp_tco_st__t_ch_dew_max                               (0x001D07AB)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define ip_t_ch_dew_max__tco_st                                (0x001E3BCC)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define ldpm_n_32_27                                           (0x001D0782)   /* opstate_fan_or_aux_req axis over n_32 */
#define ip_pvs_min_at_2_ef__n_32                               (0x001D3DD8)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define ip_pvs_min_at_3_ef__n_32                               (0x001D3DDD)   /* ... gear_ef 3 */
#define ip_pvs_min_at_4_ef__n_32                               (0x001D3DE2)   /* ... gear_ef 4 */
#define ip_pvs_min_at_5_ef__n_32                               (0x001D3DE7)   /* ... gear_ef 5 and 6 */
#define ip_pvs_min_at_1_ef__n_32                               (0x001D3DD3)   /* ... other gear_ef */
#define ip_pvs_min_mt_2_ef__n_32                               (0x001D3DF1)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define ip_pvs_min_mt_3_ef__n_32                               (0x001D3DF6)   /* ... gear 3 */
#define ip_pvs_min_mt_4_ef__n_32                               (0x001D3DFB)   /* ... gear 4 */
#define ip_pvs_min_mt_5_ef__n_32                               (0x001D3E00)   /* ... gear 5 */
#define ip_pvs_min_mt_1_ef__n_32                               (0x001D3DEC)   /* ... other gear */
#define ldp_n_32__n_max_cycnr_diag                             (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define id_n_max_cycnr_diag__n                                 (0x001D1CF5)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define ldp_tia__n_vim_tia                                     (0x001D0731)   /* disa_flap_ctrl_update axis over tia */
#define ip_n_vim_tia__tia                                      (0x001E35AA)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define ldp_n_vim__pvs_fl_vim                                  (0x001D0B6C)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define id_pvs_fl_vim__n_vim                                   (0x001D1D4D)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define ldpm_n_vim_1                                           (0x001D0B7E)   /* disa_flap_ctrl_update y axis over v_411BC */
#define ldp_maf__vim_pl                                        (0x001D0B90)   /* disa_flap_ctrl_update x axis over v_411BA */
#define id_vim_pl__n_vim__maf                                  (0x001D1F1F)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define id_vim_fl__n_vim                                       (0x001D1F17)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define ldpm_n_32_6                                            (0x001D0616)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define ldp_tps_av__maf_1_diag                                 (0x001D11C2)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define ip_maf_1_diag__n__tps_av                               (0x001E2A18)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define id_saf_kgh_diag_min__n__maf                            (0x001D1D9D)   /* sa_diag_flow_fsm */
#define id_saf_kgh_diag_max__n__maf                            (0x001D1D5D)   /* sa_diag_flow_fsm */
#define ldpm_maf_kgh_6                                         (0x001D1564)   /* f_5CD9E axis over maf_kgh */
#define ip_t_dly_puc__maf_kgh                                  (0x001E3CDE)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define ip_t_dly_sap__maf_kgh                                  (0x001E3CEE)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define ip_t_dly_hst__maf_kgh                                  (0x001E3C9E)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define ip_fac_lam_dly__n__maf                                 (0x001E20AA)   /* f_5CD9E map read */
#define ip_t_vls_cyc_afl_max__n__maf                           (0x001E02F8)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ip_t_vls_cyc_afr_max__n__maf                           (0x001E0338)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ldp_n__o2_int_max_at                                   (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define ldp_maf__o2_int_max_at                                 (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over maf_high_byte */
#define id_o2_int_max_at__n__maf                               (0x001E11F4)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define id_o2_int_max_mt__n__maf                               (0x001E123C)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define ldp_vls_cat_o2_sum__o2_cat_int_m                       (0x001D134E)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define ip_o2_cat_int_max__vls_cat_o2_su                       (0x001D3C47)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define ldpm_n_32_24                                           (0x001D02D4)
#define ldpm_n_32_22                                           (0x001D0342)
#define ldpm_cam_dif_ctl_x_1                                   (0x001D07B6)
#define ldpm_dly_ivvt_y_1                                      (0x001D07BF)
#define ldpm_n_32_47                                           (0x001D09A9)
#define ip_toil_max_ivvt_diag__n                               (0x001E0FBB)
#define ip_toil_min_ivvt_diag__n                               (0x001E0FBF)
#define ldp_vel_drift__ivvthpwm_cor_ad                         (0x001D008D)
#define id_ivvthpwm_cor_ad__vel_drift                          (0x001D1954)

/* from ee_records.c */
#define ldpm_n_15                                              (0x001D1200)
#define ip_maf_max_cyl_lam__n                                  (0x001D3974)
#define ip_maf_max_cyl_lam_ad__n                               (0x001D397A)
#define ip_maf_min_cyl_lam__n                                  (0x001D3A00)
#define ip_maf_min_cyl_lam_ad__n                               (0x001D3A06)

/* from fault_monitor.c */
#define ip_gain_knk__n                                         (0x001D2C63)

/* from fuel.c */
#define ldpm_n_2                                               (0x001D104C)
#define ldpm_maf_3                                             (0x001D1776)
#define ip_ti_tco_2_is_ivvt__n__maf                            (0x001F188C)
#define ip_ti_tco_1_is_ivvt__n__maf                            (0x001F1544)
#define ldpm_n_11                                              (0x001D0B4A)
#define ldpm_maf_8                                             (0x001D1784)
#define ip_ti_tco_2_pl_ivvt_1__n__maf                          (0x001F18D4)
#define ip_ti_tco_1_pl_ivvt_1__n__maf                          (0x001F158C)
#define ip_ti_tco_2_pl_ivvt_2__n__maf                          (0x001F1A54)
#define ip_ti_tco_1_pl_ivvt_2__n__maf                          (0x001F170C)
#define ldpm_ti_tot_2                                          (0x001D152E)
#define ip_soi_tco_2_is__n__ti                                 (0x001E0050)
#define ip_soi_tco_1_is__n__ti                                 (0x001D3E2D)
#define ldpm_n_1                                               (0x001D153C)
#define ldpm_ti_tot_1                                          (0x001D154E)
#define ip_soi_tco_2_pl__n__ti                                 (0x001E0074)
#define ip_soi_tco_1_pl__n__ti                                 (0x001E0000)
#define ldpm_tco_21                                            (0x001D01DA)
#define id_ti_tco_neg_wf__tco                                  (0x001D1EDD)
#define id_ti_tco_pos_wf__tco                                  (0x001D1EE5)
#define ldpm_n_32_49                                           (0x001D01D1)
#define id_ti_inc_wf__n                                        (0x001E1478)
#define id_ti_dec_wf__n                                        (0x001E1468)
#define ldp_tco_ex__n_ecf                                      (0x001D06F5)
#define ip_n_ecf__tco_ex                                       (0x001D3BF6)
#define ldp_n_ecf__n_ecf_min_accin                             (0x001D00C2)
#define id_n_ecf_min_accin__n_ecf                              (0x001D1C9A)
#define tbl_ldpm_temp_mmv_sub_cat_1                            (0x001D0040)
#define ip_n_ecf_temp_cat__temp_cat                            (0x001D3BFC)
#define ldp_vs__n_ecf_vs_cor                                   (0x001D06FC)
#define ip_n_ecf_vs_cor__vs                                    (0x001D3C02)
#define ldp_n_ecf_cor_fil__n_perc_ecf                          (0x001D071C)
#define ip_n_perc_ecf__n_ecf_cor_fil                           (0x001D3C25)
#define ldp_ecfpwm_ecf__isapwm_ecf_add                         (0x001D059B)
#define ip_isapwm_ecf_add__ecfpwm                              (0x001E2502)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11B4)
#define ip_759C6                                               (0x001D393E)

/* from load_model.c */
#define ldpm_n_32_16                                           (0x001D002CUL)
#define ldpm_n_32_10                                           (0x001D069FUL)
#define ldpm_map_1                                             (0x001D120EUL)
#define id_map_grd_iga_tra__n                                  (0x001F2A74UL)
#define id_map_grd_tra_knk__n                                  (0x001F2A7CUL)
#define ip_maf_vo_1__map__n                                    (0x001E2CA0UL)
#define ip_maf_vo_2__map__n                                    (0x001E2D60UL)
#define ip_maf_vo_3__map__n                                    (0x001E2E20UL)
#define ip_maf_vo_4__map__n                                    (0x001E2EE0UL)
#define ip_maf_vo_5__map__n                                    (0x001E2FA0UL)
#define ip_maf_vo_6__map__n                                    (0x001E3060UL)
#define ip_maf_vo_7__map__n                                    (0x001E3120UL)
#define ip_maf_vo_8__map__n                                    (0x001E31E0UL)

/* from opstate.c */
#define ldp_n_32__maf_mmv_pu                                   (0x001D0688)
#define ip_maf_mmv_pu__n                                       (0x001D3A58)
#define tbl_ldp_n_32__deacc_n                                  (0x001D0031)
#define ldpm_n_32_45                                           (0x001D0086)
#define id_t_slow_pu_iga__n                                    (0x001D1E21)
#define id_t_slow_pu_isa__n                                    (0x001D1E27)
#define id_isapwm_slow_pu__n                                   (0x001E11B4)
#define ldpm_toil_3                                            (0x001D0036)
#define id_dly_st_ivvt__toil                                   (0x001D18AC)
#define ldpm_tco_st_6                                          (0x001D0235)
#define ip_cam_sp_add_in_ch_2_is_at__tco                       (0x001D1FF4)
#define ip_cam_sp_add_ex_ch_2_is_at__tco                       (0x001D1FB4)
#define ip_cam_sp_add_in_ch_2_is_mt__tco                       (0x001D2014)
#define ip_cam_sp_add_ex_ch_2_is_mt__tco                       (0x001D1FD4)
#define ip_cam_sp_add_cat_pl_ex__tco_st_                       (0x001D1F94)
#define tbl_ldpm_tco_st_2                                      (0x001D0161)
#define ip_t_ch_2_n_sp__tco_st__km_ctr                         (0x001E3B8C)
#define ldpm_tco_st_3                                          (0x001D02E6)
#define ip_dri_n_sp_add_ch_2__tco_st__km                       (0x001E1E46)
#define ip_n_sp_add_ch_2__tco_st__km_ctr                       (0x001E34FE)
#define id_pvs_fl_ivvt__n                                      (0x001D1D3D)
#define id_pvs_fl__n                                           (0x001D1D2D)
#define ldpm_pvs_max_2                                         (0x001D077B)
#define ip_pvs_grd_max_neg_er__pvs_max                         (0x001D3DC7)
#define tbl_ldpm_n_32_16                                       (0x001D002C)
#define id_pvs_grd_iga_tra__n                                  (0x001D1D55)
#define ldpm_n_32_23                                           (0x001D0071)
#define id_pvs_grd_tra_knk__n                                  (0x001D1D59)
#define ip_pvs_grd_max_pos_er__pvs_max                         (0x001D3DCD)

/* from scheduler.c */
#define ldp_vs__fac_iga_tra_gear                               (0x001D0372)   /* vs axis (y) of ip_fac_iga_tra_gear__gear__vs */
#define ip_fac_iga_tra_gear__gear__vs                          (0x001D27DC)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define ldpm_fac_amp_1                                         (0x001D11F2UL)
#define ip_n_min_diag_sa__fac_amp                              (0x001D3C19UL)
#define ip_maf_kgh_max_diag_sa__fac_amp                        (0x001E2C58UL)
#define ip_maf_min_diag_sa__fac_amp                            (0x001D3A0CUL)

/* from speed_limits.c */
#define ldpm_gear_3                                            (0x001D00DF)   /* axis over gear */
#define id_n_max_at__gear                                      (0x001D1CEA)   /* automatic: curve into n_max */
#define id_n_max_max_at__gear                                  (0x001D1CF9)   /* automatic: curve into n_max_max */
#define id_n_max_mt__gear                                      (0x001D1D05)   /* manual: curve into n_max */
#define id_n_max_max_mt__gear                                  (0x001D1CFF)   /* manual: curve into n_max_max */
#define ldp_n_vs_cru__gear                                     (0x001D0B10)   /* axis over v_4082A */
#define id_gear__n_vs_cru                                      (0x001D192E)   /* curve: detected gear */
#define id_n_max_vs_max_at__gear                               (0x001E11D8)   /* automatic: rpm ceiling curve */
#define id_n_max_vs_max_mt__gear                               (0x001E11E4)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define ldp_ecfpwm_ecf__temp_ecf_up_1                          (0x001D0817)
#define ldp_ecfpwm_ecf__temp_ecf_up_2                          (0x001D081E)
#define ldp_saf_kgh__temp_sap_up                               (0x001D1692)
#define ldpm_n_17                                              (0x001D0C76)
#define ldpm_maf_17                                            (0x001D0C88)
#define ip_temp_sp_tco__n__maf                                 (0x001E052C)
#define ip_temp_sp_toil__n__maf                                (0x001E056C)
#define ldpm_temp_sp_toil_dif_1                                (0x001D0CB6)
#define ip_temp_fac_toil__temp_sp_toil_d                       (0x001E04C4)
#define ip_temp_wall_fac_toil__temp_sp_t                       (0x001E0630)
#define ip_crlc_fac_toil__tempsptoildif                        (0x001D2462)
#define ip_crlc_wall_fac_toil__tmptoildi                       (0x001D2496)
#define ldpm_maf_kgh_17                                        (0x001D0C64)
#define ip_temp_sub_puc_up_1__maf_kgh                          (0x001F0A7C)
#define ip_temp_sub_puc_up_2__maf_kgh                          (0x001F0A8C)
#define ip_temp_sub_wall_puc_up_1__maf_k                       (0x001F0C9C)
#define ip_temp_sub_wall_puc_up_2__maf_k                       (0x001F0CAC)
#define ldpm_fac_ti_dif_i_1                                    (0x001D083C)
#define ldpm_iga_dif_1                                         (0x001D0849)
#define ldpm_vs_17                                             (0x001D0868)
#define ldpm_maf_int_puc_temp_sub_1                            (0x001D0C52)
#define ldpm_maf_kgh_18                                        (0x001D0C9A)
#define ip_crlc_dew_wall_down__maf_kgh                         (0x001D2456)
#define ip_crlc_dew_wall_up__maf_kgh                           (0x001D245C)
#define ip_temp_fac_maf_fac_ti_dif__maf                        (0x001E0474)
#define ip_temp_fac_maf_iga_dif__maf                           (0x001E047C)
#define ip_temp_fac_maf_vs__maf                                (0x001E0484)
#define ip_temp_wall_fac_maf_fac_ti_dif_                       (0x001E05E0)
#define ip_temp_wall_fac_maf_iga_dif__ma                       (0x001E05E8)
#define ip_temp_wall_fac_maf_vs__maf                           (0x001E05F0)
#define ip_crlc_dec_puc_up_1__maf_int_pu                       (0x001E18EE)
#define ip_crlc_dec_puc_up_2__maf_int_pu                       (0x001E190E)
#define ip_crlc_dec_up_1__n__maf                               (0x001E192E)
#define ip_crlc_dec_up_2__n__maf                               (0x001E19AE)
#define ip_crlc_inc_up_1__n__maf                               (0x001E1A4A)
#define ip_crlc_inc_up_2__n__maf                               (0x001E1ACA)
#define ip_crlc_wall_dec_puc_up_1__maf_i                       (0x001E1B4A)
#define ip_crlc_wall_dec_puc_up_2__maf_i                       (0x001E1B6A)
#define ip_crlc_wall_dec_up_1__n__maf                          (0x001E1B8A)
#define ip_crlc_wall_dec_up_2__n__maf                          (0x001E1C0A)
#define ip_crlc_wall_inc_up_1__n__maf                          (0x001E1C8A)
#define ip_crlc_wall_inc_up_2__n__maf                          (0x001E1D0A)
#define ip_temp_ecf_up_1__ecfpwm_ecf__ma                       (0x001F0844)
#define ip_temp_ecf_up_2__ecfpwm_ecf__ma                       (0x001F088C)
#define ip_temp_fac_ti_dif_up__n__fac_ti                       (0x001F08D4)
#define ip_temp_iga_dif_up__n__iga_dif_i                       (0x001F0994)
#define ip_temp_sap_up__saf_kgh__maf_kgh                       (0x001F09F4)
#define ip_temp_sub_ivvt_fl_up_1__n                            (0x001F0A3C)
#define ip_temp_sub_ivvt_fl_up_2__n                            (0x001F0A5C)
#define ip_temp_sub_up_1__n__maf                               (0x001F0A9C)
#define ip_temp_sub_up_2__n__maf                               (0x001F0B1C)
#define ip_temp_sub_vs_up_1__n__vs                             (0x001F0B9C)
#define ip_temp_sub_vs_up_2__n__vs                             (0x001F0BFC)
#define ip_temp_sub_wall_ivvt_fl_up_1__n                       (0x001F0C5C)
#define ip_temp_sub_wall_ivvt_fl_up_2__n                       (0x001F0C7C)
#define ip_temp_sub_wall_up_1__n__maf                          (0x001F0CBC)
#define ip_temp_sub_wall_up_2__n__maf                          (0x001F0D3C)
#define ip_temp_sub_wall_vs_up_1__n__vs                        (0x001F0DBC)
#define ip_temp_sub_wall_vs_up_2__n__vs                        (0x001F0E1C)
#define ip_temp_wall_ecf_up_1__ecfpwm_ec                       (0x001F0E7C)
#define ip_temp_wall_ecf_up_2__ecfpwm_ec                       (0x001F0EC4)
#define ip_temp_wall_fac_ti_dif_up__n__f                       (0x001F0F0C)
#define ip_temp_wall_iga_dif_up__n__iga_                       (0x001F0FCC)
#define ip_temp_wall_sap_up__saf_kgh__ma                       (0x001F102C)

/* from throttle_adapt.c */
#define ldpm_n_32_3                                            (0x001D05B3)   /* axis over n_32 */
#define ldpm_pvs_3                                             (0x001D17CE)   /* axis over pvs */
#define ip_tps_sp_pvs__pvs__n                                  (0x001F23CC)   /* map, added to tps_sp_pvs_add_low_n */
#define ldpm_pvs_2                                             (0x001D112C)   /* axis over pvs */
#define ip_isapwm_pvs__pvs__n                                  (0x001E2566)   /* map, added to isapwm_pvs_add_low_n */

/* from vanos.c */
#define ip_td_pc__vb                                           (0x001F0814)   /* lv_ign_coil set */
#define ip_td_300__vb                                          (0x001F07E4)

/* from vanos_main.c */
#define id_sum_cam_ad__toil                                    (0x001D1DE5)
#define ldpm_n_13                                              (0x001D0C10)
#define ldpm_maf_ivvt_1                                        (0x001D0C1E)
#define ip_cam_sp_tco_2_in_is__n__maf_iv                       (0x001D232A)
#define ip_cam_sp_tco_1_in_is__n__maf_iv                       (0x001D2142)
#define ip_cam_sp_tco_2_ex_is__n__maf_iv                       (0x001D2236)
#define ip_cam_sp_tco_1_ex_is__n__maf_iv                       (0x001D204E)
#define ldpm_n_5                                               (0x001D0BEE)
#define ip_cam_sp_tco_2_in_fl__n                               (0x001D231A)
#define ip_cam_sp_tco_1_in_fl__n                               (0x001D2132)
#define ip_cam_sp_tco_2_ex_fl__n                               (0x001D2226)
#define ip_cam_sp_tco_1_ex_fl__n                               (0x001D203E)
#define ldpm_maf_ivvt_2                                        (0x001D0C2C)
#define ip_cam_sp_tco_2_in_pl__n__maf_iv                       (0x001D234E)
#define ip_cam_sp_tco_1_in_pl__n__maf_iv                       (0x001D2166)
#define ip_cam_sp_tco_2_ex_pl__n__maf_iv                       (0x001D225A)
#define ip_cam_sp_tco_1_ex_pl__n__maf_iv                       (0x001D2072)
#define ldpm_n_32_50                                           (0x001D0803)
#define ldpm_toil_4                                            (0x001D0807)
#define ip_t_sum_min_ivvt_adc_in__n__toi                       (0x001E02D9)
#define ip_t_sum_min_ivvt_rtd_in__n__toi                       (0x001E02EF)
#define ip_t_sum_min_ivvt_rtd_ex__n__toi                       (0x001E02E6)
#define ip_t_sum_min_ivvt_adc_ex__n__toi                       (0x001E02D0)

/* promoted from the C sources */
#define ldpm_n_32_17                                           (0x001D01F2)
#define ip_accin_dly_2__n                                      (0x001E14AC)
#define ldpm_cha_cdn_bat_1                                     (0x001D01F6)
#define ip_acin_n_sp_add_ccb__cha_cdn_ba                       (0x001E14B8)
#define ip_dri_acin_n_sp_add_ccb__cha_cd                       (0x001E1E22)
#define ip_dri_n_sp_add_cha_cdn_bat__cha                       (0x001E1E86)
#define ip_n_sp_add_cha_cdn_bat__cha_cdn                       (0x001E353E)
#define ldp_pq_main_col__fco_map_cor                           (0x001D045D)
#define ip_fco_map_cor__pq_main_col                            (0x001E21EE)
#define ldpm_tqi_dif_1                                         (0x001D1818)
#define ip_tqi_dif_p__tqi_dif                                  (0x001F2704)
#define ip_tqi_dif_i__tqi_dif                                  (0x001F26F4)
#define ldpm_tqi_lim_dif_1                                     (0x001D182A)
#define ip_tqi_lim_dif_p__tqi_lim_dif                          (0x001F2724)
#define ip_tqi_lim_dif_i__tqi_lim_dif                          (0x001F2714)
#define id_stop_dec_fsd__toil_max_ofs                          (0x1DDD)
#define ldp_maf_kgh__vls_cat_max_cycnr                         (0x001D1858)
#define ip_vls_cat_max_cycnr__maf_kgh                          (0x001E10DC)
#define ldpm_n_32_9                                            (0x001D08DDUL)
#define ip_ti_tco_pos_wf__n__tco                               (0x001E0DD9UL)
#define ip_ti_tco_neg_wf__n__tco                               (0x001E0D59UL)
#define ip_ti_tco_neg_fast_wf__n__tco                          (0x001E0D19UL)
#define ip_ti_tco_pos_fast_wf__n__tco                          (0x001E0D99UL)
#define ldpm_maf_7                                             (0x001D08F6UL)
#define ip_ti_fac_fast_wf__maf__n                              (0x001E0AB4UL)
#define ip_ti_fac_neg_fast_wf__maf__n                          (0x001E0B34UL)
#define ip_ti_fac_slow_wf__maf__n                              (0x001E0BB4UL)
#define ip_ti_fac_neg_slow_wf__maf__n                          (0x001E0B74UL)
#define ldpm_n_32_4                                            (0x001D0663)
#define ldp_iga_dif__maf_min_cop_ron                           (0x001D0675)
#define ip_maf_min_cop_ron__n__iga_dif                         (0x001D39C4)
#define ldp_iga_dif__maf_min_cop                               (0x001D066E)
#define ip_maf_min_cop__n__iga_dif                             (0x001D3988)
#define id_fac_ti_rpl__cycnr                                   (0x001D191AUL)
#define id_fac_ti_ris__cycnr                                   (0x001D190AUL)
#define ip_accin_dly_3__n                                      (0x001E14B2)
#define ldp_vs__isapwm_vs_at                                   (0x001D05ED)
#define ldp_n_dif__isapwm_vs_at                                (0x001D116C)
#define ip_isapwm_vs_at__vs__n_dif                             (0x001E2806)
#define ldpm_n_32_11                                           (0x001D05C5)
#define ip_isapwm_sap__n                                       (0x001E26A6)
#define ip_isapwm_sap_tra__n                                   (0x001E26AE)
#define ldp_n_32__isapwm_n_sp_min                              (0x001D05AE)
#define ldp_n_sp_dif__isapwm_n_sp_min                          (0x001D10F6)
#define ip_isapwm_n_sp_min__n__sp_dif_vb                       (0x001E2526)
#define ldpm_tco_13                                            (0x001D0581)
#define ldpm_n_dif_ch_2_1                                      (0x001D10C2)
#define ip_isapwm_ch_2_n__tco__n_dif_ch_                       (0x001E2382)
#define ip_isapwm_dri_ch_2_n__tco__n_dif                       (0x001E2482)
#define ldp_iga_dif_ch_1__isapwm_ch_iga                        (0x001D058A)
#define ip_isapwm_ch_iga__tco__igadifch                        (0x001E23F2)
#define ip_isapwm_ch_dec__tco                                  (0x001E23E2)
#define ldp_n__fac_t_accin_inc                                 (0x001D0ED0)
#define ip_fac_t_accin_inc__n                                  (0x001E21A2)
#define ldpm_pq_turb_sys_1                                     (0x001D0560)
#define ldpm_n_9                                               (0x001D108E)
#define ip_isapwm_accin_n_maf__n__pq                           (0x001E2236)
#define ldpm_tq_accin_can_1                                    (0x001D0212)
#define ip_isapwm_accin_tra__n__tq_acc                         (0x001E2266)
#define ldpm_toil_6                                            (0x001D04B4)
#define ip_iga_cs_is_amt__toil                                 (0x001D2DDD)
#define ip_n_sp_add_cs_amt__toil                               (0x001E3556)
#define ip_iga_cs_is__toil                                     (0x001D2DD7)
#define ip_n_sp_add_cs__toil                                   (0x001E354A)
#define id_dri_n_sp_min_vb__vb_mmv                             (0x001E1180)
#define id_n_sp_min_vb__vb_mmv                                 (0x001E11F0)
#define ldpm_maf_iga_3                                         (0x001D105A)
#define ip_iga_tco_1_is_ivvt__n__maf                           (0x001D342E)
#define ip_iga_tco_2_is_ivvt__n__maf                           (0x001D3592)
#define ldpm_n_14                                              (0x001D0FF8)
#define ldpm_maf_iga_2                                         (0x001D1022)
#define ip_iga_ron_98_pl_ivvt__n__maf                          (0x001D32D3)
#define ip_iga_ron_91_pl_ivvt__n__maf                          (0x001D3193)
#define ip_iga_tco_1_pl_ivvt__n__maf                           (0x001D3452)
#define ldpm_tco_24                                            (0x001D0683)
#define ip_maf_min_knk_ron__n__tco                             (0x001D3A38)
#define ip_maf_min_knk__n__tco                                 (0x001D3A18)
#define id_iga_dec_knk_1__n                                    (0x001E1174)
#define id_iga_dec_knk_2__n                                    (0x001E117A)
#define ip_iga_knk_diag_ron__n__maf                            (0x001D2E3F)
#define ip_iga_knk_diag__n__maf                                (0x001D2DFF)
#define id_fac_tra_n_cycnr_knk                                 (0x001D192A)
#define id_n_grd_max_knk__n                                    (0x001D1CAA)
#define id_cycnr_n_grd_tra_knk__n                              (0x001D1898)
#define id_add_knk__n                                          (0x001E1164)
#define id_iga_inc_knk__n                                      (0x001E1184)
#define id_maf_min_knk_ad__n                                   (0x001D1C60)
#define id_maf_min_knk_ad_2__n                                 (0x001D1C70)
#define ldpm_n_32_52                                           (0x001D03DB)
#define ip_fac_ron_inc__n                                      (0x001E219A)
#define ip_fac_ron_dec__n                                      (0x001E2192)
#define ldp_n_32__maf_min_er                                   (0x001D067C)
#define ip_maf_min_er__n_32                                    (0x001D3A12)
#define ldp_n__thd_er_is                                       (0x001D16C0)
#define ldp_maf__thd_er_is                                     (0x001D16CA)
#define ip_thd_er_is__n__maf                                   (0x001F1104)
#define ldp_n_32__thd_at_er                                    (0x001D0885)
#define ldpm_maf_2                                             (0x001D16B2)
#define ip_thd_at_er__n_32__maf                                (0x001F1074)
#define ldp_n_32__thd_mt_er                                    (0x001D0897)
#define ip_thd_mt_er__n_32__maf                                (0x001F1154)
#define ldp_iga_mv_12__fac_thd_er_is                           (0x001D0405)
#define ip_fac_thd_er_is__iga_mv_12                            (0x001D2BD1)
#define ldp_iga_ch_2__fac_thd_er_ch_2                          (0x001D03FB)
#define ip_fac_thd_er_ch_2__iga_ch_2                           (0x001D2BC9)
#define ldp_iga_ch_3__fac_thd_er_ch_3                          (0x001D0400)
#define ip_fac_thd_er_ch_3__iga_ch_3                           (0x001D2BCD)
#define ldp_n_32__mis_fac_thd_iv_er                            (0x001D06BF)
#define ip_mis_fac_thd_iv_er__n_32                             (0x001E32C0)
#define ldpm_n_32_32                                           (0x001D09C8)
#define ldp_maf__tors_0_mt_er                                  (0x001D09CF)
#define ip_tors_0_mt_er__n_32__maf                             (0x001F1DC4)
#define ip_tors_0_mt__n_32                                     (0x001F1DB8)
#define ldpm_n_32_33                                           (0x001D09D6)
#define ldp_maf__tors_1_at_er                                  (0x001D09DD)
#define ip_tors_1_at_er__n_32__maf                             (0x001F1E18)
#define ip_tors_1_at__n_32                                     (0x001F1E0C)
#define ldpm_n_32_34                                           (0x001D09E4)
#define ldp_maf__tors_1_mt_er                                  (0x001D09EB)
#define ip_tors_1_mt_er__n_32__maf                             (0x001F1E6C)
#define ip_tors_1_mt__n_32                                     (0x001F1E60)
#define ldpm_n_32_35                                           (0x001D09F2)
#define ldp_maf__tors_2_at_er                                  (0x001D09F9)
#define ip_tors_2_at_er__n_32__maf                             (0x001F1EC0)
#define ip_tors_2_at__n_32                                     (0x001F1EB4)
#define ldpm_n_32_36                                           (0x001D0A00)
#define ldp_maf__tors_2_mt_er                                  (0x001D0A07)
#define ip_tors_2_mt_er__n_32__maf                             (0x001F1F14)
#define ip_tors_2_mt__n_32                                     (0x001F1F08)
#define ldpm_n_32_37                                           (0x001D0A0E)
#define ldp_maf__tors_3_at_er                                  (0x001D0A15)
#define ip_tors_3_at_er__n_32__maf                             (0x001F1F68)
#define ip_tors_3_at__n_32                                     (0x001F1F5C)
#define ldpm_n_32_38                                           (0x001D0A1C)
#define ldp_maf__tors_3_mt_er                                  (0x001D0A23)
#define ip_tors_3_mt_er__n_32__maf                             (0x001F1FBC)
#define ip_tors_3_mt__n_32                                     (0x001F1FB0)
#define ldpm_n_32_39                                           (0x001D0A2A)
#define ldp_maf__tors_4_at_er                                  (0x001D0A31)
#define ip_tors_4_at_er__n_32__maf                             (0x001F2010)
#define ip_tors_4_at__n_32                                     (0x001F2004)
#define ldpm_n_32_40                                           (0x001D0A38)
#define ldp_maf__tors_4_mt_er                                  (0x001D0A3F)
#define ip_tors_4_mt_er__n_32__maf                             (0x001F2064)
#define ip_tors_4_mt__n_32                                     (0x001F2058)
#define ldpm_n_32_41                                           (0x001D0A46)
#define ldp_maf__tors_5_at_er                                  (0x001D0A4D)
#define ip_tors_5_at_er__n_32__maf                             (0x001F20B8)
#define ip_tors_5_at__n_32                                     (0x001F20AC)
#define ldpm_n_32_42                                           (0x001D0A54)
#define ldp_maf__tors_5_mt_er                                  (0x001D0A5B)
#define ip_tors_5_mt_er__n_32__maf                             (0x001F210C)
#define ip_tors_5_mt__n_32                                     (0x001F2100)
#define ldpm_n_32_31                                           (0x001D09BA)
#define ldp_maf__tors_0_at_er                                  (0x001D09C1)
#define ip_tors_0_at_er__n_32__maf                             (0x001F1D70)
#define ip_tors_0_at__n_32                                     (0x001F1D64)
#define ldpm_n_32_43                                           (0x001D0291)
#define ip_crlc_drv2_at_er__n_32                               (0x001E1A3A)
#define ip_fac_drv2_at_er__n_32                                (0x001E1FFA)
#define ldpm_n_32_44                                           (0x001D0296)
#define ip_crlc_drv2_mt_er__n_32                               (0x001E1A42)
#define ip_fac_drv2_mt_er__n_32                                (0x001E2002)
#define ldp_n_32__fac_er                                       (0x001D0349)
#define ldp_maf__fac_er                                        (0x001D0350)
#define ip_fac_er__n__maf                                      (0x001D2768)
#define ldp_n_32__fac_igcfb                                    (0x001D0379)
#define ldp_maf__fac_igcfb                                     (0x001D0380)
#define ip_fac_igcfb__n__maf                                   (0x001D2800)
#define ldp_n_32__mis_a_fac                                    (0x001D06B1)
#define ldp_maf__mis_a_fac                                     (0x001D06B8)
#define ip_mis_a_fac__n__maf                                   (0x001D3A72)
#define ldp_temp_sub_cat__mis_a_obd                            (0x001D0B1E)
#define id_mis_a_obd_cat__temp_sub_cat                         (0x001D1C8A)
#define cal_ldpm_n_7                                           (0x001D0DFEUL)
#define cal_ldpm_maf_4                                         (0x001D03A3UL)
#define ip_vls_sp_dly__n__maf                                  (0x001E1124UL)
#define ldpm_vls_dif_dly_i_1                                   (0x001D07CFUL)
#define ip_t_dly_p__vls_dif_dly_i                              (0x001E3CC6UL)
#define ip_t_dly_i__vls_dif_dly_i                              (0x001E3CAEUL)
#define ldpm_maf_kgh_3                                         (0x001D0CA8UL)
#define ip_fac_dly_p__maf_kgh                                  (0x001E1FEEUL)
#define ip_crlc_dly_i__maf_kgh                                 (0x001E1A2EUL)
#define ldp_maf_kgh__vls_down_crlc                             (0x001D0B9EUL)
#define id_vls_down_crlc__maf_kgh                              (0x001D1F4FUL)
#define ip_maf_lam_dly_i_max__n                                (0x001E2C7CUL)
#define ip_maf_lam_dly_i_min__n                                (0x001E2C88UL)
#define ldpm_vls_down_1                                        (0x001D0740)
#define ip_o2_cat_1__vls_down_1                                (0x001D3C3B)
#define ip_o2_cat_2__vls_down_2                                (0x001D3C41)
#define ldp_cat_diag__fac_cat_diag                             (0x001D0D42)
#define ip_fac_cat_dly__cat_diag                               (0x001E1FAA)
#define ldpm_n_32_29                                           (0x001D0653)
#define ip_maf_lam_cat_min__n                                  (0x001E2C70)
#define ip_maf_lam_cat_max__n                                  (0x001E2C64)
#define ldp_tam_dew_up__t_on_dew_up                            (0x001D07ECUL)
#define ip_t_on_dew_up__tam_dew                                (0x001E022AUL)
#define ldp_tam_dew_down__t_on_dew_down                        (0x001D07E5UL)
#define ip_t_on_dew_down__tam_dew                              (0x001E0224UL)
#define cal_ldpm_maf_11                                        (0x001D08AA)
#define ip_ti_cop_nr_1_1__n__maf                               (0x001E072E)
#define ip_ti_cop_nr_2_1__n__maf                               (0x001E07CE)
#define ip_ti_cop_nr_3_1__n__maf                               (0x001E086E)
#define ip_ti_cop_nr_4_1__n__maf                               (0x001E090E)
#define ip_ti_cop_nr_5_1__n__maf                               (0x001E09AE)
#define ip_ti_cop_nr_1_2__n__maf                               (0x001E077E)
#define ip_ti_cop_nr_2_2__n__maf                               (0x001E081E)
#define ip_ti_cop_nr_3_2__n__maf                               (0x001E08BE)
#define ip_ti_cop_nr_4_2__n__maf                               (0x001E095E)
#define ip_ti_cop_nr_5_2__n__maf                               (0x001E09FE)
#define ip_ti_add_cop_step_2__n__maf                           (0x001E067E)
#define ldpm_n_3                                               (0x001D15CEUL)
#define ldpm_maf_12                                            (0x001D07F9UL)
#define ip_t_seg_grd_st_2_aj__n__maf                           (0x001F067EUL)
#define ip_t_seg_grd_end_aj__n                                 (0x001F062EUL)
#define ip_t_seg_grd_st_1_aj__n__maf                           (0x001F0642UL)
#define cal_ldpm_gear_1                                        (0x001D00F1UL)
#define id_t_dly_iga_aj_at__gear                               (0x001D1DEBUL)
#define id_t_max_aj_at__gear                                   (0x001D1E03UL)
#define id_t_iga_inc_aj_at__gear                               (0x001D1DF7UL)
#define id_t_dly_iga_aj_mt__gear                               (0x001D1DF1UL)
#define id_t_max_aj_mt__gear                                   (0x001D1E09UL)
#define id_t_iga_inc_aj_mt__gear                               (0x001D1DFDUL)
#define ldpm_n_32_2                                            (0x001D007DUL)
#define id_iga_lgrd_st_aj__n                                   (0x001D194CUL)
#define ldpm_n_32_53                                           (0x001D0477UL)
#define ldpm_maf_19                                            (0x001D0F30UL)
#define ip_iga_aj_ron_98__n__maf                               (0x001D2CCBUL)
#define ip_iga_aj_ron_91__n__maf                               (0x001D2C9BUL)
#define ldp_n_32__pvs_av_lih_max                               (0x001D0765UL)
#define ip_pvs_av_lih_max__n                                   (0x001E35E4UL)
#define ip_cppwm_min__n__maf                                   (0x001E160EUL)
#define ip_cppwm_min_cat_var__n__maf                           (0x001E16FEUL)
#define id_pvs_av_mon2__idx                                    (0x001D1D19UL)
#define id_pvs_cru_mon2__idx                                   (0x001D1D23UL)
#define id_n_32_mon2__idx                                      (0x001D1C90UL)
#define id_tqi_msr_mon2__idx                                   (0x001D1F03UL)
#define id_tqi_amt_mon2__idx                                   (0x001D1EF9UL)
#define id_tqi_sp_mon2__idx                                    (0x001D1F0DUL)
#define id_t_tqi_mon2__idx                                     (0x001D1E33UL)
#define id_tco_mon2__idx                                       (0x001D1E43UL)
#define id_maf_mon2__idx                                       (0x001D1C80UL)
#define id_iga_igc_mon2__idx                                   (0x001D1942UL)
#define id_iga_egr_mon2__idx                                   (0x001D1938UL)
#define id_t_iga_ch_mon2__idx                                  (0x001E130CUL)
#define id_abc_tqi_av_mon2__idx                                (0x001D187CUL)
#define id_abc_tqi_n_max_mon2__idx                             (0x001D1886UL)
#define id_state_iv_mon2__idx                                  (0x001E12C8UL)
#define id_sf_1_mon2__idx                                      (0x001E12A0UL)
#define id_sf_2_mon2__idx                                      (0x001E12B4UL)
#define ldp_n_32_mon__tqi_max_mon2                             (0x001F2B13UL)
#define ldp_pvs_max_mon__tqi_max_mon2                          (0x001F2B1CUL)
#define ip_tq_max_mon2                                         (0x001E101CUL)
#define ldp_n_32_mon__tq_loss_mon2                             (0x001F2AEFUL)
#define ldp_tco_mon__tq_loss_mon2                              (0x001F2AF8UL)
#define ip_tq_loss_mon2                                        (0x001E0FDCUL)
#define ldp_n_32__iga_ref_mon2                                 (0x001D050EUL)
#define ldp_maf__iga_ref_mon2                                  (0x001D0517UL)
#define ip_iga_ref_mon2                                        (0x001D3153UL)
#define ldp_iga_dif_av__eff_iga_mon2                           (0x001D0301UL)
#define ip_eff_iga_mon2                                        (0x001D25FDUL)
#define ldp_n_32__tqi_ref_mon2                                 (0x001D0AC6UL)
#define ldp_maf__tqi_ref_mon2                                  (0x001D0AD7UL)
#define ip_tqi_ref_mon2                                        (0x001E109CUL)
#define ldp_n_32__tqi_dif_max_mon2                             (0x001D0AAAUL)
#define ldp_tqi_sp__tqi_dif_max_mon2                           (0x001D0AAFUL)
#define ip_tqi_dif_max_mon2                                    (0x001E105CUL)
#define ldp_tco__map_ini_ast_ofs                               (0x06AC)
#define ip_map_ini_ast__tco_ofs                                (0x32B8)
#define ldpm_n_21                                              (0x001D01EA)
#define ldpm_pvs_cru_1                                         (0x001D01EE)
#define ip_ac_neg_cru_ac__n__pvs_cru                           (0x001E1488)
#define ip_ac_neg_cru_resu__n__pvs_cru                         (0x001E149A)
#define ldpm_t_ctl_cru_1                                       (0x001D033C)
#define ip_fac_ctl_cru_deacc__t_ctl_cru                        (0x001D2740)
#define ip_fac_ctl_cru_rest__t_ctl_cru                         (0x001D2745)
#define ip_fac_ctl_cc_cru_ac__t_ctl_cru                        (0x001D2731)
#define ip_fac_ctl_cru_ac__t_ctl_cru                           (0x001D273B)
#define ip_fac_ctl_cc_cru_deacc__tctlcru                       (0x001D2736)
#define ldpm_vs_sp_dif_cru_1                                   (0x001D0E10)
#define ip_fac_lgrd_cru_tip__vs_sp_dif                         (0x001D2A31)
#define ip_fac_lgrd_cru_rest__vs_sp_dif                        (0x001D2A2C)
#define ldp_vs_fil__pvs_max_cru                                (0x001D1482)
#define ip_pvs_max_cru__vs_fil                                 (0x001E397A)
#define ldpm_vs_sp_cru_1                                       (0x001D0E86)
#define ldp_vs_dif_cru                                         (0x001D0E92)
#define ip_t_rst_cru__vs_sp_cru                                (0x001F05A4)
#define ip_fac_prop_cru__vs_sp_cru__vs_d                       (0x001E216A)
#define ip_pvs_min_set_cru__vs_sp_cru                          (0x001E3982)
#define ldp_n_32                                               (0x001D076C)
#define ip_pvs_dec_cru__n_32                                   (0x001E3950)
#define id_n_max_cycnr__vs                                     (0x001D1CF0UL)
#define ldpm_pvs_max_1                                         (0x001D13B8)
#define ldpm_n_32_25                                           (0x001D0772)
#define ip_pvs_dif_cr_neg__pvs_max__n                          (0x001D3C9F)
#define ip_pvs_dif_neg_fac__pvs_max__n                         (0x001D3CFF)
#define ldp_tps_dif_mtcpwm_p                                   (0x001D1316UL)
#define ip_mtcpwm_p__tps_dif                                   (0x001E346EUL)
#define ldp_tps_dif_mtcpwm_i                                   (0x001D12F2UL)
#define ip_mtcpwm_i__tps_dif                                   (0x001E345EUL)
#define ldp_tps_av_lih_dif__mtcpwm_i_fac                       (0x001D1304UL)
#define ip_mtcpwm_i_fac__tps_av_lih_dif                        (0x001D3BE6UL)
#define ldp_tps_dif_grd_mtcpwm_d                               (0x001D12E0UL)
#define ip_mtcpwm_d__tps_dif_grd                               (0x001E344EUL)
#define ldp_tps_sp_lih_dif__mtcpwm_add                         (0x001D12ACUL)
#define ip_mtcpwm_add__tps_sp_lih_dif                          (0x001E341EUL)
#define ldp_vb_mtcpwm_vb_fac                                   (0x001D06ECUL)
#define ip_mtcpwm_vb_fac__vb                                   (0x001D3BEEUL)
#define ldpm_n_4                                               (0x001D0FBC)
#define ldpm_maf_iga_1                                         (0x001D0FDE)
#define ip_iga_optm_tco_2__n__maf                              (0x001D3063)
#define ip_iga_optm_tco_1__n__maf                              (0x001D2FA3)
#define ldp_maf__tqi_maf                                       (0x001D0AB4)
#define ip_tqi_maf__n__maf                                     (0x001F2734)
#define ldpm_n_32_7_ofs                                        (0x0263)
#define ldpm_maf_1_ofs                                         (0x026E)
#define ip_cppwm_max__n__maf_ofs                               (0x151E)

#endif
