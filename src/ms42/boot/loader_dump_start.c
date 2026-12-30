#include "ms42.h"
#include "boot.h"

extern volatile uint16 T1_FE52, CC1_FE82, CCM0_FF52, CC1IC_FF7A;
extern _near uint8 ldr_rx_buf[];                        /* 0110C6: 0x48200 */
extern _near uint8 ldr_tx_status;                       /* 0110C6: 0x48302 */
extern _near struct { uint8 pad[0x100]; void *p; } ldr_48300; /* 0110C6: 0x48300 */
extern _near uint32 *p_49800;                           /* 0110C6: 0x49800 */
extern _near void *p_49802;                             /* 0110C6: 0x49802 */
extern _near uint32 *p_49804;                           /* 0110C6: 0x49804 */
extern _near uint8 arr_49806[];                         /* 0110C6: 0x49806 */
extern uint16 ldr_dump_valid;                           /* 0110C6: 0xF600 */
extern uint16 ldr_dump_count;                           /* 0110C6: 0xF602 */
extern uint32 ldr_dump_list[];                          /* 0110C6: 0xF604 */
extern void n_0E0D2(void);                              /* 0110C6: 0x0E0D2 */
extern void n_0E0AA(void);                              /* 0110C6: 0x0E0AA */

void ldr_diag_dump_start_08FD4(void) /* 0110C6: 0x08FD4 */
{
    uint16 last;
    uint16 first;
    uint16 *vec;

    if (ldr_rx_buf[0] != 5) {
        ldr_tx_status = 0xB3;
        return;
    }
    if (ldr_dump_valid != 0x55AA) {
        ldr_tx_status = 0x90;
        return;
    }
    first = ldr_rx_buf[3] - 1;
    last = ldr_rx_buf[4] - 1;
    if (last >= ldr_dump_count || first > last) {
        ldr_tx_status = 0xB0;
        return;
    }
    p_49800 = &ldr_dump_list[first];
    p_49804 = &ldr_dump_list[last];
    p_49802 = (void *)0;
    memset(arr_49806, 0, 0x0080);
    vec = (uint16 *)0x0044;
    vec[0] = 0x00FA;
    vec[1] = (uint16)n_0E0D2;
    CC1_FE82 = T1_FE52 + 2;
    _bfld(CCM0_FF52, 0x00F0, 0x00C0);
    CC1IC_FF7A = 0x0049;
    ldr_48300.p = (void *)n_0E0AA;
}
