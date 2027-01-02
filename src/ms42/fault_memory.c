/* fault_memory.c - MS42 EEPROM fault reporting and bank-B flag reload. */
#include "ms42.h"
#include "globals.h"
#include "fltrep.h"
#include "protos.h"

extern bit b_FD82_5, b_FD82_6, b_FD82_7;
extern bit b_FD94_9, b_FD94_10, b_FD94_11, b_FD94_12;
extern bit b_FD94_13, b_FD94_14, b_FD94_15, b_FD96_0;

#define fmon_entry_latch  b_FD82_5
#define fmon_fault_active b_FD82_6

#define FMON_ST_TESTED  0x20
#define FMON_AGE_START  0x28
#define FDEF_OBD        0x10

struct fmon_rec {
    uint8 flags;
    uint8 pad1;
    uint8 count;
    uint8 age;
    uint8 env0;
    uint8 env1;
    uint8 env2;
    uint8 env3;
    uint8 b8;
    uint8 b9;
    uint8 st;
    uint8 padB;
};

struct fdef_ee {
    uint8 b0;
    uint8 b1;
#if SW_GEN >= 0x0110AB
    uint8 pad2[2];
#else
    uint8 pad2[6];
#endif
    const uint8 *p4;
    const uint8 *p6;
};

extern uint16 i_FD82;                   /* 0110C6: 0xFD82 */
extern uint8 fmem_active_cnt;           /* 0110C6: 0xC62F */
extern uint8 fmem_stored_cnt;           /* 0110C6: 0xC630 */
extern uint8 fmem_active_ids[];         /* 0110C6: 0xCD18 */
extern uint8 fmem_stored_ids[];         /* 0110C6: 0xCDAB */
extern uint8 trt_lo_u8;                 /* 0110C6: 0xCF04 */
extern uint8 v_CF05;                    /* 0110C6: 0xCF05 */
extern uint16 sys_ee_fault_flags;       /* 0110C6: 0xE1DA */
extern uint8 sys_ee_fault_flags_hi;     /* 0110C6: 0xE1DB */
extern struct fmon_rec fmon_ee_rec;     /* 0110C6: 0xC9AA */
extern const struct fdef_ee c_fdef_ee;  /* 0110C6: 0x52638 */

extern uint8 bank_b0_state_down_diag;   /* 0110C6: 0xE41A */
extern uint8 bank_b1_state_down_diag;   /* 0110C6: 0xE504 */
extern uint8 fmon_rec_cc9e;             /* 0110C6: 0xCC9E */
extern uint8 fmon_rec_ccaa;             /* 0110C6: 0xCCAA */
extern uint8 fmon_rec_ccb6;             /* 0110C6: 0xCCB6 */
extern uint8 fmon_rec_ccc2;             /* 0110C6: 0xCCC2 */
extern uint8 fmon_rec_ccce;             /* 0110C6: 0xCCCE */
extern uint8 fmon_rec_ccda;             /* 0110C6: 0xCCDA */
extern uint8 fmon_rec_cce6;             /* 0110C6: 0xCCE6 */
extern uint8 fmon_rec_ccf2;             /* 0110C6: 0xCCF2 */

extern void fmon_confirm(struct fmon_rec *r, const struct fdef_ee *d); /* 0110C6: 0x24472 */
extern void flagrec_load(uint8 *r);                                    /* 0110C6: 0x24BD6 */
extern void fmem_bank_b_flags_clear(void);                             /* 0110C6: 0x380E4 */

/* Report EEPROM fault bitmask m into fmon_ee_rec and confirm. */
void fmon_report_ee(uint16 m) /* 0110C6: 0x2482C */
{
    i_FD82 = fmon_ee_rec.flags;
    if (c_fdef_ee.b1 == 0 || (uint8)(c_fdef_ee.b1 & 7))
        fmon_ee_rec.st |= FMON_ST_TESTED;
    if (!(sys_ee_fault_flags & m)) {
        if (fmon_fault_active) {
            if (sys_ee_fault_flags == 0) {
                fmon_fault_active = 0;
                b_FD82_7 = 1;
            }
            fmon_ee_rec.flags = (uint8)i_FD82;
        }
    } else {
        if (!fmon_entry_latch) {
            fmem_active_ids[fmem_active_cnt] = FMEM_ACTIVE_ID_END;
            fmem_stored_ids[fmem_stored_cnt] = fmem_active_ids[fmem_active_cnt];
            fmem_active_cnt++;
            fmem_stored_cnt++;
            fmon_ee_rec.env0 = *c_fdef_ee.p4;
            fmon_ee_rec.env1 = *c_fdef_ee.p6;
            fmon_ee_rec.b9 = trt_lo_u8;
            fmon_ee_rec.b8 = v_CF05;
            i_FD82 = (c_fdef_ee.b1 & FDEF_OBD) | 0x28;
        }
        fmon_ee_rec.env2 |= (uint8)m & sys_ee_fault_flags;
        fmon_ee_rec.env3 |= (m >> 8) & sys_ee_fault_flags_hi;
        if (!fmon_fault_active) {
            fmon_fault_active = 1;
            fmon_ee_rec.flags = (uint8)i_FD82;
            if (fmon_ee_rec.count < U8_MAX)
                fmon_ee_rec.count++;
            fmon_ee_rec.age = FMON_AGE_START;
        }
        fmon_confirm(&fmon_ee_rec, &c_fdef_ee);
    }
}

