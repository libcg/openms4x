/* leaf_sets.c - small unconditional leaf helper: set a byte working location to
 * 0xFF and clear a status bit. Both programs build from this file; per-version
 * symbol addresses come from the shared version map. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"


/* Set v_4046D to 0xFF and clear b_FD4E_4. */
void cb_v4046d_ff_clr_fd4e4(void) /* 430069: 0x453E8 */ { v_4046D = 0xFF; b_FD4E_4 = 0; }
