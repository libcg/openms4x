/* loader_ssc.c - boot sector, serial loader module: the services the RAM blocks call through the loader service
 * table (SFR bit access routines, SSC set-up, word and block transfers) */
#include "ms43.h"

#pragma c166cc dpp 0 0
#pragma c166cc dpp 2 2

extern volatile uint16 SSCTB_F0B0, SSCRB_F0B2, SSCCON_FFB2, T5_FE46, CCM6_FF26, WDT_FEAE;
extern volatile bit SSCTIR_FF72_7, SSCRIR_FF74_7, CCM6_FF26_6;
#define SSCTB       SSCTB_F0B0          /* SSC transmit buffer */
#define SSCRB       SSCRB_F0B2          /* SSC receive buffer */
#define SSCCON      SSCCON_FFB2         /* SSC control; 0x0F00 are the error flags */
#define SSC_ERRORS  0x0F00
#define T5          T5_FE46
#define SSCTIR      SSCTIR_FF72_7       /* SSC transmit interrupt request */
#define SSCRIR      SSCRIR_FF74_7       /* SSC receive interrupt request */
#define CCM6_ACC26  CCM6_FF26_6         /* CC26 mode bit; its state is copied to the external device at 0xC000 (name inferred) */
extern volatile uint16 x_C000;          /* 430069: 0xC000; external register the loader mirrors CCM6 into (name inferred) */
extern volatile uint8 WDT_lo_FEAE;      /* low byte of the watchdog timer (name inferred) */
extern uint8 ldr_status;                /* 430069: 0xF702; loader reply status (name inferred) */
#define LDR_STATUS_SSC_ERR 0xFD          /* the SSC transfer failed (name inferred) */

#define SSC_BLOCK_LEN   8               /* words of one block: 7 data bytes and the checksum */
#define SSC_FAILED      10000           /* transfer index that marks a failed block (name inferred) */

extern volatile uint16 T6_FE48, CAPREL_FE4A;
#define T6          T6_FE48             /* timer T6: the loader's time base */
#define CAPREL      CAPREL_FE4A         /* T6 reload value */
extern volatile bit PSW_FF10_1;
#define PSW_C       PSW_FF10_1          /* PSW carry flag: carry or borrow of the operation before it */

/* ---- SFR bit access routines: the loader builds small routines in RAM that read or write one SFR bit, for the
 * RAM blocks that cannot address SFRs by number */
#define SFR_WORD(n)     ((n) << 1)          /* map entry: bit-addressable SFR word n (0xFF00 + 2n) */
#define SFR_DIRECT      1                   /* map entry flag: the bit number is taken from the address */
const uint16 sfr_access_map[16] = {         /* 430069: 0x8020 (flash 0x08020 through DPP2); per 8 bit addresses:
                                             * the SFR word, 0 for no access (name inferred) */
    0, 0, 0, 0,
    SFR_WORD(0xE0), SFR_WORD(0xE0), SFR_WORD(0xE2), SFR_WORD(0xE2),
    SFR_WORD(0xE4), SFR_WORD(0x93) | SFR_DIRECT, 0, 0,
    SFR_WORD(0xE6), SFR_WORD(0x00) | SFR_DIRECT, SFR_WORD(0xE8), SFR_WORD(0xEA) | SFR_DIRECT,
};
#define SFR_BITS_MAX    0x80                /* bit addresses the map covers */
#define SFR_CCM6        0x93                /* CCM6 (0xFF26): its writes are mirrored to x_C000 */
/* instruction words of the built routines (C166 encodings) */
#define INS_MOV_R4_0    0x04E0              /* mov r4, #0 */
#define INS_MOV_R4_1    0x14E0              /* mov r4, #1 */
#define INS_BMOV        0x004A              /* bmov, the bit addresses follow */
#define INS_R4_BITOFF   0x00F4              /* r4 as a bit offset */
#define INS_BMOV_R12    0xFC4A              /* bmov <bit>, r12.0 */
#define INS_MOV_MEM_CCM6 0x93F6             /* mov [mem], CCM6 */
#define INS_RET         0x00CB              /* ret */
#define SFR_ROUTINES_LEN 0x12               /* bytes of the read and write routines of one SFR */

/* build at code the routines that read (code[0]) and write (code[4]) the bit at bit address bitaddr, and for
 * the high byte of the SFR word at code[9]; returns 0 when the address has no SFR bit */
