/* fault_monitor.c - fault monitors and the fault memory: confirmation, healing, environment frames, clearing (continued).
   Its own translation unit because it declares c_6D08E with a different type than fault_memory.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "calapi.h"
#include "calobj.h"
#include "bankst.h"
#include "crcchk.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

struct t22 { uint8 b0; uint8 b1; uint16 *q2; uint16 *q4; uint16 *q6; uint16 *q8; uint8 *p10; uint8 *p12; uint8 *p14; uint8 *p16; uint8 pad2[4]; };

struct s6 { uint8 x0; uint8 x1; uint8 x2; uint8 x3; uint8 f4; uint8 f5; };

#define HEAL(T) \
    i_FDA0 = T[j].f4; \
    if ((i_FDA0 & FMON_FL_ACTIVE) && fmon_entry_latch && !b_FDA0_4) { \
        if (b_FDA0_3) { \
            if (flt_env_box_contains(v_u8_arr_410D6, (uint8 *)(T + j)) && \
                    (((i_FDA0 & 0x80) == 0 && b_FD48_15) || ((i_FDA0 & 0x80) && b_FD4A_0))) { \
                i_FDA0 = (i_FDA0 & 0xFFFC) | ((i_FDA0 & 3) - 1); \
                if (!(i_FDA0 & 3)) \
                    b_FDA0_3 = 0; \
            } \
        } else if (flt_env_box_contains(v_u8_arr_410D6, (uint8 *)(T + j)) && \
                   (((i_FDA0 & 0x80) == 0 && b_FD48_15) || ((i_FDA0 & 0x80) && b_FD4A_0))) { \
            i_FDA0 = i_FDA0 & 0xFFFC; \
            if (!b_FDA0_2) { \
                n_425D2((uint8 *)(T + j)); \
                i_FDA0 = T[j].f4; \
            } \
        } else if (!b_FDA0_2 && --T[j].f5 == 0) { \
            n_425D2((uint8 *)(T + j)); \
            i_FDA0 = T[j].f4; \
        } \
        T[j].f4 = (uint8)i_FDA0; \
    }

struct dtc_ptr {
    uint8 b[16];
    uint16 *p;
    uint8 c[4];
};

struct frec { uint8 f; uint8 n; uint8 pad[10]; };

struct frec6 { uint8 f; uint8 pad[5]; };

extern const struct dtc_ptr c_6D080[0xA2];
extern const struct t22 c_6D08E[];
extern struct frec v_411E4[0xA2];
extern struct frec6 v_frec6_arr_41056[6], v_frec6_arr_4107A[6], v_frec6_arr_4109E[6], v_frec6_arr_410C2[4];
extern struct s6 v_s6_arr_41052[], v_s6_arr_41076[], v_s6_arr_4109A[], v_s6_arr_410BE[];
extern uint16 i_u16_FDA0, v_411C4, v_u16_41246, v_4125E, v_41366;
extern uint8 v_u8_40824, v_u8_arr_410D6[];
extern volatile uint16 i_FDA0;

extern void n_425D2(uint8 *p);
extern void flagrec_load(uint16 *p);

void fmon_confirm(struct fmon *o, const struct t22 *t) /* 430069: 0x2B19A; name inferred */
{
    uint8 f;
    uint8 k;
    if (!((f = o->st) & FMON_ST_CYCLED) && (f & FMON_ST_TESTED)) {
        if (t->b1 & 0x0F) {
            f |= FMON_ST_CYCLED;
            if (b_FD1C_10)
                f |= 0x80;
            k = t - c_6D08E;
            if ((f & FMON_ST_CYCLES) == FMON_ST_CYCLES)
                FLT_CLRI(v_4110C, k);
            else {
                if (b_FD1A_15 && (uint8)(t->b1 & 4))
                    f = (FMON_ST_NOCYC & f) | 1;
                f |= (FMON_ST_CYCLES & f) + 1;
                if ((f & FMON_ST_CYCLES) == FMON_ST_CYCLES) {
                    f |= FMON_ST_CONFIRMED;
                    fmon_capture_env(k);
                    FLT_CLRI(v_4110C, k);
                }
            }
        } else if (t->b1 == 0)
            f |= FMON_ST_CYCLED;
        o->st = f;
    }
}

void fmon_report(struct fmon *o, const struct t22 *t) /* 430069: 0x2B46E; name inferred */
{
    i_u16_FDA0 = o->flags;
    if (t->b1 == 0 || ((uint8)(t->b1 & 0x0F) && fmon_obd_cycle_en))
        o->st |= FMON_ST_TESTED;
    if (fmon_fault_type == 0) {
        if (fmon_fault_active) {
            b_FDA0_7 = 1;
            fmon_fault_active = 0;
            o->flags = (uint8)i_u16_FDA0;
        }
    } else {
        if (!fmon_fault_active) {
            if (!fmon_entry_latch) {
                fmem_active_ids[fmem_active_cnt] = t - c_6D08E;
                fmem_stored_ids[fmem_stored_cnt] = fmem_active_ids[fmem_active_cnt];
                fmem_active_cnt++;
                fmem_stored_cnt++;
                o->env0 = *t->p10;
                o->env1 = *t->p12;
                o->env2 = *t->p14;
                o->env3 = *t->p16;
                i_u16_FDA0 = fmon_fault_type | (t->b1 & FDEF_OBD) | 0x20;
                o->b9 = v_u8_40824;
                o->b8 = v_40825;
            }
            fmon_fault_active = 1;
            o->flags = (uint8)i_u16_FDA0;
            if (o->count < U8_MAX)
                o->count++;
            o->age = FMON_AGE_START;
            fmon_confirm(o, t);
        } else
            fmon_confirm(o, t);
        fmon_fault_type = 0;
    }
}

void fmon_cycle_update(void) /* 430069: 0x2B85E; name inferred */
{
    struct fmon *o;
    uint8 i;
    uint8 j;
    i = 0;
    if (b_FD4A_1 && fmem_active_cnt > 0) {
        while (i < fmem_active_cnt) {
            o = v_411DA + fmem_active_ids[i];
            if (!(uint8)(o->flags & FMON_FL_ACTIVE) && (uint8)(o->st & FMON_ST_TESTED) && !(uint8)(o->st & FMON_ST_CYCLED) &&
                (!(uint8)(o->st & 0x08) || !c_6D08E[fmem_active_ids[i]].b1)) {
                if (--o->age == 0) {
                    fmem_record_clear(fmem_active_ids[i]);
                    for (j = 0; j < 12; j++)
                        ((uint8 *)o)[j] = 0;
                    for (j = 0; v_411DA + fmem_stored_ids[j] != o; j++)
                        ;
                    fmon_list_remove(fmem_active_ids, fmem_active_cnt, i);
                    fmem_active_cnt--;
                    fmon_list_remove(fmem_stored_ids, fmem_stored_cnt, j);
                    fmem_stored_cnt--;
                } else
                    i++;
            } else
                i++;
        }
    }
}

void fmem_heal(void) /* 430069: 0x412AC; name inferred */
{
    struct fmon *p;
    uint8 j;
    uint8 t;
    uint8 i;
    for (i = 0; i < fmem_active_cnt; i++) {
        t = fmem_active_ids[i];
        p = v_411DA + t;
        if ((c_6D08E[t].b1 & 6) || (c_6D08E[t].b1 & 1) || (c_6D08E[t].b1 & 8)) {
            i_FDA0 = p->st;
            if (fmon_entry_latch && !b_FDA0_4 && !(p->flags & FMON_FL_ACTIVE) && (t != FLT_074 || CRC_ALL_CHECKED)) {
                if (b_FDA0_3) {
                    i_FDA0 = (i_FDA0 & 0xFFFC) | ((i_FDA0 & 3) - 1);
                    if (!(i_FDA0 & 3))
                        b_FDA0_3 = 0;
                } else {
                    i_FDA0 = i_FDA0 & 0xFFFC;
                    if (!b_FDA0_2)
                        b_FDA0_7 = 0;
                }
                p->st = (uint8)i_FDA0;
            }
        } else if (c_6D08E[t].b1 & FDEF_ENV6) {
            if ((j = fmem_env_slot_find(t)) < 6) {
                HEAL(v_s6_arr_41052)
                HEAL(v_s6_arr_41076)
                HEAL(v_s6_arr_4109A)
                i_FDA0 = p->st;
                i_FDA0 &= ~FMON_FL_TYPE;
                i_FDA0 |= (v_s6_arr_41052[j].f4 | v_s6_arr_41076[j].f4 | v_s6_arr_4109A[j].f4) & 0x0C;
                if ((v_s6_arr_41052[j].f4 & 3) > (v_s6_arr_41076[j].f4 & 3))
                    i_FDA0 |= v_s6_arr_41052[j].f4 & 3;
                else
                    i_FDA0 |= v_s6_arr_41076[j].f4 & 3;
                if ((sint16)(i_FDA0 & 3) < (v_s6_arr_4109A[j].f4 & 3))
                    i_FDA0 = (i_FDA0 & 0xFFFC) | (v_s6_arr_4109A[j].f4 & 3);
                if (!b_FDA0_2)
                    b_FDA0_7 = 0;
                p->st = (uint8)i_FDA0;
            }
        } else if (c_6D08E[t].b1 & FDEF_ENV4) {
            if ((j = fmem_env_slot_find(t) - 6) < 4) {
                HEAL(v_s6_arr_410BE)
                i_FDA0 = p->st;
                i_FDA0 &= ~FMON_FL_TYPE;
                i_FDA0 |= v_s6_arr_410BE[j].f4 & FMON_FL_TYPE;
                if (!b_FDA0_2)
                    b_FDA0_7 = 0;
                p->st = (uint8)i_FDA0;
            }
        }
    }
    b_FD3C_4 = 0;
#if SW_VERSION == 430069
    b_FD3C_5 = 0;
    fmon_obd_cycle_en = 0;
#endif
}

/* fault_rec_startup_clear: start-up clearing of the fault records */
void fault_rec_startup_clear(void) /* 430069: 0x41ABE; name inferred */
{
    uint8 i, j;
    fmem_bank_b_state_clear();
    fmem_bank_b_flags_reload();
    fmem_v4041a_clear();
    fmem_readiness_masks_init();
#if SW_VERSION == 430069
    flagrec_load(&v_4126A);
    b_FDB2_12 = fmon_fault_active;
#endif
    flagrec_load(&v_41366);
    b_FDB6_1 = fmon_fault_active;
    flagrec_load(&v_4125E);
    b_FDB2_11 = fmon_fault_active;
    flagrec_load(&v_41282);
    flt_o2_up_bank1 = fmon_fault_active;
    flagrec_load(&v_412B2);
    flt_o2_up_bank2 = fmon_fault_active;
    flagrec_load(&v_41372);
    b_FDB6_2 = fmon_fault_active;
    flagrec_load(&v_4137E);
    b_FDB6_3 = fmon_fault_active;
    BANK_B(0).m_40D3C = 0;
    BANK_B(0).m_40D3D = 0;
    flagrec_load(&v_413DE);
    b_FDB6_11 = fmon_fault_active;
    flagrec_load(&v_413EA);
    b_FDB6_12 = fmon_fault_active;
    BANK_B(1).m_40D3C = 0;
    BANK_B(1).m_40D3D = 0;
#if SW_VERSION == 430069
    flagrec_load(&v_41942);
    b_FDC4_14 = fmon_fault_active;
    flagrec_load(&v_4195A);
    b_FDC6_0 = fmon_fault_active;
    flagrec_load(&v_41966);
    b_FDC6_1 = fmon_fault_active;
    flagrec_load(&v_u16_41246);
    b_FDB2_9 = fmon_fault_active;
#endif
    for (i = 0; i < FAULT_RECORDS; i++) {
        v_411E4[i].f &= 0x8F;
        v_411E4[i].n = 0;
    }
    for (i = 0; i < 6; i++) {
        v_frec6_arr_41056[i].f &= 0xCF;
        v_frec6_arr_4107A[i].f &= 0xCF;
        v_frec6_arr_4109E[i].f &= 0xCF;
    }
    for (i = 0; i < 4; i++)
        v_frec6_arr_410C2[i].f &= 0xCF;
    i = 0;
    for (j = 0; j < fmem_active_cnt; j++)
        if (*c_6D080[fmem_active_ids[j]].p & 0x8000)
            i |= v_411E4[fmem_active_ids[j]].f;
    if (!b_FD2A_5 && !(uint8)(4 & i) && !b_FD2A_4) {
        v_411C2 = 0;
        v_411C4 = 0;
    }
    b_FD3A_13 = 0;
}

