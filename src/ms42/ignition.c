/* ignition.c - MS42 ignition and knock control. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* f_2EC42: initialise knock control and octane adaptation
 * (counterpart of MS43 knk_ron_ad). */
extern uint16 w_E094;                   /* 0110C6: 0xE094 */
extern uint16 PW3;                      /* 0110C6: 0xFE36 */
extern uint16 w_FA8A;                   /* 0110C6: 0xFA8A */
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern uint8 v_C47A;                    /* 0110C6: 0xC47A */
extern uint8 v_C47B;                    /* 0110C6: 0xC47B */
extern uint16 w_E098;                   /* 0110C6: 0xE098 */
extern uint16 w_E096;                   /* 0110C6: 0xE096 */
extern uint8 v_C462;                    /* 0110C6: 0xC462 */
#if SW_GEN < 0x0110AB
extern uint8 v25_CD21, v25_CB09[];
extern uint16 w25_C916;
#endif
extern uint8 v_F952;                    /* 0110C6: 0xF952 */
extern uint16 w_FA7E[];                 /* 0110C6: 0xFA7E */
extern uint8 v_C464[];                  /* 0110C6: 0xC464 */
extern uint8 v_C46A[];                  /* 0110C6: 0xC46A */
extern uint8 v_C47E[];                  /* 0110C6: 0xC47E */
extern uint8 v_E555[];                  /* 0110C6: 0xE555 */
extern uint8 v_E55B[];                  /* 0110C6: 0xE55B */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint16 w_FA98;                   /* 0110C6: 0xFA98 */
extern const uint16 c_48832, c_48834;
extern const uint8 c_483D4, c_483D3, c_48317, c_48318;
extern const uint8 c_489DE[];
extern const uint16 c_4D38D[];
extern const uint8 c_48FA1[], c_48FAE[];
extern const uint16 c_52BBE[], c_52BCA[];
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern void f_60B40(uint16 a, uint8 b);                     /* 0110C6: 0x60B40 */
extern void f_60B66(uint16 a, uint8 b);                     /* 0110C6: 0x60B66 */
extern uint8 f_60BF6(uint16 map);                           /* 0110C6: 0x60BF6 */
extern uint16 f_60658(uint16 a, uint16 b);                  /* 0110C6: 0x60658 */

