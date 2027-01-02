#include <stdint.h>
#include "c166cc.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int LPAIRS[3][2] = {{4, 5}, {10, 11}, {2, 3}};

static int parse_full(const char *s, long long *out) {
    char buf[64];
    size_t n;
    char *end = NULL;
    unsigned long long v;
    if (!s) return 0;
    n = strlen(s);
    while (n && (s[n - 1] == 'u' || s[n - 1] == 'U' || s[n - 1] == 'l' || s[n - 1] == 'L')) n--;
    if (!n || n >= sizeof buf) return 0;
    memcpy(buf, s, n);
    buf[n] = 0;
    if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X'))
        v = strtoull(buf, &end, 16);
    else if (buf[0] == '0' && (buf[1] == 'b' || buf[1] == 'B'))
        v = strtoull(buf + 2, &end, 2);
    else if (buf[0] == '0' && (buf[1] == 'o' || buf[1] == 'O'))
        v = strtoull(buf + 2, &end, 8);
    else
        v = strtoull(buf, &end, 10);
    if (!end || *end) return 0;
    *out = (long long)v;
    return 1;
}

static int is_long_const(Node *e) {
    const char *s;
    long long v = 0;
    if (!nk(e, NK_Constant) || !e->const_type || strcmp(e->const_type, "int") != 0 || !e->value)
        return 0;
    for (s = e->value; *s; s++)
        if (*s == 'l' || *s == 'L') return 1;
    if (!parse_full(e->value, &v)) return 0;
    return v > 0xFFFF;
}

static int lcval(Node *e, long long *out);
int g_lcval(Node *e, long long *out) {
    return lcval(e, out);
}
static int lcval(Node *e, long long *out) {
    if (!e) return 0;
    if (nk(e, NK_Constant) && e->const_type && strcmp(e->const_type, "int") == 0)
        return parse_full(e->value, out);
    if (is_unop(e, "-")) {
        long long v;
        if (!e->expr || !lcval(e->expr, &v)) return 0;
        *out = -v;
        return 1;
    }
    if (nk(e, NK_Cast)) return e->expr && lcval(e->expr, out);
    if (nk(e, NK_BinaryOp) && e->op && e->left && e->right &&
        (!strcmp(e->op, "|") || !strcmp(e->op, "&") || !strcmp(e->op, "^") ||
         !strcmp(e->op, "+") || !strcmp(e->op, "-") || !strcmp(e->op, "*") ||
         !strcmp(e->op, "<<") || !strcmp(e->op, ">>"))) {
        long long a, b;
        /* LMULRT: a product with a 32-bit cast operand (`(uint32)k1 * k2`) is multiplied at run time, `mov r4,#k1;
         * mov r2,#k2; mulu r4,r2` (069 f_30030 0x302F4, f_5E538 0x5E5A4; 037 0x2F1DA, 0x53B62) */
        if (F.LMULRT && !strcmp(e->op, "*") && (cast_is_long(e->left) || cast_is_long(e->right))) return 0;
        if (!lcval(e->left, &a) || !lcval(e->right, &b)) return 0;
        if (!strcmp(e->op, "|")) *out = (long long)((unsigned long long)a | (unsigned long long)b);
        else if (!strcmp(e->op, "&")) *out = (long long)((unsigned long long)a & (unsigned long long)b);
        else if (!strcmp(e->op, "^")) *out = (long long)((unsigned long long)a ^ (unsigned long long)b);
        else if (!strcmp(e->op, "+")) *out = (long long)((unsigned long long)a + (unsigned long long)b);
        else if (!strcmp(e->op, "-")) *out = (long long)((unsigned long long)a - (unsigned long long)b);
        else if (!strcmp(e->op, "*")) *out = (long long)((unsigned long long)a * (unsigned long long)b);
        else if (!strcmp(e->op, "<<")) {
            if (b < 0 || b >= 63) *out = 0;
            else *out = (long long)((unsigned long long)a << (unsigned)b);
        } else {
            if (b < 0 || b >= 63) *out = a < 0 ? -1 : 0;
            else *out = a >> (unsigned)b;
        }
        return 1;
    }
    return 0;
}

static int ends_u(const char *s) {
    char buf[64];
    size_t n, i;
    if (!s) return 0;
    n = strlen(s);
    if (n >= sizeof buf) n = sizeof buf - 1;
    for (i = 0; i < n; i++) buf[i] = (char)tolower((unsigned char)s[i]);
    buf[n] = 0;
    while (n && buf[n - 1] == 'l') buf[--n] = 0;
    return n && buf[n - 1] == 'u';
}

static LVal lv_clear(void) {
    LVal x;
    memset(&x, 0, sizeof x);
    return x;
}
static LVal lv_pair(int lo, int hi, int owned) {
    LVal x = lv_clear();
    snprintf(x.kind, sizeof x.kind, "pair");
    x.lo = lo;
    x.hi = hi;
    x.owned = owned;
    return x;
}
static LVal lv_mem(int addr) {
    LVal x = lv_clear();
    snprintf(x.kind, sizeof x.kind, "mem");
    x.addr = addr;
    x.lo = addr;
    return x;
}
static LVal lv_imm(unsigned imm) {
    LVal x = lv_clear();
    snprintf(x.kind, sizeof x.kind, "imm");
    x.imm = imm;
    return x;
}
static LVal lv_far(int page, int addr) {
    LVal x = lv_clear();
    snprintf(x.kind, sizeof x.kind, "far");
    x.lo = page;
    x.hi = addr;
    x.addr = addr;
    return x;
}
static LVal lv_wreg(int r) {
    LVal x = lv_clear();
    snprintf(x.kind, sizeof x.kind, "reg");
    x.lo = r;
    return x;
}
static int is_kind(LVal x, const char *k) { return strcmp(x.kind, k) == 0; }

static int is_param_reg(int r) {
    int i;
    for (i = 0; i < PARAM_N; i++)
        if (PARAM_REGS[i] == r) return 1;
    return 0;
}
static int pair_is(int lo, int hi) {
    int i;
    for (i = 0; i < 3; i++)
        if (LPAIRS[i][0] == lo && LPAIRS[i][1] == hi) return 1;
    return 0;
}
static int candidate_pair(Gen *g, int want, int *lo, int *hi) {
    int i;
    if (want >= 0 && !busy_has(g, want) && !busy_has(g, want + 1)) {
        *lo = want;
        *hi = want + 1;
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (!busy_has(g, LPAIRS[i][0]) && !busy_has(g, LPAIRS[i][1])) {
            *lo = LPAIRS[i][0];
            *hi = LPAIRS[i][1];
            return 1;
        }
    }
    return 0;
}
static int zhi_cached(Gen *g, int want) {
    int lo, hi;
    Cache *c;
    if (!F.LZHI) return 0;
    if (!candidate_pair(g, want, &lo, &hi)) return 0;
    c = cache_get(g, hi);
    return c && strcmp(c->kind, "const") == 0 && c->ival == 0 && c->size == 2;
}
static void cache_const4(Gen *g, int r, int val) {
    Cache c;
    memset(&c, 0, sizeof c);
    snprintf(c.kind, sizeof c.kind, "const");
    c.key_int = 1;
    c.ival = val & 0xFFFF;
    c.size = 2;
    c.nfields = 4;
    cache_put(g, r, &c);
}
static void cache_zero_hi(Gen *g, int hi) {
    cache_put_const(g, hi, 0, 2, F.CACHE_ZERO_HIGH_WORDS ? "lzhi" : NULL, F.CACHE_ZERO_HIGH_WORDS, g->stmt_no);
}

static char *amem(unsigned addr) {
    if (addr >= 0x10000) return cc_strf("[0x%05X]", addr & 0x1FFFF);
    return cc_strf("[0x%04X]", addr & 0xFFFF);
}
static void lsrc(Gen *g, LVal r, char *lo, size_t nlo, char *hi, size_t nhi) {
    if (is_kind(r, "imm")) {
        char *a = g_src_text(g, op_imm((int)(r.imm & 0xFFFF), 2, NULL), 2, 1, 0);
        snprintf(lo, nlo, "%s", a);
        a = g_src_text(g, op_imm((int)((r.imm >> 16) & 0xFFFF), 2, NULL), 2, 1, 0);
        snprintf(hi, nhi, "%s", a);
        return;
    }
    if (is_kind(r, "mem")) {
        snprintf(lo, nlo, "%s", amem((unsigned)r.addr));
        snprintf(hi, nhi, "%s", amem((unsigned)r.addr + 2));
        return;
    }
    snprintf(lo, nlo, "r%d", r.lo);
    snprintf(hi, nhi, "r%d", r.hi);
}
static void src_mov(Gen *g, unsigned imm, char *buf, size_t n) {
    char *s = g_src_text(g, op_imm((int)(imm & 0xFFFF), 2, NULL), 2, 1, 1);
    snprintf(buf, n, "%s", s);
}

static int long_simple(Gen *g, Node *e) {
    int c = 0;
    if (!e) return 0;
    if (F.SIMPLE_DEREF && is_unop(e, "*") && e->expr && nk(e->expr, NK_ID)) {
        Var *v = map_get(&g->vars, e->expr->name);
        if (v && strcmp(v->where, "reg") == 0) return 1;
    }
    if (F.LREGNARROW && nk(e, NK_ID)) {
        Var *v = map_get(&g->vars, e->name);
        if (v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size < 4 && !ty_is_ptr(v->ty)) return 0;
    }
    if (g_is_simple(g, e) || cval(e, &c)) return 1;
    return 0;
}
static Node *strip_cast(Node *e) {
    while (e && nk(e, NK_Cast)) e = e->expr;
    return e;
}
static Node *addr_id(Node *e) {
    if (!e) return NULL;
    if (nk(e, NK_ID)) return e;
    if (is_unop(e, "&") && e->expr && nk(e->expr, NK_ID)) return e->expr;
    return NULL;
}
static Node *as_u32(Node *e) { return n_cast_t(type_new("int", 4, 0), e); }
static Var *ptr_base0(Gen *g, Node *ae) {
    int c = 0;
    if (is_binop(ae, "+") && cval(ae->right, &c) && c == 0) ae = ae->left;
    while (ae && nk(ae, NK_Cast)) ae = ae->expr;
    if (ae && nk(ae, NK_ID)) {
        Var *v = g_lookup(g, ae->name);
        if (v && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && !v->ty->is_far)
            return v;
    }
    return NULL;
}
static int ids_has(Node *e, const char *name) {
    NVec v;
    int i;
    nvec_init(&v);
    finder_collect(e, NK_ID, &v);
    for (i = 0; i < v.n; i++)
        if (v.p[i]->name && strcmp(v.p[i]->name, name) == 0) return 1;
    return 0;
}
static const char *lstrip(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}
static int last_is(Gen *g, const char *s) {
    if (g->nout <= 0) return 0;
    return strcmp(lstrip(g->out[g->nout - 1]), s) == 0;
}
static int last_starts(Gen *g, const char *pfx) {
    if (g->nout <= 0 || !pfx) return 0;
    return strncmp(lstrip(g->out[g->nout - 1]), pfx, strlen(pfx)) == 0;
}
static void replace_first(Gen *g, const char *old, const char *neu) {
    char *s, *p, buf[512];
    size_t pre, o, n;
    if (g->nout <= 0) return;
    s = g->out[g->nout - 1];
    p = strstr(s, old);
    if (!p) return;
    pre = (size_t)(p - s);
    o = strlen(old);
    n = strlen(neu);
    if (pre + n + strlen(p + o) >= sizeof buf) cc_raise("line too long");
    memcpy(buf, s, pre);
    memcpy(buf + pre, neu, n);
    memcpy(buf + pre + n, p + o, strlen(p + o) + 1);
    g->out[g->nout - 1] = cc_strdup(buf);
}
static void clobber_caller(Gen *g) {
    int i;
    for (i = 0; i < SCRATCH_N; i++) g_clobber(g, SCRATCH[i]);
    for (i = 0; i < PARAM_N; i++) g_clobber(g, PARAM_REGS[i]);
}
static void md_set(Gen *g, int lo, int hi) {
    g->md_pair[0] = lo;
    g->md_pair[1] = hi;
    g->md_pair[2] = g->nout;
    g->nmd_pair = 3;
}
static void md_clr(Gen *g) { g->nmd_pair = 0; }
static int md_hit(Gen *g, int lo, int hi) {
    return F.LMUL && g->nmd_pair >= 3 && g->md_pair[2] == g->nout &&
           g->md_pair[0] == lo && g->md_pair[1] == hi;
}
static void emit_helper(Gen *g, int seg, int off) {
    char buf[64];
    snprintf(buf, sizeof buf, "%s", cc_helper_calls(seg, off));
    g_emit(g, buf);
}

static Node *word_operand(Gen *g, Node *x) {
    long long c;
    if (!x) return NULL;
    if (lcval(x, &c)) {
        if ((is_long_const(x) && c > 0xFFFF) || c < 0 || c > 0xFFFF) return NULL;
        return x;
    }
    while (nk(x, NK_Cast) && g_is_long(g, x)) x = x->expr;
    if (!x || g_is_long(g, x)) return NULL;
    return x;
}

int g_is_long(Gen *g, Node *e) {
    Type *t;
    int raised = 0;
    if (F.ADDRNL && is_unop(e, "&")) return 0;
    CC_TRY(jf) {
        t = g_etype(g, e);
    } CC_CATCH(jf) {
        raised = 1;
        t = NULL;
    } CC_END;
    if (raised || !t) return 0;
    return t->size == 4;
}

int g_is_address(Gen *g, Node *x) {
    Var *v;
    if (is_unop(x, "&") && nk(x->expr, NK_ID)) return 1;
    if (!nk(x, NK_ID)) return 0;
    v = g_lookup(g, x->name);
    return v && strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") == 0;
}

/* the high register g_lalloc(want) would pick, or -1 */
static int lalloc_peek_hi(Gen *g, int want) {
    int i;
    if (want >= 0 && !busy_has(g, want) && !busy_has(g, want + 1)) return want + 1;
    for (i = 0; i < 3; i++)
        if (!busy_has(g, LPAIRS[i][0]) && !busy_has(g, LPAIRS[i][1])) return LPAIRS[i][1];
    return -1;
}

static LVal lalloc_pick(Gen *g, int want, int clobber);
LVal g_lalloc(Gen *g, int want) { return lalloc_pick(g, want, 1); }
static LVal lalloc_pick(Gen *g, int want, int clobber) {
    int lo = 0, hi = 0, i, found = 0;
    if (want >= 0 && !busy_has(g, want) && !busy_has(g, want + 1)) {
        lo = want;
        hi = want + 1;
        found = 1;
    } else {
        for (i = 0; i < 3; i++) {
            if (!busy_has(g, LPAIRS[i][0]) && !busy_has(g, LPAIRS[i][1])) {
                lo = LPAIRS[i][0];
                hi = LPAIRS[i][1];
                found = 1;
                break;
            }
        }
    }
    if (!found) cc_raise("out of long register pairs");
    busy_add(g, lo);
    busy_add(g, hi);
    if (clobber) {
        g_clobber(g, lo);
        g_clobber(g, hi);
    }
    return lv_pair(lo, hi, 1);
}
void g_lfree(Gen *g, LVal x) {
    if (is_kind(x, "pair") && x.owned) {
        busy_del(g, x.lo);
        busy_del(g, x.hi);
    }
}


/* LCALLSAVE (wrong-code fix): a 32-bit operation whose right side contains a real call evaluates the left
   side first into a register pair; the call on the right then clobbers the caller-saved registers (r1-r5,
   r10-r15), so the left value is pushed on the user stack (low word, then high word) before the right side
   and popped after it.  Pairs in the callee-saved r6-r9 survive the call and are left alone. */

static LVal lpair_call_restore_avoid(Gen *g, LVal r) {
    static const int pairs[4][2] = {{4, 5}, {10, 11}, {2, 3}, {12, 13}};
    LVal q;
    int i;
    sp_shift(g, 0);
    for (i = 0; i < 4; i++) {
        int lo = pairs[i][0], hi = pairs[i][1];
        if (lo == r.lo || lo == r.hi || hi == r.lo || hi == r.hi) continue;
        if (busy_has(g, lo) || busy_has(g, hi)) continue;
        busy_add(g, lo);
        busy_add(g, hi);
        q = lv_pair(lo, hi, 1);
        g_emitf(g, "mov r%d, [r0+]", q.hi);
        g_emitf(g, "mov r%d, [r0+]", q.lo);
        sp_shift(g, -4);
        g_clobber(g, q.lo);
        g_clobber(g, q.hi);
        return q;
    }
    cc_raise("out of long register pairs");
    return lv_pair(4, 5, 1);
}

static int lpair_call_save(Gen *g, LVal p, Node *right) {
    if (!F.LCALLSAVE || !is_kind(p, "pair") || !real_call(right)) return 0;
    if ((p.lo >= 6 && p.lo <= 9) && (p.hi >= 6 && p.hi <= 9)) return 0;
    g_emitf(g, "mov [-r0], r%d", p.lo);
    g_emitf(g, "mov [-r0], r%d", p.hi);
    sp_shift(g, 4);
    return 1;
}
static LVal lpair_call_restore(Gen *g, LVal p, int want) {
    LVal q;
    g_lfree(g, p);
    q = g_lalloc(g, want);
    g_emitf(g, "mov r%d, [r0+]", q.hi);
    g_emitf(g, "mov r%d, [r0+]", q.lo);
    sp_shift(g, -4);
    g_clobber(g, q.lo);
    g_clobber(g, q.hi);
    return q;
}

