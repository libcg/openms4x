/* flash.c - flash access: cal page copy, flash write, tail-sector save/restore, block scan */
#include "ms43.h"
#include "c167.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

/* one 1 KB block, read through a _far word pointer: +0 sequence number a (long), +0x0E word, +0x3F2 marker,
   +0x3F6 checksummed length, +0x3F8 complement sequence number b (long), +0x3FE checksum */
#define P_A    (((const far_uint32 *)p)[0])

#define P_B    (((const far_uint32 *)p)[0xFE])

#define P_W0E  (p[0x07])

#define P_MARK (p[0x1F9])

#define P_N    (p[0x1FB])

#define P_CRC  (p[0x1FF])

typedef void (*fptr_t)(void);

extern const far_uint16 * fv_0E45A;
extern const uint16 c_6E12E[];
extern fptr_t fc_0020C;
extern uint32 i_F8DE;

/* far hooks read through DPP1 from the flash constant window (0xEED1A / 0xEED22) */
extern const fptr_t x_EED1A, x_EED22;
extern void flash_table_record_write(uint16 a, uint16 b, uint16 c);

/* interrupts off, hook x_EED22, flash_table_record_write(0x3FC0, 0x3B, 0xAC53), b_FD06_1 = !b_FD6E_14, hook x_EED1A */
void flash_hdr_block_erase_write(void) /* 430069: 0x4A314 */
{
    b_FF10_11 = 0;
    x_EED22();
    flash_table_record_write(0x3FC0, 0x003B, 0xAC53);
    b_FD06_1 = !b_FD6E_14;
    x_EED1A();
}

/* flash_word_program_irqoff: with interrupts off and the far hooks around it, write the word at src to the current flash block
   (fv_0E45A) through flash_rom_call_4arg with the flash keys set; the keys are left set */
extern void flash_rom_call_4arg(huge_uint16 *dst, uint16 *src, uint16 n);
void flash_word_program_irqoff(uint16 *src) /* 430069: 0x4A344 */
{
    b_FF10_11 = 0;
    x_EED22();
    flash_unlock_key0 = 0x65;
    flash_unlock_key1 = 0xAC;
    flash_unlock_key2 = 0xCA;
    flash_unlock_key3 = 0x35;
    flash_rom_call_4arg((huge_uint16 *)fv_0E45A, src, 2);
    x_EED1A();
}

/* _far pointer access. */
uint16 flash_count_ff_words(const far_uint16 *p, uint16 n) /* 430069: 0x4A3C2 */
{
    while (*p == 0xFFFF && n != 0) {
        p++;
        n -= 2;
    }
    return n;
}

