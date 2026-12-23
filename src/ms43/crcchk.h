/* crcchk.h: state word rom_crc_status of the background ROM check rom_crc_check.  Three areas are checked a slice per call:
   the boot area (fc_03C24 range and CRC), the program area (range table c_6FDE4, CRC c_6FDE0) and the
   calibration area (range table c_73FE4, CRC cal_cks, see cal/).  Each area has the same five bits:
   START (requested), RUN (in progress), OK (CRC equal), DONE (result ready for rom_crc_report) and NONE (no range
   table: DONE without a check).  rom_crc_report reports a failed area to the fault memory, clears DONE and sets the
   area-checked flag (b_FD26_2 boot, b_FD26_4 program, b_FD26_3 calibration). */
#ifndef CRCCHK_H
#define CRCCHK_H

#define CRC_CAL_OK      0x0001
#define CRC_CAL_RUN     0x0002
#define CRC_CAL_START   0x0004
#define CRC_CAL_DONE    0x0008
#define CRC_CAL_NONE    0x0010
#define CRC_PROG_OK     0x0020
#define CRC_PROG_RUN    0x0040
#define CRC_PROG_START  0x0080
#define CRC_PROG_DONE   0x0100
#define CRC_PROG_NONE   0x0200
#define CRC_BOOT_OK     0x0400
#define CRC_BOOT_RUN    0x0800
#define CRC_BOOT_START  0x1000
#define CRC_BOOT_DONE   0x2000
#define CRC_BOOT_NONE   0x4000
#define CRC_BUSY        (CRC_BOOT_START | CRC_BOOT_RUN | CRC_PROG_START | CRC_PROG_RUN | CRC_CAL_START | CRC_CAL_RUN)
#define CRC_PROG_CAL    0x03FF  /* every program- and calibration-area bit */

#define CRC_NO_TABLE    0xFFFFFFFF  /* first range start still erased: the area has no range table */

/* slice sizes passed to crc16_table_update */
#define CRC_SLICE       10
#define CRC_PROG_SLICE  0x28

#define CRC_ALL_CHECKED (b_FD26_2 && b_FD26_4 && b_FD26_3)   /* every area has a result */

/* sys_ee_fault_flags bit and fmon_report_ee code for a failed area (rom_crc_report) */
#define CRC_ERR_BOOT    0x0080
#define CRC_ERR_PROG    0x0100
#define CRC_ERR_CAL     0x0200

#endif
