/* loader_dump.c - MS42 boot loader dump list validation. */
#include "ms42.h"
#include "boot.h"

extern _near uint8 ldr_rx_len[];          /* 0110C6: 0x48200 */
extern _near uint8 ldr_status;                /* 0110C6: 0x48302 */

struct ldr_dump_entry {                 /* 4 bytes */
    uint8 page;
    uint8 pad;
    uint8 addr_hi;
    uint8 addr_lo;
};
extern uint16 ldr_dump_valid;           /* 0110C6: 0xF600 */
extern uint16 ldr_dump_count;           /* 0110C6: 0xF602 */
extern struct ldr_dump_entry ldr_dump_list[]; /* 0110C6: 0xF604 */


/* Loader routine: take a list of 3-byte entries from the request; an entry whose
 * page byte (top 5 bits) is 0x48, 0x58 or 0x68 ends the list as out of range
 * (counterpart of MS43 ldr_dump_list_validate). */
void n_08F58(void) /* 0110C6: 0x08F58 */
{
    uint16 t;
    const uint8 *s;
    struct ldr_dump_entry *d;
    sint16 n;
    n = ldr_rx_len[0];
    s = &ldr_rx_len[3];
    d = ldr_dump_list;
    ldr_dump_valid = 0;
    ldr_dump_count = 0;
    do {
        t = *s & 0xF8;
        if (t == 0x48 || t == 0x58 || t == 0x68)
            t = 0x80;
        d->page = *s++;
        d->addr_hi = *s++;
        d->addr_lo = *s++;
        d++;
        ldr_dump_count++;
        n -= 3;
    } while (n > 3 && t < 0x80);
    if (n < 3) {
        ldr_status = 0xB3;
        return;
    }
    if (t >= 0x80) {
        ldr_status = 0xB0;
        return;
    }
    ldr_dump_valid = 0x55AA;
}


extern volatile bit CC1IC_FF7A_6;
extern struct ldr_dump_entry *ldr_blk36_first; /* 0110C6: 0x1800 */
extern struct ldr_dump_entry *ldr_blk36_last;  /* 0110C6: 0x1804 */
extern uint16 ldr_36_pin(uint16 page, uint16 pad); /* 0110C6: 0xE19C */

/* Loader routine: disable the capture interrupt and pin every dump list
 * entry that carries a pad byte (counterpart of MS43 ldr_36_stop). */
void n_0907E(void) /* 0110C6: 0x0907E */
{
    struct ldr_dump_entry *p;

    CC1IC_FF7A_6 = 0;
    p = ldr_blk36_first;
    do {
        if (p->pad != 0)
            ldr_36_pin(p->page, p->pad);
        p++;
    } while (p <= ldr_blk36_last);
}
