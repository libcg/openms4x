/* vanos_bank_a_ctrl_init (037 f37_35D66): VANOS / variable camshaft control main function. */
#include "ms43.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "calapi.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

struct camctl_rec {
    uint32 m_40928, m_4092C, m_40930, m_40934, m_40938;
    uint16 m_4093C, m_4093E, m_40940, m_40942, m_40944, m_40946, m_40948, m_4094A, m_4094C, m_4094E;
    uint8 m_40950;
    sint8 m_40951;
    union w16b m_40952, m_40954;
    sint16 m_40956;
    uint16 m_40958;
    sint16 m_4095A, m_4095C, m_4095E, m_40960, m_40962;
    uint8 m_40964, m_40965, m_40966, m_40967, m_40968, m_40969, m_4096A, m_4096B, m_4096C, m_4096D, m_4096E,
        m_4096F, m_40970, m_40971, m_40972, m_40973, m_40974, m_40975;
    uint8 m_40976[256];
    uint8 m_40A76, m_40A77, m_40A78, m_40A79, m_40A7A, m_40A7B, m_40A7C, m_40A7D, m_40A7E, m_40A7F, m_40A80,
        m_40A81, m_40A82, m_40A83, m_40A84;
    uint8 m_40A85[6];
    uint8 m_40A8B, m_40A8C, m_40A8D, m_40A8E, m_40A8F;
    sint8 m_40A90, m_40A91, m_40A92;
    uint8 m_40A93, m_40A94;
    sint8 m_40A95;
};
struct camctl_cal {
    uint16 m_0, m_2, m_4;
    const uint8 *m_6, *m_8, *m_A;
    uint8 *m_C;
    uint32 t_E, t_12, t_16, t_1A, t_1E, t_22, t_26;
};

/* far calibration tables */
/* mul_u16_sat (069 0x51840) has no 037 counterpart under that name; 037 calls f37_2DDA0 (as functions.c) */
#if SW_VERSION == 430037
extern uint16 f37_2DDA0(uint16 a, uint16 b);
#define MUL_U16_SAT f37_2DDA0
#else
#define MUL_U16_SAT mul_u16_sat
#endif
#define TB_f32C92_AXISIDX   VSEL(0x001D0036, 0x001D0036)
#define TB_f32C92_CURVEIDX  VSEL(0x001D1E27, 0x001D1D5B)
#define TB_f32C92_AXVB      VSEL(0x001D03A8, 0x001D036E)
#define TB_f32C92_FACVB     VSEL(0x001D28D8, 0x001D2785)
#define TB_f32C92_AXTMAG    VSEL(0x001D0605, 0x001D05A4)
#define TB_f32C92_AXVB2     VSEL(0x001D060C, 0x001D05AB)
#define TB_f32C92_HPWM      VSEL(0x001D3858, 0x001D3813)
#define TB_f32C92_X1        VSEL(0x001D0C32, 0x001D0B64)
#define TB_f32C92_Y1        VSEL(0x001D0C40, 0x001D0B72)
#define TB_f32C92_M1A       VSEL(0x001D236C, 0x001D2221)
#define TB_f32C92_M1B       VSEL(0x001D2184, 0x001D2039)
#define TB_f32C92_M1C       VSEL(0x001D2278, 0x001D212D)
#define TB_f32C92_M1D       VSEL(0x001D2090, 0x001D1F45)
#define TB_f32C92_X2        VSEL(0x001D0C10, 0x001D0B42)
#define TB_f32C92_C2A       VSEL(0x001D235C, 0x001D2211)
#define TB_f32C92_C2B       VSEL(0x001D2174, 0x001D2029)
#define TB_f32C92_C2C       VSEL(0x001D2268, 0x001D211D)
#define TB_f32C92_C2D       VSEL(0x001D2080, 0x001D1F35)
#define TB_f32C92_Y2        VSEL(0x001D0C4E, 0x001D0B80)
#define TB_f32C92_M3A       VSEL(0x001D2390, 0x001D2245)
#define TB_f32C92_M3B       VSEL(0x001D21A8, 0x001D205D)
#define TB_f32C92_M3C       VSEL(0x001D229C, 0x001D2151)
#define TB_f32C92_M3D       VSEL(0x001D20B4, 0x001D1F69)
#define TB_f32C92_AXN       VSEL(0x001D081F, 0x001D078D)
#define TB_f32C92_AXL       VSEL(0x001D0823, 0x001D0791)
#define TB_f32C92_MAP1      VSEL(0x001E0352, 0x001E017D)
#define TB_f32C92_MAP2      VSEL(0x001E0368, 0x001E0193)
#define TB_f32C92_MAP3      VSEL(0x001E035F, 0x001E018A)
#define TB_f32C92_MAP4      VSEL(0x001E0349, 0x001E0174)

/* near calibration tables and fault definitions */
#define NT_f32C92_DCURVE    VSEL(0x4A0A, 0x47D0)
#define NT_f32C92_DMAP1     VSEL(0x49CE, 0x4794)
#define NT_f32C92_DMAP2     VSEL(0x49C2, 0x4788)
#define FD_f32C92_068       VSEL(0x5666, 0x526A)
#define FD_f32C92_071       VSEL(0x56A8, 0x52AC)
#define FD_f32C92_069       VSEL(0x567C, 0x5280)
#define FD_f32C92_072       VSEL(0x56BE, 0x52C2)
#define CAL_f32C92_IN       VSEL(0x4A12, 0x47D8)
#define CAL_f32C92_EX       VSEL(0x4A3C, 0x4802)

extern const uint8 c_6CA66, c_70E2C, c_70B08, c_70B09, c_70B0A, c_70B0B, c_70BB0, c_70BB1, c_70BB2, c_70BB3;
extern const uint8 c_70A38, c_70A7D, c_70A93, c_70AFF, c_70B00, c_70B03, c_70B04, c_70B05, c_70B07, c_70B0C;
extern const uint8 c_70B2E, c_70B2F, c_70B37, c_70B53, c_70B6F, c_70B95, c_70BE2, c_70C75, c_70C76, c_70C77, c_70C9A;
extern const uint8 c_70D55, c_70D87, c_70D8A, c_70DD5;
#if SW_VERSION == 430037
extern const uint8 c_70C47;
#endif
extern const sint8 c_70E24, c_70E25;
extern const uint16 c_700BC, c_700BE, c_700CE;
#if SW_VERSION == 430069
extern const uint8 c_70D5B, c_70D5C;
#endif

