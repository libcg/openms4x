#include "ms42.h"
#include "boot.h"

extern uint8 ram_EF04[0x00FC];                          /* 0110C6: 0xEF04 */
extern uint16 n_0E0B0(uint8 *, uint16);                 /* 0110C6: 0x0E0B0 */

uint16 ldr_ram_test_0A644(void) /* 0110C6: 0x0A644 */
{
    uint16 err;
    uint8 *p;

    memset(ram_EF04, 0x55, 0x00FC);
    p = ram_EF04;
    do {
        err = n_0E0B0(p, 0x00AA);
        if (err == 0)
            err = n_0E0B0(p, 0x00FF);
        if (err == 0)
            err = n_0E0B0(p, 0x0055);
        p++;
        _srvwdt();
    } while (err == 0 && p < &ram_EF04[0x00FC]);
    return err;
}
