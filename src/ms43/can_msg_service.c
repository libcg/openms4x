/* can_msg_service.c - CAN controller: object set-up, message service, bus-off handling (continued).
   Its own translation unit because it calls can_obj_pack_and_send through a different prototype than can.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "adc.h"
#include "bankst.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"

struct tgt { uint8 b0; uint8 b1; uint8 b2; uint8 b3; uint8 pad[8]; uint16 w12; uint16 w14; };

struct ref6 { uint8 n; uint8 pad[3]; uint32 l4; };

struct ref { uint8 pad[6]; struct ref6 *p6; };

struct ma { uint8 cmd; uint8 b1; uint8 b2; uint8 b3; struct tgt *t4; };

struct mb { uint8 cmd; uint8 b1; struct ref *r2; uint8 b4; uint8 d5[1]; };

struct t12 { uint16 *p0; uint8 pad[10]; };

struct buf10 { uint8 n; uint8 d[9]; };

#define MA ((struct ma *)p)

#define MB ((struct mb *)p)

struct can_obj {
    uint16 mcr;
    uint16 uar;
    uint16 lar;
    uint8 mcfg;
    uint8 data[8];
    uint8 cfg;
};

struct hdr {
    uint16 a0;
    uint16 a2;
    struct can_obj *obj;
    uint16 a6;
    uint16 *list;
};

struct qn {
    uint16 a0;
    struct hdr *h;
    uint16 a4;
    uint16 w6;
};

extern const struct t12 c_6E55C[];
extern const uint16 c_6E128;
extern struct buf10 v_428F2[];
extern struct tgt * v_428E4;
extern uint16 * v_428E0;
extern uint8 v_4200E[];

extern uint8 can_obj_pack_and_send(uint16 a, uint16 b, uint16 c);
extern uint8 can_request(uint8 *m);
extern void byte_copy(uint8 *dst, const uint8 *src, uint16 n);

/* Poll CAN transmit descriptor table v_42872 and dispatch object updates. */
void can_tx_service_poll(void) /* 430069: 0x46D38 */
{
    uint8 *p;
    uint16 n;
    p = v_42872;
    if (p[0] == 1) {
        n = c_6E128 + ((uint16)p[2] << 4);
        can_obj_pack_and_send(n, 7, 1);
        if ((sint16)p[1] < (sint16)(p[2] + 1))
            p[2] = 0;
        else
            p[2]++;
    }
}

/* msg_service_fsm: message service state machine */
uint8 msg_service_fsm(uint8 *p) /* 430069: 0x61C5E; name inferred */
{
    uint8 res;
    uint16 i;
    res = 0;
    switch (v_428F0) {
    case 0:
        if (*p == 0x17)
            v_428F0 = 0x20;
        else
            v_4200D++;
        break;
    case 0x20:
        switch (*p) {
        case 0x18:
            can_v4200e_state_init();
            break;
        case 0x26:
            v_428DE[0] = 0x13;
            v_428E0 = c_6E55C[MA->b2].p0;
            v_428E2 = MA->b3;
            v_428E4 = MA->t4;
            if (MA->t4->b2 == 1) {
                MA->t4->w12 = v_428E0[0];
                MA->t4->w14 = v_428E0[1];
            }
            res = can_request(v_428DE);
            break;
        case 0x27:
            i = MA->b2;
            v_4200E[i] = 4;
            v_428DE[0] = 0x12;
            v_428E0 = c_6E55C[i].p0;
            v_428E2 = MA->b3;
            byte_copy(v_428E3, p + 4, MA->b3);
            res = can_request(v_428DE);
            break;
        case 0x28:
            i = MA->b2;
            if (v_4200E[i] != 0) {
                v_4200E[i] = 2;
                MA->b3 = v_428F2[i].n;
                byte_copy(p + 4, v_428F2[i].d, v_428F2[i].n);
            } else
                v_4200D++;
            break;
        case 0x29:
            MA->b3 = v_4200E[MA->b2];
            break;
        case 0x10:
            i = MB->r2->p6->n;
            v_4200E[i] = MB->b4;
            if (MB->r2->p6->l4 != 0) {
                v_428EC[0] = 0x15;
                v_428EE = i;
                can_v4287c_proto_fsm(v_428EC);
            }
            break;
        case 0x0F:
            i = MB->r2->p6->n;
            v_428F2[i].n = MB->b4;
            byte_copy(v_428F2[i].d, MB->d5, v_428F2[i].n);
            v_4200E[i] = 1;
            if (MB->r2->p6->l4 != 0) {
                v_428EC[0] = 0x14;
                v_428EE = i;
                can_v4287c_proto_fsm(v_428EC);
            }
            break;
        default:
            v_4200D++;
            break;
        }
        break;
    default:
        v_4200D++;
        break;
    }
    return res;
}

