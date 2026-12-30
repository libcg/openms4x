/* fault_report.c - fault memory clearing and diagnostic reporting. */
#include "ms42.h"
#include "globals.h"
#include "protos.h"

struct s12 { uint8 a; uint8 b; uint8 pad[10]; };
extern struct s12 v_C63C[FAULT_RECORDS];

/* Clear all stored fault records, environment frames, and status flags. */
void dtc_clear_all(void) /* 0110C6: 0x3C724 */
{
    uint8 *p;
    uint8 i;
    fmem_snapshot_mask_init();
    fmem_v40588_buf_clear();
    hw_cam_vanos_vars_init();
    n_3CEAC();
    fmem_clear();
    ee_init20_init24_zero();
    p = v_C248;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_C26C;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_C290;
    for (i = 0; i < 0x24; i++) {
        *p = 0;
        p++;
    }
    p = v_C2B4;
    for (i = 0; i < 0x18; i++) {
        *p = 0;
        p++;
    }
    for (i = 0; i < FAULT_RECORDS; i++) {
        v_C63C[i].a = 0;
        v_C63C[i].b = 0;
    }
    for (i = 0; i < 6; i++)
        v_C21D[i] = 0;
#if SW_GEN >= 0x0110C6
    w_CF14 = 0;
    w_CF16 = 0;
#endif
}

#include "fltrep.h"

struct t22 {
    uint8 b0;
    uint8 b1;
#if SW_GEN >= 0x0110AB
    uint8 pad[2];
#else
    uint8 pad[6];
#endif
    const uint8 *p4;
    const uint8 *p6;
    const uint8 *p8;
    const uint8 *pA;
#if SW_GEN >= 0x0110AB
    uint8 pad3[4];
#endif
};

extern uint16 i_FD82;
extern uint8 fmon_fault_type, fmem_stored_cnt, fmem_active_cnt;
extern uint8 fmem_stored_ids[], fmem_active_ids[];
extern uint8 trt_lo_u8, v_CF05;
extern const struct t22 c_52198[];
extern bit b_FD80_13, b_FD82_5, b_FD82_6, b_FD82_7;
extern void fmon_confirm(struct fmon *o, const struct t22 *t);

/* Debounce one fault entry with increment c and limit d, starting the
 * test counter at half the limit. */
void fmon_report_tstinit(struct fmon *o, const struct t22 *t, uint8 c, uint8 d) /* 0110C6: 0x24548 */
{
    uint16 n;
    uint16 m;
    uint8 f;

    i_FD82 = o->flags;
    n = o->deb;
    if (!(uint8)((f = o->st) & 0x20) && d != 0) {
        if (b_FD80_13 && (uint8)(t->b1 & 0x0F)) {
            m = o->tst;
            if (!(uint8)(0x40 & f)) {
                m = d >> 1;
                m++;
                f |= 0x40;
            }
            m += c;
            if (m >= d) {
                m = d;
                f |= 0x20;
            }
            o->tst = m;
        } else if (t->b1 == 0)
            f |= 0x20;
        o->st = f;
    }
    if (fmon_fault_type == 0) {
        if ((uint8)n != 0) {
            n--;
            if (n == 0 && b_FD82_5) {
                b_FD82_7 = 1;
                b_FD82_6 = 0;
                o->flags = (uint8)i_FD82;
            }
            o->deb = n;
        }
    } else {
        if ((uint8)n < d) {
#if SW_GEN < 0x0110C6
            if ((uint8)n == 0 && !b_FD82_5 && o->flags == 0) {
#else
            if (o->flags == 0) {
#endif
                fmem_stored_ids[fmem_stored_cnt] = t - c_52198;
                fmem_stored_cnt++;
                o->env0 = *t->p4;
                o->env1 = *t->p6;
                o->env2 = *t->p8;
                o->env3 = *t->pA;
                i_FD82 = fmon_fault_type | (t->b1 & 0x10);
                o->flags = (uint8)i_FD82;
                o->b9 = trt_lo_u8;
                o->b8 = v_CF05;
            }
            n += c;
            if (n >= d) {
                n = d;
                if (!b_FD82_5) {
                    fmem_active_ids[fmem_active_cnt] = t - c_52198;
                    fmem_active_cnt++;
                    b_FD82_5 = 1;
                }
                if (!b_FD82_6) {
                    b_FD82_6 = 1;
                    if (o->count < 0xFF)
                        o->count++;
                }
                o->flags = (uint8)i_FD82;
                o->age = 0x28;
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

/* Debounce one fault entry with increment c and limit d, starting the
 * test counter at half the limit, and keep the high flag nibble. */
void fmon_report_notype(struct fmon *o, const struct t22 *t, uint8 c, uint8 d) /* 0110C6: 0x2490E */
{
    uint16 n;
    uint16 m;
    uint8 f;

    i_FD82 = o->flags;
    n = o->deb;
    if (!(uint8)((f = o->st) & 0x20) && d != 0) {
        if (b_FD80_13 && (uint8)(t->b1 & 7)) {
            m = o->tst;
            if (!(uint8)(0x40 & f)) {
                m = d >> 1;
                m++;
                f |= 0x40;
            }
            m += c;
            if (m >= d) {
                m = d;
                f |= 0x20;
            }
            o->tst = m;
        } else if (t->b1 == 0)
            f |= 0x20;
        o->st = f;
    }
    if (fmon_fault_type == 0) {
        if ((uint8)n != 0) {
            n--;
            if (n == 0 && b_FD82_5) {
                b_FD82_7 = 1;
                b_FD82_6 = 0;
                o->flags = (uint8)i_FD82;
            }
            o->deb = n;
        }
    } else {
        if ((uint8)n < d) {
#if SW_GEN < 0x0110C6
            if ((uint8)n == 0 && !b_FD82_5 && o->flags == 0) {
#else
            if (o->flags == 0) {
#endif
                fmem_stored_ids[fmem_stored_cnt] = t - c_52198;
                fmem_stored_cnt++;
                o->env0 = *t->p4;
                o->env1 = *t->p6;
                o->env2 = *t->p8;
                o->env3 = *t->pA;
                i_FD82 = fmon_fault_type | (t->b1 & 0x10);
                o->flags = (uint8)i_FD82;
                o->b9 = trt_lo_u8;
                o->b8 = v_CF05;
            }
            n += c;
            if (n >= d) {
                n = d;
                if (!b_FD82_5) {
                    fmem_active_ids[fmem_active_cnt] = t - c_52198;
                    fmem_active_cnt++;
                    b_FD82_5 = 1;
                }
                if (!b_FD82_6) {
                    b_FD82_6 = 1;
                    if (o->count < 0xFF)
                        o->count++;
                }
                o->age = 0x28;
                fmon_confirm(o, t);
            }
        } else if (d != 0) {
            n = d;
            fmon_confirm(o, t);
        }
        o->flags = ((uint8)i_FD82 & 0xF0) | fmon_fault_type;
        o->deb = n;
        fmon_fault_type = 0;
    }
}
