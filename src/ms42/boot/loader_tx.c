/* loader_tx.c - MS42 boot loader reply transmission. */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 S0TBUF_FEB0, S0RBUF_FEB2;
extern bit S0RIC_FF6E_7;
#define S0RIR           S0RIC_FF6E_7
extern _near uint8 ldr_tx_buf[];        /* 0110C6: 0x48300 */

/* Send the reply telegram with its checksum; each byte is read back (the line
 * echoes) into the checksum (counterpart of MS43 ldr_fl_tx). */

void n_0B15A(void) /* 0110C6: 0x0B15A */
{
    sint16 i;
    sint16 n;
    uint16 sum;
    i = 0;
    n = ldr_tx_buf[0];
    sum = 0;
    do {
        S0TBUF_FEB0 = ldr_tx_buf[i];
        i++;
        do
            _srvwdt();
        while (!S0RIR);
        S0RIR = 0;
        sum ^= S0RBUF_FEB2;
        ldr_tx_buf[n] = sum;
    } while (i <= n);
}


/* CRC-16, reflected polynomial 0xA001 (CRC-16/ARC), of one byte (counterpart of
 * MS43 crc16_update). */
_far void n_00F0C(const huge_uint8 *p, uint16 *crc) /* 0110C6: 0x00F0C */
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

/* Loader routine: report a CAN object and code in one reply byte. */
void n_0AAE8(uint16 code, uint16 obj) /* 0110C6: 0x0AAE8 */
{
    ldr_tx_buf[0] = 4;
    ldr_tx_buf[3] = obj << 4 | code;
}

void n_0A93C(uint16 code, uint16 obj) /* 0110C6: 0x0A93C */
{
    ldr_tx_buf[0] = 4;
    ldr_tx_buf[3] = obj << 4 | code;
}

extern volatile uint16 ADCON_FFA0, ADDAT_FEA0;
extern volatile bit ADCON_FFA0_8;

/* Loader routine: start ADC channel 14 and store the 10-bit result. */
void n_08740(uint8 *dst) /* 0110C6: 0x08740 */
{
    ADCON_FFA0 = 0x008E;
    while (ADCON_FFA0_8)
        ;
    dst[0] = (ADDAT_FEA0 >> 8) & 3;
    dst[1] = ADDAT_FEA0;
}

extern bit PSW_FF10_1;
#define PSW_C           PSW_FF10_1

extern _near uint8  ldr_rx[];           /* 0110C6: 0x48200 */
extern _near uint8  ldr_status;         /* 0110C6: 0x48302 */
extern _near uint8  ldr_code_buf[];     /* 0110C6: 0x49000 */
extern _near uint16 ldr_fl_len;         /* 0110C6: 0x49800 */
extern _near huge_uint16 *ldr_fl_dst;   /* 0110C6: 0x49802 */
extern _near uint16 ldr_fl_code_ok;     /* 0110C6: 0x49806 */
extern uint16 ldr_fl_buf[];             /* 0110C6: 0xFD00 */

extern uint16 n_0E398(huge_uint16 *src, uint8 *dst, uint16 n);
extern uint16 n_0E3E4(huge_uint16 *dst, const uint16 *src, uint16 n);
extern uint16 n_0E40A(uint16 sector);
extern uint16 n_0E466(huge_uint16 *dst, const uint16 *src, uint16 n);
extern uint16 n_0E530(huge_uint16 *areas, uint16 expect_crc);

