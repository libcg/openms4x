/* sensors_map.c - initialize manifold pressure from coolant temperature. */
#include "ms43.h"
#include "bankst.h"
#include "calobj.h"
#include "eeslot.h"
#include "globals.h"
#include "protos.h"

void map_calc_tco(void) /* 430069: 0x3BD70; name inferred */
{
    tab_axis_x_u8(ldp_tco__map_ini_ast, tco);
    map_calc = map_prev_1 = map_prev_2 = map_prev_3 = map_prev_4 = mul_u16_q15_sat(tab_curve_u16(ip_map_ini_ast__tco), amb_press_norm);
    map_grd_decreasing = 0;
    map_grd_above_iga_tra = 0;
    map_grd_above_tra_knk = 0;
}
