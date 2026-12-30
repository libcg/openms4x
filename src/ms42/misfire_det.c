/*
 * misfire_det.c - MS42 cylinder roughness and misfire detection
 */
#include "ms42.h"


/* Bits */
extern bit b_FD06_12;
extern bit b_FD14_12;
extern bit b_FD1C_6;
extern bit b_FD1E_13;
extern bit b_FD26_0;
extern bit b_FD3C_5;
extern bit b_FD40_14, b_FD40_15;
extern bit b_FD42_0;
extern bit b_FD46_3, b_FD46_4;
extern bit b_FD7E_0, b_FD7E_1, b_FD7E_3, b_FD7E_4, b_FD7E_5, b_FD7E_6;
extern bit b_FD7E_8, b_FD7E_10, b_FD7E_11, b_FD7E_12, b_FD7E_13, b_FD7E_15;
extern bit b_FD80_2, b_FD80_13;
extern bit b_FD82_6;
extern bit b_FD84_1, b_FD84_2;
extern bit b_FD88_13, b_FD88_14, b_FD88_15;
extern bit b_FD8A_0, b_FD8A_1, b_FD8A_2, b_FD8A_3, b_FD8A_11;
extern bit b_FD8E_4, b_FD8E_5, b_FD8E_6, b_FD8E_7, b_FD8E_8, b_FD8E_9, b_FD8E_10;
extern bit b_FD94_4;
extern uint16 w_FD9A;

/* RAM */
extern uint8  v_C192, v_C193;
extern uint8  v_C213, v_C214;
extern uint8  v_C216, v_C217, v_C218;
extern uint8  v_C21B, v_C21C, v_C21D[];
extern uint8  v_C225, v_C226, v_C227, v_C2D2;
extern uint8  v_C428, v_C42A, v_C42D, v_C42E, v_C45A, v_C45B;
extern uint8  v_C618, v_C619, v_C61A[];
extern uint8  v_C620, v_C621, v_C622, v_C623, v_C624;
extern uint8  v_C626, v_C627, v_C628, v_C629;
extern uint8  v_C62A, v_C62B, v_C62C, v_C62D, v_C62E;
extern uint8  v_C85A, v_C866, v_C872, v_C87E, v_C88A, v_C896;
extern uint8  v_CA22[], v_CA2C;
extern uint8  v_CA2E[], v_CA38;
extern uint8  v_CA3A[], v_CA44;
extern uint8  v_CA46[], v_CA50;
extern uint8  v_CA52[], v_CA5C;
extern uint8  v_CA5E[], v_CA68;
extern uint8  v_CA6A[], v_CA74;
extern uint8  v_CE64;
extern uint16 w_CFEC;
extern uint16 w_D032;
extern uint16 w_E276, w_E27A, w_E27C[];
extern uint16 w_E288, w_E28A;
extern uint16 w_E28C[], w_E298[], w_E2A4[];
extern uint16 w_E2B0, w_E2B2, w_E2B4, w_E2B6;
extern uint32 ul_E2B8;
extern uint16 w_E2BC, w_E2BE, w_E2C0, w_E2C2, w_E2C4;
extern sint16 sw_E2C6, sw_E2C8, sw_E2CA;
extern uint16 w_E2CC;
extern sint16 sw_E2CE[];
extern uint16 w_E2DA[];
extern sint16 sw_E2E6[];
extern uint16 w_E2F2, w_E2F4;
extern sint16 sw_E2F6[], sw_E302[];
extern uint16 w_E30E[];
extern sint16 sw_E31A, sw_E31C, sw_E31E;
extern uint8  v_E56D;
extern uint8  v_F919;
extern uint16 w_FA44;
extern uint8  v_FA45;

/* Calibration (DPP0: 0x48000..0x4BFFF) */
extern const uint8  c_4817B, c_4817D, c_481D1, c_4821A;
#if SW_GEN >= 0x0110C6
extern const uint8  c_48200;
#else
extern const uint8  c_481FF[];
#define c_48200 c_481FF[1]
#endif
extern const uint8  c_482AA, c_482C7, c_482D3, c_482DB, c_482F6, c_482FE;
extern const uint16 c_4845A, c_4845E, c_48460, c_48462, c_48474, c_4849A;
extern const uint16 c_48658, c_48724, c_48726, c_48728, c_487F6, c_4883A;
extern const uint8  c_48922[], c_48927[], c_4894C[], c_48965[], c_4896A[];
extern const uint8  c_48A99[];
extern const uint8  c_48AC9[], c_48AD0[], c_48AD7[], c_48ADE[];
extern const uint8  c_48AE5[], c_48AEC[], c_48AF3[], c_48AFA[];
extern const uint8  c_48B01[], c_48B08[], c_48B0F[], c_48B16[];
extern const uint8  c_48B1D[], c_48B24[], c_48B2B[], c_48B32[];
extern const uint8  c_48B39[], c_48B40[], c_48B47[], c_48B4E[];
extern const uint8  c_48B55[], c_48B5C[], c_48B63[], c_48B6A[];
extern const uint8  c_48C57[], c_48C64[];
extern const uint8  c_48E96[], c_48E9D[], c_48EA4[], c_48EAB[], c_48EB2[], c_48EB9[];
extern const uint8  c_493E6[], c_49738[];
extern const uint8  c_49B0E[], c_49B16[], c_49B4E[];
extern const uint8  c_4A6A0[], c_4A6E8[], c_4A730[], c_4A778[];
extern const uint8  c_4A7C0[], c_4A808[], c_4A850[], c_4A898[];
extern const uint8  c_4A8E0[], c_4A928[], c_4A970[], c_4A9B8[];
extern const uint8  c_4AF74[], c_4AF7C[];
extern const uint8  c_4B28A[], c_4B31A[];

