/* sess.h: the network session state machine diag_session_fsm (state v_4287E), its message codes and node states.
   Names describe what the code does with each value; the bus protocol itself is not identified. */
#ifndef SESS_H
#define SESS_H

/* v_4287E */
#define SESS_IDLE       0x00    /* reset (sess_idle) or after MSG_STOP (sess_tx_stop); waits for MSG_START */
#define SESS_STARTED    0x10    /* MSG_START seen: node table cleared (ds2_node_table_reset), b_FD6E_2 set */
#define SESS_ACTIVE     0x20    /* a node or the controller acknowledged: b_FD6E_5 set */
#define SESS_HELD       0x30    /* MSG_CTL sub-code CTL_HOLD (sess_tx_hold); MSG_CTL CTL_RESUME returns to STARTED/ACTIVE */

/* m[0]: message type */
#define MSG_CTL         0x16    /* control: sub-code in m[2] */
#define MSG_NODE        0x2A    /* node status: node in m[2], status in m[3] */
#define MSG_START       0x2C
#define MSG_STOP        0x2D    /* sess_tx_stop: back to SESS_IDLE */
#define MSG_ACK         0x2F    /* acknowledged when m[2] == ACK_OK */

/* m[2] of MSG_CTL / MSG_ACK */
#define CTL_RESUME      0x00
#define CTL_HOLD        0x03
#define CTL_ACTIVATE    0x50
#define ACK_OK          0x8C

/* node status: m[3] of MSG_NODE, kept per node in v_42004[] and for this unit (m[2] == c_6E598) in v_42006 */
#define NODE_UNKNOWN    0xFF    /* ds2_node_table_reset clears the node table to this */
#define NODE_ACTIVE         0x64
#define NODE_REQ        0x65    /* first time: ds2_retry_ctr_inc_sat on the node's v_42008 entry */
#define SELF_REQ        0x66    /* after c_6E597 repeats: ds2_retry_ctr_inc_sat(&v_42007) */
#define SELF_ACTIVE         0x67

/* ds2_can_cmd22_dispatch codes sent from the session code */
#define SESS_TX_STOP    0x6E    /* sess_tx_stop */
#define SESS_TX_START   0x6F    /* MSG_START, CTL_RESUME */
#define SESS_TX_HOLD    0x70    /* sess_tx_hold */

#endif
