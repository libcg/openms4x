/* cal.h - MS430056 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430056_CAL_H
#define VER_430056_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D14FE)   /* 10-bit ADC value axis */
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
#define ldp_isapwm__pvs_isa_isapwm                             (0x001D137E)   /* isa_load_and_pvs_calc */
#define ip_pvs_isa_isapwm__isapwm                              (0x001E3528)   /* isa_load_and_pvs_calc */
#define ldp_pvs_cor_rpl__fac_pvs_isa                           (0x001D0E46)   /* isa_load_and_pvs_calc */
#define ldp_n_32__fac_pvs_isa                                  (0x001D039D)   /* isa_load_and_pvs_calc */
#define ip_fac_pvs_isa__pvs_cor_rpl__n                         (0x001D2958)   /* isa_load_and_pvs_calc: map over pvs_cor_rpl x v_40080 */
#define ldp_isapwm__fac_pq_isa                                 (0x001D0E26)   /* isa_load_and_pvs_calc */
#define ip_fac_pq_isa__isapwm                                  (0x001D2954)   /* isa_load_and_pvs_calc */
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
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0CC8)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0CDA)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D155E)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D03AA)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D106A)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D1654)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D10EA)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D125C)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D1174)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0E60)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D15D2)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D15F0)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D111A)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0DA8)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0F04)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0E98)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1622)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D1634)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D0FF8)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0D48)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D0771)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0E8E)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D0354)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D1520)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0D36)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D04E1)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D04ED)   /* iga_base */
#define ldpm_maf_13                                            (0x001D14EC)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D05EA)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D04AD)   /* iga_base */
#define ldpm_maf_20                                            (0x001D05F0)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D0389)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D01F6)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F26AE)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D152A)
#define ip_teg__v_teg                                          (0x001F03B4)
#define ip_cps_vb_add__vb                                      (0x001E15FE)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D2754)
#define ip_tia__v_tia                                          (0x001E0CA9)
#define ip_ti_add_dly__vb                                      (0x001E044E)
#define ldp_v_toil__toil                                       (0x001D0958)
#define ip_toil__v_toil                                        (0x001E0D25)
#define ldpm_tco_3                                             (0x001D0307)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001D3C77)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D018C)
#define id_t_sav_on__tco_st                                    (0x001E1158)
#define ldp_tco__t_sap_on                                      (0x001D0183)
#define id_t_sap_on__tco_st                                    (0x001E1148)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001F017E)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001F013E)
#define ldpm_tco_st_7                                          (0x001D079C)
#define ldpm_km_ctr_1                                          (0x001D0B8E)
#define ldp_cppwm__cppwm_cps                                   (0x001D0BF0)
#define ip_cppwm_cps__cppwm                                    (0x001E1234)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D1248)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D06C2)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D396F)
#define ip_n_max_diag__pvs_av                                  (0x001D3969)
#define ip_ivvthpwm__tmag__vb                                  (0x001D36C8)
#define id_n_max_lgrd__gear                                    (0x001E0F28)
#define id_n_max_lgrd_at__gear                                 (0x001E0F34)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E024C)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E027C)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E0194)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E01C4)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D29E8)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3971)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3975)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3981)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D396C)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D398D)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D268E)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2AA3)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D3696)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2D9D)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2D8D)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2DDD)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D352E)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2CAF)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D36C4)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D24EF)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D256F)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D252F)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D25AF)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D26E2)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2914)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0CC1)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D28E7)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3910)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2A95)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1D1D)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D28D7)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D37FC)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2A31)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2AC7)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2AD7)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D3528)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D17F4)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2A81)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0A31)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0A39)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0C21)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0C19)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0C29)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2A9D)   /* map_sched_rr */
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
#define ip_fac_isapwm_vb__vb                                   (0x001D2728)   /* isapwm_tps_cor */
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
#define ip_fac_tps_isa__tps_av                                 (0x001D2AE7)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F234C)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F2344)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D290E)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E2236)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1B5A)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1BB2)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1B4E)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1BBE)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E3130)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E11E4)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E316C)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001D3DA7)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001D3DC7)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001D3DBF)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001D3D9F)   /* map_sched_rr */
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
#define id_stop_inc_fsd__tco_st                                (0x001D1CD1)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E03E5)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E03CC)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F25F4)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E1170)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D2722)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D36B2)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F10CC)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F10B4)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F10BC)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F0EB4)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F0F34)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F0FB4)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F1034)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E1EDE)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2D55)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2D59)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2E01)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2E45)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E1168)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E3744)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3995)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E3188)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D1780)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D3468)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D34E8)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D34A8)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D264A)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E1054)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E374C)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E1064)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001E3C8C)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E1044)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E36BA)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001E3CCC)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001E3D0C)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F18E4)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D24E7)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E00F8)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E0138)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E150E)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D1798)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D0094)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E0188)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F27FC)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2A41)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D0821)
#define ldpm_tco_14                                            (0x001D091A)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D081A)
#define ldpm_tco_st_10                                         (0x001D0923)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0BD9)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0BF1)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E0334)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D17A2)
#define id_n_hys_min_puc__vs__gear                             (0x001D1BAA)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1BC2)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1B4A)
#define id_t_max_ls__tco_st                                    (0x001D1D0B)
#define ldp_f3BD0C                                             (0x001D0873)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define ip_ti_amp_cor__fac_amp                                 (0x001F0E24)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define ldp_n_grd__isapwm_d_is                                 (0x001D057C)   /* isa_idle_pid_update axis over (eng_rpm_accel + 0x80) */
#define ip_isapwm_d_is__n_grd                                  (0x001D36AE)   /* isa_idle_pid_update curve read into isapwm_d_is */
#define ldpm_n_dif_cor_2                                       (0x001D1090)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_neg_i_is__n_dif_kor                          (0x001E2266)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ip_isapwm_pos_i_is__n_dif_cor                          (0x001E2276)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ldp_n_dif_cor__isapwm_p_is                             (0x001D10A2)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_p_is__n_dif_cor                              (0x001D36B8)   /* isa_idle_pid_update curve read into isapwm_p_is */
#define ldpm_tco_2                                             (0x001D05F3)   /* teg_model_update axis over tco */
#define ip_lamb_ch_max_sa__tco                                 (0x001E2698)   /* teg_model_update curve, the lamb_ch upper limit */
#define ip_lamb_ch_min_sa__tco                                 (0x001E26A8)   /* teg_model_update curve, the lamb_ch lower limit */
#define ldp_n__tps_max_tps_ratio_diag                          (0x001D0A16)   /* thr_pos_plaus_diag axis over n_32 */
#define ip_tps_max_tps_ratio_diag__n                           (0x001F1CE4)   /* thr_pos_plaus_diag curve, the tps_av_1_lo_u8/tps_av_2_lo_u8 limit */
#define ldpm_n_32_28                                           (0x001D01AA)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldpm_maf_sub_diag_1                                    (0x001D01B7)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define id_tco_sp_ect_acin__n__maf_sub                         (0x001D1D85)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define id_tco_sp_ect__n__maf_sub                              (0x001D1D3D)   /* eng_thermal_rpm_limit map read into tco_sp */
#define ldp_n_32__ectpwm_add                                   (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldp_n__thd_er_is_diag                                  (0x001D15C8)   /* eng_rough_run_segment_calc map axis over n_engine */
#define ldp_maf__thd_er_is_diag                                (0x001D0852)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define ip_thd_er_is_diag__n__maf                              (0x001F0CC4)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define ldp_tco_sp__ectpwm_add                                 (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define id_ectpwm_add__n__tco_sp                               (0x001D17A8)   /* eng_thermal_rpm_limit map read into v_40181 */
#define ldp_tco_dif__ectpwm_p                                  (0x001D02DE)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define ip_ectpwm_p__tco_dif                                   (0x001D24B3)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define ip_ectpwm_i__tco_dif                                   (0x001D24AB)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
#define ldp_n_32_mon__maf_sub_mon                              (0x001F268A)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_av_mon__maf_sub_mon                            (0x001F2693)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_maf_sub_mon                                         (0x001F277C)   /* mon_l2_maf_error_check map */
#define ldp_tps_av_mon__fac_tps_isa_mon                        (0x001F2667)   /* mon_l2_maf_error_check axis over the limited step */
#define ip_fac_tps_isa_mon                                     (0x001F2734)   /* mon_l2_maf_error_check curve (divisor scale) */
#define ldp_n_32_mon__pq_main_col_tq                           (0x001F269C)   /* mon_l2_maf_error_check axis over mon_l2_rpm_cmp */
#define ldp_tps_sum_av_mon__pq_main_col                        (0x001F26A5)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_pq_main_col_tq_mon                                  (0x001F27BC)   /* mon_l2_maf_error_check map */
#define ldp_isapwm__fac_pq_isa_mon                             (0x001F271E)   /* mon_l2_maf_error_check axis over idle_tq_reserve */
#define ip_fac_pq_isa_mon                                      (0x001F2730)   /* mon_l2_maf_error_check curve (read twice) */
#define ldp_pq_turb_sys_mon__fac_pq_isa                        (0x001F2680)   /* mon_l2_maf_error_check axis over the step byte */
#define ip_maf_max_isa_mon                                     (0x001F28D2)   /* mon_l2_maf_error_check curve (muldiv factor) */
#define ldp_maf_sub__maf_sub_mmv_thd_mon                       (0x001F2687)   /* mon_l2_maf_error_check axis over the high byte */
#define ip_maf_sub_mmv_thd_mon                                 (0x001F277A)   /* mon_l2_maf_error_check curve (subtracted from the high byte) */
#define ldp_n_32__iga_ref_mon                                  (0x001F266E)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__iga_ref_mon                                   (0x001F2677)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_iga_ref_mon                                         (0x001F273A)   /* mon_l2_ign_tq_limit map */
#define ldp_iga_dif_av__eff_iga_mon                            (0x001F265E)   /* mon_l2_ign_tq_limit axis over the corrected byte */
#define ip_eff_iga_mon                                         (0x001F2728)   /* mon_l2_ign_tq_limit curve */
#define ldp_n_32__tqi_ref_mon                                  (0x001F2707)   /* mon_l2_ign_tq_limit axis over mon_l2_rpm_cmp */
#define ldp_maf__tqi_ref_mon                                   (0x001F2718)   /* mon_l2_ign_tq_limit axis over maf_mon */
#define ip_tqi_ref_mon                                         (0x001F2892)   /* mon_l2_ign_tq_limit map, the factor */
#define ldp_n_32__tqi_dif_max_mon                              (0x001F26FD)   /* mon_l2_tqi_av_check axis over mon_l2_rpm_cmp */
#define ldp_tqi_sp__tqi_dif_max_mon                            (0x001F2702)   /* mon_l2_tqi_av_check axis over v_406AD */
#define ip_tqi_dif_max_mon                                     (0x001F2882)   /* mon_l2_tqi_av_check map, the threshold tqi_dif_max_mon */
#define ldp_n_32_mon__tqi_max_mon                              (0x001F26D9)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_pvs_max_mon__tqi_max_mon                           (0x001F26E2)   /* mon_l2_load_limit_step axis over the larger of pvs_cru_mon / pvs_av_mon */
#define ip_tq_max_mon                                          (0x001F2842)   /* mon_l2_load_limit_step first map */
#define ldp_n_32_mon__tq_loss_mon                              (0x001F26B5)   /* mon_l2_load_limit_step axis over mon_l2_rpm_cmp */
#define ldp_tco_mon__tq_loss_mon                               (0x001F26BE)   /* mon_l2_load_limit_step axis over tco_mon */
#define ip_tq_loss_mon                                         (0x001F2802)   /* mon_l2_load_limit_step second map */
#define ip_lam_i_is_2__n__maf                                  (0x001D3764)   /* f_5BE52 map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ip_lam_i_is_1__n__maf                                  (0x001D3760)   /* f_5BE52 map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p_is__n__maf                                (0x001D37A8)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ldpm_n_32_30                                           (0x001D067E)   /* lam_adapt_limits_update axis over n_32 */
#define ip_maf_ti_ad_max__n                                    (0x001D3918)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define ip_maf_ti_ad_min__n                                    (0x001D391E)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define ip_lam_pos_p_is__n__maf                                (0x001D37EC)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ip_lam_i_2__n__maf                                     (0x001D3720)   /* f_5BFEA map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ldpm_n_32_21                                           (0x001D061B)   /* lam_bank_trim_clamp_step axis over n_32 */
#define ip_maf_dly_ad_min__n                                   (0x001E2950)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define ip_maf_dly_ad_max__n                                   (0x001E2944)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define ip_lam_i_1__n__maf                                     (0x001D36E0)   /* f_5BFEA map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p__n__maf                                   (0x001D3768)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ip_lam_pos_p__n__maf                                   (0x001D37AC)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ldp_n_32__iga_ch_is                                    (0x001D048A)   /* iga_corr_curve_update curve axis over n_32 */
#define ip_iga_ch_is__n                                        (0x001D2C7D)   /* iga_corr_curve_update curve over n_32 */
#define ldpm_n_32_26                                           (0x001D0466)   /* iga_corr_curve_update map axis over n_32 */
#define ldpm_maf_10                                            (0x001D046F)   /* iga_corr_curve_update map axis over maf_hi8 */
#define ip_iga_ch__n__maf                                      (0x001D2BBD)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define ip_iga_ch_cat_var__n__maf                              (0x001D2C3D)   /* iga_corr_curve_update map read */
#define ldp_tco_st__t_ch_dew_max                               (0x001D076B)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define ip_t_ch_dew_max__tco_st                                (0x001E373A)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define ldpm_n_32_27                                           (0x001D0742)   /* opstate_fan_or_aux_req axis over n_32 */
#define ip_pvs_min_at_2_ef__n_32                               (0x001D3B3A)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define ip_pvs_min_at_3_ef__n_32                               (0x001D3B3F)   /* ... gear_ef 3 */
#define ip_pvs_min_at_4_ef__n_32                               (0x001D3B44)   /* ... gear_ef 4 */
#define ip_pvs_min_at_5_ef__n_32                               (0x001D3B49)   /* ... gear_ef 5 and 6 */
#define ip_pvs_min_at_1_ef__n_32                               (0x001D3B35)   /* ... other gear_ef */
#define ip_pvs_min_mt_2_ef__n_32                               (0x001D3B53)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define ip_pvs_min_mt_3_ef__n_32                               (0x001D3B58)   /* ... gear 3 */
#define ip_pvs_min_mt_4_ef__n_32                               (0x001D3B5D)   /* ... gear 4 */
#define ip_pvs_min_mt_5_ef__n_32                               (0x001D3B62)   /* ... gear 5 */
#define ip_pvs_min_mt_1_ef__n_32                               (0x001D3B4E)   /* ... other gear */
#define ldp_n_32__n_max_cycnr_diag                             (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define id_n_max_cycnr_diag__n                                 (0x001D1BE5)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define ldp_tia__n_vim_tia                                     (0x001D06F1)   /* disa_flap_ctrl_update axis over tia */
#define ip_n_vim_tia__tia                                      (0x001E3178)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define ldp_n_vim__pvs_fl_vim                                  (0x001D0B2E)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define id_pvs_fl_vim__n_vim                                   (0x001D1C3D)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define ldpm_n_vim_1                                           (0x001D0B40)   /* disa_flap_ctrl_update y axis over v_411BC */
#define ldp_maf__vim_pl                                        (0x001D0B52)   /* disa_flap_ctrl_update x axis over v_411BA */
#define id_vim_pl__n_vim__maf                                  (0x001D1E0F)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define id_vim_fl__n_vim                                       (0x001D1E07)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define ldpm_n_32_6                                            (0x001D05FC)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define ldp_tps_av__maf_1_diag                                 (0x001D1152)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define ip_maf_1_diag__n__tps_av                               (0x001E2738)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define id_saf_kgh_diag_min__n__maf                            (0x001D1C8D)   /* sa_diag_flow_fsm */
#define id_saf_kgh_diag_max__n__maf                            (0x001D1C4D)   /* sa_diag_flow_fsm */
#define ldpm_maf_kgh_6                                         (0x001D1454)   /* f_5CD9E axis over maf_kgh */
#define ip_t_dly_puc__maf_kgh                                  (0x001E384C)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define ip_t_dly_sap__maf_kgh                                  (0x001E385C)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define ip_t_dly_hst__maf_kgh                                  (0x001E380C)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define ip_fac_lam_dly__n__maf                                 (0x001E1DCA)   /* f_5CD9E map read */
#define ip_t_vls_cyc_afl_max__n__maf                           (0x001E0078)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ip_t_vls_cyc_afr_max__n__maf                           (0x001E00B8)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ldp_n__o2_int_max_at                                   (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define ldp_maf__o2_int_max_at                                 (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over maf_high_byte */
#define id_o2_int_max_at__n__maf                               (0x001E0F5C)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define id_o2_int_max_mt__n__maf                               (0x001E0FA4)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define ldp_vls_cat_o2_sum__o2_cat_int_m                       (0x001D126E)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define ip_o2_cat_int_max__vls_cat_o2_su                       (0x001D39A9)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define ldpm_n_32_24                                           (0x001D02BA)
#define ldpm_n_32_22                                           (0x001D0328)
#define ldpm_cam_dif_ctl_x_1                                   (0x001D0776)
#define ldpm_dly_ivvt_y_1                                      (0x001D077F)
#define ldpm_n_32_47                                           (0x001D0969)
#define ip_toil_max_ivvt_diag__n                               (0x001E0D3B)
#define ip_toil_min_ivvt_diag__n                               (0x001E0D3F)
#define ldp_vel_drift__ivvthpwm_cor_ad                         (0x001D008D)
#define id_ivvthpwm_cor_ad__vel_drift                          (0x001D1844)

