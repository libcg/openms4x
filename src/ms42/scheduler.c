/* scheduler.c - MS42 combined lambda adaptation sum update. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern uint8 tco;                       /* 0110C6: 0xC424 */
extern const uint8 c_tco_ti_ad_min;     /* 0110C6: 0x483DB */

extern uint16 sum_lam_ti_1;             /* 0110C6: 0xE208 */
extern uint16 sum_lam_ti_2;             /* 0110C6: 0xE224 */
extern uint16 bank0_ti_ad_add_mmv_pr;   /* 0110C6: 0xE34E */
extern uint16 bank0_ti_ad_fac_mmv;      /* 0110C6: 0xE350 */
extern uint16 bank0_m_16;               /* 0110C6: 0xE358 */
extern uint8 bank0_ti_ad_fac_fac;       /* 0110C6: 0xE3FA */
extern uint8 bank0_ti_ad_add_fac;       /* 0110C6: 0xE3FB */
extern uint16 bank1_ti_ad_add_mmv_pr;   /* 0110C6: 0xE438 */
extern uint16 bank1_ti_ad_fac_mmv;      /* 0110C6: 0xE43A */
extern uint16 bank1_m_16;               /* 0110C6: 0xE442 */
extern uint8 bank1_ti_ad_fac_fac;       /* 0110C6: 0xE4E4 */
extern uint8 bank1_ti_ad_add_fac;       /* 0110C6: 0xE4E5 */

/* Update Bank 1 and Bank 2 combined lambda adaptation sums (coolant-scaled when cold). */
void lam_b0_adapt_sum_update(void) /* 0110C6: 0x317A8 */
{
    if (tco >= c_tco_ti_ad_min) {
        sum_lam_ti_1 = add_s16_sat(bank0_ti_ad_add_mmv_pr, add_s16_sat(bank0_m_16 + 0x8000, bank0_ti_ad_fac_mmv + 0x8000)) + 0x8000;
        sum_lam_ti_2 = add_s16_sat(bank1_ti_ad_add_mmv_pr, add_s16_sat(bank1_m_16 + 0x8000, bank1_ti_ad_fac_mmv + 0x8000)) + 0x8000;
    } else {
        sum_lam_ti_1 = add_s16_sat(mulfrac_s16(bank0_ti_ad_add_mmv_pr, bank0_ti_ad_add_fac << 8),
                              add_s16_sat(bank0_m_16 + 0x8000,
                                          mulfrac_s16(bank0_ti_ad_fac_mmv + 0x8000, bank0_ti_ad_fac_fac << 8))) + 0x8000;
        sum_lam_ti_2 = add_s16_sat(mulfrac_s16(bank1_ti_ad_add_mmv_pr, bank1_ti_ad_add_fac << 8),
                              add_s16_sat(bank1_m_16 + 0x8000,
                                          mulfrac_s16(bank1_ti_ad_fac_mmv + 0x8000, bank1_ti_ad_fac_fac << 8))) + 0x8000;
    }
}

extern uint8 v_CE79;                    /* 0110C6: 0xCE79 */
extern const uint8 c_t_cru_asr_off;     /* 0110C6: 0x48337 */
extern const uint8 c_t_cru_esp_off;     /* 0110C6: 0x48338 */
extern const uint8 c_t_cru_esp_brake_off; /* 0110C6: 0x48339 */
extern bit b_FD14_1;
extern bit b_FD14_2;
extern bit b_FD14_9;

/* Debounce cruise-control shutoff requests from ASR/ESP intervention flags. */
void sched_task_flag_debounce(void) /* 0110C6: 0x119AA */
{
    b_FD14_9 = 0;
    if (b_FD14_0) {
        if (v_CE79 < 0xFF)
            v_CE79++;
        if (b_FD14_2) {
            if (b_FD14_1) {
                if (v_CE79 > c_t_cru_esp_off)
                    b_FD14_9 = 1;
                return;
            }
            if (v_CE79 > c_t_cru_asr_off)
                b_FD14_9 = 1;
            return;
        }
        if (b_FD14_1) {
            if (v_CE79 > c_t_cru_esp_brake_off)
                b_FD14_9 = 1;
            return;
        }
        v_CE79 = 0;
        return;
    }
    v_CE79 = 0;
}

