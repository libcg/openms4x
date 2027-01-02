/* ee_records.c - MS42 EEPROM record handling. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* f_144EC: initialise air conditioning load compensation
 * (counterpart of MS43 ee_ac_load_comp_calc). */
extern bit b_FD42_7;
extern bit b_FD42_6;
extern bit b_FD42_1;
extern bit b_FD42_4;
extern bit b_FD1A_13;
extern bit b_FD1A_14;
extern bit b_FD1A_15;
extern bit b_FD12_9;
extern bit b_FD16_11;
extern uint8 v_CE52;                    /* 0110C6: 0xCE52 */
extern uint8 v_C60D;                    /* 0110C6: 0xC60D */
extern sint8 v_C37A;                    /* 0110C6: 0xC37A */
extern uint8 v_CE3E;                    /* 0110C6: 0xCE3E */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint8 v_CE89;                    /* 0110C6: 0xCE89 */
extern uint8 v_C17F;                    /* 0110C6: 0xC17F */
extern uint8 v_C323;                    /* 0110C6: 0xC323 */
extern uint8 v_C324;                    /* 0110C6: 0xC324 */
extern uint8 v_C427;                    /* 0110C6: 0xC427 */
extern uint8 v_C333;                    /* 0110C6: 0xC333 */
extern uint8 v_C334;                    /* 0110C6: 0xC334 */
extern uint8 v_C336;                    /* 0110C6: 0xC336 */
extern const sint8 c_48856;
extern const uint8 c_483F3;
extern const uint8 c_48D66[], c_48D6D[];
extern const uint16 c_4DEC7[];
extern const uint8 c_483B7, c_483E4;
extern sint8 f_60136(uint8 a, sint8 b);                     /* 0110C6: 0x60136 */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                  /* 0110C6: 0x601F8 */
extern void f_60882(uint16 tab, uint8 x);                   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y);                   /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                           /* 0110C6: 0x60A0C */

#if SW_GEN >= 0x0110AB
void f_144EC(void) /* 0110C6: 0x144EC */
{
    b_FD42_7 = 0;
    b_FD42_6 = 0;
    v_CE52 = 0;
    v_C60D = 0;
    if (b_FD42_1)
        b_FD1A_13 = 1;
    else
        b_FD1A_13 = 0;
    b_FD1A_14 = 1;
#if SW_GEN >= 0x0110C6
    b_FD1A_15 = 1;
#endif
    if (b_FD42_4)
        b_FD12_9 = 0;
    else if (v_C37A < c_48856)
        b_FD12_9 = 1;
    else if (f_60136(c_483F3, c_48856) < v_C37A)
        b_FD12_9 = 0;
    v_CE3E = 0;
    if (!b_FD16_11) {
        f_60882((uint16)c_48D66, v_C424);
        f_608CA((uint16)c_48D6D, (uint8)(v_C37A + 0x80));
        v_CE89 = f_60A0C((uint16)c_4DEC7);
        if (sub_u8_sat(v_C17F, c_483B7) <= v_C424 &&
            sub_u8_sat(v_C323, c_483E4) <= v_C427 &&
            v_C324 > v_CE89)
            v_CE89 = v_C324;
    }
    v_C333 = 0;
    v_C334 = 0;
    v_C336 = 0;
}
#else
extern bit b25_FD34_1, b25_FD34_6, b25_FD34_7, b25_FD0A_12, b25_FD0A_14, b25_FD0C_5, b25_FD12_11;
extern uint8 v25_E065, v25_CD26, v25_E0FF, v25_CA4B, v25_E049, v25_E04D, v25_C957, v25_CA3C, v25_CA53, v25_CA55;
extern const uint8 c25_486A7, c25_4837D, c25_4839F;
extern const uint8 c25_48B87[], c25_48B8E[], c25_4DBC6[];

void f_144EC(void) /* 0110C6: 0x144EC */
{
    b25_FD34_7 = 0;
    b25_FD34_6 = 0;
    v25_E065 = 0;
    v25_CD26 = 0;
    if (b25_FD34_1)
        b25_FD0A_12 = 1;
    else
        b25_FD0A_12 = 0;
    b25_FD0C_5 = 0;
    v25_E0FF = c25_486A7;
    b25_FD0A_14 = 1;
    v25_CA4B = 0;
    if (!b25_FD12_11) {
        f_60882((uint16)c25_48B87, v25_E049);
        f_608CA((uint16)c25_48B8E, (uint8)(v25_E0FF + 0x80));
        v25_C957 = f_60A0C((uint16)c25_4DBC6);
        if (sub_u8_sat(v25_CA3C, c25_4837D) <= v25_E049 &&
            sub_u8_sat(v25_CA53, c25_4839F) <= v25_E04D &&
            v25_CA55 > v25_C957)
            v25_C957 = v25_CA55;
    }
}
#endif

#if SW_GEN >= 0x0110AB
extern far_uint8 *fp_F94A;
extern far_uint8 *fp_F94E;
extern far_uint8 *fp_F92C;
#define REC_PTR fp_F94A
#define REC_PTR_PREV fp_F94E
#define REC_PTR_SCAN fp_F92C
#else
extern far_uint8 *fv_0F94A;
extern far_uint8 *fv_0F94E;
extern far_uint8 *fp_F92C;
#define REC_PTR fv_0F94A
#define REC_PTR_PREV fv_0F94E
#define REC_PTR_SCAN fp_F92C
#endif
extern bit b_FD04_4;
extern void f_29998(void);
extern void f_29D7C(void);
extern void f_1FDA0(void);
extern void f_36CB0(void);
extern void f_2FCEA(void);
extern void f_38924(void);
extern void f_28058(void);
extern void f_32030(void);
extern void f_323C2(void);
extern void f_2B3EA(void);
extern void f_3F430(void);
extern void f_3ADDA(void);
extern void f_3F5AC(void);
extern void f_3493A(void);
extern void f_132CE(void);
extern void f_11AD2(void);
extern void f_2639E(void);
extern void f_3E0E2(void);
extern void f_2DDAE(void);
extern void f_3270E(void);
extern void f_1473A(void);
extern void f_147DA(void);
extern void f_1487A(void);
extern void f_1491A(void);
extern void f_3783C(void);
extern void f_1F106(void);
extern void f_19918(void);
extern void f_73348(void);
extern void f_7350E(void);
extern void f_1D188(void);
extern void f_24D6C(void);
extern void f_1A036(void);
extern void f_1BBF2(void);
extern void f_3B268(void);

/* Switch the record pointer to the scanned flash block and reload the stored records. */
void f_2FF4A(void) /* 0110C6: 0x2FF4A */
{
    REC_PTR_PREV = REC_PTR;
    REC_PTR = REC_PTR_SCAN;
    f_29998();
#if SW_GEN >= 0x0110AB
    f_29D7C();
    f_1FDA0();
#else
    f_1FDA0();
    f_29D7C();
#endif
    if (b_FD04_4) {
        f_36CB0();
        f_2FCEA();
        f_38924();
        f_28058();
        f_32030();
        f_323C2();
        f_2B3EA();
        f_3F430();
        f_3ADDA();
        f_3F5AC();
        f_3493A();
        f_132CE();
#if SW_GEN < 0x0110AB
        f_1491A();
#endif
        f_11AD2();
        f_2639E();
        f_3E0E2();
        f_2DDAE();
        f_3270E();
        f_1473A();
        f_147DA();
        f_1487A();
#if SW_GEN >= 0x0110AB
        f_1491A();
#endif
        f_3783C();
        f_1F106();
        f_19918();
        f_73348();
#if SW_GEN >= 0x0110AB
        f_7350E();
#endif
        f_1D188();
    }
    f_24D6C();
#if SW_GEN >= 0x0110C6
    f_1A036();
#endif
#if SW_GEN >= 0x0110AB
    f_1BBF2();
#endif
    f_3B268();
}

extern far_uint8 *fv_0F94A;
extern void f_75DD0(far_uint8 *src, void *dst, uint16 n);
extern uint16 w_E518, w_E3C8, w_E3CA, w_E34A, w_E350, w_E434, w_E43A;
extern bit b_FD42_3;

/* f_32030: load the stored record words selected by FD42.3 and check them
 * against the stored checksum word. */
void f_32030(void) /* 0110C6: 0x32030 */
{
    uint16 c;
#if SW_GEN >= 0x0110AB
    if (!b_FD42_3) {
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x78), &w_E518, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7A), &w_E3C8, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7C), &w_E3CA, 2);
    } else {
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7A), &w_E34A, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7C), &w_E350, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7E), &w_E434, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x80), &w_E43A, 2);
    }
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x78), 10);
#else
    if (!b_FD42_3) {
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x76), &w_E518, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x78), &w_E3C8, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7A), &w_E3CA, 2);
    } else {
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x78), &w_E34A, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7A), &w_E350, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7C), &w_E434, 2);
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x7E), &w_E43A, 2);
    }
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x76), 10);
#endif
#if SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x82), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x80), &c, 2);
#endif
}

extern huge_uint16 *hv_03C04;
extern uint16 w_F906, w_F908, w_F90A, w_F90C, w_F968, w_F96A, w_F96C, w_F96E;
extern uint16 w_F900, w_F902;
extern uint16 w_E006, w_E008;
extern uint32 w_C172;
extern uint32 yl_F968, yl_F96C, yl_F900, yl_E006;
extern uint8 v_F91A;
extern far_uint8 *fv_0F94E;
extern far_uint8 *fp_F94E;
extern void f_2965A(far_uint8 *p);

#define B(w, i) (((uint8 *)&(w))[i])

/* f_29998: recover the stored identification words from the flash copies
 * and the redundant RAM copies, then write the selected values back. */
void f_29998(void) /* 0110C6: 0x29998 */
{
    huge_uint16 *p = hv_03C04;

    if (p[0] == 0xFFFF && p[1] == 0xFFFF && p[2] == 0xFFFF) {
        w_F90C = 0xFFFF;
        w_F968 = w_F908;
        B(w_F968, 1) = ~B(w_F968, 1);
        w_F96A = w_F90A;
        B(w_F96A, 0) = ~B(w_F96A, 0);
        if ((uint16)~w_F906 == w_F968 || (uint16)~w_F906 == w_F96A)
            w_F968 = w_F906;
        else if ((uint16)~w_F90A == w_F908) {
            w_F968 = w_F908;
            B(w_F968, 0) = ~B(w_F968, 0);
        } else
            w_F90C = 0xAA55;
        if (w_F90C == 0xFFFF) {
            f_75DD0((far_uint8 *)p, &w_F968, 2);
            B(w_F968, 0) = ~B(w_F968, 0);
            f_75DD0((far_uint8 *)(p + 1), &w_F968, 2);
            w_F968 = ~w_F968;
            f_75DD0((far_uint8 *)(p + 2), &w_F968, 2);
            w_F90C = 0x55AA;
        }
    } else
        w_F90C = 0x55AA;
    yl_F968 = yl_E006;
    B(w_F96A, 1) = ~B(w_F96A, 1);
    B(w_F968, 0) = ~B(w_F968, 0);
    yl_F96C = w_C172;
    B(w_F96E, 0) = ~B(w_F96E, 0);
    B(w_F96C, 1) = ~B(w_F96C, 1);
    if (~yl_F900 == yl_F968 || ~yl_F900 == yl_F96C) {
        yl_F968 = yl_F900;
    } else if (~w_C172 == yl_E006) {
        yl_F968 = ~yl_F968;
    } else {
#if SW_GEN >= 0x0110AB
        f_2965A(fv_0F94E);
#else
        f_2965A(fp_F94E);
#endif
        yl_F968 = yl_F900;
    }
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x0A), &w_F968, 4);
    B(w_F96A, 0) = ~B(w_F96A, 0);
    B(w_F968, 1) = ~B(w_F968, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x0E), &w_F968, 4);
    yl_F968 = ~yl_F968;
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x12), &w_F968, 4);
#if SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x16), &v_F91A, 1);
#endif
}


