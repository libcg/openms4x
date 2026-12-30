/* layout.h - MS430069 per-version EEPROM/record layout, near table addresses, and version-specific constants.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430069_LAYOUT_H
#define VER_430069_LAYOUT_H

/* from adrec.h */
#define ADREC_CHK_LEN        (0x002C)   /* bytes covered by chk = offset of chk */
#define ADREC_LEN            (0x002E)   /* bytes written to EEPROM */
#define ADREC_EE_ADDR        (0x0382)   /* EEPROM address of the record */

/* from bankst.h */
#define BANK_B_STRIDE        (0x16E)   /* block B */

/* from dmtl.c */
#define LAM_TAB_61E4         (0x61E4)
#define LAM_TAB_61EC         (0x61EC)
#define LAM_TAB_61F4         (0x61F4)
#define LAM_TAB_61FC         (0x61FC)
#define LAM_TAB_6208         (0x6208)
#define LAM_TAB_6210         (0x6210)

/* from ds2_diag.c */
#define ADC4_CHANNEL_ON      (cfg_o2_dn_present)

/* from ee_records.c */
#define EE15714_PAYLOAD      (4)   /* payload bytes before the checksum word */
#define EE15714_CHK          (2)   /* word index of the checksum */

/* from eeslot.h */
#define EE_REC_V40830        (0x03D8)   /* ee_store_fac_gr_mmv_av: fac_gr_mmv_av */
#define EE_REC_V40164        (0x03D0)   /* ee_store_rec_v40164: v_40164, v_40165 */
#define EE_REC_XE2A0         (0x0354)   /* ee_store_rec_xe2a0: t_ast_rest */
#define EE_REC_V401F3        (0x03D4)   /* ee_store_battery_charge_condition: bat_charge_cond */
#define EE_REC_V404CA        (0x0300)   /* ee_store_ambient_pressure: amb_press_norm */
#define EE_REC_V4046D        (0x032A)   /* ee_store_rec_v4046d: v_4046D, v_40453 */
#define EE_REC_V40492        (0x037E)   /* ee_store_rec_v40492: v_40492, v_40493 */
#define EE_REC_V405A4        (0x03DC)   /* ee_store_rec_v405a4: v_405A4, v_405A6 (+ n_lim_ctr in 430037) */
#define EE_REC_V40766        (0x0248)   /* ee_store_rec_v40766: km_ctr_pvs_bls, v_4015F, v_40160, ctr_pvs_bls */
#define EE_REC_V40C65        (0x027C)   /* ee_load_fsd_stop_counter: ctr_stop_fsd */
#define EE_REC_BFD10         (0x031A)   /* ee_load_pvs_h_r_flags: lv_pvs_h_r_1, lv_pvs_h_r_2 */
#define EE_REC_V406B2        (0x004E)   /* ee_load_rec_v406b2: v_406B2 and b_FD9C_5 */
#define EE_REC_V410DA        (0x01A0)   /* ee_load_rec_v410da: 6 bytes to v_410DA */
#define EE_REC_XE2BB         (0x0322)   /* ee_load_rec_xe2bb: x_E2BB..x_E2C3 */
#define EE_REC_BFD1C12       (0x03E6)   /* ee_load_idle_heat_request: b_FD1C_12 */
#define EE_REC_V40588        (0x01A8)   /* ee_load_rec_v40588: 14 bytes v_40588, 14 bytes v_40596, checksum */
#define EE_REC_V40420        (0x031E)   /* ee_store_sa_diag / ee_load_sa_diag: ctr_rest_sa, v_400F5 */
#define EE_REC_V400F7        (0x004A)   /* ee_store_rec_v400f7 / ee_load_cat_variant: cat_conf_variant */
#define EE_REC_V40882        (0x0280)   /* ee_store_idle_pwm_adaptation / ee_load_idle_pwm_adaptation: isapwm_ad_mmv_is, isapwm_dri_ad_mmv_is, v_401EE */
#define EE_REC_XE176         (0x0348)   /* ee_store_tps_ad_bol / ee_load_tps_ad_bol: v_tps_ad_bol_1..v_tps_ad_lih_2, tps_ad_bol_req as EE_FLAG_ON/OFF */
#define EE_REC_V401D8        (0x03E2)   /* ee_store_rec_v401d8 / ee_load_rec_v401d8: v_401D8 */
#define EE_REC_V40508        (0x01C6)   /* ee_store_rec_v40508 / ee_load_rec_v40508: v_40508 block */
#define EE_REC_V40F58        (0x0304)   /* ee_store_rec_v40f5c / ee_load_rpm_limit_counters: n_lim, trt_n_lim */
#define EE_REC_XE092         (0x0358)   /* ee_store_rec_xe092 / ee_load_rec_xe092: t_tqi_lim_max_save, tqi_lim_ctr, tqi_lim_dif_ctl_act_max, v_404E6.. */
#define EE_REC_V41FE2        (0x03B0)   /* ee_store_rec_v41fe2 / ee_load_rec_v41fe2: v_41FE2.. */
#define EE_REC_XE304         (0x02A0)   /* ee_store_knk_ad / ee_load_knk_ad: fac_ron_ad and a table */
#define EE_REC_XE238         (0x0250)   /* ee_store_rec_xe238 / ee_load_er: seg_ad_5, seg_ad_3.. */
#define EE_REC_V40706        (0x032E)   /* ee_store_rec_v40706 / ee_load_km_ctr: t_rel_can_es, temp_mmv_wall_stop_up.. */
#define EE_REC_V41972        (0x0056)   /* ee_store_fault_store / ee_load_fault_store: v_41972, sys_ee_fault_flags, fault-monitor copies */
#define EE_REC_XE1D4         (0x036C)   /* ee_store_rec_xe1d4 / ee_load_rec_xe1d4: vls_cyc_ratio_mv_1, ti_ad_cyl_lam_1_1.. */
#define EE_REC_V40D60        (0x02F2)   /* ee_store_dly_ad / ee_load_dly_ad: cat_diag_1, t_dly_ad_2, bank fac_cat_dly */
#define EE_REC_V40C7C        (0x02E6)   /* ee_store_ti_ad / ee_load_ti_ad: ti_ad_add_1, ti_ad_fac_1, ti_ad_add_2, ti_ad_fac_2 */
#define EE_REC_V40C0C        (0x028A)   /* ee_store_rec_v40c0c / ee_load_rec_v40c0c: v_40C0C, cam_ad_in.. */

