/* cal.h - MS430069 per-version calibration far addresses and offsets.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430069_CAL_H
#define VER_430069_CAL_H

/* from calobj.h */
#define ldp_v_tco__tco                                         (0x001D1650)   /* 10-bit ADC value axis */
#define ip_tco_raw__v_tco                                      (0x001E0471)   /* ADC value -> 8-bit physical */
#define ldpm_tmag_1                                            (0x001D0605)
#define ldp_v_tia__tia                                         (0x001D0994)   /* axis of v_tia */
#define ldpm_vb_1                                              (0x001D028D)   /* axis of vb */
#define ldp_vb__fac_ivvtpwm_vb                                 (0x001D03A8)
#define ldp_vb__ivvthpwm                                       (0x001D060C)
#define ldpm_n_32_12                                           (0x001D0477)   /* iga_base, knk_ron_ad */
#define ldp_n__iga_maf_n_is                                    (0x001D0509)   /* iga_base */
#define ldp_n_32__iga_maf_n_toil_is                            (0x001D0513)   /* iga_base */
#define ldpm_n_32_7                                            (0x001D0268)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_n_32__lam_dif_max_cp                               (0x001D0611)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldp_isapwm__pvs_isa_isapwm                             (0x001D14A0)   /* isa_load_and_pvs_calc */
#define ip_pvs_isa_isapwm__isapwm                              (0x001E3A30)   /* isa_load_and_pvs_calc */
#define ldp_pvs_cor_rpl__fac_pvs_isa                           (0x001D0EBE)   /* isa_load_and_pvs_calc */
#define ldp_n_32__fac_pvs_isa                                  (0x001D03CA)   /* isa_load_and_pvs_calc */
#define ip_fac_pvs_isa__pvs_cor_rpl__n                         (0x001D2ADC)   /* isa_load_and_pvs_calc: map over pvs_cor_rpl x v_40080 */
#define ldp_isapwm__fac_pq_isa                                 (0x001D0E9E)   /* isa_load_and_pvs_calc */
#define ip_fac_pq_isa__isapwm                                  (0x001D2AD8)   /* isa_load_and_pvs_calc */
#define ldpm_n_32_1                                            (0x001D082A)   /* vls_diag */
#define ldpm_tam_dew_1                                         (0x001D0848)   /* teg_dew_model */
#define ldp_n_dif_spi__isapwm_n_sp_add_s                       (0x001D05BA)   /* map_sched_rr */
#define ldpm_maf_add_cor_1                                     (0x001D0280)   /* util_maf_corr_div_map, cp_lam_cor */
#define ldp_vs__wheel_grd_thd_rr                               (0x001D0B1F)   /* rough_road_detect */
#define ldp_toil__tmag                                         (0x001D09A5)   /* map_sched_rr */
#define ldp_toil__fac_toil_facron                              (0x001D0443)   /* map_sched_rr */
#define ldpm_toil_2                                            (0x001D02F0)   /* map_sched_rr */
#define ldp_tia__fac_iga_tra                                   (0x001D037C)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco                                   (0x001D0432)   /* map_sched_rr */
#define ldp_tia__fac_knk_diag                                  (0x001D03AC)   /* map_sched_rr */
#define ldp_tia_ip_fac_ron_ad_max                              (0x001D03E4)   /* map_sched_rr */
#define ldp_tia__fac_tia_tco_is                                (0x001D043E)   /* map_sched_rr */
#define ldp_tia__isapwm_tia_add                                (0x001D05E4)   /* map_sched_rr */
#define ldpm_tia_1                                             (0x001D05E9)   /* map_sched_rr */
#define ldpm_tco_17                                            (0x001D033D)   /* map_sched_rr, t_dly_tco_calc */
#define ldpm_tco_8                                             (0x001D04D5)   /* map_sched_rr */
#define ldp_tco__n_max_inf                                     (0x001D0722)   /* map_sched_rr */
#define ldp_tco__n_sp_lgrd_ch_2                                (0x001D0744)   /* fac_iga_ch_2_calc */
#define ldp_tco__fac_tia_tco                                   (0x001D042B)   /* map_sched_rr */
#define ldp_tco__tmag                                          (0x001D09B0)   /* map_sched_rr */
#define ldp_tco__fac_lam_pu                                    (0x001D03BF)   /* map_sched_rr */
#define ldpm_tco_10                                            (0x001D06AB)   /* map_sched_rr */
#define ldp_tco__tco_fac_thd_is_er_diag                        (0x001D041F)   /* map_sched_rr */
#define ldp_tco__fac_knk_diag                                  (0x001D03B1)   /* map_sched_rr */
#define ldp_tco_ip_fac_ron_ad_max                              (0x001D03E9)   /* map_sched_rr */
#define ldp_tco__fac_tia_tco_is                                (0x001D0439)   /* map_sched_rr */
#define ldp_tco__fac_tco_tqi                                   (0x001D03F3)   /* map_sched_rr */
#define ldpm_tco_16                                            (0x001D05F7)   /* vo_cor_calc */
#define ldp_tco__fac_ti_cat_var                                (0x001D0428)   /* map_sched_rr */
#define ldpm_tco_7                                             (0x001D0910)   /* map_sched_rr */
#define ldpm_tco_1                                             (0x001D0934)   /* map_sched_rr */
#define ldpm_tco_4                                             (0x001D0202)   /* map_sched_rr */
#define ldpm_tco_9                                             (0x001D08C7)   /* map_sched_rr */
#define ldp_tco__t_wait_diag_sa                                (0x001D01AD)   /* sa_diag */
#define ldpm_tco_18                                            (0x001D094F)   /* map_sched_rr */
#define ldp_tco__thd_er                                        (0x001D0405)   /* map_sched_rr */
#define ldp_tco__t_tco_puc_deacc                               (0x001D019A)   /* iga_puc_deacc */
#define ldpm_tco_19                                            (0x001D053A)   /* iga_tco_ch */
#define ldpm_tco_6                                             (0x001D036A)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_toil__isapwm_toil_add                              (0x001D05F0)   /* map_sched_rr */
#define ldpm_tco_st_9                                          (0x001D031D)   /* teg_dew_model */
#define ldp_tco_st__dist                                       (0x001D02DE)   /* dist_min_calc */
#define ldpm_tco_st_4                                          (0x001D0346)   /* map_sched_rr, t_dly_tco_calc */
#define ldp_temp_mmv_sub_wall_down_1__eg                       (0x001D0D40)   /* teg_dew_model */
#define ldp_temp_mmv_sub_wall_up_1__egy_                       (0x001D0D52)   /* teg_dew_model */
#define ldpm_t_es_dew_1                                        (0x001D16B0)   /* teg_dew_model */
#define ldp_fac_cp__fac_ramp_cp                                (0x001D03D7)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_isapwm_tps__isapwm_cor_isa                         (0x001D10FC)   /* isapwm_tps_cor */
#define ldpm_vo_1                                              (0x001D17A6)   /* vo_cor_calc */
#define ldpm_vo_2                                              (0x001D117C)   /* vo_cor_calc */
#define ldp_vo__nr_ip_maf                                      (0x001D137E)   /* vo_cor_calc */
#define ldp_maf_int_puc__maf_int_dly_puc                       (0x001D1226)   /* maf_int_dly_puc_max_calc */
#define ldp_lam_mv_dif_cp__fac_ramp_cp                         (0x001D0ED8)   /* cp_fac_ramp, cp_ramp_map */
#define ldp_ti_ad_add_mmv                                      (0x001D1724)   /* map_sched_rr */
#define ldp_ti_ad_fac_mmv                                      (0x001D1742)   /* map_sched_rr */
#define ldpm_n_20                                              (0x001D11AC)   /* t_dly_tco_calc */
#define ldpm_n_7                                               (0x001D0E20)   /* t_dly_tco_calc */
#define ldpm_n_10                                              (0x001D0F7C)   /* iga_puc_limit, iga_puc_deacc */
#define ldp_tps_av__fac_tps_isa                                (0x001D0F10)   /* isapwm_tps_cor */
#define ldpm_t_ast_4                                           (0x001D1774)   /* map_sched_rr */
#define ldpm_t_ast_3                                           (0x001D1786)   /* map_sched_rr */
#define ldpm_t_ast_2                                           (0x001D108A)   /* iga_tco_ch */
#define ldpm_t_ast_1                                           (0x001D0DC0)   /* iga_tco_ch, fac_iga_ch_2_calc */
#define ldp_iga_cat__t_ch_puc_deacc                            (0x001D07CD)   /* iga_puc_deacc */
#define ldp_fac_ron_ad__fac_toil_facron                        (0x001D0F06)   /* map_sched_rr */
#define ldp_fac_ron__fac_iga_tra                               (0x001D0381)   /* map_sched_rr */
#define ldp_maf_kgh__tco_sub_inc                               (0x001D1672)   /* tco_plaus_diag */
#define ldpm_maf_kgh_1                                         (0x001D0DAE)   /* cp_fac_ramp, cp_lam_tra, cp_lam_cor, cp_diag, cp_lam_adapt */
#define ldp_maf_iga__iga_maf_n_is                              (0x001D050E)   /* iga_base */
#define ldp_maf__iga_maf_n_toil_is                             (0x001D051A)   /* iga_base */
#define ldpm_maf_13                                            (0x001D163E)   /* vls_diag */
#define ldp_maf__lam_dif_max_cp                                (0x001D0617)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ldpm_maf_14                                            (0x001D04DA)   /* iga_base */
#define ldpm_maf_20                                            (0x001D061D)   /* t_dly_tco_calc */
#define ldpm_maf_4                                             (0x001D03B6)   /* t_dly_tco_calc */
#define ldpm_isapwm_1                                          (0x001D0209)   /* isa_diag */
#define ldp_pv_av_min__pvs_ratio_hys_mon                       (0x001F2BE6)   /* pvs_ratio_mon */
#define ldp_v_teg__ip_teg                                      (0x001D167C)
#define ip_teg__v_teg                                          (0x001F0934)
#define ip_cps_vb_add__vb                                      (0x001E196C)   /* correction curve of cppwm_cps */
#define ip_fac_ivvtpwm_vb__vb                                  (0x001D28D8)
#define ip_tia__v_tia                                          (0x001E0FAE)
#define ip_ti_add_dly__vb                                      (0x001E0753)
#define ldp_v_toil__toil                                       (0x001D09BB)
#define ip_toil__v_toil                                        (0x001E102A)
#define ldpm_tco_3                                             (0x001D0334)   /* axis of tco */
#define ip_sum_ign_mpl_st__tco                                 (0x001E013D)   /* i_FBA4 over tco */
#define ldp_tco__t_sav_on                                      (0x001D0191)
#define id_t_sav_on__tco_st                                    (0x001E147E)
#define ldp_tco__t_sap_on                                      (0x001D0188)
#define id_t_sap_on__tco_st                                    (0x001E146E)
#define ip_t_sav_off__tco_st__km_ctr                           (0x001F06FE)
#define ip_t_sap_off__tco_st__km_ctr                           (0x001F06BE)
#define ldpm_tco_st_7                                          (0x001D07F8)
#define ldpm_km_ctr_1                                          (0x001D0C06)
#define ldp_cppwm__cppwm_cps                                   (0x001D0C68)
#define ip_cppwm_cps__cppwm                                    (0x001E15A2)
#define ldp_pvs_av__n_max_mtc_cur_off                          (0x001D136A)   /* axis of pvs_av */
#define ldpm_pvs_av_3                                          (0x001D071E)   /* axis of the high byte of pvs_av */
#define ip_n_max_mtc_cur_off__pvs_av                           (0x001D3C95)
#define ip_n_max_diag__pvs_av                                  (0x001D3C8F)
#define ip_ivvthpwm__tmag__vb                                  (0x001D3858)
#define id_n_max_lgrd__gear                                    (0x001E1246)
#define id_n_max_lgrd_at__gear                                 (0x001E1252)   /* b_FD9C_0 set */
#define ip_temp_fac_wall_down__tes__tam                        (0x001E0551)   /* teg_dew_model */
#define ip_temp_fac_wall_up__tes__tam                          (0x001E0581)   /* teg_dew_model */
#define ip_temp_fac_ex_down__tes__tam                          (0x001E0499)   /* teg_dew_model */
#define ip_temp_fac_ex_up__tes__tam                            (0x001E04C9)   /* teg_dew_model */
#define ip_fac_ramp_cp__lamvdifcp__faccp                       (0x001D2B6C)   /* cp_fac_ramp, cp_ramp_map */
#define ip_n_max_tol_st__tco                                   (0x001D3C97)   /* map_sched_rr */
#define ip_n_min_accin_puc__tco                                (0x001D3C9B)   /* map_sched_rr */
#define ip_n_min_puc__tco                                      (0x001D3CA7)   /* map_sched_rr */
#define ip_n_max_inf__tco                                      (0x001D3C92)   /* map_sched_rr */
#define ip_n_sp_lgrd_ch_2__tco                                 (0x001D3CB3)   /* fac_iga_ch_2_calc */
#define ip_fac_iga_tra__tia__fac_ron                           (0x001D2812)   /* map_sched_rr */
#define ip_fac_tia_tco__tco__tia                               (0x001D2C27)   /* map_sched_rr */
#define ip_igab_adc__tco                                       (0x001D3826)   /* map_sched_rr */
#define ip_iga_maf_n_knk_diag__n__maf                          (0x001D2F21)   /* iga_base */
#define ip_iga_maf_n_is__n__maf                                (0x001D2F11)   /* iga_base */
#define ip_iga_maf_n_toil_is__n__maf                           (0x001D2F61)   /* iga_base */
#define ip_iga_tco_st__tco                                     (0x001D36BE)   /* map_sched_rr */
#define ip_iga_fac_is__tco                                     (0x001D2E33)   /* map_sched_rr */
#define ip_isapwm_tco_fac_is__tco                              (0x001D3854)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_is__tco__tco_st                       (0x001D2673)   /* map_sched_rr */
#define ip_fac_cam_sp_in_is__tco__tco_st                       (0x001D26F3)   /* map_sched_rr */
#define ip_fac_cam_sp_ex_pl__tco__tco_st                       (0x001D26B3)   /* map_sched_rr */
#define ip_fac_cam_sp_in_pl__tco__tco_st                       (0x001D2733)   /* map_sched_rr */
#define ip_fac_is_ivvt__tco__tco_st                            (0x001D2866)   /* map_sched_rr */
#define ip_fac_pl_ivvt__tco__tco_st                            (0x001D2A98)   /* map_sched_rr */
#define ip_tmag__toil__tco                                     (0x001E0FC6)   /* map_sched_rr */
#define ip_fac_lam_pu__tco                                     (0x001D2A6B)   /* map_sched_rr */
#define ip_maf_tco_cor__tco                                    (0x001D3AE6)   /* map_sched_rr */
#define ip_fac_thd_er_is_diag__tco                             (0x001D2C19)   /* map_sched_rr */
#define id_t_tco_min__tco_st                                   (0x001D1E6F)   /* ds2_adapt_init_and_reset */
#define ip_fac_knk_diag__tia__tco                              (0x001D2A5B)   /* map_sched_rr */
#define ip_maf_add_tia_fac__tia                                (0x001D39D2)   /* map_sched_rr */
#define ip_fac_ron_ad_max__tia__tco                            (0x001D2BB5)   /* map_sched_rr */
#define ip_fac_tia_tco_is__tco__tia                            (0x001D2C4B)   /* map_sched_rr */
#define ip_fac_toil_facron__toil__facron                       (0x001D2C5B)   /* map_sched_rr */
#define ip_iga_tco_is__tco                                     (0x001D36B8)   /* map_sched_rr */
#define id_fac_knks_thd__tia                                   (0x001D1946)   /* map_sched_rr */
#define ip_fac_tco_tqi__tco                                    (0x001D2C05)   /* map_sched_rr */
#define ip_ti_pvs_tco_fac__tco                                 (0x001E0D36)   /* map_sched_rr */
#define ip_ti_pvs_vo_fac__vo                                   (0x001E0D3E)   /* vo_cor_calc */
#define ip_ti_vo_slow_wf__vo                                   (0x001E0F26)   /* vo_cor_calc */
#define ip_ti_vo_fast_wf__vo                                   (0x001E0F1E)   /* vo_cor_calc */
#define ip_ti_vo_wup__tco__vo                                  (0x001E0F2E)   /* vo_cor_calc */
#define ip_fac_ti_cat_var__tco                                 (0x001D2C21)   /* map_sched_rr */
#define ip_ti_tco_ch__tco                                      (0x001E0D8E)   /* map_sched_rr */
#define ip_ti_tco_ch_is__tco                                   (0x001E0D96)   /* map_sched_rr */
#define ip_ti_tco_sawup__tco__km_ctr                           (0x001E0E9E)   /* map_sched_rr */
#define ip_ti_tco_sawup_is__tco__km_ctr                        (0x001E0EBE)   /* map_sched_rr */
#define ip_egy_dew_end_st_down__tco_st__temp_mmv_sub_wall_down (0x001E1F80)   /* teg_dew_model */
#define ip_egy_dew_end_st_up__tco_st__temp_mmv_sub_wall_up     (0x001E2000)   /* teg_dew_model */
#define ip_lam_dif_max_cp__n__maf                              (0x001E2A0C)   /* cp_diag, cp_lam_adapt, lam_ctl_limit */
#define ip_fac_dec_cp__maf_kgh                                 (0x001E20B4)   /* cp_lam_cor, cp_lam_adapt */
#define ip_fac_inc_cp__maf_kgh                                 (0x001E20F0)   /* cp_lam_cor, cp_diag, cp_lam_adapt */
#define ip_lam_cp__n__maf_cor                                  (0x001E291C)   /* cp_lam_cor */
#define ip_dist_min__tco_st                                    (0x001E1E68)   /* dist_min_calc */
#define ip_isapwm_at__tco                                      (0x001E244C)   /* map_sched_rr */
#define ip_isapwm_tia_add__tia                                 (0x001E283C)   /* map_sched_rr */
#define ip_isapwm_vo_add__tco__vo                              (0x001E285C)   /* vo_cor_calc */
#define ip_fac_isapwm_vb__vb                                   (0x001D28AC)   /* isapwm_tps_cor */
#define ip_isapwm_cor_isa__isapwm_tps                          (0x001E2530)   /* isapwm_tps_cor */
#define ip_isapwm_toil_add__toil                               (0x001E2850)   /* map_sched_rr */
#define ip_isapwm__tco                                         (0x001E22E0)   /* map_sched_rr */
#define ip_isapwm_acin__tco                                    (0x001E235C)   /* map_sched_rr */
#define ip_isapwm_dri__tco                                     (0x001E2540)   /* map_sched_rr */
#define ip_isapwm_dri_acin__tco                                (0x001E254C)   /* map_sched_rr */
#define ip_acin_n_sp_is__tco                                   (0x001E155E)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_dec__tco                            (0x001E25C0)   /* map_sched_rr */
#define ip_isapwm_dri_lgrd_inc__tco                            (0x001E25CC)   /* map_sched_rr */
#define ip_isapwm_tia_fac__tia                                 (0x001E2844)   /* map_sched_rr */
#define ip_fac_tps_isa__tps_av                                 (0x001D2C6B)   /* isapwm_tps_cor */
#define ip_tqi_min_isa_diag__isapwm                            (0x001F28CC)   /* isa_diag */
#define ip_tqi_max_isa_diag__isapwm                            (0x001F28C4)   /* isa_diag */
#define ip_fac_n_sp_add_sif__tco                               (0x001D2A92)   /* map_sched_rr */
#define ip_isapwm_ini_i_st__tco                                (0x001E25EC)   /* map_sched_rr */
#define ip_dri_acin_n_sp_is__tco                               (0x001E1F10)   /* map_sched_rr */
#define ip_dri_n_sp_add_heat__tco                              (0x001E1F68)   /* map_sched_rr */
#define ip_dri_acin_n_sp_add_heat__tco                         (0x001E1F04)   /* map_sched_rr */
#define ip_dri_n_sp_is__tco                                    (0x001E1F74)   /* map_sched_rr */
#define ip_n_sp_add_heat__tco                                  (0x001E3638)   /* map_sched_rr */
#define ip_acin_n_sp_add_heat__tco                             (0x001E1552)   /* map_sched_rr */
#define ip_n_sp_is__tco                                        (0x001E3674)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_in__toil                         (0x001E026D)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_in__toil                         (0x001E028D)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_rtd_ex__toil                         (0x001E0285)   /* map_sched_rr */
#define ip_t_dly_add_ivvt_adc_ex__toil                         (0x001E0265)   /* map_sched_rr */
#define ip_maf_int_dly_puc_max__maf_int                        (0x001E2D12)   /* maf_int_dly_puc_max_calc */
#define ip_t_dly_tco_1_is_1__n__maf                            (0x001E3ED4)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_is_2__n__maf                            (0x001E3EDC)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_1__n__maf                            (0x001F0100)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_is_2__n__maf                            (0x001F0108)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_1__n__maf                               (0x001E3DD4)   /* t_dly_tco_calc */
#define ip_t_dly_tco_1_2__n__maf                               (0x001E3E54)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_1__n__maf                               (0x001F0000)   /* t_dly_tco_calc */
#define ip_t_dly_tco_2_2__n__maf                               (0x001F0080)   /* t_dly_tco_calc */
#define ip_lam_tra_lgrd__maf_kgh                               (0x001E2A3E)   /* cp_fac_ramp, cp_lam_tra */
#define id_stop_inc_fsd__tco_st                                (0x001D1E23)   /* fsd_stop_max */
#define ip_ti_ad_fac_fac__tco__ti_ad_fac                       (0x001E06EA)   /* map_sched_rr */
#define ip_ti_ad_add_fac__tco__ti_ad_add                       (0x001E06D1)   /* map_sched_rr */
#define ip_wheel_grd_mmv_thd_rr__vs                            (0x001F2B74)   /* rough_road_detect */
#define id_t_wait_diag_sa__tco                                 (0x001E14DE)   /* sa_diag */
#define ip_fac_isapwm_n_sp_add_sif__tco                        (0x001D28A6)   /* map_sched_rr */
#define ip_isapwm_n_sp_add_spi__n_dif_si                       (0x001D3842)   /* map_sched_rr */
#define ip_ti_slow_wf_thd_min__tco                             (0x001F164C)   /* map_sched_rr */
#define ip_ti_fast_wf_thd_min__tco                             (0x001F1634)   /* map_sched_rr */
#define ip_ti_lgrd_ast__tco                                    (0x001F163C)   /* map_sched_rr */
#define ip_ti_fac_ch_at__tco__t_ast                            (0x001F1434)   /* map_sched_rr */
#define ip_ti_fac_ch_mt__tco__t_ast                            (0x001F14B4)   /* map_sched_rr */
#define ip_ti_fac_sawup_at__tco__t_ast                         (0x001F1534)   /* map_sched_rr */
#define ip_ti_fac_sawup_mt__tco__t_ast                         (0x001F15B4)   /* map_sched_rr */
#define ip_fac_thd_er__tco                                     (0x001E2294)   /* map_sched_rr */
#define ip_iga_lgrd_max_puc__n                                 (0x001D2ED9)   /* iga_puc_limit */
#define ip_iga_lgrd_max_puc_accin__n                           (0x001D2EDD)   /* iga_puc_limit */
#define ip_iga_max_puc__n                                      (0x001D2F85)   /* iga_puc_limit */
#define ip_iga_min_puc__n                                      (0x001D2FC9)   /* iga_puc_limit, iga_puc_deacc */
#define id_t_tco_puc_deacc__tco                                (0x001E148E)   /* iga_puc_deacc */
#define ip_t_ch_puc_deacc__iga_cat                             (0x001E3CAC)   /* iga_puc_deacc */
#define ip_nl_sp__n                                            (0x001D3CBB)   /* knk_ron_ad */
#define ip_nr_ip_maf__vo                                       (0x001E3690)   /* vo_cor_calc */
#define id_crlc_maf_diag__n                                    (0x001D18D2)   /* maf_diag */
#define ip_iga_tco_ch_at__tco__t_ast                           (0x001D35F8)   /* iga_tco_ch */
#define ip_iga_tco_ch_mt__tco__t_ast                           (0x001D3678)   /* iga_tco_ch */
#define ip_iga_tco_ch_is__tco__t_ast                           (0x001D3638)   /* iga_tco_ch */
#define ip_fac_iga_ch_2__tco__t_ast                            (0x001D27CE)   /* fac_iga_ch_2_calc */
#define id_t_ch_ti_cat_var__tco_st                             (0x001E1372)   /* ch_time_calc */
#define ip_t_ch_ti__tco_st__km_ctr                             (0x001E3CB4)   /* ch_time_calc */
#define id_t_iga_ch_cat_var__tco_st                            (0x001E1382)   /* ch_time_calc */
#define ip_t_iga_ch__tco_st__km_ctr                            (0x001F0310)   /* ch_time_calc */
#define id_t_ch_2_cat_var__tco_st                              (0x001E1362)   /* ch_2_time_calc */
#define ip_t_ch_2__tco_st__km_ctr                              (0x001E3C22)   /* ch_2_time_calc */
#define ip_t_max_diag_sap__tco_st__km_ct                       (0x001F0350)   /* sa_diag */
#define ip_t_max_diag_sav__tco_st__km_ct                       (0x001F0390)   /* sa_diag */
#define ip_tipr_cst__tco                                       (0x001F1E64)   /* tipr_calc */
#define ip_eoi_tipr__tco                                       (0x001D266B)   /* tipr_calc */
#define ip_t_vls_cycnr_afl_max__n__maf                         (0x001E03F1)   /* vls_diag */
#define ip_t_vls_cycnr_afr_max__n__maf                         (0x001E0431)   /* vls_diag */
#define ip_cps_dif_map__n__maf_cor                             (0x001E187C)   /* util_maf_corr_div_map */
#define id_deacc_n__n                                          (0x001D18EA)   /* iga_puc_limit */
#define ldpm_maf_5                                             (0x001D0094)   /* knk_ron_ad */
#define ip_tco_sub_inc__maf_kgh                                (0x001E048D)   /* tco_plaus_diag */
#define ip_pvs_ratio_hys_mon                                   (0x001F2D34)   /* pvs_ratio_mon */
#define ip_fac_t_dly__tco__tco_st                              (0x001D2BC5)   /* t_dly_tco_calc */
#define ldp_tam__temp_sub_ecf_ini                              (0x001D0884)
#define ldpm_tco_14                                            (0x001D097D)
#define ldp_tco__temp_sub_ecf_ini                              (0x001D087D)
#define ldpm_tco_st_10                                         (0x001D0986)
#define ip_ti_tco_wup__tco__tco_st                             (0x001E0EDE)
#define ip_ti_tco_wup_is__tco__tco_st                          (0x001E0EF6)
#define ip_temp_sub_ecf_ini__tco__tam                          (0x001E0639)
#define id_ecfpwm_igk_off__temp_cat                            (0x001D18F4)
#define id_n_hys_min_puc__vs__gear                             (0x001D1CFC)
#define id_n_hys_min_puc_dri__vs__gear                         (0x001D1D14)   /* b_FD9C_8 set */
#define id_lam_tco_min__tco_st                                 (0x001D1C9C)
#define id_t_max_ls__tco_st                                    (0x001D1E5D)
#define ldp_f3BD0C                                             (0x001D08D6)   /* opstate_amb_press_corr axis over (amb_press_norm >> 8) */
#define ip_ti_amp_cor__fac_amp                                 (0x001F13A4)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define ldp_n_grd__isapwm_d_is                                 (0x001D05A9)   /* isa_idle_pid_update axis over (eng_rpm_accel + 0x80) */
#define ip_isapwm_d_is__n_grd                                  (0x001D383E)   /* isa_idle_pid_update curve read into isapwm_d_is */
#define ldpm_n_dif_cor_2                                       (0x001D1122)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_neg_i_is__n_dif_kor                          (0x001E261C)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ip_isapwm_pos_i_is__n_dif_cor                          (0x001E262C)   /* isa_idle_pid_update curve added to isapwm_i_is */
#define ldp_n_dif_cor__isapwm_p_is                             (0x001D1134)   /* isa_idle_pid_update axis over isa_rpm_err_corr */
#define ip_isapwm_p_is__n_dif_cor                              (0x001D3848)   /* isa_idle_pid_update curve read into isapwm_p_is */
#define ldpm_tco_2                                             (0x001D0620)   /* teg_model_update axis over tco */
#define ip_lamb_ch_max_sa__tco                                 (0x001E2A4E)   /* teg_model_update curve, the lamb_ch upper limit */
#define ip_lamb_ch_min_sa__tco                                 (0x001E2A5E)   /* teg_model_update curve, the lamb_ch lower limit */
#define ldp_n__tps_max_tps_ratio_diag                          (0x001D0A85)   /* thr_pos_plaus_diag axis over n_32 */
#define ip_tps_max_tps_ratio_diag__n                           (0x001F2264)   /* thr_pos_plaus_diag curve, the tps_av_1_lo_u8/tps_av_2_lo_u8 limit */
#define ldpm_n_32_28                                           (0x001D01BD)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldpm_maf_sub_diag_1                                    (0x001D01CA)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define id_tco_sp_ect_acin__n__maf_sub                         (0x001D1ED7)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define id_tco_sp_ect__n__maf_sub                              (0x001D1E8F)   /* eng_thermal_rpm_limit map read into tco_sp */
#define ldp_n_32__ectpwm_add                                   (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define ldp_n__thd_er_is_diag                                  (0x001D171A)   /* eng_rough_run_segment_calc map axis over n_engine */
#define ldp_maf__thd_er_is_diag                                (0x001D08B5)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define ip_thd_er_is_diag__n__maf                              (0x001F1244)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define ldp_tco_sp__ectpwm_add                                 (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define id_ectpwm_add__n__tco_sp                               (0x001D18FA)   /* eng_thermal_rpm_limit map read into v_40181 */
#define ldp_tco_dif__ectpwm_p                                  (0x001D030B)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define ip_ectpwm_p__tco_dif                                   (0x001D2637)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define ip_ectpwm_i__tco_dif                                   (0x001D262F)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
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
#define ip_lam_i_is_2__n__maf                                  (0x001D38F4)   /* f_5BE52 map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ip_lam_i_is_1__n__maf                                  (0x001D38F0)   /* f_5BE52 map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p_is__n__maf                                (0x001D3938)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ldpm_n_32_30                                           (0x001D06B4)   /* lam_adapt_limits_update axis over n_32 */
#define ip_maf_ti_ad_max__n                                    (0x001D3AEE)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define ip_maf_ti_ad_min__n                                    (0x001D3AF4)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define ip_lam_pos_p_is__n__maf                                (0x001D397C)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ip_lam_i_2__n__maf                                     (0x001D38B0)   /* f_5BFEA map read (b_FD40_5 set), times c_lam_fac_i_2 */
#define ldpm_n_32_21                                           (0x001D0651)   /* lam_bank_trim_clamp_step axis over n_32 */
#define ip_maf_dly_ad_min__n                                   (0x001E2D06)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define ip_maf_dly_ad_max__n                                   (0x001E2CFA)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define ip_lam_i_1__n__maf                                     (0x001D3870)   /* f_5BFEA map read (b_FD40_5 clear), times c_lam_fac_i_1 */
#define ip_lam_neg_p__n__maf                                   (0x001D38F8)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_lam_fac_p */
#define ip_lam_pos_p__n__maf                                   (0x001D393C)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_lam_fac_p */
#define ldp_n_32__iga_ch_is                                    (0x001D04B7)   /* iga_corr_curve_update curve axis over n_32 */
#define ip_iga_ch_is__n                                        (0x001D2E01)   /* iga_corr_curve_update curve over n_32 */
#define ldpm_n_32_26                                           (0x001D0493)   /* iga_corr_curve_update map axis over n_32 */
#define ldpm_maf_10                                            (0x001D049C)   /* iga_corr_curve_update map axis over maf_hi8 */
#define ip_iga_ch__n__maf                                      (0x001D2D41)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define ip_iga_ch_cat_var__n__maf                              (0x001D2DC1)   /* iga_corr_curve_update map read */
#define ldp_tco_st__t_ch_dew_max                               (0x001D07C7)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define ip_t_ch_dew_max__tco_st                                (0x001E3CA2)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define ldpm_n_32_27                                           (0x001D079E)   /* opstate_fan_or_aux_req axis over n_32 */
#define ip_pvs_min_at_2_ef__n_32                               (0x001E0000)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define ip_pvs_min_at_3_ef__n_32                               (0x001E0005)   /* ... gear_ef 3 */
#define ip_pvs_min_at_4_ef__n_32                               (0x001E000A)   /* ... gear_ef 4 */
#define ip_pvs_min_at_5_ef__n_32                               (0x001E000F)   /* ... gear_ef 5 and 6 */
#define ip_pvs_min_at_1_ef__n_32                               (0x001D3E5B)   /* ... other gear_ef */
#define ip_pvs_min_mt_2_ef__n_32                               (0x001E0019)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define ip_pvs_min_mt_3_ef__n_32                               (0x001E001E)   /* ... gear 3 */
#define ip_pvs_min_mt_4_ef__n_32                               (0x001E0023)   /* ... gear 4 */
#define ip_pvs_min_mt_5_ef__n_32                               (0x001E0028)   /* ... gear 5 */
#define ip_pvs_min_mt_1_ef__n_32                               (0x001E0014)   /* ... other gear */
#define ldp_n_32__n_max_cycnr_diag                             (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define id_n_max_cycnr_diag__n                                 (0x001D1D37)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define ldp_tia__n_vim_tia                                     (0x001D074D)   /* disa_flap_ctrl_update axis over tia */
#define ip_n_vim_tia__tia                                      (0x001E3680)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define ldp_n_vim__pvs_fl_vim                                  (0x001D0B8E)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define id_pvs_fl_vim__n_vim                                   (0x001D1D8F)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define ldpm_n_vim_1                                           (0x001D0BA0)   /* disa_flap_ctrl_update y axis over v_411BC */
#define ldp_maf__vim_pl                                        (0x001D0BB2)   /* disa_flap_ctrl_update x axis over v_411BA */
#define id_vim_pl__n_vim__maf                                  (0x001D1F61)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define id_vim_fl__n_vim                                       (0x001D1F59)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define ldpm_n_32_6                                            (0x001D0632)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define ldp_tps_av__maf_1_diag                                 (0x001D1204)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define ip_maf_1_diag__n__tps_av                               (0x001E2AEE)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define id_saf_kgh_diag_min__n__maf                            (0x001D1DDF)   /* sa_diag_flow_fsm */
#define id_saf_kgh_diag_max__n__maf                            (0x001D1D9F)   /* sa_diag_flow_fsm */
#define ldpm_maf_kgh_6                                         (0x001D15A6)   /* f_5CD9E axis over maf_kgh */
#define ip_t_dly_puc__maf_kgh                                  (0x001E3DB4)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define ip_t_dly_sap__maf_kgh                                  (0x001E3DC4)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define ip_t_dly_hst__maf_kgh                                  (0x001E3D74)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define ip_fac_lam_dly__n__maf                                 (0x001E2180)   /* f_5CD9E map read */
#define ip_t_vls_cyc_afl_max__n__maf                           (0x001E0371)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ip_t_vls_cyc_afr_max__n__maf                           (0x001E03B1)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define ldp_n__o2_int_max_at                                   (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define ldp_maf__o2_int_max_at                                 (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over maf_high_byte */
#define id_o2_int_max_at__n__maf                               (0x001E127A)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define id_o2_int_max_mt__n__maf                               (0x001E12C2)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define ldp_vls_cat_o2_sum__o2_cat_int_m                       (0x001D1390)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define ip_o2_cat_int_max__vls_cat_o2_su                       (0x001D3CCF)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define ldpm_n_32_24                                           (0x001D02E7)
#define ldpm_n_32_22                                           (0x001D0355)
#define ldpm_cam_dif_ctl_x_1                                   (0x001D07D2)
#define ldpm_dly_ivvt_y_1                                      (0x001D07DB)
#define ldpm_n_32_47                                           (0x001D09CC)
#define ip_toil_max_ivvt_diag__n                               (0x001E1040)
#define ip_toil_min_ivvt_diag__n                               (0x001E1044)
#define ldp_vel_drift__ivvthpwm_cor_ad                         (0x001D008D)
#define id_ivvthpwm_cor_ad__vel_drift                          (0x001D1996)

