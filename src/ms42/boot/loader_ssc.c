/* loader_ssc.c - MS42 boot loader IRAM-relocated SSC test commands (0991C, 09C0E). */
#include "ms42.h"
#include "boot.h"

extern volatile uint8 v_D000, CC24B_FE70;
extern volatile uint16 T6_FE48, CAPREL_FE4A, T0_FE50, T1_FE52, T01CON_FF50, CC1_FE82, CCM0_FF52, CC1IC_FF7A;
extern volatile uint16 SSCCON_FFB2, SSCBR_F0B4;
extern volatile bit T01CON_FF50_6, T0IC_FF9C_7;
extern _near uint8 ldr_rx_buf[];                        /* 0110C6: 0x48200 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */
extern _near uint8 ldr_tx_b3;                           /* 0110C6: 0x48303 */
extern _near struct { uint8 pad[0x100]; void *p; } ldr_48300; /* 0110C6: 0x48300 */
typedef struct { volatile uint16 *port; volatile uint16 *dp; uint16 mask; } ldr_pin6_t;
#if SW_GEN >= 0x0110C6
extern ldr_pin6_t ssc_pins_f600[];                      /* 0110C6: 0xF600 */
extern _near uint8 st_49800;                            /* 0110C6: 0x49800 */
extern _near uint8 st_49801;                            /* 0110C6: 0x49801 */
extern _near uint8 st_49802;                            /* 0110C6: 0x49802 */
extern _near uint8 st_49803;                            /* 0110C6: 0x49803 */
extern _near uint8 st_49804;                            /* 0110C6: 0x49804 */
extern _near uint8 st_49805;                            /* 0110C6: 0x49805 */
#define ssc_pins ssc_pins_f600
#define st_b0 st_49800
#define st_b1 st_49801
#define st_b2 st_49802
#define st_b3 st_49803
#define st_b4 st_49804
#define st_b5 st_49805
#else
extern _near ldr_pin6_t ssc_pins_49800[];               /* 0110C6: 0x49800 */
extern _near uint8 st_49812;                            /* 0110C6: 0x49812 */
extern _near uint8 st_49813;                            /* 0110C6: 0x49813 */
extern _near uint8 st_49814;                            /* 0110C6: 0x49814 */
extern _near uint8 st_49815;                            /* 0110C6: 0x49815 */
extern _near uint8 st_49816;                            /* 0110C6: 0x49816 */
extern _near uint8 st_49817;                            /* 0110C6: 0x49817 */
#define ssc_pins ssc_pins_49800
#define st_b0 st_49812
#define st_b1 st_49813
#define st_b2 st_49814
#define st_b3 st_49815
#define st_b4 st_49816
#define st_b5 st_49817
#endif
extern sint16 ldr_ssc_xfer(uint16 cmd);                 /* 0110C6: 0x0E234 */
extern void n_0E1EA(void);                              /* 0110C6: 0x0E1EA */
extern void vec_0046(void);                             /* 0110C6: 0x00046 */

