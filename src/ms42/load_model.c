/* load_model.c - Intake manifold pressure / air-mass load model and cam-phase interpolation (f_3632C). */
#include "ms42.h"

extern bit b_FD02_9;
extern bit b_FD06_11, b_FD06_12, b_FD06_13;
extern bit b_FD08_1, b_FD08_2;
extern bit b_FD3C_4;
extern bit b_FD3E_0, b_FD3E_2;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD7E_8;

extern uint16 w_FD3E;
extern uint16 w_FA12[];
extern uint16 w_FA22, w_FA28, w_FA2A, w_FA2C, w_FA2E;
extern volatile uint16 w_FA26;
extern uint16 w_FA30, w_FA32, w_FA34, w_FA38, w_FA3A, w_FA3C;
extern volatile uint16 w_FA3E;
extern uint8  v_FA3F;
extern uint16 w_FA40, w_FA42;
extern uint16 w_FA44;
extern uint8  v_FA45;
extern uint16 w_FA46, w_FA48, w_FA4A, w_FA4C;
extern uint8  v_FA4E, v_FA4F;
extern uint16 w_FA50, w_FA52;
extern sint16 s_FA56, s_FA58;
extern uint16 w_FAB6;
extern uint16 w_F986;
extern sint16 s_E204;
extern uint16 w_E110;
extern uint16 w_E064, w_E066, w_E068, w_E06A, w_E06C;
extern sint16 s_E070;
extern uint8  v_C425, v_C428, v_C42E, v_C431, v_C435, v_C436, v_C437, v_C438, v_C439;

extern const uint8  c_482AB, c_482AC, c_482BD;
extern const uint16 c_4867E, c_48682, c_4869E, c_486A0;
extern const uint8  c_48930[], c_48A3E[], c_48A4F[], c_48A56[], c_48A7B[];
extern const uint8  c_48AAE[], c_48ABB[], c_48AC2[], c_48BBA[], c_48BC1[];
extern const uint8  c_48E88[], c_48E8F[], c_48F04[];
extern const uint16 c_49238[], c_49276[];
extern const uint16 c_49E28[], c_4A028[], c_4A07C[];
extern const uint16 c_4A088[], c_4A148[], c_4A208[], c_4A2C8[];
extern const uint16 c_4A388[], c_4A448[], c_4A508[], c_4A5C8[];
extern const uint16 c_4CADA[], c_4CB22[];
extern const uint8  c_4D1CE[], c_4D4A7[], c_4D52F[], c_4D59F[];
extern const sint16 c_4F834[], c_4F83C[];

