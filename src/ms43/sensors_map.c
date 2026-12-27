/* sensors_map.c - sensor processing: temperatures, MAF, ambient pressure, engine speed and load (continued).
   Its own translation unit because it calls tab_axis_x_u8 through a different prototype than sensors.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "eeslot.h"
#include "globals.h"
#include "protos.h"

extern uint16 tab_axis_x_u8(uint16 t, uint16 n, uint16 x);
extern uint16 tab_curve_u16(uint16 t, uint16 n);

void map_calc_tco(void) /* 430069: 0x3BD70; name inferred */
{
    tab_axis_x_u8(ldp_tco__map_ini_ast_ofs, 0x001D, tco);
    map_calc = v_40FDC = v_40FDE = v_40FE0 = v_40FE2 = mul_u16_q15_sat(tab_curve_u16(ip_map_ini_ast__tco_ofs, 0x001E), amb_press_norm);
    b_FD42_10 = 0;
    b_FD42_8 = 0;
    b_FD42_9 = 0;
}
