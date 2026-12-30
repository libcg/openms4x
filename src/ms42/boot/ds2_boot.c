/* ds2_boot.c - MS42 boot sector: DS2 status replies, flash status service, and dispatcher. */
#include "ms42.h"
#include "boot.h"

_far void boot_reply_rejected(void) /* 0110C6: 0x01DF2 */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_REJECTED;
}

_far void boot_reply_param_err(void) /* 0110C6: 0x01E02 */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_PARAM_ERR;
}

_far void boot_reply_nak(void) /* 0110C6: 0x01E12 */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_NAK;
}

_far void boot_reply_ack(void) /* 0110C6: 0x01E1E */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_ACK;
}

_far void boot_reply_busy(void) /* 0110C6: 0x01E2E */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_BUSY;
}


extern const huge_uint8 *prog_hdr_ident;    /* 0110C6: 0x502D6 */
extern _far uint8  n_013C6(void);           /* 0110C6: 0x013C6 */
extern _far uint32 n_02EE0(void);           /* 0110C6: 0x02EE0 */
extern volatile uint16 w_FE00;
extern const huge_uint8 h_0020C;            /* 0110C6: 0x0020C */
extern const huge_uint8 h_03C3A;            /* 0110C6: 0x03C3A */
extern const huge_uint8 h_03C3B;            /* 0110C6: 0x03C3B */
extern const huge_uint8 h_03C3C;            /* 0110C6: 0x03C3C */
extern const huge_uint8 h_03C4A;            /* 0110C6: 0x03C4A */
extern const huge_uint8 h_03F98;            /* 0110C6: 0x03F98 */
extern const huge_uint8 h_03FE8;            /* 0110C6: 0x03FE8 */

extern uint8  v_F737;                   /* 0110C6: 0xF737 */

extern uint8  v_F8A6;                       /* 0110C6: 0xF8A6 */
extern uint8  v_F8A7;                       /* 0110C6: 0xF8A7 */
extern uint8  v_F8A8[4];                    /* 0110C6: 0xF8A8 */
extern uint16 w_F74A;                       /* 0110C6: 0xF74A */
extern const far_uint8 f_03F60;             /* 0110C6: 0x03F60 */
extern const far_uint8 f_03F61;             /* 0110C6: 0x03F61 */
extern const far_uint8 f_03F62;             /* 0110C6: 0x03F62 */
extern const far_uint8 f_03F63;             /* 0110C6: 0x03F63 */
extern const far_uint8 f_03F90;             /* 0110C6: 0x03F90 */
extern const far_uint8 f_03F91;             /* 0110C6: 0x03F91 */
extern const far_uint8 f_03F92;             /* 0110C6: 0x03F92 */
extern const far_uint8 f_03F93;             /* 0110C6: 0x03F93 */
extern const far_uint8 f_03F98;             /* 0110C6: 0x03F98 */
extern const far_uint8 f_03F99;             /* 0110C6: 0x03F99 */
extern const far_uint8 f_03F9C;             /* 0110C6: 0x03F9C */
extern const far_uint8 f_03F9D;             /* 0110C6: 0x03F9D */

