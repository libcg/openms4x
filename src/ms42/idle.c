/* idle.c - MS42 idle speed error filtering and PWM gradient limiting. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

extern bit b_FD3C_2;
extern bit b_FD60_9;
#define opst_idle b_FD3C_2

extern uint16 i_FD3E;                   /* 0110C6: 0xFD3E */
extern uint8 vs;                        /* 0110C6: 0xC442 */
extern uint8 n_dif_clrc_calc;           /* 0110C6: 0xCE4F */
extern sint16 idle_rpm_err;             /* 0110C6: 0xCE58 */
extern sint16 w_CE5A;                   /* 0110C6: 0xCE5A */
extern sint16 w_CE5C;                   /* 0110C6: 0xCE5C */
extern sint16 w_CE5E;                   /* 0110C6: 0xCE5E */
extern uint16 isa_rpm_err_corr;         /* 0110C6: 0xCE60 */
extern sint16 n_dif_mmv;                /* 0110C6: 0xCE62 */
extern uint16 w_E10C;                   /* 0110C6: 0xE10C */
extern sint16 isapwm_i_is_s16;          /* 0110C6: 0xE158 */
extern uint16 n_sp_is;                  /* 0110C6: 0xE16C */
extern uint16 n_end_is;                 /* 0110C6: 0xE170 */
extern uint16 t_ast;                    /* 0110C6: 0xF970 */
extern uint16 n_engine;                 /* 0110C6: 0xFA22 */

extern const sint16 c_n_dif_min_mmv;    /* 0110C6: 0x480EE */
extern const uint8 c_n_dif_fac;         /* 0110C6: 0x482C3 */
extern const uint8 c_n_dif_crlc;        /* 0110C6: 0x482C6 */
extern const uint8 c_t_n_dif_ast;       /* 0110C6: 0x48354 */
extern const uint8 c_isapwm_lgrd;       /* 0110C6: 0x48389 */
extern const uint8 c_vs_n_end_is;       /* 0110C6: 0x48401 */
extern const uint16 c_n_dif_max_is;     /* 0110C6: 0x486DC */
extern const uint16 c_n_dif_max_vs_is;  /* 0110C6: 0x486DE */
extern const uint16 c_n_dif_ast;        /* 0110C6: 0x486E2 */


/* Update idle RPM error, filtered minimum error, and end-of-idle RPM threshold. */
#if SW_GEN < 0x0110AB
extern uint16 w25_C964, w25_C270;
#define N_END_IS w25_C270
#else
#define N_END_IS n_end_is
#endif
void isa_speed_err_update(void) /* 0110C6: 0x2BAC0 */
{
    sint16 m;

    if (n_engine <= w_E10C) {
        idle_rpm_err = n_sp_is - n_engine;
        if (opst_idle) {
            if (i_FD3E == 0) {
                if (idle_rpm_err >= 0) {
                    n_dif_clrc_calc = 0;
                    b_FD60_9 = 0;
                } else if (w_CE5E >= idle_rpm_err) {
                    n_dif_clrc_calc = 0xFF;
                    b_FD60_9 = 0;
                } else if (b_FD60_9 || idle_rpm_err <= -150) {
                    n_dif_clrc_calc = c_n_dif_crlc;
                    b_FD60_9 = 1;
                } else
                    n_dif_clrc_calc = 0xFF;
                n_dif_mmv += mulfrac_s16(idle_rpm_err - n_dif_mmv, (uint16)n_dif_clrc_calc << 8);
            } else {
                n_dif_mmv = idle_rpm_err;
                b_FD60_9 = 1;
            }
            if (n_dif_mmv > 0)
                n_dif_mmv = 0;
            else if (c_n_dif_min_mmv > n_dif_mmv)
                n_dif_mmv = c_n_dif_min_mmv;
        } else {
            n_dif_mmv = 0;
            b_FD60_9 = 1;
        }
        w_CE5E = w_CE5C;
        w_CE5C = w_CE5A;
        w_CE5A = idle_rpm_err;
        m = mulfrac_s16(n_dif_mmv, (uint16)c_n_dif_fac << 8);
        isa_rpm_err_corr = idle_rpm_err - m;
#if SW_GEN >= 0x0110AB
        if (vs > c_vs_n_end_is)
#else
        if (vs > c_vs_n_end_is || ((uint16)c_vs_n_end_is << 7) < w25_C964)
#endif
            N_END_IS = n_sp_is + c_n_dif_max_vs_is - m;
        else
            N_END_IS = n_sp_is + c_n_dif_max_is - m;
        if (c_t_n_dif_ast > t_ast)
            N_END_IS += c_n_dif_ast;
    } else
        isa_rpm_err_corr = 0;
}



/* Clamp a to [lo, hi] and slew-limit isapwm_i_is_s16 toward a by c_isapwm_lgrd << 6. */
void isapwm_lgrd(sint16 a, sint16 lo, sint16 hi) /* 0110C6: 0x2BED6 */
{
    sint16 t;
    if (a < lo)
        a = lo;
    else if (a > hi)
        a = hi;
    if (a > isapwm_i_is_s16) {
        t = (c_isapwm_lgrd << 6) + isapwm_i_is_s16;
        if (t < a && t > isapwm_i_is_s16)
            isapwm_i_is_s16 = t;
        else
            isapwm_i_is_s16 = a;
    } else if (a < isapwm_i_is_s16) {
        t = isapwm_i_is_s16 - (c_isapwm_lgrd << 6);
        if (t > a && t < isapwm_i_is_s16)
            isapwm_i_is_s16 = t;
        else
            isapwm_i_is_s16 = a;
    }
}

extern uint16 w_F98A;                   /* 0110C6: 0xF98A */
extern uint16 w_F98E;                   /* 0110C6: 0xF98E */
extern uint16 w_E0A2;                   /* 0110C6: 0xE0A2 */
extern uint8 v_CE48;                    /* 0110C6: 0xCE48 */
extern uint8 v_CE49;                    /* 0110C6: 0xCE49 */
extern uint8 v_CE4A;                    /* 0110C6: 0xCE4A */
extern uint8 v_CE4C;                    /* 0110C6: 0xCE4C */
extern const uint8 c_022B;              /* 0110C6: 0x4822B */
extern const uint8 c_022C;              /* 0110C6: 0x4822C */
extern bit b_FD10_7;
extern bit b_FD10_9;
extern bit b_FD10_10;
extern bit b_FD42_0;

/* Leave overrun: reset the ignition ramp state and step the fuel-cut recovery factor. */
void opstate_overrun_exit_b(void) /* 0110C6: 0x131BC */
{
    w_F98A = 0;
    b_FD10_9 = 1;
    b_FD10_7 = 0;
    v_CE48 = 0;
    if (v_CE4A != 0) {
        b_FD10_10 = 1;
        w_F98E = v_CE4A;
    }
    if (v_CE49 > 1) {
        if (b_FD42_0)
            v_CE4C = mul_hi_shr7_u8(v_CE4C, c_022B);
        else
            v_CE4C = mul_hi_shr7_u8(v_CE4C, c_022C);
    }
    w_E0A2 = (uint16)v_CE4C << 8;
}

/* Idle adaptation limit and integrator reset. Counterpart of MS43 isa_ad_limit. */
extern sint16 f_2AFD4(uint16 a, uint16 b, uint16 c, uint8 d); /* 0110C6: 0x2AFD4 */

extern bit b_FD62_2, b_FD62_4, b_FD62_5;
extern bit b_FD42_9, b_FD42_11;
extern bit b_FD56_15, b_FD60_1;

extern uint16 w_E262;                   /* 0110C6: 0xE262 */
extern uint16 w_E154;                   /* 0110C6: 0xE154 */
extern uint16 w_E156;                   /* 0110C6: 0xE156 */
extern uint16 w_E14A;                   /* 0110C6: 0xE14A */
extern uint16 w_E14C;                   /* 0110C6: 0xE14C */
extern uint16 w_E148;                   /* 0110C6: 0xE148 */
extern uint16 w_F976;                   /* 0110C6: 0xF976 */

extern const uint16 c_48102;            /* 0110C6: 0x48102 */
extern const uint16 c_48104;            /* 0110C6: 0x48104 */
extern const uint16 c_487B4;            /* 0110C6: 0x487B4 */
extern const uint16 c_487B6;            /* 0110C6: 0x487B6 */
extern const uint8 c_483AB;             /* 0110C6: 0x483AB */
extern const uint8 c_483AC;             /* 0110C6: 0x483AC */

