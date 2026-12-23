/* immobilizer.c - EWS immobilizer: code exchange, stored-code check and EEPROM copy */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

extern huge_uint16 * const fc_00250;

struct ecode { uint32 a; uint32 b; uint32 c; uint8 n; };

/* inline bit functions. the terms are written as the bits themselves;
   bits known from a BSET/BCLR just before are folded by the compiler. */
inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

extern const uint16 c_t_max_ecu;
extern const uint8 c_6D7B0[], c_6D7C6[], c_abc_inc_imob, c_abc_inc_tout_imob, c_abc_max_imob, c_abc_max_tout_imob, c_tout_imob;
extern struct ecode i_F9C0;
extern uint16 n_engine, xa_E2EA[1], xw_E2EE, xw_E378, xw_E37A, xw_E37C, xw_E37E, CCM4_FF22, CCM5_FF24, CCM7_FF28;
extern uint32 scratch_u32, x_E37C;
extern bit b_FD34_8;
extern uint8 v_4007F;
extern uint8 xb_E2D3, xb_E2D4, xb_E2D6, xb_E2E6, xb_E2E8, xb_E2EC, xb_E2ED, xb_E2EE, xb_E2EF, xb_E2F1, xb_E2F2;
extern uint8 xb_E2F4, xb_E378, xb_E379, xb_E37A, xb_E37B, xb_E37D, xb_E37E, xb_E7DF, xb_E7E0, xb_E7E1, xb_E7E2;
extern uint8 xb_E7E3, xb_E7E4, xb_E7E5, xb_E7E6, xb_E7E7, e_F160, e_F16C, e_F184, T4CON_FF44, T4IC_FF64;
extern volatile uint16 xw_E2E8, xw_E2EC, xw_vol_u16_E378, T8_F052, e_vol_u16_F184, CC29_FE7A;

extern uint8 ee_read_block(uint16 a, uint16 n, uint8 poll);
extern void flash_rom_call_4arg(huge_uint16 *dst, uint16 *src, uint16 n);

#if SW_VERSION == 430037
inline bit any2(bit a, bit b) { return a || b; }
#endif