extern uint8 v_40A8D, v_40BFB, v_4020F, i_FB70, i_FB71;
extern sint8 v_4020C;
extern uint8 v_4007F, v_4042F, v_4047F, v_4086F;
extern sint8 v_40216, v_40A93, v_40C01;
extern uint8 v_4020E, v_40210, v_40211, v_40212, v_40213, v_40214, v_40215, v_40217, v_40218, v_40219, v_4021A, v_4021B;
extern uint16 v_40ACA, v_40ACC, v_40AC4, v_4095C, v_4095E, v_40956;
extern uint16 v_40AB8, v_40C08, v_40C0A, v_40C0C, v_40C0E, v_40C10, v_40C12, v_40C14;
extern uint16 v_4093C, v_4093E, v_40944, v_4094C, v_4094E, v_40950, v_40AAA, v_40AAC, v_40ABA, v_40ABC, v_40ABE;
extern uint16 v_40952, v_40954, v_40960, v_40AC0, v_40AC2, v_40ACE, v_40AB2;
extern uint8 v_41514, v_41538, v_41520, v_41544;
extern sint16 v_4095A, v_40AC8;

extern uint8 v_40ADD, v_40BFF, v_40AE2, v_40C00, v_40ADE, v_40AE0, v_40970, v_4096F, v_40A91, v_40974, v_40972, v_40A92;
extern uint8 v_40A78, v_40A79, v_40A81, v_40BE6, v_40BE7, v_40BEF, v_40A82;
extern uint8 v_40964, v_40965, v_40966, v_40967, v_40969, v_4096A, v_40971, v_40973, v_40975, v_40A8B, v_40A8C, v_40A8F;
extern sint8 v_40A94;
extern uint8 v_40AD2, v_40AD3, v_40AD4, v_40AD5, v_40AD7, v_40AD8, v_40ADF, v_40AE1, v_40AE3, v_40BF9, v_40BFA, v_40BFD;
extern sint8 v_40C02;
extern uint8 v_40A7B, v_40A7C, v_40A7D, v_40A7E, v_40BE9, v_40BEA, v_40BEB, v_40BEC, v_40C1B, v_414FF, v_41523;
extern uint8 v_40953, v_40955, v_40AC1, v_40AC3;
extern uint8 v_40A85[], v_40BF3[];
extern uint32 v_4092C, v_40930, v_40A9A, v_40A9E, v_40938, v_40AA6, v_40C16;
extern uint32 x_E61E, x_E622;
extern uint16 x_E0E4, x_E328, x_E3FA;
extern uint8 x_E329, x_E33B;

extern bit b_FDB2_3, b_FD38_14;
extern bit b_FD3A_3, b_FD3A_6, b_FD3A_7, b_FD3A_8, b_FD3A_9, b_FD3A_10;
extern bit b_FDA2_1, b_FDA2_4, b_FDA2_6, b_FDA2_7, b_FDA2_12;
extern bit b_FDA4_1, b_FDA4_4, b_FDA4_6, b_FDA4_7, b_FDA4_12;
extern bit P7_FFD0_0, P7_FFD0_1, PWMCON1_FF32_0, PWMCON1_FF32_1, PWMCON0_FF30_0, PWMCON0_FF30_1;
extern uint8 eb_F162, eb_F168;
extern volatile uint16 e_F162, e_F168, CCM4_FF22, CCM5_FF24, s_FE30, s_FE32;
extern volatile uint16 CC6_FE62, CC8_FE68, T8_F052;
extern volatile uint16 T3IC_FF62, T6IC_FF68;

extern uint16 abs_s16_to_u16(sint16 x);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint8 lerp_u8_q5(uint16 a, uint16 b, sint16 f);
extern sint8 mul_s16_shr8_s8(sint16 a, uint16 b);
extern uint16 clamp_u16_bounds(uint16 x, uint16 lo, uint16 hi);
extern uint32 cap_time32_t8(volatile uint16 *t);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern void camctl_position_ctrl(struct camctl_rec *p, const struct camctl_cal *c, uint16 *f);
extern void fmon_report(uint8 *a, const uint8 *b);
extern struct camctl_rec v_40928, v_40A96;

#define IGN_SCALE  0x0753
#define TO_FE3X(v) (((uint32)((uint16)(v) << 8) * IGN_SCALE) >> 16)

#if SW_VERSION == 430069
#define ATOM1   _atomic(1);
#else
#define ATOM1
#endif

#define PWM_STOP_IN \
    if (e_F162 != 0) { \
        _bfld(CCM4_FF22, CCM_CH1, 0); \
        eb_F162 = 0; \
        P7_FFD0_0 = 0; \
        PWMCON1_FF32_0 = 1; \
        PWMCON0_FF30_0 = 1; \
        b_FD82_3 = 1; \
    }
#define PWM_STOP_EX \
    if (e_F168 != 0) { \
        _bfld(CCM5_FF24, CCM_CH0, 0); \
        eb_F168 = 0; \
        P7_FFD0_1 = 0; \
        PWMCON1_FF32_1 = 1; \
        PWMCON0_FF30_1 = 1; \
        b_FD82_4 = 1; \
    }
#define DUTY_IN \
    BANK_A(0).m_40A78 = c_70BB3; \
    if (!b_FD8E_8) \
        BANK_A(0).m_40A79 = mul_hi_shr7_u8(BANK_A(0).m_40A78, v_4020F); \
    else \
        BANK_A(0).m_40A79 = BANK_A(0).m_40A81; \
    s_FE30 = TO_FE3X(BANK_A(0).m_40A79); \
    ATOM1 \
    _bfld(i_FDA2, 0x07, 0x02);
#define DUTY_EX \
    BANK_A(1).m_40A78 = c_70BB0; \
    if (!b_FD8E_9) \
        BANK_A(1).m_40A79 = mul_hi_shr7_u8(BANK_A(1).m_40A78, v_4020F); \
    else \
        BANK_A(1).m_40A79 = BANK_A(1).m_40A81; \
    s_FE32 = TO_FE3X(BANK_A(1).m_40A79); \
    ATOM1 \
    _bfld(i_FDA4, 0x07, 0x02);


