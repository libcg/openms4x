/* ds2_session_tx.c - DS2 diagnostic protocol: request dispatch, read/write services, actuator control, memory access (continued).
   Its own translation unit because it calls ds2_can_cmd22_dispatch through a different prototype than ds2_diag.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "c167.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

extern uint8 v_u8_arr_4200B[], v_u8_4288A;

extern void ds2_can_cmd22_dispatch(uint16 a);

void sess_tx_hold(void) /* 430069: 0x62B42; name inferred */
{
    b_FD6E_4 = 1;
    v_42880 = 1;
    ds2_can_cmd22_dispatch(SESS_TX_HOLD);
    ds2_node_table_reset();
    b_FD6E_6 = 1;
    v_4287E = SESS_HELD;
}

void sess_tx_stop(void) /* 430069: 0x62B62; name inferred */
{
    v_41B80 = 0x1E;
    can_comm_cmd_dispatch(&v_41B80);
    b_FD6E_2 = 0;
    ds2_can_cmd22_dispatch(SESS_TX_STOP);
    if (b_FD6E_6) {
        ds2_retry_ctr_inc_sat(v_u8_arr_4200B);
        b_FD6E_6 = 0;
    }
    v_4287E = SESS_IDLE;
}
