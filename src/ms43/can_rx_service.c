/* can_rx_service.c - CAN service can_rx_service_poll (430037 f37_1D336): start-up latches of the message-object states,
 * receive handling of messages 0, 5, 3/4 and 6 with their timeout faults, then the transmit frames x_EFE6.. / x_EFC6..
 * Its own translation unit because it declares draft-local views that other modules declare differently:
 * i_FDAE, x_EFD6 and x_EFD7 volatile, x_E1A6 as a word (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
/* Byte stores of a call result stop protecting their register after the storing statement (BSTEND; scoped, see docs/compiler-rules.md). */
#pragma c166cc bstend on
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "globals.h"
#include "fltrep.h"
#include "calapi.h"
#include "protos.h"
extern uint32 vl_40700;
extern uint16 v_40878;
extern uint8 v_4042F;
extern uint16 x_EFC8;
extern sint32 x_E378;
extern uint16 v_4070A;
extern uint16 v_4070C;
extern uint32 xl_E378;
extern const uint8 c_70B1B;
extern uint8 v_40433;
extern uint16 v_406FE;
extern uint16 v_404C8;
extern uint16 x_E02A;
extern uint16 x_E03A;
extern uint16 x_E0E4;
extern uint8 v_4011B;
extern uint8 v_40119;
extern uint16 x_E040;
extern const uint16 c_708CC;
extern const uint16 c_700CC;
extern uint8 i_FB5C;
extern const uint8 c_70C51;
extern uint8 i_FB55;
extern bit b_FDAE_6;
extern bit b_FDAE_7;
extern bit b_FDAE_3;
/* volatile (file-local): stock reloads the low byte after storing i_FDAE (069 "mov [0xFDAE], r4; movb rl4, [0xFDAE];
   movb [0xEFDA], rl4"), and the store keeps rl4 busy for the following loads of the message data (069 0xFDAE <- x_E1A8).
   Without volatile: the reload is dropped and rl5/rl4 are swapped (both versions differ from stock). */
extern volatile uint16 i_FDAE;
extern uint8 v_40110;
extern const uint8 c_70E0E;
extern uint8 v_400FC, v_400FB;
extern uint8 x_E1A3, x_E1A4, x_E1A5, x_E1A8;
/* Message data bytes 0xE1A6..0xE1AA: 430069 0xE1A6 is also the boot loader's ldr_crc_tab (RAM reused after start-up),
   which stays at 0xE1A6 in 430037, so no address map (as in can.c): 430037 names its own addresses. */
#if SW_VERSION == 430069
extern uint8 x_E1A9;
#define RX_E1A9 x_E1A9
extern uint16 x_E1A6;
#define RX_E1A6 x_E1A6
#else
extern uint8 x37_E19F;
#define RX_E1A9 x37_E19F
extern uint16 x37_E19C;
#define RX_E1A6 x37_E19C
#endif
extern uint16 v_40908, v_4090A, v_40906, v_40904;
extern uint8 x_u8_EF01, x_u8_EF00;

extern uint8 can_xef10_slot_read(uint8 n);
extern void can_xef00_ctrl_init(void);
extern void can_rx_amt_timeout_reset(void);
extern void can_rx_amt_state_reset(void);
extern void can_rx_flags_fd22_reset(void);
extern void can_rx_clr_fd22_15(void);
extern void can_amt_clr_x_e1ac(void);
extern void tq_limit_init_step(void);
extern void f37_10210(void);
extern void f_2B27C(uint8 *o, const uint8 *t, uint8 c, uint8 d);
extern void f_2B46E(uint8 *a, const uint8 *b);
extern const uint8 c_6D08E[];
#define FDEF_543F4(n)   (c_6D08E + 22 * (n))
extern uint16 sub_u16_sat(uint16 a, uint16 b);
extern uint8 sub_u8_sat(uint16 v, uint16 n);
extern uint8 f_51174(uint8 a, uint8 b);
extern uint32 tick_delta_u16(void);

extern uint8 i_FB5A, i_FB5D, i_FB5E, i_FB61, i_FB62;
extern uint8 v_40100, v_40105, v_40106, v_40109, v_4010B, v_4010C, v_4010D, v_40112, v_40113, v_40118, v_4011A;
extern uint8 v_40404;
extern uint16 v_40700, v_4070E;
extern uint16 v_41006;
extern uint16 x_E032, x_E038, x_E1B4, x_E1BC;
extern uint8 x_E34D;
#if SW_VERSION == 430069
extern uint8 RX_E1A7, RX_E1AA;
#define RX_E1A7 RX_E1A7
#define RX_E1AA RX_E1AA
#else
extern uint8 x37_E19D, x37_E1A0;
#define RX_E1A7 x37_E19D
#define RX_E1AA x37_E1A0
#endif
extern volatile uint16 x_EF12, x_EF16, x_EF20, x_EF30, x_EF40, x_EF42, x_EF46, x_EF50, x_EF52, x_EF56,
    x_EF60, x_EF62, x_EF66, x_EF70, x_EF72, x_EF76;
extern uint16 x_EFC0, x_EFCC, x_EFDE, x_EFD0, x_EFE0;
extern uint8 x_EFC6, x_EFC7, x_EFCA, x_EFCB, x_EFCE, x_EFCF, x_EFD7, x_EFD8, x_EFD9, x_EFDA, x_EFDB,
    x_EFDC, x_EFDD, x_EFE6, x_EFE7, x_EFE8, x_EFE9, x_EFEA, x_EFEB, x_EFEC, x_EFED, x_EFEE, x_EFEF;
extern uint16 c_700CC;

