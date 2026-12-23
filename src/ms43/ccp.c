/* ccp_cmd_dispatch (037 f37_4A9EA): CAN calibration-protocol command handler. The command byte v_41B84 (counter v_41B85,
 * parameters v_41B86..v_41B8B, length v_41B8C) selects one of 35 commands; the reply goes to ccp_tx_payload_b1..v_41B95 with its
 * length in ccp_can_tx_state and an error code in ccp_err_code. v_41AE4 / v_41AE8 are the two transfer address pointers. */
#include "ms43.h"
#include "globals.h"

typedef union { huge_uint8 *p; uint32 l; uint16 w[2]; uint8 b[4]; } ccp_u32;

struct ccp_tab { uint8 *p; uint8 n; uint8 m; uint16 x; };
struct ccp_rec { uint8 a, b, c, pad; uint16 d, e; };

extern uint8 v_41B84, v_41B85, v_41B86, v_41B87, v_41B88, v_41B89, v_41B8A, v_41B8B, v_41B8C;
extern huge_uint8 *v_41AE4, *v_41AE8;
extern uint32 v_41ABC;
extern uint8 v_u8_arr_41B86[], v_u8_arr_41B91[];
extern uint8 v_41ACE, v_41ACF, v_41AD0, v_41AD1, v_42014, v_42015, v_42016, v_42017, v_41AC0[];
extern uint8 v_40495, v_40496, v_40497, v_40499, v_4049A, v_4049B;
extern uint16 v_42018;
extern struct ccp_rec v_4283A[8];
extern const struct ccp_tab c_6E0FE[];
extern bit b_FD52_2, b_FD52_3, b_FD52_5;

extern uint8 ccp_check_addr_range(const huge_uint8 *addr, uint16 len, uint16 sel); /* 430069: 0x46E16 */
extern uint16 crc16_ccitt_huge(const huge_uint8 *p, uint16 n);
extern uint8 ccp_find_odt_slot(uint16 a); /* 430069: 0x46EC8 */
extern void store_u32_huge(huge_uint8 *p, uint32 v);
extern uint32 ccp_bus_window_get(void);
extern uint16 ccp_bus_window_set(huge_uint8 *p);
extern uint32 ret_const_deet(void);
extern uint16 ret_const_one_a(uint32 k, uint32 v), ret_const_one_b(uint32 k, uint32 v), ret_const_one_c(uint32 k, uint32 v);
extern void ccp_bus_window_default(void);
extern void ccp_odt_init(uint8 *p, uint16 count, uint16 idx); /* 430069: 0x46DAC */
extern uint16 ccp_far_to_near_addr(uint32 a); /* 430069: 0x46EE0 */
extern uint16 ccp_copy_id_segments(uint8 *dst); /* 430069: 0x46DE8 */

#define RQ(i)   v_u8_arr_41B86[i]
#define RP(i)   v_u8_arr_41B91[i]
#define MTA0B(i) ((uint8 *)&v_41AE4)[i]

