/* Request x_E4BC / x_E4BA / i_FBA4 with flag b_FD76_13 (ign_xe4bc_update in 430069; written inline in ivvt_pwm_vb_cor in
   430037).  Both programs share the decision logic; they differ in how x_E4BC/x_E4BA are chosen. */
#ifndef E4BC_H
#define E4BC_H
#include "calobj.h"

extern bit b_FD2C_7, b_FD2C_8, b_FD2C_9, b_FD78_7, b_FDB2_2, b_FD76_13;
extern const uint8 c_tco_min_ign_mpl_st; /* 430069: 0x70D03 */
extern const uint8 c_tco_max_ign_mpl_st; /* 430069: 0x70CF3 */
extern const uint8 c_tco_min_ign_mpl_is; /* 430069: 0x70D02 */
extern const uint8 c_tco_max_ign_mpl_is; /* 430069: 0x70CF2 */
extern const uint8 c_n_max_ign_mpl;      /* 430069: 0x70C05 */
extern uint16 x_E4BC, x_E4BA;
extern uint8 i_FBA4, vb, tco, n_32;
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern uint8 tab_curve_u8(uint32 p);

#define E4BC_FULL        0xFF

#if SW_VERSION == 430037
/* 430037: one curve over vb and one constant */
extern const uint8 c37_70A1E;
extern uint16 tab_curve_u16(uint32 p);
#define E4BC_AXIS   0x001D026A
#define E4BC_CURVE  0x001E3CCE
#define E4BC_SELECT() { tab_axis_x_u8(E4BC_AXIS, vb); x_E4BC = tab_curve_u16(E4BC_CURVE); x_E4BA = c37_70A1E; }
#else
/* 430069: one of two tables over vb, chosen by b_FD32_3 */
extern bit b_FD32_3;
extern const uint8 c_bd_ign_mpl_pc;  /* 430069: 0x70AFC */
extern const uint8 c_bd_ign_mpl_300; /* 430069: 0x70AFB */
extern const uint8 c_6C74C[], c_6C744[];
extern uint16 tab_curve_near_u16(const uint8 *t, uint16 x);
#define E4BC_SELECT() \
    if (b_FD32_3) { x_E4BC = tab_curve_near_u16(c_6C74C, vb); x_E4BA = c_bd_ign_mpl_pc; } \
    else { x_E4BC = tab_curve_near_u16(c_6C744, vb); x_E4BA = c_bd_ign_mpl_300; }
#endif

#define E4BC_INACTIVE() { b_FD76_13 = 0; i_FBA4 = 0; x_E4BC = 0; x_E4BA = 0; }
#define E4BC_UPDATE() \
    if (b_FD2C_7 || b_FD2C_8) { \
        if (!flag_vb_low_supply && !flt_crank_cam_sync && tco >= c_tco_min_ign_mpl_st && tco <= c_tco_max_ign_mpl_st) { \
            b_FD76_13 = 1; \
            E4BC_SELECT() \
            tab_axis_x_u8(ldpm_tco_3, tco); \
            i_FBA4 = tab_curve_u8(ip_sum_ign_mpl_st__tco); \
        } else E4BC_INACTIVE() \
    } else if (b_FD2C_9 && n_32 < c_n_max_ign_mpl) { \
        if (!flag_vb_low_supply && !flt_crank_cam_sync && tco >= c_tco_min_ign_mpl_is && tco <= c_tco_max_ign_mpl_is) { \
            b_FD76_13 = 1; \
            E4BC_SELECT() \
            i_FBA4 = E4BC_FULL; \
        } else E4BC_INACTIVE() \
    } else E4BC_INACTIVE()

#endif