/* from ee_records.c */
#define ldpm_n_15                                              (0x001D1190)
#define ip_maf_max_cyl_lam__n                                  (0x001D3826)
#define ip_maf_max_cyl_lam_ad__n                               (0x001D382C)
#define ip_maf_min_cyl_lam__n                                  (0x001D38B2)
#define ip_maf_min_cyl_lam_ad__n                               (0x001D38B8)

/* from fault_monitor.c */
#define ip_gain_knk__n                                         (0x001D2B21)

/* from fuel.c */
#define ldpm_n_2                                               (0x001D0FDC)
#define ldpm_maf_3                                             (0x001D1666)
#define ip_ti_tco_2_is_ivvt__n__maf                            (0x001F141C)
#define ip_ti_tco_1_is_ivvt__n__maf                            (0x001F10D4)
#define ldpm_n_11                                              (0x001D0B0C)
#define ldpm_maf_8                                             (0x001D1674)
#define ip_ti_tco_2_pl_ivvt_1__n__maf                          (0x001F1464)
#define ip_ti_tco_1_pl_ivvt_1__n__maf                          (0x001F111C)
#define ip_ti_tco_2_pl_ivvt_2__n__maf                          (0x001F15E4)
#define ip_ti_tco_1_pl_ivvt_2__n__maf                          (0x001F129C)
#define ldpm_ti_tot_2                                          (0x001D141E)
#define ip_soi_tco_2_is__n__ti                                 (0x001D3C03)
#define ip_soi_tco_1_is__n__ti                                 (0x001D3B8F)
#define ldpm_n_1                                               (0x001D142C)
#define ldpm_ti_tot_1                                          (0x001D143E)
#define ip_soi_tco_2_pl__n__ti                                 (0x001D3C27)
#define ip_soi_tco_1_pl__n__ti                                 (0x001D3BB3)
#define ldpm_tco_21                                            (0x001D01CC)
#define id_ti_tco_neg_wf__tco                                  (0x001D1DCD)
#define id_ti_tco_pos_wf__tco                                  (0x001D1DD5)
#define ldpm_n_32_49                                           (0x001D01C3)
#define id_ti_inc_wf__n                                        (0x001E1198)
#define id_ti_dec_wf__n                                        (0x001E1188)
#define ldp_tco_ex__n_ecf                                      (0x001D06B5)
#define ip_n_ecf__tco_ex                                       (0x001D3958)
#define ldp_n_ecf__n_ecf_min_accin                             (0x001D00C2)
#define id_n_ecf_min_accin__n_ecf                              (0x001D1B8A)
#define tbl_ldpm_temp_mmv_sub_cat_1                            (0x001D0040)
#define ip_n_ecf_temp_cat__temp_cat                            (0x001D395E)
#define ldp_vs__n_ecf_vs_cor                                   (0x001D06BC)
#define ip_n_ecf_vs_cor__vs                                    (0x001D3964)
#define ldp_n_ecf_cor_fil__n_perc_ecf                          (0x001D06DC)
#define ip_n_perc_ecf__n_ecf_cor_fil                           (0x001D3987)
#define ldp_ecfpwm_ecf__isapwm_ecf_add                         (0x001D0581)
#define ip_isapwm_ecf_add__ecfpwm                              (0x001E2222)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D1144)
#define ip_759C6                                               (0x001D37F0)

