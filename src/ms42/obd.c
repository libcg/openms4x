/* obd.c - MS42 OBD-II frame dispatch, Mode 01/06 replies, and misfire DTC counter. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

#define OBD_EXTRA_MAX   3
#define FMON_ST_STORED  0x04

struct fmon_st_rec {
    uint8 a;
    uint8 pad[11];
};

extern uint8 obd_rx_svc;                /* 0110C6: 0xC3FB */
extern uint8 obd_m06_frame;             /* 0110C6: 0xC402 */
extern uint8 obd_mis_cyl_mask[6];       /* 0110C6: 0xC21D */
extern struct fmon_st_rec fmon_recs[];  /* 0110C6: 0xC63C */
extern uint8 fmon_mis_flags;            /* 0110C6: 0xCA22 */
extern uint16 obd_extra_dtcs[3];        /* 0110C6: 0xCEAC */
extern uint16 obd_m06_w0;               /* 0110C6: 0xCEC6 */
extern uint16 obd_m06_w1;               /* 0110C6: 0xCEC8 */
extern uint16 obd_m06_w2;               /* 0110C6: 0xCEE6 */
extern uint16 obd_m06_w3;               /* 0110C6: 0xCEE8 */
extern uint8 eol_test_mode;             /* 0110C6: 0xE516 */
extern uint8 obd_tx_more;               /* 0110C6: 0xE57E */
extern uint8 obd_rx_cksum;              /* 0110C6: 0xE580 */
extern volatile uint8 obd_rx_hdr0;      /* 0110C6: 0xE584 */
extern volatile uint8 obd_rx_hdr1;      /* 0110C6: 0xE585 */
extern volatile uint8 obd_rx_hdr2;      /* 0110C6: 0xE586 */
extern uint8 obd_rx_byte3;              /* 0110C6: 0xE587 */
extern uint8 obd_tx_d0;                 /* 0110C6: 0xE597 */
extern uint8 obd_tx_d1;                 /* 0110C6: 0xE598 */
extern uint8 obd_tx_d2;                 /* 0110C6: 0xE599 */
extern uint8 obd_tx_d3;                 /* 0110C6: 0xE59A */
extern uint8 obd_tx_d4;                 /* 0110C6: 0xE59B */
extern uint8 obd_tx_len;                /* 0110C6: 0xE59E */
extern uint8 *obd_rx_ptr;               /* 0110C6: 0xF8A4 */

extern const uint16 c_dtc_mis_frs;      /* 0110C6: 0x4851C */
extern const uint16 c_dtc_mis_t_seg;    /* 0110C6: 0x4855C */
extern const uint16 c_dtc_mis_multi;    /* 0110C6: 0x48560 */
extern const uint8 c_mis_flt_ids[];     /* 0110C6: 0x52179 */
extern const uint8 c_mis_flt_cnt;       /* 0110C6: 0x52197 */

extern bit obd_mask_has_multi_bits(uint8 m); /* 0110C6: 0x72634 */
extern void obd_service_dispatch(void);      /* 0110C6: 0x72664 */

/* Check OBD-II request frame header (0x68 0x6A 0xF1) and checksum, then dispatch. */
void obd_frame_rx_dispatch(void) /* 0110C6: 0x7250C */
{
    switch (obd_tx_more) {
    case 0:
        if ((uint8)(obd_rx_cksum - *obd_rx_ptr) == *obd_rx_ptr
            && obd_rx_hdr0 == 0x68 && obd_rx_hdr1 == 0x6A && obd_rx_hdr2 == 0xF1)
            break;
        obd_tx_more = 2;
        return;
    case 1:
        obd_service_dispatch();
        return;
    default:
        goto out;
    }
    obd_rx_svc = obd_rx_byte3;
    obd_service_dispatch();
out:
    ;
}

/* Populate extra misfire DTC list from stored cylinder/freeze-frame misfire faults. */
void obd_dtc_count(void) /* 0110C6: 0x72560 */
{
    uint8 i;
    uint8 n;
    uint8 m;
    for (n = 0; n < OBD_EXTRA_MAX; n++)
        obd_extra_dtcs[n] = 0;
    n = 0;
    if (fmon_mis_flags & 0x20) {
        for (i = 0; i < 6; i++) {
            if (fmon_recs[c_mis_flt_ids[i]].a & FMON_ST_STORED) {
#if SW_GEN >= 0x0110C6
                obd_extra_dtcs[n++] = c_dtc_mis_t_seg;
#else
                obd_extra_dtcs[n++] = 0x1396;
#endif
                i = 6;
            }
        }
    }
    for (i = 0; i < c_mis_flt_cnt; i++) {
        if ((fmon_recs[c_mis_flt_ids[i]].a & 0x84) == 0x84) {
#if SW_GEN >= 0x0110C6
            obd_extra_dtcs[n++] = c_dtc_mis_frs;
#else
            obd_extra_dtcs[n++] = 0x1250;
#endif
            i = c_mis_flt_cnt;
        }
    }
    m = 0;
    for (i = 0; i < 6; i++)
        m |= obd_mis_cyl_mask[i];
    if (obd_mask_has_multi_bits(m))
#if SW_GEN >= 0x0110C6
        obd_extra_dtcs[n++] = c_dtc_mis_multi;
#else
        obd_extra_dtcs[n++] = 0x0300;
#endif
}

