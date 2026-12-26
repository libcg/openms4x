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
#define AX_v_408A6                                             (0x001D145E)   /* idle_torque_reserve_calc */
#define TB_v_408C6                                             (0x001E395A)   /* idle_torque_reserve_calc */
#define AX_v_41008                                             (0x001D0E9C)   /* idle_torque_reserve_calc */
#define AX_v_40080                                             (0x001D03B7)   /* idle_torque_reserve_calc */
#define TB_v_401EC                                             (0x001D2A9A)   /* idle_torque_reserve_calc: map over pvs_cor_rpl x v_40080 */
#define AX_v_4086E                                             (0x001D0E7C)   /* idle_torque_reserve_calc */
#define TB_x_E2F6                                              (0x001D2A96)   /* idle_torque_reserve_calc */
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
#define TB_f3BD0C                                              (0x001F1294)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define TB_f317D8_1                                            (0x001D0204)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2                                            (0x001F27BC)   /* isa_adapt_limit_diag curve, the tqi_min_isa_diag limit */
#define TB_f317D8_3                                            (0x001F27B4)   /* isa_adapt_limit_diag curve, the tqi_max_isa_diag limit */
#define TB_f31C86_1                                            (0x001D0596)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2                                            (0x001D37FC)   /* isa_pwm_ctrl_update curve read into isapwm_d_is */
#define TB_f31C86_3                                            (0x001D1100)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4                                            (0x001E2546)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5                                            (0x001E2556)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6                                            (0x001D1112)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7                                            (0x001D3806)   /* isa_pwm_ctrl_update curve read into isapwm_p_is */
#define TB_f16C0A_1                                            (0x001D060D)   /* teg_model_update axis over tco */
#define TB_f16C0A_2                                            (0x001E2978)   /* teg_model_update curve, the lamb_ch upper limit */
#define TB_f16C0A_3                                            (0x001E2988)   /* teg_model_update curve, the lamb_ch lower limit */
#define TB_f1201A_1                                            (0x001D0A62)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2                                            (0x001F2154)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1                                            (0x001D01B8)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2                                            (0x001D01C5)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define TB_f293DC_3                                            (0x001D1E95)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define TB_f293DC_4                                            (0x001D1E4D)   /* eng_thermal_rpm_limit map read into tco_sp */
#define TB_f293DC_5                                            (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1                                            (0x001D16D8)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2                                            (0x001D0892)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3                                            (0x001F1134)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6                                            (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define TB_f293DC_7                                            (0x001D18B8)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8                                            (0x001D02F8)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9                                            (0x001D25F5)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define TB_f293DC_10                                           (0x001D25ED)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define TB_f52E70_1                                            (0x001F2AB2)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_2                                            (0x001F2ABB)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_3                                            (0x001F2BA4)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_4                                            (0x001F2A8F)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_5                                            (0x001F2B5C)   /* mon_l2_fd0a_10_check curve (divisor scale) */
#define TB_f52E70_6                                            (0x001F2AC4)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_7                                            (0x001F2ACD)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_8                                            (0x001F2BE4)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_9                                            (0x001F2B46)   /* mon_l2_fd0a_10_check axis over idle_tq_reserve */
#define TB_f52E70_10                                           (0x001F2B58)   /* mon_l2_fd0a_10_check curve (read twice) */
#define TB_f52E70_11                                           (0x001F2AA8)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_12                                           (0x001F2CFA)   /* mon_l2_fd0a_10_check curve (muldiv factor) */
#define TB_f52E70_13                                           (0x001F2AAF)   /* mon_l2_fd0a_10_check axis over the high byte */
#define TB_f52E70_14                                           (0x001F2BA2)   /* mon_l2_fd0a_10_check curve (subtracted from the high byte) */
#define TB_f523AE_1                                            (0x001F2A96)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_2                                            (0x001F2A9F)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_3                                            (0x001F2B62)   /* mon_l2_ign_tq_limit map */
#define TB_f523AE_4                                            (0x001F2A86)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define TB_f523AE_5                                            (0x001F2B50)   /* mon_l2_ign_tq_limit curve */
#define TB_f523AE_6                                            (0x001F2B2F)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_7                                            (0x001F2B40)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_8                                            (0x001F2CBA)   /* mon_l2_ign_tq_limit map, the factor */
#define TB_f52518_1                                            (0x001F2B25)   /* mon_l2_fd08_9_check axis over mon_l2_rpm_cmp */
#define TB_f52518_2                                            (0x001F2B2A)   /* mon_l2_fd08_9_check axis over v_406AD */
#define TB_f52518_3                                            (0x001F2CAA)   /* mon_l2_fd08_9_check map, the threshold tqi_dif_max_mon */
#define TB_f53A3A_1                                            (0x001F2B01)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_2                                            (0x001F2B0A)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define TB_f53A3A_3                                            (0x001F2C6A)   /* mon_l2_load_limit_step first map */
#define TB_f53A3A_4                                            (0x001F2ADD)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_5                                            (0x001F2AE6)   /* mon_l2_load_limit_step axis over tco_mon */
#define TB_f53A3A_6                                            (0x001F2C2A)   /* mon_l2_load_limit_step second map */
#define TB_f5BE52_1                                            (0x001D38B2)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2                                            (0x001D38AE)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3                                            (0x001D38F6)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1                                            (0x001D0698)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2                                            (0x001D3A66)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3                                            (0x001D3A6C)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4                                            (0x001D393A)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1                                            (0x001D386E)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1                                            (0x001D0635)   /* lam_bank_trim_clamp_step axis over n_32 */
#define TB_f5A376_2                                            (0x001E2C30)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define TB_f5A376_3                                            (0x001E2C24)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define TB_f5BFEA_2                                            (0x001D382E)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3                                            (0x001D38B6)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4                                            (0x001D38FA)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1                                            (0x001D04A4)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2                                            (0x001D2DBF)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3                                            (0x001D0480)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4                                            (0x001D0489)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5                                            (0x001D2CFF)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6                                            (0x001D2D7F)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1                                            (0x001D07AB)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define TB_f5DD0E_2                                            (0x001E3BCC)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define TB_f297F6_1                                            (0x001D0782)   /* opstate_fan_or_aux_req axis over n_32 */
#define TB_f297F6_2                                            (0x001D3DD8)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define TB_f297F6_3                                            (0x001D3DDD)   /* ... gear_ef 3 */
#define TB_f297F6_4                                            (0x001D3DE2)   /* ... gear_ef 4 */
#define TB_f297F6_5                                            (0x001D3DE7)   /* ... gear_ef 5 and 6 */
#define TB_f297F6_6                                            (0x001D3DD3)   /* ... other gear_ef */
#define TB_f297F6_7                                            (0x001D3DF1)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define TB_f297F6_8                                            (0x001D3DF6)   /* ... gear 3 */
#define TB_f297F6_9                                            (0x001D3DFB)   /* ... gear 4 */
#define TB_f297F6_10                                           (0x001D3E00)   /* ... gear 5 */
#define TB_f297F6_11                                           (0x001D3DEC)   /* ... other gear */
#define TB_f3A296_1                                            (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define TB_f3A296_2                                            (0x001D1CF5)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1                                            (0x001D0731)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2                                            (0x001E35AA)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3                                            (0x001D0B6C)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4                                            (0x001D1D4D)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5                                            (0x001D0B7E)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6                                            (0x001D0B90)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7                                            (0x001D1F1F)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define TB_f2FED6_8                                            (0x001D1F17)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define TB_f1A8BA_1                                            (0x001D0616)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define TB_f1A8BA_2                                            (0x001D11C2)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define TB_f1A8BA_3                                            (0x001E2A18)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_3                                            (0x001D1D9D)   /* sa_diag_flow_fsm */
#define TB_f13876_4                                            (0x001D1D5D)   /* sa_diag_flow_fsm */
#define TB_f5CD9E_1                                            (0x001D1564)   /* f_5CD9E axis over maf_kgh */
#define TB_f5CD9E_2                                            (0x001E3CDE)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define TB_f5CD9E_3                                            (0x001E3CEE)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define TB_f5CD9E_4                                            (0x001E3C9E)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define TB_f5CD9E_5                                            (0x001D0DFE)   /* f_5CD9E map axis over n_engine */
#define TB_f5CD9E_6                                            (0x001D03A3)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7                                            (0x001E20AA)   /* f_5CD9E map read */
#define TB_f1EC24_1                                            (0x001D080E)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2                                            (0x001D15FC)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3                                            (0x001E02F8)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4                                            (0x001E0338)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1                                            (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define TB_f1EEBE_2                                            (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3                                            (0x001E11F4)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4                                            (0x001E123C)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5                                            (0x001D134E)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define TB_f1EEBE_6                                            (0x001D3C47)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define TB_f34C8C_1                                            (0x001D02D4)
#define TB_f34C8C_2                                            (0x001D02DD)
#define TB_f34C8C_3                                            (0x001D0342)
#define TB_f34C8C_4                                            (0x001D07B6)
#define TB_f34C8C_5                                            (0x001D07BF)
#define TB_f34C8C_6                                            (0x001D09A9)
#define TB_f34C8C_7                                            (0x001E0FBB)
#define TB_f34C8C_8                                            (0x001E0FBF)
#define TB_f34C8C_9                                            (0x001D008D)
#define TB_f34C8C_10                                           (0x001D1954)
#define TB_f34C8C_11                                           (0x001D05F2)

