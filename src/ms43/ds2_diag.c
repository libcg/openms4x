/* ds2_diag.c - DS2 diagnostic protocol: request dispatch, read/write services, actuator control, memory access */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "e4bc.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"
#include "sess.h"


/* request words arrive high byte first; assembled in x_u16_E378 */
#define GET_WORD(dst, hi, lo) \
    HI_BYTE(scratch_u32_u16) = hi; \
    LO_BYTE(scratch_u32_u16) = lo; \
    dst = scratch_u32_u16

/* jobs 3..9 need c_write_ad_ena clear, flag_igk_on and opst_stop */
#define DIAGWR_ALLOWED  (c_write_ad_ena == 0 && flag_igk_on && opst_stop)

#define TAB_LEN         0x40    /* bytes in one table write (the whole i_u8_arr_F6D1 request) */

#define TAB_VAL_MAX     0x80    /* written values are limited to this */

/* jobs 4..9: copy the request into one 64-byte table, each value limited to TAB_VAL_MAX */
#define WRITE_TABLE(dst) \
    if (DIAGWR_ALLOWED) { \
        for (n = 0; n < TAB_LEN; n++) { \
            if ((v = i_u8_arr_F6D1[n]) <= TAB_VAL_MAX) { \
                dst[n] = v; \
            } else { \
                dst[n] = TAB_VAL_MAX; \
            } \
        } \
        ds2_reply_ack(); \
    } else { \
        ds2_reply_rejected(); \
    }

/* The fourth analogue channel is enabled by cfg_o2_dn_present in 430069 and by b_FD1C_4 in 430037 */
#define ADC4_CHANNEL_ON  VSEL(cfg_o2_dn_present, b_FD1C_4)

/* no control request is running: the request-active bit words FD8C..FD90 are all clear */
#define NO_CTL_ACTIVE   (i_FD8C == 0 && i_FD8E == 0 && i_FD90 == 0)

inline bit nzb(uint8 x) { return x != 0; }

struct t22 { uint8 b0; uint8 b1; uint8 pad[8]; uint8 *p10; uint8 *p12; uint8 *p14; uint8 *p16; uint8 pad2[4]; };

/* start sequence of DS2 job ds2_cmd_read_e2d0_status (both key orders end here) */
#define START_SEQ \
    DS2_REPLY.data[0] = 0; \
    b_FD34_1 = 1; \
    v_401E0 = 1; \
    v_401E1 = 2; \
    x_E2CE = 0; \
    immo_cc_rx_disable(); \
    x_E402 = c_tout_imob; \
    b_FD34_0 = 1; \
    FMON(FLT_083).deb = 1; \
    FLT_REPORT4(FLT_083, c_6D7B0, c_abc_inc_imob, c_abc_max_imob, b_FDBC_3) \
    FMON(FLT_084).deb = 1; \
    FLT_REPORT4C(FLT_084, c_6D7C6, c_abc_inc_tout_imob, c_abc_max_tout_imob, flt_immo_timeout) \
    immo_cc_rx_arm(); \
    if (!b_FD28_11) \
    { \
        b_FD28_11 = 1; \
        b_FD28_12 = 1; \
    }

struct s22 { uint8 f; uint8 pad[21]; };

/* acknowledged: leave the start-up phase (b_FD6E_2) for SESS_ACTIVE (b_FD6E_5) */
#define GO_ACTIVE() \
    { \
        b_FD6E_5 = 1; \
        b_FD6E_2 = 0; \
        if (b_FD6E_6) \
            ds2_node_retry_step(); \
        v_4287E = SESS_ACTIVE; \
    }

extern const struct s22 c_6D08F[];
extern const struct t22 c_6D08E[];
extern const uint16 c_6C494[56];
extern const uint16 c_acr_diag_mtc_max; /* 430069: 0x700C0 */
extern const uint16 c_acr_diag_mtc_min; /* 430069: 0x700C2 */
extern const uint16 c_crk_dif_max_er;   /* 430069: 0x700E4 */
extern const uint16 c_n_ti_ad_add_max;  /* 430069: 0x707C0 */
extern const uint16 c_t_ena_dr_dmtl_max;
extern const uint16 c_ti_ad_add_max; /* 430069: 0x7094A */
extern const uint16 c_ti_ad_add_min; /* 430069: 0x7094C */
extern const uint16 c_tps_sp_max;    /* 430069: 0x7099A */
extern const uint8 c_6D60E[], c_6D7B0[], c_6D7C6[], c_6E596, c_6E597, c_6E598, c_6E599, c_6E59A, c_6FE80[7], c_6FEAA;
extern const uint8 c_6FEAB, c_6FEAC, c_6FEAD, c_6FEAE, c_6FEAF, c_6FEB0, c_6FEB1, c_6FEB2, c_6FEB3, fc_70010[];
extern const uint8 t_cam_sp_as_ex;               /* 430069: 0x70092 */
extern const uint8 c_abc_inc_imob;               /* 430069: 0x70A48 */
extern const uint8 c_abc_inc_tout_imob;          /* 430069: 0x70A6E */
extern const uint8 c_abc_max_imob;               /* 430069: 0x70A8F */
extern const uint8 c_abc_max_tout_imob;          /* 430069: 0x70AB9 */
extern const uint8 c_acr_diag_can_icl_max;       /* 430069: 0x70ACC */
extern const uint8 c_acr_diag_cppwm_max;         /* 430069: 0x70ACD */
extern const uint8 c_acr_diag_cppwm_min;         /* 430069: 0x70ACE */
extern const uint8 c_acr_diag_ecfpwm_max;        /* 430069: 0x70ACF */
extern const uint8 c_acr_diag_ecfpwm_min;        /* 430069: 0x70AD0 */
extern const uint8 c_acr_diag_ectpwm_max;        /* 430069: 0x70AD1 */
extern const uint8 c_acr_diag_ectpwm_min;        /* 430069: 0x70AD2 */
extern const uint8 c_acr_diag_isapwm_max;        /* 430069: 0x70AD3 */
extern const uint8 c_acr_diag_isapwm_min;        /* 430069: 0x70AD4 */
extern const uint8 c_acr_diag_iv_max;            /* 430069: 0x70AD5 */
extern const uint8 c_acr_diag_iv_min;            /* 430069: 0x70AD6 */
extern const uint8 c_acr_diag_iv_t_per_max;      /* 430069: 0x70AD7 */
extern const uint8 c_acr_diag_iv_t_per_min;      /* 430069: 0x70AD8 */
extern const uint8 c_acr_diag_ivvt_ducy_ex_max;  /* 430069: 0x70AD9 */
extern const uint8 c_acr_diag_ivvt_ducy_ex_min;  /* 430069: 0x70ADA */
extern const uint8 c_acr_diag_ivvt_ducy_in_max;  /* 430069: 0x70ADB */
extern const uint8 c_acr_diag_ivvt_ducy_in_min;  /* 430069: 0x70ADC */
extern const uint8 c_acr_diag_ivvt_pos_ex_max;   /* 430069: 0x70ADF */
extern const uint8 c_acr_diag_ivvt_pos_ex_min;   /* 430069: 0x70AE0 */
extern const uint8 c_acr_diag_ivvt_pos_in_max;   /* 430069: 0x70AE1 */
extern const uint8 c_acr_diag_ivvt_pos_in_min;   /* 430069: 0x70AE2 */
extern const uint8 c_acr_diag_ivvt_t_ex_max;     /* 430069: 0x70AE3 */
extern const uint8 c_acr_diag_ivvt_t_ex_min;     /* 430069: 0x70AE4 */
extern const uint8 c_acr_diag_ivvt_t_in_max;     /* 430069: 0x70AE5 */
extern const uint8 c_acr_diag_ivvt_t_in_min;     /* 430069: 0x70AE6 */
extern const uint8 c_acr_diag_ivvt_tgt_ex_max;   /* 430069: 0x70AE7 */
extern const uint8 c_acr_diag_ivvt_tgt_ex_min;   /* 430069: 0x70AE8 */
extern const uint8 c_acr_diag_ivvt_tgt_in_max;   /* 430069: 0x70AE9 */
extern const uint8 c_acr_diag_ivvt_tgt_in_min;   /* 430069: 0x70AEA */
extern const uint8 c_acr_diag_ivvt_tgt_t_ex_max; /* 430069: 0x70AEB */
extern const uint8 c_acr_diag_ivvt_tgt_t_ex_min; /* 430069: 0x70AEC */
extern const uint8 c_acr_diag_ivvt_tgt_t_in_max; /* 430069: 0x70AED */
extern const uint8 c_acr_diag_ivvt_tgt_t_in_min; /* 430069: 0x70AEE */
extern const uint8 c_acr_diag_lshpwm_max;        /* 430069: 0x70AF1 */
extern const uint8 c_acr_diag_lshpwm_min;        /* 430069: 0x70AF2 */
extern const uint8 c_acr_diag_set_is_max;        /* 430069: 0x70AF4 */
extern const uint8 c_acr_diag_set_is_min;        /* 430069: 0x70AF5 */
extern const uint8 c_cam_ini_ex;                 /* 430069: 0x70B08 */
extern const uint8 c_cam_ini_in;                 /* 430069: 0x70B09 */
extern const uint8 c_conf_dmtl;                  /* 430069: 0x70B1C */
extern const uint8 c_n_sp_add_max_sif;           /* 430069: 0x70C20 */
extern const uint8 c_n_sp_add_min_sif;           /* 430069: 0x70C21 */
extern const uint8 c_tco_cat_var;                /* 430069: 0x70CDA */
extern const uint8 c_tco_min_n_sp_add_sif;       /* 430069: 0x70D05 */
extern const uint8 c_tout_imob;                  /* 430069: 0x70D61 */
extern const uint8 c_write_ad_ena;               /* 430069: 0x70DEF */
extern const uint8 fc_EFFCC[];
extern bit e_F164_6, P8_FFD4_2;
extern huge_uint8 * i_huge_uint8_ptr_F906;
extern struct fd9c i_FD9C;
extern uint16 x_E092;
extern uint16 x_E094;
extern uint16 x_E0A2;
extern uint16 n_engine; /* 430069: 0xE0E4 */
extern uint16 x_E172;
extern uint16 x_E174;
extern uint16 x_E176;
extern uint16 x_E178;
extern uint16 x_E1D4;
extern uint16 x_u16_arr_E20E[];
extern uint16 fac_ron_ad; /* 430069: 0xE304 */
extern uint16 x_u16_E378, x_E53E, iw_F906, i_u16_FD9C, CCM4_FF22, v_404E6, v_404E8, v_404EA, v_404EC, v_404EE;
extern uint16 v_406B2, v_406B4, v_4075A, v_40766, v_40882, v_4088C, v_40894, v_40C0A, v_40C0C, v_40C6A;
extern uint16 ti_ad_add_1; /* 430069: 0x40C7C */
extern uint16 ti_ad_fac_1; /* 430069: 0x40C82 */
extern uint16 v_40CBE;
extern uint16 ti_bank_1; /* 430069: 0x40DAA */
extern uint16 v_40DD8;
extern uint16 ti_ad_add_2; /* 430069: 0x40DEA */
extern uint16 ti_ad_fac_2; /* 430069: 0x40DF0 */
extern uint16 v_40E2C;
extern uint16 v_40F58;
extern uint16 v_40F5A;
extern uint16 v_40F5C;
extern uint16 v_40F5E, v_40F60, v_40F62, v_40F64;
extern uint32 scratch_u32; /* 430069: 0xE378; name inferred */
extern uint32 i_F906;
extern uint8 x_u8_E092, x_u8_E094, x_u8_E0A2, x_u8_E0E4, x_u8_E0FE, x_u8_E110, x_u8_E11A, x_u8_E13A, x_u8_E14C;
extern uint8 x_u8_E15E, x_u8_E172, x_u8_E174, x_u8_E176, x_u8_E178, x_E2B8, x_u8_E2FA, x_u8_E300, x_u8_E304;
extern uint8 x_u8_E32E, x_u8_E330, x_u8_arr_E600[], i_u8_arr_F6D1[64], ia_F6D5[], i_u8_F700, ib_F906, ib_F907;
extern uint8 ib_F908;
extern uint8 ib_F909;
extern uint8 iga_cyl_1;           /* 430069: 0xFBAB */
extern uint8 knk_ad_idx_1[0x180]; /* 430069: 0x40221 */
extern uint8 v_40261[];
extern uint8 v_402A1[];
extern uint8 v_402E1[];
extern uint8 v_40321[];
extern uint8 v_40361[];
extern uint8 tia; /* 430069: 0x40432 */
extern uint8 v_u8_404C8, v_u8_404E6, v_u8_404E8, v_u8_404EA, v_u8_404EC, v_u8_404EE, v_u8_40508, v_u8_40530;
extern uint8 v_u8_406A0, v_u8_406A2, v_u8_406B2, v_u8_406B4, v_u8_40766, v_u8_40862, v_u8_40882, v_u8_40888;
extern uint8 v_u8_4088C, v_u8_40894, v_40A85[6], v_40BF3[6], v_u8_40C0A, vb_40C0A, v_u8_40C0C, vb_40C0C, v_u8_40C6A;
extern uint8 v_u8_40C72, v_u8_40C7C, v_u8_40C82, v_u8_40DAA, v_u8_40DC8, v_u8_40DCA, v_u8_40DD8, v_u8_40DE0;
extern uint8 v_u8_40DEA, v_u8_40DF0, v_u8_40F36, v_u8_40F38, v_u8_40F58, v_u8_40F5A, v_u8_40F5C, v_u8_40F5E;
extern uint8 v_u8_40F60, v_u8_40F62, v_u8_40F64, v_40F66, v_40F7E, v_40FA6, v_40FBE, v_41052[], v_41056[], v_41076[];
extern uint8 v_4107A[], v_4109A[], v_4109E[], v_410BE[], v_410C2[], v_u8_410DA, v_u8_411C4, v_411E4[], v_u8_41AF4;
extern uint8 v_u8_41AF6, v_u8_41AF8, v_u8_41AFA, v_4200B, v_u8_arr_4200B[], v_u8_4288A;
extern volatile uint16 DPP0_FE00, v_40830;

/* Calls through far code pointers kept in flash. */
extern void (*fc_00234)(void);
extern void (*fc_00228)(void);
extern void (*fc_00218)(void);
extern void (*fc_00230)(void);
extern void (*fc_00200)(void);
extern void (*fc_0021C)(void);
extern sint16 mulfrac_s16(uint16 a, uint16 b);
extern void fmon_report(uint8 *a, const uint8 *b);
extern void (*fc_00224)(void);
extern void ds2_can_cmd22_dispatch(uint8 a);

#if SW_VERSION == 430037
extern uint16 x37_E51A, v37_40560, v37_40538;   /* The fourth input of 430037 */
#endif

bit ds2_flag_fd2c9_get(void) /* 430069: 0x1409E */
{
    sint16 t;
    t = !opst_idle ? 0 : -1;
    return t != 0;
}

void ds2_bank0_flt028_031_clr(void) /* 430069: 0x1E232 */
{
    if (b_FD1A_5) {
        BANK_B(0).m_40C94 |= 0x0608;
        x_E1BE &= 0xFFF7;
        FLT_CLR3(v_4110C, FLT_028, FLT_030, FLT_031);
    } else if (cfg_cat_2bank_2o2) {
        BANK_B(0).m_40C94 |= 0x0608;
        BANK_B(1).m_40C94 |= 0x0008 | 0x0600;      /* same value, different spelling: not shared */
        x_E1BE &= 0xFFF7;
        FLT_CLR3(v_4110C, FLT_028, FLT_030, FLT_031);
        FLT_CLR3(v_4110C, FLT_038, FLT_040, FLT_041);
    }
}

void ds2_diag_state_reset(void) /* 430069: 0x1F5B4 */
{
    v_40139 = 0;
    v_4013B = 0;
    v_40744 = 0;
    i_FD96 &= 0xC440;
    if (ds2_act_purge_state != 1) {
        b_FD96_7 = 1;
        return;
    }
    b_FD96_8 = 1;
    b_FD96_13 = 1;
}

void ds2_reply_rejected(void) /* 430069: 0x1FF96 */ { DS2_REPLY.len = DS2_LEN(0); DS2_REPLY.status = DS2_REJECTED; }

void ds2_reply_param_err(void) /* 430069: 0x1FFA6 */ { DS2_REPLY.len = DS2_LEN(0); DS2_REPLY.status = DS2_PARAM_ERR; }

void ds2_reply_nak(void) /* 430069: 0x1FFB6 */ { DS2_REPLY.len = DS2_LEN(0); DS2_REPLY.status = DS2_NAK; }

void ds2_reply_ack(void) /* 430069: 0x1FFC2 */ { DS2_REPLY.len = DS2_LEN(0); DS2_REPLY.status = DS2_ACK; }

void ds2_reply_busy(void) /* 430069: 0x1FFD2 */ { DS2_REPLY.len = DS2_LEN(0); DS2_REPLY.status = DS2_BUSY; }

void ds2_reply_ack_set_e42c(void) /* 430069: 0x1FFE2 */ { x_E42C = 0x1E; ds2_reply_ack(); }

void v40133_mask_clr(uint8 m) /* 430069: 0x20040 */
{
    v_40133 &= ~m;
}

void ds2_ident_reply(void) /* 430069: 0x249A8; name inferred */
{
    uint8 i;
    fc_00218();
    for (i = 0; i < 7; i++)
        DS2_REPLY.data[i] = c_6FE80[i];
    DS2_REPLY.data[7] = c_6FEAA;
    DS2_REPLY.data[8] = c_6FEAB;
    DS2_REPLY.data[11] = c_6FEAC;
    DS2_REPLY.data[12] = c_6FEAD;
    DS2_REPLY.data[13] = c_6FEAE;
    DS2_REPLY.data[14] = c_6FEAF;
    DS2_REPLY.data[29] = c_6FEB0;
    DS2_REPLY.data[30] = c_6FEB1;
    DS2_REPLY.data[31] = c_6FEB2;
    DS2_REPLY.data[32] = c_6FEB3;
}