static int is_mul16(Gen *g, Node *e) {
    long long c;
    Node *wa, *wb;
    if (!(F.LMUL && is_binop(e, "*") && g_is_long(g, e))) return 0;
    wa = word_operand(g, e->left);
    wb = word_operand(g, e->right);
    if (!wa || !wb) return 0;
    if (F.MIXED_SIGN_WORD_MULTIPLIES && !lcval(e->left, &c) && !lcval(e->right, &c)) {
        Type *ta = g_etype(g, wa), *tb = g_etype(g, wb);
        if (ta && tb && ta->size <= 2 && tb->size <= 2 && ta->sign != tb->sign)
            return 0;
    }
    return !lcval(e->left, &c) || (F.LMULRT && (cast_is_long(e->left) || cast_is_long(e->right)));
}

static LVal lmul16(Gen *g, Node *e, int want) {
    Node *a = word_operand(g, e->left);
    Node *b = word_operand(g, e->right);
    long long bc = 0;
    int bconst, sgn, ra, took, plo, phi, rb;
    Op op, rb_op;
    Type *ta;
    if (!a || !b) cc_raise("unsupported long expression");
    bconst = lcval(b, &bc);
    ta = g_etype(g, a);
    sgn = bconst ? ta->sign : (ta->sign && g_etype(g, b)->sign);
    op = g_expr(g, a, 2, -1, 0);
    if (strcmp(op.kind, "reg") == 0 && op.size == 1) op = g_widen(g, op, 2, -1);
    took = 0;
    ra = 0;
    if (F.LDIV && want == 10 && !busy_has(g, 10) && !busy_has(g, 11) && strcmp(op.kind, "reg") != 0) {
        ra = 10;
        g_free(g, op);
        g_to_reg(g, op, ra, 2, 0);
        g_clobber(g, ra);
        took = 1;
    } else if (F.LDIV && want == 10 && !busy_has(g, 10) && !busy_has(g, 11) &&
               strcmp(op.kind, "reg") == 0 && !reg_has(g, op.val) && g->nout) {
        char pfx[24], olds[24], neu[24];
        snprintf(pfx, sizeof pfx, "mov r%d, [", op.val);
        if (last_starts(g, pfx)) {
            snprintf(olds, sizeof olds, "mov r%d,", op.val);
            snprintf(neu, sizeof neu, "mov r10,");
            replace_first(g, olds, neu);
            g_free(g, op);
            busy_del(g, op.val);
            g_clobber(g, op.val);
            ra = 10;
            g_clobber(g, 10);
            took = 1;
        }
    }
    if (!took && F.LMULARG && (want == 12 || want == 14) && nk(a, NK_FuncCall) &&
        strcmp(op.kind, "reg") == 0 && !busy_has(g, want) && !busy_has(g, want + 1)) {
        g_emitf(g, "mov r%d, r%d", want, op.val);
        g_free(g, op);
        busy_del(g, op.val);
        g_clobber(g, op.val);
        ra = want;
        g_clobber(g, ra);
        took = 1;
    }
    if (!took && F.LMULADD && (want == 12 || want == 14) && strcmp(op.kind, "mem") == 0 &&
        ((!busy_has(g, want) && !busy_has(g, want + 1)) ||
         (F.TARGET_LONG_REGISTER_PAIRS && reg_has(g, want) && reg_has(g, want + 1)))) {
        ra = want;
        g_free(g, op);
        g_to_reg(g, op, ra, 2, 0);
        g_clobber(g, ra);
        took = 1;
    }
    if (!took) ra = g_to_some_reg(g, op, 2, 0);
    busy_add(g, ra);
    if (ra == 5 && busy_has(g, 4) && !reg_has(g, 4) && !busy_has(g, 10)) {
        busy_add(g, 10);
        g_emitf(g, "mov r10, r4");
        g_clobber(g, 10);
        busy_del(g, 4);
        g->r4_moved_to = 10;
    }
    if (ra == 4 || ra == 5) { plo = 4; phi = 5; }
    else if (ra == 2 || ra == 3) { plo = 2; phi = 3; }
    else if (ra == 12 || ra == 14) { plo = ra; phi = ra + 1; }
    else { plo = 10; phi = 11; }
    if (!bconst) {
        int phi_was_busy = busy_has(g, phi);
        if (!phi_was_busy) busy_add(g, phi);
        rb_op = g_expr(g, b, 2, -1, 0);
        if (!phi_was_busy) busy_del(g, phi);
    }
    else rb_op = op_imm((int)bc, 2, NULL);
    if (strcmp(rb_op.kind, "reg") == 0 && rb_op.size == 1) rb_op = g_widen(g, rb_op, 2, -1);
    if (strcmp(rb_op.kind, "reg") == 0 && rb_op.val != plo && rb_op.val != phi) {
        rb = rb_op.val;
    } else if (F.LPRODRUN && bconst && (rb = g_find_cached(g, "const", 1, (int)(bc & 0xFFFF), NULL, 2, NULL)) >= 0 &&
               rb != plo && rb != phi && rb != ra) {
        /* LPRODRUN (constant): the constant factor still in a register from the previous long product is reused (f_328BE
           0x329B6: movbz r2, [0x0B11]; mulu r2, r1 with r1 = 0x0708 from the product before) */
    } else {
        unsigned avoid = (1u << plo) | (1u << phi);
        g_free(g, rb_op);
        rb = g_alloc(g, 2, avoid, 1);
        g_to_reg(g, rb_op, rb, 2, 0);
        if (F.LMULBCACHE && !bconst && strcmp(rb_op.kind, "mem") == 0) {
            Node *bn = b;
            while (nk(bn, NK_Cast)) bn = bn->expr;
            if (nk(bn, NK_ID)) {
                Var *bv = g_lookup(g, bn->name);
                if (bv && bv->ty && !bv->ty->is_vol && !bv->has_page && bv->ty->size == 2)
                    g_setdesc(g, rb, bv->name, 2, "lmul", "var");
            }
        }
    }
    g_emitf(g, "%s r%d, r%d", sgn ? "mul" : "mulu", ra, rb);
    g_free(g, op_reg(rb, 2));
    g_free(g, op_reg(ra, 2));
    busy_add(g, plo);
    busy_add(g, phi);
    g_emitf(g, "mov r%d, [0xFE0C]", phi);
    g_emitf(g, "mov r%d, [0xFE0E]", plo);
    g_clobber(g, plo);
    g_clobber(g, phi);
    md_set(g, plo, phi);
    return lv_pair(plo, phi, 1);
}

static void zero_or_sign(Gen *g, int lo, int hi, int sgn, int hz) {
    if (sgn) {
        g_emitf(g, "mov r%d, r%d", hi, lo);
        g_emitf(g, "ashr r%d, #15", hi);
    } else if (!hz) {
        g_emitf(g, "mov r%d, #0", hi);
    }
    g_clobber(g, lo);
    g_clobber(g, hi);
    if (F.LZHI && !sgn) cache_zero_hi(g, hi);
}

static int ind_word(Gen *g, Node *x) {
    return is_unop(x, "*") ||
           (nk(x, NK_ArrayRef) && g_etype(g, x->name_n) && strcmp(g_etype(g, x->name_n)->kind, "ptr") == 0);
}

