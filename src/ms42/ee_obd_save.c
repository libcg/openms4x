/*
 * ee_obd_save.c - MS42 EEPROM OBD readiness & freeze-frame load/save (f_3AE68, f_3B268)
 */
#include "ms42.h"

#if SW_GEN >= 0x0110C6
#define EE_BASE     0x12E
#define EE_W_CNT    10
#define EE_W_BYTES  0x14
#define EE_CRC_LEN  0xBE
#define EE_CRC_IDX  0xF6
#define EE_CRC_OFF  0x1EC
#define EE_OFF(x)   (x)
#elif SW_GEN >= 0x0110AB
#define EE_BASE     0x12E
#define EE_W_CNT    9
#define EE_W_BYTES  0x12
#define EE_CRC_LEN  0xBA
#define EE_CRC_IDX  0xF4
#define EE_CRC_OFF  0x1E8
#define EE_OFF(x)   ((x) - 2)
#else
#define EE_BASE     0x136
#define EE_W_CNT    9
#define EE_W_BYTES  0x12
#define EE_CRC_LEN  0x72
#define EE_CRC_IDX  0xD4
#define EE_CRC_OFF  0x1A8
#endif

struct obd_slot {
    uint8 b0, b1, b2, b3, b4, b5;
};

#if SW_GEN >= 0x0110AB
struct fault_cfg {
    uint8 b0;
    uint8 b1;
    uint8 pad[14];
};
#endif

extern far_uint8 *fv_0F94A;

extern uint16 w_D00A[], w_CF16, w_F968;
extern volatile uint16 w_FD80;
extern uint8  v_C21D[], v_C224, v_C22C[], v_C245, v_C62F, v_CD18[], v_F968;
extern struct obd_slot s_C248[], s_C26C[], s_C290[], s_C2B4[];
#if SW_GEN >= 0x0110AB
extern const struct fault_cfg c_52198[];
#endif

extern bit b_FD18_8, b_FD18_10, b_FD80_4;

extern uint8  f_3BB70(uint8 code);
extern void   f_3B878(void);
extern uint16 crc16_far(const far_uint8 *p, uint16 len);    /* 0110C6: 0x75DB2 */
extern void   f_75DD0(huge_uint8 *dst, const void *src, uint16 len);

/* Load OBD readiness bitmasks, active freeze-frame slots, and status block
 * from the current EEPROM record if valid and CRC16 matches; else reset. */
