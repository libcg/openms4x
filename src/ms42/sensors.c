/* sensors.c - MS42 MAF integrator accumulation step. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

extern bit b_FD0A_13, b_FD0A_14, b_FD0A_15;
extern bit b_FD0C_0, b_FD0C_1, b_FD0C_2, b_FD0C_3, b_FD0C_4;
extern bit b_FD3C_5;

#define opst_puc            b_FD3C_5
#define lv_cat_afr_puc_1    b_FD0C_3
#define lv_cat_afr_puc_2    b_FD0C_4
#define lv_cat_afr_sap_1    b_FD0A_13
#define lv_cat_afr_sap_2    b_FD0C_0
#define lv_cat_afr_ch_1     b_FD0A_14
#define lv_cat_afr_ch_2     b_FD0C_1
#define lv_cat_afr_hst_1    b_FD0A_15
#define lv_cat_afr_hst_2    b_FD0C_2

extern uint8 t_puc_cat_purge;           /* 0110C6: 0xC1BE */
extern uint16 maf_int_puc;              /* 0110C6: 0xE20A */
extern uint16 maf_int_dly_puc;          /* 0110C6: 0xE20C */
extern uint16 maf_int_dly_sap_ch;       /* 0110C6: 0xE20E */
extern uint16 maf_int_dly_hst;          /* 0110C6: 0xE210 */
extern uint16 cat_diag_flags;           /* 0110C6: 0xE26C */
extern uint16 bank0_lam_state_2;        /* 0110C6: 0xE33E */
extern uint16 bank0_maf_int_dly_p_i;    /* 0110C6: 0xE3C0 */
extern uint16 bank0_maf_int_cat;        /* 0110C6: 0xE3DE */
extern uint16 bank1_lam_state_2;        /* 0110C6: 0xE428 */
extern uint16 bank1_maf_int_dly_p_i;    /* 0110C6: 0xE4AA */
extern uint16 bank1_maf_int_cat;        /* 0110C6: 0xE4C8 */
extern uint16 puc_cat_purge_timer;      /* 0110C6: 0xF9B0 */
extern uint16 maf_kgh;                  /* 0110C6: 0xFA48 */

/* Step saturating MAF/4 integrators for purge, SAP, HST, PI delay, and cat diagnostics. */
void sens_maf_accum_step(void) /* 0110C6: 0x31916 */
{
    if (!opst_puc) {
        if (((bank0_lam_state_2 | bank1_lam_state_2) & 0x0010) == 0x0010) {
#if SW_GEN >= 0x0110AB
            if (lv_cat_afr_puc_1 || lv_cat_afr_puc_2)
                maf_int_dly_puc = sub_u16_sat(maf_int_dly_puc, maf_kgh >> 2);
            if (lv_cat_afr_sap_1 || lv_cat_afr_sap_2 || lv_cat_afr_ch_1 || lv_cat_afr_ch_2)
                maf_int_dly_sap_ch = add_u16_sat(maf_int_dly_sap_ch, maf_kgh >> 2);
            if (lv_cat_afr_hst_1 || lv_cat_afr_hst_2)
                maf_int_dly_hst = add_u16_sat(maf_int_dly_hst, maf_kgh >> 2);
#else
            maf_int_dly_puc = add_u16_sat(maf_int_dly_puc, maf_kgh >> 2);
#endif
        }
    } else {
        maf_int_puc = add_u16_sat(maf_int_puc, maf_kgh >> 2);
        t_puc_cat_purge = (uint8)puc_cat_purge_timer;
    }
    bank0_maf_int_dly_p_i = add_u16_sat(bank0_maf_int_dly_p_i, maf_kgh >> 2);
    bank1_maf_int_dly_p_i = add_u16_sat(bank1_maf_int_dly_p_i, maf_kgh >> 2);
    if ((cat_diag_flags & 0x0008) == 0x0008) {
        bank0_maf_int_cat = add_u16_sat(bank0_maf_int_cat, maf_kgh >> 2);
        bank1_maf_int_cat = add_u16_sat(bank1_maf_int_cat, maf_kgh >> 2);
    }
}

extern uint8 tco;                       /* 0110C6: 0xC424 */
extern uint8 tco_can;                   /* 0110C6: 0xC379 */
extern uint8 tco_start_ee_snap;          /* 0110C6: 0xC17F */
extern uint8 v_C1E6;                    /* 0110C6: 0xC1E6 */
extern uint16 t_ast;                    /* 0110C6: 0xF970 */
extern const uint16 c_t_tco_can_ast;     /* 0110C6: 0x48790 */
extern bit b_FD78_6;
extern bit b_FD06_7;
extern bit b_FD26_0;
extern bit b_FD3C_0;
extern bit b_FD3C_1;

/* Select the coolant temperature reported on CAN / diagnostics. */
void tco_diag_select(void) /* 0110C6: 0x3EA56 */
{
    if (!b_FD78_6) {
        if (b_FD06_7) {
            tco_can = 0xFF;
            return;
        }
        if (b_FD26_0) {
            if (!b_FD3C_0 && !b_FD3C_1 && t_ast >= c_t_tco_can_ast) {
                tco_can = tco;
                return;
            }
            if (tco > tco_start_ee_snap)
                tco_can = tco_start_ee_snap;
            else
                tco_can = tco;
            return;
        }
        tco_can = tco;
        return;
    }
    tco_can = v_C1E6;
}


extern uint32 vl_FB72;                  /* 0110C6: 0xFB72 */
extern uint32 vl_D04A;                  /* 0110C6: 0xD04A */
extern uint16 w_FB6E;                   /* 0110C6: 0xFB6E */
extern uint16 w_FB70;                   /* 0110C6: 0xFB70 */
extern uint16 w_D068;                   /* 0110C6: 0xD068 */
extern uint8 v_E52E;                    /* 0110C6: 0xE52E */
extern uint8 cam_av_ex_raw;              /* 0110C6: 0xD091 */
extern const uint8 c_cam_ini_ex;         /* 0110C6: 0x4830B */
extern bit b_FD84_2;
extern bit b_FD28_1;

/* Step the exhaust cam angle target. */
void vanos_exhaust_target_step(void) /* 0110C6: 0x74920 */
{
    uint16 x;
    if (!b_FD84_2) {
        if (b_FD28_1) {
            vl_D04A = vl_FB72;
            x = sub_u16_sat(((uint16)v_E52E << 4) + (div_frac_u16_sat(w_FB6E, w_FB70) >> 12), w_D068);
            if (x > 0x03C0)
                x -= 0x03C0;
            if (x > 0x00FF)
                cam_av_ex_raw = 0xFF;
            else
                cam_av_ex_raw = (uint8)x;
        }
    } else {
        cam_av_ex_raw = c_cam_ini_ex;
    }
}


extern void f_60882(uint16 tab, uint8 x);
extern uint16 w_FCB0;
extern uint8 v_C425;
extern const uint8 c_48CE8[], c_4DE43[];
extern const uint8 c_4837F, c_48381, c_4837C, c_481C6, c_4820E, c_4837A, c_4837B, c_483AE;
extern const uint8 c_521F8[];
extern bit b_FD3A_9, b_FD3A_14, b_FD84_6, b_FD06_7, b_FD26_0;

/* Oil temperature acquisition and plausibility diagnosis (counterpart of MS43 toil_diag). */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern uint8 f_60266(uint8 a, uint8 b);                     /* 0110C6: 0x60266 */

extern bit b_FD3A_9;
extern bit b_FD06_6;
extern bit b_FD84_5;
extern bit b_FD22_9;
extern bit b_FD08_3;

extern uint8 v_C181;                    /* 0110C6: 0xC181 */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint8 v_C426;                    /* 0110C6: 0xC426 */
extern uint8 v_C427;                    /* 0110C6: 0xC427 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint16 w_FCB2;                   /* 0110C6: 0xFCB2 */

extern const uint8 c_483BD;             /* 0110C6: 0x483BD */
extern const uint8 c_483E2;             /* 0110C6: 0x483E2 */
extern const uint8 c_483E3;             /* 0110C6: 0x483E3 */
extern const uint8 c_483E5;             /* 0110C6: 0x483E5 */
extern const uint8 c_483EA;             /* 0110C6: 0x483EA */
extern const uint8 c_483EB;             /* 0110C6: 0x483EB */
extern const uint8 c_483EC;             /* 0110C6: 0x483EC */
extern const uint8 c_481D2;             /* 0110C6: 0x481D2 */
extern const uint8 c_4821B;             /* 0110C6: 0x4821B */
extern const uint8 c_48E54[];           /* 0110C6: 0x48E54 */
extern const uint8 c_4E78B[];           /* 0110C6: 0x4E78B */
extern const uint8 fl_521E8[];          /* 0110C6: 0x521E8 */

void f_3E964(void) /* 0110C6: 0x3E964 */
{
    uint8 old;

    old = v_C426;
    v_C181 = (w_FCB2 & 0x03FF) >> 2;
    f_60882((uint16)c_48E54, v_C181);
    if ((v_C426 = f_609A4((uint16)c_4E78B)) > c_483EB && v_C424 < c_483BD) {
        fmon_fault_type = 2;
        v_C426 = old;
    } else if (v_C426 < c_483EC && b_FD3A_9) {
        fmon_fault_type = 1;
        v_C426 = old;
    } else if (f_60266(v_C426, old) > c_483E3 && b_FD06_6) {
        v_C426 = old;
        b_FD06_6 = 0;
    } else
        b_FD06_6 = 1;
    if (b_FD26_0) {
        fmon_report_tstinit(FMON_REC(5), fl_521E8, c_481D2, c_4821B);
        b_FD84_5 = b_FD82_6;
        if (FMON(5).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, 5);
    } else
        fmon_fault_type = 0;
    if (b_FD84_5) {
        v_C426 = c_483E2;
        b_FD22_9 = 0;
    }
    v_C427 = v_C426;
    if (b_FD84_5 || v_C426 > c_483EA)
        b_FD08_3 = 1;
    else if (sub_u8_sat(c_483EA, c_483E5) > v_C426)
        b_FD08_3 = 0;
}




/* Coolant temperature acquisition and plausibility diagnosis (counterpart of MS43 tco_raw_diag). */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern uint8 f_60266(uint8 a, uint8 b);                     /* 0110C6: 0x60266 */
extern uint8 f_60188(uint16 a, sint16 b);                   /* 0110C6: 0x60188 */
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */

extern bit b_FD3A_5;
extern bit b_FD16_12;
extern bit b_FD82_6;
extern bit b_FD84_7;

extern uint8 v_C326;                    /* 0110C6: 0xC326 */
extern uint16 w_FCAE[];                 /* 0110C6: 0xFCAE */
extern uint16 w_CF0A;                   /* 0110C6: 0xCF0A */
extern uint8 v_C180;                    /* 0110C6: 0xC180 */
extern uint8 v_C425;                    /* 0110C6: 0xC425 */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint8 v_C63C_st[];               /* 0110C6: 0xC63C */
extern struct fmon v_C686[];            /* 0110C6: 0xC686 */

extern const uint16 c_495DE[];          /* 0110C6: 0x495DE */
extern const uint8 c_4E703[];           /* 0110C6: 0x4E703 */
extern const uint8 c_483B8;             /* 0110C6: 0x483B8 */
extern const uint8 c_483BF;             /* 0110C6: 0x483BF */
extern const uint8 c_48386;             /* 0110C6: 0x48386 */
extern const uint8 c_483B6;             /* 0110C6: 0x483B6 */
extern const uint8 c_52208[];           /* 0110C6: 0x52208 */
extern const uint8 c_481CE;             /* 0110C6: 0x481CE */
extern const uint8 c_48216;             /* 0110C6: 0x48216 */
extern const sint8 c_48852;             /* 0110C6: 0x48852 */

void f_3EAB6(void) /* 0110C6: 0x3EAB6 */
{
    uint8 old;

    old = v_C326;
    w_CF0A = w_FCAE[0] & 0x03FF;
    v_C180 = w_CF0A >> 2;
    f_60916((uint16)c_495DE, w_CF0A);
    if ((v_C326 = f_609A4((uint16)c_4E703)) > c_483B8) {
        fmon_fault_type = 2;
        v_C326 = old;
    } else if ((v_C326 < c_483BF && v_C425 < c_48386 && b_FD3A_5) ||
               (v_C326 < c_483BF && v_C425 >= c_48386)) {
        fmon_fault_type = 1;
        v_C326 = old;
    } else if (f_60266(v_C326, old) > c_483B6 && b_FD16_12) {
        v_C326 = old;
        b_FD16_12 = 0;
    } else
        b_FD16_12 = 1;
    if (b_FD26_0) {
        fmon_report_tstinit(v_C686, c_52208, c_481CE, c_48216);
        b_FD84_7 = b_FD82_6;
        if (v_C686[0].st & 0x20)
            fault_bits_1[7 >> 4] &= ~(uint16)(1 << (7 & 15));
    } else
        fmon_fault_type = 0;
    if (b_FD84_7)
        v_C326 = f_60188(v_C424, c_48852);
}


extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint8 v_C63C_st[];               /* 0110C6: 0xC63C */

extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x24548 */

extern bit b_FD82_6;

/* Air mass sensor diagnosis (counterpart of MS43 maf_diag). */
extern void f_60B40(uint16 a, uint8 b);                     /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 a);                             /* 0110C6: 0x60BDE */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */

extern bit b_FD3C_0, b_FD3C_1;
extern bit b_FD8A_14, b_FD8A_15, b_FD8C_0;
extern bit b_FD5C_3, b_FD5C_2;
extern bit b_FD84_0;

extern uint16 w_FC8E;                   /* 0110C6: 0xFC8E */
extern uint8 v_C18C;                    /* 0110C6: 0xC18C */
extern uint8 v_C42E;                    /* 0110C6: 0xC42E */
extern uint16 w_E114;                   /* 0110C6: 0xE114 */
extern uint8 v_C60A;                    /* 0110C6: 0xC60A */
extern uint16 w_FA54;                   /* 0110C6: 0xFA54 */
extern uint16 w_FA4A;                   /* 0110C6: 0xFA4A */

extern const uint8 c_482FA;             /* 0110C6: 0x482FA */
extern const uint16 c_487C4;            /* 0110C6: 0x487C4 */
extern const uint8 c_48197;             /* 0110C6: 0x48197 */
extern const uint8 c_48FCA[];           /* 0110C6: 0x48FCA */
extern const uint8 c_4F665[];           /* 0110C6: 0x4F665 */
extern const uint16 c_48694;            /* 0110C6: 0x48694 */
extern const uint16 c_48690;            /* 0110C6: 0x48690 */
extern const uint8 c_52198[];           /* 0110C6: 0x52198 */
extern const uint8 c_481AC;             /* 0110C6: 0x481AC */
extern const uint8 c_481F2;             /* 0110C6: 0x481F2 */

void f_36262(void) /* 0110C6: 0x36262 */
{
    v_C18C = (uint8)((w_FC8E & 0x03FF) >> 2);
    if (b_FD26_0 && !b_FD3C_0 && !b_FD3C_1) {
        if (v_C42E < c_482FA && w_E114 > c_487C4 && !b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0)
            goto maf_run;
        if (v_C60A <= c_48197)
            return;
        if (!b_FD5C_3)
            goto maf_run;
        if (b_FD5C_2)
            return;
maf_run:
        f_60B40((uint16)c_48FCA, v_C42E);
        w_FA54 = f_6075C(w_FA54, w_FA4A, (uint16)f_60BDE((uint16)c_4F665) << 8);
        if (w_FA54 < c_48694)
            fmon_fault_type = 2;
        else if (w_FA54 > c_48690)
            fmon_fault_type = 1;
        if (b_FD26_0) {
            fmon_report_tstinit(v_C632, c_52198, c_481AC, c_481F2);
            b_FD84_0 = b_FD82_6;
            if (!(v_C63C_st[0] & 0x20))
                return;
        } else {
            fmon_fault_type = 0;
            return;
        }
        fault_bits_1[0] &= ~(uint16)1;
    }
}

/* Engine load from the air-mass accumulators. Counterpart of MS43 eng_load_calc. */
extern uint16 div_u32_u16_sat(uint32 a, uint16 b);          /* 0110C6: 0x603C4 */
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);          /* 0110C6: 0x605F6 */

extern bit b_FD2A_13;
extern bit b_FD70_1;

extern uint32 l_FBD0;                   /* 0110C6: 0xFBD0 */
extern uint16 w_FBD8;                   /* 0110C6: 0xFBD8 */
extern uint32 l_FBD4;                   /* 0110C6: 0xFBD4 */
extern uint16 w_FBDA;                   /* 0110C6: 0xFBDA */
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern uint16 w_FA26;                   /* 0110C6: 0xFA26 */

void f_75150(void) /* 0110C6: 0x75150 */
{
    if (b_FD2A_13) {
        w_FA4A = div_u32_u16_sat(l_FBD0, w_FBD8 << 4);
        l_FBD0 = 0;
        w_FBD8 = 0;
    } else {
        w_FA4A = div_u32_u16_sat(l_FBD4, w_FBDA << 4);
        l_FBD4 = 0;
        w_FBDA = 0;
    }
    b_FD70_1 = 1;
    w_FA26 = mul_u16_q15_sat(div_frac_u16_sat(w_FA4A, w_FA22), 0x8000);
}

/* Minimum distance / thermal limit stage. Counterpart of MS43 dist_min_calc. */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */

extern bit b_FD76_12;
extern bit b_FD16_7, b_FD16_8, b_FD16_9;

extern uint8 v_C187;                    /* 0110C6: 0xC187 */
extern uint16 w_CE84;                   /* 0110C6: 0xCE84 */
extern uint8 v_C320;                    /* 0110C6: 0xC320 */
extern uint8 v_C321;                    /* 0110C6: 0xC321 */
extern uint16 w_FB66;                   /* 0110C6: 0xFB66 */
extern uint16 w_CE86;                   /* 0110C6: 0xCE86 */

extern const uint8 c_489E7[];           /* 0110C6: 0x489E7 */
extern const uint8 c_49C8A[];           /* 0110C6: 0x49C8A */
extern const uint8 c_483C4;             /* 0110C6: 0x483C4 */

#if SW_GEN < 0x0110AB
extern bit b25_FD18_2;
#endif

void f_1D52E(void) /* 0110C6: 0x1D52E */
{
    f_60882((uint16)c_489E7, v_C187);
    w_CE84 = f_609D8((uint16)c_49C8A);
#if SW_GEN >= 0x0110AB
    if (b_FD76_12) {
        if (v_C320 < 3)
            v_C321 = 3;
        else if (v_C320 > 0xFF)
            v_C321 = 0xFF;
        else
            v_C321 = v_C320;
    } else if (v_C424 < c_483C4) {
        v_C321 = 3;
        b_FD16_7 = 0;
    } else {
        v_C321 = 0xFF;
        b_FD16_7 = 1;
    }
    w_FB66 = (uint16)(((uint32)((uint16)v_C321 << 8) * 100) >> 16);
#else
    b25_FD18_2 = 0;
    if (v_C424 < c_483C4) {
        w_FB66 = (uint16)(((uint32)100 * 0x0100U) >> 16);
        v_C321 = 1;
        b_FD16_7 = 0;
    } else {
        w_FB66 = (uint16)(((uint32)100 * 0xFE00U) >> 16);
        v_C321 = 0xFE;
        b_FD16_7 = 1;
    }
#endif
    w_CE86 = 0;
    b_FD16_9 = 0;
    b_FD16_8 = 0;
}