/* Reset bank-B diagnostic flags and reload downstream O2 monitor flags. */
void fmem_bank_b_flags_reload(void) /* 0110C6: 0x38116 */
{
    fmem_bank_b_flags_clear();
    bank_b0_state_down_diag &= 0xE7;
    flagrec_load(&fmon_rec_cc9e);
    b_FD94_9 = fmon_fault_active;
    flagrec_load(&fmon_rec_ccce);
    b_FD94_13 = fmon_fault_active;
    flagrec_load(&fmon_rec_ccb6);
    b_FD94_11 = fmon_fault_active;
    flagrec_load(&fmon_rec_cce6);
    b_FD94_15 = fmon_fault_active;
    bank_b1_state_down_diag &= 0xE7;
    flagrec_load(&fmon_rec_ccaa);
    b_FD94_10 = fmon_fault_active;
    flagrec_load(&fmon_rec_ccda);
    b_FD94_14 = fmon_fault_active;
    flagrec_load(&fmon_rec_ccc2);
    b_FD94_12 = fmon_fault_active;
    flagrec_load(&fmon_rec_ccf2);
    b_FD96_0 = fmon_fault_active;
}

/* Snapshot fault words and handle pending readiness requests (counterpart of MS43 fmem_readiness_snapshot_update). */
extern bit b_FD8C_12;
extern uint8 v_C224;                    /* 0110C6: 0xC224 */
extern uint8 v_C246;                    /* 0110C6: 0xC246 */
extern uint8 v_C378;                    /* 0110C6: 0xC378 */
extern uint16 w_D00A[];                 /* 0110C6: 0xD00A */
extern uint16 w_D01E[];                 /* 0110C6: 0xD01E */
extern const uint8 c_4816F;             /* 0110C6: 0x4816F */

/* 011025 clears the snapshot state inline instead of calling n_3CEAC. */
#if SW_GEN >= 0x0110AB
#define FMEM_SNAPSHOT_CLEAR() n_3CEAC()
#else
#define FMEM_SNAPSHOT_CLEAR() \
    do { \
        b_FD80_4 = 0; \
        b_FD80_5 = 0; \
        b_FD80_6 = 0; \
        v_C246 = 0; \
    } while (0)
#endif

void f_3BBA8(void) /* 0110C6: 0x3BBA8 */
{
    uint8 i;

    if (v_C224 >= c_4816F) {
#if SW_GEN >= 0x0110C6
        for (i = 0; i < 10; i++)
#else
        for (i = 0; i < 9; i++)
#endif
            w_D01E[i] = w_D00A[i];
    }
    if (!b_FD8C_12) {
        if (v_C378 & 0x20) {
            if ((v_C378 & 7) == 2)
                fmon_capture_env(0xFF);
            else if ((v_C378 & 7) == (v_C246 & 2))
                FMEM_SNAPSHOT_CLEAR();
            v_C378 &= 0xDF;
        } else if (v_C378 & 0x40) {
            if ((v_C378 & 7) == (v_C246 & 2))
                FMEM_SNAPSHOT_CLEAR();
            v_C378 &= 0xBF;
        }
    } else {
        if (v_C246 & 2)
            FMEM_SNAPSHOT_CLEAR();
    }
}

struct fmem_s12 { uint8 a; uint8 b; uint8 pad[10]; };
struct fmem_desc { uint8 pad[9]; uint8 f; uint8 rest[6]; };

extern struct fmem_s12 v_C63C[FAULT_RECORDS];   /* 0110C6: 0xC63C */
extern const uint8 c_52198[];            /* 0110C6: 0x52198 */
extern uint8 v_C24C[];                          /* 0110C6: 0xC24C */
extern uint8 v_C270[];                          /* 0110C6: 0xC270 */
extern uint8 v_C294[];                          /* 0110C6: 0xC294 */
extern uint8 v_C2B8[];                          /* 0110C6: 0xC2B8 */
extern uint8 fmem_env_slot_find(uint8 k);                   /* 0110C6: 0x3BB70 */

/* Mark fault k as tested and flag its environment frame (counterpart of MS43 fmon_mark_tested_slot). */
void f_3CDB4(uint8 k) /* 0110C6: 0x3CDB4 */
{
    uint8 j;

    if (!(uint8)(v_C63C[k].a & 0x20)) {
        v_C63C[k].a |= 0x20;
        if (c_52198[k * 16 + 1] & 0x60) {
            if ((j = fmem_env_slot_find(k)) < 6) {
                v_C24C[j * 6] |= 0x20;
                v_C270[j * 6] |= 0x20;
                v_C294[j * 6] |= 0x20;
            } else if ((j = fmem_env_slot_find(k) - 6) < 4)
                v_C2B8[j * 6] |= 0x20;
        }
    }
}

