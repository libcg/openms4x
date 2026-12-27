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
    sint8 cam_ad;
    union w16b m_40952, m_40954;
    sint16 vel_drift_ivvthpwm;
    uint16 m_40958;
    sint16 t_sum_ivvt, t_ctl_ivvt, t_ivvt, ivvt_dly_valve, t_ctl_ivvt_i;
    uint8 m_40964, m_40965, lv_ivvt_state_act, dly_ivvt, totz_vanos_gem, m_40969, m_4096A, m_4096B, m_4096C, m_4096D, m_4096E,
        m_4096F, cam_sp, m_40971, cam_av, cam_av_raw, m_40974, m_40975;
    uint8 m_40976[256];
    uint8 m_40A76, m_40A77, m_40A78, ivvtpwm, m_40A7A, m_40A7B, m_40A7C, m_40A7D, m_40A7E, t_cam_late_early, t_cam_early_late,
        m_40A81, m_40A82, m_40A83, m_40A84;
    uint8 m_40A85[6];
    uint8 m_40A8B, m_40A8C, m_40A8D, m_40A8E, t_add_min_adh;
    sint8 cam_dif_ctl, cam_dif, cam_sp_dif;
    uint8 cam_sp_add_ch_2_is, m_40A94;
    sint8 cam_dif_thick;
};
struct camctl_cal {
    uint16 m_0, m_2, m_4;
    const uint8 *m_6, *m_8, *m_A;
    uint8 *m_C;
    uint32 t_E, t_12, t_16, t_1A, t_1E, t_22, t_26;
};

/* far calibration tables */
/* mul_u16_sat (069 0x51840) has no 037 counterpart under that name; 037 calls f37_2DDA0 (as functions.c) */
#if SW_GEN >= 430055
#define MUL_U16_SAT mul_u16_sat
#else
#define MUL_U16_SAT f37_2DDA0
#endif

/* near calibration tables and fault definitions */

extern const uint8 c_ivvthpwm_ad_ofs_ex; /* 430069: 0x70E2C */
extern const uint8 c_cam_ini_ex; /* 430069: 0x70B08 */
extern const uint8 c_cam_ini_in; /* 430069: 0x70B09 */
extern const uint8 c_cam_op_in; /* 430069: 0x70B0B */
extern const uint8 c_ivvtpwm_adc_ex; /* 430069: 0x70BB0 */
extern const uint8 c_ivvtpwm_adc_in; /* 430069: 0x70BB1 */
extern const uint8 c_ivvtpwm_rtd_ex; /* 430069: 0x70BB2 */
extern const uint8 c_ivvtpwm_rtd_in; /* 430069: 0x70BB3 */
extern const uint8 c_6CA66;
extern const uint8 c_abc_inc_ad_mec_ref_ivvt; /* 430069: 0x70A38 */
extern const uint8 c_abc_max_ad_mec_ref_ivvt; /* 430069: 0x70A7D */
extern const uint8 c_cam_adj_rng_max_ex; /* 430069: 0x70AFF */
extern const uint8 c_cam_adj_rng_max_in; /* 430069: 0x70B00 */
extern const uint8 c_cam_grd_ad_max; /* 430069: 0x70B03 */
extern const uint8 c_cam_grd_max_st; /* 430069: 0x70B04 */
extern const uint8 c_cam_hys_ad_ivvt; /* 430069: 0x70B05 */
extern const uint8 c_cam_hys_ref; /* 430069: 0x70B07 */
extern const uint8 c_cam_sp_dif_max; /* 430069: 0x70B0C */
extern const uint8 c_crlc_cam_ad_ivvt; /* 430069: 0x70B2E */
extern const uint8 c_crlc_cam_ad_st_ivvt; /* 430069: 0x70B2F */
extern const uint8 c_crlc_ref_ivvt; /* 430069: 0x70B37 */
extern const uint8 c_fac_cam_sp_pl_cat_var; /* 430069: 0x70B53 */
extern const uint8 c_fac_ivvt_ch_2_red; /* 430069: 0x70B6F */
extern const uint8 c_hys_ini_ivvt; /* 430069: 0x70B95 */
extern const uint8 c_n_cam_ad_max; /* 430069: 0x70BE2 */
extern const uint8 c_t_cam_sp_lgrd; /* 430069: 0x70C75 */
extern const uint8 c_t_cam_sp_lgrd_cat; /* 430069: 0x70C76 */
extern const uint8 c_t_cam_sp_lgrd_ch_2; /* 430069: 0x70C77 */
extern const uint8 c_t_is_ivvt_ch_2_red; /* 430069: 0x70C9A */
extern const uint8 c_toil_hys_ivvt; /* 430069: 0x70D55 */
extern const uint8 c_vb_max_ivvt; /* 430069: 0x70D87 */
extern const uint8 c_vb_min_ivvt; /* 430069: 0x70D8A */
#if SW_GEN < 430055
extern const uint8 c_pvs_grd_min_dri_aj; /* 430069: 0x70C47 */
#endif
extern const sint8 c_cor_cam_ex_ref; /* 430069: 0x70E24 */
extern const sint8 c_cor_cam_in_ref; /* 430069: 0x70E25 */
extern const uint16 c_acr_diag_ivvt_t_ex_hld_pos; /* 430069: 0x700BC */
extern const uint16 c_acr_diag_ivvt_t_in_hld_pos; /* 430069: 0x700BE */
extern const uint16 c_cam_sp_in_isapwm_min_lgrd; /* 430069: 0x700CE */
#if SW_GEN >= 430055
extern const uint8 c_toil_min_ivvt_at; /* 430069: 0x70D5B */
extern const uint8 c_toil_min_ivvt_mt; /* 430069: 0x70D5C */
#endif

