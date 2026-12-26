/* rom_check.c - ROM self test: CRC over the program area and its report */
#include "ms43.h"
#include "crcchk.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

/* a failed ROM-check area: error bit in sys_ee_fault_flags, its flag b, fault 74 (FLT_074) through fmon_report_ee */
#define CRC_FAIL(err, b) \
    { \
        sys_ee_fault_flags |= err; \
        b = 1; \
        fmon_report_ee(err); \
        b_FDBA_10 = fmon_fault_active; \
        if (FMON(FLT_074).st & FMON_ST_TESTED) \
            FLT_CLR(fault_bits_1, FLT_074); \
        b_FD7E_15 = 1; \
    }

struct ab { uint32 a; uint32 b; };

extern const huge_uint8 * const c_6ED42;

extern const huge_uint8 * const c_6ED5A;

void crc16_table_update(uint32 *p, uint16 *crc, uint16 n);

extern const struct ab c_6FDE4[], c_73FE4[];
extern const uint16 fc_03C24;
extern const uint16 fc_03FE6;
extern const uint16 c_6FDE0;
extern const uint16 c_6FDE2;
extern const uint16 cal_cks; /* 430069: 0x73FE0 */
extern const uint16 c_73FE2;
extern const uint16 c_73FFE;
extern const uint32 fc_03C28, fc_03C2C;

void rom_crc_report(void) /* 430069: 0x23F00 */
{
    if (rom_crc_status & CRC_BUSY) {
        rom_crc_check();
        if (rom_crc_status & CRC_BOOT_DONE) {
            if (!(rom_crc_status & CRC_BOOT_OK)) {
                CRC_FAIL(CRC_ERR_BOOT, b_FD26_5);
            }
            rom_crc_status &= ~CRC_BOOT_DONE;
            b_FD26_2 = 1;
        }
        if (rom_crc_status & CRC_PROG_DONE) {
            if (!(rom_crc_status & CRC_PROG_OK) || (rom_crc_status & CRC_PROG_NONE)) {
                CRC_FAIL(CRC_ERR_PROG, b_FD26_7);
            }
            rom_crc_status &= ~CRC_PROG_DONE;
            b_FD26_4 = 1;
        }
        if (rom_crc_status & CRC_CAL_DONE) {
            if (!(rom_crc_status & CRC_CAL_OK)) {
                CRC_FAIL(CRC_ERR_CAL, b_FD26_6);
            }
            rom_crc_status &= ~CRC_CAL_DONE;
            b_FD26_3 = 1;
        }
    }
}

/* rom_crc_check: CRC check of three memory areas, done a slice per call (CRC helper crc16_table_update) */
void rom_crc_check(void) /* 430069: 0x63354 */
{
    uint16 n;
    if (rom_crc_status & CRC_BOOT_START) {
        rom_crc_status &= ~(CRC_BOOT_NONE | CRC_BOOT_DONE | CRC_BOOT_START | CRC_BOOT_RUN);
        if (fc_03C28 != CRC_NO_TABLE) {
            i_F642 = fc_03C28;
            i_F63A = fc_03FE6;
            rom_crc_status |= CRC_BOOT_RUN;
        } else
            rom_crc_status |= CRC_BOOT_NONE | CRC_BOOT_DONE;
    } else if (rom_crc_status & CRC_BOOT_RUN) {
        n = (uint16)(fc_03C2C - i_F642);
        if (n > CRC_SLICE)
            crc16_table_update(&i_F642, &i_F63A, CRC_SLICE);
        else {
            crc16_table_update(&i_F642, &i_F63A, 1 + n);
            if (i_F63A == fc_03C24) {
                rom_crc_status &= ~CRC_BOOT_RUN;
                rom_crc_status |= CRC_BOOT_DONE | CRC_BOOT_OK;
            } else {
                rom_crc_status &= ~(CRC_BOOT_RUN | CRC_BOOT_OK);
                rom_crc_status |= CRC_BOOT_DONE;
            }
        }
    }
    if (rom_crc_status & CRC_PROG_START) {
        rom_crc_status &= ~(CRC_PROG_NONE | CRC_PROG_DONE | CRC_PROG_START | CRC_PROG_RUN);
        if (c_6FDE4[0].a != CRC_NO_TABLE) {
            i_F63E = c_6FDE4[0].a;
            i_F638 = c_6ED42[0] + (c_6ED42[1] << 8);
            rom_crc_status |= CRC_PROG_RUN;
        } else
            rom_crc_status |= CRC_PROG_NONE | CRC_PROG_DONE;
        i_F696 = 0;
    } else if (rom_crc_status & CRC_PROG_RUN) {
        n = (uint16)(c_6FDE4[i_F696].b - i_F63E);
        if (n > CRC_PROG_SLICE)
            crc16_table_update(&i_F63E, &i_F638, CRC_PROG_SLICE);
        else {
            crc16_table_update(&i_F63E, &i_F638, 1 + n);
            i_F696++;
            if (i_F696 < (uint8)c_6FDE2)
                i_F63E = c_6FDE4[i_F696].a;
            else if (i_F638 == c_6FDE0) {
                rom_crc_status &= ~CRC_PROG_RUN;
                rom_crc_status |= CRC_PROG_DONE | CRC_PROG_OK;
            } else {
                rom_crc_status &= ~(CRC_PROG_RUN | CRC_PROG_OK);
                rom_crc_status |= CRC_PROG_DONE;
            }
        }
    }
    if (rom_crc_status & CRC_CAL_START) {
        rom_crc_status &= ~(CRC_CAL_NONE | CRC_CAL_DONE | CRC_CAL_START | CRC_CAL_RUN);
        if (c_73FE4[0].a != CRC_NO_TABLE) {
            if (c_73FFE != U16_MAX) {
                i_F646 = c_73FE4[0].a;
                i_F63C = c_6ED5A[0] + (c_6ED5A[1] << 8);
                rom_crc_status |= CRC_CAL_RUN;
            } else
#if SW_VARIANT_70
                rom_crc_status |= CRC_CAL_DONE | CRC_CAL_OK;
#else
                rom_crc_status |= CRC_CAL_DONE;
#endif
        } else
            rom_crc_status |= CRC_CAL_NONE | CRC_CAL_DONE;
        i_F697 = 0;
    } else if (rom_crc_status & CRC_CAL_RUN) {
        n = (uint16)(c_73FE4[i_F697].b - i_F646);
        if (n > CRC_SLICE)
            crc16_table_update(&i_F646, &i_F63C, CRC_SLICE);
        else {
            crc16_table_update(&i_F646, &i_F63C, 1 + n);
            i_F697++;
            if (i_F697 < (uint8)c_73FE2)
                i_F646 = c_73FE4[i_F697].a;
            else if (i_F63C == cal_cks) {
                rom_crc_status &= ~CRC_CAL_RUN;
                rom_crc_status |= CRC_CAL_DONE | CRC_CAL_OK;
            } else {
                rom_crc_status &= ~(CRC_CAL_RUN | CRC_CAL_OK);
                rom_crc_status |= CRC_CAL_DONE;
            }
        }
    }
}

/* rom_sum_u16_huge: accumulate n 16-bit words from a huge pointer p into *sum. */
void rom_sum_u16_huge(huge_uint16 *p, uint16 n, uint32 *sum) /* 430069: 0x5FD7C */
{
    uint32 s;
    s = *sum;
    for (; n != 0; n--) {
        s += *p;
        p++;
    }
    *sum = s;
}