void ds2_prog_request(void) /* 430069: 0x24A22; name inferred */
{
    switch (ds2_rx_cmd) {
    case 0:
        DS2_REPLY.len = DS2_LEN(47);
        DS2_REPLY.status = DS2_ACK;
        fc_00230();
        ds2_put_addr24(0x000EFFB0, 0);
        ds2_put_addr24(0x000EFE80, 6);
        ds2_put_addr24(0x000EFEAA, 12);
        ds2_put_addr24(0x000EFFC0, 18);
        ds2_put_addr24(0x000EFEB0, 30);
        ds2_put_addr24(0x000EFEB2, 33);
        ds2_put_addr24(0x000EFEB0, 39);
        ds2_put_addr24(0x000EFEB0, 42);
        break;
    case 0xF0:
        if (i_F6B1 == 0x20) {
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.status = DS2_ACK;
            ds2_put_addr24(0x000EFFB0, 0);
            ds2_put_addr24(0x0007004C, 3);
        } else
            ds2_reply_rejected();
        break;
    case 0xFC:
        if (i_F6B1 == 0x20 && (ecu_sys_state == 0 || ecu_sys_state == 5)) {
            ds2_i_f8f8_state_step();
            if (i_F8F8 == 2 || i_F8F8 == 3) {
                b_FD00_3 = 1;
                b_FD00_0 = 0;
                i_F904 = 1;
                periph_reinit();
                fc_00200();
            } else {
                b_FD00_3 = 0;
                b_FD00_0 = 1;
                i_F904 = 5;
            }
        } else
            ds2_reply_rejected();
        break;
    default:
        ds2_reply_param_err();
    }
}

void ds2_boot_entry_check(void) /* 430069: 0x24B6C */
{
    if (i_F6B0 == 4) {
        if (b_FD00_1 && i_F902 >= 0x19) {
            fc_00228();
            if (i_F6B1 == 1)
                ds2_flash_timer_start();
        } else {
            b_FD00_3 = 0;
            b_FD00_0 = 1;
            i_F904 = 5;
        }
    } else
        ds2_reply_busy();
}

void ds2_put_rom_cal_addrs(void) /* 430069: 0x24BB2 */
{
    fc_0021C();
    ds2_put_addr24((uint32)fc_EFFCC, 0x0039);
    ds2_put_addr24((uint32)fc_70010, 0x002D);
}

void ds2_put_addr24(uint32 p, uint16 n) /* 430069: 0x24BE4 */
{
    scratch_u32 = p;
    DS2_REPLY.data[(uint8)n] = BYTE(scratch_u32, 2);
    DS2_REPLY.data[(uint8)n + 1] = BYTE(scratch_u32, 1);
    DS2_REPLY.data[(uint8)n + 2] = BYTE(scratch_u32, 0);
}

void ds2_cmd_store_v40172_3b(void) /* 430069: 0x24D02 */
{
    v_40172 = ds2_rx_cmd;
    v_40173 = ds2_rx_arg1;
    v_40174 = ds2_rx_arg2;
    ds2_reply_ack();
}

