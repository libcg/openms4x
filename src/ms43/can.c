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
        i_FB6F = a; x_E398 = b; knk_ret = c; x_E394 = d; x_E396 = e; \
        b_FD6A_14 = (v_40C1E & m) != 0; out = b_FD6A_14;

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
extern const uint16 c_6CA84, c_6CA86, c_6CA88, c_6CA8A, c_6CA8C, c_6CA8E, c_6E500[16];
extern const uint8 c_6E58E[CAN_DATA_LEN];
extern bit e_F166_6, e_F18E_6;
extern struct can_msg * v_can_msg_ptr_arr_428C0[CAN_OBJECTS];
extern struct cmsg * v_cmsg_ptr_arr_428C0[15];
extern struct e8 v_4283A[8];
extern uint16 x_E2F8, x_E2FA, x_E300, CCM4_FF22, v_428C0[];
extern uint8 e_F166, e_F18E, v_403A2, v_41B74, v_u8_arr_41B74[], v_4200E[5];

extern void byte_copy(uint8 *dst, const uint8 *src, uint16 n);
extern uint8 can_obj_pack_and_send(uint16 p, uint16 idx, uint16 cnt);
extern uint8 can_request(uint8 *m);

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
#pragma c166cc liveness on
void can_pend_mask_dispatch(void) /* 430069: 0x46D88 */
{
    if (v_41AEC != 0 && can_ch_tx_service(_prior(v_41AEC)) != 0)
        v_41AEC &= ~(0x8000u >> _prior(v_41AEC));
}
#pragma c166cc liveness off

#pragma c166cc swtab 6E232
void can_cyl_data_select(void) /* 430069: 0x5E836 */
{
    switch (cyl_idx_cur) {
    case 0: SEL(i_FC39, x_E2F8, v_403A2, x_E236, x_E1F6, c_6CA84, b_FD6A_15) break;
    case 1: SEL(i_FC3A, x_E2FA, v_403A3, x_E238, x_E1F8, c_6CA86, b_FD6C_0) break;
    case 2: SEL(i_FC3B, x_E2FC, v_403A4, x_E23A, x_E1FA, c_6CA88, b_FD6C_1) break;
    case 3: SEL(i_FC3C, x_E2FE, v_403A5, x_E23C, x_E1FC, c_6CA8A, b_FD6C_2) break;
    case 4: SEL(i_FC3D, x_E300, v_403A6, x_E23E, x_E1FE, c_6CA8C, b_FD6C_3) break;
    case 5: SEL(i_FC3E, x_E302, v_403A7, x_E240, x_E200, c_6CA8E, b_FD6C_4) break;
    }
}

