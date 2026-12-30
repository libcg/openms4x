/*
 * obd_dispatch.c - MS42 OBD-II service & PID dispatcher (obd_service_dispatch)
 */
#include "ms42.h"

struct fmon_st12 {
    uint8 st;
    uint8 pad[11];
};

struct obd_m05_stat {
    uint16 f00;
    uint16 f02;
    uint16 f04;
    uint16 f06;
    uint16 f08;
    uint16 f0A;
    uint8  f0C;
    uint8  f0D;
};

extern uint8  v_C3FB;                    /* 0110C6: 0xC3FB (obd_rx_svc) */
extern volatile uint8 v_E588;                    /* 0110C6: 0xE588 (obd_rx_pid) */
extern volatile uint8 v_E589;                    /* 0110C6: 0xE589 (obd_rx_arg) */
extern volatile uint8 v_E57E;                    /* 0110C6: 0xE57E */
extern uint8  v_E592, v_E593, v_E594, v_E595;
extern volatile uint8 v_E596[];                  /* 0110C6: 0xE596 */
extern uint8  v_E59E;                    /* 0110C6: 0xE59E */

extern uint8  v_E516;                    /* 0110C6: 0xE516 */
extern uint8  v_E53D;                    /* 0110C6: 0xE53D */
extern uint8  v_C17D;                    /* 0110C6: 0xC17D */
extern uint8  v_C442;                    /* 0110C6: 0xC442 */
extern uint16 w_CF08;                    /* 0110C6: 0xCF08 */
extern uint16 w_E33C, w_E33E, w_E340, w_E350;
extern uint16 w_E426, w_E428, w_E42A, w_E43A;
extern uint8  v_E3F2, v_E403, v_E4DC, v_E4ED;
extern uint16 w_FA22, w_FA26, w_FA4A, w_FAB6;

extern uint16 w_C22C, w_C22E, w_C234, w_C236, w_C238, w_C23A, w_C23C, w_C23E, w_C240;
extern uint8  v_C242, v_C243, v_C244;

extern uint8  v_C62F;                    /* 0110C6: 0xC62F */
extern uint8  v_C401;                    /* 0110C6: 0xC401 */
extern uint8  v_C403;                    /* 0110C6: 0xC403 */
extern uint16 w_CEAC[];                  /* 0110C6: 0xCEAC */
extern uint8  v_CD18[];                  /* 0110C6: 0xCD18 */
extern struct fmon_st12 v_C63C[];        /* 0110C6: 0xC63C */
extern struct obd_m05_stat s_C406;       /* 0110C6: 0xC406 */
extern struct obd_m05_stat s_C414;       /* 0110C6: 0xC414 */

extern const uint8  c_4824E;             /* 0110C6: 0x4824E */
extern const uint8  c_48417;             /* 0110C6: 0x48417 */
extern const uint8  c_48418;             /* 0110C6: 0x48418 */
extern const uint8  c_48CE8[];           /* 0110C6: 0x48CE8 */
extern const uint16 c_495DE[];           /* 0110C6: 0x495DE */
extern const uint8  c_4DE43[];           /* 0110C6: 0x4DE43 */
extern const uint8  c_4E703[];           /* 0110C6: 0x4E703 */
extern const uint8  c_52199[];           /* 0110C6: 0x52199 */
extern const uint16 *const c_5219A[];    /* 0110C6: 0x5219A */

extern void  f_60882(const uint8 *ax, uint8 v);
extern void  f_60916(const uint16 *ax, uint16 v);
extern uint8 f_609A4(const uint8 *tbl);

