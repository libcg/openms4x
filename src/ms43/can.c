/* can.c - CAN controller: object set-up, message service, bus-off handling */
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

struct cmsg {
    uint16 a;
    uint16 b;
    uint8 *d;
};

struct ent {
    uint8 a0;
    uint8 a1;
    uint8 fl;
    uint8 a3;
    uint16 w4;
    uint16 w6;
};

struct e8 { uint8 st; uint8 b1; uint8 b2; uint8 pad[5]; };

struct t6 { uint16 base; uint16 w2; uint16 w4; };

#define SEL(a, b, c, d, e, m, out) \
        knks_1_6 = a; nl_1___6 = b; knk_ret = c; x_E394 = d; t_seg_cor_1_6 = e; \
        lv_knk_1___6 = (v_40C1E & m) != 0; out = lv_knk_1___6;

/* C167CR on-chip CAN message object, 16 bytes at CAN_OBJ_ADDR + 16 n */
struct can_obj {
    uint16 mcr;
    uint16 uar;
    uint16 lar;
    uint8 mcfg;
    uint8 data[CAN_DATA_LEN];
    uint8 cfg;
};

struct can_def {
    uint8 b0;
    uint8 b1;
    uint8 b2;
    uint8 b3;
};

struct can_msg {
    uint16 id_hi;
    uint16 id_lo;
    uint16 w4;
    struct can_def *def;
};

#define CAN_BTR_SETTING 0x3601  /* BTR fields: BRP 1, SJW 0, TSEG1 6, TSEG2 3 */

struct t12f { void (*fn)(void); uint8 pad[8]; };

extern const struct t12f c_6E556[];
extern const struct t6 c_6E0FE[8];
extern const uint16 c_6CA84, c_6E500[16];
extern const uint8 c_6E58E[CAN_DATA_LEN];
extern bit e_F166_6, e_F18E_6;
extern struct can_msg * v_can_msg_ptr_arr_428C0[CAN_OBJECTS];
extern struct cmsg * v_cmsg_ptr_arr_428C0[15];
extern struct e8 v_4283A[8];
extern uint16 nl_1; /* 430069: 0xE2F8 */
extern uint8 e_F166, e_F18E, v_403A2;

extern void byte_copy(uint8 *dst, const uint8 *src, uint16 n);

/* Service CAN transmit channel ch; return 0 if idle/busy, non-zero on completion. */
uint8 can_ch_tx_service(uint8 ch) /* 430069: 0x46C5A */
{
    struct e8 *p;
    uint16 res;
    uint16 n;
    uint16 a;
    can_cyl_data_select();
    if ((sint16)ch < 8) {
        p = v_4283A + ch;
        if (p->st == 1) {
            a = c_6E0FE[ch].base + (p->b2 << 4);
            n = p->b1 - p->b2 + 1;
            res = n - can_obj_pack_and_send(a, ch, n);
            if (p->b1 < p->b2 + res) {
                p->b2 = 0;
                res = 1;
            } else {
                p->b2 += (uint8)res;
                res = 0;
            }
        } else
            res = 1;
    } else
        res = 1;
    return res;
}

/* can_ch_cur_pend_set (037 f37_4B9CA): flags the selected channel cyl_idx_cur in v_41AEC when can_ch_tx_service reports it idle */
void can_ch_cur_pend_set(void) /* 430069: 0x46D08 */ { if (can_ch_tx_service(cyl_idx_cur) == 0) v_41AEC |= 0x8000 >> cyl_idx_cur; }
void can_ch6_pend_set(void) /* 430069: 0x46D24 */ { if (can_ch_tx_service(6) == 0) v_41AEC |= 0x0200; }

/* can_pend_mask_dispatch (037 f37_4BA4A): service highest-priority pending CAN channel bit in v_41AEC and clear on success */
void can_pend_mask_dispatch(void) /* 430069: 0x46D88 */
{
    if (v_41AEC != 0 && can_ch_tx_service(_prior(v_41AEC)) != 0)
        v_41AEC &= ~(0x8000u >> _prior(v_41AEC));
}

