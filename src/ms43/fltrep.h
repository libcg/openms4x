/* fltrep.h: the fault-monitor records and the common "report a debounced fault" step.
 *
 * Every fault number n has a 12-byte monitor record FMON(n) = v_411DA[n] (same index as the fault-word bits
 * and the definition table c_6D08E[n]; checked against the 430037 address map: 430037 record n sits at its own
 * base + 12 n).  The fields below are named from what the debounce helpers fmon_report / fmon_confirm (fault_monitor.c) and
 * fmon_report_notype / fmon_report_tstinit (fault_report.c) and the aging step fmon_cycle_update do with them.
 *
 * FLT_REPORT(n, def, flag)
 *   When fault reporting is enabled (b_FD78_6): debounce fault n with its definition def (fmon_report), copy the
 *   result b_FDA0_6 into flag, and once the record's test is complete (FMON_ST_TESTED) clear fault n in the
 *   first fault-word array (fault_bits_1).  When reporting is disabled, fmon_fault_type = 0.
 * FLT_REPORT4(n, def, k1, k2, flag): the same with the counting debounce fmon_report_tstinit (increment k1, limit k2).
 *
 * The callers declare fmon_report / fmon_report_tstinit themselves (the pointer types differ between modules).  Not a
 * statement-safe macro on purpose: the expansion is an if/else, exactly as the code was written; use it as a
 * statement with no trailing semicolon. */
#ifndef FLTREP_H
#define FLTREP_H
#include "faults.h"

struct fmon {
    uint8 flags;        /* +0: low nibble = error type fmon_fault_type at the report, 0x10 = FDEF_OBD from the definition,
                           bits 5..7 = the debounce flags fmon_entry_latch..7 */
    uint8 deb;          /* +1: debounce counter of fmon_report_notype/fmon_report_tstinit: + increment while the error is present, up to the limit */
    uint8 count;        /* +2: occurrences, saturating at U8_MAX */
    uint8 age;          /* +3: FMON_AGE_START at each occurrence; fmon_cycle_update counts it down and clears the record at 0 */
    uint8 env0, env1, env2, env3;   /* +4..+7: values read through the definition's pointers at the first report */
    uint8 b8, b9;       /* +8, +9: high and low byte of eng_run_time_ee at the first report */
    uint8 st;           /* +10: test / confirmation state, FMON_ST_... */
    uint8 tst;          /* +11: test counter of fmon_report_notype/fmon_report_tstinit: starts at limit/2 + 1, FMON_ST_TESTED at the limit */
};
extern struct fmon v_411DA[];
#define FMON(n)             (v_411DA[n])
#define FMON_REC(n)         (v_411DA + (n))
#define FMON_SIZE           12
#define FMON_ST_COL         v_411E4 /* &FMON(0).st as a byte array (declared by its users): record k's st is FMON_ST_COL[k * FMON_SIZE] */

#define FMON_AGE_START      0x28    /* aging cycles after an occurrence */
#define FMON_FL_TYPE        0x0F    /* the error-type nibble (fmon_fault_type at the report) */
#define FMON_FL_NOTYPE      0xF0    /* flags without the error-type nibble */
#define FMON_FL_ACTIVE      0x40    /* b_FDA0_6: the fault flag FLT_REPORT hands back; ee_load_fault_store rebuilds i_FDB2 from it */
#define FMON_SAVE_LEN       11      /* bytes of a record kept in the EEPROM fault store (flags..st, not tst) */
#define FMON_SAVE_MAX       10      /* records in the EEPROM fault store (ee_load_fault_store) */
/* st bits */
#define FMON_ST_CYCLES      0x03    /* confirmation cycle counter; all set = confirmed */
#define FMON_ST_NOCYC       0xFC    /* every st bit but the cycle counter */
#define FMON_ST_CONFIRMED   0x0C    /* set by fmon_confirm when the counter reaches 3 */
#define FMON_ST_STORED      0x04    /* low bit of FMON_ST_CONFIRMED: OBD mode 3 reports the record as a stored code, mode 7 only without it */
#define FMON_ST_MIL         0x08    /* high bit of FMON_ST_CONFIRMED: obd_pid01_monitor_status sets the OBD MIL bit for an OBD_DTC_MIL code */
#define FMON_ST_CYCLED      0x10    /* fmon_confirm has counted this cycle */
#define FMON_ST_TESTED      0x20    /* the monitor's test is complete for this cycle */
#define FMON_ST_TSTINIT     0x40    /* tst has been started (fmon_report_notype/fmon_report_tstinit) */
#define FMON_ST_KEEP        0x70    /* CYCLED | TESTED | TSTINIT: what fmem_record_clear keeps when it clears a fault */

#define FLT_REPORT(n, c, b) \
    if (b_FD78_6) { \
        fmon_report(FMON_REC(n), c); \
        b = b_FDA0_6; \
        if (FMON(n).st & FMON_ST_TESTED) \
            FLT_CLR(fault_bits_1, n); \
    } else \
        fmon_fault_type = 0;

/* FLT_CHECK(n, def, k1, k2, flag): the counting debounce fmon_report_notype run unconditionally, then the same as FLT_REPORT */
#define FLT_CHECK(n, c, k1, k2, b) \
    fmon_report_notype(FMON_REC(n), c, k1, k2); \
    b = b_FDA0_6; \
    if (FMON(n).st & FMON_ST_TESTED) \
        FLT_CLR(fault_bits_1, n);

/* FLT_REPORT4C: as FLT_REPORT4 but with the fmon_report_notype debounce (conditional, unlike FLT_CHECK) */
#define FLT_REPORT4C(n, c, k1, k2, b) \
    if (b_FD78_6) { \
        fmon_report_notype(FMON_REC(n), c, k1, k2); \
        b = b_FDA0_6; \
        if (FMON(n).st & FMON_ST_TESTED) \
            FLT_CLR(fault_bits_1, n); \
    } else \
        fmon_fault_type = 0;

#define FLT_REPORT4(n, c, k1, k2, b) \
    if (b_FD78_6) { \
        fmon_report_tstinit(FMON_REC(n), c, k1, k2); \
        b = b_FDA0_6; \
        if (FMON(n).st & FMON_ST_TESTED) \
            FLT_CLR(fault_bits_1, n); \
    } else \
        fmon_fault_type = 0;

#endif
