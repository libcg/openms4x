/* layout.h - MS42 011025 per-version layout, table addresses, and constants. */
#ifndef VER_011025_LAYOUT_H
#define VER_011025_LAYOUT_H

/* f_738CE initial byte stored to v_E598 */
#define F738CE_INIT_BYTE    (0xE0)

/* flash_block_scan maximum checksummed record length */
#define FLASH_REC_MAX_LEN   (0x03F2)

/* Fault memory table dimensions */
#define FAULT_RECORDS       (0x93)
#define FMEM_BLOCK_CLR      (0x1C)

/* Fault record numbers */
#define FLT_CAM_EX          (3)
#define FLT_BRAKE_SW_PLAUS  (133)
#define FLT_TCO_PLAUS       (34)
#define TASK_CAM_PULSE_HI   (0x12)

#define FMEM_ACTIVE_ID_END  0x4B
#endif

/* f_327C2 rear O2 switching threshold offsets */
#define VLS_INI_RA_OFS      (0xAE)
#define VLS_INI_RB_OFS      (0xAF)

/* f_16EFE purge pointer byte offsets */
#define CP_PTR_BD1_OFS      (0xC5)
#define CP_PTR_BD2_OFS      (0xC6)

/* f_214BC cooling fan PWM lookup tables */
#define FAN_PWM_X_TBL       (0x145C)
#define FAN_PWM_Z_TBL       (0x3F36)
#define FAN_CORR_X_TBL      (0x0C10)
#define FAN_CORR_Z_TBL      (0x80F0)
