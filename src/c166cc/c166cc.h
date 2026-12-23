#ifndef C166CC_H
#define C166CC_H
/* C166 compiler. Do not invent a calling convention.
   Rule flags are F.NAME from flags.h. */
#include "flags.h"
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>

#define SCRATCH_N 7
#define SCRATCH_B_N 5
#define PARAM_N 4
extern const int SCRATCH[SCRATCH_N];
extern const int SCRATCH_B[SCRATCH_B_N];
extern const int PARAM_REGS[PARAM_N];
extern int DPP[4];
extern int DPP0_SAVE[4];

/* ---------- arena / errors ---------- */
void *cc_alloc(size_t n);
char *cc_strdup(const char *s);
char *cc_strndup(const char *s, size_t n);
char *cc_strf(const char *fmt, ...);
void cc_arena_reset(void);

extern char cc_errmsg[1024];
typedef struct JFrame {
    jmp_buf jb;
    struct JFrame *prev;
} JFrame;
extern JFrame *cc_jtop;
void cc_raise(const char *fmt, ...);
void cc_reraise(void);

/* finally: set raised=0; CC_TRY { body } CC_CATCH { raised=1 } CC_END; cleanup; if (raised) cc_reraise();
   Do not return out of a CC_TRY body. Locals written in the body and read in the catch must be volatile. */