extern const uint16 c_708D8, c_708DA, c_708DC, c_708DE, c_708E0, c_708E2, c_709B0, c_709B8, c_709BA, c_70A1C, c_7090C;
extern const uint8 c_70B1A, c_70A3D, c_70A68, c_70A69, c_70A6A, c_70A6B, c_70A6F, c_70A73, c_70A82, c_70AB3, c_70AB4, c_70AB5,
    c_70AB6, c_70ABA, c_70ABE, c_70AF8, c_70AF9, c_70AFA, c_70B10, c_70B4E, c_70BF0, c_70BF1, c_70C3D, c_70C4F,
    c_70C50, c_70C52, c_70C53, c_70C95, c_70CA9, c_70D22, c_70D28, c_70D52, c_70D63, c_70D68, c_70D88, c_70E0D,
    c_70E0F, c_70E10;

extern bit b_FD0A_0, b_FD0A_4, b_FD0A_6, b_FD0A_7, b_FD0E_1, b_FD0E_2, b_FD16_14, b_FD16_15, b_FD18_0, b_FD18_1,
    b_FD18_2, b_FD1A_2, b_FD1C_9, b_FD1C_11, b_FD1C_13, b_FD1C_15, b_FD1E_1, b_FD1E_2, b_FD1E_3, b_FD1E_4,
    b_FD1E_7, b_FD1E_11, b_FD1E_12, b_FD1E_13, b_FD1E_14, b_FD1E_15, b_FD20_1, b_FD20_2, b_FD20_3, b_FD20_4,
    b_FD20_5, b_FD20_6, b_FD20_7, cfg_trans_smg, b_FD20_12, b_FD20_13, b_FD20_14, b_FD20_15, b_FD22_0, b_FD22_1,
    b_FD22_2, b_FD22_3, b_FD22_4, b_FD22_5, b_FD22_6, b_FD22_7, b_FD22_8, b_FD22_11, b_FD22_12, b_FD22_13,
    b_FD22_14, b_FD22_15, b_FD24_0, b_FD24_1, b_FD24_2, b_FD26_8, b_FD26_10, b_FD26_11, b_FD28_0, b_FD2A_12,
    opst_stop, b_FD2E_3, b_FD2E_4, flag_clutch_pressed, b_FD34_9, b_FD40_8, flt_maf_sensor, b_FD46_6, fmon_obd_cycle_en, b_FD4A_1,
    b_FD54_14, flag_igk_on, b_FD8C_10, b_FD8C_11, cfg_trans_auto, b_FD9C_1, b_FD9C_2, flag_at_in_gear, fmon_fault_active, b_FDB2_1,
    b_FDB2_5, b_FDBA_11, b_FDBA_12, b_FDBA_15, b_FDBC_0, b_FDBC_1, b_FDBC_2, b_FDC2_5, b_FDC4_14, b_FDFC_13;


/* fault numbers of this function: 430037 numbers are 4 lower (fltrep.h records, faults.h neighbours) */
#define FLT_075     VSEL(75, 71)
#define FLT_076     VSEL(76, 72)
#define FLT_079     VSEL(79, 75)
#define FLT_080     VSEL(80, 76)
#define FLT_081     VSEL(81, 77)
#define FLT_082     VSEL(82, 78)
#define FLT_158     VSEL(158, 152)
#define FLT_NMASK(n) ((uint16)~(1u << ((n) & 0x0F)))
#define FLT_RPT4X(n, k1, k2, b, fw, mask) \
    if (flag_igk_on) { \
        f_2B27C(FMON_REC(n), FDEF_543F4(n), k1, k2); \
        b = fmon_fault_active; \
        if (FMON(n).st & FMON_ST_TESTED) \
            fw &= mask; \
    } else \
        fmon_fault_type = 0;

#define FLT_RPTX(n, b, fw, mask) \
    if (flag_igk_on) { \
        f_2B46E(FMON_REC(n), FDEF_543F4(n)); \
        b = fmon_fault_active; \
        if (FMON(n).st & FMON_ST_TESTED) \
            fw &= mask; \
    } else \
        fmon_fault_type = 0;

inline bit or2(bit a, bit b) { return a || b; }
#pragma c166cc swtab 6C584
/* volatile (file-local): the stores to the transmit bytes x_EFD6/x_EFD7 end rl4's use, so the following loads and
   constants take rl4 as stock does (x_EFD6 = 0x88 then v_40105/v_40106 loaded into rl4; x_EFD7 = ... then
   v_40106 = 2/3 via rl4). Without volatile those use rl5/rl3 (both versions differ from stock). */
extern volatile uint8 x_EFD6;
extern volatile uint8 x_EFD7;
/* 430037 counterparts whose 069 names map elsewhere in link/v37-addrs.json (c_709B0 -> 708E9, c_70D52 -> 70C84) */
#if SW_VERSION == 430037
extern const uint16 c37_708F0;
extern const uint8 c37_70C3E;
#define c_709B0 c37_708F0
#define c_70D52 c37_70C3E
#endif