/* Mode 01 PID 00: supported PIDs [01..20] bitmask. */
void obd_m01_pid_supp_01_20(void) /* 0110C6: 0x72D58 */
{
    if (eol_test_mode == 2) {
        obd_tx_d0 = 0xBF;
        obd_tx_d1 = 0x9F;
        obd_tx_d2 = 0xF9;
        obd_tx_d3 = 0x91;
    } else {
        obd_tx_d0 = 0xBE;
        obd_tx_d1 = 0x1F;
        obd_tx_d2 = 0xF8;
        obd_tx_d3 = 0x11;
    }
    obd_tx_len = 10;
}

/* Mode 01 PID 03: fuel system status for bank 1 (and bank 2 when dual-bank). */
void obd_pid_fuel_sys(uint16 a, uint16 b, uint16 c, uint16 d) /* 0110C6: 0x72FEA */
{
    if (8 & a)
        obd_tx_d0 = 2;
    else if (2 & c)
        obd_tx_d0 = 8;
#if SW_GEN >= 0x0110C6
    else if (1 & c)
        obd_tx_d0 = 4;
#endif
    else
        obd_tx_d0 = 1;

    if (eol_test_mode == 2) {
        if (8 & b)
            obd_tx_d1 = 2;
        else if (2 & d)
            obd_tx_d1 = 8;
#if SW_GEN >= 0x0110C6
        else if (1 & d)
            obd_tx_d1 = 4;
#endif
        else
            obd_tx_d1 = 1;
    } else {
        obd_tx_d1 = 0;
    }
    obd_tx_len = 8;
}

/* Mode 06 TID 03 two-frame reply (frame ids 0x85, 0x86). */
void obd_m06_tid03_reply(void) /* 0110C6: 0x73CB4 */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        obd_tx_d0 = 0x85;
        obd_tx_d1 = obd_m06_w0 >> 8;
        obd_tx_d2 = obd_m06_w0;
        obd_tx_d3 = obd_m06_w1 >> 8;
        obd_tx_d4 = obd_m06_w1;
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 1:
        obd_tx_d0 = 0x86;
        obd_tx_d1 = obd_m06_w2 >> 8;
        obd_tx_d2 = obd_m06_w2;
        obd_tx_d3 = obd_m06_w3 >> 8;
        obd_tx_d4 = obd_m06_w3;
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

extern uint16 w_CEB2, w_CEB4, w_CED2, w_CED4;

/* Mode 06 two-frame reply with frame ids 1 and 2. */
void f_7392A(void) /* 0110C6: 0x7392A */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        obd_tx_d0 = 1;
        obd_tx_d1 = w_CEB2 >> 8;
        obd_tx_d2 = w_CEB2;
        obd_tx_d3 = w_CEB4 >> 8;
        obd_tx_d4 = w_CEB4;
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 1:
        obd_tx_d0 = 2;
        obd_tx_d1 = w_CED2 >> 8;
        obd_tx_d2 = w_CED2;
        obd_tx_d3 = w_CED4 >> 8;
        obd_tx_d4 = w_CED4;
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

/* OBD mode 01 PID 01 readiness and MIL status. */
extern void f_72560(void);              /* 0110C6: 0x72560 */
extern uint8 v_C62F;
extern uint8 v_CD18[];
extern uint8 v_E597, v_E598, v_E599, v_E59A, v_E59E;
extern uint16 w_CEAC[];
extern uint16 w_D01E[];
extern bit b_FD80_2, b_FD1C_0;
extern const uint8 c_52199[];            /* 0110C6: 0x52199 */
extern const uint16 *const c_5219A[];           /* 0110C6: 0x5219A */
extern const uint8 c_5215E[], c_52160, c_52161[], c_52167, c_52168[], c_5216C, c_5216D[], c_52174, c_52175[], c_52178;

void f_72DAA(void) /* 0110C6: 0x72DAA */
{
    uint8 n, i, mil;
    mil = n = 0;
    for (i = 0; i < v_C62F; i++) {
        if ((uint8)(c_52199[v_CD18[i] * 16] & 0x10)) {
            if ((uint8)(v_C632[v_CD18[i]].st & 4)) {
                n++;
#if SW_GEN >= 0x0110C6
                if (*c_5219A[v_CD18[i] * 8] & 0x8000)
#endif
                    mil |= v_C632[v_CD18[i]].st;
            }
        }
    }
    f_72560();
    for (i = 0; i < 3; i++)
        if (w_CEAC[i])
            n++;
    if ((uint8)(mil & 8) || b_FD80_2 || b_FD1C_0)
        v_E597 = 0x80 | n;
    else
        v_E597 = n;
    v_E598 = 7;
    v_E599 = 0x6D;
    v_E59A = 0;
    for (i = 0; i < c_52160; i++) {
        if (w_D01E[c_5215E[i] >> 4] & (1 << (uint8)(c_5215E[i] & 15))) {
            v_E59A |= 1;
            i = c_52160;
        }
    }
    for (i = 0; i < c_52167; i++) {
        if (w_D01E[c_52161[i] >> 4] & (1 << (uint8)(c_52161[i] & 15))) {
            v_E59A |= 0x20;
            i = c_52167;
        }
    }
    for (i = 0; i < c_5216C; i++) {
        if (w_D01E[c_52168[i] >> 4] & (1 << (uint8)(c_52168[i] & 15))) {
            v_E59A |= 0x40;
            i = c_5216C;
        }
    }
    for (i = 0; i < c_52174; i++) {
        if (w_D01E[c_5216D[i] >> 4] & (1 << (uint8)(c_5216D[i] & 15))) {
            v_E59A |= 4;
            i = c_52174;
        }
    }
    for (i = 0; i < c_52178; i++) {
        if (w_D01E[c_52175[i] >> 4] & (1 << (uint8)(c_52175[i] & 15))) {
            v_E59A |= 8;
            i = c_52178;
        }
    }
    v_E59E = 10;
}

