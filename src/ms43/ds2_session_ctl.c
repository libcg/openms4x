/* ds2_session_ctl.c - DS2 diagnostic protocol: request dispatch, read/write services, actuator control, memory access (continued).
   Its own translation unit because it calls f37_3F984 through a different prototype than ds2_diag.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "bankrec.h"
#include "bankst.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

inline bit nzw(uint16 x) { return x != 0; }

#define RST(b7, l0, l1, l2, l3, w8, w16, s, k, ad, a0, cnt) \
    b7 = 0; l0 = 0; l1 = 0; l2 = 0; l3 = 0; w8 = 0; w16 = 0; \
    s = k; ad = a0; cnt = 0;

#define RST0 RST(v_40F6D, v_40F74, v_40F76, v_40F78, v_40F7A, v_40F6E, v_40F7C, v_40DB2, c_nr_r_ls_up_mes, v_40DC0, r_ls_up_1, v_40DB0)

#define RST1 RST(v_40F85, v_40F8C, v_40F8E, v_40F90, v_40F92, v_40F86, v_40F94, v_40F20, c_nr_r_ls_up_mes, v_40F2E, r_ls_up_2, v_40F1E)

#define RST2 RST(v_40FAD, v_40FB4, v_40FB6, v_40FB8, v_40FBA, v_40FAE, v_40FBC, v_40DB3, c_nr_r_ls_down_mes, v_40DC2, r_ls_down_1, v_40DB1)

#define RST3 RST(ctr_cycnr_lsh_diag_down_2, v_40FCC, v_40FCE, r_mv_ls_diag_down_2, v_40FD2, v_40FC6, r_mv_ls_diag_down_1, v_40F21, c_nr_r_ls_down_mes, v_40F30, r_ls_down_2, v_40F1F)

extern const uint8 c_abc_inc_vdmtl; /* 430069: 0x70A77 */
extern const uint8 c_abc_max_vdmtl;    /* 430069: 0x70AC2 */
extern const uint8 c_nr_r_ls_down_mes; /* 430069: 0x70C32 */
extern const uint8 c_nr_r_ls_up_mes;   /* 430069: 0x70C33 */
extern uint8 v_4288A[3];

extern void fmon_report(uint8 *a, const uint8 *b);

#if SW_GEN < 430069
#if SW_GEN < 430055
extern void f37_3F984(void);
#endif
#endif

#if SW_GEN < 430066
/* 430037 bank records (bankrec.h): count, sum and mean; cleared field by field over the four banks */
#define RST37 \
    v_40F66.n = 0; v_40F7E.n = 0; v_40FA6.n = 0; v_40FBE.n = 0; \
    v_40F66.l08 = 0; v_40F7E.l08 = 0; v_40FA6.l08 = 0; v_40FBE.l08 = 0; \
    v_40F66.w0E = 0; v_40F7E.w0E = 0; v_40FA6.w0E = 0; v_40FBE.w0E = 0;
#endif

