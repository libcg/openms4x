/* call_stubs.c - leaf routines that chain a fixed sequence of far calls and
 * return, reached through the program dispatch tables (far-pointer / jmpi
 * tables). Each chain was cross-referenced against the matching 430037
 * dispatch table: every callee has an established 430037 counterpart and the
 * 430037 image carries a byte-identical twin body at the mapped slot, so they
 * build from this file for both programs. Chain stubs and empty (rets-only) callbacks are named by role or address. */
#include "ms43.h"
#include "globals.h"

extern void f_2D4A6(void);
extern void fmon_ign_coil_bank_diag(void);
extern void lam_bank_ramp_update(void);
extern void iga_corr_ramp_step(void);
extern void f_1DD58(void);
extern void ds2_bank0_flt028_031_clr(void);
extern void idle_air_flow_ctrl_step(void);
extern void idle_torque_reserve_calc(void);
extern void isa_pwm_ctrl_update(void);
extern void lam_ch_bank_reset_sel(void);
extern void hw_cc_ch5_ch7_disable_a(void);
extern void hw_cc_ch5_ch7_disable_b(void);
extern void hw_relay_pin_clear(void);
extern void comm_desc_table_init(void);
extern void can_v4200e_state_init(void);
extern void f_62532(void);

void sched_chain_ign_lam_diag(void) /* 430069: 0x3F53E */ { fmon_ign_coil_bank_diag(); f_2D4A6(); iga_corr_ramp_step(); lam_bank_ramp_update(); }
void fmon_chain_1dd58_3afa6_1e232(void) /* 430069: 0x2474A */ { f_1DD58(); lam_ch_bank_reset_sel(); ds2_bank0_flt028_031_clr(); }
void sched_chain_isa_pwm_ctrl(void) /* 430069: 0x31916 */ { idle_air_flow_ctrl_step(); isa_pwm_ctrl_update(); idle_torque_reserve_calc(); }
void sched_chain_5f3d2_5f3bc(void) /* 430069: 0x49698 */ { hw_cc_ch5_ch7_disable_b(); hw_cc_ch5_ch7_disable_a(); }
void sched_chain_5f3d2_5fdde(void) /* 430069: 0x496A2 */ { hw_cc_ch5_ch7_disable_b(); hw_relay_pin_clear(); }
void sys_chain_comm_init(void) /* 430069: 0x61B6E */ { can_v4200e_state_init(); comm_desc_table_init(); f_62532(); }

#if SW_VERSION == 430069
/* stub_noop_1709e, l_170A0, l_170A2: three empty far-table callbacks (430069 only). */
void stub_noop_1709e(void) /* 430069: 0x1709E */ { }
void l_170A0(void) /* 430069: 0x170A0 */ { }
void l_170A2(void) /* 430069: 0x170A2 */ { }
#endif

#if SW_VERSION == 430037
/* f37_3FF68, l37_3FF6A: two empty far-table callbacks (430037 only). */
void f37_3FF68(void) { }
void f37_3FF6A(void) { }
#endif

/* Empty (rets-only) stubs left between routines; each is one rets (DB 00), stub_noop_54276 two in a row. */
#if SW_VERSION == 430037
void f37_1020E(void) { }
#endif
void stub_noop_2b972(void) /* 430069: 0x2B972 */ { }
void stub_noop_31c10(void) /* 430069: 0x31C10 */ { }
#if SW_VERSION == 430037
void f37_51310(void) { }
#endif
void stub_noop_51514(void) /* 430069: 0x51514 */ { }
void stub_noop_51570(void) /* 430069: 0x51570 */ { }
#if SW_VERSION == 430037
void f37_51AC4(void) { }
#endif
#if SW_VERSION == 430069
void stub_noop_54276(void) /* 430069: 0x54276 */ { }
void stub_noop_54278(void) /* 430069: 0x54278 */ { }
#endif
void stub_noop_58b4e(void) /* 430069: 0x58B4E */ { }
void stub_noop_609bc(void) /* 430069: 0x609BC */ { }

/* ---- boot_prog_iface dispatch-table callbacks (0x2FFEC / 0x3FB3C..0x3FB40 in 430069) ---- */

extern uint8 i_F8FE;
extern void f_6387A(void);

#if SW_VERSION == 430069
/* Empty far-table callback stub at 0x3FB3C. */
void cb_noop_3fb3c(void) /* 430069: 0x3FB3C */
{
}

/* Empty far-table callback stub at 0x3FB3E. */
void cb_noop_3fb3e(void) /* 430069: 0x3FB3E */
{
}
#endif

/* Empty far-table callback referenced three times by boot_prog_iface (0x6ED2A). */
void cb_boot_prog_noop(void) /* 430069: 0x2FFEC */
{
}

/* Reset i_F8FE and invoke f_6387A when ACR state ecu_sys_state is 0 or 5. */
void cb_acr_state_reset(void) /* 430069: 0x3FB40 */
{
    if (ecu_sys_state == 0 || ecu_sys_state == 5) {
        i_F8FE = 0;
        f_6387A();
    } else {
        i_F8FE = 1;
    }
}
