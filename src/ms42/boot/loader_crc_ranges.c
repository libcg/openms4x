/* loader_crc_ranges.c - MS42 boot loader CRC-16 over flash/RAM ranges (095D0). */
#include "ms42.h"
#include "boot.h"

extern _near uint16 w_49800;                            /* 0110C6: 0x49800 */
#if SW_GEN >= 0x0110AB
extern const uint16 crc_tbl_E172[];                     /* 0110C6: 0xE172 */
#else
extern const struct { uint16 pad; uint16 tbl[1]; } crc_tbl_E170; /* 0110C6: 0xE170 */
#define crc_tbl_E172 crc_tbl_E170.tbl
#endif

uint16 ldr_crc16_ranges(huge_uint16 *desc, uint16 crc) /* 0110C6: 0x095D0 */
{
    sint16 count;
    huge_uint8 *cur;
    huge_uint8 *end;

    w_49800 = desc[0];
    desc++;
    count = *desc;
    desc++;
    do {
        cur = _mkhp(desc[0], (desc[1] & 7) | 8);
        desc += 2;
        end = _mkhp(desc[0], (desc[1] & 7) | 8);
        desc += 2;
        do {
            _srvwdt();
            crc = crc_tbl_E172[(uint8)(*cur ^ (uint8)crc)] ^ (crc >> 8);
            cur++;
        } while (cur <= end);
    } while (count-- > 1);
    return crc - w_49800;
}
