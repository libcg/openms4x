/* serial.c - boot sector: the DS2 link on ASC0 (request reception, reply transmission, link reset,
 * the baud rate service) and the diagnostic session timer */
#include "ms43.h"
#include "boot.h"


extern _far void ds2_dispatch(void);        /* 430069: 0x01060 */
extern _far void boot_reply_param_err(void); /* 430069: 0x00434 */
extern _far void boot_reply_ack(void);       /* 430069: 0x00450 */
_far void ds2_reply_start(void);
_far void asc0_reset(void);
_far void ds2_reply_checksum(void);

/* a complete request arrived: dispatch it and schedule the reply */
_far void ds2_request_done(void) /* 430069: 0x01104; name inferred */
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

/* receive interrupt request: collect the request telegram (address byte DS2_ADDR_ECU, then its length) */
_far void asc0_receive(void) /* 430069: 0x0116C; name inferred */
{
    uint8 c;
    if (S0RIR) {
        S0RIR = 0;
        c = S0RBUF;
        if (!ds2_rx_done) {
            if (ds2_rx_timer <= 0x14) {
            if (ds2_rx_active) {
                *ds2_rx_ptr = c;
                ds2_rx_ptr++;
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
                ds2_rx_ptr = &ds2_request.addr;
                *ds2_rx_ptr = c;
                ds2_rx_ptr++;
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

/* checksum the reply and start sending it */
_far void ds2_reply_start(void) /* 430069: 0x011FA; name inferred */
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

/* transmit interrupt request: send the next reply byte */
_far void asc0_transmit(void) /* 430069: 0x01226; name inferred */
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

/* ASC0: clear the error flags, drain the receive buffer and reset the link state */
_far void asc0_reset(void) /* 430069: 0x01304; name inferred */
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

/* XOR checksum over the reply telegram, stored after its last byte */
_far void ds2_reply_checksum(void) /* 430069: 0x01360; name inferred */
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

/* reply: accepted, one zero data byte */
_far void ds2_reply_zero(void) /* 430069: 0x01384; name inferred */
{
    DS2_REPLY.len = DS2_LEN(1);
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = 0;
}

/* reply: accepted, the four ecu_report_word bytes */
_far void ds2_reply_word(void) /* 430069: 0x01398; name inferred */
{
    DS2_REPLY.len = DS2_LEN(4);
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = ecu_report_word[0];
    DS2_REPLY.data[1] = ecu_report_word[1];
    DS2_REPLY.data[2] = ecu_report_word[2];
    DS2_REPLY.data[3] = ecu_report_word[3];
}

_far void diag_session_start(void) /* 430069: 0x013D8; name inferred */
{
    diag_session = SESSION_STARTED;
    diag_mode = DIAG_MODE_DEFAULT;
    diag_session_timer = SESSION_TIMEOUT;
}

/* session timeout, called every 200 main-loop ticks */
_far void diag_session_tick(void) /* 430069: 0x013EC; name inferred */
{
    if (diag_session & SESSION_STARTED) {
        diag_session = SESSION_RUNNING;
        diag_session_timer = SESSION_TIMEOUT;
    }
    if (diag_session_timer != 0) {
        diag_session_timer--;
        if (diag_session_timer == 0)
            diag_session = SESSION_TIMED_OUT;
    }
}

/* service 0x91: switch the link to another baud rate.  The request names the rate (24 bits, high byte
 * first) and a rate class; the reply goes out at the old rate, the next call switches S0BG and the call
 * after that returns to the default (name inferred) */
_far void ds2_svc_baud_rate(void) /* 430069: 0x01250; name inferred */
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

/* put a 24-bit address into the reply data at off, high byte first */
_far void ds2_reply_addr24(uint32 addr, uint8 off) /* 430069: 0x0132E; name inferred */
{
    reply_addr = addr;
    DS2_REPLY.data[off] = BYTE(reply_addr, 2);
    DS2_REPLY.data[off + 1] = BYTE(reply_addr, 1);
    DS2_REPLY.data[off + 2] = BYTE(reply_addr, 0);
}