void f_3AE68(void) /* 0110C6: 0x3AE68 */
{
    const far_uint8 *src;
    uint8 *dst;
    uint8  j;
#if SW_GEN >= 0x0110C6
    auto uint8  idx;
    auto uint16 i;
#else
    auto uint16 i;
    auto uint8  idx;
#endif

    if (b_FD18_8 && !b_FD18_10 &&
        ((const far_uint16 *)fv_0F94A)[EE_CRC_IDX] ==
            crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + EE_BASE), EE_CRC_LEN)) {
        i = 0;
        do {
            w_D00A[i] = *(const far_uint16 *)(fv_0F94A + EE_BASE + i * 2);
            i++;
        } while (i < EE_W_CNT);

        i = 0;
        do {
#if SW_GEN >= 0x0110AB
            v_C21D[i] = *(const far_uint8 *)(fv_0F94A + EE_OFF(0x142) + i);
#else
            v_C21D[i] = *(const far_uint8 *)(fv_0F94A + 0x148 + i);
#endif
            i++;
        } while (i < 6);

        for (i = 0; i < v_C62F; i++) {
            idx = f_3BB70(v_CD18[i]);
#if SW_GEN >= 0x0110AB
            if (c_52198[v_CD18[i]].b1 & 0x20) {
                if (idx < 6) {
                    if ((fv_0F94A + EE_OFF(0x14C))[idx * 6] & 0x40) {
                        dst = (uint8 *)s_C248 + idx * 6;
                        src = fv_0F94A + EE_OFF(0x148) + idx * 6;
                        j = 0;
                        do {
                            *dst = *src;
                            dst++;
                            src++;
                            j++;
                        } while (j < 6);
                    }
                    if ((fv_0F94A + EE_OFF(0x170))[idx * 6] & 0x40) {
                        dst = (uint8 *)s_C26C + idx * 6;
                        src = fv_0F94A + EE_OFF(0x16C) + idx * 6;
                        j = 0;
                        do {
                            *dst = *src;
                            dst++;
                            src++;
                            j++;
                        } while (j < 6);
                    }
                    if ((fv_0F94A + EE_OFF(0x194))[idx * 6] & 0x40) {
                        dst = (uint8 *)s_C290 + idx * 6;
                        src = fv_0F94A + EE_OFF(0x190) + idx * 6;
                        j = 0;
                        do {
                            *dst = *src;
                            dst++;
                            src++;
                            j++;
                        } while (j < 6);
                    }
                }
            } else if (c_52198[v_CD18[i]].b1 & 0x40) {
                idx = idx - 6;
                if (idx < 4) {
                    if ((fv_0F94A + EE_OFF(0x1B8))[idx * 6] & 0x40) {
                        dst = (uint8 *)s_C2B4 + idx * 6;
                        src = fv_0F94A + EE_OFF(0x1B4) + idx * 6;
                        j = 0;
                        do {
                            *dst = *src;
                            dst++;
                            src++;
                            j++;
                        } while (j < 6);
                    }
                }
            }
#if SW_GEN < 0x0110C6
            if ((fv_0F94A[0x1E5] & 0x10) &&
                (fv_0F94A[0x1E3] == v_CD18[i] || fv_0F94A[0x1E3] == 0xFF)) {
                dst = v_C22C;
                src = fv_0F94A + 0x1CA;
                j = 0;
                do {
                    *dst = *src;
                    dst++;
                    src++;
                    j++;
                } while ((sint16)j < 0x1B);
            }
            w_FD80 |= (uint16)(fv_0F94A[0x1E5] & 0x70);
#endif
#else
            if (idx != 0xFF) {
                if ((fv_0F94A + 0x152)[idx * 6] != 0) {
                    dst = (uint8 *)s_C248 + idx * 6;
                    src = fv_0F94A + 0x14E + idx * 6;
                    j = 0;
                    do {
                        *dst = *src;
                        dst++;
                        src++;
                        j++;
                    } while (j < 6);
                }
            }
            if ((fv_0F94A[0x1A6] & 0x10) &&
                (v_CD18[i] == fv_0F94A[0x1A3] || fv_0F94A[0x1A3] == 0xFF)) {
                dst = v_C22C;
                src = fv_0F94A + 0x18A;
                j = 0;
                do {
                    *dst = *src;
                    dst++;
                    src++;
                    j++;
                } while (j < 0x1C);
            }
#endif
        }

#if SW_GEN >= 0x0110C6
        if (fv_0F94A[0x1E7] & 0x10) {
            idx = 0;
            if (fv_0F94A[0x1E5] == 0xFF) {
                idx = 1;
            } else {
                for (i = 0; i < v_C62F; i++) {
                    if (fv_0F94A[0x1E5] == v_CD18[i])
                        idx = 1;
                }
            }
            if (idx != 0) {
                dst = v_C22C;
                src = fv_0F94A + 0x1CC;
                j = 0;
                do {
                    *dst = *src;
                    dst++;
                    src++;
                    j++;
                } while ((sint16)j < 0x1B);
                w_FD80 |= (uint16)(fv_0F94A[0x1E7] & 0x70);
            }
        }

        w_CF16 = ((const far_uint16 *)fv_0F94A)[0xF4];
        v_C224 = fv_0F94A[0x1EA];
#elif SW_GEN >= 0x0110AB
        v_C224 = fv_0F94A[0x1E6];
#else
        w_FD80 |= (uint16)(fv_0F94A[0x1A6] & 0x70);
        v_C224 = fv_0F94A[0x1A7];
#endif
    } else {
        f_3B878();
    }
}

/* Persist OBD readiness bitmasks, active freeze-frame slots, and status block
 * to the current EEPROM record, followed by its CRC16. */
