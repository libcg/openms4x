/* fault_memory.c - fault monitors and the fault memory: confirmation, healing, environment frames, clearing */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "lookup404d0.h"
#include "obd.h"
#include "protos.h"

/* no-call functions */
struct dtc_def {
    uint8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14;
    uint8 flags;
    uint8 b16, b17, b18, b19, b20, b21;
};

/* 40C1A */
/* clear one fault in both fault-word arrays */
#define CLR_BOTH(n) { FLT_CLR(fault_bits_1, n); FLT_CLR(v_410F6, n); }

struct t22f { uint8 pad[18]; void (*fn)(void); };

struct t22 { uint8 b0; uint8 b1; uint8 pad[8]; uint8 *p10; uint8 *p12; uint8 *p14; uint8 *p16; uint8 pad2[4]; };

struct s22 { uint8 f; uint8 pad[21]; };

inline bit nzw(uint16 x) { return x != 0; }

/* copy n bytes from src to dst, both pointers advanced (the loop shape of the original) */
#define COPY_BYTES(dst, src, n) \
    for (j = 0; j < (n); j++) { \
        *dst = *src; \
        dst++; \
        src++; \
    }

#define RESTORE_FRAME(tab, ofs, flofs) \
    if (((uint8 *)p + (flofs))[k * FMEM_FRAME] & FMEM_FRAME_USED) { \
        dst = (tab) + k * FMEM_FRAME; \
        src = (uint8 *)p + (ofs) + k * FMEM_FRAME; \
        COPY_BYTES(dst, src, FMEM_FRAME) \
    }

#define SAVE_FRAME(tab, fl, ofs) \
    if (!(uint8)((fl)[k * FMEM_FRAME] & FMEM_FRAME_USED)) { \
        d = (tab) + k * FMEM_FRAME; \
        for (j = 0; j < FMEM_FRAME; j++) { \
            *d = 0; \
            d++; \
        } \
    } \
    d = (tab) + k * FMEM_FRAME; \
    q = (uint8 *)p + (ofs) + k * FMEM_FRAME; \
    for (j = 0; j < FMEM_FRAME; j++) { \
        *q = *d; \
        d++; \
        q++; \
    }


extern const struct dtc_def c_6D080[0xA2];
extern const struct s22 c_6D08F[];
extern const struct t22 c_6D6EA;
extern const struct t22f c_6D08E[];
extern const uint16 c_crlc_isapwm_n_dif; /* 430069: 0x700F6 */
extern const uint8 fc_03F7E;
extern const uint8 fc_03F7F;
extern const uint8 c_6CEB0[];
extern const uint8 c_isapwm_dyw_n_dif;            /* 430069: 0x70BAE */
extern const uint8 lc_diag_actchk_vls_down_ready; /* 430069: 0x70E01 */
extern struct fmon v_41552;
extern uint16 i_F9C0[];
extern uint16 v_411C4;
extern uint8 x_u8_E378, v_40588[14], v_40596[14], v_u8_40F50;
extern uint8 v_411E4[];

extern void flagrec_load(uint16 *p);
extern void flagrec_load(uint16 a);
extern uint8 ee_read_block(uint16 a, uint16 b, uint16 c);
extern uint16 abs_s16_to_u16(uint16 a);
extern void fmon_report(uint8 *a, const uint8 *b);

/* Clear the v_40588/v_40596 fault-memory byte buffers. */
void fmem_v40588_buf_clear(void) /* 430069: 0x1535A */
{
    uint8 *p;
    uint8 i;
    p = v_40588;
    for (i = 0; i < 14; i++) {
        *p = 0;
        p++;
    }
    p = v_40596;
    for (i = 0; i < 14; i++) {
        *p = 0;
        p++;
    }
}