struct o2_bank {
    uint8 pad00[2];
    uint16 w2;
    uint16 w4;
    uint16 w6;
    uint8 pad08[0x1E - 0x08];
    uint16 w1E;
    uint8 pad20[0x28 - 0x20];
    uint16 w28;
    uint8 pad2A[0x3A - 0x2A];
    uint16 w3A;
    uint16 w3C;
    uint8 pad3E[0x4A - 0x3E];
    uint16 w4A;
    uint8 pad4C[0x80 - 0x4C];
    sint16 w80;
    uint8 pad82[0xA0 - 0x82];
    uint16 wA0;
    uint8 padA2[0xB3 - 0xA2];
    uint8 bB3;
    uint8 bB4;
    uint8 padB5[0xB7 - 0xB5];
    uint8 bB7;
    uint8 padB8[0xC7 - 0xB8];
    uint8 bC7;
    uint8 padC8;
    uint8 bC9;
    uint8 bCA;
    uint8 padCB[0xCF - 0xCB];
    uint8 bCF;
    uint8 padD0;
    uint8 bD1;
    uint8 padD2[0xDC - 0xD2];
    uint8 bDC;
    uint8 bDD;
    uint8 bDE;
    uint8 bDF;
    uint8 bE0;
    uint8 bE1;
    uint8 bE2;
    uint8 bE3;
    uint8 bE4;
    uint8 bE5;
    uint8 bE6;
    uint8 padE7;
    uint16 wE8;
};

extern struct o2_bank o2_bank_arr[];    /* 0110C6: 0xE33A */
extern uint8 eol_test_mode;             /* 0110C6: 0xE516 */
extern uint16 w_E510;                   /* 0110C6: 0xE510 */
extern uint16 w_FD36;                   /* 0110C6: 0xFD36 */
extern uint16 w_FD38;                   /* 0110C6: 0xFD38 */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern bit b_FD0A_8, b_FD38_13, b_FD38_14;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD84_1, b_FD84_2, b_FD84_10, b_FD84_11, b_FD84_12, b_FD84_13, b_FD84_14, b_FD84_15;
extern bit b_FD06_7, b_FD06_12;
extern bit b_FD88_0, b_FD88_1, b_FD88_3, b_FD88_4, b_FD88_5, b_FD88_6, b_FD88_7, b_FD88_8, b_FD88_9, b_FD88_10, b_FD88_11, b_FD88_12, b_FD88_13;
extern bit b_FD94_4, b_FD54_11;
extern bit b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10, b_FD8E_11, b_FD8E_15;
extern bit b_FD86_0, b_FD86_1, b_FD86_2, b_FD86_3, b_FD86_4, b_FD86_5, b_FD86_6, b_FD86_7, b_FD86_8, b_FD86_9, b_FD86_10, b_FD86_11, b_FD86_12, b_FD86_13, b_FD86_14, b_FD86_15;
extern bit b_FD80_13;
extern const uint16 c_48608;            /* 0110C6: 0x48608 */
extern const uint8 c_4824C;             /* 0110C6: 0x4824C */
extern const uint8 c_4824B;             /* 0110C6: 0x4824B */
extern const sint16 c_480E2;            /* 0110C6: 0x480E2 */
extern const sint16 c_480E4;            /* 0110C6: 0x480E4 */
extern const uint8 fl_523D8[], fl_523C8[], fl_52458[], fl_52448[];
extern void f_3CDB4(uint8 k);           /* 0110C6: 0x3CDB4 */
#if SW_GEN < 0x0110AB
extern bit b_FD94_9, b_FD94_10;
extern const sint32 c25_486BE, c25_486C2;
extern const uint8 c25_52384[], c25_52394[], c25_52414[], c25_52424[];
struct o2b25 {
    uint8 pad00[2];
    uint16 w2;
    uint16 w4;
    uint8 pad06[0x22];
    uint16 w28;
    uint8 pad2A[0x54];
    sint32 l7E;
    uint8 pad82[0x3D];
    uint8 bCA;
    uint8 padC0[0x0D];
    uint8 bDC;
    uint8 bDD;
    uint8 bDE;
    uint8 bDF;
    uint8 padD1;
};
extern struct o2b25 v_E33A[];
#endif

#define FMON_ST_CYCLED 0x10

#if SW_GEN >= 0x0110C6
#define O2_FLT_B1_A 35
#define O2_FLT_B1_B 36
#define O2_FLT_B2_A 43
#define O2_FLT_B2_B 44
#elif SW_GEN >= 0x0110AB
#define O2_FLT_B1_A 34
#define O2_FLT_B1_B 35
#define O2_FLT_B2_A 42
#define O2_FLT_B2_B 43
#else
#define O2_FLT_B1_A 35
#define O2_FLT_B1_B 36
#define O2_FLT_B2_A 44
#define O2_FLT_B2_B 45
#endif

/* Oxygen sensor heater / catalyst delay diagnosis for both banks
 * (counterpart of MS43 sens_o2_heater_diag). */
void f_31A6A(void) /* 0110C6: 0x31A6A */
{
#if SW_GEN >= 0x0110AB
    struct o2_bank *p;
#else
    struct o2b25 *p;
#define o2_bank_arr v_E33A
#endif
    uint8 k;

    k = 1;
    b_FD0A_8 = 0;
    while (k <= eol_test_mode) {
        if (b_FD0A_8) {
            p = o2_bank_arr + 1;
            w_FD36 = p->w2;
            w_FD38 = p->w28;
        } else {
            p = o2_bank_arr;
            w_FD36 = p->w2;
            w_FD38 = p->w28;
        }
        if ((b_FD5C_3 && b_FD5C_2) || b_FD84_1 || b_FD84_2 || b_FD06_7 || b_FD06_12 || b_FD88_13 || b_FD94_4 || b_FD54_11
            || b_FD8E_11 || b_FD8E_15 || b_FD8E_5 || b_FD8E_6 || b_FD8E_7 || b_FD8E_8 || b_FD8E_9 || b_FD8E_10
            || w_E510 <= c_48608) {
            b_FD38_14 = 0;
        } else if (p == o2_bank_arr) {
#if SW_GEN >= 0x0110AB
            if (!(FMON(O2_FLT_B1_A).st & FMON_ST_CYCLED) && !(FMON(O2_FLT_B1_B).st & FMON_ST_CYCLED)
                && !b_FD84_10 && !b_FD84_11 && !b_FD84_12 && !b_FD84_15 && !b_FD84_13 && !b_FD88_1 && !b_FD86_4
                && !b_FD86_5 && !b_FD86_14 && !b_FD86_15 && !b_FD86_8 && !b_FD86_9 && !b_FD86_13 && !b_FD88_0 && !b_FD86_12
                && (o2_bank_arr[0].w4 & 0x0300) == 0x0300 && b_FD38_13)
#else
            if (!(FMON(O2_FLT_B1_A).st & FMON_ST_CYCLED) && !(FMON(O2_FLT_B1_B).st & FMON_ST_CYCLED)
                && !b_FD84_10 && !b_FD84_11 && !b_FD84_12 && !b_FD84_15 && !b_FD84_13 && !b_FD88_1 && !b_FD86_4
                && !b_FD86_5 && !b_FD86_14 && !b_FD86_15 && !b_FD88_0 && !b_FD86_8 && !b_FD86_9 && !b_FD86_13 && !b_FD94_9 && !b_FD86_12
                && (o2_bank_arr[0].w4 & 0x0300) == 0x0300 && b_FD38_13)
#endif
                b_FD38_14 = 1;
            else
                b_FD38_14 = 0;
        } else {
#if SW_GEN >= 0x0110AB
            if (!(FMON(O2_FLT_B2_A).st & FMON_ST_CYCLED) && !(FMON(O2_FLT_B2_B).st & FMON_ST_CYCLED)
                && !b_FD86_1 && !b_FD86_2 && !b_FD86_3 && !b_FD86_0 && !b_FD84_14 && !b_FD88_10 && !b_FD86_6
                && !b_FD86_7 && !b_FD88_7 && !b_FD88_8 && !b_FD86_10 && !b_FD86_11 && !b_FD88_6 && !b_FD88_9 && !b_FD88_5
                && (o2_bank_arr[1].w4 & 0x0300) == 0x0300 && b_FD38_13)
#else
            if (!(FMON(O2_FLT_B2_A).st & FMON_ST_CYCLED) && !(FMON(O2_FLT_B2_B).st & FMON_ST_CYCLED)
                && !b_FD86_1 && !b_FD86_2 && !b_FD86_3 && !b_FD86_0 && !b_FD84_14 && !b_FD88_10 && !b_FD86_6
                && !b_FD86_7 && !b_FD88_7 && !b_FD88_8 && !b_FD88_9 && !b_FD86_10 && !b_FD86_11 && !b_FD88_6 && !b_FD94_10 && !b_FD88_5
                && (o2_bank_arr[1].w4 & 0x0300) == 0x0300 && b_FD38_13)
#endif
                b_FD38_14 = 1;
            else
                b_FD38_14 = 0;
        }
        if (b_FD38_14) {
            if (p->bDC != 5) {
                switch (p->bDC) {
                case 0:
                    if (p->bCA >= p->bDD)
                        p->bDC = 1;
                    else
                        p->bDC = 2;
                    break;
                case 1:
                    if (p->bCA < p->bDD)
                        p->bDC = 4;
                    break;
                case 2:
                    if (p->bCA >= p->bDD)
                        p->bDC = 3;
                    break;
                case 3:
                    if (p->bCA < p->bDD)
                        p->bDC = 5;
                    break;
                case 4:
                    if (p->bCA >= p->bDD)
                        p->bDC = 5;
                    break;
                default:
                    p->bDC = 0;
                }
            }
            if (p->bDE >= c_4824C || p->bDF >= c_4824C) {
                if (p->bDF >= c_4824C)
                    fmon_fault_type = 1;
                else
                    fmon_fault_type = 2;
#if SW_GEN >= 0x0110AB
                p->bB3 = (uint8)(p->wA0 >> 4);
                p->bB4 = (uint8)(p->w4A >> 4);
                if (p == o2_bank_arr) {
                    if (p->bDC != 5) {
                        FLT_REPORT(O2_FLT_B1_B, fl_523D8, b_FD88_4)
                    } else {
                        FLT_REPORT(O2_FLT_B1_A, fl_523C8, b_FD88_3)
                    }
                } else {
                    if (p->bDC != 5) {
                        FLT_REPORT(O2_FLT_B2_B, fl_52458, b_FD88_12)
                    } else {
                        FLT_REPORT(O2_FLT_B2_A, fl_52448, b_FD88_11)
                    }
                }
            } else {
                if (b_FD80_13) {
                    if (p == o2_bank_arr) {
                        f_3CDB4(O2_FLT_B1_A);
                        f_3CDB4(O2_FLT_B1_B);
                    } else {
                        f_3CDB4(O2_FLT_B2_A);
                        f_3CDB4(O2_FLT_B2_B);
                    }
                }
                if (p->w80 > c_480E2) {
                    p->bDE = add_u8_sat(p->bDE, c_4824B);
                } else {
                    if (p->bDE > 0)
                        p->bDE--;
                    if (p->w80 < c_480E4)
                        p->bDF = add_u8_sat(p->bDF, c_4824B);
                    else if (p->bDF > 0)
                        p->bDF--;
                }
            }
#else
                if (p == o2_bank_arr) {
                    if (p->bDC != 5) {
                        FLT_REPORT(O2_FLT_B1_B, c25_52394, b_FD88_4)
                    } else {
                        FLT_REPORT(O2_FLT_B1_A, c25_52384, b_FD88_3)
                    }
                } else {
                    if (p->bDC != 5) {
                        FLT_REPORT(O2_FLT_B2_B, c25_52424, b_FD88_12)
                    } else {
                        FLT_REPORT(O2_FLT_B2_A, c25_52414, b_FD88_11)
                    }
                }
            } else {
                if (b_FD80_13) {
                    if (p == o2_bank_arr) {
                        FMON(O2_FLT_B1_A).st |= 0x20;
                        FMON(O2_FLT_B1_B).st |= 0x20;
                    } else {
                        FMON(O2_FLT_B2_A).st |= 0x20;
                        FMON(O2_FLT_B2_B).st |= 0x20;
                    }
                }
                if (*(sint32 *)((uint8 *)p + 0x7E) > c25_486BE) {
                    p->bDE = add_u8_sat(p->bDE, c_4824B);
                } else {
                    if (p->bDE > 0)
                        p->bDE--;
                    if (*(sint32 *)((uint8 *)p + 0x7E) < c25_486C2)
                        p->bDF = add_u8_sat(p->bDF, c_4824B);
                    else if (p->bDF > 0)
                        p->bDF--;
                }
            }
#endif
        } else {
            p->bDC = 0;
        }
        p->w2 = w_FD36;
        p->w28 = w_FD38;
        k++;
        b_FD0A_8 = 1;
    }
#if SW_GEN < 0x0110AB
#undef o2_bank_arr
#endif
}

extern bit b_FD0A_9;
extern uint16 maf_int_dly_puc_max;      /* 0110C6: 0xE212 */
extern uint8 v_C1BF;                    /* 0110C6: 0xC1BF */
extern const uint16 c_48618;            /* 0110C6: 0x48618 */
extern const uint8 c_48269;             /* 0110C6: 0x48269 */
extern const uint16 c_48620;            /* 0110C6: 0x48620 */
extern const uint8 c_48353;             /* 0110C6: 0x48353 */
extern const uint8 c_4925A[];           /* 0110C6: 0x4925A */
extern const uint8 c_4A034[];           /* 0110C6: 0x4A034 */
extern uint16 f_609D8(uint16 curve);    /* 0110C6: 0x609D8 */

/* Compute the purge MAF delay integrator maximum and arm the purge AFR flags
 * (counterpart of MS43 maf_int_dly_puc_max_calc). */
void f_319F6(void) /* 0110C6: 0x319F6 */
{
    if (b_FD0A_9 && maf_int_puc > c_48618 && tco > c_48269) {
        f_60916((uint16)c_4925A, maf_int_puc);
#if SW_GEN >= 0x0110AB
        maf_int_dly_puc_max = f_609D8((uint16)c_4A034);
        maf_int_dly_puc = add_u16_sat(maf_int_dly_puc, maf_int_dly_puc_max);
        if (maf_int_dly_puc > c_48620)
            maf_int_dly_puc = c_48620;
        if (maf_int_dly_puc > 0) {
            lv_cat_afr_puc_2 = 1;
            lv_cat_afr_puc_1 = 1;
            bank0_lam_state_2 |= 0x0030;
            bank1_lam_state_2 |= 0x0030;
            v_C1BF = c_48353;
        }
#else
        maf_int_dly_hst = f_609D8((uint16)c_4A034);
        bank0_lam_state_2 |= 0x0030;
        bank1_lam_state_2 |= 0x0030;
#endif
    }
    puc_cat_purge_timer = 0;
    b_FD0A_9 = 0;
}

extern bit b_FD24_0, b_FD22_14, b_FD7E_2, b_FD7E_8;
extern uint8 v_E574;                    /* 0110C6: 0xE574 */
extern volatile uint8 v_E575;           /* 0110C6: 0xE575 */
extern uint8 v_C219;                    /* 0110C6: 0xC219 */
extern uint8 v_C21A;                    /* 0110C6: 0xC21A */
extern uint16 w_CFA6;                   /* 0110C6: 0xCFA6 */
extern uint16 w_CFA8;                   /* 0110C6: 0xCFA8 */
extern uint16 w_CFAA;                   /* 0110C6: 0xCFAA */
extern uint16 w_CFAC;                   /* 0110C6: 0xCFAC */
extern uint16 w_CFAE;                   /* 0110C6: 0xCFAE */
extern uint16 w_F986;                   /* 0110C6: 0xF986 */
extern uint16 w_FC6E[];                 /* 0110C6: 0xFC6E */
extern const uint16 c_487FE;            /* 0110C6: 0x487FE */
extern const uint8 c_483FF;             /* 0110C6: 0x483FF */
extern const uint8 c_483F9;             /* 0110C6: 0x483F9 */
extern const uint16 c_487FA;            /* 0110C6: 0x487FA */
extern const uint16 c_4871E;            /* 0110C6: 0x4871E */
extern const uint8 c_48C71[];           /* 0110C6: 0x48C71 */
extern const uint8 c_4B3AA[];           /* 0110C6: 0x4B3AA */

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */

/* Rough road detection from wheel segment times
 * (counterpart of MS43 rough_road_detect). */
void f_3CFEA(void) /* 0110C6: 0x3CFEA */
{
    if (v_E575 != v_E574) {
        v_C21A = 0x19;
        if (b_FD24_0) {
            b_FD24_0 = 0;
            v_E575 = v_E574;
            return;
        }
        v_C219 = 0x35A4E900UL / ((uint32)w_FC6E[v_E575] * c_487FE);
        if (c_483FF < v_C219 && v_C219 < c_483F9) {
            f_60882((uint16)c_48C71, v_C219);
            w_CFA8 = f_609D8((uint16)c_4B3AA);
            do {
                if (b_FD22_14) {
                    w_CFAC = w_FC6E[(v_E575 - 1) & 7];
                    w_CFAA = w_FC6E[v_E575];
                    w_CFA6 = f_6075C(w_CFA6, div_frac_u16_sat(absdiff_u16(w_CFAC, w_CFAA), w_CFAC), c_4871E);
                    if (w_CFA6 > w_CFA8) {
                        w_CFAE++;
                        b_FD7E_2 = 1;
                        if (w_F986 < c_487FA) {
                            w_F986 = c_487FA;
                            b_FD7E_8 = 1;
                        }
                        v_E575 = v_E574;
                        return;
                    }
                } else
                    b_FD22_14 = 1;
                v_E575 = (v_E575 + 1) & 7;
            } while (v_E575 != v_E574);
        } else {
            b_FD22_14 = 0;
            v_E575 = v_E574;
        }
    } else if (!b_FD24_0) {
        v_C21A--;
        if (v_C21A == 0) {
            b_FD24_0 = 1;
            w_CFA6 = 0;
            w_CFA8 = 0;
            v_C219 = 0;
            b_FD22_14 = 0;
        }
    }
}

extern bit b_FD4C_5, b_FD4C_6, b_FD22_9;
extern uint8 v_C187;                    /* 0110C6: 0xC187 */
extern uint8 v_E517;                    /* 0110C6: 0xE517 */
extern const uint8 c_48FBE[];           /* 0110C6: 0x48FBE */
extern const uint8 c_4F635[];           /* 0110C6: 0x4F635 */
extern const uint8 c_48297;             /* 0110C6: 0x48297 */

/* Accumulate the engine stop counter and set the stop lock flag
 * (counterpart of MS43 fsd_stop_max). */
void f_318D6(void) /* 0110C6: 0x318D6 */
{
    if (!b_FD4C_6) {
        f_60B40((uint16)c_48FBE, v_C187);
        v_E517 = add_u8_sat(v_E517, f_60BDE((uint16)c_4F635));
        b_FD4C_6 = 1;
    }
    b_FD4C_5 = v_E517 > c_48297;
    b_FD22_9 = 1;
}

