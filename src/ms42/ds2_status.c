/* ds2_status.c - MS42 DS2 diagnostic status readout dispatcher (f_20054). */
#include "ms42.h"
#include "ds2.h"

extern void f_1D226(void);              /* 0110C6: 0x1D226, DS2 parameter error */
extern void f_1D242(void);              /* 0110C6: 0x1D242, DS2 empty ACK */
extern uint16 f_22D18(uint16 id);       /* 0110C6: 0x22D18, DS2 analog/channel read */
extern void f_72DAA(void);              /* 0110C6: 0x72DAA */

extern volatile uint16 DPP0_FE00;

extern uint8 v_F7A1, v_F7A2, v_F7A5;
extern uint8 i_F7A3[];

extern uint8 v_C37E;
extern uint8 i_C37F[];

extern uint8 c_01A9; /* 0110C6: 0x481A9 */
extern uint8 c_01C3; /* 0110C6: 0x481C3 */

extern uint8 v_C1C0, v_C1C9, v_C1D2, v_C1E3, v_C1EE, v_C1F8;
extern uint8 v_C309, v_C30B, v_C326;
extern uint8 v_C422, v_C424, v_C425, v_C426, v_C442;
extern uint8 v_C611;
extern uint8 v_CE3E, v_CE6A;
extern uint8 v_CF16, v_CF17, v_CF40, v_CF4A;
extern uint8 v_D043, v_D06D, v_D08E, v_D090;
extern uint8 v_D194, v_D1B1, v_D1DB, v_D1FC, v_D1FE;
extern uint8 v_D302;
#if SW_GEN < 0x0110AB
extern uint8 v25_C675, v25_C8D5;
#endif
extern uint8 v_E0AB, v_E0B8, v_E0B9, v_E0BA, v_E0BB, v_E0BC, v_E0BD, v_E0BE, v_E0BF;
extern uint8 v_E0C0, v_E0C1, v_E0C2, v_E0C3;
extern uint8 v_E0DE, v_E0DF, v_E0E0, v_E0E1, v_E0E2, v_E0E3, v_E0E4, v_E0E5;
extern uint8 v_E0E6, v_E0E7, v_E0E8, v_E0E9, v_E0FF;
extern uint8 v_E114, v_E115, v_E144, v_E145, v_E148, v_E149, v_E14A, v_E14B, v_E14C, v_E14D;
extern uint8 v_E1C6, v_E1C7, v_E1C8, v_E1C9;
extern uint16 w_E33C, w_E33E, w_E426, w_E428;
extern uint8 v_E340, v_E341, v_E34A, v_E34B, v_E350, v_E351, v_E39E, v_E39F;
extern uint8 v_E42A, v_E42B, v_E434, v_E435, v_E43A, v_E43B;
extern uint8 v_E53D, v_E597, v_E598, v_E599, v_E59A;
extern uint8 i_E592[];
extern uint8 v_FA22, v_FA23, v_FA26, v_FA27, v_FA4A, v_FA4B;
extern uint8 v_FA81, v_FA87, v_FA99, v_FAB7, v_FAF8;

extern uint16 w_FD42;
extern bit b_FD02_11, b_FD02_13, b_FD02_14;
extern bit b_FD04_0, b_FD04_1, b_FD04_2, b_FD04_7, b_FD04_8, b_FD04_9;
extern bit b_FD04_10, b_FD04_11, b_FD04_12, b_FD04_13, b_FD04_14, b_FD04_15;
extern bit b_FD06_0;
extern bit b_FD1A_10, b_FD1A_11;
extern bit b_FD1C_0, b_FD1C_1, b_FD1C_10, b_FD1C_11;
extern bit b_FD3C_1, b_FD3C_2, b_FD3C_3, b_FD3C_4, b_FD3C_5;
extern bit b_FD40_5;
extern bit b_FD42_0, b_FD42_1, b_FD42_2, b_FD42_3, b_FD42_4, b_FD42_5;
extern bit b_FD42_6, b_FD42_7, b_FD42_8;
extern bit b_FD46_3, b_FD46_4;
extern bit b_FD5A_1, b_FD5A_9;
extern bit b_FD5E_10, b_FD5E_11;
extern bit b_FD64_3;
extern bit b_FD78_5;
extern bit b_FD7E_1;
extern bit b_FDA0_15, b_FDA2_15;
extern bit b_FDA8_0, b_FDA8_1, b_FDA8_4, b_FDA8_5, b_FDA8_9, b_FDA8_10, b_FDA8_13, b_FDA8_14;