/* OBD mode 06 four-frame reply with frame ids 1 to 4. */
extern uint16 w_CECA, w_CECC, w_CECE, w_CED0, w_CEEA, w_CEEC, w_CEEE, w_CEF0;

void f_73B9E(void) /* 0110C6: 0x73B9E */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        obd_tx_d0 = 1;
        obd_tx_d1 = w_CECA >> 8;
        obd_tx_d2 = w_CECA;
        obd_tx_d3 = w_CECE >> 8;
        obd_tx_d4 = w_CECE;
        obd_tx_more = 1;
        if (eol_test_mode == 2)
            obd_m06_frame++;
        else
            obd_m06_frame = 2;
        break;
    case 1:
        obd_tx_d0 = 2;
        obd_tx_d1 = w_CEEA >> 8;
        obd_tx_d2 = w_CEEA;
        obd_tx_d3 = w_CEEE >> 8;
        obd_tx_d4 = w_CEEE;
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 2:
        obd_tx_d0 = 3;
        obd_tx_d1 = w_CECC >> 8;
        obd_tx_d2 = w_CECC;
        obd_tx_d3 = w_CED0 >> 8;
        obd_tx_d4 = w_CED0;
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 3:
        obd_tx_d0 = 4;
        obd_tx_d1 = w_CEEC >> 8;
        obd_tx_d2 = w_CEEC;
        obd_tx_d3 = w_CEF0 >> 8;
        obd_tx_d4 = w_CEF0;
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

extern volatile uint8 obd_rx_tid;                 /* 0110C6: 0xE589 */

/* Mode 05 supported TIDs 01-20 reply. */
void obd_m05_tid_supp_01_20(void) /* 0110C6: 0x7373A */
{
    if (obd_rx_tid == 1 || (obd_rx_tid == 0x10 && eol_test_mode == 2)) {
        obd_tx_d1 = 0xFC;
        obd_tx_d2 = 0x80;
        obd_tx_d3 = 0;
        obd_tx_d4 = 1;
    } else {
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
    }
    obd_tx_len = 11;
}

/* Mode 05 supported TIDs 21-40 reply. */
void obd_m05_tid_supp_21_40(void) /* 0110C6: 0x73788 */
{
    if (obd_rx_tid == 1 || (obd_rx_tid == 0x10 && eol_test_mode == 2)) {
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 1;
    } else {
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
    }
    obd_tx_len = 11;
}

/* Mode 05 supported TIDs 41-60 reply. */
void obd_m05_tid_supp_41_60(void) /* 0110C6: 0x737CE */
{
    if (obd_rx_tid == 1 || (obd_rx_tid == 0x10 && eol_test_mode == 2)) {
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
    } else {
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
        obd_tx_d4 = 0;
    }
    obd_tx_len = 11;
}

/* Mode 05 reply: three values times 5, or 0xFF above 0x33; reply length 10. */
void obd_m05_reply_time_x5(uint16 a, uint16 b, uint16 c) /* 0110C6: 0x73840 */
{
    if (a <= 0x33) obd_tx_d1 = (uint8)(a * 5); else obd_tx_d1 = 0xFF;
    if (b <= 0x33) obd_tx_d2 = (uint8)(b * 5); else obd_tx_d2 = 0xFF;
    if (c <= 0x33) obd_tx_d3 = (uint8)(c * 5); else obd_tx_d3 = 0xFF;
    obd_tx_len = 10;
}

/* Mode 05 reply: three values halved, or 0xFF above 0x1FE; reply length 10. */
void obd_m05_reply_period_half(uint16 a, uint16 b, uint16 c) /* 0110C6: 0x7388A */
{
    if (a <= 0x1FE) obd_tx_d1 = (uint8)(a >> 1); else obd_tx_d1 = 0xFF;
    if (b <= 0x1FE) obd_tx_d2 = (uint8)(b >> 1); else obd_tx_d2 = 0xFF;
    if (c <= 0x1FE) obd_tx_d3 = (uint8)(c >> 1); else obd_tx_d3 = 0xFF;
    obd_tx_len = 10;
}

