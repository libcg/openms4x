/* obd.c - OBD-II services: mode dispatch, PID replies, DTC counts */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

struct t22w { uint8 b0; uint8 b1; uint16 *q2; uint16 *q4; uint16 *q6; uint16 *q8; uint8 pad[12]; };

struct rq { uint16 w0; uint16 w2; uint16 w4; uint16 w6; uint16 w8; uint16 wA; uint8 bC; uint8 bD; };

#define T fmem_active_ids[v_40095]

extern const struct t22w c_6D08E[];
extern const uint16 c_dtc_mis_frs;   /* 430069: 0x703B0 */
extern const uint16 c_dtc_mis_multi; /* 430069: 0x703B2 */
extern const uint16 c_dtc_mis_t_seg; /* 430069: 0x703B4 */
extern const uint8 c_6C198[6];
extern const uint8 c_6C1B0;
extern const uint8 c_conf_eobd;   /* 430069: 0x70B1F; name inferred */
extern const uint8 c_vls_lam_afl; /* 430069: 0x70DB3 */
extern const uint8 c_vls_lam_afr; /* 430069: 0x70DB4 */
extern struct rq v_rq_40588, v_rq_40596;
extern struct s12b v_411E4[0xA2];

/* PID_LOAD reply: 430069 passes a pre-scaled byte straight to the store (obd_pid_reply_u8); 430037 passes
 * the full 16-bit load to a scale-and-store entry (f37_14E26) that saturates before storing. */
#if SW_GEN >= 430066
extern void obd_pid_reply_air_stat(uint8 a);
#define REPLY12()   obd_pid_reply_air_stat((uint8)sa_pump_relay_cmd)
#define REPLY4_CUR  obd_calculated_load
#define REPLY4_REC  fmem_snapshot_obd_load
#define PID_LOAD_REPLY(a)  obd_pid_reply_u8(a)
#else
#if SW_VARIANT_70
void f70_16BDA(uint16 a);
#define PID_LOAD_REPLY(a)  f70_16BDA(a)
#elif SW_GEN >= 430064
void f64_14FB4(uint16 a);
#define PID_LOAD_REPLY(a)  f64_14FB4(a)
#elif SW_GEN >= 430056
void f56_14FA4(uint16 a);
#define PID_LOAD_REPLY(a)  f56_14FA4(a)
#elif SW_GEN >= 430055
void f55_14FA4(uint16 a);
#define PID_LOAD_REPLY(a)  f55_14FA4(a)
#else
void f37_14E26(uint16 a);
#define PID_LOAD_REPLY(a)  f37_14E26(a)
#endif
#define REPLY4_CUR  eng_load
#define REPLY4_REC  ((uint16)fmem_snapshot_obd_load << 8)
/* PID_SEC_AIR reply (obd_pid_reply_air_stat) takes no argument in 430037/430056 */
extern void obd_pid_reply_air_stat(void);
#define REPLY12()   obd_pid_reply_air_stat()
#endif

/* obd_pid_reply_u8: store one reply byte and the fixed reply length (7). The 430069 PID_LOAD reply and the
 * single-byte PID replies share this body; in 430037 it is the tail store reached via f37_14E26. */
void obd_pid_reply_u8(uint8 a) /* 430069: 0x1503C; 430037: 0x14EAC */
{
    obd_tx_d0 = a;
    obd_tx_len = 7;
}

#if SW_GEN < 430055
extern const uint8 c37_70AE5;
/* f37_14E26 (430037): OBD PID calculated load encoder (saturating a / c37_70AE5). */
void f37_14E26(uint16 a)
{
    if ((uint8)(a >> 8) >= c37_70AE5)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = (uint8)(a / c37_70AE5);
    obd_tx_len = 7;
}
#elif SW_GEN < 430056
extern const uint8 c55_70B63;
/* f55_14FA4 (430055): OBD PID calculated load encoder (saturating a / c55_70B63). */
void f55_14FA4(uint16 a)
{
    if ((uint8)(a >> 8) >= c55_70B63)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = (uint8)(a / c55_70B63);
    obd_tx_len = 7;
}
#elif SW_VARIANT_70
extern const uint8 c70_70B6A;
/* f70_16BDA (430070): OBD PID calculated load encoder (saturating a / c70_70B6A). */
void f70_16BDA(uint16 a)
{
    if ((uint8)(a >> 8) >= c70_70B6A)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = (uint8)(a / c70_70B6A);
    obd_tx_len = 7;
}
#elif SW_GEN < 430064
extern const uint8 c56_70B65;
/* f56_14FA4 (430056): OBD PID calculated load encoder (saturating a / c_maf_max_v56). */
void f56_14FA4(uint16 a)
{
    if ((uint8)(a >> 8) >= c_maf_max_v56)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = (uint8)(a / c_maf_max_v56);
    obd_tx_len = 7;
}
#elif SW_GEN < 430066
extern const uint8 c64_70B7B;
/* f64_14FB4 (430064): OBD PID calculated load encoder (saturating a / c64_70B7B). */
void f64_14FB4(uint16 a)
{
    if ((uint8)(a >> 8) >= c64_70B7B)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = (uint8)(a / c64_70B7B);
    obd_tx_len = 7;
}
#endif

/* obd_pid_reply_temp: OBD PID coolant/IAT temperature encoder (0.75 * raw + offset). */
void obd_pid_reply_temp(uint8 a) /* 430069: 0x1504A; 430037: 0x14E52 */
{
    obd_tx_d0 = sub_u8_sat(f_518F6(a, 0xC0), 8);
    obd_tx_len = 7;
}

/* obd_pid_reply_fuel_trim: OBD PID fuel-trim encoder ((a >> 9) + 0x40 saturating). */
void obd_pid_reply_fuel_trim(uint16 a) /* 430069: 0x1506E; 430037: 0x14E76 */
{
    obd_tx_d0 = add_u8_sat((uint8)(a >> 9), 0x40);
    obd_tx_len = 7;
}

/* obd_pid_reply_rpm: OBD PID engine RPM encoder (a << 2, big-endian 2-byte reply). */
void obd_pid_reply_rpm(uint16 a) /* 430069: 0x1508C; 430037: 0x14E94 */
{
    a <<= 2;
    obd_tx_d0 = (uint8)(a >> 8);
    obd_tx_d1 = (uint8)a;
    obd_tx_len = 8;
}

