#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* Draft of flash_table_record_write (0110C6: 0x75E30, 1316B; AD=72BFC, AB=72BFC, 25=3EA5A).
 * 97.4% match; 3 small c166cc diffs: (1) near far_uint8* = 0 uses ZEROS instead of r4/r5=0,
 * (2) spilled idx++ reloads [r0] instead of reusing r5, (3) idx = fl_52AC8 uses mov r4 instead of mov [r0],[0x6AC8]. */
extern far_uint8 *v_F92C;               /* 0110C6: 0xF92C */
extern uint8 v_F940[10];                /* 0110C6: 0xF940 */
extern const uint16 fl_52AC8;            /* 0110C6: 0x52AC8 */
extern volatile uint16 WDTCON_FFAE;
extern volatile uint16 ZEROS_FF1C;
extern volatile bit PSW_FF10_11;
extern uint16 f_76496(uint8 *p, uint16 n);                  /* 0110C6: 0x764B0 */
extern uint16 f_764B0(uint8 *p, uint16 n);                  /* 0110C6: 0x76496 */
extern void f_75DD0(huge_uint16 *dst, uint16 *src, uint16 n); /* 0110C6: 0x75DD0 */
extern void f_75E04(uint16 a, uint16 b);                    /* 0110C6: 0x75E04 */
extern void f_2FF4A(void);                                  /* 0110C6: 0x2FF4A */

