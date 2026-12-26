/* bankrec.h - per-bank adaptation record (four banks: v_40F66, v_40F7E, v_40FA6, v_40FBE),
 * shared by lsh_diag (lambda.c) and its init ds2_adapt_init_and_reset. */
#ifndef BANKREC_H
#define BANKREC_H
#if SW_VERSION >= 430064
struct bk {
    uint8 pad0[6];
    uint8 b6;
    uint8 b7;           /* samples summed */
    uint16 w08;         /* mean of the first sum */
    uint8 pad1[4];
    uint32 l0E;         /* first sum */
    uint32 l12;         /* second (reference) sum */
    uint16 w16;         /* mean of the second sum */
};
#else
/* 430037: one sum and its count, no second (reference) sum */
struct bk {
    uint8 pad0[6];
    uint8 b6;
    uint8 pad7;
    uint32 l08;         /* sum of lsh_diag_res_tmp over the window */
    uint8 n;            /* samples summed */
    uint8 padD;
    uint16 w0E;         /* window mean */
};
#endif
extern struct bk v_40F66, v_40F7E, v_40FA6, v_40FBE;
#endif