/* Service 0x90: DS2 security access handshake. */
_far void ds2_svc_security(void) /* 0110C6: 0x01E3E */
{
    uint8 *ptr;
    uint8 i;

    if (v_F8A7 < 2) {
        switch (v_F737) {
        case 1:
            if (ds2_request.data[0] == 0x42 &&
                ds2_request.data[1] == 0x4D &&
                ds2_request.data[2] == 0x57) {
                v_F737 = 4;
                v_F8A6 = ds2_request.data[3];
                ds2_svc_ident();
                ds2_reply_due = 1;
                ds2_svc_pending = 1;
                ds2_reply_delay = 5;
            } else if (ds2_request.data[0] == 0xFC) {
                v_F737 = 0x40;
                ds2_reply_word();
                ds2_reply_due = 1;
                ds2_svc_pending = 1;
                ds2_reply_delay = 5;
            } else {
                w_F74A = 0x03E8;
                diag_session = SESSION_RUNNING;
                boot_reply_rejected();
            }
            break;
        case 4:
            if (ds2_request.status == 0x90) {
                v_F8A6 = (uint8)(v_F8A6 % DS2_REPLY.len);
                ptr = (uint8 *)&DS2_REPLY + v_F8A6;
                for (i = 0; i < 4; i++) {
                    v_F8A8[i] = *ptr;
                    ptr++;
                    if (ptr >= &((uint8 *)&DS2_REPLY)[DS2_REPLY.len])
                        ptr = (uint8 *)&DS2_REPLY;
                }
                v_F8A8[0] += (uint8)(f_03F9C + f_03F90);
                v_F8A8[1] += (uint8)(f_03F9D + f_03F91);
                v_F8A8[2] += (uint8)(f_03F98 + f_03F92);
                v_F8A8[3] += (uint8)(f_03F99 + f_03F93);
                if (ds2_request.data[0] == v_F8A8[0] &&
                    ds2_request.data[1] == v_F8A8[1] &&
                    ds2_request.data[2] == v_F8A8[2] &&
                    ds2_request.data[3] == v_F8A8[3]) {
                    v_F737 = 2;
                    ds2_reply_zero();
                } else {
                    v_F8A7++;
                    w_F74A = 0x03E8;
                    diag_session = SESSION_RUNNING;
                    v_F737 = 1;
                    boot_reply_param_err();
                }
            } else {
                w_F74A = 0x03E8;
                diag_session = SESSION_RUNNING;
                v_F737 = 1;
                boot_reply_rejected();
            }
            ds2_reply_due = 1;
            ds2_svc_pending = 0;
            ds2_reply_delay = 1;
            break;
        case 0x40:
            if (ds2_request.status == 0x90) {
                if (ds2_request.data[0] == f_03F60 &&
                    ds2_request.data[1] == f_03F61 &&
                    ds2_request.data[2] == f_03F62 &&
                    ds2_request.data[3] == f_03F63) {
                    v_F737 = 0x20;
                    ds2_reply_zero();
                } else {
                    v_F8A7++;
                    v_F737 = 1;
                    w_F74A = 0x03E8;
                    diag_session = SESSION_RUNNING;
                    boot_reply_param_err();
                }
            } else {
                w_F74A = 0x03E8;
                diag_session = SESSION_RUNNING;
                v_F737 = 1;
                boot_reply_rejected();
            }
            ds2_reply_due = 1;
            ds2_svc_pending = 0;
            ds2_reply_delay = 1;
            break;
        case 2:
            if (ds2_request.data[0] == 0x42 &&
                ds2_request.data[1] == 0x4D &&
                ds2_request.data[2] == 0x57) {
                ds2_reply_zero();
            } else {
                w_F74A = 0x03E8;
                diag_session = SESSION_RUNNING;
                v_F737 = 1;
                boot_reply_rejected();
            }
            break;
        case 0x20:
            if (ds2_request.data[0] == 0xFC) {
                ds2_reply_zero();
            } else {
                w_F74A = 0x03E8;
                diag_session = SESSION_RUNNING;
                v_F737 = 1;
                boot_reply_rejected();
            }
            break;
        }
    } else {
        boot_reply_rejected();
    }
}

extern const huge_uint8 *prog_hdr_hw_nr;    /* 0110C6: 0x502DA */
extern const huge_uint8 *prog_hdr_part_number; /* 0110C6: 0x502DE */
extern const far_uint8 f_03C3E;             /* 0110C6: 0x03C3E */
extern const far_uint8 f_03C3F;             /* 0110C6: 0x03C3F */
extern const far_uint8 f_03C40[];           /* 0110C6: 0x03C40 */
extern const far_uint8 f_03F8C[];           /* 0110C6: 0x03F8C */