#pragma c166cc swtab 6E166
#pragma c166cc copykeep on
#pragma c166cc zerokeep on
/* CAN Calibration Protocol (CCP) command handler and reply builder. */
void ccp_cmd_dispatch(void) /* 430069: 0x45D28 */
{
    uint32 t0, t1;
    uint16 n, i;
    uint8 *q;
    uint16 w;

    for (i = 0; i < 5; i++)
        RP(i) = 0x55;
    ccp_can_tx_state = 0;
    ccp_err_code = 0;
    switch (v_40497) {
    case 0:
        n = (uint16)v_41B87 << 8 | v_41B86;
        switch (v_41B84) {
        case 1:
            if (v_41B8C < 4 || n != 1)
                break;
            goto c0_conn;
        case 5:
            if (v_41B8C < 4 || n != 1)
                break;
            ccp_can_tx_state = 3;
            break;
        c0_conn:
            ccp_can_tx_state = 3;
            v_40497 = 1;
            break;
        }
        break;
    case 1:
        switch (v_41B84) {
        case 1:
            if (v_41B8C < 4)
                break;
            if (((uint16)v_41B87 << 8 | v_41B86) == 1)
                ccp_can_tx_state = 3;
            else
                v_40497 = 0;
            break;
        case 2:
            if (v_41B8C >= 8) {
                if (v_41B86 <= 1 && v_41B87 == 0) {
                    ((uint8 *)&t0)[3] = v_41B8B;
                    ((uint8 *)&t0)[2] = v_41B8A;
                    ((uint8 *)&t0)[1] = v_41B89;
                    ((uint8 *)&t0)[0] = v_41B88;
                    switch (v_41B86) {
                    case 0:
                        v_41AE4 = (huge_uint8 *)t0;
                        break;
                    case 1:
                        v_41AE8 = (huge_uint8 *)t0;
                        break;
                    }
                    ccp_can_tx_state = 3;
                } else
                    ccp_err_code = 0x32;
            } else
                ccp_err_code = 0x31;
            break;
        case 3:
            if ((sint16)v_41B8C >= (sint16)(v_41B86 + 2)) {
                if ((n = v_41B86) == 0 || (uint8)(ccp_check_addr_range(v_41AE4, n, 1) & v_40496)) {
                    if (n != 0) {
                        if (b_FD52_5)
                            v_41AE4 += ccp_mta_addr;
                        if ((((uint32)v_41AE4 & 1) != 0) || (1 & n)) {
                            for (i = 1; i <= n; i++)
                                *v_41AE4++ = RQ(i);
                        } else if (n == 4) {
                            ((uint8 *)&t1)[3] = v_41B8A;
                            ((uint8 *)&t1)[2] = v_41B89;
                            ((uint8 *)&t1)[1] = v_41B88;
                            ((uint8 *)&t1)[0] = v_41B87;
                            store_u32_huge(v_41AE4, t1);
                            v_41AE4 += 4;
                        } else {
                            for (i = 1; i <= n; i += 2) {
                                ((uint8 *)&t1)[0] = RQ(i);
                                ((uint8 *)&t1)[1] = RQ(i + 1);
                                *(huge_uint16 *)v_41AE4 = (uint16)t1;
                                v_41AE4 += 2;
                            }
                        }
                        if (b_FD52_5)
                            v_41AE4 -= ccp_mta_addr;
                        v_42014 = v_41ACE;
                        v_42015 = v_41ACF;
                        v_42016 = v_41AD0;
                        v_42017 = v_41AD1;
                    }
                    ccp_tx_payload_b1 = 0;
                    v_41B95 = MTA0B(3);
                    v_41B94 = MTA0B(2);
                    v_41B93 = MTA0B(1);
                    v_41B92 = MTA0B(0);
                    ccp_can_tx_state = 8;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 4:
            if (v_41B8C >= 3) {
                if ((n = ccp_check_addr_range(v_41AE4, v_41B86, 0)) == 0 || (v_40496 & n)) {
                    if ((n = v_41B86) != 0 && n <= 5) {
                        if (b_FD52_5)
                            v_41AE4 += ccp_mta_addr;
                        for (i = 0; i < n; i++) {
                            RP(i) = *v_41AE4;
                            v_41AE4++;
                        }
                        if (b_FD52_5)
                            v_41AE4 -= ccp_mta_addr;
                        ccp_can_tx_state = v_41B86 + 3;
                    } else
                        ccp_err_code = 0x32;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 5:
            if (v_41B8C < 4 || ((uint16)v_41B87 << 8 | v_41B86) != 1)
                break;
            ccp_can_tx_state = 3;
            break;
        case 6:
            if (v_41B8C >= 8) {
                if (v_40496 & 2) {
                    n = ccp_find_odt_slot(v_41B87);
                    i = ((uint16)v_41B8B << 8) + v_41B8A;
                    if (v_41B86 == 0 || ((v_41B86 == 1 || v_41B86 == 2) && v_41B87 == v_41B89 && c_6E0FE[n].n >= v_41B88 && i != 0)) {
                    if (n < 8) {
                        if ((1 << n) & v_42018) {
                            switch (v_41B86) {
                            case 0:
                                v_4283A[n].a = 0;
                                v_4283A[n].d = v_4283A[n].e = 0;
                                v_4283A[n].c = 0;
                                v_4283A[n].b = 0;
                                break;
                            case 1:
                                v_4283A[n].a = 1;
                                v_4283A[n].b = v_41B88;
                                v_4283A[n].c = 0;
                                v_4283A[n].d = i;
                                v_4283A[n].e = 0;
                                break;
                            case 2:
                                v_4283A[n].a = 2;
                                v_4283A[n].b = v_41B88;
                                v_4283A[n].c = 0;
                                v_4283A[n].d = i;
                                v_4283A[n].e = 0;
                                break;
                            }
                            ccp_can_tx_state = 3;
                        } else
                            ccp_err_code = 0x22;
                    } else
                        ccp_err_code = 0x33;
                    } else
                        ccp_err_code = 0x32;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 7:
            if (v_41B8C >= 6) {
                if (((uint16)v_41B89 << 8 | v_41B88) != 1)
                    break;
                if (v_41B86 == 1) {
                    v_40496 = 0;
                    b_FD52_5 = 0;
                    ccp_mta_addr = 0;
                    for (n = 0; n < 8; n++) {
                        if (v_4283A[n].a == 1)
                            v_4283A[n].a = 3;
                        else
                            v_4283A[n].a = 0;
                    }
                }
                v_40497 = 0;
                ccp_can_tx_state = 3;
            } else
                ccp_err_code = 0x31;
            break;
        case 8:
            if (v_41B8C >= 3) {
                if (v_40496 & 2) {
                    switch (v_41B86) {
                    case 0:
                        for (n = 0; n < 8; n++)
                            v_4283A[n].a = 0;
                        break;
                    case 1:
                        for (n = 0; n < 8; n++)
                            if (v_4283A[n].a == 2)
                                v_4283A[n].a = 1;
                        break;
                    default:
                        ccp_err_code = 0x32;
                    }
                    ccp_can_tx_state = 3;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 9:
            if (v_41B8C >= 2) {
                t0 = ccp_bus_window_get();
                ccp_tx_payload_b1 = 0;
                v_41B95 = ((uint8 *)&t0)[3];
                v_41B94 = ((uint8 *)&t0)[2];
                v_41B93 = ((uint8 *)&t0)[1];
                v_41B92 = ((uint8 *)&t0)[0];
                ccp_can_tx_state = 8;
            } else
                ccp_err_code = 0x31;
            break;
        case 12:
            if (v_41B8C >= 3) {
                n = v_41B86;
                if (n == (0xC7 & n)) {
                    v_40498 = n;
                    if ((0x40 & n) && (uint8)(v_40496 & 1))
                        b_FD52_2 = 1;
                    else
                        b_FD52_2 = 0;
                    if ((4 & n) && (uint8)(v_40496 & 2)) {
                        b_FD52_3 = 1;
                        v_40492 = 1;
                        v_40493 = 0;
                    } else {
                        b_FD52_3 = 0;
                        v_40493 = 0;
                        v_40492 = 0;
                    }
                    ccp_can_tx_state = 3;
                } else
                    ccp_err_code = 0x32;
            } else
                ccp_err_code = 0x31;
            break;
        case 13:
            if (v_41B8C >= 2) {
                ccp_tx_payload_b1 = v_40498;
                v_41B92 = 0;
                ccp_can_tx_state = 5;
            } else
                ccp_err_code = 0x31;
            break;
        case 14:
            if (v_41B8C >= 6) {
                ((uint8 *)&t1)[3] = v_41B89;
                ((uint8 *)&t1)[2] = v_41B88;
                ((uint8 *)&t1)[1] = v_41B87;
                ((uint8 *)&t1)[0] = v_41B86;
                if (t1 <= 0x80) {
                    if (v_40496 & ccp_check_addr_range(v_41AE4, (uint16)t1, 0)) {
                        if (b_FD52_5)
                            v_41AE4 += ccp_mta_addr;
                        n = crc16_ccitt_huge(v_41AE4, (uint16)t1);
                        if (b_FD52_5)
                            v_41AE4 -= ccp_mta_addr;
                        ccp_tx_payload_b1 = 2;
                        v_41B92 = n;
                        v_41B93 = n >> 8;
                        ccp_can_tx_state = 6;
                    } else
                        ccp_err_code = 0x33;
                } else
                    ccp_err_code = 0x32;
            } else
                ccp_err_code = 0x31;
            break;
        case 15:
            if (v_41B8C == 8) {
                ((uint8 *)&t0)[3] = v_41B8B;
                ((uint8 *)&t0)[2] = v_41B8A;
                ((uint8 *)&t0)[1] = v_41B89;
                ((uint8 *)&t0)[0] = v_41B88;
                if ((n = ccp_check_addr_range((huge_uint8 *)t0, v_41B86, 0)) == 0 || (v_40496 & n)) {
                    n = v_41B86;
                    if (v_41B87 == 0 && n <= 5 && n != 0) {
                        if (b_FD52_5)
                            t0 = t0 + ccp_mta_addr;
                        for (i = 0; i < n; i++) {
                            RP(i) = *(huge_uint8 *)t0;
                            t0 = t0 + 1;
                        }
                        ccp_can_tx_state = 3 + n;
                    } else
                        ccp_err_code = 0x32;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 16:
            ccp_err_code = 0x36;
            break;
        case 17:
            if (v_41B8C >= 2) {
                if ((uint8)(v_40496 & 1) && ccp_bus_window_set(v_41AE4) != 0)
                    ccp_can_tx_state = 3;
                else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 18:
            if (v_41B8C >= 2) {
                v_40495 = 0;
                i = v_41B86;
                if ((_rol(i, _prior(i)) << 1) == 0) {
                    if (v_40494 & i) {
                        if (v_40496 & i) {
                            ccp_tx_payload_b1 = 0;
                            v_41ABC = 0;
                        } else {
                            ccp_tx_payload_b1 = 1;
                            v_41ABC = ret_const_deet();
                        }
                        v_40495 = i;
                        v_41B92 = ((uint8 *)&v_41ABC)[0];
                        v_41B93 = ((uint8 *)&v_41ABC)[1];
                        v_41B94 = ((uint8 *)&v_41ABC)[2];
                        v_41B95 = ((uint8 *)&v_41ABC)[3];
                        ccp_can_tx_state = 8;
                    } else
                        ccp_err_code = 0x36;
                } else
                    ccp_err_code = 0x32;
            } else
                ccp_err_code = 0x31;
            break;
        case 19:
            if (v_41B8C >= 6) {
                ((uint8 *)&t1)[3] = v_41B89;
                ((uint8 *)&t1)[2] = v_41B88;
                ((uint8 *)&t1)[1] = v_41B87;
                ((uint8 *)&t1)[0] = v_41B86;
                switch (v_40495) {
                case 1:
                    i = ret_const_one_a(v_41ABC, t1);
                    break;
                case 2:
                    i = ret_const_one_b(v_41ABC, t1);
                    break;
                case 0x40:
                    i = ret_const_one_c(v_41ABC, t1);
                    break;
                default:
                    i = 0;
                }
                if (i != 0) {
                    v_40496 |= v_40495;
                    if (v_40495 & 1)
                        ccp_bus_window_default();
                }
                ccp_tx_payload_b1 = v_40496;
                ccp_can_tx_state = 4;
            } else
                ccp_err_code = 0x31;
            break;
        case 20:
            if (v_41B8C >= 8) {
                if (v_40496 & 2) {
                    n = ccp_find_odt_slot(v_41B86);
                    if (n < 8) {
                        v_4283A[n].a = 0;
                        ccp_odt_init(c_6E0FE[n].p, c_6E0FE[n].n, c_6E0FE[n].m);
                        v_42018 |= 1 << n;
                        ccp_tx_payload_b1 = c_6E0FE[n].n;
                        v_41B92 = c_6E0FE[n].m;
                    } else {
                        v_41B92 = 0;
                        ccp_tx_payload_b1 = 0;
                    }
                    ccp_can_tx_state = 5;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 21:
            if (v_41B8C >= 5) {
                if (v_40496 & 2) {
                    n = ccp_find_odt_slot(v_41B86);
                    if (n < 8 && v_41B88 < 7 && c_6E0FE[n].n >= v_41B87) {
                        if (v_4283A[n].a == 0) {
                            v_40499 = n;
                            v_4049A = v_41B87;
                            v_4049B = v_41B88;
                            ccp_can_tx_state = 3;
                        } else
                            ccp_err_code = 0x11;
                    } else
                        ccp_err_code = 0x32;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 22:
            if (v_41B8C >= 8) {
                if (v_40496 & 2) {
                    ((uint8 *)&t0)[3] = v_41B8B;
                    ((uint8 *)&t0)[2] = v_41B8A;
                    ((uint8 *)&t0)[1] = v_41B89;
                    ((uint8 *)&t0)[0] = v_41B88;
                    n = v_41B86;
                    if ((w = ccp_far_to_near_addr(t0)) && v_41B87 == 0 && v_4049B < 7 && (n == 1 || n == 2 || n == 4)) {
                        if (v_4283A[v_40499].a == 0) {
                            q = c_6E0FE[v_40499].p + ((uint16)v_4049A << 4);
                            if ((uint8)(*q >> 4) == v_4049B && (*q & 0x0F) + n <= 7) {
                                for (i = 0; i < n; i++)
                                    *(uint16 *)(q + 2 + (((*q & 0x0F) + i) << 1)) = w, w++;
                                *q = (uint8)(0x10 + n) + *q;
                                v_4049B++;
                                ccp_can_tx_state = 3;
                            } else
                                ccp_err_code = 0x32;
                        } else
                            ccp_err_code = 0x11;
                    } else
                        ccp_err_code = 0x32;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        case 23:
            if (v_41B8C >= 2) {
                v_41AE4 = (huge_uint8 *)&v_41AC0;
                n = (uint8)ccp_copy_id_segments(v_41AC0);
                ccp_tx_payload_b1 = n;
                v_41B92 = 0xD7;
                v_41B93 = v_40494;
                v_41B94 = v_40496 ^ v_40494;
                ccp_can_tx_state = 5;
            } else
                ccp_err_code = 0x31;
            break;
        case 24:
            ccp_err_code = 0x36;
            break;
        case 25:
            ccp_err_code = 0x36;
            break;
        case 27:
            if (v_41B8C >= 4) {
                ccp_tx_payload_b1 = 2;
                v_41B92 = 1;
                ccp_can_tx_state = 4;
            } else
                ccp_err_code = 0x31;
            break;
        case 32:
            ccp_err_code = 0x36;
            break;
        case 33:
            ccp_err_code = 0x36;
            break;
        case 34:
            ccp_err_code = 0x36;
            break;
        case 35:
            if (v_41B8C == 8) {
                n = ccp_check_addr_range(v_41AE4, 6, 1);
                if (v_40496 & n) {
                    if (b_FD52_5)
                        v_41AE4 += ccp_mta_addr;
                    *v_41AE4++ = v_41B86;
                    *v_41AE4++ = v_41B87;
                    *v_41AE4++ = v_41B88;
                    *v_41AE4++ = v_41B89;
                    *v_41AE4++ = v_41B8A;
                    *v_41AE4++ = v_41B8B;
                    if (b_FD52_5)
                        v_41AE4 -= ccp_mta_addr;
                    v_42014 = v_41ACE;
                    v_42015 = v_41ACF;
                    v_42016 = v_41AD0;
                    v_42017 = v_41AD1;
                    ccp_tx_payload_b1 = 0;
                    v_41B95 = MTA0B(3);
                    v_41B94 = MTA0B(2);
                    v_41B93 = MTA0B(1);
                    v_41B92 = MTA0B(0);
                    ccp_can_tx_state = 8;
                } else
                    ccp_err_code = 0x33;
            } else
                ccp_err_code = 0x31;
            break;
        default:
            ccp_err_code = 0x30;
        }
        break;
    }
    if (ccp_err_code)
        ccp_can_tx_state = 3;
    v_41B8E = 0xFF;
    v_41B90 = v_41B85;
    if (ccp_can_tx_state) {
#if SW_VERSION == 430037
        task_q_lo_buf[task_q_lo_wr] = 0x3A;   /* 430037 f37_4A9EA 0x4B8A2 */
#else
        task_q_lo_buf[task_q_lo_wr] = 0x39;
#endif
        task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
        if (task_q_lo_wr == task_q_lo_rd) {
            b_FD84_8 = 1;
            task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
        }
    }
}
#pragma c166cc swtab off
