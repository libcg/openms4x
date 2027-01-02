/* loader_restore.c - MS42 boot loader pin-restore and diag read routines. */
#include "ms42.h"
#include "boot.h"

extern bit CC1IC_FF7A_6;
extern volatile uint8 v_D000, CC24B_FE70;
extern _near uint16 *p_49800;                           /* 0110C6: 0x49800 */
extern _near uint16 *p_49802;                           /* 0110C6: 0x49802 */
extern _near uint16 w_49806;                            /* 0110C6: 0x49806 */
extern _near uint16 w_49808;                            /* 0110C6: 0x49808 */

void ldr_cc1_restore(void) /* 0110C6: 0x085AC */
{
    CC1IC_FF7A_6 = 0;
    *p_49800 = w_49808;
    *p_49802 = w_49806;
    v_D000 = CC24B_FE70;
}