extern void f_3C724(void);
extern void f_72560(void);
extern void f_72640(uint8 a);
extern void f_72D58(void);
extern void f_72DAA(void);
extern void f_72F9E(void);
extern void f_72FEA(uint16 a, uint16 b, uint16 c, uint16 d);
extern void f_73060(uint16 a);
extern void f_7308C(uint8 a);
extern void f_730B0(uint16 a);
extern void f_730CE(uint16 a);
extern void f_730E6(uint8 a);
extern void f_730F4(uint8 a);
extern void f_7311A(uint16 a);
extern void f_73144(uint16 a);
extern void f_7315E(void);
extern void f_73178(void);
extern void f_73198(uint8 a, uint16 b);
extern void f_731CE(void);
extern void f_731DE(void);
extern void f_731F6(void);
extern void f_73222(void);
extern void f_7323A(void);
extern void f_7373A(void);
extern void f_73788(void);
extern void f_737CE(void);
extern void f_73812(uint8 a, uint16 b, uint16 c);
extern void f_73840(uint16 a, uint16 b, uint16 c);
extern void f_7388A(uint16 a, uint16 b, uint16 c);
extern void f_738CE(void);
extern void f_738F0(void);
extern void f_7390E(void);
extern void f_7392A(void);
extern void f_739BA(void);
extern void f_73B9E(void);
extern void f_73CB4(void);
extern void f_73D48(void);
extern void f_73E44(void);
extern void f_73E66(void);
extern void f_73E74(void);
extern void f_741F2(void);
extern void f_74200(void);