/* from ee_records.c */
#define ldpm_n_15                                              (0x001D1242)
#define ip_maf_max_cyl_lam__n                                  (0x001D39FC)
#define ip_maf_max_cyl_lam_ad__n                               (0x001D3A02)
#define ip_maf_min_cyl_lam__n                                  (0x001D3A88)
#define ip_maf_min_cyl_lam_ad__n                               (0x001D3A8E)

/* from fault_monitor.c */
#define ip_gain_knk__n                                         (0x001D2CA5)

/* from fuel.c */
#define ldpm_n_2                                               (0x001D106E)
#define ldpm_maf_3                                             (0x001D17B8)
#define ip_ti_tco_2_is_ivvt__n__maf                            (0x001F199C)
#define ip_ti_tco_1_is_ivvt__n__maf                            (0x001F1654)
#define ldpm_n_11                                              (0x001D0B6C)
#define ldpm_maf_8                                             (0x001D17C6)
#define ip_ti_tco_2_pl_ivvt_1__n__maf                          (0x001F19E4)
#define ip_ti_tco_1_pl_ivvt_1__n__maf                          (0x001F169C)
#define ip_ti_tco_2_pl_ivvt_2__n__maf                          (0x001F1B64)
#define ip_ti_tco_1_pl_ivvt_2__n__maf                          (0x001F181C)
#define ldpm_ti_tot_2                                          (0x001D1570)
#define ip_soi_tco_2_is__n__ti                                 (0x001E00C9)
#define ip_soi_tco_1_is__n__ti                                 (0x001E0055)
#define ldpm_n_1                                               (0x001D157E)
#define ldpm_ti_tot_1                                          (0x001D1590)
#define ip_soi_tco_2_pl__n__ti                                 (0x001E00ED)
#define ip_soi_tco_1_pl__n__ti                                 (0x001E0079)
#define ldpm_tco_21                                            (0x001D01DF)
#define id_ti_tco_neg_wf__tco                                  (0x001D1F1F)
#define id_ti_tco_pos_wf__tco                                  (0x001D1F27)
#define ldpm_n_32_49                                           (0x001D01D6)
#define id_ti_inc_wf__n                                        (0x001E1506)
#define id_ti_dec_wf__n                                        (0x001E14F6)
#define ldp_tco_ex__n_ecf                                      (0x001D0711)
#define ip_n_ecf__tco_ex                                       (0x001D3C7E)
#define ldp_n_ecf__n_ecf_min_accin                             (0x001D00C2)
#define id_n_ecf_min_accin__n_ecf                              (0x001D1CDC)
#define tbl_ldpm_temp_mmv_sub_cat_1                            (0x001D0040)
#define ip_n_ecf_temp_cat__temp_cat                            (0x001D3C84)
#define ldp_vs__n_ecf_vs_cor                                   (0x001D0718)
#define ip_n_ecf_vs_cor__vs                                    (0x001D3C8A)
#define ldp_n_ecf_cor_fil__n_perc_ecf                          (0x001D0738)
#define ip_n_perc_ecf__n_ecf_cor_fil                           (0x001D3CAD)
#define ldp_ecfpwm_ecf__isapwm_ecf_add                         (0x001D05AE)
#define ip_isapwm_ecf_add__ecfpwm                              (0x001E25D8)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11F6)
#define ip_759C6                                               (0x001D39C6)

