/* mis_init.c - MS42 misfire and knock monitor variable initialization. */
#include "ms42.h"
#include "globals.h"

extern bit b_FD80_2, b_FD7E_10, b_FD7E_11;
extern bit b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10;
extern bit b_FD82_6;

extern uint16 w_E2B4, w_E2B6;
extern uint8 v_C626, v_C628, v_C627, v_C629, v_C62A, v_C62C, v_C62B, v_C62D;
extern uint16 w_E28C, w_E28E, w_E290, w_E2B0, w_E298, w_E29A, w_E29C, w_D032;
extern uint8 v_C225, v_C226, v_C227, v_C624, v_C214;
extern uint8 v_C192, v_C193, v_CE64, v_F919, v_E56D;
extern uint16 w_E292, w_E29E, w_E294, w_E2A0, w_E296, w_E2A2;
extern uint8 v_C21B, v_C21C;
extern uint8 v_CA2E[], v_CA3A[], v_CA46[], v_CA52[], v_CA5E[], v_CA6A[];

extern void flagrec_load(uint8 *r);                                    /* 0110C6: 0x24BD6 */

/* Initialize misfire and knock monitor variables and reload knock fault flags
 * (counterpart of MS43 hw_cam_vanos_vars_init). */
#if SW_GEN < 0x0110AB
extern const uint16 c_48658, c_487F6;
extern const uint8 c25_48207;
extern const uint16 c25_52148, c25_5214A, c25_5214C, c25_5214E, c25_52150, c25_52152;
extern const uint8 c25_52694[], c25_526A4[], c25_526B4[], c25_526C4[], c25_526D4[], c25_526E4[];
extern uint16 w_E2F4, w_CFEC;
extern uint8 v_C619, v25_CD08[], v25_CD0D;
extern uint8 v_CA2F, v_CA3B, v_CA47, v_CA53, v_CA5F, v_CA6B;
extern uint8 v_CA38, v_CA44, v_CA50, v_CA5C, v_CA68, v_CA74;
extern uint16 f_60562(uint16 a, uint16 b);
extern uint16 f_60578(uint16 a, uint16 b);
extern void f_24548(void *a, const void *b, uint8 c, uint8 d);
#endif

