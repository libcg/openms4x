/* hw_leaves.c - small MS42 timer/capture setup leaves and short call wrappers.
 * Addresses in comments are 0110C6 file offsets.
 */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern bit b_FD2A_7, b_FD9E_12, b_FD32_8;
extern volatile uint16 CCM3_FF58, CC13IC_FF92, SSCTIC_FF72, CC29IC_F184, CCM7_FF28;
extern volatile uint16 CC19IC_F166, CCM4_FF22, T2_FE40, T2CON_FF40, T2IC_FF60;
extern bit P8_FFD4_3;

extern void f_1C168(void);
extern void f_74984(void);
extern void f_1D242(void);
extern void f_2A41C(void);
extern void f_2B690(void);
extern void f_2AB60(void);
extern void f_2F916(void);
extern void f_27EA2(void);
extern void f_7099E(void);
extern uint16 w_F9F6;

/* Enable the CC13 capture interrupt after clearing the crank/cam sync flag. */
void f_74914(void) /* 0110C6: 0x74914 */
{
    b_FD2A_7 = 0;
    _bfld(CCM3_FF58, 0x00F0, 0x00B0);
    CC13IC_FF92 = 0x006E;
}

void f_7544C(void) /* 0110C6: 0x7544C */
{
    b_FD9E_12 = 1;
    if (!b_FD32_8)
        _bfld(SSCTIC_FF72, 0x0080, 0x0080);
}

void f_75B9C(void) /* 0110C6: 0x75B9C */
{
    _bfld(CC29IC_F184, 0x00FF, 0x0000);
    _bfld(CCM7_FF28, 0x00F0, 0x0000);
}

void f_75898(void) /* 0110C6: 0x75898 */
{
    CC19IC_F166 = 0;
    _bfld(CCM4_FF22, 0xF000, 0x0000);
    P8_FFD4_3 = 0;
}

void f_751D0(void) /* 0110C6: 0x751D0 */
{
    T2CON_FF40 = 0;
    _bfld(T2IC_FF60, 0x00FF, 0x0000);
}

void f_751C2(void) /* 0110C6: 0x751C2 */
{
    T2_FE40 = 0;
    _bfld(T2IC_FF60, 0x00FF, 0x0000);
    T2CON_FF40 = 0x00C9;
}

void f_1A390(void) /* 0110C6: 0x1A390 */
{
    f_1C168();
    f_74984();
    b_FD2A_7 = 0;
}

void f_1D262(void) /* 0110C6: 0x1D262 */
{
    w_F9F6 = 0x001E;
    f_1D242();
}

void f_2B312(void) /* 0110C6: 0x2B312 */
{
    f_2A41C();
    f_2B690();
    f_2AB60();
}

void f_3E43C(void) /* 0110C6: 0x3E43C */
{
    f_2F916();
    f_27EA2();
    f_7099E();
}

extern void f_22A7C(void);
extern void f_1C548(void);
extern void f_1D242(void);
extern bit b_FD00_3;
extern bit b_FDA8_1, b_FDA6_1, b_FD78_8, b_FD42_13;
extern const uint8 c_48285;
extern uint16 w_F99A;
extern void f_74C6E(void);
extern void f_7015A(void);
extern void f_22E08(void);
extern const uint16 c_4873E;
extern uint16 w_F994;
extern uint16 w_E7E4, w_F9EE;
extern void f_1A0EE(void);
extern void f_234F6(void);
extern bit b_FD1E_5;
extern bit b_FD3C_0, b_FD3C_1, b_FDA2_15, b_FD76_8;
extern bit P6_FFCC_7;
extern uint8 v_C342;
extern void f_3FE16(const uint8 *p);
extern const uint8 c_4FAD8[];
extern const uint8 c_4FCDC[];
extern uint8 v_E527;
extern uint8 v_C45D;
extern void f_75658(void);
extern void f_75150(void);
extern void f_1BA42(void);
extern void f_1BB6C(void);
extern void f_38116(void);

#if SW_GEN >= 0x0110AB
void f_1D270(void) /* 0110C6: 0x1D270 */ { f_22A7C(); f_1C548(); b_FD00_3 = 1; f_1D242(); }
#else
extern uint16 w25_E44E;
extern bit b25_FD00_4, b25_FD0E_4, b25_FD18_0;
void f_1D270(void) /* 0110C6: 0x1D270 */ { w25_E44E = 0; b25_FD00_4 = 0; b25_FD0E_4 = 0; b25_FD18_0 = 1; f_1D242(); }
#endif
void f_11124(void) /* 0110C6: 0x11124 */
{
    b_FDA8_1 = 0;
    if (!b_FD78_8)
        b_FDA6_1 = 0;
    w_F99A = c_48285;
    b_FD42_13 = 0;
}
void f_74736(void) /* 0110C6: 0x74736 */ { f_74C6E(); f_7015A(); w_F994 = c_4873E; f_22E08(); }
void f_74456(void) /* 0110C6: 0x74456 */ {
#if SW_GEN >= 0x0110C6
    w_E7E4++;
#endif
    f_1A0EE(); f_234F6(); w_F9EE = 0; b_FD1E_5 = 0; }
void f_1F324(void) /* 0110C6: 0x1F324 */
{
    if (!b_FD3C_1 && !b_FD3C_0) {
        b_FDA2_15 = 0;
        if (!b_FD76_8)
            P6_FFCC_7 = 1;
        v_C342 = 0;
    }
}
void f_135B2(void) /* 0110C6: 0x135B2 */ { f_3FE16(c_4FAD8); v_E527 = 0x10; }
void f_135C4(void) /* 0110C6: 0x135C4 */ { f_3FE16(c_4FCDC); v_E527 = 0x20; }

extern uint8 v_C34D;
extern const uint8 c_5037F[];

/* Apply the table entry for the current slot and advance the slot index
 * (counterpart of MS43 cal_blk_chk_next_slot). */
void f_135D6(void) /* 0110C6: 0x135D6 */
{
    f_3FE16((const uint8 *)(0xB8D4 + (uint16)v_C34D * 0x56));
    v_E527 = v_C34D = c_5037F[v_C34D];
}
void f_1F4A4(void) /* 0110C6: 0x1F4A4 */ { f_75658(); f_75150(); }
void f_751B8(void) /* 0110C6: 0x751B8 */ { f_1BA42(); f_1BB6C(); }
void f_380B4(void) /* 0110C6: 0x380B4 */ { f_38116(); }
void f_380BA(void) /* 0110C6: 0x380BA */ { f_38116(); }
void f_7472C(void) /* 0110C6: 0x7472C */ { f_1A0EE(); }

/* Step *p toward tgt by up or down, stopping at tgt. Counterpart of MS43
 * u8_ramp_toward_sat. */
void f_361F2(uint8 *p, uint8 tgt, uint8 up, uint8 dn) /* 0110C6: 0x361F2 */
{
    if (tgt != *p) {
        if (tgt > *p) {
            if ((*p = add_u8_sat(*p, up)) < tgt)
                return;
        } else {
            if ((*p = sub_u8_sat(*p, dn)) > tgt)
                return;
            *p = tgt;
            return;
        }
        *p = tgt;
    }
}
extern volatile uint16 T3IC_FF62, T3CON_FF42, CC6IC_FF84, CC7IC_FF86, CC8IC_FF88;
extern volatile uint16 CC9IC_FF8A, CC10IC_FF8C, CC11IC_FF8E, CCM1_FF54, CCM2_FF56;
extern volatile uint16 CC6_FE8C, CC7_FE8E, CC8_FE90, CC9_FE92, CC10_FE94, CC11_FE96;
extern volatile uint16 e_F178, CCM7_FF28;
extern uint8 v_E53A;                    /* 0110C6: 0xE53A */
extern uint8 v_E53B;                    /* 0110C6: 0xE53B */
extern bit b_FD2A_15;