extern uint32 yl_F8F8;
extern uint8 v_F904, v_E00A, v_C176, v_DFF1, v_E007, v_E008;
extern uint32 f_28A3A(uint32 a, uint16 b);                   /* 0110C6: 0x28A3A */

/* f_28BD2: reconcile the three redundant rolling-code copies in RAM,
 * update the code from flash if armed (0x33), and refresh all copies. */
void f_28BD2(void) /* 0110C6: 0x28BD2 */
{
    huge_uint16 *p = hv_03C04;
    uint8 flag;

    yl_F968 = yl_E006;
    B(w_F96A, 1) = ~B(w_F96A, 1);
    B(w_F968, 0) = ~B(w_F968, 0);
    yl_F96C = w_C172;
    B(w_F96E, 0) = ~B(w_F96E, 0);
    B(w_F96C, 1) = ~B(w_F96C, 1);
    if (~yl_F900 == yl_F968 || ~yl_F900 == yl_F96C) {
        yl_F968 = ~yl_F900;
    } else if (~w_C172 != yl_E006) {
        f_2965A(fp_F94A);
        yl_F968 = ~yl_F900;
    }

    if (v_F904 == v_E00A || v_F904 == v_C176)
        flag = v_F904;
    else if (v_E00A == v_C176)
        flag = v_E00A;
    else
        flag = 0;

#if SW_GEN >= 0x0110AB
    if (flag == 0x33 && v_DFF1 != 0xA5) {
#else
    if (flag == 0x33) {
#endif
        w_F96C = p[1];
        B(w_F96C, 1) = ~B(w_F96C, 1);
        w_F96E = p[2];
        B(w_F96E, 0) = ~B(w_F96E, 0);
        if ((uint16)~p[0] == w_F96C || (uint16)~p[0] == w_F96E) {
            w_F96C = ~p[0];
            w_F90C = 0x55AA;
        } else if (p[1] == (uint16)~p[2]) {
            w_F90C = 0x55AA;
        } else {
            w_F90C = 0xAA55;
        }
        if (w_F90C == 0x55AA)
            yl_F968 = f_28A3A(yl_F968, w_F96C);
    }

    yl_F8F8 = yl_F968;
    yl_E006 = yl_F900 = ~yl_F968;
    v_E008 = ~v_E008;
    v_E007 = ~v_E007;
    w_C172 = ~yl_E006;
    v_C176 = 0;
    v_E00A = 0;
    v_F904 = 0;
}

/* Update the stored byte from the table when enabled, then store it and its checksum in the record. */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */
extern void f_60B40(uint16 a, uint8 b);                      /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 a);                              /* 0110C6: 0x60BDE */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                   /* 0110C6: 0x601F8 */
extern bit b_FD22_9;
extern uint8 v_E517, v_C182;
extern const uint8 c_48FB9[], c_4F631[];

void f_3270E(void) /* 0110C6: 0x3270E */
{
    uint16 c;

    if (b_FD22_9) {
        f_60B40((uint16)c_48FB9, v_C182);
        v_E517 = sub_u8_sat(v_E517, f_60BDE((uint16)c_4F631));
    }
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FC), &v_E517, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1FC), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FE), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1F8), &v_E517, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1F8), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FA), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1B8), &v_E517, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1B8), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1BA), &c, 2);
#endif
}

/* Store the idle adaptation words and byte in the record, followed by their checksum. */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */
extern uint16 w_E1C6, w_E1C8;
extern uint8 v_C1E3;

void f_3493A(void) /* 0110C6: 0x3493A */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x258), &w_E1C6, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x25A), &w_E1C8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x25C), &v_C1E3, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x258), 6);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x25E), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x250), &w_E1C6, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x252), &w_E1C8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x254), &v_C1E3, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x250), 6);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x256), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x312), &w_E1C6, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x314), &w_E1C8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x316), &v_C1E3, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x312), 6);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x318), &c, 2);
#endif
}

/* Store two record bytes and their checksum. */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */
extern uint8 v_C1DD, v_C1DF;

void f_1A036(void) /* 0110C6: 0x1A036 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DC), &v_C1DD, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DD), &v_C1DF, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2DC), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DE), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D4), &v_C1DD, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D5), &v_C1DF, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D4), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D6), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AA), &v_C1DD, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AB), &v_C1DF, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1AA), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AC), &c, 2);
#endif
}

/* Store the idle values and a scaled copy in the record, followed by their checksum. */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */
extern sint16 mulfrac_s16(sint16 a, uint16 b);               /* 0110C6: 0x604AE */
extern uint16 w_E148, w_E14A, w_E14C;
extern uint8 v_E194;
extern const uint8 c_4822F;

void f_2B3EA(void) /* 0110C6: 0x2B3EA */
{
#if SW_GEN >= 0x0110AB
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x104), &w_E148, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x106), &w_E14A, 2);
    c = mulfrac_s16(w_E14C, (uint16)c_4822F << 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x108), &c, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x10A), &v_E194, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x104), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x10C), &c, 2);
#else
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x10C), &w_E148, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x10E), &w_E14A, 2);
    c = mulfrac_s16(w_E14C, (uint16)c_4822F << 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x110), &c, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x112), &v_E194, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x10C), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x114), &c, 2);
#endif
}


/* Store the selected mode byte in the record, followed by its checksum. */
extern uint16 crc16_far(const far_uint8 *p, uint16 n);       /* 0110C6: 0x75DB2 */
extern bit b_FD04_8, b_FD04_7;
extern uint8 v_E516;

void f_132CE(void) /* 0110C6: 0x132CE */
{
    uint8 m;
    uint16 c;

    if (b_FD04_8 || b_FD04_7 || !b_FD42_3)
        m = 6;
    else if (v_E516 == 1)
        m = 2;
    else if (v_E516 == 2)
        m = 3;
    else
        m = 6;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D0), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D0), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D2), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2C8), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2C8), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2CA), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x338), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x338), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x33A), &c, 2);
#endif
}

/* Store three incremented copies of the counter byte in the record, then subtract two. */
extern uint8 v_E00C;

void f_29D7C(void) /* 0110C6: 0x29D7C */
{
    v_E00C++;
    f_75DD0((huge_uint8 *)(fv_0F94A + 6), &v_E00C, 1);
    v_E00C++;
    f_75DD0((huge_uint8 *)(fv_0F94A + 7), &v_E00C, 1);
    v_E00C++;
    f_75DD0((huge_uint8 *)(fv_0F94A + 8), &v_E00C, 1);
    v_E00C -= 2;
}

/* Store two record bytes and their checksum. */
extern uint8 v_C1A6, v_C188;

void f_3F430(void) /* 0110C6: 0x3F430 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EE), &v_C1A6, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EF), &v_C188, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1EE), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1F0), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EA), &v_C1A6, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EB), &v_C188, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1EA), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EC), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AA), &v_C1A6, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AB), &v_C188, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1AA), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AC), &c, 2);
#endif
}

/* Store two 14-byte blocks in the record, followed by their checksum. */
extern uint8 v_C406[], v_C414[];

void f_73348(void) /* 0110C6: 0x73348 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x260), v_C406, 14);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x26E), v_C414, 14);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x260), 0x1C);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x27C), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x258), v_C406, 14);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x266), v_C414, 14);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x258), 0x1C);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x274), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x31A), v_C406, 14);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x328), v_C414, 14);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x31A), 0x1C);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x336), &c, 2);
#endif
}

/* Store three blocks in the record, followed by their checksum. */
extern uint8 v_CEB2[], v_CED2[], v_CEF2[];

void f_7350E(void) /* 0110C6: 0x7350E */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x27E), v_CEB2, 0x20);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x29E), v_CED2, 0x20);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2BE), v_CEF2, 0x10);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x27E), 0x50);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2CE), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x276), v_CEB2, 0x20);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x296), v_CED2, 0x20);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2B6), v_CEF2, 0x10);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x276), 0x50);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2C6), &c, 2);
#endif
}

/* Store a flag-dependent code byte in the record, followed by its checksum. */
extern bit b_FD42_5, b_FD42_0, b_FD42_1, b_FD42_2, b_FD42_4;

void f_11AD2(void) /* 0110C6: 0x11AD2 */
{
    uint8 m;
    uint16 c;

    if (b_FD42_5)
        m = 0x40;
    else
        m = 2;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D8), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D8), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DA), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D0), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D0), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D2), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x340), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x340), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x342), &c, 2);
#endif
}

void f_1473A(void) /* 0110C6: 0x1473A */
{
    uint8 m;
    uint16 c;

    if (b_FD42_0)
        m = 0x10;
    else
        m = 8;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21E), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x21E), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x220), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21A), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x21A), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21C), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D8), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D8), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DA), &c, 2);
#endif
}

void f_147DA(void) /* 0110C6: 0x147DA */
{
    uint8 m;
    uint16 c;

    if (b_FD42_1)
        m = 0x20;
    else
        m = 4;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x222), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x222), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x224), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21E), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x21E), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x220), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DC), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2DC), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DE), &c, 2);
#endif
}

void f_1487A(void) /* 0110C6: 0x1487A */
{
    uint8 m;
    uint16 c;

    if (b_FD42_2)
        m = 0x40;
    else
        m = 2;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x226), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x226), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x228), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x222), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x222), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x224), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E0), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2E0), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E2), &c, 2);
#endif
}

void f_1491A(void) /* 0110C6: 0x1491A */
{
    uint8 m;
    uint16 c;

    if (b_FD42_4)
        m = 0x10;
    else
        m = 2;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D4), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D4), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D6), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2CC), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2CC), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2CE), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x33C), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x33C), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x33E), &c, 2);
#endif
}

/* Store a data block in the record, followed by its checksum. */
extern uint8 v_C200, v_C3F8[], v_C2CC[], v_C346;
extern uint16 w_FAF8, w_FA36;

void f_19918(void) /* 0110C6: 0x19918 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23C), &v_C200, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x23C), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23E), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x238), &v_C200, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x238), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23A), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F6), &v_C200, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2F6), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F8), &c, 2);
#endif
}

void f_1D188(void) /* 0110C6: 0x1D188 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FC), v_C3F8, 3);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2FC), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x300), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D8), v_C3F8, 3);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D8), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2DC), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x344), v_C3F8, 3);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x344), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x348), &c, 2);
#endif
}

void f_2639E(void) /* 0110C6: 0x2639E */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21A), &w_FAF8, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x21A), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x21C), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x216), &w_FAF8, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x216), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x218), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D4), &w_FAF8, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D4), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D6), &c, 2);
#endif
}

