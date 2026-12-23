/* loader_blocks.c - boot sector, serial loader module: the routines the loader copies to RAM and runs there
 * (boot_run_blocks, by routine number from the request telegram).  Each is loaded in the 0x08000 sector and
 * compiled for its run address LOADER_RAM (link/boot.ld `run=`); they reach the loader through the service table. */
#include "ms43.h"
#include "../generated/loader_blocks_data.h"

#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2
/* LOADER_RAM (0xE000): each routine starts with `#pragma c166cc run E000` */

extern uint8 ldr_rx[];                  /* 430069: 0xF600; request telegram, length byte first (name inferred) */
extern uint8 ldr_tx[];                  /* 430069: 0xF700; reply telegram, length byte first (name inferred) */
extern uint8 ldr_status;                /* 430069: 0xF702; reply status (name inferred) */
#define LDR_RX_LEN      ldr_rx[0]
#define LDR_TX_LEN      ldr_tx[0]
#define LDR_TX_DATA     (&ldr_tx[3])    /* reply data after length, status and routine number (name inferred) */
#define LDR_STATUS_LENGTH  0xB3         /* request length wrong for the routine (name inferred) */
#define LDR_STATUS_RANGE   0xB0         /* request parameter out of range (name inferred) */
#define LDR_STATUS_ALIGN   0xB7         /* odd address for a word access (name inferred) */
#define LDR_STATUS_SEQUENCE 0x90        /* the routine the request needs first has not run (name inferred) */

/* the loader service table (loader_services): jumps to the loader module routines */
extern uint16 svc_make_sfr_access(uint16 bitaddr, uint16 *code);    /* 430069: 0x08010 */
extern void svc_ssc_select(uint16 baud, uint16 con);                /* 430069: 0x08014 */
extern uint16 svc_ssc_transfer(uint16 tx);                          /* 430069: 0x08018 */
extern void svc_ssc_block(uint16 cmd, const uint8 *tx, uint8 *rx);  /* 430069: 0x0801C */

/* SSC device commands (name inferred) */
#define SSC_CMD_READ    0               /* read back the reply of the previous command (name inferred) */

#pragma c166cc run E000
/* routine 90: SSC command 4 to the device, its reply into the telegram */
void ldr_ssc_cmd4_exec(void) /* 430069: 0x09F68; name inferred */
{
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    svc_ssc_block(4, &ldr_rx[0], 0);
    svc_ssc_block(SSC_CMD_READ, &ldr_rx[0], LDR_TX_DATA);
    LDR_TX_LEN = 10;
}

#pragma c166cc run E000
/* routine 91: SSC command 1 to the device, its reply into the telegram */
void ldr_ssc_cmd1_exec(void) /* 430069: 0x09F9C; name inferred */
{
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    svc_ssc_block(1, &ldr_rx[0], 0);
    svc_ssc_block(SSC_CMD_READ, &ldr_rx[0], LDR_TX_DATA);
    LDR_TX_LEN = 10;
}

#pragma c166cc run E000
/* routine 92: SSC command 2 to the device, its reply into the telegram */
void ldr_ssc_cmd2_exec(void) /* 430069: 0x09FD0; name inferred */
{
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    svc_ssc_block(2, &ldr_rx[0], 0);
    svc_ssc_block(SSC_CMD_READ, &ldr_rx[0], LDR_TX_DATA);
    LDR_TX_LEN = 10;
}

union ldr_fd00_area {                   /* RAM at 0xFD00 (name inferred) */
    uint16 ssc_word;                    /* last word written to the SSC device */
    uint8 buf[0x100];                   /* routine 117: the area its request names, to program by command 0x76 */
};
extern union ldr_fd00_area ldr_fd00;    /* 430069: 0xFD00 (name inferred) */
#define ssc_device_word ldr_fd00.ssc_word
#define ldr_fl_buf      ldr_fd00.buf

