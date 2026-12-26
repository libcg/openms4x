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
#define AX_v_408A6                                             (0x001D14A0)   /* idle_torque_reserve_calc */
#define TB_v_408C6                                             (0x001E3A30)   /* idle_torque_reserve_calc */
#define AX_v_41008                                             (0x001D0EBE)   /* idle_torque_reserve_calc */
#define AX_v_40080                                             (0x001D03CA)   /* idle_torque_reserve_calc */
#define TB_v_401EC                                             (0x001D2ADC)   /* idle_torque_reserve_calc: map over pvs_cor_rpl x v_40080 */
#define AX_v_4086E                                             (0x001D0E9E)   /* idle_torque_reserve_calc */
#define TB_x_E2F6                                              (0x001D2AD8)   /* idle_torque_reserve_calc */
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
#define TB_f3BD0C                                              (0x001F13A4)   /* opstate_amb_press_corr curve read into ov_ti_amp_cor */
#define TB_f317D8_1                                            (0x001D0209)   /* isa_adapt_limit_diag axis over v_4086F */
#define TB_f317D8_2                                            (0x001F28CC)   /* isa_adapt_limit_diag curve, the tqi_min_isa_diag limit */
#define TB_f317D8_3                                            (0x001F28C4)   /* isa_adapt_limit_diag curve, the tqi_max_isa_diag limit */
#define TB_f31C86_1                                            (0x001D05A9)   /* isa_pwm_ctrl_update axis over (eng_rpm_accel + 0x80) */
#define TB_f31C86_2                                            (0x001D383E)   /* isa_pwm_ctrl_update curve read into isapwm_d_is */
#define TB_f31C86_3                                            (0x001D1122)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_4                                            (0x001E261C)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_5                                            (0x001E262C)   /* isa_pwm_ctrl_update curve added to v_40856 */
#define TB_f31C86_6                                            (0x001D1134)   /* isa_pwm_ctrl_update axis over isa_rpm_err_corr */
#define TB_f31C86_7                                            (0x001D3848)   /* isa_pwm_ctrl_update curve read into isapwm_p_is */
#define TB_f16C0A_1                                            (0x001D0620)   /* teg_model_update axis over tco */
#define TB_f16C0A_2                                            (0x001E2A4E)   /* teg_model_update curve, the lamb_ch upper limit */
#define TB_f16C0A_3                                            (0x001E2A5E)   /* teg_model_update curve, the lamb_ch lower limit */
#define TB_f1201A_1                                            (0x001D0A85)   /* thr_pos_plaus_diag axis over n_32 */
#define TB_f1201A_2                                            (0x001F2264)   /* thr_pos_plaus_diag curve, the x_E156/x_E158 limit */
#define TB_f293DC_1                                            (0x001D01BD)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f293DC_2                                            (0x001D01CA)   /* eng_thermal_rpm_limit map axis over maf_sub_diag >> 8 */
#define TB_f293DC_3                                            (0x001D1ED7)   /* eng_thermal_rpm_limit map read into tco_sp (cfg_can_egs_present set) */
#define TB_f293DC_4                                            (0x001D1E8F)   /* eng_thermal_rpm_limit map read into tco_sp */
#define TB_f293DC_5                                            (0x001D0047)   /* eng_thermal_rpm_limit map axis over n_32 */
#define TB_f29A00_1                                            (0x001D171A)   /* eng_rough_run_segment_calc map axis over n_engine */
#define TB_f29A00_2                                            (0x001D08B5)   /* eng_rough_run_segment_calc map axis over maf_hi8 */
#define TB_f29A00_3                                            (0x001F1244)   /* eng_rough_run_segment_calc map read into v_40800[cyl_idx_knock] */
#define TB_f293DC_6                                            (0x001D0050)   /* eng_thermal_rpm_limit map axis over tco_sp */
#define TB_f293DC_7                                            (0x001D18FA)   /* eng_thermal_rpm_limit map read into v_40181 */
#define TB_f293DC_8                                            (0x001D030B)   /* eng_thermal_rpm_limit axis over (v_40183 + 0x80) */
#define TB_f293DC_9                                            (0x001D2637)   /* eng_thermal_rpm_limit curve read into ectpwm_tco_p */
#define TB_f293DC_10                                           (0x001D262F)   /* eng_thermal_rpm_limit curve added to ectpwm_tco_i */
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
#define TB_f5BE52_1                                            (0x001D38F4)   /* f_5BE52 map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5BE52_2                                            (0x001D38F0)   /* f_5BE52 map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BE52_3                                            (0x001D3938)   /* f_5BE52 map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5CA2E_1                                            (0x001D06B4)   /* lam_adapt_limits_update axis over n_32 */
#define TB_f5CA2E_2                                            (0x001D3AEE)   /* lam_adapt_limits_update upper maf_hi8 bound curve */
#define TB_f5CA2E_3                                            (0x001D3AF4)   /* lam_adapt_limits_update lower maf_hi8 bound curve */
#define TB_f5BE52_4                                            (0x001D397C)   /* f_5BE52 map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5BFEA_1                                            (0x001D38B0)   /* f_5BFEA map read (b_FD40_5 set), times c_70BB7 */
#define TB_f5A376_1                                            (0x001D0651)   /* lam_bank_trim_clamp_step axis over n_32 */
#define TB_f5A376_2                                            (0x001E2D06)   /* lam_bank_trim_clamp_step curve: maf at or above it */
#define TB_f5A376_3                                            (0x001E2CFA)   /* lam_bank_trim_clamp_step curve: maf at or below it */
#define TB_f5BFEA_2                                            (0x001D3870)   /* f_5BFEA map read (b_FD40_5 clear), times c_70BB6 */
#define TB_f5BFEA_3                                            (0x001D38F8)   /* f_5BFEA map read (b_FDAE_10 set, b_FDAE_11 clear), times c_70BB8 */
#define TB_f5BFEA_4                                            (0x001D393C)   /* f_5BFEA map read (b_FDAE_10 clear, b_FDAE_11 set), times c_70BB8 */
#define TB_f5DA6A_1                                            (0x001D04B7)   /* iga_corr_curve_update curve axis over n_32 */
#define TB_f5DA6A_2                                            (0x001D2E01)   /* iga_corr_curve_update curve over n_32 */
#define TB_f5DA6A_3                                            (0x001D0493)   /* iga_corr_curve_update map axis over n_32 */
#define TB_f5DA6A_4                                            (0x001D049C)   /* iga_corr_curve_update map axis over maf_hi8 */
#define TB_f5DA6A_5                                            (0x001D2D41)   /* iga_corr_curve_update map read (b_FD9C_3 set) */
#define TB_f5DA6A_6                                            (0x001D2DC1)   /* iga_corr_curve_update map read */
#define TB_f5DD0E_1                                            (0x001D07C7)   /* iga_overrun_and_phase_ctrl axis over tco_st */
#define TB_f5DD0E_2                                            (0x001E3CA2)   /* iga_overrun_and_phase_ctrl curve, compared with t_ast */
#define TB_f297F6_1                                            (0x001D079E)   /* opstate_fan_or_aux_req axis over n_32 */
#define TB_f297F6_2                                            (0x001E0000)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 set, gear_ef 2 */
#define TB_f297F6_3                                            (0x001E0005)   /* ... gear_ef 3 */
#define TB_f297F6_4                                            (0x001E000A)   /* ... gear_ef 4 */
#define TB_f297F6_5                                            (0x001E000F)   /* ... gear_ef 5 and 6 */
#define TB_f297F6_6                                            (0x001D3E5B)   /* ... other gear_ef */
#define TB_f297F6_7                                            (0x001E0019)   /* opstate_fan_or_aux_req curve into ov_pvs_min_ef, b_FD9C_0 clear, gear 2 */
#define TB_f297F6_8                                            (0x001E001E)   /* ... gear 3 */
#define TB_f297F6_9                                            (0x001E0023)   /* ... gear 4 */
#define TB_f297F6_10                                           (0x001E0028)   /* ... gear 5 */
#define TB_f297F6_11                                           (0x001E0014)   /* ... other gear */
#define TB_f3A296_1                                            (0x001D00EC)   /* opstate_rpm_window_fsm axis over n_32 */
#define TB_f3A296_2                                            (0x001D1D37)   /* opstate_rpm_window_fsm curve into v_403F3 */
#define TB_f2FED6_1                                            (0x001D074D)   /* disa_flap_ctrl_update axis over tia */
#define TB_f2FED6_2                                            (0x001E3680)   /* disa_flap_ctrl_update n_engine correction curve (0x400 = none) */
#define TB_f2FED6_3                                            (0x001D0B8E)   /* disa_flap_ctrl_update y axis over the corrected speed */
#define TB_f2FED6_4                                            (0x001D1D8F)   /* disa_flap_ctrl_update curve compared with x_E34B */
#define TB_f2FED6_5                                            (0x001D0BA0)   /* disa_flap_ctrl_update y axis over v_411BC */
#define TB_f2FED6_6                                            (0x001D0BB2)   /* disa_flap_ctrl_update x axis over v_411BA */
#define TB_f2FED6_7                                            (0x001D1F61)   /* disa_flap_ctrl_update map: nonzero sets lv_vim */
#define TB_f2FED6_8                                            (0x001D1F59)   /* disa_flap_ctrl_update curve: nonzero sets lv_vim */
#define TB_f1A8BA_1                                            (0x001D0632)   /* tps_dual_ch_plaus_diag axis over n_32 */
#define TB_f1A8BA_2                                            (0x001D1204)   /* tps_dual_ch_plaus_diag axis over tps_av_1_u16 / tps_av_2_u16 (times 4) */
#define TB_f1A8BA_3                                            (0x001E2AEE)   /* tps_dual_ch_plaus_diag map, the channel airflow model */
#define TB_f13876_3                                            (0x001D1DDF)   /* sa_diag_flow_fsm */
#define TB_f13876_4                                            (0x001D1D9F)   /* sa_diag_flow_fsm */
#define TB_f5CD9E_1                                            (0x001D15A6)   /* f_5CD9E axis over maf_kgh */
#define TB_f5CD9E_2                                            (0x001E3DB4)   /* f_5CD9E curve (lv_cat_afr_puc_1 / lv_cat_afr_puc_2) */
#define TB_f5CD9E_3                                            (0x001E3DC4)   /* f_5CD9E curve (lv_cat_afr_sap_1, 11 / 12, 10) */
#define TB_f5CD9E_4                                            (0x001E3D74)   /* f_5CD9E curve (lv_cat_afr_hst_1 / lv_cat_afr_hst_2) */
#define TB_f5CD9E_5                                            (0x001D0E20)   /* f_5CD9E map axis over n_engine */
#define TB_f5CD9E_6                                            (0x001D03B6)   /* f_5CD9E map axis over x_E33B */
#define TB_f5CD9E_7                                            (0x001E2180)   /* f_5CD9E map read */
#define TB_f1EC24_1                                            (0x001D082A)   /* lam_cat_osc_ratio_eval axis over n_32 */
#define TB_f1EC24_2                                            (0x001D163E)   /* lam_cat_osc_ratio_eval axis over maf */
#define TB_f1EC24_3                                            (0x001E0371)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EC24_4                                            (0x001E03B1)   /* lam_cat_osc_ratio_eval map u8 (bank lean/rich) */
#define TB_f1EEBE_1                                            (0x001D00F8)   /* lam_cat_osc_thresh_calc axis over n_32 */
#define TB_f1EEBE_2                                            (0x001D00FF)   /* lam_cat_osc_thresh_calc axis over x_E33B */
#define TB_f1EEBE_3                                            (0x001E127A)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 set */
#define TB_f1EEBE_4                                            (0x001E12C2)   /* lam_cat_osc_thresh_calc map, b_FD9C_0 clear */
#define TB_f1EEBE_5                                            (0x001D1390)   /* lam_cat_osc_thresh_calc axis over high word of vls_cat_o2_sum_long */
#define TB_f1EEBE_6                                            (0x001D3CCF)   /* lam_cat_osc_thresh_calc curve, divisor for o2_cat_quo */

