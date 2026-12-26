/* cal.h - MS430055 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430055_CAL_H
#define VER_430055_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D14F0)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco                                      (0x001E0178)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1                                            (0x001D05D8)
#define ldp_v_tia__tia                                         (0x001D0931)   /* axis of v_tia */
#define ldpm_vb_1                                              (0x001D026E)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb                                 (0x001D037B)
#define ldp_vb__ivvthpwm                                       (0x001D05DF)
#define ldpm_n_32_12                                           (0x001D044A)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is                                    (0x001D04DC)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is                            (0x001D04E6)   /* iga_base */
#define ldpm_n_32_7                                            (0x001D0249)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp                               (0x001D05E4)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define AX_v_408A6                                             (0x001D1370)   /* idle_torque_reserve_calc */
#define TB_v_408C6                                             (0x001E3528)   /* idle_torque_reserve_calc */
#define AX_v_41008                                             (0x001D0E38)   /* idle_torque_reserve_calc */
#define AX_v_40080                                             (0x001D039D)   /* idle_torque_reserve_calc */
#define TB_v_401EC                                             (0x001D294A)   /* idle_torque_reserve_calc: map over pvs_cor_rpl x v_40080 */
#define AX_v_4086E                                             (0x001D0E18)   /* idle_torque_reserve_calc */
#define TB_x_E2F6                                              (0x001D2946)   /* idle_torque_reserve_calc */
#define ldpm_n_32_1                                            (0x001D07CE)   /* vls_diag */
#define ldpm_tam_dew_1                                         (0x001D07E5)   /* teg_dew_model */
#define ldp_n_dif_spi__isapwm_n_sp_add_s                       (0x001D058D)   /* map_sched_rr */
#define ldpm_maf_add_cor_1                                     (0x001D0261)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr                               (0x001D0AB0)   /* rough_road_detect */
#define ldp_toil__tmag                                         (0x001D0942)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron                              (0x001D0416)   /* map_sched_rr */
#define ldpm_toil_2                                            (0x001D02C3)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra                                   (0x001D034F)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco                                   (0x001D0405)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag                                  (0x001D037F)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max                              (0x001D03B7)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is                                (0x001D0411)   /* map_sched_rr */
#define ldp_tia__isapwm_tia_add                                (0x001D05B7)   /* map_sched_rr */
#define ldpm_tia_1                                             (0x001D05BC)   /* map_sched_rr */
#define ldpm_tco_17                                            (0x001D0310)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8                                             (0x001D04A8)   /* map_sched_rr */
#define ldp_tco__n_max_inf                                     (0x001D06C6)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2                                (0x001D06E8)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco                                   (0x001D03FE)   /* map_sched_rr */
#define ldp_tco__tmag                                          (0x001D094D)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu                                    (0x001D0392)   /* map_sched_rr */
#define ldpm_tco_10                                            (0x001D0675)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag                        (0x001D03F2)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag                                  (0x001D0384)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max                              (0x001D03BC)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is                                (0x001D040C)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi                                   (0x001D03C6)   /* map_sched_rr */
#define ldpm_tco_16                                            (0x001D05CA)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var                                (0x001D03FB)   /* map_sched_rr */
#define ldpm_tco_7                                             (0x001D08AD)   /* map_sched_rr */
#define ldpm_tco_1                                             (0x001D08D1)   /* map_sched_rr */
#define ldpm_tco_4                                             (0x001D01EF)   /* map_sched_rr */
#define ldpm_tco_9                                             (0x001D0864)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa                                (0x001D019A)   /* sa_diag */
#define ldpm_tco_18                                            (0x001D08EC)   /* map_sched_rr */
#define ldp_tco__thd_er                                        (0x001D03D8)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc                               (0x001D0195)   /* iga_puc_deacc */
#define ldpm_tco_19                                            (0x001D050D)   /* iga_tco_ch */
#define ldpm_tco_6                                             (0x001D033D)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add                              (0x001D05C3)   /* map_sched_rr */
#define ldpm_tco_st_9                                          (0x001D02F0)   /* teg_dew_model */
#define ldp_tco_st__dist                                       (0x001D02B1)   /* dist_min_calc */
#define ldpm_tco_st_4                                          (0x001D0319)   /* map_sched_rr, t_dly_tco_calc */
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0CBA)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0CCC)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D1550)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D03AA)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D105C)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D1646)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D10DC)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D124E)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D1166)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0E52)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D15C4)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D15E2)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D110C)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0D9A)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0EF6)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0E8A)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1614)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D1626)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D0FEA)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0D3A)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D0771)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0E80)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D0354)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D1512)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0D28)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D04E1)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D04ED)   /* iga_base */
#define ldpm_maf_13                                            (0x001D14DE)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D05EA)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D04AD)   /* iga_base */
#define ldpm_maf_20                                            (0x001D05F0)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D0389)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D01F6)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F2666)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D151C)
#define ip_teg__v_teg                                          (0x001F03B4)
#define ip_cps_vb_add__vb                                      (0x001E15FE)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D2746)
#define ip_tia__v_tia                                          (0x001E0CA9)
#define ip_ti_add_dly__vb                                      (0x001E044E)
#define ldp_v_toil__toil                                       (0x001D0958)
#define ip_toil__v_toil                                        (0x001E0D25)
#define ldpm_tco_3                                             (0x001D0307)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001D3C69)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D018C)
#define id_t_sav_on__tco_st                                    (0x001E1158)
#define ldp_tco__t_sap_on                                      (0x001D0183)
#define id_t_sap_on__tco_st                                    (0x001E1148)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001F017E)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001F013E)
#define ldpm_tco_st_7                                          (0x001D079C)
#define ldpm_km_ctr_1                                          (0x001D0B80)
#define ldp_cppwm__cppwm_cps                                   (0x001D0BE2)
#define ip_cppwm_cps__cppwm                                    (0x001E1234)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D123A)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D06C2)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D3961)
#define ip_n_max_diag__pvs_av                                  (0x001D395B)
#define ip_ivvthpwm__tmag__vb                                  (0x001D36BA)
#define id_n_max_lgrd__gear                                    (0x001E0F28)
#define id_n_max_lgrd_at__gear                                 (0x001E0F34)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E024C)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E027C)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E0194)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E01C4)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D29DA)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3963)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3967)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3973)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D395E)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D397F)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D2680)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2A95)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D3688)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2D8F)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2D7F)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2DCF)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D3520)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2CA1)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D36B6)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D24E1)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D2561)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D2521)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D25A1)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D26D4)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2906)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0CC1)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D28D9)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3902)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2A87)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1D0F)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D28C9)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D37EE)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2A23)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2AB9)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2AC9)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D351A)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D17E6)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2A73)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0A31)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0A39)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0C21)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0C19)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0C29)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2A8F)   /* map_sched_rr */
#define ip_ti_tco_ch__tco                                      (0x001E0A89)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco                                   (0x001E0A91)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr                           (0x001E0B99)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr                        (0x001E0BB9)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down (0x001E1BCA)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up     (0x001E1C4A)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf                              (0x001E2656)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh                                 (0x001E1CFE)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh                                 (0x001E1D3A)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor                                  (0x001E2566)   /* cp_lam_cor */
#define ip_dist_min__tco_st                                    (0x001E1AB2)   /* dist_min_calc */
#define ip_isapwm_at__tco                                      (0x001E2096)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia                                 (0x001E2486)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo                              (0x001E24A6)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb                                   (0x001D271A)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps                          (0x001E217A)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil                               (0x001E249A)   /* map_sched_rr */
#define ip_isapwm__tco                                         (0x001E1F2A)   /* map_sched_rr */
#define ip_isapwm_acin__tco                                    (0x001E1FA6)   /* map_sched_rr */
#define ip_isapwm_dri__tco                                     (0x001E218A)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco                                (0x001E2196)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco                                   (0x001E11F0)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco                            (0x001E220A)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco                            (0x001E2216)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia                                 (0x001E248E)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av                                 (0x001D2AD9)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F234C)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F2344)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D2900)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E2236)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1B5A)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1BB2)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1B4E)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1BBE)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E3130)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E11E4)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E316C)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001D3D99)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001D3DB9)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001D3DB1)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001D3D91)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int                        (0x001E295C)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf                            (0x001E396C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf                            (0x001E3974)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf                            (0x001E3A7C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf                            (0x001E3A84)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf                               (0x001E386C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf                               (0x001E38EC)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf                               (0x001E397C)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf                               (0x001E39FC)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh                               (0x001E2688)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st                                (0x001D1CC3)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E03E5)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E03CC)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F25F4)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E1170)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D2714)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D36A4)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F10CC)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F10B4)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F10BC)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F0EB4)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F0F34)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F0FB4)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F1034)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E1EDE)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2D47)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2D4B)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2DF3)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2E37)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E1168)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E3744)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3987)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E3188)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D1772)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D345A)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D34DA)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D349A)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D263C)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E1054)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E374C)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E1064)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001E3C8C)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E1044)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E36BA)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001E3CCC)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001E3D0C)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F18E4)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D24D9)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E00F8)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E0138)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E150E)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D178A)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D0094)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E0188)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F27B4)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2A33)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D0821)
#define ldpm_tco_14                                            (0x001D091A)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D081A)
#define ldpm_tco_st_10                                         (0x001D0923)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0BD9)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0BF1)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E0334)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D1794)
#define id_n_hys_min_puc__vs__gear                             (0x001D1B9C)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1BB4)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1B3C)
#define id_t_max_ls__tco_st                                    (0x001D1CFD)
#define ldp_f3BD0C                                             (0x001D0873)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define TB_f3BD0C                                              (0x001F0E24)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define TB_f317D8_1                                            (0x001D01F6)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2                                            (0x001F234C)   /* isa_adapt_limit_diag curve, the tqi_min_isa_diag limit */
#define TB_f317D8_3                                            (0x001F2344)   /* isa_adapt_limit_diag curve, the tqi_max_isa_diag limit */
#define TB_f31C86_1                                            (0x001D057C)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2                                            (0x001D36A0)   /* isa_pwm_ctrl_update curve read into isapwm_d_is */
#define TB_f31C86_3                                            (0x001D1082)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4                                            (0x001E2266)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5                                            (0x001E2276)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6                                            (0x001D1094)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7                                            (0x001D36AA)   /* isa_pwm_ctrl_update curve read into isapwm_p_is */
#define TB_f16C0A_1                                            (0x001D05F3)   /* teg_model_update axis over tco */
#define TB_f16C0A_2                                            (0x001E2698)   /* teg_model_update curve, the lamb_ch upper limit */
#define TB_f16C0A_3                                            (0x001E26A8)   /* teg_model_update curve, the lamb_ch lower limit */
#define TB_f1201A_1                                            (0x001D0A16)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2                                            (0x001F1CE4)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1                                            (0x001D01AA)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2                                            (0x001D01B7)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define TB_f293DC_3                                            (0x001D1D77)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define TB_f293DC_4                                            (0x001D1D2F)   /* eng_thermal_rpm_limit map read into tco_sp */
#define TB_f293DC_5                                            (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1                                            (0x001D15BA)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2                                            (0x001D0852)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3                                            (0x001F0CC4)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6                                            (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define TB_f293DC_7                                            (0x001D179A)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8                                            (0x001D02DE)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9                                            (0x001D24A5)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define TB_f293DC_10                                           (0x001D249D)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define TB_f52E70_1                                            (0x001F2642)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_2                                            (0x001F264B)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_3                                            (0x001F2734)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_4                                            (0x001F261F)   /* mon_l2_fd0a_10_check axis over the limited step */
#define TB_f52E70_5                                            (0x001F26EC)   /* mon_l2_fd0a_10_check curve (divisor scale) */
#define TB_f52E70_6                                            (0x001F2654)   /* mon_l2_fd0a_10_check axis over mon_l2_rpm_cmp */
#define TB_f52E70_7                                            (0x001F265D)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_8                                            (0x001F2774)   /* mon_l2_fd0a_10_check map */
#define TB_f52E70_9                                            (0x001F26D6)   /* mon_l2_fd0a_10_check axis over idle_tq_reserve */
#define TB_f52E70_10                                           (0x001F26E8)   /* mon_l2_fd0a_10_check curve (read twice) */
#define TB_f52E70_11                                           (0x001F2638)   /* mon_l2_fd0a_10_check axis over the step byte */
#define TB_f52E70_12                                           (0x001F288A)   /* mon_l2_fd0a_10_check curve (muldiv factor) */
#define TB_f52E70_13                                           (0x001F263F)   /* mon_l2_fd0a_10_check axis over the high byte */
#define TB_f52E70_14                                           (0x001F2732)   /* mon_l2_fd0a_10_check curve (subtracted from the high byte) */
#define TB_f523AE_1                                            (0x001F2626)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_2                                            (0x001F262F)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_3                                            (0x001F26F2)   /* mon_l2_ign_tq_limit map */
#define TB_f523AE_4                                            (0x001F2616)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define TB_f523AE_5                                            (0x001F26E0)   /* mon_l2_ign_tq_limit curve */
#define TB_f523AE_6                                            (0x001F26BF)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define TB_f523AE_7                                            (0x001F26D0)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define TB_f523AE_8                                            (0x001F284A)   /* mon_l2_ign_tq_limit map, the factor */
#define TB_f52518_1                                            (0x001F26B5)   /* mon_l2_fd08_9_check axis over mon_l2_rpm_cmp */
#define TB_f52518_2                                            (0x001F26BA)   /* mon_l2_fd08_9_check axis over v_406AD */
#define TB_f52518_3                                            (0x001F283A)   /* mon_l2_fd08_9_check map, the threshold tqi_dif_max_mon */
#define TB_f53A3A_1                                            (0x001F2691)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_2                                            (0x001F269A)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define TB_f53A3A_3                                            (0x001F27FA)   /* mon_l2_load_limit_step first map */
#define TB_f53A3A_4                                            (0x001F266D)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define TB_f53A3A_5                                            (0x001F2676)   /* mon_l2_load_limit_step axis over tco_mon */
#define TB_f53A3A_6                                            (0x001F27BA)   /* mon_l2_load_limit_step second map */
#define TB_f5BE52_1                                            (0x001D3756)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2                                            (0x001D3752)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3                                            (0x001D379A)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1                                            (0x001D067E)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2                                            (0x001D390A)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3                                            (0x001D3910)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4                                            (0x001D37DE)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1                                            (0x001D3712)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1                                            (0x001D061B)   /* lam_bank_trim_clamp_step axis over n_32 */
#define TB_f5A376_2                                            (0x001E2950)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define TB_f5A376_3                                            (0x001E2944)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define TB_f5BFEA_2                                            (0x001D36D2)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3                                            (0x001D375A)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4                                            (0x001D379E)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1                                            (0x001D048A)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2                                            (0x001D2C6F)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3                                            (0x001D0466)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4                                            (0x001D046F)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5                                            (0x001D2BAF)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6                                            (0x001D2C2F)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1                                            (0x001D076B)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define TB_f5DD0E_2                                            (0x001E373A)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define TB_f297F6_1                                            (0x001D0742)   /* opstate_fan_or_aux_req axis over n_32 */
#define TB_f297F6_2                                            (0x001D3B2C)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define TB_f297F6_3                                            (0x001D3B31)   /* ... gear_ef 3 */
#define TB_f297F6_4                                            (0x001D3B36)   /* ... gear_ef 4 */
#define TB_f297F6_5                                            (0x001D3B3B)   /* ... gear_ef 5 and 6 */
#define TB_f297F6_6                                            (0x001D3B27)   /* ... other gear_ef */
#define TB_f297F6_7                                            (0x001D3B45)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define TB_f297F6_8                                            (0x001D3B4A)   /* ... gear 3 */
#define TB_f297F6_9                                            (0x001D3B4F)   /* ... gear 4 */
#define TB_f297F6_10                                           (0x001D3B54)   /* ... gear 5 */
#define TB_f297F6_11                                           (0x001D3B40)   /* ... other gear */
#define TB_f3A296_1                                            (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define TB_f3A296_2                                            (0x001D1BD7)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1                                            (0x001D06F1)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2                                            (0x001E3178)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3                                            (0x001D0B20)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4                                            (0x001D1C2F)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5                                            (0x001D0B32)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6                                            (0x001D0B44)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7                                            (0x001D1E01)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define TB_f2FED6_8                                            (0x001D1DF9)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define TB_f1A8BA_1                                            (0x001D05FC)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define TB_f1A8BA_2                                            (0x001D1144)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define TB_f1A8BA_3                                            (0x001E2738)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_3                                            (0x001D1C7F)   /* sa_diag_flow_fsm */
#define TB_f13876_4                                            (0x001D1C3F)   /* sa_diag_flow_fsm */
#define TB_f5CD9E_1                                            (0x001D1446)   /* f_5CD9E axis over maf_kgh */
#define TB_f5CD9E_2                                            (0x001E384C)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define TB_f5CD9E_3                                            (0x001E385C)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define TB_f5CD9E_4                                            (0x001E380C)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define TB_f5CD9E_5                                            (0x001D0D9A)   /* f_5CD9E map axis over n_engine */
#define TB_f5CD9E_6                                            (0x001D0389)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7                                            (0x001E1DCA)   /* f_5CD9E map read */
#define TB_f1EC24_1                                            (0x001D07CE)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2                                            (0x001D14DE)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3                                            (0x001E0078)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4                                            (0x001E00B8)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1                                            (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define TB_f1EEBE_2                                            (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3                                            (0x001E0F5C)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4                                            (0x001E0FA4)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5                                            (0x001D1260)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define TB_f1EEBE_6                                            (0x001D399B)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define TB_f34C8C_1                                            (0x001D02BA)
#define TB_f34C8C_2                                            (0x001D02C3)
#define TB_f34C8C_3                                            (0x001D0328)
#define TB_f34C8C_4                                            (0x001D0776)
#define TB_f34C8C_5                                            (0x001D077F)
#define TB_f34C8C_6                                            (0x001D0969)
#define TB_f34C8C_7                                            (0x001E0D3B)
#define TB_f34C8C_8                                            (0x001E0D3F)
#define TB_f34C8C_9                                            (0x001D008D)
#define TB_f34C8C_10                                           (0x001D1836)
#define TB_f34C8C_11                                           (0x001D05D8)