/* ds2_adapt_init_and_reset: adaptation init on start (fmon_obd_cycle_en) and per-bank resets */
void ds2_adapt_init_and_reset(void) /* 430069: 0x407AA */
{
    if (!fmon_obd_cycle_en) {
        fmon_obd_cycle_en = 1;
        if (v_40419 != 0xFF)
            v_40419++;
        tab_axis_x_u8_idx(ldpm_tco_st_8, tco_st);
        t_tco_min = tab_curve_u8_idx(id_t_tco_min__tco_st);
        v_40429 = 0;
        v_4042A = 0;
        v_4042B = 0;
        v_40427 = 0xFF;
        v_4043D = c_abc_max_ect_mec >> 1;
        b_FD48_8 = 0;
        b_FD48_9 = 0;
        b_FD48_10 = 0;
        b_FD48_11 = 0;
        b_FD48_12 = 0;
        b_FD48_13 = 0;
        b_FD48_14 = 0;
        b_FD48_15 = 0;
        b_FD4A_0 = 0;
        v_410D6 = 0;
        v_410D7 = 0;
        v_410D8 = 0;
        v_410D9 = 0;
        x_E1E0 = 0;
        x_E1E2 = 0;
        id_mis_1 = 0;
        id_mis_5 = 0;
        id_mis_3 = 0;
        id_mis_6 = 0;
        id_mis_2 = 0;
        id_mis_4 = 0;
        mis_sum_carb_1 = 0;
        mis_sum_carb_5 = 0;
        mis_sum_carb_3 = 0;
        mis_sum_carb_6 = 0;
        mis_sum_carb_2 = 0;
        mis_sum_carb_4 = 0;
#if SW_GEN >= 430064
        RST0
        RST1
        RST2
        RST3
        b_FD3C_0 = 0;
        b_FD3C_1 = 0;
        b_FD3C_2 = 0;
        b_FD3C_3 = 0;
#else
        RST37
        b_FD3C_0 = 0;
        b_FD3C_1 = 0;
        b_FD3C_2 = 0;
        b_FD3C_3 = 0;
        v_40DB2 = c_nr_r_ls_up_mes;
        v_40F20 = c_nr_r_ls_up_mes;
        v_40DB3 = c_nr_r_ls_down_mes;
        v_40F21 = c_nr_r_ls_down_mes;
#endif
        v40133_mask_clr(1);
        b_FD3C_13 = 0;
        b_FD3C_12 = 0;
        lv_vls_down_afl_1 = 0;
        lv_vls_down_afl_2 = 0;
        lv_vls_down_afr_1 = 0;
        lv_vls_down_afr_2 = 0;
        lv_vls_down_maf_int_puc = 0;
        lv_vls_down_maf_int = 0;
        BANK_B(0).m_40D0F = 0x80;
        BANK_B(1).m_40D0F = 0x80;
        v_403DB = 0;
        maf_int_puc_vls_down = 0;
        maf_int_vls_down = 0;
        BANK_A(1).m_40AB6 = 0;
        BANK_A(1).m_40AB8 = 0;
#if SW_GEN < 430055
        f37_3F984();
#endif
        ds2_bank0_flt028_031_clr();
        if (tps_ad_state == 7) {
            if (!b_FDBE_13)
                fmon_mark_tested_slot(FLT_109);
            else {
                fmon_fault_type = 8;
                FLT_REPORT(FLT_109, c_6D9EC, b_FDBE_13)
            }
            if (!b_FDBE_14)
                fmon_mark_tested_slot(FLT_110);
            else {
                fmon_fault_type = 8;
                FLT_REPORT(FLT_110, c_6DA02, b_FDBE_14)
            }
            if (!b_FDC0_2)
                fmon_mark_tested_slot(FLT_114);
            else {
                fmon_fault_type = 8;
                FLT_REPORT(FLT_114, c_6DA5A, b_FDC0_2)
            }
        }
        if (b_FD56_0) {
            b_FD56_0 = 0;
            FLT_CHECK(FLT_154, c_6DDCA, 1, 1, lv_err_dmtlm)
            if (nzw(FMON(FLT_152).flags & 1)) {
                FLT_CHECK(FLT_152, c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
            }
        }
        if (nzw(FMON(FLT_153).flags & 1)) {
            if (flt_dmtl_valve_stage) {
                fmon_fault_type = 1;
                FLT_CHECK(FLT_153, c_6DDB4, c_abc_inc_vdmtl, c_abc_max_vdmtl, flt_dmtl_valve_stage)
            } else if (b_FD54_15)
                fmon_mark_tested_slot(FLT_153);
        }
        if (b_FD54_15) {
            b_FD54_15 = 0;
            FLT_CHECK(FLT_155, c_6DDE0, 1, 1, b_FDC4_11)
            if (nzw(FMON(FLT_152).flags & 1)) {
                FLT_CHECK(FLT_152, c_6DD9E, c_abc_max_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
            }
        }
#if SW_GEN >= 430064   /* 430037 does not reset the banks again once started */
    } else {
        if (!b_FD3C_0) {
            RST0
        }
        if (!b_FD3C_1) {
            RST1
        }
        if (!b_FD3C_2) {
            RST2
        }
        if (!b_FD3C_3) {
            RST3
        }
#elif SW_GEN >= 430055
    } else {
        if (!b_FD3C_0) {
            v_40F66.n = 0; v_40F66.l08 = 0; v_40F66.w0E = 0; v_40DB2 = c_nr_r_ls_up_mes;
        }
        if (!b_FD3C_1) {
            v_40F7E.n = 0; v_40F7E.l08 = 0; v_40F7E.w0E = 0; v_40F20 = c_nr_r_ls_up_mes;
        }
        if (!b_FD3C_2) {
            v_40FA6.n = 0; v_40FA6.l08 = 0; v_40FA6.w0E = 0; v_40DB3 = c_nr_r_ls_down_mes;
        }
        if (!b_FD3C_3) {
            v_40FBE.n = 0; v_40FBE.l08 = 0; v_40FBE.w0E = 0; v_40F21 = c_nr_r_ls_down_mes;
        }
#endif
    }
}

/* Send 0x22 command byte a through CAN and DS2 protocol FSMs. */
void ds2_can_cmd22_dispatch(uint8 a) /* 430069: 0x62AFA */
{
    v_42896[0] = 0x22;
    v_42896[2] = a;
    can_v4287c_proto_fsm(v_42896);
    v_4288A[0] = 0x22;
    v_4288A[2] = a;
    ds2_v4287a_proto_fsm(v_4288A);
}
