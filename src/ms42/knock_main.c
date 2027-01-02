/* knock.c - MS42 knock control and cylinder ignition retard/adaptation (f_2ED48). */
#include "ms42.h"

#if SW_GEN >= 0x0110AB
#include "globals.h"
#include "protos.h"

extern bit b_FD02_9;
extern bit b_FD06_7, b_FD06_12;
extern bit b_FD08_2;
extern bit b_FD10_4, b_FD10_5, b_FD10_6, b_FD10_7, b_FD10_9;
extern bit b_FD14_12;
extern bit b_FD24_9;
extern bit b_FD28_3, b_FD28_4;
extern bit b_FD3C_0, b_FD3C_1, b_FD3C_2, b_FD3C_4, b_FD3C_5;
extern bit b_FD40_5;
extern bit b_FD46_2, b_FD46_3, b_FD46_4, b_FD46_8, b_FD46_9, b_FD46_10, b_FD46_11, b_FD46_13;
extern bit b_FD48_10;
extern bit b_FD56_4;
extern bit b_FD58_15;
extern bit b_FD5A_1, b_FD5A_5;
extern bit b_FD5C_2, b_FD5C_3;
extern bit b_FD5E_8;
extern bit b_FD70_3;
extern bit b_FD7E_11;
extern bit b_FD84_1, b_FD84_2, b_FD84_6;
extern bit b_FD86_4, b_FD86_6;
extern bit b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3, b_FD8A_4, b_FD8A_5;
extern bit b_FD8A_6, b_FD8A_7, b_FD8A_8, b_FD8A_9, b_FD8A_12, b_FD8A_13;
extern bit b_FD8C_0;

extern uint16 w_FD58;                       /* 0110C6: 0xFD58 */
extern uint8 v_FA0E, v_FA0F;
extern volatile uint8 v_FA45;
extern uint8 v_FA61, v_FA63;
extern uint16 w_FA7E[];                     /* 0110C6: 0xFA7E */
extern uint16 w_FA98;                       /* 0110C6: 0xFA98 */
extern uint8 v_FA99;                        /* 0110C6: 0xFA99 */
extern uint8 v_F952, v_F953, v_F954;
extern uint8 v_E53D[];                      /* 0110C6: 0xE53D */
extern uint8 v_E555[], v_E55B[], v_E561[];
extern sint8 s_E5C5[];                      /* 0110C6: 0xE5C5 */
extern uint8 v_D200, v_D092;
extern uint8 v_CE46, v_CE47;
extern uint8 v_C606, v_C619, v_C624;
extern uint8 v_C424, v_C428, v_C42A, v_C42B, v_C42E;
extern sint8 s_C42F;                        /* 0110C6: 0xC42F */
extern uint8 v_C446, v_C449, v_C44C, v_C44D, v_C44E, v_C451, v_C457, v_C458;
extern uint8 v_C45E, v_C45F, v_C462;
extern uint8 v_C464[], v_C46A[];
extern uint8 v_C470, v_C471, v_C472;
extern uint8 v_C473[];                      /* 0110C6: 0xC473 */
extern uint8 v_C479, v_C47A, v_C47B, v_C47C, v_C47D;
extern uint8 v_C47E[];                      /* 0110C6: 0xC47E */
extern uint8 v_C486[];                 /* 0110C6: 0xC486 */
extern uint8 v_51000[];                /* 0110C6: 0x51000 */
extern uint8 v_C1A3, v_C1A4;

extern const uint8 c_48227, c_48239, c_482B5, c_482B9, c_482E8, c_482FC;
extern const uint8 c_48304, c_483AA;
extern const uint8 c_4843A, c_4843B, c_4843E, c_4843F, c_48444, c_48445;
extern const uint16 c_484BA, c_484BC, c_484BE, c_484C0, c_4881E;

extern const uint8 c_488D7[], c_4890C[], c_4891D[], c_489DE[], c_48A82[];
extern const uint8 c_48F04[], c_48F42[], c_48FA1[], c_48FAE[], c_490C8[];
extern const uint8 c_499CA[], c_49CA2[];
extern const uint8 c_4CE2E[], c_4D4C1[], c_4ECB0[], c_4F451[];
extern const uint8 c_4F645[], c_4F655[], c_4F679[];
extern const uint8 c_4F804[], c_4F818[], c_4F828[], c_4F82E[];
extern const uint8 c_52B7C[];               /* 0110C6: 0x52B7C */
extern const uint16 c_52B82[], c_52B8E[], c_52B9A[], c_52BA6[], c_52BB2[];
extern const uint16 c_52BBE[], c_52BCA[], c_52BD6[];

