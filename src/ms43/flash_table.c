/* flash_table.c - flash access: cal page copy, flash write, tail-sector save/restore, block scan (continued).
   Its own translation unit because it declares fv_0E45A with a different type than flash.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "globals.h"
#include "protos.h"

extern far_uint8 * fv_0E45A;

/* Scan flash table at 0x013C00 and locate active/free slots. */
void flash_table_slot_scan(void) /* 430069: 0x4A778 */
{
    uint16 i;
    far_uint32 *p;
    p = (far_uint32 *)0x00013C00;
    x_E452 = *p;
    x_E456 = p[0xFE];
    flash_block_scan(i_FB72, 0x00004000, 8);
    b_FD70_3 = b_FD70_2;
    flash_block_scan(i_FB7A, 0x00006000, 8);
    if (!flash_ee_block_found) {
        for (i = 0; i < 8; i++) {
            if (i_FB72[i] & 2) {
                flash_ee_block_found = 1;
                fv_0E45A = (far_uint8 *)(i * 0x0400 + 0x4000);
                x_E44E = flash_scan_sig + 1;
            }
        }
        if (!flash_ee_block_found) {
            for (i = 0; i < 8; i++) {
                if (i_FB7A[i] & 2) {
                    flash_ee_block_found = 1;
                    fv_0E45A = (far_uint8 *)(i * 0x0400 + 0x6000);
                    x_E44E = flash_scan_sig + 1;
                }
            }
        }
    }
}

extern volatile uint16 WDTCON_FFAE;
extern uint16 ZEROS_FF1C;
extern const uint16 c_6DE7A;
extern uint8 i_FB82[10];
extern bit b_FD70_0, b_FD70_1;
extern void flash_tab_noop_hook(void);
extern void flash_rom_call_4arg(huge_uint16 *dst, uint16 *src, uint16 n);
extern void flash_rom_call_2arg(uint16 a, uint16 b);
extern uint16 first_odd_index(uint8 *p, uint16 n);
extern uint16 first_even_index(uint8 *p, uint16 n);
extern void flash_table_slot_scan(void);
extern void flash_scan_erased_flags(uint8 *flags, uint32 base, uint16 n);

