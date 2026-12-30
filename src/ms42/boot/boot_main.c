/* boot_main.c - MS42 boot main loop and startup entry point. */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 T1_FE52, ADCON_FFA0, WDTCON_FFAE;
extern volatile bit b_FF10_11, b_FFA0_7, b_FFCC_6, b_FFCE_6;
extern bit b_FD02_0, b_FF1C_0;
extern uint16 w_F73C, w_F73E, w_F740, w_F742, w_F744, w_F746, w_F748, w_F74A, w_F74E;
extern uint8 v_F737, v_F750;
extern _near void n_0109E(void);        /* 0110C6: 0x0109E */
extern _near void n_010B0(void);        /* 0110C6: 0x010B0 */
extern _far void f_02B16(void);         /* 0110C6: 0x02B16 */
extern _far void f_00AC2(void);         /* 0110C6: 0x00AC2 */
typedef void (*boot_hook_t)(void);
extern const _far boot_hook_t fc_03BB4; /* 0110C6: 0x03BB4 */

extern _far uint8 f_01368(void);        /* 0110C6: 0x01368 */
extern _far uint8 f_013C6(void);        /* 0110C6: 0x013C6 */
extern uint8 n_011C2(uint16 a, uint16 b, uint16 c, uint16 d, uint16 e); /* 0110C6: 0x011C2 */
extern _far void f_01DC8(void);         /* 0110C6: 0x01DC8 */
extern boot_hook_t v_42AA;

/* Main boot loop: timebase, watchdog, supply-voltage monitor, DS2 link, and ROM check. */
_near void n_00F3E(void) /* 0110C6: 0x00F3E */
{
    uint16 low_count;

    b_FD02_0 = 1;
    b_FF10_11 = 0;
    n_0109E();
    w_F744 = T1_FE52;
    w_F73C = 5;
    w_F73E = 2;
    w_F740 = 0x15;
    w_F742 = 200;
    w_F746 = 1;
    w_F74E = 0xFFFF;
    v_F750 = 8;
    ADCON_FFA0 = 0x0081;
    b_FFA0_7 = 1;
    flash_status = 0;
    for (;;) {
        if ((uint16)(T1_FE52 - w_F744) > 250) {
            w_F744 += 250;
            ds2_rx_timer++;
            n_010B0();
            w_F73C--;
        }
        if (w_F73C == 0) {
            w_F73C = 5;
            w_F73E--;
            if (w_F73E == 0) {
                w_F73E = 2;
                WDTCON_FFAE = 0xF101;
                _srvwdt();
                if (diag_session & 1) {
                    diag_session = 2;
                    w_F74A = 1000;
                }
                if (w_F74A != 0) {
                    w_F74A--;
                    if (w_F74A == 0)
                        diag_session = 4;
                }
                if (w_F74E < 0x00C4) {
                    if (low_count == 0) {
                        while (w_F74E < 0x00C4) {
                            WDTCON_FFAE = 0xF101;
                            _srvwdt();
                            b_FFCC_6 = !b_FF1C_0;
                            b_FFCE_6 = 0;
                            b_FFCE_6 = 1;
                            n_010B0();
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
            w_F740--;
            if (w_F740 == 0)
                w_F740 = 0x14;
            w_F742--;
            if (w_F742 == 0) {
                w_F742 = 200;
                if (w_F748 != 0) {
                    w_F748--;
                    if (w_F748 == 0)
                        fc_03BB4();
                }
            }
        }
        if (ds2_tx_active)
            asc0_transmit();
        else if (!ds2_rx_done)
            f_02B16();
        f_00AC2();
    }
}

/* Boot entry dispatcher: jump into application if valid, else initialize boot mode. */
_near void n_01D6A(void) /* 0110C6: 0x01D6A */
{
    if (f_013C6() == 0 && f_01368() == 0 &&
#if SW_GEN >= 0x0110AB
        ((uint8)(n_011C2(0xC000, 0xC010, 0xC020, 0xFE00, 0xFC00) & 0x20))
#else
        ((uint8)(n_011C2(0xC000, 0xC010, 0xC020, 0xFC00, 0xFC00) & 0x20))
#endif
    ) {
        v_42AA();
        return;
    }
    f_01DC8();
    diag_session = 1;
    v_F737 = 1;
    w_F74A = 1000;
    n_00F3E();
}
