/* util_interp.c - small shared helpers: filters, interpolation wrappers, bit and copy utilities (continued).
   Its own translation unit because it calls tab_axis_x_u8 through a different prototype than util.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "calobj.h"
#include "globals.h"
#include "protos.h"

extern sint8 v_400E0;
extern volatile uint16 i_FDA0;

/* Scale (a + (v_400E0 << 7)) by n_32/maf_add_cor 2D map. */
uint16 util_maf_corr_div_map(uint16 a) /* 430069: 0x20972 */
{
    tab_axis_x_u8(ldpm_n_32_7, n_32);
    tab_axis_y_u8(ldpm_maf_add_cor_1, maf_add_cor);
    return div_frac_u16_sat(add_u16_s16_sat(a, v_400E0 << 4), tab_map_u16(ip_cps_dif_map__n__maf_cor));
}

/* flagrec_load (copy a status byte into the bit word i_FDA0, set .7/clear .6 when .5, write it back); i_FDA0 is read as volatile, as in the fault modules */
void flagrec_load(uint8 *p) /* 430069: 0x2B954; name inferred */
{
    i_FDA0 = *p;
    if (fmon_entry_latch) {
        p[1] = 0;
        b_FDA0_7 = 1;
        fmon_fault_active = 0;
        *p = (uint8)i_FDA0;
    }
}