extern bit b_FD9E_0, b_FD9E_1, b_FD42_11;

/* fmon_mil_status_scan (037 f37_2F8F0; task table slot 24, 037 slot 22): over the reported faults fmem_active_ids[0 .. fmem_active_cnt): or together the st bytes of those whose
   definition word *c_6D080[k].p has bit 15, and note in b_FD9E_1 / b_FD9E_0 whether an active one (fmon_fault_active) has
   b_FDA0_4 set or clear.  Then, with fault reporting on and not (b_FD1A_15 without b_FD1A_14): b_FD22_1 = opst_stop;
   if opst_stop is clear, under b_FD1A_14 b_FD42_11 = b_FD2A_5 | MIL | b_FD2A_4 and b_FD1C_9 toggles on b_FD2A_5, else
   follows MIL | (can_rx_amt_state & 8) | b_FD2A_4; without b_FD1A_14 b_FD42_11 = 0 and b_FD1C_9 = any active fault | (can_rx_amt_state & 8).
   With reporting off (or the b_FD1A_15 case) b_FD1C_9 = 0. */
void fmon_mil_status_scan(void) /* 430069: 0x2FDB4 */
{
    uint8 i;
    uint8 m;
    b_FD9E_1 = 0;
    b_FD9E_0 = 0;
    m = 0;
    for (i = 0; i < fmem_active_cnt; i++) {
        if (*c_6D080[fmem_active_ids[i]].p & 0x8000)
            m |= FMON(fmem_active_ids[i]).st;
        i_FDA0 = FMON(fmem_active_ids[i]).flags;
        if (fmon_fault_active) {
            if (!b_FDA0_4)
                b_FD9E_0 = 1;
            else
                b_FD9E_1 = 1;
        }
    }
    if (flag_igk_on && (b_FD1A_14 || !b_FD1A_15)) {
        if (!opst_stop) {
#if SW_VERSION == 430069
            b_FD22_1 = 0;
#endif
            if (b_FD1A_14) {
                if (b_FD2A_5 || (uint8)(FMON_ST_MIL & m) || b_FD2A_4)
                    b_FD42_11 = 1;
                else
                    b_FD42_11 = 0;
                if (b_FD2A_5)
                    b_FD1C_9 ^= 1;
                else if ((uint8)(FMON_ST_MIL & m) || (uint8)(can_rx_amt_state & 8) || b_FD2A_4)
                    b_FD1C_9 = 1;
                else
                    b_FD1C_9 = 0;
            } else {
                b_FD42_11 = 0;
                if (b_FD9E_1 || b_FD9E_0 || (uint8)(can_rx_amt_state & 8))
                    b_FD1C_9 = 1;
                else
                    b_FD1C_9 = 0;
            }
        } else
#if SW_VERSION == 430069
            b_FD22_1 = 1;
#else
            b_FD1C_9 = 1;
#endif
    } else
        b_FD1C_9 = 0;
}

void fmon_list_remove(uint8 *list, uint8 n, uint8 k) /* 430069: 0x2BB68 */
{
    for (k = k + 1; k < n; k = k + 1)
        *((list + k) - 1) = *(list + k);
    *((list + n) - 1) = 0;
}

struct bk3a { uint8 b0, b1, cnt, st3, nxt, st, v6, b7; uint16 w8, wA, wC; };
extern struct bk3a v_40F66, v_40F7E, v_40FA6, v_40FBE;
extern uint8 v_4155C, v_40450;
extern bit b_FD28_3;
extern uint16 f_515C2(uint16 a, uint16 b, uint16 c);
extern uint16 v_41FEE, v_41FF8, x_E0E4, x_E5AA, x_E5AC;
extern uint8 v_4047F;
extern uint16 f_51BFE(uint16 a, uint16 b), f_51184(uint16 a, uint16 b);
extern uint8 f_51174(uint8 a, uint8 b), sub_u8_sat(uint8 a, uint8 b);
extern volatile uint16 ONES_FF1E;
/* fmon_update_active_flags (037 0x24554): i_FDA0 = the flags of every stored fault fmem_active_ids[i] (i < fmem_active_cnt) whose definition's
   first word (*q2) has bit 14 set. With bit 6 of the result (fmon_fault_active), v_4016D counts up to c_70CAA and then sets
   b_FD26_11; without it, once none of nine condition bits is set, b_FD26_11 and v_4016D are cleared. */
extern uint8 v_4016D;
extern const uint8 c_70CAA;
extern bit b_FD0C_10;
void fmon_update_active_flags(void) /* 430069: 0x24022; name inferred */
{
    uint8 i;
    i_FDA0 = 0;
    for (i = 0; i < fmem_active_cnt; i++)
        if (*c_6D08E[fmem_active_ids[i]].q2 & 0x4000)
            i_FDA0 |= FMON(fmem_active_ids[i]).flags;
    if (fmon_fault_active) {
        if (v_4016D >= c_70CAA)
            b_FD26_11 = 1;
        else
            v_4016D++;
    } else if (!b_FD0C_10 && !b_FD14_15 && !b_FD16_0 && !b_FD16_1 && !b_FD08_2 && !flt_vanos_any && !b_FD26_14 &&
               !b_FD26_15 && !b_FD0E_2) {
        b_FD26_11 = 0;
        v_4016D = 0;
    }
}

/* fmon_output_stage_diag (430069: 0x22842; 430037: 0x22DA8): per-pass fault checks of the bank records and the related
   counters.  430037 differs in a few tests (no v_401F2 = x_E324 >> 4, no vb_adc_raw > c_70C38 gate, no
   pad0[3] == 5 test on the bank records, an extra b_FDEA_12 test before v_4015C++), and clears
   b_FDEC_13/b_FDEA_13 before b_FDEC_10 instead of at the end. */
inline bit nzw(uint16 x) { return x != 0; }   /* as in can.c, dmtl.c */
/* fault numbers this function uses that faults.h does not name yet (430069, 430037) */
#define FLT_020     VSEL(20, 16)
#define FLT_022     VSEL(22, 18)
#define FLT_024     VSEL(24, 20)
#define FLT_026     VSEL(26, 22)
#define FLT_045     VSEL(45, 41)
#define FLT_046     VSEL(46, 42)
#define FLT_047     VSEL(47, 43)
#define FLT_048     VSEL(48, 44)
#define FLT_049     VSEL(49, 45)
#define FLT_050     VSEL(50, 46)
#define FLT_051     VSEL(51, 47)
#define FLT_065     VSEL(65, 61)
#define FLT_066     VSEL(66, 62)
#define FLT_073     VSEL(73, 69)
#define FLT_119     VSEL(119, 113)
#define FLT_120     VSEL(120, 114)
#define FLT_121     VSEL(121, 115)
extern bit b_FDEC_0;
extern bit b_FDEA_0;
extern bit b_FDEC_2;
extern bit b_FDEA_2;
extern bit b_FDC0_7;
extern bit b_FDEC_7;
extern bit b_FDEA_7;
extern bit b_FDEC_1;
extern bit b_FDEA_1;
extern bit b_FDEC_12;
extern bit b_FDEA_12;
extern bit b_FDEC_9;
extern bit b_FDEA_9;
extern bit b_FDEC_6;
extern bit b_FDBA_9;
extern bit b_FDEA_6;
extern bit b_FDC0_9;
extern bit b_FDEC_14;
extern bit b_FDEC_10;
extern bit b_FDEA_14;
extern bit b_FDEA_10;
extern bit b_FDEC_13;
extern bit b_FDC0_8;
extern bit b_FDEA_13;
extern bit b_FDE4_10;
extern bit b_FDE2_10;
extern bit b_FDE0_10;
extern bit b_FDE4_9;
extern bit b_FDE2_9;
extern bit b_FDE0_9;
extern bit b_FDE4_8;
extern bit b_FDE2_8;
extern bit b_FDE0_8;
extern bit b_FDE4_11;
extern bit b_FDE2_11;
extern bit b_FDE0_11;

extern uint8 v_4015B, v_4015C, v_40168, v_40169, v_4016A, v_4016B, v_4016C;
extern uint8 i_FC1A;
extern const uint8 c_70C38, c_70A4F, c_70A97, c_70A4E, c_70A96, c_70A78, c_70AC3, c_70A43, c_70A8A, c_70A45, c_70A8C;
extern const uint8 c_70A59, c_70AA4, c_70A5C, c_70AA7, c_70A5D, c_70AA8, c_70A42, c_70A89, c_70A41, c_70A88, c_70A77, c_70AC2;
extern const uint8 c_6D246[], c_6D272[], c_6D29E[], c_6D2CA[], c_6DADE[], c_6DAF4[], c_6D6D4[], c_6D624[];
extern const uint8 c_6D88C[], c_6D876[], c_6DAC8[], c_6DD9E[], c_6DDB4[];
extern uint8 v_40166, v_40167, v_4007F, i_FC19;
extern const uint8 c_6D46C[], c_6D482[], c_6D498[], c_6D4AE[], c_6D4C4[], c_6D4DA[], c_6D4F0[], c_6D63A[];
extern const uint8 c_70A3E, c_70A83, c_70A4B, c_70A92, c_70A5A, c_70AA5;
extern bit b_FDE4_6, b_FDE2_6, b_FDE0_6;
extern bit b_FDEA_5, b_FDEC_5, b_FDBA_2;
extern void fmon_chain_1dd58_3afa6_1e232(void);
extern const uint8 c_70B1C;

extern void f_2B666(struct fmon *o, const uint8 *t, uint8 c, uint8 d);
extern const uint8 c_6D5E2[], c_6D5F8[], c_6D650[], c_6D692[];
extern const uint8 c_70A49, c_70A90, c_70A4A, c_70A91, c_70A4C, c_70A93, c_70D86;
extern uint8 i_FC1B;
extern uint8 v_4015D, v_4015E, v_401F2;
extern uint16 x_E626, x_E324;
extern bit b_FDEA_4, b_FDEC_4;
extern bit b_FDE0_12, b_FDE2_12, b_FDE4_12, b_FDE0_14, b_FDE2_14, b_FDE4_14;
extern bit b_FDE0_15, b_FDE2_15, b_FDE4_15, b_FDE0_13, b_FDE2_13, b_FDE4_13;

