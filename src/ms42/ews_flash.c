/*
 * ews_flash.c - MS42 flash triple-copy EWS/ISN loader (f_2951A)
 */
#include "ms42.h"

extern huge_uint16 *hv_03C04;
extern uint16 w_F906, w_F908, w_F90C, w_F968, w_F96A;
extern volatile uint16 w_F90A;

#define B(w, i) (((uint8 *)&(w))[i])

/* Load and majority-vote the 16-bit identification word from the three flash
 * copies at hv_03C04 into the redundant RAM slots w_F906..w_F90C. */
void f_2951A(void) /* 0110C6: 0x2951A */
{
    huge_uint16 *p = hv_03C04;

    if (p[0] == 0xFFFF && p[1] == 0xFFFF && p[2] == 0xFFFF) {
        w_F90C = 0xFFFF;
        w_F90A = 0xFFFF;
        w_F908 = 0xFFFF;
        w_F906 = 0xFFFF;
        return;
    }

    w_F90C = 0x55AA;
    w_F968 = p[1];
    B(w_F968, 1) = ~B(w_F968, 1);
    w_F96A = p[2];
    B(w_F96A, 0) = ~B(w_F96A, 0);

    if ((uint16)~p[0] == w_F968 || (uint16)~p[0] == w_F96A) {
        w_F906 = w_F908 = p[0];
        B(w_F908, 0) = ~B(w_F908, 0);
        ((uint16 *)&w_F90A)[0] = ~w_F908;
    } else if (p[1] == (uint16)~p[2]) {
        w_F908 = p[1];
        ((uint16 *)&w_F90A)[0] = ~w_F908;
        w_F906 = w_F908;
        B(w_F906, 0) = ~B(w_F906, 0);
    } else {
        w_F90C = 0xAA55;
        w_F906 = p[0];
        w_F908 = p[1];
        w_F90A = p[2];
    }
}