/* from ee_records.c */
#define TB_215D2_AX                                            (0x001D1182)
#define TB_215D2_C1                                            (0x001D3818)
#define TB_215D2_C2                                            (0x001D381E)
#define TB_215D2_C3                                            (0x001D38A4)
#define TB_215D2_C4                                            (0x001D38AA)

/* from fault_monitor.c */
#define TB_f369DA_0                                            (0x001D044A)   /* n_32 axis */
#define TB_f369DA_1                                            (0x001D3987)
#define TB_f369DA_2                                            (0x001D2B13)

/* from fuel.c */
#define TB_f441EC_0                                            (0x001D0FCE)
#define TB_f441EC_1                                            (0x001D1658)
#define TB_f441EC_2                                            (0x001F141C)
#define TB_f441EC_3                                            (0x001F10D4)
#define TB_f441EC_4                                            (0x001D0AFE)
#define TB_f441EC_5                                            (0x001D1666)
#define TB_f441EC_6                                            (0x001F1464)
#define TB_f441EC_7                                            (0x001F111C)
#define TB_f441EC_8                                            (0x001F15E4)
#define TB_f441EC_9                                            (0x001F129C)
#define TB_f441EC_10                                           (0x001D1410)
#define TB_f441EC_11                                           (0x001D3BF5)
#define TB_f441EC_12                                           (0x001D3B81)
#define TB_f441EC_13                                           (0x001D141E)
#define TB_f441EC_14                                           (0x001D1430)
#define TB_f441EC_15                                           (0x001D3C19)
#define TB_f441EC_16                                           (0x001D3BA5)
#define TB_f441EC_17                                           (0x001D01CC)
#define TB_f441EC_18                                           (0x001D1DBF)
#define TB_f441EC_19                                           (0x001D1DC7)
#define TB_f441EC_20                                           (0x001D01C3)
#define TB_f441EC_21                                           (0x001E1198)
#define TB_f441EC_22                                           (0x001E1188)
#define TB_f1F0AE_1                                            (0x001D06B5)
#define TB_f1F0AE_2                                            (0x001D394A)
#define TB_f1F0AE_3                                            (0x001D00C2)
#define TB_f1F0AE_4                                            (0x001D1B7C)
#define TB_f1F0AE_5                                            (0x001D0040)
#define TB_f1F0AE_6                                            (0x001D3950)
#define TB_f1F0AE_7                                            (0x001D06BC)
#define TB_f1F0AE_8                                            (0x001D3956)
#define TB_f1F0AE_9                                            (0x001D06DC)
#define TB_f1F0AE_10                                           (0x001D3979)
#define TB_f1F0AE_11                                           (0x001D0581)
#define TB_f1F0AE_12                                           (0x001E2222)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D1136)
#define ip_759C6                                               (0x001D37E2)

