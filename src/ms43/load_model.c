/* Intake manifold pressure / air-mass load model and cam-phase map interpolation (load_model_airmass_calc; 037 f37_3D7EC). */
#include "ms43.h"

extern bit b_FD14_9, b_FD14_10, b_FD2A_12, b_FD2C_9, b_FD2C_11;
extern bit b_FD42_6, b_FD42_7, b_FD42_8, b_FD42_9, b_FD42_10;
extern bit b_FD48_0, b_FD98_0, b_FD98_2;

extern uint8 v_4007F, cyl_idx_cur, v_40189, v_40403, v_40404, v_40405, v_40406, v_40425, v_40432;
extern uint16 v_404C8, v_406AA;
extern uint16 v_40FD6, v_40FDC, v_40FDE, v_40FE0, v_40FE2;
extern sint16 v_40FD8, v_40FDA, v_40FE4;
extern uint16 x_E05A, x_E0E4, cyl_period_ticks[], x_E15E, x_E2F6;
extern volatile uint16 x_E31E, x_E330;
extern uint16 x_E31A, load_airmass_filt, x_E322, x_E324, x_E328, x_E32A, x_E32C, x_E32E;
extern uint16 x_E332, x_E334, x_E338, x_E33A, x_E33E, x_E340, x_E342, x_E344, x_E346, ac_load_delay_tmr;
extern sint16 x_E33C;
extern uint8 x_E31C, x_E31D, x_E31F, x_E33B;
extern uint16 i_FD98;

extern const uint16 c_7072C, c_70734, c_70736, c_70738, c_70782;
extern const uint8 c_70B33, c_70BD5, c_70BD6;

extern void f_50002(uint32 tab, uint16 x);
extern void f_50114(uint32 tab, uint16 x);
extern uint16 f_50168(uint32 tab);
#if SW_VERSION == 430037
extern sint16 f37_504D6(uint32 tab);
#define CURVE_IDX f37_504D6
#else
extern sint16 f_50454(uint32 tab);
#define CURVE_IDX f_50454
#endif
extern void f_50462(uint32 tab, uint16 x);
extern uint8 f_505B2(uint16 tab, uint16 x, uint16 y);
extern uint8 f_506D6(uint16 tab, uint16 x);
extern uint16 f_50888(uint16 tab, uint16 x, uint16 y);
extern sint16 f_50AC8(uint16 tab, uint16 x);
extern uint16 f_50B4A(uint16 tab, uint16 x, uint16 y);
extern uint16 f_50D96(uint16 tab, uint16 x);
extern uint16 f_5114A(uint16 a, sint16 b);
extern uint16 f_51184(uint16 a, uint16 b);
extern uint16 f_511B6(uint16 a, uint16 b, uint16 k);
extern uint16 f_51380(uint16 a, uint16 b, uint16 c);
extern uint8 f_51434(uint16 a, uint16 b);
extern sint16 f_51516(uint16 a, sint16 b, uint16 c);
extern uint16 f_516E8(sint16 a, uint16 b);
extern uint16 f_51900(uint16 a, uint16 b);
extern uint16 f_5191A(uint16 a, uint16 b);
extern sint16 f_51B8E(uint16 a, uint16 b);
extern uint16 f_51BD0(uint16 a, uint16 b);
extern uint16 f_51BFE(uint16 a, uint16 b);

#define T_4C60 VSEL(0x4C60, 0x49FC)
#define T_4C6C VSEL(0x4C6C, 0x4A08)
#define T_4C78 VSEL(0x4C78, 0x4A14)
#define T_4C84 VSEL(0x4C84, 0x4A20)
#define T_4C90 VSEL(0x4C90, 0x4A2C)
#define T_4C9C VSEL(0x4C9C, 0x4A38)
#define T_4CA4 VSEL(0x4CA4, 0x4A40)
#define T_4CAC VSEL(0x4CAC, 0x4A48)
#define T_4CB4 VSEL(0x4CB4, 0x4A50)
#define T_4CC0 VSEL(0x4CC0, 0x4A5C)
#define T_4CC8 VSEL(0x4CC8, 0x4A64)
#define T_4CD4 VSEL(0x4CD4, 0x4A70)
#define T_4CDC VSEL(0x4CDC, 0x4A78)

