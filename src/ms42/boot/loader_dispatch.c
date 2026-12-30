/* loader_dispatch.c - MS42 boot loader command dispatcher (082CA) and CC1 toggle (09ADC). */
#include "ms42.h"
#include "boot.h"

extern volatile bit CC1IC_FF7A_6, T01CON_FF50_6;
extern volatile uint8 v_D000, CC24B_FE70;
extern volatile uint8 boot_fca3[4];                     /* 0110C6: 0xFCA3 */
extern _near uint8 ldr_rx_buf[];                        /* 0110C6: 0x48200 */
extern _near struct { uint8 tx[0x100]; void *fn; } ldr_48300; /* 0110C6: 0x48300 */
extern _near uint8 b_49803;                             /* 0110C6: 0x49803 */
extern _near uint8 b_49815;                             /* 0110C6: 0x49815 */
extern uint16 * volatile p_F600;                        /* 0110C6: 0xF600 */
extern uint16 w_F604;                                   /* 0110C6: 0xF604 */
extern uint16 *p_F606;                                  /* 0110C6: 0xF606 */
extern uint16 w_F60A;                                   /* 0110C6: 0xF60A */
extern _near uint16 * volatile p_49800_tgl;             /* 0110C6: 0x49800 */
extern _near uint16 w_49804_tgl;                        /* 0110C6: 0x49804 */
extern _near uint16 *p_49806_tgl;                       /* 0110C6: 0x49806 */
extern _near uint16 w_4980A_tgl;                        /* 0110C6: 0x4980A */
extern void n_0E234(uint16);                            /* 0110C6: 0x0E234 */
extern uint16 n_083B0(void *, uint16);                  /* 0110C6: 0x083B0 */

void ldr_cc1_toggle_09ADC(void) /* 0110C6: 0x09ADC */
{
    CC1IC_FF7A_6 = 0;
#if SW_GEN >= 0x0110C6
    n_0E234(b_49803);
    *p_F600 ^= w_F604;
    *p_F606 ^= w_F60A;
    v_D000 = CC24B_FE70;
    T01CON_FF50_6 = 0;
#else
    n_0E234(b_49815);
    *p_49800_tgl ^= w_49804_tgl;
    *p_49806_tgl ^= w_4980A_tgl;
    v_D000 = CC24B_FE70;
#endif
}

typedef struct {
    uint8 cmd;
    uint8 sub;
    void *src;
    uint16 len;
    uint16 cksum;
} ldr_cmd_t;

void ldr_cmd_dispatch_082CA(void) /* 0110C6: 0x082CA */
{
    uint8 sub;
    uint8 cmd;
    uint16 found;
    ldr_cmd_t *ent;

    cmd = ldr_rx_buf[2];
    if (cmd == 0) {
        ldr_48300.tx[2] = 0xFF;
        return;
    }
    sub = 0;
    do {
        found = 0;
        if (cmd == boot_fca3[2] && sub == boot_fca3[3])
            found = 1;
        ent = (ldr_cmd_t *)0xB800;
        while (found == 0 && ent->cmd != 0) {
            if (ent->cmd == cmd && ent->sub == sub)
                found = 2;
            else
                ent++;
        }
        if (sub == 0 || found != 0) {
            if (ldr_48300.fn != (void *)0)
                ((void (*)(void))ldr_48300.fn)();
            ldr_48300.fn = (void *)0;
        }
        if (sub == 0 && found == 0)
            ldr_48300.tx[2] = 0xFF;
        if (found == 2) {
            { uint8 *d = (uint8 *)0xE000; uint8 *s = ent->src; uint16 n = ent->len; while (n--) *d++ = *s++; }
            boot_fca3[2] = cmd;
            boot_fca3[3] = sub;
            if (ent->cksum != n_083B0((void *)0xE000, ent->len >> 1)) {
                ldr_48300.tx[2] = 0xB6;
                found = 0;
                boot_fca3[3] = 0;
                boot_fca3[2] = 0;
            }
        }
        if (found != 0) {
            _srvwdt();
            ((void (*)(void))0xE000)();
            sub++;
        }
    } while (found != 0);
}
