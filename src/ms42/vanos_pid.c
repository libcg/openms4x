/*
 * vanos_pid.c - MS42 VANOS camshaft position controller and jam diagnostic
 */
#include "ms42.h"

#if SW_GEN >= 0x0110AB

typedef struct {
    uint32 ul_00;       /* +0x00 */
    uint32 ul_04;       /* +0x04 */
    uint32 ul_08;       /* +0x08 */
    uint16 w_0C;        /* +0x0C */
    uint16 w_0E;        /* +0x0E */
    uint32 ul_10;       /* +0x10 */
    uint16 w_14;        /* +0x14 */
    uint16 pad_16;      /* +0x16 */
    uint16 w_18;        /* +0x18 */
    uint16 w_1A;        /* +0x1A */
    uint16 w_1C;        /* +0x1C */
    uint16 w_1E;        /* +0x1E */
    uint16 w_20;        /* +0x20 */
    uint16 pad_22;      /* +0x22 */
    uint16 w_24;        /* +0x24 */
    uint8  pad_26;      /* +0x26 */
    sint8  sb_27;       /* +0x27 */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_28;             /* +0x28 */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_2A;             /* +0x2A */
    sint16 sw_2C;       /* +0x2C */
    sint16 sw_2E;       /* +0x2E */
    sint16 sw_30;       /* +0x30 */
    sint16 sw_32;       /* +0x32 */
    sint16 sw_34;       /* +0x34 */
    sint16 sw_36;       /* +0x36 */
    sint16 sw_38;       /* +0x38 */
#if SW_GEN >= 0x0110C6
    uint16 pad_3A;      /* +0x3A */
#endif
    uint8  v_3C;        /* +0x3C */
    uint8  v_3D;        /* +0x3D */
    uint8  v_3E;        /* +0x3E */
    uint8  v_3F;        /* +0x3F */
    uint8  v_40;        /* +0x40 */
    uint8  v_41;        /* +0x41 */
    uint8  v_42;        /* +0x42 */
    uint8  v_43;        /* +0x43 */
    uint8  v_44;        /* +0x44 */
    uint8  v_45;        /* +0x45 */
    uint8  v_46;        /* +0x46 */
    uint8  pad_47;      /* +0x47 */
    uint8  v_48;        /* +0x48 */
    uint8  v_49;        /* +0x49 */
    uint8  v_4A;        /* +0x4A */
    uint8  v_4B;        /* +0x4B */
    uint8  v_4C;        /* +0x4C */
    uint8  v_4D;        /* +0x4D */
    uint8  a_4E[256];   /* +0x4E..+0x14D */
    uint8  v_14E;       /* +0x14E */
    uint8  v_14F;       /* +0x14F */
    uint8  pad_150[2];  /* +0x150..+0x151 */
    uint8  v_152;       /* +0x152 */
    uint8  v_153;       /* +0x153 */
    uint8  pad_154[3];  /* +0x154..+0x156 */
    uint8  v_157;       /* +0x157 */
    uint8  v_158;       /* +0x158 */
    uint8  pad_159[2];  /* +0x159..+0x15A */
    uint8  v_15B;       /* +0x15B */
    uint8  v_15C;       /* +0x15C */
    uint8  a_15D[6];    /* +0x15D..+0x162 */
    uint8  v_163;       /* +0x163 */
    uint8  v_164;       /* +0x164 */
#if SW_GEN >= 0x0110C6
    uint8  pad_165[2];  /* +0x165..+0x166 */
#endif
    sint8  sb_167;      /* +0x167 */
    sint8  sb_168;      /* +0x168 */
    sint8  sb_169;      /* +0x169 */
} VanosCtrl;

typedef struct {
    const uint8 *p_00;  /* +0x00 */
    uint8       *p_02;  /* +0x02 */
    const uint8 *p_04;  /* +0x04 */
    const uint8 *p_06;  /* +0x06 */
    const uint8 *p_08;  /* +0x08 */
    const uint8 *p_0A;  /* +0x0A */
    const uint8 *p_0C;  /* +0x0C */
    const uint8 *p_0E;  /* +0x0E */
    const uint8 *p_10;  /* +0x10 */
} VanosCfg;

/* SFRs / bits */
extern volatile uint16 T1_FE52;
extern uint16 w_FD36;
extern bit b_FD36_2, b_FD36_3, b_FD36_5, b_FD36_6, b_FD36_7, b_FD36_8, b_FD36_9;
extern bit b_FD36_10, b_FD36_11, b_FD36_13, b_FD36_14, b_FD36_15;
extern bit b_FD66_2;
extern bit b_FD84_5;

/* RAM */
extern uint8  v_C30B, v_C426, v_C42E;
extern uint32 ul_D03A;
extern uint16 w_F972;
extern uint8  v_FA0F;
extern volatile uint16 w_FBB8;

/* Calibration */
extern const uint8 c_4817F, c_4822E, c_48305, c_48308, c_4836B, c_4836C;
extern const uint8 c_489C3[], c_489CC[], c_48CA9[], c_48CB2[], c_48CCA[];
extern const uint8 c_48E65[], c_48E6A[], c_49068[];
extern const uint8 c_4E79B[], c_4E7A5[], c_4F6E6[];

