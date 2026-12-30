/* ds2_diag.c - MS42 DS2 diagnostic services in the program area. */
#include "ms42.h"
#include "globals.h"
#include "ds2.h"
#include "fltrep.h"
#include "boot/boot.h"

extern bit b_FD20_2;
extern bit b_FD20_3;
extern bit b_FD20_4;
extern void f_1D252(void);              /* 0110C6: 0x1D252, DS2 busy reply */

/* Every checked area has a result. */
#define CRC_ALL_CHECKED (b_FD20_4 && b_FD20_2 && b_FD20_3)

/* Report boot/program/calibration checksum status in a DS2 reply. */
void ds2_crc_status(void) /* 0110C6: 0x20000 */
{
    if (CRC_ALL_CHECKED) {
        DS2_REPLY.len = DS2_LEN(1);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = 0;
        if ((flash_status & FLASH_ST_BOOT_OK) == 0)
            DS2_REPLY.data[0] |= 1;
        if ((flash_status & FLASH_ST_PROG_OK) == 0)
            DS2_REPLY.data[0] |= 2;
        if ((flash_status & FLASH_ST_CAL_OK) == 0)
            DS2_REPLY.data[0] |= 4;
    } else
        f_1D252();
}

extern uint8 v_F914;                    /* 0110C6: 0xF914 */
extern uint16 w_F90C;                   /* 0110C6: 0xF90C */
extern bit b_FD1E_6;
extern void f_1D216(void);              /* 0110C6: 0x1D216, DS2 rejected reply */
extern void f_1D226(void);              /* 0110C6: 0x1D226, DS2 parameter error reply */

/* Report the state of the check gated by b_FD1E_6. */
void ds2_cmd_check_fd1e_6(void) /* 0110C6: 0x22CAC */
{
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.len = DS2_LEN(1);
    if (!b_FD1E_6)
        f_1D216();
    else {
#if SW_GEN < 0x0110AB
        b_FD1E_6 = 0;
#endif
        if (w_F90C == 0xAA55)
            DS2_REPLY.data[0] = 3;
        else
            switch (v_F914) {
        case 0:
            DS2_REPLY.data[0] = 0;
            break;
        case 1:
            DS2_REPLY.status = DS2_BUSY;
            DS2_REPLY.data[0] = 0;
            break;
        case 2:
#if SW_GEN >= 0x0110AB
            b_FD1E_6 = 0;
#endif
            DS2_REPLY.data[0] = 2;
            break;
        case 3:
#if SW_GEN >= 0x0110AB
            b_FD1E_6 = 0;
#endif
            DS2_REPLY.data[0] = 1;
            break;
        default:
            f_1D226();
            }
    }
}

extern void (*fl_03BC8)(void);
extern const uint8 fl_5006C[];          /* 0110C6: 0x5006C */

/* Copy identification bytes into the DS2 reply. */
void ds2_ident_reply(void) /* 0110C6: 0x1C974 */
{
    uint8 i;
    fl_03BC8();
    for (i = 0; i < 7; i++)
        DS2_REPLY.data[i] = fl_5006C[i];
    DS2_REPLY.data[7] = fl_5006C[0x2A];
    DS2_REPLY.data[8] = fl_5006C[0x2B];
    DS2_REPLY.data[11] = fl_5006C[0x2C];
    DS2_REPLY.data[12] = fl_5006C[0x2D];
    DS2_REPLY.data[13] = fl_5006C[0x2E];
    DS2_REPLY.data[14] = fl_5006C[0x2F];
    DS2_REPLY.data[29] = fl_5006C[0x30];
    DS2_REPLY.data[30] = fl_5006C[0x31];
    DS2_REPLY.data[31] = fl_5006C[0x32];
    DS2_REPLY.data[32] = fl_5006C[0x33];
}

extern uint8 v_F7A1, v_E193, v_E194;
extern uint16 w_E206, w_E518, w_E34A, w_E3C8, w_E3CA;
extern bit b_FD42_3;

/* DS2 lambda adaptation control (counterpart of MS43 ds2_cmd_lam_adapt_ctrl). */
void f_1CCD6(void) /* 0110C6: 0x1CCD6 */
{
    switch (v_F7A1) {
    case 1:
        if (!b_FD42_3) {
            w_E518 = w_E206;
            w_E3C8 = w_E34A;
            w_E3CA = 0x8000;
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = 3;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
            DS2_REPLY.data[3] = 0;
            DS2_REPLY.data[4] = 1;
            DS2_REPLY.data[5] = 1;
        } else
            f_1D226();
        break;
    case 2:
        v_E194 = v_E193;
        DS2_REPLY.len = DS2_LEN(6);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = 3;
        DS2_REPLY.data[1] = 0;
        DS2_REPLY.data[2] = 0;
        DS2_REPLY.data[3] = 0;
        DS2_REPLY.data[4] = 1;
        DS2_REPLY.data[5] = 1;
        break;
    default:
        f_1D226();
    }
}

/* DS2 fault memory reply (counterpart of MS43 ds2_read_fault_memory). */
extern uint8 v_F7A0, v_F7A1, v_C62F, v_C630;
extern uint8 v_CD17, v_CD16, v_CF05, v_CF04;
extern uint8 v_CD18[], v_CDAB[];
extern uint8 v_C633[];
extern const uint8 c_52198[];            /* 0110C6: 0x52198 */

void f_1C71C(void) /* 0110C6: 0x1C71C */
{
    uint8 out, pos, *p, j, cnt, rec_len;

    if (v_F7A0 == 4 || v_F7A0 == 0x24)
        cnt = v_C62F;
    else
        cnt = v_C630;
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = cnt;
    if (v_F7A1 == 0) {
        DS2_REPLY.len = DS2_LEN(5);
        DS2_REPLY.data[1] = v_CD17;
        DS2_REPLY.data[2] = v_CD16;
        DS2_REPLY.data[3] = v_CF05;
        DS2_REPLY.data[4] = v_CF04;
        return;
    }
    if (cnt < v_F7A1) {
        DS2_REPLY.len = DS2_LEN(2);
        DS2_REPLY.data[1] = 0;
        return;
    }
    pos = v_F7A1 - 1;
    out = 1;
    if (v_F7A0 == 0x24)
        rec_len = 12;
    else
        rec_len = 10;
    while (pos < cnt && out < (0x7B - (sint16)rec_len)) {
        if (v_F7A0 == 4 || v_F7A0 == 0x24) {
            p = (uint8 *)(v_C632 + v_CD18[pos]);
            DS2_REPLY.data[out++] = c_52198[v_CD18[pos++] * 16];
        } else {
            p = (uint8 *)(v_C632 + v_CDAB[pos]);
            DS2_REPLY.data[out++] = c_52198[v_CDAB[pos++] * 16];
        }
        for (j = 0; j < rec_len - 1; j++) {
            if (j == ((uint8 *)v_C633 - (uint8 *)v_C632)) {
                if (v_F7A0 == 0x14)
                    DS2_REPLY.data[out++] = *p;
                p++;
            }
            DS2_REPLY.data[out] = *p;
            out++;
            p++;
        }
    }
    DS2_REPLY.len = 4 + out;
}