#pragma c166cc run E000
/* routine 93: SSC command 3 with the request bytes 3..9, its reply into the telegram; keeps request bytes 3, 4 */
void ldr_ssc_cmd3_exec(void) /* 430069: 0x0A004; name inferred */
{
    if ((uint16)LDR_RX_LEN != 10) {      /* compared as a word in this routine */
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    svc_ssc_block(3, &ldr_rx[3], 0);
    svc_ssc_block(SSC_CMD_READ, &ldr_rx[3], LDR_TX_DATA);
    LDR_TX_LEN = 10;
    ssc_device_word = ldr_rx[3] | (ldr_rx[4] << 8);
}



extern uint8 ldr_rx_addr_hi;            /* 430069: 0xF603; request byte 3: high byte of the device address (name inferred) */
struct ldr_ssc_buffer {                 /* SSC block reply buffer; also a scratch word and data area (name inferred) */
    uint16 word;                        /* +0: CRC accumulator (routine 75) or a saved RAM word (routine 120) */
    uint8 data[0x96];                   /* +2: shadow of the first 0x96 LOADER_RAM bytes (routine 120) */
};
struct ldr_pin_stub {                   /* code svc_make_sfr_access builds to reach one port pin (name inferred) */
    uint16 read[4];                     /* +0x00: returns the pin level */
    uint16 write[5];                    /* +0x08: sets the pin level from the parameter */
    uint16 dir_read[4];                 /* +0x12: returns the pin direction */
    uint16 dir_write[5];                /* +0x1A: sets the pin direction from the parameter */
};
typedef uint16 (*ldr_pin_get)(void);
typedef void (*ldr_pin_set)(uint16 level);
struct ldr_pwm_area {                   /* routine 32: pulse output on one pin (name inferred) */
    uint16 high;                        /* +0x00: high time, request bytes 6, 7 */
    uint16 low;                         /* +0x02: low time, request bytes 4, 5 */
    struct ldr_pin_stub pin;            /* +0x04: access code for the output pin */
    uint16 saved_dir;                   /* +0x28: pin direction before the routine */
    uint16 saved_level;                 /* +0x2A: pin level before the routine */
    volatile uint16 *volatile ctl;      /* +0x2C: control register that stops the output (ldr_hook reads it) */
    volatile uint16 mask;               /* +0x2E: mask that stops it */
};
union ldr_crc16 {                       /* routine 75: the running CRC, and its two bytes */
    uint16 w;
    uint8 b[2];
};
struct ldr_pw_area {                    /* routine 60: the pulse-coded word being received (name inferred) */
    uint16 word;                        /* the last word received */
    uint16 edge;                        /* capture time of the edge that started the current bit */
};
struct ldr_blk6_area {                  /* routine 6: T1/CC13 pin-toggle state (name inferred) */
    struct ldr_pin_stub pin;            /* +0x00: 0xF900..0xF923 */
    uint16 saved_dir;                   /* +0x24: 0xF924 */
    uint16 saved_level;                 /* +0x26: 0xF926 */
    uint16 level;                       /* +0x28: 0xF928 */
    uint8 cur;                          /* +0x2A: 0xF92A */
    uint8 xor_val;                      /* +0x2B: 0xF92B */
};
struct ldr_blk79_area {                 /* routine 79: 5 pin stubs + 8-byte SSC buffer (name inferred) */
    struct ldr_pin_stub pins[5];        /* +0x00: 0xF900..0xF9B3 */
    uint16 buf_word;                    /* +0xB4: 0xF9B4 */
    uint8 buf_pad[6];                   /* +0xB6..0xBB */
};
struct ldr_blk77_area {                 /* routine 77: SSC + CC13 pin-toggle state (name inferred) */
    uint8 pos;                          /* +0x00: 0xF900 */
    uint8 mask;                         /* +0x01: 0xF901 */
    uint8 cur_val;                      /* +0x02: 0xF902 */
    uint8 saved_val;                    /* +0x03: 0xF903 */
    uint16 saved_p0;                    /* +0x04: 0xF904 */
    uint16 saved_p1;                    /* +0x06: 0xF906 */
    uint8 cur_dt;                       /* +0x08: 0xF908 */
    uint8 xor_dt;                       /* +0x09: 0xF909 */
};
union ldr_ram_area {                    /* scratch RAM the loader routines share (name inferred) */
    struct ldr_ssc_buffer ssc;
    struct ldr_pwm_area pwm;
    union ldr_crc16 crc;                /* routine 75 */
    struct ldr_pw_area pw;              /* routine 60 */
    struct ldr_blk6_area blk6;          /* routine 6 */
    struct ldr_blk79_area blk79;        /* routine 79 */
    struct ldr_blk77_area blk77;        /* routine 77 */
    struct ldr_blk36_area {             /* routine 36 (0xF900..0xF9AA) */
        struct ldr_dump_entry *first;   /* +0x00: 0xF900 */
        struct ldr_dump_entry *cur;     /* +0x02: 0xF902 */
        struct ldr_dump_entry *last;    /* +0x04: 0xF904 */
        struct ldr_pin_stub pin;        /* +0x06: 0xF906 */
        uint8 seen[0x80];               /* +0x2A: 0xF92A */
        uint8 phase;                    /* +0xAA: 0xF9AA */
    } blk36;
    struct ldr_pin_stub pin0;           /* pin stub 0 at 0xF900 */
    uint8 page[0x40];                   /* routine 122 */
};
extern union ldr_ram_area ldr_area;     /* 430069: 0xF900 (name inferred) */
#define ldr_ssc_buf     ldr_area.ssc
#define ldr_crc         ldr_area.crc
struct ldr_ram_range {                  /* a RAM range routine 76 tests (name inferred) */
    uint32 start;
    uint32 end;                         /* first address after the range */
};
struct ldr_ram_result {                 /* routine 76: result of one range (name inferred) */
    uint16 status;                      /* +0x00: LDR_RAM_OK / LDR_RAM_DATA / LDR_RAM_ADDR */
    uint32 at;                          /* +0x02: cell under test */
    uint32 other;                       /* +0x06: cell of the address line test */
    uint16 expect;                      /* +0x0A: data bit pattern, or the value read at other with the cell inverted */
    uint16 got;                         /* +0x0C: value read back */
};
struct ldr_ram_test_area {
    struct ldr_ram_result res[3];
    const struct ldr_ram_range *range;  /* +0x2A: range under test */
};
union ldr_work_area {                   /* scratch RAM after ldr_area (name inferred) */
    struct ldr_ram_test_area ram;       /* routine 76 */
    uint8 code[0x22];                   /* routine 121 runs its restore code (ldr_ram_restore) here */
    uint16 word;                        /* one-word buffer of the device test */
    uint16 cap[7];                      /* routine 83: edge control words, then the captured T5 values */
};
extern union ldr_work_area ldr_work;    /* 430069: 0xF9C0 (name inferred) */
#define ldr_reloc       ldr_work.code
#define ldr_ssc_word    ldr_work.word
#define ldr_cap_buf     ldr_work.cap
#define LDR_SSC_BYTES   ((uint8 *)&ldr_ssc_buf)
extern volatile bit PSW_FF10_1;
#define PSW_C           PSW_FF10_1      /* carry of the operation before it */
#define SSC_CMD_READ_DATA   5           /* read device memory at the 16-bit address in the request (name inferred) */
#define LDR_TX_MAX      0xFC            /* reply data bytes that fit the telegram (name inferred) */

#pragma c166cc run E000
/* routine 94: read n (request bytes 5, 6) bytes of the SSC device from the address in request bytes 3, 4, seven
 * at a time */
void ldr_ssc_mem_read(void) /* 430069: 0x0A04A; name inferred */
{
    uint16 k, n;
    uint8 *dst;
    if (LDR_RX_LEN != 7) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    n = (ldr_rx[5] << 8) | ldr_rx[6];
    if (n == 0) return;
    if (n > LDR_TX_MAX) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    dst = LDR_TX_DATA;
    svc_ssc_block(SSC_CMD_READ_DATA, &ldr_rx[3], 0);
    do {
        _srvwdt();
        ldr_rx[4] += 7;
        if (PSW_C) ldr_rx_addr_hi++;
        svc_ssc_block(SSC_CMD_READ_DATA, &ldr_rx[3], LDR_SSC_BYTES);
        k = n;
        if (k > 7) k = 7;
        {
            uint8 *d = dst;
            const uint8 *s = LDR_SSC_BYTES;
            uint16 c = k;
            while (c--) *d++ = *s++;
        }
        dst += k;
        LDR_TX_LEN += k;
        n -= k;
    } while (n);
}

/* ---- routine 2 */
struct ldr_part_text {                  /* the 12 characters of a part number (name inferred) */
    char c[12];
};
void ldr_part_number_read(void);
extern const char ldr_part_number[13];

#pragma c166cc run E000
/* routine 2: the software part number */
void ldr_part_number_read(void) /* 430069: 0x0866C; name inferred */
{
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    *(struct ldr_part_text *)&ldr_tx[3] = *(const struct ldr_part_text *)ldr_part_number;
    LDR_TX_LEN = 15;
}

/* in routine 2's RAM image, after its code */
const char ldr_part_number[13] = GEN_ldr_part_number;    /* 430069: 0x0869A (name inferred) */

/* ---- port registers (routines 68 and 70) */
extern volatile uint8 P0L_FF00, P0H_FF02, P1L_FF04, P1H_FF06, P2H_FFC1, P3H_FFC5, ZEROS_FF1C, P5_FFA2, P5H_FFA3;
extern volatile uint16 P2_FFC0, P3_FFC4, P4_FFC8, P6_FFCC, P7_FFD0, P8_FFD4;   /* word ports, read here by their low byte */
#define PORT_LO(p)      ((volatile uint8 *)&(p))
void ldr_pin_list_read(void);
extern const uint8 ldr_pin_list[17];
extern volatile uint8 *const ldr_port_bytes[16];

#pragma c166cc run E000
/* routine 68: the pins of ldr_pin_list as a bit string (LSB first), one reply byte per 8 pins */
void ldr_pin_list_read(void) /* 430069: 0x08F5C; name inferred */
{
    uint16 mask;
    const uint8 *pin;
    uint8 *out;
    uint16 n;
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    pin = ldr_pin_list;
    out = &ldr_tx[3];
    mask = 1;
    do {
        n = *pin++;
        if ((uint8)(_rol(0x0101, n) & *ldr_port_bytes[n >> 3]))
            *out |= mask;
        mask <<= 1;
        if (mask == 0x100) {
            mask = 1;
            out++;
            LDR_TX_LEN++;
        }
    } while (*pin);
}

/* in routine 68's RAM image, after its code: pin numbers (port byte * 8 + bit), 0-terminated */
const uint8 ldr_pin_list[17] = GEN_ldr_pin_list;  /* 430069: 0x08FAE (name inferred) */
/* the port data bytes by pin number / 8 */
volatile uint8 *const ldr_port_bytes[16] = {         /* 430069: 0x08FC0 (name inferred) */
    &P0L_FF00, &P0H_FF02, &P1L_FF04, &P1H_FF06, PORT_LO(P2_FFC0), &P2H_FFC1, PORT_LO(P3_FFC4), &P3H_FFC5,
    PORT_LO(P4_FFC8), &ZEROS_FF1C, &P5_FFA2, &P5H_FFA3, PORT_LO(P6_FFCC), &ZEROS_FF1C, PORT_LO(P7_FFD0), PORT_LO(P8_FFD4),
};

/* ---- routine 70 */
struct ldr_port {                       /* the two bytes of a port, read high byte first (name inferred) */
    volatile uint8 *lo;
    volatile uint8 *hi;                 /* ZEROS for an 8-bit port */
};
void ldr_port_bytes_read(void);
extern const struct ldr_port ldr_ports[8];
#define LDR_PORTS       8

#pragma c166cc run E000
/* routine 70: the two bytes of port n (request byte 3, high nibble), high byte first */
void ldr_port_bytes_read(void) /* 430069: 0x08FE0; name inferred */
{
    uint16 n;
    if (LDR_RX_LEN != 4) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    n = ldr_rx[3];
    n >>= 4;
    if (n > LDR_PORTS - 1) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    LDR_TX_LEN = 5;
    ldr_tx[3] = *ldr_ports[n].hi;
    ldr_tx[4] = *ldr_ports[n].lo;
}

/* in routine 70's RAM image, after its code */
const struct ldr_port ldr_ports[8] = {  /* 430069: 0x09026 (name inferred) */
    {&P0L_FF00, &P0H_FF02}, {&P1L_FF04, &P1H_FF06}, {PORT_LO(P2_FFC0), &P2H_FFC1}, {PORT_LO(P3_FFC4), &P3H_FFC5},
    {PORT_LO(P4_FFC8), &ZEROS_FF1C}, {&P5_FFA2, &P5H_FFA3}, {PORT_LO(P6_FFCC), &ZEROS_FF1C}, {PORT_LO(P7_FFD0), PORT_LO(P8_FFD4)},
};

/* ---- routine 75: CRC-16 (polynomial 0xA001, reflected) of memory areas */
extern uint16 ldr_crc_tab[256];         /* 430069: 0xE1A6; byte table, in RAM after routine 75's image (name inferred) */
extern const uint16 ldr_crc_basis[8];
void ldr_mem_crc16_calc(void);
uint16 ldr_crc_areas(huge_uint16 *q);
void ldr_crc_bytes(huge_uint8 *p, huge_uint8 *last);
huge_uint8 *ldr_crc_rx_addr(const uint8 *p);
huge_uint8 *ldr_crc_mem_addr(huge_uint16 *q);
huge_uint8 *ldr_crc_addr(uint16 off, uint16 seg);

#pragma c166cc run E000
/* routine 75: build the CRC byte table, then for each 6-byte group of the request (the address of a word holding the
 * expected CRC, the address of an area list) compare the CRC of the listed areas; reply byte 3 holds a bit for each
 * group that differs */
void ldr_mem_crc16_calc(void) /* 430069: 0x09160; name inferred */
{
    sint16 i;
    uint16 w;                           /* the table entry being built, then the reply bit of the group */
    uint16 m;
    const uint16 *b;
    i = 0;
    do {
        m = i;
        b = ldr_crc_basis;
        w = 0;
        do {
            if (1 & m)
                w ^= *b;
            b++;
        } while (m >>= 1);
        ldr_crc_tab[i] = w;
    } while (i++ < 0xFF);
    i = 3;
    w = 1;
    while (i <= LDR_RX_LEN - 6) {
        if ((uint8)((ldr_rx[i + 2] | ldr_rx[i + 5]) & 1)) {
            ldr_status = LDR_STATUS_ALIGN;
            return;
        }
        ldr_crc.w = *(huge_uint16 *)ldr_crc_rx_addr(ldr_rx + i);
        if (ldr_crc_areas((huge_uint16 *)ldr_crc_rx_addr(&ldr_rx[3] + i)) != 0)
            ldr_tx[3] |= w;
        i += 6;
        w <<= 1;
    }
    if (i != LDR_RX_LEN) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    LDR_TX_LEN = 4;
}

/* an area list: the expected CRC, the number of areas, then the first and last address of each; the CRC continues
 * over the areas, the result is 0 when it ends on the expected value */
uint16 ldr_crc_areas(huge_uint16 *q) /* 430069: 0x0920C; name inferred */
{
    sint16 n;
    uint16 expect;
    expect = *q++;
    n = *q++;
    do {
        ldr_crc_bytes(ldr_crc_mem_addr(q), ldr_crc_mem_addr(q + 2));
        q += 4;
    } while (n-- > 1);
    return ldr_crc.w - expect;
}

/* continue the CRC over the bytes from p to last */
void ldr_crc_bytes(huge_uint8 *p, huge_uint8 *last) /* 430069: 0x09266; name inferred */
{
    do {
        _srvwdt();
        ldr_crc.w = ldr_crc_tab[(uint8)(*p ^ ldr_crc.b[0])] ^ ldr_crc.b[1];
        p++;
    } while (p <= last);
}

/* a 24-bit address in three request bytes: segment, offset high, offset low */
huge_uint8 *ldr_crc_rx_addr(const uint8 *p) /* 430069: 0x09294; name inferred */
{
    return ldr_crc_addr((uint16)p[1] << 8 | p[2], p[0]);
}

/* a 24-bit address in two memory words: offset, segment */
huge_uint8 *ldr_crc_mem_addr(huge_uint16 *q) /* 430069: 0x092B4; name inferred */
{
    return ldr_crc_addr(q[0], q[1]);
}

/* segments above 4, and segment 0 outside 0x8000-0x8FFF, are read through the flash mirror (segment | 8) */
huge_uint8 *ldr_crc_addr(uint16 off, uint16 seg) /* 430069: 0x092D6; name inferred */
{
    if (seg > 4 || (seg == 0 && (uint16)(off - 0x8000) >= 0x1000)) {
        seg &= 7;
        seg |= 8;
    }
    return _mkhp(off, seg);
}

/* in routine 75's RAM image, after its code: the CRC of each single bit */
const uint16 ldr_crc_basis[8] = {       /* 430069: 0x092F6; name inferred */
    GEN_ldr_crc_basis
};

/* ---- SSC device (routines 76, 102 and 104 to 106) */
extern volatile bit SSCCON_FFB2_10;     /* SSCPE: SSC phase error */
extern volatile uint16 SSCRB_F0B2;
extern volatile bit CCM6_FF26_7;
extern volatile bit P3_FFC4_8;
extern volatile uint16 T5_FE46;
#define SSC_DEV_SELECT  0x0017, 0xCF3C  /* svc_ssc_select arguments for a device command (name inferred) */
#define SSC_CMD_EWEN    0x1300          /* device command: write enable (name inferred) */
#define SSC_CMD_WRITE   0x1400          /* device command: write the word at an address (name inferred) */
#define SSC_CMD_RDWORD  0x1800          /* device command: read the word at an address (name inferred) */
#define LDR_STATUS_BUSY 0xF0            /* the device did not finish a write (name inferred) */
#define LDR_STATUS_VERIFY 0xF3          /* a written word reads back different (name inferred) */
#define LDR_STATUS_SSC  0xF2            /* the SSC reported an error (name inferred) */
#define SSC_DEV_WORDS   0x0400          /* device size in words (name inferred) */
#define SSC_CMD_WRAL_AT 0xFD00          /* address that turns the write command into "write all" (name inferred) */
#define SSC_CMD_ERAL_AT 0xFE00          /* address that turns the write command into "erase all" (name inferred) */
extern volatile uint16 DPP0_FE00;

/* ---- routine 76: test RAM ranges and the SSC devices */
#define LDR_RAM_OK      0               /* the cell and the address lines from it passed (name inferred) */
#define LDR_RAM_DATA    1               /* a data bit of the cell failed (name inferred) */
#define LDR_RAM_ADDR    2               /* writing the cell changed another cell (name inferred) */
#define LDR_DEV_SYNC    0x5A            /* byte the SSC devices echo (name inferred) */
#define LDR_DEV_WORD    0x12            /* SSC device word the test writes and restores (name inferred) */
extern volatile uint16 CP_FE10;
extern volatile bit PSW_FF10_11, CCM6_FF26_3, CCM6_FF26_4;
#define IEN             PSW_FF10_11     /* global interrupt enable */
struct ldr_reg_bank {                   /* a register bank R0-R15, copied as bytes */
    uint8 b[0x20];
};
extern struct ldr_reg_bank ldr_bank_test;   /* 430069: 0xFA00; register bank while the RAM under the boot bank is tested (name inferred) */
extern struct ldr_reg_bank ldr_bank_boot;   /* 430069: 0xFC00; register bank of the boot code (name inferred) */
#if SW_VERSION == 430037
/* 430037 moves the program's byte at this address; the boot code's register bank stays */
extern struct ldr_reg_bank i37_FC00;
#define LDR_BANK_BOOT   i37_FC00
#else
#define LDR_BANK_BOOT   ldr_bank_boot
#endif
typedef void (*ldr_ram_cell_fn)(volatile huge_uint16 *p, struct ldr_ram_result *res);
extern struct ldr_ram_range ldr_ram_ranges[3];
void ldr_ram_and_ssc_test(void);
void ldr_ram_test_all(void);
void ldr_ram_test(const struct ldr_ram_range *range, struct ldr_ram_result *res);
void ldr_ram_cell_a(volatile huge_uint16 *p, struct ldr_ram_result *res);
void ldr_ram_cell_b(volatile huge_uint16 *p, struct ldr_ram_result *res);
void ldr_dev1_test(void);
void ldr_dev2_test(void);
void ldr_dev3_test(void);
uint16 ldr_dev3_read(void);
void ldr_dev3_write(uint16 v);

#pragma c166cc run E000
/* routine 76: test the internal RAM, the low external RAM and the external RAM at 0x300000 (its size in KB in
 * request byte 3 when given), then three SSC devices; reply byte 3 holds a failure bit for each */
void ldr_ram_and_ssc_test(void) /* 430069: 0x09306; name inferred */
{
    if (LDR_RX_LEN == 4) {
        ldr_ram_ranges[2].end = ((uint32)ldr_rx_addr_hi << 10) + 0x300000;
    } else if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    LDR_TX_LEN = 4;
    ldr_ram_test_all();
    ldr_dev1_test();
    ldr_dev2_test();
    ldr_dev3_test();
}

/* test each range that is not empty; bits 0-2 of reply byte 3 flag the failed ones */
void ldr_ram_test_all(void) /* 430069: 0x09358; name inferred */
{
    struct ldr_ram_range *r;
    struct ldr_ram_result *res;
    uint16 bit;
    r = ldr_ram_ranges;
    res = ldr_work.ram.res;
    bit = 1;
    do {
        if (r->end != r->start) {
            ldr_ram_test(r, res);
            if (res->status)
                ldr_tx[3] |= bit;
        }
        r++;
        res++;
        bit <<= 1;
    } while (r < ldr_ram_ranges + 3);
}

/* test every word of the range with interrupts off; the cell test runs from one of two copies, and the register
 * bank moves while its own RAM is tested */
void ldr_ram_test(const struct ldr_ram_range *range, struct ldr_ram_result *res) /* 430069: 0x093A4; name inferred */
{
    uint32 a;
    uint16 cell;
    IEN = 0;
    ldr_work.ram.range = range;
    cell = (uint16)ldr_ram_cell_b;
    a = range->start;
    do {
        _srvwdt();
        if ((uint16)(a >> 16) == 0) {
            if ((uint16)a == CP_FE10) {
                ldr_bank_test = *(struct ldr_reg_bank *)CP_FE10;
                CP_FE10 = (uint16)&ldr_bank_test;
                _nop();
            }
            if ((uint16)a == cell)
                cell = (uint16)ldr_ram_cell_a;
        }
        ((ldr_ram_cell_fn)cell)((volatile huge_uint16 *)a, res);
        a += 2;
    } while (range->end > a && res->status == LDR_RAM_OK);
    CP_FE10 = (uint16)&LDR_BANK_BOOT;
    _nop();
    IEN = 1;
}

/* walk a one through the cell, then check the address lines: invert the cell and read the cells at the doubling
 * distances below it in the range (skipping the register bank) */
void ldr_ram_cell_a(volatile huge_uint16 *p, struct ldr_ram_result *res) /* 430069: 0x09432; name inferred */
{
    uint16 pat;
    uint32 q;
    uint16 got;
    uint16 saved;
    saved = *p;
    pat = 1;
    do {
        *p = pat;
        got = 0;
        got = *p;
        if (got == pat)
            got = *p;
    } while (got == pat && (pat <<= 1) != 0);
    *p = saved;
    res->status = LDR_RAM_DATA;
    if (pat == 0) {
        q = (uint32)p - 1;
        do {
            q = (q << 1) - (uint32)p;
            if (PSW_C || ldr_work.ram.range->start > q) {
                res->status = LDR_RAM_OK;
                return;
            }
            if ((uint16)(q >> 16) != 0 || (uint16)q - CP_FE10 >= 0x20) {
                *p = ~saved;
                pat = *(volatile huge_uint16 *)q;
                *p = saved;
                got = *(volatile huge_uint16 *)q;
            }
        } while (got == pat);
        res->status = LDR_RAM_ADDR;
    }
    res->at = (uint32)p;
    res->other = q;
    res->expect = pat;
    res->got = got;
}

/* a second copy of ldr_ram_cell_a, used while the first one is tested */
void ldr_ram_cell_b(volatile huge_uint16 *p, struct ldr_ram_result *res) /* 430069: 0x094E8; name inferred */
{
    uint16 pat;
    uint32 q;
    uint16 got;
    uint16 saved;
    saved = *p;
    pat = 1;
    do {
        *p = pat;
        got = 0;
        got = *p;
        if (got == pat)
            got = *p;
    } while (got == pat && (pat <<= 1) != 0);
    *p = saved;
    res->status = LDR_RAM_DATA;
    if (pat == 0) {
        q = (uint32)p - 1;
        do {
            q = (q << 1) - (uint32)p;
            if (PSW_C || ldr_work.ram.range->start > q) {
                res->status = LDR_RAM_OK;
                return;
            }
            if ((uint16)(q >> 16) != 0 || (uint16)q - CP_FE10 >= 0x20) {
                *p = ~saved;
                pat = *(volatile huge_uint16 *)q;
                *p = saved;
                got = *(volatile huge_uint16 *)q;
            }
        } while (got == pat);
        res->status = LDR_RAM_ADDR;
    }
    res->at = (uint32)p;
    res->other = q;
    res->expect = pat;
    res->got = got;
}

/* SSC device on CC19: send the sync byte and four zero words; reply bit 7 when it does not echo */
void ldr_dev1_test(void) /* 430069: 0x0959E; name inferred */
{
    sint16 i;
    svc_ssc_select(0x0017, 0xCF07);
    CCM6_FF26_3 = 0;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(LDR_DEV_SYNC);
    i = 0;
    do {
        svc_ssc_transfer(0);
    } while (i++ < 3);
    CCM6_FF26_3 = 1;
    ldr_adc_mux = CCM6_FF26;
    if (SSCCON_FFB2_10 || (uint8)SSCRB_F0B2 != LDR_DEV_SYNC)
        ldr_tx[3] |= 0x80;
}

/* SSC device on CC20: send the sync byte and the complements of the echo twice; reply bit 5 on an error */
void ldr_dev2_test(void) /* 430069: 0x095E6; name inferred */
{
    svc_ssc_select(0x0017, 0xCF17);
    CCM6_FF26_4 = 0;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(LDR_DEV_SYNC);
    svc_ssc_transfer(~SSCRB_F0B2);
    svc_ssc_transfer(~SSCRB_F0B2);
    CCM6_FF26_4 = 1;
    ldr_adc_mux = CCM6_FF26;
    if (SSCCON_FFB2_10 || SSCCON_FFB2_9 || (uint8)SSCRB_F0B2 != LDR_DEV_SYNC)
        ldr_tx[3] |= 0x20;
}

/* SSC EEPROM: write 0x55AA to one word and read it back, then restore the word; reply bit 4 on a failure */
void ldr_dev3_test(void) /* 430069: 0x09636; name inferred */
{
    uint16 saved;
    svc_ssc_select(SSC_DEV_SELECT);
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(SSC_CMD_EWEN);
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
    saved = ldr_dev3_read();
    ldr_dev3_write(0x55AA);
    if (ldr_dev3_read() != 0x55AA || SSCCON_FFB2_10)
        ldr_tx[3] |= 0x10;
    ldr_dev3_write(saved);
}

/* the test word of the SSC EEPROM */
uint16 ldr_dev3_read(void) /* 430069: 0x09686; name inferred */
{
    svc_ssc_select(SSC_DEV_SELECT);
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(SSC_CMD_RDWORD | LDR_DEV_WORD);
    svc_ssc_select(0x0017, 0xCF1F);
    svc_ssc_transfer(0);
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
    return SSCRB_F0B2;
}

/* write the test word of the SSC EEPROM and wait for the write; reply bit 4 when it does not finish */
void ldr_dev3_write(uint16 v) /* 430069: 0x096BE; name inferred */
{
    svc_ssc_select(SSC_DEV_SELECT);
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(SSC_CMD_WRITE + LDR_DEV_WORD);
    svc_ssc_select(0x0017, 0xCF3F);
    svc_ssc_transfer(v);
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
    T5_FE46 = 0;
    _nop();
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    do {
        _srvwdt();
    } while (!P3_FFC4_8 && T5_FE46 < 100);
    if (!P3_FFC4_8)
        ldr_tx[3] |= 0x10;
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
}

/* in routine 76's RAM image, after its code; the main routine sets the end of the last range */
struct ldr_ram_range ldr_ram_ranges[3] = {      /* 430069: 0x09726; name inferred */
    {0xF600, 0xFE00}, {0xE000, 0xE800}, {0x300000, 0x302000}
};

/* ---- the address list for the SSC device dump (routines 35 and 36; names inferred) */
struct ldr_dump_entry {                 /* 4 bytes */
    uint8 page;                         /* request byte 0 */
    uint8 pad;
    uint8 addr_hi;                      /* request byte 1 */
    uint8 addr_lo;                      /* request byte 2 */
};
extern uint16 ldr_dump_valid;           /* 430069: 0xE6AC; LDR_DUMP_VALID once routine 35 accepted the list (name inferred) */
extern uint16 ldr_dump_count;           /* 430069: 0xE6AE; entries in the list (name inferred) */
extern struct ldr_dump_entry ldr_dump_list[];   /* 430069: 0xE6B0 (name inferred) */
#define LDR_DUMP_VALID  0x55AA

union ldr_f800_area {                   /* RAM at 0xF800 (name inferred) */
    void *hook;                         /* run once by the loader after the reply */
    uint8 code[0x200];                  /* routine 117: code that command 0x78 loads and command 0x79 runs */
    uint16 crc_tab[256];                /* routine 117: the CRC byte table */
};
extern union ldr_f800_area ldr_f800;    /* 430069: 0xF800 (name inferred) */
#define ldr_hook        ldr_f800.hook
extern volatile uint16 T01CON_FF50, T0_FE50, CC0_FE80, T78CON_FF20, T7_F050, CC16_FE60;
extern volatile uint16 PWMCON0_FF30, PWMCON1_FF32, PT0_F030[], PP0_F038[], PW0_FE30[];
extern volatile uint16 T2CON_FF40, T3CON_FF42, T4CON_FF44, T2_FE40, T3_FE42, T4_FE44;
extern volatile bit T3CON_FF42_6;
extern volatile bit PSW_FF10_6;
#define PSW_USR0        PSW_FF10_6      /* general flag in PSW */
#define T3R             T3CON_FF42_6
struct capcom_ctl {                     /* timer control and compare mode registers of one CAPCOM unit */
    uint16 tcon;                        /* T01CON / T78CON */
    uint16 ccm[4];                      /* CCM0-3 / CCM4-7: 4 bits per channel */
};
struct capcom_timer {                   /* the unit's first timer */
    uint16 t;                           /* T0 / T7 */
    uint16 t_second;                    /* T1 / T8 */
    uint16 rel;                         /* T0REL / T7REL */
};
void ldr_pin_pulse_drive(void);
void ldr_pwm_stop(void);
void ldr_pwm_capcom(void);
void ldr_pwm_pwm(void);
void ldr_pwm_t3(void);

#pragma c166cc run E000
/* routine 32: drive the pin of SFR bit address request byte 3 with pulses of low time request bytes 4, 5 and high
 * time request bytes 6, 7 (big-endian) from the CAPCOM, PWM or T3 unit the pin belongs to; the loader stops them
 * after the reply through ldr_hook */
void ldr_pin_pulse_drive(void) /* 430069: 0x088C8; name inferred */
{
    uint16 pin;
    uint16 start;                       /* near code address of the routine that starts the output */
    const uint16 *s;
    if (LDR_RX_LEN != 8) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    pin = ldr_rx_addr_hi;
    svc_make_sfr_access(pin, ldr_area.pwm.pin.read);
    s = (const uint16 *)&ldr_rx[4];
    ldr_area.pwm.low = _rol(*s++, 8);
    ldr_area.pwm.high = _rol(*s, 8);
    start = 0;
    if ((0xF0 & pin) == 0x20 || (pin >= 0x74 && pin < 0x80))
        start = (uint16)ldr_pwm_capcom;
    if ((0xFC & pin) == 0x70)
        start = (uint16)ldr_pwm_pwm;
    if (pin == 0x33)
        start = (uint16)ldr_pwm_t3;
    if (start != 0 && (ldr_area.pwm.high | ldr_area.pwm.low) != 0) {
        ldr_area.pwm.saved_dir = ((ldr_pin_get)ldr_area.pwm.pin.dir_read)();
        ldr_area.pwm.saved_level = ((ldr_pin_get)ldr_area.pwm.pin.read)();
        if (ldr_area.pwm.high == 0) {
            ((ldr_pin_set)ldr_area.pwm.pin.write)(0);
        } else {
            ((ldr_pin_set)ldr_area.pwm.pin.write)(1);
            if (ldr_area.pwm.low != 0) {
                ((void (*)(void))start)();
                ldr_hook = (void *)ldr_pwm_stop;
            }
        }
        ((ldr_pin_set)ldr_area.pwm.pin.dir_write)(1);
    } else {
        ldr_status = LDR_STATUS_RANGE;
    }
}

/* stop the output and restore the pin */
void ldr_pwm_stop(void) /* 430069: 0x089A0; name inferred */
{
    *ldr_area.pwm.ctl &= ldr_area.pwm.mask;
    ((ldr_pin_set)ldr_area.pwm.pin.write)(ldr_area.pwm.saved_level);
    ((ldr_pin_set)ldr_area.pwm.pin.dir_write)(ldr_area.pwm.saved_dir);
}

/* CAPCOM pin: compare channel in double-register mode on T0 (CAPCOM1) or T7 (CAPCOM2) */
void ldr_pwm_capcom(void) /* 430069: 0x089C2; name inferred */
{
    uint16 ch;
    volatile struct capcom_ctl *ctl = (volatile struct capcom_ctl *)&T01CON_FF50;
    volatile struct capcom_timer *tmr = (volatile struct capcom_timer *)&T0_FE50;
    volatile uint16 *cc = &CC0_FE80;
    uint16 period;
    ch = ldr_rx_addr_hi & 0x1F;
    if (ch >= 0x10) {
        ctl = (volatile struct capcom_ctl *)&T78CON_FF20;
        tmr = (volatile struct capcom_timer *)&T7_F050;
        cc = &CC16_FE60;
        ch ^= 0x18;
    }
    cc += ch;
    ch <<= 2;
    ctl->tcon &= 0xFF00;
    ldr_area.pwm.ctl = &ctl->ccm[ch >> 4];
    ldr_area.pwm.mask = _rol(0xFFF0, ch);
    *ldr_area.pwm.ctl &= ldr_area.pwm.mask;
    period = ldr_area.pwm.high + ldr_area.pwm.low;
    if (PSW_C) {
        ldr_status = LDR_STATUS_RANGE;
    } else {
        tmr->rel = -period;
        tmr->t = ~ldr_area.pwm.high;
        *cc = -ldr_area.pwm.high;
        *ldr_area.pwm.ctl |= 7 << ch;
        ctl->tcon |= 0x41;
    }
}

/* PWM pin: channel request byte 3 & 3, in edge-aligned mode at fCPU or burst mode at fCPU/64 for long periods */
void ldr_pwm_pwm(void) /* 430069: 0x08A6C; name inferred */
{
    uint16 ch = ldr_rx_addr_hi & 3;
    uint16 period;
    uint16 high;
    uint16 mode;
    PWMCON0_FF30 &= _rol(0xFEEE, ch);
    high = ldr_area.pwm.high;
    period = ldr_area.pwm.low;
    period += high;
    PSW_USR0 = PSW_C;
    if (period < 0x1000 && !PSW_USR0) {
        mode = 1;
        high <<= 4;
        period <<= 4;
    } else {
        mode = 0x11;
        high >>= 2;
        period >>= 2;
        if (PSW_USR0)
            period += 0x4000;
    }
    mode <<= ch;
    PP0_F038[ch] = period - 1;
    PW0_FE30[ch] = high;
    PT0_F030[ch] = 0;
    PWMCON0_FF30 |= mode;
    PWMCON1_FF32 |= 1 << ch;
    ldr_area.pwm.ctl = &PWMCON1_FF32;
    ldr_area.pwm.mask = _rol(0xFFFE, ch);
}

/* P3.3: T3 toggles its output, reloaded from T2 (high time) and T4 (low time) */
void ldr_pwm_t3(void) /* 430069: 0x08AEC; name inferred */
{
    T3CON_FF42 = 0x0681;
    T2CON_FF40 = 0x0025;
    T4CON_FF44 = 0x0026;
    T2_FE40 = ldr_area.pwm.high - 1;
    T4_FE44 = ldr_area.pwm.low - 1;
    T3_FE42 = T2_FE40;
    T3R = 1;
    ldr_area.pwm.ctl = &T3CON_FF42;
    ldr_area.pwm.mask = 0;
}

extern volatile bit T01CON_FF50_6;
extern volatile bit SSCCON_FFB2_9;      /* SSCRE: SSC receive error */
#define T0R             T01CON_FF50_6
extern volatile bit PSW_FF10_0;
#define PSW_N           PSW_FF10_0      /* sign of the value moved or computed before it */
extern struct ldr_pin_stub ldr_wire_pins[3];    /* 430069: 0xE1B8; LOADER_RAM after routine 78: access code for its clock, data and enable pins (name inferred) */
extern const uint8 ldr_wire_weights[8];
void ldr_ssc_wire_exchange(void);
uint16 ldr_wire_xfer(uint16 v);
uint16 ldr_wire_reverse(uint16 v);
#define LDR_WIRE_ERR_ARG    0x80B0      /* bad bit position (request byte 3) (name inferred) */
#define LDR_WIRE_ERR_SSC    0x80F8      /* SSC error or wrong echo (name inferred) */
#define LDR_WIRE_SYNC       0x5A        /* first byte sent, echoed by the device (name inferred) */

extern void *ldr_cc13_hook;             /* 430069: 0xF802 (name inferred) */
extern volatile uint16 CC13_FE9A, CCM3_FF58, CC13IC_FF92;
extern volatile bit CC13IC_FF92_6;
extern volatile uint16 T6_FE48, CAPREL_FE4A;

/* ---- routine 77: SSC output toggle with 3-pin framing driven by CC13 (T1) */
extern volatile bit T0IC_FF9C_7;
#if SW_VERSION == 430037
/* 430037 moves the program's variable at 0xE268; LOADER_RAM after routine 77 stays */
extern struct ldr_pin_stub i37_E268[3];
#define ldr_77_pins i37_E268
#else
extern struct ldr_pin_stub ldr_77_pins[3]; /* 430069: 0xE268; LOADER_RAM after routine 77 (name inferred) */
#endif
extern const uint8 ldr_77_weights[8];
void ldr_ssc_cc13_framed_toggle(void);
void ldr_77_stop(void);
void ldr_77_isr(void);
sint16 ldr_77_xfer(uint16 v);

#pragma c166cc run E000
/* routine 77: exchange one byte with the SSC device and periodically toggle selected bits via CC13 */
void ldr_ssc_cc13_framed_toggle(void) /* 430069: 0x0973E; name inferred */
{
#pragma c166cc widprot
    sint16 bits;
    const uint8 *w;
    if (LDR_RX_LEN != 10) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (svc_make_sfr_access(ldr_rx[4] & 0x7F, ldr_77_pins[0].read) == 0 ||
        svc_make_sfr_access(ldr_rx[5] & 0x7F, ldr_77_pins[1].read) == 0 ||
        svc_make_sfr_access(ldr_rx[9], ldr_77_pins[2].read) == 0 ||
        ldr_rx[7] == 0 || ldr_rx[8] == 0) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    ldr_area.blk77.mask = 0;
    bits = ldr_rx[6];
    w = ldr_77_weights;
    do {
        if (1 & bits)
            ldr_area.blk77.mask |= *w;
        w++;
    } while (bits >>= 1);
    ldr_area.blk77.pos = ldr_rx[3];
    ldr_area.blk77.cur_dt = ldr_rx[8];
    ldr_area.blk77.xor_dt = ldr_area.blk77.cur_dt ^ ldr_rx[7];
    _bfld(T01CON_FF50, 0xFF, 0x40);
    ((ldr_pin_set)ldr_77_pins[2].write)(0);
    T0_FE50 = 0;
    while (T0_FE50 < 3)
        ;
    ((ldr_pin_set)ldr_77_pins[2].write)(1);
    T0_FE50 = 0;
    T0IC_FF9C_7 = 0;
    svc_ssc_select(0x17, 0xCF17);
    bits = ldr_77_xfer(0x0100);
    if (bits < 0) {
        ldr_status = bits;
        T0R = 0;
        return;
    }
    ldr_area.blk77.saved_val = bits;
    ldr_area.blk77.cur_val = ldr_area.blk77.saved_val | ldr_area.blk77.mask;
    ldr_77_xfer(ldr_area.blk77.cur_val);
    ldr_area.blk77.saved_p0 = ((ldr_pin_get)ldr_77_pins[0].read)();
    ldr_area.blk77.saved_p1 = ((ldr_pin_get)ldr_77_pins[1].read)();
    while (T0_FE50 < 0x1E)
        ;
    ((ldr_pin_set)ldr_77_pins[0].write)(ldr_rx[4] >> 7);
    ((ldr_pin_set)ldr_77_pins[1].write)(ldr_rx[5] >> 7);
    T0_FE50 = 0;
    T0IC_FF9C_7 = 0;
    ldr_cc13_hook = (void *)ldr_77_isr;
    T6_FE48 = CAPREL_FE4A;
    CC13_FE9A = ldr_area.blk77.cur_dt + T1_FE52;
    _bfld(CCM3_FF58, 0x00F0, 0x00C0);
    CC13IC_FF92 = 0x0048;
    ldr_hook = (void *)ldr_77_stop;
    LDR_TX_LEN = 4;
    ldr_tx[3] = 0xFF;
    bits = 0x80;
    w = &ldr_77_weights[7];
    do {
        if ((uint8)(*w & ldr_area.blk77.saved_val) != 0)
            ldr_tx[3] -= bits;
        w--;
    } while (bits >>= 1);
#pragma c166cc widprot off
}

/* restore the SSC device byte and the two framed pins when routine 77 stops */
void ldr_77_stop(void) /* 430069: 0x098CC; name inferred */
{
    CC13IC_FF92_6 = 0;
    ldr_77_xfer(ldr_area.blk77.saved_val);
    ((ldr_pin_set)ldr_77_pins[0].write)(ldr_area.blk77.saved_p0);
    ((ldr_pin_set)ldr_77_pins[1].write)(ldr_area.blk77.saved_p1);
    T0R = 0;
}

/* CC13 interrupt handler: flip the selected SSC bits and schedule the next toggle */
void ldr_77_isr(void) /* 430069: 0x098EE; name inferred */
{
    ldr_area.blk77.cur_val ^= ldr_area.blk77.mask;
    ldr_77_xfer(ldr_area.blk77.cur_val);
    ldr_area.blk77.cur_dt ^= ldr_area.blk77.xor_dt;
    CC13_FE9A += ldr_area.blk77.cur_dt;
}

/* exchange a byte with the SSC device at the bit position in ldr_area.blk77.pos */
sint16 ldr_77_xfer(uint16 v) /* 430069: 0x09910; name inferred */
{
    uint16 at;
    uint16 tx;
    sint16 n;
    at = ldr_area.blk77.pos;
    n = (sint16)at >> 4;
    if ((at &= 0x0F) == 0 || n < (sint16)at)
        return (sint16)LDR_WIRE_ERR_ARG;
    while (!T0IC_FF9C_7 && T0_FE50 < 0x96)
        ;
    ((ldr_pin_set)ldr_77_pins[2].write)(0);
    tx = LDR_WIRE_SYNC;
    do {
        svc_ssc_transfer(tx);
        tx = ~SSCRB_F0B2;
        if (--at == 0) {
            if (v != 0x0100)
                tx = v;
            {
                uint8 b = tx;
                v = b;
            }
        }
    } while (n-- >= 1);
    ((ldr_pin_set)ldr_77_pins[2].write)(1);
    T0_FE50 = 0;
    T0IC_FF9C_7 = 0;
    if (SSCCON_FFB2_10 || SSCCON_FFB2_9 || (uint8)SSCRB_F0B2 != LDR_WIRE_SYNC)
        return (sint16)LDR_WIRE_ERR_SSC;
    return v;
}

const uint8 ldr_77_weights[8] = {       /* 430069: 0x0999E (name inferred) */
    GEN_ldr_77_weights
};

#pragma c166cc run E000
/* routine 78: exchange one byte with a device on the SSC framed by an enable pin: pins from request bytes 4, 5
 * (bit 7: their level afterwards) and 7; the byte sent is 0xFF less the weights of the bits of request byte 6; the
 * reply holds the bit-reversed reply byte and the reversed second exchange */
void ldr_ssc_wire_exchange(void) /* 430069: 0x099A6; name inferred */
{
    uint8 sum;
    uint16 bits;
    const uint8 *w;
    if (LDR_RX_LEN != 8) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (svc_make_sfr_access(ldr_rx[4] & 0x7F, ldr_wire_pins[0].read) == 0 ||
        svc_make_sfr_access(ldr_rx[5] & 0x7F, ldr_wire_pins[1].read) == 0 ||
        svc_make_sfr_access(ldr_rx[7], ldr_wire_pins[2].read) == 0) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    sum = 0xFF;
    bits = ldr_rx[6];
    w = ldr_wire_weights;
    do {
        if (1 & bits)
            sum -= *w;
        w++;
    } while (bits >>= 1);
    _bfld(T01CON_FF50, 0xFF, 0x40);
    ((ldr_pin_set)ldr_wire_pins[2].write)(0);
    T0_FE50 = 0;
    while (T0_FE50 < 3)
        ;
    ((ldr_pin_set)ldr_wire_pins[2].write)(1);
    T0_FE50 = 0;
    svc_ssc_select(0x17, 0xCF17);
    bits = ldr_wire_xfer(sum);
    if (PSW_N) {
        ldr_status = bits;
        T0R = 0;
        return;
    }
    while (T0_FE50 < 0x1E)
        ;
    ((ldr_pin_set)ldr_wire_pins[0].write)(ldr_rx[4] >> 7);
    ((ldr_pin_set)ldr_wire_pins[1].write)(ldr_rx[5] >> 7);
    T0_FE50 = 0;
    ldr_tx[3] = ldr_wire_reverse(bits);
    ldr_tx[4] = ldr_wire_reverse(ldr_wire_xfer(sum));
    LDR_TX_LEN = 5;
    T0R = 0;
}

/* clock out the sync byte and ones' complements of the echo, the byte v at position request byte 3 & 15 of
 * (request byte 3 >> 4) + 1; the byte received there, or an error code (negative) */
uint16 ldr_wire_xfer(uint16 v) /* 430069: 0x09AB6; name inferred */
{
    uint16 at;
    sint16 n;
    uint16 tx;
    at = ldr_rx_addr_hi;
    n = (sint16)at >> 4;
    if ((at &= 0x0F) == 0 || n < (sint16)at)
        return LDR_WIRE_ERR_ARG;
    while (T0_FE50 < 0x96)
        ;
    ((ldr_pin_set)ldr_wire_pins[2].write)(0);
    tx = LDR_WIRE_SYNC;
    do {
        svc_ssc_transfer(tx);
        tx = ~SSCRB_F0B2;
        if (--at == 0) {
            tx = v;
            v = SSCRB_F0B2;
        }
    } while (n-- >= 1);
    ((ldr_pin_set)ldr_wire_pins[2].write)(1);
    T0_FE50 = 0;
    if (SSCCON_FFB2_10 || SSCCON_FFB2_9 || (uint8)SSCRB_F0B2 != LDR_WIRE_SYNC)
        return LDR_WIRE_ERR_SSC;
    return v;
}

/* the bits of v in the order of the weight table, read from its end */
uint16 ldr_wire_reverse(uint16 v) /* 430069: 0x09B38; name inferred */
{
    uint16 m;
    uint16 out = 0;
    const uint8 *w;
    m = 0x80;
    w = &ldr_wire_weights[7];
    do {
        if (*w & v)
            out |= m;
        w--;
    } while (m >>= 1);
    return out;
}

const uint8 ldr_wire_weights[8] = {     /* 430069: 0x09B56 (name inferred) */
    GEN_ldr_wire_weights
};

extern volatile uint16 T5CON_FF46, T6CON_FF48, T5_FE46, T6_FE48, CAPREL_FE4A, T1REL_FE56, T0REL_FE54;
extern volatile uint16 T2CON_FF40, T2_FE40, T3CON_FF42, T3_FE42, T4CON_FF44, ONES_FF1E, P5W_FFA2;
extern volatile uint16 CCM0_FF52, CCM4_FF22, CC0IC_FF78, T2IC_FF60, CRIC_FF6A, T0IC_FF9C, T6IC_FF68, T1IC_FF9E;
extern volatile uint16 CC16IC_F160, CC29IC_F184, CC30IC_F18C, CC31IC_F194;
extern volatile uint16 PECC4_FEC8, PECC5_FECA, PECC6_FECC;
extern volatile uint16 *volatile SRCP4_FCF0, *volatile DSTP4_FCF2, *volatile SRCP5_FCF4, *volatile DSTP5_FCF6;
extern volatile uint16 *volatile SRCP6_FCF8, *volatile DSTP6_FCFA;
extern volatile bit T5CON_FF46_6, T6CON_FF48_6, T6CON_FF48_15, T5IC_FF66_7;
#define T5R             T5CON_FF46_6
#define T6R             T6CON_FF48_6
#define T6OTL           T6CON_FF48_15   /* T6 overflow/underflow toggle latch */
#define T5IR            T5IC_FF66_7
extern volatile uint16 *const ldr_cap_ic_hi[3];
extern const uint8 ldr_cap_modes[4];
void ldr_capcom_pulse_meas(void);
void ldr_cap_measure(uint16 ch, uint16 pre);

#pragma c166cc run E000
/* routine 83: measure the high and low time of an input (request byte 3: CAPCOM channel 0-0x17, 0x1C-0x1F, CAPREL
 * 0x20, T0 0x21, T2-T6 0x22-0x26 except T5) with the GPT2 timer prescale of request byte 4 */
void ldr_capcom_pulse_meas(void) /* 430069: 0x09D14; name inferred */
{
    if (LDR_RX_LEN != 5) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if ((uint16)(ldr_rx_addr_hi - 0x18) <= 3 || ldr_rx_addr_hi == 0x25 || ldr_rx_addr_hi > 0x26 || ldr_rx[4] > 7) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    ldr_cap_measure(ldr_rx_addr_hi, ldr_rx[4]);
}

/* T6 counts; PEC channel 4 clears it at the first edge, channels 5 and 6 store T5 at the next edges and switch the
 * capture edge (ldr_cap_buf[1..3]); the reply holds the high and low time (or the input level when no edges come) */
void ldr_cap_measure(uint16 ch, uint16 pre) /* 430069: 0x09D62; name inferred */
{
    sint16 level;
    volatile uint16 *ctl;
    sint16 n;
    volatile uint16 *ic;
    T5CON_FF46 = pre;
    T5R = 1;
    T6CON_FF48 = pre;
    T1REL_FE56 = 0xFFFF;
    T1_FE52 = 0xFFFF;
    if (ch < 0x20) {
        ic = &CC0IC_FF78;
        ctl = &CCM0_FF52;
        level = P2_FFC0;
        if (ch >= 0x10) {
            ic = &CC16IC_F160 - 0x10;
            if (ch >= 0x1D)
                ic = ldr_cap_ic_hi[ch - 0x1D];
            ctl = &CCM4_FF22 - 4;
            level = P8_FFD4;
            if (ch >= 0x1C)
                level = P7_FFD0 << 8;
        }
        ic += ch;
        ctl += ch >> 2;
        level >>= ch;
        ch <<= 2;
        *ctl &= _rol(0xFFF0, ch);
    } else if (ch == 0x20) {
        ic = &CRIC_FF6A;
        ctl = &T5CON_FF46;
        ch = 12;
        level = P3_FFC4 >> 2;
    } else if (ch == 0x21) {
        ic = &T0IC_FF9C;
        ctl = &T01CON_FF50;
        ch = 0;
        level = P3_FFC4;
        _bfld(T01CON_FF50, 0xFF, 0x48);
        T0REL_FE54 = 0xFFFF;
        T0_FE50 = 0xFFFF;
    } else {
        ic = &T2IC_FF60 - 0x22 + ch;
        ctl = &T2CON_FF40 - 0x22 + ch;
        level = P3_FFC4 >> (0x29 - ch);
        T2CON_FF40 = 0x28;
        if (ch == 0x23) {
            T2CON_FF40 = 0x27;
            T2_FE40 = 0;
            T3CON_FF42 = 0xC8;
            T3_FE42 = 0;
        }
        T4CON_FF44 = 0x28;
        if (ch == 0x26) {
            level = P5W_FFA2 >> 12;
            T6CON_FF48 = 0x80C8;
            CAPREL_FE4A = 0;
        }
        ch = 0;
    }
    n = 0;
    do {
        ldr_cap_buf[n] = (ldr_cap_modes[n] << ch) | *ctl;
    } while (n++ < 3);
    SRCP4_FCF0 = &ONES_FF1E;
    DSTP4_FCF2 = &T6_FE48;
    PECC4_FEC8 = 0x00FF;
    *ic = 0x7C;
    SRCP5_FCF4 = &T5_FE46;
    DSTP5_FCF6 = ldr_cap_buf + 4;
    PECC5_FECA = 0x02FF;
    T6IC_FF68 = 0x7D;
    SRCP6_FCF8 = ldr_cap_buf + 1;
    DSTP6_FCFA = ctl;
    PECC6_FECC = 0x04FF;
    T1IC_FF9E = 0x7E;
    T5_FE46 = 0;
    T5IR = 0;
    T6_FE48 = 0;
    T6R = 1;
    *ctl = ldr_cap_buf[0];
    do {
        _srvwdt();
    } while (DSTP5_FCF6 < &ldr_cap_buf[7] && T6_FE48 + 1 < 0xFF00 && (!T6OTL || !T5IR));
    *ic = 0;
    T6IC_FF68 = 0;
    T1IC_FF9E = 0;
    level &= 1;
    n = 1 - level;
    if (DSTP5_FCF6 >= &ldr_cap_buf[7]) {
        level = ldr_cap_buf[5] - ldr_cap_buf[4];
        n = ldr_cap_buf[6] - ldr_cap_buf[5];
    }
    LDR_TX_LEN = 7;
    ldr_tx[3] = n >> 8;
    ldr_tx[4] = n;
    ldr_tx[5] = level >> 8;
    ldr_tx[6] = level;
    T6CON_FF48 = 0x80C0;
    CAPREL_FE4A = 0x176F;
    T6_FE48 = 0;
    T1REL_FE56 = 0;
    T5CON_FF46 = 0x004F;
}

volatile uint16 *const ldr_cap_ic_hi[3] = {    /* 430069: 0x09F5E; CC29IC-CC31IC less their channel (name inferred) */
    &CC29IC_F184 - 0x1D, &CC30IC_F18C - 0x1E, &CC31IC_F194 - 0x1F
};
const uint8 ldr_cap_modes[4] = {        /* 430069: 0x09F64; CCM capture edges: rising, falling, rising, off (name inferred) */
    GEN_ldr_cap_modes
};

#pragma c166cc run E000
/* routine 35: take a list of 3-byte entries from the request; an entry whose page byte (top 5 bits) is below 0x20
 * or is 0x50, 0x58 or 0x68 ends the list as out of range */
void ldr_dump_list_validate(void) /* 430069: 0x08B20; name inferred */
{
    uint16 t;
    const uint8 *s;
    struct ldr_dump_entry *d;
    sint16 n;
    n = LDR_RX_LEN;
    s = &ldr_rx[3];
    d = ldr_dump_list;
    ldr_dump_valid = 0;
    ldr_dump_count = 0;
    do {
        t = *s & 0xF8;
        if (t < 0x20 || t == 0x50 || t == 0x58 || t == 0x68)
            t = 0x80;
        d->page = *s++;
        d->addr_hi = *s++;
        d->addr_lo = *s++;
        d++;
        ldr_dump_count++;
        n -= 3;
    } while (n > 3 && t < 0x80);
    if (n < 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (t >= 0x80) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    ldr_dump_valid = LDR_DUMP_VALID;
}

/* ---- A/D converter (C167CR ADC) */
extern volatile uint16 ADCON_FFA0, ADDAT_FEA0;
extern volatile bit ADCON_FFA0_8;
#define ADCON_START     0x0080          /* ADST: start a conversion of the channel in the low bits */
#define ADBSY           ADCON_FFA0_8    /* a conversion is running */
#define ADC_CHANNELS    16
#define LDR_ROUTINE     ldr_rx[2]       /* the routine number the request names */

#if SW_VERSION == 430069
/* ---- routine 60 (430069 only): receive a pulse-coded word on P7.4, timed by capture CC28 against T7 */
#define LDR_STATUS_NOSIGNAL 0xFC        /* no edge within the time limit (name inferred) */
extern volatile uint16 CC28_FE78, CCM7_FF28;
extern volatile bit CC28IC_F178_7, P7_FFD0_4;
#define CC28IR          CC28IC_F178_7   /* CC28 capture interrupt request */
#define LDR_PW_IN       P7_FFD0_4       /* the input pin (name inferred) */
#define ldr_pw          ldr_area.pw
void ldr_p74_pulse_word_rx(void);
uint16 ldr_pw_edge(void);

#pragma c166cc run E000
/* routine 60: wait for a start pulse, then take bits (a long low time is a 1) into a word that starts as 0xFF00;
 * when the word's top bit is shifted out it is complete; four equal words in a row are the reply byte */
void ldr_p74_pulse_word_rx(void) /* 430069: 0x08D66; name inferred */
{
    sint16 w;                           /* the word being received */
    uint16 b;                           /* capture time of the last edge */
    uint16 a;                           /* capture time of the edge before, then the low time */
    sint16 n;                           /* repeats of the same word (not set before its first use) */
    if (LDR_RX_LEN != 3)
        ldr_status = LDR_STATUS_LENGTH;
    else {
        _bfld(T78CON_FF20, 0xFF, 0x42);
        T7_F050 = 0;
        _bfld(CCM7_FF28, 0x0F, 0x03);
        CC28IR = 0;
        ldr_pw.word = 0xFFFF;
        for (;;) {
            if ((a = ldr_pw_edge()) == 0)
                return;
            if (LDR_PW_IN)
                continue;
            if ((b = ldr_pw_edge()) == 0)
                return;
            if ((uint16)(b - a - 0xB0) > 0x75)
                continue;
            w = (sint16)0xFF00;
            do {
                if ((a = ldr_pw_edge()) == 0)
                    return;
                a -= b;
                ldr_pw.edge = b;
                if ((b = ldr_pw_edge()) == 0)
                    return;
                if ((uint16)(a - 0x3A) <= 0xEA && (uint16)(b - ldr_pw.edge - 0x19A) <= 0x75) {
                    w <<= 1;
                    if (a > 0xAF)
                        w |= 1;
                    if (w >= 0) {
                        n++;
                        if (w != ldr_pw.word)
                            n = 0;
                        ldr_pw.word = w;
                        T7_F050 = 0;
                    }
                } else {
                    n = 0;
                    w = 0;
                }
            } while (w < 0);
            if (n >= 4)
                break;
        }
        LDR_TX_LEN = 4;
        ldr_tx[3] = w;
    }
}

/* the capture time of the next edge, or 0 (status LDR_STATUS_NOSIGNAL) when T7 passes its limit first */
uint16 ldr_pw_edge(void) /* 430069: 0x08E34; name inferred */
{
    do {
        _srvwdt();
        if (T7_F050 > 0x7530) {
            ldr_status = LDR_STATUS_NOSIGNAL;
            return 0;
        }
    } while (!CC28IR);
    CC28IR = 0;
    return CC28_FE78;
}
#endif

extern volatile uint16 CCM6_FF26;
extern volatile uint8 WDT_FEAE;
extern volatile uint16 ldr_adc_mux;     /* 430069: 0xC000; external A/D input multiplexer latch (name inferred) */
#define CCM6_MUX_MASK   0x0007          /* CC24-CC26 mode bits select the multiplexer input (name inferred) */

#pragma c166cc run E000
/* routine 61: as routine 66 through the external multiplexer: input 0-15 (request byte 3) when the request names
 * routine 61, else inputs from 0 to 15; channel 13 for inputs 0-7, channel 4 for 8-15 */
void ldr_adc_mux_read(void) /* 430069: 0x08E5E; name inferred */
{
    sint16 ch;
    uint16 all;
    uint8 *p;
    uint16 v;
    all = 1;
    ch = 0;
    if (LDR_ROUTINE == 0x3D) {
        all = 0;
        ch = ldr_rx[3];
    }
    if ((uint8)(4 - all) != LDR_RX_LEN) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (ch > ADC_CHANNELS - 1) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    p = LDR_TX_DATA;
    do {
        CCM6_FF26 &= ~CCM6_MUX_MASK;
        CCM6_FF26 |= 7 & ch;
        ldr_adc_mux = CCM6_FF26;
        _srvwdt();
        while (WDT_FEAE <= 4) ;
        if (ch < 8)
            ADCON_FFA0 = ADCON_START | 13;
        else
            ADCON_FFA0 = ADCON_START | 4;
        while (ADBSY) ;
        v = ADDAT_FEA0;
        p[0] = (v >> 8) & 3;
        p[1] = v;
        p += 2;
        LDR_TX_LEN += 2;
    } while (ch++ <= ADC_CHANNELS - 2 && all);
}

#pragma c166cc run E000
/* routine 66: convert one A/D channel (request byte 3) when the request names routine 66, else all channels from
 * channel 0; the 10-bit results into the reply, high byte first */
void ldr_adc_chan_read(void) /* 430069: 0x08EEE; name inferred */
{
    sint16 ch;
    uint8 *p;
    uint16 all;
    uint16 v;
    all = 1;
    ch = 0;
    if (LDR_ROUTINE == 0x42) {
        all = 0;
        ch = ldr_rx[3];
    }
    if ((uint8)(4 - all) != LDR_RX_LEN) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (ch > ADC_CHANNELS - 1) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    p = LDR_TX_DATA;
    do {
        ADCON_FFA0 = ADCON_START | ch;
        while (ADBSY) ;
        v = ADDAT_FEA0;
        p[0] = (v >> 8) & 3;
        p[1] = v;
        p += 2;
        LDR_TX_LEN += 2;
    } while (ch++ < ADC_CHANNELS - 1 && all);
}

extern uint8 ldr_ram[];                 /* 430069: 0xE000; LOADER_RAM, 2 KB (name inferred) */
extern uint16 ldr_ram_word_96;          /* 430069: 0xE096; LOADER_RAM word at offset 0x96 (name inferred) */
#define LDR_RAM_SIZE    0x0800
#define LDR_RAM_SHADOW  0x96            /* bytes below this offset go to the SSC buffer (name inferred) */

#pragma c166cc run E000
/* routine 120: write the request data (an even count of bytes) into LOADER_RAM at the even offset in request bytes
 * 3-4; the first 0x96 bytes go to the SSC buffer after its first word instead, and that word takes the RAM word at
 * offset 0x96 */
void ldr_loader_ram_write(void) /* 430069: 0x0B4C2; name inferred */
{
    uint16 a;
    sint16 n;
    const uint8 *s;
    n = LDR_RX_LEN - 5;
    if (n < 2 || (1 & n)) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    a = (ldr_rx[3] << 8) | ldr_rx[4];
    if ((1 & a) || n + a > LDR_RAM_SIZE) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    s = ldr_rx + 5;
    do {
        if (a < LDR_RAM_SHADOW)
            ldr_ssc_buf.data[a] = *s++;
        else
            ldr_ram[a] = *s++;
        a++;
        n--;
    } while (n);
    ldr_ssc_buf.word = ldr_ram_word_96;
}

#pragma c166cc run E000
/* routine 112: write the request words (big-endian) to memory at the 24-bit even address in request bytes 3-5 */
void ldr_mem_words_write(void) /* 430069: 0x0A9D4; name inferred */
{
    sint16 n;
    huge_uint16 *d;
    const uint16 *s;
    n = LDR_RX_LEN - 6;
    if (n < 0 || (1 & n)) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    s = (const uint16 *)&ldr_rx[4];
    d = _mkhp(_ror(*s++, 8), ldr_rx[3]);
    if (_sof(d) & 1) {
        ldr_status = LDR_STATUS_ALIGN;
        return;
    }
    while ((n -= 2) >= 0) {
        *d = _ror(*s++, 8);
        d++;
    }
}

#define LDR_TX_WORDS_MAX   0x7E         /* reply words that fit the telegram (name inferred) */

/* ---- routines 98 and 99: on-chip CAN module self tests */
#define CAN1_BASE       0xEF00          /* CAN module 1 registers and message RAM */
#define CAN2_BASE       0xEE00          /* CAN module 2 */
struct can_regs {                       /* C167 CAN module register block */
    uint16 csr;                         /* +0x00 control/status */
    uint16 pcir;                        /* +0x02 port control / interrupt */
    uint16 btr;                         /* +0x04 bit timing */
    uint16 gms;                         /* +0x06 global mask short */
    uint16 ugml;                        /* +0x08 upper global mask long */
    uint16 lgml;                        /* +0x0A lower global mask long */
    uint16 umlm;                        /* +0x0C upper mask of last message */
    uint16 lmlm;                        /* +0x0E lower mask of last message */
    struct can_msgobj {                 /* +0x10 message object 1 */
        uint16 ctrl;                    /* +0 message control */
        uint16 arbu;                    /* +2 upper arbitration */
        uint16 arbl;                    /* +4 lower arbitration */
        uint8 cfg;                      /* +6 configuration: DLC in bits 4-7 */
        uint8 data[8];                  /* +7 data bytes */
        uint8 res;
    } obj1, obj2;                       /* +0x20 message object 2; objects 3..15 follow (unused here) */
};
#define CAN_CSR_INIT_CCE  0x0041        /* INIT and CCE: stopped, configuration writes enabled */
#define CAN_BTR_TEST    0x7E00          /* bit timing written after the RAM test (name inferred) */
#define CAN_RAM_FILL    0x55            /* message RAM background pattern (name inferred) */
#define LDR_STATUS_OK   0xA0            /* reply status: done (name inferred) */
#define LDR_STATUS_CAN_CELL   0xB8      /* a CAN RAM byte reads back wrong (name inferred) */
#define LDR_STATUS_CAN_NEAR   0xB7      /* writing a CAN RAM byte disturbed another (name inferred) */
#define LDR_CAN_BASE    ((struct can_regs *)ldr_ssc_buf.word)
extern volatile uint16 T1_FE52;
void *memset(void *d, int c, uint16 n);  /* inline for a constant count (compiler rule MEMSETI) */
void ldr_can_msg_ram_test(void);
uint16 ldr_can_ram_test(void);
uint16 ldr_can_ram_cell(uint8 *p, uint8 v);
uint8 ldr_can_ram_expect(uint16 a, uint16 v);

#pragma c166cc run E000
/* routine 98: test the message RAM of CAN module 1 or 2 (request byte 3), then leave the module configured */
void ldr_can_msg_ram_test(void) /* 430069: 0x0A0DE; name inferred */
{
    volatile struct can_regs *can;
    if (LDR_RX_LEN != 4) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if ((uint16)(ldr_rx[3] - 1) >= 1) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    can = (volatile struct can_regs *)CAN1_BASE;
    if (ldr_rx[3] == 2)
        can = (volatile struct can_regs *)CAN2_BASE;
    ldr_ssc_buf.word = (uint16)can;
    can->csr = CAN_CSR_INIT_CCE;
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (T1_FE52 <= 0x32);
    if (ldr_can_ram_test() == 0) {
        can->btr = CAN_BTR_TEST;
        can->gms = 0;
        can->ugml = 0;
        can->lgml = 0;
        can->csr = 0;
    }
}

/* every message RAM byte (from +4 to +0xFF) with 0xAA, 0xFF and 0x55; nonzero at the first failure */
uint16 ldr_can_ram_test(void) /* 430069: 0x0A156; name inferred */
{
    uint16 r;
    uint8 *p;
    memset((uint8 *)ldr_ssc_buf.word + 4, CAN_RAM_FILL, 0xFC);
    p = (uint8 *)ldr_ssc_buf.word + 4;
    do {
        r = ldr_can_ram_cell(p, 0xAA);
        if (r == 0)
            r = ldr_can_ram_cell(p, 0xFF);
        if (r == 0)
            r = ldr_can_ram_cell(p, 0x55);
        p++;
        _srvwdt();
    } while (r == 0 && p < (uint8 *)ldr_ssc_buf.word + 0x100);
    return r;
}

/* write v to the RAM byte p and check it and the bytes at p ^ 2^k (k = 0..7) still holding CAN_RAM_FILL;
 * the reply carries the address, v and the byte read */
uint16 ldr_can_ram_cell(uint8 *p, uint8 v) /* 430069: 0x0A1C0; name inferred */
{
    uint16 m;
    uint8 *q;
    uint8 got;
    *p = v;
    got = *p;
    LDR_TX_LEN = 7;
    ldr_tx[3] = (uint16)p >> 8;
    ldr_tx[4] = (uint16)p;
    ldr_tx[5] = v;
    ldr_tx[6] = got;
    if (got != ldr_can_ram_expect((uint16)p, v)) {
        ldr_status = LDR_STATUS_CAN_CELL;
        return 1;
    }
    m = 0x80;
    do {
        q = (uint8 *)((uint16)p ^ m);
        got = *q;
        if (q >= (uint8 *)ldr_ssc_buf.word + 4 && got != ldr_can_ram_expect((uint16)q, CAN_RAM_FILL)) {
            ldr_status = LDR_STATUS_CAN_NEAR;
            ldr_tx[6] = got;
            m = 0;
        }
    } while (m >>= 1);
    if (ldr_status != LDR_STATUS_OK)
        return 1;
    return 0;
}

/* the value a message RAM byte at offset a reads back after writing v: the bits a register or a message
 * object control byte does not keep (name inferred) */
uint8 ldr_can_ram_expect(uint16 a, uint16 v) /* 430069: 0x0A25A; name inferred */
{
    a &= 0xFF;
    if (a == 5)
        v &= 0x7F;
    if (a == 7)
        v |= 0x1F;
    if (v != 0x55) {
        if (a == 0xF0)
            v = 0x99;
        if (a == 0xF1)
            v = 0x59;
    }
    if ((0xFB & a) == 0x0B)
        v &= 0xF8;
    if (a >= 0x10) {
        a &= 0x0F;
        if (a <= 1 && v == 0xFF)
            v = 0xAA;
        if (a == 5)
            v &= 0xF8;
        if (a == 6)
            v &= 0xFC;
        if (a == 0x0F)
            v = 0xFF;
    }
    return v;
}

#define CAN_CSR_INIT      0x0001        /* INIT: the module is stopped */
#define CAN_CSR_LEC       0x0700        /* last error code */
#define CAN_MCR_TX_TEST   0xD5BF        /* object 1: valid, receive (name inferred) */
#define CAN_MCR_RX_TEST   0xE5BF        /* object 2: valid, transmit request (name inferred) */
#define CAN_MCR_RESET     0xFF7F        /* object not valid (name inferred) */
#define CAN_MCR_TXRQ      0x2000        /* object 2 transmit still requested */
#define CAN_MCR_NEWDAT    0x0200        /* object 1 new data */
#define CAN_TIMEOUT       0x32          /* T1 ticks to wait for a transfer (name inferred) */
void ldr_can_loopback_test(void);
void ldr_can_obj_check(sint16 n, volatile struct can_regs *can);
void ldr_can_report(uint16 code, uint16 obj);
extern const uint8 ldr_can_patterns[8][2];

#pragma c166cc run E000
/* routine 99: send the 8 data patterns from message object 2 to object 1 of CAN module 1 or 2 (request byte 3)
 * and check each arrives; the reply byte names the first failure */
void ldr_can_loopback_test(void) /* 430069: 0x0A2CE; name inferred */
{
    volatile struct can_regs *can;
    sint16 n;
    sint16 i;
    if (LDR_RX_LEN != 4) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if ((uint16)(ldr_rx[3] - 1) >= 1) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    can = (volatile struct can_regs *)CAN1_BASE;
    if (ldr_rx[3] == 2)
        can = (volatile struct can_regs *)CAN2_BASE;
    ldr_can_report(0, 0);
    if (can->csr & CAN_CSR_INIT) {
        ldr_can_report(1, 0);
        return;
    }
    can->csr &= ~CAN_CSR_LEC;
    n = 0;
    do {
        can->obj1.cfg = 4;
        can->obj1.ctrl = CAN_MCR_TX_TEST;
        i = 0;
        do {
            can->obj2.data[i] = ldr_can_patterns[n][1 & i];
        } while (i++ < 7);
        can->obj2.arbu = 0;
        can->obj2.arbl = _rol(n, 11);
        can->obj2.cfg = 0x8C;
        can->obj2.ctrl = CAN_MCR_RX_TEST;
        ldr_can_obj_check(n, can);
        can->obj1.ctrl = CAN_MCR_RESET;
        can->obj2.ctrl = CAN_MCR_RESET;
    } while (n++ < 7 && ldr_tx[3] == 0);
}

/* wait for object 2 to send pattern n and object 1 to receive it with identifier n + 8, then compare */
void ldr_can_obj_check(sint16 n, volatile struct can_regs *can) /* 430069: 0x0A3A2; name inferred */
{
    sint16 i;
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while ((can->obj2.ctrl & CAN_MCR_TXRQ) && T1_FE52 <= CAN_TIMEOUT);
    if (can->csr & CAN_CSR_LEC) {
        ldr_can_report(4, n);
        return;
    }
    if (T1_FE52 > CAN_TIMEOUT) {
        ldr_can_report(2, n);
        return;
    }
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (!(can->obj1.ctrl & CAN_MCR_NEWDAT) && T1_FE52 <= CAN_TIMEOUT);
    if (can->csr & CAN_CSR_LEC) {
        ldr_can_report(7, 8 + n);
        return;
    }
    if (T1_FE52 > CAN_TIMEOUT) {
        ldr_can_report(5, 8 + n);
        return;
    }
    if (can->obj1.arbu != 0 || can->obj1.arbl != _rol(8 + n, 11)) {
        ldr_can_report(8, 8 + n);
        return;
    }
    if ((uint8)(can->obj1.cfg >> 4) != 8) {
        ldr_can_report(6, 8 + n);
        return;
    }
    i = 0;
    do {
        if (can->obj1.data[i] != (uint8)~ldr_can_patterns[n][1 & i])
            ldr_can_report(6, 8 + n);
    } while (i++ < 7);
}

/* reply: the failing object (high nibble) and the failure code (low nibble), 0 for none */
void ldr_can_report(uint16 code, uint16 obj) /* 430069: 0x0A4AA; name inferred */
{
    LDR_TX_LEN = 4;
    ldr_tx[3] = obj << 4 | code;
}

/* data byte patterns: even bytes, odd bytes */
const uint8 ldr_can_patterns[8][2] = {  /* 430069: 0x0A4BC (name inferred) */
    GEN_ldr_can_patterns
};

void ldr_ssc_full_mem_test(void);
sint16 ldr_ssc_test(uint16 mode, uint16 v);
sint16 ldr_ssc_read(uint16 *buf, uint16 a, sint16 n);
sint16 ldr_ssc_write(const uint16 *buf, uint16 a, sint16 n);

#pragma c166cc run E000
/* routine 102: test the whole SSC device with a counting pattern and four fill patterns; its contents are saved to
 * external RAM (data page 0xC0) first and written back after */
void ldr_ssc_full_mem_test(void) /* 430069: 0x0A4CC; name inferred */
{
    uint16 v;
#if SW_VERSION == 430037
    uint16 m;
    sint16 ok;
    uint16 k;
#endif
#if SW_VERSION == 430069
    if (LDR_RX_LEN != 3) {
#else
    if (LDR_RX_LEN != 4) {
#endif
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
#if SW_VERSION == 430037
    m = ldr_rx[3];
#endif
    LDR_TX_LEN = 4;
#if SW_VERSION == 430069
    DPP0_FE00 = 0x00C0;
    if (ldr_ssc_read((uint16 *)0, 0, SSC_DEV_WORDS) == 0) {
#else
    k = 2 & m;
    ok = 0;
    if (m != k) {
        DPP0_FE00 = 0x00C0;
        ok = ldr_ssc_read((uint16 *)0, 0, SSC_DEV_WORDS) == 0 ? 1 : 0;
    }
    ok = 1;                             /* the save result is overridden: the test always runs */
    if (ok) {
#endif
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_EWEN);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        if (ldr_ssc_test(0, 1) == 0) {
            v = 0;
            do {
                if (ldr_ssc_test(SSC_CMD_WRAL_AT, v))
                    break;
                v += 0x5555;
            } while (v != 0x5554);
#if SW_VERSION == 430037
            if (m != k)
#endif
            ldr_ssc_write((uint16 *)0, 0, SSC_DEV_WORDS);
        }
    }
    DPP0_FE00 = 0;
}

/* mode 0: write a counting pattern from v to every word; otherwise erase all and write v to all words at once; then
 * read every word back. 1 on a failure */
sint16 ldr_ssc_test(uint16 mode, uint16 v) /* 430069: 0x0A554; name inferred */
{
    uint16 a;
    sint16 err;
    if (mode)
        ldr_ssc_write(&ldr_ssc_word, SSC_CMD_ERAL_AT, 1);
    a = mode;
    ldr_ssc_word = v;
    do {
        err = ldr_ssc_write(&ldr_ssc_word, a, 1);
        a++;
        ldr_ssc_word++;
    } while (mode == 0 && err == 0 && a < SSC_DEV_WORDS);
    if (err)
        return 1;
    a = 0;
    do {
        if (ldr_ssc_read(&ldr_ssc_word, a, 1) != 0 || v != ldr_ssc_word) {
            err = 1;
            ldr_tx[3] = LDR_STATUS_VERIFY;
        }
        a++;
        if (mode == 0)
            v++;
    } while (err == 0 && a < SSC_DEV_WORDS);
    return err;
}

/* read n words from word address a; 0 when all were read */
sint16 ldr_ssc_read(uint16 *buf, uint16 a, sint16 n) /* 430069: 0x0A5E0; name inferred */
{
    do {
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_RDWORD | a);
        svc_ssc_select(0x0017, 0xCF1F);
        svc_ssc_transfer(0);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        if (SSCCON_FFB2_10) {
            ldr_tx[3] = LDR_STATUS_SSC;
            n = 0;
        }
        *buf = SSCRB_F0B2;
        buf++;
        a++;
    } while (--n > 0);
    return n;
}

/* write n words to word address a, each waited for; 0 when all were written */
sint16 ldr_ssc_write(const uint16 *buf, uint16 a, sint16 n) /* 430069: 0x0A646; name inferred */
{
    do {
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_WRITE + a);
        svc_ssc_select(0x0017, 0xCF3F);
        svc_ssc_transfer(*buf++);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        T5_FE46 = 0;
        _nop();
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        do {
            _srvwdt();
        } while (!P3_FFC4_8 && T5_FE46 < 100);
        if (!P3_FFC4_8) {
            ldr_tx[3] = LDR_STATUS_BUSY;
            n = 0;
        }
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        a++;
    } while (--n > 0);
    return n;
}

void ldr_ssc_words_write(void);

#pragma c166cc run E000
/* routine 104: write the big-endian words of request bytes 5... to the SSC device from its word address (request
 * bytes 3-4), each verified by reading it back */
void ldr_ssc_words_write(void) /* 430069: 0x0A6CA; name inferred */
{
    uint16 a;
    sint16 len;
    uint16 w;
    const uint8 *q;
    len = LDR_RX_LEN - 5;
    if (len < 0 || (1 & len)) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    svc_ssc_select(SSC_DEV_SELECT);
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(SSC_CMD_EWEN);
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
    a = ldr_rx[3] << 8 | ldr_rx[4];
    q = &ldr_rx[5];
    while ((len -= 2) >= 0 && a < 0x0400) {
        w = *q++ << 8;
        w |= *q++;
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_WRITE | a);
        svc_ssc_select(0x0017, 0xCF3F);
        svc_ssc_transfer(w);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        T5_FE46 = 0;
        _nop();
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        do {
            _srvwdt();
        } while (!P3_FFC4_8 && T5_FE46 < 100);
        if (!P3_FFC4_8) {
            ldr_status = LDR_STATUS_BUSY;
            CCM6_FF26_7 = 0;
            ldr_adc_mux = CCM6_FF26;
            return;
        }
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_RDWORD | a);
        svc_ssc_select(0x0017, 0xCF1F);
        svc_ssc_transfer(0);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        if (SSCCON_FFB2_10 || w != SSCRB_F0B2) {
            ldr_status = LDR_STATUS_VERIFY;
            return;
        }
        a++;
    }
}

