/* idle_adapt_limit.c - idle speed control: ISA valve, adaptation, A/C and load corrections (continued).
   Its own translation unit because it calls add_s16_sat through a different prototype and calls isa_tco_cor through a different prototype than idle.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "globals.h"
#include "protos.h"

extern uint16 v_40856, v_40882, v_4088C, v_40894, c_isapwm_accin_max_ad_is, c_isapwm_ad_max_is, c_isapwm_accin_min_ad_is, c_isapwm_min_ad_is;
extern uint8 c_tco_accin_ad_min_is, c_tco_ad_min_is;

extern sint16 add_s16_sat(uint16 a, uint16 b);
extern sint16 isa_tco_cor(uint16 a, uint16 b, uint16 c, uint8 d);

/* isa_ad_limit: clamp the idle adaptation values (gotos keep the stock block order) */
void isa_ad_limit(void) /* 430069: 0x32056; name inferred */
{
    v_408D2 = 0;
    v_40856 = add_s16_sat(v_40856, add_s16_sat(v_40890, v_4088A));
    v_40890 = 0;
    v_4088A = 0;
    if (b_FD36_1) {
        if (b_FD9C_11)
            goto mode_a;
        if (!b_FD9C_9)
            goto mode_c;
        v_4088C = isa_tco_cor(v_4088C, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
        goto done;
    mode_a:
        v_40894 = isa_tco_cor(v_40894, c_isapwm_accin_min_ad_is, c_isapwm_accin_max_ad_is, c_tco_accin_ad_min_is);
        goto done;
    mode_c:
        v_40882 = isa_tco_cor(v_40882, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
    }
done:
    v_401F7 = idle_sp_mode;
    b_FD36_3 = 0;
    b_FD36_2 = 0;
    b_FD36_8 = 0;
    isa_pwm_ctrl_active = 0;
    x_E3A0 = 0;
}