#pragma c166cc frword on
/* Write keyed record src with CRC-16 into flash table, erasing/compacting as needed. */
void flash_table_record_write(const far_uint8 *src, uint16 key) /* 430069: 0x49D1A */
{
    uint16 idx;
    uint16 mark;
    far_uint8 *p;

    b_FD6E_14 = 0;
    flash_ee_block_found = 0;
    b_FD70_1 = 0;
    b_FD70_0 = 0;
    flash_scan_sig = 0;
    x_E44E = 0;
    fv_0E45A = (far_uint8 *)0;
    mark = 0;
    flash_unlock_key0 = 0x53;
    if (key == 0x53AC)
        flash_unlock_key1 = 0x96;
    else
        flash_unlock_key1 = 0xAC;
    for (idx = 0; idx < 10; idx++, src++)
        i_FB82[idx] = *src;
    if (!b_FF10_11) {
        WDTCON_FFAE = 0x9201;
        _srvwdt();
        flash_table_slot_scan();
        if (flash_ee_block_found) {
            if (fv_0E45A >= (far_uint8 *)0x00010000 && fv_0E45A < (far_uint8 *)0x00012000) {
                if ((idx = first_odd_index(i_FB72, 8)) == 8) {
                    p = fv_0E45A;
                    if ((mark = ((const far_uint16 *)p)[0x1F9]) == 0x003C || b_FD70_3) {
                        flash_ee_block_found = 0;
                        b_FD70_1 = 1;
                    } else if (first_even_index(i_FB7A, 8) == 8) {
                        p = (far_uint8 *)0x00012000;
                        flash_ee_block_found = 1;
                    } else {
                        flash_ee_block_found = 0;
                        b_FD70_1 = 1;
                    }
                } else {
                    p = (far_uint8 *)((idx << 10) + 0x4000);
                    flash_ee_block_found = 1;
                    if (idx >= 4) {
                        if (b_FD70_3)
                            b_FD70_1 = 1;
                        else if (first_even_index(i_FB7A, 8) != 8)
                            b_FD70_1 = 1;
                    }
                }
            } else {
                if ((idx = first_odd_index(i_FB7A, 8)) == 8) {
                    p = fv_0E45A;
                    if ((mark = ((const far_uint16 *)p)[0x1F9]) == 0x003C || b_FD70_2) {
                        flash_ee_block_found = 0;
                        b_FD70_0 = 1;
                    } else if (first_even_index(i_FB72, 8) == 8) {
                        p = (far_uint8 *)0x00010000;
                        flash_ee_block_found = 1;
                    } else {
                        flash_ee_block_found = 0;
                        b_FD70_0 = 1;
                    }
                } else {
                    p = (far_uint8 *)((idx << 10) + 0x6000);
                    flash_ee_block_found = 1;
                    if (idx >= 4) {
                        if (b_FD70_2)
                            b_FD70_0 = 1;
                        else if (first_even_index(i_FB72, 8) != 8)
                            b_FD70_0 = 1;
                    }
                }
            }
        } else {
            if (first_even_index(i_FB72, 8) == 8) {
                p = (far_uint8 *)0x00010000;
                flash_ee_block_found = 1;
            } else {
                flash_ee_block_found = 0;
                b_FD70_0 = 1;
            }
        }

        if (flash_scan_sig - x_E44E > 0x80)
            flash_scan_sig = x_E44E;
        flash_scan_sig++;
        if (flash_scan_sig == 0xFFFFFFFFUL)
            flash_scan_sig = 0xFFFFFFFEUL;

        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        if (!flash_ee_block_found) {
            if (mark != 0) {
                flash_unlock_key0 = 0x65;
                idx = 0x003C;
                flash_rom_call_4arg((huge_uint16 *)(p + 0x03F2), &idx, 2);
                flash_unlock_key0 = 0x53;
            }
            if (b_FD70_0) {
                flash_rom_call_2arg(0x4000, 0);
                flash_scan_erased_flags(i_FB72, 0x4000, 8);
                if ((idx = first_odd_index(i_FB72, 8)) == 8)
                    idx = 0;
                p = (far_uint8 *)((idx << 10) + 0x4000);
            } else if (b_FD70_1) {
                flash_rom_call_2arg(0x6000, 0);
                flash_scan_erased_flags(i_FB7A, 0x6000, 8);
                if ((idx = first_odd_index(i_FB7A, 8)) == 8)
                    idx = 0;
                p = (far_uint8 *)((idx << 10) + 0x6000);
            }
            b_FD70_1 = 0;
            b_FD70_0 = 0;
        }

        b_FD6E_14 = 0;
        flash_rom_call_4arg((huge_uint16 *)p, (uint16 *)&flash_scan_sig, 4);
        flash_scan_sig = ~flash_scan_sig;
        flash_rom_call_4arg((huge_uint16 *)(p + 0x03F8), (uint16 *)&flash_scan_sig, 4);
        flash_rom_call_4arg((huge_uint16 *)(p + 4), (uint16 *)i_FB82, 10);
        fv_0E45A = p + 0x0010;
        flash_tab_noop_hook();
        idx = c_6DE7A;
        idx += 0x10;
        if (b_FD6E_14) {
            mark = crc16_far(p, idx);
            mark += 2;
        } else {
            x_E452 = (uint32)ZEROS_FF1C;
            flash_rom_call_4arg((huge_uint16 *)(p + 0x000E), (uint16 *)&x_E452, 2);
            mark = crc16_far(p, idx);
        }
        flash_rom_call_4arg((huge_uint16 *)(p + 0x03FE), &mark, 2);
        flash_rom_call_4arg((huge_uint16 *)(p + 0x03F6), &idx, 2);
        if (b_FD70_1) {
            idx = 0x7C3E;
            flash_rom_call_4arg((huge_uint16 *)(p + 0x03F2), &idx, 2);
            flash_rom_call_2arg(0x6000, 0);
            flash_unlock_key0 = 0x65;
            idx = 0x383C;
            flash_rom_call_4arg((huge_uint16 *)(p + 0x03F2), &idx, 2);
        } else if (b_FD70_0) {
            idx = 0x7C3E;
            flash_rom_call_4arg((huge_uint16 *)(p + 0x03F2), &idx, 2);
            flash_rom_call_2arg(0x4000, 0);
            flash_unlock_key0 = 0x65;
            idx = 0x383C;
            flash_rom_call_4arg((huge_uint16 *)(p + 0x03F2), &idx, 2);
        }
        WDTCON_FFAE = 0x9201;
        _srvwdt();
    }
    flash_unlock_key0 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key3 = 0;
    flash_ee_block_found = 0;
    b_FD70_0 = 0;
    b_FD70_1 = 0;
}
#pragma c166cc frword off

extern bit b_FD6E_11, b_FD6E_12, b_FD6E_13;

/* Read latest valid record from flash table into src. */
void flash_table_record_read(const far_uint8 *src) /* 430069: 0x4A258 */
{
    uint16 i;
    far_uint8 *p;

    b_FD6E_11 = 0;
    b_FD6E_12 = 0;
    b_FD6E_13 = 0;
    b_FD6E_14 = 0;
    flash_ee_block_found = 0;
    fv_0E45A = (far_uint8 *)0;
    flash_scan_sig = 0;
    x_E44E = 0;
    flash_table_slot_scan();
    if (flash_ee_block_found) {
        p = fv_0E45A;
        if (x_E44E != flash_scan_sig)
            b_FD6E_12 = 1;
        fv_0E45A += 0x10;
        b_FD6E_11 = 1;
        for (i = 0; i < 10; i++) {
            if (*(p + 4 + i) != *src++)
                goto mismatch;
        }
        goto done;
    mismatch:
        b_FD6E_13 = 1;
    }
done:
    flash_ee_block_found = 0;
    b_FD70_0 = 0;
    b_FD70_1 = 0;
    flash_unlock_key0 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key3 = 0;
}
