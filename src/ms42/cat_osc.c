/*
 * cat_osc.c - MS42 catalyst oscillation / O2 response monitor (f_15756)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define CAT_B1_MASK 0xEFFF
#define CAT_B2_MASK 0xFFDF
#else
#if SW_GEN >= 0x0110AB
#define CAT_B1_MASK 0xF7FF
#define CAT_B2_MASK 0xFFEF
#else
#define CAT_B1_MASK 0xF7FF
#define CAT_B2_MASK 0xFFDF
#endif
#endif

struct cat_osc_state {
    uint8  pad00[0x06];
    uint16 w_06;
    uint8  pad08[0x16];
    uint16 w_1E;
    uint8  pad20[0x12];
    uint16 w_32;
    uint16 w_34;
    uint8  pad36[0x52];
    uint16 w_88;
#if SW_GEN >= 0x0110AB
    uint8  pad8A[0x0C];
    uint16 w_96;
    uint16 w_98;
    uint8  pad9A[0x02];
    uint16 w_9C;
    uint8  pad9E[0x02];
    uint16 w_A0;
    uint8  padA2[0x08];
    uint32 l_AA;
    uint8  b_AE;
    uint8  padAF[0x02];
    uint8  b_B1;
    uint8  b_B2;
    uint8  padB3[0x04];
    uint8  b_B7;
    uint8  padB8[0x10];
    uint8  b_C8;
    uint8  padC9[0x01];
    uint8  b_CA;
#else
    uint8  pad8A[0x08];
    uint16 w_96;
    uint16 w_98;
    uint8  pad96[0x02];
    uint16 w_9C;
    uint8  pad9A[0x02];
    uint16 w_A0;
    uint8  pad9E[0x08];
    uint8  b_AE;
    uint8  padA7[0x02];
    uint8  b_B1;
    uint8  padAA[0x02];
    uint8  b_B7;
    uint8  padAD[0x10];
    uint8  b_C8;
    uint8  padBE[0x01];
    uint8  b_B2;
#endif
};

extern const uint8  c_48417, c_48418;
extern const uint16 c_484C8, c_4862A;
extern const uint8  c_48C1A[];
extern const uint16 c_49174[], c_49B02[];
extern const uint8  c_4DAF6[], c_4DAFC[];
extern const uint8  c_52358[], c_523E8[];

extern uint8  v_C2CC, v_C2CD, v_C62E;
extern uint8  v_C782[], v_C78C, v_C7EE[], v_C7F8;
extern uint16 w_CEB2, w_CEB4, w_CED2, w_CED4;
#if SW_GEN >= 0x0110C6
extern uint16 w_CFE4, w_CFE6, w_D00C, w_D00E;
#define CAT_B2_RDY w_D00E
#else
extern uint16 w_CFE4, w_CFE6, w_D00C, w_D010;
#define CAT_B2_RDY w_D010
#endif
extern struct cat_osc_state cat_osc_b1;     /* 0110C6: 0xE33A */
extern struct cat_osc_state *p_E50E;        /* 0110C6: 0xE50E */
extern uint16 w_FA48;

extern bit b_FD26_0, b_FD36_3;
extern bit b_FD38_2, b_FD38_3, b_FD38_8, b_FD38_10, b_FD38_11;
extern bit b_FD82_6, b_FD86_12, b_FD88_5;

