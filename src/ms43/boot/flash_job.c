/* flash_job.c - boot sector: the programming job of service 0x07 (erase, write through a 64-byte page buffer,
 * end markers) and the identification block the job keeps across a calibration erase */
#include "ms43.h"
#include "boot.h"

#pragma c166cc cachepref on

/* ---- the job's page buffer: writes into an erased area collect in it and go to the flash a page at a time */
#define PAGE_LEN        0x40            /* bytes of one flash page */
#define PAGE_MASK       0x3F
#define PAGE_ADDR_MASK  0xFFFFFFC0L     /* the page of an address */
extern uint8 page_buf[PAGE_LEN];        /* 430069: 0xF652; name inferred */
extern uint32 page_addr;                /* 430069: 0xF64A; flash address the page buffer belongs to (name inferred) */
extern uint16 job_written;              /* 430069: 0xF64E; bytes flash_job_write wrote this call (name inferred) */
extern uint16 page_count;               /* 430069: 0xF650; bytes put in the page buffer this pass (name inferred) */
extern uint8 page_pos;                  /* 430069: 0xF695; next byte of the page buffer (name inferred) */
#define page_pending    b_FD04_0        /* the page buffer holds bytes not written yet (name inferred) */
#define job_error       b_FD04_1        /* a page or block write failed (name inferred) */
extern bit b_FD04_0, b_FD04_1;
extern uint8 flash_job_init;            /* 430069: 0xF8FE; set to 1 by flash_job_clear, not read in the boot sector (name inferred) */

/* ---- end markers (boot.h): written last, through the page buffer */
#define CAL_MARK_ADDR   0x0007FFF0L     /* cal_end_marker */
#define PROG_MARK_ADDR  0x000EFFF0L     /* prog_end_marker */
#define MARK_LEN        4
#define COMPAT_PROG_BAD (COMPAT_BOOT_IDENT_BAD | COMPAT_PROG_IDENT_BAD | COMPAT_BOOT_PROG)

/* ---- the identification block (26 bytes) at the top of the calibration sector, kept in the program sector
 * while the calibration is erased (names inferred) */
#define IDENT_BLOCK_LEN 0x1A
#define IDENT_BLOCK_ADDR    0x0007FFD0L     /* in the calibration sector */
#define IDENT_SAVE_ADDR     0x000CFFE6L     /* its copy: 0x4FFE6 through the 0x80000 mirror */
extern uint8 ident_block[IDENT_BLOCK_LEN];  /* 430069: 0xF6B3; name inferred */
#define IDENT_PROG      0               /* program identification */
#define IDENT_PART_A    12              /* program part number */
#define IDENT_PART_B    19              /* second part number */
#define IDENT_PROG_LEN  12
#define IDENT_PART_LEN  7

/* ---- flash sectors in erase order (boot_tables.c): six program sectors, then the calibration sector */
extern const far_uint32 boot_flash_sectors[7];  /* 430069: 0x002AC */
#define SECTORS_PROG    0
#define SECTORS_PROG_N  6
#define SECTORS_CAL     6
#define SECTORS_CAL_N   1

/* where a request may write (flash_request_check); a request in an end-marker tail is refused */
#define CAL_FIRST       0x00070000L
#define CAL_LAST        0x0007FFEFL     /* the calibration below its tail */
#define CAL_TAIL        0x0007FFF0L
#define CAL_TAIL_END    0x0007FFFFL
#define PROG_FIRST      0x00090000L     /* 0x10000 through the 0x80000 mirror */
#define PROG_LAST       0x000EFFFFL
#define PROG_TAIL       0x000EFFF0L
#define BOOT_IDENT_FIRST 0x00003C24L
#define BOOT_IDENT_LAST 0x00003FFFL
#define ERASE_REQUEST   0x00000000L     /* address of an erase request (name inferred) */

