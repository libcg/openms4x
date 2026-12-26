/* views.h - readable names for the second views of RAM objects that some modules read at another width or
   signedness than their declaration in globals.h (one address, two declared types; docs/compiler-rules.md, "Source conventions"). */
#ifndef VIEWS_H
#define VIEWS_H
#define amb_press_u8                             v_u8_404C8   /* amb_press (amb_press) */
#define eng_load_u8                              x_u8_E330   /* eng_load (eng_load) */
#define fac_ron_ad_u8                            x_u8_E304   /* fac_ron_ad (fac_ron_ad) */
#define iga_cyl_1_u8_arr                         i_u8_arr_FBAB   /* iga_cyl_1 (iga_cyl_1) */
#define isapwm_cor_isa_u8                        v_u8_40862   /* isapwm_cor_isa (isapwm_cor_isa) */
#define maf_flow_u8                              x_u8_E32E   /* maf_flow (maf_flow) */
#define n_engine_u8                              x_u8_E0E4   /* n_engine (n_engine) */
#define pvs_av_u8                                x_u8_E0FE   /* pvs_av (pvs_av) */
#define pvs_av_vol_u16                           x_vol_u16_E0FE   /* pvs_av (pvs_av) */
#define scratch_u32_s32                          x_s32_E378   /* scratch_u32 (scratch_u32) */
#define scratch_u32_u16                          x_u16_E378   /* scratch_u32 (scratch_u32) */
#define scratch_u32_u8                           x_u8_E378   /* scratch_u32 (scratch_u32) */
#define scratch_u32_vol_u16                      x_vol_u16_E378   /* scratch_u32 (scratch_u32) */
#define throttle_pos_u8                          x_u8_E14C   /* throttle_pos (throttle_pos) */
#define ti_ad_add_1_u8                           v_u8_40C7C   /* ti_ad_add_1 (ti_ad_add_1) */
#define ti_ad_add_2_u8                           v_u8_40DEA   /* ti_ad_add_2 (ti_ad_add_2) */
#define ti_ad_fac_1_u8                           v_u8_40C82   /* ti_ad_fac_1 (ti_ad_fac_1) */
#define ti_ad_fac_2_u8                           v_u8_40DF0   /* ti_ad_fac_2 (ti_ad_fac_2) */
#define ti_bank_1_u8                             v_u8_40DAA   /* ti_bank_1 (ti_bank_1) */
#define lam_1_u8                              v_u8_40C72   /* lam_1 (lam_1) */
#define lam_2_u8                              v_u8_40DE0   /* lam_2 (lam_2) */
#define tps_av_u8                                x_u8_E15E   /* tps_av (tps_av) */
/* Alternate typed views retain their own address symbol. */
#define state_engine_2_u16                       i_u16_FD9C
#define isapwm_ad_mmv_is_s16                     v_s16_40882
#define isapwm_ad_cor_is_s16                     v_s16_40884
#define isapwm_is_s16                            v_s16_40888
#define isapwm_dri_ad_mmv_is_s16                 v_s16_4088C
#define isapwm_accin_ad_mmv_is_s16               v_s16_40894
#define isapwm_load_lgrd_s16                     v_s16_408BC
#define isapwm_load_accin_tra_s16                v_s16_408BE
#define tqi_min_isa_diag_s16                     v_s16_408C2
#define tqi_max_isa_diag_s16                     v_s16_408C4
#define t_dly_ad_1_s16                           v_s16_40CBE
#define t_dly_ad_mmv_1_s16                       v_s16_40CC0
#define t_dly_ad_2_s16                           v_s16_40E2C
#define t_dly_ad_mmv_2_s16                       v_s16_40E2E
#define iga_aj_cor_s8                            v_s8_400DC
#define tam_s8                                   v_s8_40101
#define cam_dif_in_s8                            v_s8_40A91
#define ti_cyl_lam_1_1_u16                       v_u16_4074E
#define tqi_sp_mon2_u8                           v_u8_404FE
#define ctr_cat_eff_diag_1_u8                    v_u8_410DA
#define iga_add_pste_vol                         v_vol_40849
#define t_sa_dur_x                               x_41156
#define mis_det_l                                x_l_E1E0
#define mtcpwm_ctl_s32                           x_s32_E0D0
#define state_sa_diag_u16                        x_u16_E110
#define tps_av_1_u16                             x_u16_E156
#define tps_av_2_u16                             x_u16_E158
#define mis_det_u32                              x_u32_E1E0
#define mis_a_win_n_32_bol_u8                    x_u8_E1E4
#define mis_b_win_n_32_bol_u8                    x_u8_E1E8
#define iga_ch_3_u8                              x_u8_E383
#define iga_ch_ofs_vol                           x_vol_E2A9
#define iga_ch_3_vol                             x_vol_E383
#define pvs_av_1_vol_u16                         x_vol_u16_E100
#define pvs_av_2_vol_u16                         x_vol_u16_E102
#define maf_vol_u16                              x_vol_u16_E33A
/* Alternate typed views retain their own address symbol. */
#define c_t_dly_i_max_s32                        c_s32_70EAA
#define c_t_dly_i_min_s32                        c_s32_70EAE
#define cal_c_iga_maf_lgrd                       fc_70B9F