static LVal lexpr_widen(Gen *g, Node *x, int want) {
    Type *tx = g_etype(g, x);
    int sgn = tx->sign;
    int sx, hz, r, lo, hi;
    Op op;
    sx = F.SXLATE && sgn && tx->size == 2 && !(want >= 0 && reg_has(g, want)) &&
         (nk(x, NK_BinaryOp) ||
          (nk(x, NK_Cast) && nk(x->expr, NK_BinaryOp) && g_etype(g, x->expr)->size == 2));
    /* SXIND (R10.21d): a signed word read through a pointer (p->w, *p, p[k]), or such a word cast to a
     * signed word, takes the same path: loaded into a scratch pair, sign-extended there, then moved */
    if (!sx && F.SXIND && sgn && tx->size == 2 && !(want >= 0 && reg_has(g, want)) &&
        (ind_word(g, x) || (nk(x, NK_Cast) && g_etype(g, x->expr)->size == 2 && ind_word(g, x->expr))))
        sx = 1;
    if (!sx && F.LSXCACHE && sgn && tx->size == 2 && nk(x, NK_ID) && want == 14 &&
        !busy_has(g, 4) && !busy_has(g, 5) && g_find_cached(g, "var", 0, 0, x->name, 2, NULL) == 4)
        sx = 1;
    if ((F.ZXLATE && !sgn && tx->size == 2 &&
         ((nk(x, NK_ArrayRef) && !cval(x->subscript, &r)) || nk(x, NK_BinaryOp) ||
          (F.ZXCALL && nk(x, NK_FuncCall) && want == 12) ||
          (F.ZXIND && !(want >= 0 && reg_has(g, want)) && ind_word(g, x)))) ||
        sx) {
        op = g_expr(g, x, 2, -1, 0);
        r = g_to_some_reg(g, op, 2, 0);
        if (want >= 0 && reg_has(g, want) && reg_has(g, want + 1) &&
            !(pair_is(r, r + 1) && !busy_has(g, r + 1))) {
            g_emitf(g, "mov r%d, r%d", want, r);
            g_free(g, op_reg(r, 2));
            busy_del(g, r);
            g_emitf(g, "mov r%d, #0", want + 1);
            g_clobber(g, want);
            g_clobber(g, want + 1);
            return lv_pair(want, want + 1, 0);
        }
        if (strcmp(op.kind, "reg") != 0 || op.val != r) g_free(g, op);
        busy_add(g, r);
        if (pair_is(r, r + 1) && !busy_has(g, r + 1)) {
            Cache *hc;
            lo = r;
            hi = r + 1;
            busy_add(g, hi);
            hc = F.LZHI ? cache_get(g, hi) : NULL;
            hz = hc && strcmp(hc->kind, "const") == 0 && hc->ival == 0 && hc->size == 2;
        } else {
            LVal p;
            hz = zhi_cached(g, want);
            p = g_lalloc(g, want);
            lo = p.lo;
            hi = p.hi;
            g_emitf(g, "mov r%d, r%d", lo, r);
            busy_del(g, r);
        }
        if (sx) {
            g_emitf(g, "mov r%d, r%d", hi, lo);
            g_emitf(g, "ashr r%d, #15", hi);
            g_clobber(g, lo);
            g_clobber(g, hi);
            return lv_pair(lo, hi, 1);
        }
        if (!hz) g_emitf(g, "mov r%d, #0", hi);
        g_clobber(g, lo);
        g_clobber(g, hi);
        if (F.LZHI) cache_zero_hi(g, hi);
        return lv_pair(lo, hi, 1);
    }
    if (F.LREGNARROW && nk(x, NK_ID) && !(want >= 0 && reg_has(g, want))) {
        /* LREGNARROW: a byte register variable without a byte half is copied to a byte register first, then
         * zero-extended into the pair */
        Var *v = g_lookup(g, x->name);
        if (v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 1 && v->reg >= 8) {
            int t = g_alloc(g, 1, 0, 1);
            LVal p;
            g_emitf(g, "mov r%d, r%d", t, v->reg);
            g_clobber(g, t);
            p = g_lalloc(g, want);
            g_emitf(g, "%s r%d, %s", sgn ? "movbs" : "movbz", p.lo, cc_rname(t, 1));
            g_free(g, op_reg(t, 1));
            zero_or_sign(g, p.lo, p.hi, sgn, 0);
            return p;
        }
    }
    if (F.LWIDKEEP && nk(x, NK_ID)) {
        /* LWIDKEEP: a word variable widened into a pair whose low register still holds it (and whose high
         * register holds the zero) is not loaded again */
        Var *xv = g_lookup(g, x->name);
        int lo, hi;
        if (xv && strcmp(xv->where, "mem") == 0 && xv->ty && xv->ty->size == 2 && !xv->ty->sign &&
            candidate_pair(g, want, &lo, &hi) && zhi_cached(g, want)) {
            Cache *c = cache_get(g, lo);
            if (c && strcmp(c->kind, "var") == 0 && !c->key_int && c->size == 2 && strcmp(c->name, xv->name) == 0) {
                busy_add(g, lo);
                busy_add(g, hi);
                return lv_pair(lo, hi, 1);
            }
        }
    }
    if (F.EXTENDED_LONG_WIDENING && F.LWIDKEEP && sgn && is_unop(x, "-") && nk(x->expr, NK_ID)) {
        Var *xv = g_lookup(g, x->expr->name);
        int lo, hi;
        if (xv && strcmp(xv->where, "mem") == 0 && xv->ty && xv->ty->size == 2 && !xv->ty->is_vol &&
            candidate_pair(g, want, &lo, &hi)) {
            Cache *c = cache_get(g, lo);
            if (c && strcmp(c->kind, "var") == 0 && !c->key_int && c->size == 2 && strcmp(c->name, xv->name) == 0) {
                busy_add(g, lo);
                busy_add(g, hi);
                g_emitf(g, "neg r%d", lo);
                zero_or_sign(g, lo, hi, 1, 0);
                return lv_pair(lo, hi, 1);
            }
        }
    }
    {
        int idx = 0;
        LVal p;
        hz = zhi_cached(g, want);
        /* LSXSCR: a signed widening cast of a byte to a word, passed as a 32-bit argument in R13:R12 or R15:R14,
         * is extended into a scratch register first, not straight into the argument register */
        if (F.LSXSCR && (want == 12 || want == 14) && sgn && tx && tx->size == 2 && nk(x, NK_Cast) && g_etype(g, x->expr) && g_etype(g, x->expr)->size == 1) want = -1;
        if (F.EXTENDED_LONG_WIDENING && F.LWIDKEEP && want < 0 && sgn && nk(x, NK_ID) && tx && tx->size == 2 &&
            !busy_has(g, 4) && !busy_has(g, 5) && !busy_has(g, 10) && !busy_has(g, 11) &&
            cache_get(g, 4) && strcmp(cache_get(g, 4)->kind, "var") == 0 &&
            cache_how_is(cache_get(g, 4), "ld") &&
            strcmp(cache_get(g, 4)->name, x->name) != 0 &&
            g_read_after(g, cache_get(g, 4)->name)) {
            Var *xv = g_lookup(g, x->name);
            if (xv && strcmp(xv->where, "mem") == 0 && xv->ty && xv->ty->size == 2 && !xv->has_page && !xv->frame) {
                g_emitf(g, "mov r5, [0x%04X]", (unsigned)xv->addr & 0xFFFF);
                g_clobber(g, 5);
                p = g_lalloc(g, 10);
                g_emitf(g, "mov r10, r5");
                zero_or_sign(g, 10, 11, 1, 0);
                cache_put_var(g, 10, xv->name, 2, "ld", NULL);
                return p;
            }
        }
        if (F.TARGET_LONG_REGISTER_PAIRS && want >= 6 && reg_has(g, want) && reg_has(g, want + 1) && tx && tx->size == 1 && !sgn) {
            p = lv_pair(want, want + 1, 0);
        } else {
            p = g_lalloc(g, want);
            busy_del(g, p.lo);
        }
        if (F.LZHI && nk(x, NK_ArrayRef) && nk(x->name_n, NK_ID) && cval(x->subscript, &idx)) {
            Var *av = g_lookup(g, x->name_n->name);
            if (av && strcmp(av->where, "mem") == 0 && av->ty && strcmp(av->ty->kind, "array") == 0)
                op = g_addr_operand(g, n_binop("+", x->name_n, x->subscript));
            else
                op = g_expr(g, x, 2, p.lo, 0);
        } else if (F.LARGIND && is_param_reg(p.lo) && want == p.lo && g_etype(g, x)->size == 2 &&
                   (is_unop(x, "*") ||
                    (nk(x, NK_ArrayRef) && g_etype(g, x->name_n) &&
                     strcmp(g_etype(g, x->name_n)->kind, "ptr") == 0))) {
            int saved_has = g->has_cur_arg, saved_arg = g->cur_arg, raised = 0;
            g->has_cur_arg = 1;
            g->cur_arg = p.lo;
            CC_TRY(jf) { op = g_expr(g, x, 2, p.lo, 0); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->has_cur_arg = saved_has;
            g->cur_arg = saved_arg;
            if (raised) cc_reraise();
        } else {
            op = g_expr(g, x, 2, p.lo, 0);
        }
        if (strcmp(op.kind, "mem") == 0 && op.size == 1)
            g_emitf(g, "%s r%d, [0x%04X]", op.sign ? "movbs" : "movbz", p.lo, (unsigned)op.val & 0xFFFF);
        else
            g_to_reg(g, op, p.lo, 2, 0);
        g_free(g, op);
        busy_add(g, p.lo);
        /* LZHICALL (wrong-code fix): the cached zero in the high register was looked up before the operand was
         * evaluated; a call in the operand clobbers that register, so the zero is loaded again */
        if (hz && F.LZHICALL && finder_any(x, NK_FuncCall)) hz = 0;
        zero_or_sign(g, p.lo, p.hi, sgn, hz);
        if (F.LWIDKEEP && nk(x, NK_ID) && strcmp(op.kind, "mem") == 0 && op.size == 2) {
            Var *xv = g_lookup(g, x->name);
            if (xv && strcmp(xv->where, "mem") == 0 && xv->ty && xv->ty->size == 2)
                cache_put_var(g, p.lo, xv->name, 2, "ld", NULL);
        }
        return p;
    }
}

int g_is_boot_far_long_deref(Gen *g, Node *e) {
    Node *ae;
    Type *to;
    long long kv = 0;
    if (!F.RTHELPER || !e || !is_unop(e, "*") || !cc_opt_far_long_helper()) return 0;
    ae = e->expr;
    if (!ae || !nk(ae, NK_Cast)) return 0;
    to = g_etype(g, ae);
    if (!to || !ty_is_ptr(to) || !to->is_far || to->is_huge || !to->base || to->base->size != 4) return 0;
    return lcval(ae->expr, &kv);
}

int g_is_huge_long_deref(Gen *g, Node *e) {
    Node *ae;
    Type *at, *et;
    if (!F.RTHELPER || !e || !cc_opt_far_long_helper()) return 0;
    if (!(nk(e, NK_ArrayRef) || is_unop(e, "*"))) return 0;
    ae = nk(e, NK_ArrayRef) ? n_binop("+", e->name_n, e->subscript) : e->expr;
    at = g_etype(g, ae);
    et = g_etype(g, e);
    return at && ty_is_ptr(at) && at->is_huge && et && et->size == 4;
}

static LVal lexpr_indirect(Gen *g, Node *e, int want) {
    Node *ae;
    if (g_is_boot_far_long_deref(g, e) || g_is_huge_long_deref(g, e)) {
        char buf[64];
        if (g_is_boot_far_long_deref(g, e)) {
            long long kv = 0;
            lcval(e->expr->expr, &kv);
            g_emitf(g, "mov r4, #0x%04X", (unsigned)(kv & 0xFFFF));
            g_emitf(g, "mov r5, #0x%04X", (unsigned)((kv >> 16) & 0xFFFF));
            g_clobber(g, 4);
            g_clobber(g, 5);
        } else {
            LVal addr;
            ae = nk(e, NK_ArrayRef) ? n_binop("+", e->name_n, e->subscript) : e->expr;
            addr = g_lpair(g, ae, 4);
            g_lfree(g, addr);
        }
        busy_add(g, 4);
        busy_add(g, 5);
        { int h = cc_opt_far_long_helper(); snprintf(buf, sizeof buf, "%s", cc_helper_calls((h >> 16) & 0xFF, h & 0xFFFF)); }
        g_emit(g, buf);
        g_emitf(g, "mov DPP0, #0x%04X", DPP[0] & 0xFFFF);
        clobber_caller(g);
        cache_clear(g);
        g->has_flags = 0;
        busy_del(g, 4);
        busy_del(g, 5);
        busy_add(g, 10);
        busy_add(g, 11);
        return lv_pair(10, 11, 1);
    }
    ae = nk(e, NK_ArrayRef) ? n_binop("+", e->name_n, e->subscript) : e->expr;
    Op a = g_addr_operand(g, ae);
    LVal p;
    int d;
    /* FARCIDX: a constant element of a paged array keeps the page */
    if (F.FARCIDX && strcmp(a.kind, "mem") == 0 && a.callres == 2) return lv_far(a.sign, a.val);
    if (strcmp(a.kind, "mem") == 0 && a.seg < 0) return lv_mem(a.val);
    if (F.FARLRD && strcmp(a.kind, "ind") == 0 && a.seg <= -2 && a.callres != 2 &&
        !(a.ty && a.ty->is_huge)) {
        int page = -a.seg - 2;
        p = g_lalloc(g, want);
        d = a.disp & 0xFFFF;
        if (d) {
            g_emitf(g, "extp r%d, #3", page);
            g_emitf(g, "mov r%d, [r%d+#0x%04X]", p.lo, a.val, (unsigned)d);
            g_emitf(g, "mov r%d, [r%d+#0x%04X]", p.hi, a.val, (unsigned)(d + 2));
            g_emit(g, "nop");
        } else if (a.tmpaddr) {
            /* FARIDXV: the computed address register steps to the high word */
            g_emitf(g, "extp r%d, #2", page);
            g_emitf(g, "mov r%d, [r%d+]", p.lo, a.val);
            g_emitf(g, "mov r%d, [r%d]", p.hi, a.val);
            g_clobber(g, a.val);
        } else {
            g_emitf(g, "extp r%d, #2", page);
            g_emitf(g, "mov r%d, [r%d+#0x0002]", p.hi, a.val);
            g_emitf(g, "mov r%d, [r%d]", p.lo, a.val);
        }
        g_free(g, a);
        g_clobber(g, p.lo);
        g_clobber(g, p.hi);
        return p;
    }
    if (strcmp(a.kind, "ind") != 0 || a.seg >= 0)
        cc_raise("unsupported long indirect read");
    if (F.LIDXMV && want >= 0 && (a.val == want || a.val == want + 1) && g->fpcall && !busy_has(g, 10)) {
        int disp = a.disp;
        g_emitf(g, "mov r10, r%d", a.val);
        g_free(g, a);
        a = op_ind(10, disp, 2);
        busy_add(g, 10);
        g_clobber(g, 10);
    }
    p = g_lalloc(g, want);
    d = a.disp & 0xFFFF;
    if (F.LPTRINC && !d && !reg_has(g, a.val) && !(a.val >= 12 && a.val <= 15) && a.val != p.lo && a.val != p.hi) {
        /* LPTRINC: through a scratch address register the read steps it to the high word */
        g_emitf(g, "mov r%d, [r%d+]", p.lo, a.val);
        g_emitf(g, "mov r%d, [r%d]", p.hi, a.val);
        g_clobber(g, a.val);
        g_free(g, a);
        g_clobber(g, p.lo);
        g_clobber(g, p.hi);
        return p;
    }
    if (d)
        g_emitf(g, "mov r%d, [r%d+#0x%04X]", p.lo, a.val, (unsigned)d);
    else
        g_emitf(g, "mov r%d, [r%d]", p.lo, a.val);
    g_emitf(g, "mov r%d, [r%d+#0x%04X]", p.hi, a.val, (unsigned)(d + 2));
    g_free(g, a);
    g_clobber(g, p.lo);
    g_clobber(g, p.hi);
    return p;
}

static void arith_mn(const char *op, const char **lo, const char **hi) {
    if (op[0] == '+') { *lo = "add"; *hi = "addc"; }
    else if (op[0] == '-' && !op[1]) { *lo = "sub"; *hi = "subc"; }
    else if (op[0] == '&') { *lo = "and"; *hi = "and"; }
    else if (op[0] == '|') { *lo = "or"; *hi = "or"; }
    else { *lo = "xor"; *hi = "xor"; }
}

static int hugemem_plus_breg(Gen *g, Node *e) {
    Node *l = e->left, *r = strip_cast(e->right);
    Type *lt;
    Var *rv;
    if (!e->op || (strcmp(e->op, "+") != 0 && strcmp(e->op, "-") != 0) || !nk(r, NK_ID)) return 0;
    if (!(nk(l, NK_StructRef) || nk(l, NK_ID))) return 0;
    lt = g_etype(g, l);
    if (!lt || !ty_is_ptr(lt) || !lt->is_huge) return 0;
    if (nk(l, NK_ID)) {
        Var *lv = g_lookup(g, l->name);
        if (!lv || strcmp(lv->where, "mem") != 0) return 0;
    }
    rv = g_lookup(g, r->name);
    return rv && strcmp(rv->where, "reg") == 0 && rv->ty && rv->ty->size == 1;
}

static int ptr_reg_cast(Gen *g, Node *e) {
    /* a four-byte pointer register variable cast to a long integer */
    Type *ct, *it;
    Var *v;
    if (!nk(e, NK_Cast) || !nk(e->expr, NK_ID)) return 0;
    ct = g_etype(g, e);
    it = g_etype(g, e->expr);
    v = g_lookup(g, e->expr->name);
    return ct && it && v && !strcmp(v->where, "reg") && !ty_is_ptr(ct) && ct->size == 4 && ty_is_ptr(it) &&
           it->size == 4;
}
static LVal lexpr_arith(Gen *g, Node *e, int want) {
    Node *volatile cur = e;
    Node *rl;
    Node *volatile hsc = NULL;
    LVal p, r;
    volatile int have_p = 0, rvx = 0, hadr = 0;
    long long rc = 0, scale = 0;
    int has_rc;
    char lo[48], hi[48];
    const char *mlo, *mhi;
    Type *volatile lt = NULL;
    Type *volatile rt = NULL;
    rl = strip_cast(e->left);
    if (F.LRVX && nk(e->left, NK_Cast) && nk(rl, NK_ID) && nk(e->right, NK_ID) && !g_is_long(g, e->right)) {
        Var *lv = g_lookup(g, rl->name);
        Var *rv = g_lookup(g, e->right->name);
        if (lv && strcmp(lv->where, "reg") == 0 && rv && strcmp(rv->where, "mem") == 0 &&
            rv->ty && rv->ty->size == 1)
            rvx = 1;
    }
    if (F.HUGEADR && nk(e->right, NK_Cast) && g_is_address(g, e->right->expr)) {
        Type *to = cc_type(e->right->to_type, g->typedefs);
        if (to && to->is_huge) hadr = 1;
    }
    if (F.HUGEDISP && e->op && (e->op[0] == '+' || (e->op[0] == '-' && !e->op[1]))) {
        int raised = 0;
        CC_TRY(jf) {
            lt = g_etype(g, e->left);
            rt = g_etype(g, e->right);
        } CC_CATCH(jf) { raised = 1; }
        CC_END;
        if (!raised && lt && ty_is_ptr((Type *)lt) && ((Type *)lt)->is_huge &&
            !(rt && ty_is_ptr((Type *)rt))) {
            Type *base = ((Type *)lt)->base;
            int bsz = base ? base->size : 0;
            int esz = bsz ? bsz : 1;
            if (esz > 1) {
                if (bsz != 2 && bsz != 4)
                    cc_raise("huge pointer arithmetic with element size %d", bsz);
                if (lcval(e->right, &scale)) {
                    if (scale == 0) return g_lpair(g, e->left, want);
                    cur = n_binop(e->op, e->left, n_const("int", cc_strf("%lld", scale * bsz)));
                } else {
                    hsc = (bsz == 4) ? n_binop("*", e->right, n_int(2)) : e->right;
                }
            }
        }
    }
    has_rc = lcval(cur->right, &rc);
    {
        Type *plt = g_etype(g, cur->left);
        if (F.FARADD && plt && ty_is_ptr(plt) && plt->is_far && !plt->is_huge &&
            cur->op && (!strcmp(cur->op, "+") || !strcmp(cur->op, "-")) &&
            !has_rc && !g_is_long(g, cur->right)) {
            Op ro;
            int rr;
            p = g_lpair(g, cur->left, want);
            ro = g_expr(g, cur->right, 2, -1, 0);
            if (ro.size == 1) ro = g_widen(g, ro, 2, -1);
            rr = g_to_some_reg(g, ro, 2, 0);
            g_emitf(g, "%s r%d, r%d", !strcmp(cur->op, "+") ? "add" : "sub", p.lo, rr);
            g_free(g, op_reg(rr, 2));
            return p;
        }
    }
    if (hsc) {
        Node *cast = as_u32(hsc);
        if (!long_simple(g, cur->left)) {
            p = g_lpair(g, cur->left, want);
            have_p = 1;
            r = g_lpair(g, cast, -1);
        } else {
            r = g_lpair(g, cast, -1);
        }
        g_emitf(g, "add r%d, r%d", r.lo, r.lo);
        g_emitf(g, "addc r%d, r%d", r.hi, r.hi);
        g_clobber(g, r.lo);
        g_clobber(g, r.hi);
        if (!have_p) p = g_lpair(g, cur->left, want);
    } else if (F.HUGEMIDX && hugemem_plus_breg(g, cur)) {
        /* HUGEMIDX: a huge pointer read from memory plus a byte register variable loads the pointer first */
        p = g_lpair(g, cur->left, want);
        r = g_lpair(g, cur->right, -1);
    } else if (rvx || (long_simple(g, cur->left) && !long_simple(g, cur->right) && !has_rc && !hadr && !(F.TARGETED_LONG_ARITHMETIC && want == 12 && cur->op && !strcmp(cur->op, "-") && nk(cur->left, NK_ID))) ||
               (F.LMULADD && (want == 12 || want == 14) && cur->op && !strcmp(cur->op, "+") &&
                is_mul16(g, cur->left) && long_simple(g, cur->right) && !has_rc)) {
        r = g_lpair(g, cur->right, -1);
        p = g_lpair(g, cur->left, want);
    } else {
        int lsaved;
        p = g_lpair(g, cur->left, want);
        lsaved = lpair_call_save(g, p, cur->right);
        if (F.LPTRCPY && ptr_reg_cast(g, cur->right))
            r = g_lpair(g, cur->right, -1);   /* LPTRCPY: a pointer register pair cast to a long is copied first */
        else if (F.TARGETED_LONG_ARITHMETIC && !lsaved && want >= 6 && p.lo != want &&
                 cur->op && (!strcmp(cur->op, "|") || !strcmp(cur->op, "+") || !strcmp(cur->op, "&") || !strcmp(cur->op, "^")) &&
                 reg_has(g, want) && reg_has(g, want + 1) && is_binop(cur->right, "<<")) {
            r = g_lexpr(g, cur->right, want);
            if (is_kind(r, "pair") && r.lo == want) {
                LVal tmp = p;
                p = r;
                r = tmp;
            }
        } else
            r = g_lexpr(g, cur->right, -1);
        if (lsaved) {
            int w2 = want;
            if (is_kind(r, "pair") && want >= 0 && (r.lo == want || r.hi == want || r.lo == want + 1 || r.hi == want + 1))
                w2 = -1;
            if (is_kind(r, "pair") && w2 < 0) {
                /* keep the restored left away from the right pair, which may sit in r4:r5 */
                g_lfree(g, p);
                p = lpair_call_restore_avoid(g, r);
            } else
                p = lpair_call_restore(g, p, w2);
        }
    }
    arith_mn(cur->op, &mlo, &mhi);
    lsrc(g, r, lo, sizeof lo, hi, sizeof hi);
    g_emitf(g, "%s r%d, %s", mlo, p.lo, lo);
    {
        Type *plt = g_etype(g, cur->left);
        int far_ptr_add = F.FARADD && plt && ty_is_ptr(plt) && plt->is_far && !plt->is_huge &&
                          cur->op && (!strcmp(cur->op, "+") || !strcmp(cur->op, "-")) && !strcmp(hi, "#0");
        if (!far_ptr_add) {
            g_emitf(g, "%s r%d, %s", mhi, p.hi, hi);
            g_clobber(g, p.hi);
        }
    }
    g_clobber(g, p.lo);
    g_lfree(g, r);
    return p;
}

static LVal far_from_int(Gen *g, Node *e, int want) {
    Type *et = g_etype(g, e->expr);
    LVal p, q;
    Node *id;
    if (F.INTFAR && et && et->size == 2 && !g_is_address(g, e->expr)) {
        Op op = g_expr(g, e->expr, 2, -1, 0);
        int r = g_to_some_reg(g, op, 2, 0);
        busy_add(g, r);
        q = g_lalloc(g, want);
        g_emitf(g, "mov r%d, r%d", q.lo, r);
        busy_del(g, r);
        g_clobber(g, r);
        g_emitf(g, "mov r%d, r%d", q.hi, q.lo);
        g_emitf(g, "shr r%d, #14", q.hi);
        g_emitf(g, "and r%d, #0x3FFF", q.lo);
        g_clobber(g, q.lo);
        g_clobber(g, q.hi);
        return q;
    }
    if (g_is_address(g, e->expr)) {
        id = addr_id(e->expr);
        if (!id) cc_raise("unsupported long expression");
        {
            Var *v = g_lookup(g, id->name);
            q = g_lalloc(g, want);
            g_emitf(g, "mov r%d, #0x%04X", q.lo, (unsigned)v->addr & 0xFFFF);
            g_emitf(g, "mov r%d, #0x0000", q.hi);
            p = q;
        }
    } else {
        p = g_lpair(g, e->expr, want);
    }
    g_emitf(g, "mov [-r0], r%d", p.lo);
    g_emitf(g, "shr r%d, #14", p.lo);
    g_emitf(g, "shl r%d, #2", p.hi);
    g_emitf(g, "or r%d, r%d", p.hi, p.lo);
    g_emitf(g, "mov r%d, [r0+]", p.lo);
    g_emitf(g, "and r%d, #0x3FFF", p.lo);
    return p;
}

static int word_val(Gen *g, Node *e) {
    Type *t = g_etype(g, e);
    return t && t->size == 2 && !t->sign && !ty_is_ptr(t);
}
/* (long)Y << 16 with Y a word */
static int wcat_hi(Gen *g, Node *e, Node **hi) {
    int c = 0;
    if (!is_binop(e, "<<") || !cval(e->right, &c) || c != 16 || !nk(e->left, NK_Cast)) return 0;
    if (!word_val(g, e->left->expr)) return 0;
    *hi = e->left->expr;
    return 1;
}
/* a pair from two word expressions: the low one is evaluated into the low register (as a word assigned to a
 * register variable), the high one in a scratch register and copied to the high register */
static LVal lpair_make(Gen *g, Node *lo_e, Node *hi_e, int want) {
    LVal p;
    Op o;
    void *ra = g->cur_rv_assign;
    int ht = g->has_cur_rv_target, rt = g->cur_rv_target;
    if (F.MKHPLO) {
        /* MKHPLO: the pair is only chosen while the offset is evaluated: the registers keep their cached values
         * and the high one serves as a scratch (ldr_fl_command 0ADFE) */
        p = lalloc_pick(g, want, 0);
        busy_del(g, p.lo);
        busy_del(g, p.hi);
    } else {
        p = g_lalloc(g, want);
        busy_del(g, p.lo);
    }
    /* the offset is built in the low register as a word assigned to a register variable; the segment is
     * evaluated in a scratch register and copied to the high register */
    g->cur_rv_assign = (void *)(intptr_t)p.lo;
    g->has_cur_rv_target = 1;
    g->cur_rv_target = p.lo;
    o = g_expr(g, lo_e, 2, p.lo, 0);
    g->cur_rv_assign = ra;
    g->has_cur_rv_target = ht;
    g->cur_rv_target = rt;
    g_to_reg(g, o, p.lo, 2, 0);
    if (!(strcmp(o.kind, "reg") == 0 && o.val == p.lo)) g_free(g, o);
    busy_add(g, p.lo);
    busy_add(g, p.hi);                          /* the high register stays reserved: the value lands in a scratch */
    o = g_expr(g, hi_e, 2, -1, 0);
    if (!(strcmp(o.kind, "reg") == 0)) {
        int t = g_to_some_reg(g, o, 2, 0);
        o = op_reg(t, 2);
    }
    busy_del(g, p.hi);
    g_to_reg(g, o, p.hi, 2, 0);
    if (o.val != p.hi) g_free(g, o);
    busy_add(g, p.hi);
    g_clobber(g, p.lo);
    g_clobber(g, p.hi);
    return p;
}

static int lreg_view(Gen *g, Node *e, LVal *out);
LVal g_lexpr(Gen *g, Node *e, int want) {
    long long cv = 0;
    int sh = 0;
    if (!e) cc_raise("unsupported long expression null");
    if (lcval(e, &cv)) return lv_imm((unsigned)(cv & 0xFFFFFFFFLL));
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        LVal p;
        if (!v) cc_raise("unknown identifier %s", e->name);
        /* LREGNARROW: a byte or word register variable is widened, not read as a pair */
        if (strcmp(v->where, "reg") == 0 && !(F.LREGNARROW && v->ty && v->ty->size < 4 && !ty_is_ptr(v->ty)))
            return lv_pair(v->reg, v->reg + 1, 0);
        if (strcmp(v->where, "home") == 0) {
            /* LHOMEREG: a homed long parameter whose two registers are unchanged is read from them (as R3.5 for words) */
            if ((F.LHOMEREG || F.ADRPARAM) && g->loopdepth == 0 && !g->in_args && v->has_reg &&
                home_has(g, v->reg) && home_has(g, v->reg + 1))
                return lv_pair(v->reg, v->reg + 1, 0);
            p = g_lalloc(g, want);
            if (v->has_addr && v->addr)
                g_emitf(g, "mov r%d, [r0+#0x%04X]", p.lo, (unsigned)v->addr & 0xFFFF);
            else
                g_emitf(g, "mov r%d, [r0]", p.lo);
            g_emitf(g, "mov r%d, [r0+#0x%04X]", p.hi, (unsigned)(v->addr + 2) & 0xFFFF);
            return p;
        }
        if (strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4 && v->has_page) {
            if (F.PTRKEEP && ty_is_ptr(v->ty) && !v->frame && !v->ty->is_vol) {
                int rl = g_find_cached(g, "var", 0, 0, cc_strf("%s#plo", v->name), 2, NULL);
                int rh = g_find_cached(g, "var", 0, 0, cc_strf("%s#phi", v->name), 2, NULL);
                if (rl >= 0 && rh == rl + 1 && !busy_has(g, rl) && !busy_has(g, rh)) { busy_add(g, rl); busy_add(g, rh); return lv_pair(rl, rh, 1); }
            }
            return lv_far(v->page, v->addr);
        }
        if (F.LCALLST && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4 && !v->has_page && !v->frame) {
            int rl = g_find_cached(g, "var", 0, 0, cc_strf("%s#clo", v->name), 2, NULL);
            int rh = g_find_cached(g, "var", 0, 0, cc_strf("%s#chi", v->name), 2, NULL);
            if (rl >= 0 && rh == rl + 1 && !busy_has(g, rl) && !busy_has(g, rh)) {
                if (rl == 10) { busy_add(g, rl); busy_add(g, rh); return lv_pair(rl, rh, 1); }
                if (ty_is_ptr(v->ty)) return lv_pair(rl, rh, 0);
            }
        }
        if (F.PTRKEEP && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4 && ty_is_ptr(v->ty) && !v->frame &&
            !(v->ty->is_vol)) {
            /* PTRKEEP: a memory pointer loaded into a register pair stays there, and a later read of the
             * same pointer reuses the pair while both registers are unchanged */
            int rl = g_find_cached(g, "var", 0, 0, cc_strf("%s#plo", v->name), 2, NULL);
            int rh = g_find_cached(g, "var", 0, 0, cc_strf("%s#phi", v->name), 2, NULL);
            if (rl >= 0 && rh == rl + 1 && !busy_has(g, rl) && !busy_has(g, rh)) { busy_add(g, rl); busy_add(g, rh); return lv_pair(rl, rh, 1); }
        }
        if (strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4) return lv_mem(v->addr);
    }
    if (F.ELEMADDR && nk(e, NK_Cast) && is_unop(e->expr, "&") && nk(e->expr->expr, NK_ArrayRef) &&
        nk(e->expr->expr->name_n, NK_ID) && g_is_address(g, e->expr->expr->name_n)) {
        /* (uint32)&array[k]: the element address as a constant pair */
        Type *to = cc_type(e->to_type, g->typedefs);
        Var *v = g_lookup(g, e->expr->expr->name_n->name);
        int k = 0;
        if (to && !to->is_far && v && v->ty && v->ty->base && cval(e->expr->expr->subscript, &k)) {
            unsigned lin = v->has_page ? (((unsigned)v->page << 14) | (unsigned)v->addr) : (unsigned)v->addr;
            LVal p;
            lin += (unsigned)(k * v->ty->base->size);
            p = g_lalloc(g, want);
            g_emitf(g, "mov r%d, #0x%04X", p.lo, lin & 0xFFFF);
            g_emitf(g, "mov r%d, #0x%04X", p.hi, lin >> 16);
            return p;
        }
        if (F.FARELEM && to && to->is_far && !to->is_huge && ty_is_ptr(to) && v && v->ty && v->ty->base &&
            cval(e->expr->expr->subscript, &k)) {
            /* FARELEM: (far pointer)&array[k] is the element's page offset and page */
            unsigned lin = v->has_page ? (((unsigned)v->page << 14) | (unsigned)v->addr) : (unsigned)v->addr;
            LVal p;
            lin += (unsigned)(k * v->ty->base->size);
            p = g_lalloc(g, want);
            g_emitf(g, "mov r%d, #0x%04X", p.lo, lin & 0x3FFF);
            g_emitf(g, "mov r%d, #0x%04X", p.hi, lin >> 14);
            return p;
        }
    }
    if (F.FNADDR && nk(e, NK_Cast) && nk(e->expr, NK_ID) && g_lookup(g, e->expr->name) &&
        strcmp(g_lookup(g, e->expr->name)->where, "func") == 0) {
        /* FNADDR: (huge pointer)function is its offset and segment */
        int off = 0, seg = 0, o16 = 0;
        LVal p;
        cc_func_target(e->expr->name, &off, &seg, &o16);
        p = g_lalloc(g, want);
        g_emitf(g, "mov r%d, #0x%04X", p.lo, o16 & 0xFFFF);
        g_emitf(g, "mov r%d, #0x%04X", p.hi, seg & 0xFFFF);
        return p;
    }
    if (nk(e, NK_Cast) && g_is_address(g, e->expr)) {
        Type *to = cc_type(e->to_type, g->typedefs);
        if (to && !to->is_far) {
            Node *id = addr_id(e->expr);
            Var *v;
            unsigned lin;
            LVal p;
            if (!id) cc_raise("unsupported long expression");
            v = g_lookup(g, id->name);
            lin = v->has_page ? (((unsigned)v->page << 14) | (unsigned)v->addr) : (unsigned)v->addr;
            if (F.HUGEADR && ((ty_is_ptr(to) && to->is_huge) || (v->ty && v->ty->is_huge)) && is_unop(e->expr, "&")) {
                int phys = 0, bit = 0, hb = 0;
                cc_phys_of_name(v->name, &phys, &bit, &hb);
                lin = (unsigned)phys;
            }
            int near = F.NEARADR && !v->has_page && strcmp(v->where, "mem") == 0 && v->addr >= 0xC000 &&
                       (lin >> 16) == 0 && !(v->ty && v->ty->is_huge) && !to->is_huge;
            int hi0 = 0;
            if (near) {
                int ph = lalloc_peek_hi(g, want);
                Cache *hc = ph >= 0 ? cache_get(g, ph) : NULL;
                hi0 = hc && strcmp(hc->kind, "const") == 0 && hc->ival == 0 && hc->size == 2;
            }
            p = g_lalloc(g, want);
            g_emitf(g, "mov r%d, #0x%04X", p.lo, lin & 0xFFFF);
            if (near) {
                /* NEARADR: the high word of a near RAM object's address is the literal 0 (kept if loaded) */
                if (hi0) cache_put_const(g, p.hi, 0, 2, NULL, 0, g->stmt_no);
                else g_to_reg(g, op_imm(0, 2, NULL), p.hi, 2, 0);
            } else
                g_emitf(g, "mov r%d, #0x%04X", p.hi, lin >> 16);
            return p;
        }
    }
    {
        int far_cast = 0;
        if (nk(e, NK_Cast)) {
            Type *to = cc_type(e->to_type, g->typedefs);
            far_cast = to && to->is_far;
        }
        if (!g_is_long(g, e) || (nk(e, NK_Cast) && !g_is_long(g, e->expr) && !far_cast)) {
            Node *x = nk(e, NK_Cast) ? e->expr : e;
            /* LWSIGN (wrong-code fix): a word-to-word cast that changes the sign is kept, so the widening follows
             * the cast: (sint16)(u - 0x8000) added to a long is sign-extended, (uint16)s zero-extended */
            if (F.LWSIGN && nk(e, NK_Cast) && !g_is_long(g, e)) {
                Type *te = g_etype(g, e), *tx = g_etype(g, x);
                if (te && tx && te->size == 2 && tx->size == 2 && !ty_is_ptr(te) && !ty_is_ptr(tx) && te->sign != tx->sign)
                    x = e;
            }
            return lexpr_widen(g, x, want);
        }
    }
    if (nk(e, NK_Cast)) {
        Type *to = cc_type(e->to_type, g->typedefs);
        Type *et = g_etype(g, e->expr);
        if (to && ty_is_ptr(to) && to->is_far && !(et && ty_is_ptr(et)))
            return far_from_int(g, e, want);
        /* FARHUGE (wrong-code fix): a _far pointer (page:offset) cast to a _huge pointer (24-bit linear) is
           converted, lo | hi << 14 and hi >> 2, in a fresh pair and then moved to the wanted pair (stock 069
           f_4A344 0x4A374..0x4A386, 037 f37_4F76A). The pair used to be passed through unchanged */
        if (F.FARHUGE && to && ty_is_ptr(to) && to->is_huge && !to->is_far && et && ty_is_ptr(et) && et->is_far) {
            if (F.FARHUGER && want >= 0 && nk(e->expr, NK_ID)) {
                Var *pv = g_lookup(g, e->expr->name);
                if (pv && strcmp(pv->where, "reg") == 0 && pv->reg != want && pv->reg + 1 != want) {
                    LVal p = g_lalloc(g, want);
                    g_emitf(g, "mov r%d, r%d", p.lo, pv->reg);
                    g_emitf(g, "mov r%d, r%d", p.hi, pv->reg + 1);
                    g_emitf(g, "shl r%d, #14", p.hi);
                    g_emitf(g, "or r%d, r%d", p.lo, p.hi);
                    g_emitf(g, "mov r%d, r%d", p.hi, pv->reg + 1);
                    g_emitf(g, "shr r%d, #2", p.hi);
                    g_clobber(g, p.lo);
                    g_clobber(g, p.hi);
                    return p;
                }
            }
            LVal p = g_lpair(g, e->expr, want), q;
            busy_add(g, p.lo);
            busy_add(g, p.hi);
            q = g_lalloc(g, -1);
            busy_del(g, p.lo);
            busy_del(g, p.hi);
            g_emitf(g, "mov r%d, r%d", q.lo, p.lo);
            g_emitf(g, "mov r%d, r%d", q.hi, p.hi);
            g_emitf(g, "shl r%d, #14", q.hi);
            g_emitf(g, "or r%d, r%d", q.lo, q.hi);
            g_emitf(g, "mov r%d, r%d", q.hi, p.hi);
            g_emitf(g, "shr r%d, #2", q.hi);
            g_clobber(g, q.lo);
            g_clobber(g, q.hi);
            if (want < 0) {
                g_lfree(g, p);
                return q;
            }
            g_emitf(g, "mov r%d, r%d", p.lo, q.lo);
            g_emitf(g, "mov r%d, r%d", p.hi, q.hi);
            g_clobber(g, p.lo);
            g_clobber(g, p.hi);
            g_lfree(g, q);
            return p;
        }
        return g_lexpr(g, e->expr, want);
    }
    if (F.LASGV && nk(e, NK_Assignment) && e->op && strcmp(e->op, "=") == 0 && nk(e->lvalue, NK_ID)) {
        Var *v = g_lookup(g, e->lvalue->name);
        if (v && strcmp(v->where, "mem") == 0 && !v->frame && !v->has_page) {
            LVal x = g_lpair(g, e->rvalue, want);
            g_emitf(g, "mov [0x%04X], r%d", (unsigned)v->addr & 0xFFFF, x.lo);
            g_emitf(g, "mov [0x%04X], r%d", (unsigned)(v->addr + 2) & 0xFFFF, x.hi);
            g_invalidate_var(g, v->name);
            return x;
        }
    }
    if (nk(e, NK_TernaryOp)) {
        char *f = g_newlab(g);
        char *j = g_newlab(g);
        LVal p, q;
        char *s;
        for (s = j; *s; s++)
            if (s[0] == '_' && s[1] == 'L') s[1] = 'K';
        g_cond(g, e->cond, f, 0, NULL);
        p = g_lpair(g, e->iftrue, want);
        g_emitf(g, "jmpr cc_UC, %s", j);
        g_label(g, f);
        g_lfree(g, p);
        q = g_lpair(g, e->iffalse, p.lo);
        g_label(g, j);
        return q;
    }
    if (is_mul16(g, e)) return lmul16(g, e, want);
    if (F.LDIV && is_binop(e, "/") && !g_etype(g, e)->sign) {
        LVal pa = g_lpair(g, e->left, 4);
        LVal pb;
        int lsaved = lpair_call_save(g, pa, e->right);
        pb = g_lpair(g, e->right, 10);
        if (lsaved) pa = lpair_call_restore(g, pa, 4);
        if (pa.lo != 4 || pa.hi != 5 || pb.lo != 10 || pb.hi != 11)
            cc_raise("long divide pair shape");
        if (F.SEGMENT6_ARITHMETIC_HELPERS)
            emit_helper(g, 0x06, 0x00A4);
        else
            emit_helper(g, 0x0B, 0xFC48);
        clobber_caller(g);
        busy_del(g, 10);
        busy_del(g, 11);
        cache_clear(g);
        g->has_flags = 0;
        return lv_pair(4, 5, 1);
    }
    if (F.LMULH && nk(e, NK_BinaryOp) && e->op &&
        (strcmp(e->op, "*") == 0 || (strcmp(e->op, "/") == 0 && g_etype(g, e)->sign))) {
        int is_mul = (strcmp(e->op, "*") == 0);
        int inl = is_mul && F.LMULINL;
        int rv_tgt = (inl && F.TARGET_LONG_REGISTER_PAIRS && (want == 12 || want == 14) &&
                      reg_has(g, want) && reg_has(g, want + 1) && !busy_has(g, want) && !busy_has(g, want + 1));
        int awant = rv_tgt ? ((nk(e->left, NK_Cast) && !g_etype(g, e->left)->sign) ? want : -1) : (inl ? want : 4);
        LVal pa = g_lpair(g, e->left, awant);
        LVal pb;
        long long rcv = 0;
        int rconst = 0;
        int lsaved = lpair_call_save(g, pa, e->right);
        int bwant = (rv_tgt && pa.lo != want) ? want : ((rv_tgt && pa.lo == want) ? 4 : ((inl && pa.lo == 10) ? 4 : 10));
        if (lcval(e->right, &rcv) && !busy_has(g, bwant) && !busy_has(g, bwant + 1)) {
            unsigned rc = (unsigned)(rcv & 0xFFFFFFFFLL);
            Cache *h;
            rconst = 1;
            busy_add(g, bwant);
            busy_add(g, bwant + 1);
            h = cache_get(g, bwant + 1);
            g_emitf(g, "mov r%d, %s", bwant, g_src_text(g, op_imm((int)(rc & 0xFFFF), 2, NULL), 2, 1, 1));
            if (!(h && strcmp(h->kind, "const") == 0 && h->ival == (int)(rc >> 16) && h->size == 2))
                g_emitf(g, "mov r%d, %s", bwant + 1, g_src_text(g, op_imm((int)((rc >> 16) & 0xFFFF), 2, NULL), 2, 1, 1));
            g_clobber(g, bwant);
            g_clobber(g, bwant + 1);
            pb = lv_pair(bwant, bwant + 1, 1);
        } else if (F.LMULSVW && lsaved && is_mul && word_operand(g, e->right)) {
            Op rw = g_expr(g, word_operand(g, e->right), 2, 4, 0);
            if (strcmp(rw.kind, "reg") == 0 && rw.size == 1) rw = g_widen(g, rw, 2, 0);
            g_to_reg(g, rw, 4, 2, 0);
            pb = lv_pair(4, 5, 0);
        } else if (inl && lreg_view(g, e->right, &pb)) {
            /* keep 32-bit reg-var operand directly in its pair */
        } else if (inl && F.REORDER_LONG_MULTIPLY_OPERANDS && pa.lo == 4 && pa.hi == 5 &&
                   !busy_has(g, 10) && !busy_has(g, 11) && !g_is_long(g, e->right) &&
                   g_etype(g, e->right)->sign && g_etype(g, e->right)->size == 2 &&
                   nk(e->right, NK_BinaryOp)) {
            Op op = g_expr(g, e->right, 2, -1, 0);
            int r = g_to_some_reg(g, op, 2, 0);
            if (strcmp(op.kind, "reg") != 0 || op.val != r) g_free(g, op);
            busy_add(g, r);
            if (pair_is(r, r + 1) && !busy_has(g, r + 1)) {
                busy_add(g, r + 1);
                g_emitf(g, "mov r%d, r%d", r + 1, r);
                g_emitf(g, "ashr r%d, #15", r + 1);
                g_clobber(g, r);
                g_clobber(g, r + 1);
                busy_add(g, 10);
                busy_add(g, 11);
                g_emitf(g, "mov r10, r4");
                g_emitf(g, "mov r11, r5");
                g_clobber(g, 10);
                g_clobber(g, 11);
                g_emitf(g, "mov r4, r%d", r);
                g_emitf(g, "mov r5, r%d", r + 1);
                g_clobber(g, 4);
                g_clobber(g, 5);
                busy_del(g, r);
                busy_del(g, r + 1);
            } else {
                busy_add(g, 10);
                busy_add(g, 11);
                g_emitf(g, "mov r10, r4");
                g_emitf(g, "mov r11, r5");
                g_clobber(g, 10);
                g_clobber(g, 11);
                g_emitf(g, "mov r4, r%d", r);
                g_emitf(g, "mov r5, r4");
                g_emitf(g, "ashr r5, #15");
                g_clobber(g, 4);
                g_clobber(g, 5);
                busy_del(g, r);
            }
            pa = lv_pair(10, 11, 1);
            pb = lv_pair(4, 5, 1);
        } else {
            pb = g_lpair(g, e->right, bwant);
        }
        if (F.LMULSVW && lsaved && is_mul && word_operand(g, e->right) &&
            is_kind(pb, "pair") && pb.lo == 4 && pb.hi == 5) {
            /* LMULSVW: a 32-bit left value saved on the stack across the call in a word right side is popped
               into r10/r11 and multiplied by the right value still in r4: mulu r10, r4 */
            g_lfree(g, pa);
            g_emitf(g, "mov r11, [r0+]");
            g_emitf(g, "mov r10, [r0+]");
            sp_shift(g, -4);
            g_emitf(g, "mulu r10, r4");
            g_emitf(g, "mov r11, [0xFE0C]");
            g_emitf(g, "mov r10, [0xFE0E]");
            if (F.LMDPROT) { g->has_lmd = 1; g->lmd_lo = 4; g->lmd_hi = 5; g->lmd_svw = 1; g->lmd_line = g->nout; g->lmd_stmt = g->stmt_no; }
            busy_del(g, 10);
            busy_del(g, 11);
            clobber_caller(g);
            cache_clear(g);
            g->has_flags = 0;
            return lv_pair(10, 11, 1);
        }
        if (lsaved) pa = lpair_call_restore(g, pa, awant);
        if (inl) {
            int bhi_nz = rconst && (((unsigned)(rcv >> 16) & 0xFFFFu) != 0);
            char *l1;
            if (rv_tgt && pa.lo == want) pa.owned = 1;
            if (rv_tgt && pb.lo == want) pb.owned = 1;
            if (F.REORDER_LONG_MULTIPLY_OPERANDS && pa.owned && pb.owned && !rconst && !(rv_tgt && pa.lo == want)) {
                LVal tmp = pa;
                pa = pb;
                pb = tmp;
            }
            if (!pa.owned) {
                if (pb.owned) {
                    LVal tmp = pa;
                    pa = pb;
                    pb = tmp;
                    bhi_nz = 0;
                } else {
                    LVal q = lalloc_pick(g, want, 1);
                    g_emitf(g, "mov r%d, r%d", q.lo, pa.lo);
                    g_emitf(g, "mov r%d, r%d", q.hi, pa.hi);
                    pa = q;
                }
            }
            l1 = g_newlab(g);
            g_emitf(g, "or r%d, r%d", pa.hi, pa.hi);
            g_emitf(g, "jmpr cc_EQ, %s", l1);
            g_emitf(g, "mulu r%d, r%d", pa.hi, pb.lo);
            g_emitf(g, "mov r%d, [0xFE0E]", pa.hi);
            g_soft_label(g, l1);
            if (bhi_nz) {
                g_emitf(g, "mulu r%d, r%d", pb.hi, pa.lo);
                g_emitf(g, "add r%d, [0xFE0E]", pa.hi);
            } else {
                char *l2 = g_newlab(g);
                g_emitf(g, "or r%d, r%d", pb.hi, pb.hi);
                g_emitf(g, "jmpr cc_EQ, %s", l2);
                g_emitf(g, "mulu r%d, r%d", pb.hi, pa.lo);
                g_emitf(g, "add r%d, [0xFE0E]", pa.hi);
                g_soft_label(g, l2);
            }
            g_emitf(g, "mulu r%d, r%d", pa.lo, pb.lo);
            g_emitf(g, "add r%d, [0xFE0C]", pa.hi);
            g_emitf(g, "mov r%d, [0xFE0E]", pa.lo);
            if (F.LMDPROT && F.REORDER_LONG_MULTIPLY_OPERANDS && pa.lo == 4) {
                g->has_lmd = 1; g->lmd_lo = 4; g->lmd_hi = -1; g->lmd_svw = 0;
                g->lmd_line = g->nout; g->lmd_stmt = g->stmt_no;
            }
            g_clobber(g, pa.lo);
            g_clobber(g, pa.hi);
            g_lfree(g, pb);
            g->has_flags = 0;
            return pa;
        }
        if (pa.lo != 4 || pa.hi != 5 || pb.lo != 10 || pb.hi != 11)
            cc_raise("long multiply/divide pair shape");
        if (is_mul)
            emit_helper(g, 0x0B, 0xFBC2);
        else if (F.SEGMENT6_ARITHMETIC_HELPERS)
            emit_helper(g, 0x06, 0x003E);
        else
            emit_helper(g, 0x0B, 0xFBE2);
        clobber_caller(g);
        busy_del(g, 10);
        busy_del(g, 11);
        cache_clear(g);
        g->has_flags = 0;
        return lv_pair(4, 5, 1);
    }
    if (F.LWCAT && is_binop(e, "|")) {
        /* LWCAT: lo | (long)hi << 16 with two word operands is built as a pair, as _mkhp(lo, hi) */
        Node *lo = NULL, *hi = NULL;
        if (wcat_hi(g, e->right, &hi) && word_val(g, e->left)) lo = e->left;
        else if (wcat_hi(g, e->left, &hi) && word_val(g, e->right)) lo = e->right;
        if (lo) return lpair_make(g, lo, hi, want);
    }
    if (nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name && !strcmp(e->name_n->name, "_mkhp") &&
        e->args && e->args->exprs && e->args->exprs->next) {
        /* _mkhp(sof, seg): the C166 intrinsic (TASKING) that makes a huge pointer from a segment offset and a
         * segment number; the offset is evaluated into the low register of the pair, the segment into the high */
        return lpair_make(g, e->args->exprs, e->args->exprs->next, want);
    }
    if (nk(e, NK_FuncCall)) {
        g_call(g, e);
        busy_add(g, 4);
        busy_add(g, 5);
        return lv_pair(4, 5, 1);
    }
    if (is_unop(e, "~")) {
        LVal p = g_lpair(g, e->expr, want);
        g_emitf(g, "cpl r%d", p.lo);
        g_emitf(g, "cpl r%d", p.hi);
        g_clobber(g, p.lo);
        g_clobber(g, p.hi);
        return p;
    }
    if (is_unop(e, "-")) {
        LVal p = g_lpair(g, e->expr, want);
        g_emitf(g, "neg r%d", p.lo);
        g_emitf(g, "addc r%d, #0", p.hi);
        g_emitf(g, "neg r%d", p.hi);
        return p;
    }
    if (nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-") || !strcmp(e->op, "&") ||
         !strcmp(e->op, "|") || !strcmp(e->op, "^")))
        return lexpr_arith(g, e, want);
    if (F.LTRUNC && g->ltrunc && is_binop(e, ">>") && cval(e->right, &sh) && sh == 16 &&
        is_mul16(g, e->left) && !g_etype(g, e->left)->sign) {
        LVal p = lmul16(g, e->left, want);
        char expect[40];
        snprintf(expect, sizeof expect, "mov r%d, [0xFE0E]", p.lo);
        if (last_is(g, expect)) g_out_pop(g);
        md_clr(g);
        g_emitf(g, "mov r%d, r%d", p.lo, p.hi);
        g_emitf(g, "mov r%d, [0xFF1C]", p.hi);
        return p;
    }
    if (F.LSHRN && is_binop(e, ">>") && cval(e->right, &sh) && sh >= 1 && sh <= 15) {
        LVal p = g_lpair(g, e->left, want);
        if (F.BYTE_MOVES_FOR_LONG_SHIFT8 && sh == 8 && p.lo < 8 && p.hi < 8) {
            g_emitf(g, "movb rl%d, rh%d", p.lo, p.lo);
            g_emitf(g, "movb rh%d, rl%d", p.lo, p.hi);
            g_emitf(g, "%s r%d, #8", g_etype(g, e->left)->sign ? "ashr" : "shr", p.hi);
            return p;
        }
        if (F.LSHR1 && sh == 1) {
            /* LSHR1: 32-bit >> 1 shifts low word, carries bit 0 of high word via bmov, shifts high word
               (census: 069/037 have 3 bmov-shr1 sites each, 0 shl #15 + or sites; only C site is f_45474/f37_49BBE). */
            g_emitf(g, "shr r%d, #1", p.lo);
            g_emitf(g, "bmov r%d.15, r%d.0", p.lo, p.hi);
            g_emitf(g, "%s r%d, #1", g_etype(g, e->left)->sign ? "ashr" : "shr", p.hi);
            return p;
        }
        /* LSHRTMP: the carry temp is R4 when the pair is outside R4/R5 (r7:r8, r12:r13), R2 when it is R4:R5
           (lshr_census: 9 r2/r4:r5, 3 r4/other in each image) */
        int t = (F.LSHRTMP && p.lo != 4 && p.lo != 5 && p.hi != 4 && p.hi != 5 && !busy_has(g, 4)) ? 4 : 2;
        if (F.ORDERED_LONG_SHIFT_SCRATCH) {
            static const int ord[5] = {4, 5, 2, 3, 1};
            int k;
            for (k = 0; k < 5; k++) {
                int cand = ord[k];
                Cache *cc = cache_get(g, cand);
                if (cand == p.lo || cand == p.hi || busy_has(g, cand)) continue;
                if (cc && strcmp(cc->kind, "var") == 0) continue;
                t = cand;
                break;
            }
        }
        g_emitf(g, "mov r%d, r%d", t, p.hi);
        g_emitf(g, "shr r%d, #%d", p.lo, sh);
        g_emitf(g, "%s r%d, #%d", g_etype(g, e->left)->sign ? "ashr" : "shr", p.hi, sh);
        g_emitf(g, "shl r%d, #%d", t, 16 - sh);
        g_emitf(g, "or r%d, r%d", p.lo, t);
        g_clobber(g, t);
        return p;
    }
    if (F.LSHLN && is_binop(e, "<<") && cval(e->right, &sh) && sh >= 1 && sh <= 15) {
        /* LSHLN: a long shifted left by 2-15: the low word's top bits are carried into the high word through R2 */
        LVal p = g_lpair(g, e->left, want);
        if (sh == 1) {
            /* by one: the pair is added to itself */
            g_emitf(g, "add r%d, r%d", p.lo, p.lo);
            g_emitf(g, "addc r%d, r%d", p.hi, p.hi);
            g_clobber(g, p.lo);
            g_clobber(g, p.hi);
            return p;
        }
        {
            /* LSHLTMP: a pair other than R4/R5 (an argument pair) carries through the first free scratch word
             * register (R4, else R5: 0x1038A / 0x1050A, 0x1ECF6, 0x350A4, 0x3B026, 0x3CAC4, 0x11322); R4/R5 use R2 */
            int t = 2;
            if (F.LSHLTMP && p.lo != 4) {
                t = g_alloc(g, 2, (1u << p.lo) | (1u << p.hi), 1);
                g_free(g, op_reg(t, 2));
            }
            g_emitf(g, "mov r%d, r%d", t, p.lo);
            g_emitf(g, "shl r%d, #%d", p.lo, sh);
            g_emitf(g, "shl r%d, #%d", p.hi, sh);
            g_emitf(g, "shr r%d, #%d", t, 16 - sh);
            g_emitf(g, "or r%d, r%d", p.hi, t);
            g_clobber(g, t);
        }
        return p;
    }
    if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, ">>") || !strcmp(e->op, "<<")) &&
        cval(e->right, &sh) && sh == 16) {
        LVal p = (F.TARGET_LONG_REGISTER_PAIRS && e->op[0] == '<' && want >= 6 && reg_has(g, want) && reg_has(g, want + 1))
                 ? g_lexpr(g, e->left, want) : g_lpair(g, e->left, want);
        if (e->op[0] == '>') {
            g_emitf(g, "mov r%d, r%d", p.lo, p.hi);
            if (g_etype(g, e->left)->sign)
                g_emitf(g, "ashr r%d, #15", p.hi);
            else
                g_emitf(g, F.LSHR16Z ? "mov r%d, [0xFF1C]" : "mov r%d, #0", p.hi);
        } else {
            g_emitf(g, "mov r%d, r%d", p.hi, p.lo);
            g_emitf(g, F.LOAD_ZERO_FROM_ZEROS_REGISTER ? "mov r%d, [0xFF1C]" : "mov r%d, #0", p.lo);
        }
        return p;
    }
    if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, ">>") || !strcmp(e->op, "<<")) &&
        !cval(e->right, &sh)) {
        int is_l = e->op[0] == '<';
        int is_s = !is_l && g_etype(g, e->left)->sign;
        LVal p;
        int cr;
        if (F.ORDERED_LONG_SHIFT_SCRATCH && is_l && nk(e->right, NK_BinaryOp)) {
            int b4 = busy_has(g, 4), b5 = busy_has(g, 5);
            Op cop;
            if (!b4) busy_add(g, 4);
            if (!b5) busy_add(g, 5);
            cop = g_expr(g, e->right, 2, -1, 0);
            cr = g_to_some_reg(g, cop, 2, (1u << 4) | (1u << 5));
            if (!b4) busy_del(g, 4);
            if (!b5) busy_del(g, 5);
            busy_add(g, cr);
            p = g_lpair(g, e->left, want);
        } else {
            Op cop;
            p = g_lpair(g, e->left, want);
            cop = g_expr(g, e->right, 2, -1, 0);
            cr = g_to_some_reg(g, cop, 2, (1u << p.lo) | (1u << p.hi));
        }
        int tmp = g_alloc(g, 2, (1u << p.lo) | (1u << p.hi) | (1u << cr), 1);
        char *l_lt = g_newlab(g);
        char *l_done = g_newlab(g);
        g_emitf(g, "or r%d, r%d", cr, cr);
        g_emitf(g, "jmpr cc_EQ, %s", l_done);
        g_emitf(g, "cmp r%d, #0x0010", cr);
        g_emitf(g, "jmpr cc_ULT, %s", l_lt);
        g_emitf(g, "sub r%d, #0x0010", cr);
        if (is_l) {
            g_emitf(g, "mov r%d, r%d", p.hi, p.lo);
            g_emitf(g, "shl r%d, r%d", p.hi, cr);
            g_emitf(g, "mov r%d, [0xFF1C]", p.lo);
        } else {
            g_emitf(g, "mov r%d, r%d", p.lo, p.hi);
            g_emitf(g, "%s r%d, r%d", is_s ? "ashr" : "shr", p.lo, cr);
            if (is_s) g_emitf(g, "ashr r%d, #15", p.hi);
            else g_emitf(g, "mov r%d, [0xFF1C]", p.hi);
        }
        g_emitf(g, "jmpr cc_UC, %s", l_done);
        g_label(g, l_lt);
        if (is_l) {
            g_emitf(g, "mov r%d, r%d", tmp, p.lo);
            g_emitf(g, "shl r%d, r%d", p.lo, cr);
            g_emitf(g, "shl r%d, r%d", p.hi, cr);
            g_emitf(g, "neg r%d", cr);
            g_emitf(g, "add r%d, #0x0010", cr);
            g_emitf(g, "shr r%d, r%d", tmp, cr);
            g_emitf(g, "or r%d, r%d", p.hi, tmp);
        } else {
            g_emitf(g, "mov r%d, r%d", tmp, p.hi);
            g_emitf(g, "shr r%d, r%d", p.lo, cr);
            g_emitf(g, "%s r%d, r%d", is_s ? "ashr" : "shr", p.hi, cr);
            g_emitf(g, "neg r%d", cr);
            g_emitf(g, "add r%d, #0x0010", cr);
            g_emitf(g, "shl r%d, r%d", tmp, cr);
            g_emitf(g, "or r%d, r%d", p.lo, tmp);
        }
        g_label(g, l_done);
        g_free(g, op_reg(tmp, 2));
        g_free(g, op_reg(cr, 2));
        g_clobber(g, cr);
        g_clobber(g, tmp);
        g_clobber(g, p.lo);
        g_clobber(g, p.hi);
        return p;
    }
    if (nk(e, NK_ArrayRef) || is_unop(e, "*")) return lexpr_indirect(g, e, want);
    if (F.LCHAIN && nk(e, NK_Assignment) && e->op && !strcmp(e->op, "=") &&
        (nk(e->lvalue, NK_ArrayRef) || is_unop(e->lvalue, "*"))) {
        Node *ae = nk(e->lvalue, NK_ArrayRef) ? n_binop("+", e->lvalue->name_n, e->lvalue->subscript) : e->lvalue->expr;
        LVal p = g_lpair(g, e->rvalue, want);
        Op a = g_addr_operand(g, ae);
        if (strcmp(a.kind, "ind") == 0 && a.seg < 0) {
            Op a2 = op_ind(a.val, a.disp + 2, 2);
            if (F.HIGH_WORD_FIRST_LONG_STORES && a.disp == 0 && a.val < 6) {
                g_emitf(g, "mov %s, r%d", g_ind_text(g, a2), p.hi);
                g_emitf(g, "mov %s, r%d", g_ind_text(g, a), p.lo);
            } else {
                g_emitf(g, "mov %s, r%d", g_ind_text(g, a), p.lo);
                g_emitf(g, "mov %s, r%d", g_ind_text(g, a2), p.hi);
            }
            g_free(g, a);
            return p;
        }
        g_free(g, a);
        g_lfree(g, p);
    }
    cc_raise("unsupported long expression %s", nk_name(e->kind));
    return lv_clear();
}

