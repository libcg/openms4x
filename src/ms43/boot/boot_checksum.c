/* boot_checksum.c - boot sector: serial boot loader, block transfer and the boot-area interrupt handlers (continued).
   Its own translation unit because it calls boot_frame_cks through a different prototype than boot.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "boot.h"
#include "protos.h"

/* boot_frame_cks / boot_block_sum, byte and word XOR checksums */
uint16 boot_frame_cks(uint8 *p, sint16 n) /* 430069: 0x083C6; name inferred */
{
    uint16 s;
    s = 0;
    while (--n >= 0)
        s ^= *p++;
    return s;
}