void ldr_ssc_words_read(void);

#pragma c166cc run E000
/* routine 105: n words (request byte 5) of the SSC device from its 10-bit word address (request bytes 3-4), each
 * into the reply big-endian */
void ldr_ssc_words_read(void) /* 430069: 0x0A7FA; name inferred */
{
    uint16 n;
    uint8 *p;
    uint16 a;
    if (LDR_RX_LEN != 6) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    a = ldr_rx[3] << 8 | ldr_rx[4];
    n = ldr_rx[5];
    if (n == 0)
        return;
    if (n > LDR_TX_WORDS_MAX) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    p = LDR_TX_DATA;
    do {
        a &= 0x03FF;
        svc_ssc_select(0x17, 0xCF3C);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(0x1800 | a);
        svc_ssc_select(0x17, 0xCF1F);
        svc_ssc_transfer(0);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        a++;
        if (SSCCON_FFB2_10) {
            ldr_status = LDR_STATUS_SSC;
            n = 1;
        } else {
            p[0] = SSCRB_F0B2 >> 8;
            p[1] = SSCRB_F0B2;
            p += 2;
            LDR_TX_LEN += 2;
        }
        n--;
    } while (n);
}

void ldr_ssc_words_fill(void);

#pragma c166cc run E000
/* routine 106: fill n words (request bytes 5-6) of the SSC device from its word address (request bytes 3-4) with one
 * value (request bytes 7-8), each verified by reading it back */