/* Dispatch one flash-server command from ldr_rx[2] (counterpart of MS43 ldr_fl_command). */
uint16 n_0AF62(void) /* 0110C6: 0x0AF62 */
{
    uint16 ret;
    uint16 len;
    const uint16 *p;
    uint16 cmd;

    len = ldr_rx[0];
    cmd = ldr_rx[2];
    p = (const uint16 *)&ldr_rx[4];
    ret = 0xFF;

    if (cmd == 0x71) {
        ret = 0xB3;
        if (len == 8) {
            len = _rol(p[1], 8);
            ret = n_0E398((huge_uint16 *)_mkhp(_rol(*p, 8), ldr_rx[3]), &ldr_tx_buf[3], len);
            if (ret == 0xA0)
                ldr_tx_buf[0] += len << 1;
        }
    }
    if (cmd == 0x70) {
        ret = 0xB3;
        len -= 6;
        if (!PSW_C && !(1 & len))
            ret = n_0E3E4((huge_uint16 *)_mkhp(_rol(*p, 8), ldr_rx[3]), p + 1, len >> 1);
    }
    if (cmd == 0x73) {
        ret = 0xB3;
        if (len == 4)
            ret = n_0E40A(ldr_rx[3]);
    }
    if (cmd == 0x74) {
        ret = 0xB3;
        len -= 6;
        if (!PSW_C && !(1 & len))
            ret = n_0E466((huge_uint16 *)_mkhp(_rol(*p, 8), (ldr_rx[3] & 7) + 8), p + 1, len >> 1);
    }
    if (cmd == 0x76) {
        ret = 0xB3;
        if (len == 3) {
            ret = 0x90;
            if (ldr_fl_len != 0)
                ret = n_0E466(ldr_fl_dst, ldr_fl_buf, ldr_fl_len);
        }
    }
    if (cmd == 0x4B) {
        ret = 1;
        while (len >= 9) {
            if (((p[0] >> 8) | p[2]) & 1)
                return 0xB7;
            if (n_0E530((huge_uint16 *)_mkhp((p[1] & 0xFF00) | (uint8)p[2], ((uint8)((uint16)(p[1] & 7))) | 8),
                        *(huge_uint16 *)_mkhp(_rol(*p, 8), ((p[-1] >> 8) & 7) | 8)) != 0)
                ldr_tx_buf[3] |= ret;
            ret <<= 1;
            p += 3;
            len -= 6;
        }
        ret = 0xB3;
        if (len == 3) {
            ldr_tx_buf[0] = 4;
            ret = 0xA0;
        }
    }
    if (cmd == 0x78) {
        ret = 0xB3;
        if (len >= 7 && (1 & len)) {
            ret = (ldr_rx[3] << 8) | ldr_rx[4];
            if ((1 & ret) || ret + len > 0x0805)
                return 0xB0;
            {
                uint8 *d;
                const uint8 *s;
                uint16 k;
                d = ldr_code_buf + ret;
                s = &ldr_rx[5];
                k = len - 5;
                while (k--)
                    *d++ = *s++;
            }
            ldr_fl_code_ok = 1;
            ret = 0xA0;
        }
    }
    if (cmd == 0x79) {
        ret = 0x90;
        if (ldr_fl_code_ok) {
            ((void (*)(void))ldr_code_buf)();
            ret = ldr_status;
        }
    }
    return ret;
}

#if SW_GEN >= 0x0110C6
extern const uint16 ldr_fl_sec_tab[11];      /* 0110C6: 0xE5C2 */
#else
extern const uint16 fl42_E5C2[11];
#define ldr_fl_sec_tab fl42_E5C2
#endif
extern _near uint16 ldr_fl_crc_tab[256];     /* 0110C6: 0xE5E8 */
extern _near uint16 ldr_fl_crc_exp;          /* 0110C6: 0x49808 */
extern void n_0E4D4(uint16 cmd);             /* 0110C6: 0x0E4D4 */
extern uint16 n_0E4FE(uint16 ticks);         /* 0110C6: 0x0E4FE */

/* read n 16-bit words from huge address s into byte buffer d (big-endian) */
uint16 n_0B188(huge_uint16 *s, uint8 *d, uint16 n) /* 0110C6: 0x0B188 */
{
    uint16 w;
    if (n != 0) {
        w = 0x7E;
        if (d == (uint8 *)0xFD00)
            w = 0x80;
        if (n > w)
            return 0xB0;
        if (_sof(s) & 1)
            return 0xB7;
        do {
            w = *s;
            s++;
            d[0] = w >> 8;
            d[1] = w;
            d += 2;
            n--;
        } while (n != 0);
    }
    return 0xA0;
}

/* erase flash sector sec (0..10) using sector-page table at 0xE5C2 */
uint16 n_0B1FA(uint16 sec) /* 0110C6: 0x0B1FA */
{
    volatile huge_uint16 *a;
    if (sec >= 11)
        return 0xB0;
    sec = ldr_fl_sec_tab[sec];
    a = _mkhp(sec << 12, sec >> 4);
    n_0E4D4(0x0080);
    n_0E4D4(0);
    *a = 0x0030;
    if (n_0E4FE(0x2710) == 0)
        return 0xD1;
    return 0xA0;
}

/* compute CRC-16 over a list of (start, end) flash address ranges; returns 0 on match */
uint16 n_0B320(huge_uint16 *q, uint16 crc) /* 0110C6: 0x0B320 */
{
    sint16 n;
    huge_uint8 *p;
    huge_uint8 *last;
    ldr_fl_crc_exp = q[0];
    q++;
    n = *q;
    q++;
    do {
        p = _mkhp(q[0], (q[1] & 7) + 8);
        q += 2;
        last = _mkhp(q[0], (q[1] & 7) + 8);
        q += 2;
        do {
            _srvwdt();
            crc = ldr_fl_crc_tab[(uint8)(*p ^ (uint8)crc)] ^ (crc >> 8);
            p++;
        } while (p <= last);
    } while (--n > 0);
    return crc - ldr_fl_crc_exp;
}

extern volatile uint16 T1_FE52;

/* busy-wait ticks T1 counts while servicing watchdog */
void n_0B5A8(uint16 ticks) /* 0110C6: 0x0B5A8 */
{
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (ticks > T1_FE52);
}
