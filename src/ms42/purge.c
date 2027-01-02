/* purge.c - MS42 canister purge lambda transient limiter. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

extern bit b_FD52_2;

struct ax_ptr {
    uint8 pad0[6];
    uint16 w6;
    uint8 pad08[0x1E - 8];
    uint16 w1E;                 /* +0x1E */
#if SW_GEN >= 0x0110AB
    uint8 pad20[0xBF - 0x20];
    uint8 bBF;                  /* +0xBF */
    uint8 padC0[0xD1 - 0xC0];
    uint8 bD1;                  /* +0xD1 */
    uint8 bD2;                  /* +0xD2 */
#else
    uint8 pad20[0xB4 - 0x20];
    uint8 bBF;                  /* +0xB4 */
    uint8 padB5[0xC5 - 0xB5];
    uint8 bD1;                  /* +0xC5 */
    uint8 bD2;                  /* +0xC6 */
#endif
};

extern struct ax_ptr *v_E232;           /* 0110C6: 0xE232 */
extern uint16 lam_cp;                   /* 0110C6: 0xE23C */
extern uint16 lam_cp_latched;           /* 0110C6: 0xE23E */
extern uint16 cppwm_clc;                /* 0110C6: 0xE248 */
extern uint16 cppwm_clc_latched;        /* 0110C6: 0xE24A */
extern uint16 cp_lam_tra_max;           /* 0110C6: 0xE24E */
extern uint16 lam_mv_dif_cp;            /* 0110C6: 0xE510 */
extern uint16 cp_lam_adapt_err;         /* 0110C6: 0xE514 */

extern const uint16 c_lam_mv_dif_max_cp_1; /* 0110C6: 0x480EA */
extern const uint16 c_lam_tra_max_dif_1;   /* 0110C6: 0x48660 */
extern const uint16 c_lam_tra_max_dif_2;   /* 0110C6: 0x48662 */

extern void cp_lam_tra(uint8 flag);                  /* 0110C6: 0x1714C */
extern void lam_mv_dif_cp_calc(uint16 dif);          /* 0110C6: 0x1724E */
extern void lam_ti_update(uint16 q);                 /* 0110C6: 0x172B8 */
extern uint16 lam_limit(uint16 old_err, uint16 err); /* 0110C6: 0x3171C */

/* Limit canister purge transient lambda excursion and update purge fuel trim. */
void cp_lam_tra_limit(void) /* 0110C6: 0x17AFC */
{
    uint16 t;
    uint16 old;
    uint16 q;
    if (!b_FD52_2)
        cp_lam_tra_max = c_lam_tra_max_dif_1;
    else
        cp_lam_tra_max = c_lam_tra_max_dif_2;
    if (abs_s16_to_u16(v_E232->w6 + OFS16_ZERO) > cp_lam_tra_max + OFS16_ZERO) {
        old = cp_lam_adapt_err;
        if (!b_FD52_2) {
            b_FD52_2 = 1;
            t = c_lam_mv_dif_max_cp_1 + OFS16_ZERO;
            if (v_E232->w6 > OFS16_ZERO) {
                if (t < cp_lam_tra_max)
                    cp_lam_adapt_err = lam_mv_dif_cp = t;
                else
                    cp_lam_adapt_err = lam_mv_dif_cp = cp_lam_tra_max;
            } else
                cp_lam_adapt_err = lam_mv_dif_cp = -cp_lam_tra_max;
            lam_cp_latched = lam_cp;
            cppwm_clc_latched = cppwm_clc;
        } else {
            cp_lam_tra(1);
            if (v_E232->w6 > OFS16_ZERO)
                lam_mv_dif_cp_calc(cp_lam_tra_max + OFS16_ZERO);
            else
                lam_mv_dif_cp_calc(-(cp_lam_tra_max + OFS16_ZERO));
        }
        q = lam_limit(old, -cp_lam_adapt_err);
        lam_ti_update(q);
    } else if (b_FD52_2)
        cp_lam_tra(1);
}

/* Canister purge flow diagnosis (counterpart of MS43 cps_diag_flow_check). */
extern bit f_19B78(void);               /* 0110C6: 0x19B78 */
extern uint16 f_170C8(void);            /* 0110C6: 0x170C8 */
extern uint16 f_170EA(uint16 a);        /* 0110C6: 0x170EA */
extern uint16 f_17128(uint16 a);        /* 0110C6: 0x17128 */
extern uint16 add_u16_sat(uint16 a, uint16 b); /* 0110C6: 0x601AE */
extern uint16 clamp_u16(uint16 v, uint16 lo, uint16 hi); /* 0110C6: 0x6085A */
extern void fmon_report(struct fmon *o, const uint8 *t); /* 0110C6: 0x24722 */
extern struct fmon v_CC62[];
extern uint16 fault_bits_2[];           /* 0110C6: 0xD00A */
extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */
extern uint8 v_C1D8;
extern uint16 w_F9D6, w_F97E, w_F980, w_FA44, w_E25E, w_E252, w_E260, w_E234;
extern uint16 w_CEF6, w_CEF8, w_CEFA, w_CEFC, w_CEFE, w_CF00;
extern bit b_FD54_13, b_FD54_2, b_FD54_3, b_FD54_11, b_FD54_9, b_FD54_0;
extern bit b_FD42_12, b_FD42_13, b_FD26_0, b_FD82_6, b_FD94_4;
extern const uint8 c_48361, c_48368, c_4816C, c_48170;
extern const uint16 c_487D4, c_48680, c_48672;
extern const uint8 c_529D8[];            /* 0110C6: 0x529D8 */

#if SW_GEN < 0x0110AB
#define CPS_FLT 130
#elif SW_GEN < 0x0110C6
#define CPS_FLT 129
#else
#define CPS_FLT 132
#endif
#if SW_GEN < 0x0110C6
#define CPS_TYPE 8
#else
#define CPS_TYPE 1
#endif
#define CPS_CLR2 fault_bits_2[(CPS_FLT) >> 4] &= ~(uint16)(1 << ((CPS_FLT) & 15))

