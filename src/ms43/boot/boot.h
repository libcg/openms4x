/* boot.h - names shared by the boot sector C sources (src/ms43/boot): C167 peripheral bits, the RAM the
 * boot code owns while it runs, and the program-sector addresses it reads.  The DS2 telegram layout is
 * the program's (ds2.h).  Names marked "name inferred" are taken from how the code uses the object. */
#ifndef BOOT_H
#define BOOT_H
#include "ds2.h"

/* The boot sector code was generated in a different mode from the program's; these per-unit options of
 * c166cc select it (docs/compiler-rules.md, "Boot sector code generation"). */
#pragma c166cc iramld on
#pragma c166cc nozob on
#pragma c166cc nofark2 on
#pragma c166cc srstlong on
#pragma c166cc hugeld on
#pragma c166cc andbyte on
#pragma c166cc nouclim on
#pragma c166cc lhomereg on
#pragma c166cc leqlo on
#pragma c166cc lcmpne on
#pragma c166cc lstdirect on
#pragma c166cc hadrk on
#pragma c166cc hugekrf on
#pragma c166cc icall 03040

/* ---- C167 serial channel ASC0 (C167CR user's manual: S0CON, S0xIC interrupt control) */
extern volatile uint16 S0CON_FFB0, S0TBUF_FEB0, S0RBUF_FEB2, S0BG_FEB4;
#define S0CON       S0CON_FFB0
#define S0TBUF      S0TBUF_FEB0
#define S0RBUF      S0RBUF_FEB2
#define S0BG        S0BG_FEB4
#define S0CON_ERR   0x0700      /* parity, framing and overrun error flags */
#define S0STP       b_FFB0_3    /* S0CON: two stop bits */
#define S0REN       b_FFB0_4    /* S0CON: receiver enable */
#define S0BRS       b_FFB0_13   /* S0CON: baud rate divide-by-2 select */
#define S0TIR       b_FF6C_7    /* transmit interrupt request */
#define S0TIE       b_FF6C_6    /* transmit interrupt enable */
#define S0RIR       b_FF6E_7    /* receive interrupt request */
#define S0RIE       b_FF6E_6    /* receive interrupt enable */
#define S0EIR       b_FF70_7    /* error interrupt request */
#define S0EIE       b_FF70_6    /* error interrupt enable */
extern bit b_FFB0_3, b_FFB0_4, b_FFB0_13, b_FF6C_6, b_FF6C_7, b_FF6E_6, b_FF6E_7, b_FF70_6, b_FF70_7;
extern volatile uint16 S0TIC_FF6C;
#define S0TIC       S0TIC_FF6C  /* ASC0 transmit interrupt control */
/* port 3 pin 10 is TxD0: P3 output latch, DP3 direction (1 = output), ODP3 open-drain select (ESFR) */
#define P3_TXD0     P3_FFC4_10
#define DP3_TXD0    DP3_FFC6_10
#define ODP3_TXD0   e_F1C6_10
extern bit P3_FFC4_10, DP3_FFC6_10, e_F1C6_10;

/* ---- C167 data page pointer 0: near addresses 0x0000-0x3FFF use the 16 KB page it holds */
extern volatile uint16 DPP0_FE00;
#define DPP0        DPP0_FE00
#define PAGE_SIZE   0x4000
#define PAGE_OFFSET_MASK 0x3FFF

/* ---- DS2 link state of the boot code (bit-addressable word 0xFD00) */
#define ds2_svc_pending     b_FD00_0    /* the service in ds2_cmd runs again without a new request (name inferred) */
#define ds2_rx_done         b_FD00_1    /* a complete request with a good checksum is in ds2_request */
#define ds2_rx_active       b_FD00_2    /* a request telegram is being received */
#define ds2_reply_due       b_FD00_3    /* the handler built a reply; send it */
#define ds2_tx_active       b_FD00_6    /* the reply is being sent */
#define ds2_link_flag4      b_FD00_4    /* cleared by boot_asc0_init; no other boot code uses it (name inferred) */
#define ds2_rx_flag7        b_FD00_7    /* cleared with the link state (name inferred) */
#define ds2_baud_switched   b_FD00_8    /* the link runs at the rate service 0x91 selected */
extern bit b_FD00_0, b_FD00_1, b_FD00_2, b_FD00_3, b_FD00_4, b_FD00_6, b_FD00_7, b_FD00_8;

