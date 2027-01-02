#ifndef C166CC_FLAGS_H
#define C166CC_FLAGS_H
typedef struct Flags {
    int RVLEFT;
    int INCPTR;
    int ARGLD;
    int GPINC;
    int PROMO_USES;
    int CPDISP;
    int KEEPDESC;
    int CMPRMEM;
    int XRNP;
    int ARGLD2;
    int KNOTHR;
    int R12B_W;
    int R12B;
    int XRNPW;
    int MDST;
    int IDXFOLD;
    int DIVFIRST;
    int MDDESC;
    int CALLST;
    int BYTEPAR;
    int ARGWID;
    int IDXBMEM;
    int ARGWNEST;
    int CHAINK;
    int JSTRE;
    int TERNARG0;
    int TNESTW;
    int TCMPAV;
    int STCMPB;
    int HOMEOVF;
    int INDCOPY;
    int FHOLDPTR;
    int FRREGV;
    int FRZST;
    int FRPROT;
    int FRCPD;
    int FRNARROW;
    int FOLDBZ;
    int FOLDLDP;
    int PIDXSCALE;
    int ARRFIRST;
    int MDLWORD;
    int FSHOLD;
    int R13M;
    int BYTE8;
    int WIDRV;
    int EMPTYTHEN;
    int CASTARR;
    int BITTHR;
    int KEEPCONST;
    int KEEPCONST2;
    int MOVEDST;
    int CONDROM;
    int INLCOND;
    int ASGCOND;
    int HOMEB;
    int HIBYTEPRE;
    int PVSCALE;
    int ARRFR;
    int BYTEWANT;
    int RSTRUCT;
    int WFALL;
    int RETJ;
    int IRNP;
    int ASGEXPR;
    int CALLSAVE;
    int NEGWANT;
    int CHAINRV;
    int PTRDIFF;
    int CMPZPROT;
    int LASTPAR;
    int GPDIRECT;
    int GPEXPR;
    int INCMEMEL;
    int ALUIND;
    int STRUCTCPY;
    int EXTRDROP;
    int EXTRDROPB;
    int IDXCOPY;
    int BYTEZEXT;
    int CALLSTKEEP;
    int LSXSCR;
    int WIDARG8;
    int KCMPALL;
    int RELOADPREF;
    int IFRELOAD;
    int KCMPANY;
    int BCMPIRAM;
    int BITWB;
    int RVSTORE;
    int WIDPROT;
    int CMPROMXB;
    int PDCMPPRE;
    int MEMMMSI;
    int HUGEFPC; int FAREXTP; int PRIORREG; int NOEPI; int LBRCLR;
    int NOVOLB; int SWSORT; int CMPWREG; int STKARG; int LSHR1; int SWDEFJMP; int INLANDTOP; int LSHRPTR; int LZERO; int ZXCALL; int MDHPROT;
    int SOFCOPY;
    int LCMPRV;
    int LWCAT;
    int NEXTFIT;
    int BYTERFIRST;
    int PREDECV;
    int MISDISP;
    int MEM0;
    int LHALF;
    int BYTE8R;
    int BASEFIRST;
    int FARK;
    int IDXCB;
    int LTRUNC;
    int SWSRC;
    int POSTINCV;
    int HIBOP;
    int BITCALL;
    int ZOBIDX;
    int NMIRAM;
    int WBPRE;
    int CHOLDPTR;
    int FRPW;
    int CMPZW;
    int IND2IND;
    int CONSTB;
    int BITKNOWN;
    int ORPROP;
    int MEM0B;
    int KCBIT;
    int KBFIRST;
    int ARRFOLD;
    int ADDRFOLD;
    int ADDRPV;
    int IDXDISPW;
    int RHSCALL;
    int SYMADDRK;
    int CDFIXSC;
    int PARCOPYNP;
    int LSHLN;
    int LTRCMP;
    int LDESTIND;
    int LREGK;
    int NCALLV;
    int SFRADDRK;
    int LHUGEV;
    int LSTREGV;
    int LDESTRK;
    int LPAIRSELF;
    int LPTRCPY;
    int LPTRINC;
    int ELEM0IMM;
    int IDXDISPRV;
    int HUGEPINCR;
    int HUGEPADD;
    int MEM0A;
    int BFLDADJ;
    int ANDLD;
    int IDXDISP;
    int KBYTER;
    int CALLRF;
    int HEXU;
    int CALLSAVE2;
    int CALLWID;
    int LOGRLD;
    int BYTEOF;
    int BITOP;
    int BITVC;
    int CALLRV;
    int CMPRANGE;
    int RETZO;
    int ALIASST;
    int PTRLD;
    int ZOB;
    int CPZO;
    int BITOPEQ;
    int SCAST;
    int CALLST2;
    int ASGMEM;
    int ALIASLD;
    int BITOPN;
    int NOTINL;
    int BITOPR;
    int ZBIT;
    int BITW;
    int BSHR;
    int R8NARROW;
    int BCALLV;
    int TERNRV;
    int INLCOND2;
    int SWSHR;
    int SWSHRGRP;
    int CRVB;
    int PDNARROW;
    int DPPLONG;
    int BITOPCMP;
    int ALIASB;
    int BITB;
    int CMPFL;
    int PREINCST;
    int CASTDISP;
    int ROMKEEP;
    int ARRCONST;
    int ASGIDX;
    int BITKILL;
    int FIXST;
    int POSTG;
    int STFL;
    int FRMEM;
    int FRZMEM;
    int LZHICALL;
    int BFPTR;
    int BTERN;
    int LCMPRVK;
    int TERNLNZ;
    int RFKEEP;
    int MULWANT;
    int MULARG;
    int CASTCMP;
    int POSTINCST;
    int CMPZONCE;
    int DPPNOP;
    int NOPLONG;
    int PRECMPDLO;
    int CPTRONE;
    int STPROT;
    int MEMSETI;
    int PCMPR2;
    int MEMBIDX;
    int CPLRF;
    int NOLASTPAR2;
    int PMOVFL;
    int PINCARG;
    int DPINCUSE;
    int TERNCALLRV;
    int MOVIFL;
    int NCALLA;
    int VOLSTNP;
    int BSTEND;
    int WIPST4;
    int KCMPLDI;
    int LMDSVW;
    int LHIMARK;
    int ELEMADDRP;
    int PVSCALEC;
    int RHSPRE;
    int VOLPTRQ;
    int VOLONE;
    int PREDECZ;
    int SHRBARGN;
    int STPROTCALL;
    int CRVBJ;
    int LINCM;
    int HUGEMEM;
    int NOPKILL;
    int LSTPROT;
    int HUGEPCPY;
    int NEARPINCM;
    int SOFMEM;
    int FRAMEMEM;
    int MKHPLO;
    int ADRPARAM;
    int SOFCOPYRV;
    int PROMOWF;
    int EXTSMERGE;
    int HUGERFDD;
    int LCALLST;
    int PTRKEEP;
    int CONTSTMT;
    int EXTRBITJ;
    int ASGMOVFL;
    int FOREVER;
    int ANDACC;
    int FARK2RV;
    int CDSIZE;
    int FLNEAR;
    int HUGEKRF;
    int LCMPCALLRF;
    int HUGEPINCW;
    int POSTINCPR;
    int HUGEADR;
    int LASGV;
    int XRNPC;
    int HUGEDISP;
    int ZOWONLY;
    int HOMENH;
    int WIDFR;
    int HOMEPW;
    int PDSUBM;
    int ZOSAVED;
    int LEAFL;
    int XRNPD;
    int XRNPSHR;
    int PTRINC;
    int OPSELF;
    int SFRZ;
    int SFRMV;
    int NEARFAR;
    int BITDISC;
    int POFRV;
    int INTPTR;
    int FARIDX;
    int ORLD;
    int PRECMPD;
    int ISRFRAME;
    int NCALLI;
    int CALLRB;
    int FNDIST;
    int FARCIDX;
    int ELEMADDR;
    int ELEMADDRW;
    int NCALLT4;
    int LBINOPR;
    int HUGERFDDB;
    int POSTCMPEQ;
    int MKHPKST;
    int LDESTCALL;
    int CMPZMEMB;
    int SRSTLONG;
    int HUGELD;
    int ANDBYTE;
    int LCMPCLOB;
    int NEARADR;
    int VOLREAD;
    int FARALU;
    int FARCMPB;
    int DIVFIRSTB;
    int LHOMEREG;
    int LCMPRF;
    int INLCALL;
    int PMRF;
    int INCCMPR;
    int LPROMO;
    int LHOMEFB;
    int LREGSH;
    int LCMPZSK;
    int BASGV;
    int CMPVAL;
    int HOMEB8;
    int BCALLRF;
    int LDECM;
    int HUGEPINC;
    int LANDLO;
    int LMEMOP;
    int CACHEPREF;
    int HADRDEST;
    int HADRK;
    int RAMCALL;
    int RTHELPER;
    int LSWITCH;
    int BLKEXTERN;
    int LZTRUE;
    int REDECLCHK;
    int HUGELDC;
    int FNADDR;
    int LEQLO;
    int LDESTREG;
    int LCMPNE;
    int FARK2N;
    int FARIDXV;
    int HUGEMIDX;
    int LCMPKC;
    int RELAXNEAR;
    int LSTDIRECT;
    int FARELEM;
    int LWIDKEEP;
    int BYTEWID;
    int ASGZ;
    int PROMOORD;
    int NOLASTPAR;
    int SCRLEAF;
    int ANDBREG;
    int POSTINCHB;
    int DEREFRF;
    int LREGNARROW;
    int HUGELDB;
    int BYTE8MOV;
    int SRSTALL;
    int PTRNULL;
    int SCRLOC;
    int POSTCMPD;
    int SCRCONST;
    int POSTCMPR;
    int STEPUSE;
    int BOOTSAVE;
    int SFRMVL;
    int ZBITM;
    int NCALLP;
    int SCRMM;
    int ARGLD3;
    int ISRCALL;
    int PREG;
    int HOMEBLD;
    int DIVRB;
    int DIVK;
    int FARLRD;
    int FARWD;
    int FARVIEW;
    int LCMPR;
    int EXTKROM;
    int ALUKX;
    int ALUKXAGE;
    int ASGSCR;
    int MEMSZ;
    int PARMM;
    int INTFAR;
    int FARLST;
    int BYTELEAF;
    int ADDRT;
    int B8ST;
    int B8CX;
    int BLRFIRST;
    int MBRFIRST;
    int FARRD;
    int HUGERFIRST;
    int LDEST;
    int FARDEST;
    int VOLCALL;
    int ANDLDW;
    int ORLDW;
    int MULK2;
    int MULK3;
    int FNOPFL;
    int FARLDNB; /* MS42: far-indexed byte load avoids overwriting its base/page register */
    int DIVFIRSTK; /* MS42: DIVFIRSTR also applies to integer constant dividends */
    int ASGCOPY; /* MS42: byte (r = expr) op mem copies r into a scratch register */
    int SHLMERGE;
    int LZOR;
    int ADDRNL;
    int FARCMP;
    int ALIASPW;
    int LTRUNCM;
    int HUGEPAIR;
    int CASTREG;
    int SXLATE;
    int PSTNP;
    int NEGCOPY;
    int PREGLD;
    int ALURMEM;
    int KCMPLD;
    int KCMPIR;
    int KCMPLDX;
    int LSHLTMP;
    int CACHARG;
    int REGCOPYV;
    int TERNBWJ;
    int SCRCMPDEAD;
    int LPRODRUN;
    int DIVFIRSTR;
    int CHAINRB;
    int MEMMMS;
    int NEGRV;
    int B8RCAST;
    int IDXFIRSTB;
    int LSHRTMP;
    int ZARGMEM;
    int CHAINARR;
    int RHSCALLMW;
    int BYTEKEEP;
    int ARRINCIDX;
    int DIVRVW;
    int CMPCALLRV;
    int NEGRVSH;
    int CMPASGM;
    int WARRBASE;
    int MBZASGFL;
    int ROLPRIOR;
    int PTRADDRHS;
    int COPYKEEP;
    int ZEROKEEP;
    int CONSTW2B;
    int PREINCP;
    int SHRBARG;
    int MDLIND;
    int MDLINDST;
    int LCPIND;
    int LCSH;
    int HUGEGPINC;
    int FRARRV;
    int BYTEPAR2;
    int UCLIM;
    int UCLIM2;
    int BITLIM2;
    int BITNEXT;
    int POPLATE;
    int TERNRELOAD;
    int NEXTFITK;
    int CZNOREQ;
    int VOLCALLW;
    int VOLCALLWI;
    int HOMEPTRC;
    int LMULBCACHE;
    int NEGRVBIN;
    int PTRSTKEEP;
    int LCALLPROT;
    int DIVMPROT;
    int LCALLADD;
    int STCMPW;
    int BITKILLNF;
    int CTRB80;
    int ARGLD3V;
    int CS2RVT;
    int CHAINREG;
    int VOLREADB;
    int BYTE8CALL;
    int LCALLSAVE;
    int LTRUE;
    int B8CALLRF;
    int TERNB01;
    int TERNW01;
    int TRAPI;
    int CDDP;
    int LMDPROT;
    int MDLRB;
    int CMPZONCEI;
    int KSUBRF;
    int LWSIGN;
    int LCMPCALL;
    int PDCMP;
    int PDCMPL;
    int DIVARG;
    int BFBIT;
    int BFBIT2;
    int BFZERO;
    int ALUARG;
    int PDALU;
    int RETGTC;
    int CALLSAVEH;
    int RHSCALLM;
    int RMWWIDEN;
    int WNARROW67;
    int WLOAD67;
    int RFWANT;
    int NEGBWANT;
    int NEGIDX;
    int KCMPLDW;
    int VOLVOL;
    int LARGIND;
    int BITCHAIN;
    int BITCSTMT;
    int TERNRF;
    int TERNCV;
    int VOLSRC;
    int CMPZD2;
    int CMPRST;
    int VOLWNP;
    int WIDNP;
    int SHRBRV;
    int BYTELF;
    int SHRWIDE;
    int LEAFHP;
    int REGLF;
    int VOLWNP2;
    int VOLBRD;
    int TERNFREE;
    int TERNBW;
    int INDWIDEN;
    int LMULK;
    int LMULRT;
    int ARGSPILLW;
    int FARHUGE;
    int CMPROMX;
    int VOLLDB;
    int B8RV;
    int ANDLDD;
    int MASKRF;
    int MULKR;
    int VOLRRD;
    int VOLDST;
    int ONE_EXIT;
    int CMPROM;
    int MDL_STMT;
    int AZO;
    int CPLW;
    int CALLWANT;
    int MDL_PROT;
    int MERGE_EXTR;
    int SIMPLE_DEREF;
    int FHOLD;
    int FRST;
    int R14C;
    int SHCNT;
    int USHR;
    int R83_NARROW;
    int VOL_BR;
    int ANNOT;
    int LDIV;
    int LZHI;
    int LRVX;
    int LSHRN;
    int FARK2;
    int LHUGE;
    int BWRNP;
    int LSTMEM;
    int LOCARR;
    int LPCOPY;
    int LMUL;
    int LMULH;
    int LMULSVW;
    int LTRUNC_OP;
    int ZXLATE;
    int LCMPZ;
    int LMULARG;
    int LTRCP;
    int SACONST;
    int CONST_AGE;
    int BITFLD;
    int MEMDECAY;
    int BSTRIDE2;
    int BSTRIDE;
    int MEMCIDX;
    int BFWRITE;
    int LIDXMV;
    int FRPACKB;
    int FRCMPRF;
    int WRBCMP;
    int FARADD;
    int FARHUGER;
    int FRWORD;
    int LMULADD;
    int SWTABTHR;
    int LCHAIN;
    int LSXCACHE;
    int CALLSAVER;
    int LVOLLO;
    int LTRUNCR;
    int CHAINRBW;
    int B8KSUBRF;
    int FRARGNC;
    int LVOLLOB;
    int BITFALSE;
    int SXIND;   /* R10.21d: signed word read through a pointer, widened to long, built in scratch pair */
    int ZXIND;   /* R10.21e: scoped pragma zxind: unsigned word read through a pointer, widened to long arg, built in scratch pair */
    int BFWPTR;  /* 1-bit bit-field write through a pointer (bfldl/bfldh for = 1, and for = 0) */
    int PIDXBASE;/* word array member through a pointer indexed by a byte reg var: base before index */
    int ADDIND;  /* indirect word += indexed array member through pointer: rhs address first, add r, [r] */
    int LTRARG;  /* (uint16)long_reg_var in a word call-argument expression keeps the argument register as target */
    int PSTOREMEM;
    int BOOLNOTHR;/* *p = x (p near pointer in memory, x byte in memory): mov r, [p]; movb [r], [x] */
    int SW_VERSION;
    int CHAINBK;
    int BYTE8SR;
    int LIRAMK;
    int LSHR16Z;
    int BMASKRF;
    int FARIDXR;
    int FARPINC;
    int RFWANTP;
    int NOLASTPARP;
    int SFRMVESFR;
    int PRIORWANT;
    int PARSTIRAM;
    int SUBCMPIND;
    int BITCALLASG;
    int BWJMPRLIM;
    int PTRADDSUB;
    int LCONSTW;
    int SCRLONG;
    int LMULDIV;
    int MEMSETLEAF;
    int TERN0CALL;
    int LMULINL; /* MS42: inline 32x32 multiply instead of 0x0B:0xFBC2 helper */
    int DIRECT_FLASH_ADDRESSES; /* Map flash, function, and helper addresses to their direct file offsets */
    int LOW_CALIBRATION_SYMBOLS; /* Name bound addresses in 0x48000-0x7FFFF as calibration or flash symbols */
    int CALIBRATION_DATA_PAGES; /* Reset DPP0-DPP3 to data pages 0x12, 0x14, 0x13, and 0x03 */
    int DPP3_EXTERNAL_RAM; /* Use the external RAM window 0xC000-0xEFFF, XRAM 0xE000-0xE7FF, and mapped aliases */
    int NATIVE_ASM_LABEL_ADDRESSES; /* Place native assembly labels at the address encoded in their names */
    int CANONICAL_IMAGE_NAMES; /* Keep original function names in the emitted image */
    int CALLS_KILL_ARGUMENT_BYTES; /* Treat byte registers R1-R5 as dead after calls */
    int EXCLUDE_SMALL_ALU_CONSTANTS; /* Do not track small constants (0-15) as external-RAM ALU operands */
    int SCAN_ASSIGNMENT_NODE_FIELDS; /* Scan assignment lvalue and rvalue nodes when tracking read operands */
    int PROTECT_FAR_AND_VOLATILE_CACHES; /* Protect cached far-address, far-load, and volatile external-RAM registers */
    int RELEASE_R2_FOR_BYTE_OPERANDS; /* Allow a requested byte operand to reuse R2 holding an external-RAM ALU constant */
    int PROTECT_CACHES_FOR_CONST_AND_INDIRECT; /* Keep cached registers protected for constant and indirect requested operands */
    int TRACK_MULTIPLY_REGISTER_LIFETIMES; /* Protect zero high halves and release multiply/divide register halves after their last byte use */
    int NEXTFIT_AFTER_MDL_STORE; /* Advance next-fit allocation after storing MDL to memory */
    int RETAIN_SCRATCH_ALU_CONSTANTS; /* Retain aged external-RAM ALU constants cached in the first scratch register */
    int COMPARE_PRESERVES_MDL; /* Treat compare instructions as preserving the MDL register */
    int CONSECUTIVE_LEAF_LONG_PAIRS; /* Allow leaf long locals to use any two consecutive registers */
    int CACHE_MEMSET_ZERO; /* Cache the zero value written by an inline constant-size memset */
    int LONG_RESET_BRANCHES_IN_LOOPS; /* Use long branches over software-reset paths involving loop breaks or watchdog sequences */
    int CACHE_ZERO_HIGH_WORDS; /* Mark cached zero high words of long values as zero extensions */
    int MIXED_SIGN_WORD_MULTIPLIES; /* Recognize mixed-sign variable word multiplications as 16-bit multiplies */
    int TARGET_LONG_REGISTER_PAIRS; /* Evaluate long multiplies, shifts, and conversions directly into requested register pairs */
    int EXTENDED_LONG_WIDENING; /* Use additional widening sequences for negated and sign-extended values */
    int TARGETED_LONG_ARITHMETIC; /* Change evaluation order and targeting for long arithmetic expressions */
    int SEGMENT6_ARITHMETIC_HELPERS; /* Call long division and multiplication helpers in segment 6 */
    int REORDER_LONG_MULTIPLY_OPERANDS; /* Reorder inline long-multiply operands and protect the low product in R4 */
    int BYTE_MOVES_FOR_LONG_SHIFT8; /* Shift a long right by eight bits using byte moves */
    int ORDERED_LONG_SHIFT_SCRATCH; /* Choose and allocate additional temporaries for long shifts */
    int LOAD_ZERO_FROM_ZEROS_REGISTER; /* Load zero from the ZEROS special-function register after a long left shift by 16 */
    int HIGH_WORD_FIRST_LONG_STORES; /* Store the high word first for zero-displacement indirect long stores through low registers */
    int EXTENDED_HUGE_POINTER_CONSTANTS; /* Load nonzero segmented huge-pointer constants and use short immediate forms */
    int WIDEN_WORD_INTO_LONG_ASSIGNMENT; /* Use specialized widening when assigning a word variable to a long register */
    int SEPARATE_FAR_NULL_ASSIGNMENT; /* Assign far null pointer constants through a temporary pair */
    int TARGETED_LONG_TRUNCATION; /* Use additional targeted sequences when truncating long expressions */
    int LOAD_SIGNED_LONG_MEMORY_SHIFTS; /* Load signed long memory values before truncating their right shifts */
    int CACHE_BITFIELD_MASK_REGISTERS; /* Cache computed bit-field mask registers */
    int EXTENDED_COMPUTED_COMPARISONS; /* Treat additional arithmetic comparison operands as computed values */
    int WIDEN_COMPARISON_BYTE_REGISTERS; /* Widen byte registers evaluated on the right side of word comparisons */
    int PRELOAD_SPECIAL_COMPARISON_RHS; /* Evaluate certain negation and indirect comparison operands first */
    int PROMOTE_MIXED_BYTE_POINTER_COMPARE; /* Allow byte pointer operands in word pointer-dereference comparisons */
    int HOLD_LOW_RAM_ZERO_COMPARISONS; /* Treat low near-RAM variables like external RAM when retaining zero-comparison operands */
    int REGISTER_HIGH_ADDRESS_COMPARE; /* Load high array addresses into a register before a less-than comparison */
    int SIGNED_HUGE_POINTER_COMPARE; /* Use signed branches for huge-pointer <= and > comparisons */
    int TEST_STORED_FRAME_SIGN; /* Branch directly on the sign flag after storing a signed frame word */
    int EQUALITY_TEST_AFTER_BMOVN; /* Use equality branches after an inverted bit move */
    int ALTERNATE_NEGATIVE_BIT_BRANCH; /* Copy the negative flag to another PSW bit for certain conditional branches */
    int IMMEDIATE_ZERO_INTO_R4; /* Load zero into R4 directly instead of copying it from R10 */
    int DESCRIBE_VOLATILE_EXTERNAL_READS; /* Record repeated volatile word reads from the DPP3 external-RAM area */
    int AVOID_RECENT_EXTP_REGISTERS; /* Avoid registers used by a recent extended-page instruction when widening */
    int CACHE_FAR_INDEX_PAGES; /* Cache the high word of far indexed addresses and preserve it during widening */
    int FAR_COMPUTED_BYTE_INDEX; /* Use specialized far addressing for computed byte indices */
    int REUSE_INDIRECT_ADDRESS_REGISTERS; /* Reuse existing registers for indirect address operands */
    int EXTEND_CALL_ARGUMENT_TEMPORARIES; /* Sign- or zero-extend byte temporaries used as call arguments in place */
    int COPY_HUGE_POSTINCREMENT_POINTERS; /* Copy huge post-increment pointers before dereferencing them through EXTS */
    int CACHE_LOW_FAR_WORD_READS; /* Record far word reads from the 0x10000-0x1FFFF range in the cache */
    int EXTENDED_RIGHT_FIRST_EVALUATION; /* Evaluate the right operand first for additional division, addition, and subtraction patterns */
    int SKIP_DIVISOR_FIRST_FOR_CONSTANTS; /* Skip the divisor-first path when the divisor of a variable is constant */
    int PROTECT_DIVISION_REMAINDER_BASE; /* Mark the division result register as a live MDL value */
    int PROTECT_CACHED_MULTIPLIERS; /* Keep cached variables used as word multipliers from being overwritten */
    int CACHE_LOADED_BYTE_VARIABLES; /* Record byte variables loaded into low registers */
    int REUSE_CACHED_INCREMENT_VALUES; /* Reuse cached variable values for increment and decrement */
    int ARRAY_ELEMENT_SFR_INDIRECT_STORES; /* Support array-element forms when storing indirect values into special-function registers */
    int CACHE_PAGE_ADDRESS_CONSTANTS; /* Track constant offsets when extracting address offsets and pages */
    int VARIABLE_FRAME_STORE_INDICES; /* Keep stores through frame arrays indexed by variables or other array elements */
    int RETAIN_CONSTANT_POINTER_DISPLACEMENT; /* Retain displacement when storing through a constant pointer */
    int VOLATILE_INDIRECT_ZERO_STORES; /* Use specialized indirect stores for zero assigned through volatile pointers */
    int EXTENDED_INDIRECT_MEMORY_COPIES; /* Allow additional memory-to-memory copies through indirect pointers */
    int RELOAD_MEMORY_POINTER_FOR_STORE; /* Load a pointer from memory into a temporary before an indirect store */
    int TRACK_SELF_REFERENCING_STRUCT_STORES; /* Track successive stores through the same structure pointer */
    int DIRECT_MEMORY_TO_TOP_OF_STACK; /* Copy memory words directly to the top-of-stack frame location */
    int VOLATILE_LOW_ADDRESS_NOT_ROM; /* Do not describe volatile low-address values as ROM constants */
    int LOOKAHEAD_DIVISION_STORES; /* Look ahead to a following division when storing a division result */
    int CACHE_INTERNAL_RAM_BITWISE_STORES; /* Track bitwise word results stored into internal RAM */
    int ALWAYS_TRACK_ARRAY_BYTE_CONSTANTS; /* Enable the additional byte-array constant assignment path independently of frame-byte moves */
    int PRELOAD_COMPOUND_INDIRECT_RHS; /* Preload right operands for compound word assignments through pointers and arrays */
    int CLEAR_CACHE_AFTER_COMPOUND_STORE; /* Clear the value cache after an indirect compound store */
    int SPECIALIZED_COMPOUND_LONG_OPS; /* Use specialized compound long right-shift and memory-operand sequences */
    int DEFAULT_DPP0;
    int DEFAULT_DPP1;
    int DEFAULT_DPP2;
    int DEFAULT_DPP3;
    int EXTERNAL_RAM_START;
    int EXTERNAL_RAM_END;
    int XRAM_START;
    int XRAM_END;
    int DEFAULT_INDIRECT_CALL_ADDRESS;
    int BACKWARD_CALL_LIMIT;
} Flags;
extern Flags F;
void flags_load(void);
int flags_option_is_known(const char *arg);
int flags_option_record(int argc, char **argv, int a, const char *file);
void flags_apply_file(const char *path);
extern char *flags_address_map;
#endif