void can_cyl_data_select(void) /* 430069: 0x5E836 */
{
    switch (cyl_idx_cur) {
    case 0: SEL(knks_1, nl_1, iga_knk_by_firing_order, seg_ad_1, x_E1F6, c_6CA84, lv_knk_1) break;
    case 1: SEL(knks_5, nl_5, iga_knk_5, seg_ad_5, x_E1F8, c_6CA86, lv_knk_5) break;
    case 2: SEL(knks_3, nl_3, iga_knk_3, seg_ad_3, x_E1FA, c_6CA88, lv_knk_3) break;
    case 3: SEL(knks_6, nl_6, iga_knk_6, seg_ad_6, x_E1FC, c_6CA8A, lv_knk_6) break;
    case 4: SEL(knks_2, nl_2, iga_knk_2, seg_ad_2, x_E1FE, c_6CA8C, lv_knk_2) break;
    case 5: SEL(knks_4, nl_4, iga_knk_4, seg_ad_4, x_E200, c_6CA8E, lv_knk_4) break;
    }
}

/* Dispatch internal CAN/communication service commands by opcode *p. */
void can_comm_cmd_dispatch(uint8 *p) /* 430069: 0x61B86 */
{
    switch (*p) {
    case 0x11:
        v_42902[0] = 0x16;
        v_42904 = p[2];
        diag_session_fsm(v_42902);
        break;
    case 0x0E:
        v_42902[0] = 0x16;
        v_42904 = 0x50;
        diag_session_fsm(v_42902);
        break;
    case 0x1D:
        v_42900[0] = 0x17;
        msg_service_fsm(v_42900);
        v_428FC[0] = 0x1A;
        can_request(v_428FC);
        break;
    case 0x1E:
        v_42900[0] = 0x18;
        msg_service_fsm(v_42900);
        v_428FC[0] = 0x1B;
        can_request(v_428FC);
        break;
    case 0x1F:
        v_428FC[0] = 0x19;
        can_request(v_428FC);
        break;
    case 0x20:
        v_428FC[0] = 0x1C;
        can_request(v_428FC);
        p[2] = v_428FE;
        break;
    default:
        v_42013++;
        break;
    }
}

void can_reinit(void) /* 430069: 0x61EAC; name inferred */
{
    can_init();
    b_FD6E_10 = 0;
    if (b_FD06_6)
        e_F18E = 0x48;
    else {
        _bfld(CCM4_FF22, CCM_CH3, 0xA000);
        e_F166 = 0x48;
    }
}

void can_init(void) /* 430069: 0x61ECA */
{
    volatile uint16 *reg;
    struct can_obj *o;
    uint8 i;
    auto struct can_msg *m;
    auto struct can_def *d;

    reg = (volatile uint16 *)CAN_CSR_ADDR;
    *reg = CAN_CSR_START;
    if (b_FD06_6) {
        reg = (volatile uint16 *)CAN_BTR_ADDR;
        *reg = CAN_BTR_SETTING;
    } else {
        *(volatile uint8 *)CAN_PCIR_ADDR = 0;
        *(volatile uint8 *)0xEE2F = 0x4A;
        *(volatile uint8 *)0xEE3F = 1;
        *(volatile uint8 *)0xEE4F = 0x14;
    }
    reg = (volatile uint16 *)CAN_GMS_ADDR;
    *reg = CAN_MASK_ALL_HI;
    reg = (volatile uint16 *)CAN_UGML_ADDR;
    *reg = CAN_MASK_ALL_HI;
    reg = (volatile uint16 *)CAN_LGML_ADDR;
    *reg = CAN_MASK_ALL_LO;
    reg = (volatile uint16 *)CAN_UMLM_ADDR;
    *reg = CAN_MASK_ALL_HI;
    reg = (volatile uint16 *)CAN_LMLM_ADDR;
    *reg = CAN_MASK_ALL_LO;
    for (i = 0, o = (struct can_obj *)CAN_OBJ_ADDR; i < CAN_OBJECTS; o++, i++) {
        if ((1 << i) & v_428BE) {
            m = v_can_msg_ptr_arr_428C0[i];
            d = m->def;
            o->mcr = (uint8)(d->b1 >> 1) ? CAN_MCR_TX : CAN_MCR_RX;
            o->uar = m->id_hi;
            o->lar = m->id_lo & CAN_MASK_ALL_LO;
            o->mcfg = ((d->b3 << 2) | ((d->b1 >> 1) << 1) | ((m->id_lo & 0x0100) >> 6)) << 2;
            byte_copy(o->data, c_6E58E, CAN_DATA_LEN);
            x_E654[i] = 0;
        } else {
            o->mcr = CAN_MCR_OFF;
            o->uar = U16_MAX;
            o->lar = U16_MAX;
            o->mcfg = 0;
            byte_copy(o->data, c_6E58E, CAN_DATA_LEN);
        }
    }
    reg = (volatile uint16 *)CAN_CSR_ADDR;
    *reg &= CAN_CSR_RUN;
}

