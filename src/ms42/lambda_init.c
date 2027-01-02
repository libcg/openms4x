/*
 * lambda_init.c - MS42 dual-bank lambda controller initializer (f_3006E)
 */
#include "ms42.h"

extern uint16 w_FD4C, w_FD4E;
extern bit b_FD4C_10, b_FD0A_9, b_FD0A_11, b_FD0A_12, b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD22_6, b_FD22_7, b_FD42_3;

extern uint16 w_E1D8, w_E20A, w_E20C, w_E20E, w_E210, w_E514;
extern uint16 w_E33A, w_E33C, w_E33E, w_E340, w_E342, w_E344, w_E346, w_E348;
extern uint16 w_E34E, w_E350, w_E352, w_E354, w_E356, w_E358;
extern uint16 w_E3A4, w_E3A6, w_E3AC, w_E3E0, w_E3E2, w_E410, w_E412;
extern uint8  v_E3F7, v_E3F8, v_E3F9, v_E401, v_E40B, v_E414, v_E416;

extern uint16 w_E424, w_E426, w_E428, w_E42A, w_E42C, w_E42E, w_E430, w_E432;
extern uint16 w_E438, w_E43A, w_E43C, w_E43E, w_E440, w_E442;
extern uint16 w_E48E, w_E490, w_E496, w_E4CA, w_E4CC, w_E4FA, w_E4FC;
extern uint8  v_E4E1, v_E4E2, v_E4E3, v_E4EB, v_E4F5, v_E4FE, v_E500;

extern const uint16 c_48668, c_4866A;
#if SW_GEN < 0x0110AB
extern uint8  v25_E275, v25_E276, v25_E347, v25_E348;
#endif

extern void f_327C2(void *bank);                            /* 0110C6: 0x327C2 */

/* Initialize bank-1 and bank-2 lambda controller state blocks and reset
 * closed-loop/adaptation flags. */
void f_3006E(void) /* 0110C6: 0x3006E */
{
    w_FD4C &= 0xFFE4;
    b_FD4C_10 = 1;
    b_FD0A_9 = 0;
#if SW_GEN >= 0x0110AB
    b_FD0A_13 = 0;
    b_FD0A_14 = 0;
    b_FD0A_15 = 0;
    b_FD0C_0 = 0;
    b_FD0C_1 = 0;
    b_FD0C_2 = 0;
    b_FD0A_12 = 0;
    b_FD0A_11 = 0;
    w_E1D8 = 0;
    w_E20E = 0;
    w_E210 = 0;
#endif
    w_E20C = 0;
    w_E20A = 0;
    w_FD4E = 0;
    w_E514 = 0x8000;

    w_E33C = 0;
    w_E33E = 0;
    w_E33E |= 0x2000;
    w_E348 = c_48668;
    w_E346 = c_4866A;
    w_E344 = 0x0144;
    v_E3F7 = 0;
    v_E414 = 0;
    v_E3F9 = 0;
    v_E3F8 = 0;
    v_E40B = 0;
    w_E354 = 0x8000;
    w_E340 = 0x8000;
    w_E342 = 0x8000;
    w_E358 = 0x8000;
    w_E356 = 0x8000;
    w_E34E = 0;
    w_E3A4 = 0;
    w_E3A6 = 0;
    w_E3AC = 0;
#if SW_GEN >= 0x0110AB
    w_E412 = 0;
    w_E410 = 0;
#else
    v25_E275 = 0;
    v25_E276 = 0;
#endif
    w_E352 = 0x1000;
    v_E416 = 0;
    v_E401 |= 0x10;
    w_E3E0 = 0;
    w_E3E2 = 0;
#if SW_GEN >= 0x0110AB
    b_FD22_6 = 0;
#endif

    w_E426 = 0;
    w_E428 = 0;
    w_E428 |= 0x2000;
    w_E432 = c_48668;
    w_E430 = c_4866A;
    w_E42E = 0x0144;
    v_E4E1 = 0;
    v_E4FE = 0;
    v_E4E3 = 0;
    v_E4E2 = 0;
    v_E4F5 = 0;
    w_E43E = 0x8000;
    w_E42A = 0x8000;
    w_E42C = 0x8000;
    w_E442 = 0x8000;
    w_E440 = 0x8000;
    w_E438 = 0;
    w_E48E = 0;
    w_E490 = 0;
    w_E496 = 0;
#if SW_GEN >= 0x0110AB
    w_E4FC = 0;
    w_E4FA = 0;
#else
    v25_E347 = 0;
    v25_E348 = 0;
#endif
    w_E43C = 0x1000;
    v_E500 = 0;
    v_E4EB |= 0x10;
    w_E4CA = 0;
    w_E4CC = 0;
#if SW_GEN >= 0x0110AB
    b_FD22_7 = 0;
#endif

    if (!b_FD42_3) {
        w_E350 = 0x8000;
        w_E43A = 0x8000;
    }

    f_327C2(&w_E33A);
    f_327C2(&w_E424);
}