/* OBD-II service and PID dispatcher (0110C6: 0x72664). */
#if SW_GEN >= 0x0110AB
void obd_service_dispatch(void) /* 0110C6: 0x72664 */
{
    struct obd_m05_stat *m05;
    uint8 n;

    switch (v_C3FB) {
    case 1:
        switch (v_E588) {
        case 0x00:
            f_72D58();
            break;
        case 0x01:
            f_72DAA();
            break;
        case 0x03:
            f_72FEA(w_E33C, w_E426, w_E33E, w_E428);
            break;
        case 0x04:
            f_73060(w_FA26);
            break;
        case 0x05:
            f_60916(c_495DE, w_CF08);
            f_7308C(f_609A4(c_4E703));
            break;
        case 0x06:
            f_730B0(w_E340);
            break;
        case 0x07:
            f_730B0(w_E350);
            break;
        case 0x08:
            if (v_E516 == 2)
                f_730B0(w_E42A);
            else
                v_E57E = 2;
            break;
        case 0x09:
            if (v_E516 == 2)
                f_730B0(w_E43A);
            else
                v_E57E = 2;
            break;
        case 0x0C:
            f_730CE(w_FA22);
            break;
        case 0x0D:
            f_730E6(v_C442);
            break;
        case 0x0E:
            f_730F4((uint8)~v_E53D);
            break;
        case 0x0F:
            f_60882(c_48CE8, v_C17D);
            f_7308C(f_609A4(c_4DE43));
            break;
        case 0x10:
            f_7311A(w_FA4A);
            break;
        case 0x11:
            f_73144(w_FAB6);
            break;
        case 0x12:
            f_7315E();
            break;
        case 0x13:
            f_73178();
            break;
        case 0x14:
            f_73198(v_E3F2, w_E340);
            break;
        case 0x15:
            f_73198(v_E403, 0xFFFF);
            break;
        case 0x1C:
            f_731CE();
            break;
        case 0x18:
            if (v_E516 == 2)
                f_73198(v_E4DC, w_E42A);
            else
                v_E57E = 2;
            break;
        case 0x19:
            if (v_E516 == 2)
                f_73198(v_E4ED, 0xFFFF);
            else
                v_E57E = 2;
            break;
        case 0x20:
            f_731F6();
            break;
#if SW_GEN >= 0x0110C6
        case 0x21:
            if (c_4824E == 1)
                f_731DE();
            else
                v_E57E = 2;
            break;
#endif
        case 0x40:
            f_73222();
            break;
        default:
            v_E57E = 2;
            break;
        }
        v_E595 = 0x41;
        v_E596[0] = v_E588;
        break;

    case 2:
        if (v_E588 == 0) {
            f_7323A();
        } else if (v_E589 == 0) {
            switch (v_E588) {
            case 0x02:
                f_72F9E();
                break;
            case 0x03:
                f_72FEA(w_C234, w_C236, w_C23C, w_C23E);
                break;
            case 0x04:
                f_73060((uint16)v_C242 << 8);
                break;
            case 0x05:
                f_7308C(v_C244);
                break;
            case 0x06:
                f_730B0(w_C22C);
                break;
            case 0x07:
                f_730B0(w_C238);
                break;
            case 0x08:
                if (v_E516 == 2)
                    f_730B0(w_C22E);
                else
                    v_E57E = 2;
                break;
            case 0x09:
                if (v_E516 == 2)
                    f_730B0(w_C23A);
                else
                    v_E57E = 2;
                break;
            case 0x0C:
                f_730CE(w_C240);
                break;
            case 0x0D:
                f_730E6(v_C243);
                break;
            default:
                v_E57E = 2;
                break;
            }
        } else {
            v_E57E = 2;
        }
        v_E595 = 0x42;
        v_E596[0] = v_E588;
        f_72640(v_E589);
        break;

    case 3:
    case 7:
        if (v_E57E == 0) {
            v_C401 = v_C62F;
            f_72560();
            v_C403 = 0;
        }
        n = 0;
        while (n < 6 && v_C403 < 3) {
            if (w_CEAC[v_C403] != 0) {
                v_E596[n++] = (uint8)(w_CEAC[v_C403] >> 8);
                v_E596[n++] = (uint8)w_CEAC[v_C403];
            }
            v_C403++;
        }
        while (n < 6) {
            if (v_C401 == 0) {
                v_E596[n++] = 0;
                v_E596[n++] = 0;
            } else {
                v_C401--;
                if ((v_C3FB == 3
                     && (uint8)(v_C63C[v_CD18[v_C401]].st & 4)
                     && (uint8)(c_52199[v_CD18[v_C401] * 16] & 0x10))
#if SW_GEN >= 0x0110C6
                    || (v_C3FB == 7
                        && (uint8)(v_C63C[v_CD18[v_C401]].st & 3)
                        && !(uint8)(v_C63C[v_CD18[v_C401]].st & 4)
                        && (uint8)(c_52199[v_CD18[v_C401] * 16] & 0x6E))) {
                    v_E596[n++] = (uint8)((*c_5219A[v_CD18[v_C401] * 8] & 0x7FFF) >> 8);
#else
                    || (v_C3FB == 7
                        && (uint8)(v_C63C[v_CD18[v_C401]].st & 0x10)
                        && (uint8)(c_52199[v_CD18[v_C401] * 16] & 0x6E))) {
                    v_E596[n++] = (uint8)((*c_5219A[v_CD18[v_C401] * 8]) >> 8);
#endif
                    v_E596[n++] = (uint8)(*c_5219A[v_CD18[v_C401] * 8]);
                }
            }
        }
#if SW_GEN >= 0x0110C6
        if (v_C401 == 0) {
            if (v_E57E == 1
                && v_E596[0] == 0 && v_E596[1] == 0
                && v_E596[2] == 0 && v_E596[3] == 0
                && v_E596[4] == 0 && v_E596[5] == 0) {
                v_E57E = 2;
            } else {
                v_E57E = 0;
            }
        } else {
            v_E57E = 1;
        }
#else
        if (v_E57E == 1 && v_E596[0] == 0 && v_E596[1] == 0) {
            v_E57E = 2;
        } else if (v_C401 == 0) {
            v_E57E = 0;
        } else {
            v_E57E = 1;
        }
#endif
        v_E59E = 11;
        v_E595 = v_C3FB | 0x40;
        break;

    case 4:
        f_3C724();
#if SW_GEN >= 0x0110C6
        v_E59E = 5;
        v_E595 = 0x44;
#else
        v_E595 = 0x44;
        v_E59E = 5;
#endif
        break;

    case 5:
#if SW_GEN < 0x0110C6
        v_E595 = 0x45;
        v_E596[0] = v_E588;
        v_E596[1] = v_E589;
#endif
        switch (v_E588) {
        case 0x00:
            f_7373A();
            break;
        case 0x20:
            f_73788();
            break;
        case 0x40:
            f_737CE();
            break;
        default:
            if (v_E589 == 1 || (v_E589 == 0x10 && v_E516 == 2)) {
                if (v_E589 == 1)
                    m05 = &s_C406;
                else
                    m05 = &s_C414;
                switch (v_E588) {
                case 1:
                    f_73812(c_48418, 0, 0);
                    break;
                case 2:
                    f_73812(c_48417, 0, 0);
                    break;
                case 3:
                    f_73812(m05->f0D, 0, 0);
                    break;
                case 4:
                    f_73812(m05->f0C, 0, 0);
                    break;
                case 5:
                    f_73840(m05->f06, 0, m05->f0A);
                    break;
                case 6:
                    f_73840(m05->f04, 0, m05->f08);
                    break;
                case 9:
                    f_7388A(m05->f00, 0, m05->f02);
                    break;
                default:
                    v_E57E = 2;
                    break;
                }
            } else {
                v_E57E = 2;
            }
            break;
        }
#if SW_GEN >= 0x0110C6
        v_E595 = 0x45;
        v_E596[0] = v_E588;
        v_E596[1] = v_E589;
#endif
        break;

    case 6:
        switch (v_E588) {
        case 0x00:
            f_738CE();
            break;
        case 0x20:
            f_738F0();
            break;
        case 0x40:
            f_7390E();
            break;
        case 0x01:
            f_7392A();
            break;
        case 0x02:
            f_739BA();
            break;
        case 0x06:
            f_73B9E();
            break;
        case 0x03:
            f_73CB4();
            break;
        case 0x05:
            f_73D48();
            break;
        default:
            v_E57E = 2;
            break;
        }
#if SW_GEN < 0x0110C6
        v_E59E = 11;
#endif
        v_E595 = 0x46;
        v_E596[0] = v_E588;
        break;

#if SW_GEN >= 0x0110C6
    case 9:
        switch (v_E588) {
        case 0x00:
            f_73E44();
            break;
        case 0x03:
            f_73E66();
            break;
        case 0x04:
            f_73E74();
            break;
        case 0x05:
            f_741F2();
            break;
        case 0x06:
            f_74200();
            break;
        default:
            v_E57E = 2;
            break;
        }
        v_E595 = 0x49;
        v_E596[0] = v_E588;
        break;
#endif

    default:
        v_E57E = 2;
        break;
    }

    v_E592 = 0x48;
    v_E593 = 0x6B;
    v_E594 = 0x12;
}

