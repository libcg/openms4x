/* pedal_diag.c - throttle and pedal: TPS/PVS processing, adaptation, plausibility (continued).
   Its own translation unit because it calls flagrec_load through a different prototype than throttle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "calapi.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

struct t22f { uint8 pad[18]; void (*fn)(void); };

inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

/* The six combined bits fcut_cyl1_active..fcut_cyl6_active, each from its b_FD30_x / b_FD30_x+6 pair (comma expression) */
#define UPDATE_ANY_REQ() \
    (fcut_cyl1_active = ANY_REQ(fcut_cyl1_ign_req, fcut_cyl1_req), \
     fcut_cyl2_active = ANY_REQ(fcut_cyl2_ign_req, fcut_cyl2_req), \
     fcut_cyl3_active = ANY_REQ(fcut_cyl3_ign_req, fcut_cyl3_req), \
     fcut_cyl4_active = ANY_REQ(fcut_cyl4_ign_req, fcut_cyl4_req), \
     fcut_cyl5_active = ANY_REQ(fcut_cyl5_ign_req, fcut_cyl5_req), \
     fcut_cyl6_active = ANY_REQ(fcut_cyl6_ign_req, fcut_cyl6_req))

extern const struct t22f c_6D08E[];
extern const uint16 c_v_pvs_min_diag_1;     /* 430069: 0x709E0 */
extern const uint16 c_v_pvs_min_diag_2;     /* 430069: 0x709E2 */
extern const uint16 c_v_pvs_min_diag_min_1; /* 430069: 0x709E4 */
extern const uint16 c_v_pvs_min_diag_min_2; /* 430069: 0x709E6 */
extern const uint8 c_6D994[];
extern const uint8 c_abc_inc_pvs_ratio; /* 430069: 0x70A55 */
extern const uint8 c_abc_max_pvs_ratio; /* 430069: 0x70AA0 */
extern const uint8 c_t_etc_predrive;    /* 430069: 0x70C96 */

extern void flagrec_load(uint8 *o);
extern void fmon_report(struct fmon *o, const struct t22f *t);

#if SW_GEN >= 430055   /* 430069 also ORs in fcut_all_req_ign / fcut_all_req_km */
#define ANY_REQ(a, b)   any4(a, b, fcut_all_req_ign, fcut_all_req_km)
#else
inline bit any2(bit a, bit b) { return a || b; }
#define ANY_REQ(a, b)   any2(a, b)
#endif

/* pedal_adc_read_and_limp (430069: 0x12BC4, 430037: 0x12A36): pedal-value sensor (PVS1/PVS2) filtering, scaling, and limp-home selection. */
extern uint16 v_pvs_fil_1; /* 430069: 0xE106 */
extern uint16 v_pvs_fil_2; /* 430069: 0xE108 */
extern uint16 x_E10A;
extern volatile uint16 x_vol_u16_E100, x_vol_u16_E102;
extern uint8 ctr_pvs_bls_bts_plaus; /* 430069: 0xFB46 */
extern uint8 i_FB47;
extern const uint16 c_pvs_grd_lih_max; /* 430069: 0x707FE */
extern const uint16 c_pvs_slop_1; /* 430069: 0x70812 */
extern const uint16 c_pvs_slop_2; /* 430069: 0x70814 */
extern const uint16 c_v_pvs_grd_max; /* 430069: 0x709DE */
extern const uint8 c_v_pvs_hys_fil; /* 430069: 0x70D6F */
extern const uint8 c_v_pvs_ofs_1; /* 430069: 0x70D72 */
extern const uint8 c_v_pvs_ofs_2; /* 430069: 0x70D73 */
extern bit b_FD0E_5, b_FD0E_6;
extern bit b_FD0E_8, b_FD0E_9, b_FD0E_10, b_FD0E_11;
extern uint16 pedal_stuck_limit_diag(uint16 a, uint16 b);

#define PVS_LIMP(src) do { \
    tab_axis_x_u8(ldp_n_32__pvs_av_lih_max, n_32); \
    x_vol_u16_E378 = tab_curve_u16(ip_pvs_av_lih_max__n); \
    x_vol_u16_E0FE = add_u16_sat(x_vol_u16_E0FE, c_pvs_grd_lih_max); \
    if ((src) < x_vol_u16_E0FE) \
        x_vol_u16_E0FE = (src); \
    if (x_vol_u16_E0FE > x_vol_u16_E378) \
        x_vol_u16_E0FE = x_vol_u16_E378; \
} while (0)