extern bit b_FD32_11, b_FD32_12;
extern uint8 *ds2_tx_ptr;                /* 0110C6: 0xF8A2 */
extern uint8 obd_tx_buf0;                /* 0110C6: 0xE592 */
extern uint8 obd_tx_left;                /* 0110C6: 0xE581 */
extern uint16 obd_tx_timer;              /* 0110C6: 0xF76C */
extern uint8 iso_tx_state;               /* 0110C6: 0xE57D */
extern uint8 iso_tx_phase;               /* 0110C6: 0xE57F */
extern bit S0TIC_FF6C_7, S0CON_FFB0_9, S0CON_FFB0_10;
extern volatile uint16 S0TBUF_FEB0;      /* 0110C6: 0xFEB0 */

#if SW_GEN < 0x0110AB
extern uint16 w25_E356;
#endif
/* Start transmitting the OBD reply buffer (counterpart of MS43 obd_tx_start). */
void obd_tx_start(void) /* 0110C6: 0x72484 */
{
    if (!b_FD32_11) {
        ds2_tx_ptr = &obd_tx_buf0;
        obd_tx_left = obd_tx_len - 1;
        obd_rx_cksum = *ds2_tx_ptr;
        iso_tx_state = 9;
#if SW_GEN >= 0x0110AB
        obd_tx_timer = 0;
#else
        w25_E356 = 0;
#endif
        b_FD32_12 = 0;
        iso_tx_phase = 1;
        S0TIC_FF6C_7 = 0;
        S0CON_FFB0_9 = 0;
        S0CON_FFB0_10 = 0;
        S0TBUF_FEB0 = *ds2_tx_ptr;
    }
}


extern bit b_FDA0_11;
extern uint8 key_deb_cnt;               /* 0110C6: 0xC3FD */
extern uint8 key_deb_off;               /* 0110C6: 0xC3FE */
extern uint8 key_deb_on;                /* 0110C6: 0xC3FF */
extern uint16 key_deb_state;            /* 0110C6: 0xCEA8 */

/* Count key input samples over a window of 10 and report the debounced state. */
uint16 hw_key_debounce_step(void) /* 0110C6: 0x724C8 */
{
    key_deb_cnt++;
    if (!b_FDA0_11)
        key_deb_off++;
    else
        key_deb_on++;
    if (key_deb_cnt < 10)
        return 0;
    if (key_deb_on > 5)
        key_deb_state = 1;
    else
        key_deb_state = 0;
    key_deb_cnt = 0;
    key_deb_off = 0;
    key_deb_on = 0;
    return 1;
}

extern const uint8 c_conf_eobd;          /* 0110C6: 0x4824E */

/* OBD PID MAF airflow encoder: saturating a * 7, big-endian 2-byte reply
 * (counterpart of MS43 obd_pid_reply_maf). */
void f_7311A(uint16 a) /* 0110C6: 0x7311A */
{
    if (a > 0x2492)
        a = 0xFFFF;
    else
        a *= 7;
    obd_tx_d0 = (uint8)(a >> 8);
    obd_tx_d1 = (uint8)a;
    obd_tx_len = 8;
}

/* OBD oxygen sensor voltage and short term fuel trim reply (counterpart of MS43
 * obd_pid_o2_sensor). */
void f_73198(uint16 arg1, uint16 arg2) /* 0110C6: 0x73198 */
{
    obd_tx_d0 = (uint8)arg1;
    if (arg2 == 0xFFFF)
        obd_tx_d1 = 0xFF;
    else
        obd_tx_d1 = add_u8_sat((uint8)(arg2 >> 9), 0x40);
    obd_tx_len = 8;
}

#if SW_GEN >= 0x0110AB
/* Mode 01 PID 20: supported PIDs [21..40] bitmask (counterpart of MS43
 * obd_m01_pid_supp_21_40). */
void f_731F6(void) /* 0110C6: 0x731F6 */
{
#if SW_GEN >= 0x0110C6
    if (c_conf_eobd == 1)
        obd_tx_d0 = 0x80;
    else
        obd_tx_d0 = 0;
#else
    obd_tx_d0 = 0;
#endif
    obd_tx_d1 = 0;
    obd_tx_d2 = 0;
    obd_tx_d3 = 1;
    obd_tx_len = 10;
}
#endif

/* Reply bytes a (and b, c) and the reply length: 8 when b and c are both 0,
 * else 10 (counterpart of MS43 obd_m05_reply_bytes). */
void f_73812(uint8 a, uint8 b, uint8 c) /* 0110C6: 0x73812 */
{
    obd_tx_d1 = a;
    if (b == 0 && c == 0) {
        obd_tx_len = 8;
        return;
    }
    obd_tx_d2 = b;
    obd_tx_d3 = c;
    obd_tx_len = 10;
}

/* OBD reply: oxygen sensor presence, 0x33 in end-of-line test mode 2 and
 * 3 otherwise (counterpart of MS43 obd_pid_reply_o2_present). */
void f_73178(void) /* 0110C6: 0x73178 */
{
    if (eol_test_mode == 2)
        obd_tx_d0 = 0x33;
    else
        obd_tx_d0 = 3;
    obd_tx_len = 7;
}

extern uint8 f_605EC(uint8 a, uint8 b);  /* 0110C6: 0x605EC */