/* from load_model.c */
#define F_1D_002C                                              (0x001D002CUL)
#define F_1D_06BB                                              (0x001D0685UL)
#define F_1D_1250                                              (0x001D1190UL)
#define F_1F_2B84                                              (0x001F2604UL)
#define F_1F_2B8C                                              (0x001F260CUL)
#define F_MAP1                                                 (0x001E29C0UL)
#define F_MAP2                                                 (0x001E2A80UL)
#define F_MAP3                                                 (0x001E2B40UL)
#define F_MAP4                                                 (0x001E2C00UL)
#define F_MAP5                                                 (0x001E2CC0UL)
#define F_MAP6                                                 (0x001E2D80UL)
#define F_MAP7                                                 (0x001E2E40UL)
#define F_MAP8                                                 (0x001E2F00UL)

/* from opstate.c */
#define TB_f2A3EC_1                                            (0x001D066E)
#define TB_f2A3EC_2                                            (0x001D38FC)
#define TB_f2A3EC_3                                            (0x001D0031)
#define TB_f2A3EC_4                                            (0x001D178A)
#define TB_f2A3EC_5                                            (0x001D0EF6)
#define TB_f2A3EC_6                                            (0x001D2DF3)
#define TB_f2A3EC_7                                            (0x001D2D4B)
#define TB_f2A3EC_8                                            (0x001D2D47)
#define TB_f2A3EC_9                                            (0x001D0086)
#define TB_f2A3EC_10                                           (0x001D1D03)
#define TB_f2A3EC_11                                           (0x001D1D09)
#define TB_f2A3EC_12                                           (0x001E0F1C)
#define TB_f2A3EC_13                                           (0x001D0036)
#define TB_f2A3EC_14                                           (0x001D178E)
#define TB_f2A3EC_15                                           (0x001D021B)
#define TB_f2A3EC_16                                           (0x001D0B80)
#define TB_f2A3EC_17                                           (0x001D1EA4)
#define TB_f2A3EC_18                                           (0x001D1E64)
#define TB_f2A3EC_19                                           (0x001D1EC4)
#define TB_f2A3EC_20                                           (0x001D1E84)
#define TB_f2A3EC_21                                           (0x001D1E44)
#define TB_f2A3EC_22                                           (0x001D0161)
#define TB_f2A3EC_23                                           (0x001E36FA)
#define TB_f2A3EC_24                                           (0x001D02CC)
#define TB_f2A3EC_25                                           (0x001E1B66)
#define TB_f2A3EC_26                                           (0x001E30CC)
#define TB_f3D3AA_0                                            (0x001D0AFE)
#define TB_f3D3AA_1                                            (0x001D1C1F)
#define TB_f3D3AA_2                                            (0x001D1C0F)
#define TB_f3D3AA_5                                            (0x001D073B)
#define TB_f3D3AA_6                                            (0x001D3B1B)
#define TB_f3D3AA_7                                            (0x001D002C)
#define TB_f3D3AA_8                                            (0x001D1C37)
#define TB_f3D3AA_9                                            (0x001D0071)
#define TB_f3D3AA_10                                           (0x001D1C3B)
#define TB_f3D3AA_11                                           (0x001D3B21)

