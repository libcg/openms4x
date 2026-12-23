/* tabcalc_load_torque_step (037 f37_168C8): table-driven correction calculations. */
#include "ms43.h"
#include "globals.h"
#include "calapi.h"

extern uint16 muldiv_s16_rnd_sat(uint16 a, uint16 b, uint16 c);
extern sint16 sub_u16_s16_sat(uint16 a, uint16 b);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern uint16 add_u16_sat(uint16 a, uint16 b);
extern uint16 abs_s16(sint16 a);
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr8_sat_b(uint16 a, uint16 b);

extern uint8 v_40433, v_4042F, v_400A3, v_400A7;
extern sint8 v_40101;
extern uint16 v_405D0, v_405D2, v_40682, v_40618, v_4061A, v_40628, v_4062A, v_40644, v_40646;
extern uint16 v_4064C, v_4064E, v_4066C, v_4066E;
extern uint16 x_E0E4, x_E33A, x_E324;
extern const uint8 c_70D5F, c_70B1B;

#define CAL_1D083A VSEL(0x001D083A, 0x001D07A1)
#define CAL_1D0841 VSEL(0x001D0841, 0x001D07A8)
#define CAL_1D16D4 VSEL(0x001D16D4, 0x001D1488)
#define CAL_1D0C98 VSEL(0x001D0C98, 0x001D0BCA)
#define CAL_1D0CAA VSEL(0x001D0CAA, 0x001D0BDC)
#define CAL_1E05B1 VSEL(0x001E05B1, 0x001E03D0)
#define CAL_1E05F1 VSEL(0x001E05F1, 0x001E0410)
#define CAL_1D0CD8 VSEL(0x001D0CD8, 0x001D0C0A)
#define CAL_1E0549 VSEL(0x001E0549, 0x001E0368)
#define CAL_1E06B5 VSEL(0x001E06B5, 0x001E04D4)
#define CAL_1D24A4 VSEL(0x001D24A4, 0x001D2359)
#define CAL_1D24D8 VSEL(0x001D24D8, 0x001D238D)
#define CAL_1D0C86 VSEL(0x001D0C86, 0x001D0BB8)
#define CAL_1F0B8C VSEL(0x001F0B8C, 0x001F0020)
#define CAL_1F0B9C VSEL(0x001F0B9C, 0x001F0030)
#define CAL_1F0DAC VSEL(0x001F0DAC, 0x001F0240)
#define CAL_1F0DBC VSEL(0x001F0DBC, 0x001F0250)

