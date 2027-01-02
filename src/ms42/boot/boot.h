/* boot.h - MS42 boot-sector peripheral registers, DS2 link state, and RAM. */
#ifndef MS42_BOOT_H
#define MS42_BOOT_H

#include "ds2.h"

/* C167 ASC0 serial channel SFRs */
extern volatile uint16 S0CON_FFB0, S0TBUF_FEB0, S0RBUF_FEB2, S0BG_FEB4;
#define S0CON       S0CON_FFB0
#define S0TBUF      S0TBUF_FEB0
#define S0RBUF      S0RBUF_FEB2
#define S0BG        S0BG_FEB4
#define S0STP       b_FFB0_3
#define S0REN       b_FFB0_4
#define S0TIR       b_FF6C_7
#define S0TIE       b_FF6C_6
#define S0RIR       b_FF6E_7
#define S0RIE       b_FF6E_6
#define S0EIR       b_FF70_7
#define S0EIE       b_FF70_6
extern bit b_FFB0_3, b_FFB0_4, b_FF6C_6, b_FF6C_7, b_FF6E_6, b_FF6E_7, b_FF70_6, b_FF70_7;

/* DS2 boot link flags (0xFD00) */
#define ds2_svc_pending     b_FD00_0
#define ds2_rx_done         b_FD00_1
#define ds2_rx_active       b_FD00_2
#define ds2_reply_due       b_FD00_3
#define ds2_tx_active       b_FD00_6
#define ds2_rx_flag7        b_FD00_7
#define ds2_baud_switched   b_FD00_8
extern bit b_FD00_0, b_FD00_1, b_FD00_2, b_FD00_3, b_FD00_6, b_FD00_7, b_FD00_8;

#define DS2_ADDR_ECU        0x12

#define SESSION_STARTED     1
#define SESSION_RUNNING     2
#define SESSION_TIMED_OUT   4
#define SESSION_TIMEOUT     9
#define BAUD_RATES          6

#define FLASH_ST_CAL_OK         0x0001
#define FLASH_ST_CAL_RUNNING    0x0002
#define FLASH_ST_CAL_REQUEST    0x0004
#define FLASH_ST_CAL_DONE       0x0008
#define FLASH_ST_PROG_OK        0x0020
#define FLASH_ST_PROG_RUNNING   0x0040
#define FLASH_ST_PROG_REQUEST   0x0080
#define FLASH_ST_PROG_DONE      0x0100
#define FLASH_ST_BOOT_OK        0x0400
#define FLASH_ST_BOOT_RUNNING   0x0800
#define FLASH_ST_BOOT_REQUEST   0x1000
#define FLASH_ST_BOOT_DONE      0x2000
#define FLASH_ST_BUSY   (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_REQUEST | FLASH_ST_PROG_RUNNING |                          FLASH_ST_PROG_REQUEST | FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_REQUEST)

/* Boot RAM objects */
extern struct ds2_tel ds2_request;      /* 0110C6: 0xF79E */
extern uint8 ds2_cmd;                   /* 0110C6: 0xF89E */
extern uint8 ds2_link_count;            /* 0110C6: 0xF8A0 */
extern uint8 *ds2_tx_ptr;               /* 0110C6: 0xF8A2 */
extern uint8 ds2_baud_next;             /* 0110C6: 0xF8AD */
extern uint16 ds2_rx_timer;             /* 0110C6: 0xF76C */
extern uint16 ds2_idle_ticks;           /* 0110C6: 0xF76E */
#define ds2_reply_delay ds2_idle_ticks
extern uint16 ds2_idle_limit;           /* 0110C6: 0xF77A */
extern uint32 reply_addr;               /* 0110C6: 0xF798 */
extern uint16 ds2_baud_mode;            /* 0110C6: 0xF79C */
extern uint16 flash_status;             /* 0110C6: 0xF72E */
extern uint8 diag_session;              /* 0110C6: 0xF736 */
extern uint8 flash_job_area;            /* 0110C6: 0xF73A */

/* Boot-sector ROM tables (DPP0 near offset 0x020C/0x0221, far page 0 0x3F5C) */
extern const far_uint8 boot_baud_rates[];  /* 0110C6: 0x0020C */
extern const far_uint8 boot_baud_reload[]; /* 0110C6: 0x00221 */
extern const far_uint8 ecu_report_word[4]; /* 0110C6: 0x03F5C */

/* Boot DS2 handlers */
extern _far void boot_reply_rejected(void);   /* 0110C6: 0x01DF2 */
extern _far void boot_reply_param_err(void);  /* 0110C6: 0x01E02 */
extern _far void boot_reply_nak(void);        /* 0110C6: 0x01E12 */
extern _far void boot_reply_ack(void);        /* 0110C6: 0x01E1E */
extern _far void boot_reply_busy(void);       /* 0110C6: 0x01E2E */
extern _far void ds2_svc_security(void);      /* 0110C6: 0x01E3E */
extern _far void ds2_svc_ident(void);         /* 0110C6: 0x02102 */
extern _far void ds2_svc_boot_ident(void);    /* 0110C6: 0x022A4 */
extern _far void ds2_svc_read_memory(void);   /* 0110C6: 0x02396 */
extern _far void ds2_svc_program(void);       /* 0110C6: 0x02482 */
extern _far void ds2_svc_flash_status(void);  /* 0110C6: 0x02832 */
extern _far void ds2_svc_part_numbers(void);  /* 0110C6: 0x028C4 */
extern _far void ds2_dispatch(void);          /* 0110C6: 0x02A0A */
extern _far void ds2_request_done(void);      /* 0110C6: 0x02AAE */
extern _far void ds2_reply_start(void);       /* 0110C6: 0x02BA8 */
extern _far void asc0_transmit(void);         /* 0110C6: 0x02BD4 */
extern _far void ds2_svc_baud_rate(void);     /* 0110C6: 0x02BFE */
extern _far void asc0_reset(void);            /* 0110C6: 0x02CB2 */
extern _far void ds2_reply_addr24(uint32 addr, uint8 off); /* 0110C6: 0x02CDC */
extern _far void ds2_reply_checksum(void);    /* 0110C6: 0x02D0E */
extern _far void ds2_reply_zero(void);        /* 0110C6: 0x02D32 */
extern _far void ds2_reply_word(void);        /* 0110C6: 0x02D46 */

#endif
