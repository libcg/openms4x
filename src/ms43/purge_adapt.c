/* purge_adapt.c - canister purge: ramp, lambda correction, adaptation and diagnosis (continued).
   Its own translation unit because it defines struct ctx differently than purge.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "calobj.h"
#include "ds2.h"
#include "globals.h"
#include "protos.h"

struct ctx { uint8 pad0[0x20]; uint16 w20; uint8 pad1[LA_B3 - 0x22]; uint8 bB3; uint8 pad2[LA_C5b - CH_OFS_B4]; uint8 bC5; };

extern const sint16 c_lam_dif_hys_cp;        /* 430069: 0x706F2 */
extern const uint16 c_cppwm_max_cor_max;     /* 430069: 0x700DE */
extern const uint16 c_fac_ramp_slop;         /* 430069: 0x7068C */
extern const uint16 c_lam_min_tra_ld;        /* 430069: 0x70704 */
extern const uint16 c_lam_mv_dif_cor_max_cp; /* 430069: 0x70708 */
extern const uint16 c_lam_mv_mmv_dif_cp;     /* 430069: 0x7071A */
extern const uint16 c_maf_lam_tol_tra;       /* 430069: 0x7076E */
extern const uint16 c_maf_lam_tra_bol;       /* 430069: 0x70770 */
extern const uint8 c_lam_mv_crlc;        /* 430069: 0x70BB9 */
extern const uint8 c_lam_sum_mv_mmv_clc; /* 430069: 0x70BC0 */
extern sint16 v_s16_40714;
extern struct ctx * v_4071A;
extern volatile uint16 lam_mv_mmv; /* 430069: 0x40732 */
extern volatile uint16 lam_mv_mmv_dif; /* 430069: 0x40734 */

extern uint16 limit_s16_signed(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);

void cp_lam_adapt(void) /* 430069: 0x21264; name inferred */
{
    uint16 d;
    uint16 t;
    cp_ramp_state = 2;
    cp_ctrl_mode = 0;
#if SW_GEN >= 430055
    _atomic(1);
#endif
    _bfld(cps_flags, 0x007F, 0x0004);
#if SW_GEN >= 430055
    _atomic(1);
#endif
    _bfld(cps_flags, 0x0F00, 0x0000);
    b_FD92_2 = 0;
    b_FD92_3 = 0;
    BANK_B(0).lam_state_2 |= 0x2000;
    BANK_B(1).lam_state_2 |= 0x2000;
    cppwm = cp_flow_scale_clamp(cppwm_max_cor);
    if ((uint8)(v_4071A->bC5 - v_4071A->bB3) > 1 && maf_kgh < c_maf_lam_tol_tra && maf_kgh > c_maf_lam_tra_bol && cppwm > 0 &&
        lam_cp >= c_lam_min_tra_ld && cppwm_max_cor < c_cppwm_max_cor_max) {
        lam_mv_mmv = lerp_u16(lam_mv_mmv, v_4071A->w20, c_lam_mv_crlc << 8);
        lam_mv_mmv_dif = lam_limit(lammw_te_vers, -lam_mv_mmv);
        v_40716 = v_s16_40714;
        tab_axis_x_u8(ldp_n_32__lam_dif_max_cp, n_32);
        tab_axis_y_u8(ldp_maf__lam_dif_max_cp, maf_hi8);
        v_s16_40714 = add_s16_sat(add_s16_sat(tab_map_u16(ip_lam_dif_max_cp__n__maf), lam_mv_dif_cp + OFS16_ZERO), lam_mv_mmv + OFS16_ZERO);
        if (v_4012D < c_lam_sum_mv_mmv_clc)
            v_4012D++;
        else {
            if (!b_FD94_14 || ((v_40716 ^ v_s16_40714) & 0x8000)) {
                b_FD94_14 = 0;
                if (v_s16_40714 >= 0)
                    v_4072C = c_lam_dif_hys_cp;
                else
                    v_4072C = -c_lam_dif_hys_cp;
            } else
                v_4072C = 0;
            tab_axis_x_u16(ldpm_maf_kgh_1, maf_kgh);
            if (v_s16_40714 >= 0 && v_s16_40714 > v_4072C) {
                b_FD94_14 = 1;
                cp_purge_fac = add_u16_sat(cp_purge_fac, mulfrac_u16(tab_curve_u16(ip_fac_inc_cp__maf_kgh), c_fac_ramp_slop));
            } else if (v_s16_40714 < 0 && v_s16_40714 < v_4072C) {
                b_FD94_14 = 1;
                cp_purge_fac = sub_u16_sat(cp_purge_fac, mulfrac_u16(tab_curve_u16(ip_fac_dec_cp__maf_kgh), c_fac_ramp_slop));
            }
        }
    }
    if (lam_mv_mmv_dif > c_lam_mv_mmv_dif_cp || -lam_mv_mmv_dif > c_lam_mv_mmv_dif_cp) {
        t = lam_mv_dif_cp;
        lam_mv_dif_cp = limit_s16_signed(lam_limit(lam_mv_dif_cp, -lam_mv_mmv_dif) + OFS16_ZERO, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
        if (t != lam_mv_dif_cp) {
            t = cp_lam_adapt_err;
            cp_lam_tra(0);
            d = lam_limit(t, -cp_lam_adapt_err);
            lam_ti_update(d);
            lam_mv_mmv = lam_limit(lam_mv_mmv, d);
            if (d != 0x8000) {
                lammw_te_vers = lam_mv_mmv;
                lam_mv_mmv_dif = 0x8000;
            }
            lam_mv_dif_cp_cor = lam_limit(lam_mv_dif_cp_cor, -d);
        } else
            cp_lam_tra(1);
        if (lam_mv_dif_cp_cor > c_lam_mv_dif_cor_max_cp || -lam_mv_dif_cp_cor > c_lam_mv_dif_cor_max_cp)
            b_FD94_13 = 1;
    } else
        cp_lam_tra(1);
}

/* Return unsigned absolute value of signed 16-bit integer x. */
uint16 abs_s16_to_u16(sint16 x) /* 430069: 0x2FFEE */
{
    return x < 0 ? -x : x;
}
