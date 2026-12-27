/* layout.h - MS430070 per-version EEPROM/record layout, near table addresses, and version-specific constants.  Selected by SW_VERSION through the shared headers in src/ms43/. */
#ifndef VER_430070_LAYOUT_H
#define VER_430070_LAYOUT_H

/* from adrec.h */
#define ADREC_CHK_LEN        (0x002E)   /* bytes covered by chk = offset of chk */
#define ADREC_LEN            (0x0030)   /* bytes written to EEPROM */
#define ADREC_EE_ADDR        (0x0370)   /* EEPROM address of the record */

/* from bankst.h */
#define BANK_B_STRIDE        (0x15E)   /* block B */

/* from dmtl.c */
#define LAM_TAB_61E4         (0x6034)
#define LAM_TAB_61EC         (0x603C)
#define LAM_TAB_61F4         (0x6044)
#define LAM_TAB_61FC         (0x604C)
#define LAM_TAB_6208         (0x6058)
#define LAM_TAB_6210         (0x6060)

/* from ds2_diag.c */
#define ADC4_CHANNEL_ON      (cfg_o2_dn_present)

/* from ee_records.c */
#define EE15714_PAYLOAD      (4)   /* payload bytes before the checksum word */
#define EE15714_CHK          (2)   /* word index of the checksum */

/* from eeslot.h */
#define EE_REC_V40830        (0x03C8)   /* ee_store_fac_gr_mmv_av: fac_gr_mmv_av */
#define EE_REC_V40164        (0x03C0)   /* ee_store_rec_v40164: v_40164, v_40165 */
#define EE_REC_XE2A0         (0x0342)   /* ee_store_rec_xe2a0: t_ast_rest */
#define EE_REC_V401F3        (0x03C4)   /* ee_store_battery_charge_condition: bat_charge_cond */
#define EE_REC_V404CA        (0x02EE)   /* ee_store_ambient_pressure: amb_press_norm */
#define EE_REC_V4046D        (0x0318)   /* ee_store_rec_v4046d: v_4046D, v_40453 */
#define EE_REC_V40492        (0x036C)   /* ee_store_rec_v40492: v_40492, v_40493 */
#define EE_REC_V405A4        (0x03D4)   /* ee_store_rec_v405a4: v_405A4, v_405A6 (+ n_lim_ctr in 430037) */
#define EE_REC_V40766        (0x0236)   /* ee_store_rec_v40766: km_ctr_pvs_bls, v_4015F, v_40160, ctr_pvs_bls */
#define EE_REC_V40C65        (0x026A)   /* ee_load_fsd_stop_counter: ctr_stop_fsd */
#define EE_REC_BFD10         (0x0308)   /* ee_load_pvs_h_r_flags: lv_pvs_h_r_1, lv_pvs_h_r_2 */
#define EE_REC_V406B2        (0x004E)   /* ee_load_rec_v406b2: v_406B2 and b_FD9C_5 */
#define EE_REC_V410DA        (0x0196)   /* ee_load_rec_v410da: 6 bytes to v_410DA */
#define EE_REC_XE2BB         (0x0310)   /* ee_load_rec_xe2bb: x_E2BB..x_E2C3 */
#define EE_REC_BFD1C12       (0x03D0)   /* ee_load_idle_heat_request: b_FD1C_12 */
#define EE_REC_V40588        (0x019E)   /* ee_load_rec_v40588: 14 bytes v_40588, 14 bytes v_40596, checksum */
#define EE_REC_V40420        (0x030C)   /* ee_store_sa_diag / ee_load_sa_diag: ctr_rest_sa, v_400F5 */
#define EE_REC_V400F7        (0x004A)   /* ee_store_rec_v400f7 / ee_load_cat_variant: cat_conf_variant */
#define EE_REC_V40882        (0x026E)   /* ee_store_idle_pwm_adaptation / ee_load_idle_pwm_adaptation: isapwm_ad_mmv_is, isapwm_dri_ad_mmv_is, v_401EE */
#define EE_REC_XE176         (0x0336)   /* ee_store_tps_ad_bol / ee_load_tps_ad_bol: v_tps_ad_bol_1..v_tps_ad_lih_2, tps_ad_bol_req as EE_FLAG_ON/OFF */
#define EE_REC_V401D8        (0x03CC)   /* ee_store_rec_v401d8 / ee_load_rec_v401d8: v_401D8 */
#define EE_REC_V40508        (0x01BC)   /* ee_store_rec_v40508 / ee_load_rec_v40508: v_40508 block */
#define EE_REC_V40F58        (0x02F2)   /* ee_store_rec_v40f5c / ee_load_rpm_limit_counters: n_lim, trt_n_lim */
#define EE_REC_XE092         (0x0346)   /* ee_store_rec_xe092 / ee_load_rec_xe092: t_tqi_lim_max_save, tqi_lim_ctr, tqi_lim_dif_ctl_act_max, v_404E6.. */
#define EE_REC_V41FE2        (0x03A0)   /* ee_store_rec_v41fe2 / ee_load_rec_v41fe2: v_41FE2.. */
#define EE_REC_XE304         (0x028E)   /* ee_store_knk_ad / ee_load_knk_ad: fac_ron_ad and a table */
#define EE_REC_XE238         (0x023E)   /* ee_store_rec_xe238 / ee_load_er: seg_ad_5, seg_ad_3.. */
#define EE_REC_V40706        (0x031C)   /* ee_store_rec_v40706 / ee_load_km_ctr: t_rel_can_es, temp_mmv_wall_stop_up.. */
#define EE_REC_V41972        (0x0056)   /* ee_store_fault_store / ee_load_fault_store: v_41972, sys_ee_fault_flags, fault-monitor copies */
#define EE_REC_XE1D4         (0x035A)   /* ee_store_rec_xe1d4 / ee_load_rec_xe1d4: vls_cyc_ratio_mv_1, ti_ad_cyl_lam_1_1.. */
#define EE_REC_V40D60        (0x02E0)   /* ee_store_dly_ad / ee_load_dly_ad: cat_diag_1, t_dly_ad_2, bank fac_cat_dly */
#define EE_REC_V40C7C        (0x02D4)   /* ee_store_ti_ad / ee_load_ti_ad: ti_ad_add_1, ti_ad_fac_1, ti_ad_add_2, ti_ad_fac_2 */
#define EE_REC_V40C0C        (0x0278)   /* ee_store_rec_v40c0c / ee_load_rec_v40c0c: v_40C0C, cam_ad_in.. */

