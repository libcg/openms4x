/*
 * ds2_adapt.c - MS42 DS2 service 0x43 adaptation-reset handler (f_1CD70)
 */
#include "ms42.h"

extern uint8  v_F7A1, v_F7A2, v_F81F, v_F820;
extern uint8  v_C486[];
extern uint8  v_C932, v_C93C;
extern uint8  v_CE6A, v_CE6E, v_CE6F, v_CE73, v_CE76;
extern uint8  v_D042, v_D043, v_D1B0, v_D1B1;
extern uint8  v_D1A3[], v_D311[];
extern uint8  v_DFE3, v_FA9D, v_FA9F, v_FAA1, v_FAA3, v_FAA5, v_FAF8;
extern uint8  v_51180[], v_51186[];

extern uint16 w_CFE8, w_CFEA;
extern uint16 w_D042, w_D06C, w_D1B0, w_D1DA;
extern uint16 w_E06E, w_E0BC, w_E0BE, w_E0C4, w_E0C6;
extern volatile uint16 w_E0C0, w_E0C2, w_E0E2, w_E0E4;
extern uint16 w_E0DE, w_E0E0, w_E0EC, w_E0FE;
extern uint16 w_E148, w_E14A, w_E14C, w_E166;
extern uint16 w_E2F2, w_E2F8, w_E2FA, w_E2FC, w_E2FE, w_E300;
extern uint16 w_E34A, w_E350, w_E3B8, w_E3C8, w_E3CA;
extern uint16 w_E434, w_E43A, w_E4A2, w_E4B2, w_E4B4;
extern uint16 w_FA36, w_FA98;

extern const uint8  c_4830A, c_4830B;
extern const uint8  c_52598[];
extern const uint16 c_48478, c_48490, c_48658, c_486B0, c_486B2, c_486FC, c_48704, c_48706;

#if SW_GEN < 0x0110AB
extern uint8  v25_CA7F, v25_CA83, v25_CA87, v25_CA8A, v25_CAFC;
extern uint8  v25_C42C, v25_C68C;
extern uint8  v25_C681[], v25_C8E1[];
extern uint8  v25_51186[], v25_511C6[], v25_51206[], v25_5120C[], v25_5124C[];
extern uint16 w25_C42C, w25_C54E, w25_C68C, w25_C7AE;
extern uint16 w25_C44A[], w25_C4CA[], w25_C6AA[], w25_C72A[];
extern uint16 w25_E22C, w25_E2FE;
extern const uint16 c25_4842C, c25_48568;
#endif

extern bit b_FD04_4, b_FD04_6, b_FD04_7;
extern bit b_FD10_6, b_FD12_14;
extern bit b_FD16_1, b_FD16_2;
extern bit b_FD3C_0;
extern bit b_FD42_0, b_FD42_1, b_FD42_2, b_FD42_4, b_FD42_5;
extern bit b_FD64_3, b_FD7E_1, b_FD82_6, b_FD8C_0;

extern uint16 f_601AE(uint16 a, uint16 b);             /* 0110C6: 0x601AE */
extern void   f_136EE(void);                            /* 0110C6: 0x136EE */
extern void   f_24722(uint8 *o, const uint8 *t);        /* 0110C6: 0x24722 */