/* Initialise timer T3 and the CAPCOM channels used by the ignition/injection outputs
 * (counterpart of MS43 hw_t3_timer_init). */
void f_74E78(void) /* 0110C6: 0x74E78 */
{
    _bfld(T3IC_FF62, 0x00FF, 0x0000);
    _bfld(T3CON_FF42, 0x00FF, 0x0000);
    _bfld(T3IC_FF62, 0x00FF, 0x006B);
    v_E53A = 0;
    v_E53B = 0;
    b_FD2A_15 = 0;
    _bfld(CC6IC_FF84, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0x0F00, 0x0000);
    CC6_FE8C = 0x0FFF;
    _bfld(CC6IC_FF84, 0x00FF, 0x0064);
    _bfld(CC10IC_FF8C, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x0F00, 0x0000);
    CC10_FE94 = 0x0FFF;
    _bfld(CC10IC_FF8C, 0x00FF, 0x0065);
    _bfld(CC8IC_FF88, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x000F, 0x0000);
    CC8_FE90 = 0x0FFF;
    _bfld(CC8IC_FF88, 0x00FF, 0x0066);
    _bfld(CC11IC_FF8E, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0xF000, 0x0000);
    CC11_FE96 = 0x0FFF;
    _bfld(CC11IC_FF8E, 0x00FF, 0x0067);
    _bfld(CC7IC_FF86, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0xF000, 0x0000);
    CC7_FE8E = 0x0FFF;
    _bfld(CC7IC_FF86, 0x00FF, 0x0062);
    _bfld(CC9IC_FF8A, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x00F0, 0x0000);
    CC9_FE92 = 0x0FFF;
    _bfld(CC9IC_FF8A, 0x00FF, 0x0063);
    _bfld(e_F178, 0x00FF, 0x0000);
    _bfld(CCM7_FF28, 0x000F, 0x0000);
    _bfld(e_F178, 0x00FF, 0x0059);
}

extern void f_74C6E(void);              /* 0110C6: 0x74C6E */
extern void f_22E08(void);              /* 0110C6: 0x22E08 */
extern void f_7015A(void);              /* 0110C6: 0x7015A */
extern void f_75B9C(void);              /* 0110C6: 0x75B9C */
extern void f_28BD2(void);              /* 0110C6: 0x28BD2 */
extern uint16 w_F9DE, w_F9E0, w_F9EE, w_F9CE, w_F9D0;
extern const uint16 c_4875C;
extern bit b_FD1C_15, b_FD1E_8, b_FD1E_9, b_FD1E_10;

/* Initialize timer words and clear the related flags. */
void f_744D0(void) /* 0110C6: 0x744D0 */
{
    f_74C6E();
    f_22E08();
    f_7015A();
    w_F9DE = c_4875C;
    w_F9E0 = 0;
    w_F9EE = c_4875C + 2;
    w_F9CE = 0;
    f_75B9C();
    b_FD1C_15 = 0;
#if SW_GEN >= 0x0110AB
    w_F9CE = 0;
    w_F9D0 = 0;
    f_75B9C();
    b_FD1E_8 = 0;
    b_FD1E_9 = 0;
    b_FD1E_10 = 0;
#endif
    f_28BD2();
}

extern const uint16 c_4873E;

/* Initialize timer words from calibration. */
void f_74412(void) /* 0110C6: 0x74412 */
{
    f_74C6E();
    f_7015A();
    w_F994 = c_4873E;
    w_F9DE = c_4875C;
    w_F9E0 = 0;
    w_F9EE = c_4875C + 2;
    w_F9CE = 0;
    f_75B9C();
    b_FD1C_15 = 0;
#if SW_GEN >= 0x0110AB
    w_F9CE = 0;
    w_F9D0 = 0;
    f_75B9C();
    b_FD1E_8 = 0;
    b_FD1E_9 = 0;
    b_FD1E_10 = 0;
#endif
}

extern bit b_FDA8_13;

/* Reload the timer word when the fault status bit is set and the word is zero. */
void f_74292(void) /* 0110C6: 0x74292 */
{
    f_74C6E();
    w_F9DE = c_4875C;
    w_F9E0 = 0;
    if (b_FDA8_13 && w_F994 == 0)
        w_F994 = c_4873E;
    f_28BD2();
    w_F9CE = 0;
    f_75B9C();
    b_FD1C_15 = 0;
#if SW_GEN >= 0x0110AB
    w_F9CE = 0;
    w_F9D0 = 0;
    f_75B9C();
    b_FD1E_8 = 0;
    b_FD1E_9 = 0;
    b_FD1E_10 = 0;
#endif
}

extern volatile uint8 CC0IC_FF78, CC1IC_FF7A, CC2IC_FF7C, CC3IC_FF7E, CC4IC_FF80, CC5IC_FF82;
extern volatile uint16 CC0ICW_FF78, CC1ICW_FF7A, CC2ICW_FF7C, CC3ICW_FF7E, CC4ICW_FF80, CC5ICW_FF82;
extern volatile uint16 CCM0_FF52, CCM1_FF54, T1_FE52;
extern volatile uint16 CC0_FE80, CC1_FE82, CC2_FE84, CC3_FE86, CC4_FE88, CC5_FE8A;
extern volatile bit P2_FFC0_0, P2_FFC0_1, P2_FFC0_2, P2_FFC0_3, P2_FFC0_4, P2_FFC0_5;

/* Arm one CAPCOM channel: interrupt off, mode off, pin output high; then set the
 * compare value and the mode, and back out when the compare time has passed
 * (counterpart of MS43 hw_ign_capcom_ch_arm). */
