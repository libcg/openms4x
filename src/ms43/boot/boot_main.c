/* boot_main.c - boot sector: the boot loop and the identification checks the programming job runs
 * (boot, program and calibration identifications, the calibration end marker) */
#include "ms43.h"
#include "boot.h"

/* ---- timer T1: the free-running time base of the boot loop */
extern volatile uint16 T1_FE52, T1REL_FE56, T01CON_FF50, T1IC_FF9E;
#define T1          T1_FE52
#define T1REL       T1REL_FE56
#define T01CON      T01CON_FF50
#define T1IC        T1IC_FF9E
#define T01CON_T0_MASK  0x00FF          /* timer T0 half of T01CON, kept */
#define T01CON_T1_RUN   0x4300          /* T1R run, T1 timer mode, prescaler /64 */
#define BOOT_TICK       0x177           /* T1 counts of one boot loop tick (1 ms at /64 of 24 MHz) */

/* set up timer T1 as the boot loop's time base */
_near void timer1_init(void) /* 430069: 0x01FF2; name inferred */
{
    T1REL = 0;
    T1IC = 0;
    T01CON &= T01CON_T0_MASK;
    T01CON |= T01CON_T1_RUN;
}

/* state of the calibration end marker */
_near uint8 boot_cal_marker_state(void) /* 430069: 0x022A0; name inferred */
{
    uint32 m;

    m = cal_end_marker;
    if (m == CAL_END_MARK)
        return MARK_OK;
    if (m == MARK_ERASED)
        return MARK_EMPTY;
    return MARK_BAD;
}

/* state of the program end marker (last two words before the 16-byte tail at 0x6FFF0) */
_near uint8 boot_prog_marker_state(void) /* 430069: 0x022D0; name inferred */
{
    {
        uint32 m;

        m = prog_end_marker;
        return (m == PROG_END_MARK) ? MARK_OK
             : (m == MARK_ERASED)   ? MARK_EMPTY
             :                        MARK_BAD;
    }
}


_near uint8 read_triplicate(const huge_uint8 *src, uint8 *dst, uint8 len); /* 430069: 0x021EC */
_near uint8 ident_match(const uint8 *id, uint8 n, uint16 mask); /* 430069: 0x02270 */

/* ---- identification copies: boot_compat_check reads the three identifications (each stored three times,
 * read_triplicate takes a copy two of the three agree on) into RAM that the flash routines otherwise use
 * (ram_exec) */
struct ident_copies {
    uint8 boot[16];                     /* boot software number (8 bytes used) */
    uint8 prog[16];                     /* program identification (12 bytes used) */
    uint8 cal[16];                      /* calibration identification */
};
extern struct ident_copies ident_copy;  /* 430069: 0xF980; shares ram_exec */
#define IDENT_LEN_BOOT  8
#define IDENT_LEN_PROG  12
#define IDENT_LEN_CAL   16
#define IDENT_COPIES    3

/* copy len bytes of a field stored IDENT_COPIES times in a row at src to dst, from the first two copies
 * that agree (1 and 2, else 1 and 3, else 2 and 3); 1 when two agreed, 0 if not */
_near uint8 read_triplicate(const huge_uint8 *src, uint8 *dst, uint8 len) /* 430069: 0x021EC; name inferred */
{
    uint8 i;
    uint8 pair;                         /* 1: copies 1/2, 2: 1/3, 3: 2/3 */
    uint8 found;
    uint8 dist;                         /* distance to the copy compared with */

    found = 0;
    pair = 1;
    dist = len;
    i = 0;
    while (pair < IDENT_COPIES + 1 && found != 1) {
        if (*src == src[dist]) {
            *dst = *src;
            dst++;
            src++;
            i++;
            if (i == len)
                found = 1;
        } else {
            pair++;
            dst -= i;
            src -= i;
            if (pair == 2) {
                dist = len << 1;
            } else {
                src += len;
                dist = len;
            }
            i = 0;
        }
    }
    return found;
}

/* compare n bytes of an identification copy with the next copy (16 bytes on): only the bytes whose bit is set
 * in mask, from bit 15 down, have to agree; 1 when they do */
_near uint8 ident_match(const uint8 *id, uint8 n, uint16 mask) /* 430069: 0x02270; name inferred */
{
    uint8 ok;

    ok = 1;
    while (ok == 1 && n-- != 0) {
        if ((mask & 0x8000) && id[0] != id[16])
            ok = 0;
        mask <<= 1;
        id++;
    }
    return ok;
}

/* do the boot, program and calibration identifications fit together?  boot_mask and prog_mask select the
 * bytes compared (ident_match) */
