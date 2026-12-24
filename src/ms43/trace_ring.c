/* trace_ring.c - append a fixed event code to the 32-entry trace ring at
 * task_q_hi_buf, advancing the write index task_q_hi_wr and, on wrap into the read index
 * task_q_hi_rd, flagging overflow (flag_task_q_hi_ovf) and advancing the read index. Shares
 * its body with f_60000(x); this caller inlines the constant code 14. */
#include "ms43.h"
#include "protos.h"
#include "globals.h"

/* Enqueue trace event 14 into task_q_hi_buf ring buffer. */
void trace_event_14_enqueue(void) /* 430069: 0x3F290 */
{
	task_q_hi_buf[task_q_hi_wr] = 14;
	task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F;
	if (task_q_hi_wr == task_q_hi_rd) {
		flag_task_q_hi_ovf = 1;
		task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F;
	}
}
