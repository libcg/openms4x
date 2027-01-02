/* boot_leaves.c - small boot-sector leaves whose compiled bytes match 0110C6. */
#include "ms42.h"
#include "globals.h"
#include "boot.h"

_near void f_0B49A(void) /* 0110C6: 0x0B49A */
{
}

extern uint8 v_F737;                    /* 0110C6: 0xF737 */

uint8 n_01688(void) /* 0110C6: 0x01688 */
{
    if (v_F737 == 2) {
        flash_job_area = 0;
        return 5;
    }
    return 0;
}

/* Return whether the boot receive pointers differ. */
extern uint16 w_FC80, boot_rx_index;
_near uint16 f_080EC(void) /* 0110C6: 0x080EC */
{
    uint16 r;

    _srvwdt();
    r = 0;
    if (w_FC80 != boot_rx_index)
        r |= 1;
    return r;
}

extern _far uint8 f_0129A(uint32 addr, uint8 *buf, uint8 len); /* 0110C6: 0x0129A */
extern _far uint8 f_01330(uint8 *a, uint8 *b, uint8 len, uint16 mask); /* 0110C6: 0x01330 */
extern _far const uint8 c_3FE8[];           /* 0110C6: 0x03FE8 */
extern _near uint32 c_502D6;                /* 0110C6: 0x502D6 */
extern _near uint32 c_502FA;                /* 0110C6: 0x502FA */

/* Validate three redundant boot/program/calibration header copies and compare masks. */
_near uint8 f_011C2(uint8 *p1, uint8 *p2, uint8 *p3, uint16 m1, uint16 m2) /* 0110C6: 0x011C2 */
{
    uint8 res;
    uint8 mask;

    res = 0;
    mask = 0;
    if (f_0129A((uint32)c_3FE8, p1, 8) != 0)
        res = 1;
    if (c_502D6 != 0xFFFFFFFFUL) {
        if (f_0129A(c_502D6, p2, 12) != 0)
            res |= 2;
    } else {
        res |= 2;
        mask = 2;
    }
    if (c_502FA != 0xFFFFFFFFUL) {
        if (f_0129A(c_502FA, p3, 16) != 0)
            res |= 4;
    } else {
        res |= 4;
        mask |= 4;
    }
    if (((uint16)mask & 2) == 0) {
        if (f_01330(p1, p2, 8, m1) != 0)
            res |= 8;
    }
    if (mask == 0) {
        if (f_01330(p2, p3, 12, m2) != 0)
            res |= 0x10;
    }
    if (res == 0)
        res |= 0x20;
    return res;
}

extern uint8 boot_ident_tmp[0x1A];      /* 0110C6: 0xF77E */
extern uint8 flash_key0;                /* 0110C6: 0xF732 */
extern _far void f_0195C(uint8 *src, huge_uint8 *dst, uint16 len); /* 0110C6: 0x0195C */

_far uint8 f_02D8E(void) /* 0110C6: 0x02D8E */
{
    return 0;
}

_far uint8 f_02D92(void) /* 0110C6: 0x02D92 */
{
    return 0;
}

_far uint8 f_02ED8(void) /* 0110C6: 0x02ED8 */
{
    return 0;
}

_far uint8 f_02EDC(void) /* 0110C6: 0x02EDC */
{
    return 0;
}

typedef union {
    uint32 l;
    uint8 b[4];
} u32_bytes_t;

extern u32_bytes_t ds2_addr_tmp;        /* 0110C6: 0xF798 */
extern uint8 ds2_reply_b1[];            /* 0110C6: 0xF821 */
extern uint8 ds2_reply_b2[];            /* 0110C6: 0xF822 */
extern uint8 ds2_reply_b3[];            /* 0110C6: 0xF823 */

_far void ds2_reply_addr24(uint32 addr, uint8 off) /* 0110C6: 0x02CDC */
{
    ds2_addr_tmp.l = addr;
    ds2_reply_b1[off] = ds2_addr_tmp.b[2];
    ds2_reply_b2[off] = ds2_addr_tmp.b[1];
    ds2_reply_b3[off] = ds2_addr_tmp.b[0];
}

_far uint8 n_02D96(void) /* 0110C6: 0x02D96 */
{
    huge_uint8 *p;
    uint8 i, saved;

    p = (huge_uint8 *)0x4FFD6UL;
    i = 0;
    do {
        boot_ident_tmp[i] = *p;
        i++;
        p++;
    } while (i < 0x1A);
    saved = flash_key0;
    flash_key0 = 0x53;
    f_0195C(boot_ident_tmp, (huge_uint8 *)0x7FFE6UL, 0x1A);
    flash_key0 = saved;
    return 0;
}

_far huge_uint8 *n_02EE0(void) /* 0110C6: 0x02EE0 */
{
    huge_uint8 *p;

    for (p = (huge_uint8 *)0x4FFD6UL; p < (huge_uint8 *)0x4FFF0UL; p++) {
        if (*p != 0xFF)
            return (huge_uint8 *)0x4FFD6UL;
    }
    return (huge_uint8 *)0x7FFE6UL;
}