void f_19E0C(void) /* 0110C6: 0x19E0C */
{
    uint16 t;
    if (f_19B78()) {
        if (b_FD54_13) {
            if (!b_FD54_2 && !b_FD54_3) {
                b_FD54_2 = 1;
                b_FD54_3 = 0;
                w_F9D6 = c_48361;
                b_FD54_11 = 1;
                w_F97E = 0;
                w_F980 = 0;
                if (b_FD42_12 && !b_FD42_13)
                    b_FD42_12 = 0;
                if (!b_FD42_12 && b_FD42_13)
                    b_FD42_12 = 1;
                w_E25E = w_FA44;
            } else if (!b_FD54_3) {
                t = clamp_u16(add_u16_sat(f_17128(f_170EA(f_170C8())), c_487D4), 0, 0x0FFF);
                if (t > w_E252) {
                    w_E252 = add_u16_sat(w_E252, c_4816C);
                    if (w_E252 > 0x0FFF)
                        w_E252 = 0x0FFF;
                } else
                    w_E252 = t;
#if SW_GEN < 0x0110AB
                if (sub_u16_sat(w_E25E, c_48680) >= w_FA44) {
#else
                if ((w_E260 = w_FA44) <= sub_u16_sat(w_E25E, c_48680)) {
#endif
                    b_FD54_9 = 0;
                    b_FD54_0 = 1;
                    if (b_FD26_0) {
                        fmon_report(v_CC62, c_529D8);
                        b_FD94_4 = b_FD82_6;
                        if (v_CC62[0].st & 0x20)
                            fault_bits_1[(CPS_FLT) >> 4] &= ~(uint16)(1 << ((CPS_FLT) & 15));
                    } else
                        fmon_fault_type = 0;
                    CPS_CLR2;
                    #if SW_GEN < 0x0110AB
                    w_CEFE = w_FA44;
                    #else
                    w_CEF6 = w_E234;
                    w_CEF8 = c_48672;
                    w_CEFA = v_C1D8;
                    w_CEFC = c_48170;
                    w_CEFE = w_E260;
                    w_CF00 = sub_u16_sat(w_E25E, c_48680);
                    #endif
                }
            } else {
                b_FD54_9 = 0;
                b_FD54_0 = 1;
                fmon_fault_type = CPS_TYPE;
                if (b_FD26_0) {
                    fmon_report(v_CC62, c_529D8);
                    b_FD94_4 = b_FD82_6;
                    if (v_CC62[0].st & 0x20)
                        fault_bits_1[(CPS_FLT) >> 4] &= ~(uint16)(1 << ((CPS_FLT) & 15));
                } else
                    fmon_fault_type = 0;
                #if SW_GEN >= 0x0110AB
                w_CEF6 = w_E234;
                w_CEF8 = c_48672;
                w_CEFA = v_C1D8;
                w_CEFC = c_48170;
                w_CEFE = w_E260;
                w_CF00 = sub_u16_sat(w_E25E, c_48680);
                #endif
            }
        }
    } else {
        b_FD54_11 = 0;
        b_FD54_2 = 1;
        b_FD54_3 = 0;
        w_F9D6 = c_48368;
        b_FD54_13 = 0;
    }
}

/* Canister purge stuck diagnosis (counterpart of MS43 cps_diag_stuck_check). */
extern uint8 v_C1D7;                    /* 0110C6: 0xC1D7 */
extern uint8 v_C1DB;                    /* 0110C6: 0xC1DB */
extern sint16 w_CE58;                   /* 0110C6: 0xCE58 */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern uint16 w_E258, w_E25A, w_E25C;
extern bit b_FD40_5, b_FD46_3, b_FD46_4, b_FD54_12, b_FD54_8, b_FD54_10;
extern const uint8 c_48182, c_482B1, c_48362, c_48360;
extern const uint16 c_486DA, c_487D2, c_48782, c_486E6;

#define CPS_STUCK_FRAME() \
    w_CEF6 = w_E234; \
    w_CEF8 = c_48672; \
    w_CEFA = v_C1D8; \
    w_CEFC = c_48170; \
    w_CEFE = 0; \
    w_CF00 = 0xFFFF

void f_19BFC(void) /* 0110C6: 0x19BFC */
{
    if (v_C1D7 < c_48182) {
        if (f_19B78() && abs_s16_to_u16(w_CE58) < c_486DA
#if SW_GEN >= 0x0110AB
            && v_FA45 < c_482B1 && !b_FD40_5 && !b_FD46_3 && !b_FD46_4
#endif
            ) {
            if (b_FD54_13) {
                if (!b_FD54_2 && !b_FD54_3) {
                    b_FD54_2 = 1;
                    b_FD54_3 = 0;
                    w_F9D6 = c_48362;
                    w_E252 = clamp_u16(add_u16_sat(w_E252, c_487D2), 0, 0x0FFF);
                    w_E258 = c_48360;
                    w_E25A = c_48782;
                    b_FD54_11 = 1;
                    w_F97E = 0;
                    w_F980 = 0;
                    if (b_FD42_12 && !b_FD42_13)
                        b_FD42_12 = 0;
                    if (!b_FD42_12 && b_FD42_13)
                        b_FD42_12 = 1;
                    w_E25C = w_FA22;
                } else {
                    if (w_E25A > 0)
                        w_E25A--;
                    if (!b_FD54_3) {
                        if (w_E258 > 0)
                            w_E258--;
                        else
                            w_E252 = f_17128(f_170EA(f_170C8()));
                        if (!b_FD54_12 && sub_u16_sat(w_FA22, w_E25C) >= c_486E6) {
                            v_C1D8++;
                            b_FD54_12 = 1;
                        }
                    } else if (w_E25A == 0) {
                        v_C1D7++;
                        b_FD54_12 = 0;
                        b_FD54_2 = 0;
                        b_FD54_3 = 0;
                        w_F9D6 = 0;
                    }
                }
            }
        } else {
            b_FD54_11 = 0;
            b_FD54_2 = 1;
            b_FD54_3 = 0;
            w_F9D6 = c_48368;
            b_FD54_13 = 0;
            b_FD54_12 = 0;
        }
        if (v_C1D8 >= c_48170) {
            v_C1D7++;
            if (v_C1DB != 1) {
                b_FD54_8 = 1;
                b_FD54_2 = 0;
                b_FD54_3 = 0;
                w_F9D6 = 0;
                if (v_C1DB != 1)
                    b_FD54_10 = 1;
                b_FD54_11 = 0;
                if (b_FD26_0) {
                    fmon_report(v_CC62, c_529D8);
                    b_FD94_4 = b_FD82_6;
                    if (v_CC62[0].st & 0x20)
                        fault_bits_1[(CPS_FLT) >> 4] &= ~(uint16)(1 << ((CPS_FLT) & 15));
                } else
                    fmon_fault_type = 0;
                CPS_CLR2;
#if SW_GEN >= 0x0110AB
                CPS_STUCK_FRAME();
#endif
            } else {
                b_FD54_8 = 0;
                b_FD54_0 = 1;
            }
        }
    } else if (v_C1DB != 1) {
        b_FD54_8 = 0;
        b_FD54_9 = 1;
        b_FD54_11 = 0;
        b_FD54_2 = 1;
        b_FD54_3 = 0;
        w_F9D6 = c_48368;
        b_FD54_13 = 0;
#if SW_GEN >= 0x0110AB
        CPS_STUCK_FRAME();
#endif
    } else {
        b_FD54_8 = 0;
        b_FD54_0 = 1;
    }
}

extern sint16 w_E246, w_E244, w_F9E8, w_E33C, w_E426, w_FD52;
extern uint8 v_C1CB, v_C1CA;
extern bit b_FD50_14, b_FD50_2, b_FD52_4, b_FD52_6, b_FD52_5, b_FD52_7;
extern bit b_FD50_3, b_FD50_13;
extern const uint8 c_4816E;


/* Clear canister purge adaptation state
 * (counterpart of MS43 cp_adapt_state_clear). */
void f_174D2(void) /* 0110C6: 0x174D2 */
{
    w_E246 = 0;
    w_E244 = 0;
    b_FD50_14 = 0;
    v_C1CB = 0;
    if (!b_FD50_2 && (b_FD52_4 || b_FD52_6 || b_FD52_5 || b_FD52_7)) {
        w_F9E8 = 0;
        w_FD52 &= 0xFF0F;
        w_E33C &= 0xBFFF;
        w_E426 &= 0xBFFF;
    }
}

/* Clear canister purge diagnosis flags after a load change
 * (counterpart of MS43 cp_diag_flags_clear). */
void f_16EFE(void) /* 0110C6: 0x16EFE */
{
    if (b_FD50_3) {
        b_FD50_3 = 0;
        w_FD52 &= 0xFF0B;
        w_E33C &= 0xBFFF;
        w_E426 &= 0xBFFF;
        v_C1CB = 0;
        ((uint8 *)v_E232)[CP_PTR_BD2_OFS] = ((uint8 *)v_E232)[CP_PTR_BD1_OFS];
        b_FD50_13 = 1;
        if (v_C1CA < c_4816E)
            v_C1CA++;
    }
}

extern uint16 maf_kgh;                  /* 0110C6: 0xFA48 */
extern const uint16 c_49162[];          /* 0110C6: 0x49162 */
extern const uint16 c_49D28[];          /* 0110C6: 0x49D28 */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 sub_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60220 */

/* Update the canister purge lambda adaptation error (counterpart of MS43 cp_lam_tra). */
void cp_lam_tra(uint8 en) /* 0110C6: 0x1714C */
{
    uint16 old;
    uint16 t;
    old = cp_lam_adapt_err;
    if ((t = lam_mv_dif_cp + OFS16_ZERO) > 0x5000)
        t = -t;
    if ((t = muldiv_u16_sat(t, lam_cp, lam_cp_latched)) > 0x5000)
        t = 0x5000;
    if (cppwm_clc >= 0x1000)
        t = muldiv_u16_sat(t, clamp_u16(cppwm_clc_latched, 0x0FFF, 0x8000), cppwm_clc);
    cp_lam_adapt_err = OFS16_ZERO + t;
    if (lam_mv_dif_cp < OFS16_ZERO)
        cp_lam_adapt_err = -cp_lam_adapt_err;
    if (en == 1 && old != cp_lam_adapt_err) {
        f_60916((uint16)c_49162, maf_kgh);
        if (old < cp_lam_adapt_err) {
            t = add_u16_sat(old, f_609D8((uint16)c_49D28));
            if (t < cp_lam_adapt_err)
                cp_lam_adapt_err = t;
            if (cp_lam_adapt_err > 0xD000)
                cp_lam_adapt_err = 0xD000;
        } else {
            t = sub_u16_sat(old, f_609D8((uint16)c_49D28));
            if (t > cp_lam_adapt_err)
                cp_lam_adapt_err = t;
            if (cp_lam_adapt_err < 0x3000)
                cp_lam_adapt_err = 0x3000;
        }
    }
}
extern bit b_FD50_7, b_FD52_1, b_FD42_3;
extern uint8 v_C1CE;                    /* 0110C6: 0xC1CE */
extern uint8 v_C1D0;                    /* 0110C6: 0xC1D0 */
extern uint16 w_CF82;                   /* 0110C6: 0xCF82 */
extern uint16 w_F998;                   /* 0110C6: 0xF998 */
extern uint16 bank0_lam_state_2;        /* 0110C6: 0xE33E */
extern uint16 bank1_lam_state_2;        /* 0110C6: 0xE428 */
extern const uint16 c_4878C;            /* 0110C6: 0x4878C */
extern const uint16 c_4878E;            /* 0110C6: 0x4878E */
extern const uint16 c_48788;            /* 0110C6: 0x48788 */
extern const uint16 c_4878A;            /* 0110C6: 0x4878A */
extern const uint16 c_48786;            /* 0110C6: 0x48786 */
extern const uint16 c_48464;            /* 0110C6: 0x48464 */
extern const uint8 c_48181;             /* 0110C6: 0x48181 */

/* Latch the canister purge lambda difference state
 * (counterpart of MS43 cp_lam_diff_latch). */
void f_16F3C(void) /* 0110C6: 0x16F3C */
{
    if (b_FD50_7) {
        if (b_FD42_3)
            w_F998 = c_4878C;
        else
            w_F998 = c_4878E;
        b_FD50_7 = 0;
        b_FD52_1 = 0;
        v_C1CE = 0xFF;
        if (w_CF82 < c_48464)
            w_CF82 = 0;
        return;
    }
    if (v_C1D0 >= c_48181 && (bank0_lam_state_2 & 0x00C0) == 0x00C0 && (bank1_lam_state_2 & 0x00C0) == 0x00C0) {
        if (b_FD42_3)
            w_F998 = c_48788;
        else
            w_F998 = c_4878A;
    } else {
        if (v_C1D0 < c_48181)
            v_C1D0++;
        w_F998 = c_48786;
    }
    b_FD50_7 = 1;
    b_FD50_13 = 1;
    v_C1CA = 0;
}

/* f_178A4: canister purge lambda adaptation step
 * (counterpart of MS43 cp_lam_adapt). */
extern volatile uint16 i_FD50;          /* 0110C6: 0xFD50 */
extern bit b_FD52_3;
extern uint16 w_E24C, w_E238, w_E23A;
extern volatile uint16 w_E226;
extern volatile uint16 w_E22C, w_E22E;
extern sint16 w_E250;
extern const uint16 c_48698, c_4869C, c_48664, c_487D8, c_4865E, c_484AA, c_4867C, c_48674;
extern const uint8 c_482A6, c_4817A;
extern const uint8 c_48A13[], c_48A19[];
extern const uint16 c_49CF6[], c_49AF2[], c_49AE2[];
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */
extern uint16 f_60834(uint16 a, uint16 b);                  /* 0110C6: 0x60834 */
extern sint16 f_601E8(sint16 a, sint16 b);                  /* 0110C6: 0x601E8 */
extern uint16 f_60AA4(uint16 map);                          /* 0110C6: 0x60AA4 */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 x);                   /* 0110C6: 0x608CA */

