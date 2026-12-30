/* ds2_actuators.c - MS42 DS2 actuator and output-test dispatch. */
#include "ms42.h"
#include "globals.h"
#include "ds2.h"
#include "boot/boot.h"

extern bit P6_FFCC_7;
extern volatile uint8 ONES_FF1E;
extern bit b_FD04_0, b_FD04_1, b_FD04_2, b_FD04_9, b_FD04_10, b_FD04_11, b_FD04_12, b_FD04_15;
extern bit b_FD06_0;
extern bit b_FD0C_11;
extern bit b_FD0E_0, b_FD0E_2, b_FD0E_6;
extern bit b_FD1A_12;
extern bit b_FD1C_1, b_FD1C_4;
extern bit b_FD22_11, b_FD22_12;
extern bit b_FD24_14;
extern bit b_FD26_0;
extern bit b_FD3C_2;
extern bit b_FD42_3;
extern bit b_FD54_10, b_FD54_11;
extern bit b_FD68_13, b_FD68_15;
extern bit b_FD6A_13, b_FD6A_15;
extern bit b_FD76_0, b_FD76_1, b_FD76_2, b_FD76_3, b_FD76_4, b_FD76_5;
extern bit b_FD76_6, b_FD76_7, b_FD76_8, b_FD76_9, b_FD76_10, b_FD76_11;
extern bit b_FD76_12, b_FD76_13, b_FD76_14, b_FD76_15;
extern bit b_FD78_0, b_FD78_2, b_FD78_3, b_FD78_4, b_FD78_5, b_FD78_6, b_FD78_7;
extern bit b_FD78_8, b_FD78_9, b_FD78_10, b_FD78_11, b_FD78_12, b_FD78_13, b_FD78_14, b_FD78_15;
extern bit b_FD7A_0, b_FD7A_1;
extern bit b_FD7C_6;
extern bit b_FDA6_0, b_FDA6_1, b_FDA6_4, b_FDA6_5, b_FDA6_9, b_FDA6_10, b_FDA6_13, b_FDA6_14;
extern bit b_FDA8_4;

extern uint16 w_FD76;                       /* 0110C6: 0xFD76 */
extern uint16 w_FD78;                       /* 0110C6: 0xFD78 */
extern uint16 w_FD7A;                       /* 0110C6: 0xFD7A */
extern uint16 w_FC84;                       /* 0110C6: 0xFC84 */
extern uint16 w_FA38;                       /* 0110C6: 0xFA38 */
extern uint16 w_F972;                       /* 0110C6: 0xF972 */
extern uint8 v_F919;                        /* 0110C6: 0xF919 */
extern uint8 v_E56D;                        /* 0110C6: 0xE56D */
extern uint16 w_E252;                       /* 0110C6: 0xE252 */
extern uint16 w_E16E;                       /* 0110C6: 0xE16E */
extern uint16 w_E064;                       /* 0110C6: 0xE064 */
extern uint8 v_D308, v_D309, v_D30A, v_D30D, v_D30F, v_D310;
extern uint16 w_D1D4;                       /* 0110C6: 0xD1D4 */
extern uint8 v_D19A, v_D19B, v_D19C, v_D19F, v_D1A1, v_D1A2;
extern uint16 w_D066;                       /* 0110C6: 0xD066 */
extern uint16 w_CF18, w_CF1A, w_CF1C, w_CF1E, w_CF20, w_CF22;
extern uint8 v_CF43, v_CF4D;
extern uint16 w_CF56, w_CF58, w_CF5A, w_CF5C, w_CF6C, w_CF7E, w_CF82;
extern uint16 w_CF88, w_CF8A, w_CF8C, w_CF8E, w_CF90;
extern uint8 v_CE64;                        /* 0110C6: 0xCE64 */
extern uint8 v_C624;                        /* 0110C6: 0xC624 */
extern uint8 v_C422, v_C442;
extern uint8 v_C320, v_C32C, v_C345, v_C37B, v_C37C;
extern uint8 v_C200, v_C209, v_C20A;
extern uint8 v_C192, v_C193;
extern uint8 v_C1AC, v_C1AD, v_C1AE, v_C1AF, v_C1B0, v_C1B1;
extern uint8 v_C1B2, v_C1B3, v_C1B4, v_C1B5, v_C1B6, v_C1B7;
extern uint8 v_C1C0, v_C1C9, v_C1D1, v_C1DB, v_C1E4, v_C1E5, v_C1E6;
extern uint8 v_C1F1, v_C1FB, v_C1FD, v_C1FF;

extern const uint8 c_4813B, c_4813C, c_4813D, c_4813E, c_4813F;
extern const uint8 c_48140, c_48141, c_48142, c_48143, c_48144, c_48145, c_48146, c_48147;
extern const uint8 c_48148, c_48149, c_4814A, c_4814B, c_4814E, c_4814F;
extern const uint8 c_48150, c_48151, c_48152, c_48153, c_48154, c_48155;
extern const uint8 c_48156, c_48157, c_48158, c_48159, c_4815A, c_4815B, c_4815C, c_4815D;
extern const uint8 c_48160, c_48161, c_48162, c_48163, c_48164, c_48166, c_48167;
extern const uint8 c_4842E;
extern const uint16 c_48464, c_48700, c_4874A;

