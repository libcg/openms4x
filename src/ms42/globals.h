/* globals.h - RAM objects used by the first matching MS42 leaves.
 * Addresses are the 0110C6 addresses encoded in the symbol names.
 */
#include "ms42.h"

extern bit b_FD08_0;
extern bit b_FD08_10;
extern bit b_FD08_11;
extern bit b_FD08_12;
extern bit b_FD08_14;
extern bit b_FD08_15;
extern bit b_FD08_8;
extern bit b_FD08_9;
extern bit b_FD0A_13;
extern bit b_FD0A_9;
extern bit b_FD0C_0;
extern bit b_FD0E_10;
extern bit b_FD0E_11;
extern bit b_FD0E_9;
extern bit b_FD10_10;
extern bit b_FD10_11;
extern bit b_FD10_8;
extern bit b_FD12_12;
extern bit b_FD12_13;
extern bit b_FD14_0;
extern bit b_FD14_1;
extern bit b_FD14_2;
extern bit b_FD14_3;
extern bit b_FD14_4;
extern bit b_FD14_6;
extern bit b_FD1C_6;
extern bit b_FD1C_8;
extern bit b_FD1E_0;
extern bit b_FD1E_2;
extern bit b_FD26_1;
extern bit b_FD2A_14;
extern bit b_FD3A_5;
extern bit b_FD3A_6;
extern bit b_FD3A_9;
extern bit b_FD44_6;
extern bit b_FD46_14;
extern bit b_FD48_5;
extern bit b_FD4A_5;
extern bit b_FD4A_6;
extern bit b_FD4C_1;
extern bit b_FD4C_4;
extern bit b_FD4C_8;
extern bit b_FD54_3;
extern bit b_FD5E_10;
extern bit b_FD60_2;
extern bit b_FD60_5;
extern bit b_FD60_6;
extern bit b_FD66_3;
extern bit b_FD66_4;
extern bit b_FD6C_4;
extern bit b_FD6C_5;
extern bit b_FD7C_0;
extern bit b_FD7E_12;
extern bit b_FD7E_2;
extern bit b_FD7E_8;
extern uint16 w_C16A;
extern uint16 w_CF24;
extern uint16 w_CF26;
extern uint16 w_CF2A;
extern uint16 w_D340;
extern uint16 w_E002;
extern uint16 w_E036;
extern uint16 w_E03A;
extern uint16 w_E03C;
extern uint16 w_E072;
extern uint16 w_E1F6;
extern uint16 w_E1F8;
extern uint16 w_E1FA;
extern uint16 w_E1FC;
extern uint16 w_E1FE;
extern uint16 w_E204;
extern uint16 w_E328;
extern uint16 w_E32A;
extern uint16 w_E39C;
extern uint16 w_E39E;
extern uint16 w_E3A0;
extern uint16 w_E3A2;
extern uint16 w_E486;
extern uint16 w_E488;
extern uint16 w_E48A;
extern uint16 w_E48C;
extern uint16 w_E7DE;
extern uint16 w_E7E0;
extern uint16 w_E7E2;
extern uint16 w_E7E4;
extern uint16 w_E7E6;
extern uint16 w_E7E8;
extern uint16 w_E7EA;
extern uint16 w_E7F0;
extern uint16 w_E7F2;
extern uint16 w_E7F4;
extern uint16 w_E7F6;
extern uint16 w_E7FC;
extern uint16 w_E7FE;
extern uint16 w_F8F2;
extern uint16 w_F958;
extern uint16 w_F95A;
extern uint16 w_F95C;
extern uint16 w_F95E;
extern uint16 w_F960;
extern uint16 w_F962;
extern uint16 w_F964;
extern uint16 w_F966;
extern uint16 w_F996;
extern uint16 w_F9BA;
extern uint16 w_F9FA;
extern uint16 w_F9FC;
extern uint16 w_FB50;
extern uint16 w_FBDE;
extern uint16 w_FDAC;
extern uint16 w_FDAE;
extern uint16 w_FDB0;
extern uint16 w_FDB2;
extern uint8 v_C1A6;
extern uint8 v_C1AA;
extern uint8 v_C1AB;
extern uint8 v_C1FD;
extern uint8 v_C2DB;
extern uint8 v_C2DC;
extern uint8 v_C2DD;
extern uint8 v_C2DE;
extern uint8 v_C45D;
extern uint8 v_DFF2;
extern uint8 v_DFF3;
extern uint8 v_DFF4;
extern uint8 v_DFF5;
extern uint8 v_DFF6;
extern uint8 v_DFF7;
extern uint8 v_DFF8;
extern uint8 v_DFF9;
extern uint8 v_DFFA;
extern uint8 v_E038;
extern uint8 v_E1D4;
extern uint8 v_E1D5;
extern uint8 v_E1D6;
extern uint8 v_E1D7;
extern uint8 v_E538;
extern uint8 v_E539;
extern uint8 v_E568;
extern uint8 v_E56C;
extern uint8 v_E597;
extern uint8 v_E598;
extern uint8 v_E599;
extern uint8 v_E59A;
extern uint8 v_E59B;
extern uint8 v_E59E;
extern uint8 v_F81F;
extern uint8 v_F820;
extern uint8 v_F821;
extern uint8 v_FB6B;
extern uint8 v_FB6C;
extern uint8 v_FB6D;