extern uint8 v_C42E;                    /* 0110C6: 0xC42E */

void f_178A4(void) /* 0110C6: 0x178A4 */
{
    uint16 d;
    uint16 t;
    _bfld(i_FD50, 0x007F, 0x0004);
    _bfld(i_FD50, 0x0F00, 0x0000);
    b_FD52_2 = 0;
    b_FD52_3 = 0;
    bank0_lam_state_2 |= 0x2000;
    bank1_lam_state_2 |= 0x2000;
    w_E252 = f_17128(w_E24C);
    if ((uint8)(v_E232->bD1 - v_E232->bBF) > 1 && maf_kgh < c_48698 && maf_kgh > c_4869C && w_E252 > 0 &&
        lam_cp >= c_48664 && w_E24C < c_487D8) {
        w_E22C = f_6075C(w_E22C, v_E232->w1E, c_482A6 << 8);
        w_E22E = lam_limit(w_E238, -w_E22C);
        w_E246 = w_E244;
        f_60882((uint16)c_48A13, v_C42E);
        f_608CA((uint16)c_48A19, v_FA45);
#if SW_GEN >= 0x0110AD
        w_E244 = add_s16_sat(add_s16_sat(f_60AA4((uint16)c_49CF6), lam_mv_dif_cp + 0x8000), w_E22C + 0x8000);
#elif SW_GEN >= 0x0110AB
        w_E244 = f_601E8(add_s16_sat(f_60AA4((uint16)c_49CF6), lam_mv_dif_cp + 0x8000), w_E22C + 0x8000);
#else
        w_E244 = f_601E8(add_s16_sat(f_60AA4((uint16)c_49CF6), lam_mv_dif_cp + 0x8000), w_E22E + 0x8000);
#endif
        if (v_C1CB < c_4817A)
            v_C1CB++;
        else {
            if (!b_FD50_14 || ((w_E246 ^ w_E244) & 0x8000)) {
                b_FD50_14 = 0;
                if ((sint16)w_E244 >= 0)
                    w_E250 = c_4865E;
                else
                    w_E250 = -c_4865E;
            } else
                w_E250 = 0;
            f_60916((uint16)c_49162, maf_kgh);
            if ((sint16)w_E244 >= 0 && (sint16)w_E244 > (sint16)w_E250) {
                b_FD50_14 = 1;
                w_E226 = add_u16_sat(w_E226, mulfrac_u16(f_609D8((uint16)c_49AF2), c_484AA));
            } else if ((sint16)w_E244 < 0 && (sint16)w_E244 < (sint16)w_E250) {
                b_FD50_14 = 1;
                w_E226 = sub_u16_sat(w_E226, mulfrac_u16(f_609D8((uint16)c_49AE2), c_484AA));
            }
        }
    }
    if (w_E22E > c_4867C || -w_E22E > c_4867C) {
        t = lam_mv_dif_cp;
        lam_mv_dif_cp = f_60834(lam_limit(lam_mv_dif_cp, -w_E22E) + 0x8000, c_lam_mv_dif_max_cp_1) + 0x8000;
        if (t != lam_mv_dif_cp) {
            t = cp_lam_adapt_err;
            cp_lam_tra(0);
            d = lam_limit(t, -cp_lam_adapt_err);
            lam_ti_update(d);
            w_E22C = lam_limit(w_E22C, d);
            if (d != 0x8000) {
                w_E238 = w_E22C;
                w_E22E = 0x8000;
            }
            w_E23A = lam_limit(w_E23A, -d);
        } else
            cp_lam_tra(1);
        if (w_E23A > c_48674 || -w_E23A > c_48674)
            b_FD50_13 = 1;
    } else
        cp_lam_tra(1);
}