/* Sample dual PVS pedal ADC channels and apply limp-home fallback. */
void pedal_adc_read_and_limp(void) /* 430069: 0x12BC4 */
{
    pvs_ch1_adc = ADC_VALUE(x_E532);
    pvs_ch2_adc = ADC_VALUE(x_E52A);

    if (absdiff_u16(pvs_ch1_adc, v_pvs_fil_1) >= c_v_pvs_hys_fil) {
        if (absdiff_u16(pvs_ch1_adc, v_pvs_fil_1) > c_v_pvs_grd_max) {
            if (b_FD0E_5) {
                b_FD0E_5 = 0;
                v_pvs_fil_1 = pvs_ch1_adc;
            } else {
                b_FD0E_5 = 1;
            }
        } else {
            b_FD0E_5 = 0;
            v_pvs_fil_1 = pvs_ch1_adc;
        }
    }

    if (absdiff_u16(pvs_ch2_adc, v_pvs_fil_2) >= c_v_pvs_hys_fil) {
        if (absdiff_u16(pvs_ch2_adc, v_pvs_fil_2) > c_v_pvs_grd_max) {
            if (b_FD0E_6) {
                b_FD0E_6 = 0;
                v_pvs_fil_2 = pvs_ch2_adc;
            } else {
                b_FD0E_6 = 1;
            }
        } else {
            b_FD0E_6 = 0;
            v_pvs_fil_2 = pvs_ch2_adc;
        }
    }

    pvs_av_1_vol_u16 = mul_u16_shr8_sat(sub_u16_sat(v_pvs_fil_1, c_v_pvs_ofs_1), c_pvs_slop_1);
    pvs_av_2_vol_u16 = mul_u16_shr8_sat(sub_u16_sat(v_pvs_fil_2, c_v_pvs_ofs_2), c_pvs_slop_2);

    if (!flag_igk_on) {
        lv_pvs_av_stat = 0;
        lv_pvs_bls_bts_not_plaus = 0;
        b_FD0E_10 = 0;
        b_FD0E_11 = 0;
        ctr_pvs_bls_bts_plaus = 0;
        i_FB47 = 0;
        x_E10A = 0;
        x_vol_u16_E0FE = 0;
        lv_kd = 0;
        return;
    }

    if (((flt_maf_sensor && !(flag_brake_sw | flag_brake_test_sw) && !flt_brake_sw_plaus) || !flt_maf_sensor) &&
        !lv_pvs_err_1 && !lv_pvs_err_2 && !lv_pvs_ratio_err) {
        if (lv_pvs_err_pred) {
            if (pvs_av_1_vol_u16 < x_vol_u16_E0FE)
                x_vol_u16_E0FE = pvs_av_1_vol_u16;
            pedal_limp_state = 1;
            return;
        }
        x_vol_u16_E0FE = pedal_stuck_limit_diag(x_vol_u16_E0FE, pvs_av_1_vol_u16);
        pedal_limp_state = 0;
        if (((uint16)c_v_pvs_thd_kd << 2) < v_pvs_fil_1) {
            lv_kd = 1;
            return;
        }
        if (x_E104 > v_pvs_fil_1)
            lv_kd = 0;
        return;
    }

    lv_pvs_av_stat = 0;
    lv_pvs_bls_bts_not_plaus = 0;
    b_FD0E_10 = 0;
    b_FD0E_11 = 0;
    ctr_pvs_bls_bts_plaus = 0;
    i_FB47 = 0;
    x_E10A = 0;
    lv_kd = 0;

    if (lv_pvs_err_1 && lv_pvs_err_2) {
        x_vol_u16_E0FE = 0;
        pedal_limp_state = 0x10;
        return;
    }
    if ((flag_brake_sw | flag_brake_test_sw) || flt_brake_sw_plaus) {
        x_vol_u16_E0FE = 0;
        pedal_limp_state = 0x20;
        return;
    }
    if (lv_pvs_err_2) {
        if (i_FB44) {
            if (pvs_ch1_adc < c_v_pvs_min_diag_min_1)
                i_FB44--;
            else
                i_FB44 = c_t_is_pvs_err;
            pedal_limp_state = 0x80;
            x_vol_u16_E0FE = 0;
            return;
        }
        pedal_limp_state = 4;
        PVS_LIMP(pvs_av_1_vol_u16);
        return;
    }
    if (lv_pvs_err_1) {
        if (i_FB45) {
            if (pvs_ch2_adc < c_v_pvs_min_diag_min_2)
                i_FB45--;
            else
                i_FB45 = c_t_is_pvs_err;
            pedal_limp_state = 0x40;
            x_vol_u16_E0FE = 0;
            return;
        }
        pedal_limp_state = 2;
        PVS_LIMP(pvs_av_2_vol_u16);
        return;
    }

    i_FB44 = c_t_is_pvs_err;
    i_FB45 = c_t_is_pvs_err;

    if (pvs_ch1_adc > c_v_pvs_min_diag_min_1 && pvs_ch2_adc > c_v_pvs_min_diag_min_2) {
        if (pvs_av_1_vol_u16 < pvs_av_2_vol_u16)
            PVS_LIMP(pvs_av_1_vol_u16);
        else
            PVS_LIMP(pvs_av_2_vol_u16);
        i_FB43 = c_t_is_pvs_err;
        pedal_limp_state = 8;
        b_FD0E_7 = 0;
        return;
    }

    if (b_FD0E_7) {
        b_FD0E_3 = 0;
        b_FD0E_4 = 0;
        if (pvs_ch1_adc > c_v_pvs_min_diag_min_1) {
            b_FD0E_4 = 1;
            if (b_FDBE_3) {
                pedal_limp_state = 0x80;
                i_FB43 = c_t_is_pvs_err;
            }
        } else if (pvs_ch2_adc > c_v_pvs_min_diag_min_2) {
            b_FD0E_3 = 1;
            if (b_FDBE_2) {
                pedal_limp_state = 0x40;
                i_FB43 = c_t_is_pvs_err;
            }
        }
        if (pvs_av_1_vol_u16 < pvs_av_2_vol_u16)
            PVS_LIMP(pvs_av_1_vol_u16);
        else
            PVS_LIMP(pvs_av_2_vol_u16);
        return;
    }

    if (pvs_ch1_adc <= c_v_pvs_min_diag_min_1 && pvs_ch2_adc <= c_v_pvs_min_diag_min_2) {
        if (i_FB43)
            i_FB43--;
        else
            b_FD0E_7 = 1;
        pedal_limp_state = 8;
    } else {
        i_FB43 = c_t_is_pvs_err;
    }
    if (pvs_av_1_vol_u16 < pvs_av_2_vol_u16)
        PVS_LIMP(pvs_av_1_vol_u16);
    else
        PVS_LIMP(pvs_av_2_vol_u16);
}