extern bit b_FD38_14;
extern bit b_FD9A_7;
extern bit b_FDC0_7;
extern bit b_FDC2_10;
extern const uint16 c_70128;
extern const uint8 c_70B5A;
extern const uint8 c_70B5B;
extern const uint8 c_70B5C;
extern const uint8 c_70B5D;
extern const uint8 c_70B5E;
extern const uint8 c_70B5F;
extern const uint8 c_70B60;
extern const uint8 c_70B61;
extern const uint8 c_70B62;
extern const uint8 c_70B63;
extern const uint8 c_70B64;
extern const uint8 c_70B65;
extern const uint8 c_70B75;
extern const uint8 c_70B76;
extern const uint8 c_70B77;
extern const uint8 c_70B78;
extern const uint8 c_70B79;
extern const uint8 c_70B7A;
extern const uint8 c_70B7B;
extern const uint8 c_70B7C;
extern const uint8 c_70B7D;
extern const uint8 c_70B7E;
extern const uint8 c_70B7F;
extern const uint8 c_70B80;
extern const uint8 c_70B81;
extern const uint8 c_70B82;
extern const uint8 c_70B83;
extern const uint8 c_70B84;
extern const uint8 c_70B85;
extern const uint8 c_70B86;
extern const uint8 c_70B87;
extern const uint8 c_70B88;
extern const uint8 c_70B89;
extern const uint8 c_70B8A;
extern const uint8 c_70B8B;
extern const uint8 c_70B8C;
extern const uint8 c_70D5E;
extern const sint8 c_70E31;
extern uint8 v_4009D;
extern uint8 v_4009E;
extern uint8 v_4009F;
extern uint8 v_400A0;
extern uint8 v_400A1;
extern uint8 v_400A2;
extern uint8 v_400A4;
extern uint8 v_400A5;
extern uint8 v_400A6;
extern uint8 v_40121;
extern uint8 v_4021D;
extern uint8 v_4021E;
extern uint8 v_4047F;
extern uint16 v_405BA;
extern uint16 v_405BE;
extern uint16 v_405C6;
extern uint16 v_405C8;
extern sint16 v_405D4;
extern sint16 v_405D6;
extern sint16 v_405D8;
extern sint16 v_405DA;
extern sint16 v_405DC;
extern sint16 v_405DE;
extern sint16 v_405E0;
extern sint16 v_405E2;
extern uint16 v_405E4;
extern uint16 v_405E6;
extern uint16 v_405E8;
extern uint16 v_405EA;
extern sint16 v_405EC;
extern sint16 v_405EE;
extern sint16 v_405F0;
extern sint16 v_405F2;
extern sint16 v_405F4;
extern sint16 v_405F6;
extern sint16 v_405F8;
extern sint16 v_405FA;
extern sint16 v_405FC;
extern sint16 v_405FE;
extern sint16 v_40600;
extern sint16 v_40602;
extern sint16 v_40604;
extern sint16 v_40606;
extern sint16 v_40608;
extern sint16 v_4060A;
extern uint16 v_4060C;
extern uint16 v_4060E;
extern uint16 v_40610;
extern uint16 v_40612;
extern uint16 v_40614;
extern uint16 v_40616;
extern uint16 v_4061C;
extern uint16 v_4061E;
extern uint16 v_40620;
extern uint16 v_40622;
extern uint16 v_40624;
extern uint16 v_40626;
extern uint16 v_4062C;
extern uint16 v_4062E;
extern uint16 v_40630;
extern uint16 v_40632;
extern uint16 v_40634;
extern uint16 v_40636;
extern uint16 v_40638;
extern uint16 v_4063A;
extern uint16 v_4063C;
extern uint16 v_4063E;
extern uint16 v_40640;
extern uint16 v_40642;
extern uint16 v_40648;
extern uint16 v_4064A;
extern uint16 v_40650;
extern uint16 v_40652;
extern uint16 v_40654;
extern uint16 v_40656;
extern uint16 v_40658;
extern uint16 v_4065A;
extern uint16 v_4065C;
extern uint16 v_4065E;
extern uint16 v_40660;
extern uint16 v_40662;
extern uint16 v_40664;
extern uint16 v_40666;
extern uint16 v_40668;
extern uint16 v_4066A;
extern uint16 v_40670;
extern uint16 v_40672;
extern uint16 v_4067A;
extern uint16 v_4067C;
extern uint16 v_4067E;
extern uint16 v_40680;
extern uint16 v_40C72;
extern uint16 v_40C82;
extern uint16 v_40C84;
extern uint16 v_40DA6;
extern uint16 v_40DAA;
extern uint16 v_40DE0;
extern uint16 v_40DF0;
extern uint16 v_40DF2;
extern uint16 v_40F14;
extern uint16 x_E13A;
extern sint32 x_s32_E378;
extern sint32 x_s32_E37C;
#define CAL_1D085F VSEL(0x001D085F, 0x001D07C6)
#define CAL_1D086C VSEL(0x001D086C, 0x001D07D3)
#define CAL_1D088B VSEL(0x001D088B, 0x001D07F2)
#define CAL_1D0B6C VSEL(0x001D0B6C, 0x001D0AC8)
#define CAL_1D0C74 VSEL(0x001D0C74, 0x001D0BA6)
#define CAL_1D0CBC VSEL(0x001D0CBC, 0x001D0BEE)
#define CAL_1D2498 VSEL(0x001D2498, 0x001D234D)
#define CAL_1D249E VSEL(0x001D249E, 0x001D2353)
#define CAL_1E04F9 VSEL(0x001E04F9, 0x001E0318)
#define CAL_1E0501 VSEL(0x001E0501, 0x001E0320)
#define CAL_1E0509 VSEL(0x001E0509, 0x001E0328)
#define CAL_1E0665 VSEL(0x001E0665, 0x001E0484)
#define CAL_1E066D VSEL(0x001E066D, 0x001E048C)
#define CAL_1E0675 VSEL(0x001E0675, 0x001E0494)
#define CAL_1E197C VSEL(0x001E197C, 0x001E16B6)
#define CAL_1E199C VSEL(0x001E199C, 0x001E16D6)
#define CAL_1E19BC VSEL(0x001E19BC, 0x001E16F6)
#define CAL_1E1A3C VSEL(0x001E1A3C, 0x001E1776)
#define CAL_1E1AD8 VSEL(0x001E1AD8, 0x001E1812)
#define CAL_1E1B58 VSEL(0x001E1B58, 0x001E1892)
#define CAL_1E1BD8 VSEL(0x001E1BD8, 0x001E1912)
#define CAL_1E1BF8 VSEL(0x001E1BF8, 0x001E1932)
#define CAL_1E1C18 VSEL(0x001E1C18, 0x001E1952)
#define CAL_1E1C98 VSEL(0x001E1C98, 0x001E19D2)
#define CAL_1E1D18 VSEL(0x001E1D18, 0x001E1A52)
#define CAL_1E1D98 VSEL(0x001E1D98, 0x001E1AD2)
#define CAL_1F0954 VSEL(0x001F0954, 0x001E3CFE)
#define CAL_1F099C VSEL(0x001F099C, 0x001E3D46)
#define CAL_1F09E4 VSEL(0x001F09E4, 0x001E3D8E)
#define CAL_1F0AA4 VSEL(0x001F0AA4, 0x001E3E4E)
#define CAL_1F0B04 VSEL(0x001F0B04, 0x001E3EAE)
#define CAL_1F0B4C VSEL(0x001F0B4C, 0x001E3EF6)
#define CAL_1F0B6C VSEL(0x001F0B6C, 0x001F0000)
#define CAL_1F0BAC VSEL(0x001F0BAC, 0x001F0040)
#define CAL_1F0C2C VSEL(0x001F0C2C, 0x001F00C0)
#define CAL_1F0CAC VSEL(0x001F0CAC, 0x001F0140)
#define CAL_1F0D0C VSEL(0x001F0D0C, 0x001F01A0)
#define CAL_1F0D6C VSEL(0x001F0D6C, 0x001F0200)
#define CAL_1F0D8C VSEL(0x001F0D8C, 0x001F0220)
#define CAL_1F0DCC VSEL(0x001F0DCC, 0x001F0260)
#define CAL_1F0E4C VSEL(0x001F0E4C, 0x001F02E0)
#define CAL_1F0ECC VSEL(0x001F0ECC, 0x001F0360)
#define CAL_1F0F2C VSEL(0x001F0F2C, 0x001F03C0)
#define CAL_1F0F8C VSEL(0x001F0F8C, 0x001F0420)
#define CAL_1F0FD4 VSEL(0x001F0FD4, 0x001F0468)
#define CAL_1F101C VSEL(0x001F101C, 0x001F04B0)
#define CAL_1F10DC VSEL(0x001F10DC, 0x001F0570)
#define CAL_1F113C VSEL(0x001F113C, 0x001F05D0)
extern uint16 absdiff_u16(uint16 a, uint16 b);
extern sint16 add_s16_sat_hi(uint16 a0, uint16 a1);
extern uint16 add_u16_s16_sat(uint16 a, uint16 b);
extern uint8 add_u8_s16_sat(uint16 a, sint16 b);
extern uint16 div_frac_s16_rnd_sat(uint16 a0, uint16 a1);
extern uint16 scale_u16_knee_0842(uint16 a0, uint16 a1);
extern uint16 scale_u32_knee_0842(sint32 a, uint16 b);
extern uint16 lerp_u16(uint16 a, uint16 b, uint16 c);
extern sint16 mul_s16_shr8_sat(sint16 a, uint16 b);
extern uint16 mul_u16_shr12_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr13_sat(uint16 a, uint16 b);
extern uint16 mul_u16_shr5_sat(uint16 a0, uint16 a1);
extern sint16 mulfrac_s16(sint16 a, uint16 b);
extern uint16 mulfrac_u16(uint16 a, uint16 b);
extern uint8 tab_dcurve_w_u8(const uint8 *t, uint16 x);