/* Top-level diagnostic command dispatch. Counterpart of MS43 ds2_cmd_dispatch. */
extern uint8 v_F89E;                    /* 0110C6: 0xF89E */
extern void f_20054(void);              /* 0110C6: 0x20054 */
extern void f_1C890(void);              /* 0110C6: 0x1C890 */
extern void f_20966(void);              /* 0110C6: 0x20966 */
extern void f_20A50(void);              /* 0110C6: 0x20A50 */
extern void f_1C974(void);              /* 0110C6: 0x1C974 */
extern void f_1CB5A(void);              /* 0110C6: 0x1CB5A */
extern void f_20DB6(void);              /* 0110C6: 0x20DB6 */
extern void f_214BC(void);              /* 0110C6: 0x214BC */
extern void f_2243C(void);              /* 0110C6: 0x2243C */
extern void f_1CBBE(void);              /* 0110C6: 0x1CBBE */
extern void f_1CC0C(void);              /* 0110C6: 0x1CC0C */
extern void f_1CCD6(void);              /* 0110C6: 0x1CCD6 */
extern void f_1CD70(void);              /* 0110C6: 0x1CD70 */
extern void f_1D262(void);              /* 0110C6: 0x1D262 */
extern void f_1D270(void);              /* 0110C6: 0x1D270 */
extern void f_20000(void);              /* 0110C6: 0x20000 */
extern void f_1C9EE(void);              /* 0110C6: 0x1C9EE */
extern void f_1CB12(void);              /* 0110C6: 0x1CB12 */
extern void f_22ACE(void);              /* 0110C6: 0x22ACE */
extern void f_22CAC(void);              /* 0110C6: 0x22CAC */
extern void f_1D0A6(void);              /* 0110C6: 0x1D0A6 */
extern void f_1D0C2(void);              /* 0110C6: 0x1D0C2 */
extern void f_1D0EA(void);              /* 0110C6: 0x1D0EA */

void f_1C57C(void) /* 0110C6: 0x1C57C */
{
    switch (v_F89E) {
    case 0x0B: f_20054(); break;
    case 0x04:
    case 0x14: f_1C71C(); break;
    case 0x05: f_1C890(); break;
    case 0x06: f_20966(); break;
    case 0x07: f_20A50(); break;
    case 0x00: f_1C974(); break;
    case 0x0D: f_1CB5A(); break;
    case 0x2B: f_20DB6(); break;
    case 0x22: f_214BC(); break;
    case 0x23: f_2243C(); break;
    case 0x40: f_1CBBE(); break;
    case 0x41: f_1CC0C(); break;
    case 0x42: f_1CCD6(); break;
    case 0x43: f_1CD70(); break;
    case 0x9E: f_1D262(); break;
    case 0x9F: f_1D270(); break;
    case 0x0A: f_20000(); break;
    case 0x53: f_1C9EE(); break;
    case 0x90: f_1CB12(); break;
    case 0x6C: f_22ACE(); break;
    case 0x6D: f_22CAC(); break;
    case 0x91: f_1D0A6(); break;
    case 0x0E: f_1D0C2(); break;
    case 0x0F: f_1D0EA(); break;
    default:
        if (v_F89E == 0x24) { f_1C71C(); break; }
        f_1D236();
        break;
    }
}

/* DS2 immobilizer/start request service (counterpart of MS43 ds2_cmd_read_e2d0_status). */
extern uint8 v_F7A1;                    /* 0110C6: 0xF7A1 */
extern uint8 v_F916;                    /* 0110C6: 0xF916 */
extern uint16 w_F90E;                   /* 0110C6: 0xF90E */
extern uint16 w_F9CE;                   /* 0110C6: 0xF9CE */
extern uint8 v_C9FF, v_CA0B;
extern uint8 v_CA08, v_CA14;
extern uint16 w_CFEC;                   /* 0110C6: 0xCFEC */
extern const uint8 c_483A6;             /* 0110C6: 0x483A6 */
extern const uint8 c_481A3, c_481E8, c_481A5, c_481EA;
extern const uint8 fl_526A8[], fl_526B8[];
extern struct fmon v_C9FE, v_CA0A;
extern bit b_FD26_0, b_FD82_6;
extern uint8 fmon_fault_type;
extern bit b_FD3C_0, b_FD1E_1, b_FD32_13, b_FD32_14, b_FD1C_15, b_FD1E_7;
extern bit b_FD8E_1, b_FD8E_2;
extern void f_75B9C(void);              /* 0110C6: 0x75B9C */
extern void f_75B7A(void);              /* 0110C6: 0x75B7A */
extern void fmon_report_notype(struct fmon *o, const uint8 *t, uint8 c, uint8 d); /* 0110C6: 0x2490E */

#if SW_GEN >= 0x0110AB && SW_GEN < 0x0110C6
#define DS2_FLT_BIT_A 0
#define DS2_FLT_BIT_B 1
#else
#define DS2_FLT_BIT_A 1
#define DS2_FLT_BIT_B 2
#endif

#define DS2_START_SEQ \
    DS2_REPLY.data[0] = 0; \
    b_FD1E_1 = 1; \
    v_F914 = 1; \
    v_F916 = 2; \
    w_F90E = 0; \
    f_75B9C(); \
    b_FD32_13 = 0; \
    b_FD32_14 = 0; \
    w_F9CE = c_483A6; \
    b_FD1C_15 = 1; \
    v_C9FF = 1; \
    if (b_FD26_0) { \
        fmon_report_tstinit(&v_C9FE, fl_526A8, c_481A3, c_481E8); \
        b_FD8E_1 = b_FD82_6; \
        if (v_CA08 & FMON_ST_TESTED) \
            w_CFEC &= ~(uint16)(1 << DS2_FLT_BIT_A); \
    } else \
        fmon_fault_type = 0; \
    v_CA0B = 1; \
    if (b_FD26_0) { \
        fmon_report_notype(&v_CA0A, fl_526B8, c_481A5, c_481EA); \
        b_FD8E_2 = b_FD82_6; \
        if (v_CA14 & FMON_ST_TESTED) \
            w_CFEC &= ~(uint16)(1 << DS2_FLT_BIT_B); \
    } else \
        fmon_fault_type = 0; \
    f_75B7A();