/* f_17338: canister purge lambda correction step
 * (counterpart of MS43 cp_lam_cor). */
extern bit b_FD50_4, b_FD50_6;
extern uint16 w_E254;                   /* 0110C6: 0xE254 */
extern uint8 v_C1D3;                    /* 0110C6: 0xC1D3 */
extern uint8 v_C1CC;                    /* 0110C6: 0xC1CC */
extern uint16 lam_cp;                   /* 0110C6: 0xE23C */
extern const uint8 c_48A1F[], c_48A2A[];
extern const uint16 c_49D38[];
extern uint16 f_60642(uint16 a, uint16 b);                  /* 0110C6: 0x60642 */

#define CP_LIMIT20(a) \
    if (cp_lam_adapt_err > c_lam_tra_max_dif_2 || -cp_lam_adapt_err > c_lam_tra_max_dif_2) { \
        if (cp_lam_adapt_err > OFS16_ZERO) \
            lam_mv_dif_cp_calc(-(c_lam_tra_max_dif_2 + OFS16_ZERO)); \
        else \
            lam_mv_dif_cp_calc(c_lam_tra_max_dif_2 + OFS16_ZERO); \
        t = lam_limit(a, -cp_lam_adapt_err); \
        lam_ti_update(t); \
    } else { \
        lam_ti_update(cp_lam_adapt_err); \
        cp_lam_adapt_err = OFS16_ZERO; \
    }