#define F_1D_002C VSEL(0x001D002CUL, 0x001D002CUL)
#define F_1D_06BB VSEL(0x001D06BBUL, 0x001D0651UL)
#define F_1D_1250 VSEL(0x001D1250UL, 0x001D1118UL)
#define F_1F_2B84 VSEL(0x001F2B84UL, 0x001F1E38UL)
#define F_1F_2B8C VSEL(0x001F2B8CUL, 0x001F1E40UL)

#define F_MAP1 VSEL(0x001E2D76UL, 0x001E29FCUL)
#define F_MAP2 VSEL(0x001E2E36UL, 0x001E2ABCUL)
#define F_MAP3 VSEL(0x001E2EF6UL, 0x001E2B7CUL)
#define F_MAP4 VSEL(0x001E2FB6UL, 0x001E2C3CUL)
#define F_MAP5 VSEL(0x001E3076UL, 0x001E2CFCUL)
#define F_MAP6 VSEL(0x001E3136UL, 0x001E2DBCUL)
#define F_MAP7 VSEL(0x001E31F6UL, 0x001E2E7CUL)
#define F_MAP8 VSEL(0x001E32B6UL, 0x001E2F3CUL)

#define INTERP_MAP(m_lo, m_hi) \
    (x_E33A = f_51184( \
        f_51900(f_50168(m_hi), x_E31C * v_40403), \
        f_51900(f_50168(m_lo), (0xFF - x_E31C) * v_40403)))