extern const uint8 c_6C2DE[];
extern const uint8 c_6C2E6[];
extern const uint8 c_6C2EE[];
extern const uint8 c_6C2F6[];
extern const uint8 c_6C2FE[];
extern const uint8 c_6C306[];
#if SW_VERSION == 430037
/* f37_168C0..f37_168C6: four empty far-table callbacks preceding tabcalc_load_torque_step (430037 only). */
void f37_168C0(void) { }
void f37_168C2(void) { }
void f37_168C4(void) { }
void f37_168C6(void) { }
#endif

/* Main load/torque table interpolation and torque-limit calculation step. */
void tabcalc_load_torque_step(void) /* 430069: 0x170A4 */
{
    uint8 t;

    if (!flt_tco_model_ok) {
        tab_axis_x_u16(CAL_1D0C98, x_E0E4);
        tab_axis_y_u16(CAL_1D0CAA, x_E33A);
        t = tab_map_u8(CAL_1E05B1);
        v_405D0 = muldiv_s16_rnd_sat(sub_u16_s16_sat(t, v_40433), 0x200, sub_u16_s16_sat(t, 0x41));
    } else
        v_405D0 = 0;
    if (!b_FDB2_5) {
        t = tab_map_u8(CAL_1E05F1);
        v_40682 = t - (uint16)v_4042F;
        v_405D2 = muldiv_s16_rnd_sat(v_40682, 0x200, sub_u16_s16_sat(t, 0x3C));
        tab_axis_x_u16(CAL_1D0CD8, v_40682 + 0xFF);
        v_400A3 = tab_curve_u8(CAL_1E0549);
        v_400A7 = tab_curve_u8(CAL_1E06B5);
        v_40618 = v_4061A = tab_curve_u8(CAL_1D24A4);
        v_40628 = v_4062A = tab_curve_u8(CAL_1D24D8);
    } else {
        v_405D2 = 0;
        v_40682 = 0;
        v_400A3 = v_400A7 = 0x80;
        v_40618 = v_4061A = v_40628 = v_4062A = 0x20;
    }
    if (!flt_tco_model_ok && !b_FDB2_5 && v_4042F > c_70D5F) {
        if (add_s16_sat(v_405D0, v_405D2) < 0)
            v_40644 = div_frac_u16_sat(0x40, add_u16_sat(0x200, abs_s16(add_s16_sat(v_405D0, v_405D2))));
        else
            v_40644 = mul_u16_shr8_sat_b(add_u16_sat(0x200, abs_s16(add_s16_sat(v_405D0, v_405D2))), 0xFF0);
    } else
        v_40644 = 0x2000;
    v_40646 = div_frac_u16_sat(0x400, v_40644);
    if (!can_rx_slot1_valid && c_70B1B == 0)
        teg_dew_temp_est = v_40101;
    if (!opst_puc) goto L_172C2;
    tab_axis_x_u16(CAL_1D0C86, x_E324);
    v_4064C = tab_curve_u16(CAL_1F0B8C);
    v_4064E = tab_curve_u16(CAL_1F0B9C);
    v_4066C = tab_curve_u16(CAL_1F0DAC);
    v_4066E = tab_curve_u16(CAL_1F0DBC);
    goto L_17378;
L_172C2:
    if (!b_FD38_14) goto L_17318;
    tab_axis_x_u16(CAL_1D0B6C, x_E0E4);
    v_40650 = tab_curve_u16(CAL_1F0B4C);
    v_40652 = tab_curve_u16(CAL_1F0B6C);
    v_4067E = tab_curve_u16(CAL_1F0D6C);
    v_40680 = tab_curve_u16(CAL_1F0D8C);
    goto L_17378;
L_17318:
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u16(CAL_1D0CAA, x_E33A);
    v_40650 = tab_map_u16(CAL_1F0BAC);
    v_40652 = tab_map_u16(CAL_1F0C2C);
    v_4067E = tab_map_u16(CAL_1F0DCC);
    v_40680 = tab_map_u16(CAL_1F0E4C);
L_17378:
    tab_axis_x_u16(CAL_1D0CAA, x_E33A);
    v_400A1 = tab_curve_u8(CAL_1E0501);
    v_400A0 = tab_curve_u8(CAL_1E04F9);
    v_400A2 = tab_curve_u8(CAL_1E0509);
    v_400A5 = tab_curve_u8(CAL_1E066D);
    v_400A4 = tab_curve_u8(CAL_1E0665);
    v_400A6 = tab_curve_u8(CAL_1E0675);
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u8(CAL_1D086C, v_4021D);
    v_40640 = mul_u16_shr8_sat_b(tab_map_u16(CAL_1F0AA4), v_400A1 << 1);
    v_40664 = mul_u16_shr8_sat_b(tab_map_u16(CAL_1F10DC), v_400A5 << 1);
    tab_axis_y_u8(CAL_1D086C, v_4021E);
    v_40642 = mul_u16_shr8_sat_b(tab_map_u16(CAL_1F0AA4), v_400A1 << 1);
    v_40666 = mul_u16_shr8_sat_b(tab_map_u16(CAL_1F10DC), v_400A5 << 1);
    if (!b_FD9A_4) goto L_174AE;
    if (b_FD9A_7) goto L_174AE;
    if (b_FD52_14) goto L_174AE;
    v_405E4 = 0;
    v_4009E = 128;
    v_405E6 = 0;
    v_4009F = 128;
    goto L_17572;
L_174AE:
    v_405E4 = sub_u16_s16_sat(v_40DAA, add_u16_s16_sat(mul_u16_shr12_sat(v_40DA6, v_40C84), v_40C7E));
    v_405E8 = add_s16_sat_hi(mul_u16_shr12_sat(v_40DA6, (v_40C82 >> 4) + (v_40C72 >> 4)), v_40C7E);
    v_4009E = add_u8_s16_sat(128, (sint8)(((sint16)(div_frac_s16_rnd_sat(v_405E4, v_405E8))) >> 8));
    v_405E6 = sub_u16_s16_sat(v_40F18, add_u16_s16_sat(mul_u16_shr12_sat(v_40F14, v_40DF2), v_40DEC));
    v_405EA = add_s16_sat_hi(mul_u16_shr12_sat(v_40F14, (v_40DF0 >> 4) + (v_40DE0 >> 4)), v_40DEC);
    v_4009F = add_u8_s16_sat(128, (sint8)(((sint16)(div_frac_s16_rnd_sat(v_405E6, v_405EA))) >> 8));
L_17572:
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u8(CAL_1D085F, v_4009E);
    v_405F8 = mul_s16_shr8_sat((tab_map_u16(CAL_1F09E4)) - 32768, v_400A0 << 2);
    v_40608 = mul_s16_shr8_sat((tab_map_u16(CAL_1F101C)) - 32768, v_400A4 << 2);
    tab_axis_y_u8(CAL_1D085F, v_4009F);
    v_405FA = mul_s16_shr8_sat((tab_map_u16(CAL_1F09E4)) - 32768, v_400A0 << 2);
    v_4060A = mul_s16_shr8_sat((tab_map_u16(CAL_1F101C)) - 32768, v_400A4 << 2);
    if (!sa_pump_relay_cmd) goto L_17674;
    tab_axis_x_u16(CAL_1D16D4, (b_FDC2_10 || !cfg_sa_diag_dis) ? 0 : x_E13A);
    tab_axis_y_u16(CAL_1D0CBC, x_E324);
    v_4065E = tab_map_u16(CAL_1F0B04);
    v_40672 = tab_map_u16(CAL_1F113C);
    goto L_1767C;
L_17674:
    v_4065E = 0;
    v_40672 = 0;
L_1767C:
    tab_axis_y_u16(CAL_1D0CBC, x_E324);
    tab_axis_x_u8(CAL_1D083A, (uint8)((b_FDC0_7 || !cfg_o2_dn_present) ? 0 : v_40121));
    v_405F0 = (tab_map_u16(CAL_1F0954)) - 32768;
    v_40600 = (tab_map_u16(CAL_1F0F8C)) - 32768;
    tab_axis_x_u8(CAL_1D0841, (uint8)((b_FDC0_7 || !cfg_o2_dn_present) ? 0 : v_40121));
    v_405F2 = (tab_map_u16(CAL_1F099C)) - 32768;
    v_40602 = (tab_map_u16(CAL_1F0FD4)) - 32768;
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u8(CAL_1D088B, v_4047F);
    v_405D4 = mul_s16_shr8_sat((tab_map_u16(CAL_1F0CAC)) - 32768, v_400A2 << 1);
    v_405D6 = mul_s16_shr8_sat((tab_map_u16(CAL_1F0D0C)) - 32768, v_400A2 << 1);
    v_405DC = mul_s16_shr8_sat((tab_map_u16(CAL_1F0ECC)) - 32768, v_400A6 << 1);
    v_405DE = mul_s16_shr8_sat((tab_map_u16(CAL_1F0F2C)) - 32768, v_400A6 << 1);
    x_s32_E378 = x_s32_E37C = -(sint32)v_4065E;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_energy_b1) << 8)) + x_s32_E378) + v_405D4) + ((sint32)v_405F0 << 1);
    if (!opst_puc) goto L_17838;
    x_s32_E378 += v_4064C;
    goto L_17862;