/* OBD reply: scaled byte offset by 0x6C, then the high byte of the product
 * with 0xC0. */
void f_730F4(uint8 a) /* 0110C6: 0x730F4 */
{
    obd_tx_d0 = f_605EC(add_u8_sat(a, 0x6C), 0xC0);
    obd_tx_len = 7;
}

/* OBD reply: fuel trim, the top bits of a word plus 0x40 (counterpart of
 * MS43 obd_pid_reply_fuel_trim). */
void f_730B0(uint16 a) /* 0110C6: 0x730B0 */
{
    obd_tx_d0 = add_u8_sat((uint8)(a >> 9), 0x40);
    obd_tx_len = 7;
}

/* OBD reply: temperature, the high byte of the product with 0xC0, minus 8
 * (counterpart of MS43 obd_pid_reply_temp). */
void f_7308C(uint8 a) /* 0110C6: 0x7308C */
{
    obd_tx_d0 = sub_u8_sat(f_605EC(a, 0xC0), 8);
    obd_tx_len = 7;
}

extern uint8 obd_tx_bytes[];            /* 0110C6: 0xE596 */

/* Shift the reply bytes up by one and put a new first data byte in front
 * (counterpart of MS43 obd_reply_prepend_byte). */
void f_72640(uint16 v) /* 0110C6: 0x72640 */
{
    uint8 i;

    for (i = 6; i > 0; i--)
        obd_tx_bytes[i + 1] = obd_tx_bytes[i];
    obd_tx_d0 = (uint8)v;
    obd_tx_len++;
}


/* OBD mode 2 supported PIDs 01-20. A pending frame reports no PIDs;
 * otherwise the supported set depends on end-of-line test mode 2
 * (counterpart of MS43 obd_m02_pid_supp_01_20). */
void f_7323A(void) /* 0110C6: 0x7323A */
{
    if (obd_rx_tid == 0) {
        if (eol_test_mode == 2) {
            obd_tx_d0 = 0x7F;
            obd_tx_d1 = 0x98;
            obd_tx_d2 = 0;
            obd_tx_d3 = 0;
        } else {
            obd_tx_d0 = 0x7E;
            obd_tx_d1 = 0x18;
            obd_tx_d2 = 0;
            obd_tx_d3 = 0;
        }
    } else {
        obd_tx_d0 = 0;
        obd_tx_d1 = 0;
        obd_tx_d2 = 0;
        obd_tx_d3 = 0;
    }
    obd_tx_len = 10;
}

extern uint8 obd_tx_d0;                 /* 0110C6: 0xE597 */
extern uint8 obd_tx_len;                /* 0110C6: 0xE59E */
extern const uint8 c_482AF;

/* OBD reply: scale a word by a calibration divisor, saturating to 0xFF. */
void f_73060(uint16 a) /* 0110C6: 0x73060 */
{
    if ((uint8)(a >> 8) >= c_482AF)
        obd_tx_d0 = 0xFF;
    else
        obd_tx_d0 = a / c_482AF;
    obd_tx_len = 7;
}

#if SW_GEN >= 0x0110AB
extern uint16 w_CEB6, w_CEB8, w_CEBA, w_CEBC, w_CEBE, w_CEC0, w_CEC2, w_CEC4;
extern uint16 w_CED6, w_CED8, w_CEDA, w_CEDC, w_CEDE, w_CEE0, w_CEE2, w_CEE4;

#define OBD_FRAME(code, a, b) \
    obd_tx_d0 = code; \
    obd_tx_d1 = (a) >> 8; \
    obd_tx_d2 = (a); \
    obd_tx_d3 = (b) >> 8; \
    obd_tx_d4 = (b)

/* Build the next stored-word reply frame (counterpart of MS43 obd_m06_tid05_reply). */
void f_739BA(void) /* 0110C6: 0x739BA */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        OBD_FRAME(1, w_CEB6, w_CEBE);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 1:
        OBD_FRAME(2, w_CEB8, w_CEC0);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 2:
        OBD_FRAME(3, w_CEBA, w_CEC2);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 3:
        OBD_FRAME(4, w_CEBC, w_CEC4);
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 4:
        OBD_FRAME(5, w_CED6, w_CEDE);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 5:
        OBD_FRAME(6, w_CED8, w_CEE0);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 6:
        OBD_FRAME(7, w_CEDA, w_CEE2);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 7:
        OBD_FRAME(8, w_CEDC, w_CEE4);
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}
#endif

/* Select the four reply bytes from one of two calibration groups. */
extern uint8 v_E597, v_E598, v_E599, v_E59A, v_E59B, v_E59E;
extern bit b_FD20_2, b_FD20_3, b_FD20_4, b_FD20_5, b_FD20_6, b_FD20_7, b_FD20_8, b_FD20_9;
extern const uint8 c_4824F, c_48250, c_48251, c_48252;
extern const uint8 c_48253, c_48254, c_48255, c_48256;

