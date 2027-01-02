/* fltrep.h - MS42 fault-monitor records and reporting macros. */
#ifndef MS42_FLTREP_H
#define MS42_FLTREP_H

#include "ms42.h"

struct fmon {
    uint8 flags;
    uint8 deb;
    uint8 count;
    uint8 age;
    uint8 env0, env1, env2, env3;
    uint8 b8, b9;
    uint8 st;
    uint8 tst;
};

struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

extern struct fmon v_C632[];
#define FMON(n)             (v_C632[n])
#define FMON_REC(n)         (v_C632 + (n))
#define FMON_ST_TESTED      0x20

extern uint16 fault_bits_1[];        /* 0110C6: 0xCFE2 */
#define FLT_CLR(a, n)       ((a)[(n) >> 4] &= ~(uint16)(1 << ((n) & 15)))

#define FLT_REPORT(n, c, b)     if (b_FD26_0) {         fmon_report(FMON_REC(n), c);         b = b_FD82_6;         if (FMON(n).st & FMON_ST_TESTED)             FLT_CLR(fault_bits_1, n);     } else         fmon_fault_type = 0;

#define FLT_REPORT4(n, c, k1, k2, b)     if (b_FD26_0) {         fmon_report_tstinit(FMON_REC(n), c, k1, k2);         b = b_FD82_6;         if (FMON(n).st & FMON_ST_TESTED)             FLT_CLR(fault_bits_1, n);     } else         fmon_fault_type = 0;

#endif