/* Calibration (DPP1: 0x50000..0x53FFF) */
extern const uint8  c_5210B[], c_52117[], c_52123[], c_5212F[], c_5213B[];
extern const uint16 c_52148[];
extern const uint8  c_526D8[], c_526E8[], c_526F8[], c_52708[], c_52718[], c_52728[], c_52738[];

/* Calibration (DPP2: 0x4C000..0x4FFFF) */
extern const uint8  c_4CA44[], c_4CA50[], c_4CA5C[], c_4CA68[];
extern const uint8  c_4CA74[], c_4CA80[], c_4CA8C[], c_4CA98[];
extern const uint8  c_4CAA4[], c_4CAB0[], c_4CABC[], c_4CAC8[];
extern const uint8  c_4D1F5[], c_4D1F9[], c_4D51D[];
extern const uint8  c_4E8E4[], c_4E908[], c_4E92C[], c_4F3E3[];

/* Helpers */
extern void   f_1FBAC(uint8 *p);
extern void   f_24548(uint8 *rec, const uint8 *cfg, uint8 a, uint8 b);
extern void   f_2490E(uint8 *rec, const uint8 *cfg, uint8 a, uint8 b);
extern void   f_3C8D0(uint16 id);
extern void   f_3CA62(uint16 id);
extern bit    f_3CD80(uint16 id);
extern void   f_3CDB4(uint16 id);
extern uint16 f_60000(sint16 x);
extern sint16 f_60148(sint16 a, sint16 b);
extern uint16 f_60174(uint16 a, sint16 b);
extern uint16 f_601AE(uint16 a, uint16 b);
extern sint16 f_601CC(uint16 a, uint16 b);
extern sint16 f_601E8(sint16 a, sint16 b);
extern uint16 f_60220(uint16 a, uint16 b);
extern sint16 f_6030E(sint16 a, uint16 b);
extern sint16 f_604AE(sint16 a, uint16 b);
extern sint16 f_604FE(sint16 a, uint16 b);
extern uint16 f_60562(uint16 a, uint16 b);
extern uint16 f_60578(uint16 a, uint16 b);
extern sint16 f_60626(uint16 a, sint16 b);
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);
extern uint8  f_6079E(uint16 *arr, uint16 n);
extern void   f_60882(const uint8 *tbl, uint8 x);
extern void   f_608CA(const uint8 *tbl, uint8 x);
extern void   f_6095A(const uint8 *tbl, uint16 x);
extern uint8  f_609A4(const uint8 *tbl);
extern uint16 f_609D8(const uint8 *tbl);
extern uint8  f_60A0C(const uint8 *tbl);
extern uint16 f_60AA4(const uint8 *tbl);
extern void   f_60B90(const uint8 *tbl, uint16 x);
extern uint8  f_60BDE(const uint8 *tbl);

#if SW_GEN >= 0x0110C6
#define MISF_DTC0 0x0055
#define MISF_M0   0xFFEF
#define MISF_M1   0xFFDF
#define MISF_M2   0xFFBF
#define MISF_M3   0xFF7F
#define MISF_M4   0xFEFF
#define MISF_M5   0xFDFF
#define MISF_M6   0xFBFF
#else
#define MISF_DTC0 0x0054
#define MISF_M0   0xFFF7
#define MISF_M1   0xFFEF
#define MISF_M2   0xFFDF
#define MISF_M3   0xFFBF
#define MISF_M4   0xFF7F
#define MISF_M5   0xFEFF
#define MISF_M6   0xFDFF
#endif

#define CYL_LOOKUP(ax1, ax2, m2d, m1d) { \
    f_60882(ax1, v_C42E); \
    f_608CA(ax2, v_FA45); \
    sw_E2CA = (sint16)(f_60AA4(m2d) + 0x8000u); \
    w_E2BE = f_609D8(m1d); \
}

#if SW_GEN < 0x0110AB
extern const uint8 c25_48207;
#define MISF_K_LIM c25_48207
#else
#define MISF_K_LIM c_48200
#endif

#define FMON_REP(fn, rec, cfg, k1, k2, bflag, stbyte, clrmask) { \
    if (b_FD26_0) { \
        fn(rec, cfg, k1, k2); \
        bflag = b_FD82_6; \
        if (stbyte & 0x20) \
            w_CFEC &= (uint16)(clrmask); \
    } else { \
        v_C62E = 0; \
    } \
}

#if SW_GEN >= 0x0110C6
#define CYL_CAT_EXT() \
    if (b_FD1C_6) \
        v_C62E = v_C62E | 0x08; \
    else \
        v_C62E &= 0xF7;