/* 1E27E */
/* Zero both banks' diagnostic monitor state fields and x_E1BE. */
void fmem_bank_b_state_clear(void) /* 430069: 0x1E27E */
{
    x_E1BE = 0;
    BANK_B(0).vls_diag_state = 0;
    BANK_B(0).cat_diag_err = 0;
    BANK_B(0).cycnr_cat_diag = 0;
    BANK_B(0).cat_diag_sf = 0;
    BANK_B(0).t_vls_cycnr_afr = 0;
    BANK_B(0).t_vls_cycnr_afl = 0;
    BANK_B(0).t_vls_cyc_afr = 0;
    BANK_B(0).t_vls_cyc_afl = 0;
    BANK_B(0).t_vls_cyc_afl_sum = 0;
    BANK_B(0).t_vls_cyc_afr_sum = 0;
    BANK_B(0).t_vls_cyc_afl_max_sum = 0;
    BANK_B(0).t_vls_cyc_afr_max_sum = 0;
    vls_cycnr_afr_ratio_mv_1 = 0;
    vls_cycnr_afl_ratio_mv_1 = 0;
    BANK_B(0).vls_max_cycnr_afl = 0;
    BANK_B(0).vls_max_cycnr_afr = 0;
    BANK_B(0).sum_cycnr_afr = 0;
    BANK_B(0).sum_cycnr_afl = 0;
    BANK_B(0).pvs_grd_sum = 0;
    cat_diag_1 = 0;
    BANK_B(0).o2_cat_dif_sum = 0;
    BANK_B(0).o2_cat_sum = 0;
    BANK_B(0).sum_cat_diag = 0;
    BANK_B(0).sum_cyc = 0;
    BANK_B(0).o2_cat_mv = 0;
    BANK_B(0).o2_cat_mv_old = 0;
    BANK_B(0).o2_cat_quo = 0;
    BANK_B(0).o2_cat_quo_sum = 0;
    BANK_B(0).maf_int_cat = 0;
    BANK_B(0).vls_cyc_afr_ratio_mv = 0;
    BANK_B(0).vls_cyc_afl_ratio_mv = 0;
    BANK_B(0).vls_cycnr_afr_ratio = 0;
    BANK_B(0).vls_cycnr_afl_ratio = 0;
    BANK_B(0).vls_cycnr_afr_ratio_sum = 0;
    BANK_B(0).vls_cycnr_afl_ratio_sum = 0;
    BANK_B(1).vls_diag_state = 0;
    BANK_B(1).cat_diag_err = 0;
    BANK_B(1).cycnr_cat_diag = 0;
    BANK_B(1).cat_diag_sf = 0;
    BANK_B(1).t_vls_cycnr_afr = 0;
    BANK_B(1).t_vls_cycnr_afl = 0;
    BANK_B(1).t_vls_cyc_afr = 0;
    BANK_B(1).t_vls_cyc_afl = 0;
    BANK_B(1).t_vls_cyc_afl_sum = 0;
    BANK_B(1).t_vls_cyc_afr_sum = 0;
    BANK_B(1).t_vls_cyc_afl_max_sum = 0;
    BANK_B(1).t_vls_cyc_afr_max_sum = 0;
    vls_cycnr_afr_ratio_mv_2 = 0;
    vls_cycnr_afl_ratio_mv_2 = 0;
    BANK_B(1).vls_max_cycnr_afl = 0;
    BANK_B(1).vls_max_cycnr_afr = 0;
    BANK_B(1).sum_cycnr_afr = 0;
    BANK_B(1).sum_cycnr_afl = 0;
    BANK_B(1).pvs_grd_sum = 0;
    cat_diag_2 = 0;
    BANK_B(1).o2_cat_dif_sum = 0;
    BANK_B(1).o2_cat_sum = 0;
    BANK_B(1).sum_cat_diag = 0;
    BANK_B(1).sum_cyc = 0;
    BANK_B(1).o2_cat_mv = 0;
    BANK_B(1).o2_cat_mv_old = 0;
    BANK_B(1).o2_cat_quo = 0;
    BANK_B(1).o2_cat_quo_sum = 0;
    BANK_B(1).maf_int_cat = 0;
    BANK_B(1).vls_cyc_afr_ratio_mv = 0;
    BANK_B(1).vls_cyc_afl_ratio_mv = 0;
    BANK_B(1).vls_cycnr_afr_ratio = 0;
    BANK_B(1).vls_cycnr_afl_ratio = 0;
    BANK_B(1).vls_cycnr_afr_ratio_sum = 0;
    BANK_B(1).vls_cycnr_afl_ratio_sum = 0;
    i_FDA6 = state_ldc_lam;
    b_FDA6_0 = 0;
    b_FDA6_1 = 0;
    state_ldc_lam = (uint8)i_FDA6;
}

void fmon_reset_all(void) /* 430069: 0x1FE9A; name inferred */
{
    uint16 i;
    uint8 *q;
    v_400B5 = 0;
    b_FD18_6 = 0;
    v_4015F = 0;
    v_40160 = 0;
    t_bts_plaus = U8_MAX;
    b_FD26_8 = 0;
    if (b_FDBA_0) {
        tqi_ctl_dif = 0;
        tqi_ctl_dif_mmv = 0;
        b_FD34_11 = 0;
    }
    b_FDAC_10 = 0;
    tps_diag_flags_init();
    tps_dif_diag_reset();
    fmem_active_cnt = 0;
    fmem_stored_cnt = 0;
    for (q = (uint8 *)v_411DA; q < (uint8 *)fmem_active_ids; q++)
        *q = 0;
    for (i = 0; i < FAULT_RECORDS; i++) {
        fmem_active_ids[i] = 0;
        fmem_stored_ids[i] = 0;
        c_6D08E[i].fn();
    }
    v_41972 = eng_run_time_ee;
    for (i = 0; i < FAULT_WORDS; i++)
        i_FDB2[i] = 0;
    sys_ee_fault_flags = 0;
    v_40152 = 0;
    BANK_B(0).m_40D3C = 0;
    BANK_B(0).m_40D3D = 0;
    BANK_B(1).m_40D3C = 0;
    BANK_B(1).m_40D3D = 0;
    fmem_v40dac_state_clear();
    fmem_v4041a_clear();
    dtc_clear_all();
    x_E1E0 = 0;
    x_E1E2 = 0;
    id_mis_1 = 0;
    id_mis_5 = 0;
    id_mis_3 = 0;
    id_mis_6 = 0;
    id_mis_2 = 0;
    id_mis_4 = 0;
    mis_sum_carb_1 = 0;
    mis_sum_carb_5 = 0;
    mis_sum_carb_3 = 0;
    mis_sum_carb_6 = 0;
    mis_sum_carb_2 = 0;
    mis_sum_carb_4 = 0;
    func_mon_run();
    ds2_reply_ack();
}