extern void f_26596(void);              /* 0110C6: 0x26596 */
extern void f_267EE(void);              /* 0110C6: 0x267EE */
extern void f_1D7EC(void);              /* 0110C6: 0x1D7EC */
extern void f_1F33A(void);              /* 0110C6: 0x1F33A */
extern void f_29014(void);              /* 0110C6: 0x29014 */
extern void f_12D3A(void);              /* 0110C6: 0x12D3A */
extern uint8 v_C619;
extern bit b_FD3C_2;

/* Periodic task group: run scheduled steps and count down v_C619. */
void f_3E410(void) /* 0110C6: 0x3E410 */
{
    f_26596();
    f_267EE();
    if (v_C619 > 0)
        v_C619--;
    f_1D7EC();
    if (b_FD3C_2)
        f_1F33A();
#if SW_GEN >= 0x0110AB
    f_29014();
#endif
    f_12D3A();
}

#if SW_GEN >= 0x0110AB
extern uint8 v_E5BE, v_C422, v_C424, v_C42E, v_E53C, v_C30A, v_C309, v_C30B, v_C2E1;
extern uint8 v_C342;
extern uint8 v_D1A0, v_D197, v_D196, v_D19F, v_D30E, v_D305, v_D304, v_D30D, v_FA0F;
extern uint16 w_FC34, w_FBE0, w_FBE2, w_FBE4, w_FBE6;
extern const uint8 c_483C8, c_483BC, c_482D4, c_483C7, c_483BB, c_4818B, c_48375, c_48372;
extern const uint8 c_48C87[], c_48CC6[], c_48CCA[], c_48CD1[], c_488C8[];
extern const uint8 c_4DFF5[], c_4CF00[], c_4DE18[], c_4DE1B[], c_4DEBF[];
extern const uint16 c_4B3D6[], c_4B3E6[];
extern uint8 fp_D1A3[], fp_D311[];
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD02_10, b_FD84_2, b_FD2C_0;
extern bit b_FD14_14, b_FD14_15, b_FD68_2, b_FD6A_2, b_FD2E_12, b_FD2E_13, b_FD7A_0, b_FD7A_1;
extern bit b_FD84_0, b_FD94_6, b_FD06_12, b_FDA2_15, b_FDB6_7, b_FDB4_7, b_FD1C_14;
extern bit P6_FFCC_6, P6_FFCC_7;
extern volatile uint16 pw0_FE30, pw1_FE32;
extern void f_60882(uint16 tab, uint8 x);
extern void f_608CA(uint16 tab, uint8 y);
extern uint8 f_609A4(uint16 curve);
extern uint16 f_609D8(uint16 curve);
extern uint8 f_60A0C(uint16 map);
extern uint16 f_60174(uint16 a, uint16 b);
extern uint8 f_60188(uint8 a, sint8 b);
extern uint8 mul_hi_shr7_u8(uint8 a, uint8 b);
extern void f_1FE26(void);
extern void f_3CFEA(void);
extern void f_36262(void);
extern void f_17BEC(void);
extern void f_126FC(void);
extern void f_7239E(void);

