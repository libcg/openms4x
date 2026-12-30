/* o2_diag.c - MS42 per-bank post-cat O2 sensor voltage diagnostic (f_32EDE). */
#include "ms42.h"
#include "fltrep.h"

#if SW_GEN >= 0x0110C6
extern const uint8 fl_52378[], fl_52388[], fl_52408[], fl_52418[];
#define O2_CODE_B1      0x001F
#define O2_CODE_B2      0x0028
#define O2_MASK_B1_HI   0xBFFF
#define O2_MASK_B1_LO   0x7FFF
#define O2_MASK_B2_HI   0xFF7F
#define O2_MASK_B2_LO   0xFEFF
#define O2_K1_HI_LO     c_4821C
#define O2_FL_B1_HI     fl_52378
#define O2_FL_B1_LO     fl_52388
#define O2_FL_B2_HI     fl_52408
#define O2_FL_B2_LO     fl_52418
#else
extern const uint8 c_481D2[2];
extern const uint8 fl_52368[], fl_52378[], fl_523F8[], fl_52408[];
#define O2_CODE_B1      0x001E
#define O2_CODE_B2      0x0027
#define O2_MASK_B1_HI   0xDFFF
#define O2_MASK_B1_LO   0xBFFF
#if SW_GEN >= 0x0110AB
#define O2_MASK_B2_HI   0xFFBF
#define O2_MASK_B2_LO   0xFF7F
#else
#define O2_MASK_B2_HI   0xFF7F
#define O2_MASK_B2_LO   0xFEFF
#endif
#define O2_K1_HI_LO     c_481D2[1]
#define O2_FL_B1_HI     fl_52368
#define O2_FL_B1_LO     fl_52378
#define O2_FL_B2_HI     fl_523F8
#define O2_FL_B2_LO     fl_52408
#endif

struct o2_bank {
#if SW_GEN >= 0x0110AB
    uint8 pad00[0xA6];
    uint16 wA6;
    uint16 wA8;
    uint8 padAA[0xC9 - 0xAA];
    uint8 bC9;
    uint8 bCA;
#else
    uint8 pad00[0xA2];
    uint16 wA6;
    uint16 wA8;
    uint8 padA6[0xBE - 0xA6];
    uint8 bC9;
    uint8 bCA;
#endif
};

extern struct o2_bank s_E424;

extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */
extern void f_3CDB4(uint16 code);                                                  /* 0110C6: 0x3CDB4 */

extern const uint8 c_481D4, c_4821C, c_4821E;
extern const uint8 c_4841C, c_48420, c_48421, c_48422;
extern const uint16 c_48696, c_4879E, c_487A2;

extern struct fmon v_C79A, v_C7A6, v_C806, v_C812;
#if SW_GEN < 0x0110AB
extern void fmon_report(struct fmon *o, const uint8 *t); /* 0110C6: 0x24722 */
extern struct fmon v25_CEA2, v25_CF1A;
extern const uint8 fl25_52344[], fl25_523E4[];
extern bit b_FD88_0, b_FD88_9;
#define O2_FLT2(rec, tbl, bflag, fword, mask) do { \
    if (b_FD26_0) { \
        fmon_report(&(rec), (tbl)); \
        (bflag) = b_FD82_6; \
        if ((rec).st & FMON_ST_TESTED) \
            (fword) &= (mask); \
    } else { \
        v_C62E = 0; \
    } \
} while (0)
#endif

extern uint8 v_C62E;
extern uint16 w_CFE4, w_CFE6;
extern volatile uint16 w_FA44;

extern bit b_FD06_12;
extern bit b_FD0E_1, b_FD0E_11;
extern bit b_FD14_12;
extern bit b_FD22_6, b_FD22_7;
extern bit b_FD26_0;
extern bit b_FD36_8;
extern bit b_FD38_8;
extern bit b_FD80_13;
extern bit b_FD82_6;
extern bit b_FD86_14, b_FD86_15;
extern bit b_FD88_7, b_FD88_8, b_FD88_13, b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3;

#define O2_FLT4(rec, tbl, k1, k2, bflag, fword, mask) do { \
    if (b_FD26_0) { \
        fmon_report_tstinit(&(rec), (tbl), (k1), (k2)); \
        (bflag) = b_FD82_6; \
        if ((rec).st & FMON_ST_TESTED) \
            (fword) &= (mask); \
    } else { \
        v_C62E = 0; \
    } \
} while (0)

