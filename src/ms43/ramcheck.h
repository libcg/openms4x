/* ramcheck.h - helpers of the RAM and complement-copy checks (speed_limits.c, scheduler.c, throttle.c).
   The bits b_FD80_1 (check failed) and b_FDFE_9 must be declared by the including module. */
#ifndef RAMCHECK_H
#define RAMCHECK_H
/* a value and its inverted copy disagree, or a write did not read back (mon_l2_ctr_inc_check, mon_l2_reset_and_check_environment, amt_ctr_mon) */
#define COPY_CHECK_FAIL() { b_FD80_1 = 1; b_FDFE_9 = 0; }
/* CHK: clear a bit, set its marker, and read the bit back */
#define CHK(b, f) b = 0; f = 1; if (b) COPY_CHECK_FAIL();
/* CLR_INV: clear a byte and set its inverted copy (U8_MAX = ~0), see mon_l2_ctr_inc_check */
#define CLR_INV(v, inv) v = 0; inv = U8_MAX
#endif