#if SW_VERSION == 430037
extern bit b37_FD1C_14, b37_FD1E_0;
extern uint16 x37_EFCE;   /* 430037 bits at 0xFD1C.14 / 0xFD1E.0 (the 069 names b_FD1C_14, b_FD1E_0 map elsewhere) */
#endif
/* Poll and unpack incoming CAN receive frames. */
void can_rx_service_poll(void) /* 430069: 0x543F4 */
{
    uint8 t;
    uint16 w;

    if (!b_FD1E_2 || b_FD1C_15) {
#if SW_VERSION == 430069
        if (!cfg_trans_auto && !cfg_trans_smg) {
#else
        if (!cfg_trans_auto) {
#endif
            if ((x_EF10[0] & 0x0300) == 0x0200) {
                cfg_trans_auto = 1;
                if (c_70B1A == 2) {
                    bat_charge_cond = c_70B10;
                    v_4090C = (uint16)bat_charge_cond << 8;
                    v_408FC = (uint32)bat_charge_cond * 0x0708;
                    tab_axis_x_u8(VSEL(0x001D01FB, 0x001D01E8), bat_charge_cond);
                    v_40908 = tab_curve_u16(VSEL(0x001E1546, 0x001E1290));
                    tab_axis_x_u8(VSEL(0x001D01FB, 0x001D01E8), bat_charge_cond);
                    v_4090A = tab_curve_u16(VSEL(0x001E1EF8, 0x001E1BEA));
                    tab_axis_x_u8(VSEL(0x001D01FB, 0x001D01E8), bat_charge_cond);
                    v_40906 = tab_curve_u16(VSEL(0x001E1F5C, 0x001E1C4E));
                    tab_axis_x_u8(VSEL(0x001D01FB, 0x001D01E8), bat_charge_cond);
                    v_40904 = tab_curve_u16(VSEL(0x001E3614, 0x001E30C8));
                }
            }
#if SW_VERSION == 430069
            if ((x_EF60 & 0x0300) == 0x0200)
                cfg_trans_smg = 1;
#endif
        }
        if (!b_FD9C_1) {
            if ((x_EF20 & 0x0300) == 0x0200 || (x_EF30 & 0x0300) == 0x0200)
                b_FD9C_1 = 1;
        }
        if (!cfg_can_asc_present) {
            if ((x_EF40 & 0x0300) == 0x0200 || (x_EF50 & 0x0300) == 0x0200)
                cfg_can_asc_present = 1;
        }
#if SW_VERSION == 430069
        if (!b_FD22_0) {
            if ((x_EF70 & 0x0300) == 0x0200)
                b_FD22_0 = 1;
        }
#endif
        if (b_FD1C_15) {
            if (!cfg_trans_auto || !b_FD9C_1 || !cfg_can_asc_present)
                goto after_FD1C_15;
            goto clr_FD1C_15;
        } else if (main_loop_tick >= 0x03E8)
            b_FD1E_2 = 1;
        goto after_FD1C_15;
clr_FD1C_15:
        b_FD1C_15 = 0;
after_FD1C_15:
        ;
    }

    if (x_u8_EF01 & 0x80) {
        if (b_FD22_11) {
            can_xef00_ctrl_init();
            b_FD22_11 = 0;
        } else {
            b_FD22_11 = 1;
            x_u8_EF00 &= 0x41;
        }
        fmon_fault_type = 8;
    } else if (b_FD22_11) {
        can_xef00_ctrl_init();
        b_FD22_11 = 0;
    }
    FLT_RPT4X(FLT_075, c_70A3D, c_70A82, b_FDBA_11, v_410E8, FLT_NMASK(FLT_075))

    if (igk_adc_raw >= c_70D88) {
        if (v_40109 < c_70CA9)
            v_40109++;
        else
            b_FD22_3 = 1;
    } else {
        v_40109 = 0;
        b_FD22_3 = 0;
    }

    if (b_FD34_9) {
        /* message 0 */
        if (!cfg_trans_auto)
            goto call_5622C;
        else if (can_xef10_slot_read(0) == 0) {
            v_4010D = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_076, c_70A6B, c_70AB6, b_FDBA_12, v_410E8, FLT_NMASK(FLT_076))
            }
            if (b_FDBA_12)
                can_rx_amt_timeout_reset();
            else {
                can_rx_gear_sel = x_E1A3 & 7;
#if SW_VERSION == 430069
                if (can_rx_gear_sel == 6)
                    can_rx_gear_sel = 5;
#endif
                v_400FC = x_E1A3 >> 6;
                if (!flag_at_in_gear || !b_FD1A_2 || b_FD1E_7) {
                    switch (v_400FC) {
                    case 0:
                        b_FD1E_7 = c_70E0D != 0;
                        break;
                    case 1:
                        b_FD1E_7 = c_70E0F != 0;
                        break;
                    case 2:
                        b_FD1E_7 = c_70E10 != 0;
                        break;
                    default:
                        b_FD1E_7 = c_70E0E != 0;
                        break;
                    }
                }
                v_400FB = x_E1A4 & 0x0F;
                if (v_400FB == 0 || v_400FB == 6 || v_400FB == 8)
                    flag_at_in_gear = 0;
                else
                    flag_at_in_gear = 1;
                can_rx_amt_state &= 0x67;
                t = x_E1A4 & 0xF0;
                if (t < 0xC0) {
                    v_40110 = (v_40110 >> 4) | t;
                    switch (v_40110 & 0x10) { }   /* reproduces stock's discarded test "and r4, #0x0010" (069 0x546FA, 0x548AC; 037 0x1D60A) */
                    can_rx_amt_state |= (v_40110 & 0x40) >> 3;
                    t = v_40110 & 0x22;
                    switch (t) {
                    case 0x20:
                        can_rx_amt_state |= 0x22;
                        break;
                    case 0x02:
                        can_rx_amt_state |= 0x42;
                        break;
                    }
                }
                if (!b_FD1E_1) {
                    v_40117 = RX_E1A6;
                    if (v_40117 < 0xFF) {
                        v_4070E++;
                        if (v_4070E >= c_708E2)
                            b_FD1E_1 = 1;
                    } else
                        v_4070E = 0;
                }
                v_4011C = RX_E1AA;
            }
        } else if (b_FD22_8 && x_EF12 == 0xE087) {
            if (b_FD22_3) {
                v_4010D++;
                if (v_4010D == c_70B4E) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_076, c_70A6B, c_70AB6, b_FDBA_12, v_410E8, FLT_NMASK(FLT_076))
                    v_4010D = 0;
                    if (b_FDBA_12)
                        can_rx_amt_timeout_reset();
                }
            } else
                v_4010D = 0;
        } else {
            x_EF12 = 0xE087;
            x_EF16 &= 0xFF00;
            x_EF16 |= 0x0080;
            if (main_loop_tick >= 0x0D)
                b_FD22_8 = 1;
        }
        goto end_msg0;
call_5622C:
        can_rx_amt_timeout_reset();
end_msg0:
        ;


#if SW_VERSION == 430069
    /* message 5 */
    if (cfg_trans_smg) {
        if (can_xef10_slot_read(5) == 5) {
            v_40112 = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_081, c_70A68, c_70AB3, b_FDBC_1, v_410EA, FLT_NMASK(FLT_081))
            }
            if (b_FDBC_1)