void f_17338(void) /* 0110C6: 0x17338 */
{
    uint16 t, a;
    f_60916((uint16)c_49162, maf_kgh);
    if (b_FD50_4 || b_FD50_6 || w_E254 < w_E252) {
        _bfld(i_FD50, 0x0F00, 0x0400);
        w_E226 = sub_u16_sat(w_E226, f_60642(f_609D8((uint16)c_49AE2), v_C1D3 << 8));
        if (cp_lam_adapt_err != OFS16_ZERO) {
            f_60882((uint16)c_48A1F, v_C42E);
            f_608CA((uint16)c_48A2A, v_C1CC);
            lam_cp = f_60AA4((uint16)c_49D38);
            if (!b_FD52_3) {
                if (cp_lam_adapt_err > c_lam_tra_max_dif_2 || -cp_lam_adapt_err > c_lam_tra_max_dif_2) {
                    a = cp_lam_adapt_err;
                    cp_lam_tra(1);
                    if (cp_lam_adapt_err > OFS16_ZERO)
                        lam_mv_dif_cp_calc(-(c_lam_tra_max_dif_2 + OFS16_ZERO));
                    else
                        lam_mv_dif_cp_calc(c_lam_tra_max_dif_2 + OFS16_ZERO);
                    t = lam_limit(a, -cp_lam_adapt_err);
                    lam_ti_update(t);
                } else {
                    lam_ti_update(cp_lam_adapt_err);
                    cp_lam_adapt_err = OFS16_ZERO;
                }
                b_FD52_3 = 1;
            } else {
                a = cp_lam_adapt_err;
                cp_lam_tra(1);
                if (v_E232->w6 >= OFS16_ZERO) {
                    CP_LIMIT20(a)
                }
            }
        }
    } else {
        _bfld(i_FD50, 0x0F00, 0x0200);
        w_E226 = add_u16_sat(w_E226, f_60642(f_609D8((uint16)c_49AF2), v_C1D3 << 8));
    }
    w_E252 = f_17128(w_E24C);
}

extern bit b_FD7C_0, b_FD7C_6, b_FD7C_7, b_FD7C_9, b_FD7C_11, b_FD50_13;
extern bit b_FD22_11, b_FD22_12;
extern uint8 v_C1FD, v_C202, v_C203, v_C205, v_C209, v_C211, v_C212, v_C404, v_C1FF;
extern uint16 w_CF80, w_CF7E, w_CF90, w_CF8E, w_CF8C, w_CF88, w_CF8A;

/* Reset the purge diagnosis state. */
void f_197E0(void) /* 0110C6: 0x197E0 */
{
    b_FD7C_0 = 0;
    v_C1FD = 0;
    v_C202 = 0xFF;
    w_CF80 = 0;
    v_C203 = 0;
    w_CF7E = 0;
    v_C205 = 0;
    v_C209 = 0;
    b_FD7C_7 = 0;
    v_C211 = 0;
    v_C212 = 0;
    b_FD7C_9 = 0;
#if SW_GEN >= 0x0110AB
    b_FD7C_11 = 0;
    v_C404 = 0;
#endif
#if SW_GEN >= 0x0110C6
    w_CF90 = 0;
    w_CF8E = 0;
    w_CF8C = 0;
    w_CF88 = 0;
    w_CF8A = 0;
    b_FD22_11 = 0;
    b_FD22_12 = 0;
    v_C1FF = 0;
#endif
    if (b_FD7C_6) {
        b_FD50_13 = 1;
        b_FD7C_6 = 0;
    }
}

extern uint16 w_FD54;                   /* 0110C6: 0xFD54 */
extern void f_19BFC(void);              /* 0110C6: 0x19BFC */
extern void f_19E0C(void);              /* 0110C6: 0x19E0C */
extern void f_16898(void);              /* 0110C6: 0x16898 */
extern const uint8 c_4816B;              /* 0110C6: 0x4816B */
extern uint8 v_C1DB, v_C1D8, v_C1DA, v_C1D7, v_C1D9;
extern uint16 w_FA38;                   /* 0110C6: 0xFA38 */
extern uint16 w_E064;                   /* 0110C6: 0xE064 */
extern const uint16 c_48700;             /* 0110C6: 0x48700 */
extern uint8 v_C200;                    /* 0110C6: 0xC200 */
extern bit b_FD76_10;
extern uint8 v_C1D1;                    /* 0110C6: 0xC1D1 */
extern const uint16 c_494DE[];           /* 0110C6: 0x494DE */
extern const uint16 c_4C0F0[];           /* 0110C6: 0x4C0F0 */
extern const uint8 c_48C87[];            /* 0110C6: 0x48C87 */
extern const uint8 c_4C1EA[];            /* 0110C6: 0x4C1EA */
extern uint8 v_C422;                    /* 0110C6: 0xC422 */
extern uint16 w_FC84;                   /* 0110C6: 0xFC84 */
#if SW_GEN < 0x0110AB
extern uint16 w25_FB60;
#endif
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 f_60174(uint16 a, uint16 b);                  /* 0110C6: 0x60174 */

/* Canister purge diagnosis step dispatch and PWM duty output
 * (counterpart of MS43 cp_diag_pwm_dispatch). */
void f_199A6(void) /* 0110C6: 0x199A6 */
{
    uint16 v;

    switch (w_FD54 & 0x0301) {
    case 0x0100:
        f_19BFC();
        if (!b_FD54_13 && b_FD54_3) {
            b_FD54_13 = 1;
            b_FD54_2 = 0;
            b_FD54_3 = 0;
            w_F9D6 = 0;
        }
        break;
    case 0x0200:
        f_19E0C();
        if (!b_FD54_13 && b_FD54_3) {
            b_FD54_13 = 1;
            b_FD54_2 = 0;
            b_FD54_3 = 0;
            w_F9D6 = 0;
        }
        break;
    case 1:
        if (f_17128(f_170EA(f_170C8())) < w_E252) {
            w_E252 = sub_u16_sat(w_E252, c_4816B);
        } else {
            b_FD54_0 = 0;
            b_FD54_2 = 0;
            b_FD54_3 = 0;
            w_F9D6 = 0;
            if (v_C1DB != 1)
                b_FD54_10 = 1;
            b_FD54_11 = 0;
            if (v_C1DB == 1) {
                v_C1DA = v_C1D8;
                v_C1D9 = v_C1D7;
                v_C1DB = 2;
            }
        }
        break;
    }
    f_16898();
#if SW_GEN < 0x0110AB
    if (b_FD76_10)
        w_E252 = (uint16)v_C1D1 << 4;
#endif
    if (w_CF82 < c_48464) {
        if (sub_u16_sat(w_FA38, w_E064) >= c_48700) {
            if (b_FD54_11) {
                uint16 q = w_E252;
                q /= 0x140;
                w_CF82 += q;
                if (w_E252 / 0x140 > w_CF82)
                    w_CF82 = 0xFFFF;
            } else {
                w_CF82 += w_E252 >> 6;
                if ((w_E252 >> 6) > w_CF82)
                    w_CF82 = 0xFFFF;
            }
        }
    } else
        v_C200 = 7;
#if SW_GEN >= 0x0110AB
    if (b_FD76_10)
        v = (uint16)v_C1D1 << 4;
    else {
        f_60916((uint16)c_494DE, w_E252);
        v = f_609D8((uint16)c_4C0F0);
        f_60882((uint16)c_48C87, v_C422);
        v = f_60174(v, f_609D8((uint16)c_4C1EA) - 0x0800);
    }
    if (v > 0x0FD6)
        v = 0x0FD6;
#if SW_GEN >= 0x0110AD
    if (v >= 0x28 && b_FD26_0)
#else
    if (v >= 0x028F && b_FD26_0)
#endif
        w_FC84 = (uint16)(((uint32)(v << 4) * 0x61A8) >> 16);
    else
        w_FC84 = (uint16)(((uint32)0x61A8 * 0x028F) >> 16);
#else
    f_60916((uint16)c_494DE, w_E252);
    v = f_609D8((uint16)c_4C0F0);
    f_60882((uint16)c_48C87, v_C422);
    v = f_60174(v, f_609D8((uint16)c_4C1EA) - 0x0800);
    if (v > 0x0FFF)
        v = 0x0FFF;
    if (v >= 0x20 && b_FD26_0)
        w25_FB60 = (uint16)(((uint32)(v << 4) * 0x61A8) >> 16);
    else
        w25_FB60 = (uint16)(((uint32)0x61A8 * 0x0200) >> 16);
#endif
}


