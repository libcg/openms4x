/* faults.h - fault-record numbering shared by 430069 and 430037.
 *
 * A fault number n indexes the fault-record table c_6D080 and is bit (n & 15) of word (n >> 4) in
 * each of the fault-word arrays (v_410E0, v_410F6, v_4110C, v_41122).  430037 has fewer records and
 * numbers them differently, so each fault is named by its 430069 number and its value is defined per
 * version in ver/<SW_VERSION>/faults.h.
 */
#ifndef FAULTS_H
#define FAULTS_H

#if SW_VERSION == 430069
#include "ver/430069/faults.h"
#elif SW_VERSION == 430066
#include "ver/430066/faults.h"
#elif SW_VERSION == 430064
#include "ver/430064/faults.h"
#elif SW_VERSION == 430056
#include "ver/430056/faults.h"
#elif SW_VERSION == 430055
#include "ver/430055/faults.h"
#elif SW_VERSION == 430070
#include "ver/430070/faults.h"
#elif SW_VERSION == 430037
#include "ver/430037/faults.h"
#else
#error "Unsupported SW_VERSION"
#endif

#define FAULT_REC_ACTIVE    0x01                /* c_6D080[n].flags: fault in use */

/* the four fault-word arrays, one bit per fault number */
extern uint16 v_410E0[FAULT_WORDS], v_410F6[FAULT_WORDS], v_4110C[FAULT_WORDS], v_41122[FAULT_WORDS];

#define FLT_WORD(n)         ((n) >> 4)
#define FLT_BIT(n)          (1 << ((n) & 0x0F))

/* set / clear one fault in a fault-word array */
#define FLT_SET(a, n)       ((a)[FLT_WORD(n)] |= FLT_BIT(n))
/* the same for a loop index: written as pointer arithmetic, which is how the original compiles */
#define FLT_SETI(a, i)      (*((a) + ((i) >> 4)) |= 1 << ((i) & 0x0F))
#define FLT_CLRI(a, i)      (*((a) + ((i) >> 4)) &= ~(1 << ((i) & 0x0F)))
#define FLT_CLR(a, n)       ((a)[FLT_WORD(n)] &= ~FLT_BIT(n))
/* clear two / three faults that share a word with one AND */
#define FLT_CLR2(a, n1, n2)     ((a)[FLT_WORD(n1)] &= ~(FLT_BIT(n1) | FLT_BIT(n2)))
#define FLT_CLR3(a, n1, n2, n3) ((a)[FLT_WORD(n1)] &= ~(FLT_BIT(n1) | FLT_BIT(n2) | FLT_BIT(n3)))

/* fault numbers (named by the 430069 number) */
#define FLT_003     3
#define FLT_004     4
#define FLT_007     7                   /* 430069 only */
#define FLT_008     8
#define FLT_009     9                   /* 430069 only */
#define FLT_012     12                  /* fmon_flt012_cycle_diag, 430069 only */
#define FLT_013     13                  /* used by fmon_cat_warm_diag, 430069 only */
#define FLT_160     160                 /* 430069 only */
#define FLT_161     161                 /* 430069 only */

#define FLT_000     0                
#define FLT_001     1                
#define FLT_002     2
#define FLT_005     5                

/* faults 94..96: one word in 430037, split over two words in 430069 */
#if SW_GEN >= 430066
#define FLT_CLR_094_096(a)  (FLT_CLR2(a, FLT_094, FLT_095), FLT_CLR(a, FLT_096))
#else
#define FLT_CLR_094_096(a)  FLT_CLR3(a, FLT_094, FLT_095, FLT_096)
#endif
/* faults 138..143 (one word in both versions) */
#define FLT_CLR_138_143(a)  ((a)[FLT_WORD(FLT_138)] &= ~(FLT_BIT(FLT_138) | FLT_BIT(FLT_139) | \
                             FLT_BIT(FLT_140) | FLT_BIT(FLT_141) | FLT_BIT(FLT_142) | FLT_BIT(FLT_143)))

/* summary plausibility flags: 430069 keeps an aggregate bit (flt_tco_model_ok = b_FDB2_8 || b_FDB2_7,
 * b_FD4A_12 = b_FDB2_6 || b_FDB2_13); 430037 has no aggregate and tests the single fault bit */

/* fault-monitor record indices; the 430037 number comes from the address map */
#define FLT_156     156              /* 430069 only */
#define FLT_157     157              /* 430069 only */
/* fault-monitor records reset per bank by fmem_bank_b_flags_reload (fault_memory.c); index from the literal record addresses */
/* the first of six per-cylinder faults FLT_052 + i (fmon_misfire_cyl_diag) */
/* fmon_misfire_cyl_check: all-cylinder fault (FLT_058) and multi-cylinder fault (FLT_059) */
#endif