LVal g_lpair(Gen *g, Node *e, int want) {
    LVal x = g_lexpr(g, e, want);
    LVal p;
    char lo[48], hi[48];
    int i;
    if (F.TARGET_LONG_REGISTER_PAIRS && is_kind(x, "pair") && !x.owned &&
        want >= 6 && x.lo == want && reg_has(g, want) && reg_has(g, want + 1)) {
        return x;
    }
    if (is_kind(x, "pair") && x.owned) {
        if (want >= 0 && x.lo != want) {
            int slo = x.lo, shi = x.hi;
            g_lfree(g, x);
            p = g_lalloc(g, want);
            /* LPAIRSELF: a pair that lands where it already is needs no copy */
            if (F.LPAIRSELF && p.lo == slo && p.hi == shi) return p;
            g_emitf(g, "mov r%d, r%d", p.lo, slo);
            g_emitf(g, "mov r%d, r%d", p.hi, shi);
            return p;
        }
        return x;
    }
    if (is_kind(x, "imm") && want < 0) {
        for (i = 0; i < 3; i++) {
            Cache *cl = cache_get(g, LPAIRS[i][0]);
            Cache *ch = cache_get(g, LPAIRS[i][1]);
            if (cl && ch && strcmp(cl->kind, "const") == 0 && strcmp(ch->kind, "const") == 0 &&
                cl->ival == (int)(x.imm & 0xFFFF) && ch->ival == (int)((x.imm >> 16) & 0xFFFF) &&
                !busy_has(g, LPAIRS[i][0]) && !busy_has(g, LPAIRS[i][1])) {
                busy_add(g, LPAIRS[i][0]);
                busy_add(g, LPAIRS[i][1]);
                return lv_pair(LPAIRS[i][0], LPAIRS[i][1], 1);
            }
        }
    }
    int lo_z0 = 0;
    if (F.LZERO && is_kind(x, "imm") && x.imm == 0) {
        int clo = -1, chi = -1;
        if (candidate_pair(g, want, &clo, &chi)) {
            Cache *cl = cache_get(g, clo);
            if (cl && strcmp(cl->kind, "const") == 0 && cl->ival == 0 && cl->size == 2) lo_z0 = 1;
        }
    }
    p = g_lalloc(g, want);
    if (is_kind(x, "far")) {
        g_emitf(g, "extp #0x%03X, #2", x.lo & 0xFFF);
        g_emitf(g, "mov r%d, [0x%04X]", p.lo, (unsigned)x.addr & 0xFFFF);
        g_emitf(g, "mov r%d, [0x%04X]", p.hi, (unsigned)(x.addr + 2) & 0xFFFF);
        if (F.PTRKEEP && (want < 0 || (p.lo == 10 && p.hi == 11))) {
            Node *id = e;
            while (id && nk(id, NK_Cast)) id = id->expr;
            if (id && nk(id, NK_ID)) {
                Var *pv = g_lookup(g, id->name);
                if (pv && strcmp(pv->where, "mem") == 0 && pv->ty && pv->ty->size == 4 && ty_is_ptr(pv->ty) &&
                    !pv->frame && !pv->ty->is_vol) {
                    g_setdesc(g, p.lo, cc_strf("%s#plo", pv->name), 2, "ld", NULL);
                    g_setdesc(g, p.hi, cc_strf("%s#phi", pv->name), 2, "ld", NULL);
                }
            }
        }
        return p;
    }
    if (is_kind(x, "imm")) {
        src_mov(g, x.imm, lo, sizeof lo);
        src_mov(g, x.imm >> 16, hi, sizeof hi);
        if (F.FARK && (x.imm >> 16) >= 0x10 && (x.imm >> 16) <= 0xFF &&
            is_param_reg(p.lo) && !(g_etype(g, e) && ty_is_ptr(g_etype(g, e))))
            snprintf(lo, sizeof lo, "#0x%04X", x.imm & 0xFFFF);
        else if (F.FARK && F.FARK2 && (x.imm >> 16) >= 0x01 && (x.imm >> 16) < 0x10) {
            Type *et = g_etype(g, e);
            int is_ptr = (et && ty_is_ptr(et)) ||
                         (nk(e, NK_Cast) && g_etype(g, e->expr) && ty_is_ptr(g_etype(g, e->expr)));
            int in_boot = F.FARK2N && cc_opt_no_fark2();
            if ((in_boot || (is_param_reg(p.lo) && !g->lrvk)) &&
                !(!is_ptr && p.lo == 12)) {
                snprintf(lo, sizeof lo, "#0x%04X", x.imm & 0xFFFF);
                snprintf(hi, sizeof hi, "#0x%04X", (x.imm >> 16) & 0xFFFF);
            }
        }
    } else {
        lsrc(g, x, lo, sizeof lo, hi, sizeof hi);
    }
    if (!lo_z0) g_emitf(g, "mov r%d, %s", p.lo, lo);
    g_emitf(g, "mov r%d, %s", p.hi, hi);
    if (is_kind(x, "imm")) {
        cache_const4(g, p.lo, (int)(x.imm & 0xFFFF));
        cache_const4(g, p.hi, (int)((x.imm >> 16) & 0xFFFF));
    }
    if (F.PTRKEEP && (is_kind(x, "mem") || is_kind(x, "far")) && (want < 0 || (p.lo == 10 && p.hi == 11))) {
        Node *id = e;
        while (id && nk(id, NK_Cast)) id = id->expr;
        if (id && nk(id, NK_ID)) {
            Var *pv = g_lookup(g, id->name);
            if (pv && strcmp(pv->where, "mem") == 0 && pv->ty && pv->ty->size == 4 && ty_is_ptr(pv->ty) &&
                !pv->frame && !pv->ty->is_vol) {
                g_setdesc(g, p.lo, cc_strf("%s#plo", pv->name), 2, "ld", NULL);
                g_setdesc(g, p.hi, cc_strf("%s#phi", pv->name), 2, "ld", NULL);
            }
        }
    }
    return p;
}