/* pedal_supply_plaus_diag (037 0x12FD4): pedal sensor diagnosis.  Every 8th call the two supply inputs x_E54E / x_E550 (FLT_106 /
   FLT_107, error type 8 when off 0x80 by more than c_vcc_dif_poti); then per pedal input pvs_ch1_adc / pvs_ch2_adc the low range
   (FLT_098 / FLT_099: type 2 below the minimum while b_FD0E_3/4 or the b_FD10_8 conditions hold, type 1 above
   c_v_pvs_max_diag_1/71 * 4), the 2:1 ratio check against the curve at x_E10C (FLT_105) and the high-range delays
   v_4008E / v_4008F; finally FLT_100 when both inputs failed.  Twin: in link order between pedal_stuck_limit_diag and pvs_diag in
   both, same size (1162 B) and body; the stock carve had it as d_13162 + a mid-instruction f_1339E (069) and
   d_12FD4 / wt_12FD8 / d_12FDC / f37_13024 (037), re-carved as pedal_supply_plaus_diag / f37_12FD4. */
extern uint8 v_ref_1; /* 430069: 0x4008A */
extern uint8 v_ref_2; /* 430069: 0x4008B */
extern uint8 v_4008C, v_4008D, v_40090;
extern uint16 x_E54E, x_E550, x_E10C;
extern const uint8 c_6D8FA[], c_6D910[], c_6D926[], c_6D9AA[], c_6D9C0[];
extern const uint8 c_vcc_dif_poti; /* 430069: 0x70D95 */
extern const uint8 c_abc_inc_vcc_poti; /* 430069: 0x70A76 */
extern const uint8 c_abc_max_vcc_poti; /* 430069: 0x70AC1 */
extern const uint8 c_abc_inc_pvs_sp_1; /* 430069: 0x70A56 */
extern const uint8 c_abc_max_pvs_sp_1; /* 430069: 0x70AA1 */
extern const uint8 c_abc_inc_pvs_sp_2; /* 430069: 0x70A57 */
extern const uint8 c_abc_max_pvs_sp_2; /* 430069: 0x70AA2 */
extern const uint8 c_v_pvs_max_diag_1; /* 430069: 0x70D70 */
extern const uint8 c_v_pvs_max_diag_2; /* 430069: 0x70D71 */
#define PVS_SUPPLY(raw, v, flag, n, def) \
    v = ADC_VALUE(raw) >> 2; \
    if (flag || absdiff_s16(0x80, v) > c_vcc_dif_poti) \
        fmon_fault_type = 8; \
    FLT_REPORT4(n, def, c_abc_inc_vcc_poti, c_abc_max_vcc_poti, flag)