#if SW_VERSION == 430069
                can_rx_amt_state_reset();
#else
;
#endif
            else {
                i_FDAE = x_E1A3;
                can_rx_gear_sel = x_E1A3 & 7;
                if (can_rx_gear_sel == 6)
                    can_rx_gear_sel = 5;
                can_rx_cruise_btn = b_FDAE_3;
                i_FB58 = (x_E1A3 >> 5) & 3;
                b_FD20_7 = b_FDAE_7;
                can_rx_amt_state &= 0x67;
                t = x_E1A4 & 0xF0;
                if (t < 0xC0) {
                    v_40110 = (v_40110 >> 4) | t;
                    switch (v_40110 & 0x10) { }   /* reproduces stock's discarded test "and r4, #0x0010" (069 0x546FA, 0x548AC; 037 0x1D60A) */
                    can_rx_amt_state |= (v_40110 & 0x40) >> 3;
                    t = v_40110 & 0x22;
                    switch (t) {
                    case 0x20:
                        can_rx_amt_state |= 0x22;
                        break;
                    case 0x02:
                        can_rx_amt_state |= 0x42;
                        break;
                    }
                }
                i_FDAE = x_E1A5;
                b_FD20_3 = b_FDAE_3;
                b_FD20_4 = scratch_bit5;
                b_FD20_5 = b_FDAE_6;
                i_FB5B = RX_E1A6;
                x_E1BC = mulfrac_u16(c_709B0, (uint16)i_FB5B << 8);
                if (!b_FD0A_4)
                    i_FB5A = i_FB5B;
                i_FB5E = RX_E1A7;
                if (!b_FD0A_4 && x_E1BA != 0)
                    i_FB5D = i_FB5E;
                i_FDAE = x_E1A8;
                b_FD20_12 = scratch_bit0;
                i_FB55 = (x_E1A8 >> 2) & 0x0F;
                i_FB57 = x_E1A8 >> 6;
                if (can_rx_gear_sel == 0 || !b_FD1A_2 || b_FD1E_7) {
                    switch (i_FB57) {
                    case 0:
                        b_FD1E_7 = c_70C52 != 0;
                        break;
                    case 1:
                        b_FD1E_7 = c_70C50 != 0;
                        break;
                    case 2:
                        b_FD1E_7 = c_70C53 != 0;
                        break;
                    case 3:
                        b_FD1E_7 = c_70C4F != 0;
                        break;
                    default:
                        b_FD1E_7 = c_70C51 != 0;
                        break;
                    }
                }
                i_FB5C = RX_E1A9;
                i_FB5F = RX_E1AA;
                b_FD20_13 = 1;
                b_FD0A_7 = 1;
                b_FDFC_13 = 0;
                if (can_rx_cruise_btn && ac_load_delay_tmr < c_700CC) {
                    ac_load_delay_tmr = c_700CC;
                    b_FD2A_12 = 1;
                }
            }
        } else if (b_FD24_1 && x_EF62 == 0xA087) {
            if (b_FD22_3) {
                v_40112++;
                if (v_40112 == c_70AF8) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_081, c_70A68, c_70AB3, b_FDBC_1, v_410EA, FLT_NMASK(FLT_081))
                    v_40112 = 0;
                    if (b_FDBC_1)
#if SW_VERSION == 430069
                        can_rx_amt_state_reset();
#else
;
#endif
                }
            } else
                v_40112 = 0;
        } else {
            x_EF62 = 0xA087;
            x_EF66 &= 0xFF00;
            x_EF66 |= 0x0080;
            if (main_loop_tick >= 0x0D)
                b_FD24_1 = 1;
        }
    } else
#if SW_VERSION == 430069
        can_rx_amt_state_reset();