static int lreg_view(Gen *g, Node *e, LVal *out) {
    /* LSTREGV: a long or far/huge pointer register variable, under casts between four-byte types, is its own
     * pair */
    Node *x = e;
    Var *v;
    Type *t;
    while (x && nk(x, NK_Cast)) {
        Type *ct = g_etype(g, x);
        if (!ct || ct->size != 4 || !strcmp(ct->kind, "fptr")) return 0;
        x = x->expr;
    }
    if (!x || !nk(x, NK_ID) || !(v = g_lookup(g, x->name)) || strcmp(v->where, "reg") != 0) return 0;
    t = g_etype(g, x);
    if (!t || t->size != 4 || !strcmp(t->kind, "fptr")) return 0;
    *out = lv_pair(v->reg, v->reg + 1, 0);
    return 1;
}
void g_lstore_indirect(Gen *g, Node *addr, Node *e) {
    LVal x;
    if (!(F.LSTREGV && lreg_view(g, e, &x))) x = g_lpair(g, e, -1);
    Var *pb = ptr_base0(g, addr);
    if (!pb && g->cur_deref) {
        Op op = g_expr(g, addr, 2, -1, 0);
        int t = g_to_some_reg(g, op, 2, 0);
        g_emitf(g, "mov [r%d+#0x0002], r%d", t, x.hi);
        g_emitf(g, "mov [r%d], r%d", t, x.lo);
        g_clobber(g, t);
        g_free(g, op_reg(t, 2));
    } else if (pb && F.LSTDIRECT && !nk(addr, NK_Cast) && !(pb->ty && (pb->ty->is_huge || pb->ty->is_far))) {
        /* LSTDIRECT units: a long stored through a register pointer variable is written through it, high word
         * first */
        g_emitf(g, "mov [r%d+#0x0002], r%d", pb->reg, x.hi);
        g_emitf(g, "mov [r%d], r%d", pb->reg, x.lo);
        if (x.owned) {
            g_clobber(g, x.lo);
            g_clobber(g, x.hi);
        }
    } else if (pb && (pb->reg == 6 || pb->reg == 7 || pb->reg == 8 || pb->reg == 9)) {
        int t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, r%d", t, pb->reg);
        g_emitf(g, "mov [r%d+#0x0002], r%d", t, x.hi);
        g_emitf(g, "mov [r%d], r%d", t, x.lo);
        g_clobber(g, t);
        g_free(g, op_reg(t, 2));
    } else {
        Op a = g_addr_operand(g, addr);
        int d = a.disp;
        Op a2;
        char *t;
        if (F.LSTMEM && strcmp(a.kind, "mem") == 0) {
            /* LSTMEM: the address is a memory operand (a frame variable, 0x10000 + offset, or a near/paged
             * global), not a pointer register: write both words there. Before, the address was taken as a
             * register number (`mov [r65536], r4`) */
            unsigned m = (unsigned)a.val;
            const char *f = m >= 0x10000 ? "mov [0x%05X], r%d" : "mov [0x%04X], r%d";
            if (a.callres == 2 && a.sign >= 0) g_emitf(g, "extp #0x%03X, #2", a.sign & 0x3FF);   /* a paged global */
            g_emitf(g, f, m & 0x1FFFF, x.lo);
            g_emitf(g, f, (m + 2) & 0x1FFFF, x.hi);
            g_free(g, a);
            g_lfree(g, x);
            return;
        }
        if (F.LHUGE && a.seg >= 0) {
            /* LHUGE: a _huge pointer: one EXTS over both word stores (each g_ind_text would cover only its own) */
            int sg = a.seg;
            g_emitf(g, "exts r%d, #2", sg);
            a.seg = -1;
            t = g_ind_text(g, a);
            g_emitf(g, "mov %s, r%d", t, x.lo);
            a2 = op_ind(a.val, d + 2, 2);
            t = g_ind_text(g, a2);
            g_emitf(g, "mov %s, r%d", t, x.hi);
            a.seg = sg;
            g_free(g, a);
            g_lfree(g, x);
            return;
        }
        t = g_ind_text(g, a);
        g_emitf(g, "mov %s, r%d", t, x.lo);
        a2 = op_ind(a.val, d + 2, 2);
        t = g_ind_text(g, a2);
        g_emitf(g, "mov %s, r%d", t, x.hi);
        g_free(g, a);
    }
    g_lfree(g, x);
}