/* Periodic scheduler step: fuel trims, PWM outputs and port toggles. */
void f_1F6CA(void) /* 0110C6: 0x1F6CA */
{
    f_60882((uint16)c_48C87, v_C422);
    w_FC34 = (uint16)f_609A4((uint16)c_4DFF5) << 3;
    w_FBE0 = f_60174(f_609D8((uint16)c_4B3D6), (sint16)(sint8)v_E5BE << 4);
#if SW_GEN >= 0x0110C6
    if (b_FD3C_0 || b_FD3C_1) {
        if (!b_FD02_10 && !b_FD84_2 && v_C424 >= c_483C8 && v_C424 <= c_483BC) {
            b_FD2C_0 = 1;
            f_60882((uint16)c_48C87, v_C422);
            w_FBE6 = f_609D8((uint16)c_4B3E6);
            w_FBE4 = c_4818B;
            f_60882((uint16)c_488C8, v_C424);
            v_E53C = f_609A4((uint16)c_4CF00);
        } else
        {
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
        } else
        {
            b_FD2C_0 = 0;
            v_E53C = 0;
            w_FBE6 = 0;
            w_FBE4 = 0;
        }
    } else
    {
        b_FD2C_0 = 0;
        v_E53C = 0;
        w_FBE6 = 0;
        w_FBE4 = 0;
    }
#else
    if (v_C424 < c_483BC && !b_FD02_10 &&
        (b_FD3C_1 || b_FD3C_0 || (b_FD3C_2 && v_C42E < c_482D4)) && !b_FD84_2) {
        w_FBE4 = c_4818B;
        w_FBE6 = f_609D8((uint16)c_4B3E6);
        b_FD2C_0 = 1;
    } else {
        b_FD2C_0 = 0;
    }
#endif
    if (b_FD02_10)
        w_FBE2 = 0x8000;
    else
        w_FBE2 = 0xA000;
    f_60882((uint16)c_48CC6, v_C422);
    v_C30A = f_609A4((uint16)c_4DE18);
    if (v_C309 == 2) {
        f_60882((uint16)c_48CCA, v_C30B);
        f_608CA((uint16)c_48CD1, v_C422);
        if ((b_FD14_14 || b_FD68_2 || b_FD2E_12) && !b_FD7A_0) {
            v_D197 = f_60188(f_60188(f_60A0C((uint16)c_4DE1B), (sint8)(uint8)v_D1A0),
                             (sint8)(uint8)(fp_D1A3[v_FA0F] - 0x80));
            pw0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3) >> 16);
        }
        if ((b_FD14_15 || b_FD6A_2 || b_FD2E_13) && !b_FD7A_1) {
            v_D305 = f_60188(f_60188(f_60A0C((uint16)c_4DE1B), (sint8)(uint8)v_D30E),
                             (sint8)(uint8)(fp_D311[v_FA0F] - 0x80));
            pw1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3) >> 16);
        }
    } else {
        v_D196 = c_48375;
        if (!b_FD7A_0)
            v_D197 = mul_hi_shr7_u8(v_D196, v_C30A);
        else
            v_D197 = v_D19F;
        pw0_FE30 = (uint16)(((uint32)((uint16)v_D197 << 8) * 0x04E3) >> 16);
        v_D304 = c_48372;
        if (!b_FD7A_1)
            v_D305 = mul_hi_shr7_u8(v_D304, v_C30A);
        else
            v_D305 = v_D30D;
        pw1_FE32 = (uint16)(((uint32)((uint16)v_D305 << 8) * 0x04E3) >> 16);
    }
    f_60882((uint16)c_48C87, v_C422);
    v_C2E1 = f_609A4((uint16)c_4DEBF);
    f_1FE26();
    f_3CFEA();
    f_36262();
    if (b_FD84_0 || b_FD94_6)
        b_FD06_12 = 1;
    else
        b_FD06_12 = 0;
    f_17BEC();
    if (b_FDA2_15) {
        if (v_C342 != 0) {
            if ((v_C342 = v_C342 - 1) == 0)
                P6_FFCC_7 = 1;
        } else {
            v_C342 = 0x13;
            P6_FFCC_7 = 0;
        }
    }
    f_126FC();
#if SW_GEN >= 0x0110C6
    if (!P6_FFCC_6) {
        if (b_FDB6_7 || b_FDB4_7) {
            b_FDB6_7 = 0;
            b_FDB4_7 = 0;
            P6_FFCC_6 = 1;
        }
    } else
        P6_FFCC_6 = 0;
    if (b_FD1C_14 ^= 1)
        f_7239E();
#endif
}
#endif