extern uint8 v_40A8D, v_40BFB, v_4020F, i_FB70, i_FB71;
extern sint8 cam_sp_add_in_ch_2_is; /* 430069: 0x40A93 */
extern sint8 cam_sp_add_ex_ch_2_is; /* 430069: 0x40C01 */
extern sint8 v_40216;
extern uint8 sum_cam_ad_ex; /* 430069: 0x40219 */
extern uint8 sum_cam_ad_in; /* 430069: 0x4021A */
extern uint8 v_40210, v_40211, v_40212, v_40213, v_40214, v_40215, v_40217, v_40218, v_4021B;
extern uint16 t_ctl_ivvt_ex; /* 430069: 0x40ACA */
extern uint16 t_ivvt_ex; /* 430069: 0x40ACC */
extern uint16 vel_drift_ivvthpwm_ex; /* 430069: 0x40AC4 */
extern uint16 t_ctl_ivvt_in; /* 430069: 0x4095C */
extern uint16 t_ivvt_in; /* 430069: 0x4095E */
extern uint16 vel_drift_ivvthpwm_in; /* 430069: 0x40956 */
extern uint16 vo; /* 430069: 0x40C08 */
extern uint16 vo_sp; /* 430069: 0x40C0E */
extern uint16 v_40AB8, v_40C10, v_40C12, v_40C14;
extern uint16 v_4093C, v_4093E, v_40944, v_4094C, v_4094E, v_40950, v_40AAA, v_40AAC, v_40ABA, v_40ABC, v_40ABE;
extern uint16 ivvt_dly_valve_in; /* 430069: 0x40960 */
extern uint16 ivvt_dly_valve_ex; /* 430069: 0x40ACE */
extern uint16 v_40952, v_40954, v_40AC0, v_40AC2, v_40AB2;
extern uint8 v_41514, v_41538, v_41520, v_41544;
extern sint16 t_sum_ivvt_in; /* 430069: 0x4095A */
extern sint16 t_sum_ivvt_ex; /* 430069: 0x40AC8 */

extern uint8 cam_dif_ex; /* 430069: 0x40BFF */
extern uint8 cam_sp_dif_ex; /* 430069: 0x40C00 */
extern uint8 cam_sp_ex; /* 430069: 0x40ADE */
extern uint8 cam_sp_in; /* 430069: 0x40970 */
extern uint8 cam_dif_in; /* 430069: 0x40A91 */
extern uint8 cam_sp_dif_in; /* 430069: 0x40A92 */
extern uint8 v_40ADD, v_40AE2, v_4096F, v_40974;
extern uint8 ivvtpwm_in; /* 430069: 0x40A79 */
extern uint8 ivvtpwm_ex; /* 430069: 0x40BE7 */
extern uint8 v_40A78, v_40A81, v_40BE6, v_40BEF, v_40A82;
extern uint8 lv_ivvt_state_act_in; /* 430069: 0x40966 */
extern uint8 dly_ivvt_in; /* 430069: 0x40967 */
extern uint8 cam_av_in_raw; /* 430069: 0x40973 */
extern uint8 t_add_min_adh_in; /* 430069: 0x40A8F */
extern uint8 v_40964, v_40965, v_40969, v_4096A, v_40971, v_40975, v_40A8B, v_40A8C;
extern sint8 v_40A94;
extern uint8 lv_ivvt_state_act_ex; /* 430069: 0x40AD4 */
extern uint8 dly_ivvt_ex; /* 430069: 0x40AD5 */
extern uint8 cam_av_ex_raw; /* 430069: 0x40AE1 */
extern uint8 t_add_min_adh_ex; /* 430069: 0x40BFD */
extern uint8 v_40AD2, v_40AD3, v_40AD7, v_40AD8, v_40ADF, v_40AE3, v_40BF9, v_40BFA;
extern sint8 v_40C02;
extern uint8 v_40A7B, v_40A7C, v_40A7D, v_40A7E, v_40BE9, v_40BEA, v_40BEB, v_40BEC;
extern uint8 cam_clc_wout_dly_in; /* 430069: 0x40953 */
extern uint8 cam_clc_in; /* 430069: 0x40955 */
extern uint8 cam_clc_wout_dly_ex; /* 430069: 0x40AC1 */
extern uint8 cam_clc_ex; /* 430069: 0x40AC3 */
extern uint32 v_4092C, v_40930, v_40A9A, v_40A9E, v_40938, v_40AA6, v_40C16;
extern uint32 x_E61E, x_E622;
extern uint8 x_E329, x_E33B;

extern bit b_FD3A_6, b_FD3A_7, b_FD3A_8, b_FD3A_9, b_FD3A_10;
extern bit b_FDA2_1, b_FDA2_4, b_FDA2_6, b_FDA2_7, b_FDA2_12;
extern bit b_FDA4_1, b_FDA4_4, b_FDA4_6, b_FDA4_7, b_FDA4_12;
extern volatile uint16 CC6_FE62, CC8_FE68;
extern volatile uint16 T3IC_FF62, T6IC_FF68;

