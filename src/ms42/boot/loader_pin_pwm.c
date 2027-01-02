/* loader_pin_pwm.c - MS42 boot loader pin PWM command (084DA). */
#include "ms42.h"
#include "boot.h"

extern volatile uint8 v_D000, CC24B_FE70;
extern volatile uint16 T6_FE48, CAPREL_FE4A, T1_FE52, CC1_FE82, CCM0_FF52, CC1IC_FF7A;
extern _near uint8 ldr_rx_buf[];                        /* 0110C6: 0x48200 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */
extern _near struct { uint8 pad[0x100]; void *p; } ldr_48300; /* 0110C6: 0x48300 */
extern _near volatile uint16 *volatile p_49800;         /* 0110C6: 0x49800 */
extern _near volatile uint16 *volatile p_49802;         /* 0110C6: 0x49802 */
extern _near volatile uint16 w_49804;                   /* 0110C6: 0x49804 */
extern _near uint16 w_49806;                            /* 0110C6: 0x49806 */
extern _near uint16 w_49808;                            /* 0110C6: 0x49808 */
extern _near uint8 b_4980A;                             /* 0110C6: 0x4980A */
extern _near uint8 b_4980B;                             /* 0110C6: 0x4980B */
extern void ldr_send_resp(uint16 buf, uint16 len);      /* 0110C6: 0x0E126 */
extern void n_0E0EA(void);                              /* 0110C6: 0x0E0EA */
extern void vec_0046(void);                             /* 0110C6: 0x00046 */

void ldr_pin_pwm_084DA(void) /* 0110C6: 0x084DA */
{
    if (ldr_rx_buf[0] != 6) {
        ldr_tx_status = 0xB3;
        return;
    }
    if (!((uint16 (*)(uint16, void *))0x01C4)(ldr_rx_buf[3], (void *)&p_49800)) {
        ldr_tx_status = 0xB0;
        return;
    }
#if SW_GEN >= 0x0110C6
    ldr_send_resp(0x0300, ldr_48300.pad[0]);
#endif
    w_49808 = *p_49800;
    w_49806 = *p_49802;
    if (ldr_rx_buf[5] != 0) {
        *p_49800 &= ~w_49804;
    } else if (ldr_rx_buf[4] != 0) {
        *p_49800 |= w_49804;
    } else {
        return;
    }
    v_D000 = CC24B_FE70;
    *p_49802 |= w_49804;
    if (ldr_rx_buf[4] != 0 && ldr_rx_buf[5] != 0) {
        b_4980A = ldr_rx_buf[5];
        b_4980B = ldr_rx_buf[4] ^ b_4980A;
        *(uint16 *)0x0044 = 0x00FA;
        *(uint16 *)vec_0046 = (uint16)n_0E0EA;
        T6_FE48 = CAPREL_FE4A;
        CC1_FE82 = b_4980A + T1_FE52;
        _bfld(CCM0_FF52, 0x00F0, 0x00C0);
        CC1IC_FF7A = 0x0049;
#if SW_GEN >= 0x0110C6
        ldr_48300.p = (void *)0xE0D2;
#else
        ldr_48300.p = (void *)0xE0C6;
#endif
    }
}