extern uint16 w_F974, w_E186, w_E1BE, w_E1D0, w_E1D2, w_FA48;
extern uint8 v_C442, v_E192, v_C372, v_C373, v_C374, v_C375, v_F917;
extern const uint8 c_48371, c_483FB;
extern const uint16 c_4861A, c_4861C;
extern const uint16 c_49778[];
extern const uint8 c_4F475[];
extern bit b_FD26_0, b_FD12_15, b_FD12_13, b_FD42_0, b_FD02_14, b_FD1C_7, b_FD04_1, b_FD3C_5;
extern uint16 f_60220(uint16 a, uint16 b);
extern void f_60B90(uint16 tab, uint16 x);
extern uint8 f_60BDE(uint16 a);
extern uint16 add_u16_sat(uint16 a, uint16 b);
extern void f_1FC3A(void);
extern void f_3F852(void);
extern void f_36A58(void);
extern void f_3D340(void);
extern void f_1D5B0(void);
extern void f_3C7E0(void);
extern void f_17D14(void);
extern void f_3F770(void);
extern void sens_maf_accum_step(void);
extern void f_28A94(void);
extern void f_11000(void);
extern void fmon_brake_sw_plaus_diag(void);
extern void sched_task_flag_debounce(void);
extern void f_15084(void);

/* Periodic scheduler step: timers, operating state copies and task calls. */
void f_1F9C2(void) /* 0110C6: 0x1F9C2 */
{
    if (b_FD26_0 && w_F974 < 0xFFFF) {
        w_F974++;
        if (c_48371 <= w_F974)
            b_FD12_15 = 1;
    }
#if SW_GEN >= 0x0110C6
    if (v_C442 > c_483FB)
        b_FD12_13 = 0;
#endif
    if (!b_FD12_13 && w_E186 > 0)
        w_E186 = f_60220(w_E186, v_E192);
    f_1FC3A();
    if (b_FD42_0) {
        if (v_C372 > 6)
            v_C373 = 1;
        else
            v_C373 = v_C372;
        v_C374 = v_C373;
    } else {
        f_60B90((uint16)c_49778, w_E1BE);
        v_C373 = f_60BDE((uint16)c_4F475);
        if (!b_FD02_14)
            v_C374 = v_C373;
    }
    if (!b_FD1C_7)
        v_C375 = v_C373;
    f_3F852();
    f_36A58();
    f_3D340();
    if (b_FD04_1)
        f_1D5B0();
    f_3C7E0();
    f_17D14();
    f_3F770();
    sens_maf_accum_step();
    if (v_F917 != 0)
        f_28A94();
    f_11000();
    fmon_brake_sw_plaus_diag();
    sched_task_flag_debounce();
    if (!b_FD3C_5) {
        w_E1D2 = add_u16_sat(w_E1D2, w_FA48 >> 2);
        if (w_E1D2 > c_4861A)
            w_E1D2 = c_4861A;
    } else {
        w_E1D0 = add_u16_sat(w_E1D0, w_FA48 >> 2);
        if (w_E1D0 > c_4861C)
            w_E1D0 = c_4861C;
    }
#if SW_GEN >= 0x0110C6
    f_15084();
#endif
}

extern uint16 w_FA22, w_FA5C, w_E1BE;
extern uint8 v_C372, v_C43A, v_C43C, v_C43D, v_C43E, v_C43F, v_C440;
extern uint8 v_C18E, v_C18F, v_C190, v_FA5B;
extern const uint8 c_482E9, c_482EC, c_482EE, c_482F0, c_482F2;
extern const uint16 c_49786[], c_4978E[];
extern const uint8 c_4F689[], c_4F698[], c_4F69B[], c_4F69E[];
extern bit b_FD42_0, b_FD84_4, b_FD08_4, b_FD5E_7, b_FD06_15;
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c);
extern void f_60B90(uint16 tab, uint16 x);
extern uint8 f_60BDE(uint16 a);
extern uint8 sub_u8_sat(uint8 a, uint8 b);