/* obd_pid_reply_ign_adv: OBD PID ignition timing advance encoder. */
void obd_pid_reply_ign_adv(uint8 a) /* 430069: 0x150B2; 430037: 0x14EBA */
{
    obd_tx_d0 = f_518F6(add_u8_sat(a, 0x6C), 0xC0);
    obd_tx_len = 7;
}

/* obd_pid_reply_maf: OBD PID MAF airflow encoder (saturating a * 7, big-endian 2-byte reply). */
void obd_pid_reply_maf(uint16 a) /* 430069: 0x150D8; 430037: 0x14EE0 */
{
    if (a > 0x2492)
        a = 0xFFFF;
    else
        a *= 7;
    obd_tx_d0 = (uint8)(a >> 8);
    obd_tx_d1 = (uint8)a;
    obd_tx_len = 8;
}

/* obd_pid_reply_tps: OBD PID throttle position encoder (430069: a >> 2; 430037: scaled via div_frac_u8_sat). */
void obd_pid_reply_tps(uint16 a) /* 430069: 0x15102; 430037: 0x14F0A */
{
#if SW_GEN >= 430066
    obd_tx_d0 = (uint8)(a >> 2);
#else
    obd_tx_d0 = div_frac_u8_sat(a, 0xB333);
#endif
    obd_tx_len = 7;
}

#if SW_GEN >= 430064
/* obd_pid_reply_speed: store one reply byte and the fixed reply length (7), the PID_SPEED reply. In 430069 this is a
 * second copy of the obd_pid_reply_u8 body. 430037 has only one such body (0x14EAC, obd_pid_reply_u8), and its callers of
 * obd_pid_reply_speed reach that body (150A4 -> 14EAC), so obd_pid_reply_speed is not defined separately there. */
void obd_pid_reply_speed(uint8 a) /* 430069: 0x150A4 */
{
    obd_tx_d0 = a;
    obd_tx_len = 7;
}
#endif

/* PID reply encoders next to obd_pid_reply_u8: each stores one reply data byte (obd_tx_d0) and the reply length (7). */

#if SW_GEN >= 430066
void obd_pid_reply_air_stat(uint8 a) /* 430069: 0x15112; 430037: 0x14F24 */
{
    if (a != 0)
        obd_tx_d0 = 1;
    else
        obd_tx_d0 = 4;
    obd_tx_len = 7;
}
#else
#if SW_GEN >= 430056 && SW_GEN < 430066
extern bit b56_FDC8_12;
#elif SW_GEN >= 430055 && SW_GEN < 430056
extern bit b55_FDC6_12;
#endif
void obd_pid_reply_air_stat(void) /* 430069: 0x15112; 430037: 0x14F24 */
{
#if SW_GEN >= 430056 && SW_GEN < 430066
    if (b56_FDC8_12)
#elif SW_GEN >= 430055 && SW_GEN < 430056
    if (b55_FDC6_12)
#else
    if (b_FDC4_12)
#endif
        obd_tx_d0 = 1;
    else
        obd_tx_d0 = 4;
    obd_tx_len = 7;
}
#endif

void obd_pid_reply_o2_present(void) /* 430069: 0x1512E; 430037: 0x14F3E */
{
    if (eol_test_mode == 2)
        obd_tx_d0 = 0x33;
    else
        obd_tx_d0 = 3;
    obd_tx_len = 7;
}

void obd_dtc_count(void) /* 430069: 0x14220; name inferred */
{
    uint8 i;
    uint8 n;
    uint8 m;
    for (n = 0; n < OBD_EXTRA_MAX; n++)
        v_40502[n] = 0;
    n = 0;
    if (FMON(FLT_085).flags & 0x20) {
        for (i = 0; i < 6; i++) {
            if (v_411E4[c_6C198[i]].a & FMON_ST_STORED) {
                v_40502[n++] = c_dtc_mis_t_seg;
                i = 6;
            }
        }
    }
    for (i = 0; i < c_6C1B0; i++) {
        if ((v_411E4[c_6C198[i]].a & 0x84) == 0x84) {
            v_40502[n++] = c_dtc_mis_frs;
            i = c_6C1B0;
        }
    }
    m = 0;
    for (i = 0; i < 6; i++)
        m |= v_4019A[i];
    if (obd_mask_has_multi_bits(m))
        v_40502[n++] = c_dtc_mis_multi;
}

/* Return true if 16-bit mask x has more than one bit set. */
bit obd_mask_has_multi_bits(uint16 x) /* 430069: 0x142F4 */
{
    return (x << _prior(x)) << 1 != 0;      /* more than one bit set */
}