/* from load_model.c */
#define ldpm_n_32_16                                           (0x001D002CUL)
#define ldpm_n_32_10                                           (0x001D0685UL)
#define ldpm_map_1                                             (0x001D119EUL)
#define id_map_grd_iga_tra__n                                  (0x001F264CUL)
#define id_map_grd_tra_knk__n                                  (0x001F2654UL)
#define ip_maf_vo_1__map__n                                    (0x001E29C0UL)
#define ip_maf_vo_2__map__n                                    (0x001E2A80UL)
#define ip_maf_vo_3__map__n                                    (0x001E2B40UL)
#define ip_maf_vo_4__map__n                                    (0x001E2C00UL)
#define ip_maf_vo_5__map__n                                    (0x001E2CC0UL)
#define ip_maf_vo_6__map__n                                    (0x001E2D80UL)
#define ip_maf_vo_7__map__n                                    (0x001E2E40UL)
#define ip_maf_vo_8__map__n                                    (0x001E2F00UL)

/* from opstate.c */
#define ldp_n_32__maf_mmv_pu                                   (0x001D066E)
#define ip_maf_mmv_pu__n                                       (0x001D390A)
#define tbl_ldp_n_32__deacc_n                                  (0x001D0031)
#define ldpm_n_32_45                                           (0x001D0086)
#define id_t_slow_pu_iga__n                                    (0x001D1D11)
#define id_t_slow_pu_isa__n                                    (0x001D1D17)
#define id_isapwm_slow_pu__n                                   (0x001E0F1C)
#define ldpm_toil_3                                            (0x001D0036)
#define id_dly_st_ivvt__toil                                   (0x001D179C)
#define ldpm_tco_st_6                                          (0x001D021B)
#define ip_cam_sp_add_in_ch_2_is_at__tco                       (0x001D1EB2)
#define ip_cam_sp_add_ex_ch_2_is_at__tco                       (0x001D1E72)
#define ip_cam_sp_add_in_ch_2_is_mt__tco                       (0x001D1ED2)
#define ip_cam_sp_add_ex_ch_2_is_mt__tco                       (0x001D1E92)
#define ip_cam_sp_add_cat_pl_ex__tco_st_                       (0x001D1E52)
#define tbl_ldpm_tco_st_2                                      (0x001D0161)
#define ip_t_ch_2_n_sp__tco_st__km_ctr                         (0x001E36FA)
#define ldpm_tco_st_3                                          (0x001D02CC)
#define ip_dri_n_sp_add_ch_2__tco_st__km                       (0x001E1B66)
#define ip_n_sp_add_ch_2__tco_st__km_ctr                       (0x001E30CC)
#define id_pvs_fl_ivvt__n                                      (0x001D1C2D)
#define id_pvs_fl__n                                           (0x001D1C1D)
#define ldpm_pvs_max_2                                         (0x001D073B)
#define ip_pvs_grd_max_neg_er__pvs_max                         (0x001D3B29)
#define tbl_ldpm_n_32_16                                       (0x001D002C)
#define id_pvs_grd_iga_tra__n                                  (0x001D1C45)
#define ldpm_n_32_23                                           (0x001D0071)
#define id_pvs_grd_tra_knk__n                                  (0x001D1C49)
#define ip_pvs_grd_max_pos_er__pvs_max                         (0x001D3B2F)