/* Operating state load value and state threshold selection. */
void f_1FC3A(void) /* 0110C6: 0x1FC3A */
{
    uint16 v;

    v = muldiv_u16_sat(w_FA22, 0x40, w_FA5C);
    if (v > 0x1FE0)
        w_E1BE = 0x1FE0;
    else
        w_E1BE = v;
    if (b_FD42_0) {
#if SW_GEN >= 0x0110AB
        if (v_C372 == 7) {
            v_C43D = c_482E9;
            v_C43C = v_C43D;
        } else {
#endif
            f_60B90((uint16)c_49786, w_E1BE);
            v_C43C = f_60BDE((uint16)c_4F689);
            v_C43D = f_60BDE((uint16)c_4F698);
#if SW_GEN >= 0x0110AB
        }
#endif
    } else {
        f_60B90((uint16)c_4978E, w_E1BE);
        v_C43C = f_60BDE((uint16)c_4F69E);
        v_C43D = f_60BDE((uint16)c_4F69B);
    }
#if SW_GEN >= 0x0110AB
#if SW_GEN >= 0x0110C6
    if (b_FD84_4 && b_FD08_4 && v_C43C > c_482EC)
#else
    if (b_FD06_15 && v_C43C > c_482EC)
#endif
        v_C43C = c_482EC;
#endif
    if (b_FD5E_7 && v_C43C < v_FA5B)
        b_FD5E_7 = 0;
    if (!b_FD5E_7) {
        v_C43A = v_C43C;
        v_C43F = c_482EE;
        v_C190 = c_482F2;
        v_C440 = sub_u8_sat(v_C43A, c_482F0);
        v_C43E = v_C43D;
        v_C18F = v_C18E;
    }
}

extern uint8 v_C338, v_E56D, v_C1FC, v_E401, v_E4EB;
extern volatile uint8 v_E277;
extern uint16 w_FC3A, w_FA48;
extern volatile uint16 w_E276;
extern uint8 c_4825D, c_4825E, c_48260, c_48261;
extern uint16 c_4862C, c_4862E, c_487DA;
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
extern uint16 c_48784;
extern bit b_FD0E_4;
#endif
extern uint8 c_494EA[], c_4DEEB[], c_4CB86[], c_4CBA6[];
extern bit b_FD6C_4, b_FD6C_5, b_FD3C_2, b_FD4A_6, b_FD0E_5;
extern void f_60916(uint16 tab, uint16 x);
extern uint8 f_609A4(uint16 curve);
extern void f_60B90(uint16 tab, uint16 x);
extern uint16 f_60BEA(uint16 curve);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern uint8 f_601F8(uint8 a, uint8 b);
extern uint8 f_6019E(uint8 a, uint8 b);

void f_14DB8(void) /* 0110C6: 0x14DB8 */
{
    uint16 step;

#if SW_GEN >= 0x0110C6
    if (v_C338 <= 2)
        return;
#endif
    if ((v_E56D & 0x3F) != 0 || (w_FC3A & 0x1FFF) != 0) {
        v_C1FC = c_4825D;
    } else {
        f_60916((uint16)c_494EA, w_FA48);
        v_C1FC = f_609A4((uint16)c_4DEEB);
    }
    if (v_C1FC < v_E277) {
        f_60B90((uint16)c_494EA, w_FA48);
        step = f_60BEA((uint16)c_4CB86);
    } else {
        if (b_FD6C_5 || (b_FD6C_4 && b_FD3C_2))
            step = c_4862C;
        else if (b_FD4A_6)
            step = c_4862E;
        else
            step = 0;
        f_60B90((uint16)c_494EA, w_FA48);
        step = f_601AE(step, f_60BEA((uint16)c_4CBA6));
    }
    w_E276 = f_6075C(w_E276, (uint16)v_C1FC << 8, step);
    if (w_E276 > c_487DA)
        b_FD0E_5 = 1;
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
    if (w_E276 > c_48784)
        b_FD0E_4 = 1;
#endif
    if ((v_E401 & 0x10) != 0) {
        if (v_E277 > c_48261 && v_E277 < c_48260) {
            v_E401 &= 0xEF;
            v_E4EB &= 0xEF;
        }
    } else if (f_601F8(c_48261, c_4825E) > v_E277 || f_6019E(c_48260, c_4825E) < v_E277) {
        v_E401 |= 0x10;
        v_E4EB |= 0x10;
    }
}