/* from ee_records.c */
#define TB_215D2_AX                                            (0x001D1200)
#define TB_215D2_C1                                            (0x001D3974)
#define TB_215D2_C2                                            (0x001D397A)
#define TB_215D2_C3                                            (0x001D3A00)
#define TB_215D2_C4                                            (0x001D3A06)

/* from fault_monitor.c */
#define TB_f369DA_0                                            (0x001D0464)   /* n_32 axis */
#define TB_f369DA_1                                            (0x001D3C33)
#define TB_f369DA_2                                            (0x001D2C63)

/* from fuel.c */
#define TB_f441EC_0                                            (0x001D104C)
#define TB_f441EC_1                                            (0x001D1776)
#define TB_f441EC_2                                            (0x001F188C)
#define TB_f441EC_3                                            (0x001F1544)
#define TB_f441EC_4                                            (0x001D0B4A)
#define TB_f441EC_5                                            (0x001D1784)
#define TB_f441EC_6                                            (0x001F18D4)
#define TB_f441EC_7                                            (0x001F158C)
#define TB_f441EC_8                                            (0x001F1A54)
#define TB_f441EC_9                                            (0x001F170C)
#define TB_f441EC_10                                           (0x001D152E)
#define TB_f441EC_11                                           (0x001E0050)
#define TB_f441EC_12                                           (0x001D3E2D)
#define TB_f441EC_13                                           (0x001D153C)
#define TB_f441EC_14                                           (0x001D154E)
#define TB_f441EC_15                                           (0x001E0074)
#define TB_f441EC_16                                           (0x001E0000)
#define TB_f441EC_17                                           (0x001D01DA)
#define TB_f441EC_18                                           (0x001D1EDD)
#define TB_f441EC_19                                           (0x001D1EE5)
#define TB_f441EC_20                                           (0x001D01D1)
#define TB_f441EC_21                                           (0x001E1478)
#define TB_f441EC_22                                           (0x001E1468)
#define TB_f1F0AE_1                                            (0x001D06F5)
#define TB_f1F0AE_2                                            (0x001D3BF6)
#define TB_f1F0AE_3                                            (0x001D00C2)
#define TB_f1F0AE_4                                            (0x001D1C9A)
#define TB_f1F0AE_5                                            (0x001D0040)
#define TB_f1F0AE_6                                            (0x001D3BFC)
#define TB_f1F0AE_7                                            (0x001D06FC)
#define TB_f1F0AE_8                                            (0x001D3C02)
#define TB_f1F0AE_9                                            (0x001D071C)
#define TB_f1F0AE_10                                           (0x001D3C25)
#define TB_f1F0AE_11                                           (0x001D059B)
#define TB_f1F0AE_12                                           (0x001E2502)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11B4)
#define ip_759C6                                               (0x001D393E)

