/* faults.h - fault-record numbering shared by 430069 and 430037.
 *
 * A fault number n indexes the fault-record table c_6D080 and is bit (n & 15) of word (n >> 4) in
 * each of the fault-word arrays (v_410E0, v_410F6, v_4110C, v_41122).  430037 has fewer records and
 * numbers them differently, so each fault is named by its 430069 number and its value is chosen per
 * version with VSEL(v69, v37).
 */
#ifndef FAULTS_H
#define FAULTS_H

#define FAULT_RECORDS       VSEL(0xA2, 0x96)    /* entries in c_6D080 */
#define FAULT_WORDS         VSEL(11, 10)        /* words per fault-word array */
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
#define FLT_010     VSEL(10, 6)
#define FLT_011     VSEL(11, 9)
#define FLT_012     12                  /* fmon_flt012_cycle_diag, 430069 only */
#define FLT_013     13                  /* used by fmon_cat_warm_diag, 430069 only */
#define FLT_014     VSEL(14, 10)        /* lam_up_o2_diag_bank */
#define FLT_015     VSEL(15, 11)        /* lam_up_o2_stuck_diag */
#define FLT_016     VSEL(16, 12)
#define FLT_017     VSEL(17, 13)
#define FLT_018     VSEL(18, 14)        /* lam_up_o2_diag_bank */
#define FLT_019     VSEL(19, 15)
#define FLT_023     VSEL(23, 19)
#define FLT_027     VSEL(27, 23)
#define FLT_032     VSEL(32, 28)
#define FLT_033     VSEL(33, 29)
#define FLT_034     VSEL(34, 30)
#define FLT_035     VSEL(35, 31)
#define FLT_036     VSEL(36, 32)
#define FLT_037     VSEL(37, 33)
#define FLT_038     VSEL(38, 34)
#define FLT_040     VSEL(40, 36)
#define FLT_041     VSEL(41, 37)
#define FLT_042     VSEL(42, 38)
#define FLT_043     VSEL(43, 39)
#define FLT_044     VSEL(44, 40)
#define FLT_064     VSEL(64, 60)
#define FLT_094     VSEL(94, 88)
#define FLT_095     VSEL(95, 89)
#define FLT_096     VSEL(96, 90)
#define FLT_108     VSEL(108, 102)
#define FLT_109     VSEL(109, 103)
#define FLT_110     VSEL(110, 104)
#define FLT_111     VSEL(111, 105)
#define FLT_112     VSEL(112, 106)
#define FLT_113     VSEL(113, 107)
#define FLT_114     VSEL(114, 108)
#define FLT_115     VSEL(115, 109)
#define FLT_116     VSEL(116, 110)        /* fmon_maf_corr_plaus_diag */
#define FLT_117     VSEL(117, 111)
#define FLT_118     VSEL(118, 112)
#define FLT_125     VSEL(125, 119)      /* 430037: no c_conf_dmtl clear in fmem_clear */
#define FLT_138     VSEL(138, 132)
#define FLT_139     VSEL(139, 133)
#define FLT_140     VSEL(140, 134)
#define FLT_141     VSEL(141, 135)
#define FLT_142     VSEL(142, 136)
#define FLT_143     VSEL(143, 137)
#define FLT_146     VSEL(146, 140)
#define FLT_147     VSEL(147, 141)
#define FLT_148     VSEL(148, 142)
#define FLT_149     VSEL(149, 143)
#define FLT_150     VSEL(150, 144)
#define FLT_151     VSEL(151, 145)
#define FLT_152     VSEL(152, 146)
#define FLT_153     VSEL(153, 147)
#define FLT_154     VSEL(154, 148)
#define FLT_155     VSEL(155, 149)
#define FLT_160     160                 /* 430069 only */
#define FLT_161     161                 /* 430069 only */