void fmon_report_ee(uint16 m) /* 430069: 0x2B584; name inferred */
{
    i_u16_FDA0 = v_41552.flags;
    if (c_6D6EA.b1 == 0 || (uint8)(c_6D6EA.b1 & 7))
        v_41552.st |= FMON_ST_TESTED;
    if (!(sys_ee_fault_flags & m)) {
        if (fmon_fault_active) {
            if (sys_ee_fault_flags == 0) {
                fmon_fault_active = 0;
                b_FDA0_7 = 1;
            }
            v_41552.flags = (uint8)i_u16_FDA0;
        }
    } else {
        if (!fmon_entry_latch) {
            fmem_active_ids[fmem_active_cnt] = FMEM_ACTIVE_ID_END;
            fmem_stored_ids[fmem_stored_cnt] = fmem_active_ids[fmem_active_cnt];
            fmem_active_cnt++;
            fmem_stored_cnt++;
            v_41552.env0 = *c_6D6EA.p10;
            v_41552.env1 = *c_6D6EA.p12;
            v_41552.b9 = trt_lo_u8;
            v_41552.b8 = v_40825;
            i_u16_FDA0 = (c_6D6EA.b1 & FDEF_OBD) | 0x28;
        }
        v_41552.env2 |= (uint8)m & sys_ee_fault_flags;
        v_41552.env3 |= (m >> 8) & v_4083D;
        if (!fmon_fault_active) {
            fmon_fault_active = 1;
            v_41552.flags = (uint8)i_u16_FDA0;
            if (v_41552.count < U8_MAX)
                v_41552.count++;
            v_41552.age = FMON_AGE_START;
        }
        fmon_confirm(&v_41552, &c_6D6EA);
    }
}

/* 0x3C490 */
/* Clear bank-B diagnostic status bits and counters on both banks. */
void fmem_bank_b_flags_clear(void) /* 430069: 0x3C490 */
{
    BANK_B(0).state_down_diag &= 0x5F;
    BANK_B(0).vls_cat_cycnr_av = 0;
    BANK_B(0).vls_cat_cycnr = 0;
    BANK_B(0).ctr_vls_cat_diag = 0;
    BANK_B(0).vls_cat_cycnr_quo_sum = 0;
    BANK_B(1).state_down_diag &= 0x5F;
    BANK_B(1).vls_cat_cycnr_av = 0;
    BANK_B(1).vls_cat_cycnr = 0;
    BANK_B(1).ctr_vls_cat_diag = 0;
    BANK_B(1).vls_cat_cycnr_quo_sum = 0;
    v_40FEE = 0xFFFF;
}

/* Reset bank-B diagnostic flags and reload FLT_029/129/127 monitor flags. */
void fmem_bank_b_flags_reload(void) /* 430069: 0x3C4C2 */
{
    fmem_bank_b_flags_clear();
    BANK_B(0).state_down_diag &= 0xE7;
    flagrec_load(FMON_REC(FLT_029));
    flt_o2_dn_bank1 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_129));
    b_FDC2_1 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_127));
    b_FDC0_15 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_131));
    b_FDC2_3 = fmon_fault_active;
    BANK_B(1).state_down_diag &= 0xE7;
    flagrec_load(FMON_REC(FLT_039));
    flt_o2_dn_bank2 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_130));
    b_FDC2_2 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_128));
    b_FDC2_0 = fmon_fault_active;
    flagrec_load(FMON_REC(FLT_132));
    b_FDC2_4 = fmon_fault_active;
}