/* from load_model.c */
#define F_1D_002C                                              (0x001D002CUL)
#define F_1D_06BB                                              (0x001D069FUL)
#define F_1D_1250                                              (0x001D120EUL)
#define F_1F_2B84                                              (0x001F2A74UL)
#define F_1F_2B8C                                              (0x001F2A7CUL)
#define F_MAP1                                                 (0x001E2CA0UL)
#define F_MAP2                                                 (0x001E2D60UL)
#define F_MAP3                                                 (0x001E2E20UL)
#define F_MAP4                                                 (0x001E2EE0UL)
#define F_MAP5                                                 (0x001E2FA0UL)
#define F_MAP6                                                 (0x001E3060UL)
#define F_MAP7                                                 (0x001E3120UL)
#define F_MAP8                                                 (0x001E31E0UL)

/* from opstate.c */
#define TB_f2A3EC_1                                            (0x001D0688)
#define TB_f2A3EC_2                                            (0x001D3A58)
#define TB_f2A3EC_3                                            (0x001D0031)
#define TB_f2A3EC_4                                            (0x001D18A8)
#define TB_f2A3EC_5                                            (0x001D0F5A)
#define TB_f2A3EC_6                                            (0x001D2F43)
#define TB_f2A3EC_7                                            (0x001D2E9B)
#define TB_f2A3EC_8                                            (0x001D2E97)
#define TB_f2A3EC_9                                            (0x001D0086)
#define TB_f2A3EC_10                                           (0x001D1E21)
#define TB_f2A3EC_11                                           (0x001D1E27)
#define TB_f2A3EC_12                                           (0x001E11B4)
#define TB_f2A3EC_13                                           (0x001D0036)
#define TB_f2A3EC_14                                           (0x001D18AC)
#define TB_f2A3EC_15                                           (0x001D0235)
#define TB_f2A3EC_16                                           (0x001D0BE4)
#define TB_f2A3EC_17                                           (0x001D1FF4)
#define TB_f2A3EC_18                                           (0x001D1FB4)
#define TB_f2A3EC_19                                           (0x001D2014)
#define TB_f2A3EC_20                                           (0x001D1FD4)
#define TB_f2A3EC_21                                           (0x001D1F94)
#define TB_f2A3EC_22                                           (0x001D0161)
#define TB_f2A3EC_23                                           (0x001E3B8C)
#define TB_f2A3EC_24                                           (0x001D02E6)
#define TB_f2A3EC_25                                           (0x001E1E46)
#define TB_f2A3EC_26                                           (0x001E34FE)
#define TB_f3D3AA_0                                            (0x001D0B4A)
#define TB_f3D3AA_1                                            (0x001D1D3D)
#define TB_f3D3AA_2                                            (0x001D1D2D)
#define TB_f3D3AA_5                                            (0x001D077B)
#define TB_f3D3AA_6                                            (0x001D3DC7)
#define TB_f3D3AA_7                                            (0x001D002C)
#define TB_f3D3AA_8                                            (0x001D1D55)
#define TB_f3D3AA_9                                            (0x001D0071)
#define TB_f3D3AA_10                                           (0x001D1D59)
#define TB_f3D3AA_11                                           (0x001D3DCD)

/* from scheduler.c */
#define TB_f58740_1                                            (0x001D0372)   /* vs axis (y) of TB_f58740_2 */
#define TB_f58740_2                                            (0x001D27DC)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define TB_f3E464_1                                            (0x001D11F2UL)
#define TB_f3E464_2                                            (0x001D3C19UL)
#define TB_f3E464_3                                            (0x001E2C58UL)
#define TB_f3E464_4                                            (0x001D3A0CUL)

