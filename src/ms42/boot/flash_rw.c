/* flash_rw.c - MS42 boot flash write entry point. */
#include "ms42.h"
#include "boot.h"

extern uint8 flash_key[4];              /* 0110C6: 0xF732 */
extern uint32 flash_addr;               /* 0110C6: 0xF71C */
extern uint8 *flash_src;                /* 0110C6: 0xF720 */
extern uint16 flash_left;               /* 0110C6: 0xF722 */
extern uint16 flash_poll_period;        /* 0110C6: 0xF76A */
extern bit b_FD02_0, b_FD02_1, b_FD02_2, b_FD02_3, b_FD02_4;
extern volatile uint16 WDTCON_FFAE;
typedef void (*boot_hook_t)(void);
extern boot_hook_t v_42B2;
extern boot_hook_t v_42B6;
extern _far void flash_write_ram(void); /* 0110C6: 0x02F1A */
extern _far void flash_erase_ram(void); /* 0110C6: 0x0306A */
extern _far void flash_poll_hook(void); /* 0110C6: 0x031BC */
extern _far void flash_poll_end(void);  /* 0110C6: 0x031BE */
extern uint8 v_C000[];
extern uint8 v_C152[];
extern _far void f_0C000(void);

#define FLASH_KEY_OK()  ((flash_key[0] == 0x53 || flash_key[0] == 0x65) && \
                         (flash_key[1] == 0xAC || flash_key[1] == 0x96) && \
                         flash_key[2] == 0xCA && flash_key[3] == 0x35)

/* Write flash_left bytes from flash_src to flash_addr via RAM-resident flash code. */
_far void n_0199E(void) /* 0110C6: 0x0199E */
{
    uint16 i;
    huge_uint8 *dst;
    uint8 c;
    auto const huge_uint8 *src;

    if (FLASH_KEY_OK()) {
        if (flash_left != 0) {
            if ((uint16)flash_erase_ram - (uint16)flash_write_ram <= (uint16)(v_C152 - v_C000)) {
                c = 0xFF;
                if (flash_key[0] == 0x53) {
                    i = 0;
                    dst = (huge_uint8 *)flash_addr;
                    do {
                        c = *dst++;
                        i++;
                    } while (i < flash_left && c == 0xFF);
                }
                flash_addr += 0x80000L;
                if (c == 0xFF) {
                    if ((flash_addr + flash_left) & 1)
                        b_FD02_4 = 1;
                    else
                        b_FD02_4 = 0;
                    if (flash_addr & 1) {
                        b_FD02_3 = 1;
                        flash_left++;
                        flash_src--;
                        flash_addr--;
                        c = 1;
                    } else {
                        b_FD02_3 = 0;
                    }
                    WDTCON_FFAE = 0x3301;
                    _srvwdt();
                    src = (const huge_uint8 *)flash_write_ram;
                    dst = v_C000;
                    for (i = (uint16)flash_write_ram; i < (uint16)flash_erase_ram; i++) {
                        *dst++ = *src++;
                    }
                    flash_poll_period = 0xFFFF;
                    src = (const huge_uint8 *)flash_poll_hook;
                    dst = v_C152;
                    for (i = (uint16)flash_poll_hook; i < (uint16)flash_poll_end; i++) {
                        *dst++ = *src++;
                    }
                    if (!b_FD02_0)
                        v_42B2();
                    WDTCON_FFAE = 0x3301;
                    _srvwdt();
                    f_0C000();
                    if (!b_FD02_0)
                        v_42B6();
                    dst = v_C152;
                    for (i = (uint16)flash_poll_hook; i < (uint16)flash_poll_end; dst++) {
                        *dst = 0;
                        i++;
                    }
                    dst = v_C000;
                    for (i = (uint16)flash_write_ram; i < (uint16)flash_erase_ram; dst++) {
                        *dst = 0;
                        i++;
                    }
                    if (c == 1 && flash_left != 0)
                        flash_left--;
                } else {
                    b_FD02_1 = 0;
                    flash_left = 0;
                }
            } else {
                b_FD02_1 = 0;
                flash_left = 0;
            }
        } else {
            b_FD02_1 = 1;
            flash_left = 0;
        }
    } else {
        b_FD02_1 = 0;
        flash_left = 0;
    }
}