/* immo_main: immobilizer code check (32-bit code in x_E2EC, stored codes immo_isn_cur/immo_isn_inv) */
void immo_main(void) /* 430069: 0x2DD6C; name inferred */
{
    uint8 ok;
    uint8 same;
    if (b_FD34_0 && flag_igk_on) {
        if (b_FD80_13) {
            if (b_FD80_15) {
                x_E402 = c_tout_imob;
                if ((FMON(FLT_084).flags & 4) == 4) {
                    FMON(FLT_084).deb = 1;
                    if (flag_igk_on) {
                        fmon_report_notype(FMON_REC(FLT_084), c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob);
                        flt_immo_timeout = fmon_fault_active;
                        if (FMON(FLT_084).st & FMON_ST_TESTED)
                            FLT_CLR(v_410E0, FLT_084);
                    } else
                        fmon_fault_type = 0;
                }
                fmon_fault_type = 8;
                if (flag_igk_on) {
                    fmon_report_notype(FMON_REC(FLT_084), c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob);
                    flt_immo_timeout = fmon_fault_active;
                    if (FMON(FLT_084).st & FMON_ST_TESTED)
                        FLT_CLR(v_410E0, FLT_084);
                } else
                    fmon_fault_type = 0;
                b_FD80_15 = 0;
                b_FD80_14 = 0;
            } else if (b_FD80_14) {
                x_E402 = c_tout_imob;
                if ((FMON(FLT_084).flags & 4) == 4) {
                    FMON(FLT_084).deb = 1;
                    if (flag_igk_on) {
                        fmon_report_notype(FMON_REC(FLT_084), c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob);
                        flt_immo_timeout = fmon_fault_active;
                        if (FMON(FLT_084).st & FMON_ST_TESTED)
                            FLT_CLR(v_410E0, FLT_084);
                    } else
                        fmon_fault_type = 0;
                }
                same = 0;
                xb_E378 = i_FBF7;
                xb_E379 = i_FBF8;
                xb_E2EC = i_FBF9;
                xb_E2ED = i_FBFA;
                xb_E2EE = i_FBFB;
                xb_E2EF = i_FBFC;
                xw_E2EC ^= xw_vol_u16_E378;
                xw_E2EE ^= xw_vol_u16_E378;
                x_E2EC = shl_u32(x_E2EC, i_FBF7 & 0x1F);
                ok = 1;
                if (b_FD34_1) {
                    switch (immo_auth_magic) {
                    case 0x55AA:
                        if (xw_E2EE == 0 && xw_E2EC > 0 && xw_E2EC < 0xFFFF) {
                            v_401E1 = 0;
                            if ((uint16)~x_E2E6 == xw_E2EC &&
                                (i_FBF7 != v_401E8 || (uint32)(uint16)~x_E2E6 == immo_isn_cur))
                                immo_isn_cur = x_E2EC;
                            else
                                immo_isn_cur = ~x_E2EC;
                        } else {
                            immo_isn_cur = ~x_E2EC;
                            v_401E1 = 2;
                            x_E2CE = 0;
                        }
                        break;
                    case 0xFFFF:
                        if (xw_E2EE == 0 && xw_E2EC > 0 && xw_E2EC < 0xFFFF) {
                            if (v_401E1 == 2) {
                                x_E2CE = xw_E2EC;
                                v_401E1--;
                                same = 1;
                            } else if (xw_E2EC == x_E2CE) {
                                if (v_401E1 > 0) {
                                    v_401E1 = v_401E1 - 1;
                                    same = 1;
                                } else
                                    immo_isn_cur = x_E2EC;
                            } else {
                                x_E2CE = xw_E2EC;
                                immo_isn_cur = ~x_E2EC;
                                v_401E1 = 1;
                            }
                        } else {
                            immo_isn_cur = ~x_E2EC;
                            v_401E1 = 2;
                            x_E2CE = 0;
                        }
                        break;
                    }
                }
                if (same == 0) {
                    if (x_E2EC == immo_isn_cur) {
                        x_E2E4 = 0;
                    } else {
                        ok = 0;
                        if (!b_FD34_1) {
                            for (v_401E7 = 0; (sint16)v_401E7 < 0xC8 && ok == 0; v_401E7++) {
                                if ((immo_isn_cur = immo_code_next(immo_isn_cur, ~x_E2E6)) == x_E2EC) {
                                    x_E2E4 = 0;
                                    ok = 1;
                                }
                            }
                        }
                    }
                    if (ok != 1) {
                        if (b_FD34_1)
                            fmon_fault_type = (FMON(FLT_083).flags & FMON_FL_TYPE) | 2;
                        else if (i_FBF7 == v_401E8 && (uint16)~x_E2E6 == xw_E2EC)
                            fmon_fault_type = (FMON(FLT_083).flags & FMON_FL_TYPE) | 4;
                        else
                            fmon_fault_type = (FMON(FLT_083).flags & FMON_FL_TYPE) | 8;
                        immo_isn_cur = ~immo_isn_inv;
                        if (x_E2E4 != 0x55AA) {
                            x_E2DC = ~x_E2EC;
                            x_E2E0 = ~immo_isn_cur;
                            x_E2E4 = 0x55AA;
                        }
                    }
                    if (flag_igk_on) {
                        fmon_report_notype(FMON_REC(FLT_083), c_6D7B0, c_abc_inc_imob, c_abc_max_imob);
                        b_FDBC_3 = fmon_fault_active;
                        if (FMON(FLT_083).st & FMON_ST_TESTED)
                            FLT_CLR(v_410E0, FLT_083);
                    } else
                        fmon_fault_type = 0;
                    if (!b_FDBC_3) {
                        if (FMON(FLT_083).deb == 0 && ok == 1) {
                            if (b_FD34_1) {
                                b_FD34_1 = 0;
                                x_E2E6 = x_E2E8 = ~(uint16)immo_isn_cur;
                                xb_E2E8 = ~xb_E2E8;
                                xa_E2EA[0] = ~x_E2E8;
                                immo_auth_magic = 0x55AA;
                                v_401E8 = i_FBF7;
                                v_401E0 = 0;
                            }
                            immo_isn_inv_bak = immo_isn_inv = ~immo_isn_cur;
                            xb_E2F2 = ~xb_E2F2;
                            xb_E2F1 = ~xb_E2F1;
                            v_4084E = ~immo_isn_inv_bak;
                            xb_E7DF = tipr_syn_ee_code;
                            xb_E7E0 = tipr_syn_ee_code ^ 1;
                            xb_E7E1 = tipr_syn_ee_code ^ 2;
                            xb_E7E2 = tipr_syn_ee_code ^ 4;
                            xb_E7E3 = tipr_syn_ee_code ^ 8;
                            xb_E7E4 = tipr_syn_ee_code ^ 0x10;
                            xb_E7E5 = tipr_syn_ee_code ^ 0x20;
                            xb_E7E6 = tipr_syn_ee_code ^ 0x40;
                            xb_E7E7 = tipr_syn_ee_code ^ 0x80;
                            x_E402 = 0;
                            immo_cc_rx_disable();
                            b_FD34_0 = 0;
                            immo_cutout_flags_update();
                            if (ecu_sys_state == 5 || ecu_sys_state == 0 || ecu_sys_state == 4)
                                x_E41E = c_t_max_ecu + 2;
                        }
                    } else {
                        if (b_FD34_1) {
                            b_FD34_1 = 0;
                            if (v_401E1 == 0)
                                v_401E0 = 3;
                            else
                                v_401E0 = 2;
                        }
                        x_E402 = 0;
                        immo_cc_rx_disable();
                        b_FD34_0 = 0;
                    }
                }
                if (flag_igk_on) {
                    fmon_report_notype(FMON_REC(FLT_084), c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob);
                    flt_immo_timeout = fmon_fault_active;
                    if (FMON(FLT_084).st & FMON_ST_TESTED)
                        FLT_CLR(v_410E0, FLT_084);
                } else
                    fmon_fault_type = 0;
                b_FD80_14 = 0;
            }
        } else {
            immo_cc_rx_arm();
        }
    } else {
        x_E402 = 0;
        immo_cc_rx_disable();
    }
}