void f_2BA0A(void) /* 0110C6: 0x2BA0A */
{
    w_E262 = 0;
    isapwm_i_is_s16 = add_s16_sat(isapwm_i_is_s16, add_s16_sat(w_E154, w_E156));
    w_E154 = 0;
    w_E156 = 0;
    if (b_FD62_2) {
        if (b_FD42_11)
            goto mode_a;
        if (!b_FD42_9)
            goto mode_c;
        w_E14A = f_2AFD4(w_E14A, c_48102, c_487B4, c_483AB);
        goto done;
    mode_a:
        w_E14C = f_2AFD4(w_E14C, c_48104, c_487B6, c_483AC);
        goto done;
    mode_c:
        w_E148 = f_2AFD4(w_E148, c_48102, c_487B4, c_483AB);
    }
done:
    b_FD62_5 = 0;
    b_FD62_4 = 0;
    b_FD56_15 = 0;
    b_FD60_1 = 0;
    w_F976 = 0;
}

extern bit b_FD1C_7;

/* Leave overrun: step the fuel-cut recovery factor and reset the ignition ramp state
 * (counterpart of MS43 opstate_overrun_exit_a). */
void f_13170(void) /* 0110C6: 0x13170 */
{
    w_F98A = 0;
    if (v_CE49 > 1) {
        if (b_FD42_0)
            v_CE4C = mul_hi_shr7_u8(v_CE4C, c_022B);
        else
            v_CE4C = mul_hi_shr7_u8(v_CE4C, c_022C);
    }
    w_E0A2 = (uint16)v_CE4C << 8;
    v_CE49 = 0;
    b_FD10_9 = 1;
    b_FD10_7 = 0;
    v_CE48 = 0;
#if SW_GEN >= 0x0110C6
    b_FD1C_7 = 0;
#endif
}

extern uint8 v_C42E, v_C426, v_C442;
extern const uint8 c_4814D, c_4814C, c_4815F, c_4815E;
extern bit b_FD66_1;

/* Idle speed actuator diagnosis condition for VANOS
 * (counterpart of MS43 acr_cond_ivvt). */
bit f_126C0(void) /* 0110C6: 0x126C0 */
{
    return !(v_C42E < c_4814D || v_C42E >= c_4814C || v_C426 < c_4815F || v_C426 > c_4815E) &&
           b_FD66_1 && v_C442 == 0;
}

extern uint8 v_C442;
extern const uint8 c_483F8, c_48282, c_48283;
extern bit b_FD46_14, b_FD42_7, b_FDA8_1, b_FD78_8, b_FDA6_1, b_FD42_13, b_FD42_12, b_FD42_14;
extern uint16 w_F980, w_F97E, w_F99C, w_F9EA;
extern uint16 w_F99A;
extern const uint8 c_4826B;

/* Air conditioning switch-on delay
 * (counterpart of MS43 ac_delay). */
void f_1108C(void) /* 0110C6: 0x1108C */
{
    if (v_C442 < c_483F8 && !b_FD46_14) {
        if (b_FD42_7) {
            b_FDA8_1 = 0;
            if (!b_FD78_8)
                b_FDA6_1 = 0;
#if SW_GEN < 0x0110C6
            w_F99A = c_4826B;
#endif
            b_FD42_13 = 0;
            w_F980 = 0;
            w_F97E = 0;
            b_FD42_12 = 0;
        }
        b_FD42_14 = 1;
        w_F99C = c_48282;
        if (c_48283 > 0) {
            b_FD46_14 = 1;
            w_F9EA = c_48283;
        }
    }
}
extern bit b_FD42_4, b_FD3C_0, b_FD3C_1, b_FD54_11, b_FD42_6;
extern const uint8 c_489FA[];            /* 0110C6: 0x489FA */
extern const uint8 c_49CB6[];            /* 0110C6: 0x49CB6 */
extern const uint8 c_49CBC[];            /* 0110C6: 0x49CBC */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */

/* Update the air conditioning clutch delay timers
 * (counterpart of MS43 idle_ac_clutch_delay_update). */
void f_11000(void) /* 0110C6: 0x11000 */
{
    if (b_FD42_4 && !b_FD3C_0 && !b_FD3C_1 && !b_FD54_11) {
        if (b_FD42_6 && b_FD42_7 && w_F99A == 0) {
            if (b_FD42_14 || b_FD42_14)
                return;
            if (!b_FD42_12 && !b_FD42_13) {
                f_60882((uint16)c_489FA, v_C42E);
                w_F97E = f_609D8((uint16)c_49CB6);
            } else if (!b_FD42_12 && b_FD42_13)
                w_F980 = 0;
            b_FD42_12 = 1;
        } else {
            if (b_FD42_12 && b_FD42_13) {
                f_60882((uint16)c_489FA, v_C42E);
                w_F980 = f_609D8((uint16)c_49CBC);
            } else
                w_F97E = 0;
            b_FD42_12 = 0;
            if (w_F99C == 0) {
                b_FD42_14 = 0;
                b_FD42_14 = 0;
            }
        }
    }
}

extern uint16 w_E10C, w_E10E, w_E114, w_E152, w_E116, w_E106, w_E12E, w_E12C;
extern uint16 w_E142, w_E144, w_E150, w_E18A, w_E11C, w_E11E, w_E15A, w_E130;
extern uint16 w_E15C, w_E0B2, w_E174, w_E18C;
extern uint16 w_E154, w_E156, w_FD60, w_E166, w_FC86;
extern uint8 v_CE53, v_CE54, v_CE55, v_CE56, v_C91A, v_C926, v_C93C;
extern bit b_FD42_9, b_FD42_8, b_FD42_10, b_FD42_6, b_FD42_11, b_FD42_12;
extern bit b_FD12_14, b_FD8C_0, b_FD82_6, b_FD8A_14, b_FD8A_15;
#if SW_GEN < 0x0110AB
extern bit b_FD34_6, b_FD34_8, b_FD34_9, b_FD34_10, b_FD34_11, b_FD34_12;
#endif
extern void fmon_report(struct fmon *o, const uint8 *t); /* 0110C6: 0x24722 */
extern const uint8 c_52598[];
extern void f_2B62C(void);              /* 0110C6: 0x2B62C */

#if SW_GEN >= 0x0110C6
#define IDLE_ADAPT_FLT      (64)
#elif SW_GEN >= 0x0110AB
#define IDLE_ADAPT_FLT      (63)
#else
#define IDLE_ADAPT_FLT      (65)
#endif

/* Initialize the idle adaptation state. */
void f_2AD96(void) /* 0110C6: 0x2AD96 */
{
    w_E10C = 0x09C4;
    w_E10E = 0;
    w_E114 = 0;
    w_E152 = 0;
    w_E116 = 0;
    w_E106 = 0;
    w_E12E = 0;
    w_E12C = 0;
    w_E142 = 0;
    w_E144 = 0;
    w_E150 = 0;
    w_E18A = 0x0080;
    w_E11C = 0;
    w_E11E = 0;
    w_E15A = 0;
    w_E130 = 0;
    w_E15C = 0;
    w_E0B2 = 0;
    w_E18C = w_E174;
    idle_rpm_err = 0;
    w_CE5A = 0;
    w_CE5C = 0;
    w_CE5E = 0;
    isa_rpm_err_corr = 0;
    n_dif_mmv = 0;
    w_E154 = 0;
    isapwm_i_is_s16 = 0;
    w_E156 = 0;
    w_FD60 = 0;
#if SW_GEN >= 0x0110AB
#if SW_GEN >= 0x0110AB
    b_FD42_9 = b_FD42_8;
    b_FD42_10 = b_FD42_6;
    b_FD42_11 = b_FD42_12;
#else
    b25_FD34_9 = b25_FD34_8;
    b_FD42_10 = b_FD42_6;
    b25_FD34_11 = b25_FD34_12;
#endif
#else
    b_FD34_9 = b_FD34_8;
    b_FD34_10 = b_FD34_6;
    b_FD34_11 = b_FD34_12;
#endif
    w_E166 = 0x4000;
    b_FD12_14 = 0;
    fmon_report(FMON_REC(IDLE_ADAPT_FLT), c_52598);
    b_FD8C_0 = b_FD82_6;
    if (FMON(IDLE_ADAPT_FLT).st & FMON_ST_TESTED)
        FLT_CLR(fault_bits_1, IDLE_ADAPT_FLT);
    v_CE53 = 0;
    v_CE54 = 0xFF;
    if (b_FD8A_14)
        v_CE55 = v_C91A & 0x0F;
    if (b_FD8A_15)
        v_CE56 = v_C926 & 0x0F;
    f_2B62C();
#if SW_GEN >= 0x0110AB
    if (w_E114 <= 0x08F5)
        w_E114 = 0x08F5;
    else if (w_E114 > 0xF709)
        w_E114 = 0xF709;
#endif
    w_FC86 = (uint16)(((uint32)w_E114 * 0x09C4) >> 16);
}