void f_36CB0(void) /* 0110C6: 0x36CB0 */
{
#if SW_GEN >= 0x0110AB
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x05C), &w_FA36, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x05C), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x060), &c, 2);
#else
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x05A), &w_FA36, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x05A), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x05E), &c, 2);
#endif
}

void f_3ADDA(void) /* 0110C6: 0x3ADDA */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1F2), v_C2CC, 8);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1F2), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FA), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EE), v_C2CC, 8);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1EE), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1F6), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1AE), v_C2CC, 8);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1AE), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1B6), &c, 2);
#endif
}

void f_3E0E2(void) /* 0110C6: 0x3E0E2 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x216), &v_C346, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x216), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x218), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x212), &v_C346, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x212), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x214), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D0), &v_C346, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D0), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D2), &c, 2);
#endif
}

/* Load five record bytes and recompute their checksum into the record. */
extern uint16 w_FA9D, w_FA9F, w_FAA1, w_FAA3, w_FAA5;

void f_28058(void) /* 0110C6: 0x28058 */
{
#if SW_GEN >= 0x0110AB
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x70), &w_FA9D, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x71), &w_FA9F, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x72), &w_FAA1, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x73), &w_FAA3, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x74), &w_FAA5, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x70), 6);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x76), &c, 2);
#else
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6E), &w_FA9D, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6F), &w_FA9F, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x70), &w_FAA1, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x71), &w_FAA3, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x72), &w_FAA5, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x6E), 6);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x74), &c, 2);
#endif
}

/* Load the stored adaptation bytes and word, then recompute their checksum into the record. */
extern uint8 v_C33A, v_C33B, v_C33E;
extern uint16 w_CE92;

void f_3F5AC(void) /* 0110C6: 0x3F5AC */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x240), &v_C17F, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x241), &v_C323, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x242), &v_C324, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x243), &v_C33A, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x244), &v_C33B, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x245), &v_C33E, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x246), &w_CE92, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x240), 8);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x248), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23C), &v_C17F, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23D), &v_C323, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x23E), &v_C324, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x23C), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x240), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FA), &v_C17F, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FB), &v_C323, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FC), &v_C324, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2FA), 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FE), &c, 2);
#endif
}

/* Load the stored state bytes and words, then recompute their checksum into the record. */
extern uint8 v_DFEC, v_DFED, v_DFEE, v_DFEF, v_DFF0;
extern uint16 w_DFE4, w_DFE6, w_DFE8, w_DFEA;

void f_3783C(void) /* 0110C6: 0x3783C */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22A), &v_DFEC, 1);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x226), &v_DFEC, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E4), &v_DFEC, 1);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x230), &w_DFE4, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22C), &w_DFE4, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EA), &w_DFE4, 2);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22B), &v_DFED, 1);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x227), &v_DFED, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E5), &v_DFED, 1);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x232), &w_DFE6, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22E), &w_DFE6, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EC), &w_DFE6, 2);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22E), &v_DFF0, 1);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22A), &v_DFF0, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E8), &v_DFF0, 1);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22D), &v_DFEF, 1);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x229), &v_DFEF, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E7), &v_DFEF, 1);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x22C), &v_DFEE, 1);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x228), &v_DFEE, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E6), &v_DFEE, 1);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x234), &w_DFE8, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x230), &w_DFE8, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EE), &w_DFE8, 2);
#endif
#if SW_GEN >= 0x0110C6
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x22A), 12);
#elif SW_GEN >= 0x0110AB
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x226), 12);
#else
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2E4), 12);
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x236), &c, 2);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x232), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F0), &c, 2);
#endif
    w_DFEA = 0;
}

/* Load the stored sensor words and bytes and a flag byte, then recompute their checksum into the record. */
extern uint16 w_E0C0, w_E0C2, w_E0E2, w_E0E4;
extern uint8 v_E0ED, v_E0FF;
extern bit b_FD5C_7, b_FD12_4;

void f_38924(void) /* 0110C6: 0x38924 */
{
#if SW_GEN >= 0x0110AB
    uint8 m;
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x66), &w_E0C0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x68), &w_E0C2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x62), &w_E0E2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x64), &w_E0E4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6A), &v_E0ED, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6B), &v_E0FF, 1);
    if (b_FD5C_7 || b_FD12_4)
        m = 0xFF;
    else
        m = 0;
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6C), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x62), 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6E), &c, 2);
#else
    uint8 m;
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x64), &w_E0C0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x66), &w_E0C2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x60), &w_E0E2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x62), &w_E0E4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x68), &v_E0ED, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x69), &v_E0FF, 1);
    if (b_FD5C_7 || b_FD12_4)
        m = 0xFF;
    else
        m = 0;
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6A), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x60), 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x6C), &c, 2);
#endif
}

/* Load the stored blocks and flag bytes, then recompute their checksum into the record. */
extern uint16 w_D042, w_D1B0;
extern uint8 v_D06D, v_D1DB, v_D1A3[], v_D311[];
extern bit b_FD16_1, b_FD16_2;

#if SW_GEN < 0x0110AB
extern uint16 w25_C44A[], w25_C4CA[], w25_C6AA[], w25_C72A[];
#endif

void f_2DDAE(void) /* 0110C6: 0x2DDAE */
{
    uint8 m;
    uint16 c;
#if SW_GEN < 0x0110AB
    uint8 i, j;
#endif

    m = v_D06D;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x200), &w_D042, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x204), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x206), v_D1A3, 6);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FC), &w_D042, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x200), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x202), v_D1A3, 6);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1BC), &w_D042, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1C0), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x242), v_D1A3, 6);
#endif
#if SW_GEN >= 0x0110AB
    if (b_FD16_1)
        m = 1;
    else
        m = 0;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x212), &m, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x20E), &m, 1);
#endif
#else
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            m = (uint8)(w25_C44A[i + j * 8] >> 8);
            f_75DD0((huge_uint8 *)(fv_0F94A + 0x202 + (j + i * 8)), &m, 1);
            m = (uint8)(w25_C4CA[i + j * 8] >> 8);
            f_75DD0((huge_uint8 *)(fv_0F94A + 0x1C2 + (j + i * 8)), &m, 1);
        }
    }
#endif
    m = v_D1DB;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x202), &w_D1B0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x205), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x20C), v_D311, 6);
#elif SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1FE), &w_D1B0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x201), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x208), v_D311, 6);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1BE), &w_D1B0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1C1), &m, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x248), v_D311, 6);
#endif
#if SW_GEN >= 0x0110AB
    if (b_FD16_2)
        m = 1;
    else
        m = 0;
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x213), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x200), 0x14);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x214), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x20F), &m, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1FC), 0x14);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x210), &c, 2);
#endif
#else
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            m = (uint8)(w25_C6AA[i + j * 8] >> 8);
            f_75DD0((huge_uint8 *)(fv_0F94A + 0x28E + (j + i * 8)), &m, 1);
            m = (uint8)(w25_C72A[i + j * 8] >> 8);
            f_75DD0((huge_uint8 *)(fv_0F94A + 0x24E + (j + i * 8)), &m, 1);
        }
    }
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1BC), 0x112);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2CE), &c, 2);
#endif
}

/* Load the stored blocks and a flag byte, then recompute their checksum into the record. */
extern uint8 v_E2B8[], v_E2A4[], v_E2F8[];
extern uint16 w_E2F2;
extern bit b_FD7E_1;

void f_1F106(void) /* 0110C6: 0x1F106 */
{
#if SW_GEN >= 0x0110AB
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x10E), v_E2B8, 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x112), v_E2A4, 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x11E), v_E2F8, 10);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x128), &w_E2F2, 2);
    if (b_FD7E_1) {
        c = 1;
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x12A), &c, 1);
    } else {
        c = 0;
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x12A), &c, 1);
    }
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x10E), 0x1E);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x12C), &c, 2);
#else
    uint16 c;

    f_75DD0((huge_uint8 *)(fv_0F94A + 0x116), v_E2B8, 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x11A), v_E2A4, 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x126), v_E2F8, 10);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x130), &w_E2F2, 2);
    if (b_FD7E_1) {
        c = 1;
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x132), &c, 1);
    } else {
        c = 0;
        f_75DD0((huge_uint8 *)(fv_0F94A + 0x132), &c, 1);
    }
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x116), 0x1E);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x134), &c, 2);
#endif
}

extern uint16 w_CF04;

/* Store three incremented copies of the counter word in the record, then subtract two. */
void f_1FDA0(void) /* 0110C6: 0x1FDA0 */
{
    f_75DD0((huge_uint8 *)fv_0F94A, &w_CF04, 2);
    w_CF04++;
    f_75DD0((huge_uint8 *)(fv_0F94A + 2), &w_CF04, 2);
    w_CF04++;
    f_75DD0((huge_uint8 *)(fv_0F94A + 4), &w_CF04, 2);
    w_CF04 -= 2;
}

/* Clear the two stored 14-byte blocks. */
void f_73402(void) /* 0110C6: 0x73402 */
{
    uint8 i;
    uint8 *p;

    p = v_C406;
    i = 0;
    do {
        *p = 0;
        p++;
        i++;
    } while (i < 14);
    p = v_C414;
    i = 0;
    do {
        *p = 0;
        p++;
        i++;
    } while (i < 14);
}

extern bit b_FD18_8, b_FD18_10;
extern uint8 v_E193, v_E194;
extern const uint8 c_482FF;
#if SW_GEN >= 0x0110C6
extern const uint8 c_48300;
#define F2B324_MIN c_48300
#elif SW_GEN >= 0x0110AB
extern const uint8 c_482E2;
#define F2B324_MIN c_482E2
#else
extern const uint8 c_482D6;
#define F2B324_MIN c_482D6
#endif

/* Load the stored record words and byte when the checksum is valid. */
#if SW_GEN >= 0x0110AB
#define F2B324_BASE 0x104
#define F2B324_W0   0x82
#define F2B324_W1   0x83
#define F2B324_W2   0x84
#define F2B324_CK   0x86
#define F2B324_BYTE 0x10A
#else
#define F2B324_BASE 0x10C
#define F2B324_W0   0x86
#define F2B324_W1   0x87
#define F2B324_W2   0x88
#define F2B324_CK   0x8A
#define F2B324_BYTE 0x112
#endif
void f_2B324(void) /* 0110C6: 0x2B324 */
{
    if (!(!b_FD18_8 || b_FD18_10) &&
        ((far_uint16 *)REC_PTR)[F2B324_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + F2B324_BASE), 8)) {
        w_E148 = ((far_uint16 *)REC_PTR)[F2B324_W0];
        w_E14A = ((far_uint16 *)REC_PTR)[F2B324_W1];
        w_E14C = ((far_uint16 *)REC_PTR)[F2B324_W2];
        if (REC_PTR[F2B324_BYTE] > F2B324_MIN && REC_PTR[F2B324_BYTE] <= c_482FF) {
            v_E193 = v_E194 = REC_PTR[F2B324_BYTE];
            return;
        }
        v_E193 = v_E194 = 0x80;
        return;
    }
    w_E148 = 0;
    w_E14A = 0;
    w_E14C = 0;
    v_E193 = v_E194 = 0x80;
}

/* Load the stored word when its checksum is valid. */
void f_36C4C(void) /* 0110C6: 0x36C4C */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x30] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x5C), 4)) {
        w_FA36 = ((far_uint16 *)REC_PTR)[0x2E];
#else
        ((far_uint16 *)REC_PTR)[0x2F] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x5A), 4)) {
        w_FA36 = ((far_uint16 *)REC_PTR)[0x2D];
#endif
        return;
    }
    w_FA36 = 0x7FFF;
}

