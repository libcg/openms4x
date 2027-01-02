/* serial.c - MS42 boot sector: DS2 serial link on ASC0 (reply framing, TX, reset, baud rate). */
#include "ms42.h"
#include "boot.h"

/* Dispatch a completed DS2 request and schedule its reply. */
_far void ds2_request_done(void) /* 0110C6: 0x02AAE */
{
    if (ds2_rx_done && ds2_rx_timer >= 0x1E) {
        S0EIE = 0;
        S0RIE = 0;
        S0REN = 0;
        if (!ds2_svc_pending)
            ds2_cmd = ds2_request.status;
        ds2_reply_due = 1;
        ds2_dispatch();
        if (ds2_reply_due) {
            ds2_reply_start();
            ds2_rx_done = 0;
        }
        if (!ds2_svc_pending)
            ds2_idle_ticks = 1;
    } else if (!ds2_svc_pending) {
        ds2_idle_ticks = 1;
    } else {
        ds2_dispatch();
    }
    if (ds2_idle_ticks >= 0x31)
        ds2_idle_ticks = 0x31;
    ds2_idle_limit = ds2_idle_ticks;
}

/* Checksum the reply telegram and start transmitting on ASC0. */
_far void ds2_reply_start(void) /* 0110C6: 0x02BA8 */
{
    S0EIE = 0;
    S0RIE = 0;
    S0REN = 0;
    DS2_REPLY.addr = DS2_ADDR_ECU;
    ds2_reply_checksum();
    ds2_reply_due = 0;
    S0STP = 1;
    ds2_link_count = DS2_REPLY.len;
    ds2_tx_ptr = &DS2_REPLY.addr;
    S0TIR = 1;
    ds2_tx_active = 1;
}

/* Transmit the next reply byte when ASC0 TX interrupt is pending. */
_far void asc0_transmit(void) /* 0110C6: 0x02BD4 */
{
    if (S0TIR) {
        S0TIR = 0;
        if (ds2_link_count != 0) {
            S0TBUF = *ds2_tx_ptr;
            ds2_tx_ptr++;
            ds2_link_count--;
        } else {
            asc0_reset();
        }
    }
}

/* Service 0x91: switch ASC0 to a requested baud rate from the boot table. */
_far void ds2_svc_baud_rate(void) /* 0110C6: 0x02BFE */
{
    uint8 i;
    boot_reply_param_err();
    if (!ds2_baud_switched) {
        for (i = 0; i < BAUD_RATES; i++) {
            if (boot_baud_rates[i * 3] == ds2_request.data[0] && boot_baud_rates[i * 3 + 1] == ds2_request.data[1] &&
                boot_baud_rates[i * 3 + 2] == ds2_request.data[2]) {
                if (ds2_request.data[3] <= 0x0A) {
                    if (ds2_request.data[3] < 0x19)
                        ds2_baud_mode = 1;
                    else
                        ds2_baud_mode = 2;
                    boot_reply_ack();
                    ds2_baud_switched = 1;
                    ds2_baud_next = boot_baud_reload[i];
                    ds2_reply_due = 1;
                    ds2_svc_pending = 1;
                    ds2_reply_delay = 1;
                }
                return;
            }
        }
    } else {
        ds2_baud_switched = 0;
        S0BG = ds2_baud_next;
        ds2_reply_due = 0;
        ds2_svc_pending = 0;
        ds2_reply_delay = 1;
    }
}

/* Clear ASC0 error flags, drain the receive buffer, and reset DS2 link state. */
_far void asc0_reset(void) /* 0110C6: 0x02CB2 */
{
    _bfld(S0CON, 0x0700, 0x0000);
    _bfld(S0CON, 0x0018, 0x0010);
    (void)S0RBUF;
    (void)S0RBUF;
    S0RIE = 0;
    S0EIE = 0;
    S0TIE = 0;
    S0EIR = 0;
    S0RIR = 0;
    S0EIR = 0;
    S0TIR = 0;
    ds2_rx_done = 0;
    ds2_reply_due = 0;
    ds2_tx_active = 0;
    ds2_rx_active = 0;
    ds2_rx_flag7 = 0;
}

/* Append the XOR checksum byte to DS2_REPLY. */
_far void ds2_reply_checksum(void) /* 0110C6: 0x02D0E */
{
    uint8 n, cks;
    uint8 *p;
    cks = 0;
    p = &DS2_REPLY.addr;
    n = DS2_REPLY.len;
    n -= 1;
    while (n != 0) {
        cks ^= *p++;
        n -= 1;
    }
    *p = cks;
}

/* Reply accepted with one zero data byte. */
_far void ds2_reply_zero(void) /* 0110C6: 0x02D32 */
{
    DS2_REPLY.len = DS2_LEN(1);
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = 0;
}