extern uint8 v_C245;                    /* 0110C6: 0xC245 */
extern uint8 v_C248[];                  /* 0110C6: 0xC248 */
extern uint8 v_C26C[];                  /* 0110C6: 0xC26C */
extern uint8 v_C290[];                  /* 0110C6: 0xC290 */
extern uint8 v_C2B4[];                  /* 0110C6: 0xC2B4 */
extern void n_3CEAC(void);              /* 0110C6: 0x3CEAC */
extern void n_3CF92(uint8 *p);          /* 0110C6: 0x3CF92 */

/* Clear fault record k and its environment frames (counterpart of MS43 fmem_record_clear). */
void f_3B980(uint8 k) /* 0110C6: 0x3B980 */
{
    uint8 j;

    v_C63C[k].a &= 0x70;
    if (k == v_C245)
        n_3CEAC();
    if (c_52198[k * 16 + 1] & 0x60) {
        j = fmem_env_slot_find(k);
        if (j < 6) {
            n_3CF92(v_C248 + j * 6);
            n_3CF92(v_C26C + j * 6);
            n_3CF92(v_C290 + j * 6);
        } else {
            if ((sint16)(j - 6) < 4)
                n_3CF92(v_C2B4 + j * 6);
        }
    }
}

extern uint16 w_D034, w_E10E;
extern const uint16 c_486D4;
extern const uint8 c_4838D;
extern uint16 f_6075C(uint16 a, uint16 b, uint16 c);        /* 0110C6: 0x6075C */

/* Filter the idle torque reserve and report whether it is steady
 * (counterpart of MS43 n_425EC). */
sint16 n_3CFAC(void) /* 0110C6: 0x3CFAC */
{
    w_D034 = f_6075C(w_D034, w_E10E, c_486D4);
    if (c_4838D > f_60000(HI_BYTE(w_D034) - HI_BYTE(w_E10E)))
        return -1;
    w_D034 = w_E10E;
    return 0;
}

struct fdef16 {
    uint8 b0;
    uint8 b1;
#if SW_GEN >= 0x0110AB
    uint8 pad2[2];
    const uint8 *p4;
    const uint8 *p6;
    const uint8 *p8;
    const uint8 *pA;
#else
    uint8 pad2[6];
    const uint8 *p8;
    const uint8 *pA;
    const uint8 *pC;
    const uint8 *pE;
#endif
};

extern uint8 fmon_fault_type;           /* 0110C6: 0xC62E */

/* Report a fault monitor result (counterpart of MS43 fmon_report). */
void fmon_report(struct fmon_rec *o, const struct fdef16 *t) /* 0110C6: 0x24722 */
{
    i_FD82 = o->flags;
    if (t->b1 == 0 || ((uint8)(t->b1 & 0x0F) && fmon_obd_cycle_en))
        o->st |= FMON_ST_TESTED;
    if (fmon_fault_type == 0) {
        if (fmon_fault_active) {
            b_FD82_7 = 1;
            fmon_fault_active = 0;
            o->flags = (uint8)i_FD82;
        }
    } else {
        if (!fmon_fault_active) {
            if (!fmon_entry_latch) {
                fmem_active_ids[fmem_active_cnt] = ((const uint8 *)t - c_52198) >> 4;
                fmem_stored_ids[fmem_stored_cnt] = fmem_active_ids[fmem_active_cnt];
                fmem_active_cnt++;
                fmem_stored_cnt++;
#if SW_GEN >= 0x0110AB
                o->env0 = *t->p4;
                o->env1 = *t->p6;
                o->env2 = *t->p8;
                o->env3 = *t->pA;
#else
                o->env0 = *t->p8;
                o->env1 = *t->pA;
                o->env2 = *t->pC;
                o->env3 = *t->pE;
#endif
                i_FD82 = fmon_fault_type | (t->b1 & FDEF_OBD) | 0x20;
                o->b9 = trt_lo_u8;
                o->b8 = v_CF05;
            }
            fmon_fault_active = 1;
            o->flags = (uint8)i_FD82;
            if (o->count < U8_MAX)
                o->count++;
            o->age = FMON_AGE_START;
            fmon_confirm(o, (const struct fdef_ee *)t);
        } else
            fmon_confirm(o, (const struct fdef_ee *)t);
        fmon_fault_type = 0;
    }
}

extern uint8 fmem_env_slots[];          /* 0110C6: 0xC24C */

/* True when the environment slot of a fault carries bit 4 (counterpart of
 * MS43 fmem_env_slot_bit4_get). */
bit f_3CD80(uint8 a) /* 0110C6: 0x3CD80 */
{
    uint8 i;
    return (i = fmem_env_slot_find(a)) < 6 && (uint8)(fmem_env_slots[i * 6] & 0x10);
}

/* f_3C7E0: idle speed adaptation diagnosis
 * (counterpart of MS43 fmem_idle_adapt_diag). */