void ldr_ssc_words_fill(void) /* 430069: 0x0A8A6; name inferred */
{
    uint16 a;
    uint16 w;
    sint16 n;
    if (LDR_RX_LEN != 9) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    a = ldr_rx[3] << 8 | ldr_rx[4];
    n = ldr_rx[5] << 8 | ldr_rx[6];
    w = ldr_rx[7] << 8 | ldr_rx[8];
    svc_ssc_select(SSC_DEV_SELECT);
    CCM6_FF26_7 = 1;
    ldr_adc_mux = CCM6_FF26;
    svc_ssc_transfer(SSC_CMD_EWEN);
    CCM6_FF26_7 = 0;
    ldr_adc_mux = CCM6_FF26;
    while (--n >= 0 && a < 0x0400) {
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_WRITE | a);
        svc_ssc_select(0x0017, 0xCF3F);
        svc_ssc_transfer(w);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        T5_FE46 = 0;
        _nop();
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        do {
            _srvwdt();
        } while (!P3_FFC4_8 && T5_FE46 < 100);
        if (!P3_FFC4_8) {
            ldr_status = LDR_STATUS_BUSY;
            CCM6_FF26_7 = 0;
            ldr_adc_mux = CCM6_FF26;
            return;
        }
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_select(SSC_DEV_SELECT);
        CCM6_FF26_7 = 1;
        ldr_adc_mux = CCM6_FF26;
        svc_ssc_transfer(SSC_CMD_RDWORD | a);
        svc_ssc_select(0x0017, 0xCF1F);
        svc_ssc_transfer(0);
        CCM6_FF26_7 = 0;
        ldr_adc_mux = CCM6_FF26;
        if (SSCCON_FFB2_10 || w != SSCRB_F0B2) {
            ldr_status = LDR_STATUS_VERIFY;
            return;
        }
        a++;
    }
}

