/* rom_check.c - MS42 ROM self test report. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

extern bit b_FD20_4;
extern bit b_FD20_2;
extern bit b_FD20_3;
extern bit b_FD20_8;
extern bit b_FD20_6;
extern bit b_FD20_7;
extern bit b_FD8C_10;
extern bit b_FD82_6;
extern uint16 w_F72E;                   /* 0110C6: 0xF72E */
extern uint16 w_E1DA;                   /* 0110C6: 0xE1DA */
extern uint8 v_C9B4;                    /* 0110C6: 0xC9B4 */
extern uint16 w_CFEA;                   /* 0110C6: 0xCFEA */
extern _far void (*fp_03BA4)(void);
#if SW_GEN >= 0x0110C6
#define ROM_FAULT_CLR 0xFBFF
#elif SW_GEN >= 0x0110AB
#define ROM_FAULT_CLR 0xFDFF
#else
#define ROM_FAULT_CLR 0xF7FF
#endif
extern void f_1C1FE(void);              /* 0110C6: 0x1C1FE */
extern void fmon_report_ee(uint16 m);   /* 0110C6: 0x2482C */

/* f_1BA42: report completed ROM checksum checks
 * (counterpart of MS43 rom_crc_report). */
void f_1BA42(void) /* 0110C6: 0x1BA42 */
{
#if SW_GEN >= 0x0110AB
    if (!b_FD20_4 && b_FD20_2 && b_FD20_3)
        fp_03BA4();
    else
        f_1C1FE();
#else
    fp_03BA4();
#endif
    if (w_F72E & 0x2000) {
        if (!(w_F72E & 0x0400) || (w_F72E & 0x4000)) {
            w_E1DA |= 0x0020;
            b_FD20_8 = 1;
            fmon_report_ee(0x0020);
            b_FD8C_10 = b_FD82_6;
            if (v_C9B4 & 0x20)
                w_CFEA &= ROM_FAULT_CLR;
        }
        w_F72E &= 0xDFFF;
        b_FD20_4 = 1;
    }
    if (w_F72E & 0x0100) {
        if (!(w_F72E & 0x0020) || (w_F72E & 0x0200)) {
            w_E1DA |= 0x0040;
            b_FD20_6 = 1;
            fmon_report_ee(0x0040);
            b_FD8C_10 = b_FD82_6;
            if (v_C9B4 & 0x20)
                w_CFEA &= ROM_FAULT_CLR;
        }
        w_F72E &= 0xFEFF;
        b_FD20_2 = 1;
        w_F72E |= 0x0080;
    }
    if (w_F72E & 0x0008) {
        if (!(w_F72E & 0x0001)) {
            w_E1DA |= 0x0080;
            b_FD20_7 = 1;
            fmon_report_ee(0x0080);
            b_FD8C_10 = b_FD82_6;
            if (v_C9B4 & 0x20)
                w_CFEA &= ROM_FAULT_CLR;
        }
        w_F72E &= 0xFFF7;
        b_FD20_3 = 1;
        w_F72E |= 0x0004;
    }
}

extern uint8 v_C1DC;                    /* 0110C6: 0xC1DC */
extern bit b_FD12_2;
extern bit b_FD20_5, b_FD20_9, b_FD20_10, b_FD20_11, b_FD20_12, b_FD20_13, b_FD20_14, b_FD20_15;
extern bit b_FD22_0, b_FD22_2, b_FD04_4, b_FDA2_14;
extern void f_3C438(void);              /* 0110C6: 0x3C438 */
extern void f_75BFC(void);              /* 0110C6: 0x75BFC */
extern volatile uint16 T1_FE52;
extern uint16 w_F768;                   /* 0110C6: 0xF768 */
extern void f_75E30(uint16 a, uint16 b, uint16 c); /* 0110C6: 0x75E30 */
extern uint8 v_DFF1;
extern volatile bit P6_FFCC_6, PSW_FF10_11;
extern void f_74A10(void);              /* 0110C6: 0x74A10 */
extern volatile uint16 WDTCON_FFAE;
extern uint16 w_F9DE;                   /* 0110C6: 0xF9DE */

/* Update the stored fault flags and restart the ECU when the check
 * sequence asks for it (counterpart of MS43 sys_ee_fault_flags_update). */