/* Reply accepted with the 4-byte ECU report word. */
_far void ds2_reply_word(void) /* 0110C6: 0x02D46 */
{
    DS2_REPLY.len = DS2_LEN(4);
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = ecu_report_word[0];
    DS2_REPLY.data[1] = ecu_report_word[1];
    DS2_REPLY.data[2] = ecu_report_word[2];
    DS2_REPLY.data[3] = ecu_report_word[3];
}

extern uint8 *ds2_rx_ptr;               /* 0110C6: 0xF8A4 */
extern uint8 ds2_link_cks;              /* 0110C6: 0xF89F */

/* Receive interrupt request: collect the request telegram (address byte 0x12, then its length). */
_far void asc0_receive(void) /* 0110C6: 0x02B16 */
{
    uint8 c;
    if (S0RIR) {
        S0RIR = 0;
        c = S0RBUF;
        if (!ds2_rx_done) {
            if (ds2_rx_timer <= 0x14) {
                if (ds2_rx_active) {
                    {
                        uint8 *p = ds2_rx_ptr;
                        *p = c;
                        p++;
                        ds2_rx_ptr = p;
                    }
                    ds2_link_cks ^= c;
                    ds2_link_count++;
                    if (ds2_link_count == ds2_request.len) {
                        if (ds2_link_cks == 0)
                            ds2_rx_done = 1;
                        else
                            asc0_reset();
                    }
                }
            } else if (ds2_rx_timer >= 0x1E) {
                if (c == DS2_ADDR_ECU) {
                    ds2_rx_active = 1;
                    {
                        uint8 *p = &ds2_request.addr;
                        ds2_rx_ptr = p;
                        *p = c;
                        p++;
                        ds2_rx_ptr = p;
                    }
                    ds2_link_cks = c;
                    ds2_link_count = 1;
                } else {
                    asc0_reset();
                }
            } else {
                asc0_reset();
            }
        } else {
            asc0_reset();
        }
        ds2_rx_timer = 0;
    }
}

extern uint16 boot_rx_index;            /* 0110C6: 0xFC82 */
/* The boot receive ring stays at 0xFC84 in all four versions. The program
 * variable at 0xFC84 in 0110C6 moves to 0xFC7A in 0110AB and 0110AD, so
 * those versions declare the ring at 0xFC8E, which their map carries to
 * 0xFC84. */
#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
extern uint8 boot_rx_ring[];             /* 0110C6: 0xFC84 */
#else
extern uint8 boot_rx_ring_ab[];          /* 0110C6: 0xFC8E */
#define boot_rx_ring boot_rx_ring_ab
#endif
extern uint16 n_080EC(void);             /* 0110C6: 0x080EC */

/* Wait for a received boot byte and take it from the 32-byte ring. */
uint8 n_08102(void) /* 0110C6: 0x08102 */
{
    uint16 i;
    while (!(n_080EC() & 1))
        ;
    i = boot_rx_index;
    boot_rx_index = (1 + i) & 0x001F;
    return boot_rx_ring[i];
}

/* Send a boot frame byte by byte, reading one byte back after each. */
void n_08122(uint8 *p, sint16 n) /* 0110C6: 0x08122 */
{
    uint8 *q;
    q = p;
    while (n-- >= 1) {
        S0TBUF_FEB0 = *q++;
        n_08102();
    }
}

/* XOR checksum of n words. */
uint16 n_083B0(uint16 *p, sint16 n) /* 0110C6: 0x083B0 */
{
    uint16 s;
    s = 0;
    while (--n >= 0)
        s ^= *p++;
    return s;
}

/* XOR checksum of n bytes. */
uint16 n_0839E(uint8 *p, sint16 n) /* 0110C6: 0x0839E */
{
    uint16 s;
    s = 0;
    while (--n >= 0)
        s ^= *p++;
    return s;
}

extern volatile uint16 S0CON_FFB0, S0BG_FEB4, S0TIC_FF6C, S0EIC_FF70, S0RIC_FF6E;

/* Set up ASC0 for one boot baud rate. */
void f_75BE6(void) /* 0110C6: 0x75BE6 */
{
    S0BG_FEB4 = 0x002F;
    S0CON_FFB0 = 0x80D1;
    S0TIC_FF6C = 0x003A;
    S0EIC_FF70 = 0x0056;
    S0RIC_FF6E = 0x004E;
}

/* Set up ASC0 for the other boot baud rate. */
void f_75BA8(void) /* 0110C6: 0x75BA8 */
{
    S0BG_FEB4 = 0x0033;
    S0CON_FFB0 = 0x80F7;
    S0TIC_FF6C = 0x003A;
    S0EIC_FF70 = 0x0056;
    S0RIC_FF6E = 0x004E;
}