void f_3B268(void) /* 0110C6: 0x3B268 */
{
    uint8  idx;
    uint8  i;
    uint8  j;
    uint8 *p;

    f_75DD0((huge_uint8 *)(fv_0F94A + EE_BASE), w_D00A, EE_W_BYTES);
#if SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x142)), v_C21D, 6);

    for (i = 0; i < fv_0F94A[0x84]; i++) {
        idx = f_3BB70((fv_0F94A + 0x85)[i]);
        if (c_52198[(fv_0F94A + 0x85)[i]].b1 & 0x20) {
            if (idx < 6) {
                if ((uint8)(s_C248[idx].b4 & 0x40) == 0) {
                    p = (uint8 *)s_C248 + idx * 6;
                    j = 0;
                    do {
                        *p = 0;
                        p++;
                        j++;
                    } while (j < 6);
                }
                f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x148) + idx * 6), (uint8 *)s_C248 + idx * 6, 6);
                if ((uint8)(s_C26C[idx].b4 & 0x40) == 0) {
                    p = (uint8 *)s_C26C + idx * 6;
                    j = 0;
                    do {
                        *p = 0;
                        p++;
                        j++;
                    } while (j < 6);
                }
                f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x16C) + idx * 6), (uint8 *)s_C26C + idx * 6, 6);
                if ((uint8)(s_C290[idx].b4 & 0x40) == 0) {
                    p = (uint8 *)s_C290 + idx * 6;
                    j = 0;
                    do {
                        *p = 0;
                        p++;
                        j++;
                    } while (j < 6);
                }
                f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x190) + idx * 6), (uint8 *)s_C290 + idx * 6, 6);
            }
        } else if (c_52198[(fv_0F94A + 0x85)[i]].b1 & 0x40) {
            idx -= 6;
            if (idx < 4) {
                if ((uint8)(s_C2B4[idx].b4 & 0x40) == 0) {
                    p = (uint8 *)s_C2B4 + idx * 6;
                    j = 0;
                    do {
                        *p = 0;
                        p++;
                        j++;
                    } while (j < 6);
                }
                f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x1B4) + idx * 6), (uint8 *)s_C2B4 + idx * 6, 6);
            }
        }
    }
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x148), v_C21D, 6);

    for (i = 0; i < fv_0F94A[0x82]; i++) {
        idx = f_3BB70((fv_0F94A + 0x83)[i]);
        if (idx != 0xFF) {
            if (s_C248[idx].b4 == 0) {
                p = (uint8 *)s_C248 + idx * 6;
                j = 0;
                do {
                    *p = 0;
                    p++;
                    j++;
                } while (j < 6);
            }
            f_75DD0((huge_uint8 *)(fv_0F94A + 0x14E + idx * 6), (uint8 *)s_C248 + idx * 6, 6);
        }
    }
#endif

    idx = 0;
#if SW_GEN >= 0x0110C6
    if (b_FD80_4) {
        if (v_C245 != 0xFF) {
            for (i = 0; i < fv_0F94A[0x84]; i++) {
                if ((fv_0F94A + 0x85)[i] == v_C245)
                    idx = 1;
            }
        } else {
            idx = 1;
        }
    }
#elif SW_GEN >= 0x0110AB
    for (i = 0; i < fv_0F94A[0x84]; i++) {
        if (b_FD80_4 && ((fv_0F94A + 0x85)[i] == v_C245 || v_C245 == 0xFF))
            idx = 1;
    }
#else
    for (i = 0; i < fv_0F94A[0x82]; i++) {
        if (b_FD80_4 && ((fv_0F94A + 0x83)[i] == v_C245 || v_C245 == 0xFF))
            idx = 1;
    }
#endif

    if (idx != 0) {
        v_F968 = (uint8)(uint16)(w_FD80 & 0x0070U);
    } else {
        p = v_C22C;
        i = 0;
        do {
            *p = 0;
            p++;
            i++;
        } while (i < 0x1C);
        ((uint8 *)&w_F968)[0] = 0;
    }

#if SW_GEN >= 0x0110AB
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x1CC)), v_C22C, 0x1B);
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_OFF(0x1E7)), &v_F968, 1);
#if SW_GEN >= 0x0110C6
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1E8), &w_CF16, 2);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1EA), &v_C224, 1);
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1E6), &v_C224, 1);
#endif
#else
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x18A), v_C22C, 0x1C);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1A6), &v_F968, 1);
    f_75DD0((huge_uint8 *)(fv_0F94A + 0x1A7), &v_C224, 1);
#endif
    w_F968 = crc16_far((const far_uint8 *)(uint32)(huge_uint8 *)(fv_0F94A + EE_BASE), EE_CRC_LEN);
    f_75DD0((huge_uint8 *)(fv_0F94A + EE_CRC_OFF), &w_F968, 2);
}