void f_74200(void) /* 0110C6: 0x74200 */
{
    v_E597 = 1;
    if (b_FD20_4 && b_FD20_2 && b_FD20_3 && b_FD20_5) {
        if (b_FD20_8 || b_FD20_6 || b_FD20_7 || b_FD20_9) {
            v_E598 = c_48253;
            v_E599 = c_48254;
            v_E59A = c_48255;
            v_E59B = c_48256;
        } else {
            v_E598 = c_4824F;
            v_E599 = c_48250;
            v_E59A = c_48251;
            v_E59B = c_48252;
        }
    } else {
        v_E598 = c_4824F;
        v_E599 = c_48250;
        v_E59A = c_48251;
        v_E59B = c_48252;
    }
    v_E59E = 11;
}

/* Report the stored fault code selected by v_C245 as two reply bytes. */
extern uint8 v_C245, v_E597, v_E598, v_E59E, v_E57E;
extern bit b_FD80_4;
extern const uint16 *const c_5219A[];

void f_72F9E(void) /* 0110C6: 0x72F9E */
{
    if (v_C245 != 0xFF) {
        if (b_FD80_4) {
            #if SW_GEN >= 0x0110C6
            v_E597 = (uint8)((*c_5219A[v_C245 * 8] & 0x7FFF) >> 8);
#else
            v_E597 = (uint8)(*c_5219A[v_C245 * 8] >> 8);
#endif
            v_E598 = (uint8)*c_5219A[v_C245 * 8];
        } else {
            v_E597 = 0;
            v_E598 = 0;
        }
        v_E59E = 8;
    } else
        v_E57E = 2;
}

extern uint8 f_603AA(uint16 a, uint16 b);
extern uint8 v_E597, v_E59E;

void f_73144(uint16 a) /* 0110C6: 0x73144 */
{
    v_E597 = f_603AA(a, 0xB333);
    v_E59E = 7;
}

extern uint16 w_CEAA, w_F990;
extern uint8 v_C3FC, v_C400, key_deb_off, key_deb_on, key_deb_cnt;
extern bit b_FD32_9, b_FD32_10, b_FD32_11, b_FD32_12, b_FDA0_11;
extern void f_22A7C(void);
extern void f_1C548(void);
extern void f_75BE6(void);
extern uint16 f_724C8(void);

/* Key sequence state machine: start, shift in key bits, then check the
 * collected word and start the response. */
void f_7239E(void) /* 0110C6: 0x7239E */
{
    switch (v_C400) {
    case 0:
        if (b_FDA0_11)
            return;
        key_deb_off = 1;
        key_deb_on = 0;
        key_deb_cnt = 1;
        w_CEAA = 0;
        v_C400 = 1;
        return;
    case 1:
        if (f_724C8() != 1)
            return;
        if (key_deb_state == 1) {
            v_C400 = 0;
            return;
        }
        w_CEAA = (w_CEAA | key_deb_state) << 1;
        v_C3FC = 1;
        v_C400 = 2;
        return;
    case 2:
        if (f_724C8() != 1)
            return;
        w_CEAA |= key_deb_state;
        v_C3FC++;
        if (v_C3FC < 10) {
            w_CEAA = w_CEAA << 1;
            return;
        }
        if (w_CEAA == 0x0199) {
            f_22A7C();
            f_1C548();
            iso_tx_state = 3;
            iso_tx_phase = 1;
            b_FD32_11 = 0;
            b_FD32_12 = 0;
            b_FD32_9 = 0;
            b_FD32_10 = 1;
            f_75BE6();
            w_F990 = 9;
            v_C400 = 0;
            return;
        }
        v_C400 = 0;
    }
}

#if SW_GEN < 0x0110AB
extern volatile uint8 v25_FF1C, v25_FF1E;
extern uint8 v25_CE7C, v25_CEF4, v25_CEB8, v25_CE88, v25_CF30, v25_CF00;
extern uint8 v25_D188, v25_D194, v25_D350, v25_D344, v25_D338, v25_CAAA;
extern uint16 w25_E248, w25_E31A, w25_E1F6, w25_E1F4, w25_E1FA, w25_E1F8;
extern uint16 w25_E2C8, w25_E2C6, w25_E2CC, w25_E2CA, w25_E1E8, w25_E2BA;
extern uint16 w25_C406, w25_C99C, w25_C99A, w25_C99E, w25_C9A2, w25_C9A0;
extern const uint16 c25_484A2, c25_484BC, c25_484BA, c25_484BE, c25_484C0;
extern const uint16 c25_4840E, c25_484E0, c25_484EE, c25_48424, c25_48422, c25_48420, c25_48426;
extern const uint8 c25_4817B;
extern bit b25_FD1A_0, b25_FD1A_1;
extern uint16 f_60220(uint16 a, uint16 b);

#define OBD25_MIN(cid, cond, a, b) \
    obd_tx_d0 = cid; \
    if (cond) { \
        obd_tx_d1 = (a) >> 8; obd_tx_d2 = (a); \
        obd_tx_d3 = (b) >> 8; obd_tx_d4 = (b); \
    } else { \
        obd_tx_d1 = v25_FF1C; obd_tx_d2 = v25_FF1C; \
        obd_tx_d3 = v25_FF1E; obd_tx_d4 = v25_FF1E; \
    }