#define DS2_ADDR_ECU        0x12        /* DS2 address of the engine ECU */

/* ---- DS2 link RAM */
extern uint8 ds2_reply_buf[DS2_TEL_MAX];    /* 430069: 0xF74D; DS2_REPLY as a byte array (checksum, seed) */
extern struct ds2_tel ds2_request;      /* 430069: 0xF6CD */
extern uint8 ds2_cmd;                   /* 430069: 0xF7CD; service code being handled */
extern uint8 ds2_link_cks;              /* 430069: 0xF7CE; running XOR of the request bytes */
extern uint8 ds2_link_count;            /* 430069: 0xF7CF; bytes received, or reply bytes still to send */
extern uint8 ds2_baud_next;             /* 430069: 0xF7D7; S0BG reload of the rate service 0x91 selected */
extern uint16 ds2_reply_delay;          /* 430069: 0xF904; 1, or 5 while a service continues over several calls (name inferred) */
extern uint16 ds2_rx_timer;             /* 430069: 0xF902; ticks since the last received byte */
extern uint16 ds2_idle_limit;           /* 430069: 0xF90A; idle ticks allowed before the next poll (name inferred) */
extern uint8 *ds2_tx_ptr;               /* 430069: 0xF912; next reply byte to send */
extern uint8 *ds2_rx_ptr;               /* 430069: 0xF914; where the next request byte goes */
extern uint16 ds2_idle_ticks;           /* 430069: 0xF916; requested idle limit (name inferred) */
extern uint16 ds2_baud_mode;            /* 430069: 0xF918; 1 or 2: rate class from service 0x91 (name inferred) */
extern uint32 reply_addr;               /* 430069: 0xF90C; address ds2_reply_addr24 is writing (name inferred) */

/* ---- diagnostic session */
#define SESSION_STARTED     1
#define SESSION_RUNNING     2
#define SESSION_TIMED_OUT   4
#define SESSION_TIMEOUT     9           /* session_tick calls (200 main-loop ticks each) */
#define DIAG_MODE_DEFAULT   1           /* service 0x90 not used yet */
#define DIAG_MODE_SEED      4           /* seed sent: the next 0x90 request carries the key */
#define DIAG_MODE_KEY_OK    2           /* unlocked by the key: programming allowed */
#define DIAG_MODE_CODE      0x40        /* access-code request acknowledged */
#define DIAG_MODE_CODE_OK   0x20        /* unlocked by the access code: programming allowed */
#define SECURITY_TRIES      2           /* failed 0x90 attempts before every further request is rejected */
extern uint8 sec_seed_pos;              /* 430069: 0xF7D0; reply byte the key is taken from (name inferred) */
extern uint8 sec_failures;              /* 430069: 0xF7D1; failed 0x90 attempts (name inferred) */
extern uint8 sec_key[4];                /* 430069: 0xF7D2; expected key (name inferred) */
extern uint8 diag_session;              /* 430069: 0xF6B0 */
extern uint8 diag_mode;                 /* 430069: 0xF6B1 */
extern uint16 diag_session_timer;       /* 430069: 0xF632 */

/* ---- boot sector tables (boot_tables.c) */
#define BAUD_RATES          6           /* entries before the 0xFF end marker */
extern const far_uint8 boot_baud_rates[7 * 3];  /* 430069: 0x00290; 24-bit baud rates, high byte first */
extern const far_uint8 boot_baud_reload[7];     /* 430069: 0x002A5; S0BG reload of each rate */

/* ---- boot sector identification (boot_tables.c, 0x03C30); the reply of service 0x0D gives the
 * addresses of these fields so a tester can read them with service 0x06 */
