/* fault_entry_flags.c - fault-entry flag updates for the environment tables. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"
#include "fltrep.h"

struct s6 { uint8 x0; uint8 x1; uint8 x2; uint8 x3; uint8 f4; uint8 f5; };
extern struct s12b v_C63C[FAULT_RECORDS];
extern struct s6 v_s6_arr_C248[], v_s6_arr_C26C[], v_s6_arr_C290[], v_s6_arr_C2B4[];
#if SW_GEN < 0x0110AB
extern bit b25_FD5E_3;
extern const uint8 v25_C34C, v25_C34D, v25_C34E, v25_C34F;
extern uint8 v25_C350[];
extern const uint8 c_52198[];
#endif

void fault_entry_flags_a(uint8 k) /* 0110C6: 0x3C8D0 */
{
#if SW_GEN >= 0x0110AB
    uint8 f;
    uint8 j;
    uint8 b;
    uint8 c;
    if (fmon_obd_cycle_en) {
        if ((j = fmem_env_slot_find(k)) < 6) {
            f = v_s6_arr_C248[j].f4;
            b = v_s6_arr_C26C[j].f4;
            c = v_s6_arr_C290[j].f4;
            if (!(mis_a_obd_ctr < 3 && !(uint8)(0x40 & f) && (!(uint8)(b & 0x40) || (uint8)(b & 0x10)) &&
                  (!(uint8)(c & 0x40) || (uint8)(c & 0x10)))) {
                if (!(f & 0x10)) {
                    v_C24C[j * 6] |= 0x30;
                    i_FD82 = v_C63C[k].a;
                    b_FD82_4 = 1;
                    fmon_entry_latch = 1;
                    n_3CECC((uint8 *)(v_s6_arr_C248 + j), mis_a_window_limits);
                    f = v_s6_arr_C248[j].f4;
                    if (b_FD1C_6)
                        b_FD82_7 = 1;
                    if ((f & 3) != 3) {
                        if (((uint8)(b & 0x40) && !(uint8)(b & 0x10)) || ((uint8)(c & 0x40) && !(uint8)(c & 0x10)))
                            f |= (3 & f) + 1;
                        f |= (3 & f) + 1;
                        if ((sint16)(i_FD82 & 3) < (f & 3))
                            i_FD82 = (i_FD82 & 0xFFFC) | (f & 3);
                        if ((f & 3) == 3) {
                            f |= 0x0C;
                            b_FD82_2 = 1;
                            b_FD82_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_C248[j].f4 = f;
                    }
                    v_C63C[k].a = (uint8)i_FD82;
                }
            }
        }
    }
#else
    struct s6 *p;
    uint8 j;
    i_FD82 = v_C63C[k].a;
    j = fmem_env_slot_find(k);
    if (j != 0xFF) {
        p = v_s6_arr_C248 + j;
        if (p->x2 == 0 || !b_FD82_2) {
            p->x2 = v25_C34E;
            p->x0 = v25_C34C;
            p->x3 = v25_C34F;
            p->x1 = v25_C34D;
        }
        i_FD82 |= 0x3F;
        if (b_FD1C_6)
            i_FD82 |= 0x80;
        if (b25_FD5E_3)
            v_C24C[j * 6] |= 0x20;
        else
            v_C24C[j * 6] |= 0x10;
        fmon_capture_env(k);
        v_C63C[k].a = (uint8)i_FD82;
    }
#endif
}

void fault_entry_flags_b(uint8 k) /* 0110C6: 0x3CA62 */
{
#if SW_GEN >= 0x0110AB
    uint8 j;
    uint8 f;
    uint8 g;
    if (fmon_obd_cycle_en) {
        if ((j = fmem_env_slot_find(k)) < 6) {
            if (!lv_er_carb_b4) {
                if (!((f = v_s6_arr_C26C[j].f4) & 0x10)) {
                    v_C270[j * 6] |= 0x30;
                    i_FD82 = v_C63C[k].a;
                    b_FD82_4 = 1;
                    fmon_entry_latch = 1;
                    n_3CECC((uint8 *)(v_s6_arr_C26C + j), mis_b_window_limits);
                    f = v_s6_arr_C26C[j].f4;
                    if (b_FD1C_6)
                        b_FD82_7 = 1;
                    if ((f & 3) != 3) {
                        f |= (3 & f) + 1;
                        if ((sint16)(i_FD82 & 3) < (f & 3))
                            i_FD82 = (i_FD82 & 0xFFFC) | (f & 3);
                        if ((f & 3) == 3) {
                            f |= 0x0C;
                            b_FD82_2 = 1;
                            b_FD82_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_C26C[j].f4 = f;
                    }
                    v_C63C[k].a = (uint8)i_FD82;
                }
            } else if (mis_b4_obd_ctr >= 4) {
                if (!((g = v_s6_arr_C290[j].f4) & 0x10)) {
                    v_C294[j * 6] |= 0x30;
                    i_FD82 = v_C63C[k].a;
                    b_FD82_4 = 1;
                    fmon_entry_latch = 1;
                    n_3CECC((uint8 *)(v_s6_arr_C290 + j), mis_b_window_limits);
                    g = v_s6_arr_C290[j].f4;
                    if (b_FD1C_6)
                        b_FD82_7 = 1;
                    if ((g & 3) != 3) {
                        g |= (g & 3) + 1;
                        if ((sint16)(i_FD82 & 3) < (g & 3))
                            i_FD82 = (i_FD82 & 0xFFFC) | (g & 3);
                        if ((g & 3) == 3) {
                            g |= 0x0C;
                            b_FD82_2 = 1;
                            b_FD82_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_C290[j].f4 = g;
                    }
                    v_C63C[k].a = (uint8)i_FD82;
                }
            }
        }
    }
#else
    uint8 j;
    i_FD82 = v_C63C[k].a;
    if (fmon_entry_latch) {
        j = fmem_env_slot_find(k);
        if (j != 0xFF) {
            if (c_52198[k * 16 + 1] & 0x20)
                n_3CECC(j, v25_C350);
            else
                n_3CECC(j, v_u8_arr_E1D4);
            if (!b_FD82_4) {
                i_FD82 |= 0x10;
                if (v_C24C[j * 6] & 2) {
                    i_FD82 = (i_FD82 & 0xFFFC) | 1;
                    v_s6_arr_C248[j].f5 = 0x50;
                } else if ((i_FD82 & 3) == 3) {
                    if (b_FD1C_6)
                        i_FD82 |= 0x80;
                } else {
                    i_FD82 = ((i_FD82 & 3) + 1) | i_FD82;
                    if ((i_FD82 & 3) == 3) {
                        i_FD82 |= 0x0C;
                        if (b_FD1C_6)
                            i_FD82 |= 0x80;
                        fmon_capture_env(k);
                    }
                }
                v_C63C[k].a = (uint8)i_FD82;
            }
        }
    }
#endif
}

void fmem_entry_env_capture(uint8 k) /* 0110C6: 0x3CC76 */
{
    uint8 f;
    uint8 j;
    i_FD82 = v_C63C[k].a;
    if (fmon_entry_latch) {
        if ((j = fmem_env_slot_find(k) - 6) < 4) {
            f = v_s6_arr_C2B4[j].f4;
            if (!(f & 0x10)) {
                v_C2B8[j * 6] |= 0x30;
                i_FD82 = v_C63C[k].a;
                b_FD82_4 = 1;
                fmon_entry_latch = 1;
                n_3CECC((uint8 *)(v_s6_arr_C2B4 + j), v_u8_arr_E1D4);
                f = v_s6_arr_C2B4[j].f4;
                if (b_FD1C_6)
                    b_FD82_7 = 1;
                if ((f & 3) != 3) {
                    f |= (3 & f) + 1;
                    i_FD82 = (i_FD82 & 0xFFFC) | (f & 3);
                    if ((f & 3) == 3) {
                        f |= 0x0C;
                        b_FD82_2 = 1;
                        b_FD82_3 = 1;
                        fmon_capture_env(k);
                    }
                    v_s6_arr_C2B4[j].f4 = f;
                }
                v_C63C[k].a = (uint8)i_FD82;
            }
        }
    }
}