#pragma c166cc run E000
/* routine 113: read n words (request bytes 6-7) from memory at the 24-bit even address in request bytes 3-5 into
 * the reply, big-endian */
void ldr_mem_words_read(void) /* 430069: 0x0AA1E; name inferred */
{
    uint16 n;
    uint8 *p;
    huge_uint16 *d;
    const uint16 *s;
    uint16 w;
    if (LDR_RX_LEN != 8) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    s = (const uint16 *)&ldr_rx[4];
    d = _mkhp(_ror(*s++, 8), ldr_rx[3]);
    if (_sof(d) & 1) {
        ldr_status = LDR_STATUS_ALIGN;
        return;
    }
    n = _ror(*s, 8);
    if (n == 0)
        return;
    if (n > LDR_TX_WORDS_MAX) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    p = LDR_TX_DATA;
    do {
        w = *d;
        d++;
        p[0] = w >> 8;
        p[1] = w;
        p += 2;
        LDR_TX_LEN += 2;
        n--;
    } while (n);
}

/* ---- routine 117: a programming session that keeps the line, with its own telegram loop: memory reads and writes,
 * flash erase and programming (command window at segment 0x20), CRC checks, and code loaded to and run in RAM */
#define LDR_STATUS_TIMEOUT 0xB5         /* a telegram stopped arriving (name inferred) */
#define LDR_STATUS_SERIAL  0xB4         /* the serial port reported a receive error (name inferred) */
#define LDR_STATUS_CHECK   0xB2         /* telegram checksum wrong (name inferred) */
#define LDR_STATUS_ERASE   0xD1         /* the flash did not finish an erase (name inferred) */
#define LDR_STATUS_PROGRAM 0xD2         /* the flash did not take a word (name inferred) */
#define LDR_FL_ADDR_RAM    0            /* ldr_fl_addr modes: segment 1-4 from the low bits (name inferred) */
#define LDR_FL_ADDR_LOCAL  1            /* 0x8000-0x8FFF in segment 0 (name inferred) */
#define LDR_FL_ADDR_FLASH  2            /* the flash command window (name inferred) */
#define LDR_FL_ADDR_AUTO   3            /* the kind ldr_fl_kind finds (name inferred) */
#define LDR_FL_ADDR_PLAIN  4            /* the address as given (name inferred) */
#define LDR_FL_WINDOW      0x20         /* segment of the flash command window (name inferred) */
#define LDR_FL_BUF_MAX     0x100        /* bytes ldr_fl_buf holds (name inferred) */
#define LDR_FL_TX_MAX      0xFC         /* reply data bytes (name inferred) */
#define LDR_FL_CODE_MAX    0x200        /* bytes of code command 0x78 loads (name inferred) */
#define FLASH_CMD_PROGRAM  0xA0         /* flash (AMD command set) cycle 3: program a word (name inferred) */
#define FLASH_CMD_ERASE    0x80         /* flash (AMD command set) cycle 3: erase setup (name inferred) */
#define FLASH_CMD_SECTOR   0x30         /* flash erase cycle 6: erase the sector addressed (name inferred) */
#define FLASH_CMD_RESET    0xF0         /* flash: back to read mode (name inferred) */
extern volatile uint16 S0TBUF_FEB0, S0RBUF_FEB2, S0CON_FFB0;
extern volatile bit S0RIC_FF6E_7;
#define S0RIR           S0RIC_FF6E_7    /* ASC0 receive interrupt request */
extern volatile bit BUSCON1_FF14_10;
#define BUSACT1         BUSCON1_FF14_10 /* external bus for chip select 1 (the flash command window) */
struct ldr_fl_state {                   /* routine 117's variables, in its RAM image after the code (name inferred) */
    uint16 code_ok;                     /* code from command 0x78 is in ldr_f800 */
    union ldr_crc16 crc;                /* the running CRC */
    uint16 len;                         /* bytes in ldr_fl_buf */
    huge_uint8 *dst;                    /* flash address for ldr_fl_buf */
};
extern struct ldr_fl_state ldr_fl;