static int lmentions(Node *e, const char *name) {
    if (!e) return 0;
    if (nk(e, NK_ID)) return e->name && !strcmp(e->name, name);
    return lmentions(e->left, name) || lmentions(e->right, name) || lmentions(e->expr, name) ||
           lmentions(e->name_n, name) || lmentions(e->subscript, name);
}

/* LPRODRUN (read-back): is s a statement storing a long product (a * b, casts aside) to a long variable */
static int lprod_store(Gen *g, Node *s) {
    Node *r;
    Var *v;
    if (!nk(s, NK_Assignment) || !s->op || strcmp(s->op, "=") || !nk(s->lvalue, NK_ID)) return 0;
    v = g_lookup(g, s->lvalue->name);
    if (!v || !v->ty || v->ty->size != 4) return 0;
    for (r = s->rvalue; nk(r, NK_Cast); r = r->expr) ;
    return nk(r, NK_BinaryOp) && r->op && !strcmp(r->op, "*");
}

void g_lassign(Gen *g, Var *v, Node *e) {
    LVal x;
    int from_imm = 0;
    long long k = 0;
    if (!v) cc_raise("assign to unknown");
    if (strcmp(v->where, "reg") == 0 && F.LDEST && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-")) && nk(e->left, NK_ID) &&
        strcmp(e->left->name, v->name) != 0) {
        Var *lv = g_lookup(g, e->left->name);
        if (lv && strcmp(lv->where, "mem") == 0 && lcval(e->right, &k)) {
            busy_del(g, v->reg);
            busy_del(g, v->reg + 1);
            x = g_lexpr(g, e, v->reg);
            if (!is_kind(x, "pair") || x.lo != v->reg)
                cc_raise("LDEST: value not in the variable pair");
            busy_add(g, v->reg);
            busy_add(g, v->reg + 1);
            return;
        }
    }
    if (strcmp(v->where, "reg") == 0 && F.LDESTRK && v->ty && v->ty->size == 4 && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-")) && lcval(e->right, &k) && !lmentions(e->left, v->name)) {
        /* LDESTRK: another long (or four-byte pointer) register variable plus or minus a constant is copied
         * into the variable's pair and the constant added there */
        LVal s;
        if (lreg_view(g, e->left, &s)) {
            unsigned long long u = (unsigned long long)k;
            unsigned lo16 = (unsigned)(u & 0xFFFF), hi16 = (unsigned)((u >> 16) & 0xFFFF);
            g_emitf(g, "mov r%d, r%d", v->reg, s.lo);
            g_emitf(g, "mov r%d, r%d", v->reg + 1, s.hi);
            g_emitf(g, "%s r%d, %s", e->op[0] == '+' ? "add" : "sub", v->reg,
                    lo16 <= 7 ? cc_strf("#%u", lo16) : cc_strf("#0x%04X", lo16));
            g_emitf(g, "%s r%d, %s", e->op[0] == '+' ? "addc" : "subc", v->reg + 1,
                    hi16 <= 7 ? cc_strf("#%u", hi16) : cc_strf("#0x%04X", hi16));
            g_clobber(g, v->reg);
            g_clobber(g, v->reg + 1);
            g->has_flags = 0;
            return;
        }
    }
    if (strcmp(v->where, "reg") == 0 && F.LDESTREG && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-")) && nk(e->left, NK_ID) && nk(e->right, NK_ID) &&
        strcmp(e->left->name, v->name) != 0 && strcmp(e->right->name, v->name) != 0) {
        /* LDESTREG: the sum or difference of two long register variables is computed in the variable's pair */
        Var *lv = g_lookup(g, e->left->name), *rv = g_lookup(g, e->right->name);
        if (lv && rv && !strcmp(lv->where, "reg") && !strcmp(rv->where, "reg") && lv->ty && rv->ty &&
            lv->ty->size == 4 && rv->ty->size == 4 && !ty_is_ptr(lv->ty) && !ty_is_ptr(rv->ty)) {
            g_emitf(g, "mov r%d, r%d", v->reg, lv->reg);
            g_emitf(g, "mov r%d, r%d", v->reg + 1, lv->reg + 1);
            g_emitf(g, "%s r%d, r%d", e->op[0] == '+' ? "add" : "sub", v->reg, rv->reg);
            g_emitf(g, "%s r%d, r%d", e->op[0] == '+' ? "addc" : "subc", v->reg + 1, rv->reg + 1);
            g_clobber(g, v->reg);
            g_clobber(g, v->reg + 1);
            return;
        }
    }
    if (strcmp(v->where, "reg") == 0 && F.LDESTCALL && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-")) && nk(e->left, NK_FuncCall) && lcval(e->right, &k)) {
        /* LDESTCALL: a call result plus a constant is copied to the variable pair first */
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        x = g_lexpr(g, e, v->reg);
        if (!is_kind(x, "pair") || x.lo != v->reg)
            cc_raise("LDESTCALL: value not in the variable pair");
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        return;
    }
    if (strcmp(v->where, "reg") == 0 && F.FARDEST && nk(e, NK_Cast)) {
        Type *to = cc_type(e->to_type, g->typedefs);
        Type *et = g_etype(g, e->expr);
        if (to && to->is_far && et && !ty_is_ptr(et) && !g_is_address(g, e->expr) &&
            !lcval(e->expr, &k) && (et->size == 4 || (F.INTFAR && et->size == 2)) && !ids_has(e, v->name)) {
            busy_del(g, v->reg);
            busy_del(g, v->reg + 1);
            x = g_lexpr(g, e, v->reg);
            if (!is_kind(x, "pair") || x.lo != v->reg)
                cc_raise("FARDEST: value not in the variable pair");
            busy_add(g, v->reg);
            busy_add(g, v->reg + 1);
            return;
        }
    }
    if (strcmp(v->where, "reg") == 0 && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        !strcmp(e->name_n->name, "_mkhp")) {
        /* _mkhp into a pointer register variable: offset and segment go straight into its pair */
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        x = g_lexpr(g, e, v->reg);
        if (!is_kind(x, "pair") || x.lo != v->reg) cc_raise("_mkhp: value not in the variable pair");
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        return;
    }
    if (F.HADRDEST && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && v->ty->is_huge && nk(e, NK_ID)) {
        /* HADRDEST: a huge pointer set to a near array is loaded with the array's offset and segment directly */
        Var *av = g_lookup(g, e->name);
        Type *at = g_etype(g, e);
        if (av && strcmp(av->where, "mem") == 0 && !av->has_page && av->addr < 0x10000 && at &&
            strcmp(at->kind, "array") == 0) {
            g_emitf(g, "mov r%d, #0x%04X", v->reg, (unsigned)av->addr & 0xFFFF);
            g_emitf(g, "mov r%d, #0x0000", v->reg + 1);
            g_clobber(g, v->reg);
            g_clobber(g, v->reg + 1);
            return;
        }
    }
    if (F.TARGET_LONG_REGISTER_PAIRS && strcmp(v->where, "reg") == 0 && F.LMULINL && !lmentions(e, v->name)) {
        Node *me = e;
        while (nk(me, NK_Cast) && g_is_long(g, me->expr)) me = me->expr;
        if (is_binop(me, "*") && !is_mul16(g, me)) {
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        x = g_lexpr(g, me, v->reg);
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        if (is_kind(x, "pair") && x.lo == v->reg) return;
        g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
        g_emitf(g, "mov r%d, r%d", v->reg + 1, x.hi);
        g_clobber(g, v->reg);
        g_clobber(g, v->reg + 1);
        g_lfree(g, x);
        return;
        }
    }
    if (F.FARADD && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && v->ty->is_far && !v->ty->is_huge &&
        nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "+") || !strcmp(e->op, "-")) && !lmentions(e, v->name)) {
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        x = g_lexpr(g, e, v->reg);
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        if (is_kind(x, "pair") && x.lo == v->reg) return;
        g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
        g_emitf(g, "mov r%d, r%d", v->reg + 1, x.hi);
        g_clobber(g, v->reg);
        g_clobber(g, v->reg + 1);
        g_lfree(g, x);
        return;
    }
    if (F.LDESTIND && strcmp(v->where, "reg") == 0 && (is_unop(e, "*") || nk(e, NK_ArrayRef)) &&
        !lmentions(e, v->name)) {
        /* LDESTIND: a long read through a pointer into a register variable is loaded into its pair */
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        x = g_lexpr(g, e, v->reg);
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        if (is_kind(x, "pair") && x.lo == v->reg) return;
        busy_del(g, v->reg);
        busy_del(g, v->reg + 1);
        if (!is_kind(x, "pair"))
            g_lpair(g, e, v->reg);
        else {
            g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
            g_emitf(g, "mov r%d, r%d", v->reg + 1, x.hi);
            g_lfree(g, x);
        }
        busy_add(g, v->reg);
        busy_add(g, v->reg + 1);
        return;
    }
    if (F.HADRK && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && v->ty->is_huge && nk(e, NK_Cast) &&
        lcval(e, &k) && (((k >> 16) & 0xFFFF) == 0 || F.EXTENDED_HUGE_POINTER_CONSTANTS)) {
        /* HADRK: a huge pointer set to a constant address is loaded with its segment word as a 16-bit immediate
           (an address, like the array of HADRDEST); the offset word takes the short form when it fits */
        if ((k & 0xFFFF) <= 15) g_emitf(g, "mov r%d, #%u", v->reg, (unsigned)(k & 0xFFFF));
        else g_emitf(g, "mov r%d, #0x%04X", v->reg, (unsigned)(k & 0xFFFF));
        if (F.EXTENDED_HUGE_POINTER_CONSTANTS && (k & 0xFFFF) == 0 && ((k >> 16) & 0xFFFF) <= 15) g_emitf(g, "mov r%d, #%u", v->reg + 1, (unsigned)((k >> 16) & 0xFFFF));
        else g_emitf(g, "mov r%d, #0x%04X", v->reg + 1, (unsigned)((k >> 16) & 0xFFFF));
        g_clobber(g, v->reg);
        g_clobber(g, v->reg + 1);
        return;
    }
    if (strcmp(v->where, "reg") == 0) {
        if (F.WIDEN_WORD_INTO_LONG_ASSIGNMENT && nk(e, NK_ID) && g_etype(g, e) && g_etype(g, e)->size == 2 &&
            strcmp(e->name, v->name) != 0) {
            busy_del(g, v->reg);
            busy_del(g, v->reg + 1);
            x = g_lexpr(g, e, v->reg);
            busy_add(g, v->reg);
            busy_add(g, v->reg + 1);
            if (is_kind(x, "pair") && x.lo == v->reg) return;
            g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
            g_emitf(g, "mov r%d, r%d", v->reg + 1, x.hi);
            g_lfree(g, x);
            return;
        }
        x = g_lexpr(g, e, v->reg);
        if (!(is_kind(x, "pair") && x.lo == v->reg)) {
            busy_del(g, v->reg);
            busy_del(g, v->reg + 1);
            if (!is_kind(x, "pair")) {
                /* FARK2RV: an integer constant for a long (not pointer) register variable is no far argument */
                g->lrvk = F.FARK2RV && is_kind(x, "imm") && v->ty && !ty_is_ptr(v->ty);
                g_lpair(g, e, v->reg);
                g->lrvk = 0;
            } else {
                g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
                g_emitf(g, "mov r%d, r%d", v->reg + 1, x.hi);
                g_lfree(g, x);
            }
            busy_add(g, v->reg);
            busy_add(g, v->reg + 1);
        }
        return;
    }
    x = g_lexpr(g, e, -1);
    if (F.LPCOPY && is_kind(x, "pair") && !x.owned && is_param_reg(x.lo) &&
        strcmp(v->where, "mem") == 0 && !v->has_page && !v->frame && nk(e, NK_ID) &&
        set_has(&g->params, e->name) &&
        !(F.LHOMEREG && g_lookup(g, e->name) && strcmp(g_lookup(g, e->name)->where, "home") == 0)) {
        LVal q = g_lalloc(g, -1);
        g_emitf(g, "mov r%d, r%d", q.lo, x.lo);
        g_emitf(g, "mov r%d, r%d", q.hi, x.hi);
        x = q;
    }
    if (is_kind(x, "imm") && (v->frame || (F.FARLST && v->has_page) ||
                              (F.LIRAMK && !v->has_page && v->addr >= 0xF600 && v->addr <= 0xFDFF &&
                               (x.imm & 0xFFFF) == 0 && (x.imm >> 16) != 0 && (x.imm >> 16) != 0xFFFF) ||
                              (((x.imm & 0xFFFF) != 0 && (x.imm & 0xFFFF) != 0xFFFF) &&
                               ((x.imm >> 16) != 0 && (x.imm >> 16) != 0xFFFF)))) {
        x = g_lpair(g, e, -1);
        from_imm = 1;
    }
    if (is_kind(x, "imm") && F.SEPARATE_FAR_NULL_ASSIGNMENT && F.PTRNULL &&
        v->ty && v->ty->is_far && x.imm == 0) {
        LVal p = g_lalloc(g, -1);
        g_emitf(g, "mov r%d, #0", p.lo);
        g_emitf(g, "mov r%d, #0", p.hi);
        g_emitf(g, "mov [0x%04X], r%d", (unsigned)v->addr, p.lo);
        g_emitf(g, "mov [0x%04X], r%d", (unsigned)(v->addr + 2), p.hi);
        g_clobber(g, p.lo);
        g_clobber(g, p.hi);
        g_setdesc(g, p.lo, cc_strf("%s#plo", v->name), 2, "st", NULL);
        g_setdesc(g, p.hi, cc_strf("%s#phi", v->name), 2, "st", NULL);
        g_lfree(g, p);
    } else if (is_kind(x, "imm")) {
        int step;
        for (step = 0; step < 2; step++) {
            int off = step ? 2 : 0;
            unsigned w = step ? (x.imm >> 16) : (x.imm & 0xFFFF);
            if (w == 0 || w == 0xFFFF) {
                g_emitf(g, "mov [0x%04X], %s", (unsigned)(v->addr + off), w == 0 ? "ZEROS" : "ONES");
            } else {
                int r = g_alloc(g, 2, 0, 1);
                g_to_reg(g, op_imm((int)w, 2, NULL), r, 2, 0);
                g_emitf(g, "mov [0x%04X], r%d", (unsigned)(v->addr + off), r);
                g_free(g, op_reg(r, 2));
            }
        }
    } else {
        int prot;
        if (is_kind(x, "mem") || is_kind(x, "far")) x = g_lpair(g, e, -1);
        if (md_hit(g, x.lo, x.hi) && !v->has_page) {
            g_out_pop(g);
            g_emitf(g, "mov %s, MDL", amem((unsigned)v->addr));
            /* MDLRB: the product's low word is read back from MDL into the pair's low register (R4 or R2) after the
               store: f_497D2 (x_E582 = 20 * (uint32)x_E580 in R2:R3) and the second product of f_328BE (0x329C8);
               stock drops it when the next statement starts by loading that register (f_328BE 0x329B2, LPRODRUN below). */
            /* LPRODRUN (read-back): no read-back (and no protection) when the next statement is another long product stored to
               memory, which loads its operand into that low register at once (f_328BE 0x329B2: mov [0xE37A], r3;
               movbz r2, [0x0B11]; mulu r2, r1) */
            int rbdead = F.LPRODRUN && x.lo != 4 && lprod_store(g, g->next_stmt);
            if ((x.lo == 4 || F.MDLRB) && !rbdead) g_emitf(g, "mov r%d, [0xFE0E]", x.lo);
            g_emitf(g, "mov %s, r%d", amem((unsigned)v->addr + 2), x.hi);
            if (F.LMDPROT && !rbdead) {
                /* LMDPROT: the MDL read-back and the high word stay protected (word allocations) up to a label or call */
                g->has_lmd = 1;
                g->lmd_svw = 0;
                g->lmd_lo = x.lo;
                g->lmd_hi = x.hi;
                g->lmd_line = g->nout;
                g->lmd_stmt = g->stmt_no;
            }
            md_clr(g);
            g_lfree(g, x);
            g_invalidate_var(g, v->name);
            return;
        }
        if (F.RVSTORE && is_kind(x, "pair") && reg_has(g, x.lo) && reg_has(g, x.hi) && !v->has_page && v->ty && (v->ty->is_huge || (!ty_is_ptr(v->ty) && v->ty->sign))) {
            LVal t = g_lalloc(g, -1);
            g_emitf(g, "mov r%d, r%d", t.lo, x.lo);
            g_emitf(g, "mov r%d, r%d", t.hi, x.hi);
            g_lfree(g, x);
            x = t;
        }
        if (F.FARLST && v->has_page) g_emitf(g, "extp #0x%03X, #2", v->page & 0xFFF);
        g_emitf(g, "mov %s, r%d", amem((unsigned)v->addr), x.lo);
        g_emitf(g, "mov %s, r%d", amem((unsigned)v->addr + 2), x.hi);
        g_lfree(g, x);
        g_invalidate_var(g, v->name);
        prot = from_imm || nk(e, NK_ID) || (nk(e, NK_Cast) && g_is_address(g, e->expr)) ||
               nk(e, NK_ArrayRef) || is_unop(e, "*") || (F.LPRODRUN && nk(e, NK_FuncCall) && lprod_store(g, g->next_stmt));
        if (prot && x.lo < 8 && x.hi < 8) {
            g_setdesc(g, x.lo, cc_strf("%s.lo", v->name), 2, "st", NULL);
            g_setdesc(g, x.hi, cc_strf("%s.hi", v->name), 2, "st", NULL);
        } else if (F.LCALLST && x.lo < 8 && x.hi < 8 && nk(e, NK_FuncCall) && strcmp(v->where, "mem") == 0 && v->ty && ty_is_ptr(v->ty) &&
                   !v->has_page && !v->frame) {
            /* LCALLST: a long call result stored to memory stays in its registers, which a later read of the
             * variable as a pair reuses */
            g_setdesc(g, x.lo, cc_strf("%s#clo", v->name), 2, "st", NULL);
            g_setdesc(g, x.hi, cc_strf("%s#chi", v->name), 2, "st", NULL);
        } else if (F.LCALLST && (prot || nk(e, NK_Assignment)) && x.lo == 10 && x.hi == 11 &&
                   strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4 &&
                   !v->ty->is_vol && !v->has_page && !v->frame) {
            g_setdesc(g, x.lo, cc_strf("%s#clo", v->name), 2, "st", NULL);
            g_setdesc(g, x.hi, cc_strf("%s#chi", v->name), 2, "st", NULL);
        } else if (F.LSTPROT && x.lo < 8 && x.hi < 8 && g_is_long(g, e) && ((!nk(e, NK_FuncCall) && !(F.LCALLADD && nk(e, NK_BinaryOp) && nk(e->left, NK_FuncCall))) || (F.LCALLPROT && !v->ty->is_vol && !v->has_page && !v->frame && g->next_stmt && ((nk(g->next_stmt, NK_FuncCall) && g->next_stmt->args && g->next_stmt->args->exprs && g->next_stmt->args->exprs->next && g->next_stmt->args->exprs->next->next) || (nk(g->next_stmt, NK_Assignment) && nk(g->next_stmt->rvalue, NK_FuncCall) && g->next_stmt->rvalue->args && g->next_stmt->rvalue->args->exprs && g->next_stmt->rvalue->args->exprs->next && g->next_stmt->rvalue->args->exprs->next->next))))) {
            g_setdesc(g, x.lo, cc_strf("%s#lo", v->name), 2, "st", NULL);
            g_setdesc(g, x.hi, cc_strf("%s#hi", v->name), 2, "st", NULL);
        }
        return;
    }
    g_invalidate_var(g, v->name);
}

