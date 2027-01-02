/* loader_var.c - Version-varying MS42 boot loader routines. */
#include "ms42.h"
#include "boot.h"

extern volatile bit CC1IC_FF7A_6, T01CON_FF50_6, S0CON_FFB0_13;
extern volatile uint8 v_D000, CC24B_FE70;
extern volatile uint16 S0BG_FEB4, T1_FE52;
extern volatile uint8 boot_fca3[2];                     /* 0110C6: 0xFCA3 */

extern _near uint8 ldr_rx_buf[];                        /* 0110C6: 0x48200 */
extern _near uint16 w_48402;                            /* 0110C6: 0x48402 */
extern _near uint16 w_48404;                            /* 0110C6: 0x48404 */
extern _near uint8 b_49803;                             /* 0110C6: 0x49803 */
extern uint16 * volatile p_F600;                        /* 0110C6: 0xF600 */
extern uint16 w_F604;                                   /* 0110C6: 0xF604 */
extern uint16 *p_F606;                                  /* 0110C6: 0xF606 */
extern uint16 w_F60A;                                   /* 0110C6: 0xF60A */

extern void n_0E234(uint16);                            /* 0110C6: 0x0E234 */
extern uint16 n_080EC(void);                            /* 0110C6: 0x080EC */
extern uint8 n_08102(void);                             /* 0110C6: 0x08102 */
extern uint16 n_0839E(uint8 *p, sint16 n);              /* 0110C6: 0x0839E */

uint16 ldr_bit_gather_09DF6(uint16 mask) /* 0110C6: 0x09DF6 */
{
    uint16 bit;
    uint16 res;
    uint8 *p;

    res = 0;
    bit = 0x0080;
#if SW_GEN >= 0x0110C6
    p = (uint8 *)0xE20D;
#else
    p = (uint8 *)0xE1E9;
#endif
    do {
        if ((*p & mask) != 0)
            res |= bit;
        p--;
        bit >>= 1;
    } while (bit != 0);
    return res;
}


uint8 ldr_rx_frame_08232(void) /* 0110C6: 0x08232 */
{
    uint16 n;
    uint16 st;

    S0BG_FEB4 = w_48402;
    S0CON_FFB0_13 = w_48404 != 0;
    boot_fca3[1] = 0;
    n = 0;
    st = 0;
    do {
        if (n_080EC() & 1) {
            ldr_rx_buf[n] = n_08102();
            n++;
            T1_FE52 = 0;
            if (n > ldr_rx_buf[0])
                st = 1;
        }
        if (n != 0 && T1_FE52 >= 0x14)
            st = 2;
    } while (st == 0 && boot_fca3[1] == 0);
    if (boot_fca3[1] != 0)
        return 0xB4;
    if (st == 2)
        return 0xB5;
    if (n_0839E(ldr_rx_buf, ldr_rx_buf[0] + 1) != 0)
        return 0xB2;
    if (ldr_rx_buf[0] < 3)
        return 0xB3;
    return 0xA0;
}

extern volatile bit SSCRIC_FF74_7, T0IC_FF9C_7, PSW_FF10_1;
extern volatile uint8 SSCRBB_F0B2;
extern volatile uint16 T0_FE50, SSCTB_F0B0, SSCRB_F0B2, SSCCON_FFB2;
extern _near uint8 ldr_rx_b3;                           /* 0110C6: 0x48203 */
extern _near struct { uint8 tx[0x100]; void *fn; uint16 pad[2]; uint16 w406; } ldr_48300; /* 0110C6: 0x48300 */
extern _near uint8 b_49800;                             /* 0110C6: 0x49800 */
extern uint16 *p_F60C;                                  /* 0110C6: 0xF60C */
extern uint16 w_F610;                                   /* 0110C6: 0xF610 */

extern void n_082CA(void);                              /* 0110C6: 0x082CA */
extern uint8 n_08232(void);                             /* 0110C6: 0x08232 */
extern void n_08122(uint8 *, uint16);                   /* 0110C6: 0x08122 */

void ldr_main_loop_081A6(void) /* 0110C6: 0x081A6 */
{
    uint16 len;

    ldr_48300.fn = (void *)0;
    boot_fca3[2] = 0;
    ldr_48300.w406 = 0;
    ldr_rx_buf[0] = 3;
    ldr_rx_buf[2] = 0x7F;
    n_082CA();
    for (;;) {
        memset(ldr_48300.tx, 0, 0x0100);
        ldr_48300.tx[0] = 3;
        ldr_48300.tx[1] = 1;
        if ((ldr_48300.tx[2] = n_08232()) == 0xA0) {
            n_082CA();
#if SW_GEN >= 0x0110C6
        } else {
            ldr_rx_buf[0] = 3;
            ldr_rx_buf[2] = 0x7F;
            n_082CA();
#endif
        }
        len = ldr_48300.tx[0];
#if SW_GEN >= 0x0110C6
        if (len != 0) {
            ldr_48300.tx[len] = n_0839E(ldr_48300.tx, len);
            n_08122(ldr_48300.tx, 1 + len);
        }
#else
        ldr_48300.tx[len] = n_0839E(ldr_48300.tx, len);
        n_08122(ldr_48300.tx, 1 + len);
#endif
    }
}

#if SW_GEN < 0x0110C6
extern _near uint16 *p_180C;                            /* 0110AD: 0x4980C 0110AB: 0x4980C */
extern _near uint16 w_1810;                             /* 0110AD: 0x49810 0110AB: 0x49810 */
extern _near uint8 b_1812;                              /* 0110AD: 0x49812 0110AB: 0x49812 */
#endif