/* immo_stored_code_verify: immobilizer stored-code check against the ROM code table at fc_00250 */
/* immo_exchange_start (037 32246): immobilizer start: tipr_syn_calc, the exchange bytes xb_E7DF..xb_E7E7 cleared, the stored
 * code immo_isn_cur = ~immo_isn_inv, the timeout x_E402 = c_tout_imob, b_FD34_0 set; then FLT_083 and FLT_084 start their
 * debounce at 1 and are reported once, then immo_cc_rx_arm */
void immo_exchange_start(void) /* 430069: 0x2E358 */
{
    tipr_syn_calc();
    xb_E7DF = 0;
    xb_E7E0 = 0;
    xb_E7E1 = 0;
    xb_E7E2 = 0;
    xb_E7E3 = 0;
    xb_E7E4 = 0;
    xb_E7E5 = 0;
    xb_E7E6 = 0;
    xb_E7E7 = 0;
    immo_isn_cur = ~immo_isn_inv;
    x_E402 = c_tout_imob;
    b_FD34_0 = 1;
    FMON(FLT_083).deb = 1;
    FLT_REPORT4(FLT_083, c_6D7B0, c_abc_inc_imob, c_abc_max_imob, b_FDBC_3)
    FMON(FLT_084).deb = 1;
    FLT_REPORT4C(FLT_084, c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob, flt_immo_timeout)
    immo_cc_rx_arm();
}

/* immo_state_machine (037 32306): immobilizer override / test-mode state machine (v_401E2: 1/2 -> 0x5A/0xA5) */
#if SW_VERSION == 430037
#define IMMO_SET_CUTOUT() \
    (cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_knock | fcut_req_overrun)