#define MYCHECK(n, c, k1, k2, b) f_2B666(FMON_REC(n), c, k1, k2); b = fmon_fault_active; if (FMON(n).st & FMON_ST_TESTED) FLT_CLR(v_410E0, n);

#define TYPE3(k) if (b_FDE0_##k) fmon_fault_type = 1; else if (b_FDE2_##k) fmon_fault_type = 2; else if (b_FDE4_##k) fmon_fault_type = 4;

void fmon_output_stage_diag(void) /* 430069: 0x22842; name inferred */
{
	if (i_FC1B == 0) {
		if (b_FD56_1) {
			if (b_FDEA_4)
				x_E626 |= 0x10;
		} else if (b_FD56_2) {
			if (v_4015D < 10) {
				v_4015D++;
				if (!b_FDEC_4) {
					v_4015E++;
					if (v_4015E >= 7) {
						b_FD56_1 = 1;
						b_FD56_2 = 0;
					}
				}
			} else
				b_FD56_2 = 0;
		} else {
			if (i_FC1B <= 2)
				i_FC1B = 2;
		}
	} else
		i_FC1B--;
	if (flag_igk_on) {
#if SW_VERSION == 430069
		v_401F2 = x_E324 >> 4;
#endif
		if (i_FC0A == 0) {
			if (b_FDE0_12) {
				v_40150 = fmon_fault_type = 1;
			} else if (b_FDE2_12) {
				v_40150 = fmon_fault_type = 2;
			} else if (b_FDE4_12) {
				v_40150 = fmon_fault_type = 4;
			} else
				v_40150 = 0;
			MYCHECK(FLT_062, c_6D5E2, c_70A49, c_70A90, flt_vanos_in_stage)
		} else
			i_FC0A--;
		if (i_FC0B == 0) {
			if (b_FDE0_14) {
				v_40151 = fmon_fault_type = 1;
			} else if (b_FDE2_14) {
				v_40151 = fmon_fault_type = 2;
			} else if (b_FDE4_14) {
				v_40151 = fmon_fault_type = 4;
			} else
				v_40151 = 0;
			MYCHECK(FLT_063, c_6D5F8, c_70A4A, c_70A91, flt_vanos_ex_stage)
		} else
			i_FC0B--;
		if (flt_vanos_in_stage && (uint8)(FMON(FLT_062).flags & 2))
			b_FDAC_10 = 1;
		else
			b_FDAC_10 = 0;
		if (vb_adc_raw > c_70D86) {
			if (!b_FD38_13) {
				if (i_FC09 == 0) {
					TYPE3(15)
					MYCHECK(FLT_067, c_6D650, c_70A4C, c_70A93, b_FDBA_3)
				} else
					i_FC09--;
			}
			if (!b_FD38_12) {
				if (i_FC08 == 0) {
					TYPE3(13)
					MYCHECK(FLT_070, c_6D692, c_70A4C, c_70A93, b_FDBA_6)
				} else
					i_FC08--;
			}
		} else {
			if (i_FC09 <= 2)
				i_FC09 = 2;
			if (i_FC08 <= 2)
				i_FC08 = 2;
		}
	}

	b_FDE4_15 = 0;
	b_FDE2_15 = 0;
	b_FDE0_15 = 0;
	b_FDE4_13 = 0;
	b_FDE2_13 = 0;
	b_FDE0_13 = 0;
	b_FDE4_12 = 0;
	b_FDE2_12 = 0;
	b_FDE0_12 = 0;
	b_FDE4_14 = 0;
	b_FDE2_14 = 0;
	b_FDE0_14 = 0;
	b_FDEA_4 = 0;
	b_FDEC_4 = 0;
	if (v_40166 != 0) {
		v_40166--;
	} else {
		if (flag_igk_on) {
			if (i_FC0C == 0) {
				TYPE3(6)
				MYCHECK(FLT_045, c_6D46C, c_70A3E, c_70A83, flt_cp_valve_stage)
			} else
				i_FC0C--;
			if (v_4007F >= 10 && v_4046A == 0) {
				if ((cyl_fuel_cut_mask & 1) == 0) {
					if (i_FBFE == 0) {
						TYPE3(3)
						MYCHECK(FLT_046, c_6D482, c_70A4B, c_70A92, b_FDB6_14)
					} else
						i_FBFE--;
				} else if (i_FBFE <= 2)
					i_FBFE = 2;
				if ((cyl_fuel_cut_mask & 2) == 0) {
					if (i_FBFF == 0) {
						TYPE3(0)
						MYCHECK(FLT_047, c_6D498, c_70A4B, c_70A92, b_FDB6_15)
					} else
						i_FBFF--;
				} else if (i_FBFF <= 2)
					i_FBFF = 2;
				if ((cyl_fuel_cut_mask & 4) == 0) {
					if (i_FC00 == 0) {
						TYPE3(5)
						MYCHECK(FLT_048, c_6D4AE, c_70A4B, c_70A92, b_FDB8_0)
					} else
						i_FC00--;
				} else if (i_FC00 <= 2)
					i_FC00 = 2;
				if ((cyl_fuel_cut_mask & 8) == 0) {
					if (i_FC01 == 0) {
						TYPE3(4)
						MYCHECK(FLT_049, c_6D4C4, c_70A4B, c_70A92, b_FDB8_1)
					} else
						i_FC01--;
				} else if (i_FC01 <= 2)
					i_FC01 = 2;
				if ((cyl_fuel_cut_mask & 0x10) == 0) {
					if (i_FC02 == 0) {
						TYPE3(1)
						MYCHECK(FLT_050, c_6D4DA, c_70A4B, c_70A92, b_FDB8_2)
					} else
						i_FC02--;
				} else if (i_FC02 <= 2)
					i_FC02 = 2;
				if ((cyl_fuel_cut_mask & 0x20) == 0) {
					if (i_FC03 == 0) {
						TYPE3(2)
						MYCHECK(FLT_051, c_6D4F0, c_70A4B, c_70A92, b_FDB8_3)
					} else
						i_FC03--;
				} else if (i_FC03 <= 2)
					i_FC03 = 2;
			} else {
				if (i_FBFE <= 2)
					i_FBFE = 2;
				if (i_FBFF <= 2)
					i_FBFF = 2;
				if (i_FC00 <= 2)
					i_FC00 = 2;
				if (i_FC01 <= 2)
					i_FC01 = 2;
				if (i_FC02 <= 2)
					i_FC02 = 2;
				if (i_FC03 <= 2)
					i_FC03 = 2;
			}
		} else {
			if (i_FC19 == 0) {
				if (flag_afterrun_req) {
					if (b_FDEA_5) {
						fmon_fault_type = 1;
						MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
						x_E626 |= 0x20;
					} else if (FMON(FLT_066).flags & 1) {
						MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
					}
				} else if (b_FDEC_5) {
					fmon_fault_type = 2;
					MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
				} else if (FMON(FLT_066).flags & 2) {
					MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
				}
			} else
				i_FC19--;
			b_FDEC_5 = 0;
			b_FDEA_5 = 0;
		}
		b_FDE4_6 = 0;
		b_FDE2_6 = 0;
		b_FDE0_6 = 0;
		b_FDE4_3 = 0;
		b_FDE2_3 = 0;
		b_FDE0_3 = 0;
		b_FDE4_0 = 0;
		b_FDE2_0 = 0;
		b_FDE0_0 = 0;
		b_FDE4_5 = 0;
		b_FDE2_5 = 0;
		b_FDE0_5 = 0;
		b_FDE4_4 = 0;
		b_FDE2_4 = 0;
		b_FDE0_4 = 0;
		b_FDE4_1 = 0;
		b_FDE2_1 = 0;
		b_FDE0_1 = 0;
		b_FDE4_2 = 0;
		b_FDE2_2 = 0;
		b_FDE0_2 = 0;
		v_40166 = 2;
	}
	if (v_40167 != 0) {
		v_40167--;
		return;
	}

	if (flag_igk_on) {
		if (flag_eol_mode_active) {
#if SW_VERSION == 430069
			if (vb_adc_raw > c_70C38)
#endif
			{
				if (v_40F66.v6 != 0
#if SW_VERSION == 430069
    && v_40F66.st3 == 5
#endif
    ) {
					if (i_FC06 == 0) {
						TYPE3(11)
						MYCHECK(FLT_020, c_6D246, c_70A4F, c_70A97, flt_o2_heat_up_b1)
					} else
						i_FC06--;
				}
				if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
					if (v_40F7E.v6 != 0
#if SW_VERSION == 430069
    && v_40F7E.st3 == 5
#endif
    ) {
						if (i_FC07 == 0) {
							TYPE3(8)
							MYCHECK(FLT_022, c_6D272, c_70A4F, c_70A97, flt_o2_heat_up_b2)
						} else
							i_FC07--;
					}
				}
				if (b_FD40_13) {
					if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
						if (v_40FA6.v6 != 0
#if SW_VERSION == 430069
    && v_40FA6.st3 == 5
#endif
    ) {
							if (i_FC04 == 0) {
								TYPE3(9)
								MYCHECK(FLT_024, c_6D29E, c_70A4E, c_70A96, flt_o2_heat_dn_b1)
							} else
								i_FC04--;
						}
					if (cfg_cat_2bank_4o2) {
						if (v_40FBE.v6 != 0
#if SW_VERSION == 430069
    && v_40FBE.st3 == 5
#endif
    ) {
							if (i_FC05 == 0) {
								TYPE3(10)
								MYCHECK(FLT_026, c_6D2CA, c_70A4E, c_70A96, flt_o2_heat_dn_b2)
							} else
								i_FC05--;
						}
						}
					}
				}
			}
		} else if (cfg_cat_obd_en) {
			if (v_4016C <= 10) {
				if (b_FD1A_5) {
					if (v_40F66.v6 != 0) {
						v_4016C++;
						if (!b_FDE0_11 && !b_FDE2_11 && !b_FDE4_11)
							v_40168++;
					}
					if (v_40168 >= 7) {
						cat_conf_variant = 6;
						cat_conf_submode = 2;
						flag_eol_mode_active = 1;
						eol_test_mode = 1;
						cfg_cat_obd_en = 0;
						fmon_chain_1dd58_3afa6_1e232();
					}
				} else if (cfg_cat_2bank_2o2) {
					if (v_40F66.v6 != 0 && v_40F7E.v6 != 0) {
						v_4016C++;
						if (!b_FDE0_11 && !b_FDE2_11 && !b_FDE4_11)
							v_40168++;
						if (!b_FDE0_8 && !b_FDE2_8 && !b_FDE4_8)
							v_40169++;
					}
					if (v_40168 >= 7 || v_40169 >= 7) {
						cat_conf_variant = 7;
						cat_conf_submode = 4;
						flag_eol_mode_active = 1;
						eol_test_mode = 2;
						cfg_cat_obd_en = 0;
						fmon_chain_1dd58_3afa6_1e232();
					}
				} else if (cfg_cat_2bank_4o2) {
					if (v_40F66.v6 != 0 && v_40F7E.v6 != 0 && v_40FA6.v6 != 0 && v_40FBE.v6 != 0) {
						v_4016C++;
						if (!b_FDE0_11 && !b_FDE2_11 && !b_FDE4_11)
							v_40168++;
						if (!b_FDE0_8 && !b_FDE2_8 && !b_FDE4_8)
							v_40169++;
						if (!b_FDE0_9 && !b_FDE2_9 && !b_FDE4_9)
							v_4016A++;
						if (!b_FDE0_10 && !b_FDE2_10 && !b_FDE4_10)
							v_4016B++;
					}
					if (v_40168 >= 7 || v_40169 >= 7 || v_4016A >= 7 || v_4016B >= 7) {
						flag_eol_mode_active = 1;
						eol_test_mode = 2;
						cfg_cat_obd_en = 0;
						if (v_4016A >= 7 || v_4016B >= 7) {
							cat_conf_variant = 8;
							cat_conf_submode = 5;
						} else {
							cat_conf_variant = 9;
							cat_conf_submode = 4;
							cfg_cat_2bank_4o2 = 0;
							cfg_cat_2bank_2o2 = 1;
						}
					}
					fmon_chain_1dd58_3afa6_1e232();
				}
			} else {
				cfg_cat_obd_en = 0;
				flag_eol_mode_active = 0;
				eol_test_mode = 0;
				b_FD1A_5 = 0;
				cfg_cat_2bank_2o2 = 0;
				cfg_cat_2bank_4o2 = 0;
				cat_conf_variant = 1;
				cat_conf_submode = 1;
				fmon_chain_1dd58_3afa6_1e232();
			}
		} else {
			if (i_FC06 <= 2)
				i_FC06 = 2;
			if (i_FC07 <= 2)
				i_FC07 = 2;
			if (i_FC04 <= 2)
				i_FC04 = 2;
			if (i_FC05 <= 2)
				i_FC05 = 2;
		}
		if (i_FC14 == 0) {
			if (b_FDCE_13) {
				if (b_FDEA_13) {
					fmon_fault_type = 1;
					MYCHECK(FLT_120, c_6DADE, c_70A78, c_70AC3, b_FDC0_8)
					x_E626 |= 0x2000;
				} else if (FMON(FLT_120).flags & 1) {
					MYCHECK(FLT_120, c_6DADE, c_70A78, c_70AC3, b_FDC0_8)
				}
			} else if (b_FDEC_13) {
				fmon_fault_type = 2;
				MYCHECK(FLT_120, c_6DADE, c_70A78, c_70AC3, b_FDC0_8)
			} else if (FMON(FLT_120).flags & 2) {
				MYCHECK(FLT_120, c_6DADE, c_70A78, c_70AC3, b_FDC0_8)
			}
		} else
			i_FC14--;
		b_FDEA_10 |= b_FDEA_14;
		b_FDEC_10 |= b_FDEC_14;
		if (i_FC11 == 0) {
			if (b_FDEA_10)
				fmon_fault_type = 1;
			else if (b_FDEC_10)
				fmon_fault_type = 2;
			MYCHECK(FLT_121, c_6DAF4, c_70A43, c_70A8A, b_FDC0_9)
		} else
			i_FC11--;
		if (b_FD1C_1) {
			if (i_FC17 == 0) {
				if (b_FDCE_6) {
					if (b_FDEA_6) {
						fmon_fault_type = 1;
						MYCHECK(FLT_073, c_6D6D4, c_70A45, c_70A8C, b_FDBA_9)
						x_E626 |= 0x40;
					} else if (FMON(FLT_073).flags & 1) {
						MYCHECK(FLT_073, c_6D6D4, c_70A45, c_70A8C, b_FDBA_9)
					}
				} else if (b_FDEC_6) {
					fmon_fault_type = 2;
					MYCHECK(FLT_073, c_6D6D4, c_70A45, c_70A8C, b_FDBA_9)
				} else if (FMON(FLT_073).flags & 2) {
					MYCHECK(FLT_073, c_6D6D4, c_70A45, c_70A8C, b_FDBA_9)
				}
			} else
				i_FC17--;
		}
		if (i_FC19 == 0) {
			if (flag_afterrun_req) {
				if (b_FDEA_5) {
					fmon_fault_type = 1;
					MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
					x_E626 |= 0x20;
				} else if (FMON(FLT_066).flags & 1) {
					MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
				}
			} else if (b_FDEC_5) {
				fmon_fault_type = 2;
				MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
			} else if (FMON(FLT_066).flags & 2) {
				MYCHECK(FLT_066, c_6D63A, c_70A5A, c_70AA5, b_FDBA_2)
			}
		} else
			i_FC19--;
		b_FDEC_5 = 0;
		b_FDEA_5 = 0;
		if (cfg_can_egs_present) {
		if (i_FC13 == 0) {
				if (b_FDCE_9) {
					if (b_FDEA_9) {
						fmon_fault_type = 1;
						MYCHECK(FLT_065, c_6D624, c_70A59, c_70AA4, b_FDBA_1)
						x_E626 |= 0x200;
					} else if (FMON(FLT_065).flags & 1) {
						MYCHECK(FLT_065, c_6D624, c_70A59, c_70AA4, b_FDBA_1)
					}
				} else if (b_FDEC_9) {
					fmon_fault_type = 2;
					MYCHECK(FLT_065, c_6D624, c_70A59, c_70AA4, b_FDBA_1)
				} else if (FMON(FLT_065).flags & 2) {
					MYCHECK(FLT_065, c_6D624, c_70A59, c_70AA4, b_FDBA_1)
				}
			} else
				i_FC13--;
		}
		if (sa_diag_ee_ready) {
		if (i_FC15 == 0) {
				if (sa_pump_relay_cmd) {
					if (b_FDEA_12) {
						fmon_fault_type = 1;
						MYCHECK(FLT_093, c_6D88C, c_70A5C, c_70AA7, flt_sa_pump_stage)
						x_E626 |= 0x1000;
					} else if (FMON(FLT_093).flags & 1) {
						MYCHECK(FLT_093, c_6D88C, c_70A5C, c_70AA7, flt_sa_pump_stage)
					}
				} else if (b_FDEC_12) {
					fmon_fault_type = 2;
					MYCHECK(FLT_093, c_6D88C, c_70A5C, c_70AA7, flt_sa_pump_stage)
				} else if (FMON(FLT_093).flags & 2) {
					MYCHECK(FLT_093, c_6D88C, c_70A5C, c_70AA7, flt_sa_pump_stage)
				}
			} else
				i_FC15--;
		if (i_FC18 == 0) {
				if (sa_valve_cmd) {
					if (b_FDEA_1) {
						fmon_fault_type = 1;
						MYCHECK(FLT_092, c_6D876, c_70A5D, c_70AA8, flt_sa_valve_stage)
						x_E626 |= 2;
					} else if (FMON(FLT_092).flags & 1) {
						MYCHECK(FLT_092, c_6D876, c_70A5D, c_70AA8, flt_sa_valve_stage)
					}
				} else if (b_FDEC_1) {
					fmon_fault_type = 2;
					MYCHECK(FLT_092, c_6D876, c_70A5D, c_70AA8, flt_sa_valve_stage)
				} else if (FMON(FLT_092).flags & 2) {
					MYCHECK(FLT_092, c_6D876, c_70A5D, c_70AA8, flt_sa_valve_stage)
				}
			} else
				i_FC18--;
		} else if (b_FD1C_8) {
			if (v_4015B < 10) {
				v_4015B++;
#if SW_VERSION == 430069
				if (!b_FDEC_12)
#else
				if (!b_FDEA_12 && !b_FDEC_12)
#endif
				{
					v_4015C++;
					if (v_4015C >= 7) {
						sa_diag_ee_ready = 1;
						v_400F5 = 2;
						b_FD1C_8 = 0;
					}
				}
			} else {
				b_FD1C_8 = 0;
				FLT_CLR(v_410E0, FLT_094);
				FLT_CLR(v_410F6, FLT_094);
				FLT_CLR(v_4110C, FLT_094);
				FLT_CLR(v_41122, FLT_094);
				FLT_CLR(v_410E0, FLT_095);
				FLT_CLR(v_410F6, FLT_095);
				FLT_CLR(v_4110C, FLT_095);
				FLT_CLR(v_41122, FLT_095);
				FLT_CLR(v_410E0, FLT_096);
				FLT_CLR(v_410F6, FLT_096);
				FLT_CLR(v_4110C, FLT_096);
				FLT_CLR(v_41122, FLT_096);
			}
		} else {
			if (i_FC15 <= 2)
				i_FC15 = 2;
			if (i_FC18 <= 2)
				i_FC18 = 2;
		}
		if (cfg_o2_dn_present) {
			if (b_FD24_8 || b_FD8C_8) {
				if (i_FC10 == 0) {
					if (b_FDEA_7 || b_FDEC_7)
						fmon_fault_type = 1;
					MYCHECK(FLT_119, c_6DAC8, c_70A42, c_70A89, b_FDC0_7)
				} else
					i_FC10--;
			} else if (b_FDEC_7) {
				fmon_fault_type = 2;
				MYCHECK(FLT_119, c_6DAC8, c_70A42, c_70A89, b_FDC0_7)
			} else if (FMON(FLT_119).flags & 2) {
				MYCHECK(FLT_119, c_6DAC8, c_70A42, c_70A89, b_FDC0_7)
			}
		}
	}
	if (c_70B1C != 0) {
		if (!b_FDCE_2) {
			if (i_FC16 == 0) {
				if (b_FDCE_2) {
					if (b_FDEA_2)
						goto set152;
					if (FMON(FLT_152).flags & 1) {
						MYCHECK(FLT_152, c_6DD9E, c_70A41, c_70A88, flt_dmtl_pump_stage)
					}
				} else if (b_FDEC_2) {
					fmon_fault_type = 2;
					MYCHECK(FLT_152, c_6DD9E, c_70A41, c_70A88, flt_dmtl_pump_stage)
				} else if (FMON(FLT_152).flags & 2) {
					MYCHECK(FLT_152, c_6DD9E, c_70A41, c_70A88, flt_dmtl_pump_stage)
				}
			} else
				i_FC16--;
			goto done152;
set152: ;
			fmon_fault_type = 1;
			MYCHECK(FLT_152, c_6DD9E, c_70A41, c_70A88, flt_dmtl_pump_stage)
			x_E626 |= 4;
done152: ;
		}
		if (i_FC1A == 0) {
		if (dmtl_valve_cmd) {
			if (b_FDEA_0) {
				fmon_fault_type = 1;
				MYCHECK(FLT_153, c_6DDB4, c_70A77, c_70AC2, flt_dmtl_valve_stage)
				x_E626 |= 1;
			} else if (FMON(FLT_153).flags & 1) {
				MYCHECK(FLT_153, c_6DDB4, c_70A77, c_70AC2, flt_dmtl_valve_stage)
			}
		} else if (b_FDEC_0) {
			fmon_fault_type = 2;
			MYCHECK(FLT_153, c_6DDB4, c_70A77, c_70AC2, flt_dmtl_valve_stage)
		} else if (FMON(FLT_153).flags & 2) {
			MYCHECK(FLT_153, c_6DDB4, c_70A77, c_70AC2, flt_dmtl_valve_stage)
		}
	} else
		i_FC1A--;
		if (flt_dmtl_valve_stage && (nzw(FMON(FLT_153).flags & 2) || nzw(FMON(FLT_153).flags & 4)))
			ee_cp_fault_flag_set(4);
		else
			v40133_mask_clr(4);
		b_FDEC_2 = 0;
		b_FDEA_2 = 0;
		b_FDEC_0 = 0;
		b_FDEA_0 = 0;
	}
	b_FDE4_11 = 0;
	b_FDE2_11 = 0;
	b_FDE0_11 = 0;
	b_FDE4_8 = 0;
	b_FDE2_8 = 0;
	b_FDE0_8 = 0;
	b_FDE4_9 = 0;
	b_FDE2_9 = 0;
	b_FDE0_9 = 0;
	b_FDE4_10 = 0;
	b_FDE2_10 = 0;
	b_FDE0_10 = 0;