extern bit b_FD3C_2;
extern bit b_FD62_0;
extern bit b_FD40_3;
extern bit b_FD26_0;
extern bit b_FD5C_7;
extern bit b_FD8A_14;
extern bit b_FD8A_15;
extern bit b_FD8C_0;
extern bit b_FD90_10;
extern bit b_FD88_13;
extern bit b_FD84_4;
extern bit b_FD94_4;
extern bit b_FD8C_3;
extern bit b_FD8C_4;
extern bit b_FD8C_6;
extern bit b_FD8C_7;
#if SW_GEN < 0x0110AB
extern bit b25_FD80_5, b25_FD80_8;
#endif
extern bit b_FD94_5;
extern bit b_FD82_6;
extern uint8 v_C442;                    /* 0110C6: 0xC442 */
extern uint8 v_C424;                    /* 0110C6: 0xC424 */
extern uint8 v_FA45;                    /* 0110C6: 0xFA45 */
extern uint16 w_E252;                   /* 0110C6: 0xE252 */
extern uint16 w_E16C;                   /* 0110C6: 0xE16C */
extern uint16 w_FA22;                   /* 0110C6: 0xFA22 */
extern uint8 v_C2DC;                    /* 0110C6: 0xC2DC */
extern uint8 v_C2DB;                    /* 0110C6: 0xC2DB */
extern uint8 v_CC78;                    /* 0110C6: 0xCC78 */
extern uint16 w_CFF2;                   /* 0110C6: 0xCFF2 */
extern struct fmon_rec v_CC6E;           /* 0110C6: 0xCC6E */
extern const struct fdef16 c_529E8;
extern const uint8 c_483AB, c_483A9, c_482B0, c_482C4, c_482C5, c_4817E, c_48171;
extern const uint16 c_487D6;
extern sint16 n_3CFAC(void);             /* 0110C6: 0x3CFAC */

void f_3C7E0(void) /* 0110C6: 0x3C7E0 */
{
    if (n_3CFAC() != 0 && b_FD3C_2 && b_FD62_0 && !b_FD40_3 && v_C442 == 0 &&
        v_C424 > c_483AB && v_C424 < c_483A9 && v_FA45 < c_482B0 &&
        w_E252 < c_487D6 && b_FD26_0 && !b_FD5C_7 && !b_FD8A_14 && !b_FD8A_15 &&
#if SW_GEN >= 0x0110AB
        !b_FD8C_0 && !b_FD90_10 && !b_FD88_13 && !b_FD84_4 && !b_FD94_4 &&
        !b_FD8C_3 && !b_FD8C_4 && !b_FD8C_6 && !b_FD8C_7) {
#else
        !b_FD8C_0 && !b_FD90_10 && !b_FD88_13 && !b_FD94_4 &&
        !b_FD8C_3 && !b25_FD80_5 && !b_FD8C_6 && !b25_FD80_8) {
#endif
        if ((uint16)c_482C4 + w_E16C < w_FA22 || w_E16C - c_482C5 > w_FA22)
            v_C2DC++;
        v_C2DB++;
        if (v_C2DB > c_4817E) {
            if (v_C2DC > c_48171)
                fmon_fault_type = 8;
            fmon_report(&v_CC6E, &c_529E8);
            b_FD94_5 = b_FD82_6;
            if (v_CC78 & 0x20)
#if SW_GEN >= 0x0110C6
                w_CFF2 &= 0xFFDF;
#else
#if SW_GEN >= 0x0110AB
                w_CFF2 &= 0xFFFB;
#else
                w_CFF2 &= 0xFFF7;
#endif
#endif
            v_C2DC = 0;
            v_C2DB = 0;
        }
    }
}

extern uint16 w_F994;
extern uint8 v_C332, v_C9B4;
extern bit b_FDA8_13, b_FD76_13, b_FDA6_13, b_FD8C_10;

/* Clear the timer word and update the fault status bits from v_C332. */
void f_74514(void) /* 0110C6: 0x74514 */
{
    w_F994 = 0;
    v_C332 &= 0xFE;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
    if (b_FD8C_10) {
        v_C9B4 |= 0x20;
        fmon_confirm(&fmon_ee_rec, &c_fdef_ee);
    }
}

/* One-time initialisation of the fault monitor state, then confirm the stored fault records. */
extern void f_60B40(uint16 a, uint8 b);                      /* 0110C6: 0x60B40 */
extern uint8 f_60BDE(uint16 a);                              /* 0110C6: 0x60BDE */
extern void f_3CDB4(uint8 k);                                /* 0110C6: 0x3CDB4 */
extern bit b_FD80_13, b_FD92_1, b_FD92_0;
extern uint16 i_FD80;
extern uint8 v_C224, v_C2D6, v_C2D7, v_C2D8, v_C2D9, v_C2D4, v_C2DA;
extern uint8 v_C228, v_C229, v_C22A, v_C22B, v_C187;
extern const uint8 c_48FC3[], c_4F6C2[], c_48219;
extern struct fmon_rec v_CB7E, v_CB72;
extern const struct fdef_ee c_528A8, c_52898;