L_17838:
    x_s32_E378 = ((v_405F8 + x_s32_E378) + v_40650) + v_40640;
L_17862:
    if (x_s32_E378 > 0) goto L_17876;
    v_405C6 = 0;
    goto L_1788A;
L_17876:
    v_405C6 = scale_u32_knee_0842(x_s32_E378, v_400A3);
L_1788A:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_energy_b2) << 8)) + x_s32_E37C) + v_405D6) + ((sint32)v_405F2 << 1);
    if (!opst_puc) goto L_178EE;
    x_s32_E37C += v_4064E;
    goto L_17918;
L_178EE:
    x_s32_E37C = ((v_405FA + x_s32_E37C) + v_40652) + v_40642;
L_17918:
    if (x_s32_E37C > 0) goto L_1792C;
    v_405C8 = 0;
    goto L_17940;
L_1792C:
    v_405C8 = scale_u32_knee_0842(x_s32_E37C, v_400A3);
L_17940:
    x_s32_E378 = x_s32_E37C = -(sint32)v_40672;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2E6, v_405BE) << 8)) + x_s32_E378) + v_405DC) + ((sint32)v_40600 << 1);
    if (!opst_puc) goto L_179C0;
    x_s32_E378 += v_4066C;
    goto L_179EA;
L_179C0:
    x_s32_E378 = ((v_40608 + x_s32_E378) + v_4067E) + v_40664;