#define OBD25_MAX(cid, cond, a, b) \
    obd_tx_d0 = cid; \
    if (cond) { \
        obd_tx_d1 = (a) >> 8; obd_tx_d2 = (a); \
        obd_tx_d3 = (b) >> 8; obd_tx_d4 = (b); \
    } else { \
        obd_tx_d1 = v25_FF1E; obd_tx_d2 = v25_FF1E; \
        obd_tx_d3 = v25_FF1C; obd_tx_d4 = v25_FF1C; \
    }

void f_3C240(void) /* 011025: 0x3C240 */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        OBD25_MIN(1, (v25_CE7C & 0x20) == 0x20, w25_E248, c25_484A2);
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 1:
        OBD25_MIN(2, (v25_CEF4 & 0x20) == 0x20, w25_E31A, c25_484A2);
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

void f_739BA(void) /* 0110C6: 0x739BA */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        OBD25_MIN(1, (v25_CEB8 & 0x20) == 0x20, w25_E1F6, c25_484BC);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 1:
        OBD25_MIN(2, (v25_CEB8 & 0x20) == 0x20, w25_E1F4, c25_484BA);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 2:
        OBD25_MIN(3, (v25_CE88 & 0x20) == 0x20, w25_E1FA, c25_484BE);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 3:
        OBD25_MIN(4, (v25_CE88 & 0x20) == 0x20, w25_E1F8, c25_484C0);
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 4:
        OBD25_MIN(5, (v25_CF30 & 0x20) == 0x20, w25_E2C8, c25_484BC);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 5:
        OBD25_MIN(6, (v25_CF30 & 0x20) == 0x20, w25_E2C6, c25_484BA);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 6:
        OBD25_MIN(7, (v25_CF00 & 0x20) == 0x20, w25_E2CC, c25_484BE);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 7:
        OBD25_MIN(8, (v25_CF00 & 0x20) == 0x20, w25_E2CA, c25_484C0);
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

void f_3C69A(void) /* 011025: 0x3C69A */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        OBD25_MAX(0x85, b25_FD1A_0 && (v25_D188 & 0x20) == 0x20, w25_E1E8, c25_4840E);
        if (eol_test_mode == 2) {
            obd_tx_more = 1;
            obd_m06_frame++;
        } else
            obd_tx_more = 0;
        break;
    case 1:
        OBD25_MAX(0x86, b25_FD1A_1 && (v25_D194 & 0x20) == 0x20, w25_E2BA, c25_4840E);
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

void f_3C796(void) /* 011025: 0x3C796 */
{
    if (obd_tx_more == 0)
        obd_m06_frame = 0;
    switch (obd_m06_frame) {
    case 0:
        OBD25_MAX(0x81, (v25_D350 & 0x20) == 0x20, w25_C406, c25_484E0);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 1:
        obd_tx_d0 = 0x82;
        if ((v25_D350 & 0x20) == 0x20) {
            obd_tx_d1 = 0;
            obd_tx_d2 = v25_CAAA;
            obd_tx_d3 = 0;
            obd_tx_d4 = c25_4817B;
        } else {
            obd_tx_d1 = v25_FF1E; obd_tx_d2 = v25_FF1E;
            obd_tx_d3 = v25_FF1C; obd_tx_d4 = v25_FF1C;
        }
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 2:
        OBD25_MIN(3, (v25_D350 & 0x20) == 0x20, w25_C99C, f_60220(w25_C99A, c25_484EE));
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 3:
        OBD25_MAX(0x84, (v25_D344 & 0x20) == 0x20, w25_C99E, c25_48424);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 4:
        OBD25_MAX(0x85, (v25_D344 & 0x20) == 0x20, w25_C9A2, c25_48422);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 5:
        OBD25_MAX(0x86, (v25_D338 & 0x20) == 0x20, w25_C9A2, c25_48420);
        obd_tx_more = 1;
        obd_m06_frame++;
        break;
    case 6:
        OBD25_MIN(7, (v25_D344 & 0x20) == 0x20, w25_C9A0, c25_48426);
        obd_tx_more = 0;
        break;
    }
    obd_tx_len = 11;
}

struct dtc25_ram {
    uint8 b0;
    uint8 pad[11];
};
struct dtc25_rom {
    uint16 w0;
    uint16 w2;
    uint16 w4;
    uint8 pad[10];
};
extern uint8 v25_D4FD, v25_E3BF, v25_E3C0, v25_E3C6;
extern volatile uint8 v25_E3A8;
extern bit b25_FD5E_4;
extern struct dtc25_ram s25_CD2E[];
extern const struct dtc25_rom c25_52156[];

void f_3BD36(void) /* 0110C6: 0x3BD36 */
{
    if (v25_D4FD != 0xFF) {
        if (b25_FD5E_4) {
            if (s25_CD2E[v25_D4FD].b0 & 1) {
                v25_E3BF = (uint8)(c25_52156[v25_D4FD].w0 >> 8);
                v25_E3C0 = (uint8)c25_52156[v25_D4FD].w0;
            } else if (s25_CD2E[v25_D4FD].b0 & 2) {
                v25_E3BF = (uint8)(c25_52156[v25_D4FD].w2 >> 8);
                v25_E3C0 = (uint8)c25_52156[v25_D4FD].w2;
            } else {
                v25_E3BF = (uint8)(c25_52156[v25_D4FD].w4 >> 8);
                v25_E3C0 = (uint8)c25_52156[v25_D4FD].w4;
            }
        } else {
            v25_E3BF = 0;
            v25_E3C0 = 0;
        }
        v25_E3C6 = 8;
    } else {
        v25_E3A8 = 2;
    }
}