#define IMMO_SET_IGN_CUT() \
    (fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req), \
     fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req), \
     fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req), \
     fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req), \
     fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req), \
     fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req))
#else
#define IMMO_SET_CUTOUT() \
    (cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_knock | fcut_req_overrun)
#define IMMO_SET_IGN_CUT() \
    (fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km), \
     fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km), \
     fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km), \
     fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km), \
     fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km), \
     fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km))
#endif

/* Immobilizer authentication and fuel/ignition cutout state machine. */
void immo_state_machine(void) /* 430069: 0x2E418 */
{
    switch (v_401E2) {
    case 2:
    case 1:
        if (flag_igk_on && opst_stop && (b_FDBC_3 || flt_immo_timeout) &&
            v_401E3 >= 0x16 && v_401E3 <= 0xDB) {
            x_E402 = 0;
            immo_cc_rx_disable();
            b_FD34_0 = 0;
            immo_cutout_flags_update();
            b_FD34_2 = 1;
            if (v_401E2 == 2) {
                fcut_req_overrun = 0x3F;
                IMMO_SET_CUTOUT();
                v_401E2 = 0x5A;
            } else {
                fcut_cyl1_req = 1;
                fcut_cyl2_req = 1;
                fcut_cyl3_req = 1;
                fcut_cyl4_req = 1;
                fcut_cyl5_req = 1;
                fcut_cyl6_req = 1;
                IMMO_SET_IGN_CUT();
                v_401E2 = 0xA5;
            }
        } else {
            v_401E2 = 0;
        }
        break;
    case 0x5A:
        if (v_4007F <= v_401E3 + 2 && v_4007F >= v_401E3 - 2) {
            b_FD34_8 = 1;
            fcut_req_overrun = 0;
            IMMO_SET_CUTOUT();
        } else if (b_FD34_8) {
            fcut_req_overrun = 0x3F;
            IMMO_SET_CUTOUT();
            v_401E2 = 0;
        }
        break;
    case 0xA5:
        if (v_4007F <= v_401E3 + 2 && v_4007F >= v_401E3 - 2) {
            b_FD34_8 = 1;
            fcut_cyl1_req = 0;
            fcut_cyl2_req = 0;
            fcut_cyl3_req = 0;
            fcut_cyl4_req = 0;
            fcut_cyl5_req = 0;
            fcut_cyl6_req = 0;
            IMMO_SET_IGN_CUT();
        } else if (b_FD34_8) {
            fcut_cyl1_req = 1;
            fcut_cyl2_req = 1;
            fcut_cyl3_req = 1;
            fcut_cyl4_req = 1;
            fcut_cyl5_req = 1;
            fcut_cyl6_req = 1;
            IMMO_SET_IGN_CUT();
            v_401E2 = 0;
        }
        break;
    }
}

#undef IMMO_SET_CUTOUT
#undef IMMO_SET_IGN_CUT