/* from scheduler.c */
#define TB_f58740_1                                            (0x001D0358)   /* vs axis (y) of TB_f58740_2 */
#define TB_f58740_2                                            (0x001D268C)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define TB_f3E464_1                                            (0x001D1174UL)
#define TB_f3E464_2                                            (0x001D396DUL)
#define TB_f3E464_3                                            (0x001E2978UL)
#define TB_f3E464_4                                            (0x001D38B0UL)

/* from speed_limits.c */
#define TB_f58BE2_1                                            (0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2                                            (0x001D1BCC)   /* automatic: curve into n_max */
#define TB_f58BE2_3                                            (0x001D1BDB)   /* automatic: curve into n_max_max */
#define TB_f58BE2_4                                            (0x001D1BE7)   /* manual: curve into n_max */
#define TB_f58BE2_5                                            (0x001D1BE1)   /* manual: curve into n_max_max */
#define TB_f58BE2_6                                            (0x001D0AC4)   /* axis over v_4082A */
#define TB_f58BE2_7                                            (0x001D1810)   /* curve: detected gear */
#define TB_f58BE2_8                                            (0x001E0F40)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9                                            (0x001E0F4C)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define CAL_1D083A                                             (0x001D07D7)
#define CAL_1D0841                                             (0x001D07DE)
#define CAL_1D16D4                                             (0x001D1574)
#define CAL_1D0C98                                             (0x001D0C12)
#define CAL_1D0CAA                                             (0x001D0C24)
#define CAL_1E05B1                                             (0x001E02AC)
#define CAL_1E05F1                                             (0x001E02EC)
#define CAL_1D0CD8                                             (0x001D0C52)
#define CAL_1E0549                                             (0x001E0244)
#define CAL_1E06B5                                             (0x001E03B0)
#define CAL_1D24A4                                             (0x001D2312)
#define CAL_1D24D8                                             (0x001D2346)
#define CAL_1D0C86                                             (0x001D0C00)
#define CAL_1F0B8C                                             (0x001F060C)
#define CAL_1F0B9C                                             (0x001F061C)
#define CAL_1F0DAC                                             (0x001F082C)
#define CAL_1F0DBC                                             (0x001F083C)
#define CAL_1D085F                                             (0x001D07FC)
#define CAL_1D086C                                             (0x001D0809)
#define CAL_1D088B                                             (0x001D0828)
#define CAL_1D0B6C                                             (0x001D0AFE)
#define CAL_1D0C74                                             (0x001D0BEE)
#define CAL_1D0CBC                                             (0x001D0C36)
#define CAL_1D2498                                             (0x001D2306)
#define CAL_1D249E                                             (0x001D230C)
#define CAL_1E04F9                                             (0x001E01F4)
#define CAL_1E0501                                             (0x001E01FC)
#define CAL_1E0509                                             (0x001E0204)
#define CAL_1E0665                                             (0x001E0360)
#define CAL_1E066D                                             (0x001E0368)
#define CAL_1E0675                                             (0x001E0370)
#define CAL_1E197C                                             (0x001E160E)
#define CAL_1E199C                                             (0x001E162E)
#define CAL_1E19BC                                             (0x001E164E)
#define CAL_1E1A3C                                             (0x001E16CE)
#define CAL_1E1AD8                                             (0x001E176A)
#define CAL_1E1B58                                             (0x001E17EA)
#define CAL_1E1BD8                                             (0x001E186A)
#define CAL_1E1BF8                                             (0x001E188A)
#define CAL_1E1C18                                             (0x001E18AA)
#define CAL_1E1C98                                             (0x001E192A)
#define CAL_1E1D18                                             (0x001E19AA)
#define CAL_1E1D98                                             (0x001E1A2A)
#define CAL_1F0954                                             (0x001F03D4)
#define CAL_1F099C                                             (0x001F041C)
#define CAL_1F09E4                                             (0x001F0464)
#define CAL_1F0AA4                                             (0x001F0524)
#define CAL_1F0B04                                             (0x001F0584)
#define CAL_1F0B4C                                             (0x001F05CC)
#define CAL_1F0B6C                                             (0x001F05EC)
#define CAL_1F0BAC                                             (0x001F062C)
#define CAL_1F0C2C                                             (0x001F06AC)
#define CAL_1F0CAC                                             (0x001F072C)
#define CAL_1F0D0C                                             (0x001F078C)
#define CAL_1F0D6C                                             (0x001F07EC)
#define CAL_1F0D8C                                             (0x001F080C)
#define CAL_1F0DCC                                             (0x001F084C)
#define CAL_1F0E4C                                             (0x001F08CC)
#define CAL_1F0ECC                                             (0x001F094C)
#define CAL_1F0F2C                                             (0x001F09AC)
#define CAL_1F0F8C                                             (0x001F0A0C)
#define CAL_1F0FD4                                             (0x001F0A54)
#define CAL_1F101C                                             (0x001F0A9C)
#define CAL_1F10DC                                             (0x001F0B5C)
#define CAL_1F113C                                             (0x001F0BBC)