#define CYL_EMIS_EXT() \
    if (b_FD1C_6) \
        v_C62E |= 0x08; \
    else \
        v_C62E &= 0xF7;
#else
#define CYL_CAT_EXT()
#define CYL_EMIS_EXT()
#endif

#if SW_GEN >= 0x0110AB
#define CYL_CAT_CHECK(idx, id, rec, stbyte, cfg, bflag, clrmask) { \
    if (w_E28C[idx] > c_48460 || r8 == (idx)) { \
        f_3C8D0(id); \
        if (stbyte & 0x08) \
            v_C21B |= (uint8)c_52148[idx]; \
        if (f_3CD80(id)) { \
            b_FD7E_11 = 1; \
            v_C62E = (rec[0] & 0x0F) | 1; \
            CYL_CAT_EXT() \
        } \
    } \
    FMON_REP(f_2490E, rec, cfg, MISF_K_LIM, MISF_K_LIM, bflag, stbyte, clrmask); \
}

#define CYL_EMIS_CHECK(idx, id, rec, stbyte, cfg, bflag, clrmask) { \
    if (w_E298[idx] > c_48462 || r8 == (idx)) { \
        f_3CA62(id); \
        if (stbyte & 0x08) \
            v_C21C |= (uint8)c_52148[idx]; \
        if (b_FD7E_13) \
            v_C62E = (rec[0] & 0x0F) | 4; \
        else \
            v_C62E = (rec[0] & 0x0F) | 2; \
        CYL_EMIS_EXT() \
    } \
    FMON_REP(f_2490E, rec, cfg, MISF_K_LIM, MISF_K_LIM, bflag, stbyte, clrmask); \
}
#else
#define CYL_CAT_CHECK(idx, id, rec, stbyte, cfg, bflag, clrmask) { \
    if (w_E28C[idx] > c_48460 || r8 == (idx)) { \
        f_3C8D0(id); \
        if (stbyte & 0x08) \
            v_C21B |= (uint8)c_52148[idx]; \
        v_C62E = 1; \
    } \
    FMON_REP(f_2490E, rec, cfg, MISF_K_LIM, MISF_K_LIM, bflag, stbyte, clrmask); \
}

#define CYL_EMIS_CHECK(idx, id, rec, stbyte, cfg, bflag, clrmask) { \
    if (w_E298[idx] > c_48462 || r8 == (idx)) { \
        f_3CA62(id); \
        if (stbyte & 0x08) \
            v_C21C |= (uint8)c_52148[idx]; \
        v_C62E = 2; \
    } \
    FMON_REP(f_24548, rec, cfg, MISF_K_LIM, MISF_K_LIM, bflag, stbyte, clrmask); \
}
#endif

inline bit bit_test(uint16 m, uint8 n) { return ((1u << n) & m) != 0; }

