#include "ms42.h"

#if SW_GEN >= 0x0110C6

extern bit b_FD18_2, b_FD18_3;
extern bit b_FD1A_14, b_FD1A_15;
extern bit b_FD1C_8;
extern bit b_FD24_1, b_FD24_2;
extern bit b_FD42_1;
extern bit b_FD8C_13, b_FD8C_14;

extern uint8 v_C17F, v_C187, v_C425;
extern sint8 s_C337;                        /* 0110C6: 0xC337 */
extern uint8 v_C338, v_C339, v_C33A, v_C33B, v_C33C, v_C33D, v_C33E, v_C33F, v_C340;
extern sint8 s_C37A;                        /* 0110C6: 0xC37A */
extern uint16 w_CE90, w_CE92, w_CE94, w_CE96, w_CE98, w_CE9A, w_CE9C, w_CE9E;
extern uint32 l_CEA0;                       /* 0110C6: 0xCEA0 */
extern uint16 w_CEA2;                       /* 0110C6: 0xCEA2 */
extern uint8 v_D038;
extern uint16 w_D340;
extern uint8 v_E277;
extern uint16 w_FA48;

extern const uint8 c_48218, c_48242, c_48245, c_4824D, c_4825F, c_48264, c_48265, c_48268, c_4828B;
extern const uint8 c_483AF, c_483D9;
extern const uint16 c_48644, c_48646, c_48732;
extern const sint8 c_48845, c_48846;

extern const uint8 c_488FA[];               /* 0110C6: 0x488FA (DPP0 0x08FA) */
extern const uint8 c_48903[];               /* 0110C6: 0x48903 (DPP0 0x0903) */
extern const uint8 c_48D79[];               /* 0110C6: 0x48D79 (DPP0 0x0D79) */
extern const uint8 c_48D80[];               /* 0110C6: 0x48D80 (DPP0 0x0D80) */
extern const uint8 c_4908D[];               /* 0110C6: 0x4908D (DPP0 0x108D) */
extern const uint8 c_494FC[];               /* 0110C6: 0x494FC (DPP0 0x14FC) */
extern const uint8 c_4950E[];               /* 0110C6: 0x4950E (DPP0 0x150E) */
extern const uint8 c_499E2[];               /* 0110C6: 0x499E2 (DPP0 0x19E2) */
extern const uint8 c_49A62[];               /* 0110C6: 0x49A62 (DPP0 0x1A62) */
extern const uint8 c_4DEF7[];               /* 0110C6: 0x4DEF7 (DPP2 0x9EF7) */
extern const uint8 c_4DF27[];               /* 0110C6: 0x4DF27 (DPP2 0x9F27) */
extern const uint8 c_4F79C[];               /* 0110C6: 0x4F79C (DPP2 0xB79C) */

extern uint32 f_163FE(uint32 a, uint32 b);  /* 0110C6: 0x163FE */
extern uint16 f_1FB62(uint16 a, uint8 b);   /* 0110C6: 0x1FB62 */
extern sint16 f_60148(sint16 a, sint16 b);  /* 0110C6: 0x60148 */
extern uint8 f_6019E(uint8 a, uint8 b);     /* 0110C6: 0x6019E */
extern uint16 f_601AE(uint16 a, uint16 b);  /* 0110C6: 0x601AE */
extern sint16 f_601E8(sint16 a, sint16 b);  /* 0110C6: 0x601E8 */
extern uint8 f_601F8(uint8 a, uint8 b);     /* 0110C6: 0x601F8 */
extern uint32 f_60422(uint32 a, uint16 b);  /* 0110C6: 0x60422 */
extern sint16 f_604AE(sint16 a, uint16 b);  /* 0110C6: 0x604AE */
extern uint16 f_60658(uint16 a, uint16 b);  /* 0110C6: 0x60658 */
extern void f_60882(uint16 ax, uint8 v);    /* 0110C6: 0x60882 */
extern void f_608CA(uint16 ax, uint8 v);    /* 0110C6: 0x608CA */
extern void f_6095A(uint16 ax, uint16 v);   /* 0110C6: 0x6095A */
extern uint8 f_60A0C(uint16 tbl);           /* 0110C6: 0x60A0C */
extern uint16 f_60AA4(uint16 tbl);          /* 0110C6: 0x60AA4 */
extern void f_60B40(uint16 ax, uint8 v);    /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 tbl);           /* 0110C6: 0x60BDE */