#pragma c166cc swtab 6C5F4
void ds2_read_adaptations(void) /* 430069: 0x24D20; name inferred */
{
    uint8 n;
    switch (ds2_rx_cmd) {
    case 1:
        if (!flag_eol_mode_active) {
            DS2_REPLY.len = DS2_LEN(1);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = HI_BYTE(v_40C36);
        } else {
            ds2_reply_param_err();
        }
        break;
    case 2:
        DS2_REPLY.len = DS2_LEN(1);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = n_dif_spi;
        break;
    case 3:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(87);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = HI_BYTE(v_40882);
            DS2_REPLY.data[1] = LO_BYTE(v_40882);
            DS2_REPLY.data[2] = HI_BYTE(v_4088C);
            DS2_REPLY.data[3] = LO_BYTE(v_4088C);
            DS2_REPLY.data[4] = HI_BYTE(v_40894);
            DS2_REPLY.data[5] = LO_BYTE(v_40894);
            DS2_REPLY.data[6] = HI_BYTE(VSEL(ti_ad_add_1, v_40C7E));
            DS2_REPLY.data[7] = LO_BYTE(VSEL(ti_ad_add_1, v_40C7E));
            DS2_REPLY.data[8] = HI_BYTE(VSEL(ti_ad_add_2, v_40DEC));
            DS2_REPLY.data[9] = LO_BYTE(VSEL(ti_ad_add_2, v_40DEC));
            DS2_REPLY.data[10] = HI_BYTE(ti_ad_fac_1);
            DS2_REPLY.data[11] = LO_BYTE(ti_ad_fac_1);
            DS2_REPLY.data[12] = HI_BYTE(ti_ad_fac_2);
            DS2_REPLY.data[13] = LO_BYTE(ti_ad_fac_2);
            DS2_REPLY.data[14] = HI_BYTE(v_40CBE);
            DS2_REPLY.data[15] = LO_BYTE(v_40CBE);
            DS2_REPLY.data[16] = HI_BYTE(v_40E2C);
            DS2_REPLY.data[17] = LO_BYTE(v_40E2C);
            DS2_REPLY.data[18] = HI_BYTE(x_E176);
            DS2_REPLY.data[19] = LO_BYTE(x_E176);
            DS2_REPLY.data[20] = HI_BYTE(x_E178);
            DS2_REPLY.data[21] = LO_BYTE(x_E178);
            DS2_REPLY.data[22] = HI_BYTE(x_E172);
            DS2_REPLY.data[23] = LO_BYTE(x_E172);
            DS2_REPLY.data[24] = HI_BYTE(x_E174);
            DS2_REPLY.data[25] = LO_BYTE(x_E174);
            DS2_REPLY.data[26] = HI_BYTE(amb_press_norm);
            DS2_REPLY.data[27] = LO_BYTE(amb_press_norm);
            DS2_REPLY.data[28] = x_E2B9;
            DS2_REPLY.data[29] = x_E2B8;
            DS2_REPLY.data[30] = x_E2C1;
            DS2_REPLY.data[31] = x_E2C0;
            DS2_REPLY.data[32] = x_E2BD;
            DS2_REPLY.data[33] = x_E2BC;
            DS2_REPLY.data[34] = x_E2C3;
            DS2_REPLY.data[35] = x_E2C2;
            DS2_REPLY.data[36] = x_E2BB;
            DS2_REPLY.data[37] = x_E2BA;
            DS2_REPLY.data[38] = x_E2BF;
            DS2_REPLY.data[39] = x_E2BE;
            DS2_REPLY.data[40] = HI_BYTE(x_E236);
            DS2_REPLY.data[41] = LO_BYTE(x_E236);
            DS2_REPLY.data[42] = HI_BYTE(x_E23E);
            DS2_REPLY.data[43] = LO_BYTE(x_E23E);
            DS2_REPLY.data[44] = HI_BYTE(x_E23A);
            DS2_REPLY.data[45] = LO_BYTE(x_E23A);
            DS2_REPLY.data[46] = HI_BYTE(x_E240);
            DS2_REPLY.data[47] = LO_BYTE(x_E240);
            DS2_REPLY.data[48] = HI_BYTE(x_E238);
            DS2_REPLY.data[49] = LO_BYTE(x_E238);
            DS2_REPLY.data[50] = HI_BYTE(x_E23C);
            DS2_REPLY.data[51] = LO_BYTE(x_E23C);
            DS2_REPLY.data[52] = v_40C0D;
            DS2_REPLY.data[53] = v_u8_40C0C;
            DS2_REPLY.data[54] = v_40C0B;
            DS2_REPLY.data[55] = v_u8_40C0A;
            DS2_REPLY.data[56] = fac_ron;
            DS2_REPLY.data[57] = fac_ron_ad_u8;
            DS2_REPLY.data[58] = HI_BYTE(v_4075A);
            DS2_REPLY.data[59] = LO_BYTE(v_4075A);
            DS2_REPLY.data[60] = HI_BYTE(v_40762);
            DS2_REPLY.data[61] = LO_BYTE(v_40762);
            DS2_REPLY.data[62] = HI_BYTE(v_4075E);
            DS2_REPLY.data[63] = LO_BYTE(v_4075E);
            DS2_REPLY.data[64] = HI_BYTE(v_40764);
            DS2_REPLY.data[65] = LO_BYTE(v_40764);
            DS2_REPLY.data[66] = HI_BYTE(v_4075C);
            DS2_REPLY.data[67] = LO_BYTE(v_4075C);
            DS2_REPLY.data[68] = HI_BYTE(v_40760);
            DS2_REPLY.data[69] = LO_BYTE(v_40760);
            DS2_REPLY.data[70] = HI_BYTE(v_40D60);
            DS2_REPLY.data[71] = LO_BYTE(v_40D60);
            DS2_REPLY.data[72] = HI_BYTE(v_40ECE);
            DS2_REPLY.data[73] = LO_BYTE(v_40ECE);
            DS2_REPLY.data[74] = HI_BYTE(v_40D94);
            DS2_REPLY.data[75] = LO_BYTE(v_40D94);
            DS2_REPLY.data[76] = HI_BYTE(v_40F02);
            DS2_REPLY.data[77] = LO_BYTE(v_40F02);
            DS2_REPLY.data[78] = HI_BYTE(v_40D92);
            DS2_REPLY.data[79] = LO_BYTE(v_40D92);
            DS2_REPLY.data[80] = HI_BYTE(v_40F00);
            DS2_REPLY.data[81] = LO_BYTE(v_40F00);
            DS2_REPLY.data[82] = HI_BYTE(v_40CA8);
            DS2_REPLY.data[83] = LO_BYTE(v_40CA8);
            DS2_REPLY.data[84] = HI_BYTE(v_40E16);
            DS2_REPLY.data[85] = LO_BYTE(v_40E16);
            DS2_REPLY.data[86] = i_FD9C.lo6;
        } else {
            ds2_reply_rejected();
        }
        break;
    case 4:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = knk_ad_idx_1[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 5:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = v_40321[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 6:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = v_402A1[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 7:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = v_40361[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 8:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = v_40261[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 9:
        if (flag_igk_on && opst_stop) {
            DS2_REPLY.len = DS2_LEN(64);
            DS2_REPLY.status = DS2_ACK;
            for (n = 0; n < 0x40; n++)
                DS2_REPLY.data[n] = v_402E1[n];
        } else {
            ds2_reply_rejected();
        }
        break;
    case 10:
        DS2_REPLY.len = DS2_LEN(1);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40175;
        break;
    default:
        ds2_reply_param_err();
        break;
    }
}

#pragma c166cc swtab 6C608
void ds2_write_adaptations(void) /* 430069: 0x251D0; name inferred */
{
    uint16 b;
    uint16 a;
    uint8 n;
    uint8 v;
    switch (ds2_rx_cmd) {
    case 1:
        if (!flag_eol_mode_active) {
            if (opst_idle && tco > c_tco_cat_var && fmem_active_cnt == 0) {
                a = lam_limit(v_40C36, i_u8_arr_F6D1[0] << 8);
                b = mulfrac_s16(OFS16_ZERO + a, muldiv_u16_sat(ti_bank_1, n_engine, c_n_ti_ad_add_max)) + OFS16_ZERO;
                if (b > c_ti_ad_add_max || b < c_ti_ad_add_min) {
                    ds2_reply_param_err();
                } else {
                    v_40C36 = a;
                    ti_ad_add_1 = b;
                    ds2_reply_ack();
                }
            } else {
                ds2_reply_rejected();
            }
        } else {
            ds2_reply_param_err();
        }
        break;
    case 2:
        if (tco > c_tco_min_n_sp_add_sif && opst_idle && !flag_at_in_gear) {
            if (i_u8_arr_F6D1[0] > c_n_sp_add_min_sif && i_u8_arr_F6D1[0] <= c_n_sp_add_max_sif) {
                n_dif_spi = i_u8_arr_F6D1[0];
                ds2_reply_ack();
            } else {
                ds2_reply_param_err();
            }
        } else {
            ds2_reply_rejected();
        }
        break;
    case 3:
        if (DIAGWR_ALLOWED) {
            GET_WORD(v_40882, i_u8_arr_F6D1[0], ds2_rx_arg2);
            GET_WORD(v_4088C, i_F6D3, i_F6D4);
            GET_WORD(v_40894, i_F6D5, i_F6D6);
            GET_WORD(VSEL(ti_ad_add_1, v_40C7E), i_F6D7, i_F6D8);
            GET_WORD(VSEL(ti_ad_add_2, v_40DEC), i_F6D9, i_F6DA);
            GET_WORD(ti_ad_fac_1, i_F6DB, i_F6DC);
            GET_WORD(ti_ad_fac_2, i_F6DD, i_F6DE);
            GET_WORD(v_40CBE, i_F6DF, i_F6E0);
            GET_WORD(v_40E2C, i_F6E1, i_F6E2);
            GET_WORD(x_E176, i_F6E3, i_F6E4);
            GET_WORD(x_E178, i_F6E5, i_F6E6);
            GET_WORD(x_E172, i_F6E7, i_F6E8);
            GET_WORD(x_E174, i_F6E9, i_F6EA);
            GET_WORD(amb_press_norm, i_F6EB, i_F6EC);
            x_E2B9 = i_F6ED;
            x_E2B8 = i_F6EE;
            x_E2C1 = i_F6EF;
            x_E2C0 = i_F6F0;
            x_E2BD = i_F6F1;
            x_E2BC = i_F6F2;
            x_E2C3 = i_F6F3;
            x_E2C2 = i_F6F4;
            x_E2BB = i_F6F5;
            x_E2BA = i_F6F6;
            x_E2BF = i_F6F7;
            x_E2BE = i_F6F8;
            GET_WORD(x_E236, i_F6F9, i_F6FA);
            GET_WORD(x_E23E, i_F6FB, i_F6FC);
            GET_WORD(x_E23A, i_F6FD, i_F6FE);
            GET_WORD(x_E240, i_F6FF, i_u8_F700);
            GET_WORD(x_E238, i_F701, i_F702);
            GET_WORD(x_E23C, i_F703, i_F704);
            v_40C0D = i_F705;
            v_u8_40C0C = i_F706;
            v_40C0B = i_F707;
            v_u8_40C0A = i_F708;
            fac_ron = i_F709;
            fac_ron_ad_u8 = i_F70A;
            GET_WORD(v_4075A, i_F70B, i_F70C);
            GET_WORD(v_40762, i_F70D, i_F70E);
            GET_WORD(v_4075E, i_F70F, i_F710);
            GET_WORD(v_40764, i_F711, i_F712);
            GET_WORD(v_4075C, i_F713, i_F714);
            GET_WORD(v_40760, i_F715, i_F716);
            GET_WORD(v_40D60, i_F717, i_F718);
            GET_WORD(v_40ECE, i_F719, i_F71A);
            GET_WORD(v_40D94, i_F71B, i_F71C);
            GET_WORD(v_40F02, i_F71D, i_F71E);
            GET_WORD(v_40D92, i_F71F, i_F720);
            GET_WORD(v_40F00, i_F721, i_F722);
            GET_WORD(v_40CA8, i_F723, i_F724);
            GET_WORD(v_40E16, i_F725, i_F726);
            i_FD9C.lo6 = i_F727;
            ds2_reply_ack();
        } else {
            ds2_reply_rejected();
        }
        break;
    case 4:
        WRITE_TABLE(knk_ad_idx_1);
        break;
    case 5:
        WRITE_TABLE(v_40321);
        break;
    case 6:
        WRITE_TABLE(v_402A1);
        break;
    case 7:
        WRITE_TABLE(v_40361);
        break;
    case 8:
        WRITE_TABLE(v_40261);
        break;
    case 9:
        WRITE_TABLE(v_402E1);
        break;
    case 10:
        v_40175 = i_u8_arr_F6D1[0];
        ds2_reply_ack();
        break;
    default:
        ds2_reply_param_err();
        break;
    }
}

#pragma c166cc swtab off
void ds2_cmd_lam_adapt_ctrl(void) /* 430069: 0x2586A */
{
    switch (ds2_rx_cmd) {
    case 1:
        if (!flag_eol_mode_active) {
            v_40C66 = v_40C36;
            BANK_B(0).m_40CCE = ti_ad_add_1;
            BANK_B(0).m_40CD0 = 0x8000;
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = 3;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
            DS2_REPLY.data[3] = 0;
            DS2_REPLY.data[4] = 1;
            DS2_REPLY.data[5] = 1;
        } else
            ds2_reply_param_err();
        break;
    case 2:
        v_401EE = n_dif_spi;
        DS2_REPLY.len = DS2_LEN(6);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = 3;
        DS2_REPLY.data[1] = 0;
        DS2_REPLY.data[2] = 0;
        DS2_REPLY.data[3] = 0;
        DS2_REPLY.data[4] = 1;
        DS2_REPLY.data[5] = 1;
        break;
    default:
        ds2_reply_param_err();
    }
}

void ds2_reset_adaptations(void) /* 430069: 0x25904; name inferred */
{
    uint16 i;
    uint8 *p;
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_ACK;
    if ((ds2_rx_cmd & 1) == 1) {
        for (p = knk_ad_idx_1; p < knk_ad_idx_1 + 0x180; p++)
            *p = 0x80;
        fac_ron_ad = 0;
        b_FD3A_13 = 0;
        knk_ad_ee_loaded = 0;
        x_E314 = 0;
    }
    if ((ds2_rx_cmd & 8) == 8) {
        tps_ad_bol_req = 1;
        tps_ad_cond();
    }
    if ((ds2_rx_arg1 & 1) == 1) {
        cfg_trans_auto = 0;
#if SW_VERSION == 430069   /* cfg_trans_smg: b_FD22_0: 430069 only */
        cfg_trans_smg = 0;
        b_FD22_0 = 0;
#endif
        b_FD9C_1 = 0;
        cfg_can_asc_present = 0;
        can_xef00_tx_init();
        b_FD1C_15 = 1;
        b_FD1E_0 = 1;
        cfg_can_egs_present = 0;
        b_FD9C_5 = 0;
        v_400BA = 0;
        v_400BB = 0;
        b_FD18_1 = 0;
        v_400B8 = 0;
        cruise_cmd_state = 0;
        b_FD1C_6 = 1;
#if SW_VERSION == 430069
        v_401D8 = 0;
#endif
        v_4082E = 0;
        v_40830 = 0x0100;
        v_40826 = v_40830;
    }
    if ((ds2_rx_cmd & 2) == 2) {
        v_40882 = 0;
        v_4088C = 0;
        v_40894 = 0;
        x_E084 = 0;
        v_408C0 = 0;
        b_FD34_11 = 0;
        fmon_report(FMON_REC(FLT_064), c_6D60E);
        b_FDBA_0 = fmon_fault_active;
        if (FMON(FLT_064).st & FMON_ST_TESTED)
            FLT_CLR(v_410E0, FLT_064);
    }
    if ((ds2_rx_cmd & 4) == 4) {
        ti_ad_add_1 = 0x8000;
        ti_ad_fac_1 = 0x8000;
        BANK_B(0).m_40CCE = 0x8000;
        BANK_B(0).m_40CD0 = 0x8000;
        v_40CBE = 0;
        ti_ad_add_2 = 0x8000;
        ti_ad_fac_2 = 0x8000;
        BANK_B(1).m_40CCE = 0x8000;
        BANK_B(1).m_40CD0 = 0x8000;
        v_40E2C = 0;
        x_E1D4 = 0;
        x_E1D6 = 0;
        v_4075A = 0x8000;
        v_4075C = 0x8000;
        v_4075E = 0x8000;
        v_40760 = 0x8000;
        v_40762 = 0x8000;
        v_40764 = 0x8000;
    }
    if ((ds2_rx_arg1 & 4) == 4) {
        if (!opst_stop)
            goto noset;
        BANK_A(0).m_40950 = 0;
        BANK_A(1).m_40950 = 0;
        if (b_FD1A_12)
            goto setb;
        v_40C0C = 0;
        v_40C0A = 0;
        goto done4;
    noset:
        DS2_REPLY.status = DS2_REJECTED;
        goto done4;
    setb:
        v_40C0D = c_cam_ini_in;
        vb_40C0C = 0;
        v_40C0B = c_cam_ini_ex;
        vb_40C0A = 0;
    }
done4:
    if ((ds2_rx_arg1 & 8) == 8) {
        for (i = 0; i < 6; i++) {
            v_40200[i] = 0x80;
            v_40A85[i] = 0x80;
        }
        for (i = 0; i < 6; i++) {
            v_401FA[i] = 0x80;
            v_40BF3[i] = 0x80;
        }
    }
    if ((ds2_rx_cmd & 0x40) == 0x40) {
        x_E2BB = 0x80;
        x_E2BD = 0x80;
        x_E2BF = 0x80;
        x_E2C1 = 0x80;
        x_E2C3 = 0x80;
    }
    if ((ds2_rx_cmd & 0x80) == 0x80) {
        x_E1F4 = c_crk_dif_max_er * 24;
        x_E238 = 0;
        x_E23A = 0;
        x_E23C = 0;
        x_E23E = 0;
        x_E240 = 0;
        b_FD2A_6 = 0;
    }
}

void ds2_cmd_clear_e092_adapt(void) /* 430069: 0x25B48 */
{
    x_E092 = 0;
    x_E094 = 0;
    x_E0A2 = 0;
    v_40027 = 0;
    v_40028 = 0;
    v_404E6 = 0;
    v_404E8 = 0;
    v_404EA = 0;
    v_404EC = 0;
    v_404EE = 0;
    ds2_reply_ack();
}

void ds2_cmd_clear_v40154_adapt(void) /* 430069: 0x25B76 */ { v_40154 = 0; v_40766 = 0; ds2_reply_ack(); }

void ds2_cmd_boot_jump_check(void) /* 430069: 0x25B84 */
{
    if (opst_stop)
        fc_00234();
    else
        ds2_reply_rejected();
}

#if SW_VERSION == 430069   /* 430069 only, no counterpart in 430037 */
void ds2_cmd_clear_v40f5c_adapt(void) /* 430069: 0x25BA0 */
{
    v_40F5C = 0;
    v_40F5E = 0;
    v_40F60 = 0;
    v_40F62 = 0;
    v_40F64 = 0;
    v_403F8 = 0;
    v_403F9 = 0;
    v_403FA = 0;
    v_403FB = 0;
    ds2_reply_ack();
}
#endif

void ds2_crc_status(void) /* 430069: 0x25BCA; name inferred */
{
    if (CRC_ALL_CHECKED) {
        DS2_REPLY.len = DS2_LEN(1);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = 0;
        if ((rom_crc_status & CRC_BOOT_OK) == 0)
            DS2_REPLY.data[0] |= 1;
        if ((rom_crc_status & CRC_PROG_OK) == 0)
            DS2_REPLY.data[0] |= 2;
        if ((rom_crc_status & CRC_CAL_OK) == 0)
            DS2_REPLY.data[0] |= 4;
    } else
        ds2_reply_busy();
}

#pragma c166cc swtab 6C61C
/* far calibration objects read by the 0x03 freeze service */
void ds2_read_values(void) /* 430069: 0x25C1E; name inferred */
{
    uint16 t;
    uint8 *a;
    uint8 *q;
    uint8 *p;
    auto uint8 i;
    switch (ds2_rx_cmd) {
    case 0:
        if (b_FD28_9) {
            p = v_4076F;
            q = DS2_REPLY.data;
            for (i = 0; i < v_4076E; i++) {
                switch (p[0]) {
                case 0:
                case 1:
                    t = DPP0_FE00;
                    DPP0_FE00 = p[2] << 2 | (p[3] & 0xC0) >> 6;
                    _nop();
                    a = (uint8 *)((p[3] << 8 | p[4]) & 0x3FFF);
                    if (p[0] == 0) {
                        *q = *a;
                    } else {
                        *q = a[1];
                        q++;
                        *q = *a;
                    }
                    q++;
                    DPP0_FE00 = t;
                    _nop();
                    break;
                case 2:
                    t = temp_adc_sample(p[4]);
                    q[1] = t;
                    q[0] = t >> 8;
                    q += 2;
                    break;
                }
                p += 5;
            }
            if (!b_FD28_10) {
                DS2_REPLY.addr = 0;
                DS2_REPLY.len = q - &DS2_REPLY.addr + 1;
                DS2_REPLY.status = DS2_ACK;
            } else {
                b_FD28_10 = 0;
                ds2_reply_param_err();
            }
        } else
            ds2_reply_param_err();
        break;
    case 1:
        if (ds2_rx_arg1 != 0 && ds2_rx_arg1 <= 0x18) {
            v_4076E = ds2_rx_arg1;
            q = &ds2_rx_arg2;
            p = v_4076F;
            for (i = 0; i < v_4076E; i++) {
                if (q[0] == 2) {
                    if (q[4] >= 0x1B) {
                        b_FD28_10 = 1;
                        break;
                    }
                } else if (q[0] == 0 || q[0] == 1) {
                    if (q[1] == 0 && q[2] <= 0x0E) {
                        if (q[0] == 1 && (q[4] & 1)) {
                            b_FD28_10 = 1;
                            break;
                        }
                    } else {
                        b_FD28_10 = 1;
                        break;
                    }
                } else {
                    b_FD28_10 = 1;
                    break;
                }
                for (t = 0; t < 5; t++) {
                    *p = *q;
                    q++;
                    p++;
                }
            }
        } else
            b_FD28_10 = 1;
        if (!b_FD28_10) {
            b_FD28_9 = 1;
            ds2_reply_ack();
        } else {
            b_FD28_10 = 0;
            b_FD28_9 = 0;
            v_4076E = 0;
            ds2_reply_param_err();
        }
        break;
    case 2:
        t = temp_adc_sample(i_F6D4);
        if (!b_FD28_10) {
            DS2_REPLY.len = DS2_LEN(2);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = t >> 8;
            DS2_REPLY.data[1] = t;
        } else {
            b_FD28_10 = 0;
            ds2_reply_param_err();
        }
        break;
    case 3:
        DS2_REPLY.len = DS2_LEN(41);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = x_E0E5;
        DS2_REPLY.data[1] = n_engine_u8;
        DS2_REPLY.data[2] = vs;
        DS2_REPLY.data[3] = x_E0FF;
        DS2_REPLY.data[4] = pvs_av_u8;
        DS2_REPLY.data[5] = x_E15F;
        DS2_REPLY.data[6] = tps_av_u8;
        DS2_REPLY.data[7] = x_E32F;
        DS2_REPLY.data[8] = maf_flow_u8;
        if (!flt_tia_plaus)
            DS2_REPLY.data[9] = tia;
        else {
            tab_axis_x_u8(ldp_v_tia__tia, v_tia);
            DS2_REPLY.data[9] = tab_curve_u8(ip_tia__v_tia);
        }
        if (!flt_tco_model_ok)
            DS2_REPLY.data[10] = tco;
        else {
            tab_axis_x_u16(ldp_v_tco__tco, v_tco);
            DS2_REPLY.data[10] = tab_curve_u8(ip_tco_raw__v_tco);
        }
        if (!b_FDB2_5)
            DS2_REPLY.data[11] = toil;
        else {
            tab_axis_x_u8(ldp_v_toil__toil, v_toil);
            DS2_REPLY.data[11] = tab_curve_u8(ip_toil__v_toil);
        }
        if (ADC4_CHANNEL_ON) {
            if (!ADC4_PLAUS_FAULT)
                DS2_REPLY.data[12] = tco_raw;
            else {
                tab_axis_x_u16(ldp_v_tco__tco, v_tco_b);
                DS2_REPLY.data[12] = tab_curve_u8(ip_tco_raw__v_tco);
            }
        } else {
#if SW_VERSION == 430069
            t = ADC_VALUE(x_E53E);
            tab_axis_x_u16(ldp_v_tco__tco, t);
            DS2_REPLY.data[12] = tab_curve_u8(ip_tco_raw__v_tco);
#else
            DS2_REPLY.data[12] = 0;
#endif
        }
        DS2_REPLY.data[13] = iga_cyl_1;
        DS2_REPLY.data[14] = v_40DAB;
        DS2_REPLY.data[15] = ti_bank_1_u8;
        DS2_REPLY.data[16] = v_40889;
        DS2_REPLY.data[17] = v_u8_40888;
        DS2_REPLY.data[18] = v_40863;
        DS2_REPLY.data[19] = isapwm_cor_isa_u8;
        DS2_REPLY.data[20] = BANK_A(0).m_40972;
        DS2_REPLY.data[21] = BANK_A(1).m_40972;
        DS2_REPLY.data[22] = igk_adc_raw;
        DS2_REPLY.data[23] = BANK_B(0).m_40C72.b.hi;
        DS2_REPLY.data[24] = ti_lam_1_u8;
        DS2_REPLY.data[27] = v_40F6C;
        DS2_REPLY.data[25] = BANK_B(1).m_40C72.b.hi;
        DS2_REPLY.data[26] = ti_lam_2_u8;
        DS2_REPLY.data[28] = v_40F84;
        DS2_REPLY.data[29] = v_40FAC;
        DS2_REPLY.data[30] = v_40FC4;
        DS2_REPLY.data[31] = x_E331;
        DS2_REPLY.data[32] = eng_load_u8;
        DS2_REPLY.data[33] = x_E301;
        DS2_REPLY.data[34] = x_u8_E300;
        DS2_REPLY.data[35] = x_E2FB;
        DS2_REPLY.data[36] = x_u8_E2FA;
        DS2_REPLY.data[37] = ecfpwm_igk_off;
        if (!b_FDC2_5) {
            DS2_REPLY.data[38] = v_404C9;
            DS2_REPLY.data[39] = amb_press_u8;
        } else {
            LOOKUP_404D0(lsh_diag_res_tmp, amb_press_adc);
            DS2_REPLY.data[38] = HI_BYTE(lsh_diag_res_tmp);
            DS2_REPLY.data[39] = LO_BYTE(lsh_diag_res_tmp);
        }
        DS2_REPLY.data[40] = vb;
        break;
    case 4:
        DS2_REPLY.len = DS2_LEN(6);
        DS2_REPLY.status = DS2_ACK;
        t = 0;
        if (opst_idle) t = 1;
        if (opst_part_load) t = 2;
        if (b_FD42_13) t = 3;
        if (flag_brake_test_sw) t |= 4;
        if (flag_brake_sw) t |= 0x08;
        if (flag_clutch_pressed) t |= 0x10;
        if (b_FD18_1) t |= 0x20;
        if (flag_ac_req) t |= 0x40;
        if (b_FD9C_7) t |= 0x80;
        DS2_REPLY.data[0] = t;
        t = 0;
        if (i_u16_FD9C & 7) t = 1;
        if (v_40117 != 0xFF) t |= 2;
        if (flag_at_in_gear) t |= 4;
        if (opst_start) t |= 0x08;
        if (opst_overrun) t |= 0x10;
        if (opst_puc) t |= 0x20;
        if (BANK_B(0).m_40C6E & 0x0008) t |= 0x40;
        if (BANK_B(1).m_40C6E & 0x0008) t |= 0x80;
        DS2_REPLY.data[1] = t;
        t = 0;
        if (flag_afterrun_req) t = 1;
        if (b_FDCE_9) t |= 2;
        if (b_FDCE_2) t |= 4;
        if (b_FD1C_1 && b_FDCE_6) t |= 0x08;
        if (sa_pump_relay_cmd) t |= 0x40;
        if (sa_valve_cmd) t |= 0x80;
        DS2_REPLY.data[2] = t;
        t = 0;
        if (!b_FD8C_11 && b_FD1E_3 || b_FD8C_11 && b_FD1E_4) t = 1;
        if (tq_limit_mode == 1) t |= 2;
        if (b_FDCE_13) t |= 4;
        if (dmtl_cp_pwm_cmd > 0) t |= 0x08;
#if SW_VERSION == 430069
        if (!b_FD8C_10 && (b_FD1C_9 || b_FD22_1) || b_FD8C_10 && b_FD1C_11) t |= 0x10;
#else
        if (!b_FD8C_10 && b_FD1C_9 || b_FD8C_10 && b_FD1C_11) t |= 0x10;
#endif
        if (b_FD26_11 || b_FD26_10) t |= 0x20;
        if (dmtl_valve_cmd) t |= 0x40;
        if (vanos_in_timer_done || vanos_ex_timer_done || flag_iga_overrun_act) t |= 0x80;
        DS2_REPLY.data[3] = t;
        t = 0;
        switch (cruise_cmd_state) {
        case 0: t = 1; break;
        case 1: t = 2; break;
        case 2: t = 4; break;
        case 3: t = 8; break;
        case 4: t = 0x10; break;
        case 5: t = 0x20; break;
        case 6: t = 0x40; break;
        case 7: t = 0x80; break;
        }
        DS2_REPLY.data[4] = t;
        t = 0;
        if (v_40F69 >= 5) t = 1;
        if (v_40F81 >= 5) t |= 2;
        if (v_40FA9 >= 5) t |= 4;
        if (v_40FC1 >= 5) t |= 0x08;
        if (b_FD2A_6) t |= 0x10;
        switch (vanos_bank_a_state) {
        case 0: t |= 0x20; break;
        case 1: t |= 0x40; break;
        case 2: t |= 0x80; break;
        }
        DS2_REPLY.data[5] = t;
        break;
    case 5:
        DS2_REPLY.len = DS2_LEN(4);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_406B3;
        DS2_REPLY.data[1] = v_u8_406B2;
        DS2_REPLY.data[2] = v_406B5;
        DS2_REPLY.data[3] = v_u8_406B4;
        break;
    case 0x90:
        DS2_REPLY.len = DS2_LEN(12);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = BANK_A(0).m_40972;
        DS2_REPLY.data[1] = BANK_A(0).m_40970;
        DS2_REPLY.data[2] = v_40C0D;
        DS2_REPLY.data[3] = v_u8_40C0C;
        DS2_REPLY.data[4] = v_40951;
        DS2_REPLY.data[5] = BANK_A(0).m_40973;
        DS2_REPLY.data[6] = BANK_A(1).m_40972;
        DS2_REPLY.data[7] = BANK_A(1).m_40970;
        DS2_REPLY.data[8] = v_40C0B;
        DS2_REPLY.data[9] = v_u8_40C0A;
        DS2_REPLY.data[10] = v_40ABF;
        DS2_REPLY.data[11] = BANK_A(1).m_40973;
        break;
    case 0x91:
        DS2_REPLY.len = DS2_LEN(11);
        DS2_REPLY.status = DS2_ACK;
        if (flag_eol_mode_active) {
            DS2_REPLY.data[0] = 1;
            DS2_REPLY.data[1] = BANK_B(0).m_40C7D;
            DS2_REPLY.data[2] = ti_ad_add_1_u8;
            DS2_REPLY.data[3] = BANK_B(0).m_40C82.b.hi;
            DS2_REPLY.data[4] = ti_ad_fac_1_u8;
            if (BANK_B(0).m_40C70 & 0x0008) DS2_REPLY.data[9] = 1; else DS2_REPLY.data[9] = 0;
            DS2_REPLY.data[5] = BANK_B(1).m_40C7D;
            DS2_REPLY.data[6] = ti_ad_add_2_u8;
            DS2_REPLY.data[7] = BANK_B(1).m_40C82.b.hi;
            DS2_REPLY.data[8] = ti_ad_fac_2_u8;
            if (BANK_B(1).m_40C70 & 0x0008) DS2_REPLY.data[10] = 1; else DS2_REPLY.data[10] = 0;
        } else {
            DS2_REPLY.data[0] = 0;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
            DS2_REPLY.data[3] = 0;
            DS2_REPLY.data[4] = 0;
            DS2_REPLY.data[5] = 0;
            DS2_REPLY.data[6] = 0;
            DS2_REPLY.data[7] = 0;
            DS2_REPLY.data[8] = 0;
            DS2_REPLY.data[9] = 0;
            DS2_REPLY.data[10] = 0;
        }
        break;
    case 0x92:
        DS2_REPLY.len = DS2_LEN(27);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40883;
        DS2_REPLY.data[1] = v_u8_40882;
        DS2_REPLY.data[2] = v_4088D;
        DS2_REPLY.data[3] = v_u8_4088C;
        DS2_REPLY.data[4] = v_40895;
        DS2_REPLY.data[5] = v_u8_40894;
        DS2_REPLY.data[6] = x_E101;
        DS2_REPLY.data[7] = x_E100;
        DS2_REPLY.data[8] = x_E103;
        DS2_REPLY.data[9] = x_E102;
        DS2_REPLY.data[10] = x_E157;
        DS2_REPLY.data[11] = x_E156;
        DS2_REPLY.data[12] = x_E159;
        DS2_REPLY.data[13] = x_E158;
        DS2_REPLY.data[14] = x_E177;
        DS2_REPLY.data[15] = x_u8_E176;
        DS2_REPLY.data[16] = x_E179;
        DS2_REPLY.data[17] = x_u8_E178;
        DS2_REPLY.data[18] = v_406A1;
        DS2_REPLY.data[19] = v_u8_406A0;
        DS2_REPLY.data[20] = v_406A3;
        DS2_REPLY.data[21] = v_u8_406A2;
        DS2_REPLY.data[22] = x_E173;
        DS2_REPLY.data[23] = x_u8_E172;
        DS2_REPLY.data[24] = x_E175;
        DS2_REPLY.data[25] = x_u8_E174;
        if (tps_ad_bol_req) DS2_REPLY.data[26] = 1; else DS2_REPLY.data[26] = 0;
        break;
    case 0x93:
        DS2_REPLY.len = DS2_LEN(2);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = fac_ron;
        DS2_REPLY.data[1] = fac_ron_ad_u8;
        break;
    case 0x94:
        DS2_REPLY.len = DS2_LEN(4);
        DS2_REPLY.status = DS2_ACK;
        t = 0;
        if (b_FD1A_5 || cfg_cat_1bank_2o2 || b_FD1A_7) t = 1;
        if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2 || b_FD1A_10) t |= 2;
        if (flag_eol_mode_active) t |= 4;
        if (cfg_cat_obd_en) t |= 0x08;
#if SW_VERSION == 430069
        if (cfg_trans_auto) t |= 0x10; else if (!cfg_trans_smg) t |= 0x80;
#else
        if (cfg_trans_auto) t |= 0x10; else t |= 0x80;
#endif
        if (!cfg_trans_auto && !b_FD1E_2) t |= 0x20;
        if (b_FD1E_0) t |= 0x40;
        DS2_REPLY.data[0] = t;
        t = 0;
        if (b_FD9C_1 && !cfg_can_egs_present) t = 1;
        if (cfg_can_egs_present) t |= 2;
        if (b_FD1C_1) t |= 4;
        if (b_FD1A_14 || !b_FD1A_15) t |= 0x08;
        if (cfg_o2_dn_present) t |= 0x10;
        if (cfg_sa_diag_dis) t |= 0x20;
        if (!b_FD9C_1 && !b_FD1E_2) t |= 0x40;
        if (b_FD9C_1) t |= 0x80;
        DS2_REPLY.data[1] = t;
        t = 0;
        if (!cfg_can_asc_present && !b_FD1E_2) t = 1;
        if (cfg_can_asc_present) t |= 2;
        if (!b_FD9C_5) t |= 4; else t |= 0x08;
        if (b_FD1C_8) t |= 0x10;
        if (sa_diag_ee_ready) t |= 0x20;
        switch (cat_conf_submode) {
        case 2: t |= 0x80; break;
        case 3: t |= 0xC0; break;
        case 4: t |= 0x80; break;
        case 5: t |= 0xC0; break;
        }
        DS2_REPLY.data[2] = t;
        t = 0;
        if (b_FD56_1) t = 1;
#if SW_VERSION == 430069   /* status bits 1..5 of byte 3 are 430069 only */
        if (cfg_trans_smg) t |= 4; else if (!cfg_trans_auto) t |= 0x08;
        if (!cfg_trans_smg && !b_FD1E_2) t |= 2;
        if (v_401D8 == 1 || v_401D8 == 2) t |= 0x10;
        if (b_FD32_3) t |= 0x20;
#endif
        DS2_REPLY.data[3] = t;
        break;
    case 0x95:
        if (eng_run_time_ee <= 10 && immo_code_word != 0xC8C8) {
            DS2_REPLY.len = DS2_LEN(1);
            DS2_REPLY.status = DS2_ACK;
            switch (immo_code_word) {
            case 0xFFFF: DS2_REPLY.data[0] = 0x10; break;
            case 0xFEFE: DS2_REPLY.data[0] = 1; break;
            case 0xEEEE: DS2_REPLY.data[0] = 0x11; break;
            case 0xECEC: DS2_REPLY.data[0] = 2; break;
            case 0xCCCC: DS2_REPLY.data[0] = 0x12; break;
            default: ds2_reply_rejected(); break;
            }
        } else
            ds2_reply_rejected();
        break;
    case 0x96:
        DS2_REPLY.len = DS2_LEN(18);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = x_E0A3;
        DS2_REPLY.data[1] = x_u8_E0A2;
        DS2_REPLY.data[2] = x_E093;
        DS2_REPLY.data[3] = x_u8_E092;
        DS2_REPLY.data[4] = x_E095;
        DS2_REPLY.data[5] = x_u8_E094;
        DS2_REPLY.data[6] = v_40027;
        DS2_REPLY.data[7] = v_40028;
        DS2_REPLY.data[8] = v_404E7;
        DS2_REPLY.data[9] = v_u8_404E6;
        DS2_REPLY.data[10] = v_404E9;
        DS2_REPLY.data[11] = v_u8_404E8;
        DS2_REPLY.data[12] = v_404EB;
        DS2_REPLY.data[13] = v_u8_404EA;
        DS2_REPLY.data[14] = v_404ED;
        DS2_REPLY.data[15] = v_u8_404EC;
        DS2_REPLY.data[16] = v_404EF;
        DS2_REPLY.data[17] = v_u8_404EE;
        break;
    case 0x97:
        DS2_REPLY.len = DS2_LEN(9);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_41AFB;
        DS2_REPLY.data[1] = v_u8_41AFA;
        DS2_REPLY.data[2] = v_41AF5;
        DS2_REPLY.data[3] = v_u8_41AF4;
        DS2_REPLY.data[4] = v_41AF7;
        DS2_REPLY.data[5] = v_u8_41AF6;
        DS2_REPLY.data[6] = v_41AF9;
        DS2_REPLY.data[7] = v_u8_41AF8;
        DS2_REPLY.data[8] = v_404A5;
        break;
    case 0x98:
        DS2_REPLY.len = DS2_LEN(3);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40154;
        DS2_REPLY.data[1] = v_40767;
        DS2_REPLY.data[2] = v_u8_40766;
        break;
    case 0x99:
        DS2_REPLY.len = DS2_LEN(20);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40509;
        DS2_REPLY.data[1] = v_u8_40508;
        DS2_REPLY.data[2] = v_40531;
        DS2_REPLY.data[3] = v_u8_40530;
        DS2_REPLY.data[4] = v_4050F;
        DS2_REPLY.data[5] = v_4050E;
        DS2_REPLY.data[6] = v_40537;
        DS2_REPLY.data[7] = v_40536;
        DS2_REPLY.data[8] = v_4050D;
        DS2_REPLY.data[9] = v_4050C;
        DS2_REPLY.data[10] = v_40535;
        DS2_REPLY.data[11] = v_40534;
        DS2_REPLY.data[12] = v_4051D;
        DS2_REPLY.data[13] = v_4051C;
        DS2_REPLY.data[14] = v_40545;
        DS2_REPLY.data[15] = v_40544;
        DS2_REPLY.data[16] = v_40585;
        DS2_REPLY.data[17] = v_40584;
        DS2_REPLY.data[18] = v_40581;
        DS2_REPLY.data[19] = v_40580;
        break;
#if SW_VERSION == 430069   /* service 0x9A (cfg_trans_smg record) is 430069 only */
    case 0x9A:
        DS2_REPLY.len = DS2_LEN(14);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40F5D;
        DS2_REPLY.data[1] = v_u8_40F5C;
        DS2_REPLY.data[2] = v_40F5F;
        DS2_REPLY.data[3] = v_u8_40F5E;
        DS2_REPLY.data[4] = v_40F61;
        DS2_REPLY.data[5] = v_u8_40F60;
        DS2_REPLY.data[6] = v_40F63;
        DS2_REPLY.data[7] = v_u8_40F62;
        DS2_REPLY.data[8] = v_403F8;
        DS2_REPLY.data[9] = v_403F9;
        DS2_REPLY.data[10] = v_40F65;
        DS2_REPLY.data[11] = v_u8_40F64;
        DS2_REPLY.data[12] = v_403FA;
        DS2_REPLY.data[13] = v_403FB;
        break;
#endif
    case 0xA2:
        DS2_REPLY.len = DS2_LEN(5);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = v_40F59;
        DS2_REPLY.data[1] = v_u8_40F58;
        DS2_REPLY.data[2] = v_40F5B;
        DS2_REPLY.data[3] = v_u8_40F5A;
        DS2_REPLY.data[4] = v_403F6;
        break;
    case 0xA3:
        obd_pid01_monitor_status();
        DS2_REPLY.len = DS2_LEN(6);
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.data[0] = obd_tx_d0;
        DS2_REPLY.data[1] = obd_tx_d1;
        DS2_REPLY.data[2] = obd_tx_d2;
        DS2_REPLY.data[3] = obd_tx_d3;
        DS2_REPLY.data[4] = v_411C5;
        DS2_REPLY.data[5] = v_u8_411C4;
        a = x_u8_arr_E600;
        for (i = 0; i < 14; i++) {
            *a = 0;
            a++;
        }
        break;
    case 0xB0:
        ds2_reply_param_err();
        break;
    case 0xB1:
        ds2_reply_param_err();
        break;
    case 0xFF:
        v_4076E = 0;
        b_FD28_9 = 0;
        ds2_reply_ack();
        break;
    default:
        ds2_reply_param_err();
        break;
    }
}

void ds2_read_memory(void) /* 430069: 0x26A38 */
{
    uint8 *p;
    uint16 t;
    uint8 *q;
    uint8 n;
    if (ds2_rx_cmd == 0) {
        ib_F906 = i_F6D3;
        ib_F907 = ds2_rx_arg2;
        ib_F908 = ds2_rx_arg1;
        ib_F909 = 0;
        if (i_F906 <= 0x000EFFFF && i_F6D4 > 0 && (sint16)i_F6D4 < 0x7C) {
            t = DPP0_FE00;
            DPP0_FE00 = ds2_rx_arg1 << 2 | (ds2_rx_arg2 & 0xC0) >> 6;
            p = DS2_REPLY.data;
            q = (uint8 *)(iw_F906 & 0x3FFF);
            for (n = i_F6D4; n > 0; n--) {
                if ((DPP0_FE00 == 0 && (uint16)q >= 0x3F00 && (uint16)q <= 0x3F63) ||
                    (DPP0_FE00 >= 4 && DPP0_FE00 <= 0x0F) || (DPP0_FE00 >= 0x11 && DPP0_FE00 <= 0x13) ||
                    (DPP0_FE00 >= 0x20 && DPP0_FE00 <= 0x23)) {
                    *p++ = 0xFF;
                    q++;
                } else {
                    *p++ = *q++;
                }
                if ((uint16)q > 0x3FFF) {
                    q = 0;
                    if (DPP0_FE00 == 0x3B) {
                        n--;
                        break;
                    }
                    DPP0_FE00 += 1;
                }
            }
            DPP0_FE00 = t;
            DS2_REPLY.len = i_F6D4 - n + 4;
            DS2_REPLY.status = DS2_ACK;
        } else {
            ds2_reply_param_err();
        }
    } else {
        ds2_reply_param_err();
    }
}

#pragma c166cc swtab off
void ds2_write_memory(void) /* 430069: 0x26B64 */
{
    uint8 *p;
    uint8 *q;
    uint16 t;
    uint8 n;
    ib_F906 = i_F6D3;
    ib_F907 = ds2_rx_arg2;
    ib_F908 = ds2_rx_arg1;
    ib_F909 = 0;
    DS2_REPLY.status = DS2_ACK;
    if ((sint16)i_F6D4 < 0x77) {
        if (ds2_rx_cmd == 2 || ds2_rx_cmd == 6 || ds2_rx_cmd == 0x0F) {
            if (i_F6B1 == 2 && (ecu_sys_state == 0 || ecu_sys_state == 5)) {
                if (ds2_rx_cmd == 0x0F) {
                    fc_00224();
                    if (CRC_ALL_CHECKED) {
                        DS2_REPLY.len = DS2_LEN(6);
                        DS2_REPLY.status = DS2_ACK;
                        if ((rom_crc_status & CRC_PROG_OK) == 0)
                            DS2_REPLY.data[5] = 12;
                        else if ((rom_crc_status & CRC_CAL_OK) == 0)
                            DS2_REPLY.data[5] = 15;
                    } else {
                        ds2_reply_busy();
                    }
                } else {
                    ds2_i_f8f8_state_step();
                    if (i_F8F8 == 2 || i_F8F8 == 3) {
                        rom_crc_status &= ~CRC_PROG_CAL;
                        b_FD00_3 = 1;
                        b_FD00_0 = 0;
                        i_F904 = 1;
                        periph_reinit();
                        fc_00200();
                    } else {
                        b_FD00_3 = 0;
                        b_FD00_0 = 1;
                        i_F904 = 5;
                    }
                }
            } else {
                ds2_reply_rejected();
            }
        } else {
            switch (ds2_rx_cmd) {
            case 0:
                i_huge_uint8_ptr_F906 = i_huge_uint8_ptr_F906 - (huge_uint8 *)&t_cam_sp_as_ex + (huge_uint8 *)&v_400DE;
                t = DPP0_FE00;
                DPP0_FE00 = ib_F908 << 2 | (ib_F907 & 0xC0) >> 6;
                _nop();
                p = (uint8 *)((ib_F907 << 8 | ib_F906) & 0x3FFF);
                if ((huge_uint8 *)&v_400DE <= i_huge_uint8_ptr_F906 && i_F6D4 + i_huge_uint8_ptr_F906 <= (huge_uint8 *)&v_400F5) {
                    q = ia_F6D5;
                    for (n = 0; n < i_F6D4; n++) {
                        *p = *q;
                        i_huge_uint8_ptr_F906++;
                        if (*p != *q) {
                            DS2_REPLY.data[5] = 2;
                            break;
                        }
                        p++;
                        q++;
                        DS2_REPLY.data[5] = 1;
                    }
                    b_FD1C_0 = 1;
                    DS2_REPLY.data[0] = 0;
                    DS2_REPLY.data[1] = ib_F908;
                    DS2_REPLY.data[2] = ib_F907;
                    DS2_REPLY.data[3] = ib_F906;
                    DS2_REPLY.data[4] = n;
                    DS2_REPLY.len = DS2_LEN(6);
                } else {
                    if (i_F6B1 == 0x20 && (ecu_sys_state == 0 || ecu_sys_state == 5))
                        fc_00224();
                    else
                        ds2_reply_rejected();
                }
                DPP0_FE00 = t;
                _nop();
                break;
            case 0x11:
                if (opst_stop && i_F6B1 == 2) {
                    v_40F58 = 0;
                    v_40F5A = 0;
                    v_403F6 = 0;
                    DS2_REPLY.data[0] = 0x11;
                    DS2_REPLY.data[1] = 0;
                    DS2_REPLY.data[2] = 0;
                    DS2_REPLY.data[3] = 0;
                    DS2_REPLY.data[4] = 0;
                    DS2_REPLY.data[5] = 1;
                    DS2_REPLY.len = DS2_LEN(6);
                } else {
                    ds2_reply_rejected();
                }
                break;
            case 0x12:
                if (i_F6B1 == 2) {
                    ee_v41fe2_buf_clear();
                    DS2_REPLY.data[0] = 0x12;
                    DS2_REPLY.data[1] = 0;
                    DS2_REPLY.data[2] = 0;
                    DS2_REPLY.data[3] = 0;
                    DS2_REPLY.data[4] = 0;
                    DS2_REPLY.data[5] = 1;
                    DS2_REPLY.len = DS2_LEN(6);
                } else {
                    ds2_reply_rejected();
                }
                break;
            case 0x10:
                if (i_F6B1 == 2 && flag_igk_on && opst_stop && (b_FDBC_3 || flt_immo_timeout)) {
                    if (i_F6D5 == 2 || i_F6D5 == 1) {
                        if (!b_FD34_2) {
                            v_401E2 = i_F6D5;
                            v_401E3 = i_F6D6;
                        }
                        DS2_REPLY.data[0] = 0x10;
                        DS2_REPLY.data[1] = 0;
                        DS2_REPLY.data[2] = 0;
                        DS2_REPLY.data[3] = 0;
                        DS2_REPLY.data[4] = 0;
                        DS2_REPLY.data[5] = 1;
                        DS2_REPLY.len = DS2_LEN(6);
                    } else {
                        ds2_reply_param_err();
                    }
                } else {
                    ds2_reply_rejected();
                }
                break;
            case 0x27:
                if (ds2_mem_write_tmr != 5) {
                if (ds2_mem_write_tmr == 0) {
                    if (flag_igk_on && opst_stop && i_F6B1 == 2 && (b_FDBC_3 || flt_immo_timeout) && eng_run_time_ee <= 0x0A &&
                        immo_code_word != 0xFFFF) {
                        tab_axis_x_u8(ldp_v_tia__tia, v_tia);
                        if (tab_curve_u8(ip_tia__v_tia) > 0xEE) {
                            if (immo_code_word == 0xC8C8 || immo_code_word == 0xAA55) {
                                DS2_REPLY.len = DS2_LEN(1);
                                DS2_REPLY.data[0] = 15;
                                ds2_mem_write_tmr = 5;
                            } else {
                                DS2_REPLY.len = DS2_LEN(1);
                                switch (immo_code_word) {
                                case 0xFEFE:
                                    DS2_REPLY.data[0] = 1;
                                    ds2_mem_write_tmr = 1;
                                    break;
                                case 0xEEEE:
                                    DS2_REPLY.data[0] = 0x11;
                                    ds2_mem_write_tmr = 5;
                                    break;
                                case 0xECEC:
                                    DS2_REPLY.data[0] = 2;
                                    ds2_mem_write_tmr = 1;
                                    break;
                                case 0xCCCC:
                                    DS2_REPLY.data[0] = 0x12;
                                    ds2_mem_write_tmr = 5;
                                    break;
                                default:
                                    ds2_reply_rejected();
                                }
                            }
                        } else {
                            DS2_REPLY.len = DS2_LEN(1);
                            DS2_REPLY.data[0] = 0xB0;
                            ds2_mem_write_tmr = 5;
                        }
                    } else {
                        ds2_reply_rejected();
                    }
                } else if (ds2_mem_write_tmr == 4) {
                    ds2_mem_write_tmr = 5;
                    DS2_REPLY.len = DS2_LEN(1);
                    if (immo_flash_prog_sig == 0)
                        DS2_REPLY.data[0] = 0xB0;
                    else
                        DS2_REPLY.data[0] = 0xA0;
                } else {
                    ds2_reply_busy();
                }
                } else {
                    ds2_reply_rejected();
                }
                break;
            default:
                ds2_reply_param_err();
            }
        }
    } else {
        ds2_reply_param_err();
    }
}

void ds2_actuator_control(void) /* 430069: 0x27006 */
{
    uint8 n;
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = DS2CTL_DONE;
    DS2_REPLY.len = DS2_LEN(1);
    if (ds2_act_test_active == 0) {
        switch (ds2_rx_cmd) {
        case 1:
            if (!ds2_session_active && NO_CTL_ACTIVE) {
                ds2_act_purge_state = ds2_act_test_active = 1;
                b_FD96_10 = 0;
                ds2_diag_state_reset();
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 2:
            if (cfg_sa_diag_dis) {
                if (!sa_pump_relay_cmd && NO_CTL_ACTIVE && ds2_flag_fd2c9_get()) {
                    sa_diag_state = ds2_act_test_active = 1;
                    sa_diag_timers();
                    sa_diag();
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else if (sa_diag_ee_ready) {
                if (!sa_pump_relay_cmd && NO_CTL_ACTIVE) {
                    sa_diag_state = ds2_act_test_active = 1;
                    sa_diag_timers();
                    sa_diag();
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 3:
            if (c_conf_dmtl != 0) {
                if (ds2_check_fd2c7_fd6415() && NO_CTL_ACTIVE) {
                    dmtl_diag_result = ds2_act_test_active = 1;
                    dmtl_eol_cp_test();
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 4:
            if (flag_eol_mode_active) {
                if (ds2_lam_ch0_ready_check() && NO_CTL_ACTIVE) {
                    v_40179 = ds2_act_test_active = 1;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 5:
            if (opst_idle && NO_CTL_ACTIVE) {
                v_4017A = ds2_act_test_active = 1;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 6:
            if (flag_eol_mode_active) {
                if (cfg_cat_2bank_4o2) {
                    if (eol_test_cond() && NO_CTL_ACTIVE) {
                        ds2_act_etc_state = ds2_act_test_active = 1;
                        v40133_mask_clr(2);
                        v_403DA = 0;
                        ds2_act_thr_state = 0;
                        BANK_B(0).m_40D0F = 0x80;
                        BANK_B(1).m_40D0F = 0x80;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_REFUSED;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                ds2_reply_param_err();
            break;
        case 0x81:
            if (sa_diag_ee_ready) {
                n = ds2_rx_arg1;
                if ((uint8)(b_FDCC_12 ^ 1) || n != DS2_ARG_ON) {
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        v_406E6 = 0x07D0;
                        if (idle_acr_rpm_timer_dec()) {
                            b_FD8C_0 = 1;
                            if (n == DS2_ARG_ON)
                                b_FDCC_12 = 1;
                            else
                                b_FDCC_12 = 0;
                        } else {
                            v_406E6 = 0;
                            DS2_REPLY.data[0] = DS2CTL_REFUSED;
                        }
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x82:
            if (idle_acr_idle_stopped()) {
                n = ds2_rx_arg1;
                if (n >= 1 && n <= 0x3F) {
                    b_FD8C_1 = 1;
                    fcut_req_ds2_acr = n;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
                    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
                    cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_ds2_acr | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x83:
            if (idle_acr_rpm_below_max()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_ectpwm_min && n <= c_acr_diag_ectpwm_max) {
                    b_FD8C_2 = 1;
                    v_4017F = n;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x84:
            v_406E4 = 0x07D0;
            if (!ds2_act_inj1_cut && !ds2_act_inj2_cut && !ds2_act_inj3_cut && !ds2_act_inj4_cut && !ds2_act_inj5_cut && !ds2_act_inj6_cut && idle_acr_stopped_timer_dec()) {
                n = ds2_rx_arg1;
                if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                    flag_ds2_relay_ovr = 1;
                    if (n == DS2_ARG_ON)
                        flag_afterrun_out = 1;
                    else
                        flag_afterrun_out = 0;
                } else {
                    v_406E4 = 0;
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
                }
            } else {
                v_406E4 = 0;
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            }
            break;
        case 0x86:
            if (c_conf_dmtl != 0) {
                v_406E8 = 0x7530;
                if (idle_acr_flag_timer_dec()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        ds2_act_dmtl_pump_ovr = 1;
                        v_41B0C = c_t_ena_dr_dmtl_max;
                        if (n == DS2_ARG_ON)
                            b_FD28_7 = 1;
                        else
                            b_FD28_7 = 0;
                    } else {
                        v_406E8 = 0;
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                    }
                } else {
                    v_406E8 = 0;
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
                }
            } else
                ds2_reply_param_err();
            break;
        case 0x87:
            if (c_conf_dmtl != 0) {
                if (idle_acr_state_0_or_5()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        ds2_act_dmtl_valve_ovr = 1;
                        v_41B0C = c_t_ena_dr_dmtl_max;
                        if (n == DS2_ARG_ON)
                            b_FD28_8 = 1;
                        else
                            b_FD28_8 = 0;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x88:
            if (idle_acr_rpm_below_max()) {
                n = ds2_rx_arg1;
                if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                    b_FD8C_6 = 1;
                    if (n == DS2_ARG_ON)
                        b_FDCC_13 = 1;
                    else
                        b_FDCC_13 = 0;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x8A:
            if (b_FD1C_1) {
                if (idle_acr_rpm_below_max()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        b_FD8C_7 = 1;
                        if (n == DS2_ARG_ON)
                            b_FDCC_6 = 1;
                        else
                            b_FDCC_6 = 0;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x8B:
            if (b_FD56_1) {
                if (idle_acr_state_0_or_5()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        b_FD90_3 = 1;
                        if (n == DS2_ARG_ON)
                            b_FDCC_4 = 1;
                        else
                            b_FDCC_4 = 0;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x8E:
            if (cfg_o2_dn_present) {
                if (idle_acr_rpm_below_max()) {
                    n = ds2_rx_arg1;
                    if (n >= c_acr_diag_ecfpwm_min && n <= c_acr_diag_ecfpwm_max) {
                        b_FD8C_8 = 1;
                        v_40123 = n;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x90:
            if (idle_acr_diag_cond_check()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_set_is_min && n <= c_acr_diag_set_is_max) {
                    b_FD8C_9 = 1;
                    v_408E2 = n << 5;
                    b_FD1C_13 = 1;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x91:
            if (b_FD1A_14 || !b_FD1A_15) {
                if (idle_acr_rpm_below_max()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        b_FD8C_10 = 1;
                        if (n == DS2_ARG_ON)
                            b_FD1C_11 = 1;
                        else
                            b_FD1C_11 = 0;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x92:
            if (idle_acr_rpm_below_max()) {
                n = ds2_rx_arg2;
                if (ds2_rx_arg1 <= c_acr_diag_can_icl_max && (n == DS2_ARG_ON || n == DS2_ARG_OFF)) {
                    b_FD8C_11 = 1;
                    v_400D7 = ds2_rx_arg1;
                    if (n == DS2_ARG_ON)
                        b_FD1E_4 = 1;
                    else
                        b_FD1E_4 = 0;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x94:
            if (idle_acr_rpm_below_max()) {
                n = ds2_rx_arg1;
                if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                    b_FD8C_12 = 1;
                    if (n == DS2_ARG_ON)
                        b_FDCC_9 = 1;
                    else
                        b_FDCC_9 = 0;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x95:
            if (acr_cond_vs_fil()) {
                HI_BYTE(scratch_u32_u16) = ds2_rx_arg1;
                LO_BYTE(scratch_u32_u16) = ds2_rx_arg2;
                if (scratch_u32_u16 >= c_acr_diag_mtc_min && scratch_u32_u16 <= c_acr_diag_mtc_max && scratch_u32_u16 <= c_tps_sp_max) {
                    b_FD8C_13 = 1;
                    v_406E2 = scratch_u32_u16;
                    b_FD1C_13 = 1;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0x9A:
            if (flag_eol_mode_active) {
                if (idle_acr_slot_bit2_check(&v_40F66, &v_u8_40C6A)) {
                    n = ds2_rx_arg1;
                    if (n >= c_acr_diag_lshpwm_min && n <= c_acr_diag_lshpwm_max) {
                        b_FD8C_14 = 1;
                        v_40F67 = n;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x9B:
            if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
                if (idle_acr_slot_bit2_check(&v_40F7E, &v_u8_40DD8)) {
                    n = ds2_rx_arg1;
                    if (n >= c_acr_diag_lshpwm_min && n <= c_acr_diag_lshpwm_max) {
                        b_FD8C_15 = 1;
                        v_40F7F = n;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x9C:
            if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
                if (idle_acr_slot_bit3_check(&v_40FA6, &v_u8_40C6A)) {
                    n = ds2_rx_arg1;
                    if (n >= c_acr_diag_lshpwm_min && n <= c_acr_diag_lshpwm_max) {
                        b_FD8E_0 = 1;
                        v_40FA7 = n;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0x9D:
            if (cfg_cat_2bank_4o2) {
                if (idle_acr_slot_bit3_check(&v_40FBE, &v_u8_40DD8)) {
                    n = ds2_rx_arg1;
                    if (n >= c_acr_diag_lshpwm_min && n <= c_acr_diag_lshpwm_max) {
                        b_FD8E_1 = 1;
                        v_40FBF = n;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0xA0:
            if (!b_FD8E_4 && !b_FD8E_6 && !b_FD8E_8 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n > ds2_rx_arg2 && n >= c_acr_diag_ivvt_t_in_min && n <= c_acr_diag_ivvt_t_in_max && ds2_rx_arg2 >= c_acr_diag_ivvt_t_in_min && ds2_rx_arg2 <= c_acr_diag_ivvt_t_in_max) {
                    b_FD8E_2 = 1;
                    BANK_A(0).m_40A83 = 1;
                    b_FDA2_13 = 1;
                    BANK_A(0).m_40A7D = n;
                    BANK_A(0).m_40A7E = ds2_rx_arg2;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA1:
            if (!b_FD8E_5 && !b_FD8E_7 && !b_FD8E_9 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n < ds2_rx_arg2 && n <= c_acr_diag_ivvt_t_ex_min && n >= c_acr_diag_ivvt_t_ex_max && ds2_rx_arg2 <= c_acr_diag_ivvt_t_ex_min && ds2_rx_arg2 >= c_acr_diag_ivvt_t_ex_max) {
                    b_FD8E_3 = 1;
                    BANK_A(1).m_40A83 = 1;
                    b_FDA4_13 = 1;
                    BANK_A(1).m_40A7D = n;
                    BANK_A(1).m_40A7E = ds2_rx_arg2;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA2:
            if (!b_FD8E_2 && !b_FD8E_6 && !b_FD8E_8 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_ivvt_tgt_in_min && n <= c_acr_diag_ivvt_tgt_in_max && ds2_rx_arg2 >= c_acr_diag_ivvt_tgt_t_in_min && ds2_rx_arg2 <= c_acr_diag_ivvt_tgt_t_in_max) {
                    b_FD8E_4 = 1;
                    BANK_A(0).m_40A84 = 1;
                    b_FDA2_15 = 1;
                    BANK_A(0).m_40A7C = n;
                    v_40948 = ds2_rx_arg2 * 100;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA3:
            if (!b_FD8E_3 && !b_FD8E_7 && !b_FD8E_9 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n <= c_acr_diag_ivvt_tgt_ex_min && n >= c_acr_diag_ivvt_tgt_ex_max && ds2_rx_arg2 >= c_acr_diag_ivvt_tgt_t_ex_min && ds2_rx_arg2 <= c_acr_diag_ivvt_tgt_t_ex_max) {
                    b_FD8E_5 = 1;
                    BANK_A(1).m_40A84 = 1;
                    b_FDA4_15 = 1;
                    BANK_A(1).m_40A7C = n;
                    BANK_A(0).m_40AB6 = ds2_rx_arg2 * 100;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA4:
            if (!b_FD8E_2 && !b_FD8E_4 && !b_FD8E_8 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_ivvt_pos_in_min && n <= c_acr_diag_ivvt_pos_in_max) {
                    b_FD8E_6 = 1;
                    BANK_A(0).m_40A7C = n;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA5:
            if (!b_FD8E_3 && !b_FD8E_5 && !b_FD8E_9 && acr_cond_ivvt()) {
                n = ds2_rx_arg1;
                if (n <= c_acr_diag_ivvt_pos_ex_min && n >= c_acr_diag_ivvt_pos_ex_max) {
                    b_FD8E_7 = 1;
                    BANK_A(1).m_40A7C = n;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA6:
            if (!b_FD8E_2 && !b_FD8E_4 && !b_FD8E_6 && idle_acr_rpm_and_stopped()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_ivvt_ducy_in_min && n <= c_acr_diag_ivvt_ducy_in_max) {
                    b_FD8E_8 = 1;
                    BANK_A(0).m_40A81 = n;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xA7:
            if (!b_FD8E_3 && !b_FD8E_5 && !b_FD8E_7 && idle_acr_rpm_and_stopped()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_ivvt_ducy_ex_min && n <= c_acr_diag_ivvt_ducy_ex_max) {
                    b_FD8E_9 = 1;
                    BANK_A(1).m_40A81 = n;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB1:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj1_cut = 1;
                    v_400CA = ds2_rx_arg2;
                    v_400D0 = ds2_rx_arg2;
                    v_406D6 = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB5:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj2_cut = 1;
                    v_400CB = ds2_rx_arg2;
                    v_400D1 = ds2_rx_arg2;
                    v_406D8 = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB3:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj3_cut = 1;
                    v_400CC = ds2_rx_arg2;
                    v_400D2 = ds2_rx_arg2;
                    v_406DA = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB6:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj4_cut = 1;
                    v_400CD = ds2_rx_arg2;
                    v_400D3 = ds2_rx_arg2;
                    v_406DC = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB2:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj5_cut = 1;
                    v_400CE = ds2_rx_arg2;
                    v_400D4 = ds2_rx_arg2;
                    v_406DE = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB4:
            if (!flag_ds2_relay_ovr && idle_acr_state_0_or_5()) {
                if (ds2_rx_arg1 >= c_acr_diag_iv_min && ds2_rx_arg1 <= c_acr_diag_iv_max && ds2_rx_arg2 >= c_acr_diag_iv_t_per_min && ds2_rx_arg2 <= c_acr_diag_iv_t_per_max) {
                    ds2_act_inj6_cut = 1;
                    v_400CF = ds2_rx_arg2;
                    v_400D5 = ds2_rx_arg2;
                    v_406E0 = ds2_rx_arg1 << 1;
                    ecu_diag_mode_flags |= 4;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xB7:
            if (acr_cond_vs_fil()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_isapwm_min && n <= c_acr_diag_isapwm_max) {
                    b_FD90_0 = 1;
                    v_400D6 = n;
                    b_FD1C_13 = 1;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xBA:
            if (sa_diag_ee_ready) {
                if (idle_acr_rpm_below_max()) {
                    n = ds2_rx_arg1;
                    if (n == DS2_ARG_ON || n == DS2_ARG_OFF) {
                        ds2_act_sa_valve_ovr = 1;
                        if (n == DS2_ARG_ON)
                            sa_valve_out = 1;
                        else
                            sa_valve_out = 0;
                    } else
                        DS2_REPLY.data[0] = DS2CTL_RANGE;
                } else
                    DS2_REPLY.data[0] = DS2CTL_REFUSED;
            } else
                ds2_reply_param_err();
            break;
        case 0xBB:
            if (idle_acr_rpm_below_max()) {
                n = ds2_rx_arg1;
                if (n >= c_acr_diag_cppwm_min && n <= c_acr_diag_cppwm_max) {
                    b_FD90_2 = 1;
                    ds2_act_cp_pwm_ovr = n;
                    dmtl_cp_pwm_cmd = ds2_act_cp_pwm_ovr;
                    cppwm_cps = ds2_act_cp_pwm_ovr << 4;
                    if (cppwm_cps > 0x0FD6)
                        cppwm_cps = 0x0FD6;
                    if (cppwm_cps < 0x28 || !flag_igk_on)
                        cppwm_cps = 0x28;
                    x_E638 = ((uint32)(cppwm_cps << 4) * 0x493E) >> 16;
                } else
                    DS2_REPLY.data[0] = DS2CTL_RANGE;
            } else
                DS2_REPLY.data[0] = DS2CTL_REFUSED;
            break;
        case 0xEA:
            ds2_reply_param_err();
            break;
        case 0xEB:
            ds2_reply_param_err();
            break;
        default:
            ds2_reply_param_err();
            break;
        }
    } else
        DS2_REPLY.data[0] = DS2CTL_REFUSED;
}

/* req_code_handler: the request handler for one request code (case bodies as in acr_test_dispatch) */
void req_code_handler(void) /* 430069: 0x27F06; name inferred */
{
    ds2_reply_ack();
    switch (ds2_rx_cmd) {
    case 1:
        if (ds2_act_purge_state != 0) {
            if (ds2_act_purge_state != 2) {
                if (ds2_act_purge_state != 1)
                    b_FD96_10 = 1;
                ds2_session_active = 0;
            }
            ds2_act_test_active = 0;
            ds2_act_purge_state = 0;
        }
        break;
    case 2:
        if (cfg_sa_diag_dis) {
            if (sa_diag_state != 0) {
                if (sa_diag_state != 2)
                    sa_diag_timers();
                ds2_act_test_active = 0;
                sa_diag_state = 0;
            }
        } else if (sa_diag_ee_ready) {
            if (sa_diag_state != 0) {
                if (sa_diag_state != 2)
                    sa_diag_timers();
                ds2_act_test_active = 0;
                sa_diag_state = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 3:
        if (c_conf_dmtl != 0) {
            ds2_act_test_active = 0;
            dmtl_diag_result = 0;
            ds2_clr_fd66_45_v41b64();
        } else
            ds2_reply_param_err();
        break;
    case 4:
        if (flag_eol_mode_active) {
            ds2_act_test_active = 0;
            v_40179 = 0;
        } else
            ds2_reply_param_err();
        break;
    case 5:
        ds2_act_test_active = 0;
        v_4017A = 0;
        break;
    case 6:
        if (flag_eol_mode_active) {
            if (ds2_act_etc_state != 0) {
                if (ds2_act_etc_state != 2) {
                    v40133_mask_clr(2);
                    v_403DA = 0;
                    ds2_act_thr_state = 0;
                    BANK_B(0).m_40D0F = 0x80;
                    BANK_B(1).m_40D0F = 0x80;
                }
                ds2_act_test_active = 0;
                ds2_act_etc_state = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x81:
        if (b_FD8C_0) {
            b_FD8C_0 = 0;
            v_406E6 = 0;
            b_FDCC_12 = !nzb((uint8)((uint8)sa_pump_relay_cmd ^ 1));
        }
        break;
    case 0x82:
        if (b_FD8C_1) {
            b_FD8C_1 = 0;
            fcut_req_ds2_acr = 0;
#if SW_VERSION == 430037   /* fcut_req_misfire_cat: fcut_req_mon_l2_b: 430069 only */
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_tps_adapt | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#else
            cyl_fuel_cut_mask = fcut_req_ign_coil | fcut_req_misfire_cat | fcut_req_tps_adapt | fcut_req_mon_l2_b | fcut_req_mon_l2_a | fcut_req_tq_limit | fcut_req_overrun | fcut_req_knock;
#endif
        }
        break;
    case 0x83:
        if (b_FD8C_2) {
            b_FD8C_2 = 0;
            v_4017F = 0;
        }
        break;
    case 0x84:
        if (flag_ds2_relay_ovr) {
            flag_ds2_relay_ovr = 0;
            v_406E4 = 0;
            flag_afterrun_out = !nzb((uint8)((uint8)flag_afterrun_req ^ 1));
        }
        break;
    case 0x86:
        if (c_conf_dmtl != 0) {
            if (ds2_act_dmtl_pump_ovr) {
                ds2_act_dmtl_pump_ovr = 0;
                v_406E8 = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x87:
        if (c_conf_dmtl != 0) {
            if (ds2_act_dmtl_valve_ovr) {
                ds2_act_dmtl_valve_ovr = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x88:
        if (b_FD8C_6) {
            b_FD8C_6 = 0;
            b_FDCC_13 = !nzb((uint8)((uint8)b_FDCE_13 ^ 1));
        }
        break;
    case 0x8A:
        if (b_FD1C_1) {
            if (b_FD8C_7) {
                b_FD8C_7 = 0;
                b_FDCC_6 = !nzb((uint8)((uint8)b_FDCE_6 ^ 1));
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x8B:
        if (b_FD56_1) {
            if (b_FD90_3) {
                b_FD90_3 = 0;
                b_FDCC_4 = !nzb((uint8)((uint8)b_FDCE_4 ^ 1));
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x8E:
        if (cfg_o2_dn_present) {
            if (b_FD8C_8) {
                b_FD8C_8 = 0;
                ecfpwm_igk_off = 0;
                v_40123 = 0;
                _bfld(CCM4_FF22, CCM_CH2, 0);
                e_F164_6 = 0;
                P8_FFD4_2 = 1;
                b_FD24_10 = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x90:
        if (b_FD8C_9) {
            b_FD8C_9 = 0;
            v_408E2 = 0;
        }
        break;
    case 0x91:
        if (b_FD1A_14 || !b_FD1A_15) {
            if (b_FD8C_10) {
                b_FD8C_10 = 0;
                b_FD1C_11 = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x92:
        if (b_FD8C_11) {
            b_FD8C_11 = 0;
            v_400D7 = 0;
            b_FD1E_4 = 0;
        }
        break;
    case 0x94:
        if (b_FD8C_12) {
            b_FD8C_12 = 0;
            b_FDCC_9 = !nzb((uint8)((uint8)b_FDCE_9 ^ 1));
        }
        break;
    case 0x95:
        if (b_FD8C_13) {
            b_FD8C_13 = 0;
            v_406E2 = 0;
        }
        break;
    case 0x9A:
        if (flag_eol_mode_active) {
            if (b_FD8C_14) {
                b_FD8C_14 = 0;
                v_40F67 = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x9B:
        if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
            if (b_FD8C_15) {
                b_FD8C_15 = 0;
                v_40F7F = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x9C:
        if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
            if (b_FD8E_0) {
                b_FD8E_0 = 0;
                v_40FA7 = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0x9D:
        if (cfg_cat_2bank_4o2) {
            if (b_FD8E_1) {
                b_FD8E_1 = 0;
                v_40FBF = 0;
            }
        } else
            ds2_reply_param_err();
        break;
    case 0xA0:
        if (b_FD8E_2) {
            b_FD8E_2 = 0;
            BANK_A(0).m_40A83 = 0;
            b_FDA2_13 = 0;
            BANK_A(0).m_40A7B = 0;
        }
        break;
    case 0xA1:
        if (b_FD8E_3) {
            b_FD8E_3 = 0;
            BANK_A(1).m_40A83 = 0;
            b_FDA4_13 = 0;
            BANK_A(1).m_40A7B = 0;
        }
        break;
    case 0xA2:
        if (b_FD8E_4) {
            b_FD8E_4 = 0;
            BANK_A(0).m_40A84 = 0;
            b_FDA2_15 = 0;
            b_FDA2_14 = 0;
        }
        break;
    case 0xA3:
        if (b_FD8E_5) {
            b_FD8E_5 = 0;
            BANK_A(1).m_40A84 = 0;
            b_FDA4_15 = 0;
            b_FDA4_14 = 0;
        }
        break;
    case 0xA4:
        if (b_FD8E_6) {
            b_FD8E_6 = 0;
        }
        break;
    case 0xA5:
        if (b_FD8E_7) {
            b_FD8E_7 = 0;
        }
        break;
    case 0xA6:
        if (b_FD8E_8) {
            b_FD8E_8 = 0;
        }
        break;
    case 0xA7:
        if (b_FD8E_9) {
            b_FD8E_9 = 0;
        }
        break;
    case 0xB1:
        if (ds2_act_inj1_cut) {
            ds2_act_inj1_cut = 0;
            hw_ign_capcom_ch_off(0);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB5:
        if (ds2_act_inj2_cut) {
            ds2_act_inj2_cut = 0;
            hw_ign_capcom_ch_off(1);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB3:
        if (ds2_act_inj3_cut) {
            ds2_act_inj3_cut = 0;
            hw_ign_capcom_ch_off(2);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB6:
        if (ds2_act_inj4_cut) {
            ds2_act_inj4_cut = 0;
            hw_ign_capcom_ch_off(3);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB2:
        if (ds2_act_inj5_cut) {
            ds2_act_inj5_cut = 0;
            hw_ign_capcom_ch_off(4);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB4:
        if (ds2_act_inj6_cut) {
            ds2_act_inj6_cut = 0;
            hw_ign_capcom_ch_off(5);
            if (ds2_act_inj1_cut || ds2_act_inj2_cut || ds2_act_inj3_cut || ds2_act_inj4_cut || ds2_act_inj5_cut || ds2_act_inj6_cut)
                ecu_diag_mode_flags |= 4;
            else
                ecu_diag_mode_flags &= ~4;
        }
        break;
    case 0xB7:
        if (b_FD90_0) {
            b_FD90_0 = 0;
            v_400D6 = 0;
        }
        break;
    case 0xBA:
        if (ds2_act_sa_valve_ovr) {
            ds2_act_sa_valve_ovr = 0;
            sa_valve_out = !nzb((uint8)((uint8)sa_valve_cmd ^ 1));
        }
        break;
    case 0xBB:
        if (b_FD90_2) {
            b_FD90_2 = 0;
            ds2_act_cp_pwm_ovr = 0;
            dmtl_cp_pwm_cmd = cppwm >> 4;
            tab_axis_x_u16(ldp_cppwm__cppwm_cps, cppwm);
            cppwm_cps = tab_curve_u16(ip_cppwm_cps__cppwm);
            tab_axis_x_u8(ldpm_vb_1, vb);
            cppwm_cps = add_u16_s16_sat(cppwm_cps, tab_curve_u16(ip_cps_vb_add__vb) - 0x0800);
            if (cppwm_cps > 0x0FD6)
                cppwm_cps = 0x0FD6;
            if (cppwm_cps < 0x0028 || !flag_igk_on)
                cppwm_cps = 0x0028;
            x_E638 = (uint32)(cppwm_cps << 4) * 0x493E >> 16;
        }
        break;
    case 0xEA:
        ds2_reply_param_err();
        break;
    case 0xEB:
        ds2_reply_param_err();
        break;
    default:
        ds2_reply_param_err();
        break;
    }
}

/* ds2_read_fault_status: the diagnostic status-reply dispatcher on ds2_rx_cmd (sibling of ds2_actuator_control) */
void ds2_read_fault_status(void) /* 430069: 0x28618; name inferred */
{
    uint8 *q;
    uint8 i;
    switch (ds2_rx_cmd) {
    case 0x89:
        switch (ds2_rx_arg1) {
        case 2:
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(0);
            q = DS2_REPLY.data;
            for (i = 0; i < FAULT_RECORDS && (int)DS2_REPLY.len <= 0x7E; i++) {
                if (c_6D08E[i].b1 & 1) {
                    *q = c_6D08E[i].b0;
                    *++q = i;
                    DS2_REPLY.len += 2;
                    q++;
                }
            }
            break;
        case 1:
            v_u8_410DA = 0;
            v_410DB = 0;
            v_410DC = 0;
            v_410DD = 0;
            v_410DE = 0;
            v_410DF = 0;
        case 0:
            DS2_REPLY.len = VSEL(0x51, 0x4B);
            if (DS2_REPLY.len < 0x80) {
                DS2_REPLY.status = DS2_ACK;
                DS2_REPLY.data[0] = v_410DC;
                DS2_REPLY.data[1] = v_410DD;
                DS2_REPLY.data[2] = v_410DE;
                DS2_REPLY.data[3] = 0;
                DS2_REPLY.data[4] = v_u8_410DA;
                DS2_REPLY.data[5] = v_410DB;
                DS2_REPLY.data[6] = 0;
                DS2_REPLY.data[7] = v_410DF;
                DS2_REPLY.data[8] = 0;
                if (b_FD4A_1)
                    DS2_REPLY.data[8] |= 1;
                if (fmon_obd_cycle_en)
                    DS2_REPLY.data[8] |= 2;
                DS2_REPLY.data[9] = 3;
                DS2_REPLY.data[10] = FAULT_WORDS;
                q = DS2_REPLY.data + 11;
                for (i = 0; i < FAULT_WORDS; i++, q++) {
                    *q = v_410E0[i];
                    *++q = ((uint8 *)v_410E0)[i * 2 + 1];
                }
                for (i = 0; i < FAULT_WORDS; i++, q++) {
                    *q = v_410F6[i];
                    *++q = ((uint8 *)v_410F6)[i * 2 + 1];
                }
                for (i = 0; i < FAULT_WORDS; i++, q++) {
                    *q = v_41122[i];
                    *++q = ((uint8 *)v_41122)[i * 2 + 1];
                }
            } else
                ds2_reply_param_err();
            break;
        default:
            ds2_reply_param_err();
            break;
        }
        break;
    case 1:
        if (ds2_act_purge_state == 2) {
            ds2_act_test_active = 0;
            ds2_act_purge_state = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = v_4013C;
            DS2_REPLY.data[2] = v_4013A;
        } else {
            if (ds2_act_purge_state == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = v_4013B;
            DS2_REPLY.data[2] = v_40139;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(3);
        break;
    case 2:
        if (cfg_sa_diag_dis) {
            if (sa_diag_state == 2) {
                ds2_act_test_active = 0;
                sa_diag_state = 0;
                DS2_REPLY.data[0] = 6;
                DS2_REPLY.data[1] = x_E118 >> 8;
                DS2_REPLY.data[2] = x_E118;
                DS2_REPLY.data[3] = x_E116 >> 8;
                DS2_REPLY.data[4] = x_E116;
                DS2_REPLY.data[5] = x_u8_E11A;
            } else {
                if (sa_diag_state == 1)
                    DS2_REPLY.data[0] = 0;
                else
                    DS2_REPLY.data[0] = 5;
                DS2_REPLY.data[1] = x_E114 >> 8;
                DS2_REPLY.data[2] = x_E114;
                DS2_REPLY.data[3] = x_E112 >> 8;
                DS2_REPLY.data[4] = x_E112;
                DS2_REPLY.data[5] = x_u8_E110;
            }
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(6);
        } else if (sa_diag_ee_ready) {
            if (sa_diag_state == 2) {
                ds2_act_test_active = 0;
                sa_diag_state = 0;
                DS2_REPLY.data[0] = 6;
                DS2_REPLY.data[1] = v_41146 >> 8;
                DS2_REPLY.data[2] = v_41146;
                DS2_REPLY.data[3] = v_41148 >> 8;
                DS2_REPLY.data[4] = v_41148;
                DS2_REPLY.data[5] = v_41144 >> 8;
                DS2_REPLY.data[6] = v_41144;
            } else {
                if (sa_diag_state == 1)
                    DS2_REPLY.data[0] = 0;
                else
                    DS2_REPLY.data[0] = 5;
                DS2_REPLY.data[1] = v_40CA8 >> 8;
                DS2_REPLY.data[2] = v_40CA8;
                DS2_REPLY.data[3] = v_40E16 >> 8;
                DS2_REPLY.data[4] = v_40E16;
                DS2_REPLY.data[5] = i_FDAA >> 8;
                DS2_REPLY.data[6] = i_FDAA;
            }
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(7);
        } else
            ds2_reply_param_err();
        break;
    case 3:
        if (c_conf_dmtl != 0) {
            if (dmtl_diag_result == 2) {
                ds2_act_test_active = 0;
                dmtl_diag_result = 0;
                DS2_REPLY.data[0] = 6;
                DS2_REPLY.data[1] = v_404A5;
                DS2_REPLY.data[2] = v_41B04 >> 8;
                DS2_REPLY.data[3] = v_41B04;
                DS2_REPLY.data[4] = v_41B06 >> 8;
                DS2_REPLY.data[5] = v_41B06;
                DS2_REPLY.data[6] = v_41B08 >> 8;
                DS2_REPLY.data[7] = v_41B08;
            } else {
                if (dmtl_diag_result == 1)
                    DS2_REPLY.data[0] = 0;
                else
                    DS2_REPLY.data[0] = 5;
                DS2_REPLY.data[1] = dmtl_fsm_state;
                DS2_REPLY.data[2] = dmtl_ref_cur_lim >> 8;
                DS2_REPLY.data[3] = dmtl_ref_cur_lim;
                DS2_REPLY.data[4] = dmtl_cur_baseline >> 8;
                DS2_REPLY.data[5] = dmtl_cur_baseline;
                DS2_REPLY.data[6] = v_41AFC >> 8;
                DS2_REPLY.data[7] = v_41AFC;
            }
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(8);
        } else
            ds2_reply_param_err();
        break;
    case 4:
        if (flag_eol_mode_active) {
            if (v_40179 == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = BANK_B(0).m_40C92.b.hi;
            DS2_REPLY.data[2] = BANK_B(0).m_40C90.b.hi;
            DS2_REPLY.data[3] = BANK_B(1).m_40C92.b.hi;
            DS2_REPLY.data[4] = BANK_B(1).m_40C90.b.hi;
            DS2_REPLY.data[5] = BANK_B(0).m_40DC8.b.hi;
            DS2_REPLY.data[6] = v_u8_40DC8;
            DS2_REPLY.data[7] = BANK_B(1).m_40DC8.b.hi;
            DS2_REPLY.data[8] = v_u8_40F36;
            DS2_REPLY.data[9] = BANK_B(0).m_40DCA.b.hi;
            DS2_REPLY.data[10] = v_u8_40DCA;
            DS2_REPLY.data[11] = BANK_B(1).m_40DCA.b.hi;
            DS2_REPLY.data[12] = v_u8_40F38;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(13);
        } else
            ds2_reply_param_err();
        break;
    case 5:
        if (opst_idle && v_4017A == 1)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        q = DS2_REPLY.data + 1;
        for (i = 0; i < 6; i++, q++) {
            *q = v_407F4[i] >> 8;
            *++q = v_407F4[i];
        }
        for (i = 0; i < 6; i++, q++) {
            *q = x_u16_arr_E20E[i] >> 8;
            *++q = x_u16_arr_E20E[i];
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(25);
        break;
    case 6:
        if (flag_eol_mode_active) {
            if (ds2_act_etc_state == 2) {
                ds2_act_test_active = 0;
                ds2_act_etc_state = 0;
                DS2_REPLY.data[0] = 6;
            } else if (ds2_act_etc_state == 1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = ds2_act_thr_state;
            DS2_REPLY.data[2] = v_403DD;
            DS2_REPLY.data[3] = v_403DE;
            DS2_REPLY.data[4] = v_403E1;
            DS2_REPLY.data[5] = v_403E2;
            DS2_REPLY.data[6] = v_403DF;
            DS2_REPLY.data[7] = v_403E0;
            DS2_REPLY.data[8] = v_403E3;
            DS2_REPLY.data[9] = v_403E4;
            DS2_REPLY.data[10] = v_40C2A.b.hi;
            DS2_REPLY.data[11] = v_40C2A.b.lo;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(12);
        } else
            ds2_reply_param_err();
        break;
    case 0x81:
        if (cfg_sa_diag_dis) {
            if (b_FD8C_0)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = x_E13B;
            DS2_REPLY.data[2] = x_u8_E13A;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0x83:
        if (b_FD8C_2)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = tco;
        DS2_REPLY.data[2] = eng_therm_lim_stage;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(3);
        break;
    case 0x86:
        if (c_conf_dmtl != 0) {
            if (ds2_act_dmtl_pump_ovr)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = HI_BYTE(v_41AFC);
            DS2_REPLY.data[2] = LO_BYTE(v_41AFC);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0x95:
        if (b_FD8C_13)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = x_E14D;
        DS2_REPLY.data[2] = throttle_pos_u8;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(3);
        break;
    case 0x9A:
        if (flag_eol_mode_active) {
            if (b_FD8C_14)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = BANK_B(0).m_40DC8.b.hi;
            DS2_REPLY.data[2] = v_u8_40DC8;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0x9B:
        if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
            if (b_FD8C_15)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = BANK_B(1).m_40DC8.b.hi;
            DS2_REPLY.data[2] = v_u8_40F36;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0x9C:
        if (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2) {
            if (b_FD8E_0)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = BANK_B(0).m_40DCA.b.hi;
            DS2_REPLY.data[2] = v_u8_40DCA;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0x9D:
        if (cfg_cat_2bank_4o2) {
            if (b_FD8E_1)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = BANK_B(1).m_40DCA.b.hi;
            DS2_REPLY.data[2] = v_u8_40F38;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    case 0xA0:
        if (BANK_A(0).m_40A83 == 2) {
            b_FD8E_2 = 0;
            BANK_A(0).m_40A83 = 0;
            b_FDA2_13 = 0;
            BANK_A(0).m_40A7B = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = BANK_A(0).m_40A7F;
            DS2_REPLY.data[2] = BANK_A(0).m_40A80;
        } else {
            if (b_FD8E_2)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(3);
        break;
    case 0xA1:
        if (BANK_A(1).m_40A83 == 2) {
            b_FD8E_3 = 0;
            BANK_A(1).m_40A83 = 0;
            b_FDA4_13 = 0;
            BANK_A(1).m_40A7B = 0;
            DS2_REPLY.data[0] = 6;
            DS2_REPLY.data[1] = BANK_A(1).m_40A7F;
            DS2_REPLY.data[2] = BANK_A(1).m_40A80;
        } else {
            if (b_FD8E_3)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = 0;
            DS2_REPLY.data[2] = 0;
        }
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(3);
        break;
    case 0xA2:
        if (BANK_A(0).m_40A84 == 2) {
            b_FD8E_4 = 0;
            BANK_A(0).m_40A84 = 0;
            b_FDA2_15 = 0;
            b_FDA2_14 = 0;
            DS2_REPLY.data[0] = 6;
        } else if (b_FD8E_4)
            DS2_REPLY.data[0] = 0;
        else {
            DS2_REPLY.data[0] = 5;
            BANK_A(0).m_40A95 = 0;
        }
        DS2_REPLY.data[1] = BANK_A(0).m_40A95;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(2);
        break;
    case 0xA3:
        if (BANK_A(1).m_40A84 == 2) {
            b_FD8E_5 = 0;
            BANK_A(1).m_40A84 = 0;
            b_FDA4_15 = 0;
            b_FDA4_14 = 0;
            DS2_REPLY.data[0] = 6;
        } else if (b_FD8E_5)
            DS2_REPLY.data[0] = 0;
        else {
            DS2_REPLY.data[0] = 5;
            BANK_A(1).m_40A95 = 0;
        }
        DS2_REPLY.data[1] = BANK_A(1).m_40A95;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(2);
        break;
    case 0xA4:
        if (b_FD8E_6)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = BANK_A(0).m_40972;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(2);
        break;
    case 0xA5:
        if (b_FD8E_7)
            DS2_REPLY.data[0] = 0;
        else
            DS2_REPLY.data[0] = 5;
        DS2_REPLY.data[1] = BANK_A(1).m_40972;
        DS2_REPLY.status = DS2_ACK;
        DS2_REPLY.len = DS2_LEN(2);
        break;
    case 0xBA:
        if (cfg_sa_diag_dis) {
            if (ds2_act_sa_valve_ovr)
                DS2_REPLY.data[0] = 0;
            else
                DS2_REPLY.data[0] = 5;
            DS2_REPLY.data[1] = x_E13B;
            DS2_REPLY.data[2] = x_u8_E13A;
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.len = DS2_LEN(3);
        } else
            ds2_reply_param_err();
        break;
    default:
        ds2_reply_param_err();
        break;
    }
}

void ds2_cmd_read_e2d0_status(void) /* 430069: 0x290A4 */
{
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.len = DS2_LEN(1);
    switch (immo_auth_magic) {
    case 0x55AA:
        if (ds2_rx_cmd == 0)
            DS2_REPLY.data[0] = 1;
        else if (ds2_rx_cmd == 1) {
            if (opst_stop) {
                START_SEQ
            } else
                ds2_reply_rejected();
        } else
            ds2_reply_param_err();
        break;
    case 0xFFFF:
        if (ds2_rx_cmd == 0) {
            if (opst_stop) {
                START_SEQ
            } else
                ds2_reply_rejected();
        } else if (ds2_rx_cmd == 1)
            DS2_REPLY.data[0] = 2;
        else
            ds2_reply_param_err();
        break;
    case 0xAA55:
        DS2_REPLY.data[0] = 3;
        break;
    default:
        ds2_reply_param_err();
    }
}

void ds2_cmd_check_fd28_12(void) /* 430069: 0x29278 */
{
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.len = DS2_LEN(1);
    if (!b_FD28_12)
        ds2_reply_rejected();
    else if (immo_auth_magic == 0xAA55)
        DS2_REPLY.data[0] = 3;
    else
        switch (v_401E0) {
        case 0:
            DS2_REPLY.data[0] = 0;
            break;
        case 1:
            DS2_REPLY.status = DS2_BUSY;
            DS2_REPLY.data[0] = 0;
            break;
        case 2:
            b_FD28_12 = 0;
            DS2_REPLY.data[0] = 2;
            break;
        case 3:
            b_FD28_12 = 0;
            DS2_REPLY.data[0] = 1;
            break;
        default:
            ds2_reply_param_err();
        }
}

/* Dispatch DS2 adaptation-reset subcommands selected by ds2_rx_cmd. */
void ds2_cmd_adapt_reset_sel(void) /* 430069: 0x292E4 */
{
    switch (ds2_rx_cmd) {
    case 1: ds2_cmd_clear_e092_adapt(); break;
    case 2: ds2_cmd_clear_v40154_adapt(); break;
#if SW_VERSION == 430037   /* 430037: no ds2_reply_ack call, no case 4 (ds2_cmd_clear_v40f5c_adapt is 430069 only) */
    case 3: v_406B2 = 0; v_406B4 = 0; break;
#else
    case 3: v_406B2 = 0; v_406B4 = 0; ds2_reply_ack(); break;
    case 4: ds2_cmd_clear_v40f5c_adapt(); break;
#endif
    default: ds2_reply_param_err(); break;
    }
}

bit ds2_lam_ch0_ready_check(void) /* 430069: 0x38A9E */
{
    uint16 ok;
    if (!(v_40C6A & 0x0200) || flt_o2_heat_up_b1 || v_40F69 < 5)
        ok = 0;
    else {
        ok = 0xFFFF;
        if (cfg_cat_2bank_2o2 || cfg_cat_2bank_4o2) {
            if (!(v_40DD8 & 0x0200) || flt_o2_heat_up_b2 || v_40F81 < 5)
                ok = 0;
        }
        if (ok != 0 && (cfg_cat_1bank_2o2 || cfg_cat_2bank_4o2)) {
            if (!(v_40C6A & 0x0100) || flt_o2_heat_dn_b1 || v_40FA9 < 5)
                ok = 0;
            else if (cfg_cat_2bank_4o2) {
                if (!(v_40DD8 & 0x0100) || flt_o2_heat_dn_b2 || v_40FC1 < 5)
                    ok = 0;
            }
        }
    }
    return ok != 0;
}

#if SW_VERSION == 430037
/* f37_3F984 (430037 only): plausibility of the converted inputs of teg_adc_convert against the 4x scaled reference
   v_40101.  Result: b37_FD4A_12 = plausible, b37_FD4A_8 = implausible. */
extern uint16 v37_40CEA, v37_40CE8, v37_40E48, v37_40E46;
extern uint8 v37_40425, v37_40426, tco;
extern sint8 v_40101;
extern const uint8 c37_70B93, c37_70BD1, c37_70BD9, c37_70A30;
extern bit b37_FD4A_13, b37_FD4A_12, b37_FD4A_8;
extern uint16 absdiff_u16(uint16 a, uint16 b);       /* |a - b| */
#define PLAUS_OK()   (b37_FD4A_12 = 1, b37_FD4A_8 = 0)
#define PLAUS_BAD()  (b37_FD4A_12 = 0, b37_FD4A_8 = 1)
#define CONV_SCALE   4                           /* converted values carry 4 fraction bits more than the reference */
#define REF_OFFSET   0x40
#define NEAR_REF(v)  (absdiff_u16(ref, (v)) <= c37_70A30)
void f37_3F984(void)
{
    register sint16 ref;
    if (flag_eol_mode_active) {
        v37_40CEA = v37_40538;
        v37_40CE8 = teg_up_mes_1;
        if (eol_test_mode == 2) {
            v37_40E48 = teg_down_mes_2;
            v37_40E46 = teg_up_mes_2;
        }
    }
    if (c37_70B93 > 0) {
        v37_40425 = c37_70B93 - 1;
        v37_40426 = 1;
    } else {
        v37_40425 = 0;
        v37_40426 = 2;
        b37_FD4A_13 = 1;
    }
    if (v_40101 > 0) {
        ref = (sint16)v_40101 << 2;
        if ((sint16)v_40101 < (sint16)c37_70BD1 && tco > c37_70BD9 && NEAR_REF((tco - REF_OFFSET) * 3)) {
            if (NEAR_REF(v37_40CEA >> CONV_SCALE) && NEAR_REF(v37_40CE8 >> CONV_SCALE)) {
                if (eol_test_mode == 2) {
                    if (NEAR_REF(v37_40E48 >> CONV_SCALE) && NEAR_REF(v37_40E46 >> CONV_SCALE))
                        PLAUS_OK();
                    else
                        PLAUS_BAD();
                } else
                    PLAUS_OK();
            } else
                PLAUS_BAD();
        } else
            PLAUS_BAD();
    } else
        PLAUS_BAD();
}
#endif

void ds2_flash_timer_start(void) /* 430069: 0x3FA98 */ { i_F6B0 = 1; i_F6B1 = 1; i_F632 = 9; }

/* ds2_flash_timer_step (037 0x2FF84): the timer step after ds2_flash_timer_start's set-up: on bit 0 of i_F6B0 it goes to state 2 with i_F632 = 9;
   i_F632 then counts down and reaching 0 sets state 4 */
void ds2_flash_timer_step(void) /* 430069: 0x3FAAC */
{
    if (i_F6B0 & 1) {
        i_F6B0 = 2;
        i_F632 = 9;
    }
    if (i_F632) {
        i_F632--;
        if (i_F632 == 0)
            i_F6B0 = 4;
    }
}

/* Mark fault-monitor slot k as tested in FMON_ST_COL and propagate readiness bits. */
void fmon_mark_tested_slot(uint8 k) /* 430069: 0x423EC */
{
    uint8 j;
    if (!(uint8)(FMON_ST_COL[k * FMON_SIZE] & FMON_ST_TESTED)) {
        *(FMON_ST_COL + k * FMON_SIZE) |= FMON_ST_TESTED;
        if (c_6D08F[k].f & FDEF_ENV) {
            if ((j = fmem_env_slot_find(k)) < FMEM_SLOTS6) {
                *(v_41056 + j * FMEM_FRAME) |= 0x20;
                *(v_4107A + j * FMEM_FRAME) |= 0x20;
                *(v_4109E + j * FMEM_FRAME) |= 0x20;
            } else if ((j = fmem_env_slot_find(k) - FMEM_SLOTS6) < FMEM_SLOTS4)
                *(v_410C2 + j * FMEM_FRAME) |= 0x20;
        }
    }
}

void ds2_clr_fd66_45_v41b64(void) /* 430069: 0x49482 */ { dmtl_eol_test_req = 0; b_FD66_5 = 0; v_41B64 = 0; }

bit ds2_check_fd2c7_fd6415(void) /* 430069: 0x4948C */
{
    sint16 t;
    t = (opst_stop && b_FD64_15 && b_FD54_10) ? -1 : 0;
    return t != 0;
}

/* can_xef10_slot_read: read CAN message object n (x_EF10[n * 8] its control word): when its NEWDAT field (bits 8-9)
   reads 2 (set), clear it (0xFDFF) and copy the object's 5 words from x_EF10[n * 8 + 3] to x_E1A2, then once more
   if new data arrived meanwhile; returns n, or 0xFF (read from ONES) when there was nothing new. */
extern uint16 x_E1A2[5];
extern volatile uint8 ONES_u8_FF1E;
/* Read an 8-word CAN receive message slot from x_EF10 if ready (status 0x0200). */
uint8 can_xef10_slot_read(uint8 n) /* 430069: 0x542EC */
{
    uint16 k;
    uint16 *s, *d;
    if ((x_EF10[n * 8] & 0x0300) == 0x0200) {
        x_EF10[n * 8] = 0xFDFF;
        k = 5; s = x_EF10 + 3 + n * 8; d = x_E1A2;
        while (k > 0) { *d = *s; s += 1; d += 1; k--; }
        if ((x_EF10[n * 8] & 0x0300) == 0x0200) {
            x_EF10[n * 8] = 0xFDFF;
            k = 5; s = x_EF10 + 3 + n * 8; d = x_E1A2;
            while (k > 0) { *d = *s; s += 1; d += 1; k--; }
        }
    } else
        n = ONES_u8_FF1E;
    return n;
}

/* can_xef00_ctrl_init (037 f37_1D2BE): sets up the x_EF00 block (header words, five 0xFFFF words, 0x78 words from c_6C494)
 * and the can_xef00_tx_init parameters, then clears the first header byte */
extern volatile uint16 x_EF00, x_EF04, x_EF06, x_EF08, x_EF0A, x_EF0C, x_EF0E;   /* header of the x_EF00 buffer, written as volatile */
extern uint8 x_u8_EF00;
/* Initialize the x_EF00 CAN controller header and message objects. */
void can_xef00_ctrl_init(void) /* 430069: 0x5437C */
{
    uint16 n;
    uint16 *d;
    const uint16 *s;
    x_EF00 = 0x0741;
    x_EF04 = 0x3601;
    x_EF06 = 0xFFFF;
    x_EF08 = 0xFFFF;
    x_EF0A = 0xFFFF;
    x_EF0C = 0xFFFF;
    x_EF0E = 0xFFFF;
    x_E40A = 2;
    v_40708 = 0x0032;
    d = x_EF10;
    s = c_6C494;
    n = 0x0078;
    do {
        *d = *s;
        d += 1;
        s += 1;
        n--;
    } while (n > 0);
    x_u8_EF00 = 0;
}

void can_xef00_tx_init(void) /* 430069: 0x543CC */
{
    uint16 n;
    uint16 *d;
    const uint16 *s;
    x_E40A = 2;
    v_40708 = 0x0032;
    d = x_EF10;
    s = c_6C494;
    n = VSEL(0x0038, 0x0028);
    do {
        *d = *s;
        d += 1;
        s += 1;
        n--;
    } while (n > 0);
}

void ds2_i_f8f8_state_step(void) /* 430069: 0x61156 */
{
    if (b_FD7E_11)
        i_F8F8 = 2;
    else if (i_F8F8 == 1 || i_F8F8 == 3) {
        if (x_E028 > 6)
            i_F8F8 = 3;
    } else {
        i_F8F8 = 1;
        b_FD80_4 = 1;
    }
    b_FD80_6 = 1;
    mon_l2_wdg_state = 0x3B;
}

void sess_idle(void) /* 430069: 0x62532; name inferred */
{
    v_4287A = 0;
    v_4287C = 0;
    v_4287E = SESS_IDLE;
    b_FD6E_2 = 0;
    b_FD6E_3 = 0;
    b_FD6E_4 = 0;
    v_42880 = 0;
    v_42002 = 0;
    v_42001 = 0;
    v_42000 = 0;
    ds2_can_buf_reset_cb();
}

/* diag_session_fsm: diagnostic session state machine (v_4287E) */
void diag_session_fsm(uint8 *m) /* 430069: 0x6258C */
{
    uint8 i;
    switch (v_4287E) {
    case SESS_IDLE:
        if (m[0] == MSG_START) {
            v_41B80 = 0x1D;
            can_comm_cmd_dispatch(&v_41B80);
            ds2_can_cmd22_dispatch(SESS_TX_START);
            v_4200B = 0;
            v_42007 = 0;
            b_FD6E_5 = 0;
            for (i = 0; i < 2; i++)
                v_42008[i] = 0;
            ds2_node_table_reset();
            b_FD6E_6 = 0;
            v_4200A = 0;
            v_42003 = c_6E596;
            b_FD6E_2 = 1;
            v_4287E = SESS_STARTED;
        } else
            v_42000++;
        break;
    case SESS_STARTED:
        switch (m[0]) {
        case MSG_NODE:
            if (m[2] == c_6E598) {
                if (m[3] == SELF_ACTIVE) {
                    v_42006 = SELF_ACTIVE;
                    GO_ACTIVE();
                }
            } else {
                switch (m[3]) {
                case NODE_ACTIVE:
                    v_42004[m[2]] = NODE_ACTIVE;
                    GO_ACTIVE();
                    break;
                case NODE_REQ:
                    if (v_42004[m[2]] == NODE_UNKNOWN) {
                        v_42004[m[2]] = NODE_REQ;
                        ds2_retry_ctr_inc_sat(v_42008 + m[2]);
                    }
                    break;
                default:
                    v_42000++;
                }
            }
            break;
        case MSG_CTL:
            switch (m[2]) {
            case CTL_ACTIVATE:
                GO_ACTIVE();
                break;
            case CTL_HOLD:
                sess_tx_hold();
                break;
            default:
                v_42000++;
            }
            break;
        case MSG_STOP:
            sess_tx_stop();
            break;
        case MSG_ACK:
            if (m[2] == ACK_OK) {
                b_FD6E_5 = 1;
                b_FD6E_2 = 0;
                v_4287E = SESS_ACTIVE;
            } else
                v_42000++;
            break;
        default:
            v_42000++;
        }
        break;
    case SESS_ACTIVE:
        switch (m[0]) {
        case MSG_CTL:
            switch (m[2]) {
            case CTL_HOLD:
                v_4200A = 0;
                sess_tx_hold();
                break;
            case CTL_ACTIVATE:
                break;
            default:
                v_42000++;
            }
            break;
        case MSG_STOP:
            sess_tx_stop();
            break;
        case MSG_NODE:
            if (m[2] == c_6E598) {
                switch (m[3]) {
                case SELF_ACTIVE:
                    if (b_FD6E_6)
                        ds2_node_retry_step();
                    v_4200A = 0;
                    if (v_42006 != SELF_ACTIVE)
                        v_42006 = SELF_ACTIVE;
                    break;
                case SELF_REQ:
                    if (v_42006 != SELF_REQ && ++v_4200A >= c_6E597) {
                        v_42006 = SELF_REQ;
                        ds2_retry_ctr_inc_sat(&v_42007);
                    }
                    break;
                default:
                    v_42000++;
                }
            } else {
                switch (m[3]) {
                case NODE_ACTIVE:
                    v_42004[m[2]] = NODE_ACTIVE;
                    if (b_FD6E_6)
                        ds2_node_retry_step();
                    break;
                case NODE_REQ:
                    if (v_42004[m[2]] != NODE_REQ) {
                        v_42004[m[2]] = NODE_REQ;
                        ds2_retry_ctr_inc_sat(v_42008 + m[2]);
                    }
                    break;
                default:
                    v_42000++;
                }
            }
            break;
        default:
            v_42000++;
        }
        break;
    case SESS_HELD:
        switch (m[0]) {
        case MSG_CTL:
            if (m[2] == CTL_RESUME) {
                ds2_can_cmd22_dispatch(SESS_TX_START);
                if (b_FD6E_5)
                    v_4287E = SESS_ACTIVE;
                else
                    v_4287E = SESS_STARTED;
            } else
                v_42000++;
            break;
        case MSG_STOP:
            b_FD6E_6 = 0;
            ds2_retry_ctr_inc_sat(&v_4200B);
            sess_tx_stop();
            break;
        case MSG_ACK:
            if (m[2] == ACK_OK) {
                b_FD6E_5 = 1;
                b_FD6E_2 = 0;
            } else
                v_42000++;
            break;
        default:
            v_42000++;
        }
        break;
    default:
        v_42000++;
    }
}

void ds2_v4287a_proto_fsm(const uint8 *p) /* 430069: 0x628E6 */
{
    switch (v_4287A) {
    case 0:
        if (p[0] == 0x22 && p[2] == 0x6F) {
            v_4287A = 0x20;
            return;
        }
        v_42001++;
        return;
    case 0x20:
        switch (p[0]) {
        case 0x22:
            switch (p[2]) {
            case 0x6E:
                v_4287A = 0;
                return;
            case 0x70:
            case 0x6F:
                return;
            }
            v_42001++;
            return;
        case 0x2F:
        case 0x2B:
        case 0x23:
            return;
        }
        v_42001++;
        return;
    }
    v_42001++;
}

void ds2_node_table_reset(void) /* 430069: 0x62B2A */
{
    uint8 i;
    for (i = 0; i < 3; i++)
        v_42004[i] = NODE_UNKNOWN;
}

void ds2_retry_ctr_inc_sat(uint8 *p) /* 430069: 0x62B90 */
{
    if (*p <= c_6E59A - c_6E599)
        *p += c_6E599;
}

void ds2_node_retry_step(void) /* 430069: 0x62BAC */
{
    ds2_retry_ctr_inc_sat(v_u8_arr_4200B);
    b_FD6E_6 = 0;
    v_u8_4288A = 0x23;
    ds2_v4287a_proto_fsm(&v_u8_4288A);
}

void ds2_can_buf_reset_cb(void) /* 430069: 0x62BC8 */ { can_v41bb8_buf_clear(); }
extern bit b_FDF2_11, b_FDEE_11, b_FDF0_11;
/* ds2_msg_service_poll (037 f37_57FD2; reached only through the function table at 0x6E556): message 0x28 through the message
   service, then its nine reply bytes into v_41B84..v_41B8C (the first one last), as ds2_status_bits_latch with b_FD6E_8 */
extern uint8 v_41B74, v_u8_arr_41B74[], v_41B84, v_41B85, v_41B86, v_41B87, v_41B88, v_41B89, v_41B8A, v_41B8B,
	v_41B8C;
void ds2_msg_service_poll(void) /* 430069: 0x62BCE */
{
    v_41B74 = 0x28;
    v_41B76 = 0;
    msg_service_fsm(&v_41B74);
    v_41B8C = v_u8_arr_41B74[3];
    v_41B84 = v_u8_arr_41B74[4];
    v_41B85 = v_u8_arr_41B74[5];
    v_41B86 = v_u8_arr_41B74[6];
    v_41B87 = v_u8_arr_41B74[7];
    v_41B88 = v_u8_arr_41B74[8];
    v_41B89 = v_u8_arr_41B74[9];
    v_41B8A = v_u8_arr_41B74[10];
    v_41B8B = v_u8_arr_41B74[11];
    b_FD6E_8 = 1;
    b_FDF2_11 |= b_FDEE_11;
    b_FDEE_11 = b_FDF0_11;
}
/* ds2_status_bits_latch (037 f37_5803A) */
void ds2_status_bits_latch(void) /* 430069: 0x62C36 */
{
    b_FD6E_9 = 1;
    b_FDF2_11 |= b_FDEE_11;
    b_FDEE_11 = b_FDF0_11;
}

/* ds2_cmd_dispatch (037 f37_1FDD6): DS2 request dispatch on i_F7CD (boot name ds2_cmd).
   SWSRC_EXACT: stock compares 0,5,4,0x14,0x24,6,... (#5 before the shared {4,0x14,0x24} group).
   SWSHRGRP would emit 0,4,0x14,0x24,5,...; a global source-order rule breaks matched lam_ch_bank_reset_sel.
   Census over both images: SBLG at 1FB76/1FDD6 only (one family). */
extern uint8 i_F7CD;
extern void ds2_reply_v40172_3b(void), ds2_cmd_reset_ack(void);
#pragma c166cc swsrc_exact on
/* Top-level DS2 diagnostic command dispatcher (switches on command byte i_F7CD). */
void ds2_cmd_dispatch(void) /* 430069: 0x1FB76 */
{
	switch (i_F7CD) {
	case 0x00: ds2_ident_reply(); break;
	case 0x05: fmon_reset_all(); break;
	case 0x04:
	case 0x14:
	case 0x24: ds2_read_fault_memory(); break;
	case 0x06: ds2_read_memory(); break;
	case 0x07: ds2_write_memory(); break;
	case 0x0A: ds2_crc_status(); break;
	case 0x0B: ds2_read_values(); break;
	case 0x0D: ds2_put_rom_cal_addrs(); break;
	case 0x0E: ds2_reply_v40172_3b(); break;
	case 0x0F: ds2_cmd_store_v40172_3b(); break;
	case 0x22: ds2_actuator_control(); break;
	case 0x23: req_code_handler(); break;
	case 0x2B: ds2_read_fault_status(); break;
	case 0x40: ds2_read_adaptations(); break;
	case 0x41: ds2_write_adaptations(); break;
	case 0x42: ds2_cmd_lam_adapt_ctrl(); break;
	case 0x43: ds2_reset_adaptations(); break;
	case 0x44: ds2_cmd_adapt_reset_sel(); break;
	case 0x53: ds2_prog_request(); break;
	case 0x6C: ds2_cmd_read_e2d0_status(); break;
	case 0x6D: ds2_cmd_check_fd28_12(); break;
	case 0x90: ds2_boot_entry_check(); break;
	case 0x91: ds2_cmd_boot_jump_check(); break;
	case 0x9E: ds2_reply_ack_set_e42c(); break;
	case 0x9F: ds2_cmd_reset_ack(); break;
	default: ds2_reply_nak(); break;
	}
}
#pragma c166cc swsrc_exact off

/* ds2_read_fault_memory (069 0x1FD16 / 037 0x24DB8): DS2 fault memory reply (requests 0x04, 0x14, 0x24). */
extern uint8 i_F6CF, v_411DB[];
#pragma c166cc byteleaf on
#pragma c166cc bytekeep on
void ds2_read_fault_memory(void) /* 430069: 0x1FD16; name inferred */
{
    uint8 out, pos, *p, j, cnt, rec_len;

    if (i_F6CF == 4 || i_F6CF == 0x24) {
        cnt = fmem_active_cnt;
    } else {
        cnt = fmem_stored_cnt;
    }
    DS2_REPLY.status = DS2_ACK;
    DS2_REPLY.data[0] = cnt;
    if (ds2_rx_cmd == 0) {
        DS2_REPLY.len = DS2_LEN(5);
        DS2_REPLY.data[1] = HI_BYTE(v_41972);
        DS2_REPLY.data[2] = LO_BYTE(v_41972);
        DS2_REPLY.data[3] = HI_BYTE(eng_run_time_ee);
        DS2_REPLY.data[4] = LO_BYTE(eng_run_time_ee);
        return;
    }
    if (cnt < ds2_rx_cmd) {
        DS2_REPLY.len = DS2_LEN(2);
        DS2_REPLY.data[1] = 0;
        return;
    }
    pos = ds2_rx_cmd - 1;
    out = 1;
    if (i_F6CF == 0x24) {
        rec_len = 12;
    } else {
        rec_len = 10;
    }
    while (pos < cnt && out < (0x7B - (sint16)rec_len)) {
        if (i_F6CF == 4 || i_F6CF == 0x24) {
            p = (uint8 *)(v_411DA + fmem_active_ids[pos]);
            DS2_REPLY.data[out++] = c_6D08E[fmem_active_ids[pos++]].b0;
        } else {
            p = (uint8 *)(v_411DA + fmem_stored_ids[pos]);
            DS2_REPLY.data[out++] = c_6D08E[fmem_stored_ids[pos++]].b0;
        }
        for (j = 0; j < rec_len - 1; j++) {
            if (j == ((uint8 *)v_411DB - (uint8 *)v_411DA)) {
                if (i_F6CF == 0x14) {
                    DS2_REPLY.data[out++] = *p;
                }
                p++;
            }
            DS2_REPLY.data[out] = *p;
            out++;
            p++;
        }
    }
    DS2_REPLY.len = 4 + out;
}
#pragma c166cc bytekeep off
#pragma c166cc byteleaf off

#if SW_VERSION == 430037
extern sint16 f_51B8E(uint16 a, uint16 b);
extern sint16 f_51308(sint16 a, uint16 b);
extern uint16 f_511A6(uint16 a, sint16 b);
extern uint16 f_5114A(uint16 a, sint16 b);
extern uint16 f_51184(uint16 a, uint16 b);
extern sint16 f_5135C(uint16 a, uint16 b);
extern uint16 f_51798(uint16 a, uint16 b);
extern uint16 f_51822(uint16 a, uint16 b);
extern uint16 f_51838(uint16 a, uint16 b);
extern uint16 f_51900(uint16 a, uint16 b);
extern uint16 f_51A04(uint16 a, sint16 b, uint16 c);
extern uint16 f_51BFE(uint16 a, uint16 b);
extern void f_2B46E(uint8 *a, const uint8 *b);

struct s3fc24 {
    uint8  pad[0x102];
    uint16 f102;
    uint16 f104;
    uint16 f106;
    uint16 f108;
    uint16 f10A;
    uint16 f10C;
    uint16 f10E;
    uint16 f110;
    uint8  f112;
};

extern struct s3fc24 v37_40BE6, v37_40D44;
extern uint16 v37_410D0, x37_E106, x37_E132, x37_E304;
extern volatile uint16 x37_E350, x37_E354;
extern uint16 v37_40CEC, v37_40CEE, v37_40CF2, v37_40E4A, v37_40E4C, v37_40E50;
extern uint8 v37_40CF8, v37_40E56;
extern const uint16 c37_700D0, c37_706DA, c37_706DC, c37_70796, c37_70798;
extern const uint16 c37_70870, c37_70872, c37_70874, c37_708B6, c37_708B8, c37_70D64, c37_70D66;
extern const uint8 c37_70AFA, c37_70AFB, c37_70B83;
extern const uint8 c37_6D8C6[], c37_6D8DC[];
extern bit b37_FD16_7, b37_FD2A_6, b37_FD3E_7, b37_FD44_4;
extern bit b37_FD4A_9, b37_FD4A_10, b37_FD4A_11, b37_FD4A_14, b37_FD4A_15;
extern bit b37_FDAA_1, b37_FDAA_2, b37_FDAA_4;
extern bit b37_FDB4_0, b37_FDB4_1, b37_FDB4_2, b37_FDB4_3, b37_FDB4_4, b37_FDB4_5;
extern bit b37_FDBA_0, b37_FDBA_1, b37_FDBA_2, b37_FDBA_3, b37_FDBA_10, b37_FDBA_11;

#define FLT37_138   138
#define FLT37_139   139

extern uint8 v_4007F;
extern bit f37_3FC24(struct s3fc24 *p, uint16 b);
inline bit both2(bit a, bit b) { return a && b; }
void f37_3FC58(struct s3fc24 *p);

/* f37_3FC24 (430037 only): update p->f106 from p->f102 and half-scaled difference p->f104 - p->f102. */
bit f37_3FC24(struct s3fc24 *p, uint16 b)
{
    p->f106 = f_511A6(p->f102, f_51308(f_51B8E(p->f104, p->f102) >> 1, b));
    return 1;
}

/* f37_3FA8C (430037 only): exhaust-gas-temperature model/catalyst diagnostic state machine. */
#pragma c166cc liveness on
void f37_3FA8C(void)
{
    switch (v37_40426) {
    case 1:
        if (v37_40425 == 0) {
            v37_40426 = 2;
            b37_FD4A_13 = 1;
        } else {
            v37_40425--;
        }
        break;
    case 2:
        if (flag_eol_mode_active) {
            v37_40CEA = v37_40538;
            v37_40CE8 = teg_up_mes_1;
            if (eol_test_mode == 2) {
                v37_40E48 = teg_down_mes_2;
                v37_40E46 = teg_up_mes_2;
            }
        }
        if (!b37_FD2A_6 || b37_FDAA_1 || b37_FDAA_2 || b37_FD44_4 || b37_FD3E_7 || b37_FDAA_4
            || b37_FDB4_0 || b37_FDB4_1 || b37_FDB4_2 || b37_FDB4_3 || b37_FDB4_4 || b37_FDB4_5
            || x37_E106 != 0 || b37_FD16_7
            || x37_E304 > c37_706DA || x37_E304 < c37_706DC
            || (uint16)(c37_70796 << 4) < x37_E132 || (uint16)(c37_70798 << 4) > x37_E132
            || v_4007F > c37_70AFA || v_4007F < c37_70AFB) {
            b37_FD4A_9 = 1;
            b37_FD4A_8 = 1;
            v37_40CEC = 0;
            v37_40CEE = 0;
            v37_40CF2 = 0;
            v37_40CF8 = 0;
            v37_40E4A = 0;
            v37_40E4C = 0;
            v37_40E50 = 0;
            v37_40E56 = 0;
            break;
        }
        b37_FD4A_9 = 0;
        b37_FD4A_8 = 0;
        if (!b37_FDBA_0 && !b37_FDBA_2) {
            if (!b37_FD4A_14 && v37_40CEA > c37_70874)
                b37_FD4A_14 = f37_3FC24(&v37_40BE6, c37_70870);
            if (b37_FD4A_14)
                f37_3FC58(&v37_40BE6);
        } else {
            b37_FD4A_10 = 1;
        }
        if (eol_test_mode == 2) {
            if (!b37_FDBA_1 && !b37_FDBA_3) {
                if (!b37_FD4A_15 && v37_40E48 > c37_70874)
                    b37_FD4A_15 = f37_3FC24(&v37_40D44, c37_70872);
                if (b37_FD4A_15)
                    f37_3FC58(&v37_40D44);
            } else {
                b37_FD4A_11 = 1;
            }
        }
        if (b37_FD4A_8 = both2(b37_FD4A_10, b37_FD4A_11)) {
            v37_40CEC = 0;
            v37_40CEE = 0;
            v37_40CF2 = 0;
            v37_40CF8 = 0;
            v37_40E4A = 0;
            v37_40E4C = 0;
            v37_40E50 = 0;
            v37_40E56 = 0;
        }
        break;
    }
}
#pragma c166cc liveness off

/* f37_3FC58 (430037 only): per-bank EGT model integration and fault report. */
void f37_3FC58(struct s3fc24 *p)
{
    uint16 k3, k2, k1;
    x37_E350 = 0;
    x37_E354 = 0;
    if (p->f112 < c37_70B83) {
        if (p == &v37_40BE6) {
            k1 = c37_70D64;
            k2 = c37_708B6;
            k3 = c37_70870;
        } else {
            k1 = c37_70D66;
            k2 = c37_708B8;
            k3 = c37_70872;
        }
        v37_410D0 = f_5135C(f_51900(x37_E304, 0x8924) + (x37_E132 >> 4), 0x3840);
        if (eol_test_mode == 2)
            v37_410D0 = v37_410D0 >> 1;
        if (p->f106 == 0x8000)
            p->f106++;
        p->f106 = f_511A6(
            f_51838(f_5114A(p->f102, -p->f106), f_51838(v37_410D0, k2)),
            f_51A04(p->f106, (sint16)v_40101 << 6, k1));
        if (p->f106 == 0x8000)
            p->f106++;
        x37_E350 = f_5114A(p->f102, -p->f106);
        if (x37_E350 != 0)
            x37_E354 = f_51BFE(p->f102, f_51900(x37_E350, k3));
        else
            x37_E354 = p->f102;
        if (p->f10A < x37_E354) {
            p->f10A = p->f108;
            p->f108 = x37_E354;
        }
        p->f10E = p->f10C;
        x37_E354 = f_51BFE(p->f104, p->f108);
        if (x37_E354 != 0)
            p->f10C = f_51822(x37_E354, f_51838(0x8CA2, v37_410D0));
        else
            p->f10C = 0;
        x37_E350 = f_51BFE(p->f108, p->f10A);
        x37_E354 = f_51184(p->f10C, p->f10E);
        if (x37_E350 != 0)
            p->f110 = f_51184(f_51798(x37_E350, x37_E354), p->f110);
        p->f112++;
    } else if (p == &v37_40BE6) {
        b37_FD4A_10 = 1;
        if (p->f110 < c37_700D0) {
            fmon_fault_type = 1;
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT37_138), c37_6D8C6);
                b37_FDBA_10 = fmon_fault_active;
                if (FMON(FLT37_138).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT37_138);
            } else {
                fmon_fault_type = 0;
            }
        } else {
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT37_138), c37_6D8C6);
                b37_FDBA_10 = fmon_fault_active;
                if (FMON(FLT37_138).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT37_138);
            } else {
                fmon_fault_type = 0;
            }
        }
    } else {
        b37_FD4A_11 = 1;
        if (p->f110 < c37_700D0) {
            fmon_fault_type = 1;
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT37_139), c37_6D8DC);
                b37_FDBA_11 = fmon_fault_active;
                if (FMON(FLT37_139).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT37_139);
            } else {
                fmon_fault_type = 0;
            }
        } else {
            if (flag_igk_on) {
                f_2B46E(FMON_REC(FLT37_139), c37_6D8DC);
                b37_FDBA_11 = fmon_fault_active;
                if (FMON(FLT37_139).st & FMON_ST_TESTED)
                    FLT_CLR(v_410E0, FLT37_139);
            } else {
                fmon_fault_type = 0;
            }
        }
    }
}
#endif
