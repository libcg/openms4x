/* leaves.c - small program leaves whose compiled bytes match 0110C6.
 * Names are the 0110C6 file offsets. Other versions place some of these
 * routines at different addresses, and some use different RAM addresses.
 */
#include "ms42.h"
#include "globals.h"

void f_11102(void) /* 0110C6: 0x11102 */
{
}

void f_1116A(void) /* 0110C6: 0x1116A */
{
    b_FD46_14 = 0;
}

void f_13240(void) /* 0110C6: 0x13240 */
{
    b_FD10_8 = 0;
}

void f_13244(void) /* 0110C6: 0x13244 */
{
    b_FD10_11 = 0;
}

void f_13248(void) /* 0110C6: 0x13248 */
{
    b_FD10_10 = 0;
}

void f_144E2(void) /* 0110C6: 0x144E2 */
{
    b_FD1C_6 = 1;
#if SW_GEN >= 0x0110C6
    w_D340 = 0;
    b_FD1C_8 = 0;
#endif
}

#if SW_GEN < 0x0110AB
extern uint8 v25_E047;
extern uint16 w25_C962;
extern bit b25_FD78_4;
#endif

void f_149E4(void) /* 0110C6: 0x149E4 */
{
#if SW_GEN >= 0x0110AB
    b_FD14_2 = 0;
    b_FD14_3 = 0;
    b_FD14_0 = 0;
    b_FD14_4 = 1;
    w_E072 = 0;
#else
    if (!b25_FD78_4)
        w25_C962 = (uint16)v25_E047 << 4;
    else
        w25_C962 = 0x1FFF;
    b_FD14_4 = 1;
#endif
}

void f_149F2(void) /* 0110C6: 0x149F2 */
{
    b_FD14_1 = 0;
}

void f_197D8(void) /* 0110C6: 0x197D8 */
{
    b_FD7C_0 = 0;
    v_C1FD = 0;
#if SW_GEN < 0x0110AB
    v_C37A = c_48853;
    b_FD1A_14 = 1;
#endif
}

void f_19B74(void) /* 0110C6: 0x19B74 */
{
    b_FD54_3 = 1;
}

void f_1BB52(void) /* 0110C6: 0x1BB52 */
{
    w_F8F2 = 0xC168;
    w_C16A = 0xE000;
    w_E002 = 0xF8F0;
}

void f_1BE7A(void) /* 0110C6: 0x1BE7A */
{
    w_E7DE = 0;
    w_E7E0 = 0;
    w_E7E2 = 0;
    w_E7E4 = 0;
    w_E7E6 = 0;
    w_E7E8 = 0;
    w_E7EA = 0;
    w_E7F0 = 0;
    w_E7F2 = 0;
    w_E7F4 = 0;
    w_E7F6 = 0;
    w_E7FC = 0;
    w_E7FE = 0;
}

void f_1D216(void) /* 0110C6: 0x1D216 */
{
    v_F81F = 4;
    v_F820 = 0xA2;
}

void f_1D226(void) /* 0110C6: 0x1D226 */
{
    v_F81F = 4;
    v_F820 = 0xB0;
}

void f_1D236(void) /* 0110C6: 0x1D236 */
{
    v_F81F = 4;
    v_F820 = 0xFF;
}

void f_1D242(void) /* 0110C6: 0x1D242 */
{
    v_F81F = 4;
    v_F820 = 0xA0;
}

void f_1D252(void) /* 0110C6: 0x1D252 */
{
    v_F81F = 4;
    v_F820 = 0xA1;
}

void f_1F042(void) /* 0110C6: 0x1F042 */
{
    b_FD7E_8 = 0;
    b_FD7E_12 = 0;
    b_FD7E_2 = 0;
}

void f_1FF56(void) /* 0110C6: 0x1FF56 */
{
}

void f_24BF4(void) /* 0110C6: 0x24BF4 */
{
}

void f_2587A(void) /* 0110C6: 0x2587A */
{
    v_E038 = 0;
    w_E03A = 0;
    w_E03C = 0;
    w_E036 = 0;
}

void f_267E4(void) /* 0110C6: 0x267E4 */
{
    v_C45D = 0x1E;
}

void f_2818E(void) /* 0110C6: 0x2818E */
{
    w_F996 = 0;
    b_FD3A_6 = 0;
    b_FD4A_6 = 0;
}

void f_283B2(void) /* 0110C6: 0x283B2 */
{
    b_FD08_0 = 0;
}

void f_283B6(void) /* 0110C6: 0x283B6 */
{
    b_FD44_6 = 0;
}

void f_28A6C(void) /* 0110C6: 0x28A6C */
{
    b_FD1E_2 = 1;
    v_DFF2 = 0;
    v_DFF3 = 0;
    v_DFF4 = 0;
    v_DFF5 = 0;
    v_DFF6 = 0;
    v_DFF7 = 0;
    v_DFF8 = 0;
    v_DFF9 = 0;
    v_DFFA = 0;
}

void f_2B320(void) /* 0110C6: 0x2B320 */
{
    b_FD12_12 = 0;
}

void f_2BE9C(void) /* 0110C6: 0x2BE9C */
{
    b_FD60_2 = 0;
}

void f_2BEA0(void) /* 0110C6: 0x2BEA0 */
{
    b_FD60_6 = 0;
    b_FD60_5 = 1;
}

void f_2BED2(void) /* 0110C6: 0x2BED2 */
{
    b_FD12_13 = 0;
}

void f_2DF88(void) /* 0110C6: 0x2DF88 */
{
    b_FD66_3 = 1;
}

void f_2DF8C(void) /* 0110C6: 0x2DF8C */
{
    b_FD66_4 = 1;
}

#if SW_GEN < 0x0110C6
extern bit b_FD16_0;
#endif

void f_2DF90(void) /* 0110C6: 0x2DF90 */
{
#if SW_GEN < 0x0110C6
    b_FD16_0 = 0;
#endif
}

void f_31386(void) /* 0110C6: 0x31386 */
{
    b_FD0E_10 = 1;
}

void f_3138A(void) /* 0110C6: 0x3138A */
{
    b_FD0E_11 = 1;
}

void f_3138E(void) /* 0110C6: 0x3138E */
{
    b_FD0C_0 = 0;
    b_FD0A_13 = 0;
}

void f_31394(void) /* 0110C6: 0x31394 */
{
    b_FD4C_1 = 0;
}

void f_317A4(void) /* 0110C6: 0x317A4 */
{
    b_FD4C_4 = 0;
}

void f_31882(void) /* 0110C6: 0x31882 */
{
    w_E3A0 = 0;
    w_E3A2 = 0;
    w_E48A = 0;
    w_E48C = 0;
    w_F9FA = 0;
    w_F9FC = 0;
    v_E1D4 = 0;
    v_E1D5 = 0;
    v_E1D6 = 0;
    v_E1D7 = 0;
    b_FD4C_8 = 0;
}

void f_31912(void) /* 0110C6: 0x31912 */
{
    b_FD0A_9 = 1;
}

void f_36164(void) /* 0110C6: 0x36164 */
{
    b_FD0E_9 = 1;
}

void f_36C42(void) /* 0110C6: 0x36C42 */
{
    v_C2DD = 0;
    v_C2DE = 0;
}

void f_380A8(void) /* 0110C6: 0x380A8 */
{
}

void f_380AA(void) /* 0110C6: 0x380AA */
{
}

void f_380AC(void) /* 0110C6: 0x380AC */
{
}

void f_380AE(void) /* 0110C6: 0x380AE */
{
}

void f_380B0(void) /* 0110C6: 0x380B0 */
{
}

void f_380B2(void) /* 0110C6: 0x380B2 */
{
}

void f_38716(void) /* 0110C6: 0x38716 */
{
    b_FD08_14 = 1;
}