void can_enter_init(uint8 *p) /* 430069: 0x62020 */
{
    uint16 *q;
    q = (uint16 *)CAN_CSR_ADDR;
    *q |= CAN_CSR_CCE | CAN_CSR_INIT;
    p[2] = 0;
}

uint8 can_busoff_check(uint8 *p) /* 430069: 0x6210C */
{
    uint16 *q;
    q = (uint16 *)CAN_CSR_ADDR;
    if (*q & CAN_CSR_BOFF)
        p[2] = 3;
    else
        p[2] = 0;
    return 0;
}

uint8 can_slot_prio_claim(uint16 *p) /* 430069: 0x6212A */
{
    uint8 n;
    n = _prior(*p);
    if (b_FD06_6)
        e_F18E_6 = 0;
    else
        e_F166_6 = 0;
    *p = *p & c_6E500[n];
    if (b_FD06_6)
        e_F18E_6 = 1;
    else
        e_F166_6 = 1;
    return n;
}

uint8 can_slot_desc_fetch(uint16 *p) /* 430069: 0x62162 */
{
    uint8 r;
    v_428AA = 0x10;
    r = can_slot_prio_claim(p + 2);
    v_428AC = v_428C0[r];
    v_428AE = 3;
    msg_service_fsm(&v_428AA);
    if (b_FD06_6)
        b_F18E_6 = 0;
    else
        b_F166_6 = 0;
    if (p[2] == 0)
        ((uint8 *)p)[2] &= 0xFE;
    if (b_FD06_6)
        b_F18E_6 = 1;
    else
        b_F166_6 = 1;
    return 0;
}

uint8 can_msg_entry_tx_load(struct ent *q) /* 430069: 0x621CA */
{
    uint8 k;
    uint8 *d;
    struct cmsg *m;
    if (!b_FD6E_10) {
        b_FD6E_10 = 1;
        v_428B8 = 14;
        can_comm_cmd_dispatch(&v_428B8);
    }
    k = can_slot_prio_claim(&q->w6);
    v_428AA = 15;
    m = v_cmsg_ptr_arr_428C0[k];
    d = m->d;
    v_428AC = (uint16)m;
    v_428AE = (uint8)(d[6] >> 4);
    byte_copy(v_428AF, d + 7, 8);
    if (k != 14)
        msg_service_fsm(&v_428AA);
    if (b_FD06_6)
        b_F18E_6 = 0;
    else
        b_F166_6 = 0;
    if (q->w6 == 0)
        q->fl &= 0xFD;
    if (b_FD06_6)
        b_F18E_6 = 1;
    else
        b_F166_6 = 1;
    return 0;
}

uint8 can_msg_buf_enqueue(uint8 *p) /* 430069: 0x6226A */
{
    v_428B8 = 0x11;
    if (b_FD06_6)
        b_F18E_6 = 0;
    else
        b_F166_6 = 0;
    if (p[2] & 4) {
        v_428BA = 3;
        p[2] &= 0xFB;
    } else if (p[2] & 8) {
        v_428BA = 0;
        p[2] &= 0xF7;
    } else
        v_4200C++;
    if (b_FD06_6)
        b_F18E_6 = 1;
    else
        b_F166_6 = 1;
    can_comm_cmd_dispatch(&v_428B8);
    return 0;
}

void can_v4200e_state_init(void) /* 430069: 0x6250C */
{
    uint8 i;
    for (i = 0; i < 5; i++)
        v_4200E[i] = 0;
    v_428F0 = 0;
}