/* from load_model.c */
#define ldpm_n_32_16                                           (0x001D002CUL)
#define ldpm_n_32_10                                           (0x001D06BBUL)
#define ldpm_map_1                                             (0x001D1250UL)
#define id_map_grd_iga_tra__n                                  (0x001F2B84UL)
#define id_map_grd_tra_knk__n                                  (0x001F2B8CUL)
#define ip_maf_vo_1__map__n                                    (0x001E2D76UL)
#define ip_maf_vo_2__map__n                                    (0x001E2E36UL)
#define ip_maf_vo_3__map__n                                    (0x001E2EF6UL)
#define ip_maf_vo_4__map__n                                    (0x001E2FB6UL)
#define ip_maf_vo_5__map__n                                    (0x001E3076UL)
#define ip_maf_vo_6__map__n                                    (0x001E3136UL)
#define ip_maf_vo_7__map__n                                    (0x001E31F6UL)
#define ip_maf_vo_8__map__n                                    (0x001E32B6UL)

/* from opstate.c */
#define ldp_n_32__maf_mmv_pu                                   (0x001D06A4)
#define ip_maf_mmv_pu__n                                       (0x001D3AE0)
#define tbl_ldp_n_32__deacc_n                                  (0x001D0031)
#define ldpm_n_32_45                                           (0x001D0086)
#define id_t_slow_pu_iga__n                                    (0x001D1E63)
#define id_t_slow_pu_isa__n                                    (0x001D1E69)
#define id_isapwm_slow_pu__n                                   (0x001E123A)
#define ldpm_toil_3                                            (0x001D0036)
#define id_dly_st_ivvt__toil                                   (0x001D18EE)
#define ldpm_tco_st_6                                          (0x001D023A)
#define ip_cam_sp_add_in_ch_2_is_at__tco                       (0x001D2036)
#define ip_cam_sp_add_ex_ch_2_is_at__tco                       (0x001D1FF6)
#define ip_cam_sp_add_in_ch_2_is_mt__tco                       (0x001D2056)
#define ip_cam_sp_add_ex_ch_2_is_mt__tco                       (0x001D2016)
#define ip_cam_sp_add_cat_pl_ex__tco_st_                       (0x001D1FD6)
#define tbl_ldpm_tco_st_2                                      (0x001D0161)
#define ip_t_ch_2_n_sp__tco_st__km_ctr                         (0x001E3C62)
#define ldpm_tco_st_3                                          (0x001D02F9)
#define ip_dri_n_sp_add_ch_2__tco_st__km                       (0x001E1F1C)
#define ip_n_sp_add_ch_2__tco_st__km_ctr                       (0x001E35D4)
#define id_pvs_fl_ivvt__n                                      (0x001D1D7F)
#define id_pvs_fl__n                                           (0x001D1D6F)
#define ldpm_pvs_max_2                                         (0x001D0797)
#define ip_pvs_grd_max_neg_er__pvs_max                         (0x001D3E4F)
#define tbl_ldpm_n_32_16                                       (0x001D002C)
#define id_pvs_grd_iga_tra__n                                  (0x001D1D97)
#define ldpm_n_32_23                                           (0x001D0071)
#define id_pvs_grd_tra_knk__n                                  (0x001D1D9B)
#define ip_pvs_grd_max_pos_er__pvs_max                         (0x001D3E55)