#if SW_GEN >= 0x0110AB
void f_3B6DC(void) /* 0110C6: 0x3B6DC */
{
    if (b_FD80_13)
        return;
    b_FD80_13 = 1;
    if (v_C224 != 0xFF)
        v_C224++;
    f_60B40((uint16)c_48FC3, v_C187);
    v_C2D6 = f_60BDE((uint16)c_4F6C2);
    v_C2D7 = 0;
    v_C2D8 = 0;
    v_C2D9 = 0;
    v_C2D4 = 0xFF;
#if SW_GEN >= 0x0110C6
    v_C2DA = c_48219 >> 1;
    i_FD80 &= 0x2077;
#else
    i_FD80 &= 0x207F;
#endif
    v_C228 = 0;
    v_C229 = 0;
    v_C22A = 0;
    v_C22B = 0;
#if SW_GEN >= 0x0110C6
    f_3CDB4(0x6E);
    f_3CDB4(0x65);
    f_3CDB4(0x6D);
    f_3CDB4(0x6F);
    f_3CDB4(0x6A);
    f_3CDB4(0x6B);
    f_3CDB4(0x71);
    f_3CDB4(0x70);
#else
    f_3CDB4(0x6D);
    f_3CDB4(0x64);
    f_3CDB4(0x6C);
    f_3CDB4(0x69);
    f_3CDB4(0x6A);
    f_3CDB4(0x6F);
    f_3CDB4(0x6E);
#endif
    if (b_FD92_1)
        fmon_confirm(&v_CB7E, &c_528A8);
    if (b_FD92_0)
        fmon_confirm(&v_CB72, &c_52898);
}
#else
extern bit b25_FD5E_13, b25_FD84_14, b25_FD84_15;
extern uint16 i25_FD5E;
extern uint8 v25_D4E2, v25_CCAB, v25_D53E, v25_D53F, v25_D540, v25_D541, v25_D53C;
extern uint8 v25_D4DA, v25_D4DB, v25_D4DC, v25_D4DD;
extern uint8 v25_D254, v25_D1E8, v25_D248, v25_D224, v25_D230, v25_D26C, v25_D260;
extern const uint8 c25_48DB0[], c25_4EFE3[];
extern struct fmon_rec v25_D262, v25_D256;
extern const struct fdef_ee c25_52844, c25_52834;
extern uint8 f_60C2C(uint16 tab); /* 0110C6: 0x60C2C */

void f_3B6DC(void) /* 0110C6: 0x3B6DC */
{
    if (b25_FD5E_13)
        return;
    b25_FD5E_13 = 1;
    if (v25_D4E2 != 0xFF)
        v25_D4E2++;
    f_60B40((uint16)c25_48DB0, v25_CCAB);
    v25_D53E = f_60C2C((uint16)c25_4EFE3);
    v25_D53F = 0;
    v25_D540 = 0;
    v25_D541 = 0;
    v25_D53C = 0xFF;
    i25_FD5E &= 0xE07F;
    v25_D4DA = 0;
    v25_D4DB = 0;
    v25_D4DC = 0;
    v25_D4DD = 0;
    v25_D254 |= 0x20;
    v25_D1E8 |= 0x20;
    v25_D248 |= 0x20;
    v25_D224 |= 0x20;
    v25_D230 |= 0x20;
    v25_D26C |= 0x20;
    v25_D260 |= 0x20;
    if (b25_FD84_15)
        fmon_confirm(&v25_D262, &c25_52844);
    if (b25_FD84_14)
        fmon_confirm(&v25_D256, &c25_52834);
}
#endif

extern void f_1A0EE(void);
extern bit b_FD28_5;

void f_746FE(void) /* 0110C6: 0x746FE */
{
    f_1A0EE();
    if (b_FD28_5) {
        w_F994 = 0;
        v_C332 &= 0xFE;
        if (v_C332 == 0) {
            b_FDA8_13 = 1;
            if (!b_FD76_13)
                b_FDA6_13 = 1;
        } else {
            b_FDA8_13 = 0;
            if (!b_FD76_13)
                b_FDA6_13 = 0;
        }
    }
}

extern uint16 w_F9A2;

void f_74316(void) /* 0110C6: 0x74316 */
{
    f_1A0EE();
    w_F994 = 0;
    v_C332 &= 0xFE;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
    w_F9A2 = 0;
}