#define RESET_BANKS \
    PWM_STOP_IN \
    DUTY_IN \
    PWM_STOP_EX \
    DUTY_EX \
    BANK_A(0).m_4095A = 0; \
    BANK_A(0).m_4095C = 0; \
    BANK_A(0).m_4095E = 0; \
    BANK_A(0).m_40970 = c_70B09; \
    BANK_A(0).m_4096F = c_70B09; \
    BANK_A(0).m_40A91 = 0; \
    BANK_A(0).m_40974 = 0; \
    BANK_A(0).m_40972 = c_70B09; \
    BANK_A(0).m_40A92 = 0; \
    BANK_A(0).m_40956 = 0; \
    i_FDA2 = 0; \
    v_4094A = c_70E25 + 0x0200; \
    v_40C06 = 0; \
    v_40AC8 = 0; \
    v_40ACA = 0; \
    v_40ACC = 0; \
    v_40ADD = c_70B08; \
    v_40BFF = 0; \
    v_40AE2 = 0; \
    v_40C00 = 0; \
    v_40AC4 = 0; \
    v_40ADE = c_70B08; \
    v_40AE0 = c_70B08; \
    i_FDA4 = 0; \
    BANK_A(0).m_40AB8 = c_70E24 + 0x0558; \
    v_40C04 = 0; \
    b_FD38_15 = 0;

#define FLT_A(n, def, flag, st, mask) \
    if (flag_igk_on) { \
        fmon_report(FMON_REC(n), def); \
        flag = fmon_fault_active; \
        if (st & FMON_ST_TESTED) \
            v_410E8 &= mask; \
    } else \
        fmon_fault_type = 0;

#define FLT_A4(n, def, flag, st, mask) \
    if (flag_igk_on) { \
        fmon_report_tstinit(FMON_REC(n), def, c_70A38, c_70A7D); \
        flag = fmon_fault_active; \
        if (st & FMON_ST_TESTED) \
            v_410E8 &= mask; \
    } else \
        fmon_fault_type = 0;

extern sint8 v_4020C;

inline bit any2(bit a, bit b) { return a || b; }