/* Check the stored record byte and set FD42.1 when it is valid. */
void f_14600(void) /* 0110C6: 0x14600 */
{
#if SW_GEN >= 0x0110C6
#define F14600_BYTE 0x222
#define F14600_CK   0x112
#elif SW_GEN >= 0x0110AB
#define F14600_BYTE 0x21E
#define F14600_CK   0x110
#else
#define F14600_BYTE 0x2DC
#define F14600_CK   0x16F
#endif
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[F14600_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F14600_BYTE), 2) &&
        fv_0F94A[F14600_BYTE] == 0x20)
        b_FD42_1 = 1;
}

/* Check the stored record byte and set FD42.2 when it is valid. */
void f_14666(void) /* 0110C6: 0x14666 */
{
    if (b_FD18_8 && !b_FD18_10) {
#if SW_GEN >= 0x0110C6
#define F14666_BYTE 0x226
#define F14666_CK   0x114
#elif SW_GEN >= 0x0110AB
#define F14666_BYTE 0x222
#define F14666_CK   0x112
#else
#define F14666_BYTE 0x2E0
#define F14666_CK   0x171
#endif
        if (((far_uint16 *)fv_0F94A)[F14666_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F14666_BYTE), 2)) {
            if (fv_0F94A[F14666_BYTE] == 0x40)
                b_FD42_2 = 1;
        }
    }
}

/* Check the stored code byte against its checksum and set FD42.0 when it holds 0x10. */
#if SW_GEN >= 0x0110C6
#define F145A2_BYTE 0x21E
#define F145A2_CK   0x110
#elif SW_GEN >= 0x0110AB
#define F145A2_BYTE 0x21A
#define F145A2_CK   0x10E
#else
#define F145A2_BYTE 0x2D8
#define F145A2_CK   0x16D
#endif
void f_145A2(void) /* 0110C6: 0x145A2 */
{
    if (b_FD18_8 && !b_FD18_10) {
        if (((far_uint16 *)REC_PTR)[F145A2_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + F145A2_BYTE), 2)) {
            if (REC_PTR[F145A2_BYTE] == 0x10)
                b_FD42_0 = 1;
        }
    }
}

/* Check the stored record byte and set or clear FD42.4. */
#if SW_GEN >= 0x0110C6
#define F146CC_BYTE 0x2D4
#define F146CC_CK   0x16B
#elif SW_GEN >= 0x0110AB
#define F146CC_BYTE 0x2CC
#define F146CC_CK   0x167
#else
#define F146CC_BYTE 0x33C
#define F146CC_CK   0x19F
#endif
void f_146CC(void) /* 0110C6: 0x146CC */
{
    if (b_FD18_8 && !b_FD18_10) {
        if (((far_uint16 *)fv_0F94A)[F146CC_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F146CC_BYTE), 2)) {
            if (fv_0F94A[F146CC_BYTE] == 0x10) {
                b_FD42_4 = 1;
                return;
            }
            b_FD42_4 = 0;
            return;
        }
    }
    b_FD42_4 = 0;
}

/* Check the stored record byte and set or clear FD42.5. */
#if SW_GEN >= 0x0110C6
#define F11A6C_BYTE 0x2D8
#define F11A6C_CK   0x16D
#elif SW_GEN >= 0x0110AB
#define F11A6C_BYTE 0x2D0
#define F11A6C_CK   0x169
#else
#define F11A6C_BYTE 0x340
#define F11A6C_CK   0x1A1
#endif
void f_11A6C(void) /* 0110C6: 0x11A6C */
{
    if (b_FD18_8 && !b_FD18_10) {
        if (((far_uint16 *)REC_PTR)[F11A6C_CK] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + F11A6C_BYTE), 2)) {
            if (REC_PTR[F11A6C_BYTE] == 0x40) {
                b_FD42_5 = 1;
                return;
            }
            b_FD42_5 = 0;
            return;
        }
    }
    b_FD42_5 = 0;
}

/* Load stored bytes and a word from the record when its checksum is valid, otherwise set defaults. */
extern uint8 v_C33A, v_C33B, v_C33E;
extern uint16 w_CE92;
void f_3F4E8(void) /* 0110C6: 0x3F4E8 */
{
#if SW_GEN >= 0x0110C6
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[0x124] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x240), 8)) {
        v_C17F = fv_0F94A[0x240];
        v_C323 = fv_0F94A[0x241];
        v_C324 = fv_0F94A[0x242];
        v_C33A = fv_0F94A[0x243];
        v_C33B = fv_0F94A[0x244];
        v_C33E = fv_0F94A[0x245];
        w_CE92 = ((far_uint16 *)fv_0F94A)[0x123];
        return;
    }
    v_C17F = 0xFF;
    v_C323 = 0xFF;
    v_C324 = 0;
    v_C33A = 0;
    v_C33B = 0;
    v_C33E = 0xFF;
#elif SW_GEN >= 0x0110AB
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[0x120] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x23C), 4)) {
        v_C17F = fv_0F94A[0x23C];
        v_C323 = fv_0F94A[0x23D];
        v_C324 = fv_0F94A[0x23E];
        return;
    }
    v_C17F = 0xFF;
    v_C323 = 0xFF;
    v_C324 = 0;
#else
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[0x17F] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2FA), 4)) {
        v_C17F = fv_0F94A[0x2FA];
        v_C323 = fv_0F94A[0x2FB];
        v_C324 = fv_0F94A[0x2FC];
        return;
    }
    v_C17F = 0xFF;
    v_C323 = 0xFF;
    v_C324 = 0;
#endif
}

/* Load the stored byte when its checksum is valid, otherwise use 1. */
void f_2633C(void) /* 0110C6: 0x2633C */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x10E] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x21A), 2)) {
        B(w_FAF8, 0) = ((far_uint16 *)REC_PTR)[0x10D];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x10C] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x216), 2)) {
        B(w_FAF8, 0) = ((far_uint16 *)REC_PTR)[0x10B];
#else
        ((far_uint16 *)REC_PTR)[0x16B] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2D4), 2)) {
        B(w_FAF8, 0) = ((far_uint16 *)REC_PTR)[0x16A];
#endif
        return;
    }
    B(w_FAF8, 0) = 1;
}

/* Load the stored byte when its checksum is valid, and clear it unless it is 7. */
void f_198B0(void) /* 0110C6: 0x198B0 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x11F] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x23C), 2)) {
        v_C200 = REC_PTR[0x23C];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x11D] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x238), 2)) {
        v_C200 = REC_PTR[0x238];
#else
        ((far_uint16 *)REC_PTR)[0x17C] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2F6), 2)) {
        v_C200 = REC_PTR[0x2F6];
#endif
        if (v_C200 != 7)
            v_C200 = 0;
        return;
    }
    v_C200 = 0;
}

/* Load the stored idle adaptation words and byte when their checksum is valid. */
void f_348BA(void) /* 0110C6: 0x348BA */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x12F] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x258), 6)) {
        w_E1C6 = ((far_uint16 *)REC_PTR)[0x12C];
        w_E1C8 = ((far_uint16 *)REC_PTR)[0x12D];
        v_C1E3 = REC_PTR[0x25C];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x12B] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x250), 6)) {
        w_E1C6 = ((far_uint16 *)REC_PTR)[0x128];
        w_E1C8 = ((far_uint16 *)REC_PTR)[0x129];
        v_C1E3 = REC_PTR[0x254];
#else
        ((far_uint16 *)REC_PTR)[0x18C] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x312), 6)) {
        w_E1C6 = ((far_uint16 *)REC_PTR)[0x189];
        w_E1C8 = ((far_uint16 *)REC_PTR)[0x18A];
        v_C1E3 = REC_PTR[0x316];
#endif
        return;
    }
    w_E1C6 = 0;
    w_E1C8 = 0;
    v_C1E3 = 0;
}

/* Load two stored bytes when their checksum is valid, otherwise set defaults. */
void f_3F3C0(void) /* 0110C6: 0x3F3C0 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0xF8] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1EE), 2)) {
        v_C1A6 = REC_PTR[0x1EE];
        v_C188 = REC_PTR[0x1EF];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0xF6] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1EA), 2)) {
        v_C1A6 = REC_PTR[0x1EA];
        v_C188 = REC_PTR[0x1EB];
#else
        ((far_uint16 *)REC_PTR)[0xD6] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1AA), 2)) {
        v_C1A6 = REC_PTR[0x1AA];
        v_C188 = REC_PTR[0x1AB];
#endif
        return;
    }
    v_C1A6 = 0xFF;
    v_C188 = 0;
}

/* Load two stored bytes when their checksum is valid, then reset the related byte. */
extern uint8 v_C1DE;
extern bit b_FD94_8, b_FD64_14;

void f_19FC6(void) /* 0110C6: 0x19FC6 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x16F] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2DC), 2)) {
        v_C1DD = REC_PTR[0x2DC];
        v_C1DF = REC_PTR[0x2DD];
#else
        ((far_uint16 *)REC_PTR)[0x16B] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2D4), 2)) {
        v_C1DD = REC_PTR[0x2D4];
        v_C1DF = REC_PTR[0x2D5];
#endif
    }
    v_C1DE = 0xFF;
    if (b_FD94_8)
        b_FD64_14 = 1;
}

/* Load three stored bytes when their checksum is valid, otherwise set 0xFF. */
void f_1D108(void) /* 0110C6: 0x1D108 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x180] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2FC), 4)) {
        v_C3F8[0] = REC_PTR[0x2FC];
        v_C3F8[1] = REC_PTR[0x2FD];
        v_C3F8[2] = REC_PTR[0x2FE];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x16E] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2D8), 4)) {
        v_C3F8[0] = REC_PTR[0x2D8];
        v_C3F8[1] = REC_PTR[0x2D9];
        v_C3F8[2] = REC_PTR[0x2DA];
#else
        ((far_uint16 *)REC_PTR)[0x1A4] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x344), 4)) {
        v_C3F8[0] = REC_PTR[0x344];
        v_C3F8[1] = REC_PTR[0x345];
        v_C3F8[2] = REC_PTR[0x346];
#endif
        return;
    }
    v_C3F8[0] = 0xFF;
    v_C3F8[1] = 0xFF;
    v_C3F8[2] = 0xFF;
}

/* Load the stored byte when its checksum is valid, otherwise clear it. */
void f_326A6(void) /* 0110C6: 0x326A6 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)fv_0F94A)[0xFF] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1FC), 2)) {
        v_E517 = fv_0F94A[0x1FC];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)fv_0F94A)[0xFD] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1F8), 2)) {
        v_E517 = fv_0F94A[0x1F8];
#else
        ((far_uint16 *)fv_0F94A)[0xDD] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x1B8), 2)) {
        v_E517 = fv_0F94A[0x1B8];
#endif
        return;
    }
    v_E517 = 0;
}

/* Load the stored byte when its checksum is valid, and count repeated loads. */
extern const uint8 c_483B2;