extern const far_uint8 boot_hw_code[2];         /* 430069: 0x03C30; boot hardware code */
extern const far_uint8 boot_variant;            /* 430069: 0x03C32 */
extern const far_uint8 boot_revision;           /* 430069: 0x03C33 */
extern const far_uint8 boot_sw_ref[12];         /* 430069: 0x03C34; boot software reference digits */
struct boot_str24 { uint8 s[24]; };
extern const struct boot_str24 boot_sw_number;  /* 430069: 0x03FE8; stored three times */

/* ---- the program sector as the boot code reads it: header at 0x6ED00 (pointers the program provides) */
struct prog_header {
    uint16 ramtest[3];                  /* +0x00: RAM test patterns */
    void (*start)(void);                /* +0x06: program start */
    uint8 reserved_0a[4];
    void (*flash_enter)(void);          /* +0x0E: called before a flash routine runs from RAM while the program owns the ECU (name inferred) */
    void (*flash_leave)(void);          /* +0x12: called after it (name inferred) */
    uint8 reserved_16[8];
    void (*ram_check_hook)(void);       /* +0x1E: called before a checked RAM routine runs while the program owns the ECU (name inferred) */
    uint8 reserved_22[0x14];
    const huge_uint8 *hw_index;         /* +0x36: two hardware index digits (name inferred) */
    const huge_uint8 *part_number;      /* +0x3A: seven part number digits (name inferred) */
    const huge_uint8 *part_number_b;    /* +0x3E: second part number, seven digits (name inferred) */
    const huge_uint8 *checksum_info;    /* +0x42: ROM check description (name inferred) */
    const huge_uint8 *ident;            /* +0x46: program identification record */
    uint8 reserved_4a[0x10];
    const huge_uint8 *cal_checksum_info;    /* +0x5A: seed of the calibration ROM check (name inferred) */
    const huge_uint8 *cal_ident;        /* +0x5E: calibration identification record */
};
extern const struct prog_header prog_header;    /* 430069: 0x6ED00 */
#define PROG_NONE   0xFFFFFFFFL         /* erased pointer: no program */
/* fixed identification records, as 24-bit addresses (0xE0000 is the program sector through the 0x80000 mirror) */
#define PROG_TAIL_IDENT_ADDR    0x000EFFCCL     /* program identification at the top of the program sector (name inferred) */
#define PROG_TAIL_NUMBERS_ADDR  0x000EFFB0L     /* program part numbers before it (name inferred) */
#define CAL_NUMBERS_ADDR        0x0007004CL     /* calibration part numbers (name inferred) */
#define PROG_IDENT_NUMBERS      0x1C            /* the part numbers lie this far before the program identification */
#define CAL_IDENT_NUMBERS       0x3C            /* and this far into the calibration identification */

/* ---- ROM check tables: CRC-16 (romchk_step) over address ranges.  Each table is a header followed by its
 * ranges; the boot sector's is at 0x03C24, the program's at 0x6FDE0, the calibration's at 0x73FE0 (each is
 * written with its area) */
struct romchk {
    uint16 crc;                         /* expected CRC */
    uint8 nranges;                      /* entries in the range array after the header */
    uint8 reserved;
};
struct romchk_range {
    uint32 first;                       /* first byte */
    uint32 last;                        /* last byte */
};
extern const struct romchk romchk_boot;             /* 430069: 0x03C24 */
extern const struct romchk_range romchk_boot_range[1];  /* 430069: 0x03C28 */
extern const far_uint16 romchk_seed_boot;           /* 430069: 0x03FE6; CRC start value of the boot check */
extern const struct romchk romchk_prog;             /* 430069: 0x6FDE0 */
extern const struct romchk_range romchk_prog_range[];   /* 430069: 0x6FDE4 */
extern const struct romchk romchk_cal;              /* 430069: 0x73FE0 */
extern const struct romchk_range romchk_cal_range[];    /* 430069: 0x73FE4 */