uint8 can_obj_config(struct qn *q) /* 430069: 0x62064; name inferred */
{
    uint16 *p;
    struct can_obj *m;
    if (b_FD06_6)
        b_F18E_6 = 0;
    else
        b_F166_6 = 0;
    p = q->h->list;
    if (*p) {
        while (*p) {
            if (*p == q->w6)
                break;
            p = (uint16 *)*p;
        }
        *p = q->w6;
        if (b_FD06_6)
            b_F18E_6 = 1;
        else
            b_F166_6 = 1;
    } else {
        *p = q->w6;
        if (b_FD06_6)
            b_F18E_6 = 1;
        else
            b_F166_6 = 1;
        m = q->h->obj;
        m->mcr = 0xFAFF;
        p = (uint16 *)q->w6;
        byte_copy(m->data, (uint8 *)p + 3, 8);
        if (((uint8 *)p)[2] == 1) {
            m->uar = p[6];
            m->lar = p[7];
        }
        m->mcr = 0xE7FF;
    }
    return 0;
}

extern uint8 v_428A6, v_428A8, v_42892, v_42894;
extern uint16 i_F8DC;
extern bit b_FD6E_1;
extern void f_6258C(uint8 *p), can_comm_cmd_dispatch(uint8 *p), can_v4287c_proto_fsm(uint8 *p), f_62FAE(void);
/* fn_62aaa.c - two periodic start-up-phase countdown timers. While the phase
 * bit is set, each counts its byte down by one per call; on reaching zero it
 * seeds a small message buffer and hands it to the matching send helper. Both
 * programs build from this file; per-version addresses come from the shared
 * version map. */
void can_startup_timer_2f(void) /* 430069: 0x62AAA; name inferred */
{
    if (!b_FD6E_2) return;
    if (v_42003 != 0) {
        v_42003 = v_42003 - 1;
    } else {
        v_428A6 = 0x2F;
        v_428A8 = 0x8C;
        f_6258C(&v_428A6);
    }
}

void can_startup_timer_1f(void) /* 430069: 0x62AD6; name inferred */
{
    if (!b_FD6E_4) return;
    if (v_42880 == 0) {
        b_FD6E_4 = 0;
        v_41B80 = 0x1F;
        can_comm_cmd_dispatch(&v_41B80);
    } else {
        v_42880--;
    }
}

void can_send_msg_30(void) /* 430069: 0x62C42; name inferred */
{
	v_42892 = 0x30;
	v_42894 = 0x96;
	can_v4287c_proto_fsm(&v_42892);
}

/* can_clear_phase_check - drop a status bit, then run f_62FAE unless the flagged bit of a
 * hardware word is set. Both programs build from this file. */
void can_clear_phase_check(void) /* 430069: 0x62EBA; name inferred */
{
    b_FD6E_1 = 0;
    if (!(i_F8DC & 0x4000)) f_62FAE();
}


extern uint8 x_E436;
extern void f_622E0(uint8 *p);


void can_service_e436_step(void) /* 430069: 0x61B7C; name inferred */
{
	f_622E0(&x_E436);
}
