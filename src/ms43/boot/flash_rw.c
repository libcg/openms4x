/* flash_rw.c - boot sector: flash erase and write through RAM-resident routines, the boot identification
 * monitor and the CRC-16 step it uses */
#include "ms43.h"
#include "boot.h"

#pragma c166cc nofark on
#pragma c166cc cachepref on

extern uint32 flash_addr;               /* 430069: 0xF8DE; flash address of the job (name inferred) */
extern const uint8 *flash_src;          /* 430069: 0xF8E2; next source byte of a write (name inferred) */
#define FLASH_CMD_OFFSET 0x00100000L    /* the flash in its command window (chip select at 1 MB) (name inferred) */

extern _far void flash_write(void);     /* 430069: 0x01774 */

/* start a flash write: len bytes from data to the flash address addr */
_far void flash_job_start(const uint8 *data, uint32 addr, uint16 len) /* 430069: 0x01418; name inferred */
{
    flash_addr = addr;
    flash_src = data;
    flash_left = len;
    flash_write();
}

extern _far void flash_erase(void);     /* 430069: 0x01A28 */

/* start erasing the sector at addr */
_far void flash_erase_start(uint32 addr) /* 430069: 0x0143A; name inferred */
{
    flash_addr = addr;
    flash_request_check(addr, 0L);
    flash_erase();
}

/* ---- background ROM check: one byte of CRC-16 per call, area by area */
extern uint32 boot_chk_addr;            /* 430069: 0xF642; next byte of the boot sector check (name inferred) */
extern uint16 boot_chk_crc;             /* 430069: 0xF63A */
extern uint32 prog_chk_addr;            /* 430069: 0xF63E; next byte of the program check (name inferred) */
extern uint16 prog_chk_crc;             /* 430069: 0xF638 */
extern uint8 prog_chk_range;            /* 430069: 0xF696; range of romchk_prog being checked */
extern uint32 cal_chk_addr;             /* 430069: 0xF646; next byte of the calibration check (name inferred) */
extern uint16 cal_chk_crc;              /* 430069: 0xF63C */
extern uint8 cal_chk_range;             /* 430069: 0xF697; range of romchk_cal being checked */
extern const uint16 cal_chk_mode;       /* 430069: 0x73FFE; 0xFFFF: the calibration has no CRC, its tag decides (name inferred) */
extern const uint8 prog_tail_tag;       /* 430069: 0x6FFB0; first byte of the program's identification block */
#define PROG_TAIL_TAG_CAL_OK    0xA8    /* with cal_chk_mode erased: the calibration counts as checked good (name inferred) */

_far void crc16_update(const huge_uint8 *p, uint16 *crc); /* 430069: 0x01742 */

/* advance the ROM checks that flash_status requests or has running */
_far void romchk_step(void) /* 430069: 0x01460; name inferred */
{
    if (flash_status & FLASH_ST_BOOT_REQUEST) {
        flash_status &= ~FLASH_ST_BOOT_ALL;
        if (romchk_boot_range[0].first != PROG_NONE) {
            boot_chk_addr = romchk_boot_range[0].first;
            boot_chk_crc = romchk_seed_boot;
            flash_status |= FLASH_ST_BOOT_RUNNING;
        } else {
            flash_status |= FLASH_ST_BOOT_DONE | FLASH_ST_BOOT_EMPTY;
        }
    } else if (flash_status & FLASH_ST_BOOT_RUNNING) {
        if (boot_chk_addr <= romchk_boot_range[0].last) {
            crc16_update((const huge_uint8 *)boot_chk_addr, &boot_chk_crc);
            boot_chk_addr++;
        } else if (boot_chk_crc == romchk_boot.crc) {
            flash_status &= ~FLASH_ST_BOOT_RUNNING;
            flash_status |= FLASH_ST_BOOT_DONE | FLASH_ST_BOOT_OK;
        } else {
            flash_status &= ~(FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_OK);
            flash_status |= FLASH_ST_BOOT_DONE;
        }
    }
    if (flash_status & FLASH_ST_PROG_REQUEST) {
        flash_status &= ~FLASH_ST_PROG_ALL;
        if (romchk_prog_range[0].first != PROG_NONE) {
            prog_chk_addr = romchk_prog_range[0].first;
            prog_chk_crc = prog_header.checksum_info[0] + (prog_header.checksum_info[1] << 8);
            flash_status |= FLASH_ST_PROG_RUNNING;
        } else {
            flash_status |= FLASH_ST_PROG_DONE | FLASH_ST_PROG_EMPTY;
        }
        prog_chk_range = 0;
    } else if (flash_status & FLASH_ST_PROG_RUNNING) {
        if (prog_chk_addr <= romchk_prog_range[prog_chk_range].last) {
            crc16_update((const huge_uint8 *)prog_chk_addr, &prog_chk_crc);
            prog_chk_addr++;
        } else if (++prog_chk_range < romchk_prog.nranges) {
            prog_chk_addr = romchk_prog_range[prog_chk_range].first;
        } else if (prog_chk_crc == romchk_prog.crc) {
            flash_status &= ~FLASH_ST_PROG_RUNNING;
            flash_status |= FLASH_ST_PROG_DONE | FLASH_ST_PROG_OK;
        } else {
            flash_status &= ~(FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_OK);
            flash_status |= FLASH_ST_PROG_DONE;
        }
    }
    if (flash_status & FLASH_ST_CAL_REQUEST) {
        flash_status &= ~FLASH_ST_CAL_ALL;
        if (romchk_cal_range[0].first != PROG_NONE) {
            if (cal_chk_mode != 0xFFFF) {
                cal_chk_addr = romchk_cal_range[0].first;
                cal_chk_crc = prog_header.cal_checksum_info[0] + (prog_header.cal_checksum_info[1] << 8);
                flash_status |= FLASH_ST_CAL_RUNNING;
            } else if (prog_tail_tag == PROG_TAIL_TAG_CAL_OK) {
                flash_status |= FLASH_ST_CAL_DONE | FLASH_ST_CAL_OK;
            } else {
                flash_status |= FLASH_ST_CAL_DONE;
            }
        } else {
            flash_status |= FLASH_ST_CAL_DONE | FLASH_ST_CAL_EMPTY;
        }
        cal_chk_range = 0;
    } else if (flash_status & FLASH_ST_CAL_RUNNING) {
        if (cal_chk_addr <= romchk_cal_range[cal_chk_range].last) {
            crc16_update((const huge_uint8 *)cal_chk_addr, &cal_chk_crc);
            cal_chk_addr++;
        } else if (++cal_chk_range < romchk_cal.nranges) {
            cal_chk_addr = romchk_cal_range[cal_chk_range].first;
        } else if (cal_chk_crc == romchk_cal.crc) {
            flash_status &= ~FLASH_ST_CAL_RUNNING;
            flash_status |= FLASH_ST_CAL_DONE | FLASH_ST_CAL_OK;
        } else {
            flash_status &= ~(FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_OK);
            flash_status |= FLASH_ST_CAL_DONE;
        }
    }
}

