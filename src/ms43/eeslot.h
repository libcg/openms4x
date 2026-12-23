/* EEPROM slots of the small checksummed records built in the scratch buffer i_F9C0 (crc16_far = checksum of the
   payload, ee_write_block(slot, record length, 1) = queue the EEPROM write).  The slot layout differs between the
   programs, so every slot is VSEL(430069, 430037).  Each slot is named after the variable its record holds. */
#ifndef EESLOT_H
#define EESLOT_H

#define EE_REC_V40830   VSEL(0x03D8, 0x03B0)   /* ee_store_rec_v40830: v_40830 */
#define EE_REC_V40164   VSEL(0x03D0, 0x03A8)   /* ee_store_rec_v40164: v_40164, v_40165 */
#define EE_REC_XE2A0    VSEL(0x0354, 0x032E)   /* ee_store_rec_xe2a0: x_E2A0 */
#define EE_REC_V401F3   VSEL(0x03D4, 0x03AC)   /* ee_store_rec_v401f3: bat_charge_cond */
#define EE_REC_V404CA   VSEL(0x0300, 0x02EC)   /* ee_store_rec_v404ca: amb_press_norm */
#define EE_REC_V4046D   VSEL(0x032A, 0x0308)   /* ee_store_rec_v4046d: v_4046D, v_40453 */
#define EE_REC_V40492   VSEL(0x037E, 0x0358)   /* ee_store_rec_v40492: v_40492, v_40493 */
#define EE_REC_V405A4   VSEL(0x03DC, 0x02F0)   /* ee_store_rec_v405a4: v_405A4, v_405A6 (+ v_403F6 in 430037) */
#define EE_REC_V40766   VSEL(0x0248, 0x0234)   /* ee_store_rec_v40766: v_40766, v_4015F, v_40160, v_40154 */

/* records read back with EE_LOAD (ee_records.c); slots that are the same in both programs are plain literals */
#define EE_REC_C6FFB2   0x0032                 /* ee_load_rec_c6ffb2: 8 bytes compared with c_6FFB2; a mismatch sets b_FD46_5 */
#define EE_REC_XE2DC    0x0026                 /* ee_load_rec_xe2dc: x_E2DC, x_E2E0, x_E2E4 */
#define EE_REC_V40172   0x003C                 /* ee_load_rec_v40172: v_40172..v_40175 */
#define EE_REC_V40C65   VSEL(0x027C, 0x0268)   /* ee_load_rec_v40c65: v_40C65 */
#define EE_REC_BFD10    VSEL(0x031A, 0x02F8)   /* ee_load_rec_bfd10: b_FD10_2, b_FD10_3 */
#define EE_REC_V406B2   VSEL(0x004E, 0x004C)   /* ee_load_rec_v406b2: v_406B2 and b_FD9C_5 */
#define EE_REC_V410DA   VSEL(0x01A0, 0x0194)   /* ee_load_rec_v410da: 6 bytes to v_410DA */
#define EE_REC_XE2BB    VSEL(0x0322, 0x0300)   /* ee_load_rec_xe2bb: x_E2BB..x_E2C3 */
#define EE_REC_BFD1C12  0x03E6                 /* ee_load_rec_bfd1c12: b_FD1C_12 (430069 only) */
#define EE_REC_V404C1   0x03EA                 /* ee_load_rec_v404c1: v_404C1 (430069 only) */
#define EE_REC_V40588   VSEL(0x01A8, 0x019C)   /* ee_load_rec_v40588: 14 bytes v_40588, 14 bytes v_40596, checksum */