/* from camctl.c */
#define TB_f34C8C_1                                            (0x001D02E7)
#define TB_f34C8C_2                                            (0x001D02F0)
#define TB_f34C8C_3                                            (0x001D0355)
#define TB_f34C8C_4                                            (0x001D07D2)
#define TB_f34C8C_5                                            (0x001D07DB)
#define TB_f34C8C_6                                            (0x001D09CC)
#define TB_f34C8C_7                                            (0x001E1040)
#define TB_f34C8C_8                                            (0x001E1044)
#define TB_f34C8C_9                                            (0x001D008D)
#define TB_f34C8C_10                                           (0x001D1996)
#define TB_f34C8C_11                                           (0x001D0605)

/* from ee_records.c */
#define TB_215D2_AX                                            (0x001D1242)
#define TB_215D2_C1                                            (0x001D39FC)
#define TB_215D2_C2                                            (0x001D3A02)
#define TB_215D2_C3                                            (0x001D3A88)
#define TB_215D2_C4                                            (0x001D3A8E)

/* from fault_monitor.c */
#define TB_f369DA_0                                            (0x001D0477)   /* n_32 axis */
#define TB_f369DA_1                                            (0x001D3CBB)
#define TB_f369DA_2                                            (0x001D2CA5)

/* from fuel.c */
#define TB_f441EC_0                                            (0x001D106E)
#define TB_f441EC_1                                            (0x001D17B8)
#define TB_f441EC_2                                            (0x001F199C)
#define TB_f441EC_3                                            (0x001F1654)
#define TB_f441EC_4                                            (0x001D0B6C)
#define TB_f441EC_5                                            (0x001D17C6)
#define TB_f441EC_6                                            (0x001F19E4)
#define TB_f441EC_7                                            (0x001F169C)
#define TB_f441EC_8                                            (0x001F1B64)
#define TB_f441EC_9                                            (0x001F181C)
#define TB_f441EC_10                                           (0x001D1570)
#define TB_f441EC_11                                           (0x001E00C9)
#define TB_f441EC_12                                           (0x001E0055)
#define TB_f441EC_13                                           (0x001D157E)
#define TB_f441EC_14                                           (0x001D1590)
#define TB_f441EC_15                                           (0x001E00ED)
#define TB_f441EC_16                                           (0x001E0079)
#define TB_f441EC_17                                           (0x001D01DF)
#define TB_f441EC_18                                           (0x001D1F1F)
#define TB_f441EC_19                                           (0x001D1F27)
#define TB_f441EC_20                                           (0x001D01D6)
#define TB_f441EC_21                                           (0x001E1506)
#define TB_f441EC_22                                           (0x001E14F6)
#define TB_f1F0AE_1                                            (0x001D0711)
#define TB_f1F0AE_2                                            (0x001D3C7E)
#define TB_f1F0AE_3                                            (0x001D00C2)
#define TB_f1F0AE_4                                            (0x001D1CDC)
#define TB_f1F0AE_5                                            (0x001D0040)
#define TB_f1F0AE_6                                            (0x001D3C84)
#define TB_f1F0AE_7                                            (0x001D0718)
#define TB_f1F0AE_8                                            (0x001D3C8A)
#define TB_f1F0AE_9                                            (0x001D0738)
#define TB_f1F0AE_10                                           (0x001D3CAD)
#define TB_f1F0AE_11                                           (0x001D05AE)
#define TB_f1F0AE_12                                           (0x001E25D8)

