/* torque_intv.c - MS42 torque intervention & ignition-efficiency controller (f_717F0). */
#include "ms42.h"

extern uint8 f_6019E(uint8 a, uint8 b);                         /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);                      /* 0110C6: 0x601AE */
extern uint8 f_601F8(uint8 a, uint8 b);                         /* 0110C6: 0x601F8 */
extern uint16 f_60220(uint16 a, uint16 b);                      /* 0110C6: 0x60220 */
extern uint16 f_6034A(uint16 a, uint16 b);                      /* 0110C6: 0x6034A */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);            /* 0110C6: 0x60362 */
extern uint8 f_603AA(uint16 a, uint16 b);                       /* 0110C6: 0x603AA */
extern uint16 f_60536(uint16 a, uint16 b);                      /* 0110C6: 0x60536 */
extern uint16 f_60578(uint16 a, uint16 b);                      /* 0110C6: 0x60578 */
extern uint8 f_60580(uint8 a, uint8 b, sint8 f);                /* 0110C6: 0x60580 */
extern uint16 f_605F6(uint16 a, uint16 b);                      /* 0110C6: 0x605F6 */
extern uint16 f_6071A(uint16 a, uint16 b, sint8 f);             /* 0110C6: 0x6071A */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);            /* 0110C6: 0x6075C */
extern void f_60882(const uint8 *ax, uint8 x);                  /* 0110C6: 0x60882 */
extern void f_608CA(const uint8 *ax, uint8 x);                  /* 0110C6: 0x608CA */
extern void f_60916(const uint16 *ax, uint16 x);                /* 0110C6: 0x60916 */
extern void f_6095A(const uint16 *ax, uint16 x);                /* 0110C6: 0x6095A */
extern uint8 f_609A4(const uint8 *tbl);                         /* 0110C6: 0x609A4 */
extern uint16 f_609D8(const uint16 *tbl);                       /* 0110C6: 0x609D8 */
extern uint8 f_60A0C(const uint8 *tbl);                         /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(const uint16 *tbl);                       /* 0110C6: 0x60AA4 */

extern const uint8 c_483CF;
extern const uint16 c_48456, c_486A2, c_486A4, c_486A8, c_486AA, c_486AE;
extern const uint8 c_48937[], c_4893C[], c_489BA[], c_48A3E[], c_48A4F[];
extern const uint8 c_48A7B[], c_48B71[], c_48B74[], c_48B81[], c_48B95[];
extern const uint8 c_48B9E[], c_48C26[], c_48EED[], c_48F65[], c_48F6F[];
extern const uint16 c_49238[], c_49296[], c_4935E[], c_493C2[];
extern const uint16 c_4964E[], c_49670[], c_4968A[];
extern const uint16 c_49B1E[], c_49B26[], c_49BFE[], c_49E28[], c_4A07C[];
extern const uint16 c_4AA00[], c_4AA40[], c_4AB60[], c_4B02A[], c_4B14A[];
extern const uint8 c_4D4A7[], c_4D553[], c_4D559[], c_4D55F[];
extern const uint8 c_4DB02[], c_4E9EC[], c_4E9F0[], c_4EAB0[], c_4EB70[], c_4ED7A[];