extern uint16 w_FCB0;                   /* 0110C6: 0xFCB0 */
extern uint16 w_FC92;                   /* 0110C6: 0xFC92 */
extern uint16 w_FC94;                   /* 0110C6: 0xFC94 */
extern uint16 w_FCB4;                   /* 0110C6: 0xFCB4 */
extern uint16 w_FCAA;                   /* 0110C6: 0xFCAA */
extern uint16 w_FCB2;                   /* 0110C6: 0xFCB2 */
extern uint16 w_FC8E;                   /* 0110C6: 0xFC8E */
extern uint16 w_FC90;                   /* 0110C6: 0xFC90 */
extern uint16 w_FCA2;                   /* 0110C6: 0xFCA2 */
extern uint16 w_FCA0;                   /* 0110C6: 0xFCA0 */
extern uint16 w_FCA6;                   /* 0110C6: 0xFCA6 */
extern uint16 w_FCA4;                   /* 0110C6: 0xFCA4 */
extern uint16 w_FC98;                   /* 0110C6: 0xFC98 */
extern uint16 w_FC96;                   /* 0110C6: 0xFC96 */
extern uint16 w_FCBA;                   /* 0110C6: 0xFCBA */
extern uint16 w_FCBC;                   /* 0110C6: 0xFCBC */
extern uint16 w_FCAE[];                 /* 0110C6: 0xFCAE */
extern uint8 v_E561;                    /* 0110C6: 0xE561 */
extern uint8 v_E562;                    /* 0110C6: 0xE562 */
extern uint16 w_FC9E;                   /* 0110C6: 0xFC9E */
extern uint16 w_FC9C;                   /* 0110C6: 0xFC9C */
extern uint16 w_FCA8;                   /* 0110C6: 0xFCA8 */
extern bit b_FD1C_10;

/* Return the selected ADC or sensor value (counterpart of MS43 temp_adc_sample). */
uint16 f_22D18(uint8 sel, uint16 v) /* 0110C6: 0x22D18 */
{
    switch (sel) {
    case 0: v = w_FCB0 & 0x03FF; break;
    case 1: v = w_FC92 & 0x03FF; break;
    case 2: v = w_FC94 & 0x03FF; break;
    case 3: v = w_FCB4 & 0x03FF; break;
    case 4: v = w_FCAA & 0x03FF; break;
    case 5: v = w_FCB2 & 0x03FF; break;
    case 6: v = w_FC8E & 0x03FF; break;
    case 7: v = w_FC90 & 0x03FF; break;
    case 8: v = w_FCA2 & 0x03FF; break;
    case 9: v = w_FCA0 & 0x03FF; break;
    case 10: v = w_FCA6 & 0x03FF; break;
    case 11: v = w_FCA4 & 0x03FF; break;
    case 12: v = w_FC98 & 0x03FF; break;
    case 13: v = w_FC96 & 0x03FF; break;
    case 14: v = w_FCBA & 0x03FF; break;
    case 15: v = w_FCBC & 0x03FF; break;
    case 16: v = w_FCAE[0] & 0x03FF; break;
    case 23: v = v_E561; break;
    case 24: v = v_E562; break;
    case 25: v = w_FC9E & 0x03FF; break;
    case 26: v = w_FC9C & 0x03FF; break;
    case 27: v = w_FCA8 & 0x03FF; break;
    default: b_FD1C_10 = 1;
    }
    return v;
}

extern uint16 w_E0DE, w_E0E0, w_E0E2, w_E0E4, w_E0E6, w_E0E8, w_FAB6, w_FD5C;
extern uint16 *w_CE7E;
extern uint8 v_C2F3, v_C2F4;
extern const uint16 c_4870A, c_48486, c_48484, c_4847C, c_4848A, c_48488;
extern bit b_FD12_0, b_FD12_1, b_FD5C_1, b_FD5C_10, b_FD5C_11, b_FD72_1, b_FD72_9;
extern uint16 f_60536(uint16 a, uint16 b);

/* Scale one sensor channel, accept it when it is in range and close to the
 * previous value, and store the difference from the filtered value. */
#define SENS_CHAN(raw, prev, filt, diff, stable, fault, diag, lo, hi) \
    v = f_60536(raw & 0x03FF, c_4870A); \
    if (v >= lo && v <= hi) { \
        if (abs_s16_to_u16(v - prev) < c_4847C || stable) { \
            stable = 0; \
            prev = v; \
            diff = sub_u16_sat(prev, filt); \
            if (diff > 0x7FFF) \
                diff = 0xFFFF; \
            else \
                diff = diff << 1; \
        } else \
            stable = 1; \
    } else { \
        fault = 1; \
        diag = v >> 8; \
    }

void f_3A484(void) /* 0110C6: 0x3A484 */
{
    uint16 v;

    SENS_CHAN(w_FCA6, w_E0DE, w_E0E2, w_E0E6, b_FD12_0, b_FD5C_10, v_C2F3, c_48486, c_48484)
    SENS_CHAN(w_FCA4, w_E0E0, w_E0E4, w_E0E8, b_FD12_1, b_FD5C_11, v_C2F4, c_4848A, c_48488)
    if (b_FD5C_1)
        w_FAB6 = *w_CE7E;
    else if ((w_FD5C & 0x3C00) == 0)
        w_FAB6 = (w_E0E6 >> 1) + (w_E0E8 >> 1);
    else if ((w_FD5C & 0x1400) == 0)
        w_FAB6 = w_E0E6;
    else if ((w_FD5C & 0x2800) == 0)
        w_FAB6 = w_E0E8;
    b_FD72_1 = !b_FD72_9;
}

extern uint16 w_FCA2, w_FCA0, w_E0BC, w_E0BE, w_E0C0, w_E0C2, w_E0B8, w_E0BA, w_E0AA, w_E0FE;
extern volatile uint16 w_FAB2;
extern uint16 *w_CE80;
extern uint8 v_C2F1, v_C2F2;
extern const uint16 c_48712, c_48710, c_48480, c_48716, c_48714, c_486FE;
extern bit b_FD10_14, b_FD10_15, b_FD5C_0, b_FD5C_8, b_FD5C_9, b_FD72_5, b_FD72_13;

#define SENS_CHAN2(raw, prev, filt, diff, stable, fault, diag, lo, hi) \
    v = f_60536(raw & 0x03FF, c_4870A); \
    if (v >= lo && v <= hi) { \
        if (abs_s16_to_u16(v - prev) > c_48480) { \
            if (abs_s16_to_u16(v - prev) < c_4847C || stable) { \
                stable = 0; \
                prev = v; \
                diff = sub_u16_sat(prev, filt); \
                if (diff > 0x7FFF) \
                    diff = 0xFFFF; \
                else \
                    diff = diff << 1; \
            } else \
                stable = 1; \
        } else \
            stable = 0; \
    } else { \
        fault = 1; \
        diag = v >> 8; \
    }

void f_3A2F2(void) /* 0110C6: 0x3A2F2 */
{
    uint16 v;

    SENS_CHAN2(w_FCA2, w_E0BC, w_E0C0, w_E0B8, b_FD10_14, b_FD5C_8, v_C2F1, c_48712, c_48710)
    SENS_CHAN2(w_FCA0, w_E0BE, w_E0C2, w_E0BA, b_FD10_15, b_FD5C_9, v_C2F2, c_48716, c_48714)
    if (b_FD5C_0) {
        w_FAB2 = *w_CE80;
        w_E0AA = *w_CE80;
    } else {
        w_E0AA = (w_E0B8 >> 1) + (w_E0BA >> 1);
        if ((w_FD5C & 0x3300) == 0)
            w_FAB2 = w_E0AA;
        else if ((w_FD5C & 0x1100) == 0)
            w_FAB2 = w_E0B8;
        else if ((w_FD5C & 0x2200) == 0)
            w_FAB2 = w_E0BA;
    }
    if (!b_FD5C_2)
        w_FAB2 = mul_u16_q15_sat(w_FAB2, w_E0FE);
    else if (!b_FD5C_3)
        w_FAB2 = sub_u16_sat(w_FAB2, c_486FE);
    b_FD72_5 = !b_FD72_13;
}

extern uint16 w_FCA8;
extern uint16 w_FCAE[];
extern uint8 v_E63A, v_E63B;
extern uint16 w_FDAA;
extern bit b_FD26_8, b_FD26_14, b_FD12_6;

extern far_uint8 fv_10000;

void f_75CD8(void) /* 0110C6: 0x75CD8 */
{
    w_FCAE[v_E63A] = w_FCA8 & 0x03FF;
    if (b_FD26_8) {
        v_E63A = 6;
        b_FD26_8 = 0;
    } else if (b_FD26_14) {
        v_E63A = 7;
        b_FD26_14 = 0;
    } else {
        v_E63B++;
        if (v_E63B >= 6) {
            v_E63B = 0;
            b_FD12_6 = 1;
        }
        v_E63A = v_E63B;
    }
    w_FDAA &= 0xFFF8;
    w_FDAA |= v_E63A;
    _atomic(3);
    { uint16 t = w_FDAA; fv_10000 = t; }
}

extern bit b_FD12_1, b_FD12_0, b_FD5C_12, b_FD90_5, b_FD90_10, b_FD90_11, b_FD82_6;
extern uint16 w_FAB8, w_E0F4, w_CFEE;
extern uint8 v_C60B, v_FAC0, v_CAF8, v_CB34, v_CB40;
extern struct fmon v_CAEE[], v_CB2A[], v_CB36[];
extern const uint8 c_527E8[], c_52838[], c_52848[];
extern void f_3A484(void);              /* 0110C6: 0x3A484 */
extern void fmon_report(struct fmon *o, const uint8 *t); /* 0110C6: 0x24722 */
extern volatile uint16 S0TIC_F16C, CCM5_FF24;
#if SW_GEN >= 0x0110C6
#define SENS_FLT_CLR_1 0xFFDF
#define SENS_FLT_CLR_2 0xFBFF
#define SENS_FLT_CLR_3 0xF7FF
#else
#define SENS_FLT_CLR_1 0xFFEF
#define SENS_FLT_CLR_2 0xFDFF
#define SENS_FLT_CLR_3 0xFBFF
#endif

/* Initialize the sensor fault monitors. */
void f_38AC4(void) /* 0110C6: 0x38AC4 */
{
    b_FD12_1 = 1;
    b_FD12_0 = 1;
    f_3A484();
    w_FAB8 = 0;
    w_E0F4 = 0;
    v_C60B = 0;
    v_FAC0 = 0;
    b_FD5C_12 = 1;
    fmon_report(v_CAEE, c_527E8);
    b_FD90_5 = b_FD82_6;
    if (v_CAF8 & 0x20)
        w_CFEE &= SENS_FLT_CLR_1;
    fmon_report(v_CB2A, c_52838);
    b_FD90_10 = b_FD82_6;
    if (v_CB34 & 0x20)
        w_CFEE &= SENS_FLT_CLR_2;
    fmon_report(v_CB36, c_52848);
    b_FD90_11 = b_FD82_6;
    if (v_CB40 & 0x20)
        w_CFEE &= SENS_FLT_CLR_3;
    _bfld(S0TIC_F16C, 0x00FF, 0x0000);
    _bfld(CCM5_FF24, 0x0F00, 0x0200);
}


/* Oil temperature acquisition and plausibility diagnosis (counterpart of MS43 toil_diag). */
extern uint8 v_C17D;                    /* 0110C6: 0xC17D */
extern uint8 v_C425;
extern uint8 f_609A4(uint16 curve);
extern void fmon_report_tstinit(struct fmon *o, const uint8 *t, uint8 c, uint8 d);
extern void f_60882(uint16 tab, uint8 x);
extern uint16 w_FCB0;
extern const uint8 c_48CE8[], c_4DE43[];
extern const uint8 c_4837F, c_48381, c_4837C, c_481C6, c_4820E, c_4837A, c_4837B, c_483AE;
extern const uint8 c_521F8[];
extern bit b_FD3A_9, b_FD3A_14, b_FD84_6, b_FD06_7, b_FD26_0;

void f_3E46A(void) /* 0110C6: 0x3E46A */
{
    uint8 d, old;

    old = v_C425;
    v_C17D = (w_FCB0 & 0x03FF) >> 2;
    f_60882((uint16)c_48CE8, v_C17D);
    v_C425 = f_609A4((uint16)c_4DE43);
    if (v_C425 > c_4837F) {
        fmon_fault_type = 2;
        v_C425 = old;
    } else if (v_C425 < c_48381 && b_FD3A_9) {
        fmon_fault_type = 1;
        v_C425 = old;
    } else {
        if (old <= v_C425)
            d = v_C425 - old;
        else
            d = old - v_C425;
        if (d > c_4837C && !b_FD3A_14) {
            v_C425 = old;
            b_FD3A_14 = 1;
        } else
            b_FD3A_14 = 0;
    }
    if (b_FD26_0) {
        fmon_report_tstinit(FMON_REC(6), c_521F8, c_481C6, c_4820E);
        b_FD84_6 = b_FD82_6;
        if (FMON(6).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, 6);
    } else
        fmon_fault_type = 0;
    if (b_FD84_6) {
        if (b_FD06_7)
            v_C425 = c_4837A;
        else if (v_C424 < c_483AE)
            v_C425 = c_4837B;
        else
            v_C425 = c_4837A;
    }
}


extern uint8 v_C424;
extern const uint8 c_48C21[], c_4AFEE[];
extern uint16 w_FA36, w_E06C, w_E06A, w_E068, w_E066, w_E064;
extern bit b_FD06_13, b_FD08_1, b_FD08_2, b_FDB8_3;
extern void f_60882(uint16 tab, uint8 x);
extern uint16 f_609D8(uint16 curve);
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);

/* Compute the sensor value and copy it to five words. */
void f_36AA6(void) /* 0110C6: 0x36AA6 */
{
    f_60882((uint16)c_48C21, v_C424);
#if SW_GEN >= 0x0110AB
    w_E064 = w_E066 = w_E068 = w_E06A = w_E06C = mul_u16_q15_sat(f_609D8((uint16)c_4AFEE), w_FA36);
#else
    w_E064 = mul_u16_q15_sat(f_609D8((uint16)c_4AFEE), w_FA36);
#endif
#if SW_GEN >= 0x0110AB
#if SW_GEN >= 0x0110C6
    b_FD06_13 = 0;
    b_FD08_1 = 0;
    b_FD08_2 = 0;
#else
    b_FDB8_3 = 0;
    b_FD06_13 = 0;
#endif
#endif
}

extern uint16 w_CF06;
extern const uint16 c_48458, c_48718;
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern uint16 sub_u16_sat(uint16 a, uint16 b);

/* Scale the stored word by the argument and subtract a calibration word. */
uint16 f_36242(uint16 x) /* 0110C6: 0x36242 */
{
    return sub_u16_sat(muldiv_u16_sat(w_CF06, c_48458, x << 4), c_48718);
}

#if SW_GEN >= 0x0110AB
extern uint8 v_C2F0, v_C60A, v_FAB3;
extern uint16 w_E104, w_E0C4, w_E0C6, w_E0C8, w_E0CA, w_E0CC, w_E0CE;
extern void f_3A2F2(void);

/* Initialise the sensor filter state from the current filtered value. */
void f_38496(void) /* 0110C6: 0x38496 */
{
    v_C2F0 = 0xFF;
    w_E104 = 0xFFFF;
    b_FD10_15 = 1;
    b_FD10_14 = 1;
    w_E0C4 = w_E0C0;
    w_E0C6 = w_E0C2;
    f_3A2F2();
    v_C60A = v_FAB3;
    w_E0CE = w_FAB2;
    w_E0CC = w_FAB2;
    w_E0CA = w_FAB2;
    w_E0C8 = w_FAB2;
}
#endif

#if SW_GEN >= 0x0110C6
#define TCO_MAP_FLT 114
#else
#define TCO_MAP_FLT 112
#endif

extern bit b_FD02_11, b_FD02_13, b_FD08_4, b_FD26_0, b_FD40_15, b_FD42_0;
extern bit b_FD5E_7, b_FD5E_13, b_FD5E_14, b_FD5E_15;
extern bit b_FD82_6, b_FD8C_12, b_FD90_10, b_FD92_2, b_FD94_8;
extern uint8 v_C190, v_C1E0, v_C373, v_C42E, v_C43C, v_C43D, v_C43E, v_C43F, v_C440, v_C441;
extern uint8 v_FA5A, v_FA5B, v_FAB3, v_F968, v_F969;
extern uint16 w_FA5A, w_FAB6;
extern volatile uint16 w_F968;
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern const uint8 c_4819C, c_481E1, c_482EA, c_482EB, c_482EF, c_482F1;
extern const uint8 c_482F3, c_482F4, c_482F5;
extern const uint16 c_486C4, c_486F4, c_486F6, c_4870E;
extern const uint8 c_48B8E[], c_48BF0[], c_4D5E3[], c_4F68C[], c_4F692[], c_528B8[];
extern const uint16 c_4CBC6[], c_4CBD2[];
extern uint8 f_6019E(uint8 a, uint8 b);                     /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);                  /* 0110C6: 0x601AE */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 tab);                           /* 0110C6: 0x609A4 */
extern void f_60B40(uint16 tab, uint8 x);                   /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 tab);                           /* 0110C6: 0x60BDE */
extern uint16 f_60BEA(uint16 tab);                          /* 0110C6: 0x60BEA */
extern void fmon_report(struct fmon *o, const uint8 *t);    /* 0110C6: 0x24722 */

#if SW_GEN < 0x0110AB
extern const uint8 c25_482BF, c25_482C2;
extern const uint8 c25_4D3A7[];
extern bit b25_FD3C_10, b25_FD68_6, b25_FD78_4, b25_FD80_1, b25_FD82_0;
#endif