void f_3ABFE(void) /* 0110C6: 0x3ABFE */
{
    b_FD5E_10 = 0;
}

void f_3C7D6(void) /* 0110C6: 0x3C7D6 */
{
    v_C2DC = 0;
    v_C2DB = 0;
}

void f_3DF00(void) /* 0110C6: 0x3DF00 */
{
    w_F9BA = 0;
    b_FD6C_4 = 1;
    b_FD6C_5 = 1;
}

void f_3DF0A(void) /* 0110C6: 0x3DF0A */
{
    b_FD6C_4 = 1;
}

void f_3EB9A(void) /* 0110C6: 0x3EB9A */
{
    b_FD3A_5 = 1;
}

void f_3F3BC(void) /* 0110C6: 0x3F3BC */
{
    b_FD3A_9 = 1;
}

void f_3FD2A(void) /* 0110C6: 0x3FD2A */
{
    b_FD48_5 = 0;
}

#if SW_GEN < 0x0110AB
extern uint16 w_C2AE;                   /* 011025: 0xC2AE */
#endif

void f_70000(void) /* 0110C6: 0x70000 */
{
    w_CF2A = 0x0800;
    w_E39C = 0;
    w_E39E = 0;
    w_E486 = 0;
    w_E488 = 0;
    w_CF24 = 0;
    w_E32A = 0x1000;
    w_E328 = 0;
#if SW_GEN < 0x0110AB
    w_C2AE = 0;
#endif
    w_CF26 = 0;
    v_E568 = 0x3C;
    w_E204 = 0;
    v_C1AA = 0xFF;
    v_C1AB = 0xFF;
}

void f_7099C(void) /* 0110C6: 0x7099C */
{
}

void f_71114(void) /* 0110C6: 0x71114 */
{
    b_FD4A_6 = 0;
}

void f_71118(void) /* 0110C6: 0x71118 */
{
    v_C1A6 = 0xFF;
    b_FD4A_5 = 0;
}

void f_71120(void) /* 0110C6: 0x71120 */
{
    w_F958 = 0;
    w_F95A = 0;
    w_F95C = 0;
    w_F95E = 0;
    w_F960 = 0;
    w_F962 = 0;
    w_F964 = 0;
    w_F966 = 0;
    w_E204 = 0;
    b_FD08_9 = 0;
    b_FD08_10 = 0;
    b_FD08_11 = 0;
    b_FD08_12 = 0;
    b_FD08_8 = 0;
    w_E1F6 = 0;
    w_E1F8 = 0;
    w_E1FA = 0;
    w_E1FC = 0;
    w_E1FE = 0;
}

#if SW_GEN >= 0x0110AB
void f_711B8(void) /* 0110C6: 0x711B8 */
{
    b_FD08_15 = 1;
}
#else
extern bit b_FD3C_3, b_FD44_2, b25_FD48_3, b25_FD48_4;
extern uint8 v_C424;
extern uint16 w25_C2AC, w25_C2AE, w25_C2B0, w25_C2B2;
extern const uint8 c25_48E81[];
extern const uint16 c25_4F232[], c25_4F242[], c25_4F252[];
extern void f_60B40(const void *ax, uint8 v);
extern uint16 f_60C38(const void *tbl);
extern uint16 f_601BC(uint16 a, uint16 b);
void f_711B8(void) /* 0110C6: 0x711B8 */
{
    f_60B40(c25_48E81, v_C424);
    b25_FD48_3 = 1;
    w25_C2B2 = 0;
    if (b_FD44_2) {
        w25_C2AE = f_601BC(w25_C2AC, f_60C38(c25_4F232));
        b25_FD48_4 = 0;
    } else if (b_FD3C_3) {
        w25_C2AE = f_601BC(w25_C2AC, f_60C38(c25_4F252));
        b25_FD48_4 = 0;
    } else {
        w25_C2B0 = f_60C38(c25_4F242);
        w25_C2AE = f_601BC(w25_C2AC, w25_C2B0);
        b25_FD48_4 = 1;
    }
}
#endif

void f_73222(void) /* 0110C6: 0x73222 */
{
    v_E597 = 0;
    v_E598 = 0;
    v_E599 = 0;
    v_E59A = 0;
    v_E59E = 10;
}

void f_738CE(void) /* 0110C6: 0x738CE */
{
    v_E597 = 0xFF;
    v_E598 = F738CE_INIT_BYTE;
    v_E599 = 0;
    v_E59A = 0;
    v_E59B = 1;
    v_E59E = 11;
}

void f_738F0(void) /* 0110C6: 0x738F0 */
{
    v_E597 = 0xFF;
    v_E598 = 0;
    v_E599 = 0;
    v_E59A = 0;
    v_E59B = 1;
    v_E59E = 11;
}

void f_7390E(void) /* 0110C6: 0x7390E */
{
    v_E597 = 0xFF;
    v_E598 = 0;
    v_E599 = 0;
    v_E59A = 0;
    v_E59B = 0;
    v_E59E = 11;
}

void f_73E44(void) /* 0110C6: 0x73E44 */
{
    v_E597 = 1;
    v_E598 = 0x3C;
    v_E599 = 0;
    v_E59A = 0;
    v_E59B = 0;
    v_E59E = 11;
}

void f_73E66(void) /* 0110C6: 0x73E66 */
{
    v_E597 = 8;
    v_E59E = 7;
}

void f_741F2(void) /* 0110C6: 0x741F2 */
{
    v_E597 = 1;
    v_E59E = 7;
}

void f_74358(void) /* 0110C6: 0x74358 */
{
    b_FD1E_0 = 0;
}

void f_74732(void) /* 0110C6: 0x74732 */
{
}

void f_74734(void) /* 0110C6: 0x74734 */
{
}

void f_74C6E(void) /* 0110C6: 0x74C6E */
{
    v_E56C = 0x3F;
}

void f_75202(void) /* 0110C6: 0x75202 */
{
    b_FD26_1 = 0;
    w_FDAE = 0;
    w_FDAC = 0;
    w_FDB0 = 0;
    w_FDB2 = 0xFFFF;
    w_FB50 = 0xFFFF;
}

_near void f_75D40(void) /* 0110C6: 0x75D40 */
{
    b_FD2A_14 = 0;
    v_E539 = 3;
    v_E538 = 8;
    w_FBDE = 0;
}

void f_77396(void) /* 0110C6: 0x77396 */
{
    v_FB6B = 2;
    v_FB6C = 0x15;
    v_FB6D = 0xC8;
}

void f_773AE(void) /* 0110C6: 0x773AE */
{
}

extern uint8 v_C957, v_C97B, v_E1C2, v_C37A;
extern const uint8 c_48223, c_48201, c_48853;
extern uint8 v_E597, v_E59E;
extern uint16 w_CF04, w_F9E0;
extern bit b_FD1C_8, b_FD1A_14, b_FD84_1, b_FD82_6;
extern void f_24BD6(const uint8 *p);
extern uint8 v_C63E[];

void f_2DF92(void) /* 0110C6: 0x2DF92 */
{
    v_C957 = c_48223 >> 1;
}

void f_2DF9E(void) /* 0110C6: 0x2DF9E */
{
    v_C97B = c_48223 >> 1;
}

void f_1A39C(void) /* 0110C6: 0x1A39C */
{
    v_E1C2 = (c_48201 >> 1) + 1;
}

void f_13600(void) /* 0110C6: 0x13600 */
{
#if SW_GEN >= 0x0110C6
    b_FD1C_8 = 0;
#endif
    v_C37A = c_48853;
    b_FD1A_14 = 1;
}

void f_730E6(uint8 k) /* 0110C6: 0x730E6 */
{
    v_E597 = k;
    v_E59E = 7;
}

void f_1F6BC(void) /* 0110C6: 0x1F6BC */
{
    w_CF04++;
    w_F9E0 = 0x0168;
}