/* from speed_limits.c */
#define TB_f58BE2_1                                            (0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2                                            (0x001D1CEA)   /* automatic: curve into n_max */
#define TB_f58BE2_3                                            (0x001D1CF9)   /* automatic: curve into n_max_max */
#define TB_f58BE2_4                                            (0x001D1D05)   /* manual: curve into n_max */
#define TB_f58BE2_5                                            (0x001D1CFF)   /* manual: curve into n_max_max */
#define TB_f58BE2_6                                            (0x001D0B10)   /* axis over v_4082A */
#define TB_f58BE2_7                                            (0x001D192E)   /* curve: detected gear */
#define TB_f58BE2_8                                            (0x001E11D8)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9                                            (0x001E11E4)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define CAL_1D083A                                             (0x001D0817)
#define CAL_1D0841                                             (0x001D081E)
#define CAL_1D16D4                                             (0x001D1692)
#define CAL_1D0C98                                             (0x001D0C76)
#define CAL_1D0CAA                                             (0x001D0C88)
#define CAL_1E05B1                                             (0x001E052C)
#define CAL_1E05F1                                             (0x001E056C)
#define CAL_1D0CD8                                             (0x001D0CB6)
#define CAL_1E0549                                             (0x001E04C4)
#define CAL_1E06B5                                             (0x001E0630)
#define CAL_1D24A4                                             (0x001D2462)
#define CAL_1D24D8                                             (0x001D2496)
#define CAL_1D0C86                                             (0x001D0C64)
#define CAL_1F0B8C                                             (0x001F0A7C)
#define CAL_1F0B9C                                             (0x001F0A8C)
#define CAL_1F0DAC                                             (0x001F0C9C)
#define CAL_1F0DBC                                             (0x001F0CAC)
#define CAL_1D085F                                             (0x001D083C)
#define CAL_1D086C                                             (0x001D0849)
#define CAL_1D088B                                             (0x001D0868)
#define CAL_1D0B6C                                             (0x001D0B4A)
#define CAL_1D0C74                                             (0x001D0C52)
#define CAL_1D0CBC                                             (0x001D0C9A)
#define CAL_1D2498                                             (0x001D2456)
#define CAL_1D249E                                             (0x001D245C)
#define CAL_1E04F9                                             (0x001E0474)
#define CAL_1E0501                                             (0x001E047C)
#define CAL_1E0509                                             (0x001E0484)
#define CAL_1E0665                                             (0x001E05E0)
#define CAL_1E066D                                             (0x001E05E8)
#define CAL_1E0675                                             (0x001E05F0)
#define CAL_1E197C                                             (0x001E18EE)
#define CAL_1E199C                                             (0x001E190E)
#define CAL_1E19BC                                             (0x001E192E)
#define CAL_1E1A3C                                             (0x001E19AE)
#define CAL_1E1AD8                                             (0x001E1A4A)
#define CAL_1E1B58                                             (0x001E1ACA)
#define CAL_1E1BD8                                             (0x001E1B4A)
#define CAL_1E1BF8                                             (0x001E1B6A)
#define CAL_1E1C18                                             (0x001E1B8A)
#define CAL_1E1C98                                             (0x001E1C0A)
#define CAL_1E1D18                                             (0x001E1C8A)
#define CAL_1E1D98                                             (0x001E1D0A)
#define CAL_1F0954                                             (0x001F0844)
#define CAL_1F099C                                             (0x001F088C)
#define CAL_1F09E4                                             (0x001F08D4)
#define CAL_1F0AA4                                             (0x001F0994)
#define CAL_1F0B04                                             (0x001F09F4)
#define CAL_1F0B4C                                             (0x001F0A3C)
#define CAL_1F0B6C                                             (0x001F0A5C)
#define CAL_1F0BAC                                             (0x001F0A9C)
#define CAL_1F0C2C                                             (0x001F0B1C)
#define CAL_1F0CAC                                             (0x001F0B9C)
#define CAL_1F0D0C                                             (0x001F0BFC)
#define CAL_1F0D6C                                             (0x001F0C5C)
#define CAL_1F0D8C                                             (0x001F0C7C)
#define CAL_1F0DCC                                             (0x001F0CBC)
#define CAL_1F0E4C                                             (0x001F0D3C)
#define CAL_1F0ECC                                             (0x001F0DBC)
#define CAL_1F0F2C                                             (0x001F0E1C)
#define CAL_1F0F8C                                             (0x001F0E7C)
#define CAL_1F0FD4                                             (0x001F0EC4)
#define CAL_1F101C                                             (0x001F0F0C)
#define CAL_1F10DC                                             (0x001F0FCC)
#define CAL_1F113C                                             (0x001F102C)

/* from throttle_adapt.c */
#define TB_f1AF9A_1                                            (0x001D05B3)   /* axis over n_32 */
#define TB_f1AF9A_2                                            (0x001D17CE)   /* axis over pvs */
#define TB_f1AF9A_3                                            (0x001F23CC)   /* map, added to tps_sp_pvs_add_low_n */
#define TB_f1AF9A_4                                            (0x001D112C)   /* axis over pvs */
#define TB_f1AF9A_5                                            (0x001E2566)   /* map, added to isapwm_pvs_add_low_n */
#define TB_f1AF9A_6                                            (0x001D0EEE)   /* axis over tps_av_prj */
#define TB_f1AF9A_7                                            (0x001D2C29)   /* curve, the divisor */