extern bit b_FD80_4, b_FD80_5, b_FD80_6;
extern volatile uint16 ONES_FF1E, ZEROS_FF1C;
extern uint16 w_E340, w_E42A, w_E344, w_E42E, w_E33C, w_E426;
extern uint16 bank0_ti_ad_fac_mmv, bank1_ti_ad_fac_mmv, bank0_lam_state_2, bank1_lam_state_2;
extern uint16 w_FA22;
extern uint8 v_FA27, v_C442;
extern uint16 w_CF08;
extern uint16 w_C22C, w_C22E, w_C230, w_C232, w_C234, w_C236, w_C238, w_C23A, w_C23C, w_C23E, w_C240;
extern uint8 v_C242, v_C243, v_C244;
#if SW_GEN >= 0x0110C6
extern const uint16 fl_615DE[];                  /* 0110C6: 0x615DE */
extern const uint8 l_A703[];
#define FMEM_ENV_TCO_AXIS fl_615DE
#define FMEM_ENV_TCO_CURVE l_A703
#else
#if SW_GEN >= 0x0110AB
extern const uint16 l_1538[];
extern const uint8 l_A526[];
#define FMEM_ENV_TCO_AXIS l_1538
#define FMEM_ENV_TCO_CURVE l_A526
#else
extern const uint16 l_1394[];
extern const uint8 l_A0D8[];
#define FMEM_ENV_TCO_AXIS l_1394
#define FMEM_ENV_TCO_CURVE l_A0D8
#endif
#endif
extern void f_60916(uint16 tab, uint16 x);               /* 0110C6: 0x60916 */
extern uint8 f_609A4(uint16 curve);                      /* 0110C6: 0x609A4 */

/* Capture the fault environment snapshot for fault n (0xFF: snapshot request
 * from v_C378), unless one is already frozen (counterpart of MS43 fmon_capture_env). */
void fmon_capture_env(uint8 n) /* 0110C6: 0x3BA24 */
{
    uint8 ok;
    if (b_FD80_6)
        return;
    if (n == 0xFF) {
        if ((v_C378 & 0x10) || !b_FD80_4) {
            v_C246 = v_C378;
            if (v_C378 & 0x10)
                b_FD80_6 = 1;
            else
                b_FD80_6 = 0;
            b_FD80_5 = 0;
            ok = ONES_FF1E;
        } else
            ok = ZEROS_FF1C;
    } else if ((c_52198[n * 16 + 1] & 0x60) || !b_FD80_4) {
        v_C246 = 1;
        if (c_52198[n * 16 + 1] & 0x60) {
            b_FD80_6 = 1;
            b_FD80_5 = 0;
        } else {
            b_FD80_6 = 0;
            if (c_52198[n * 16 + 1] & 0x08)
                b_FD80_5 = 1;
            else
                b_FD80_5 = 0;
        }
        ok = ONES_FF1E;
    } else if ((c_52198[n * 16 + 1] & 0x08) && !b_FD80_5) {
        v_C246 = 1;
        b_FD80_5 = 1;
        ok = ONES_FF1E;
    } else
        ok = ZEROS_FF1C;
    if (ok) {
        f_60916((uint16)FMEM_ENV_TCO_AXIS, w_CF08);
#if SW_GEN >= 0x0110AB
        w_C22C = w_E340;
        w_C22E = w_E42A;
        w_C230 = w_E344;
        w_C232 = w_E42E;
        w_C234 = w_E33C;
        w_C236 = w_E426;
        w_C238 = bank0_ti_ad_fac_mmv;
        w_C23A = bank1_ti_ad_fac_mmv;
        w_C23C = bank0_lam_state_2;
        w_C23E = bank1_lam_state_2;
        w_C240 = w_FA22;
        v_C242 = v_FA27;
        v_C243 = v_C442;
        v_C244 = f_609A4((uint16)FMEM_ENV_TCO_CURVE);
#else
        w_C22C = w_FA22;
        v_C242 = v_FA27;
        v_C244 = f_609A4((uint16)FMEM_ENV_TCO_CURVE);
        w_C22E = w_E340;
        w_C230 = w_E42A;
        v_C243 = v_C442;
        w_C232 = w_E344;
        w_C234 = w_E42E;
        w_C236 = w_E33C;
        w_C238 = w_E426;
        w_C23A = bank0_ti_ad_fac_mmv;
        w_C23C = bank1_ti_ad_fac_mmv;
        w_C23E = bank0_lam_state_2;
        w_C240 = bank1_lam_state_2;
#endif
        v_C245 = n;
        b_FD80_4 = 1;
    }
}

/* Reset the stored fault state and update the fault status bits from v_C332. */
extern uint8 v_C1DC, v_C333;
extern bit b_FD12_2, b_FD1E_0;
extern uint16 w_F9DE, w_F9E0, w_EFC8, w_D33A, w_D33C;
extern const uint8 c_48335;

void f_74552(void) /* 0110C6: 0x74552 */
{
    w_F9DE = 0;
    b_FD12_2 = 0;
    v_C1DC = 0;
    w_F9E0 = 0x0168;
#if SW_GEN >= 0x0110AB
    v_C333 = 0;
    v_C332 &= 0xF7;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
#endif
    w_F994 = c_48335;
    v_C332 &= 0xFE;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
    if (b_FD8C_10) {
        v_C9B4 |= 0x20;
        fmon_confirm(&fmon_ee_rec, &c_fdef_ee);
    }
    b_FD1E_0 = 1;
#if SW_GEN >= 0x0110C6
    w_EFC8 = 0;
    w_D33A = 0;
    w_D33C = 0;
#endif
}