#include "fltrep.h"
extern bit b_FD5C_7, b_FD12_15, b_FD5C_2, b_FD3C_0, b_FD3C_1, b_FD08_8, b_FD12_3;
extern bit b_FD90_10, b_FD82_6;
extern uint8 v_C2FB, v_C2EE, fmon_fault_type;
extern sint8 v_C2EF;
extern const uint8 c_48350, c_481FA, c_481B3;
extern uint16 w_E204, w_FB1E, w_FB1A, w_FAB2;
extern const uint16 c_487E8;
extern uint16 f_60000(uint16 x);                         /* 0110C6: 0x60000 */
extern uint8 f_60188(uint16 a, sint16 b);                /* 0110C6: 0x60188 */
extern uint16 f_6034A(uint16 a, uint16 b);               /* 0110C6: 0x6034A */
extern void f_60916(uint16 tab, uint16 x);               /* 0110C6: 0x60916 */
extern uint16 f_609D8(uint16 curve);                     /* 0110C6: 0x609D8 */
extern sint8 f_60136(uint8 a, sint8 b);                  /* 0110C6: 0x60136 */
extern sint8 f_6020E(sint8 a, uint16 b);                 /* 0110C6: 0x6020E */
extern void fmon_report(struct fmon *o, const uint8 *t); /* 0110C6: 0x24722 */
extern const uint8 c_52838[];
extern const uint16 c_4918C[], c_49B3E[], c_49B46[];

#if SW_GEN >= 0x0110C6
#define IDLE_CORR_FLT       (106)
#else
#define IDLE_CORR_FLT       (105)
#endif

/* Idle speed adaptation correction step. */
void f_3AC02(void) /* 0110C6: 0x3AC02 */
{
    uint16 v;

    if (!b_FD5C_7 || !b_FD12_15 || b_FD5C_2 || v_C2FB < c_48350)
        goto clear;
    if (f_60000(w_E204) >= c_487E8)
        goto clear;
    if (b_FD3C_0 || b_FD3C_1 || !b_FD08_8)
        goto clear;
    if (b_FD12_3) {
        v_C2EE = f_60188(v_C2EE, v_C2EF);
        v_C2EF = 0;
        if (v_C2EE < c_481FA) {
            if (v_C2EE == 0) {
                fmon_report(FMON_REC(IDLE_CORR_FLT), c_52838);
                b_FD90_10 = b_FD82_6;
                if (FMON(IDLE_CORR_FLT).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, IDLE_CORR_FLT);
            }
        } else {
            fmon_fault_type = 8;
            fmon_report(FMON_REC(IDLE_CORR_FLT), c_52838);
            b_FD90_10 = b_FD82_6;
            if (FMON(IDLE_CORR_FLT).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, IDLE_CORR_FLT);
            v_C2EE = c_481FA;
        }
    }
    v = f_6034A(w_FB1E, w_FB1A << 6);
    f_60916((uint16)c_4918C, w_FAB2);
    if (v < f_609D8((uint16)c_49B3E) || v > f_609D8((uint16)c_49B46))
        v_C2EF = f_60136(c_481B3, v_C2EF);
    else
        v_C2EF = f_6020E(v_C2EF, 1);
    goto out;
clear:
    v_C2EF = 0;
out:
    b_FD12_3 = 0;
}

extern bit b_FD26_0;
extern const uint8 c_494BA[], c_488C8[], c_4BCC2[], c_49440[], c_49452[], c_4BA46[], c_493A8[], c_4B012[], c_4938E[], c_48C3F[], c_4DBBA[], c_491A4[], c_4D1E0[];
extern uint16 w_E118, w_E11A, w_E140, w_E0B0, w_E110, w_E0B6, w_FA22, w_FA3C;
extern uint8 v_CE50, v_C424, v_C1E4, v_C42E;
extern const uint16 c_487C2, c_486D2;
extern const uint8 c_4838C;
extern bit b_FD76_6, b_FD54_10, b_FD62_7, b_FD62_11;
extern uint16 f_60174(uint16 a, uint16 b);
extern void f_608CA(uint16 tab, uint8 x);
extern uint16 f_60AA4(uint16 map);
extern uint16 f_6095A(uint16 tab, uint16 x);
extern uint16 mulfrac_u16(uint16 a, uint16 b);
extern uint8 f_60A0C(uint16 map);
extern uint8 f_609A4(uint16 curve);
extern void f_2B504(void);
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);

#if SW_GEN < 0x0110AB
extern uint16 w25_C20C, w25_C236, w25_C23C, w25_C23E, w25_FB62;
extern bit b25_FD34_8, b25_FD34_9, b25_FD34_11, b25_FD34_12;
#define w_E11A w25_C20C
extern sint16 f_60148(sint16 a, sint16 b);
#endif

void f_2AB60(void) /* 0110C6: 0x2AB60 */
{
    if (b_FD26_0) {
#if SW_GEN >= 0x0110AB
        w_E118 = f_60174(w_E106, (sint16)w_E144 >> 2);
#else
        if (!b_FD42_8)
            w25_C236 = (sint16)w25_C23C >> 2;
        else
            w25_C236 = (sint16)w25_C23E >> 2;
        w_E118 = f_60174(w_E106, f_60148((sint16)w_E144 >> 2, w25_C236));
#endif
        w_E11A = w_E118;
        if (b_FD3C_1) {
            f_60916((uint16)c_494BA, w_FA22);
            f_608CA((uint16)c_488C8, v_C424);
            w_E11A = add_u16_sat(w_E11A, f_60AA4((uint16)c_4BCC2));
        }
        w_E11A = mul_u16_q15_sat(w_E11A, w_E18A);
        f_60916((uint16)c_49440, w_E0B6);
        f_6095A((uint16)c_49452, w_FA22);
        w_E140 = f_60AA4((uint16)c_4BA46);
        w_E12E = mulfrac_u16(w_E11A, w_E140);
        w_E12C = add_u16_sat(w_E12E, w_E11C);
    } else
        w_E12C = 0;
    f_60916((uint16)c_493A8, w_E12C);
    w_E0B0 = f_609D8((uint16)c_4B012);
    f_60916((uint16)c_4938E, w_E0B6);
    f_608CA((uint16)c_48C3F, v_C42E);
#if SW_GEN >= 0x0110AB
    v_CE50 = f_60A0C((uint16)c_4DBBA);
    w_E0B2 = mulfrac_u16((uint16)v_CE50 << 8, w_E0B0);
#else
    w_E0B2 = mulfrac_u16((uint16)(v_CE50 = f_60A0C((uint16)c_4DBBA)) << 8, w_E0B0);
#endif
    if (w_E0B2 <= 0x3FFF)
        w_E0B2 = w_E0B2 << 2;
    else
        w_E0B2 = 0xFFFF;
    if (b_FD8A_14 || b_FD8A_15) {
        if ((b_FD8A_15 && ((uint8)(v_CE56 & 2) != 0) && !b_FD8A_14) ||
            (b_FD8A_14 && ((uint8)(v_CE55 & 5) != 0) && !b_FD8A_15))
            w_E10E = c_487C2;
        else if (b_FD8A_14 && ((uint8)(v_CE55 & 2) != 0) && !b_FD8A_15)
            w_E10E = 0;
        else
            w_E10E = w_E110;
        if (b_FD8A_15 && ((uint8)(v_CE56 & 5) != 0) && !b_FD8A_14)
            w_E114 = 0;
        else
            f_2B62C();
    } else {
#if SW_GEN >= 0x0110AB
        w_E10E = w_E110;
        f_2B62C();
#else
        if (b_FD76_6)
            w_E10E = (uint16)v_C1E4 << 8;
        else
            w_E10E = w_E110;
        f_2B62C();
#endif
    }
#if SW_GEN >= 0x0110AB
    if (b_FD76_6)
        w_E114 = (uint16)v_C1E4 << 8;
    if (w_E114 <= 0x08F5)
        w_E114 = 0x08F5;
    else if (w_E114 > 0xF709)
        w_E114 = 0xF709;
    w_FC86 = (uint16)(((uint32)w_E114 * 0x09C4) >> 16);
#else
    w25_FB62 = (uint16)(((uint32)w_E114 * 0x09C4) >> 16);
#endif
    if (b_FD3C_2 && !b_FD54_10) {
        w_E262 = f_6075C(w_E262, w_E10E, c_486D2);
        if (absdiff_u16(w_E10E, w_E262) < (uint16)c_4838C << 8)
            b_FD62_7 = 1;
        else {
            b_FD62_7 = 0;
            w_E262 = w_E10E;
        }
    }
    if (b_FD3C_2 && !b_FD62_11)
        f_2B504();
#if SW_GEN >= 0x0110AB
    b_FD42_9 = b_FD42_8;
    b_FD42_10 = b_FD42_6;
    b_FD42_11 = b_FD42_12;
#else
    b25_FD34_9 = b25_FD34_8;
    b_FD42_10 = b_FD42_6;
    b25_FD34_11 = b25_FD34_12;
#endif
    f_60916((uint16)c_491A4, w_E10E);
    w_FA3C = (uint16)f_609A4((uint16)c_4D1E0) << 1;
}
#if SW_GEN < 0x0110AB
#undef w_E11A
#endif

