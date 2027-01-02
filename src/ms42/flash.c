/* flash.c - flash block scan and erased-slot checks. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* One 1 KB flash record block read through a _far word pointer:
 * +0 sequence number a (long), +0x0E word, +0x3F2 marker,
 * +0x3F6 checksummed length, +0x3F8 complement sequence number b (long),
 * +0x3FE checksum.
 */
#define P_A    (((const far_uint32 *)p)[0])
#define P_B    (((const far_uint32 *)p)[0xFE])
#define P_W0E  (p[0x07])
#define P_MARK (p[0x1F9])
#define P_N    (p[0x1FB])
#define P_CRC  (p[0x1FF])

extern const far_uint16 * fv_0F92C;

/* Count remaining bytes from the first non-0xFFFF word in a flash block. */
uint16 flash_count_ff_words(const far_uint16 *p, uint16 n) /* 0110C6: 0x7647E */
{
    while (*p == 0xFFFF && n != 0) {
        p++;
        n -= 2;
    }
    return n;
}

/* Scan n 1 KB flash blocks starting at base (blank, CRC, sequence numbers). */
void flash_block_scan(uint8 *st, uint32 base, uint16 n) /* 0110C6: 0x764CA */
{
    const far_uint16 *p;
    uint16 i;
    b_FD18_15 = 0;
    for (i = 0; i < n; i++) {
        p = (const far_uint16 *)(base + (i << 10));
        st[i] = 0;
        if (flash_count_ff_words(p, 0x400) == 0)
            st[i] |= 1;
        else {
            if (P_N > 0x10 && P_N <= FLASH_REC_MAX_LEN) {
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
                            b_FD18_11 = 1;
                        else
                            b_FD18_11 = 0;
                    }
                    if ((uint8)(st[i] & 2) && P_A > flash_scan_best_seq) {
                        flash_scan_best_seq = P_A;
                        fv_0F92C = p;
                        flash_ee_block_found = 1;
                    }
                } else if (P_A == flash_scan_prev_a + 1 || P_A == ~(flash_scan_prev_b - 1)) {
                    st[i] |= 0x10;
                    if (P_A > flash_scan_sig) {
                        flash_scan_sig = P_A;
                        if (st[i] & 4)
                            b_FD18_11 = 1;
                        else
                            b_FD18_11 = 0;
                    }
                    if ((uint8)(st[i] & 2) && P_A > flash_scan_best_seq) {
                        flash_scan_best_seq = P_A;
                        fv_0F92C = p;
                        flash_ee_block_found = 1;
                    }
                } else if (P_B == flash_scan_prev_b - 1 || P_B == ~(flash_scan_prev_a + 1)) {
                    st[i] |= 0x20;
                    if (~P_B > flash_scan_sig) {
                        flash_scan_sig = ~P_B;
                        if (st[i] & 4)
                            b_FD18_11 = 1;
                        else
                            b_FD18_11 = 0;
                    }
                    if ((uint8)(st[i] & 2) && ~P_B > flash_scan_best_seq) {
                        flash_scan_best_seq = ~P_B;
                        fv_0F92C = p;
                        flash_ee_block_found = 1;
                    }
                }
                flash_scan_prev_a = P_A;
                flash_scan_prev_b = P_B;
            } else
                st[i] |= 0x80;
            if (P_MARK == 0x383C)
                b_FD18_15 = 0;
            else if (P_MARK == 0x7C3E)
                b_FD18_15 = 1;
        }
    }
}

/* Mark per-slot erased flags across n 1 KB flash blocks starting at base. */
void flash_scan_erased_flags(uint8 *flags, uint32 base, uint16 n) /* 0110C6: 0x76942 */
{
    uint16 i;
    for (i = 0; i < n; i++) {
        flags[i] = 0;
        if (flash_count_ff_words((const far_uint16 *)(base + (i << 10)), 0x400) == 0)
            flags[i] |= 1;
    }
}