/* Verify immobilizer rolling code against ROM table fc_00250. */
void immo_stored_code_verify(void) /* 430069: 0x2E76C */
{
    huge_uint16 *p;
    uint16 k;
    uint8 c;
    scratch_u32 = immo_isn_inv_bak;
    ((uint8 *)&scratch_u32)[3] = ~((uint8 *)&scratch_u32)[3];
    LO_BYTE(scratch_u32) = ~LO_BYTE(scratch_u32);
    x_E37C = v_4084E;
    ((uint8 *)&x_E37C)[2] = ~((uint8 *)&x_E37C)[2];
    HI_BYTE(x_E37C) = ~HI_BYTE(x_E37C);
    if (~immo_isn_inv == scratch_u32 || ~immo_isn_inv == x_E37C)
        scratch_u32 = ~immo_isn_inv;
    else if (~v_4084E != immo_isn_inv_bak) {
        immo_ee_read();
        scratch_u32 = ~immo_isn_inv;
    }
    if (xb_E2D6 == xb_E2F4 || xb_E2D6 == v_40852)
        c = xb_E2D6;
    else if (xb_E2F4 == v_40852)
        c = xb_E2F4;
    else
        c = 0;
    if (c == 0x33) {
        p = fc_00250;
        if (p[9] == p[10] || p[9] == p[11])
            immo_code_word = p[9];
        else if (p[10] == p[11])
            immo_code_word = p[10];
        else
            immo_code_word = 0xAA55;
        if ((immo_code_word == 0xFFFF || immo_code_word == 0xFEFE) && *p != 0xFFFF)
            k = 0;
        else if (immo_code_word == 0xECEC && p[3] != 0xFFFF)
            k = 3;
        else if (immo_code_word == 0xC8C8 && p[6] != 0xFFFF)
            k = 6;
        else
            k = 0xFFFF;
        if (k == 0xFFFF)
            immo_auth_magic = 0xFFFF;
        else {
            immo_auth_magic = 0x55AA;
            xw_E37C = *(p + 1 + k);
            xb_E37D = ~xb_E37D;
            xw_E37E = *(p + 2 + k);
            xb_E37E = ~xb_E37E;
            if (~p[k] == xw_E37C || ~p[k] == xw_E37E)
                xw_E37C = ~p[k];
            else if (*(p + 1 + k) != ~*(p + 2 + k))
                immo_auth_magic = 0xAA55;
        }
        if (immo_auth_magic == 0x55AA)
            scratch_u32 = immo_code_next(scratch_u32, xw_E37C);
        v_40852 = 0xFF;
        xb_E2F4 = 0xFF;
        xb_E2D6 = 0xFF;
    }
    immo_isn_cur = scratch_u32;
    immo_isn_inv_bak = immo_isn_inv = ~scratch_u32;
    xb_E2F2 = ~xb_E2F2;
    xb_E2F1 = ~xb_E2F1;
    v_4084E = ~immo_isn_inv_bak;
}

void immo_run_check(void) /* 430069: 0x2EAD8; name inferred */
{
    uint8 r;
    if (x_E2D6 < 0x33) {
        if (n_engine > 0x05DC) {
            x_E2D6++;
            x_E2F4++;
            v_40852++;
        } else {
            x_E2D6 = 0;
            x_E2F4 = 0;
            v_40852 = 0;
        }
    } else {
        if (!b_FD34_7) {
            immo_stored_code_verify();
            b_FD34_7 = 1;
        }
        if (!b_FD34_6) {
            r = immo_ee_write_b(2);
            if (r == 1 || r == 2)
                b_FD34_6 = 1;
        }
    }
}

/* immo_rom_record_select: immobilizer: pick the valid code record from the ROM table at fc_00250 */
void immo_rom_record_select(void) /* 430069: 0x2ECA0 */
{
    huge_uint16 *p;
    uint16 k;
    p = fc_00250;
    if (p[9] == p[10] || p[9] == p[11])
        immo_code_word = p[9];
    else if (p[10] == p[11])
        immo_code_word = p[10];
    else
        immo_code_word = 0xAA55;
    if ((immo_code_word == 0xFFFF || immo_code_word == 0xFEFE) && *p != 0xFFFF)
        k = 0;
    else if (immo_code_word == 0xECEC && p[3] != 0xFFFF)
        k = 3;
    else if (immo_code_word == 0xC8C8 && p[6] != 0xFFFF)
        k = 6;
    else
        k = 0xFFFF;
    if (k == 0xFFFF) {
        immo_auth_magic = 0xFFFF;
        x_E2EA = 0xFFFF;
        x_E2E8 = 0xFFFF;
        x_E2E6 = 0xFFFF;
        return;
    }
    immo_auth_magic = 0x55AA;
    xw_E378 = *(p + 1 + k);
    xb_E379 = ~xb_E379;
    xw_E37A = *(p + 2 + k);
    xb_E37A = ~xb_E37A;
    if (~p[k] == xw_E378 || ~p[k] == xw_E37A) {
        x_E2E6 = x_E2E8 = p[k];
        xb_E2E8 = ~xb_E2E8;
        x_E2EA = ~x_E2E8;
        return;
    }
    if (*(p + 1 + k) == ~*(p + 2 + k)) {
        x_E2E8 = *(p + 1 + k);
        xa_E2EA[0] = ~xw_E2E8;
        x_E2E6 = xw_E2E8;
        xb_E2E6 = ~xb_E2E6;
        return;
    }
    immo_auth_magic = 0xAA55;
    x_E2E6 = p[k];
    x_E2E8 = *(p + 1 + k);
    x_E2EA = *(p + 2 + k);
}