/* obd_service_dispatch: OBD-II (SAE J1979) mode dispatcher on v_40094 (reply header x_E600..x_E603), see obd.h */
void obd_service_dispatch(void) /* 430069: 0x14324 */
{
    struct rq *p;
    uint8 i;
    switch (v_40094) {
    case OBD_MODE_CURRENT:
        switch (x_E612) {
        case PID_SUPPORTED_01_20: obd_m01_pid_supp_01_20(); break;
        case PID_MONITOR_STATUS: obd_pid01_monitor_status(); break;
        case PID_FUEL_SYS: obd_pid_fuel_sys(BANK_B(0).lam_state_1, BANK_B(1).lam_state_1, BANK_B(0).lam_state_2, BANK_B(1).lam_state_2); break;
        case PID_LOAD: PID_LOAD_REPLY(REPLY4_CUR); break;
        case PID_COOLANT:
            tab_axis_x_u16(ldp_v_tco__tco, v_tco);
            obd_pid_reply_temp(tab_curve_u8(ip_tco_raw__v_tco));
            break;
        case PID_STFT_B1: obd_pid_reply_fuel_trim(lam_1); break;
        case PID_LTFT_B1: obd_pid_reply_fuel_trim(ti_ad_fac_1); break;
        case PID_STFT_B2:
            if (eol_test_mode == 2) obd_pid_reply_fuel_trim(lam_2); else obd_tx_more = OBD_NO_REPLY;
            break;
        case PID_LTFT_B2:
            if (eol_test_mode == 2) obd_pid_reply_fuel_trim(ti_ad_fac_2); else obd_tx_more = OBD_NO_REPLY;
            break;
        case PID_RPM: obd_pid_reply_rpm(n_engine); break;
        case PID_SPEED: obd_pid_reply_speed(vs); break;
        case PID_TIMING_ADV: obd_pid_reply_ign_adv((uint8)~iga_cyl_1); break;
        case PID_IAT:
            tab_axis_x_u8(ldp_v_tia__tia, v_tia);
            obd_pid_reply_temp(tab_curve_u8(ip_tia__v_tia));
            break;
        case PID_MAF: obd_pid_reply_maf(maf_flow); break;
        case PID_THROTTLE: obd_pid_reply_tps(OBD_PID_TPS_VALUE); break;   /* 430037 replies with tps_av */
        case PID_SEC_AIR: REPLY12(); break;
        case PID_O2_PRESENT: obd_pid_reply_o2_present(); break;
        case PID_O2_B1S1: obd_pid_o2_sensor(BANK_B(0).vls_raw, lam_1); break;
        case PID_O2_B1S2: obd_pid_o2_sensor(BANK_B(0).vls_down_prev_diag, O2_NO_TRIM); break;
        case PID_OBD_STANDARD: init_obd_xe605_default(); break;
        case PID_O2_B2S1:
            if (eol_test_mode == 2) obd_pid_o2_sensor(BANK_B(1).vls_raw, lam_2); else obd_tx_more = OBD_NO_REPLY;
            break;
        case PID_O2_B2S2:
            if (eol_test_mode == 2) obd_pid_o2_sensor(BANK_B(1).vls_down_prev_diag, O2_NO_TRIM); else obd_tx_more = OBD_NO_REPLY;
            break;
        case PID_SUPPORTED_21_40: obd_m01_pid_supp_21_40(); break;
        case PID_DIST_MIL:
            if (c_conf_eobd == 1) obd_pid_reply_mon_bytes(); else obd_tx_more = OBD_NO_REPLY;
            break;
        case PID_SUPPORTED_41_60: obd_m01_pid_supp_41_60(); break;
        default: obd_tx_more = OBD_NO_REPLY; break;
        }
        x_E603 = OBD_REPLY_CURRENT;
        obd_tx_buf[0] = x_E612;
        break;
    case OBD_MODE_FREEZE:
        if (x_E612 == PID_SUPPORTED_01_20) {
            obd_m02_pid_supp_01_20();
        } else if (x_E613 == 0) {
            switch (x_E612) {
            case PID_FREEZE_DTC: obd_m02_freeze_dtc(); break;
            case PID_FUEL_SYS: obd_pid_fuel_sys(fmem_snapshot_lam_state_1_b1, fmem_snapshot_lam_state_1_b2, fmem_snapshot_lam_state_2_b1, fmem_snapshot_lam_state_2_b2); break;
            case PID_LOAD: PID_LOAD_REPLY(REPLY4_REC); break;
            case PID_COOLANT: obd_pid_reply_temp(ff_tco_raw); break;
            case PID_STFT_B1: obd_pid_reply_fuel_trim(fmem_snapshot_lam_1); break;
            case PID_LTFT_B1: obd_pid_reply_fuel_trim(fmem_snapshot_ti_ad_fac_1); break;
            case PID_STFT_B2:
                if (eol_test_mode == 2) obd_pid_reply_fuel_trim(fmem_snapshot_lam_2); else obd_tx_more = OBD_NO_REPLY;
                break;
            case PID_LTFT_B2:
                if (eol_test_mode == 2) obd_pid_reply_fuel_trim(fmem_snapshot_ti_ad_fac_2); else obd_tx_more = OBD_NO_REPLY;
                break;
            case PID_RPM: obd_pid_reply_rpm(fmem_snapshot_n_engine); break;
            case PID_SPEED: obd_pid_reply_speed(fmem_snapshot_vs); break;
#if SW_GEN >= 430066   /* freeze-frame PIDs 0x0E..0x12 are 430069 only */
            case PID_TIMING_ADV: obd_pid_reply_ign_adv((uint8)~fmem_snapshot_iga_cyl_1); break;
            case PID_IAT: obd_pid_reply_temp(ff_tia); break;
            case PID_MAF: obd_pid_reply_maf(fmem_snapshot_maf_flow); break;
            case PID_THROTTLE: obd_pid_reply_tps(fmem_snapshot_tps_ch1_adc); break;
            case PID_SEC_AIR: obd_pid_reply_air_stat(fmem_snapshot_sa_pump_relay_cmd); break;
#endif
            default: obd_tx_more = OBD_NO_REPLY; break;
            }
        } else {
            obd_tx_more = OBD_NO_REPLY;
        }
        x_E603 = OBD_REPLY_FREEZE;
        obd_tx_buf[0] = x_E612;
        obd_reply_prepend_byte(x_E613);
        break;
    case OBD_MODE_DTC:
    case OBD_MODE_PENDING:
        if (obd_tx_more == OBD_DONE) {
            v_40095 = fmem_active_cnt;
            obd_dtc_count();
            v_40093 = 0;
        }
        for (i = 0; i < OBD_DTC_BYTES && v_40093 < OBD_EXTRA_MAX; v_40093++) {
            if (v_40502[v_40093] != 0) {
                obd_tx_buf[i++] = v_40502[v_40093] >> 8;
                obd_tx_buf[i++] = v_40502[v_40093];
            }
        }
        while (i < OBD_DTC_BYTES) {
            if (v_40095 == 0) {
                obd_tx_buf[i++] = 0;
                obd_tx_buf[i++] = 0;
            } else {
                v_40095--;
                if ((v_40094 == OBD_MODE_DTC && ((uint8)(v_411DA[T].st & FMON_ST_STORED)) && ((uint8)(c_6D08E[T].b1 & FDEF_OBD))) ||
#if SW_GEN >= 430066
                        (v_40094 == OBD_MODE_PENDING && ((((uint8)(v_411DA[T].st & FMON_ST_CYCLES)) && !((uint8)(v_411DA[T].st & FMON_ST_STORED))) || ((uint8)(v_411DA[T].st & FMON_ST_CYCLED))) &&
                         ((uint8)(c_6D08E[T].b1 & 0x6F)))) {
#else   /* 430037: no b10 bit 4 test, and class bit 0 is not reported */
                        (v_40094 == OBD_MODE_PENDING && ((uint8)(v_411DA[T].st & FMON_ST_CYCLES)) && !((uint8)(v_411DA[T].st & FMON_ST_STORED)) &&
                         ((uint8)(c_6D08E[T].b1 & 0x6E)))) {
#endif
                    if (v_411DA[T].flags & 1) {
                        obd_tx_buf[i++] = (*c_6D08E[T].q2 & OBD_DTC_CODE) >> 8;
                        obd_tx_buf[i++] = *c_6D08E[T].q2;
                    } else if (v_411DA[T].flags & 2) {
                        obd_tx_buf[i++] = (*c_6D08E[T].q4 & OBD_DTC_CODE) >> 8;
                        obd_tx_buf[i++] = *c_6D08E[T].q4;
                    } else if (v_411DA[T].flags & 4) {
                        obd_tx_buf[i++] = (*c_6D08E[T].q6 & OBD_DTC_CODE) >> 8;
                        obd_tx_buf[i++] = *c_6D08E[T].q6;
                    } else {
                        obd_tx_buf[i++] = (*c_6D08E[T].q8 & OBD_DTC_CODE) >> 8;
                        obd_tx_buf[i++] = *c_6D08E[T].q8;
                    }
                }
            }
        }
        if (v_40095 == 0) {
            if (obd_tx_more == OBD_MORE && obd_tx_buf[0] == 0 && obd_tx_buf[1] == 0 && obd_tx_buf[2] == 0 && obd_tx_buf[3] == 0 &&
                    obd_tx_buf[4] == 0 && obd_tx_buf[5] == 0)
                obd_tx_more = OBD_NO_REPLY;
            else
                obd_tx_more = OBD_DONE;
        } else {
            obd_tx_more = OBD_MORE;
        }
        obd_tx_len = OBD_LEN_DTC;
        x_E603 = v_40094 | OBD_POS_REPLY;
        break;
    case OBD_MODE_CLEAR:
        dtc_clear_all();
        obd_tx_len = OBD_LEN_CLEAR;
        x_E603 = OBD_REPLY_CLEAR;
        break;
    case OBD_MODE_O2TEST:
        switch (x_E612) {
        case TID_SUPPORTED_01_20: obd_m05_tid_supp_01_20(); break;
        case TID_SUPPORTED_21_40: obd_m05_tid_supp_21_40(); break;
        case TID_SUPPORTED_41_60: obd_m05_tid_supp_41_60(); break;
        default:
            if (x_E613 == O2_SENSOR_B1S1 || (x_E613 == O2_SENSOR_B2S1 && eol_test_mode == 2)) {
                if (x_E613 == O2_SENSOR_B1S1)
                    p = &v_rq_40588;
                else
                    p = &v_rq_40596;
                switch (x_E612) {
                case TID_RICH_LEAN_V: obd_m05_reply_bytes(c_vls_lam_afl, 0, 0); break;
                case TID_LEAN_RICH_V: obd_m05_reply_bytes(c_vls_lam_afr, 0, 0); break;
                case TID_LOW_V_SWITCH: obd_m05_reply_bytes(p->bD, 0, 0); break;
                case TID_HIGH_V_SWITCH: obd_m05_reply_bytes(p->bC, 0, 0); break;
                case TID_RICH_LEAN_T: obd_m05_reply_time_x5(p->w6, 0, p->wA); break;
                case TID_LEAN_RICH_T: obd_m05_reply_time_x5(p->w4, 0, p->w8); break;
                case TID_PERIOD: obd_m05_reply_period_half(p->w0, 0, p->w2); break;
                default: obd_tx_more = OBD_NO_REPLY; break;
                }
            } else {
                obd_tx_more = OBD_NO_REPLY;
            }
            break;
        }
        x_E603 = OBD_REPLY_O2TEST;
        obd_tx_buf[0] = x_E612;
        obd_tx_buf[1] = x_E613;
        break;
    case OBD_MODE_MONITOR:
        switch (x_E612) {
        case TID_SUPPORTED_01_20: obd_m06_tid_supp_01_20(); break;
        case TID_SUPPORTED_21_40: obd_m06_tid_supp_21_40(); break;
        case TID_SUPPORTED_41_60: obd_m06_tid_supp_41_60(); break;
        case 1: obd_m06_tid01_reply(); break;
        case 2: obd_m06_tid02_reply(); break;
        case 6: obd_m06_tid_cat_reply(); break;
        case 3: obd_m06_tid03_reply(); break;
        case 5: obd_m06_tid05_reply(); break;
        default: obd_tx_more = OBD_NO_REPLY; break;
        }
        x_E603 = OBD_REPLY_MONITOR;
        obd_tx_buf[0] = x_E612;
        break;
    case OBD_MODE_VEHINFO:
        switch (x_E612) {
        case INF_SUPPORTED: obd_m09_inf_supp(); break;
#if SW_GEN >= 430066   /* routines 1 and 2 are 430069 only */
        case INF_VIN_COUNT: obd_m09_vin_count(); break;
        case INF_VIN: obd_mode9_vin_reply(); break;
#endif
        case INF_CALID_COUNT: obd_m09_calid_count(); break;
        case INF_CALID: obd_mode9_calid_reply(); break;
        case INF_CVN_COUNT: obd_m09_cvn_count_reply(); break;
        case INF_CVN: obd_m09_cvn_reply(); break;
        default: obd_tx_more = OBD_NO_REPLY; break;
        }
        x_E603 = OBD_REPLY_VEHINFO;
        obd_tx_buf[0] = x_E612;
        break;
    default:
        obd_tx_more = OBD_NO_REPLY;
        break;
    }
    x_E600 = OBD_HDR_PRIO;
    x_E601 = OBD_HDR_TARGET;
    x_E602 = OBD_ECU_ADDR;
}