/* from vanos.c */
#define CURVE_E4B8_FD32                                        (0x001F0814)   /* lv_ign_coil set */
#define CURVE_E4B8                                             (0x001F07E4)

/* from vanos_main.c */
#define TB_f32C92_AXISIDX                                      (0x001D0036)
#define TB_f32C92_CURVEIDX                                     (0x001D1DE5)
#define TB_f32C92_AXVB                                         (0x001D0395)
#define TB_f32C92_FACVB                                        (0x001D2896)
#define TB_f32C92_AXTMAG                                       (0x001D05F2)
#define TB_f32C92_AXVB2                                        (0x001D05F9)
#define TB_f32C92_HPWM                                         (0x001D3816)
#define TB_f32C92_X1                                           (0x001D0C10)
#define TB_f32C92_Y1                                           (0x001D0C1E)
#define TB_f32C92_M1A                                          (0x001D232A)
#define TB_f32C92_M1B                                          (0x001D2142)
#define TB_f32C92_M1C                                          (0x001D2236)
#define TB_f32C92_M1D                                          (0x001D204E)
#define TB_f32C92_X2                                           (0x001D0BEE)
#define TB_f32C92_C2A                                          (0x001D231A)
#define TB_f32C92_C2B                                          (0x001D2132)
#define TB_f32C92_C2C                                          (0x001D2226)
#define TB_f32C92_C2D                                          (0x001D203E)
#define TB_f32C92_Y2                                           (0x001D0C2C)
#define TB_f32C92_M3A                                          (0x001D234E)
#define TB_f32C92_M3B                                          (0x001D2166)
#define TB_f32C92_M3C                                          (0x001D225A)
#define TB_f32C92_M3D                                          (0x001D2072)
#define TB_f32C92_AXN                                          (0x001D0803)
#define TB_f32C92_AXL                                          (0x001D0807)
#define TB_f32C92_MAP1                                         (0x001E02D9)
#define TB_f32C92_MAP2                                         (0x001E02EF)
#define TB_f32C92_MAP3                                         (0x001E02E6)
#define TB_f32C92_MAP4                                         (0x001E02D0)