/* fmem_ee_restore: restore slot k of an environment table from the EEPROM record if the stored frame is in use */
/* fmem_ee_restore: read the fault memory back from its EEPROM record (or start empty, fmem_clear) */
void fmem_ee_restore(void) /* 430069: 0x400D0 */
{
    auto uint8 *dst;
    auto uint8 *src;
    register uint16 *p = ee_record_scratch;
    register uint16 i;
    register uint8 k;
    register uint8 j;

    if (!ee_load_inhibit && ee_read_block(FMEM_EE_ADDR, FMEM_LEN, 1) == 1 && p[FMEM_CHK_W] == crc16_far((const far_uint8 *)ee_record_scratch, FMEM_CHK)) {
        for (i = 0; i < FAULT_WORDS; i++)
            fault_bits_2[i] = p[i];
        v_411C4 = p[FAULT_WORDS];
        for (i = 0; i < fmem_active_cnt; i++) {
            k = fmem_env_slot_find(fmem_active_ids[i]);
            if (c_6D08F[fmem_active_ids[i]].f & FDEF_ENV6) {
                if (k < FMEM_SLOTS6) {
                    RESTORE_FRAME(v_41052, FMEM_ENV_A, FMEM_ENV_A_FL)
                    RESTORE_FRAME(v_41076, FMEM_ENV_B, FMEM_ENV_B_FL)
                    RESTORE_FRAME(v_4109A, FMEM_ENV_C, FMEM_ENV_C_FL)
                }
            } else if (c_6D08F[fmem_active_ids[i]].f & FDEF_ENV4) {
                k -= FMEM_SLOTS6;
                if (k < FMEM_SLOTS4) {
                    RESTORE_FRAME(v_410BE, FMEM_ENV_D, FMEM_ENV_D_FL)
                }
            }
        }
        if (((uint8 *)p)[FMEM_FLAGS] & 0x10) {
            k = 0;
            if (((uint8 *)p)[FMEM_BLOCK_FAULT] == FMEM_NOFAULT)
                k = 1;
            else {
                for (i = 0; i < fmem_active_cnt; i++)
                    if (((uint8 *)p)[FMEM_BLOCK_FAULT] == fmem_active_ids[i])
                        k = 1;
            }
            if (k != 0) {
                dst = v_u8_arr_4102E;
                src = (uint8 *)p + FMEM_BLOCK;
                for (j = 0; (sint16)j < FMEM_BLOCK_LEN; j++) {
                    *dst = *src;
                    dst++;
                    src++;
                }
                b_FD46_6 = nzw(((uint8 *)p)[FMEM_FLAGS] & 0x10);
                b_FD46_8 = nzw(((uint8 *)p)[FMEM_FLAGS] & 0x20);
                b_FD46_9 = nzw(((uint8 *)p)[FMEM_FLAGS] & 0x40);
            }
        }
        for (i = 0; i < 6; i++)
            v_4019A[i] = ((uint8 *)p + FMEM_4019A)[i];
        v_40419 = ((uint8 *)p)[FMEM_40419];
    } else
        fmem_clear();
}

/* fmem_ee_save: zero slot k of an environment table unless its frame is in use, then store it in the record */
/* fmem_ee_save: write the fault memory to its EEPROM record */
void fmem_ee_save(void) /* 430069: 0x40412; name inferred */
{
    auto uint8 *q;
    auto uint16 *p;
    register uint8 *d;
    register uint8 j;
    register uint8 k;
    register uint8 i;

    p = ee_record_scratch;
    for (i = 0; i < FAULT_WORDS; i++)
        p[i] = fault_bits_2[i];
    p[FAULT_WORDS] = v_411C4;
    for (i = 0; i < v_401BE; i++) {
        k = fmem_env_slot_find(fmem_active_ids[i]);
        if (c_6D08F[fmem_active_ids[i]].f & FDEF_ENV6) {
            if (k < FMEM_SLOTS6) {
                SAVE_FRAME(v_41052, v_41056, FMEM_ENV_A)
                SAVE_FRAME(v_41076, v_4107A, FMEM_ENV_B)
                SAVE_FRAME(v_4109A, v_4109E, FMEM_ENV_C)
            }
        } else if (c_6D08F[fmem_active_ids[i]].f & FDEF_ENV4) {
            k -= FMEM_SLOTS6;
            if (k < FMEM_SLOTS4) {
                SAVE_FRAME(v_410BE, v_410C2, FMEM_ENV_D)
            }
        }
    }
    k = 0;
    if (b_FD46_6) {
        if (fmem_env_slot_idx != FMEM_NOFAULT) {
            for (i = 0; i < v_401BE; i++)
                if (fmem_active_ids[i] == fmem_env_slot_idx)
                    k = 1;
        } else
            k = 1;
    }
    if (k != 0) {
        if (b_FD46_6)
            scratch_u32_u8 = 0x10;
        else
            scratch_u32_u8 = 0;
        if (b_FD46_8)
            scratch_u32_u8 |= 0x20;
        if (b_FD46_9)
            scratch_u32_u8 |= 0x40;
    } else {
        d = v_u8_arr_4102E;
        for (i = 0; i < FMEM_BLOCK_CLR; i++) {
            *d = 0;
            d++;
        }
        scratch_u32_u8 = 0;
    }
    d = v_u8_arr_4102E;
    q = (uint8 *)p + FMEM_BLOCK;
    for (j = 0; (sint16)j < FMEM_BLOCK_LEN; j++) {
        *q = *d;
        d++;
        q++;
    }
    ((uint8 *)p)[FMEM_FLAGS] = scratch_u32_u8;
    for (i = 0; i < 6; i++)
        ((uint8 *)p + FMEM_4019A)[i] = v_4019A[i];
    ((uint8 *)p)[FMEM_40419] = v_40419;
    ((uint8 *)p)[FMEM_PAD] = 0;
    p[FMEM_CHK_W] = crc16_far((const far_uint8 *)ee_record_scratch, FMEM_CHK);
    ee_write_block(FMEM_EE_ADDR, FMEM_LEN, 1);
}