/* from fmemrec.h */
#define FMEM_ENV_A           (0x18)   /* v_41052, 6 frames */
#define FMEM_ENV_B           (0x3C)   /* v_41076, 6 frames */
#define FMEM_ENV_C           (0x60)   /* v_4109A, 6 frames */
#define FMEM_ENV_D           (0x84)   /* v_410BE, 4 frames */
#define FMEM_ENV_A_FL        (0x1C)
#define FMEM_ENV_B_FL        (0x40)
#define FMEM_ENV_C_FL        (0x64)
#define FMEM_ENV_D_FL        (0x88)
#define FMEM_BLOCK           (0x9C)   /* fmem_snapshot_lam_1 block */
#define FMEM_BLOCK_LEN       (35)   /* bytes of fmem_snapshot_lam_1 stored */
#define FMEM_BLOCK_CLR       (36)   /* bytes of fmem_snapshot_lam_1 cleared when nothing is kept */
#define FMEM_BLOCK_FAULT     (0xBD)   /* = fmem_env_slot_idx (block byte 33/25): fault of the block, 0xFF = any */
#define FMEM_FLAGS           (0xBF)   /* bits 4..6 = b_FD46_6 / _8 / _9 */
#define FMEM_4019A           (0xC0)   /* v_4019A[6] */
#define FMEM_40419           (0xC6)   /* v_40419 */
#define FMEM_PAD             (0xC7)
#define FMEM_CHK             (0xC8)   /* crc16_far over the bytes before it = offset of the check word */
#define FMEM_CHK_W           (100)   /* the same as a word index (FMEM_CHK / 2; a quotient does not fold) */
#define FMEM_LEN             (0x00CA)   /* bytes written to EEPROM */
#define FMEM_EE_ADDR         (0x00D6)   /* EEPROM address of the record */