#if SW_GEN < 0x0110AB
extern const uint8 c_48194;             /* 011025: 0x48194 */
extern uint8 v_CAAE;                    /* 011025: 0xCAAE */
#endif

void f_1A254(void) /* 0110C6: 0x1A254 */
{
    f_24BD6(v_C63E);
    b_FD84_1 = b_FD82_6;
#if SW_GEN < 0x0110AB
    v_CAAE = c_48194 + 1;
#endif
}

extern const uint16 c_4873E;
extern uint16 w_F994;
extern uint16 w_E3A6, w_E3A4, w_E3E2, w_E3E0, w_E490, w_E48E, w_E4CC, w_E4CA;

/* Load a timer from calibration and clear eight state words. */
void f_744A6(void) /* 0110C6: 0x744A6 */
{
    w_F994 = c_4873E;
    w_E3A6 = 0;
    w_E3A4 = 0;
    w_E3E2 = 0;
    w_E3E0 = 0;
    w_E490 = 0;
    w_E48E = 0;
    w_E4CC = 0;
    w_E4CA = 0;
}

extern bit b_FD42_8, b_FD10_8;
extern uint8 v_FAB5;
extern uint16 w_F9C4;
extern const uint8 c_48193, c_48192, c_48334;

/* Set the delayed switch flag and its timer when the input exceeds the
 * threshold selected by b_FD42_8. */
void f_13210(void) /* 0110C6: 0x13210 */
{
    if (b_FD42_8) {
        if (v_FAB5 > c_48193) {
            b_FD10_8 = 1;
            w_F9C4 = c_48334;
        }
    } else if (v_FAB5 > c_48192) {
        b_FD10_8 = 1;
        w_F9C4 = c_48334;
    }
}

extern uint16 f_60562(uint16 a, uint16 b);                  /* 0110C6: 0x60562 */
extern uint16 mulfrac_u16(uint16 a, uint16 b);              /* 0110C6: 0x60578 */
extern uint16 w_E2F4;
extern uint8 v_C619;
extern const uint16 c_48658, c_487F6;

/* Compute a scaled factor from two calibration words, at least 1, and set
 * a countdown to 7. */
void f_1D6DE(void) /* 0110C6: 0x1D6DE */
{
    w_E2F4 = mulfrac_u16(f_60562(c_48658, 0x0800), c_487F6);
    if (w_E2F4 == 0)
        w_E2F4 = 1;
    v_C619 = 7;
}

extern bit b_FDA8_4, b_FD62_9, b_FD62_10;
extern uint16 w_F982;
extern uint8 v_C42E;
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern const uint8 c_48C83[];
extern const uint16 c_4B3D0[];

/* Refresh a curve value from engine speed when the request flag is set
 * or the stored value is zero. */
void f_3DD6E(void) /* 0110C6: 0x3DD6E */
{
    if ((b_FDA8_4 && w_F982 == 0) || b_FD62_9) {
        b_FD62_9 = 0;
        b_FD62_10 = 0;
        f_60882((uint16)c_48C83, v_C42E);
        w_F982 = f_609D8((uint16)c_4B3D0);
    }
}

extern bit b_FD6C_2, b_FD6C_12, b_FD6C_13, b_FD0C_0, b_FD0A_13;
extern uint16 w_FA00, w_F9B6, w_F9BC;
extern const uint8 c_4835E;
extern const uint16 c_4873C;
extern void f_3DD6E(void);              /* 0110C6: 0x3DD6E */

/* Start a catalyst diagnosis phase on request, otherwise refresh the curve value. */
void f_3DF2A(void) /* 0110C6: 0x3DF2A */
{
    if (b_FD6C_2) {
        b_FD6C_2 = 0;
#if SW_GEN >= 0x0110AB
        b_FD0C_0 = 1;
        b_FD0A_13 = 1;
        w_FA00 = c_4835E;
#endif
        if (!b_FD6C_12) {
            b_FD6C_13 = 1;
            w_F9B6 = c_4873C;
            w_F9BC = c_4873C;
        }
    } else
        f_3DD6E();
}

extern bit b_FD6C_8, b_FD6C_6, b_FD6C_0, b_FD6C_1, b_FD6C_10, b_FD6C_11, b_FD6C_15;
extern bit b_FD76_9, b_FDA6_9, b_FDA8_9;
extern uint16 w_F970, w_CEA4, w_F9C0, w_F9BE, w_F9B4, w_F9B8;
extern uint8 v_C424;
extern bit b_FD3C_2;
extern const uint8 v_C1BB, v_C1BC;
extern const uint16 c_4879A;

/* Reset the catalyst diagnosis state and restart it when the load is low enough. */
void f_3DF5A(void) /* 0110C6: 0x3DF5A */
{
    if (b_FD6C_8) {
        w_CEA4 = w_F970 - w_CEA4;
        b_FD6C_8 = 0;
    }
    w_F9C0 = 0;
    w_F9BE = 0;
    b_FD6C_6 = 0;
    w_F9B4 = 0;
    b_FD6C_0 = 0;
    b_FDA8_9 = 0;
    if (!b_FD76_9)
        b_FDA6_9 = 0;
    w_F9B6 = 0;
    b_FD6C_1 = 0;
    if (b_FD6C_12)
        f_3DD6E();
    w_F9BA = 0;
    w_F9B8 = 0;
    b_FD6C_4 = 0;
    b_FD6C_5 = 0;
    if (!b_FD6C_10)
        b_FD6C_11 = 1;
    if (b_FD3C_2 && v_C424 > v_C1BC)
        goto done;
    if (b_FD3C_2 == 0 && v_C424 > v_C1BB)
        goto done;
    b_FD6C_12 = 1;
    b_FD6C_15 = 1;
done:
    w_F9BC = c_4879A;
    w_F9BA = 0;
    w_F9B8 = 0;
    b_FD6C_4 = 0;
    b_FD6C_5 = 0;
}

/* Second copy of the catalyst diagnosis reset. */
void f_3DFDA(void) /* 0110C6: 0x3DFDA */
{
    if (b_FD6C_8) {
        w_CEA4 = w_F970 - w_CEA4;
        b_FD6C_8 = 0;
    }
    w_F9C0 = 0;
    w_F9BE = 0;
    b_FD6C_6 = 0;
    w_F9B4 = 0;
    b_FD6C_0 = 0;
    b_FDA8_9 = 0;
    if (!b_FD76_9)
        b_FDA6_9 = 0;
    w_F9B6 = 0;
    b_FD6C_1 = 0;
    if (b_FD6C_12)
        f_3DD6E();
    w_F9BA = 0;
    w_F9B8 = 0;
    b_FD6C_4 = 0;
    b_FD6C_5 = 0;
    if (!b_FD6C_10)
        b_FD6C_11 = 1;
    if (b_FD3C_2 && v_C424 > v_C1BC)
        goto done;
    if (b_FD3C_2 == 0 && v_C424 > v_C1BB)
        goto done;
    b_FD6C_12 = 1;
    b_FD6C_15 = 1;
done:
    w_F9BC = c_4879A;
    w_F9BA = 0;
    w_F9B8 = 0;
    b_FD6C_4 = 0;
    b_FD6C_5 = 0;
}

extern uint16 w_D32E;