void f_22ACE(void) /* 0110C6: 0x22ACE */
{
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.len = DS2_LEN(1);
    switch (w_F90C) {
    case 0x55AA:
        if (v_F7A1 == 0)
            DS2_REPLY.data[0] = 1;
        else if (v_F7A1 == 1) {
            if (b_FD3C_0) {
                DS2_START_SEQ
                if (!b_FD1E_7) {
                    b_FD1E_7 = 1;
                    b_FD1E_6 = 1;
                }
            } else
                f_1D216();
        } else
            f_1D226();
        break;
    case 0xFFFF:
        if (v_F7A1 == 0) {
            if (b_FD3C_0) {
                DS2_START_SEQ
                if (!b_FD1E_7) {
                    b_FD1E_7 = 1;
                    b_FD1E_6 = 1;
                }
            } else
                f_1D216();
        } else if (v_F7A1 == 1)
            DS2_REPLY.data[0] = 2;
        else
            f_1D226();
        break;
    case 0xAA55:
        DS2_REPLY.data[0] = 3;
        break;
    default:
        f_1D226();
    }
}


extern void (*fl_03BCC)(void);
extern void (*fl_03BD8)(void);
extern void f_1D252(void);
extern uint8 v_F736, v_F737;
extern uint16 w_F76C, w_F76E, w_F9E6;
extern bit b_FD00_0, b_FD00_1, b_FD00_3;
extern void f_1CB8C(uint32 p, uint16 n);

void f_1CB12(void) /* 0110C6: 0x1CB12 */
{
    if (v_F736 == 4) {
        if (b_FD00_1 && w_F76C >= 25) {
            fl_03BD8();
            if (v_F737 == 1)
                w_F9E6 = 10;
        } else {
            b_FD00_3 = 0;
            b_FD00_0 = 1;
            w_F76E = 5;
        }
    } else {
        f_1D252();
    }
}

void f_1CB5A(void) /* 0110C6: 0x1CB5A */
{
    fl_03BCC();
    f_1CB8C((uint32)(huge_uint8 *)0x050048, 57);
    f_1CB8C((uint32)(huge_uint8 *)0x048010, 45);
}

extern uint32 scratch_u32;              /* 0110C6: 0xF968 */
extern uint8 i_F81E[];                  /* 0110C6: 0xF81E */

/* Store a 24-bit address big-endian into the DS2 reply data at offset n
 * (counterpart of MS43 ds2_put_addr24). */
void f_1CB8C(uint32 p, uint16 n) /* 0110C6: 0x1CB8C */
{
    scratch_u32 = p;
    DS2_REPLY.data[(uint8)n] = ((uint8 *)&scratch_u32)[2];
    DS2_REPLY.data[(uint8)n + 1] = ((uint8 *)&scratch_u32)[1];
    DS2_REPLY.data[(uint8)n + 2] = ((uint8 *)&scratch_u32)[0];
}

/* XOR checksum over the reply bytes before the checksum, stored after them
 * (counterpart of MS43 xor_checksum_store). */
void f_1C6EE(void) /* 0110C6: 0x1C6EE */
{
    uint8 i, x;
    x = 0;
    for (i = 0; i < DS2_REPLY.len - 1; )
        x ^= i_F81E[i++];
    i_F81E[i] = x;
}

extern volatile uint16 SRCP1_FCE8, DSTP1_FCEA, PECC1_FEC4;
extern bit S0EIC_FF70_6, S0RIC_FF6E_6, S0CON_FFB0_4, S0CON_FFB0_3, S0TIC_FF6C_6, S0TIC_FF6C_7;
extern bit b_FD00_3, b_FD00_6;

/* Arm PEC channel 1 to transmit the DS2 reply over ASC0 (counterpart of MS43
 * ds2_tx_pec1_start). */
void f_1C6B4(void) /* 0110C6: 0x1C6B4 */
{
    S0EIC_FF70_6 = 0;
    S0RIC_FF6E_6 = 0;
    S0CON_FFB0_4 = 0;
    DS2_REPLY.addr = 0x12;
    f_1C6EE();
    b_FD00_3 = 0;
    b_FD00_6 = 1;
    S0CON_FFB0_3 = 1;
    SRCP1_FCE8 = (uint16)&DS2_REPLY;
    DSTP1_FCEA = 0xFEB0;
    PECC1_FEC4 = DS2_REPLY.len | 0x0500;
    S0TIC_FF6C_7 = 1;
    S0TIC_FF6C_6 = 1;
}

extern uint16 w_F9D8;                   /* 0110C6: 0xF9D8 */
extern uint16 w_D338;                   /* 0110C6: 0xD338 */
extern uint16 w_EF10[];                 /* 0110C6: 0xEF10 */

/* Copy a 0x28-word block into the transmit buffer (counterpart of MS43
 * can_xef00_tx_init). */
void f_136EE(void) /* 0110C6: 0x136EE */
{
    uint16 n;
    uint16 *d;
    const uint16 *s;
    w_F9D8 = 2;
    w_D338 = 0x0032;
    d = w_EF10;
    s = (const uint16 *)0x6000;
#if SW_GEN >= 0x0110AB
    n = 0x28;
#else
    n = 0x20;
#endif
    do {
        *d = *s;
        d += 1;
        s += 1;
        n--;
    } while (n > 0);
}

extern bit b_FD32_10, b_FD00_0, b_FD00_1, b_FD00_2, b_FD00_4, b_FD00_5, b_FD00_7;
extern bit b_FF6C_7, b_FF6E_7, b_FF70_7;
extern uint16 w_F984;
extern uint16 w_FA22;
extern uint16 w_F9F6;