uint16 ldr_ssc_xfer_09D50(uint16 data) /* 0110C6: 0x09D50 */
{
#if SW_GEN >= 0x0110C6
    sint16 idx;
    uint16 tx;
    sint16 n;

    idx = ldr_rx_b3;
    n = idx >> 4;
    idx &= 0x000F;
    if (idx == 0 || n < idx)
        return 0x80B0;
    tx = 0x00FA - (1 + n) * 40;
    if (!PSW_FF10_1) {
        while (tx > T0_FE50)
            ;
    }
    {
        uint16 m = ~w_F610;
        *p_F60C &= m;
    }
    v_D000 = CC24B_FE70;
    tx = 0x005A;
    do {
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = tx;
        while (!SSCRIC_FF74_7)
            ;
        tx = ~SSCRB_F0B2;
        if (--idx == 0) {
            tx = data;
            data = SSCRB_F0B2;
        }
    } while (n-- >= 1);
    while (T0_FE50 < 0x00FA)
        ;
    *p_F60C |= w_F610;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    if ((SSCCON_FFB2 & 0x0600) != 0 || SSCRBB_F0B2 != 0x5A)
        return 0x80F8;
    return data;
#else
    sint16 n;
    sint16 idx;
    uint16 tx;

    n = ldr_rx_b3;
    idx = 0x000F & n;
    n >>= 4;
    if (n == 0 || idx == 0 || idx > n)
        return 0x80B0;
    {
        uint16 m = ~w_1810;
        *p_180C &= m;
    }
    v_D000 = CC24B_FE70;
    tx = 0x005A;
    do {
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = tx;
        while (!SSCRIC_FF74_7)
            ;
        tx = ~SSCRB_F0B2;
        if (--idx == 0) {
            if (data != 0x0100)
                tx = data;
            { uint8 b = SSCRBB_F0B2; data = b; }
        }
    } while (n-- >= 1);
    *p_180C |= w_1810;
    v_D000 = CC24B_FE70;
    if ((SSCCON_FFB2 & 0x0600) != 0 || SSCRBB_F0B2 != 0x5A)
        return 0x80F8;
    return data;
#endif
}

uint16 ldr_ssc_xfer_09B50(uint16 data) /* 0110C6: 0x09B50 */
{
#if SW_GEN >= 0x0110C6
    sint16 idx;
    uint16 tx;
    sint16 n;

    idx = b_49800;
    n = idx >> 4;
    idx &= 0x000F;
    if (idx == 0 || n < idx)
        return 0x80B0;
    tx = 0x00FA - (1 + n) * 40;
    if (!PSW_FF10_1) {
        while (!T0IC_FF9C_7 && tx > T0_FE50)
            ;
    }
    {
        uint16 m = ~w_F610;
        *p_F60C &= m;
    }
    v_D000 = CC24B_FE70;
    tx = 0x005A;
    do {
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = tx;
        while (!SSCRIC_FF74_7)
            ;
        tx = ~SSCRB_F0B2;
        if (--idx == 0) {
            if (data != 0x0100)
                tx = data;
            data = (uint8)tx;
        }
    } while (n-- >= 1);
    while (!T0IC_FF9C_7 && T0_FE50 < 0x00FA)
        ;
    *p_F60C |= w_F610;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    T0IC_FF9C_7 = 0;
    if ((SSCCON_FFB2 & 0x0600) != 0 || SSCRBB_F0B2 != 0x5A)
        return 0x80F8;
    return data;
#else
    sint16 n;
    sint16 idx;
    uint16 tx;

    n = b_1812;
    idx = 0x000F & n;
    n >>= 4;
    if (n == 0 || idx == 0 || idx > n)
        return 0x80B0;
    {
        uint16 m = ~w_1810;
        *p_180C &= m;
    }
    v_D000 = CC24B_FE70;
    tx = 0x005A;
    do {
        SSCRIC_FF74_7 = 0;
        SSCTB_F0B0 = tx;
        while (!SSCRIC_FF74_7)
            ;
        tx = ~SSCRB_F0B2;
        if (--idx == 0) {
            if (data != 0x0100)
                tx = data;
            data = (uint8)tx;
        }
    } while (n-- >= 1);
    *p_180C |= w_1810;
    v_D000 = CC24B_FE70;
    if ((SSCCON_FFB2 & 0x0600) != 0 || SSCRBB_F0B2 != 0x5A)
        return 0x80F8;
    return data;
#endif
}

#if SW_GEN >= 0x0110C6

extern volatile uint16 S0TBUF_FEB0;
extern volatile uint16 rx_head_FC80;                    /* 0110C6: 0xFC80 */
extern volatile uint16 rx_tail_FC82;                    /* 0110C6: 0xFC82 */

void ldr_tx_frame_08600(uint8 *buf, sint16 len) /* 0110C6: 0x08600 */
{
    uint16 st;
    uint16 cksum;
    uint16 tail;
    uint8 *p;

    p = buf;
    cksum = 0;
    while (len-- >= 1)
        cksum ^= *buf++;
    ldr_48300.tx[ldr_48300.tx[0]] = cksum;
    len = ldr_48300.tx[0] + 1;
    while (len-- >= 1) {
        S0TBUF_FEB0 = *p++;
        _srvwdt();
        st = 0;
        while ((1 & st) == 0) {
            _srvwdt();
            st = 0;
            if (rx_head_FC80 != rx_tail_FC82)
                st |= 1;
        }
        tail = rx_tail_FC82;
        rx_tail_FC82 = (1 + tail) & 0x001F;
    }
    ldr_48300.tx[0] = 0;
}

#endif