/* Advance the catalyst diagnosis state. */
void f_3DE7C(void) /* 0110C6: 0x3DE7C */
{
    if (b_FD6C_0) {
#if SW_GEN >= 0x0110AB
        if (b_FD6C_10 || b_FD6C_11) {
#endif
            b_FD6C_6 = 0;
            w_F9B4 = 0;
            b_FD6C_0 = 0;
            b_FDA8_9 = 0;
            if (!b_FD76_9)
                b_FDA6_9 = 0;
            w_F9B6 = 0;
            b_FD6C_1 = 0;
            if (b_FD6C_12)
                f_3DD6E();
            w_F9BA = 0;
            w_F9B8 = 0;
            b_FD6C_4 = 0;
            b_FD6C_5 = 0;
            if (!b_FD6C_10)
                b_FD6C_11 = 1;
            if (b_FD3C_2 && v_C424 > v_C1BC)
                goto load;
            if (b_FD3C_2 == 0 && v_C424 > v_C1BB)
                goto load;
            b_FD6C_12 = 1;
            b_FD6C_15 = 1;
        load:
            w_F9BC = c_4879A;
            return;
#if SW_GEN >= 0x0110AB
        }
        if (!b_FD6C_8) {
            b_FD6C_8 = 1;
            w_CEA4 = w_F970;
        }
        b_FD6C_0 = 0;
        return;
#endif
    }
    b_FD6C_0 = 1;
    w_F9B4 = w_D32E;
}

extern bit b_FD26_0, b_FD1A_1, b_FD00_9; /* 011025: b_FD00_9 is 0xFD1A.0 */
extern uint16 w_FD6C, w_D320, w_D324, w_E376, w_E460, w_E374, w_E45E, w_D326;
extern uint8 v_C345, v_C349, v_E409, v_E4F3;
extern const uint8 c_48293;

/* Initialize the catalyst diagnosis state. */
void f_3DCC8(void) /* 0110C6: 0x3DCC8 */
{
    w_F9B4 = 0;
    w_F9B6 = 0;
    w_F9B8 = 0;
    w_F9BA = 0;
    w_F9BC = 0;
    w_FD6C &= 0xFF88;
    b_FDA8_9 = 0;
    if (!b_FD76_9)
        b_FDA6_9 = 0;
    f_3DD6E();
#if SW_GEN >= 0x0110AB
    if (b_FD26_0 && v_C345 != 1) {
        if (b_FD6C_11)
            return;
        if (b_FD6C_12 && c_48293 != 0)
            return;
    }
    w_FD6C &= 0x0077;
#else
    w_FD6C &= 0x0177;
#endif
    w_D320 = 0;
    w_D324 = 0;
    w_E376 = 0;
    w_E460 = 0;
    v_E409 = 0;
    v_E4F3 = 0;
    w_E374 &= 0xFFFC;
    w_E45E &= 0xFFFC;
    v_C349 = 0;
    w_D326 = 0;
#if SW_GEN >= 0x0110AB
    w_F9C0 = 0;
    w_F9BE = 0;
#else
    b_FD00_9 = 0;
    b_FD1A_1 = 0;
#endif
}

extern uint16 w_FAA8, w_FAA6, w_FAAC, w_FABE, w_FAE2;
extern uint8 v_E062;
extern void f_260D4(void);              /* 0110C6: 0x260D4 */
extern void f_26208(void);              /* 0110C6: 0x26208 */
extern void f_24F80(void);              /* 0110C6: 0x24F80 */
extern void f_25F0C(void);              /* 0110C6: 0x25F0C */
extern void f_2588C(void);              /* 0110C6: 0x2588C */
extern void f_2554A(void);              /* 0110C6: 0x2554A */
extern void f_25C28(void);              /* 0110C6: 0x25C28 */

/* Scale the filtered values and run the periodic group every other pass. */
void f_262E0(void) /* 0110C6: 0x262E0 */
{
    w_FAA8 = w_FAA8 >> 6;
    w_FAA6 = w_FAA6 >> 6;
    w_FAAC = w_FAAC >> 6;
    w_FAE2 = w_FAA8 - w_FAAC + w_FABE;
    f_260D4();
    f_26208();
    f_24F80();
    if (v_E062 != 0) {
        v_E062--;
        return;
    }
    v_E062 = 1;
    f_25F0C();
    f_2588C();
    f_2554A();
    f_25C28();
}

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y);                   /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern uint8 v_C186, v_C196, v_C197, v_C425;
extern uint16 w_CF28;
extern const uint8 c_48E04[], c_488C8[], c_4E18F[], c_4E19F[];
extern bit b_FD4A_7, b_FD4A_8, b_FD4A_0, b_FD4A_1;

/* Look up the load-dependent factors. */
void f_71164(void) /* 0110C6: 0x71164 */
{
    v_C186 = v_C424;
    w_CF28 = 0;
    f_60882((uint16)c_48E04, v_C425);
    f_608CA((uint16)c_488C8, v_C424);
    v_C196 = f_60A0C((uint16)c_4E18F);
    if (b_FD4A_7) {
        f_60882((uint16)c_488C8, v_C424);
        v_C197 = f_609A4((uint16)c_4E19F);
    }
    b_FD4A_8 = 1;
    b_FD4A_0 = 1;
    b_FD4A_1 = 1;
}

extern uint8 v_C442;
extern uint16 w_E08E, w_F9A8;
extern const uint8 c_483F7, c_483C2, c_483C3;
extern const uint16 c_48762;
extern bit b_FD42_3, b_FD42_8, b_FD44_8, b_FD44_9, b_FD44_10;

/* Time the load condition and set the related flags. */
void f_281CE(void) /* 0110C6: 0x281CE */
{
    uint8 lim;
    if (v_C442 > c_483F7) {
        w_E08E = 0;
    } else {
        w_E08E++;
        if (w_E08E >= c_48762) {
            if (b_FD42_3)
                lim = c_483C2;
            else
                lim = c_483C3;
            if (!b_FD42_8 && lim < v_C424) {
                b_FD44_8 = 1;
                b_FD44_9 = 1;
                b_FD44_10 = 1;
                return;
            }
            w_E08E = c_48762;
        }
    }
    w_F9A8 = 1;
}

extern uint8 v_F7A1, v_F81F, v_F820, v_F821, v_E207, v_E193;
extern void f_1D226(void);              /* 0110C6: 0x1D226 */

/* Fill the diagnostic reply for the selected mode. */
void f_1CBBE(void) /* 0110C6: 0x1CBBE */
{
    switch (v_F7A1) {
    case 1:
        if (!b_FD42_3) {
            v_F81F = 5;
            v_F820 = 0xA0;
            v_F821 = v_E207;
            return;
        }
        f_1D226();
        return;
    case 2:
        v_F81F = 5;
        v_F820 = 0xA0;
        v_F821 = v_E193;
        return;
    default:
        f_1D226();
        return;
    }
}

#if SW_GEN >= 0x0110AB
extern bit b_FD6C_14, b_FD8E_11, b_FD8E_12;
extern const uint8 c_48293, c_4831D;
extern uint8 v_C345, v_C349;
extern uint16 w_D330;
extern const uint16 c_48742, c_48744;
extern void f_3DD48(void);              /* 0110C6: 0x3DD48 */

/* Secondary air valve and pump control step
 * (counterpart of MS43 sa_valve_pump_ctrl_step). */
void f_3DD9A(void) /* 0110C6: 0x3DD9A */
{
    if (b_FD6C_1) {
        if (b_FD6C_12 && (c_48293 != 0 || v_C345 == 1))
            f_3DD6E();
        w_F9B6 = 0;
        b_FD6C_1 = 0;
        if (b_FD6C_10 || b_FD6C_11) {
            b_FD6C_6 = 0;
            w_F9B4 = 0;
            b_FD6C_0 = 0;
            b_FDA8_9 = 0;
            if (!b_FD76_9)
                b_FDA6_9 = 0;
            w_F9B6 = 0;
            b_FD6C_1 = 0;
            if (b_FD6C_12)
                f_3DD6E();
            w_F9BA = 0;
            w_F9B8 = 0;
            b_FD6C_4 = 0;
            b_FD6C_5 = 0;
            if (!b_FD6C_10)
                b_FD6C_11 = 1;
            if (b_FD3C_2 && v_C424 > v_C1BC)
                goto done;
            if (b_FD3C_2 == 0 && v_C424 > v_C1BB)
                goto done;
            b_FD6C_12 = 1;
            b_FD6C_15 = 1;
        done:
            w_F9BC = c_4879A;
            w_F9BA = 0;
            w_F9B8 = 0;
            b_FD6C_4 = 0;
            b_FD6C_5 = 0;
        } else if (!b_FD6C_8) {
            b_FD6C_8 = 1;
            w_CEA4 = w_F970;
        }
    } else if (b_FD6C_2) {
        b_FD6C_1 = 1;
        w_F9B6 = w_D330;
        f_3DD48();
        if (!b_FD8E_12 && !b_FD8E_11) {
            w_F9BA = c_48744;
            w_F9B8 = c_48742;
        }
    } else {
        f_3DD6E();
        if (!b_FD6C_14 && v_C349 < c_4831D) {
            b_FD6C_12 = 1;
            b_FD6C_15 = 1;
        }
    }
}
#endif