_near uint8 flash_erase_sectors(const far_uint32 *sectors, uint8 n); /* 430069: 0x02A74 */
_near void page_buf_fill(uint8 v);       /* 430069: 0x02ABC */
_near void page_buf_flush(uint32 addr); /* 430069: 0x02ACE */
_far uint8 flash_job_hook_a(void);      /* 430069: 0x02B20 */
_far uint8 flash_job_hook_b(void);      /* 430069: 0x02B24 */
_far uint8 ident_block_save(void);       /* 430069: 0x02B30 */
_far uint8 ident_block_build(void);       /* 430069: 0x02B90 */

/* erase the area of the request (service 0x07 with an erase request): program != 0 erases the program,
 * 0 the calibration.  An area whose end marker is set first loses the marker (and, for the calibration,
 * its identification block is saved); 1 when the erase succeeded */
_near uint8 flash_area_erase(uint8 program) /* 430069: 0x02300; name inferred */
{
    uint8 ok;

    ok = 0;
    flash_key[0] = FLASH_KEY_0_ALT;
    if (diag_mode == DIAG_MODE_KEY_OK && boot_prog_enabled) {
        flash_key[1] = FLASH_KEY_1;
        if (flash_job_area == 0) {
            flash_key[2] = FLASH_KEY_2;
            flash_request_check(job_addr, job_len);
            if (program == 0 && (flash_region & REGION_CAL)) {
                flash_key[3] = FLASH_KEY_3;
                if (boot_cal_marker_state() == MARK_OK) {
                    if (flash_job_hook_a() == 0)
                        goto done;
                    if (ident_block_save() == 0)
                        goto done;
                    flash_region = REGION_WRITE;
                    page_buf_fill(0);
                    flash_job_start(page_buf, CAL_MARK_ADDR, MARK_LEN);
                    if (!flash_ok)
                        goto done;
                    goto erase_cal;
                }
                ok = flash_erase_sectors((const far_uint32 *)&boot_flash_sectors[SECTORS_CAL], SECTORS_CAL_N);
            } else if (program == 1 && (flash_region & REGION_PROG)) {
                flash_key[3] = FLASH_KEY_3;
                if (boot_prog_marker_state() == MARK_OK) {
                    if (flash_job_hook_b() == 0)
                        goto done;
                    if (ident_block_build() == 0)
                        goto done;
                    flash_region = REGION_WRITE;
                    page_buf_fill(0);
                    flash_job_start(page_buf, PROG_MARK_ADDR, MARK_LEN);
                    if (flash_ok)
                        ok = flash_erase_sectors((const far_uint32 *)&boot_flash_sectors[SECTORS_PROG], SECTORS_PROG_N);
                } else {
                    ok = flash_erase_sectors((const far_uint32 *)&boot_flash_sectors[SECTORS_PROG], SECTORS_PROG_N);
                }
            }
        }
    }
    goto done;
erase_cal:
    ok = flash_erase_sectors((const far_uint32 *)&boot_flash_sectors[SECTORS_CAL], SECTORS_CAL_N);
done:
    flash_key[0] = 0;
    flash_key[1] = 0;
    flash_key[2] = 0;
    flash_key[3] = 0;
    return ok;
}

/* open a write job for the area of the request: flash_job_area 1 (calibration) or 2 (program); 1 when
 * the request lies in one */
_near uint8 flash_job_open(void) /* 430069: 0x0244E; name inferred */
{
    uint8 ok;

    ok = 0;
    if (diag_mode == DIAG_MODE_KEY_OK && boot_prog_enabled && flash_job_area == 0) {
        flash_request_check(job_addr, job_len);
        if (((uint16)flash_region & REGION_CAL) == 0) {
            if ((uint16)flash_region & REGION_PROG) {
                flash_job_area = 2;
                ok = 1;
            }
        } else {
            flash_job_area = 1;
            ok = 1;
        }
    }
    return ok;
}

/* result of flash_job_write (names inferred) */
#define WRITE_OK        1
#define WRITE_REFUSED   2               /* (internal: the request lies in the open area) */
#define WRITE_OUTSIDE   3               /* the block lies outside the open area */
#define WRITE_NO_JOB    4               /* no write job is open */

