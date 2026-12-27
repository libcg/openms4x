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

/* Inferred from code. See docs/symbol-names.md. */
#define pvs_above_ivvt_full_load_threshold         b_FD38_14
#define pvs_at_full_load_threshold                 b_FD42_13
#define lv_err_conv_mon_inv                        b_FDFC_0
#define lv_off_mtc_mon_inv                         b_FDFC_1
#define lv_err_tqi_av_mon_inv                      b_FDFC_10
#define lv_msr_inh_mon_inv                         b_FDFC_11
#define lv_amt_inh_mon_inv                         b_FDFC_12
#define lv_cru_inh_mon_inv                         b_FDFC_14
#define lv_err_maf_mon_inv                         b_FDFC_15
#define lv_n_lim_req_mon_inv                       b_FDFC_2
#define lv_off_iv_mon_inv                          b_FDFC_3
#define lv_off_mtc_iv_mu_mon_inv                   b_FDFC_4
#define lv_iv_trans_mon_inv                        b_FDFC_5
#define lv_err_tqi_n_max_mon_inv                   b_FDFC_6
#define lv_err_n_32_mon_inv                        b_FDFC_7
#define lv_err_pvs_mon_inv                         b_FDFC_8
#define lv_err_pvs_ratio_mon_inv                   b_FDFC_9
#define ee_record_scratch                          i_F9C0
#define abc_conv_mon_inv                           v_40001
#define abc_tqi_n_max_mon_inv                      v_40003
#define abc_n_32_mon_inv                           v_40008
#define abc_tqi_av_mon_inv                         v_40018
#define abc_msr_mon_inv                            v_4003D
#define abc_amt_mon_inv                            v_4003F
#define wheel_error_timer                          v_40111
#define predrive_delay_timer                       v_40171
#define ds2_saved_cmd                              v_40172
#define ds2_saved_arg1                             v_40173
#define ds2_saved_arg2                             v_40174
#define obd_calculated_load                        v_401BA
#define fac_pvs_isa                                v_401EC
#define isa_shutdown_cycles_left                   v_401EF
#define isa_shutdown_timer                         v_401F0
#define isa_shutdown_state                         v_401F1
#define vls_eol_test_state                         v_403DA
#define vls_eol_test_cycle                         v_403DC
#define vehicle_speed_u8                           v_4047F
#define tam_latched                                v_404C0
#define tam_latched_ee                             v_404C1
#define isapwm_i_is                                v_40856
#define isa_load_pvs_factor                        v_40898
#define isa_shutdown_pwm                           v_408D0
#define isa_enable_min_rpm                         v_40902
#define vls_eol_maf_integral                       v_40C2A
#define vls_eol_ti_factor_1                        v_40D0F
#define vls_eol_ti_factor_2                        v_40E7D
#define pvs_history_3                              v_40FFC
#define pvs_history_0                              v_4100A
#define pvs_history_1                              v_4100C
#define pvs_history_2                              v_4100E
#define fmem_snapshot_lam_1                        v_4102E
#define fmem_snapshot_lam_2                        v_41030
#define fmem_snapshot_lam_i_b1                     v_41032
#define fmem_snapshot_lam_i_b2                     v_41034
#define fmem_snapshot_lam_state_1_b1               v_41036
#define fmem_snapshot_lam_state_1_b2               v_41038
#define fmem_snapshot_ti_ad_fac_1                  v_4103A
#define fmem_snapshot_ti_ad_fac_2                  v_4103C
#define fmem_snapshot_lam_state_2_b1               v_4103E
#define fmem_snapshot_lam_state_2_b2               v_41040
#define fmem_snapshot_n_engine                     v_41042
#define fmem_snapshot_maf_flow                     v_41044
#define fmem_snapshot_tps_ch1_adc                  v_41046
#define fmem_snapshot_iga_cyl_1                    v_41048
#define fmem_snapshot_sa_pump_relay_cmd            v_41049
#define fmem_snapshot_obd_load                     v_4104A
#define fmem_snapshot_vs                           v_4104B
#define fault_bits_1                               v_410E0
#define fault_bits_2                               v_4110C
#define full_load_state                            v_4117E
#define dmtl_current_diff_delay                    v_41B3E
#define dmtl_voltage_diag_timer                    v_41B46
#define dmtl_battery_delay                         v_41B4A
#define ds2_protocol_state                         v_4287A
#define can_protocol_state                         v_4287C
#define isapwm_i_is_s16                            v_s16_40856
#define v_tps_ad_el_bol_1_lo_u8                    v_u8_406A0
#define v_tps_ad_el_bol_2_lo_u8                    v_u8_406A2
#define km_ctr_pvs_bls_lo_u8                       v_u8_40766
#define trt_lo_u8                                  v_u8_40824
#define isapwm_ad_mmv_is_lo_u8                     v_u8_40882
#define isapwm_is_lo_u8                            v_u8_40888
#define isapwm_dri_ad_mmv_is_lo_u8                 v_u8_4088C
#define isapwm_accin_ad_mmv_is_lo_u8               v_u8_40894
#define lam_1_bitword_1_lo_u8                      v_u8_40C6A
#define r_ls_up_1_lo_u8                            v_u8_40DC8
#define r_ls_down_1_lo_u8                          v_u8_40DCA
#define lam_2_bitword_1_lo_u8                      v_u8_40DD8
#define r_ls_up_2_lo_u8                            v_u8_40F36
#define r_ls_down_2_lo_u8                          v_u8_40F38
#define n_lim_lo_u8                                v_u8_40F58
#define trt_n_lim_lo_u8                            v_u8_40F5A
#define ctr_n_max_amt_gs_lo_u8                     v_u8_40F5C
#define nr_ip_ti_cop_1_lo_u8                       v_u8_41180
#define nr_ip_ti_cop_2_lo_u8                       v_u8_41182
#define ctr_cur_dmtl_ref_dif_max_lo_u8             v_u8_41AF4
#define ctr_rough_leak_mes_lo_u8                   v_u8_41AF6
#define ctr_small_leak_mes_lo_u8                   v_u8_41AF8
#define ctr_dmtl_act_lo_u8                         v_u8_41AFA
#define rpm_from_period                            x_E0E6
#define pvs_av_1_lo_u8                             x_E100
#define pvs_av_2_lo_u8                             x_E102
#define tps_av_1_lo_u8                             x_E156
#define tps_av_2_lo_u8                             x_E158
#define amt_diag_counter_timer                     x_E1B8
#define cur_igc_cor_5_lo_u8                        x_E2BA
#define cur_igc_cor_3_lo_u8                        x_E2BC
#define cur_igc_cor_6_lo_u8                        x_E2BE
#define cur_igc_cor_2_lo_u8                        x_E2C0
#define cur_igc_cor_4_lo_u8                        x_E2C2
#define fac_pq_isa                                 x_E2F6
#define maf_high_byte                              x_E33B
#define accin_delay_5_timer                        x_E3CA
#define rpm_period_lo                              x_E57C
#define rpm_period_hi                              x_E57E
#define vls_cyc_ratio_mv_by_bank                   x_u16_arr_E1D4
#define t_tqi_lim_max_save_lo_u8                   x_u8_E092
#define tqi_lim_ctr_lo_u8                          x_u8_E094
#define tqi_lim_dif_ctl_act_max_lo_u8              x_u8_E0A2
#define state_sa_diag_lo_u8                        x_u8_E110
#define saf_kgh_lo_u8                              x_u8_E13A
#define v_tps_ad_lih_1_lo_u8                       x_u8_E172
#define v_tps_ad_lih_2_lo_u8                       x_u8_E174
#define v_tps_ad_bol_1_lo_u8                       x_u8_E176
#define v_tps_ad_bol_2_lo_u8                       x_u8_E178
#define nl_5_lo_u8                                 x_u8_E2FA
#define nl_2_lo_u8                                 x_u8_E300
#define mis_a_window_limits                        x_u8_arr_E1E4
#define mis_b_window_limits                        x_u8_arr_E1E8

/* High bytes of sensor, idle and knock adaptation words. */
#define pvs_av_hi                                  x_E0FF
#define tps_av_hi                                  x_E15F
#define isapwm_is_hi                               v_40889
#define isapwm_cor_isa_hi                          v_40863
#define amb_press_hi                               v_404C9
#define fac_ron_ad_hi                              x_E305
#define nl_fac_mmv_hi                              x_E307

/* Word accesses to the two banks of lambda diagnostic samples. */
#define vls_up_sample_1                            w_40DD4
#define vls_down_sample_1                          w_40DD6
#define vls_up_sample_2                            w_40F42
#define vls_down_sample_2                          w_40F44

/* Low and high bytes of the MAF interpolation position and measured load. */
#define nr_ip_maf_fraction                         x_u8_E31C
#define nr_ip_maf_index                            x_E31D
#define maf_mes_hi                                 x_E31F

/* Full-width filter states also accessed as individual words. */
#define ti_fast_wf_state                         x_s32_E364
#define ti_slow_wf_state                         x_s32_E368
#define ti_pvs_wf_state                          x_s32_E36C
#define maf_dly_filter                           v_u32_40F46
#define n_dly_filter                             v_u32_40F4A
#endif
