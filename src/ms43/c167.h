/* c167.h - field masks of the C167 on-chip peripherals used by the ECU code (from the public C167
 * user's manual register layouts; no ECU-specific content). */
#ifndef C167_H
#define C167_H
/* CCMx capture/compare mode registers: four 4-bit fields (CCMODn + ACCn), field k controls channel
 * 4 * x + k (CCM0: CC0..CC3, CCM1: CC4..CC7, ... CCM6: CC24..CC27) */
#define CCM_CH0     0x000F
#define CCM_CH1     0x00F0
#define CCM_CH2     0x0F00
#define CCM_CH3     0xF000
/* On-chip CAN module at 0xEE00 (register layout as in the C167 CAN chapter: control/status, port control,
 * bit timing, masks, then 15 message objects of 16 bytes). */
#define CAN_CSR_ADDR    0xEE00  /* control/status */
#define CAN_PCIR_ADDR   0xEE02  /* port control / interrupt (low byte: port control) */
#define CAN_BTR_ADDR    0xEE04  /* bit timing */
#define CAN_GMS_ADDR    0xEE06  /* global mask short */
#define CAN_UGML_ADDR   0xEE08  /* global mask long, upper */
#define CAN_LGML_ADDR   0xEE0A  /* global mask long, lower */
#define CAN_UMLM_ADDR   0xEE0C  /* last-message mask, upper */
#define CAN_LMLM_ADDR   0xEE0E  /* last-message mask, lower */
#define CAN_OBJ_ADDR    0xEE10  /* message object 1; object n at CAN_OBJ_ADDR + 16 (n - 1) */
#define CAN_OBJECTS     15
#define CAN_DATA_LEN    8
/* CSR: control in the low byte, status in the high byte */
#define CAN_CSR_INIT    0x0001
#define CAN_CSR_IE      0x0002
#define CAN_CSR_EIE     0x0008
#define CAN_CSR_CCE     0x0040  /* configuration change enable */
#define CAN_CSR_LEC     0x0700  /* last error code; 7 = unused, written so a new code can be seen */
#define CAN_CSR_BOFF    0x8000  /* bus off */
#define CAN_CSR_START   0x074B  /* LEC | CCE | EIE | IE | INIT: configure with interrupts enabled */
#define CAN_CSR_RUN     0xFFBE  /* & mask: clear CCE and INIT, the module joins the bus */
#define CAN_MASK_ALL_HI 0xFFFF  /* every identifier bit must match (upper mask word) */
#define CAN_MASK_ALL_LO 0xF8FF  /* the same for the lower word (bits 0..2 of its low byte are unused) */
/* message control MCR: 2-bit fields, 01 = reset, 10 = set */
#define CAN_MCR_OFF     0x5555  /* every field reset: MSGVAL clear, object unused */
#define CAN_MCR_TX      0x55A5  /* MSGVAL and TXIE set, RXIE and INTPND reset */
#define CAN_MCR_RX      0x5599  /* MSGVAL and RXIE set, TXIE and INTPND reset */
#endif