extern void f_75B9C(void);
extern bit b_FD04_4;
extern void f_75B7A(void);
extern bit b_FD32_13, b_FD32_14, b_FD1C_15, b_FD26_0, b_FD8E_1, b_FD8E_2;
extern uint32 yl_F900, yl_F8F8;
extern uint16 w_F9CE, w_CFEC, w_F994;
extern uint8 v_C9FF, v_C9FE, v_CA08, v_C62E, v_CA0B, v_CA0A, v_CA14;
extern const uint8 c_483A6;
extern const uint8 c_481A3, c_481E8, c_481A5, c_481EA;
extern const uint8 c_526A8[], c_526B8[];
extern void f_24548(uint8 *o, const uint8 *t, uint8 a, uint8 b);
extern void f_2490E(uint8 *o, const uint8 *t, uint8 a, uint8 b);

/* Reset the stored fault state, report the two fault channels as f_7435C
 * does, and confirm the EEPROM fault when it is set. */
void f_745D8(void) /* 0110C6: 0x745D8 */
{
    w_F9DE = 0;
    b_FD12_2 = 0;
    v_C1DC = 0;
    w_F9E0 = 0x0168;
#if SW_GEN >= 0x0110AB
    v_C333 = 0;
    v_C332 &= 0xF7;
    if (v_C332 == 0) {
        b_FDA8_13 = 1;
        if (!b_FD76_13)
            b_FDA6_13 = 1;
    } else {
        b_FDA8_13 = 0;
        if (!b_FD76_13)
            b_FDA6_13 = 0;
    }
#endif
    f_75B9C();
    yl_F8F8 = ~yl_F900;
    b_FD32_13 = 0;
    b_FD32_14 = 0;
    w_F9CE = c_483A6;
    b_FD1C_15 = 1;
    v_C9FF = 1;
    if (b_FD26_0) {
        f_24548(&v_C9FE, c_526A8, c_481A3, c_481E8);
        b_FD8E_1 = b_FD82_6;
        if (v_CA08 & 0x20)
#if SW_GEN >= 0x0110C6
            w_CFEC &= 0xFFFD;
#elif SW_GEN >= 0x0110AB
            w_CFEC &= 0xFFFE;
#else
            w_CFEC &= 0xFFFD;
#endif
    } else
        v_C62E = 0;
    v_CA0B = 1;
    if (b_FD26_0) {
        f_2490E(&v_CA0A, c_526B8, c_481A5, c_481EA);
        b_FD8E_2 = b_FD82_6;
        if (v_CA14 & 0x20)
#if SW_GEN >= 0x0110C6
            w_CFEC &= 0xFFFB;
#elif SW_GEN >= 0x0110AB
            w_CFEC &= 0xFFFD;
#else
            w_CFEC &= 0xFFFB;
#endif
    } else
        v_C62E = 0;
    f_75B7A();
    if (b_FD04_4) {
        w_F994 = c_48335;
        v_C332 &= 0xFE;
        if (v_C332 == 0) {
            b_FDA8_13 = 1;
            if (!b_FD76_13)
                b_FDA6_13 = 1;
        } else {
            b_FDA8_13 = 0;
            if (!b_FD76_13)
                b_FDA6_13 = 0;
        }
        if (b_FD8C_10) {
            v_C9B4 |= 0x20;
            fmon_confirm(&fmon_ee_rec, &c_fdef_ee);
        }
    }
#if SW_GEN >= 0x0110C6
    w_EFC8 = 0;
    w_D33A = 0;
    w_D33C = 0;
#endif
}

extern const uint8 c_52199[];            /* 0110C6: 0x52199 */
extern const uint8 c_48175;              /* 0110C6: 0x48175 */
extern const uint8 c_48293;              /* 0110C6: 0x48293 */
extern bit b_FD04_11, b_FD04_12;

/* Set the snapshot readiness bits of the active fault definitions and clear
 * the bits of disabled diagnoses (counterpart of MS43 fmem_snapshot_mask_init). */
