/*
 * lambda_avg.c - MS42 lambda integrator average and stability check (f_337C6)
 */
#include "ms42.h"

union u16_bytes {
    uint16 w;
    struct {
        uint8 lo;
        uint8 hi;
    } b;
};

struct lambda_bank {
    uint8  pad00[0x06];
    uint16 w_06;
    uint16 w_08;
    uint8  pad0A[0x12];
    union u16_bytes u_1C;
    union u16_bytes u_1E;
    uint16 w_20;
    union u16_bytes u_22;
#if SW_GEN >= 0x0110AB
    uint8  pad24[0x9B];
    uint8  b_BF;
    uint8  padC0[0x11];
    uint8  b_D1;
#else
    uint8  pad24[0x90];
    uint8  b_BF;
    uint8  padC0[0x10];
    uint8  b_D1;
#endif
};

extern uint8  c_482A5;
extern const uint16 w_FA22;
extern uint16 w_FA44;
extern struct lambda_bank *p_E232;

extern bit b_FD38_10, b_FD50_3, b_FD50_9;

extern uint16 f_60204(uint16 a, uint16 b);

/* Average consecutive lambda integrator samples w_06/w_08 into u_1E and update
 * the stability flag b_FD38_10 and snapshot fields u_1C/w_20/w_22. */
void f_337C6(struct lambda_bank *p) /* 0110C6: 0x337C6 */
{
    p->u_1E.w = (p->w_06 >> 1) + (p->w_08 >> 1);
    p->w_08 = p->w_06;

    if (!b_FD50_3 || !b_FD50_9) {
        if (f_60204(p->u_1E.b.hi, p->u_1C.b.hi) < c_482A5) {
            b_FD38_10 = 1;
        } else {
            b_FD38_10 = 0;
            p->u_1C.w = p->u_1E.w;
            p->w_20 = w_FA22;
            p->u_22.w = w_FA44;
            if (p_E232 == p)
                p_E232->b_BF = p_E232->b_D1;
        }
    }
}

extern uint8  v_FA45;
extern const uint8  c_482A9;
extern const uint16 k_486E4;
extern bit b_FD38_11;
void f_33778(struct lambda_bank *p) /* 0110C6: 0x33778 */
{
    if (f_60204(v_FA45, p->u_22.b.hi) < c_482A9 &&
        f_60204(w_FA22, p->w_20) < k_486E4) {
        b_FD38_11 = 1;
    } else {
        b_FD38_11 = 0;
        p->w_20 = w_FA22;
        p->u_22.w = w_FA44;
        p->u_1C.w = p->u_1E.w;
    }
}