/* from lambda_limits.c */
#define ldp_751F6                                              (0x001D11F6)
#define ip_759C6                                               (0x001D39C6)

/* from load_model.c */
#define F_1D_002C                                              (0x001D002CUL)
#define F_1D_06BB                                              (0x001D06BBUL)
#define F_1D_1250                                              (0x001D1250UL)
#define F_1F_2B84                                              (0x001F2B84UL)
#define F_1F_2B8C                                              (0x001F2B8CUL)
#define F_MAP1                                                 (0x001E2D76UL)
#define F_MAP2                                                 (0x001E2E36UL)
#define F_MAP3                                                 (0x001E2EF6UL)
#define F_MAP4                                                 (0x001E2FB6UL)
#define F_MAP5                                                 (0x001E3076UL)
#define F_MAP6                                                 (0x001E3136UL)
#define F_MAP7                                                 (0x001E31F6UL)
#define F_MAP8                                                 (0x001E32B6UL)

/* from opstate.c */
#define TB_f2A3EC_1                                            (0x001D06A4)
#define TB_f2A3EC_2                                            (0x001D3AE0)
#define TB_f2A3EC_3                                            (0x001D0031)
#define TB_f2A3EC_4                                            (0x001D18EA)
#define TB_f2A3EC_5                                            (0x001D0F7C)
#define TB_f2A3EC_6                                            (0x001D2F85)
#define TB_f2A3EC_7                                            (0x001D2EDD)
#define TB_f2A3EC_8                                            (0x001D2ED9)
#define TB_f2A3EC_9                                            (0x001D0086)
#define TB_f2A3EC_10                                           (0x001D1E63)
#define TB_f2A3EC_11                                           (0x001D1E69)
#define TB_f2A3EC_12                                           (0x001E123A)
#define TB_f2A3EC_13                                           (0x001D0036)
#define TB_f2A3EC_14                                           (0x001D18EE)
#define TB_f2A3EC_15                                           (0x001D023A)
#define TB_f2A3EC_16                                           (0x001D0C06)
#define TB_f2A3EC_17                                           (0x001D2036)
#define TB_f2A3EC_18                                           (0x001D1FF6)
#define TB_f2A3EC_19                                           (0x001D2056)
#define TB_f2A3EC_20                                           (0x001D2016)
#define TB_f2A3EC_21                                           (0x001D1FD6)
#define TB_f2A3EC_22                                           (0x001D0161)
#define TB_f2A3EC_23                                           (0x001E3C62)
#define TB_f2A3EC_24                                           (0x001D02F9)
#define TB_f2A3EC_25                                           (0x001E1F1C)
#define TB_f2A3EC_26                                           (0x001E35D4)
#define TB_f3D3AA_0                                            (0x001D0B6C)
#define TB_f3D3AA_1                                            (0x001D1D7F)
#define TB_f3D3AA_2                                            (0x001D1D6F)
#define TB_f3D3AA_5                                            (0x001D0797)
#define TB_f3D3AA_6                                            (0x001D3E4F)
#define TB_f3D3AA_7                                            (0x001D002C)
#define TB_f3D3AA_8                                            (0x001D1D97)
#define TB_f3D3AA_9                                            (0x001D0071)
#define TB_f3D3AA_10                                           (0x001D1D9B)
#define TB_f3D3AA_11                                           (0x001D3E55)