#define CC_TRY(frame) do { JFrame frame; frame.prev = cc_jtop; cc_jtop = &frame; \
    if (setjmp(frame.jb) == 0) {
#define CC_CATCH(frame) cc_jtop = frame.prev; } else { cc_jtop = frame.prev;
#define CC_END } } while (0)

/* ---------- maps ---------- */
typedef struct Map {
    char **keys;
    void **vals;
    int n, cap;
} Map;
void map_init(Map *m);
void *map_get(const Map *m, const char *k);
void map_put(Map *m, const char *k, void *v);
int map_has(const Map *m, const char *k);
void map_del(Map *m, const char *k);
void map_clear(Map *m);
void map_put_int(Map *m, const char *k, int v);
int map_int(const Map *m, const char *k, int def);
void set_add(Map *m, const char *k);
int set_has(const Map *m, const char *k);

typedef struct Strs {
    char **s;
    int n, cap;
} Strs;
void strs_init(Strs *s);
void strs_add(Strs *s, const char *v);
void strs_clear(Strs *s);
int strs_has(const Strs *s, const char *v);

/* ---------- types ---------- */
typedef struct Node Node;
typedef struct Type Type;
typedef struct Field {
    char *name;
    int off;
    Type *ty;
    int is_bit;
    int bpos, bwidth;
} Field;
struct Type {
    char kind[12]; /* int void bit ptr array struct fptr */
    int size;
    int sign;
    Type *base;
    int is_vol;
    int is_const;
    int is_far;
    int is_huge;
    int nbytes;    /* array byte length; 0 if unknown */
    int esz;       /* optional element stride, 0 if absent */
    Field *fields;
    int nfields;
    char *sname;
    Type **params;
    int nparams;
    int is_func;   /* FType: is_ptr() is always false */
};
Type *type_new(const char *kind, int size, int sign);
Type *type_ptr(Type *base, int far, int huge);
int ty_is_ptr(const Type *t);
int ty_is_bit(const Type *t);
Type *cc_type(Node *node, Map *typedefs);
Field *type_field(const Type *t, const char *name);
Field *type_bit(const Type *t, const char *name);

/* ---------- AST ----------
   List links use next. For.next is next_for (the third clause).
   ID/Decl/Label/Goto name is char *name.
   ArrayRef/FuncCall/StructRef ".name" node is name_n.
   Constant.type is const_type; Constant.value is value.
   StructRef.op is "." or "->". Assignment.op includes "=".
   Compound.block_items is block. Case/Default statements are stmts.
   A resolved type node is NK_TNode with resolved set. */
typedef enum NKind {
    NK_ID, NK_Constant, NK_BinaryOp, NK_UnaryOp, NK_Cast, NK_FuncCall,
    NK_ArrayRef, NK_StructRef, NK_TernaryOp, NK_Assignment, NK_Compound,
    NK_If, NK_For, NK_While, NK_DoWhile, NK_Switch, NK_Case, NK_Default,
    NK_Return, NK_Goto, NK_Label, NK_Break, NK_Continue, NK_Decl,
    NK_FuncDef, NK_TypeDecl, NK_PtrDecl, NK_ArrayDecl, NK_FuncDecl,
    NK_Struct, NK_Pragma, NK_InitList, NK_ExprList, NK_ParamList,
    NK_IdentifierType, NK_Typename, NK_Typedef, NK_DeclList, NK_FileAST,
    NK_TNode, NK_Empty
} NKind;
const char *nk_name(NKind k);

struct Node {
    NKind kind;
    Node *next;
    char *name;
    char *op;
    char *value;
    char *const_type;
    Node *left, *right;
    Node *expr;
    Node *cond, *iftrue, *iffalse;
    Node *lvalue, *rvalue;
    Node *name_n;
    Node *subscript;
    Node *field;
    Node *to_type;
    Node *args;
    Node *block;
    Node *init;
    Node *next_for;
    Node *stmt;
    Node *type;
    Node *bitsize;
    Node *decls;
    Node *params;
    Node *dim;
    Node *body;
    Node *decl;
    Node *exprs;
    Node *stmts;
    char *pragma;
    char **quals; int nquals;
    char **storage; int nstorage;
    char **funcspec; int nfuncspec;
    char **idnames; int nidnames;
    Type *resolved;
    int coord;
};
Node *node_new(NKind k);
Node *n_id(const char *name);
Node *n_int(int v);
Node *n_const(const char *ty, const char *value);
Node *n_binop(const char *op, Node *l, Node *r);
Node *n_unary(const char *op, Node *e);
Node *n_cast_t(Type *t, Node *e);
Node *n_call(Node *name, Node *args_list);
Node *n_index(Node *base, Node *sub);
Node *n_asg(const char *op, Node *lv, Node *rv);
Node *node_clone(Node *n);
int nk(const Node *n, NKind k);
int is_binop(const Node *n, const char *op);
int is_unop(const Node *n, const char *op);
int list_len(const Node *n);

typedef struct NVec { Node **p; int n, cap; } NVec;
void nvec_init(NVec *v);
void nvec_add(NVec *v, Node *n);
void finder_collect(Node *root, NKind k, NVec *out);
int finder_any(Node *root, NKind k);

/* ---------- operands / vars / cache ----------
   val is a register, an immediate, or a near address.
   seg < 0 means the attribute is absent. sym NULL means absent.
   kind "" means there is no operand. */
typedef struct Op {
    char kind[8];
    int val;
    int size;
    int sign;
    Type *ty;
    char *sym;
    int disp;
    int seg;
    int last;
    int callres;
    char *mdsrc;
    int tmpaddr;        /* the address register is a temporary the read may step */
} Op;
Op op_none(void);
int g_lcval(Node *e, long long *out);
Op op_reg(int r, int size);
Op op_imm(int v, int size, const char *sym);
Op op_mem(int addr, int size);
Op op_ind(int r, int disp, int size);
int op_ok(const Op *o);

typedef struct Var {
    char *name;
    Type *ty;
    char where[8]; /* reg mem home func */
    int has_reg, reg;
    int has_addr, addr;
    int has_bit, bit;
    int has_page, page;
    int soff;
    int frame;
    int has_live, live_reg;
} Var;
Var *var_new(const char *name, Type *ty, const char *where);

/* Cache tuple. nfields is len(tuple). how_set is 0 when c[3] is None.
   cls_set is 0 when the 6th element is None (the slot still exists if nfields>=6).
   genid changes on every write so "is c" identity checks work via alukx_id. */
typedef struct Cache {
    int on;
    char kind[8];
    int key_int;
    int ival;
    char name[96];
    int size;
    int how_set;
    char how[72];
    int tick;
    int nfields;
    int cls_set;
    char cls[24];
    int has6;
    int extra;
    unsigned genid;
} Cache;

typedef struct Opt {
    int is_str;
    int b;
    char *s;
} Opt;
typedef struct OptVal {
    int present;
    int is_str;
    int b;
    const char *s;
} OptVal;

typedef struct Move {
    int dst;
    int is_stk;
    int src;
    char *stk;
} Move;
typedef struct ScrBlock {
    Node *blk;
    char *names[24];
    Type *types[24];
    int n;
} ScrBlock;
typedef struct AddrImm {
    int val;
    char *nm;
    int has_pg, pg;
} AddrImm;

/* has_flags/flags_reg is the register that set the condition codes.
   fn_far is the function's call distance. Bitmasks cover r0..r15. */
typedef struct Gen Gen;
struct Gen {
    Map *typedefs;
    Map *globals;
    Map vars, uses, id_count, stackvars, opts;
    Map params, const_ptrs, zo_vars, zo_bvars, addr_taken;
    Map file_aliased, plain_aliased, isr_calls;
    Map frame_names;
    int has_frame_names;
    char **out;
    int nout, out_cap;
    int lab;
    char *fname;
    Type *rettype;
    int has_calls;
    int real_calls;   /* INLCALL: a call that is not an inline function */
    uint16_t busy, regvars, home_live, holds;
    Cache cache[16];
    int has_flags, flags_reg;
    int cmpval_in;      /* CMPVAL/BASGV: inside a word &, |, ^ with a 0/1 operand */
    int tern_nozo;      /* TERNCALLRV: the arms of the ternary being built load 0 and ~0 as immediates */
    Node *tern_arg;     /* TERNARG0: the ternary being passed as a whole call argument */
    int saved[24], nsaved;
    Strs homed, frame, stackpar, ovf_homes;
    int loopdepth;
    int docond;
    int in_args;
    int lrvk;                           /* FARK2RV: a constant for a long register variable is loading */
    Move moves[40];
    int nmoves;
    ScrBlock scr[32];
    int nscr;
    int fn_far;
    const char *isr;
    int boot_save;
    int fsize;
    char *endlab;
    char *last_emitted;
    unsigned alukx_id[16];
    int alukx_on[16];
    int fnop;
    char *fshold[16];
    int tick;
    int has_lastalloc, lastalloc;
    Node *scrdead_if; int scrdead_r[24], scrdead_n; /* SCRCMPDEAD: if whose compare frees its scratch locals */
    int regcopyv; /* REGCOPYV: evaluating `vol = ~v`, v a byte register variable in R8/R9 */
    int andr, andw, logr;
    int has_req_op;
    Op req_op;
    int has_req_class;
    char req_class[16];
    int has_div_k, div_k_r, div_k_v, div_k_stmt;
    int stmt_no;
    int swloop_scope;  /* SWLOOP scoped pragma region */
    int kcmpall; int reloadpref; int lastv_on[16]; int lastv_addr[16];
    int ifreload_next; int kcmpany;
    int callstkeep;    /* CALLSTKEEP scoped pragma: a stored byte call result keeps its st descriptor */
    int bcmpiram;      /* BCMPIRAM scoped pragma: a byte compared with internal-RAM memory is not held */
    int bitwb;         /* BITWB scoped pragma: byte regvar in R6/R7 = bit is movb rlN,#0; bmov rN.0,bit */
    int lshr16z;       /* LSHR16Z scoped pragma: unsigned u32 >> 16 zeroes hi word with mov rH, [0xFF1C] */
    int rfwantp;       /* RFWANTP scoped pragma: right-first binary op passes parameter want to left operand */
    int sfrmvesfr;     /* SFRMVESFR scoped pragma: allow mov SFR, [ESFR] in sfr_nearfar */
    int lconstw;       /* LCONSTW scoped pragma: load 32-bit constant into pair before extracting word */
    int rvstore;       /* RVSTORE scoped pragma: word regvar stored to mem copies via scratch reg first */
    int widprot;       /* WIDPROT scoped pragma: g_widen avoids registers holding a loaded word variable */
    int wload67_force; /* WLOAD67 scoped pragma: also extend indirect byte struct fields into r6/r7 via scratch */
    int cmpromxb;      /* CMPROMXB scoped pragma: CMPROMX also applies to XRAM byte compared with ROM */
    int pdcmppre;      /* PDCMPPRE scoped pragma: PDCMPL also pre-evaluates *p RHS when LHS is ++global */
    int memmmsi;       /* MEMMMSI scoped pragma: MEMMMS also applies to *arr[i].field near pointer */
    int hugefpc;       /* HUGEFPC scoped pragma: call through ROM fn_t array via rt_lload_far (3FBB4) + DPP0 restore */
    int farextp;       /* FAREXTP scoped pragma: direct movbz into arg reg & combined extp #2 for ++paged byte */
    int priorreg;      /* PRIORREG scoped pragma: regvar = _prior(x) emits prior rV, rT directly */
    int noepi;         /* NOEPI scoped pragma: omit unreachable epilogue after trailing unconditional jump */
    int lbrclr;        /* LBRCLR scoped pragma: clear register cache on entering next if body (long-branch trampoline) */
    int noxrnp;        /* NOXRNP scoped pragma: disable XRNP cache drop on XRAM 0xE000..0xE7FF byte stores */
    int novolb;        /* NOVOLB scoped pragma: do not set @vol descriptor on 1-byte volatile store from reg */
    int cmpwreg;       /* CMPWREG scoped pragma: load memory word RHS of word compare into a scratch register */
    int swsort;        /* SWSORT scoped pragma: sort switch case tests ascending (bypass F.SWSRC) */
    int swdefjmp;      /* SWDEFJMP scoped pragma: keep switch default jump to return label as jmpr/jmpa */
    int lshrptr;       /* LSHRPTR scoped pragma: unsigned 32-bit mem >>= k calls rt_lshr_ptr (0x3FB78) */
    int lzero;         /* LZERO scoped pragma: reuse cached 0 in pair low register when loading 0L */
    int zxind;         /* ZXIND scoped pragma: unsigned word read through pointer widened to long arg via r4:r5 */
    int stmt_divs[40], nstmt_divs;
    int has_mdl, mdl_r, mdl_line, mdl_stmt;
    int has_lmd, lmd_lo, lmd_hi, lmd_line, lmd_stmt, lmd_svw;   /* LMDPROT */
    unsigned st_gid[16]; int st_lseq[16], st_call[16];   /* BSTEND: cache generation, statement position, call-result flag of a byte store */
    int cmpromx_on[16], cmpromx_int[16], cmpromx_ival[16];
    char cmpromx_name[16][96];
    int cmpz_on[16], cmpz_line[16], cmpz_has_n[16], cmpz_n[16];
    char cmpz_name[16][96];
    int vol_at_on[16], vol_at[16];
    int vol_of_on[16], vol_of_addr[16], vol_of_line[16];
    char *brk;
    char *cont;                         /* continue target of the innermost loop */
    Node *next_stmt;
    int kc_ok, ltrunc, no_mask, bc_stmt;
    int kc_zero_store;   /* LHIMARK: a const lookup for a store to memory */
    int inl, inl_at;
    char *inl_fn;
    int inl_lo[48], inl_hi[48], ninl;
    int cur_deref;
    Node *cur_rv_assign;
    int has_cur_rv_target, cur_rv_target;
    int store_mem_rhs;              /* evaluating the right side of a store to a memory variable */
    int wid_rv;
    int has_last_assign_src, last_assign_src;
    int in_chainrb;
    int hugeld_on, hugeld_r;
    int hugeld_line;
    int andb_depth;
    int last_ind_on, last_ind_r, last_ind_a, last_ind_line, last_ind_disp;
    AddrImm *addr_imm;
    int naddr_imm, cap_addr_imm;
    int symk[16], nsymk;            /* SYMADDRK: internal-RAM object addresses loaded as immediates */
    Node *bcl;
    char *nocache_name;
    int has_crv, crv_reg, crv_from, crv_line;
    int swtab_n;
    int ret_zo;
    Node *fd_body;
    Map live_last; int live_ready;
    Map live_rd;   /* KCMPLDW: last read per variable, 2*stmt (statement) or 2*stmt+1 (branch condition); loops: LIVE_INF */
    Node *tnest[48];
    int ntnest;
    int asgval;
    int has_cur_arg, cur_arg;
    int fpcall;
    int nmd_pair, md_pair[4];
    int nhugepair, hugepair[4];
    int has_arg_want, arg_want;
    int widen_in_place;
    int has_live_reg;
    /* cache_ord[r] is the insertion sequence of cache[r]; 0 means empty. */
    int cache_seq;
    int cache_ord[16];
    /* RETGTC: a register's cache entry as it was before its last clobber, and the output line count then */
    Cache clob_prev[16];
    int clob_ord[16], clob_n[16];
};
extern Node *st_cur_node;   /* BSTEND (gen.c) */
extern int st_cur_cond;


extern Map g_inlines;

Gen *g_new(Map *typedefs, Map *globals);
void g_emit(Gen *g, const char *s);
void g_emitf(Gen *g, const char *fmt, ...);
void g_out_raw(Gen *g, const char *s);
char *g_out_pop(Gen *g);
void g_label(Gen *g, const char *l);
char *g_newlab(Gen *g);
void g_release_fshold(Gen *g);

Cache *cache_get(Gen *g, int r);
void cache_del(Gen *g, int r);
void cache_clear(Gen *g);
void cache_drop_vars(Gen *g);
void cache_put(Gen *g, int r, const Cache *c);
void cache_put_const(Gen *g, int r, int val, int size, const char *how, int how_set, int tick);
void cache_put_var(Gen *g, int r, const char *name, int size, const char *how, const char *cls);
void cache_put_rv8(Gen *g, int r, const char *name);
void cache_copy(Gen *g, int dst, int src);
void cache_set_how(Gen *g, int r, const char *how);
void cache_add_extra(Gen *g, int r, int extra);
int cache_iter(Gen *g, int prev);
int cache_key_eq(const Cache *c, int key_int, int ival, const char *sval);
int cache_how_is(const Cache *c, const char *how);

int busy_has(const Gen *g, int r);
void busy_add(Gen *g, int r);
void busy_del(Gen *g, int r);
int reg_has(const Gen *g, int r);
void reg_add(Gen *g, int r);
void reg_del(Gen *g, int r);
int hold_has(const Gen *g, int r);
int home_has(const Gen *g, int r);
void home_del(Gen *g, int r);

void g_setdesc(Gen *g, int r, const char *name, int size, const char *how, const char *cls);
void g_free(Gen *g, Op op);
void g_clobber(Gen *g, int r);
int g_protected(Gen *g, int r, int size);
int g_alloc(Gen *g, int size, unsigned avoid, int protect);
int g_find_cached(Gen *g, const char *kind, int key_int, int ival, const char *sval, int size, const char *spell);
int g_st_straight(Gen *g, int addr);
void g_hold(Gen *g, int r);
void g_release_holds(Gen *g);
Var *g_lookup(Gen *g, const char *name);
OptVal opt_get(Gen *g, const char *k);
int opt_true(Gen *g, const char *k);
void opt_set_bool(Gen *g, const char *k, int b);
void opt_set_str(Gen *g, const char *k, const char *s);
void opt_del(Gen *g, const char *k);
int stmt_divs_has(Gen *g, int v);
int g_kcmped(Gen *g, int r, const char *name);
int g_kcmpedw(Gen *g, int r, const char *name);
int g_cmped(Gen *g, int r);
int g_mdl_live(Gen *g, int r);
int g_lmd_live(Gen *g);

char **g_function(Gen *g, Node *fd, int *nlines);

/* statements */
void g_stmt(Gen *g, Node *s);
void g_expr_stmt(Gen *g, Node *e);
int g_ends_with_return(Gen *g);
int g_cpu21_hazard(Gen *g, int b3);

/* expressions and assignment. want < 0 means no requested register.
   g_assignment returns a register, or -1 when it does not. */
int g_assignment(Gen *g, Node *a);
void g_assign_to(Gen *g, Var *v, Node *rhs);
void g_incdec(Gen *g, Node *lv, int d);
void g_invalidate_var(Gen *g, const char *name);
int g_reads_mem(Gen *g, Node *e);
Node *g_or_prop(Gen *g, Node *e, char **nocache);
Type *g_etype(Gen *g, Node *e);
Op g_expr(Gen *g, Node *e, int size, int want, int narrow);
Op g_widen(Gen *g, Op op, int size, int want);
void g_alu(Gen *g, const char *op, Op dst, Op src, int size, int sign);
char *g_src_text(Gen *g, Op src, int size, int short_, int mov);
void g_to_reg(Gen *g, Op op, int r, int size, int zo);
int g_to_some_reg(Gen *g, Op op, int size, int zo);
int g_to_owned_reg(Gen *g, Op op, int size, int want, int zo);
Op g_addr_operand(Gen *g, Node *ae);
Op g_far_addr(Gen *g, Node *ae);
char *g_ind_text(Gen *g, Op a);
void g_call(Gen *g, Node *e);
int g_is_simple(Gen *g, Node *e);
unsigned g_busy_tmp(Gen *g);

/* conditions. BitLeaf.ok == 0 means there is no bit leaf.
   is_mask uses mask_expr and mask_bit. Otherwise addr holds "0xXXXX.N". */
typedef struct BitLeaf {
    int ok;
    int positive;
    int is_mask;
    char addr[32];
    Node *mask_expr;
    int mask_bit;
} BitLeaf;
void g_cond(Gen *g, Node *e, const char *lab, int jump_if, const char *fall);
void g_soft_label(Gen *g, const char *l);
void g_and_label(Gen *g, const char *l, int mark);
int g_is_not(const Node *e);
int g_is_op(const Node *e, const char *op);
int pdcmp_ok(Gen *g, Node *r, int size);
void g_clobber_retarget(Gen *g, int r);
void sp_shift(Gen *g, int n);
int real_call(Node *e);
int wnarrow67_var(Gen *g, Node *e);
int byte8_var(Gen *g, Node *e);
int wload67_rhs(Gen *g, Var *v, Node *rhs);
Op pdcmp_rhs(Gen *g, Node *x, int lreg, int size);
BitLeaf g_bit_leaf(Gen *g, Node *e);
int g_plain_bit(Gen *g, Node *e);
char *g_bit_addr(Gen *g, BitLeaf b);
int g_bitchain(Gen *g, Node *e, int top, int flat); /* -1 if None */
char *g_cond_leaf(Gen *g, Node *e);
void g_R(Gen *g, Node *e, const char *T, const char *F, int top, int left);
void g_leaf_jump(Gen *g, Node *e, const char *lab, int when);

/* longs. kind is "pair", "mem", or "imm". */
typedef struct LVal {
    char kind[8];
    int lo, hi, owned;
    unsigned imm;
    int addr;
} LVal;
int g_is_long(Gen *g, Node *e);
int g_is_address(Gen *g, Node *e);
LVal g_lalloc(Gen *g, int want);
void g_lfree(Gen *g, LVal x);
LVal g_lexpr(Gen *g, Node *e, int want);
LVal g_lpair(Gen *g, Node *e, int want);
void g_lstore_indirect(Gen *g, Node *addr, Node *e);
void g_lassign(Gen *g, Var *v, Node *e);
int g_lcompare(Gen *g, Node *e, const char *lab, int when);
int pmrf_applies(Gen *g, Node *e);
LVal g_ltrunc(Gen *g, Node *e, int want);

void desugar_body(Gen *g, Node *body, Map *env);

/* ---------- values / names / driver ---------- */
int cval(Node *e, int *out);
void cval_set_typedefs(Map *t);
int cast_is_long(Node *e);
int cmp_op(const char *op);
const char *cc_ccmap(const char *op, int sign);
const char *cc_negcmp(const char *op);
char *cc_h16(int v);
char *cc_h8(int v);
char *cc_rname(int r, int size);
int cc_near_addr(int phys);
void cc_phys_of_name(const char *name, int *phys, int *bit, int *has_bit);
void cc_func_load(const char *name, int *off, int *seg, int *off16);
void cc_run_reset(void);
void cc_run_set(const char *name, int run);
void cc_func_target(const char *name, int *off, int *seg, int *off16);
char *cc_helper_calls(int seg, int off16);
int cc_vmap_swtab(int toff);
void cc_vmap_load(int ver);
int cc_vmap_active(void);
int cc_vmap_code(int off, const char *name);
void cc_vmap_data(int ph, int bit, int has_bit, const char *name, int *oph, int *obit);
int cc_vmap_swtab_to(int toff);
char *cc_vmap_helper(int seg, int off16);
char **cc_prepared_lines(int *n);

typedef struct FnResult {
    char *name;
    int err;
    char *errmsg;
    char **lines;
    int nlines;
    AddrImm *addr_imm;   /* &object immediates taken in the function (for --units ANN records) */
    int naddr_imm;
    int run;             /* run address (`#pragma c166cc run ADDR`): the code is copied there and run; -1 none */
} FnResult;
typedef struct FileResult {
    FnResult *fn;
    int n;
    char *err;
} FileResult;
FileResult cc_compile_file(const char *path, const char *only);
Node *cc_parse_file(const char *path);

char **cc_peephole(char **lines, int *n);
char **cc_merge_extr(char **lines, int n, int *nout);
char **cc_relax(char **lines, int n, int org, int *nout);
int cc_assemble_lines(char **lines, int n, int org, unsigned char **out, int *len, char *err, size_t errcap);
/* Jump-table words from '; SWTAB <base> <index> <label>' comments. */
int cc_swtab_words(char **lines, int n, int org, int *out_addr, unsigned *out_word, int cap);
/* Label pcs for the same line list. Caller frees each name and both arrays. */
int cc_layout_labels(char **lines, int n, int org, char ***names, int **pcs, int *nout);

/* Hand-written asm: binding substitution, version conditionals, operand translation.
   Returned text is malloc'd; the caller frees it. */
char *cc_asm_text(const char *text);
char *cc_asm_preprocess(const char *text, int ver);
char *cc_asm_translate(const char *text);
char *cc_asm_symbols(const char *text, int org);
void cc_asm_file_labels(char **names, const int *pcs, int n);   /* n < 0: start of a file */
extern int cc_asm_collect;                                         /* first (label) pass over a file */

void cc_dpp_reset(void);
extern Map g_fndist; /* driver.c: FNDIST function call distances of the current file */
#endif