L_179EA:
    if (x_s32_E378 > 0) goto L_179FE;
    v_40658 = 0;
    goto L_17A12;
L_179FE:
    v_40658 = scale_u32_knee_0842(x_s32_E378, v_400A7);
L_17A12:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2E6, teg_dew_acc_dn_b2) << 8)) + x_s32_E37C) + v_405DE) + ((sint32)v_40602 << 1);
    if (!opst_puc) goto L_17A76;
    x_s32_E37C += v_4066E;
    goto L_17AA0;
L_17A76:
    x_s32_E37C = ((v_4060A + x_s32_E37C) + v_40680) + v_40666;
L_17AA0:
    if (x_s32_E37C > 0) goto L_17AB4;
    v_4065A = 0;
    goto L_17AC8;
L_17AB4:
    v_4065A = scale_u32_knee_0842(x_s32_E37C, v_400A7);
L_17AC8:
    if (b_FDB2_5) goto L_17B38;
    if (v_4042F <= c_70D5E) goto L_17B38;
    v_40634 = div_frac_u16_sat(((absdiff_u16(v_405C6, teg_dew_energy_b1)) >> 3) + 8, absdiff_u16(v_40658, v_405BE) + 0x40);
    v_40636 = div_frac_u16_sat(((absdiff_u16(v_405C8, teg_dew_energy_b2)) >> 3) + 8, absdiff_u16(v_4065A, teg_dew_acc_dn_b2) + 0x40);
    goto L_17B48;
L_17B38:
    v_40634 = 8192;
    v_40636 = 8192;
L_17B48:
    if (opst_puc) goto L_17BA6;
    v_40674 = 0;
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u16(CAL_1D0CAA, x_E33A);
    v_40610 = mul_u16_shr5_sat(tab_map_u16(CAL_1E19BC), v_40618);
    v_40612 = mul_u16_shr5_sat(tab_map_u16(CAL_1E1A3C), v_4061A);
    goto L_17C14;
L_17BA6:
    v_40674 += x_E324 >> 4;
    tab_axis_x_u16(CAL_1D0C74, v_40674);
    v_40610 = mul_u16_shr5_sat(v_40618, tab_curve_u16(CAL_1E197C));
    v_40612 = mul_u16_shr5_sat(v_4061A, tab_curve_u16(CAL_1E199C));
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u16(CAL_1D0CAA, x_E33A);
L_17C14:
    v_40618 = mul_u16_shr5_sat(v_40618, tab_map_u16(CAL_1E1AD8));
    v_4061A = mul_u16_shr5_sat(v_4061A, tab_map_u16(CAL_1E1B58));
    v_40614 = mul_u16_shr8_sat_b(v_40618, c_70B5E << 1);
    v_40616 = mul_u16_shr8_sat_b(v_4061A, c_70B5F << 1);
    if (v_405C6 <= teg_dew_energy_b1) goto L_17CA0;
    teg_dew_energy_b1 = lerp_u16(teg_dew_energy_b1, v_405C6, mul_u16_shr13_sat(v_40646, mul_u16_shr13_sat(v_40618, v_40634)));
    goto L_17CC8;