/* obd_frame_rx_dispatch (037 f37_1403E): OBD-II request frame header check (0x68 0x6A 0xF1) and dispatch */
extern uint8 i_FBF4, x_E611;
extern volatile uint8 x_E60E, x_E60F, x_E610;
extern uint8 *i_F914;
void obd_frame_rx_dispatch(void) /* 430069: 0x141CC */
{
    switch (obd_tx_more) {
    case 0:
        if ((uint8)(i_FBF4 - *i_F914) == *i_F914
            && x_E60E == 0x68 && x_E60F == 0x6A && x_E610 == 0xF1)
            break;
        obd_tx_more = 2;
        return;
    case 1:
        obd_service_dispatch();
        return;
    default:
        goto out;
    }
    v_40094 = x_E611;
    obd_service_dispatch();
out:
    ;
}

/* ---- OBD-II Mode 01/02/05/06/09 reply builders (moved from functions.c) ---- */
extern const uint8 c_conf_eobd; /* 430069: 0x70B1F */
extern uint8 v_40096, y_4056C, y_4056E;
extern uint16 v_40508, v_4050A, v_40530, v_40532;
extern uint16 w_4050C, w_4050E, w_40510, w_40512, w_40514, w_40516, w_40518, w_4051A;
extern uint16 w_4051C, w_4051E, w_40528, w_4052A, w_4052C, w_4052E;
extern uint16 w_40534, w_40536, w_40538, w_4053A, w_4053C, w_4053E, w_40540, w_40542;
extern uint16 w_40544, w_40546, w_40550, w_40552, w_40554, w_40556;
extern uint16 w_40558, w_4055A, w_4055C, w_4055E, w_40560, w_40562, w_40564, w_40566;
extern uint16 w_40568, w_4056A, w_40570, w_40572;

