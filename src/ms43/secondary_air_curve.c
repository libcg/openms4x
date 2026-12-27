/* secondary_air_curve.c - secondary air injection: valve and pump control, diagnosis (continued).
   Its own translation unit because it calls tab_curve_near_u16 through a different prototype than secondary_air.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "c167.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

extern uint16 tab_curve_near_u16(uint16 t, uint16 x);

void sa_n_curve(void) /* 430069: 0x3EC4C; name inferred */
{
    if ((sa_pump_relay_cmd && x_E3AC == 0) || b_FD46_13) {
        b_FD46_13 = 0;
        isa_sap_transient_loaded = 0;
        x_E3AC = tab_curve_near_u16(DTAB_4EBA, n_32);
    }
}
