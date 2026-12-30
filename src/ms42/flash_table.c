/* flash_table.c - flash record table slot scan and record read.
 * Kept in its own translation unit because fv_0F92C is typed as far_uint8 *
 * here rather than const far_uint16 * as in flash.c.
 */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern far_uint8 * fv_0F92C;

/* Scan both 8-slot flash record banks (0x4000 and 0x6000) for active slots. */
void flash_table_slot_scan(void) /* 0110C6: 0x7684E */
{
    uint16 i;
    far_uint32 *p;
    p = (far_uint32 *)0x00013C00;
    flash_scan_prev_a = *p;
    flash_scan_prev_b = p[0xFE];
    flash_block_scan(flash_slot_st_a, 0x00004000, 8);
    b_FD1A_0 = b_FD18_15;
    flash_block_scan(flash_slot_st_b, 0x00006000, 8);
    if (!flash_ee_block_found) {
        for (i = 0; i < 8; i++) {
            if (flash_slot_st_a[i] & 2) {
                flash_ee_block_found = 1;
                fv_0F92C = (far_uint8 *)(i * 0x0400 + 0x4000);
                flash_scan_best_seq = flash_scan_sig + 1;
            }
        }
        if (!flash_ee_block_found) {
            for (i = 0; i < 8; i++) {
                if (flash_slot_st_b[i] & 2) {
                    flash_ee_block_found = 1;
                    fv_0F92C = (far_uint8 *)(i * 0x0400 + 0x6000);
                    flash_scan_best_seq = flash_scan_sig + 1;
                }
            }
        }
    }
}

/* Locate the latest valid flash record block and compare its 10-byte header with src. */
void flash_table_record_read(const far_uint8 *src) /* 0110C6: 0x76354 */
{
    uint16 i;
    far_uint8 *p;

    b_FD18_8 = 0;
    b_FD18_9 = 0;
    b_FD18_10 = 0;
    b_FD18_11 = 0;
    flash_ee_block_found = 0;
    fv_0F92C = (far_uint8 *)0;
    flash_scan_sig = 0;
    flash_scan_best_seq = 0;
    flash_table_slot_scan();
    if (flash_ee_block_found) {
        p = fv_0F92C;
        if (flash_scan_best_seq != flash_scan_sig)
            b_FD18_9 = 1;
        fv_0F92C += 0x10;
        b_FD18_8 = 1;
        for (i = 0; i < 10; i++) {
            if (*(p + 4 + i) != *src++)
                goto mismatch;
        }
        goto done;
    mismatch:
        b_FD18_10 = 1;
    }
done:
    flash_ee_block_found = 0;
    b_FD18_13 = 0;
    b_FD18_14 = 0;
    flash_unlock_key0 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key3 = 0;
}