#else /* SW_GEN < 0x0110AB */

struct fmon_st12_25 {
    uint8 f00;
    uint8 pad[9];
    uint8 st;
    uint8 f0B;
};

extern uint8  v25_CABD;
extern volatile uint8 v25_E3B0;
extern volatile uint8 v25_E3B1;
extern volatile uint8 v25_E3A8;
extern uint8  v25_E3BA, v25_E3BB, v25_E3BC, v25_E3BD;
extern volatile uint8 v25_E3BE[];
extern uint8  v25_E3C6;

extern uint8  v25_C3D0;
extern uint8  v25_E373;
extern uint8  v25_F9C9;
extern uint8  v25_E047;
extern uint16 w25_F90A;
extern uint16 w25_E1AE, w25_E1B0, w25_E1B2, w25_E1C2;
extern uint16 w25_E280, w25_E282, w25_E284, w25_E294;
extern uint8  v25_E259, v25_E26A, v25_E32B, v25_E33C;
extern uint16 w25_C184, w25_F974, w25_C180, w25_C1A8;

extern uint16 w25_D4E4, w25_D4E6, w25_D4E8, w25_D4EE, w25_D4F0, w25_D4F2, w25_D4F4, w25_D4F6, w25_D4F8;
extern uint8  v25_D4FA, v25_D4FB, v25_D4FC;

extern uint8  v25_CA24;
extern uint8  v25_CAC2;
extern uint8  v25_CAC4;
extern uint16 w25_C9E0[];
extern uint8  v25_D384[];
extern struct fmon_st12_25 s25_CD2E[];
extern struct obd_m05_stat s25_CAC6;
extern struct obd_m05_stat s25_CAD4;

extern const uint8  c25_483CB;
extern const uint8  c25_483CC;
extern const uint8  c25_48B0E[];
extern const uint16 c25_49394[];
extern const uint8  c25_4DB48[];
extern const uint8  c25_4E0D8[];
extern const uint8  c25_52155[];
extern const uint16 c25_52156[];
extern const uint16 c25_52158[];
extern const uint16 c25_5215A[];

extern void f25_362A4(void);
extern void f25_3BD36(void);
extern void f25_3BFAE(void);
extern void f25_3BFBC(void);
extern void f25_3C240(void);
extern void f25_3C69A(void);
extern void f_73402(void);