extern bit b_FD50_0, b_FD50_15, b_FD50_4, b_FD0E_12;
extern uint16 w_E252, w_E510;
extern uint8 v_E227;
extern uint16 w_E33E, w_E428;
extern const uint16 c_491AE[];
extern const uint8 c_48948[], c_4D1E4[];
extern void f_174D2(void);                                  /* 0110C6: 0x174D2 */
extern void f_17338(void);                                  /* 0110C6: 0x17338 */
extern uint16 add_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern uint16 sub_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern void f_608CA(uint16 tab, uint8 x);                   /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */

#if SW_GEN < 0x0110AB
extern volatile uint16 i_FD50;          /* 0110C6: 0xFD50 */
extern volatile uint16 w_E226;
extern bit b_FD52_3;
extern uint8 v_C1D3;
#endif

/* Canister purge lambda adaptation ramp step (counterpart of MS43 cp_fac_ramp). */
void f_16FCE(uint8 m) /* 0110C6: 0x16FCE */
{
    if (!b_FD50_0)
        f_174D2();
    if (w_E252 == 0) {
        _bfld(i_FD50, 0x007F, 0x0001);
        _bfld(i_FD50, 0x0F00, 0x0100);
        if (!b_FD50_15)
            w_E226 = 0;
        if (m == 1) {
            if (cp_lam_adapt_err != 0x8000) {
                f_60916((uint16)c_49162, maf_kgh);
                if (cp_lam_adapt_err < 0x8000) {
                    cp_lam_adapt_err = add_u16_sat(cp_lam_adapt_err, f_609D8((uint16)c_49D28));
                    if (cp_lam_adapt_err > 0x8000)
                        cp_lam_adapt_err = 0x8000;
                } else {
                    cp_lam_adapt_err = sub_u16_sat(cp_lam_adapt_err, f_609D8((uint16)c_49D28));
                    if (cp_lam_adapt_err < 0x8000)
                        cp_lam_adapt_err = 0x8000;
                }
            }
        } else {
            lam_ti_update(cp_lam_adapt_err);
            cp_lam_adapt_err = 0x8000;
        }
        b_FD52_3 = 0;
        w_E33E |= 0x2000;
        w_E428 |= 0x2000;
    } else {
        if (!b_FD50_4) {
            _bfld(i_FD50, 0x007F, 0x0010);
            if (b_FD0E_12) {
                f_60916((uint16)c_491AE, w_E510);
                f_608CA((uint16)c_48948, v_E227);
                v_C1D3 = f_60A0C((uint16)c_4D1E4);
#if SW_GEN >= 0x0110AB
                b_FD0E_12 = 0;
#endif
            }
        }
        w_E33E &= 0xDFFF;
        w_E428 &= 0xDFFF;
        f_17338();
        b_FD52_2 = 0;
    }
}

extern const uint8 c_48291;
extern uint8 v_E33A, v_E424;
#if SW_GEN < 0x0110AB
extern bit b_FD76_10;
#endif

#if SW_GEN < 0x0110AB
extern void f_16898(void);              /* 0110C6: 0x16898 */
extern uint8 v_C1D1;                    /* 0110C6: 0xC1D1 */
extern uint16 w_FA38;                   /* 0110C6: 0xFA38 */
extern uint16 w_E064;                   /* 0110C6: 0xE064 */
extern const uint16 c_48700;             /* 0110C6: 0x48700 */
extern uint8 v_C200;                    /* 0110C6: 0xC200 */
extern const uint16 c_494DE[];           /* 0110C6: 0x494DE */
extern const uint16 c_4C0F0[];           /* 0110C6: 0x4C0F0 */
extern const uint8 c_48C87[];            /* 0110C6: 0x48C87 */
extern const uint8 c_4C1EA[];            /* 0110C6: 0x4C1EA */
extern uint8 v_C422;                    /* 0110C6: 0xC422 */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 f_60174(uint16 a, uint16 b);                  /* 0110C6: 0x60174 */
#endif