/* DS2 receive timeout and link supervision step. */
void f_1C478(void) /* 0110C6: 0x1C478 */
{
    if (!b_FD32_10) {
        if (b_FD00_4) {
            if (b_FD00_1) {
                if (ds2_rx_timer >= 0x19)
                    goto rx_timeout;
            }
            {
                if (!b_FD00_0) {
                    ds2_idle_ticks = ds2_baud_mode;
                } else {
                    f_1C57C();
                    if (b_FD00_3 && !b_FD00_6)
                        f_1C6B4();
                }
            }
            goto done;
        } else {
            if (w_FA22 <= 0x07D0) {
                if (b_FD00_5) {
                    _bfld(S0CON, 0x0700, 0x0000);
                    _bfld(S0CON, 0x0018, 0x0010);
                    b_FD00_1 = 0;
                    b_FD00_3 = 0;
                    b_FD00_6 = 0;
                    b_FD00_2 = 0;
                    b_FD00_7 = 0;
                    (void)S0RBUF;
                    (void)S0RBUF;
                    S0RIR = 0;
                    S0EIR = 0;
                    S0TIR = 0;
                    S0RIE = 1;
                    S0EIE = 1;
                    b_FD00_5 = 0;
                } else if (b_FD00_2) {
                    b_FD00_4 = 1;
                }
            } else {
                S0EIE = 0;
                S0RIE = 0;
                S0CON_FFB0_4 = 0;
                b_FD00_5 = 1;
            }
        }
    }
        goto done;
    rx_timeout:
            {
                S0EIE = 0;
                S0RIE = 0;
                S0CON_FFB0_4 = 0;
                if (!b_FD00_0)
                    v_F89E = v_F7A0;
                b_FD00_3 = 1;
                f_1C57C();
                if (b_FD00_3) {
                    f_1C6B4();
                    b_FD00_1 = 0;
                }
                if (!b_FD00_0)
                    ds2_idle_ticks = ds2_baud_mode;
                w_F9F6 = 0x1E;
            }
        done: ;
    if (ds2_idle_ticks >= 0x31)
        ds2_idle_ticks = 0x31;
    w_F984 = ds2_idle_ticks;
}

#if SW_GEN >= 0x0110AB
extern struct fmon v_CA16;
extern uint8 v_CA17, v_CA1A, v_CA1B, v_CA1C, v_CA1D, v_CA20;
extern const uint8 fl_526C8[];
extern const uint8 c_481A4, c_481E9, c_48357;
extern uint16 w_F9D0;
extern uint8 v_DFF1, v_DFDE, v_DFDF, v_DFE0, v_DFE1, v_DFE2;
extern bit b_FD1E_8, b_FD1E_9, b_FD1E_10, b_FD8E_3;
extern uint16 f_6086E(uint16 x, uint16 lo, uint16 hi);      /* 0110C6: 0x6086E */
#if SW_GEN >= 0x0110C6
#define DS2_FLT_MASK_A 0xFFFB
#define DS2_FLT_MASK_B 0xFFF7
#else
#define DS2_FLT_MASK_A 0xFFFD
#define DS2_FLT_MASK_B 0xFFFB
#endif
#if SW_GEN < 0x0110AD
extern const uint16 c_4871A;
#endif

/* DS2 immobilizer follow-up step: report the two start faults and finish or
 * retry the pending start request. */
void f_28944(void) /* 0110C6: 0x28944 */
{
    fmon_fault_type = 4;
    if (b_FD26_0) {
        fmon_report_notype(&v_CA0A, fl_526B8, c_481EA, c_481EA);
        b_FD8E_2 = b_FD82_6;
        if (v_CA14 & FMON_ST_TESTED)
            w_CFEC &= DS2_FLT_MASK_A;
    } else
        fmon_fault_type = 0;
    if (b_FD1E_8) {
        fmon_fault_type = 4;
        if (b_FD26_0) {
            fmon_report_notype(&v_CA16, fl_526C8, c_481A4, c_481E9);
            b_FD8E_3 = b_FD82_6;
            if (v_CA20 & FMON_ST_TESTED)
                w_CFEC &= DS2_FLT_MASK_B;
        } else
            fmon_fault_type = 0;
        if (!b_FD8E_3 || v_CA17 < c_481E9) {
#if SW_GEN >= 0x0110AD
            w_F9D0 = (uint8)f_6086E(c_48357, 1, 0x64);
#else
            w_F9D0 = c_4871A;
#endif
            f_75B9C();
            b_FD1E_8 = 0;
            b_FD1E_10 = 1;
            b_FD1E_9 = 0;
        } else {
            v_DFF1 = 0x5A;
            v_DFDE = v_CA16.flags;
            v_DFDF = v_CA1A;
            v_DFE0 = v_CA1B;
            v_DFE1 = v_CA1C;
            v_DFE2 = v_CA1D;
            w_F9CE = 0;
            w_F9D0 = 0;
            f_75B9C();
            b_FD1E_8 = 0;
            b_FD1E_9 = 0;
            b_FD1E_10 = 0;
        }
    }
    if (b_FD1E_1) {
        b_FD1E_1 = 0;
        v_F914 = 2;
    }
}
#else
extern bit b25_FD1A_9, b25_FD82_2, b25_FD40_6, b25_FD10_2;
extern uint8 v25_E04F, v25_D110, v25_F9F7;
extern uint16 w25_D49C;
extern struct fmon v25_D106;
extern const uint8 fl25_52674[], c25_481F1;

void f_28944(void) /* 0110C6: 0x28944 */
{
    v25_E04F = 4;
    if (b25_FD1A_9) {
        fmon_report_notype(&v25_D106, fl25_52674, c25_481F1, c25_481F1);
        b25_FD82_2 = b25_FD40_6;
        if (v25_D110 & 0x20)
            w25_D49C &= 0xFFFB;
    } else {
        v25_E04F = 0;
    }
    if (b25_FD10_2) {
        b25_FD10_2 = 0;
        v25_F9F7 = 2;
    }
}
#endif

extern uint8 v_F917, v_F918, v_F919;
extern uint8 v_C192, v_C193, v_CE64, v_C624, v_E56D;
extern uint8 v_C42E;
extern bit b_FD8E_1, b_FD1C_15, b_FD1E_2, b_FD1E_3, b_FD1E_4;
extern bit b_FD2C_1, b_FD2C_2, b_FD2C_3, b_FD2C_4, b_FD2C_5, b_FD2C_6;