/* from scheduler.c */
#define ldp_vs__fac_iga_tra_gear                               (0x001D0358)   /* vs axis (y) of ip_fac_iga_tra_gear__gear__vs */
#define ip_fac_iga_tra_gear__gear__vs                          (0x001D269A)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define ldpm_fac_amp_1                                         (0x001D1182UL)
#define ip_n_min_diag_sa__fac_amp                              (0x001D397BUL)
#define ip_maf_kgh_max_diag_sa__fac_amp                        (0x001E2978UL)
#define ip_maf_min_diag_sa__fac_amp                            (0x001D38BEUL)

/* from speed_limits.c */
#define ldpm_gear_3                                            (0x001D00DF)   /* axis over gear */
#define id_n_max_at__gear                                      (0x001D1BDA)   /* automatic: curve into n_max */
#define id_n_max_max_at__gear                                  (0x001D1BE9)   /* automatic: curve into n_max_max */
#define id_n_max_mt__gear                                      (0x001D1BF5)   /* manual: curve into n_max */
#define id_n_max_max_mt__gear                                  (0x001D1BEF)   /* manual: curve into n_max_max */
#define ldp_n_vs_cru__gear                                     (0x001D0AD2)   /* axis over v_4082A */
#define id_gear__n_vs_cru                                      (0x001D181E)   /* curve: detected gear */
#define id_n_max_vs_max_at__gear                               (0x001E0F40)   /* automatic: rpm ceiling curve */
#define id_n_max_vs_max_mt__gear                               (0x001E0F4C)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define ldp_ecfpwm_ecf__temp_ecf_up_1                          (0x001D07D7)
#define ldp_ecfpwm_ecf__temp_ecf_up_2                          (0x001D07DE)
#define ldp_saf_kgh__temp_sap_up                               (0x001D1582)
#define ldpm_n_17                                              (0x001D0C20)
#define ldpm_maf_17                                            (0x001D0C32)
#define ip_temp_sp_tco__n__maf                                 (0x001E02AC)
#define ip_temp_sp_toil__n__maf                                (0x001E02EC)
#define ldpm_temp_sp_toil_dif_1                                (0x001D0C60)
#define ip_temp_fac_toil__temp_sp_toil_d                       (0x001E0244)
#define ip_temp_wall_fac_toil__temp_sp_t                       (0x001E03B0)
#define ip_crlc_fac_toil__tempsptoildif                        (0x001D2320)
#define ip_crlc_wall_fac_toil__tmptoildi                       (0x001D2354)
#define ldpm_maf_kgh_17                                        (0x001D0C0E)
#define ip_temp_sub_puc_up_1__maf_kgh                          (0x001F060C)
#define ip_temp_sub_puc_up_2__maf_kgh                          (0x001F061C)
#define ip_temp_sub_wall_puc_up_1__maf_k                       (0x001F082C)
#define ip_temp_sub_wall_puc_up_2__maf_k                       (0x001F083C)
#define ldpm_fac_ti_dif_i_1                                    (0x001D07FC)
#define ldpm_iga_dif_1                                         (0x001D0809)
#define ldpm_vs_17                                             (0x001D0828)
#define ldpm_maf_int_puc_temp_sub_1                            (0x001D0BFC)
#define ldpm_maf_kgh_18                                        (0x001D0C44)
#define ip_crlc_dew_wall_down__maf_kgh                         (0x001D2314)
#define ip_crlc_dew_wall_up__maf_kgh                           (0x001D231A)
#define ip_temp_fac_maf_fac_ti_dif__maf                        (0x001E01F4)
#define ip_temp_fac_maf_iga_dif__maf                           (0x001E01FC)
#define ip_temp_fac_maf_vs__maf                                (0x001E0204)
#define ip_temp_wall_fac_maf_fac_ti_dif_                       (0x001E0360)
#define ip_temp_wall_fac_maf_iga_dif__ma                       (0x001E0368)
#define ip_temp_wall_fac_maf_vs__maf                           (0x001E0370)
#define ip_crlc_dec_puc_up_1__maf_int_pu                       (0x001E160E)
#define ip_crlc_dec_puc_up_2__maf_int_pu                       (0x001E162E)
#define ip_crlc_dec_up_1__n__maf                               (0x001E164E)
#define ip_crlc_dec_up_2__n__maf                               (0x001E16CE)
#define ip_crlc_inc_up_1__n__maf                               (0x001E176A)
#define ip_crlc_inc_up_2__n__maf                               (0x001E17EA)
#define ip_crlc_wall_dec_puc_up_1__maf_i                       (0x001E186A)
#define ip_crlc_wall_dec_puc_up_2__maf_i                       (0x001E188A)
#define ip_crlc_wall_dec_up_1__n__maf                          (0x001E18AA)
#define ip_crlc_wall_dec_up_2__n__maf                          (0x001E192A)
#define ip_crlc_wall_inc_up_1__n__maf                          (0x001E19AA)
#define ip_crlc_wall_inc_up_2__n__maf                          (0x001E1A2A)
#define ip_temp_ecf_up_1__ecfpwm_ecf__ma                       (0x001F03D4)
#define ip_temp_ecf_up_2__ecfpwm_ecf__ma                       (0x001F041C)
#define ip_temp_fac_ti_dif_up__n__fac_ti                       (0x001F0464)
#define ip_temp_iga_dif_up__n__iga_dif_i                       (0x001F0524)
#define ip_temp_sap_up__saf_kgh__maf_kgh                       (0x001F0584)
#define ip_temp_sub_ivvt_fl_up_1__n                            (0x001F05CC)
#define ip_temp_sub_ivvt_fl_up_2__n                            (0x001F05EC)
#define ip_temp_sub_up_1__n__maf                               (0x001F062C)
#define ip_temp_sub_up_2__n__maf                               (0x001F06AC)
#define ip_temp_sub_vs_up_1__n__vs                             (0x001F072C)
#define ip_temp_sub_vs_up_2__n__vs                             (0x001F078C)
#define ip_temp_sub_wall_ivvt_fl_up_1__n                       (0x001F07EC)
#define ip_temp_sub_wall_ivvt_fl_up_2__n                       (0x001F080C)
#define ip_temp_sub_wall_up_1__n__maf                          (0x001F084C)
#define ip_temp_sub_wall_up_2__n__maf                          (0x001F08CC)
#define ip_temp_sub_wall_vs_up_1__n__vs                        (0x001F094C)
#define ip_temp_sub_wall_vs_up_2__n__vs                        (0x001F09AC)
#define ip_temp_wall_ecf_up_1__ecfpwm_ec                       (0x001F0A0C)
#define ip_temp_wall_ecf_up_2__ecfpwm_ec                       (0x001F0A54)
#define ip_temp_wall_fac_ti_dif_up__n__f                       (0x001F0A9C)
#define ip_temp_wall_iga_dif_up__n__iga_                       (0x001F0B5C)
#define ip_temp_wall_sap_up__saf_kgh__ma                       (0x001F0BBC)