/* from scheduler.c */
#define TB_f58740_1                                            (0x001D0385)   /* vs axis (y) of TB_f58740_2 */
#define TB_f58740_2                                            (0x001D281E)   /* -> fac_iga_tra_gear */

/* from secondary_air.c */
#define TB_f3E464_1                                            (0x001D1234UL)
#define TB_f3E464_2                                            (0x001D3CA1UL)
#define TB_f3E464_3                                            (0x001E2D2EUL)
#define TB_f3E464_4                                            (0x001D3A94UL)

/* from speed_limits.c */
#define TB_f58BE2_1                                            (0x001D00DF)   /* axis over gear */
#define TB_f58BE2_2                                            (0x001D1D2C)   /* automatic: curve into n_max */
#define TB_f58BE2_3                                            (0x001D1D3B)   /* automatic: curve into n_max_max */
#define TB_f58BE2_4                                            (0x001D1D47)   /* manual: curve into n_max */
#define TB_f58BE2_5                                            (0x001D1D41)   /* manual: curve into n_max_max */
#define TB_f58BE2_6                                            (0x001D0B32)   /* axis over v_4082A */
#define TB_f58BE2_7                                            (0x001D1970)   /* curve: detected gear */
#define TB_f58BE2_8                                            (0x001E125E)   /* automatic: rpm ceiling curve */
#define TB_f58BE2_9                                            (0x001E126A)   /* manual: rpm ceiling curve */

/* from tabcalc.c */
#define CAL_1D083A                                             (0x001D083A)
#define CAL_1D0841                                             (0x001D0841)
#define CAL_1D16D4                                             (0x001D16D4)
#define CAL_1D0C98                                             (0x001D0C98)
#define CAL_1D0CAA                                             (0x001D0CAA)
#define CAL_1E05B1                                             (0x001E05B1)
#define CAL_1E05F1                                             (0x001E05F1)
#define CAL_1D0CD8                                             (0x001D0CD8)
#define CAL_1E0549                                             (0x001E0549)
#define CAL_1E06B5                                             (0x001E06B5)
#define CAL_1D24A4                                             (0x001D24A4)
#define CAL_1D24D8                                             (0x001D24D8)
#define CAL_1D0C86                                             (0x001D0C86)
#define CAL_1F0B8C                                             (0x001F0B8C)
#define CAL_1F0B9C                                             (0x001F0B9C)
#define CAL_1F0DAC                                             (0x001F0DAC)
#define CAL_1F0DBC                                             (0x001F0DBC)
#define CAL_1D085F                                             (0x001D085F)
#define CAL_1D086C                                             (0x001D086C)
#define CAL_1D088B                                             (0x001D088B)
#define CAL_1D0B6C                                             (0x001D0B6C)
#define CAL_1D0C74                                             (0x001D0C74)
#define CAL_1D0CBC                                             (0x001D0CBC)
#define CAL_1D2498                                             (0x001D2498)
#define CAL_1D249E                                             (0x001D249E)
#define CAL_1E04F9                                             (0x001E04F9)
#define CAL_1E0501                                             (0x001E0501)
#define CAL_1E0509                                             (0x001E0509)
#define CAL_1E0665                                             (0x001E0665)
#define CAL_1E066D                                             (0x001E066D)
#define CAL_1E0675                                             (0x001E0675)
#define CAL_1E197C                                             (0x001E197C)
#define CAL_1E199C                                             (0x001E199C)
#define CAL_1E19BC                                             (0x001E19BC)
#define CAL_1E1A3C                                             (0x001E1A3C)
#define CAL_1E1AD8                                             (0x001E1AD8)
#define CAL_1E1B58                                             (0x001E1B58)
#define CAL_1E1BD8                                             (0x001E1BD8)
#define CAL_1E1BF8                                             (0x001E1BF8)
#define CAL_1E1C18                                             (0x001E1C18)
#define CAL_1E1C98                                             (0x001E1C98)
#define CAL_1E1D18                                             (0x001E1D18)
#define CAL_1E1D98                                             (0x001E1D98)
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
#define TB_f1AF9A_1                                            (0x001D05C6)   /* axis over n_32 */
#define TB_f1AF9A_2                                            (0x001D1810)   /* axis over pvs */
#define TB_f1AF9A_3                                            (0x001F24DC)   /* map, added to tps_sp_pvs_add_low_n */
#define TB_f1AF9A_4                                            (0x001D114E)   /* axis over pvs */
#define TB_f1AF9A_5                                            (0x001E263C)   /* map, added to isapwm_pvs_add_low_n */
#define TB_f1AF9A_6                                            (0x001D0F10)   /* axis over tps_av_prj */
#define TB_f1AF9A_7                                            (0x001D2C6B)   /* curve, the divisor */