/* from fuel.c */
#define LA_A5                (0xA5)
#define LA_B3                (0xB3)
#define LA_C5b               (0xC5)
#define LA_C6                (0xC6)

/* from ignition.c */
#define TAB_E4B8_FD32        (0x4724)   /* lv_ign_coil set */
#define TAB_E4B8             (0x471C)
#define KNK_REC0             (46)

/* from lambda.c */
#define F5C7A4_NA            (0xA1)   /* word index of the "above" counter */
#define F5C7A4_NB            (0xA2)   /* word index of the "below" counter */

/* from lambda_limits.c */
#define LA_B2                (0xB2)
#define LA_C5                (0xC5)

/* from load_model.c */
#define T_4C60               (0x4C60)
#define desc_ip_vol_im_neg__n__maf_mes       (0x4C6C)
#define desc_ip_vol_im_neg_is__n__maf_mes    (0x4C78)
#define desc_ip_vol_im__n__maf_mes           (0x4C84)
#define desc_ip_vol_im_is__n__maf_mes        (0x4C90)
#define T_4C9C               (0x4C9C)
#define T_4CA4               (0x4CA4)
#define T_4CAC               (0x4CAC)
#define T_4CB4               (0x4CB4)
#define T_4CC0               (0x4CC0)
#define T_4CC8               (0x4CC8)
#define T_4CD4               (0x4CD4)
#define T_4CDC               (0x4CDC)

/* from opstate.c */
#define TB_f3D3AA_3          (0x4D24)
#define TB_f3D3AA_4          (0x4D2C)

/* from pedal_diag.c */
#define PVS_TAB_RATIO        (0x416A)   /* curve of the allowed 1:2 difference over x_E10C */

/* from scheduler.c */
#define TB_f58740_3          (0x46D4)   /* tco limit over tia + 0x80 */

/* from tq_limit.c */
#define T_4122               (0x4122)
#define T_412E               (0x412E)
#define T_401E               (0x401E)
#define T_4032               (0x4032)
#define T_403E               (0x403E)
#define T_4052               (0x4052)
#define T_4066               (0x4066)
#define T_4136               (0x4136)
#define T_4076               (0x4076)
#define T_406E               (0x406E)
#define T_413E               (0x413E)
#define T_407E               (0x407E)
#define T_4086               (0x4086)
#define T_408E               (0x408E)
#define T_4146               (0x4146)
#define T_4096               (0x4096)
#define T_414E               (0x414E)
#define T_409E               (0x409E)
#define T_40AA               (0x40AA)
#define T_402A               (0x402A)

/* from vanos.c */
#define CH_BYTES_OFS         (0xB7)
#define CH_WORDS_OFS         (0x128)

/* from vanos_main.c */
#define NT_f32C92_DCURVE     (0x4A0A)
#define NT_f32C92_DMAP1      (0x49CE)
#define NT_f32C92_DMAP2      (0x49C2)
#define FD_f32C92_068        (0x5666)
#define FD_f32C92_071        (0x56A8)
#define FD_f32C92_069        (0x567C)
#define FD_f32C92_072        (0x56BE)
#define CAL_f32C92_IN        (0x4A12)
#define CAL_f32C92_EX        (0x4A3C)

