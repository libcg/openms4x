/* obd_mon_bytes.c - stage two data bytes of the OBD monitor-status reply from
 * the fault-status words and set the reply length. Both programs build from
 * this file; per-version symbol addresses come from the shared version map.
 *
 * The stock code streams all three stores through one scratch byte register:
 * each loaded value is dead once stored, so the register is reused for the
 * next load and for the length constant. That reuse needs the live-range
 * allocator (R1.6), enabled per-unit below; see docs/compiler-rules.md. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

extern uint8 v_411C4;

#pragma c166cc liveness on
/* Store two-byte OBD monitor status (v_411C5, v_411C4) with reply length 8. */
void obd_pid_reply_mon_bytes(void) /* 430069: 0x15194 */
{
    obd_tx_d0 = v_411C5;
    obd_tx_d1 = v_411C4;
    obd_tx_len = 8;
}