/* from vanos.c */
#define CURVE_E4B8_FD32                                        (0x001F0924)   /* lv_ign_coil set */
#define CURVE_E4B8                                             (0x001F08F4)

/* from vanos_main.c */
#define TB_f32C92_AXISIDX                                      (0x001D0036)
#define TB_f32C92_CURVEIDX                                     (0x001D1E27)
#define TB_f32C92_AXVB                                         (0x001D03A8)
#define TB_f32C92_FACVB                                        (0x001D28D8)
#define TB_f32C92_AXTMAG                                       (0x001D0605)
#define TB_f32C92_AXVB2                                        (0x001D060C)
#define TB_f32C92_HPWM                                         (0x001D3858)
#define TB_f32C92_X1                                           (0x001D0C32)
#define TB_f32C92_Y1                                           (0x001D0C40)
#define TB_f32C92_M1A                                          (0x001D236C)
#define TB_f32C92_M1B                                          (0x001D2184)
#define TB_f32C92_M1C                                          (0x001D2278)
#define TB_f32C92_M1D                                          (0x001D2090)
#define TB_f32C92_X2                                           (0x001D0C10)
#define TB_f32C92_C2A                                          (0x001D235C)
#define TB_f32C92_C2B                                          (0x001D2174)
#define TB_f32C92_C2C                                          (0x001D2268)
#define TB_f32C92_C2D                                          (0x001D2080)
#define TB_f32C92_Y2                                           (0x001D0C4E)
#define TB_f32C92_M3A                                          (0x001D2390)
#define TB_f32C92_M3B                                          (0x001D21A8)
#define TB_f32C92_M3C                                          (0x001D229C)
#define TB_f32C92_M3D                                          (0x001D20B4)
#define TB_f32C92_AXN                                          (0x001D081F)
#define TB_f32C92_AXL                                          (0x001D0823)
#define TB_f32C92_MAP1                                         (0x001E0352)
#define TB_f32C92_MAP2                                         (0x001E0368)
#define TB_f32C92_MAP3                                         (0x001E035F)
#define TB_f32C92_MAP4                                         (0x001E0349)