/* DS2 status readout dispatcher (subcommands 0..4, 0x90..0x94, 0xA2, 0xA3,
 * 0xB0, 0xFF): custom memory/channel list setup & read, live engine status,
 * digital I/O & monitor status bitfields, adaptation values, roughness &
 * misfire counters. */
void f_20054(void) /* 0110C6: 0x20054 */
{
#if SW_GEN >= 0x0110AB
    auto uint8 *p;
    uint16 tmp;
    uint8 *dst;
    uint8 *desc;
    uint8 i;
#else
    auto uint8 i;
    uint16 tmp;
    uint8 *p;
    uint8 *dst;
    uint8 *desc;
#endif

    switch (v_F7A1) {
    case 0:
        if (b_FD1C_11) {
            desc = i_C37F;
            dst = DS2_REPLY.data;
            for (i = 0; i < v_C37E; i++) {
                switch (*desc) {
                case 0:
                case 1:
                    tmp = DPP0_FE00;
                    DPP0_FE00 = ((uint16)desc[2] << 2) | ((desc[3] & 0xC0) >> 6);
                    _nop();
                    p = (uint8 *)((((uint16)desc[3] << 8) | desc[4]) & 0x3FFF);
                    if (*desc == 0) {
                        *dst = *p;
                    } else {
                        *dst = p[1];
                        dst++;
                        *dst = *p;
                    }
                    dst++;
                    DPP0_FE00 = tmp;
                    _nop();
                    break;
                case 2:
                    tmp = f_22D18(desc[4]);
                    dst[1] = (uint8)tmp;
                    *dst = (uint8)(tmp >> 8);
                    dst += 2;
                    break;
                }
                desc += 5;
            }
            if (!b_FD1C_10) {
                DS2_REPLY.addr = 0;
                DS2_REPLY.len = (dst - &DS2_REPLY.addr) + 1;
                DS2_REPLY.status = DS2_ACK;
            } else {
                b_FD1C_10 = 0;
                f_1D226();
            }
        } else {
            f_1D226();
        }
        break;

    case 1:
        if (v_F7A2 != 0 && v_F7A2 <= 0x18) {
            v_C37E = v_F7A2;
            dst = i_F7A3;
            desc = i_C37F;
            for (i = 0; i < v_C37E; i++) {
                if (*dst == 2) {
                    if (dst[4] >= 0x1C) {
                        b_FD1C_10 = 1;
                        break;
                    }
                } else if (*dst == 0 || *dst == 1) {
                    if (dst[2] < 8 && dst[1] == 0) {
                        if (*dst == 1 && (dst[4] & 1)) {
                            b_FD1C_10 = 1;
                            break;
                        }
                    } else {
                        b_FD1C_10 = 1;
                        break;
                    }
                } else {
                    b_FD1C_10 = 1;
                    break;
                }
                for (tmp = 0; tmp < 5; tmp++) {
                    *desc = *dst;
                    dst++;
                    desc++;
                }
            }
        } else {
            b_FD1C_10 = 1;
        }
        if (!b_FD1C_10) {
            b_FD1C_11 = 1;
            f_1D242();
        } else {
            b_FD1C_10 = 0;
            b_FD1C_11 = 0;
            v_C37E = 0;
            f_1D226();
        }
        break;

    case 2:
        tmp = f_22D18(v_F7A5);
        if (!b_FD1C_10) {
            DS2_REPLY.len = DS2_LEN(2);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = (uint8)(tmp >> 8);
            DS2_REPLY.data[1] = (uint8)tmp;
        } else {
            b_FD1C_10 = 0;
            f_1D226();
        }
        break;

    case 3:
        DS2_REPLY.len = DS2_LEN(34);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_FA23;
        DS2_REPLY.data[1] = v_FA22;
        DS2_REPLY.data[2] = v_C442;
        DS2_REPLY.data[3] = v_E0AB;
        DS2_REPLY.data[4] = v_FAB7;
        DS2_REPLY.data[5] = v_FA4B;
        DS2_REPLY.data[6] = v_FA4A;
        DS2_REPLY.data[7] = v_C425;
        DS2_REPLY.data[8] = v_C424;
        DS2_REPLY.data[9] = v_C426;
        DS2_REPLY.data[10] = v_C326;
        DS2_REPLY.data[11] = v_E53D;
        DS2_REPLY.data[12] = v_E39F;
        DS2_REPLY.data[13] = v_E39E;
        DS2_REPLY.data[14] = v_E145;
        DS2_REPLY.data[15] = v_E144;
        DS2_REPLY.data[16] = v_E115;
        DS2_REPLY.data[17] = v_E114;
        DS2_REPLY.data[18] = v_D090;
        DS2_REPLY.data[19] = v_D1FE;
        DS2_REPLY.data[20] = v_C422;
        DS2_REPLY.data[21] = v_E341;
        DS2_REPLY.data[22] = v_E340;
        DS2_REPLY.data[25] = v_CF40;
        DS2_REPLY.data[23] = v_E42B;
        DS2_REPLY.data[24] = v_E42A;
        DS2_REPLY.data[26] = v_CF4A;
        DS2_REPLY.data[27] = v_C1EE;
        DS2_REPLY.data[28] = v_C1F8;
        DS2_REPLY.data[29] = v_FA27;
        DS2_REPLY.data[30] = v_FA26;
        DS2_REPLY.data[31] = v_FA87;
        DS2_REPLY.data[32] = v_FA81;
        DS2_REPLY.data[33] = v_CE3E;
        break;

    case 4:
        DS2_REPLY.len = DS2_LEN(6);
        DS2_REPLY.status = DS2_ACK;
        tmp = 0;
        if (b_FD3C_2) tmp = 1;
        if (b_FD3C_3) tmp = 2;
        if (b_FD5A_1) tmp = 3;
        if (b_FD02_13) tmp |= 4;
        if (b_FD02_11) tmp |= 8;
        if (b_FD02_14) tmp |= 0x10;
        if (b_FD64_3) tmp |= 0x20;
        if (b_FD42_6) tmp |= 0x40;
        if (b_FD42_7) tmp |= 0x80;
        DS2_REPLY.data[0] = (uint8)tmp;

        tmp = 0;
        if (w_FD42 & 7) tmp = 1;
        if (v_C611 != 0xFF) tmp |= 2;
        if (b_FD42_8) tmp |= 4;
        if (b_FD3C_1) tmp |= 8;
        if (b_FD3C_4) tmp |= 0x10;
        if (b_FD3C_5) tmp |= 0x20;
        if (w_E33C & 8) tmp |= 0x40;
        if (w_E426 & 8) tmp |= 0x80;
        DS2_REPLY.data[1] = (uint8)tmp;

        tmp = 0;
        if (b_FDA8_13) tmp = 1;
        if (b_FDA8_1) tmp |= 2;
        if (b_FDA8_10) tmp |= 4;
        if (b_FDA8_14) tmp |= 8;
        if (b_FDA2_15) tmp |= 0x10;
        if (b_FDA8_0) tmp |= 0x20;
        if (b_FDA8_4) tmp |= 0x40;
        if (b_FDA8_9) tmp |= 0x80;
        DS2_REPLY.data[2] = (uint8)tmp;

        tmp = 0;
        if (b_FD1A_11) tmp = 1;
        if (b_FD5A_9) tmp |= 2;
        if (b_FDA8_5) tmp |= 4;
        if (v_C1D2 > 0) tmp |= 8;
        if ((!b_FD78_5 && b_FD1C_0) || (b_FD78_5 && b_FD1C_1)) tmp |= 0x10;
        if (b_FD5E_11 || b_FD5E_10) tmp |= 0x20;
        if (b_FDA0_15) tmp |= 0x40;
        if (b_FD40_5 || b_FD46_3 || b_FD46_4) tmp |= 0x80;
        DS2_REPLY.data[3] = (uint8)tmp;

        tmp = 0;
        switch (v_CE6A) {
        case 0: tmp = 1; break;
        case 1: tmp = 2; break;
        case 2: tmp = 4; break;
        case 3: tmp = 8; break;
        case 4: tmp = 0x10; break;
        case 5: tmp = 0x20; break;
        case 6: tmp = 0x40; break;
        case 7: tmp = 0x80; break;
        }
        DS2_REPLY.data[4] = (uint8)tmp;

#if SW_GEN >= 0x0110AB
        tmp = 0;
        switch (v_C1C0) {
        case 2: tmp = 1; break;
        case 3: tmp = 2; break;
        case 4:
        case 5: tmp = 4; break;
        }
        if (v_C1C9 == 4 || v_C1C9 == 5) tmp |= 8;
        if (b_FD7E_1) tmp |= 0x10;
        switch (v_C309) {
        case 0: tmp |= 0x20; break;
        case 1: tmp |= 0x40; break;
        case 2: tmp |= 0x80; break;
        }
        DS2_REPLY.data[5] = (uint8)tmp;
#else
        DS2_REPLY.data[5] = 0;
#endif
        break;

    case 0x90:
        DS2_REPLY.len = DS2_LEN(13);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_D090;
        DS2_REPLY.data[1] = v_D08E;
        DS2_REPLY.data[2] = v_D043;
        DS2_REPLY.data[3] = v_D06D;
#if SW_GEN >= 0x0110AB
        DS2_REPLY.data[4] = 0x80;
#else
        DS2_REPLY.data[4] = v25_C675;
#endif
        DS2_REPLY.data[5] = v_D194;
        DS2_REPLY.data[6] = v_D1FE;
        DS2_REPLY.data[7] = v_D1FC;
        DS2_REPLY.data[8] = v_D1B1;
        DS2_REPLY.data[9] = v_D1DB;
#if SW_GEN >= 0x0110AB
        DS2_REPLY.data[10] = 0x80;
#else
        DS2_REPLY.data[10] = v25_C8D5;
#endif
        DS2_REPLY.data[11] = v_D302;
        DS2_REPLY.data[12] = v_C30B;
        break;

    case 0x91:
        if (b_FD42_3) {
            DS2_REPLY.len = DS2_LEN(10);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = v_E34B;
            DS2_REPLY.data[1] = v_E34A;
            DS2_REPLY.data[2] = v_E351;
            DS2_REPLY.data[3] = v_E350;
            if (w_E33E & 8)
                DS2_REPLY.data[8] = 1;
            else
                DS2_REPLY.data[8] = 0;
            DS2_REPLY.data[4] = v_E435;
            DS2_REPLY.data[5] = v_E434;
            DS2_REPLY.data[6] = v_E43B;
            DS2_REPLY.data[7] = v_E43A;
            if (w_E428 & 8)
                DS2_REPLY.data[9] = 1;
            else
                DS2_REPLY.data[9] = 0;
        } else {
            f_1D226();
        }
        break;

    case 0x93:
        DS2_REPLY.len = DS2_LEN(1);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_FA99;
        break;

    case 0x94:
        DS2_REPLY.len = DS2_LEN(3);
        DS2_REPLY.status = DS2_ACK;
        tmp = 0;
        if (b_FD04_9 || b_FD04_11 || b_FD04_13) tmp = 1;
        if (b_FD04_10 || b_FD04_12 || b_FD04_14) tmp |= 2;
        if (b_FD42_3) tmp |= 4;
        if (b_FD04_8) tmp |= 8;
        if (b_FD42_0) tmp |= 0x10;
        else tmp |= 0x80;
        if (!b_FD42_0 && !b_FD1A_10) tmp |= 0x20;
        if (b_FD04_7) tmp |= 0x40;
        DS2_REPLY.data[0] = (uint8)tmp;

        tmp = 0;
        if (b_FD42_1 && !b_FD42_4) tmp = 1;
        if (b_FD42_4) tmp |= 2;
        if (b_FD04_1) tmp |= 4;
#if SW_GEN >= 0x0110AB
        if (b_FD04_15 || !b_FD06_0) tmp |= 8;
#else
        if (!b_FD04_15 || !b_FD06_0) tmp |= 8;
#endif
        if (b_FD04_0) tmp |= 0x10;
        if (b_FD04_2) tmp |= 0x20;
        if (!b_FD42_1 && !b_FD1A_10) tmp |= 0x40;
        if (b_FD42_1) tmp |= 0x80;
        DS2_REPLY.data[1] = (uint8)tmp;

        tmp = 0;
        if (!b_FD42_2 && !b_FD1A_10) tmp = 1;
        if (b_FD42_2) tmp |= 2;
        if (!b_FD42_5) tmp |= 4;
        if (b_FD42_5) tmp |= 8;
#if SW_GEN >= 0x0110AB
        if (c_01A9 != 0) tmp |= 0x10;
        if (c_01C3 != 0) tmp |= 0x20;
#endif
        DS2_REPLY.data[2] = (uint8)tmp;
        break;

    case 0x92:
        DS2_REPLY.len = DS2_LEN(32);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_E149;
        DS2_REPLY.data[1] = v_E148;
        DS2_REPLY.data[2] = v_E14B;
        DS2_REPLY.data[3] = v_E14A;
        DS2_REPLY.data[4] = v_E14D;
        DS2_REPLY.data[5] = v_E14C;
        DS2_REPLY.data[6] = v_E0C1;
        DS2_REPLY.data[7] = v_E0C0;
        DS2_REPLY.data[8] = v_E0C3;
        DS2_REPLY.data[9] = v_E0C2;
        DS2_REPLY.data[10] = v_E0E3;
        DS2_REPLY.data[11] = v_E0E2;
        DS2_REPLY.data[12] = v_E0E5;
        DS2_REPLY.data[13] = v_E0E4;
        DS2_REPLY.data[14] = v_E0B9;
        DS2_REPLY.data[15] = v_E0B8;
        DS2_REPLY.data[16] = v_E0BB;
        DS2_REPLY.data[17] = v_E0BA;
        DS2_REPLY.data[18] = v_E0E7;
        DS2_REPLY.data[19] = v_E0E6;
        DS2_REPLY.data[20] = v_E0E9;
        DS2_REPLY.data[21] = v_E0E8;
        DS2_REPLY.data[22] = v_E0BD;
        DS2_REPLY.data[23] = v_E0BC;
        DS2_REPLY.data[24] = v_E0BF;
        DS2_REPLY.data[25] = v_E0BE;
        DS2_REPLY.data[26] = v_E0DF;
        DS2_REPLY.data[27] = v_E0DE;
        DS2_REPLY.data[28] = v_E0E1;
        DS2_REPLY.data[29] = v_E0E0;
        DS2_REPLY.data[30] = v_FAF8;
        DS2_REPLY.data[31] = v_E0FF;
        break;

    case 0xA2:
        DS2_REPLY.len = DS2_LEN(5);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_E1C7;
        DS2_REPLY.data[1] = v_E1C6;
        DS2_REPLY.data[2] = v_E1C9;
        DS2_REPLY.data[3] = v_E1C8;
        DS2_REPLY.data[4] = v_C1E3;
        break;

    case 0xFF:
        v_C37E = 0;
        b_FD1C_11 = 0;
        f_1D242();
        break;

#if SW_GEN >= 0x0110AB
    case 0xA3:
        f_72DAA();
#if SW_GEN >= 0x0110C6
        DS2_REPLY.len = DS2_LEN(6);
#else
        DS2_REPLY.len = DS2_LEN(4);
#endif
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_E597;
        DS2_REPLY.data[1] = v_E598;
        DS2_REPLY.data[2] = v_E599;
        DS2_REPLY.data[3] = v_E59A;
#if SW_GEN >= 0x0110C6
        DS2_REPLY.data[4] = v_CF17;
        DS2_REPLY.data[5] = v_CF16;
#endif
        p = i_E592;
        for (i = 0; i < 14; i++) {
            *p = 0;
            p++;
        }
        break;
#endif

    case 0xB0:
        f_1D226();
        break;

    default:
        f_1D226();
        break;
    }
}