#else
;
#endif


    /* state machine, while a message 5 frame was received */
    if (b_FD20_13) {
        if (i_FB55 != i_FB56) {
            i_FB56 = i_FB55;
            x_E1B8 = c_708CC;
        }
        if (x_E1B8 != 0) {
            x_E1B8--;
            if (i_FB64 >= c_70A73)
                i_FB64 = i_FB64 - c_70A73;
            else
                i_FB64 = 0;
        } else {
            i_FB64 += c_70A73;
            if (i_FB64 < c_70A73)
                i_FB64 = 0xFF;
        }
        switch (i_FB58) {
        case 0:
            if (can_rx_cruise_btn) {
                if (b_FD20_7) {
                    if (i_FB5B <= c_70D68 && vs_filt_u16 < c_70A1C) {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                        b_FD20_1 = 1;
                    } else {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x10;
                    }
                } else {
                    can_rx_asc_mode = 2;
                    can_rx_egs_status = 0x11;
                }
            } else if (x_E1BC < c_709B8) {
                can_rx_asc_mode = 0;
                can_rx_egs_status = 0;
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 1:
            if (can_rx_cruise_btn) {
                if (i_FB63 == 1) {
                    x_E1AE++;
                    if (x_E1AE < 1)
                        x_E1AE = 0xFFFF;
                } else {
                    x_E1AE = 0;
                    x_E1B6 = 0;
                }
                if (x_E1AE > c_708D8) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if ((x_E032 > x_E040 ? x_E032 : x_E040) + c_709BA < x_E1BC) {
                        x_E1B6++;
                        if (x_E1B6 < 1)
                            x_E1B6 = 0xFFFF;
                    }
                    if (x_E1B6 > c_708E0) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x21;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 2:
            if (can_rx_cruise_btn) {
                if (i_FB63 == 2) {
                    x_E1B0++;
                    if (x_E1B0 < 1)
                        x_E1B0 = 0xFFFF;
                } else {
                    x_E1B0 = 0;
                    x_E1B4 = 0;
                }
                if (x_E1B0 > c_708DA) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if (i_FB57 == 3) {
                        x_E1B4++;
                        if (x_E1B4 < 1)
                            x_E1B4 = 0xFFFF;
                    }
                    if (x_E1B4 > c_708DE) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x22;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        case 3:
            if (can_rx_cruise_btn) {
                if (i_FB63 == 3) {
                    x_E1B2++;
                    if (x_E1B2 < 1)
                        x_E1B2 = 0xFFFF;
                } else {
                    x_E1B2 = 0;
                    x_E1B6 = 0;
                }
                i_FB63 = 3;
                if (x_E1B2 > c_708DC) {
                    can_rx_asc_mode = 3;
                    can_rx_egs_status = 0x20;
                } else {
                    if ((x_E032 > x_E040 ? x_E032 : x_E040) + c_709BA < x_E1BC) {
                        x_E1B6++;
                        if (x_E1B6 < 1)
                            x_E1B6 = 0xFFFF;
                    }
                    if (x_E1B6 > c_708E0) {
                        can_rx_asc_mode = 3;
                        can_rx_egs_status = 0x21;
                    } else {
                        can_rx_asc_mode = 0;
                        can_rx_egs_status = 0;
                    }
                }
            } else {
                can_rx_asc_mode = 2;
                can_rx_egs_status = 1;
            }
            break;
        }
        i_FB63 = i_FB58;
        if (can_rx_egs_status > 0 && can_rx_egs_status < 0x30) {
            i_FB65 += c_70A73;
            if (i_FB65 < c_70A73)
                i_FB65 = 0xFF;
        } else {
            if (i_FB65 >= c_70A73)
                i_FB65 = i_FB65 - c_70A73;
            else
                i_FB65 = 0;
        }
        if ((uint8)~f_51174((uint8)RX_E1A6, i_FB55) != i_FB5C) {
            i_FB66 += c_70A73;
            if (i_FB66 < c_70A73)
                i_FB66 = 0xFF;
            can_rx_asc_mode = 2;
            can_rx_egs_status = 0x30;
        } else {
            if (i_FB66 >= c_70A73)
                i_FB66 = i_FB66 - c_70A73;
            else
                i_FB66 = 0;
        }
    }
    if (b_FDBC_1) {
        can_rx_asc_mode = 1;
        can_rx_egs_status = 0x40;
    }
    if (i_FB64 >= c_70ABE) {
        can_rx_asc_mode = 2;
        can_rx_egs_status = 0x50;
        i_FB61 = x_E032 >> 2;
        i_FB62 = x_E0BA >> 2;
        fmon_fault_type = 4;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    } else if (i_FB66 >= c_70ABE) {
        i_FB61 = x_E032 >> 2;
        i_FB62 = x_E0BA >> 2;
        fmon_fault_type = 2;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    } else if (i_FB65 >= c_70ABE) {
        i_FB61 = x_E032 >> 2;
        i_FB62 = x_E0BA >> 2;
        fmon_fault_type = 1;
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    } else if (!can_rx_cruise_btn && i_FB64 == 0 && i_FB66 == 0 && i_FB65 == 0) {
        FLT_RPTX(FLT_158, b_FDC4_14, v_410F2, FLT_NMASK(FLT_158))
    }
    if (can_rx_asc_mode == 0 && !b_FDC4_14) {
        if (can_rx_cruise_btn && i_FB58 != 0) {
            b_FD20_6 = 1;
            if (i_FB58 == 2)
                i_FB60 = f_51174(muldiv_u16_sat(i_FB5F, 0x23E7, 0x2710), c_70BF0);
            else
                i_FB60 = 0xFF;
        } else {
            i_FB60 = 0xFF;
            if (!b_FD0A_4 && !b_FD0A_6)
                b_FD20_6 = 0;
        }
    } else
        i_FB60 = 0xFF;
    if (b_FD20_12) {
        if (i_FB60 < c_70BF1)
            ;
        else
            i_FB60 = c_70BF1;
    }
    b_FD20_13 = 0;


    /* messages 3 and 4 */
    if (cfg_can_asc_present) {
        if (can_xef10_slot_read(3) == 3) {
            v_4010B = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_079, c_70A69, c_70AB4, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
            }
            b_FD22_4 = 1;
            if (flt_can_rx_slot3)
                can_rx_flags_fd22_reset();
            else {
                i_FDAE = x_E1A3;
                b_FD22_12 = scratch_bit0;
                b_FD22_13 = scratch_bit1;
                if (!b_FD22_12 && !b_FD22_13 && (uint8)RX_E1A6 == 0xFF && RX_E1A7 == 0) {
                    b_FD1E_11 = 0;
                    b_FD1E_12 = 0;
                    b_FD1E_13 = 1;
                    b_FD1E_14 = 0;
                } else if (b_FD22_12 && !b_FD22_13 && (uint8)RX_E1A6 < 0xFF && RX_E1A7 == 0) {
                    b_FD1E_11 = 1;
                    b_FD1E_12 = 0;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else if (!b_FD22_12 && b_FD22_13 && RX_E1A7 > 0 && (uint8)~((uint8 *)&RX_E1A7)[0] == ((uint8 *)&RX_E1A6)[0]) {
                    b_FD1E_11 = 0;
                    b_FD1E_12 = 1;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else
                    b_FD1E_14 = 1;
                if (!b_FD0A_0) {
                    v_40119 = RX_E1A6;
                    v_4011B = RX_E1A7;
                    v_4011A = RX_E1A9;
                }
                i_FDAE = x_E1A4;
                b_FD22_14 = scratch_bit1;
                if (b_FD24_0 = scratch_bit2) {
                    if (v_40111 == 0) {
                        b_FD16_14 = 1;
                        v_406F4 = 0;
                    } else
                        v_40111--;
                } else {
                    v_40111 = c_70C95;
                    b_FD16_14 = 0;
                    v_406F4 = (((uint16)x_E1A5 << 5) + (x_E1A4 >> 3)) << 3;
                }
            }
        } else if (b_FD22_5 && x_EF42 == 0x602A) {
            if (b_FD22_3) {
                v_4010B++;
                if (v_4010B == c_70AF9) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_079, c_70A69, c_70AB4, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
                    v_4010B = 0;
                    if (flt_can_rx_slot3)
                        can_rx_flags_fd22_reset();
                }
            } else
                v_4010B = 0;
            if (b_FD24_0 && !flt_can_rx_slot3) {
                if (v_40111 == 0) {
                    b_FD16_14 = 1;
                    v_406F4 = 0;
                } else
                    v_40111--;
            }
        } else {
            x_EF42 = 0x602A;
            x_EF46 &= 0xFF00;
            x_EF46 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD22_5 = 1;
        }
        if (flt_can_rx_slot3)
            goto call_56272;
        else if (can_xef10_slot_read(4) == 4) {
            v_4010C = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_080, c_70A6A, c_70AB5, b_FDBC_0, v_410EA, FLT_NMASK(FLT_080))
            }
            if (b_FDBC_0)
                can_rx_clr_fd22_15();
            else {
                i_FDAE = RX_E1A7;
                b_FD22_15 = scratch_bit2;
            }
        } else if (b_FD22_6 && x_EF52 == 0x603E) {
            if (b_FD22_3) {
                v_4010C++;
                if (v_4010C == c_70AFA) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_080, c_70A6A, c_70AB5, b_FDBC_0, v_410EA, FLT_NMASK(FLT_080))
                    v_4010C = 0;
                    if (b_FDBC_0)
                        can_rx_clr_fd22_15();
                }
            } else
                v_4010C = 0;
        } else {
            x_EF52 = 0x603E;
            x_EF56 &= 0xFF00;
            x_EF56 |= 0x0050;
            if (main_loop_tick >= 0x31)
                b_FD22_6 = 1;
        }
        goto end_msg4;