/* MS430056 native objects, RAM calibrations and typed views. Cylinder arrays follow 1,5,3,6,2,4. */
#define lv_cycnr_is_v56                            b56_FD34_9
#define c_r_ls_max_diag_v56                        c56_707DA
#define c_maf_max_v56                              c56_70B65
#define c_t_dly_fuc_can_off_v56                    c56_70C23
#define c_t_dly_fuc_can_on_v56                     c56_70C24
#define c_vls_tol_open_down_diag_v56               c56_70D42
#define crk_cyl_lam_by_firing_order                i_FB8C
#define v_cur_igc_by_firing_order                  i_FBB1
#define knks_by_firing_order                       i_arr_FC39
#define ftl_v56                                    v56_40102
#define lam_state_2_bank_1_v56                     v56_40C3E
#define lam_state_2_bank_2_v56                     v56_40D9C
#define ctr_cycnr_lsh_diag_up_1_v56                v56_40F20
#define r_mv_ls_diag_up_1_v56                      v56_40F22
#define ctr_cycnr_lsh_diag_up_2_v56                v56_40F30
#define r_mv_ls_diag_up_2_v56                      v56_40F32
#define ctr_cycnr_lsh_diag_down_1_v56              v56_40F50
#define r_mv_ls_diag_down_1_v56                    v56_40F52
#define ctr_cycnr_lsh_diag_down_2_v56              v56_40F60
#define r_mv_ls_diag_down_2_v56                    v56_40F62
#define cam_sp_as_ex                               v_400DE
#define cam_sp_as_in                               v_400DF
#define cppwm_as                                   v_400E0
#define iga_as_0                                   v_400E1
#define iga_as_1                                   v_400E2
#define iga_as_2                                   v_400E3
#define iga_as_3                                   v_400E4
#define iga_as_4                                   v_400E5
#define iga_as_5                                   v_400E6
#define isapwm_erg_as                              v_400E7
#define lshpwm_as_down_1                           v_400E8
#define lshpwm_as_down_2                           v_400E9
#define lshpwm_as_up_1                             v_400EA
#define lshpwm_as_up_2                             v_400EB
#define soi_as                                     v_400EC
#define td_as                                      v_400ED
#define n_perc_ecf_as                              v_400EE
#define ti_as_0                                    v_400EF
#define ti_as_1                                    v_400F0
#define ti_as_2                                    v_400F1
#define ti_as_3                                    v_400F2
#define ti_as_4                                    v_400F3
#define ti_as_5                                    v_400F4
#define vls_by_firing_order                        v_4013D
#define id_ivvthpwm_ad_ex__tmag                    v_401FA
#define id_ivvthpwm_ad_in__tmag                    v_40200
#define iga_ad_0__n__maf                           v_40221
#define iga_ad_1__n__maf                           v_40261
#define iga_ad_2__n__maf                           v_402A1
#define iga_ad_3__n__maf                           v_402E1
#define iga_ad_4__n__maf                           v_40321
#define iga_ad_5__n__maf                           v_40361
#define iga_knk_by_firing_order                    v_403A2
#define ti_cyl_lam_by_firing_order                 v_4074E
#define er_quo_by_firing_order                     v_407F4
#define lam_state_1_bank_1                         v_40C6E
#define lam_state_2_bank_1                         v_40C70
#define lam_state_1_bank_2                         v_40DDC
#define lam_state_2_bank_2                         v_40DDE
#define ti_by_firing_order                         v_411A4
#define iga_as_0_s8                                v_s8_400E1
#define iga_as_1_s8                                v_s8_400E2
#define iga_as_2_s8                                v_s8_400E3
#define iga_as_3_s8                                v_s8_400E4
#define iga_as_4_s8                                v_s8_400E5
#define iga_as_5_s8                                v_s8_400E6
#define soi_as_s8                                  v_s8_400EC
#define ti_ad_cyl_lam_by_firing_order              v_u16_arr_4075A
#define cppwm_as_u8                                v_u8_400E0
#define iv_off_count_er_by_firing_order            v_u8_arr_4018C
#define iga_knk_by_firing_order_u8                 v_u8_arr_403A2
#define t_igcfb_by_firing_order                    x_E4C0
#define id_mis_by_firing_order                     x_arr_E202
#define mis_sum_carb_by_firing_order               x_arr_E20E
#define er_by_firing_order                         x_arr_E228
#define seg_ad_by_firing_order                     x_arr_E236
#define seg_ad_raw_by_firing_order                 x_arr_E242
#define thd_er_by_firing_order                     x_arr_E24E
#define mis_a_by_firing_order                      x_arr_E284
#define mis_b_by_firing_order                      x_arr_E290
#define mis_sum_carb_by_firing_order_u16           x_u16_arr_E20E
#define cur_igc_cor_by_firing_order                x_u16_arr_E2B8
#define nl_by_firing_order                         x_u16_arr_E2F8
#endif