#define CC_ARM(ic, icw, icv, ccm, m, on, b, cc) \
        ic = 0; _bfld(ccm, m, 0); P2_FFC0_##b = 1; \
        icw = icv; P2_FFC0_##b = 0; cc = T1_FE52 + t; _bfld(ccm, m, on); \
        if (t < 0x8000 && (uint16)(T1_FE52 - cc) <= 0x7FFF) { _bfld(ccm, m, 0); P2_FFC0_##b = 1; }

void f_74CA6(uint8 ch, uint16 t) /* 0110C6: 0x74CA6 */
{
    switch (ch) {
    case 0: CC_ARM(CC0IC_FF78, CC0ICW_FF78, 0x5C, CCM0_FF52, 0x000F, 0x000D, 0, CC0_FE80) break;
    case 1: CC_ARM(CC4IC_FF80, CC4ICW_FF80, 0x5D, CCM1_FF54, 0x000F, 0x000D, 4, CC4_FE88) break;
    case 2: CC_ARM(CC2IC_FF7C, CC2ICW_FF7C, 0x5E, CCM0_FF52, 0x0F00, 0x0D00, 2, CC2_FE84) break;
    case 3: CC_ARM(CC5IC_FF82, CC5ICW_FF82, 0x5F, CCM1_FF54, 0x00F0, 0x00D0, 5, CC5_FE8A) break;
    case 4: CC_ARM(CC1IC_FF7A, CC1ICW_FF7A, 0x60, CCM0_FF52, 0x00F0, 0x00D0, 1, CC1_FE82) break;
    case 5: CC_ARM(CC3IC_FF7E, CC3ICW_FF7E, 0x61, CCM0_FF52, 0xF000, 0xD000, 3, CC3_FE86) break;
    }
}

extern volatile uint16 CC6_FE8C, CC7_FE8E, CC8_FE90, CC9_FE92, CC10_FE94, CC11_FE96;
extern volatile bit P2_FFC0_6, P2_FFC0_7, P2_FFC0_8, P2_FFC0_9, P2_FFC0_10, P2_FFC0_11;

#define CC_INJ_ARM(ic, icv, ccm, m, on, b, cc) \
        _bfld(ic, 0x00FF, 0x0000); _bfld(ccm, m, 0); P2_FFC0_##b = 1; \
        _bfld(ic, 0x00FF, icv); P2_FFC0_##b = 0; cc = T1_FE52 + t; _bfld(ccm, m, on); \
        if (t < 0x8000 && (uint16)(T1_FE52 - cc) <= 0x7FFF) { _bfld(ccm, m, 0); P2_FFC0_##b = 1; }

void f_74F7E(uint8 ch, uint16 t) /* 0110C6: 0x74F7E */
{
    switch (ch) {
    case 0: CC_INJ_ARM(CC6IC_FF84,  0x0064, CCM1_FF54, 0x0F00, 0x0D00, 6,  CC6_FE8C)  return;
    case 1: CC_INJ_ARM(CC10IC_FF8C, 0x0065, CCM2_FF56, 0x0F00, 0x0D00, 10, CC10_FE94) return;
    case 2: CC_INJ_ARM(CC8IC_FF88,  0x0066, CCM2_FF56, 0x000F, 0x000D, 8,  CC8_FE90)  return;
    case 3: CC_INJ_ARM(CC11IC_FF8E, 0x0067, CCM2_FF56, 0xF000, 0xD000, 11, CC11_FE96) return;
    case 4: CC_INJ_ARM(CC7IC_FF86,  0x0062, CCM1_FF54, 0xF000, 0xD000, 7,  CC7_FE8E)  return;
    case 5: CC_INJ_ARM(CC9IC_FF8A,  0x0063, CCM2_FF56, 0x00F0, 0x00D0, 9,  CC9_FE92)  break;
    }
}

#define CC_INJ_DISARM(ic, ccm, m, b) \
        _bfld(ic, 0x00FF, 0x0000); _bfld(ccm, m, 0); P2_FFC0_##b = 1;

void f_750F6(uint8 ch) /* 0110C6: 0x750F6 */
{
    switch (ch) {
    case 0: CC_INJ_DISARM(CC6IC_FF84,  CCM1_FF54, 0x0F00, 6)  return;
    case 1: CC_INJ_DISARM(CC10IC_FF8C, CCM2_FF56, 0x0F00, 10) return;
    case 2: CC_INJ_DISARM(CC8IC_FF88,  CCM2_FF56, 0x000F, 8)  return;
    case 3: CC_INJ_DISARM(CC11IC_FF8E, CCM2_FF56, 0xF000, 11) return;
    case 4: CC_INJ_DISARM(CC7IC_FF86,  CCM1_FF54, 0xF000, 7)  return;
    case 5: CC_INJ_DISARM(CC9IC_FF8A,  CCM2_FF56, 0x00F0, 9)  break;
    }
}

extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y);                   /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */
extern uint8 f_2642C(uint8 a, uint8 b);                     /* 0110C6: 0x2642C */
extern uint16 sub_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x60220 */
extern uint16 add_u16_sat(uint16 a, uint16 b);              /* 0110C6: 0x601AE */
extern const uint8 c_48F5B[], c_48F60[], c_48F42[];
extern const uint8 c_4ED66[], c_4ED26[];
extern const uint8 c_48236;
extern const uint16 c_48820, c_48822, c_48824, c_4882A;
extern uint8 v_C42E, v_FA29, v_FA45, v_C445, v_CE42, v_CE41, v_C451;
extern uint16 w_FA66, w_E07A, w_FA6A, w_FA6C;
extern volatile uint16 w_FA7C;
extern volatile uint16 w_FA68;
extern bit b_FD40_5, b_FD06_12, b_FD46_3, b_FD44_4, b_FD44_5, b_FD46_5, b_FD44_12, b_FD44_13;

#if SW_GEN < 0x0110AB
extern bit b_FD3C_5;
extern uint16 w_C2B2, w_C2AC;
extern const uint8 c_4836B;
#endif

/* Ignition timing correction factors and their ramp timers. */
void f_27EA2(void) /* 0110C6: 0x27EA2 */
{
    f_60882((uint16)c_48F5B, v_C42E);
    f_608CA((uint16)c_48F60, v_FA29);
    v_CE41 = f_2642C(f_60A0C((uint16)c_4ED66), v_CE42);
    f_608CA((uint16)c_48F42, v_FA45);
    v_C451 = f_2642C(f_60A0C((uint16)c_4ED26), v_C445);
    if (b_FD40_5) {
        if (b_FD06_12) {
            b_FD3A_6 = 0;
            b_FD4A_6 = 0;
            w_F996 = 0;
        }
        if (!b_FD3A_6) {
            w_FA66 = sub_u16_sat(w_FA66, c_48820);
            w_E07A = sub_u16_sat(w_E07A, c_48820);
        }
    }
#if SW_GEN >= 0x0110C6
    if (b_FD46_3) {
        if (!b_FD44_4 || !b_FD44_5)
            w_FA68 = sub_u16_sat(w_FA68, c_48822);
        else {
            w_FA68 = add_u16_sat(w_FA68, c_48824);
            if (w_FA68 >= w_FA6A)
                w_FA68 = w_FA6A;
        }
        if (b_FD46_5) {
            w_FA6C = sub_u16_sat(w_FA6C, c_48822);
            if (*((uint8 *)&w_FA6C + 1) < c_48236)
                w_FA6C = (uint16)c_48236 << 8;
        }
    }
#else
    if (b_FD46_3 && !b_FD44_5)
        w_FA68 = sub_u16_sat(w_FA68, c_48822);
#endif
    if (b_FD44_12 && !b_FD44_13) {
        w_FA7C += c_4882A;
        if (w_FA7C > 0x8000) {
            w_FA7C = 0x8000;
            b_FD44_12 = 0;
        }
    }
#if SW_GEN < 0x0110AB
    if (b_FD3C_5 && w_C2B2 > 0) {
        w_C2AC += c_4836B;
        if (c_4836B > w_C2AC) {
            w_C2AC = 0xFFFF;
            w_C2B2 = 0;
            return;
        }
        w_C2B2--;
    }
#endif
}

extern void f_28BD2(void);
extern void f_75B9C(void);              /* 0110C6: 0x75B9C */
extern void f_74C6E(void);              /* 0110C6: 0x74C6E */
extern bit b_FD1E_0, b_FD1C_15, b_FD04_4, b_FDA8_13;
extern uint16 w_F9CE, w_F9DE, w_F9E0, w_F994;
extern const uint16 c_4875C, c_4873E;

void f_742D6(void) /* 0110C6: 0x742D6 */
{
    f_28BD2();
    b_FD1E_0 = 0;
    w_F9CE = 0;
    f_75B9C();
    b_FD1C_15 = 0;
    if (b_FD04_4) {
        f_74C6E();
        w_F9DE = c_4875C;
        w_F9E0 = 0;
        if (b_FDA8_13 && w_F994 == 0)
            w_F994 = c_4873E;
    } else
        w_F9DE = 1;
}

void f_74486(void) /* 0110C6: 0x74486 */
{
    f_22E08();
    f_7015A();
    w_F994 = c_4873E;
    f_1A0EE();
    w_F9EE = c_4875C + 2;
}

extern volatile bit PSW_FF10_11;
extern volatile uint16 CCM5_FF24, CC12IC_FF90;
extern volatile uint16 T1IC_FF9E;
extern volatile uint16 PWMCON0_FF30, PWMCON1_FF32;
extern volatile uint16 w_F162, w_F168;
extern volatile uint16 e_F16A, e_F176, e_F17C, e_F162, e_F168;
extern bit e_F16E_6, e_F164_6;
extern bit CC12IC_FF90_6;
extern bit P8_FFD4_7, P8_FFD4_2, P2_FFC0_12;
extern bit P7_FFD0_0, P7_FFD0_1, P7_FFD0_2, P7_FFD0_3;
extern bit PWMCON1_FF32_0, PWMCON1_FF32_1, PWMCON0_FF30_0, PWMCON0_FF30_1;
extern bit b_FD2E_12, b_FD2E_13, b_FD9E_15;
extern void f_7587A(void); /* 0110C6: 0x7587A */
extern void f_748EA(void); /* 0110C6: 0x748EA */
extern void f_74F00(void); /* 0110C6: 0x74F00 */
extern void f_74BF8(void); /* 0110C6: 0x74BF8 */
extern void f_74A66(void); /* 0110C6: 0x74A66 */
extern void f_7474C(void); /* 0110C6: 0x7474C */
extern void f_7521A(void); /* 0110C6: 0x7521A */

/* Shut down the output channels and their interrupts, then wait for a
 * short timer interval before restoring the outputs. */
void f_75BFC(void) /* 0110C6: 0x75BFC */
{
    uint16 t;
    PSW_FF10_11 = 0;
    f_7587A();
    f_748EA();
    _bfld(CCM5_FF24, 0xF000, 0x0000);
    e_F16E_6 = 0;
    P8_FFD4_7 = 1;
    _bfld(CCM4_FF22, 0x0F00, 0x0000);
    e_F164_6 = 0;
    P8_FFD4_2 = 1;
    _bfld(CCM3_FF58, 0x000F, 0x0000);
    CC12IC_FF90_6 = 0;
    P2_FFC0_12 = 1;
    PWMCON0_FF30 &= 0xEEEE;
    PWMCON1_FF32 &= 0xEFEE;
    P7_FFD0_0 = 1;
    PWMCON0_FF30 &= 0xDDDD;
    PWMCON1_FF32 &= 0xDFDD;
    P7_FFD0_1 = 1;
    PWMCON0_FF30 &= 0xBBBB;
    PWMCON1_FF32 &= 0xBFBB;
    P7_FFD0_2 = 1;
    PWMCON0_FF30 &= 0x7777;
    PWMCON1_FF32 &= 0x7F77;
    P7_FFD0_3 = 0;
    f_75898();
    f_75B9C();
    f_74F00();
    f_74BF8();
    _bfld(e_F16A, 0x00FF, 0x0000);
    _bfld(e_F176, 0x00FF, 0x0000);
    f_74A66();
    _bfld(T1IC_FF9E, 0x00FF, 0x0000);
    _bfld(e_F17C, 0x00FF, 0x0000);
    f_751D0();
#if SW_GEN >= 0x0110AB
    if (w_F162 != 0) {
        _bfld(CCM4_FF22, 0x00F0, 0x0000);
        _bfld(e_F162, 0x00FF, 0x0000);
        P7_FFD0_0 = 0;
        PWMCON1_FF32_0 = 1;
        PWMCON0_FF30_0 = 1;
        b_FD2E_12 = 1;
    }
    if (w_F168 != 0) {
        _bfld(CCM5_FF24, 0x000F, 0x0000);
        _bfld(e_F168, 0x00FF, 0x0000);
        P7_FFD0_1 = 0;
        PWMCON1_FF32_1 = 1;
        PWMCON0_FF30_1 = 1;
        b_FD2E_13 = 1;
    }
#endif
    PSW_FF10_11 = 1;
    f_7474C();
    t = T1_FE52;
    while (b_FD9E_15 && (uint16)(T1_FE52 - t) < 0x00FA)
        ;
    PSW_FF10_11 = 0;
    f_7521A();
}

/* Disable the SSC receive, CAPCOM 6 and ADC interrupts and the ADC. */
extern volatile uint16 SSCRIC_F174, SSCRIC_FF74, CCM6_FF26, ADCIC_FF98, ADCON_FFA0;
extern bit b_FD2A_10;
void f_74A66(void) /* 0110C6: 0x74A66 */
{
    _bfld(SSCRIC_F174, 0x00FF, 0x0000);
    _bfld(CCM6_FF26, 0x0F00, 0x0000);
    _bfld(ADCIC_FF98, 0x00FF, 0x0000);
    _bfld(ADCON_FFA0, 0xFF00, 0x0000);
    _bfld(ADCON_FFA0, 0x00FF, 0x0000);
    _bfld(ADCON_FFA0, 0xFF00, 0x0000);
    _bfld(ADCON_FFA0, 0x00FF, 0x0000);
    b_FD2A_10 = 0;
}

/* Initialise timers T1 and T7 and the CAPCOM 2 interrupt. */
extern volatile uint16 T01CON_FF50, T78CON_FF20, T1_FE52, T1IC_FF9E;
extern volatile uint16 CC2ICW_F17C;
void f_749EA(void) /* 0110C6: 0x749EA */
{
    _bfld(T01CON_FF50, 0x4F00, 0x0000);
    _bfld(T78CON_FF20, 0x4F00, 0x0000);
    T1_FE52 = 0;
    e_F052 = 0;
    _bfld(T1IC_FF9E, 0x00FF, 0x0074);
    _bfld(CC2ICW_F17C, 0x00FF, 0x0075);
    _bfld(T01CON_FF50, 0x4F00, 0x4300);
    _bfld(T78CON_FF20, 0x4F00, 0x4300);
}

/* Initialise the SSC interface. */
extern volatile uint16 S0BG_F0B4, SSCCON_FFB2, SSCEIC_FF76, SSCTIC_FF72;
extern uint16 w_FCC0;
extern uint8 v_E5B0;
void f_751DA(void) /* 0110C6: 0x751DA */
{
    S0BG_F0B4 = 0;
    SSCCON_FFB2 = 0x1F00;
    _bfld(SSCRIC_FF74, 0x00FF, 0x0069);
    _bfld(SSCEIC_FF76, 0x00FF, 0x0068);
    _bfld(SSCTIC_FF72, 0x00FF, 0x006A);
    w_FCC0 = 0x8796;
    v_E5B0 = 0x96;
}

/* Arm the CAPCOM 6 compare output. */
extern uint8 v_E5A8;
extern bit b_FD34_1;
extern volatile uint16 e_F052, CC6IC_F184;
extern volatile uint16 e_FE7A;
void f_75B7A(void) /* 0110C6: 0x75B7A */
{
    b_FD34_1 = 1;
    v_E5A8 = 0x60;
    _bfld(CCM7_FF28, 0x00F0, 0x00E0);
    e_FE7A = e_F052 + 0x1F;
    CC6IC_F184 = 0x0077;
}

/* Reset the scheduler tick state. */
extern bit b_FD26_2;
extern uint16 w_FDB6, w_FDB4, w_FB52, w_FDB8, w_FB54;
#if SW_GEN >= 0x0110C6
extern uint16 w_FC80;
#elif SW_GEN >= 0x0110AB
extern uint16 w_FC76;
#else
extern uint16 w_FB5C;
#endif
extern volatile uint16 w_FDA6;
void f_75558(void) /* 0110C6: 0x75558 */
{
    b_FD26_2 = 0;
    w_FDB6 = 0;
    w_FDB4 = 0;
#if SW_GEN >= 0x0110C6
    w_FC80 = w_FDA6;
#elif SW_GEN >= 0x0110AB
    w_FC76 = w_FDA6;
#else
    w_FB5C = w_FDA6;
#endif
    w_FB52 = w_FDA6;
    w_FDB8 = 0;
    w_FB54 = 0;
}

extern bit b_FD28_9, b_FD28_5, b_FD28_10, b_FD28_11, b_FD28_8, b_FD28_3, b_FD2A_3, b_FD28_12;
extern bit b_FD28_7, b_FD28_1, b_FD28_14, b_FD2A_2, b_FD2A_1, b_FD1E_14, b_FD28_4, b_FD14_11;
extern bit b_FD84_2, b_FD1E_15;
extern uint8 v_E534, v_E1C2, v_E530, v_E52B, v_E52A, v_E52D, v_C63F;
extern const uint8 c_48201, c_48185, c_481ED;
extern const sint8 c_48848;
extern volatile uint16 SRCP7_FCFC, DSTP7_FCFE, PECC7_FECE, CC24_FE70, CCM6_FF26, e_F170;
extern volatile uint16 T5CON_FF46, T5_FE46, T5IC_FF66, T6CON_FF48, T6IC_FF68, CC14IC_FF94;
extern volatile uint16 T01CON_FF50, T0_FE50, T78CON_FF20, T7_F050;
extern volatile bit T78CON_FF20_6;

/* Initialise crank/cam state and the capture/compare and timer hardware
 * (counterpart of MS43 adc_pec7_scan_init). */
void f_74802(void) /* 0110C6: 0x74802 */
{
    b_FD28_9 = 0;
    b_FD28_5 = 0;
    b_FD28_10 = 0;
    b_FD28_11 = 0;
    b_FD28_8 = 0;
    b_FD28_3 = 0;
    b_FD2A_3 = 0;
    v_E534 = 0;
    b_FD28_12 = 0;
    b_FD28_7 = 0;
    b_FD28_1 = 0;
    b_FD28_14 = 0;
    b_FD2A_2 = 0;
    b_FD2A_1 = 1;
    b_FD1E_14 = 0;
    b_FD28_4 = 0;
    b_FD14_11 = 0;
    if (v_E1C2 < (c_48201 >> 1) + 1)
        v_E1C2 = (c_48201 >> 1) + 1;
    v_E530 = c_48185 - 1;
    v_E52B = (sint16)c_48848 / (sint16)16 + 0x2A;
    v_E52A = (sint16)c_48848 / (sint16)16 + 0x66;
    v_E52D = 0;
    _trap(0x60);
    SRCP7_FCFC = 0xFE9E;
#if SW_GEN >= 0x0110C6
    DSTP7_FCFE = 0xFB88;
#elif SW_GEN >= 0x0110AB
    DSTP7_FCFE = 0xFB7E;
#else
    DSTP7_FCFE = 0xFA96;
#endif
    PECC7_FECE = 0x0212;
    if (b_FD84_2 || v_C63F < c_481ED) {
        _bfld(CCM3_FF58, 0xF000, 0xA000);
        CC24_FE70 = 0x1001;
        _bfld(CCM6_FF26, 0x000F, 0x0005);
        _bfld(e_F170, 0x00FF, 0x0072);
    }
    T5CON_FF46 = 0xA002;
    T5_FE46 = 0;
    _bfld(T5IC_FF66, 0x00FF, 0x0076);
    T6CON_FF48 = 0x0084;
    _bfld(T6IC_FF68, 0x00FF, 0x0071);
    _bfld(CCM3_FF58, 0x0F00, 0x0B00);
    _bfld(CC14IC_FF94, 0x00FF, 0x006C);
    _bfld(T01CON_FF50, 0x004F, 0x000A);
    T0_FE50 = 0x1000;
    _bfld(T78CON_FF20, 0x004F, 0x000A);
    T7_F050 = 0x1000;
    T78CON_FF20_6 = 1;
    b_FD1E_15 = 0;
}

extern volatile uint16 SSCTIC_F172, CC11IC_F18E;
extern uint16 w_FC4A, w_FC4C, w_FC4E, w_FC50, w_FC52, w_FC54, w_FC3C, w_FC3E, w_FB4C, w_FB4E;

/* Disable the six ignition/injection CAPCOM channels and clear their outputs. */
void f_74BF8(void) /* 0110C6: 0x74BF8 */
{
    _bfld(CC0ICW_FF78, 0x00FF, 0x0000);
    _bfld(CCM0_FF52, 0x000F, 0x0000);
    P2_FFC0_0 = 1;
#if SW_GEN >= 0x0110AB
    w_FC4A = 0;
#endif
    _bfld(CC4ICW_FF80, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0x000F, 0x0000);
    P2_FFC0_4 = 1;
#if SW_GEN >= 0x0110AB
    w_FC4C = 0;
#endif
    _bfld(CC2ICW_FF7C, 0x00FF, 0x0000);
    _bfld(CCM0_FF52, 0x0F00, 0x0000);
    P2_FFC0_2 = 1;
#if SW_GEN >= 0x0110AB
    w_FC4E = 0;
#endif
    _bfld(CC5ICW_FF82, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0x00F0, 0x0000);
    P2_FFC0_5 = 1;
#if SW_GEN >= 0x0110AB
    w_FC50 = 0;
#endif
    _bfld(CC1ICW_FF7A, 0x00FF, 0x0000);
    _bfld(CCM0_FF52, 0x00F0, 0x0000);
    P2_FFC0_1 = 1;
#if SW_GEN >= 0x0110AB
    w_FC52 = 0;
#endif
    _bfld(CC3ICW_FF7E, 0x00FF, 0x0000);
    _bfld(CCM0_FF52, 0xF000, 0x0000);
    P2_FFC0_3 = 1;
#if SW_GEN >= 0x0110AB
    w_FC54 = 0;
#endif
    _bfld(SSCTIC_F172, 0x00FF, 0x0000);
    _bfld(CCM6_FF26, 0x00F0, 0x0000);
    _bfld(CC11IC_F18E, 0x00FF, 0x0000);
    w_FC3C = 0;
    w_FC3E = 0;
    w_FB4C = 0;
    w_FB4E = 0;
}

extern volatile uint16 CC0ICW_F178, CCM7_FF28, CC6IC_FF84, CC10IC_FF8C, CC8IC_FF88;
extern volatile uint16 CC7IC_FF86, CC9IC_FF8A, T3IC_FF62, T3CON_FF42;
extern volatile bit P2_FFC0_6, P2_FFC0_7, P2_FFC0_8, P2_FFC0_9, P2_FFC0_10, P2_FFC0_11, P3_FFC4_3;
extern bit b_FD2E_0, b_FD2E_1, b_FD2E_2, b_FD2E_3, b_FD2E_4, b_FD2E_5, b_FD2E_6, b_FD2E_7;
extern bit b_FD2E_8, b_FD2E_9, b_FD2E_10, b_FD2E_11, b_FDA0_3;
extern bit b_FD2C_7, b_FD2C_8, b_FD2C_9, b_FD2C_10, b_FD2C_11, b_FD2C_12, b_FD2C_13, b_FD2C_14, b_FD2C_15;

/* Disable the timer T3 and CAPCOM channels 6 to 11 and clear their state bits. */
void f_74F00(void) /* 0110C6: 0x74F00 */
{
    _bfld(CC0ICW_F178, 0x00FF, 0x0000);
    _bfld(CCM7_FF28, 0x000F, 0x0000);
    _bfld(CC6IC_FF84, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0x0F00, 0x0000);
    P2_FFC0_6 = 1;
    _bfld(CC10IC_FF8C, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x0F00, 0x0000);
    P2_FFC0_10 = 1;
    _bfld(CC8IC_FF88, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x000F, 0x0000);
    P2_FFC0_8 = 1;
    _bfld(CC11IC_FF8E, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0xF000, 0x0000);
    P2_FFC0_11 = 1;
    _bfld(CC7IC_FF86, 0x00FF, 0x0000);
    _bfld(CCM1_FF54, 0xF000, 0x0000);
    P2_FFC0_7 = 1;
    _bfld(CC9IC_FF8A, 0x00FF, 0x0000);
    _bfld(CCM2_FF56, 0x00F0, 0x0000);
    P2_FFC0_9 = 1;
    _bfld(T3IC_FF62, 0x00FF, 0x0000);
    _bfld(T3CON_FF42, 0x00FF, 0x0000);
    b_FD2E_9 = 0;
    b_FD2E_10 = 0;
    b_FD2E_11 = 0;
    b_FDA0_3 = 0;
    P3_FFC4_3 = 0;
    b_FD2E_3 = 0;
    b_FD2C_7 = 0;
    b_FD2C_13 = 0;
    b_FD2E_4 = 0;
    b_FD2C_8 = 0;
    b_FD2C_14 = 0;
    b_FD2E_5 = 0;
    b_FD2C_9 = 0;
    b_FD2C_15 = 0;
    b_FD2E_6 = 0;
    b_FD2C_10 = 0;
    b_FD2E_0 = 0;
    b_FD2E_7 = 0;
    b_FD2C_11 = 0;
    b_FD2E_1 = 0;
    b_FD2E_8 = 0;
    b_FD2C_12 = 0;
    b_FD2E_2 = 0;
}

/* Disable one ignition/injection CAPCOM channel and set its output. */
void f_74E1E(uint8 ch) /* 0110C6: 0x74E1E */
{
    switch (ch) {
    case 0:
        _bfld(CC0ICW_FF78, 0x00FF, 0x0000);
        _bfld(CCM0_FF52, 0x000F, 0x0000);
        P2_FFC0_0 = 1;
        break;
    case 1:
        _bfld(CC4ICW_FF80, 0x00FF, 0x0000);
        _bfld(CCM1_FF54, 0x000F, 0x0000);
        P2_FFC0_4 = 1;
        break;
    case 2:
        _bfld(CC2ICW_FF7C, 0x00FF, 0x0000);
        _bfld(CCM0_FF52, 0x0F00, 0x0000);
        P2_FFC0_2 = 1;
        break;
    case 3:
        _bfld(CC5ICW_FF82, 0x00FF, 0x0000);
        _bfld(CCM1_FF54, 0x00F0, 0x0000);
        P2_FFC0_5 = 1;
        break;
    case 4:
        _bfld(CC1ICW_FF7A, 0x00FF, 0x0000);
        _bfld(CCM0_FF52, 0x00F0, 0x0000);
        P2_FFC0_1 = 1;
        break;
    case 5:
        _bfld(CC3ICW_FF7E, 0x00FF, 0x0000);
        _bfld(CCM0_FF52, 0xF000, 0x0000);
        P2_FFC0_3 = 1;
        break;
    }
}

extern volatile uint16 ONES_FF1E;
extern uint16 w_FA22, w_FB80, w_FB82, w_E27A, w_FBC2, w_FBC8, w_FA20, w_FA1E;
extern uint16 w_FA12[], w_E27C[];
extern uint8 v_C42E, v_C430, v_C42F;
extern bit b_FD2A_6;

/* Initialise the idle timer state and fill two six-word tables with ones. */
void f_75608(void) /* 0110C6: 0x75608 */
{
    uint16 i;

    w_FA22 = 0;
    v_C42E = 0;
    w_FB80 = 0xFFFF;
    w_FB82 = 0xFFFF;
    w_E27A = 0xFFFF;
    b_FD2A_6 = 1;
    w_FBC2 = 0xFFFF;
    w_FBC8 = 0xFFFF;
    for (i = 0; i < 6; i++) {
        w_FA12[i] = ONES_FF1E;
        w_E27C[i] = ONES_FF1E;
    }
    w_FA20 = 0xFFFF;
    w_FA1E = 0xFFFF;
    v_C430 = 0;
    v_C42F = 0;
}

extern uint8 v_E63A, v_E536;
extern volatile uint16 w_F76C;
extern void f_75CD8(void);

/* Pulse the output six times with a short timer delay between pulses. */
void f_74A88(void) /* 0110C6: 0x74A88 */
{
    uint16 i;
    uint16 t;

    v_E63A = 0;
    v_E536 = 12;
    f_75CD8();
    for (i = 0; i < 6; i++) {
        t = w_F76C;
        while ((uint16)(w_F76C - t) < 3)
            ;
        f_75CD8();
    }
    v_E536 = 3;
}

extern uint8 v_C428, v_E638;
extern uint16 w_FD70, w_DFE4;
extern bit b_FD70_6, b_FD70_5;

/* Apply the table entry for the current index and update the status word. */
void f_1356E(void) /* 0110C6: 0x1356E */
{
    f_3FE16((const uint8 *)(0xB8D4 + (uint16)v_C428 * 0x56));
    b_FD70_6 = 1;
    if ((w_FD70 & 0x1F) != 0x1F) {
        b_FD70_5 = 1;
        w_DFE4 = w_FD70;
    }
    w_FD70 &= 0xFFE0;
    v_E638 = v_C428;
}

extern bit e_F164_6, P8_FFD4_2, b_FD16_13;
extern uint8 v_C325;

/* Disable the timer capture interrupt and reset its state. */
void f_16886(void) /* 0110C6: 0x16886 */
{
    _bfld(CCM4_FF22, 0x0F00, 0x0000);
    e_F164_6 = 0;
    P8_FFD4_2 = 1;
    b_FD16_13 = 0;
    v_C325 = 0;
}

extern bit b_FD1E_5, b_FD1E_0, b_FD32_13, b_FD32_14, b_FD1C_15, b_FD26_0;
extern bit b_FD8E_1, b_FD8E_2, b_FD82_6, b_FDA8_13;
extern uint16 w_F900, w_F902, w_F8F8, w_F8FA, w_F9CE, w_CFEC, w_F994;
extern uint32 yl_F900, yl_F8F8;
extern uint8 v_C9FF, v_C9FE, v_CA08, v_C62E, v_CA0B, v_CA0A, v_CA14;
extern const uint8 c_483A6;
extern const uint16 c_4873E;
extern const uint8 c_481A3, c_481E8, c_481A5, c_481EA;
extern const uint8 c_526A8[], c_526B8[];
extern void f_24548(uint8 *o, const uint8 *t, uint8 a, uint8 b);
extern void f_2490E(uint8 *o, const uint8 *t, uint8 a, uint8 b);
extern void f_75B7A(void);

/* Complement the stored pair, report the two fault channels and reload
 * the timer when it has expired. */
void f_7435C(void) /* 0110C6: 0x7435C */
{
    if (b_FD1E_5 || b_FD1E_0) {
        yl_F8F8 = ~yl_F900;
        b_FD32_13 = 0;
        b_FD32_14 = 0;
        w_F9CE = c_483A6;
        b_FD1C_15 = 1;
        v_C9FF = 1;
        if (b_FD26_0) {
            f_24548(&v_C9FE, c_526A8, c_481A3, c_481E8);
            b_FD8E_1 = b_FD82_6;
            if (v_CA08 & 0x20)
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
                w_CFEC &= 0xFFFE;
#else
                w_CFEC &= 0xFFFD;
#endif
        } else
            v_C62E = 0;
        v_CA0B = 1;
        if (b_FD26_0) {
            f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
            b_FD8E_2 = b_FD82_6;
            if (v_CA14 & 0x20)
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
                w_CFEC &= 0xFFFD;
#else
                w_CFEC &= 0xFFFB;
#endif
        } else
            v_C62E = 0;
        f_75B7A();
    }
    if (b_FDA8_13 && w_F994 == 0)
        w_F994 = c_4873E;
}

extern bit b_FD32_8;
extern volatile uint16 T1_FE52;
extern volatile uint16 PICON_F1C4;
extern volatile uint16 P0L_FF00, DP0L_F100, P0H_FF02, DP0H_F102;
extern volatile uint16 P1L_FF04, DP1L_F104, P1H_FF06, DP1H_F106;
extern volatile uint16 P2_FFC0, ODP2_F1C2, DP2_FFC2;
extern volatile uint16 P3_FFC4, ODP3_F1C6, DP3_FFC6;
extern volatile uint16 P4_FFC8, DP4_FFCA;
extern volatile uint16 P6_FFCC, ODP6_F1CE, DP6_FFCE;
extern volatile uint16 P7_FFD0, ODP7_F1D2, DP7_FFD2;
extern volatile uint16 P8_FFD4, ODP8_F1D6, DP8_FFD6;
extern volatile uint16 w_FDA6, w_FDA8;
extern volatile uint16 w_FDAA;
extern volatile far_uint8 fv_10000;
extern void f_75458(void);

/* Configure port directions, open-drain modes, and output latches at startup. */
void f_7474C(void) /* 0110C6: 0x7474C */
{
    uint16 t;
    t = T1_FE52;
    while (b_FD32_8 && (uint16)(T1_FE52 - t) < 0x02EE)
        ;
    PICON_F1C4 = 0x00CF;
    P0L_FF00 = 0x0000;
    DP0L_F100 = 0x0000;
    P0H_FF02 = 0x0000;
    DP0H_F102 = 0x0000;
    P1L_FF04 = 0x0000;
    DP1L_F104 = 0x0000;
    P1H_FF06 = 0x0000;
    DP1H_F106 = 0x0000;
    P2_FFC0 = 0x1FFF;
    ODP2_F1C2 = 0x0000;
    DP2_FFC2 = 0x1FFF;
    P3_FFC4 = 0x2600;
    ODP3_F1C6 = 0x0000;
    DP3_FFC6 = 0x2608;
    P4_FFC8 = 0x0000;
    DP4_FFCA = 0x0040;
    P6_FFCC = 0x00A0;
    ODP6_F1CE = 0x0000;
    DP6_FFCE = 0x00E0;
    P7_FFD0 = 0x0027;
    ODP7_F1D2 = 0x0000;
    DP7_FFD2 = 0x00BF;
    P8_FFD4 = 0x00BF;
    ODP8_F1D6 = 0x0000;
    DP8_FFD6 = 0x00BF;
    w_FDAA = 0x00F8;
    fv_10000 = (uint8)w_FDAA;
    w_FDA6 = 0;
    w_FDA8 = 0;
    f_75458();
}

extern bit b_FD2A_14, b_FD26_0, b_FD5E_10, b_FD12_15, b_FD04_4, b_FD1E_12;
extern bit b_FD12_14, b_FD8C_0, b_FD82_6, b_FD64_9, b_FD64_3, b_FD14_10;
extern bit b_FD5E_6, b_FD02_10, b_FD26_5, b_FD2A_11, b_FD26_3, b_FDA4_12;
extern bit b_FD26_6, b_FDA4_8, b_FD26_8, b_FD26_11, b_FD2A_12, b_FD26_9;
extern bit b_FDA4_13, b_FD26_12, b_FDA4_9, b_FD26_14, b_FD26_15;
extern bit b_FDA8_2, b_FDA6_2, b_FDA8_6, b_FDA6_6, b_FD76_12;
extern bit P8_FFD4_0, P8_FFD4_1, P8_FFD4_4, P8_FFD4_5;
extern uint16 w_F9F0, w_F974, w_E166, w_CFEA, w_CFE8, w_E1AA, w_E1A8;
extern uint16 w_FBDC, w_CF06, w_FB56, w_FB58, w_FB5A, w_FB5E;
#if SW_GEN >= 0x0110AB
extern uint16 w_FB5C, w_FB60;
#define PWM_CH2_OFF w_FB5C
#define PWM_CH3_OFF w_FB60
#else
extern uint16 w_FA6A, w_FA6E;
#define PWM_CH2_OFF w_FA6A
#define PWM_CH3_OFF w_FA6E
#endif
extern uint16 w_FB62, w_FB64, w_FB66, w_FB68;
extern uint16 w_FC98, w_CF32, w_FCBA, w_CF36, w_FC96, w_CF34, w_FCBC, w_CF38;
extern uint8 v_C932, v_C93C, v_CE73, v_C422;
extern uint8 v_E63C, v_E63D, v_E63E, v_E63F, v_E640;
extern const uint8 c_48336, c_52598[];
#if SW_GEN >= 0x0110C6
extern const uint8 c_48407;
#define C_PWM_ADC_THR c_48407
#elif SW_GEN >= 0x0110AD
extern const uint8 c_483DA;
#define C_PWM_ADC_THR c_483DA
#elif SW_GEN >= 0x0110AB
extern const uint8 c_483D9;
#define C_PWM_ADC_THR c_483D9
#else
extern const uint8 c_48407;
#define C_PWM_ADC_THR c_48407
#endif
extern void f_1F64E(void);
extern void f_1A3AA(void);
extern void f_24722(uint8 *o, const uint8 *t);
extern void f_7557C(void);
extern void f_75284(void);
extern void f_769A2(void);

/* Ignition edge handler, 5-channel software PWM (O2 heaters + auxiliary
 * output), and periodic hardware task dispatch. */
void f_758C2(void) /* 0110C6: 0x758C2 */
{
    if (b_FD2A_14) {
        if (b_FD26_0) {
            b_FD26_0 = 0;
            f_1F64E();
            w_F9F0 = 0;
            b_FD5E_10 = 0;
            w_F974 = 0;
            b_FD12_15 = 0;
        }
        f_1A3AA();
    } else if (!b_FD26_0) {
        b_FD26_0 = 1;
        f_1F64E();
#if SW_GEN >= 0x0110AB
        if (b_FD04_4 && c_48336 != 0 && !b_FD1E_12) {
            w_F9F0 = c_48336;
            b_FD5E_10 = 1;
            b_FD1E_12 = 0;
        }
#else
        if (b_FD04_4 && c_48336 != 0) {
            w_F9F0 = c_48336;
            b_FD5E_10 = 1;
        }
#endif
        w_E166 = 0x4000;
        b_FD12_14 = 0;
        f_24722(&v_C932, c_52598);
        b_FD8C_0 = b_FD82_6;
        if (v_C93C & 0x20) {
#if SW_GEN >= 0x0110C6
            w_CFEA &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            w_CFE8 &= 0x7FFF;
#else
            w_CFEA &= 0xFFFD;
#endif
        }
        b_FD64_9 = 0;
#if SW_GEN >= 0x0110C6
        b_FD64_3 = 0;
        w_E1AA = 0;
        w_E1A8 = 0;
        v_CE73 = 0;
        b_FD14_10 = 0;
#endif
#if SW_GEN >= 0x0110AB
        b_FD5E_6 = 0;
#endif
    }

    w_CF06 = w_FBDC;
    if ((v_C422 = (uint8)(w_CF06 >> 2)) > C_PWM_ADC_THR)
        b_FD02_10 = 1;
    else
        b_FD02_10 = 0;

    if (b_FD26_5) {
        b_FD2A_11 = 1;
        b_FD26_5 = 0;
    }
    if (b_FD26_3) {
        if (v_E63C == 0) {
            if (!b_FDA4_12) {
                if (w_FB56 != 0) {
                    b_FDA4_12 = 1;
                    P8_FFD4_4 = 0;
                    b_FD26_5 = 1;
                } else {
                    b_FDA4_12 = 0;
                    P8_FFD4_4 = 1;
                }
                w_FB58 = 100 - w_FB56;
                v_E63C = (uint8)w_FB56;
                v_E63C--;
            } else {
                b_FDA4_12 = 0;
                P8_FFD4_4 = 1;
                w_CF32 = 0x03FF - (w_FC98 & 0x03FF);
                v_E63C = (uint8)w_FB58;
                v_E63C--;
            }
        } else {
            v_E63C--;
        }
    }

    if (b_FD26_6) {
        if (v_E63D == 0) {
            if (!b_FDA4_8) {
                if (w_FB5A != 0) {
                    b_FDA4_8 = 1;
                    P8_FFD4_0 = 0;
                    b_FD26_8 = 1;
                } else {
                    b_FDA4_8 = 0;
                    P8_FFD4_0 = 1;
                }
                PWM_CH2_OFF = 100 - w_FB5A;
                v_E63D = (uint8)w_FB5A;
                v_E63D--;
            } else {
                b_FDA4_8 = 0;
                P8_FFD4_0 = 1;
                w_CF36 = 0x03FF - (w_FCBA & 0x03FF);
                v_E63D = (uint8)PWM_CH2_OFF;
                v_E63D--;
            }
        } else {
            v_E63D--;
        }
    }

    if (b_FD26_11) {
        b_FD2A_12 = 1;
        b_FD26_11 = 0;
    }
    if (b_FD26_9) {
        if (v_E63E == 0) {
            if (!b_FDA4_13) {
                if (w_FB5E != 0) {
                    b_FDA4_13 = 1;
                    P8_FFD4_5 = 0;
                    b_FD26_11 = 1;
                } else {
                    b_FDA4_13 = 0;
                    P8_FFD4_5 = 1;
                }
                PWM_CH3_OFF = 100 - w_FB5E;
                v_E63E = (uint8)w_FB5E;
                v_E63E--;
            } else {
                b_FDA4_13 = 0;
                P8_FFD4_5 = 1;
                w_CF34 = 0x03FF - (w_FC96 & 0x03FF);
                v_E63E = (uint8)PWM_CH3_OFF;
                v_E63E--;
            }
        } else {
            v_E63E--;
        }
    }

    if (b_FD26_12) {
        if (v_E63F == 0) {
            if (!b_FDA4_9) {
                if (w_FB62 != 0) {
                    b_FDA4_9 = 1;
                    P8_FFD4_1 = 0;
                    b_FD26_14 = 1;
                } else {
                    b_FDA4_9 = 0;
                    P8_FFD4_1 = 1;
                }
                w_FB64 = 100 - w_FB62;
                v_E63F = (uint8)w_FB62;
                v_E63F--;
            } else {
                b_FDA4_9 = 0;
                P8_FFD4_1 = 1;
                w_CF38 = 0x03FF - (w_FCBC & 0x03FF);
                v_E63F = (uint8)w_FB64;
                v_E63F--;
            }
        } else {
            v_E63F--;
        }
    }

    if (b_FD26_15) {
        if (v_E640 == 0) {
            if (!b_FDA8_2) {
                if (w_FB66 != 0) {
                    b_FDA8_2 = 1;
#if SW_GEN >= 0x0110AB
                    b_FDA6_2 = 1;
                    b_FDA8_6 = 1;
                    b_FDA6_6 = 1;
#else
                    if (!b_FD76_12)
                        b_FDA6_2 = 1;
                    b_FDA8_6 = 1;
                    if (!b_FD76_12)
                        b_FDA6_6 = 1;
#endif
                } else {
                    b_FDA8_2 = 0;
#if SW_GEN >= 0x0110AB
                    b_FDA6_2 = 0;
                    b_FDA8_6 = 0;
                    b_FDA6_6 = 0;
#else
                    if (!b_FD76_12)
                        b_FDA6_2 = 0;
                    b_FDA8_6 = 0;
                    if (!b_FD76_12)
                        b_FDA6_6 = 0;
#endif
                }
                w_FB68 = 100 - w_FB66;
                v_E640 = (uint8)w_FB66;
                v_E640--;
            } else {
                b_FDA8_2 = 0;
#if SW_GEN >= 0x0110AB
                b_FDA6_2 = 0;
                b_FDA8_6 = 0;
                b_FDA6_6 = 0;
#else
                if (!b_FD76_12)
                    b_FDA6_2 = 0;
                b_FDA8_6 = 0;
                if (!b_FD76_12)
                    b_FDA6_6 = 0;
#endif
                v_E640 = (uint8)w_FB68;
                v_E640--;
            }
        } else {
            v_E640--;
        }
    }

    f_75CD8();
    f_7557C();
    f_75284();
    f_769A2();
    f_75458();
}
#undef C_PWM_ADC_THR
#undef PWM_CH2_OFF
#undef PWM_CH3_OFF

extern volatile uint16 CC28IC_F170, T6IC_FF68, CC14IC_FF94, CC15IC_FF96, T5IC_FF66, CRIC_FF6A;
extern bit T6CON_FF48_6, T5CON_FF46_6, T01CON_FF50_6, T78CON_FF20_6;
extern bit b_FD28_5, b_FD28_9, b_FD2A_4;

void f_748EA(void) /* 0110C6: 0x748EA */
{
    _bfld(CC28IC_F170, 0x00FF, 0x0000);
    _bfld(T6IC_FF68, 0x00FF, 0x0000);
    _bfld(CC14IC_FF94, 0x00FF, 0x0000);
    _bfld(CC15IC_FF96, 0x00FF, 0x0000);
    _bfld(T5IC_FF66, 0x00FF, 0x0000);
    _bfld(CRIC_FF6A, 0x00FF, 0x0000);
    T6CON_FF48_6 = 0;
    T5CON_FF46_6 = 0;
    T01CON_FF50_6 = 0;
    T78CON_FF20_6 = 0;
    b_FD28_5 = 0;
    b_FD28_9 = 1;
    b_FD2A_4 = 0;
}

extern volatile uint16 CC26IC_F18C;
extern bit b_FD32_7;
extern uint16 w_FC6C, w_FC6A, w_CF0E;
extern uint8 v_E575, v_E574;

void f_7587A(void) /* 0110C6: 0x7587A */
{
    CC26IC_F18C = 0x0000;
    b_FD32_7 = 0;
    w_FC6C = 0;
    w_FC6A = 0;
    w_CF0E = 0;
    v_E575 = 0;
    v_E574 = 0;
}

extern _near void n_75D40(void);                            /* 0110C6: 0x75D40 */
extern _near void n_75D54(void);                            /* 0110C6: 0x75D54 */
extern volatile uint8 v_E538, v_E526, v_E536, v_E537, v_E535;
extern volatile uint16 w_F968;
extern volatile uint16 ADDAT_FEA0, ADDAT2_F0A0, ADCIC_FF98;
extern volatile uint16 CC26_FE74, T7_F052, CC26IC_F174, CCM6_FF26;
extern bit b_FD2A_9;

void f_74A10(void) /* 0110C6: 0x74A10 */
{
    n_75D40();
    n_75D54();
    v_E526 = v_E538 + 1;
    v_E536 = 3;
    w_F968 = ADDAT_FEA0;
    w_F968 = ADDAT2_F0A0;
    w_F968 = ADDAT_FEA0;
    w_F968 = ADDAT2_F0A0;
#if SW_GEN >= 0x0110AB
    v_E537 = 0xC8;
#endif
    ADDAT_FEA0 = 0;
    v_E535 = 0;
    b_FD2A_9 = 1;
    _bfld(ADCIC_FF98, 0x00FF, 0x00F8);
    CC26_FE74 = T7_F052;
    _bfld(CC26IC_F174, 0x00FF, 0x005B);
    _bfld(CCM6_FF26, 0x0F00, 0x0D00);
    CC26_FE74 += 0x00FA;
}

extern volatile uint16 CCM5_FF24;
extern bit CC21IC_F16A_6, CC27IC_F176_6;
extern bit b_FD2E_14, b_FDA4_5, P7_FFD0_5;

void f_758A6(void) /* 0110C6: 0x758A6 */
{
    _bfld(CCM5_FF24, 0x00F0, 0x0000);
    CC21IC_F16A_6 = 0;
    _bfld(CCM6_FF26, 0xF000, 0x0000);
    CC27IC_F176_6 = 0;
    w_F968 = ADDAT2_F0A0;
    b_FD2E_14 = 0;
    b_FDA4_5 = 0;
    P7_FFD0_5 = 1;
}

extern bit T78CON_FF20_6, b_FD28_5, b_FD28_9, b_FD2A_4;

/* Stop timer T7 and reset its capture/sync flags. */
void f_7490A(void) /* 0110C6: 0x7490A */
{
    T78CON_FF20_6 = 0;
    b_FD28_5 = 0;
    b_FD28_9 = 1;
    b_FD2A_4 = 0;
}