/* Write keyed record src with CRC-16 into flash table, erasing/compacting as needed. */
void flash_table_record_write(const far_uint8 *src, uint16 key) /* 0110C6: 0x75E30 */
{
    uint16 idx;
    uint16 mark;
    far_uint8 *p;

    b_FD18_11 = 0;
    flash_ee_block_found = 0;
    b_FD18_14 = 0;
    b_FD18_13 = 0;
    flash_scan_sig = 0;
    flash_scan_best_seq = 0;
    v_F92C = (far_uint8 *)0;
    mark = 0;
    flash_unlock_key0 = 0x53;
    if (key == 0x53AC)
        flash_unlock_key1 = 0x96;
    else
        flash_unlock_key1 = 0xAC;
    idx = 0;
    do {
        v_F940[idx] = *src;
        idx++;
        src++;
    } while (idx < 10);
    if (!PSW_FF10_11) {
        WDTCON_FFAE = 0xB601;
        _srvwdt();
        flash_table_slot_scan();
        if (flash_ee_block_found) {
            if (v_F92C >= (far_uint8 *)0x00010000 && v_F92C < (far_uint8 *)0x00012000) {
                if ((idx = f_76496(flash_slot_st_a, 8)) == 8) {
                    p = v_F92C;
                    if ((mark = ((const far_uint16 *)p)[0x1F9]) == 0x003C || b_FD1A_0) {
                        flash_ee_block_found = 0;
                        b_FD18_14 = 1;
                    } else if (f_764B0(flash_slot_st_b, 8) == 8) {
                        p = (far_uint8 *)0x00012000;
                        flash_ee_block_found = 1;
                    } else {
                        flash_ee_block_found = 0;
                        b_FD18_14 = 1;
                    }
                } else {
                    p = (far_uint8 *)((idx << 10) + 0x4000);
                    flash_ee_block_found = 1;
                    if (idx >= 4) {
                        if (b_FD1A_0)
                            b_FD18_14 = 1;
                        else if (f_764B0(flash_slot_st_b, 8) != 8)
                            b_FD18_14 = 1;
                    }
                }
            } else {
                if ((idx = f_76496(flash_slot_st_b, 8)) == 8) {
                    p = v_F92C;
                    if ((mark = ((const far_uint16 *)p)[0x1F9]) == 0x003C || b_FD18_15) {
                        flash_ee_block_found = 0;
                        b_FD18_13 = 1;
                    } else if (f_764B0(flash_slot_st_a, 8) == 8) {
                        p = (far_uint8 *)0x00010000;
                        flash_ee_block_found = 1;
                    } else {
                        flash_ee_block_found = 0;
                        b_FD18_13 = 1;
                    }
                } else {
                    p = (far_uint8 *)((idx << 10) + 0x6000);
                    flash_ee_block_found = 1;
                    if (idx >= 4) {
                        if (b_FD18_15)
                            b_FD18_13 = 1;
                        else if (f_764B0(flash_slot_st_a, 8) != 8)
                            b_FD18_13 = 1;
                    }
                }
            }
        } else {
            if (f_764B0(flash_slot_st_a, 8) == 8) {
                p = (far_uint8 *)0x00010000;
                flash_ee_block_found = 1;
            } else {
                flash_ee_block_found = 0;
                b_FD18_13 = 1;
            }
        }

        if (flash_scan_sig - flash_scan_best_seq > 0x80)
            flash_scan_sig = flash_scan_best_seq;
        flash_scan_sig++;
        if (flash_scan_sig == 0xFFFFFFFFUL)
            flash_scan_sig = 0xFFFFFFFEUL;

        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        if (!flash_ee_block_found) {
            if (mark != 0) {
                flash_unlock_key0 = 0x65;
                idx = 0x003C;
                f_75DD0((huge_uint16 *)(p + 0x03F2), &idx, 2);
                flash_unlock_key0 = 0x53;
            }
            if (b_FD18_13) {
                f_75E04(0x4000, 0);
                flash_scan_erased_flags(flash_slot_st_a, 0x4000, 8);
                if ((idx = f_76496(flash_slot_st_a, 8)) == 8)
                    idx = 0;
                p = (far_uint8 *)((idx << 10) + 0x4000);
            } else if (b_FD18_14) {
                f_75E04(0x6000, 0);
                flash_scan_erased_flags(flash_slot_st_b, 0x6000, 8);
                if ((idx = f_76496(flash_slot_st_b, 8)) == 8)
                    idx = 0;
                p = (far_uint8 *)((idx << 10) + 0x6000);
            }
            b_FD18_14 = 0;
            b_FD18_13 = 0;
        }

        b_FD18_11 = 0;
        f_75DD0((huge_uint16 *)p, (uint16 *)&flash_scan_sig, 4);
        flash_scan_sig = ~flash_scan_sig;
        f_75DD0((huge_uint16 *)(p + 0x03F8), (uint16 *)&flash_scan_sig, 4);
        f_75DD0((huge_uint16 *)(p + 4), (uint16 *)v_F940, 10);
        v_F92C = p + 0x0010;
        f_2FF4A();
        idx = fl_52AC8;
        idx += 0x10;
        if (b_FD18_11) {
            mark = crc16_far(p, idx);
            mark += 2;
        } else {
            flash_scan_prev_a = (uint32)ZEROS_FF1C;
            f_75DD0((huge_uint16 *)(p + 0x000E), (uint16 *)&flash_scan_prev_a, 2);
            mark = crc16_far(p, idx);
        }
        f_75DD0((huge_uint16 *)(p + 0x03FE), &mark, 2);
        f_75DD0((huge_uint16 *)(p + 0x03F6), &idx, 2);
        if (b_FD18_14) {
            idx = 0x7C3E;
            f_75DD0((huge_uint16 *)(p + 0x03F2), &idx, 2);
            f_75E04(0x6000, 0);
            flash_unlock_key0 = 0x65;
            idx = 0x383C;
            f_75DD0((huge_uint16 *)(p + 0x03F2), &idx, 2);
        } else if (b_FD18_13) {
            idx = 0x7C3E;
            f_75DD0((huge_uint16 *)(p + 0x03F2), &idx, 2);
            f_75E04(0x4000, 0);
            flash_unlock_key0 = 0x65;
            idx = 0x383C;
            f_75DD0((huge_uint16 *)(p + 0x03F2), &idx, 2);
        }
        WDTCON_FFAE = 0xB601;
        _srvwdt();
    }
    flash_unlock_key0 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key3 = 0;
    flash_ee_block_found = 0;
    b_FD18_13 = 0;
    b_FD18_14 = 0;
}