/* Service 0x00: report ECU identification telegram. */
_far void ds2_svc_ident(void) /* 0110C6: 0x02102 */
{
    const huge_uint8 *ptr;
    uint8 i;
    uint8 valid;

    if (n_013C6() == 0)
        valid = 0xFF;
    else
        valid = 0;

    DS2_REPLY.addr = DS2_ADDR_ECU;
    DS2_REPLY.len = DS2_LEN(0x2A);
    DS2_REPLY.status = DS2_ACK;

    i = 0;
    do {
        DS2_REPLY.data[i] = 0xFF;
        i++;
    } while (i < 0x2A);

    if (valid && (uint32)prog_hdr_part_number != 0xFFFFFFFFUL)
        ptr = prog_hdr_part_number;
    else
    {
        ptr = (const huge_uint8 *)n_02EE0();
        ptr += 0x0C;
    }

    i = 0;
    do {
        DS2_REPLY.data[i] = ptr[i];
        i++;
    } while (i < 7);

    if (valid && (uint32)prog_hdr_hw_nr != 0xFFFFFFFFUL) {
        DS2_REPLY.data[7] = prog_hdr_hw_nr[0];
        DS2_REPLY.data[8] = prog_hdr_hw_nr[1];
    }

    DS2_REPLY.data[9]  = f_03C3E;
    DS2_REPLY.data[10] = f_03C3F;
    DS2_REPLY.data[15] = f_03F9C;
    DS2_REPLY.data[16] = f_03F9D;
    DS2_REPLY.data[17] = f_03F98;
    DS2_REPLY.data[18] = f_03F99;

    i = 0;
    do {
        DS2_REPLY.data[i + 19] = f_03C40[i];
        i++;
    } while (i < 0x0A);

    if (valid && (uint32)prog_hdr_ident != 0xFFFFFFFFUL)
        ptr = prog_hdr_ident + 8;
    else
    {
        ptr = (const huge_uint8 *)n_02EE0();
        ptr += 8;
    }

    i = 0;
    do {
        DS2_REPLY.data[i + 0x1D] = ptr[i];
        i++;
    } while (i < 4);

    DS2_REPLY.data[0x21] = 0;

    i = 0;
    do {
        DS2_REPLY.data[i + 0x22] = f_03F8C[i];
        i++;
    } while (i < 8);
}

/* Service 0x0D: report boot identification pointers. */
_far void ds2_svc_boot_ident(void) /* 0110C6: 0x022A4 */
{
    uint8 i;

    DS2_REPLY.len = DS2_LEN(0x48);
    DS2_REPLY.status = DS2_ACK;
    i = 0;
    do {
        DS2_REPLY.data[i] = 0xFF;
        i++;
    } while (i < 0x48);

    ds2_reply_addr24((uint32)&h_03C3C, 0);
    ds2_reply_addr24(n_02EE0(), 0x30);
    ds2_reply_addr24((uint32)&h_03C3A, 0x33);
    ds2_reply_addr24((uint32)&h_03FE8, 0x36);
    if (n_013C6() == 0) {
        if ((uint32)prog_hdr_ident != 0xFFFFFFFFUL)
            ds2_reply_addr24((uint32)prog_hdr_ident, 0x39);
#if SW_GEN >= 0x0110AB
        else
            ds2_reply_addr24(0x00050048L, 0x39);
    } else {
        ds2_reply_addr24(0x00050048L, 0x39);
#endif
    }
    ds2_reply_addr24((uint32)&h_03C4A, 0x3C);
    ds2_reply_addr24((uint32)&h_03C3B, 0x3F);
    ds2_reply_addr24((uint32)&h_03F98, 0x42);
    ds2_reply_addr24((uint32)&h_0020C, 0x45);
}

/* Service 0x06: read 24-bit addressed memory via DPP0, masking boot security block. */
_far void ds2_svc_read_memory(void) /* 0110C6: 0x02396 */
{
    uint8 *dst;
    uint8 *src;
    uint16 saved_dpp0;
    uint8 rem;

    if (ds2_request.data[0] == 0) {
        BYTE(reply_addr, 0) = ds2_request.data[3];
        BYTE(reply_addr, 1) = ds2_request.data[2];
        BYTE(reply_addr, 2) = ds2_request.data[1];
        BYTE(reply_addr, 3) = 0;
        if (reply_addr <= 0x0007FFFFUL &&
            ds2_request.data[4] > 0 &&
            (sint16)ds2_request.data[4] < 0x7C) {
            saved_dpp0 = w_FE00;
            w_FE00 = (ds2_request.data[1] << 2) | ((sint16)(ds2_request.data[2] & 0xC0) >> 6);
            dst = DS2_REPLY.data;
            src = (uint8 *)((uint16)reply_addr & 0x3FFF);
            rem = ds2_request.data[4];
            while (rem > 0) {
#if SW_GEN >= 0x0110AB
                if (w_FE00 == 0 && (uint16)src >= 0x3F00 && (uint16)src <= 0x3F63) {
                    *dst++ = 0xFF;
                    src++;
                } else {
                    *dst++ = *src++;
                }
#else
                *dst++ = *src++;
#endif
                if ((uint16)src > 0x3FFF) {
                    src = (uint8 *)0;
                    if (w_FE00 == 0x1F) {
                        rem--;
                        break;
                    }
                    w_FE00 += 1;
                }
                rem--;
            }
            w_FE00 = saved_dpp0;
            DS2_REPLY.len = (ds2_request.data[4] + 4) - rem;
            DS2_REPLY.status = DS2_ACK;
        } else {
            boot_reply_param_err();
        }
    } else {
        boot_reply_param_err();
    }
}