/* ---- routine 115: flash sector erase (Infineon/AM29F, 430069: 0x0AA94) */
typedef uint16 (*ldr_115_fn)(huge_uint8 *a);
extern void *const ldr_115_ops[3];

void ldr_flash_sector_erase(void);
uint32 ldr_115_addr(uint32 a);
uint16 ldr_115_erase_am(volatile huge_uint16 *a);
void ldr_115_unlock(uint16 cmd);
uint16 ldr_115_erase_ifx(volatile huge_uint16 *a);
void ldr_115_ifx_cmd(sint16 cmd, uint16 seg);

#pragma c166cc iramld on
#pragma c166cc nofark on
#pragma c166cc lcallst on
#pragma c166cc lcmpne on
#pragma c166cc lstdirect on
#pragma c166cc run E000
/* routine 115: erase a flash sector (address mode in byte 3, address in bytes 4-6) */
void ldr_flash_sector_erase(void) /* 430069: 0x0AA94; name inferred */
{
    uint16 kind;
    huge_uint8 *a;
    if (LDR_RX_LEN != 7) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    kind = ldr_rx[3];
    if (kind > 3) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    a = _mkhp((ldr_rx[5] << 8) | ldr_rx[6], ldr_rx[4]);
    if (_sof(a) & 1)
        a--;
    if (kind == 3)
        a = (huge_uint8 *)ldr_115_addr((uint32)a);
    kind = ldr_rx[3];
    if (kind == 0) {
        a += 0x10000L;
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    if (kind == 1) {
        a += 0x8000L;
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    if (kind == 2) {
        a += 0x200000L;
        IEN = 0;
        ldr_115_unlock(0x90);
        kind = *(huge_uint16 *)0x80000L;
        ldr_115_unlock(0xF0);
        IEN = 1;
        if (kind != 1) {
            ldr_status = 0xD0;
            return;
        }
        kind = 2;
    }
    IEN = 0;
    if (((ldr_115_fn)ldr_115_ops[kind])(a) != 0)
        ldr_status = 0xD1;
    IEN = 1;
}

uint32 ldr_115_addr(uint32 a) /* 430069: 0x0AB6E; name inferred */
{
    uint32 b;
    uint16 kind;
    kind = 0;
    b = a - 0x10000UL;
    if (b >= 0x40000UL) {
        kind = 1;
        b = a - 0x8000UL;
        if (b >= 0x1000UL) {
            kind = 2;
            b = 0x7FFFFUL;
            b &= a;
        }
    }
    ldr_rx[3] = kind;
    return b;
}

uint16 ldr_115_erase_am(volatile huge_uint16 *a) /* 430069: 0x0ABB2; name inferred */
{
    uint16 v;
    ldr_115_unlock(0x80);
    ldr_115_unlock(0);
    BUSACT1 = 1;
    *a = 0x30;
    BUSACT1 = 0;
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (*a != *a && T1_FE52 < 10000);
    v = *a;
    ldr_115_unlock(0xF0);
    return 1 + v;
}

void ldr_115_unlock(uint16 cmd) /* 430069: 0x0AC0A; name inferred */
{
    huge_uint16 *p;
    BUSACT1 = 1;
    p = (huge_uint16 *)0x20AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x205554L = 0x55;
    if (cmd != 0)
        *p = cmd;
    BUSACT1 = 0;
}

uint16 ldr_115_erase_ifx(volatile huge_uint16 *a) /* 430069: 0x0AC38; name inferred */
{
    uint16 seg;
    uint16 st;
    volatile huge_uint16 *p;
    p = a;
    seg = ((uint16 *)&a)[1];
    ldr_115_ifx_cmd((sint16)0x8080, seg);
    *p = 0x8030;
    T1_FE52 = 0;
    do {
        _srvwdt();
        ldr_115_ifx_cmd(0x00FA, seg);
        st = *p;
    } while ((1 & st) && T1_FE52 < 10000);
    return 0xE0 & st;
}

void ldr_115_ifx_cmd(sint16 cmd, uint16 seg) /* 430069: 0x0AC96; name inferred */
{
    huge_uint16 *p;
    huge_uint16 *q;
    p = _mkhp(0xAAAA, seg);
    if (cmd < 0) {
        q = _mkhp(0x5554, seg);
        *p = 0xAA;
        *q = 0x55;
    }
    *p = cmd;
    if (cmd == (sint16)0x8080) {
        *q = 0xAA;
        *p = 0x55;
    }
}

void *const ldr_115_ops[3] = { /* 430069: 0x0ACDA; name inferred */
    ldr_115_erase_ifx,
    0,
    ldr_115_erase_am
};
#pragma c166cc lcmpne off
#pragma c166cc lstdirect off

extern const uint16 ldr_fl_basis[8];
void ldr_flash_ram_server(void);
uint16 ldr_fl_rx(void);
uint16 ldr_fl_command(void);
void ldr_fl_tx(void);
uint16 ldr_fl_read_words(huge_uint16 *s, uint8 *d, uint16 n);
uint16 ldr_fl_write_words(huge_uint16 *d, const uint16 *s, uint16 n);
uint16 ldr_fl_read_bytes(huge_uint8 *s, uint8 *d, uint16 n);
uint16 ldr_fl_erase(huge_uint16 *a);
uint16 ldr_fl_program(huge_uint16 *a, uint16 w);
uint16 ldr_fl_program_bytes(huge_uint8 *d, const uint8 *s, sint16 n);
void ldr_fl_unlock(uint16 cmd);
uint16 ldr_fl_wait(uint16 ticks);
void ldr_fl_crc_table(void);
uint16 ldr_fl_crc_areas(huge_uint16 *q);
void ldr_fl_crc_bytes(huge_uint8 *p, huge_uint8 *last);
huge_uint8 *ldr_fl_area_addr(huge_uint16 *q);
huge_uint8 *ldr_fl_addr(const uint8 *p, uint16 mode);
uint16 ldr_fl_kind(huge_uint8 *a);

#pragma c166cc iramld on
#pragma c166cc nofark on
#pragma c166cc lcallst on
#pragma c166cc run E000
/* routine 117: copy the request's area (address mode in byte 3, address in bytes 4-6, length in bytes 7-8) to
 * ldr_fl_buf, erase the flash sector at 0x8000, then serve telegrams until the power goes */
void ldr_flash_ram_server(void) /* 430069: 0x0ACE0; name inferred */
{
    if (LDR_RX_LEN == 9) {
        if (ldr_rx[3] > LDR_FL_ADDR_AUTO) {
            ldr_status = LDR_STATUS_RANGE;
            return;
        }
        ldr_fl.dst = ldr_fl_addr(&ldr_rx[4], ldr_rx[3]);
        ldr_fl.len = ldr_rx[7] << 8 | ldr_rx[8];
        if ((ldr_status = ldr_fl_read_bytes(ldr_fl.dst, ldr_fl_buf, ldr_fl.len)) == LDR_STATUS_OK) {
            IEN = 0;
            ldr_status = ldr_fl_erase((huge_uint16 *)0x208000L);
            ldr_fl.code_ok = 0;
            for (;;) {
                ldr_fl_tx();
                {
                    uint8 *p;
                    uint8 c;
                    uint16 k;
                    p = ldr_tx;
                    c = 0;
                    k = 0x0100;
                    while (k--)
                        *p++ = c;
                }
                LDR_TX_LEN = 3;
                ldr_tx[1] = 1;
                if ((ldr_status = ldr_fl_rx()) == LDR_STATUS_OK)
                    ldr_status = ldr_fl_command();
            }
        }
    } else
        ldr_status = LDR_STATUS_LENGTH;
}

/* receive a telegram into ldr_rx: its length byte, then that many bytes and the checksum (XOR of all is 0) */
uint16 ldr_fl_rx(void) /* 430069: 0x0AD94; name inferred */
{
    uint16 n;
    uint16 sum;
    n = 0;
    sum = 0;
    do {
        _srvwdt();
        if (S0RIR) {
            S0RIR = 0;
            sum ^= ldr_rx[n] = S0RBUF_FEB2;
            n++;
            T5_FE46 = 0;
        }
        if (n != 0 && T5_FE46 >= 0x14)
            return LDR_STATUS_TIMEOUT;
    } while (n <= LDR_RX_LEN);
    if (S0CON_FFB0 & 0x0700) {
        S0CON_FFB0 &= 0xF8FF;
        return LDR_STATUS_SERIAL;
    }
    if (sum != 0)
        return LDR_STATUS_CHECK;
    if (n <= 3)
        return LDR_STATUS_LENGTH;
    return LDR_STATUS_OK;
}

/* run the command in request byte 2; the reply status */
uint16 ldr_fl_command(void) /* 430069: 0x0ADFE; name inferred */
{
    uint16 ret;                         /* the status; the bit of the group in command 0x4B, the offset in 0x78 */
    uint16 len;
    sint16 i;                           /* address mode, request index, or a request pointer */
    uint16 cmd;
    auto huge_uint16 *a;
    auto const uint16 *s;
    auto const uint8 *data;             /* set, not read */
    len = LDR_RX_LEN;
    cmd = ldr_rx[2];
    data = &ldr_rx[4];
    ret = 0xFF;
    if (cmd == 0x71) {                  /* read words */
        ret = LDR_STATUS_LENGTH;
        if (len == 8) {
            i = (sint16)&ldr_rx[6];
            len = _rol(*(const uint16 *)i, 8);
            ret = ldr_fl_read_words((huge_uint16 *)ldr_fl_addr(&ldr_rx[3], LDR_FL_ADDR_PLAIN), LDR_TX_DATA, len);
            if (ret == LDR_STATUS_OK)
                LDR_TX_LEN += len << 1;
        }
    }
    if (cmd == 0x70) {                  /* write words */
        ret = LDR_STATUS_LENGTH;
        len -= 6;
        if (!PSW_C && !(1 & len))
            ret = ldr_fl_write_words((huge_uint16 *)ldr_fl_addr(&ldr_rx[3], LDR_FL_ADDR_PLAIN),
                                     (const uint16 *)&ldr_rx[6], len >> 1);
    }
    if (cmd == 0x7B) {                  /* read bytes */
        ret = LDR_STATUS_LENGTH;
        if (len == 9) {
            ret = LDR_STATUS_RANGE;
            i = ldr_rx[3];
            if (i <= LDR_FL_ADDR_AUTO) {
                len = ldr_rx[7] << 8 | ldr_rx[8];
                ret = ldr_fl_read_bytes(ldr_fl_addr(&ldr_rx[4], i), LDR_TX_DATA, len);
                if (ret == LDR_STATUS_OK)
                    LDR_TX_LEN += len;
            }
        }
    }
    if (cmd == 0x73) {                  /* erase a flash sector */
        ret = LDR_STATUS_LENGTH;
        if (len == 7) {
            ret = LDR_STATUS_RANGE;
            i = ldr_rx[3];
            if (i <= LDR_FL_ADDR_AUTO)
                ret = ldr_fl_erase((huge_uint16 *)ldr_fl_addr(&ldr_rx[4], i));
        }
    }
    if (cmd == 0x74) {                  /* program flash words */
        ret = LDR_STATUS_LENGTH;
        len -= 6;
        if (!PSW_C && !(1 & len)) {
            ret = LDR_STATUS_ALIGN;
            s = (const uint16 *)&ldr_rx[4];
            a = (huge_uint16 *)_mkhp(_rol(*s++, 8), (ldr_rx[3] & 7) | LDR_FL_WINDOW);
            if (!(_sof(a) & 1) && len >= 2) {
                do {
                    len -= 2;
                    if (ldr_fl_program(a, _rol(*s++, 8)) != 0) {
                        ret = LDR_STATUS_PROGRAM;
                        len = 0;
                    } else
                        ret = LDR_STATUS_OK;
                    a++;
                } while (len != 0);
            }
        }
    }
    if (cmd == 0x76) {                  /* program ldr_fl_buf */
        ret = LDR_STATUS_LENGTH;
        if (len == 3) {
            ret = LDR_STATUS_SEQUENCE;
            if (ldr_fl.len != 0)
                ret = ldr_fl_program_bytes(ldr_fl.dst, &ldr_fl_buf[0], ldr_fl.len);
        }
    }
    if (cmd == 0x4B) {                  /* CRC check of area lists, as routine 75 */
        ldr_fl_crc_table();
        i = 3;
        ret = 1;
        while (len >= 9) {
            if ((uint8)((ldr_rx[i + 2] | ldr_rx[i + 5]) & 1))
                return LDR_STATUS_ALIGN;
            ldr_fl.crc.w = *(huge_uint16 *)ldr_fl_addr(ldr_rx + i, LDR_FL_ADDR_AUTO);
            if (ldr_fl_crc_areas((huge_uint16 *)ldr_fl_addr(&ldr_rx[3] + i, LDR_FL_ADDR_AUTO)) != 0)
                ldr_tx[3] |= ret;
            ret <<= 1;
            i += 6;
            len -= 6;
        }
        ret = LDR_STATUS_LENGTH;
        if (len == 3) {
            LDR_TX_LEN = 4;
            ret = LDR_STATUS_OK;
        }
    }
    if (cmd == 0x78) {                  /* load code to ldr_f800 */
        ret = LDR_STATUS_LENGTH;
        if (len >= 7 && (1 & len)) {
            len -= 5;
            ret = ldr_rx[3] << 8 | ldr_rx[4];
            if ((1 & ret) || ret + len > LDR_FL_CODE_MAX)
                return LDR_STATUS_RANGE;
            {
                uint8 *d;
                const uint8 *p;
                uint16 k;
                d = &ldr_f800.code[0] + ret;
                p = &ldr_rx[5];
                k = len;
                while (k--)
                    *d++ = *p++;
            }
            ldr_fl.code_ok = 1;
            ret = LDR_STATUS_OK;
        }
    }
    if (cmd == 0x79) {                  /* run the loaded code */
        ret = LDR_STATUS_SEQUENCE;
        if (ldr_fl.code_ok) {
            ((void (*)(void))ldr_f800.code)();
            ret = ldr_status;
        }
    }
    return ret;
}

/* send the reply telegram with its checksum; each byte is read back (the line echoes) into the checksum */
void ldr_fl_tx(void) /* 430069: 0x0B0B8; name inferred */
{
    sint16 i;
    sint16 n;
    uint16 sum;
    i = 0;
    n = LDR_TX_LEN;
    sum = 0;
    do {
        S0TBUF_FEB0 = ldr_tx[i];
        i++;
        do
            _srvwdt();
        while (!S0RIR);
        S0RIR = 0;
        sum ^= S0RBUF_FEB2;
        ldr_tx[n] = sum;
    } while (i <= n);
}

/* n words from s to d, high byte first */
uint16 ldr_fl_read_words(huge_uint16 *s, uint8 *d, uint16 n) /* 430069: 0x0B0E6; name inferred */
{
    uint16 w;
    if (n != 0) {
        if (n > LDR_TX_WORDS_MAX)
            return LDR_STATUS_RANGE;
        if (_sof(s) & 1)
            return LDR_STATUS_ALIGN;
        do {
            w = *s++;
            d[0] = w >> 8;
            d[1] = w;
            d += 2;
            n--;
        } while (n);
    }
    return LDR_STATUS_OK;
}

/* n words from the request (high byte first) to d */
uint16 ldr_fl_write_words(huge_uint16 *d, const uint16 *s, uint16 n) /* 430069: 0x0B126; name inferred */
{
    if (n != 0) {
        if (_sof(d) & 1)
            return LDR_STATUS_ALIGN;
        do {
            *d++ = _rol(*s++, 8);
            n--;
        } while (n);
    }
    return LDR_STATUS_OK;
}

/* n bytes from s to d: up to a reply's data, or all of ldr_fl_buf */
uint16 ldr_fl_read_bytes(huge_uint8 *s, uint8 *d, uint16 n) /* 430069: 0x0B14C; name inferred */
{
    uint16 max;
    if (n != 0) {
        max = LDR_FL_TX_MAX;
        if (d == &ldr_fl_buf[0])
            max = LDR_FL_BUF_MAX;
        if (n > max)
            return LDR_STATUS_RANGE;
        do {
            *d++ = *s++;
            n--;
        } while (n);
    }
    return LDR_STATUS_OK;
}

/* erase the flash sector at a (an address in the command window) */
uint16 ldr_fl_erase(huge_uint16 *a) /* 430069: 0x0B182; name inferred */
{
    huge_uint16 *p;
    uint16 kind;
    uint16 seg;                         /* read, not used */
    p = a;
    if (_sof(p) & 1)
        return LDR_STATUS_RANGE;
    seg = ((uint16 *)&a)[1];
    kind = ldr_fl_kind((huge_uint8 *)p);
    if (kind == LDR_FL_ADDR_FLASH) {
        ldr_fl_unlock(FLASH_CMD_ERASE);
        ldr_fl_unlock(0);
        BUSACT1 = 1;
        *p = FLASH_CMD_SECTOR;
        BUSACT1 = 0;
        if (ldr_fl_wait(10000) != 0)
            return LDR_STATUS_ERASE;
        return LDR_STATUS_OK;
    }
    return LDR_STATUS_SEQUENCE;
}

/* program the word w at a; 0 when a reads back w */
uint16 ldr_fl_program(huge_uint16 *a, uint16 w) /* 430069: 0x0B1F2; name inferred */
{
    ldr_fl_unlock(FLASH_CMD_PROGRAM);
    BUSACT1 = 1;
    *a = w;
    BUSACT1 = 0;
    T1_FE52 = 0;
    do
        _srvwdt();
    while (T1_FE52 < 100 && *a != w);
    return *a - w;
}

/* program n bytes from s at d; an odd start or end keeps the flash byte beside it */
uint16 ldr_fl_program_bytes(huge_uint8 *d, const uint8 *s, sint16 n) /* 430069: 0x0B236; name inferred */
{
    auto uint8 w[2];                    /* the word to program, as bytes in memory order */
    if (n != 0) {
        do {
            if (_sof(d) & 1) {
                d--;
                w[0] = *d;
                n++;
            } else
                w[0] = *s++;
            w[1] = *s++;
            if (n < 2)
                w[1] = *(huge_uint16 *)d >> 8;
            ldr_fl_unlock(FLASH_CMD_PROGRAM);
            BUSACT1 = 1;
            *(huge_uint16 *)d = *(uint16 *)w;
            BUSACT1 = 0;
            if (ldr_fl_wait(100) != 0 || *(huge_uint16 *)d != *(uint16 *)w)
                return LDR_STATUS_PROGRAM;
            d += 2;
        } while ((n -= 2) > 0);
    }
    return LDR_STATUS_OK;
}

/* the flash unlock cycles, then the command cmd when not 0 */
void ldr_fl_unlock(uint16 cmd) /* 430069: 0x0B2CA; name inferred */
{
    huge_uint16 *p;
    BUSACT1 = 1;
    p = (huge_uint16 *)0x20AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x205554L = 0x55;
    if (cmd != 0)
        *p = cmd;
    BUSACT1 = 0;
}

/* wait until the flash stops toggling (0), or until T5 reaches ticks: then reset it to read mode (1) */
uint16 ldr_fl_wait(uint16 ticks) /* 430069: 0x0B2F8; name inferred */
{
    volatile huge_uint16 *p;
    T5_FE46 = 0;
    p = (volatile huge_uint16 *)0x200000L;
    do {
        _srvwdt();
        if (*p == *p)
            return 0;
    } while (ticks > T5_FE46);
    BUSACT1 = 1;
    *p = FLASH_CMD_RESET;
    BUSACT1 = 0;
    return 1;
}

/* the CRC byte table, over the routine's code area: the loaded code is gone */
void ldr_fl_crc_table(void) /* 430069: 0x0B32A; name inferred */
{
    sint16 i;
    uint16 m;
    uint16 w;
    const uint16 *b;
    i = 0;
    do {
        m = i;
        b = ldr_fl_basis;
        w = 0;
        do {
            if (1 & m)
                w ^= *b;
            b++;
        } while (m >>= 1);
        ldr_f800.crc_tab[i] = w;
    } while (i++ < 0xFF);
    ldr_fl.code_ok = 0;
}

/* an area list (as routine 75): 0 when the CRC over the areas ends on the expected value */
uint16 ldr_fl_crc_areas(huge_uint16 *q) /* 430069: 0x0B358; name inferred */
{
    sint16 n;
    uint16 expect;
    expect = *q++;
    n = *q++;
    do {
        ldr_fl_crc_bytes(ldr_fl_area_addr(q), ldr_fl_area_addr(q + 2));
        q += 4;
    } while (n-- > 1);
    return ldr_fl.crc.w - expect;
}

/* continue the CRC over the bytes from p to last */
void ldr_fl_crc_bytes(huge_uint8 *p, huge_uint8 *last) /* 430069: 0x0B3B2; name inferred */
{
    do {
        _srvwdt();
        ldr_fl.crc.w = ldr_f800.crc_tab[(uint8)(*p ^ ldr_fl.crc.b[0])] ^ ldr_fl.crc.b[1];
        p++;
    } while (p <= last);
}

/* an address in two memory words (offset, segment); flash addresses go to the command window */
huge_uint8 *ldr_fl_area_addr(huge_uint16 *q) /* 430069: 0x0B3E0; name inferred */
{
    uint16 seg;
    uint16 off;
    off = *q++;
    seg = *q;
    if (ldr_fl_kind(_mkhp(off, seg)) == LDR_FL_ADDR_FLASH) {
        seg &= 7;
        seg |= LDR_FL_WINDOW;
    }
    return _mkhp(off, seg);
}

/* a 24-bit address in three request bytes (segment, offset high, offset low), placed by mode */
huge_uint8 *ldr_fl_addr(const uint8 *p, uint16 mode) /* 430069: 0x0B418; name inferred */
{
    uint16 seg;
    uint16 off;
    seg = p[0];
    off = (uint16)p[1] << 8 | p[2];
    if (mode == LDR_FL_ADDR_RAM) {
        seg &= 3;
        seg += 1;
    }
    if (mode == LDR_FL_ADDR_LOCAL) {
        seg = 0;
        off &= 0x0FFF;
        off |= 0x8000;
    }
    if (mode == LDR_FL_ADDR_AUTO)
        mode = ldr_fl_kind(_mkhp(off, seg));
    if (mode == LDR_FL_ADDR_FLASH) {
        seg &= 7;
        seg |= LDR_FL_WINDOW;
    }
    return _mkhp(off, seg);
}

/* LDR_FL_ADDR_RAM for segments 1-4, LDR_FL_ADDR_LOCAL for 0x8000-0x8FFF, otherwise LDR_FL_ADDR_FLASH */
uint16 ldr_fl_kind(huge_uint8 *a) /* 430069: 0x0B474; name inferred */
{
    uint16 kind;
    uint16 seg;
    uint16 o;
    kind = LDR_FL_ADDR_FLASH;
    o = _sof(a) - 0x8000;
    seg = ((uint16 *)&a)[1];
    if (seg != 0) {
        if (seg <= 4)
            kind = LDR_FL_ADDR_RAM;
    } else if (o < 0x1000)
        kind = LDR_FL_ADDR_LOCAL;
    return kind;
}

/* in routine 117's RAM image after its code: its variables (erased in the image), then the CRC of each single bit */
struct ldr_fl_state ldr_fl = {          /* 430069: 0x0B4A8; name inferred */
    0xFFFF, {0xFFFF}, 0xFFFF, (huge_uint8 *)0xFFFFFFFF
};
const uint16 ldr_fl_basis[8] = {        /* 430069: 0x0B4B2; name inferred */
    GEN_ldr_fl_basis
};
#pragma c166cc iramld off
#pragma c166cc nofark off
#pragma c166cc lcallst off

extern volatile uint16 SP_FE12;
void ldr_ram_restore(void);
void ldr_ram_restore_end(void);

#pragma c166cc run E000
/* routine 121: once routine 120 left the SSC buffer word equal to the LOADER_RAM word at 0x96, copy
 * ldr_ram_restore out of LOADER_RAM and run it there */
void ldr_loader_ram_exec(void) /* 430069: 0x0B52A; name inferred */
{
    if (ldr_ssc_buf.word != ldr_ram_word_96) {
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    {
        uint8 *d = ldr_reloc;
        const uint8 *s = (const uint8 *)ldr_ram_restore;
        uint16 c = (uint16)ldr_ram_restore_end - (uint16)ldr_ram_restore;
        while (c--)
            *d++ = *s++;
    }
    ((void (*)(void))ldr_reloc)();
}

/* run from ldr_reloc: put the shadowed first 0x96 bytes back into LOADER_RAM and return to its start (the return
 * address on the stack becomes LOADER_RAM) */
void ldr_ram_restore(void) /* 430069: 0x0B562; name inferred */
{
    {
        uint8 *d = ldr_ram;
        const uint8 *s = ldr_ssc_buf.data;
        uint16 c = LDR_RAM_SHADOW;
        while (c--)
            *d++ = *s++;
    }
    *(uint16 *)SP_FE12 = (uint16)ldr_ram;
}

/* the end of ldr_ram_restore (its size) */
void ldr_ram_restore_end(void) /* 430069: 0x0B584; name inferred */
{
}

/* ---- routine 122: flash program (Infineon/AM29F, 430069: 0x0B586) */
#define ldr_122_page    ldr_area.page
typedef uint16 (*ldr_122_fn)(huge_uint8 *a, sint16 len);
extern void *const ldr_122_ops[3];

void ldr_flash_program(void);
uint32 ldr_122_addr(uint32 a);
uint16 ldr_122_prog_am(volatile huge_uint8 *d, sint16 n);
void ldr_122_unlock(uint16 cmd);
uint16 ldr_122_prog_ifx(huge_uint8 *d, sint16 n);
void ldr_122_ifx_cmd(sint16 cmd, uint16 seg);

#pragma c166cc lcmpne on
#pragma c166cc lstdirect on
#pragma c166cc run E000
void ldr_flash_program(void) /* 430069: 0x0B586 */
{
    uint16 kind;
    huge_uint8 *a;
    sint16 len;
    len = LDR_RX_LEN - 7;
    if (len == 0)
        return;
    if (len < 0) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    kind = ldr_rx[3];
    if (kind > 3) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    a = _mkhp((ldr_rx[5] << 8) | ldr_rx[6], ldr_rx[4]);
    if (kind == 3)
        a = (huge_uint8 *)ldr_122_addr((uint32)a);
    kind = ldr_rx[3];
    if (kind == 0) {
        a += 0x10000L;
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    if (kind == 1) {
        a += 0x8000L;
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    if (kind == 2) {
        a += 0x200000L;
        IEN = 0;
        ldr_122_unlock(0x90);
        kind = *(huge_uint16 *)0x80000L;
        ldr_122_unlock(0xF0);
        IEN = 1;
        if (kind != 1) {
            ldr_status = 0xD0;
            return;
        }
        kind = 2;
    }
    IEN = 0;
    if (((ldr_122_fn)ldr_122_ops[kind])(a, len) != 0)
        ldr_status = 0xD2;
    IEN = 1;
}

uint32 ldr_122_addr(uint32 a) /* 430069: 0x0B660 */
{
    uint32 b;
    uint16 kind;
    kind = 0;
    b = a - 0x10000UL;
    if (b >= 0x40000UL) {
        kind = 1;
        b = a - 0x8000UL;
        if (b >= 0x1000UL) {
            kind = 2;
            b = 0x7FFFFUL;
            b &= a;
        }
    }
    ldr_rx[3] = kind;
    return b;
}

uint16 ldr_122_prog_am(volatile huge_uint8 *d, sint16 n) /* 430069: 0x0B6A4 */
{
    uint8 *s;
    auto uint8 w[2];
    s = &ldr_rx[7];
    if (_sof(d) & 1) {
        d--;
        s--;
        *s = *d;
        n++;
    }
    do {
        w[0] = *s++;
        w[1] = *s++;
        if (n < 2)
            w[1] = *(huge_uint16 *)d >> 8;
        ldr_122_unlock(0xA0);
        BUSACT1 = 1;
        *(huge_uint16 *)d = *(uint16 *)w;
        BUSACT1 = 0;
        T5_FE46 = 0;
        do {
            _srvwdt();
        } while (*d != *d && T5_FE46 < 100);
        ldr_122_unlock(0xF0);
        if (*(huge_uint16 *)d != *(uint16 *)w)
            return 1;
        d += 2;
    } while ((n -= 2) > 0);
    return 0;
}

void ldr_122_unlock(uint16 cmd) /* 430069: 0x0B74A */
{
    huge_uint16 *p;
    BUSACT1 = 1;
    p = (huge_uint16 *)0x20AAAAL;
    *p = 0xAA;
    *(huge_uint16 *)0x205554L = 0x55;
    *p = cmd;
    BUSACT1 = 0;
}

uint16 ldr_122_prog_ifx(huge_uint8 *d, sint16 n) /* 430069: 0x0B774 */
{
    sint16 i;
    uint16 seg;
    uint16 off;
    uint8 *s;
    seg = ((uint16 *)&d)[1];
    off = ((uint16 *)&d)[0];
    s = &ldr_rx[7];
    do {
        i = 0;
        do {
            ldr_122_page[i] = *(huge_uint8 *)_mkhp((0xFFC0 & off) + i, seg);
        } while (i++ != 0x3F);
        i = 0x3F & off;
        do {
            ldr_122_page[i] = *s++;
            n--;
        } while (i++ != 0x3F && n > 0);
        ldr_122_ifx_cmd(0x50, seg);
        off &= 0xFFC0;
        i = (uint16)ldr_122_page;
        *(huge_uint16 *)_mkhp(off, seg) = *(uint16 *)i;
        i += 2;
        do {
            *(huge_uint16 *)_mkhp(0xA0F2, seg) = *(uint16 *)i;
            i += 2;
        } while (i != (uint16)&ldr_122_page[0x3E]);
        ldr_122_ifx_cmd((sint16)0x80A0, seg);
        *(huge_uint16 *)_mkhp(off, seg) = *(uint16 *)i;
        T5_FE46 = 0;
        do {
            _srvwdt();
            ldr_122_ifx_cmd(0xFA, seg);
        } while ((*(volatile huge_uint16 *)_mkhp(0, seg) & 1) && T5_FE46 < 100);
        i = 0;
        do {
            if (ldr_122_page[i] != *(huge_uint8 *)_mkhp(off, seg))
                return 1;
            off++;
        } while (i++ != 0x3F);
        if (off == 0)
            seg++;
    } while (n > 0);
    return 0;
}

void ldr_122_ifx_cmd(sint16 cmd, uint16 seg) /* 430069: 0x0B874 */
{
    huge_uint16 *p;
    huge_uint16 *q;
    p = _mkhp(0xAAAA, seg);
    if (cmd < 0) {
        q = _mkhp(0x5554, seg);
        *p = 0xAA;
        *q = 0x55;
    }
    *p = cmd;
}

void *const ldr_122_ops[3] = { /* 430069: 0x0B8A2 */
    (void *)ldr_122_prog_ifx,
    0,
    (void *)ldr_122_prog_am
};
#pragma c166cc lcmpne off
#pragma c166cc lstdirect off

/* ---- routine 127: ports to their run state, then (once) three SSC device blocks */
extern volatile uint16 DP2_FFC2, DP3_FFC6, DP4_FFCA, DP6_FFCE, DP7_FFD2, DP8_FFD6;
extern volatile uint16 ESFR_F1C4;      /* an extended SFR (EXTR) (name inferred) */
extern volatile uint16 T5_FE46;
extern uint16 i_F80A;                   /* 0 until the SSC device blocks have been sent */
extern volatile bit P2_FFC0_0;
void ldr_ports_and_ssc_init(void);
extern const uint8 ldr_ssc_init_a[7], ldr_ssc_init_b[7], ldr_ssc_init_c[8];

#pragma c166cc run E000
void ldr_ports_and_ssc_init(void) /* 430069: 0x0B978; name inferred */
{
    uint16 t0;
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    P2_FFC0 = 0x003E;
    DP2_FFC2 = 0x1FFF;
    P3_FFC4 = 0xA610;
    DP3_FFC6 = 0xA618;
    P4_FFC8 = 0x0080;
    DP4_FFCA = 0x0090;
    P6_FFCC = 0x0040;
    DP6_FFCE = 0x00E0;
    P7_FFD0 = 0x0003;
    DP7_FFD2 = 0x00AF;
    P8_FFD4 = 0x00B7;
    DP8_FFD6 = 0x00B7;
    CCM6_FF26 = 0x0058;
    ldr_adc_mux = CCM6_FF26;
    ssc_device_word = 0x7C0F;
    ESFR_F1C4 = 0x00CF;
    if (i_F80A == 0) {
        t0 = T5_FE46;
        while ((uint16)(T5_FE46 - t0) <= 0x1E)
            ;
        svc_ssc_block(0x85, ldr_ssc_init_a, (uint8 *)0xF80C);
        svc_ssc_block(0x85, ldr_ssc_init_b, 0);
        svc_ssc_block(0x85, ldr_ssc_init_c, 0);
        i_F80A++;
    }
    P2_FFC0_0 = 1;
}

/* in routine 127's RAM image, after its code: the three SSC device blocks (names inferred) */
const uint8 ldr_ssc_init_a[7] = {  /* 430069: 0x0BA1E */
    GEN_ldr_ssc_init_a
};
const uint8 ldr_ssc_init_b[7] = {  /* 430069: 0x0BA25 */
    GEN_ldr_ssc_init_b
};
const uint8 ldr_ssc_init_c[8] = {  /* 430069: 0x0BA2C */
    GEN_ldr_ssc_init_c
};

/* ---- routine 123: read memory at a request address in one of four address modes */
#define LDR_MODE_SEG1   0               /* request byte 3: segment = (byte 4 & 3) + 1 (name inferred) */
#define LDR_MODE_IRAM   1               /* 12-bit offset in 0x8000-0x8FFF of segment 0 (name inferred) */
#define LDR_MODE_EXT    2               /* external device: segment | 8 (name inferred) */
#define LDR_MODE_ANY    3               /* direct; out of the flash/RAM windows it becomes LDR_MODE_EXT (name inferred) */
void ldr_mem_mode_read(void);
huge_uint8 *ldr_addr_123(const uint8 *q);

#pragma c166cc run E000
/* routine 123: n bytes (request bytes 7-8, at most 252) from the address in request bytes 4-6 (mode in byte 3) */
void ldr_mem_mode_read(void) /* 430069: 0x0B8A8; name inferred */
{
    uint16 n;
    uint8 *d;
    huge_uint8 *s;
    if (LDR_RX_LEN != 9) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (ldr_rx[3] > LDR_MODE_ANY) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    s = ldr_addr_123(&ldr_rx[4]);
    n = ldr_rx[7] << 8 | ldr_rx[8];
    if (n == 0)
        return;
    if (n > 0xFC) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    d = LDR_TX_DATA;
    do {
        *d = *s;
        s++;
        d++;
        LDR_TX_LEN++;
        n--;
    } while (n);
}

/* the address of request bytes q[0] (segment) and q[1..2] (offset, big-endian) in the request's mode */
huge_uint8 *ldr_addr_123(const uint8 *q) /* 430069: 0x0B922; name inferred */
{
    uint16 seg;
    uint16 mode;
    uint16 off;
    seg = q[0];
    off = q[1] << 8 | q[2];
    mode = ldr_rx[3];
    if (mode == LDR_MODE_SEG1) {
        seg &= 3;
        seg += 1;
    }
    if (mode == LDR_MODE_IRAM) {
        seg = 0;
        off &= 0x0FFF;
        off += 0x8000;
    }
    if (mode == LDR_MODE_ANY && (seg > 4 || (seg == 0 && (uint16)(off - 0x8000) >= 0x1000)))
        mode = LDR_MODE_EXT;
    if (mode == LDR_MODE_EXT) {
        seg &= 7;
        seg |= 8;
    }
    return _mkhp(off, seg);
}

/* ---- routine 74: check the word sum of a memory range against the long stored after it */
void ldr_mem_wordsum_verify(void);
void ldr_sum_74(huge_uint16 *p, huge_uint16 *e);
huge_uint16 *ldr_addr_74(const uint8 *q);

#pragma c166cc run E000
/* routine 74: range from the addresses in request bytes 4-6 and 7-9 (mode in byte 3, as routine 123) */
void ldr_mem_wordsum_verify(void) /* 430069: 0x09046; name inferred */
{
    huge_uint16 *s;
    huge_uint16 *e;
    if (LDR_RX_LEN != 10) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (ldr_rx[3] > LDR_MODE_ANY) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    s = ldr_addr_74(&ldr_rx[4]);
    e = ldr_addr_74(&ldr_rx[7]);
    if (((_sof(s) | _sof(e)) & 1) || !(s < e)) {
        ldr_status = LDR_STATUS_ALIGN;
        return;
    }
    ldr_sum_74(s, e);
}

/* reply byte 3 = 1 when the word sum of [p, e) differs from the long whose low word is at e and high word after it */
void ldr_sum_74(huge_uint16 *p, huge_uint16 *e) /* 430069: 0x090C0; name inferred */
{
    uint32 sum;
    sum = 0;
    do {
        _srvwdt();
        sum += *p;
        p++;
    } while (p < e);
    LDR_TX_LEN = 4;
    p++;
    if ((*e | (uint32)*p << 16) != sum)
        ldr_tx[3] = 1;
}

/* as ldr_addr_123 */
huge_uint16 *ldr_addr_74(const uint8 *q) /* 430069: 0x0910A; name inferred */
{
    uint16 seg;
    uint16 mode;
    uint16 off;
    seg = q[0];
    off = q[1] << 8 | q[2];
    mode = ldr_rx[3];
    if (mode == LDR_MODE_SEG1) {
        seg &= 3;
        seg += 1;
    }
    if (mode == LDR_MODE_IRAM) {
        seg = 0;
        off &= 0x0FFF;
        off += 0x8000;
    }
    if (mode == LDR_MODE_ANY && (seg > 4 || (seg == 0 && (uint16)(off - 0x8000) >= 0x1000)))
        mode = LDR_MODE_EXT;
    if (mode == LDR_MODE_EXT) {
        seg &= 7;
        seg |= 8;
    }
    return _mkhp(off, seg);
}

/* ---- routine 10: pulse-width and ADC measurement on P3.6 / P3.3 */
extern volatile bit P3_FFC4_3, P3_FFC4_6;
void ldr_p36_pulse_adc_meas(void);
void ldr_blk10_wait(void);
void ldr_blk10_adc(uint8 *dst);

#pragma c166cc run E000
/* routine 10: wait for P3.6 high/low pulse with T3 and capture three ADC channel 14 samples */
void ldr_p36_pulse_adc_meas(void) /* 430069: 0x08788; name inferred */
{
    uint16 t;
    if (LDR_RX_LEN != 3) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    T5_FE46 = 0;
    ldr_blk10_wait();
    T3CON_FF42 = 0x005C;
    T3_FE42 = 0;
    do {
        _srvwdt();
    } while (!P3_FFC4_6 && T5_FE46 < 100);
    do {
        _srvwdt();
    } while (P3_FFC4_6 && T5_FE46 < 100);
    t = T3_FE42;
    ldr_tx[7] = t >> 8;
    ldr_tx[8] = t;
    ldr_blk10_adc(&ldr_tx[3]);
    t = T5_FE46 + 2;
    while (t >= T5_FE46)
        ;
    ldr_blk10_adc(&ldr_tx[5]);
    ldr_blk10_wait();
    ldr_blk10_adc(&ldr_tx[9]);
    if (T5_FE46 >= 100) {
        ldr_status = 0xF0;
        return;
    }
    LDR_TX_LEN = 11;
}

/* mirror !P3.6 onto P3.3 until it stays high for 0x12 ticks of T3 (or T5 timeout) */
void ldr_blk10_wait(void) /* 430069: 0x08828; name inferred */
{
    T3CON_FF42 = 0x0044;
    T3_FE42 = 0;
    do {
        P3_FFC4_3 = !P3_FFC4_6;
        _srvwdt();
        if (!P3_FFC4_3)
            T3_FE42 = 0;
    } while (T3_FE42 < 0x12 && T5_FE46 < 100);
    P3_FFC4_3 = 0;
}

/* read 10-bit ADC channel 14 big-endian into dst[0..1] */
void ldr_blk10_adc(uint8 *dst) /* 430069: 0x08858; name inferred */
{
    ADCON_FFA0 = ADCON_START | 14;
    while (ADBSY)
        ;
    dst[0] = (ADDAT_FEA0 >> 8) & 3;
    dst[1] = ADDAT_FEA0;
}

/* ---- routine 6: timed pin toggle driven by CAPCOM channel 13 (T1) */
extern void *ldr_cc13_hook;             /* 430069: 0xF802 (name inferred) */
extern volatile uint16 CC13_FE9A, CCM3_FF58, CC13IC_FF92;
extern volatile bit CC13IC_FF92_6;
void ldr_cc13_pin_toggle(void);
void ldr_blk6_stop(void);
void ldr_blk6_isr(void);

#pragma c166cc run E000
/* routine 6: configure pin access and optionally start CC13 periodic toggling */
void ldr_cc13_pin_toggle(void) /* 430069: 0x086A8; name inferred */
{
#pragma c166cc widprot
    if (LDR_RX_LEN != 6) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (svc_make_sfr_access(ldr_rx[3], ldr_area.blk6.pin.read) == 0) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    ldr_area.blk6.saved_level = ((ldr_pin_get)ldr_area.blk6.pin.read)();
    ldr_area.blk6.saved_dir = ((ldr_pin_get)ldr_area.blk6.pin.dir_read)();
    ldr_area.blk6.level = 0;
    if (ldr_rx[5] == 0) {
        if (ldr_rx[4] == 0)
            return;
        ldr_area.blk6.level++;
    }
    ((ldr_pin_set)ldr_area.blk6.pin.write)(ldr_area.blk6.level);
    ((ldr_pin_set)ldr_area.blk6.pin.dir_write)(1);
    if (ldr_rx[4] == 0 || ldr_rx[5] == 0)
        return;
    ldr_area.blk6.cur = ldr_rx[5];
    ldr_area.blk6.xor_val = ldr_rx[4] ^ ldr_area.blk6.cur;
    ldr_cc13_hook = (void *)ldr_blk6_isr;
    T6_FE48 = CAPREL_FE4A;
    CC13_FE9A = ldr_rx[5] + T1_FE52;
    _bfld(CCM3_FF58, 0x00F0, 0x00C0);
    CC13IC_FF92 = 0x0048;
    ldr_hook = (void *)ldr_blk6_stop;
}

/* stop CC13 toggle and restore original pin level and direction */
void ldr_blk6_stop(void) /* 430069: 0x0874E; name inferred */
{
    CC13IC_FF92_6 = 0;
    ((ldr_pin_set)ldr_area.blk6.pin.write)(ldr_area.blk6.saved_level);
    ((ldr_pin_set)ldr_area.blk6.pin.dir_write)(ldr_area.blk6.saved_dir);
}

/* CC13 ISR: toggle pin level and schedule next compare tick */
void ldr_blk6_isr(void) /* 430069: 0x08766; name inferred */
{
    ldr_area.blk6.level ^= 1;
    ((ldr_pin_set)ldr_area.blk6.pin.write)(ldr_area.blk6.level);
    ldr_area.blk6.cur ^= ldr_area.blk6.xor_val;
    CC13_FE9A += ldr_area.blk6.cur;
}

/* ---- routine 1: compute ASC0 baud-rate reload value and divider flag */
extern uint16 ldr_baud_reload;          /* 430069: 0xF804 (name inferred) */
extern uint16 ldr_baud_div;             /* 430069: 0xF806 (name inferred) */
extern volatile uint16 MDH_FE0C;
void ldr_asc0_baud_calc(void);

#pragma c166cc run E000
/* routine 1: compute best ASC0 baud reload from big-endian target in request bytes 4..5 */
void ldr_asc0_baud_calc(void) /* 430069: 0x085CE; name inferred */
{
    uint16 baud, r2, r1, q1, q2, *p;
    if (LDR_RX_LEN != 8) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    p = (uint16 *)&ldr_rx[4];
    baud = _rol(*p, 8);
    if (baud > 0x24F8 || baud <= 9) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    q1 = 0x24F8U / baud - 1;
    r1 = MDH_FE0C;
    q2 = 0xC350U / baud - 1;
    r2 = MDH_FE0C;
    if (r1 > (baud >> 1)) {
        q1++;
        r1 = baud - r1;
    }
    if (r2 > (baud >> 1)) {
        q2++;
        r2 = baud - r2;
    }
    ldr_baud_reload = q1;
    ldr_baud_div = 0;
    if (r1 > (r2 >> 1) + r2) {
        ldr_baud_reload = q2;
        ldr_baud_div++;
    }
}

/* ---- routine 79: 4-pin pulse test with SSC device readback */
extern uint8 ldr_rx_pins[];             /* 430069: 0xF604; request bytes 4..8: five pin bit addresses (name inferred) */
void ldr_four_pin_pulse_ssc(void);
void ldr_79_pulse(uint16 mask);
uint16 ldr_79_ssc_read(void);
void ldr_79_ssc_sync(void);

#pragma c166cc run E000
/* routine 79: build 5 pin stubs, pulse 4 pins in mask/individual patterns, read SSC status before and after */
void ldr_four_pin_pulse_ssc(void) /* 430069: 0x09B5E; name inferred */
{
    sint16 i;
    uint16 mask;
    if (LDR_RX_LEN != 10) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    i = 0;
    do {
        if (svc_make_sfr_access(ldr_rx_pins[i], (uint16 *)&ldr_area.blk79.pins[i]) == 0) {
            ldr_status = LDR_STATUS_RANGE;
            return;
        }
    } while (i++ < 4);
    memset(&ldr_area.blk79.buf_word, 0, 8);
    ldr_area.blk79.buf_word = ssc_device_word;
    _bfld(T01CON_FF50, 0x00FF, 0x0040);
    ldr_79_pulse(0);
    ldr_tx[3] = (uint8)ldr_79_ssc_read();
    if (ldr_status != LDR_STATUS_OK)
        return;
    mask = ldr_rx[9] & 0x000F;
    ldr_79_pulse(mask);
    for (i = 1; i <= 8; i <<= 1) {
        if ((i & mask) == 0)
            ldr_79_pulse(i);
    }
    ldr_tx[4] = (uint8)ldr_79_ssc_read();
    if (ldr_status == LDR_STATUS_OK)
        LDR_TX_LEN = 5;
}

/* drive pins 1..4 per inverted mask, sync SSC and wait 1500 T0 ticks, then release all high */
void ldr_79_pulse(uint16 mask) /* 430069: 0x09C1A; name inferred */
{
    struct ldr_pin_stub *p;
    p = ldr_area.blk79.pins + 1;
    do {
        ((ldr_pin_set)p->write)(1 ^ mask);
        p++;
        mask >>= 1;
    } while (mask != 0);
    ldr_79_ssc_sync();
    T0_FE50 = 0;
    while (T0_FE50 < 1500)
        ;
    p = ldr_area.blk79.pins + 1;
    do {
        ((ldr_pin_set)p->write)(1);
        p++;
    } while (p <= ldr_area.blk79.pins + 4);
    ldr_79_ssc_sync();
    T0_FE50 = 0;
    while (T0_FE50 < 1500)
        ;
}

/* shift a 0x5A sync frame through SSC on pin 0 and capture the requested byte */
uint16 ldr_79_ssc_read(void) /* 430069: 0x09C7A; name inferred */
{
    uint16 idx, count, val;
    svc_ssc_select(0x0017, 0xCF07);
    idx = ldr_rx[3];
    count = idx >> 4;
    idx &= 0x000F;
    if (idx == 0 || count < idx) {
        ldr_status = LDR_STATUS_RANGE;
        return 0;
    }
    ((ldr_pin_set)ldr_area.pin0.write)(0);
    svc_ssc_transfer(0x005A);
    do {
        if (--idx == 0)
            val = SSCRB_F0B2;
        svc_ssc_transfer(0);
    } while (--count != 0);
    ((ldr_pin_set)ldr_area.pin0.write)(1);
    if (SSCCON_FFB2_10 || (uint8)SSCRB_F0B2 != 0x5A)
        ldr_status = 0xFA;
    return val;
}

/* push ssc_device_word to the SSC device if it changed */
void ldr_79_ssc_sync(void) /* 430069: 0x09CF4; name inferred */
{
    if (ldr_area.blk79.buf_word != ssc_device_word) {
        ldr_area.blk79.buf_word = ssc_device_word;
        svc_ssc_block(3, (const uint8 *)&ldr_area.blk79.buf_word, 0);
    }
}

/* ---- routine 23 (0x08874, 84 B): configure PWM channel 3 duty from ldr_rx[3] ---- */
extern volatile uint16 PP3_F03E, PW3_FE36, PT3_F036;
extern volatile bit P7_FFD0_3;

#pragma c166cc run E000
void ldr_pwm3_duty_set(void) /* 430069: 0x08874; name inferred */
{
    if (LDR_RX_LEN != 4) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    PP3_F03E = 0x12BF;
    PW3_FE36 = (uint16)((uint32)ldr_rx[3] * 0x12C0U / 0x00FFU);
    PT3_F036 = 0;
    _bfld(PWMCON0_FF30, 0x0088, 0x0008);
    PWMCON1_FF32 |= 0x0008;
    P7_FFD0_3 = 1;
}

/* ---- routine 36 (0x08BA2, 452 B): CC13-driven multi-pin pulse sequence playback ---- */
void ldr_36_stop(void);
void ldr_36_isr(void);
uint16 ldr_36_pin(uint16 bitaddr, uint16 mode);

#pragma c166cc run E000
#pragma c166cc widprot
void ldr_cc13_pin_seq_play(void) /* 430069: 0x08BA2; name inferred */
{
    uint16 end, start;

    if (LDR_RX_LEN != 5) {
        ldr_status = LDR_STATUS_LENGTH;
        return;
    }
    if (ldr_dump_valid != LDR_DUMP_VALID) {
        ldr_status = LDR_STATUS_SEQUENCE;
        return;
    }
    start = ldr_rx[3] - 1;
    end = ldr_rx[4] - 1;
    if (end >= ldr_dump_count || start > end) {
        ldr_status = LDR_STATUS_RANGE;
        return;
    }
    ldr_area.blk36.first = &ldr_dump_list[start];
    ldr_area.blk36.last = &ldr_dump_list[end];
    ldr_area.blk36.cur = 0;
    memset(ldr_area.blk36.seen, 0, 0x80);
    ldr_cc13_hook = (void *)ldr_36_isr;
    T6_FE48 = CAPREL_FE4A;
    _bfld(CCM3_FF58, 0x00F0, 0x00C0);
    CC13_FE9A = T1_FE52 + 1;
    CC13IC_FF92 = 0x0048;
    ldr_hook = (void *)ldr_36_stop;
}
#pragma c166cc widprot off

void ldr_36_stop(void) /* 430069: 0x08C46; name inferred */
{
    struct ldr_dump_entry *p;

    CC13IC_FF92_6 = 0;
    p = ldr_area.blk36.first;
    do {
        if (p->pad != 0)
            ldr_36_pin(p->page, p->pad);
        p++;
    } while (p <= ldr_area.blk36.last);
}

void ldr_36_isr(void) /* 430069: 0x08C6E; name inferred */
{
    struct ldr_dump_entry *p;
    uint16 period, pin, high;
#pragma c166cc wload67

    if (ldr_area.blk36.cur == 0) {
        p = ldr_area.blk36.first;
        ldr_area.blk36.phase = 0;
        ldr_area.blk36.cur = p;
        do {
            pin = p->page;
            p->pad = (uint16)(ldr_area.blk36.seen[pin] ? 0 : ldr_36_pin(pin, 3));
            ldr_area.blk36.seen[pin] = 1;
            p++;
        } while (p <= ldr_area.blk36.last);
    }
    do {
        p = ldr_area.blk36.cur;
        pin = p->page;
        period = p->addr_hi;
        high = p->addr_lo;
        if (ldr_area.blk36.phase == 0 && high != 0) {
            ldr_36_pin(pin, 2);
            if (period != 0) {
                if (high < period)
                    ldr_area.blk36.phase++;
                period = high;
            }
        } else {
            ldr_36_pin(pin, 3);
            period -= high;
            ldr_area.blk36.phase = 0;
        }
        CC13_FE9A += period;
        if (ldr_area.blk36.phase == 0)
            ldr_area.blk36.cur++;
        if (ldr_area.blk36.cur > ldr_area.blk36.last) {
            CC13IC_FF92_6 = 0;
            period = 1;
        }
    } while (period == 0);
#pragma c166cc wload67 off
}

uint16 ldr_36_pin(uint16 bitaddr, uint16 mode) /* 430069: 0x08D20; name inferred */
{
    uint16 ret;

    svc_make_sfr_access(bitaddr, ldr_area.blk36.pin.read);
    ret = 1;
    if (((ldr_pin_get)ldr_area.blk36.pin.dir_read)() != 0)
        ret = ((ldr_pin_get)ldr_area.blk36.pin.read)() | 2;
    ((ldr_pin_set)ldr_area.blk36.pin.write)(mode);
    ((ldr_pin_set)ldr_area.blk36.pin.dir_write)(mode >> 1);
    return ret;
}