_near uint8 boot_compat_check(uint16 boot_mask, uint16 prog_mask) /* 430069: 0x02126; name inferred */
{
    uint8 err;

    err = 0;
    if (read_triplicate((const huge_uint8 *)&boot_sw_number, ident_copy.boot, IDENT_LEN_BOOT) != 1)
        err = COMPAT_BOOT_IDENT_BAD;
    if ((uint32)prog_header.ident != PROG_NONE) {
        if (read_triplicate(prog_header.ident, ident_copy.prog, IDENT_LEN_PROG) != 1)
            err |= COMPAT_PROG_IDENT_BAD;
    } else {
        err |= COMPAT_PROG_IDENT_BAD;
    }
    if ((uint32)prog_header.cal_ident != PROG_NONE) {
        if (read_triplicate(prog_header.cal_ident, ident_copy.cal, IDENT_LEN_CAL) != 1)
            err |= COMPAT_CAL_IDENT_BAD;
    } else {
        err |= COMPAT_CAL_IDENT_BAD;
    }
    if ((err & (COMPAT_BOOT_IDENT_BAD | COMPAT_PROG_IDENT_BAD)) == 0) {
        if (ident_match(ident_copy.boot, IDENT_LEN_BOOT, boot_mask) != 1)
            err |= COMPAT_BOOT_PROG;
    }
    if ((err & (COMPAT_PROG_IDENT_BAD | COMPAT_CAL_IDENT_BAD)) == 0) {
        if (ident_match(ident_copy.prog, IDENT_LEN_PROG, prog_mask) != 1)
            err |= COMPAT_PROG_CAL;
    }
    if (err == 0)
        err = COMPAT_OK;
    return err;
}

/* ---- the boot loop */
extern volatile far_uint16 flash_word0;     /* 430069: 0x80000; flash address 0 through the mirror, written with BOOT_LOW_SUPPLY_MARK while the supply is too low (meaning not known) */
#define BOOT_LOW_SUPPLY_MARK 0x58
extern bit P6_FFCC_6;
#define P6_6        P6_FFCC_6           /* port 6 pin 6: set while the supply is too low (name inferred) */
extern volatile bit b_FF10_11;
#define IEN         b_FF10_11           /* PSW: global interrupt enable */
#define WDT_RELOAD_BOOT 0xEA01          /* watchdog period of the boot loop (name inferred) */
#define SUPPLY_LOW  0xC3                /* supply_adc below this: too low to run (name inferred) */

typedef void (*boot_fn)(void);
extern const boot_fn boot_services[16];     /* 430069: 0x00200; far entry points of the boot sector (boot_tables.c) */
#define BOOT_SVC_TIMEOUT 5                  /* entry called when boot_timeout runs out (name inferred) */

extern uint16 boot_tick_t1;             /* 430069: 0xF62C; T1 at the last boot tick (name inferred) */
extern uint16 boot_div_5ms;             /* 430069: 0xF624; boot ticks to the next 5 ms step (name inferred) */
extern uint16 boot_div_10ms;            /* 430069: 0xF626; 5 ms steps to the next supply check (name inferred) */
extern uint16 boot_div_100ms;           /* 430069: 0xF628; counted, nothing uses it (name inferred) */
extern uint16 boot_div_1s;              /* 430069: 0xF62A; 5 ms steps to the next session tick (name inferred) */
extern uint16 boot_flag_f62e;           /* 430069: 0xF62E; set to 1, nothing in the boot sector reads it (name inferred) */
extern uint16 boot_timeout;             /* 430069: 0xF630; session ticks before boot_services[BOOT_SVC_TIMEOUT] runs, 0 off (name inferred) */

_near void adc_supply_sample(void);     /* 430069: 0x02004 */
extern _far void ds2_request_done(void);    /* 430069: 0x01104 */
extern _far void diag_session_tick(void);   /* 430069: 0x013EC */
extern _far void asc0_transmit(void);       /* 430069: 0x01226 */
extern _far void asc0_receive(void);        /* 430069: 0x0116C */
extern _far void romchk_step(void);         /* 430069: 0x01460 */

/* the boot loop: time base, supply watch, watchdog, DS2 link and the ROM checks; it does not return
 * (a reset leaves it) */
