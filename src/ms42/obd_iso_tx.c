/*
 * obd_iso_tx.c - MS42 ISO-9141 / KWP2000 UART TX state machine (f_72222)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

extern volatile uint8  iso_tx_state;     /* 0110C6: 0xE57D */
extern volatile uint8  v_E57E;           /* 0110C6: 0xE57E */
extern volatile uint8  iso_tx_phase;     /* 0110C6: 0xE57F */
extern uint8           obd_rx_cksum;     /* 0110C6: 0xE580 */
extern volatile uint8  obd_tx_left;      /* 0110C6: 0xE581 */
extern uint8           v_E582;           /* 0110C6: 0xE582 */
extern uint16          obd_tx_timer;     /* 0110C6: 0xF76C */
extern uint8          *ds2_tx_ptr;       /* 0110C6: 0xF8A2 */
extern uint16          w_F990;           /* 0110C6: 0xF990 */
extern volatile uint16 S0TBUF_FEB0;      /* 0110C6: 0xFEB0 */

#if SW_GEN < 0x0110C6
extern uint8           v_C3FC;           /* 0110C6: 0xC3FC */
extern uint8           v_C3FD;           /* 0110C6: 0xC3FD */
extern uint8           v_C3FE;           /* 0110C6: 0xC3FE */
extern uint8           v_C3FF;           /* 0110C6: 0xC3FF */
extern volatile uint16 w_CEA8;           /* 0110C6: 0xCEA8 */
extern uint16          w_CEAA;           /* 0110C6: 0xCEAA */
extern bit             b_FD32_10;
extern uint16          f_724C8(void);    /* 0110C6: 0x724C8 */
extern void            f_22A7C(void);    /* 0110C6: 0x22A7C */
extern void            f_1C548(void);    /* 0110C6: 0x1C548 */
extern void            f_75BE6(void);    /* 0110C6: 0x75BE6 */
#endif

extern bit b_FD32_9, b_FD32_11, b_FD32_12, b_FDA0_11;

extern void f_72466(void);               /* 0110C6: 0x72466 */
extern void obd_tx_start(void);          /* 0110C6: 0x72484 */
extern void obd_frame_rx_dispatch(void); /* 0110C6: 0x7250C */

/* ISO-9141 / KWP2000 UART TX state machine step (0110C6: 0x72222). */
void f_72222(void) /* 0110C6: 0x72222 */
{
    switch (iso_tx_state) {
#if SW_GEN < 0x0110C6
    case 0:
        if (!b_FDA0_11) {
            v_C3FE = 1;
            v_C3FF = 0;
            v_C3FD = 1;
            w_CEAA = 0;
            iso_tx_state = 1;
        }
        w_F990 = 2;
        break;
    case 1:
        if (f_724C8() == 1) {
            if (w_CEA8 != 1) {
                w_CEAA = (w_CEAA | w_CEA8) << 1;
                v_C3FC = 1;
                iso_tx_state = 2;
            } else {
                iso_tx_state = 0;
            }
        }
        w_F990 = 2;
        break;
    case 2:
        if (f_724C8() == 1) {
            w_CEAA |= w_CEA8;
            v_C3FC++;
            if (v_C3FC < 10) {
                w_CEAA = w_CEAA << 1;
                w_F990 = 2;
            } else if (w_CEAA == 0x0199) {
                f_22A7C();
                f_1C548();
                b_FD32_10 = 1;
                f_75BE6();
                w_F990 = 9;
                iso_tx_state = 3;
                iso_tx_phase = 1;
            } else {
                iso_tx_state = 0;
                w_F990 = 2;
            }
        } else {
            w_F990 = 2;
        }
        break;
#endif
    case 3:
        if (iso_tx_phase == 1) {
            S0TBUF_FEB0 = 0x0055;
#if SW_GEN >= 0x0110C6
            iso_tx_phase = 2;
#else
            iso_tx_phase = 3;
#endif
        }
        break;
    case 4:
        if (iso_tx_phase == 1) {
            S0TBUF_FEB0 = 0x0008;
        } else {
            f_72466();
        }
        break;
    case 5:
        if (iso_tx_phase == 1) {
            S0TBUF_FEB0 = 0x0008;
        } else {
            f_72466();
        }
        break;
    case 6:
        f_72466();
        break;
    case 7:
        if (iso_tx_phase == 1) {
            S0TBUF_FEB0 = 0xFFCC;
        } else {
            f_72466();
        }
        break;
    case 8:
        v_E57E = 0;
        obd_frame_rx_dispatch();
        b_FD32_9 = 0;
        if (v_E57E != 2) {
#if SW_GEN >= 0x0110C6
            if ((iso_tx_phase == 1 || obd_tx_timer > 0x0016) && !b_FD32_11) {
                v_E582 = 0;
                obd_tx_start();
            } else {
                iso_tx_state = 9;
                w_F990 = 4;
            }
#else
            if (iso_tx_phase == 1 && !b_FD32_11) {
                obd_tx_start();
            } else {
                iso_tx_state = 9;
                w_F990 = 4;
            }
#endif
        } else {
#if SW_GEN >= 0x0110C6
            iso_tx_phase = 0;
#else
            iso_tx_phase = 2;
#endif
            iso_tx_state = 10;
            w_F990 = 0x01F4;
        }
        break;
    case 9:
#if SW_GEN >= 0x0110C6
        if (b_FDA0_11) {
            if (b_FD32_12) {
                b_FD32_12 = 0;
                obd_frame_rx_dispatch();
                if (v_E57E != 2) {
                    v_E582 = 0;
                    obd_tx_start();
                } else {
                    iso_tx_phase = 0;
                    iso_tx_state = 10;
                    w_F990 = 0x01F4;
                }
            } else if (iso_tx_phase == 1) {
                if (obd_tx_left > 1) {
                    obd_rx_cksum += *ds2_tx_ptr;
                    S0TBUF_FEB0 = *ds2_tx_ptr;
                } else {
                    *ds2_tx_ptr = obd_rx_cksum;
                    S0TBUF_FEB0 = (uint16)obd_rx_cksum;
                }
                obd_tx_left--;
            } else {
                obd_tx_start();
            }
        } else {
            iso_tx_phase = 0;
            w_F990 = 4;
        }
#else
        if (b_FD32_12) {
            b_FD32_12 = 0;
            obd_frame_rx_dispatch();
            if (v_E57E != 2) {
                obd_tx_start();
            } else {
                iso_tx_phase = 2;
                iso_tx_state = 10;
                w_F990 = 0x01F4;
            }
        } else if (iso_tx_phase == 1) {
            if (obd_tx_left > 1) {
                obd_rx_cksum += *ds2_tx_ptr;
                S0TBUF_FEB0 = *ds2_tx_ptr;
            } else {
                *ds2_tx_ptr = obd_rx_cksum;
                S0TBUF_FEB0 = (uint16)obd_rx_cksum;
            }
            obd_tx_left--;
        } else {
            obd_tx_start();
        }
#endif
        break;
    case 10:
        f_72466();
        break;
    }
}
#endif

#if SW_GEN >= 0x0110C6
extern volatile uint8 v_CF17, v_CF16, v_E597, v_E598, v_E59E;

void f_731DE(void) /* 0110C6: 0x731DE */
{
    v_E597 = v_CF17;
    v_E598 = v_CF16;
    v_E59E = 8;
}
#endif