call_56272:
        can_rx_clr_fd22_15();
end_msg4:
        ;
    } else {
        can_rx_flags_fd22_reset();
        can_rx_clr_fd22_15();
    }

    /* message 6 */
    if (b_FD22_0) {
        if (can_xef10_slot_read(6) == 6) {
            v_40113 = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_082, c_70A6F, c_70ABA, b_FDBC_2, v_410EA, FLT_NMASK(FLT_082))
            }
            if (b_FDBC_2)
                #if SW_VERSION == 430069
                can_amt_clr_x_e1ac();
#else
                can_rx_clr_fd22_15();
#endif
            else if ((uint8)(x_E1A8 & 0x0F) == 1 && (uint16)(x_E1A3 + (x_E1A4 << 8)) != 0x8000) {
                if ((uint16)(x_E1A3 + (x_E1A4 << 8)) > 0x7FFF)
                    x_E1AC = 0x7FFF - (uint16)(x_E1A3 + (x_E1A4 << 8));
                else
                    x_E1AC = x_E1A3 + (x_E1A4 << 8);
            } else
                x_E1AC = 0;
        } else if (b_FD24_2 && x_EF72 == 0xA03E) {
            if (b_FD22_3) {
                v_40113++;
                if (v_40113 == c_70C3D) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_082, c_70A6F, c_70ABA, b_FDBC_2, v_410EA, FLT_NMASK(FLT_082))
                    v_40113 = 0;
                    if (b_FDBC_2)
                        #if SW_VERSION == 430069
                        can_amt_clr_x_e1ac();
#else
                        can_rx_clr_fd22_15();
#endif
                }
            } else
                v_40113 = 0;
        } else {
            x_EF72 = 0xA03E;
            x_EF76 &= 0xFF00;
            x_EF76 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD24_2 = 1;
        }
    } else
        #if SW_VERSION == 430069
        can_amt_clr_x_e1ac();
#else
        can_rx_clr_fd22_15();
#endif

    if (flag_at_in_gear != b_FD20_14)
        b_FD20_15 = 1;
    b_FD20_14 = flag_at_in_gear;