/* Map-controlled thermostat coolant temperature target and fault monitor. */
void f_343C8(void) /* 0110C6: 0x343C8 */
{
    uint8 lim;

    if (b_FD5E_14) {
        if (!b_FD5E_15) {
            v_C441 = v_C42E;
            if (b_FD5E_7 && v_C441 <= v_FA5B) {
                if (v_C441 < c_482EB)
                    v_FA5B = c_482EB;
                else
                    v_FA5B = v_C441;
                v_FA5A = 0;
            }
            b_FD5E_15 = 1;
            v_C1E0 = 0;
        } else {
            if (b_FD40_15)
#if SW_GEN >= 0x0110AB
                v_C441 = 0xFF;
#else
                v_C441 = c25_482BF;
#endif
            else
                v_C441 = f_6019E(v_C42E, c_482F1);

            if ((b_FD02_11 | b_FD02_13) && w_FAB2 > c_4870E) {
                v_C1E0 = f_6019E(v_C1E0, c_4819C);
                if (v_C1E0 >= c_481E1) {
                    v_C1E0 = c_481E1;
                    fmon_fault_type = 1;
                    FLT_REPORT(TCO_MAP_FLT, c_528B8, b_FD92_2);
                }
            } else if (!(b_FD02_11 | b_FD02_13) && w_FAB2 <= c_4870E) {
                if (v_C1E0 == 0) {
                    FLT_REPORT(TCO_MAP_FLT, c_528B8, b_FD92_2);
                } else {
                    v_C1E0--;
                }
            }
        }

        if (v_C441 < c_482EB || (b_FD02_11 | b_FD02_13) || b_FD92_2 || b_FD94_8) {
            v_C441 = c_482EB;
        } else {
#if SW_GEN >= 0x0110AB
            f_60882((uint16)c_48BF0, v_FAB3);
            lim = f_609A4((uint16)c_4D5E3);
            if (lim < v_C441)
                v_C441 = lim;
            f_60B40((uint16)c_48B8E, v_C373);
            if (b_FD42_0)
                lim = f_60BDE((uint16)c_4F68C);
            else
                lim = f_60BDE((uint16)c_4F692);
            if (lim < v_C441)
                v_C441 = lim;
            if (b_FD5E_13 || (b_FD90_10 && w_FAB6 >= c_486C4)) {
                if (v_C441 > c_482EA)
                    v_C441 = c_482EA;
            }
#else
            if (b_FD5E_13 || (b_FD90_10 && w_FAB6 >= c_486C4)) {
                if (v_C441 > c_482EA)
                    v_C441 = c_482EA;
            } else {
                if (v_C441 > c25_482BF)
                    v_C441 = c25_482BF;
            }
#endif
        }
    } else {
        b_FD5E_15 = 0;
        v_C441 = 0xFF;
    }

#if SW_GEN < 0x0110AB
    if (b25_FD80_1 || b25_FD3C_10) {
        f_60882((uint16)c_48BF0, v_FAB3);
        lim = f_609A4((uint16)c_4D5E3);
        if (lim < v_C441)
            v_C441 = lim;
    }
    if (b25_FD78_4) {
        if (c25_482C2 < v_C441)
            v_C441 = c25_482C2;
    }
    if (b_FD90_10) {
        f_60882((uint16)c_48BF0, v_FAB3);
        lim = f_609A4((uint16)c25_4D3A7);
        if (lim < v_C441)
            v_C441 = lim;
    }
#endif

    if (v_C441 != v_FA5B) {
        if (v_C441 > v_FA5B) {
            f_60B40((uint16)c_48B8E, v_C373);
            if (b_FD42_0) {
                if (b_FD8C_12)
                    w_F968 = c_486F6;
                else
                    w_F968 = f_60BEA((uint16)c_4CBD2);
            } else {
#if SW_GEN >= 0x0110AB
                if (b_FD08_4)
#else
                if (b25_FD68_6 || (b25_FD78_4 && (b25_FD82_0 || b_FD08_4)))
#endif
                    w_F968 = c_486F6;
                else
                    w_F968 = f_60BEA((uint16)c_4CBC6);
            }
            w_FA5A = f_601AE(w_FA5A, w_F968);
            if (v_C441 <= v_FA5B) {
                v_FA5B = v_C441;
                v_FA5A = 0;
            }
        } else if (!b_FD5E_7) {
            if (v_C43C > v_C441) {
                b_FD5E_7 = 1;
                if (v_C42E >= v_C441)
                    v_FA5B = v_C42E;
                else
                    v_FA5B = v_C441;
                v_FA5A = 0;
            }
        } else {
            w_F968 = f_60220(w_FA5A, c_486F4);
            if (v_C42E > v_C441)
                lim = v_C42E;
            else
                lim = v_C441;
            if (lim > v_F969) {
                v_F969 = lim;
                v_F968 = 0;
            }
            if (w_F968 < w_FA5A)
                w_FA5A = w_F968;
        }
    }

    if (b_FD5E_7) {
        v_C43F = c_482EF;
        v_C190 = c_482F3;
        v_C440 = c_482F5;
        v_C43E = f_6019E(v_FA5B, c_482F4);
        if (v_C43E > v_C43D)
            v_C43E = v_C43D;
    }
}

/* Secondary air / cat heating state machine and exhaust temp delta monitor */
extern uint16 w_FD5A;
extern bit b_FD08_14, b_FD14_13, b_FD40_10, b_FD4A_15, b_FD4C_1, b_FD5A_0, b_FD5A_1;
extern bit b_FD5A_5, b_FD5A_6, b_FD5A_7, b_FD5A_8, b_FD7E_8;
#if SW_GEN >= 0x0110C6
extern bit b_FD1A_1;
extern const uint8 c_4824A;
#endif
extern uint8 v_C42E, v_C442, v_C60A, v_FAB1, v_FAB5;
extern uint16 w_E0C0, w_E0C2, w_E0C4, w_E0C6, w_E0CE, w_E1DC, w_E328, w_E510;
extern uint16 w_F986, w_F9B2, w_F9DA, w_FA22, w_FAB4;
extern volatile uint16 w_FAAE;
extern const uint8 c_48191, c_48194, c_48195, c_48196, c_482D5, c_482DE;
extern const uint8 c_4833E, c_48347, c_483FA;
extern const uint16 c_4847E, c_4867A;
extern const uint8 c_488E0[], c_48F04[], c_495A2[], c_4CF1B[], c_4CF21[];
extern const uint8 c_4F421[], c_4F425[], c_4F429[], c_4F441[];
#if SW_GEN < 0x0110AB
extern uint8 v_CB01;
extern const uint8 c_4819E;
extern const uint8 c_4F46A[];
#endif
extern void f_1108C(void);                                      /* 0110C6: 0x1108C */
extern void f_13210(void);                                      /* 0110C6: 0x13210 */
extern void f_60882(uint16 tab, uint16 x);                      /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 tab);                               /* 0110C6: 0x609A4 */
extern void f_60B40(uint16 tab, uint16 x);                      /* 0110C6: 0x60B40 */
extern void f_60B90(uint16 tab, uint16 x);                      /* 0110C6: 0x60B90 */
extern uint8 f_60BDE(uint16 tab);                               /* 0110C6: 0x60BDE */

void f_384E0(void) /* 0110C6: 0x384E0 */
{
    _bfld(w_FD5A, 0x01F1, 0x0000);
    if (v_FAB1 >= c_48196) {
        b_FD5A_0 = 1;
        w_E0C4 = w_E0C0;
        w_E0C6 = w_E0C2;
        f_60B90((uint16)c_495A2, w_FA22);
        if (f_60BDE((uint16)c_4F441) < v_C60A)
            b_FD14_13 = 1;
        else
            b_FD14_13 = 0;
#if SW_GEN >= 0x0110C6
        if (f_60BDE((uint16)c_4F429) <= v_C60A)
            b_FD5A_1 = 1;
        else
            b_FD5A_1 = 0;
        if (v_C60A >= c_4824A) {
            if (!b_FD1A_1) {
                f_1108C();
                b_FD1A_1 = 1;
            }
        } else {
            b_FD1A_1 = 0;
        }
#else
        if (f_60BDE((uint16)c_4F429) <= v_C60A) {
            if (!b_FD5A_1)
                f_1108C();
            b_FD5A_1 = 1;
        } else {
            b_FD5A_1 = 0;
        }
#endif
        switch (w_E1DC) {
        case 0:
            if (!b_FD4A_15)
                w_E1DC = 1;
            break;
        case 1:
            if (b_FD5A_1 && v_C42E >= c_482DE &&
                (w_E510 >= c_4867A || v_C42E >= c_482D5)) {
                b_FD40_10 = 1;
                w_E1DC = 2;
            }
            break;
        case 2:
            if (!b_FD5A_1 || v_C42E < c_482DE) {
                b_FD40_10 = 0;
                w_E328 = 0;
                w_E1DC = 1;
            } else if (v_C442 > c_483FA) {
                w_F9DA = c_48347;
                b_FD08_14 = 0;
                w_E1DC = 3;
            }
            break;
        case 3:
            if (b_FD08_14) {
                b_FD40_10 = 0;
                w_E328 = 0;
                w_E1DC = 4;
            } else if (!b_FD5A_1 || v_C42E < c_482DE) {
                b_FD40_10 = 0;
                w_E328 = 0;
                w_E1DC = 1;
            }
            break;
        case 4:
            if (!b_FD5A_1 || v_C42E < c_482DE)
                w_E1DC = 1;
            break;
        }
    } else {
        b_FD40_10 = 0;
        w_E328 = 0;
        b_FD5A_1 = 0;
    }

    if (w_FAAE < w_E0CE) {
        b_FD5A_7 = 1;
        w_FAB4 = w_E0CE - w_FAAE;
#if SW_GEN < 0x0110AB
        if (v_FAB5 >= c_4819E)
#else
        if (v_FAB5 >= c_48194)
#endif
            b_FD5A_8 = 1;
        if (v_FAB5 > c_48191 && !b_FD4C_1) {
            b_FD4C_1 = 1;
            w_F9B2 = c_4833E;
        }
        f_60882((uint16)c_488E0, v_FAB1);
        if (f_609A4((uint16)c_4CF1B) <= v_FAB5 && w_F986 < c_4847E) {
            w_F986 = c_4847E;
            b_FD7E_8 = 1;
        }
    } else {
        w_FAB4 = w_FAAE - w_E0CE;
#if SW_GEN < 0x0110AB
        f_60B40(0x0D1Du, v_C42E); /* v25 axis 0x48D1D */
#else
        f_60B40((uint16)c_48F04, v_C42E);
#endif
        if (f_60BDE((uint16)c_4F425) <= v_FAB5)
            b_FD5A_6 = 1;
        if (v_FAB5 < c_48195)
            b_FD5A_7 = 1;
        else
            b_FD5A_7 = 0;
        f_60B40((uint16)c_48F04, v_C42E);
        if (f_60BDE((uint16)c_4F421) <= v_FAB5) {
            b_FD5A_5 = 1;
#if SW_GEN < 0x0110AB
            v_CB01 = f_60BDE((uint16)c_4F46A);
#endif
        }
        f_13210();
        f_60882((uint16)c_488E0, v_FAB1);
        if (f_609A4((uint16)c_4CF21) <= v_FAB5 && w_F986 < c_4847E) {
            w_F986 = c_4847E;
            b_FD7E_8 = 1;
        }
    }
}

/* Coolant temperature (TCO) ADC linearization, glitch filter, substitute model,
 * and plausibility / thermostat monitoring. */
extern uint8 f_603AA(uint16 a, uint16 b);                   /* 0110C6: 0x603AA */

extern bit b_FD06_7, b_FD3A_12, b_FD3C_2, b_FD42_3;
extern bit b_FD80_7, b_FD80_8, b_FD80_9, b_FD80_10, b_FD80_11, b_FD80_12;
extern bit b_FD84_8, b_FD88_2;
#if SW_GEN >= 0x0110C6
extern bit b_FD06_1, b_FD24_1, b_FD24_2, b_FD80_3, b_FD84_9, b_FD96_2;
#endif

extern uint16 w_FCB4;                   /* 0110C6: 0xFCB4 */
extern uint16 w_CF08;                   /* 0110C6: 0xCF08 */
extern uint8 v_C17E;                    /* 0110C6: 0xC17E */
extern uint8 v_C184;                    /* 0110C6: 0xC184 */
extern uint8 v_C185;                    /* 0110C6: 0xC185 */
extern uint8 v_C187;                    /* 0110C6: 0xC187 */
extern uint8 v_C1BB;                    /* 0110C6: 0xC1BB */
extern uint8 v_C1BC;                    /* 0110C6: 0xC1BC */
extern uint8 v_C2D4;                    /* 0110C6: 0xC2D4 */
extern uint8 v_C2D5;                    /* 0110C6: 0xC2D5 */
extern uint8 v_C2D6;                    /* 0110C6: 0xC2D6 */
extern uint8 v_C2D7;                    /* 0110C6: 0xC2D7 */
extern uint8 v_C2D8;                    /* 0110C6: 0xC2D8 */
extern uint8 v_C2D9;                    /* 0110C6: 0xC2D9 */
#if SW_GEN >= 0x0110C6
extern uint8 v_C2DA;                    /* 0110C6: 0xC2DA */
extern uint8 v_D038;                    /* 0110C6: 0xD038 */
#endif

extern void f_60916(uint16 a, uint16 b);
extern uint8 f_609A4(uint16 a);
extern uint8 v_C424;
extern uint8 v_C425;
extern const uint8 c_48386;
extern const uint8 c_483B6;
extern const uint8 c_483B8;
extern const uint8 c_483BF;
extern const uint16 c_495DE[];
extern const uint8 c_4E703[];
extern const uint8 c_481CF;
extern const uint8 c_48218;
extern const uint8 c_48364;
extern const uint8 c_48365;
extern const uint8 c_48366;
extern const uint8 c_483B3;
extern const uint8 c_49600[];
extern const uint8 c_4E713[];
extern const uint8 fl_52218[];
extern const uint8 fl_523B8[];
#if SW_GEN >= 0x0110C6
extern const uint8 c_481D0;
extern const uint8 c_48219;
extern const uint8 c_483D8;
extern const uint8 c_483DC;
extern const uint8 fl_52228[];
extern const uint8 fl_52AB8[];
#endif

void f_3E552(void)
{
    uint8 lim;
    uint8 step;
    uint8 diff;
    uint8 old = v_C424;

    w_CF08 = w_FCB4 & 0x03FF;
    v_C17E = w_CF08 >> 2;
    f_60916((uint16)c_495DE, w_CF08);
    if ((v_C424 = f_609A4((uint16)c_4E703)) > c_483B8) {
        fmon_fault_type = 2;
        v_C424 = old;
    } else if ((v_C424 < c_483BF && v_C425 < c_48386 && b_FD3A_9) ||
               (v_C424 < c_483BF && v_C425 >= c_48386)) {
        fmon_fault_type = 1;
        v_C424 = old;
    } else {
        if (old <= v_C424)
            diff = v_C424 - old;
        else
            diff = old - v_C424;
        if (diff > c_483B6 && !b_FD3A_12) {
            v_C424 = old;
            b_FD3A_12 = 1;
        } else {
            b_FD3A_12 = 0;
            if (b_FD88_2)
                v_C424 = old;
        }
    }
    FLT_REPORT4(8, fl_52218, c_481CF, c_48218, b_FD84_8)
#if SW_GEN >= 0x0110C6
    if (!b_FD3C_0 && v_D038)
        v_D038--;
    if (!b_FD3C_0 && !b_FD24_1 && !v_D038) {
        if (b_FD24_2)
            fmon_fault_type = 1;
        FLT_REPORT(9, fl_52228, b_FD84_9)
        b_FD24_1 = 1;
    }
#endif
    if (!b_FD3C_0 && !b_FD3C_1 && (b_FD06_7 || !b_FD80_12
#if SW_GEN >= 0x0110C6
        || !b_FD80_3
#endif
        )) {
        if (!v_C184) {
            v_C184 = 0x14;
            f_60916((uint16)c_49600, maf_kgh);
            step = f_609A4((uint16)c_4E713);
            if ((v_C185 = add_u8_sat(old, step)) > c_483B3)
                v_C185 = c_483B3;
            if (b_FD06_7)
                v_C424 = v_C185;
            if (b_FD42_3) {
                if (!b_FD80_7 && !b_FD3C_0 && !b_FD3C_5) {
                    v_C2D6--;
                    if (!v_C2D6)
                        b_FD80_7 = 1;
                }
                if (!b_FD80_12) {
                    if (!b_FD84_8) {
                        if (b_FD3C_2) {
                            if (b_FD80_8) {
                                v_C2D9 = 0;
                                b_FD80_9 = 0;
                                b_FD80_10 = 0;
                                b_FD80_8 = 0;
                            }
                            if (!b_FD80_11) {
                                if (!b_FD80_10) {
                                    if (v_C2D7++ >= c_48364) {
                                        if (c_48365) {
                                            b_FD80_10 = 1;
                                            v_C2D8++;
                                        } else
                                            b_FD80_11 = 1;
                                    }
                                } else {
                                    if (v_C2D8++ >= c_48365) {
                                        b_FD80_10 = 0;
                                        b_FD80_11 = 1;
                                    }
                                }
                            }
                        } else {
                            v_C2D7 = 0;
                            v_C2D8 = 0;
                            b_FD80_11 = 0;
                            if (b_FD3C_5) {
                                b_FD80_8 = 1;
                                if (!b_FD80_9) {
                                    b_FD80_10 = 1;
                                    if (v_C2D9++ >= c_48366) {
                                        b_FD80_10 = 0;
                                        b_FD80_9 = 1;
                                    }
                                }
                            } else {
                                v_C2D9 = 0;
                                b_FD80_9 = 0;
                                b_FD80_10 = 0;
                                b_FD80_8 = 0;
                            }
                        }
                        if (!b_FD80_10) {
                            if (!b_FD80_9) {
                                if ((v_C2D5 = add_u8_sat(v_C2D5, step)) > c_483B3)
                                    v_C2D5 = c_483B3;
                            } else {
                                if ((v_C2D5 = sub_u8_sat(v_C2D5, step)) < v_C187)
                                    v_C2D5 = v_C187;
                            }
                        }
                        if (b_FD3C_2)
                            lim = v_C1BC;
                        else
                            lim = v_C1BB;
                        if (lim > v_C2D5)
                            v_C2D4 = f_603AA(sub_u8_sat(lim, v_C2D5), (uint16)step << 8);
                        else {
                            v_C2D4 = 0;
                            if (b_FD80_7) {
                                if (lim >= v_C424)
                                    fmon_fault_type = 1;
                                FLT_REPORT(FLT_TCO_PLAUS, fl_523B8, b_FD88_2)
                                b_FD80_12 = 1;
                            }
                        }
                    } else
                        b_FD80_12 = 1;
                }
#if SW_GEN >= 0x0110C6
                if (b_FD06_1 && b_FD80_7 && !b_FD80_3 && !v_C2D4 && !b_FD84_8) {
                    if (v_C187 < c_483D8 && abs_s16_to_u16(v_C424 - v_C326) < c_483DC) {
                        if ((v_C2DA = add_u8_sat(v_C2DA, c_481D0)) >= c_48219) {
                            fmon_fault_type = 1;
                            FLT_REPORT(146, fl_52AB8, b_FD96_2)
                            b_FD80_3 = 1;
                        }
                    } else {
                        if ((v_C2DA = sub_u8_sat(v_C2DA, 1)) == 0) {
                            FLT_REPORT(146, fl_52AB8, b_FD96_2)
                            b_FD80_3 = 1;
                        }
                    }
                }
#endif
            }
        } else {
            v_C184--;
            v_C185 = old;
        }
    }
    if (b_FD84_8 || b_FD88_2
#if SW_GEN >= 0x0110C6
        || b_FD24_2
#endif
        )
        b_FD06_7 = 1;
    else
        b_FD06_7 = 0;
}

/* Target air-mass / torque load-limit interpolation, slew filtering, and
 * reserve/deceleration state flags. */