/* promoted from the C sources */
#define TASKQ_CODE_39        (0x39)
#define CAN_RX_FLT_WORD      (v_410EA)
#define DTAB_448C            (0x448C)
#define DTAB_5E7C            (0x5E7C)
#define DTAB_5E80            (0x5E80)
#define DMTL_LEAK_DONE       (b_FD6A_2)
#define DMTL_PUMP_ON         (b_FD6A_0)
#define DMTL_CUR_LIM         (dmtl_ref_cur_lim)
#define DS2_TI_AD_ADD_1      (ti_ad_add_1)
#define DS2_TI_AD_ADD_2      (ti_ad_add_2)
#define DS2_REPLY_LEN_51     (0x51)
#define DS2_BLOCK_LEN_38     (0x0038)
#define DTAB_405A            (0x405A)
#define DTAB_40B2            (0x40B2)
#define DTAB_40BA            (0x40BA)
#define DTAB_40CA            (0x40CA)
#define DTAB_40D6            (0x40D6)
#define DTAB_40DE            (0x40DE)
#define DTAB_40EA            (0x40EA)
#define DTAB_40F6            (0x40F6)
#define DTAB_40FE            (0x40FE)
#define DTAB_4116            (0x4116)
#define EE_V40508_LEN        (130)
#define EE_V40508_WORDS      (0x28)
#define EE_V40508_OFS_50     (0x50)
#define EE_V40508_OFS_80     (80)
#define EE_V41FE2_LEN        (32)
#define EE_V41FE2_CHK        (15)
#define FLT_W410E8_KEEP_MASK (0xFBFF)
#define EE_V40706_LEN        (0x1A)
#define EE_V40706_CHKLEN     (0x18)
#define EE_V40706_OFS_16     (16)
#define EE_V40706_OFS_17     (17)
#define EE_V40706_OFS_18     (18)
#define EE_V40706_OFS_19     (19)
#define EE_BFD9C_LEN         (8)
#define EE_BFD9C_CHK         (3)
#define EE_BFD9C_CHKLEN      (6)
#define TASKQ_CODE_3E        (0x3E)
#define TASKQ_CODE_3F        (0x3F)
#define FMEM_ACTIVE_ID_END   (0x4A)
#define FMEM_REPLY4_VALUE    (obd_calculated_load)
#define CH_OFS_B1            (0xB1)
#define CH_OFS_C4            (0xC4)
#define CH5D_PAD16_LEN       (0x9F)
#define CH59_PAD14_LEN       (0x28)
#define CH59_PAD66_LEN       (0x32)
#define DTAB_5000            (0x5000)
#define DTAB_5024            (0x5024)
#define CH5A_PAD1A_LEN       (0x26)
#define FUEL_AD_DIV_IDX      (0x9E)
#define FCUT_REQ_MISFIRE_CAT (fcut_req_misfire_cat)
#define IDLE_ECFPWM_A        (v_40123)
#define IDLE_ECFPWM_B        (ecfpwm_igk_off)
#define IDLE_VS_COND         (vs < c_70DCA)
#define DTAB_496A            (0x496A)
#define DTAB_49B6            (0x49B6)
#define DTAB_4992            (0x4992)
#define DTAB_499A            (0x499A)
#define DTAB_49A2            (0x49A2)
#define DTAB_49AA            (0x49AA)
#define DTAB_4982            (0x4982)
#define DTAB_498A            (0x498A)
#define DTAB_497A            (0x497A)
#define DTAB_4972            (0x4972)
#define DTAB_61B4            (0x61B4)
#define DTAB_61AC            (0x61AC)
#define DTAB_61C4            (0x61C4)
#define DTAB_61BC            (0x61BC)
#define LAM_W410F8_KEEP_1    (0xEFFF)
#define LAM_W410F8_KEEP_2    (0xBFFF)
#define LAM_W410F8_KEEP_3    (0x7FFF)
#define LAM_W410FA_KEEP_1    (0xFFBF)
#define LAM_W410FA_KEEP_2    (0xFEFF)
#define LAM_W410FA_KEEP_3    (0xFDFF)
#define LAM_B1_RESET_A       (0)
#define LAM_B1_RESET_B       (0)
#define LAM_B1_RESET_C       (0)
#define LAM_B1_RESET_D       (0)
#define LAM_B0_RESET_A       (0)
#define LAM_B0_RESET_B       (0)
#define LAM_B0_RESET_C       (0)
#define LAM_B0_RESET_D       (0)
#define LAM_PAD2A_LEN        (0x83)
#define LAM_PADBC_LEN        (8)
#define TASKQ_CODE_33        (0x33)
#define TASKQ_CODE_35        (0x35)
#define TASKQ_CODE_32        (0x32)
#define TASKQ_CODE_34        (0x34)
#define TASKQ_CODE_2D        (0x2D)
#define TASKQ_CODE_36        (0x36)
#define EOL_REC_8DD8         (0x8DD8)
#define TASKQ_CODE_30        (0x30)
#define TASKQ_CODE_37        (0x37)
#define MAIN_LOOP_COUNT_26   (0x26)
#define MAIN_LOOP_COUNT_13   (0x13)
#define OBD_PID_TPS_VALUE    (tps_ch1_adc)
#define OBD_TX_D1_9F         (0x9F)
#define OBD_TX_D2_C0         (0xC0)
#define OBD_TX_D1_1F         (0x1F)
#define TASKQ_CODE_31        (0x31)
#define CH_OFS_B4            (0xB4)
#define EOL_REC_8C6A         (0x8C6A)
#define DTAB_4EDA            (0x4EDA)
#define SCHED_MON_BIT_FD0A_6 (lv_amt_inh_mon)
#define TASKQ_CODE_2B        (0x2B)
#define TASKQ_CODE_2C        (0x2C)
#define TASKQ_CODE_2F        (0x2F)
#define TASKQ_CODE_2A        (0x2A)
#define TASKQ_CODE_3A        (0x3A)
#define TASKQ_CODE_38        (0x38)
#define TASKQ_CODE_3D        (0x3D)
#define DTAB_4EBA            (0x4EBA)
#define VLIM_MON_MASK        (0x7F7F)
#define DTAB_64E6            (0x64E6)
#define DTAB_410E            (0x410E)
#define FLAGREC_970E         (0x970E)
#define FLAGREC_971A         (0x971A)
#define FLAGREC_9726         (0x9726)
#define FLAGREC_96EA         (0x96EA)
#define DTAB_4D0C            (0x4D0C)
#define DTAB_4D18            (0x4D18)
#define THR_AD_LIMIT         (c_pvs_grd_gen)
#define DTAB_4CF4            (0x4CF4)
#define DTAB_4D00            (0x4D00)
#define DTAB_4D34            (0x4D34)
#define DTAB_5A5A            (0x5A5A)
#define FLAGREC_9696         (0x9696)
#define FLAGREC_96A2         (0x96A2)
#define FLAGREC_96AE         (0x96AE)
#define FLAGREC_96BA         (0x96BA)
#define DTAB_4450            (0x4450)
#define DTAB_4448            (0x4448)
#define DTAB_445C            (0x445C)
#define DTAB_4738            (0x4738)
#define DTAB_472C            (0x472C)
#define TASKQ_CODE_2E        (0x2E)
#define DTAB_4F2C            (0x4F2C)
#define DTAB_4F24            (0x4F24)
#define VANOS_PAD_AD         (0xAD)
#define VANOS_VLS_IDX_A8     (0xA8)
#define MASK_NOT_0010        (~0x0010)
#define MASK_NOT_0080        (~0x0080)
#define MASK_NOT_0020        (~0x0020)
#define MASK_NOT_0100        (~0x0100)



/* from fault_monitor.c / sensors.c / throttle_adapt.c (430066+) */
#define DTAB_61D0            (0x61D0)
#define FLAGREC_9276         (0x9276)
#define FLAGREC_992A         (0x992A)
#define FLAGREC_9936         (0x9936)

#endif