extern uint8  v_C152;                   /* 0110C6: 0xC152 */
extern uint8  v_F751;                   /* 0110C6: 0xF751 */
extern uint8  v_F8AC;                   /* 0110C6: 0xF8AC */
extern uint16 w_F722;                   /* 0110C6: 0xF722 */
extern uint32 l_F724;                   /* 0110C6: 0xF724 */
extern uint32 l_F728;                   /* 0110C6: 0xF728 */
extern uint8  flash_unlock_key0;        /* 0110C6: 0xF732 */
extern uint8  flash_unlock_key1;        /* 0110C6: 0xF733 */
extern uint8  flash_unlock_key2;        /* 0110C6: 0xF734 */
extern uint8  flash_unlock_key3;        /* 0110C6: 0xF735 */
extern bit    b_FD02_1;

extern uint8  n_013F6(uint16 mode);     /* 0110C6: 0x013F6 */
extern void   n_0158C(void);            /* 0110C6: 0x0158C */
extern uint8  n_015D2(void *src, uint16 len); /* 0110C6: 0x015D2 */
extern void   n_01688(void);            /* 0110C6: 0x01688 */
extern uint16 n_0169C(void);            /* 0110C6: 0x0169C */
extern uint8  n_01832(void);            /* 0110C6: 0x01832 */
extern _far void n_0195C(void *src, uint32 dst, uint16 len); /* 0110C6: 0x0195C */