void f_32EDE(struct o2_bank *p)
{
    if (!b_FD14_12) {
        if (p->bC9 > c_4841C && b_FD0E_1) {
            v_C62E = 1;
            if (p == &s_E424) {
                O2_FLT4(v_C806, O2_FL_B2_HI, c_481D4, c_4821E, b_FD88_7, w_CFE6, O2_MASK_B2_HI);
                O2_FLT4(v_C812, O2_FL_B2_LO, O2_K1_HI_LO, c_4821C, b_FD88_8, w_CFE6, O2_MASK_B2_LO);
#if SW_GEN >= 0x0110AB
                b_FD22_7 = 0;
#else
                O2_FLT2(v25_CF1A, fl25_523E4, b_FD88_9, w_CFE6, 0xFDFF);
#endif
            } else {
                O2_FLT4(v_C79A, O2_FL_B1_HI, c_481D4, c_4821E, b_FD86_14, w_CFE4, O2_MASK_B1_HI);
                O2_FLT4(v_C7A6, O2_FL_B1_LO, O2_K1_HI_LO, c_4821C, b_FD86_15, w_CFE4, O2_MASK_B1_LO);
#if SW_GEN >= 0x0110AB
                b_FD22_6 = 0;
#else
                O2_FLT2(v25_CEA2, fl25_52344, b_FD88_0, w_CFE4, 0x7FFF);
#endif
            }
            p->wA6 = 0;
            p->wA8 = 0;
            return;
        }

        if (p->bC9 < c_48420) {
            if (b_FD38_8 && w_FA44 > c_48696 && !b_FD06_12 &&
                !b_FD88_13 && !b_FD88_14 && !b_FD88_15 &&
                !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3) {
                if (p->wA8 >= c_487A2) {
                    v_C62E = 2;
                    if (p == &s_E424) {
                        if (b_FD80_13)
#if SW_GEN >= 0x0110AB
                            f_3CDB4(O2_CODE_B2);
#else
                            v_C812.st |= FMON_ST_TESTED;
#endif
                        O2_FLT4(v_C812, O2_FL_B2_LO, c_4821C, c_4821C, b_FD88_8, w_CFE6, O2_MASK_B2_LO);
                    } else {
                        if (b_FD80_13)
#if SW_GEN >= 0x0110AB
                            f_3CDB4(O2_CODE_B1);
#else
                            v_C7A6.st |= FMON_ST_TESTED;
#endif
                        O2_FLT4(v_C7A6, O2_FL_B1_LO, c_4821C, c_4821C, b_FD86_15, w_CFE4, O2_MASK_B1_LO);
                    }
                    p->wA8 = 0;
                } else {
                    p->wA8++;
                }
            } else {
                p->wA8 = 0;
            }
            p->wA6 = 0;
            if (p == &s_E424) {
                O2_FLT4(v_C806, O2_FL_B2_HI, c_481D4, c_4821E, b_FD88_7, w_CFE6, O2_MASK_B2_HI);
#if SW_GEN >= 0x0110AB
                b_FD22_7 = 0;
#else
                O2_FLT2(v25_CF1A, fl25_523E4, b_FD88_9, w_CFE6, 0xFDFF);
#endif
            } else {
                O2_FLT4(v_C79A, O2_FL_B1_HI, c_481D4, c_4821E, b_FD86_14, w_CFE4, O2_MASK_B1_HI);
#if SW_GEN >= 0x0110AB
                b_FD22_6 = 0;
#else
                O2_FLT2(v25_CEA2, fl25_52344, b_FD88_0, w_CFE4, 0x7FFF);
#endif
            }
        } else {
            p->wA8 = 0;
            if (p->bC9 < c_48421 && p->bC9 > c_48422) {
                if (b_FD0E_11 && b_FD38_8 && b_FD36_8) {
                    if (p->wA6 >= c_4879E) {
#if SW_GEN >= 0x0110AB
                        if (p == &s_E424)
                            b_FD22_7 = 1;
                        else
                            b_FD22_6 = 1;
#else
                        v_C62E = 4;
                        if (p == &s_E424) {
                            O2_FLT2(v25_CF1A, fl25_523E4, b_FD88_9, w_CFE6, 0xFDFF);
                        } else {
                            O2_FLT2(v25_CEA2, fl25_52344, b_FD88_0, w_CFE4, 0x7FFF);
                        }
#endif
                        p->wA6 = 0;
                    } else {
                        p->wA6++;
                    }
                } else {
                    p->wA6 = 0;
                }
            } else {
                p->wA6 = 0;
                if (p == &s_E424)
    #if SW_GEN >= 0x0110AB
                b_FD22_7 = 0;
#else
                O2_FLT2(v25_CF1A, fl25_523E4, b_FD88_9, w_CFE6, 0xFDFF);
#endif
                else
    #if SW_GEN >= 0x0110AB
                b_FD22_6 = 0;
#else
                O2_FLT2(v25_CEA2, fl25_52344, b_FD88_0, w_CFE4, 0x7FFF);
#endif
            }
            if (p == &s_E424) {
                O2_FLT4(v_C806, O2_FL_B2_HI, c_481D4, c_4821E, b_FD88_7, w_CFE6, O2_MASK_B2_HI);
                O2_FLT4(v_C812, O2_FL_B2_LO, c_481D4, c_4821E, b_FD88_8, w_CFE6, O2_MASK_B2_LO);
            } else {
                O2_FLT4(v_C79A, O2_FL_B1_HI, c_481D4, c_4821E, b_FD86_14, w_CFE4, O2_MASK_B1_HI);
                O2_FLT4(v_C7A6, O2_FL_B1_LO, c_481D4, c_4821E, b_FD86_15, w_CFE4, O2_MASK_B1_LO);
            }
        }
        p->bCA = p->bC9;
    } else {
        p->bCA = p->bC9;
    }
}