extern uint8  v25_E3A7, v25_E3AA, v25_E3AB;
extern volatile uint8 v25_E3A9;
extern uint8  v25_CABE, v25_CABF, v25_CAC0, v25_CAC1;
extern uint16 w25_C9DC, w25_C9DE, w25_E400, w25_FB5E;
extern uint8 *p25_F8A2;
extern volatile uint16 S0TBUF_FEB0;
extern bit    b25_FD26_9, b25_FD26_10, b25_FD26_11, b25_FD26_12, b25_FD92_11;
extern uint16 f_3B244(void); /* 0110C6: 0x724C8 */
extern void   f_3B200(void); /* 0110C6: 0x72484 */
extern void   f_3B288(void); /* 0110C6: 0x7250C */
extern void   f_3DE62(void); /* 0110C6: 0x75BA8 */
extern void   f_3DE78(void); /* 0110C6: 0x75BBE */
extern void   f_3DEA0(void); /* 0110C6: 0x75BE6 */

void f_3B1E8(void) /* 0110C6: 0x3B1E8 */
{
    v25_E3A7 = 0;
    b25_FD26_10 = 0;
    w25_FB5E = 2;
    b25_FD26_11 = 1;
    f_3DE62();
    f_3DE78();
}

void f_3AFC4(void) /* 0110C6: 0x3AFC4 */
{
    switch (v25_E3A7) {
    case 0:
        if (!b25_FD92_11) {
            v25_CAC0 = 1;
            v25_CAC1 = 0;
            v25_CABF = 1;
            w25_C9DE = 0;
            v25_E3A7 = 1;
        }
        w25_E400 = 2;
        break;
    case 1:
        if (f_3B244() == 1) {
            if (w25_C9DC != 1) {
                w25_C9DE = (w25_C9DE | w25_C9DC) << 1;
                v25_CABE = 1;
                v25_E3A7 = 2;
            } else {
                v25_E3A7 = 0;
            }
        }
        w25_E400 = 2;
        break;
    case 2:
        if (f_3B244() == 1) {
            w25_C9DE |= w25_C9DC;
            v25_CABE++;
            if (v25_CABE < 10) {
                w25_C9DE = w25_C9DE << 1;
                w25_E400 = 2;
                return;
            }
            if (w25_C9DE == 0x0199) {
                b25_FD26_10 = 1;
                f_3DEA0();
                w25_E400 = 9;
                v25_E3A7 = 3;
                v25_E3A9 = 1;
                return;
            }
            v25_E3A7 = 0;
            w25_E400 = 2;
            return;
        }
        w25_E400 = 2;
        break;
    case 3:
        if (v25_E3A9 == 1) {
            S0TBUF_FEB0 = 0x0055;
            v25_E3A9 = 3;
        }
        break;
    case 4:
        if (v25_E3A9 == 1) {
            S0TBUF_FEB0 = 0x0008;
        } else {
            f_3B1E8();
        }
        break;
    case 5:
        if (v25_E3A9 == 1) {
            S0TBUF_FEB0 = 0x0008;
        } else {
            f_3B1E8();
        }
        break;
    case 6:
        f_3B1E8();
        break;
    case 7:
        if (v25_E3A9 == 1) {
            S0TBUF_FEB0 = 0xFFCC;
        } else {
            f_3B1E8();
        }
        break;
    case 8:
        v25_E3A8 = 0;
        f_3B288();
        b25_FD26_9 = 0;
        if (v25_E3A8 != 2) {
            if (v25_E3A9 == 1 && !b25_FD26_11) {
                f_3B200();
            } else {
                v25_E3A7 = 9;
                w25_E400 = 4;
            }
        } else {
            v25_E3A9 = 2;
            v25_E3A7 = 10;
            w25_E400 = 500;
        }
        break;
    case 9:
        if (b25_FD26_12) {
            b25_FD26_12 = 0;
            f_3B288();
            if (v25_E3A8 != 2) {
                f_3B200();
            } else {
                v25_E3A9 = 2;
                v25_E3A7 = 10;
                w25_E400 = 500;
            }
        } else if (v25_E3A9 == 1) {
            if (v25_E3AB > 1) {
                v25_E3AA += *p25_F8A2;
                S0TBUF_FEB0 = *p25_F8A2;
            } else {
                *p25_F8A2 = v25_E3AA;
                S0TBUF_FEB0 = v25_E3AA;
            }
            v25_E3AB--;
        } else {
            f_3B200();
        }
        break;
    case 10:
        f_3B1E8();
        break;
    }
}

extern uint8 v25_E3C1, v25_E3C2;
void f_3BFBC(void) /* 0110C6: f_3BFBC */
{
    v25_E3BF = 0;
    v25_E3C0 = 0;
    v25_E3C1 = 0;
    v25_E3C2 = 1;
    v25_E3C6 = 10;
}
#endif