extern uint8 v_C192, v_C193, v_C194;
extern sint8 s_C2E9, s_C307;
extern uint8 v_C424, v_C42E, v_C435, v_C446, v_C44B, v_C44D, v_C44E, v_C453;
extern uint8 v_C60C, v_C60D, v_C60E, v_C60F, v_C610, v_C611, v_C612, v_C624;
extern uint8 v_CE64;
extern uint16 w_E0AE;
extern uint8 v_E0B5;
extern uint16 w_E0D8, w_E0DC, w_E0EE, w_E0F0, w_E110;
#if SW_GEN >= 0x0110AB
extern uint16 w_E19C, w_E19E;
#define W_CUT_IGN_FAC w_E19C
#define W_CUT_CYL_FAC w_E19E
#else
extern uint16 w_C9F2, w_C9F4;
#define W_CUT_IGN_FAC w_C9F2
#define W_CUT_CYL_FAC w_C9F4
#endif
extern uint16 w_E1A2, w_E1A4;
extern uint8 v_E1A3, v_E1A5, v_E56D, v_F919;
extern uint16 w_FA22, w_FA28, w_FA36, w_FA3C;
extern uint8 v_FA45, v_FAB3;
extern uint16 w_FAB6, w_FABA;
extern uint16 w_FB04, w_FB06, w_FB0A, w_FB0C, w_FB10, w_FB12, w_FB14, w_FB16;
extern uint16 w_FB18, w_FB1A, w_FB1C, w_FB1E, w_FB20, w_FB22, w_FB24, w_FB26;
extern uint16 w_FB28, w_FB2A, w_FB2C, w_FB2E, w_FB30, w_FB32, w_FB34, w_FB36;
extern uint16 w_FB38, w_FB3A;

extern bit b_FD1C_5;
extern bit b_FD24_3, b_FD24_4, b_FD24_5;
extern bit b_FD3C_3, b_FD3C_5;
extern bit b_FD42_0, b_FD42_2, b_FD42_13;
extern bit b_FD58_15;
extern bit b_FD5A_9, b_FD5A_10, b_FD5A_11, b_FD5A_12, b_FD5A_13;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD5E_12, b_FD5E_14;
extern bit b_FD66_1;
extern bit b_FD8C_12, b_FD8C_15;