extern void f_608CA(uint16 tab, uint8 x);                   /* 0110C6: 0x608CA */
extern void f_6095A(uint16 tab, uint16 y);                  /* 0110C6: 0x6095A */
extern uint16 f_609D8(uint16 tab);                          /* 0110C6: 0x609D8 */
extern uint8 f_60A0C(uint16 tab);                           /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(uint16 tab);                          /* 0110C6: 0x60AA4 */
extern uint16 f_6071A(uint16 a, uint16 b, sint16 k);        /* 0110C6: 0x6071A */
extern uint16 f_60174(uint16 a, sint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_60562(uint16 a, uint16 b);                  /* 0110C6: 0x60562 */

extern bit b_FD24_3, b_FD24_7, b_FD24_8, b_FD24_9;
extern bit b_FD5A_9, b_FD5C_5, b_FD5E_8, b_FD5E_9, b_FD5E_12;
extern bit b_FD64_7, b_FD78_9, b_FD90_10;

extern uint8 v_C1E5;                    /* 0110C6: 0xC1E5 */
extern sint8 v_C2E9;                    /* 0110C6: 0xC2E9 */
extern uint8 v_C60B;                    /* 0110C6: 0xC60B */
extern uint8 v_CE68;                    /* 0110C6: 0xCE68 */
extern uint8 v_E5BF;                    /* 0110C6: 0xE5BF */
extern uint16 w_E0AA;                   /* 0110C6: 0xE0AA */
extern uint16 w_E0D6;                   /* 0110C6: 0xE0D6 */
extern uint16 w_E0D8;                   /* 0110C6: 0xE0D8 */
extern uint16 w_E0DA;                   /* 0110C6: 0xE0DA */
extern uint16 w_E0DC;                   /* 0110C6: 0xE0DC */
extern uint16 w_E0EA;                   /* 0110C6: 0xE0EA */
extern volatile uint16 w_E0EC;                   /* 0110C6: 0xE0EC */
extern uint16 w_E0EE;                   /* 0110C6: 0xE0EE */
extern uint16 w_E0F0;                   /* 0110C6: 0xE0F0 */
extern uint16 w_E110;                   /* 0110C6: 0xE110 */
extern uint16 w_FA5C;                   /* 0110C6: 0xFA5C */
extern uint16 w_FAB0;                   /* 0110C6: 0xFAB0 */
extern volatile uint16 w_FAB2;          /* 0110C6: 0xFAB2 */
extern uint16 w_FAB6;                   /* 0110C6: 0xFAB6 */
extern uint16 w_FABA;                   /* 0110C6: 0xFABA */
extern uint16 w_FB0A;                   /* 0110C6: 0xFB0A */
extern uint16 w_FB0E;                   /* 0110C6: 0xFB0E */
extern uint16 w_FB2C;                   /* 0110C6: 0xFB2C */
extern uint16 w_FB2E;                   /* 0110C6: 0xFB2E */
extern uint16 w_FB1E;                   /* 0110C6: 0xFB1E */
extern uint16 w_FB24;                   /* 0110C6: 0xFB24 */
#if SW_GEN < 0x0110AB
extern uint16 w_FB1C;                   /* 0110C6: 0xFB1C */
#endif

extern const uint16 c_48454;
extern const uint16 c_48476;
extern const uint16 c_4848C;
extern const uint16 c_4848E;
extern const uint16 c_48490;
extern const uint16 c_48492;
extern const uint16 c_486A6;
extern const uint16 c_486AC;
extern const uint16 c_486C2;
extern const uint16 c_486C8;
extern const uint16 c_486CA;
extern const uint8 c_48BAD[];
extern const uint8 c_48D03[];
extern const uint16 c_49196[];
extern const uint16 c_49296[];
extern const uint16 c_492B8[];
extern const uint16 c_492C6[];
extern const uint16 c_492E0[];
extern const uint16 c_494A4[];
extern const uint16 c_4AD28[];
extern const uint16 c_4AD34[];
extern const uint16 c_4AE54[];
extern const uint16 c_4BAC6[];
extern const uint16 c_4BBB6[];
extern const uint8 c_4D1D4[];
extern const uint8 c_4D587[];
extern const uint8 c_4D593[];
extern const uint8 c_4DE57[];

void f_38B50(void)
{
    uint16 scale;
    uint16 flt;
    uint16 tgt;

    f_608CA((uint16)c_48BAD, v_C42E);
    if (b_FD78_9 && b_FD3C_0 && w_FA5C < c_48454) {
        tgt = (uint16)v_C1E5 << 8;
    } else {
        f_60916((uint16)c_492C6, w_FAAE);
        tgt = f_6071A(f_60AA4((uint16)c_4AD34), f_60AA4((uint16)c_4AE54), v_C2E9);
    }
    w_E0D8 = tgt;

    if (b_FD5E_8) {
        tgt = add_u16_sat(w_FAB8, c_486C8);
        if (!b_FD5E_9 || tgt >= w_FAB2) {
            tgt = w_FAB2;
            b_FD5E_9 = 0;
        }
    } else {
        b_FD5E_9 = 1;
    }

    f_60916((uint16)c_494A4, w_FAAE);
    w_E110 = f_6071A(f_60AA4((uint16)c_4BAC6), f_60AA4((uint16)c_4BBB6), v_C2E9);
    w_E110 = f_60174(w_E110, (sint16)(sint8)v_E5BF << 8);

    if (b_FD90_10) {
        if (tgt > w_E0D6)
            tgt = w_E0D6;
    } else if (b_FD5C_5) {
        w_E0D6 = add_u16_sat(w_E0D6, c_486C8);
        if (tgt < w_E0D6)
            b_FD5C_5 = 0;
        else
            tgt = w_E0D6;
    }

    w_E0DA = sub_u16_sat(w_FAB2, w_E0EC);
    if (b_FD5E_12)
        w_FABA = sub_u16_sat(w_FAB6, w_E0D8);
    else
        w_FABA = sub_u16_sat(w_E0DA, w_E0D8);

    if (w_FAB6 > w_E0AA)
        w_E0EA = add_u16_sat(sub_u16_sat(w_FAB6, w_E0AA), w_E0EC);
    else
        w_E0EA = sub_u16_sat(w_E0EC, sub_u16_sat(w_E0AA, w_FAB6));

    if (tgt > w_FAB8)
        b_FD24_3 = 0;
    else
        b_FD24_3 = 1;

    if (b_FD5A_9) {
        f_60916((uint16)c_492E0, w_FAB6);
        if (b_FD24_3) {
            f_6095A((uint16)c_492B8, sub_u16_sat(w_FAB6, w_E0D8 + w_FABA));
            tgt = f_6075C(w_FAB8, add_u16_sat(tgt, w_FABA), (uint16)f_60A0C((uint16)c_4D593) << 8);
        } else {
            f_6095A((uint16)c_492B8, sub_u16_sat(w_E0D8 + w_FABA, w_FAB6));
            tgt = f_6075C(w_FAB8, add_u16_sat(tgt, w_FABA), (uint16)f_60A0C((uint16)c_4D587) << 8);
        }
    } else if (!b_FD24_3 && (v_C60B == 5 || v_C60B == 3)) {
        f_60916((uint16)c_49296, w_FAB6);
        tgt = f_6075C(w_FAB8, tgt, f_609D8((uint16)c_4AD28));
    }

    if (tgt < w_E0DA)
        w_FAB8 = w_E0DA;
    else if (tgt < c_486C2)
        w_FAB8 = tgt;
    else
        w_FAB8 = c_486C2;

    if (!b_FD64_7 && v_CE68 != 1)
        tgt = add_u16_sat(w_FAB2, c_48492);
    else
        tgt = add_u16_sat(w_FAB0, c_48492);

    if (tgt < w_FAB8 && !b_FD78_9)
        w_FAB8 = tgt;

    if (w_E0EA < c_48476 && w_FABA > 0) {
        w_E0EC = f_6075C(w_E0EC, add_u16_sat(sub_u16_sat(w_E0AA, w_FAB6), c_4848E), c_4848C);
        if (w_E0EC < c_48490)
            w_E0EC = c_48490;
    }

    f_60916((uint16)c_49196, w_FAB6);
    scale = (uint16)f_609A4((uint16)c_4D1D4) << 7;
    flt = f_60562(w_FABA, scale);

    if (b_FD5C_2 && b_FD5C_3) {
        f_60882((uint16)c_48D03, v_C424);
        w_E110 = (uint16)f_609A4((uint16)c_4DE57) << 8;
        w_E0DC = w_FABA;
    } else if (b_FD5E_8) {
        w_E0DC = w_FABA;
    } else if (flt < w_E110) {
        w_E110 -= flt;
        w_E0DC = 0;
    } else {
        w_E0DC = sub_u16_sat(w_FABA, div_frac_u16_sat(w_E110 >> 8, scale));
        w_E110 = 0;
    }

    flt = div_frac_u16_sat(w_E110 >> 8, scale);
    w_E0EE = add_u16_sat(w_FAB6, flt);
    w_E0F0 = add_u16_sat(sub_u16_sat(add_u16_sat(w_E0D8, w_FABA), w_E0DC), flt);

#if SW_GEN >= 0x0110AB
    if (b_FD5A_9 || b_FD5E_12) {
        if (w_E0DC > 0)
            b_FD24_8 = 1;
        else
            b_FD24_8 = 0;
    } else {
        b_FD24_8 = 0;
    }

    if (b_FD5A_9) {
        if (sub_u16_sat(w_FAB6, w_E0D8 + w_FABA) >= c_486CA ||
            w_FB0A + c_486A6 <= w_FB0E)
            b_FD24_7 = 1;
        else if (sub_u16_sat(w_FB1E, w_FB24) < c_486AC)
            b_FD24_7 = 0;
    } else {
        b_FD24_7 = 0;
    }
#else
    if (b_FD5E_12 || b_FD5A_9) {
        if (sub_u16_sat(w_FAB6, w_E0D8 + w_FABA) >= c_486CA ||
            w_FB0A + c_486A6 <= w_FB0E)
            b_FD24_7 = 1;
        else if (b_FD5E_12) {
            if (sub_u16_sat(w_FB1C, w_FB24) < c_486AC)
                b_FD24_7 = 0;
        } else {
            if (sub_u16_sat(w_FB1E, w_FB24) < c_486AC)
                b_FD24_7 = 0;
        }
        if (w_E0DC > 0)
            b_FD24_8 = 1;
        else
            b_FD24_8 = 0;
    } else {
        b_FD24_7 = 0;
        b_FD24_8 = 0;
    }
#endif

    w_FB0E = w_FB0A;
    if (b_FD24_7 || b_FD24_8 || w_FB2C < 0xFFFF || w_FB2E < 0xFFFF)
        b_FD24_9 = 1;
    else
        b_FD24_9 = 0;
}

extern bit b_FD04_0, b_FD04_2, b_FD3A_10, b_FD3A_6, b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD40_4;
extern bit b_FD42_0, b_FD44_4, b_FD44_5, b_FD4A_15, b_FD4A_6, b_FD58_13, b_FD6C_6, b_FD6C_7, b_FD80_14;
extern bit b_FD80_15, b_FD98_5;
extern uint8 v_C182, v_C187, v_C189, v_C18A, v_C18B, v_C19E, v_C19F, v_C1A0;
extern uint8 v_C1A1, v_C1A2, v_C1A8, v_C1B8, v_C1BD, v_C223, v_C302;
extern uint8 v_C303, v_C306, v_C307, v_C30B, v_C312, v_C313, v_C424, v_C425;
extern uint8 v_C426, v_C427, v_C433, v_C435, v_C436, v_C442, v_C444, v_C445;
extern uint8 v_C447, v_C448, v_C452, v_C606, v_C60C, v_CE40, v_CE42, v_CE44;
extern uint8 v_CE47, v_CE4E, v_D089, v_D08A, v_D1F7, v_D1F8, v_E07A, v_E07B;
extern uint8 v_E080, v_E192, v_E193, v_E3FA, v_E3FB, v_E401, v_E4E4, v_E4E5;
extern uint8 v_E4EB, v_FA66, v_FA67, v_FA6A, v_FA6B, v_FA99;
extern uint16 w_CF2A, w_CF2C, w_CF2E, w_E100, w_E108, w_E122, w_E124, w_E126;
extern uint16 w_E128, w_E12A, w_E132, w_E134, w_E15E, w_E160, w_E162, w_E174;
extern uint16 w_E176, w_E178, w_E17A, w_E17C, w_E17E, w_E18A, w_E18E, w_E19A;
extern uint16 w_E200, w_E202, w_E2BC, w_E34A, w_E350, w_E434, w_E43A, w_F970;
extern const uint8 c_48267, c_483B9, c_483C0, c_483D0, c_483DB, c_48400;
extern const uint16 c_487F4;
extern const uint8 c_488BA[], c_488C8[], c_4892C[], c_48941[], c_48953[], c_4895C[], c_4896F[], c_48976[];
extern const uint8 c_4897D[], c_48982[], c_48987[], c_4898C[], c_4899F[], c_489A8[], c_489CC[], c_48A37[];
extern const uint8 c_48AA5[], c_48BA1[], c_48BA8[], c_48BEC[], c_48BF4[], c_48BFF[], c_48D22[], c_48D31[];
extern const uint8 c_48D36[], c_48D90[], c_48DAA[], c_48DB3[], c_48E01[], c_48E17[], c_48E23[], c_48E2C[];
extern const uint8 c_48E30[], c_48E3B[], c_48E46[], c_48E4B[], c_48ECE[], c_48ED3[], c_48EF2[], c_48EFB[];
extern const uint8 c_48F00[], c_48F78[], c_48FB2[], c_49538[], c_49544[], c_49562[], c_49574[], c_4969C[];
extern const uint8 c_49704[], c_49B5A[], c_49C56[], c_49C62[], c_49C7E[], c_49CAA[], c_4AFBA[], c_4AFE2[];
extern const uint8 c_4B88E[], c_4B89A[], c_4B8D2[], c_4B8DE[], c_4B8EA[], c_4B8F6[], c_4B902[], c_4B912[];
extern const uint8 c_4BCB6[], c_4BCF2[], c_4BCFA[], c_4BD06[], c_4C1FA[], c_4C20A[], c_4C28A[], c_4C30A[];
extern const uint8 c_4C38A[], c_4C482[], c_4C496[], c_4CEEA[], c_4D1CB[], c_4D1DA[], c_4D1ED[], c_4D1FD[];
extern const uint8 c_4D221[], c_4D231[], c_4D28D[], c_4D2CD[], c_4D4A1[], c_4D527[], c_4D56F[], c_4D5E0[];
extern const uint8 c_4D5E6[], c_4D5EA[], c_4D5F0[], c_4D5F6[], c_4D620[], c_4D660[], c_4D6A0[], c_4D6E0[];
extern const uint8 c_4DDF8[], c_4DE00[], c_4DE08[], c_4DE10[], c_4DE5B[], c_4DE65[], c_4DE77[], c_4DFB7[];
extern const uint8 c_4DFD0[], c_4E06D[], c_4E18D[], c_4E52B[], c_4E533[], c_4E53B[], c_4E543[], c_4E64B[];
extern const uint8 c_4E717[], c_4E77B[], c_4E974[], c_4EB78[], c_4EBB8[], c_4EBBC[], c_4F05F[], c_4F09F[];
extern const uint8 c_4F0DF[], c_4F11F[], c_4F125[], c_4F375[], c_4F62B[];
extern void f_3E46A(void);
extern void f_3E552(void);
extern void f_3E964(void);
extern void f_3EAB6(void);
extern void f_3F736(void);
extern void f_608CA(uint16 tab, uint8 x);
extern void f_6095A(uint16 tab, uint16 x);
extern uint8 f_609A4(uint16 curve);
extern uint8 f_60A0C(uint16 map);
extern uint16 f_60AA4(uint16 map);
extern void f_60B40(uint16 tab, uint8 x);
extern uint8 f_60BDE(uint16 curve);
#if SW_GEN < 0x0110AB
extern bit b25_FD0E_2, b25_FD54_14, b25_FD5E_3;
extern uint8 v25_C565, v25_C567, v25_C687, v25_C7C5, v25_C7C7, v25_C8E7;
extern uint8 v25_CB1F, v25_D4E3, v25_E018, v25_E019, v25_F9D2;
extern const uint8 c25_4836F, c25_48371;
extern const uint8 c25_48A2F[], c25_48D9F[], c25_4BE48[], c25_4BEC8[];
extern const uint8 c25_4D3C2[], c25_4D3C4[], c25_4DAB1[], c25_4DAB3[];
extern const uint8 c25_4DAE9[], c25_4DAF1[], c25_4EF74[];
extern void f_16414(void);
#endif
/* 5-slot temperature sensor processing and table-lookup dispatcher. */
void f_3EB9E(void) /* 0110C6: 0x3EB9E */
{
    switch (v_C452) {
    case 0:
        f_3E552();
        if (b_FD04_0) {
#if SW_GEN < 0x0110AB
            if (!b25_FD0E_2) {
                b25_FD0E_2 = 1;
            } else {
                f_16414();
                b25_FD0E_2 = 0;
            }
#endif
            f_3EAB6();
        }
        f_60882((uint16)c_488C8, v_C424);
        v_CE44 = f_609A4((uint16)c_4F125);
        w_E162 = f_609D8((uint16)c_4B902) + 0x8000;
        f_60882((uint16)c_48BF4, v_C424);
        v_C189 = f_609A4((uint16)c_4D5E6);
        f_60882((uint16)c_48AA5, v_C424);
        v_C436 = f_609A4((uint16)c_4D527);
        if (b_FD4A_15 && (v_C424 >= c_483D0 || v_C442 >= c_48400))
            b_FD4A_15 = 0;
        if (b_FD6C_6 || b_FD3C_1 || b_FD3C_0) {
            f_60882((uint16)c_48DAA, v_C424);
            v_C1A1 = f_609A4((uint16)c_4E52B);
            v_C1A2 = f_609A4((uint16)c_4E533);
            f_60882((uint16)c_48DAA, v_C424);
            f_6095A((uint16)c_49562, w_F970);
#if SW_GEN >= 0x0110AB
            if (b_FD42_0)
                w_CF2C = f_60AA4((uint16)c_4C20A) + 0x0800;
            else
                w_CF2C = f_60AA4((uint16)c_4C28A) + 0x0800;
#else
            w_CF2C = f_60AA4((uint16)c25_4BE48) + 0x0800;
#endif
        }
        if (v_C424 < c_483B9 && v_C424 > c_483C0)
            b_FD6C_7 = 1;
        else
            b_FD6C_7 = 0;
        if (!b_FD3A_10) {
            if (v_C424 > 0x9F) {
#if SW_GEN >= 0x0110AB
                b_FD80_15 = 1;
#else
                b25_FD5E_3 = 1;
                v25_D4E3 |= 0x20;
#endif
                if ((uint16)v_C424 > (uint16)v_C187 + 0x001C && !b_FD3C_0) {
                    b_FD3A_10 = 1;
                    b_FD58_13 = 1;
                }
            } else {
#if SW_GEN >= 0x0110AB
                b_FD80_14 = 1;
#else
                v25_D4E3 |= 0x10;
#endif
            }
        }
        if (v_C424 > c_48267) {
            v_E401 &= 0xBF;
            v_E4EB &= ~0x40;
        } else {
            v_E401 |= 0x40;
            v_E4EB |= 0x40;
        }
        b_FD98_5 = 1;
        break;

    case 1:
        f_60882((uint16)c_48BEC, v_C424);
#if SW_GEN >= 0x0110AB
        v_C433 = f_609A4((uint16)c_4D5E0);
#else
        v25_F9D2 = f_609A4((uint16)c_4D5E0);
#endif
        f_60882((uint16)c_4892C, v_C424);
        v_C1BD = f_609A4((uint16)c_4D1CB);
        f_60882((uint16)c_48BF4, v_C424);
        v_E080 = f_609A4((uint16)c_4EBB8);
        v_C447 = f_609A4((uint16)c_4F375);
        v_CE4E = f_609A4((uint16)c_4DE77);
        if (b_FD3A_6 || b_FD3C_1 || b_FD3C_0 || b_FD44_4) {
            if (b_FD3A_6 || b_FD3C_1 || b_FD3C_0) {
                f_60882((uint16)c_48F78, v_C424);
                f_6095A((uint16)c_49704, w_F970);
                v_FA66 = 0;
                if (b_FD42_0)
                    v_FA67 = f_60A0C((uint16)c_4F05F);
                else
                    v_FA67 = f_60A0C((uint16)c_4F0DF);
            }
            f_60882((uint16)c_48EF2, v_C424);
            f_6095A((uint16)c_4969C, w_F970);
            if (b_FD3A_6 || b_FD3C_1 || b_FD3C_0) {
                v_E07A = 0;
                v_E07B = f_60A0C((uint16)c_4F09F);
            }
#if SW_GEN < 0x0110C6
            if (b_FD44_5 || b_FD3C_1 || b_FD3C_0) {
#if SW_GEN >= 0x0110AB
                v_FA6A = 0;
                v_FA6B = f_60A0C((uint16)c_4EB78);
#else
                v25_E018 = 0;
                v25_E019 = f_60A0C((uint16)c_4EB78);
#endif
            }
#else
            v_FA6A = 0;
            v_FA6B = f_60A0C((uint16)c_4EB78);
#endif
        }
        f_60882((uint16)c_48BFF, v_C424);
        v_E192 = f_609A4((uint16)c_4D5F6);
        f_60882((uint16)c_4895C, v_C424);
        w_E2BC = f_609D8((uint16)c_49B5A);
        if (b_FD3C_2) {
            f_60882((uint16)c_48953, v_C424);
            v_C223 = f_609A4((uint16)c_4D1ED);
        }
        b_FD98_5 = 1;
        break;

    case 2:
        f_60882((uint16)c_48D22, v_E193);
        w_E108 = ((uint16)f_609A4((uint16)c_4DE65) - 0x0080) << 5;
        f_60882((uint16)c_48941, v_C424);
        w_E122 = f_609D8((uint16)c_4B88E);
        w_E124 = f_609D8((uint16)c_4B8D2);
        w_E126 = f_609D8((uint16)c_4B912);
        w_E12A = f_609D8((uint16)c_4B89A);
        w_E128 = f_609D8((uint16)c_4B8F6);
        w_E15E = f_609D8((uint16)c_4B8DE);
        w_E160 = f_609D8((uint16)c_4B8EA);
        w_E174 = f_609D8((uint16)c_4AFE2);
        w_E176 = f_609D8((uint16)c_49C7E);
        w_E178 = f_609D8((uint16)c_49CAA);
        w_E17A = f_609D8((uint16)c_49C56);
        w_E17C = f_609D8((uint16)c_4AFBA);
        w_E17E = f_609D8((uint16)c_49C62);
        w_E18E = mulfrac_s16(((uint8)v_E193 - 0x0080) << 3,
                             (uint16)f_609A4((uint16)c_4D1DA) << 8);
        w_E108 = mulfrac_s16((sint16)w_E108, (uint16)f_609A4((uint16)c_4DE5B) << 8);
        if (b_FD04_2)
            w_E19A = f_609D8((uint16)c_4BCB6) + 0x8000;
#if SW_GEN >= 0x0110C6 || SW_GEN < 0x0110AB
        v_C18A = f_609A4((uint16)c_4D5EA);
#endif
        v_CE40 = f_609A4((uint16)c_4F11F);
        v_C18B = f_609A4((uint16)c_4D5F0);
        tco_diag_select();
        b_FD98_5 = 1;
        break;

    case 3:
        if (b_FD40_4 || b_FD3C_1 || b_FD3C_0) {
            f_60882((uint16)c_48E23, v_C424);
            f_608CA((uint16)c_48E2C, v_C187);
            v_C19E = f_60A0C((uint16)c_4E64B);
            if (v_C19E == 0)
                b_FD40_4 = 0;
        }
        if (b_FD4A_6 || b_FD3C_1 || b_FD3C_0) {
            f_60882((uint16)c_48DB3, v_C424);
            v_C19F = f_609A4((uint16)c_4E53B);
            v_C1A0 = f_609A4((uint16)c_4E543);
            f_6095A((uint16)c_49574, w_F970);
#if SW_GEN >= 0x0110AB
            if (b_FD42_0)
                w_CF2A = f_60AA4((uint16)c_4C30A) + 0x0800;
            else
                w_CF2A = f_60AA4((uint16)c_4C38A) + 0x0800;
#else
            w_CF2A = f_60AA4((uint16)c25_4BEC8) + 0x0800;
#endif
        }
        if (v_C424 < c_483DB) {
            f_60882((uint16)c_48D90, v_C424);
            f_6095A((uint16)c_49538, w_E34A);
            v_E3FB = f_60A0C((uint16)c_4DFB7);
            f_6095A((uint16)c_49538, w_E434);
            v_E4E5 = f_60A0C((uint16)c_4DFB7);
            f_6095A((uint16)c_49544, w_E350);
            v_E3FA = f_60A0C((uint16)c_4DFD0);
            f_6095A((uint16)c_49544, w_E43A);
            v_E4E4 = f_60A0C((uint16)c_4DFD0);
        }
        f_60882((uint16)c_48E01, v_C424);
        v_C1A8 = f_609A4((uint16)c_4E18D);
        f_60882((uint16)c_48AA5, v_C424);
        v_C1B8 = f_609A4((uint16)c_4E06D);
        f_60882((uint16)c_488C8, v_C424);
        w_CF2E = f_609D8((uint16)c_4C1FA);
        f_60882((uint16)c_48E17, v_C424);
        w_E200 = f_609D8((uint16)c_4C496);
        w_E202 = f_609D8((uint16)c_4C482);
#if SW_GEN >= 0x0110AB
        f_60882((uint16)c_48ECE, v_C425);
        f_608CA((uint16)c_48ED3, v_C424);
        v_C606 = f_60A0C((uint16)c_4E974);
#else
        if (v_C424 > c25_48371 && v_C424 < c25_4836F)
            b25_FD54_14 = 1;
        else
            b25_FD54_14 = 0;
#endif
        b_FD98_5 = 1;
        break;

    case 4:
        f_3E46A();
        f_3F736();
        f_60882((uint16)c_48987, v_C424);
        f_608CA((uint16)c_4898C, v_C425);
        v_CE42 = f_60A0C((uint16)c_4D231);
#if SW_GEN >= 0x0110AB
        f_60882((uint16)c_4896F, v_C424);
        f_608CA((uint16)c_48976, v_C425);
        v_C444 = f_60A0C((uint16)c_4D1FD);
#endif
        f_60882((uint16)c_4897D, v_C425);
        f_608CA((uint16)c_48982, v_C424);
        v_C445 = f_60A0C((uint16)c_4D221);
        f_60882((uint16)c_48A37, v_C425);
        w_E18A = f_609D8((uint16)c_4BCFA);
        v_C435 = f_609A4((uint16)c_4D4A1);
#if SW_GEN >= 0x0110AB
        f_60882((uint16)c_48EFB, v_C425);
        f_608CA((uint16)c_48F00, v_FA99);
        v_C448 = f_60A0C((uint16)c_4EBBC);
        f_60B40((uint16)c_48FB2, v_C425);
        v_CE47 = f_60BDE((uint16)c_4F62B);
#else
        f_60B40((uint16)c_48FB2, v_C425);
        v_CE47 = f_60BDE((uint16)c_4F62B);
        f_60B40((uint16)c25_48D9F, v_C425);
        v25_CB1F = f_60BDE((uint16)c25_4EF74);
#endif
        f_60882((uint16)c_48BA1, v_C424);
        f_608CA((uint16)c_48BA8, v_C187);
        v_C2E9 = f_60A0C((uint16)c_4D56F) - 0x80;
        f_60882((uint16)c_48D31, v_C425);
        w_E134 = f_609D8((uint16)c_4BCF2) + 0x8000;
        f_60882((uint16)c_48E46, v_C424);
        f_608CA((uint16)c_48E4B, v_C425);
        w_E100 = f_6075C(w_E100, (uint16)f_60A0C((uint16)c_4E77B) << 8, c_487F4);
        f_3E964();
        if (v_C426 > v_C182)
            v_C182 = v_C426;
        f_60882((uint16)c_488BA, v_C427);
        v_C60C = f_609A4((uint16)c_4CEEA);
        f_60882((uint16)c_48D36, v_C427);
        w_E132 = f_609D8((uint16)c_4BD06) + 0x8000;
        f_60882((uint16)c_48E30, v_C426);
        f_608CA((uint16)c_48E3B, v_C424);
        v_C30B = f_60A0C((uint16)c_4E717);
        f_60882((uint16)c_4899F, v_C424);
        f_608CA((uint16)c_489A8, v_C187);
        v_C312 = f_60A0C((uint16)c_4D660) - 0x80;
        v_C313 = f_60A0C((uint16)c_4D6E0) - 0x80;
        v_C302 = f_60A0C((uint16)c_4D620) - 0x80;
        v_C303 = f_60A0C((uint16)c_4D6A0) - 0x80;
        v_C306 = f_60A0C((uint16)c_4D28D) - 0x80;
        v_C307 = f_60A0C((uint16)c_4D2CD) - 0x80;
        f_60882((uint16)c_489CC, v_C426);
#if SW_GEN >= 0x0110AB
        v_D089 = f_609A4((uint16)c_4DE00);
        v_D08A = f_609A4((uint16)c_4DE10);
        v_D1F7 = f_609A4((uint16)c_4DE08);
        v_D1F8 = f_609A4((uint16)c_4DDF8);
#else
        v25_C567 = f_609A4((uint16)c25_4DAF1);
        v25_C7C7 = f_609A4((uint16)c25_4DAE9);
        f_60882((uint16)c25_48A2F, v_C426);
        v25_C687 = f_609A4((uint16)c25_4D3C4);
        v25_C565 = f_609A4((uint16)c25_4DAB3);
        v25_C8E7 = f_609A4((uint16)c25_4D3C2);
        v25_C7C5 = f_609A4((uint16)c25_4DAB1);
#endif
        b_FD98_5 = 1;
        break;
    }
    v_C452++;
    if (v_C452 > 4)
        v_C452 = 0;
}

#if SW_GEN >= 0x0110AB
extern struct o2_bank *p_FB3C;          /* 0110C6: 0xFB3C */
extern struct o2_bank *p_FB3E;          /* 0110C6: 0xFB3E */

extern bit b_FD04_10, b_FD04_12;
extern bit b_FD36_0, b_FD36_1;
extern bit b_FD3C_3;
extern bit b_FD6C_0, b_FD6C_1, b_FD6C_2, b_FD6C_3, b_FD6C_4, b_FD6C_5;
extern bit b_FD6C_8, b_FD6C_9, b_FD6C_10, b_FD6C_11, b_FD6C_12, b_FD6C_13, b_FD6C_14, b_FD6C_15;
extern bit b_FD76_9, b_FD82_6;
extern bit b_FD8E_12, b_FD8E_13, b_FD8E_14;
extern bit b_FDA6_9, b_FDA8_4, b_FDA8_9;

extern uint8 v_C1BB, v_C1BC, v_C2CE, v_C2CF, v_C2D0;
extern uint8 v_C345, v_C347, v_C348, v_C349, v_C34A, v_C34B;
extern uint8 v_C422, v_C42E, v_E3F1, v_E409, v_E40B, v_E4DB, v_E4F3, v_E4F5, v_E516, v_FA45;
extern uint16 w_CEA4, w_CEC6, w_CEC8, w_CEE6, w_CEE8;
extern uint16 w_CFF6[], w_D00A[];
extern uint16 w_D320, w_D322, w_D324, w_D326, w_E204;
extern uint16 w_F9B4, w_F9B6, w_F9B8, w_F9BA, w_F9BC, w_F9BE, w_F9C0, w_FA36, w_FA48;

extern const uint8 c_482D0, c_4831D, c_4831E, c_4840F, c_48418, c_48419;
extern const uint16 c_4845C, c_4865A, c_4865C, c_4873A, c_48792, c_4879A, c_487EA;
extern const uint16 c_4811C;
extern const uint8 c_48A72[], c_49268[], c_4A040[], c_4D4B3[], c_4D4BB[], c_4D5D4[];
extern const uint8 fl_52768[], fl_52778[], fl_52788[];

extern void f_3DD6E(void);
extern sint16 f_60148(sint16 a, sint16 b);
extern void f_60916(uint16 tab, uint16 x);

#if SW_GEN >= 0x0110C6
#define SA_FLT_B1   93
#define SA_FLT_B2   94
#define SA_FLT_FLOW 95
#else
#define SA_FLT_B1   92
#define SA_FLT_B2   93
#define SA_FLT_FLOW 94
#endif

#define SA_STOP_VALVE() do {     b_FD6C_6 = 0;     w_F9B4 = 0;     b_FD6C_0 = 0;     b_FDA8_9 = 0;     if (!b_FD76_9)         b_FDA6_9 = 0;     w_F9B6 = 0;     b_FD6C_1 = 0;     if (b_FD6C_12)         f_3DD6E();     w_F9BA = 0;     w_F9B8 = 0;     b_FD6C_4 = 0;     b_FD6C_5 = 0;     if (!b_FD6C_10)         b_FD6C_11 = 1;     if (!(b_FD3C_2 && v_C424 > v_C1BC) && !(!b_FD3C_2 && v_C424 > v_C1BB)) {         b_FD6C_12 = 1;         b_FD6C_15 = 1;     }     w_F9BC = c_4879A;     w_F9BA = 0;     w_F9B8 = 0;     b_FD6C_4 = 0;     b_FD6C_5 = 0; } while (0)

/* Per-bank secondary-air O2-sensor response and valve diagnostic monitor
 * (counterpart of MS43 sa_o2_response_diag). */
void f_3D4B6(void) /* 0110C6: 0x3D4B6 */
{
    struct o2_bank *p;
    uint16 tmp;

    p = p_FB3C;
    w_FD36 = p->w3A;

    if (p == o2_bank_arr) {
        if (!b_FD26_0 || b_FD84_1 || b_FD84_2 || b_FD06_12 ||
            (b_FD5C_3 && b_FD5C_2) || b_FD06_7 ||
            b_FD8E_12 || b_FD8E_11 || b_FD8E_5 || b_FD8E_6 ||
            b_FD8E_7 || b_FD8E_8 || b_FD8E_9 || b_FD8E_10 ||
            (v_C345 == 1 && (!b_FD3C_2 || v_C424 <= c_483DB))) {
            b_FD36_1 = 1;
            o2_bank_arr[0].w3A |= 2;
            o2_bank_arr[1].w3A |= 2;
        }
        if (b_FD84_10 || b_FD84_11 || b_FD84_12 || b_FD84_15 ||
            b_FD84_13 || b_FD88_1 || b_FD86_4)
            b_FD36_1 = 1;

        if (!b_FD6C_3) {
            w_D324--;
            if (w_D324 == 0)
                b_FD6C_3 = 1;
        }
        if (b_FD6C_8) {
            tmp = (uint16)(c_4873A - w_D320 + c_48792) / 5;
            if (tmp > w_F9BE || tmp > w_F9C0) {
                SA_STOP_VALVE();
                if (b_FD6C_8) {
                    w_CEA4 = w_F970 - w_CEA4;
                    b_FD6C_8 = 0;
                }
                w_F9C0 = 0;
                w_F9BE = 0;
            }
        }
        if (v_C345 != 1) {
            f_60916((uint16)c_49268, w_FA36);
            if (b_FD6C_5) {
                if (b_FD6C_3) {
                    if (!b_FD6C_10) {
                        if (b_FD6C_7) {
                            if (b_FDA8_4) {
                                if (v_C42E < c_482D0) {
                                    if (f_609A4((uint16)c_4D5D4) < v_C42E) {
                                        if (f_609D8((uint16)c_4A040) > w_FA48) {
                                            if (f_609A4((uint16)c_4D4BB) < v_FA45) {
                                                if ((sint16)w_E204 <= (sint16)c_487EA) {
                                                    if ((sint16)w_E204 >= (sint16)c_4811C) {
                                                        f_60882((uint16)c_48A72, v_C42E);
                                                        if (f_609A4((uint16)c_4D4B3) > v_FA45) {
                                                            if (v_E3F1 > c_4840F || v_E3F1 < c_48419) {
                                                                if (b_FD04_10 || b_FD04_12) {
                                                                    if (v_E4DB > c_4840F || v_E4DB < c_48419)
                                                                        v_C34A = 0;
                                                                    else
                                                                        v_C34A = 14;
                                                                } else {
                                                                    v_C34A = 0;
                                                                }
                                                            } else {
                                                                v_C34A = 13;
                                                            }
                                                        } else {
                                                            v_C34A = 12;
                                                        }
                                                    } else {
                                                        v_C34A = 11;
                                                    }
                                                } else {
                                                    v_C34A = 10;
                                                }
                                            } else {
                                                v_C34A = 9;
                                            }
                                        } else {
                                            v_C34A = 8;
                                        }
                                    } else {
                                        v_C34A = 7;
                                    }
                                } else {
                                    v_C34A = 6;
                                }
                            } else {
                                v_C34A = 5;
                            }
                        } else {
                            v_C34A = 4;
                        }
                    } else {
                        v_C34A = 3;
                    }
                } else {
                    v_C34A = 2;
                }
            } else {
                v_C34A = 1;
            }
        } else {
            v_C34A = 0;
        }
        if (v_C34A == 0) {
            if (w_D322 == 0) {
                b_FD6C_9 = 1;
                if (!b_FD6C_10) {
                    if (++w_D320 >= c_4873A) {
                        b_FD6C_10 = 1;
                        if (b_FD6C_8)
                            SA_STOP_VALVE();
                        if (b_FD6C_8) {
                            w_CEA4 = w_F970 - w_CEA4;
                            b_FD6C_8 = 0;
                        }
                        w_F9C0 = 0;
                        w_F9BE = 0;
                        v_C348 = v_C422;
                        v_C347 = v_C42E;
                        v_E409 = v_E40B;
                        if (v_E516 == 2)
                            v_E4F3 = v_E4F5;
                    }
                }
            } else {
                w_D322--;
                b_FD6C_9 = 0;
            }
        } else {
            w_D322 = c_48792;
            b_FD6C_9 = 0;
        }
    } else {
        if (b_FD86_1 || b_FD86_2 || b_FD86_3 || b_FD86_0 ||
            b_FD84_14 || b_FD88_10 || b_FD86_6)
            b_FD36_1 = 1;
    }

    if (!b_FD6C_11) {
        if (!b_FD36_1) {
            if (!b_FD6C_10) {
                if (!b_FD6C_9 || p->bB7 >= c_48418)
                    goto after_11;
                p->w3C++;
                if (o2_bank_arr[0].w3C < c_4845C ||
                    (v_E516 == 2 && o2_bank_arr[1].w3C < c_4845C))
                    goto after_11;
                b_FD6C_10 = 1;
                if (b_FD6C_8)
                    SA_STOP_VALVE();
                if (b_FD6C_8) {
                    w_CEA4 = w_F970 - w_CEA4;
                    b_FD6C_8 = 0;
                }
                w_F9C0 = 0;
                w_F9BE = 0;
                v_C348 = v_C422;
                v_C347 = v_C42E;
                v_E409 = v_E40B;
                if (v_E516 != 2)
                    goto after_11;
                goto copy_b2;
            } else {
                if (p->w3C < c_4845C && !b_FD6C_12) {
                    b_FD6C_12 = 1;
                    b_FD6C_15 = 1;
                    FLT_CLR(w_CFF6, SA_FLT_FLOW);
                }
                if (!b_FD36_0 && (uint8)(p->bD1 - p->bCF) >= c_4831D) {
                    b_FD36_0 = 1;
                    if (p->w3C < c_4845C) {
                        fmon_fault_type = 8;
                    } else if (p == o2_bank_arr) {
                        FLT_CLR(w_D00A, SA_FLT_B1);
                    } else {
                        FLT_CLR(w_D00A, SA_FLT_B2);
                    }
                    if (p == o2_bank_arr) {
                        FLT_REPORT(SA_FLT_B1, fl_52768, b_FD8E_13)
                        v_C2CE++;
                        w_CEC6 = p->w3C;
                        w_CEC8 = c_4845C;
                    } else {
                        FLT_REPORT(SA_FLT_B2, fl_52778, b_FD8E_14)
                        v_C2CF++;
                        w_CEE6 = p->w3C;
                        w_CEE8 = c_4845C;
                    }
                }
                if ((o2_bank_arr[0].w3A & 1) != 0) {
                    if (v_E516 == 1)
                        b_FD6C_11 = 1;
                    else if ((o2_bank_arr[1].w3A & 1) != 0)
                        b_FD6C_11 = 1;
                }
            }
        } else {
            w_CFF6[SA_FLT_B1 >> 4] &= ~(uint16)((1 << (SA_FLT_B1 & 15)) | (1 << (SA_FLT_B2 & 15)));
            if (b_FD6C_8) {
                w_CEA4 = w_F970 - w_CEA4;
                b_FD6C_8 = 0;
            }
            w_F9C0 = 0;
            w_F9BE = 0;
            b_FD6C_11 = 1;
        }
        goto after_11;
copy_b2:
        v_E4F3 = v_E4F5;
    }
after_11:

    if (p == p_FB3E && !b_FD6C_12) {
        if (!b_FD36_1) {
            if (!b_FD6C_2) {
                if ((p->w2 & 0x0008) != 0) {
                    w_F9BC = 0;
                    if (v_C345 != 1) {
                        f_60916((uint16)c_49268, w_FA36);
                        if (b_FD3C_2 || b_FD3C_3) {
                            if (v_C42E < c_482D0) {
                                if (f_609D8((uint16)c_4A040) > w_FA48) {
                                    if ((sint16)w_E204 <= (sint16)c_487EA) {
                                        if ((sint16)w_E204 >= (sint16)c_4811C) {
                                            v_C34B = 0;
                                            if (v_C349 == 0)
                                                v_C349 = p->bD1;
                                        } else {
                                            v_C34B = 5;
                                        }
                                    } else {
                                        v_C34B = 4;
                                    }
                                } else {
                                    v_C34B = 3;
                                }
                            } else {
                                v_C34B = 2;
                            }
                        } else {
                            v_C34B = 1;
                        }
                    } else {
                        if (b_FD3C_2) {
                            if (v_C424 > c_483DB) {
                                v_C34B = 0;
                                if (v_C349 == 0)
                                    v_C349 = p->bD1;
                            } else {
                                v_C34B = 7;
                            }
                        } else {
                            v_C34B = 6;
                        }
                    }
                    if (v_C34B == 0) {
                        if (!b_FD6C_14 && p->w6 <= c_4865A) {
                            if (w_F9B6 != 0) {
                                if ((uint8)(p->bD1 - v_C349) >= c_4831E) {
                                    FLT_REPORT(SA_FLT_FLOW, fl_52788, b_FD8E_15)
                                    FLT_CLR(w_D00A, SA_FLT_FLOW);
                                    b_FD6C_12 = 1;
                                    v_C2D0++;
                                }
                            } else {
                                b_FD6C_12 = 1;
                                b_FD6C_15 = 1;
                            }
                        } else {
                            b_FD6C_14 = 1;
                            w_F9B6 = 0;
                            f_3DD6E();
                            if (p->w6 > w_D326) {
                                w_D326 = p->w6;
                                v_C349 = p->bD1;
                            } else if ((uint8)(p->bD1 - v_C349) >= c_4831D) {
                                if ((uint16)f_60148((sint16)(w_D326 + 0x8000),
                                                    -(p->w1E + 0x8000)) > c_4865C)
                                    fmon_fault_type = 8;
                                else
                                    FLT_CLR(w_D00A, SA_FLT_FLOW);
                                FLT_REPORT(SA_FLT_FLOW, fl_52788, b_FD8E_15)
                                b_FD6C_12 = 1;
                                v_C2D0++;
                            }
                        }
                    } else {
                        b_FD6C_12 = 1;
                        b_FD6C_15 = 1;
                    }
                } else if (w_F9BC <= 0) {
                    b_FD6C_12 = 1;
                    b_FD6C_15 = 1;
                }
                if (!b_FD6C_12 || !b_FD6C_13 || b_FD6C_1)
                    goto after_12;
                goto post_clr;
            }
        } else {
            FLT_CLR(w_CFF6, SA_FLT_FLOW);
            if (b_FD6C_13 && !b_FD6C_1) {
                w_F9B6 = 0;
                w_F9BC = 0;
                f_3DD6E();
                b_FD6C_13 = 0;
            }
            b_FD6C_12 = 1;
        }
        goto after_12;
post_clr:
        w_F9B6 = 0;
        w_F9BC = 0;
        f_3DD6E();
        b_FD6C_13 = 0;
    }
after_12:

    p->w3A = w_FD36;
}

#else /* SW_GEN < 0x0110AB */

extern void f_3DD6E(void);
extern void f_24722(uint8 *rec, const uint8 *cfg);
extern sint16 f_60148(sint16 a, sint16 b);
extern void f_60882(uint16 tab, uint8 x);
extern void f_60916(uint16 tab, uint16 x);
extern uint8 f_609A4(uint16 tab);
extern uint16 f_609D8(uint16 tab);

struct o2_bank_25 {
    uint16 w0;
    uint16 w2;
    uint16 w4;
    uint16 w6;
    uint8  pad08[0x16];
    uint16 w1E;
    uint8  pad20[0x1A];
    uint16 w3A;
    uint16 w3C;
    uint8  pad3E[0x6E];
    uint8  bAC;
    uint8  padAD[0x16];
    uint8  bC3;
    uint8  bC4;
    uint8  bC5;
    uint8  padC6[0x0C];
};

extern struct o2_bank_25 s25_E1AC[];
extern struct o2_bank_25 *p25_C93E;
extern struct o2_bank_25 *p25_C944;
extern const uint8 v25_FF1C;
extern const uint8 v25_FF1E;

extern uint16 w25_FD2A;
extern bit b25_FD04_4, b25_FD04_5;
extern bit b25_FD18_8, b25_FD18_10;
extern bit b25_FD1A_0, b25_FD1A_1, b25_FD1A_9;
extern bit b25_FD2A_0, b25_FD2A_1;
extern bit b25_FD2E_2, b25_FD2E_3;
extern bit b25_FD40_6;
extern bit b25_FD60_1, b25_FD60_2, b25_FD60_3, b25_FD60_5, b25_FD60_7, b25_FD60_9;
extern bit b25_FD60_10, b25_FD60_11, b25_FD60_12, b25_FD60_13, b25_FD60_14, b25_FD60_15;
extern bit b25_FD6A_2, b25_FD6A_3;
extern bit b25_FD78_1, b25_FD78_2, b25_FD78_9, b25_FD78_10, b25_FD78_11, b25_FD78_12, b25_FD78_13, b25_FD78_14, b25_FD78_15;
extern bit b25_FD7A_0, b25_FD7A_1, b25_FD7A_2, b25_FD7A_3, b25_FD7A_5;
extern bit b25_FD7C_1, b25_FD7C_11;
extern bit b25_FD82_4, b25_FD82_5, b25_FD82_6, b25_FD82_7, b25_FD82_8, b25_FD82_9, b25_FD82_10, b25_FD82_11;
extern bit b25_FD82_12, b25_FD82_13, b25_FD82_14;
extern bit b25_FD9A_4;

extern uint8  v25_C177;
extern uint16 w25_C17E, w25_C1E2, w25_C390;
extern uint8  v25_C3D0;
extern uint16 w25_C946, w25_C948, w25_C94A, w25_C94C;
extern uint8  v25_CA3A, v25_CA3D, v25_CA3E, v25_CA3F;
extern uint8  v25_CAB2, v25_CAB3, v25_CAB4;
extern uint8  v25_D17E[], v25_D188, v25_D18A[], v25_D194, v25_D196[], v25_D1A0;
extern uint16 w25_D49C, w25_D4AE, w25_D4C0;
extern uint8  v25_E044, v25_E048, v25_E049, v25_E04F;
extern uint8  v25_E258, v25_E26F, v25_E271, v25_E32A, v25_E341, v25_E343;
extern uint16 w25_E416, w25_E41C;

extern const uint16 c25_48124, c25_4840E, c25_484C8, c25_484CA, c25_485A2, c25_485F6, c25_4864A;
extern const uint8  c25_482A7, c25_482EC, c25_482ED, c25_48397, c25_483C4, c25_483CC, c25_483CD;
extern const uint8  c25_4889B[], c25_49060[], c25_49C74[];
extern const uint8  c25_4D250[], c25_4D258[], c25_4D395[];
extern const uint8  c25_52714[], c25_52724[], c25_52734[];

#define FLT_REPORT_25(rec, stbyte, cfg, flag, mask) \
    if (b25_FD1A_9) { \
        f_24722(rec, cfg); \
        flag = b25_FD40_6; \
        if (stbyte & 0x20) \
            w25_D49C &= (uint16)~(mask); \
    } else { \
        v25_E04F = 0; \
    }

void f_3D4B6(void) /* 0110C6: 0x3D4B6 */
{
    struct o2_bank_25 *p;
    uint8 ok;

    p = p25_C93E;
    w25_FD2A = p->w3A;

    if (p == s25_E1AC) {
        if (b25_FD78_1 || b25_FD78_2 || b25_FD04_5 ||
            (b25_FD6A_3 && b25_FD6A_2) || b25_FD04_4 ||
            b25_FD82_11 || b25_FD82_10 || b25_FD82_4 || b25_FD82_5 ||
            b25_FD82_6 || b25_FD82_7 || b25_FD82_8 || b25_FD82_9 ||
            (v25_CA3A == 1 && (!b25_FD2E_2 || v25_E049 <= c25_48397))) {
            b25_FD2A_1 = 1;
            s25_E1AC[0].w3A |= 2;
            s25_E1AC[1].w3A |= 2;
        }
        if (b25_FD78_9 || b25_FD78_10 || b25_FD78_11 || b25_FD78_14 ||
            b25_FD78_12 || b25_FD7C_1 || b25_FD7A_3)
            b25_FD2A_1 = 1;

        if (!b25_FD60_3) {
            w25_C94A--;
            if (w25_C94A == 0)
                b25_FD60_3 = 1;
        }
        if (v25_CA3A != 1) {
            f_60916((uint16)c25_49060, w25_C1E2);
            ok = v25_FF1C;
            if (b25_FD60_5 && b25_FD60_3 && !b25_FD60_10 && b25_FD60_7 && b25_FD9A_4 &&
                v25_E044 < c25_482A7 &&
                f_609A4((uint16)c25_4D395) < v25_E044 &&
                f_609D8((uint16)c25_49C74) > w25_C17E &&
                f_609A4((uint16)c25_4D258) < v25_C177 &&
                (sint16)w25_C390 <= (sint16)c25_4864A &&
                (sint16)w25_C390 >= (sint16)c25_48124) {
                f_60882((uint16)c25_4889B, v25_E044);
                if (f_609A4((uint16)c25_4D250) > v25_C177 &&
                    (v25_E258 > c25_483C4 || v25_E258 < c25_483CD)) {
                    if (b25_FD18_8 || b25_FD18_10) {
                        if (v25_E32A > c25_483C4 || v25_E32A < c25_483CD)
                            ok = v25_FF1E;
                    } else {
                        ok = v25_FF1E;
                    }
                }
            }
        } else {
            ok = v25_FF1E;
        }
        if (ok != 0) {
            if (w25_C948 == 0) {
                b25_FD60_9 = 1;
                if (!b25_FD60_10) {
                    if (w25_C946++ >= c25_485A2) {
                        b25_FD60_10 = 1;
                        v25_CA3E = v25_E048;
                        v25_CA3D = v25_E044;
                        v25_E26F = v25_E271;
                        if (v25_C3D0 == 2)
                            v25_E341 = v25_E343;
                    }
                }
            } else {
                w25_C948--;
                b25_FD60_9 = 0;
            }
        } else {
            w25_C948 = c25_485F6;
            b25_FD60_9 = 0;
        }
    } else {
        if (b25_FD7A_0 || b25_FD7A_1 || b25_FD7A_2 || b25_FD78_15 ||
            b25_FD78_13 || b25_FD7C_11 || b25_FD7A_5)
            b25_FD2A_1 = 1;
    }

    if (!b25_FD60_11) {
        if (!b25_FD2A_1) {
            if (!b25_FD60_10) {
                if (b25_FD60_9 && p->bAC < c25_483CC) {
                    p->w3C++;
                    if (s25_E1AC[0].w3C >= c25_4840E &&
                        (v25_C3D0 != 2 || s25_E1AC[1].w3C >= c25_4840E)) {
                        b25_FD60_10 = 1;
                        v25_CA3E = v25_E048;
                        v25_CA3D = v25_E044;
                        v25_E26F = v25_E271;
                        if (v25_C3D0 == 2)
                            v25_E341 = v25_E343;
                    }
                }
            } else {
                if (p->w3C < c25_4840E && !b25_FD60_12) {
                    b25_FD60_12 = 1;
                    b25_FD60_15 = 1;
                    w25_D4AE &= 0xBFFF;
                }
                if (!b25_FD2A_0 && (uint8)(p->bC5 - p->bC3) >= c25_482EC) {
                    b25_FD2A_0 = 1;
                    if (p->w3C < c25_4840E) {
                        v25_E04F = 8;
                    } else if (p == s25_E1AC) {
                        w25_D4C0 &= 0xEFFF;
                    } else {
                        w25_D4C0 &= 0xDFFF;
                    }
                    if (p == s25_E1AC) {
                        FLT_REPORT_25(v25_D17E, v25_D188, c25_52714, b25_FD82_12, 0x1000)
                        v25_CAB2++;
                        b25_FD1A_0 = 1;
                    } else {
                        FLT_REPORT_25(v25_D18A, v25_D194, c25_52724, b25_FD82_13, 0x2000)
                        v25_CAB3++;
                        b25_FD1A_1 = 1;
                    }
                }
                if ((s25_E1AC[0].w3A & 1) != 0) {
                    if (v25_C3D0 == 1)
                        b25_FD60_11 = 1;
                    else if ((s25_E1AC[1].w3A & 1) != 0)
                        b25_FD60_11 = 1;
                }
            }
        } else {
            w25_D4AE &= 0xCFFF;
            b25_FD60_11 = 1;
        }
    }

    if (p == p25_C944 && !b25_FD60_12) {
        if (!b25_FD2A_1) {
            if (!b25_FD60_2) {
                if ((p->w2 & 0x0008) != 0) {
                    w25_E41C = 0;
                    if (v25_CA3A != 1) {
                        f_60916((uint16)c25_49060, w25_C1E2);
                        if ((b25_FD2E_2 || b25_FD2E_3) &&
                            v25_E044 < c25_482A7 &&
                            f_609D8((uint16)c25_49C74) > w25_C17E &&
                            (sint16)w25_C390 <= (sint16)c25_4864A &&
                            (sint16)w25_C390 >= (sint16)c25_48124) {
                            ok = v25_FF1E;
                            if (v25_CA3F == 0)
                                v25_CA3F = p->bC5;
                        } else {
                            ok = v25_FF1C;
                        }
                    } else {
                        if (b25_FD2E_2 && v25_E049 > c25_48397) {
                            ok = v25_FF1E;
                            if (v25_CA3F == 0)
                                v25_CA3F = p->bC5;
                        } else {
                            ok = v25_FF1C;
                        }
                    }
                    if (ok != 0) {
                        if (!b25_FD60_14 && p->w6 <= c25_484C8) {
                            if (w25_E416 != 0) {
                                if ((uint8)(p->bC5 - v25_CA3F) >= c25_482ED) {
                                    FLT_REPORT_25(v25_D196, v25_D1A0, c25_52734, b25_FD82_14, 0x4000)
                                    w25_D4C0 &= 0xBFFF;
                                    b25_FD60_12 = 1;
                                    v25_CAB4++;
                                }
                            } else {
                                b25_FD60_12 = 1;
                                b25_FD60_15 = 1;
                            }
                        } else {
                            b25_FD60_14 = 1;
                            w25_E416 = 0;
                            f_3DD6E();
                            if (p->w6 > w25_C94C) {
                                w25_C94C = p->w6;
                                v25_CA3F = p->bC5;
                            } else if ((uint8)(p->bC5 - v25_CA3F) >= c25_482EC) {
                                if ((uint16)f_60148((sint16)(w25_C94C + 0x8000),
                                                    -(p->w1E + 0x8000)) > c25_484CA)
                                    v25_E04F = 8;
                                else
                                    w25_D4C0 &= 0xBFFF;
                                FLT_REPORT_25(v25_D196, v25_D1A0, c25_52734, b25_FD82_14, 0x4000)
                                b25_FD60_12 = 1;
                                v25_CAB4++;
                            }
                        }
                    } else {
                        b25_FD60_12 = 1;
                        b25_FD60_15 = 1;
                    }
                } else if (w25_E41C <= 0) {
                    b25_FD60_12 = 1;
                    b25_FD60_15 = 1;
                }
                if (!b25_FD60_12 || !b25_FD60_13 || b25_FD60_1)
                    goto after_12;
                goto post_clr;
            }
        } else {
            w25_D4AE &= 0xBFFF;
            if (b25_FD60_13 && !b25_FD60_1) {
                w25_E416 = 0;
                w25_E41C = 0;
                f_3DD6E();
                b25_FD60_13 = 0;
            }
            b25_FD60_12 = 1;
        }
        goto after_12;
post_clr:
        w25_E416 = 0;
        w25_E41C = 0;
        f_3DD6E();
        b25_FD60_13 = 0;
    }
after_12:

    p->w3A = w25_FD2A;
}
#undef SA_STOP_VALVE
#undef SA_FLT_B1
#undef SA_FLT_B2
#undef SA_FLT_FLOW
#endif

#if SW_GEN >= 0x0110AB
extern bit b_FD04_11, b_FD08_4, b_FD0E_11, b_FD22_8;
extern bit b_FD36_3, b_FD36_4, b_FD36_5, b_FD36_7;
extern bit b_FD8A_14, b_FD8A_15;
extern bit b_FD8C_0, b_FD8C_3, b_FD8C_4, b_FD8C_5, b_FD8C_6, b_FD8C_7, b_FD8C_8;
extern bit b_FD94_9, b_FD94_10, b_FD94_11, b_FD94_12, b_FD94_13, b_FD94_14, b_FD94_15;
extern bit b_FD96_0;

extern uint8 v_E277, v_FF1E;
extern uint16 w_E1CE, w_E1D0, w_E1D2;

extern const uint8 c_481D5, c_481D6, c_481D7, c_4821F, c_48220, c_48221;
extern const uint8 c_48243, c_48244, c_48263, c_4826D, c_4826E, c_4826F, c_48270, c_48271;
extern const uint8 c_48414, c_48421, c_48422;
extern const uint16 c_4861A, c_4861C, c_48622, c_48624;
extern const uint8 c_49620[], c_4E7A9[];
extern const uint8 fl_52A28[], fl_52A38[], fl_52A48[], fl_52A58[];
extern const uint8 fl_52A68[], fl_52A78[], fl_52A88[], fl_52A98[];

extern uint8 f_605EC(uint8 a, uint8 b);
extern uint16 f_6034A(uint16 a, uint16 b);

#if SW_GEN >= 0x0110C6
#define RO2_FLT_A_B1 137
#define RO2_FLT_A_B2 138
#define RO2_FLT_B_B1 139
#define RO2_FLT_B_B2 140
#define RO2_FLT_C_B1 141
#define RO2_FLT_C_B2 142
#define RO2_FLT_D_B1 143
#define RO2_FLT_D_B2 144
#else
#define RO2_FLT_A_B1 134
#define RO2_FLT_A_B2 135
#define RO2_FLT_B_B1 136
#define RO2_FLT_B_B2 137
#define RO2_FLT_C_B1 138
#define RO2_FLT_C_B2 139
#define RO2_FLT_D_B1 140
#define RO2_FLT_D_B2 141
#endif

/* Per-bank post-catalyst O2 sensor plausibility and trim-response diagnosis. */
void f_37ACE(void) /* 0110C6: 0x37ACE */
{
    struct o2_bank *p;

    b_FD22_8 ^= 1;
    if (!((b_FD04_11 && !b_FD22_8) || b_FD04_12))
        return;

    if (b_FD22_8)
        p = &o2_bank_arr[1];
    else
        p = &o2_bank_arr[0];

    w_FD36 = p->bE0;

    if (b_FD26_0 && b_FD3C_5 && b_FD0E_11 && w_E1D0 >= c_4861C
#if SW_GEN >= 0x0110C6
        && v_E277 > c_48263
#endif
       ) {
        if (p->bC9 > c_48422 && p->bC9 < c_48421)
            fmon_fault_type = 4;
        if (!b_FD22_8) {
            FLT_REPORT4(RO2_FLT_A_B1, fl_52A28, c_481D6, c_48220, b_FD94_9)
        } else {
            FLT_REPORT4(RO2_FLT_A_B2, fl_52A38, c_481D6, c_48220, b_FD94_10)
        }
    }

    if (!b_FD84_1 && !b_FD84_2 && !b_FD06_7 && !b_FD06_12 && !b_FD08_4 &&
        !(b_FD5C_3 && b_FD5C_2) &&
#if SW_GEN >= 0x0110C6
        !b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0 && !b_FD8C_6 && !b_FD8C_3 &&
        !b_FD8C_4 && !b_FD8C_7 && !b_FD8C_5 && !b_FD8C_8 &&
#endif
        !b_FD8E_5 && !b_FD8E_6 && !b_FD8E_7 && !b_FD8E_8 && !b_FD8E_9 &&
        !b_FD8E_10 && !b_FD8E_11 && !b_FD8E_15 && !b_FDA8_4 &&
        ((!b_FD22_8 && !b_FD8E_13 && !b_FD84_10 && !b_FD84_11 && !b_FD84_12 &&
          !b_FD86_4 && !b_FD86_14 && !b_FD86_15 && !b_FD86_8 &&
          !b_FD84_15 && !b_FD86_13 && !b_FD88_0 && !b_FD88_1) ||
         (b_FD22_8 && !b_FD8E_14 && !b_FD86_1 && !b_FD86_2 && !b_FD86_3 &&
          !b_FD86_6 && !b_FD88_7 && !b_FD88_8 && !b_FD86_10 &&
          !b_FD86_0 && !b_FD88_6 && !b_FD88_9 && !b_FD88_10))) {
        if ((p->bC7 & 0x60) == 0 && (p->w2 & 0x0040) != 0 && v_E277 > c_48263) {
        b_FD36_0 = 1;
        if (b_FD36_4) {
            if (w_E1D2 >= c_4861A && w_E1D0 >= c_4861C) {
                if (sub_u8_sat(p->bC9, p->bE3) < c_48244)
                    fmon_fault_type = 8;
                if (!b_FD22_8) {
                    FLT_REPORT4(RO2_FLT_C_B1, fl_52A68, c_481D5, c_4821F, b_FD94_13)
                } else {
                    FLT_REPORT4(RO2_FLT_C_B2, fl_52A78, c_481D5, c_4821F, b_FD94_14)
                }
                b_FD36_4 = 0;
            }
        } else if (b_FD36_3 && w_E1D0 >= c_4861C &&
                   ((!b_FD22_8 && !b_FD94_9) || (b_FD22_8 && !b_FD94_10))) {
            if (p->bC9 > c_48270)
                fmon_fault_type = 8;
            if (!b_FD22_8) {
                FLT_REPORT4(RO2_FLT_B_B1, fl_52A48, c_481D7, c_48221, b_FD94_11)
            } else {
                FLT_REPORT4(RO2_FLT_B_B2, fl_52A58, c_481D7, c_48221, b_FD94_12)
            }
            b_FD36_3 = 0;
        }

        if (!b_FD36_7) {
            if ((!b_FD22_8 && !b_FD94_9 && !b_FD94_13 && !b_FD94_11) ||
                (b_FD22_8 && !b_FD94_10 && !b_FD94_14 && !b_FD94_12)) {
                if (b_FD3C_5 && !b_FD36_5 &&
                    w_FA48 > c_48624 && w_FA48 < c_48622 &&
                    p->bE2 > c_4826F &&
                    sub_u8_sat(p->bCA, p->bE4) <= c_48414) {
                    b_FD36_1 = 1;
                    if (p->bCA < f_605EC(p->bE2, c_4826D)) {
                        if (p->bCA >= f_605EC(p->bE2, c_4826E)) {
                            p->bE6++;
                            if (p->bE6 < 1)
                                p->bE6 = v_FF1E;
                            if (w_FA48 < w_E1CE)
                                w_E1CE = w_FA48;
                        } else {
                            p->bE1++;
                            if (p->bE1 < 1)
                                p->bE1 = v_FF1E;
                            f_60916((uint16)c_49620, w_E1CE);
                            p->wE8 = add_u16_sat(p->wE8, f_6034A(p->bE6 >> 1, f_609A4((uint16)c_4E7A9)) >> 8);
                            p->bE5 = (uint8)(p->wE8 / p->bE1);
                            if (p->bE1 > c_48243) {
                                if (!b_FD22_8) {
                                    if (p->bE5 < c_48271)
                                        FLT_CLR(w_D00A, RO2_FLT_D_B1);
                                    else
                                        fmon_fault_type = 8;
                                    FLT_REPORT(RO2_FLT_D_B1, fl_52A88, b_FD94_15)
                                } else {
                                    if (p->bE5 < c_48271)
                                        FLT_CLR(w_D00A, RO2_FLT_D_B2);
                                    else
                                        fmon_fault_type = 8;
                                    FLT_REPORT(RO2_FLT_D_B2, fl_52A98, b_FD96_0)
                                }
                                b_FD36_7 = 1;
                            }
                            b_FD36_5 = 1;
                        }
                    }
                } else {
                    b_FD36_1 = 0;
                    b_FD36_5 = 1;
                }
            } else {
                b_FD36_1 = 0;
                b_FD36_5 = 1;
                b_FD36_7 = 1;
            }
        }
    } else {
        b_FD36_0 = 0;
        b_FD36_3 = 0;
        b_FD36_4 = 0;
        b_FD36_1 = 0;
        if ((!b_FD22_8 && b_FD94_9) || (b_FD22_8 && b_FD94_10)) {
            b_FD36_5 = 1;
            b_FD36_7 = 1;
        }
        }
    } else {
        b_FD36_0 = 0;
        b_FD36_3 = 0;
        b_FD36_4 = 0;
        b_FD36_1 = 0;
        b_FD36_7 = 1;
    }

    p->bE4 = p->bCA;
    p->bE0 = (uint8)w_FD36;
}
#undef RO2_FLT_A_B1
#undef RO2_FLT_A_B2
#undef RO2_FLT_B_B1
#undef RO2_FLT_B_B2
#undef RO2_FLT_C_B1
#undef RO2_FLT_C_B2
#undef RO2_FLT_D_B1
#undef RO2_FLT_D_B2
#endif

/* ===================================================================== */
/* f_38F92: electronic throttle (EDK) state machine & H-bridge PWM       */
/* ===================================================================== */
extern void f_3A5BC(void);                                          /* 0110C6: 0x3A5BC */
extern void f_3A290(void);                                          /* 0110C6: 0x3A290 */
extern void f_36D3E(void);                                          /* 0110C6: 0x36D3E */
extern void f_376AC(uint16 code);                                   /* 0110C6: 0x376AC */
extern void f_262E0(void);                                          /* 0110C6: 0x262E0 */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);                /* 0110C6: 0x60362 */
extern uint16 f_60658(uint16 a, uint16 b);                          /* 0110C6: 0x60658 */
extern uint16 add_u16_sat(uint16 a, uint16 b);                      /* 0110C6: 0x601AE */
extern uint16 absdiff_u16(uint16 a, uint16 b);                      /* 0110C6: 0x60204 */
extern uint16 sub_u16_sat(uint16 a, uint16 b);                      /* 0110C6: 0x60220 */
extern void ip_idx_u8(const void *axis, uint8 x);                   /* 0110C6: 0x60882 */
extern void ip_idx2_u8(const void *axis, uint8 x);                  /* 0110C6: 0x608CA */
extern void ip_idx2_u16(const void *axis, uint16 x);                /* 0110C6: 0x6095A */
extern uint8 ip_u8_1d(const void *tbl);                             /* 0110C6: 0x609A4 */
extern uint8 ip_u8_2d(const void *tbl);                             /* 0110C6: 0x60A0C */