extern sint8 f_60158(sint16 a, sint16 b);   /* 0110C6: 0x60158 */
extern uint16 f_60174(uint16 a, sint16 b);  /* 0110C6: 0x60174 */
extern uint8 f_60188(uint8 a, sint8 b);     /* 0110C6: 0x60188 */
extern uint16 f_601AE(uint16 a, uint16 b);  /* 0110C6: 0x601AE */
extern uint8 f_601F8(uint8 a, uint8 b);     /* 0110C6: 0x601F8 */
extern uint16 f_60204(uint16 a, uint16 b);  /* 0110C6: 0x60204 */
extern uint16 f_60220(uint16 a, uint16 b);  /* 0110C6: 0x60220 */
extern uint16 f_60536(uint16 a, uint16 b);  /* 0110C6: 0x60536 */
extern uint16 f_605F6(uint16 a, uint16 b);  /* 0110C6: 0x605F6 */
extern uint16 f_60610(uint16 a, uint16 b);  /* 0110C6: 0x60610 */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c); /* 0110C6: 0x6075C */
extern void f_60882(uint16 tbl, uint8 x);   /* 0110C6: 0x60882 */
extern void f_608CA(uint16 tbl, uint8 x);   /* 0110C6: 0x608CA */
extern uint16 f_609D8(uint16 tbl);          /* 0110C6: 0x609D8 */
extern uint8 f_60A0C(uint16 tbl);           /* 0110C6: 0x60A0C */
extern void f_60B40(uint16 tbl, uint8 x);   /* 0110C6: 0x60B40 */
extern void f_60B66(uint16 tbl, uint8 x);   /* 0110C6: 0x60B66 */
extern uint8 f_60BDE(uint16 tbl);           /* 0110C6: 0x60BDE */
extern uint16 f_60BEA(uint16 tbl);          /* 0110C6: 0x60BEA */
extern uint8 f_60BF6(uint16 tbl);           /* 0110C6: 0x60BF6 */
extern sint8 f_60C2C(uint16 tbl);           /* 0110C6: 0x60C2C */