/* Initialise the canister purge adaptation state and compute the purge PWM duty. */
#if SW_GEN < 0x0110AB
extern uint16 w_FB60;
#define PURGE_PWM_OUT w_FB60
#else
#define PURGE_PWM_OUT w_FC84
#endif
void f_168B6(void) /* 0110C6: 0x168B6 */
{
    uint16 v;

    w_E510 = 0x8000;
    w_E252 = 0;
    w_E246 = 0;
    w_E244 = 0;
    b_FD50_14 = 0;
    v_C1CB = 0;
    lam_cp_latched = 0x3333;
    v_C1D0 = 0;
    v_C1D3 = 0x10;
    if (c_48291 == 0)
        v_E232 = (struct ax_ptr *)&v_E33A;
    else
        v_E232 = (struct ax_ptr *)&v_E424;
    f_16898();
    v_C1CE = 0xFF;
    b_FD52_1 = 0;
#if SW_GEN < 0x0110AB
    if (b_FD76_10)
        w_E252 = (uint16)v_C1D1 << 4;
#endif
    if (w_CF82 < c_48464) {
        if (sub_u16_sat(w_FA38, w_E064) >= c_48700) {
            if (b_FD54_11) {
                uint16 q = w_E252;
                q /= 0x140;
                w_CF82 += q;
                if (w_E252 / 0x140 > w_CF82)
                    w_CF82 = 0xFFFF;
            } else {
                w_CF82 += w_E252 >> 6;
                if ((w_E252 >> 6) > w_CF82)
                    w_CF82 = 0xFFFF;
            }
        }
    } else
        v_C200 = 7;
#if SW_GEN >= 0x0110AB
    if (b_FD76_10)
        v = (uint16)v_C1D1 << 4;
    else {
#endif
        f_60916((uint16)c_494DE, w_E252);
        v = f_609D8((uint16)c_4C0F0);
        f_60882((uint16)c_48C87, v_C422);
        v = f_60174(v, f_609D8((uint16)c_4C1EA) - 0x0800);
#if SW_GEN >= 0x0110AB
    }
    if (v > 0x0FD6)
        v = 0x0FD6;
#else
    if (v > 0x0FFF)
        v = 0x0FFF;
#endif
#if SW_GEN >= 0x0110AD
    if (v >= 0x28 && b_FD26_0)
#elif SW_GEN >= 0x0110AB
    if (v >= 0x028F && b_FD26_0)
#else
    if (v >= 0x20 && b_FD26_0)
#endif
        PURGE_PWM_OUT = (uint16)(((uint32)(v << 4) * 0x61A8) >> 16);
#if SW_GEN >= 0x0110AB
    else
        PURGE_PWM_OUT = (uint16)(((uint32)0x61A8 * 0x028F) >> 16);
#else
    else
        PURGE_PWM_OUT = (uint16)(((uint32)0x61A8 * 0x0200) >> 16);
#endif
}

#if SW_GEN < 0x0110AB
extern uint16 w_E254;                   /* 0110C6: 0xE254 */
extern volatile uint16 i_FD50;          /* 0110C6: 0xFD50 */
extern bit b_FD52_2;
#endif
extern uint16 w_E256;                   /* 0110C6: 0xE256 */
extern sint8 v_E5C4;                    /* 0110C6: 0xE5C4 */
extern uint16 w_E242;                   /* 0110C6: 0xE242 */
extern bit b_FD50_1, b_FD50_5, b_FD50_9, b_FD50_10;
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);         /* 0110C6: 0x6034A */

/* Canister purge adaptation step that takes over the purge flow from the
 * lambda adaptation when the requested flow is reached. */
void f_1750E(void) /* 0110C6: 0x1750E */
{
    if (!b_FD50_1)
        f_174D2();
    w_E254 = f_60174(w_E256, v_E5C4 << 4);
    if (b_FD50_1
        || (b_FD50_5 && ((b_FD50_10 && w_E252 <= w_E254)
                         || (b_FD50_9 && w_E252 >= w_E254)))) {
        _bfld(i_FD50, 0x007F, 0x0002);
        _bfld(i_FD50, 0x0F00, 0x0000);
        w_E252 = w_E254;
        lam_ti_update(cp_lam_adapt_err);
        cp_lam_adapt_err = 0x8000;
        b_FD52_2 = 0;
        b_FD52_3 = 0;
        if (w_E242 != 0)
            w_E226 = div_frac_u16_sat(w_E252, w_E242);
        else
            w_E226 = 0;
        if (w_E252 == 0) {
            w_E33E |= 0x2000;
            w_E428 |= 0x2000;
        } else {
            w_E33E &= 0xDFFF;
            w_E428 &= 0xDFFF;
        }
    } else {
        if (b_FD50_0)
            w_E226 = 0;
        if (!b_FD50_5) {
            if (b_FD0E_12 && !b_FD50_0) {
                f_60916((uint16)c_491AE, w_E510);
                f_608CA((uint16)c_48948, v_E227);
                v_C1D3 = f_60A0C((uint16)c_4D1E4);
            }
#if SW_GEN >= 0x0110AB
            b_FD0E_12 = 0;
#endif
            _bfld(i_FD50, 0x007F, 0x0020);
        }
        w_E33E &= 0xDFFF;
        w_E428 &= 0xDFFF;
        f_17338();
    }
}

/* Advance the purge diagnosis state when the stored mode reaches 0x10 or 0x0C. */
extern uint8 v_C201;
extern sint8 s_C1FD;                    /* 0110C6: 0xC1FD */
extern uint16 w_CF6A, w_CF66, w_CF6E, w_CF70, w_CF64, w_CF68, w_CF86;

void f_19836(void) /* 0110C6: 0x19836 */
{
    if (s_C1FD >= 0x10) {
        v_C201 = s_C1FD;
        v_C1FD = 8;
        v_C203++;
        b_FD7C_6 = 0;
        b_FD7C_0 = 0;
        b_FD50_13 = 1;
#if SW_GEN >= 0x0110C6
        w_CF80 = 0;
        w_CF6A = 0;
        w_CF66 = 0;
        w_CF6E = 0;
        w_CF70 = 0;
        w_CF64 = 0;
        w_CF68 = 0;
        v_C211 = 0;
        v_C212 = 0;
        v_C209 = 0;
        w_CF90 = 0;
        w_CF8E = 0;
        w_CF88 = 0;
        w_CF8A = 0;
        w_CF86 = 0;
        w_CF8C = 0;
#else
        v_C209 = 0;
        v_C212 = 0;
        v_C211 = 0;
        w_CF6A = 0;
        w_CF66 = 0;
        w_CF6E = 0;
        w_CF70 = 0;
        w_CF64 = 0;
        w_CF68 = 0;
        w_CF80 = 0;
#endif
        return;
    }
    if (v_C1FD == 0x0C) {
        v_C1FD = 0xB0;
        b_FD7C_6 = 0;
        b_FD7C_0 = 0;
        b_FD50_13 = 1;
    }
}

extern uint8 tco;                       /* 0110C6: 0xC424 */
extern uint8 v_C42E, v_FA45;
extern const uint8 c_48A13[], c_48A19[];
extern const uint16 c_49CF6[], c_49AF2[];
extern uint16 f_60AA4(uint16 map);
extern uint16 f_60642(uint16 a, uint16 b);
extern uint16 f_60834(uint16 a, uint16 b);
extern uint16 cp_lam_filt;              /* 0110C6: 0xE22C */
extern uint16 cp_lam_err_filt;          /* 0110C6: 0xE22E */
extern uint16 w_E238;
extern uint16 w_E512;                   /* 0110C6: 0xE512 */
extern uint16 w_E23A;                   /* 0110C6: 0xE23A */
extern uint16 w_FA48;                   /* 0110C6: 0xFA48 */
extern uint8 v_C1CE, v_C1DB;
extern bit b_FD36_1, b_FD52_1, b_FD52_8, b_FD7C_5, b_FD54_10, b_FD54_7, b_FD54_8;
extern bit b_FD50_9, b_FD50_11;
extern const uint8 c_4839B, c_48172, c_483C1;
extern const sint16 c_480E0;            /* 0110C6: 0x480E0 */
extern const uint16 c_48678, c_484AE;
extern const uint16 c_49162[];          /* 0110C6: 0x49162 */
extern uint16 f_60578(uint16 a, uint16 b); /* 0110C6: 0x60578 */