L_17CA0:
    teg_dew_energy_b1 = lerp_u16(teg_dew_energy_b1, v_405C6, mul_u16_shr13_sat(v_40644, mul_u16_shr13_sat(v_40610, v_40634)));
L_17CC8:
    if (v_405C8 <= teg_dew_energy_b2) goto L_17CFC;
    teg_dew_energy_b2 = lerp_u16(teg_dew_energy_b2, v_405C8, mul_u16_shr13_sat(v_40646, mul_u16_shr13_sat(v_4061A, v_40636)));
    goto L_17D24;
L_17CFC:
    teg_dew_energy_b2 = lerp_u16(teg_dew_energy_b2, v_405C8, mul_u16_shr13_sat(v_40644, mul_u16_shr13_sat(v_40612, v_40636)));
L_17D24:
    if (opst_puc) goto L_17D7E;
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u16(CAL_1D0CAA, x_E33A);
    v_40620 = mul_u16_shr5_sat(tab_map_u16(CAL_1E1C18), v_40628);
    v_40622 = mul_u16_shr5_sat(tab_map_u16(CAL_1E1C98), v_4062A);
    goto L_17DE2;
L_17D7E:
    tab_axis_x_u16(CAL_1D0C74, v_40674);
    v_40620 = mul_u16_shr5_sat(v_40628, tab_curve_u16(CAL_1E1BD8));
    v_40622 = mul_u16_shr5_sat(v_4062A, tab_curve_u16(CAL_1E1BF8));
    tab_axis_x_u16(CAL_1D0C98, x_E0E4);
    tab_axis_y_u16(CAL_1D0CAA, x_E33A);
L_17DE2:
    v_40628 = mul_u16_shr5_sat(v_40628, tab_map_u16(CAL_1E1D18));
    v_4062A = mul_u16_shr5_sat(v_4062A, tab_map_u16(CAL_1E1D98));
    if (b_FD12_8) goto L_17E20;
    if (!teg_dew_b2_dry) goto L_17E20;
    b_FD12_8 = 1;
L_17E20:
    if (b_FD12_8) goto L_17E8A;
    tab_axis_x_u16(CAL_1D0CBC, x_E324);
    v_4009D = tab_curve_u8(CAL_1D249E);
    v_40628 = mulfrac_u16(v_40628, (uint16)v_4009D << 8);
    v_4062A = mulfrac_u16(v_4062A, v_4009D << 8);
    v_40620 = mulfrac_u16(v_40620, v_4009D << 8);
    v_40622 = mulfrac_u16(v_40622, v_4009D << 8);
L_17E8A:
    if (v_40658 <= v_405BE) goto L_17EB4;
    v_405BE = lerp_u16(v_405BE, v_40658, mul_u16_shr13_sat(v_40646, v_40628));
    goto L_17ED2;
L_17EB4:
    v_405BE = lerp_u16(v_405BE, v_40658, mul_u16_shr13_sat(v_40644, v_40620));
L_17ED2:
    if (v_4065A <= teg_dew_acc_dn_b2) goto L_17EFC;
    teg_dew_acc_dn_b2 = lerp_u16(teg_dew_acc_dn_b2, v_4065A, mul_u16_shr13_sat(v_40646, v_4062A));
    goto L_17F1A;
L_17EFC:
    teg_dew_acc_dn_b2 = lerp_u16(teg_dew_acc_dn_b2, v_4065A, mul_u16_shr13_sat(v_40644, v_40622));
L_17F1A:
    if (teg_dew_b2_dry) goto L_17F34;
    if (v_405BE >= c_70128) goto L_17F32;
    if (teg_dew_acc_dn_b2 < c_70128) goto L_17F34;
L_17F32:
    b_FD12_8 = 0;
L_17F34:
    if (v_40676 < v_40678) goto L_18876;
    v_40648 = scale_u16_knee_0842(v_4064C, c_70B7D);
    v_4064A = scale_u16_knee_0842(v_4064E, c_70B7D);
    v_40668 = scale_u16_knee_0842(v_4066C, c_70B84);
    v_4066A = scale_u16_knee_0842(v_4066E, c_70B84);
    if (!b_FD38_14) goto L_17FC6;
    v_4062C = scale_u16_knee_0842(v_40650, c_70B7B);
    v_4062E = scale_u16_knee_0842(v_40652, c_70B7C);
    v_4067A = scale_u16_knee_0842(v_4067E, c_70B82);
    v_4067C = scale_u16_knee_0842(v_40680, c_70B83);
    goto L_18006;
L_17FC6:
    v_4062C = scale_u16_knee_0842(v_40650, c_70B79);
    v_4062E = scale_u16_knee_0842(v_40652, c_70B7A);
    v_4067A = scale_u16_knee_0842(v_4067E, c_70B80);
    v_4067C = scale_u16_knee_0842(v_40680, c_70B81);