/* promoted from the C sources */
#define CAL_1D01F7                                             (0x001D01F2)
#define CAL_1E153A                                             (0x001E14AC)
#define CAL_1D01FB                                             (0x001D01F6)
#define CAL_1E1546                                             (0x001E14B8)
#define CAL_1E1EF8                                             (0x001E1E22)
#define CAL_1E1F5C                                             (0x001E1E86)
#define CAL_1E3614                                             (0x001E353E)
#define CAL_1D0470                                             (0x001D045D)
#define CAL_1E22C4                                             (0x001E21EE)
#define CAL_1D185A                                             (0x001D1818)
#define CAL_1F2814                                             (0x001F2704)
#define CAL_1F2804                                             (0x001F26F4)
#define CAL_1D186C                                             (0x001D182A)
#define CAL_1F2834                                             (0x001F2724)
#define CAL_1F2824                                             (0x001F2714)
#define CAL_1D1E1F_OFS                                         (0x1DDD)
#define CAL_1D189A                                             (0x001D1858)
#define CAL_1E1161                                             (0x001E10DC)
#define CAL_1D0900                                             (0x001D08DDUL)
#define CAL_1E0E5E                                             (0x001E0DD9UL)
#define CAL_1E0DDE                                             (0x001E0D59UL)
#define CAL_1E0D9E                                             (0x001E0D19UL)
#define CAL_1E0E1E                                             (0x001E0D99UL)
#define CAL_1D0919                                             (0x001D08F6UL)
#define CAL_1E0B39                                             (0x001E0AB4UL)
#define CAL_1E0BB9                                             (0x001E0B34UL)
#define CAL_1E0C39                                             (0x001E0BB4UL)
#define CAL_1E0BF9                                             (0x001E0B74UL)
#define CAL_1D067F                                             (0x001D0663)
#define CAL_1D0691                                             (0x001D0675)
#define CAL_1D3A4C                                             (0x001D39C4)
#define CAL_1D068A                                             (0x001D066E)
#define CAL_1D3A10                                             (0x001D3988)
#define CAL_1D195C                                             (0x001D191AUL)
#define CAL_1D194C                                             (0x001D190AUL)
#define CAL_1E1540                                             (0x001E14B2)
#define CAL_1D0600                                             (0x001D05ED)
#define CAL_1D118E                                             (0x001D116C)
#define CAL_1E28DC                                             (0x001E2806)
#define CAL_1D05D8                                             (0x001D05C5)
#define CAL_1E277C                                             (0x001E26A6)
#define CAL_1E2784                                             (0x001E26AE)
#define CAL_1D05C1                                             (0x001D05AE)
#define CAL_1D1118                                             (0x001D10F6)
#define CAL_1E25FC                                             (0x001E2526)
#define CAL_1D0594                                             (0x001D0581)
#define CAL_1D10E4                                             (0x001D10C2)
#define CAL_1E2458                                             (0x001E2382)
#define CAL_1E2558                                             (0x001E2482)
#define CAL_1D059D                                             (0x001D058A)
#define CAL_1E24C8                                             (0x001E23F2)
#define CAL_1E24B8                                             (0x001E23E2)
#define CAL_1D0EF2                                             (0x001D0ED0)
#define CAL_1E2278                                             (0x001E21A2)
#define CAL_1D0573                                             (0x001D0560)
#define CAL_1D10B0                                             (0x001D108E)
#define CAL_1E230C                                             (0x001E2236)
#define CAL_1D0217                                             (0x001D0212)
#define CAL_1E233C                                             (0x001E2266)
#define CAL_1D04C7                                             (0x001D04B4)
#define CAL_1D2E1F                                             (0x001D2DDD)
#define CAL_1E362C                                             (0x001E3556)
#define CAL_1D2E19                                             (0x001D2DD7)
#define CAL_1E3620                                             (0x001E354A)
#define CAL_1E1206                                             (0x001E1180)
#define CAL_1E1276                                             (0x001E11F0)
#define CAL_1D107C                                             (0x001D105A)
#define CAL_1D3470                                             (0x001D342E)
#define CAL_1D35D4                                             (0x001D3592)
#define CAL_1D101A                                             (0x001D0FF8)
#define CAL_1D1044                                             (0x001D1022)
#define CAL_1D3315                                             (0x001D32D3)
#define CAL_1D31D5                                             (0x001D3193)
#define CAL_1D3494                                             (0x001D3452)
#define CAL_1D069F                                             (0x001D0683)
#define CAL_1D3AC0                                             (0x001D3A38)
#define CAL_1D3AA0                                             (0x001D3A18)
#define CAL_1E11F9                                             (0x001E1174)
#define CAL_1E11FF                                             (0x001E117A)
#define CAL_1D2E81                                             (0x001D2E3F)
#define CAL_1D2E41                                             (0x001D2DFF)
#define CAL_1D196C                                             (0x001D192A)
#define CAL_1D1CEC                                             (0x001D1CAA)
#define CAL_1D18DA                                             (0x001D1898)
#define CAL_1E11E9                                             (0x001E1164)
#define CAL_1E120A                                             (0x001E1184)
#define CAL_1D1CA2                                             (0x001D1C60)
#define CAL_1D1CB2                                             (0x001D1C70)
#define CAL_1D03EE                                             (0x001D03DB)
#define CAL_1E2270                                             (0x001E219A)
#define CAL_1E2268                                             (0x001E2192)
#define CAL_1D0698                                             (0x001D067C)
#define CAL_1D3A9A                                             (0x001D3A12)
#define CAL_1D1702                                             (0x001D16C0)
#define CAL_1D170C                                             (0x001D16CA)
#define CAL_1F1214                                             (0x001F1104)
#define CAL_1D08A8                                             (0x001D0885)
#define CAL_1D16F4                                             (0x001D16B2)
#define CAL_1F1184                                             (0x001F1074)
#define CAL_1D08BA                                             (0x001D0897)
#define CAL_1F1264                                             (0x001F1154)
#define CAL_1D0418                                             (0x001D0405)
#define CAL_1D2C13                                             (0x001D2BD1)
#define CAL_1D040E                                             (0x001D03FB)
#define CAL_1D2C0B                                             (0x001D2BC9)
#define CAL_1D0413                                             (0x001D0400)
#define CAL_1D2C0F                                             (0x001D2BCD)
#define CAL_1D06DB                                             (0x001D06BF)
#define CAL_1E3396                                             (0x001E32C0)
#define CAL_1D09EB                                             (0x001D09C8)
#define CAL_1D09F2                                             (0x001D09CF)
#define CAL_1F1ED4                                             (0x001F1DC4)
#define CAL_1F1EC8                                             (0x001F1DB8)
#define CAL_1D09F9                                             (0x001D09D6)
#define CAL_1D0A00                                             (0x001D09DD)
#define CAL_1F1F28                                             (0x001F1E18)
#define CAL_1F1F1C                                             (0x001F1E0C)
#define CAL_1D0A07                                             (0x001D09E4)
#define CAL_1D0A0E                                             (0x001D09EB)
#define CAL_1F1F7C                                             (0x001F1E6C)
#define CAL_1F1F70                                             (0x001F1E60)
#define CAL_1D0A15                                             (0x001D09F2)
#define CAL_1D0A1C                                             (0x001D09F9)
#define CAL_1F1FD0                                             (0x001F1EC0)
#define CAL_1F1FC4                                             (0x001F1EB4)
#define CAL_1D0A23                                             (0x001D0A00)
#define CAL_1D0A2A                                             (0x001D0A07)
#define CAL_1F2024                                             (0x001F1F14)
#define CAL_1F2018                                             (0x001F1F08)
#define CAL_1D0A31                                             (0x001D0A0E)
#define CAL_1D0A38                                             (0x001D0A15)
#define CAL_1F2078                                             (0x001F1F68)
#define CAL_1F206C                                             (0x001F1F5C)
#define CAL_1D0A3F                                             (0x001D0A1C)
#define CAL_1D0A46                                             (0x001D0A23)
#define CAL_1F20CC                                             (0x001F1FBC)
#define CAL_1F20C0                                             (0x001F1FB0)
#define CAL_1D0A4D                                             (0x001D0A2A)
#define CAL_1D0A54                                             (0x001D0A31)
#define CAL_1F2120                                             (0x001F2010)
#define CAL_1F2114                                             (0x001F2004)
#define CAL_1D0A5B                                             (0x001D0A38)
#define CAL_1D0A62                                             (0x001D0A3F)
#define CAL_1F2174                                             (0x001F2064)
#define CAL_1F2168                                             (0x001F2058)
#define CAL_1D0A69                                             (0x001D0A46)
#define CAL_1D0A70                                             (0x001D0A4D)
#define CAL_1F21C8                                             (0x001F20B8)
#define CAL_1F21BC                                             (0x001F20AC)
#define CAL_1D0A77                                             (0x001D0A54)
#define CAL_1D0A7E                                             (0x001D0A5B)
#define CAL_1F221C                                             (0x001F210C)
#define CAL_1F2210                                             (0x001F2100)
#define CAL_1D09DD                                             (0x001D09BA)
#define CAL_1D09E4                                             (0x001D09C1)
#define CAL_1F1E80                                             (0x001F1D70)
#define CAL_1F1E74                                             (0x001F1D64)
#define CAL_1D0296                                             (0x001D0291)
#define CAL_1E1AC8                                             (0x001E1A3A)
#define CAL_1E20D0                                             (0x001E1FFA)
#define CAL_1D029B                                             (0x001D0296)
#define CAL_1E1AD0                                             (0x001E1A42)
#define CAL_1E20D8                                             (0x001E2002)
#define CAL_1D035C                                             (0x001D0349)
#define CAL_1D0363                                             (0x001D0350)
#define CAL_1D27AA                                             (0x001D2768)
#define CAL_1D038C                                             (0x001D0379)
#define CAL_1D0393                                             (0x001D0380)
#define CAL_1D2842                                             (0x001D2800)
#define CAL_1D06CD                                             (0x001D06B1)
#define CAL_1D06D4                                             (0x001D06B8)
#define CAL_1D3AFA                                             (0x001D3A72)
#define CAL_1D0B40                                             (0x001D0B1E)
#define CAL_1D1CCC                                             (0x001D1C8A)
#define CAL_1D0E20_UL                                          (0x001D0DFEUL)
#define CAL_1D03B6_UL                                          (0x001D03A3UL)
#define CAL_1E11A9                                             (0x001E1124UL)
#define CAL_1D07EB                                             (0x001D07CFUL)
#define CAL_1E3D9C                                             (0x001E3CC6UL)
#define CAL_1E3D84                                             (0x001E3CAEUL)
#define CAL_1D0CCA                                             (0x001D0CA8UL)
#define CAL_1E20C4                                             (0x001E1FEEUL)
#define CAL_1E1ABC                                             (0x001E1A2EUL)
#define CAL_1D0BC0                                             (0x001D0B9EUL)
#define CAL_1D1F91                                             (0x001D1F4FUL)
#define CAL_1E2D52                                             (0x001E2C7CUL)
#define CAL_1E2D5E                                             (0x001E2C88UL)
#define CAL_1D075C                                             (0x001D0740)
#define CAL_1D3CC3                                             (0x001D3C3B)
#define CAL_1D3CC9                                             (0x001D3C41)
#define CAL_1D0D64                                             (0x001D0D42)
#define CAL_1E2080                                             (0x001E1FAA)
#define CAL_1D066F                                             (0x001D0653)
#define CAL_1E2D46                                             (0x001E2C70)
#define CAL_1E2D3A                                             (0x001E2C64)
#define CAL_1D0808                                             (0x001D07ECUL)
#define CAL_1E02A3                                             (0x001E022AUL)
#define CAL_1D0801                                             (0x001D07E5UL)
#define CAL_1E029D                                             (0x001E0224UL)
#define CAL_1D08CD                                             (0x001D08AA)
#define CAL_1E07B3                                             (0x001E072E)
#define CAL_1E0853                                             (0x001E07CE)
#define CAL_1E08F3                                             (0x001E086E)
#define CAL_1E0993                                             (0x001E090E)
#define CAL_1E0A33                                             (0x001E09AE)
#define CAL_1E0803                                             (0x001E077E)
#define CAL_1E08A3                                             (0x001E081E)
#define CAL_1E0943                                             (0x001E08BE)
#define CAL_1E09E3                                             (0x001E095E)
#define CAL_1E0A83                                             (0x001E09FE)
#define CAL_1E0703                                             (0x001E067E)
#define CAL_1D1610                                             (0x001D15CEUL)
#define CAL_1D0815                                             (0x001D07F9UL)
#define CAL_1F078E                                             (0x001F067EUL)
#define CAL_1F073E                                             (0x001F062EUL)
#define CAL_1F0752                                             (0x001F0642UL)
#define CAL_1D00F1                                             (0x001D00F1UL)
#define CAL_1D1E2D                                             (0x001D1DEBUL)
#define CAL_1D1E45                                             (0x001D1E03UL)
#define CAL_1D1E39                                             (0x001D1DF7UL)
#define CAL_1D1E33                                             (0x001D1DF1UL)
#define CAL_1D1E4B                                             (0x001D1E09UL)
#define CAL_1D1E3F                                             (0x001D1DFDUL)
#define CAL_1D007D                                             (0x001D007DUL)
#define CAL_1D198E                                             (0x001D194CUL)
#define CAL_1D048A                                             (0x001D0477UL)
#define CAL_1D0F52                                             (0x001D0F30UL)
#define CAL_1D2D0D                                             (0x001D2CCBUL)
#define CAL_1D2CDD                                             (0x001D2C9BUL)
#define CAL_1D0781                                             (0x001D0765UL)
#define CAL_1E36BA                                             (0x001E35E4UL)
#define CAL_1E169C                                             (0x001E160EUL)
#define CAL_1E178C                                             (0x001E16FEUL)
#define CAL_1D1D5B                                             (0x001D1D19UL)
#define CAL_1D1D65                                             (0x001D1D23UL)
#define CAL_1D1CD2                                             (0x001D1C90UL)
#define CAL_1D1F45                                             (0x001D1F03UL)
#define CAL_1D1F3B                                             (0x001D1EF9UL)
#define CAL_1D1F4F                                             (0x001D1F0DUL)
#define CAL_1D1E75                                             (0x001D1E33UL)
#define CAL_1D1E85                                             (0x001D1E43UL)
#define CAL_1D1CC2                                             (0x001D1C80UL)
#define CAL_1D1984                                             (0x001D1942UL)
#define CAL_1D197A                                             (0x001D1938UL)
#define CAL_1E1392                                             (0x001E130CUL)
#define CAL_1D18BE                                             (0x001D187CUL)
#define CAL_1D18C8                                             (0x001D1886UL)
#define CAL_1E134E                                             (0x001E12C8UL)
#define CAL_1E1326                                             (0x001E12A0UL)
#define CAL_1E133A                                             (0x001E12B4UL)
#define CAL_1F2C23                                             (0x001F2B13UL)
#define CAL_1F2C2C                                             (0x001F2B1CUL)
#define CAL_1E10A1                                             (0x001E101CUL)
#define CAL_1F2BFF                                             (0x001F2AEFUL)
#define CAL_1F2C08                                             (0x001F2AF8UL)
#define CAL_1E1061                                             (0x001E0FDCUL)
#define CAL_1D0521                                             (0x001D050EUL)
#define CAL_1D052A                                             (0x001D0517UL)
#define CAL_1D3195                                             (0x001D3153UL)
#define CAL_1D0314                                             (0x001D0301UL)
#define CAL_1D263F                                             (0x001D25FDUL)
#define CAL_1D0AE9                                             (0x001D0AC6UL)
#define CAL_1D0AFA                                             (0x001D0AD7UL)
#define CAL_1E1121                                             (0x001E109CUL)
#define CAL_1D0ACD                                             (0x001D0AAAUL)
#define CAL_1D0AD2                                             (0x001D0AAFUL)
#define CAL_1E10E1                                             (0x001E105CUL)
#define CAL_1D06C8_OFS                                         (0x06AC)
#define CAL_1E338E_OFS                                         (0x32B8)
#define CAL_1D01EF                                             (0x001D01EA)
#define CAL_1D01F3                                             (0x001D01EE)
#define CAL_1E1516                                             (0x001E1488)
#define CAL_1E1528                                             (0x001E149A)
#define CAL_1D034F                                             (0x001D033C)
#define CAL_1D2782                                             (0x001D2740)
#define CAL_1D2787                                             (0x001D2745)
#define CAL_1D2773                                             (0x001D2731)
#define CAL_1D277D                                             (0x001D273B)
#define CAL_1D2778                                             (0x001D2736)
#define CAL_1D0E32                                             (0x001D0E10)
#define CAL_1D2A73                                             (0x001D2A31)
#define CAL_1D2A6E                                             (0x001D2A2C)
#define CAL_1D14C4                                             (0x001D1482)
#define CAL_1E3A50                                             (0x001E397A)
#define CAL_1D0EA8                                             (0x001D0E86)
#define CAL_1D0EB4                                             (0x001D0E92)
#define CAL_1F06B4                                             (0x001F05A4)
#define CAL_1E2240                                             (0x001E216A)
#define CAL_1E3A58                                             (0x001E3982)
#define CAL_1D0788                                             (0x001D076C)
#define CAL_1E3A26                                             (0x001E3950)
#define CAL_1D1D32                                             (0x001D1CF0UL)
#define CAL_1D13FA                                             (0x001D13B8)
#define CAL_1D078E                                             (0x001D0772)
#define CAL_1D3D27                                             (0x001D3C9F)
#define CAL_1D3D87                                             (0x001D3CFF)
#define CAL_1D1358                                             (0x001D1316UL)
#define CAL_1E3544                                             (0x001E346EUL)
#define CAL_1D1334                                             (0x001D12F2UL)
#define CAL_1E3534                                             (0x001E345EUL)
#define CAL_1D1346                                             (0x001D1304UL)
#define CAL_1D3C6E                                             (0x001D3BE6UL)
#define CAL_1D1322                                             (0x001D12E0UL)
#define CAL_1E3524                                             (0x001E344EUL)
#define CAL_1D12EE                                             (0x001D12ACUL)
#define CAL_1E34F4                                             (0x001E341EUL)
#define CAL_1D0708                                             (0x001D06ECUL)
#define CAL_1D3C76                                             (0x001D3BEEUL)
#define CAL_1D0FDE                                             (0x001D0FBC)
#define CAL_1D1000                                             (0x001D0FDE)
#define CAL_1D30A5                                             (0x001D3063)
#define CAL_1D2FE5                                             (0x001D2FA3)
#define CAL_1D0AD7                                             (0x001D0AB4)
#define CAL_1F2844                                             (0x001F2734)
#define CAL_1D0268_OFS                                         (0x0263)
#define CAL_1D0273_OFS                                         (0x026E)
#define CAL_1E15AC_OFS                                         (0x151E)

#endif