/* ---- Flash record table & block scan ---- */
extern bit b_FD18_8;
extern bit b_FD18_9;
extern bit b_FD18_10;
extern bit b_FD18_11;
extern bit b_FD18_12;
#define flash_ee_block_found b_FD18_12
extern bit b_FD18_13;
extern bit b_FD18_14;
extern bit b_FD18_15;
extern bit b_FD1A_0;

extern uint32 flash_scan_sig;        /* 0110C6: 0xF91C */
extern uint32 flash_scan_best_seq;   /* 0110C6: 0xF920 */
extern uint32 flash_scan_prev_a;     /* 0110C6: 0xF924 */
extern uint32 flash_scan_prev_b;     /* 0110C6: 0xF928 */
extern uint8 flash_slot_st_a[8];     /* 0110C6: 0xF930 */
extern uint8 flash_slot_st_b[8];     /* 0110C6: 0xF938 */
extern uint8 flash_unlock_key0;      /* 0110C6: 0xF732 */
extern uint8 flash_unlock_key1;      /* 0110C6: 0xF733 */
extern uint8 flash_unlock_key2;      /* 0110C6: 0xF734 */
extern uint8 flash_unlock_key3;      /* 0110C6: 0xF735 */

/* ---- Fault memory & environment capture ---- */
extern bit b_FD7E_13;
#define lv_er_carb_b4        b_FD7E_13
extern bit b_FD80_4;
extern bit b_FD80_5;
extern bit b_FD80_6;
extern bit b_FD80_13;
#define fmon_obd_cycle_en    b_FD80_13
extern bit b_FD80_15;

extern uint16 i_FD82;                /* 0110C6: 0xFD82 */
extern bit b_FD82_2;
extern bit b_FD82_3;
extern bit b_FD82_4;
extern bit b_FD82_5;
#define fmon_entry_latch     b_FD82_5
extern bit b_FD82_7;

extern uint8 v_C21D[6];              /* 0110C6: 0xC21D */
extern uint8 mis_a_obd_ctr;          /* 0110C6: 0xC225 */
extern uint8 mis_b4_obd_ctr;         /* 0110C6: 0xC226 */
extern uint8 v_u8_arr_C22C[];        /* 0110C6: 0xC22C */
extern uint8 v_C248[];               /* 0110C6: 0xC248 */
extern uint8 v_C24C[];               /* 0110C6: 0xC24C */
extern uint8 v_C26C[];               /* 0110C6: 0xC26C */
extern uint8 v_C270[];               /* 0110C6: 0xC270 */
extern uint8 v_C290[];               /* 0110C6: 0xC290 */
extern uint8 v_C294[];               /* 0110C6: 0xC294 */
extern uint8 v_C2B4[];               /* 0110C6: 0xC2B4 */
extern uint8 v_C2B8[];               /* 0110C6: 0xC2B8 */
extern uint8 mis_a_window_limits[];  /* 0110C6: 0xC626 */
extern uint8 mis_b_window_limits[];  /* 0110C6: 0xC62A */
extern uint16 w_CF14;                /* 0110C6: 0xCF14 */
extern uint16 w_CF16;                /* 0110C6: 0xCF16 */
extern uint8 v_u8_arr_E1D4[];        /* 0110C6: 0xE1D4 */