void f_3E05A(void) /* 0110C6: 0x3E05A */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x10C] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x216), 2)) {
        v_C346 = REC_PTR[0x216];
#elif SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x10A] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x212), 2)) {
        v_C346 = REC_PTR[0x212];
#else
        ((far_uint16 *)REC_PTR)[0x169] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2D0), 2)) {
        v_C346 = REC_PTR[0x2D0];
#endif
        if (sub_u8_sat(v_C17F, v_C424) < c_483B2) {
            if (v_C346 == 0xFF)
                return;
            v_C346++;
            return;
        }
        v_C346 = 0;
        return;
    }
    v_C346 = 0;
}

extern void (*fv_03BAC)(void);
extern bit b_FD02_1, b_FD18_11;
extern uint16 w_F71C, w_F71E, w_F720, w_F722;

void f_75DD0(uint16 src_off, uint16 src_seg, uint16 dst, uint16 n) /* 0110C6: 0x75DD0 */
{
    w_F71C = src_off;
    w_F71E = src_seg;
    w_F720 = dst;
    w_F722 = n;
    fv_03BAC();
    if (!b_FD02_1)
        b_FD18_11 = 1;
}

#if SW_GEN >= 0x0110AB
/* Load the stored record block and check it against its stored checksum. */
extern uint16 w_E7DE, w_E7E0, w_E7E2, w_E7E4, w_E7E6, w_E7E8, w_E7EA;
extern uint16 w_E7F0, w_E7F2, w_E7F4, w_E7F6, w_E7FC, w_E7FE;

void f_1BBF2(void) /* 0110C6: 0x1BBF2 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E0), &w_E7DE, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E2), &w_E7E0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E4), &w_E7E2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E6), &w_E7E4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2E8), &w_E7E6, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EA), &w_E7E8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EC), &w_E7EA, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2EE), &w_E7F0, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F0), &w_E7F2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F2), &w_E7F4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F4), &w_E7F6, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F6), &w_E7FC, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2F8), &w_E7FE, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2E0), 0x1A);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2FA), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D4), &v_C1DD, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D5), &v_C1DF, 1);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2D4), 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x2D6), &c, 2);
#endif
}
#endif

#if SW_GEN >= 0x0110C6
#define F323C2_OB 0x24A
#define F323C2_O0 0x24E
#define F323C2_W0 0x127
#else
#define F323C2_OB 0x242
#define F323C2_O0 0x246
#define F323C2_W0 0x123
#endif

/* Update the stored adaptation words, limit them, then reload the stored block and its checksum. */
extern sint16 add_s16_sat(sint16 a, sint16 b);               /* 0110C6: 0x60148 */
extern sint16 w_E3B8, w_E3BA, w_E4A2, w_E4A4;
extern uint16 w_E3DA, w_E3C2, w_E4C4, w_E4AC;
extern bit b_FD86_5, b_FD86_7, b_FD84_15, b_FD86_0;
extern const sint16 c_063C;             /* 0110C6: 0x4863C */
extern const sint16 c_00E6;             /* 0110C6: 0x480E6 */
extern const sint16 c_00E8;             /* 0110C6: 0x480E8 */

void f_323C2(void) /* 0110C6: 0x323C2 */
{
    uint16 c;

#if SW_GEN >= 0x0110C6
    if (!b_FD86_5 && !b_FD86_7 && !b_FD84_15 && !b_FD86_0) {
#endif
#if SW_GEN >= 0x0110AB
        if (c_063C == -1) {
            w_E3B8 = ((far_uint16 *)fv_0F94A)[F323C2_W0] = add_s16_sat(w_E3B8, w_E3BA);
            w_E4A2 = ((far_uint16 *)fv_0F94A)[F323C2_W0 + 1] = add_s16_sat(w_E4A2, w_E4A4);
        } else {
            w_E3B8 = ((far_uint16 *)fv_0F94A)[F323C2_W0] = add_s16_sat(w_E3B8, mulfrac_s16(w_E3BA, c_063C));
            w_E4A2 = ((far_uint16 *)fv_0F94A)[F323C2_W0 + 1] = add_s16_sat(w_E4A2, mulfrac_s16(w_E4A4, c_063C));
        }
        if (w_E3B8 > c_00E6)
            w_E3B8 = c_00E6;
        else if (w_E3B8 < c_00E8)
            w_E3B8 = c_00E8;
#if SW_GEN >= 0x0110C6
        if (w_E4A2 <= c_00E6) {
            if (w_E4A2 < c_00E8)
                w_E4A2 = c_00E8;
        } else
            w_E4A2 = c_00E6;
#else
        if (w_E4A2 > c_00E6)
            w_E4A2 = c_00E6;
        else if (w_E4A2 < c_00E8)
            w_E4A2 = c_00E8;
#endif
#if SW_GEN >= 0x0110C6
    }
#endif
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24E), &w_E3B8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24A), &w_E3DA, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x252), &w_E3C2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x250), &w_E4A2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24C), &w_E4C4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x254), &w_E4AC, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x24A), 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x256), &c, 2);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x246), &w_E3B8, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x242), &w_E3DA, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24A), &w_E3C2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x248), &w_E4A2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x244), &w_E4C4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24C), &w_E4AC, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x242), 12);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x24E), &c, 2);
#endif
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x304), &w_E3B8, 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x300), &w_E3DA, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x30C), &w_E3C2, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x308), &w_E4A2, 4);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x302), &w_E4C4, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x30E), &w_E4AC, 2);
    c = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x300), 16);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x310), &c, 2);
#endif
}

/* Load eight stored bytes from the record when its checksum is valid, otherwise clear them. */
void f_3AD1A(void) /* 0110C6: 0x3AD1A */
{
    uint8 i;
    uint8 *q;

    if (b_FD18_8 && !b_FD18_10) {
#if SW_GEN >= 0x0110C6
        if (((far_uint16 *)REC_PTR)[0xFD] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1F2), 8)) {
            v_C2CC[0] = REC_PTR[0x1F2];
            v_C2CC[1] = REC_PTR[0x1F3];
            v_C2CC[2] = REC_PTR[0x1F4];
            v_C2CC[3] = REC_PTR[0x1F5];
            v_C2CC[4] = REC_PTR[0x1F6];
            v_C2CC[5] = REC_PTR[0x1F7];
            v_C2CC[6] = REC_PTR[0x1F8];
            return;
        }
#elif SW_GEN >= 0x0110AB
        if (((far_uint16 *)REC_PTR)[0xFB] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1EE), 8)) {
            v_C2CC[0] = REC_PTR[0x1EE];
            v_C2CC[1] = REC_PTR[0x1EF];
            v_C2CC[2] = REC_PTR[0x1F0];
            v_C2CC[3] = REC_PTR[0x1F1];
            v_C2CC[4] = REC_PTR[0x1F2];
            v_C2CC[5] = REC_PTR[0x1F3];
            v_C2CC[6] = REC_PTR[0x1F4];
            return;
        }
#else
        if (((far_uint16 *)REC_PTR)[0xDB] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1AE), 8)) {
            v_C2CC[0] = REC_PTR[0x1AE];
            v_C2CC[1] = REC_PTR[0x1AF];
            v_C2CC[2] = REC_PTR[0x1B0];
            v_C2CC[3] = REC_PTR[0x1B1];
            v_C2CC[4] = REC_PTR[0x1B2];
            v_C2CC[5] = REC_PTR[0x1B3];
            v_C2CC[6] = REC_PTR[0x1B4];
            return;
        }
#endif
    }
    q = v_C2CC;
    i = 0;
    do {
        *q = 0;
        q++;
        i++;
    } while (i < 8);
}


/* Load the stored byte blocks when their checksum matches. */
#if SW_GEN >= 0x0110C6
#define F7329C_O0 0x260
#define F7329C_O1 0x26E
#define F7329C_W 0x13E
#elif SW_GEN >= 0x0110AB
#define F7329C_O0 0x258
#define F7329C_O1 0x266
#define F7329C_W 0x13A
#else
#define F7329C_O0 0x31A
#define F7329C_O1 0x328
#define F7329C_W 0x19B
#endif

void f_7329C(void) /* 0110C6: 0x7329C */
{
    uint8 i;
    uint8 *d;
    far_uint8 *s;

    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[F7329C_W] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + F7329C_O0), 0x1C)) {
        d = v_C406;
        s = REC_PTR + F7329C_O0;
        i = 0;
        do {
            *d = *s;
            d++;
            s++;
            i++;
        } while (i < 14);
        if (v_E516 == 2) {
            d = v_C414;
            s = REC_PTR + F7329C_O1;
            i = 0;
            do {
                *d = *s;
                d++;
                s++;
                i++;
            } while (i < 14);
        }
    }
}

#if SW_GEN >= 0x0110AB
/* Load three stored blocks from the record when its checksum is valid,
 * otherwise rebuild them. */
extern volatile uint16 ZEROS_FF1C, ONES_FF1E;

/* Initialize the three stored OBD/monitor word blocks to their default pattern. */
void f_735F8(void) /* 0110C6: 0x735F8 */
{
    uint16 *p;
    uint16 *q;

    p = (uint16 *)v_CEB2;
    p[0] = 0;
    p[1] = ONES_FF1E;
    p[2] = ZEROS_FF1C;
    p[3] = ZEROS_FF1C;
    p[4] = ZEROS_FF1C;
    p[5] = ZEROS_FF1C;
    p[6] = ONES_FF1E;
    p[7] = ONES_FF1E;
    p[8] = ONES_FF1E;
    p[9] = ONES_FF1E;
    p[10] = ONES_FF1E;
    p[11] = ZEROS_FF1C;
    p[12] = ZEROS_FF1C;
    p[13] = ZEROS_FF1C;
    p[14] = ONES_FF1E;
    p[15] = ONES_FF1E;

    p = (uint16 *)v_CED2;
    p[0] = 0;
    p[1] = ONES_FF1E;
    p[2] = ZEROS_FF1C;
    p[3] = ZEROS_FF1C;
    p[4] = ZEROS_FF1C;
    p[5] = ZEROS_FF1C;
    p[6] = ONES_FF1E;
    p[7] = ONES_FF1E;
    p[8] = ONES_FF1E;
    p[9] = ONES_FF1E;
    p[10] = ONES_FF1E;
    p[11] = ZEROS_FF1C;
    p[12] = ZEROS_FF1C;
    p[13] = ZEROS_FF1C;
    p[14] = ONES_FF1E;
    p[15] = ONES_FF1E;

    q = (uint16 *)v_CEF2;
    q[0] = 0xFFFF;
    q[1] = ZEROS_FF1C;
    q[2] = ONES_FF1E;
    q[3] = ZEROS_FF1C;
    q[4] = ONES_FF1E;
    q[5] = ZEROS_FF1C;
    q[6] = ZEROS_FF1C;
    q[7] = ONES_FF1E;
}
#endif

#if SW_GEN >= 0x0110C6
#define F73430_O0 0x27E
#define F73430_O1 0x29E
#define F73430_O2 0x2BE
#define F73430_W 0x167
#elif SW_GEN >= 0x0110AB
#define F73430_O0 0x276
#define F73430_O1 0x296
#define F73430_O2 0x2B6
#define F73430_W 0x163
#else
extern uint8 v25_CAC6[], v25_CAD4[], v25_C3D0;
#endif