/* from scheduler.c */
#define ldp_vs__fac_iga_tra_gear                               (0x001D0385)   /* vs axis (y) of ip_fac_iga_tra_gear__gear__vs */
#define ip_fac_iga_tra_gear__gear__vs                          (0x001D281E)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define ldpm_fac_amp_1                                         (0x001D1234UL)
#define ip_n_min_diag_sa__fac_amp                              (0x001D3CA1UL)
#define ip_maf_kgh_max_diag_sa__fac_amp                        (0x001E2D2EUL)
#define ip_maf_min_diag_sa__fac_amp                            (0x001D3A94UL)

/* from speed_limits.c */
#define ldpm_gear_3                                            (0x001D00DF)   /* axis over gear */
#define id_n_max_at__gear                                      (0x001D1D2C)   /* automatic: curve into n_max */
#define id_n_max_max_at__gear                                  (0x001D1D3B)   /* automatic: curve into n_max_max */
#define id_n_max_mt__gear                                      (0x001D1D47)   /* manual: curve into n_max */
#define id_n_max_max_mt__gear                                  (0x001D1D41)   /* manual: curve into n_max_max */
#define ldp_n_vs_cru__gear                                     (0x001D0B32)   /* axis over v_4082A */
#define id_gear__n_vs_cru                                      (0x001D1970)   /* curve: detected gear */
#define id_n_max_vs_max_at__gear                               (0x001E125E)   /* automatic: rpm ceiling curve */
#define id_n_max_vs_max_mt__gear                               (0x001E126A)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define ldp_ecfpwm_ecf__temp_ecf_up_1                          (0x001D083A)
#define ldp_ecfpwm_ecf__temp_ecf_up_2                          (0x001D0841)
#define ldp_saf_kgh__temp_sap_up                               (0x001D16D4)
#define ldpm_n_17                                              (0x001D0C98)
#define ldpm_maf_17                                            (0x001D0CAA)
#define ip_temp_sp_tco__n__maf                                 (0x001E05B1)
#define ip_temp_sp_toil__n__maf                                (0x001E05F1)
#define ldpm_temp_sp_toil_dif_1                                (0x001D0CD8)
#define ip_temp_fac_toil__temp_sp_toil_d                       (0x001E0549)
#define ip_temp_wall_fac_toil__temp_sp_t                       (0x001E06B5)
#define ip_crlc_fac_toil__tempsptoildif                        (0x001D24A4)
#define ip_crlc_wall_fac_toil__tmptoildi                       (0x001D24D8)
#define ldpm_maf_kgh_17                                        (0x001D0C86)
#define ip_temp_sub_puc_up_1__maf_kgh                          (0x001F0B8C)
#define ip_temp_sub_puc_up_2__maf_kgh                          (0x001F0B9C)
#define ip_temp_sub_wall_puc_up_1__maf_k                       (0x001F0DAC)
#define ip_temp_sub_wall_puc_up_2__maf_k                       (0x001F0DBC)
#define ldpm_fac_ti_dif_i_1                                    (0x001D085F)
#define ldpm_iga_dif_1                                         (0x001D086C)
#define ldpm_vs_17                                             (0x001D088B)
#define ldpm_maf_int_puc_temp_sub_1                            (0x001D0C74)
#define ldpm_maf_kgh_18                                        (0x001D0CBC)
#define ip_crlc_dew_wall_down__maf_kgh                         (0x001D2498)
#define ip_crlc_dew_wall_up__maf_kgh                           (0x001D249E)
#define ip_temp_fac_maf_fac_ti_dif__maf                        (0x001E04F9)
#define ip_temp_fac_maf_iga_dif__maf                           (0x001E0501)
#define ip_temp_fac_maf_vs__maf                                (0x001E0509)
#define ip_temp_wall_fac_maf_fac_ti_dif_                       (0x001E0665)
#define ip_temp_wall_fac_maf_iga_dif__ma                       (0x001E066D)
#define ip_temp_wall_fac_maf_vs__maf                           (0x001E0675)
#define ip_crlc_dec_puc_up_1__maf_int_pu                       (0x001E197C)
#define ip_crlc_dec_puc_up_2__maf_int_pu                       (0x001E199C)
#define ip_crlc_dec_up_1__n__maf                               (0x001E19BC)
#define ip_crlc_dec_up_2__n__maf                               (0x001E1A3C)
#define ip_crlc_inc_up_1__n__maf                               (0x001E1AD8)
#define ip_crlc_inc_up_2__n__maf                               (0x001E1B58)
#define ip_crlc_wall_dec_puc_up_1__maf_i                       (0x001E1BD8)
#define ip_crlc_wall_dec_puc_up_2__maf_i                       (0x001E1BF8)
#define ip_crlc_wall_dec_up_1__n__maf                          (0x001E1C18)
#define ip_crlc_wall_dec_up_2__n__maf                          (0x001E1C98)
#define ip_crlc_wall_inc_up_1__n__maf                          (0x001E1D18)
#define ip_crlc_wall_inc_up_2__n__maf                          (0x001E1D98)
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
#define ldpm_n_32_3                                            (0x001D05C6)   /* axis over n_32 */
#define ldpm_pvs_3                                             (0x001D1810)   /* axis over pvs */
#define ip_tps_sp_pvs__pvs__n                                  (0x001F24DC)   /* map, added to tps_sp_pvs_add_low_n */
#define ldpm_pvs_2                                             (0x001D114E)   /* axis over pvs */
#define ip_isapwm_pvs__pvs__n                                  (0x001E263C)   /* map, added to isapwm_pvs_add_low_n */