extern uint8 v_C42E, v_C344, v_C346;
extern const uint8 c_482E3, c_482E4, c_48180, c_483DB;
extern uint16 w_FA48, w_D328, w_D32A, w_D32C, w_FD6C, w_E376, w_E460;
extern const uint16 c_4868A;
extern bit b_FD02_10, b_FDA8_4, b_FD8E_11, b_FD8E_12;
extern volatile uint8 DPP1_FF1C, DPP3_FF1E;

/* Secondary air diagnosis state step. */
void f_3D340(void) /* 0110C6: 0x3D340 */
{
    uint8 on;

    if (v_C42E > c_482E3) {
        if (v_C344 != 0xFF)
            v_C344++;
    } else
        v_C344 = 0;
    if (b_FD6C_6) {
    if (v_C345 != 1) {
        if (v_C344 <= c_482E4 && w_FA48 <= c_4868A && !b_FD02_10 &&
            v_C346 < c_48180 && !b_FD8E_11)
            on = DPP3_FF1E;
        else
            on = DPP1_FF1C;
    } else {
        if (b_FD3C_2 && v_C424 > c_483DB)
            on = DPP3_FF1E;
        else
            on = DPP1_FF1C;
    }
    if (on != 0) {
        #if SW_GEN >= 0x0110AB
        if ((!b_FD8E_12 && b_FDA8_4) || (b_FD6C_0 && b_FD3C_2)) {
#else
        if ((!b_FD8E_12 && b_FD6C_1) || (b_FD6C_0 && b_FD3C_2)) {
#endif
            b_FDA8_9 = 1;
            if (!b_FD76_9)
                b_FDA6_9 = 1;
        } else {
            b_FDA8_9 = 0;
            if (!b_FD76_9)
                b_FDA6_9 = 0;
        }
        if (b_FD8E_12 || b_FD8E_11 || v_C345 == 1) {
            w_F9BA = 0;
            w_F9B8 = 0;
            b_FD6C_4 = 0;
            b_FD6C_5 = 0;
        }
    } else {
        b_FD6C_6 = 0;
        w_F9B4 = 0;
        b_FD6C_0 = 0;
        b_FDA8_9 = 0;
        if (!b_FD76_9)
            b_FDA6_9 = 0;
        w_F9B6 = 0;
        b_FD6C_1 = 0;
        if (b_FD6C_12)
            f_3DD6E();
        w_F9BA = 0;
        w_F9B8 = 0;
        b_FD6C_4 = 0;
        b_FD6C_5 = 0;
        if (!b_FD6C_10)
            b_FD6C_11 = 1;
        if (b_FD3C_2 && v_C424 > v_C1BC)
            goto setreq;
        if (b_FD3C_2 == 0 && v_C424 > v_C1BB)
            goto setreq;
        b_FD6C_12 = 1;
        b_FD6C_15 = 1;
    setreq:
        w_F9BC = c_4879A;
        if (b_FD6C_13 && !b_FD6C_1) {
            w_F9B6 = 0;
            w_F9BC = 0;
            f_3DD6E();
            b_FD6C_13 = 0;
        }
        b_FD6C_12 = 1;
        b_FD6C_15 = 1;
    }
    } else {
        b_FDA8_9 = 0;
        if (!b_FD76_9)
            b_FDA6_9 = 0;
        if (b_FD6C_12)
            f_3DD6E();
    }
    if (v_C345 == 1 && b_FD6C_12 && b_FD6C_11) {
        v_C345 = 2;
        w_D328 = w_E376;
        w_D32A = w_E460;
        w_D32C = w_FD6C;
    }
}

extern const uint8 c_48287, c_4828C, c_4828A, c_48288, c_4828E, c_4828F;
extern uint8 v_E516;
extern bit b_FD04_0, b_FD04_1, b_FD04_2, b_FD04_8, b_FD04_9, b_FD04_10, b_FD04_11, b_FD04_12, b_FD04_13, b_FD04_14;
extern bit b_FD06_1, b_FD42_3, b_FD04_15, b_FD06_0, b_FD02_10;
extern void f_1324C(void);
extern void f_145A2(void);
extern void f_14600(void);
extern void f_14666(void);
extern void f_146CC(void);
extern void f_11A6C(void);

/* Apply the coding variant calibration bytes to the configuration bits. */
#if SW_GEN >= 0x0110AB
void f_133FA(void) /* 0110C6: 0x133FA */
{
    switch (c_48287) {
    case 0:
        if (!b_FD02_10) {
            b_FD04_9 = 1;
            b_FD04_13 = 1;
            b_FD04_8 = 1;
        }
        f_1324C();
        break;
    case 1:
        if (!b_FD02_10) {
            b_FD04_10 = 1;
            b_FD04_14 = 1;
            b_FD04_8 = 1;
        }
        f_1324C();
        break;
    case 2:
        v_E516 = 1;
        b_FD42_3 = 1;
        b_FD04_11 = 1;
        break;
    default:
        v_E516 = 2;
        b_FD42_3 = 1;
        b_FD04_12 = 1;
        break;
    }
    switch (c_4828C) {
    case 0:
        b_FD04_15 = 0;
        b_FD06_0 = 1;
        break;
    case 2:
        b_FD04_15 = 1;
        b_FD06_0 = 0;
        break;
    case 3:
        b_FD04_15 = 1;
        b_FD06_0 = 1;
        break;
    default:
        b_FD04_15 = 0;
        b_FD06_0 = 0;
        break;
    }
    if (c_4828A == 0)
        b_FD04_0 = 0;
    else
        b_FD04_0 = 1;
    if (c_48288 == 0)
        b_FD04_1 = 0;
    else
        b_FD04_1 = 1;
    if (c_4828E == 0)
        b_FD04_2 = 0;
    else
        b_FD04_2 = 1;
#if SW_GEN >= 0x0110C6
    if (c_4828F == 0)
        b_FD06_1 = 0;
    else
        b_FD06_1 = 1;
#endif
    f_145A2();
    f_14600();
    f_14666();
    f_146CC();
    f_11A6C();
}
#else
extern bit b25_FD5E_0, b25_FD5E_1, b25_FD02_8, b25_FD02_9, b25_FD02_10, b25_FD02_11;
extern const uint8 c25_48265, c25_48266, c25_48267, c25_48268, c25_48269, c25_4826A;
void f_133FA(void) /* 0110C6: 0x133FA */
{
    switch (c25_48265) {
    case 0:
        if (!b_FD02_10) {
            b_FD04_9 = 1;
            b_FD04_13 = 1;
            b_FD04_8 = 1;
        }
        f_1324C();
        break;
    case 1:
        if (!b_FD02_10) {
            b_FD04_10 = 1;
            b_FD04_14 = 1;
            b_FD04_8 = 1;
        }
        f_1324C();
        break;
    case 2:
        v_E516 = 1;
        b_FD42_3 = 1;
        b_FD04_11 = 1;
        break;
    default:
        v_E516 = 2;
        b_FD42_3 = 1;
        b_FD04_12 = 1;
        break;
    }
    switch (c25_48269) {
    case 0:
        b25_FD5E_1 = 1;
        b25_FD5E_0 = 1;
        break;
    case 2:
        break;
    case 3:
        b25_FD5E_1 = 1;
        break;
    default:
        b25_FD5E_0 = 1;
        break;
    }
    if (c25_48268 == 0)
        b25_FD02_8 = 0;
    else
        b25_FD02_8 = 1;
    if (c25_48266 == 0)
        b25_FD02_9 = 0;
    else
        b25_FD02_9 = 1;
    if (c25_4826A == 0)
        b25_FD02_10 = 0;
    else
        b25_FD02_10 = 1;
    f_145A2();
    f_14600();
    f_14666();
    f_146CC();
    f_11A6C();
    if (c25_48267 != 0)
        b25_FD02_11 = 1;
}
#endif

extern bit b_FD36_6;
extern uint8 v_C1C9;
extern const uint8 c_48410, c_4841A;

void f_32EBA(uint8 *p) /* 0110C6: 0x32EBA */
{
#if SW_GEN >= 0x0110AB
    if (!b_FD36_6 && v_C1C9 == 5 && (p[0xCA] > c_48410 || p[0xCA] < c_4841A))
#else
    if (!b_FD36_6 && v_C1C9 == 5 && (p[0xBF] > c_48410 || p[0xBF] < c_4841A))
#endif
        b_FD36_6 = 1;
}

extern uint8 v_C442, v_C204, v_C425, v_C202;
extern uint16 w_FA48;
extern const uint8 c_4842B, c_48370;
extern const uint16 c_48688;

void f_3F736(void) /* 0110C6: 0x3F736 */
{
    if (v_C442 > c_4842B && w_FA48 > c_48688) {
        if (v_C204 >= c_48370) {
            if (v_C425 < v_C202)
                v_C202 = v_C425;
        } else
            v_C204++;
    } else
        v_C204 = 0;
}

#if SW_GEN >= 0x0110AB
extern bit b_FDA0_5, b_FD04_3, b_FDA0_1, b_FD02_11, b_FD02_12, b_FD02_13;
extern bit b_FD42_0, b_FDA0_4, b_FD02_14, b_FD02_15, b_FD42_2, b_FD8C_15, b_FD14_4;
extern bit b_FD84_4, b_FD08_4, b_FD72_3, b_FD72_11;
extern uint8 v_C17A, v_C17B, v_C17C, v_C442;
extern uint16 w_FA5C, w_E074, w_E076, w_E078, w_E1BA;
extern const uint8 c_48314;
extern uint16 mulfrac_u16(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);
extern uint16 add_u16_sat(uint16 a, uint16 b);

/* Debounce three input bits, then filter w_FA5C and store the change in w_E1BA. */
void f_1FE26(void) /* 0110C6: 0x1FE26 */
{
    uint16 prev;

    b_FD02_12 = b_FDA0_5 ^ b_FD04_3;
    if (b_FDA0_1 ^ b_FD02_11) {
        if (v_C17A >= 4) {
            b_FD02_11 = b_FDA0_1;
            v_C17A = 0;
        } else
            v_C17A++;
    } else
        v_C17A = 0;
    if (b_FD02_12 ^ b_FD02_13) {
        if (v_C17B >= 4) {
            b_FD02_13 = b_FD02_12;
            v_C17B = 0;
        } else
            v_C17B++;
    } else
        v_C17B = 0;
    if ((!b_FD42_0 & b_FDA0_4) != b_FD02_14) {
        if (v_C17C >= 4) {
            b_FD02_14 = (!b_FD42_0 & b_FDA0_4);
#if SW_GEN >= 0x0110C6
            b_FD02_15 = 1;
#endif
            v_C17C = 0;
        } else
            v_C17C++;
    } else
        v_C17C = 0;
    prev = w_FA5C;
    if (!b_FD42_2 || b_FD8C_15 || b_FD14_4) {
        if (b_FD84_4) {
            b_FD08_4 = 1;
            w_FA5C = 0;
            v_C442 = 0;
        } else
            w_FA5C = (uint16)v_C442 << 7;
        w_E074 = w_FA5C;
    } else {
        w_E076 = div_frac_u16_sat(1, c_48314 + 1);
        w_E078 = div_frac_u16_sat(c_48314 - 1, c_48314 + 1);
        w_FA5C = add_u16_sat(mulfrac_u16(w_E072, w_E076),
                             add_u16_sat(mulfrac_u16(w_E074, w_E076), mulfrac_u16(prev, w_E078)));
        w_E074 = w_E072;
    }
    w_E1BA = f_601CC(w_FA5C, prev);
    b_FD72_3 = !b_FD72_11;
}
#endif

extern const uint8 c_52154[];                               /* 0110C6: 0x52154 */
extern const uint8 c_52199[];                               /* 0110C6: 0x52199 */

/* Find the index of code x in the active fault-code lookup table, or 0xFF. */
uint8 f_3BB70(uint8 x) /* 0110C6: 0x3BB70 */
{
    uint8 i;

    if ((c_52199[(uint16)x << 4] & 0x60) != 0) {
        for (i = 0; c_52154[i] != x && i != 0xFF; i++)
            ;
    } else {
        i = 0xFF;
    }
    return i;
}

extern uint16 f_60148(uint16 a, uint16 b);                  /* 0110C6: 0x60148 */
extern uint16 f_60174(uint16 a, uint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_6085A(uint16 x, uint16 hi, uint16 lo);      /* 0110C6: 0x6085A */
extern const uint16 c_48668, c_4866A;

/* Combine two signed-offset 16-bit inputs with saturation and clamp to [c_48668, c_4866A]. */
uint16 f_3171C(uint16 a, uint16 b) /* 0110C6: 0x3171C */
{
    return f_6085A(f_60174(0x8000, f_60148(a + 0x8000, b + 0x8000)), c_4866A, c_48668);
}

extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 w_F982;
extern const uint8 c_48C83[], c_4B3CA[];
extern bit b_FD62_9, b_FDA8_4;

/* Reload timer w_F982 from temperature curve c_4B3CA when expired and b_FDA8_4 is clear. */
void f_3DD48(void) /* 0110C6: 0x3DD48 */
{
    if (!b_FDA8_4 && w_F982 == 0) {
        b_FD62_9 = 1;
        f_60882((uint16)c_48C83, v_C42E);
        w_F982 = f_609D8((uint16)c_4B3CA);
    }
}

extern uint16 f_60578(uint16 a, uint16 b);                  /* 0110C6: 0x60578 */
extern uint16 w_E226, w_E248;

/* Multiply x by w_E226 via f_60578, store in w_E248, and saturate to 12 bits (0x0FFF). */
uint16 f_17128(uint16 x) /* 0110C6: 0x17128 */
{
    w_E248 = f_60578(x, w_E226);
    if (w_E248 >= 0x1000)
        return 0x0FFF;
    return w_E248;
}

/* 0x73294 (8 B) */

void f_73294(void) /* 0110C6: 0x73294 */
{
    v_E59E = 5;
}

/* 0x1D0A6 (28 B) */
extern void (*fl_03BE4)(void);
extern bit b_FD3C_0;

void f_1D0A6(void) /* 0110C6: 0x1D0A6 */
{
    if (b_FD3C_0)
        fl_03BE4();
    else
        f_1D216();
}

/* 0x24BD6 (30 B) */
extern volatile uint16 w_FD82;
extern volatile uint8 v_FD82;
extern bit b_FD82_5, b_FD82_6, b_FD82_7;

void f_24BD6(uint8 *p) /* 0110C6: 0x24BD6 */
{
    w_FD82 = *p;
    if (b_FD82_5) {
        p[1] = 0;
        b_FD82_7 = 1;
        b_FD82_6 = 0;
        *p = (uint8)w_FD82;
    }
}

/* 0x170C8 (34 B) */
extern const uint8 c_48A1F[], c_48D59[], c_4BDFA[];
extern uint8 v_FA45;
extern void f_60AA4(uint16 tbl);            /* 0110C6: 0x60AA4 */

void f_170C8(void) /* 0110C6: 0x170C8 */
{
    f_60882((uint16)c_48A1F, v_C42E);
    f_608CA((uint16)c_48D59, v_FA45);
    f_60AA4((uint16)c_4BDFA);
}

#if SW_GEN >= 0x0110AB
extern bit b_FD42_3, b_FD86_4, b_FD86_6, b_FD0C_6, b_FD0C_7, b_FD0C_8, b_FD0C_9;
extern bit b_FD0C_10, b_FD0C_12, b_FD0C_13, b_FD0C_14, b_FD0C_15;
extern bit b_FD0E_9, b_FD0E_10, b_FD26_3, b_FD26_9, b_FDA4_12, b_FDA4_13;
extern volatile bit P8_FFD4_4, P8_FFD4_5, CC16IC_F160_6;
extern volatile uint16 CCM4_FF22;
extern uint8 v_C1C0, v_C1C4, v_C37C, v_CF40, v_CF42, v_CF43, v_CF4A, v_CF4C, v_CF4D;
extern uint16 w_CF3C, w_CF46, w_E33C, w_E426, w_F9E2, w_F9EC;

void f_36168(void) /* 0110C6: 0x36168 */
{
    if (!b_FD42_3)
        return;
    if (b_FD86_4 || b_FD86_6) {
        b_FD0C_7 = 1;
        return;
    }
    if (!b_FD0C_7)
        return;
    v_C1C0 = 0;
    v_C37C = 0;
    b_FD0C_6 = 0;
    b_FD0C_7 = 0;
    b_FD0E_9 = 0;
    b_FD0C_12 = 0;
    b_FD0C_10 = 0;
    b_FD0C_9 = 0;
    b_FD0C_8 = 0;
    b_FD0E_10 = 0;
    v_C1C4 = 0;
    b_FD26_3 = 0;
    b_FDA4_12 = 0;
    P8_FFD4_4 = 1;
    v_CF40 = 0;
    v_CF42 = 0;
    v_CF43 = 0;
    w_CF3C = 0;
    w_E33C &= 0xFFDF;
    w_F9EC = 0;
    w_F9E2 = 0;
    _bfld(CCM4_FF22, 0x000F, 0x0000);
    CC16IC_F160_6 = 0;
    CC16IC_F160_6 = 0;
    b_FDA4_12 = 0;
    P8_FFD4_4 = 1;
    b_FDA4_13 = 0;
    P8_FFD4_5 = 1;
    b_FD0C_15 = 0;
    b_FD0C_14 = 0;
    b_FD0C_13 = 0;
    b_FD26_9 = 0;
    b_FDA4_13 = 0;
    P8_FFD4_5 = 1;
    v_CF4A = 0;
    v_CF4C = 0;
    v_CF4D = 0;
    w_CF46 = 0;
    w_E426 &= 0xFFDF;
}
#else
extern bit b25_FD34_3, b25_FD7A_3, b25_FD7A_5;
extern bit b25_FF10_6, b25_FD04_6, b25_FD04_7, b25_FD04_8, b25_FD04_9, b25_FD04_10, b25_FD04_12, b25_FD04_13, b25_FD04_14, b25_FD04_15;
extern bit b25_FD06_8, b25_FD06_9, b25_FD1A_12, b25_FD1C_2, b25_FD96_12, b25_FD96_13;
extern volatile bit P8_FFD4_4, P8_FFD4_5, CC16IC_F160_6;
extern volatile uint16 CCM4_FF22;
extern uint8 v25_CA42, v25_E072, v25_CA46, v25_C3AC, v25_C3AE, v25_C3AF, v25_C3B6, v25_C3B8, v25_C3B9;
extern uint16 w25_C3A8, w25_C3B2, w25_E1AE, w25_E280, w25_E448, w25_E45C;

void f_36168(void) /* 0110C6: 0x36168 */
{
    if (!b25_FD34_3)
        return;
    if (b25_FD7A_3 || b25_FD7A_5) {
        b25_FD04_7 = 1;
        return;
    }
    if (!b25_FD04_7)
        return;
    v25_CA42 = 0;
    v25_E072 = 0;
    b25_FD04_6 = 0;
    b25_FD04_7 = 0;
    b25_FD06_8 = 0;
    b25_FD04_12 = 0;
    b25_FD04_10 = 0;
    b25_FD04_9 = 0;
    b25_FD04_8 = 0;
    b25_FD06_9 = 0;
    v25_CA46 = 0;
    b25_FD1A_12 = 0;
    b25_FD96_12 = 0;
    P8_FFD4_4 = 1;
    v25_C3AC = 0;
    v25_C3AE = 0;
    v25_C3AF = 0;
    w25_C3A8 = 0;
    w25_E1AE &= 0xFFDF;
    w25_E45C = 0;
    w25_E448 = 0;
    _bfld(CCM4_FF22, 0x000F, 0x0000);
    CC16IC_F160_6 = 0;
    b25_FD96_12 = 0;
    P8_FFD4_4 = 1;
    b25_FD96_13 = 0;
    P8_FFD4_5 = 1;
    b25_FD04_15 = 0;
    b25_FD04_14 = 0;
    b25_FD04_13 = 0;
    b25_FD1C_2 = 0;
    b25_FD96_13 = 0;
    P8_FFD4_5 = 1;
    v25_C3B6 = 0;
    v25_C3B8 = 0;
    v25_C3B9 = 0;
    w25_C3B2 = 0;
    w25_E280 &= 0xFFDF;
}
#endif

#if SW_GEN < 0x0110AB
extern uint8 v25_E044, v25_E047, v25_E049, v25_E06A, v25_E0EF, v25_C1EF, v25_C1F1, v25_CA3F, v25_F9EF, v25_F9F0;
extern uint8 v25_F73B;
extern uint16 w25_C16E, w25_C942, w25_C9F0, w25_E3FA, w25_E3FE, w25_E416, w25_E418, w25_E41A;
extern uint16 w25_F956, w25_F958, w25_F95A, w25_F95C;
extern volatile uint16 w25_F95E, w25_F960, w25_F962, w25_F964;
extern volatile uint16 w25_C1F0;
extern const uint8 c25_48171, c25_482EB, c25_482EC, c25_48325, c25_48333, c25_483B2;
extern const uint8 c25_48A66[], c25_48A72[], c25_4D9E2[];
extern const uint16 c25_485AA, c25_485AC;
extern bit b25_FD02_9, b25_FD08_5, b25_FD08_6, b25_FD08_11, b25_FD08_13, b25_FD08_14;
extern bit b25_FD0C_10, b25_FD18_2, b25_FD2E_0, b25_FD2E_1;
extern bit b25_FD60_1, b25_FD60_2, b25_FD60_4, b25_FD60_5, b25_FD60_10, b25_FD60_11, b25_FD60_12, b25_FD60_14, b25_FD60_15;
extern bit b25_FD74_2, b25_FD82_10, b25_FD82_11, b25_FD98_14, b25_FD9A_14;
extern void f_3A2F2(void); /* 0110C6: 0x3A2F2 */
extern void f_3DD48(void); /* 0110C6: 0x3DD48 */
extern void f_3DD6E(void); /* 0110C6: 0x3DD6E */
extern void f_60882(uint16 tab, uint8 x); /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y); /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map); /* 0110C6: 0x60A0C */
extern uint8 f_601F8(uint8 a, uint8 b); /* 0110C6: 0x601F8 */