LVal g_ltrunc(Gen *g, Node *e, int want) {
    int sh = 0;
    long long c = 0;
    if (!e) cc_raise("unsupported long expression null");
    if (F.LMUL && is_binop(e, ">>") && cval(e->right, &sh) && sh == 16 && is_mul16(g, e->left)) {
        int w = (want >= 0 && reg_has(g, want)) ? want : (g->has_cur_rv_target && reg_has(g, g->cur_rv_target) ? g->cur_rv_target : -1);
        if (F.TARGETED_LONG_TRUNCATION && w >= 0) {
            Node *la = e->left->left, *lb = e->left->right;
            int lk = 0;
            while (nk(la, NK_Cast) && g_is_long(g, la)) la = la->expr;
            while (nk(lb, NK_Cast) && g_is_long(g, lb)) lb = lb->expr;
            if (cval(la, &lk) && lk >= 0 && lk <= 0xFFFF && nk(lb, NK_ID) && g_lookup(g, lb->name) &&
                !strcmp(g_lookup(g, lb->name)->where, "reg")) {
                g_emitf(g, "mov r%d, #0x%04X", w, lk & 0xFFFF);
                g_emitf(g, "mulu r%d, r%d", w, g_lookup(g, lb->name)->reg);
                g_emitf(g, "mov r%d, [0xFE0E]", w);
                g_emitf(g, "mov r%d, [0xFE0C]", w);
                g_clobber(g, w);
                g->has_flags = 1;
                g->flags_reg = w;
                return lv_wreg(w);
            }
        }
        LVal p = lmul16(g, e->left, -1);
        g_lfree(g, p);
        return lv_mem(0xFE0C);
    }
    if (F.LMUL && nk(e, NK_Cast) && g_is_long(g, e->expr) && nk(e->expr, NK_BinaryOp) && e->expr->op &&
        (!strcmp(e->expr->op, "/") || !strcmp(e->expr->op, "%")))
        e = e->expr;
    if (F.LMULDIV && nk(e, NK_BinaryOp) && e->op && !strcmp(e->op, "/") && is_mul16(g, e->left)) {
        int dk = 0, mk = 0;
        if (cval(e->right, &dk) && dk > 0 && dk <= 0xFFFF && cval(e->left->right, &mk) && mk >= 0 && mk <= 0xFFFF) {
            int rdiv = g_alloc(g, 2, 0, 1);
            Node *lhs = e->left->left;
            Op a;
            int ra;
            while (nk(lhs, NK_Cast) && g_is_long(g, lhs)) lhs = lhs->expr;
            g_emitf(g, "mov r%d, #0x%04X", rdiv, dk & 0xFFFF);
            busy_add(g, rdiv);
            g_clobber(g, rdiv);
            a = g_expr(g, lhs, 2, -1, 0);
            if (strcmp(a.kind, "reg") == 0 && a.size == 1) a = g_widen(g, a, 2, -1);
            ra = g_to_some_reg(g, a, 2, 0);
            g_emitf(g, "mov r10, r%d", rdiv);
            busy_del(g, rdiv);
            g_emitf(g, "mov r2, #0x%04X", mk & 0xFFFF);
            g_emitf(g, "mulu r%d, r2", ra);
            g_free(g, op_reg(ra, 2));
            g_emitf(g, "mov r5, [0xFE0C]");
            g_emitf(g, "mov r4, [0xFE0E]");
            g_emitf(g, "mov [0xFE0C], r5");
            g_emitf(g, "mov [0xFE0E], r4");
            g_emitf(g, "divlu r10");
            g_emitf(g, "mov r10, [0xFE0E]");
            g_clobber(g, 2);
            g_clobber(g, 4);
            g_clobber(g, 5);
            g_clobber(g, 10);
            busy_add(g, 10);
            return lv_wreg(10);
        }
        if (F.TARGETED_LONG_TRUNCATION && word_operand(g, e->right)) {
            Node *dw = word_operand(g, e->right);
            Node *la = e->left->left, *lb = e->left->right;
            int lk = 0;
            while (nk(la, NK_Cast) && g_is_long(g, la)) la = la->expr;
            while (nk(lb, NK_Cast) && g_is_long(g, lb)) lb = lb->expr;
            if (cval(la, &lk) && lk >= 0 && lk <= 0xFFFF && nk(lb, NK_ID) && g_lookup(g, lb->name) &&
                !strcmp(g_lookup(g, lb->name)->where, "reg")) {
                Op dv = g_expr(g, dw, 2, -1, 0);
                int rdiv = g_to_some_reg(g, dv, 2, 0);
                int rk, rb = g_lookup(g, lb->name)->reg;
                busy_add(g, rdiv);
                rk = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, #0x%04X", rk, lk & 0xFFFF);
                g_clobber(g, rk);
                g_emitf(g, "mov r10, r%d", rdiv);
                busy_del(g, rdiv);
                g_free(g, op_reg(rdiv, 2));
                g_emitf(g, "mulu r%d, r%d", rk, rb);
                g_free(g, op_reg(rk, 2));
                g_emitf(g, "mov r5, [0xFE0C]");
                g_emitf(g, "mov r4, [0xFE0E]");
                g_emitf(g, "mov [0xFE0C], r5");
                g_emitf(g, "mov [0xFE0E], r4");
                g_emitf(g, "divlu r10");
                g_emitf(g, "mov r10, [0xFE0E]");
                g_clobber(g, 4);
                g_clobber(g, 5);
                g_clobber(g, 10);
                busy_add(g, 10);
                return lv_wreg(10);
            }
            if (cval(dw, &dk) && dk > 0 && dk <= 0xFFFF && nk(lb, NK_ID) && g_lookup(g, lb->name) &&
                !strcmp(g_lookup(g, lb->name)->where, "reg")) {
                int rdiv = g_alloc(g, 2, 0, 1);
                Op a;
                int ra, rb = g_lookup(g, lb->name)->reg;
                LVal tmp;
                g_emitf(g, "mov r%d, #0x%04X", rdiv, dk & 0xFFFF);
                busy_add(g, rdiv);
                g_clobber(g, rdiv);
                a = g_expr(g, la, 2, -1, 0);
                if (strcmp(a.kind, "reg") == 0 && a.size == 1) a = g_widen(g, a, 2, -1);
                ra = g_to_some_reg(g, a, 2, 0);
                g_emitf(g, "mulu r%d, r%d", ra, rb);
                g_free(g, op_reg(ra, 2));
                tmp = g_lalloc(g, (F.TARGETED_LONG_TRUNCATION && ra == 2) ? 2 : -1);
                g_emitf(g, "mov r%d, [0xFE0C]", tmp.hi);
                g_emitf(g, "mov r%d, [0xFE0E]", tmp.lo);
                g_emitf(g, "mov [0xFE0C], r%d", tmp.hi);
                g_emitf(g, "mov [0xFE0E], r%d", tmp.lo);
                g_clobber(g, tmp.lo);
                g_clobber(g, tmp.hi);
                g_lfree(g, tmp);
                g_emitf(g, "divlu r%d", rdiv);
                g_emitf(g, "mov r%d, [0xFE0E]", rdiv);
                g_clobber(g, rdiv);
                return lv_wreg(rdiv);
            }
        }
    }
        if (F.LMUL && nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "/") || !strcmp(e->op, "%")) &&
        nk(e->left, NK_ID) && word_operand(g, e->right)) {
        Var *v = g_lookup(g, e->left->name);
        if (v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 4) {
            Node *w = word_operand(g, e->right);
            Op d = g_expr(g, w, 2, -1, 0);
            int rd;
            if (strcmp(d.kind, "reg") == 0 && d.size == 1) d = g_widen(g, d, 2, -1);
            rd = g_to_some_reg(g, d, 2, 0);
            g_emitf(g, "mov MDH, [0x%04X]", (unsigned)(v->addr + 2) & 0xFFFF);
            g_emitf(g, "mov MDL, [0x%04X]", (unsigned)v->addr & 0xFFFF);
            g_emitf(g, "%s r%d", v->ty->sign ? "divl" : "divlu", rd);
            g_emitf(g, "mov r%d, [0x%04X]", rd, e->op[0] == '/' ? 0xFE0E : 0xFE0C);
            g_clobber(g, rd);
            return lv_wreg(rd);
        }
    }
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        if (F.LVOLLO && v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->is_vol && !v->has_page && !v->frame) {
            int r = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, [0x%04X]", r, (unsigned)(v->addr + 2) & 0xFFFF);
            g_emitf(g, "mov r%d, [0x%04X]", r, (unsigned)v->addr & 0xFFFF);
            g_clobber(g, r);
            return lv_wreg(r);
        }
        if (v && strcmp(v->where, "mem") == 0) return lv_mem(v->addr);
        if (v && strcmp(v->where, "reg") == 0) {
            if (F.LTRCP && want < 0) {
                int r = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, r%d", r, v->reg);
                g_clobber(g, r);
                return lv_wreg(r);
            }
            return lv_wreg(v->reg);
        }
    }
    if (is_binop(e, ">>") && cval(e->right, &sh) && sh == 16 && nk(e->left, NK_ID)) {
        Var *v = g_lookup(g, e->left->name);
        if (v && strcmp(v->where, "mem") == 0 && !(F.LOAD_SIGNED_LONG_MEMORY_SHIFTS && v->ty && v->ty->sign)) return lv_mem(v->addr + 2);
        if (v && strcmp(v->where, "reg") == 0) return lv_wreg(v->reg + 1);
    }
    if (nk(e, NK_Cast) && g_is_long(g, e->expr)) return g_ltrunc(g, e->expr, want);
    if (F.LTRUNC_OP && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "+") || !strcmp(e->op, "-") || !strcmp(e->op, "&") ||
         !strcmp(e->op, "|") || !strcmp(e->op, "^")) &&
        g_is_long(g, e->left) && g_is_long(g, e->right) && !lcval(e->right, &c)) {
        int mem_right = 0;
        if (F.LTRUNCM && nk(e->right, NK_ID)) {
            Var *rv = g_lookup(g, e->right->name);
            if (rv && strcmp(rv->where, "mem") == 0 && !rv->has_page) mem_right = 1;
        }
        if (!mem_right) {
            LVal p = g_lpair(g, e->left, want);
            LVal r;
            int lsaved = lpair_call_save(g, p, e->right);
            const char *mn = "xor";
            r = g_lpair(g, e->right, -1);
            if (lsaved) { g_lfree(g, p); p = lpair_call_restore_avoid(g, r); }
            if (e->op[0] == '+') mn = "add";
            else if (e->op[0] == '-' && !e->op[1]) mn = "sub";
            else if (e->op[0] == '&') mn = "and";
            else if (e->op[0] == '|') mn = "or";
            g_emitf(g, "%s r%d, r%d", mn, p.lo, r.lo);
            g_lfree(g, r);
            busy_del(g, p.hi);
            g_clobber(g, p.lo);
            return lv_wreg(p.lo);
        }
    }
    {
        LVal p = g_lpair(g, e, want);
        if (nk(e, NK_Cast) && g_is_address(g, e->expr) && p.lo == 10 && p.hi == 11 &&
            !busy_has(g, 2) && !busy_has(g, 3) && !reg_has(g, 2) && !reg_has(g, 3)) {
            g_emitf(g, "mov r2, r%d", p.lo);
            g_emitf(g, "mov r3, r%d", p.lo);
            g_lfree(g, p);
            busy_add(g, 2);
            g_clobber(g, 2);
            g_clobber(g, 3);
            return lv_wreg(2);
        }
        busy_del(g, p.hi);
        return lv_wreg(p.lo);
    }
}

