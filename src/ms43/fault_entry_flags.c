/* fault_entry_flags.c - fault monitors and the fault memory: confirmation, healing, environment frames, clearing (continued).
   Its own translation unit because it declares v_411E4 with a different type than fault_memory.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "crcchk.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

/* fault_entry_flags_a and fault_entry_flags_b, fault-entry flag update for the 6-entry tables v_s6_arr_41052/v_s6_arr_41076/v_s6_arr_4109A
   (siblings of fmem_entry_env_capture) */
struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

struct s6 { uint8 x0; uint8 x1; uint8 x2; uint8 x3; uint8 f4; uint8 f5; };

struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

extern struct s12b v_411E4[0xA2];
extern struct s6 v_s6_arr_41052[], v_s6_arr_41076[], v_s6_arr_4109A[], v_s6_arr_410BE[];
extern uint16 i_u16_FDA0;
extern uint8 x_u8_arr_E1E4[], x_u8_arr_E1E8[], v_40F50[], v_41056[], v_4107A[], v_4109E[], v_410C2[];
extern volatile uint16 i_FDA0;

extern void n_4250C(uint8 *d, uint8 *s);

void fault_entry_flags_a(uint8 k) /* 430069: 0x41F08; name inferred */
{
    uint8 f;
    uint8 j;
    uint8 b;
    uint8 c;
    if (fmon_obd_cycle_en) {
        if ((j = fmem_env_slot_find(k)) < 6) {
            f = v_s6_arr_41052[j].f4;
            b = v_s6_arr_41076[j].f4;
            c = v_s6_arr_4109A[j].f4;
            if (!(v_40197 < 3 && !(uint8)(0x40 & f) && (!(uint8)(b & 0x40) || (uint8)(b & 0x10)) &&
                  (!(uint8)(c & 0x40) || (uint8)(c & 0x10)))) {
                if (!(f & 0x10)) {
                    v_41056[j * 6] |= 0x30;
                    i_FDA0 = v_411E4[k].a;
                    b_FDA0_4 = 1;
                    fmon_entry_latch = 1;
                    n_4250C((uint8 *)(v_s6_arr_41052 + j), x_u8_arr_E1E4);
                    f = v_s6_arr_41052[j].f4;
                    if (b_FD1C_10)
                        b_FDA0_7 = 1;
                    if ((f & 3) != 3) {
                        if (((uint8)(b & 0x40) && !(uint8)(b & 0x10)) || ((uint8)(c & 0x40) && !(uint8)(c & 0x10)))
                            f |= (3 & f) + 1;
                        f |= (3 & f) + 1;
                        if ((sint16)(i_FDA0 & 3) < (f & 3))
                            i_FDA0 = (i_FDA0 & 0xFFFC) | (f & 3);
                        if ((f & 3) == 3) {
                            f |= 0x0C;
                            b_FDA0_2 = 1;
                            b_FDA0_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_41052[j].f4 = f;
                    }
                    v_411E4[k].a = (uint8)i_FDA0;
                }
            }
        }
    }
}

void fault_entry_flags_b(uint8 k) /* 430069: 0x4209A; name inferred */
{
    uint8 j;
    uint8 f;
    uint8 g;
    if (fmon_obd_cycle_en) {
        if ((j = fmem_env_slot_find(k)) < 6) {
            if (!b_FD2A_2) {
                if (!((f = v_s6_arr_41076[j].f4) & 0x10)) {
                    v_4107A[j * 6] |= 0x30;
                    i_FDA0 = v_411E4[k].a;
                    b_FDA0_4 = 1;
                    fmon_entry_latch = 1;
                    n_4250C((uint8 *)(v_s6_arr_41076 + j), x_u8_arr_E1E8);
                    f = v_s6_arr_41076[j].f4;
                    if (b_FD1C_10)
                        b_FDA0_7 = 1;
                    if ((f & 3) != 3) {
                        f |= (3 & f) + 1;
                        if ((sint16)(i_FDA0 & 3) < (f & 3))
                            i_FDA0 = (i_FDA0 & 0xFFFC) | (f & 3);
                        if ((f & 3) == 3) {
                            f |= 0x0C;
                            b_FDA0_2 = 1;
                            b_FDA0_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_41076[j].f4 = f;
                    }
                    v_411E4[k].a = (uint8)i_FDA0;
                }
            } else if (v_40198 >= 4) {
                if (!((g = v_s6_arr_4109A[j].f4) & 0x10)) {
                    v_4109E[j * 6] |= 0x30;
                    i_FDA0 = v_411E4[k].a;
                    b_FDA0_4 = 1;
                    fmon_entry_latch = 1;
                    n_4250C((uint8 *)(v_s6_arr_4109A + j), x_u8_arr_E1E8);
                    g = v_s6_arr_4109A[j].f4;
                    if (b_FD1C_10)
                        b_FDA0_7 = 1;
                    if ((g & 3) != 3) {
                        g |= (g & 3) + 1;
                        if ((sint16)(i_FDA0 & 3) < (g & 3))
                            i_FDA0 = (i_FDA0 & 0xFFFC) | (g & 3);
                        if ((g & 3) == 3) {
                            g |= 0x0C;
                            b_FDA0_2 = 1;
                            b_FDA0_3 = 1;
                            fmon_capture_env(k);
                        }
                        v_s6_arr_4109A[j].f4 = g;
                    }
                    v_411E4[k].a = (uint8)i_FDA0;
                }
            }
        }
    }
}

/* Capture environmental frame and update status flags for fault entry k. */
void fmem_entry_env_capture(uint8 k) /* 430069: 0x422AE */
{
    uint8 f;
    uint8 j;
    i_u16_FDA0 = v_411E4[k].a;
    if (fmon_entry_latch) {
        if ((j = fmem_env_slot_find(k) - 6) < 4) {
            f = v_s6_arr_410BE[j].f4;
            if (!(f & 0x10)) {
                v_410C2[j * 6] |= 0x30;
                i_u16_FDA0 = v_411E4[k].a;
                b_FDA0_4 = 1;
                fmon_entry_latch = 1;
                n_4250C((uint8 *)(v_s6_arr_410BE + j), v_40F50);
                f = v_s6_arr_410BE[j].f4;
                if (b_FD1C_10)
                    b_FDA0_7 = 1;
                if ((f & 3) != 3) {
                    f |= (3 & f) + 1;
                    i_u16_FDA0 = (i_u16_FDA0 & 0xFFFC) | (f & 3);
                    if ((f & 3) == 3) {
                        f |= 0x0C;
                        b_FDA0_2 = 1;
                        b_FDA0_3 = 1;
                        fmon_capture_env(k);
                    }
                    v_s6_arr_410BE[j].f4 = f;
                }
                v_411E4[k].a = (uint8)i_u16_FDA0;
            }
        }
    }
}
