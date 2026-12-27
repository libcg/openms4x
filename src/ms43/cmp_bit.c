/* cmp_bit.c - raise or lower a status bit from a sensor-vs-calibration compare:
 * when the reading is below the calibrated threshold, set bit 3 of the status
 * byte, otherwise clear it. Both programs build from this file; per-version
 * symbol addresses come from the shared version map. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"


/* Call crk_diag and set/clear ecu_diag_mode_flags bit 3 based on vb_adc_raw < c_vb_min_sync. */
void cb_i_fbd5_thresh_check_full(void) /* 430069: 0x49A20 */
{
    crk_diag();
    if (vb_adc_raw < c_vb_min_sync) ecu_diag_mode_flags |= 0x08; else ecu_diag_mode_flags &= (uint8)~0x08;
}

/* Set/clear ecu_diag_mode_flags bit 3 based on vb_adc_raw < c_vb_min_sync (entry A). */
void cb_i_fbd5_thresh_check_a(void) /* 430069: 0x49A40 */
{
    if (vb_adc_raw < c_vb_min_sync) ecu_diag_mode_flags |= 0x08; else ecu_diag_mode_flags &= (uint8)~0x08;
}

/* Set/clear ecu_diag_mode_flags bit 3 based on vb_adc_raw < c_vb_min_sync (entry B). */
void cb_i_fbd5_thresh_check_b(void) /* 430069: 0x49A5C */
{
    if (vb_adc_raw < c_vb_min_sync) ecu_diag_mode_flags |= 0x08; else ecu_diag_mode_flags &= (uint8)~0x08;
}