void f_717F0(void) /* 0110C6: 0x717F0 */
{
    uint16 tmp9;
    uint16 tmp8;

    if (b_FD5A_12 || b_FD8C_15 || b_FD5E_12 || b_FD5E_14)
        b_FD5A_13 = 1;
    else
        b_FD5A_13 = 0;

    if (!b_FD42_2 || b_FD5A_13) {
        w_E1A2 = f_601AE(w_E1A2, c_486AE);
        v_C60E = f_6019E(v_C60E, v_E1A3);
        v_C60F = f_6019E(v_C60F, v_E1A3);
        v_C610 = f_601F8(v_C610, v_E1A3);
        v_E1A3 = 0;
        if (v_C60E >= 0xFF && v_C60F >= 0xFF && v_C610 <= 0) {
            b_FD5A_9 = 0;
            b_FD5A_10 = 0;
            b_FD5A_11 = 1;
        }
    }

    if (b_FD8C_12 || !b_FD42_0 || b_FD1C_5) {
        w_E1A4 = f_601AE(w_E1A4, c_486AE);
        v_C611 = f_6019E(v_C611, v_E1A5);
        v_E1A5 = 0;
    }

    if (b_FD5A_9 && v_C60E == 0 && v_C424 >= c_483CF)
        v_CE64 = 0x3F;
    else
        v_CE64 = 0;

    v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;

    f_60882(c_48B95, v_C42E);
    f_608CA(c_48B9E, v_FA45);
    w_FB14 = (uint16)f_60A0C(c_4D55F) + v_C60C;
    if (b_FD42_13)
        w_FB14 += v_C60D;

    f_60882(c_48B74, v_C42E);
    f_608CA(c_48B81, v_E0B5);
    w_FB12 = f_605F6(f_6071A(f_60AA4(c_4AA40), f_60AA4(c_4AB60), s_C2E9), w_FA36);
#if SW_GEN >= 0x0110AB
    if (w_FB12 > c_486AA)
        w_FB12 = c_486AA;
#endif

    f_60916(c_4964E, w_FA22);
    f_6095A(c_49670, w_FA28);
    tmp9 = f_60A0C(c_4E9F0);
    v_C446 = f_60A0C(c_4EAB0);
    if (b_FD66_1)
        tmp9 = (uint16)f_60580((uint8)tmp9, v_C446, s_C307);

    f_60882(c_489BA, f_601F8((uint8)tmp9, v_C44B));
    w_FB28 = f_609D8(c_49BFE);

    if (b_FD5A_9) {
        f_60882(c_48EED, (uint8)(f_60220(w_FABA, w_E0DC) >> 8));
        tmp8 = f_609A4(c_4E9EC);
        if (tmp8 < 0x003F)
            v_C453 = f_601F8((uint8)tmp9, (uint8)(0x003F - tmp8));
        else
            v_C453 = f_6019E((uint8)tmp9, (uint8)(sint16)(tmp8 - 0x003F));
    } else {
        v_C453 = (uint8)tmp9;
    }

    tmp9 = 0;
    tmp8 = 0;
    while (tmp9 < 6) {
        if ((v_E56D & (1 << tmp9)) & 0x003F)
            tmp8++;
        tmp9++;
    }
    W_CUT_CYL_FAC = 0xFFFF - f_6034A(tmp8, 6);
    W_CUT_IGN_FAC = 0xFFFF - f_6034A(v_C194, 13);

    if (!b_FD3C_5)
        w_FB16 = f_60578(w_FB12, w_FB28);
    else
        w_FB16 = 0;

    w_FB04 = f_60578(c_486AA, (uint16)v_C611 << 8);
    w_FB2E = f_6034A(w_FB04, w_FB12);
    w_FB06 = f_60578(c_486AA, (uint16)v_C60E << 8);
    if (w_FB16 < w_FB06)
        w_FB06 = w_FB16;
    w_FB0C = f_60578(c_486AA, (uint16)v_C60F << 8);
    if (w_FB16 < w_FB0C)
        w_FB0C = w_FB16;
    if (w_FB0C < w_FB06)
        w_FB0C = w_FB06;

    tmp9 = f_60578(w_FA36, w_FB28 >> 8);
    if (b_FD5A_11 || !b_FD42_2) {
        w_FB0A = c_486AA;
    } else {
        w_FB0A = f_60362(w_FB0C << 6, 1, tmp9 >> 1);
        if (w_FB0A > c_486AA)
            w_FB0A = c_486AA;
    }

    if (b_FD5A_10 && !b_FD8C_15) {
        w_FB06 = w_FB16;
        w_FB0A = c_486AA;
    } else {
        if (c_486A2 < w_FB06 || c_486A4 < w_FB0A) {
            b_FD5A_9 = 1;
            b_FD5A_11 = 0;
        }
        if (c_486A4 < w_FB0A)
            w_FB0A = c_486A4;
        if (c_486A2 < w_FB06)
            w_FB06 = c_486A2;
    }

    if (b_FD5A_9)
        w_FB2C = f_6034A(w_FB06, w_FB0C);
    else
        w_FB2C = 0xFFFF;

    w_FB10 = f_60362((c_486AA >> 2) * v_C610, 1, tmp9 >> 1);
    if ((uint16)(c_486A8 + w_FB14) < w_FB10)
        w_FB10 = c_486A8 + w_FB14;
    if (w_FB10 > c_486AA)
        w_FB10 = c_486AA;

    f_60882(c_48B74, v_C42E);
    if (b_FD5A_10)
        f_6095A(c_493C2, w_FB10);
    else
        f_6095A(c_493C2, w_FB0A);
    w_E0AE = f_6071A(f_60AA4(c_4B02A), f_60AA4(c_4B14A), s_C2E9);

    f_60882(c_48C26, v_C42E);
    f_6095A(c_4935E, w_E0EE);
    f_60882(c_48A7B, f_603AA(f_60220((uint16)f_60A0C(c_4DB02) + w_FA3C, 0x0100), w_FA3C));
    tmp8 = f_60362(w_E110, f_609D8(c_4A07C), w_FA22);
    if (!b_FD5C_3 || !b_FD5C_2) {
        f_60882(c_48A3E, v_C42E);
        f_6095A(c_49238, w_FAB6);
        tmp9 = f_60AA4(c_49E28);
    } else {
        f_60882(c_48A4F, v_C42E);
        tmp9 = (uint16)f_609A4(c_4D4A7) << 8;
        f_60882(c_48A3E, v_C42E);
    }
    f_608CA(c_48B71, f_6034A(f_601AE(tmp9, tmp8) >> 1, (uint16)v_C435 << 8) >> 8);
    w_FB22 = f_60AA4(c_4AA00);

    f_60916(c_49296, w_FAB6);
    if (b_FD24_3)
        w_FB20 = f_6075C(w_FB20, w_FB22 << 6, (uint16)f_609A4(c_4D559) << 8);
    else
        w_FB20 = f_6075C(w_FB20, w_FB22 << 6, (uint16)f_609A4(c_4D553) << 8);
    w_FB1E = w_FB20 >> 6;

    f_60882(c_48C26, v_C42E);
    f_6095A(c_4935E, w_E0F0);
    f_60882(c_48A7B, f_603AA(f_60220((uint16)f_60A0C(c_4DB02) + w_FA3C, 0x0100), w_FA3C));
    tmp8 = f_60362(w_E110, f_609D8(c_4A07C), w_FA22);
    if (!b_FD5C_3 || !b_FD5C_2) {
        f_60882(c_48A3E, v_C42E);
        f_6095A(c_49238, f_601AE(w_E0D8, f_60220(w_FABA, w_E0DC)));
        tmp9 = f_60AA4(c_49E28);
    } else {
        f_60882(c_48A4F, v_C42E);
        tmp9 = (uint16)f_609A4(c_4D4A7) << 8;
        f_60882(c_48A3E, v_C42E);
    }
    f_608CA(c_48B71, f_6034A(f_601AE(tmp9, tmp8) >> 1, (uint16)v_C435 << 8) >> 8);
    w_FB24 = f_60AA4(c_4AA00);

    f_608CA(c_48B71, v_FA45);
    w_FB1A = f_60AA4(c_4AA00);
    w_FB1C = f_60362(w_FB1A << 6, 1, f_60578(w_FA36, v_C435));

    w_FB30 = f_6034A(w_FB24, w_FB1E << 6);
    if (b_FD5A_9 && w_FB30 > 0x03FF)
        w_FB30 = 0x03FF;
    else if (w_FB30 > 0xFFC0)
        w_FB30 = 0xFFC0;

    w_FB34 = f_6034A(w_FB24, w_FB1C << 6);
    if (w_FB34 > 0xFFC0)
        w_FB34 = 0xFFC0;

    if (b_FD5E_12) {
        if (w_FB30 < w_FB34)
            w_FB38 = w_FB30;
        else
            w_FB38 = w_FB34;

        f_60882(c_48937, v_FAB3);
        tmp9 = f_609D8(c_49B1E);
        if (b_FD24_4) {
            w_FB3A = tmp9;
        } else {
            w_FB3A = f_60220(w_FB3A, c_48456);
            if (tmp9 > w_FB3A) {
                w_FB3A = tmp9;
                b_FD24_4 = 1;
            }
        }
        w_FB32 = 0x03FF - f_60578(f_60220(0x03FF, w_FB38), w_FB3A);
    } else {
        w_FB38 = w_FB30;
        if (w_FB38 < 0x03FF) {
            f_60882(c_4893C, v_C60E);
            w_FB32 = 0x03FF - f_60578(0x03FF - w_FB38, f_609D8(c_49B26));
        } else {
            w_FB32 = w_FB38;
        }
        w_FB3A = 0xFFFF;
        b_FD24_4 = 0;
    }

    w_FB36 = f_60578(w_FB32, f_60578(w_FB28, w_FB2C));
    if (w_FB2E < 0xFFFF && (w_FB2E >> 6) < w_FB36 && !b_FD5A_10) {
        w_FB26 = w_FB2E >> 6;
        b_FD24_5 = 1;
    } else {
        w_FB26 = w_FB36;
        b_FD24_5 = 0;
    }

    b_FD58_15 = 0;
    v_C612 = 0;
    if ((b_FD3C_3 && (b_FD5A_9 || w_FB2E < 0xFFFF)) || b_FD5E_12) {
        if ((w_FB28 >> 6) > w_FB26)
            b_FD58_15 = 1;
#if SW_GEN >= 0x0110AB
        f_60882(c_48F65, v_C42E);
        f_608CA(c_48F6F, v_FA45);
        tmp8 = f_60A0C(c_4ED7A);
        if (b_FD24_5) {
            f_60916(c_4968A, w_FB2E);
            v_C44D = f_601F8(v_C453, f_609A4(c_4EB70));
            if ((uint8)tmp8 >= v_C44D) {
                v_C44D = (uint8)tmp8;
                v_C612 = 1;
            }
            if ((b_FD3C_3 && b_FD5A_9) || b_FD5E_12) {
                f_60916(c_4968A, f_60536(w_FB32, f_60578(w_FB28, w_FB2C)));
                v_C44E = f_601F8(v_C453, f_609A4(c_4EB70));
                if ((uint8)tmp8 >= v_C44E)
                    v_C44E = (uint8)tmp8;
            } else {
                v_C44E = v_C44B;
            }
        } else {
            f_60916(c_4968A, f_60536(w_FB32, f_60578(w_FB28, w_FB2C)));
            v_C44D = f_601F8(v_C453, f_609A4(c_4EB70));
            if ((uint8)tmp8 >= v_C44D) {
                v_C44D = (uint8)tmp8;
                v_C612 = 1;
            }
            v_C44E = v_C44D;
        }
#else
        if (b_FD24_5)
            f_60916(c_4968A, w_FB2E);
        else
            f_60916(c_4968A, f_60536(w_FB32, f_60578(w_FB28, w_FB2C)));
        v_C44D = f_601F8(v_C453, f_609A4(c_4EB70));
        f_60882(c_48F65, v_C42E);
        f_608CA(c_48F6F, v_FA45);
        tmp8 = f_60A0C(c_4ED7A);
        if ((uint8)tmp8 >= v_C44D) {
            v_C44D = (uint8)tmp8;
            v_C612 = 1;
        }
#endif
    } else {
#if SW_GEN >= 0x0110AB
        v_C44E = v_C44D = v_C44B;
#else
        v_C44D = v_C44B;
#endif
    }

    if (v_C44D < v_C44B)
        f_60882(c_489BA, f_601F8(v_C453, v_C44D));
    else
        f_60882(c_489BA, f_601F8(v_C453, v_C44B));
    w_FB2A = f_609D8(c_49BFE);

    if (b_FD5E_12) {
        tmp9 = w_FB1A;
        tmp8 = 0x03FF;
    } else if (b_FD24_5) {
        tmp9 = w_FB04;
        tmp8 = w_FB26;
    } else {
        if (b_FD5A_10)
            tmp9 = w_FB10;
        else
            tmp9 = w_FB06;
        tmp8 = f_60578(w_FB38, f_60578(w_FB28, w_FB2C));
    }

    w_FB18 = f_60362(tmp9, w_FB2A >> 6, tmp8);
    if ((W_CUT_CYL_FAC & W_CUT_IGN_FAC) < 0xFFFF)
        w_FB18 = f_60578(f_60578(w_FB18, W_CUT_CYL_FAC), W_CUT_IGN_FAC);

    if (b_FD5E_12 || b_FD5E_14) {
        v_C612 = 3;
    } else if (v_C612 != 1 && w_E0DC > 0) {
        v_C612 = 2;
    }
}