void obd_reply_prepend_byte(uint16 v) /* 430069: 0x14300; name inferred */
{
	uint8 i;

	for (i = 6; i > 0; i--)
		obd_tx_buf[i + 1] = obd_tx_buf[i];
	obd_tx_d0 = (uint8)v;
	obd_tx_len++;
}

void obd_m01_pid_supp_01_20(void) /* 430069: 0x14C06; name inferred */
{
	if (eol_test_mode == 2) {
		obd_tx_d0 = 0xBF;
		obd_tx_d1 = 0x9F;
		obd_tx_d2 = 0xF9;
		obd_tx_d3 = 0x91;
	} else {
		obd_tx_d0 = 0xBE;
		obd_tx_d1 = 0x1F;
		obd_tx_d2 = 0xF8;
		obd_tx_d3 = 0x11;
	}
	obd_tx_len = 10;
}

/* obd_m02_freeze_dtc: OBD mode 2 PID_FREEZE_DTC reply: the trouble code of the freeze-frame fault fmem_env_slot_idx in obd_tx_d0/obd_tx_d1,
   taken from the definition's code word for the record's error type (as obd_dtc_count does) */
void obd_m02_freeze_dtc(void) /* 430069: 0x14E7A; name inferred */
{
	if (fmem_env_slot_idx != FMEM_NOFAULT) {
		if (b_FD46_6) {
			if (v_411DA[fmem_env_slot_idx].flags & 1) {
				obd_tx_d0 = (*c_6D08E[fmem_env_slot_idx].q2 & OBD_DTC_CODE) >> 8;
				obd_tx_d1 = *c_6D08E[fmem_env_slot_idx].q2;
			} else if (v_411DA[fmem_env_slot_idx].flags & 2) {
				obd_tx_d0 = (*c_6D08E[fmem_env_slot_idx].q4 & OBD_DTC_CODE) >> 8;
				obd_tx_d1 = *c_6D08E[fmem_env_slot_idx].q4;
			} else if (v_411DA[fmem_env_slot_idx].flags & 4) {
				obd_tx_d0 = (*c_6D08E[fmem_env_slot_idx].q6 & OBD_DTC_CODE) >> 8;
				obd_tx_d1 = *c_6D08E[fmem_env_slot_idx].q6;
			} else {
				obd_tx_d0 = (*c_6D08E[fmem_env_slot_idx].q8 & OBD_DTC_CODE) >> 8;
				obd_tx_d1 = *c_6D08E[fmem_env_slot_idx].q8;
			}
		} else {
			obd_tx_d0 = 0;
			obd_tx_d1 = 0;
		}
		obd_tx_len = 8;
	} else
		obd_tx_more = OBD_NO_REPLY;
}

void obd_pid_fuel_sys(uint16 a, uint16 b, uint16 c, uint16 d) /* 430069: 0x14FC6; name inferred */
{
	if (8 & a)
		obd_tx_d0 = 2;
	else if (2 & c)
		obd_tx_d0 = 8;
	else if (1 & c)
		obd_tx_d0 = 4;
	else
		obd_tx_d0 = 1;

	if (eol_test_mode == 2) {
		if (8 & b)
			obd_tx_d1 = 2;
		else if (2 & d)
			obd_tx_d1 = 8;
		else if (1 & d)
			obd_tx_d1 = 4;
		else
			obd_tx_d1 = 1;
	} else {
		obd_tx_d1 = 0;
	}
	obd_tx_len = 8;
}

void obd_pid_o2_sensor(uint16 arg1, uint16 arg2) /* 430069: 0x1514E; name inferred */
{
	obd_tx_d0 = (uint8)arg1;
	if (arg2 == 0xFFFF)
		obd_tx_d1 = 0xFF;
	else
		obd_tx_d1 = add_u8_sat((uint8)(arg2 >> 9), 0x40);
	obd_tx_len = 8;
}

void obd_m01_pid_supp_21_40(void) /* 430069: 0x151AC; name inferred */
{
	if (c_conf_eobd == 1)
		obd_tx_d0 = 0x80;
	else
		obd_tx_d0 = 0;
	obd_tx_d1 = 0;
	obd_tx_d2 = 0;
	obd_tx_d3 = 1;
	obd_tx_len = 10;
}

void obd_m01_pid_supp_41_60(void) /* 430069: 0x151D8; name inferred */
{
	obd_tx_d0 = 0;
	obd_tx_d1 = 0;
	obd_tx_d2 = 0;
	obd_tx_d3 = 0;
	obd_tx_len = 10;
}

void obd_m02_pid_supp_01_20(void) /* 430069: 0x151F0; name inferred */
{
	if (x_E613 == 0) {
		if (eol_test_mode == 2) {
			obd_tx_d0 = 0x7F;
			obd_tx_d1 = OBD_TX_D1_9F;
			obd_tx_d2 = OBD_TX_D2_C0;
			obd_tx_d3 = 0;
		} else {
			obd_tx_d0 = 0x7E;
			obd_tx_d1 = OBD_TX_D1_1F;
			obd_tx_d2 = OBD_TX_D2_C0;
			obd_tx_d3 = 0;
		}
	} else {
		obd_tx_d0 = 0;
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
	}
	obd_tx_len = 10;
}