L_18006:
    v_4063C = mul_u16_shr8_sat_b(v_40640, c_70B77 << 1);
    v_4063E = mul_u16_shr8_sat_b(v_40642, c_70B77 << 1);
    v_40660 = mul_u16_shr8_sat_b(v_40664, c_70B8A << 1);
    v_40662 = mul_u16_shr8_sat_b(v_40666, c_70B8A << 1);
    v_405F4 = mul_s16_shr8_sat(v_405F8, c_70B87 << 1);
    v_405F6 = mul_s16_shr8_sat(v_405FA, c_70B87 << 1);
    v_40604 = mul_s16_shr8_sat(v_40608, c_70B8C << 1);
    v_40606 = mul_s16_shr8_sat(v_4060A, c_70B8C << 1);
    v_4065C = mul_u16_shr8_sat_b(v_4065E, c_70B78 << 1);
    v_40670 = mul_u16_shr8_sat_b(v_40672, c_70B8B << 1);
    v_405EC = mul_s16_shr8_sat(v_405F0, c_70B75 << 1);
    v_405EE = mul_s16_shr8_sat(v_405F2, c_70B76 << 1);
    v_405FC = mul_s16_shr8_sat(v_40600, c_70B88 << 1);
    v_405FE = mul_s16_shr8_sat(v_40602, c_70B89 << 1);
    v_405D8 = mul_s16_shr8_sat(v_405D4, c_70B7E << 1);
    v_405DA = mul_s16_shr8_sat(v_405D6, c_70B7F << 1);
    v_405E0 = mul_s16_shr8_sat(v_405DC, c_70B85 << 1);
    v_405E2 = mul_s16_shr8_sat(v_405DE, c_70B86 << 1);
    x_s32_E378 = x_s32_E37C = -(sint32)v_4065C;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_acc_up_b1) << 8)) + x_s32_E378) + ((sint32)v_405EC << 1)) + v_405D8;
    if (!opst_puc) goto L_181CA;
    x_s32_E378 += v_40648;
    goto L_181F6;
L_181CA:
    x_s32_E378 = ((v_4062C + x_s32_E378) + v_4063C) + v_405F4;
L_181F6:
    if (x_s32_E378 > 0) goto L_1820A;
    v_40638 = 0;
    goto L_1821E;
L_1820A:
    v_40638 = scale_u32_knee_0842(x_s32_E378, v_400A3);
L_1821E:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2DE, teg_dew_acc_up_b2) << 8)) + x_s32_E37C) + ((sint32)v_405EE << 1)) + v_405DA;
    if (!opst_puc) goto L_18282;
    x_s32_E37C += v_4064A;
    goto L_182AE;
L_18282:
    x_s32_E37C = ((v_4062E + x_s32_E37C) + v_4063E) + v_405F6;
L_182AE:
    if (x_s32_E37C > 0) goto L_182C2;
    v_4063A = 0;
    goto L_182D6;
L_182C2:
    v_4063A = scale_u32_knee_0842(x_s32_E37C, v_400A3);
L_182D6:
    x_s32_E378 = x_s32_E37C = -(sint32)v_40670;
    x_s32_E378 = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2E6, v_405BA) << 8)) + x_s32_E378) + ((sint32)v_405FC << 1)) + v_405E0;
    if (!opst_puc) goto L_18356;
    x_s32_E378 += v_40668;
    goto L_18382;
L_18356:
    x_s32_E378 = ((v_4067A + x_s32_E378) + v_40660) + v_40604;
L_18382:
    if (x_s32_E378 > 0) goto L_18396;
    v_40654 = 0;
    goto L_183AA;
L_18396:
    v_40654 = scale_u32_knee_0842(x_s32_E378, v_400A7);
L_183AA:
    x_s32_E37C = (((mulfrac_s16((teg_dew_temp_est - c_70E31) << 6, tab_dcurve_w_u8(c_6C2E6, teg_dew_acc_dn_b1) << 8)) + x_s32_E37C) + ((sint32)v_405FE << 1)) + v_405E2;
    if (!opst_puc) goto L_1840E;
    x_s32_E37C += v_4066A;
    goto L_1843A;
L_1840E:
    x_s32_E37C = ((v_4067C + x_s32_E37C) + v_40662) + v_40606;
L_1843A:
    if (x_s32_E37C > 0) goto L_1844E;
    v_40656 = 0;
    goto L_18462;
L_1844E:
    v_40656 = scale_u32_knee_0842(x_s32_E37C, v_400A7);
L_18462:
    if (b_FDB2_5) goto L_184D2;
    if (v_4042F <= c_70D5E) goto L_184D2;
    v_40630 = div_frac_u16_sat(((absdiff_u16(v_40638, teg_dew_acc_up_b1)) >> 3) + 8, absdiff_u16(v_40654, v_405BA) + 0x40);
    v_40632 = div_frac_u16_sat(((absdiff_u16(v_4063A, teg_dew_acc_up_b2)) >> 3) + 8, absdiff_u16(v_40656, teg_dew_acc_dn_b1) + 0x40);
    goto L_184E2;
L_184D2:
    v_40630 = 8192;
    v_40632 = 8192;
L_184E2:
    if (!opst_puc) goto L_1850C;
    v_4060C = mul_u16_shr8_sat_b(v_40610, c_70B5C << 1);
    v_4060E = mul_u16_shr8_sat_b(v_40612, c_70B5D << 1);
    goto L_18530;
L_1850C:
    v_4060C = mul_u16_shr8_sat_b(v_40610, c_70B5A << 1);
    v_4060E = mul_u16_shr8_sat_b(v_40612, c_70B5B << 1);