bit f_12478(void) /* 0110C6: f_12478 */
{
    return (v25_F73B == 0 || v25_F73B == 5) && v25_E047 == 0;
}

bit f_994BE(void) /* v25 124BE */
{
    return b25_FD18_2 && v25_E044 < c25_48171;
}

bit f_124D4(void) /* 0110C6: f_124D4 */
{
    if ((v25_F73B == 0 || v25_F73B == 5) && v25_E047 == 0 && w25_C9F0 > 0) {
        w25_C9F0--;
        return 1;
    }
    w25_C9F0 = 0;
    return 0;
}

void f_12F00(void) /* 0110C6: f_12F00 */
{
    w25_E3FA = 0;
    v25_F9F0 = 0;
    b25_FD08_13 = 1;
    b25_FD08_11 = 0;
    v25_F9EF = 0;
}

void f_12F12(void) /* 0110C6: f_12F12 */
{
    w25_E3FA = 0;
    b25_FD08_13 = 1;
    b25_FD08_11 = 0;
    v25_F9EF = 0;
    if (c25_48333 != 0) {
        b25_FD08_14 = 1;
        w25_E3FE = c25_48333;
    }
}

void f_2FC96(void) /* 0110C6: f_2FC96 */
{
    b25_FD08_6 = 1;
    b25_FD08_5 = 1;
    w25_F95A = w25_F956;
    w25_F95C = w25_F958;
    f_3A2F2();
    v25_E06A = v25_C1F1;
    w25_F964 = w25_C1F0;
    w25_F962 = w25_C1F0;
    w25_F960 = w25_C1F0;
    w25_F95E = w25_C1F0;
}