/* from throttle_adapt.c */
#define ldpm_n_32_3                                            (0x001D0599)   /* axis over n_32 */
#define ldpm_pvs_3                                             (0x001D16BE)   /* axis over pvs */
#define ip_tps_sp_pvs__pvs__n                                  (0x001F1F5C)   /* map, added to tps_sp_pvs_add_low_n */
#define ldpm_pvs_2                                             (0x001D10BC)   /* axis over pvs */
#define ip_isapwm_pvs__pvs__n                                  (0x001E2286)   /* map, added to isapwm_pvs_add_low_n */

/* from vanos.c */
#define ip_td_pc__vb                                           (0x001F03A4)   /* lv_ign_coil set */
#define ip_td_300__vb                                          (0x001F0374)

/* from vanos_main.c */
#define id_sum_cam_ad__toil                                    (0x001D1CD5)
#define ldpm_n_13                                              (0x001D0BBA)
#define ldpm_maf_ivvt_1                                        (0x001D0BC8)
#define ip_cam_sp_tco_2_in_is__n__maf_iv                       (0x001D21E8)
#define ip_cam_sp_tco_1_in_is__n__maf_iv                       (0x001D2000)
#define ip_cam_sp_tco_2_ex_is__n__maf_iv                       (0x001D20F4)
#define ip_cam_sp_tco_1_ex_is__n__maf_iv                       (0x001D1F0C)
#define ldpm_n_5                                               (0x001D0B98)
#define ip_cam_sp_tco_2_in_fl__n                               (0x001D21D8)
#define ip_cam_sp_tco_1_in_fl__n                               (0x001D1FF0)
#define ip_cam_sp_tco_2_ex_fl__n                               (0x001D20E4)
#define ip_cam_sp_tco_1_ex_fl__n                               (0x001D1EFC)
#define ldpm_maf_ivvt_2                                        (0x001D0BD6)
#define ip_cam_sp_tco_2_in_pl__n__maf_iv                       (0x001D220C)
#define ip_cam_sp_tco_1_in_pl__n__maf_iv                       (0x001D2024)
#define ip_cam_sp_tco_2_ex_pl__n__maf_iv                       (0x001D2118)
#define ip_cam_sp_tco_1_ex_pl__n__maf_iv                       (0x001D1F30)
#define ldpm_n_32_50                                           (0x001D07C3)
#define ldpm_toil_4                                            (0x001D07C7)
#define ip_t_sum_min_ivvt_adc_in__n__toi                       (0x001E0059)
#define ip_t_sum_min_ivvt_rtd_in__n__toi                       (0x001E006F)
#define ip_t_sum_min_ivvt_rtd_ex__n__toi                       (0x001E0066)
#define ip_t_sum_min_ivvt_adc_ex__n__toi                       (0x001E0050)

