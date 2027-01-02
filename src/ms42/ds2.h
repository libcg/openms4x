/* ds2.h - BMW DS2 diagnostic telegram layout. */
#ifndef MS42_DS2_H
#define MS42_DS2_H

#define DS2_ACK         0xA0
#define DS2_BUSY        0xA1
#define DS2_REJECTED    0xA2
#define DS2_PARAM_ERR   0xB0
#define DS2_NAK         0xFF

#define DS2_TEL_MAX     0x80
#define DS2_DATA_MAX    (DS2_TEL_MAX - 3)
#define DS2_LEN(n)      ((n) + 4)

struct ds2_tel {
    uint8 addr;
    uint8 len;
    uint8 status;
    uint8 data[DS2_DATA_MAX];
};

extern struct ds2_tel ds2_F81E;
#define DS2_REPLY       ds2_F81E

#endif
