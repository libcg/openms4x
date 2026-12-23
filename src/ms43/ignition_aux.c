/* ignition_aux.c - ignition: base advance, corrections, coil and knock related limits (continued).
   Its own translation unit because it declares c_tco_min_ign_mpl_st with a different type than ignition.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "calobj.h"
#include "e4bc.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"

extern const uint8 c_6C744[], c_6C74C[], c_bd_ign_mpl_300, c_bd_ign_mpl_pc, c_n_max_ign_mpl, c_tco_max_ign_mpl_is, c_tco_max_ign_mpl_st, c_tco_min_ign_mpl_is, c_tco_min_ign_mpl_st;

extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
/* Update auxiliary ignition state x_E4BC via E4BC_UPDATE. */
void ign_xe4bc_update(void) /* 430069: 0x2D922 */
{
    E4BC_UPDATE()
}
#endif