/* promoted from the C sources */
#define ldpm_n_32_17                                           (0x001D01E4)
#define ip_accin_dly_2__n                                      (0x001E11CC)
#define ldpm_cha_cdn_bat_1                                     (0x001D01E8)
#define ip_acin_n_sp_add_ccb__cha_cdn_ba                       (0x001E11D8)
#define ip_dri_acin_n_sp_add_ccb__cha_cd                       (0x001E1B42)
#define ip_dri_n_sp_add_cha_cdn_bat__cha                       (0x001E1BA6)
#define ip_n_sp_add_cha_cdn_bat__cha_cdn                       (0x001E310C)
#define ldp_pq_main_col__fco_map_cor                           (0x001D0443)
#define ip_fco_map_cor__pq_main_col                            (0x001E1F0E)
#define ldpm_tqi_dif_1                                         (0x001D1708)
#define ip_tqi_dif_p__tqi_dif                                  (0x001F2294)
#define ip_tqi_dif_i__tqi_dif                                  (0x001F2284)
#define ldpm_tqi_lim_dif_1                                     (0x001D171A)
#define ip_tqi_lim_dif_p__tqi_lim_dif                          (0x001F22B4)
#define ip_tqi_lim_dif_i__tqi_lim_dif                          (0x001F22A4)
#define id_stop_dec_fsd__toil_max_ofs                          (0x1CCD)
#define ldp_maf_kgh__vls_cat_max_cycnr                         (0x001D1748)
#define ip_vls_cat_max_cycnr__maf_kgh                          (0x001E0E43)
#define ldpm_n_32_9                                            (0x001D089DUL)
#define ip_ti_tco_pos_wf__n__tco                               (0x001E0B59UL)
#define ip_ti_tco_neg_wf__n__tco                               (0x001E0AD9UL)
#define ip_ti_tco_neg_fast_wf__n__tco                          (0x001E0A99UL)
#define ip_ti_tco_pos_fast_wf__n__tco                          (0x001E0B19UL)
#define ldpm_maf_7                                             (0x001D08B6UL)
#define ip_ti_fac_fast_wf__maf__n                              (0x001E0834UL)
#define ip_ti_fac_neg_fast_wf__maf__n                          (0x001E08B4UL)
#define ip_ti_fac_slow_wf__maf__n                              (0x001E0934UL)
#define ip_ti_fac_neg_slow_wf__maf__n                          (0x001E08F4UL)
#define ldpm_n_32_4                                            (0x001D0649)
#define ldp_iga_dif__maf_min_cop_ron                           (0x001D065B)
#define ip_maf_min_cop_ron__n__iga_dif                         (0x001D3876)
#define ldp_iga_dif__maf_min_cop                               (0x001D0654)
#define ip_maf_min_cop__n__iga_dif                             (0x001D383A)
#define id_fac_ti_rpl__cycnr                                   (0x001D180AUL)
#define id_fac_ti_ris__cycnr                                   (0x001D17FAUL)
#define ip_accin_dly_3__n                                      (0x001E11D2)
#define ldp_vs__isapwm_vs_at                                   (0x001D05D3)
#define ldp_n_dif__isapwm_vs_at                                (0x001D10FC)
#define ip_isapwm_vs_at__vs__n_dif                             (0x001E2526)
#define ldpm_n_32_11                                           (0x001D05AB)
#define ip_isapwm_sap__n                                       (0x001E23C6)
#define ip_isapwm_sap_tra__n                                   (0x001E23CE)
#define ldp_n_32__isapwm_n_sp_min                              (0x001D0594)
#define ldp_n_sp_dif__isapwm_n_sp_min                          (0x001D1086)
#define ip_isapwm_n_sp_min__n__sp_dif_vb                       (0x001E2246)
#define ldpm_tco_13                                            (0x001D0567)
#define ldpm_n_dif_ch_2_1                                      (0x001D1052)
#define ip_isapwm_ch_2_n__tco__n_dif_ch_                       (0x001E20A2)
#define ip_isapwm_dri_ch_2_n__tco__n_dif                       (0x001E21A2)
#define ldp_iga_dif_ch_1__isapwm_ch_iga                        (0x001D0570)
#define ip_isapwm_ch_iga__tco__igadifch                        (0x001E2112)
#define ip_isapwm_ch_dec__tco                                  (0x001E2102)
#define ldp_n__fac_t_accin_inc                                 (0x001D0E7A)
#define ip_fac_t_accin_inc__n                                  (0x001E1EC2)
#define ldpm_pq_turb_sys_1                                     (0x001D0546)
#define ldpm_n_9                                               (0x001D101E)
#define ip_isapwm_accin_n_maf__n__pq                           (0x001E1F56)
#define ldpm_tq_accin_can_1                                    (0x001D0204)
#define ip_isapwm_accin_tra__n__tq_acc                         (0x001E1F86)
#define ldpm_toil_6                                            (0x001D049A)
#define ip_iga_cs_is_amt__toil                                 (0x001D2C9B)
#define ip_n_sp_add_cs_amt__toil                               (0x001E3124)
#define ip_iga_cs_is__toil                                     (0x001D2C95)
#define ip_n_sp_add_cs__toil                                   (0x001E3118)
#define id_dri_n_sp_min_vb__vb_mmv                             (0x001E0EE8)
#define id_n_sp_min_vb__vb_mmv                                 (0x001E0F58)
#define ldpm_maf_iga_3                                         (0x001D0FEA)
#define ip_iga_tco_1_is_ivvt__n__maf                           (0x001D32E0)
#define ip_iga_tco_2_is_ivvt__n__maf                           (0x001D3444)
#define ldpm_n_14                                              (0x001D0F88)
#define ldpm_maf_iga_2                                         (0x001D0FB2)
#define ip_iga_ron_98_pl_ivvt__n__maf                          (0x001D3185)
#define ip_iga_ron_91_pl_ivvt__n__maf                          (0x001D3045)
#define ip_iga_tco_1_pl_ivvt__n__maf                           (0x001D3304)
#define ldpm_tco_24                                            (0x001D0669)
#define ip_maf_min_knk_ron__n__tco                             (0x001D38EA)
#define ip_maf_min_knk__n__tco                                 (0x001D38CA)
#define id_iga_dec_knk_1__n                                    (0x001E0EDB)
#define id_iga_dec_knk_2__n                                    (0x001E0EE1)
#define ip_iga_knk_diag_ron__n__maf                            (0x001D2CFD)
#define ip_iga_knk_diag__n__maf                                (0x001D2CBD)
#define id_fac_tra_n_cycnr_knk                                 (0x001D181A)
#define id_n_grd_max_knk__n                                    (0x001D1B9A)
#define id_cycnr_n_grd_tra_knk__n                              (0x001D1788)
#define id_add_knk__n                                          (0x001E0ECB)
#define id_iga_inc_knk__n                                      (0x001E0EEC)
#define id_maf_min_knk_ad__n                                   (0x001D1B50)
#define id_maf_min_knk_ad_2__n                                 (0x001D1B60)
#define ldpm_n_32_52                                           (0x001D03C1)
#define ip_fac_ron_inc__n                                      (0x001E1EBA)
#define ip_fac_ron_dec__n                                      (0x001E1EB2)
#define ldp_n_32__maf_min_er                                   (0x001D0662)
#define ip_maf_min_er__n_32                                    (0x001D38C4)
#define ldp_n__thd_er_is                                       (0x001D15B0)
#define ldp_maf__thd_er_is                                     (0x001D15BA)
#define ip_thd_er_is__n__maf                                   (0x001F0C94)
#define ldp_n_32__thd_at_er                                    (0x001D0845)
#define ldpm_maf_2                                             (0x001D15A2)
#define ip_thd_at_er__n_32__maf                                (0x001F0C04)
#define ldp_n_32__thd_mt_er                                    (0x001D0857)
#define ip_thd_mt_er__n_32__maf                                (0x001F0CE4)
#define ldp_iga_mv_12__fac_thd_er_is                           (0x001D03EB)
#define ip_fac_thd_er_is__iga_mv_12                            (0x001D2A8F)
#define ldp_iga_ch_2__fac_thd_er_ch_2                          (0x001D03E1)
#define ip_fac_thd_er_ch_2__iga_ch_2                           (0x001D2A87)
#define ldp_iga_ch_3__fac_thd_er_ch_3                          (0x001D03E6)
#define ip_fac_thd_er_ch_3__iga_ch_3                           (0x001D2A8B)
#define ldp_n_32__mis_fac_thd_iv_er                            (0x001D06A5)
#define ip_mis_fac_thd_iv_er__n_32                             (0x001E2FE0)
#define ldpm_n_32_32                                           (0x001D097C)
#define ldp_maf__tors_0_mt_er                                  (0x001D0983)
#define ip_tors_0_mt_er__n_32__maf                             (0x001F1954)
#define ip_tors_0_mt__n_32                                     (0x001F1948)
#define ldpm_n_32_33                                           (0x001D098A)
#define ldp_maf__tors_1_at_er                                  (0x001D0991)
#define ip_tors_1_at_er__n_32__maf                             (0x001F19A8)
#define ip_tors_1_at__n_32                                     (0x001F199C)
#define ldpm_n_32_34                                           (0x001D0998)
#define ldp_maf__tors_1_mt_er                                  (0x001D099F)
#define ip_tors_1_mt_er__n_32__maf                             (0x001F19FC)
#define ip_tors_1_mt__n_32                                     (0x001F19F0)
#define ldpm_n_32_35                                           (0x001D09A6)
#define ldp_maf__tors_2_at_er                                  (0x001D09AD)
#define ip_tors_2_at_er__n_32__maf                             (0x001F1A50)
#define ip_tors_2_at__n_32                                     (0x001F1A44)
#define ldpm_n_32_36                                           (0x001D09B4)
#define ldp_maf__tors_2_mt_er                                  (0x001D09BB)
#define ip_tors_2_mt_er__n_32__maf                             (0x001F1AA4)
#define ip_tors_2_mt__n_32                                     (0x001F1A98)
#define ldpm_n_32_37                                           (0x001D09C2)
#define ldp_maf__tors_3_at_er                                  (0x001D09C9)
#define ip_tors_3_at_er__n_32__maf                             (0x001F1AF8)
#define ip_tors_3_at__n_32                                     (0x001F1AEC)
#define ldpm_n_32_38                                           (0x001D09D0)
#define ldp_maf__tors_3_mt_er                                  (0x001D09D7)
#define ip_tors_3_mt_er__n_32__maf                             (0x001F1B4C)
#define ip_tors_3_mt__n_32                                     (0x001F1B40)
#define ldpm_n_32_39                                           (0x001D09DE)
#define ldp_maf__tors_4_at_er                                  (0x001D09E5)
#define ip_tors_4_at_er__n_32__maf                             (0x001F1BA0)
#define ip_tors_4_at__n_32                                     (0x001F1B94)
#define ldpm_n_32_40                                           (0x001D09EC)
#define ldp_maf__tors_4_mt_er                                  (0x001D09F3)
#define ip_tors_4_mt_er__n_32__maf                             (0x001F1BF4)
#define ip_tors_4_mt__n_32                                     (0x001F1BE8)
#define ldpm_n_32_41                                           (0x001D09FA)
#define ldp_maf__tors_5_at_er                                  (0x001D0A01)
#define ip_tors_5_at_er__n_32__maf                             (0x001F1C48)
#define ip_tors_5_at__n_32                                     (0x001F1C3C)
#define ldpm_n_32_42                                           (0x001D0A08)
#define ldp_maf__tors_5_mt_er                                  (0x001D0A0F)
#define ip_tors_5_mt_er__n_32__maf                             (0x001F1C9C)
#define ip_tors_5_mt__n_32                                     (0x001F1C90)
#define ldpm_n_32_31                                           (0x001D096E)
#define ldp_maf__tors_0_at_er                                  (0x001D0975)
#define ip_tors_0_at_er__n_32__maf                             (0x001F1900)
#define ip_tors_0_at__n_32                                     (0x001F18F4)
#define ldpm_n_32_43                                           (0x001D0277)
#define ip_crlc_drv2_at_er__n_32                               (0x001E175A)
#define ip_fac_drv2_at_er__n_32                                (0x001E1D1A)
#define ldpm_n_32_44                                           (0x001D027C)
#define ip_crlc_drv2_mt_er__n_32                               (0x001E1762)
#define ip_fac_drv2_mt_er__n_32                                (0x001E1D22)
#define ldp_n_32__fac_er                                       (0x001D032F)
#define ldp_maf__fac_er                                        (0x001D0336)
#define ip_fac_er__n__maf                                      (0x001D2626)
#define ldp_n_32__fac_igcfb                                    (0x001D035F)
#define ldp_maf__fac_igcfb                                     (0x001D0366)
#define ip_fac_igcfb__n__maf                                   (0x001D26BE)
#define ldp_n_32__mis_a_fac                                    (0x001D0697)
#define ldp_maf__mis_a_fac                                     (0x001D069E)
#define ip_mis_a_fac__n__maf                                   (0x001D3924)
#define ldp_temp_sub_cat__mis_a_obd                            (0x001D0AE0)
#define id_mis_a_obd_cat__temp_sub_cat                         (0x001D1B7A)
#define cal_ldpm_n_7                                           (0x001D0DA8UL)
#define cal_ldpm_maf_4                                         (0x001D0389UL)
#define ip_vls_sp_dly__n__maf                                  (0x001E0E8BUL)
#define ldpm_vls_dif_dly_i_1                                   (0x001D078FUL)
#define ip_t_dly_p__vls_dif_dly_i                              (0x001E3834UL)
#define ip_t_dly_i__vls_dif_dly_i                              (0x001E381CUL)
#define ldpm_maf_kgh_3                                         (0x001D0C52UL)
#define ip_fac_dly_p__maf_kgh                                  (0x001E1D0EUL)
#define ip_crlc_dly_i__maf_kgh                                 (0x001E174EUL)
#define ldp_maf_kgh__vls_down_crlc                             (0x001D0B60UL)
#define id_vls_down_crlc__maf_kgh                              (0x001D1E3FUL)
#define ip_maf_lam_dly_i_max__n                                (0x001E299CUL)
#define ip_maf_lam_dly_i_min__n                                (0x001E29A8UL)
#define ldpm_vls_down_1                                        (0x001D0700)
#define ip_o2_cat_1__vls_down_1                                (0x001D399D)
#define ip_o2_cat_2__vls_down_2                                (0x001D39A3)
#define ldp_cat_diag__fac_cat_diag                             (0x001D0CEC)
#define ip_fac_cat_dly__cat_diag                               (0x001E1CCA)
#define ldpm_n_32_29                                           (0x001D0639)
#define ip_maf_lam_cat_min__n                                  (0x001E2990)
#define ip_maf_lam_cat_max__n                                  (0x001E2984)
#define ldp_tam_dew_up__t_on_dew_up                            (0x001D07ACUL)
#define ip_t_on_dew_up__tam_dew                                (0x001D3DDDUL)
#define ldp_tam_dew_down__t_on_dew_down                        (0x001D07A5UL)
#define ip_t_on_dew_down__tam_dew                              (0x001D3DD7UL)
#define cal_ldpm_maf_11                                        (0x001D086A)
#define ip_ti_cop_nr_1_1__n__maf                               (0x001E04AE)
#define ip_ti_cop_nr_2_1__n__maf                               (0x001E054E)
#define ip_ti_cop_nr_3_1__n__maf                               (0x001E05EE)
#define ip_ti_cop_nr_4_1__n__maf                               (0x001E068E)
#define ip_ti_cop_nr_5_1__n__maf                               (0x001E072E)
#define ip_ti_cop_nr_1_2__n__maf                               (0x001E04FE)
#define ip_ti_cop_nr_2_2__n__maf                               (0x001E059E)
#define ip_ti_cop_nr_3_2__n__maf                               (0x001E063E)
#define ip_ti_cop_nr_4_2__n__maf                               (0x001E06DE)
#define ip_ti_cop_nr_5_2__n__maf                               (0x001E077E)
#define ip_ti_add_cop_step_2__n__maf                           (0x001E03FE)
#define ldpm_n_3                                               (0x001D14BEUL)
#define ldpm_maf_12                                            (0x001D07B9UL)
#define ip_t_seg_grd_st_2_aj__n__maf                           (0x001F020EUL)
#define ip_t_seg_grd_end_aj__n                                 (0x001F01BEUL)
#define ip_t_seg_grd_st_1_aj__n__maf                           (0x001F01D2UL)
#define cal_ldpm_gear_1                                        (0x001D00F1UL)
#define id_t_dly_iga_aj_at__gear                               (0x001D1CDBUL)
#define id_t_max_aj_at__gear                                   (0x001D1CF3UL)
#define id_t_iga_inc_aj_at__gear                               (0x001D1CE7UL)
#define id_t_dly_iga_aj_mt__gear                               (0x001D1CE1UL)
#define id_t_max_aj_mt__gear                                   (0x001D1CF9UL)
#define id_t_iga_inc_aj_mt__gear                               (0x001D1CEDUL)
#define ldpm_n_32_2                                            (0x001D007DUL)
#define id_iga_lgrd_st_aj__n                                   (0x001D183CUL)
#define ldpm_n_32_53                                           (0x001D045DUL)
#define ldpm_maf_19                                            (0x001D0EDAUL)
#define ip_iga_aj_ron_98__n__maf                               (0x001D2B89UL)
#define ip_iga_aj_ron_91__n__maf                               (0x001D2B59UL)
#define ldp_n_32__pvs_av_lih_max                               (0x001D0725UL)
#define ip_pvs_av_lih_max__n                                   (0x001E31B2UL)
#define ip_cppwm_min__n__maf                                   (0x001E132EUL)
#define ip_cppwm_min_cat_var__n__maf                           (0x001E141EUL)
#define id_pvs_av_mon2__idx                                    (0x001D1C09UL)
#define id_pvs_cru_mon2__idx                                   (0x001D1C13UL)
#define id_n_32_mon2__idx                                      (0x001D1B80UL)
#define id_tqi_msr_mon2__idx                                   (0x001D1DF3UL)
#define id_tqi_amt_mon2__idx                                   (0x001D1DE9UL)
#define id_tqi_sp_mon2__idx                                    (0x001D1DFDUL)
#define id_t_tqi_mon2__idx                                     (0x001D1D23UL)
#define id_tco_mon2__idx                                       (0x001D1D33UL)
#define id_maf_mon2__idx                                       (0x001D1B70UL)
#define id_iga_igc_mon2__idx                                   (0x001D1832UL)
#define id_iga_egr_mon2__idx                                   (0x001D1828UL)
#define id_t_iga_ch_mon2__idx                                  (0x001E1074UL)
#define id_abc_tqi_av_mon2__idx                                (0x001D176CUL)
#define id_abc_tqi_n_max_mon2__idx                             (0x001D1776UL)
#define id_state_iv_mon2__idx                                  (0x001E1030UL)
#define id_sf_1_mon2__idx                                      (0x001E1008UL)
#define id_sf_2_mon2__idx                                      (0x001E101CUL)
#define ldp_n_32_mon__tqi_max_mon2                             (0x001F26EBUL)
#define ldp_pvs_max_mon__tqi_max_mon2                          (0x001F26F4UL)
#define ip_tq_max_mon2                                         (0x001E0D83UL)
#define ldp_n_32_mon__tq_loss_mon2                             (0x001F26C7UL)
#define ldp_tco_mon__tq_loss_mon2                              (0x001F26D0UL)
#define ip_tq_loss_mon2                                        (0x001E0D43UL)
#define ldp_n_32__iga_ref_mon2                                 (0x001D04F4UL)
#define ldp_maf__iga_ref_mon2                                  (0x001D04FDUL)
#define ip_iga_ref_mon2                                        (0x001D3005UL)
#define ldp_iga_dif_av__eff_iga_mon2                           (0x001D02E7UL)
#define ip_eff_iga_mon2                                        (0x001D24BBUL)
#define ldp_n_32__tqi_ref_mon2                                 (0x001D0A7AUL)
#define ldp_maf__tqi_ref_mon2                                  (0x001D0A8BUL)
#define ip_tqi_ref_mon2                                        (0x001E0E03UL)
#define ldp_n_32__tqi_dif_max_mon2                             (0x001D0A5EUL)
#define ldp_tqi_sp__tqi_dif_max_mon2                           (0x001D0A63UL)
#define ip_tqi_dif_max_mon2                                    (0x001E0DC3UL)
#define ldp_tco__map_ini_ast_ofs                               (0x0692)
#define ip_map_ini_ast__tco_ofs                                (0x2FD8)
#define ldpm_n_21                                              (0x001D01DC)
#define ldpm_pvs_cru_1                                         (0x001D01E0)
#define ip_ac_neg_cru_ac__n__pvs_cru                           (0x001E11A8)
#define ip_ac_neg_cru_resu__n__pvs_cru                         (0x001E11BA)
#define ldpm_t_ctl_cru_1                                       (0x001D0322)
#define ip_fac_ctl_cru_deacc__t_ctl_cru                        (0x001D25FE)
#define ip_fac_ctl_cru_rest__t_ctl_cru                         (0x001D2603)
#define ip_fac_ctl_cc_cru_ac__t_ctl_cru                        (0x001D25EF)
#define ip_fac_ctl_cru_ac__t_ctl_cru                           (0x001D25F9)
#define ip_fac_ctl_cc_cru_deacc__tctlcru                       (0x001D25F4)
#define ldpm_vs_sp_dif_cru_1                                   (0x001D0DBA)
#define ip_fac_lgrd_cru_tip__vs_sp_dif                         (0x001D28EF)
#define ip_fac_lgrd_cru_rest__vs_sp_dif                        (0x001D28EA)
#define ldp_vs_fil__pvs_max_cru                                (0x001D13A2)
#define ip_pvs_max_cru__vs_fil                                 (0x001E3548)
#define ldpm_vs_sp_cru_1                                       (0x001D0E30)
#define ldp_vs_dif_cru                                         (0x001D0E3C)
#define ip_t_rst_cru__vs_sp_cru                                (0x001F0134)
#define ip_fac_prop_cru__vs_sp_cru__vs_d                       (0x001E1E8A)
#define ip_pvs_min_set_cru__vs_sp_cru                          (0x001E3550)
#define ldp_n_32                                               (0x001D072C)
#define ip_pvs_dec_cru__n_32                                   (0x001E351E)
#define id_n_max_cycnr__vs                                     (0x001D1BE0UL)
#define ldpm_pvs_max_1                                         (0x001D12D8)
#define ldpm_n_32_25                                           (0x001D0732)
#define ip_pvs_dif_cr_neg__pvs_max__n                          (0x001D3A01)
#define ip_pvs_dif_neg_fac__pvs_max__n                         (0x001D3A61)
#define ldp_tps_dif_mtcpwm_p                                   (0x001D1236UL)
#define ip_mtcpwm_p__tps_dif                                   (0x001E303CUL)
#define ldp_tps_dif_mtcpwm_i                                   (0x001D1212UL)
#define ip_mtcpwm_i__tps_dif                                   (0x001E302CUL)
#define ldp_tps_av_lih_dif__mtcpwm_i_fac                       (0x001D1224UL)
#define ip_mtcpwm_i_fac__tps_av_lih_dif                        (0x001D3948UL)
#define ldp_tps_dif_grd_mtcpwm_d                               (0x001D1200UL)
#define ip_mtcpwm_d__tps_dif_grd                               (0x001E301CUL)
#define ldp_tps_sp_lih_dif__mtcpwm_add                         (0x001D11CCUL)
#define ip_mtcpwm_add__tps_sp_lih_dif                          (0x001E2FECUL)
#define ldp_vb_mtcpwm_vb_fac                                   (0x001D06ACUL)
#define ip_mtcpwm_vb_fac__vb                                   (0x001D3950UL)
#define ldpm_n_4                                               (0x001D0F4C)
#define ldpm_maf_iga_1                                         (0x001D0F6E)
#define ip_iga_optm_tco_2__n__maf                              (0x001D2F15)
#define ip_iga_optm_tco_1__n__maf                              (0x001D2E55)
#define ldp_maf__tqi_maf                                       (0x001D0A68)
#define ip_tqi_maf__n__maf                                     (0x001F22C4)
#define ldpm_n_32_7_ofs                                        (0x0249)
#define ldpm_maf_1_ofs                                         (0x0254)
#define ip_cppwm_max__n__maf_ofs                               (0x123E)

#endif
