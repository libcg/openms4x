/* loader_small.c - Small MS42 boot loader routines (identical across all 4 versions). */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 T3CON_FF42, T3_FE42, T1_FE52, SSCTB_F0B0;
extern bit P3_FFC4_3, P3_FFC4_6, SSCRIC_FF74_7;

extern _near uint8 ldr_rx_len;                          /* 0110C6: 0x48200 */
extern _near uint8 ldr_rx_b3;                           /* 0110C6: 0x48203 */
extern _near uint8 ldr_rx_b4;                           /* 0110C6: 0x48204 */
extern _near uint8 ldr_tx_len;                          /* 0110C6: 0x48300 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */
extern _near uint8 ldr_tx_b3;                           /* 0110C6: 0x48303 */

extern void n_0E026(void);                              /* 0110C6: 0x0E026 */
extern void n_0E028(uint16);                            /* 0110C6: 0x0E028 */
extern void n_0E042(uint16, uint16);                    /* 0110C6: 0x0E042 */
extern void n_0E05C(uint8 *, uint16 *);                 /* 0110C6: 0x0E05C */
extern void n_0E1BE(void);                              /* 0110C6: 0x0E1BE */
extern void n_0E212(void);                              /* 0110C6: 0x0E212 */

void ldr_p3_6_mirror_wait(void) /* 0110C6: 0x08710 */
{
    T3CON_FF42 = 0x0044;
    T3_FE42 = 0;
    do {
        if (P3_FFC4_6)
            T3_FE42 = 0;
        P3_FFC4_3 = !P3_FFC4_6;
        _srvwdt();
    } while (T3_FE42 < 0x000C && T1_FE52 < 0x0064);
    P3_FFC4_3 = 0;
}

void ldr_diag_cmd_09672(void) /* 0110C6: 0x09672 */
{
    if (ldr_rx_len != 3) {
        ldr_tx_status = 0xB3;
        return;
    }
    ldr_tx_len = 5;
    n_0E026();
    n_0E1BE();
    n_0E212();
}

void ldr_diag_scan_09698(void) /* 0110C6: 0x09698 */
{
    uint8 *src;
    uint16 *dst;
    uint16 bitmask;
    src = (uint8 *)0xE29E;
    dst = (uint16 *)0xF600;
    bitmask = 1;
    do {
        n_0E05C(src, dst);
        if (*dst != 0)
            ldr_tx_b3 |= (uint8)bitmask;
        src += 4;
        dst += 5;
        bitmask <<= 1;
    } while (src < (uint8 *)0xE2AA);
}

void ldr_ssc_xfer_1(uint16 val) /* 0110C6: 0x09904 */
{
    SSCRIC_FF74_7 = 0;
    SSCTB_F0B0 = val;
    while (!SSCRIC_FF74_7)
        ;
}

void ldr_ssc_xfer_2(uint16 val) /* 0110C6: 0x09FBC */
{
    SSCRIC_FF74_7 = 0;
    SSCTB_F0B0 = val;
    while (!SSCRIC_FF74_7)
        ;
}

void ldr_diag_cmd_09FC8(void) /* 0110C6: 0x09FC8 */
{
    if (ldr_rx_len != 5) {
        ldr_tx_status = 0xB3;
        return;
    }
    if (ldr_rx_b3 == 0x25 || ldr_rx_b3 > 0x26 || ldr_rx_b4 > 7) {
        ldr_tx_status = 0xB0;
        return;
    }
    n_0E042(ldr_rx_b3, ldr_rx_b4);
}

void ldr_diag_cmd_0A2CC(void) /* 0110C6: 0x0A2CC */
{
    if (ldr_rx_len != 3) {
        ldr_tx_status = 0xB3;
        return;
    }
    n_0E028(1);
    n_0E028(0x00FF);
    ldr_tx_len = 7;
}

void ldr_diag_cmd_0A37C(void) /* 0110C6: 0x0A37C */
{
    if (ldr_rx_len != 3) {
        ldr_tx_status = 0xB3;
        return;
    }
    n_0E028(2);
    n_0E028(0x00FF);
    ldr_tx_len = 7;
}