/* Initialize active fault readiness masks fault_bits_1 and v_410F6. */
void fmem_readiness_masks_init(void) /* 430069: 0x40C1A */
{
    uint8 i;
    if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
        for (i = 0; i < FAULT_RECORDS; i++) {
            if (c_6D080[i].flags & FAULT_REC_ACTIVE) {
                FLT_SETI(fault_bits_1, i);
                FLT_SETI(v_410F6, i);
            }
        }
        if (cfg_sa_diag_dis) {
            CLR_BOTH(FLT_094) CLR_BOTH(FLT_095) CLR_BOTH(FLT_096)
        } else {
            CLR_BOTH(FLT_138) CLR_BOTH(FLT_139) CLR_BOTH(FLT_140) CLR_BOTH(FLT_141) CLR_BOTH(FLT_142) CLR_BOTH(FLT_143)
            if (!sa_diag_ee_ready && !b_FD1C_8) {
                CLR_BOTH(FLT_094) CLR_BOTH(FLT_095) CLR_BOTH(FLT_096)
            } else if (c_conf_sav_diag == 0)
                CLR_BOTH(FLT_096)
        }
    }
    if (c_conf_dmtl == 0) {
        CLR_BOTH(FLT_155)
#if SW_GEN >= 430066
        CLR_BOTH(FLT_161) CLR_BOTH(FLT_125)
#endif
    }
    if (cfg_cat_1bank_2o2) {
        CLR_BOTH(FLT_095) CLR_BOTH(FLT_038) CLR_BOTH(FLT_041) CLR_BOTH(FLT_040) CLR_BOTH(FLT_023) CLR_BOTH(FLT_027)
    }
}

void fmem_clear(void) /* 430069: 0x40DAC; name inferred */
{
    uint8 i;
    if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
        for (i = 0; i < FAULT_RECORDS; i++) {
            if (c_6D080[i].flags & FAULT_REC_ACTIVE)
                FLT_SETI(fault_bits_2, i);
        }
        if (cfg_sa_diag_dis)
            FLT_CLR_094_096(fault_bits_2);
        else {
            FLT_CLR_138_143(fault_bits_2);
            if (!sa_diag_ee_ready && !b_FD1C_8)
                FLT_CLR_094_096(fault_bits_2);
            else if (c_conf_sav_diag == 0)
                FLT_CLR(fault_bits_2, FLT_096);
        }
        if (c_conf_dmtl == 0) {
            FLT_CLR(fault_bits_2, FLT_155);
#if SW_GEN >= 430066
            FLT_CLR(fault_bits_2, FLT_161);
            FLT_CLR(fault_bits_2, FLT_125);
#endif
        }
        if (cfg_cat_1bank_2o2) {
            FLT_CLR(fault_bits_2, FLT_095);
            FLT_CLR3(fault_bits_2, FLT_038, FLT_040, FLT_041);
            FLT_CLR2(fault_bits_2, FLT_023, FLT_027);
        }
        v_40419 = 0;
    }
}

/* Initialize readiness snapshot mask v_41122 for active faults. */
void fmem_snapshot_mask_init(void) /* 430069: 0x40E7A */
{
    uint8 i;
    if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
        for (i = 0; i < FAULT_RECORDS; i++) {
            if (c_6D080[i].flags & FAULT_REC_ACTIVE)
                FLT_SETI(v_41122, i);
        }
        if (cfg_sa_diag_dis)
            FLT_CLR_094_096(v_41122);
        else {
            FLT_CLR_138_143(v_41122);
            if (!sa_diag_ee_ready && !b_FD1C_8)
                FLT_CLR_094_096(v_41122);
            else if (c_conf_sav_diag == 0)
                FLT_CLR(v_41122, FLT_096);
        }
        if (c_conf_dmtl == 0) {
            FLT_CLR(v_41122, FLT_155);
#if SW_GEN >= 430066
            FLT_CLR(v_41122, FLT_161);
            FLT_CLR(v_41122, FLT_125);
#endif
        }
#if SW_GEN >= 430066
        if (lc_diag_actchk_vls_down_ready != 0)
            FLT_CLR(v_41122, FLT_036);
#endif
        if (cfg_cat_1bank_2o2) {
            FLT_CLR(v_41122, FLT_095);
            FLT_CLR3(v_41122, FLT_038, FLT_040, FLT_041);
            FLT_CLR2(v_41122, FLT_023, FLT_027);
#if SW_GEN >= 430066
            if (lc_diag_actchk_vls_down_ready != 0)
                FLT_CLR(v_41122, FLT_037);
#endif
        }
    }
}

/* Clear monitor status and environmental frame for fault record k. */
void fmem_record_clear(uint8 k) /* 430069: 0x40F64 */
{
    uint8 j;
    *(FMON_ST_COL + k * FMON_SIZE) &= FMON_ST_KEEP;
    if (k == fmem_env_slot_idx)
        n_424EC();
    if (c_6D08F[k].f & FDEF_ENV) {
        j = fmem_env_slot_find(k);
        if (j < FMEM_SLOTS6) {
            n_425D2(v_41052 + j * FMEM_FRAME);
            n_425D2(v_41076 + j * FMEM_FRAME);
            n_425D2(v_4109A + j * FMEM_FRAME);
        } else if ((j -= FMEM_SLOTS6) < FMEM_SLOTS4)
            n_425D2(v_410BE + j * FMEM_FRAME);
    }
}