extern uint16 w_E172;
extern const uint16 c_486E0, c_4876A;

/* Restart the idle timer from the calibration value while the idle speed is far
 * enough above the target, otherwise mark the idle state. */
void f_2BE78(void) /* 0110C6: 0x2BE78 */
{
    if ((uint16)(w_E172 - c_486E0) > w_FA22) {
        w_F976 = c_4876A;
        w_E172 = w_FA22;
    } else
        b_FD60_1 = 1;
}

extern bit b_FD42_6, b_FD42_7, b_FD54_11, b_FD42_12, b_FD42_14;
extern uint16 w_F99A, w_F97E;
extern const uint8 c_489FA[], c_49CB6[];
extern uint8 v_C42E;
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */

void f_110CE(void) /* 0110C6: 0x110CE */
{
    if (b_FD42_6 && b_FD42_7 && !b_FD54_11 && w_F99A == 0) {
        f_60882((uint16)c_489FA, v_C42E);
        w_F97E = f_609D8((uint16)c_49CB6);
        b_FD42_12 = 1;
    } else {
        b_FD42_14 = 0;
        b_FD42_14 = 0;
    }
}

extern uint16 w_FA22, w_E196;
extern uint8 v_C422;
extern bit b_FD3C_0, b_FD3C_1;
extern const uint16 c_486EA;
extern const uint8 c_482BE;
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */

void f_2BEA6(void) /* 0110C6: 0x2BEA6 */
{
    if (w_FA22 < c_486EA && !b_FD3C_0 && !b_FD3C_1)
        w_E196 = f_6075C(w_E196, (uint16)v_C422 << 8, (uint16)c_482BE << 8);
}

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 mul_u16_q15_sat(uint16 a, uint16 b);          /* 0110C6: 0x605F6 */
extern uint8 v_FAB5;                    /* 0110C6: 0xFAB5 */
extern uint16 w_E13E;                   /* 0110C6: 0xE13E */
extern const uint8 c_48D1D[], c_4DE61[], c_4945C[], c_4BA86[], c_4DE7B[], c_48C87[];

/* Idle actuator filter update. */
void f_2B62C(void) /* 0110C6: 0x2B62C */
{
    f_60882((uint16)c_48D1D, v_FAB5);
    w_E13E = f_6075C(w_E13E, w_E10E, (uint16)f_609A4((uint16)c_4DE61) << 8);
    f_60916((uint16)c_4945C, w_E13E);
    w_E114 = f_609D8((uint16)c_4BA86);
    f_60882((uint16)c_48C87, v_C422);
    w_E114 = mul_u16_q15_sat(w_E114, (uint16)f_609A4((uint16)c_4DE7B) << 8);
}

extern bit b_FD60_10, b_FD62_0, b_FD42_8, b_FD42_12;
#if SW_GEN >= 0x0110AB
#define ISA_GEAR_PREV b_FD42_9
#define ISA_AC_PREV   b_FD42_11
#else
extern bit b_FD34_9, b_FD34_11;
#define ISA_GEAR_PREV b_FD34_9
#define ISA_AC_PREV   b_FD34_11
#endif
extern uint16 w_E150;                   /* 0110C6: 0xE150 */
extern uint16 w_E144;                   /* 0110C6: 0xE144 */
extern uint16 w_E146;                   /* 0110C6: 0xE146 */
extern uint16 w_E198;                   /* 0110C6: 0xE198 */
extern uint8 v_E0B7;                    /* 0110C6: 0xE0B7 */
extern const uint8 c_4838E;             /* 0110C6: 0x4838E */
extern const uint16 c_487BA;            /* 0110C6: 0x487BA */
extern const uint8 c_482C2;             /* 0110C6: 0x482C2 */
extern const uint8 c_48443;             /* 0110C6: 0x48443 */
extern const uint8 c_48196;             /* 0110C6: 0x48196 */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */
extern sint16 f_601E8(sint16 a, sint16 b);                  /* 0110C6: 0x601E8 */

/* Idle speed actuator adaptation update
 * (counterpart of MS43 isa_ad_update). */
void f_2B504(void) /* 0110C6: 0x2B504 */
{
    if (b_FD60_10) {
        w_E150 = f_6075C(w_E150 + 0x8000, w_E144 + 0x8000, (uint16)c_4838E << 8) + 0x8000;
        if (abs_s16_to_u16(f_601E8(w_E144, w_E150)) < c_487BA)
            b_FD62_5 = 1;
        else
            b_FD62_5 = 0;
        if (abs_s16_to_u16(idle_rpm_err) < c_482C2)
            b_FD62_4 = 1;
        else
            b_FD62_4 = 0;
        if (b_FD62_5 && b_FD62_4) {
            w_E198--;
            if (w_E198 == 0) {
                w_E146 = w_E150;
                w_E198 = c_48443;
            }
        } else
            w_E198 = c_48443;
    }
    if (b_FD62_0 && v_E0B7 < c_48196) {
        if (!((b_FD42_8 && !ISA_GEAR_PREV && !b_FD42_12 && !ISA_AC_PREV) ||
              (b_FD42_12 && !ISA_AC_PREV && !b_FD42_8 && !ISA_GEAR_PREV))) {
            if (!b_FD42_12 && ISA_AC_PREV) {
                w_E14C = f_2AFD4(w_E14C, c_48104, c_487B6, c_483AC);
                return;
            } else if ((b_FD42_12 && !ISA_AC_PREV && b_FD42_8 && ISA_GEAR_PREV) ||
                       (!b_FD42_8 && ISA_GEAR_PREV && !b_FD42_12 && !ISA_AC_PREV)) {
                w_E14A = f_2AFD4(w_E14A, c_48102, c_487B4, c_483AB);
                return;
            }
        } else {
            w_E148 = f_2AFD4(w_E148, c_48102, c_487B4, c_483AB);
        }
    }
}

extern bit b_FD82_6, b_FD92_5, b_FD98_13;
extern uint8 v_C60B, v_C2E3, v_C2FF, v_C300, v_C62E, v_CBAE, v_CBB8;
extern volatile uint8 v_FAB3;
extern uint16 w_E0DE, w_E0E0;
extern volatile uint16 w_E0E2, w_E0E4;
extern const uint8 c_48196, c_481B0, c_481F7, c_482BB;
extern const uint16 c_486B0, c_486B2;
extern const uint8 c_528E8[];
extern void f_24722(uint8 *o, const uint8 *t);
extern uint16 w_CFF0[];
#if SW_GEN >= 0x0110C6
#define LAM_DIAG_CLR_W    w_CFF0[0]
#define LAM_DIAG_CLR_MASK 0xFFDF
#else
#define LAM_DIAG_CLR_W    w_CFF0[1]
#define LAM_DIAG_CLR_MASK 0xFFF7
#endif

/* Filter dual-bank sensor signals, clamp against bounds, and debounce fault status. */
void f_3AA72(void) /* 0110C6: 0x3AA72 */
{
    uint8 step;

    if (v_C60B == 3 && v_FAB3 < c_48196 && v_C2E3 == 0) {
        w_E0E2 = f_6075C(w_E0E2, w_E0DE, (uint16)c_482BB << 8);
        if (w_E0E2 <= c_486B0) {
            if (w_E0E2 < c_486B2) {
                w_E0E2 = c_486B2;
                step = c_481B0;
#if SW_GEN >= 0x0110AB
            } else if (w_E0DE < c_486B2) {
                step = 0;
#endif
            } else {
                step = 0xFF;
            }
        } else {
            w_E0E2 = c_486B0;
            step = c_481B0;
        }
        v_C2FF = f_60188(v_C2FF, (sint8)step);
        if (v_C2FF >= c_481F7) {
            v_C62E = 1;
            f_24722(&v_CBAE, c_528E8);
            b_FD92_5 = b_FD82_6;
            if (v_CBB8 & 0x20)
                LAM_DIAG_CLR_W &= LAM_DIAG_CLR_MASK;
            v_C2FF = c_481F7;
        }

        w_E0E4 = f_6075C(w_E0E4, w_E0E0, (uint16)c_482BB << 8);
        if (w_E0E4 <= c_486B0) {
            if (w_E0E4 < c_486B2) {
                w_E0E4 = c_486B2;
                step = c_481B0;
#if SW_GEN >= 0x0110AB
            } else if (w_E0E0 < c_486B2) {
                step = 0;
#endif
            } else {
                step = 0xFF;
            }
        } else {
            w_E0E4 = c_486B0;
            step = c_481B0;
        }
        v_C300 = f_60188(v_C300, (sint8)step);
        if (v_C300 >= c_481F7) {
            v_C62E = 2;
            f_24722(&v_CBAE, c_528E8);
            b_FD92_5 = b_FD82_6;
            if (v_CBB8 & 0x20)
                LAM_DIAG_CLR_W &= LAM_DIAG_CLR_MASK;
            v_C300 = c_481F7;
        }

        if (v_C2FF == 0 && v_C300 == 0) {
            f_24722(&v_CBAE, c_528E8);
            b_FD92_5 = b_FD82_6;
            if (v_CBB8 & 0x20)
                LAM_DIAG_CLR_W &= LAM_DIAG_CLR_MASK;
        }
    }
    b_FD98_13 = 1;
}

