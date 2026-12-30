/* opstate.c - MS42 operating-state routines. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

/* Engine-speed window state machine (counterpart of MS43 opstate_rpm_window_fsm). */
extern void f_60B40(uint16 a, uint8 b);      /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 a);              /* 0110C6: 0x60BDE */
extern void f_1F64E(void);                   /* 0110C6: 0x1F64E */

extern bit b_FD5E_7;
extern bit b_FD40_15;
extern bit b_FD48_7, b_FD48_8, b_FD48_9;
extern bit b_FD22_1;

extern uint8 v_C18F;                        /* 0110C6: 0xC18F */
extern uint8 v_C190;                        /* 0110C6: 0xC190 */
extern uint8 v_C1E3;                        /* 0110C6: 0xC1E3 */
extern uint8 v_C423;                        /* 0110C6: 0xC423 */
extern uint8 v_C42E;                        /* 0110C6: 0xC42E */
extern uint8 v_C43A;                        /* 0110C6: 0xC43A */
extern uint8 v_C43B;                        /* 0110C6: 0xC43B */
extern uint8 v_C43E;                        /* 0110C6: 0xC43E */
extern uint8 v_C43F;                        /* 0110C6: 0xC43F */
extern uint8 v_C440;                        /* 0110C6: 0xC440 */
extern uint8 v_C441;                        /* 0110C6: 0xC441 */
extern uint8 v_FA5B;                        /* 0110C6: 0xFA5B */
extern uint16 w_CF04;                       /* 0110C6: 0xCF04 */
extern uint16 w_E1C6;                       /* 0110C6: 0xE1C6 */
extern uint16 w_E1C8;                       /* 0110C6: 0xE1C8 */
extern uint16 w_F968;                       /* 0110C6: 0xF968 */
extern volatile uint16 w_F96A;              /* 0110C6: 0xF96A */
extern uint16 w_FA22;                       /* 0110C6: 0xFA22 */
extern uint32 xl_F968;                      /* 0110C6: 0xF968 */

extern const uint16 c_486F2;
extern const uint8 c_48FE6[];               /* 0110C6: 0x48FE6 */
extern const uint8 c_4F6A6[];              /* 0110C6: 0x4F6A6 */

void f_34698(void) /* 0110C6: 0x34698 */
{
	if (b_FD5E_7) {
		f_60B40((uint16)c_48FE6, v_C42E);
		v_C18F = f_60BDE((uint16)c_4F6A6);
		if (v_C42E >= v_FA5B || v_C441 > v_C42E)
			v_C43A = v_FA5B;
		else
			v_C43A = v_C42E;
	}
	if (b_FD40_15) {
		if (v_C42E < v_C440) {
			v_C43B = 0;
			b_FD48_8 = 0;
			b_FD48_7 = 0;
			b_FD40_15 = 0;
			b_FD48_9 = 0;
		} else if (sub_u8_sat(v_C43A, v_C43F) > v_C42E || (v_C42E < v_C43A && b_FD48_7)) {
			if (b_FD48_7) {
				v_C423--;
				if (v_C423 == 0) {
					v_C43B--;
					if (v_C43B == 0) {
						b_FD48_7 = 0;
						b_FD40_15 = 0;
						if (sub_u8_sat(v_C43A, v_C190) > v_C42E)
							b_FD48_9 = 0;
					} else
						v_C423 = v_C18F;
				}
			} else {
				v_C43B--;
				if (v_C43B == 0) {
					b_FD48_8 = 0;
					b_FD40_15 = 0;
					if (sub_u8_sat(v_C43A, v_C190) > v_C42E)
						b_FD48_9 = 0;
				} else {
					v_C423 = v_C18F;
					b_FD48_7 = 1;
					b_FD48_8 = 0;
				}
			}
		} else if (v_C42E < v_C43E) {
			if (b_FD48_8) {
				v_C423 = v_C18F;
				b_FD48_8 = 0;
			} else if (b_FD48_7) {
				v_C43B++;
				v_C423 = v_C18F;
				b_FD48_7 = 0;
			} else {
				if (v_C423)
					v_C423--;
				if (v_C423 == 0 && v_C43B < 13) {
					v_C43B++;
					v_C423 = v_C18F;
				}
			}
		} else {
#if SW_GEN < 0x0110AB
			if (b_FD48_8) {
				if (v_C423)
					v_C423--;
				if (v_C423 == 0 && v_C43B < 13) {
					v_C43B++;
					v_C423 = 1;
				}
			} else {
				if (v_C43B < 13) {
					v_C43B++;
					v_C423 = 1;
				}
				b_FD48_7 = 0;
				b_FD48_8 = 1;
			}
#else
			v_C43B = 13;
			v_C423 = 1;
			b_FD48_7 = 0;
			b_FD48_8 = 1;
#endif
		}
	} else if (v_C42E >= v_C43E) {
		v_C43B = 1;
		v_C423 = 1;
		b_FD48_8 = 1;
		b_FD40_15 = 1;
		b_FD48_9 = 1;
#if SW_GEN >= 0x0110AB
		b_FD08_15 = 0;
#endif
	} else if (v_C42E >= v_C43A) {
		v_C43B = 1;
		v_C423 = v_C18F;
		b_FD40_15 = 1;
		b_FD48_9 = 1;
#if SW_GEN >= 0x0110AB
		b_FD08_15 = 0;
#endif
	} else if (b_FD48_9 && sub_u8_sat(v_C43A, v_C190) > v_C42E)
		b_FD48_9 = 0;
	f_1F64E();
	if (b_FD40_15) {
		if (w_FA22 > c_486F2) {
			xl_F968 = (uint32)(uint16)(w_FA22 << 3) * 0xCCCC;
			if (w_F96A > w_E1C6) {
				w_E1C6 = (uint16)(xl_F968 >> 16);
				w_E1C8 = w_CF04;
			}
			if (!b_FD22_1 && v_C1E3 < 0xFF) {
				b_FD22_1 = 1;
				v_C1E3++;
			}
		}
	} else
		b_FD22_1 = 0;
}

/* Engine roughness per firing segment (counterpart of MS43 eng_rough_run_segment_calc). */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern void f_608CA(uint16 tab, uint8 x);                   /* 0110C6: 0x608CA */
extern uint16 f_60AA4(uint16 map);                          /* 0110C6: 0x60AA4 */
extern uint16 f_60626(uint16 a, uint16 b);                  /* 0110C6: 0x60626 */
extern sint16 f_601CC(uint16 a, uint16 b);                  /* 0110C6: 0x601CC */
extern sint16 f_604FE(sint16 a, uint16 b);                  /* 0110C6: 0x604FE */
extern sint16 f_601E8(sint16 a, sint16 b);                  /* 0110C6: 0x601E8 */
extern sint16 f_6030E(sint16 a, sint16 b);                  /* 0110C6: 0x6030E */
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */

extern bit b_FD84_1;
extern bit b_FD84_2;
extern bit b_FD06_12;

extern uint8 v_C618;                    /* 0110C6: 0xC618 */
extern uint8 v_C42D;                    /* 0110C6: 0xC42D */
extern uint8 v_C223;                    /* 0110C6: 0xC223 */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern uint16 w_E27A;                   /* 0110C6: 0xE27A */
extern uint16 w_CFB0;                   /* 0110C6: 0xCFB0 */
extern uint16 w_CFB2[];                 /* 0110C6: 0xCFB2 */
extern sint16 w_CFBE[];                 /* 0110C6: 0xCFBE */
extern sint16 w_CFCA[];                 /* 0110C6: 0xCFCA */
extern uint16 w_CFD6[];                 /* 0110C6: 0xCFD6 */

extern const uint8 c_482BC;             /* 0110C6: 0x482BC */
extern const uint16 c_493DC[];          /* 0110C6: 0x493DC */
extern const uint8 c_48C52[];           /* 0110C6: 0x48C52 */
extern const uint16 c_4B26A[];          /* 0110C6: 0x4B26A */
extern const uint8 fl_5213B[];          /* 0110C6: 0x5213B */
extern const uint8 fl_5212F[];          /* 0110C6: 0x5212F */
extern const uint16 fl_52148[];         /* 0110C6: 0x52148 */
extern const uint8 fl_5210B[];          /* 0110C6: 0x5210B */
extern const uint8 fl_52117[];          /* 0110C6: 0x52117 */
extern const uint8 fl_52123[];          /* 0110C6: 0x52123 */

void f_1F33A(void) /* 0110C6: 0x1F33A */
{
    uint16 s;
    sint16 d, e;
    uint8 k;

    k = fl_5213B[v_C618];
    if (!b_FD84_1 && !b_FD84_2 && !b_FD06_12 && w_E27A != 0xFFFF) {
        w_CFB0 |= fl_52148[fl_5212F[v_C618]];
        s = w_E27A;
        f_60916((uint16)c_493DC, w_FA22);
        f_608CA((uint16)c_48C52, v_FA45);
        w_CFCA[v_C42D] = -f_60626(f_60AA4((uint16)c_4B26A), v_C223 << 1);
        d = f_604FE(f_601CC(w_CFD6[fl_5210B[v_C618]], w_CFD6[fl_52117[v_C618]]), 6);
        e = f_601CC(w_CFD6[fl_52123[v_C618]], s);
        w_CFBE[k] = f_601E8(d, e);
        if (fl_52148[fl_5210B[v_C618]] & w_CFB0) {
            w_CFB2[k] = f_6075C(w_CFB2[k] + 0x8000, f_6030E(w_CFBE[k] >> 4, -w_CFCA[k]) + 0x8000,
                (uint16)c_482BC << 8) + 0x8000;
        }
        w_CFD6[v_C42D] = s;
    } else {
        w_CFB0 &= ~fl_52148[fl_5212F[v_C618]];
        w_CFCA[v_C42D] = 0x8000;
    }
}

extern void f_60882(uint16 tab, uint8 x);    /* 0110C6: 0x60882 */
extern uint16 f_609D8(uint16 curve);         /* 0110C6: 0x609D8 */
extern uint16 f_60174(uint16 a, uint16 b);   /* 0110C6: 0x60174 */
extern void f_60B90(uint16 tab, uint16 x);   /* 0110C6: 0x60B90 */
extern void f_60BB4(uint16 tab, uint16 x);   /* 0110C6: 0x60BB4 */
extern uint8 f_60BF6(uint16 map);            /* 0110C6: 0x60BF6 */
extern uint8 v_C425;                        /* 0110C6: 0xC425 */
extern uint8 v_C424;                        /* 0110C6: 0xC424 */
extern uint8 v_FAAF;                        /* 0110C6: 0xFAAF */
extern uint16 w_FA22;                       /* 0110C6: 0xFA22 */
extern uint16 w_FA44;                       /* 0110C6: 0xFA44 */
extern uint16 w_CE8C;                       /* 0110C6: 0xCE8C */
extern uint16 w_CE8E;                       /* 0110C6: 0xCE8E */
extern bit b_FD3C_0, b_FD3C_1, b_FDA8_5, b_FDA6_5, b_FD78_0;
extern const uint8 c_482AD;                 /* 0110C6: 0x482AD */
extern const uint8 c_48266;                 /* 0110C6: 0x48266 */
extern const uint16 c_486E8;                /* 0110C6: 0x486E8 */
extern const uint8 c_48BC8[];               /* 0110C6: 0x48BC8 */
extern const uint16 c_4AF90[];              /* 0110C6: 0x4AF90 */
extern const uint8 c_49766[];               /* 0110C6: 0x49766 */
extern const uint8 c_49746[];               /* 0110C6: 0x49746 */
extern const uint8 c_49758[];               /* 0110C6: 0x49758 */
extern const uint8 c_4F439[];               /* 0110C6: 0x4F439 */
extern const uint8 c_4F3E9[];               /* 0110C6: 0x4F3E9 */
extern const uint8 c_4F419[];               /* 0110C6: 0x4F419 */