/* Run dual-channel PVS supply and plausibility fault diagnostics. */
void pedal_supply_plaus_diag(void) /* 430069: 0x13162 */
{
    lv_pvs_err_pred = 0;
    v_4008C = pvs_ch1_adc >> 2;
    v_4008D = pvs_ch2_adc >> 2;
    if (v_40090)
        v_40090--;
    else {
        v_40090 = 7;
        PVS_SUPPLY(x_E54E, v_ref_1, b_FDBE_10, FLT_106, c_6D9AA)
        lv_err_v_ref_1 = b_FDBE_10;
        PVS_SUPPLY(x_E550, v_ref_2, b_FDBE_11, FLT_107, c_6D9C0)
        lv_err_v_ref_2 = b_FDBE_11;
    }
    if (!lv_pvs_err_1) {
        if (pvs_ch1_adc < c_v_pvs_min_diag_1) {
            if (b_FD0E_3 || (b_FD10_8 && !lv_pvs_srcl_1 && !lv_pvs_h_r_1 && !(pedal_limp_state & 0x3E))) {
                fmon_fault_type = 2;
                lv_pvs_err_pred = 1;
                b_FD10_9 = 1;
                FLT_REPORT4(FLT_098, c_6D8FA, c_abc_inc_pvs_sp_1, c_abc_max_pvs_sp_1, b_FDBE_2)
            }
        } else {
            if (((uint16)c_v_pvs_max_diag_1 << 2) < pvs_ch1_adc) {
                fmon_fault_type = 1;
                lv_pvs_err_pred = 1;
            }
            FLT_REPORT4(FLT_098, c_6D8FA, c_abc_inc_pvs_sp_1, c_abc_max_pvs_sp_1, b_FDBE_2)
        }
        if (!FMON(FLT_098).deb)
            b_FD10_9 = 0;
        else if (b_FDBE_2) {
            lv_pvs_err_pred = 0;
            b_FD10_9 = 0;
            lv_pvs_err_1 = 1;
            lv_pvs_err = 1;
        }
    } else {
        fmon_fault_type = 8;
        FLT_REPORT(FLT_098, c_6D8FA, b_FDBE_2)
    }
    if (!lv_pvs_err_2) {
        if (pvs_ch2_adc < c_v_pvs_min_diag_2) {
            if (b_FD0E_4 || (b_FD10_8 && !lv_pvs_srcl_2 && !lv_pvs_h_r_2 && !(pedal_limp_state & 0x3E))) {
                fmon_fault_type = 2;
                lv_pvs_err_pred = 1;
                b_FD10_10 = 1;
                FLT_REPORT4(FLT_099, c_6D910, c_abc_inc_pvs_sp_2, c_abc_max_pvs_sp_2, b_FDBE_3)
            }
        } else {
            if (((uint16)c_v_pvs_max_diag_2 << 2) < pvs_ch2_adc) {
                fmon_fault_type = 1;
                lv_pvs_err_pred = 1;
            }
            FLT_REPORT4(FLT_099, c_6D910, c_abc_inc_pvs_sp_2, c_abc_max_pvs_sp_2, b_FDBE_3)
        }
        if (!FMON(FLT_099).deb)
            b_FD10_10 = 0;
        else if (b_FDBE_3) {
            lv_pvs_err_pred = 0;
            b_FD10_10 = 0;
            lv_pvs_err_2 = 1;
            lv_pvs_err = 1;
        }
    } else {
        fmon_fault_type = 8;
        FLT_REPORT(FLT_099, c_6D910, b_FDBE_3)
    }
    if ((pvs_ch1_adc > c_v_pvs_min_diag_min_1 || pvs_ch2_adc > c_v_pvs_min_diag_min_2) && !lv_pvs_err_1 && !lv_pvs_err_2) {
        if ((pvs_ch2_adc << 1) < pvs_ch1_adc)
            x_E10C = pvs_ch2_adc << 1;
        else
            x_E10C = pvs_ch1_adc;
        if (absdiff_u16(pvs_ch1_adc, pvs_ch2_adc << 1) > tab_dcurve_w_u16(PVS_TAB_RATIO, x_E10C)) {
            b_FD10_8 = 1;
            lv_pvs_err_pred = 1;
            fmon_fault_type = 8;
        }
        FLT_REPORT4(FLT_105, c_6D994, c_abc_inc_pvs_ratio, c_abc_max_pvs_ratio, b_FDBE_9)
        if (FMON(FLT_105).deb) {
            if (b_FDBE_9) {
                b_FD10_8 = 0;
                lv_pvs_err_pred = 0;
                lv_pvs_err = 1;
                lv_pvs_ratio_err = 1;
            }
        } else
            b_FD10_8 = 0;
    }
    if (pvs_ch1_adc < c_v_pvs_min_diag_min_1 && pvs_ch2_adc < c_v_pvs_min_diag_min_2) {
        if (pvs_ch1_adc < c_v_pvs_min_diag_1) {
            if (v_4008E >= 1)
                v_4008E = v_4008E - 1;
            else
                v_4008E = 0;
        } else if (v_4008E)
            v_4008E = c_abc_max_pvs_h_r_1;
        if (pvs_ch2_adc < c_v_pvs_min_diag_2) {
            if (v_4008F >= 1)
                v_4008F = v_4008F - 1;
            else
                v_4008F = 0;
        } else if (v_4008F)
            v_4008F = c_abc_max_pvs_h_r_2;
    } else {
        if (pvs_ch1_adc > c_v_pvs_min_diag_min_1) {
            if (!v_4008E && !lv_pvs_ratio_err && !b_FD10_9) {
                lv_pvs_h_r_1 = 1;
                b_FD10_4 = 1;
            }
            v_4008E = c_abc_max_pvs_h_r_1;
        }
        if (pvs_ch2_adc > c_v_pvs_min_diag_min_2) {
            if (!v_4008F && !lv_pvs_ratio_err && !b_FD10_10) {
                lv_pvs_h_r_2 = 1;
                b_FD10_5 = 1;
            }
            v_4008F = c_abc_max_pvs_h_r_2;
        }
    }
    if (lv_pvs_err_1 && lv_pvs_err_2)
        fmon_fault_type = 8;
    FLT_REPORT(FLT_100, c_6D926, b_FDBE_4)
}