void f_2ED48(void) /* 0110C6: 0x2ED48 */
{
    uint16 kfac;
    uint16 cyl;
    uint16 ret_val;
    uint16 tmp;

    if (!b_FD02_9) {
        if (v_C42E > v_C47A) {
            tmp = v_C42E;
            tmp -= v_C47A;
        } else {
            tmp = v_C47A;
            tmp -= v_C42E;
        }
        if ((uint8)tmp >= c_482E8)
            v_C47A = v_C42E;
        if (v_FA45 > v_C47B) {
            tmp = v_FA45;
            tmp -= v_C47B;
        } else
            tmp = v_C47B - (uint16)v_FA45;
        if ((uint8)tmp >= c_482B9)
            v_C47B = v_FA45;

#if SW_GEN >= 0x0110C6
        f_60882((uint16)c_489DE, v_C42E);
        f_608CA((uint16)c_48A82, v_C424);
        tmp = f_60A0C((uint16)c_4D4C1);
        if (b_FD3C_2 && c_482B5 > tmp)
            tmp = c_482B5;
#else
        if (!b_FD3C_2) {
            f_60882((uint16)c_489DE, v_C42E);
            f_608CA((uint16)c_48A82, v_C424);
            tmp = f_60A0C((uint16)c_4D4C1);
        } else {
            tmp = c_482B5;
        }
#endif
        if ((uint8)tmp <= v_C47B && !b_FD3C_1 && !b_FD3C_0) {
            b_FD46_2 = 1;
            if (!b_FD8A_12 && !b_FD8A_13 && !b_FD28_3 && !b_FD28_4 && !b_FD8C_0 && !b_FD48_10)
                b_FD46_13 = 0;
            else
                b_FD46_13 = 1;

            f_60B40((uint16)c_490C8, v_C47A);
            v_C470 = f_60BDE((uint16)c_4F828);
            v_C471 = f_60BDE((uint16)c_4F82E);

            f_60882((uint16)c_489DE, v_C42E);
            f_608CA((uint16)c_48F42, v_FA45);
            tmp = f_60A0C((uint16)c_4ECB0) + ((sint16)v_C451 - 0x80);
            if (tmp >= 0x8000U)
                v_C45E = 0;
            else if (tmp > 0x00FFU)
                v_C45E = 0xFF;
            else
                v_C45E = (uint8)tmp;

            tmp = -f_601F8(v_C45F, v_C45E);
            tmp += 0x80;
            tmp += 0x80 - (uint16)v_FA63;
            if (tmp > 0x0080U)
                v_F953 = 0x80;
            else
                v_F953 = (uint8)tmp;
        } else {
            b_FD46_2 = 0;
            b_FD46_13 = 0;
        }
    }

#if SW_GEN >= 0x0110C6
    f_60B40((uint16)c_48FA1, v_C42E);
    f_60B66((uint16)c_48FAE, v_FA45);
    v_E555[v_C42A] = f_60BF6(c_52BBE[v_C42A]);
    v_E55B[v_C42A] = f_60BF6(c_52BCA[v_C42A]);
#endif

    cyl = v_C42B;
#if SW_GEN >= 0x0110C6
    if (b_FD5A_5 || b_FD08_2) {
        f_60B40((uint16)c_48F04, v_C42E);
        v_C47C = f_60BDE((uint16)c_4F451);
    }
#endif

    f_60882((uint16)c_4890C, v_C42E);
    f_608CA((uint16)c_4891D, v_FA45);
    kfac = (uint16)f_60A0C(c_52BD6[cyl]);

    f_60B40((uint16)c_4890C, v_C47A);
    f_60B66((uint16)c_4891D, v_C47B);
    v_C47D = (uint8)((v_FA0F << 2) + v_FA0E);
    if (v_FA0F < v_C479)
        v_C472 = (uint8)(v_FA0F << 2);
    else
        v_C472 = 0;
#if SW_GEN < 0x0110C6
    v_E555[v_C42A] = f_60BF6(c_52BBE[v_C42A]);
    v_E55B[v_C42A] = f_60BF6(c_52BCA[v_C42A]);
#endif

    if (v_F954 != 0) {
        v_F954--;
        tmp = c_484C0;
    } else {
        if (s_C42F < 0)
            tmp = -s_C42F;
        else
            tmp = s_C42F;
        if ((uint8)tmp >= f_60BDE((uint16)c_4F679)) {
            b_FD46_8 = 1;
            v_F954 = f_60BDE((uint16)c_4F804);
            tmp = c_484C0;
        } else {
            b_FD46_8 = 0;
            tmp = c_484BE;
        }
    }
#if SW_GEN < 0x0110C6
    if (b_FD5A_5 || b_FD08_2) {
        f_60B40((uint16)c_48F04, v_C42E);
        v_C47C = f_60BDE((uint16)c_4F451);
    }
#endif

    if (v_C47C != 0) {
        b_FD46_9 = 1;
        v_C47C--;
        tmp = c_484C0;
    } else {
        b_FD46_9 = 0;
    }

    tmp = f_6075C(w_FA7E[cyl], (uint16)v_E561[cyl] << 8, tmp);
    if (tmp > c_484BA)
        tmp = c_484BA;
    if (tmp < c_484BC) {
        tmp = c_484BC;
        if (v_C42E > c_482FC && b_FD46_2 && !b_FD28_4 && !b_FD28_3)
            v_CE46 |= (uint8)c_52BA6[cyl];
        else
            v_CE46 &= (uint8)c_52BB2[cyl];
    } else {
        v_CE46 &= (uint8)c_52BB2[cyl];
    }
    w_FA7E[cyl] = tmp;

    if (b_FD46_2) {
        if (!b_FD46_13) {
            tmp = f_60174(tmp, (sint16)f_60C2C((uint16)c_4F818) << 8);
            if (b_FD46_9)
                tmp = f_60536(tmp, (uint16)c_48227 * kfac) >> 8;
            else
                tmp = f_60610(tmp, kfac << 8) >> 8;

            if (v_F952 == 0) {
                ret_val = v_C464[cyl];
            } else {
                ret_val = v_C486[v_C47D + cyl * 64];
                v_C47E[cyl] = v_C47D;
                v_C473[cyl] = v_C472;
                v_F952--;
            }

            if (v_E561[cyl] >= tmp) {
                w_FD58 |= c_52B8E[cyl];
                w_FD58 |= c_52B7C[cyl];
                if (v_E561[cyl] > f_605F6(tmp, (uint16)v_CE47 << 8))
                    ret_val = f_60174(ret_val, v_C471);
                else
                    ret_val = f_60174(ret_val, v_C470);
            } else {
                w_FD58 &= c_52B9A[cyl];
                if (!b_FD56_4 && !b_FD58_15) {
                    tmp = v_C46A[cyl] + f_60BEA((uint16)c_4CE2E);
                    v_C46A[cyl] = (uint8)tmp;
                    ret_val += tmp >> 8;
                    if (ret_val > 0x0080U) {
                        ret_val = 0x0080U;
                        w_FD58 &= c_52B82[cyl];
                    }
                }
            }

            if ((uint8)ret_val < v_F953)
                ret_val = v_F953;
            if ((uint8)ret_val > v_C462) {
                if ((sint16)((uint8)ret_val - v_C462) > (sint16)c_4843F)
                    ret_val = v_C462 + c_4843F;
            } else {
                if ((uint8)(v_C462 - (uint8)ret_val) > c_4843F)
                    ret_val = v_C462 - c_4843F;
            }

            if (b_FD8A_12 || b_FD8A_13 || b_FD3C_2 || b_FD3C_1 ||
                b_FD46_9 || b_FD46_8 || (b_FD5C_3 && b_FD5C_2) ||
                b_FD06_12 || b_FD06_7 || b_FD84_6 || b_FD58_15 ||
                b_FD5E_8 || b_FD84_1 || b_FD84_2 ||
                b_FD8A_4 || b_FD8A_5 || b_FD8A_6 || b_FD8A_7 ||
                b_FD8A_8 || b_FD8A_9 || b_FD88_14 || b_FD88_15 ||
                b_FD8A_0 || b_FD8A_1 || b_FD8A_2 || b_FD8A_3 ||
                b_FD7E_11 || (b_FD40_5 && !b_FD5A_1) ||
                b_FD46_3 || b_FD46_4 || c_48239 != 0 ||
                b_FD86_4 || b_FD86_6 || b_FD14_12 ||
                v_D092 > c_48304 || v_D200 > c_48304 ||
                b_FD10_7 || b_FD10_9) {
                b_FD46_10 = 0;
                b_FD46_11 = 0;
            } else {
                if (f_60BDE((uint16)c_4F645) > v_FA45) {
                    b_FD46_10 = 0;
                } else {
                    b_FD46_10 = 1;
                    if (v_C473[cyl] == 0) {
                        if ((uint8)ret_val < c_4843E) {
                            v_C486[v_C47E[cyl] + (cyl << 6)] = c_4843E;
                            v_51000[(cyl << 6) + v_C47E[cyl]] = c_4843E;
                        } else {
                            v_C486[v_C47E[cyl] + (cyl << 6)] = (uint8)ret_val;
                            v_51000[(cyl << 6) + v_C47E[cyl]] = (uint8)ret_val;
                        }
                    } else {
                        for (tmp = 0; tmp <= v_C473[cyl]; tmp += 4) {
                            if ((uint8)ret_val < c_4843E) {
                                v_C486[(v_C47E[cyl] - tmp) + (cyl << 6)] = c_4843E;
                                v_51000[((cyl << 6) + v_C47E[cyl]) - tmp] = c_4843E;
                            } else {
                                v_C486[(v_C47E[cyl] - tmp) + (cyl << 6)] = (uint8)ret_val;
                                v_51000[((cyl << 6) + v_C47E[cyl]) - tmp] = (uint8)ret_val;
                            }
                        }
                    }
                }
                if (f_60BDE((uint16)c_4F655) > v_FA45 || v_C424 <= c_483AA)
                    b_FD46_11 = 0;
                else
                    b_FD46_11 = 1;
            }

            if (v_C47E[cyl] != v_C47D) {
                tmp = v_C486[v_C47D + cyl * 64];
                if (f_60204(tmp, ret_val) > c_4843A) {
                    if (tmp > ret_val)
                        ret_val += c_4843A;
                    else
                        ret_val -= c_4843A;
                    if ((uint8)ret_val < v_F953)
                        ret_val = v_F953;
                    if ((uint8)ret_val > v_C462) {
                        if ((sint16)((uint8)ret_val - v_C462) > (sint16)c_4843F)
                            ret_val = v_C462 + c_4843F;
                    } else {
                        if ((sint16)(v_C462 - (uint8)ret_val) > (sint16)c_4843F)
                            ret_val = v_C462 - c_4843F;
                    }
                    if (b_FD46_10) {
                        if (v_C472 == 0) {
                            if ((uint8)ret_val < c_4843E) {
                                v_C486[v_C47D + cyl * 64] = c_4843E;
                                v_51000[(cyl << 6) + v_C47D] = c_4843E;
                            } else {
                                v_C486[v_C47D + cyl * 64] = (uint8)ret_val;
                                v_51000[(cyl << 6) + v_C47D] = (uint8)ret_val;
                            }
                        } else {
                            for (tmp = 0; tmp <= v_C472; tmp += 4) {
                                if ((uint8)ret_val < c_4843E) {
                                    v_C486[(v_C47D - tmp) + (cyl << 6)] = c_4843E;
                                    v_51000[((cyl << 6) + v_C47D) - tmp] = c_4843E;
                                } else {
                                    v_C486[(v_C47D - tmp) + (cyl << 6)] = (uint8)ret_val;
                                    v_51000[((cyl << 6) + v_C47D) - tmp] = (uint8)ret_val;
                                }
                            }
                        }
                    }
                } else {
                    ret_val = tmp;
                    if ((uint8)tmp < v_F953)
                        ret_val = v_F953;
                    if ((uint8)ret_val > v_C462) {
                        if ((sint16)((uint8)ret_val - v_C462) > (sint16)c_4843F)
                            ret_val = v_C462 + c_4843F;
                    } else {
                        if ((sint16)(v_C462 - (uint8)ret_val) > (sint16)c_4843F)
                            ret_val = v_C462 - c_4843F;
                    }
                }
                v_C47E[cyl] = v_C47D;
                v_C473[cyl] = v_C472;
            }
        } else {
            ret_val = f_60174(v_C464[cyl], v_C470);
            if ((uint8)ret_val < v_F953)
                ret_val = v_F953;
            if ((uint16)(uint8)ret_val > (uint16)v_C462) {
                if ((sint16)((uint8)ret_val - v_C462) > (sint16)c_4843F)
                    ret_val = v_C462 + c_4843F;
            } else {
                if ((sint16)(v_C462 - (uint8)ret_val) > (sint16)c_4843F)
                    ret_val = v_C462 - c_4843F;
            }
            b_FD46_10 = 0;
            b_FD46_11 = 0;
            w_FD58 |= c_52B7C[cyl];
        }
        v_C464[cyl] = (uint8)ret_val;
    } else {
        tmp = v_C464[cyl];
        ret_val = v_C46A[cyl] + c_4881E;
        v_C46A[cyl] = (uint8)ret_val;
        tmp += ret_val >> 8;
        if (tmp > 0x0080U) {
            tmp = 0x0080U;
            w_FD58 &= c_52B82[cyl];
            v_C46A[cyl] = 0;
        }
        if ((uint8)tmp > v_C462) {
            if ((sint16)((uint8)tmp - v_C462) > (sint16)c_4843F) {
            }
        } else {
            (sint16)(v_C462 - (uint8)tmp) > (sint16)c_4843F;
        }
        if (ret_val > 0x0080U)
            ret_val = 0x0080U;
        b_FD46_10 = 0;
        b_FD46_11 = 0;
        w_FD58 &= c_52B9A[cyl];
        v_C464[cyl] = (uint8)ret_val;
    }

    b_FD70_3 = 1;
    if (!b_FD3C_4 && !b_FD3C_5) {
        v_E53D[0] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[0] - 0x80), s_E5C5[0]));
        v_E53D[1] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[1] - 0x80), s_E5C5[1]));
        v_E53D[2] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[2] - 0x80), s_E5C5[2]));
        v_E53D[3] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[3] - 0x80), s_E5C5[3]));
        v_E53D[4] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[4] - 0x80), s_E5C5[4]));
        v_E53D[5] = (uint8)~f_60188(v_FA61, f_60158((sint8)(v_C464[5] - 0x80), s_E5C5[5]));
    } else {
        v_E53D[0] = (uint8)~f_60188(v_FA61, s_E5C5[0]);
        v_E53D[1] = (uint8)~f_60188(v_FA61, s_E5C5[1]);
        v_E53D[2] = (uint8)~f_60188(v_FA61, s_E5C5[2]);
        v_E53D[3] = (uint8)~f_60188(v_FA61, s_E5C5[3]);
        v_E53D[4] = (uint8)~f_60188(v_FA61, s_E5C5[4]);
        v_E53D[5] = (uint8)~f_60188(v_FA61, s_E5C5[5]);
    }

    if (b_FD24_9) {
        tmp = (uint8)~v_C44D;
        if (tmp > v_E53D[0]) v_E53D[0] = (uint8)tmp;
        if (tmp > v_E53D[1]) v_E53D[1] = (uint8)tmp;
        if (tmp > v_E53D[2]) v_E53D[2] = (uint8)tmp;
        if (tmp > v_E53D[3]) {
            v_E53D[3] = (uint8)tmp;
            if (tmp > v_E53D[4]) {
                v_E53D[4] = (uint8)tmp;
                if (tmp > v_E53D[5])
                    v_E53D[5] = (uint8)tmp;
            }
        }
    }

    v_C1A3 = (uint8)((sint16)((uint8)~v_E53D[0] + (uint8)~v_E53D[4] + (uint8)~v_E53D[2]) / 3);
    if (v_C44D < v_C44E && v_C1A3 < v_C44E)
        v_C457 = f_601F8(v_C446, v_C44E);
    else
        v_C457 = f_601F8(v_C446, v_C1A3);

    v_C1A4 = (uint8)((sint16)((uint8)~v_E53D[3] + (uint8)~v_E53D[1] + (uint8)~v_E53D[5]) / 3);
    if (v_C44D < v_C44E && v_C1A4 < v_C44E)
        v_C458 = f_601F8(v_C446, v_C44E);
    else
        v_C458 = f_601F8(v_C446, v_C1A4);

    v_C44C = (uint8)((uint16)(v_C1A3 + v_C1A4) >> 1);
    if (f_601F8(v_E53D[v_C428], v_C449) > c_4843B) {
        if (v_C619 < c_48445)
            v_C619 = c_48445;
    }
    v_C449 = v_E53D[v_C428];

    if (b_FD10_4) {
        f_60882((uint16)c_488D7, v_C42E);
        w_FA98 = f_601AE(w_FA98, f_609D8((uint16)c_49CA2) / c_48444);
    } else if (b_FD10_5) {
        f_60882((uint16)c_488D7, v_C42E);
        w_FA98 = f_60220(w_FA98, f_609D8((uint16)c_499CA) / c_48444);
    }
    if (v_FA99 > v_C606) {
        w_FA98 = 0xFFFFU;
        b_FD10_6 = 1;
    }
}