extern bit f_124A8(void);                   /* 0110C6: 0x124A8 */
extern bit f_124BE(void);                   /* 0110C6: 0x124BE */
extern bit f_124D0(void);                   /* 0110C6: 0x124D0 */
extern bit f_1256A(void);                   /* 0110C6: 0x1256A */
extern bit f_1258C(void);                   /* 0110C6: 0x1258C */
extern bit f_125B8(void);                   /* 0110C6: 0x125B8 */
extern bit f_125DC(void);                   /* 0110C6: 0x125DC */
extern bit f_12606(void);                   /* 0110C6: 0x12606 */
extern bit f_12644(void);                   /* 0110C6: 0x12644 */
extern bit f_1269C(void);                   /* 0110C6: 0x1269C */
extern bit f_126C0(void);                   /* 0110C6: 0x126C0 */
extern void f_16898(void);                  /* 0110C6: 0x16898 */
extern void f_16FCE(uint16 a);              /* 0110C6: 0x16FCE */
extern void f_19B4E(void);                  /* 0110C6: 0x19B4E */
extern void f_1D226(void);                  /* 0110C6: 0x1D226 */
extern void f_3D114(void);                  /* 0110C6: 0x3D114 */
extern void f_3DCC8(void);                  /* 0110C6: 0x3DCC8 */
extern uint16 f_60174(uint16 a, uint16 b);  /* 0110C6: 0x60174 */
extern uint16 f_60220(uint16 a, uint16 b);  /* 0110C6: 0x60220 */
extern void f_60882(uint16 tbl, uint8 x);   /* 0110C6: 0x60882 */
extern void f_60916(uint16 tbl, uint16 x);  /* 0110C6: 0x60916 */
extern uint16 f_609D8(uint16 tbl);          /* 0110C6: 0x609D8 */

#if SW_GEN >= 0x0110AD
#define FAN_PWM_MIN 0x0028
#else
#define FAN_PWM_MIN 0x028F
#endif

#define FAN_PWM_UPDATE() do { \
    if (w_CF82 < c_48464) { \
        if (f_60220(w_FA38, w_E064) >= c_48700) { \
            if (b_FD54_11) { \
                w_CF82 += (uint16)w_E252 / 0x0140U; \
                if (w_E252 / 0x0140U > w_CF82) \
                    w_CF82 = 0xFFFFU; \
            } else { \
                w_CF82 += w_E252 >> 6; \
                if ((w_E252 >> 6) > w_CF82) \
                    w_CF82 = 0xFFFFU; \
            } \
        } \
    } else { \
        v_C200 = 7; \
    } \
    if (b_FD76_10) { \
        pwm = (uint16)v_C1D1 << 4; \
    } else { \
        f_60916(FAN_PWM_X_TBL, w_E252); \
        pwm = f_609D8(FAN_PWM_Z_TBL); \
        f_60882(FAN_CORR_X_TBL, v_C422); \
        pwm = f_60174(pwm, f_609D8(FAN_CORR_Z_TBL) - 0x0800); \
    } \
    if (pwm > 0x0FD6) \
        pwm = 0x0FD6; \
    if (pwm >= FAN_PWM_MIN && b_FD26_0) { \
        w_FC84 = (uint16)(((uint32)(uint16)(pwm << 4) * (uint16)0x61A8) >> 16); \
    } else { \
        w_FC84 = (uint16)(((uint32)(uint16)0x61A8 * (uint16)0x028F) >> 16); \
    } \
} while (0)