/* write len bytes of a received block to job_addr and advance the job; a block into an area being
 * erased goes through the page buffer */
_near uint8 flash_job_write(const uint8 *data, uint16 len) /* 430069: 0x024A0; name inferred */
{
    uint8 res;
    uint16 n;

    flash_key[0] = FLASH_KEY_0;
    if (diag_mode == DIAG_MODE_KEY_OK) {
        flash_key[1] = FLASH_KEY_1;
        if (flash_job_area == 0) {
            res = WRITE_NO_JOB;
        } else {
            res = WRITE_OUTSIDE;
            flash_key[2] = FLASH_KEY_2;
            flash_request_check(job_addr, (uint32)len);
            if (flash_job_area == 1) {
                if ((uint16)flash_region & REGION_CAL) {
                    flash_key[3] = FLASH_KEY_3;
                    res = WRITE_REFUSED;
                }
            } else if ((uint16)flash_region & REGION_PROG) {
                flash_key[3] = FLASH_KEY_3;
                res = WRITE_REFUSED;
            }
            if (res == WRITE_REFUSED) {
                job_written = 0;
                job_error = 0;
                do {
                    n = flash_request_check(job_addr, (uint32)len);
                    if ((uint16)flash_region & REGION_ERASE) {
                        if (page_pending) {
                            if ((job_addr & PAGE_ADDR_MASK) == (page_addr & PAGE_ADDR_MASK)) {
                                if (job_addr < page_addr)
                                    job_error = 1;  /* going back inside the page */
                            } else {
                                page_buf_flush(page_addr);
                                page_buf_fill(0);
                            }
                        } else {
                            page_buf_fill(0);
                        }
                        if (!job_error) {
                            page_pos = (uint8)job_addr & PAGE_MASK;
                            page_count = 0;
                            while (n != 0 && page_pos < PAGE_LEN) {
                                page_buf[page_pos] = *data++;
                                page_pending = 1;
                                page_count++;
                                page_pos++;
                                n--;
                            }
                            if (page_pos == PAGE_LEN)
                                page_buf_flush(job_addr);
                            job_addr += page_count;
                            job_len -= page_count;
                            page_addr = job_addr;
                            len -= page_count;
                            job_written += page_count;
                        }
                    } else {
                        if (page_pending)
                            page_buf_flush(page_addr);
                        flash_job_start(data, job_addr, n);
                        if (!flash_ok)
                            job_error = 1;
                        job_addr += n;
                        job_len -= n;
                        data += n;
                        len -= n;
                        job_written += flash_left;
                    }
                } while (len != 0 && !job_error);
                flash_left = job_written;
                if (!job_error)
                    res = WRITE_OK;
            }
        }
    } else {
        res = 0;
    }
    flash_key[0] = 0;
    flash_key[1] = 0;
    flash_key[2] = 0;
    flash_key[3] = 0;
    return res;
}

/* close the write job: write what is left in the page buffer; 5, or 0 when programming is locked */
_near uint8 flash_job_close(void) /* 430069: 0x026A2; name inferred */
{
    uint8 res;

    res = 5;
    flash_key[0] = FLASH_KEY_0;
    flash_key[1] = FLASH_KEY_1;
    if (diag_mode == DIAG_MODE_KEY_OK) {
        flash_key[2] = FLASH_KEY_2;
        flash_key[3] = FLASH_KEY_3;
        if (page_pending)
            page_buf_flush(page_addr);
        flash_key[2] = 0;
        flash_key[3] = 0;
        flash_job_area = 0;
    } else {
        res = 0;
    }
    flash_key[0] = 0;
    flash_key[1] = 0;
    return res;
}