void f_73430(void) /* 0110C6: 0x73430 */
{
    uint8 i;
    uint8 *d;
    far_uint8 *s;

#if SW_GEN >= 0x0110AB
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[F73430_W] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F73430_O0), 0x50)) {
        d = v_CEB2;
        s = fv_0F94A + F73430_O0;
        i = 0;
        do {
            *d = *s;
            d++;
            s++;
            i++;
        } while (i < 0x20);
        d = v_CED2;
        s = fv_0F94A + F73430_O1;
        i = 0;
        do {
            *d = *s;
            d++;
            s++;
            i++;
        } while (i < 0x20);
        d = v_CEF2;
        s = fv_0F94A + F73430_O2;
        i = 0;
        do {
            *d = *s;
            d++;
            s++;
            i++;
        } while (i < 0x10);
    } else {
        f_735F8();
    }
#else
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[0x19B] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x31A), 0x1C)) {
        d = v25_CAC6;
        s = fv_0F94A + 0x31A;
        i = 0;
        do {
            *d = *s;
            d++;
            s++;
            i++;
        } while (i < 0x0E);
        if (v25_C3D0 == 2) {
            d = v25_CAD4;
            s = fv_0F94A + 0x328;
            i = 0;
            do {
                *d = *s;
                d++;
                s++;
                i++;
            } while (i < 0x0E);
        }
    }
#endif
}

/* Load the five stored bytes when their checksum is valid, otherwise use 0x80. */
extern uint8 v_FA9D;                     /* 0110C6: 0xFA9D */
extern uint8 v_FA9F;                     /* 0110C6: 0xFA9F */
extern uint8 v_FAA1;                     /* 0110C6: 0xFAA1 */
extern uint8 v_FAA3;                     /* 0110C6: 0xFAA3 */
extern uint8 v_FAA5;                     /* 0110C6: 0xFAA5 */
void f_27FB4(void) /* 0110C6: 0x27FB4 */
{
    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110AB
        ((far_uint16 *)REC_PTR)[0x3B] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x70), 6)) {
        {
            uint8 b;
            b = REC_PTR[0x70];
            v_FA9D = b;
            b = REC_PTR[0x71];
            v_FA9F = b;
            b = REC_PTR[0x72];
            v_FAA1 = b;
            b = REC_PTR[0x73];
            v_FAA3 = b;
            b = REC_PTR[0x74];
            v_FAA5 = b;
        }
#else
        ((far_uint16 *)REC_PTR)[0x3A] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x6E), 6)) {
        {
            uint8 b;
            b = REC_PTR[0x6E];
            v_FA9D = b;
            b = REC_PTR[0x6F];
            v_FA9F = b;
            b = REC_PTR[0x70];
            v_FAA1 = b;
            b = REC_PTR[0x71];
            v_FAA3 = b;
            b = REC_PTR[0x72];
            v_FAA5 = b;
        }
#endif
        return;
    }
    v_FAA5 = v_FAA3 = v_FAA1 = v_FA9F = v_FA9D = 0x80;
}

#if SW_GEN >= 0x0110C6
/* Load the stored record block of thirteen words when its checksum is valid,
 * otherwise clear it. */
extern void f_1BE7A(void);              /* 0110C6: 0x1BE7A */

void f_1BEB0(void) /* 0110C6: 0x1BEB0 */
{
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[0x17D] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + 0x2E0), 0x1A)) {
        w_E7DE = ((far_uint16 *)fv_0F94A)[0x170];
        w_E7E0 = ((far_uint16 *)fv_0F94A)[0x171];
        w_E7E2 = ((far_uint16 *)fv_0F94A)[0x172];
        w_E7E4 = ((far_uint16 *)fv_0F94A)[0x173];
        w_E7E6 = ((far_uint16 *)fv_0F94A)[0x174];
        w_E7E8 = ((far_uint16 *)fv_0F94A)[0x175];
        w_E7EA = ((far_uint16 *)fv_0F94A)[0x176];
        w_E7F0 = ((far_uint16 *)fv_0F94A)[0x177];
        w_E7F2 = ((far_uint16 *)fv_0F94A)[0x178];
        w_E7F4 = ((far_uint16 *)fv_0F94A)[0x179];
        w_E7F6 = ((far_uint16 *)fv_0F94A)[0x17A];
        w_E7FC = ((far_uint16 *)fv_0F94A)[0x17B];
        w_E7FE = ((far_uint16 *)fv_0F94A)[0x17C];
        return;
    }
    f_1BE7A();
}
#endif

/* Power-up load of the stored records and initial state. */
extern void flash_table_record_read(const far_uint8 *src);   /* 0110C6: 0x76354 */
extern void f_24BF6(void);              /* 0110C6: 0x24BF6 */
extern void f_13390(void);              /* 0110C6: 0x13390 */
extern void f_133FA(void);              /* 0110C6: 0x133FA */
extern void f_134AC(void);              /* 0110C6: 0x134AC */
extern void f_1FD2E(void);              /* 0110C6: 0x1FD2E */
extern void f_29C54(void);              /* 0110C6: 0x29C54 */
extern void f_2951A(void);              /* 0110C6: 0x2951A */
extern void f_2965A(far_uint8 *p);      /* 0110C6: 0x2965A */
extern void f_36C4C(void);              /* 0110C6: 0x36C4C */
extern void f_2DC24(void);              /* 0110C6: 0x2DC24 */
extern void f_2FBE4(void);              /* 0110C6: 0x2FBE4 */
extern void f_3871A(void);              /* 0110C6: 0x3871A */
extern void f_27FB4(void);              /* 0110C6: 0x27FB4 */
extern void f_31E3E(void);              /* 0110C6: 0x31E3E */
extern void f_321C0(void);              /* 0110C6: 0x321C0 */
extern void f_2B324(void);              /* 0110C6: 0x2B324 */
extern void f_3F3C0(void);              /* 0110C6: 0x3F3C0 */
extern void f_3775A(void);              /* 0110C6: 0x3775A */
extern void f_3AD1A(void);              /* 0110C6: 0x3AD1A */
extern void f_3F4E8(void);              /* 0110C6: 0x3F4E8 */
extern void f_1F04A(void);              /* 0110C6: 0x1F04A */
extern void f_326A6(void);              /* 0110C6: 0x326A6 */
extern void f_198B0(void);              /* 0110C6: 0x198B0 */
extern void f_348BA(void);              /* 0110C6: 0x348BA */
extern void f_7329C(void);              /* 0110C6: 0x7329C */
extern void f_73430(void);              /* 0110C6: 0x73430 */
extern void f_1D108(void);              /* 0110C6: 0x1D108 */
extern void f_3AE68(void);              /* 0110C6: 0x3AE68 */
extern void fmon_report_ee(uint16 m);   /* 0110C6: 0x2482C */
extern void f_1BB52(void);              /* 0110C6: 0x1BB52 */
extern void f_2A3E4(void);              /* 0110C6: 0x2A3E4 */
extern void f_1F64E(void);              /* 0110C6: 0x1F64E */
extern uint16 w_F766;                   /* 0110C6: 0xF766 */
extern uint16 w_E1DA;                   /* 0110C6: 0xE1DA */
extern uint8 v_F73B;                    /* 0110C6: 0xF73B */
extern uint16 w_FD40;                   /* 0110C6: 0xFD40 */
extern uint16 w_FD3C;                   /* 0110AD: 0xFD3C */
extern uint16 w_FD32;                   /* 011025: 0xFD32 */
extern uint16 w_FCB4;                   /* 0110C6: 0xFCB4 */
extern uint16 w_CF08;                   /* 0110C6: 0xCF08 */
extern uint8 v_C17E;                    /* 0110C6: 0xC17E */
extern uint8 v_C9B4;                    /* 0110C6: 0xC9B4 */
extern uint16 w_CFEA;                   /* 0110C6: 0xCFEA */
extern uint16 w_F72E;                   /* 0110C6: 0xF72E */
extern const uint8 c_5002C;              /* 0110C6: 0x5002C */
extern bit b_FD20_14, b_FD20_15, b_FD22_0, b_FD3C_0, b_FD8C_10, b_FD82_6;

#if SW_GEN >= 0x0110AB
#define RPTR REC_PTR
#define RPREV REC_PTR_PREV
#else
extern far_uint8 *fp_F94A;
extern far_uint8 *fp_F94E;
#define RPTR fp_F94A
#define RPREV fp_F94E
#endif
#define RSCAN REC_PTR_SCAN

void f_2A268(void) /* 0110C6: 0x2A268 */
{
    flash_table_record_read((const far_uint8 *)0x14003CUL);
    if (b_FD18_8) {
        RPTR = RSCAN;
    } else {
#if SW_GEN >= 0x0110AB
        RSCAN = (far_uint8 *)0x10010UL;
        RPTR = (far_uint8 *)0x10010UL;
#else
        RPTR = (far_uint8 *)0x10000UL;
#endif
    }
    RPREV = RPTR;
    f_24BF6();
    w_E1DA &= 0xFFEE;
    w_E1DA |= w_F766 & 0x1F;
    if (w_F766 & 0x0008)
        b_FD20_14 = 1;
    if (w_F766 & 0x0004)
        b_FD20_15 = 1;
    if (w_F766 & 0x0002)
        b_FD22_0 = 1;
    f_13390();
    if (b_FD04_4) {
        f_133FA();
        f_134AC();
        f_1FD2E();
        f_29C54();
        f_2951A();
        f_2965A(RPTR);
        f_36C4C();
        f_2DC24();
        f_2FBE4();
        f_3871A();
        f_27FB4();
        f_31E3E();
        f_321C0();
        f_2B324();
        f_3F3C0();
        f_3775A();
        f_3AD1A();
        f_3F4E8();
        f_1F04A();
        f_326A6();
        f_198B0();
        f_348BA();
        f_7329C();
#if SW_GEN >= 0x0110AB
        f_73430();
#endif
#if SW_GEN >= 0x0110C6
        f_1BEB0();
#endif
        f_1D108();
    }
    v_F73B = 5;
    f_3AE68();
    if (c_5002C != 0xA8)
        w_E1DA &= 0xFFFE;
    if (b_FD18_11)
        w_E1DA |= 0x4000;
    else
        w_E1DA &= 0xBFFF;
#if SW_GEN >= 0x0110AB
    w_FD40 = 0;
#else
    w_FD32 = 0;
#endif
    b_FD3C_0 = 1;
    w_CF08 = w_FCB4 & 0x03FF;
    v_C17E = (uint8)(w_CF08 >> 2);
    fmon_report_ee(0x601F);
    b_FD8C_10 = b_FD82_6;
    if (v_C9B4 & 0x20)
#if SW_GEN >= 0x0110C6
        w_CFEA &= 0xFBFF;
#elif SW_GEN >= 0x0110AB
        w_CFEA &= 0xFDFF;
#else
        w_CFEA &= 0xF7FF;
#endif
    w_F72E |= 0x1084;
    f_1BB52();
#if SW_GEN >= 0x0110AB
    f_2A3E4();
#endif
    f_1F64E();
}

#if SW_GEN >= 0x0110AB
extern far_uint8 *fp_F92C;
extern uint8 v_DFF1;
extern void f_28BD2(void);
extern void f_75BFC(void);

/* f_29330: when the tail of the flash record block is erased, recover the
 * stored identification words as f_29998 does, write the three stored
 * long words back into the block, and restart the ECU. */