extern uint16 abs_s16_to_u16(sint16 x);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern uint8 add_u8_sat(uint8 a, uint8 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 clamp_s16(sint16 x, sint16 lo, sint16 hi);
extern uint8 tab_dcurve_b_u8(uint16 t, uint16 x);
extern void camctl_position_ctrl(struct camctl_rec *p, const struct camctl_cal *c, uint16 *f);
extern void fmon_report(uint8 *a, const uint8 *b);
extern struct camctl_rec v_40928, v_40A96;

#define IGN_SCALE  0x0753
#define TO_FE3X(v) (((uint32)((uint16)(v) << 8) * IGN_SCALE) >> 16)

#if SW_GEN >= 430055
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
    BANK_A(0).m_40A78 = c_ivvtpwm_rtd_in; \
    if (!b_FD8E_8) \
        BANK_A(0).ivvtpwm = mul_hi_shr7_u8(BANK_A(0).m_40A78, v_4020F); \
    else \
        BANK_A(0).ivvtpwm = BANK_A(0).m_40A81; \
    s_FE30 = TO_FE3X(BANK_A(0).ivvtpwm); \
    ATOM1 \
    _bfld(ivvt_in_flags, 0x07, 0x02);
#define DUTY_EX \
    BANK_A(1).m_40A78 = c_ivvtpwm_adc_ex; \
    if (!b_FD8E_9) \
        BANK_A(1).ivvtpwm = mul_hi_shr7_u8(BANK_A(1).m_40A78, v_4020F); \
    else \
        BANK_A(1).ivvtpwm = BANK_A(1).m_40A81; \
    s_FE32 = TO_FE3X(BANK_A(1).ivvtpwm); \
    ATOM1 \
    _bfld(ivvt_ex_flags, 0x07, 0x02);


#define RESET_BANKS \
    PWM_STOP_IN \
    DUTY_IN \
    PWM_STOP_EX \
    DUTY_EX \
    BANK_A(0).t_sum_ivvt = 0; \
    BANK_A(0).t_ctl_ivvt = 0; \
    BANK_A(0).t_ivvt = 0; \
    BANK_A(0).cam_sp = c_cam_ini_in; \
    BANK_A(0).m_4096F = c_cam_ini_in; \
    BANK_A(0).cam_dif = 0; \
    BANK_A(0).m_40974 = 0; \
    BANK_A(0).cam_av = c_cam_ini_in; \
    BANK_A(0).cam_sp_dif = 0; \
    BANK_A(0).vel_drift_ivvthpwm = 0; \
    ivvt_in_flags = 0; \
    v_4094A = c_cor_cam_in_ref + 0x0200; \
    cam_grd_in = 0; \
    t_sum_ivvt_ex = 0; \
    t_ctl_ivvt_ex = 0; \
    t_ivvt_ex = 0; \
    v_40ADD = c_cam_ini_ex; \
    cam_dif_ex = 0; \
    v_40AE2 = 0; \
    cam_sp_dif_ex = 0; \
    vel_drift_ivvthpwm_ex = 0; \
    cam_sp_ex = c_cam_ini_ex; \
    cam_av_ex = c_cam_ini_ex; \
    ivvt_ex_flags = 0; \
    BANK_A(0).m_40AB8 = c_cor_cam_ex_ref + 0x0558; \
    cam_grd_ex = 0; \
    lv_ivvt_act = 0;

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
        fmon_report_tstinit(FMON_REC(n), def, c_abc_inc_ad_mec_ref_ivvt, c_abc_max_ad_mec_ref_ivvt); \
        flag = fmon_fault_active; \
        if (st & FMON_ST_TESTED) \
            v_410E8 &= mask; \
    } else \
        fmon_fault_type = 0;


inline bit any2(bit a, bit b) { return a || b; }