/* CRC-16, reflected polynomial 0xA001 (CRC-16/ARC), of one byte */
_far void crc16_update(const huge_uint8 *p, uint16 *crc) /* 430069: 0x01742; name inferred */
{
    uint16 i;
    sint16 b;

    b = *p;
    for (i = 0; i < 8; i++) {
        if ((*crc ^ b) & 1)
            *crc = (*crc >> 1) ^ 0xA001;
        else
            *crc = *crc >> 1;
        b >>= 1;
    }
}

/* ---- flash write and erase.  The routine that drives the flash runs from RAM (ram_exec), since the flash
 * cannot be read while it programs; it is copied there for each job, with the poll hook it calls, and wiped after */
extern uint16 flash_poll_period;        /* 430069: 0xF8EA; system ticks between calls of the poll hook (name inferred) */
extern uint8 ram_poll_hook[];           /* 430069: 0xFB3E; RAM copy of the hook the flash routines call while they wait */
extern _far void ram_exec_run(void);    /* 430069: 0x0F980; the routine copied to ram_exec */

/* the routines copied to RAM, in flash order: each one's length is the distance to the next */
_far void flash_write_ram(void);        /* 430069: 0x01C04 */
_far void flash_erase_ram(void);        /* 430069: 0x01D56 */
_far void flash_write_none(void);       /* 430069: 0x01EB0 */
_far void flash_erase_none(void);       /* 430069: 0x01EB2 */
_far void flash_poll_hook(void);        /* 430069: 0x01EB4 */
_far void boot_service_none(void);      /* 430069: 0x01EB6 */

/* write flash_left bytes from flash_src to flash_addr.  The destination must be erased (0xFF; or, when the
 * job erases the area, 0x00) unless the program's key is used. */
