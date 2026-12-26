/* EEPROM slots of the small checksummed records built in the scratch buffer i_F9C0 (crc16_far = checksum of the
   payload, ee_write_block(slot, record length, 1) = queue the EEPROM write).  The slot layout differs between the
   programs, so every slot is defined per version in ver/<SW_VERSION>/layout.h.  Each slot is named after the variable its record holds. */
#ifndef EESLOT_H
#define EESLOT_H

#if SW_VERSION == 430069
#include "ver/430069/layout.h"
#elif SW_VERSION == 430066
#include "ver/430066/layout.h"
#elif SW_VERSION == 430064
#include "ver/430064/layout.h"
#elif SW_VERSION == 430056
#include "ver/430056/layout.h"
#elif SW_VERSION == 430055
#include "ver/430055/layout.h"
#elif SW_VERSION == 430070
#include "ver/430070/layout.h"
#elif SW_VERSION == 430037
#include "ver/430037/layout.h"
#else
#error "Unsupported SW_VERSION"
#endif


/* records read back with EE_LOAD (ee_records.c); slots that are the same in both programs are plain literals */
#define EE_REC_C6FFB2   0x0032                 /* ee_load_rec_c6ffb2: 8 bytes compared with c_6FFB2; a mismatch sets b_FD46_5 */
#define EE_REC_XE2DC    0x0026                 /* ee_load_rec_xe2dc: x_E2DC, x_E2E0, x_E2E4 */
#define EE_REC_V40172   0x003C                 /* ee_load_rec_v40172: v_40172..v_40175 */
#define EE_REC_V404C1   0x03EA                 /* ee_load_rec_v404c1: v_404C1 (430069 only) */

#define EE_REC_V40824   0                      /* ee_store_rec0_v40824 / ee_load_rec0_v40824: eng_run_time_ee (checked by ee_u16_seq_check) */
#define EE_REC_V401DF   6                      /* ee_store_rec_v401df / tipr_syn_ee_check: tipr_syn_ee_code (checked by fuel_u8_seq_check) */
#define EE_REC_V401E8   0x0018                 /* immo_ee_write_a / immo_ee_read: v_401E8 and scratch_u32 */
#define EE_REC_V401E8_2 10                     /* immo_ee_write_a / immo_ee_read: second copy of EE_REC_V401E8 */
#define EE_REC_BFD9C    0x0042                 /* ee_store_rec_bfd9c / ee_load_rec_bfd9c: b_FD9C_* flags */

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
