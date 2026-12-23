/* boot_start.c - boot sector: the choice made after the reset tests, start the program or stay in the boot loop */
#include "ms43.h"
#include "boot.h"

extern _far void boot_asc0_init(void);          /* 430069: 0x00400 */
extern _far void diag_session_start(void);      /* 430069: 0x013D8 */
extern _near void boot_main(void);              /* 430069: 0x01EB8 */
extern volatile bit b_FF10_11;
#define IEN         b_FF10_11                   /* PSW: global interrupt enable */
#define PROG_MASK_BOOT  0xFE00                  /* compatibility masks boot_select passes (names inferred) */
#define PROG_MASK_PROG  0xFC00

/* start the program when its end marker, the calibration's end marker and the identifications fit; otherwise
 * open the DS2 link and run the boot loop */
_near void boot_select(void) /* 430069: 0x02CC4; name inferred */
{
    if (boot_prog_marker_state() == MARK_OK && boot_cal_marker_state() == MARK_OK &&
        boot_compat_check(PROG_MASK_BOOT, PROG_MASK_PROG) == COMPAT_OK) {
        prog_header.start();
    } else {
        boot_prog_enabled = 1;
        IEN = 0;
        boot_asc0_init();
        diag_session_start();
        boot_main();
    }
}
