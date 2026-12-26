/* fmemrec.h - EEPROM record of the fault memory (written by fmem_ee_save, read back by fmem_ee_restore).
 * The record is built in the EEPROM buffer i_F9C0 (adrec.h style: byte offsets per version, because
 * 430056 and 430037 have one fault word less and a shorter freeze block than 430069).
 *
 * Environment frames: faults whose definition has FDEF_ENV6 keep three 6-byte frames, one in each of the
 * tables v_41052 / v_41076 / v_4109A (6 slots); faults with FDEF_ENV4 keep one in v_410BE (4 slots).
 * fmem_env_slot_find(n) gives the slot (0..5, or 6..9 for the 4-slot table, 0xFF for none). */
#ifndef FMEMREC_H
#define FMEMREC_H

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
#define FMEM_WORDS          0                               /* v_4110C[FAULT_WORDS] */
#define FMEM_W411C4         (2 * FAULT_WORDS)               /* v_411C4 */
/* the flag byte of frame 0 of each table (= table offset + FMEM_FRAME_FL; written out, the sum does not fold) */
#define FMEM_NOFAULT        0xFF                            /* FMEM_BLOCK_FAULT: the block belongs to no single fault */

#endif