void can_v4287c_proto_fsm(uint8 *p) /* 430069: 0x62962 */
{
    switch (can_protocol_state) {
    case 0:
        if (p[0] == 0x22 && p[2] == 0x6F) {
            b_FD6E_7 = 0;
            b_FD6E_3 = 1;
            can_protocol_state = 0x20;
        } else
            v_42002++;
        break;
    case 0x20:
        switch (p[0]) {
        case 0x22:
            if (p[2] == 0x6E) {
                b_FD6E_3 = 0;
                can_protocol_state = 0;
            } else if (p[2] == 0x70) {
                b_FD6E_3 = 0;
                can_protocol_state = 0x30;
            } else
                v_42002++;
            break;
        case 0x15:
            c_6E556[p[2]].fn();
            break;
        case 0x14:
            c_6E556[p[2]].fn();
            break;
        case 0x2F:
            switch (p[2]) {
            default:
                v_42002++;
            }
            break;
        case 0x30:
            if (p[2] == 0x96) {
                can_v41b74_msg_send();
                msg_service_fsm(v_u8_arr_41B74);
            } else
                v_42002++;
            break;
        default:
            v_42002++;
        }
        break;
    case 0x30:
        if (p[0] == 0x22) {
            if (p[2] == 0x6E)
                can_protocol_state = 0;
            else if (p[2] == 0x6F) {
                b_FD6E_7 = 0;
                b_FD6E_3 = 1;
                can_v41bb8_buf_clear();
                can_protocol_state = 0x20;
            } else
                v_42002++;
        } else
            v_42002++;
        break;
    default:
        v_42002++;
    }
}

void can_v41bb8_buf_clear(void) /* 430069: 0x62E10 */
{
    uint16 n;
    uint8 *p;
    p = v_41BB8;
    n = 16;
    do {
        p[11] = 3;
        p += 12;
        n--;
    } while (n != 0);
    p = v_41C78;
    n = 8;
    do {
        p[11] = 3;
        p += 12;
        n--;
    } while (n != 0);
    p = v_41CD8;
    n = 1;
    do {
        p[11] = 3;
        p += 12;
        n--;
    } while (n != 0);
}

void can_v41b74_msg_send(void) /* 430069: 0x62E50 */
{
    v_41B74 = 0x26;
    v_41B76 = 1;
    v_41B78 = (uint16)&v_41B98;
    ((uint16 *)&v_41B98)[0] = 0;
    ((uint8 *)&v_41B98)[2] = 1;
    ((uint8 *)&v_41B98)[3] = v_41B8E;
    ((uint8 *)&v_41B98)[4] = ccp_err_code;
    ((uint8 *)&v_41B98)[5] = v_41B90;
    ((uint8 *)&v_41B98)[6] = ccp_tx_payload_b1;
    ((uint8 *)&v_41B98)[7] = v_41B92;
    ((uint8 *)&v_41B98)[8] = v_41B93;
    ((uint8 *)&v_41B98)[9] = v_41B94;
    ((uint8 *)&v_41B98)[10] = v_41B95;
    ((uint8 *)&v_41B98)[11] = 5;
}


/* 0x45C80 - CAN controller reset: latches the current mode from the hardware
 * status word, and when the controller is enabled rearms the per-object state
 * table, reloads the fixed control bytes and records the reset in the event
 * ring. Both programs build from this file. */
void can_i_f8dc_status_check(void) /* 430069: 0x45C80 */
{
    uint16 i;

    if ((i_F8DC & 0x4000) == 0)
        v_40494 = 3;
    else
        v_40494 = 2;

    if (v_40492 != 0) {
        v_40498 = 4;
        for (i = 0; i < 8; i++)
            if (v_4283A[i].st == 3)
                v_4283A[i].st = 1;
        ccp_can_tx_state = 3;
        v_41B8E = 0xFE;
        ccp_err_code = 0x20;
        v_41B90 = 0;
        ccp_tx_payload_b1 = v_41B92 = v_41B93 = v_41B94 = v_41B95 = 0x55;
        task_q_hi_buf[task_q_hi_wr] = TASKQ_CODE_39;
        task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
        if (task_q_hi_wr == task_q_hi_rd) {
            flag_task_q_hi_ovf = 1;
            task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
        }
    }
}