#if SW_VERSION == 430037
	b_FDEC_13 = 0;
	b_FDEA_13 = 0;
#endif
	b_FDEC_10 = 0;
	b_FDEA_10 = 0;
	b_FDEC_14 = 0;
	b_FDEA_14 = 0;
	b_FDEC_6 = 0;
	b_FDEA_6 = 0;
	b_FDEC_9 = 0;
	b_FDEA_9 = 0;
	b_FDEC_12 = 0;
	b_FDEA_12 = 0;
	b_FDEC_1 = 0;
	b_FDEA_1 = 0;
	b_FDEC_7 = 0;
	b_FDEA_7 = 0;
#if SW_VERSION == 430069
	b_FDEC_13 = 0;
	b_FDEA_13 = 0;
#endif
	v_40167 = 0x13;
}

/* fmon_brake_sw_plaus_diag: counters v_4015F/v_40160/v_40161 on flag_brake_sw/flag_brake_test_sw (off below igk_adc_raw < c_70D89 or with opst_stop);
   fault 117 reported with error type 1 or 2 when a counter reaches its limit, and cleared once both have run down. */
extern sint8 v_s8_40160;
extern const uint8 c_70D89, c_70A3A, c_70A7F, c_70C74, c_6DA9C[];
extern const sint8 c_70E21, c_70E22;
extern uint8 add_u8_sat(uint8 a, uint16 b);
void fmon_brake_sw_plaus_diag(void) /* 430069: 0x23CAC; name inferred */
{
	if (igk_adc_raw < c_70D89 || opst_stop) {
		v_40161 = 0xFF;
		return;
	}
	if (flag_brake_test_sw) {
		if (flag_brake_sw) {
			if (v_40161 < 0xFF) {
				if (v_s8_40160 < 0)
					v_s8_40160++;
				else
					v_40160 = 0;
				v_40161 = 0xFF;
			}
			if (v_4015F != 0)
				v_4015F--;
			if (flt_brake_sw_plaus && v_4015F == 0 && v_40160 == 0) {
				FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
			}
		} else {
			v_4015F = add_u8_sat(v_4015F, c_70A3A);
			if (v_4015F >= c_70A7F) {
				v_4015F = c_70A7F;
				fmon_fault_type = 1;
				FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
				b_FD26_8 = 1;
			}
		}
	} else if (flag_brake_sw) {
		if (v_40161 < 0xFE) {
			v_40161++;
			if (v_40161 > c_70C74) {
				if (v_s8_40160 >= 0) {
					v_s8_40160++;
					if (v_s8_40160 >= c_70E21) {
						v_s8_40160 = c_70E22;
						fmon_fault_type = 2;
						FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
						b_FD26_8 = 1;
					}
				}
				v_40161 = 0xFE;
			}
		}
	} else
		v_40161 = 0;
}