void f_37AA8(void) /* 0110C6: f_37AA8 */
{
    if (b25_FD60_1) {
        w25_E416 = 0;
        b25_FD60_1 = 0;
        if (b25_FD60_12)
            f_3DD6E();
        w25_E41A = 0;
        w25_E418 = 0;
        b25_FD60_4 = 0;
        b25_FD60_5 = 0;
        if (!b25_FD60_10)
            b25_FD60_11 = 1;
    } else if (b25_FD60_2) {
        b25_FD60_1 = 1;
        w25_E416 = w25_C942;
        f_3DD48();
        if (!b25_FD82_11 && !b25_FD82_10) {
            w25_E41A = c25_485AC;
            w25_E418 = c25_485AA;
        }
    } else {
        f_3DD6E();
        if (!b25_FD60_14 && v25_CA3F < c25_482EC) {
            b25_FD60_12 = 1;
            b25_FD60_15 = 1;
        }
    }
}


extern const uint8 c25_4816E;
extern bit b25_FD04_6, b25_FD06_1, b25_FD18_9, b25_FD18_10, b25_FD2E_2, b25_FD2E_3;



extern bit b25_FD06_9, b25_FD0C_14, b25_FD3C_5;

void f_25B78(void) /* v25 25B78 */
{
    b25_FD0C_14 = 0;
}