/* from fmemrec.h */
#define FMEM_ENV_A           (0x16)   /* v_41052, 6 frames */
#define FMEM_ENV_B           (0x3A)   /* v_41076, 6 frames */
#define FMEM_ENV_C           (0x5E)   /* v_4109A, 6 frames */
#define FMEM_ENV_D           (0x82)   /* v_410BE, 4 frames */
#define FMEM_ENV_A_FL        (0x1A)
#define FMEM_ENV_B_FL        (0x3E)
#define FMEM_ENV_C_FL        (0x62)
#define FMEM_ENV_D_FL        (0x86)
#define FMEM_BLOCK           (0x9A)   /* fmem_snapshot_lam_1 block */
#define FMEM_BLOCK_LEN       (27)   /* bytes of fmem_snapshot_lam_1 stored */
#define FMEM_BLOCK_CLR       (28)   /* bytes of fmem_snapshot_lam_1 cleared when nothing is kept */
#define FMEM_BLOCK_FAULT     (0xB3)   /* = fmem_env_slot_idx (block byte 33/25): fault of the block, 0xFF = any */
#define FMEM_FLAGS           (0xB5)   /* bits 4..6 = b_FD46_6 / _8 / _9 */
#define FMEM_4019A           (0xB6)   /* v_4019A[6] */
#define FMEM_40419           (0xBC)   /* v_40419 */
#define FMEM_PAD             (0xBD)
#define FMEM_CHK             (0xBE)   /* crc16_far over the bytes before it = offset of the check word */
#define FMEM_CHK_W           (95)   /* the same as a word index (FMEM_CHK / 2; a quotient does not fold) */
#define FMEM_LEN             (0x00C0)   /* bytes written to EEPROM */
#define FMEM_EE_ADDR         (0x00D6)   /* EEPROM address of the record */

/* from fuel.c */
#define LA_A5                (0xA1)
#define LA_B3                (0xAE)
#define LA_C5b               (0xBF)
#define LA_C6                (0xC0)

/* from ignition.c */
#define TAB_E4B8_FD32        (0x4A00)   /* lv_ign_coil set */
#define TAB_E4B8             (0x49F8)
#define KNK_REC0             (42)

/* from lambda.c */
#define F5C7A4_NA            (0x9E)   /* word index of the "above" counter */
#define F5C7A4_NB            (0x9F)   /* word index of the "below" counter */

/* from lambda_limits.c */
#define LA_B2                (0xAD)
#define LA_C5                (0xBF)