L_18530:
    if (!sa_pump_relay_cmd) goto L_1856E;
    v_40614 = mul_u16_shr8_sat_b(v_40614, tab_dcurve_w_u8(c_6C2EE, teg_dew_energy_b1) << 3);
    v_40616 = mul_u16_shr8_sat_b(v_40616, tab_dcurve_w_u8(c_6C2EE, teg_dew_energy_b2) << 3);
    goto L_185A6;
L_1856E:
    v_40614 = mul_u16_shr8_sat_b(v_40614, tab_dcurve_w_u8(c_6C2FE, teg_dew_energy_b1) << 3);
    v_40616 = mul_u16_shr8_sat_b(v_40616, tab_dcurve_w_u8(c_6C2FE, teg_dew_energy_b2) << 3);
L_185A6:
    if (v_40638 <= teg_dew_acc_up_b1) goto L_185DA;
    teg_dew_acc_up_b1 = lerp_u16(teg_dew_acc_up_b1, v_40638, mul_u16_shr13_sat(v_40646, mul_u16_shr13_sat(v_40614, v_40630)));
    goto L_18602;
L_185DA:
    teg_dew_acc_up_b1 = lerp_u16(teg_dew_acc_up_b1, v_40638, mul_u16_shr13_sat(v_40644, mul_u16_shr13_sat(v_4060C, v_40630)));
L_18602:
    if (v_4063A <= teg_dew_acc_up_b2) goto L_18636;
    teg_dew_acc_up_b2 = lerp_u16(teg_dew_acc_up_b2, v_4063A, mul_u16_shr13_sat(v_40646, mul_u16_shr13_sat(v_40616, v_40632)));
    goto L_1865E;
L_18636:
    teg_dew_acc_up_b2 = lerp_u16(teg_dew_acc_up_b2, v_4063A, mul_u16_shr13_sat(v_40644, mul_u16_shr13_sat(v_4060E, v_40632)));
L_1865E:
    v_40624 = mul_u16_shr8_sat_b(v_40628, c_70B64 << 1);
    v_40626 = mul_u16_shr8_sat_b(v_4062A, c_70B65 << 1);
    if (!opst_puc) goto L_186AC;
    v_4061C = mul_u16_shr8_sat_b(v_40620, c_70B62 << 1);
    v_4061E = mul_u16_shr8_sat_b(v_40622, c_70B63 << 1);
    goto L_186D0;
L_186AC:
    v_4061C = mul_u16_shr8_sat_b(v_40620, c_70B60 << 1);
    v_4061E = mul_u16_shr8_sat_b(v_40622, c_70B61 << 1);
L_186D0:
    if (!sa_pump_relay_cmd) goto L_1870E;
    v_40624 = mul_u16_shr8_sat_b(v_40624, tab_dcurve_w_u8(c_6C2F6, teg_dew_energy_b1) << 3);
    v_40626 = mul_u16_shr8_sat_b(v_40626, tab_dcurve_w_u8(c_6C2F6, teg_dew_energy_b2) << 3);
    goto L_18746;
L_1870E:
    v_40624 = mul_u16_shr8_sat_b(v_40624, tab_dcurve_w_u8(c_6C306, teg_dew_energy_b1) << 3);
    v_40626 = mul_u16_shr8_sat_b(v_40626, tab_dcurve_w_u8(c_6C306, teg_dew_energy_b2) << 3);
L_18746:
    if (b_FD12_7) goto L_18750;
    if (!teg_dew_b1_dry) goto L_18750;
    b_FD12_7 = 1;
L_18750:
    if (b_FD12_7) goto L_187BA;
    tab_axis_x_u16(CAL_1D0CBC, x_E324);
    v_4009D = tab_curve_u8(CAL_1D2498);
    v_40624 = mulfrac_u16(v_40624, (uint16)v_4009D << 8);
    v_40626 = mulfrac_u16(v_40626, v_4009D << 8);
    v_4061C = mulfrac_u16(v_4061C, v_4009D << 8);
    v_4061E = mulfrac_u16(v_4061E, v_4009D << 8);
L_187BA:
    if (v_40654 <= v_405BA) goto L_187E4;
    v_405BA = lerp_u16(v_405BA, v_40654, mul_u16_shr13_sat(v_40646, v_40624));
    goto L_18802;
L_187E4:
    v_405BA = lerp_u16(v_405BA, v_40654, mul_u16_shr13_sat(v_40644, v_4061C));
L_18802:
    if (v_40656 <= teg_dew_acc_dn_b1) goto L_1882C;
    teg_dew_acc_dn_b1 = lerp_u16(teg_dew_acc_dn_b1, v_40656, mul_u16_shr13_sat(v_40646, v_40626));
    goto L_1884A;
L_1882C:
    teg_dew_acc_dn_b1 = lerp_u16(teg_dew_acc_dn_b1, v_40656, mul_u16_shr13_sat(v_40644, v_4061E));
L_1884A:
    if (teg_dew_b1_dry) goto L_18864;
    if (v_405BA >= c_70128) goto L_18862;
    if (teg_dew_acc_dn_b1 < c_70128) goto L_18864;
L_18862:
    b_FD12_7 = 0;
L_18864:
    x_E14A = (teg_dew_acc_up_b1 >> 1) + (teg_dew_acc_up_b2 >> 1);
L_18876:
    ;

}
#pragma c166cc asmpro off
