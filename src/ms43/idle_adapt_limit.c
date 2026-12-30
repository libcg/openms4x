/* idle_adapt_limit.c - idle speed control: ISA valve, adaptation, A/C and load corrections (continued).
   Its own translation unit because it calls add_s16_sat through a different prototype and calls isa_tco_cor through a different prototype than idle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "globals.h"
#include "protos.h"


extern sint16 add_s16_sat(uint16 a, uint16 b);
extern sint16 isa_tco_cor(uint16 a, uint16 b, uint16 c, uint8 d);

/* isa_ad_limit: clamp the idle adaptation values (gotos keep the stock block order) */
void isa_ad_limit(void) /* 430069: 0x32056; name inferred */
{
    isapwm_mmv_diagcps = 0;
    isapwm_i_is = add_s16_sat(isapwm_i_is, add_s16_sat(isapwm_p_is, isapwm_d_is));
    isapwm_p_is = 0;
    isapwm_d_is = 0;
    if (b_FD36_1) {
        if (flag_ac_delay_armed_prev)
            goto mode_a;
        if (!flag_at_in_gear_prev)
            goto mode_c;
        isapwm_dri_ad_mmv_is = isa_tco_cor(isapwm_dri_ad_mmv_is, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
        goto done;
    mode_a:
        isapwm_accin_ad_mmv_is = isa_tco_cor(isapwm_accin_ad_mmv_is, c_isapwm_accin_min_ad_is, c_isapwm_accin_max_ad_is, c_tco_accin_ad_min_is);
        goto done;
    mode_c:
        isapwm_ad_mmv_is = isa_tco_cor(isapwm_ad_mmv_is, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
    }
done:
    idle_sp_mode_prev = idle_sp_mode;
    lv_isapwm_dyw = 0;
    lv_n_dyw = 0;
    b_FD36_8 = 0;
    isa_pwm_ctrl_active = 0;
    isa_rise_delay = 0;
}