#else /* SW_GEN < 0x0110AB */

extern bit b25_FD04_4, b25_FD04_5;
extern bit b25_FD08_11, b25_FD08_13;
extern bit b25_FD0A_10;
extern bit b25_FD0E_0;
extern bit b25_FD10_10;
extern bit b25_FD1C_12, b25_FD1C_13;
extern bit b25_FD2E_0, b25_FD2E_1, b25_FD2E_2, b25_FD2E_4, b25_FD2E_5;
extern bit b25_FD32_5;
extern bit b25_FD38_2, b25_FD38_3, b25_FD38_4, b25_FD38_8, b25_FD38_9, b25_FD38_10, b25_FD38_13;
extern bit b25_FD3C_10;
extern bit b25_FD46_1;
extern bit b25_FD52_4;
extern bit b25_FD54_15;
extern bit b25_FD56_11;
extern bit b25_FD62_3;
extern bit b25_FD6A_2, b25_FD6A_3;
extern bit b25_FD6C_8;
extern bit b25_FD78_1, b25_FD78_2, b25_FD78_6;
extern bit b25_FD7A_3, b25_FD7A_5;
extern bit b25_FD7C_15;
extern bit b25_FD7E_0, b25_FD7E_1, b25_FD7E_2, b25_FD7E_3, b25_FD7E_4, b25_FD7E_5;
extern bit b25_FD7E_6, b25_FD7E_7, b25_FD7E_8, b25_FD7E_9, b25_FD7E_10, b25_FD7E_13, b25_FD7E_14;
extern bit b25_FD80_1;