void f_2EC42(void) /* 0110C6: 0x2EC42 */
{
    uint16 i;
    w_E094 = 0x8000;
    PW3 = (uint16)(((uint32)0x0C81 * 0x8000) >> 16);
    f_60882((uint16)c_489DE, v_C42E);
    w_FA8A = (uint16)f_609A4((uint16)c_4D38D) << 8;
    v_C47A = v_C42E;
    v_C47B = v_FA45;
    w_E098 = c_48832;
#if SW_GEN >= 0x0110AB
    w_E096 = c_48834;
#else
    w25_C916 = c_48834;
#endif
#if SW_GEN >= 0x0110AB
    v_C462 = 0x80;
#else
    v_C462 = v25_CD21 = 0x80;
#endif
    v_F952 = 6;
    f_60B40((uint16)c_48FA1, v_C47A);
    f_60B66((uint16)c_48FAE, v_C47B);
    for (i = 0; i < 6; i++) {
        w_FA7E[i] = w_FA8A;
        v_C464[i] = 0x80;
#if SW_GEN < 0x0110AB
        v25_CB09[i] = 0x80;
#endif
        v_C46A[i] = 0;
        v_C47E[i] = 0;
        v_E555[i] = f_60BF6(c_52BBE[i]);
        v_E55B[i] = f_60BF6(c_52BCA[i]);
    }
#if SW_GEN >= 0x0110AB
    if (v_C424 < c_483D4)
        w_FA98 = f_60658(w_FA98, (uint16)c_48317 << 1);
    else if (v_C424 > c_483D3)
        w_FA98 = f_60658(w_FA98, (uint16)c_48318 << 1);
#endif
}

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern uint16 f_6085A(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6085A */
extern uint8 v_C422, v_C424, v_C42E, v_E53C, v_C608;
#if SW_GEN >= 0x0110C6
extern uint16 w_FBE0, w_FBE2, w_FBE4, w_FBE6;
#else
extern uint16 w_FBE0, w_FBE2, w_FBE4;
extern volatile uint16 w_FBE6;
#endif
extern uint16 w_FA9A[], w_FC08[];
extern const uint8 c_48C87[], c_488C8[], c_4CF00[], c_4818B, c_483C8, c_483BC, c_483C7, c_483BB, c_482D4, c_48439;
extern const uint16 c_4B3D6[], c_4B3E6[];
extern const uint16 c_48814, c_48816;
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD02_10, b_FD84_2, b_FD2C_0, b_FD56_8;

/* Ignition timing correction setup. */
void f_2643E(void) /* 0110C6: 0x2643E */
{
    uint16 i;

    f_60882((uint16)c_48C87, v_C422);
    w_FBE0 = f_609D8((uint16)c_4B3D6);
#if SW_GEN >= 0x0110C6
    if (b_FD3C_0 || b_FD3C_1) {
        if (!b_FD02_10 && !b_FD84_2 && v_C424 >= c_483C8 && v_C424 <= c_483BC) {
            b_FD2C_0 = 1;
            f_60882((uint16)c_48C87, v_C422);
            w_FBE6 = f_609D8((uint16)c_4B3E6);
            w_FBE4 = c_4818B;
            f_60882((uint16)c_488C8, v_C424);
            v_E53C = f_609A4((uint16)c_4CF00);
        } else {
            b_FD2C_0 = 0;
            v_E53C = 0;
            w_FBE6 = 0;
            w_FBE4 = 0;
        }
    } else if (b_FD3C_2 && v_C42E < c_482D4) {
        if (!b_FD02_10 && !b_FD84_2 && v_C424 >= c_483C7 && v_C424 <= c_483BB) {
            b_FD2C_0 = 1;
            f_60882((uint16)c_48C87, v_C422);
            w_FBE6 = f_609D8((uint16)c_4B3E6);
            w_FBE4 = c_4818B;
            v_E53C = 0xFF;
        } else {
            b_FD2C_0 = 0;
            v_E53C = 0;
            w_FBE6 = 0;
            w_FBE4 = 0;
        }
    } else {
        b_FD2C_0 = 0;
        v_E53C = 0;
        w_FBE6 = 0;
        w_FBE4 = 0;
    }
#else
    w_FBE6 = f_609D8((uint16)c_4B3E6);
    w_FBE4 = c_4818B;
    if (v_C424 < c_483C8 && !b_FD02_10)
        b_FD2C_0 = 1;
    else
        b_FD2C_0 = 0;
#endif
    if (b_FD02_10)
        w_FBE2 = 0x8000;
    else
        w_FBE2 = 0xA000;
    v_C608 = c_48439 * 6;
    b_FD56_8 = 0;
    w_FA9A[0] = w_FC08[0] = 0x8000;
    for (i = 1; i < 6; i++) {
        ((uint8 *)w_FA9A)[i * 2] = 0;
        w_FC08[i] = f_6085A(w_FA9A[i], c_48816, c_48814);
    }
}

extern uint16 w_FD56, w_FA62, w_FA7A, w_FA7C, w_E07C, w_E07E, w_E082;
extern uint8 v_C461, v_C459, v_C45A, v_C45B;

/* Reset the knock control words and bytes to their neutral values. */
void f_26BAA(void) /* 0110C6: 0x26BAA */
{
    w_FD56 = 0;
    w_FA62 = 0x8000;
    v_C461 = 0x80;
    v_C459 = 0x80;
    v_C45A = 0x80;
    v_C45B = 0x80;
    w_E07E = w_E07C = w_FA7C = w_FA7A = 0x8000;
    v_C462 = 0x80;
#if SW_GEN >= 0x0110AB
    w_E082 = 0x8000;
#endif
}

#include "fltrep.h"

extern uint8 v_FA7F[];                  /* 0110C6: 0xFA7F */
extern uint8 v_FA8B;                    /* 0110C6: 0xFA8B */
extern uint8 v_CE46;                    /* 0110C6: 0xCE46 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern const uint8 c_481A6, c_481EB, c_4823A, c_4823B, c_4823C, c_482FC, c_48441, c_48442;
extern const uint8 c_4E8C1[];
extern const uint8 c_52558[], c_52568[];
extern bit b_FD10_4, b_FD10_5, b_FD10_6, b_FD26_0, b_FD28_3, b_FD28_4;
extern bit b_FD3C_0, b_FD3C_1, b_FD46_2, b_FD46_11, b_FD82_6, b_FD8A_12, b_FD8A_13;
extern uint16 f_60174(uint16 a, sint16 b);                  /* 0110C6: 0x60174 */
extern void fmon_report_tstinit(struct fmon *rec, const uint8 *cfg, uint8 k1, uint8 k2); /* 0110C6: 0x24548 */

/* Knock sensor background-level adaptation, PW3 gain update, and bank fault reporting. */
#if SW_GEN < 0x0110AB
extern uint8 v25_CD21;
extern uint16 w25_C916;
extern sint8 s25_CAFC;
extern bit b25_FD38_10, b25_FD38_11;
extern bit b25_FD78_9, b25_FD78_10, b25_FD78_11, b25_FD78_14, b25_FD78_15;
extern bit b25_FD7A_0, b25_FD7A_1, b25_FD7A_2;
#endif

void f_2F916(void) /* 0110C6: 0x2F916 */
{
    uint16 i, sum;

    f_60882((uint16)c_489DE, v_C42E);
    if (!b_FD3C_0 && !b_FD3C_1 && !b_FD8A_12 && !b_FD8A_13) {
        sum = 0;
        for (i = 0; i < 6; i++)
            sum += v_FA7F[i * 2];
        sum /= 6;
        i = (sum << 7) / f_609A4((uint16)c_4D38D);
        if (i > 0xFF)
            i = 0xFF;
        sum = w_FA8A;
        i = (uint16)(((sint16)(0x80 - i) * (sint16)c_4823C) >> 3);
        w_FA8A = f_60174(w_FA8A, (sint16)i);
        if (v_FA8B > c_4823A)
            w_FA8A = (uint16)c_4823A << 8;
        else if (v_FA8B < c_4823B)
            w_FA8A = (uint16)c_4823B << 8;
    } else {
        sum = w_FA8A = 0x8000;
    }

    i = (uint16)f_609A4((uint16)c_4E8C1) * (uint16)v_FA8B;
    if (i >= 0x7FFF) {
        w_E094 = 0xFFFF;
        w_FA8A = sum;
    } else {
        w_E094 = i << 1;
    }
    PW3 = (uint16)(((uint32)w_E094 * 0x0C81) >> 16);

    sum = 0;
    for (i = 0; i < 6; i++)
        sum += v_C464[i];
#if SW_GEN >= 0x0110AB
    v_C462 = (uint8)(sum = (uint16)(uint8)(sum / 6));

    if (b_FD46_11 && !b_FD10_6) {
        if (v_C462 > c_48442) {
            w_E096 = c_48834;
            if (w_E098 == 0) {
                b_FD10_4 = 0;
                b_FD10_5 = 1;
            } else {
                w_E098--;
                b_FD10_4 = 0;
                b_FD10_5 = 0;
            }
        } else if (v_C462 < c_48441) {
            w_E098 = c_48832;
            if (w_E096 == 0) {
                b_FD10_4 = 1;
                b_FD10_5 = 0;
            } else {
                w_E096--;
                b_FD10_4 = 0;
                b_FD10_5 = 0;
            }
        } else {
            w_E096 = c_48834;
            w_E098 = c_48832;
            b_FD10_4 = 0;
            b_FD10_5 = 0;
        }
    } else {
        w_E096 = c_48834;
        w_E098 = c_48832;
        b_FD10_4 = 0;
        b_FD10_5 = 0;
    }
#else
    v_C462 = (uint8)(sum = (uint16)(uint8)(sum / 6));
    sum -= (sint16)s25_CAFC;
    if (sum > 0x80)
        sum = 0x80;
    v25_CD21 = (uint8)sum;

    if (b25_FD38_10 && b_FD46_11 && !b25_FD78_9 && !b25_FD78_10 && !b25_FD78_11 &&
        !b25_FD7A_0 && !b25_FD7A_1 && !b25_FD7A_2 && !b25_FD78_14 && !b25_FD78_15) {
        b25_FD38_11 = 1;
        if (v25_CD21 >= c_48442) {
            w25_C916 = c_48834;
            if (w_E098 == 0) {
                w_E098 = c_48832;
                if (s25_CAFC < 0)
                    s25_CAFC++;
            } else {
                w_E098--;
            }
        } else if (v25_CD21 <= c_48441) {
            w_E098 = c_48832;
            if (w25_C916 == 0) {
                w25_C916 = c_48834;
                if ((sint16)s25_CAFC > -127)
                    s25_CAFC--;
            } else {
                w25_C916--;
            }
        }
    } else {
        b25_FD38_11 = 0;
    }
#endif

    if (v_C42E > c_482FC && b_FD46_2 && !b_FD28_3 && !b_FD28_4) {
#if SW_GEN >= 0x0110C6
#define KNK_FLT_B1 60
#define KNK_FLT_B2 61
#else
#if SW_GEN >= 0x0110AB
#define KNK_FLT_B1 59
#define KNK_FLT_B2 60
#else
#define KNK_FLT_B1 61
#define KNK_FLT_B2 62
#endif
#endif
        if ((v_CE46 & 0x15) == 0x15) {
            fmon_fault_type = 2;
            FLT_REPORT4(KNK_FLT_B1, c_52558, c_481A6, c_481EB, b_FD8A_12);
        } else {
            FLT_REPORT4(KNK_FLT_B1, c_52558, c_481A6, c_481EB, b_FD8A_12);
        }
        if ((v_CE46 & 0x2A) == 0x2A) {
            fmon_fault_type = 2;
            FLT_REPORT4(KNK_FLT_B2, c_52568, c_481A6, c_481EB, b_FD8A_13);
        } else {
            FLT_REPORT4(KNK_FLT_B2, c_52568, c_481A6, c_481EB, b_FD8A_13);
        }
#undef KNK_FLT_B1
#undef KNK_FLT_B2
    }
}
