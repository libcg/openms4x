/* immobilizer.c - MS42 EWS immobilizer rolling-code authentication. */
#include "ms42.h"
#include "fltrep.h"

extern void fmon_report_notype(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x2490E */
#if SW_GEN < 0x0110AB
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */
#endif
extern uint32 f_6080C(uint32 v, uint16 n);                  /* 0110C6: 0x6080C */
extern uint32 f_28A3A(uint32 code, uint16 key);             /* 0110C6: 0x28A3A */
extern void f_75B9C(void);                                  /* 0110C6: 0x75B9C */

extern bit b_FD1C_15, b_FD1E_1, b_FD1E_2, b_FD1E_5;
extern bit b_FD26_0, b_FD32_13, b_FD32_14;
extern bit b_FD82_6, b_FD8E_1, b_FD8E_2, b_FD8E_3;

extern uint8 fmon_fault_type;                               /* 0110C6: 0xC62E */
extern struct fmon v_C9FE, v_CA0A, v_CA16;
extern uint8 v_C9FF, v_CA08, v_CA0B, v_CA14, v_CA17, v_CA20;
extern uint16 w_CFEC;
extern const uint8 fl_526A8[], fl_526B8[], fl_526C8[];
extern const uint8 c_481A3, c_481A4, c_481A5, c_481E8, c_481E9, c_481EA, c_483A6;
extern const uint16 c_4875C;

#if SW_GEN >= 0x0110AB
extern volatile uint8 v_E5A2, v_E5A3, v_E5A4, v_E5A5, v_E5A6, v_E5A7;
#else
extern volatile sint8 v_E5A2;
extern volatile uint8 v_E5A3, v_E5A4, v_E5A5, v_E5A6, v_E5A7;
#endif
extern volatile uint8 v_F968, v_F969;
extern volatile uint16 xw_F968;                             /* 0110C6: 0xF968 */
extern uint32 l_F8F8, l_F8FC, l_F900, l_E006, l_C172;
extern volatile uint16 w_F8FC, w_F8FE;
extern uint16 w_F906, w_F908, w_F90C, w_F90E;
extern uint16 xa_F90A[1]; /* 0110C6: 0xF90A */
extern uint16 w_F9CE, w_F9EE;
extern volatile uint8 v_F8FC, v_F8FD, v_F8FE, v_F8FF;
extern uint8 v_F908;
extern uint8 v_F914, v_F915, v_F916, v_F91A;
extern uint8 v_E007, v_E008, v_E00C;
extern uint8 v_DFF2, v_DFF3, v_DFF4, v_DFF5, v_DFF6, v_DFF7, v_DFF8, v_DFF9, v_DFFA;

#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
#define IMMO_FLT_MASK_0 0xFFFD
#define IMMO_FLT_MASK_A 0xFFFB
#define IMMO_FLT_MASK_B 0xFFF7
#else
#define IMMO_FLT_MASK_0 0xFFFE
#define IMMO_FLT_MASK_A 0xFFFD
#define IMMO_FLT_MASK_B 0xFFFB
#endif

/* EWS immobilizer rolling-code check and synchronization state machine. */
void f_283BA(void) /* 0110C6: 0x283BA */
{
    uint8 ok;
    bit same;

    if (b_FD1C_15 && b_FD26_0) {
        if (b_FD32_14) {
            w_F9CE = c_483A6;
            if ((v_CA0A.flags & 4) == 4) {
                v_CA0B = 1;
                if (b_FD26_0) {
                    fmon_report_notype(&v_CA0A, fl_526B8, c_481A5, c_481EA);
                    b_FD8E_2 = b_FD82_6;
                    if (v_CA14 & FMON_ST_TESTED)
                        w_CFEC &= IMMO_FLT_MASK_A;
                } else
                    fmon_fault_type = 0;
            }
#if SW_GEN >= 0x0110AB
            if ((v_CA16.flags & 4) == 4) {
                v_CA17 = 1;
                if (b_FD26_0) {
                    fmon_report_notype(&v_CA16, fl_526C8, c_481A4, c_481E9);
                    b_FD8E_3 = b_FD82_6;
                    if (v_CA20 & FMON_ST_TESTED)
                        w_CFEC &= IMMO_FLT_MASK_B;
                } else
                    fmon_fault_type = 0;
            }
#endif
            fmon_fault_type = 8;
            if (b_FD26_0) {
                fmon_report_notype(&v_CA0A, fl_526B8, c_481A5, c_481EA);
                b_FD8E_2 = b_FD82_6;
                if (v_CA14 & FMON_ST_TESTED)
                    w_CFEC &= IMMO_FLT_MASK_A;
            } else
                fmon_fault_type = 0;
            b_FD32_14 = 0;
            b_FD32_13 = 0;
        } else if (b_FD32_13) {
            w_F9CE = c_483A6;
            if ((v_CA0A.flags & 4) == 4) {
                v_CA0B = 1;
                if (b_FD26_0) {
                    fmon_report_notype(&v_CA0A, fl_526B8, c_481A5, c_481EA);
                    b_FD8E_2 = b_FD82_6;
                    if (v_CA14 & FMON_ST_TESTED)
                        w_CFEC &= IMMO_FLT_MASK_A;
                } else
                    fmon_fault_type = 0;
            }
#if SW_GEN >= 0x0110AB
            if ((v_CA16.flags & 4) == 4) {
                v_CA17 = 1;
                if (b_FD26_0) {
                    fmon_report_notype(&v_CA16, fl_526C8, c_481A4, c_481E9);
                    b_FD8E_3 = b_FD82_6;
                    if (v_CA20 & FMON_ST_TESTED)
                        w_CFEC &= IMMO_FLT_MASK_B;
                } else
                    fmon_fault_type = 0;
            }
#endif
            same = 0;
            v_F968 = v_E5A2;
            v_F969 = v_E5A3;
            v_F8FC = v_E5A4;
            v_F8FD = v_E5A5;
            v_F8FE = v_E5A6;
            v_F8FF = v_E5A7;
            w_F8FC ^= xw_F968;
            w_F8FE ^= xw_F968;
            l_F8FC = f_6080C(l_F8FC, v_E5A2 & 0x1F);
            ok = 1;
            if (b_FD1E_1) {
                switch (w_F90C) {
                case 0x55AA:
#if SW_GEN >= 0x0110AB
                    if (w_F8FE == 0 && w_F8FC > 0 && w_F8FC < 0xFFFF) {
                        v_F916 = 0;
                        if ((uint16)~w_F906 == w_F8FC &&
                            (v_E5A2 != v_F91A || (uint32)(uint16)~w_F906 == l_F8F8))
                            l_F8F8 = l_F8FC;
                        else
                            l_F8F8 = ~l_F8FC;
                    } else {
                        l_F8F8 = ~l_F8FC;
                        v_F916 = 2;
                        w_F90E = 0;
                    }
#else
                    if ((uint16)~w_F906 == w_F8FC)
                        l_F8F8 = l_F8FC;
                    else
                        l_F8F8 = ~l_F8FC;
#endif
                    break;
                case 0xFFFF:
                    if (w_F8FE == 0 && w_F8FC > 0 && w_F8FC < 0xFFFF) {
                        if (v_F916 == 2) {
                            w_F90E = w_F8FC;
                            v_F916--;
                            same = 1;
                        } else if (w_F8FC == w_F90E) {
                            if (v_F916 > 0) {
                                v_F916 = v_F916 - 1;
                                same = 1;
                            } else
                                l_F8F8 = l_F8FC;
                        } else {
                            w_F90E = w_F8FC;
                            l_F8F8 = ~l_F8FC;
                            v_F916 = 1;
                        }
                    } else {
                        l_F8F8 = ~l_F8FC;
                        v_F916 = 2;
                        w_F90E = 0;
                    }
                    break;
                }
            }
            if (!same) {
                if (l_F8FC != l_F8F8) {
                    ok = 0;
                    if (!b_FD1E_1) {
                        for (v_F915 = 0; (sint16)v_F915 < 0xC8 && ok == 0; v_F915++) {
                            if ((l_F8F8 = f_28A3A(l_F8F8, ~w_F906)) == l_F8FC)
                                ok = 1;
                        }
                    }
                }
                if (ok != 1) {
#if SW_GEN >= 0x0110AB
                    if (v_E5A2 != v_F91A || (uint32)(uint16)~w_F906 == l_F8F8)
                        fmon_fault_type = (v_C9FE.flags & 0x0F) | 8;
                    else
                        fmon_fault_type = (v_C9FE.flags & 0x0F) | 2;
#else
                    fmon_fault_type = 8;
#endif
                    l_F8F8 = ~l_F900;
                }
                if (b_FD26_0) {
#if SW_GEN >= 0x0110AB
                    fmon_report_notype(&v_C9FE, fl_526A8, c_481A3, c_481E8);
#else
                    fmon_report_tstinit(&v_C9FE, fl_526A8, c_481A3, c_481E8);
#endif
                    b_FD8E_1 = b_FD82_6;
                    if (v_CA08 & FMON_ST_TESTED)
                        w_CFEC &= IMMO_FLT_MASK_0;
                } else
                    fmon_fault_type = 0;
                if (!b_FD8E_1) {
                    if (v_C9FF == 0 && ok == 1) {
                        if (b_FD1E_1) {
                            b_FD1E_1 = 0;
                            w_F906 = w_F908 = ~(uint16)l_F8F8;
                            v_F908 = ~v_F908;
                            xa_F90A[0] = ~w_F908;
                            w_F90C = 0x55AA;
#if SW_GEN >= 0x0110AB
                            v_F91A = v_E5A2;
#endif
                            v_F914 = 0;
                        }
                        l_E006 = l_F900 = ~l_F8F8;
                        v_E008 = ~v_E008;
                        v_E007 = ~v_E007;
                        l_C172 = ~l_E006;
                        v_DFF2 = v_E00C;
                        v_DFF3 = v_E00C ^ 1;
                        v_DFF4 = v_E00C ^ 2;
                        v_DFF5 = v_E00C ^ 4;
                        v_DFF6 = v_E00C ^ 8;
                        v_DFF7 = v_E00C ^ 0x10;
                        v_DFF8 = v_E00C ^ 0x20;
                        v_DFF9 = v_E00C ^ 0x40;
                        v_DFFA = v_E00C ^ 0x80;
                        w_F9CE = 0;
                        f_75B9C();
                        b_FD1C_15 = 0;
                        b_FD1E_2 = 0;
                        if (b_FD1E_5)
                            w_F9EE = c_4875C + 2;
                    }
                } else {
                    if (b_FD1E_1) {
                        b_FD1E_1 = 0;
#if SW_GEN >= 0x0110AB
                        if (v_F916 == 0)
                            v_F914 = 3;
                        else
                            v_F914 = 2;
#else
                        v_F914 = 3;
#endif
                    }
                    w_F9CE = 0;
                    f_75B9C();
                    b_FD1C_15 = 0;
                }
            }
            if (b_FD26_0) {
                fmon_report_notype(&v_CA0A, fl_526B8, c_481A3, c_481EA);
                b_FD8E_2 = b_FD82_6;
                if (v_CA14 & FMON_ST_TESTED)
                    w_CFEC &= IMMO_FLT_MASK_A;
            } else
                fmon_fault_type = 0;
            b_FD32_13 = 0;
        }
    } else {
        w_F9CE = 0;
    }
}