void f_15084(void) /* 0110C6: 0x15084 */
{

    switch (v_C338) {
    case 1: {
        uint16 u_tmp;
        if (b_FD42_1 && c_48242 != 0 &&
            (c_48242 == 0xFF || v_C339 < c_48242) &&
            !b_FD8C_13 && !b_FD8C_14) {
            if (v_C33E == 0xFF && b_FD1C_8) {
                w_CE92 = w_D340;
                f_60B40((uint16)c_4908D, v_C187);
                v_C33E = f_60BDE((uint16)c_4F79C);
            }
            if (b_FD1C_8) {
                if (c_4828B != 0) {
                    if (f_601F8(v_C425, c_48245) < v_C187 &&
                        f_6019E(v_C425, c_48245) >= v_C187) {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, 0)) > 0x7E) {
                            s_C337 = 0x7E;
                            goto set_s2;
                        } else if ((sint16)u_tmp < -33) {
                            s_C337 = 0xDF;
                            goto set_s2;
                        } else {
                            s_C337 = (sint8)u_tmp;
                            goto set_s2;
                        }
                    } else if (v_C187 >= v_C17F && v_C187 >= c_48268) {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48846)) > 0x7E) {
                            s_C337 = 0x7E;
                            goto set_s2;
                        } else if ((sint16)u_tmp < -33) {
                            s_C337 = 0xDF;
                            goto set_s2;
                        } else {
                            s_C337 = (sint8)u_tmp;
                            goto set_s2;
                        }
                    } else {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48845)) > 0x7E) {
                            s_C337 = 0x7E;
                            goto set_s2;
                        } else if ((sint16)u_tmp < -33) {
                            s_C337 = 0xDF;
                            goto set_s2;
                        } else {
                            goto set_c337_s2;
                        }
                    }
                } else if (!b_FD1A_14 && !b_FD1A_15) {
                    if (s_C37A < (sint8)0xDF)
                        s_C337 = 0xDF;
                    else
                        s_C337 = s_C37A;
                    v_C338 = 2;
                } else if (b_FD1A_15) {
                    if (f_601F8(v_C425, c_48245) < v_C187 &&
                        f_6019E(v_C425, c_48245) >= v_C187) {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, 0)) > 0x7E)
                            s_C337 = 0x7E;
                        else if ((sint16)u_tmp < -33)
                            s_C337 = 0xDF;
                        else
                            s_C337 = (sint8)u_tmp;
                    } else if (v_C187 >= v_C17F && v_C187 >= c_48268) {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48846)) > 0x7E)
                            s_C337 = 0x7E;
                        else if ((sint16)u_tmp < -33)
                            s_C337 = 0xDF;
                        else
                            s_C337 = (sint8)u_tmp;
                    } else {
                        if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48845)) > 0x7E)
                            s_C337 = 0x7E;
                        else if ((sint16)u_tmp < -33)
                            s_C337 = 0xDF;
                        else
                            s_C337 = (sint8)u_tmp;
                    }
                    v_C338 = 2;
                }
            }
            goto chk_s2;
set_c337_s2:
            s_C337 = (sint8)u_tmp;
set_s2:
            v_C338 = 2;
chk_s2:
            if (v_C338 == 2) {
                b_FD1C_8 = 0;
                w_CE90 = w_D340;
                w_CE96 = w_CE94 = w_CE90 - w_CE92;
                if (f_601F8(v_C17F, v_C187) > c_48265)
                    goto set_ce96;
                if (v_C33B <= 0)
                    goto state2;
                goto set_ce96;
            }
            if (v_C339 >= 0xFF)
                break;
            goto inc_c339;