/* calibration (far) used for the freeze-frame load value */
void fmon_capture_env(uint8 n) /* 430069: 0x41010; name inferred */
{
    uint8 ok;
    if (b_FD46_9)
        return;
    if (n == 0xFF) {
        if ((can_rx_amt_state & 0x10) || !b_FD46_6) {
            v_41050 = can_rx_amt_state;
            if (can_rx_amt_state & 0x10)
                b_FD46_9 = 1;
            else
                b_FD46_9 = 0;
            b_FD46_8 = 0;
            ok = 0xFF;
        } else
            ok = 0;
    } else if ((c_6D080[n].flags & 0x60) || !b_FD46_6) {
        v_41050 = 1;
        if (c_6D080[n].flags & 0x60) {
            b_FD46_9 = 1;
            b_FD46_8 = 0;
        } else {
            b_FD46_9 = 0;
            if (c_6D080[n].flags & 0x08)
                b_FD46_8 = 1;
            else
                b_FD46_8 = 0;
        }
        ok = 0xFF;
    } else if ((c_6D080[n].flags & 0x08) && !b_FD46_8) {
        v_41050 = 1;
        b_FD46_8 = 1;
        ok = 0xFF;
    } else
        ok = 0;
    if (ok) {
#if SW_GEN < 430066   /* 430037 loads the axis first */
        tab_axis_x_u16(ldp_v_tco__tco, v_tco);
#endif
        fmem_snapshot_lam_1 = lam_1;
        fmem_snapshot_lam_2 = lam_2;
        fmem_snapshot_lam_i_b1 = BANK_B(0).lam_i;
        fmem_snapshot_lam_i_b2 = BANK_B(1).lam_i;
        fmem_snapshot_lam_state_1_b1 = BANK_B(0).lam_state_1;
        fmem_snapshot_lam_state_1_b2 = BANK_B(1).lam_state_1;
        fmem_snapshot_ti_ad_fac_1 = ti_ad_fac_1;
        fmem_snapshot_ti_ad_fac_2 = ti_ad_fac_2;
        fmem_snapshot_lam_state_2_b1 = BANK_B(0).lam_state_2;
        fmem_snapshot_lam_state_2_b2 = BANK_B(1).lam_state_2;
        fmem_snapshot_n_engine = n_engine;
#if SW_GEN >= 430066   /* fields for replies 0x0E..0x12: 430069 only */
        fmem_snapshot_maf_flow = maf_flow;
        fmem_snapshot_tps_ch1_adc = tps_ch1_adc;
        fmem_snapshot_iga_cyl_1 = iga_cyl_1;
        fmem_snapshot_sa_pump_relay_cmd = (uint8)sa_pump_relay_cmd;
#endif
        fmem_snapshot_obd_load = FMEM_REPLY4_VALUE;   /* reply 4 value; 430037 keeps the high byte of eng_load */
        fmem_snapshot_vs = vs;
#if SW_GEN >= 430066
        tab_axis_x_u16(ldp_v_tco__tco, v_tco);
#endif
        ff_tco_raw = tab_curve_u8(ip_tco_raw__v_tco);
#if SW_GEN >= 430066   /* 430037 freezes no second curve value */
        tab_axis_x_u8(ldp_v_tia__tia, v_tia);
        ff_tia = tab_curve_u8(ip_tia__v_tia);
        v_4104E = 0;
#endif
        fmem_env_slot_idx = n;
        b_FD46_6 = 1;
    }
}

/* Look up environmental-frame slot index in c_6CEB0 for fault n (0xFF if none). */
uint8 fmem_env_slot_find(uint8 n) /* 430069: 0x411CA */
{
    uint8 i;
    if (c_6D080[n].flags & 0x60) {
        i = 0;
        while (c_6CEB0[i] != n && i != 0xFF)
            i++;
    } else
        i = 0xFF;
    return i;
}

void fmem_v4041a_clear(void) /* 430069: 0x41E28 */ { v_4041A = 0; v_4041B = 0; }

/* fmem_idle_adapt_diag (037 0x45866): fault FLT_126 plausibility under a long release chain (flag_igk_on, n_425EC(), opst_idle,
 * vs == 0, tco inside the c_tco_ad_min_is..c_tco_ad_max_is window, maf_high_byte < c_maf_max_is_diag, cppwm < c_cppwm_max_is_diag, none of
 * the inhibit bits, vanos_bank_a_state != 3; 430069 also needs v_401B3 == 0, 430037 the bit b37_FD32_6): v_4041B counts the
 * calls, v_4041A those with n_engine outside n_sp_is -c_n_dif_min_diag..+c_n_dif_max_diag; after c_sum_n_dif_max calls error type 8 when
 * v_4041A exceeds c_sum_n_dif_max_diag, the report into b_FDC0_14, and both counters restart. */
