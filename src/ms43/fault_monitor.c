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
extern uint16 v_411C4, v_u16_41246, v_4125E, v_41366;
extern uint8 v_u8_arr_410D6[];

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
                FLT_CLRI(fault_bits_2, k);
            else {
                if (b_FD1A_15 && (uint8)(t->b1 & 4))
                    f = (FMON_ST_NOCYC & f) | 1;
                f |= (FMON_ST_CYCLES & f) + 1;
                if ((f & FMON_ST_CYCLES) == FMON_ST_CYCLES) {
                    f |= FMON_ST_CONFIRMED;
                    fmon_capture_env(k);
                    FLT_CLRI(fault_bits_2, k);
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
                o->b9 = trt_lo_u8;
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
#if SW_GEN >= 430055 && SW_GEN < 430066
    fmon_obd_cycle_en = 0;
#else
    b_FD3C_4 = 0;
#endif
#if SW_GEN >= 430066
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
#if SW_GEN >= 430066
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
#if SW_GEN >= 430055
    flagrec_load(&v_41942);
    b_FDC4_14 = fmon_fault_active;
#endif
#if SW_GEN >= 430066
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
    if (!b_FD2A_5 && !(uint8)(4 & i) && !lv_mis_a_state) {
        v_411C2 = 0;
        v_411C4 = 0;
    }
    fac_ron_ad_inhibit = 0;
}

extern bit b_FD9E_0, b_FD9E_1;

/* fmon_mil_status_scan (037 f37_2F8F0; task table slot 24, 037 slot 22): over the reported faults fmem_active_ids[0 .. fmem_active_cnt): or together the st bytes of those whose
   definition word *c_6D080[k].p has bit 15, and note in lv_err_carb / lv_err_diag whether an active one (fmon_fault_active) has
   b_FDA0_4 set or clear.  Then, with fault reporting on and not (b_FD1A_15 without b_FD1A_14): b_FD22_1 = opst_stop;
   if opst_stop is clear, under b_FD1A_14 b_FD42_11 = b_FD2A_5 | MIL | lv_mis_a_state and lv_mil_on toggles on b_FD2A_5, else
   follows MIL | (can_rx_amt_state & 8) | lv_mis_a_state; without b_FD1A_14 b_FD42_11 = 0 and lv_mil_on = any active fault | (can_rx_amt_state & 8).
   With reporting off (or the b_FD1A_15 case) lv_mil_on = 0. */
void fmon_mil_status_scan(void) /* 430069: 0x2FDB4 */
{
    uint8 i;
    uint8 m;
    lv_err_carb = 0;
    lv_err_diag = 0;
    m = 0;
    for (i = 0; i < fmem_active_cnt; i++) {
        if (*c_6D080[fmem_active_ids[i]].p & 0x8000)
            m |= FMON(fmem_active_ids[i]).st;
        i_FDA0 = FMON(fmem_active_ids[i]).flags;
        if (fmon_fault_active) {
            if (!b_FDA0_4)
                lv_err_diag = 1;
            else
                lv_err_carb = 1;
        }
    }
    if (flag_igk_on && (b_FD1A_14 || !b_FD1A_15)) {
        if (!opst_stop) {
#if SW_GEN >= 430066
            b_FD22_1 = 0;
#endif
            if (b_FD1A_14) {
                if (b_FD2A_5 || (uint8)(FMON_ST_MIL & m) || lv_mis_a_state)
                    b_FD42_11 = 1;
                else
                    b_FD42_11 = 0;
                if (b_FD2A_5)
                    lv_mil_on ^= 1;
                else if ((uint8)(FMON_ST_MIL & m) || (uint8)(can_rx_amt_state & 8) || lv_mis_a_state)
                    lv_mil_on = 1;
                else
                    lv_mil_on = 0;
            } else {
                b_FD42_11 = 0;
                if (lv_err_carb || lv_err_diag || (uint8)(can_rx_amt_state & 8))
                    lv_mil_on = 1;
                else
                    lv_mil_on = 0;
            }
        } else
#if SW_GEN >= 430066
            b_FD22_1 = 1;
#else
            lv_mil_on = 1;
#endif
    } else
        lv_mil_on = 0;
}

void fmon_list_remove(uint8 *list, uint8 n, uint8 k) /* 430069: 0x2BB68 */
{
    for (k = k + 1; k < n; k = k + 1)
        *((list + k) - 1) = *(list + k);
    *((list + n) - 1) = 0;
}

struct bk3a { uint8 b0, b1, cnt, st3, nxt, st, v6, b7; uint16 w8, wA, wC; };
extern struct bk3a v_40F66, v_40F7E, v_40FA6, v_40FBE;
extern uint16 f_515C2(uint16 a, uint16 b, uint16 c);
extern uint16 v_41FEE, v_41FF8, x_E5AA, x_E5AC;
extern uint8 sub_u8_sat(uint8 a, uint8 b);
/* fmon_update_active_flags (037 0x24554): i_FDA0 = the flags of every stored fault fmem_active_ids[i] (i < fmem_active_cnt) whose definition's
   first word (*q2) has bit 14 set. With bit 6 of the result (fmon_fault_active), v_4016D counts up to c_t_min_etc and then sets
   b_FD26_11; without it, once none of nine condition bits is set, b_FD26_11 and v_4016D are cleared. */
extern uint8 v_4016D;
extern const uint8 c_t_min_etc; /* 430069: 0x70CAA */
void fmon_update_active_flags(void) /* 430069: 0x24022; name inferred */
{
    uint8 i;
    i_FDA0 = 0;
    for (i = 0; i < fmem_active_cnt; i++)
        if (*c_6D08E[fmem_active_ids[i]].q2 & 0x4000)
            i_FDA0 |= FMON(fmem_active_ids[i]).flags;
    if (fmon_fault_active) {
        if (v_4016D >= c_t_min_etc)
            b_FD26_11 = 1;
        else
            v_4016D++;
    } else if (!lv_mtc_diag_cur_off && !lv_n_lim_etc_lih && !lv_n_lim_etc_lih_rev && !lv_mtc_lih_cur_off && !lv_n_lim_req_mon && !flt_vanos_any && !lv_tps_lih_1_act &&
               !lv_tps_lih_2_act && !lv_pvs_err) {
        b_FD26_11 = 0;
        v_4016D = 0;
    }
}

/* fmon_output_stage_diag (430069: 0x22842; 430037: 0x22DA8): per-pass fault checks of the bank records and the related
   counters.  430037 differs in a few tests (no v_401F2 = maf_kgh >> 4, no vb_adc_raw > c_70C38 gate, no
   pad0[3] == 5 test on the bank records, an extra b_FDEA_12 test before ctr_learn_sap_ok++), and clears
   b_FDEC_13/b_FDEA_13 before b_FDEC_10 instead of at the end. */
inline bit nzw(uint16 x) { return x != 0; }   /* as in can.c, dmtl.c */
/* fault numbers this function uses that faults.h does not name yet (430069, 430037) */
extern bit b_FDEC_0;
extern bit b_FDEA_0;
extern bit b_FDEC_2;
extern bit b_FDEA_2;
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

extern uint8 ctr_learn_sap; /* 430069: 0x4015B */
extern uint8 ctr_learn_sap_ok; /* 430069: 0x4015C */
extern uint8 v_40168, v_40169, v_4016A, v_4016B, v_4016C;
extern const uint8 c_abc_inc_lsh_up; /* 430069: 0x70A4F */
extern const uint8 c_abc_max_lsh_up; /* 430069: 0x70A97 */
extern const uint8 c_abc_inc_lsh_down; /* 430069: 0x70A4E */
extern const uint8 c_abc_max_lsh_down; /* 430069: 0x70A96 */
extern const uint8 c_abc_inc_vim; /* 430069: 0x70A78 */
extern const uint8 c_abc_max_vim; /* 430069: 0x70AC3 */
extern const uint8 c_abc_inc_ect; /* 430069: 0x70A43 */
extern const uint8 c_abc_max_ect; /* 430069: 0x70A8A */
extern const uint8 c_abc_inc_ef; /* 430069: 0x70A45 */
extern const uint8 c_abc_max_ef; /* 430069: 0x70A8C */
extern const uint8 c_abc_inc_rly_accout; /* 430069: 0x70A59 */
extern const uint8 c_abc_max_rly_accout; /* 430069: 0x70AA4 */
extern const uint8 c_abc_inc_sap; /* 430069: 0x70A5C */
extern const uint8 c_abc_max_sap; /* 430069: 0x70AA7 */
extern const uint8 c_abc_inc_sav; /* 430069: 0x70A5D */
extern const uint8 c_abc_max_sav; /* 430069: 0x70AA8 */
extern const uint8 c_abc_inc_ecf; /* 430069: 0x70A42 */
extern const uint8 c_abc_max_ecf; /* 430069: 0x70A89 */
extern const uint8 c_abc_inc_dmtl; /* 430069: 0x70A41 */
extern const uint8 c_abc_max_dmtl; /* 430069: 0x70A88 */
extern const uint8 c_abc_inc_vdmtl; /* 430069: 0x70A77 */
extern const uint8 c_abc_max_vdmtl; /* 430069: 0x70AC2 */
extern const uint8 c_6D246[], c_6D272[], c_6D29E[], c_6D2CA[], c_6DADE[], c_6DAF4[], c_6D6D4[], c_6D624[];
extern const uint8 c_6D88C[], c_6D876[], c_6DAC8[];
extern uint8 v_40166, v_40167;
extern const uint8 c_6D46C[], c_6D482[], c_6D498[], c_6D4AE[], c_6D4C4[], c_6D4DA[], c_6D4F0[], c_6D63A[];
extern const uint8 c_abc_inc_cps; /* 430069: 0x70A3E */
extern const uint8 c_abc_max_cps; /* 430069: 0x70A83 */
extern const uint8 c_abc_inc_iv; /* 430069: 0x70A4B */
extern const uint8 c_abc_max_iv; /* 430069: 0x70A92 */
extern const uint8 c_abc_inc_rly_efp; /* 430069: 0x70A5A */
extern const uint8 c_abc_max_rly_efp; /* 430069: 0x70AA5 */
extern bit b_FDE4_6, b_FDE2_6, b_FDE0_6;
extern bit b_FDEA_5, b_FDEC_5, b_FDBA_2;
extern void fmon_mil_select_and_lambda_reset(void);

extern void f_2B666(struct fmon *o, const uint8 *t, uint8 c, uint8 d);
extern const uint8 c_6D5E2[], c_6D5F8[], c_6D650[], c_6D692[];
extern const uint8 c_abc_inc_isa_1; /* 430069: 0x70A49 */
extern const uint8 c_abc_max_isa_1; /* 430069: 0x70A90 */
extern const uint8 c_abc_inc_isa_2; /* 430069: 0x70A4A */
extern const uint8 c_abc_max_isa_2; /* 430069: 0x70A91 */
extern const uint8 c_abc_inc_ivvt; /* 430069: 0x70A4C */
extern const uint8 c_vb_ivvt_diag; /* 430069: 0x70D86 */
extern uint8 v_4015D, v_4015E, v_401F2;
extern bit b_FDEA_4, b_FDEC_4;
extern bit b_FDE0_12, b_FDE2_12, b_FDE4_12, b_FDE0_14, b_FDE2_14, b_FDE4_14;
extern bit b_FDE0_15, b_FDE2_15, b_FDE4_15, b_FDE0_13, b_FDE2_13, b_FDE4_13;

#define MYCHECK(n, c, k1, k2, b) f_2B666(FMON_REC(n), c, k1, k2); b = fmon_fault_active; if (FMON(n).st & FMON_ST_TESTED) FLT_CLR(fault_bits_1, n);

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
#if SW_GEN >= 430055
		v_401F2 = maf_kgh >> 4;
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
			MYCHECK(FLT_062, c_6D5E2, c_abc_inc_isa_1, c_abc_max_isa_1, flt_vanos_in_stage)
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
			MYCHECK(FLT_063, c_6D5F8, c_abc_inc_isa_2, c_abc_max_isa_2, flt_vanos_ex_stage)
		} else
			i_FC0B--;
		if (flt_vanos_in_stage && (uint8)(FMON(FLT_062).flags & 2))
			b_FDAC_10 = 1;
		else
			b_FDAC_10 = 0;
		if (vb_adc_raw > c_vb_ivvt_diag) {
			if (!b_FD38_13) {
				if (i_FC09 == 0) {
					TYPE3(15)
					MYCHECK(FLT_067, c_6D650, c_abc_inc_ivvt, c_abc_max_ivvt, b_FDBA_3)
				} else
					i_FC09--;
			}
			if (!b_FD38_12) {
				if (i_FC08 == 0) {
					TYPE3(13)
					MYCHECK(FLT_070, c_6D692, c_abc_inc_ivvt, c_abc_max_ivvt, b_FDBA_6)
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
				MYCHECK(FLT_045, c_6D46C, c_abc_inc_cps, c_abc_max_cps, flt_cp_valve_stage)
			} else
				i_FC0C--;
			if (n_32 >= 10 && v_4046A == 0) {
				if ((cyl_fuel_cut_mask & 1) == 0) {
					if (i_FBFE == 0) {
						TYPE3(3)
						MYCHECK(FLT_046, c_6D482, c_abc_inc_iv, c_abc_max_iv, b_FDB6_14)
					} else
						i_FBFE--;
				} else if (i_FBFE <= 2)
					i_FBFE = 2;
				if ((cyl_fuel_cut_mask & 2) == 0) {
					if (i_FBFF == 0) {
						TYPE3(0)
						MYCHECK(FLT_047, c_6D498, c_abc_inc_iv, c_abc_max_iv, b_FDB6_15)
					} else
						i_FBFF--;
				} else if (i_FBFF <= 2)
					i_FBFF = 2;
				if ((cyl_fuel_cut_mask & 4) == 0) {
					if (i_FC00 == 0) {
						TYPE3(5)
						MYCHECK(FLT_048, c_6D4AE, c_abc_inc_iv, c_abc_max_iv, b_FDB8_0)
					} else
						i_FC00--;
				} else if (i_FC00 <= 2)
					i_FC00 = 2;
				if ((cyl_fuel_cut_mask & 8) == 0) {
					if (i_FC01 == 0) {
						TYPE3(4)
						MYCHECK(FLT_049, c_6D4C4, c_abc_inc_iv, c_abc_max_iv, b_FDB8_1)
					} else
						i_FC01--;
				} else if (i_FC01 <= 2)
					i_FC01 = 2;
				if ((cyl_fuel_cut_mask & 0x10) == 0) {
					if (i_FC02 == 0) {
						TYPE3(1)
						MYCHECK(FLT_050, c_6D4DA, c_abc_inc_iv, c_abc_max_iv, b_FDB8_2)
					} else
						i_FC02--;
				} else if (i_FC02 <= 2)
					i_FC02 = 2;
				if ((cyl_fuel_cut_mask & 0x20) == 0) {
					if (i_FC03 == 0) {
						TYPE3(2)
						MYCHECK(FLT_051, c_6D4F0, c_abc_inc_iv, c_abc_max_iv, b_FDB8_3)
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
						MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
						x_E626 |= 0x20;
					} else if (FMON(FLT_066).flags & 1) {
						MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
					}
				} else if (b_FDEC_5) {
					fmon_fault_type = 2;
					MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
				} else if (FMON(FLT_066).flags & 2) {
					MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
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
#if SW_GEN >= 430064
			if (vb_adc_raw > c_70C38)
#endif
			{
				if (v_40F66.v6 != 0
#if SW_GEN >= 430064
    && v_40F66.st3 == 5
#endif
    ) {
					if (i_FC06 == 0) {
						TYPE3(11)
						MYCHECK(FLT_020, c_6D246, c_abc_inc_lsh_up, c_abc_max_lsh_up, flt_o2_heat_up_b1)
					} else
						i_FC06--;
				}
				if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
					if (v_40F7E.v6 != 0
#if SW_GEN >= 430064
    && v_40F7E.st3 == 5
#endif
    ) {
						if (i_FC07 == 0) {
							TYPE3(8)
							MYCHECK(FLT_022, c_6D272, c_abc_inc_lsh_up, c_abc_max_lsh_up, flt_o2_heat_up_b2)
						} else
							i_FC07--;
					}
				}
				if (b_FD40_13) {
					if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
						if (v_40FA6.v6 != 0
#if SW_GEN >= 430064
    && v_40FA6.st3 == 5
#endif
    ) {
							if (i_FC04 == 0) {
								TYPE3(9)
								MYCHECK(FLT_024, c_6D29E, c_abc_inc_lsh_down, c_abc_max_lsh_down, flt_o2_heat_dn_b1)
							} else
								i_FC04--;
						}
					if (cfg_cat_2bank_4o2) {
						if (v_40FBE.v6 != 0
#if SW_GEN >= 430064
    && v_40FBE.st3 == 5
#endif
    ) {
							if (i_FC05 == 0) {
								TYPE3(10)
								MYCHECK(FLT_026, c_6D2CA, c_abc_inc_lsh_down, c_abc_max_lsh_down, flt_o2_heat_dn_b2)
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
						fmon_mil_select_and_lambda_reset();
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
						fmon_mil_select_and_lambda_reset();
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
					fmon_mil_select_and_lambda_reset();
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
				fmon_mil_select_and_lambda_reset();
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
			if (lv_vim) {
				if (b_FDEA_13) {
					fmon_fault_type = 1;
					MYCHECK(FLT_120, c_6DADE, c_abc_inc_vim, c_abc_max_vim, b_FDC0_8)
					x_E626 |= 0x2000;
				} else if (FMON(FLT_120).flags & 1) {
					MYCHECK(FLT_120, c_6DADE, c_abc_inc_vim, c_abc_max_vim, b_FDC0_8)
				}
			} else if (b_FDEC_13) {
				fmon_fault_type = 2;
				MYCHECK(FLT_120, c_6DADE, c_abc_inc_vim, c_abc_max_vim, b_FDC0_8)
			} else if (FMON(FLT_120).flags & 2) {
				MYCHECK(FLT_120, c_6DADE, c_abc_inc_vim, c_abc_max_vim, b_FDC0_8)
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
			MYCHECK(FLT_121, c_6DAF4, c_abc_inc_ect, c_abc_max_ect, b_FDC0_9)
		} else
			i_FC11--;
		if (b_FD1C_1) {
			if (i_FC17 == 0) {
				if (lv_im_ef) {
					if (b_FDEA_6) {
						fmon_fault_type = 1;
						MYCHECK(FLT_073, c_6D6D4, c_abc_inc_ef, c_abc_max_ef, b_FDBA_9)
						x_E626 |= 0x40;
					} else if (FMON(FLT_073).flags & 1) {
						MYCHECK(FLT_073, c_6D6D4, c_abc_inc_ef, c_abc_max_ef, b_FDBA_9)
					}
				} else if (b_FDEC_6) {
					fmon_fault_type = 2;
					MYCHECK(FLT_073, c_6D6D4, c_abc_inc_ef, c_abc_max_ef, b_FDBA_9)
				} else if (FMON(FLT_073).flags & 2) {
					MYCHECK(FLT_073, c_6D6D4, c_abc_inc_ef, c_abc_max_ef, b_FDBA_9)
				}
			} else
				i_FC17--;
		}
		if (i_FC19 == 0) {
			if (flag_afterrun_req) {
				if (b_FDEA_5) {
					fmon_fault_type = 1;
					MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
					x_E626 |= 0x20;
				} else if (FMON(FLT_066).flags & 1) {
					MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
				}
			} else if (b_FDEC_5) {
				fmon_fault_type = 2;
				MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
			} else if (FMON(FLT_066).flags & 2) {
				MYCHECK(FLT_066, c_6D63A, c_abc_inc_rly_efp, c_abc_max_rly_efp, b_FDBA_2)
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
						MYCHECK(FLT_065, c_6D624, c_abc_inc_rly_accout, c_abc_max_rly_accout, b_FDBA_1)
						x_E626 |= 0x200;
					} else if (FMON(FLT_065).flags & 1) {
						MYCHECK(FLT_065, c_6D624, c_abc_inc_rly_accout, c_abc_max_rly_accout, b_FDBA_1)
					}
				} else if (b_FDEC_9) {
					fmon_fault_type = 2;
					MYCHECK(FLT_065, c_6D624, c_abc_inc_rly_accout, c_abc_max_rly_accout, b_FDBA_1)
				} else if (FMON(FLT_065).flags & 2) {
					MYCHECK(FLT_065, c_6D624, c_abc_inc_rly_accout, c_abc_max_rly_accout, b_FDBA_1)
				}
			} else
				i_FC13--;
		}
		if (sa_diag_ee_ready) {
		if (i_FC15 == 0) {
				if (sa_pump_relay_cmd) {
					if (b_FDEA_12) {
						fmon_fault_type = 1;
						MYCHECK(FLT_093, c_6D88C, c_abc_inc_sap, c_abc_max_sap, flt_sa_pump_stage)
						x_E626 |= 0x1000;
					} else if (FMON(FLT_093).flags & 1) {
						MYCHECK(FLT_093, c_6D88C, c_abc_inc_sap, c_abc_max_sap, flt_sa_pump_stage)
					}
				} else if (b_FDEC_12) {
					fmon_fault_type = 2;
					MYCHECK(FLT_093, c_6D88C, c_abc_inc_sap, c_abc_max_sap, flt_sa_pump_stage)
				} else if (FMON(FLT_093).flags & 2) {
					MYCHECK(FLT_093, c_6D88C, c_abc_inc_sap, c_abc_max_sap, flt_sa_pump_stage)
				}
			} else
				i_FC15--;
		if (i_FC18 == 0) {
				if (sa_valve_cmd) {
					if (b_FDEA_1) {
						fmon_fault_type = 1;
						MYCHECK(FLT_092, c_6D876, c_abc_inc_sav, c_abc_max_sav, flt_sa_valve_stage)
						x_E626 |= 2;
					} else if (FMON(FLT_092).flags & 1) {
						MYCHECK(FLT_092, c_6D876, c_abc_inc_sav, c_abc_max_sav, flt_sa_valve_stage)
					}
				} else if (b_FDEC_1) {
					fmon_fault_type = 2;
					MYCHECK(FLT_092, c_6D876, c_abc_inc_sav, c_abc_max_sav, flt_sa_valve_stage)
				} else if (FMON(FLT_092).flags & 2) {
					MYCHECK(FLT_092, c_6D876, c_abc_inc_sav, c_abc_max_sav, flt_sa_valve_stage)
				}
			} else
				i_FC18--;
		} else if (b_FD1C_8) {
			if (ctr_learn_sap < 10) {
				ctr_learn_sap++;
#if SW_GEN >= 430055
				if (!b_FDEC_12)
#else
				if (!b_FDEA_12 && !b_FDEC_12)
#endif
				{
					ctr_learn_sap_ok++;
					if (ctr_learn_sap_ok >= 7) {
						sa_diag_ee_ready = 1;
						v_400F5 = 2;
						b_FD1C_8 = 0;
					}
				}
			} else {
				b_FD1C_8 = 0;
				FLT_CLR(fault_bits_1, FLT_094);
				FLT_CLR(v_410F6, FLT_094);
				FLT_CLR(fault_bits_2, FLT_094);
				FLT_CLR(v_41122, FLT_094);
				FLT_CLR(fault_bits_1, FLT_095);
				FLT_CLR(v_410F6, FLT_095);
				FLT_CLR(fault_bits_2, FLT_095);
				FLT_CLR(v_41122, FLT_095);
				FLT_CLR(fault_bits_1, FLT_096);
				FLT_CLR(v_410F6, FLT_096);
				FLT_CLR(fault_bits_2, FLT_096);
				FLT_CLR(v_41122, FLT_096);
			}
		} else {
			if (i_FC15 <= 2)
				i_FC15 = 2;
			if (i_FC18 <= 2)
				i_FC18 = 2;
		}
		if (cfg_o2_dn_present) {
			if (lv_ecf_act || b_FD8C_8) {
				if (i_FC10 == 0) {
					if (b_FDEA_7 || b_FDEC_7)
						fmon_fault_type = 1;
					MYCHECK(FLT_119, c_6DAC8, c_abc_inc_ecf, c_abc_max_ecf, b_FDC0_7)
				} else
					i_FC10--;
			} else if (b_FDEC_7) {
				fmon_fault_type = 2;
				MYCHECK(FLT_119, c_6DAC8, c_abc_inc_ecf, c_abc_max_ecf, b_FDC0_7)
			} else if (FMON(FLT_119).flags & 2) {
				MYCHECK(FLT_119, c_6DAC8, c_abc_inc_ecf, c_abc_max_ecf, b_FDC0_7)
			}
		}
	}
	if (c_conf_dmtl != 0) {
		if (!b_FDCE_2) {
			if (i_FC16 == 0) {
				if (b_FDCE_2) {
					if (b_FDEA_2)
						goto set152;
					if (FMON(FLT_152).flags & 1) {
						MYCHECK(FLT_152, c_6DD9E, c_abc_inc_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
					}
				} else if (b_FDEC_2) {
					fmon_fault_type = 2;
					MYCHECK(FLT_152, c_6DD9E, c_abc_inc_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
				} else if (FMON(FLT_152).flags & 2) {
					MYCHECK(FLT_152, c_6DD9E, c_abc_inc_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
				}
			} else
				i_FC16--;
			goto done152;
set152: ;
			fmon_fault_type = 1;
			MYCHECK(FLT_152, c_6DD9E, c_abc_inc_dmtl, c_abc_max_dmtl, flt_dmtl_pump_stage)
			x_E626 |= 4;
done152: ;
		}
		if (i_FC1A == 0) {
		if (dmtl_valve_cmd) {
			if (b_FDEA_0) {
				fmon_fault_type = 1;
				MYCHECK(FLT_153, c_6DDB4, c_abc_inc_vdmtl, c_abc_max_vdmtl, flt_dmtl_valve_stage)
				x_E626 |= 1;
			} else if (FMON(FLT_153).flags & 1) {
				MYCHECK(FLT_153, c_6DDB4, c_abc_inc_vdmtl, c_abc_max_vdmtl, flt_dmtl_valve_stage)
			}
		} else if (b_FDEC_0) {
			fmon_fault_type = 2;
			MYCHECK(FLT_153, c_6DDB4, c_abc_inc_vdmtl, c_abc_max_vdmtl, flt_dmtl_valve_stage)
		} else if (FMON(FLT_153).flags & 2) {
			MYCHECK(FLT_153, c_6DDB4, c_abc_inc_vdmtl, c_abc_max_vdmtl, flt_dmtl_valve_stage)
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
#if SW_GEN < 430055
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
#if SW_GEN >= 430055
	b_FDEC_13 = 0;
	b_FDEA_13 = 0;
#endif
	v_40167 = 0x13;
}

/* fmon_brake_sw_plaus_diag: counters v_4015F/v_40160/t_bts_plaus on flag_brake_sw/flag_brake_test_sw (off below igk_adc_raw < c_vb_min_diag or with opst_stop);
   fault 117 reported with error type 1 or 2 when a counter reaches its limit, and cleared once both have run down. */
extern sint8 v_s8_40160;
extern const uint8 c_vb_min_diag; /* 430069: 0x70D89 */
extern const uint8 c_abc_inc_bls; /* 430069: 0x70A3A */
extern const uint8 c_abc_max_bls; /* 430069: 0x70A7F */
extern const uint8 c_t_bts_plaus_max; /* 430069: 0x70C74 */
extern const uint8 c_6DA9C[];
extern const sint8 c_abc_max_bts_1; /* 430069: 0x70E21 */
extern const sint8 c_abc_max_bts_2; /* 430069: 0x70E22 */
extern uint8 add_u8_sat(uint8 a, uint16 b);
void fmon_brake_sw_plaus_diag(void) /* 430069: 0x23CAC; name inferred */
{
	if (igk_adc_raw < c_vb_min_diag || opst_stop) {
		t_bts_plaus = 0xFF;
		return;
	}
	if (flag_brake_test_sw) {
		if (flag_brake_sw) {
			if (t_bts_plaus < 0xFF) {
				if (v_s8_40160 < 0)
					v_s8_40160++;
				else
					v_40160 = 0;
				t_bts_plaus = 0xFF;
			}
			if (v_4015F != 0)
				v_4015F--;
			if (flt_brake_sw_plaus && v_4015F == 0 && v_40160 == 0) {
				FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
			}
		} else {
			v_4015F = add_u8_sat(v_4015F, c_abc_inc_bls);
			if (v_4015F >= c_abc_max_bls) {
				v_4015F = c_abc_max_bls;
				fmon_fault_type = 1;
				FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
				b_FD26_8 = 1;
			}
		}
	} else if (flag_brake_sw) {
		if (t_bts_plaus < 0xFE) {
			t_bts_plaus++;
			if (t_bts_plaus > c_t_bts_plaus_max) {
				if (v_s8_40160 >= 0) {
					v_s8_40160++;
					if (v_s8_40160 >= c_abc_max_bts_1) {
						v_s8_40160 = c_abc_max_bts_2;
						fmon_fault_type = 2;
						FLT_REPORT(FLT_117, c_6DA9C, flt_brake_sw_plaus)
						b_FD26_8 = 1;
					}
				}
				t_bts_plaus = 0xFE;
			}
		}
	} else
		t_bts_plaus = 0;
}

/* fmon_crank_cam_sync_diag: the per-pass step after the first (fmon_crank_cam_step): the v_41FEE / v_41FEA / v_41FEC / v_41FF0 / v_41FF2 counters,
   an error type in fmon_fault_type from b_FD28_3, v_40153, i_FBDC and v_4015A, then fault 2 reported once the v_40152
   count has run down (no error) or up to c_abc_max_cam (error). */
extern uint8 v_4015A;
extern const uint8 c_abc_inc_cam; /* 430069: 0x70A3B */
extern const uint8 c_6D0BA[];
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
		if (v_40152 < c_abc_max_cam) {
			v_40152 = add_u8_sat(v_40152, c_abc_inc_cam);
			if (v_40152 >= c_abc_max_cam) {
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
 * type 8. Any error sets b_FD3A_3. Reported with the counting debounce c_abc_inc_cam_ex/c_abc_max_cam_ex into b_FDB2_3. */
extern volatile uint8 i_FBDF;    /* also used by isr_bank_F698.s; each compare rereads it */
extern bit b_FD7C_6;
extern const uint8 c_abc_inc_cam_ex; /* 430069: 0x70A3C */
extern const uint8 c_abc_max_cam_ex; /* 430069: 0x70A81 */
extern const uint8 c_6D0D0[];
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
	FLT_REPORT4(FLT_003, c_6D0D0, c_abc_inc_cam_ex, c_abc_max_cam_ex, b_FDB2_3)
}

extern uint8 v_401CE;
extern volatile uint8 x_E33B;   /* volatile: written outside the task (fmon_load_cond_fsm_diag does not keep its loads) */
extern uint16 x_E2B8[];
extern const uint8 c_cur_igc_cycnr; /* 430069: 0x70B3F */
extern const uint8 c_n_max_cur_igc; /* 430069: 0x70BF5 */
extern const uint16 c_cur_igc_dec; /* 430069: 0x70114 */
extern const uint16 c_cur_igc_fac_max; /* 430069: 0x70116 */
extern const uint16 c_cur_igc_fac_min; /* 430069: 0x70118 */
extern const uint16 c_cur_igc_inc; /* 430069: 0x7011A */
extern const uint8 c_6C7B8[];

void fmon_misfire_cyl_diag(void) /* 430069: 0x2BC4A; name inferred */
{
	uint16 i;

	if (opst_start)
		v_401CB = c_cur_igc_cycnr * 6;
	else if (v_401CB != 0)
		v_401CB--;
	if (n_32 > c_n_max_cur_igc) {
		b_FD32_10 = 1;
	} else if (b_FD32_10 && n_32 < c_n_max_cur_igc) {
		b_FD32_10 = 0;
		for (i = 1; i < 6; i++)
			misfire_cyl_metric[i] = f_515C2(mul_u16_q15_sat(x_E2B8[i], misfire_cyl_metric[0]), c_cur_igc_fac_min, c_cur_igc_fac_max);
	}
	if ((uint16)cyl_idx_cur == 4)
		v_401CE = tab_dmap_bb_u8((uint16)c_6C7B8, n_32, maf_high_byte);
	i = cyl_idx_cur - 2;
	if (i > cyl_idx_cur)
		i += 6;
	if (!flag_igk_on)
		return;
	if (t_igcfb_by_firing_order[i] & 0x8000)
		return;
	if (v_401CB != 0)
		return;
	if (!flt_crank_sensor && !flt_crank_cam_sync && !b_FDB8_10 && !b_FDB8_11 &&
	    !(i_FDB2[FLT_WORD(FLT_052 + i)] & FLT_BIT(FLT_052 + i))) {
		if (i == 0 || !b_FD32_10) {
			if (v_cur_igc_by_firing_order[i] == v_401CE)
				goto div;
			if (v_cur_igc_by_firing_order[i] > v_401CE) {
				misfire_cyl_metric[i] = sub_u16_sat(misfire_cyl_metric[i], c_cur_igc_dec);
				if (misfire_cyl_metric[i] >= c_cur_igc_fac_min)
					goto div;
				goto low;
			}
			misfire_cyl_metric[i] = add_u16_sat(misfire_cyl_metric[i], c_cur_igc_inc);
			if (misfire_cyl_metric[i] > c_cur_igc_fac_max)
				misfire_cyl_metric[i] = c_cur_igc_fac_max;
			goto div;
		}
		misfire_cyl_metric[i] = f_515C2(mul_u16_q15_sat(x_E2B8[i], misfire_cyl_metric[0]), c_cur_igc_fac_min, c_cur_igc_fac_max);
	} else if (misfire_cyl_metric[i] > 0x8000) {
		misfire_cyl_metric[i] = sub_u16_sat(misfire_cyl_metric[i], c_cur_igc_dec);
		if (misfire_cyl_metric[i] < 0x8000)
			misfire_cyl_metric[i] = 0x8000;
	} else if (misfire_cyl_metric[i] < 0x8000) {
		misfire_cyl_metric[i] = add_u16_sat(misfire_cyl_metric[i], c_cur_igc_inc);
		if (misfire_cyl_metric[i] > 0x8000)
			misfire_cyl_metric[i] = 0x8000;
	}
	return;
low:
	misfire_cyl_metric[i] = c_cur_igc_fac_min;
div:
	x_E2B8[i] = div_frac_u16_sat(misfire_cyl_metric[i] >> 1, misfire_cyl_metric[0]);
}

/* fmon_load_cond_fsm_diag: state machine fmon_load_fsm_state over two conditions, A = n_32 above c_n_min_cs_diag and B = maf_high_byte above c_maf_min_cs_diag.
   State 0 (neither) goes to 1 (A), 2 (B) or 3 (both). 1 and 2 go to 3 when the other one comes, and back to 0
   when theirs goes. In 3 the timer ctr_t_diag_cs runs; when it reaches c_t_dly_cs_diag the pass count ctr_abc_cs goes up, and the
   machine waits in 4 (timer restarted). At c_abc_max_cs passes it reports fault 146 (error type 1) and latches 7. 3
   and 4 go to 5 (only B) or 6 (only A); 5 and 6 return to 0 when the remaining condition goes. lv_cs_diag latches
   7 at once and reports. */
extern const uint8 c_n_min_cs_diag; /* 430069: 0x70C0F */
extern const uint8 c_maf_min_cs_diag; /* 430069: 0x70BD1 */
extern const uint8 c_abc_max_cs; /* 430069: 0x70A85 */
extern const uint8 c_6DD1A[];
extern const uint16 c_t_dly_cs_diag; /* 430069: 0x70872 */
void fmon_load_cond_fsm_diag(void) /* 430069: 0x240B6; name inferred */
{
	if (fmon_load_fsm_state == 7)
		return;
	if (lv_cs_diag)
		goto latch;
	switch (fmon_load_fsm_state) {
	case 0:
		if (n_32 > c_n_min_cs_diag) {
			if (maf_high_byte > c_maf_min_cs_diag)
				goto to3;
			fmon_load_fsm_state = 1;
		} else {
			if (maf_high_byte <= c_maf_min_cs_diag)
				break;
			goto to2;
		}
		break;
	case 1:
		if (n_32 <= c_n_min_cs_diag)
			fmon_load_fsm_state = 0;
		else if (maf_high_byte > c_maf_min_cs_diag)
			fmon_load_fsm_state = 3;
		break;
	case 2:
		if (maf_high_byte <= c_maf_min_cs_diag)
			fmon_load_fsm_state = 0;
		else if (n_32 > c_n_min_cs_diag)
			fmon_load_fsm_state = 3;
		break;
	case 3:
		if (n_32 <= c_n_min_cs_diag) {
			if (maf_high_byte <= c_maf_min_cs_diag) {
				fmon_load_fsm_state = 0;
				ctr_t_diag_cs = 0;
			} else {
				fmon_load_fsm_state = 5;
				ctr_t_diag_cs = 0;
			}
		} else if (maf_high_byte <= c_maf_min_cs_diag) {
			fmon_load_fsm_state = 6;
			ctr_t_diag_cs = 0;
		} else {
			ctr_t_diag_cs++;
			if (ctr_t_diag_cs >= c_t_dly_cs_diag) {
				ctr_abc_cs++;
				if (ctr_abc_cs >= c_abc_max_cs) {
					fmon_fault_type = 1;
					FLT_REPORT(FLT_146, c_6DD1A, lv_err_cs)
					fmon_load_fsm_state = 7;
				} else {
					fmon_load_fsm_state = 4;
					ctr_t_diag_cs = 0;
				}
			}
		}
		break;
	case 4:
		if (n_32 <= c_n_min_cs_diag) {
			if (maf_high_byte <= c_maf_min_cs_diag)
				fmon_load_fsm_state = 0;
			else
				fmon_load_fsm_state = 5;
		} else if (maf_high_byte <= c_maf_min_cs_diag)
			fmon_load_fsm_state = 6;
		break;
	case 5:
		if (maf_high_byte <= c_maf_min_cs_diag)
			fmon_load_fsm_state = 0;
		break;
	case 6:
		if (n_32 <= c_n_min_cs_diag)
			fmon_load_fsm_state = 0;
		break;
	}
	return;
to2:
	fmon_load_fsm_state = 2;
	return;
latch:
	fmon_load_fsm_state = 7;
	FLT_REPORT(FLT_146, c_6DD1A, lv_err_cs)
	return;
to3:
	fmon_load_fsm_state = 3;
}

/* fmon_ee_fault_debounce (037 f37_247BE): two EEPROM error debouncers.  On its request bit the counter v_40480 / v_40481 rises
   by c_abc_inc_spi (add_u8_sat, saturating) and at c_abc_max_spi latches sys_ee_fault_flags bit 10 / 11; with no request it counts down and
   clears the bit at 0.  Each change is reported (fmon_report_ee) into b_FDBA_10, its v_410E8 bit cleared once
   tested.  The second counter is skipped while b_FD7E_10 or b_FD7E_11 is set. */
extern const uint8 c_abc_inc_spi; /* 430069: 0x70A5E */
extern const uint8 c_abc_max_spi; /* 430069: 0x70AA9 */
#define F2428C_REP(m) \
    { \
        fmon_report_ee(m); \
        b_FDBA_10 = fmon_fault_active; \
        if (v_4155C & 0x20) \
            v_410E8 &= FLT_W410E8_KEEP_MASK; \
    }
void fmon_ee_fault_debounce(void) /* 430069: 0x2428C; name inferred */
{
    if (b_FD84_1) {
        b_FD84_1 = 0;
        v_40480 = add_u8_sat(v_40480, c_abc_inc_spi);
        if (v_40480 >= c_abc_max_spi) {
            v_40480 = c_abc_max_spi;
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
        v_40481 = add_u8_sat(v_40481, c_abc_inc_spi);
        if (v_40481 >= c_abc_max_spi) {
            v_40481 = c_abc_max_spi;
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

#if SW_GEN >= 430066   /* 430069 only: the task at 0x58740 calls it after fmon_flt012_cycle_diag; its 430037 twin (0x2DA3C) calls neither */
/* fmon_cat_warm_diag: fault 13. Skipped while opst_stop or opst_start. Blocking conditions latch b_FD54_7; once b_FD54_6 (done)
   or b_FD54_7 is set it does nothing more. Inside the window tco_st in (c_70D1C, c_70D1B) and tia_st in
   (c_70D4D, c_70D4C) it tracks the max v_404A0 and min v_404A1 of tco_ex. A spread v_4049F of at least c_70CE2
   ends the test (b_FD54_4, no fault). Otherwise b_FD54_8 follows a delay v_41AF2, and while it is set the
   32-bit count v_41AEE runs down; at 0 fault 13 is reported with error type 8. Outside the window: fault 13 with
   error type 1 when tco_st < c_70D1A, tia_st < c_70D4D and tco_ex_st - tco_st (signed) is above c_70D1D, and
   b_FD54_5. Either end sets b_FD54_6. */
extern uint8 tco_ex; /* 430069: 0x40439 */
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
	if (tco_st > c_70D1C && tco_st < c_70D1B && tia_st > c_70D4D && tia_st < c_70D4C) {
		if (tco_ex > v_404A0)
			v_404A0 = tco_ex;
		else if (tco_ex < v_404A1)
			v_404A1 = tco_ex;
		v_4049F = sub_u8_sat(v_404A0, v_404A1);
		if (v_4049F >= c_70CE2) {
			b_FD54_4 = 1;
		} else {
			if ((tco > c_70D25 || eng_therm_lim_stage > c_70B4C) && !b_FD54_8) {
				if (opst_part_load && n_engine > c_707BE && vehicle_speed_u8 >= c_70DEE) {
					if (v_41AF2 != 0)
						v_41AF2--;
					if (v_41AF2 > 0)
						goto clr8;
					b_FD54_8 = 1;
				} else {
					v_41AF2 = add_u16_sat(v_41AF2, c_706C6);
					if (tab_dmap_bb_u16(DTAB_61D0, tco_st, tia_st) <= v_41AF2)
						v_41AF2 = tab_dmap_bb_u16(DTAB_61D0, tco_st, tia_st);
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
		if (tco_st < c_70D1A && tia_st < c_70D4D && (uint8)(sub_s8_sat(tco_ex_st, tco_st) + 0x80) > c_70D1D)
			fmon_fault_type = 1;
		FLT_REPORT(FLT_013, c_6D1AC, b_FDB2_13)
		b_FD54_5 = 1;
	}
	if (b_FD54_4 || b_FD54_5)
		b_FD54_6 = 1;
}
#endif

/* fmon_o2_heater_diag: per-bank monitor (the bank alternates each call through b_FD42_12; p is that bank's record).
 * Status bits live in i_vol_u16_FDAE (saved in state_down_diag); faults FLT_127..FLT_132. */
extern bit b_FD42_12;
extern const uint8 c_temp_min_sub_down_diag; /* 430069: 0x70D2E */
extern const uint8 c_vls_dif_cat_diag_min; /* 430069: 0x70DA8 */
extern const uint8 c_abc_inc_vls_down_post_puc; /* 430069: 0x70A7A */
extern const uint8 c_abc_max_vls_down_post_puc; /* 430069: 0x70AC5 */
extern const uint8 c_vls_cat_min_puc_diag; /* 430069: 0x70DA2 */
extern const uint8 c_abc_inc_vls_down_t; /* 430069: 0x70A7B */
extern const uint8 c_abc_max_vls_down_t; /* 430069: 0x70AC6 */
extern const uint8 c_vls_cat_min_diag; /* 430069: 0x70DA1 */
extern const uint8 c_vls_hys_cat; /* 430069: 0x70DB0 */
extern const uint8 c_fac_vls_cat_diag_max; /* 430069: 0x70B8E */
extern const uint8 c_fac_vls_cat_diag_min; /* 430069: 0x70B8F */
extern const uint8 c_sum_vls_cat_diag_min; /* 430069: 0x70C71 */
extern const uint8 c_vls_cat_cycnr_max; /* 430069: 0x70DA0 */
extern const uint16 c_maf_kgh_min_puc_down_diag; /* 430069: 0x70762 */
extern const uint16 c_maf_kgh_max_puc_down_diag; /* 430069: 0x7075E */
extern const uint8 c_6DBA4[], c_6DBBA[], c_6DB78[], c_6DB8E[], c_6DBD0[], c_6DBE6[];
extern void fmon_report(uint8 *a, const uint8 *b);
/* 430037/430056 have no vb_adc_raw > c_70C38 test */
#if SW_GEN >= 430064
#define FBD5_OK (vb_adc_raw > c_70C38)
#else
#define FBD5_OK 1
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
		i_vol_u16_FDAE = p->state_down_diag;
		if (!flt_crank_sensor && !flt_crank_cam_sync && !b_FDB2_3 && !flt_tco_plaus && !flt_maf_sensor && !flag_vs_valid && vanos_bank_a_state != 3 && !flt_tps_plaus &&
		    !flt_knock_cyl1 && !flt_knock_cyl2 && !flt_knock_cyl3 && !flt_knock_cyl4 && !flt_knock_cyl5 && !flt_knock_cyl6 && !flt_sa_valve_stage && !b_FDC2_13 &&
		    !b_FDC2_15 && !sa_pump_relay_cmd && !flt_sa_flow_diag &&
		    !((b_FD42_12 || b_FDBC_14 || b_FDB4_9 || flt_o2_heat_dn_b1 || b_FDB6_0 || flt_o2_up_b1_stuck || flt_o2_dn_bank1) &&
		      (!b_FD42_12 || b_FDBC_15 || b_FDB4_11 || flt_o2_heat_dn_b2 || b_FDB6_10 || flt_o2_up_b2_stuck || flt_o2_dn_bank2))) {
			if ((p->cat_diag_err & 0x60) == 0 && (p->lam_state_1 & 0x40) != 0 && x_E14B > c_temp_min_sub_down_diag && FBD5_OK) {
				scratch_bit0 = 1;
				if (scratch_bit4) {
					if (maf_int_down_puc_post >= c_maf_int_vls_cat_post_puc && maf_int_down_puc >= c_maf_int_vls_cat_puc && FBD5_OK) {
						if (sub_u8_sat(p->vls_down_prev_diag, p->vls_cat_end_puc) < c_vls_dif_cat_diag_min)
							fmon_fault_type = 8;
						if (!b_FD42_12) {
							FLT_REPORT4(FLT_129, c_6DBA4, c_abc_inc_vls_down_post_puc, c_abc_max_vls_down_post_puc, b_FDC2_1)
						} else {
							FLT_REPORT4(FLT_130, c_6DBBA, c_abc_inc_vls_down_post_puc, c_abc_max_vls_down_post_puc, b_FDC2_2)
						}
						scratch_bit4 = 0;
					}
				} else if (b_FDAE_3 && maf_int_down_puc >= c_maf_int_vls_cat_puc && FBD5_OK &&
					   ((!b_FD42_12 && !flt_o2_dn_bank1) || (b_FD42_12 && !flt_o2_dn_bank2))) {
					if (p->vls_down_prev_diag > c_vls_cat_min_puc_diag)
						fmon_fault_type = 8;
					if (!b_FD42_12) {
						FLT_REPORT4(FLT_127, c_6DB78, c_abc_inc_vls_down_t, c_abc_max_vls_down_t, b_FDC0_15)
					} else {
						FLT_REPORT4(FLT_128, c_6DB8E, c_abc_inc_vls_down_t, c_abc_max_vls_down_t, b_FDC2_0)
					}
					b_FDAE_3 = 0;
				}
				if (!b_FDAE_7) {
					if (!((b_FD42_12 || flt_o2_dn_bank1 || b_FDC2_1 || b_FDC0_15) &&
					      (!b_FD42_12 || flt_o2_dn_bank2 || b_FDC2_2 || b_FDC2_0))) {
						if (opst_puc && !scratch_bit5 && maf_kgh > c_maf_kgh_min_puc_down_diag && maf_kgh < c_maf_kgh_max_puc_down_diag &&
						    p->vls_cat_tran_puc > c_vls_cat_min_diag && sub_u8_sat(p->vls_down, p->m_40D50) <= c_vls_hys_cat) {
							scratch_bit1 = 1;
							if (p->vls_down < mul_u16_shr8(p->vls_cat_tran_puc, c_fac_vls_cat_diag_max)) {
								if (p->vls_down >= mul_u16_shr8(p->vls_cat_tran_puc, c_fac_vls_cat_diag_min)) {
									p->vls_cat_cycnr_av++;
									if (p->vls_cat_cycnr_av < 1)
										p->vls_cat_cycnr_av = (uint8)ONES_FF1E;
									if (maf_kgh < v_40FEE)
										v_40FEE = maf_kgh;
								} else {
									p->ctr_vls_cat_diag++;
									if (p->ctr_vls_cat_diag < 1)
										p->ctr_vls_cat_diag = (uint8)ONES_FF1E;
									tab_axis_x_u16(ldp_maf_kgh__vls_cat_max_cycnr, v_40FEE);
									p->vls_cat_cycnr_quo_sum = add_u16_sat(p->vls_cat_cycnr_quo_sum, div_frac_u16_sat(p->vls_cat_cycnr_av >> 1, tab_curve_u8(ip_vls_cat_max_cycnr__maf_kgh)) >> 8);
									p->vls_cat_cycnr = p->vls_cat_cycnr_quo_sum / p->ctr_vls_cat_diag;
									if (p->ctr_vls_cat_diag > c_sum_vls_cat_diag_min) {
										if (!b_FD42_12) {
											if (p->vls_cat_cycnr < c_vls_cat_cycnr_max)
												FLT_CLR(fault_bits_2, FLT_131);
											else
												fmon_fault_type = 8;
											FLT_REPORT(FLT_131, c_6DBD0, b_FDC2_3)
										} else {
											if (p->vls_cat_cycnr < c_vls_cat_cycnr_max)
												FLT_CLR(fault_bits_2, FLT_132);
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
		p->m_40D50 = p->vls_down;
		p->state_down_diag = (uint8)i_vol_u16_FDAE;
	}
}

/* fmon_ign_coil_bank_diag (037 f37_399CA, twin by its caller call_stubs sched_chain_ign_lam_diag, compiled for both; bodies differ only in bit and
   data addresses): the mean of the six high bytes of nl_by_firing_order scaled by curve ip_nl_sp__n corrects nl_fac_mmv
   (add_u16_s16_sat, limited to c_nl_fac_mmv_min..c_nl_fac_mmv_max in the high byte; 0x8000 while opst_stop/8 or b_FDB8_12/13);
   knk_pwm from curve ip_gain_knk__n times the high byte (saturating); the mean iga_mv_knk of iga_knk_by_firing_order[0..5] drives the
   hysteresis counters cycnr_ad_adc_knk / cycnr_ad_rtd_knk (low mean requests a RON factor increase, high mean a decrease), the count cycnr_fac_ron_low (knk_ad_ee_loaded) and the
   fault reports 60 / 61 on bank masks 0x15 / 0x2A of diag_stat_knk. */
struct f369da_hl { uint8 lo, hi; };
extern struct f369da_hl x_E2F8_hl[6];   /* 430069: 0xE2F8, nl_by_firing_order as low/high bytes */
extern uint8 diag_stat_knk; /* 430069: 0x403D8 */
extern uint8 x_E307, v_403A2[6];
extern uint16 fac_ron_ad; /* 430069: 0xE304 */
extern uint16 i_FE36;
extern const uint8 c_nl_fac_crlc; /* 430069: 0x70C29 */
extern const uint8 c_nl_fac_mmv_max; /* 430069: 0x70C2A */
extern const uint8 c_nl_fac_mmv_min; /* 430069: 0x70C2B */
extern const uint8 c_iga_min_ad; /* 430069: 0x70BA1 */
extern const uint8 c_iga_max_ad; /* 430069: 0x70BA0 */
extern const uint8 c_iga_mv_knk_ron; /* 430069: 0x70BA2 */
extern const uint8 c_n_min_knk_diag; /* 430069: 0x70C15 */
extern const uint8 c_abc_inc_knk; /* 430069: 0x70A4D */
extern const uint8 c_abc_max_knk; /* 430069: 0x70A94 */
extern const uint8 c_cycnr_ad_adc_knk; /* 430069: 0x7011C */
extern const uint8 c_cycnr_ad_rtd_knk; /* 430069: 0x7011E */
extern const uint16 c_fac_ron_ad_min; /* 430069: 0x7068E */
extern const uint16 c_cycnr_fac_ron_low_min; /* 430069: 0x70120 */
extern bit b_FDB8_12, b_FDB8_13, b_FD3A_11, b_FD3A_12, b_FD9E_11, b_FD9E_2;
void fmon_ign_coil_bank_diag(void) /* 430069: 0x369DA; name inferred */
{
	uint16 t, s;
	tab_axis_x_u8(ldpm_n_32_12, n_32);
	if (!opst_stop && !opst_start && !b_FDB8_12 && !b_FDB8_13) {
		s = 0;
		for (t = 0; t < 6; t++)
			s += x_E2F8_hl[t].hi;
		s /= 6;
		t = (s << 7) / tab_curve_u8(ip_nl_sp__n);
		if (t > 0x00FF)
			t = 0x00FF;
		s = nl_fac_mmv;
		t = (sint16)((sint16)(0x0080 - t) * c_nl_fac_crlc) >> 3;
		nl_fac_mmv = add_u16_s16_sat(nl_fac_mmv, t);
		if (nl_fac_mmv_hi > c_nl_fac_mmv_max)
			nl_fac_mmv = c_nl_fac_mmv_max << 8;
		else if (nl_fac_mmv_hi < c_nl_fac_mmv_min)
			nl_fac_mmv = c_nl_fac_mmv_min << 8;
	} else
		s = nl_fac_mmv = 0x8000;
	t = (uint16)tab_curve_u8(ip_gain_knk__n) * nl_fac_mmv_hi;
	if (t >= 0x7FFF) {
		knk_pwm = 0xFFFF;
		nl_fac_mmv = s;
	} else
		knk_pwm = t << 1;
	i_FE36 = ((uint32)knk_pwm * 0x12C0) >> 16;
	s = 0;
	for (t = 0; t < 6; t++)
		s += iga_knk_by_firing_order[t];
	iga_mv_knk = s = (uint16)(uint8)(s / 6);
	if (s > 0x0080)
		s = 0x0080;
	knk_ron_adapt_idx = s;
	if (knk_ad_ron && !fac_ron_ad_inhibit) {
		if (iga_mv_knk > c_iga_min_ad) {
			cycnr_ad_rtd_knk = c_cycnr_ad_rtd_knk;
			if (!cycnr_ad_adc_knk) {
				fac_ron_inc_req = 0;
				fac_ron_dec_req = 1;
			} else {
				cycnr_ad_adc_knk--;
				fac_ron_inc_req = 0;
				fac_ron_dec_req = 0;
			}
		} else if (iga_mv_knk < c_iga_max_ad) {
			cycnr_ad_adc_knk = c_cycnr_ad_adc_knk;
			if (!cycnr_ad_rtd_knk) {
				fac_ron_inc_req = 1;
				fac_ron_dec_req = 0;
			} else {
				cycnr_ad_rtd_knk--;
				fac_ron_inc_req = 0;
				fac_ron_dec_req = 0;
			}
		} else {
			cycnr_ad_rtd_knk = c_cycnr_ad_rtd_knk;
			cycnr_ad_adc_knk = c_cycnr_ad_adc_knk;
			fac_ron_inc_req = 0;
			fac_ron_dec_req = 0;
		}
	} else {
		cycnr_ad_rtd_knk = c_cycnr_ad_rtd_knk;
		cycnr_ad_adc_knk = c_cycnr_ad_adc_knk;
		fac_ron_inc_req = 0;
		fac_ron_dec_req = 0;
	}
	if (fac_ron_ad > c_fac_ron_ad_min && iga_mv_knk < c_iga_mv_knk_ron) {
		cycnr_fac_ron_low++;
		if (cycnr_fac_ron_low < 1)
			cycnr_fac_ron_low = 0xFFFF;
		if (cycnr_fac_ron_low >= c_cycnr_fac_ron_low_min)
			knk_ad_ee_loaded = 1;
	} else
		cycnr_fac_ron_low = 0;
	if (n_32 > c_n_min_knk_diag && lv_knk_act && !b_FD7C_1 && !b_FD7C_2) {
		if ((diag_stat_knk & 0x15) == 0x15) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_060, (const uint8 *)(c_6D08E + FLT_060), c_abc_inc_knk, c_abc_max_knk, b_FDB8_12)
		} else {
			FLT_REPORT4(FLT_060, (const uint8 *)(c_6D08E + FLT_060), c_abc_inc_knk, c_abc_max_knk, b_FDB8_12)
		}
		if ((diag_stat_knk & 0x2A) == 0x2A) {
			fmon_fault_type = 2;
			FLT_REPORT4(FLT_061, (const uint8 *)(c_6D08E + FLT_061), c_abc_inc_knk, c_abc_max_knk, b_FDB8_13)
		} else {
			FLT_REPORT4(FLT_061, (const uint8 *)(c_6D08E + FLT_061), c_abc_inc_knk, c_abc_max_knk, b_FDB8_13)
		}
	}
}


extern sint8 tam; /* 430069: 0x40101 */
extern void flagrec_load(uint8 *p), vanos_intake_target_step(void), vanos_exhaust_target_step(void);
extern uint8 f_51A16(uint16 a, uint16 b);


/* fmon_crank_flag_sync - run the two-byte FDA0 handshake (flagrec_load) on this module's buffer
 * and latch the outcome bit into its status flag. Both programs build from
 * this file; per-version addresses come from the shared version map. */
void fmon_crank_flag_sync(void) /* 430069: 0x223E6; name inferred */
{
    flagrec_load(v_411E6);
    flt_crank_sensor = fmon_fault_active;
}

extern bit P2_FFC0_14;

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
    crk_diag();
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

/* fmon_maf_corr_plaus_diag (037 f37_3DFB8): plausibility of the air-mass correction maf_high_byte, fault FLT_116.  With fault reporting on
   and the window n_32 in (c_n_min_hfm_diag, c_n_max_hfm_diag), maf_high_byte in (c_maf_min_hfm_diag, c_maf_max_hfm_diag) and none of the blocking states, the
   ratio v_40FE8 = div_frac_u16_sat(maf_high_byte, maf_sub_diag) outside (c_fac_hfm_min_diag, c_fac_hfm_max_diag) counts in sum_hfm_diag; every pass counts
   in sum_hfm.  After c_sum_hfm_max passes the fault is reported (error type 1 when sum_hfm_diag reached c_sum_hfm_diag_max; in 430037 only
   with flt_o2_up_b1_stuck or flt_o2_up_b2_stuck) and both counters restart.  Reporting off clears both counters. */
#if SW_GEN < 430055
extern bit b37_FD48_5;
extern uint16 v37_40BEC, v37_40D4A;
#elif SW_VARIANT_70
extern bit b70_FD4C_12;
extern uint16 v70_40C74, v70_40DD2;
#elif SW_GEN < 430056
extern bit b55_FD4A_2;
extern uint16 v55_40C36, v55_40D94;
#elif SW_GEN < 430064
extern bit b56_FD4A_6;
extern uint16 v56_40C3E, v56_40D9C;
#elif SW_GEN < 430066
extern bit b64_FD4C_2;
extern uint16 v64_40C4A, v64_40DB6;
#elif SW_GEN < 430069
extern bit b66_FD4C_14;
#endif
extern uint16 v_40FE8;
extern const uint8 c_n_max_hfm_diag; /* 430069: 0x70BFC */
extern const uint8 c_n_min_hfm_diag; /* 430069: 0x70C13 */
extern const uint8 c_maf_max_hfm_diag; /* 430069: 0x70BCE */
extern const uint8 c_maf_min_hfm_diag; /* 430069: 0x70BD2 */
extern const uint8 c_sum_hfm_max; /* 430069: 0x70C63 */
extern const uint8 c_sum_hfm_diag_max; /* 430069: 0x70C62 */
extern const uint16 c_fac_hfm_min_diag; /* 430069: 0x7068A */
extern const uint16 c_fac_hfm_max_diag; /* 430069: 0x70688 */
void fmon_maf_corr_plaus_diag(void) /* 430069: 0x3BDB2; name inferred */
{
	if (flag_igk_on) {
		if (n_32 < c_n_max_hfm_diag && n_32 > c_n_min_hfm_diag && maf_high_byte < c_maf_max_hfm_diag && maf_high_byte > c_maf_min_hfm_diag &&
#if SW_GEN < 430055
		    !cp_phase_active && ((v37_40BEC | v37_40D4A) & 1) == 1 && !b37_FD48_5 && !b_FDB2_0 &&
#elif SW_VARIANT_70
		    !cp_phase_active && ((v70_40C74 | v70_40DD2) & 1) == 1 && !b70_FD4C_12 && !b_FDB2_0 &&
#elif SW_GEN < 430056
		    !cp_phase_active && ((v55_40C36 | v55_40D94) & 1) == 1 && !b55_FD4A_2 && !b_FDB2_0 &&
#elif SW_GEN < 430064
		    !cp_phase_active && ((lam_state_2_bank_1_v56 | lam_state_2_bank_2_v56) & 1) == 1 && !b56_FD4A_6 && !b_FDB2_0 &&
#elif SW_GEN < 430066
		    !cp_phase_active && ((v64_40C4A | v64_40DB6) & 1) == 1 && !b64_FD4C_2 && !b_FDB2_0 &&
#elif SW_GEN < 430069
		    !cp_phase_active && ((lam_state_2_bank_1 | lam_state_2_bank_2) & 1) == 1 && !b66_FD4C_14 && !b_FDB2_0 &&
#endif
		    !flt_tia_plaus && !flt_cp_valve_stage && vanos_bank_a_state != 3 && !flt_crank_cam_sync && !b_FDB2_3 && !flt_vanos_any && !flt_tps_plaus && !flt_cp_purge_flow
#if SW_GEN >= 430069
		    && !flt_maf_sensor && b_FDB6_0 && b_FDB6_10
#endif
		    ) {
			v_40FE8 = div_frac_u16_sat(maf_high_byte, maf_sub_diag);
			if (v_40FE8 <= c_fac_hfm_min_diag || v_40FE8 >= c_fac_hfm_max_diag)
				sum_hfm_diag++;
			sum_hfm++;
			if (sum_hfm >= c_sum_hfm_max) {
				if (sum_hfm_diag >= c_sum_hfm_diag_max) {
#if SW_GEN < 430069
					if (flt_o2_up_b1_stuck || flt_o2_up_b2_stuck) {
#endif
					fmon_fault_type = 1;
					FLT_REPORT(FLT_116, (const uint8 *)(c_6D08E + FLT_116), b_FDC0_4)
#if SW_GEN < 430069
					}
#endif
				} else {
					FLT_REPORT(FLT_116, (const uint8 *)(c_6D08E + FLT_116), b_FDC0_4)
				}
				sum_hfm_diag = 0;
				sum_hfm = 0;
			}
		}
	} else {
		sum_hfm_diag = 0;
		sum_hfm = 0;
	}
}

#if SW_GEN >= 430066   /* 430069 only, no counterpart in 430037 */
/* No 037 twin: (1) link order - 037 goes from ee_load/store_rec_v40492 straight to vanos.c ch_timers_reset; the 069
   run fmon_flt157_flag_sync, thr_flt992a_9936_reload, thr_flt9936_reload, fmon_tam_tco_plaus_diag, ee_load_rec_v404c1, fuel_v404c0_latch, tam_v404c1_latch, ee_store_rec_v404c1 has no 037 copy.
   (2) caller - the only call is at 069 0x589C4 (carved task 0x58740, after `calls 0D:9348`); its 037 twin 0x2DA3C
   (calls f37_2496E where 069 calls adc_oil_or_sw_debounce) ends with the same E338 counter step and `rets`, with neither call.
   (3) body - absdiff_s16_nosat (0x51BBA) has no byte copy in 037 and its only callers are 0x3F7C2/0x3F7D8 here. */
/* fmon_tam_tco_plaus_diag: the run step of the thr_flt992a_9936_reload monitor (bits of i_FD6A). Debounces fault 156 (FLT_REPORT4, error type 4
   while can_rx_slot1_valid and not b_FDBA_14); then, while none of b_FD6A_11/10 and opst_stop/8 is set, collects the
   conditions b_FD6A_9 (v_4043E run out), b_FD6A_10 (any blocking flag), b_FD6A_11 (tam/tam_latched_ee too far from
   tam_latched), b_FD6A_7 (v_404BF passes of a large absdiff_s16), b_FD6A_8 (v_41B6E passes above a speed); with 9, 8
   and 7 all set it reports fault 157 with error type 8. b_FD6A_6 follows b_FDC4_12 | b_FDC4_13. */
extern void fmon_report_tstinit(uint8 *a, const uint8 *b, uint8 c, uint8 d);
extern uint16 absdiff_s16_nosat(sint16 a, sint16 b);
extern sint8 v_404C0;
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
		FLT_CLR(fault_bits_1, FLT_156);
	}
run:
	if (!b_FD6A_11 && !b_FD6A_10 && !opst_stop && !opst_start) {
		if (v_4043E == 0 && tco_span_test_done && b_FD54_6)
			b_FD6A_9 = 1;
		if (c_70E03 != 0 || can_rx_slot1_valid || flt_tco_model_ok || b_FDB2_11 || flt_vs_sensor || b_FDC0_9 || b_FDC4_3 || b_FDB2_12 ||
		    b_FD4A_12 || b_FDB2_13)
			b_FD6A_10 = 1;
		v_404BD = absdiff_s16_nosat(tam, tam_latched);
		if (v_404BD > c_70CD0 || (uint8)(absdiff_s16_nosat(tam_latched_ee, tam_latched) > c_70CD1 ? 1 : 0))
			b_FD6A_11 = 1;
		if (c_70848 > t_ast && !b_FD6A_7 && t_es > c_708B6 && opst_idle && tco > c_70D09 &&
		    tam > c_70E38 && tam < c_70E34) {
			v_404BE = absdiff_s16((uint8)(add_u16_sat(tco, tco_raw) >> 1), (uint16)sens_signed_u8_scale_4_3(tam));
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

/* fmon_seed_cnt_414ff, fmon_seed_cnt_41523: leaf callbacks that copy half of the calibration byte c_abc_max_ivvt into v_414FF / v_41523 */
void fmon_seed_cnt_414ff(void) /* 430069: 0x34C74; name inferred */ { v_414FF = c_abc_max_ivvt >> 1; }
void fmon_seed_cnt_41523(void) /* 430069: 0x34C80; name inferred */ { v_41523 = c_abc_max_ivvt >> 1; }

#if SW_GEN >= 430056   /* no 430037 code with the same instruction sequence */
/* fmon_crank_req_latch: on the b_FD7A_6 request, set b_FD28_3 and b_FD28_4 (and b_FD28_5 when lv_ebr_det_act is set); the request is always cleared */
extern bit b_FD28_4;
void fmon_crank_req_latch(void) /* 430069: 0x2460E; name inferred */
{
    if (b_FD7A_6) {
        b_FD28_3 = 1;
        b_FD28_4 = 1;
        if (lv_ebr_det_act)
            b_FD28_5 = 1;
    }
    b_FD7A_6 = 0;
}

#endif


/* fmon_crank_cnt_half_seed: sets the v_40152 count to half of c_abc_max_cam plus one (no caller in the program area;
   the same value is the lower bound adc_pec7_scan_init raises v_40152 to). */
void fmon_crank_cnt_half_seed(void) /* 430069: 0x2252E; name inferred */
{
    v_40152 = (c_abc_max_cam >> 1) + 1;
}