void f_3B878(void) /* 0110C6: 0x3B878 */
{
    uint8 i;

    if (b_FD04_11 || b_FD04_12) {
#if SW_GEN >= 0x0110AB
        for (i = 0; i < FAULT_RECORDS; i++) {
#else
        for (i = 0; i < 0x87; i++) {
#endif
            if (c_52199[i * 16] & 1)
                *(w_D00A + (i >> 4)) |= 1 << (i & 0x0F);
        }
        if (c_48175 == 0) {
#if SW_GEN >= 0x0110C6
            w_D00A[8] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            w_D00A[7] &= 0xBFFF;
#else
            w_D00A[7] &= 0x7FFF;
#endif
        }
        if (c_48293 == 0) {
#if SW_GEN >= 0x0110C6
            w_D00A[5] &= 0x7FFF;
#else
            w_D00A[5] &= 0xBFFF;
#endif
        }
        if (b_FD04_11) {
#if SW_GEN >= 0x0110C6
            w_D00A[5] &= 0xBFFF;
            w_D00A[2] &= 0xFD9F;
            w_D00A[1] &= 0xF77F;
            w_D00A[9] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            w_D00A[5] &= 0xDFFF;
            w_D00A[2] &= 0xFECF;
            w_D00A[1] &= 0xFBBF;
            w_D00A[8] &= 0xDFFF;
#else
            w_D00A[5] &= 0xDFFF;
            w_D00A[2] &= 0xFB9F;
            w_D00A[1] &= 0xFB9F;
            w_D00A[1] &= 0xFBFF;
#endif
        }
        v_C224 = 0;
    }
}

/* Set the second snapshot readiness bits of the active fault definitions and
 * clear the bits of disabled diagnoses. */
void f_3B8FE(void) /* 0110C6: 0x3B8FE */
{
    uint8 i;

    if (b_FD04_11 || b_FD04_12) {
#if SW_GEN >= 0x0110AB
        for (i = 0; i < FAULT_RECORDS; i++) {
#else
        for (i = 0; i < 0x87; i++) {
#endif
            if (c_52199[i * 16] & 1)
                *(w_D01E + (i >> 4)) |= 1 << (i & 0x0F);
        }
        if (c_48293 == 0) {
#if SW_GEN >= 0x0110C6
            w_D01E[5] &= 0x7FFF;
#else
            w_D01E[5] &= 0xBFFF;
#endif
        }
        if (c_48175 == 0) {
#if SW_GEN >= 0x0110C6
            w_D01E[8] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            w_D01E[7] &= 0xBFFF;
#else
            w_D01E[7] &= 0x7FFF;
#endif
        }
        if (b_FD04_11) {
#if SW_GEN >= 0x0110C6
            w_D01E[5] &= 0xBFFF;
            w_D01E[2] &= 0xFD9F;
            w_D01E[1] &= 0xF77F;
            w_D01E[9] &= 0xFFFE;
#elif SW_GEN >= 0x0110AB
            w_D01E[5] &= 0xDFFF;
            w_D01E[2] &= 0xFECF;
            w_D01E[1] &= 0xFBBF;
            w_D01E[8] &= 0xDFFF;
#else
            w_D01E[5] &= 0xDFFF;
            w_D01E[2] &= 0xFB9F;
            w_D01E[1] &= 0xFB9F;
            w_D01E[1] &= 0xFBFF;
#endif
        }
    }
}

#if SW_GEN < 0x0110AB
struct fmem25_ent {
    uint8 b0;
    uint8 b1;
    uint8 pad[10];
};
extern void f_3B878(void); /* 0110C6: 0x3B878 */
extern void f_3B8FE(void); /* 0110C6: 0x3B8FE */
extern bit b25_FD5E_0, b25_FD5E_1, b25_FD5E_2, b25_FD5E_4, b25_FD5E_5, b25_FD5E_6;
extern bit b25_FD38_0, b25_FD38_1, b25_FD40_4, b25_FD40_6, b25_FD1A_9, b25_FD2E_0, b25_FD0A_15;
extern uint16 w25_FD40;
extern uint8 v25_D4FE, v25_D500[], v25_CD08[], v25_CA24, v25_D384[], v25_E0FD;
extern struct fmem25_ent s25_CD2E[], s25_CD38[];

void f_362A4(void) /* 0110C6: f_362A4 */
{
    uint8 *p;
    uint8 i;

    f_3B878();
    f_3B8FE();
    b25_FD5E_4 = 0;
    b25_FD5E_5 = 0;
    b25_FD5E_6 = 0;
    v25_D4FE = 0;
    p = v25_D500;
    for (i = 0; i < 0x3C; i++) {
        *p = 0;
        p++;
    }
    for (i = 0; i < 0x87; i++) {
        s25_CD38[i].b0 = 0;
        s25_CD38[i].b1 = 0;
    }
    for (i = 0; i < 6; i++)
        v25_CD08[i] = 0;
}

void f_2F9F8(void) /* 0110C6: f_2F9F8 */
{
    uint8 flags;
    uint16 i;

    b25_FD38_1 = 0;
    b25_FD38_0 = 0;
    flags = 0;
    for (i = (uint16)v25_CA24 - 1; (sint16)i >= 0; i--) {
        flags |= s25_CD38[v25_D384[i]].b0;
        w25_FD40 = s25_CD2E[v25_D384[i]].b0;
        if (b25_FD40_6) {
            if (!b25_FD40_4)
                b25_FD38_0 = 1;
            else
                b25_FD38_1 = 1;
        }
    }
    if (b25_FD1A_9 && (!b25_FD5E_0 || !b25_FD5E_1)) {
        if (!b25_FD2E_0) {
            if (!b25_FD5E_0) {
                if (b25_FD5E_2)
                    b25_FD0A_15 ^= 1;
                else if ((flags & 8) || (uint8)(v25_E0FD & 8))
                    b25_FD0A_15 = 1;
                else
                    b25_FD0A_15 = 0;
            } else if (b25_FD38_1 || b25_FD38_0 || (uint8)(v25_E0FD & 8)) {
                b25_FD0A_15 = 1;
            } else {
                b25_FD0A_15 = 0;
            }
        } else {
            b25_FD0A_15 = 1;
        }
    } else {
        b25_FD0A_15 = 0;
    }
}
#endif