_far void flash_write(void) /* 430069: 0x01774; name inferred */
{
    uint16 i;
    huge_uint8 *dst;
    uint8 c;
    auto const huge_uint8 *src;         /* no register left: on the stack */
    auto uint16 n;

    flash_ok = 0;
    i = 0;
    src = (const huge_uint8 *)flash_addr;
    if (FLASH_KEY_OK()) {
        if (flash_left != 0) {
            if (flash_region & REGION_ERASE) {
                n = (uint16)flash_erase_none - (uint16)flash_write_none;
                if (n <= (uint16)(ram_exec_word_end - ram_exec)) {
                    c = 0;
                    if (flash_key[0] == FLASH_KEY_0) {
                        i = 0;
                        do {
                            c = *src++;
                            i++;
                        } while (i < flash_left && c == 0);
                    }
                    if (c == 0) {
                        src = (const huge_uint8 *)flash_write_none;
                        i = 1;
                    } else {
                        i = 0;
                    }
                }
            } else if (flash_region & REGION_WRITE) {
                n = (uint16)flash_erase_ram - (uint16)flash_write_ram;
                if (n <= (uint16)(ram_exec_end - ram_exec)) {
                    c = 0xFF;
                    if (flash_key[0] == FLASH_KEY_0) {
                        i = 0;
                        do {
                            c = *src++;
                            i++;
                        } while (i < flash_left && c == 0xFF);
                    }
                    if (c == 0xFF) {
                        src = (const huge_uint8 *)flash_write_ram;
                        i = 1;
                        flash_addr += FLASH_CMD_OFFSET;
                    } else {
                        i = 0;
                    }
                }
            }
            if (i == 1) {
                if ((flash_addr + flash_left) & 1)
                    flash_odd_end = 1;
                else
                    flash_odd_end = 0;
                if (flash_addr & 1) {
                    flash_odd_start = 1;
                    flash_left++;
                    flash_src--;
                    flash_addr--;
                    c = 1;
                } else {
                    flash_odd_start = 0;
                }
                WDTCON = WDT_RELOAD_LONG;
                _srvwdt();
                dst = ram_exec;
                for (i = 0; i < n; i++) {
                    *dst = *src;
                    src++;
                    dst++;
                }
                flash_poll_period = 0xFFFF;
                src = (const huge_uint8 *)flash_poll_hook;
                dst = ram_poll_hook;
                for (i = (uint16)flash_poll_hook; i < (uint16)boot_service_none; i++) {
                    *dst = *src;
                    src++;
                    dst++;
                }
                if (!boot_prog_enabled)
                    prog_header.flash_enter();
                WDTCON = WDT_RELOAD_LONG;
                _srvwdt();
                ram_exec_run();
                if (!boot_prog_enabled)
                    prog_header.flash_leave();
                dst = ram_poll_hook;
                for (i = (uint16)flash_poll_hook; i < (uint16)boot_service_none; i++) {
                    *dst = 0;
                    dst++;
                }
                dst = ram_exec;
                for (i = 0; i < n; i++) {
                    *dst = 0;
                    dst++;
                }
                if (c == 1 && flash_left != 0)
                    flash_left--;
            } else {
                flash_left = 0;
            }
        } else {
            flash_ok = 1;
        }
    } else {
        flash_left = 0;
    }
}

/* erase the sector at flash_addr */
_far void flash_erase(void) /* 430069: 0x01A28; name inferred */
{
    uint16 i;
    huge_uint8 *dst;
    uint16 n;
    auto const huge_uint8 *src;         /* no register left: on the stack */

    flash_erase_ok = 0;
    i = 0;
    if (FLASH_KEY_OK()) {
        if (flash_region & REGION_ERASE) {
            n = (uint16)flash_poll_hook - (uint16)flash_erase_none;
            if (n <= (uint16)(ram_exec_word_end - ram_exec)) {
                src = (const huge_uint8 *)flash_erase_none;
                i = 1;
            }
        } else if (flash_region & REGION_WRITE) {
            n = (uint16)flash_write_none - (uint16)flash_erase_ram;
            if (n <= (uint16)(ram_exec_limit - ram_exec)) {
                src = (const huge_uint8 *)flash_erase_ram;
                i = 1;
                flash_addr += FLASH_CMD_OFFSET;
            }
        }
        if (i == 1) {
            if (flash_key[1] == FLASH_KEY_1_ALT) {
                /* restart the supply average; flash_erase_ram stops the erase if the supply drops */
                supply_adc = 0;
                supply_adc_count = SUPPLY_ADC_SAMPLES;
                ADCON = ADCON_ADST | ADC_CH_SUPPLY;
                ADST = 1;
            }
            WDTCON = WDT_RELOAD_LONG;
            _srvwdt();
            dst = ram_exec;
            for (i = 0; i < n; i++) {
                *dst = *src;
                src++;
                dst++;
            }
            flash_poll_period = 0xFFFF;
            src = (const huge_uint8 *)flash_poll_hook;
            dst = ram_poll_hook;
            for (i = (uint16)flash_poll_hook; i < (uint16)boot_service_none; i++) {
                *dst = *src;
                src++;
                dst++;
            }
            if (!boot_prog_enabled)
                prog_header.flash_enter();
            WDTCON = WDT_RELOAD_LONG;
            _srvwdt();
            ram_exec_run();
            if (!boot_prog_enabled)
                prog_header.flash_leave();
            dst = ram_poll_hook;
            for (i = (uint16)flash_poll_hook; i < (uint16)boot_service_none; i++) {
                *dst = 0;
                dst++;
            }
            dst = ram_exec;
            for (i = 0; i < n; i++) {
                *dst = 0;
                dst++;
            }
        }
    }
}

/* ---- the empty routines.  For the erase region (REGION_ERASE) the RAM routine only returns, and the poll hook
 * copied to ram_poll_hook has nothing to do; the unused entries of boot_services return as well. */
_far void flash_write_none(void) /* 430069: 0x01EB0; name inferred */
{
}

_far void flash_erase_none(void) /* 430069: 0x01EB2; name inferred */
{
}

_far void flash_poll_hook(void) /* 430069: 0x01EB4; name inferred */
{
}

_far void boot_service_none(void) /* 430069: 0x01EB6; name inferred */
{
}