/* DS2 service 0x43: selectively clear adaptation groups per v_F7A1/v_F7A2 masks. */
void f_1CD70(void) /* 0110C6: 0x1CD70 */
{
    uint16 i;
#if SW_GEN < 0x0110AB
    uint16 j;
#endif
    uint8 *p;

#if SW_GEN >= 0x0110AB
    v_F81F = 4;
#endif
    v_F820 = 0xA0;

    if ((v_F7A1 & 1) == 1) {
        for (p = v_C486; p <= &v_C486[0x17F]; p++)
            *p = 0x80;
#if SW_GEN >= 0x0110AB
        w_FA98 = 0;
        b_FD10_6 = 0;
#else
        v25_CAFC = 0;
#endif
    }

    if ((v_F7A1 & 8) == 8) {
        if (b_FD04_4) {
#if SW_GEN >= 0x0110AB
#define ADAPT_OFF c_48478
#else
#define ADAPT_OFF c25_4842C
#endif
            w_E0C0 = f_601AE(w_E0BC, ADAPT_OFF);
            if (w_E0C0 < c_48704) {
                if (w_E0C0 < c_48706)
                    w_E0C0 = c_48706;
            } else {
                w_E0C0 = c_48704;
            }

            w_E0C2 = f_601AE(w_E0BE, ADAPT_OFF);
            if (w_E0C2 < c_48704) {
                if (w_E0C2 < c_48706)
                    w_E0C2 = c_48706;
            } else {
                w_E0C2 = c_48704;
            }

            w_E0E2 = f_601AE(w_E0DE, ADAPT_OFF);
            if (w_E0E2 <= c_486B0) {
                if (w_E0E2 < c_486B2)
                    w_E0E2 = c_486B2;
            } else {
                w_E0E2 = c_486B0;
            }

            w_E0E4 = f_601AE(w_E0E0, ADAPT_OFF);
            if (w_E0E4 <= c_486B0) {
                if (w_E0E4 < c_486B2)
                    w_E0E4 = c_486B2;
            } else {
                w_E0E4 = c_486B0;
            }
#undef ADAPT_OFF

            w_E0FE = 0x7FFF;
            w_E0EC = c_48490;
        } else {
            w_E0C0 = 0x8000;
            w_E0C2 = 0x8000;
            w_E0E2 = 0x8000;
            w_E0E4 = 0x8000;
            w_E0FE = 0x7FFF;
            w_E0EC = 0;
        }
        w_E0C4 = w_E0C0;
        w_E0C6 = w_E0C2;
        v_FAF8 = 1;
    }

    if ((v_F7A1 & 0x10) == 0x10) {
        uint16 tmp = 0x7FFF;
        w_FA36 = tmp;
#if SW_GEN >= 0x0110AB
        w_E06E = c_486FC;
#else
        w_E06E = c25_48568;
#endif
    }

    if ((v_F7A2 & 1) == 1) {
        b_FD42_0 = 0;
        b_FD42_1 = 0;
        b_FD42_2 = 0;
        f_136EE();
        b_FD04_6 = 1;
        b_FD04_7 = 1;
        b_FD42_4 = 0;
        b_FD42_5 = 0;
#if SW_GEN >= 0x0110AB
        v_CE6E = 0;
        v_CE6F = 0;
        b_FD64_3 = 0;
        v_CE73 = 0;
        v_CE6A = 0;
        v_CE76 = 0;
#else
        v25_CA7F = 0;
        v25_CA83 = 0;
        b_FD64_3 = 0;
        v25_CA87 = 0;
        v_CE6A = 0;
        v25_CA8A = 0;
#endif
    }

    if ((v_F7A1 & 2) == 2) {
        w_E148 = 0;
        w_E14A = 0;
        w_E14C = 0;
        w_E166 = 0x4000;
        b_FD12_14 = 0;
        f_24722(&v_C932, c_52598);
        b_FD8C_0 = b_FD82_6;
        if (v_C93C & 0x20) {
#if SW_GEN >= 0x0110C6
            w_CFEA &= 0xFFFE;
#else
#if SW_GEN >= 0x0110AB
            w_CFE8 &= 0x7FFF;
#else
            w_CFEA &= 0xFFFD;
#endif
#endif
        }
    }

    if ((v_F7A1 & 4) == 4) {
        w_E34A = 0x8000;
        w_E350 = 0x8000;
        w_E3C8 = 0x8000;
        w_E3CA = 0x8000;
        w_E3B8 = 0;
#if SW_GEN >= 0x0110AB
        v_DFE3 = 0;
#else
        w25_E22C = 0;
#endif
        w_E434 = 0x8000;
        w_E43A = 0x8000;
        w_E4B2 = 0x8000;
        w_E4B4 = 0x8000;
        w_E4A2 = 0;
#if SW_GEN < 0x0110AB
        w25_E2FE = 0;
#endif
    }

    if ((v_F7A2 & 4) == 4) {
        if (b_FD3C_0) {
#if SW_GEN >= 0x0110AB
            w_D06C = 0;
            b_FD16_1 = 0;
            w_D1DA = 0;
            b_FD16_2 = 0;
            if (b_FD04_4)
                goto load_cal;
            w_D042 = 0;
            w_D1B0 = 0;
#else
            w25_C54E = 0;
            w25_C7AE = 0;
            if (b_FD04_4)
                goto load_cal;
            w25_C42C = 0;
            w25_C68C = 0;
#endif
        } else {
            v_F820 = 0xA2;
        }
        if (0) {
        load_cal:
            v_D043 = c_4830B;
#if SW_GEN >= 0x0110AB
            v_D042 = 0;
            v_D1B1 = c_4830A;
            v_D1B0 = 0;
#else
            v25_C42C = 0;
            v_D1B1 = c_4830A;
            v25_C68C = 0;
#endif
        }
    }

    if ((v_F7A2 & 8) == 8) {
        for (i = 0; i < 6; i++) {
            v_51180[i] = 0x80;
#if SW_GEN >= 0x0110AB
            v_D1A3[i] = 0x80;
#else
            v25_C681[i] = 0x80;
#endif
        }
        for (i = 0; i < 6; i++) {
#if SW_GEN >= 0x0110AB
            v_51186[i] = 0x80;
            v_D311[i] = 0x80;
#else
            v25_51206[i] = 0x80;
            v25_C8E1[i] = 0x80;
#endif
        }
    }

#if SW_GEN < 0x0110AB
    if ((v_F7A2 & 0x10) == 0x10) {
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C44A[(i * 8) + j] = 0x8000;
                v25_511C6[(j * 8) + i] = 0x80;
                w25_C4CA[(i * 8) + j] = 0x8000;
                v25_51186[(j * 8) + i] = 0x80;
            }
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 8; i++) {
                w25_C6AA[(i * 8) + j] = 0x8000;
                v25_5120C[(j * 8) + i] = 0x80;
                w25_C72A[(i * 8) + j] = 0x8000;
                v25_5124C[(j * 8) + i] = 0x80;
            }
        }
    }
#endif

    if ((v_F7A1 & 0x40) == 0x40) {
        v_FAA5 = v_FAA3 = v_FAA1 = v_FA9F = v_FA9D = 0x80;
    }

    if ((v_F7A1 & 0x80) == 0x80) {
        w_E2F2 = c_48658 * 24;
        w_E2F8 = 0;
        w_E2FA = 0;
        w_E2FC = 0;
        w_E2FE = 0;
        w_E300 = 0;
        b_FD7E_1 = 0;
    }
}