void pvs_diag(void) /* 430069: 0x135EC */
{
    flagrec_load(FMON_REC(FLT_098));
    b_FDBE_2 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_099));
    b_FDBE_3 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_105));
    b_FDBE_9 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_100));
    b_FDBE_4 = fmon_fault_active;
    if (!b_FD10_4)
        lv_pvs_h_r_1 = 0;
    if (!b_FD10_5)
        lv_pvs_h_r_2 = 0;
    lv_pvs_err_pred = 0;
    lv_pvs_err = 0;
    b_FD0E_7 = 0;
    lv_pvs_err_1 = 0;
    b_FD10_9 = 0;
    b_FD10_4 = 0;
    lv_pvs_srcl_1 = 0;
    i_FB44 = c_t_is_pvs_err;
    b_FD0E_3 = 0;
    lv_pvs_err_2 = 0;
    b_FD10_10 = 0;
    b_FD10_5 = 0;
    lv_pvs_srcl_2 = 0;
    i_FB45 = c_t_is_pvs_err;
    b_FD0E_4 = 0;
    b_FD10_8 = 0;
    lv_pvs_ratio_err = 0;
    pvs_ch1_adc = ADC_VALUE(x_E532);
    pvs_ch2_adc = ADC_VALUE(x_E52A);
    if (pvs_ch1_adc < c_v_pvs_min_diag_1 && pvs_ch2_adc > c_v_pvs_min_diag_min_2) {
        lv_pvs_srcl_1 = 1;
        fmon_fault_type = 8;
        if (flag_igk_on) {
            fmon_report_tstinit(FMON_REC(FLT_105), c_6D994, c_abc_inc_pvs_ratio, c_abc_max_pvs_ratio);
            b_FDBE_9 = fmon_fault_active;
            if (FMON(FLT_105).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_105);
        } else
            fmon_fault_type = 0;
    } else if (pvs_ch2_adc < c_v_pvs_min_diag_2 && pvs_ch1_adc > c_v_pvs_min_diag_min_1) {
        lv_pvs_srcl_2 = 1;
        fmon_fault_type = 8;
        if (flag_igk_on) {
            fmon_report_tstinit(FMON_REC(FLT_105), c_6D994, c_abc_inc_pvs_ratio, c_abc_max_pvs_ratio);
            b_FDBE_9 = fmon_fault_active;
            if (FMON(FLT_105).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_105);
        } else
            fmon_fault_type = 0;
    }
    v_4008E = c_abc_max_pvs_h_r_1;
    v_4008F = c_abc_max_pvs_h_r_2;
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* Load the FLT_007 monitor status and seed both coolant ranges with the start temperature. */
void pedal_flt007_tco_latch(void) /* 430069: 0x426CE */
{
    flagrec_load(FMON_REC(FLT_007));
    b_FDB2_7 = fmon_fault_active;
    tco_raw_diag_min = tco_raw_diag_max = tco_st;
    tco_model_diag_min = tco_model_diag_max = tco_st;
    tco_raw_diag_span = 0;
    tco_model_diag_span = 0;
    tco_span_test_done = 0;
}
#endif