/* fmon_crank_cam_sync_diag: the per-pass step after the first (fmon_crank_cam_step): the v_41FEE / v_41FEA / v_41FEC / v_41FF0 / v_41FF2 counters,
   an error type in fmon_fault_type from b_FD28_3, v_40153, i_FBDC and v_4015A, then fault 2 reported once the v_40152
   count has run down (no error) or up to c_70A80 (error). */
extern uint8 v_4015A;
extern const uint8 c_70A3B, c_70A80, c_6D0BA[];
extern bit b_FD3A_3, b_FD76_12, b_FD7A_15, b_FD7C_2;
void fmon_crank_cam_sync_diag(void) /* 430069: 0x24758; name inferred */
{
	if (flt_crank_sensor || b_FD26_1)
		return;
	if (!b_FD7C_2) {
		if (b_FD28_3) {
			v_41FEE++;
			if (v_41FEE != x_E5AA) {
				v_41FEA += x_E5AA - v_41FEE;
				v_41FEE = x_E5AA;
			}
		} else
			v_41FEC++;
		if (v_40153 == 0) {
			if (b_FD28_3) {
				if (b_FD7A_7) {
					if (i_FBDC < 0x1F || i_FBDC > 0x2E) {
						v_41FF2++;
						fmon_fault_type = 8;
					}
				} else if (i_FBDC < 0x5B || i_FBDC > 0x6A) {
					v_41FF0++;
					fmon_fault_type = 8;
				}
			} else
				fmon_fault_type = 4;
		} else {
			b_FD3A_3 = 1;
			if (v_4015A != 2 && v_4015A != 0x85)
				fmon_fault_type = 8;
		}
	} else
		fmon_fault_type = 8;
	if (fmon_fault_type == 0) {
		if (v_40152 != 0) {
			v_40152--;
			if (v_40152 == 0) {
				FLT_REPORT(FLT_002, c_6D0BA, flt_crank_cam_sync)
				b_FD7A_15 = 1;
			}
		} else {
			FLT_REPORT(FLT_002, c_6D0BA, flt_crank_cam_sync)
		}
	} else {
		if (v_40152 < c_70A80) {
			v_40152 = f_51174(v_40152, c_70A3B);
			if (v_40152 >= c_70A80) {
				FLT_REPORT(FLT_002, c_6D0BA, flt_crank_cam_sync)
			} else {
				b_FD3A_3 = 1;
				fmon_fault_type = 0;
			}
		} else {
			FLT_REPORT(FLT_002, c_6D0BA, flt_crank_cam_sync)
		}
		if (!b_FD7A_15 && flt_crank_cam_sync) {
			b_FD76_12 = 1;
			b_FD7C_2 = 1;
			b_FD7A_15 = 1;
		}
	}
}

/* fmon_cam_sensor_diag (037 0x24D22): fault FLT_003, skipped while flt_crank_sensor, b_FD26_1 or b_FD7C_2. Error type 4 without
 * b_FD7C_5; with it, i_FBDF outside 0x0E..0x1A (b_FD7C_6) or 0x4A..0x56 counts v_41FFC / v_41FFA up with error
 * type 8. Any error sets b_FD3A_3. Reported with the counting debounce c_70A3C/c_70A81 into b_FDB2_3. */
extern volatile uint8 i_FBDF;    /* also used by isr_bank_F698.s; each compare rereads it */
extern bit b_FD3A_3, b_FD7C_2, b_FD7C_6, b_FDB2_3;
extern const uint8 c_70A3C, c_70A81, c_6D0D0[];
void fmon_cam_sensor_diag(void) /* 430069: 0x24912; name inferred */
{
	if (flt_crank_sensor || b_FD26_1 || b_FD7C_2)
		return;
	if (b_FD7C_5) {
		if (b_FD7C_6) {
			if (i_FBDF < 0x0E || i_FBDF > 0x1A) {
				v_41FFC++;
				b_FD3A_3 = 1;
				fmon_fault_type = 8;
			}
		} else {
			if (i_FBDF < 0x4A || i_FBDF > 0x56) {
				v_41FFA++;
				b_FD3A_3 = 1;
				fmon_fault_type = 8;
			}
		}
	} else {
		b_FD3A_3 = 1;
		fmon_fault_type = 4;
	}
	FLT_REPORT4(FLT_003, c_6D0D0, c_70A3C, c_70A81, b_FDB2_3)
}

extern uint8 v_401CE, v_4007F, i_FBB1[];
extern volatile uint8 x_E33B;   /* volatile: written outside the task (fmon_load_cond_fsm_diag does not keep its loads) */
extern uint16 x_E2B8[], x_E4C0[];
extern bit b_FDB8_10, b_FDB8_11;
extern const uint8 c_70B3F, c_70BF5;
extern const uint16 c_70114, c_70116, c_70118, c_7011A;
extern const uint8 c_6C7B8[];

void fmon_misfire_cyl_diag(void) /* 430069: 0x2BC4A; name inferred */
{
	uint16 i;

	if (opst_start)
		v_401CB = c_70B3F * 6;
	else if (v_401CB != 0)
		v_401CB--;
	if (v_4007F > c_70BF5) {
		b_FD32_10 = 1;
	} else if (b_FD32_10 && v_4007F < c_70BF5) {
		b_FD32_10 = 0;
		for (i = 1; i < 6; i++)
			misfire_cyl_metric[i] = f_515C2(mul_u16_q15_sat(x_E2B8[i], misfire_cyl_metric[0]), c_70118, c_70116);
	}
	if ((uint16)cyl_idx_cur == 4)
		v_401CE = tab_dmap_bb_u8((uint16)c_6C7B8, v_4007F, x_E33B);
	i = cyl_idx_cur - 2;
	if (i > cyl_idx_cur)
		i += 6;
	if (!flag_igk_on)
		return;
	if (x_E4C0[i] & 0x8000)
		return;
	if (v_401CB != 0)
		return;
	if (!flt_crank_sensor && !flt_crank_cam_sync && !b_FDB8_10 && !b_FDB8_11 &&
	    !(i_FDB2[FLT_WORD(FLT_052 + i)] & FLT_BIT(FLT_052 + i))) {
		if (i == 0 || !b_FD32_10) {
			if (i_FBB1[i] == v_401CE)
				goto div;
			if (i_FBB1[i] > v_401CE) {
				misfire_cyl_metric[i] = f_51BFE(misfire_cyl_metric[i], c_70114);
				if (misfire_cyl_metric[i] >= c_70118)
					goto div;
				goto low;
			}
			misfire_cyl_metric[i] = f_51184(misfire_cyl_metric[i], c_7011A);
			if (misfire_cyl_metric[i] > c_70116)
				misfire_cyl_metric[i] = c_70116;
			goto div;
		}
		misfire_cyl_metric[i] = f_515C2(mul_u16_q15_sat(x_E2B8[i], misfire_cyl_metric[0]), c_70118, c_70116);
	} else if (misfire_cyl_metric[i] > 0x8000) {
		misfire_cyl_metric[i] = f_51BFE(misfire_cyl_metric[i], c_70114);
		if (misfire_cyl_metric[i] < 0x8000)
			misfire_cyl_metric[i] = 0x8000;
	} else if (misfire_cyl_metric[i] < 0x8000) {
		misfire_cyl_metric[i] = f_51184(misfire_cyl_metric[i], c_7011A);
		if (misfire_cyl_metric[i] > 0x8000)
			misfire_cyl_metric[i] = 0x8000;
	}
	return;
low:
	misfire_cyl_metric[i] = c_70118;
div:
	x_E2B8[i] = div_frac_u16_sat(misfire_cyl_metric[i] >> 1, misfire_cyl_metric[0]);
}

/* fmon_load_cond_fsm_diag: state machine fmon_load_fsm_state over two conditions, A = v_4007F above c_70C0F and B = x_E33B above c_70BD1.
   State 0 (neither) goes to 1 (A), 2 (B) or 3 (both). 1 and 2 go to 3 when the other one comes, and back to 0
   when theirs goes. In 3 the timer v_4076A runs; when it reaches c_70872 the pass count v_40163 goes up, and the
   machine waits in 4 (timer restarted). At c_70A85 passes it reports fault 146 (error type 1) and latches 7. 3
   and 4 go to 5 (only B) or 6 (only A); 5 and 6 return to 0 when the remaining condition goes. b_FD28_1 latches
   7 at once and reports. */