#pragma c166cc liveness on
/* Initialize VANOS bank-A control state and bitfields. */
void vanos_bank_a_ctrl_init(void) /* 430069: 0x32C92 */
{
    uint16 i;
#if SW_VERSION == 430069
    uint8 lim;
#endif

    BANK_A(0).m_40A82 = c_6CA66;
    _bfld(i_FDA2, 0x0C00, 0);
    ATOM1
    _bfld(i_FDA2, 0x0090, 0);
    v_40A8D = 0;
    BANK_A(1).m_40A82 = c_70E2C;
    _bfld(i_FDA4, 0x0C00, 0);
    ATOM1
    _bfld(i_FDA4, 0x0090, 0);
    v_40BFB = 0;

    if (flt_tps_plaus || flt_crank_cam_sync || b_FDBA_3 || b_FDBA_5 || b_FDBA_4 || b_FDB2_3 || b_FDBA_6 || b_FDBA_8 || b_FDBA_7
        || flt_crank_sensor || b_FDBA_0 || b_FDAC_10) {
        if (vanos_bank_a_state != 3) {
            i = sub_s8_sat(BANK_A(0).m_40970, c_70B09);
            if ((sint8)i < 0)
                v_40926 = (uint16)((sint8)i + 0x80) << 8;
            else
                v_40926 = 0x8000;
            vanos_bank_a_state = 3;
            b_FD38_13 = 0;
            if (i_FB70 <= 2)
                i_FB70 = 2;
            b_FD38_12 = 0;
            if (i_FB71 <= 2)
                i_FB71 = 2;
            v_40AC8 = 0;
            v_40ACA = 0;
            v_40ACC = 0;
            v_40ADD = c_70B08;
            v_40BFF = 0;
            v_40AE2 = 0;
            v_40C00 = 0;
            v_40AC4 = 0;
            v_40ADE = c_70B08;
            v_40AE0 = c_70B08;
            i_FDA4 = 0;
            BANK_A(0).m_40AB8 = c_70E24 + 0x0558;
            v_40C04 = 0;
            BANK_A(0).m_4095A = 0;
            BANK_A(0).m_4095C = 0;
            BANK_A(0).m_4095E = 0;
            BANK_A(0).m_40970 = c_70B09;
            BANK_A(0).m_4096F = c_70B09;
            BANK_A(0).m_40A91 = 0;
            BANK_A(0).m_40974 = 0;
            BANK_A(0).m_40972 = c_70B09;
            BANK_A(0).m_40A92 = 0;
            BANK_A(0).m_40956 = 0;
            i_FDA2 = 0;
            v_4094A = c_70E25 + 0x0200;
            v_40C06 = 0;
            vanos_cam_ctrl_en = 0;
            PWM_STOP_IN
            DUTY_IN
            PWM_STOP_EX
            DUTY_EX
            v_40C08 = sub_u16_sat(sub_u16_sat(add_u16_sat(add_u16_sat(c_70B0B, c_70B0A) >> 1, 0x93), c_70B09), c_70B08);
            vo_cor_calc();
        }
        goto end;
    }

#if SW_VERSION == 430069
    if (cfg_trans_auto)
        lim = c_70D5B;
    else
        lim = c_70D5C;
#endif
    switch (vanos_bank_a_state) {
    case 0:
#if SW_VERSION == 430069
        if (!opst_start && b_FD3A_1 && v_40153 == 0 && lim <= v_4042F && vb_adc_raw >= c_70D8A && vb_adc_raw <= c_70D87) {
#else
        if (!opst_start && b_FD3A_1 && v_40153 == 0 && v_4042F >= c_70C47 && vb_adc_raw >= c_70D8A && vb_adc_raw <= c_70D87) {
#endif
            vanos_bank_a_state = 1;
            tab_axis_x_u8_idx(TB_f32C92_AXISIDX, v_4042F);
            v_4021A = tab_curve_u8_idx(TB_f32C92_CURVEIDX);
            v_40219 = v_4021A;
            v_4021B = 0;
        } else if (vanos_cam_ctrl_en & b_FD38_15) {
            v_40972 = clamp_s16(v_40973 + v_40958, 0, 0xFF);
            v_40974 = abs_s16_to_u16((sint8)(v_40A91 = sub_s8_sat(v_40970, v_40972)));
            v_40AE0 = clamp_s16(v_40AE1 + v_40AC6, 0, 0xFF);
            v_40AE2 = abs_s16_to_u16((sint8)(v_40BFF = sub_s8_sat(v_40ADE, v_40AE0)));
        }
        break;
    case 1:
#if SW_VERSION == 430069
        if (sub_u8_sat(lim, c_70D55) > v_4042F || vb_adc_raw < c_70D8A || vb_adc_raw > c_70D87) {
#else
        if (sub_u8_sat(c_70C47, c_70D55) > v_4042F || vb_adc_raw < c_70D8A || vb_adc_raw > c_70D87) {
#endif
            vanos_bank_a_state = 0;
            vanos_cam_ctrl_en = 0;
            RESET_BANKS
        } else if ((((v_4007F > c_70BE2) && b_FD3A_4 && b_FD3A_5) || (v_4021A == 0 && v_40219 == 0))
                   && sub_u8_sat(tab_dcurve_b_u8(NT_f32C92_DCURVE, v_4007F), c_70D55) > v_4042F) {
            vanos_bank_a_state = 2;
            v_40A8F = 0;
            v_40BFD = 0;
            b_FD3A_7 = 0;
            b_FD3A_8 = 0;
            b_FD3A_10 = 0;
            v_40216 = 0;
            v_40C02 = 0;
            v_40A94 = 0;
            v_40C14 = main_loop_tick;
            b_FD3A_9 = 0;
            tab_axis_x_u8(TB_f32C92_AXVB, vb_adc_raw);
            v_4020F = tab_curve_u8(TB_f32C92_FACVB);
            tab_axis_x_u8(TB_f32C92_AXTMAG, v_4020E);
            tab_axis_y_u8(TB_f32C92_AXVB2, vb_adc_raw);
            BANK_A(0).m_40A79 = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(TB_f32C92_HPWM), (sint8)BANK_A(0).m_40A82), (sint8)(v_40A85[i_FB6B] - 0x80));
            s_FE30 = TO_FE3X(BANK_A(0).m_40A79);
            BANK_A(1).m_40A79 = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(TB_f32C92_HPWM), (sint8)BANK_A(1).m_40A82), (sint8)(v_40BF3[i_FB6B] - 0x80));
            s_FE32 = TO_FE3X(BANK_A(1).m_40A79);
            v_4021B = 0;
            v_40966 = 0;
            v_40AD4 = 0;
            v_4093E = main_loop_tick;
            v_40AAC = main_loop_tick;
            v_40A8B = v_40972;
            v_40A8C = 0;
            v_40944 = 0;
            v_40952 = (uint16)v_40970 << 8;
            v_40971 = v_40970;
            v_40954 = (uint16)v_40970 << 8;
            v_40967 = 0xFF;
            v_40960 = 0x8001;
            v_40BF9 = v_40AE0;
            v_40BFA = 0;
            v_40AB2 = 0;
            v_40AC0 = (uint16)v_40ADE << 8;
            v_40ADF = v_40ADE;
            v_40AC2 = (uint16)v_40ADE << 8;
            v_40AD5 = 0xFF;
            v_40ACE = 0x8001;
            b_FDA2_12 = 1;
            b_FDA4_12 = 1;
            b_FD38_13 = 1;
            b_FD38_12 = 1;
            v_40975 = 0;
            v_40AE3 = 0;
            i = 0x100;
            do {
                --i;
                #pragma c166cc idxcopy
                v_40928.m_40976[i] = v_40970;
                v_40A96.m_40976[i] = v_40ADE;
            } while (i != 0);
            b_FD38_15 = 1;
            FLT_A(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, VSEL(~0x0010, ~0x0001))
            FLT_A(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, VSEL(~0x0080, ~0x0008))
            v_40964 = c_70B09 - c_70B05;
            v_40965 = c_70B09 - c_70B00 + c_70B05;
            v_40AD2 = c_70B08 - c_70B05;
            v_40AD3 = c_70B08 - c_70AFF + c_70B05;
        } else {
            if (v_4021B >= 2) {
                if (v_4007F <= c_70BE2) {
                    v_40C06 = v_40973 - v_40214;
                    if ((uint8)abs_s16_to_u16(v_40C06) < c_70B04) {
                        b_FDA2_4 = 1;
                        if (vanos_cam_ctrl_en) {
                            if (v_4021A > 0) {
                                #pragma c166cc swloop off
                                v_40C0C = lerp_u16(v_40C0C, (uint16)v_40973 << 8, (uint16)c_70B37 << 8);
                                v_40958 = c_70B09 - (uint16)v_40C0D;
                                #pragma c166cc swloop on
                                if (sub_u8_sat(c_70B09, c_70B07) <= v_40C0D && add_u8_sat(c_70B09, c_70B07) >= v_40C0D) {
                                    FLT_A4(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, VSEL(~0x0010, ~0x0001))
                                } else {
                                    if (abs_s16_to_u16(v_40958) > c_70B95) {
                                        fmon_fault_type = 8;
                                        FLT_A4(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, VSEL(~0x0010, ~0x0001))
                                    }
                                    if (v_40973 > c_70B09)
                                        v_40958 = -c_70B07;
                                    else
                                        v_40958 = c_70B07;
                                }
                                if (!b_FDBA_4) {
                                    if ((sint16)v_40950 < -0x7F00)
                                        v_40950 = 0x8100;
                                    v_40950 = add_s16_sat(v_40950, (sint16)((sint16)add_s8_sat(sub_s8_sat(v_40973, v_40212), (sint8)-v_40951) * (sint16)c_70B2F));
                                    v_4021A--;
                                    if (v_4021A == 0)
                                        b_FD3A_4 = 1;
                                }
                            }
                            if (!b_FDBA_4) {
                                v_40972 = clamp_s16(v_40973 + v_40958, 0, 0xFF);
                                v_40974 = abs_s16_to_u16((sint8)(v_40A91 = sub_s8_sat(v_40970, v_40972)));
                            }
                        }
                    }
                    v_40C04 = v_40211 - (uint16)v_40AE1;
                    if ((uint8)abs_s16_to_u16(v_40C04) < c_70B04) {
                        b_FDA4_4 = 1;
                        if (vanos_cam_ctrl_en) {
                            if (v_40219 > 0) {
                                #pragma c166cc swloop off
                                v_40C0A = lerp_u16(v_40C0A, (uint16)v_40AE1 << 8, (uint16)c_70B37 << 8);
                                v_40AC6 = c_70B08 - (uint16)v_40C0B;
                                #pragma c166cc swloop on
                                if (sub_u8_sat(c_70B08, c_70B07) <= v_40C0B && add_u8_sat(c_70B08, c_70B07) >= v_40C0B) {
                                    FLT_A4(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, VSEL(~0x0080, ~0x0008))
                                } else {
                                    if (abs_s16_to_u16(v_40AC6) > c_70B95) {
                                        fmon_fault_type = 8;
                                        FLT_A4(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, VSEL(~0x0080, ~0x0008))
                                    }
                                    if (v_40AE1 > c_70B08)
                                        v_40AC6 = -c_70B07;
                                    else
                                        v_40AC6 = c_70B07;
                                }
                                if (!b_FDBA_7) {
                                    if ((sint16)v_40ABE < -0x7F00)
                                        v_40ABE = 0x8100;
                                    v_40ABE = add_s16_sat(v_40ABE, (sint16)((sint16)add_s8_sat(sub_s8_sat(v_40AE1, v_40210), (sint8)-v_40ABF) * (sint16)c_70B2F));
                                    v_40219--;
                                    if (v_40219 == 0)
                                        b_FD3A_5 = 1;
                                }
                            }
                            if (!b_FDBA_7) {
                                v_40AE0 = clamp_s16(v_40AE1 + v_40AC6, 0, 0xFF);
                                v_40AE2 = abs_s16_to_u16((sint8)(v_40BFF = sub_s8_sat(v_40ADE, v_40AE0)));
                            }
                        }
                    }
                }
            } else {
                v_4021B++;
            }
            v_40214 = v_40212;
            v_40212 = v_40973;
            v_40211 = v_40210;
            v_40210 = v_40AE1;
        }
        break;
    case 2:
