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
#define ti_lam_1_u8                              v_u8_40C72   /* ti_lam_1 (ti_lam_1) */
#define ti_lam_2_u8                              v_u8_40DE0   /* ti_lam_2 (ti_lam_2) */
#define tps_av_u8                                x_u8_E15E   /* tps_av (tps_av) */
#endif