#pragma c166cc swtab off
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
    switch (v_4287C) {
    case 0:
        if (p[0] == 0x22 && p[2] == 0x6F) {
            b_FD6E_7 = 0;
            b_FD6E_3 = 1;
            v_4287C = 0x20;
        } else
            v_42002++;
        break;
    case 0x20:
        switch (p[0]) {
        case 0x22:
            if (p[2] == 0x6E) {
                b_FD6E_3 = 0;
                v_4287C = 0;
            } else if (p[2] == 0x70) {
                b_FD6E_3 = 0;
                v_4287C = 0x30;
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
                v_4287C = 0;
            else if (p[2] == 0x6F) {
                b_FD6E_7 = 0;
                b_FD6E_3 = 1;
                can_v41bb8_buf_clear();
                v_4287C = 0x20;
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

extern uint16 i_F8DC;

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
        task_q_hi_buf[task_q_hi_wr] = VSEL(0x39, 0x3A);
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
   came, the timeout counter v_4010E (limit c_70B96, error type 8) or the request set-up of x_EF22/x_EF26.
   Message 2 the same for fault 78 (b_FDBA_14, v_4010F, c_70B97, x_EF32/x_EF36) with the bits of x_E1A3/x_E1A4,
   the signed byte x_E1A6 into v_40101 and the temp_mmv_sub_cat map. Then the v_400FD sequence on v_40107. */
inline bit nzw(uint16 x) { return x != 0; }
extern uint8 can_xef10_slot_read(uint8 n);
extern void can_rx_slot1_timeout_reset(void);
extern void ee_ac_load_comp_calc(void);
extern void tab_axis_y_u8(uint32 p, uint16 v);
extern uint8 sub_u8_sat(uint16 a, uint16 b);
extern sint8 add_s8_sat_hi(uint16 a, sint16 b);
extern const uint8 c_6D08E[];
#define FDEF_5599C(n)   (c_6D08E + 22 * (n))
extern uint8 x_E1A3, x_E1A4, x_E1A5, x_E1A8, x_E1A9;
/* message 1 word / message 2 signed byte: 430069 0xE1A6 is also the boot loader's ldr_crc_tab (RAM reused after
   start-up), which stays at 0xE1A6 in 430037, so no address map: 430037 names its own address */
#if SW_VERSION == 430069
extern uint16 x_E1A6;
#define RX_E1A6 x_E1A6
#else
extern uint16 x37_E19C;
#define RX_E1A6 x37_E19C
#endif
extern volatile uint16 x_vol_u16_EF22, x_vol_u16_EF26, x_vol_u16_EF32, x_vol_u16_EF36;
extern volatile uint16 i_vol_u16_FDAE;
extern uint8 v_4010E, v_4010F, can_rx_fuel_level, v_40103, v_40104, v_40114, v_40115, v_40116, v_401EB, v_4011D, v_40107,
    v_40108, v_400FD, v_4010A, v_401AF, km_ctr_ee_flags;
extern sint8 v_40101;
extern const uint8 c_70A6C, c_70AB7, c_70A6D, c_70AB8, c_70B3B, c_70B96, c_70B97, c_70B1B, c_70CD2, c_70CEC, c_70D54,
    c_70D60;
extern const sint8 c_70E3B;
extern bit b_FD9C_1, b_FD22_3, b_FD22_9, b_FD22_10, b_FDBA_13, b_FDBA_14, b_FD1C_10, b_FD1C_12, b_FD1C_14, b_FD1E_5,
    b_FD1E_6, b_FD1E_8, b_FD1E_10, b_FD20_0, b_FD24_3, b_FD24_4, b_FD24_5, b_FD24_6, b_FD24_7, b_FD9C_4, flag_ac_req,
    b_FD9C_7, b_FDAE_6, b_FDAE_7, b_FDC4_13, flag_afterrun_req, flag_afterrun_out, flag_ds2_relay_ovr;
/* Process incoming CAN slot 1 frame and update engine/vehicle RX flags. */
void can_rx_slot1_process(void) /* 430069: 0x5599C */
{
    uint8 t;
    if (b_FD9C_1) {
        if (can_xef10_slot_read(1) == 1) {
            v_4010E = 0;
            if (b_FD22_3) {
                FLT_REPORT4(FLT_077, FDEF_5599C(FLT_077), c_70A6C, c_70AB7, b_FDBA_13)
            }
            if (b_FDBA_13)
                can_rx_slot1_timeout_reset();
            else {
                b_FD1C_10 = nzw((uint16)(x_E1A5 & 0x80) >> 7);
                v_406F6 = RX_E1A6;
                if (!b_FD1E_8)
                    v_406F8 = v_406F6;
                b_FD1E_8 = 1;
#if SW_VERSION == 430069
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
                if (v_4010E == c_70B96) {
                    fmon_fault_type = 8;
                    FLT_REPORT4(FLT_077, FDEF_5599C(FLT_077), c_70A6C, c_70AB7, b_FDBA_13)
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
                FLT_REPORT4(FLT_078, FDEF_5599C(FLT_078), c_70A6D, c_70AB8, b_FDBA_14)
            }
            if (b_FDBA_14)
                ee_ac_load_comp_calc();
            else {
                i_vol_u16_FDAE = x_E1A3;
                v_401EB = (uint8)i_vol_u16_FDAE & 0x1F;
                if (scratch_bit5)
                    b_FD1C_14 = 1;
                else
                    b_FD1C_14 = 0;
                b_FD9C_7 = b_FDAE_6;
                flag_ac_req = b_FDAE_7;
                if (!cfg_can_egs_present && flag_ac_req)
                    cfg_can_egs_present = 1;
                i_vol_u16_FDAE = x_E1A4;
#if SW_VERSION != 430069
                if (scratch_bit0)
                    flag_idle_heat_req = 1;
                else
                    flag_idle_heat_req = 0;
#endif
                t = (uint8)RX_E1A6;
#if SW_VERSION == 430069
                if (t == 0xFF || b_FDC4_13)
#else
                if (t == 0xFF)
#endif
                    can_rx_slot1_valid = 1;
                else {
                    can_rx_slot1_valid = 0;
                    b_FD1E_10 = 1;
                    if ((sint8)t < 0)
                        v_40101 = 0x80 - t;
                    else
                        v_40101 = t;
                }
                i_vol_u16_FDAE = x_E1A4;
#if SW_VERSION == 430069
                if (c_70B1B == 0) {
                    if (cfg_can_egs_present) {
                        if (scratch_bit0)
                            goto hot;
                        flag_idle_heat_req = 0;
                    } else if (v_40101 < c_70E3B)
                        flag_idle_heat_req = 1;
                    else if (add_s8_sat_hi(c_70CD2, c_70E3B) < v_40101)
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
                } else if (v_40101 < c_70E3B)
                    flag_idle_heat_req = 1;
                else if (add_s8_sat_hi(c_70CD2, c_70E3B) < v_40101)
                    flag_idle_heat_req = 0;
#endif
                if (scratch_bit2)
                    b_FD1E_5 = 1;
                else
                    b_FD1E_5 = 0;
                v_4011D = (x_E1A4 & 0xF0) >> 4;
                if (!b_FD24_7) {
                    tab_axis_x_u8(ldp_tco__temp_sub_ecf_ini, tco);
                    tab_axis_y_u8(ldp_tam__temp_sub_ecf_ini, (uint8)(v_40101 + 0x80));
                    temp_mmv_sub_cat = tab_map_u8(ip_temp_sub_ecf_ini__tco__tam);
                    if (sub_u8_sat(tco_start_ee_snap, c_70CEC) <= tco && sub_u8_sat(v_4043C, c_70D54) <= v_40434 &&
                        km_ctr_ee_flags > temp_mmv_sub_cat)
                        temp_mmv_sub_cat = km_ctr_ee_flags;
                }
                v_40107 = (x_E1A8 & 0x18) >> 3;
            }
        } else if (b_FD22_10 && x_vol_u16_EF32 == 0xA0C2) {
            if (b_FD22_3) {
                v_4010F++;
                if (v_4010F == c_70B97) {
                    fmon_fault_type = 8;
                    FLT_REPORT4(FLT_078, FDEF_5599C(FLT_078), c_70A6D, c_70AB8, b_FDBA_14)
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
            if (v_40108 == 0 && v_40107 == 1 && c_70D60 > 0) {
                v_400FD = 1;
                v_4010A = c_70D60 - 1;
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
    b_FD1E_8 = 0;
#if SW_VERSION == 430069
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