#pragma c166cc swtab 6CCE4
/* Main engine load and cylinder air-mass model calculation. */
void load_model_airmass_calc(void) /* 430069: 0x3B5DA */
{
    uint16 t, prev_load;

    prev_load = x_E33A;
    if (b_FD42_6) {
        x_E31E = x_E334;
        x_E324 = f_51380(x_E31E, x_E0E4, 0x8000) >> 1;
    } else {
        x_E31E = x_E330;
        x_E324 = x_E32E;
    }
    x_E33C = f_51B8E(x_E324, f_51380(x_E33A, x_E0E4, 0x8000) >> 1);

    if (b_FD2C_9 || b_FD2C_11) {
        if (v_40FD8 >= 0)
            t = f_50B4A(T_4C90, v_4007F, x_E31F);
        else
            t = f_50B4A(T_4C78, v_4007F, x_E31F);
    } else {
        if (v_40FD8 >= 0)
            t = f_50B4A(T_4C84, v_4007F, x_E31F);
        else
            t = f_50B4A(T_4C6C, v_4007F, x_E31F);
    }

    v_40FDA = f_516E8(f_51516(((uint16)v_40432 + 0x012C) << 6, x_E33C, t),
                      cyl_period_ticks[cyl_idx_cur] << v_40425);
    v_40FE2 = v_40FE0;
    v_40FE0 = v_40FDE;
    v_40FDE = v_40FDC;
    v_40FDC = v_40FD6;
    v_40FD6 = f_5114A(v_40FD6, v_40FDA);
    v_40FE4 = v_40FD8;
    if (!b_FD48_0)
        v_40FD8 = f_51B8E(v_40FD6 >> 1, v_40FE2 >> 1);
    else
        v_40FD8 = f_51B8E(v_40FD6 >> 1, v_40FDE >> 1);
    if (v_40FD8 < v_40FE4)
        b_FD42_10 = 1;
    else
        b_FD42_10 = 0;

    f_50462(F_1D_002C, v_4007F);
    if (CURVE_IDX(F_1F_2B84) < v_40FD8)
        b_FD42_8 = 1;
    else
        b_FD42_8 = 0;
    if (CURVE_IDX(F_1F_2B8C) < v_40FD8)
        b_FD42_9 = 1;
    else
        b_FD42_9 = 0;

#if SW_VERSION == 430069
    if (v_40189 == 0)
#endif
    {
        if (v_40FD8 < 0) {
            if (f_50AC8(T_4CD4, v_40FD6) > v_40FD8 && ac_load_delay_tmr < c_70782) {
                ac_load_delay_tmr = c_70782;
                b_FD2A_12 = 1;
            }
        } else if (v_40FD8 > 0) {
            if (f_50AC8(T_4CDC, v_40FD6) < v_40FD8 && ac_load_delay_tmr < c_70782) {
                ac_load_delay_tmr = c_70782;
                b_FD2A_12 = 1;
            }
        }
    }

    f_50114(F_1D_1250, v_40FD6);
    f_50002(F_1D_06BB, v_4007F);
    switch (x_E31D) {
    case 1: INTERP_MAP(F_MAP1, F_MAP2); break;
    case 2: INTERP_MAP(F_MAP2, F_MAP3); break;
    case 3: INTERP_MAP(F_MAP3, F_MAP4); break;
    case 4: INTERP_MAP(F_MAP4, F_MAP5); break;
    case 5: INTERP_MAP(F_MAP5, F_MAP6); break;
    case 6: INTERP_MAP(F_MAP6, F_MAP7); break;
    case 7: INTERP_MAP(F_MAP7, F_MAP8); break;
    case 8: x_E33A = f_51900(f_50168(F_MAP8), (uint16)v_40403 << 8);
    }

    x_E340 = f_51380(x_E33A, x_E0E4, 0x8000) >> 1;
    v_40404 = f_51434(v_40FD6, v_404C8);
    v_40405 = f_51434(f_51BFE((uint16)v_40404 + x_E2F6, 0x0100), x_E2F6);
    x_E31A = f_50D96(T_4C9C, v_40405);
    x_E332 = f_51380(v_406AA, x_E31A, x_E0E4);
    if (!b_FD14_9 || !b_FD14_10)
        x_E338 = f_51184(f_50888(T_4CC8, v_4007F, x_E15E), x_E332);
    else
        x_E338 = f_51184((uint16)f_506D6(T_4CC0, v_4007F) << 8, x_E332);

    x_E334 = f_5191A(x_E338, x_E05A);
    if (b_FD42_6)
        x_E324 = f_51380(x_E334, x_E0E4, 0x8000) >> 1;

    v_40406 = (uint8)(f_5114A(x_E338,
        f_516E8(f_51B8E(x_E31E, x_E338), (uint16)f_506D6(T_4CAC, x_E334 >> 8) << 8)) >> 8);
    if (b_FD2C_11)
        t = c_70B33;
    else
        t = f_505B2(T_4CB4, v_4007F, v_40406);
    x_E328 = f_511B6(x_E328, (uint16)v_40406 << 8, t << 8);

    if (!b_FD42_6 && (!b_FD98_2 || !b_FD98_0)) {
        x_E32A = f_511B6(x_E32A, x_E31E, (uint16)f_505B2(T_4C60, v_4007F, x_E31F) << 8);
        if (f_51BFE(x_E32A, x_E33A) > c_70734)
            b_FD42_7 = 1;
        else if (f_51BFE(x_E32A, x_E33A) < c_70736)
            b_FD42_7 = 0;
        if (b_FD42_7)
            x_E32C = x_E32A;
        else
            x_E32C = x_E33A;
    } else {
        x_E32A = x_E33A;
        x_E32C = x_E33A;
        b_FD42_7 = 0;
    }

    x_E33E = f_51BD0(x_E33A, prev_load);
#if SW_VERSION == 430069
    if (v_40189 == 0)
#endif
    {
        if (f_50D96(T_4CA4, x_E33B) < x_E33E && ac_load_delay_tmr < c_7072C) {
            ac_load_delay_tmr = c_7072C;
            b_FD2A_12 = 1;
        }
    }

    if (f_51184(x_E342, c_70738) < x_E33A || (i_FD98 & 0x2810)) {
        load_airmass_filt = x_E33A;
    } else {
        load_airmass_filt = f_511B6(load_airmass_filt, x_E33A, (uint16)c_70BD5 << 8);
        t = f_51BFE(x_E33A, c_70BD6);
        if (t > load_airmass_filt)
            load_airmass_filt = t;
    }

    x_E342 = x_E344;
    x_E344 = x_E346;
    x_E346 = x_E33A;
    x_E322 = f_51BFE(load_airmass_filt, x_E31E);
}
#pragma c166cc swtab off
