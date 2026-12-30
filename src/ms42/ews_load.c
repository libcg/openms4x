/* f_28DF4 (544 B across all 4 MS42 versions: C6=0x28DF4, AD=0x27446, AB=0x2744C, 25=0x24ABE) */
#include "ms42.h"

typedef struct {
    uint8  pad[0x0A];
    uint32 c0;   /* 0x0A */
    uint32 c1;   /* 0x0E */
    uint32 c2;   /* 0x12 */
} ews_32_blk;
typedef ews_32_blk far_ews_32_blk;

extern far_ews_32_blk *fv_0F94A;
extern far_ews_32_blk *fp_F94E;
extern huge_uint16 *hv_03C04;
extern uint32 yl_F8F8, yl_F968, yl_F96C;
extern uint16 w_F90C, w_F96C, w_F96E;
extern uint8 v_F904, v_E00A, v_C176;
extern volatile uint8 v_F968, v_F96B, v_F96D, v_F96E;
extern uint32 f_28A3A(uint32 a, uint16 b);

void f_28DF4(void) /* 0110C6: 0x28DF4 */
{
    huge_uint16 *p;
    uint8 flg;
    p = hv_03C04;

    yl_F968 = fv_0F94A->c1;
    BYTE(yl_F968, 3) = ~BYTE(yl_F968, 3);
    BYTE(yl_F968, 0) = ~BYTE(yl_F968, 0);

    yl_F96C = fv_0F94A->c2;
    BYTE(yl_F96C, 2) = ~BYTE(yl_F96C, 2);
    BYTE(yl_F96C, 1) = ~BYTE(yl_F96C, 1);

    if (~fv_0F94A->c0 == yl_F968 || ~fv_0F94A->c0 == yl_F96C) {
        yl_F8F8 = ~fv_0F94A->c0;
    } else if (fv_0F94A->c1 == ~fv_0F94A->c2) {
        yl_F8F8 = yl_F968;
    } else {
        yl_F8F8 = ~fp_F94E->c0;
    }

    if (v_F904 == v_E00A || v_F904 == v_C176)
        flg = v_F904;
    else if (v_E00A == v_C176)
        flg = v_E00A;
    else
        flg = 0;

    if (flg == 0x33) {
        w_F96C = p[1];
        BYTE(w_F96C, 1) = ~BYTE(w_F96C, 1);
        w_F96E = p[2];
        BYTE(w_F96E, 0) = ~BYTE(w_F96E, 0);
        if (~p[0] == w_F96C || ~p[0] == w_F96E) {
            w_F96C = ~p[0];
        } else if (p[1] != ~p[2]) {
            w_F90C = 0xAA55;
        }
        if (w_F90C == 0x55AA) {
            yl_F8F8 = f_28A3A(yl_F8F8, w_F96C);
            v_C176 = 0;
            v_E00A = 0;
            v_F904 = 0;
        }
    }
}

typedef struct {
    uint8  pad[0x0A];
    uint32 c0;   /* 0x0A */
    uint32 c1;   /* 0x0E */
    uint32 c2;   /* 0x12 */
    uint8  flg;  /* 0x16 */
} ews_blk;
typedef ews_blk far_ews_blk;

extern uint8  v_E007, v_E008, v_F901, v_F902;
extern uint32 yl_C172, yl_E006, yl_F900;

#if SW_GEN >= 0x0110AB
extern far_uint8 *fv_0F92C;
extern uint8  v_DFF1, v_F91A;
extern uint32 yl_C16E;
extern bit b_FD1E_11, b_FD1E_12;
extern uint16 f_7647E(const far_uint8 *p, uint16 len);