/* from throttle_adapt.c */
#define TB_f1AF9A_1                                            (0x001D0599)   /* axis over n_32 */
#define TB_f1AF9A_2                                            (0x001D16B0)   /* axis over pvs */
#define TB_f1AF9A_3                                            (0x001F1F5C)   /* map, added to tps_sp_pvs_add_low_n */
#define TB_f1AF9A_4                                            (0x001D10AE)   /* axis over pvs */
#define TB_f1AF9A_5                                            (0x001E2286)   /* map, added to isapwm_pvs_add_low_n */
#define TB_f1AF9A_6                                            (0x001D0E8A)   /* axis over tps_av_prj */
#define TB_f1AF9A_7                                            (0x001D2AD9)   /* curve, the divisor */

/* from vanos.c */
#define CURVE_E4B8_FD32                                        (0x001F03A4)   /* lv_ign_coil set */
#define CURVE_E4B8                                             (0x001F0374)

/* from vanos_main.c */
#define TB_f32C92_AXISIDX                                      (0x001D0036)
#define TB_f32C92_CURVEIDX                                     (0x001D1CC7)
#define TB_f32C92_AXVB                                         (0x001D037B)
#define TB_f32C92_FACVB                                        (0x001D2746)
#define TB_f32C92_AXTMAG                                       (0x001D05D8)
#define TB_f32C92_AXVB2                                        (0x001D05DF)
#define TB_f32C92_HPWM                                         (0x001D36BA)
#define TB_f32C92_X1                                           (0x001D0BAC)
#define TB_f32C92_Y1                                           (0x001D0BBA)
#define TB_f32C92_M1A                                          (0x001D21DA)
#define TB_f32C92_M1B                                          (0x001D1FF2)
#define TB_f32C92_M1C                                          (0x001D20E6)
#define TB_f32C92_M1D                                          (0x001D1EFE)
#define TB_f32C92_X2                                           (0x001D0B8A)
#define TB_f32C92_C2A                                          (0x001D21CA)
#define TB_f32C92_C2B                                          (0x001D1FE2)
#define TB_f32C92_C2C                                          (0x001D20D6)
#define TB_f32C92_C2D                                          (0x001D1EEE)
#define TB_f32C92_Y2                                           (0x001D0BC8)
#define TB_f32C92_M3A                                          (0x001D21FE)
#define TB_f32C92_M3B                                          (0x001D2016)
#define TB_f32C92_M3C                                          (0x001D210A)
#define TB_f32C92_M3D                                          (0x001D1F22)
#define TB_f32C92_AXN                                          (0x001D07C3)
#define TB_f32C92_AXL                                          (0x001D07C7)
#define TB_f32C92_MAP1                                         (0x001E0059)
#define TB_f32C92_MAP2                                         (0x001E006F)
#define TB_f32C92_MAP3                                         (0x001E0066)
#define TB_f32C92_MAP4                                         (0x001E0050)