extern const uint8 c_6DD1A[], c_70C0F, c_70BD1, c_70A85;
extern const uint16 c_70872;
#pragma c166cc swtab 6C5E6
void fmon_load_cond_fsm_diag(void) /* 430069: 0x240B6; name inferred */
{
	if (fmon_load_fsm_state == 7)
		return;
	if (b_FD28_1)
		goto latch;
	switch (fmon_load_fsm_state) {
	case 0:
		if (v_4007F > c_70C0F) {
			if (x_E33B > c_70BD1)
				goto to3;
			fmon_load_fsm_state = 1;
		} else {
			if (x_E33B <= c_70BD1)
				break;
			goto to2;
		}
		break;
	case 1:
		if (v_4007F <= c_70C0F)
			fmon_load_fsm_state = 0;
		else if (x_E33B > c_70BD1)
			fmon_load_fsm_state = 3;
		break;
	case 2:
		if (x_E33B <= c_70BD1)
			fmon_load_fsm_state = 0;
		else if (v_4007F > c_70C0F)
			fmon_load_fsm_state = 3;
		break;
	case 3:
		if (v_4007F <= c_70C0F) {
			if (x_E33B <= c_70BD1) {
				fmon_load_fsm_state = 0;
				v_4076A = 0;
			} else {
				fmon_load_fsm_state = 5;
				v_4076A = 0;
			}
		} else if (x_E33B <= c_70BD1) {
			fmon_load_fsm_state = 6;
			v_4076A = 0;
		} else {
			v_4076A++;
			if (v_4076A >= c_70872) {
				v_40163++;
				if (v_40163 >= c_70A85) {
					fmon_fault_type = 1;
					FLT_REPORT(FLT_146, c_6DD1A, b_FDC4_2)
					fmon_load_fsm_state = 7;
				} else {
					fmon_load_fsm_state = 4;
					v_4076A = 0;
				}
			}
		}
		break;
	case 4:
		if (v_4007F <= c_70C0F) {
			if (x_E33B <= c_70BD1)
				fmon_load_fsm_state = 0;
			else
				fmon_load_fsm_state = 5;
		} else if (x_E33B <= c_70BD1)
			fmon_load_fsm_state = 6;
		break;
	case 5:
		if (x_E33B <= c_70BD1)
			fmon_load_fsm_state = 0;
		break;
	case 6:
		if (v_4007F <= c_70C0F)
			fmon_load_fsm_state = 0;
		break;
	}
	return;
to2:
	fmon_load_fsm_state = 2;
	return;
latch:
	fmon_load_fsm_state = 7;
	FLT_REPORT(FLT_146, c_6DD1A, b_FDC4_2)
	return;
to3:
	fmon_load_fsm_state = 3;
}

/* fmon_ee_fault_debounce (037 f37_247BE): two EEPROM error debouncers.  On its request bit the counter v_40480 / v_40481 rises
   by c_70A5E (f_51174, saturating) and at c_70AA9 latches sys_ee_fault_flags bit 10 / 11; with no request it counts down and
   clears the bit at 0.  Each change is reported (fmon_report_ee) into b_FDBA_10, its v_410E8 bit cleared once
   tested.  The second counter is skipped while b_FD7E_10 or b_FD7E_11 is set. */
extern const uint8 c_70A5E, c_70AA9;
#define F2428C_REP(m) \
    { \
        fmon_report_ee(m); \
        b_FDBA_10 = fmon_fault_active; \
        if (v_4155C & 0x20) \
            v_410E8 &= VSEL(0xFBFF, 0xFFBF); \
    }
void fmon_ee_fault_debounce(void) /* 430069: 0x2428C; name inferred */
{
    if (b_FD84_1) {
        b_FD84_1 = 0;
        v_40480 = f_51174(v_40480, c_70A5E);
        if (v_40480 >= c_70AA9) {
            v_40480 = c_70AA9;
            sys_ee_fault_flags |= 0x0400;
            F2428C_REP(0x0400)
        }
    } else if (v_40480 != 0) {
        v_40480--;
        if (v_40480 == 0) {
            sys_ee_fault_flags &= ~0x0400;
            F2428C_REP(0x0400)
        }
    }
    if (b_FD7E_10 || b_FD7E_11)
        return;
    if (b_FD82_8) {
        b_FD82_8 = 0;
        v_40481 = f_51174(v_40481, c_70A5E);
        if (v_40481 >= c_70AA9) {
            v_40481 = c_70AA9;
            sys_ee_fault_flags |= 0x0800;
            F2428C_REP(0x0800)
        }
    } else if (v_40481 != 0) {
        v_40481--;
        if (v_40481 == 0) {
            sys_ee_fault_flags &= ~0x0800;
            F2428C_REP(0x0800)
        }
    }
}
#pragma c166cc swtab off

#if SW_VERSION == 430069   /* 430069 only: the task at 0x58740 calls it after fmon_flt012_cycle_diag; its 430037 twin (0x2DA3C) calls neither */
/* fmon_cat_warm_diag: fault 13. Skipped while opst_stop or opst_start. Blocking conditions latch b_FD54_7; once b_FD54_6 (done)
   or b_FD54_7 is set it does nothing more. Inside the window v_40450 in (c_70D1C, c_70D1B) and v_401A4 in
   (c_70D4D, c_70D4C) it tracks the max v_404A0 and min v_404A1 of v_40439. A spread v_4049F of at least c_70CE2
   ends the test (b_FD54_4, no fault). Otherwise b_FD54_8 follows a delay v_41AF2, and while it is set the
   32-bit count v_41AEE runs down; at 0 fault 13 is reported with error type 8. Outside the window: fault 13 with
   error type 1 when v_40450 < c_70D1A, v_401A4 < c_70D4D and v_4043A - v_40450 (signed) is above c_70D1D, and
   b_FD54_5. Either end sets b_FD54_6. */
extern uint8 v_40439, v_40433;
extern const uint8 c_6D1AC[], c_70D1C, c_70D1B, c_70D4D, c_70D4C, c_70CE2, c_70D25, c_70B4C, c_70DEE, c_70D1A, c_70D1D;
extern const uint16 c_707BE, c_706C6;
void fmon_cat_warm_diag(void) /* 430069: 0x5E060; name inferred */
{
	if (opst_stop)
		return;
	if (opst_start)
		return;
	if (!flag_igk_on || flt_tco_model_ok || b_FDB2_6 || flt_tia_plaus || b_FDC0_9 || b_FDC4_3)
		b_FD54_7 = 1;
	if (b_FD54_6)
		return;
	if (b_FD54_7)
		return;
	if (v_40450 > c_70D1C && v_40450 < c_70D1B && v_401A4 > c_70D4D && v_401A4 < c_70D4C) {
		if (v_40439 > v_404A0)
			v_404A0 = v_40439;
		else if (v_40439 < v_404A1)
			v_404A1 = v_40439;
		v_4049F = sub_u8_sat(v_404A0, v_404A1);
		if (v_4049F >= c_70CE2) {
			b_FD54_4 = 1;
		} else {
			if ((v_40433 > c_70D25 || eng_therm_lim_stage > c_70B4C) && !b_FD54_8) {
				if (opst_part_load && x_E0E4 > c_707BE && v_4047F >= c_70DEE) {
					if (v_41AF2 != 0)
						v_41AF2--;
					if (v_41AF2 > 0)
						goto clr8;
					b_FD54_8 = 1;
				} else {
					v_41AF2 = add_u16_sat(v_41AF2, c_706C6);
					if (tab_dmap_bb_u16(0x61D0, v_40450, v_401A4) <= v_41AF2)
						v_41AF2 = tab_dmap_bb_u16(0x61D0, v_40450, v_401A4);
				}
				goto run8;
			clr8:
				b_FD54_8 = 0;
			}
		run8:
			/* the zero tests OR the two halves of v_41AEE (`mov r4, [lo]; or r4, [hi]`), not the LZOR copy */
			if (b_FD54_8) {
				if ((uint16)v_41AEE | (uint16)(v_41AEE >> 16))
					v_41AEE--;
				if (!((uint16)v_41AEE | (uint16)(v_41AEE >> 16))) {
					fmon_fault_type = 8;
					FLT_REPORT(FLT_013, c_6D1AC, b_FDB2_13)
					b_FD54_4 = 1;
				}
			}
		}
	} else {
		if (v_40450 < c_70D1A && v_401A4 < c_70D4D && (uint8)(sub_s8_sat(v_4043A, v_40450) + 0x80) > c_70D1D)
			fmon_fault_type = 1;
		FLT_REPORT(FLT_013, c_6D1AC, b_FDB2_13)
		b_FD54_5 = 1;
	}
	if (b_FD54_4 || b_FD54_5)
		b_FD54_6 = 1;
}
#endif

/* fmon_o2_heater_diag: per-bank monitor (the bank alternates each call through b_FD42_12; p is that bank's record).
 * Status bits live in i_vol_u16_FDAE (saved in m_40D4C); faults FLT_127..FLT_132. */