extern uint16 w25_FD54;
extern uint8  v25_FA42, v25_FA43, v25_FA44;
extern uint8  v25_F916, v25_F917;
extern uint8  v25_F9C2, v25_F9C4, v25_F9C5;
extern uint8  v25_E373[], v25_E385[], v25_E38B[], v25_E391[];
extern sint8  s25_E46D[];
extern uint8  v25_E021, v25_E044, v25_E049;
extern sint8  s25_E045;
extern uint8  v25_CD15, v25_CD18, v25_CD19, v25_CD1C, v25_CD20, v25_CD21, v25_CD23;
extern uint8  v25_CCA2, v25_CCA3[], v25_CCA9, v25_CCB9, v25_CCBA, v25_CCF7;
extern sint8  s25_CAFC;
extern uint8  v25_CA91, v25_CA92;
extern uint8  v25_CAFD, v25_CAFE, v25_CAFF, v25_CB00, v25_CB01, v25_CB02;
extern uint8  v25_CB03[], v25_CB09[], v25_CB0F[], v25_CB15[];
extern uint8  v25_CB1C, v25_CB1D, v25_CB1E, v25_CB1F;
extern uint8  v25_CB22[];
extern uint16 w25_C908[];
extern uint8  v25_C8F5;
extern uint8  v25_C7CF, v25_C56F;
extern volatile uint8 v25_C177;
extern uint8  v25_51000[];

extern const uint8  c25_48229, c25_48233, c25_48291, c25_482BE, c25_482D2, c25_482DA;
extern const uint8  c25_483EC, c25_483ED, c25_483F0, c25_483F5;
extern const uint16 k25_48468, k25_4846A, k25_4846C, k25_4846E, k25_4867E;