#define DS2_START_BITS_SET() \
    b_FD2C_1 = 1; \
    b_FD2C_2 = 1; \
    b_FD2C_3 = 1; \
    b_FD2C_4 = 1; \
    b_FD2C_5 = 1; \
    b_FD2C_6 = 1
#define DS2_START_BITS_CLR() \
    b_FD2C_1 = 0; \
    b_FD2C_2 = 0; \
    b_FD2C_3 = 0; \
    b_FD2C_4 = 0; \
    b_FD2C_5 = 0; \
    b_FD2C_6 = 0

/* DS2 start request state machine: checks the start conditions, then waits
 * for the monitored value v_C42E to settle within two counts of v_F918. */
void f_28A94(void) /* 0110C6: 0x28A94 */
{
    switch (v_F917) {
    case 2:
    case 1:
        if (b_FD26_0 && b_FD3C_0 && (b_FD8E_1 || b_FD8E_2)
            && v_F918 >= 0x16 && v_F918 <= 0xDB) {
            w_F9CE = 0;
            f_75B9C();
            b_FD1C_15 = 0;
            b_FD1E_2 = 0;
            b_FD1E_3 = 1;
            if (v_F917 == 2) {
                v_F919 = 0x3F;
                v_E56D = v_C192 | v_C193 | v_CE64 | v_C624 | 0x3F;
                v_F917 = 0x5A;
            } else {
                DS2_START_BITS_SET();
                v_F917 = 0xA5;
            }
        } else
            v_F917 = 0;
        break;
    case 0x5A:
        if (v_C42E <= v_F918 + 2 && v_C42E >= v_F918 - 2) {
            b_FD1E_4 = 1;
            v_F919 = 0;
            v_E56D = v_C192 | v_C193 | v_CE64 | v_C624;
        } else if (b_FD1E_4) {
            v_F919 = 0x3F;
            v_E56D = v_C192 | v_C193 | v_CE64 | v_C624 | 0x3F;
            v_F917 = 0;
        }
        break;
    case 0xA5:
        if (v_C42E <= v_F918 + 2 && v_C42E >= v_F918 - 2) {
            b_FD1E_4 = 1;
            DS2_START_BITS_CLR();
        } else if (b_FD1E_4) {
            DS2_START_BITS_SET();
            v_F917 = 0;
        }
        break;
    }
}

extern uint8 v_F737, v_F73B;
extern void (*fv_03BE0)(void);
extern void (*fv_03BA0)(void);
extern void f_1CB8C(uint32 p, uint16 n); /* 0110C6: 0x1CB8C */
extern void f_75BFC(void);              /* 0110C6: 0x75BFC */

/* Diagnostic service: report memory addresses or run a stored-data check,
 * selected by v_F7A1. */
void f_1C9EE(void) /* 0110C6: 0x1C9EE */
{
    switch (v_F7A1) {
    case 0x00:
        DS2_REPLY.len = 0x33;
        DS2_REPLY.status = 0xA0;
        fv_03BE0();
        f_1CB8C((uint32)(huge_uint8 *)0x05002C, 0);
        f_1CB8C((uint32)(huge_uint8 *)0x05006C, 6);
        f_1CB8C((uint32)(huge_uint8 *)0x050096, 12);
        f_1CB8C((uint32)(huge_uint8 *)0x05003C, 18);
        f_1CB8C((uint32)(huge_uint8 *)0x05009C, 30);
        f_1CB8C((uint32)(huge_uint8 *)0x05009E, 33);
        f_1CB8C((uint32)(huge_uint8 *)0x05009C, 39);
        f_1CB8C((uint32)(huge_uint8 *)0x05009C, 42);
        break;
    case 0xF0:
        if (v_F737 == 0x20) {
            DS2_REPLY.len = 10;
            DS2_REPLY.status = 0xA0;
            f_1CB8C((uint32)(huge_uint8 *)0x05002C, 0);
            f_1CB8C((uint32)(huge_uint8 *)0x04804C, 3);
        } else
            f_1D216();
        break;
    case 0xFC:
        if (v_F737 == 0x20 && (v_F73B == 0 || v_F73B == 5)) {
            f_75BFC();
            fv_03BA0();
        } else
            f_1D216();
        break;
    default:
        f_1D226();
        break;
    }
}

extern uint8 v_F7A2, v_C424;
extern uint16 w_E39E;
extern bit b_FD3C_2, b_FD42_8;
extern uint8 c_03AD; /* 0110C6: 0x483AD */
extern uint8 c_03C9; /* 0110C6: 0x483C9 */
#if SW_GEN >= 0x0110C6
extern uint8 c_48300;
#define DIAG_ADAPT_MAX c_48300
#elif SW_GEN >= 0x0110AB
extern uint8 c_482E2;
#define DIAG_ADAPT_MAX c_482E2
#else
extern uint8 c_482D6;
#define DIAG_ADAPT_MAX c_482D6
#endif
extern uint8 c_02FF; /* 0110C6: 0x482FF */
extern uint16 c_06EE; /* 0110C6: 0x486EE */
extern uint16 c_07DE; /* 0110C6: 0x487DE */
extern uint16 c_07E0; /* 0110C6: 0x487E0 */
extern uint16 lam_limit(uint16 old_err, uint16 err); /* 0110C6: 0x3171C */
extern uint16 muldiv_u16_sat(uint16 a, uint16 b, uint16 c); /* 0110C6: 0x60362 */
extern sint16 mulfrac_s16(sint16 a, uint16 b);              /* 0110C6: 0x604AE */
extern void f_1D242(void);              /* 0110C6: 0x1D242 */

/* Diagnostic service 0x41: adjust the lambda adaptation (selector 1) or
 * set the adaptation byte v_E193 (selector 2). */
void f_1CC0C(void) /* 0110C6: 0x1CC0C */
{
    uint16 adj, lim;
    switch (v_F7A1) {
    case 1:
        if (!b_FD42_3) {
            if (b_FD3C_2 && v_C424 > c_03AD && v_C62F == 0) {
                lim = lam_limit(w_E206, (uint16)v_F7A2 << 8);
                adj = (uint16)mulfrac_s16((sint16)(0x8000 + lim),
                                         muldiv_u16_sat(w_E39E, w_FA22, c_06EE)) + 0x8000;
                if (adj > c_07DE || adj < c_07E0)
                    f_1D226();
                else {
                    w_E206 = lim;
                    w_E34A = adj;
                    f_1D242();
                }
            } else
                f_1D216();
        } else
            f_1D226();
        break;
    case 2:
        if (v_C424 > c_03C9 && b_FD3C_2 && !b_FD42_8) {
            if (v_F7A2 > DIAG_ADAPT_MAX && v_F7A2 <= c_02FF) {
                v_E193 = v_F7A2;
                f_1D242();
            } else
                f_1D226();
        } else
            f_1D216();
        break;
    default:
        f_1D226();
        break;
    }
}

