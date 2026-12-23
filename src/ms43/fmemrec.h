/* fmemrec.h - EEPROM record of the fault memory (written by fmem_ee_save, read back by fmem_ee_restore).
 * The record is built in the EEPROM buffer i_F9C0 (adrec.h style: byte offsets per version, because
 * 430037 has one fault word less and a shorter freeze block).
 *
 * Environment frames: faults whose definition has FDEF_ENV6 keep three 6-byte frames, one in each of the
 * tables v_41052 / v_41076 / v_4109A (6 slots); faults with FDEF_ENV4 keep one in v_410BE (4 slots).
 * fmem_env_slot_find(n) gives the slot (0..5, or 6..9 for the 4-slot table, 0xFF for none). */
#ifndef FMEMREC_H
#define FMEMREC_H

/* fault definition flags (c_6D08F[n].f, byte 1 of the 22-byte definition c_6D08E[n]) */
#define FDEF_OBD            0x10    /* OBD (emission) code: counted in PID 01, reported in modes 3/7, copied to FMON flags */
#define FDEF_ENV6           0x20    /* frames in the three 6-slot tables */
#define FDEF_ENV4           0x40    /* frame in the 4-slot table */
#define FDEF_ENV            (FDEF_ENV6 | FDEF_ENV4)

#define FMEM_FRAME          6       /* bytes per environment frame */
#define FMEM_SLOTS6         6
#define FMEM_SLOTS4         4
#define FMEM_FRAME_FL       4       /* frame byte with the frame flags */
#define FMEM_FRAME_USED     0x40    /* frame holds data (restored from EEPROM only when set, zeroed when clear) */

/* byte offsets in the record (i_F9C0) */
#define FMEM_WORDS          0                       /* v_4110C[FAULT_WORDS] */
#define FMEM_W411C4         (2 * FAULT_WORDS)       /* v_411C4 */
#define FMEM_ENV_A          VSEL(0x18, 0x16)        /* v_41052, 6 frames */
#define FMEM_ENV_B          VSEL(0x3C, 0x3A)        /* v_41076, 6 frames */
#define FMEM_ENV_C          VSEL(0x60, 0x5E)        /* v_4109A, 6 frames */
#define FMEM_ENV_D          VSEL(0x84, 0x82)        /* v_410BE, 4 frames */
/* the flag byte of frame 0 of each table (= table offset + FMEM_FRAME_FL; written out, the sum does not fold) */
#define FMEM_ENV_A_FL       VSEL(0x1C, 0x1A)
#define FMEM_ENV_B_FL       VSEL(0x40, 0x3E)
#define FMEM_ENV_C_FL       VSEL(0x64, 0x62)
#define FMEM_ENV_D_FL       VSEL(0x88, 0x86)
#define FMEM_BLOCK          VSEL(0x9C, 0x9A)        /* v_4102E block */
#define FMEM_BLOCK_LEN      VSEL(35, 27)            /* bytes of v_4102E stored */
#define FMEM_BLOCK_CLR      VSEL(36, 28)            /* bytes of v_4102E cleared when nothing is kept */
#define FMEM_BLOCK_FAULT    VSEL(0xBD, 0xB3)        /* = fmem_env_slot_idx (block byte 33/25): fault of the block, 0xFF = any */
#define FMEM_FLAGS          VSEL(0xBF, 0xB5)        /* bits 4..6 = b_FD46_6 / _8 / _9 */
#define FMEM_4019A          VSEL(0xC0, 0xB6)        /* v_4019A[6] */
#define FMEM_40419          VSEL(0xC6, 0xBC)        /* v_40419 */
#define FMEM_PAD            VSEL(0xC7, 0xBD)
#define FMEM_CHK            VSEL(0xC8, 0xBE)        /* crc16_far over the bytes before it = offset of the check word */
#define FMEM_CHK_W          VSEL(100, 95)           /* the same as a word index (FMEM_CHK / 2; a quotient does not fold) */
#define FMEM_LEN            VSEL(0x00CA, 0x00C0)    /* bytes written to EEPROM */
#define FMEM_EE_ADDR        VSEL(0x00D6, 0x00D4)    /* EEPROM address of the record */
#define FMEM_NOFAULT        0xFF                    /* FMEM_BLOCK_FAULT: the block belongs to no single fault */

#endif
