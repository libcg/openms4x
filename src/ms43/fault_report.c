/* fault_report.c - fault monitors and the fault memory: confirmation, healing, environment frames, clearing (continued).
   Its own translation unit because it declares c_6D08E with a different type and calls fmon_confirm through a different prototype than fault_memory.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "calobj.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "protos.h"

/* fmon_report_notype and fmon_report_tstinit, diagnostic debounce of one fault entry with an increment c and a limit d
   (the four-parameter sibling of fmon_report; same struct layouts as fault_monitor.c) */
struct t22 { uint8 b0; uint8 b1; uint8 pad[8]; uint8 *p10; uint8 *p12; uint8 *p14; uint8 *p16; uint8 pad2[4]; };

struct s12 { uint8 a; uint8 b; uint8 pad[10]; };

extern const struct t22 c_6D08E[];
extern struct s12 v_411E4[0xA2];
extern uint16 v_411C4;
extern uint8 v_4019A[6], v_u8_40824, v_41052[], v_41076[], v_4109A[], v_410BE[];
extern volatile uint16 i_FDA0;

extern void fmon_confirm(struct fmon *o, const struct t22 *t);
extern void n_424EC(void), ee_init20_init24_zero(void);

void fmon_report_tstinit(struct fmon *o, const struct t22 *t, uint8 c, uint8 d) /* 430069: 0x2B27C; name inferred */
{
    uint16 n;
    uint16 m;
    uint8 f;
    i_FDA0 = o->flags;
    n = o->deb;
    if (!(uint8)((f = o->st) & FMON_ST_TESTED) && d != 0) {
        if (fmon_obd_cycle_en && (uint8)(t->b1 & 0x0F)) {
            m = o->tst;
            if (!(uint8)(FMON_ST_TSTINIT & f)) {
                m = d >> 1;
                m++;
                f |= FMON_ST_TSTINIT;
            }
            m += c;
            if (m >= d) {
                m = d;
                f |= FMON_ST_TESTED;
            }
            o->tst = m;
        } else if (t->b1 == 0)
            f |= FMON_ST_TESTED;
        o->st = f;
    }
    if (fmon_fault_type == 0) {
        if ((uint8)n != 0) {
            n--;
            if (n == 0 && fmon_entry_latch) {
                b_FDA0_7 = 1;
                fmon_fault_active = 0;
                o->flags = (uint8)i_FDA0;
            }
            o->deb = n;
        }
    } else {
        if ((uint8)n < d) {
            if (o->flags == 0) {
                fmem_stored_ids[fmem_stored_cnt] = t - c_6D08E;
                fmem_stored_cnt++;
                o->env0 = *t->p10;
                o->env1 = *t->p12;
                o->env2 = *t->p14;
                o->env3 = *t->p16;
                i_FDA0 = fmon_fault_type | (t->b1 & FDEF_OBD);
                o->flags = (uint8)i_FDA0;
                o->b9 = v_u8_40824;
                o->b8 = v_40825;
            }
            n += c;
            if (n >= d) {
                n = d;
                if (!fmon_entry_latch) {
                    fmem_active_ids[fmem_active_cnt] = t - c_6D08E;
                    fmem_active_cnt++;
                    fmon_entry_latch = 1;
                }
                if (!fmon_fault_active) {
                    fmon_fault_active = 1;
                    if (o->count < U8_MAX)
                        o->count++;
                }
                o->flags = (uint8)i_FDA0;
                o->age = FMON_AGE_START;
                fmon_confirm(o, t);
            }
        } else if (d != 0) {
            n = d;
            fmon_confirm(o, t);
        }
        o->deb = n;
        fmon_fault_type = 0;
    }
}

void fmon_report_notype(struct fmon *o, const struct t22 *t, uint8 c, uint8 d) /* 430069: 0x2B666; name inferred */
{
    uint16 n;
    uint16 m;
    uint8 f;
    i_FDA0 = o->flags;
    n = o->deb;
    if (!(uint8)((f = o->st) & FMON_ST_TESTED) && d != 0) {
        if (fmon_obd_cycle_en && (uint8)(t->b1 & 7)) {
            m = o->tst;
            if (!(uint8)(FMON_ST_TSTINIT & f)) {
                m = d >> 1;
                m++;
                f |= FMON_ST_TSTINIT;
            }
            m += c;
            if (m >= d) {
                m = d;
                f |= FMON_ST_TESTED;
            }
            o->tst = m;
        } else if (t->b1 == 0)
            f |= FMON_ST_TESTED;
        o->st = f;
    }
    if (fmon_fault_type == 0) {
        if ((uint8)n != 0) {
            n--;
            if (n == 0 && fmon_entry_latch) {
                b_FDA0_7 = 1;
                fmon_fault_active = 0;
                o->flags = (uint8)i_FDA0;
            }
            o->deb = n;
        }
    } else {
        if ((uint8)n < d) {
            if (o->flags == 0) {
                fmem_stored_ids[fmem_stored_cnt] = t - c_6D08E;
                fmem_stored_cnt++;
                o->env0 = *t->p10;
                o->env1 = *t->p12;
                o->env2 = *t->p14;
                o->env3 = *t->p16;
                i_FDA0 = fmon_fault_type | (t->b1 & FDEF_OBD);
                o->flags = (uint8)i_FDA0;
                o->b9 = v_u8_40824;
                o->b8 = v_40825;
            }
            n += c;
            if (n >= d) {
                n = d;
                if (!fmon_entry_latch) {
                    fmem_active_ids[fmem_active_cnt] = t - c_6D08E;
                    fmem_active_cnt++;
                    fmon_entry_latch = 1;
                }
                if (!fmon_fault_active) {
                    fmon_fault_active = 1;
                    if (o->count < U8_MAX)
                        o->count++;
                }
                o->age = FMON_AGE_START;
                fmon_confirm(o, t);
            }
        } else if (d != 0) {
            n = d;
            fmon_confirm(o, t);
        }
        o->flags = ((uint8)i_FDA0 & FMON_FL_NOTYPE) | fmon_fault_type;
        o->deb = n;
        fmon_fault_type = 0;
    }
}

void dtc_clear_all(void) /* 430069: 0x41D76; name inferred */
{
    uint8 *p;
    uint8 i;
    fmem_clear();
    fmem_snapshot_mask_init();
    hw_cam_vanos_vars_init();
    n_424EC();
    fmem_v40588_buf_clear();
    ee_init20_init24_zero();
    p = v_41052;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_41076;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_4109A;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_410BE;
    for (i = 0; i < 0x18; i++) {
        *p = 0;
        p++;
    }
    for (i = 0; i < FAULT_RECORDS; i++) {
        v_411E4[i].a = 0;
        v_411E4[i].b = 0;
    }
    for (i = 0; i < 6; i++)
        v_4019A[i] = 0;
    v_411C2 = 0;
    v_411C4 = 0;
}