/* from vanos.c */
#define ip_td_pc__vb                                           (0x001F0924)   /* lv_ign_coil set */
#define ip_td_300__vb                                          (0x001F08F4)

/* from vanos_main.c */
#define id_sum_cam_ad__toil                                    (0x001D1E27)
#define ldpm_n_13                                              (0x001D0C32)
#define ldpm_maf_ivvt_1                                        (0x001D0C40)
#define ip_cam_sp_tco_2_in_is__n__maf_iv                       (0x001D236C)
#define ip_cam_sp_tco_1_in_is__n__maf_iv                       (0x001D2184)
#define ip_cam_sp_tco_2_ex_is__n__maf_iv                       (0x001D2278)
#define ip_cam_sp_tco_1_ex_is__n__maf_iv                       (0x001D2090)
#define ldpm_n_5                                               (0x001D0C10)
#define ip_cam_sp_tco_2_in_fl__n                               (0x001D235C)
#define ip_cam_sp_tco_1_in_fl__n                               (0x001D2174)
#define ip_cam_sp_tco_2_ex_fl__n                               (0x001D2268)
#define ip_cam_sp_tco_1_ex_fl__n                               (0x001D2080)
#define ldpm_maf_ivvt_2                                        (0x001D0C4E)
#define ip_cam_sp_tco_2_in_pl__n__maf_iv                       (0x001D2390)
#define ip_cam_sp_tco_1_in_pl__n__maf_iv                       (0x001D21A8)
#define ip_cam_sp_tco_2_ex_pl__n__maf_iv                       (0x001D229C)
#define ip_cam_sp_tco_1_ex_pl__n__maf_iv                       (0x001D20B4)
#define ldpm_n_32_50                                           (0x001D081F)
#define ldpm_toil_4                                            (0x001D0823)
#define ip_t_sum_min_ivvt_adc_in__n__toi                       (0x001E0352)
#define ip_t_sum_min_ivvt_rtd_in__n__toi                       (0x001E0368)
#define ip_t_sum_min_ivvt_rtd_ex__n__toi                       (0x001E035F)
#define ip_t_sum_min_ivvt_adc_ex__n__toi                       (0x001E0349)