/* Output control with a delay counter and a repeat counter. */
extern bit b_FD02_10, b_FD3C_0, b_FD3C_1, b_FDA8_13, b_FD7E_15, b_FD1C_6, b_FDA2_15, b_FD76_8, P6_FFCC_7;
extern uint16 w_F9F8;
extern uint8 v_C341, v_C342, v_D34F;
extern const uint8 c_48177, c_48178;
extern const uint16 c_48746;

void f_1F272(void) /* 0110C6: 0x1F272 */
{
    if (!b_FD02_10) {
    if (!b_FD3C_0 && !b_FD3C_1 && b_FDA8_13) {
        if (w_F9F8 == 0) {
            if (b_FD7E_15) {
                if ((b_FD1C_6 && v_C341 < c_48177) || (!b_FD1C_6 && v_C341 < c_48178)) {
                    v_C341++;
                    b_FDA2_15 = 1;
                    if (!b_FD76_8)
                        P6_FFCC_7 = 0;
                    if (v_D34F <= 2)
                        v_D34F = 2;
                    w_F9F8 = c_48746;
                }
            }
            goto clear;
        } else {
            b_FDA2_15 = 1;
            if (!b_FD76_8)
                P6_FFCC_7 = 0;
            if (v_D34F <= 2)
                v_D34F = 2;
        clear:
            b_FD7E_15 = 0;
        }
    } else if (b_FDA8_13) {
        b_FDA2_15 = 1;
        if (!b_FD76_8)
            P6_FFCC_7 = 0;
        if (v_D34F <= 2)
            v_D34F = 2;
    } else {
        b_FDA2_15 = 0;
        if (!b_FD76_8)
            P6_FFCC_7 = 1;
        v_C342 = 0;
    }
    } else {
        b_FDA2_15 = 0;
        if (!b_FD76_8)
            P6_FFCC_7 = 1;
        v_C342 = 0;
        w_F9F8 = 0;
        b_FD7E_15 = 0;
    }
}

extern uint8 v_F736;
extern uint16 w_F9E6;

/* Advance the scheduler phase byte and reload the phase timer. */
void f_1FFA6(void) /* 0110C6: 0x1FFA6 */
{
    if (v_F736 & 1)
        v_F736 = 2;
    else if (v_F736 & 2)
        v_F736 = 4;
    w_F9E6 = 10;
}

extern uint16 w_D332;
extern uint8 v_C34E, v_C34F, v_C350, v_C351, v_C352, v_C353, v_C354, v_C355, v_C356, v_C357, v_C358, v_C359;
extern bit b_FD70_5, b_FD70_6, b_FD70_7, b_FD18_6;
extern bit b_FD72_2, b_FD72_10;
extern bit b_FD98_0, b_FD98_1, b_FD98_2, b_FD98_3, b_FD98_4, b_FD98_5, b_FD98_13, b_FD98_14, b_FD98_15;
extern void f_379F4(uint8 kind);

/* A checked task that reported in lets its miss counter decay; one that did
 * not adds three. Twelve misses record the reset cause and restart. */
#define SCHED_CHECK_OK(cnt) \
    if ((uint8)(cnt) >= 1) \
        (cnt)--; \
    else \
        (cnt) = 0
#define SCHED_CHECK_MISS(cnt) \
    (cnt) += 3
#define SCHED_CHECK_LIMIT(cnt, kind) \
    if (!((cnt) < 0x0C)) { \
        f_379F4(kind); \
        _srst(); \
    }

