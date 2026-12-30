/* anti_jerk.c - MS42 anti-jerk drivetrain oscillation damping (f_12D3A). */
#include "ms42.h"

extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern sint8  f_6020E(sint8 a, uint8 b);                    /* 0110C6: 0x6020E */
extern sint16 f_6030E(sint16 d, uint16 a);                  /* 0110C6: 0x6030E */
extern sint16 f_603DE(uint8 x, sint16 diff, uint16 scale);  /* 0110C6: 0x603DE */
extern sint8  f_60494(sint8 a, uint8 b);                    /* 0110C6: 0x60494 */
extern uint8  f_606E2(uint8 a, uint8 b);                    /* 0110C6: 0x606E2 */
extern void   f_60882(const void *ax, uint8 v);             /* 0110C6: 0x60882 */
extern void   f_608CA(const void *ax, uint8 v);             /* 0110C6: 0x608CA */
extern void   f_60916(const void *ax, uint16 v);            /* 0110C6: 0x60916 */
extern uint16 f_609D8(const void *tbl);                     /* 0110C6: 0x609D8 */
extern uint8  f_60A0C(const void *map);                     /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(const void *map);                     /* 0110C6: 0x60AA4 */
extern void   f_60B40(const void *ax, uint8 v);             /* 0110C6: 0x60B40 */
extern uint8  f_60BDE(const void *tbl);                     /* 0110C6: 0x60BDE */

extern bit b_FD02_14;
extern bit b_FD10_7, b_FD10_8, b_FD10_9, b_FD10_10, b_FD10_11, b_FD10_12;
extern bit b_FD1C_7, b_FD3C_3, b_FD42_0;
extern bit b_FD5A_9, b_FD5A_10;
extern bit b_FD84_1;
extern bit b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3, b_FD8A_4, b_FD8A_5, b_FD8A_6, b_FD8A_7, b_FD8A_8, b_FD8A_9;
extern bit b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10;

extern uint8  v_C373, v_C375, v_C424, v_C428, v_C42D, v_C42E, v_C442;
extern sint8  v_CE48;                       /* 0110C6: 0xCE48 */
extern uint8  v_CE49, v_CE4A, v_CE4B, v_CE4C;
extern sint16 s_E09C;                       /* 0110C6: 0xE09C */
extern sint16 s_E09E;                       /* 0110C6: 0xE09E */
extern sint16 s_E0A0;                       /* 0110C6: 0xE0A0 */
extern uint16 w_E0A2;                       /* 0110C6: 0xE0A2 */
extern uint16 w_F988, w_F98A, w_F98C, w_F98E, w_F9C4;
extern uint16 wa_FA12[];                    /* 0110C6: 0xFA12 */
extern uint16 w_FA1E, w_FA20, w_FA22, w_FA44;
extern uint8  v_FA45, v_FA99;

extern const uint8  c_48183, c_4822B, c_4822C, c_48234, c_48235;
extern const uint8  c_482CE, c_482E2, c_48340, c_48367, c_483BE, c_483F4, c_483FD;
extern const uint8  c_482D8[];
#if SW_GEN < 0x0110AB
extern const uint8  c_25_t_max_aj;          /* 011025: 0x48310 */
extern const uint8  c_25_t_dly_iga_aj;      /* 011025: 0x48333 */
#endif
extern const uint16 c_48692;
extern const uint8  c_48B8E[], c_48E50[], c_48EDD[], c_48EE6[], c_490BA[];
extern const uint16 c_4960A[];
extern const uint16 c_4C9AE[], c_4C9C2[], c_4C9FE[];
extern const uint8  c_4E98C[], c_4E9BC[];
extern const uint8  c_4F6AA[], c_4F6B0[], c_4F6C8[], c_4F6CE[], c_4F6D4[], c_4F6DA[], c_4F7E0[];