/* promoted from the C sources */
#define ldpm_n_32_17                                           (0x001D01F7)
#define ip_accin_dly_2__n                                      (0x001E153A)
#define ldpm_cha_cdn_bat_1                                     (0x001D01FB)
#define ip_acin_n_sp_add_ccb__cha_cdn_ba                       (0x001E1546)
#define ip_dri_acin_n_sp_add_ccb__cha_cd                       (0x001E1EF8)
#define ip_dri_n_sp_add_cha_cdn_bat__cha                       (0x001E1F5C)
#define ip_n_sp_add_cha_cdn_bat__cha_cdn                       (0x001E3614)
#define ldp_pq_main_col__fco_map_cor                           (0x001D0470)
#define ip_fco_map_cor__pq_main_col                            (0x001E22C4)
#define ldpm_tqi_dif_1                                         (0x001D185A)
#define ip_tqi_dif_p__tqi_dif                                  (0x001F2814)
#define ip_tqi_dif_i__tqi_dif                                  (0x001F2804)
#define ldpm_tqi_lim_dif_1                                     (0x001D186C)
#define ip_tqi_lim_dif_p__tqi_lim_dif                          (0x001F2834)
#define ip_tqi_lim_dif_i__tqi_lim_dif                          (0x001F2824)
#define id_stop_dec_fsd__toil_max_ofs                          (0x1E1F)
#define ldp_maf_kgh__vls_cat_max_cycnr                         (0x001D189A)
#define ip_vls_cat_max_cycnr__maf_kgh                          (0x001E1161)
#define ldpm_n_32_9                                            (0x001D0900UL)
#define ip_ti_tco_pos_wf__n__tco                               (0x001E0E5EUL)
#define ip_ti_tco_neg_wf__n__tco                               (0x001E0DDEUL)
#define ip_ti_tco_neg_fast_wf__n__tco                          (0x001E0D9EUL)
#define ip_ti_tco_pos_fast_wf__n__tco                          (0x001E0E1EUL)
#define ldpm_maf_7                                             (0x001D0919UL)
#define ip_ti_fac_fast_wf__maf__n                              (0x001E0B39UL)
#define ip_ti_fac_neg_fast_wf__maf__n                          (0x001E0BB9UL)
#define ip_ti_fac_slow_wf__maf__n                              (0x001E0C39UL)
#define ip_ti_fac_neg_slow_wf__maf__n                          (0x001E0BF9UL)
#define ldpm_n_32_4                                            (0x001D067F)
#define ldp_iga_dif__maf_min_cop_ron                           (0x001D0691)
#define ip_maf_min_cop_ron__n__iga_dif                         (0x001D3A4C)
#define ldp_iga_dif__maf_min_cop                               (0x001D068A)
#define ip_maf_min_cop__n__iga_dif                             (0x001D3A10)
#define id_fac_ti_rpl__cycnr                                   (0x001D195CUL)
#define id_fac_ti_ris__cycnr                                   (0x001D194CUL)
#define ip_accin_dly_3__n                                      (0x001E1540)
#define ldp_vs__isapwm_vs_at                                   (0x001D0600)
#define ldp_n_dif__isapwm_vs_at                                (0x001D118E)
#define ip_isapwm_vs_at__vs__n_dif                             (0x001E28DC)
#define ldpm_n_32_11                                           (0x001D05D8)
#define ip_isapwm_sap__n                                       (0x001E277C)
#define ip_isapwm_sap_tra__n                                   (0x001E2784)
#define ldp_n_32__isapwm_n_sp_min                              (0x001D05C1)
#define ldp_n_sp_dif__isapwm_n_sp_min                          (0x001D1118)
#define ip_isapwm_n_sp_min__n__sp_dif_vb                       (0x001E25FC)
#define ldpm_tco_13                                            (0x001D0594)
#define ldpm_n_dif_ch_2_1                                      (0x001D10E4)
#define ip_isapwm_ch_2_n__tco__n_dif_ch_                       (0x001E2458)
#define ip_isapwm_dri_ch_2_n__tco__n_dif                       (0x001E2558)
#define ldp_iga_dif_ch_1__isapwm_ch_iga                        (0x001D059D)
#define ip_isapwm_ch_iga__tco__igadifch                        (0x001E24C8)
#define ip_isapwm_ch_dec__tco                                  (0x001E24B8)
#define ldp_n__fac_t_accin_inc                                 (0x001D0EF2)
#define ip_fac_t_accin_inc__n                                  (0x001E2278)
#define ldpm_pq_turb_sys_1                                     (0x001D0573)
#define ldpm_n_9                                               (0x001D10B0)
#define ip_isapwm_accin_n_maf__n__pq                           (0x001E230C)
#define ldpm_tq_accin_can_1                                    (0x001D0217)
#define ip_isapwm_accin_tra__n__tq_acc                         (0x001E233C)
#define ldpm_toil_6                                            (0x001D04C7)
#define ip_iga_cs_is_amt__toil                                 (0x001D2E1F)
#define ip_n_sp_add_cs_amt__toil                               (0x001E362C)
#define ip_iga_cs_is__toil                                     (0x001D2E19)
#define ip_n_sp_add_cs__toil                                   (0x001E3620)
#define id_dri_n_sp_min_vb__vb_mmv                             (0x001E1206)
#define id_n_sp_min_vb__vb_mmv                                 (0x001E1276)
#define ldpm_maf_iga_3                                         (0x001D107C)
#define ip_iga_tco_1_is_ivvt__n__maf                           (0x001D3470)
#define ip_iga_tco_2_is_ivvt__n__maf                           (0x001D35D4)
#define ldpm_n_14                                              (0x001D101A)
#define ldpm_maf_iga_2                                         (0x001D1044)
#define ip_iga_ron_98_pl_ivvt__n__maf                          (0x001D3315)
#define ip_iga_ron_91_pl_ivvt__n__maf                          (0x001D31D5)
#define ip_iga_tco_1_pl_ivvt__n__maf                           (0x001D3494)
#define ldpm_tco_24                                            (0x001D069F)
#define ip_maf_min_knk_ron__n__tco                             (0x001D3AC0)
#define ip_maf_min_knk__n__tco                                 (0x001D3AA0)
#define id_iga_dec_knk_1__n                                    (0x001E11F9)
#define id_iga_dec_knk_2__n                                    (0x001E11FF)
#define ip_iga_knk_diag_ron__n__maf                            (0x001D2E81)
#define ip_iga_knk_diag__n__maf                                (0x001D2E41)
#define id_fac_tra_n_cycnr_knk                                 (0x001D196C)
#define id_n_grd_max_knk__n                                    (0x001D1CEC)
#define id_cycnr_n_grd_tra_knk__n                              (0x001D18DA)
#define id_add_knk__n                                          (0x001E11E9)
#define id_iga_inc_knk__n                                      (0x001E120A)
#define id_maf_min_knk_ad__n                                   (0x001D1CA2)
#define id_maf_min_knk_ad_2__n                                 (0x001D1CB2)
#define ldpm_n_32_52                                           (0x001D03EE)
#define ip_fac_ron_inc__n                                      (0x001E2270)
#define ip_fac_ron_dec__n                                      (0x001E2268)
#define ldp_n_32__maf_min_er                                   (0x001D0698)
#define ip_maf_min_er__n_32                                    (0x001D3A9A)
#define ldp_n__thd_er_is                                       (0x001D1702)
#define ldp_maf__thd_er_is                                     (0x001D170C)
#define ip_thd_er_is__n__maf                                   (0x001F1214)
#define ldp_n_32__thd_at_er                                    (0x001D08A8)
#define ldpm_maf_2                                             (0x001D16F4)
#define ip_thd_at_er__n_32__maf                                (0x001F1184)
#define ldp_n_32__thd_mt_er                                    (0x001D08BA)
#define ip_thd_mt_er__n_32__maf                                (0x001F1264)
#define ldp_iga_mv_12__fac_thd_er_is                           (0x001D0418)
#define ip_fac_thd_er_is__iga_mv_12                            (0x001D2C13)
#define ldp_iga_ch_2__fac_thd_er_ch_2                          (0x001D040E)
#define ip_fac_thd_er_ch_2__iga_ch_2                           (0x001D2C0B)
#define ldp_iga_ch_3__fac_thd_er_ch_3                          (0x001D0413)
#define ip_fac_thd_er_ch_3__iga_ch_3                           (0x001D2C0F)
#define ldp_n_32__mis_fac_thd_iv_er                            (0x001D06DB)
#define ip_mis_fac_thd_iv_er__n_32                             (0x001E3396)
#define ldpm_n_32_32                                           (0x001D09EB)
#define ldp_maf__tors_0_mt_er                                  (0x001D09F2)
#define ip_tors_0_mt_er__n_32__maf                             (0x001F1ED4)
#define ip_tors_0_mt__n_32                                     (0x001F1EC8)
#define ldpm_n_32_33                                           (0x001D09F9)
#define ldp_maf__tors_1_at_er                                  (0x001D0A00)
#define ip_tors_1_at_er__n_32__maf                             (0x001F1F28)
#define ip_tors_1_at__n_32                                     (0x001F1F1C)
#define ldpm_n_32_34                                           (0x001D0A07)
#define ldp_maf__tors_1_mt_er                                  (0x001D0A0E)
#define ip_tors_1_mt_er__n_32__maf                             (0x001F1F7C)
#define ip_tors_1_mt__n_32                                     (0x001F1F70)
#define ldpm_n_32_35                                           (0x001D0A15)
#define ldp_maf__tors_2_at_er                                  (0x001D0A1C)
#define ip_tors_2_at_er__n_32__maf                             (0x001F1FD0)
#define ip_tors_2_at__n_32                                     (0x001F1FC4)
#define ldpm_n_32_36                                           (0x001D0A23)
#define ldp_maf__tors_2_mt_er                                  (0x001D0A2A)
#define ip_tors_2_mt_er__n_32__maf                             (0x001F2024)
#define ip_tors_2_mt__n_32                                     (0x001F2018)
#define ldpm_n_32_37                                           (0x001D0A31)
#define ldp_maf__tors_3_at_er                                  (0x001D0A38)
#define ip_tors_3_at_er__n_32__maf                             (0x001F2078)
#define ip_tors_3_at__n_32                                     (0x001F206C)
#define ldpm_n_32_38                                           (0x001D0A3F)
#define ldp_maf__tors_3_mt_er                                  (0x001D0A46)
#define ip_tors_3_mt_er__n_32__maf                             (0x001F20CC)
#define ip_tors_3_mt__n_32                                     (0x001F20C0)
#define ldpm_n_32_39                                           (0x001D0A4D)
#define ldp_maf__tors_4_at_er                                  (0x001D0A54)
#define ip_tors_4_at_er__n_32__maf                             (0x001F2120)
#define ip_tors_4_at__n_32                                     (0x001F2114)
#define ldpm_n_32_40                                           (0x001D0A5B)
#define ldp_maf__tors_4_mt_er                                  (0x001D0A62)
#define ip_tors_4_mt_er__n_32__maf                             (0x001F2174)
#define ip_tors_4_mt__n_32                                     (0x001F2168)
#define ldpm_n_32_41                                           (0x001D0A69)
#define ldp_maf__tors_5_at_er                                  (0x001D0A70)
#define ip_tors_5_at_er__n_32__maf                             (0x001F21C8)
#define ip_tors_5_at__n_32                                     (0x001F21BC)
#define ldpm_n_32_42                                           (0x001D0A77)
#define ldp_maf__tors_5_mt_er                                  (0x001D0A7E)
#define ip_tors_5_mt_er__n_32__maf                             (0x001F221C)
#define ip_tors_5_mt__n_32                                     (0x001F2210)
#define ldpm_n_32_31                                           (0x001D09DD)
#define ldp_maf__tors_0_at_er                                  (0x001D09E4)
#define ip_tors_0_at_er__n_32__maf                             (0x001F1E80)
#define ip_tors_0_at__n_32                                     (0x001F1E74)
#define ldpm_n_32_43                                           (0x001D0296)
#define ip_crlc_drv2_at_er__n_32                               (0x001E1AC8)
#define ip_fac_drv2_at_er__n_32                                (0x001E20D0)
#define ldpm_n_32_44                                           (0x001D029B)
#define ip_crlc_drv2_mt_er__n_32                               (0x001E1AD0)
#define ip_fac_drv2_mt_er__n_32                                (0x001E20D8)
#define ldp_n_32__fac_er                                       (0x001D035C)
#define ldp_maf__fac_er                                        (0x001D0363)
#define ip_fac_er__n__maf                                      (0x001D27AA)
#define ldp_n_32__fac_igcfb                                    (0x001D038C)
#define ldp_maf__fac_igcfb                                     (0x001D0393)
#define ip_fac_igcfb__n__maf                                   (0x001D2842)
#define ldp_n_32__mis_a_fac                                    (0x001D06CD)
#define ldp_maf__mis_a_fac                                     (0x001D06D4)
#define ip_mis_a_fac__n__maf                                   (0x001D3AFA)
#define ldp_temp_sub_cat__mis_a_obd                            (0x001D0B40)
#define id_mis_a_obd_cat__temp_sub_cat                         (0x001D1CCC)
#define cal_ldpm_n_7                                           (0x001D0E20UL)
#define cal_ldpm_maf_4                                         (0x001D03B6UL)
#define ip_vls_sp_dly__n__maf                                  (0x001E11A9UL)
#define ldpm_vls_dif_dly_i_1                                   (0x001D07EBUL)
#define ip_t_dly_p__vls_dif_dly_i                              (0x001E3D9CUL)
#define ip_t_dly_i__vls_dif_dly_i                              (0x001E3D84UL)
#define ldpm_maf_kgh_3                                         (0x001D0CCAUL)
#define ip_fac_dly_p__maf_kgh                                  (0x001E20C4UL)
#define ip_crlc_dly_i__maf_kgh                                 (0x001E1ABCUL)
#define ldp_maf_kgh__vls_down_crlc                             (0x001D0BC0UL)
#define id_vls_down_crlc__maf_kgh                              (0x001D1F91UL)
#define ip_maf_lam_dly_i_max__n                                (0x001E2D52UL)
#define ip_maf_lam_dly_i_min__n                                (0x001E2D5EUL)
#define ldpm_vls_down_1                                        (0x001D075C)
#define ip_o2_cat_1__vls_down_1                                (0x001D3CC3)
#define ip_o2_cat_2__vls_down_2                                (0x001D3CC9)
#define ldp_cat_diag__fac_cat_diag                             (0x001D0D64)
#define ip_fac_cat_dly__cat_diag                               (0x001E2080)
#define ldpm_n_32_29                                           (0x001D066F)
#define ip_maf_lam_cat_min__n                                  (0x001E2D46)
#define ip_maf_lam_cat_max__n                                  (0x001E2D3A)
#define ldp_tam_dew_up__t_on_dew_up                            (0x001D0808UL)
#define ip_t_on_dew_up__tam_dew                                (0x001E02A3UL)
#define ldp_tam_dew_down__t_on_dew_down                        (0x001D0801UL)
#define ip_t_on_dew_down__tam_dew                              (0x001E029DUL)
#define cal_ldpm_maf_11                                        (0x001D08CD)
#define ip_ti_cop_nr_1_1__n__maf                               (0x001E07B3)
#define ip_ti_cop_nr_2_1__n__maf                               (0x001E0853)
#define ip_ti_cop_nr_3_1__n__maf                               (0x001E08F3)
#define ip_ti_cop_nr_4_1__n__maf                               (0x001E0993)
#define ip_ti_cop_nr_5_1__n__maf                               (0x001E0A33)
#define ip_ti_cop_nr_1_2__n__maf                               (0x001E0803)
#define ip_ti_cop_nr_2_2__n__maf                               (0x001E08A3)
#define ip_ti_cop_nr_3_2__n__maf                               (0x001E0943)
#define ip_ti_cop_nr_4_2__n__maf                               (0x001E09E3)
#define ip_ti_cop_nr_5_2__n__maf                               (0x001E0A83)
#define ip_ti_add_cop_step_2__n__maf                           (0x001E0703)
#define ldpm_n_3                                               (0x001D1610UL)
#define ldpm_maf_12                                            (0x001D0815UL)
#define ip_t_seg_grd_st_2_aj__n__maf                           (0x001F078EUL)
#define ip_t_seg_grd_end_aj__n                                 (0x001F073EUL)
#define ip_t_seg_grd_st_1_aj__n__maf                           (0x001F0752UL)
#define cal_ldpm_gear_1                                        (0x001D00F1UL)
#define id_t_dly_iga_aj_at__gear                               (0x001D1E2DUL)
#define id_t_max_aj_at__gear                                   (0x001D1E45UL)
#define id_t_iga_inc_aj_at__gear                               (0x001D1E39UL)
#define id_t_dly_iga_aj_mt__gear                               (0x001D1E33UL)
#define id_t_max_aj_mt__gear                                   (0x001D1E4BUL)
#define id_t_iga_inc_aj_mt__gear                               (0x001D1E3FUL)
#define ldpm_n_32_2                                            (0x001D007DUL)
#define id_iga_lgrd_st_aj__n                                   (0x001D198EUL)
#define ldpm_n_32_53                                           (0x001D048AUL)
#define ldpm_maf_19                                            (0x001D0F52UL)
#define ip_iga_aj_ron_98__n__maf                               (0x001D2D0DUL)
#define ip_iga_aj_ron_91__n__maf                               (0x001D2CDDUL)
#define ldp_n_32__pvs_av_lih_max                               (0x001D0781UL)
#define ip_pvs_av_lih_max__n                                   (0x001E36BAUL)
#define ip_cppwm_min__n__maf                                   (0x001E169CUL)
#define ip_cppwm_min_cat_var__n__maf                           (0x001E178CUL)
#define id_pvs_av_mon2__idx                                    (0x001D1D5BUL)
#define id_pvs_cru_mon2__idx                                   (0x001D1D65UL)
#define id_n_32_mon2__idx                                      (0x001D1CD2UL)
#define id_tqi_msr_mon2__idx                                   (0x001D1F45UL)
#define id_tqi_amt_mon2__idx                                   (0x001D1F3BUL)
#define id_tqi_sp_mon2__idx                                    (0x001D1F4FUL)
#define id_t_tqi_mon2__idx                                     (0x001D1E75UL)
#define id_tco_mon2__idx                                       (0x001D1E85UL)
#define id_maf_mon2__idx                                       (0x001D1CC2UL)
#define id_iga_igc_mon2__idx                                   (0x001D1984UL)
#define id_iga_egr_mon2__idx                                   (0x001D197AUL)
#define id_t_iga_ch_mon2__idx                                  (0x001E1392UL)
#define id_abc_tqi_av_mon2__idx                                (0x001D18BEUL)
#define id_abc_tqi_n_max_mon2__idx                             (0x001D18C8UL)
#define id_state_iv_mon2__idx                                  (0x001E134EUL)
#define id_sf_1_mon2__idx                                      (0x001E1326UL)
#define id_sf_2_mon2__idx                                      (0x001E133AUL)
#define ldp_n_32_mon__tqi_max_mon2                             (0x001F2C23UL)
#define ldp_pvs_max_mon__tqi_max_mon2                          (0x001F2C2CUL)
#define ip_tq_max_mon2                                         (0x001E10A1UL)
#define ldp_n_32_mon__tq_loss_mon2                             (0x001F2BFFUL)
#define ldp_tco_mon__tq_loss_mon2                              (0x001F2C08UL)
#define ip_tq_loss_mon2                                        (0x001E1061UL)
#define ldp_n_32__iga_ref_mon2                                 (0x001D0521UL)
#define ldp_maf__iga_ref_mon2                                  (0x001D052AUL)
#define ip_iga_ref_mon2                                        (0x001D3195UL)
#define ldp_iga_dif_av__eff_iga_mon2                           (0x001D0314UL)
#define ip_eff_iga_mon2                                        (0x001D263FUL)
#define ldp_n_32__tqi_ref_mon2                                 (0x001D0AE9UL)
#define ldp_maf__tqi_ref_mon2                                  (0x001D0AFAUL)
#define ip_tqi_ref_mon2                                        (0x001E1121UL)
#define ldp_n_32__tqi_dif_max_mon2                             (0x001D0ACDUL)
#define ldp_tqi_sp__tqi_dif_max_mon2                           (0x001D0AD2UL)
#define ip_tqi_dif_max_mon2                                    (0x001E10E1UL)
#define ldp_tco__map_ini_ast_ofs                               (0x06C8)
#define ip_map_ini_ast__tco_ofs                                (0x338E)
#define ldpm_n_21                                              (0x001D01EF)
#define ldpm_pvs_cru_1                                         (0x001D01F3)
#define ip_ac_neg_cru_ac__n__pvs_cru                           (0x001E1516)
#define ip_ac_neg_cru_resu__n__pvs_cru                         (0x001E1528)
#define ldpm_t_ctl_cru_1                                       (0x001D034F)
#define ip_fac_ctl_cru_deacc__t_ctl_cru                        (0x001D2782)
#define ip_fac_ctl_cru_rest__t_ctl_cru                         (0x001D2787)
#define ip_fac_ctl_cc_cru_ac__t_ctl_cru                        (0x001D2773)
#define ip_fac_ctl_cru_ac__t_ctl_cru                           (0x001D277D)
#define ip_fac_ctl_cc_cru_deacc__tctlcru                       (0x001D2778)
#define ldpm_vs_sp_dif_cru_1                                   (0x001D0E32)
#define ip_fac_lgrd_cru_tip__vs_sp_dif                         (0x001D2A73)
#define ip_fac_lgrd_cru_rest__vs_sp_dif                        (0x001D2A6E)
#define ldp_vs_fil__pvs_max_cru                                (0x001D14C4)
#define ip_pvs_max_cru__vs_fil                                 (0x001E3A50)
#define ldpm_vs_sp_cru_1                                       (0x001D0EA8)
#define ldp_vs_dif_cru                                         (0x001D0EB4)
#define ip_t_rst_cru__vs_sp_cru                                (0x001F06B4)
#define ip_fac_prop_cru__vs_sp_cru__vs_d                       (0x001E2240)
#define ip_pvs_min_set_cru__vs_sp_cru                          (0x001E3A58)
#define ldp_n_32                                               (0x001D0788)
#define ip_pvs_dec_cru__n_32                                   (0x001E3A26)
#define id_n_max_cycnr__vs                                     (0x001D1D32UL)
#define ldpm_pvs_max_1                                         (0x001D13FA)
#define ldpm_n_32_25                                           (0x001D078E)
#define ip_pvs_dif_cr_neg__pvs_max__n                          (0x001D3D27)
#define ip_pvs_dif_neg_fac__pvs_max__n                         (0x001D3D87)
#define ldp_tps_dif_mtcpwm_p                                   (0x001D1358UL)
#define ip_mtcpwm_p__tps_dif                                   (0x001E3544UL)
#define ldp_tps_dif_mtcpwm_i                                   (0x001D1334UL)
#define ip_mtcpwm_i__tps_dif                                   (0x001E3534UL)
#define ldp_tps_av_lih_dif__mtcpwm_i_fac                       (0x001D1346UL)
#define ip_mtcpwm_i_fac__tps_av_lih_dif                        (0x001D3C6EUL)
#define ldp_tps_dif_grd_mtcpwm_d                               (0x001D1322UL)
#define ip_mtcpwm_d__tps_dif_grd                               (0x001E3524UL)
#define ldp_tps_sp_lih_dif__mtcpwm_add                         (0x001D12EEUL)
#define ip_mtcpwm_add__tps_sp_lih_dif                          (0x001E34F4UL)
#define ldp_vb_mtcpwm_vb_fac                                   (0x001D0708UL)
#define ip_mtcpwm_vb_fac__vb                                   (0x001D3C76UL)
#define ldpm_n_4                                               (0x001D0FDE)
#define ldpm_maf_iga_1                                         (0x001D1000)
#define ip_iga_optm_tco_2__n__maf                              (0x001D30A5)
#define ip_iga_optm_tco_1__n__maf                              (0x001D2FE5)
#define ldp_maf__tqi_maf                                       (0x001D0AD7)
#define ip_tqi_maf__n__maf                                     (0x001F2844)
#define ldpm_n_32_7_ofs                                        (0x0268)
#define ldpm_maf_1_ofs                                         (0x0273)
#define ip_cppwm_max__n__maf_ofs                               (0x15AC)

#define ldpm_maf_11                                            (0x001D0833)   /* tco_plaus_diag */
#define TB_f42B2C_1                                            (0x001E0481)   /* tco_plaus_diag */
#define TB_f42B2C_2                                            (0x001E0487)   /* tco_plaus_diag */
#endif