/* Canister purge valve learning / flow diagnosis state machine. */
void f_175FC(void) /* 0110C6: 0x175FC */
{
    uint16 old_err;
    uint16 q;

    switch (i_FD50 & 0x0A08) {
    case 0x0208:
        f_60882((uint16)c_48A13, v_C42E);
        f_608CA((uint16)c_48A19, v_FA45);
        if (w_E226 == 0xFFFF
            || abs_s16_to_u16(add_s16_sat(v_E232->w6 + 0x8000, cp_lam_adapt_err + 0x8000))
                >= f_60AA4((uint16)c_49CF6)
            || cppwm_clc >= 0x1000) {
            v_E232->bBF = v_E232->bD1;
            b_FD50_9 = 0;
            b_FD50_11 = 1;
        } else {
            f_60916((uint16)c_49162, w_FA48);
            if (v_C1CE == 0xFF)
                w_E226 = add_u16_sat(w_E226, f_60642(f_609D8((uint16)c_49AF2), (uint16)v_C1D3 << 8));
            else
                w_E226 = add_u16_sat(w_E226, f_60578(f_60642(f_609D8((uint16)c_49AF2), (uint16)v_C1D3 << 8), (uint16)v_C1CE << 8));
        }
        if (b_FD36_1)
            b_FD52_1 = 1;
        cp_lam_tra_limit();
        break;
    case 0x0808:
        if ((uint8)(v_E232->bD1 - v_E232->bBF) >= c_4839B
            && (uint8)(v_E232->bD1 - v_E232->bD2) >= c_48172) {
#if SW_GEN < 0x0110AB
            v_E232->bBF = v_E232->bD1;
#endif
            lam_mv_dif_cp = add_s16_sat(v_E232->w1E + 0x8000, cp_lam_adapt_err + 0x8000);
            if ((sint16)lam_mv_dif_cp < c_480E0)
                b_FD52_8 = 0;
            else
                b_FD52_8 = 1;
            if (abs_s16_to_u16(lam_mv_dif_cp) < c_48678 && w_E226 >= c_484AE)
                b_FD7C_5 = 1;
            else
                b_FD7C_5 = 0;
            if (v_C1DB != 1 && !b_FD54_10) {
#if SW_GEN >= 0x0110AB
                w_E234 = abs_s16_to_u16(lam_mv_dif_cp);
                if (w_E234 >= c_48672) {
#else
                if (abs_s16_to_u16(lam_mv_dif_cp) >= c_48672) {
#endif
                    if (v_C1DB != 1)
                        b_FD54_10 = 1;
                    b_FD54_11 = 0;
                    if (!b_FD26_0)
                        goto cps_no_igk;
                    fmon_report(v_CC62, c_529D8);
                    b_FD94_4 = b_FD82_6;
                    if (v_CC62[0].st & 0x20)
                        fault_bits_1[(CPS_FLT) >> 4] &= ~(uint16)(1 << ((CPS_FLT) & 15));
                    goto cps_clr;
                } else if (tco > c_483C1 && b_FD54_7) {
                    b_FD54_7 = 0;
                    b_FD54_13 = 0;
                    b_FD54_8 = 1;
                    b_FD54_2 = 1;
                    b_FD54_3 = 0;
                    w_F9D6 = c_48368;
                }
                goto cps_after;
            cps_no_igk:
                fmon_fault_type = 0;
            cps_clr:
                CPS_CLR2;
#if SW_GEN >= 0x0110AB
                w_CEF6 = w_E234;
                w_CEF8 = c_48672;
                w_CEFA = 0xFFFF;
                w_CEFC = 0;
                w_CEFE = 0;
                w_CF00 = 0xFFFF;
#endif
            cps_after:;
            }
#if SW_GEN >= 0x0110AB
            w_E512 = lam_mv_dif_cp = f_60834(lam_mv_dif_cp, c_lam_mv_dif_max_cp_1) + 0x8000;
#else
            lam_mv_dif_cp = f_60834(lam_mv_dif_cp, c_lam_mv_dif_max_cp_1) + 0x8000;
            f_60916((uint16)c_491AE, lam_mv_dif_cp);
            f_608CA((uint16)c_48948, v_E227);
            v_C1D3 = f_60A0C((uint16)c_4D1E4);
            w_E512 = lam_mv_dif_cp;
#endif
            lam_cp_latched = lam_cp;
            cppwm_clc_latched = cppwm_clc;
            old_err = cp_lam_adapt_err;
            cp_lam_adapt_err = lam_mv_dif_cp;
            q = lam_limit(old_err, -cp_lam_adapt_err);
            lam_ti_update(q);
            cp_lam_filt = v_E232->w1E;
            w_E238 = v_E232->w1E;
            w_E23A = 0x8000;
            cp_lam_err_filt = 0x8000;
            v_C1CA = c_4816E;
            v_C1CB = 0;
            b_FD50_11 = 0;
            b_FD50_3 = 0;
            b_FD50_13 = 0;
            b_FD52_2 = 0;
            w_E246 = 0;
            w_E244 = 0;
            b_FD50_14 = 0;
            v_C1CB = 0;
            b_FD0E_12 = 1;
        } else {
            cp_lam_tra_limit();
        }
        if (b_FD36_1)
            b_FD52_1 = 1;
        break;
    }
}

extern const uint8 c_48A1F[], c_48A2A[];
extern const uint8 c_4C0FA[];
extern uint8 v_C1CC;
extern sint8 s_E5C4;
extern uint16 f_60174(uint16 a, sint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_6034A(uint16 a, uint16 b);                  /* 0110C6: 0x6034A */

uint16 f_170EA(uint16 x) /* 0110C6: 0x170EA */
{
    f_60882((uint16)c_48A1F, v_C42E);
    f_608CA((uint16)c_48A2A, v_C1CC);
    return f_6034A(f_60174(x, (sint16)s_E5C4 << 4), f_60AA4((uint16)c_4C0FA));
}
