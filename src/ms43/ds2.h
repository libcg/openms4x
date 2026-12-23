/* ds2.h - BMW DS2 diagnostic telegrams as the diagnostic service handlers build them.
 * A reply is assembled in DS2_REPLY (the byte buffer at i_F74D): address, telegram length, status,
 * data bytes, then the XOR checksum (xor_checksum_store reads the buffer as a byte array i_F74D[]).
 * The length counts every byte of the telegram, address and checksum included. */
#ifndef DS2_H
#define DS2_H
/* reply status byte (i_F74F) */
#define DS2_ACK         0xA0    /* command accepted */
#define DS2_BUSY        0xA1    /* not now, retry */
#define DS2_REJECTED    0xA2    /* command rejected */
#define DS2_PARAM_ERR   0xB0    /* parameter error */
#define DS2_NAK         0xFF    /* command not acknowledged */
/* the reply telegram (DS2_REPLY.data[] is followed by the XOR checksum, see xor_checksum_store) */
#define DS2_TEL_MAX     0x80    /* longest telegram the handlers build (diagsts_a: length < 0x80) */
#define DS2_DATA_MAX    (DS2_TEL_MAX - 3)
struct ds2_tel {
    uint8 addr;                 /* i_F74D: address byte */
    uint8 len;                  /* i_F74E: telegram length, DS2_LEN(n) */
    uint8 status;               /* i_F74F: DS2_ACK ... */
    uint8 data[DS2_DATA_MAX];   /* i_F750...: data bytes */
};
extern struct ds2_tel ds2_F74D;
#define DS2_REPLY       ds2_F74D
/* control requests (ds2_actuator_control): result in DS2_REPLY.data[0] */
#define DS2CTL_DONE     0       /* request carried out */
#define DS2CTL_REFUSED  1       /* preconditions not met (engine state, another test running) */
#define DS2CTL_RANGE    2       /* argument out of range */
/* on/off argument of the switch-type control requests (ds2_rx_arg1) */
#define DS2_ARG_OFF     0x00
#define DS2_ARG_ON      0xFF
/* telegram length for n data bytes after the status byte */
#define DS2_LEN(n)      ((n) + 4)
#endif