/* Service 0x07: program flash or RAM block. */
_far void ds2_svc_program(void) /* 0110C6: 0x02482 */
{
    uint16 res;
    uint8 *dst;
    uint8 *src;

    BYTE(l_F724, 0) = ds2_request.data[3];
    BYTE(l_F724, 1) = ds2_request.data[2];
    BYTE(l_F724, 2) = ds2_request.data[1];
    BYTE(l_F724, 3) = 0;
    v_F8AC = 1;
    DS2_REPLY.status = DS2_ACK;
    l_F728 = ds2_request.data[4];

    if (v_F737 == 2 || v_F737 == 0x20) {
        if ((sint16)ds2_request.data[4] < 0x77) {
            if (v_F737 == 2) {
                switch (ds2_request.data[0]) {
                case 6:
                    if (flash_job_area == 0) {
                        v_F751 = n_01832();
                        if (v_F751 == 1) {
                            res = n_013F6(1);
                            if (res != 0)
                                res = n_013F6(2);
                        } else if (v_F751 == 2) {
                            res = n_013F6(0);
                        } else {
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        }
                        n_0158C();
                        if (res == 0) {
                            v_F8AC = 2;
                            res = ds2_request.data[4];
                        } else {
                            res = n_015D2(&ds2_request.data[5], ds2_request.data[4]);
                            if (res == 1) {
                                v_F8AC = 1;
                                res = w_F722;
                            } else if (res == 2) {
                                v_F8AC = 2;
                                res = w_F722;
                            } else {
                                DS2_REPLY.status = DS2_PARAM_ERR;
                            }
                        }
                    } else {
                        DS2_REPLY.status = DS2_REJECTED;
                    }
                    break;
                case 2:
                    if (flash_job_area == 0) {
                        if (n_01832() == 3) {
                            flash_unlock_key0 = 0x53;
                            flash_unlock_key1 = 0xAC;
                            flash_unlock_key2 = 0xCA;
                            flash_unlock_key3 = 0x35;
                            n_0195C(&ds2_request.data[5], l_F724, ds2_request.data[4]);
                            if (b_FD02_1)
                                v_F8AC = 1;
                            else
                                v_F8AC = 2;
                            res = w_F722;
                        } else {
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        }
                    } else {
                        res = n_015D2(&ds2_request.data[5], ds2_request.data[4]);
                        if (res == 1) {
                            v_F8AC = 1;
                            res = w_F722;
                        } else if (res == 2) {
                            v_F8AC = 2;
                            res = w_F722;
                        } else {
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        }
                    }
                    break;
                case 0x0F:
                    n_015D2(&ds2_request.data[5], ds2_request.data[4]);
                    if (flash_job_area == 0) {
                        v_F751 = n_01832();
                    } else {
                        n_01688();
                        if (v_F751 == 2)
                            flash_status |= FLASH_ST_CAL_REQUEST;
                        else
                            flash_status |= FLASH_ST_PROG_REQUEST;
                    }
                    res = n_0169C();
                    if (0x0001 & res)
                        v_F8AC = 9;
                    else if (0x0002 & res)
                        v_F8AC = 10;
                    else if (0x0008 & res)
                        v_F8AC = 11;
                    else if (0x0004 & res)
                        v_F8AC = 13;
                    else if (0x0010 & res)
                        v_F8AC = 14;
                    else if (0x0020 & res)
                        v_F8AC = 1;
                    else
                        v_F8AC = 2;

                    if (flash_status & (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_REQUEST |
                                        FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_REQUEST)) {
                        DS2_REPLY.status = DS2_BUSY;
                    } else {
                        DS2_REPLY.status = DS2_ACK;
                        if (v_F751 == 1 && (flash_status & FLASH_ST_PROG_OK) == 0)
                            v_F8AC = 12;
                        else if (v_F751 == 2 && (flash_status & FLASH_ST_CAL_OK) == 0)
                            v_F8AC = 15;
                    }
                    res = ds2_request.data[4];
                    break;
                default:
                    DS2_REPLY.status = DS2_PARAM_ERR;
                    break;
                }
            } else {
                if (ds2_request.data[0] == 0 && ds2_request.data[4] > 0 &&
                    0xC000UL <= l_F724 &&
                    (uint32)ds2_request.data[4] + l_F724 <= (uint32)&v_C152) {
                    dst = (uint8 *)(uint16)l_F724;
                    src = &ds2_request.data[5];
                    for (res = 0; res < ds2_request.data[4]; res++) {
                        *dst = *src;
                        l_F724++;
                        if (*dst != *src) {
                            v_F8AC = 2;
                            break;
                        }
                        dst++;
                        src++;
                        v_F8AC = 1;
                    }
                } else {
                    DS2_REPLY.status = DS2_PARAM_ERR;
                }
            }
        } else {
            DS2_REPLY.status = DS2_PARAM_ERR;
        }
    } else {
        DS2_REPLY.status = DS2_REJECTED;
    }

    if (DS2_REPLY.status != DS2_PARAM_ERR) {
        if (DS2_REPLY.status != DS2_REJECTED) {
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.data[0] = ds2_request.data[0];
            DS2_REPLY.data[1] = BYTE(l_F724, 2);
            DS2_REPLY.data[2] = BYTE(l_F724, 1);
            DS2_REPLY.data[3] = BYTE(l_F724, 0);
            DS2_REPLY.data[4] = (uint8)res;
            DS2_REPLY.data[5] = v_F8AC;
            if (DS2_REPLY.status == DS2_BUSY)
                boot_reply_busy();
        } else {
            boot_reply_rejected();
        }
    } else {
        boot_reply_param_err();
    }
}