/* flash_block_scan: flash block scan (1 KB blocks: blank, checksum, sequence numbers) */
void flash_block_scan(uint8 *st, uint32 base, uint16 n) /* 430069: 0x4A3F4; name inferred */
{
    const far_uint16 *p;
    uint16 i;
    b_FD70_2 = 0;
    for (i = 0; i < n; i++) {
        p = (const far_uint16 *)(base + (i << 10));
        st[i] = 0;
        if (flash_count_ff_words(p, 0x400) == 0)
            st[i] |= 1;
        else {
            if (P_N > 0x10 && P_N <= 0x3F2) {
                if (crc16_far((const far_uint8 *)p, P_N) != P_CRC) {
                    if (P_W0E == 0xFFFF)
                        st[i] |= 4;
                } else
                    st[i] |= 2;
            }
            if (P_A != 0xFFFFFFFF && P_B != 0xFFFFFFFF) {
                if (P_A == ~P_B) {
                    st[i] |= 0x08;
                    if (P_A > flash_scan_sig) {
                        flash_scan_sig = P_A;
                        if (st[i] & 4)
                            b_FD6E_14 = 1;
                        else
                            b_FD6E_14 = 0;
                    }
                    if ((uint8)(st[i] & 2) && P_A > x_E44E) {
                        x_E44E = P_A;
                        fv_0E45A = p;
                        flash_ee_block_found = 1;
                    }
                } else if (P_A == x_E452 + 1 || P_A == ~(x_E456 - 1)) {
                    st[i] |= 0x10;
                    if (P_A > flash_scan_sig) {
                        flash_scan_sig = P_A;
                        if (st[i] & 4)
                            b_FD6E_14 = 1;
                        else
                            b_FD6E_14 = 0;
                    }
                    if ((uint8)(st[i] & 2) && P_A > x_E44E) {
                        x_E44E = P_A;
                        fv_0E45A = p;
                        flash_ee_block_found = 1;
                    }
                } else if (P_B == x_E456 - 1 || P_B == ~(x_E452 + 1)) {
                    st[i] |= 0x20;
                    if (~P_B > flash_scan_sig) {
                        flash_scan_sig = ~P_B;
                        if (st[i] & 4)
                            b_FD6E_14 = 1;
                        else
                            b_FD6E_14 = 0;
                    }
                    if ((uint8)(st[i] & 2) && ~P_B > x_E44E) {
                        x_E44E = ~P_B;
                        fv_0E45A = p;
                        flash_ee_block_found = 1;
                    }
                }
                x_E452 = P_A;
                x_E456 = P_B;
            } else
                st[i] |= 0x80;
            if (P_MARK == 0x383C)
                b_FD70_2 = 0;
            else if (P_MARK == 0x7C3E)
                b_FD70_2 = 1;
        }
    }
}

/* Mark per-slot erased flags across n flash blocks starting at base. */
void flash_scan_erased_flags(uint8 *flags, uint32 base, uint16 n) /* 430069: 0x4A86C */
{
    uint16 i;
    for (i = 0; i < n; i++) {
        flags[i] = 0;
        if (flash_count_ff_words((const far_uint16 *)(base + (i << 10)), 0x400) == 0)
            flags[i] |= 1;
    }
}

void flash_tail_restore_call(void) /* 430069: 0x62ECC; name inferred */ { if (b_FD52_4) flash_tail_restore(); }

extern fptr_t fc_00208;
extern volatile uint16 s_FE1A;
extern const uint8 c_70010[], c_70020[], c_70030[];
extern const uint8 c_6FFCC[], c_6FFD8[], c_6FFE4[];
extern bit b_FD52_2, b_FD52_3, b_FD06_2;
extern void f_62FAE(void);
void cal_flash_write(void);
void flash_tail_save(void);

/* flash_cal_ident_verify_write (037 f37_582DA): verify cal-RAM ident strings against program area, prepare
   calibration/tail-sector flash sync, erase sector 0x70000, and write cal + tail back. */
void flash_cal_ident_verify_write(void) /* 430069: 0x62ED6 */
{
    uint16 i, mask;
    if (b_FD52_2) {
        mask = 0xFC00;
        for (i = 0; i < 12; i++) {
            mask = _rol(mask, 1);
            if (1 & mask) {
                if (c_70010[i] != c_6FFCC[i] || c_70020[i] != c_6FFD8[i] || c_70030[i] != c_6FFE4[i]) {
                    b_FD52_2 = 0;
                    break;
                }
            }
        }
    }
    if (b_FD52_2 || b_FD52_3) {
        if (b_FD52_3 && !b_FD52_2) {
            f_62FAE();
            b_FD52_2 = 1;
        } else if (b_FD52_2 && !b_FD52_3) {
            flash_tail_restore_call();
            b_FD52_3 = b_FD52_4;
        }
        flash_unlock_key0 = 0x65;
        flash_unlock_key1 = 0xAC;
        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        i_F693 = 0x20;
        s_FE1A = 0x0401;
        i_F8DE = 0x00070000;
        fc_00208();
        if (b_FD06_2) {
            if (b_FD52_2) {
                cal_flash_write();
                b_FD52_2 = 0;
            }
            if (b_FD52_3) {
                flash_tail_save();
                b_FD52_3 = 0;
            }
        }
    }
}