#define FLT_000     0                
#define FLT_001     1                
#define FLT_002     2
#define FLT_005     5                
#define FLT_006     VSEL(6, 7)       
#define FLT_021     VSEL(21, 17)
#define FLT_025     VSEL(25, 21)
#define FLT_028     VSEL(28, 24)     
#define FLT_030     VSEL(30, 26)     
#define FLT_031     VSEL(31, 27)     
#define FLT_074     VSEL(74, 70)     
#define FLT_077     VSEL(77, 73)     /* can_rx_slot1_process message 1 timeout */
#define FLT_078     VSEL(78, 74)     /* can_rx_slot1_process message 2 timeout */
#define FLT_083     VSEL(83, 77)     
#define FLT_084     VSEL(84, 78)     
#define FLT_101     VSEL(101, 95)
#define FLT_102     VSEL(102, 96)
#define FLT_103     VSEL(103, 97)
#define FLT_104     VSEL(104, 98)
#define FLT_105     VSEL(105, 99)    
#define FLT_122     VSEL(122, 116)
#define FLT_123     VSEL(123, 117)
#define FLT_124     VSEL(124, 118)
#define FLT_133     VSEL(133, 127)      /* ambient pressure (amb_press_sensor_update / f37_10000) */
#define FLT_135     VSEL(135, 128)      /* teg inputs (sens_teg_diag_step) */
#define FLT_136     VSEL(136, 129)
#define FLT_137     VSEL(137, 131)
#define FLT_134     134              

/* faults 94..96: one word in 430037, split over two words in 430069 */
#if SW_VERSION == 430037
#define FLT_CLR_094_096(a)  FLT_CLR3(a, FLT_094, FLT_095, FLT_096)
#else
#define FLT_CLR_094_096(a)  (FLT_CLR2(a, FLT_094, FLT_095), FLT_CLR(a, FLT_096))
#endif
/* faults 138..143 (one word in both versions) */
#define FLT_CLR_138_143(a)  ((a)[FLT_WORD(FLT_138)] &= ~(FLT_BIT(FLT_138) | FLT_BIT(FLT_139) | \
                             FLT_BIT(FLT_140) | FLT_BIT(FLT_141) | FLT_BIT(FLT_142) | FLT_BIT(FLT_143)))

/* summary plausibility flags: 430069 keeps an aggregate bit (flt_tco_model_ok = b_FDB2_8 || b_FDB2_7,
 * b_FD4A_12 = b_FDB2_6 || b_FDB2_13); 430037 has no aggregate and tests the single fault bit */
#define LAMBDA_PLAUS_FAULT  VSEL(flt_tco_model_ok, b_FDB2_8)
#define ADC4_PLAUS_FAULT    VSEL(b_FD4A_12, b_FDB2_6)

/* fault-monitor record indices; the 430037 number comes from the address map */
#define FLT_086     VSEL(86, 80)
#define FLT_087     VSEL(87, 81)
#define FLT_088     VSEL(88, 82)
#define FLT_089     VSEL(89, 83)
#define FLT_090     VSEL(90, 84)
#define FLT_091     VSEL(91, 85)
#define FLT_085     VSEL(85, 79)
#define FLT_097     VSEL(97, 91)
#define FLT_098     VSEL(98, 92)
#define FLT_099     VSEL(99, 93)
#define FLT_100     VSEL(100, 94)
#define FLT_062     VSEL(62, 58)
#define FLT_063     VSEL(63, 59)
#define FLT_156     156              /* 430069 only */
#define FLT_157     157              /* 430069 only */
#define FLT_159     159              /* 430069 only */
#define FLT_106     VSEL(106, 100)
#define FLT_107     VSEL(107, 101)
#define FLT_067     VSEL(67, 63)
#define FLT_069     VSEL(69, 65)
#define FLT_068     VSEL(68, 64)
#define FLT_070     VSEL(70, 66)
#define FLT_072     VSEL(72, 68)
#define FLT_071     VSEL(71, 67)
#define FLT_092     VSEL(92, 86)
#define FLT_093     VSEL(93, 87)
/* fault-monitor records reset per bank by fmem_bank_b_flags_reload (fault_memory.c); index from the literal record addresses */
#define FLT_029     VSEL(29, 25)
#define FLT_129     VSEL(129, 123)
#define FLT_126     VSEL(126, 120)
#define FLT_127     VSEL(127, 121)
#define FLT_131     VSEL(131, 125)
#define FLT_039     VSEL(39, 35)
#define FLT_130     VSEL(130, 124)
#define FLT_128     VSEL(128, 122)
#define FLT_132     VSEL(132, 126)
/* the first of six per-cylinder faults FLT_052 + i (fmon_misfire_cyl_diag) */
#define FLT_052     VSEL(52, 48)
/* fmon_misfire_cyl_check: all-cylinder fault (FLT_058) and multi-cylinder fault (FLT_059) */
#define FLT_058     VSEL(58, 54)
#define FLT_059     VSEL(59, 55)
#endif