void ldr_diag_cmd_0A42C(void) /* 0110C6: 0x0A42C */
{
    if ((uint16)ldr_rx_len != 7) {
        ldr_tx_status = 0xB3;
        return;
    }
    n_0E028(3);
    n_0E028(0x00FF);
    ldr_tx_len = 7;
}

extern volatile uint16 CC24_FE70, SSCCON_FFB2, SSCRB_F0B2;
extern volatile uint8 v_D000, CC24B_FE70, SSCRBB_F0B2;
extern void n_0E03A(uint16);                            /* 0110C6: 0x0E03A */
extern void n_0E0F2(uint16);                            /* 0110C6: 0x0E0F2 */
extern void n_0E262(uint16, uint16);                    /* 0110C6: 0x0E262 */
extern void n_0E292(uint16);                            /* 0110C6: 0x0E292 */

void ldr_ssc_check_09830(void) /* 0110C6: 0x09830 */
{
    n_0E262(15, 0xC617);
    CC24_FE70 &= 0xFFEF;
    v_D000 = CC24B_FE70;
    n_0E292(0x005A);
    n_0E292(~SSCRB_F0B2);
    n_0E292(~SSCRB_F0B2);
    CC24_FE70 |= 0x0010;
    v_D000 = CC24B_FE70;
    if ((SSCCON_FFB2 & 0x0600) != 0 || SSCRBB_F0B2 != 0x5A)
        ldr_tx_b3 |= 0x20;
}

void ldr_ssc_check_09884(void) /* 0110C6: 0x09884 */
{
    sint16 i;
    n_0E262(15, 0xC607);
    CC24_FE70 &= 0xFFF7;
    v_D000 = CC24B_FE70;
    n_0E292(0x005A);
    i = 0;
    do {
        n_0E292(0);
    } while (i++ < 3);
    CC24_FE70 |= 0x0008;
    v_D000 = CC24B_FE70;
    if ((SSCCON_FFB2 & 0x0400) != 0 || SSCRBB_F0B2 != 0x5A)
        ldr_tx_b3 |= 0x80;
}

void ldr_diag_cmd_0A218(void) /* 0110C6: 0x0A218 */
{
    if (ldr_rx_len != 3) {
        ldr_tx_status = 0xB3;
        return;
    }
    n_0E03A(4);
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (T1_FE52 <= 0x00C8);
    n_0E03A(0x00FF);
    ldr_tx_len = 7;
}

uint16 ldr_flash_word_prog(huge_uint16 *addr, uint16 val) /* 0110C6: 0x0AD84 */
{
    n_0E0F2(0x00A0);
    *addr = val;
    T1_FE52 = 0;
    addr = (huge_uint16 *)((uint32)addr - 0x80000UL);
    do {
        _srvwdt();
    } while (T1_FE52 < 0x0064 && *addr != val);
    return *addr - val;
}

extern volatile uint16 CAN_CSR_EF00, CAN_BTR_EF04, CAN_GMS_EF06, CAN_UGML_EF08, CAN_LGML_EF0A;
extern uint16 n_0E04E(void);                            /* 0110C6: 0x0E04E */

void ldr_can_init_test(void) /* 0110C6: 0x0A5F6 */
{
    if (ldr_rx_len != 3) {
        ldr_tx_status = 0xB3;
        return;
    }
    CAN_CSR_EF00 = 0x0041;
    T1_FE52 = 0;
    do {
        _srvwdt();
    } while (T1_FE52 <= 0x0032);
    if (n_0E04E() == 0) {
        CAN_BTR_EF04 = 0x4900;
        CAN_GMS_EF06 = 0;
        CAN_UGML_EF08 = 0;
        CAN_LGML_EF0A = 0;
        CAN_CSR_EF00 = 0;
    }
}

extern volatile uint16 CP_FE10;