/* ---- flash programming state (flash_job.asm) */
extern uint16 flash_status;             /* 430069: 0xF8F4; checksum state of the three areas (service 0x0A) */
/* each area has four flags (names inferred): checked good, check running, check requested, check done */
#define FLASH_ST_CAL_OK         0x0001  /* calibration 0x70000-0x7FFEF */
#define FLASH_ST_CAL_RUNNING    0x0002
#define FLASH_ST_CAL_REQUEST    0x0004
#define FLASH_ST_CAL_DONE       0x0008
#define FLASH_ST_PROG_OK        0x0020  /* program 0x90000-0xEFFEF */
#define FLASH_ST_PROG_RUNNING   0x0040
#define FLASH_ST_PROG_REQUEST   0x0080
#define FLASH_ST_PROG_DONE      0x0100
#define FLASH_ST_BOOT_OK        0x0400  /* boot identification 0x3C24-0x3FFF */
#define FLASH_ST_BOOT_RUNNING   0x0800
#define FLASH_ST_BOOT_REQUEST   0x1000
#define FLASH_ST_BOOT_DONE      0x2000
/* the area has no ROM check table (its first range starts erased) (names inferred) */
#define FLASH_ST_CAL_EMPTY      0x0010
#define FLASH_ST_PROG_EMPTY     0x0200
#define FLASH_ST_BOOT_EMPTY     0x4000
#define FLASH_ST_CAL_ALL        (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_REQUEST | FLASH_ST_CAL_DONE | FLASH_ST_CAL_EMPTY)
#define FLASH_ST_PROG_ALL       (FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_REQUEST | FLASH_ST_PROG_DONE | FLASH_ST_PROG_EMPTY)
#define FLASH_ST_BOOT_ALL       (FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_REQUEST | FLASH_ST_BOOT_DONE | FLASH_ST_BOOT_EMPTY)
#define FLASH_ST_BUSY   (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_REQUEST | FLASH_ST_PROG_RUNNING | \
                         FLASH_ST_PROG_REQUEST | FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_REQUEST)
extern uint32 job_addr;                 /* 430069: 0xF8EC; 24-bit address of the service 0x07 request */
extern uint32 job_len;                  /* 430069: 0xF8F0; its byte count */
extern uint8 prog_result;               /* 430069: 0xF7D6; result code service 0x07 reports (name inferred) */
#define PROG_OK             1
#define PROG_FAILED         2
#define PROG_CAL_CHECK_BAD  9           /* flash_job_finish: identification checks (names inferred) */
#define PROG_PROG_CHECK_BAD 10
#define PROG_COMPAT_BAD     11
#define PROG_PROG_CRC_BAD   12
#define PROG_CAL_MARK_BAD   13
#define PROG_PROG_MARK_BAD  14
#define PROG_CAL_CRC_BAD    15
extern uint8 flash_region;              /* 430069: 0xF693; area flash_request_check found the request in */
#define REGION_BOOT_IDENT   0x01        /* 0x3C24-0x3FFF */
#define REGION_PROG         0x02        /* 0x90000-0xEFFFF */
#define REGION_CAL          0x04        /* 0x70000-0x7FFEF */
#define REGION_ERASE        0x10        /* the request covers the whole area: erase it */
#define REGION_WRITE        0x20        /* the request lies inside the area: write it */
extern uint8 flash_key[4];              /* 430069: 0xF8FA; unlock sequence the flash routines check (name inferred) */
#define FLASH_KEY_0 0x53
#define FLASH_KEY_1 0xAC
#define FLASH_KEY_2 0xCA
#define FLASH_KEY_3 0x35
#define FLASH_KEY_0_ALT 0x65            /* second accepted first byte (name inferred) */
#define FLASH_KEY_1_ALT 0x96            /* second accepted second byte; flash_erase then watches the supply (name inferred) */
#define FLASH_KEY_OK()  ((flash_key[0] == FLASH_KEY_0 || flash_key[0] == FLASH_KEY_0_ALT) && \
                         (flash_key[1] == FLASH_KEY_1 || flash_key[1] == FLASH_KEY_1_ALT) && \
                         flash_key[2] == FLASH_KEY_2 && flash_key[3] == FLASH_KEY_3)
