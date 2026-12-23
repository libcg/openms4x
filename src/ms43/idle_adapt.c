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

extern const uint16 c_isapwm_accin_max_ad_is; /* 430069: 0x706CA */
extern const uint16 c_isapwm_ad_max_is;       /* 430069: 0x706CE */
extern const uint16 c_isapwm_dyw_is;          /* 430069: 0x706D2 */
extern const uint16 c_thr_is;                 /* 430069: 0x70946 */
extern const uint16 c_isapwm_accin_min_ad_is; /* 430069: 0x70E4C */
extern const uint16 c_isapwm_min_ad_is;       /* 430069: 0x70E5C */
extern const uint8 c_dyw_cycnr_is;            /* 430069: 0x70B48 */
extern const uint8 c_isapwm_crlc_is;          /* 430069: 0x70BAB */
extern const uint8 c_n_ad_dyw_is;             /* 430069: 0x70BE1 */
extern const uint8 c_tco_accin_ad_min_is;     /* 430069: 0x70CD4 */
extern const uint8 c_tco_ad_min_is;           /* 430069: 0x70CD6 */
extern uint16 v_40882, v_40888, v_4088C, v_40894;

extern uint16 abs_s16_to_u16(uint16 a);
extern sint16 isa_tco_cor(uint16 a, uint16 b, uint16 c, uint16 d);

void isa_ad_update(void) /* 430069: 0x31A38; name inferred */
{
    if (b_FD38_0) {
#if SW_VERSION == 430037   /* 430037: offset-binary form through lerp_u16 (no lerp_s16) */
        v_4088E = lerp_u16(v_4088E + OFS16_ZERO, v_40888 + OFS16_ZERO, (uint16)c_isapwm_crlc_is << 8) + OFS16_ZERO;
#else
        v_4088E = lerp_s16(v_4088E, v_40888, (uint16)c_isapwm_crlc_is << 8);
#endif
        if (abs_s16_to_u16(sub_s16_sat(v_40888, v_4088E)) < c_isapwm_dyw_is)
            b_FD36_3 = 1;
        else
            b_FD36_3 = 0;
        if (abs_s16_to_u16(idle_rpm_err) < c_n_ad_dyw_is)
            b_FD36_2 = 1;
        else
            b_FD36_2 = 0;
        if (b_FD36_3 && b_FD36_2) {
            v_40854--;
            if (v_40854 == 0) {
                v_40886 = v_4088E;
                v_40854 = c_dyw_cycnr_is;
            }
        } else
            v_40854 = c_dyw_cycnr_is;
    }
    if (b_FD36_0 && v_41008 < c_thr_is) {
        if (!((flag_at_in_gear && !b_FD9C_9 && !flag_ac_delay_armed && !b_FD9C_11) ||
              (flag_ac_delay_armed && !b_FD9C_11 && !flag_at_in_gear && !b_FD9C_9))) {
            if (!flag_ac_delay_armed && b_FD9C_11)
                v_40894 = isa_tco_cor(v_40894, c_isapwm_accin_min_ad_is, c_isapwm_accin_max_ad_is, c_tco_accin_ad_min_is);
            else if ((flag_ac_delay_armed && !b_FD9C_11 && flag_at_in_gear && b_FD9C_9) ||
                     (!flag_at_in_gear && b_FD9C_9 && !flag_ac_delay_armed && !b_FD9C_11))
                v_4088C = isa_tco_cor(v_4088C, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
        } else
            v_40882 = isa_tco_cor(v_40882, c_isapwm_min_ad_is, c_isapwm_ad_max_is, c_tco_ad_min_is);
    }
}