/* from load_model.c */
#define T_4C60               (0x4F10)
#define desc_ip_vol_im_neg__n__maf_mes       (0x4F1C)
#define desc_ip_vol_im_neg_is__n__maf_mes    (0x4F28)
#define desc_ip_vol_im__n__maf_mes           (0x4F34)
#define desc_ip_vol_im_is__n__maf_mes        (0x4F40)
#define T_4C9C               (0x4F4C)
#define T_4CA4               (0x4F54)
#define T_4CAC               (0x4F5C)
#define T_4CB4               (0x4F64)
#define T_4CC0               (0x4F70)
#define T_4CC8               (0x4F78)
#define T_4CD4               (0x4F84)
#define T_4CDC               (0x4F8C)

/* from opstate.c */
#define TB_f3D3AA_3          (0x4FD4)
#define TB_f3D3AA_4          (0x4FDC)

/* from pedal_diag.c */
#define PVS_TAB_RATIO        (0x44BE)   /* curve of the allowed 1:2 difference over x_E10C */

/* from scheduler.c */
#define TB_f58740_3          (0x49C4)   /* tco limit over tia + 0x80 */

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
#define CH_BYTES_OFS         (0xB2)
#define CH_WORDS_OFS         (0x122)

/* from vanos_main.c */
#define NT_f32C92_DCURVE     (0x4CD2)
#define NT_f32C92_DMAP1      (0x4C96)
#define NT_f32C92_DMAP2      (0x4C8A)
#define FD_f32C92_068        (0x586E)
#define FD_f32C92_071        (0x58B0)
#define FD_f32C92_069        (0x5884)
#define FD_f32C92_072        (0x58C6)
#define CAL_f32C92_IN        (0x4CDA)
#define CAL_f32C92_EX        (0x4D04)