void f_29330(void) /* 0110C6: 0x29330 */
{
    huge_uint16 *p;

    if (flash_count_ff_words((const far_uint16 *)(fp_F92C + 0x3D6), 12) != 0)
        return;
    f_28BD2();
    v_DFF1 = ~v_DFF1;
    f_75BFC();
    flash_unlock_key0 = 0x65;
    flash_unlock_key1 = 0xAC;
    flash_unlock_key2 = 0xCA;
    flash_unlock_key3 = 0x35;
    p = hv_03C04;
    if (p[0] == 0xFFFF && p[1] == 0xFFFF && p[2] == 0xFFFF) {
        w_F90C = 0xFFFF;
        w_F968 = w_F908;
        B(w_F968, 1) = ~B(w_F968, 1);
        w_F96A = w_F90A;
        B(w_F96A, 0) = ~B(w_F96A, 0);
        if ((uint16)~w_F906 == w_F968 || (uint16)~w_F906 == w_F96A)
            w_F968 = w_F906;
        else if ((uint16)~w_F90A == w_F908) {
            w_F968 = w_F908;
            B(w_F968, 0) = ~B(w_F968, 0);
        } else
            w_F90C = 0xAA55;
        if (w_F90C == 0xFFFF) {
            f_75DD0((far_uint8 *)p, &w_F968, 2);
            B(w_F968, 0) = ~B(w_F968, 0);
            f_75DD0((far_uint8 *)(p + 1), &w_F968, 2);
            w_F968 = ~w_F968;
            f_75DD0((far_uint8 *)(p + 2), &w_F968, 2);
            w_F90C = 0x55AA;
        }
    } else
        w_F90C = 0x55AA;
    f_75DD0((huge_uint8 *)(fp_F92C + 0x3D6), &yl_F900, 4);
    f_75DD0((huge_uint8 *)(fp_F92C + 0x3DA), &yl_E006, 4);
    f_75DD0((huge_uint8 *)(fp_F92C + 0x3DE), &w_C172, 4);
    flash_unlock_key0 = 0;
    flash_unlock_key1 = 0;
    flash_unlock_key2 = 0;
    flash_unlock_key3 = 0;
    _srst();
}
#endif

extern bit b_FD04_10, b_FD04_9, b_FD04_8;
extern uint8 v_E516;
#if SW_GEN >= 0x0110C6
#define F1324C_BYTE 0x2D0
#define F1324C_CK   0x169
#elif SW_GEN >= 0x0110AB
#define F1324C_BYTE 0x2C8
#define F1324C_CK   0x165
#else
#define F1324C_BYTE 0x338
#define F1324C_CK   0x19D
#endif

/* Check the stored record byte and its checksum, and select the record mode. */
void f_1324C(void) /* 0110C6: 0x1324C */
{
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[F1324C_CK] ==
        crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + F1324C_BYTE), 2)) {
        switch (REC_PTR[F1324C_BYTE]) {
        case 2:
            if (b_FD04_10)
                return;
            goto mode1;
        case 3:
            if (b_FD04_9)
                return;
            goto mode2;
    mode1:
        b_FD42_3 = 1;
        b_FD04_8 = 0;
        v_E516 = 1;
        return;
    mode2:
        b_FD42_3 = 1;
        b_FD04_8 = 0;
        v_E516 = 2;
        }
    }
}

#if SW_GEN >= 0x0110AB
#define LAM_REC_OFS 0x78
#define LAM_REC_W   0x3C
#else
#define LAM_REC_OFS 0x76
#define LAM_REC_W   0x3B
#endif

extern uint16 w_E206, w_E4B2, w_E4B4;
extern const uint16 c_487DE, c_487E0, c_487E4, c_487E6;

/* f_31E3E: restore lambda adaptation words from the flash record when valid,
 * otherwise reset them to neutral 0x8000. */
void f_31E3E(void) /* 0110C6: 0x31E3E */
{
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[LAM_REC_W + 5] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + LAM_REC_OFS), 10)) {
        if (((far_uint16 *)fv_0F94A)[LAM_REC_W] == 0xFFFF)
            w_E206 = w_E518 = 0x8000;
        else
            w_E206 = w_E518 = ((far_uint16 *)fv_0F94A)[LAM_REC_W];
        if (((far_uint16 *)fv_0F94A)[LAM_REC_W + 1] >= c_487E0 &&
            ((far_uint16 *)fv_0F94A)[LAM_REC_W + 1] <= c_487DE)
            w_E34A = w_E3C8 = ((far_uint16 *)fv_0F94A)[LAM_REC_W + 1];
        else {
            w_E34A = w_E3C8 = 0x8000;
            w_E206 = w_E518 = 0x8000;
        }
        if (((far_uint16 *)fv_0F94A)[LAM_REC_W + 2] >= c_487E6 &&
            ((far_uint16 *)fv_0F94A)[LAM_REC_W + 2] <= c_487E4)
            w_E350 = w_E3CA = ((far_uint16 *)fv_0F94A)[LAM_REC_W + 2];
        else
            w_E350 = w_E3CA = 0x8000;
        if (((far_uint16 *)fv_0F94A)[LAM_REC_W + 3] >= c_487E0 &&
            ((far_uint16 *)fv_0F94A)[LAM_REC_W + 3] <= c_487DE)
            w_E434 = w_E4B2 = ((far_uint16 *)fv_0F94A)[LAM_REC_W + 3];
        else
            w_E434 = w_E4B2 = 0x8000;
        if (((far_uint16 *)fv_0F94A)[LAM_REC_W + 4] >= c_487E6 &&
            ((far_uint16 *)fv_0F94A)[LAM_REC_W + 4] <= c_487E4)
            w_E43A = w_E4B4 = ((far_uint16 *)fv_0F94A)[LAM_REC_W + 4];
        else
            w_E43A = w_E4B4 = 0x8000;
    } else {
        w_E206 = w_E518 = 0x8000;
        w_E34A = w_E350 = w_E3C8 = w_E3CA = 0x8000;
        w_E434 = w_E43A = w_E4B2 = w_E4B4 = 0x8000;
    }
}

#if SW_GEN >= 0x0110C6
#define F321C0_OFS 0x24A
#define F321C0_W   0x125
#else
#if SW_GEN >= 0x0110AB
#define F321C0_OFS 0x242
#define F321C0_W   0x121
#else
#define F321C0_OFS 0x300
#define F321C0_W   0x180
extern uint32 dw25_E22A, dw25_E2FC;
#endif
#endif

/* f_321C0: restore post-cat lambda trim words from the flash record when valid,
 * clamping signed trims to [c_00E8, c_00E6], otherwise reset to defaults. */
void f_321C0(void) /* 0110C6: 0x321C0 */
{
#if SW_GEN >= 0x0110AB
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[F321C0_W + 6] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F321C0_OFS), 12)) {
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 2] == 0xFFFF)
            w_E3B8 = 0;
        else {
            w_E3B8 = ((far_uint16 *)fv_0F94A)[F321C0_W + 2];
            if (w_E3B8 > c_00E6)
                w_E3B8 = c_00E6;
            else if (w_E3B8 < c_00E8)
                w_E3B8 = c_00E8;
        }
        if (((far_uint16 *)fv_0F94A)[F321C0_W] == 0xFFFF)
            w_E3DA = 0;
        else
            w_E3DA = ((far_uint16 *)fv_0F94A)[F321C0_W];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 4] == 0xFFFF)
            w_E3C2 = 0xFFFF;
        else
            w_E3C2 = ((far_uint16 *)fv_0F94A)[F321C0_W + 4];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 5] == 0xFFFF)
            w_E4AC = 0xFFFF;
        else
            w_E4AC = ((far_uint16 *)fv_0F94A)[F321C0_W + 5];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 3] == 0xFFFF)
            w_E4A2 = 0;
        else {
            w_E4A2 = ((far_uint16 *)fv_0F94A)[F321C0_W + 3];
            if (w_E4A2 > c_00E6)
                w_E4A2 = c_00E6;
            else if (w_E4A2 < c_00E8)
                w_E4A2 = c_00E8;
        }
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 1] == 0xFFFF)
            w_E4C4 = 0;
        else
            w_E4C4 = ((far_uint16 *)fv_0F94A)[F321C0_W + 1];
    } else {
        w_E3B8 = 0;
        w_E3DA = 0;
        w_E3C2 = 0xFFFF;
        w_E4A2 = 0;
        w_E4C4 = 0;
        w_E4AC = 0xFFFF;
    }
#else
    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)fv_0F94A)[F321C0_W + 8] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + F321C0_OFS), 16)) {
        if (((far_uint32 *)fv_0F94A)[0xC1] == 0xFFFFFFFFUL)
            dw25_E22A = 0;
        else
            dw25_E22A = ((far_uint32 *)fv_0F94A)[0xC1];
        if (((far_uint16 *)fv_0F94A)[F321C0_W] == 0xFFFF)
            w_E3DA = 0;
        else
            w_E3DA = ((far_uint16 *)fv_0F94A)[F321C0_W];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 6] == 0xFFFF)
            w_E3C2 = 0xFFFF;
        else
            w_E3C2 = ((far_uint16 *)fv_0F94A)[F321C0_W + 6];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 7] == 0xFFFF)
            w_E4AC = 0xFFFF;
        else
            w_E4AC = ((far_uint16 *)fv_0F94A)[F321C0_W + 7];
        if (((far_uint32 *)fv_0F94A)[0xC2] == 0xFFFFFFFFUL)
            dw25_E2FC = 0;
        else
            dw25_E2FC = ((far_uint32 *)fv_0F94A)[0xC2];
        if (((far_uint16 *)fv_0F94A)[F321C0_W + 1] == 0xFFFF)
            w_E4C4 = 0;
        else
            w_E4C4 = ((far_uint16 *)fv_0F94A)[F321C0_W + 1];
    } else {
        dw25_E22A = 0;
        w_E3DA = 0;
        w_E3C2 = 0xFFFF;
        dw25_E2FC = 0;
        w_E4C4 = 0;
        w_E4AC = 0xFFFF;
    }
#endif
}

/* f_3775A: reload stored adaptation values from the flash record when valid. */
extern uint8 v_DFEC, v_DFED, v_DFEE, v_DFEF, v_DFF0;
void f_3775A(void) /* 0110C6: 0x3775A */
{
    if (w_DFEA != 0xA5C7) {
        if (!b_FD18_8 || b_FD18_10 ||
#if SW_GEN >= 0x0110C6
            ((far_uint16 *)REC_PTR)[0x11B] != crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x22A), 12)
#elif SW_GEN >= 0x0110AB
            ((far_uint16 *)REC_PTR)[0x119] != crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x226), 12)
#else
            ((far_uint16 *)REC_PTR)[0x178] != crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x2E4), 12)
#endif
            ) {
            v_DFED = 0;
            v_DFEC = 0;
            w_DFE4 = 0;
            v_DFEF = 0;
            v_DFEE = 0;
            w_DFE6 = 0;
            v_DFF0 = 0;
            w_DFE8 = 0;
            return;
        }
#if SW_GEN >= 0x0110C6
        v_DFED = REC_PTR[0x22B];
        v_DFEC = REC_PTR[0x22A];
        w_DFE4 = ((far_uint16 *)REC_PTR)[0x118];
        v_DFEF = REC_PTR[0x22D];
        v_DFEE = REC_PTR[0x22C];
        w_DFE6 = ((far_uint16 *)REC_PTR)[0x119];
        v_DFF0 = REC_PTR[0x22E];
        w_DFE8 = ((far_uint16 *)REC_PTR)[0x11A];