/* immo_flash_record_program: immobilizer: program code record and state markers into the flash table at fc_00250 */
void immo_flash_record_program(void) /* 430069: 0x2EF40 */
{
    huge_uint16 *p;
    uint16 k;
    p = fc_00250;
#pragma c166cc kcmpany
    if (immo_code_word == 0xFFFF && *p != 0xFFFF) {
        immo_flash_prog_sig = 0xFEFE;
        flash_unlock_key0 = 0x65;
        flash_unlock_key1 = 0xAC;
        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        flash_rom_call_4arg(p + 9, &immo_flash_prog_sig, 2);
        flash_rom_call_4arg(p + 10, &immo_flash_prog_sig, 2);
        flash_rom_call_4arg(p + 11, &immo_flash_prog_sig, 2);
        flash_unlock_key0 = 0;
        flash_unlock_key1 = 0;
        flash_unlock_key2 = 0;
        flash_unlock_key3 = 0;
        immo_flash_prog_sig = 0;
        return;
    }
    if ((immo_code_word == 0xFEFE && immo_flash_prog_sig == 0xEEEE) ||
        (immo_code_word == 0xECEC && immo_flash_prog_sig == 0xCCCC)) {
        flash_unlock_key0 = 0x65;
        flash_unlock_key1 = 0xAC;
        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        flash_rom_call_4arg(p + 9, &immo_flash_prog_sig, 2);
        flash_rom_call_4arg(p + 10, &immo_flash_prog_sig, 2);
        flash_rom_call_4arg(p + 11, &immo_flash_prog_sig, 2);
        flash_unlock_key0 = 0;
        flash_unlock_key1 = 0;
        flash_unlock_key2 = 0;
        flash_unlock_key3 = 0;
        return;
    }
    if (immo_code_word == 0xFEFE || immo_code_word == 0xECEC || immo_code_word == 0xC8C8)
        k = 0x55AA;
    else if (immo_code_word == 0xFFFF && *p == 0xFFFF && p[1] == 0xFFFF && p[2] == 0xFFFF)
        k = 0;
    else if (immo_code_word == 0xEEEE && p[3] == 0xFFFF && p[4] == 0xFFFF && p[5] == 0xFFFF)
        k = 3;
    else if (immo_code_word == 0xCCCC && p[6] == 0xFFFF && p[7] == 0xFFFF && p[8] == 0xFFFF)
        k = 6;
    else
        k = 0xAA55;
#pragma c166cc kcmpany off
    if (k == 0x55AA) {
        immo_auth_magic = 0x55AA;
        return;
    }
    if (k == 0xAA55) {
        immo_auth_magic = 0xAA55;
        return;
    }
    immo_auth_magic = 0xFFFF;
    xw_E378 = x_E2E8;
    xb_E379 = ~xb_E379;
    xw_E37A = x_E2EA;
    xb_E37A = ~xb_E37A;
    if (~x_E2E6 == xw_E378 || ~x_E2E6 == xw_E37A)
        xw_E378 = x_E2E6;
    else if (~x_E2EA == x_E2E8) {
        xw_E378 = x_E2E8;
        xb_E378 = ~xb_E378;
    } else
        immo_auth_magic = 0xAA55;
    if (immo_auth_magic == 0xFFFF && (k == 0 || k == 3 || k == 6)) {
        flash_unlock_key0 = 0x65;
        flash_unlock_key1 = 0xAC;
        flash_unlock_key2 = 0xCA;
        flash_unlock_key3 = 0x35;
        flash_rom_call_4arg(p + k, &xw_E378, 2);
        xb_E378 = ~xb_E378;
        flash_rom_call_4arg(p + 1 + k, &xw_E378, 2);
        xw_E378 = ~xw_E378;
        flash_rom_call_4arg(p + 2 + k, &xw_E378, 2);
        if (k == 0)
            k = 0xFEFE;
        else if (k == 3)
            k = 0xECEC;
        else
            k = 0xC8C8;
        flash_rom_call_4arg(p + 9, &k, 2);
        flash_rom_call_4arg(p + 10, &k, 2);
        flash_rom_call_4arg(p + 11, &k, 2);
        flash_unlock_key0 = 0;
        flash_unlock_key1 = 0;
        flash_unlock_key2 = 0;
        flash_unlock_key3 = 0;
        immo_auth_magic = 0x55AA;
    }
}