extern volatile uint16 i_vol_u16_FDAE;
extern volatile uint8 x_E14B;   /* reread for each compare */
extern uint16 x_E324;
extern bit b_FD42_12, b_FDB2_3;
extern bit b_FDBC_14, b_FDB6_0, b_FDBC_15;
extern bit b_FDB6_10, b_FDAE_3, b_FDAE_7;
extern const uint8 c_70D2E, c_70C38, c_70DA8, c_70A7A, c_70AC5, c_70DA2, c_70A7B, c_70AC6, c_70DA1, c_70DB0;
extern const uint8 c_70B8E, c_70B8F, c_70C71, c_70DA0;
extern const uint16 c_70750, c_70752, c_70762, c_7075E;
extern const uint8 c_6DBA4[], c_6DBBA[], c_6DB78[], c_6DB8E[], c_6DBD0[], c_6DBE6[];
extern uint8 sub_u8_sat(uint8 a, uint8 b);
extern uint8 mul_u16_shr8(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);
/* 430037 has no vb_adc_raw > c_70C38 test */
#if SW_VERSION == 430037
#define FBD5_OK 1
#else
#define FBD5_OK (vb_adc_raw > c_70C38)
#endif
void fmon_o2_heater_diag(void) /* 430069: 0x3BF6A; 430037: 0x3E190; name inferred */
{
	struct bank_b *p;

	b_FD42_12 ^= 1;
	if ((cfg_cat_1bank_2o2 && !b_FD42_12) || cfg_cat_2bank_4o2) {
		if (b_FD42_12)
			p = bkb_40C6A + 1;
		else
			p = bkb_40C6A;
		i_vol_u16_FDAE = p->m_40D4C;
		if (!flt_crank_sensor && !flt_crank_cam_sync && !b_FDB2_3 && !flt_tco_plaus && !flt_maf_sensor && !flag_vs_valid && vanos_bank_a_state != 3 && !flt_tps_plaus &&
		    !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6 && !flt_sa_valve_stage && !b_FDC2_13 &&
		    !b_FDC2_15 && !sa_pump_relay_cmd && !flt_sa_flow_diag &&
		    !((b_FD42_12 || b_FDBC_14 || b_FDB4_9 || flt_o2_heat_dn_b1 || b_FDB6_0 || flt_o2_up_b1_stuck || flt_o2_dn_bank1) &&
		      (!b_FD42_12 || b_FDBC_15 || b_FDB4_11 || flt_o2_heat_dn_b2 || b_FDB6_10 || flt_o2_up_b2_stuck || flt_o2_dn_bank2))) {
			if ((p->m_40D25 & 0x60) == 0 && (p->m_40C6E & 0x40) != 0 && x_E14B > c_70D2E && FBD5_OK) {
				scratch_bit0 = 1;
				if (scratch_bit4) {
					if (v_40FEC >= c_70750 && v_40FEA >= c_70752 && FBD5_OK) {
						if (sub_u8_sat(p->m_40D27, p->m_40D4F) < c_70DA8)
							fmon_fault_type = 8;
						if (!b_FD42_12) {
							FLT_REPORT4(FLT_129, c_6DBA4, c_70A7A, c_70AC5, b_FDC2_1)
						} else {
							FLT_REPORT4(FLT_130, c_6DBBA, c_70A7A, c_70AC5, b_FDC2_2)
						}
						scratch_bit4 = 0;
					}
				} else if (b_FDAE_3 && v_40FEA >= c_70752 && FBD5_OK &&
					   ((!b_FD42_12 && !flt_o2_dn_bank1) || (b_FD42_12 && !flt_o2_dn_bank2))) {
					if (p->m_40D27 > c_70DA2)
						fmon_fault_type = 8;
					if (!b_FD42_12) {
						FLT_REPORT4(FLT_127, c_6DB78, c_70A7B, c_70AC6, b_FDC0_15)
					} else {
						FLT_REPORT4(FLT_128, c_6DB8E, c_70A7B, c_70AC6, b_FDC2_0)
					}
					b_FDAE_3 = 0;
				}
				if (!b_FDAE_7) {
					if (!((b_FD42_12 || flt_o2_dn_bank1 || b_FDC2_1 || b_FDC0_15) &&
					      (!b_FD42_12 || flt_o2_dn_bank2 || b_FDC2_2 || b_FDC2_0))) {
						if (opst_puc && !scratch_bit5 && x_E324 > c_70762 && x_E324 < c_7075E &&
						    p->m_40D4E > c_70DA1 && sub_u8_sat(p->m_40D28, p->m_40D50) <= c_70DB0) {
							scratch_bit1 = 1;
							if (p->m_40D28 < mul_u16_shr8(p->m_40D4E, c_70B8E)) {
								if (p->m_40D28 >= mul_u16_shr8(p->m_40D4E, c_70B8F)) {
									p->m_40D52++;
									if (p->m_40D52 < 1)
										p->m_40D52 = (uint8)ONES_FF1E;
									if (x_E324 < v_40FEE)
										v_40FEE = x_E324;
								} else {
									p->m_40D4D++;
									if (p->m_40D4D < 1)
										p->m_40D4D = (uint8)ONES_FF1E;
									tab_axis_x_u16(VSEL(0x001D189A, 0x001D164E), v_40FEE);
									p->m_40D54 = f_51184(p->m_40D54, div_frac_u16_sat(p->m_40D52 >> 1, tab_curve_u8(VSEL(0x001E1161, 0x001E0EE4))) >> 8);
									p->m_40D51 = p->m_40D54 / p->m_40D4D;
									if (p->m_40D4D > c_70C71) {
										if (!b_FD42_12) {
											if (p->m_40D51 < c_70DA0)
												FLT_CLR(v_4110C, FLT_131);
											else
												fmon_fault_type = 8;
											FLT_REPORT(FLT_131, c_6DBD0, b_FDC2_3)
										} else {
											if (p->m_40D51 < c_70DA0)
												FLT_CLR(v_4110C, FLT_132);
											else
												fmon_fault_type = 8;
											FLT_REPORT(FLT_132, c_6DBE6, b_FDC2_4)
										}
										b_FDAE_7 = 1;
									}
									scratch_bit5 = 1;
								}
							}
						} else {
							scratch_bit1 = 0;
							scratch_bit5 = 1;
						}
					} else {
						scratch_bit1 = 0;
						scratch_bit5 = 1;
						b_FDAE_7 = 1;
					}
				}
			} else {
				scratch_bit0 = 0;
				b_FDAE_3 = 0;
				scratch_bit4 = 0;
				scratch_bit1 = 0;
				if ((!b_FD42_12 && flt_o2_dn_bank1) || (b_FD42_12 && flt_o2_dn_bank2)) {
					scratch_bit5 = 1;
					b_FDAE_7 = 1;
				}
			}
		} else {
			scratch_bit0 = 0;
			b_FDAE_3 = 0;
			scratch_bit4 = 0;
			scratch_bit1 = 0;
			b_FDAE_7 = 1;
		}
		p->m_40D50 = p->m_40D28;
		p->m_40D4C = (uint8)i_vol_u16_FDAE;
	}
}

/* fmon_ign_coil_bank_diag (037 f37_399CA, twin by its caller call_stubs sched_chain_ign_lam_diag, compiled for both; bodies differ only in bit and
   data addresses): the mean of the six high bytes of x_u16_arr_E2F8 scaled by curve TB_f369DA_1 corrects x_E306
   (add_u16_s16_sat, limited to c_70C2B..c_70C2A in the high byte; 0x8000 while opst_stop/8 or b_FDB8_12/13);
   v_40C1C from curve TB_f369DA_2 times the high byte (saturating); the mean v_4021F of v_403A2[0..5] drives the
   hysteresis counters v_403D0 / v_403D1 (b_FD3A_11 low, b_FD3A_12 high), the count x_E314 (knk_ad_ee_loaded) and the
   fault reports 60 / 61 on bank masks 0x15 / 0x2A of v_403D8. */
struct f369da_hl { uint8 lo, hi; };
extern struct f369da_hl x_E2F8_hl[6];   /* 430069: 0xE2F8, x_u16_arr_E2F8 as low/high bytes */
extern uint8 x_E307, v_403A2[6], v_403D8;
extern uint16 x_E304, i_FE36;
extern const uint8 c_70C29, c_70C2A, c_70C2B, c_70BA1, c_70BA0, c_70BA2, c_7011E, c_7011C, c_70C15, c_70A4D, c_70A94;
extern const uint16 c_7068E, c_70120;
extern bit b_FDB8_12, b_FDB8_13, b_FD3A_11, b_FD3A_12, b_FD9E_11, b_FD9E_2, b_FD7C_2;
#define FLT_060     VSEL(60, 56)
#define FLT_061     VSEL(61, 57)
#define TB_f369DA_0   VSEL(0x001D0477, 0x001D0438)   /* n_32 axis */
#define TB_f369DA_1   VSEL(0x001D3CBB, 0x001D3AE0)
#define TB_f369DA_2   VSEL(0x001D2CA5, 0x001D2B52)
void fmon_ign_coil_bank_diag(void) /* 430069: 0x369DA; name inferred */
{
	uint16 t, s;
	tab_axis_x_u8(TB_f369DA_0, v_4007F);
	if (!opst_stop && !opst_start && !b_FDB8_12 && !b_FDB8_13) {
		s = 0;
		for (t = 0; t < 6; t++)
			s += x_E2F8_hl[t].hi;
		s /= 6;
		t = (s << 7) / tab_curve_u8(TB_f369DA_1);
		if (t > 0x00FF)
			t = 0x00FF;
		s = x_E306;
		t = (sint16)((sint16)(0x0080 - t) * c_70C29) >> 3;
		x_E306 = add_u16_s16_sat(x_E306, t);
		if (x_E307 > c_70C2A)
			x_E306 = c_70C2A << 8;
		else if (x_E307 < c_70C2B)
			x_E306 = c_70C2B << 8;
	} else
		s = x_E306 = 0x8000;
	t = (uint16)tab_curve_u8(TB_f369DA_2) * x_E307;
	if (t >= 0x7FFF) {
		v_40C1C = 0xFFFF;
		x_E306 = s;
	} else
		v_40C1C = t << 1;
	i_FE36 = ((uint32)v_40C1C * 0x12C0) >> 16;
	s = 0;
	for (t = 0; t < 6; t++)
		s += v_403A2[t];
	v_4021F = s = (uint16)(uint8)(s / 6);
	if (s > 0x0080)
		s = 0x0080;
	knk_ron_adapt_idx = s;
	if (b_FD9E_11 && !b_FD3A_13) {
		if (v_4021F > c_70BA1) {
			v_403D1 = c_7011E;
			if (!v_403D0) {
				b_FD3A_11 = 0;
				b_FD3A_12 = 1;
			} else {
				v_403D0--;
				b_FD3A_11 = 0;
				b_FD3A_12 = 0;
			}
		} else if (v_4021F < c_70BA0) {
			v_403D0 = c_7011C;
			if (!v_403D1) {
				b_FD3A_11 = 1;
				b_FD3A_12 = 0;
			} else {
				v_403D1--;
				b_FD3A_11 = 0;
				b_FD3A_12 = 0;
			}
		} else {
			v_403D1 = c_7011E;
			v_403D0 = c_7011C;
			b_FD3A_11 = 0;
			b_FD3A_12 = 0;
		}
	} else {
		v_403D1 = c_7011E;
		v_403D0 = c_7011C;
		b_FD3A_11 = 0;
		b_FD3A_12 = 0;
	}
	if (x_E304 > c_7068E && v_4021F < c_70BA2) {
		x_E314++;
		if (x_E314 < 1)
			x_E314 = 0xFFFF;
		if (x_E314 >= c_70120)
			knk_ad_ee_loaded = 1;
	} else
		x_E314 = 0;
	if (v_4007F > c_70C15 && b_FD9E_2 && !b_FD7C_1 && !b_FD7C_2) {
		if ((v_403D8 & 0x15) == 0x15) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_060, (const uint8 *)(c_6D08E + FLT_060), c_70A4D, c_70A94, b_FDB8_12)
		} else {
			FLT_REPORT4(FLT_060, (const uint8 *)(c_6D08E + FLT_060), c_70A4D, c_70A94, b_FDB8_12)
		}
		if ((v_403D8 & 0x2A) == 0x2A) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_061, (const uint8 *)(c_6D08E + FLT_061), c_70A4D, c_70A94, b_FDB8_13)
		} else {
			FLT_REPORT4(FLT_061, (const uint8 *)(c_6D08E + FLT_061), c_70A4D, c_70A94, b_FDB8_13)
		}
	}
}


extern bit b_FD7C_0;
extern sint8 v_40101;
extern void f_2B954(uint8 *p), f_22264(void), vanos_intake_target_step(void), vanos_exhaust_target_step(void);
extern uint16 f_51962(uint16 a, uint16 b);
extern uint8 f_51A16(uint16 a, uint16 b);


/* fmon_crank_flag_sync - run the two-byte FDA0 handshake (f_2B954) on this module's buffer
 * and latch the outcome bit into its status flag. Both programs build from
 * this file; per-version addresses come from the shared version map. */
void fmon_crank_flag_sync(void) /* 430069: 0x223E6; name inferred */
{
    f_2B954(v_411E6);
    flt_crank_sensor = fmon_fault_active;
}

extern uint8 v_4015A;
extern bit b_FD7C_2, P2_FFC0_14;

/* fmon_cam_pulse_count (037 0x229A6): Two event counters gated on b_FD7C_0 and
   the cam_pulse_diag_cnt state, then state-change codes pushed into the task_q_hi_buf queue. */