_near void boot_main(void) /* 430069: 0x01EB8; name inferred */
{
    uint16 low_count;                   /* supply checks still allowed below SUPPLY_LOW */

    boot_prog_enabled = 1;
    IEN = 0;
    timer1_init();
    boot_tick_t1 = T1;
    boot_div_5ms = 5;
    boot_div_10ms = 2;
    boot_div_100ms = 0x15;
    boot_div_1s = 200;
    boot_flag_f62e = 1;
    supply_adc = 0xFFFF;
    supply_adc_count = SUPPLY_ADC_SAMPLES;
    ADCON = ADCON_ADST | ADC_CH_SUPPLY;
    ADST = 1;
    flash_status = 0;
    for (;;) {
        if ((uint16)(T1 - boot_tick_t1) > BOOT_TICK) {
            boot_tick_t1 += BOOT_TICK;
            ds2_rx_timer++;
            adc_supply_sample();
            boot_div_5ms--;
        }
        if (boot_div_5ms == 0) {
            boot_div_5ms = 5;
            boot_div_10ms--;
            if (boot_div_10ms == 0) {
                boot_div_10ms = 2;
                WDTCON = WDT_RELOAD_BOOT;
                _srvwdt();
                if (supply_adc < SUPPLY_LOW) {
                    if (low_count == 0) {
                        while (supply_adc < SUPPLY_LOW) {
                            WDTCON = WDT_RELOAD_BOOT;
                            _srvwdt();
                            P6_6 = 1;
                            flash_word0 = BOOT_LOW_SUPPLY_MARK;
                            adc_supply_sample();
                        }
                        _srst();
                    } else {
                        low_count--;
                    }
                } else {
                    low_count = 0;
                }
                ds2_request_done();
            }
            boot_div_100ms--;
            if (boot_div_100ms == 0)
                boot_div_100ms = 0x14;
            boot_div_1s--;
            if (boot_div_1s == 0) {
                diag_session_tick();
                boot_div_1s = 200;
                if (boot_timeout != 0) {
                    boot_timeout--;
                    if (boot_timeout == 0)
                        boot_services[BOOT_SVC_TIMEOUT]();
                }
            }
        }
        if (ds2_tx_active)
            asc0_transmit();
        else if (!ds2_rx_done)
            asc0_receive();
        romchk_step();
    }
}

/* an empty function after the boot loop; nothing calls it */
_near void boot_ret_pad(void) /* 430069: 0x01FF0; name inferred */
{
}

/* ---- check of a routine a tester loaded into RAM (service 0x53 sub-function 0xFC): a descriptor at 0xF980
 * gives the CRC, the flash range it covers and a tag that names this boot sector; the routine follows it */
#pragma c166cc rthelper 03046
extern _far uint32 read_far_long(const far_uint32 *p);  /* 430069: 0x03046 */
_far void crc16_update(const huge_uint8 *p, uint16 *crc); /* 430069: 0x01742 */
extern _far void ram_check_run(void);                   /* 430069: 0x0F994; the loaded routine (name inferred) */
#define RAM_CHECK_CRC       (*(const huge_uint16 *)0xF980L)     /* expected CRC-16 (name inferred) */
#define RAM_CHECK_START     ((const far_uint32 *)0xF984L)       /* first byte of the checked range */
#define RAM_CHECK_END       ((const far_uint32 *)0xF988L)       /* last byte */
#define RAM_CHECK_TAG       ((const huge_uint8 *)0xF98CL)       /* boot software number, then 'M' 'T' */
extern const far_uint16 ram_check_seed;                 /* 430069: 0x0F992; the 'M' 'T' word seeds the CRC (name inferred) */
#define BOOT_SW_NUMBER      ((const huge_uint8 *)0x3FE8L)       /* boot_sw_number, as the tag compare reads it */
#define RAM_CHECK_TAG_LEN   6

_far uint8 checksum_region(void) /* 430069: 0x0203E; name inferred */
{
    const huge_uint8 *p = RAM_CHECK_TAG;        /* the tag, then the checked range */
    const huge_uint8 *ref = BOOT_SW_NUMBER;
    uint16 w;                                   /* tag position, then the CRC */
    for (w = 0; w < RAM_CHECK_TAG_LEN; w++) {
        if (*ref != *p) return 2;
        ref++;
        p++;
    }
    if (*p == 'M' && p[1] == 'T') {
        w = ram_check_seed;
        for (p = (const huge_uint8 *)read_far_long(RAM_CHECK_START); p <= (const huge_uint8 *)read_far_long(RAM_CHECK_END); p++)
            crc16_update(p, &w);
        if (w == RAM_CHECK_CRC) {
            if (!boot_prog_enabled) prog_header.ram_check_hook();
            ram_check_run();
            return 0;
        } else {
            return 1;
        }
    } else {
        return 2;
    }
}