extern bit b_FD06_12, b_FD12_14, b_FD12_15, b_FD5C_3, b_FD62_0;
extern bit b_FD84_6, b_FD8A_14, b_FD8A_15, b_FD8C_0;
extern uint8 v_C18D, v_C42E, v_C439, v_E10F, v_E13F, v_E167;
extern uint16 w_E10E, w_E168, w_E16A, w_E204, w_FA36, w_FA3A, w_FA48;
extern const uint8 c_48168, c_4816A, c_482A7, c_482CD, c_48315, c_48387, c_48388;
extern const uint16 c_487E8;
extern const uint8 c_488A7[], c_4CEBE[], c_4CEC2[];
extern uint8 f_6019E(uint8 a, uint8 b);                     /* 0110C6: 0x6019E */
extern uint8 f_601F8(uint8 a, uint8 b);                     /* 0110C6: 0x601F8 */
extern uint16 f_601AE(uint16 a, uint16 b);                  /* 0110C6: 0x601AE */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x60362 */
extern uint16 f_60578(uint16 a, uint16 b);                  /* 0110C6: 0x60578 */

/* Filter idle-air adaptation value against dynamic bounds and report faults. */
void f_2B194(void) /* 0110C6: 0x2B194 */
{
    uint8 lim;

    if (v_E13F > c_48388 && v_E13F < c_48387 &&
        !b_FD5C_3 && !b_FD06_12 && !b_FD84_6 && !b_FD8A_14 && !b_FD8A_15 &&
        f_60000(w_E204) < c_487E8 &&
        b_FD62_0 && !b_FD8C_0 &&
        v_C439 < c_48315 && v_C42E > c_482CD && b_FD12_15) {
        if (b_FD12_14) {
            w_E166 = f_6075C(w_E166, w_E168, (uint16)c_4816A << 8);
            if (v_E167 > v_CE54)
                v_C62E = 2;
            else if (v_E167 < v_CE53)
                v_C62E = 1;
            v_C18D = (uint8)(w_FA48 >> 4);
            fmon_report(FMON_REC(IDLE_ADAPT_FLT), c_52598);
            b_FD8C_0 = b_FD82_6;
            if (FMON(IDLE_ADAPT_FLT).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, IDLE_ADAPT_FLT);
        }
        f_60882((uint16)c_488A7, v_E10F);
        lim = f_609A4((uint16)c_4CEC2);
        v_CE53 = f_6019E(v_CE53, c_48168);
        if (lim <= v_CE53)
            v_CE53 = lim;
        lim = f_609A4((uint16)c_4CEBE);
        v_CE54 = f_601F8(v_CE54, c_48168);
        if (lim >= v_CE54)
            v_CE54 = lim;
        w_E16A = f_60362(f_601AE(c_482A7, f_60578(w_FA3A, w_E10E)), w_FA36, w_E18A);
        w_E168 = f_60362(w_E16A, 0x4000, w_FA48);
        b_FD12_14 = 1;
    } else {
        b_FD12_14 = 0;
    }
}

extern bit b_FD10_14, b_FD10_15, b_FD12_0, b_FD12_1, b_FD12_7, b_FD5C_15;
extern uint16 w_E0B8, w_E0BA, w_E0BC, w_E0BE, w_E0C4, w_E0C6;
extern volatile uint16 w_E0C0, w_E0C2;
extern uint16 w_E0E6, w_E0E8, w_FCA0, w_FCA2, w_FCA4, w_FCA6;
#if SW_GEN >= 0x0110AB
extern const uint8 c_48349;
#define C_TPS_INIT c_48349
#else
extern bit b_FD26_0, b_FD82_6, b_FD92_3, b_FD92_4;
extern uint8 v_C62E, v_CB96[], v_CBA0, v_CBA2[], v_CBAC, v_CBB8;
extern uint16 w_CFF0[2];
extern const uint8 c_481BB, c25_4820A, c25_48319;
extern const uint8 fl_528C8[], fl_528D8[], fl_528E8[];
extern void f_24548(uint8 *entry, const uint8 *cfg, uint8 a, uint8 b);
extern void f_24722(uint8 *entry, const uint8 *cfg);
#define C_TPS_INIT c25_48319
#endif
extern const uint16 c_48478, c_48484, c_48486, c_48488, c_4848A;
extern const uint16 c_48704, c_48706, c_4870A, c_48710, c_48712, c_48714, c_48716;
extern uint16 f_60536(uint16 a, uint16 b);                  /* 0110C6: 0x60536 */
extern uint16 f_60220(uint16 a, uint16 b);                  /* 0110C6: 0x60220 */

/* Scale dual-potentiometer throttle/pedal ADC channels, clamp adaptation
 * baselines, and compute normalized relative positions. */
void f_3A5BC(void) /* 0110C6: 0x3A5BC */
{
    w_E0BC = f_60536(w_FCA2 & 0x03FF, c_4870A);
    if (w_E0BC < c_48712 || w_E0BC > c_48710)
        w_E0BC = c_48704;

    w_E0BE = f_60536(w_FCA0 & 0x03FF, c_4870A);
    if (w_E0BE < c_48716 || w_E0BE > c_48714)
        w_E0BE = c_48704;

    w_E0DE = f_60536(w_FCA6 & 0x03FF, c_4870A);
    if (w_E0DE < c_48486 || w_E0DE > c_48484)
        w_E0DE = c_486B0;

    w_E0E0 = f_60536(w_FCA4 & 0x03FF, c_4870A);
    if (w_E0E0 < c_4848A || w_E0E0 > c_48488)
        w_E0E0 = c_486B0;

    if (b_FD5C_15) {
#if SW_GEN >= 0x0110AB
        if (b_FD92_5) {
            v_C2FF = c_481F7;
            v_C300 = c_481F7;
        }
#else
        if (b_FD92_3 && w_E0BC >= c_48706 && w_E0BC <= c_48704) {
            v_CB96[1] = 1;
            if (b_FD26_0) {
                f_24548(v_CB96, fl_528C8, c_481BB, c25_4820A);
                b_FD92_3 = b_FD82_6;
                if ((v_CBA0 & 0x20) == 0)
                    goto v25_ch2;
                goto v25_clr1;
            } else {
                v_C62E = 0;
                goto v25_ch2;
            }
        v25_clr1:
            w_CFF0[1] &= 0xFFFD;
        }
    v25_ch2:
        if (b_FD92_4 && w_E0BE >= c_48706 && w_E0BE <= c_48704) {
            v_CBA2[1] = 1;
            if (b_FD26_0) {
                f_24548(v_CBA2, fl_528D8, c_481BB, c25_4820A);
                b_FD92_4 = b_FD82_6;
                if ((v_CBAC & 0x20) == 0)
                    goto v25_ch3;
                goto v25_clr2;
            } else {
                v_C62E = 0;
                goto v25_ch3;
            }
        v25_clr2:
            w_CFF0[1] &= 0xFFFB;
        }
    v25_ch3:
        if (b_FD92_5) {
            if (w_E0DE >= c_486B2 && w_E0DE <= c_486B0
                    && w_E0E0 >= c_486B2 && w_E0E0 <= c_486B0) {
                f_24722(&v_CBAE, fl_528E8);
                b_FD92_5 = b_FD82_6;
                if ((v_CBB8 & 0x20) == 0)
                    goto v25_adapt;
                goto v25_clr3;
            } else {
                v_C2FF = c_481F7;
                v_C300 = c_481F7;
                goto v25_adapt;
            }
        v25_clr3:
            w_CFF0[1] &= 0xFFF7;
        }
    v25_adapt:
#endif
        if (w_E0C0 < w_E0BC)
            w_E0C0 = f_601AE(w_E0C0, c_48478);
        if (w_E0C2 < w_E0BE)
            w_E0C2 = f_601AE(w_E0C2, c_48478);
        if (!b_FD12_7) {
            if (w_E0E2 < w_E0DE)
                w_E0E2 = f_601AE(w_E0E2, c_48478);
            if (w_E0E4 < w_E0E0)
                w_E0E4 = f_601AE(w_E0E4, c_48478);
        }
    } else {
        w_E0C0 = f_601AE(w_E0BC, c_48478);
        w_E0C2 = f_601AE(w_E0BE, c_48478);
        w_E0E2 = f_601AE(w_E0DE, c_48478);
        w_E0E4 = f_601AE(w_E0E0, c_48478);
        v_C2E3 = C_TPS_INIT;
    }

    if (w_E0C0 < c_48704) {
        if (w_E0C0 < c_48706)
            w_E0C0 = c_48706;
    } else {
        w_E0C0 = c_48704;
    }
    w_E0C4 = w_E0C0;

    if (w_E0C2 < c_48704) {
        if (w_E0C2 < c_48706)
            w_E0C2 = c_48706;
    } else {
        w_E0C2 = c_48704;
    }
    w_E0C6 = w_E0C2;

    if (w_E0E2 < c_486B0) {
        if (w_E0E2 < c_486B2)
            w_E0E2 = c_486B2;
    } else {
        w_E0E2 = c_486B0;
    }

    if (w_E0E4 < c_486B0) {
        if (w_E0E4 < c_486B2)
            w_E0E4 = c_486B2;
    } else {
        w_E0E4 = c_486B0;
    }

    b_FD10_14 = 0;
    w_E0B8 = f_60220(w_E0BC, w_E0C0);
    if (w_E0B8 > 0x7FFF)
        w_E0B8 = 0xFFFF;
    else
        w_E0B8 = w_E0B8 << 1;

    b_FD10_15 = 0;
    w_E0BA = f_60220(w_E0BE, w_E0C2);
    if (w_E0BA > 0x7FFF)
        w_E0BA = 0xFFFF;
    else
        w_E0BA = w_E0BA << 1;

    b_FD12_0 = 0;
    w_E0E6 = f_60220(w_E0DE, w_E0E2);
    if (w_E0E6 > 0x7FFF)
        w_E0E6 = 0xFFFF;
    else
        w_E0E6 = w_E0E6 << 1;

    b_FD12_1 = 0;
    w_E0E8 = f_60220(w_E0E0, w_E0E4);
    if (w_E0E8 > 0x7FFF)
        w_E0E8 = 0xFFFF;
    else
        w_E0E8 = w_E0E8 << 1;
}

