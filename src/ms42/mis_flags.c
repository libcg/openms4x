/* mis_flags.c - MS42 misfire cylinder mask clearing. */
#include "ms42.h"

extern uint8 v_CA38, v_CA44, v_CA50, v_CA5C, v_CA68, v_CA74;
extern uint8 obd_mis_cyl_mask[6];       /* 0110C6: 0xC21D */
extern const uint16 c_52148, c_5214A, c_5214C, c_5214E, c_52150, c_52152;

#define MIS_CLR(st, m, cyl) \
    if ((st & 4) == 0) { \
        for (i = 0; i < 6; i++) \
            *(obd_mis_cyl_mask + i) &= ~m; \
        cyl = 0; \
    }

/* Clear misfire cylinder masks for fault records whose tested bit is clear. */
void f_3C62E(void) /* 0110C6: 0x3C62E */
{
    uint8 i;
    MIS_CLR(v_CA38, c_52148, obd_mis_cyl_mask[0])
    MIS_CLR(v_CA44, c_5214A, obd_mis_cyl_mask[1])
    MIS_CLR(v_CA50, c_5214C, obd_mis_cyl_mask[2])
    MIS_CLR(v_CA5C, c_5214E, obd_mis_cyl_mask[3])
    MIS_CLR(v_CA68, c_52150, obd_mis_cyl_mask[4])
    MIS_CLR(v_CA74, c_52152, obd_mis_cyl_mask[5])
}