/* can_rx_slot1_process: CAN receive of two status messages. Message 1 (can_xef10_slot_read(1) == 1): fault 77 debounce (b_FDBA_13); without
   the fault, b_FD1C_10, v_406F6/v_406F8, the three 6/7-bit fields of x_E1A5/x_E1A8/x_E1A9 into can_rx_fuel_level..v_40104
   (each held for c_70B3B invalid frames, b_FD24_4..6, any of them b_FD24_3), b_FD20_0 and v_406FC; when no frame
   came, the timeout counter v_4010E (limit c_icl_2_cycnr_max, error type 8) or the request set-up of x_EF22/x_EF26.
   Message 2 the same for fault 78 (b_FDBA_14, v_4010F, c_icl_3_cycnr_max, x_EF32/x_EF36) with the bits of x_E1A3/x_E1A4,
   the signed byte x_E1A6 into tam and the temp_mmv_sub_cat map. Then the v_400FD sequence on v_40107. */
inline bit nzw(uint16 x) { return x != 0; }
extern void can_rx_slot1_timeout_reset(void);
extern void ee_ac_load_comp_calc(void);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern sint8 add_s8_sat_hi(uint16 a, sint16 b);
extern const uint8 c_6D08E[];
#define FDEF_5599C(n)   (c_6D08E + 22 * (n))
/* message 1 word / message 2 signed byte: 430069 0xE1A6 is also the boot loader's ldr_crc_tab (RAM reused after
   start-up), which stays at 0xE1A6 in 430037, so no address map: 430037 names its own address */