extern uint16 flash_left;               /* 430069: 0xF8E4; bytes of the flash write still to go */
#define flash_ok    b_FD06_1            /* the last flash write succeeded (name inferred) */
#define flash_erase_ok  b_FD06_2        /* the last sector erase succeeded (name inferred) */
#define flash_odd_start b_FD06_3        /* the write starts at an odd address: one byte of the flash is rewritten (name inferred) */
#define flash_odd_end   b_FD06_4        /* the write ends at an odd address (name inferred) */
#define boot_prog_enabled b_FD06_0      /* programming is allowed (name inferred) */
extern bit b_FD06_0, b_FD06_1, b_FD06_2, b_FD06_3, b_FD06_4;
/* RAM the flash routines are copied to and run from (flash.asm); access-code mode of service 0x07 may
 * write it.  The ends are those of the routines the boot code copies there (names inferred). */
extern uint8 ram_exec[];                /* 430069: 0xF980 */
extern uint8 ram_exec_word_end[];       /* 430069: 0xF982; end of a one-word routine */
extern uint8 ram_exec_end[];            /* 430069: 0xFAD2; end of the flash write routine */
extern uint8 ram_exec_limit[];          /* 430069: 0xFADA */
#define PROG_BLOCK_MAX  0x77            /* service 0x07 block size limit */

/* ---- supply voltage watch: the boot loop and the erase poll average eight conversions of the supply channel */
extern volatile uint16 ADCON_FFA0;
#define ADCON       ADCON_FFA0          /* A/D converter control */
#define ADCON_ADST  0x0080              /* start a conversion */
#define ADC_CH_SUPPLY 1                 /* channel of the supply voltage (name inferred) */
#define ADST        b_FFA0_7            /* ADCON: conversion start */
#define ADBSY       b_FFA0_8            /* ADCON: converter busy */
extern volatile bit b_FFA0_7, b_FFA0_8;
extern uint16 supply_adc_sum;           /* 430069: 0xF634; sum of the conversions so far (name inferred) */
extern uint16 supply_adc;               /* 430069: 0xF636; average of the last eight conversions (name inferred) */
extern uint8 supply_adc_count;          /* 430069: 0xF692; conversions still to sum (name inferred) */
#define SUPPLY_ADC_SAMPLES 8
extern volatile uint16 WDTCON_FFAE;
#define WDTCON      WDTCON_FFAE         /* watchdog control */
#define WDT_RELOAD_LONG 0xCD01          /* the longest watchdog period, set around flash jobs (name inferred) */
extern uint8 flash_job_area;            /* 430069: 0xF8FF; area of the running erase/write job, 0 none (1 calibration, 2 program) */

/* ---- identification checks (boot_main.c): the end markers are the last words before the
 * 16-byte tail of the calibration and program sectors, written last when an area is programmed */
extern const far_uint32 cal_end_marker;     /* 430069: 0x7FFF0 */
extern const far_uint32 prog_end_marker;    /* 430069: 0xEFFF0; 0x6FFF0 through the 0x80000 mirror */
#define CAL_END_MARK    0x90482442L         /* bytes 42 24 48 90 */
#define PROG_END_MARK   0x42244890L         /* bytes 90 48 24 42 */
#define MARK_ERASED     0xFFFFFFFFL
#define MARK_BAD        0                   /* marker state: anything else */
#define MARK_OK         1
#define MARK_EMPTY      2
extern _near uint8 boot_cal_marker_state(void);     /* 430069: 0x022A0 */
extern _near uint8 boot_prog_marker_state(void);    /* 430069: 0x022D0 */
extern _near uint8 boot_compat_check(uint16 boot_mask, uint16 prog_mask); /* 430069: 0x02126 */
/* result of boot_compat_check (names inferred) */
#define COMPAT_BOOT_IDENT_BAD   0x01    /* no two copies of the boot software number agree */
#define COMPAT_PROG_IDENT_BAD   0x02    /* no program identification, or no two copies agree */
#define COMPAT_CAL_IDENT_BAD    0x04    /* the same for the calibration */
#define COMPAT_BOOT_PROG        0x08    /* boot and program identifications do not fit */
#define COMPAT_PROG_CAL         0x10    /* program and calibration identifications do not fit */
#define COMPAT_OK               0x20