/* Intake manifold flap control update (counterpart of MS43 disa_flap_ctrl_update). */
void f_3F852(void) /* 0110C6: 0x3F852 */
{
    uint16 n;

    f_60882((uint16)c_48BC8, v_C425);
    n = f_60174(w_FA22, f_609D8((uint16)c_4AF90) - 0x400);
    if (absdiff_u16(n, w_CE8C) > c_486E8)
        w_CE8C = n;
    if (absdiff_u16(w_FA44, w_CE8E) > (uint16)c_482AD << 8)
        w_CE8E = w_FA44;
#if SW_GEN >= 0x0110C6
    if (b_FD3C_0 || b_FD3C_1 || v_C424 < c_48266) {
#else
    if (b_FD3C_0 || b_FD3C_1) {
#endif
        b_FDA8_5 = 0;
        if (!b_FD78_0)
            b_FDA6_5 = 0;
    } else {
        f_60B90((uint16)c_49766, n);
        if (f_60BDE((uint16)c_4F439) > v_FAAF) {
            f_60B90((uint16)c_49746, w_CE8C);
            f_60BB4((uint16)c_49758, w_CE8E);
            if (f_60BF6((uint16)c_4F3E9) == 0) {
                b_FDA8_5 = 0;
                if (!b_FD78_0)
                    b_FDA6_5 = 0;
            } else {
                b_FDA8_5 = 1;
                if (!b_FD78_0)
                    b_FDA6_5 = 1;
            }
        } else {
            f_60B90((uint16)c_49746, w_CE8C);
            if (f_60BDE((uint16)c_4F419) == 0) {
                b_FDA8_5 = 0;
                if (!b_FD78_0)
                    b_FDA6_5 = 0;
            } else {
                b_FDA8_5 = 1;
                if (!b_FD78_0)
                    b_FDA6_5 = 1;
            }
        }
    }
}

extern void f_60882(uint16 tab, uint8 x);    /* 0110C6: 0x60882 */
extern uint16 f_6095A(uint16 tab, uint16 x); /* 0110C6: 0x6095A */
extern sint16 f_601CC(uint16 a, uint16 b);   /* 0110C6: 0x601CC */
extern uint16 f_60AA4(uint16 map);           /* 0110C6: 0x60AA4 */
extern sint16 f_1FB76(uint16 a, sint16 b);   /* 0110C6: 0x1FB76 */
extern uint8 f_60188(uint16 a, sint16 b);    /* 0110C6: 0x60188 */
extern uint8 v_C42E, v_FA45, v_C1CC;
extern uint16 w_FA36;
extern sint16 w_E230;
extern const uint8 c_48A3E[], c_49238[], c_49E28[];

/* Compute the operating state correction from the lookup tables. */
void f_36A58(void) /* 0110C6: 0x36A58 */
{
    f_60882((uint16)c_48A3E, v_C42E);
    f_6095A((uint16)c_49238, 0xFFFF);
    w_E230 = f_1FB76(f_60AA4((uint16)c_49E28), f_601CC(0x7FFF, w_FA36));
    v_C1CC = f_60188(v_FA45, (sint8)((uint8 *)&w_E230)[1]);
}


extern bit b_FD70_7, b_FD40_14, b_FDA8_13, b_FDA6_13, b_FD76_13, b_FD48_6;
extern bit b_FD40_3, b_FD4A_8, b_FD40_12, b_FD56_1;
extern bit b_FD02_8, b_FD02_9, b_FD3A_4, b_FD5A_0, b_FD44_2, b_FD3C_1;
extern bit b_FD3C_5, b_FD06_9, b_FD06_10, b_FD42_8;
extern uint8 v_C42E, v_C332, v_C191, v_C431, v_C433, v_C434;
extern sint8 v_C42F;
extern const uint8 c_482DD, c_482CB, c_482CA;
extern const sint8 c_4884A;
extern uint16 w_F9F2, w_FD3E, w_FD48, w_FA24;
extern void f_1F4A4(void);              /* 0110C6: 0x1F4A4 */
extern void f_34698(void);              /* 0110C6: 0x34698 */
extern void f_2BAC0(void);              /* 0110C6: 0x2BAC0 */
extern void f_384E0(void);              /* 0110C6: 0x384E0 */
extern void f_23720(void);              /* 0110C6: 0x23720 */
extern void f_3632C(void);              /* 0110C6: 0x3632C */
extern void f_711BC(void);              /* 0110C6: 0x711BC */
extern void f_1FBAC(uint16 p);          /* 0110C6: 0x1FBAC */
extern uint8 v_C228;                    /* 0110C6: 0xC228 */

#if SW_GEN < 0x0110AB
extern bit b25_FD48_3;
extern uint8 v25_F9D2;
#endif
/* Periodic operating state step. */
void f_3E312(void) /* 0110C6: 0x3E312 */
{
    b_FD70_7 = 1;
    f_1F4A4();
    if (b_FD40_14 && v_C42E <= c_482DD) {
        v_C332 &= 0xFD;
        if (v_C332 == 0) {
            b_FDA8_13 = 1;
            if (!b_FD76_13)
                b_FDA6_13 = 1;
        } else {
            b_FDA8_13 = 0;
            if (!b_FD76_13)
                b_FDA6_13 = 0;
        }
        v_C191 = 0;
        b_FD40_14 = 0;
        _bfld(w_FD48, 0x003F, 0);
        w_F9F2 = 0;
        b_FD48_6 = 0;
    }
    f_34698();
    f_2BAC0();
    w_FD3E = 0;
    b_FD40_3 = b_FD4A_8;
#if SW_GEN >= 0x0110AB
    b_FD40_12 = b_FD56_1;
#else
    b_FD40_12 = b25_FD48_3 | b_FD56_1;
#endif
#if SW_GEN >= 0x0110AB
    if (v_C42E > 0x92 || (b_FD02_8 && (!b_FD02_9 || v_C42E > 0x8C))) {
#else
    if (v_C42E > 0x8C || (b_FD02_8 && (!b_FD02_9 || v_C42E > 0x86))) {
#endif
        b_FD02_8 = 1;
        v_C431 = 1;
        b_FD02_9 ^= 1;
    } else {
        b_FD02_8 = 0;
        v_C431 = 0;
        b_FD02_9 = 0;
    }
    if (!b_FD02_9) {
        if (b_FD3A_4) {
            f_384E0();
#if SW_GEN >= 0x0110AB
            if (v_C42E < v_C433 && c_4884A > v_C42F && !b_FD5A_0)
#else
            if (v_C42E < v25_F9D2 && c_4884A > v_C42F && !b_FD5A_0)
#endif
                b_FD44_2 = 1;
            else
                b_FD44_2 = 0;
            f_23720();
            b_FD3A_4 = 0;
        }
        if (!b_FD3C_1)
            f_3632C();
        f_711BC();
        f_1FBAC((uint16)&v_C228);
    }
#if SW_GEN >= 0x0110AB
    if (!b_FD3C_5 || b_FD06_9) {
#else
    if (!b_FD3C_5) {
#endif
        if (w_FA24 != 0) {
            w_FA24--;
            if (w_FA24 == 0) {
#if SW_GEN >= 0x0110C6
                b_FD06_10 = 1;
                if (b_FD42_8)
                    v_C434 = c_482CB;
                else
                    v_C434 = c_482CA;
#else
                v_C434 = c_482CA;
#endif
#if SW_GEN >= 0x0110AB
                b_FD06_9 = 0;
#endif
            }
        }
    }
}


extern uint16 w_E196, w_E08A, w_E08C, w_F9A6, w_F99E, w_F996, w_E186, w_F9DC, w_CF10, w_CF12, w_FA68;
extern uint8 v_C424, v_C425, v_C187, v_C183, v_C2D5, v_C19E, v_C1BB, v_C1BC, v_C442, v_C45A;
extern uint8 v_C339, v_C338, v_C1A6, v_C434;
extern uint16 i_FD3C, i_FD40;
extern const uint8 c_483F6, c_483B0, c_483CB, c_482CC, c_482C9, c_482C8;
extern const uint16 c_48838, c_48836;
extern const uint8 c_48E23[], c_48E2C[], c_4E64B[], c_48FC3[], c_4F639[], c_4F63F[], c_4901F[];
extern const uint8 c_4CCCE[], c_4CCDE[], c_4CCAE[], c_4CCBE[], c_49016[], c_4CC8E[], c_4CC9E[];
extern const uint8 c_4CCEE[], c_489D5[], c_49C6E[], c_4AFC6[];
extern bit b_FD20_10, b_FD40_4, b_FD42_3, b_FD42_8, b_FD44_4, b_FD44_5, b_FD46_3;
extern bit b_FD06_12, b_FD3A_6, b_FD40_5, b_FD4A_6, b_FD0C_1, b_FD0A_14, b_FD12_13;
extern bit b_FD4A_5, b_FD4A_7, b_FD0C_2, b_FD0A_15, b_FD06_9, b_FD06_10, b_FD08_6;
extern void f_3E05A(void);
extern void f_3006E(void);
extern void f_19B4E(void);
extern void f_71120(void);
extern void f_1D52E(void);
extern void f_60882(uint16 tab, uint8 x);
extern void f_608CA(uint16 tab, uint8 x);
extern uint8 f_60A0C(uint16 map);
extern void f_60B40(uint16 a, uint8 b);
extern uint8 f_60BDE(uint16 a);
extern uint16 f_60BEA(uint16 a);
extern uint16 f_609D8(uint16 curve);

#if SW_GEN < 0x0110AB
extern uint16 w_FD3E;
extern uint16 w_FA24;
extern void f_2950E(void);
extern void f_2786C(void);
#endif

void f_234F6(void) /* 0110C6: 0x234F6 */
{
    b_FD20_10 = 1;
    _bfld(i_FD3C, 0x003F, 0x0002);
    _bfld(i_FD40, 0x0007, 0x0001);
    w_FD3E = w_FD3E;
    f_3E05A();
    w_E196 = 0x89D0;
    v_C187 = v_C424;
    v_C183 = v_C425;
    v_C2D5 = v_C424;
    f_60882((uint16)c_48E23, v_C424);
    f_608CA((uint16)c_48E2C, v_C187);
    v_C19E = f_60A0C((uint16)c_4E64B);
    b_FD40_4 = 1;
    f_60B40((uint16)c_48FC3, v_C187);
    v_C1BB = f_60BDE((uint16)c_4F639);
    f_60B40((uint16)c_48FC3, v_C187);
    v_C1BC = f_60BDE((uint16)c_4F63F);
#if SW_GEN >= 0x0110AB
    f_3006E();
#endif
    f_60B40((uint16)c_4901F, v_C424);
    if (b_FD42_3)
        w_E08A = f_60BEA((uint16)c_4CCCE);
    else
        w_E08A = f_60BEA((uint16)c_4CCDE);
    if (v_C442 > c_483F6 || w_E08A == 0) {
        w_F9A6 = 0;
        b_FD44_4 = 0;
        w_E08A = 0;
        b_FD44_5 = 0;
        b_FD46_3 = 0;
        v_C45A = 0x80;
        w_FA68 = 0;
    } else {
        w_E08C = 0xFFFF;
        w_F9A6 = 1;
    }
    if (!b_FD06_12) {
        w_F99E = b_FD42_3 ? f_60BEA((uint16)c_4CCAE) : f_60BEA((uint16)c_4CCBE);
        if (w_F99E != 0) {
            b_FD3A_6 = 1;
            b_FD40_5 = 1;
            f_60B40((uint16)c_49016, v_C424);
            w_F996 = b_FD42_3 ? f_60BEA((uint16)c_4CC8E) : f_60BEA((uint16)c_4CC9E);
            if (w_F996 != 0)
                b_FD4A_6 = 1;
#if SW_GEN >= 0x0110AB
            b_FD0C_1 = 1;
            b_FD0A_14 = 1;
#endif
        }
    }
#if SW_GEN >= 0x0110AB
    f_60B40((uint16)c_4901F, v_C424);
    w_E186 = f_60BEA((uint16)c_4CCEE);
    if (w_E186 > 0) {
        w_F9DC = w_E186;
        f_60882((uint16)c_489D5, v_C187);
        if (b_FD42_8)
            w_E186 = f_609D8((uint16)c_49C6E);
        else
            w_E186 = f_609D8((uint16)c_4AFC6);
        b_FD12_13 = 1;
    }
#else
    f_2950E();
#endif
#if SW_GEN >= 0x0110C6
    v_C339 = 0;
    v_C338 = 1;
#else
    {
        extern uint8 v_E273;
#if SW_GEN >= 0x0110AB
        f_60B40(0x100D, v_C187);
        v_E273 = f_60BDE(0xB75B);
#else
        f_60B40(0x0E75, v_C187);
        v_E273 = f_60BDE(0xB0D5);
#endif
    }
#endif
    f_19B4E();
    if (v_C1A6 < 0xFF && sub_u8_sat(v_C1A6, c_483B0) <= v_C424) {
        b_FD4A_5 = 1;
        b_FD4A_7 = 1;
    } else {
        b_FD4A_5 = 0;
        b_FD4A_7 = 0;
    }
#if SW_GEN >= 0x0110AB
    if (v_C187 > v_C1BB || v_C187 > v_C1BC) {
        b_FD0C_2 = 1;
        b_FD0A_15 = 1;
    }
#endif
    if (v_C424 < c_483CB) {
        v_C434 = c_482CC;
        w_FA24 = c_48838;
#if SW_GEN >= 0x0110AB
        b_FD06_9 = 1;
#endif
    } else {
#if SW_GEN >= 0x0110C6
        if (b_FD42_8)
            v_C434 = c_482C9;
        else
            v_C434 = c_482C8;
        b_FD06_10 = 0;
#else
        v_C434 = c_482C8;
#endif
        w_FA24 = c_48836;
    }
    b_FD08_6 = 1;
    f_71120();
    w_CF10 = 0;
    w_CF12 = 0;
    f_1D52E();
#if SW_GEN < 0x0110AB
    f_2786C();
#endif
}

/* Thermal limit stage: selects the coolant/thermal limit output from the
 * distance, oil, intake and coolant conditions, with a PI correction. */
extern uint8 sub_u8_sat(uint8 a, uint8 b);                   /* 0110C6: 0x601F8 */
extern sint8 f_6022C(uint8 a, uint8 b);                      /* 0110C6: 0x6022C */
extern void f_60B40(uint16 a, uint8 b);                      /* 0110C6: 0x60B40 */
extern void f_60B66(uint16 a, uint8 b);                      /* 0110C6: 0x60B66 */
extern uint8 f_60BF6(uint16 map);                            /* 0110C6: 0x60BF6 */
extern void f_60882(uint16 tab, uint8 x);                    /* 0110C6: 0x60882 */
extern uint8 f_609A4(uint16 curve);                          /* 0110C6: 0x609A4 */
extern sint16 add_s16_sat(uint16 a, uint16 b);               /* 0110C6: 0x60148 */
extern bit b_FD16_7, b_FD16_8, b_FD16_9, b_FD76_12, b_FD16_10, b_FD42_4, b_FD04_0, b_FD1A_13, b_FD92_8;
extern uint16 w_CF12, w_FA52, w_CE84, w_CE86, w_FB66;
extern uint8 v_C321, v_C320, v_C424, v_C425, v_C42E, v_C427, v_C322, v_C31E, v_C31D, v_C326;
extern sint8 s_C31C;
extern const uint8 c_483C4, c_483E9, c_483E7, c_483E8, c_4837E, c_4837D;
extern const uint8 c_483D7, c_483D5, c_483D6, c_483DE, c_483A8, c_483A7;
extern const uint8 c_490AB[], c_490B0[], c_4F7C2[], c_4F7B2[];
extern const uint8 c_4906F[], c_49074[], c_4F6EC[], c_48CDF[], c_4DE3B[], c_4DE33[];

#if SW_GEN < 0x0110AB
extern bit b25_FD18_2;
extern uint8 v_FA45, v_F968;
#endif
void f_1D280(void) /* 0110C6: 0x1D280 */
{
#if SW_GEN >= 0x0110AB
    sint16 w, t;

    if (w_CF12 < w_CE84) {
        if (!b_FD16_7 && v_C424 < c_483C4)
            v_C321 = 3;
        else {
            v_C321 = 0xFF;
            b_FD16_7 = 1;
        }
        goto done;
    }
    if (v_C427 >= c_483E9)
        b_FD16_10 = 1;
    else if (sub_u8_sat(c_483E9, c_483E7) > v_C427)
        b_FD16_10 = 0;
    if (b_FD16_10) {
        f_60B40((uint16)c_490AB, v_C42E);
        f_60B66((uint16)c_490B0, (uint8)(w_FA52 >> 8));
        if (b_FD42_4)
            v_C322 = f_60BF6((uint16)c_4F7C2);
        else
            v_C322 = f_60BF6((uint16)c_4F7B2);
    } else
        v_C322 = c_483D7;
    if (v_C427 >= c_483E8 || (v_C427 >= c_483E9 && v_C425 > c_4837E))
        b_FD16_9 = 1;
    else if (sub_u8_sat(c_483E8, c_483E7) > v_C427 ||
             (v_C427 >= c_483E9 && sub_u8_sat(c_4837E, c_4837D) > v_C425) ||
             sub_u8_sat(c_483E9, c_483E7) > v_C427)
        b_FD16_9 = 0;
    if (b_FD16_9 && v_C322 > c_483D5)
        v_C322 = c_483D5;
    if (b_FD04_0) {
        if (v_C326 > c_483A8)
            b_FD16_8 = 1;
        else if (sub_u8_sat(c_483A8, c_483A7) > v_C326)
            b_FD16_8 = 0;
    } else
        b_FD16_8 = 0;
    if (b_FD16_8 && v_C322 > c_483D6)
        v_C322 = c_483D6;
    if (b_FD1A_13 && v_C322 > c_483DE)
        v_C322 = c_483DE;
    f_60B40((uint16)c_4906F, v_C42E);
    f_60B66((uint16)c_49074, v_C322);
    v_C31E = f_60BF6((uint16)c_4F6EC);
    if (!b_FD92_8) {
        v_C31D = f_6022C(v_C322, v_C424);
        f_60882((uint16)c_48CDF, (uint8)(v_C31D + 0x80));
        s_C31C = f_609A4((uint16)c_4DE3B) + 0x80;
        w_CE86 = add_s16_sat(w_CE86, (sint16)(sint8)(f_609A4((uint16)c_4DE33) + 0x80) << 5);
        w = v_C31E; w += (sint8)s_C31C;
    } else
        w = v_C31E;
    if (w < 3) {
        if (!b_FD92_8 && (sint16)w_CE86 < 0)
            w_CE86 = 0;
        v_C321 = 3;
    } else if (w > 0xFF) {
        if (!b_FD92_8 && (sint16)w_CE86 > 0)
            w_CE86 = 0;
        v_C321 = 0xFF;
    } else if (!b_FD92_8) {
        t = ((sint16)w_CE86 >> 8) + w;
        if (t < 3) {
            w_CE86 = (3 - w) << 8;
            v_C321 = 3;
        } else if (t > 0xFF) {
            w_CE86 = (0xFF - w) << 8;
            v_C321 = 0xFF;
        } else
            v_C321 = t;
    } else
        v_C321 = w;
done:
    if (b_FD76_12) {
        if (v_C320 >= 3) {
            if (v_C320 > 0xFF)
                v_C321 = 0xFF;
            else
                v_C321 = v_C320;
        } else
            v_C321 = 3;
    }
    w_FB66 = (uint16)(((uint32)((uint16)v_C321 << 8) * 0x64) >> 16);
#else
    sint16 w, t;

    if (w_CF12 < w_CE84) {
        if (!b_FD16_7 && v_C424 < c_483C4)
            v_C321 = 1;
        else {
            v_C321 = 0xFE;
            b_FD16_7 = 1;
        }
        goto done;
    }
    b25_FD18_2 = 1;
    if (b_FD76_12) {
        v_C322 = v_C320;
        goto map_lookup;
    }
    f_60B40((uint16)c_490AB, v_C42E);
    f_60B66((uint16)c_490B0, v_FA45);
    if (b_FD42_4)
        v_F968 = f_60BF6((uint16)c_4F7C2);
    else
        v_F968 = f_60BF6((uint16)c_4F7B2);
    if (v_C425 > c_4837E) {
        w = (uint8)c_483D5;
        b_FD16_9 = 1;
    } else if (sub_u8_sat(c_4837E, c_4837D) <= v_C425 && b_FD16_9) {
        w = (uint8)c_483D5;
    } else {
        w = v_F968;
        b_FD16_9 = 0;
    }
    if (b_FD04_0) {
        if (v_C326 > c_483A8) {
            t = (uint8)c_483D6;
            b_FD16_8 = 1;
        } else if (sub_u8_sat(c_483A8, c_483A7) <= v_C326 && b_FD16_8) {
            t = (uint8)c_483D6;
        } else {
            t = v_F968;
            b_FD16_8 = 0;
        }
        if (b_FD16_9) {
            if (b_FD16_8 && (uint8)t < (uint8)w)
                v_C322 = t;
            else
                v_C322 = w;
        } else
            v_C322 = t;
    } else
        v_C322 = w;
    if (b_FD1A_13) {
        if ((!b_FD16_9 && !b_FD16_8) || v_C322 >= c_483DE)
            v_C322 = c_483DE;
    }
map_lookup:
    f_60B40((uint16)c_4906F, v_C42E);
    f_60B66((uint16)c_49074, v_C322);
    v_C31E = f_60BF6((uint16)c_4F6EC);
    if (!b_FD92_8) {
        v_C31D = f_6022C(v_C322, v_C424);
        f_60882((uint16)c_48CDF, (uint8)(v_C31D + 0x80));
        s_C31C = f_609A4((uint16)c_4DE3B) + 0x80;
        w_CE86 = add_s16_sat(w_CE86, (sint16)(sint8)(f_609A4((uint16)c_4DE33) + 0x80) << 5);
        w = v_C31E; w += (sint8)s_C31C;
    } else
        w = v_C31E;
    if (w < 1) {
        if (!b_FD92_8 && (sint16)w_CE86 < 0)
            w_CE86 = 0;
        v_C321 = 1;
    } else if (w > 0xFE) {
        if (!b_FD92_8 && (sint16)w_CE86 > 0)
            w_CE86 = 0;
        v_C321 = 0xFE;
    } else if (!b_FD92_8) {
        t = ((sint16)w_CE86 >> 8) + w;
        if (t < 1) {
            w_CE86 = (1 - w) << 8;
            v_C321 = 1;
        } else if (t > 0xFE) {
            w_CE86 = (0xFE - w) << 8;
            v_C321 = 0xFE;
        } else
            v_C321 = t;
    } else
        v_C321 = w;
done:
    w_FB66 = (uint16)(((uint32)((uint16)v_C321 << 8) * 0x64) >> 16);
#endif
}

extern uint16 w_E08A, w_E08C, w_F9A6;
extern uint8 v_C442;
extern bit b_FD44_4, b_FD44_5;
extern const uint8 c_483FB;

void f_28198(void) /* 0110C6: 0x28198 */
{
#if SW_GEN >= 0x0110C6
    w_E08A--;
    if (w_E08C != 0)
        w_E08C--;
    if (w_E08A != 0 && v_C442 <= c_483FB) {
#else
    w_E08A--;
    w_E08C--;
    if (w_E08A != 0 && w_E08C != 0 && v_C442 <= c_483FB) {
#endif
        w_F9A6 = 1;
        return;
    }
    w_F9A6 = 0;
    b_FD44_4 = 0;
    w_E08A = 0;
    b_FD44_5 = 0;
}

extern bit b_FD42_3, b_FD04_8, b_FD3C_0, b_FD3C_1;
extern uint16 w_F9FA, w_F9FC, w_E21E, w_E220;
extern void f_1D280(void);
extern void lam_b0_adapt_sum_update(void);
extern void f_34A1C(void);
extern void f_36168(void);
extern void f_31A6A(void);
extern void f_30E66(void);
extern void f_3A874(void);
extern void f_2BEA6(void);
extern void f_3AA72(void);
extern void f_14DB8(void);
extern void f_16414(void);
extern void f_1FC1A(void);
#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
extern bit b_FD02_15;
#endif

/* Periodic operating-state task sequence. */
void f_1FB0A(void) /* 0110C6: 0x1FB0A */
{
    f_1D280();
    if (b_FD42_3) {
        lam_b0_adapt_sum_update();
        f_34A1C();
        f_36168();
        f_31A6A();
#if SW_GEN >= 0x0110AB
        f_30E66();
#endif
        w_E21E = w_F9FA;
        w_E220 = w_F9FC;
    } else if (b_FD04_8) {
        f_34A1C();
    }
    f_3A874();
    f_2BEA6();
    f_3AA72();
    if (!b_FD3C_0 && !b_FD3C_1)
        f_14DB8();
#if SW_GEN >= 0x0110C6
    f_16414();
#elif SW_GEN >= 0x0110AB
    if (b_FD02_15)
        f_16414();
#endif
    f_1FC1A();
}

extern void f_369B8(void);
extern void f_36AE0(void);
extern void f_3F944(void);
extern void f_1B86C(void);
extern void f_70E60(void);
extern void f_1F272(void);
extern void f_3BBA8(void);
extern void f_134AC(void);
extern bit b_FD42_0;

/* Run the operating-state update sequence. */
void f_1FAE4(void) /* 0110C6: 0x1FAE4 */
{
    f_369B8();
    f_36AE0();
    f_3F944();
#if SW_GEN >= 0x0110C6
    if (!b_FD42_0)
        f_1B86C();
#endif
    f_70E60();
    f_1F272();
    f_3BBA8();
    f_134AC();
}

extern uint8 v_C194;                    /* 0110C6: 0xC194 */
extern uint8 v_C191;                    /* 0110C6: 0xC191 */
extern uint16 w_FC3A;                   /* 0110C6: 0xFC3A */
extern const uint16 c_4CC72[];          /* 0110C6: 0x4CC72 */
extern bit b_FD26_0;

/* Select the operating state index and update its scheduler slot word. */
void f_1F64E(void) /* 0110C6: 0x1F64E */
{
    uint16 old = v_C194;

    if (!b_FD26_0)
        v_C194 = 13;
    else if (v_C43B != 0 || v_C191 != 0) {
        if (v_C43B >= v_C191)
            v_C194 = v_C43B;
        else
            v_C194 = v_C191;
    } else
        v_C194 = 0;
    if ((uint8)old < v_C194)
        w_FC3A = c_4CC72[v_C194] | 0x8000;
    else
        w_FC3A ^= (c_4CC72[v_C194] ^ w_FC3A) & 0x7FFF;
}

extern bit b_FD02_14, b_FD0E_13, b_FD0E_14, b_FD0E_15;
extern bit b_FD44_1, b_FD44_3, b_FD44_6, b_FD56_3, b_FD56_6;
#if SW_GEN >= 0x0110C6
extern bit b_FD42_13;
extern const uint8 c_4E988[];
#endif
extern uint8 v_C42E, v_C44C, v_C454;
extern uint16 w_FA22, w_FA62, w_FA72, w_FA74, w_FA76;
extern const uint8 c_48341;
extern const uint8 c_490B5[], c_49644[], c_4E984[], c_4ED76[], c_4F7DC[];
extern void f_60B40(uint16 tab, uint8 x);                   /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 tab);                           /* 0110C6: 0x60BDE */
extern void f_60916(uint16 tab, uint16 x);                  /* 0110C6: 0x60916 */
extern uint8 f_609A4(uint16 tab);                           /* 0110C6: 0x609A4 */
extern uint16 f_60362(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x60362 */

static inline bit f_60BDE_nz(uint16 tab) { return f_60BDE(tab) != 0; }

/* Secondary-air / catalyst warmup transition timer and scaling calculation. */
void f_282AC(void) /* 0110C6: 0x282AC */
{
    if (b_FD44_1) {
        if (v_C454 <= c_48341) {
            v_C454++;
            if (b_FD02_14 && !b_FD0E_14) {
                b_FD44_3 = 1;
                b_FD44_6 = 0;
                f_60B40((uint16)c_490B5, v_C42E);
                b_FD0E_13 = f_60BDE_nz((uint16)c_4F7DC);
                f_60916((uint16)c_49644, w_FA22);
                w_FA72 = (uint16)v_C44C + ((uint16)f_609A4((uint16)c_4ED76) - 0x0080);
                if (w_FA72 >= 0x8000)
                    w_FA72 = 0;
                else
                    w_FA72 = w_FA72 << 8;
#if SW_GEN >= 0x0110C6
                if (b_FD42_13)
                    w_FA74 = (uint16)f_609A4((uint16)c_4E988) << 8;
                else
                    w_FA74 = (uint16)f_609A4((uint16)c_4E984) << 8;
#else
                w_FA74 = (uint16)f_609A4((uint16)c_4E984) << 8;
#endif
                w_FA76 = f_60362(w_FA74, 0x8000 - w_FA62, 0x8000 - w_FA72);
            }
        } else {
            b_FD44_1 = 0;
            b_FD44_3 = 0;
            b_FD56_6 = 0;
            b_FD56_3 = 0;
            b_FD0E_15 = 0;
            b_FD0E_13 = 0;
            w_FA72 = 0;
            w_FA74 = 0;
            w_FA76 = 0;
        }
    } else if (b_FD02_14) {
        if (v_C454 <= c_48341) {
            v_C454++;
            b_FD0E_15 = 1;
        } else {
            b_FD0E_15 = 0;
        }
    } else {
        v_C454 = 0;
        b_FD0E_15 = 0;
    }
    b_FD0E_14 = b_FD02_14;
}

/* 6-state operating/adaptation counter state machine with clamp and slew */
extern uint8 v_E033, v_E034, v_E047, v_E048, v_E049, v_E04A, v_E04B, v_E04C, v_E04D, v_FAF8;
extern sint8 v_E018, v_E032, v_FAF0;
extern uint16 w_E00E, w_FAD8;
extern sint16 w_E016;
extern const uint8 c_483EE, c_483EF, c_483F0, c_483F1, c_483F2;
extern const sint16 c_480B4, c_480C2, c_480D0, c_480D8, c_480DA, c_480DC, c_480DE;
extern const sint16 c_480EC, c_480FC, c_480FE, c_48100, c_48120, c_48122;
extern const uint16 c_486D6, c_486D8;
extern void f_2587A(void);                                      /* 0110C6: 0x2587A */

void f_25C28(void) /* 0110C6: 0x25C28 */
{
    sint16 step;

    if (v_E04B > 0)
        v_E04B--;

    switch (v_E048) {
    case 0:
        v_E047 = 0xFF;
        w_FAD8 &= 0xF7FF;
        if (v_E04D > 0 && c_480C2 != 0) {
            if (v_FAF8 <= v_E04D)
                v_E04D = v_FAF8 >> 1;
            v_E04D--;
        }
        if ((sint16)v_E034 >= c_48122 &&
            ((sint16)v_E032 <= c_480DA || (sint16)v_E033 <= c_480FE) &&
            v_E04B == 0) {
            v_E04C = v_E034;
            v_E034 = 0;
            v_E04B = c_483EE;
            v_E04D = v_FAF8;
            v_E048 = 1;
            w_FAD8 |= 0x0020;
        } else if ((sint16)v_E034 >= c_48120 &&
                   (sint16)v_E032 <= c_480DC &&
                   (sint16)v_E033 <= c_48100 &&
                   (v_E018 < c_480D0 || v_FAF0 > -c_480D8) &&
                   (v_FAF0 < c_480D8 || v_E018 > -c_480D0) &&
                   v_E04B == 0) {
            if ((sint16)v_FAF8 > c_480FC)
                v_FAF8 -= (uint8)c_480FC;
            else
                v_FAF8 = 0;
            v_E04C = v_E034;
            v_E034 = 0;
        }
        break;
    case 1:
        v_E04D = v_FAF8;
        f_2587A();
        if (v_E04B == 0) {
            v_E04B = c_483EF;
            v_E048 = 2;
        }
        break;
    case 2:
        if (v_E04B == 0) {
            if ((sint16)v_E04C >= c_480EC) {
                if ((sint16)v_FAF8 - 1 > (sint16)v_E04C)
                    v_FAF8 -= v_E04C;
                else
                    v_FAF8 = 0;
            } else {
                if ((sint16)v_FAF8 - 1 > c_480FC)
                    v_FAF8 -= (uint8)c_480FC;
                else
                    v_FAF8 = 0;
            }
            f_2587A();
            v_E048 = 0;
        } else if (v_E034 > 0) {
            v_E047 = 0x64;
            v_E04C = v_E034;
            v_E034 = 0;
            v_E04B = c_483F0;
            v_E048 = 4;
        }
        break;
    case 4:
        f_2587A();
        if (v_E04B == 0) {
            v_E04B = c_483F1;
            v_E048 = 5;
        }
        break;
    case 5:
        if (v_E034 > 0) {
            w_FAD8 |= 0x0800;
            f_2587A();
            v_E04C = v_E034;
            v_E034 = 0;
            v_E04B = c_483F2;
        }
        if (v_E04B == 0) {
            f_2587A();
            v_E048 = 0;
        }
        break;
    }

    if (v_FAF8 < c_486D8)
        v_FAF8 = (uint8)c_486D8;

    if (w_E00E > 0)
        w_E016 = 0;

    if (w_E016 > 0 && w_E00E == 0) {
        step = w_E016;
        step /= c_480B4;
        if (step > c_480DE)
            step = c_480DE;
        if (step < 0xFF - (sint16)v_FAF8)
            v_FAF8 += (uint8)step;
        else
            v_FAF8 = 0xFF;
        if (w_E016 < c_480B4 && (sint16)v_FAF8 < 0xFF)
            v_FAF8++;
        w_E016 = 0;
    }

    if (w_E00E != 0)
        w_E00E--;

    if (v_FAF8 > c_486D6)
        v_FAF8 = (uint8)c_486D6;

    if (v_FAF8 > v_E04D + v_E04A)
        v_E049 = v_FAF8 - v_E04A - v_E04D;
    else
        v_E049 = 0;
}

#if SW_GEN < 0x0110AB
extern uint8 v25_E044, v25_E048, v25_E049, v25_E466;
extern volatile uint8 v25_CAEB;
extern uint8 v25_CA4A;
extern uint8 v25_C673, v25_C674, v25_C67D;
extern uint8 v25_C8D3, v25_C8D4, v25_C8DD;
extern uint8 v25_C292, v25_E0F6, v25_E0F7, v25_FA0A, v25_F9FA;
extern uint16 w25_FB3A, w25_FAEE, w25_FAF0, w25_FAF2, w25_FAF4;
extern uint16 w25_C1EA, w25_C286, w25_C986;
extern volatile uint16 pw0_FE30, pw1_FE32;
extern volatile bit P6_FFCC_7;
extern bit b25_FD0C_13, b25_FD2E_0, b25_FD2E_1, b25_FD2E_2, b25_FD78_2, b25_FD20_9;
extern bit b25_FD5A_1, b25_FD5C_1, b25_FD76_0, b25_FD76_1;
extern bit b25_FD78_0, b25_FD88_4, b25_FD04_5, b25_FD94_15;
extern bit b25_FD1A_9, b25_FD02_15, b25_FD36_5, b25_FD34_0;
extern const uint8 c25_48381, c25_482AB, c25_48198, c25_48339;
extern const uint8 c25_48AAD[], c25_4DCB4[], c25_4AFEE[], c25_4AFFE[];
extern const uint8 c25_48AEC[], c25_4DB1D[], c25_4DBBE[], c25_4950E[], c25_4EC6E[];
extern void f_60882(uint16 ax, uint8 x);
extern uint8 f_609A4(uint16 map);
extern uint16 f_609D8(uint16 map);
extern uint16 f_60174(uint16 a, sint16 b);
extern uint8 f_606E2(uint8 a, uint8 b);
extern uint16 f_60220(uint16 a, uint8 b);
extern void f_60B90(uint16 ax, uint16 x);
extern uint8 f_60BDE(uint16 map);
extern void f_3CFEA(void);
extern void f_36262(void);
extern void f_17BEC(void);
extern void f_126FC(void);
extern void f_1FC3A(void);
extern void f_3F852(void);
extern void f_36A58(void);
extern void f_3D340(void);
extern void f25_1D69C(void);
extern void f_3C7E0(void);
extern void f_17D14(void);
extern void f_3F770(void);
extern void f_31916(void);
extern void f_28A94(void);
extern void f_11000(void);
extern void f_195EC(void);

void f_1ED7E(void) /* 011025: 0x1ED7E */
{
    f_60882((uint16)c25_48AAD, v25_E048);
    w25_FB3A = (uint16)f_609A4((uint16)c25_4DCB4) << 3;
    w25_FAEE = f_60174(f_609D8((uint16)c25_4AFEE), (sint16)(sint8)v25_E466 << 4);
    if (v25_E049 < c25_48381 && !b25_FD0C_13 &&
        (b25_FD2E_1 || b25_FD2E_0 || (b25_FD2E_2 && v25_E044 < c25_482AB)) &&
        !b25_FD78_2) {
        w25_FAF2 = c25_48198;
        w25_FAF4 = f_609D8((uint16)c25_4AFFE);
        b25_FD20_9 = 1;
    } else {
        b25_FD20_9 = 0;
    }
    if (b25_FD0C_13)
        w25_FAF0 = 0x8000;
    else
        w25_FAF0 = 0xA000;
    f_60882((uint16)c25_48AEC, v25_E048);
    v25_CAEB = f_609A4((uint16)c25_4DB1D);
    if (b25_FD5A_1) {
        if (!b25_FD76_0)
            v25_C674 = f_606E2(v25_C673, v25_CAEB);
        else
            v25_C674 = v25_C67D;
        pw0_FE30 = (uint16)(((uint32)((uint16)v25_C674 << 8) * 0x04E3) >> 16);
    }
    if (b25_FD5C_1) {
        if (!b25_FD76_1)
            v25_C8D4 = f_606E2(v25_C8D3, v25_CAEB);
        else
            v25_C8D4 = v25_C8DD;
        pw1_FE32 = (uint16)(((uint32)((uint16)v25_C8D4 << 8) * 0x04E3) >> 16);
    }
    f_60882((uint16)c25_48AAD, v25_E048);
    v25_FA0A = f_609A4((uint16)c25_4DBBE);
    f_3CFEA();
    f_36262();
    if (b25_FD78_0 || b25_FD88_4)
        b25_FD04_5 = 1;
    else
        b25_FD04_5 = 0;
    f_17BEC();
    if (b25_FD94_15) {
        if (v25_CA4A != 0) {
            v25_CA4A--;
            if (v25_CA4A == 0)
                P6_FFCC_7 = 1;
        } else {
            v25_CA4A = 0x13;
            P6_FFCC_7 = 0;
        }
    }
    f_126FC();
}

void f_1EEF2(void) /* 011025: 0x1EEF2 */
{
    if (b25_FD1A_9 && w25_C1EA < 0xFFFF) {
        w25_C1EA++;
        if (c25_48339 <= w25_C1EA)
            b25_FD02_15 = 1;
    }
    if (!b25_FD36_5)
        w25_C286 = f_60220(w25_C286, v25_C292);
    f_1FC3A();
    if (b25_FD34_0) {
        if (v25_E0F6 > 6)
            v25_E0F7 = 1;
        else
            v25_E0F7 = v25_E0F6;
    } else {
        f_60B90((uint16)c25_4950E, w25_C986);
        v25_E0F7 = f_60BDE((uint16)c25_4EC6E);
    }
    f_3F852();
    f_36A58();
    f_3D340();
    f25_1D69C();
    f_3C7E0();
    f_17D14();
    f_3F770();
    f_31916();
    if (v25_F9FA != 0)
        f_28A94();
    f_11000();
    f_195EC();
}
#endif