/* Idle target air mass / setpoint slew and blending */
extern bit b_FD02_14, b_FD12_9, b_FD12_10, b_FD12_11, b_FD12_13, b_FD14_12;
extern bit b_FD3C_2, b_FD42_8, b_FD62_12, b_FD62_14, b_FD78_4, b_FD96_1;
extern uint8 v_C187, v_C424, v_C442, v_CE43;
extern uint16 w_FD42, w_E16C, w_E16E, w_E174, w_E176, w_E178, w_E17A, w_E17C, w_E17E;
extern uint16 w_E180, w_E182, w_E184, w_E186, w_E188, w_E18C, w_E18E, w_E190, w_E196;
extern const uint8 c_48301[];
extern const uint16 c_486F8;
extern const uint8 c_48941[], c_489D5[], c_48F9E[], c_49C6E[], c_4AFC6[], c_4AFD6[];
extern const uint8 c_4CB82[], c_4CBDE[], c_4ECF0[];
extern uint16 f_60174(uint16 a, uint16 b);                  /* 0110C6: 0x60174 */
extern uint16 f_609D8(uint16 tab);                          /* 0110C6: 0x609D8 */
extern void f_60B40(uint16 tab, uint8 x);                   /* 0110C6: 0x60B40 */
extern uint16 f_60BEA(uint16 tab);                          /* 0110C6: 0x60BEA */

#if SW_GEN < 0x0110AB
extern bit b25_FD32_5, b25_FD38_3, b25_FD38_4, b25_FD44_13;
extern volatile uint16 w25_C290;
#endif

