/* obd.h: OBD-II (SAE J1979) diagnostic services as answered by obd_service_dispatch.  Identified from the code: the positive
   reply code is the request mode | 0x40, the reply header is the ISO 9141-2 / KWP2000 functional header
   48 6B <ECU address>, and the mode-1 cases are the standard PIDs (both banks only when eol_test_mode == 2). */
#ifndef OBD_H
#define OBD_H

/* reply header x_E600..x_E602 */
#define OBD_HDR_PRIO        0x48    /* header byte 1 of a response */
#define OBD_HDR_TARGET      0x6B    /* header byte 2 of a response (to the tester) */
#define OBD_ECU_ADDR        0x12    /* header byte 3: this ECU */
#define OBD_POS_REPLY       0x40    /* x_E603 = request mode | OBD_POS_REPLY */

/* v_40094: request mode */
#define OBD_MODE_CURRENT    1       /* current data, PID in x_E612 */
#define OBD_MODE_FREEZE     2       /* freeze-frame data, PID x_E612, frame x_E613 */
#define OBD_MODE_DTC        3       /* stored (confirmed) trouble codes */
#define OBD_MODE_CLEAR      4       /* clear trouble codes */
#define OBD_MODE_O2TEST     5       /* oxygen sensor test results, TID x_E612, sensor x_E613 */
#define OBD_MODE_MONITOR    6       /* on-board monitoring test results */
#define OBD_MODE_PENDING    7       /* pending trouble codes */
#define OBD_MODE_VEHINFO    9       /* vehicle information */

/* the per-mode replies (x_E603) */
#define OBD_REPLY_CURRENT   0x41
#define OBD_REPLY_FREEZE    0x42
#define OBD_REPLY_CLEAR     0x44
#define OBD_REPLY_O2TEST    0x45
#define OBD_REPLY_MONITOR   0x46
#define OBD_REPLY_VEHINFO   0x49

/* mode 1 / 2 PIDs */
#define PID_SUPPORTED_01_20 0x00
#define PID_MONITOR_STATUS  0x01
#define PID_FREEZE_DTC      0x02
#define PID_FUEL_SYS        0x03
#define PID_LOAD            0x04
#define PID_COOLANT         0x05
#define PID_STFT_B1         0x06
#define PID_LTFT_B1         0x07
#define PID_STFT_B2         0x08
#define PID_LTFT_B2         0x09
#define PID_RPM             0x0C
#define PID_SPEED           0x0D
#define PID_TIMING_ADV      0x0E
#define PID_IAT             0x0F
#define PID_MAF             0x10
#define PID_THROTTLE        0x11
#define PID_SEC_AIR         0x12
#define PID_O2_PRESENT      0x13
#define PID_O2_B1S1         0x14
#define PID_O2_B1S2         0x15
#define PID_O2_B2S1         0x18
#define PID_O2_B2S2         0x19
#define PID_OBD_STANDARD    0x1C
#define PID_SUPPORTED_21_40 0x20
#define PID_DIST_MIL        0x21
#define PID_SUPPORTED_41_60 0x40
#define O2_NO_TRIM          0xFFFF  /* second argument of an O2 sensor reply: no fuel-trim byte (J1979 FF = not used) */

/* mode 5 TIDs */
#define TID_SUPPORTED_01_20 0x00
#define TID_RICH_LEAN_V     0x01    /* rich-to-lean sensor threshold voltage */
#define TID_LEAN_RICH_V     0x02    /* lean-to-rich sensor threshold voltage */
#define TID_LOW_V_SWITCH    0x03    /* low sensor voltage for switch time */
#define TID_HIGH_V_SWITCH   0x04    /* high sensor voltage for switch time */
#define TID_RICH_LEAN_T     0x05    /* rich-to-lean switch time */
#define TID_LEAN_RICH_T     0x06    /* lean-to-rich switch time */
#define TID_PERIOD          0x09    /* time between sensor transitions */
#define TID_SUPPORTED_21_40 0x20
#define TID_SUPPORTED_41_60 0x40
#define O2_SENSOR_B1S1      0x01    /* mode 5 x_E613 */
#define O2_SENSOR_B2S1      0x10

/* mode 9 InfoTypes */
#define INF_SUPPORTED       0x00
#define INF_VIN_COUNT       0x01
#define INF_VIN             0x02
#define INF_CALID_COUNT     0x03
#define INF_CALID           0x04
#define INF_CVN_COUNT       0x05
#define INF_CVN             0x06

/* mode 3/7 reply: three two-byte codes per frame */
#define OBD_DTC_BYTES       6
#define OBD_DTC_CODE        0x3FFF  /* the code without the system letter bits 14..15 (P = 00) */
#define OBD_LEN_DTC         11      /* obd_tx_len: 3 header + mode + 6 data + checksum */
#define OBD_LEN_CLEAR       5       /* 3 header + mode + checksum */

/* obd_tx_more: reply state */
#define OBD_DONE            0
#define OBD_MORE            1       /* more codes follow in another frame */
#define OBD_NO_REPLY        2       /* unsupported PID/TID or nothing to report */

/* PID_MONITOR_STATUS reply (obd_pid01_monitor_status): data bytes A..D in obd_tx_d0..obd_tx_d3 */
#define MON_A_MIL           0x80    /* byte A bit 7: MIL on; bits 0..6 = number of codes */
#define MON_B_CONTINUOUS    0x07    /* byte B: misfire, fuel system and component monitors supported */
#define MON_C_CAT           0x01    /* byte C (supported) / D (not complete): catalyst */
#define MON_C_EVAP          0x04    /* evaporative system */
#define MON_C_SEC_AIR       0x08    /* secondary air */
#define MON_C_O2            0x20    /* oxygen sensor */
#define MON_C_O2_HEATER     0x40    /* oxygen sensor heater */
#define MON_C_ALL           0x6D    /* CAT | EVAP | SEC_AIR | O2 | O2_HEATER */
#define OBD_LEN_MONITOR     10      /* obd_tx_len: 3 header + mode + PID + 4 data + checksum */
#define OBD_DTC_MIL         0x8000  /* bit 15 of a definition's code word: the code lights the MIL */

#define OBD_EXTRA_MAX       3       /* v_40502: codes obd_dtc_count reports without a fault record (c_dtc_mis_frs/B2/B4) */

#endif