/* immo_ee_read: immobilizer: restore the stored code from the two EEPROM-image blocks read into i_F9C0 */
void immo_ee_read(void) /* 430069: 0x2F328; name inferred */
{
    struct ecode *p;
    uint16 e = 0;
    b_FD34_4 = 0;
    b_FD34_5 = 0;
    if (immo_code_word == 0xFEFE || immo_code_word == 0xECEC || immo_code_word == 0xC8C8) {
        p = &i_F9C0;
        if (ee_read_block(0x18, 14, 1) == 1) {
            v_401E8 = p->n;
            scratch_u32 = p->b;
            ((uint8 *)&scratch_u32)[3] = ~((uint8 *)&scratch_u32)[3];
            LO_BYTE(scratch_u32) = ~LO_BYTE(scratch_u32);
            x_E37C = p->c;
            ((uint8 *)&x_E37C)[2] = ~((uint8 *)&x_E37C)[2];
            HI_BYTE(x_E37C) = ~HI_BYTE(x_E37C);
            if (~p->a == scratch_u32 || ~p->a == x_E37C) {
                immo_isn_inv_bak = immo_isn_inv = p->a;
                xb_E2F2 = ~xb_E2F2;
                xb_E2F1 = ~xb_E2F1;
                v_4084E = ~immo_isn_inv_bak;
                immo_isn_cur = ~immo_isn_inv;
            } else if (p->b == ~p->c) {
                immo_isn_inv = immo_isn_inv_bak = p->b;
                xb_E2D4 = ~xb_E2D4;
                xb_E2D3 = ~xb_E2D3;
                v_4084E = ~immo_isn_inv_bak;
                immo_isn_cur = ~immo_isn_inv;
            } else {
                e = 0xFFFF;
                b_FD34_4 = 1;
            }
        } else {
            e = 0xFFFF;
            b_FD34_4 = 1;
        }
        if (e != 0) {
            e = 0;
            if (ee_read_block(10, 14, 1) == 1) {
                v_401E8 = p->n;
                scratch_u32 = p->b;
                ((uint8 *)&scratch_u32)[3] = ~((uint8 *)&scratch_u32)[3];
                LO_BYTE(scratch_u32) = ~LO_BYTE(scratch_u32);
                x_E37C = p->c;
                ((uint8 *)&x_E37C)[2] = ~((uint8 *)&x_E37C)[2];
                HI_BYTE(x_E37C) = ~HI_BYTE(x_E37C);
                if (~p->a == scratch_u32 || ~p->a == x_E37C) {
                    immo_isn_inv_bak = immo_isn_inv = p->a;
                    xb_E2F2 = ~xb_E2F2;
                    xb_E2F1 = ~xb_E2F1;
                    v_4084E = ~immo_isn_inv_bak;
                    immo_isn_cur = ~immo_isn_inv;
                } else if (p->b == ~p->c) {
                    immo_isn_inv = immo_isn_inv_bak = p->b;
                    xb_E2D4 = ~xb_E2D4;
                    xb_E2D3 = ~xb_E2D3;
                    v_4084E = ~immo_isn_inv_bak;
                    immo_isn_cur = ~immo_isn_inv;
                } else {
                    e = 0xFFFF;
                    b_FD34_5 = 1;
                }
            } else {
                e = 0xFFFF;
                b_FD34_5 = 1;
            }
            if (e != 0)
                immo_isn_cur = 0;
        }
    } else
        immo_isn_cur = 0;
}