set_ce96:
            w_CE96 = c_48644;
            goto state2;
        } else {
            if (v_C33E == 0xFF) {
                f_60B40((uint16)c_4908D, v_C187);
                v_C33E = f_60BDE((uint16)c_4F79C);
            }
            if (f_601F8(v_C425, c_48245) < v_C187 &&
                f_6019E(v_C425, c_48245) >= v_C187) {
                w_CE96 = c_48644;
                if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, 0)) > 0x7E)
                    s_C337 = 0x7E;
                else if ((sint16)u_tmp < -33)
                    s_C337 = 0xDF;
                else
                    s_C337 = (sint8)u_tmp;
            } else if (v_C187 >= v_C17F && v_C187 >= c_48268) {
                w_CE96 = c_48646;
                if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48846)) > 0x7E)
                    s_C337 = 0x7E;
                else if ((sint16)u_tmp < -33)
                    s_C337 = 0xDF;
                else
                    s_C337 = (sint8)u_tmp;
            } else {
                w_CE96 = c_48644;
                if ((sint16)(u_tmp = f_601E8((sint16)((uint16)(v_C425 * 3) >> 2) - 0x30, c_48845)) > 0x7E)
                    s_C337 = 0x7E;
                else if ((sint16)u_tmp < -33)
                    s_C337 = 0xDF;
                else
                    s_C337 = (sint8)u_tmp;
            }
            v_C338 = 2;
            b_FD24_1 = 1;
        }
    }
    case 2:
    state2: {
        sint16 tmp;
        if (!b_FD24_1) {
            v_D038 = c_48218;
            if (v_C17F > c_483D9 && w_CE94 > c_48732) {
                if (f_601F8(v_C17F, v_C187) > c_483AF)
                    b_FD24_2 = 0;
                else
                    b_FD24_2 = 1;
            }
        }
        f_60882((uint16)c_48D80, (uint8)(s_C337 + 0x80));
        f_6095A((uint16)c_4950E, w_CE96);
        v_C33F = f_60A0C((uint16)c_4DF27);
        tmp = f_601E8((sint16)(((uint16)v_C33E << 2) - 0x21), s_C337);
        tmp = f_604AE(tmp, (uint16)v_C33F << 8);
        tmp = f_60148(tmp, s_C337);
        if (tmp > 0x03DB)
            tmp = 0x03DB;
        else if (tmp < -33)
            tmp = -33;
        v_E277 = v_C33C = (uint8)((uint16)(0x21 + tmp) >> 2);
        if (v_E277 > c_48264) {
            b_FD18_2 = 1;
        } else {
            f_60882((uint16)c_488FA, v_C33C);
            f_608CA((uint16)c_48903, v_C187);
            w_CE9C = f_60AA4((uint16)c_49A62);
            w_CE98 = f_601AE(w_CE9C, f_1FB62(f_60658(w_CE9C, (uint16)c_4824D << 3), v_C33A));
        }

        f_60882((uint16)c_48D79, (uint8)(s_C337 + 0x80));
        f_6095A((uint16)c_494FC, w_CE96);
        v_C340 = f_60A0C((uint16)c_4DEF7);
        tmp = f_601E8((sint16)(((uint16)v_C33E << 2) - 0x21), s_C337);
        tmp = f_604AE(tmp, (uint16)v_C340 << 8);
        tmp = f_60148(tmp, s_C337);
        if (tmp > 0x03DB)
            tmp = 0x03DB;
        else if (tmp < -33)
            tmp = -33;
        v_C33D = (uint8)((uint16)(0x21 + tmp) >> 2);
        if (v_C33D > c_48264) {
            b_FD18_3 = 1;
        } else {
            f_60882((uint16)c_488FA, v_C33D);
            f_608CA((uint16)c_48903, v_C187);
            w_CE9E = f_60AA4((uint16)c_499E2);
            w_CE9A = f_601AE(w_CE9E, f_1FB62(f_60658(w_CE9E, (uint16)c_4824D << 3), v_C33B));
        }

        if (b_FD18_2 && b_FD18_3) {
            v_C338 = 4;
            break;
        }
        l_CEA0 = 0;
        v_C338 = 3;
    }
    case 3:
        l_CEA0 = f_163FE(l_CEA0, f_60422(w_FA48, (uint16)f_601F8(f_6019E((uint8)(sint8)v_E277, c_4825F), 8) << 4));
        if (!b_FD18_2 && w_CEA2 >= w_CE98)
            b_FD18_2 = 1;
        if (!b_FD18_3 && w_CEA2 >= w_CE9A)
            b_FD18_3 = 1;
        if (b_FD18_2 && b_FD18_3)
            v_C338 = 4;
        break;
    default:
        break;
    }
    return;
inc_c339:
    v_C339++;
}

#endif