typedef unsigned long huge_uint32;

extern uint16 w_F74E;
extern uint8 v_F750;
extern volatile uint16 ADCON_FFA0;
extern volatile bit b_FFA0_7;

/* Erase the flash sector at flash_addr via RAM-resident flash code. */
_far void f_01BC2(void) /* 0110C6: 0x01BC2 */
{
    uint16 i;
    huge_uint8 *dst;
    auto const huge_uint8 *src;

    *(huge_uint32 *)&flash_addr += 0x80000L;
    if (FLASH_KEY_OK()) {
        if ((uint16)flash_poll_hook - (uint16)flash_erase_ram <= (uint16)(v_C152 - v_C000)) {
            if (flash_key[1] == 0x96) {
                w_F74E = 0;
                v_F750 = 8;
                ADCON_FFA0 = 0x0081;
                b_FFA0_7 = 1;
            }
            WDTCON_FFAE = 0x3301;
            _srvwdt();
            src = (const huge_uint8 *)flash_erase_ram;
            dst = v_C000;
            for (i = (uint16)flash_erase_ram; i < (uint16)flash_poll_hook; i++) {
                *dst++ = *src++;
            }
            flash_poll_period = 0xFFFF;
            src = (const huge_uint8 *)flash_poll_hook;
            dst = v_C152;
            for (i = (uint16)flash_poll_hook; i < (uint16)flash_poll_end; i++) {
                *dst++ = *src++;
            }
            if (!b_FD02_0)
                v_42B2();
            WDTCON_FFAE = 0x3301;
            _srvwdt();
            f_0C000();
            if (!b_FD02_0)
                v_42B6();
            dst = v_C152;
            for (i = (uint16)flash_poll_hook; i < (uint16)flash_poll_end; dst++) {
                *dst = 0;
                i++;
            }
            dst = v_C000;
            for (i = (uint16)flash_erase_ram; i < (uint16)flash_poll_hook; dst++) {
                *dst = 0;
                i++;
            }
        } else {
            b_FD02_2 = 0;
        }
    } else {
        b_FD02_2 = 0;
    }
}

typedef struct {
    uint32 first;
    uint32 last;
} romchk_range_t;

typedef struct {
    uint16 crc;
    uint16 nranges;
    romchk_range_t range[3];
    uint16 pad1C;
    uint16 cal_mode;
} romchk_table_t;
typedef romchk_table_t huge_romchk_table_t;
typedef unsigned long huge_uint32;

typedef union {
    uint16 w;
    uint8 b[2];
} romchk_crc_t;

typedef union {
    const huge_romchk_table_t *p;
    uint8 b;
} romchk_ptr_u;

typedef union {
    const huge_uint8 *p;
    uint32 u;
    uint8 b;
} romchk_tail_u;

extern romchk_crc_t prog_chk_crc;       /* 0110C6: 0xF752 */
extern uint16 boot_chk_crc;             /* 0110C6: 0xF754 */
extern romchk_crc_t cal_chk_crc;        /* 0110C6: 0xF756 */
extern uint32 prog_chk_addr;            /* 0110C6: 0xF758 */
extern uint32 boot_chk_addr;            /* 0110C6: 0xF75C */
extern uint32 cal_chk_addr;             /* 0110C6: 0xF760 */
extern uint8 prog_chk_range;            /* 0110C6: 0xF764 */
extern uint8 cal_chk_range;             /* 0110C6: 0xF765 */