void f_1D7EC(void) /* 0110C6: 0x1D7EC */
{
    sint16 r9;
    uint16 r8;
    uint16 r7;
    sint16 r6;

    b_FD7E_3 = !bit_test(w_E28A, v_C428);
    r7 = c_5213B[v_C618];
    if (b_FD1E_13)
        b_FD7E_5 = 1;

    if (!b_FD84_1 && w_E27A != 0xFFFFu) {
        w_E288 = f_60174(w_E27A, -(f_604AE(sw_E2F6[v_C42D], w_E27A) >> 6));
    } else if ((sint16)v_C619 < 7) {
        v_C619 = 7;
    }

    if ((uint8)c_52148[v_C42D] & w_FD9A) {
        v_C620 &= (uint8)~c_52148[v_C42D];
        if (v_C61A[v_C42D] == 0) {
            f_60882(c_48A99, v_C42E);
            if (!b_FD7E_8 && !b_FD84_2 && !b_FD06_12 &&
                v_C42E > c_482DB && v_C42E < c_482D3 &&
                f_609A4(c_4D51D) < v_FA45 &&
                v_C619 == 0 && !b_FD14_12) {
                w_E28A |= c_52148[c_5212F[v_C618]];
                if (b_FD42_0) {
                    f_60882(c_48C57, v_C42E);
                    f_6095A(c_493E6, w_FA44);
#if SW_GEN >= 0x0110C6
                    w_E2C4 = f_60AA4(c_4B28A);
                    r9 = f_60626(w_E2C4, w_E2BC);
#else
                    r9 = f_60626(f_60AA4(c_4B28A), w_E2BC);
#endif
                } else {
                    f_60882(c_48C64, v_C42E);
                    f_6095A(c_493E6, w_FA44);
#if SW_GEN >= 0x0110C6
                    w_E2C4 = f_60AA4(c_4B31A);
                    r9 = f_60626(w_E2C4, w_E2BC);
#else
                    r9 = f_60626(f_60AA4(c_4B31A), w_E2BC);
#endif
                }
#if SW_GEN >= 0x0110C6
                if (b_FD46_3) {
                    f_60882(c_48965, v_C45A);
                    r9 = f_60562(r9, (uint16)f_609A4(c_4D1F5) + 1u);
                }
#endif
                if (b_FD46_4) {
                    f_60882(c_4896A, v_C45B);
                    r9 = f_60562(r9, (uint16)f_609A4(c_4D1F9) + 1u);
                }
                if (!b_FD7E_1) {
                    r9 = f_60148(r9, f_60578(w_E288, w_E2F2));
                }
                if ((v_C620 & 0x3Fu) && !b_FD40_15 && !b_FD40_14) {
                    f_60882(c_4894C, v_C42E);
                    r9 = f_604AE(r9, f_609D8(c_49B4E));
                }
                sw_E2E6[v_C42D] = -r9;
            } else {
                w_E28A &= ~c_52148[c_5212F[v_C618]];
                sw_E2E6[v_C42D] = (sint16)0x8000;
            }
        } else {
            v_C61A[v_C42D]--;
            w_E28A &= ~c_52148[c_5212F[v_C618]];
            sw_E2E6[v_C42D] = (sint16)0x8000;
        }
    } else {
        if (v_C61A[v_C42D] == 2)
            v_C620 |= (uint8)c_52148[v_C42D];
        else
            v_C61A[v_C42D] = 2;
        w_E28A &= ~c_52148[c_5212F[v_C618]];
        sw_E2E6[v_C42D] = (sint16)0x8000;
    }

    sw_E2C6 = f_604FE(f_601CC(w_E30E[c_5210B[v_C618]], w_E30E[c_52117[v_C618]]), 6);
    sw_E2C8 = f_601CC(w_E30E[c_52123[v_C618]], w_E288);

    switch (r7) {
    case 0:
        if (b_FD42_0)
            goto L_cyl0_on;
        CYL_LOOKUP(c_48AD7, c_48ADE, c_4A6E8, c_4CA50);
        break;
    case 1:
        if (b_FD42_0)
            CYL_LOOKUP(c_48AE5, c_48AEC, c_4A730, c_4CA5C)
        else
            CYL_LOOKUP(c_48AF3, c_48AFA, c_4A778, c_4CA68)
        break;
    case 2:
        if (b_FD42_0)
            CYL_LOOKUP(c_48B01, c_48B08, c_4A7C0, c_4CA74)
        else
            CYL_LOOKUP(c_48B0F, c_48B16, c_4A808, c_4CA80)
        break;
    case 3:
        if (b_FD42_0)
            CYL_LOOKUP(c_48B1D, c_48B24, c_4A850, c_4CA8C)
        else
            CYL_LOOKUP(c_48B2B, c_48B32, c_4A898, c_4CA98)
        break;
    case 4:
        if (b_FD42_0)
            CYL_LOOKUP(c_48B39, c_48B40, c_4A8E0, c_4CAA4)
        else
            CYL_LOOKUP(c_48B47, c_48B4E, c_4A928, c_4CAB0)
        break;
    case 5:
        if (b_FD42_0)
            CYL_LOOKUP(c_48B55, c_48B5C, c_4A970, c_4CABC)
        else
            CYL_LOOKUP(c_48B63, c_48B6A, c_4A9B8, c_4CAC8)
        break;
    L_cyl0_on:
        CYL_LOOKUP(c_48AC9, c_48AD0, c_4A6A0, c_4CA44);
        break;
    }

    r9 = f_60148(
        f_601CC(w_E30E[c_5212F[v_C618]], w_E30E[c_5210B[v_C618]]),
        f_601CC(w_E288, w_E30E[c_5210B[v_C618]])
    );
    if (b_FD42_0) {
        f_60882(c_48922, v_C42E);
        w_E2C2 = f_609D8(c_4AF74);
        if (r9 > 0) {
            w_E2C0 = f_609D8(c_49B0E);
            r9 = f_60626(w_E2C0, r9);
        } else {
            r9 = 0;
        }
    } else {
        f_60882(c_48927, v_C42E);
        w_E2C2 = f_609D8(c_4AF7C);
        if (r9 > 0) {
            w_E2C0 = f_609D8(c_49B16);
            r9 = f_60626(w_E2C0, r9);
        } else {
            r9 = 0;
        }
    }
    w_E2DA[v_C42A] = w_E2CC = f_6075C(w_E2CC, r9, w_E2C2);

    r9 = f_601E8(f_601E8(sw_E2C6, sw_E2C8), sw_E2CA);
    if (r9 == (sint16)0x8000)
#if SW_GEN >= 0x0110C6
        r9++;
#else
        r9 = (sint16)0x8001;
#endif
    if (r9 < 0)
        r9 = -f_60626(w_E2BE, -r9);
    else
        r9 = f_60626(w_E2BE, r9);
    sw_E2CE[r7] = f_60148(r9, w_E2CC);

    if (c_52148[c_5210B[v_C618]] & w_E28A) {
        ul_E2B8++;
        if (sw_E2CE[r7] < sw_E2E6[r7]) {
            w_E2A4[r7]++;
            v_C621 |= (uint8)c_52148[r7];
        } else {
            v_C621 &= (uint8)~c_52148[r7];
        }
    } else {
        v_C621 &= (uint8)~c_52148[r7];
    }

    if (v_C42D == 0) {
        b_FD7E_0 = 0;
        if (!b_FD7E_5) {
            if (b_FD3C_5 && v_C620 == 0x3F &&
                !b_FD7E_8 && !b_FD84_1 && !b_FD84_2 && !b_FD06_12 &&
                !b_FD88_13 && !b_FD94_4 && !b_FD88_14 && !b_FD88_15 &&
                !b_FD8A_0 && !b_FD8A_1 && !b_FD8A_2 && !b_FD8A_3 &&
                v_C42E > c_482FE && v_C42E < c_482F6 && v_C619 == 0) {
                r9 = f_601CC(w_E27A, w_E27C[0]);
#if SW_GEN >= 0x0110C6
                r6 = r9 / 6;
                for (r8 = 1; r8 < 6; r8++) {
                    r9 = f_601E8(f_601CC(w_E27C[r8], w_E27C[0]), r8 * (uint16)r6);
                    if (r9 > 0x01FF)
                        r9 = 0x7FFF;
                    else if (r9 < -0x01FF)
                        r9 = (sint16)0x8001;
                    else
                        r9 <<= 6;
                    r9 = f_6030E(r9, w_E27C[0]);
                    r9 = (sint16)(f_6075C((uint16)(sw_E302[r8] + 0x8000u), (uint16)(r9 + 0x8000u), c_4883A) + 0x8000u);
                    sw_E302[r8] = r9;
                }
                sw_E31A = f_601E8(sw_E302[0], sw_E302[3]);
                sw_E31C = f_601E8(sw_E302[1], sw_E302[4]);
                sw_E31E = f_601E8(sw_E302[2], sw_E302[5]);
                r9 = f_601CC(w_E27A, w_E27C[0]);
                if (f_60000(r9) < c_4849A &&
                    f_60000(sw_E31A) < (c_48474 << 6) &&
                    f_60000(sw_E31C) < (c_48474 << 6) &&
                    f_60000(sw_E31E) < (c_48474 << 6)) {
                    b_FD7E_0 = 1;
                    b_FD7E_6 = 0;
                    for (r8 = 1; r8 < 6; r8++) {
                        r9 = f_601E8(f_601CC(w_E27C[r8], w_E27C[0]), r8 * (uint16)r6);
                        if (r9 > 0x01FF)
                            r9 = 0x7FFF;
                        else if (r9 < -0x01FF)
                            r9 = (sint16)0x8001;
                        else
                            r9 <<= 6;
#else
                if ((r9 >= 0 && r9 < c_4849A) || (r9 < 0 && r9 > -(sint16)c_4849A)) {
                    b_FD7E_0 = 1;
                    b_FD7E_6 = 0;
                    r6 = r9 / 6;
                    for (r8 = 1; r8 < 6; r8++) {
                        r9 = f_60148(f_601CC(w_E27C[r8], w_E27C[0]), -(r6 * r8));
                        if (r9 > 0x07FF)
                            r9 = 0x7FFF;
                        else if (r9 < -0x07FF)
                            r9 = (sint16)0x8000;
                        else
                            r9 <<= 6;
#endif
                        r9 = f_6030E(r9, w_E27C[0]);
                        r9 = (sint16)(f_6075C((uint16)(sw_E2F6[r8] + 0x8000u), (uint16)(r9 + 0x8000u), c_487F6) + 0x8000u);
                        if (r9 > (sint16)(c_48658 << 6)) {
                            r9 = (sint16)(c_48658 << 6);
                            v_C62E = 1;
                            b_FD7E_6 = 1;
                        } else if (r9 < -(sint16)(c_48658 << 6)) {
                            r9 = -(sint16)(c_48658 << 6);
                            v_C62E = 1;
                            b_FD7E_6 = 1;
                        }
                        sw_E2F6[r8] = r9;
                    }
                    if (!b_FD7E_1) {
                        w_E2F2 = f_60220(w_E2F2, w_E2F4);
                        if (w_E2F2 == 0)
                            b_FD7E_1 = 1;
                    }
                    FMON_REP(f_24548, v_CA22, c_526D8, c_481D1, c_4821A, b_FD8E_4, v_CA2C, MISF_M0);
                }
            }
        } else {
            v_C62E = 2;
            FMON_REP(f_24548, v_CA22, c_526D8, c_481D1, c_4821A, b_FD8E_4, v_CA2C, MISF_M0);
        }
        b_FD7E_5 = 0;
    }

    w_E30E[c_5212F[v_C618]] = w_E288;

#if SW_GEN >= 0x0110AB
    if (!b_FD7E_12) {
#endif

    if (v_C621 & (uint8)c_52148[v_C428]) {
        f_60882(c_48EA4, v_C42E);
        f_608CA(c_48EAB, v_FA45);
        r8 = f_60A0C(c_4E908);
    } else {
        r8 = 0;
    }

    if ((v_C622 & (uint8)c_52148[v_C428]) && (v_C622 & 0x3Fu) != 0x3Fu && !b_FD8A_11) {
        f_60882(c_48EB2, v_C42E);
        f_608CA(c_48EB9, v_FA45);
        r8 += f_60A0C(c_4E92C);
    }

    if (v_C623 & (uint8)c_52148[v_C428]) {
        r8 += 100;
        v_C623 &= (uint8)~c_52148[v_C428];
    }

    if ((w_E2B2 = r8) >= 100) {
        f_60882(c_48E96, v_C42E);
        f_608CA(c_48E9D, v_FA45);
        w_E28C[v_C428] += f_60A0C(c_4E8E4);
        w_E298[v_C428]++;
        w_E2B0++;
        f_1FBAC(&v_C626);
        f_1FBAC(&v_C62A);
    }

#if SW_GEN >= 0x0110AB
    if (v_C42E <= c_482C7 && v_FA45 <= c_482AA)
        w_D032++;
#endif

    w_E2B4++;
    if (w_E2B4 == 600) {
        b_FD80_2 = 0;
        r8 = 0;
        r9 = 0;
        do {
            r8 = f_601AE(r8, w_E28C[r9]);
#if SW_GEN >= 0x0110AB
        } while (r9++ < 5);
#else
        } while (r9++ <= 4);
#endif
#if SW_GEN >= 0x0110AB
        if (r8 > c_48724) {
            r8 = f_6079E(w_E28C, 6);
            b_FD7E_10 = 1;
            if (w_D032 < c_4845A) {
                v_C225 = 3;
            } else {
                v_C225++;
                f_60B90(c_49738, w_E276);
                v_C225 += f_60BDE(c_4F3E3);
                if (v_C225 > 3)
                    v_C225 = 3;
            }
            v_C216 = v_C628;
            v_C217 = v_C627;
            v_C218 = v_C629;

            CYL_CAT_CHECK(0, MISF_DTC0 + 0, v_CA2E, v_CA38, c_526E8, b_FD8E_5,  MISF_M1);
            CYL_CAT_CHECK(1, MISF_DTC0 + 1, v_CA3A, v_CA44, c_526F8, b_FD8E_6,  MISF_M2);
            CYL_CAT_CHECK(2, MISF_DTC0 + 2, v_CA46, v_CA50, c_52708, b_FD8E_7,  MISF_M3);
            CYL_CAT_CHECK(3, MISF_DTC0 + 3, v_CA52, v_CA5C, c_52718, b_FD8E_8,  MISF_M4);
            CYL_CAT_CHECK(4, MISF_DTC0 + 4, v_CA5E, v_CA68, c_52728, b_FD8E_9,  MISF_M5);
            CYL_CAT_CHECK(5, MISF_DTC0 + 5, v_CA6A, v_CA74, c_52738, b_FD8E_10, MISF_M6);

            r9 = 0;
            do {
                if (v_C21B & c_52148[r9])
                    *(v_C21D + r9) |= (uint8)(~c_52148[r9]) & v_C21B;
            } while (r9++ < 5);
            v_C21B = 0;

            if (b_FD7E_11) {
                if (!(v_C624 & (uint8)c_52148[r8])) {
                    if (v_C214 < c_4817B) {
                        v_C624 |= (uint8)c_52148[r8];
                        v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
                        v_C214++;
                        v_C213 = c_4817D;
                        if ((v_C85A & 0x42u) == 0x42u || (v_C866 & 0x42u) == 0x42u ||
                            (v_C872 & 0x42u) == 0x42u || (v_C87E & 0x42u) == 0x42u ||
                            (v_C88A & 0x42u) == 0x42u || (v_C896 & 0x42u) == 0x42u)
                            b_FD80_2 = 1;
                    } else {
                        b_FD80_2 = 1;
                    }
                } else {
                    if ((v_C85A & 0x42u) == 0x42u || (v_C866 & 0x42u) == 0x42u ||
                        (v_C872 & 0x42u) == 0x42u || (v_C87E & 0x42u) == 0x42u ||
                        (v_C88A & 0x42u) == 0x42u || (v_C896 & 0x42u) == 0x42u)
                        b_FD80_2 = 1;
                }
            }
        } else {
            b_FD7E_10 = 0;
            if (v_C624 == 0)
                b_FD7E_11 = 0;
            FMON_REP(f_24548, v_CA2E, c_526E8, MISF_K_LIM, MISF_K_LIM, b_FD8E_5,  v_CA38, MISF_M1);
            FMON_REP(f_24548, v_CA3A, c_526F8, MISF_K_LIM, MISF_K_LIM, b_FD8E_6,  v_CA44, MISF_M2);
            FMON_REP(f_24548, v_CA46, c_52708, MISF_K_LIM, MISF_K_LIM, b_FD8E_7,  v_CA50, MISF_M3);
            FMON_REP(f_24548, v_CA52, c_52718, MISF_K_LIM, MISF_K_LIM, b_FD8E_8,  v_CA5C, MISF_M4);
            FMON_REP(f_24548, v_CA5E, c_52728, MISF_K_LIM, MISF_K_LIM, b_FD8E_9,  v_CA68, MISF_M5);
            FMON_REP(f_24548, v_CA6A, c_52738, MISF_K_LIM, MISF_K_LIM, b_FD8E_10, v_CA74, MISF_M6);
        }
        w_D032 = 0;
#else
        if (r8 > c_48724) {
            r8 = f_6079E(w_E28C, 6);
            b_FD7E_10 = 1;
            b_FD7E_11 = 1;
            if (!(v_C624 & (uint8)c_52148[r8])) {
                if (v_C214 < c_4817B) {
                    v_C624 |= (uint8)c_52148[r8];
                    v_E56D = v_C192 | v_C193 | v_CE64 | v_F919 | v_C624;
                    v_C214++;
                    v_C213 = c_4817D;
                    if ((v_C85A & 0x42u) == 0x42u || (v_C866 & 0x42u) == 0x42u ||
                        (v_C872 & 0x42u) == 0x42u || (v_C87E & 0x42u) == 0x42u ||
                        (v_C88A & 0x42u) == 0x42u || (v_C896 & 0x42u) == 0x42u)
                        b_FD80_2 = 1;
                } else {
                    b_FD80_2 = 1;
                }
            } else {
                b_FD80_2 = 1;
            }
        } else {
            b_FD7E_10 = 0;
            b_FD7E_11 = 0;
        }
        v_C216 = v_C628;
        v_C217 = v_C627;
        v_C218 = v_C629;
        if (b_FD7E_10) {
            CYL_CAT_CHECK(0, MISF_DTC0 + 0, v_CA2E, v_CA38, c_526E8, b_FD8E_5,  MISF_M1);
            CYL_CAT_CHECK(1, MISF_DTC0 + 1, v_CA3A, v_CA44, c_526F8, b_FD8E_6,  MISF_M2);
            CYL_CAT_CHECK(2, MISF_DTC0 + 2, v_CA46, v_CA50, c_52708, b_FD8E_7,  MISF_M3);
            CYL_CAT_CHECK(3, MISF_DTC0 + 3, v_CA52, v_CA5C, c_52718, b_FD8E_8,  MISF_M4);
            CYL_CAT_CHECK(4, MISF_DTC0 + 4, v_CA5E, v_CA68, c_52728, b_FD8E_9,  MISF_M5);
            CYL_CAT_CHECK(5, MISF_DTC0 + 5, v_CA6A, v_CA74, c_52738, b_FD8E_10, MISF_M6);

            for (r8 = 0; r8 < 6; r8++) {
                if (v_C21B & c_52148[r8])
                    *(v_C21D + r8) |= (uint8)(~c_52148[r8]) & v_C21B;
            }
            v_C21B = 0;
        } else {
            FMON_REP(f_24548, v_CA2E, c_526E8, MISF_K_LIM, MISF_K_LIM, b_FD8E_5,  v_CA38, MISF_M1);
            FMON_REP(f_24548, v_CA3A, c_526F8, MISF_K_LIM, MISF_K_LIM, b_FD8E_6,  v_CA44, MISF_M2);
            FMON_REP(f_24548, v_CA46, c_52708, MISF_K_LIM, MISF_K_LIM, b_FD8E_7,  v_CA50, MISF_M3);
            FMON_REP(f_24548, v_CA52, c_52718, MISF_K_LIM, MISF_K_LIM, b_FD8E_8,  v_CA5C, MISF_M4);
            FMON_REP(f_24548, v_CA5E, c_52728, MISF_K_LIM, MISF_K_LIM, b_FD8E_9,  v_CA68, MISF_M5);
            FMON_REP(f_24548, v_CA6A, c_52738, MISF_K_LIM, MISF_K_LIM, b_FD8E_10, v_CA74, MISF_M6);
        }
#endif
        w_E2B4 = 0;
        v_C626 = 0;
        v_C628 = 0;
        v_C627 = 0;
        v_C629 = 0;
        w_E28C[0] = 0;
        w_E28C[1] = 0;
        w_E28C[2] = 0;
        w_E28C[3] = 0;
        w_E28C[4] = 0;
        w_E28C[5] = 0;
    }

    if (v_C214 > 0)
        b_FD7E_4 = 1;
    else
        b_FD7E_4 = 0;

    w_E2B6++;
    if (w_E2B6 == 3000) {
#if SW_GEN >= 0x0110AB
        if (v_C227 >= 4) {
            if (b_FD80_13) {
                f_3CDB4(MISF_DTC0 + 0);
                f_3CDB4(MISF_DTC0 + 1);
                f_3CDB4(MISF_DTC0 + 2);
                f_3CDB4(MISF_DTC0 + 3);
                f_3CDB4(MISF_DTC0 + 4);
                f_3CDB4(MISF_DTC0 + 5);
            }
        } else {
            v_C227++;
        }
        if (w_E2B0 > c_4845E)
            b_FD7E_15 = 1;
        if ((b_FD7E_13 && w_E2B0 > c_48728) || (!b_FD7E_13 && w_E2B0 > c_48726)) {
            r8 = f_6079E(w_E298, 6);
            b_FD7E_10 = 1;
            v_C2D2++;
            if (b_FD7E_13 && v_C226 < 4)
                v_C226++;
            if (!b_FD7E_13 || v_C226 >= 4) {
                v_C216 = v_C62C;
                v_C217 = v_C62B;
                v_C218 = v_C62D;

                CYL_EMIS_CHECK(0, MISF_DTC0 + 0, v_CA2E, v_CA38, c_526E8, b_FD8E_5,  MISF_M1);
                CYL_EMIS_CHECK(1, MISF_DTC0 + 1, v_CA3A, v_CA44, c_526F8, b_FD8E_6,  MISF_M2);
                CYL_EMIS_CHECK(2, MISF_DTC0 + 2, v_CA46, v_CA50, c_52708, b_FD8E_7,  MISF_M3);
                CYL_EMIS_CHECK(3, MISF_DTC0 + 3, v_CA52, v_CA5C, c_52718, b_FD8E_8,  MISF_M4);
                CYL_EMIS_CHECK(4, MISF_DTC0 + 4, v_CA5E, v_CA68, c_52728, b_FD8E_9,  MISF_M5);
                CYL_EMIS_CHECK(5, MISF_DTC0 + 5, v_CA6A, v_CA74, c_52738, b_FD8E_10, MISF_M6);

                r9 = 0;
                do {
                    if (v_C21C & c_52148[r9])
                        *(v_C21D + r9) |= (uint8)(~c_52148[r9]) & v_C21C;
                } while (r9++ < 5);
                v_C21C = 0;
            }
        } else {
            b_FD7E_10 = 0;
            FMON_REP(f_24548, v_CA2E, c_526E8, MISF_K_LIM, MISF_K_LIM, b_FD8E_5,  v_CA38, MISF_M1);
            FMON_REP(f_24548, v_CA3A, c_526F8, MISF_K_LIM, MISF_K_LIM, b_FD8E_6,  v_CA44, MISF_M2);
            FMON_REP(f_24548, v_CA46, c_52708, MISF_K_LIM, MISF_K_LIM, b_FD8E_7,  v_CA50, MISF_M3);
            FMON_REP(f_24548, v_CA52, c_52718, MISF_K_LIM, MISF_K_LIM, b_FD8E_8,  v_CA5C, MISF_M4);
            FMON_REP(f_24548, v_CA5E, c_52728, MISF_K_LIM, MISF_K_LIM, b_FD8E_9,  v_CA68, MISF_M5);
            FMON_REP(f_24548, v_CA6A, c_52738, MISF_K_LIM, MISF_K_LIM, b_FD8E_10, v_CA74, MISF_M6);
        }
        b_FD7E_13 = 1;
#else
        if (w_E2B0 > c_4845E)
            b_FD7E_15 = 1;
        if (w_E2B0 > c_48726) {
            r8 = f_6079E(w_E298, 6);
            b_FD7E_10 = 1;
            v_C2D2++;
        } else {
            b_FD7E_10 = 0;
        }
        v_C216 = v_C62C;
        v_C217 = v_C62B;
        v_C218 = v_C62D;
        if (b_FD80_13) {
            v_CA38 |= 0x20;
            v_CA44 |= 0x20;
            v_CA50 |= 0x20;
            v_CA5C |= 0x20;
            v_CA68 |= 0x20;
            v_CA74 |= 0x20;
        }
        if (b_FD7E_10) {
            CYL_EMIS_CHECK(0, MISF_DTC0 + 0, v_CA2E, v_CA38, c_526E8, b_FD8E_5,  MISF_M1);
            CYL_EMIS_CHECK(1, MISF_DTC0 + 1, v_CA3A, v_CA44, c_526F8, b_FD8E_6,  MISF_M2);
            CYL_EMIS_CHECK(2, MISF_DTC0 + 2, v_CA46, v_CA50, c_52708, b_FD8E_7,  MISF_M3);
            CYL_EMIS_CHECK(3, MISF_DTC0 + 3, v_CA52, v_CA5C, c_52718, b_FD8E_8,  MISF_M4);
            CYL_EMIS_CHECK(4, MISF_DTC0 + 4, v_CA5E, v_CA68, c_52728, b_FD8E_9,  MISF_M5);
            CYL_EMIS_CHECK(5, MISF_DTC0 + 5, v_CA6A, v_CA74, c_52738, b_FD8E_10, MISF_M6);

            for (r8 = 0; r8 < 6; r8++) {
                if (v_C21C & c_52148[r8])
                    *(v_C21D + r8) |= (uint8)(~c_52148[r8]) & v_C21C;
            }
            v_C21C = 0;
        } else {
            FMON_REP(f_24548, v_CA2E, c_526E8, MISF_K_LIM, MISF_K_LIM, b_FD8E_5,  v_CA38, MISF_M1);
            FMON_REP(f_24548, v_CA3A, c_526F8, MISF_K_LIM, MISF_K_LIM, b_FD8E_6,  v_CA44, MISF_M2);
            FMON_REP(f_24548, v_CA46, c_52708, MISF_K_LIM, MISF_K_LIM, b_FD8E_7,  v_CA50, MISF_M3);
            FMON_REP(f_24548, v_CA52, c_52718, MISF_K_LIM, MISF_K_LIM, b_FD8E_8,  v_CA5C, MISF_M4);
            FMON_REP(f_24548, v_CA5E, c_52728, MISF_K_LIM, MISF_K_LIM, b_FD8E_9,  v_CA68, MISF_M5);
            FMON_REP(f_24548, v_CA6A, c_52738, MISF_K_LIM, MISF_K_LIM, b_FD8E_10, v_CA74, MISF_M6);
        }
#endif
        w_E2B6 = 0;
        v_C62A = 0;
        v_C62C = 0;
        v_C62B = 0;
        v_C62D = 0;
        w_E2B0 = 0;
        w_E298[0] = 0;
        w_E298[1] = 0;
        w_E298[2] = 0;
        w_E298[3] = 0;
        w_E298[4] = 0;
        w_E298[5] = 0;
    }
#if SW_GEN >= 0x0110AB
    }
#endif
}