#else
    /* 430037: messages 3 and 4 (1D70C-1D9FC) */
    /* messages 3 and 4 */
    if (cfg_can_asc_present) {
        if (can_xef10_slot_read(3) == 3) {
            v_4010B = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_079, c_70A69, c_70AB4, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
            }
            b_FD22_4 = 1;
            if (flt_can_rx_slot3)
                can_rx_flags_fd22_reset();
            else {
                i_FDAE = x_E1A3;
                b_FD22_12 = scratch_bit0;
                b_FD22_13 = scratch_bit1;
                if (!b_FD22_12 && !b_FD22_13 && (uint8)RX_E1A6 == 0xFF && RX_E1A7 == 0) {
                    b_FD1E_11 = 0;
                    b_FD1E_12 = 0;
                    b_FD1E_13 = 1;
                    b_FD1E_14 = 0;
                } else if (b_FD22_12 && !b_FD22_13 && (uint8)RX_E1A6 < 0xFF && RX_E1A7 == 0) {
                    b_FD1E_11 = 1;
                    b_FD1E_12 = 0;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else if (!b_FD22_12 && b_FD22_13 && RX_E1A7 > 0 && (uint8)~((uint8 *)&RX_E1A7)[0] == ((uint8 *)&RX_E1A6)[0]) {
                    b_FD1E_11 = 0;
                    b_FD1E_12 = 1;
                    b_FD1E_13 = 0;
                    b_FD1E_14 = 0;
                } else
                    b_FD1E_14 = 1;
                if (!b_FD0A_0) {
                    v_40119 = RX_E1A6;
                    v_4011B = RX_E1A7;
                    v_4011A = RX_E1A9;
                }
                i_FDAE = x_E1A4;
                b_FD22_14 = scratch_bit1;
                if (b_FD24_0 = scratch_bit2) {
                    if (v_40111 == 0) {
                        b_FD16_14 = 1;
                        v_406F4 = 0;
                    } else
                        v_40111--;
                } else {
                    v_40111 = c_70C95;
                    b_FD16_14 = 0;
                    v_406F4 = (((uint16)x_E1A5 << 5) + (x_E1A4 >> 3)) << 3;
                }
            }
        } else if (b_FD22_5 && x_EF42 == 0x602A) {
            if (b_FD22_3) {
                v_4010B++;
                if (v_4010B == c_70AF9) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_079, c_70A69, c_70AB4, flt_can_rx_slot3, v_410E8, FLT_NMASK(FLT_079))
                    v_4010B = 0;
                    if (flt_can_rx_slot3)
                        can_rx_flags_fd22_reset();
                }
            } else
                v_4010B = 0;
            if (b_FD24_0 && !flt_can_rx_slot3) {
                if (v_40111 == 0) {
                    b_FD16_14 = 1;
                    v_406F4 = 0;
                } else
                    v_40111--;
            }
        } else {
            x_EF42 = 0x602A;
            x_EF46 &= 0xFF00;
            x_EF46 |= 0x0080;
            if (main_loop_tick >= 0x31)
                b_FD22_5 = 1;
        }
        if (flt_can_rx_slot3)
            goto call_56272;
        else if (can_xef10_slot_read(4) == 4) {
            v_4010C = 0;
            if (b_FD22_3) {
                FLT_RPT4X(FLT_080, c_70A6A, c_70AB5, b_FDBC_0, v_410EA, FLT_NMASK(FLT_080))
            }
            if (b_FDBC_0)
                can_rx_clr_fd22_15();
            else {
                i_FDAE = RX_E1A7;
                b_FD22_15 = scratch_bit2;
            }
        } else if (b_FD22_6 && x_EF52 == 0x603E) {
            if (b_FD22_3) {
                v_4010C++;
                if (v_4010C == c_70AFA) {
                    fmon_fault_type = 8;
                    FLT_RPT4X(FLT_080, c_70A6A, c_70AB5, b_FDBC_0, v_410EA, FLT_NMASK(FLT_080))
                    v_4010C = 0;
                    if (b_FDBC_0)
                        can_rx_clr_fd22_15();
                }
            } else
                v_4010C = 0;
        } else {
            x_EF52 = 0x603E;
            x_EF56 &= 0xFF00;
            x_EF56 |= 0x0050;
            if (main_loop_tick >= 0x31)
                b_FD22_6 = 1;
        }
        goto end_msg4;
call_56272:
        can_rx_clr_fd22_15();
end_msg4:
        ;
    } else {
        can_rx_flags_fd22_reset();
        can_rx_clr_fd22_15();
    }
#endif
    }

#if SW_VERSION == 430069
    tq_limit_init_step();
#else
    f37_10210();
