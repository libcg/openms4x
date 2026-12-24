/* obd_calid.c - OBD Mode 09 INF_CALID reply (obd_mode9_calid_reply). */
#include "ms43.h"

#include "protos.h"
extern void (*fc_0021C)(void);
extern const uint8 c_6FE80[7];

extern uint8 v_40096, obd_tx_len;
extern volatile uint8 obd_tx_d0, obd_tx_d1, obd_tx_d2, obd_tx_d3, obd_tx_d4;
extern uint8 i_F752, i_F753, i_F754;
extern uint8 i_F78C, i_F78D, i_F78E;
extern uint8 i_F906, i_F907, i_F908, i_F909;
extern huge_uint8 *i_hp_F906;
extern uint16 iw_F906, iw_F908;
extern uint8 x_u8_E378, x_u8_E379, x_u8_E37A, x_u8_E37B;
extern volatile uint32 x_u32_E378;
extern uint8 obd_tx_more;

#pragma c166cc swtab 6C250
/* Build OBD-II Mode 09 Calibration ID (CALID) response from fc_0021C. */
void obd_mode9_calid_reply(void) /* 430069: 0x1614C */
{
    huge_uint8 *p;
    uint8 n;

    if (!obd_tx_more)
        v_40096 = 0;

    switch (v_40096) {
    case 0:
#pragma c166cc novolb
        obd_tx_d0 = v_40096 + 1;
#pragma c166cc novolb off
        obd_tx_d1 = c_6FE80[0];
        obd_tx_d2 = c_6FE80[1];
        obd_tx_d3 = c_6FE80[2];
        obd_tx_d4 = c_6FE80[3];
        obd_tx_more = 1;
        v_40096++;
        break;
    case 1:
#pragma c166cc novolb
        obd_tx_d0 = v_40096 + 1;
#pragma c166cc novolb off
        obd_tx_d1 = c_6FE80[4];
        obd_tx_d2 = c_6FE80[5];
        obd_tx_d3 = c_6FE80[6];
        obd_tx_d4 = 0;
        obd_tx_more = 1;
        v_40096++;
        break;
    case 2:
    case 3:
#pragma c166cc novolb
        obd_tx_d0 = v_40096 + 1;
#pragma c166cc novolb off
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
        obd_tx_more = 1;
        v_40096++;
        break;
    case 4:
        obd_tx_d0 = v_40096 + 1;
        fc_0021C();
        i_F906 = i_F78E;
        i_F907 = i_F78D;
        i_F908 = i_F78C;
        i_F909 = 0;
        p = i_hp_F906 + 0x0295;
        i_hp_F906 = 0;
        n = 14;
        do {
            p -= 0x002E;
            if (*p != 0xFF) {
#pragma c166cc rvstore
                i_hp_F906 = p;
#pragma c166cc rvstore off
                break;
            }
            n--;
        } while (n > 0);
        if (iw_F906 | iw_F908) {
            x_u8_E37B = 0;
            x_u8_E37A = p[0];
            x_u8_E379 = p[1];
            x_u8_E378 = p[2];
            obd_tx_d1 = (uint8)(x_u32_E378 / 1000000UL);
            x_u32_E378 -= (uint32)obd_tx_d1 * 1000000UL;
            obd_tx_d1 |= 0x30;
            obd_tx_d2 = (uint8)(x_u32_E378 / 100000UL);
            x_u32_E378 -= (uint32)obd_tx_d2 * 100000UL;
            obd_tx_d2 |= 0x30;
            obd_tx_d3 = (uint8)((uint32)x_u32_E378 / 10000UL);
            x_u32_E378 -= (uint32)obd_tx_d3 * 10000U;
            obd_tx_d3 |= 0x30;
            obd_tx_d4 = (uint8)((uint32)x_u32_E378 / 1000UL);
            x_u32_E378 -= (uint32)obd_tx_d4 * 1000U;
            obd_tx_d4 |= 0x30;
            i_F752 = (uint8)((uint32)x_u32_E378 / 100UL);
            x_u32_E378 -= (uint32)i_F752 * 100U;
            i_F753 = (uint8)((uint32)x_u32_E378 / 10UL);
            x_u32_E378 -= (uint32)i_F753 * 10U;
            i_F754 = (uint8)x_u32_E378;
        } else {
            obd_tx_d1 = 0x30;
            obd_tx_d2 = 0x30;
            obd_tx_d3 = 0x30;
            obd_tx_d4 = 0x30;
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 5:
        obd_tx_d0 = v_40096 + 1;
        if (iw_F906 | iw_F908) {
            obd_tx_d1 = i_F752;
            obd_tx_d1 |= 0x30;
            obd_tx_d2 = i_F753;
            obd_tx_d2 |= 0x30;
            obd_tx_d3 = i_F754;
            obd_tx_d3 |= 0x30;
            obd_tx_d4 = 0;
        } else {
            obd_tx_d1 = 0x30;
            obd_tx_d2 = 0x30;
            obd_tx_d3 = 0x30;
            obd_tx_d4 = 0;
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 6:
    case 7:
#pragma c166cc novolb
        obd_tx_d0 = v_40096 + 1;
#pragma c166cc novolb off
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
        if (v_40096 < 7) {
            obd_tx_more = 1;
            v_40096++;
        } else {
            obd_tx_more = 0;
        }
        break;
    }

    obd_tx_len = 11;
}
#pragma c166cc swtab off