/* Initialize VANOS bank-A control state and bitfields. */
void vanos_bank_a_ctrl_init(void) /* 430069: 0x32C92 */
{
    uint16 i;
#if SW_GEN >= 430055
    uint8 lim;
#endif

    BANK_A(0).m_40A82 = c_6CA66;
    _bfld(ivvt_in_flags, 0x0C00, 0);
    ATOM1
    _bfld(ivvt_in_flags, 0x0090, 0);
    v_40A8D = 0;
    BANK_A(1).m_40A82 = c_ivvthpwm_ad_ofs_ex;
    _bfld(ivvt_ex_flags, 0x0C00, 0);
    ATOM1
    _bfld(ivvt_ex_flags, 0x0090, 0);
    v_40BFB = 0;

    if (flt_tps_plaus || flt_crank_cam_sync || b_FDBA_3 || b_FDBA_5 || b_FDBA_4 || b_FDB2_3 || b_FDBA_6 || b_FDBA_8 || b_FDBA_7
        || flt_crank_sensor || b_FDBA_0 || b_FDAC_10) {
        if (vanos_bank_a_state != 3) {
            i = sub_s8_sat(BANK_A(0).cam_sp, c_cam_ini_in);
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
            t_sum_ivvt_ex = 0;
            t_ctl_ivvt_ex = 0;
            t_ivvt_ex = 0;
            v_40ADD = c_cam_ini_ex;
            cam_dif_ex = 0;
            v_40AE2 = 0;
            cam_sp_dif_ex = 0;
            vel_drift_ivvthpwm_ex = 0;
            cam_sp_ex = c_cam_ini_ex;
            cam_av_ex = c_cam_ini_ex;
            ivvt_ex_flags = 0;
            BANK_A(0).m_40AB8 = c_cor_cam_ex_ref + 0x0558;
            cam_grd_ex = 0;
            BANK_A(0).t_sum_ivvt = 0;
            BANK_A(0).t_ctl_ivvt = 0;
            BANK_A(0).t_ivvt = 0;
            BANK_A(0).cam_sp = c_cam_ini_in;
            BANK_A(0).m_4096F = c_cam_ini_in;
            BANK_A(0).cam_dif = 0;
            BANK_A(0).m_40974 = 0;
            BANK_A(0).cam_av = c_cam_ini_in;
            BANK_A(0).cam_sp_dif = 0;
            BANK_A(0).vel_drift_ivvthpwm = 0;
            ivvt_in_flags = 0;
            v_4094A = c_cor_cam_in_ref + 0x0200;
            cam_grd_in = 0;
            vanos_cam_ctrl_en = 0;
            PWM_STOP_IN
            DUTY_IN
            PWM_STOP_EX
            DUTY_EX
            vo = sub_u16_sat(sub_u16_sat(add_u16_sat(add_u16_sat(c_cam_op_in, c_cam_op_ex) >> 1, 0x93), c_cam_ini_in), c_cam_ini_ex);
            vo_cor_calc();
        }
        goto end;
    }

#if SW_GEN >= 430055
    if (cfg_trans_auto)
        lim = c_toil_min_ivvt_at;
    else
        lim = c_toil_min_ivvt_mt;
#endif
    switch (vanos_bank_a_state) {
    case 0:
#if SW_GEN >= 430055
        if (!opst_start && b_FD3A_1 && v_40153 == 0 && lim <= toil && vb_adc_raw >= c_vb_min_ivvt && vb_adc_raw <= c_vb_max_ivvt) {
#else
        if (!opst_start && b_FD3A_1 && v_40153 == 0 && toil >= c_pvs_grd_min_dri_aj && vb_adc_raw >= c_vb_min_ivvt && vb_adc_raw <= c_vb_max_ivvt) {
#endif
            vanos_bank_a_state = 1;
            tab_axis_x_u8_idx(ldpm_toil_3, toil);
            sum_cam_ad_in = tab_curve_u8_idx(id_sum_cam_ad__toil);
            sum_cam_ad_ex = sum_cam_ad_in;
            v_4021B = 0;
        } else if (vanos_cam_ctrl_en & lv_ivvt_act) {
            cam_av_in = clamp_s16(cam_av_in_raw + v_40958, 0, 0xFF);
            v_40974 = abs_s16_to_u16((sint8)(cam_dif_in = sub_s8_sat(cam_sp_in, cam_av_in)));
            cam_av_ex = clamp_s16(cam_av_ex_raw + v_40AC6, 0, 0xFF);
            v_40AE2 = abs_s16_to_u16((sint8)(cam_dif_ex = sub_s8_sat(cam_sp_ex, cam_av_ex)));
        }
        break;
    case 1:
#if SW_GEN >= 430055
        if (sub_u8_sat(lim, c_toil_hys_ivvt) > toil || vb_adc_raw < c_vb_min_ivvt || vb_adc_raw > c_vb_max_ivvt) {
#else
        if (sub_u8_sat(c_pvs_grd_min_dri_aj, c_toil_hys_ivvt) > toil || vb_adc_raw < c_vb_min_ivvt || vb_adc_raw > c_vb_max_ivvt) {
#endif
            vanos_bank_a_state = 0;
            vanos_cam_ctrl_en = 0;
            RESET_BANKS
        } else if ((((n_32 > c_n_cam_ad_max) && b_FD3A_4 && b_FD3A_5) || (sum_cam_ad_in == 0 && sum_cam_ad_ex == 0))
                   && sub_u8_sat(tab_dcurve_b_u8(NT_f32C92_DCURVE, n_32), c_toil_hys_ivvt) > toil) {
            vanos_bank_a_state = 2;
            t_add_min_adh_in = 0;
            t_add_min_adh_ex = 0;
            b_FD3A_7 = 0;
            b_FD3A_8 = 0;
            b_FD3A_10 = 0;
            v_40216 = 0;
            v_40C02 = 0;
            v_40A94 = 0;
            v_40C14 = main_loop_tick;
            b_FD3A_9 = 0;
            tab_axis_x_u8(ldp_vb__fac_ivvtpwm_vb, vb_adc_raw);
            v_4020F = tab_curve_u8(ip_fac_ivvtpwm_vb__vb);
            tab_axis_x_u8(ldpm_tmag_1, tmag);
            tab_axis_y_u8(ldp_vb__ivvthpwm, vb_adc_raw);
            BANK_A(0).ivvtpwm = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(ip_ivvthpwm__tmag__vb), (sint8)BANK_A(0).m_40A82), (sint8)(v_40A85[i_FB6B] - 0x80));
            s_FE30 = TO_FE3X(BANK_A(0).ivvtpwm);
            BANK_A(1).ivvtpwm = add_u8_s16_sat(add_u8_s16_sat(tab_map_u8(ip_ivvthpwm__tmag__vb), (sint8)BANK_A(1).m_40A82), (sint8)(v_40BF3[i_FB6B] - 0x80));
            s_FE32 = TO_FE3X(BANK_A(1).ivvtpwm);
            v_4021B = 0;
            lv_ivvt_state_act_in = 0;
            lv_ivvt_state_act_ex = 0;
            v_4093E = main_loop_tick;
            v_40AAC = main_loop_tick;
            v_40A8B = cam_av_in;
            v_40A8C = 0;
            v_40944 = 0;
            v_40952 = (uint16)cam_sp_in << 8;
            v_40971 = cam_sp_in;
            v_40954 = (uint16)cam_sp_in << 8;
            dly_ivvt_in = 0xFF;
            ivvt_dly_valve_in = 0x8001;
            v_40BF9 = cam_av_ex;
            v_40BFA = 0;
            v_40AB2 = 0;
            v_40AC0 = (uint16)cam_sp_ex << 8;
            v_40ADF = cam_sp_ex;
            v_40AC2 = (uint16)cam_sp_ex << 8;
            dly_ivvt_ex = 0xFF;
            ivvt_dly_valve_ex = 0x8001;
            b_FDA2_12 = 1;
            b_FDA4_12 = 1;
            b_FD38_13 = 1;
            b_FD38_12 = 1;
            v_40975 = 0;
            v_40AE3 = 0;
            i = 0x100;
            do {
                --i;
                v_40928.m_40976[i] = cam_sp_in;
                v_40A96.m_40976[i] = cam_sp_ex;
            } while (i != 0);
            lv_ivvt_act = 1;
            FLT_A(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, MASK_NOT_0010)
            FLT_A(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, MASK_NOT_0080)
            v_40964 = c_cam_ini_in - c_cam_hys_ad_ivvt;
            v_40965 = c_cam_ini_in - c_cam_adj_rng_max_in + c_cam_hys_ad_ivvt;
            v_40AD2 = c_cam_ini_ex - c_cam_hys_ad_ivvt;
            v_40AD3 = c_cam_ini_ex - c_cam_adj_rng_max_ex + c_cam_hys_ad_ivvt;
        } else {
            if (v_4021B >= 2) {
                if (n_32 <= c_n_cam_ad_max) {
                    cam_grd_in = cam_av_in_raw - v_40214;
                    if ((uint8)abs_s16_to_u16(cam_grd_in) < c_cam_grd_max_st) {
                        lv_cam_grd_in = 1;
                        if (vanos_cam_ctrl_en) {
                            if (sum_cam_ad_in > 0) {
                                v_40C0C = lerp_u16(v_40C0C, (uint16)cam_av_in_raw << 8, (uint16)c_crlc_ref_ivvt << 8);
                                v_40958 = c_cam_ini_in - (uint16)v_40C0D;
                                if (sub_u8_sat(c_cam_ini_in, c_cam_hys_ref) <= v_40C0D && add_u8_sat(c_cam_ini_in, c_cam_hys_ref) >= v_40C0D) {
                                    FLT_A4(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, MASK_NOT_0010)
                                } else {
                                    if (abs_s16_to_u16(v_40958) > c_hys_ini_ivvt) {
                                        fmon_fault_type = 8;
                                        FLT_A4(FLT_068, (const uint8 *)FD_f32C92_068, b_FDBA_4, v_41514, MASK_NOT_0010)
                                    }
                                    if (cam_av_in_raw > c_cam_ini_in)
                                        v_40958 = -c_cam_hys_ref;
                                    else
                                        v_40958 = c_cam_hys_ref;
                                }
                                if (!b_FDBA_4) {
                                    if ((sint16)v_40950 < -0x7F00)
                                        v_40950 = 0x8100;
                                    v_40950 = add_s16_sat(v_40950, (sint16)((sint16)add_s8_sat(sub_s8_sat(cam_av_in_raw, v_40212), (sint8)-cam_ad_in) * (sint16)c_crlc_cam_ad_st_ivvt));
                                    sum_cam_ad_in--;
                                    if (sum_cam_ad_in == 0)
                                        b_FD3A_4 = 1;
                                }
                            }
                            if (!b_FDBA_4) {
                                cam_av_in = clamp_s16(cam_av_in_raw + v_40958, 0, 0xFF);
                                v_40974 = abs_s16_to_u16((sint8)(cam_dif_in = sub_s8_sat(cam_sp_in, cam_av_in)));
                            }
                        }
                    }
                    cam_grd_ex = v_40211 - (uint16)cam_av_ex_raw;
                    if ((uint8)abs_s16_to_u16(cam_grd_ex) < c_cam_grd_max_st) {
                        lv_cam_grd_ex = 1;
                        if (vanos_cam_ctrl_en) {
                            if (sum_cam_ad_ex > 0) {
                                v_40C0A = lerp_u16(v_40C0A, (uint16)cam_av_ex_raw << 8, (uint16)c_crlc_ref_ivvt << 8);
                                v_40AC6 = c_cam_ini_ex - (uint16)v_40C0B;
                                if (sub_u8_sat(c_cam_ini_ex, c_cam_hys_ref) <= v_40C0B && add_u8_sat(c_cam_ini_ex, c_cam_hys_ref) >= v_40C0B) {
                                    FLT_A4(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, MASK_NOT_0080)
                                } else {
                                    if (abs_s16_to_u16(v_40AC6) > c_hys_ini_ivvt) {
                                        fmon_fault_type = 8;
                                        FLT_A4(FLT_071, (const uint8 *)FD_f32C92_071, b_FDBA_7, v_41538, MASK_NOT_0080)
                                    }
                                    if (cam_av_ex_raw > c_cam_ini_ex)
                                        v_40AC6 = -c_cam_hys_ref;
                                    else
                                        v_40AC6 = c_cam_hys_ref;
                                }
                                if (!b_FDBA_7) {
                                    if ((sint16)v_40ABE < -0x7F00)
                                        v_40ABE = 0x8100;
                                    v_40ABE = add_s16_sat(v_40ABE, (sint16)((sint16)add_s8_sat(sub_s8_sat(cam_av_ex_raw, v_40210), (sint8)-cam_ad_ex) * (sint16)c_crlc_cam_ad_st_ivvt));
                                    sum_cam_ad_ex--;
                                    if (sum_cam_ad_ex == 0)
                                        b_FD3A_5 = 1;
                                }
                            }
                            if (!b_FDBA_7) {
                                cam_av_ex = clamp_s16(cam_av_ex_raw + v_40AC6, 0, 0xFF);
                                v_40AE2 = abs_s16_to_u16((sint8)(cam_dif_ex = sub_s8_sat(cam_sp_ex, cam_av_ex)));
                            }
                        }
                    }
                }
            } else {
                v_4021B++;
            }
            v_40214 = v_40212;
            v_40212 = cam_av_in_raw;
            v_40211 = v_40210;
            v_40210 = cam_av_ex_raw;
        }
        break;
    case 2:
#if SW_GEN >= 430055
        if (sub_u8_sat(lim, c_toil_hys_ivvt) > toil || vb_adc_raw > c_vb_max_ivvt || vb_adc_raw < c_vb_min_ivvt) {
#else
        if (sub_u8_sat(c_pvs_grd_min_dri_aj, c_toil_hys_ivvt) > toil || vb_adc_raw > c_vb_max_ivvt || vb_adc_raw < c_vb_min_ivvt) {
#endif
            vanos_bank_a_state = 0;
            vanos_cam_ctrl_en = 0;
            RESET_BANKS
        } else if (tab_dcurve_b_u8(NT_f32C92_DCURVE, n_32) < toil) {
            vanos_bank_a_state = 1;
            cam_sp_in = c_cam_ini_in;
            ivvt_in_flags = 0;
            v_40926 = 0x8000;
            cam_sp_ex = c_cam_ini_ex;
            ivvt_ex_flags = 0;
            x_E3FA = 0;
            PWM_STOP_IN
            DUTY_IN
            PWM_STOP_EX
            DUTY_EX
            v_4021B = 0;
            lv_ivvt_act = 0;
        } else {
            if (opst_idle) {
                tab_axis_x_u16(ldpm_n_13, n_engine);
                tab_axis_y_u16(ldpm_maf_ivvt_1, maf_ivvt);
                v_40215 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_in_is__n__maf_iv), tab_map_u8(ip_cam_sp_tco_2_in_is__n__maf_iv), v_40207);
                v_40213 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_ex_is__n__maf_iv), tab_map_u8(ip_cam_sp_tco_2_ex_is__n__maf_iv), v_40206);
                if (b_FD30_5) {
                    v_40215 = add_u8_s16_sat(v_40215, (sint8)(cam_sp_in_lgrd - 0x80));
                    b_FD30_5 = 0;
                } else {
                    v_40C10 = (uint16)tab_dmap_bb_u8(NT_f32C92_DMAP1, v_4086F, maf_high_byte) << 8;
                    if (absdiff_u16(v_40C10, v_40C1A) < c_cam_sp_in_isapwm_min_lgrd)
                        v_40C1A = v_40C10;
                    else if (v_40C10 < v_40C1A)
                        v_40C1A = sub_u16_sat(v_40C1A, c_cam_sp_in_isapwm_min_lgrd);
                    else
                        v_40C1A = add_u16_sat(v_40C1A, c_cam_sp_in_isapwm_min_lgrd);
                    v_40215 = add_u8_s16_sat(v_40215, (sint8)(cam_sp_in_lgrd - 0x80));
                }
            } else {
                tab_axis_x_u16(ldpm_n_5, n_engine);
                if (pvs_above_ivvt_full_load_threshold) {
                    v_40215 = lerp_u8_q5(tab_curve_u8(ip_cam_sp_tco_1_in_fl__n), tab_curve_u8(ip_cam_sp_tco_2_in_fl__n), v_40209);
                    v_40213 = lerp_u8_q5(tab_curve_u8(ip_cam_sp_tco_1_ex_fl__n), tab_curve_u8(ip_cam_sp_tco_2_ex_fl__n), v_40208);
                } else {
                    tab_axis_y_u16(ldpm_maf_ivvt_2, maf_ivvt);
                    if (flag_eol_mode_active) {
                        v_40215 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_in_pl__n__maf_iv), tab_map_u8(ip_cam_sp_tco_2_in_pl__n__maf_iv), v_40209);
                        v_40213 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_ex_pl__n__maf_iv), tab_map_u8(ip_cam_sp_tco_2_ex_pl__n__maf_iv), v_40208);
                    } else {
                        v_40215 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_in_pl__n__maf_iv), (uint16)(uint8)(c_cam_ini_in - ((uint16)((c_cam_ini_in - tab_map_u8(ip_cam_sp_tco_2_in_pl__n__maf_iv)) * c_fac_cam_sp_pl_cat_var) >> 8)), v_40209);
                        v_40213 = lerp_u8_q5(tab_map_u8(ip_cam_sp_tco_1_ex_pl__n__maf_iv), (uint16)(uint8)(c_cam_ini_ex - ((uint16)((c_cam_ini_ex - tab_map_u8(ip_cam_sp_tco_2_ex_pl__n__maf_iv)) * c_fac_cam_sp_pl_cat_var) >> 8)), v_40208);
                    }
                    if (b_FD52_13) {
                        if (flag_at_in_gear) {
                            v_40216 = mul_s16_shr8_s8(v_4020C, tab_dmap_bb_u8(NT_f32C92_DMAP2, n_32, x_E329));
                            v_40213 = add_u8_s16_sat(v_40213, v_40216);
                            v_40C12 = main_loop_tick;
                            b_FD3A_10 = 1;
                        } else
                            b_FD3A_10 = 0;
                    } else if (b_FD3A_10) {
                        if (v_40216 != 0) {
                            while ((uint16)(main_loop_tick - v_40C12) >= c_t_cam_sp_lgrd_cat && v_40216 != 0) {
                                v_40C12 += c_t_cam_sp_lgrd_cat;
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
                if (vehicle_speed_u8 > c_vs_max_ch_2_intr || flag_at_in_gear || (uint16)(main_loop_tick - v_40C14) > (uint16)c_t_is_ivvt_ch_2_red * 100)
                    b_FD3A_9 = 1;
            }
            if (!lv_ch_2_intr && b_FD52_10 && b_FD3A_2) {
                lv_ch_2_ivvt = 1;
                if (!b_FD3A_9)
                    i = cam_sp_add_in_ch_2_is;
                else
                    i = mul_s16_shr8_s8(cam_sp_add_in_ch_2_is, c_fac_ivvt_ch_2_red);
                if (!b_FD3A_7) {
                    v_4094E = main_loop_tick;
                    b_FD3A_7 = 1;
                }
                if ((sint8)i != v_40A94) {
                    while ((uint16)(main_loop_tick - v_4094E) >= c_t_cam_sp_lgrd_ch_2 && (sint8)i != v_40A94) {
                        v_4094E += c_t_cam_sp_lgrd_ch_2;
                        if ((sint8)i > (sint8)(sint16)v_40A94)
                            v_40A94++;
                        else
                            v_40A94--;
                    }
                } else
                    v_4094E = main_loop_tick;
                v_40215 = add_u8_s16_sat(v_40215, v_40A94);
                if (!b_FD3A_9)
                    i = -cam_sp_add_ex_ch_2_is;
                else
                    i = mul_s16_shr8_s8((sint8)-cam_sp_add_ex_ch_2_is, c_fac_ivvt_ch_2_red);
                if (!b_FD3A_8) {
                    v_40ABC = main_loop_tick;
                    b_FD3A_8 = 1;
                }
                if ((sint8)i != v_40C02) {
                    while ((uint16)(main_loop_tick - v_40ABC) >= c_t_cam_sp_lgrd_ch_2 && (sint8)i != v_40C02) {
                        v_40ABC += c_t_cam_sp_lgrd_ch_2;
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
                        while ((uint16)(main_loop_tick - v_4094E) >= c_t_cam_sp_lgrd_ch_2 && v_40A94 != 0) {
                            v_4094E += c_t_cam_sp_lgrd_ch_2;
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
                        while ((uint16)(main_loop_tick - v_40ABC) >= c_t_cam_sp_lgrd_ch_2 && v_40C02 != 0) {
                            v_40ABC += c_t_cam_sp_lgrd_ch_2;
                            if (v_40C02 < 0)
                                v_40C02 = v_40C02 + 1;
                            else
                                v_40C02--;
                        }
                    } else
                        b_FD3A_8 = 0;
                    v_40213 = add_u8_s16_sat(v_40213, v_40C02);
                }
                lv_ch_2_ivvt = any2(b_FD3A_7, b_FD3A_8);
            }
            if (b_FD8E_6 || b_FDA2_15 || b_FDA2_13) {
                if (b_FDA2_13) {
                    switch (v_40A7B) {
                    case 0:
                        v_40A7C = v_40A7D;
                        v_40A7B = 1;
                        break;
                    case 2:
                        if ((uint16)(main_loop_tick - v_4093C) > c_acr_diag_ivvt_t_in_hld_pos) {
                            v_40A7C = v_40A7E;
                            v_4093C = main_loop_tick;
                            v_40A7B = 3;
                        }
                        break;
                    case 4:
                        if ((uint16)(main_loop_tick - v_4093C) > c_acr_diag_ivvt_t_in_hld_pos) {
                            v_40A7C = v_40A7D;
                            v_4093C = main_loop_tick;
                            v_40A7B = 5;
                        }
                        break;
                    }
                }
                v_40971 = v_40A7C;
                v_40971 = clamp_u16_bounds(v_40971, (uint8)(c_cam_ini_in - c_cam_adj_rng_max_in), c_cam_ini_in);
            } else {
                v_40215 = add_u8_s16_sat(v_40215, cam_sp_as_in);
                v_40215 = clamp_u16_bounds(v_40215, (uint8)(c_cam_ini_in - c_cam_adj_rng_max_in), c_cam_ini_in);
                if (b_FDA2_12) {
                    while ((uint16)(main_loop_tick - v_4093E) >= c_t_cam_sp_lgrd) {
                        v_4093E += c_t_cam_sp_lgrd;
                        v_4096F--;
                        if (v_4096F <= v_40215) {
                            b_FDA2_12 = 0;
                            v_4096F = v_40215;
                            break;
                        }
                    }
                    v_40215 = v_4096F;
                }
                if (lv_ivvt_state_act_in == 3)
                    v_40971 = v_40215;
                else if ((uint8)abs_s16_to_u16((sint8)sub_s8_sat(v_40215, v_40971)) > c_cam_sp_dif_max) {
                    v_40971 = v_40215;
                    if (cam_clc_wout_dly_in == cam_clc_in)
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
                        if ((uint16)(main_loop_tick - v_40AAA) > c_acr_diag_ivvt_t_ex_hld_pos) {
                            v_40BEA = v_40BEC;
                            v_40AAA = main_loop_tick;
                            v_40BE9 = 3;
                        }
                        break;
                    case 4:
                        if ((uint16)(main_loop_tick - v_40AAA) > c_acr_diag_ivvt_t_ex_hld_pos) {
                            v_40BEA = v_40BEB;
                            v_40AAA = main_loop_tick;
                            v_40BE9 = 5;
                        }
                        break;
                    }
                }
                v_40ADF = v_40BEA;
                v_40ADF = clamp_u16_bounds(v_40ADF, (uint8)(c_cam_ini_ex - c_cam_adj_rng_max_ex), c_cam_ini_ex);
            } else {
                v_40213 = add_u8_s16_sat(v_40213, cam_sp_as_ex);
                v_40213 = clamp_u16_bounds(v_40213, (uint8)(c_cam_ini_ex - c_cam_adj_rng_max_ex), c_cam_ini_ex);
                if (b_FDA4_12) {
                    while ((uint16)(main_loop_tick - v_40AAC) >= c_t_cam_sp_lgrd) {
                        v_40AAC += c_t_cam_sp_lgrd;
                        v_40ADD--;
                        if (v_40ADD <= v_40213) {
                            b_FDA4_12 = 0;
                            v_40ADD = v_40213;
                            break;
                        }
                    }
                    v_40213 = v_40ADD;
                }
                if (lv_ivvt_state_act_ex == 3)
                    v_40ADF = v_40213;
                else if ((uint8)abs_s16_to_u16((sint8)sub_s8_sat(v_40213, v_40ADF)) > c_cam_sp_dif_max) {
                    v_40ADF = v_40213;
                    if (cam_clc_wout_dly_ex == cam_clc_ex)
                        v_40BFB |= 1;
                }
            }
            tab_axis_x_u8(ldpm_n_32_50, n_32);
            tab_axis_y_u8(ldpm_toil_4, toil);
            v_40969 = tab_map_u8(ip_t_sum_min_ivvt_adc_in__n__toi);
            v_4096A = tab_map_u8(ip_t_sum_min_ivvt_rtd_in__n__toi);
            v_40AD7 = tab_map_u8(ip_t_sum_min_ivvt_rtd_ex__n__toi);
            v_40AD8 = tab_map_u8(ip_t_sum_min_ivvt_adc_ex__n__toi);
            if (b_FD82_3) {
                b_FDA2_6 = 1;
                b_FD82_3 = 0;
                v_40938 = x_E61E;
            }
            v_40C16 = cap_time32_t8(&T8_F052);
            camctl_position_ctrl(&v_40928, (const struct camctl_cal *)CAL_f32C92_IN, &ivvt_in_flags);
            if (lv_ivvt_ad_t_in) {
                FLT_A(FLT_069, (const uint8 *)FD_f32C92_069, b_FDBA_5, v_41520, MASK_NOT_0020)
            }
            if (b_FD82_4) {
                b_FDA4_6 = 1;
                b_FD82_4 = 0;
                v_40AA6 = x_E622;
            }
            v_40C16 = cap_time32_t8(&T8_F052);
            camctl_position_ctrl(&v_40A96, (const struct camctl_cal *)CAL_f32C92_EX, &ivvt_ex_flags);
            if (lv_ivvt_ad_t_ex) {
                FLT_A(FLT_072, (const uint8 *)FD_f32C92_072, b_FDBA_8, v_41544, MASK_NOT_0100)
            }
            if (v_4021B >= 2) {
                cam_grd_in = cam_av_in - v_40214;
                if ((uint8)abs_s16_to_u16(cam_grd_in) < c_cam_grd_ad_max)
                    lv_cam_grd_in = 1;
                cam_grd_ex = v_40211 - (uint16)cam_av_ex;
                if ((uint8)abs_s16_to_u16(cam_grd_ex) < c_cam_grd_ad_max)
                    lv_cam_grd_ex = 1;
            } else
                v_4021B++;
            v_40214 = v_40212;
            v_40212 = cam_av_in;
            v_40211 = v_40210;
            v_40210 = cam_av_ex;
            if (!b_FD8E_8) {
                if (b_FDA2_2) {
                    if (e_F162 != 0) {
                        PWM_STOP_IN
                        x_E61E = cap_time32_t8(&T8_F052);
                    }
                } else {
                    i = MUL_U16_SAT(sub_u16_sat(abs_s16_to_u16(t_sum_ivvt_in), v_4094C), 0x75);
                    if (lv_ivvt_state_act_in == 4) {
                        if (e_F162 != 0) {
                            PWM_STOP_IN
                            x_E61E = cap_time32_t8(&T8_F052);
                        }
                        if (b_FDA2_1) {
                            BANK_A(0).m_40A78 = c_ivvtpwm_rtd_in;
                            if (!b_FD8E_8)
                                BANK_A(0).ivvtpwm = mul_hi_shr7_u8(BANK_A(0).m_40A78, v_4020F);
                            else
                                BANK_A(0).ivvtpwm = BANK_A(0).m_40A81;
                        } else {
                            BANK_A(0).ivvtpwm = BANK_A(0).m_40A78 = c_ivvtpwm_adc_in;
                        }
                        s_FE30 = TO_FE3X(BANK_A(0).ivvtpwm);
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
                            v_414FF = c_abc_max_ivvt >> 1;
                        } else if (v_414FF == 0) {
                            fmon_fault_type = 8;
                            FLT_A(FLT_069, (const uint8 *)FD_f32C92_069, b_FDBA_5, v_41520, MASK_NOT_0020)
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
                BANK_A(0).ivvtpwm = BANK_A(0).m_40A81;
                s_FE30 = TO_FE3X(BANK_A(0).ivvtpwm);
            }
            if (!b_FD8E_9) {
                if (b_FDA4_2) {
                    if (e_F168 != 0) {
                        PWM_STOP_EX
                        x_E622 = cap_time32_t8(&T8_F052);
                    }
                } else {
                    i = MUL_U16_SAT(sub_u16_sat(abs_s16_to_u16(t_sum_ivvt_ex), v_40ABA), 0x75);
                    if (lv_ivvt_state_act_ex == 4) {
                        if (e_F168 != 0) {
                            PWM_STOP_EX
                            x_E622 = cap_time32_t8(&T8_F052);
                        }
                        if (b_FDA4_1) {
                            BANK_A(1).m_40A78 = c_ivvtpwm_adc_ex;
                            if (!b_FD8E_9)
                                BANK_A(1).ivvtpwm = mul_hi_shr7_u8(BANK_A(1).m_40A78, v_4020F);
                            else
                                BANK_A(1).ivvtpwm = BANK_A(1).m_40A81;
                        } else {
                            BANK_A(1).ivvtpwm = BANK_A(1).m_40A78 = c_ivvtpwm_rtd_ex;
                        }
                        s_FE32 = TO_FE3X(BANK_A(1).ivvtpwm);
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
                            v_41523 = c_abc_max_ivvt >> 1;
                        } else if (v_41523 == 0) {
                            fmon_fault_type = 8;
                            FLT_A(FLT_072, (const uint8 *)FD_f32C92_072, b_FDBA_8, v_41544, MASK_NOT_0100)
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
                BANK_A(1).ivvtpwm = BANK_A(1).m_40A81;
                s_FE32 = TO_FE3X(BANK_A(1).ivvtpwm);
            }
            if ((lv_ivvt_state_act_in == 1 || lv_ivvt_state_act_in == 2) && lv_cam_grd_in) {
                if (v_40217 == 0) {
                    if (vanos_cam_ctrl_en)
                        v_40950 = add_s16_sat(v_40950, (sint16)((sint16)sub_s8_sat(v_40212, v_40214) * (sint16)c_crlc_cam_ad_ivvt));
                } else
                    v_40217--;
            } else
                v_40217 = 3;
            if ((lv_ivvt_state_act_ex == 1 || lv_ivvt_state_act_ex == 2) && lv_cam_grd_ex) {
                if (v_40218 == 0) {
                    if (vanos_cam_ctrl_en)
                        v_40ABE = add_s16_sat(v_40ABE, (sint16)((sint16)sub_s8_sat(v_40210, v_40211) * (sint16)c_crlc_cam_ad_ivvt));
                } else
                    v_40218--;
            } else
                v_40218 = 3;
        }
        break;
    }
end:
    if (lv_ivvt_act || vanos_cam_ctrl_en) {
        i = add_u16_sat(add_u16_sat(c_cam_op_in, c_cam_op_ex) >> 1, 0x93);
        vo_sp = sub_u16_sat(sub_u16_sat(i, cam_sp_in), cam_sp_ex);
        if (!b_FD3A_3)
            vo = sub_u16_sat(sub_u16_sat(i, cam_av_in), cam_av_ex);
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
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint32 x_E590, x_E594, x_E59E, x_E5A2;
extern volatile uint8 i_FBDF;
extern bit b_FD28_4;

/* Compute intake VANOS target angle step when flt_crank_cam_sync is clear. */
void vanos_intake_target_step(void) /* 430069: 0x34BAA */
{
    uint16 x;
    if (!flt_crank_cam_sync) {
        if (b_FD28_4) {
#if SW_GEN >= 430056
            b_FD28_4 = 0;
#endif
            v_4092C = x_E594;
            x = sub_u16_sat(((uint16)i_FBDC << 4) + (f_5135C(x_E590) >> 12), v_4094A);
            if (x > 0x03C0)
                x -= 0x03C0;
            if (x > 0x00FF)
                cam_av_in_raw = 0xFF;
            else
                cam_av_in_raw = (uint8)x;
        }
    } else {
        cam_av_in_raw = c_cam_ini_in;
    }
}

/* Compute exhaust VANOS target angle step when b_FDB2_3 is clear. */
void vanos_exhaust_target_step(void) /* 430069: 0x34C10 */
{
    uint16 x;
    if (!b_FDB2_3) {
        if (b_FD7C_5) {
            v_40A9A = x_E5A2;
            x = sub_u16_sat(v_40AB8, ((uint16)i_FBDF << 4) + (f_5135C(x_E59E) >> 12));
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
