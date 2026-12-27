/* idle_adapt.c - idle speed control: ISA valve, adaptation, A/C and load corrections (continued).
   Its own translation unit because it calls isa_tco_cor through a different prototype than idle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "calobj.h"
#include "e4bc.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

extern const uint16 c_isapwm_dyw_is;          /* 430069: 0x706D2 */
extern const uint16 c_thr_is;                 /* 430069: 0x70946 */
extern const uint8 c_dyw_cycnr_is;            /* 430069: 0x70B48 */
extern const uint8 c_isapwm_crlc_is;          /* 430069: 0x70BAB */
extern const uint8 c_n_ad_dyw_is;             /* 430069: 0x70BE1 */

extern uint16 abs_s16_to_u16(uint16 a);
extern sint16 isa_tco_cor(uint16 a, uint16 b, uint16 c, uint16 d);

void isa_ad_update(void) /* 430069: 0x31A38; name inferred */
{
    if (isa_40ms_update) {
#if SW_GEN >= 430055
        isapwm_mmv_is = lerp_s16(isapwm_mmv_is, isapwm_is, (uint16)c_isapwm_crlc_is << 8);
#else   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
        isapwm_mmv_is = lerp_u16(isapwm_mmv_is + OFS16_ZERO, isapwm_is + OFS16_ZERO, (uint16)c_isapwm_crlc_is << 8) + OFS16_ZERO;
#endif
        if (abs_s16_to_u16(sub_s16_sat(isapwm_is, isapwm_mmv_is)) < c_isapwm_dyw_is)
            lv_isapwm_dyw = 1;
        else
            lv_isapwm_dyw = 0;
        if (abs_s16_to_u16(idle_rpm_err) < c_n_ad_dyw_is)
            lv_n_dyw = 1;
        else
            lv_n_dyw = 0;
        if (lv_isapwm_dyw && lv_n_dyw) {
            isa_ad_stable_cycles_left--;
            if (isa_ad_stable_cycles_left == 0) {
                isapwm_ad_is = isapwm_mmv_is;
                isa_ad_stable_cycles_left = c_dyw_cycnr_is;
            }
        } else
            isa_ad_stable_cycles_left = c_dyw_cycnr_is;
    }
    if (lv_cycnr_is && pvs_cor_rpl < c_thr_is) {
        if (!((flag_at_in_gear && !flag_at_in_gear_prev && !flag_ac_delay_armed && !flag_ac_delay_armed_prev) ||
              (flag_ac_delay_armed && !flag_ac_delay_armed_prev && !flag_at_in_gear && !flag_at_in_gear_prev))) {
            if (!flag_ac_delay_armed && flag_ac_delay_armed_prev)
                isapwm_accin_ad_mmv_is = isa_tco_cor(isapwm_accin_ad_mmv_is, c_isapwm_accin_min_ad_is, c_isapwm_accin_max_ad_is, c_tco_accin_ad_min_is);
            else if ((flag_ac_delay_armed && !flag_ac_delay_armed_prev && flag_at_in_gear && flag_at_in_gear_prev) ||
                     (!flag_at_in_gear && flag_at_in_gear_prev && !flag_ac_delay_armed && !flag_ac_delay_armed_prev))
                isapwm_dri_ad_mmv_is = isa_tco_cor(isapwm_dri_ad_mmv_is, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
        } else
            isapwm_ad_mmv_is = isa_tco_cor(isapwm_ad_mmv_is, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
    }
}