void f_1F4CE(void) /* 0110C6: 0x1F4CE */
{
    uint16 t;

    if (v_C1DC == 0) {
        b_FD12_2 = 1;
        goto out;
    }
    if ((!b_FD20_2 || !b_FD20_3 || !b_FD20_4) && v_C1DC < 0x3C && b_FD20_10)
        goto out;
    if (b_FD20_4 && !b_FD20_8)
        w_E1DA &= 0xFFDF;
    else if (b_FD20_10)
        w_E1DA |= 0x0020;
    if (b_FD20_2 && !b_FD20_6)
        w_E1DA &= 0xFFBF;
    else if (b_FD20_10)
        w_E1DA |= 0x0040;
    if (b_FD20_3 && !b_FD20_7)
        w_E1DA &= 0xFF7F;
    else if (b_FD20_10)
        w_E1DA |= 0x0080;
    if (b_FD20_5 && !b_FD20_9)
        w_E1DA &= 0xFEFF;
    if (b_FD20_11 && !b_FD20_14)
        w_E1DA &= 0xFFF7;
    if (b_FD20_12 && !b_FD20_15)
        w_E1DA &= 0xFFFB;
    if (b_FD20_13 && !b_FD22_0)
        w_E1DA &= 0xFFFD;
    fmon_report_ee(0x01EE);
    b_FD8C_10 = b_FD82_6;
    if (v_C9B4 & 0x20)
        w_CFEA &= ROM_FAULT_CLR;
    f_3C438();
    f_75BFC();
    w_F768 = T1_FE52 - 0x09C4;
    if (!b_FD22_2 || b_FD04_4)
        f_75E30(0x3C, 0x14, 0x53AC);
    v_DFF2 = 0;
    v_DFF3 = 0;
    v_DFF4 = 0;
    v_DFF5 = 0;
    v_DFF6 = 0;
    v_DFF7 = 0;
    v_DFF8 = 0;
    v_DFF9 = 0;
    v_DFFA = 0;
#if SW_GEN >= 0x0110AB
    v_DFF1 = 0;
#endif
    b_FDA2_14 = 0;
    P6_FFCC_6 = 1;
    PSW_FF10_11 = 1;
    f_74A10();
    b_FDA2_14 = 0;
    P6_FFCC_6 = 1;
    t = T1_FE52;
    while ((uint16)(T1_FE52 - t) <= 0x09C4) {
        WDTCON_FFAE = 0xF101;
        _srvwdt();
    }
    while (b_FD2A_14) {
        WDTCON_FFAE = 0xF101;
        _srvwdt();
    }
    _srst();
out:
    v_C1DC++;
    w_F9DE = 1;
}

extern uint16 f_773B0(void);            /* 0110C6: 0x773B0 */
extern uint16 f_773EC(void);            /* 0110C6: 0x773EC */
extern uint16 f_77428(void);            /* 0110C6: 0x77428 */
extern bit b_FD20_14, b_FD20_15, b_FD22_0, b_FD8C_10, b_FD82_6;
#if SW_GEN >= 0x0110C6
#define RAM_FAULT_CLR 0xFBFF
#elif SW_GEN >= 0x0110AB
#define RAM_FAULT_CLR 0xFDFF
#else
#define RAM_FAULT_CLR 0xF7FF
#endif

/* Report failed RAM checks. */
void f_1BB6C(void) /* 0110C6: 0x1BB6C */
{
    if (f_773B0()) {
        w_E1DA |= 8;
        b_FD20_14 = 1;
        fmon_report_ee(8);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
            w_CFEA &= RAM_FAULT_CLR;
    }
    if (f_773EC()) {
        w_E1DA |= 4;
        b_FD20_15 = 1;
        fmon_report_ee(8);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
            w_CFEA &= RAM_FAULT_CLR;
    }
    if (f_77428()) {
        w_E1DA |= 2;
        b_FD22_0 = 1;
        fmon_report_ee(8);
        b_FD8C_10 = b_FD82_6;
        if (v_C9B4 & 0x20)
            w_CFEA &= RAM_FAULT_CLR;
    }
}

/* Incremental CRC-16 self-test over program and calibration flash ranges */
#if SW_GEN >= 0x0110AB
struct crc_range {
    uint32 start;
    uint32 end;
};
union u16_bytes {
    uint16 w;
    uint8 b[2];
};

extern uint32 ul_F758;                  /* 0110C6: 0xF758 */
extern uint32 ul_F760;                  /* 0110C6: 0xF760 */
extern union u16_bytes u_F752;          /* 0110C6: 0xF752 */
extern union u16_bytes u_F756;          /* 0110C6: 0xF756 */
extern uint8 v_F764, v_F765;
extern const uint8 c_4800C, c_4800D;
extern const uint8 c_5002C, c_50032, c_50033;
extern const uint16 c_50306, c_50308;
extern const struct crc_range c_5030A[];
extern const uint16 c_4FEE0, c_4FEE2, c_4FEFE;
extern const struct crc_range c_4FEE4[];
extern void f_75D8E(uint32 *addr, uint16 *crc, uint16 n); /* 0110C6: 0x75D8E */

