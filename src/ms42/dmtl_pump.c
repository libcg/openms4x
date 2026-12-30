#include "ms42.h"

extern bit b_FD76_14;
extern bit b_FD7C_0, b_FD7C_1, b_FD7C_2, b_FD7C_3, b_FD7C_4, b_FD7C_8;
extern bit b_FDA0_15;
extern bit b_FDA6_10;
extern bit b_FDA8_10;

extern uint8  v_C1FD, v_C1FE;
extern uint16 w_CF5C, w_CF5E, w_CF64, w_CF66, w_CF68, w_CF6A;
extern volatile uint16 w_CF60;
extern uint16 w_CF74, w_CF7C;
extern uint16 w_E064, w_F972, w_FA38;

extern const uint16 c_48700, c_48736, c_48756;

extern uint16 f_60220(uint16 a, uint16 b);

#if SW_GEN >= 0x0110C6
#define DMTL_CNT_1 w_CF64
#define DMTL_CNT_2 w_CF66
#define DMTL_CNT_3 w_CF68
#define DMTL_CNT_4 w_CF6A
#else
#define DMTL_CNT_1 w_CF66
#define DMTL_CNT_2 w_CF64
#define DMTL_CNT_3 w_CF6A
#define DMTL_CNT_4 w_CF68
#endif

void f_17BEC(void) /* 0110C6: 0x17BEC */
{
    if (!b_FD7C_0) {
        b_FDA8_10 = 0;
        if (!b_FD76_14)
            b_FDA6_10 = 0;
        w_CF74 = 0;
        b_FD7C_1 = b_FDA0_15;
        b_FD7C_2 = 1;
        b_FD7C_3 = 0;
        b_FD7C_4 = 0;
        if (!b_FDA0_15)
            w_CF5C++;
        return;
    }

    if (w_CF74 < w_CF5E) {
        w_CF74++;
        if (b_FDA0_15 && !b_FD7C_1) {
            w_CF60 = w_CF74;
            if (w_CF74 > c_48736)
                v_C1FE = (uint8)(c_48736 / 10U);
            else
                v_C1FE = (uint8)(w_CF74 / 10U);
            w_CF74 = 0;
            DMTL_CNT_1++;
        }
    } else if (w_CF5E < 0xFFFFU) {
        if (v_C1FD != 0x18 || b_FDA0_15)
            w_CF74 = 0;
    } else {
        w_CF74 = 0xFFFFU;
    }

    b_FD7C_1 = b_FDA0_15;
    if (w_CF74 < c_48756) {
        if (f_60220(w_FA38, w_E064) < c_48700) {
            b_FD7C_2 = 0;
            b_FD7C_8 = 1;
            #if SW_GEN >= 0x0110C6
            if (b_FDA0_15 && (v_C1FD == 0x30 || v_C1FD == 0x32))
#else
            if (b_FDA0_15 && v_C1FD == 0x30)
#endif
                b_FD7C_4 = 1;
        }
        b_FDA8_10 = 1;
        if (!b_FD76_14)
            b_FDA6_10 = 1;
        if (!b_FD7C_3) {
            w_CF7C = w_F972;
            b_FD7C_3 = 1;
        }
    } else {
        if (w_CF74 == c_48756) {
            DMTL_CNT_2++;
            b_FD7C_3 = 0;
            if (!b_FDA0_15 && !b_FD7C_4)
                DMTL_CNT_3++;
            if (!b_FD7C_2) {
                DMTL_CNT_4++;
                b_FD7C_4 = 0;
            }
        }
        b_FD7C_2 = 1;
        b_FDA8_10 = 0;
        if (!b_FD76_14)
            b_FDA6_10 = 0;
    }
}