/* flash jobs (flash_rw.c, flash_job.c) */
extern _far void flash_job_start(const uint8 *data, uint32 addr, uint16 len);  /* 430069: 0x01418 */
extern _far void flash_erase_start(uint32 addr);                    /* 430069: 0x0143A */
extern _near uint8 flash_area_erase(uint8 program);                 /* 430069: 0x02300 */
extern _near uint8 flash_job_open(void);                            /* 430069: 0x0244E */
extern _near uint8 flash_job_write(const uint8 *data, uint16 len);  /* 430069: 0x024A0 */
extern _near uint8 flash_job_close(void);                           /* 430069: 0x026A2 */
extern _near uint16 flash_job_finish(void);                         /* 430069: 0x026FC */
extern _near uint16 flash_request_check(uint32 addr, uint32 len);   /* 430069: 0x028B8 */
extern _far const huge_uint8 *ident_block_address(void);            /* 430069: 0x02C8A */

/* ---- ECU identification (ecu_ident, a reserved per-ECU area of link/boot.ld at 0x03C40) */
extern const far_uint8 ecu_report_word[4];  /* 430069: 0x03F5C; reported by ds2_reply_word (name inferred) */
extern const far_uint8 ecu_access_code[4];  /* 430069: 0x03F60; service 0x90 accepts it in DIAG_MODE_CODE (name inferred) */
extern const far_uint8 ecu_serial[8];       /* 430069: 0x03F8C; reported by service 0x00 (name inferred) */
extern const far_uint8 ecu_key_base[4];     /* 430069: 0x03F90; added to the seed bytes of service 0x90 (name inferred) */
extern const far_uint8 ecu_info_a[2];       /* 430069: 0x03F98; reported by service 0x00, mixed into the key (name inferred) */
extern const far_uint8 ecu_info_b[2];       /* 430069: 0x03F9C; reported by service 0x00, mixed into the key (name inferred) */
extern const far_uint8 ecu_ident;           /* 430069: 0x03C40; start of the per-ECU identification */
extern const far_uint8 ecu_number_a;        /* 430069: 0x03F00; reported by service 0x53 (name inferred) */
extern const far_uint8 ecu_number_b;        /* 430069: 0x03FA6; reported by service 0x53 (name inferred) */
extern const far_uint8 ecu_number_c;        /* 430069: 0x03FB2; reported by service 0x53 (name inferred) */


/* Shared boot-sector declarations */
extern volatile bit b_FF10_11;
extern uint8 ram_poll_hook[]; /* 430069: 0xFB3E; RAM copy of the hook the flash routines call while they wait */
extern _far void asc0_reset(void); /* 430069: 0x01304 */
extern _far void boot_service_none(void); /* 430069: 0x01EB6 */
extern _far void crc16_update(const huge_uint8 *p, uint16 *crc); /* 430069: 0x01742 */
extern _far void diag_session_start(void); /* 430069: 0x013D8 */
extern _far void ds2_request_done(void); /* 430069: 0x01104 */
extern _far void ds2_svc_baud_rate(void); /* 430069: 0x01250 */
extern _far void ds2_svc_boot_ident(void); /* 430069: 0x0086A */
extern _far void ds2_svc_flash_status(void); /* 430069: 0x00EA8 */
extern _far void ds2_svc_ident(void); /* 430069: 0x006C8 */
extern _far void ds2_svc_part_numbers(void); /* 430069: 0x00F3A */
extern _far void ds2_svc_program(void); /* 430069: 0x00A88 */
extern _far void ds2_svc_read_memory(void); /* 430069: 0x0095C */
extern _far void flash_erase(void); /* 430069: 0x01A28 */
extern _far void flash_write(void); /* 430069: 0x01774 */
extern _far void romchk_step(void); /* 430069: 0x01460 */
#endif