#elif SW_GEN >= 0x0110AB
        v_DFED = REC_PTR[0x227];
        v_DFEC = REC_PTR[0x226];
        w_DFE4 = ((far_uint16 *)REC_PTR)[0x116];
        v_DFEF = REC_PTR[0x229];
        v_DFEE = REC_PTR[0x228];
        w_DFE6 = ((far_uint16 *)REC_PTR)[0x117];
        v_DFF0 = REC_PTR[0x22A];
        w_DFE8 = ((far_uint16 *)REC_PTR)[0x118];
#else
        v_DFED = REC_PTR[0x2E5];
        v_DFEC = REC_PTR[0x2E4];
        w_DFE4 = ((far_uint16 *)REC_PTR)[0x175];
        v_DFEF = REC_PTR[0x2E7];
        v_DFEE = REC_PTR[0x2E6];
        w_DFE6 = ((far_uint16 *)REC_PTR)[0x176];
        v_DFF0 = REC_PTR[0x2E8];
        w_DFE8 = ((far_uint16 *)REC_PTR)[0x177];
#endif
    }
}

#if SW_GEN >= 0x0110AB
#define KNK_REC_OFS 0x18
#define KNK_REC_CRC 0x2D
extern uint16 w_FA98;
#else
#define KNK_REC_OFS 0x16
#define KNK_REC_CRC 0x2C
extern sint8 v_CAFC;
#endif
extern uint8 v_C486[], v_51000[];

/* f_2FBE4: restore 6x64 knock adaptation table from flash record when valid,
 * clamping entries to 0x80, otherwise reset table to 0x80 and counter to 0. */
void f_2FBE4(void) /* 0110C6: 0x2FBE4 */
{
    uint16 cyl;
    uint8 i;
    uint8 b;

    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[KNK_REC_CRC] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + KNK_REC_OFS), 0x42)) {
        for (i = 0; i < 0x40; i++) {
            b = (REC_PTR + KNK_REC_OFS)[i];
            for (cyl = 0; cyl < 6; cyl++) {
                if (b <= 0x80) {
                    v_C486[i + (cyl << 6)] = b;
                    v_51000[i + (cyl << 6)] = b;
                } else {
                    v_C486[i + (cyl << 6)] = 0x80;
                    v_51000[i + (cyl << 6)] = 0x80;
                }
            }
        }
#if SW_GEN >= 0x0110AB
        w_FA98 = ((far_uint16 *)REC_PTR)[0x2C];
#else
        if (((far_sint8 *)REC_PTR)[0x56] <= 0)
            v_CAFC = ((far_sint8 *)REC_PTR)[0x56];
        else
            v_CAFC = 0;
#endif
    } else {
        for (i = 0; i < 0x40; i++) {
            for (cyl = 0; cyl < 6; cyl++) {
                v_C486[i + (cyl << 6)] = 0x80;
                v_51000[i + (cyl << 6)] = 0x80;
            }
        }
#if SW_GEN >= 0x0110AB
        w_FA98 = 0;
#else
        v_CAFC = 0;
#endif
    }
}

#if SW_GEN >= 0x0110AB
extern uint8 v_D042, v_D1B0, v_D043, v_D1B1, v_51180[], v_51186[];
extern uint16 w_D06C, w_D1DA, w_D074, w_D1E2;
extern const uint8 c_4830A, c_4830B;

void f_2DC24(void) /* 0110C6: 0x2DC24 */
{
    uint8 i;

    if (b_FD18_8 && !b_FD18_10 &&
#if SW_GEN >= 0x0110C6
        ((far_uint16 *)REC_PTR)[0x10A] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x200), 0x14)
#else
        ((far_uint16 *)REC_PTR)[0x108] == crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1FC), 0x14)
#endif
        ) {
#if SW_GEN >= 0x0110C6
        w_D042 = ((far_uint16 *)REC_PTR)[0x100];
        v_D06D = REC_PTR[0x204];
#else
        w_D042 = ((far_uint16 *)REC_PTR)[0xFE];
        v_D06D = REC_PTR[0x200];
#endif
        for (i = 0; i < 6; i++) {
#if SW_GEN >= 0x0110C6
            v_D1A3[i] = v_51180[i] = (REC_PTR + 0x206)[i];
#else
            v_D1A3[i] = v_51180[i] = (REC_PTR + 0x202)[i];
#endif
        }
#if SW_GEN >= 0x0110C6
        if (REC_PTR[0x212] == 1)
#else
        if (REC_PTR[0x20E] == 1)
#endif
            b_FD16_1 = 1;
        else
            b_FD16_1 = 0;
#if SW_GEN >= 0x0110C6
        w_D1B0 = ((far_uint16 *)REC_PTR)[0x101];
        v_D1DB = REC_PTR[0x205];
#else
        w_D1B0 = ((far_uint16 *)REC_PTR)[0xFF];
        v_D1DB = REC_PTR[0x201];
#endif
        for (i = 0; i < 6; i++) {
#if SW_GEN >= 0x0110C6
            v_D311[i] = v_51186[i] = (REC_PTR + 0x20C)[i];
#else
            v_D311[i] = v_51186[i] = (REC_PTR + 0x208)[i];
#endif
        }
#if SW_GEN >= 0x0110C6
        if (REC_PTR[0x213] == 1)
#else
        if (REC_PTR[0x20F] == 1)
#endif
            b_FD16_2 = 1;
        else
            b_FD16_2 = 0;
    } else {
        v_D043 = c_4830B;
        v_D042 = 0;
        w_D06C = 0;
        for (i = 0; i < 6; i++) {
            v_D1A3[i] = v_51180[i] = 0x80;
        }
        b_FD16_1 = 0;
        v_D1B1 = c_4830A;
        v_D1B0 = 0;
        w_D1DA = 0;
        for (i = 0; i < 6; i++) {
            v_D311[i] = v_51186[i] = 0x80;
        }
        b_FD16_2 = 0;
    }
    w_D074 = c_4830B - (uint16)v_D043;
    w_D1E2 = c_4830A - (uint16)v_D1B1;
}
#else
extern uint8  v25_C42C, v25_C42D, v25_C54F, v25_C681[];
extern uint8  v25_C68C, v25_C68D, v25_C7AF, v25_C8E1[];
extern uint8  v25_51180[], v25_51186[], v25_511C6[];
extern uint8  v25_51206[], v25_5120C[], v25_5124C[];
extern uint16 w25_C42C, w25_C44A[], w25_C4CA[], w25_C54E, w25_C55A;
extern uint16 w25_C68C, w25_C6AA[], w25_C72A[], w25_C7AE, w25_C7BA;
extern const uint8 c25_482E0, c25_482E1;

void f_2DC24(void) /* 0110C6: 0x2DC24 */
{
    uint8 i;
    uint8 j;

    if (b_FD18_8 && !b_FD18_10 &&
        ((far_uint16 *)REC_PTR)[0x167] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(REC_PTR + 0x1BC), 0x112)) {
        w25_C42C = ((far_uint16 *)REC_PTR)[0xDE];
        v25_C54F = REC_PTR[0x1C0];
        for (i = 0; i < 6; i++) {
            v25_C681[i] = v25_51180[i] = (REC_PTR + 0x242)[i];
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C44A[j + (i << 3)] = (uint16)(REC_PTR + 0x202)[i + (j << 3)] << 8;
                v25_511C6[j + (i << 3)] = (REC_PTR + 0x202)[i + (j << 3)];
                w25_C4CA[j + (i << 3)] = (uint16)(REC_PTR + 0x1C2)[i + (j << 3)] << 8;
                v25_51186[j + (i << 3)] = (REC_PTR + 0x1C2)[i + (j << 3)];
            }
        }
        w25_C68C = ((far_uint16 *)REC_PTR)[0xDF];
        v25_C7AF = REC_PTR[0x1C1];
        for (i = 0; i < 6; i++) {
            v25_C8E1[i] = v25_51206[i] = (REC_PTR + 0x248)[i];
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C6AA[j + (i << 3)] = (uint16)(REC_PTR + 0x28E)[i + (j << 3)] << 8;
                v25_5124C[j + (i << 3)] = (REC_PTR + 0x28E)[i + (j << 3)];
                w25_C72A[j + (i << 3)] = (uint16)(REC_PTR + 0x24E)[i + (j << 3)] << 8;
                v25_5120C[j + (i << 3)] = (REC_PTR + 0x24E)[i + (j << 3)];
            }
        }
    } else {
        v25_C42D = c25_482E1;
        v25_C42C = 0;
        w25_C54E = 0;
        for (i = 0; i < 6; i++) {
            v25_C681[i] = v25_51180[i] = 0x80;
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C44A[j + (i << 3)] = 0x8000;
                v25_511C6[i + (j << 3)] = 0x80;
                w25_C4CA[j + (i << 3)] = 0x8000;
                v25_51186[i + (j << 3)] = 0x80;
            }
        }
        v25_C68D = c25_482E0;
        v25_C68C = 0;
        w25_C7AE = 0;
        for (i = 0; i < 6; i++) {
            v25_C8E1[i] = v25_51206[i] = 0x80;
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C6AA[j + (i << 3)] = 0x8000;
                v25_5124C[i + (j << 3)] = 0x80;
                w25_C72A[j + (i << 3)] = 0x8000;
                v25_5120C[i + (j << 3)] = 0x80;
            }
        }
    }
    w25_C55A = c25_482E1 - (uint16)v25_C42D;
    w25_C7BA = c25_482E0 - (uint16)v25_C68D;
}
#endif

/* Validate EEPROM rolling counter bytes and compare against XRAM mirror bytes. */
extern bit b_FD36_0;
extern bit b_FD1E_2, b_FD1E_5;
extern uint8 v_E00C;
extern uint8 v_DFF2, v_DFF3, v_DFF4, v_DFF5, v_DFF6, v_DFF7, v_DFF8, v_DFF9, v_DFFA;

void f_29C54(void) /* 0110C6: 0x29C54 */
{
    b_FD36_0 = 0;
    if (fv_0F94A[6] + 1 == fv_0F94A[7] || fv_0F94A[6] + 2 == fv_0F94A[8]) {
        v_E00C = fv_0F94A[6];
        b_FD36_0 = 1;
    } else if (fv_0F94A[7] + 1 == fv_0F94A[8]) {
        v_E00C = fv_0F94A[7] - 1;
        b_FD36_0 = 1;
    } else {
        v_E00C = 0;
    }
    if (!b_FD36_0 || v_E00C != v_DFF2 ||
        (v_E00C ^ 1) != v_DFF3 ||
        (v_E00C ^ 2) != v_DFF4 ||
        (v_E00C ^ 4) != v_DFF5 ||
        (v_E00C ^ 8) != v_DFF6 ||
        (v_E00C ^ 0x10) != v_DFF7 ||
        (v_E00C ^ 0x20) != v_DFF8 ||
        (v_E00C ^ 0x40) != v_DFF9 ||
        (v_E00C ^ 0x80) != v_DFFA) {
        b_FD1E_2 = 1;
        b_FD1E_5 = 1;
    }
}