#if SW_VERSION == 430069
        if (sub_u8_sat(lim, c_70D55) > v_4042F || vb_adc_raw > c_70D87 || vb_adc_raw < c_70D8A) {
#else
        if (sub_u8_sat(c_70C47, c_70D55) > v_4042F || vb_adc_raw > c_70D87 || vb_adc_raw < c_70D8A) {
#endif
            vanos_bank_a_state = 0;
            vanos_cam_ctrl_en = 0;
            RESET_BANKS
        #pragma c166cc longbr UGE,ULT
        } else if (tab_dcurve_b_u8(NT_f32C92_DCURVE, v_4007F) < v_4042F) {
        #pragma c166cc longbr off
            vanos_bank_a_state = 1;
            v_40970 = c_70B09;
            i_FDA2 = 0;
            v_40926 = 0x8000;
            v_40ADE = c_70B08;
            i_FDA4 = 0;
            x_E3FA = 0;
            PWM_STOP_IN
            DUTY_IN
            PWM_STOP_EX
            DUTY_EX
            v_4021B = 0;
            b_FD38_15 = 0;
        } else {
            if (opst_idle) {
                tab_axis_x_u16(TB_f32C92_X1, x_E0E4);
                tab_axis_y_u16(TB_f32C92_Y1, x_E328);
                v_40215 = lerp_u8_q5(tab_map_u8(TB_f32C92_M1B), tab_map_u8(TB_f32C92_M1A), v_40207);
                v_40213 = lerp_u8_q5(tab_map_u8(TB_f32C92_M1D), tab_map_u8(TB_f32C92_M1C), v_40206);
                if (b_FD30_5) {
                    v_40215 = add_u8_s16_sat(v_40215, (sint8)(v_40C1B - 0x80));
                    b_FD30_5 = 0;
                } else {
                    v_40C10 = (uint16)tab_dmap_bb_u8(NT_f32C92_DMAP1, v_4086F, x_E33B) << 8;
                    if (absdiff_u16(v_40C10, v_40C1A) < c_700CE)
                        v_40C1A = v_40C10;
                    else if (v_40C10 < v_40C1A)
                        v_40C1A = sub_u16_sat(v_40C1A, c_700CE);
                    else
                        v_40C1A = add_u16_sat(v_40C1A, c_700CE);
                    v_40215 = add_u8_s16_sat(v_40215, (sint8)(v_40C1B - 0x80));
                }
            } else {
                tab_axis_x_u16(TB_f32C92_X2, x_E0E4);
                if (b_FD38_14) {
                    v_40215 = lerp_u8_q5(tab_curve_u8(TB_f32C92_C2B), tab_curve_u8(TB_f32C92_C2A), v_40209);
                    v_40213 = lerp_u8_q5(tab_curve_u8(TB_f32C92_C2D), tab_curve_u8(TB_f32C92_C2C), v_40208);
                } else {
                    tab_axis_y_u16(TB_f32C92_Y2, x_E328);
                    if (flag_eol_mode_active) {
                        v_40215 = lerp_u8_q5(tab_map_u8(TB_f32C92_M3B), tab_map_u8(TB_f32C92_M3A), v_40209);
                        v_40213 = lerp_u8_q5(tab_map_u8(TB_f32C92_M3D), tab_map_u8(TB_f32C92_M3C), v_40208);
                    } else {
                        #pragma c166cc bytezext
                        v_40215 = lerp_u8_q5(tab_map_u8(TB_f32C92_M3B), (uint16)(uint8)(c_70B09 - ((uint16)((c_70B09 - tab_map_u8(TB_f32C92_M3A)) * c_70B53) >> 8)), v_40209);
                        #pragma c166cc bytezext
                        v_40213 = lerp_u8_q5(tab_map_u8(TB_f32C92_M3D), (uint16)(uint8)(c_70B08 - ((uint16)((c_70B08 - tab_map_u8(TB_f32C92_M3C)) * c_70B53) >> 8)), v_40208);
                    }
                    if (b_FD52_13) {
                        if (flag_at_in_gear) {
                            v_40216 = mul_s16_shr8_s8(v_4020C, tab_dmap_bb_u8(NT_f32C92_DMAP2, v_4007F, x_E329));
                            v_40213 = add_u8_s16_sat(v_40213, v_40216);
                            v_40C12 = main_loop_tick;
                            b_FD3A_10 = 1;
                        } else
                            b_FD3A_10 = 0;
                    } else if (b_FD3A_10) {
                        if (v_40216 != 0) {
                            while ((uint16)(main_loop_tick - v_40C12) >= c_70C76 && v_40216 != 0) {
                                v_40C12 += c_70C76;
                                if (v_40216 < 0)
                                    v_40216++;
                                else
                                    v_40216--;
                            }
                        } else
                            b_FD3A_10 = 0;
                        v_40213 = add_u8_s16_sat(v_40213, v_40216);
                    }
                }
            }
            if (!b_FD3A_9) {
                if (!opst_idle)
                    v_40C14 = main_loop_tick;
                if (v_4047F > c_70DD5 || flag_at_in_gear || (uint16)(main_loop_tick - v_40C14) > (uint16)c_70C9A * 100)
                    b_FD3A_9 = 1;
            }
            if (!b_FD52_7 && b_FD52_10 && b_FD3A_2) {
                b_FD3A_6 = 1;
                if (!b_FD3A_9)
                    i = v_40A93;
                else
                    i = mul_s16_shr8_s8(v_40A93, c_70B6F);
                if (!b_FD3A_7) {
                    v_4094E = main_loop_tick;
                    b_FD3A_7 = 1;
                }
                if ((sint8)i != v_40A94) {
                    while ((uint16)(main_loop_tick - v_4094E) >= c_70C77 && (sint8)i != v_40A94) {
                        v_4094E += c_70C77;
                        if ((sint8)i > (sint8)(sint16)v_40A94)
                            v_40A94++;
                        else
                            v_40A94--;
                    }
                } else
                    v_4094E = main_loop_tick;
                v_40215 = add_u8_s16_sat(v_40215, v_40A94);
                if (!b_FD3A_9)
                    i = -v_40C01;
                else
                    i = mul_s16_shr8_s8((sint8)-v_40C01, c_70B6F);
                if (!b_FD3A_8) {
                    v_40ABC = main_loop_tick;
                    b_FD3A_8 = 1;
                }
                if ((sint8)i != v_40C02) {
                    while ((uint16)(main_loop_tick - v_40ABC) >= c_70C77 && (sint8)i != v_40C02) {
                        v_40ABC += c_70C77;
                        if ((sint8)i > (sint8)(sint16)v_40C02)
                            v_40C02++;
                        else
                            v_40C02--;
                    }
                } else
                    v_40ABC = main_loop_tick;
                v_40213 = add_u8_s16_sat(v_40213, v_40C02);
            } else {
                if (b_FD3A_7) {
                    if (v_40A94 != 0) {
                        while ((uint16)(main_loop_tick - v_4094E) >= c_70C77 && v_40A94 != 0) {
                            v_4094E += c_70C77;
                            if (v_40A94 < 0)
                                v_40A94 = v_40A94 + 1;
                            else
                                v_40A94--;
                        }
                    } else
                        b_FD3A_7 = 0;
                    v_40215 = add_u8_s16_sat(v_40215, v_40A94);
                }
                if (b_FD3A_8) {
                    if (v_40C02 != 0) {
                        while ((uint16)(main_loop_tick - v_40ABC) >= c_70C77 && v_40C02 != 0) {
                            v_40ABC += c_70C77;
                            if (v_40C02 < 0)
                                v_40C02 = v_40C02 + 1;
                            else
                                v_40C02--;
                        }
                    } else
                        b_FD3A_8 = 0;
                    v_40213 = add_u8_s16_sat(v_40213, v_40C02);
                }
                b_FD3A_6 = any2(b_FD3A_7, b_FD3A_8);
            }
            if (b_FD8E_6 || b_FDA2_15 || b_FDA2_13) {
                if (b_FDA2_13) {
                    switch (v_40A7B) {
                    case 0:
                        v_40A7C = v_40A7D;
                        v_40A7B = 1;
                        break;
                    case 2:
                        if ((uint16)(main_loop_tick - v_4093C) > c_700BE) {
                            v_40A7C = v_40A7E;
                            v_4093C = main_loop_tick;
                            v_40A7B = 3;
                        }
                        break;
                    case 4:
                        if ((uint16)(main_loop_tick - v_4093C) > c_700BE) {
                            v_40A7C = v_40A7D;
                            v_4093C = main_loop_tick;
                            v_40A7B = 5;
                        }
                        break;
                    }
                }
                v_40971 = v_40A7C;
                v_40971 = clamp_u16_bounds(v_40971, (uint8)(c_70B09 - c_70B00), c_70B09);
            } else {
                v_40215 = add_u8_s16_sat(v_40215, v_400DF);
                v_40215 = clamp_u16_bounds(v_40215, (uint8)(c_70B09 - c_70B00), c_70B09);
                if (b_FDA2_12) {
                    while ((uint16)(main_loop_tick - v_4093E) >= c_70C75) {
                        v_4093E += c_70C75;
                        v_4096F--;
                        if (v_4096F <= v_40215) {
                            b_FDA2_12 = 0;
                            v_4096F = v_40215;
                            break;
                        }
                    }
                    v_40215 = v_4096F;
                }
                if (v_40966 == 3)
                    v_40971 = v_40215;
                else if ((uint8)abs_s16_to_u16((sint8)sub_s8_sat(v_40215, v_40971)) > c_70B0C) {
                    v_40971 = v_40215;
                    if (v_40953 == v_40955)
                        v_40A8D |= 1;
                }
            }
            if (b_FD8E_7 || b_FDA4_15 || b_FDA4_13) {
                if (b_FDA4_13) {
                    switch (v_40BE9) {
                    case 0:
                        v_40BEA = v_40BEB;
                        v_40BE9 = 1;
                        break;
                    case 2:
                        if ((uint16)(main_loop_tick - v_40AAA) > c_700BC) {
                            v_40BEA = v_40BEC;
                            v_40AAA = main_loop_tick;
                            v_40BE9 = 3;
                        }
                        break;
                    case 4:
                        if ((uint16)(main_loop_tick - v_40AAA) > c_700BC) {
                            v_40BEA = v_40BEB;
                            v_40AAA = main_loop_tick;
                            v_40BE9 = 5;
                        }
                        break;
                    }
                }
                v_40ADF = v_40BEA;
                v_40ADF = clamp_u16_bounds(v_40ADF, (uint8)(c_70B08 - c_70AFF), c_70B08);
            } else {
                v_40213 = add_u8_s16_sat(v_40213, v_400DE);
                v_40213 = clamp_u16_bounds(v_40213, (uint8)(c_70B08 - c_70AFF), c_70B08);
                if (b_FDA4_12) {
                    while ((uint16)(main_loop_tick - v_40AAC) >= c_70C75) {
                        v_40AAC += c_70C75;
                        v_40ADD--;
                        if (v_40ADD <= v_40213) {
                            b_FDA4_12 = 0;
                            v_40ADD = v_40213;
                            break;
                        }
                    }
                    v_40213 = v_40ADD;
                }
                if (v_40AD4 == 3)
                    v_40ADF = v_40213;
                else if ((uint8)abs_s16_to_u16((sint8)sub_s8_sat(v_40213, v_40ADF)) > c_70B0C) {
                    v_40ADF = v_40213;
                    if (v_40AC1 == v_40AC3)
                        v_40BFB |= 1;
                }
            }
            tab_axis_x_u8(TB_f32C92_AXN, v_4007F);
            tab_axis_y_u8(TB_f32C92_AXL, v_4042F);
            v_40969 = tab_map_u8(TB_f32C92_MAP1);
            v_4096A = tab_map_u8(TB_f32C92_MAP2);
            v_40AD7 = tab_map_u8(TB_f32C92_MAP3);
            v_40AD8 = tab_map_u8(TB_f32C92_MAP4);
            if (b_FD82_3) {
                b_FDA2_6 = 1;
                b_FD82_3 = 0;
                v_40938 = x_E61E;
            }
            v_40C16 = cap_time32_t8(&T8_F052);
            camctl_position_ctrl(&v_40928, (const struct camctl_cal *)CAL_f32C92_IN, &i_FDA2);
            if (b_FDA2_7) {
                FLT_A(FLT_069, (const uint8 *)FD_f32C92_069, b_FDBA_5, v_41520, VSEL(~0x0020, ~0x0002))
            }
            if (b_FD82_4) {
                b_FDA4_6 = 1;
                b_FD82_4 = 0;
                v_40AA6 = x_E622;
            }
            v_40C16 = cap_time32_t8(&T8_F052);
            camctl_position_ctrl(&v_40A96, (const struct camctl_cal *)CAL_f32C92_EX, &i_FDA4);
            if (b_FDA4_7) {
                FLT_A(FLT_072, (const uint8 *)FD_f32C92_072, b_FDBA_8, v_41544, VSEL(~0x0100, ~0x0010))
            }
            if (v_4021B >= 2) {
                v_40C06 = v_40972 - v_40214;
                if ((uint8)abs_s16_to_u16(v_40C06) < c_70B03)
                    b_FDA2_4 = 1;
                v_40C04 = v_40211 - (uint16)v_40AE0;
                if ((uint8)abs_s16_to_u16(v_40C04) < c_70B03)
                    b_FDA4_4 = 1;
            } else
                v_4021B++;
            v_40214 = v_40212;
            v_40212 = v_40972;
            v_40211 = v_40210;
            v_40210 = v_40AE0;
            if (!b_FD8E_8) {
                if (b_FDA2_2) {
                    if (e_F162 != 0) {
                        PWM_STOP_IN
                        x_E61E = cap_time32_t8(&T8_F052);
                    }
                } else {
                    i = MUL_U16_SAT(sub_u16_sat(abs_s16_to_u16(v_4095A), v_4094C), 0x75);
                    if (v_40966 == 4) {
                        if (e_F162 != 0) {
                            PWM_STOP_IN
                            x_E61E = cap_time32_t8(&T8_F052);
                        }
                        if (b_FDA2_1) {
                            BANK_A(0).m_40A78 = c_70BB3;
                            if (!b_FD8E_8)
                                BANK_A(0).m_40A79 = mul_hi_shr7_u8(BANK_A(0).m_40A78, v_4020F);
                            else
                                BANK_A(0).m_40A79 = BANK_A(0).m_40A81;
                        } else {
                            BANK_A(0).m_40A79 = BANK_A(0).m_40A78 = c_70BB1;
                        }
                        s_FE30 = TO_FE3X(BANK_A(0).m_40A79);
                        _bfld(CCM4_FF22, CCM_CH1, 0);
                        eb_F162 = 0;
                        CC6_FE62 = T8_F052 + i;
                        _bfld(CCM4_FF22, CCM_CH1, 0xE0);
                        eb_F162 = 0x4A;
                        if ((sint16)i >= 0 && (sint16)(CC6_FE62 - T8_F052) <= 0)
                            _bfld(eb_F162, 0x80, 0x80);
                        if (b_FD38_13) {
                            b_FD38_13 = 0;
                            if (i_FB70 <= 2)
                                i_FB70 = 2;
                            v_414FF = c_70A93 >> 1;
                        } else if (v_414FF == 0) {
                            fmon_fault_type = 8;
                            #pragma c166cc longbr EQ,UC
                            FLT_A(FLT_069, (const uint8 *)FD_f32C92_069, b_FDBA_5, v_41520, VSEL(~0x0020, ~0x0002))
                            #pragma c166cc longbr off
                        }
                    } else {
                        b_FD38_13 = 1;
                        if (b_FDA2_1) {
                            _bfld(CCM4_FF22, CCM_CH1, 0);
                            eb_F162 = 0;
                            PWMCON1_FF32_0 = 0;
                            PWMCON0_FF30_0 = 0;
                            CC6_FE62 = T8_F052 + i;
                            P7_FFD0_0 = 1;
                            _bfld(CCM4_FF22, CCM_CH1, 0xE0);
                            eb_F162 = 0x4A;
                            if ((sint16)i >= 0 && (sint16)(CC6_FE62 - T8_F052) <= 0)
                                _bfld(eb_F162, 0x80, 0x80);
                        } else {
                            _bfld(CCM4_FF22, CCM_CH1, 0);
                            eb_F162 = 0;
                            PWMCON1_FF32_0 = 0;
                            PWMCON0_FF30_0 = 0;
                            CC6_FE62 = T8_F052 + i;
                            P7_FFD0_0 = 0;
                            _bfld(CCM4_FF22, CCM_CH1, 0xE0);
                            eb_F162 = 0x4A;
                            if ((sint16)i >= 0 && (sint16)(CC6_FE62 - T8_F052) <= 0)
                                _bfld(eb_F162, 0x80, 0x80);
                        }
                    }
                }
            } else {
                if (e_F162 != 0) {
                    PWM_STOP_IN
                    x_E61E = cap_time32_t8(&T8_F052);
                }
                BANK_A(0).m_40A79 = BANK_A(0).m_40A81;
                s_FE30 = TO_FE3X(BANK_A(0).m_40A79);
            }
            if (!b_FD8E_9) {
                if (b_FDA4_2) {
                    if (e_F168 != 0) {
                        PWM_STOP_EX
                        x_E622 = cap_time32_t8(&T8_F052);
                    }
                } else {
                    i = MUL_U16_SAT(sub_u16_sat(abs_s16_to_u16(v_40AC8), v_40ABA), 0x75);
                    if (v_40AD4 == 4) {
                        if (e_F168 != 0) {
                            PWM_STOP_EX
                            x_E622 = cap_time32_t8(&T8_F052);
                        }
                        if (b_FDA4_1) {
                            BANK_A(1).m_40A78 = c_70BB0;
                            if (!b_FD8E_9)
                                BANK_A(1).m_40A79 = mul_hi_shr7_u8(BANK_A(1).m_40A78, v_4020F);
                            else
                                BANK_A(1).m_40A79 = BANK_A(1).m_40A81;
                        } else {
                            BANK_A(1).m_40A79 = BANK_A(1).m_40A78 = c_70BB2;
                        }
                        s_FE32 = TO_FE3X(BANK_A(1).m_40A79);
                        _bfld(CCM5_FF24, CCM_CH0, 0);
                        eb_F168 = 0;
                        CC8_FE68 = T8_F052 + i;
                        _bfld(CCM5_FF24, CCM_CH0, 0x0E);
                        eb_F168 = 0x49;
                        if ((sint16)i >= 0 && (sint16)(CC8_FE68 - T8_F052) <= 0)
                            _bfld(eb_F168, 0x80, 0x80);
                        if (b_FD38_12) {
                            b_FD38_12 = 0;
                            if (i_FB71 <= 2)
                                i_FB71 = 2;
                            v_41523 = c_70A93 >> 1;
                        } else if (v_41523 == 0) {
                            fmon_fault_type = 8;
                            #pragma c166cc longbr EQ,UC
                            FLT_A(FLT_072, (const uint8 *)FD_f32C92_072, b_FDBA_8, v_41544, VSEL(~0x0100, ~0x0010))
                            #pragma c166cc longbr off
                        }
                    } else {
                        b_FD38_12 = 1;
                        if (b_FDA4_1) {
                            _bfld(CCM5_FF24, CCM_CH0, 0);
                            eb_F168 = 0;
                            PWMCON1_FF32_1 = 0;
                            PWMCON0_FF30_1 = 0;
                            CC8_FE68 = T8_F052 + i;
                            P7_FFD0_1 = 1;
                            _bfld(CCM5_FF24, CCM_CH0, 0x0E);
                            eb_F168 = 0x49;
                            if ((sint16)i >= 0 && (sint16)(CC8_FE68 - T8_F052) <= 0)
                                _bfld(eb_F168, 0x80, 0x80);
                        } else {
                            _bfld(CCM5_FF24, CCM_CH0, 0);
                            eb_F168 = 0;
                            PWMCON1_FF32_1 = 0;
                            PWMCON0_FF30_1 = 0;
                            CC8_FE68 = T8_F052 + i;
                            P7_FFD0_1 = 0;
                            _bfld(CCM5_FF24, CCM_CH0, 0x0E);
                            eb_F168 = 0x49;
                            if ((sint16)i >= 0 && (sint16)(CC8_FE68 - T8_F052) <= 0)
                                _bfld(eb_F168, 0x80, 0x80);
                        }
                    }
                }
            } else {
                if (e_F168 != 0) {
                    PWM_STOP_EX
                    x_E622 = cap_time32_t8(&T8_F052);
                }
                BANK_A(1).m_40A79 = BANK_A(1).m_40A81;
                s_FE32 = TO_FE3X(BANK_A(1).m_40A79);
            }
            if ((v_40966 == 1 || v_40966 == 2) && b_FDA2_4) {
                if (v_40217 == 0) {
                    if (vanos_cam_ctrl_en)
                        v_40950 = add_s16_sat(v_40950, (sint16)((sint16)sub_s8_sat(v_40212, v_40214) * (sint16)c_70B2E));
                } else
                    v_40217--;
            } else
                v_40217 = 3;
            if ((v_40AD4 == 1 || v_40AD4 == 2) && b_FDA4_4) {
                if (v_40218 == 0) {
                    if (vanos_cam_ctrl_en)
                        v_40ABE = add_s16_sat(v_40ABE, (sint16)((sint16)sub_s8_sat(v_40210, v_40211) * (sint16)c_70B2E));
                } else
                    v_40218--;
            } else
                v_40218 = 3;
        }
        break;
    }