extern const uint8  c25_48752[], c25_48763[], c25_48807[], c25_488AB[];
extern const uint8  c25_48D56[], c25_48ED2[];
extern const uint8  c25_4CBF8[], c25_4D25E[], c25_4E629[];
extern const uint8  c25_4EF8E[], c25_4EFB2[], c25_4F205[], c25_4F215[], c25_4F225[], c25_4F22B[];
extern const uint8  c25_52AA0[];
extern const uint16 k25_52AA6[], k25_52AB2[], k25_52ABE[], k25_52ACA[], k25_52AD6[];
extern const uint16 k25_52AE2[], k25_52AEE[], k25_52AFA[];

extern sint8  f_60158(sint16 a, sint16 b);
extern uint16 f_60174(uint16 a, sint16 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint16 f_60536(uint16 a, uint16 b);
extern uint16 f_605F6(uint16 a, uint16 b);
extern uint16 f_60610(uint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern void   f_60882(uint16 tbl, uint8 x);
extern void   f_608CA(uint16 tbl, uint8 x);
extern uint8  f_60A0C(uint16 tbl);
extern void   f_60B40(uint16 tbl, uint8 x);
extern void   f_60B66(uint16 tbl, uint8 x);
extern uint8  f_60C2C(uint16 tbl);
extern uint16 f_60BEA(uint16 tbl);
extern uint8  f_60BF6(uint16 tbl);
extern sint8  f_60D7E(uint16 tbl);

void f_2ED48(void)
{
    uint16 kfac;
    uint16 cyl;
    uint16 ret_val;
    uint16 tmp;

    if (!b25_FD0E_0) {
        if (v25_E044 > v25_CAFF) {
            tmp = v25_E044;
            tmp -= v25_CAFF;
        } else {
            tmp = v25_CAFF;
            tmp -= v25_E044;
        }
        if ((uint8)tmp >= c25_482BE)
            v25_CAFF = v25_E044;
        if (v25_C177 > v25_CB00) {
            tmp = v25_C177;
            tmp -= v25_CB00;
        } else {
            tmp = v25_CB00 - (uint16)v25_C177;
        }
        if ((uint8)tmp >= c25_48291)
            v25_CB00 = v25_C177;

        f_60882((uint16)c25_48807, v25_E044);
        f_608CA((uint16)c25_488AB, v25_E049);
        if (f_60A0C((uint16)c25_4D25E) <= v25_CB00 && !b25_FD2E_1 && !b25_FD2E_0) {
            b25_FD38_2 = 1;
            if (!b25_FD7E_13 && !b25_FD7E_14 && !b25_FD1C_12 && !b25_FD1C_13 &&
                !b25_FD80_1 && !b25_FD3C_10)
                b25_FD38_13 = 0;
            else
                b25_FD38_13 = 1;

            f_60B40((uint16)c25_48ED2, v25_CAFF);
            v25_CAFD = f_60C2C((uint16)c25_4F225);
            v25_CAFE = f_60C2C((uint16)c25_4F22B);

            f_60882((uint16)c25_48807, v25_E044);
            f_608CA((uint16)c25_48D56, v25_C177);
            tmp = f_60A0C((uint16)c25_4E629) + ((sint16)v25_CD1C - 0x80);
            if (tmp >= 0x8000U)
                v25_CB1D = 0;
            else if (tmp > 0x00FFU)
                v25_CB1D = 0xFF;
            else
                v25_CB1D = (uint8)tmp;

            tmp = -f_601F8(v25_CB1E, v25_CB1D);
            tmp += 0x80;
            tmp += 0x80 - (uint16)v25_C8F5;
            tmp -= s25_CAFC;
            if (tmp > 0x0080U)
                v25_FA43 = 0x80;
            else
                v25_FA43 = (uint8)tmp;
        } else {
            b25_FD38_2 = 0;
            b25_FD38_13 = 0;
        }
    }

    cyl = v25_F9C5;
    f_60882((uint16)c25_48752, v25_E044);
    f_608CA((uint16)c25_48763, v25_C177);
    kfac = (uint16)f_60A0C(k25_52AFA[cyl]);

    f_60B40((uint16)c25_48752, v25_CAFF);
    f_60B66((uint16)c25_48763, v25_CB00);
    v25_CB02 = (uint8)((v25_F917 << 2) + v25_F916);
    if (v25_F917 < v25_CCA9)
        v25_CCA2 = (uint8)(v25_F917 << 2);
    else
        v25_CCA2 = 0;

    v25_E385[v25_F9C4] = f_60BF6(k25_52AE2[v25_F9C4]);
    v25_E38B[v25_F9C4] = f_60BF6(k25_52AEE[v25_F9C4]);

    if (v25_FA44 != 0) {
        v25_FA44--;
        tmp = k25_4846E;
    } else {
        if (s25_E045 < 0)
            tmp = -s25_E045;
        else
            tmp = s25_E045;
        if ((uint8)tmp >= f_60C2C((uint16)c25_4EFB2)) {
            b25_FD38_8 = 1;
            v25_FA44 = f_60C2C((uint16)c25_4F205);
            tmp = k25_4846E;
        } else {
            b25_FD38_8 = 0;
            tmp = k25_4846C;
        }
    }

    if (v25_CB01 != 0) {
        b25_FD38_9 = 1;
        v25_CB01--;
        tmp = k25_4846E;
    } else {
        b25_FD38_9 = 0;
    }

    tmp = f_6075C(w25_C908[cyl], (uint16)v25_E391[cyl] << 8, tmp);
    if (tmp > k25_48468)
        tmp = k25_48468;
    if (tmp < k25_4846A) {
        tmp = k25_4846A;
        if (v25_E044 > c25_482D2 && b25_FD38_2 && !b25_FD1C_13 && !b25_FD1C_12)
            v25_CB1C |= (uint8)k25_52ACA[cyl];
        else
            v25_CB1C &= (uint8)k25_52AD6[cyl];
    } else {
        v25_CB1C &= (uint8)k25_52AD6[cyl];
    }
    w25_C908[cyl] = tmp;

    if (b25_FD38_2) {
        if (!b25_FD38_13) {
            tmp = f_60174(tmp, (sint16)f_60D7E((uint16)c25_4F215) << 8);
            if (b25_FD38_9)
                tmp = f_60536(tmp, (uint16)c25_48229 * kfac) >> 8;
            else
                tmp = f_60610(tmp, kfac << 8) >> 8;

            if (v25_FA42 == 0) {
                ret_val = v25_CB09[cyl];
            } else {
                ret_val = v25_CB22[v25_CB02 + cyl * 64];
                v25_CB03[cyl] = v25_CB02;
                v25_CCA3[cyl] = v25_CCA2;
                v25_FA42--;
            }

            if (v25_E391[cyl] >= tmp) {
                w25_FD54 |= k25_52AB2[cyl];
                w25_FD54 |= c25_52AA0[cyl];
                if (v25_E391[cyl] > f_605F6(tmp, (uint16)v25_CB1F << 8))
                    ret_val = f_60174(ret_val, v25_CAFE);
                else
                    ret_val = f_60174(ret_val, v25_CAFD);
            } else {
                w25_FD54 &= k25_52ABE[cyl];
                if (!b25_FD52_4 && !b25_FD54_15) {
                    tmp = v25_CB15[cyl] + f_60BEA((uint16)c25_4CBF8);
                    v25_CB15[cyl] = (uint8)tmp;
                    ret_val += tmp >> 8;
                    if (ret_val > 0x0080U) {
                        ret_val = 0x0080U;
                        w25_FD54 &= k25_52AA6[cyl];
                    }
                }
            }

            if ((uint8)ret_val < v25_FA43)
                ret_val = v25_FA43;
            if ((uint8)ret_val > v25_CD21) {
                if ((sint16)((uint8)ret_val - v25_CD21) > (sint16)c25_483F0)
                    ret_val = v25_CD21 + c25_483F0;
            } else {
                if ((uint8)(v25_CD21 - (uint8)ret_val) > c25_483F0)
                    ret_val = v25_CD21 - c25_483F0;
            }

            if (b25_FD7E_13 || b25_FD7E_14 || b25_FD2E_2 || b25_FD2E_1 ||
                b25_FD38_9 || b25_FD38_8 || (b25_FD6A_3 && b25_FD6A_2) ||
                b25_FD04_5 || b25_FD04_4 || b25_FD78_6 || b25_FD54_15 ||
                b25_FD6C_8 || b25_FD78_1 || b25_FD78_2 ||
                b25_FD7E_5 || b25_FD7E_6 || b25_FD7E_7 || b25_FD7E_8 ||
                b25_FD7E_9 || b25_FD7E_10 || b25_FD7C_15 ||
                b25_FD7E_0 || b25_FD7E_1 || b25_FD7E_2 || b25_FD7E_3 || b25_FD7E_4 ||
                b25_FD56_11 || f_60C2C((uint16)c25_4EF8E) > v25_C177 ||
                (b25_FD32_5 && !b25_FD46_1) ||
                b25_FD38_3 || b25_FD38_4 || c25_48233 != 0 ||
                b25_FD7A_3 || b25_FD7A_5 || b25_FD10_10 ||
                v25_C56F > c25_482DA || v25_C7CF > c25_482DA ||
                b25_FD08_11 || b25_FD08_13) {
                b25_FD38_10 = 0;
            } else {
                b25_FD38_10 = 1;
                if (v25_CCA3[cyl] == 0) {
                    v25_CB22[v25_CB03[cyl] + (cyl << 6)] = (uint8)ret_val;
                    v25_51000[(cyl << 6) + v25_CB03[cyl]] = (uint8)ret_val;
                } else {
                    for (tmp = 0; tmp <= v25_CCA3[cyl]; tmp += 4) {
                        v25_CB22[(v25_CB03[cyl] - tmp) + (cyl << 6)] = (uint8)ret_val;
                        v25_51000[((cyl << 6) + v25_CB03[cyl]) - tmp] = (uint8)ret_val;
                    }
                }
            }

            if (v25_CB03[cyl] != v25_CB02) {
                tmp = v25_CB22[v25_CB02 + cyl * 64];
                if (f_60204(tmp, ret_val) > c25_483EC) {
                    if (tmp > ret_val)
                        ret_val += c25_483EC;
                    else
                        ret_val -= c25_483EC;
                    if ((uint8)ret_val < v25_FA43)
                        ret_val = v25_FA43;
                    if ((uint8)ret_val > v25_CD21) {
                        if ((sint16)((uint8)ret_val - v25_CD21) > (sint16)c25_483F0)
                            ret_val = v25_CD21 + c25_483F0;
                    } else {
                        if ((sint16)(v25_CD21 - (uint8)ret_val) > (sint16)c25_483F0)
                            ret_val = v25_CD21 - c25_483F0;
                    }
                    if (b25_FD38_10) {
                        if (v25_CCA2 == 0) {
                            v25_CB22[v25_CB02 + cyl * 64] = (uint8)ret_val;
                            v25_51000[(cyl << 6) + v25_CB02] = (uint8)ret_val;
                        } else {
                            for (tmp = 0; tmp <= v25_CCA2; tmp += 4) {
                                v25_CB22[(v25_CB02 - tmp) + (cyl << 6)] = (uint8)ret_val;
                                v25_51000[((cyl << 6) + v25_CB02) - tmp] = (uint8)ret_val;
                            }
                        }
                    }
                } else {
                    ret_val = tmp;
                    if ((uint8)tmp < v25_FA43)
                        ret_val = v25_FA43;
                    if ((uint8)ret_val > v25_CD21) {
                        if ((sint16)((uint8)ret_val - v25_CD21) > (sint16)c25_483F0)
                            ret_val = v25_CD21 + c25_483F0;
                    } else {
                        if ((sint16)(v25_CD21 - (uint8)ret_val) > (sint16)c25_483F0)
                            ret_val = v25_CD21 - c25_483F0;
                    }
                }
                v25_CB03[cyl] = v25_CB02;
                v25_CCA3[cyl] = v25_CCA2;
            }
        } else {
            ret_val = f_60174(v25_CB09[cyl], v25_CAFD);
            if ((uint8)ret_val < v25_FA43)
                ret_val = v25_FA43;
            if ((uint16)(uint8)ret_val > (uint16)v25_CD21) {
                if ((sint16)((uint8)ret_val - v25_CD21) > (sint16)c25_483F0)
                    ret_val = v25_CD21 + c25_483F0;
            } else {
                if ((sint16)(v25_CD21 - (uint8)ret_val) > (sint16)c25_483F0)
                    ret_val = v25_CD21 - c25_483F0;
            }
            b25_FD38_10 = 0;
            w25_FD54 |= c25_52AA0[cyl];
        }
        v25_CB09[cyl] = (uint8)ret_val;
        ret_val += s25_CAFC;
        if ((uint8)ret_val > 0x80)
            ret_val = 0x80;
        v25_CB0F[cyl] = (uint8)ret_val;
    } else {
        tmp = v25_CB0F[cyl];
        ret_val = v25_CB15[cyl] + k25_4867E;
        v25_CB15[cyl] = (uint8)ret_val;
        tmp += ret_val >> 8;
        if (tmp > 0x0080U) {
            tmp = 0x0080U;
            w25_FD54 &= k25_52AA6[cyl];
            v25_CB15[cyl] = 0;
        }
        if ((uint8)tmp > v25_CD20) {
            if ((sint16)((uint8)tmp - v25_CD20) > (sint16)c25_483F0)
                tmp = v25_CD20 + c25_483F0;
        } else {
            if ((sint16)(v25_CD20 - (uint8)tmp) > (sint16)c25_483F0)
                tmp = v25_CD20 - c25_483F0;
        }
        ret_val = tmp - (sint16)s25_CAFC;
        if (ret_val > 0x0080U)
            ret_val = 0x0080U;
        b25_FD38_10 = 0;
        w25_FD54 &= k25_52ABE[cyl];
        v25_CB09[cyl] = (uint8)ret_val;
        v25_CB0F[cyl] = (uint8)tmp;
    }

    b25_FD62_3 = 1;
    if (!b25_FD2E_4 && !b25_FD2E_5) {
        v25_E373[0] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[0] - 0x80), s25_E46D[0]));
        v25_E373[1] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[1] - 0x80), s25_E46D[1]));
        v25_E373[2] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[2] - 0x80), s25_E46D[2]));
        v25_E373[3] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[3] - 0x80), s25_E46D[3]));
        v25_E373[4] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[4] - 0x80), s25_E46D[4]));
        v25_E373[5] = (uint8)~f_60188(v25_E021, f_60158((sint8)(v25_CB0F[5] - 0x80), s25_E46D[5]));
    } else {
        v25_E373[0] = (uint8)~f_60188(v25_E021, s25_E46D[0]);
        v25_E373[1] = (uint8)~f_60188(v25_E021, s25_E46D[1]);
        v25_E373[2] = (uint8)~f_60188(v25_E021, s25_E46D[2]);
        v25_E373[3] = (uint8)~f_60188(v25_E021, s25_E46D[3]);
        v25_E373[4] = (uint8)~f_60188(v25_E021, s25_E46D[4]);
        v25_E373[5] = (uint8)~f_60188(v25_E021, s25_E46D[5]);
    }

    if (b25_FD0A_10) {
        tmp = (uint8)~v25_CD19;
        if (tmp > v25_E373[0]) v25_E373[0] = (uint8)tmp;
        if (tmp > v25_E373[1]) v25_E373[1] = (uint8)tmp;
        if (tmp > v25_E373[2]) v25_E373[2] = (uint8)tmp;
        if (tmp > v25_E373[3]) {
            v25_E373[3] = (uint8)tmp;
            if (tmp > v25_E373[4]) {
                v25_E373[4] = (uint8)tmp;
                if (tmp > v25_E373[5])
                    v25_E373[5] = (uint8)tmp;
            }
        }
    }

    v25_CCB9 = (uint8)((sint16)((uint8)~v25_E373[0] + (uint8)~v25_E373[4] + (uint8)~v25_E373[2]) / 3);
    v25_CA91 = f_601F8(v25_CD23, v25_CCB9);

    v25_CCBA = (uint8)((sint16)((uint8)~v25_E373[3] + (uint8)~v25_E373[1] + (uint8)~v25_E373[5]) / 3);
    v25_CA92 = f_601F8(v25_CD23, v25_CCBA);

    v25_CD18 = (uint8)((sint16)(v25_CCB9 + v25_CCBA) >> 1);
    if (f_601F8(v25_E373[v25_F9C2], v25_CD15) > c25_483ED) {
        if (v25_CCF7 < c25_483F5)
            v25_CCF7 = c25_483F5;
    }
    v25_CD15 = v25_E373[v25_F9C2];
}

#endif