void f_1D70A(void) /* 0110C6: 0x1D70A */
{
#if SW_GEN < 0x0110AB
    uint8 i;

    w_E2F4 = f_60578(f_60562(c_48658, 0x0800), c_487F6);
    if (w_E2F4 == 0)
        w_E2F4 = 1;
    v_C619 = 7;
    w_E2B4 = 0;
    w_E2B6 = 2;
    v_C626 = 0;
    v_C628 = 0;
    v_C627 = 0;
    v_C629 = 0;
    v_C62A = 0;
    v_C62C = 0;
    v_C62B = 0;
    v_C62D = 0;
    w_E28C = 0;
    w_E28E = 0;
    w_E290 = 0;
    w_E2B0 = 0;
    w_E298 = 0;
    w_E29A = 0;
    w_E29C = 0;
    b_FD7E_10 = 0;
    b_FD7E_11 = 0;

    v_CA2F = 1;
    f_24548(v_CA2E, c25_52694, c25_48207, c25_48207);
    b_FD8E_5 = b_FD82_6;
    if (v_CA38 & 0x20)
        w_CFEC &= 0xFFEF;

    v_CA3B = 1;
    f_24548(v_CA3A, c25_526A4, c25_48207, c25_48207);
    b_FD8E_6 = b_FD82_6;
    if (v_CA44 & 0x20)
        w_CFEC &= 0xFFDF;

    v_CA47 = 1;
    f_24548(v_CA46, c25_526B4, c25_48207, c25_48207);
    b_FD8E_7 = b_FD82_6;
    if (v_CA50 & 0x20)
        w_CFEC &= 0xFFBF;

    w_E292 = 0;
    w_E29E = 0;
    v_CA53 = 1;
    f_24548(v_CA52, c25_526C4, c25_48207, c25_48207);
    b_FD8E_8 = b_FD82_6;
    if (v_CA5C & 0x20)
        w_CFEC &= 0xFF7F;

    w_E294 = 0;
    w_E2A0 = 0;
    v_CA5F = 1;
    f_24548(v_CA5E, c25_526D4, c25_48207, c25_48207);
    b_FD8E_9 = b_FD82_6;
    if (v_CA68 & 0x20)
        w_CFEC &= 0xFEFF;

    w_E296 = 0;
    w_E2A2 = 0;
    v_CA6B = 1;
    f_24548(v_CA6A, c25_526E4, c25_48207, c25_48207);
    b_FD8E_10 = b_FD82_6;
    if (v_CA74 & 0x20)
        w_CFEC &= 0xFDFF;

    v_C21B = 0;
    v_C21C = 0;

    if (!(v_CA38 & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_52148;
        v25_CD08[0] = 0;
    }
    if (!(v_CA44 & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_5214A;
        v25_CD08[1] = 0;
    }
    if (!(v_CA50 & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_5214C;
        v25_CD08[2] = 0;
    }
    if (!(v_CA5C & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_5214E;
        v25_CD08[3] = 0;
    }
    if (!(v_CA68 & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_52150;
        v25_CD08[4] = 0;
    }
    if (!(v_CA74 & 4)) {
        for (i = 0; i < 6; i++)
            *(v25_CD08 + i) &= ~c25_52152;
        v25_CD08[5] = 0;
    }
#else
    w_E2B4 = 0;
    w_E2B6 = 2;
    v_C626 = 0;
    v_C628 = 0;
    v_C627 = 0;
    v_C629 = 0;
    v_C62A = 0;
    v_C62C = 0;
    v_C62B = 0;
    v_C62D = 0;
    w_E28C = 0;
    w_E28E = 0;
    w_E290 = 0;
    w_E2B0 = 0;
    w_E298 = 0;
    w_E29A = 0;
    w_E29C = 0;
    w_D032 = 0;
    v_C225 = 0;
    v_C226 = 0;
    v_C227 = 0;
    b_FD80_2 = 0;
    b_FD7E_10 = 0;
    b_FD7E_11 = 0;
    v_C624 = 0;
    v_E56D = v_C192 | v_C193 | v_CE64 | v_F919;
    v_C214 = 0;
    flagrec_load(v_CA2E);
    b_FD8E_5 = b_FD82_6;
    flagrec_load(v_CA3A);
    b_FD8E_6 = b_FD82_6;
    flagrec_load(v_CA46);
    b_FD8E_7 = b_FD82_6;
    w_E292 = 0;
    w_E29E = 0;
    flagrec_load(v_CA52);
    b_FD8E_8 = b_FD82_6;
    w_E294 = 0;
    w_E2A0 = 0;
    flagrec_load(v_CA5E);
    b_FD8E_9 = b_FD82_6;
    w_E296 = 0;
    w_E2A2 = 0;
    flagrec_load(v_CA6A);
    b_FD8E_10 = b_FD82_6;
    v_C21B = 0;
    v_C21C = 0;
#endif
}

extern bit b_FD42_0, b_FD78_2, b_FDA8_14, b_FDA6_14;
extern uint8 v_C42E, v_C373, v_C374, v_C343, v_C442, v_FAB1;
extern uint16 w_F970;
extern uint8 c_48C4C[], c_4DC4A[], c_4DC4F[], c_4DC54[], c_4DC59[], c_4DC5E[];
extern uint8 c_4DC63[], c_4DC68[], c_4DC6D[], c_4DC72[], c_4DC77[];
extern uint8 c_48358, c_483FC, c_4816D, c_48316;
extern void f_60882(uint16 tab, uint8 x);
extern uint8 f_609A4(uint16 curve);
extern uint8 f_601F8(uint8 a, uint8 b);

#define MIS_ENABLE_CLEAR() \
    b_FDA8_14 = 0; \
    if (!b_FD78_2) \
        b_FDA6_14 = 0; \
    return
#define MIS_ENABLE_SET() \
    b_FDA8_14 = 1; \
    if (!b_FD78_2) \
        b_FDA6_14 = 1; \
    return

void f_1D5B0(void) /* 0110C6: 0x1D5B0 */
{
    f_60882((uint16)c_48C4C, v_C42E);
    if (b_FD42_0) {
        switch (v_C373) {
        case 2:
            v_C343 = f_609A4((uint16)c_4DC4F);
            break;
        case 3:
            v_C343 = f_609A4((uint16)c_4DC54);
            break;
        case 4:
            v_C343 = f_609A4((uint16)c_4DC59);
            break;
        case 5:
        case 6:
            v_C343 = f_609A4((uint16)c_4DC5E);
            break;
        default:
            v_C343 = f_609A4((uint16)c_4DC4A);
            break;
        }
    } else {
        switch (v_C374) {
        case 2:
            v_C343 = f_609A4((uint16)c_4DC68);
            break;
        case 3:
            v_C343 = f_609A4((uint16)c_4DC6D);
            break;
        case 4:
            v_C343 = f_609A4((uint16)c_4DC72);
            break;
        case 5:
            v_C343 = f_609A4((uint16)c_4DC77);
            break;
        default:
            v_C343 = f_609A4((uint16)c_4DC63);
            break;
        }
    }
    if (c_48358 > w_F970) {
        MIS_ENABLE_CLEAR();
    }
    if (v_C442 < c_483FC) {
        if (c_4816D == 0) {
            MIS_ENABLE_CLEAR();
        }
        MIS_ENABLE_SET();
    }
    if (v_FAB1 > v_C343) {
        MIS_ENABLE_CLEAR();
    }
    if (f_601F8(v_C343, c_48316) > v_FAB1) {
        b_FDA8_14 = 1;
        if (!b_FD78_2)
            b_FDA6_14 = 1;
    }
}
