/* protos.h - shared MS42 function prototypes (0110C6 address comments). */
#ifndef MS42_PROTOS_H
#define MS42_PROTOS_H

#include "ms42.h"

/* CRC / utility */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */

/* Flash table & block scan */
extern uint16 flash_count_ff_words(const far_uint16 *p, uint16 n);         /* 0110C6: 0x7647E */
extern void flash_block_scan(uint8 *st, uint32 base, uint16 n);            /* 0110C6: 0x764CA */
extern void flash_table_slot_scan(void);                                   /* 0110C6: 0x7684E */
extern void flash_scan_erased_flags(uint8 *flags, uint32 base, uint16 n);  /* 0110C6: 0x76942 */
extern void flash_table_record_read(const far_uint8 *src);                 /* 0110C6: 0x76354 */


/* Saturating math helpers */
extern uint8 add_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x6019E */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x601F8 */
extern uint8 mul_hi_shr7_u8(uint8 a, uint8 b);              /* 0110C6: 0x606E2 */

/* Fault memory & reporting */
extern void fmem_clear(void);                               /* 0110C6: 0x73402 */
extern void fmem_snapshot_mask_init(void);                  /* 0110C6: 0x3B878 */
extern void hw_cam_vanos_vars_init(void);                   /* 0110C6: 0x1D70A */
extern void fmem_v40588_buf_clear(void);                    /* 0110C6: 0x3B8FE */
extern void ee_init20_init24_zero(void);                    /* 0110C6: 0x735F8 */
extern void fmon_capture_env(uint8 k);                      /* 0110C6: 0x3BA24 */
extern uint8 fmem_env_slot_find(uint8 k);                   /* 0110C6: 0x3BB70 */
extern void dtc_clear_all(void);                            /* 0110C6: 0x3C724 */
extern void fault_entry_flags_a(uint8 k);                   /* 0110C6: 0x3C8D0 */
extern void fault_entry_flags_b(uint8 k);                   /* 0110C6: 0x3CA62 */
extern void fmem_entry_env_capture(uint8 k);                /* 0110C6: 0x3CC76 */
extern void n_3CEAC(void);
#if SW_GEN >= 0x0110AB
extern void n_3CECC(uint8 *d, uint8 *s);
#else
extern void n_3CECC(uint8 j, uint8 *s);
#endif
extern void n_3CF92(uint8 *p);


/* Fixed-point & saturating arithmetic helpers (segment 0x06) */
extern uint16 abs_s16_to_u16(sint16 v);                     /* 0110C6: 0x60000 */
extern sint16 add_s16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60148 */
extern uint16 add_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern uint16 absdiff_u16(uint16 a, uint16 b);              /* 0110C6: 0x60204 */
extern uint16 sub_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);         /* 0110C6: 0x6034A */
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c); /* 0110C6: 0x60362 */
extern sint16 mulfrac_s16(sint16 a, uint16 b);              /* 0110C6: 0x604AE */
extern uint16 mulfrac_u16(uint16 a, uint16 b);              /* 0110C6: 0x60578 */
extern sint16 clamp_s16(sint16 v, sint16 lo, sint16 hi);    /* 0110C6: 0x60846 */

#endif