extern uint8 v_C300, v_C2FF, v_C2E8, v_C2E4, v_C2ED, v_CE77, v_C2E7, v_C1DE, v_C1E0;
extern sint8 v_C2EF;
extern uint8 v_C2EE, v_C1DD, v_C1DF;
extern uint16 w_E0D4, w_CD16, w_FAB6, w_E166, w_CF04, w_E1DA;
extern uint8 v_E1C2, v_E418, v_E419, v_E502, v_E503;
extern bit b_FD5C_5, b_FD64_9, b_FD48_10;
extern bit b_FD90_10, b_FD64_14, b_FD8C_0, b_FD12_14;
extern uint16 w_FD84[];
struct diag_clear_entry {
    void (*fn)(void);
    uint8 rest[12];
};
extern struct diag_clear_entry tbl_521A4[];
extern void f_31882(void);              /* 0110C6: 0x31882 */

/* Diagnostic service: clear the fault memory and the related diagnostic
 * state, then reply. */
#if SW_GEN >= 0x0110AB
void f_1C890(void) /* 0110C6: 0x1C890 */
{
    uint16 i;
    uint8 *p;
    v_C300 = 0;
    v_C2FF = 0;
    if (b_FD90_10) {
        b_FD5C_5 = 1;
        w_E0D4 = w_FAB6;
        v_C2E8 = 0;
        v_C2E4 = 0;
        v_C2EF = 0;
        v_C2EE = 0;
        v_C2ED = 0;
    }
    v_CE77 = 0;
    b_FD64_9 = 0;
    v_C2E7 = 0;
    v_C1DD = 0;
    v_C1DF = 0;
    v_C1DE = 0xFF;
    v_C1E0 = 0;
    b_FD64_14 = 0;
    if (b_FD8C_0) {
        w_E166 = 0x4000;
        b_FD12_14 = 0;
    }
    b_FD48_10 = 0;
    v_C62F = 0;
    v_C630 = 0;
    for (p = (uint8 *)v_C632; p < v_CD18; p++)
        *p = 0;
    #if SW_GEN >= 0x0110C6
    for (i = 0; i < 0x93; i++)
#else
    for (i = 0; i < 0x8E; i++)
#endif
    {
        v_CD18[i] = 0;
        v_CDAB[i] = 0;
        tbl_521A4[i].fn();
    }
    w_CD16 = w_CF04;
    #if SW_GEN >= 0x0110C6
    for (i = 0; i < 10; i++)
#else
    for (i = 0; i < 9; i++)
#endif
        w_FD84[i] = 0;
    w_E1DA = 0;
    v_E1C2 = 0;
    v_E418 = 0;
    v_E419 = 0;
    v_E502 = 0;
    v_E503 = 0;
    f_31882();
    f_3C7D6();
    dtc_clear_all();
    f_1D242();
}
#endif

/* Reset the ASC0 serial channel and the diagnostic link state. */
extern volatile uint16 S0CON_FFB0, S0RBUF_FEB2;
extern bit b_FF6E_6, b_FF6E_7, b_FF70_6, b_FF70_7, b_FF6C_6, b_FF6C_7;
extern uint16 i_FD00;
extern bit b_FD00_3, b_FD00_6, b_FD04_5, b_FD22_3;
extern bit b_FD18_0;
extern bit b_FD32_9, b_FD32_10, b_FD32_11, b_FD32_12;
extern uint16 w_F9F6;

void f_1C548(void) /* 0110C6: 0x1C548 */
{
#if SW_GEN >= 0x0110AB
    w_F9F6 = 0;
    b_FD00_4 = 0;
#endif
    _bfld(S0CON_FFB0, 0x0700, 0x0000);
    _bfld(S0CON_FFB0, 0x0018, 0x0010);
    b_FD00_1 = 0;
    b_FD00_3 = 0;
    b_FD00_6 = 0;
    b_FD00_2 = 0;
    b_FD00_7 = 0;
    (void)S0RBUF_FEB2;
    (void)S0RBUF_FEB2;
    b_FF6E_7 = 0;
    b_FF70_7 = 0;
    b_FF6C_7 = 0;
    b_FF6E_6 = 1;
    b_FF70_6 = 1;
    i_FD00 = 0;
    b_FD04_5 = 0;
#if SW_GEN >= 0x0110AB
    b_FD22_3 = 1;
#else
    b_FD18_0 = 1;
    b_FD32_9 = 0;
    b_FD32_10 = 0;
    b_FD32_11 = 0;
    b_FD32_12 = 0;
#endif
}

/* Reset the ASC0 serial channel error and interrupt state. */
void f_75BBE(void) /* 0110C6: 0x75BBE */
{
    _bfld(S0CON_FFB0, 0x0700, 0x0000);
    _bfld(S0CON_FFB0, 0x0018, 0x0010);
    b_FD00_1 = 0;
    b_FD00_3 = 0;
    b_FD00_6 = 0;
    b_FD00_2 = 0;
    b_FD00_7 = 0;
    (void)S0RBUF_FEB2;
    (void)S0RBUF_FEB2;
    b_FF6E_7 = 0;
    b_FF70_7 = 0;
    b_FF6C_7 = 0;
    b_FF6E_6 = 1;
    b_FF70_6 = 1;
    b_FD00_4 = 0;
}

extern uint8 v_C1DB, v_C37B, v_C345, v_C20A, v_C1FD;
extern bit b_FD54_10, b_FD54_11, b_FD50_13, b_FD7C_6, b_FD7C_0;
extern void f_3DCC8(void);

/* Handle pending diagnostic requests in C1DB, C345 and C20A. */
void f_22A7C(void) /* 0110C6: 0x22A7C */
{
    if (v_C1DB != 0) {
        if (v_C1DB != 2) {
            if (v_C1DB != 1)
                b_FD54_10 = 1;
            b_FD54_11 = 0;
        }
        v_C37B = 0;
        v_C1DB = 0;
    }
    if (v_C345 != 0) {
        if (v_C345 != 2)
            f_3DCC8();
        v_C37B = 0;
        v_C345 = 0;
    }
    if (v_C20A != 0) {
        if (v_C20A != 2) {
            v_C1FD = 0xB8;
            b_FD50_13 = 1;
            b_FD7C_6 = 0;
            b_FD7C_0 = 0;
        }
        v_C37B = 0;
        v_C20A = 0;
    }
}