void fmon_cam_pulse_count(void) /* 430069: 0x22404; name inferred */
{
	if (!flt_crank_cam_sync && !b_FD26_1 && !b_FD7C_2 && b_FD7C_0) {
		if (cam_pulse_diag_cnt == 0 || cam_pulse_diag_cnt == 3) {
			if (b_FD7C_5) {
				if (v_41FF8 != x_E5AC) {
					v_41FF8 = v_41FF8 + 1;
					if (v_41FF8 != x_E5AC) {
						v_41FF4 += x_E5AC - v_41FF8;
						v_41FF8 = x_E5AC;
					}
				}
			} else
				v_41FF6++;
		}
	}
	if (v_40153 == 0) {
		if (cam_pulse_diag_cnt == 0 || cam_pulse_diag_cnt == 3) {
			task_q_hi_buf[task_q_hi_wr] = 0x20;
			task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
			if (task_q_hi_wr == task_q_hi_rd) {
				flag_task_q_hi_ovf = 1;
				task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
			}
		}
	} else if (cam_pulse_diag_cnt == 2 || cam_pulse_diag_cnt == 5) {
		uint8 st = cam_pulse_diag_cnt;

		v_4015A = st;
		if (P2_FFC0_14) {
			st |= 0x80;
			v_4015A = st;
		}
		if (!opst_start)
			v_40153--;
	}
	if (cam_pulse_diag_cnt == 1 || cam_pulse_diag_cnt == 4) {
		task_q_hi_buf[task_q_hi_wr] = 0x13;
		task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
		if (task_q_hi_wr == task_q_hi_rd) {
			flag_task_q_hi_ovf = 1;
			task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
		}
	}
}

/* fmon_crank_cam_step - first pass latches two working words and marks itself started;
 * every later pass runs the two follow-up steps and drops a status bit. Both
 * programs build from this file. */
void fmon_crank_cam_step(void) /* 430069: 0x224FA; name inferred */
{
    f_22264();
    if (b_FD7C_0) {
        fmon_crank_cam_sync_diag();
        vanos_intake_target_step();
        b_FD28_3 = 0;
    } else {
        b_FD7C_0 = 1;
        v_41FEE = x_E5AA;
        v_41FF8 = x_E5AC;
    }
}

void fmon_cam_sensor_step(void) /* 430069: 0x22522; name inferred */
{
	fmon_cam_sensor_diag();
	vanos_exhaust_target_step();
	b_FD7C_5 = 0;
}

/* fmon_maf_corr_plaus_diag (037 f37_3DFB8): plausibility of the air-mass correction x_E33B, fault FLT_116.  With fault reporting on
   and the window v_4007F in (c_70C13, c_70BFC), x_E33B in (c_70BD2, c_70BCE) and none of the blocking states, the
   ratio v_40FE8 = div_frac_u16_sat(x_E33B, x_E334) outside (c_7068A, c_70688) counts in v_4040A; every pass counts
   in v_40409.  After c_70C63 passes the fault is reported (error type 1 when v_4040A reached c_70C62; in 430037 only
   with flt_o2_up_b1_stuck or flt_o2_up_b2_stuck) and both counters restart.  Reporting off clears both counters. */
extern bit b_FDB2_3;
#if SW_VERSION == 430037
extern bit b_FD94_7, b37_FD48_5, b_FDB2_0, b_FDB2_15, b_FDB4_0;
extern uint16 v37_40BEC, v37_40D4A;
#else
extern bit b_FD42_6, b_FDB6_0, b_FDB6_10;
#endif
extern uint8 v_4007F, v_4040A, v_40409;
extern uint16 x_E334, v_40FE8;
extern const uint8 c_70BFC, c_70C13, c_70BCE, c_70BD2, c_70C63, c_70C62;
extern const uint16 c_7068A, c_70688;
void fmon_maf_corr_plaus_diag(void) /* 430069: 0x3BDB2; name inferred */
{
	if (flag_igk_on) {
		if (v_4007F < c_70BFC && v_4007F > c_70C13 && x_E33B < c_70BCE && x_E33B > c_70BD2 &&
#if SW_VERSION == 430037
		    !b_FD94_7 && ((v37_40BEC | v37_40D4A) & 1) == 1 && !b37_FD48_5 && !b_FDB2_0 &&
#endif
		    !flt_tia_plaus && !flt_cp_valve_stage && vanos_bank_a_state != 3 && !flt_crank_cam_sync && !b_FDB2_3 && !flt_vanos_any && !flt_tps_plaus && !flt_cp_purge_flow
#if SW_VERSION == 430069
		    && !flt_maf_sensor && b_FDB6_0 && b_FDB6_10
#endif
		    ) {
			v_40FE8 = div_frac_u16_sat(x_E33B, x_E334);
			if (v_40FE8 <= c_7068A || v_40FE8 >= c_70688)
				v_4040A++;
			v_40409++;
			if (v_40409 >= c_70C63) {
				if (v_4040A >= c_70C62) {
#if SW_VERSION == 430037
					if (flt_o2_up_b1_stuck || flt_o2_up_b2_stuck) {
#endif
					fmon_fault_type = 1;
					FLT_REPORT(FLT_116, (const uint8 *)(c_6D08E + FLT_116), b_FDC0_4)
#if SW_VERSION == 430037
					}
#endif
				} else {
					FLT_REPORT(FLT_116, (const uint8 *)(c_6D08E + FLT_116), b_FDC0_4)
				}
				v_4040A = 0;
				v_40409 = 0;
			}
		}
	} else {
		v_4040A = 0;
		v_40409 = 0;
	}
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
/* No 037 twin: (1) link order - 037 goes from ee_load/store_rec_v40492 straight to vanos.c ch_timers_reset; the 069
   run fmon_flt157_flag_sync, thr_flt992a_9936_reload, thr_flt9936_reload, fmon_tam_tco_plaus_diag, ee_load_rec_v404c1, fuel_v404c0_latch, tam_v404c1_latch, ee_store_rec_v404c1 has no 037 copy.
   (2) caller - the only call is at 069 0x589C4 (carved task 0x58740, after `calls 0D:9348`); its 037 twin 0x2DA3C
   (calls f37_2496E where 069 calls adc_oil_or_sw_debounce) ends with the same E338 counter step and `rets`, with neither call.
   (3) body - absdiff_s16_nosat (0x51BBA) has no byte copy in 037 and its only callers are 0x3F7C2/0x3F7D8 here. */
/* fmon_tam_tco_plaus_diag: the run step of the thr_flt992a_9936_reload monitor (bits of i_FD6A). Debounces fault 156 (FLT_REPORT4, error type 4
   while can_rx_slot1_valid and not b_FDBA_14); then, while none of b_FD6A_11/10 and opst_stop/8 is set, collects the
   conditions b_FD6A_9 (v_4043E run out), b_FD6A_10 (any blocking flag), b_FD6A_11 (v_40101/v_404C1 too far from
   v_404C0), b_FD6A_7 (v_404BF passes of a large absdiff_s16), b_FD6A_8 (v_41B6E passes above a speed); with 9, 8
   and 7 all set it reports fault 157 with error type 8. b_FD6A_6 follows b_FDC4_12 | b_FDC4_13. */
extern void fmon_report_tstinit(uint8 *a, const uint8 *b, uint8 c, uint8 d);
extern uint16 absdiff_s16_nosat(sint16 a, sint16 b);
extern sint8 v_404C0;
extern bit b_FDC0_9;
extern const uint8 c_6DDF6[], c_6DE0C[], c_70A61, c_70AAC, c_70E03, c_70CD0, c_70CD1, c_70D09, c_70CCF, c_70CC4,
	c_70DEA;
extern const sint8 c_70E38, c_70E34;
extern const uint16 c_70848, c_708B6, c_7092A;
void fmon_tam_tco_plaus_diag(void) /* 430069: 0x3F716; name inferred */
{
	if (flag_igk_on) {
		if (can_rx_slot1_valid && !b_FDBA_14)
			fmon_fault_type = 4;
		if (flag_igk_on) {
			fmon_report_tstinit(FMON_REC(FLT_156), c_6DDF6, c_70A61, c_70AAC);
			b_FDC4_12 = fmon_fault_active;
			if (!(FMON(FLT_156).st & FMON_ST_TESTED))
				goto run;
		} else {
			fmon_fault_type = 0;
			goto run;
		}
		FLT_CLR(v_410E0, FLT_156);
	}
run:
	if (!b_FD6A_11 && !b_FD6A_10 && !opst_stop && !opst_start) {
		if (v_4043E == 0 && b_FD4A_10 && b_FD54_6)
			b_FD6A_9 = 1;
		if (c_70E03 != 0 || can_rx_slot1_valid || flt_tco_model_ok || b_FDB2_11 || flt_vs_sensor || b_FDC0_9 || b_FDC4_3 || b_FDB2_12 ||
		    b_FD4A_12 || b_FDB2_13)
			b_FD6A_10 = 1;
		v_404BD = absdiff_s16_nosat(v_40101, v_404C0);
		if (v_404BD > c_70CD0 || (uint8)(absdiff_s16_nosat(v_404C1, v_404C0) > c_70CD1 ? 1 : 0))
			b_FD6A_11 = 1;
		if (c_70848 > t_ast && !b_FD6A_7 && v_406FA > c_708B6 && opst_idle && tco > c_70D09 &&
		    v_40101 > c_70E38 && v_40101 < c_70E34) {
			v_404BE = absdiff_s16((uint8)(f_51184(tco, tco_raw) >> 1), (uint16)sens_signed_u8_scale_4_3(v_40101));
			if (v_404BE > c_70CCF) {
				if (v_404BF < 0xFF)
					v_404BF++;
				if (v_404BF > c_70CC4)
					b_FD6A_7 = 1;
			}
		}
		if (vs > c_70DEA) {
			if (v_41B6E < 0xFFFF)
				v_41B6E++;
			if (v_41B6E > c_7092A)
				b_FD6A_8 = 1;
		}
		if (b_FD6A_9 && b_FD6A_8 && b_FD6A_7) {
			b_FD6A_11 = 1;
			fmon_fault_type = 8;
			FLT_REPORT(FLT_157, c_6DE0C, b_FDC4_13)
		}
	}
	if (flag_igk_on) {
		if (b_FDC4_12 || b_FDC4_13)
			b_FD6A_6 = 1;
		else
			b_FD6A_6 = 0;
	}
}
#endif

/* fmon_seed_cnt_414ff, fmon_seed_cnt_41523: leaf callbacks that copy half of the calibration byte c_70A93 into v_414FF / v_41523 */
extern const uint8 c_70A93;
extern uint8 v_414FF, v_41523;
void fmon_seed_cnt_414ff(void) /* 430069: 0x34C74; name inferred */ { v_414FF = c_70A93 >> 1; }
void fmon_seed_cnt_41523(void) /* 430069: 0x34C80; name inferred */ { v_41523 = c_70A93 >> 1; }

#if SW_VERSION == 430069   /* 430069 only, no 430037 code with the same instruction sequence */
/* fmon_crank_req_latch: on the b_FD7A_6 request, set b_FD28_3 and b_FD28_4 (and b_FD28_5 when b_FD28_2 is set); the request is always cleared */
extern bit b_FD7A_6, b_FD28_2, b_FD28_3, b_FD28_4, b_FD28_5;
void fmon_crank_req_latch(void) /* 430069: 0x2460E; name inferred */
{
    if (b_FD7A_6) {
        b_FD28_3 = 1;
        b_FD28_4 = 1;
        if (b_FD28_2)
            b_FD28_5 = 1;
    }
    b_FD7A_6 = 0;
}

#endif


/* fmon_crank_cnt_half_seed: sets the v_40152 count to half of c_70A80 plus one (no caller in the program area;
   the same value is the lower bound adc_pec7_scan_init raises v_40152 to). */
void fmon_crank_cnt_half_seed(void) /* 430069: 0x2252E; name inferred */
{
    v_40152 = (c_70A80 >> 1) + 1;
}