extern uint8 x_E33B;
extern const uint8 c_maf_max_is_diag; /* 430069: 0x70BCF */
extern const uint8 c_n_dif_max_diag; /* 430069: 0x70BE5 */
extern const uint8 c_n_dif_min_diag; /* 430069: 0x70BE6 */
extern const uint8 c_sum_n_dif_max; /* 430069: 0x70C65 */
extern const uint8 c_sum_n_dif_max_diag; /* 430069: 0x70C66 */
extern const uint8 c_6DB62[];
extern const uint16 c_cppwm_max_is_diag; /* 430069: 0x700E0 */
sint16 n_425EC(void);
extern bit b_FDC0_14;
#if SW_GEN < 430055
extern bit b37_FD32_6;
#elif SW_VARIANT_70
extern bit b70_FD36_14;
#elif SW_GEN < 430056
extern bit b55_FD34_5;
#elif SW_GEN < 430066
extern bit b56_FD34_9;
#endif
/* Run idle-adaptation diagnostic check and report to fault monitor. */
void fmem_idle_adapt_diag(void) /* 430069: 0x41E32 */
{
    if (flag_igk_on && n_425EC() != 0 && opst_idle
#if SW_GEN >= 430064
        && v_401B3 == 0
#elif SW_VARIANT_70
        && b70_FD36_14
#elif SW_GEN >= 430056
        && lv_cycnr_is_v56
#elif SW_GEN >= 430055
        && b55_FD34_5
#else
        && b37_FD32_6
#endif
        && !lv_ast && vs == 0 && tco > c_tco_ad_min_is && tco < c_tco_ad_max_is && maf_high_byte < c_maf_max_is_diag
        && cppwm < c_cppwm_max_is_diag && !flt_tps_plaus && !lv_dyn_lim_2_act && !flt_vanos_any && !flt_cp_valve_stage && !flt_vs_sensor && !flt_cp_purge_flow
        && vanos_bank_a_state != 3) {
        if (c_n_dif_max_diag + n_sp_is < n_engine || n_sp_is - c_n_dif_min_diag > n_engine)
            v_4041A++;
        v_4041B++;
        if (v_4041B > c_sum_n_dif_max) {
            if (v_4041A > c_sum_n_dif_max_diag)
                fmon_fault_type = 8;
            fmon_report(FMON_REC(FLT_126), c_6DB62);
            b_FDC0_14 = fmon_fault_active;
            if (FMON(FLT_126).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_126);
            v_4041A = 0;
            v_4041B = 0;
        }
    }
}

/* Return whether fault a's environmental-frame slot has status bit 4 set. */
bit fmem_env_slot_bit4_get(uint8 a) /* 430069: 0x423B8 */
{
    uint8 i;
    return (i = fmem_env_slot_find(a)) < 6 && (uint8)(v_41056[i * 6] & 0x10);
}

/* v_41138's high byte is read through a byte pointer, so its address is taken */
sint16 n_425EC(void)
{
    v_41138 = lerp_u16(v_41138, idle_tq_reserve, c_crlc_isapwm_n_dif);
    if (c_isapwm_dyw_n_dif > abs_s16_to_u16(HI_BYTE(v_41138) - HI_BYTE(idle_tq_reserve)))
        return -1;
    v_41138 = idle_tq_reserve;
    return 0;
}

/* fmem_immo_codeword_diag: immobilizer code word check from the ROM table at fc_00250 and the far bytes fc_03F7E/F */
#if SW_GEN >= 430055   /* no counterpart in 430037 */
/* Validate immobilizer code word in fc_00250 / fc_03F7E-F and report fault. */
void fmem_immo_codeword_diag(void) /* 430069: 0x53F84 */
{
    huge_uint16 *p;
    uint16 w;
    p = fc_00250 + 12;
    if (*p == p[1] || *p == p[2])
        w = *p;
    else if (p[1] == p[2])
        w = p[1];
    else
        w = 0xEAAE;
    switch (w) {
    case 0xA5A5:
        state_lrn_amp_pred = 0x55;
        immo_codeword_diag = 0x55;
        break;
    case 0x5A5A:
        state_lrn_amp_pred = 0xAA;
        immo_codeword_diag = 0xAA;
        break;
    default:
        state_lrn_amp_pred = 0;
        immo_codeword_diag = 0;
        break;
    }
    if (immo_codeword_diag == 0x55 || immo_codeword_diag == 0xAA)
        b_FD08_11 = 1;
    else {
        b_FD08_11 = 0;
        w = fc_03F7E;
        w |= fc_03F7F << 8;
        switch (w) {
        case 0xA5A5:
            state_lrn_amp_pred = 0x55;
            immo_codeword_diag = 0x11;
            break;
        case 0x5A5A:
            state_lrn_amp_pred = 0xAA;
            immo_codeword_diag = 0x11;
            break;
        case 0xEAAE:
            state_lrn_amp_pred = 0;
            immo_codeword_diag = 0;
            v_4001E = (uint16)(i_FBD2 << 2) >> 2;
            fmon_fault_type = 2;
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_134), c_6DC12);
                b_FDC2_6 = fmon_fault_active;
                if (FMON(FLT_134).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_134);
            } else
                fmon_fault_type = 0;
            break;
        case 0xFFFF:
            state_lrn_amp_pred = 0x55;
            immo_codeword_diag = 0x11;
            break;
        default:
            state_lrn_amp_pred = 0;
            immo_codeword_diag = 0;
            v_4001E = (uint16)(i_FBD2 << 2) >> 2;
            fmon_fault_type = 1;
            if (flag_igk_on) {
                fmon_report(FMON_REC(FLT_134), c_6DC12);
                b_FDC2_6 = fmon_fault_active;
                if (FMON(FLT_134).st & FMON_ST_TESTED)
                    FLT_CLR(fault_bits_1, FLT_134);
            } else
                fmon_fault_type = 0;
            break;
        }
    }
}