#if SW_GEN >= 0x0110AB
extern uint16 w_FA22, w_F912, w_F910;
extern bit b_FD1E_10, b_FD1E_9;
#if SW_GEN >= 0x0110AD
extern uint16 f_6086E(uint16 x, uint16 lo, uint16 hi);      /* 0110C6: 0x6086E */
extern const uint8 c_48357;              /* 0110C6: 0x48357 */
#define DS2_RPM_VAL ((uint8)f_6086E(c_48357, 1, 0x64))
#else
extern const uint16 c_ds2_rpm_ab;        /* 0110AB: 0x4871A */
#define DS2_RPM_VAL c_ds2_rpm_ab
#endif

/* Track an engine speed window and refresh the stored diagnostic value. */
void f_29014(void) /* 0110C6: 0x29014 */
{
    if (!b_FD1E_10 || v_DFF1 == 0xA5)
        return;
    if (w_FA22 > 0x0258 && w_FA22 < 0x0FA0) {
        if (w_FA22 >= w_F912 && w_FA22 <= w_F910)
            return;
        w_F912 = w_FA22 - 0x012C;
        w_F910 = w_FA22 + 0x012C;
        w_F9D0 = DS2_RPM_VAL;
        b_FD1E_9 = 0;
        return;
    }
    w_F9D0 = DS2_RPM_VAL;
    w_F912 = 0;
    w_F910 = 0;
    b_FD1E_9 = 0;
}
#endif

extern void f_1D226(void);                                  /* 0110C6: 0x1D226 */

extern bit b_FD04_2;
extern bit b_FD3A_10;
extern bit b_FD42_3;
extern bit b_FD68_13, b_FD68_14, b_FD68_15;
extern bit b_FD6A_13, b_FD6A_14, b_FD6A_15;
extern bit b_FD76_12, b_FD76_15;
extern bit b_FD78_7, b_FD78_9, b_FD78_10, b_FD78_11, b_FD78_12, b_FD78_13, b_FD78_14, b_FD78_15;
extern bit b_FD80_13;

extern uint8 v_C1D7, v_C1D8, v_C1D9, v_C1DA, v_C1DB;
extern uint8 v_C1EB, v_C1F5, v_C1FD, v_C1FE;
extern uint8 v_C20A, v_C20B, v_C20C, v_C215;
extern uint8 v_C2CC, v_C2CD, v_C2CE, v_C2CF, v_C2D0, v_C2D1, v_C2D2;
extern uint8 v_C321, v_C345, v_C37B, v_C37C;
extern uint8 v_C424;
extern uint8 v_CF3D, v_CF47;
extern uint8 v_D090;
extern uint8 v_D198, v_D199, v_D19D, v_D19E, v_D1A1, v_D1A2, v_D1FE;
extern uint8 v_D306, v_D307, v_D30B, v_D30C, v_D30F, v_D310;
extern uint8 v_E114, v_E115, v_E144, v_E145;
extern uint8 v_E35E, v_E35F, v_E360, v_E361;
extern uint8 v_E448, v_E449, v_E44A, v_E44B;
extern uint8 v_F7A1, v_F7A2, v_FAB7;
extern uint8 v_F822, v_F823, v_F824, v_F825, v_F826, v_F827;

extern uint16 w_C1EA, w_C1F4;
extern uint16 w_CF3C, w_CF46, w_CF62, w_CF7E;
extern uint16 w_CFB2[];
extern uint16 w_D328, w_D32A, w_D32C;
extern uint16 w_E376, w_E460;
extern sint16 w_FD6C;

extern uint16 w_CFE2[], w_CFF6[], w_D01E[];
extern uint8 v_CFE3[], v_CFF7[], v_D01F[];

#if SW_GEN >= 0x0110C6
#define DS2_MON_COUNT   0x93
#define DS2_HIST_N      10
#elif SW_GEN >= 0x0110AB
#define DS2_MON_COUNT   0x8E
#define DS2_HIST_N      9
#else
#define DS2_MON_COUNT   0x87
#define DS2_HIST_N      9
#endif

