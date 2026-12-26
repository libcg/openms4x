/* calobj.h - far calibration objects (axis / table descriptors) passed to the f_500xx interpolation helpers.
 * One name per object for the whole tree.  The value is the far address of the descriptor; the object is the
 * same in both programs, only its address differs: each SW_VERSION defines it in ver/<SW_VERSION>/cal.h.  AX_<v> = axis over input v,
 * TB_<v> = table (curve or map) read into v; TB_f<addr> = table read by that function into an expression.
 * Named from the call sites (the axis input or the table output of each call). */
#ifndef CALOBJ_H
#define CALOBJ_H

#if SW_VERSION == 430069
#include "ver/430069/cal.h"
#elif SW_VERSION == 430064
#include "ver/430064/cal.h"
#elif SW_VERSION == 430056
#include "ver/430056/cal.h"
#elif SW_VERSION == 430055
#include "ver/430055/cal.h"
#elif SW_VERSION == 430037
#include "ver/430037/cal.h"
#else
#error "Unsupported SW_VERSION"
#endif
#include "calapi.h"
#define ldp_n_32__deacc_n         0x001D0031                     /* iga_puc_limit */
#define ldp_n_32__crlc_maf_diag      0x001D0027                     /* maf_diag */
#define ldpm_gear_1           0x001D00F1                     /* n_max_limit */
#define ldpm_n_32_8           0x001D000B                     /* knk_ron_ad */
#define ldp_tia__fac_knks_thd     0x001D0059                     /* map_sched_rr */
#define ldpm_tco_st_8     0x001D0099                     /* warmup_enrich, ds2_adapt_init_and_reset */
#define ldp_tco_st     0x001D015C                     /* fsd_stop_max */
#define ldpm_maf_11         0x001D0833                     /* tco_plaus_diag */
#define ldpm_tco_st_5      0x001D016A                     /* ch_time_calc */
#define ldpm_tco_st_2      0x001D0161                     /* ch_time_calc, ch_2_time_calc */
#define ldpm_vs_2           0x001D00D3                     /* warmup_enrich */
#define ldpm_temp_mmv_sub_cat_1           0x001D0040                     /* warm_reinit, ecf_afterrun */
#define ldpm_gear_2          0x001D00D8                     /* warmup_enrich */
#define TB_f42B2C_1        0x001E0481                     /* tco_plaus_diag */
#define TB_f42B2C_2        0x001E0487                     /* tco_plaus_diag */
#define TB_f13876_1            0x001D0123                  /* sa_diag_flow_fsm */
#define TB_f13876_2            0x001D012C                  /* sa_diag_flow_fsm */
#endif