/* result bits of flash_job_finish, above the boot_compat_check result in bits 0-5 (names inferred) */
#define FINISH_NOT_UNLOCKED 0x0040      /* programming is not unlocked by the key */
#define FINISH_ALL_OK       0x0080      /* both end markers set and the identifications fit */
#define FINISH_PROG_MARKED  0x0100      /* program end marker set */
#define FINISH_PROG_MARK_WR 0x0200      /* program end marker written or found */
#define FINISH_PROG_EMPTY   0x0400      /* program end marker erased */
#define FINISH_PROG_CRC_OK  0x0800      /* program ROM check done and good */
#define FINISH_CAL_MARKED   0x1000      /* calibration end marker set */
#define FINISH_CAL_MARK_WR  0x2000      /* calibration end marker written or found */
#define FINISH_CAL_EMPTY    0x4000      /* calibration end marker erased */
#define FINISH_CAL_CRC_OK   0x8000      /* calibration ROM check done and good */
#define FINISH_BOOT_MASK    0xFE00      /* identification bytes boot_compat_check compares (name inferred) */
#define FINISH_PROG_MASK    0xFCC0

/* end of programming (service 0x07 finish): check the identifications and the ROM checks and write the end
 * marker of an area that is complete; returns the FINISH_ bits */
_near uint16 flash_job_finish(void) /* 430069: 0x026FC; name inferred */
{
    uint16 st;
    uint32 *mark;
    uint8 m;

    flash_key[0] = FLASH_KEY_0;
    flash_key[1] = FLASH_KEY_1;
    st = boot_compat_check(FINISH_BOOT_MASK, FINISH_PROG_MASK);
    if ((flash_status & (FLASH_ST_CAL_OK | FLASH_ST_CAL_DONE)) == (FLASH_ST_CAL_OK | FLASH_ST_CAL_DONE))
        st |= FINISH_CAL_CRC_OK;
    m = boot_cal_marker_state();
    if (m == MARK_EMPTY) {
        st |= FINISH_CAL_EMPTY;
        if (((FINISH_CAL_CRC_OK | COMPAT_OK) & st) == (FINISH_CAL_CRC_OK | COMPAT_OK)) {
            flash_key[2] = FLASH_KEY_2;
            flash_key[3] = FLASH_KEY_3;
            flash_region = REGION_WRITE;
            page_buf_fill(0);
            m = (uint8)((uint32)&cal_end_marker & PAGE_MASK);
            mark = (uint32 *)(page_buf + m);
            *mark = CAL_END_MARK;
            if ((uint16)flash_region & REGION_ERASE)
                m = 0;
            flash_job_start(page_buf + m, CAL_MARK_ADDR, MARK_LEN);
            if (flash_ok)
                st = (FINISH_CAL_MARKED | FINISH_CAL_MARK_WR | st) & ~FINISH_CAL_EMPTY;
            flash_key[2] = 0;
            flash_key[3] = 0;
        }
    } else if (m == MARK_OK) {
        st |= FINISH_CAL_MARKED | FINISH_CAL_MARK_WR;
    }
    if ((flash_status & (FLASH_ST_PROG_OK | FLASH_ST_PROG_DONE)) == (FLASH_ST_PROG_OK | FLASH_ST_PROG_DONE))
        st |= FINISH_PROG_CRC_OK;
    m = boot_prog_marker_state();
    if (m == MARK_EMPTY) {
        st |= FINISH_PROG_EMPTY;
        if ((FINISH_PROG_CRC_OK & st) && !(COMPAT_PROG_BAD & st)) {
            flash_key[2] = FLASH_KEY_2;
            flash_key[3] = FLASH_KEY_3;
            flash_region = REGION_WRITE;
            page_buf_fill(0);
            m = (uint8)((uint32)&prog_end_marker & PAGE_MASK);
            mark = (uint32 *)(page_buf + m);
            *mark = PROG_END_MARK;
            if ((uint16)flash_region & REGION_ERASE)
                m = 0;
            flash_job_start(page_buf + m, PROG_MARK_ADDR, MARK_LEN);
            if (flash_ok)
                st = (FINISH_PROG_MARKED | FINISH_PROG_MARK_WR | st) & ~FINISH_PROG_EMPTY;
            flash_key[2] = 0;
            flash_key[3] = 0;
        }
    } else if (m == MARK_OK) {
        st |= FINISH_PROG_MARKED | FINISH_PROG_MARK_WR;
    }
    if (diag_mode != DIAG_MODE_KEY_OK)
        st |= FINISH_NOT_UNLOCKED;
    if (((FINISH_CAL_MARKED | FINISH_PROG_MARKED | COMPAT_OK) & st) == (FINISH_CAL_MARKED | FINISH_PROG_MARKED | COMPAT_OK))
        st |= FINISH_ALL_OK;
    flash_key[0] = 0;
    flash_key[1] = 0;
    return st;
}

