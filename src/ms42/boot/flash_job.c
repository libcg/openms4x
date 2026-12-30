/* flash_job.c - MS42 boot flash jobs and identification block. */
#include "ms42.h"
#include "boot.h"

extern uint8 flash_unlock_key0;          /* 0110C6: 0xF732 */
extern uint8 ident_block[];              /* 0110C6: 0xF77E */
extern const huge_uint8 *prog_hdr_ident;         /* 0110C6: 0x502D6 */
extern const huge_uint8 *prog_hdr_part_number;   /* 0110C6: 0x502DE */
extern const huge_uint8 *prog_hdr_part_number_b; /* 0110C6: 0x502E2 */
extern _far uint8 n_013C6(void);               /* 0110C6: 0x013C6 */
extern _far void n_0195C(void *src, uint32 dst, uint16 len); /* 0110C6: 0x0195C */

#define IDENT_BLOCK_LEN 0x1A
#define IDENT_PROG_LEN  12
#define IDENT_PART_LEN  7
#define PROG_NONE       0xFFFFFFFFL

/* Build the identification block from the program header records and write
 * it to the calibration identification area. Counterpart of MS43
 * ident_block_build. */
_far uint8 n_02DEE(void) /* 0110C6: 0x02DEE */
{
    uint8 i;
    uint8 key;

    i = 0;
    do {
        ident_block[i] = 0xFF;
        i++;
    } while (i < IDENT_BLOCK_LEN);
    if (n_013C6() == 0) {
        if ((uint32)prog_hdr_ident != PROG_NONE) {
            i = 0;
            do {
                ident_block[i] = prog_hdr_ident[i];
                i++;
            } while (i < IDENT_PROG_LEN);
        }
        if ((uint32)prog_hdr_part_number != PROG_NONE) {
            i = 0;
            do {
                ident_block[i + IDENT_PROG_LEN] = prog_hdr_part_number[i];
                i++;
            } while (i < IDENT_PART_LEN);
        }
        if ((uint32)prog_hdr_part_number_b != PROG_NONE) {
            i = 0;
            do {
                ident_block[i + 19] = prog_hdr_part_number_b[i];
                i++;
            } while (i < IDENT_PART_LEN);
        }
        key = flash_unlock_key0;
        flash_unlock_key0 = 0x53;
        n_0195C(ident_block, 0x0004FFD6L, IDENT_BLOCK_LEN);
        flash_unlock_key0 = key;
    }
    return 0;
}

_far uint8 n_02D86(void) /* 0110C6: 0x02D86 */
{
    return 0;
}

_far uint8 n_02D8A(void) /* 0110C6: 0x02D8A */
{
    return 0;
}

extern const uint8 cal_sig[4];           /* 0110C6: 0x4FFF0 */

/* Check the 4-byte calibration signature at 0x4FFF0 (DPP2: 0xBFF0):
 * 0 = valid (42 24 48 90), 1 = erased (FF FF FF FF), 0xFF = corrupt. */
_far uint8 f_01368(void) /* 0110C6: 0x01368 */
{
    if (cal_sig[0] == 0x42 && cal_sig[1] == 0x24 &&
        cal_sig[2] == 0x48 && cal_sig[3] == 0x90)
        return 0;
    if (cal_sig[0] == 0xFF && cal_sig[1] == 0xFF &&
        cal_sig[2] == 0xFF && cal_sig[3] == 0xFF)
        return 1;
    return 0xFF;
}

extern uint8 v_F737;                     /* 0110C6: 0xF737 */
extern uint8 flash_job_region;           /* 0110C6: 0xF751 */
extern bit b_FD02_0;
extern uint8 n_01832(void);              /* 0110C6: 0x01832 */

