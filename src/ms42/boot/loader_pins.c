/* loader_pins.c - MS42 boot loader pin pulse routine (09ED6). */
#include "ms42.h"
#include "boot.h"

extern volatile uint8 v_D000, CC24B_FE70;
extern volatile uint16 T0_FE50;
typedef struct { volatile uint16 *port; volatile uint16 *dp; uint16 mask; } ldr_pin6_t;
extern ldr_pin6_t pin_tbl_49806[];                      /* 0110C6: 0x49806 */

void ldr_pins_pulse_09ED6(uint16 bits) /* 0110C6: 0x09ED6 */
{
    ldr_pin6_t *p;

    p = pin_tbl_49806;
    do {
        if ((1 & bits) != 0)
            *p->port &= ~p->mask;
        p++;
        bits >>= 1;
    } while (bits != 0);
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    while (T0_FE50 < 0x03E8)
        ;
    p = pin_tbl_49806;
    do {
        *p->port |= p->mask;
        p++;
    } while (p <= &pin_tbl_49806[3]);
    v_D000 = CC24B_FE70;
    T0_FE50 = 0;
    while (T0_FE50 < 0x03E8)
        ;
}

uint16 ldr_pin_ctrl_09170(uint16 pin, uint16 mode) /* 0110C6: 0x09170 */
{
    ldr_pin6_t info;
    uint16 m;
    uint16 prev;

    ((void (*)(uint16, ldr_pin6_t *))0x01C4)(pin, &info);
    m = info.mask;
    prev = 1;
    if (*info.dp & m) {
        prev = 2;
        if (*info.port & m)
            prev = 3;
    }
    if (mode == 1) {
        *info.dp &= ~m;
    } else {
        if (mode == 2) {
            *info.port &= ~m;
        } else {
            *info.port |= m;
        }
        *info.dp |= m;
        v_D000 = CC24B_FE70;
    }
    return prev;
}