/* promoted from the C sources */
#define CAL_1D01F7                                             (0x001D01F7)
#define CAL_1E153A                                             (0x001E153A)
#define CAL_1D01FB                                             (0x001D01FB)
#define CAL_1E1546                                             (0x001E1546)
#define CAL_1E1EF8                                             (0x001E1EF8)
#define CAL_1E1F5C                                             (0x001E1F5C)
#define CAL_1E3614                                             (0x001E3614)
#define CAL_1D0470                                             (0x001D0470)
#define CAL_1E22C4                                             (0x001E22C4)
#define CAL_1D185A                                             (0x001D185A)
#define CAL_1F2814                                             (0x001F2814)
#define CAL_1F2804                                             (0x001F2804)
#define CAL_1D186C                                             (0x001D186C)
#define CAL_1F2834                                             (0x001F2834)
#define CAL_1F2824                                             (0x001F2824)
#define CAL_1D1E1F_OFS                                         (0x1E1F)
#define CAL_1D189A                                             (0x001D189A)
#define CAL_1E1161                                             (0x001E1161)
#define CAL_1D0900                                             (0x001D0900UL)
#define CAL_1E0E5E                                             (0x001E0E5EUL)
#define CAL_1E0DDE                                             (0x001E0DDEUL)
#define CAL_1E0D9E                                             (0x001E0D9EUL)
#define CAL_1E0E1E                                             (0x001E0E1EUL)
#define CAL_1D0919                                             (0x001D0919UL)
#define CAL_1E0B39                                             (0x001E0B39UL)
#define CAL_1E0BB9                                             (0x001E0BB9UL)
#define CAL_1E0C39                                             (0x001E0C39UL)
#define CAL_1E0BF9                                             (0x001E0BF9UL)
#define CAL_1D067F                                             (0x001D067F)
#define CAL_1D0691                                             (0x001D0691)
#define CAL_1D3A4C                                             (0x001D3A4C)
#define CAL_1D068A                                             (0x001D068A)
#define CAL_1D3A10                                             (0x001D3A10)
#define CAL_1D195C                                             (0x001D195CUL)
#define CAL_1D194C                                             (0x001D194CUL)
#define CAL_1E1540                                             (0x001E1540)
#define CAL_1D0600                                             (0x001D0600)
#define CAL_1D118E                                             (0x001D118E)
#define CAL_1E28DC                                             (0x001E28DC)
#define CAL_1D05D8                                             (0x001D05D8)
#define CAL_1E277C                                             (0x001E277C)
#define CAL_1E2784                                             (0x001E2784)
#define CAL_1D05C1                                             (0x001D05C1)
#define CAL_1D1118                                             (0x001D1118)
#define CAL_1E25FC                                             (0x001E25FC)
#define CAL_1D0594                                             (0x001D0594)
#define CAL_1D10E4                                             (0x001D10E4)
#define CAL_1E2458                                             (0x001E2458)
#define CAL_1E2558                                             (0x001E2558)
#define CAL_1D059D                                             (0x001D059D)
#define CAL_1E24C8                                             (0x001E24C8)
#define CAL_1E24B8                                             (0x001E24B8)
#define CAL_1D0EF2                                             (0x001D0EF2)
#define CAL_1E2278                                             (0x001E2278)
#define CAL_1D0573                                             (0x001D0573)
#define CAL_1D10B0                                             (0x001D10B0)
#define CAL_1E230C                                             (0x001E230C)
#define CAL_1D0217                                             (0x001D0217)
#define CAL_1E233C                                             (0x001E233C)
#define CAL_1D04C7                                             (0x001D04C7)
#define CAL_1D2E1F                                             (0x001D2E1F)
#define CAL_1E362C                                             (0x001E362C)
#define CAL_1D2E19                                             (0x001D2E19)
#define CAL_1E3620                                             (0x001E3620)
#define CAL_1E1206                                             (0x001E1206)
#define CAL_1E1276                                             (0x001E1276)
#define CAL_1D107C                                             (0x001D107C)
#define CAL_1D3470                                             (0x001D3470)
#define CAL_1D35D4                                             (0x001D35D4)
#define CAL_1D101A                                             (0x001D101A)
#define CAL_1D1044                                             (0x001D1044)
#define CAL_1D3315                                             (0x001D3315)
#define CAL_1D31D5                                             (0x001D31D5)
#define CAL_1D3494                                             (0x001D3494)
#define CAL_1D069F                                             (0x001D069F)
#define CAL_1D3AC0                                             (0x001D3AC0)
#define CAL_1D3AA0                                             (0x001D3AA0)
#define CAL_1E11F9                                             (0x001E11F9)
#define CAL_1E11FF                                             (0x001E11FF)
#define CAL_1D2E81                                             (0x001D2E81)
#define CAL_1D2E41                                             (0x001D2E41)
#define CAL_1D196C                                             (0x001D196C)
#define CAL_1D1CEC                                             (0x001D1CEC)
#define CAL_1D18DA                                             (0x001D18DA)
#define CAL_1E11E9                                             (0x001E11E9)
#define CAL_1E120A                                             (0x001E120A)
#define CAL_1D1CA2                                             (0x001D1CA2)
#define CAL_1D1CB2                                             (0x001D1CB2)
#define CAL_1D03EE                                             (0x001D03EE)
#define CAL_1E2270                                             (0x001E2270)
#define CAL_1E2268                                             (0x001E2268)
#define CAL_1D0698                                             (0x001D0698)
#define CAL_1D3A9A                                             (0x001D3A9A)
#define CAL_1D1702                                             (0x001D1702)
#define CAL_1D170C                                             (0x001D170C)
#define CAL_1F1214                                             (0x001F1214)
#define CAL_1D08A8                                             (0x001D08A8)
#define CAL_1D16F4                                             (0x001D16F4)
#define CAL_1F1184                                             (0x001F1184)
#define CAL_1D08BA                                             (0x001D08BA)
#define CAL_1F1264                                             (0x001F1264)
#define CAL_1D0418                                             (0x001D0418)
#define CAL_1D2C13                                             (0x001D2C13)
#define CAL_1D040E                                             (0x001D040E)
#define CAL_1D2C0B                                             (0x001D2C0B)
#define CAL_1D0413                                             (0x001D0413)
#define CAL_1D2C0F                                             (0x001D2C0F)
#define CAL_1D06DB                                             (0x001D06DB)
#define CAL_1E3396                                             (0x001E3396)
#define CAL_1D09EB                                             (0x001D09EB)
#define CAL_1D09F2                                             (0x001D09F2)
#define CAL_1F1ED4                                             (0x001F1ED4)
#define CAL_1F1EC8                                             (0x001F1EC8)
#define CAL_1D09F9                                             (0x001D09F9)
#define CAL_1D0A00                                             (0x001D0A00)
#define CAL_1F1F28                                             (0x001F1F28)
#define CAL_1F1F1C                                             (0x001F1F1C)
#define CAL_1D0A07                                             (0x001D0A07)
#define CAL_1D0A0E                                             (0x001D0A0E)
#define CAL_1F1F7C                                             (0x001F1F7C)
#define CAL_1F1F70                                             (0x001F1F70)
#define CAL_1D0A15                                             (0x001D0A15)
#define CAL_1D0A1C                                             (0x001D0A1C)
#define CAL_1F1FD0                                             (0x001F1FD0)
#define CAL_1F1FC4                                             (0x001F1FC4)
#define CAL_1D0A23                                             (0x001D0A23)
#define CAL_1D0A2A                                             (0x001D0A2A)
#define CAL_1F2024                                             (0x001F2024)
#define CAL_1F2018                                             (0x001F2018)
#define CAL_1D0A31                                             (0x001D0A31)
#define CAL_1D0A38                                             (0x001D0A38)
#define CAL_1F2078                                             (0x001F2078)
#define CAL_1F206C                                             (0x001F206C)
#define CAL_1D0A3F                                             (0x001D0A3F)
#define CAL_1D0A46                                             (0x001D0A46)
#define CAL_1F20CC                                             (0x001F20CC)
#define CAL_1F20C0                                             (0x001F20C0)
#define CAL_1D0A4D                                             (0x001D0A4D)
#define CAL_1D0A54                                             (0x001D0A54)
#define CAL_1F2120                                             (0x001F2120)
#define CAL_1F2114                                             (0x001F2114)
#define CAL_1D0A5B                                             (0x001D0A5B)
#define CAL_1D0A62                                             (0x001D0A62)
#define CAL_1F2174                                             (0x001F2174)
#define CAL_1F2168                                             (0x001F2168)
#define CAL_1D0A69                                             (0x001D0A69)
#define CAL_1D0A70                                             (0x001D0A70)
#define CAL_1F21C8                                             (0x001F21C8)
#define CAL_1F21BC                                             (0x001F21BC)
#define CAL_1D0A77                                             (0x001D0A77)
#define CAL_1D0A7E                                             (0x001D0A7E)
#define CAL_1F221C                                             (0x001F221C)
#define CAL_1F2210                                             (0x001F2210)
#define CAL_1D09DD                                             (0x001D09DD)
#define CAL_1D09E4                                             (0x001D09E4)
#define CAL_1F1E80                                             (0x001F1E80)
#define CAL_1F1E74                                             (0x001F1E74)
#define CAL_1D0296                                             (0x001D0296)
#define CAL_1E1AC8                                             (0x001E1AC8)
#define CAL_1E20D0                                             (0x001E20D0)
#define CAL_1D029B                                             (0x001D029B)
#define CAL_1E1AD0                                             (0x001E1AD0)
#define CAL_1E20D8                                             (0x001E20D8)
#define CAL_1D035C                                             (0x001D035C)
#define CAL_1D0363                                             (0x001D0363)
#define CAL_1D27AA                                             (0x001D27AA)
#define CAL_1D038C                                             (0x001D038C)
#define CAL_1D0393                                             (0x001D0393)
#define CAL_1D2842                                             (0x001D2842)
#define CAL_1D06CD                                             (0x001D06CD)
#define CAL_1D06D4                                             (0x001D06D4)
#define CAL_1D3AFA                                             (0x001D3AFA)
#define CAL_1D0B40                                             (0x001D0B40)
#define CAL_1D1CCC                                             (0x001D1CCC)
#define CAL_1D0E20_UL                                          (0x001D0E20UL)
#define CAL_1D03B6_UL                                          (0x001D03B6UL)
#define CAL_1E11A9                                             (0x001E11A9UL)
#define CAL_1D07EB                                             (0x001D07EBUL)
#define CAL_1E3D9C                                             (0x001E3D9CUL)
#define CAL_1E3D84                                             (0x001E3D84UL)
#define CAL_1D0CCA                                             (0x001D0CCAUL)
#define CAL_1E20C4                                             (0x001E20C4UL)
#define CAL_1E1ABC                                             (0x001E1ABCUL)
#define CAL_1D0BC0                                             (0x001D0BC0UL)
#define CAL_1D1F91                                             (0x001D1F91UL)
#define CAL_1E2D52                                             (0x001E2D52UL)
#define CAL_1E2D5E                                             (0x001E2D5EUL)
#define CAL_1D075C                                             (0x001D075C)
#define CAL_1D3CC3                                             (0x001D3CC3)
#define CAL_1D3CC9                                             (0x001D3CC9)
#define CAL_1D0D64                                             (0x001D0D64)
#define CAL_1E2080                                             (0x001E2080)
#define CAL_1D066F                                             (0x001D066F)
#define CAL_1E2D46                                             (0x001E2D46)
#define CAL_1E2D3A                                             (0x001E2D3A)
#define CAL_1D0808                                             (0x001D0808UL)
#define CAL_1E02A3                                             (0x001E02A3UL)
#define CAL_1D0801                                             (0x001D0801UL)
#define CAL_1E029D                                             (0x001E029DUL)
#define CAL_1D08CD                                             (0x001D08CD)
#define CAL_1E07B3                                             (0x001E07B3)
#define CAL_1E0853                                             (0x001E0853)
#define CAL_1E08F3                                             (0x001E08F3)
#define CAL_1E0993                                             (0x001E0993)
#define CAL_1E0A33                                             (0x001E0A33)
#define CAL_1E0803                                             (0x001E0803)
#define CAL_1E08A3                                             (0x001E08A3)
#define CAL_1E0943                                             (0x001E0943)
#define CAL_1E09E3                                             (0x001E09E3)
#define CAL_1E0A83                                             (0x001E0A83)
#define CAL_1E0703                                             (0x001E0703)
#define CAL_1D1610                                             (0x001D1610UL)
#define CAL_1D0815                                             (0x001D0815UL)
#define CAL_1F078E                                             (0x001F078EUL)
#define CAL_1F073E                                             (0x001F073EUL)
#define CAL_1F0752                                             (0x001F0752UL)
#define CAL_1D00F1                                             (0x001D00F1UL)
#define CAL_1D1E2D                                             (0x001D1E2DUL)
#define CAL_1D1E45                                             (0x001D1E45UL)
#define CAL_1D1E39                                             (0x001D1E39UL)
#define CAL_1D1E33                                             (0x001D1E33UL)
#define CAL_1D1E4B                                             (0x001D1E4BUL)
#define CAL_1D1E3F                                             (0x001D1E3FUL)
#define CAL_1D007D                                             (0x001D007DUL)
#define CAL_1D198E                                             (0x001D198EUL)
#define CAL_1D048A                                             (0x001D048AUL)
#define CAL_1D0F52                                             (0x001D0F52UL)
#define CAL_1D2D0D                                             (0x001D2D0DUL)
#define CAL_1D2CDD                                             (0x001D2CDDUL)
#define CAL_1D0781                                             (0x001D0781UL)
#define CAL_1E36BA                                             (0x001E36BAUL)
#define CAL_1E169C                                             (0x001E169CUL)
#define CAL_1E178C                                             (0x001E178CUL)
#define CAL_1D1D5B                                             (0x001D1D5BUL)
#define CAL_1D1D65                                             (0x001D1D65UL)
#define CAL_1D1CD2                                             (0x001D1CD2UL)
#define CAL_1D1F45                                             (0x001D1F45UL)
#define CAL_1D1F3B                                             (0x001D1F3BUL)
#define CAL_1D1F4F                                             (0x001D1F4FUL)
#define CAL_1D1E75                                             (0x001D1E75UL)
#define CAL_1D1E85                                             (0x001D1E85UL)
#define CAL_1D1CC2                                             (0x001D1CC2UL)
#define CAL_1D1984                                             (0x001D1984UL)
#define CAL_1D197A                                             (0x001D197AUL)
#define CAL_1E1392                                             (0x001E1392UL)
#define CAL_1D18BE                                             (0x001D18BEUL)
#define CAL_1D18C8                                             (0x001D18C8UL)
#define CAL_1E134E                                             (0x001E134EUL)
#define CAL_1E1326                                             (0x001E1326UL)
#define CAL_1E133A                                             (0x001E133AUL)
#define CAL_1F2C23                                             (0x001F2C23UL)
#define CAL_1F2C2C                                             (0x001F2C2CUL)
#define CAL_1E10A1                                             (0x001E10A1UL)
#define CAL_1F2BFF                                             (0x001F2BFFUL)
#define CAL_1F2C08                                             (0x001F2C08UL)
#define CAL_1E1061                                             (0x001E1061UL)
#define CAL_1D0521                                             (0x001D0521UL)
#define CAL_1D052A                                             (0x001D052AUL)
#define CAL_1D3195                                             (0x001D3195UL)
#define CAL_1D0314                                             (0x001D0314UL)
#define CAL_1D263F                                             (0x001D263FUL)
#define CAL_1D0AE9                                             (0x001D0AE9UL)
#define CAL_1D0AFA                                             (0x001D0AFAUL)
#define CAL_1E1121                                             (0x001E1121UL)
#define CAL_1D0ACD                                             (0x001D0ACDUL)
#define CAL_1D0AD2                                             (0x001D0AD2UL)
#define CAL_1E10E1                                             (0x001E10E1UL)
#define CAL_1D06C8_OFS                                         (0x06C8)
#define CAL_1E338E_OFS                                         (0x338E)
#define CAL_1D01EF                                             (0x001D01EF)
#define CAL_1D01F3                                             (0x001D01F3)
#define CAL_1E1516                                             (0x001E1516)
#define CAL_1E1528                                             (0x001E1528)
#define CAL_1D034F                                             (0x001D034F)
#define CAL_1D2782                                             (0x001D2782)
#define CAL_1D2787                                             (0x001D2787)
#define CAL_1D2773                                             (0x001D2773)
#define CAL_1D277D                                             (0x001D277D)
#define CAL_1D2778                                             (0x001D2778)
#define CAL_1D0E32                                             (0x001D0E32)
#define CAL_1D2A73                                             (0x001D2A73)
#define CAL_1D2A6E                                             (0x001D2A6E)
#define CAL_1D14C4                                             (0x001D14C4)
#define CAL_1E3A50                                             (0x001E3A50)
#define CAL_1D0EA8                                             (0x001D0EA8)
#define CAL_1D0EB4                                             (0x001D0EB4)
#define CAL_1F06B4                                             (0x001F06B4)
#define CAL_1E2240                                             (0x001E2240)
#define CAL_1E3A58                                             (0x001E3A58)
#define CAL_1D0788                                             (0x001D0788)
#define CAL_1E3A26                                             (0x001E3A26)
#define CAL_1D1D32                                             (0x001D1D32UL)
#define CAL_1D13FA                                             (0x001D13FA)
#define CAL_1D078E                                             (0x001D078E)
#define CAL_1D3D27                                             (0x001D3D27)
#define CAL_1D3D87                                             (0x001D3D87)
#define CAL_1D1358                                             (0x001D1358UL)
#define CAL_1E3544                                             (0x001E3544UL)
#define CAL_1D1334                                             (0x001D1334UL)
#define CAL_1E3534                                             (0x001E3534UL)
#define CAL_1D1346                                             (0x001D1346UL)
#define CAL_1D3C6E                                             (0x001D3C6EUL)
#define CAL_1D1322                                             (0x001D1322UL)
#define CAL_1E3524                                             (0x001E3524UL)
#define CAL_1D12EE                                             (0x001D12EEUL)
#define CAL_1E34F4                                             (0x001E34F4UL)
#define CAL_1D0708                                             (0x001D0708UL)
#define CAL_1D3C76                                             (0x001D3C76UL)
#define CAL_1D0FDE                                             (0x001D0FDE)
#define CAL_1D1000                                             (0x001D1000)
#define CAL_1D30A5                                             (0x001D30A5)
#define CAL_1D2FE5                                             (0x001D2FE5)
#define CAL_1D0AD7                                             (0x001D0AD7)
#define CAL_1F2844                                             (0x001F2844)
#define CAL_1D0268_OFS                                         (0x0268)
#define CAL_1D0273_OFS                                         (0x0273)
#define CAL_1E15AC_OFS                                         (0x15AC)

#define ldpm_maf_11                                            (0x001D0833)   /* tco_plaus_diag */
#define TB_f42B2C_1                                            (0x001E0481)   /* tco_plaus_diag */
#define TB_f42B2C_2                                            (0x001E0487)   /* tco_plaus_diag */
#endif