end:
    if (b_FD38_15 || vanos_cam_ctrl_en) {
        i = add_u16_sat(add_u16_sat(c_70B0B, c_70B0A) >> 1, 0x93);
        v_40C0E = sub_u16_sat(sub_u16_sat(i, v_40970), v_40ADE);
        if (!b_FD3A_3)
            v_40C08 = sub_u16_sat(sub_u16_sat(i, v_40972), v_40AE0);
        else
            b_FD3A_3 = 0;
        vo_cor_calc();
    }
    vanos_cam_ctrl_en = 0;
    v_40930 = v_4092C;
    b_FDA2_6 = 0;
    v_40A9E = v_40A9A;
    b_FDA4_6 = 0;
}

extern uint16 f_5135C(uint32 x);
extern uint16 f_51BFE(uint16 a, uint16 b);
extern uint32 x_E590, x_E594, x_E59E, x_E5A2;
extern volatile uint8 i_FBDF;
extern bit b_FD28_4;

/* Compute intake VANOS target angle step when flt_crank_cam_sync is clear. */
void vanos_intake_target_step(void) /* 430069: 0x34BAA */
{
    uint16 x;
    if (!flt_crank_cam_sync) {
        if (b_FD28_4) {
#if SW_VERSION == 430069
            b_FD28_4 = 0;
#endif
            v_4092C = x_E594;
#pragma c166cc rfwantp
            x = f_51BFE(((uint16)i_FBDC << 4) + (f_5135C(x_E590) >> 12), v_4094A);
#pragma c166cc rfwantp off
            if (x > 0x03C0)
                x -= 0x03C0;
            if (x > 0x00FF)
                v_40973 = 0xFF;
            else
                v_40973 = (uint8)x;
        }
    } else {
        v_40973 = c_70B09;
    }
}

/* Compute exhaust VANOS target angle step when b_FDB2_3 is clear. */
void vanos_exhaust_target_step(void) /* 430069: 0x34C10 */
{
    uint16 x;
    if (!b_FDB2_3) {
        if (b_FD7C_5) {
            v_40A9A = x_E5A2;
#pragma c166cc rfwantp
            x = f_51BFE(v_40AB8, ((uint16)i_FBDF << 4) + (f_5135C(x_E59E) >> 12));
#pragma c166cc rfwantp off
            if (x > 0x03C0)
                x -= 0x03C0;
            if (x > 0x00FF)
                v_40AE1 = 0xFF;
            else
                v_40AE1 = (uint8)x;
        }
    } else {
        v_40AE1 = c_70B08;
    }
}