void obd_reply_empty(void) /* 430069: 0x15252; name inferred */
{
	obd_tx_len = 5;
}

void obd_m05_tid_supp_01_20(void) /* 430069: 0x15758; name inferred */
{
	if (x_E613 == 1 || (x_E613 == 0x10 && eol_test_mode == 2)) {
		obd_tx_d1 = 0xFC;
		obd_tx_d2 = 0x80;
		obd_tx_d3 = 0;
		obd_tx_d4 = 1;
	} else {
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
		obd_tx_d4 = 0;
	}
	obd_tx_len = 11;
}

void obd_m05_tid_supp_21_40(void) /* 430069: 0x157A6; name inferred */
{
	if (x_E613 == 1 || (x_E613 == 0x10 && eol_test_mode == 2)) {
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
		obd_tx_d4 = 1;
	} else {
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
		obd_tx_d4 = 0;
	}
	obd_tx_len = 11;
}

void obd_m05_tid_supp_41_60(void) /* 430069: 0x157EC; name inferred */
{
	if (x_E613 == 1 || (x_E613 == 0x10 && eol_test_mode == 2)) {
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
		obd_tx_d4 = 0;
	} else {
		obd_tx_d1 = 0;
		obd_tx_d2 = 0;
		obd_tx_d3 = 0;
		obd_tx_d4 = 0;
	}
	obd_tx_len = 11;
}

/* obd_m05_reply_bytes: reply bytes a (and b, c) and the reply length: 8 when b and c are both 0, else 10 */
void obd_m05_reply_bytes(uint8 a, uint8 b, uint8 c) /* 430069: 0x15830; name inferred */
{
	obd_tx_d1 = a;
	if (b == 0 && c == 0) {
		obd_tx_len = 8;
		return;
	}
	obd_tx_d2 = b;
	obd_tx_d3 = c;
	obd_tx_len = 10;
}

/* obd_m05_reply_time_x5: three reply bytes, each value times 5, or 0xFF above 0x33; reply length 10 */
void obd_m05_reply_time_x5(uint16 a, uint16 b, uint16 c) /* 430069: 0x1585E; name inferred */
{
	if (a <= 0x33) obd_tx_d1 = (uint8)(a * 5); else obd_tx_d1 = 0xFF;
	if (b <= 0x33) obd_tx_d2 = (uint8)(b * 5); else obd_tx_d2 = 0xFF;
	if (c <= 0x33) obd_tx_d3 = (uint8)(c * 5); else obd_tx_d3 = 0xFF;
	obd_tx_len = 10;
}

/* obd_m05_reply_period_half: three reply bytes, each value halved, or 0xFF above 0x1FE; reply length 10 */
void obd_m05_reply_period_half(uint16 a, uint16 b, uint16 c) /* 430069: 0x158A8; name inferred */
{
	if (a <= 0x1FE) obd_tx_d1 = (uint8)(a >> 1); else obd_tx_d1 = 0xFF;
	if (b <= 0x1FE) obd_tx_d2 = (uint8)(b >> 1); else obd_tx_d2 = 0xFF;
	if (c <= 0x1FE) obd_tx_d3 = (uint8)(c >> 1); else obd_tx_d3 = 0xFF;
	obd_tx_len = 10;
}

/* obd_m06_tid_supp_01_20: fixed "not available" reply (0xFF, 0xEC, 0, 0, 1); reply length 11 */
void obd_m06_tid_supp_01_20(void) /* 430069: 0x158EC; name inferred */
{
	obd_tx_d0 = 0xFF;
	obd_tx_d1 = 0xEC;
	obd_tx_d2 = 0;
	obd_tx_d3 = 0;
	obd_tx_d4 = 1;
	obd_tx_len = 11;
}

/* obd_m06_tid_supp_21_40: fixed reply (0xFF, 0, 0, 0, 1); reply length 11 */
void obd_m06_tid_supp_21_40(void) /* 430069: 0x1590E; name inferred */
{
	obd_tx_d0 = 0xFF;
	obd_tx_d1 = 0;
	obd_tx_d2 = 0;
	obd_tx_d3 = 0;
	obd_tx_d4 = 1;
	obd_tx_len = 11;
}

/* obd_m06_tid_supp_41_60: fixed reply (0xFF, 0, 0, 0, 0); reply length 11 */
void obd_m06_tid_supp_41_60(void) /* 430069: 0x1592C; name inferred */
{
	obd_tx_d0 = 0xFF;
	obd_tx_d1 = 0;
	obd_tx_d2 = 0;
	obd_tx_d3 = 0;
	obd_tx_d4 = 0;
	obd_tx_len = 11;
}

/* Mode 09 two-frame reply (state in v_40096) */
void obd_m06_tid01_reply(void) /* 430069: 0x15948; name inferred */
{
	if (obd_tx_more == 0)
		v_40096 = 0;
	switch (v_40096) {
	case 0:
		obd_tx_d0 = 1;
		obd_tx_d1 = v_40508 >> 8;
		obd_tx_d2 = v_40508;
		obd_tx_d3 = v_4050A >> 8;
		obd_tx_d4 = v_4050A;
		if (eol_test_mode == 2) {
			obd_tx_more = 1;
			v_40096++;
		} else
			obd_tx_more = 0;
		break;
	case 1:
		obd_tx_d0 = 2;
		obd_tx_d1 = v_40530 >> 8;
		obd_tx_d2 = v_40530;
		obd_tx_d3 = v_40532 >> 8;
		obd_tx_d4 = v_40532;
		obd_tx_more = 0;
		break;
	}
	obd_tx_len = 11;
}

#if SW_GEN < 430066
extern const uint8 c_vls_down_thd_afl_diag; /* 430069: 0x70C97 */
#endif

/* Mode 09 (OBD) frame builder: one 4-data-byte frame per call, frame state in v_40096 */
#define FRAME(code, a, b) \
		obd_tx_d0 = code; \
		obd_tx_d1 = a >> 8; \
		obd_tx_d2 = a; \
		obd_tx_d3 = b >> 8; \
		obd_tx_d4 = b
#define NEXT() \
		obd_tx_more = 1; \
		v_40096++

