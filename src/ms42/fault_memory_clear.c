#include "ms42.h"

/* Bank B catalyst/lambda diagnostic state clear (counterpart of MS43 fmem_bank_b_state_clear). */
extern uint16 w_E26C, w_E362, w_E364, w_E366, w_E36C, w_E36E, w_E37A, w_E37C, w_E37E, w_E380, w_E382, w_E384, w_E386, w_E388, w_E38A, w_E38C, w_E38E, w_E390, w_E392, w_E394, w_E396, w_E398, w_E3A8, w_E3D0, w_E3D2, w_E3D4, w_E3D6, w_E3D8, w_E3DA, w_E3DC, w_E3DE, w_E44C, w_E44E, w_E450, w_E456, w_E458, w_E464, w_E466, w_E468, w_E46A, w_E46C, w_E46E, w_E470, w_E472, w_E474, w_E476, w_E478, w_E47A, w_E47C, w_E47E, w_E480, w_E482, w_E492, w_E4BA, w_E4BC, w_E4BE, w_E4C0, w_E4C2, w_E4C4, w_E4C6, w_E4C8, w_FD4E;
extern uint8 v_C1E7, v_E3E8, v_E3EA, v_E3FD, v_E401, v_E402, v_E4D2, v_E4D4, v_E4E7, v_E4EB, v_E4EC;
#if SW_GEN < 0x0110C6
extern uint8 v_EA02, v_E4BB;
#if SW_GEN < 0x0110AB
extern uint8 v_EA01, v_E325;
#endif
#endif
extern bit b_FD4E_0, b_FD4E_1;

void f_14F52(void) /* 0110C6: 0x14F52 */
{
    w_E26C = 0;
    v_E3FD = 0;
    v_E401 = 0;
    v_E402 = 0;
    w_E362 = 0;
    w_E364 = 0;
    w_E366 = 0;
    w_E36C = 0;
    w_E36E = 0;
    w_E37A = 0;
    w_E37C = 0;
    w_E37E = 0;
    w_E380 = 0;
    w_E386 = 0;
    w_E388 = 0;
    w_E396 = 0;
    w_E398 = 0;
    w_E392 = 0;
    w_E394 = 0;
    w_E3A8 = 0;
    w_E3DA = 0;
    w_E3D0 = 0;
    w_E3D2 = 0;
    w_E3D6 = 0;
    w_E3D8 = 0;
#if SW_GEN < 0x0110C6
#if SW_GEN >= 0x0110AB
    v_EA02 = 0;
#else
    v_EA01 = 0;
#endif
#endif
    v_E3E8 = 0;
    v_E3EA = 0;
    w_E3DC = 0;
    w_E3D4 = 0;
    w_E3DE = 0;
    w_E382 = 0;
    w_E384 = 0;
    w_E38A = 0;
    w_E38C = 0;
    w_E38E = 0;
    w_E390 = 0;
    v_E4E7 = 0;
    v_E4EB = 0;
    v_E4EC = 0;
    w_E44C = 0;
    w_E44E = 0;
    w_E450 = 0;
    w_E456 = 0;
    w_E458 = 0;
    w_E464 = 0;
    w_E466 = 0;
    w_E468 = 0;
    w_E46A = 0;
    w_E470 = 0;
    w_E472 = 0;
    w_E480 = 0;
    w_E482 = 0;
    w_E47C = 0;
    w_E47E = 0;
    w_E492 = 0;
    w_E4C4 = 0;
    w_E4BA = 0;
    w_E4BC = 0;
    w_E4C0 = 0;
    w_E4C2 = 0;
    v_E4D2 = 0;
    v_E4D4 = 0;
#if SW_GEN < 0x0110C6
#if SW_GEN >= 0x0110AB
    v_E4BB = 0;
#else
    v_E325 = 0;
#endif
#endif
    w_E4C6 = 0;
    w_E4BE = 0;
    w_E4C8 = 0;
    w_E46C = 0;
    w_E46E = 0;
    w_E474 = 0;
    w_E476 = 0;
    w_E478 = 0;
    w_E47A = 0;
    w_FD4E = v_C1E7;
    b_FD4E_0 = 0;
    b_FD4E_1 = 0;
    v_C1E7 = LO_BYTE(w_FD4E);
}