extern volatile uint16 PW2_FE34;                                    /* 0110C6: 0xFE34 */
extern bit P6_FFCC_5, P7_FFD0_4, P8_FFD4_6, b_F16C_7;
extern bit b_FD12_2, b_FD5A_9, b_FD5C_4, b_FD5C_6, b_FD5C_7, b_FD5C_14;
extern bit b_FD5E_0, b_FD72_0, b_FD72_8, b_FD82_6, b_FD90_5, b_FD90_10, b_FD90_11;
extern bit b_FD92_0, b_FD92_1, b_FD98_1, b_FDA2_13, b_FDA4_4;

extern uint8 v_C2E1, v_C2E2, v_C2E3, v_C2EA, v_C2EB, v_C2EC, v_C2FC, v_C301;
extern uint8 v_C363, v_C422, v_C62E, v_CE3F, v_E101;
extern struct fmon x_CAEE[];                                        /* 0110C6: 0xCAEE */
extern uint16 w_CFEE, w_E0D6, w_E0D8, w_E0DE, w_E0E0, w_E0E2, w_E0E4, w_E0EA;
extern uint16 w_E0F4, w_E0F6, w_E0F8;
extern sint16 s_E0FA;                                               /* 0110C6: 0xE0FA */
extern uint16 w_F96A[];
extern uint16 w_FA48, w_FAA6, w_FAA8, w_FAAC, w_FAB6, w_FAB8;
extern sint16 s_FAAA;                                               /* 0110C6: 0xFAAA */
extern uint16 w_FABC, w_FABE;
extern sint16 s_FAE8;                                               /* 0110C6: 0xFAE8 */
extern sint32 l_FAFA;                                               /* 0110C6: 0xFAFA */