/* Validate flash job preconditions and assign flash_job_area (1=cal, 2=prog). */
_near uint8 f_0158C(void) /* 0110C6: 0x0158C */
{
    if (v_F737 == 2) {
        if (b_FD02_0) {
            if (flash_job_area == 0) {
                if (n_01832() == 2) {
                    flash_job_area = 1;
                    return 1;
                }
                if (flash_job_region == 1) {
                    flash_job_area = 2;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

extern volatile uint16 S0TIC_FF6C, P3_FFC4, DP3_FFC6, ODP3_F1C6;
extern bit b_FD00_4;
extern _far void f_02CB2(void);          /* 0110C6: 0x02CB2 */

/* Initialize boot ASC0 serial channel, port 3 pins, and link state. */
_far void f_01DC8(void) /* 0110C6: 0x01DC8 */
{
    S0BG = 0x0033;
    S0CON = 0x80F7;
    S0TIC_FF6C = 0x003A;
    S0TIC_FF6C = 0x0056;
    S0TIC_FF6C = 0x004E;
    P3_FFC4 = 0x2600;
    ODP3_F1C6 = 0x0000;
    DP3_FFC6 = 0x2608;
    f_02CB2();
    b_FD00_4 = 0;
}

extern uint8 flash_unlock_key1;          /* 0110C6: 0xF733 */
extern uint8 flash_unlock_key2;          /* 0110C6: 0xF734 */
extern uint8 flash_unlock_key3;          /* 0110C6: 0xF735 */
extern uint32 flash_job_addr;            /* 0110C6: 0xF724 */
extern uint32 flash_job_len;             /* 0110C6: 0xF728 */
extern bit b_FD02_1;

/* Program one data chunk into the validated flash region, advancing
 * flash_job_addr and decrementing flash_job_len. */
_near uint8 f_015D2(uint8 *src, uint8 len) /* 0110C6: 0x015D2 */
{
    flash_unlock_key0 = 0x53;
    if (v_F737 == 2) {
        flash_unlock_key1 = 0xAC;
        if (flash_job_area == 0)
            return 4;
        flash_unlock_key2 = 0xCA;
        if (flash_job_area == 1) {
            if (n_01832() != 2) {
                flash_job_region = 2;
                return 3;
            }
            flash_unlock_key3 = 0x35;
        } else {
            if (flash_job_area == 2) {
                if (n_01832() != 1) {
                    flash_job_region = 1;
                    return 3;
                }
            } else {
                return 3;
            }
            flash_unlock_key3 = 0x35;
        }
        n_0195C(src, flash_job_addr, len);
        flash_job_addr += len;
        flash_job_len -= len;
        if (b_FD02_1)
            return 1;
        else
            return 2;
    }
    return 0;
}

extern _far uint8 f_01368(void);         /* 0110C6: 0x01368 */
extern _far uint8 n_02D86(void);         /* 0110C6: 0x02D86 */
extern _far uint8 n_02D8A(void);         /* 0110C6: 0x02D8A */
extern _far uint8 n_02D96(void);         /* 0110C6: 0x02D96 */
extern _far uint8 n_02DEE(void);         /* 0110C6: 0x02DEE */
extern _far void n_0197E(uint32 addr);   /* 0110C6: 0x0197E */
extern bit b_FD02_2;

/* Erase calibration (bank=0) or program (bank=1: upper, bank=2: lower) flash
 * sectors after clearing the area signature. */
_near uint8 f_013F6(uint8 bank) /* 0110C6: 0x013F6 */
{
    uint32 zero;

    flash_unlock_key0 = 0x65;
    if (v_F737 == 2 && b_FD02_0) {
        flash_unlock_key1 = 0xAC;
        if (n_01832() != 0 && flash_job_area == 0) {
            flash_unlock_key2 = 0xCA;
            zero = 0;
            if (bank == 0 && flash_job_region == 2) {
                flash_unlock_key3 = 0x35;
                if (f_01368() == 0) {
                    if (n_02D86() != 0)
                        return 0;
                    if (n_02D96() != 0)
                        return 0;
                }
                if (f_01368() != 1) {
                    n_0195C(&zero, 0x0004FFF0UL, 4);
                    if (!b_FD02_1)
                        return 0;
                }
                n_0197E(0x00040000UL);
                if (b_FD02_2)
                    return 1;
                return 0;
            }
            if (flash_job_region == 1) {
                flash_unlock_key3 = 0x35;
                if (n_013C6() == 0) {
                    if (n_02D8A() != 0)
                        return 0;
                    if (n_02DEE() != 0)
                        return 0;
                }
                if (n_013C6() != 1) {
                    n_0195C(&zero, 0x00050000UL, 4);
                    if (!b_FD02_1)
                        return 0;
                }
                if (bank == 1) {
                    n_0197E(0x00050000UL);
                    if (!b_FD02_2)
                        return 0;
                    n_0197E(0x00060000UL);
                    if (!b_FD02_2)
                        return 0;
                    n_0197E(0x00070000UL);
                    if (!b_FD02_2)
                        return 0;
                    return 1;
                }
                if (bank == 2) {
                    n_0197E(0x00011000UL);
                    if (!b_FD02_2)
                        return 0;
                    n_0197E(0x00020000UL);
                    if (!b_FD02_2)
                        return 0;
                    n_0197E(0x00030000UL);
                    if (!b_FD02_2)
                        return 0;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

extern uint32 flash_job_addr;            /* 0110C6: 0xF724 */
extern uint32 flash_job_len;             /* 0110C6: 0xF728 */
extern uint8 flash_job_region;           /* 0110C6: 0xF751 */

/* Classify the requested [flash_job_addr, flash_job_addr + flash_job_len - 1]
 * range into region 1 (program), 2 (calibration), 3 (boot), or 0 (invalid). */
_near uint8 f_01832(void) /* 0110C6: 0x01832 */
{
    uint32 start;
    uint32 end;

    start = flash_job_addr;
    end = flash_job_addr;
    end += flash_job_len;
    end--;
    if ((start >= 0x50000UL && start <= 0x5000FUL) ||
        (start >= 0x4FFF0UL && start <= 0x4FFFFUL)) {
        flash_job_region = 0;
    } else if (start >= 0x40000UL && start <= 0x4FFEFUL) {
        if (end <= 0x4FFEFUL)
            flash_job_region = 2;
        else
            flash_job_region = 0;
    } else if (start >= 0x11000UL && start <= 0x7FFFFUL) {
        if ((end >= 0x50000UL && end <= 0x5000FUL) ||
            (end >= 0x4FFF0UL && end <= 0x4FFFFUL) ||
            (end >= 0x40000UL && end <= 0x4FFEFUL) ||
            (start < 0x50000UL && end > 0x5000FUL))
            flash_job_region = 0;
        else
            flash_job_region = 1;
    } else if (start >= 0x03C24UL && start <= 0x03FFFUL) {
        if (end <= 0x03FFFUL)
            flash_job_region = 3;
        else
            flash_job_region = 0;
    } else {
        flash_job_region = 0;
    }
    return flash_job_region;
}

extern uint8 n_011C2(uint16 a, uint16 b, uint16 c, uint16 d, uint16 e); /* 0110C6: 0x011C2 */
extern _far uint8 f_01368(void);         /* 0110C6: 0x01368 */
extern _far uint8 f_013C6(void);         /* 0110C6: 0x013C6 */
extern _far void f_0195C(uint8 *p, uint32 addr, uint16 len); /* 0110C6: 0x0195C */
extern uint8 v_F732, v_F733, v_F734, v_F735;
extern bit b_FD02_1;

/* Verify flash integrity, write cal/prog signatures when erased, and return boot status. */
_near uint16 n_0169C(void) /* 0110C6: 0x0169C */
{
    uint16 res;
    uint8 buf[4];

    res = 0;
    v_F732 = 0x53;
    v_F733 = 0xAC;
#if SW_GEN >= 0x0110AB
    BYTE(res, 0) = n_011C2(0xC000, 0xC010, 0xC020, 0xFE00, 0xFCC0);
#else
    BYTE(res, 0) = n_011C2(0xC000, 0xC010, 0xC020, 0xFC00, 0xFCC0);
#endif

    if ((flash_status & 0x0009) == 0x0009)
        res |= 0x8000;

    if ((buf[0] = f_01368()) == 1) {
        res |= 0x4000;
        if ((res & 0x8020) == 0x8020) {
            v_F734 = 0xCA;
            v_F735 = 0x35;
            buf[0] = 0x42;
            buf[1] = 0x24;
            buf[2] = 0x48;
            buf[3] = 0x90;
            f_0195C(buf, 0x0004FFF0UL, 4);
            if (b_FD02_1)
                res = (res | 0x3000) & 0xBFFF;
        }
    } else if (buf[0] == 0) {
        res |= 0x3000;
    }

    if ((flash_status & 0x0120) == 0x0120)
        res |= 0x0800;

    if ((buf[0] = f_013C6()) == 1) {
        res |= 0x0400;
        if ((res & 0x0800) != 0 && (res & 0x000B) == 0) {
            v_F734 = 0xCA;
            v_F735 = 0x35;
            buf[0] = 0x90;
            buf[1] = 0x48;
            buf[2] = 0x24;
            buf[3] = 0x42;
            f_0195C(buf, 0x00050000UL, 4);
            if (b_FD02_1)
                res = (res | 0x0300) & 0xFBFF;
        }
    } else if (buf[0] == 0) {
        res |= 0x0300;
    }

    if (v_F737 != 2)
        res |= 0x0040;
    if ((res & 0x1120) == 0x1120)
        res |= 0x0080;

    v_F732 = 0;
    v_F733 = 0;
    return res;
}