/* LCMPRF: the right side of a long compare is an element of an array with a variable index, or an object
 * under a data page (EXTP) */
static int lcmp_right_first(Gen *g, Node *r) {
    long long k = 0;
    Node *b = r;

    while (nk(b, NK_StructRef) && b->op && !strcmp(b->op, ".")) b = b->name_n;
    if (nk(b, NK_ArrayRef) && !lcval(b->subscript, &k)) return 1;
    if (nk(b, NK_ArrayRef)) b = b->name_n;
    if (nk(b, NK_ID)) {
        Var *v = g_lookup(g, b->name);
        if (v && strcmp(v->where, "mem") == 0 && v->has_page) return 1;
    }
    return 0;
}

/* PMRF: a long compare whose right side is a member read through a pointer (`p->f`, `*p`) and whose left side is
 * not a memory read (a register variable, a cast or an operator) and neither side calls: the right side is loaded
 * first, then the left, then subtracted (f_46E16 0x46E32, f_34C8C 0x3585E) */
int pmrf_applies(Gen *g, Node *e) {
    Node *r = e->right, *l = e->left, *b = NULL;
    long long k = 0;
    if (!F.PMRF || finder_any(e->right, NK_FuncCall) || finder_any(e->left, NK_FuncCall)) return 0;
    /* a member read is lowered to `((T *)p)[k]`; `*p` stays a dereference */
    if (nk(r, NK_ArrayRef) && lcval(r->subscript, &k) && nk(r->name_n, NK_Cast)) b = r->name_n->expr;
    else if (is_unop(r, "*")) b = r->expr;
    if (!nk(b, NK_ID)) return 0;
    {
        Var *pv = g_lookup(g, b->name);
        if (!pv || !ty_is_ptr(pv->ty)) return 0;
    }
    if (nk(l, NK_ID)) {
        Var *v = g_lookup(g, l->name);
        return v && !strcmp(v->where, "reg");
    }
    return nk(l, NK_BinaryOp) || nk(l, NK_Cast);
}

int g_lcompare(Gen *g, Node *e, const char *lab, int when) {
    const char *op = when ? e->op : cc_negcmp(e->op);
    Type *lt = g_etype(g, e->left);
    Type *rt = g_etype(g, e->right);
    long long rc = 0;
    int has_rc = lcval(e->right, &rc);
    int signed_ = lt->sign && (rt->sign || has_rc);
    int l0;
    long long sub = 0;
    LVal x, r;
    char lo[48], hi[48];
    if (nk(e->right, NK_Constant) && ends_u(e->right->value)) signed_ = 0;
    l0 = is_unop(e->left, "*") ||
         (nk(e->left, NK_ArrayRef) && lcval(e->left->subscript, &sub) && sub == 0 &&
          !(nk(e->left->name_n, NK_Cast) && is_binop(e->left->name_n->expr, "+")));
    if (F.LCMPR && l0 && !has_rc &&
        (nk(e->right, NK_BinaryOp) || is_unop(e->right, "~"))) {
        r = g_lpair(g, e->right, -1);
        x = g_lpair(g, e->left, -1);
        g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
        g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
        g_lfree(g, r);
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
        return 0;
    }
    if (F.LCMPCALL && !has_rc && (finder_any(e->right, NK_FuncCall) || g_is_huge_long_deref(g, e->right)) && !finder_any(e->left, NK_FuncCall)) {
        /* LCMPCALL: a call on the right side of a long compare runs first (its result stays in r4/r5), then the
         * left side is loaded into another pair and subtracted; loading the left first lost it to the call */
        r = g_lpair(g, e->right, -1);
        x = g_lpair(g, e->left, -1);
        g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
        g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
        g_lfree(g, r);
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
        return 0;
    }
    if (!has_rc && !nk(e->left, NK_ID) && pmrf_applies(g, e)) {
        /* PMRF: the pointer member read on the right is loaded first, then the computed left, then subtracted */
        r = g_lpair(g, e->right, -1);
        x = g_lpair(g, e->left, -1);
        g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
        g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
        g_lfree(g, r);
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
        return 0;
    }
    if (F.LCMPRF && !has_rc && lcmp_right_first(g, e->right) && nk(e->left, NK_ID)) {
        /* LCMPRF: a right side read through an index or a page is loaded first, then the left, then subtracted */
        r = g_lpair(g, e->right, -1);
        x = g_lpair(g, e->left, -1);
        g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
        g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
        g_lfree(g, r);
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
        return 0;
    }
    x = g_lexpr(g, e->left, -1);
    if (is_kind(x, "pair") && lpair_call_save(g, x, e->right)) {
        /* LCALLSAVE: both sides of the compare contain calls; keep the left across the right */
        LVal rr = g_lpair(g, e->right, -1);
        x = lpair_call_restore_avoid(g, rr);
        g_emitf(g, "sub r%d, r%d", x.lo, rr.lo);
        g_emitf(g, "subc r%d, r%d", x.hi, rr.hi);
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
        g_lfree(g, rr);
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
        return 0;
    }
    if (F.LZOR && (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0) && has_rc && rc == 0) {
        int t;
        if (!is_kind(x, "pair")) x = g_lpair(g, e->left, -1);
        t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, r%d", t, x.lo);
        g_emitf(g, "or r%d, r%d", t, x.hi);
        g_clobber(g, t);
        g_free(g, op_reg(t, 2));
        g_lfree(g, x);
        g_emitf(g, "jmpr %s, %s", strcmp(op, "==") == 0 ? "cc_EQ" : "cc_NE", lab);
        return 0;
    }
    if (is_kind(x, "pair") && !x.owned) {
        const char *strict, *other;
        char *skip;
        r = g_lexpr(g, e->right, -1);
        lsrc(g, r, lo, sizeof lo, hi, sizeof hi);
        if (F.LEQLO && (!strcmp(op, "==") || !strcmp(op, "!="))) {
            /* LEQLO units: a register pair compared for (in)equality tests its low word first */
            skip = g_newlab(g);
            g_emitf(g, "cmp r%d, %s", x.lo, lo);
            g_emitf(g, "jmpr cc_NE, %s", strcmp(op, "!=") == 0 ? lab : skip);
            g_emitf(g, "cmp r%d, %s", x.hi, hi);
            g_emitf(g, "jmpr %s, %s", strcmp(op, "!=") == 0 ? "cc_NE" : "cc_EQ", lab);
            g_label(g, skip);
            return 0;
        }
        if (F.LCMPNE && !signed_ && is_kind(r, "imm") &&
            strcmp(op, "==") != 0 && strcmp(op, "!=") != 0) {
            /* LCMPNE units: an unsigned order compare with a constant tests the low word only when the high
             * words are equal, and one conditional jump reads the flags of whichever compare ran last */
            skip = g_newlab(g);
            g_emitf(g, "cmp r%d, %s", x.hi, hi);
            g_emitf(g, "jmpr cc_NE, %s", skip);
            g_emitf(g, "cmp r%d, %s", x.lo, lo);
            g_label(g, skip);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
            return 0;
        }
        if (F.LCMPRVK && signed_ && is_kind(r, "imm") && nk(e->left, NK_ID) && !is_param_reg(x.lo) &&
            strcmp(op, "==") != 0 && strcmp(op, "!=") != 0) {
            /* LCMPRVK: a signed order compare of a long local register variable with a constant copies the pair
             * and subtracts the constant (sub/subc immediates); one signed jump reads the flags.  Not for a
             * parameter pair (f_3FB5C keeps the high/low compares) */
            LVal y = g_lalloc(g, -1);
            g_emitf(g, "mov r%d, r%d", y.lo, x.lo);
            g_emitf(g, "mov r%d, r%d", y.hi, x.hi);
            g_emitf(g, "sub r%d, #%u", y.lo, (unsigned)(r.imm & 0xFFFF));
            g_emitf(g, "subc r%d, #%u", y.hi, (unsigned)((r.imm >> 16) & 0xFFFF));
            g_clobber(g, y.lo);
            g_clobber(g, y.hi);
            g_lfree(g, y);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 1), lab);
            return 0;
        }
        g_emitf(g, "cmp r%d, %s", x.hi, hi);
        if (!strcmp(op, "==") || !strcmp(op, "!=")) {
            skip = g_newlab(g);
            g_emitf(g, "jmpr cc_NE, %s", strcmp(op, "!=") == 0 ? lab : skip);
            g_emitf(g, "cmp r%d, %s", x.lo, lo);
            g_emitf(g, "jmpr %s, %s", strcmp(op, "!=") == 0 ? "cc_NE" : "cc_EQ", lab);
            g_label(g, skip);
            return 0;
        }
        strict = (!strcmp(op, "<") || !strcmp(op, "<=")) ? "<" : ">";
        other = strict[0] == '<' ? ">" : "<";
        skip = g_newlab(g);
        if (F.LCMPZ && !signed_ && is_kind(r, "imm") && (r.imm >> 16) == 0) {
            /* LCMPZSK: the high-word NE always goes to the low compare's jump, for > as well (every stock site) */
            if (strict[0] == '>' && !F.LCMPZSK)
                g_emitf(g, "jmpr cc_NE, %s", lab);
            else
                g_emitf(g, "jmpr cc_NE, %s", skip);
            g_emitf(g, "cmp r%d, %s", x.lo, lo);
            g_label(g, skip);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
            return 0;
        }
        g_emitf(g, "jmpr %s, %s", cc_ccmap(strict, signed_), lab);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(other, signed_), skip);
        g_emitf(g, "cmp r%d, %s", x.lo, lo);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
        g_soft_label(g, skip);
        return 0;
    }
    if (!is_kind(x, "pair")) x = g_lpair(g, e->left, -1);
    r = g_lexpr(g, e->right, -1);
    lsrc(g, r, lo, sizeof lo, hi, sizeof hi);
    g_emitf(g, "sub r%d, %s", x.lo, lo);
    g_emitf(g, "subc r%d, %s", x.hi, hi);
    if (F.LCMPCLOB) {
        /* LCMPCLOB: the compare subtracted in place; the pair no longer holds what the cache says */
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
    }
    g_lfree(g, r);
    g_lfree(g, x);
    g_emitf(g, "jmpr %s, %s", cc_ccmap(op, signed_), lab);
    return 0;
}