extern const far_uint16 romchk_boot_crc;   /* 0110C6: 0x03C24 */
extern const far_uint32 romchk_boot_first; /* 0110C6: 0x03C28 */
extern const far_uint32 romchk_boot_last;  /* 0110C6: 0x03C2C */
extern const far_uint16 romchk_seed_boot;  /* 0110C6: 0x03FE6 */

extern romchk_ptr_u v_42CE;                /* 0110C6: 0x42CE */
extern const huge_uint8 *v_42D2;           /* 0110C6: 0x42D2 */
extern romchk_tail_u v_42D6;               /* 0110C6: 0x42D6 */
extern romchk_ptr_u v_42F2;                /* 0110C6: 0x42F2 */
extern const huge_uint8 *v_42F6;           /* 0110C6: 0x42F6 */

extern _far void f_00F0C(const huge_uint8 *p, uint16 *crc); /* 0110C6: 0x00F0C */

/* Advance boot/prog/cal CRC-16 ROM checks requested in flash_status. */
_far void f_00AC2(void) /* 0110C6: 0x00AC2 */
{
    uint8 off;

    if (flash_status & 0x1000) {
        flash_status &= 0x87FF;
        if (romchk_boot_first != 0xFFFFFFFFUL) {
            boot_chk_addr = romchk_boot_first;
            boot_chk_crc = romchk_seed_boot;
            flash_status |= 0x0800;
        } else {
            flash_status &= 0xFBFF;
            flash_status |= 0x6000;
        }
    } else if (flash_status & 0x0800) {
        if (boot_chk_addr <= romchk_boot_last) {
            f_00F0C((const huge_uint8 *)boot_chk_addr, &boot_chk_crc);
            boot_chk_addr++;
        } else if (boot_chk_crc == romchk_boot_crc) {
            flash_status &= 0xF7FF;
            flash_status |= 0x2400;
        } else {
            flash_status &= 0xF3FF;
            flash_status |= 0x2000;
        }
    }
    if (flash_status & 0x0080) {
        flash_status &= 0xFC3F;
        if ((uint8)(v_42CE.b & 1) == 0) {
            if (v_42CE.p->range[0].first != 0xFFFFFFFFUL) {
                prog_chk_addr = v_42CE.p->range[0].first;
                prog_chk_crc.b[0] = v_42D2[0];
                prog_chk_crc.b[1] = v_42D2[1];
                flash_status |= 0x0040;
            } else {
                flash_status &= 0xFFDF;
                flash_status |= 0x0300;
            }
        } else {
            flash_status &= 0xFFDF;
            flash_status |= 0x0300;
        }
        prog_chk_range = 0;
    } else if (flash_status & 0x0040) {
        if (prog_chk_addr <= *(const huge_uint32 *)(((sint16)(prog_chk_range << 3) + (const huge_uint8 *)v_42CE.p) + 8)) {
            f_00F0C((const huge_uint8 *)prog_chk_addr, &prog_chk_crc.w);
            prog_chk_addr++;
        } else if (++prog_chk_range < v_42CE.p->nranges) {
            prog_chk_addr = *(const huge_uint32 *)(((sint16)(prog_chk_range << 3) + (const huge_uint8 *)v_42CE.p) + 4);
        } else if (v_42CE.p->crc == prog_chk_crc.w) {
            flash_status &= 0xFFBF;
            flash_status |= 0x0120;
        } else {
            flash_status &= 0xFF9F;
            flash_status |= 0x0100;
        }
    }
    if (flash_status & 0x0004) {
        flash_status &= 0xFFE1;
        if ((uint8)(v_42F2.b & 1) == 0 && v_42D6.u != 0xFFFFFFFFUL) {
            if (v_42F2.p->range[0].first != 0xFFFFFFFFUL && v_42F2.p->range[0].last != 0xFFFFFFFFUL) {
                cal_chk_addr = v_42F2.p->range[0].first;
                cal_chk_crc.b[0] = v_42F6[0];
                cal_chk_crc.b[1] = v_42F6[1];
                flash_status |= 0x0002;
            } else {
                flash_status &= 0xFFFE;
                flash_status |= 0x0018;
            }
        } else {
            flash_status &= 0xFF9E;
            flash_status |= 0x0318;
        }
        cal_chk_range = 0;
    } else if (flash_status & 0x0002) {
        if (cal_chk_addr <= *(const huge_uint32 *)(((sint16)(cal_chk_range << 3) + (const huge_uint8 *)v_42F2.p) + 8)) {
            f_00F0C((const huge_uint8 *)cal_chk_addr, &cal_chk_crc.w);
            cal_chk_addr++;
        } else if (++cal_chk_range < v_42F2.p->nranges) {
            cal_chk_addr = *(const huge_uint32 *)(((sint16)(cal_chk_range << 3) + (const huge_uint8 *)v_42F2.p) + 4);
        } else {
            flash_status &= 0xFFFD;
            flash_status |= 0x0008;
            if (v_42F2.p->cal_mode != 0xFFFF) {
                if (v_42F2.p->crc == cal_chk_crc.w) {
                    flash_status |= 0x0001;
                } else {
                    flash_status &= 0xFFFE;
                }
            } else {
                if ((uint8)(v_42D6.b & 1) == 0)
                    off = 0x1C;
                else
                    off = 0x1B;
                if (*(v_42D6.p - off) == 0xA8) {
                    flash_status |= 0x0001;
                } else {
                    flash_status &= 0xFFFE;
                    flash_status |= 0x0010;
                }
            }
        }
    }
}