void f_12D3A(void) /* 0110C6: 0x12D3A */
{
    sint16 d;
    uint16 a, b;

    if (b_FD3C_3 && !b_FD84_1 &&
        !b_FD8A_4 && !b_FD8A_5 && !b_FD8A_6 && !b_FD8A_7 && !b_FD8A_8 && !b_FD8A_9 &&
        !b_FD88_14 && !b_FD88_15 && !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3 &&
        v_C424 > c_483BE &&
        v_C42E > c_482D8[0] && v_C42E < c_482CE &&
        v_C442 > c_483FD && v_C442 < c_483F4 &&
        !b_FD8E_5 && !b_FD8E_6 && !b_FD8E_7 && !b_FD8E_8 && !b_FD8E_9 && !b_FD8E_10) {
        #if SW_GEN >= 0x0110AB
        if (v_C42E <= c_482D8[0x0A]) {
#else
        if (v_C42E <= c_482E2) {
#endif
            a = wa_FA12[v_C428];
            b = wa_FA12[v_C42D];
        } else {
            a = w_FA1E;
            b = w_FA20;
        }
        d = f_601CC(a, b);
        if (d >= 0) {
            if (d < 0x1FFF) d <<= 2;
            else d = 0x7FFF;
        } else {
            if (d >= -0x1FFF) d <<= 2;
            else d = -0x8000;
        }
        s_E09C = f_6030E(d, a);
        f_60916(c_4960A, w_FA22);
        if (b_FD5A_9 || b_FD5A_10) {
            w_F98A = 0;
            b_FD10_9 = 0;
#if SW_GEN >= 0x0110C6
            b_FD1C_7 = 0;
#endif
            b_FD10_7 = 0;
            v_CE48 = 0;
        } else if (!b_FD10_7) {
#if SW_GEN >= 0x0110AB
            if (!b_FD10_10 && b_FD10_12) {
#else
            if (!b_FD10_10) {
#endif
                f_608CA(c_48E50, v_FA45);
                if (v_CE49 < c_48183 && v_CE49 != 0) {
                    s_E09E = f_60AA4(c_4C9FE) + 0x8000;
                    if (s_E09C < s_E09E) {
                        s_E0A0 = f_609D8(c_4C9AE) + 0x8000;
                        if (s_E09C <= s_E0A0) {
                            v_CE49++;
                            b_FD10_9 = 0;
                            b_FD10_7 = 1;
#if SW_GEN >= 0x0110C6
                            if (b_FD42_0)
                                w_F98A = f_606E2(v_CE4B, c_4822B);
                            else
                                w_F98A = f_606E2(v_CE4B, c_4822C);
#elif SW_GEN >= 0x0110AB
                            if (b_FD42_0) {
                                f_60B40(c_48B8E, v_C373);
                                v_CE4A = f_60BDE(c_4F6C8);
                                v_CE4B = f_60BDE(c_4F6AA);
                                v_CE4C = f_60BDE(c_4F6D4);
                            } else {
                                if (b_FD02_14) {
                                    v_C375 = 0;
                                    f_60B40(c_48B8E, 0);
                                } else {
                                    f_60B40(c_48B8E, v_C375);
                                }
                                v_CE4A = f_60BDE(c_4F6CE);
                                v_CE4B = f_60BDE(c_4F6B0);
                                v_CE4C = f_60BDE(c_4F6DA);
                            }
                            if (b_FD42_0)
                                w_F98A = f_606E2(v_CE4B, c_4822B);
                            else
                                w_F98A = f_606E2(v_CE4B, c_4822C);
#else
                            w_F98A = c_25_t_max_aj;
#endif
                        }
                    }
                } else if (!b_FD10_11 && b_FD10_8) {
                    s_E09E = f_60AA4(c_4C9C2) + 0x8000;
                    if (s_E09C < s_E09E) {
                        s_E0A0 = f_609D8(c_4C9AE) + 0x8000;
#if SW_GEN >= 0x0110C6
                        if (s_E09C <= s_E0A0 && w_FA44 > c_48692) {
                            v_CE49 = 1;
                            b_FD10_9 = 0;
                            b_FD10_7 = 1;
                            if (b_FD02_14)
                                v_C375 = 0;
                            else
                                v_C375 = v_C373;
                            b_FD1C_7 = 1;
                            f_60B40(c_48B8E, v_C375);
                            if (b_FD42_0) {
                                v_CE4A = f_60BDE(c_4F6C8);
                                v_CE4B = f_60BDE(c_4F6AA);
                                v_CE4C = f_60BDE(c_4F6D4);
                            } else {
                                v_CE4A = f_60BDE(c_4F6CE);
                                v_CE4B = f_60BDE(c_4F6B0);
                                v_CE4C = f_60BDE(c_4F6DA);
                            }
                            w_F988 = c_48340;
                            w_F98A = v_CE4B;
                            if (c_48367 != 0) {
                                b_FD10_11 = 1;
                                w_F98C = c_48367;
                            }
                        }
#elif SW_GEN >= 0x0110AB
                        if (s_E09C <= s_E0A0) {
                            v_CE49 = 1;
                            b_FD10_9 = 0;
                            b_FD10_7 = 1;
                            if (b_FD42_0) {
                                f_60B40(c_48B8E, v_C373);
                                v_CE4A = f_60BDE(c_4F6C8);
                                v_CE4B = f_60BDE(c_4F6AA);
                                v_CE4C = f_60BDE(c_4F6D4);
                            } else {
                                if (b_FD02_14) {
                                    v_C375 = 0;
                                    f_60B40(c_48B8E, 0);
                                } else {
                                    f_60B40(c_48B8E, v_C375);
                                }
                                v_CE4A = f_60BDE(c_4F6CE);
                                v_CE4B = f_60BDE(c_4F6B0);
                                v_CE4C = f_60BDE(c_4F6DA);
                            }
                            w_F988 = c_48340;
                            w_F98A = v_CE4B;
                            if (c_48367 != 0) {
                                b_FD10_11 = 1;
                                w_F98C = c_48367;
                            }
                        }
#else
                        if (s_E09C <= s_E0A0) {
                            v_CE49 = 1;
                            b_FD10_9 = 0;
                            b_FD10_7 = 1;
                            w_F988 = c_48340;
                            w_F98A = c_25_t_max_aj;
                            if (c_48367 != 0) {
                                b_FD10_11 = 1;
                                w_F98C = c_48367;
                            }
                        }
#endif
                    }
                }
            }
        } else {
            s_E0A0 = f_609D8(c_4C9AE) + 0x8000;
#if SW_GEN >= 0x0110AB
            if (s_E09C > s_E0A0 || !b_FD10_12) {
                w_F98A = 0;
                b_FD10_9 = 1;
                b_FD10_7 = 0;
                v_CE48 = 0;
                if (v_CE4A != 0) {
                    b_FD10_10 = 1;
                    w_F98E = v_CE4A;
                }
                if (v_CE49 > 1) {
                    if (b_FD42_0)
                        v_CE4C = f_606E2(v_CE4C, c_4822B);
                    else
                        v_CE4C = f_606E2(v_CE4C, c_4822C);
                }
                w_E0A2 = (uint16)v_CE4C << 8;
            }
#else
            if (s_E09C > s_E0A0) {
                w_F98A = 0;
                b_FD10_9 = 1;
                b_FD10_7 = 0;
                v_CE48 = 0;
                if (c_25_t_dly_iga_aj != 0) {
                    b_FD10_10 = 1;
                    w_F98E = c_25_t_dly_iga_aj;
                }
            }
#endif
        }

        if (b_FD10_7) {
            f_60B40(c_490BA, v_C42E);
            d = f_6020E(v_CE48, f_60BDE(c_4F7E0));
            f_60882(c_48EDD, v_C42E);
            f_608CA(c_48EE6, v_FA45);
#if SW_GEN >= 0x0110C6
            a = f_60A0C(c_4E9BC);
            v_CE48 = (sint8)(f_603DE(v_FA99, (sint16)f_60A0C(c_4E98C) - (sint16)(uint8)a, 0x00FF) + a);
            v_CE48 = v_CE48 + 0x80;
#else
            v_CE48 = (sint8)(f_60A0C(c_4E9BC) + 0x80);
#endif
            if (v_CE49 > 2)
                v_CE48 = f_60494(v_CE48, c_48235);
            else if (v_CE49 == 2)
                v_CE48 = f_60494(v_CE48, c_48234);
            if (d > v_CE48)
                v_CE48 = (sint8)d;
        }
    } else {
        if (b_FD10_7 || b_FD10_9) {
            w_F988 = 0;
            w_F98A = 0;
            w_F9C4 = 0;
            v_CE49 = 0;
            b_FD10_9 = 0;
#if SW_GEN >= 0x0110C6
            b_FD1C_7 = 0;
#endif
            b_FD10_7 = 0;
            v_CE48 = 0;
            b_FD10_8 = 0;
        }
    }
}