void obd_m06_tid02_reply(void) /* 430069: 0x159D8; name inferred */
{
	if (obd_tx_more == 0)
		v_40096 = 0;
	switch (v_40096) {
	case 0:
		FRAME(1, w_4050C, w_40514);
		NEXT();
		break;
	case 1:
		FRAME(2, w_4050E, w_40516);
		NEXT();
		break;
	case 2:
		FRAME(3, w_40510, w_40518);
		NEXT();
		break;
	case 3:
		FRAME(4, w_40512, w_4051A);
		NEXT();
		break;
#if SW_GEN >= 430066
	case 4:
		FRAME(0x30, w_40528, w_4052C);
		NEXT();
		break;
	case 5:
		FRAME(0xB1, w_4052A, w_4052E);
		if (eol_test_mode == 2) {
			NEXT();
		} else
			obd_tx_more = 0;
		break;
	case 6:
		FRAME(5, w_40534, w_4053C);
		NEXT();
		break;
	case 7:
		FRAME(6, w_40536, w_4053E);
		NEXT();
		break;
	case 8:
		FRAME(7, w_40538, w_40540);
		NEXT();
		break;
	case 9:
		FRAME(8, w_4053A, w_40542);
		NEXT();
		break;
	case 10:
		FRAME(0x32, w_40550, w_40554);
		NEXT();
		break;
	case 11:
		FRAME(0xB3, w_40552, w_40556);
		obd_tx_more = 0;
		break;
#else
	case 4:
		if (w_4052A == c_vls_down_thd_afl_diag)
			obd_tx_d0 = 0;
		else
			obd_tx_d0 = 0x80;
		obd_tx_d0 |= 9;
		obd_tx_d1 = w_40528 >> 8;
		obd_tx_d2 = w_40528;
		obd_tx_d3 = w_4052A >> 8;
		obd_tx_d4 = w_4052A;
		if (eol_test_mode == 2) {
			NEXT();
		} else
			obd_tx_more = 0;
		break;
	case 5:
		FRAME(5, w_40534, w_4053C);
		NEXT();
		break;
	case 6:
		FRAME(6, w_40536, w_4053E);
		NEXT();
		break;
	case 7:
		FRAME(7, w_40538, w_40540);
		NEXT();
		break;
	case 8:
		FRAME(8, w_4053A, w_40542);
		NEXT();
		break;
	case 9:
		if (w_40552 == c_vls_down_thd_afl_diag)
			obd_tx_d0 = 0;
		else
			obd_tx_d0 = 0x80;
		obd_tx_d0 |= 10;
		obd_tx_d1 = w_40550 >> 8;
		obd_tx_d2 = w_40550;
		obd_tx_d3 = w_40552 >> 8;
		obd_tx_d4 = w_40552;
		obd_tx_more = 0;
		break;
#endif
	}
	obd_tx_len = 11;
}

/* Mode 09 two-frame reply, second variant (frame ids 0x85, 0x86) */
void obd_m06_tid03_reply(void) /* 430069: 0x15E2C; name inferred */
{
	if (obd_tx_more == 0)
		v_40096 = 0;
	switch (v_40096) {
	case 0:
		obd_tx_d0 = 0x85;
		obd_tx_d1 = w_4051C >> 8;
		obd_tx_d2 = w_4051C;
		obd_tx_d3 = w_4051E >> 8;
		obd_tx_d4 = w_4051E;
		if (eol_test_mode == 2) {
			obd_tx_more = 1;
			v_40096++;
		} else
			obd_tx_more = 0;
		break;
	case 1:
		obd_tx_d0 = 0x86;
		obd_tx_d1 = w_40544 >> 8;
		obd_tx_d2 = w_40544;
		obd_tx_d3 = w_40546 >> 8;
		obd_tx_d4 = w_40546;
		obd_tx_more = 0;
		break;
	}
	obd_tx_len = 11;
}

/* Mode 09 (OBD) frame builder, ten frames (ids 0x87, 0x88, 0x09, 0x92, 0x13, 0x14, 0x95, 0x96, 0x17, 0x98) */
void obd_m06_tid05_reply(void) /* 430069: 0x15EC0; name inferred */
{
	if (obd_tx_more == 0)
		v_40096 = 0;
	switch (v_40096) {
	case 0:
		FRAME(0x87, diagcps_saved_lam_diff, diagcps_saved_lam_limit);
		NEXT();
		break;
	case 1:
		FRAME(0x88, diagcps_saved_sum, diagcps_saved_sum_limit);
		NEXT();
		break;
	case 2:
		FRAME(9, diagcps_saved_maf, diagcps_saved_maf_limit);
		NEXT();
		break;
	case 3:
		FRAME(0x92, w_40558, w_4055A);
		NEXT();
		break;
	case 4:
		FRAME(0x13, w_4055C, w_4055E);
		NEXT();
		break;
	case 5:
		FRAME(0x14, w_40560, w_40562);
		NEXT();
		break;
	case 6:
		FRAME(0x95, w_40564, w_40566);
		NEXT();
		break;
	case 7:
		FRAME(0x96, w_40568, w_4056A);
		NEXT();
		break;
	case 8:
		obd_tx_d0 = 0x17;
		obd_tx_d1 = 0;
		obd_tx_d2 = y_4056C;
		obd_tx_d3 = 0;
		obd_tx_d4 = y_4056E;
		NEXT();
		break;
	case 9:
		FRAME(0x98, w_40570, w_40572);
		obd_tx_more = 0;
		break;
	}
	obd_tx_len = 11;
}