void ldr_ssc_pwm_0991C(void) /* 0110C6: 0x0991C */
{
    sint16 val;
#if SW_GEN >= 0x0110C6
    uint8 *tbl;
    ldr_pin6_t *pp;
#else
    ldr_pin6_t *pp;
    uint8 *tbl;
#endif
    uint8 *rxp;

    if (ldr_rx_buf[0] != 0x0A) {
        ldr_tx_status = 0xB3;
        return;
    }
    if (!((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[4] & 0x7F, &ssc_pins[0]) ||
        !((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[5] & 0x7F, &ssc_pins[1]) ||
        !((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[9], &ssc_pins[2]) ||
        ldr_rx_buf[7] == 0 || ldr_rx_buf[8] == 0) {
        ldr_tx_status = 0xB0;
        return;
    }
    st_b1 = 0;
    val = ldr_rx_buf[6];
#if SW_GEN >= 0x0110C6
    tbl = (uint8 *)0xE2EA;
#else
    tbl = (uint8 *)0xE2A8;
#endif
    do {
        if (1 & val)
            st_b1 |= *tbl;
        tbl++;
        val >>= 1;
    } while (val != 0);
    st_b0 = ldr_rx_buf[3];
    st_b4 = ldr_rx_buf[8];
    st_b5 = st_b4 ^ ldr_rx_buf[7];
#if SW_GEN >= 0x0110C6
    _bfld(T01CON_FF50, 0x00FF, 0x0040);
    tbl = (uint8 *)ssc_pins[2].port;
    val = *(volatile uint16 *)tbl | ssc_pins[2].mask;
    *(volatile uint16 *)tbl = val - ssc_pins[2].mask;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    while (T0_FE50 < 2)
        ;
    *(volatile uint16 *)tbl = val;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    T0IC_FF9C_7 = 0;
    SSCCON_FFB2 = 0;
    SSCBR_F0B4 = 0x000F;
    SSCCON_FFB2 = 0xC617;
#else
    SSCCON_FFB2 = 0;
    SSCBR_F0B4 = 0x000F;
    SSCCON_FFB2 = 0xC617;
    *ssc_pins[2].port &= ~ssc_pins[2].mask;
    v_D000 = CC24B_FE70;
    *ssc_pins[2].port |= ssc_pins[2].mask;
    v_D000 = CC24B_FE70;
    T1_FE52 = 0;
    while (T1_FE52 <= 0x000A)
        ;
#endif
    val = ldr_ssc_xfer(0x0100);
    if (val < 0) {
        ldr_tx_status = (uint8)val;
#if SW_GEN >= 0x0110C6
        T01CON_FF50_6 = 0;
#endif
        return;
    }
    st_b3 = (uint8)val;
    st_b2 = st_b3 | st_b1;
    ldr_ssc_xfer(st_b2);
    pp = &ssc_pins[0];
    rxp = &ldr_rx_buf[4];
    do {
        val = pp->mask & *pp->port;
        if (val != 0)
            val = 1;
        if ((*rxp++ >> 7) == val)
            pp->mask = 0;
#if SW_GEN >= 0x0110C6
        while (T0_FE50 < 0x0014)
            ;
#endif
        *pp->port ^= pp->mask;
        pp++;
    } while (pp <= &ssc_pins[1]);
    v_D000 = CC24B_FE70;
    *(uint16 *)0x0044 = 0x00FA;
    *(uint16 *)vec_0046 = (uint16)n_0E1EA;
#if SW_GEN >= 0x0110C6
    T6_FE48 = CAPREL_FE4A;
    CC1_FE82 = st_b4 + T1_FE52;
#else
    CC1_FE82 = st_b4 + T1_FE52 + 1;
#endif
    _bfld(CCM0_FF52, 0x00F0, 0x00C0);
    CC1IC_FF7A = 0x0049;
#if SW_GEN >= 0x0110C6
    ldr_48300.p = (void *)0xE1C0;
#else
    ldr_48300.p = (void *)0xE1B2;
#endif
    ldr_48300.pad[0] = 4;
    ldr_tx_b3 = 0xFF;
    val = 0x0080;
#if SW_GEN >= 0x0110C6
    tbl = (uint8 *)0xE2F1;
#else
    tbl = (uint8 *)0xE2AF;
#endif
    do {
        if ((uint8)(*tbl & st_b3) != 0)
            ldr_tx_b3 -= (uint8)val;
        tbl--;
        val >>= 1;
    } while (val != 0);
}

extern uint16 ldr_ssc_xfer2(uint16 cmd);                /* 0110C6: 0x0E142 */
extern uint8 ldr_ssc_fmt(uint16 v);                     /* 0110C6: 0x0E1E8 */

void ldr_ssc_diag_09C0E(void) /* 0110C6: 0x09C0E */
{
#if SW_GEN >= 0x0110C6
    uint8 *tbl;
    volatile uint16 *p;
    uint16 val;
    uint8 mask8;
    auto sint16 res;
#else
    uint16 val;
    volatile uint16 *p;
    uint8 *tbl;
    uint8 mask8;
#endif

    if (ldr_rx_buf[0] != 8) {
        ldr_tx_status = 0xB3;
        return;
    }
    if (!((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[4] & 0x7F, &ssc_pins[0]) ||
        !((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[5] & 0x7F, &ssc_pins[1]) ||
        !((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[7], &ssc_pins[2])) {
        ldr_tx_status = 0xB0;
        return;
    }
    mask8 = 0xFF;
    val = ldr_rx_buf[6];
#if SW_GEN >= 0x0110C6
    tbl = (uint8 *)0xE206;
#else
    tbl = (uint8 *)0xE1E2;
#endif
    do {
        if (1 & val)
            mask8 -= *tbl;
        tbl++;
        val >>= 1;
    } while (val != 0);
#if SW_GEN >= 0x0110C6
    _bfld(T01CON_FF50, 0x00FF, 0x0040);
    p = ssc_pins[2].port;
    val = *p | ssc_pins[2].mask;
    *p = val - ssc_pins[2].mask;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    while (T0_FE50 < 2)
        ;
    *p = val;
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    SSCCON_FFB2 = 0;
    SSCBR_F0B4 = 0x000F;
    SSCCON_FFB2 = 0xC617;
    res = (sint16)ldr_ssc_xfer2(mask8);
    if (res < 0) {
        ldr_tx_status = ((uint8 *)&res)[0];
        T01CON_FF50_6 = 0;
        return;
    }
#else
    SSCCON_FFB2 = 0;
    SSCBR_F0B4 = 0x000F;
    SSCCON_FFB2 = 0xC617;
    p = ssc_pins[2].port;
    val = *p | ssc_pins[2].mask;
    *p = val - ssc_pins[2].mask;
    v_D000 = CC24B_FE70;
    *p = val;
    v_D000 = CC24B_FE70;
    T1_FE52 = 0;
    while (T1_FE52 <= 0x000A)
        ;
    val = ldr_ssc_xfer2(mask8);
    if (val >= 0x8000) {
        ldr_tx_status = (uint8)val;
        return;
    }
    ldr_tx_b3 = ldr_ssc_fmt(val);
#endif
    p = ssc_pins[0].port;
    val = *p | ssc_pins[0].mask;
    if ((ldr_rx_buf[4] >> 7) == 0)
        val -= ssc_pins[0].mask;
#if SW_GEN >= 0x0110C6
    while (T0_FE50 < 0x0014)
        ;
#endif
    *p = val;
    p = ssc_pins[1].port;
    val = *p | ssc_pins[1].mask;
    if ((ldr_rx_buf[5] >> 7) == 0)
        val -= ssc_pins[1].mask;
    *p = val;
    v_D000 = CC24B_FE70;
#if SW_GEN >= 0x0110C6
    ldr_tx_b3 = ldr_ssc_fmt((uint16)res);
    ldr_48300.pad[4] = ldr_ssc_fmt(ldr_ssc_xfer2(mask8));
    ldr_48300.pad[0] = 5;
    T01CON_FF50_6 = 0;
#else
    T1_FE52 = 0;
    while (T1_FE52 <= 0x000A)
        ;
    val = ldr_ssc_xfer2(mask8);
    ldr_48300.pad[4] = ldr_ssc_fmt(val);
    ldr_48300.pad[0] = 5;
#endif
}