extern uint16 f_60174(uint16 a, sint16 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint8  f_603AA(uint16 a, uint16 b);
extern sint16 f_603DE(uint16 a, sint16 b, uint16 c);
extern sint16 f_604AE(sint16 a, uint16 b);
extern uint16 f_605F6(uint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern void   f_60882(uint16 tab, uint16 x);
extern void   f_608CA(uint16 tab, uint8 y);
extern void   f_60916(uint16 tab, uint16 x);
extern void   f_6095A(uint16 tab, uint16 y);
extern uint8  f_609A4(uint16 tab);
extern uint16 f_609D8(uint16 tab);
extern uint8  f_60A0C(uint16 tab);
extern uint16 f_60AA4(uint16 tab);
extern void   f_60B40(uint16 tab, uint8 x);
extern sint16 f_60C38(uint16 tab);

#define INTERP_MAP(m_lo, m_hi)     (w_FA44 = f_601AE(         f_605F6(f_60AA4((uint16)(m_hi)), v_FA4E * v_C436),         f_605F6(f_60AA4((uint16)(m_lo)), (0xFF - v_FA4E) * v_C436)))

void f_3632C(void) /* 0110C6: 0x3632C */
{
    uint16 t;
    uint16 prev_load;

    prev_load = w_FA44;
    if (b_FD06_12) {
        w_FA3E = w_FA52;
        w_FA48 = f_60362(w_FA3E, w_FA22, 0x8000U) >> 1;
    } else {
        w_FA3E = w_FA26;
        w_FA48 = w_FA4A;
    }
    w_FA50 = (uint16)f_601CC(w_FA48, f_60362(w_FA44, w_FA22, 0x8000U) >> 1);

    f_60882((uint16)c_48E88, v_C42E);
    f_608CA((uint16)c_48E8F, v_FA3F);
    if (s_E204 >= 0)
        t = f_60AA4((uint16)c_4CADA);
    else
        t = f_60AA4((uint16)c_4CB22);

    s_E070 = f_604AE(f_603DE(((uint16)v_C425 + 0x012C) << 6, (sint16)w_FA50, t),
                     w_FA12[v_C428] << v_C431);
#if SW_GEN >= 0x0110AB
    w_E06C = w_E06A;
    w_E06A = w_E068;
    w_E068 = w_E066;
    w_E066 = w_E064;
#endif
    w_E064 = f_60174(w_E064, s_E070);
#if SW_GEN >= 0x0110AB
#if SW_GEN >= 0x0110C6
    s_FA58 = s_FA56;
#endif
    if (!b_FD02_9)
        s_FA56 = f_601CC(w_E064 >> 1, w_E06C >> 1);
    else
        s_FA56 = f_601CC(w_E064 >> 1, w_E068 >> 1);
#if SW_GEN >= 0x0110C6
    if (s_FA56 < s_FA58)
        b_FD06_13 = 1;
    else
        b_FD06_13 = 0;
#endif

    f_60B40((uint16)c_48F04, v_C42E);
    if (f_60C38((uint16)c_4F83C) < s_FA56)
        b_FD08_1 = 1;
    else
        b_FD08_1 = 0;
    if (f_60C38((uint16)c_4F834) < s_FA56)
        b_FD08_2 = 1;
    else
        b_FD08_2 = 0;
#endif

    f_60916((uint16)c_49276, w_E064);
    f_608CA((uint16)c_48AAE, v_C42E);
    switch (v_FA4F) {
    case 1: INTERP_MAP(c_4A088, c_4A148); break;
    case 2: INTERP_MAP(c_4A148, c_4A208); break;
    case 3: INTERP_MAP(c_4A208, c_4A2C8); break;
    case 4: INTERP_MAP(c_4A2C8, c_4A388); break;
    case 5: INTERP_MAP(c_4A388, c_4A448); break;
    case 6: INTERP_MAP(c_4A448, c_4A508); break;
    case 7: INTERP_MAP(c_4A508, c_4A5C8); break;
    case 8: w_FA44 = f_605F6(f_60AA4((uint16)c_4A5C8), (uint16)v_C436 << 8); break;
    }

    w_FA4C = f_60362(w_FA44, w_FA22, 0x8000U) >> 1;
    v_C438 = f_603AA(w_E064, w_FA38);
    v_C439 = f_603AA(f_60220((uint16)v_C438 + w_FA3C, 0x0100U), w_FA3C);
    f_60882((uint16)c_48A7B, v_C439);
    w_FA3A = f_609D8((uint16)c_4A07C);
    w_FA2E = f_60362(w_E110, w_FA3A, w_FA22);
    if (!b_FD5C_3 || !b_FD5C_2) {
        f_60882((uint16)c_48A3E, v_C42E);
        f_6095A((uint16)c_49238, w_FAB6);
        t = f_60AA4((uint16)c_49E28);
    } else {
        f_60882((uint16)c_48A4F, v_C42E);
        t = (uint16)f_609A4((uint16)c_4D4A7) << 8;
    }
    w_FA52 = f_6034A(f_601AE(t, w_FA2E) >> 1, (uint16)v_C435 << 8);

    f_60882((uint16)c_48930, w_FA52 >> 8);
    v_C437 = (uint8)(f_60174(w_FA52,
        f_604AE(f_601CC(w_FA3E, w_FA52), (uint16)f_609A4((uint16)c_4D1CE) << 8)) >> 8);
    if (b_FD3C_4) {
        t = c_482BD;
    } else {
        f_60882((uint16)c_48BBA, v_C42E);
        f_608CA((uint16)c_48BC1, v_C437);
        t = f_60A0C((uint16)c_4D59F);
    }
    w_FA46 = f_6075C(w_FA46, (uint16)v_C437 << 8, t << 8);
    if (b_FD06_12)
        w_FA48 = f_60362(w_FA52, w_FA22, 0x8000U) >> 1;

#if SW_GEN >= 0x0110AD
    if (!b_FD06_12 && !b_FD3E_2 && !b_FD3E_0) {
#else
    if (!b_FD06_12) {
#endif
        f_60882((uint16)c_48ABB, v_C42E);
        f_608CA((uint16)c_48AC2, v_FA3F);
        w_FA2A = f_6075C(w_FA2A, w_FA3E, (uint16)f_60A0C((uint16)c_4D52F) << 8);
        if (f_60220(w_FA2A, w_FA44) > c_4869E)
            b_FD06_11 = 1;
        else if (f_60220(w_FA2A, w_FA44) < c_486A0)
            b_FD06_11 = 0;
        if (b_FD06_11)
            w_FA28 = w_FA2A;
        else
            w_FA28 = w_FA44;
    } else {
        w_FA2A = w_FA44;
        w_FA28 = w_FA44;
        b_FD06_11 = 0;
    }

    w_FA2C = f_60204(w_FA44, prev_load);
    f_60882((uint16)c_48A56, v_FA45);
    if (f_609D8((uint16)c_4A028) < w_FA2C && w_F986 < c_4867E) {
        w_F986 = c_4867E;
        b_FD7E_8 = 1;
    }

    if (f_601AE(w_FA30, c_48682) < w_FA44 || (w_FD3E & 0x2810U)) {
        w_FA40 = w_FA44;
    } else {
        w_FA40 = f_6075C(w_FA40, w_FA44, (uint16)c_482AB << 8);
        t = f_60220(w_FA44, c_482AC);
        if (t > w_FA40)
            w_FA40 = t;
    }

    w_FA30 = w_FA32;
    w_FA32 = w_FA34;
    w_FA34 = w_FA44;
    w_FA42 = f_60220(w_FA40, w_FA3E);
}