/* fmem_immo_codeword_program: write the immobilizer code word that fmem_immo_codeword_diag checks. Unless b_FD08_11 (a valid word was found) is set, it
   writes 0x5A5A (immo_codeword_diag == 0xAA) or 0xA5A5 (immo_codeword_diag == 0x55) to the three copies at fc_00250 + 12, with the
   flash keys in flash_unlock_key0..flash_unlock_key3 held for the writes. flash_rom_call_4arg (util.c) is defined with four words: the 24-bit
   address low and high, the source pointer and the count, which is the same register layout as this prototype. */
/* Program immobilizer code word marker into flash table fc_00250. */
void fmem_immo_codeword_program(void) /* 430069: 0x54146 */
{
    huge_uint16 *p;
    uint16 w;
    if (!b_FD08_11) {
        p = fc_00250 + 12;
        if (immo_codeword_diag != 0x55) {
            if (immo_codeword_diag == 0xAA) {
                w = 0x5A5A;
                flash_unlock_key0 = 0x65;
                flash_unlock_key1 = 0xAC;
                flash_unlock_key2 = 0xCA;
                flash_unlock_key3 = 0x35;
                flash_rom_call_4arg(p, &w, 2);
                flash_rom_call_4arg(p + 1, &w, 2);
                flash_rom_call_4arg(p + 2, &w, 2);
                flash_unlock_key0 = 0;
                flash_unlock_key1 = 0;
                flash_unlock_key2 = 0;
                flash_unlock_key3 = 0;
            }
        } else {
            w = 0xA5A5;
            flash_unlock_key0 = 0x65;
            flash_unlock_key1 = 0xAC;
            flash_unlock_key2 = 0xCA;
            flash_unlock_key3 = 0x35;
            flash_rom_call_4arg(p, &w, 2);
            flash_rom_call_4arg(p + 1, &w, 2);
            flash_rom_call_4arg(p + 2, &w, 2);
            flash_unlock_key0 = 0;
            flash_unlock_key1 = 0;
            flash_unlock_key2 = 0;
            flash_unlock_key3 = 0;
        }
    }
}
#endif

/* Clear v_40DAC/v_40F1A/x_E42E fault-monitor scratch variables. */
void fmem_v40dac_state_clear(void) /* 430069: 0x5AD4E */
{
    v_40DAC = 0;
    v_40F1A = 0;
    x_E42E = 0;
    v_u8_40F50 = 0;
    v_40F51 = 0;
    v_40F52 = 0;
    v_40F53 = 0;
    b_FDA8_8 = 0;
}

extern const uint8 c_sum_dc_ready; /* 430069: 0x70C5C */

/* fmem_readiness_snapshot_update (037 f37_44C82): snapshot fault-word array fault_bits_2 -> v_41122 once v_40419 >= c_sum_dc_ready,
   then handle pending diagnostic/readiness requests in can_rx_amt_state (bits 0x20 / 0x40) or reset
   readiness state via n_424EC when b_FDBA_12 (or b_FDBC_1 in 069) is set. */
void fmem_readiness_snapshot_update(void) /* 430069: 0x4120A */
{
    uint8 i;
    if (v_40419 >= c_sum_dc_ready) {
        for (i = 0; i < FAULT_WORDS; i++)
            v_41122[i] = fault_bits_2[i];
    }
#if SW_GEN >= 430055
    if (!b_FDBA_12 && !b_FDBC_1) {
#else
    if (!b_FDBA_12) {
#endif
        if (can_rx_amt_state & 0x20) {
            if ((can_rx_amt_state & 7) == 2)
                fmon_capture_env(0xFF);
            else if ((can_rx_amt_state & 7) == (v_41050 & 2))
                n_424EC();
            can_rx_amt_state &= 0xDF;
        } else if (can_rx_amt_state & 0x40) {
            if ((can_rx_amt_state & 7) == (v_41050 & 2))
                n_424EC();
            can_rx_amt_state &= 0xBF;
        }
    } else {
        if (v_41050 & 2)
            n_424EC();
    }
}