extern void   f_15F28(void);
extern void   f_1629C(void);
extern uint32 f_163FE(uint32 a, uint32 b);
extern uint16 f_1FB62(uint8 a, uint16 b);
extern void   f_24722(void *a, const void *b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern uint16 f_60204(uint16 a, uint16 b);
extern uint8  f_60266(uint8 a, uint8 b);
extern uint16 f_603C4(uint32 a, uint16 b);
extern void   f_60882(const void *ax, uint8 x);
extern void   f_60916(const void *ax, uint16 x);
extern uint8  f_609A4(const void *tbl);
extern uint16 f_609D8(const void *tbl);

void f_15756(void) /* 0110C6: 0x15756 */
{
    struct cat_osc_state *p;

    p = p_E50E;
    if (b_FD38_2) {
#if SW_GEN >= 0x0110AB
        if (!b_FD38_3) {
#if SW_GEN >= 0x0110AD
            *(uint32 *)&p->l_AA = f_163FE(*(uint32 *)&p->l_AA, (uint32)f_60204(p->w_06, p->w_1E) * w_FA48);
#else
            *(uint32 *)&p->l_AA = f_163FE(*(uint32 *)&p->l_AA, f_60204(p->w_06, p->w_1E) * w_FA48);
#endif
            if (p == &cat_osc_b1) {
                f_60882(c_48C1A, p->b_CA);
                p->b_B2 = f_609A4(c_4DAF6);
            } else {
                f_60882(c_48C1A, p->b_CA);
                p->b_B2 = f_609A4(c_4DAFC);
            }
        }
#endif

        switch (p->b_C8) {
        case 0:
            p->w_32 = 0;
            p->w_34 = 0;
#if SW_GEN >= 0x0110AB
            *(uint32 *)&p->l_AA = 0;
#endif
            p->w_96 = 0;
            p->w_98 = 0;
            b_FD38_11 = 0;
            p->b_B1 = 0;
            if (!b_FD38_8) {
                if (p->b_B7 > c_48417) {
                    p->w_32 = p->w_32 + 1;
                    p->b_C8 = 2;
                }
            } else if (p->b_B7 < c_48418) {
                p->b_C8 = 1;
                p->w_34 = p->w_34 + 1;
            }
            break;
        case 1:
            if (p->b_B7 > c_48417) {
                p->b_C8 = 4;
                p->w_32 = p->w_32 + 1;
            } else {
                p->w_34 = p->w_34 + 1;
            }
            break;
        case 2:
            if (p->b_B7 < c_48418) {
                p->b_C8 = 3;
                p->w_34 = p->w_34 + 1;
            } else {
                p->w_32 = p->w_32 + 1;
            }
            break;
        case 4:
            if (p->b_B7 < c_48418) {
                if (!b_FD38_10)
                    f_15F28();
                if (!b_FD38_3)
                    f_1629C();
                p->w_32 = 0;
                p->w_34 = 0;
                p->b_C8 = 1;
                p->w_34 = p->w_34 + 1;
            } else {
                p->w_32 = p->w_32 + 1;
            }
            break;
        case 3:
            if (p->b_B7 > c_48417) {
                if (!b_FD38_10)
                    f_15F28();
                if (!b_FD38_3)
                    f_1629C();
                p->w_32 = 0;
                p->w_34 = 0;
                p->b_C8 = 2;
                p->w_32 = p->w_32 + 1;
            } else {
                p->w_34 = p->w_34 + 1;
            }
            break;
        default:
            p->b_C8 = 0;
            break;
        }

        if (!b_FD38_11 && p->b_AE > 0) {
            switch (p->b_B1) {
            case 0:
                if (p->b_B2 > p->b_AE)
                    p->b_B1 = 1;
                else if (p->b_B2 < p->b_AE)
                    p->b_B1 = 2;
                else
                    b_FD38_11 = 1;
                break;
            case 1:
                if (p->b_B2 <= p->b_AE)
                    b_FD38_11 = 1;
                break;
            case 2:
                if (p->b_B2 >= p->b_AE)
                    b_FD38_11 = 1;
                break;
            default:
                p->b_B1 = 0;
                break;
            }
        }

#if SW_GEN >= 0x0110C6
        p->w_96 = f_601AE(p->w_96, f_603C4((uint32)f_1FB62(f_60266(p->b_B2, p->b_AE), w_FA48), 0x0050));
#else
        p->w_96 = f_601AE(p->w_96, f_60266(p->b_B2, p->b_AE));
#endif
        p->w_98 = f_601AE(p->w_98, p->b_B2);
    } else {
        p->b_C8 = 0;
    }

    if (b_FD38_8) {
        if (p->b_B7 < c_48418)
            b_FD38_8 = 0;
    } else if (p->b_B7 > c_48417) {
        b_FD38_8 = 1;
    }

    if (p->w_9C > c_484C8 && !b_FD38_3) {
        b_FD38_3 = 1;
        f_60916(c_49174, p->w_A0);
        p->w_88 = f_609D8(c_49B02);
        b_FD36_3 = 0;
        if (p->w_A0 > c_4862A) {
            v_C62E = 1;
        } else if (p == &cat_osc_b1) {
            w_D00C &= CAT_B1_MASK;
        } else {
            CAT_B2_RDY &= CAT_B2_MASK;
        }

        if (p == &cat_osc_b1) {
            if (b_FD26_0) {
                f_24722(v_C782, c_52358);
                b_FD86_12 = b_FD82_6;
                if (v_C78C & 0x20)
                    w_CFE4 &= CAT_B1_MASK;
            } else {
                v_C62E = 0;
            }
            v_C2CC++;
#if SW_GEN >= 0x0110AB
            w_CEB2 = p->w_A0;
            w_CEB4 = c_4862A;
#endif
        } else {
            if (b_FD26_0) {
                f_24722(v_C7EE, c_523E8);
                b_FD88_5 = b_FD82_6;
                if (v_C7F8 & 0x20)
                    w_CFE6 &= CAT_B2_MASK;
            } else {
                v_C62E = 0;
            }
            v_C2CD++;
#if SW_GEN >= 0x0110AB
            w_CED2 = p->w_A0;
            w_CED4 = c_4862A;
#endif
        }
    }
}