/* Run ETC pre-drive check, fuel-cut pattern, and pedal fault sync. */
void pedal_etc_predrive_diag(void) /* 430069: 0x49AB0 */
{
    fcut_pattern();
    if (!(uint8)(ecu_diag_mode_flags & 0x01)) {
        if (c_t_etc_predrive != 0) {
            x_E420 = c_t_etc_predrive;
            b_FD26_10 = 1;
        }
        pvs_diag();
        pvs_err_check();
        tps_calc();
    }
    tqi_ctl_dif = 0;
    tqi_ctl_dif_mmv = 0;
    b_FD34_11 = 0;
    fmon_report(v_411DA + FLT_064, c_6D08E + FLT_064);
    b_FDBA_0 = fmon_fault_active;
    if (v_411DA[FLT_064].st & FMON_ST_TESTED)
        FLT_CLR(fault_bits_1, FLT_064);
    b_FD18_6 = 0;
    lv_cru_main_swi = 0;
    lv_cru_off_irr = 0;
    v_406CC = 0;
    cruise_set_speed = 0;
    v_400B8 = 0;
    func_mon_run();
    thr_x_e06e_vars_init();
#if SW_GEN >= 430066   /* 430037: no pedal_flt007_tco_latch / fmon_v41246_flag_sync / thr_flt992a_9936_reload / thr_clr_fd5e11_v404ab calls */
    pedal_flt007_tco_latch();
    fmon_v41246_flag_sync();
    thr_flt992a_9936_reload();
#endif
    v_401C9 = 0;
    fcut_cyl1_ign_req = 0;
    fcut_cyl2_ign_req = 0;
    fcut_cyl3_ign_req = 0;
    fcut_cyl4_ign_req = 0;
    fcut_cyl5_ign_req = 0;
    fcut_cyl6_ign_req = 0;
    UPDATE_ANY_REQ();
#if SW_GEN >= 430056
    crk_vld_teeth = c_crk_vld_tooth;
#endif
#if SW_GEN >= 430066
    thr_clr_fd5e11_v404ab();
#endif
}

extern uint16 f_51B12(sint16 a);
extern uint16 abs_s16_to_u16(sint16 x);
static inline bit or3(bit a, bit b, bit c) { return a || b || c; }
/* thr_pos_plaus_diag: plausibility monitors of faults 111-113 (FLT_111/FLT_112 on |mtcpwm| with counter i_FB40,
   FLT_113 on |tps_sp_cmd - throttle_pos| with counter i_FB41); results copied to lv_mtc_ctl_1_err..8. */