#define EE_REC_V40420   VSEL(0x031E, 0x02FC)   /* ee_store_sa_diag / ee_load_sa_diag: v_40420, v_400F5 */
#define EE_REC_V400F7   VSEL(0x004A, 0x0048)   /* ee_store_rec_v400f7 / ee_load_cat_variant: cat_conf_variant */
#define EE_REC_V40882   VSEL(0x0280, 0x026C)   /* ee_store_rec_v40882 / ee_load_rec_v40882: v_40882, v_4088C, v_401EE */
#define EE_REC_XE176    VSEL(0x0348, 0x0322)   /* ee_store_tps_ad_bol / ee_load_tps_ad_bol: x_E176..x_E174, tps_ad_bol_req as EE_FLAG_ON/OFF */
#define EE_REC_V40824   0                      /* ee_store_rec0_v40824 / ee_load_rec0_v40824: eng_run_time_ee (checked by ee_u16_seq_check) */
#define EE_REC_V401DF   6                      /* ee_store_rec_v401df / tipr_syn_ee_check: tipr_syn_ee_code (checked by fuel_u8_seq_check) */
#define EE_REC_V401E8   0x0018                 /* immo_ee_write_a / immo_ee_read: v_401E8 and scratch_u32 */
#define EE_REC_V401E8_2 10                     /* immo_ee_write_a / immo_ee_read: second copy of EE_REC_V401E8 */
#define EE_REC_BFD9C    0x0042                 /* ee_store_rec_bfd9c / ee_load_rec_bfd9c: b_FD9C_* flags */
#define EE_REC_V401D8   0x03E2                 /* ee_store_rec_v401d8 / ee_load_rec_v401d8: v_401D8 */
#define EE_REC_V40508   VSEL(0x01C6, 0x01BA)   /* ee_store_rec_v40508 / ee_load_rec_v40508: v_40508 block */
#define EE_REC_V40F58   0x0304                 /* ee_store_rec_v40f5c / ee_load_rec_v40f58: v_40F58, v_40F5A (430069 only) */
#define EE_REC_XE092    VSEL(0x0358, 0x0332)   /* ee_store_rec_xe092 / ee_load_rec_xe092: x_E092, x_E094, x_E0A2, v_404E6.. */
#define EE_REC_V41FE2   VSEL(0x03B0, 0x038C)   /* ee_store_rec_v41fe2 / ee_load_rec_v41fe2: v_41FE2.. */
#define EE_REC_XE304    VSEL(0x02A0, 0x028C)   /* ee_store_knk_ad / ee_load_knk_ad: fac_ron_ad and a table */
#define EE_REC_XE238    VSEL(0x0250, 0x023C)   /* ee_store_rec_xe238 / ee_load_er: x_E238, x_E23A.. */
#define EE_REC_V40706   VSEL(0x032E, 0x030C)   /* ee_store_rec_v40706 / ee_load_km_ctr: v_40706, v_405C4.. */
#define EE_REC_V41972   VSEL(0x0056, 0x0054)   /* ee_store_fault_store / ee_load_fault_store: v_41972, sys_ee_fault_flags, fault-monitor copies */
#define EE_REC_XE1D4    VSEL(0x036C, 0x0346)   /* ee_store_rec_xe1d4 / ee_load_rec_xe1d4: x_E1D4, v_4075A.. */
#define EE_REC_V40D60   VSEL(0x02F2, 0x02DE)   /* ee_store_dly_ad / ee_load_dly_ad: v_40D60, v_40E2C, bank m_40CC8 */
#define EE_REC_V40C7C   VSEL(0x02E6, 0x02D2)   /* ee_store_ti_ad / ee_load_ti_ad: ti_ad_add_1, ti_ad_fac_1, ti_ad_add_2, ti_ad_fac_2 */
#define EE_REC_V40C0C   VSEL(0x028A, 0x0276)   /* ee_store_rec_v40c0c / ee_load_rec_v40c0c: v_40C0C, v_40951.. */

#define EE_FLAG_ON      0xAAAA                 /* ee_store_tps_ad_bol: tps_ad_bol_req set, stored as a bit pattern */
#define EE_FLAG_OFF     0x5555                 /* ee_store_tps_ad_bol: tps_ad_bol_req clear (~EE_FLAG_ON) */
#define EE_NO_VALUE     0xFFFF                 /* a record word still all ones: never written, the loader falls back to its default */

/* EE_LOAD(slot, len, ck): read a len-byte record into i_F9C0 (ee_read_block) and accept it when its last word p[ck]
   equals the checksum crc16_far of the len - 2 payload bytes.  EE_STORE(slot, len, ck): put the checksum in p[ck]
   and queue the write (ee_write_block).  ck is passed separately because c166cc does not fold a constant expression
   inside an index.  Both expect uint16 *p = i_F9C0 in the caller. */
#define EE_LOAD(slot, len, ck) \
    (ee_read_block(slot, len, 1) == 1 && p[ck] == crc16_far((const far_uint8 *)i_F9C0, (len) - 2))
#define EE_STORE(slot, len, ck) \
    p[ck] = crc16_far((const far_uint8 *)i_F9C0, (len) - 2); \
    ee_write_block(slot, len, 1)
/* the same for records read through a struct pointer r whose last word is r->chk */
#define EE_LOAD_CHK(slot, len, r) \
    (ee_read_block(slot, len, 1) == 1 && (r)->chk == crc16_far((const far_uint8 *)i_F9C0, (len) - 2))
#define EE_STORE_CHK(slot, len, r) \
    (r)->chk = crc16_far((const far_uint8 *)i_F9C0, (len) - 2); \
    ee_write_block(slot, len, 1)

/* EE_REC_V40D60 (14 bytes): written by ee_store_dly_ad, read back by ee_load_dly_ad */
struct ee_rec_v40d60 {
    sint16 v40cbe;      /* bank 0 adaptation value, limited to c_t_dly_ad_min..c_t_dly_ad_max */
    sint16 v40e2c;      /* bank 1 adaptation value */
    uint16 v40d60;
    uint16 v40ece;
    uint16 m40cc8[2];   /* BANK_B(0/1).m_40CC8 */
    uint16 chk;
};

#endif