void f_2A67E(void) /* v25 2A67E */
{
    b25_FD06_9 = 1;
}

void f_3A610(void) /* v25 3A610 */
{
    b25_FD3C_5 = 0;
}
#endif

void f_24F46(uint8 *buf, uint8 len, uint8 idx) /* 0110C6: 0x24F46 */
{
    for (idx++; idx < len; idx++)
        *(buf + idx - 1) = *(buf + idx);
    *(buf + len - 1) = 0;
}

#if SW_GEN >= 0x0110AB
struct s_15AF2 {
    uint8 pad0[0x2A];
    uint16 w2A;
    uint16 w2C;
    uint8 pad1[0x89];
    uint8 bB7;
    uint8 pad2[0x0A];
    uint8 bC2;
    uint8 bC3;
};
extern struct s_15AF2 *p_E50E;
extern bit b_FD38_2;
extern void f_15B2A(uint8 x);
void f_15AF2(void) /* 0110C6: 0x15AF2 */
{
    if (b_FD38_2) {
        f_15B2A(p_E50E->bC2);
        f_15B2A(p_E50E->bB7);
    } else {
        p_E50E->bC3 = 0;
        p_E50E->w2A = p_E50E->w2C = 0;
    }
}
#else
struct s25_15AF2 {
    uint8 pad0[0x2A];
    uint16 w2A;
    uint16 w2C;
    uint8 pad1[0x7E];
    uint8 bAC;
    uint8 pad2[0x0A];
    uint8 bB7;
    uint8 bB8;
};
extern struct s25_15AF2 *p25_C3C8;
extern bit b25_FD2C_2;
extern void f_15B2A(uint8 x);
void f_15AF2(void) /* 0110C6: 0x15AF2 */
{
    if (b25_FD2C_2) {
        f_15B2A(p25_C3C8->bB7);
        f_15B2A(p25_C3C8->bAC);
    } else {
        p25_C3C8->bB8 = 0;
        p25_C3C8->w2A = p25_C3C8->w2C = 0;
    }
}
#endif

extern bit b_FD42_3, b_FD42_8, b_FD44_12, b_FD44_13, b_FD44_14;
extern bit b_FF10_6;
extern uint8 v_C442, v_C424, v_C42E, v_FA45;
extern volatile uint16 w_E090;
extern uint16 w_F9AA;
extern const uint8 c_483C2, c_483C3, c_483F7, c_482D2, c_482B3;
extern const uint16 k_48768, k_48766;

static inline bit f_28220_cond(uint8 lim)
{
    return (v_C442 <= c_483F7 && !b_FD42_8 && lim < v_C424 &&
            v_C42E < c_482D2 && v_FA45 < c_482B3);
}

void f_28220(void) /* 0110C6: 0x28220 */
{
    uint8 lim;
    if (b_FD42_3)
        lim = c_483C2;
    else
        lim = c_483C3;
    b_FF10_6 = f_28220_cond(lim);
    if (w_E090 >= k_48768 || (b_FD44_13 && !b_FF10_6)) {
        w_E090 = k_48768;
        b_FD44_13 = 0;
        b_FD44_14 = 0;
        w_F9AA = 0;
    } else {
        w_E090++;
        if (!b_FD44_13 && w_E090 >= k_48766 && b_FF10_6) {
            b_FD44_12 = 1;
            b_FD44_13 = 1;
            b_FD44_14 = 1;
        }
        w_F9AA = 1;
    }
}

extern uint16 w_F76A;
#if SW_GEN >= 0x0110C6
extern uint8 v_FFCC[];
#define COPY_SRC_HUGE ((huge_uint8 *)0x1FFCCUL)
#define COPY_SRC_BASE v_FFCC
#elif SW_GEN >= 0x0110AD
extern uint8 v_FFD0[];
#define COPY_SRC_HUGE ((huge_uint8 *)0x1FFD0UL)
#define COPY_SRC_BASE v_FFD0
#elif SW_GEN >= 0x0110AB
extern uint8 v_FFBC[];
#define COPY_SRC_HUGE ((huge_uint8 *)0x1FFBCUL)
#define COPY_SRC_BASE v_FFBC
#else
extern uint8 v25_F19E[];
#define COPY_SRC_HUGE ((huge_uint8 *)0x1F19EUL)
#define COPY_SRC_BASE v25_F19E
#endif

void f_76410(void) /* 0110C6: 0x76410 */
{
    uint8 *i;
    huge_uint8 *dst;
    huge_uint8 *src;
    src = COPY_SRC_HUGE;
    dst = (huge_uint8 *)0x0C152UL;
    for (i = COPY_SRC_BASE; i < &COPY_SRC_BASE[22]; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    w_F76A = 0x09C4;
}

void f_76452(void) /* 0110C6: 0x76452 */
{
    uint8 *i;
    huge_uint8 *dst;
    dst = (huge_uint8 *)0x0C152UL;
    for (i = COPY_SRC_BASE; i < &COPY_SRC_BASE[22]; dst++) {
        *dst = 0;
        i++;
    }
    w_F76A = 0x09C4;
}