/* classify the request addr/len: flash_region says which area it lies in and whether it erases or writes
 * the area; returns the byte count to use (an erase request of the program area is cut to its first page) */
_near uint16 flash_request_check(uint32 addr, uint32 len) /* 430069: 0x028B8; name inferred */
{
    uint32 last;

    flash_region = 0;
    last = addr + len;
    if (len != 0)
        last--;
    if (!((addr >= PROG_TAIL && addr <= PROG_LAST) || (last >= PROG_TAIL && last <= PROG_LAST)
        || (addr < PROG_TAIL && last > PROG_LAST)
        || (addr >= CAL_TAIL && addr <= CAL_TAIL_END) || (last >= CAL_TAIL && last <= CAL_TAIL_END)
        || (addr < CAL_TAIL && last > CAL_TAIL_END))) {
        /* (a request that touches an end marker is refused) */
        if (addr >= ERASE_REQUEST && addr <= ERASE_REQUEST) {
        if (last <= ERASE_REQUEST)
            flash_region = REGION_CAL | REGION_ERASE;
    } else if (addr >= CAL_FIRST && addr <= CAL_LAST) {
        if (last <= CAL_LAST)
            flash_region = REGION_CAL | REGION_WRITE;
    } else if (addr >= ERASE_REQUEST && addr <= ERASE_REQUEST) {
        if (last <= ERASE_REQUEST) {
            flash_region = REGION_PROG | REGION_ERASE;
        } else if (last >= PROG_FIRST && last <= PROG_LAST) {
            flash_region = REGION_PROG | REGION_ERASE;
            len = (uint16)ERASE_REQUEST - (uint16)addr + 1;
        }
    } else if (addr >= PROG_FIRST && addr <= PROG_LAST) {
        if (last <= PROG_LAST)
            flash_region = REGION_PROG | REGION_WRITE;
    } else if (addr >= BOOT_IDENT_FIRST && addr <= BOOT_IDENT_LAST && last >= BOOT_IDENT_FIRST
               && last <= BOOT_IDENT_LAST) {
        flash_region = REGION_BOOT_IDENT | REGION_WRITE;
    }
    }
    return (uint16)len;
}

/* end the job: back to the default diagnostic mode */
_near void flash_job_clear(void) /* 430069: 0x02A5E; name inferred */
{
    flash_job_area = 0;
    diag_mode = DIAG_MODE_DEFAULT;
    flash_region = 0;
    flash_job_init = 1;
}

/* erase n sectors from the list; 1 when every erase succeeded (it stops at the first failure) */
_near uint8 flash_erase_sectors(const far_uint32 *sectors, uint8 n) /* 430069: 0x02A74; name inferred */
{
    uint8 ok;
    uint8 i;

    i = 0;
    ok = 1;
    while (i < n && ok != 0) {
        flash_erase_start(sectors[i++]);
        if (!flash_erase_ok)
            ok = 0;
    }
    return ok;
}

/* fill the page buffer with v */
_near void page_buf_fill(uint8 v) /* 430069: 0x02ABC; name inferred */
{
    uint16 i;

    i = 0;
    do {
        page_buf[i] = v;
        i++;
    } while (i < PAGE_LEN);
}

