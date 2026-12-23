/* boot.c - boot sector: serial boot loader, block transfer and the boot-area interrupt handlers */
#include "ms43.h"
#include "ds2.h"
#include "globals.h"
#include "protos.h"

#pragma c166cc isrcall boot_asc0_rx_isr boot_cc13_isr

/* boot-module serial loader, 081B4-08302 (near functions, DPP0=0 / DPP2=2 as loaded by the boot
   interrupt frames). */
#pragma c166cc dpp 0 0

#pragma c166cc dpp 2 2

struct blkent {
    uint8 id;
    uint8 blk;
    uint8 *src;
    uint16 len;
    uint16 sum;
};

uint8 boot_rx_byte(void);

void boot_tx_frame(uint8 *p, sint16 n);

uint8 boot_rx_frame(void);

void boot_run_blocks(void);

extern struct blkent loader_block_table[];   /* boot_tables.c */
extern uint8 x_E000[], i_F700[], i_F74D[];
extern void * i_F800;
extern volatile uint16 T5_FE46, S0TBUF_FEB0, S0BG_FEB4, S0CON_FFB0;
extern volatile uint8 S0RBUF_FEB2;

extern uint16 boot_frame_cks(uint8 *p, sint16 n);
extern uint16 boot_block_sum(uint8 *p, sint16 n);

#pragma c166cc isr FC40
#pragma c166cc isrdpp on
#pragma c166cc isrmd on
void boot_cc13_isr(void) /* 430069: 0x08040; name inferred */
{
    ((void (*)(void))i_F802)();
}

#pragma c166cc isr FC20
#pragma c166cc isrmd off
void boot_asc0_rx_isr(void) /* 430069: 0x08074 */
{
    uint16 i;
    i = i_FCA0;
    i_FCA4[i] = S0RBUF_FEB2;
    i++;
    i &= 0x001F;
    if (i == i_FCA2 || (S0CON_FFB0 & 0x0700)) {
        i_FCC4 = 1;
        S0CON_FFB0 &= 0xF8FF;
        i = i_FCA2;
    }
    i_FCA0 = i;
}

/* boot_poll_irqs: polls the receive and CC13 interrupt requests and runs their handlers directly */
#pragma c166cc isr off
#pragma c166cc isrdpp off
uint16 boot_poll_irqs(void) /* 430069: 0x08180 */
{
    uint16 r;
    if (b_FF6E_7) {
        b_FF6E_7 = 0;
        boot_asc0_rx_isr();
    }
    if (b_FF92_7 && b_FF92_6) {
        b_FF92_7 = 0;
        boot_cc13_isr();
    }
    _nop();
    _srvwdt();
    r = 0;
    if (i_FCA0 != i_FCA2)
        r |= 1;
    return r;
}

void boot_tx_frame(uint8 *p, sint16 n) /* 430069: 0x081D4 */
{
    uint8 *q;
    q = p;
    while (n-- >= 1) {
        S0TBUF_FEB0 = *q++;
        boot_rx_byte();
    }
}

void boot_loader_main(void) /* 430069: 0x081F6 */
{
    uint16 n;
    i_F800 = 0;
    i_FCC5 = 0;
    i_F808 = 0;
    i_F80A = 0;
    i_F600[0] = 3;
    i_F602 = 0x7F;
    boot_run_blocks();
    for (;;) {
        {
            uint8 *p;
            uint8 c;
            uint16 k;
            p = i_F700;
            c = 0;
            k = 0x0100;
            while (k--)
                *p++ = c;
        }
        i_F700[0] = 3;
        i_F701 = 1;
        if ((i_F702 = boot_rx_frame()) == 0xA0)
            boot_run_blocks();
        n = i_F700[0];
        i_F700[n] = boot_frame_cks(i_F700, n);
        boot_tx_frame(i_F700, 1 + n);
    }
}

void boot_run_blocks(void) /* 430069: 0x08302 */
{
    uint16 st;
    struct blkent *e;
    uint8 blk, id;
    id = i_F602;
    blk = 0;
    do {
        st = 1;
        if (!(id != 0 && id == i_FCC5 && blk == i_FCC6)) {
            st = 0;
            e = loader_block_table;
            for (;;) {
                e++;
                if (e->id == 0)
                    break;
                if (e->id == id && e->blk == blk) {
                    st = 2;
                    break;
                }
            }
        }
        if (blk == 0 || st != 0) {
            if (i_F800)
                ((void (*)(void))i_F800)();
            i_F800 = 0;
        }
        if (blk == 0 && st == 0)
            i_F702 = 0xFF;
        if (st == 2) {
            {
                uint8 *d;
                uint8 *s;
                uint16 k;
                d = x_E000;
                s = e->src;
                k = e->len;
                while (k--)
                    *d++ = *s++;
            }
            i_FCC5 = id;
            i_FCC6 = blk;
            if (e->sum != boot_block_sum(x_E000, e->len >> 1)) {
                i_F702 = 0xB6;
                st = 0;
                i_FCC5 = 0;
            }
        }
        if (st != 0) {
            _srvwdt();
            ((void (*)(void))x_E000)();
            blk++;
        }
    } while (st != 0);
}

/* an empty function after boot_loader_main; nothing calls it */
void loader_ret_pad(void) /* 430069: 0x0826C; name inferred */
{
}