void flash_tail_restore(void) /* 430069: 0x63050 */
{
    uint16 sum;
    const uint16 *q;
    uint8 *d;
    uint16 crc;
    auto const huge_uint8 *s;
    sum = 0;
    if (*(const huge_uint16 *)0x0007F000 != 0xFFFF) {
        for (q = c_6E12E; q[0] != 0; q += 2)
            sum += q[1];
        if (sum == *(const huge_uint16 *)0x0007F000) {
            crc = crc16_far((const far_uint8 *)0x001F3004, sum);
            if (crc != *(const huge_uint16 *)0x0007F002)
                sum = 0;
        } else
            sum = 0;
    }
    if (sum != 0) {
        s = (const huge_uint8 *)0x0007F004;
        for (q = c_6E12E; q[0] != 0; q += 2) {
            d = (uint8 *)q[0];
            sum = q[1];
            while (sum != 0) {
                *d = *s;
                d++;
                s++;
                sum--;
            }
        }
    }
}

extern const uint8 l_7FFF0[];   /* linker symbol: flash-relative address of the last 16 bytes */

void cal_flash_write(void) /* 430069: 0x63104; name inferred */
{
    uint16 n;
    const huge_uint8 *s;
    auto uint32 a;
    s = (const huge_uint8 *)0x00070000;
    a = 0x00070000;
    flash_unlock_key0 = 0x53;
    flash_unlock_key1 = 0xAC;
    flash_unlock_key2 = 0xCA;
    flash_unlock_key3 = 0x35;
    i_F693 = 0x20;
    do {
        s_FE1A = 0x0406;
        for (n = 0; n < 0x80 && s < (const huge_uint8 *)0x0007F000; n++) {
            i_F6CD[n] = *s;
            s++;
        }
        s_FE1A = 0x0402;
        i_F8DE = a;
        i_F8E4 = n;
        i_F8E2 = (uint16)i_F6CD;
        fc_0020C();
        a += n;
    } while (s < (const huge_uint8 *)0x0007F000 && b_FD06_1);
    if (b_FD06_1) {
        i_F6CD[0] = 0x42;
        i_F6CD[1] = 0x24;
        i_F6CD[2] = 0x48;
        i_F6CD[3] = 0x90;
        i_F8DE = (uint32)l_7FFF0;
        i_F8E4 = 4;
        i_F8E2 = (uint16)i_F6CD;
        fc_0020C();
    }
    flash_unlock_key3 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key0 = 0;
    s_FE1A = 0x0402;
}

void flash_tail_save(void) /* 430069: 0x63234 */
{
    const uint16 *q;
    uint32 a;
    uint16 sum;
    uint16 crc;
    sum = 0;
    for (q = c_6E12E; q[0] != 0; q += 2)
        sum += q[1];
    if (sum + 4 <= 0x0FD0) {
        flash_unlock_key0 = 0x53;
        flash_unlock_key1 = 0xAC;
        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        i_F693 = 0x20;
        q = c_6E12E;
        a = 0x0007F004;
        while (q[0] != 0) {
            i_F8DE = a;
            i_F8E4 = q[1];
            i_F8E2 = q[0];
            fc_0020C();
            if (!b_FD06_1)
                break;
            a += q[1];
            q += 2;
        }
        crc = crc16_far((const far_uint8 *)0x001F3004, sum);
        if (b_FD06_1) {
            i_F8DE = 0x0007F000;
            i_F8E4 = 2;
            i_F8E2 = (uint16)&sum;
            fc_0020C();
            i_F8DE = 0x0007F002;
            i_F8E4 = 2;
            i_F8E2 = (uint16)&crc;
            fc_0020C();
        }
        flash_unlock_key3 = 0;
        flash_unlock_key2 = 0;
        flash_unlock_key1 = 0;
        flash_unlock_key0 = 0;
    }
}