extern const uint16 c_mtcpwm_pi_max_diag; /* 430069: 0x7078E */
extern const uint16 c_tps_dif_max_diag; /* 430069: 0x7097C */
extern const uint8 c_t_mtcpwm_pi_diag; /* 430069: 0x70CAF */
extern const uint8 c_t_mtcpwm_pi_diag_cur_off; /* 430069: 0x70CB0 */
extern const uint8 c_vb_min_mtc_ctl_diag; /* 430069: 0x70D8D */
extern const uint8 c_6DA18[], c_6DA2E[], c_6DA44[];
extern uint16 mtcpwm; /* 430069: 0xE0C8 */
extern uint16 x_u16_E156, x_u16_E158;
extern void fmon_report(uint8 *a, const uint8 *b);
void thr_pos_plaus_diag(void) /* 430069: 0x1201A; name inferred */
{
	uint16 t;

	tab_axis_x_u8(ldp_n__tps_max_tps_ratio_diag, n_32);
	t = tab_curve_u16(ip_tps_max_tps_ratio_diag__n);
	if (flag_igk_on && !opst_stop && !opst_start && !lv_mtc_cur_off && !b_FD14_5 && vb > c_vb_min_mtc_ctl_diag
	    && (!lv_tps_ratio_err || (!b_FD16_6 && !b_FD16_7 && t <= tps_av_1_u16 && t <= tps_av_2_u16))) {
		if (f_51B12(mtcpwm) >= c_mtcpwm_pi_max_diag) {
			if (i_FB40 < c_t_mtcpwm_pi_diag_cur_off) {
				if ((i_FB40 = i_FB40 + 1) >= c_t_mtcpwm_pi_diag) {
					fmon_fault_type = 1;
					if (flag_igk_on) {
						fmon_report(FMON_REC(FLT_111), c_6DA18);
						b_FDBE_15 = fmon_fault_active;
						if (FMON(FLT_111).st & FMON_ST_TESTED)
							FLT_CLR(fault_bits_1, FLT_111);
					} else
						fmon_fault_type = 0;
				}
			} else {
				fmon_fault_type = 1;
				if (flag_igk_on) {
					fmon_report(FMON_REC(FLT_112), c_6DA2E);
					b_FDC0_0 = fmon_fault_active;
					if (FMON(FLT_112).st & FMON_ST_TESTED)
						FLT_CLR(fault_bits_1, FLT_112);
				} else
					fmon_fault_type = 0;
			}
		} else {
			fmon_mark_tested_slot(FLT_112);
			i_FB40 = 0;
			if (flag_igk_on) {
				fmon_report(FMON_REC(FLT_111), c_6DA18);
				b_FDBE_15 = fmon_fault_active;
				if (FMON(FLT_111).st & FMON_ST_TESTED)
					FLT_CLR(fault_bits_1, FLT_111);
			} else
				fmon_fault_type = 0;
		}
		if (absdiff_u16(tps_sp_cmd, throttle_pos) > c_tps_dif_max_diag) {
			if (i_FB41 > 0)
				i_FB41--;
			else {
				fmon_fault_type = 1;
				if (flag_igk_on) {
					fmon_report(FMON_REC(FLT_113), c_6DA44);
					b_FDC0_1 = fmon_fault_active;
					if (FMON(FLT_113).st & FMON_ST_TESTED)
						FLT_CLR(fault_bits_1, FLT_113);
				} else
					fmon_fault_type = 0;
			}
		} else {
			i_FB41 = c_t_tps_dif_diag;
			if (flag_igk_on) {
				fmon_report(FMON_REC(FLT_113), c_6DA44);
				b_FDC0_1 = fmon_fault_active;
				if (FMON(FLT_113).st & FMON_ST_TESTED)
					FLT_CLR(fault_bits_1, FLT_113);
			} else
				fmon_fault_type = 0;
		}
		lv_mtc_ctl_1_err = b_FDBE_15;
		lv_mtc_ctl_2_err = b_FDC0_0;
		lv_mtc_ctl_3_err = b_FDC0_1;
	} else {
		i_FB41 = c_t_tps_dif_diag;
		i_FB40 = 0;
	}
}

/* thr_safety_fault_diag: fault 108 (definition c_6D9D6), counted by fmon_report_tstinit (c_abc_inc_mtc_dr / c_abc_max_mtc_dr) while reporting is on,
   vb > c_vb_min_mtc_dr_diag and none of lv_n_lim_etc_lih / b_FD7E_10 / b_FD7E_11; b_FD80_8 or an active fault restarts it with error type 1.
   lv_mtcpwm_diag_cur_off = any of faults 108 / 112 / 113, b_FD0C_5 = fault 108 */
extern bit b_FD0C_5;
extern const uint8 c_vb_min_mtc_dr_diag; /* 430069: 0x70D8E */
extern const uint8 c_abc_inc_mtc_dr; /* 430069: 0x70A54 */
extern const uint8 c_abc_max_mtc_dr; /* 430069: 0x70A9D */
extern const uint8 c_6D9D6[];
void thr_safety_fault_diag(void) /* 430069: 0x121FE; name inferred */
{
	if (flag_igk_on && vb > c_vb_min_mtc_dr_diag && !lv_n_lim_etc_lih && !b_FD7E_10 && !b_FD7E_11) {
		if (b_FD80_8 || b_FDBE_12) {
			b_FD80_8 = 0;
			fmon_fault_type = 1;
		}
		FLT_REPORT4(FLT_108, c_6D9D6, c_abc_inc_mtc_dr, c_abc_max_mtc_dr, b_FDBE_12)
	} else
		b_FD80_8 = 0;
	lv_mtcpwm_diag_cur_off = or3(b_FDBE_12, b_FDC0_0, b_FDC0_1);
	b_FD0C_5 = b_FDBE_12;
}

