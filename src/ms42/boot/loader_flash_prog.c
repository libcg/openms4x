/* loader_flash_prog.c - MS42 boot loader flash programming entry (0ADF0). */
#include "ms42.h"
#include "boot.h"

extern volatile bit PSW_FF10_11, BUSCON1_FF14_10;
extern _near uint8 ldr_rx_len;                          /* 0110C6: 0x48200 */
extern _near uint8 ldr_rx_b3;                           /* 0110C6: 0x48203 */
extern _near uint8 ldr_rx_b4;                           /* 0110C6: 0x48204 */
extern _near uint8 ldr_tx_buf[4];                       /* 0110C6: 0x48300 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */
extern _near uint16 w_49800;                            /* 0110C6: 0x49800 */
extern _near huge_uint16 *p_49802;                      /* 0110C6: 0x49802 */
extern _near uint16 w_49806;                            /* 0110C6: 0x49806 */
extern uint16 tbl_E5E8[];                               /* 0110C6: 0xE5E8 */

extern uint8 n_0E398(huge_uint16 *, void *, uint16);    /* 0110C6: 0x0E398 */
extern void n_0E4D4(uint16);                            /* 0110C6: 0x0E4D4 */
extern uint8 n_0E40A(uint16);                           /* 0110C6: 0x0E40A */
extern void n_0E36A(void);                              /* 0110C6: 0x0E36A */
extern uint8 n_0E108(void);                             /* 0110C6: 0x0E108 */
extern uint8 n_0E172(void);                             /* 0110C6: 0x0E172 */

void ldr_diag_flash_prog(void) /* 0110C6: 0x0ADF0 */
{
    uint16 *p;
    sint16 i;
    sint16 x;
    uint16 acc;

    if (ldr_rx_len == 8) {
        p = (uint16 *)&ldr_rx_b4;
        p_49802 = _mkhp(_rol(*p++, 8), (ldr_rx_b3 & 7) + 8);
        w_49800 = _rol(*p, 8);
        ldr_tx_status = n_0E398(p_49802, (void *)0xFD00, w_49800);
        if (ldr_tx_status != 0xA0)
            return;
        i = 0;
        do {
            x = i;
            p = (uint16 *)0xE5D8;
            acc = 0;
            do {
                if ((1 & x) != 0)
                    acc ^= *p;
                p++;
                x >>= 1;
            } while (x != 0);
            tbl_E5E8[i] = acc;
        } while (i++ < 0x00FF);
        PSW_FF10_11 = 0;
        BUSCON1_FF14_10 = 1;
        n_0E4D4(0x0090);
        if (*(volatile huge_uint16 *)0x80000L != 1) {
            ldr_tx_status = 0xD0;
            n_0E4D4(0x00F0);
            BUSCON1_FF14_10 = 0;
            PSW_FF10_11 = 1;
            return;
        }
        n_0E4D4(0x00F0);
        w_49806 = 0;
        ldr_tx_status = n_0E40A(3);
        for (;;) {
            n_0E36A();
            memset(ldr_tx_buf, 0, 0x0100);
            ldr_tx_buf[0] = 3;
            ldr_tx_buf[1] = 1;
            ldr_tx_status = n_0E108();
            if (ldr_tx_status == 0xA0)
                ldr_tx_status = n_0E172();
        }
    } else {
        ldr_tx_status = 0xB3;
    }
}