/* write the page buffer to the flash page at addr if it holds anything (a failure sets job_error) */
_near void page_buf_flush(uint32 addr) /* 430069: 0x02ACE; name inferred */
{
    uint16 i;
    uint8 b;

    i = 0;
    do {
        b = page_buf[i];
        i++;
    } while (i < PAGE_LEN && b == 0);
    if (b != 0) {
        b = flash_region;
        flash_region = REGION_ERASE;
        flash_job_start(page_buf, addr, PAGE_LEN);
        if (!flash_ok)
            job_error = 1;
        flash_region = b;
    }
    page_pending = 0;
}

/* hooks of the job, all empty */
_far uint8 flash_job_hook_a(void) /* 430069: 0x02B20; name inferred */
{
    return 1;
}

_far uint8 flash_job_hook_b(void) /* 430069: 0x02B24; name inferred */
{
    return 1;
}

_far uint8 flash_job_hook_c(void) /* 430069: 0x02B28; name inferred */
{
    return 1;
}

_far uint8 flash_job_hook_d(void) /* 430069: 0x02B2C; name inferred */
{
    return 1;
}

/* before the calibration is erased: copy its identification block to the program sector */
_far uint8 ident_block_save(void) /* 430069: 0x02B30; name inferred */
{
    const huge_uint8 *src;
    uint8 i;
    uint8 key;

    src = (const huge_uint8 *)IDENT_BLOCK_ADDR;
    i = 0;
    do {
        ident_block[i] = *src;
        i++;
        src++;
    } while (i < IDENT_BLOCK_LEN);
    key = flash_key[0];
    flash_key[0] = FLASH_KEY_0;
    flash_region = REGION_WRITE;
    flash_job_start(ident_block, IDENT_SAVE_ADDR, IDENT_BLOCK_LEN);
    flash_key[0] = key;
    return 1;
}

/* before the program is erased: build the calibration's identification block from the program's records */
_far uint8 ident_block_build(void) /* 430069: 0x02B90; name inferred */
{
    uint8 i;
    uint8 key;

    i = 0;
    do {
        ident_block[i] = 0xFF;
        i++;
    } while (i < IDENT_BLOCK_LEN);
    if (boot_prog_marker_state() == MARK_OK) {
        if ((uint32)prog_header.ident != PROG_NONE) {
            i = 0;
            do {
                ident_block[i + IDENT_PROG] = prog_header.ident[i];
                i++;
            } while (i < IDENT_PROG_LEN);
        }
        if ((uint32)prog_header.part_number != PROG_NONE) {
            i = 0;
            do {
                ident_block[i + IDENT_PART_A] = prog_header.part_number[i];
                i++;
            } while (i < IDENT_PART_LEN);
        }
        if ((uint32)prog_header.part_number_b != PROG_NONE) {
            i = 0;
            do {
                ident_block[i + IDENT_PART_B] = prog_header.part_number_b[i];
                i++;
            } while (i < IDENT_PART_LEN);
        }
        key = flash_key[0];
        flash_key[0] = FLASH_KEY_0;
        flash_region = REGION_WRITE;
        flash_job_start(ident_block, IDENT_BLOCK_ADDR, IDENT_BLOCK_LEN);
        flash_key[0] = key;
    }
    return 1;
}

_far uint8 flash_job_hook_e(void) /* 430069: 0x02C82; name inferred */
{
    return 1;
}

_far uint8 flash_job_hook_f(void) /* 430069: 0x02C86; name inferred */
{
    return 1;
}

/* the identification block: in the calibration sector unless that is erased, else its copy */
_far const huge_uint8 *ident_block_address(void) /* 430069: 0x02C8A; name inferred */
{
    const huge_uint8 *p;

    for (p = (const huge_uint8 *)IDENT_BLOCK_ADDR; p < (const huge_uint8 *)(IDENT_BLOCK_ADDR + IDENT_BLOCK_LEN); p++) {
        if (*p != 0xFF)
            return (const huge_uint8 *)IDENT_BLOCK_ADDR;
    }
    return (const huge_uint8 *)IDENT_SAVE_ADDR;
}