uint16 loader_make_sfr_access(uint16 bitaddr, uint16 *code) /* 430069: 0x083E8; name inferred */
{
    uint16 sfr;

    if (bitaddr < SFR_BITS_MAX) {
        sfr = sfr_access_map[bitaddr >> 3];
        if (sfr != 0)
            goto build;
    }
    return 0;
build:
    sfr >>= 1;
    if (PSW_C)
        bitaddr &= 7;
    bitaddr <<= 12;
    code[0] = INS_MOV_R4_0;
    code[1] = (sfr << 8) | INS_BMOV;
    code[2] = INS_R4_BITOFF | bitaddr;
    code[3] = INS_RET;
    bitaddr >>= 4;
    bitaddr |= sfr;
    code[4] = INS_BMOV_R12;
    code[5] = bitaddr;
    code[6] = INS_RET;
    if (sfr == SFR_CCM6) {
        code[6] = INS_MOV_MEM_CCM6;
        code[7] = 0xC000;
        code[8] = INS_RET;
        code[9] = INS_MOV_R4_1;
        code[10] = INS_RET;
        code[13] = INS_RET;
        return 1;
    }
    {
        uint8 *d;
        const uint8 *s;
        uint16 n;

        d = (uint8 *)code + SFR_ROUTINES_LEN;
        s = (const uint8 *)code;
        n = SFR_ROUTINES_LEN;
        while (n--)
            *d++ = *s++;
    }
    sfr++;
    ((uint8 *)code)[0x15] = sfr;
    ((uint8 *)code)[0x1C] = sfr;
    return 1;
}

extern volatile bit DP3_FFC6_8, DP3_FFC6_9, DP3_FFC6_13, P3_FFC4_8, P3_FFC4_9, P3_FFC4_13;
extern volatile uint16 SSCBR_F0B4;
#define SSCBR       SSCBR_F0B4          /* SSC baud rate reload */
extern uint16 ssc_wait;                 /* 430069: 0xFCC8; T6 ticks loader_ssc_transfer waits after a transfer (name inferred) */
#define SSC_CON_MASTER  0x4000          /* SSCCON: master mode */
#define SSC_CON_PO      0x0040          /* SSCCON: clock idle high */

/* set the SSC pins for master or slave mode and the clock idle level, then load the baud rate and the control
 * word */
void loader_ssc_select(uint16 baud, uint16 con) /* 430069: 0x084A2; name inferred */
{
    uint16 master, idle_high;

    master = SSC_CON_MASTER & con;
    DP3_FFC6_8 = master == 0;
    DP3_FFC6_9 = !DP3_FFC6_8;
    DP3_FFC6_13 = DP3_FFC6_9;
    P3_FFC4_8 = 1;
    P3_FFC4_9 = 1;
    idle_high = SSC_CON_PO & con;
    P3_FFC4_13 = idle_high != 0;
    SSCCON = 0;
    SSCBR = baud;
    SSCCON = con;
    P3_FFC4_13 = 1;
    ssc_wait = baud >> 2;
}


/* send one word over the SSC, wait for the reply, then wait ssc_wait T6 ticks; returns the SSC error flags */
uint16 loader_ssc_transfer(uint16 tx) /* 430069: 0x084DA; name inferred */
{
    uint16 dt, t0;

    SSCRIR = 0;
    SSCTB = tx;
    while (SSCRIR == 0)
        ;
    t0 = T6;
    do {
        dt = t0 - T6;
        if (PSW_C)
            dt += CAPREL;
    } while (dt <= ssc_wait);
    return SSCCON & SSC_ERRORS;
}

/* send a command word and seven bytes, then the XOR checksum, over the SSC, collecting the reply bytes in rx
 * (when not NULL); a timeout, an SSC error or a bad reply checksum sets ldr_status */
void loader_ssc_block(uint16 sum, const uint8 *tx, uint8 *rx) /* 430069: 0x08506; name inferred */
{
    sint16 i;

    loader_ssc_select(0x2F, 0x8F47);
    T5 = 0;
    while (T5 <= 10)
        ;
    i = 0;
    SSCTIR = 0;
    SSCRIR = 0;
    SSCTB = sum;
    CCM6_ACC26 = 0;
    x_C000 = CCM6_FF26;
    do {
        while (SSCTIR == 0)
            ;
        SSCTIR = 0;
        if (i < SSC_BLOCK_LEN - 1) {
            uint16 w;

            w = *tx++;
            SSCTB = w;
            sum ^= w;
        }
        if (i == SSC_BLOCK_LEN - 1)
            SSCTB = sum;
        T5 = 0;
        while (SSCRIR == 0 && T5 <= 2)
            ;
        if (SSCRIR == 0 || (SSCCON & SSC_ERRORS))
            i = SSC_FAILED;
        SSCRIR = 0;
        sum ^= SSCRB << 8;
        if (i != 0 && i < SSC_BLOCK_LEN && rx != 0) {
            *rx = (uint8)SSCRB;
            rx++;
        }
    } while (i++ < SSC_BLOCK_LEN);
    _srvwdt();
    while (WDT_lo_FEAE <= 8)
        ;
    CCM6_ACC26 = 1;
    x_C000 = CCM6_FF26;
    if (i >= SSC_FAILED || (sum >>= 8) != 0)
        ldr_status = LDR_STATUS_SSC_ERR;
}