void f_2BBDC(void) /* 0110C6: 0x2BBDC */
{
    uint16 tgt;
    uint16 base;

    switch (w_FD42 & 0x0140) {
    case 0x0100:
        tgt = w_E176;
        break;
    case 0x0040:
        tgt = w_E178;
        break;
    case 0x0140:
        tgt = w_E17A;
        break;
    default:
        tgt = w_E174;
        break;
    }

    b_FD62_14 = 0;
    if (tgt > w_E18C) {
        w_E18C += c_48301[0];
        if (tgt < w_E18C)
            w_E18C = tgt;
        else
            b_FD62_14 = 1;
    } else {
        w_E18C -= c_48301[0];
        if (tgt > w_E18C)
            w_E18C = tgt;
        else
            b_FD62_14 = 1;
    }

    base = f_60174(w_E18C, w_E18E);

#if SW_GEN >= 0x0110AB
    if (b_FD12_13) {
        f_60882((uint16)c_489D5, v_C187);
        if (b_FD42_8)
            tgt = f_609D8((uint16)c_49C6E);
        else
            tgt = f_609D8((uint16)c_4AFC6);
        if (tgt != w_E186) {
            if (tgt > w_E186) {
                w_E186 = f_601AE(w_E186, (uint16)c_48301[0] << 3);
                if (tgt < w_E186)
                    w_E186 = tgt;
            } else {
                w_E186 = f_60220(w_E186, (uint16)c_48301[0] << 3);
                if (tgt > w_E186)
                    w_E186 = tgt;
            }
        }
    }
#else
    if (b_FD12_13) {
        if (!b25_FD44_13) {
            f_60882((uint16)c_489D5, v_C187);
            if (!b_FD42_8)
                w_E186 = f_609D8((uint16)c_4AFC6);
            else
                w_E186 = f_609D8((uint16)c_49C6E);
            b25_FD44_13 = 1;
        }
    } else {
        b25_FD44_13 = 0;
    }
#endif

    if (b_FD3C_2 && b_FD02_14 && v_C442 == 0
#if SW_GEN >= 0x0110C6
        && !b_FD96_1
#else
#if SW_GEN < 0x0110AB
        && !b_FD12_13
#endif
#endif
    ) {
        if (!b_FD62_12) {
            b_FD62_12 = 1;
            f_60882((uint16)c_48941, v_C424);
            w_E184 = f_609D8((uint16)c_4AFD6);
            v_CE43 = f_609A4((uint16)c_4ECF0);
        }
        w_E188 += c_48301[2];
        if (w_E188 > w_E184)
            w_E188 = w_E184;
    } else {
        b_FD62_12 = 0;
        w_E188 = f_60220(w_E188, c_48301[1]);
    }

#if SW_GEN >= 0x0110AB
    if (b_FD12_9 && b_FD3C_2 && v_C442 == 0 && !b_FD12_10) {
#else
    if (b_FD12_9 && b_FD3C_2 && v_C442 == 0 && !b25_FD32_5 && !b25_FD38_3 &&
        !b25_FD38_4 && !b_FD02_14 && !b_FD12_10) {
#endif
        if (!b_FD42_8)
            tgt = w_E17C;
        else
            tgt = w_E17E;
        if (tgt > w_E180) {
            w_E180 += c_48301[0];
            if (tgt < w_E180)
                w_E180 = tgt;
        } else {
            w_E180 = f_60220(w_E180, c_48301[0]);
            if (tgt > w_E180)
                w_E180 = tgt;
        }
        b_FD12_11 = 1;
    } else {
        w_E180 = f_60220(w_E180, c_48301[0]);
        b_FD12_10 = b_FD12_11;
    }

#if SW_GEN >= 0x0110AB
    if (w_E186 > w_E188)
        w_E190 = w_E186 >> 3;
    else
        w_E190 = w_E188 >> 3;
    if (w_E190 < w_E180)
        w_E190 = w_E180;
#else
    w_E190 = ((w_E186 + w_E188) >> 3) + w_E180;
#endif
    if (w_E190 != 0) {
        b_FD62_14 = 1;
#if SW_GEN >= 0x0110AB
        base += w_E190;
#else
        base += w25_C290;
#endif
    }

    f_60B40((uint16)c_48F9E, (uint8)(w_E196 >> 8));
    if (b_FD42_8)
        tgt = f_60BEA((uint16)c_4CB82);
    else
        tgt = f_60BEA((uint16)c_4CBDE);

    if (tgt > base) {
        if (!b_FD42_8 || (b_FD42_8 && !b_FD3C_2 && v_C442 > 0)) {
            w_E182 += c_48301[0];
            tgt -= base;
            if (tgt < w_E182)
                w_E182 = tgt;
        }
    } else {
        w_E182 = f_60220(w_E182, c_48301[0]);
    }

    if (w_E182 != 0) {
        base += w_E182;
        b_FD62_14 = 1;
    }

    w_E16C = base >> 2;
    if (b_FD78_4)
        w_E16C = w_E16E;
    else if (b_FD14_12 && c_486F8 > w_E16C)
        w_E16C = c_486F8;
}

extern void f_11F1C(void);                                  /* 0110C6: 0x11F1C */
extern sint16 f_11A40(sint16 a, uint16 b, uint16 c);        /* 0110C6: 0x11A40 */
extern sint16 f_601BC(uint16 a, sint16 b);                  /* 0110C6: 0x601BC */
extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern sint16 f_601E8(sint16 a, sint16 b);                  /* 0110C6: 0x601E8 */
extern sint16 f_60270(sint16 a, uint16 b);                  /* 0110C6: 0x60270 */
extern sint16 f_6037A(sint16 a, uint16 b);                  /* 0110C6: 0x6037A */
extern uint16 f_603DE(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x603DE */
extern sint16 f_604FE(sint16 a, uint16 b);                  /* 0110C6: 0x604FE */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern void f_6095A(uint16 tab, uint16 x);                  /* 0110C6: 0x6095A */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 f_60AA4(uint16 map);                          /* 0110C6: 0x60AA4 */

extern bit b_FD64_0, b_FD64_1, b_FD64_2;
extern bit b_FD72_7, b_FD72_15;

extern uint8 v_CE68, v_CE69, v_CE6C, v_CE6D, v_CE74;
extern uint16 w_E0A4, w_E0A6, w_E1A6, w_E1A8;
extern sint16 w_E1B4, w_E1B6, w_E1BA;
extern uint16 w_F968, w_F96A, w_FA5C, w_FAB0;

extern const uint8 c_48196, c_4835D, c_48427, c_48429, c_4842C, c_4842D;
extern const sint8 c_4883C;
extern const sint16 c_4812A, c_4812C, c_48808;
extern const uint16 c_486C2, c_48708, c_48802;
extern const uint8 c_48C2F[], c_49222[], c_4922E[], c_49384[];
extern const uint16 c_49CC2[], c_4AFF6[], c_4B000[], c_4B008[], c_4CA3A[];

/* Cruise-control / speed-limiter PI torque controller. */
void f_11B72(void) /* 0110C6: 0x11B72 */
{
    uint16 out, tmp;
    sint16 err;
    uint8 init;

    f_11F1C();
    if (v_CE69 == 0 || b_FD64_0 || b_FD64_2) {
        w_E1B4 = 0;
        w_E1B6 = 0;
        v_CE68 = 0;
        w_E0A4 = 0;
    } else {
        f_60916((uint16)c_49384, w_FA5C);
        w_E0A6 = f_609D8((uint16)c_4B000);
        if (w_E0A6 >= c_486C2)
            w_E0A6 = f_60220(c_486C2, 1);
        err = f_601CC(w_E1A6, w_FA5C);
        if (f_60000(err) < c_48802) {
            w_E1B4 = mulfrac_s16(err, (uint16)c_48429 << 8);
        } else {
            tmp = f_60220(c_48802, mulfrac_u16(c_48802, (uint16)c_48429 << 8));
            if (err > 0)
                w_E1B4 = f_60270(err, tmp);
            else
                w_E1B4 = f_601BC(tmp, err);
        }
        f_60916((uint16)c_49222, w_E1A6);
        f_6095A((uint16)c_4922E, w_E1B4 + 0x8000);
        init = 0;
        if (v_CE68 == 2) {
            if (v_CE69 == 1) {
                v_CE68 = 1;
            } else {
                err = add_s16_sat(f_6037A(w_E1B6, f_609D8((uint16)c_4CA3A)), w_E1B4 >> 5);
                err = f_601BC(c_48427, err);
                if ((v_CE6D == 1 && w_E0A4 < w_E0A6 && ((uint16)c_48196 << 8) < w_E0A4) ||
                    (v_CE6D == 5 && err >= 0))
                    w_E1B6 = add_s16_sat(w_E1B4 >> 4, w_E1B6);
            }
        } else if (v_CE6D != 0) {
            v_CE68 = 2;
            if (c_48808 < w_E1BA) {
                tmp = 0;
            } else {
                if (b_FD64_1)
                    tmp = (uint16)c_4842D << 8;
                else
                    tmp = (uint16)c_4842C << 8;
                if (w_E1BA > 0)
                    tmp = f_60220(tmp, muldiv_u16_sat(tmp, w_E1BA, c_48808));
            }
#if SW_GEN >= 0x0110AB
            w_F96A = f_609D8((uint16)c_4CA3A);
            w_F968 = f_60AA4((uint16)c_49CC2);
            tmp = muldiv_u16_sat(mulfrac_u16(w_FAB0, tmp), w_F96A, w_F968);
#else
            tmp = muldiv_u16_sat(mulfrac_u16(w_FAB0, tmp), f_609D8((uint16)c_4CA3A), f_60AA4((uint16)c_49CC2));
#endif
            if (tmp > 0x7FFF)
                w_E1B6 = 0x7FFF;
            else
                w_E1B6 = (sint16)tmp;
            init = 1;
        } else {
            w_E1B6 = 0;
        }
        if (v_CE68 == 2) {
            tmp = f_60AA4((uint16)c_49CC2);
            err = f_11A40(w_E1B4, tmp, 0x0020);
            err = add_s16_sat(err, f_603DE(tmp, w_E1B6, f_609D8((uint16)c_4CA3A)));
            if (err > 0)
                out = (uint16)err << 1;
            else
                out = 0;
#if SW_GEN >= 0x0110AB
            if (init != 0) {
                if (c_4883C > w_E1BA) {
                    tmp = f_609D8((uint16)c_4B008);
                    if (out < tmp) {
                        out = tmp;
                        w_E1B6 = f_601E8(f_603DE(w_F96A, tmp >> 1, w_F968), f_604FE(w_E1B4, w_F96A) >> 5);
                    }
                }
            } else if (out > w_E0A4) {
#else
            if (init == 0) {
                if (out > w_E0A4) {
#endif
                tmp = f_601AE(w_E0A4, c_48708);
                if (tmp < out)
                    out = tmp;
            } else {
                tmp = f_60220(w_E0A4, c_48708);
                if (tmp > out)
                    out = tmp;
            }
#if SW_GEN < 0x0110AB
            }
#endif
            if (out >= w_E0A6) {
                w_E0A4 = w_E0A6;
            } else if (out < ((uint16)c_48196 << 8) &&
                       (v_CE6D == 1 || (v_CE6D == 2 && w_E1A8 <= w_E1A6))) {
                if (((uint16)c_48196 << 8) < w_E0A4)
                    w_E0A4 = (uint16)c_48196 << 8;
                if (v_CE6D == 1) {
                    if (w_E1B4 < c_4812C && v_CE74 >= c_4835D)
                        w_E0A4 = 0;
                    else if (w_E1B4 > c_4812A)
                        w_E0A4 = (uint16)c_48196 << 8;
                }
            } else {
                w_E0A4 = out;
            }
        } else if (v_CE68 == 1) {
            if (w_E0A4 > w_FAB2) {
                f_60882((uint16)c_48C2F, v_C42E);
                w_E0A4 = f_60220(w_E0A4, f_609D8((uint16)c_4AFF6));
            } else {
                w_E0A4 = 0;
                v_CE68 = 0;
            }
        } else {
            w_E0A4 = 0;
            w_E1B4 = 0;
            w_E1B6 = 0;
        }
    }
    b_FD72_7 = !b_FD72_15;
    v_CE6C = 9;
}

extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD42_12, b_FD56_15;
extern bit b_FD60_1, b_FD60_2, b_FD60_3, b_FD60_4, b_FD60_5, b_FD60_6, b_FD60_7, b_FD60_8;
extern bit b_FD60_10, b_FD60_13, b_FD60_14, b_FD62_8;
extern bit b_FD8A_14, b_FD8A_15, b_FD8C_0;
extern uint8 v_C42E, v_C442, v_CE4E, v_CE51, v_FAB1;
extern volatile uint8 v_E0B7;
extern sint8 v_C42F, v_C430;
#if SW_GEN >= 0x0110AB
extern uint8 v_C433;
#define ISA_N_MAX_INF v_C433
#else
extern uint8 v_F9D1[2];
#define ISA_N_MAX_INF (v_F9D1[1])
#endif
extern uint16 w_FA22, w_E172, w_F976, w_F978, w_F97A, w_E198, w_E170, w_E0B2;
extern sint16 w_s16_CE58;               /* 0110C6: 0xCE58 */
extern sint16 w_s16_CE5E;               /* 0110C6: 0xCE5E */
extern sint16 w_s16_CE60;               /* 0110C6: 0xCE60 */
extern sint16 w_s16_E144;               /* 0110C6: 0xE144 */
extern sint16 w_s16_E146;               /* 0110C6: 0xE146 */
extern sint16 w_s16_E14E;               /* 0110C6: 0xE14E */
extern sint16 w_s16_E150;               /* 0110C6: 0xE150 */
extern sint16 w_s16_E154;               /* 0110C6: 0xE154 */
extern sint16 w_s16_E156;               /* 0110C6: 0xE156 */
extern sint16 w_s16_E158;               /* 0110C6: 0xE158 */
extern sint16 w_s16_E162;               /* 0110C6: 0xE162 */
extern const uint8 c_48196, c_4838A, c_48443;
extern const sint8 c_s8_4884B;          /* 0110C6: 0x4884B */
extern const sint8 c_s8_4884C;          /* 0110C6: 0x4884C */
extern const uint16 c_486EC, c_48758, c_48760, c_4876A;
extern const sint16 c_s16_48106;        /* 0110C6: 0x48106 */
extern const sint16 c_s16_48108;        /* 0110C6: 0x48108 */
extern const sint16 c_s16_4810A;        /* 0110C6: 0x4810A */
extern const sint16 c_s16_4810C;        /* 0110C6: 0x4810C */
extern const sint16 c_s16_4810E;        /* 0110C6: 0x4810E */
extern const sint16 c_s16_48110;        /* 0110C6: 0x48110 */
extern const sint16 c_s16_48112;        /* 0110C6: 0x48112 */
extern const sint16 c_s16_48114;        /* 0110C6: 0x48114 */
extern const sint16 c_s16_48116;        /* 0110C6: 0x48116 */
extern const sint16 c_s16_48118;        /* 0110C6: 0x48118 */
extern const sint16 c_s16_487BC;        /* 0110C6: 0x487BC */
extern const uint8 c_48CFE[], c_4946E[], c_4948A[], c_4BA96[], c_4BAB6[], c_4DE53[], c_4DE6B[];
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint8 f_609A4(uint16 curve);                         /* 0110C6: 0x609A4 */
extern uint16 f_609D8(uint16 curve);                        /* 0110C6: 0x609D8 */
extern uint16 f_60000(sint16 x);                            /* 0110C6: 0x60000 */
extern sint16 f_60148(sint16 a, sint16 b);                  /* 0110C6: 0x60148 */
extern sint16 f_601BC(sint16 a, sint16 b);                  /* 0110C6: 0x601BC */
extern sint16 f_604AE(sint16 a, uint16 b);                  /* 0110C6: 0x604AE */
extern void f_2BED6(sint16 v, sint16 lo, sint16 hi);        /* 0110C6: 0x2BED6 */

/* Idle air valve PID controller update (counterpart of MS43 isa_idle_pid_update). */
void f_2B690(void) /* 0110C6: 0x2B690 */
{
    sint16 t, s;

    if (b_FD3C_2) {
        if (b_FD60_8) {
            if (!b_FD60_1) {
                if (w_s16_CE60 < 0 || v_C42F > 0) {
                    if (w_s16_CE60 < 0) {
                        if (!b_FD62_8) {
                            if (v_C42F < 0 && v_C430 < 0) {
                                b_FD62_8 = 1;
                                w_E172 = w_FA22;
                            }
                        } else if (w_E172 + c_486EC < w_FA22) {
                            b_FD60_1 = 1;
                            w_F976 = 0;
                            b_FD62_8 = 0;
                        } else if (w_FA22 < w_E172)
                            w_E172 = w_FA22;
                    }
                } else {
                    b_FD60_1 = 1;
                    w_F976 = 0;
                }
            }
            if (!b_FD60_1 && w_s16_CE58 < 0)
                b_FD56_15 = 1;
            else
                b_FD56_15 = 0;
        } else if (!b_FD60_1) {
            if (w_s16_CE60 > 0) {
                b_FD60_1 = 1;
                w_F976 = 0;
            } else if (b_FD60_7) {
                w_E172 = w_FA22;
                w_F976 = c_4876A;
            }
        }
        if (b_FD60_7) {
            b_FD60_7 = 0;
            b_FD60_14 = 1;
            w_s16_E150 = w_s16_E144;
            w_E198 = c_48443;
            w_s16_E146 = 0;
        }
    } else {
        if (!b_FD60_2)
            b_FD60_3 = 0;
        if (b_FD3C_1 || b_FD3C_0) {
            w_s16_E158 = w_s16_E162;
            w_s16_E154 = 0;
            w_s16_E156 = 0;
            w_s16_E14E = w_s16_E158;
            w_F978 = 0;
            b_FD56_15 = 0;
            b_FD60_1 = 0;
            w_F976 = 0;
            b_FD60_7 = 0;
            b_FD60_13 = 0;
        }
    }
    if (v_FAB1 >= c_48196 || w_s16_CE58 > 0) {
        b_FD60_2 = 0;
        w_F978 = 0;
    } else if (
#if SW_GEN >= 0x0110AB
        (v_C42E < ISA_N_MAX_INF || w_FA22 < w_E170)
#else
        v_C42E < ISA_N_MAX_INF
#endif
        && c_s8_4884B > v_C42F && !b_FD60_3) {
        b_FD60_2 = 1;
        b_FD60_3 = 1;
        w_F978 = c_48760;
    }
    if (b_FD60_2) {
        f_60882((uint16)c_48CFE, (uint8)(v_C42F + 0x80));
        s = ((uint16)f_609A4((uint16)c_4DE53) << 8) + 0x8000;
    } else
        s = 0;
    if (s < w_s16_E156) {
        t = w_s16_E156 - (c_4838A << (v_CE51 + 4));
        if (t >= s && t < w_s16_E156)
            w_s16_E156 = t;
        else
            w_s16_E156 = s;
    } else
        w_s16_E156 = s;
    s = w_s16_E158;
    if (v_C42E < ISA_N_MAX_INF && v_E0B7 < c_48196) {
        if (!b_FD60_4 && c_s8_4884C > v_C42F) {
            w_s16_E158 = f_601BC(c_s16_487BC, w_s16_E158);
            b_FD60_4 = 1;
        }
    } else
        b_FD60_4 = 0;
    if (b_FD60_10) {
        if (b_FD3C_2) {
            if (b_FD60_1) {
                f_60916((uint16)c_4946E, w_s16_CE60 + 0x8000);
                if (f_60000(w_s16_CE58) >= f_60000(w_s16_CE5E))
                    w_s16_E158 = f_60148(f_609D8((uint16)c_4BA96) + 0x8000, w_s16_E158);
                else
                    w_s16_E158 = f_60148(f_609D8((uint16)c_4BAB6) + 0x8000, w_s16_E158);
            }
            if (v_C442) {
                if (!b_FD60_14) {
                    if (!b_FD60_6 && !b_FD60_5) {
                        b_FD60_6 = 1;
                        w_F97A = c_48758;
                    }
                } else
                    b_FD60_5 = 1;
            } else
                b_FD60_5 = 0;
            if (!b_FD60_5)
                f_2BED6(w_s16_E158, c_s16_48110, c_s16_4810A);
            else if (!b_FD42_12)
                f_2BED6(w_s16_E158, c_s16_48116, c_s16_48112);
            else
                f_2BED6(w_s16_E158, c_s16_48118, c_s16_48114);
        } else if (!b_FD60_4) {
            if (!b_FD42_12)
                f_2BED6(w_s16_E14E, c_s16_4810C, c_s16_48106);
            else
                f_2BED6(w_s16_E14E, c_s16_4810E, c_s16_48108);
        }
        if (s > w_s16_E158 && w_E0B2 == 0)
            w_s16_E158 = s;
        b_FD60_14 = 0;
    }
    if (b_FD60_1) {
        f_60916((uint16)c_4948A, w_s16_CE60 + 0x8000);
        w_s16_E154 = ((uint16)f_609A4((uint16)c_4DE6B) << 8) + 0x8000;
    }
    if (!b_FD8A_14 && !b_FD8A_15 && !b_FD8C_0) {
        w_s16_E144 = f_604AE(f_60148(w_s16_E154, f_60148(w_s16_E158, w_s16_E156)), (uint16)v_CE4E << 8);
        w_s16_E144 = f_60148(w_s16_E144, w_s16_E144);
    } else {
        w_s16_E158 = 0;
        w_s16_E154 = 0;
        w_s16_E156 = 0;
        w_s16_E144 = 0;
        b_FD60_2 = 0;
        b_FD60_3 = 0;
        b_FD60_4 = 0;
        w_F978 = 0;
    }
}