/* obd_m09_inf_supp: Mode 09 "supported InfoTypes" reply; the support bitmask differs by version */
void obd_m09_inf_supp(void) /* 430069: 0x1610E; name inferred */
{
	obd_tx_d0 = 1;
#if SW_GEN >= 430066
	obd_tx_d1 = 0xFC;
#else
	obd_tx_d1 = 0x3C;
#endif
	obd_tx_d2 = 0;
	obd_tx_d3 = 0;
	obd_tx_d4 = 0;
	obd_tx_len = 11;
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* obd_m09_vin_count: Mode 09 count reply like obd_m09_calid_count, with the value 5 and reply length 7 */
void obd_m09_vin_count(void) /* 430069: 0x16130; name inferred */
{
	obd_tx_d0 = 5;
	obd_tx_len = 7;
}
#endif

/* obd_m09_calid_count: Mode 09 CALID count reply (1 message), reply length 7 */
void obd_m09_calid_count(void) /* 430069: 0x1613E; name inferred */
{
	obd_tx_d0 = 8;
	obd_tx_len = 7;
}

/* obd_m06_tid_cat_reply (037 f37_159B0): OBD mode 6 reply, one test per frame (v_40096 = test index 0..3, bank 2 tests only with
   eol_test_mode == 2): byte A = 0x80 when the limit equals c_r_ls_min_diag, | the test number; then the value and the limit word,
   high byte first.  Twin: link order between f_159D8 and f_15E2C in both (388 B each), called from obd.c mode 6
   (0x14B62 / 0x14976). */
extern const uint16 c_r_ls_min_diag; /* 430069: 0x7081C */    /* = c_r_ls_min_diag (lambda.c) */
#define OBD6_TEST(val, lim, k) \
	{ uint16 l_ = lim, c_ = c_r_ls_min_diag; \
	if (l_ == c_) \
		obd_tx_d0 = 0x80; \
	else \
		obd_tx_d0 = 0; } \
	obd_tx_d0 |= k; \
	obd_tx_d1 = val >> 8; \
	obd_tx_d2 = (uint8)val; \
	obd_tx_d3 = lim >> 8; \
	obd_tx_d4 = (uint8)lim;
void obd_m06_tid_cat_reply(void) /* 430069: 0x15CA8; name inferred */
{
	if (!obd_tx_more)
		v_40096 = 0;
	switch (v_40096) {
	case 0:
		OBD6_TEST(v_40520, v_40524, 1)
		obd_tx_more = OBD_MORE;
		if (eol_test_mode == 2)
			v_40096++;
		else
			v_40096 = 2;
		break;
	case 1:
		OBD6_TEST(v_40548, v_4054C, 2)
		obd_tx_more = OBD_MORE;
		v_40096++;
		break;
	case 2:
		OBD6_TEST(v_40522, v_40526, 3)
		if (eol_test_mode == 2) {
			obd_tx_more = OBD_MORE;
			v_40096++;
		} else
			obd_tx_more = OBD_DONE;
		break;
	case 3:
		OBD6_TEST(v_4054A, v_4054E, 4)
		obd_tx_more = OBD_DONE;
		break;
	}
	obd_tx_len = 11;    /* 3 header + mode + TID + 5 data + checksum */
}

extern volatile uint16 S0TBUF_FEB0;
extern volatile uint8 i_FBF1, i_FBF6;
extern uint8 i_FBF4;
extern uint8 *i_F912;
extern void obd_frame_rx_dispatch(void);
extern void obd_tx_start(void);

/* iso9141_tx_fsm (037 f37_115DA): ISO-9141 / KWP slow-init and OBD reply byte TX state machine. */
void iso9141_tx_fsm(void) /* 430069: 0x1171A; name inferred */
{
    switch (i_FBF5) {
    case 3:
        if (i_FBF2 == 1) {
            S0TBUF_FEB0 = 0x0055;
            i_FBF2 = 2;
        }
        break;
    case 4:
        if (i_FBF2 == 1)
            S0TBUF_FEB0 = 0x0008;
        else
            iso9141_state_reset();
        break;
    case 5:
        if (i_FBF2 == 1)
            S0TBUF_FEB0 = 0x0008;
        else
            iso9141_state_reset();
        break;
    case 6:
        iso9141_state_reset();
        break;
    case 7:
        if (i_FBF2 == 1)
            S0TBUF_FEB0 = 0xFFCC;
        else
            iso9141_state_reset();
        break;
    case 8:
        obd_tx_more = 0;
        obd_frame_rx_dispatch();
        b_FD80_10 = 0;
        if (obd_tx_more != 2) {
            if ((i_FBF2 == 1 || i_F902 > 22) && !b_FD80_12) {
                i_FBF6 = 0;
                obd_tx_start();
            } else {
                i_FBF5 = 9;
                x_E3BA = 4;
            }
        } else {
            i_FBF2 = 0;
            i_FBF5 = 10;
            x_E3BA = 500;
        }
        break;
    case 9:
        if (b_FDD6_11) {
            if (b_FD80_11) {
                b_FD80_11 = 0;
                obd_frame_rx_dispatch();
                if (obd_tx_more != 2) {
                    i_FBF6 = 0;
                    obd_tx_start();
                } else {
                    i_FBF2 = 0;
                    i_FBF5 = 10;
                    x_E3BA = 500;
                }
            } else if (i_FBF2 == 1) {
                if (i_FBF1 > 1) {
                    i_FBF4 += *i_F912;
                    S0TBUF_FEB0 = *i_F912;
                } else {
                    *i_F912 = i_FBF4;
                    S0TBUF_FEB0 = i_FBF4;
                }
                i_FBF1--;
            } else
                obd_tx_start();
        } else {
            i_FBF2 = 0;
            x_E3BA = 4;
        }
        break;
    case 10:
        iso9141_state_reset();
        break;
    }
}

void task_queue_hi_push_iso(void) /* 430069: 0x11864; name inferred */
{
    task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_31;
    task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
    if (task_q_hi_wr == task_q_hi_rd) {
        flag_task_q_hi_ovf = 1;
        task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
    }
}


extern volatile uint8 i_FBF6;
extern void asc0_uart_hw_init(void), asc0_rx_reset(void);

extern uint16 r_ls_up_1; /* 430069: 0x40DC8 */
extern uint16 r_ls_up_2; /* 430069: 0x40F36 */
extern uint16 r_ls_down_1; /* 430069: 0x40DCA */
extern uint16 r_ls_down_2; /* 430069: 0x40F38 */

/* iso9141_state_reset - clear a group of status flags and their scratch counters, then
 * run the two re-initialisation routines. Both programs build from this file;
 * per-version addresses come from the shared version map. */
void iso9141_state_reset(void) /* 430069: 0x11974; name inferred */
{
    b_FD80_9 = 0;
    b_FD80_12 = 0;
    b_FD80_11 = 0;
    b_FD80_10 = 0;
    i_FBF5 = 0;
    i_FBF2 = 0;
    i_FBF6 = 0;
    asc0_uart_hw_init();
    asc0_rx_reset();
}