void f_37434(void) /* 0110C6: 0x37434 */
{
    w_D332--;
    v_C34F--;
    v_C34E--;
    if (b_FD70_5) {
        SCHED_CHECK_MISS(v_C350);
        b_FD18_6 = 0;
    } else if (b_FD70_6) {
        SCHED_CHECK_OK(v_C350);
        b_FD18_6 = 0;
    } else {
        if (b_FD18_6)
            SCHED_CHECK_MISS(v_C350);
        b_FD18_6 = b_FD70_7;
    }
    SCHED_CHECK_LIMIT(v_C350, 1)
    b_FD70_5 = 0;
    b_FD70_7 = 0;
    b_FD70_6 = 0;

    if (b_FD98_0)
        SCHED_CHECK_OK(v_C351);
    else
        SCHED_CHECK_MISS(v_C351);
    SCHED_CHECK_LIMIT(v_C351, 2)
    if (b_FD98_1)
        SCHED_CHECK_OK(v_C352);
    else
        SCHED_CHECK_MISS(v_C352);
    SCHED_CHECK_LIMIT(v_C352, 2)
    b_FD98_0 = 0;
    b_FD98_1 = 0;

    if (v_C34E == 0) {
        v_C34E = 3;
        if (b_FD98_2)
            SCHED_CHECK_OK(v_C353);
        else
            SCHED_CHECK_MISS(v_C353);
        SCHED_CHECK_LIMIT(v_C353, 4)
        if (b_FD98_3)
            SCHED_CHECK_OK(v_C354);
        else
            SCHED_CHECK_MISS(v_C354);
        SCHED_CHECK_LIMIT(v_C354, 4)
        b_FD98_2 = 0;
        b_FD98_3 = 0;
    }
    if (v_C34F == 0) {
        v_C34F = 0x1E;
        if (b_FD98_4)
            SCHED_CHECK_OK(v_C355);
        else
            SCHED_CHECK_MISS(v_C355);
        SCHED_CHECK_LIMIT(v_C355, 8)
        if (b_FD98_5)
            SCHED_CHECK_OK(v_C356);
        else
            SCHED_CHECK_MISS(v_C356);
        SCHED_CHECK_LIMIT(v_C356, 8)
        b_FD98_4 = 0;
        b_FD98_5 = 0;
    }
    if (w_D332 == 0) {
        w_D332 = 0x012C;
        if (b_FD98_13)
            SCHED_CHECK_OK(v_C357);
        else
            SCHED_CHECK_MISS(v_C357);
        SCHED_CHECK_LIMIT(v_C357, 0x10)
        if (b_FD98_14)
            SCHED_CHECK_OK(v_C358);
        else
            SCHED_CHECK_MISS(v_C358);
        SCHED_CHECK_LIMIT(v_C358, 0x10)
        if (b_FD98_15)
            SCHED_CHECK_OK(v_C359);
        else
            SCHED_CHECK_MISS(v_C359);
        SCHED_CHECK_LIMIT(v_C359, 0x10)
        b_FD98_13 = 0;
        b_FD98_14 = 0;
        b_FD98_15 = 0;
    }
    b_FD72_2 = !b_FD72_10;
}

extern bit b_FD14_10, b_FD92_11;
extern const uint8 c_4842F, c_48430, c_481FF;
extern uint16 w_E1B0, w_E1B2;
extern uint8 v_CE68, v_CE6D, v_CE6C, v_CE70, v_CE77;
extern uint16 add_u16_sat(uint16 a, uint16 b);

/* Initialise the scheduler timing words and state bytes. */
void f_11A02(void) /* 0110C6: 0x11A02 */
{
#if SW_GEN >= 0x0110C6
    b_FD14_10 = 0;
#endif
    w_E1B0 = (uint16)c_4842F << 7;
    w_E1B2 = add_u16_sat(w_E1B0, (uint16)c_48430 << 4);
    v_CE68 = 0;
    v_CE6D = 0;
    v_CE6C = 5;
    v_CE70 = 1;
    if (b_FD92_11)
        v_CE77 = c_481FF;
}

extern uint8 v_E35F, v_E361, v_E3FF, v_E400;
extern uint8 v_E449, v_E44B, v_E4E9, v_E4EA;

void f_14ED8(void) /* 0110C6: 0x14ED8 */
{
    v_E3FF = (uint8)(((uint16)(uint8)(v_E35F - v_E361) * 0x00E6U) >> 8) + v_E361;
    v_E4E9 = (uint8)(((uint16)(uint8)(v_E449 - v_E44B) * 0x00E6U) >> 8) + v_E44B;
    v_E400 = (uint8)(((uint16)(uint8)(v_E35F - v_E361) * 25U) >> 8) + v_E361;
    v_E4EA = (uint8)(((uint16)(uint8)(v_E449 - v_E44B) * 25U) >> 8) + v_E44B;
}