#if SW_GEN >= 430055
#define RX_E1A6 x_E1A6
#else
#define RX_E1A6 x37_E19C
#endif
extern volatile uint16 x_vol_u16_EF22, x_vol_u16_EF26, x_vol_u16_EF32, x_vol_u16_EF36;
extern uint8 v_4010E, v_4010F, v_40103, v_40104, v_40114, v_40115, v_40116, v_40108;
extern sint8 tam; /* 430069: 0x40101 */
extern const uint8 c_abc_inc_tout_icl_2; /* 430069: 0x70A6C */
extern const uint8 c_abc_max_tout_icl_2; /* 430069: 0x70AB7 */
extern const uint8 c_abc_inc_tout_icl_3; /* 430069: 0x70A6D */
extern const uint8 c_abc_max_tout_icl_3; /* 430069: 0x70AB8 */
extern const uint8 c_icl_2_cycnr_max; /* 430069: 0x70B96 */
extern const uint8 c_icl_3_cycnr_max; /* 430069: 0x70B97 */
extern const uint8 c_tout_efp_crash; /* 430069: 0x70D60 */
extern const uint8 c_70B3B;
extern bit b_FD22_9, b_FD22_10, b_FD24_4, b_FD24_5, b_FD24_6, flag_ac_req, flag_afterrun_req;
/* Process incoming CAN slot 1 frame and update engine/vehicle RX flags. */
void can_rx_slot1_process(void) /* 430069: 0x5599C */
{
    uint8 t;
    if (b_FD9C_1) {
        if (can_xef10_slot_read(1) == 1) {
            v_4010E = 0;
            if (b_FD22_3) {
                FLT_REPORT4(FLT_077, FDEF_5599C(FLT_077), c_abc_inc_tout_icl_2, c_abc_max_tout_icl_2, b_FDBA_13)
            }
            if (b_FDBA_13)
                can_rx_slot1_timeout_reset();
            else {
                b_FD1C_10 = nzw((uint16)(x_E1A5 & 0x80) >> 7);
                v_406F6 = RX_E1A6;
                if (!lv_t_rel_can_rec)
                    v_406F8 = v_406F6;
                lv_t_rel_can_rec = 1;
#if SW_GEN >= 430066
                if (flag_igk_on) {
                    if ((x_E1A5 & 0x7F) != 0x7F) {
                        can_rx_fuel_level = x_E1A5 & 0x7F;
                        v_40114 = 0;
                        b_FD24_4 = 0;
                    } else if (v_40114 >= c_70B3B) {
                        can_rx_fuel_level &= 0x80;
                        b_FD24_4 = 1;
                    } else
                        v_40114++;
                    if ((uint8)(x_E1A8 & 0x3F) != 0x3F) {
                        v_40103 = x_E1A8 & 0x3F;
                        v_40115 = 0;
                        b_FD24_5 = 0;
                    } else if (v_40115 >= c_70B3B) {
                        v_40103 = 0;
                        b_FD24_5 = 1;
                    } else
                        v_40115++;
                    if ((uint8)(((uint8)(x_E1A9 & 0x0F) << 2) + ((uint8)(x_E1A8 & 0xC0) >> 6)) != 0x3F) {
                        v_40104 = ((uint8)(x_E1A9 & 0x0F) << 2) + ((uint8)(x_E1A8 & 0xC0) >> 6);
                        v_40116 = 0;
                        b_FD24_6 = 0;
                    } else if (v_40116 >= c_70B3B) {
                        v_40104 = 0;
                        b_FD24_6 = 1;
                    } else
                        v_40116++;
                    if (!b_FD24_4 && !b_FD24_5 && !b_FD24_6)
                        b_FD24_3 = 0;
                    else
                        b_FD24_3 = 1;
                }
#else
                can_rx_fuel_level = x_E1A5 & 0x7F;
                if (can_rx_fuel_level == 0x7F)
                    b_FD24_4 = 1;
                else
                    b_FD24_4 = 0;
#endif
                b_FD20_0 = 1;
                v_406FC = x_E1A3 + (x_E1A4 << 8);
            }
        } else if (b_FD22_9 && x_vol_u16_EF22 == 0x60C2) {
            if (b_FD22_3) {
                v_4010E++;
                if (v_4010E == c_icl_2_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_REPORT4(FLT_077, FDEF_5599C(FLT_077), c_abc_inc_tout_icl_2, c_abc_max_tout_icl_2, b_FDBA_13)
                    v_4010E = 0;
                    if (b_FDBA_13)
                        can_rx_slot1_timeout_reset();
                }
            } else
                v_4010E = 0;
        } else {
            x_vol_u16_EF22 = 0x60C2;
            x_vol_u16_EF26 &= 0xFF00;
            x_vol_u16_EF26 |= 0x0080;
            if (main_loop_tick >= 0x0D)
                b_FD22_9 = 1;
        }
        if (can_xef10_slot_read(2) == 2) {
            v_4010F = 0;
            if (b_FD22_3) {
                FLT_REPORT4(FLT_078, FDEF_5599C(FLT_078), c_abc_inc_tout_icl_3, c_abc_max_tout_icl_3, b_FDBA_14)
            }
            if (b_FDBA_14)
                ee_ac_load_comp_calc();
            else {
                i_vol_u16_FDAE = x_E1A3;
                tq_accin_can = (uint8)i_vol_u16_FDAE & 0x1F;
                if (scratch_bit5)
                    b_FD1C_14 = 1;
                else
                    b_FD1C_14 = 0;
                lv_accin = b_FDAE_6;
                flag_ac_req = b_FDAE_7;
                if (!cfg_can_egs_present && flag_ac_req)
                    cfg_can_egs_present = 1;
                i_vol_u16_FDAE = x_E1A4;
#if SW_GEN < 430055
                if (scratch_bit0)
                    flag_idle_heat_req = 1;
                else
                    flag_idle_heat_req = 0;
#endif
                t = (uint8)RX_E1A6;
#if SW_GEN >= 430066
                if (t == 0xFF || b_FDC4_13)
#else
                if (t == 0xFF)
#endif
                    can_rx_slot1_valid = 1;
                else {
                    can_rx_slot1_valid = 0;
                    lv_tam_rec = 1;
                    if ((sint8)t < 0)
                        tam = 0x80 - t;
                    else
                        tam = t;
                }
                i_vol_u16_FDAE = x_E1A4;
#if SW_GEN >= 430055
                if (c_conf_cru_main_swi == 0) {
                    if (cfg_can_egs_present) {
                        if (scratch_bit0)
                            goto hot;
                        flag_idle_heat_req = 0;
                    } else if (tam < c_tam_n_sp_add_heat)
                        flag_idle_heat_req = 1;
                    else if (add_s8_sat_hi(c_tam_hys, c_tam_n_sp_add_heat) < tam)
                        flag_idle_heat_req = 0;
                    goto ok;
hot:
                    flag_idle_heat_req = 1;
                }
ok:
#else
                if (cfg_can_egs_present) {
                    if (scratch_bit0)
                        flag_idle_heat_req = 1;
                    else
                        flag_idle_heat_req = 0;
                } else if (tam < c_tam_n_sp_add_heat)
                    flag_idle_heat_req = 1;
                else if (add_s8_sat_hi(c_tam_hys, c_tam_n_sp_add_heat) < tam)
                    flag_idle_heat_req = 0;
#endif
                if (scratch_bit2)
                    b_FD1E_5 = 1;
                else
                    b_FD1E_5 = 0;
                n_ecf = (x_E1A4 & 0xF0) >> 4;
                if (!b_FD24_7) {
                    tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
                    tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(tam + 0x80));
                    temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
                    if (sub_u8_sat(tco_start_ee_snap, c_tco_hys_cat) <= tco && sub_u8_sat(toil_stop, c_toil_hys_cat) <= v_40434 &&
                        km_ctr_ee_flags > temp_mmv_sub_cat)
                        temp_mmv_sub_cat = km_ctr_ee_flags;
                }
                v_40107 = (x_E1A8 & 0x18) >> 3;
            }
        } else if (b_FD22_10 && x_vol_u16_EF32 == 0xA0C2) {
            if (b_FD22_3) {
                v_4010F++;
                if (v_4010F == c_icl_3_cycnr_max) {
                    fmon_fault_type = 8;
                    FLT_REPORT4(FLT_078, FDEF_5599C(FLT_078), c_abc_inc_tout_icl_3, c_abc_max_tout_icl_3, b_FDBA_14)
                    v_4010F = 0;
                    if (b_FDBA_14)
                        ee_ac_load_comp_calc();
                }
            } else
                v_4010F = 0;
        } else {
            x_vol_u16_EF32 = 0xA0C2;
            x_vol_u16_EF36 &= 0xFF00;
            x_vol_u16_EF36 |= 0x0050;
            if (main_loop_tick >= 0x0D)
                b_FD22_10 = 1;
        }
        switch (v_400FD) {
        case 0:
            if (v_40108 == 0 && v_40107 == 1 && c_tout_efp_crash > 0) {
                v_400FD = 1;
                v_4010A = c_tout_efp_crash - 1;
            }
            break;
        case 1:
            if (v_40108 == 1 && v_40107 == 3) {
                v_401AF |= 8;
                if (v_401AF == 0) {
                    flag_afterrun_req = 1;
                    if (!flag_ds2_relay_ovr)
                        flag_afterrun_out = 1;
                } else {
                    flag_afterrun_req = 0;
                    if (!flag_ds2_relay_ovr)
                        flag_afterrun_out = 0;
                }
                v_400FD = 2;
            } else if (v_4010A != 0 && v_40107 == 1)
                v_4010A--;
            else {
                v_4010A = 0;
                v_400FD = 0;
            }
            break;
        case 2:
            break;
        default:
            v_400FD = 0;
        }
        v_40108 = v_40107;
    } else {
        can_rx_slot1_timeout_reset();
        ee_ac_load_comp_calc();
    }
    x_E40A = 2;
}

/* can_rx_slot1_timeout_reset (037 f37_1E312): resets the can_rx_slot1_process receive state (timeout): fault flag b_FD1C_10, v_406F6, and the
 * "field valid" flags (069 also clears the three fields) */
void can_rx_slot1_timeout_reset(void) /* 430069: 0x55E74 */
{
    b_FD1C_10 = 1;
    v_406F6 = 0;
    lv_t_rel_can_rec = 0;
#if SW_GEN >= 430066
    can_rx_fuel_level &= 0x80;
    b_FD24_4 = 1;
    v_40103 = 0;
    b_FD24_5 = 1;
    v_40104 = 0;
    b_FD24_6 = 1;
    b_FD24_3 = 1;
#else
    b_FD24_4 = 1;
#endif
}