/* Helpers */
extern uint16 f_60000(sint16 x);
extern sint16 f_60148(sint16 a, sint16 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601E8(sint16 a, sint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern sint8  f_6022C(uint8 a, uint8 b);
extern uint8  f_60266(uint8 a, uint8 b);
extern sint16 f_60270(sint16 a, uint16 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint16 f_603C4(uint32 a, uint16 b);
extern sint16 f_60672(sint16 a, uint16 b);
extern uint8  f_60846(sint16 x, sint16 lo, sint16 hi);
extern void   f_60882(const uint8 *tbl, uint16 x);
extern void   f_608CA(const uint8 *tbl, uint8 x);
extern uint8  f_609A4(const uint8 *tbl);
extern uint8  f_60A0C(const uint8 *tbl);
extern uint16 f_60AA4(const uint8 *tbl);
extern void   f_60B40(const uint8 *tbl, uint8 x);
extern uint8  f_60BDE(const uint8 *tbl);

#define U32_04(p) (*(uint32 *)&(p)->ul_04)
#define U32_08(p) (*(uint32 *)&(p)->ul_08)
#define U32_0C(p) (*(uint32 *)&(p)->w_0C)
#define U32_10(p) (*(uint32 *)&(p)->ul_10)

#define SNAP_T1_U0C(p) { \
    (p)->w_0E = w_FBB8; \
    (p)->w_0C = T1_FE52; \
    if ((p)->w_0E != w_FBB8) { \
        (p)->w_0E = w_FBB8; \
        (p)->w_0C = T1_FE52; \
    } \
}

void f_2DFAA(VanosCtrl *p, const VanosCfg *cfg, uint16 *flags) /* 0110C6: 0x2DFAA */
{
    uint16 r9;
    uint16 r8;

    w_FD36 = *flags;

    if (b_FD36_6 || b_FD36_2) {
        if (b_FD36_6) {
            p->sw_36 = -((sint16)f_60220(p->sw_36, f_603C4(U32_10(p) - U32_0C(p), 0x009C)));
            p->sw_38 = 0;
            p->w_1C = f_601AE(p->w_1C, f_60000(p->sw_30));
        }
        p->sw_36 = f_60270(p->sw_36, f_603C4(ul_D03A - U32_10(p), 0x009C));
        U32_10(p) = ul_D03A;
        p->u_28.w = (uint16)p->v_48 << 8;
    } else {
        p->sw_36 = f_60270(p->sw_36, f_603C4(U32_04(p) - U32_0C(p), 0x009C));
        if (p->sw_36 < 0) {
            r9 = -p->sw_36;
            p->sw_36 = 0;
        } else {
            r9 = 0;
        }
        p->w_1C = f_601AE(p->w_1C, r9);
        if (p->sw_34 > 0) {
            if (p->sw_38 > 0) {
                if (p->sw_38 > p->sw_34) {
                    p->sw_38 = p->sw_38 - p->sw_34;
                    p->sw_34 = 0;
                } else {
                    p->sw_34 = p->sw_34 - p->sw_38;
                    p->sw_38 = 0;
                }
            }
        } else if (p->sw_38 < 0) {
            if (p->sw_38 < p->sw_34) {
                p->sw_38 = p->sw_38 - p->sw_34;
                p->sw_34 = 0;
            } else {
                p->sw_34 = p->sw_34 - p->sw_38;
                p->sw_38 = 0;
            }
        }
        if (f_60000(p->sw_34) > r9) {
            if (p->sw_34 > 0) {
                p->u_28.w += f_6034A(r9 >> 2, p->w_18);
                if (p->u_28.b.hi > p->v_48)
                    p->u_28.w = (uint16)p->v_48 << 8;
            } else {
                p->u_28.w -= f_6034A(r9 >> 2, p->w_18);
                if (p->u_28.b.hi < p->v_48)
                    p->u_28.w = (uint16)p->v_48 << 8;
            }
        } else {
            p->u_28.w = (uint16)p->v_48 << 8;
            r9 -= f_60000(p->sw_34);
            if (p->sw_38 != 0) {
                if (p->sw_38 > 0)
                    p->sw_38 = f_60220(p->sw_38, r9);
                else
                    p->sw_38 = -((sint16)f_60220(-p->sw_38, r9));
            }
        }
    }

    p->a_4E[++p->v_4D] = p->u_28.b.hi;
    p->v_48 = p->v_49;
    p->sb_169 = f_6022C(p->v_48, p->u_28.b.hi);
    if (p->sb_169 != 0) {
        f_60882(c_489C3, v_C42E);
        f_608CA(c_489CC, v_C426);
        if (p->sb_169 > 0) {
            b_FD36_3 = 0;
            p->w_18 = f_60AA4(cfg->p_04);
        } else {
            b_FD36_3 = 1;
            p->w_18 = f_60AA4(cfg->p_06);
        }
        p->sw_34 = f_60672((sint16)p->sb_169 << 8, p->w_18);
        if (p->sw_34 == 0)
            p->u_28.w = (uint16)p->v_48 << 8;
    } else {
        p->sw_34 = 0;
    }

    f_60882(c_489C3, v_C42E);
    f_608CA(c_489CC, v_C426);
    if (b_FD36_3)
        r9 = f_60A0C(cfg->p_08);
    else
        r9 = f_60A0C(cfg->p_0A);

    r9 = (r9 << 8) / f_603C4((U32_04(p) - U32_08(p)) << 8, 0x09C4);
    if (r9 > 0x00FF)
        r9 = 0x00FF;
    r8 = p->a_4E[(uint8)(p->v_4D - (uint8)r9)];

    r9 = f_6034A(f_603C4((U32_04(p) - U32_08(p)) >> 2, 0), p->w_18);
    if (p->u_2A.b.hi > r8) {
        if ((uint16)p->u_2A.b.hi - r8 > (r9 >> 8))
            p->u_2A.w -= r9;
        else
            p->u_2A.w = r8 << 8;
    } else {
        if (r8 - (uint16)p->u_2A.b.hi > (r9 >> 8))
            p->u_2A.w += r9;
        else
            p->u_2A.w = r8 << 8;
    }

    if (b_FD66_2)
        p->v_4A = f_60846((sint16)p->v_4B + p->sw_2E, 0, 0x00FF);
    else
        p->v_4A = f_60846((sint16)p->v_4B + p->sw_2E + (sint16)p->sb_27, 0, 0x00FF);

    p->sb_168 = f_6022C(p->v_4A, p->v_48);
    p->v_4C = (uint8)f_60000(p->sb_168);
    p->sb_167 = f_6022C(p->v_4A, p->u_2A.b.hi);
    if (p->sb_167 != 0) {
        f_60882(c_489C3, v_C42E);
        f_608CA(c_489CC, v_C426);
        if (!b_FD36_9)
            p->v_3F = f_60A0C(cfg->p_08);
        else
            p->v_3F = f_60A0C(cfg->p_0A);
        f_60882(c_48E6A, v_C42E);
        r9 = f_609A4(cfg->p_10);
        f_60882(c_48CA9, f_60000(p->sb_167));
        f_608CA(c_48CB2, p->v_3F);
        if (p->sb_167 < 0) {
            p->sw_32 = -((sint16)(((uint16)f_60A0C(cfg->p_0E) * r9) >> 6));
            if (p->sw_38 < 0)
                p->sw_38 = f_60148(p->sw_38, p->sw_32);
            else
                p->sw_38 = p->sw_32;
        } else {
            p->sw_32 = ((uint16)f_60A0C(cfg->p_0C) * r9) >> 6;
            if (p->sw_38 > 0)
                p->sw_38 = f_60148(p->sw_38, p->sw_32);
            else
                p->sw_38 = p->sw_32;
        }
    } else {
        p->sw_32 = p->sw_38 = 0;
    }

    p->sw_30 = f_601E8(p->sw_34, p->sw_38);
    if (b_FD36_2 || b_FD36_6 || (p->sw_30 < 0 && b_FD36_9) || (p->sw_30 >= 0 && !b_FD36_9)) {
        r9 = f_60000(p->sw_30);
        p->w_24 = 0;
    } else {
        p->w_24 = f_603C4(ul_D03A - U32_04(p), 0x009C);
        r9 = f_60220(f_60000(p->sw_30), f_60220(p->w_24, p->sw_36));
    }

    if (p->sw_30 < 0)
        r8 = p->v_41;
    else
        r8 = p->v_42;

    if (r9 == 0 || (r9 < r8 && (b_FD36_2 || b_FD36_6 || (p->sw_30 < 0 && b_FD36_9) || (p->sw_30 >= 0 && !b_FD36_9))) || b_FD36_14) {
        _bfld(w_FD36, 0x0007, 0x0004);
    } else if (p->sw_30 < 0) {
        b_FD36_8 = b_FD36_9;
        b_FD36_9 = 0;
        if (b_FD36_8) {
            p->sw_36 = p->v_43;
        } else {
            if (p->sw_36 < 0)
                p->sw_36 = -p->sw_36;
            if ((uint16)p->sw_36 > p->v_43)
                p->sw_36 = p->v_43;
        }
        p->sw_30 = f_601E8(p->sw_30, p->sw_36);
        _bfld(w_FD36, 0x0007, 0x0001);
    } else {
        b_FD36_8 = !b_FD36_9;
        b_FD36_9 = 1;
        if (b_FD36_8) {
            p->sw_36 = p->v_44;
        } else {
            if (p->sw_36 < 0)
                p->sw_36 = -p->sw_36;
            if ((uint16)p->sw_36 > p->v_44)
                p->sw_36 = p->v_44;
        }
        p->sw_30 = f_60148(p->sw_30, p->sw_36);
        _bfld(w_FD36, 0x0007, 0x0002);
    }

    if ((p->v_4A <= p->v_3C && b_FD36_9) || (p->v_4A >= p->v_3D && !b_FD36_9))
        b_FD36_10 = 1;

    f_60882(c_48E65, v_C42E);
    if (b_FD36_8 || p->v_164 >= *cfg->p_00 || (p->v_4C <= c_48308 && b_FD36_10) ||
        f_609A4(c_4E79B) <= v_C426 || f_609A4(c_4E7A5) >= v_C426) {
        p->w_1C = 0;
        p->v_163 = p->v_4A;
        p->v_164 = 0;
        b_FD36_7 = 1;
    } else {
        if (b_FD36_9) {
            if (p->v_163 < p->v_4A) {
                if ((sint16)((uint16)p->v_4A - (uint16)p->v_163) > 1) {
                    p->v_164 = f_6019E(p->v_164, (uint8)(p->v_4A - p->v_163));
                    p->v_163 = p->v_4A;
                }
            } else {
                p->v_163 = p->v_4A;
            }
        } else {
            if (p->v_163 > p->v_4A) {
                if ((sint16)((uint16)p->v_163 - (uint16)p->v_4A) > 1) {
                    p->v_164 = f_6019E(p->v_164, (uint8)(p->v_163 - p->v_4A));
                    p->v_163 = p->v_4A;
                }
            } else {
                p->v_163 = p->v_4A;
            }
        }
        if (p->w_1C > (((uint16)c_4836B * r8) >> 4)) {
            if (!b_FD36_2 && (uint16)(w_F972 - p->w_1E) > ((uint16)((sint16)p->v_3F * (sint16)c_4836C) >> 4)) {
                p->v_3E = 4;
                b_FD36_11 = 1;
                b_FD36_5 = 0;
            }
        } else {
            p->w_1E = w_F972;
        }
    }

    if (!b_FD36_14) {
        switch (p->v_3E) {
        case 0:
            p->ul_00 = w_F972;
            if (b_FD36_2) {
                p->v_3E = 1;
            } else {
                SNAP_T1_U0C(p);
                p->v_3E = 3;
            }
            break;

        case 1:
        case 2:
            if (b_FD36_2) {
                if (b_FD36_13) {
                    switch (p->v_153) {
                    case 1:
                        p->w_14 = w_F972;
                        p->v_153 = 2;
                        break;
                    case 3:
                        r9 = w_F972 - p->w_14;
                        if (r9 > 0x00FF)
                            p->v_157 = 0xFF;
                        else
                            p->v_157 = (uint8)r9;
                        p->w_14 = w_F972;
                        p->v_153 = 4;
                        break;
                    case 5:
                        r9 = w_F972 - p->w_14;
                        if (r9 > 0x00FF)
                            p->v_158 = 0xFF;
                        else
                            p->v_158 = (uint8)r9;
                        p->v_15B = 2;
                        b_FD36_13 = 0;
                        break;
                    }
                } else if (b_FD36_15 && p->w_20 != 0) {
                    b_FD36_14 = 1;
                    p->w_14 = w_F972;
                } else if (p->v_3E == 1) {
#if SW_GEN >= 0x0110C6
                    if (w_F972 - p->ul_00 >= (uint32)((uint16)((sint16)p->v_3F * (sint16)c_4822E) >> 4)) {
#else
                    if (w_F972 - p->ul_00 >= (uint32)(((uint16)p->v_3F * 192u) >> 7)) {
#endif
                        p->v_14F = c_4817F;
                        p->ul_00 = U32_04(p);
                        p->v_45 = p->v_4A;
                        p->v_3E = 2;
                    }
                } else if (p->v_14F > 0) {
                    p->v_14F--;
                }
            } else {
                if (p->v_3E == 2 && b_FD36_10) {
                    b_FD36_5 = 1;
                    p->v_46 = p->v_4A;
                    p->w_1A = w_F972;
                    if (p->v_14F == 0 && !b_FD84_5) {
                        p->ul_00 = U32_04(p) - p->ul_00;
                        if (p->ul_00 <= 0xFFFFUL) {
                            p->sw_2C = f_60362(f_60266(p->v_4A, p->v_45), 0xF424, (uint16)(p->ul_00 >> 2));
                        } else {
                            p->ul_00 >>= 8;
                            if (p->ul_00 > 0xFFFFUL)
                                p->ul_00 = 0xFFFFUL;
                            p->sw_2C = f_60362(f_60266(p->v_4A, p->v_45), 0x03D0, (uint16)p->ul_00);
                        }
                        if (p->sw_2C > 0x00FF)
                            p->sw_2C = 0x00FF;
                        f_60B40(c_49068, (uint8)p->sw_2C);
                        r9 = f_60BDE(c_4F6E6);
                        if (p->v_4A <= p->v_45) {
                            p->sw_2C = -p->sw_2C;
                            r9 = -(sint16)(uint8)r9;
                        }
                        f_60882(c_48CCA, v_C30B);
                        p->v_14E = cfg->p_02[v_FA0F] = p->a_15D[v_FA0F] = f_60188(p->a_15D[v_FA0F], (sint8)r9);
                    }
                }
                SNAP_T1_U0C(p);
                p->v_3E = 3;
            }
            break;

        case 3:
            U32_0C(p) = U32_04(p);
            if (!b_FD36_2) {
                if (b_FD36_6 || b_FD36_8) {
                    b_FD36_5 = 0;
                } else if (b_FD36_5) {
                    if ((sint16)f_60000((sint16)p->v_4A - (sint16)p->v_46) >= (sint16)c_48305) {
                        b_FD36_5 = 0;
                        p->v_40 = (uint16)(w_F972 - p->w_1A);
                    }
                }
            } else {
                p->ul_00 = w_F972;
                b_FD36_5 = 0;
                p->v_3E = 1;
            }
            break;

        case 4:
            if (b_FD36_2) {
                p->ul_00 = w_F972;
                p->v_3E = 1;
            } else {
                p->sw_38 = p->sw_32 = 0;
                if (b_FD36_11) {
                    if (!b_FD36_10)
                        _bfld(w_FD36, 0x0007, 0x0004);
                } else {
                    SNAP_T1_U0C(p);
                    p->v_3E = 3;
                }
            }
            break;
        }
    } else {
        p->v_152 = p->v_4A;
        if ((uint16)(w_F972 - p->w_14) > p->w_20) {
            p->w_20 = 0;
            b_FD36_14 = 0;
            b_FD36_15 = 0;
            p->v_15C = 2;
        }
    }

    *flags = w_FD36;
}

#else

typedef struct {
    uint32 ul_00;           /* +0x00 */
    uint32 ul_04;           /* +0x04 */
    uint32 ul_08;           /* +0x08 */
    uint16 w_0C;            /* +0x0C */
    uint16 w_0E;            /* +0x0E */
    uint16 w_10;            /* +0x10 */
    uint16 w_12;            /* +0x12 */
    uint16 pad_14;          /* +0x14 */
    uint16 w_16;            /* +0x16 */
    uint16 w_18;            /* +0x18 */
    uint16 a_1A[64];        /* +0x1A..+0x99 */
    uint16 a_9A[64];        /* +0x9A..+0x119 */
    uint16 w_11A;           /* +0x11A */
    uint8  pad_11C[3];      /* +0x11C..+0x11E */
    sint8  sb_11F;          /* +0x11F */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_120;                /* +0x120 */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_122;                /* +0x122 */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_124;                /* +0x124 */
    union {
        uint16 w;
        struct { uint8 lo, hi; } b;
    } u_126;                /* +0x126 */
    sint16 sw_128;          /* +0x128 */
    sint16 sw_12A;          /* +0x12A */
    sint16 sw_12C;          /* +0x12C */
    sint16 sw_12E;          /* +0x12E */
    sint16 sw_130;          /* +0x130 */
    uint8  v_132;           /* +0x132 */
    uint8  v_133;           /* +0x133 */
    uint8  v_134;           /* +0x134 */
    uint8  v_135;           /* +0x135 */
    sint8  sb_136;          /* +0x136 */
    uint8  v_137;           /* +0x137 */
    uint8  v_138;           /* +0x138 */
    uint8  v_139;           /* +0x139 */
    uint8  pad_13A;         /* +0x13A */
    uint8  v_13B;           /* +0x13B */
    uint8  v_13C;           /* +0x13C */
    uint8  v_13D;           /* +0x13D */
    uint8  v_13E;           /* +0x13E */
    uint8  v_13F;           /* +0x13F */
    uint8  v_140;           /* +0x140 */
    uint8  a_141[256];      /* +0x141..+0x240 */
    uint8  v_241;           /* +0x241 */
    uint8  v_242;           /* +0x242 */
    uint8  pad_243[2];      /* +0x243..+0x244 */
    uint8  v_245;           /* +0x245 */
    uint8  v_246;           /* +0x246 */
    uint8  v_247;           /* +0x247 */
    uint8  pad_248[3];      /* +0x248..+0x24A */
    uint8  v_24B;           /* +0x24B */
    uint8  v_24C;           /* +0x24C */
    uint8  pad_24D[2];      /* +0x24D..+0x24E */
    uint8  v_24F;           /* +0x24F */
    uint8  v_250;           /* +0x250 */
    uint8  a_251[6];        /* +0x251..+0x256 */
    uint8  v_257;           /* +0x257 */
    sint8  sb_258;          /* +0x258 */
    sint8  sb_259;          /* +0x259 */
    sint8  sb_25A;          /* +0x25A */
} VanosCtrl25;

typedef struct {
    const uint8 *p_00;      /* +0x00 */
    const uint8 *p_02;      /* +0x02 */
    uint8       *p_04;      /* +0x04 */
    uint8       *p_06;      /* +0x06 */
    uint8       *p_08;      /* +0x08 */
    const uint8 *p_0A;      /* +0x0A */
    const uint8 *p_0C;      /* +0x0C */
    const uint8 *p_0E;      /* +0x0E */
    const uint8 *p_10;      /* +0x10 */
    const uint8 *p_12;      /* +0x12 */
    const uint8 *p_14;      /* +0x14 */
} VanosCfg25;

extern volatile uint16 T1_FE52;
extern uint16 w_FD36;
extern bit b_FD36_2, b_FD36_3, b_FD36_5, b_FD36_6, b_FD36_7, b_FD36_8;
extern bit b_FD36_10, b_FD36_11, b_FD36_13, b_FD36_14, b_FD36_15;
extern bit b25_FD2A_9;
extern bit b_FD66_2;
extern bit b_FD84_5;

extern uint8  v_C30B, v_C426, v_C42E;
extern uint16 w_F972;
extern uint8  v25_F916, v_FA0F;
extern volatile uint16 w25_FAC6;

extern const uint8  c25_4818B, c25_482DB, c25_482DE, c25_48307, c25_48308;
extern const uint16 k25_48534, k25_48566;
extern const uint8  c25_487EC[], c_489CC[], c25_48AD1[], c25_48AD8[], c25_48AF0[];
extern const uint8  c25_48C96[], c25_48E42[], c25_4EBF6[], c25_4EFEF[];

extern uint16 f_1FB62(uint16 a, uint16 b);
extern uint16 f_60000(sint16 x);
extern sint16 f_60148(sint16 a, sint16 b);
extern uint8  f_60188(uint8 a, sint8 b);
extern uint8  f_6019E(uint8 a, uint8 b);
extern sint16 f_601E8(sint16 a, sint16 b);
extern uint8  f_601F8(uint8 a, uint8 b);
extern sint8  f_6022C(uint8 a, uint8 b);
extern uint8  f_60266(uint8 a, uint8 b);
extern uint16 f_6034A(uint16 a, uint16 b);
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);
extern uint16 f_603C4(uint32 a, uint16 b);
extern sint16 f_605B4(sint16 a, uint16 b);
extern uint16 f_60658(uint16 a, uint16 b);
extern sint16 f_60672(sint16 a, uint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern uint16 f_60846(sint16 x, sint16 lo, sint16 hi);
extern uint16 f_6085A(uint16 x, uint16 lo, uint16 hi);
extern void   f_60882(const uint8 *tbl, uint16 x);
extern void   f_608CA(const uint8 *tbl, uint8 x);
extern uint8  f_609A4(const uint8 *tbl);
extern uint8  f_60A0C(const uint8 *tbl);
extern uint16 f_60AA4(const uint8 *tbl);
extern void   f_60B40(const uint8 *tbl, uint8 x);
extern uint8  f_60C2C(const uint8 *tbl);

#define U32_04(p) (*(uint32 *)((uint8 *)(p) + 0x04))
#define U32_08(p) (*(uint32 *)((uint8 *)(p) + 0x08))
#define U32_0C(p) (*(uint32 *)((uint8 *)(p) + 0x0C))

#define SNAP_T1_U0C_25(p) { \
    (p)->w_0E = w25_FAC6; \
    (p)->w_0C = T1_FE52; \
    if ((p)->w_0E != w25_FAC6) { \
        (p)->w_0E = w25_FAC6; \
        (p)->w_0C = T1_FE52; \
    } \
}

void f_2DFAA(VanosCtrl25 *p, const VanosCfg25 *cfg, uint16 *flags) /* 0110C6: 0x2DFAA */
{
    uint16 r9;
    uint16 r8;

    w_FD36 = *flags;

    r9 = f_603C4(U32_04(p) - U32_0C(p), 0x009C);
    if (f_60000(p->sw_130) > r9) {
        if (p->sw_130 > 0) {
            p->u_124.w += f_6034A(r9 >> 2, p->w_16);
            if (p->u_124.b.hi > p->v_13B)
                p->u_124.w = (uint16)p->v_13B << 8;
        } else {
            p->u_124.w -= f_6034A(r9 >> 2, p->w_16);
            if (p->u_124.b.hi < p->v_13B)
                p->u_124.w = (uint16)p->v_13B << 8;
        }
    } else {
        p->u_124.w = (uint16)p->v_13B << 8;
    }

    p->a_141[++p->v_140] = p->u_124.b.hi;
    p->v_13B = p->v_13C;
    p->sb_25A = f_6022C(p->v_13B, p->u_124.b.hi);
    if (p->sb_25A != 0) {
        f_60882(c25_487EC, v_C42E);
        f_608CA(c_489CC, v_C426);
        if (p->sb_25A > 0) {
            b_FD36_3 = 0;
            r9 = f_60AA4(cfg->p_0A);
            p->v_245 = (uint8)(p->a_1A[v25_F916 + (uint16)v_FA0F * 8] >> 8);
        } else {
            b_FD36_3 = 1;
            r9 = f_60AA4(cfg->p_0C);
            p->v_245 = (uint8)(p->a_9A[v25_F916 + (uint16)v_FA0F * 8] >> 8);
        }
        p->w_16 = f_60658(r9, (uint16)p->v_245 << 1);
        p->sw_130 = f_60672((sint16)p->sb_25A << 8, p->w_16);
        if (p->sw_130 == 0)
            p->u_124.w = (uint16)p->v_13B << 8;
    } else {
        p->sw_130 = 0;
    }

    f_60882(c25_487EC, v_C42E);
    f_608CA(c_489CC, v_C426);
    if (b_FD36_3)
        r9 = f_60A0C(cfg->p_0E);
    else
        r9 = f_60A0C(cfg->p_10);

    r9 = (r9 << 8) / f_603C4((U32_04(p) - U32_08(p)) << 8, 0x09C4);
    if (r9 > 0x00FF)
        r9 = 0x00FF;
    r8 = p->a_141[(uint8)(p->v_140 - (uint8)r9)];

    r9 = f_6034A(f_603C4((U32_04(p) - U32_08(p)) >> 2, 0x009C), p->w_16);
    if (p->u_126.b.hi > r8) {
        if ((uint16)p->u_126.b.hi - r8 > (r9 >> 8))
            p->u_126.w -= r9;
        else
            p->u_126.w = r8 << 8;
    } else {
        if (r8 - (uint16)p->u_126.b.hi > (r9 >> 8))
            p->u_126.w += r9;
        else
            p->u_126.w = r8 << 8;
    }

    if (b_FD66_2)
        p->v_13D = f_60846((sint16)p->v_13E + p->sw_12A, 0, 0x00FF);
    else
        p->v_13D = f_60846((sint16)p->v_13E + p->sw_12A + (sint16)p->sb_11F, 0, 0x00FF);

    if (p->v_13D > p->u_120.b.hi)
        p->u_120.w = f_6075C(p->u_120.w, (uint16)p->v_13D << 8, k25_48566);
    if (p->v_13D < p->u_122.b.hi)
        p->u_122.w = f_6075C(p->u_122.w, (uint16)p->v_13D << 8, k25_48566);
    if (p->v_13D <= f_601F8(p->u_120.b.hi, c25_482DE) && p->v_13D >= f_6019E(p->u_122.b.hi, c25_482DE))
        b_FD36_10 = 1;

    p->sb_259 = f_6022C(p->v_13D, p->v_13B);
    p->v_13F = (uint8)f_60000(p->sb_259);
    p->sb_258 = f_6022C(p->v_13D, p->u_126.b.hi);
    if (p->sb_258 != 0) {
        f_60882(c25_487EC, v_C42E);
        f_608CA(c_489CC, v_C426);
        if (!b25_FD2A_9)
            p->v_133 = f_60A0C(cfg->p_0E);
        else
            p->v_133 = f_60A0C(cfg->p_10);
        f_608CA(c25_48AD8, p->v_133);
        if (p->sb_258 > 0) {
            f_60882(c25_48AD1, p->sb_258);
            p->sw_12E = f_605B4((sint16)f_60A0C(cfg->p_12), f_6085A(p->v_245, c25_48308, c25_48307) << 8);
            if (p->sb_136 > 0)
                p->sw_12E = f_60148(p->sb_136, p->sw_12E);
            p->sb_136 = p->sw_12E & 7;
            if ((sint16)p->sb_258 >= (sint16)p->v_257 && (b_FD36_2 || b25_FD2A_9))
                p->sw_12E += (sint16)p->v_137;
        } else {
            f_60882(c25_48AD1, (sint8)(-p->sb_258));
            p->sw_12E = f_605B4(-f_60A0C(cfg->p_12), f_6085A(p->v_245, c25_48308, c25_48307) << 8);
            if (p->sb_136 < 0)
                p->sw_12E = f_60148(p->sw_12E, p->sb_136);
            p->sb_136 = -(sint8)((uint8)(-p->sw_12E) & 7);
            if (-(sint16)p->sb_258 >= (sint16)p->v_257 && (b_FD36_2 || !b25_FD2A_9))
                p->sw_12E -= (sint16)p->v_137;
        }
        f_60882(c25_48C96, v_C42E);
        p->sw_12E = f_60672(p->sw_12E, (uint16)f_609A4(cfg->p_14) << 8);
    } else {
        p->sw_12E = 0;
    }

    p->sw_12C = f_601E8(p->sw_130, p->sw_12E);
    if ((sint16)f_60000(p->sw_12C) < (sint16)p->v_135 || (sint16)f_60000(p->sw_12C) < 8 || b_FD36_14) {
        _bfld(w_FD36, 0x0007, 0x0004);
    } else if (p->sw_12C < 0) {
        b_FD36_8 = b25_FD2A_9;
        b25_FD2A_9 = 0;
        _bfld(w_FD36, 0x0007, 0x0001);
        if (p->v_13D <= f_6019E(p->u_122.b.hi, c25_482DE))
            b_FD36_6 = 0;
    } else {
        b_FD36_8 = !b25_FD2A_9;
        b25_FD2A_9 = 1;
        _bfld(w_FD36, 0x0007, 0x0002);
        if (p->v_13D >= f_601F8(p->u_120.b.hi, c25_482DE))
            b_FD36_6 = 0;
    }

    if (!b_FD36_14) {
        switch (p->v_132) {
        case 0:
            p->ul_00 = w_F972;
            if (b_FD36_2) {
                p->v_132 = 1;
            } else {
                SNAP_T1_U0C_25(p);
                b_FD36_7 = 1;
                p->v_132 = 3;
            }
            break;

        case 1:
        case 2:
            if (b_FD36_2) {
                if (b_FD36_13) {
                    switch (p->v_247) {
                    case 1:
                        p->w_10 = w_F972;
                        p->v_247 = 2;
                        break;
                    case 3:
                        r9 = w_F972 - p->w_10;
                        if (r9 > 0x00FF)
                            p->v_24B = 0xFF;
                        else
                            p->v_24B = (uint8)r9;
                        p->w_10 = w_F972;
                        p->v_247 = 4;
                        break;
                    case 5:
                        r9 = w_F972 - p->w_10;
                        if (r9 > 0x00FF)
                            p->v_24C = 0xFF;
                        else
                            p->v_24C = (uint8)r9;
                        p->v_24F = 2;
                        b_FD36_13 = 0;
                        break;
                    }
                } else if (b_FD36_15 && p->w_11A != 0) {
                    b_FD36_14 = 1;
                    p->w_10 = w_F972;
                } else if (p->v_132 == 1) {
                    if (w_F972 - p->ul_00 >= (uint32)(((uint16)p->v_133 * 192u) >> 7)) {
                        p->v_242 = c25_4818B;
                        p->ul_00 = U32_04(p);
                        p->v_138 = p->v_13D;
                        p->v_132 = 2;
                    }
                } else if (p->v_242 > 0) {
                    p->v_242--;
                }
            } else {
                if (p->v_132 == 2 && b_FD36_10) {
                    b_FD36_5 = 1;
                    p->v_139 = p->v_13D;
                    p->w_18 = w_F972;
                    if (p->v_242 == 0 && !b_FD84_5) {
                        p->ul_00 = U32_04(p) - p->ul_00;
                        if (p->ul_00 <= 0xFFFFUL) {
                            p->sw_128 = f_60362(f_60266(p->v_13D, p->v_138), 0xF424, (uint16)(p->ul_00 >> 2));
                        } else {
                            p->ul_00 >>= 8;
                            if (p->ul_00 > 0xFFFFUL)
                                p->ul_00 = 0xFFFFUL;
                            p->sw_128 = f_60362(f_60266(p->v_13D, p->v_138), 0x03D0, (uint16)p->ul_00);
                        }
                        if (p->sw_128 > 0x00FF)
                            p->sw_128 = 0x00FF;
                        f_60B40(c25_48E42, (uint8)p->sw_128);
                        r9 = f_60C2C(c25_4EFEF);
                        if (p->v_13D <= p->v_138) {
                            p->sw_128 = -p->sw_128;
                            r9 = -(sint16)(uint8)r9;
                        }
                        f_60882(c25_48AF0, v_C30B);
                        p->v_241 = cfg->p_08[v_FA0F] = p->a_251[v_FA0F] = f_60188(p->a_251[v_FA0F], (sint8)r9);
                    }
                }
                SNAP_T1_U0C_25(p);
                p->ul_00 = w_F972;
                b_FD36_7 = 1;
                p->v_132 = 3;
            }
            break;

        case 3:
        case 4:
        case 5:
            if (!b_FD36_2) {
                U32_0C(p) = U32_04(p);
                if (b_FD36_6 || b_FD36_8) {
                    p->ul_00 = w_F972;
                    b_FD36_7 = 1;
                    b_FD36_5 = 0;
                    p->v_132 = 3;
                    break;
                }
                if (b_FD36_5) {
                    if ((sint16)f_60000((sint16)p->v_13D - (sint16)p->v_139) >= (sint16)c25_482DB) {
                        b_FD36_5 = 0;
                        p->v_134 = (uint16)(w_F972 - p->w_18);
                    }
                }
                if (p->v_132 != 3) {
                    if (p->v_242 != 0 && --p->v_242 != 0)
                        break;
                    p->w_12 = f_6075C(p->w_12, f_603C4(U32_04(p) - p->ul_00, f_60658(p->w_16, (uint16)f_60266(p->v_13D, p->v_138) << 1)), k25_48534);
                    if (b_FD36_10) {
                        if ((p->w_12 >> 8) > *cfg->p_02 && p->v_13F > c25_482DE) {
                            b_FD36_5 = 0;
                            b_FD36_11 = 1;
                            break;
                        }
                        if (b_FD36_7 && !b_FD84_5) {
                            f_60882(c25_487EC, v_C42E);
                            f_608CA(c_489CC, v_C426);
                            if (b25_FD2A_9) {
                                r9 = f_6075C(p->a_1A[((uint16)v_FA0F << 3) + v25_F916],
                                    f_1FB62(f_603C4(U32_04(p) - p->ul_00, f_60658(f_60AA4(cfg->p_0A), (uint16)f_60266(p->v_13D, p->v_138) << 2)), 0x00D1),
                                    k25_48534);
                                p->a_1A[((uint16)v_FA0F << 3) + v25_F916] = r9;
                                p->v_245 = cfg->p_04[v25_F916 + (uint16)v_FA0F * 8] = (uint8)(r9 >> 8);
                            } else {
                                r9 = f_6075C(p->a_9A[((uint16)v_FA0F << 3) + v25_F916],
                                    f_1FB62(f_603C4(U32_04(p) - p->ul_00, f_60658(f_60AA4(cfg->p_0C), (uint16)f_60266(p->v_13D, p->v_138) << 2)), 0x00D1),
                                    k25_48534);
                                p->a_9A[((uint16)v_FA0F << 3) + v25_F916] = r9;
                                p->v_245 = cfg->p_06[v25_F916 + (uint16)v_FA0F * 8] = (uint8)(r9 >> 8);
                            }
                        } else {
                            p->v_132 = 5;
                            b_FD36_7 = 0;
                        }
                    } else if ((p->w_12 >> 8) > *cfg->p_00) {
                        _bfld(w_FD36, 0x0007, 0x0004);
                        b_FD36_5 = 0;
                        p->v_132 = 6;
                    }
                } else if (w_F972 - p->ul_00 >= (uint32)(((uint16)p->v_133 * 192u) >> 7)) {
                    f_60B40(c25_48C96, v_C42E);
                    p->v_242 = f_60C2C(c25_4EBF6);
                    p->v_138 = p->v_13D;
                    p->ul_00 = U32_04(p);
                    p->w_12 = 0;
                    p->v_132 = 4;
                }
            } else {
                p->ul_00 = w_F972;
                b_FD36_5 = 0;
                p->v_132 = 1;
            }
            break;

        case 6:
            if (b_FD36_2) {
                p->ul_00 = w_F972;
                p->v_132 = 1;
            } else if (b_FD36_8 || b_FD36_10) {
                SNAP_T1_U0C_25(p);
                p->ul_00 = w_F972;
                b_FD36_7 = 1;
                p->v_132 = 3;
            } else {
                _bfld(w_FD36, 0x0007, 0x0004);
            }
            break;
        }
    } else {
        p->v_246 = p->v_13D;
        if ((uint16)(w_F972 - p->w_10) > p->w_11A) {
            p->w_11A = 0;
            b_FD36_14 = 0;
            b_FD36_15 = 0;
            p->v_250 = 2;
        }
    }

    *flags = w_FD36;
}

#endif
