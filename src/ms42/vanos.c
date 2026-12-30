/* vanos.c - MS42 VANOS and after-start timer initialization. */
#include "ms42.h"
#include "protos.h"

extern bit b_FD04_5;
extern void f_7099C(void);              /* 0110C6: 0x7099C */

extern const uint8 c_480A3, c_480A4, c_480A5, c_480A6, c_480A7, c_480A8;
extern const uint8 c_48092, c_48093, c_48094, c_48095, c_48096, c_48097, c_48098;
extern const uint8 c_48099, c_4809A, c_4809B, c_4809C, c_4809D, c_4809E, c_4809F;
extern const uint8 c_480A0, c_480A1, c_480A2;

extern uint8 v_E5CC, v_E5CD, v_E5CE, v_E5CF, v_E5D0, v_E5D1;
extern uint8 v_E5BB, v_E5BC, v_E5BD, v_E5BE, v_E5BF, v_E5C0, v_E5C1, v_E5C2;
extern uint8 v_E5C3, v_E5C4, v_E5C5, v_E5C6, v_E5C7, v_E5C8, v_E5C9, v_E5CA, v_E5CB;

/* Load after-start timers and setpoints from calibration unless b_FD04_5 is set
 * (counterpart of MS43 vanos_ti_as_timer_init). */
void f_134AC(void) /* 0110C6: 0x134AC */
{
    if (!b_FD04_5) {
        v_E5CC = c_480A3;
        v_E5CD = c_480A4;
        v_E5CE = c_480A5;
        v_E5CF = c_480A6;
        v_E5D0 = c_480A7;
        v_E5D1 = c_480A8;
        v_E5BB = c_48092;
        v_E5BE = c_48095;
        v_E5BD = c_48094;
        v_E5BC = c_48093;
        v_E5BF = c_48096;
        v_E5C2 = c_48099;
        v_E5C3 = c_4809A;
        v_E5C0 = c_48097;
        v_E5C1 = c_48098;
        v_E5C4 = c_4809B;
        v_E5C5 = c_4809C;
        v_E5C6 = c_4809D;
        v_E5C7 = c_4809E;
        v_E5C8 = c_4809F;
        v_E5C9 = c_480A0;
        v_E5CA = c_480A1;
        v_E5CB = c_480A2;
    }
    f_7099C();
}

struct vls_ini {
    uint8 pad00[0x24];
    uint16 w24;
    uint16 w26;
    uint8 pad28[VLS_INI_RA_OFS - 0x28];
    uint8 bB9;
    uint8 bBA;
};

extern const uint8 c_48415, c_48416, c_48412;
extern uint8 f_6019E(uint8 a, uint8 b);                     /* 0110C6: 0x6019E */
extern uint8 f_601F8(uint8 a, uint8 b);                     /* 0110C6: 0x601F8 */

/* Initialise rear O2 sensor switching thresholds for one channel
 * (counterpart of MS43 vls_ini_check). */
void f_327C2(struct vls_ini *p) /* 0110C6: 0x327C2 */
{
    p->w24 = (uint16)c_48415 << 8;
    p->w26 = (uint16)c_48416 << 8;
    p->bB9 = f_6019E(((uint8 *)p)[0x27], c_48412);
    p->bBA = f_601F8(((uint8 *)p)[0x25], c_48412);
}

extern bit b_FD84_3, b_FD2A_7, b_FD14_11;
extern uint32 vl_FB7A;                   /* 0110C6: 0xFB7A */
extern uint32 vl_D1B8;                  /* 0110C6: 0xD1B8 */
extern uint16 w_FB76;                   /* 0110C6: 0xFB76 */
extern uint16 w_FB78;                   /* 0110C6: 0xFB78 */
extern uint16 w_D1D6;                   /* 0110C6: 0xD1D6 */
extern volatile uint8 v_E52F;           /* 0110C6: 0xE52F */
extern uint8 v_D1FF;                    /* 0110C6: 0xD1FF */
extern const uint8 c_4830A;             /* 0110C6: 0x4830A */


/* Compute exhaust VANOS target angle step
 * (counterpart of MS43 vanos_exhaust_target_step). */
void f_74984(void) /* 0110C6: 0x74984 */
{
    uint16 x;
    if (!b_FD84_3) {
        if (b_FD2A_7) {
            vl_D1B8 = vl_FB7A;
            x = sub_u16_sat(w_D1D6, ((uint16)v_E52F << 4) + (div_frac_u16_sat(w_FB76, w_FB78) >> 12));
            if (x > 0x03C0)
                x -= 0x03C0;
            if (x > 0x00FF)
                v_D1FF = 0xFF;
            else
                v_D1FF = (uint8)x;
            b_FD14_11 = 1;
        }
    } else {
        v_D1FF = c_4830A;
    }
}

/* VANOS target correction: builds the correction byte and filters it into the stored word. */
extern void f_60916(uint16 tab, uint16 x);                   /* 0110C6: 0x60916 */
extern uint8 f_609A4(uint16 curve);                          /* 0110C6: 0x609A4 */
extern void f_60882(uint16 tab, uint8 x);                    /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tab, uint8 y);                    /* 0110C6: 0x608CA */
extern uint8 f_60A0C(uint16 map);                            /* 0110C6: 0x60A0C */
extern uint16 f_60174(uint16 a, uint16 b);                   /* 0110C6: 0x60174 */
extern void f_60B90(uint16 tab, uint16 x);                   /* 0110C6: 0x60B90 */
extern uint16 f_60BEA(uint16 a);                             /* 0110C6: 0x60BEA */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);         /* 0110C6: 0x6075C */
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_5, b_FD16_11;
extern uint16 w_FA48, w_CE88;
extern uint8 v_C427, v_C32D, v_CE89;
extern sint8 v_C37A;
extern const uint8 c_494EA[], c_4DEEB[], c_4839C, c_488AC[], c_488B3[], c_4CEC6[], c_4CBB6[], c_4CB96[];

void f_16414(void) /* 0110C6: 0x16414 */
{
    uint16 r;

    if (!b_FD3C_0 && !b_FD3C_1) {
    b_FD16_11 = 1;
    if (!b_FD3C_5) {
        f_60916((uint16)c_494EA, w_FA48);
        r = f_609A4((uint16)c_4DEEB);
    } else
        r = c_4839C;
    f_60882((uint16)c_488AC, v_C427);
    f_608CA((uint16)c_488B3, (uint8)(v_C37A + 0x80));
    r = f_60174(r, f_60A0C((uint16)c_4CEC6) - 8);
    if (r > 0xFF)
        v_C32D = 0xFF;
    else
        v_C32D = r;
    f_60B90((uint16)c_494EA, w_FA48);
    if (v_C32D > v_CE89)
        r = f_60BEA((uint16)c_4CBB6);
    else
        r = f_60BEA((uint16)c_4CB96);
    w_CE88 = f_6075C(w_CE88, (uint16)v_C32D << 8, r);
    }
}