void ldr_ram_cell_test_1(volatile uint16 *p, uint16 base, uint16 *out) /* 0110C6: 0x09740 */
{
    uint16 pat;
    uint16 rb;
    uint16 q;
    uint16 saved;
    uint16 err;

    saved = *p;
    pat = 1;
    do {
        *p = pat;
        rb = (uint16)p;
        rb = *p;
        if (rb != pat)
            break;
        pat <<= 1;
    } while (pat != 0);
    *p = saved;
    err = 1;
    if (pat == 0) {
        rb = pat;
        q = (uint16)p - 1;
        goto check;
        do {
            if ((uint16)(q - CP_FE10) >= 0x0020) {
                *p = ~saved;
                pat = (uint16)p;
                pat = *(volatile uint16 *)q;
                *p = saved;
                rb = (uint16)p;
                rb = *(volatile uint16 *)q;
            }
        check:
            if (rb != pat)
                break;
            q <<= 1;
            q -= (uint16)p;
        } while (q >= base && q < (uint16)p);
        if (rb == pat)
            return;
        err = 2;
    }
    out[0] = err;
    out[1] = (uint16)p;
    out[2] = q;
    out[3] = pat;
    out[4] = rb;
}

void ldr_ram_cell_test_2(volatile uint16 *p, uint16 base, uint16 *out) /* 0110C6: 0x097B8 */
{
    uint16 pat;
    uint16 rb;
    uint16 q;
    uint16 saved;
    uint16 err;

    saved = *p;
    pat = 1;
    do {
        *p = pat;
        rb = (uint16)p;
        rb = *p;
        if (rb != pat)
            break;
        pat <<= 1;
    } while (pat != 0);
    *p = saved;
    err = 1;
    if (pat == 0) {
        rb = pat;
        q = (uint16)p - 1;
        goto check;
        do {
            if ((uint16)(q - CP_FE10) >= 0x0020) {
                *p = ~saved;
                pat = (uint16)p;
                pat = *(volatile uint16 *)q;
                *p = saved;
                rb = (uint16)p;
                rb = *(volatile uint16 *)q;
            }
        check:
            if (rb != pat)
                break;
            q <<= 1;
            q -= (uint16)p;
        } while (q >= base && q < (uint16)p);
        if (rb == pat)
            return;
        err = 2;
    }
    out[0] = err;
    out[1] = (uint16)p;
    out[2] = q;
    out[3] = pat;
    out[4] = rb;
}

extern _near uint16 *p_49806;                           /* 0110C6: 0x49806 */
extern _near uint16 *p_49808;                           /* 0110C6: 0x49808 */
extern _near uint16 w_4980C;                            /* 0110C6: 0x4980C */
extern _near uint16 w_4980E;                            /* 0110C6: 0x4980E */
extern _near uint16 * volatile p_49810;                           /* 0110C6: 0x49810 */
extern _near uint16 w_49812;                            /* 0110C6: 0x49812 */
extern _near uint8 ldr_rx_data[];                       /* 0110C6: 0x48205 */
extern _near uint8 ldr_ram_b[];                         /* 0110C6: 0x49800 */
extern void n_0E082(uint16);                            /* 0110C6: 0x0E082 */

void ldr_pwm_pin_restore_1(void) /* 0110C6: 0x087BC */
{
    *p_49810 &= w_49812;
    *p_49808 = w_4980E;
    *p_49806 = w_4980C;
}

void ldr_diag_read_0A4E4(void) /* 0110C6: 0x0A4E4 */
{
    uint8 *dst;
    uint16 count;
    uint16 addr;

    if (ldr_rx_len != 7) {
        ldr_tx_status = 0xB3;
        return;
    }
    addr = ((uint16)ldr_rx_b3 << 8) | ldr_rx_b4;
    if ((1 & addr) != 0) {
        ldr_tx_status = 0xB7;
        return;
    }
    count = ((uint16)ldr_rx_data[0] << 8) | ldr_rx_data[1];
    if (count == 0)
        return;
    if (count > 0x007E) {
        ldr_tx_status = 0xB0;
        return;
    }
    dst = &ldr_tx_b3;
    n_0E082(addr);
    do {
        addr += 2;
        n_0E082(addr);
        *dst = ldr_ram_b[6];
        dst++;
        *dst = ldr_ram_b[5];
        dst++;
        ldr_tx_len += 2;
    } while (--count != 0);
}

extern _near uint8 ldr_rx_b4;                           /* 0110C6: 0x48204 */
extern uint16 n_0E07E(uint16, uint16);                  /* 0110C6: 0x0E07E */
extern void n_0E316(uint16);                            /* 0110C6: 0x0E316 */