#if SW_GEN >= 0x0110AB
void f_214BC(void) /* 0110C6: 0x214BC */
{
    uint8 a;
    uint8 mask;
    uint16 pwm;

    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = 0;
    DS2_REPLY.len = DS2_LEN(1);
    if (v_C37B == 0) {
        switch (ds2_request.data[0]) {
        case 1:
            if (!b_FD54_11 && w_FD76 == 0 && w_FD78 == 0 && w_FD7A == 0) {
                v_C1DB = (v_C37B = 1);
                b_FD54_10 = 0;
                f_19B4E();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 2:
            if (!b_FDA8_4 && w_FD76 == 0 && w_FD78 == 0 && w_FD7A == 0) {
                v_C345 = (v_C37B = 1);
                f_3DCC8();
                f_3D114();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 3:
            if (!b_FD7C_6 && w_FD76 == 0 && w_FD78 == 0 && w_FD7A == 0) {
                v_C20A = (v_C37B = 1);
                v_C1FD = 0x10;
                b_FD7C_6 = 1;
                w_CF6C = w_F972;
                w_CF5C = 0;
                w_CF7E = 0;
                v_C209 = 0;
#if SW_GEN >= 0x0110C6
                w_CF90 = 0;
                w_CF8E = 0;
                w_CF8C = 0;
                w_CF88 = 0;
                w_CF8A = 0;
                v_C1FF = 0;
                if (v_C442 > c_4842E || c_4874A == 0) {
                    b_FD22_12 = 0;
                    b_FD22_11 = 1;
                } else {
                    b_FD22_12 = 1;
                    b_FD22_11 = 0;
                }
#endif
                w_E252 = 0;
                f_16FCE(0);
                f_16898();
                FAN_PWM_UPDATE();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 4:
            #if SW_GEN >= 0x0110C6
            if ((v_C1C0 == 5 || v_C1C0 == 3 || v_C1C0 == 4) &&
#else
            if ((v_C1C0 == 5 || v_C1C0 == 3 || v_C1C0 == 2) &&
#endif
                w_FD76 == 0 && w_FD78 == 0 && w_FD7A == 0) {
                v_C37C = 1;
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 5:
            if (!(b_FD3C_2 && w_FD76 == 0 && w_FD78 == 0 && w_FD7A == 0))
                DS2_REPLY.data[0] = 1;
            break;
        case 0xB1:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_0 = 1;
                    v_C1AC = ds2_request.data[2];
                    v_C1B2 = ds2_request.data[2];
                    w_CF18 = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB2:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_4 = 1;
                    v_C1B0 = ds2_request.data[2];
                    v_C1B6 = ds2_request.data[2];
                    w_CF20 = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB3:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_2 = 1;
                    v_C1AE = ds2_request.data[2];
                    v_C1B4 = ds2_request.data[2];
                    w_CF1C = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB4:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_5 = 1;
                    v_C1B1 = ds2_request.data[2];
                    v_C1B7 = ds2_request.data[2];
                    w_CF22 = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB5:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_1 = 1;
                    v_C1AD = ds2_request.data[2];
                    v_C1B3 = ds2_request.data[2];
                    w_CF1A = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB6:
            if (!b_FD76_13 && f_124A8()) {
                if (ds2_request.data[1] >= c_48145 && ds2_request.data[1] <= c_48144 &&
                    ds2_request.data[2] >= c_48147 && ds2_request.data[2] <= c_48146) {
                    b_FD76_3 = 1;
                    v_C1AF = ds2_request.data[2];
                    v_C1B5 = ds2_request.data[2];
                    w_CF1E = (uint16)ds2_request.data[1] << 1;
                    b_FD24_14 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xB7:
            if (f_1258C()) {
                a = ds2_request.data[1];
                if (a >= c_48143 && a <= c_48142) {
                    b_FD76_6 = 1;
                    v_C1E4 = a;
                    b_FD1C_4 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xEA:
            f_1D226();
            break;
        case 0x81:
            a = ds2_request.data[1];
            if (!b_FDA6_4 || a != 0xFF) {
                if (a == 0xFF || a == 0) {
                    w_CF58 = 0x07D0;
                    if (f_125B8()) {
                        b_FD76_7 = 1;
                        if (a == 0xFF)
                            b_FDA6_4 = 1;
                        else
                            b_FDA6_4 = 0;
                    } else {
                        w_CF58 = 0;
                        DS2_REPLY.data[0] = 1;
                    }
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x85:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD76_8 = 1;
                    if (a == 0xFF)
                        P6_FFCC_7 = 0;
                    else
                        P6_FFCC_7 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xBA:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD76_9 = 1;
                    if (a == 0xFF)
                        b_FDA6_9 = 1;
                    else
                        b_FDA6_9 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xBB:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a >= c_4813F && a <= c_4813E) {
                    b_FD76_10 = 1;
                    v_C1D1 = a;
                    FAN_PWM_UPDATE();
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x82:
            if (f_1256A()) {
                a = ds2_request.data[1];
                if (a >= 1 && a <= 0x3F) {
                    b_FD76_11 = 1;
                    v_C193 = a;
                    v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x83:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a >= c_48141 && a <= c_48140) {
                    b_FD76_12 = 1;
                    v_C320 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x84:
            w_CF5A = 0x07D0;
            if (!b_FD76_0 && !b_FD76_1 && !b_FD76_2 && !b_FD76_3 && !b_FD76_4 && !b_FD76_5 && f_125DC()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD76_13 = 1;
                    if (a == 0xFF)
                        b_FDA6_13 = 1;
                    else
                        b_FDA6_13 = 0;
                } else {
                    w_CF5A = 0;
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                w_CF5A = 0;
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x86:
            w_CF56 = 0x7530;
            if (f_1269C()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD76_14 = 1;
                    if (a == 0xFF)
                        b_FDA6_10 = 1;
                    else
                        b_FDA6_10 = 0;
                } else {
                    w_CF56 = 0;
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                w_CF56 = 0;
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x87:
            if (b_FD04_2) {
                if (f_124D0()) {
                    a = ds2_request.data[1];
                    if (a == 0xFF || a == 0) {
                        b_FD76_15 = 1;
                        if (a == 0xFF)
                            b_FDA6_0 = 0;
                        else
                            b_FDA6_0 = 1;
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x88:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD78_0 = 1;
                    if (a == 0xFF)
                        b_FDA6_5 = 1;
                    else
                        b_FDA6_5 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x8B:
            f_1D226();
            break;
        case 0x8A:
            if (b_FD04_1) {
                if (f_124BE()) {
                    a = ds2_request.data[1];
                    if (a == 0xFF || a == 0) {
                        b_FD78_2 = 1;
                        if (a == 0xFF)
                            b_FDA6_14 = 1;
                        else
                            b_FDA6_14 = 0;
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x8E:
            if (b_FD04_0) {
                if (f_124BE()) {
                    a = ds2_request.data[1];
                    if (a >= c_4813D && a <= c_4813C) {
                        b_FD78_3 = 1;
                        v_C32C = a;
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x90:
            if (f_12606()) {
                a = ds2_request.data[1];
                if (a >= c_48167 && a <= c_48166) {
                    b_FD78_4 = 1;
                    w_E16E = (uint16)a << 5;
                    b_FD1C_4 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x91:
            if (b_FD04_15 || !b_FD06_0) {
                if (f_124BE()) {
                    a = ds2_request.data[1];
                    if (a == 0xFF || a == 0) {
                        b_FD78_5 = 1;
                        if (a == 0xFF)
                            b_FD1C_1 = 1;
                        else
                            b_FD1C_1 = 0;
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x92:
            if (f_124BE()) {
                a = ds2_request.data[2];
                if (ds2_request.data[1] <= c_4813B && (a == 0xFF || a == 0)) {
                    b_FD78_6 = 1;
                    v_C1E6 = ds2_request.data[1];
                    if (a == 0xFF)
                        b_FD1A_12 = 1;
                    else
                        b_FD1A_12 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x93:
            if (b_FD42_3) {
                if (f_12644()) {
                    a = ds2_request.data[1];
                    if (b_FD04_9)
                        mask = 0xFE;
                    else if (b_FD04_10)
                        mask = 0xFC;
                    else if (b_FD04_11)
                        mask = 0xFA;
                    else if (b_FD04_12)
                        mask = 0xF0;
                    else
                        mask = ONES_FF1E;
                    if (a >= c_48162 && a <= c_48160 &&
                        ds2_request.data[2] >= 1 && (uint8)(uint8)(ds2_request.data[2] & mask) == 0) {
                        if ((ds2_request.data[2] & 3) != 0) {
                            if (!(v_C1C0 == 3 && a <= c_48161) && v_C1C0 != 4 && v_C1C0 != 5)
                                DS2_REPLY.data[0] = 1;
                        }
                        if (DS2_REPLY.data[0] == 1)
                            break;
                        if ((ds2_request.data[2] & 0x0C) != 0) {
                            if (v_C1C9 != 4 && v_C1C9 != 5)
                                DS2_REPLY.data[0] = 1;
                        }
                        if (DS2_REPLY.data[0] == 1)
                            break;
                        b_FD78_7 = 1;
                        if ((ds2_request.data[2] & 1) != 0) {
                            b_FD0C_11 = 1;
                            v_CF43 = a;
                        }
                        if ((ds2_request.data[2] & 2) != 0) {
                            b_FD0E_0 = 1;
                            v_CF4D = a;
                        }
                        if ((ds2_request.data[2] & 4) != 0) {
                            b_FD0E_2 = 1;
                            v_C1F1 = a;
                        }
                        if ((ds2_request.data[2] & 8) != 0) {
                            b_FD0E_6 = 1;
                            v_C1FB = a;
                        }
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x94:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b_FD78_8 = 1;
                    if (a == 0xFF)
                        b_FDA6_1 = 1;
                    else
                        b_FDA6_1 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x95:
            if (f_1258C()) {
                a = ds2_request.data[1];
                if (a >= c_48164 && a <= c_48163) {
                    b_FD78_9 = 1;
                    v_C1E5 = a;
                    b_FD1C_4 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xEB:
            f_1D226();
            break;
        case 0xA0:
            if (!b_FD78_12 && !b_FD78_14 && !b_FD7A_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a > ds2_request.data[2] &&
                    a >= c_48153 && a <= c_48152 &&
                    ds2_request.data[2] >= c_48153 && ds2_request.data[2] <= c_48152) {
                    b_FD78_10 = 1;
                    v_D1A1 = 1;
                    b_FD68_13 = 1;
                    v_D19B = a;
                    v_D19C = ds2_request.data[2];
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA1:
            if (!b_FD78_13 && !b_FD78_15 && !b_FD7A_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a < ds2_request.data[2] &&
                    a <= c_48155 && a >= c_48154 &&
                    ds2_request.data[2] <= c_48155 && ds2_request.data[2] >= c_48154) {
                    b_FD78_11 = 1;
                    v_D30F = 1;
                    b_FD6A_13 = 1;
                    v_D309 = a;
                    v_D30A = ds2_request.data[2];
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA2:
            if (!b_FD78_10 && !b_FD78_14 && !b_FD7A_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c_48157 && a <= c_48156 &&
                    ds2_request.data[2] >= c_4815B && ds2_request.data[2] <= c_4815A) {
                    b_FD78_12 = 1;
                    v_D1A2 = 1;
                    b_FD68_15 = 1;
                    v_D19A = a;
                    w_D066 = (uint16)ds2_request.data[2] * 100;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA3:
            if (!b_FD78_11 && !b_FD78_15 && !b_FD7A_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a <= c_48159 && a >= c_48158 &&
                    ds2_request.data[2] >= c_4815D && ds2_request.data[2] <= c_4815C) {
                    b_FD78_13 = 1;
                    v_D310 = 1;
                    b_FD6A_15 = 1;
                    v_D308 = a;
                    w_D1D4 = (uint16)ds2_request.data[2] * 100;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA4:
            if (!b_FD78_10 && !b_FD78_12 && !b_FD7A_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c_4814F && a <= c_4814E) {
                    b_FD78_14 = 1;
                    v_D19A = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA5:
            if (!b_FD78_11 && !b_FD78_13 && !b_FD7A_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a <= c_48151 && a >= c_48150) {
                    b_FD78_15 = 1;
                    v_D308 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA6:
            if (!b_FD78_10 && !b_FD78_12 && !b_FD78_14 && f_124D0()) {
                a = ds2_request.data[1];
                if (a >= c_48149 && a <= c_48148) {
                    b_FD7A_0 = 1;
                    v_D19F = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA7:
            if (!b_FD78_11 && !b_FD78_13 && !b_FD78_15 && f_124D0()) {
                a = ds2_request.data[1];
                if (a >= c_4814B && a <= c_4814A) {
                    b_FD7A_1 = 1;
                    v_D30D = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        default:
            f_1D226();
            break;
        }
    } else {
        DS2_REPLY.data[0] = 1;
    }
}

#else /* SW_GEN < 0x0110AB */

extern bit f_124E8(void);
extern bit f_1250E(void);
extern bit f_1254E(void);
extern bit f25_12478(void);
extern bit f25_124D4(void);

extern uint16 w25_FD72, w25_FD74, w25_FD76;
extern bit b25_FD04_11;
extern bit b25_FD06_0, b25_FD06_2, b25_FD06_5;
extern bit b25_FD0C_0;
extern bit b25_FD18_3, b25_FD18_7, b25_FD18_8, b25_FD18_9, b25_FD18_10;
extern bit b25_FD1A_7, b25_FD1A_9;
extern bit b25_FD2E_2;
extern bit b25_FD34_3;
extern bit b25_FD5A_13, b25_FD5A_15;
extern bit b25_FD5C_13, b25_FD5C_15;
extern bit b25_FD6E_6;
extern bit b25_FD70_10, b25_FD70_11;
extern bit b25_FD72_0, b25_FD72_1, b25_FD72_2, b25_FD72_3, b25_FD72_4, b25_FD72_5;
extern bit b25_FD72_6, b25_FD72_7, b25_FD72_8, b25_FD72_9, b25_FD72_10, b25_FD72_11;
extern bit b25_FD72_12, b25_FD72_13, b25_FD72_14, b25_FD72_15;
extern bit b25_FD74_0, b25_FD74_2, b25_FD74_3, b25_FD74_4, b25_FD74_5;
extern bit b25_FD74_6, b25_FD74_7, b25_FD74_8, b25_FD74_9, b25_FD74_10, b25_FD74_11;
extern bit b25_FD74_12, b25_FD74_13, b25_FD74_14, b25_FD74_15;
extern bit b25_FD76_0, b25_FD76_1;
extern bit b25_FD98_0, b25_FD98_1, b25_FD98_4, b25_FD98_5, b25_FD98_9, b25_FD98_10, b25_FD98_13, b25_FD98_14;
extern bit b25_FD9A_4;

extern uint16 w25_C194, w25_C1E4, w25_C26E, w25_C386, w25_C424;
extern uint8  v25_C3AF, v25_C3B9;
extern uint16 w25_C54A, w25_C7AA;
extern uint8  v25_C678, v25_C679, v25_C67A, v25_C67D, v25_C67F, v25_C680;
extern uint8  v25_C8D8, v25_C8D9, v25_C8DA, v25_C8DD, v25_C8DF, v25_C8E0;
extern uint16 w25_C9A4, w25_C9B4, w25_C9C4, w25_C9C8, w25_C9EA, w25_C9EC, w25_C9EE, w25_C9F0;
extern uint8  v25_CA3A, v25_CA42, v25_CA52, v25_CA93, v25_CA96, v25_CAA0, v25_CAAD;
extern uint8  v25_CAE3, v25_CAE4;
extern uint8  v25_CCC2, v25_CCC3, v25_CCC4, v25_CCC5, v25_CCC6, v25_CCC7;
extern uint8  v25_CCC8, v25_CCC9, v25_CCCA, v25_CCCB, v25_CCCC, v25_CCCD;
extern uint8  v25_CCD7, v25_CCE1, v25_CCF2;
extern uint8  v25_E048, v25_E071, v25_E072, v25_E101, v25_E39D;
extern uint16 w25_F942, w25_F944, w25_F946, w25_F948, w25_F94A, w25_F94C;
extern uint8  v25_F9ED, v25_F9F2, v25_F9F3, v25_F9F4, v25_F9F5, v25_F9FC;
extern uint16 w25_FB60;

extern const uint8 c25_48147, c25_48148, c25_48149, c25_4814A, c25_4814B, c25_4814C, c25_4814D;
extern const uint8 c25_4814E, c25_4814F, c25_48150, c25_48151, c25_48152, c25_48153;
extern const uint8 c25_48154, c25_48155, c25_48156, c25_48157, c25_4815A, c25_4815B, c25_4815C, c25_4815D;
extern const uint8 c25_4815E, c25_4815F, c25_48160, c25_48161, c25_48162, c25_48163, c25_48164, c25_48165;
extern const uint8 c25_48166, c25_48167, c25_48168, c25_48169, c25_4816C, c25_4816D, c25_4816F, c25_48170;
extern const uint8 c25_48172, c25_48173;
extern const uint16 c25_48416, c25_4856E;

#define FAN_PWM_UPDATE_25() do { \
    if (w25_C9C8 < c25_48416) { \
        if (f_60220(w25_C1E4, w25_C386) >= c25_4856E) { \
            if (b25_FD70_11) { \
                w25_C9C8 += (uint16)w25_C424 / 0x0140U; \
                if (w25_C424 / 0x0140U > w25_C9C8) \
                    w25_C9C8 = 0xFFFFU; \
            } else { \
                w25_C9C8 += w25_C424 >> 6; \
                if ((w25_C424 >> 6) > w25_C9C8) \
                    w25_C9C8 = 0xFFFFU; \
            } \
        } \
    } else { \
        v25_CA96 = 7; \
    } \
    f_60916(0x12B8, w25_C424); \
    pwm = f_609D8(0x3D2E); \
    f_60882(0x0AAD, v25_E048); \
    pwm = f_60174(pwm, f_609D8(0x3E28) - 0x0800); \
    if (pwm > 0x0FFF) \
        pwm = 0x0FFF; \
    if (pwm >= 0x0020 && b25_FD1A_9) { \
        w25_FB60 = (uint16)(((uint32)(uint16)(pwm << 4) * (uint16)0x61A8) >> 16); \
    } else { \
        w25_FB60 = (uint16)(((uint32)(uint16)0x61A8 * (uint16)0x0200) >> 16); \
    } \
} while (0)

#define INJ_TEST_25(bitf, base, cnt, pw) do { \
    if (!b25_FD72_13 && f_124A8()) { \
        if (ds2_request.data[1] >= c25_48151 && ds2_request.data[1] <= c25_48150 && \
            ds2_request.data[2] >= c25_48153 && ds2_request.data[2] <= c25_48152) { \
            bitf = 1; \
            base = ds2_request.data[2]; \
            cnt = ds2_request.data[2]; \
            pw = (uint16)ds2_request.data[1] << 1; \
            b25_FD1A_7 = 1; \
        } else { \
            DS2_REPLY.data[0] = 2; \
        } \
    } else { \
        DS2_REPLY.data[0] = 1; \
    } \
} while (0)

void f_214BC(void) /* 0110C6: 0x214BC */
{
    uint16 pwm;
    uint8 a;
    uint8 mask;

    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = 0;
    DS2_REPLY.len = DS2_LEN(1);
    if (v25_E071 == 0) {
        switch (ds2_request.data[0]) {
        case 1:
            if (!b25_FD70_11 && w25_FD72 == 0 && w25_FD74 == 0 && w25_FD76 == 0) {
                v25_CAAD = (v25_E071 = 1);
                b25_FD70_10 = 0;
                f_19B4E();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 2:
            if (!b25_FD9A_4 && w25_FD72 == 0 && w25_FD74 == 0 && w25_FD76 == 0) {
                v25_CA3A = (v25_E071 = 1);
                f_3DCC8();
                f_3D114();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 3:
            if (!b25_FD6E_6 && w25_FD72 == 0 && w25_FD74 == 0 && w25_FD76 == 0) {
                v25_CAA0 = (v25_E071 = 1);
                v25_CA93 = 0x10;
                b25_FD6E_6 = 1;
                w25_C9B4 = w25_C194;
                w25_C9A4 = 0;
                w25_C9C4 = 0;
                w25_C424 = 0;
                f_16FCE(0);
                f_16898();
                if (b25_FD72_10)
                    w25_C424 = (uint16)v25_CCF2 << 4;
                FAN_PWM_UPDATE_25();
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 4:
            if ((v25_CA42 == 5 || v25_CA42 == 3 || v25_CA42 == 2) &&
                w25_FD72 == 0 && w25_FD74 == 0 && w25_FD76 == 0) {
                v25_E072 = 1;
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 5:
            if (!b25_FD2E_2 || w25_FD72 != 0 || w25_FD74 != 0 || w25_FD76 != 0)
                DS2_REPLY.data[0] = 1;
            break;
        case 0xB1: INJ_TEST_25(b25_FD72_0, v25_CCC2, v25_CCC8, w25_F942); break;
        case 0xB2: INJ_TEST_25(b25_FD72_4, v25_CCC6, v25_CCCC, w25_F94A); break;
        case 0xB3: INJ_TEST_25(b25_FD72_2, v25_CCC4, v25_CCCA, w25_F946); break;
        case 0xB4: INJ_TEST_25(b25_FD72_5, v25_CCC7, v25_CCCD, w25_F94C); break;
        case 0xB5: INJ_TEST_25(b25_FD72_1, v25_CCC3, v25_CCC9, w25_F944); break;
        case 0xB6: INJ_TEST_25(b25_FD72_3, v25_CCC5, v25_CCCB, w25_F948); break;
        case 0xB7:
            if (f_1258C()) {
                a = ds2_request.data[1];
                if (a >= c25_4814F && a <= c25_4814E) {
                    b25_FD72_6 = 1;
                    v25_CAE3 = a;
                    b25_FD18_3 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xEA:
            f_1D226();
            break;
        case 0x81:
            a = ds2_request.data[1];
            if (!b25_FD98_4 || a != 0xFF) {
                if (a == 0xFF || a == 0) {
                    w25_C9EE = 0x07D0;
                    if (f_125B8()) {
                        b25_FD72_7 = 1;
                        if (a == 0xFF)
                            b25_FD98_4 = 1;
                        else
                            b25_FD98_4 = 0;
                    } else {
                        w25_C9EE = 0;
                        DS2_REPLY.data[0] = 1;
                    }
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x85:
            w25_C9EA = 0x4650;
            if (f_125DC()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD72_8 = 1;
                    if (a == 0xFF)
                        P6_FFCC_7 = 0;
                    else
                        P6_FFCC_7 = 1;
                } else {
                    w25_C9EA = 0;
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                w25_C9EA = 0;
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xBA:
            if (f25_12478()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD72_9 = 1;
                    if (a == 0xFF)
                        b25_FD98_9 = 1;
                    else
                        b25_FD98_9 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xBB:
            if (f_124E8()) {
                a = ds2_request.data[1];
                if (a >= c25_4814B && a <= c25_4814A) {
                    b25_FD72_10 = 1;
                    v25_CCF2 = a;
                    w25_C424 = (uint16)v25_CCF2 << 4;
                    w25_C424 = (uint16)v25_CCF2 << 4;
                    FAN_PWM_UPDATE_25();
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x82:
            if (f_1256A()) {
                a = ds2_request.data[1];
                if (a >= 1 && a <= 0x3F) {
                    b25_FD72_11 = 1;
                    v25_F9F3 = a;
                    v25_E39D = v25_F9F2 | v25_F9F3 | v25_F9F4 | v25_F9FC | v25_F9F5;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x83:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a >= c25_4814D && a <= c25_4814C) {
                    b25_FD72_12 = 1;
                    v25_F9ED = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x84:
            w25_C9F0 = 0x07D0;
            if (!b25_FD72_0 && !b25_FD72_1 && !b25_FD72_2 &&
                !b25_FD72_3 && !b25_FD72_4 && !b25_FD72_5 && f25_124D4()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD72_13 = 1;
                    if (a == 0xFF)
                        b25_FD98_13 = 1;
                    else
                        b25_FD98_13 = 0;
                } else {
                    w25_C9F0 = 0;
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                w25_C9F0 = 0;
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x86:
            w25_C9EC = 0x7530;
            if (f_1269C()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD72_14 = 1;
                    if (a == 0xFF)
                        b25_FD98_10 = 1;
                    else
                        b25_FD98_10 = 0;
                } else {
                    w25_C9EC = 0;
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                w25_C9EC = 0;
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x87:
            if (f_1256A()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD72_15 = 1;
                    if (a == 0xFF)
                        b25_FD98_0 = 0;
                    else
                        b25_FD98_0 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x88:
            if (f_1254E()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD74_0 = 1;
                    if (a == 0xFF)
                        b25_FD98_5 = 1;
                    else
                        b25_FD98_5 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x8B:
            f_1D226();
            break;
        case 0x8A:
            if (f_1250E()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD74_2 = 1;
                    if (a == 0xFF)
                        b25_FD98_14 = 1;
                    else
                        b25_FD98_14 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x8E:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a >= c25_48149 && a <= c25_48148) {
                    b25_FD74_3 = 1;
                    v25_CA52 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x90:
            if (f_12606()) {
                a = ds2_request.data[1];
                if (a >= c25_48173 && a <= c25_48172) {
                    b25_FD74_4 = 1;
                    w25_C26E = (uint16)a << 5;
                    b25_FD18_3 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x91:
            if (f_124BE()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD74_5 = 1;
                    if (a == 0xFF)
                        b25_FD0C_0 = 1;
                    else
                        b25_FD0C_0 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x92:
            if (f_124A8()) {
                a = ds2_request.data[1];
                if (a <= c25_48147) {
                    b25_FD74_6 = 1;
                    v25_E101 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x93:
            if (b25_FD34_3) {
                if (f_12644()) {
                    a = ds2_request.data[1];
                    if (b25_FD18_7)
                        mask = 0xFE;
                    else if (b25_FD18_8)
                        mask = 0xFC;
                    else if (b25_FD18_9)
                        mask = 0xFA;
                    else if (b25_FD18_10)
                        mask = 0xF0;
                    else
                        mask = ONES_FF1E;
                    if (a >= c25_4816D && a <= c25_4816C &&
                        ds2_request.data[2] >= 1 && (uint8)(uint8)(ds2_request.data[2] & mask) == 0) {
                        b25_FD74_7 = 1;
                        if (ds2_request.data[2] & 1) {
                            b25_FD04_11 = 1;
                            v25_C3AF = a;
                        }
                        if (ds2_request.data[2] & 2) {
                            b25_FD06_0 = 1;
                            v25_C3B9 = a;
                        }
                        if (ds2_request.data[2] & 4) {
                            b25_FD06_2 = 1;
                            v25_CCD7 = a;
                        }
                        if (ds2_request.data[2] & 8) {
                            b25_FD06_5 = 1;
                            v25_CCE1 = a;
                        }
                    } else {
                        DS2_REPLY.data[0] = 2;
                    }
                } else {
                    DS2_REPLY.data[0] = 1;
                }
            } else {
                f_1D226();
            }
            break;
        case 0x94:
            if (f_1254E()) {
                a = ds2_request.data[1];
                if (a == 0xFF || a == 0) {
                    b25_FD74_8 = 1;
                    if (a == 0xFF)
                        b25_FD98_1 = 1;
                    else
                        b25_FD98_1 = 0;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0x95:
            if (f_1258C()) {
                a = ds2_request.data[1];
                if (a >= c25_48170 && a <= c25_4816F) {
                    b25_FD74_9 = 1;
                    v25_CAE4 = a;
                    b25_FD18_3 = 1;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xEB:
            f_1D226();
            break;
        case 0xA0:
            if (!b25_FD74_12 && !b25_FD74_14 && !b25_FD76_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a > ds2_request.data[2] &&
                    a >= c25_4815F && a <= c25_4815E &&
                    ds2_request.data[2] >= c25_4815F && ds2_request.data[2] <= c25_4815E) {
                    b25_FD74_10 = 1;
                    v25_C67F = 1;
                    b25_FD5A_13 = 1;
                    v25_C679 = a;
                    v25_C67A = ds2_request.data[2];
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA1:
            if (!b25_FD74_13 && !b25_FD74_15 && !b25_FD76_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a < ds2_request.data[2] &&
                    a <= c25_48161 && a >= c25_48160 &&
                    ds2_request.data[2] <= c25_48161 && ds2_request.data[2] >= c25_48160) {
                    b25_FD74_11 = 1;
                    v25_C8DF = 1;
                    b25_FD5C_13 = 1;
                    v25_C8D9 = a;
                    v25_C8DA = ds2_request.data[2];
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA2:
            if (!b25_FD74_10 && !b25_FD74_14 && !b25_FD76_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c25_48163 && a <= c25_48162 &&
                    ds2_request.data[2] >= c25_48167 && ds2_request.data[2] <= c25_48166) {
                    b25_FD74_12 = 1;
                    v25_C680 = 1;
                    b25_FD5A_15 = 1;
                    v25_C678 = a;
                    w25_C54A = (uint16)ds2_request.data[2] * 100;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA3:
            if (!b25_FD74_11 && !b25_FD74_15 && !b25_FD76_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a <= c25_48165 && a >= c25_48164 &&
                    ds2_request.data[2] >= c25_48169 && ds2_request.data[2] <= c25_48168) {
                    b25_FD74_13 = 1;
                    v25_C8E0 = 1;
                    b25_FD5C_15 = 1;
                    v25_C8D8 = a;
                    w25_C7AA = (uint16)ds2_request.data[2] * 100;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA4:
            if (!b25_FD74_10 && !b25_FD74_12 && !b25_FD76_0 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c25_4815B && a <= c25_4815A) {
                    b25_FD74_14 = 1;
                    v25_C678 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA5:
            if (!b25_FD74_11 && !b25_FD74_13 && !b25_FD76_1 && f_126C0()) {
                a = ds2_request.data[1];
                if (a <= c25_4815D && a >= c25_4815C) {
                    b25_FD74_15 = 1;
                    v25_C8D8 = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA6:
            if (!b25_FD74_10 && !b25_FD74_12 && !b25_FD74_14 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c25_48155 && a <= c25_48154) {
                    b25_FD76_0 = 1;
                    v25_C67D = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        case 0xA7:
            if (!b25_FD74_11 && !b25_FD74_13 && !b25_FD74_15 && f_126C0()) {
                a = ds2_request.data[1];
                if (a >= c25_48157 && a <= c25_48156) {
                    b25_FD76_1 = 1;
                    v25_C8DD = a;
                } else {
                    DS2_REPLY.data[0] = 2;
                }
            } else {
                DS2_REPLY.data[0] = 1;
            }
            break;
        default:
            f_1D226();
            break;
        }
    } else {
        DS2_REPLY.data[0] = 1;
    }
}
#endif
