/* layout.h - MS42 0110C6 per-version layout, table addresses, and constants. */
#ifndef VER_0110C6_LAYOUT_H
#define VER_0110C6_LAYOUT_H

/* f_738CE initial byte stored to v_E598 */
#define F738CE_INIT_BYTE    (0xEC)

/* flash_block_scan maximum checksummed record length */
#define FLASH_REC_MAX_LEN   (0x03E6)

/* Fault memory table dimensions */
#define FAULT_RECORDS       (0x93)
#define FMEM_BLOCK_CLR      (0x1C)

/* Fault record numbers */
#define FLT_CAM_EX          (3)
#define FLT_BRAKE_SW_PLAUS  (136)
#define FLT_TCO_PLAUS       (34)
#define TASK_CAM_PULSE_HI   (0x1E)

#define FMEM_ACTIVE_ID_END  0x4A
#endif

/* f_327C2 rear O2 switching threshold offsets */
#define VLS_INI_RA_OFS      (0xB9)
#define VLS_INI_RB_OFS      (0xBA)

/* f_16EFE purge pointer byte offsets */
#define CP_PTR_BD1_OFS      (0xD1)
#define CP_PTR_BD2_OFS      (0xD2)

/* f_214BC cooling fan PWM lookup tables */
#define FAN_PWM_X_TBL       (0x14DE)
#define FAN_PWM_Z_TBL       (0x80F0)
#define FAN_CORR_X_TBL      (0x0C87)
#define FAN_CORR_Z_TBL      (0x81EA)