/* pedal_stuck_limit_diag: limit b against a with the stage bits lv_pvs_av_stat..11 and counters ctr_pvs_bls_bts_plaus/i_FB47; fault 118. */
extern const uint16 c_pvs_av_bls_not_plaus; /* 430069: 0x707D4 */
extern const uint16 c_pvs_av_bls_not_plaus_lgrd; /* 430069: 0x707D6 */
extern const uint16 c_pvs_av_hys_bls_bts_plaus; /* 430069: 0x707E4 */
extern const uint16 c_pvs_av_pvs_bls_bts_plaus; /* 430069: 0x707E8 */
extern const uint8 c_ctr_max_pvs_av_con; /* 430069: 0x70B3D */
extern const uint8 c_ctr_max_pvs_bls_bts_plaus; /* 430069: 0x70B3E */
extern const uint8 c_n_pvs_bls_bts_plaus; /* 430069: 0x70C1F */
extern const uint8 c_vs_pvs_bls_bts_plaus; /* 430069: 0x70DED */
extern const uint8 lc_pvs_bls_bts_plaus_ena; /* 430069: 0x70E05 */
extern const uint8 c_6DAB2[];
extern bit b_FDC0_6;
uint16 pedal_stuck_limit_diag(uint16 a, uint16 b) /* 430069: 0x12A84; name inferred */
{
	if (abs_s16_to_u16(b - x_E10A) <= c_pvs_av_hys_bls_bts_plaus) {
		if (i_FB47 < c_ctr_max_pvs_av_con)
			i_FB47 = i_FB47 + 1;
		else
			lv_pvs_av_stat = 1;
	} else {
		x_E10A = b;
		i_FB47 = 0;
		lv_pvs_av_stat = 0;
	}
	if (b_FD0E_10) {
		if (!(flag_brake_sw | flag_brake_test_sw)) {
			b_FD0E_10 = 0;
			b_FD0E_11 = 0;
		}
	} else if (flag_brake_sw | flag_brake_test_sw) {
		b_FD0E_10 = 1;
		if (b > 0)
			b_FD0E_11 = 1;
	}
	if (b_FD0E_11 && lv_pvs_av_stat && n_32 > c_n_pvs_bls_bts_plaus && vs > c_vs_pvs_bls_bts_plaus && b > c_pvs_av_pvs_bls_bts_plaus && !flt_brake_sw_plaus && lc_pvs_bls_bts_plaus_ena > 0) {
		if (ctr_pvs_bls_bts_plaus >= c_ctr_max_pvs_bls_bts_plaus) {
			lv_pvs_bls_bts_not_plaus = 1;
			if (lc_pvs_bls_bts_plaus_ena > 1) {
				fmon_fault_type = 1;
				if (flag_igk_on) {
					fmon_report(FMON_REC(FLT_118), c_6DAB2);
					b_FDC0_6 = fmon_fault_active;
					if (FMON(FLT_118).st & FMON_ST_TESTED)
						FLT_CLR(fault_bits_1, FLT_118);
				} else
					fmon_fault_type = 0;
			}
			b = sub_u16_sat(a, c_pvs_av_bls_not_plaus_lgrd);
			if (b < c_pvs_av_bls_not_plaus)
				b = c_pvs_av_bls_not_plaus;
		} else
			ctr_pvs_bls_bts_plaus++;
	} else if (lv_pvs_bls_bts_not_plaus) {
		a = add_u16_sat(a, c_pvs_av_bls_not_plaus_lgrd);
		if (a > b) {
			lv_pvs_bls_bts_not_plaus = 0;
			ctr_pvs_bls_bts_plaus = 0;
		} else
			b = a;
	} else if (lc_pvs_bls_bts_plaus_ena > 1) {
		if (flag_igk_on) {
			fmon_report(FMON_REC(FLT_118), c_6DAB2);
			b_FDC0_6 = fmon_fault_active;
			if (FMON(FLT_118).st & FMON_ST_TESTED)
				FLT_CLR(fault_bits_1, FLT_118);
		} else
			fmon_fault_type = 0;
	}
	return b;
}