#endif
    if (b_FD22_7) {
        x_u8_EF01 &= 0xF7;
        x_EFE6 = 0x88;
        i_FDAE = 0;
        scratch_bit0 = flag_igk_on;
        scratch_bit1 = flt_crank_sensor;
        v_40708--;
        if (v_40708 == 0) {
            v_40708 = 0x32;
            if (b_FD22_4 && !b_FD1E_14)
                b_FD22_2 = 1;
            else
                b_FD22_2 = 0;
            b_FD22_4 = 0;
        }
        scratch_bit2 = b_FD22_2;
        switch (v_40118) {
        case 2:
            #if SW_VERSION == 430069
            scratch_bit5 = 1;
            #else
            scratch_bit4 = 1;
            #endif
            break;
        case 1:
            #if SW_VERSION == 430069
            scratch_bit4 = 1;
            #else
            scratch_bit5 = 1;
            #endif
            break;
        case 3:
            scratch_bit4 = 1;
            scratch_bit5 = 1;
            break;
        }
        b_FDAE_7 = flt_maf_sensor;
        x_EFE7 = i_FDAE;
        x_EFEB = div_frac_u8_sat(x_E032, c_709B0);
        x_EFE8 = div_frac_u8_sat(x_E038, c_709B0);
        w = mulfrac_u16(x_E0E4 << 3, 0xCCCC);
        x_EFE9 = w;
        x_EFEA = w >> 8;
        x_EFEC = div_frac_u8_sat(x_E040, c_709B0);
#if SW_VERSION == 430069
        i_FDAE = 0;
        if (can_rx_asc_mode == 3) {
            b_FDAE_6 = 1;
            b_FDAE_7 = 1;
        } else if (can_rx_asc_mode == 2) {
            b_FDAE_6 = 0;
            b_FDAE_7 = 1;
        } else if (can_rx_asc_mode == 1) {
            b_FDAE_6 = 1;
            b_FDAE_7 = 0;
        } else {
            b_FDAE_6 = 0;
            b_FDAE_7 = 0;
        }
        x_EFED = i_FDAE;
#else
        x_EFED = 0;
#endif
        x_EFEE = div_frac_u8_sat(mulfrac_u16(x_E03A, x_E02A), c_709B0);
        x_EFEF = 0;
        x_EFE0 = 0x6595;
        x_EFD6 = 0x88;
        if (v_40105 == 0) {
            v_40105 = 7;
            switch (v_40106) {
            case 0:
                x_EFD7 = 0x11;
                if (flag_igk_on)
                    v_40106 = 2;
                break;
            case 2:
                i_FDAE = 0;
                scratch_bit0 = b_FD4A_1;
                scratch_bit1 = fmon_obd_cycle_en;
                scratch_bit2 = fmon_obd_cycle_en;
                if (b_FD46_6)
                    i_FDAE |= (v_41050 & 7) << 3;
                x_EFD7 = i_FDAE | 0x80;
                if (flag_igk_on)
                    v_40106 = 3;
                break;
            case 3:
                x_EFD7 = (uint8)(c_709B0 >> 4) | 0xC0;
                if (flag_igk_on)
                    v_40106 = 0;
                break;
            default:
                v_40106 = 0;
                x_EFD7 = 0x11;
                break;
            }
        } else
            v_40105--;
        x_EFD8 = v_400FF;
        if (!b_FDC2_5) {
            w = sub_u16_sat(v_404C8, 0x1C43) / 0x18;
            if (w < 0xFE)
                x_EFD9 = w;
            else
                x_EFD9 = 0xFE;
        } else
            x_EFD9 = 0xFF;
        i_FDAE = 0;
        scratch_bit0 = flag_clutch_pressed;
        if (tab_dcurve_w_u16(VSEL(0x448C, 0x4310), v_406FE) < x_E29E || v_40433 > c_70D22) {
            b_FDAE_3 = 1;
            b_FD1E_15 = 1;
        } else {
            b_FDAE_3 = 0;
            b_FD1E_15 = 0;
        }
        i_FDAE = (i_FDAE & 0x1F) | ((uint16)v_40100 << 5);
        x_EFDA = i_FDAE;
        if (b_FD16_15)
            t = 0xFF;
        else {
            t = cruise_pid_out >> 8;
            if (t >= 0xC9)
                t = 0xFE;
            else
                t = (uint16)t * 254 / 0xC9;
        }
        x_EFDB = t;
        if (b_FD0E_2)
            t = 0xFF;
        else {
            if (b_FD18_0) {
                if (v_41006 < cruise_pid_out)
                    t = cruise_pid_out >> 8;
                else
                    t = v_41006 >> 8;
            } else
                t = x_E34D;
            if (t >= 0xC9)
                t = 0xFE;
            else
                t = (uint16)t * 254 / 0xC9;
            if (b_FD40_8 && v_40118 == 3 && t > c_70D63)
                t = c_70D63;
        }
        x_EFDC = t;
        i_FDAE = 0;
        if (!b_FD26_8)
            scratch_bit0 = flag_brake_sw | flag_brake_test_sw;
        else {
            scratch_bit1 = 1;
            scratch_bit0 = 1;
        }
        if (b_FD0E_1)
            scratch_bit2 = 1;
        else
            scratch_bit2 = 0;
        if (cruise_active_latch && v_41006 > cruise_pid_out)
            i_FDAE = i_FDAE & 0xFFC7;
        else {
            switch ((uint8)(cruise_fsm_state - 1)) {
            case 0:
            case 1:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0008;
                break;
            case 2:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0028;
                break;
            case 3:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0018;
                break;
            case 4:
                i_FDAE = (i_FDAE & 0xFFC7) | 0x0038;
                break;
            default:
                i_FDAE = i_FDAE & 0xFFC7;
                break;
            }
        }
        if (b_FD1C_13)
            i_FDAE = i_FDAE | 0x00C0;
        else
            i_FDAE = i_FDAE & 0xFF3F;
        x_EFDD = i_FDAE;
        x_EFDE = 0;
        x_EFD0 = 0x6595;
        x_EFC6 = 0x88;
        i_FDAE = 0;
#if SW_VERSION == 430069
        if (!b_FD8C_10)
            scratch_bit1 = or2(b_FD1C_9, b_FD22_1);
        else
            scratch_bit1 = b_FD1C_11;
#else
        if (!b_FD8C_10)
            scratch_bit1 = b37_FD1C_14;
        else
            scratch_bit1 = b37_FD1E_0;
#endif
        if (c_70B1B)
            b_FDAE_3 = 0;
        else
            b_FDAE_3 = b_FD18_1;
        scratch_bit4 = or2(b_FD26_11, b_FD26_10);
        b_FDAE_6 = or2(b_FD28_0, b_FD54_14);
        x_EFC7 = i_FDAE;
        tab_axis_x_u8(VSEL(0x001D0470, 0x001D0431), v_40404);
        xl_E378 = tick_delta_u16() * (uint16)div_u32_u16_sat((uint32)tab_curve_u16(VSEL(0x001E22C4, 0x001E1FAE)) * (uint16)((sint8)(uint8)v_40175 + 0x0400), 0x0400) + v_4070C;
        v_4070A += lsh_diag_res_tmp;
#if SW_VERSION == 430069
        v_4070C = x_E378;
        x_EFC8 = v_4070A;
        vl_40700 += lsh_diag_res_tmp;
#else
        vl_40700 += (uint16)(xl_E378 >> 16);
        v_4070C = x_E378;
        x_EFC8 = v_4070A;
#endif
        i_FDAE = 0;
        if (flag_igk_on && v_40433 > c_70D28) {
            if (!opst_stop || tco_start_ee_snap >= c_70D28) {
                if (tco_start_ee_snap >= c_70D28 && v_40433 <= tco_start_ee_snap)
                    goto set_FD1E_3;
                if (x_E29E > c_7090C) {
                    b_FD1E_3 = 1;
                    goto done_FD1E_3;
                }
                goto done_FD1E_3;
set_FD1E_3:
                b_FD1E_3 = 1;
done_FD1E_3:
                ;
            }
        } else if (sub_u8_sat(c_70D28, c_70D52) > v_40433)
            b_FD1E_3 = 0;
        if (!b_FD8C_11)
            b_FDAE_3 = b_FD1E_3;
        else
            b_FDAE_3 = b_FD1E_4;
        x_EFCA = i_FDAE;
#if SW_VERSION == 430069
        if (b_FDB2_5)
            x_EFCB = 0xFF;
        else
            x_EFCB = muldiv_u16_sat(v_4042F, 0x1F19, 0x2710);
        x_EFCC = 0;
        x_EFCE = (((sub_u16_sat(v_40878, 0x01F4) >> 4) < 0x3F) ? (sub_u16_sat(v_40878, 0x01F4) >> 4) : 0x3F) << 1;
        x_EFCF = 0;
#else
        x_EFCB = 0;
        x_EFCC = 0;
        x37_EFCE = 0;   /* 430037: bytes 6 and 7 of the frame cleared as one word */
#endif
        x_EFC0 = 0x6595;
    } else if (main_loop_tick >= 0x0B)
        b_FD22_7 = 1;
}