extern const far_uint16 fv_0C012;
extern _far void f_0C014(void);

/* Validate RAM-resident loader header/CRC at 0xC000 and jump to 0xC014. */
_far uint8 f_010EA(void) /* 0110C6: 0x010EA */
{
    const huge_uint8 *p;
    const huge_uint8 *sig;
    auto uint16 crc;

    p = (const huge_uint8 *)0x0000C00CL;
    sig = (const huge_uint8 *)0x00003FE8L;
    crc = 0;
    do {
        if (*sig != *p)
            return 2;
        sig++;
        p++;
        crc++;
    } while (crc < 6);
    if (*p == 0x4D && p[1] == 0x54) {
        crc = fv_0C012;
        p = (const huge_uint8 *)*(const far_uint32 *)0x0000C004L;
        while (p <= (const huge_uint8 *)*(const far_uint32 *)0x0000C008L) {
            f_00F0C(p, &crc);
            p++;
        }
        if (crc == *(const huge_uint16 *)0x0000C000L) {
            f_0C014();
            return 0;
        } else {
            return 1;
        }
    } else {
        return 2;
    }
}

/* Copy len bytes from redundant triple-stored huge buffer src into dst. */
_far uint8 f_0129A(const huge_uint8 *src, uint8 *dst, uint8 len) /* 0110C6: 0x0129A */
{
    uint8 off1;
    uint8 off2;
    const huge_uint8 *p;
    auto uint8 cnt;

    off1 = 0;
    off2 = len;
    for (;;) {
        cnt = 0;
        p = src;
        for (;;) {
            *dst++ = p[off1];
            cnt++;
            if (cnt >= len)
                return 0;
            if (p[off1] != p[off2])
                break;
            p++;
        }
        dst -= cnt;
        if (off2 >= len * 2) {
            if (off1 >= len)
                break;
            off1 += len;
        } else {
            off2 += len;
        }
    }
    return 1;
}

extern uint8 v_F737; /* 0110C6: 0xF737 */
extern uint8 v_F739; /* 0110C6: 0xF739 */
extern uint8 v_F751; /* 0110C6: 0xF751 */

/* Reset boot flash-job state flags. */
_near void n_01946(void) /* 0110C6: 0x01946 */
{
    flash_job_area = 0;
    v_F737 = 1;
    v_F751 = 0;
    v_F739 = 1;
}