void f_1C1FE(void) /* 0110C6: 0x1C1FE */
{
    uint16 rem;

    if (w_F72E & 0x0080) {
        w_F72E &= 0xFC3F;
        ul_F758 = c_5030A[0].start;
        v_F764 = 0;
        u_F752.b[0] = c_50032;
        u_F752.b[1] = c_50033;
        w_F72E |= 0x0040;
    } else if (w_F72E & 0x0040) {
        rem = (uint16)(c_5030A[v_F764].end - ul_F758);
        if (rem > 40) {
            f_75D8E(&ul_F758, &u_F752.w, 40);
        } else {
            f_75D8E(&ul_F758, &u_F752.w, 1 + rem);
            v_F764++;
            if (v_F764 < (uint8)c_50308) {
                ul_F758 = c_5030A[v_F764].start;
            } else if (u_F752.w == c_50306) {
                w_F72E &= 0xFFBF;
                w_F72E |= 0x0120;
            } else {
                w_F72E &= 0xFF9F;
                w_F72E |= 0x0100;
            }
        }
    }

    if (w_F72E & 0x0004) {
        w_F72E &= 0xFFE1;
        if (c_4FEE4[0].start != 0xFFFFFFFFUL && c_4FEE4[0].end != 0xFFFFFFFFUL) {
            ul_F760 = c_4FEE4[0].start;
            u_F756.b[0] = c_4800C;
            u_F756.b[1] = c_4800D;
            w_F72E |= 0x0002;
        } else {
            w_F72E &= 0xFFFE;
            w_F72E |= 0x0018;
        }
        v_F765 = 0;
    } else if (w_F72E & 0x0002) {
        rem = (uint16)(c_4FEE4[v_F765].end - ul_F760);
        if (rem > 5) {
            f_75D8E(&ul_F760, &u_F756.w, 5);
        } else {
            f_75D8E(&ul_F760, &u_F756.w, 1 + rem);
            if (++v_F765 < c_4FEE2) {
                ul_F760 = c_4FEE4[v_F765].start;
            } else {
                w_F72E &= 0xFFFD;
                w_F72E |= 0x0008;
                if (c_4FEFE != 0xFFFF) {
                    if (u_F756.w == c_4FEE0)
                        w_F72E |= 0x0001;
                    else
                        w_F72E &= 0xFFFE;
                } else if (c_5002C == 0xA8) {
                    w_F72E |= 0x0001;
                } else {
                    w_F72E &= 0xFFFE;
                    w_F72E |= 0x0010;
                }
            }
        }
    }
}
#endif

#if SW_GEN < 0x0110AB
extern uint8 v25_E048, v25_E04F;
extern uint8 v25_CA28, v25_CA29, v25_CA2A;
extern uint8 v25_D376[], v25_D380;
extern uint16 w25_D4A2;
extern const uint8 c25_483BC, c25_481A6, c25_481E8, c25_529B4[];
extern bit b25_FD68_4, b25_FD68_12, b25_FD68_14, b25_FD1A_9, b25_FD88_6, b25_FD40_6;
extern uint8 f_6019E(uint8 a, uint8 b);
extern void f_24722(void *rec, const void *cfg);

void f_195EC(void) /* 011025: 0x195EC */
{
    if (v25_E048 > c25_483BC) {
        if (b25_FD68_4 != b25_FD68_12) {
            v25_CA28 = f_6019E(v25_CA28, c25_481A6);
            if (v25_CA28 >= c25_481E8) {
                v25_CA28 = c25_481E8;
                v25_CA29 = b25_FD68_4;
                v25_CA2A = b25_FD68_12;
                v25_E04F = 8;
                if (b25_FD1A_9) {
                    f_24722(v25_D376, c25_529B4);
                    b25_FD88_6 = b25_FD40_6;
                    if (v25_D380 & 0x20)
                        w25_D4A2 &= 0xFFBF;
                } else {
                    v25_E04F = 0;
                }
                b25_FD68_14 = 1;
            }
        } else if (v25_CA28 == 0) {
            if (b25_FD88_6) {
                if (b25_FD1A_9) {
                    f_24722(v25_D376, c25_529B4);
                    b25_FD88_6 = b25_FD40_6;
                    if (v25_D380 & 0x20)
                        w25_D4A2 &= 0xFFBF;
                } else {
                    v25_E04F = 0;
                }
            }
        } else if (b25_FD68_4) {
            v25_CA28--;
        }
    }
}
#endif