void obd_service_dispatch(void) /* 0110C6: 0x72664 */
{
    struct obd_m05_stat *m05;
    uint8 n;

    switch (v25_CABD) {
    case 1:
        switch (v25_E3B0) {
        case 0x00:
            f_72D58();
            break;
        case 0x01:
            f_72DAA();
            break;
        case 0x03:
            f_72FEA(w25_E1AE, w25_E280, w25_E1B0, w25_E282);
            break;
        case 0x04:
            f_73060(w25_F974);
            break;
        case 0x05:
            f_60916(c25_49394, w25_F90A);
            f_7308C(f_609A4(c25_4E0D8));
            break;
        case 0x06:
            f_730B0(w25_E1B2);
            break;
        case 0x07:
            f_730B0(w25_E1C2);
            break;
        case 0x08:
            if (v25_C3D0 == 2)
                f_730B0(w25_E284);
            else
                v25_E3A8 = 2;
            break;
        case 0x09:
            if (v25_C3D0 == 2)
                f_730B0(w25_E294);
            else
                v25_E3A8 = 2;
            break;
        case 0x0C:
            f_730CE(w25_C184);
            break;
        case 0x0D:
            f_730E6(v25_E047);
            break;
        case 0x0E:
            f_730F4((uint8)~v25_E373);
            break;
        case 0x0F:
            f_60882(c25_48B0E, v25_F9C9);
            f_7308C(f_609A4(c25_4DB48));
            break;
        case 0x10:
            f_7311A(w25_C180);
            break;
        case 0x11:
            f_73144(w25_C1A8);
            break;
        case 0x12:
            f_7315E();
            break;
        case 0x13:
            f_73178();
            break;
        case 0x14:
            f_73198(v25_E259, w25_E1B2);
            break;
        case 0x15:
            f_73198(v25_E26A, 0xFFFF);
            break;
        case 0x1C:
            f25_3BFAE();
            break;
        case 0x18:
            if (v25_C3D0 == 2)
                f_73198(v25_E32B, w25_E284);
            else
                v25_E3A8 = 2;
            break;
        case 0x19:
            if (v25_C3D0 == 2)
                f_73198(v25_E33C, 0xFFFF);
            else
                v25_E3A8 = 2;
            break;
        case 0x20:
            f25_3BFBC();
            break;
        case 0x40:
            f_73222();
            break;
        default:
            v25_E3A8 = 2;
            break;
        }
        v25_E3BD = 0x41;
        v25_E3BE[0] = v25_E3B0;
        break;

    case 2:
        if (v25_E3B0 == 0) {
            f_7323A();
        } else if (v25_E3B1 == 0) {
            switch (v25_E3B0) {
            case 0x02:
                f25_3BD36();
                break;
            case 0x03:
                f_72FEA(w25_D4EE, w25_D4F0, w25_D4F6, w25_D4F8);
                break;
            case 0x04:
                f_73060((uint16)v25_D4FA << 8);
                break;
            case 0x05:
                f_7308C(v25_D4FC);
                break;
            case 0x06:
                f_730B0(w25_D4E6);
                break;
            case 0x07:
                f_730B0(w25_D4F2);
                break;
            case 0x08:
                if (v25_C3D0 == 2)
                    f_730B0(w25_D4E8);
                else
                    v25_E3A8 = 2;
                break;
            case 0x09:
                if (v25_C3D0 == 2)
                    f_730B0(w25_D4F4);
                else
                    v25_E3A8 = 2;
                break;
            case 0x0C:
                f_730CE(w25_D4E4);
                break;
            case 0x0D:
                f_730E6(v25_D4FB);
                break;
            default:
                v25_E3A8 = 2;
                break;
            }
        } else {
            v25_E3A8 = 2;
        }
        v25_E3BD = 0x42;
        v25_E3BE[0] = v25_E3B0;
        f_72640(v25_E3B1);
        break;

    case 3:
    case 7:
        if (v25_E3A8 == 0) {
            v25_CAC2 = v25_CA24;
            f_72560();
            v25_CAC4 = 0;
        }
        n = 0;
        while (n < 6 && v25_CAC4 < 3) {
            if (w25_C9E0[v25_CAC4] != 0) {
                v25_E3BE[n++] = (uint8)(w25_C9E0[v25_CAC4] >> 8);
                v25_E3BE[n++] = (uint8)w25_C9E0[v25_CAC4];
            }
            v25_CAC4++;
        }
        while (n < 6) {
            if (v25_CAC2 == 0) {
                v25_E3BE[n++] = 0;
                v25_E3BE[n++] = 0;
            } else {
                v25_CAC2--;
                if ((v25_CABD == 3
                     && (uint8)(s25_CD2E[v25_D384[v25_CAC2]].st & 4)
                     && (uint8)(c25_52155[v25_D384[v25_CAC2] * 16] & 0x10))
                    || (v25_CABD == 7
                        && (uint8)(s25_CD2E[v25_D384[v25_CAC2]].st & 0x10)
                        && (uint8)(c25_52155[v25_D384[v25_CAC2] * 16] & 0x6E))) {
                    if (s25_CD2E[v25_D384[v25_CAC2]].f00 & 1) {
                        v25_E3BE[n++] = (uint8)(c25_52156[v25_D384[v25_CAC2] * 8] >> 8);
                        v25_E3BE[n++] = (uint8)(c25_52156[v25_D384[v25_CAC2] * 8]);
                    } else if (s25_CD2E[v25_D384[v25_CAC2]].f00 & 2) {
                        v25_E3BE[n++] = (uint8)(c25_52158[v25_D384[v25_CAC2] * 8] >> 8);
                        v25_E3BE[n++] = (uint8)(c25_52158[v25_D384[v25_CAC2] * 8]);
                    } else {
                        v25_E3BE[n++] = (uint8)(c25_5215A[v25_D384[v25_CAC2] * 8] >> 8);
                        v25_E3BE[n++] = (uint8)(c25_5215A[v25_D384[v25_CAC2] * 8]);
                    }
                }
            }
        }
        if (v25_E3A8 == 1 && v25_E3BE[0] == 0 && v25_E3BE[1] == 0) {
            v25_E3A8 = 2;
        } else if (v25_CAC2 == 0) {
            v25_E3A8 = 0;
        } else {
            v25_E3A8 = 1;
        }
        v25_E3C6 = 11;
        v25_E3BD = v25_CABD | 0x40;
        break;

    case 4:
        f25_362A4();
        f_73402();
        v25_E3BD = 0x44;
        v25_E3C6 = 5;
        break;

    case 5:
        v25_E3BD = 0x45;
        v25_E3BE[0] = v25_E3B0;
        v25_E3BE[1] = v25_E3B1;
        switch (v25_E3B0) {
        case 0x00:
            f_7373A();
            break;
        case 0x20:
            f_73788();
            break;
        case 0x40:
            f_737CE();
            break;
        default:
            if (v25_E3B1 == 1 || (v25_E3B1 == 0x10 && v25_C3D0 == 2)) {
                if (v25_E3B1 == 1)
                    m05 = &s25_CAC6;
                else
                    m05 = &s25_CAD4;
                switch (v25_E3B0) {
                case 1:
                    f_73812(c25_483CC, 0, 0);
                    break;
                case 2:
                    f_73812(c25_483CB, 0, 0);
                    break;
                case 3:
                    f_73812(m05->f0D, 0, 0);
                    break;
                case 4:
                    f_73812(m05->f0C, 0, 0);
                    break;
                case 5:
                    f_73840(m05->f06, 0, m05->f0A);
                    break;
                case 6:
                    f_73840(m05->f04, 0, m05->f08);
                    break;
                case 9:
                    f_7388A(m05->f00, 0, m05->f02);
                    break;
                default:
                    v25_E3A8 = 2;
                    break;
                }
            } else {
                v25_E3A8 = 2;
            }
            break;
        }
        break;

    case 6:
        switch (v25_E3B0) {
        case 0x00:
            f_738CE();
            break;
        case 0x20:
            f_738F0();
            break;
        case 0x40:
            f_7390E();
            break;
        case 0x01:
            f25_3C240();
            break;
        case 0x02:
            f_739BA();
            break;
        case 0x03:
            f25_3C69A();
            break;
        default:
            v25_E3A8 = 2;
            break;
        }
        v25_E3C6 = 11;
        v25_E3BD = 0x46;
        v25_E3BE[0] = v25_E3B0;
        break;

    default:
        v25_E3A8 = 2;
        break;
    }

    v25_E3BA = 0x48;
    v25_E3BB = 0x6B;
    v25_E3BC = 0x12;
}
#endif