/* Service 0x0A: report boot/program/calibration flash checksum status. */
_far void ds2_svc_flash_status(void) /* 0110C6: 0x02832 */
{
    if (flash_job_area == 0) {
        if ((flash_status & (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_DONE)) == 0)
            flash_status |= FLASH_ST_CAL_REQUEST;
        if ((flash_status & (FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_DONE)) == 0)
            flash_status |= FLASH_ST_PROG_REQUEST;
        if ((flash_status & (FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_DONE)) == 0)
            flash_status |= FLASH_ST_BOOT_REQUEST;
        if ((flash_status & FLASH_ST_BUSY) != 0) {
            boot_reply_busy();
        } else {
            DS2_REPLY.len = DS2_LEN(1);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = 0;
            if ((flash_status & FLASH_ST_BOOT_OK) == 0)
                DS2_REPLY.data[0] |= 1;
            if ((flash_status & FLASH_ST_PROG_OK) == 0)
                DS2_REPLY.data[0] |= 2;
            if ((flash_status & FLASH_ST_CAL_OK) == 0)
                DS2_REPLY.data[0] |= 4;
        }
    } else {
        boot_reply_rejected();
    }
}


extern const huge_uint8 h_03F00;            /* 0110C6: 0x03F00 */
extern const huge_uint8 h_03FA6;            /* 0110C6: 0x03FA6 */
extern const huge_uint8 h_03FB2;            /* 0110C6: 0x03FB2 */
extern const huge_uint8 *prog_hdr_cal_base; /* 0110C6: 0x502FA */
extern _far void n_010EA(void);                  /* 0110C6: 0x010EA */

/* Service 0x53: report part-number addresses or reset ECU. */
_far void ds2_svc_part_numbers(void) /* 0110C6: 0x028C4 */
{
    switch (ds2_request.data[0]) {
    case 0:
        ds2_reply_addr24((uint32)&h_03F00, 3);
        ds2_reply_addr24((uint32)&h_03FA6, 9);
        ds2_reply_addr24((uint32)&h_03FB2, 15);
        ds2_reply_addr24((uint32)&f_03F9C, 0x15);
        ds2_reply_addr24((uint32)&h_03F98, 0x18);
        ds2_reply_addr24((uint32)f_03C40, 0x1B);
        ds2_reply_addr24((uint32)f_03F8C, 0x24);
        DS2_REPLY.data[0x2D] = h_03C3C;
        DS2_REPLY.data[0x2E] = h_03C3C;
        break;
    case 0xF0:
        if (v_F737 == 0x20) {
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.status = DS2_ACK;
            if (n_013C6() == 0) {
                if ((uint8)(BYTE(prog_hdr_ident, 0) & 1) == 0)
                    ds2_reply_addr24((uint32)prog_hdr_ident - 0x1C, 0);
                else
                    ds2_reply_addr24((uint32)prog_hdr_ident - 0x1B, 0);
                ds2_reply_addr24((uint32)prog_hdr_cal_base + 0x3C, 3);
            } else {
                ds2_reply_addr24(0x0005002CL, 0);
                ds2_reply_addr24(0x0004804CL, 3);
            }
        } else {
            boot_reply_rejected();
        }
        break;
    case 0xFC:
        if (v_F737 == 0x20) {
            n_010EA();
            _srst();
        } else {
            boot_reply_rejected();
        }
        break;
    default:
        boot_reply_param_err();
        break;
    }
}


/* Dispatch incoming DS2 service code in ds2_cmd. */
_far void ds2_dispatch(void) /* 0110C6: 0x02A0A */
{
    switch (ds2_cmd) {
    case 0x07:
        ds2_svc_program();
        break;
    case 0x06:
        ds2_svc_read_memory();
        break;
    case 0x00:
        ds2_svc_ident();
        break;
    case 0x0A:
        ds2_svc_flash_status();
        break;
    case 0x0D:
        ds2_svc_boot_ident();
        break;
    case 0x53:
        if (ds2_request.data[0] == 0xF0 || ds2_request.data[0] == 0xFC)
            ds2_svc_part_numbers();
        else
            boot_reply_param_err();
        break;
    case 0x90:
        if (diag_session == SESSION_TIMED_OUT) {
            if (ds2_rx_done && ds2_rx_timer >= 0x1E) {
                ds2_svc_security();
            } else {
                ds2_reply_due = 0;
                ds2_svc_pending = 1;
                ds2_reply_delay = 5;
            }
        } else {
            boot_reply_busy();
        }
        break;
    case 0x91:
        ds2_svc_baud_rate();
        break;
    default:
        boot_reply_nak();
        break;
    }
}
