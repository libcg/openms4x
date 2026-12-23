/* can_objects.c - CAN controller: object set-up, message service, bus-off handling (continued).
   Its own translation unit because it calls byte_copy through a different prototype than can.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "calobj.h"
#include "e4bc.h"
#include "faults.h"
#include "fmemrec.h"
#include "globals.h"
#include "protos.h"

struct b62 { uint8 pad0[4]; uint16 *q; };

struct a62 { uint8 pad0[2]; struct b62 *b; uint8 pad1; uint8 d[8]; };

/* parameters kept in their home slots when R9..R6 are full */
struct node { struct node *next; uint8 f2; uint8 b[8]; uint8 st; };

struct ent { struct node *p; uint8 n; uint8 c; uint8 d; uint8 pad; };

struct srcd { uint8 a; uint8 id; uint8 *ptr[7]; };

extern const struct ent c_6E59C[];
extern uint8 v_41B74;

extern void byte_copy(uint8 *d, uint8 *s, uint16 n);

/* can_obj_load (frame header 0xFAFF, copy 8 bytes, header 0xE7FF; calls byte_copy) */
uint8 can_obj_load(struct a62 *p) /* 430069: 0x62034; name inferred */
{
    uint16 *q;
    q = p->b->q;
    *q = 0xFAFF;
    byte_copy((uint8 *)q + 7, p->d, 8);
    *q = 0xE7FF;
    return 0;
}

/* bit-logic (BCMP/BOR) functions */
uint8 can_request(uint8 *p) /* 430069: 0x622E0; name inferred */
{
    uint8 r;
    uint8 c;
    uint8 k;
    c = k = *p;
    if (k == 0) {
        if (p[2] & 0x04)
            c = 12;
        if (p[2] & 0x02)
            c = 10;
        if (p[2] & 0x01)
            c = 11;
        if (p[2] & 0x08)
            c = 13;
    }
    switch (v_428BC) {
    case 0:
        if (c == 0x1A) {
            v_428BC = 0x20;
            can_reinit();
        } else
            v_4200C++;
        break;
    case 0x20:
        switch (c) {
        case 0x1B:
            v_428BC = 0;
            can_enter_init(p);
            break;
        case 0x12:
            r = can_obj_load(p);
            break;
        case 0x13:
            r = can_obj_config(p);
            break;
        case 0x1C:
            r = can_busoff_check(p);
            break;
        case 0x0B:
            r = can_slot_desc_fetch(p);
            break;
        case 0x0A:
            r = can_msg_entry_tx_load(p);
            break;
        case 0x0C:
            v_428BC = 0x30;
            r = can_msg_buf_enqueue(p);
            break;
        case 0x0D:
            if (b_FD06_6)
                b_F18E_6 = 0;
            else
                b_F166_6 = 0;
            p[2] &= 0xF7;
            if (b_FD06_6)
                b_F18E_6 = 1;
            else
                b_F166_6 = 1;
            break;
        default:
            v_4200C++;
            break;
        }
        break;
    case 0x30:
        switch (c) {
        case 0x1B:
            v_428BC = 0;
            can_enter_init(p);
            break;
        case 0x19:
            can_init();
            break;
        case 0x1C:
            r = can_busoff_check(p);
            break;
        case 0x0D:
            v_428BC = 0x20;
            r = can_msg_buf_enqueue(p);
            break;
        case 0x0C:
            if (b_FD06_6)
                b_F18E_6 = 0;
            else
                b_F166_6 = 0;
            p[2] &= 0xFB;
            if (b_FD06_6)
                b_F18E_6 = 1;
            else
                b_F166_6 = 1;
            break;
        default:
            v_4200C++;
            break;
        }
        break;
    default:
        v_4200C++;
        break;
    }
    if (k == 0 && p[2]) {
        b_FDF2_12 |= b_FDEE_12;
        b_FDEE_12 = b_FDF0_12;
    }
    return r;
}

/* Pack CAN object descriptor payload and enqueue via msg_service_fsm. */
uint8 can_obj_pack_and_send(struct srcd *p, uint16 idx, uint16 cnt) /* 430069: 0x62C5C */
{
    auto struct node *q;
    register uint8 *d;
    register uint8 **s8;
    register struct node *e;
    register uint8 n;

    if (b_FD6E_3) {
        q = c_6E59C[idx].p;
        n = c_6E59C[idx].n;
        while (n != 0) {
            if (q->st == 3) {
                e = q;
                break;
            }
            n--;
            q++;
        }
        if (n != 0) {
            v_41B74 = 0x26;
            v_41B76 = c_6E59C[idx].c;
            v_41B78 = (uint16)q;
            while (n != 0 && cnt != 0) {
                if (e->st == 3) {
                    e->f2 = 0;
                    e->st = 5;
                    d = e->b;
                    s8 = p->ptr;
                    *d = p->id;
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    d++;
                    *d = *(*s8++);
                    q->next = e;
                    q = e;
                    p++;
                    cnt--;
                }
                e++;
                n--;
            }
            q->next = 0;
            n = c_6E59C[idx].d;
            if (cnt != 0 && n != 0)
                q->f2 |= 0x80;
            msg_service_fsm(&v_41B74);
        }
        if (cnt != 0 && n == 0) {
            ((uint16 *)&v_41BA8)[0] = 0;
            ((uint8 *)&v_41BA8)[2] = 1;
            ((uint8 *)&v_41BA8)[3] = 0xFE;
            ((uint8 *)&v_41BA8)[4] = 1;
            ((uint8 *)&v_41BA8)[5] = 0;
            ((uint8 *)&v_41BA8)[6] = p->id;
            ((uint8 *)&v_41BA8)[7] = 0x44;
            ((uint8 *)&v_41BA8)[8] = 0x45;
            ((uint8 *)&v_41BA8)[9] = 0x41;
            ((uint8 *)&v_41BA8)[10] = 0x44;
            ((uint8 *)&v_41BA8)[11] = 5;
            v_41B74 = 0x26;
            v_41B76 = 1;
            v_41B78 = (uint16)&v_41BA8;
            msg_service_fsm(&v_41B74);
        }
    }
    return (uint8)cnt;
}
