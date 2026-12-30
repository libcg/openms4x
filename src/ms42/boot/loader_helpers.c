/* loader_helpers.c - MS42 boot loader IRAM-relocated RAM test helper. */
#include "ms42.h"
#include "boot.h"

extern volatile uint16 CP_FE10;
extern volatile bit PSW_FF10_11;

struct ldr_ram_range {
    uint16 start;
    uint16 end;
};

struct cp_bank {
    uint8 b[0x20];
};

void ldr_ram_test_096CE(struct ldr_ram_range *arg, uint16 *out) /* 0110C6: 0x096CE */
{
    uint16 p;
    uint16 fn;

    *out = 0;
    fn = 0xE146;
    p = arg->start;
    do {
        PSW_FF10_11 = 0;
        _srvwdt();
        if (p == CP_FE10) {
            *(struct cp_bank *)0xFA00 = *(struct cp_bank *)CP_FE10;
            CP_FE10 = 0xFA00;
            _nop();
        }
        if (p == fn)
            fn = 0xE0CE;
        ((void (*)(uint16, uint16, uint16 *))fn)(p, arg->start, out);
        PSW_FF10_11 = 1;
        p += 2;
    } while (p < arg->end && *out == 0);
    CP_FE10 = 0xFC00;
    _nop();
}