/* Combine immobilizer and safety cutout flags into cyl_fuel_cut_mask. */
void immo_cutout_flags_update(void) /* 430069: 0x2FCE4 */
{
    b_FD34_3 = 0;
    fcut_req_overrun = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
    fcut_cyl1_req = 0;
    fcut_cyl2_req = 0;
    fcut_cyl3_req = 0;
    fcut_cyl4_req = 0;
    fcut_cyl5_req = 0;
    fcut_cyl6_req = 0;
#if SW_VERSION == 430037   /* 430037: no fcut_all_req_ign / fcut_all_req_km terms */
    fcut_cyl1_active = any2(fcut_cyl1_ign_req, fcut_cyl1_req);
    fcut_cyl2_active = any2(fcut_cyl2_ign_req, fcut_cyl2_req);
    fcut_cyl3_active = any2(fcut_cyl3_ign_req, fcut_cyl3_req);
    fcut_cyl4_active = any2(fcut_cyl4_ign_req, fcut_cyl4_req);
    fcut_cyl5_active = any2(fcut_cyl5_ign_req, fcut_cyl5_req);
    fcut_cyl6_active = any2(fcut_cyl6_ign_req, fcut_cyl6_req);
#else
    fcut_cyl1_active = any4(fcut_cyl1_ign_req, fcut_cyl1_req, fcut_all_req_ign, fcut_all_req_km);
    fcut_cyl2_active = any4(fcut_cyl2_ign_req, fcut_cyl2_req, fcut_all_req_ign, fcut_all_req_km);
    fcut_cyl3_active = any4(fcut_cyl3_ign_req, fcut_cyl3_req, fcut_all_req_ign, fcut_all_req_km);
    fcut_cyl4_active = any4(fcut_cyl4_ign_req, fcut_cyl4_req, fcut_all_req_ign, fcut_all_req_km);
    fcut_cyl5_active = any4(fcut_cyl5_ign_req, fcut_cyl5_req, fcut_all_req_ign, fcut_all_req_km);
    fcut_cyl6_active = any4(fcut_cyl6_ign_req, fcut_cyl6_req, fcut_all_req_ign, fcut_all_req_km);
#endif
    ecu_diag_mode_flags &= 0xFD;
}

/* Arm immobilizer capture/compare receiver and status bits. */
void immo_cc_rx_arm(void) /* 430069: 0x5FDA8 */
{
    b_FD82_2 = 1;
    b_FD80_13 = 1;
    b_FD80_14 = 0;
    b_FD80_15 = 0;
    i_FBFD = 0x60;
    _bfld(CCM7_FF28, CCM_CH1, 0x00E0);
    CC29_FE7A = T8_F052 + 0x0017;
    _bfld(e_vol_u16_F184, MASK_LO8, 0x0077);
}

void immo_cc_rx_disable(void) /* 430069: 0x5FDD0 */ { e_F184 = 0; _bfld(CCM7_FF28, CCM_CH1, 0); b_FD80_13 = 0; }

/* immo_timeout_fault_handle (037 f37_321D0 at 0x321CC): immobilizer timeout fault FLT_084 with error type 4, debounced by
 * c_abc_max_tout_imob in both steps; then a pending b_FD34_1 request is taken (v_401E0 = 2) */
void immo_timeout_fault_handle(void) /* 430069: 0x2E2DE */
{
    fmon_fault_type = 4;
    FLT_REPORT4C(FLT_084, c_6D7C6, c_abc_max_tout_imob, c_abc_max_tout_imob, flt_immo_timeout)
    if (b_FD34_1) {
        b_FD34_1 = 0;
        v_401E0 = 2;
    }
}