/* promoted from the C sources */
#define CAL_1D01F7                                             (0x001D01E4)
#define CAL_1E153A                                             (0x001E11CC)
#define CAL_1D01FB                                             (0x001D01E8)
#define CAL_1E1546                                             (0x001E11D8)
#define CAL_1E1EF8                                             (0x001E1B42)
#define CAL_1E1F5C                                             (0x001E1BA6)
#define CAL_1E3614                                             (0x001E310C)
#define CAL_1D0470                                             (0x001D0443)
#define CAL_1E22C4                                             (0x001E1F0E)
#define CAL_1D185A                                             (0x001D16FA)
#define CAL_1F2814                                             (0x001F2294)
#define CAL_1F2804                                             (0x001F2284)
#define CAL_1D186C                                             (0x001D170C)
#define CAL_1F2834                                             (0x001F22B4)
#define CAL_1F2824                                             (0x001F22A4)
#define CAL_1D1E1F_OFS                                         (0x1CBF)
#define CAL_1D189A                                             (0x001D173A)
#define CAL_1E1161                                             (0x001E0E43)
#define CAL_1D0900                                             (0x001D089DUL)
#define CAL_1E0E5E                                             (0x001E0B59UL)
#define CAL_1E0DDE                                             (0x001E0AD9UL)
#define CAL_1E0D9E                                             (0x001E0A99UL)
#define CAL_1E0E1E                                             (0x001E0B19UL)
#define CAL_1D0919                                             (0x001D08B6UL)
#define CAL_1E0B39                                             (0x001E0834UL)
#define CAL_1E0BB9                                             (0x001E08B4UL)
#define CAL_1E0C39                                             (0x001E0934UL)
#define CAL_1E0BF9                                             (0x001E08F4UL)
#define CAL_1D067F                                             (0x001D0649)
#define CAL_1D0691                                             (0x001D065B)
#define CAL_1D3A4C                                             (0x001D3868)
#define CAL_1D068A                                             (0x001D0654)
#define CAL_1D3A10                                             (0x001D382C)
#define CAL_1D195C                                             (0x001D17FCUL)
#define CAL_1D194C                                             (0x001D17ECUL)
#define CAL_1E1540                                             (0x001E11D2)
#define CAL_1D0600                                             (0x001D05D3)
#define CAL_1D118E                                             (0x001D10EE)
#define CAL_1E28DC                                             (0x001E2526)
#define CAL_1D05D8                                             (0x001D05AB)
#define CAL_1E277C                                             (0x001E23C6)
#define CAL_1E2784                                             (0x001E23CE)
#define CAL_1D05C1                                             (0x001D0594)
#define CAL_1D1118                                             (0x001D1078)
#define CAL_1E25FC                                             (0x001E2246)
#define CAL_1D0594                                             (0x001D0567)
#define CAL_1D10E4                                             (0x001D1044)
#define CAL_1E2458                                             (0x001E20A2)
#define CAL_1E2558                                             (0x001E21A2)
#define CAL_1D059D                                             (0x001D0570)
#define CAL_1E24C8                                             (0x001E2112)
#define CAL_1E24B8                                             (0x001E2102)
#define CAL_1D0EF2                                             (0x001D0E6C)
#define CAL_1E2278                                             (0x001E1EC2)
#define CAL_1D0573                                             (0x001D0546)
#define CAL_1D10B0                                             (0x001D1010)
#define CAL_1E230C                                             (0x001E1F56)
#define CAL_1D0217                                             (0x001D0204)
#define CAL_1E233C                                             (0x001E1F86)
#define CAL_1D04C7                                             (0x001D049A)
#define CAL_1D2E1F                                             (0x001D2C8D)
#define CAL_1E362C                                             (0x001E3124)
#define CAL_1D2E19                                             (0x001D2C87)
#define CAL_1E3620                                             (0x001E3118)
#define CAL_1E1206                                             (0x001E0EE8)
#define CAL_1E1276                                             (0x001E0F58)
#define CAL_1D107C                                             (0x001D0FDC)
#define CAL_1D3470                                             (0x001D32D2)
#define CAL_1D35D4                                             (0x001D3436)
#define CAL_1D101A                                             (0x001D0F7A)
#define CAL_1D1044                                             (0x001D0FA4)
#define CAL_1D3315                                             (0x001D3177)
#define CAL_1D31D5                                             (0x001D3037)
#define CAL_1D3494                                             (0x001D32F6)
#define CAL_1D069F                                             (0x001D0669)
#define CAL_1D3AC0                                             (0x001D38DC)
#define CAL_1D3AA0                                             (0x001D38BC)
#define CAL_1E11F9                                             (0x001E0EDB)
#define CAL_1E11FF                                             (0x001E0EE1)
#define CAL_1D2E81                                             (0x001D2CEF)
#define CAL_1D2E41                                             (0x001D2CAF)
#define CAL_1D196C                                             (0x001D180C)
#define CAL_1D1CEC                                             (0x001D1B8C)
#define CAL_1D18DA                                             (0x001D177A)
#define CAL_1E11E9                                             (0x001E0ECB)
#define CAL_1E120A                                             (0x001E0EEC)
#define CAL_1D1CA2                                             (0x001D1B42)
#define CAL_1D1CB2                                             (0x001D1B52)
#define CAL_1D03EE                                             (0x001D03C1)
#define CAL_1E2270                                             (0x001E1EBA)
#define CAL_1E2268                                             (0x001E1EB2)
#define CAL_1D0698                                             (0x001D0662)
#define CAL_1D3A9A                                             (0x001D38B6)
#define CAL_1D1702                                             (0x001D15A2)
#define CAL_1D170C                                             (0x001D15AC)
#define CAL_1F1214                                             (0x001F0C94)
#define CAL_1D08A8                                             (0x001D0845)
#define CAL_1D16F4                                             (0x001D1594)
#define CAL_1F1184                                             (0x001F0C04)
#define CAL_1D08BA                                             (0x001D0857)
#define CAL_1F1264                                             (0x001F0CE4)
#define CAL_1D0418                                             (0x001D03EB)
#define CAL_1D2C13                                             (0x001D2A81)
#define CAL_1D040E                                             (0x001D03E1)
#define CAL_1D2C0B                                             (0x001D2A79)
#define CAL_1D0413                                             (0x001D03E6)
#define CAL_1D2C0F                                             (0x001D2A7D)
#define CAL_1D06DB                                             (0x001D06A5)
#define CAL_1E3396                                             (0x001E2FE0)
#define CAL_1D09EB                                             (0x001D097C)
#define CAL_1D09F2                                             (0x001D0983)
#define CAL_1F1ED4                                             (0x001F1954)
#define CAL_1F1EC8                                             (0x001F1948)
#define CAL_1D09F9                                             (0x001D098A)
#define CAL_1D0A00                                             (0x001D0991)
#define CAL_1F1F28                                             (0x001F19A8)
#define CAL_1F1F1C                                             (0x001F199C)
#define CAL_1D0A07                                             (0x001D0998)
#define CAL_1D0A0E                                             (0x001D099F)
#define CAL_1F1F7C                                             (0x001F19FC)
#define CAL_1F1F70                                             (0x001F19F0)
#define CAL_1D0A15                                             (0x001D09A6)
#define CAL_1D0A1C                                             (0x001D09AD)
#define CAL_1F1FD0                                             (0x001F1A50)
#define CAL_1F1FC4                                             (0x001F1A44)
#define CAL_1D0A23                                             (0x001D09B4)
#define CAL_1D0A2A                                             (0x001D09BB)
#define CAL_1F2024                                             (0x001F1AA4)
#define CAL_1F2018                                             (0x001F1A98)
#define CAL_1D0A31                                             (0x001D09C2)
#define CAL_1D0A38                                             (0x001D09C9)
#define CAL_1F2078                                             (0x001F1AF8)
#define CAL_1F206C                                             (0x001F1AEC)
#define CAL_1D0A3F                                             (0x001D09D0)
#define CAL_1D0A46                                             (0x001D09D7)
#define CAL_1F20CC                                             (0x001F1B4C)
#define CAL_1F20C0                                             (0x001F1B40)
#define CAL_1D0A4D                                             (0x001D09DE)
#define CAL_1D0A54                                             (0x001D09E5)
#define CAL_1F2120                                             (0x001F1BA0)
#define CAL_1F2114                                             (0x001F1B94)
#define CAL_1D0A5B                                             (0x001D09EC)
#define CAL_1D0A62                                             (0x001D09F3)
#define CAL_1F2174                                             (0x001F1BF4)
#define CAL_1F2168                                             (0x001F1BE8)
#define CAL_1D0A69                                             (0x001D09FA)
#define CAL_1D0A70                                             (0x001D0A01)
#define CAL_1F21C8                                             (0x001F1C48)
#define CAL_1F21BC                                             (0x001F1C3C)
#define CAL_1D0A77                                             (0x001D0A08)
#define CAL_1D0A7E                                             (0x001D0A0F)
#define CAL_1F221C                                             (0x001F1C9C)
#define CAL_1F2210                                             (0x001F1C90)
#define CAL_1D09DD                                             (0x001D096E)
#define CAL_1D09E4                                             (0x001D0975)
#define CAL_1F1E80                                             (0x001F1900)
#define CAL_1F1E74                                             (0x001F18F4)
#define CAL_1D0296                                             (0x001D0277)
#define CAL_1E1AC8                                             (0x001E175A)
#define CAL_1E20D0                                             (0x001E1D1A)
#define CAL_1D029B                                             (0x001D027C)
#define CAL_1E1AD0                                             (0x001E1762)
#define CAL_1E20D8                                             (0x001E1D22)
#define CAL_1D035C                                             (0x001D032F)
#define CAL_1D0363                                             (0x001D0336)
#define CAL_1D27AA                                             (0x001D2618)
#define CAL_1D038C                                             (0x001D035F)
#define CAL_1D0393                                             (0x001D0366)
#define CAL_1D2842                                             (0x001D26B0)
#define CAL_1D06CD                                             (0x001D0697)
#define CAL_1D06D4                                             (0x001D069E)
#define CAL_1D3AFA                                             (0x001D3916)
#define CAL_1D0B40                                             (0x001D0AD2)
#define CAL_1D1CCC                                             (0x001D1B6C)
#define CAL_1D0E20_UL                                          (0x001D0D9AUL)
#define CAL_1D03B6_UL                                          (0x001D0389UL)
#define CAL_1E11A9                                             (0x001E0E8BUL)
#define CAL_1D07EB                                             (0x001D078FUL)
#define CAL_1E3D9C                                             (0x001E3834UL)
#define CAL_1E3D84                                             (0x001E381CUL)
#define CAL_1D0CCA                                             (0x001D0C44UL)
#define CAL_1E20C4                                             (0x001E1D0EUL)
#define CAL_1E1ABC                                             (0x001E174EUL)
#define CAL_1D0BC0                                             (0x001D0B52UL)
#define CAL_1D1F91                                             (0x001D1E31UL)
#define CAL_1E2D52                                             (0x001E299CUL)
#define CAL_1E2D5E                                             (0x001E29A8UL)
#define CAL_1D075C                                             (0x001D0700)
#define CAL_1D3CC3                                             (0x001D398F)
#define CAL_1D3CC9                                             (0x001D3995)
#define CAL_1D0D64                                             (0x001D0CDE)
#define CAL_1E2080                                             (0x001E1CCA)
#define CAL_1D066F                                             (0x001D0639)
#define CAL_1E2D46                                             (0x001E2990)
#define CAL_1E2D3A                                             (0x001E2984)
#define CAL_1D0808                                             (0x001D07ACUL)
#define CAL_1E02A3                                             (0x001D3DCFUL)
#define CAL_1D0801                                             (0x001D07A5UL)
#define CAL_1E029D                                             (0x001D3DC9UL)
#define CAL_1D08CD                                             (0x001D086A)
#define CAL_1E07B3                                             (0x001E04AE)
#define CAL_1E0853                                             (0x001E054E)
#define CAL_1E08F3                                             (0x001E05EE)
#define CAL_1E0993                                             (0x001E068E)
#define CAL_1E0A33                                             (0x001E072E)
#define CAL_1E0803                                             (0x001E04FE)
#define CAL_1E08A3                                             (0x001E059E)
#define CAL_1E0943                                             (0x001E063E)
#define CAL_1E09E3                                             (0x001E06DE)
#define CAL_1E0A83                                             (0x001E077E)
#define CAL_1E0703                                             (0x001E03FE)
#define CAL_1D1610                                             (0x001D14B0UL)
#define CAL_1D0815                                             (0x001D07B9UL)
#define CAL_1F078E                                             (0x001F020EUL)
#define CAL_1F073E                                             (0x001F01BEUL)
#define CAL_1F0752                                             (0x001F01D2UL)
#define CAL_1D00F1                                             (0x001D00F1UL)
#define CAL_1D1E2D                                             (0x001D1CCDUL)
#define CAL_1D1E45                                             (0x001D1CE5UL)
#define CAL_1D1E39                                             (0x001D1CD9UL)
#define CAL_1D1E33                                             (0x001D1CD3UL)
#define CAL_1D1E4B                                             (0x001D1CEBUL)
#define CAL_1D1E3F                                             (0x001D1CDFUL)
#define CAL_1D007D                                             (0x001D007DUL)
#define CAL_1D198E                                             (0x001D182EUL)
#define CAL_1D048A                                             (0x001D045DUL)
#define CAL_1D0F52                                             (0x001D0ECCUL)
#define CAL_1D2D0D                                             (0x001D2B7BUL)
#define CAL_1D2CDD                                             (0x001D2B4BUL)
#define CAL_1D0781                                             (0x001D0725UL)
#define CAL_1E36BA                                             (0x001E31B2UL)
#define CAL_1E169C                                             (0x001E132EUL)
#define CAL_1E178C                                             (0x001E141EUL)
#define CAL_1D1D5B                                             (0x001D1BFBUL)
#define CAL_1D1D65                                             (0x001D1C05UL)
#define CAL_1D1CD2                                             (0x001D1B72UL)
#define CAL_1D1F45                                             (0x001D1DE5UL)
#define CAL_1D1F3B                                             (0x001D1DDBUL)
#define CAL_1D1F4F                                             (0x001D1DEFUL)
#define CAL_1D1E75                                             (0x001D1D15UL)
#define CAL_1D1E85                                             (0x001D1D25UL)
#define CAL_1D1CC2                                             (0x001D1B62UL)
#define CAL_1D1984                                             (0x001D1824UL)
#define CAL_1D197A                                             (0x001D181AUL)
#define CAL_1E1392                                             (0x001E1074UL)
#define CAL_1D18BE                                             (0x001D175EUL)
#define CAL_1D18C8                                             (0x001D1768UL)
#define CAL_1E134E                                             (0x001E1030UL)
#define CAL_1E1326                                             (0x001E1008UL)
#define CAL_1E133A                                             (0x001E101CUL)
#define CAL_1F2C23                                             (0x001F26A3UL)
#define CAL_1F2C2C                                             (0x001F26ACUL)
#define CAL_1E10A1                                             (0x001E0D83UL)
#define CAL_1F2BFF                                             (0x001F267FUL)
#define CAL_1F2C08                                             (0x001F2688UL)
#define CAL_1E1061                                             (0x001E0D43UL)
#define CAL_1D0521                                             (0x001D04F4UL)
#define CAL_1D052A                                             (0x001D04FDUL)
#define CAL_1D3195                                             (0x001D2FF7UL)
#define CAL_1D0314                                             (0x001D02E7UL)
#define CAL_1D263F                                             (0x001D24ADUL)
#define CAL_1D0AE9                                             (0x001D0A7AUL)
#define CAL_1D0AFA                                             (0x001D0A8BUL)
#define CAL_1E1121                                             (0x001E0E03UL)
#define CAL_1D0ACD                                             (0x001D0A5EUL)
#define CAL_1D0AD2                                             (0x001D0A63UL)
#define CAL_1E10E1                                             (0x001E0DC3UL)
#define CAL_1D06C8_OFS                                         (0x0692)
#define CAL_1E338E_OFS                                         (0x2FD8)
#define CAL_1D01EF                                             (0x001D01DC)
#define CAL_1D01F3                                             (0x001D01E0)
#define CAL_1E1516                                             (0x001E11A8)
#define CAL_1E1528                                             (0x001E11BA)
#define CAL_1D034F                                             (0x001D0322)
#define CAL_1D2782                                             (0x001D25F0)
#define CAL_1D2787                                             (0x001D25F5)
#define CAL_1D2773                                             (0x001D25E1)
#define CAL_1D277D                                             (0x001D25EB)
#define CAL_1D2778                                             (0x001D25E6)
#define CAL_1D0E32                                             (0x001D0DAC)
#define CAL_1D2A73                                             (0x001D28E1)
#define CAL_1D2A6E                                             (0x001D28DC)
#define CAL_1D14C4                                             (0x001D1394)
#define CAL_1E3A50                                             (0x001E3548)
#define CAL_1D0EA8                                             (0x001D0E22)
#define CAL_1D0EB4                                             (0x001D0E2E)
#define CAL_1F06B4                                             (0x001F0134)
#define CAL_1E2240                                             (0x001E1E8A)
#define CAL_1E3A58                                             (0x001E3550)
#define CAL_1D0788                                             (0x001D072C)
#define CAL_1E3A26                                             (0x001E351E)
#define CAL_1D1D32                                             (0x001D1BD2UL)
#define CAL_1D13FA                                             (0x001D12CA)
#define CAL_1D078E                                             (0x001D0732)
#define CAL_1D3D27                                             (0x001D39F3)
#define CAL_1D3D87                                             (0x001D3A53)
#define CAL_1D1358                                             (0x001D1228UL)
#define CAL_1E3544                                             (0x001E303CUL)
#define CAL_1D1334                                             (0x001D1204UL)
#define CAL_1E3534                                             (0x001E302CUL)
#define CAL_1D1346                                             (0x001D1216UL)
#define CAL_1D3C6E                                             (0x001D393AUL)
#define CAL_1D1322                                             (0x001D11F2UL)
#define CAL_1E3524                                             (0x001E301CUL)
#define CAL_1D12EE                                             (0x001D11BEUL)
#define CAL_1E34F4                                             (0x001E2FECUL)
#define CAL_1D0708                                             (0x001D06ACUL)
#define CAL_1D3C76                                             (0x001D3942UL)
#define CAL_1D0FDE                                             (0x001D0F3E)
#define CAL_1D1000                                             (0x001D0F60)
#define CAL_1D30A5                                             (0x001D2F07)
#define CAL_1D2FE5                                             (0x001D2E47)
#define CAL_1D0AD7                                             (0x001D0A68)
#define CAL_1F2844                                             (0x001F22C4)
#define CAL_1D0268_OFS                                         (0x0249)
#define CAL_1D0273_OFS                                         (0x0254)
#define CAL_1E15AC_OFS                                         (0x123E)

#endif
