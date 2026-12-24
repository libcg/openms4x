/* obd_vin.c - OBD Mode 09 INF_VIN reply (obd_mode9_vin_reply, 430069 only). */
#include "ms43.h"

#include "protos.h"
#if SW_VERSION == 430069

extern void (*fc_0021C)(void);
extern uint8 base36_to_ascii(uint8 n);

extern uint8 v_40096, obd_tx_d0, obd_tx_d1, obd_tx_d2, obd_tx_d3, obd_tx_d4, obd_tx_len;
extern uint8 i_F751, i_F752, i_F753, i_F754, i_F755, i_F756, i_F757, i_F758;
extern uint8 i_F759, i_F75A, i_F75B, i_F75C, i_F75D, i_F75E, i_F75F, i_F760, i_F761;
extern uint8 i_F78C, i_F78D, i_F78E;
extern uint8 i_F906, i_F907, i_F908, i_F909;
extern huge_uint8 *i_hp_F906;
extern uint16 iw_F906, iw_F908;
extern uint8 x_u8_E378, x_u8_E379, x_u8_E37A, x_u8_E37B;
extern uint32 x_u32_E378;
extern uint8 obd_tx_more;

#pragma c166cc swtab 6C260
/* Decode base-36 VIN from fc_0021C and build OBD-II Mode 09 VIN response. */
void obd_mode9_vin_reply(void) /* 430069: 0x1653A */
{
    huge_uint8 *p;
    uint8 n;

    if (!obd_tx_more)
        v_40096 = 0;

    switch (v_40096) {
    case 0:
        obd_tx_d0 = v_40096 + 1;
        fc_0021C();
        i_F906 = i_F78E;
        i_F907 = i_F78D;
        i_F908 = i_F78C;
        i_F909 = 0;
        p = i_hp_F906 + 0x0284;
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
#pragma c166cc lshrptr
            x_u8_E37B = p[0];
            x_u8_E37A = p[1];
            x_u8_E379 = p[2];
            x_u8_E378 = p[3];
            i_F751 = base36_to_ascii((uint8)(x_u8_E37B & 0x3F));
            x_u32_E378 >>= 2;
            i_F752 = base36_to_ascii((uint8)(x_u8_E37A & 0x3F));
            x_u32_E378 >>= 2;
            i_F753 = base36_to_ascii((uint8)(x_u8_E379 & 0x3F));
            x_u32_E378 >>= 2;
            i_F754 = base36_to_ascii((uint8)(x_u8_E378 & 0x3F));

            x_u8_E37B = p[3];
            x_u8_E37A = p[4];
            x_u8_E379 = p[5];
            x_u8_E378 = p[6];
            i_F755 = base36_to_ascii((uint8)(x_u8_E37B & 0x3F));
            x_u32_E378 >>= 2;
            i_F756 = base36_to_ascii((uint8)(x_u8_E37A & 0x3F));
            x_u32_E378 >>= 2;
            i_F757 = base36_to_ascii((uint8)(x_u8_E379 & 0x3F));
            x_u32_E378 >>= 2;
            i_F758 = base36_to_ascii((uint8)(x_u8_E378 & 0x3F));

            x_u8_E37B = p[6];
            x_u8_E37A = p[7];
            x_u8_E379 = p[8];
            x_u8_E378 = p[9];
            i_F759 = base36_to_ascii((uint8)(x_u8_E37B & 0x3F));
            x_u32_E378 >>= 2;
            i_F75A = base36_to_ascii((uint8)(x_u8_E37A & 0x3F));
            x_u32_E378 >>= 2;
            i_F75B = base36_to_ascii((uint8)(x_u8_E379 & 0x3F));
            x_u32_E378 >>= 2;
            i_F75C = base36_to_ascii((uint8)(x_u8_E378 & 0x3F));

            x_u8_E37B = p[9];
            x_u8_E37A = p[10];
            x_u8_E379 = p[11];
            x_u8_E378 = p[12];
            i_F75D = base36_to_ascii((uint8)(x_u8_E37B & 0x3F));
            x_u32_E378 >>= 2;
            i_F75E = base36_to_ascii((uint8)(x_u8_E37A & 0x3F));
            x_u32_E378 >>= 2;
            i_F75F = base36_to_ascii((uint8)(x_u8_E379 & 0x3F));
            x_u32_E378 >>= 2;
            i_F760 = base36_to_ascii((uint8)(x_u8_E378 & 0x3F));

            x_u8_E37B = p[12];
            i_F761 = base36_to_ascii((uint8)(x_u8_E37B & 0x3F));
#pragma c166cc lshrptr off

            obd_tx_d1 = 0;
            obd_tx_d2 = 0;
            obd_tx_d3 = 0;
            obd_tx_d4 = i_F751;
        } else {
            obd_tx_d1 = 0;
            obd_tx_d2 = 0;
            obd_tx_d3 = 0;
            obd_tx_d4 = '0';
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 1:
        obd_tx_d0 = v_40096 + 1;
        if (iw_F906 | iw_F908) {
#pragma c166cc noxrnp
            obd_tx_d1 = i_F752;
            obd_tx_d2 = i_F753;
            obd_tx_d3 = i_F754;
            obd_tx_d4 = i_F755;
#pragma c166cc noxrnp off
        } else {
            obd_tx_d1 = '0';
            obd_tx_d2 = '0';
            obd_tx_d3 = '0';
            obd_tx_d4 = '0';
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 2:
        obd_tx_d0 = v_40096 + 1;
        if (iw_F906 | iw_F908) {
#pragma c166cc noxrnp
            obd_tx_d1 = i_F756;
            obd_tx_d2 = i_F757;
            obd_tx_d3 = i_F758;
            obd_tx_d4 = i_F759;
#pragma c166cc noxrnp off
        } else {
            obd_tx_d1 = '0';
            obd_tx_d2 = '0';
            obd_tx_d3 = '0';
            obd_tx_d4 = '0';
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 3:
        obd_tx_d0 = v_40096 + 1;
        if (iw_F906 | iw_F908) {
#pragma c166cc noxrnp
            obd_tx_d1 = i_F75A;
            obd_tx_d2 = i_F75B;
            obd_tx_d3 = i_F75C;
            obd_tx_d4 = i_F75D;
#pragma c166cc noxrnp off
        } else {
            obd_tx_d1 = '0';
            obd_tx_d2 = '0';
            obd_tx_d3 = '0';
            obd_tx_d4 = '0';
        }
        obd_tx_more = 1;
        v_40096++;
        break;
    case 4:
        obd_tx_d0 = v_40096 + 1;
        if (iw_F906 | iw_F908) {
#pragma c166cc noxrnp
            obd_tx_d1 = i_F75E;
            obd_tx_d2 = i_F75F;
            obd_tx_d3 = i_F760;
            obd_tx_d4 = i_F761;
#pragma c166cc noxrnp off
        } else {
            obd_tx_d1 = '0';
            obd_tx_d2 = '0';
            obd_tx_d3 = '0';
            obd_tx_d4 = '0';
        }
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}
#pragma c166cc swtab off

#endif