/* DS2 diagnostic test-status and monitor-readout command dispatcher. */
void f_20DB6(void) /* 0110C6: 0x20DB6 */
{
    uint8 *p;
    uint8 i;

    switch (v_F7A1) {
    case 0x89:
        switch (v_F7A2) {
        case 2:
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = 4;
            p = DS2_REPLY.data;
            for (i = 0; i < DS2_MON_COUNT && (sint16)DS2_REPLY.len <= 0x7E; i++) {
                if (c_52198[((uint16)i << 4) + 1] & 1) {
                    *p = c_52198[(uint16)i << 4];
                    *++p = i;
                    DS2_REPLY.len += 2;
                    p++;
                }
            }
            break;
        case 1:
            v_C2CC = 0;
            v_C2CD = 0;
            v_C2CE = 0;
            v_C2CF = 0;
            v_C2D0 = 0;
            v_C2D1 = 0;
            v_C2D2 = 0;
            /* fall through */
        case 0:
            DS2_REPLY.len = 15 + DS2_HIST_N * 6;
            if (DS2_REPLY.len < 0x80) {
                DS2_REPLY.status = DS2_ACK;
                DS2_REPLY.data[0] = v_C2CE;
                DS2_REPLY.data[1] = v_C2CF;
                DS2_REPLY.data[2] = v_C2D0;
                DS2_REPLY.data[3] = v_C2D1;
                DS2_REPLY.data[4] = v_C2CC;
                DS2_REPLY.data[5] = v_C2CD;
                DS2_REPLY.data[6] = 0;
                DS2_REPLY.data[7] = v_C2D2;
                DS2_REPLY.data[8] = 0;
                if (b_FD3A_10)
                    DS2_REPLY.data[8] |= 1;
                if (b_FD80_13)
                    DS2_REPLY.data[8] |= 2;
                DS2_REPLY.data[9] = 3;
                DS2_REPLY.data[10] = DS2_HIST_N;
                p = &DS2_REPLY.data[11];
                for (i = 0; i < DS2_HIST_N; i++, p++) {
                    *p = (uint8)w_CFE2[i];
                    *++p = v_CFE3[(uint16)i << 1];
                }
                for (i = 0; i < DS2_HIST_N; i++, p++) {
                    *p = (uint8)w_CFF6[i];
                    *++p = v_CFF7[(uint16)i << 1];
                }
                for (i = 0; i < DS2_HIST_N; i++, p++) {
                    *p = (uint8)w_D01E[i];
                    *++p = v_D01F[(uint16)i << 1];
                }
            } else {
                f_1D226();
            }
            break;
        default:
            f_1D226();
            break;
        }
        break;
    case 1:
        if (v_C1DB == 2) {
            v_C37B = 0;
            v_C1DB = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = v_C1DA;
            DS2_REPLY.data[2] = v_C1D9;
        } else {
            if (v_C1DB == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = v_C1D8;
            DS2_REPLY.data[2] = v_C1D7;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 7;
        break;
    case 2:
        if (v_C345 == 2) {
            v_C37B = 0;
            v_C345 = 0;
            DS2_REPLY.data[0] = 6;
            v_F822 = w_D328 >> 8;
            v_F823 = (uint8)w_D328;
            v_F824 = w_D32A >> 8;
            v_F825 = (uint8)w_D32A;
            v_F826 = w_D32C >> 8;
            v_F827 = (uint8)w_D32C;
        } else {
            if (v_C345 == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            v_F822 = w_E376 >> 8;
            v_F823 = (uint8)w_E376;
            v_F824 = w_E460 >> 8;
            v_F825 = (uint8)w_E460;
            v_F826 = w_FD6C >> 8;
            v_F827 = (uint8)w_FD6C;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 11;
        break;
    case 3:
        if (v_C20A == 2) {
            v_C37B = 0;
            v_C20A = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = v_C20C;
            DS2_REPLY.data[2] = w_CF62 >> 8;
            DS2_REPLY.data[3] = (uint8)w_CF62;
            DS2_REPLY.data[4] = v_C20B;
        } else {
            if (v_C20A == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = v_C1FE;
            DS2_REPLY.data[2] = w_CF7E >> 8;
            DS2_REPLY.data[3] = (uint8)w_CF7E;
            DS2_REPLY.data[4] = v_C1FD;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 9;
        break;
    case 4:
        if (v_C37C == 2)
            DS2_REPLY.data[0] = 6;
        else if (v_C37C == 1)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = v_E361;
        DS2_REPLY.data[2] = v_E360;
        DS2_REPLY.data[3] = v_E35F;
        DS2_REPLY.data[4] = v_E35E;
        DS2_REPLY.data[5] = v_E44B;
        DS2_REPLY.data[6] = v_E44A;
        DS2_REPLY.data[7] = v_E449;
        DS2_REPLY.data[8] = v_E448;
        DS2_REPLY.data[9] = w_CF3C >> 8;
        DS2_REPLY.data[10] = w_CF46 >> 8;
        DS2_REPLY.data[11] = w_C1EA >> 8;
        DS2_REPLY.data[12] = w_C1F4 >> 8;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 0x11;
        break;
    case 5:
        if (v_C215 == 0 || v_C215 == 1 || v_C215 == 2) {
            p = &DS2_REPLY.data[1];
            for (i = 0; i < 6; i++, p++) {
                *p = w_CFB2[i] >> 8;
                *++p = (uint8)w_CFB2[i];
            }
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = 0;
            DS2_REPLY.len = 0x11;
            v_C215 = 0;
        }
        break;
    case 0x83:
        if (b_FD76_12)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = v_C424;
        DS2_REPLY.data[2] = v_C321;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 7;
        break;
    case 0x87:
#if SW_GEN >= 0x0110AB
        if (b_FD04_2) {
#endif
            if (b_FD76_15)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = v_E145;
            DS2_REPLY.data[2] = v_E144;
            DS2_REPLY.data[3] = v_E115;
            DS2_REPLY.data[4] = v_E114;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = 9;
#if SW_GEN >= 0x0110AB
        } else {
            f_1D226();
        }
#endif
        break;
    case 0x93:
        if (b_FD42_3) {
            if (b_FD78_7)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = v_CF3D;
            DS2_REPLY.data[2] = v_CF47;
            DS2_REPLY.data[3] = v_C1EB;
            DS2_REPLY.data[4] = v_C1F5;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = 9;
        } else {
            f_1D226();
        }
        break;
    case 0x95:
        if (b_FD78_9)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = v_FAB7;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 6;
        break;
    case 0xA0:
        if (v_D1A1 == 2) {
            b_FD78_10 = 0;
            v_D1A1 = 0;
            b_FD68_13 = 0;
            v_D199 = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = v_D19D;
            DS2_REPLY.data[2] = v_D19E;
        } else {
            if (b_FD78_10)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 7;
        break;
    case 0xA1:
        if (v_D30F == 2) {
            b_FD78_11 = 0;
            v_D30F = 0;
            b_FD6A_13 = 0;
            v_D307 = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = v_D30B;
            DS2_REPLY.data[2] = v_D30C;
        } else {
            if (b_FD78_11)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 7;
        break;
    case 0xA2:
        if (v_D1A2 == 2) {
            b_FD78_12 = 0;
            v_D1A2 = 0;
            b_FD68_15 = 0;
            b_FD68_14 = 0;
            DS2_REPLY.data[0] = 6;
        } else if (b_FD78_12) {
            DS2_REPLY.data[0] = 0;
        } else {
            DS2_REPLY.data[0] = 5;
            v_D198 = 0;
        }
        DS2_REPLY.data[1] = v_D198;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 6;
        break;
    case 0xA3:
        if (v_D310 == 2) {
            b_FD78_13 = 0;
            v_D310 = 0;
            b_FD6A_15 = 0;
            b_FD6A_14 = 0;
            DS2_REPLY.data[0] = 6;
        } else if (b_FD78_13) {
            DS2_REPLY.data[0] = 0;
        } else {
            DS2_REPLY.data[0] = 5;
            v_D306 = 0;
        }
        DS2_REPLY.data[1] = v_D306;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 6;
        break;
    case 0xA4:
        if (b_FD78_14)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = v_D090;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 6;
        break;
    case 0xA5:
        if (b_FD78_15)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = v_D1FE;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = 6;
        break;
    default:
        f_1D226();
        break;
    }
}