/* promoted from the C sources */
#define TASKQ_CODE_39        (0x39)
#define CAN_RX_FLT_WORD      (v_410E8)
#define DTAB_448C            (0x477C)
#define DTAB_5E7C            (0x415A)
#define DTAB_5E80            (0x415E)
#define DMTL_LEAK_DONE       (b_FD6A_2)
#define DMTL_PUMP_ON         (b_FD6A_0)
#define DMTL_CUR_LIM         (dmtl_ref_cur_lim)
#define DS2_TI_AD_ADD_1      (ti_ad_add_1)
#define DS2_TI_AD_ADD_2      (ti_ad_add_2)
#define DS2_REPLY_LEN_51     (0x4B)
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
#define EE_V40508_LEN        (122)
#define EE_V40508_WORDS      (0x24)
#define EE_V40508_OFS_50     (0x48)
#define EE_V40508_OFS_80     (72)
#define EE_V41FE2_LEN        (32)
#define EE_V41FE2_CHK        (15)
#define FLT_W410E8_KEEP_MASK (0xFFBF)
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
#define FMEM_ACTIVE_ID_END   (0x46)
#define FMEM_REPLY4_VALUE    (HI_BYTE(eng_load))
#define CH_OFS_B1            (0xAC)
#define CH_OFS_C4            (0xBE)
#define CH5D_PAD16_LEN       (0x9A)
#define CH59_PAD14_LEN       (0x26)
#define CH59_PAD66_LEN       (0x31)
#define DTAB_5000            (0x5260)
#define DTAB_5024            (0x5284)
#define CH5A_PAD1A_LEN       (0x24)
#define FUEL_AD_DIV_IDX      (0x9B)
#define FCUT_REQ_MISFIRE_CAT (fcut_req_misfire_cat)
#define IDLE_ECFPWM_A        (v_40123)
#define IDLE_ECFPWM_B        (ecfpwm_igk_off)
#define IDLE_VS_COND         (vs == 0)
#define DTAB_496A            (0x4C32)
#define DTAB_49B6            (0x4C7E)
#define DTAB_4992            (0x4C5A)
#define DTAB_499A            (0x4C62)
#define DTAB_49A2            (0x4C6A)
#define DTAB_49AA            (0x4C72)
#define DTAB_4982            (0x4C4A)
#define DTAB_498A            (0x4C52)
#define DTAB_497A            (0x4C42)
#define DTAB_4972            (0x4C3A)
#define DTAB_61B4            (0x4492)
#define DTAB_61AC            (0x448A)
#define DTAB_61C4            (0x44A2)
#define DTAB_61BC            (0x449A)
#define LAM_W410F8_KEEP_1    (0xFEFF)
#define LAM_W410F8_KEEP_2    (0xFBFF)
#define LAM_W410F8_KEEP_3    (0xF7FF)
#define LAM_W410FA_KEEP_1    (0xFFFB)
#define LAM_W410FA_KEEP_2    (0xFFEF)
#define LAM_W410FA_KEEP_3    (0xFFDF)
#define LAM_B1_RESET_A       (v70_40F96)
#define LAM_B1_RESET_B       (v70_40F92)
#define LAM_B1_RESET_C       (v70_40F94)
#define LAM_B1_RESET_D       (v70_40F98)
#define LAM_B0_RESET_A       (v70_40F86)
#define LAM_B0_RESET_B       (v70_40F82)
#define LAM_B0_RESET_C       (v70_40F84)
#define LAM_B0_RESET_D       (v70_40F88)
#define LAM_PAD2A_LEN        (0x7E)
#define LAM_PADBC_LEN        (7)
#define TASKQ_CODE_33        (0x33)
#define TASKQ_CODE_35        (0x35)
#define TASKQ_CODE_32        (0x32)
#define TASKQ_CODE_34        (0x34)
#define TASKQ_CODE_2D        (0x2D)
#define TASKQ_CODE_36        (0x36)
#define EOL_REC_8DD8         (0x8DCC)
#define TASKQ_CODE_30        (0x30)
#define TASKQ_CODE_37        (0x37)
#define MAIN_LOOP_COUNT_26   (0x26)
#define MAIN_LOOP_COUNT_13   (0x13)
#define OBD_PID_TPS_VALUE    (tps_av)
#define OBD_TX_D1_9F         (0x98)
#define OBD_TX_D2_C0         (0x00)
#define OBD_TX_D1_1F         (0x18)
#define TASKQ_CODE_31        (0x31)
#define CH_OFS_B4            (0xAF)
#define EOL_REC_8C6A         (0x8C6E)
#define DTAB_4EDA            (0x513A)
#define SCHED_MON_BIT_FD0A_6 (lv_amt_inh_mon)
#define TASKQ_CODE_2B        (0x2B)
#define TASKQ_CODE_2C        (0x2C)
#define TASKQ_CODE_2F        (0x2F)
#define TASKQ_CODE_2A        (0x2A)
#define TASKQ_CODE_3A        (0x3A)
#define TASKQ_CODE_38        (0x38)
#define TASKQ_CODE_3D        (0x3D)
#define DTAB_4EBA            (0x5122)
#define VLIM_MON_MASK        (0x7F7F)
#define DTAB_64E6            (0x6336)
#define DTAB_410E            (0x410E)
#define FLAGREC_970E         (0x968C)
#define FLAGREC_971A         (0x9698)
#define FLAGREC_9726         (0x96A4)
#define FLAGREC_96EA         (0x9668)
#define DTAB_4D0C            (0x4D0C)
#define DTAB_4D18            (0x4D18)
#define THR_AD_LIMIT         (c_pvs_grd_gen)
#define DTAB_4CF4            (0x4CF4)
#define DTAB_4D00            (0x4D00)
#define DTAB_4D34            (0x4FE4)
#define DTAB_5A5A            (0x5C62)
#define FLAGREC_9696         (0x9614)
#define FLAGREC_96A2         (0x9620)
#define FLAGREC_96AE         (0x962C)
#define FLAGREC_96BA         (0x9638)
#define DTAB_4450            (0x4740)
#define DTAB_4448            (0x4738)
#define DTAB_445C            (0x474C)
#define DTAB_4738            (0x4A14)
#define DTAB_472C            (0x4A08)
#define TASKQ_CODE_2E        (0x2E)
#define DTAB_4F2C            (0x518C)
#define DTAB_4F24            (0x5184)
#define VANOS_PAD_AD         (0xA8)
#define VANOS_VLS_IDX_A8     (0xA4)
#define MASK_NOT_0010        (~0x0001)
#define MASK_NOT_0080        (~0x0008)
#define MASK_NOT_0020        (~0x0002)
#define MASK_NOT_0100        (~0x0010)



/* 430070-specific flags, RAM variables, and CAN TX object 11 */
extern bit b70_FD1A_3, b70_FD1A_4, b70_FD2E_9, b70_FD4C_0;
extern uint16 x70_E1B2, x70_E36A;
extern uint8 v70_40126;
extern volatile uint16 x70_EFB0, x70_EFB6, x70_EFCE, x70_EFB8; extern uint16 x70_EFBA, x70_EFBC, x70_EFBE;
extern void f70_1C942(void), f70_1C946(void);

#endif