void f_2965A(far_ews_blk *p) /* 0110C6: 0x2965A */
{
    huge_uint16 *seed = hv_03C04;

    v_F91A = p->flg;
    if (f_7647E(fv_0F92C + 0x03D6, 12) == 0) {
        b_FD1E_12 = 0;
        b_FD1E_11 = 0;
    } else {
        b_FD1E_12 = 1;
        b_FD1E_11 = 1;
        yl_C16E = *(far_uint32 *)(fv_0F92C + 0x03D6);
        yl_F968 = *(far_uint32 *)(fv_0F92C + 0x03DA);
        BYTE(yl_F968, 3) = ~BYTE(yl_F968, 3);
        BYTE(yl_F968, 0) = ~BYTE(yl_F968, 0);
        yl_F96C = *(far_uint32 *)(fv_0F92C + 0x03DE);
        BYTE(yl_F96C, 2) = ~BYTE(yl_F96C, 2);
        BYTE(yl_F96C, 1) = ~BYTE(yl_F96C, 1);
        if (~yl_C16E == yl_F968 || ~yl_C16E == yl_F96C) {
            yl_E006 = yl_F900 = yl_C16E;
            v_E008 = ~v_E008;
            v_E007 = ~v_E007;
            yl_C172 = ~yl_E006;
            yl_F8F8 = ~yl_F900;
        } else if (yl_F968 == yl_F96C) {
            yl_F900 = yl_E006 = *(far_uint32 *)(fv_0F92C + 0x03DA);
            v_F902 = ~v_F902;
            v_F901 = ~v_F901;
            yl_C172 = ~yl_E006;
            yl_F8F8 = ~yl_F900;
        } else {
            b_FD1E_11 = 0;
        }
    }

    if (!b_FD1E_11) {
        v_DFF1 = 0;
        yl_F968 = p->c1;
        BYTE(yl_F968, 3) = ~BYTE(yl_F968, 3);
        BYTE(yl_F968, 0) = ~BYTE(yl_F968, 0);
        yl_F96C = p->c2;
        BYTE(yl_F96C, 2) = ~BYTE(yl_F96C, 2);
        BYTE(yl_F96C, 1) = ~BYTE(yl_F96C, 1);
        if (~p->c0 != yl_F968 && ~p->c0 != yl_F96C) {
            if (p->c1 == ~p->c2) {
                yl_F900 = yl_E006 = p->c1;
                v_F902 = ~v_F902;
                v_F901 = ~v_F901;
                yl_C172 = ~yl_E006;
                yl_F8F8 = ~yl_F900;
            } else {
                yl_F8F8 = (uint16)~*seed;
            }
        } else {
            yl_E006 = yl_F900 = p->c0;
            v_E008 = ~v_E008;
            v_E007 = ~v_E007;
            yl_C172 = ~yl_E006;
            yl_F8F8 = ~yl_F900;
        }
    }
}
#else
void f_2965A(far_ews_blk *p) /* 0110C6: 0x2965A */
{
    huge_uint16 *seed = hv_03C04;

    yl_F968 = p->c1;
    BYTE(yl_F968, 3) = ~BYTE(yl_F968, 3);
    BYTE(yl_F968, 0) = ~BYTE(yl_F968, 0);
    yl_F96C = p->c2;
    BYTE(yl_F96C, 2) = ~BYTE(yl_F96C, 2);
    BYTE(yl_F96C, 1) = ~BYTE(yl_F96C, 1);
    if (~p->c0 == yl_F968 || ~p->c0 == yl_F96C) {
        yl_E006 = yl_F900 = p->c0;
        v_E008 = ~v_E008;
        v_E007 = ~v_E007;
        yl_C172 = ~yl_E006;
        yl_F8F8 = ~yl_F900;
    } else if (p->c1 == ~p->c2) {
        yl_F900 = yl_E006 = p->c1;
        v_F902 = ~v_F902;
        v_F901 = ~v_F901;
        yl_C172 = ~yl_E006;
        yl_F8F8 = ~yl_F900;
    } else {
        yl_F8F8 = (uint16)~*seed;
    }
}
#endif
