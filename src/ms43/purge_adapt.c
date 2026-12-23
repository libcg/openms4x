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

struct ctx { uint8 pad0[0x20]; uint16 w20; uint8 pad1[VSEL(0xB3, 0xAE) - 0x22]; uint8 bB3; uint8 pad2[VSEL(0xC5, 0xBF) - VSEL(0xB4, 0xAF)]; uint8 bC5; };

extern const sint16 c_lam_dif_hys_cp;        /* 430069: 0x706F2 */
extern const uint16 c_cppwm_max_cor_max;     /* 430069: 0x700DE */
extern const uint16 c_fac_ramp_slop;         /* 430069: 0x7068C */
extern const uint16 c_lam_min_tra_ld;        /* 430069: 0x70704 */
extern const uint16 c_lam_mv_dif_cor_max_cp; /* 430069: 0x70708 */
extern const uint16 c_lam_mv_mmv_dif_cp;     /* 430069: 0x7071A */
extern const uint16 c_maf_lam_tol_tra;       /* 430069: 0x7076E */
extern const uint16 c_maf_lam_tra_bol;       /* 430069: 0x70770 */
extern const uint16 c_lam_mv_dif_max_cp_1;
extern const uint8 c_lam_mv_crlc;        /* 430069: 0x70BB9 */
extern const uint8 c_lam_sum_mv_mmv_clc; /* 430069: 0x70BC0 */
extern sint16 v_s16_40714;
extern struct ctx * v_4071A;
extern volatile uint16 i_FD94, v_40732, v_40734;

extern uint16 limit_s16_signed(uint16 a, uint16 b);
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);

#if SW_VERSION == 430069
#pragma c166cc cpu21s on
#endif
void cp_lam_adapt(void) /* 430069: 0x21264; name inferred */
{
    uint16 d;
    uint16 t;
    cp_ramp_state = 2;
    cp_ctrl_mode = 0;
    _bfld(i_FD94, 0x007F, 0x0004);
    _bfld(i_FD94, 0x0F00, 0x0000);
    b_FD92_2 = 0;
    b_FD92_3 = 0;
    BANK_B(0).m_40C70 |= 0x2000;
    BANK_B(1).m_40C70 |= 0x2000;
    cppwm = cp_flow_scale_clamp(v_40724);
    if ((uint8)(v_4071A->bC5 - v_4071A->bB3) > 1 && maf_kgh < c_maf_lam_tol_tra && maf_kgh > c_maf_lam_tra_bol && cppwm > 0 &&
        lam_cp >= c_lam_min_tra_ld && v_40724 < c_cppwm_max_cor_max) {
        v_40732 = lerp_u16(v_40732, v_4071A->w20, c_lam_mv_crlc << 8);
        v_40734 = lam_limit(v_40736, -v_40732);
        v_40716 = v_s16_40714;
        tab_axis_x_u8(ldp_n_32__lam_dif_max_cp, n_32);
        tab_axis_y_u8(ldp_maf__lam_dif_max_cp, maf_hi8);
        v_s16_40714 = add_s16_sat(add_s16_sat(tab_map_u16(ip_lam_dif_max_cp__n__maf), lam_mv_dif_cp + OFS16_ZERO), v_40732 + OFS16_ZERO);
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
    if (v_40734 > c_lam_mv_mmv_dif_cp || -v_40734 > c_lam_mv_mmv_dif_cp) {
        t = lam_mv_dif_cp;
        lam_mv_dif_cp = limit_s16_signed(lam_limit(lam_mv_dif_cp, -v_40734) + OFS16_ZERO, c_lam_mv_dif_max_cp_1) + OFS16_ZERO;
        if (t != lam_mv_dif_cp) {
            t = cp_lam_adapt_err;
            cp_lam_tra(0);
            d = lam_limit(t, -cp_lam_adapt_err);
            lam_ti_update(d);
            v_40732 = lam_limit(v_40732, d);
            if (d != 0x8000) {
                v_40736 = v_40732;
                v_40734 = 0x8000;
            }
            v_40730 = lam_limit(v_40730, -d);
        } else
            cp_lam_tra(1);
        if (v_40730 > c_lam_mv_dif_cor_max_cp || -v_40730 > c_lam_mv_dif_cor_max_cp)
            b_FD94_13 = 1;
    } else
        cp_lam_tra(1);
}

#if SW_VERSION == 430069
#pragma c166cc cpu21s off
#endif
/* Return unsigned absolute value of signed 16-bit integer x. */
uint16 abs_s16_to_u16(sint16 x) /* 430069: 0x2FFEE */
{
    return x < 0 ? -x : x;
}