extern const uint8 c_48196, c_4822D, c_4833B, c_4833C, c_4834A;
extern const uint16 c_48476, c_486B4, c_486B6, c_486BE, c_486C0, c_486C2, c_486C6;
extern const uint16 c_487CA, c_487CC;
extern const uint8 c_48C90[], c_48C97[], c_48D54[];
extern const uint16 c_494D4[];
extern const uint8 c_4DCFC[], c_4DE8F[], c_4DE93[], c_4DE97[];
extern const uint8 c_527E8[];

void f_38F92(void) /* 0110C6: 0x38F92 */
{
    uint16 prev;

    f_3A484();
    v_FAC0 = 0;
    prev = v_C60B;
    switch (v_C60B) {
    case 0:
        if (v_CE3F == 6) {
            v_C60B = 6;
            f_3A5BC();
        } else if (v_CE3F == 5) {
            f_3A5BC();
            f_3A290();
            if (b_FD92_0 || b_FD92_1) {
                v_C60B = 6;
            } else if (v_C2E3 != 0) {
                v_C60B = 3;
            } else {
                v_C60B = 5;
                v_FAC0 = 1;
                s_FAE8 = 0;
            }
        } else {
            v_C363++;
            if (v_C363 < 0x1E)
                f_36D3E();
            else
                f_376AC(0x006D);
            if (v_CE3F == 6) {
                b_FDA4_4 = 1;
                P7_FFD0_4 = 1;
                b_FD5C_4 = 0;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (b_FD5C_7) {
            if (v_C60B != 6)
                b_FD5C_6 = !b_FD5C_6;
            v_C60B = 6;
        } else if (b_FD12_2) {
            if (v_C60B != 1)
                b_FD5C_6 = !b_FD5C_6;
            v_C60B = 1;
        } else if (b_FD90_10) {
            if (v_C60B != 2)
                b_FD5C_4 = 0;
            v_C60B = 2;
        } else if ((w_FAB8 < c_486BE && ((uint16)c_48196 << 8) > w_FAB6) || v_C2E3 != 0) {
            v_C60B = 3;
        } else if ((absdiff_u16(w_FAB2, w_FAB8) < 0x0030 || w_FAB8 == c_486C2) &&
                   ((v_C60B == 5 && absdiff_u16(w_FAB8, w_FAB6) < c_486B6) ||
                    (v_C60B != 5 && absdiff_u16(w_FAB8, w_FAB6) < c_486B4) ||
                    (w_FAB6 >= c_486C2 && w_FAB2 > c_486C2)) &&
                   w_FAB8 > c_486C6 && !b_FD90_11) {
            if (v_C60B != 4) {
                if (s_E0FA >= 0) {
                    b_FD5C_6 = 1;
                    if (s_E0FA > 0x1FFF)
                        w_E0F6 = 0xFFFF;
                    else
                        w_E0F6 = s_E0FA << 3;
                } else {
                    b_FD5C_6 = 0;
                    if (s_E0FA <= -0x2000)
                        w_E0F6 = 0xFFFF;
                    else
                        w_E0F6 = (-s_E0FA) << 3;
                }
                w_F96A[0] = f_60362(w_E0F8, 0x0080, v_C2E1);
                if (w_E0F6 > w_F96A[0])
                    w_E0F6 = w_F96A[0];
                v_C60B = 4;
            }
        } else if (v_C60B != 5) {
            if (v_C60B == 3 && w_FAB8 < c_486C0 && ((uint16)c_48196 << 8) > w_FAB6) {
                goto sw1_end;
            }
            if (v_C60B == 4) {
                if (w_FAB8 >= c_486C6 &&
                    (absdiff_u16(w_FAB2, w_FAB8) < 0x0030 || w_FAB8 == c_486C2) &&
                    sub_u16_sat(w_FAB8, w_FAB6) >= c_486B4) {
                    if (v_C301 != 0xFF)
                        v_C301++;
                } else {
                    v_C301 = 0;
                }
            }
            if (v_C60B == 4 && b_FD5A_9) {
                ip_idx_u8(c_48D54, v_E101);
                ip_idx2_u16(c_494D4, w_FA48);
                s_FAE8 = -(sint16)((uint16)ip_u8_2d(c_4DE97) << 5);
            } else if (v_C60B == 3 || v_C60B == 2) {
                ip_idx_u8(c_48D54, v_E101);
                s_FAE8 = -(sint16)((uint16)ip_u8_1d(c_4DE93) << 5);
            } else {
                s_FAE8 = w_E0F6 >> 3;
                if (!b_FD5C_6)
                    s_FAE8 = -s_FAE8;
            }
            v_C60B = 5;
            v_FAC0 = 1;
        } else {
            v_FAC0 = 1;
        }
        break;
    case 6:
        break;
    default:
        v_C60B = 6;
        break;
    }

sw1_end:
    if (prev != v_C60B) {
        v_C2E2 = 0;
    } else if (v_C2E2 != 0xFF) {
        v_C2E2++;
    }

    w_FAA6 = w_FAB8;
    w_FAA8 = w_FAB6;
    w_FAAC = w_FAAE;
    w_FABE = 0;
    f_262E0();
    b_FD72_0 = !b_FD72_8;

    switch (v_C60B) {
    case 0:
        if (b_FD5C_4)
            w_E0F6 = 0xFFFF;
        else
            w_E0F6 = 0;
        b_FD5C_6 = 0;
        w_FABC = w_E0F6;
        break;
    case 3:
        if (v_C2E3 != 0) {
            if (w_E0DE < w_E0E2)
                w_E0E2 = w_E0DE;
            if (w_E0E0 < w_E0E4)
                w_E0E4 = w_E0E0;
            v_C2E3--;
        }
        if (v_C2E2 < c_4834A) {
            w_FABC = w_E0F6 = w_E0F8;
        } else {
            ip_idx_u8(c_48D54, v_E101);
            w_E0F6 = (uint16)ip_u8_1d(c_4DE8F) << 8;
            w_FABC = f_60658(w_E0F6, (uint16)v_C2E1 << 1);
        }
        b_FD5C_6 = 0;
        break;
    case 5:
        if (s_FAAA <= 0) {
            if (s_FAAA == (sint16)0x8000)
                w_E0F6 = 0xFFFF;
            else
                w_E0F6 = -(s_FAAA << 1);
            b_FD5C_6 = 0;
        } else {
            if (s_FAAA == 0x7FFF)
                w_E0F6 = 0xFFFF;
            else
                w_E0F6 = s_FAAA << 1;
            b_FD5C_6 = 1;
        }
        w_FABC = f_60658(w_E0F6, (uint16)v_C2E1 << 1);
        if (!b_FD5C_6 && w_FABC > w_E0F8 && w_E0EA < c_48476)
            w_FABC = w_E0F8;
        break;
    case 4:
        w_E0F6 = sub_u16_sat(w_E0F6, c_487CA);
        w_FABC = f_60658(w_E0F6, (uint16)v_C2E1 << 1);
        break;
    case 2:
        ip_idx_u8(c_48C90, v_C422);
        ip_idx2_u8(c_48C97, v_E101);
        prev = ip_u8_2d(c_4DCFC);
        if (!b_FD5C_4) {
            prev = f_60658(prev, (uint16)c_4822D << 3);
            if (prev > 0x00FF)
                prev = 0x00FF;
        }
        if (v_C2FC >= prev) {
            b_FD5C_4 = !b_FD5C_4;
            w_E0D6 = w_FAB6;
            v_C2FC = 0;
        } else {
            v_C2FC++;
        }
        if (w_FAB6 > w_E0D8)
            b_FD5C_6 = 0;
        else
            b_FD5C_6 = 1;
        if (b_FD5C_4)
            w_E0F6 = 0xFFFF;
        else
            w_E0F6 = 0;
        w_FABC = w_E0F6;
        break;
    case 1:
    default:
        w_E0F6 = 0;
        w_FABC = 0;
        b_FD5C_6 = !b_FD5C_6;
        break;
    }

    if (b_FD5C_6 != b_FD5E_0) {
        b_FD5E_0 = b_FD5C_6;
        b_FD5C_14 = 1;
        v_C2EA = 10;
        v_C2EB = 0;
        v_C2EC = 0;
    } else if (v_C2EA == 0) {
        if (w_FABC > 0x6666 && w_FABC > w_E0F8 && v_C60B != 0) {
            if (!P8_FFD4_6 || b_F16C_7) {
                if (v_C2EB != 0xFF)
                    v_C2EB++;
                if (v_C2EB > c_4833B) {
                    v_C62E = 1;
                    fmon_report(x_CAEE, c_527E8);
                    b_FD90_5 = b_FD82_6;
                    if (v_CAF8 & 0x0020)
#if SW_GEN >= 0x0110C6
                        w_CFEE &= 0xFFDF;
#else
                        w_CFEE &= 0xFFEF;
#endif
                }
                if (w_FABC > 0xF332)
                    w_FABC = 0xF332;
            }
            if (v_C2EC >= c_4833C) {
                prev = add_u16_sat(w_E0F8, c_487CC);
                if (prev < w_FABC)
                    w_FABC = prev;
            } else {
                v_C2EC++;
            }
        } else {
            v_C2EB = 0;
            v_C2EC = 0;
        }
    } else {
        v_C2EA--;
    }

    _bfld(S0TIC_F16C, 0x00FF, 0x0000);
    PW2_FE34 = (uint16)(((uint32)w_FABC * 0x682B) >> 16);    w_E0F4 = w_FABC >> 1;
    if (b_FD5C_6) {
        b_FDA2_13 = 0;
        P6_FFCC_5 = 0;
    } else {
        b_FDA2_13 = 1;
        P6_FFCC_5 = 1;
        w_E0F4 = -w_E0F4;
    }
    b_FD98_1 = 1;
    s_E0FA = l_FAFA >> 16;
}
