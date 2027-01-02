/* misfire_rough.c - MS42 crankshaft roughness / torque-deviation filters. */
#include "ms42.h"

extern sint32 sl_FAFA;                 /* 0110C6: 0xFAFA */
extern sint16 sw_FAE2;                 /* 0110C6: 0xFAE2 */
extern sint16 sw_FAF2;                 /* 0110C6: 0xFAF2 */
extern uint16 w_FAA8;                  /* 0110C6: 0xFAA8 */

extern sint32 sl_E056;                 /* 0110C6: 0xE056 */
extern sint32 sl_E05A;                 /* 0110C6: 0xE05A */
extern sint16 sw_E04E;                 /* 0110C6: 0xE04E */
extern sint16 sw_E050;                 /* 0110C6: 0xE050 */
extern sint16 sw_E052;                 /* 0110C6: 0xE052 */
extern uint16 w_E054;                  /* 0110C6: 0xE054 */
extern uint16 w_E05E;                  /* 0110C6: 0xE05E */
extern uint16 w_E060;                  /* 0110C6: 0xE060 */

extern const uint16 c_480B2;           /* 0110C6: 0x480B2 */
extern const sint16 sc_480BA;          /* 0110C6: 0x480BA */
extern const sint16 sc_480BC;          /* 0110C6: 0x480BC */
extern const sint16 sc_48124;          /* 0110C6: 0x48124 */
extern const sint16 sc_4812E;          /* 0110C6: 0x4812E */
extern const uint16 c_48468;           /* 0110C6: 0x48468 */
extern const uint16 c_4846A;           /* 0110C6: 0x4846A */
extern const uint16 c_4846C;           /* 0110C6: 0x4846C */
extern const uint16 c_484B4;           /* 0110C6: 0x484B4 */

void f_25F0C(void) /* 0110C6: 0x25F0C */
{
    sint16 r;
    sint32 d;

    d = sl_FAFA / 0x0100L;
    d -= (sint32)sc_48124 * sw_FAE2;
    if (sl_FAFA > 0L) {
        if ((sl_E056 = (sl_E056 * (0x0100 - sc_480BA) + sc_480BA * d) / 0x0100L) < 0x6400L)
            sl_E056 = 0x6400L;
        r = (sint16)(sl_E056 >> 8);
    } else {
        if ((sl_E05A = (sl_E05A * (0x0100 - sc_480BA) + sc_480BA * d) / 0x0100L) > -0x6400L)
            sl_E05A = -0x6400L;
        r = (sint16)(-sl_E05A >> 8);
    }
    sw_E052 = (sint16)(((sint32)sc_480BC * r) >> 8);
    sw_E050 = (sint16)(((sint32)c_4846C * r) >> 8);
}

void f_260D4(void) /* 0110C6: 0x260D4 */
{
    uint32 d;

    if (w_FAA8 > w_E05E)
        d = (uint16)(w_FAA8 - w_E05E);
    else
        d = (uint16)(w_E05E - w_FAA8);
    if ((uint16)d > w_E060) {
        w_E060 = (uint16)d;
    } else if ((uint32)c_484B4 < d) {
        d = (uint32)c_48468 * w_E060;
        w_E060 = (uint16)(d >> 8);
    } else {
        d = (uint32)c_4846A * w_E060;
        w_E060 = (uint16)(d >> 8);
    }
    w_E05E = w_FAA8;
    if (sw_E050 > 0) {
        if (c_480B2 * w_E060 <= sw_E050)
            d = sw_E050 - c_480B2 * w_E060;
        else
            d = 0;
    } else {
        if (-sw_E050 >= c_480B2 * w_E060)
            d = -sw_E050 - c_480B2 * w_E060;
        else
            d = 0;
    }
    w_E054 = (uint16)d;
    if (sw_FAF2 > 0)
        sw_E04E = sw_E050 - sw_FAF2 * sc_4812E;
    else
        sw_E04E = sw_E050 - (-sw_FAF2) * sc_4812E;
}