void ldr_diag_pwm_0875C(void) /* 0110C6: 0x0875C */
{
    uint16 ch;
    uint16 *p;

    if (ldr_rx_len != 9) {
        ldr_tx_status = 0xB3;
        return;
    }
    ((void (*)(uint16, void *))0x01C4)(ldr_rx_b3, &p_49806);
    p = (uint16 *)&ldr_rx_b4;
    ch = ldr_rx_data[3];
    if (n_0E07E(_rol(*p, 8), _rol(p[1], 8)) == 0 || ch > 0x0026) {
        ldr_tx_status = 0xB0;
        return;
    }
    n_0E316(ch);
}

void ldr_diag_write_mem_0AB0A(void) /* 0110C6: 0x0AB0A */
{
    sint16 len;
    uint16 *src;
    huge_uint16 *dst;

    len = (sint16)ldr_rx_len - 6;
    if (len <= 0 || (1 & len) != 0) {
        ldr_tx_status = 0xB3;
        return;
    }
    src = (uint16 *)&ldr_rx_b4;
    dst = _mkhp(_ror(*src++, 8), ldr_rx_b3);
    if ((uint8)(ldr_rx_data[0] & 1) != 0) {
        ldr_tx_status = 0xB7;
        return;
    }
    do {
        *dst = _ror(*src++, 8);
        dst++;
        len -= 2;
    } while (len != 0);
}

void ldr_diag_read_mem_0AB56(void) /* 0110C6: 0x0AB56 */
{
    uint8 *p;
    uint16 n;
    uint16 *s;
    uint16 w;
    huge_uint16 *d;

    if (ldr_rx_len != 8) {
        ldr_tx_status = 0xB3;
        return;
    }
    s = (uint16 *)&ldr_rx_b4;
    d = _mkhp(_ror(*s++, 8), ldr_rx_b3);
    if ((uint8)(ldr_rx_data[0] & 1) != 0) {
        ldr_tx_status = 0xB7;
        return;
    }
    n = _ror(*s, 8);
    if (n > 0x7E) {
        ldr_tx_status = 0xB0;
        return;
    }
    p = &ldr_tx_b3;
    while (n != 0) {
        n--;
        w = *d;
        p[0] = w >> 8;
        p[1] = w;
        d++;
        p += 2;
        ldr_tx_len += 2;
    }
}

extern bit DP3_FFC6_8, DP3_FFC6_9, DP3_FFC6_13, P3_FFC4_8, P3_FFC4_9, P3_FFC4_13;
extern volatile uint16 SSCCON_FFB2, SSCBR_F0B4;

void ldr_ssc_init_098D4(uint16 brg, uint16 con) /* 0110C6: 0x098D4 */
{
    uint16 a, b;

    a = 0x4000 & con;
    DP3_FFC6_8 = (a == 0);
    DP3_FFC6_9 = !DP3_FFC6_8;
    DP3_FFC6_13 = DP3_FFC6_9;
    P3_FFC4_8 = 1;
    P3_FFC4_9 = 1;
    b = 0x0040 & con;
    P3_FFC4_13 = (b != 0);
    SSCCON_FFB2 = 0;
    SSCBR_F0B4 = brg;
    SSCCON_FFB2 = con;
    P3_FFC4_13 = 1;
}

extern void n_0E4D4(uint16);                            /* 0110C6: 0x0E4D4 */
extern uint16 n_0E4FE(uint16);                          /* 0110C6: 0x0E4FE */

uint16 ldr_flash_prog_buf_0B256(huge_uint16 *dst, uint16 *src, uint16 count) /* 0110C6: 0x0B256 */
{
    if (count != 0) {
        if (((uint16)(uint32)dst & 1) != 0)
            return 0x00B7;
        do {
            n_0E4D4(0x00A0);
            *(dst + 0x40000L) = _rol(*src, 8);
            if (n_0E4FE(0x0064) == 0 || *dst != _rol((uint16)*src++, 8))
                return 0x00D2;
            dst++;
            count--;
        } while (count != 0);
    }
    return 0x00A0;
}
