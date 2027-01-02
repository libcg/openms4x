#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* INCCMPR: a structure member, maybe under casts */
static int inccmpr_member(Node *r) {
    while (nk(r, NK_Cast)) r = r->expr;
    /* a member of a global structure has been folded to an ID "object.member" */
    return nk(r, NK_StructRef) || (nk(r, NK_ID) && strchr(r->name, '.') != NULL);
}

/* Statement conditions. A compare shape that would change operand order
   raises until that rule is implemented. */

static int byte_ok(int r) { return r >= 0 && r < 8; }

static const char *cc_inv(const char *cc) {
    if (!strcmp(cc, "cc_EQ")) return "cc_NE";
    if (!strcmp(cc, "cc_NE")) return "cc_EQ";
    if (!strcmp(cc, "cc_ULT")) return "cc_UGE";
    if (!strcmp(cc, "cc_UGE")) return "cc_ULT";
    if (!strcmp(cc, "cc_UGT")) return "cc_ULE";
    if (!strcmp(cc, "cc_ULE")) return "cc_UGT";
    if (!strcmp(cc, "cc_SLT")) return "cc_SGE";
    if (!strcmp(cc, "cc_SGE")) return "cc_SLT";
    if (!strcmp(cc, "cc_SGT")) return "cc_SLE";
    if (!strcmp(cc, "cc_SLE")) return "cc_SGT";
    if (!strcmp(cc, "cc_V")) return "cc_NV";
    if (!strcmp(cc, "cc_NV")) return "cc_V";
    if (!strcmp(cc, "cc_N")) return "cc_NN";
    if (!strcmp(cc, "cc_NN")) return "cc_N";
    cc_raise("bad cc %s", cc ? cc : "");
    return cc;
}

static int ends_comma(const char *ln, const char *lab) {
    size_t n, m;
    if (!ln || !lab) return 0;
    n = strlen(ln);
    m = strlen(lab);
    return n >= m + 2 && ln[n - m - 2] == ',' && ln[n - m - 1] == ' ' && strcmp(ln + n - m, lab) == 0;
}

static BitLeaf bit_none(void) {
    BitLeaf b;
    memset(&b, 0, sizeof b);
    return b;
}

static BitLeaf bit_addr_pos(int addr, int bit, int pos) {
    BitLeaf b = bit_none();
    b.ok = 1;
    b.positive = pos;
    snprintf(b.addr, sizeof b.addr, "0x%04X.%d", addr & 0xFFFF, bit);
    return b;
}

static BitLeaf bit_var_pos(Var *v, int pos) {
    if (strcmp(v->where, "reg") == 0) {
        BitLeaf b = bit_none();
        b.ok = 1;
        b.positive = pos;
        snprintf(b.addr, sizeof b.addr, "r%d.0", v->reg);
        return b;
    }
    return bit_addr_pos(v->addr, v->bit, pos);
}

BitLeaf g_bit_leaf(Gen *g, Node *e) {
    int neg = 0, c = 0;
    while (g_is_not(e)) {
        neg = !neg;
        e = e->expr;
    }
    if (g_is_op(e, "==") || g_is_op(e, "!=")) {
        if (nk(e->left, NK_ID) && cval(e->right, &c) && (c == 0 || c == 1)) {
            Var *v = g_lookup(g, e->left->name);
            if (v && v->ty && ty_is_bit(v->ty)) {
                int pos = (c == 1) == (strcmp(e->op, "==") == 0);
                return bit_var_pos(v, pos != neg);
            }
            return bit_none();
        }
        if (cval(e->right, &c) && c == 0 && g_is_op(e->left, "&")) {
            BitLeaf r = g_bit_leaf(g, e->left);
            if (r.ok) {
                r.positive = r.positive == (strcmp(e->op, "!=") == 0);
                return r;
            }
            return bit_none();
        }
    }
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        if (v && v->ty && ty_is_bit(v->ty))
            return bit_var_pos(v, !neg);
    }
    if (F.BFPTR && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        (!strcmp(e->name_n->name, "_bfrp") || !strcmp(e->name_n->name, "_bfr")) &&
        e->args && e->args->exprs && e->args->exprs->next && e->args->exprs->next->next) {
        int pos = 0, w = 0;
        Node *a0 = e->args->exprs;
        if (cval(a0->next, &pos) && cval(a0->next->next, &w) && w == 1) {
            /* BFPTR: a one-bit field through a pointer tests its bit in the container (jnb rN.b) */
            BitLeaf b = bit_none();
            b.ok = 1;
            b.is_mask = 1;
            b.positive = !neg;
            b.mask_expr = a0;
            b.mask_bit = pos;
            return b;
        }
    }
    if (g_is_op(e, "&") && cval(e->right, &c) && c > 0 && (c & (c - 1)) == 0 && c <= 0x8000) {
        BitLeaf b = bit_none();
        int n = 0, x = c;
        b.ok = 1;
        b.is_mask = 1;
        b.positive = !neg;
        b.mask_expr = e->left;
        while (x > 1) { x >>= 1; n++; }
        b.mask_bit = n;
        return b;
    }
    return bit_none();
}

int g_plain_bit(Gen *g, Node *e) {
    BitLeaf b = g_bit_leaf(g, e);
    return b.ok && !b.is_mask;
}

char *g_bit_addr(Gen *g, BitLeaf b) {
    Op op;
    int r;
    if (!b.ok) cc_raise("bit address");
    if (!b.is_mask) return cc_strdup(b.addr);
    if (nk(b.mask_expr, NK_ID)) {
        Var *v = g_lookup(g, b.mask_expr->name);
        if (v && strcmp(v->where, "mem") == 0 &&
            ((v->addr >= 0xFD00 && v->addr <= 0xFDFF) || (v->addr >= 0xFF00 && v->addr <= 0xFFDF)))
            return cc_strf("0x%04X.%d", v->addr & 0xFFFF, b.mask_bit);
    }
    op = g_expr(g, b.mask_expr, 2, -1, 0);
    if (strcmp(op.kind, "reg") == 0 && op.size == 1) op = g_widen(g, op, 2, -1);
    r = g_to_some_reg(g, op, 2, 0);
    if (F.CACHE_BITFIELD_MASK_REGISTERS && F.BFPTR && !nk(b.mask_expr, NK_ID) && !cache_get(g, r))
        cache_put_var(g, r, "@bf", 2, "pst", NULL);
    g_free(g, op_reg(r, 2));
    return cc_strf("r%d.%d", r, b.mask_bit);
}

void g_soft_label(Gen *g, const char *l) { g_out_raw(g, cc_strf("%s:", l)); }

void g_and_label(Gen *g, const char *l, int mark) {
    int i, ref = 0;
    if (mark < 0) mark = 0;
    for (i = mark; i < g->nout; i++) {
        if (!ends_comma(g->out[i], l)) continue;
        /* Output lines are indented, so a leading "jmpr " is not a peephole here. */
        if (strncmp(g->out[i], "jmpr ", 5) == 0 && i + 2 == g->nout &&
            strncmp(g->out[i + 1], "jmpr cc_UC,", 11) == 0)
            continue;
        ref = 1;
    }
    if (ref) g_label(g, l);
    else g_soft_label(g, l);
}

static int neg_mask(Gen *g, Node *e, const char *lab, int when_set) {
    BitLeaf b;
    Var *v;
    char *addr;
    if (!e) return 0;
    b = g_bit_leaf(g, e);
    if (!b.ok || !b.is_mask || g->no_mask) return 0;
    if (!nk(b.mask_expr, NK_ID)) return 0;
    v = g_lookup(g, b.mask_expr->name);
    if (!v || strcmp(v->where, "mem") != 0 || !v->ty || v->ty->size != 2) return 0;
    if (F.NMIRAM && v->addr >= 0xF000 && v->addr < 0xFD00) return 0;
    addr = g_bit_addr(g, b);
    g_emitf(g, "%s %s, %s", (when_set == b.positive) ? "jb" : "jnb", addr, lab);
    return 1;
}

static void tj(Gen *g, Node *e, const char *T, int clear);
static void fj(Gen *g, Node *e, const char *fl);
static Node *inline_expr(Node *call);

static void with_logr(Gen *g, void (*fn)(Gen *, Node *, const char *), Node *e, const char *lab) {
    g->logr++;
    fn(g, e, lab);
    g->logr--;
}

static void tj_right(Gen *g, Node *e, const char *T) { tj(g, e, T, 0); }

static void orr_tj(Gen *g, Node *e, const char *T, int clear) {
    if (!F.ORLD) {
        g->logr++;
        tj(g, e, T, clear);
        g->logr--;
        return;
    }
    g->andr++;
    g->logr++;
    tj(g, e, T, clear);
    g->logr--;
    g->andr--;
}

static void orr_fj(Gen *g, Node *e, const char *fl) {
    if (!F.ORLD) {
        with_logr(g, fj, e, fl);
        return;
    }
    g->andr++;
    with_logr(g, fj, e, fl);
    g->andr--;
}

static int cstarts(const char *s, const char *p) { return strncmp(s, p, strlen(p)) == 0; }
static const char *lstrip(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}
static int inl_has(Gen *g, int k) {
    int i;
    if (k >= g->inl_at) return 1;
    for (i = 0; i < g->ninl; i++)
        if (g->inl_lo[i] <= k && k < g->inl_hi[i]) return 1;
    return 0;
}
static int inl_jump_line(const char *t) {
    const char *p;
    if (cstarts(t, "jb ") || cstarts(t, "jnb ") || cstarts(t, "jmpr cc_")) {
        p = strchr(t, ',');
        return p && p[1] == ' ' && p[2] != 0 && !strchr(p + 2, ' ');
    }
    return 0;
}
static int bitop_byte(const char *t, const char *a) {
    const char *p = t;
    if (cstarts(t, "bmovn ")) p = t + 6;
    else if (cstarts(t, "bmov ")) p = t + 5;
    else if (cstarts(t, "bset ")) p = t + 5;
    else if (cstarts(t, "bclr ")) p = t + 5;
    else return 0;
    if (!cstarts(p, a) || p[strlen(a)] != '.') return 0;
    return isdigit((unsigned char)p[strlen(a) + 1]);
}
static int known_bit(Gen *g, Node *e, int *val) {
    int neg = 0, k;
    Var *v;
    char a[16], setb[40], clrb[40];
    if (!F.BITKNOWN || !g->inl) return 0;
    if (g_is_not(e) && nk(e->expr, NK_ID)) { e = e->expr; neg = 1; }
    if (!nk(e, NK_ID) || !e->name) return 0;
    v = map_get(g->globals, e->name);
    if (!v || !v->ty || !ty_is_bit(v->ty) || v->ty->is_vol) return 0;
    snprintf(a, sizeof a, "0x%04X", v->addr & 0xFFFF);
    snprintf(setb, sizeof setb, "bset %s.%d", a, v->bit);
    snprintf(clrb, sizeof clrb, "bclr %s.%d", a, v->bit);
    for (k = g->nout - 1; k >= 0; k--) {
        const char *t = lstrip(g->out[k]);
        int inr = inl_has(g, k);
        char bmov[48];
        if (inr && ((t[0] && t[strlen(t) - 1] == ':') || inl_jump_line(t))) continue;
        if (inr && (!strcmp(t, "bset PSW.6") || !strcmp(t, "bclr PSW.6"))) continue;
        if (!t[0] || t[strlen(t) - 1] == ':' || cstarts(t, "calls") || cstarts(t, "calla") ||
            cstarts(t, "rets") || cstarts(t, "ret") || cstarts(t, "jmp") || t[0] == ';')
            return 0;
        if (!strcmp(t, setb)) { *val = !neg; return 1; }
        if (!strcmp(t, clrb)) { *val = neg; return 1; }
        if (strstr(t, a) && !bitop_byte(t, a)) return 0;
        snprintf(bmov, sizeof bmov, "bmov %s.%d,", a, v->bit);
        if (cstarts(t, bmov)) return 0;
        snprintf(bmov, sizeof bmov, "bmovn %s.%d,", a, v->bit);
        if (cstarts(t, bmov)) return 0;
    }
    return 0;
}
static int jumps_since(Gen *g, int at) {
    int k;
    if (at < 0) at = 0;
    for (k = at; k < g->nout; k++)
        if (lstrip(g->out[k])[0] == 'j') return 1;
    return 0;
}

static void dead_lab(Gen *g) {
    char *l = g_newlab(g);
    char *p = strstr(l, "_L");
    if (p) p[1] = 'D';
    g_out_raw(g, cc_strf("%s:", l));
}

static void tj(Gen *g, Node *e, const char *T, int clear) {
    int c = 0;
    if (g_is_not(e) && neg_mask(g, e->expr, T, 0)) return;
    if (g_is_not(e) && !g_plain_bit(g, e)) {
        fj(g, e->expr, T);
        return;
    }
    if (g_is_op(e, "||")) {
        tj(g, e->left, T, clear);
        if (clear) g_label(g, g_newlab(g));
        orr_tj(g, e->right, T, clear);
        return;
    }
    if (g_is_op(e, "&&")) {
        char *L = g_newlab(g);
        g->andb_depth++;
        fj(g, e->left, L);
        with_logr(g, tj_right, e->right, T);
        g->andb_depth--;
        g_label(g, L);
        return;
    }
    {
        int kb = 0;
        if (known_bit(g, e, &kb)) {
            if (F.KBFIRST && !jumps_since(g, g->inl_at)) {
                int r = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, #%d", r, kb ? 1 : 0);
                g_clobber(g, r);
                g_free(g, op_reg(r, 2));
                g_emitf(g, "jmpr cc_NE, %s", T);
                return;
            }
            if (kb) {
                g_emitf(g, "jmpr cc_UC, %s", T);
                dead_lab(g);
            }
            return;
        }
    }
    if (cval(e, &c)) {
        if (c) {
            g_emitf(g, "jmpr cc_UC, %s", T);
            dead_lab(g);
        }
        return;
    }
    g_leaf_jump(g, e, T, 1);
}

static void fj(Gen *g, Node *e, const char *fl) {
    int c = 0;
    if (g_is_not(e) && neg_mask(g, e->expr, fl, 1)) return;
    if (g_is_not(e) && !g_plain_bit(g, e)) {
        tj(g, e->expr, fl, 0);
        return;
    }
    if (g_is_op(e, "&&")) {
        g->andb_depth++;
        fj(g, e->left, fl);
        g->andr++;
        g->andw++;
        with_logr(g, fj, e->right, fl);
        g->andr--;
        g->andw--;
        g->andb_depth--;
        return;
    }
    if (g_is_op(e, "||")) {
        char *L = g_newlab(g);
        tj(g, e->left, L, 0);
        orr_fj(g, e->right, fl);
        g_label(g, L);
        return;
    }
    {
        int kb = 0;
        if (known_bit(g, e, &kb)) {
            if (!kb) {
                g_emitf(g, "jmpr cc_UC, %s", fl);
                dead_lab(g);
            }
            return;
        }
    }
    if (cval(e, &c)) {
        if (!c) {
            g_emitf(g, "jmpr cc_UC, %s", fl);
            dead_lab(g);
        }
        return;
    }
    g_leaf_jump(g, e, fl, 0);
}

void g_cond(Gen *g, Node *e, const char *lab, int jump_if, const char *fall) {
    (void)fall;
    if (jump_if) tj(g, e, lab, 0);
    else fj(g, e, lab);
}

void g_R(Gen *g, Node *e, const char *T, const char *fl, int top, int left) {
    int c = 0;
    BitLeaf b;
    if (g_is_op(e, "&&")) {
        char *L = g_newlab(g);
        int mark = g->nout;
        g->andb_depth++;
        g_R(g, e->left, L, fl, 0, 1);
        g_and_label(g, L, mark);
        g_R(g, e->right, T, fl, top, 0);
        g->andb_depth--;
        return;
    }
    if (g_is_op(e, "||")) {
        tj(g, e->left, T, 1);
        if (F.BITCSTMT && g->bc_stmt) g_soft_label(g, g_newlab(g));
        else g_label(g, g_newlab(g));
        g_R(g, e->right, T, fl, top, 0);
        return;
    }
    if (g_is_not(e) && (g_is_op(e->expr, "&&") || g_is_op(e->expr, "||"))) {
        g_R(g, e->expr, fl, T, 0, 0);
        return;
    }
    if (cval(e, &c)) {
        g_emitf(g, "jmpr cc_UC, %s", c ? T : fl);
        return;
    }
    {
        int kb = 0;
        if (known_bit(g, e, &kb)) {
            g_emitf(g, "jmpr cc_UC, %s", kb ? T : fl);
            return;
        }
    }
    b = g_bit_leaf(g, e);
    if (b.ok && b.is_mask && g->no_mask) b.ok = 0;
    if (b.ok) {
        char *addr = g_bit_addr(g, b);
        int edge = top || left;
        int pos = b.positive;
        if (F.BITCSTMT && g->bc_stmt) {
            g_emitf(g, "%s %s, %s", pos ? "jnb" : "jb", addr, fl);
            return;
        }
        if (pos == edge) g_emitf(g, "%s %s, %s", pos ? "jnb" : "jb", addr, fl);
        else {
            g_emitf(g, "%s %s, %s", pos ? "jb" : "jnb", addr, T);
            g_emitf(g, "jmpr cc_UC, %s", fl);
        }
        return;
    }
    if (F.INLCOND2 && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && map_has(&g_inlines, e->name_n->name)) {
        Node *ie = inline_expr(e);
        int z = 0;
        if (nk(ie, NK_BinaryOp) && ie->op && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
            cval(ie->right, &z) && z == 0) {
            (void)g_cond_leaf(g, ie);
            g_emitf(g, "%s PSW.6, PSW.3", strcmp(ie->op, "!=") == 0 ? "bmovn" : "bmov");
            g_emitf(g, "jnb PSW.6, %s", fl);
            return;
        }
    }
    {
        char *cc = g_cond_leaf(g, e);
        if (F.BITCSTMT && g->bc_stmt) {
            g_emitf(g, "jmpr %s, %s", cc_inv(cc), fl);
            return;
        }
        g_emitf(g, "jmpr %s, %s", cc, T);
        g_emitf(g, "jmpr cc_UC, %s", fl);
    }
}

static int sub0(Node *e) {
    int c = 0;
    return nk(e, NK_ArrayRef) && cval(e->subscript, &c) && c == 0;
}

static int is_cval(Node *e) {
    int c = 0;
    return e && cval(e, &c);
}

static int bmaskleaf(Gen *g, Node *e) {
    int c = 0;
    while (e && nk(e, NK_Cast)) e = e->expr;
    if (!g_is_op(e, "&") || !nk(e->left, NK_ID) || !cval(e->right, &c)) return 0;
    {
        Var *v = g_lookup(g, e->left->name);
        return v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 1 && !v->ty->sign &&
               !ty_is_bit(v->ty) && !v->has_page && !v->frame;
    }
}

static int maskleaf(Gen *g, Node *e) {
    int c = 0;
    while (e && nk(e, NK_Cast)) e = e->expr;
    if (!g_is_op(e, "&") || !nk(e->left, NK_ID) || !cval(e->right, &c)) return 0;
    {
        Var *v = g_lookup(g, e->left->name);
        return v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 2 && v->ty->is_vol &&
               !v->has_page && !v->frame;
    }
}

static void tnest_add(Gen *g, Node *n) {
    int i;
    for (i = 0; i < g->ntnest; i++)
        if (g->tnest[i] == n) return;
    if (g->ntnest >= 48) cc_raise("tnest overflow");
    g->tnest[g->ntnest++] = n;
}

static int cmp_rr(Gen *g, Op rhs) {
    int rr;
    if (strcmp(rhs.kind, "reg") == 0 && rhs.size == 1) rhs = g_widen(g, rhs, 2, -1);
    if (strcmp(rhs.kind, "reg") != 0 || reg_has(g, rhs.val)) rr = g_to_some_reg(g, rhs, 2, 0);
    else rr = rhs.val;
    busy_add(g, rr);
    return rr;
}

static Op cmp_own(Gen *g, Op l, int widen_byte) {
    if (strcmp(l.kind, "reg") != 0 || reg_has(g, l.val)) {
        int r = g_alloc(g, 2, 0, 1);
        int sg = l.sign;
        g_to_reg(g, l, r, 2, 0);
        l = op_reg(r, 2);
        l.sign = sg;
        return l;
    }
    if (widen_byte && l.size == 1) return g_widen(g, l, 2, -1);
    return l;
}

static int reg_byte(Var *v) {
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 1;
}

static int huge_reg(Var *v) {
    return v && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && v->ty->is_huge;
}

static Node *strip_cast(Node *e) {
    while (nk(e, NK_Cast)) e = e->expr;
    return e;
}
/* *p or *(T *)p, p a huge pointer register variable */
static int huge_deref(Gen *g, Node *e) {
    Node *x;
    if (!is_unop(e, "*") || !e->expr) return 0;
    x = strip_cast(e->expr);
    return nk(x, NK_ID) && huge_reg(g_lookup(g, x->name));
}
/* *(T *)a, a an array in the frame */
static int frame_deref(Gen *g, Node *e) {
    Var *v;
    if (!is_unop(e, "*") || !e->expr || !nk(e->expr, NK_Cast) || !nk(e->expr->expr, NK_ID)) return 0;
    v = g_lookup(g, e->expr->expr->name);
    return v && v->frame && v->ty && strcmp(v->ty->kind, "array") == 0;
}

/* A returned string is the condition code; the compare is already emitted.
   *have_l is set when *l_out is the left operand and the caller continues. */
/* CMPCALLRV: the left side of a compare is a call whose one argument is a word register variable */
static int cmpcallrv_left(Gen *g, Node *e) {
    Node *x;
    Var *v;
    while (nk(e, NK_Cast)) e = e->expr;
    if (!nk(e, NK_FuncCall) || !e->args || !e->args->exprs || e->args->exprs->next) return 0;
    x = e->args->exprs;
    while (nk(x, NK_Cast)) x = x->expr;
    v = nk(x, NK_ID) ? g_lookup(g, x->name) : NULL;
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2;
}

/* BCALLRF: a byte frame local (R3.6) on the left is read into a scratch register too */
static int frame_byte_id(Gen *g, Node *e) {
    Var *v;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && v->frame && v->ty && v->ty->size == 1;
}

static char *cmp_order(Gen *g, Node *e, int size, int rc_set, Type *lt, Type *rt, int signed_,
                       int *have_l, Op *l_out) {
    int l0 = is_unop(e->left, "*") || sub0(e->left);
    if (F.SUBCMPIND && size == 1 && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) &&
        is_unop(e->right, "*") && nk(e->right->expr, NK_ID)) {
        Node *lhs = strip_cast(e->left);
        if (nk(lhs, NK_BinaryOp) && !strcmp(lhs->op, "-") && nk(lhs->left, NK_ID) &&
            is_unop(lhs->right, "*") && nk(lhs->right->expr, NK_ID) &&
            !strcmp(lhs->right->expr->name, e->right->expr->name)) {
            Var *av = g_lookup(g, lhs->left->name);
            Var *pv = g_lookup(g, e->right->expr->name);
            if (av && pv && strcmp(av->where, "mem") == 0 && !av->has_page && !av->frame && av->ty && av->ty->size == 1 &&
                strcmp(pv->where, "mem") == 0 && !pv->has_page && !pv->frame && pv->ty && ty_is_ptr(pv->ty) && pv->ty->size == 2) {
                g_emitf(g, "mov r2, [0x%04X]", pv->addr & 0xFFFF);
                g_clobber(g, 2);
                g_emitf(g, "movb rl4, [0x%04X]", av->addr & 0xFFFF);
                g_clobber(g, 4);
                g_emitf(g, "subb rl4, [r2]");
                g_emitf(g, "cmpb rl4, [r2]");
                g->has_flags = 0;
                return !strcmp(e->op, "==") ? "cc_EQ" : "cc_NE";
            }
        }
    }
    int dummy = 0, rcall, rsr = 0, computed = 0;
    int asg = 0, asgc = 0, blr = 0, huge = 0, tern = 0, byter = 0, mask = 0;
    Var *asgv = NULL, *blv = NULL, *bv = NULL;
    *have_l = 0;
    rcall = size == 2 && !rc_set && finder_any(e->right, NK_FuncCall) && !finder_any(e->left, NK_FuncCall);
    if (F.RSTRUCT && size == 2 && l0 && nk(e->right, NK_ArrayRef)) {
        int sc = 0;
        if (cval(e->right->subscript, &sc) && sc != 0 && nk(e->right->name_n, NK_Cast)) rsr = 1;
    }
    if (!rc_set && nk(e->right, NK_BinaryOp) && !cval(e->right, &dummy) && !nk(e->left, NK_BinaryOp) &&
        size == 2 && l0)
        computed = 1;
    if (!computed && F.FRCMPRF && size == 2 && !rc_set && nk(e->left, NK_ID) && nk(e->right, NK_BinaryOp) &&
        !cval(e->right, &dummy) && !finder_any(e->right, NK_FuncCall)) {
        Var *lv = g_lookup(g, e->left->name);
        if (lv && lv->frame && lv->ty && lv->ty->size == 2) computed = 1;
    }
    if (!computed && F.EXTENDED_COMPUTED_COMPARISONS && size == 2 && !rc_set &&
        nk(e->left, NK_BinaryOp) && e->left->op && !strcmp(e->left->op, "+") &&
        nk(e->left->left, NK_ArrayRef) && cval(e->left->right, &dummy) &&
        nk(e->right, NK_ArrayRef))
        computed = 1;
    if (!computed && F.EXTENDED_COMPUTED_COMPARISONS && size == 2 && !rc_set &&
        nk(e->left, NK_BinaryOp) && nk(e->right, NK_BinaryOp) &&
        !finder_any(e->left, NK_FuncCall) && !finder_any(e->right, NK_FuncCall) &&
        !finder_any(e->left, NK_ArrayRef) && finder_any(e->right, NK_ArrayRef))
        computed = 1;
    if (F.WRBCMP && !strcmp(e->op, ">") && size == 1 && !rc_set && nk(e->left, NK_Cast) && nk(e->left->expr, NK_ID) && nk(e->right, NK_ID)) {
        Var *lv = g_lookup(g, e->left->expr->name);
        Var *rv = g_lookup(g, e->right->name);
        if (lv && !strcmp(lv->where, "reg") && lv->ty && lv->ty->size == 2 && lv->reg >= 8 &&
            rv && rv->frame && rv->ty && rv->ty->size == 1) {
            Op r = g_expr(g, e->right, 1, -1, 1);
            int rr = g_to_some_reg(g, r, 1, 0);
            Op l;
            int lr;
            busy_add(g, rr);
            l = g_expr(g, e->left, 1, -1, 1);
            lr = g_to_some_reg(g, l, 1, 0);
            g_emitf(g, "cmpb %s, %s", cc_rname(lr, 1), cc_rname(rr, 1));
            g_free(g, op_reg(lr, 1));
            g_free(g, op_reg(rr, 1));
            return cc_strdup(cc_ccmap(e->op, signed_));
        }
    }
    /* MBRFIRST: so is a byte memory variable compared, as a word, with a computed right side (no call): the right
     * side first, then the byte is extended, and the compare is signed (both promote to int); 069 5E578, 2E572,
     * 5297C, 2C7E0. Not when the byte is still in a register from an earlier read (f_433D8 0x43542) */
    if (!computed && F.EXTENDED_COMPUTED_COMPARISONS && size == 2 && !rc_set &&
        is_unop(e->left, "-") && nk(e->left->expr, NK_ID) && is_binop(e->right, "*"))
        computed = 1;
    if (!computed && F.MBRFIRST && size == 2 && !rc_set &&
        (nk(e->left, NK_ID) || (nk(e->left, NK_Cast) && nk(e->left->expr, NK_ID))) &&
        (nk(e->right, NK_BinaryOp) || (nk(e->right, NK_UnaryOp) && e->right->op && !strcmp(e->right->op, "-"))) &&
        !cval(e->right, &dummy) && !finder_any(e->right, NK_FuncCall)) {
        Node *lid = nk(e->left, NK_Cast) ? e->left->expr : e->left;
        Var *mv = g_lookup(g, lid->name);
        if (mv && strcmp(mv->where, "mem") == 0 && mv->ty && mv->ty->size == 1 && !ty_is_bit(mv->ty) && !mv->frame &&
            ((nk(e->left, NK_Cast) && nk(e->right, NK_UnaryOp) && e->right->op && !strcmp(e->right->op, "-")) || g_find_cached(g, "var", 0, 0, lid->name, 1, NULL) < 0))
            computed = 1;
    }
    if (size == 1 && !rc_set && F.BYTE8SR && byte8_var(g, e->left) &&
        !nk(e->right, NK_ID) && !nk(e->right, NK_Constant) &&
        !finder_any(e->right, NK_FuncCall)) {
        /* BYTE8SR (one-family rule, f_5BD0C): comparing a byte register variable in R8..R11
         * against a struct-pointer byte member evaluates the member first into rl4, then copies
         * the R8..R11 byte into r5 (movb rl4, [r9+#0xAD]; mov r5, r8; cmpb rl5, rl4). */
        Op rhs = g_expr(g, e->right, 1, -1, 1);
        int rr = g_to_some_reg(g, rhs, 1, 0);
        Op l;
        busy_add(g, rr);
        l = g_expr(g, e->left, 1, -1, 1);
        g_emitf(g, "cmpb %s, %s", cc_rname(l.val, 1), cc_rname(rr, 1));
        g_free(g, l);
        g_free(g, op_reg(rr, 1));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (size == 1 && !rc_set && finder_any(e->right, NK_FuncCall) && !finder_any(e->left, NK_FuncCall) &&
        ((F.WNARROW67 && wnarrow67_var(g, e->left)) || (F.BYTE8CALL && byte8_var(g, e->left)) ||
         (F.BCALLRF && ((!nk(e->left, NK_ID) && !nk(e->left, NK_Constant)) || frame_byte_id(g, e->left))))) {
        /* BCALLRF (wrong-code fix): a computed or indirect byte left operand was loaded into a scratch register before
         * the call on the right and lost to it (cmpb rl4, rl4); the call is made first, as stock does
         * (f_3BF6A 0x3C2A0: calls; movb rl5, [r9+#0x00BE]; cmpb rl5, rl4) */
        /* the same for a byte register variable in R8/R9 (R3.7b): its byte is read through a scratch copy, which
         * the call would clobber */
        /* WNARROW67: the byte copy of a word R6/R7 variable is a scratch register, so a call on the right
         * is made first (`calls f; mov r5, r6; cmpb rl5, rl4`) */
        Op rhs = g_expr(g, e->right, 1, -1, 1);
        int rr = g_to_some_reg(g, rhs, 1, 0);
        Op l;
        busy_add(g, rr);
        l = g_expr(g, e->left, 1, -1, 1);
        {
            int lr = (strcmp(l.kind, "reg") == 0 && l.val < 8) ? l.val : g_to_some_reg(g, l, 1, 0);
            g_emitf(g, "cmpb %s, %s", cc_rname(lr, 1), cc_rname(rr, 1));
            g_free(g, op_reg(lr, 1));
        }
        g_free(g, op_reg(rr, 1));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (rcall || rsr || computed) {
        Op rhs = g_expr(g, e->right, 2, -1, 0);
        if (F.WIDEN_COMPARISON_BYTE_REGISTERS && strcmp(rhs.kind, "reg") == 0 && rhs.size == 1)
            rhs = g_widen(g, rhs, 2, -1);
        int rr = g_to_some_reg(g, rhs, 2, 0);
        Op l;
        int sg;
        busy_add(g, rr);
        l = g_expr(g, e->left, 2, -1, 0);
        if (strcmp(l.kind, "reg") == 0 && l.size == 1) l = g_widen(g, l, 2, -1);
        else if (strcmp(l.kind, "reg") != 0) {
            int r = g_alloc(g, 2, 0, 1);
            g_to_reg(g, l, r, 2, 0);
            l = op_reg(r, 2);
        }
        g_emitf(g, "cmp %s, %s", cc_rname(l.val, 2), cc_rname(rr, 2));
        g_free(g, l);
        g_free(g, op_reg(rr, 2));
        sg = (lt->sign || lt->size < 2) && (rt->sign || rt->size < 2);
        return cc_strdup(cc_ccmap(e->op, sg));
    }
    if (F.CALLSAVER && F.CALLSAVE && !rc_set && nk(e->left, NK_FuncCall) && nk(e->right, NK_FuncCall) &&
        !finder_any(e->left->args, NK_FuncCall) && finder_any(e->right->args, NK_FuncCall) &&
        ((!g->frame.n && !g->homed.n) || F.CALLSAVEH)) {
        Op rhs = g_expr(g, e->right, size, -1, size == 1);
        int rr = strcmp(rhs.kind, "reg") == 0 ? rhs.val : g_to_some_reg(g, rhs, size, 0);
        Op l;
        int lr, t;
        g_emitf(g, "mov [-r0], r%d", rr);
        sp_shift(g, 2);
        g_free(g, op_reg(rr, size));
        l = g_expr(g, e->left, size, -1, size == 1);
        lr = strcmp(l.kind, "reg") == 0 ? l.val : g_to_some_reg(g, l, size, 0);
        busy_add(g, lr);
        t = g_alloc(g, 2, 1u << lr, 1);
        g_emitf(g, "mov r%d, [r0+]", t);
        sp_shift(g, -2);
        g_clobber(g, t);
        g_emitf(g, "%s %s, %s", size == 1 ? "cmpb" : "cmp", cc_rname(lr, size), cc_rname(t, size));
        g_free(g, op_reg(t, 2));
        g_free(g, op_reg(lr, size));
        return cc_strdup(cc_ccmap(e->op, size == 2 ? signed_ : 0));
    }
    if (F.CALLSAVE && !rc_set && finder_any(e->right, NK_FuncCall) && finder_any(e->left, NK_FuncCall) &&
        ((!g->frame.n && !g->homed.n) || F.CALLSAVEH)) {
        Op l = g_expr(g, e->left, size, -1, size == 1);
        int lr = strcmp(l.kind, "reg") == 0 ? l.val : g_to_some_reg(g, l, size, 0);
        Op rhs;
        int rr, t;
        g_emitf(g, "mov [-r0], r%d", lr);
        sp_shift(g, 2);
        g_free(g, op_reg(lr, size));
        rhs = g_expr(g, e->right, size, -1, size == 1);
        rr = strcmp(rhs.kind, "reg") == 0 ? rhs.val : g_to_some_reg(g, rhs, size, 0);
        busy_add(g, rr);
        t = g_alloc(g, 2, 1u << rr, 1);
        g_emitf(g, "mov r%d, [r0+]", t);
        sp_shift(g, -2);
        g_clobber(g, t);
        g_emitf(g, "%s %s, %s", size == 1 ? "cmpb" : "cmp", cc_rname(t, size), cc_rname(rr, size));
        g_free(g, op_reg(t, 2));
        g_free(g, op_reg(rr, size));
        return cc_strdup(cc_ccmap(e->op, size == 2 ? signed_ : 0));
    }
    if (nk(e->left, NK_Assignment) && e->left->op && strcmp(e->left->op, "=") == 0 &&
        nk(e->left->lvalue, NK_ID)) {
        asgv = g_lookup(g, e->left->lvalue->name);
        if (asgv && strcmp(asgv->where, "reg") == 0) asg = 1;
    }
    if (!asg && F.ASGCOND && nk(e->left, NK_Assignment) && e->left->op &&
        (!strcmp(e->left->op, "+=") || !strcmp(e->left->op, "-=")) && nk(e->left->lvalue, NK_ID)) {
        asgv = g_lookup(g, e->left->lvalue->name);
        if (asgv && strcmp(asgv->where, "reg") == 0) asgc = 1;
    }
    if (!asg && !asgc && F.BLRFIRST && size == 2 && !rc_set && nk(e->left, NK_ID) &&
        nk(e->right, NK_BinaryOp) && !cval(e->right, &dummy) && !finder_any(e->right, NK_FuncCall)) {
        blv = g_lookup(g, e->left->name);
        if (reg_byte(blv)) blr = 1;
    }
    if (!asg && !asgc && !blr && F.HUGERFIRST && size == 2 && !rc_set && is_unop(e->left, "*") &&
        nk(e->left->expr, NK_ID) && nk(e->right, NK_ArrayRef) && nk(e->right->name_n, NK_ID)) {
        Var *lv = g_lookup(g, e->left->expr->name);
        Var *rv = g_lookup(g, e->right->name_n->name);
        int sc = 0;
        if (huge_reg(lv) && huge_reg(rv) && cval(e->right->subscript, &sc) && sc != 0) huge = 1;
    }
    /* HUGERFDD: so is a word compare of a read through a huge pointer register variable (*p or *(T *)p) with
     * another such read or with a read of a frame array (*(T *)a) */
    if (!asg && !asgc && !blr && !huge && F.HUGERFDD && size == 2 && !rc_set && huge_deref(g, e->left) &&
        (huge_deref(g, e->right) || frame_deref(g, e->right)))
        huge = 1;
    if (!asg && !asgc && !blr && !huge && F.HUGERFDDB && size == 1 && !rc_set && huge_deref(g, e->left) &&
        huge_deref(g, e->right) && is_unop(e->left, "*") && is_unop(e->right, "*") &&
        nk(e->left->expr, NK_ID) && nk(e->right->expr, NK_ID) &&
        !strcmp(e->left->expr->name, e->right->expr->name))
        huge = 2;
    if (!asg && !asgc && !blr && !huge && F.HUGEKRF && size == 2 && !rc_set &&
        (is_unop(e->left, "++") || is_unop(e->left, "--")) &&
        (nk(e->right, NK_ArrayRef) || is_unop(e->right, "*"))) {
        Node *ra = nk(e->right, NK_ArrayRef) ? e->right->name_n : e->right->expr;
        Type *pt = g_etype(g, ra);
        if (pt && ty_is_ptr(pt) && pt->is_huge) huge = 1;
    }
    /* HUGEKRF: and a word compare of a non-register variable with a read through a constant huge pointer (*(huge T *)K) */
    if (!asg && !asgc && !blr && !huge && F.HUGEKRF && size == 2 && !rc_set && nk(e->left, NK_ID) &&
        is_unop(e->right, "*") && nk(e->right->expr, NK_Cast) && cval(e->right->expr->expr, &dummy)) {
        Var *lv = g_lookup(g, e->left->name);
        Type *pt = g_etype(g, e->right->expr);
        if (lv && strcmp(lv->where, "reg") != 0 && pt && ty_is_ptr(pt) && pt->is_huge) huge = 3;
    }
    /* DEREFRF: a byte compare of *p with q[k] (k a non-zero constant or a variable; p, q register pointers)
     * reads q[k] first */
    if (!asg && !asgc && !blr && !huge && F.DEREFRF && size == 1 && !rc_set &&
        (is_unop(e->left, "*") || (nk(e->left, NK_ArrayRef) && cval(e->left->subscript, &dummy) && dummy == 0)) &&
        nk(e->left->expr ? e->left->expr : e->left->name_n, NK_ID) && nk(e->right, NK_ArrayRef) &&
        nk(e->right->name_n, NK_ID)) {
        Var *lv = g_lookup(g, (e->left->expr ? e->left->expr : e->left->name_n)->name);
        Var *rv = g_lookup(g, e->right->name_n->name);
        int sc = 0;
        if (lv && rv && strcmp(lv->where, "reg") == 0 && strcmp(rv->where, "reg") == 0 && ty_is_ptr(lv->ty) &&
            ty_is_ptr(rv->ty) && (!cval(e->right->subscript, &sc) || sc != 0))
            huge = 2;
    }
    /* CPLRF: a byte compare of a plain load (an indexed or dereferenced byte) with a complemented or negated
     * table read reads and complements the right side first */
    if (!asg && !asgc && !blr && !huge && F.CPLRF && size == 1 && !rc_set &&
        (is_unop(e->left, "*") || nk(e->left, NK_ArrayRef)) && !finder_any(e->left, NK_FuncCall) &&
        !finder_any(e->right, NK_FuncCall)) {
        Node *r = e->right;
        if (nk(r, NK_Cast)) r = r->expr;
        if ((is_unop(r, "~") || is_unop(r, "-")) && finder_any(r->expr, NK_ArrayRef)) huge = 2;
    }
    if (!asg && !asgc && !blr && !huge && F.TERNRF && size == 2 && !rc_set && nk(e->right, NK_TernaryOp) &&
        !nk(e->left, NK_TernaryOp) && !finder_any(e->right, NK_FuncCall))
        tern = 1;
    if (!asg && !asgc && !blr && !huge && !tern && F.BYTERFIRST && size == 2 && !rc_set &&
        nk(e->left, NK_BinaryOp) && !cval(e->left, &dummy) && nk(e->right, NK_ID) &&
        !finder_any(e->left, NK_FuncCall)) {
        bv = g_lookup(g, e->right->name);
        if (bv && strcmp(bv->where, "mem") == 0 && bv->ty && bv->ty->size == 1 && !ty_is_bit(bv->ty) &&
            !bv->has_page && !bv->frame)
            byter = 1;
    }
    if (!asg && !asgc && !blr && !huge && !tern && !byter && F.MASKRF && size == 2 && !rc_set &&
        maskleaf(g, e->left) && finder_any(e->right, NK_ArrayRef) && !finder_any(e->right, NK_FuncCall) &&
        !is_cval(e->right))
        mask = 1;
    if (!asg && !asgc && !blr && !huge && !tern && !byter && !mask && F.BMASKRF && size == 2 && !rc_set &&
        bmaskleaf(g, e->left) && bmaskleaf(g, e->right))
        mask = 1;
    if (!asg && !asgc && F.CMPASGM && size == 2 && rc_set && nk(e->left, NK_Assignment) && e->left->op &&
        !strcmp(e->left->op, "=") && nk(e->left->lvalue, NK_ID) && nk(e->left->rvalue, NK_ID)) {
        /* CMPASGM: '(m = v) op K', m a word in memory and v a word register variable: m is stored from v, then v is
         * copied into a scratch register for the compare (069 f_5640E 0x57132: mov [0xE268], r8; mov r4, r8;
         * cmp r4, #0x0064) */
        Var *mv = g_lookup(g, e->left->lvalue->name);
        Var *rv = g_lookup(g, e->left->rvalue->name);
        if (mv && rv && strcmp(mv->where, "mem") == 0 && !mv->frame && !mv->has_page && mv->ty && mv->ty->size == 2 &&
            strcmp(rv->where, "reg") == 0 && rv->ty && rv->ty->size == 2 && rv->reg >= 6) {
            int t;
            Op l;
            (void)g_assignment(g, e->left);
            t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, rv->reg);
            g_clobber(g, t);
            l = op_reg(t, 2);
            l.sign = lt->sign;
            busy_add(g, t);
            *have_l = 1;
            *l_out = l;
            return NULL;
        }
    }
    if (asg && F.ASGCOPY && size == 1 && !rc_set && nk(e->left->rvalue, NK_FuncCall)) {
        asgc = 1;
        asg = 0;
    }
    if (asg) {
        int vr, src;
        Op l;
        g->has_last_assign_src = 0;
        g->asgval = 1;
        (void)g_assignment(g, e->left);
        g->asgval = 0;
        vr = asgv->reg;
        src = g->has_last_assign_src ? g->last_assign_src : vr;
        if (F.ASGMOVFL && size == 2 && g->nout) {
            /* ASGMOVFL: the word move into the register variable sets the flags of the value it tests */
            char mv[32];
            snprintf(mv, sizeof mv, "mov r%d, r%d", vr, src);
            if (src != vr && !strcmp(lstrip(g->out[g->nout - 1]), mv)) {
                g->has_flags = 1;
                g->flags_reg = src;
            }
        }
        l = op_reg(src, size);
        l.sign = lt->sign;
        busy_add(g, src);
        *have_l = 1;
        *l_out = l;
        return NULL;
    }
    if (asgc) {
        int vr, t;
        Op l;
        (void)g_assignment(g, e->left);
        vr = asgv->reg;
        t = g_alloc(g, size, 0, 1);
        g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", cc_rname(t, size), cc_rname(vr, size));
        g_clobber(g, t);
        l = op_reg(t, size);
        l.sign = lt->sign;
        *have_l = 1;
        *l_out = l;
        return NULL;
    }
    if (blr) {
        Op rhs = g_expr(g, e->right, 2, -1, 0);
        int rr = cmp_rr(g, rhs);
        int t0 = g_alloc(g, 2, 0, 1);
        if (blv->reg >= 8) {
            g_emitf(g, "mov r%d, r%d", t0, blv->reg);
            g_emitf(g, "%s r%d, %s", blv->ty->sign ? "movbs" : "movbz", t0, cc_rname(t0, 1));
        } else {
            g_emitf(g, "%s r%d, %s", blv->ty->sign ? "movbs" : "movbz", t0, cc_rname(blv->reg, 1));
        }
        g_clobber(g, t0);
        g_emitf(g, "cmp r%d, r%d", t0, rr);
        g_free(g, op_reg(t0, 2));
        g_free(g, op_reg(rr, 2));
        return cc_strdup(cc_ccmap(e->op, rt->sign));
    }
    if (huge == 2) {
        Op rhs = g_expr(g, e->right, 1, -1, 1);
        int rr;
        Op l;
        if (strcmp(rhs.kind, "reg") != 0 || reg_has(g, rhs.val) || !byte_ok(rhs.val)) rr = g_to_some_reg(g, rhs, 1, 0);
        else rr = rhs.val;
        busy_add(g, rr);
        l = g_expr(g, e->left, 1, -1, 1);
        if (strcmp(l.kind, "reg") != 0 || reg_has(g, l.val)) {
            int t = g_to_some_reg(g, l, 1, 0);
            l = op_reg(t, 1);
        }
        g_emitf(g, "cmpb %s, %s", cc_rname(l.val, 1), cc_rname(rr, 1));
        g_free(g, l);
        g_free(g, op_reg(rr, 1));
        return cc_strdup(cc_ccmap(e->op, 0));
    }
    if (huge == 3) {
        /* HUGEKRF: the constant address goes into a register pair, its segment word as a 16-bit immediate (as
         * HADRK); the word read through it comes first, and the pair stays in use until the compare */
        long long k = 0;
        LVal pa;
        int rr;
        Op l;
        if (!g_lcval(e->right->expr->expr, &k)) cc_raise("HUGEKRF: constant address");
        pa = g_lalloc(g, -1);
        if ((k & 0xFFFF) <= 15) g_emitf(g, "mov r%d, #%u", pa.lo, (unsigned)(k & 0xFFFF));
        else g_emitf(g, "mov r%d, #0x%04X", pa.lo, (unsigned)(k & 0xFFFF));
        g_emitf(g, "mov r%d, #0x%04X", pa.hi, (unsigned)((k >> 16) & 0xFFFF));
        g_clobber(g, pa.lo);
        g_clobber(g, pa.hi);
        rr = g_alloc(g, 2, 0, 1);
        g_emitf(g, "exts r%d, #1", pa.hi);
        g_emitf(g, "mov r%d, [r%d]", rr, pa.lo);
        g_clobber(g, rr);
        busy_add(g, rr);
        l = cmp_own(g, g_expr(g, e->left, 2, -1, 0), 0);
        g_emitf(g, "cmp r%d, r%d", l.val, rr);
        g_free(g, l);
        g_free(g, op_reg(rr, 2));
        g_lfree(g, pa);
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (huge) {
        Op rhs = g_expr(g, e->right, 2, -1, 0);
        int rr;
        Op l;
        if (strcmp(rhs.kind, "reg") != 0 || reg_has(g, rhs.val)) rr = g_to_some_reg(g, rhs, 2, 0);
        else rr = rhs.val;
        busy_add(g, rr);
        l = g_expr(g, e->left, 2, -1, 0);
        if (l.size == 1) l = g_widen(g, l, 2, -1);
        l = cmp_own(g, l, 0);
        g_emitf(g, "cmp r%d, r%d", l.val, rr);
        g_free(g, l);
        g_free(g, op_reg(rr, 2));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (tern) {
        Op rhs;
        int rr;
        Op l;
        if (F.TERNCV) tnest_add(g, e->right);
        rhs = g_expr(g, e->right, 2, -1, 0);
        rr = cmp_rr(g, rhs);
        l = cmp_own(g, g_expr(g, e->left, 2, -1, 0), 1);
        g_emitf(g, "cmp r%d, r%d", l.val, rr);
        g_free(g, l);
        g_free(g, op_reg(rr, 2));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (byter) {
        int t0 = g_alloc(g, 2, 0, 1);
        Op l;
        g_emitf(g, "%s r%d, [0x%04X]", bv->ty->sign ? "movbs" : "movbz", t0, bv->addr & 0xFFFF);
        g_clobber(g, t0);
        l = cmp_own(g, g_expr(g, e->left, 2, -1, 0), 1);
        g_emitf(g, "cmp %s, %s", cc_rname(l.val, 2), cc_rname(t0, 2));
        g_free(g, l);
        g_free(g, op_reg(t0, 2));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    if (mask) {
        Op rhs = g_expr(g, e->right, 2, -1, 0);
        int rr = cmp_rr(g, rhs);
        Op l = cmp_own(g, g_expr(g, e->left, 2, -1, 0), 0);
        g_emitf(g, "cmp r%d, r%d", l.val, rr);
        g_free(g, l);
        g_free(g, op_reg(rr, 2));
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    return NULL;
}

/* PDCMP: the right side of a compare is `*x`, x a near pointer read from memory (a table entry or a structure
 * member), not a register variable: the pointer is loaded into R2 or R3 and the compare reads through it,
 * `cmp(b) left, [rN]` */
int pdcmp_ok(Gen *g, Node *r, int size) {
    Node *x;
    Type *pt, *et;
    if (!is_unop(r, "*") || !r->expr) return 0;
    x = r->expr;
    if (finder_any(x, NK_FuncCall)) return 0;
    if (!(nk(x, NK_ArrayRef) || nk(x, NK_StructRef))) return 0;
    pt = g_etype(g, x);
    et = g_etype(g, r);
    if (!pt || !ty_is_ptr(pt) || pt->is_far || pt->is_huge) return 0;
    if (!et || ty_is_bit(et)) return 0;
    if (et->size != size && !(F.PROMOTE_MIXED_BYTE_POINTER_COMPARE && size == 2 && et->size == 1)) return 0;
    return 1;
}

static Op pre_rhs;
static int have_pre;
/* PDCMPL: a plain variable (global or frame, not a register variable), possibly cast */
static Node *strip_casts(Node *n) {
    while (nk(n, NK_Cast) && n->expr) n = n->expr;
    return n;
}
static int aref_nonzero_off(Gen *g, Node *x) {
    int c = 0, i;
    Node *b;
    x = strip_casts(x);
    if (nk(x, NK_StructRef) && x->field && x->field->name) {
        Type *bt = g_etype(g, x->name_n);
        Type *st = (bt && ty_is_ptr(bt)) ? bt->base : bt;
        if (st && strcmp(st->kind, "struct") == 0)
            for (i = 0; i < st->nfields; i++)
                if (st->fields[i].name && strcmp(st->fields[i].name, x->field->name) == 0)
                    return st->fields[i].off != 0;
    }
    if (!nk(x, NK_ArrayRef)) return 0;
    if (cval(x->subscript, &c) && c != 0) return 1;
    b = strip_casts(x->name_n);
    if (g_is_op(b, "+") && cval(b->right, &c) && c != 0) return 1;
    return 0;
}
/* PDCMPL: a plain operand that needs no scratch register: a frame variable, or a member read through a register pointer variable (p->m, desugared to ((T *)p)[k] or
 * ((T *)((uint8 *)p + d))[0]) */
static int pdcmpl_left(Gen *g, Node *l) {
    Var *v;
    l = strip_casts(l);
    if (F.PDCMPPRE && is_unop(l, "++") && l->expr && nk(l->expr, NK_ID) && l->expr->name) {
        v = g_lookup(g, l->expr->name);
        if (v && strcmp(v->where, "mem") == 0 && !v->frame && !v->has_page && v->ty && v->ty->size == 2 && !ty_is_bit(v->ty))
            return 1;
    }
    if (nk(l, NK_ArrayRef) && nk(l->subscript, NK_Constant) && !finder_any(l, NK_FuncCall)) {
        Node *b = strip_casts(l->name_n);
        if (g_is_op(b, "+") && nk(b->right, NK_Constant)) b = strip_casts(b->left);
        if (!nk(b, NK_ID) || !b->name) return 0;
        v = g_lookup(g, b->name);
        return v && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && !v->ty->is_far && !v->ty->is_huge;
    }
    if (!nk(l, NK_ID) || !l->name) return 0;
    v = g_lookup(g, l->name);
    if (!v || !v->ty || ty_is_bit(v->ty) || ty_is_ptr(v->ty)) return 0;
    if (strcmp(v->where, "reg") == 0 || v->has_page || !v->frame) return 0;
    if (strcmp(v->ty->kind, "array") == 0 || strcmp(v->ty->kind, "struct") == 0) return 0;
    return 1;
}

Op pdcmp_rhs(Gen *g, Node *x, int lreg, int size) {
    int rt = 0;
    Op p = g_expr(g, x, 2, -1, 0);
    int pr, f = -1, k;
    Op o;
    if (strcmp(p.kind, "reg") != 0) {
        pr = g_to_some_reg(g, p, 2, 0);
        p = op_reg(pr, 2);
    }
    pr = p.val;
    if (pr < 4 && pr >= 1 && pr != lreg) {
        o = op_ind(pr, 0, size);
        return o;
    }
    for (k = 2; k <= 3; k++) {
        char pat[8];
        const char *last = g->nout ? g->out[g->nout - 1] : "";
        snprintf(pat, sizeof pat, "r%d", k);
        if (k == lreg || busy_has(g, k) || reg_has(g, k)) continue;
        if (strstr(last, pat)) continue;
        f = k;
        break;
    }
    if (f < 0) return p;
    {
        char want[16];
        const char *last = g->nout ? g->out[g->nout - 1] : "";
        snprintf(want, sizeof want, "    mov r%d, ", pr);
        if (strncmp(last, want, strlen(want)) == 0 && !strstr(last + strlen(want), cc_strf("r%d", pr))) {
            g->out[g->nout - 1] = cc_strf("    mov r%d, %s", f, last + strlen(want));
            rt = 1;
        } else
            g_emitf(g, "mov r%d, r%d", f, pr);
    }
    if (rt) g_clobber_retarget(g, pr);
    else g_clobber(g, pr);
    g_free(g, p);
    g_clobber(g, f);
    busy_add(g, f);
    o = op_ind(f, 0, size);
    return o;
}

static int cmp_rst(Gen *g, int lreg, Var *rv) {
    int prev = -1;
    if (!F.CMPRST || !rv || !rv->ty || rv->ty->size != 2) return 0;
    if (rv->addr < 0x8000 || rv->addr >= 0xC000) return 0;
    if (!g_st_straight(g, rv->addr)) return 0;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        if (r == lreg) continue;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0 && !c->key_int && strcmp(c->name, rv->name) == 0 &&
            c->size == 2 && cache_how_is(c, "st"))
            return 1;
    }
    return 0;
}

static int unsigned_lit(Node *e, int rc) {
    const char *s;
    if (!nk(e, NK_Constant) || !e->value) return rc > 0x7FFF;
    s = e->value;
    while (*s) s++;
    while (s > e->value && (s[-1] == 'l' || s[-1] == 'L')) s--;
    if (s > e->value && (s[-1] == 'u' || s[-1] == 'U')) return 1;
    return rc > 0x7FFF;
}

/* ANDBREG (near functions): a register variable masked with a constant is tested in a temporary
 * that is loaded with the constant first */
static int andbreg(Gen *g, Node *e) {
    int k = 0;
    Var *v;
    int sz;
    if (!F.ANDBREG || g->fn_far || !g_is_op(e, "&") || !cval(e->right, &k) || !nk(e->left, NK_ID))
        return 0;
    v = g_lookup(g, e->left->name);
    if (!v || strcmp(v->where, "reg") != 0 || !v->ty || ty_is_ptr(v->ty)) return 0;
    sz = v->ty->size;
    if (sz == 1 && (k < 0 || k > 0xFF || !byte_ok(v->reg))) return 0;
    if (sz != 1 && sz != 2) return 0;
    {
        int t = g_alloc(g, sz, 0, 1);
        if (sz == 1) {
            g_emitf(g, "movb %s, #%d", cc_rname(t, 1), k);
            g_emitf(g, "andb %s, %s", cc_rname(t, 1), cc_rname(v->reg, 1));
        } else {
            g_emitf(g, "mov r%d, #0x%04X", t, k & 0xFFFF);
            g_emitf(g, "and r%d, r%d", t, v->reg);
        }
        g_clobber(g, t);
        g_free(g, op_reg(t, sz));
    }
    return 1;
}

/* LTRCMP: x is (word)a or (word)(a >> 16) with a a long register variable; *reg is the half's register */
static int ltr_half(Gen *g, Node *x, int *reg) {
    Var *v;
    int sh = 0;
    if (!nk(x, NK_Cast) || g_etype(g, x)->size != 2) return 0;
    x = x->expr;
    while (nk(x, NK_Cast) && g_is_long(g, x->expr)) x = x->expr;
    if (nk(x, NK_ID)) {
        v = g_lookup(g, x->name);
        if (!v || strcmp(v->where, "reg") != 0 || !v->ty || v->ty->size != 4) return 0;
        *reg = v->reg;
        return 1;
    }
    if (is_binop(x, ">>") && cval(x->right, &sh) && sh == 16 && nk(x->left, NK_ID)) {
        v = g_lookup(g, x->left->name);
        if (!v || strcmp(v->where, "reg") != 0 || !v->ty || v->ty->size != 4) return 0;
        *reg = v->reg + 1;
        return 1;
    }
    return 0;
}

char *g_cond_leaf(Gen *g, Node *e) {
    Type *lt, *rt;
    int rc = 0, rc_set, size, signed_, r;
    Op l, rhs;
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        if (v && v->ty && ty_is_bit(v->ty))
            return strcmp(v->where, "reg") == 0 ? cc_strf("jb r%d.0", v->reg) : cc_strf("jb 0x%04X.%d", v->addr & 0xFFFF, v->bit);
    }
    if (g_is_not(e) && nk(e->expr, NK_ID)) {
        Var *v = g_lookup(g, e->expr->name);
        if (v && v->ty && ty_is_bit(v->ty))
            return strcmp(v->where, "reg") == 0 ? cc_strf("jnb r%d.0", v->reg) : cc_strf("jnb 0x%04X.%d", v->addr & 0xFFFF, v->bit);
    }
    if (nk(e, NK_BinaryOp) && cmp_op(e->op)) {
        int farcmp = -1;
        lt = g_etype(g, e->left);
        rt = g_etype(g, e->right);
        rc_set = cval(e->right, &rc);
        size = 2;
        if (F.FARRD && rc_set && rt && ty_is_ptr(rt) && rt->is_far) rc &= 0xFFFF;
        if (lt->size == 1 && ((rc_set && rc >= -128 && rc <= 255) || rt->size == 1)) size = 1;
        if (F.CMPRANGE && size == 1 && rc_set && rt->size != 1) {
            int in = lt->sign ? (rc >= -128 && rc <= 127) : (rc >= 0 && rc <= 255);
            if (!in) size = 2;
        }
        if (rc_set && rc == 0 && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) && andbreg(g, e->left))
            return cc_strdup(strcmp(e->op, "==") == 0 ? "cc_EQ" : "cc_NE");
        signed_ = rc_set ? lt->sign : (lt->sign && rt->sign);
        {
            int hr = -1;
            if (F.LTRCMP && size == 2 && ltr_half(g, e->left, &hr)) {
                Var *rv = nk(e->right, NK_ID) ? g_lookup(g, e->right->name) : NULL;
                /* LTRCMP: a word half of a long register variable is compared in place with a word register
                 * variable; against zero it is moved to a scratch register and the jump uses the MOV flags */
                if (rv && strcmp(rv->where, "reg") == 0 && rv->ty && rv->ty->size == 2) {
                    g_emitf(g, "cmp r%d, r%d", hr, rv->reg);
                    return cc_strdup(cc_ccmap(e->op, signed_));
                }
                if (rc_set && rc == 0 && (!strcmp(e->op, "==") || !strcmp(e->op, "!="))) {
                    int t = g_alloc(g, 2, 0, 1);
                    g_emitf(g, "mov r%d, r%d", t, hr);
                    g_clobber(g, t);
                    g_free(g, op_reg(t, 2));
                    return cc_strdup(cc_ccmap(e->op, 0));
                }
            }
        }
        if (rc_set && size == 2 && unsigned_lit(e->right, rc)) signed_ = 0;
        if (F.TERNCV) {
            if (nk(e->left, NK_TernaryOp)) tnest_add(g, e->left);
            if (nk(e->right, NK_TernaryOp)) tnest_add(g, e->right);
        }
        {
            int have_l = 0;
            Op held = op_none();
            char *early = cmp_order(g, e, size, rc_set, lt, rt, signed_, &have_l, &held);
            if (early) return early;
            have_pre = 0;
            if (have_l) l = held;
            else {
                if (F.PRELOAD_SPECIAL_COMPARISON_RHS && !rc_set && size == 2 &&
                    nk(e->left, NK_ID) && lt && lt->size == 1 && lt->sign &&
                    is_unop(e->right, "-") && nk(e->right->expr, NK_ID)) {
                    Op rr = g_expr(g, e->right, 2, -1, 0);
                    int r_reg = g_to_some_reg(g, rr, 2, 0);
                    Op ll = g_expr(g, e->left, 2, -1, 0);
                    int l_reg = g_alloc(g, 2, 1u << r_reg, 1);
                    if (strcmp(ll.kind, "mem") == 0 && ll.size == 1)
                        g_emitf(g, "movbs r%d, [0x%04X]", l_reg, (unsigned)ll.val & 0xFFFF);
                    else
                        g_to_reg(g, ll, l_reg, 2, 0);
                    g_clobber(g, l_reg);
                    g_emitf(g, "cmp r%d, r%d", l_reg, r_reg);
                    g_free(g, ll);
                    g_free(g, op_reg(l_reg, 2));
                    g_free(g, op_reg(r_reg, 2));
                    g->has_flags = 0;
                    return cc_strdup(cc_ccmap(e->op, signed_));
                }
                if (!rc_set && F.PDCMP && pdcmp_ok(g, e->right, size) &&
                    ((F.PDCMPL && pdcmpl_left(g, e->left)) ||
                     (F.PRELOAD_SPECIAL_COMPARISON_RHS && size == 2 && g_etype(g, e->right)->size == 1 &&
                      g_is_op(strip_casts(e->left), ">>") && aref_nonzero_off(g, e->right->expr)))) {
                    /* PDCMPL: the pointer of a `*x` right operand is loaded before a plain variable on the left */
                    pre_rhs = pdcmp_rhs(g, e->right->expr, -1, size);
                    if (g_etype(g, e->right)->size == 1 && size == 2 && strcmp(pre_rhs.kind, "ind") == 0) {
                        int pr = pre_rhs.val, t = g_alloc(g, 2, 1u << pr, 1), sg = g_etype(g, e->right)->sign;
                        g_emitf(g, "movb rl%d, [r%d]", t, pr);
                        g_emitf(g, "%s r%d, rl%d", sg ? "movbs" : "movbz", t, t);
                        g_free(g, pre_rhs);
                        g_clobber(g, t);
                        pre_rhs = op_reg(t, 2);
                        pre_rhs.sign = sg;
                    }
                    have_pre = 1;
                }
                l = g_expr(g, e->left, size, -1, 0);
                if (F.CASTCMP && size == 2 && nk(e->left, NK_Cast) && nk(e->left->expr, NK_ID) &&
                    strcmp(l.kind, "reg") == 0 && reg_has(g, l.val)) {
                    Var *cv = g_lookup(g, e->left->expr->name);
                    Type *to = g_etype(g, e->left);
                    if (cv && cv->ty && cv->ty->size == 2 && (cv->ty->sign != 0) != (to->sign != 0)) {
                        int cr = g_alloc(g, 2, 0, 1);
                        g_emitf(g, "mov r%d, r%d", cr, l.val);
                        g_clobber(g, cr);
                        l = op_reg(cr, 2);
                        l.sign = to->sign;
                    }
                }
            }
        }
        if (strcmp(l.kind, "reg") != 0) {
            if (F.CONDROM && strcmp(l.kind, "mem") == 0 && l.ty && l.ty->is_const && rc_set && rc == 0 &&
                (!strcmp(e->op, "==") || !strcmp(e->op, "!="))) {
                g->has_req_class = 1;
                snprintf(g->req_class, sizeof g->req_class, "rom");
            }
            g->has_req_op = 1;
            g->req_op = l;
            r = g_alloc(g, size, 0, 1);
            g->has_req_class = 0;
            g->has_req_op = 0;
            g_to_reg(g, l, r, size, 0);
            l = op_reg(r, size);
            l.sign = lt->sign;
        }
        if (strcmp(l.kind, "reg") == 0 && size == 2 && l.size == 1) l = g_widen(g, l, 2, -1);
        if (strcmp(l.kind, "reg") == 0 && size == 1 && !byte_ok(l.val)) {
            int t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, l.val);
            g_clobber(g, t);
            g_free(g, l);
            l = op_reg(t, 1);
            l.sign = lt->sign;
        }
        if (rc_set && rc == 0 && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) &&
            g->has_flags && g->flags_reg == l.val &&
            !(F.FNOPFL && g->nout > 0 && strcmp(g->out[g->nout - 1], "    nop") == 0)) {
            Cache *c = cache_get(g, l.val);
            if (F.CMPZPROT && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && !reg_has(g, l.val) &&
                !c->key_int && map_has(g->globals, c->name)) {
                Var *gv = map_get(g->globals, c->name);
                /* CMPZONCEI: only an internal-RAM byte read once is not held; an ext-RAM one still is */
                int once = F.CMPZONCE && map_int(&g->id_count, c->name, 2) == 1 &&
                           (!F.CMPZONCEI || (gv && gv->has_addr && !gv->has_page && gv->addr >= 0xF600 && gv->addr < 0xFE00));
                int ext_ram = gv && ((F.DPP3_EXTERNAL_RAM ? cc_layout_ext_ram(gv->addr)
                                                          : (gv->addr >= 0x8000 && gv->addr < 0xC000)) ||
                                     (F.HOLD_LOW_RAM_ZERO_COMPARISONS && !gv->has_page && gv->addr < 0x4000 &&
                                      !(gv->ty && gv->ty->is_const)));
                int keep = gv && (size == 1 || (F.CMPZW && 0) || (F.CMPZD2 && ext_ram));
                if (keep && !once) {
                    cache_set_how(g, l.val, "st");
                    if (F.CMPZD2 && size == 2 && ext_ram) {
                        g->cmpz_on[l.val] = 1;
                        g->cmpz_line[l.val] = g->nout;
                        g->cmpz_has_n[l.val] = 0;
                        snprintf(g->cmpz_name[l.val], sizeof g->cmpz_name[l.val], "%s", c->name);
                    }
                }
            }
        } else {
            Var *rv = nk(e->right, NK_ID) ? g_lookup(g, e->right->name) : NULL;
            int use_mem = 0;
            if (F.CMPRMEM && !rc_set && rv && strcmp(rv->where, "mem") == 0 && !rv->frame && !rv->has_page &&
                rv->ty && rv->ty->size == size && !ty_is_bit(rv->ty) && strcmp(rv->ty->kind, "array") != 0 &&
                !cmp_rst(g, l.val, rv))
                use_mem = 1;   /* an array operand is its address (R6.ARRCMP), never a memory operand */
            {
                int castreg = 0;
                if (F.CASTREG && !rc_set && size == 1 && nk(e->right, NK_Cast) && nk(e->right->expr, NK_ID)) {
                    Var *cv = g_lookup(g, e->right->expr->name);
                    Type *to = g_etype(g, e->right);
                    if (cv && strcmp(cv->where, "mem") == 0 && !cv->has_page && cv->ty && cv->ty->size == 2 &&
                        to && to->size == 1) {
                        int t = g_alloc(g, 1, 0, 1);
                        g_emitf(g, "movb %s, [0x%04X]", cc_rname(t, 1), cv->addr & 0xFFFF);
                        g_clobber(g, t);
                        rhs = op_reg(t, 1);
                        rhs.sign = 0;
                        castreg = 1;
                    }
                }
                if (castreg) {
                    /* low byte already loaded */
                } else if (use_mem) {
                    rhs = op_mem(rv->addr, size);
                    rhs.sign = rv->ty->sign;
                    rhs.ty = rv->ty;
                } else if (F.FARCMP && !rc_set && rv && strcmp(rv->where, "mem") == 0 && rv->has_page &&
                           rv->ty && rv->ty->size == size && (size == 2 || F.FARCMPB) &&
                           strcmp(rv->ty->kind, "array") != 0 && strcmp(rv->ty->kind, "struct") != 0 &&
                           !ty_is_ptr(rv->ty)) {
                    rhs = op_mem(rv->addr, size);
                    rhs.sign = rv->ty->sign;
                    rhs.ty = rv->ty;
                    farcmp = rv->page;
                } else if (rc_set) {
                    rhs = op_imm(rc, size, NULL);
                } else if (F.PCMPR2 && g->docond && size == 2 && ty_is_ptr(g_etype(g, e->right)) &&
                           nk(e->right, NK_BinaryOp) && !busy_has(g, 2) && !reg_has(g, 2)) {
                    /* PCMPR2: in a do-while test, a computed pointer on the right of a compare is formed in R2 */
                    rhs = g_expr(g, e->right, size, 2, 0);
                } else if (F.PDCMP && pdcmp_ok(g, e->right, size)) {
                    if (have_pre) {
                        rhs = pre_rhs;
                    } else {
                        rhs = pdcmp_rhs(g, e->right->expr, l.val, size);
                        if (g_etype(g, e->right)->size == 1 && size == 2 && strcmp(rhs.kind, "ind") == 0) {
                            int pr = rhs.val, t = g_alloc(g, 2, (1u << pr) | (1u << l.val), 1), sg = g_etype(g, e->right)->sign;
                            g_emitf(g, "movb rl%d, [r%d]", t, pr);
                            g_emitf(g, "%s r%d, rl%d", sg ? "movbs" : "movbz", t, t);
                            g_free(g, rhs);
                            g_clobber(g, t);
                            rhs = op_reg(t, 2);
                            rhs.sign = sg;
                        }
                    }
                } else {
                    rhs = g_expr(g, e->right, size, -1, 0);
                }
            }
            if (strcmp(rhs.kind, "mem") == 0 && rhs.size < size) {
                int t = g_alloc(g, 2, 0, 1);
                int sg = rhs.sign;
                g_emitf(g, "%s r%d, [0x%04X]", sg ? "movbs" : "movbz", t, rhs.val & 0xFFFF);
                g_clobber(g, t);
                rhs = op_reg(t, 2);
                rhs.sign = sg;
            }
            if (strcmp(rhs.kind, "reg") == 0 && size == 2 && rhs.size == 1) rhs = g_widen(g, rhs, 2, -1);
            if (strcmp(rhs.kind, "reg") == 0 && size == 1 && rhs.val >= 8) {
                int t = g_alloc(g, 1, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, rhs.val);
                g_clobber(g, t);
                rhs = op_reg(t, 1);
            }
            if (F.INCCMPR && strcmp(rhs.kind, "mem") == 0 && farcmp < 0 && inccmpr_member(e->right) &&
                (is_unop(e->left, "++") || is_unop(e->left, "--"))) {
                /* INCCMPR: the left side is a pre-increment; a structure member right side is loaded into a
                 * register */
                int t = g_alloc(g, size, 0, 1);
                g_to_reg(g, rhs, t, size, 0);
                g_free(g, rhs);
                rhs = op_reg(t, size);
            }
            if (F.CMPWREG && size == 2 && farcmp < 0 && strcmp(rhs.kind, "mem") == 0 &&
                nk(e->right, NK_Cast) && g_etype(g, e->right) && g_etype(g, e->right)->sign &&
                g_etype(g, e->right->expr) && !g_etype(g, e->right->expr)->sign && g_etype(g, e->right->expr)->size == 2) {
                /* CMPWREG: load a (sint16)-cast uint16 memory word right operand of a word compare into a scratch register
                 * (069 f_3E464 0x3E5F8/0x3E9E2, 037 f37_46708 0x4689C/0x46C86; also carved f_45474 / f37_49BBE). */
                int t = g_alloc(g, size, 0, 1);
                g_to_reg(g, rhs, t, size, 0);
                g_free(g, rhs);
                rhs = op_reg(t, size);
            }
            if (F.CMPCALLRV && size == 2 && farcmp < 0 && strcmp(rhs.kind, "mem") == 0 && cmpcallrv_left(g, e->left)) {
                /* CMPCALLRV: a call whose one argument is a word register variable, compared with a word in memory: the
                 * word is loaded into a register (069 f_5640E 0x56ED0 and f_1BE7E 0x1C51A: calls 0x0A:0xFFEE;
                 * mov r5, [0x067E]; cmp r4, r5) */
                int t = g_alloc(g, size, 0, 1);
                g_to_reg(g, rhs, t, size, 0);
                g_free(g, rhs);
                rhs = op_reg(t, size);
            }
            if (F.REGISTER_HIGH_ADDRESS_COMPARE && size == 2 && farcmp < 0 && strcmp(rhs.kind, "imm") == 0 && rhs.val >= 0xF000 && e->op && !strcmp(e->op, "<") && is_unop(e->right, "&") && nk(e->right->expr, NK_ArrayRef)) {
                int t = g_alloc(g, size, 0, 1);
                g_to_reg(g, rhs, t, size, 0);
                g_setdesc(g, t, "@imm", 2, "st", "const");
                g_free(g, rhs);
                rhs = op_reg(t, size);
            }
            if (farcmp >= 0) g_emitf(g, "extp #0x%03X, #1", farcmp & 0x3FF);
            {
                /* MBZASGFL: "(v = f(...)) == 0" where v is a word register variable and f returns a byte: the
                 * assignment ends in "movbz rV, rl4", which sets the flags of the zero-extended result, so the
                 * zero test uses them instead of comparing the byte return register (069 f_45D28 0x4600A,
                 * 0x46500: movbz r9, rl4; jmpr cc_EQ) */
                int mbz = 0;
                if (F.MBZASGFL && size == 2 && rc_set && rc == 0 && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) &&
                    nk(e->left, NK_Assignment) && e->left->op && !strcmp(e->left->op, "=") &&
                    nk(e->left->lvalue, NK_ID) && g->nout) {
                    Var *mv = g_lookup(g, e->left->lvalue->name);
                    char want[32];
                    if (mv && strcmp(mv->where, "reg") == 0 && mv->ty && mv->ty->size == 2 && mv->reg != l.val) {
                        snprintf(want, sizeof want, "movbz r%d, rl4", mv->reg);
                        if (!strcmp(lstrip(g->out[g->nout - 1]), want)) mbz = 1;
                    }
                }
                if (!mbz)
                    g_emitf(g, "%s %s, %s", size == 1 ? "cmpb" : "cmp", cc_rname(l.val, size),
                            g_src_text(g, rhs, size, 1, 0));
            }
            if (F.CMPFL && g->has_flags && g->flags_reg == l.val) g->has_flags = 0;
            if (F.CMPROM && strcmp(rhs.kind, "mem") == 0 && !reg_has(g, l.val)) {
                Cache *c = cache_get(g, l.val);
                if (c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") &&
                    (strcmp(c->name, "@vld") != 0 || rhs.val < 0x8000) &&
                    !(F.BCMPIRAM && size == 1 && e->op && !strcmp(e->op, "==") &&
                      rhs.val >= 0xF600 && rhs.val < 0xFE00 &&
                      !(map_get(g->globals, c->name) &&
                        ((Var *)map_get(g->globals, c->name))->has_addr &&
                        ((Var *)map_get(g->globals, c->name))->addr >= 0xF600))) {
                    cache_set_how(g, l.val, "st");
                    if (F.CMPROMX && (size == 2 || (F.CMPROMXB && size == 1)) && e->op &&
                        (!strcmp(e->op, "<") || !strcmp(e->op, ">") || !strcmp(e->op, "<=") ||
                         !strcmp(e->op, ">=")) &&
                        !c->key_int) {
                        Var *gv = map_get(g->globals, c->name);
                        if (gv && gv->has_addr && gv->addr >= 0xE000 && gv->addr < 0xF600 && rhs.val < 0x8000) {
                            g->cmpromx_on[l.val] = 1;
                            g->cmpromx_int[l.val] = 0;
                            snprintf(g->cmpromx_name[l.val], sizeof g->cmpromx_name[l.val], "%s", c->name);
                        }
                    }
                } else if (F.CMPROMX && c && strcmp(c->kind, "var") == 0 && g->cmpromx_on[l.val] &&
                           !c->key_int && strcmp(g->cmpromx_name[l.val], c->name) == 0) {
                    g->cmpromx_on[l.val] = 0;
                }
            }
            g_free(g, rhs);
        }
        g_free(g, l);
        return cc_strdup(cc_ccmap(e->op, signed_));
    }
    {
        Op op;
        int k = 0;
        if (andbreg(g, e)) return cc_strdup("cc_NE");
        /* ANDBYTE: an operand of && that tests a single bit of an internal-RAM byte variable is tested in a byte */
        if (F.ANDBYTE && g->andb_depth > 0 && g_is_op(e, "&") && cval(e->right, &k) &&
            k > 0 && k <= 0xFF && (k & (k - 1)) == 0 && nk(e->left, NK_ID) &&
            g_etype(g, e->left) && g_etype(g, e->left)->size == 1 &&
            g_lookup(g, e->left->name) && !strcmp(g_lookup(g, e->left->name)->where, "mem") &&
            g_lookup(g, e->left->name)->addr >= 0xF600 && g_lookup(g, e->left->name)->addr < 0xFE00)
            op = g_expr(g, e, 1, -1, 1);
        else
            op = g_expr(g, e, 2, -1, 0);
        if (strcmp(op.kind, "mem") == 0) {
            int rr = g_alloc(g, op.size ? op.size : 2, 0, 1);
            g_to_reg(g, op, rr, op.size ? op.size : 2, 0);
            op = op_reg(rr, op.size ? op.size : 2);
        }
        if (strcmp(op.kind, "reg") == 0 && op.size == 1 && !byte_ok(op.val)) {
            int t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, op.val);
            g_free(g, op);
            op = op_reg(t, 1);
        }
        if (strcmp(op.kind, "reg") != 0 || !g->has_flags || g->flags_reg != op.val ||
            (F.FNOPFL && g->nout > 0 && strcmp(g->out[g->nout - 1], "    nop") == 0))
            g_emitf(g, "cmp%s %s, #0", op.size == 1 ? "b" : "", cc_rname(op.val, op.size ? op.size : 2));
        g_free(g, op);
        return cc_strdup("cc_NE");
    }
}

static int plain_bit(BitLeaf b) { return b.ok && !b.is_mask; }

static int is_bitop(Node *e) {
    return nk(e, NK_BinaryOp) && e->op &&
           (!strcmp(e->op, "^") || !strcmp(e->op, "&") || !strcmp(e->op, "|"));
}

static int bit_flag(const char *op) {
    if (op && op[0] == '^') return 0;
    if (op && op[0] == '&') return 1;
    return 2;
}

static int chain_ok(Gen *g, Node *x) {
    BitLeaf b;
    if (is_bitop(x)) {
        if (is_bitop(x->left) && is_bitop(x->right)) return 0;
        return chain_ok(g, x->left) && chain_ok(g, x->right);
    }
    b = g_bit_leaf(g, x);
    return plain_bit(b);
}

typedef struct { const char *name; Node *arg; } InlSubst;

static Node *subst_node(Node *n, InlSubst *m, int nm);

static void subst_list(Node **head, InlSubst *m, int nm) {
    Node **pp = head;
    while (pp && *pp) {
        Node *nxt = (*pp)->next;
        Node *r = subst_node(*pp, m, nm);
        r->next = nxt;
        *pp = r;
        pp = &r->next;
    }
}

static Node *subst_node(Node *n, InlSubst *m, int nm) {
    int i;
    if (!n) return NULL;
    if (nk(n, NK_ID) && n->name) {
        for (i = 0; i < nm; i++)
            if (m[i].name && strcmp(n->name, m[i].name) == 0)
                return node_clone(m[i].arg);
        return n;
    }
    n->left = subst_node(n->left, m, nm);
    n->right = subst_node(n->right, m, nm);
    n->expr = subst_node(n->expr, m, nm);
    n->cond = subst_node(n->cond, m, nm);
    n->iftrue = subst_node(n->iftrue, m, nm);
    n->iffalse = subst_node(n->iffalse, m, nm);
    n->lvalue = subst_node(n->lvalue, m, nm);
    n->rvalue = subst_node(n->rvalue, m, nm);
    n->name_n = subst_node(n->name_n, m, nm);
    n->subscript = subst_node(n->subscript, m, nm);
    n->field = subst_node(n->field, m, nm);
    n->to_type = subst_node(n->to_type, m, nm);
    n->args = subst_node(n->args, m, nm);
    n->init = subst_node(n->init, m, nm);
    n->next_for = subst_node(n->next_for, m, nm);
    n->stmt = subst_node(n->stmt, m, nm);
    n->type = subst_node(n->type, m, nm);
    n->bitsize = subst_node(n->bitsize, m, nm);
    n->dim = subst_node(n->dim, m, nm);
    n->body = subst_node(n->body, m, nm);
    n->decl = subst_node(n->decl, m, nm);
    subst_list(&n->block, m, nm);
    subst_list(&n->decls, m, nm);
    subst_list(&n->params, m, nm);
    subst_list(&n->exprs, m, nm);
    subst_list(&n->stmts, m, nm);
    return n;
}

static Node *inline_expr(Node *call) {
    Node *fd, *ty, *items = NULL, *ret, *p, *a;
    InlSubst m[32];
    Node *ps[32], *as_[32];
    int np = 0, na = 0, i, n;
    if (!call || !call->name_n || !call->name_n->name) cc_raise("inline function must be a single return");
    fd = map_get(&g_inlines, call->name_n->name);
    if (!fd || !fd->body || !(items = fd->body->block) || items->next || !nk(items, NK_Return) || !items->expr)
        cc_raise("inline function must be a single return");
    ret = node_clone(items->expr);
    ty = fd->decl ? fd->decl->type : NULL;
    p = (ty && ty->kind == NK_FuncDecl && ty->args) ? ty->args->params : NULL;
    a = (call->args && call->args->exprs) ? call->args->exprs : NULL;
    for (; p && np < 32; p = p->next)
        if (!nk(p, NK_Typename) && p->name) ps[np++] = p;
    for (; a && na < 32; a = a->next) as_[na++] = a;
    n = np < na ? np : na;
    for (i = 0; i < n; i++) {
        m[i].name = ps[i]->name;
        m[i].arg = as_[i];
    }
    return subst_node(ret, m, n);
}

static int bitop_flags(Gen *g, Node *e) {
    int dummy = 0;
    BitLeaf a, b;
    if (!nk(e, NK_BinaryOp) || !e->op ||
        (strcmp(e->op, "^") && strcmp(e->op, "&") && strcmp(e->op, "|") &&
         strcmp(e->op, "!=") && strcmp(e->op, "==")))
        return 0;
    if (cval(e->right, &dummy) || cval(e->left, &dummy)) return 0;
    if (F.BITOPCMP && (!strcmp(e->op, "!=") || !strcmp(e->op, "==")) && is_bitop(e->left) &&
        nk(e->right, NK_ID)) {
        BitLeaf rb = g_bit_leaf(g, e->right);
        if (plain_bit(rb) && rb.positive && bitop_flags(g, e->left)) {
            g_emitf(g, "bcmp PSW.%d, %s", bit_flag(e->left->op), rb.addr);
            return 1;
        }
    }
    a = g_bit_leaf(g, e->left);
    b = g_bit_leaf(g, e->right);
    if (F.BITOPR && plain_bit(a) && a.positive && is_bitop(e)) {
        Node *r = e->right;
        if (plain_bit(b) && !b.positive && g_is_not(r) && nk(r->expr, NK_ID)) {
            g_emitf(g, "bmovn PSW.6, %s", b.addr);
            g_emitf(g, "bcmp %s, PSW.6", a.addr);
            return 1;
        }
        if (nk(r, NK_FuncCall) && nk(r->name_n, NK_ID) && map_has(&g_inlines, r->name_n->name)) {
            Node *ie = inline_expr(r);
            int z = 0;
            if (nk(ie, NK_BinaryOp) && ie->op && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
                cval(ie->right, &z) && z == 0) {
                (void)g_cond_leaf(g, ie);
                g_emitf(g, "%s PSW.6, PSW.3", strcmp(ie->op, "!=") == 0 ? "bmovn" : "bmov");
                g_emitf(g, "bcmp %s, PSW.6", a.addr);
                return 1;
            }
        }
    }
    if (!(plain_bit(a) && plain_bit(b) && b.positive)) return 0;
    if (!nk(e->right, NK_ID)) return 0;
    if (!a.positive) g_emitf(g, "bmovn PSW.6, %s", a.addr);
    g_emitf(g, "bcmp %s, %s", a.positive ? a.addr : "PSW.6", b.addr);
    return 1;
}

static void huge_cmp(Gen *g, Node *e, const char *lab, int when) {
    const char *op = when ? e->op : cc_negcmp(e->op);
    Var *lv = nk(e->left, NK_ID) ? g_lookup(g, e->left->name) : NULL;
    if (F.HUGEMEM && (!lv || strcmp(lv->where, "reg") != 0)) {
        LVal y, r0;
        int pm = pmrf_applies(g, e);
        if (pm) r0 = g_lpair(g, e->right, -1);   /* PMRF: the pointer member read on the right first */
        y = g_lpair(g, e->left, -1);
        if (pm) {
            g_emitf(g, "sub r%d, r%d", y.lo, r0.lo);
            g_emitf(g, "subc r%d, r%d", y.hi, r0.hi);
            g_clobber(g, y.lo);
            g_clobber(g, y.hi);
            g_clobber(g, r0.lo);
            g_clobber(g, r0.hi);
            g_lfree(g, r0);
            g_lfree(g, y);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
            return;
        }
        Var *rv = nk(e->right, NK_ID) ? g_lookup(g, e->right->name) : NULL;
        LVal r;
        int has_r = 0;
        char lo[32], hi[32];
        if (rv && strcmp(rv->where, "mem") == 0 && !rv->frame) {
            snprintf(lo, sizeof lo, "[0x%04X]", rv->addr & 0xFFFF);
            snprintf(hi, sizeof hi, "[0x%04X]", (rv->addr + 2) & 0xFFFF);
        } else {
            r = g_lpair(g, e->right, -1);
            has_r = 1;
            snprintf(lo, sizeof lo, "r%d", r.lo);
            snprintf(hi, sizeof hi, "r%d", r.hi);
        }
        g_emitf(g, "sub r%d, %s", y.lo, lo);
        g_emitf(g, "subc r%d, %s", y.hi, hi);
        g_clobber(g, y.lo);
        g_clobber(g, y.hi);
        if (has_r) {
            g_clobber(g, r.lo);
            g_clobber(g, r.hi);
            g_lfree(g, r);
        }
        g_lfree(g, y);
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
        return;
    }
    {
        LVal x, y, r;
        NVec calls, unops;
        int has_call;
        nvec_init(&calls);
        finder_collect(e->right, NK_FuncCall, &calls);
        has_call = calls.n > 0;
        if (!has_call) {
            int ui;
            nvec_init(&unops);
            finder_collect(e->right, NK_UnaryOp, &unops);
            for (ui = 0; ui < unops.n; ui++) {
                if (g_is_boot_far_long_deref(g, unops.p[ui]) || g_is_huge_long_deref(g, unops.p[ui])) { has_call = 1; break; }
            }
        }
        if (F.LCMPCALLRF && has_call && nk(e->left, NK_ID) && g_lookup(g, e->left->name) &&
            strcmp(g_lookup(g, e->left->name)->where, "reg") == 0 && g_lookup(g, e->left->name)->ty &&
            g_lookup(g, e->left->name)->ty->size == 4) {
            /* LCMPCALLRF: a call on the right is evaluated first (it clobbers the caller-saved registers), then the left is
             * copied into a free pair and the right subtracted from it */
            Var *v = g_lookup(g, e->left->name);
            r = g_lpair(g, e->right, -1);
            x = g_lalloc(g, -1);
            g_emitf(g, "mov r%d, r%d", x.lo, v->reg);
            g_emitf(g, "mov r%d, r%d", x.hi, v->reg + 1);
            g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
            g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
            g_clobber(g, x.lo);
            g_clobber(g, x.hi);
            g_clobber(g, r.lo);
            g_clobber(g, r.hi);
            g_lfree(g, r);
            g_lfree(g, x);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
            return;
        }
        if (nk(e->left, NK_ID) && pmrf_applies(g, e)) {
            /* PMRF: the pointer member read on the right first, then the register variable copied and subtracted */
            Var *v = g_lookup(g, e->left->name);
            r = g_lpair(g, e->right, -1);
            x = g_lalloc(g, -1);
            g_emitf(g, "mov r%d, r%d", x.lo, v->reg);
            g_emitf(g, "mov r%d, r%d", x.hi, v->reg + 1);
            g_emitf(g, "sub r%d, r%d", x.lo, r.lo);
            g_emitf(g, "subc r%d, r%d", x.hi, r.hi);
            g_clobber(g, x.lo);
            g_clobber(g, x.hi);
            g_clobber(g, r.lo);
            g_clobber(g, r.hi);
            g_lfree(g, r);
            g_lfree(g, x);
            g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
            return;
        }
        x = g_lalloc(g, -1);
        if (!nk(e->left, NK_ID)) y = g_lpair(g, e->left, x.lo);
        else {
            Var *v = g_lookup(g, e->left->name);
            g_emitf(g, "mov r%d, r%d", x.lo, v->reg);
            g_emitf(g, "mov r%d, r%d", x.hi, v->reg + 1);
            y = x;
        }
        {
            long long k = 0;
            if (F.LCMPKC && !g->has_calls && nk(e->right, NK_Cast) && g_lcval(e->right, &k)) {
                /* LCMPKC: a constant cast to a pointer is subtracted as an immediate */
                g_emitf(g, "sub r%d, #0x%04X", y.lo, (unsigned)(k & 0xFFFF));
                g_emitf(g, "subc r%d, #0x%04X", y.hi, (unsigned)((k >> 16) & 0xFFFF));
                g_clobber(g, y.lo);
                g_clobber(g, y.hi);
                g_lfree(g, y);
                g_emitf(g, "jmpr %s, %s", cc_ccmap(op, F.SIGNED_HUGE_POINTER_COMPARE && (!strcmp(op, "<=") || !strcmp(op, ">"))), lab);
                return;
            }
        }
        if (F.LCMPRV && nk(e->right, NK_ID) && g_lookup(g, e->right->name) &&
            !strcmp(g_lookup(g, e->right->name)->where, "reg") && g_lookup(g, e->right->name)->ty &&
            g_lookup(g, e->right->name)->ty->size == 4) {
            /* LCMPRV: a long / huge pointer register variable on the right is subtracted in place */
            int rv = g_lookup(g, e->right->name)->reg;
            g_emitf(g, "sub r%d, r%d", y.lo, rv);
            g_emitf(g, "subc r%d, r%d", y.hi, rv + 1);
            g_clobber(g, y.lo);
            g_clobber(g, y.hi);
            g_lfree(g, y);
        } else {
        r = g_lpair(g, e->right, -1);
        g_emitf(g, "sub r%d, r%d", y.lo, r.lo);
        g_emitf(g, "subc r%d, r%d", y.hi, r.hi);
        g_clobber(g, y.lo);
        g_clobber(g, y.hi);
        g_clobber(g, r.lo);
        g_clobber(g, r.hi);
        g_lfree(g, r);
        g_lfree(g, y);
        }
        g_emitf(g, "jmpr %s, %s", cc_ccmap(op, 0), lab);
    }
}

/* CMPVAL: 2 = a compare, 1 = a bit variable, 0 = neither */
static int cmpv01(Gen *g, Node *e) {
    Var *v;
    if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "==") || !strcmp(e->op, "!=") || !strcmp(e->op, "<") ||
        !strcmp(e->op, ">") || !strcmp(e->op, "<=") || !strcmp(e->op, ">="))) return 2;
    if (nk(e, NK_ID) && (v = g_lookup(g, e->name)) && ty_is_bit(v->ty)) return 1;
    return 0;
}

static int bfrp_under(Node *e) {
    while (g_is_not(e)) e = e->expr;
    return nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
           (!strcmp(e->name_n->name, "_bfrp") || !strcmp(e->name_n->name, "_bfr"));
}

static void leaf_body(Gen *g, Node *e, const char *lab, int when) {
    BitLeaf b;
    if (F.TEST_STORED_FRAME_SIGN && nk(e, NK_BinaryOp) && e->op && !strcmp(e->op, "<") &&
        nk(e->left, NK_ID)) {
        int cv = 0;
        Var *fv = g_lookup(g, e->left->name);
        if (cval(e->right, &cv) && cv == 0 && fv && fv->frame && fv->addr == 0x10000 &&
            fv->ty && fv->ty->size == 2 && fv->ty->sign && g->nout > 0 &&
            strncmp(lstrip(g->out[g->nout - 1]), "mov [r0], r", 11) == 0) {
            g_emitf(g, "%s PSW.0, %s", when ? "jb" : "jnb", lab);
            return;
        }
    }
    if (F.CMPVAL && !g->cmpval_in && nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) &&
        cmpv01(g, e->left) && cmpv01(g, e->right) && (cmpv01(g, e->left) == 2 || cmpv01(g, e->right) == 2)) {
        /* CMPVAL (support): == / != of two 0/1 operands (a compare and a bit or compare) compares them as words */
        g->cmpval_in = 1;
        leaf_body(g, e, lab, when);
        g->cmpval_in = 0;
        return;
    }
    if (F.LZTRUE && nk(e, NK_ID) && e->name && g_is_long(g, e)) {
        Var *lv = g_lookup(g, e->name);
        Type *lt = g_etype(g, e);
        if (lv && strcmp(lv->where, "mem") == 0 && lv->has_addr && !lv->has_page && !lv->frame &&
            lt && strcmp(lt->kind, "int") == 0 && lt->size == 4) {
            /* LZTRUE: a 32-bit memory variable used as a truth value tests both words, high word first, each
             * with the flags of its own load (`mov rH, [hi]; jmpr cc_NE, true; mov rL, [lo]; jmpr cc_NE, true`).
             * Before, only the low word was loaded and tested (wrong code). Each loaded register keeps a
             * descriptor of its half, so the next load takes the next free scratch register. */
            unsigned a = (unsigned)lv->addr & 0xFFFF;
            int rh = g_alloc(g, 2, 0, 1);
            char *skip = NULL;
            g_emitf(g, "mov r%d, [0x%04X]", rh, (a + 2) & 0xFFFF);
            g_setdesc(g, rh, cc_strf("%s.hi", lv->name), 2, "st", NULL);
            if (when) {
                g_emitf(g, "jmpr cc_NE, %s", lab);
            } else {
                skip = g_newlab(g);
                g_emitf(g, "jmpr cc_NE, %s", skip);
            }
            {
                int rl = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, [0x%04X]", rl, a);
                g_setdesc(g, rl, cc_strf("%s.lo", lv->name), 2, "st", NULL);
                g_emitf(g, "jmpr %s, %s", when ? "cc_NE" : "cc_EQ", lab);
            }
            if (skip) g_label(g, skip);
            g->has_flags = 0;
            return;
        }
    }
    if (F.POSTCMPD && is_unop(e, "p--") && nk(e->expr, NK_ID)) {
        Var *v = g_lookup(g, e->expr->name);
        if (v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 &&
            v->reg != 6 && v->reg != 7 && v->reg != 8 && v->reg != 9) {
            g_emitf(g, "cmpd1 %s, #0", cc_rname(v->reg, 2));
            g_clobber(g, v->reg);
            g_emitf(g, "jmpr %s, %s", when ? "cc_NE" : "cc_EQ", lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.POSTCMPR && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "<") || !strcmp(e->op, "<=") || !strcmp(e->op, ">") || !strcmp(e->op, ">=") ||
         (F.POSTCMPEQ && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")))) &&
        (is_unop(e->left, "p--") || is_unop(e->left, "p++")) && nk(e->left->expr, NK_ID)) {
        int c = 0;
        Var *v;
        if (cval(e->right, &c) && (v = g_lookup(g, e->left->expr->name)) && v &&
            strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && v->ty->sign) {
            Op imm = op_imm(c & 0xFFFF, 2, NULL);
            /* POSTCMPR: v++ compared with a constant is cmpi1, as v-- is cmpd1 */
            g_emitf(g, "%s %s, %s", is_unop(e->left, "p++") ? "cmpi1" : "cmpd1", cc_rname(v->reg, 2),
                    g_src_text(g, imm, 2, 1, 1));
            g_clobber(g, v->reg);
            g_emitf(g, "jmpr %s, %s", when ? cc_ccmap(e->op, 1) : cc_inv(cc_ccmap(e->op, 1)), lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.PREDECZ && nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "==") || !strcmp(e->op, "!=")) &&
        is_unop(e->left, "--") && nk(e->left->expr, NK_ID)) {
        /* PREDECZ: `--v == 0` / `--v != 0`, v a word register variable: the subtraction sets the Z flag */
        int c = 0;
        Var *v = g_lookup(g, e->left->expr->name);
        if (cval(e->right, &c) && c == 0 && v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2) {
            int eq = strcmp(e->op, "==") == 0;
            g_emitf(g, "sub %s, #1", cc_rname(v->reg, 2));
            g_clobber(g, v->reg);
            g_emitf(g, "jmpr %s, %s", (when == eq) ? "cc_EQ" : "cc_NE", lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.PRECMPD && nk(e, NK_BinaryOp) && cmp_op(e->op) && nk(e->left, NK_UnaryOp) && e->left->op &&
        (!strcmp(e->left->op, "--") || !strcmp(e->left->op, "++")) && nk(e->left->expr, NK_ID)) {
        int c = 0;
        Var *v;
        if (cval(e->right, &c) && (v = g_lookup(g, e->left->expr->name)) && v &&
            strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && (F.PRECMPDLO || v->reg >= 10) && v->ty->sign &&
            (!strcmp(e->op, "<") || !strcmp(e->op, "<=") || !strcmp(e->op, ">") || !strcmp(e->op, ">="))) {
            int inc = strcmp(e->left->op, "++") == 0;
            int k = (c + (inc ? -1 : 1)) & 0xFFFF;
            Op imm = op_imm(k, 2, NULL);
            g_emitf(g, "%s %s, %s", inc ? "cmpi1" : "cmpd1", cc_rname(v->reg, 2), g_src_text(g, imm, 2, 1, 1));
            g_clobber(g, v->reg);
            g_emitf(g, "jmpr %s, %s", when ? cc_ccmap(e->op, 1) : cc_inv(cc_ccmap(e->op, 1)), lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.PRECMPD && nk(e, NK_BinaryOp) && e->op && nk(e->left, NK_Assignment) && e->left->op &&
        (!strcmp(e->left->op, "-=") || !strcmp(e->left->op, "+=")) && nk(e->left->lvalue, NK_ID) &&
        (!strcmp(e->op, "<") || !strcmp(e->op, "<=") || !strcmp(e->op, ">") || !strcmp(e->op, ">="))) {
        /* PRECMPD, step 1 or 2: `(v -= k) op C` / `(v += k) op C` is cmpd<k> v,#C+k / cmpi<k> v,#C-k */
        int c = 0, k = 0;
        Var *v = g_lookup(g, e->left->lvalue->name);
        if (cval(e->right, &c) && cval(e->left->rvalue, &k) && (k == 1 || k == 2) && v &&
            strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && (F.PRECMPDLO || v->reg >= 10) && v->ty->sign) {
            int inc = strcmp(e->left->op, "+=") == 0;
            Op imm = op_imm((c + (inc ? -k : k)) & 0xFFFF, 2, NULL);
            g_emitf(g, "%s%d %s, %s", inc ? "cmpi" : "cmpd", k, cc_rname(v->reg, 2), g_src_text(g, imm, 2, 1, 1));
            g_clobber(g, v->reg);
            g_emitf(g, "jmpr %s, %s", when ? cc_ccmap(e->op, 1) : cc_inv(cc_ccmap(e->op, 1)), lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.ASGZ) {
        /* ASGZ: (v op= k) tested against zero, v a word register variable and op a shift or a logical
         * operation: the operation on v sets the Z flag the jump reads */
        Node *a = e;
        int eq = 0, z = -1;
        if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "!=") || !strcmp(e->op, "==")) && cval(e->right, &z) &&
            z == 0) {
            a = e->left;
            eq = strcmp(e->op, "==") == 0;
        }
        if (nk(a, NK_Assignment) && a->op && nk(a->lvalue, NK_ID) &&
            (!strcmp(a->op, ">>=") || !strcmp(a->op, "<<=") || !strcmp(a->op, "&=") || !strcmp(a->op, "|=") ||
             !strcmp(a->op, "^="))) {
            Var *v = g_lookup(g, a->lvalue->name);
            if (v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && !ty_is_bit(v->ty)) {
                (void)g_assignment(g, a);
                g_emitf(g, "jmpr %s, %s", (when != eq) ? "cc_NE" : "cc_EQ", lab);
                g->has_flags = 0;
                return;
            }
        }
    }
    if (F.BITOPEQ && nk(e, NK_Assignment) && e->op && strcmp(e->op, "^=") == 0 && nk(e->lvalue, NK_ID)) {
        Var *v = g_lookup(g, e->lvalue->name);
        int c = 0;
        if (v && v->ty && ty_is_bit(v->ty) && cval(e->rvalue, &c) && c == 1) {
            (void)g_assignment(g, e);
            g_emitf(g, "jmpr %s, %s", when ? "cc_N" : "cc_NN", lab);
            return;
        }
    }
    if (F.BASGV && nk(e, NK_Assignment) && e->op && strcmp(e->op, "=") == 0 && nk(e->lvalue, NK_ID)) {
        Var *v = g_lookup(g, e->lvalue->name);
        if (v && v->ty && ty_is_bit(v->ty)) {
            /* BASGV (support): a bit assignment used as a condition is the assignment (its BMOV leaves the bit in
             * N), then jmpr cc_N / cc_NN */
            (void)g_assignment(g, e);
            if (F.EQUALITY_TEST_AFTER_BMOVN && g->nout > 0 && cstarts(lstrip(g->out[g->nout - 1]), "bmovn "))
                g_emitf(g, "jmpr %s, %s", when ? "cc_EQ" : "cc_NE", lab);
            else
                g_emitf(g, "jmpr %s, %s", when ? "cc_N" : "cc_NN", lab);
            return;
        }
    }
    if (F.BITCHAIN && nk(e, NK_Assignment) && e->op && (!strcmp(e->op, "|=") || !strcmp(e->op, "&=")) &&
        nk(e->lvalue, NK_ID)) {
        Var *v = g_lookup(g, e->lvalue->name);
        const char *yes, *no;
        if (v && v->ty && ty_is_bit(v->ty)) {
            (void)g_assignment(g, e);
            if (!strcmp(e->op, "|=")) { yes = "cc_V"; no = "cc_NV"; }
            else { yes = "cc_ULT"; no = "cc_UGE"; }
            g_emitf(g, "jmpr %s, %s", when ? yes : no, lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.BITOP && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "^") || !strcmp(e->op, "&") || !strcmp(e->op, "|") || !strcmp(e->op, "!=") ||
         !strcmp(e->op, "=="))) {
        if (bitop_flags(g, e)) {
            const char *yes, *no;
            if (!strcmp(e->op, "!=") || !strcmp(e->op, "^")) { yes = "cc_N"; no = "cc_NN"; }
            else if (!strcmp(e->op, "==")) { yes = "cc_NN"; no = "cc_N"; }
            else if (!strcmp(e->op, "&")) { yes = "cc_ULT"; no = "cc_UGE"; }
            else { yes = "cc_V"; no = "cc_NV"; }
            {
                const char *cc = when ? yes : no;
                if (F.ALTERNATE_NEGATIVE_BIT_BRANCH && strcmp(cc, "cc_N") == 0) {
                    g_emitf(g, "bmovn PSW.6, PSW.0");
                    g_emitf(g, "jnb PSW.6, %s", lab);
                    return;
                }
                g_emitf(g, "jmpr %s, %s", cc, lab);
            }
            return;
        }
    }
    if (F.BITCALL && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && !map_has(&g_inlines, e->name_n->name)) {
        Type *t = g_etype(g, e);
        if (t && ty_is_bit(t)) {
            g_free(g, g_expr(g, e, 2, -1, 0));
            g_emitf(g, "%s PSW.6, %s", when ? "jb" : "jnb", lab);
            return;
        }
    }
    if (F.INLCOND && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && map_has(&g_inlines, e->name_n->name)) {
        Node *ie = inline_expr(e);
        int z = 0;
        if (!(nk(ie, NK_BinaryOp) && ie->op && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
              cval(ie->right, &z) && z == 0))
            cc_raise("inline condition form");
        (void)g_cond_leaf(g, ie);
        g_emitf(g, "%s PSW.6, PSW.3", strcmp(ie->op, "!=") == 0 ? "bmovn" : "bmov");
        g_emitf(g, "%s PSW.6, %s", when ? "jb" : "jnb", lab);
        return;
    }
    if (nk(e, NK_Cast)) {
        Type *to = g_etype(g, e);
        Type *from = e->expr ? g_etype(g, e->expr) : NULL;
        if (to && to->size == 1 && from && from->size == 2 && !is_cval(e->expr) && g_is_op(e->expr, ">>")) {
            Op op = g_expr(g, e->expr, 2, -1, 0);
            int r = strcmp(op.kind, "reg") == 0 ? op.val : g_to_some_reg(g, op, 2, 0);
            if (!byte_ok(r)) cc_raise("byte test of R%d", r);
            g_emitf(g, "cmpb %s, #0", cc_rname(r, 1));
            g_free(g, op_reg(r, 2));
            g_emitf(g, "jmpr %s, %s", when ? "cc_NE" : "cc_EQ", lab);
            return;
        }
    }
    if (nk(e, NK_BinaryOp) && cmp_op(e->op)) {
        Type *lt = g_etype(g, e->left);
        if (ty_is_ptr(lt) && lt->is_huge) {
            huge_cmp(g, e, lab, when);
            return;
        }
        if ((g_is_long(g, e->left) || g_is_long(g, e->right)) && !(lt && ty_is_ptr(lt))) {
            g_lcompare(g, e, lab, when);
            return;
        }
    }
    if (F.LANDLO && is_binop(e, "&") && g_is_long(g, e->left) && nk(e->right, NK_Constant)) {
        /* LANDLO: a long ANDed with a mask that has no high bits is tested in its low word only; the pair is
         * still loaded and an added 16-bit operand goes into the low word without a carry */
        int k = 0;
        if (cval(e->right, &k) && (k & ~0xFFFF) == 0 && k != 0) {
            Node *l = e->left;
            LVal p;
            if (is_binop(l, "+") && nk(l->right, NK_ID) && !g_is_long(g, l->right) &&
                g_lookup(g, l->right->name) && !strcmp(g_lookup(g, l->right->name)->where, "mem")) {
                Var *v = g_lookup(g, l->right->name);
                p = g_lpair(g, l->left, -1);
                g_emitf(g, "add r%d, [0x%04X]", p.lo, (unsigned)v->addr & 0xFFFF);
            } else {
                p = g_lpair(g, l, -1);
            }
            g_emitf(g, "and r%d, #%d", p.lo, (int)k);
            g_clobber(g, p.lo);
            g_clobber(g, p.hi);
            g_lfree(g, p);
            g_emitf(g, "jmpr %s, %s", when ? "cc_NE" : "cc_EQ", lab);
            return;
        }
    }
    if (F.BTERN && nk(e, NK_TernaryOp)) {
        BitLeaf ta = g_bit_leaf(g, e->iftrue), fa = g_bit_leaf(g, e->iffalse);
        if (ta.ok && !ta.is_mask && fa.ok && !fa.is_mask) {
            /* BTERN (support): a ternary choosing between two bits, as a condition: the chosen bit is moved to
               PSW.6 (bmov, or bmovn for a negated bit), then jb / jnb PSW.6 */
            char *lf = g_newlab(g), *lj = g_newlab(g);
            g_cond(g, e->cond, lf, 0, NULL);
            g_emitf(g, "%s PSW.6, %s", ta.positive ? "bmov" : "bmovn", ta.addr);
            g_emitf(g, "jmpr cc_UC, %s", lj);
            g_label(g, lf);
            g_emitf(g, "%s PSW.6, %s", fa.positive ? "bmov" : "bmovn", fa.addr);
            g_label(g, lj);
            g_emitf(g, "%s PSW.6, %s", when ? "jb" : "jnb", lab);
            g->has_flags = 0;
            return;
        }
    }
    if (F.LTRUE && g_is_long(g, e) && !(nk(e, NK_BinaryOp) && cmp_op(e->op)) &&
        !(is_binop(e, "&") && F.LANDLO && nk(e->right, NK_Constant))) {
        Type *zt = g_etype(g, e);
        if (zt && strcmp(zt->kind, "int") == 0 && zt->size == 4) {
            /* LTRUE: a long other than a memory variable, used as a truth value (a computed long, a long
             * local or parameter, a long call result; a memory variable is LZTRUE above), tests all 32 bits:
             * the low word is copied to a scratch register and the high word ORed in, as for != 0 (LZOR).
             * Before, only the low word was tested (wrong code). */
            LVal p = g_lpair(g, e, -1);
            int t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, p.lo);
            g_emitf(g, "or r%d, r%d", t, p.hi);
            g_clobber(g, t);
            g_free(g, op_reg(t, 2));
            g_lfree(g, p);
            g_emitf(g, "jmpr %s, %s", when ? "cc_NE" : "cc_EQ", lab);
            return;
        }
    }
    b = g_bit_leaf(g, e);
    if (b.ok && !b.is_mask) {
        g_emitf(g, "%s %s, %s", (b.positive == when) ? "jb" : "jnb", b.addr, lab);
        return;
    }
    if (F.BFPTR && b.ok && b.is_mask && (nk(b.mask_expr, NK_ArrayRef) || nk(b.mask_expr, NK_ID)) && bfrp_under(e)) {
        char *addr = g_bit_addr(g, b);
        g_emitf(g, "%s %s, %s", (b.positive == when) ? "jb" : "jnb", addr, lab);
        return;
    }
    {
        char *cc = g_cond_leaf(g, e);
        g_emitf(g, "jmpr %s, %s", when ? cc : cc_inv(cc), lab);
    }
}

void g_leaf_jump(Gen *g, Node *e, const char *lab, int when) {
    leaf_body(g, e, lab, when);
    g_release_holds(g);
}

int g_bitchain(Gen *g, Node *e, int top, int flat) {
    int fl;
    BitLeaf a, b;
    const char *o1;
    if (!(F.BITCHAIN && is_bitop(e))) return -1;
    if (top && !flat && !is_bitop(e->left) && !is_bitop(e->right)) return -1;
    if (top && !chain_ok(g, e)) return -1;
    fl = bit_flag(e->op);
    if (is_bitop(e->left)) {
        int k = g_bitchain(g, e->left, 0, 0);
        b = g_bit_leaf(g, e->right);
        if (b.positive)
            g_emitf(g, "bcmp PSW.%d, %s", k, b.addr);
        else {
            g_emitf(g, "bmovn PSW.6, %s", b.addr);
            g_emitf(g, "bcmp PSW.%d, PSW.6", k);
        }
        return fl;
    }
    if (is_bitop(e->right)) {
        int k = g_bitchain(g, e->right, 0, 0);
        a = g_bit_leaf(g, e->left);
        if (!a.positive) cc_raise("BITCHAIN: negated left operand before an inner operation");
        g_emitf(g, "bcmp %s, PSW.%d", a.addr, k);
        return fl;
    }
    a = g_bit_leaf(g, e->left);
    b = g_bit_leaf(g, e->right);
    if (!a.positive) {
        g_emitf(g, "bmovn PSW.6, %s", a.addr);
        o1 = "PSW.6";
    } else o1 = a.addr;
    if (!b.positive) {
        if (!a.positive) cc_raise("BITCHAIN: both operands negated");
        g_emitf(g, "bmovn PSW.6, %s", b.addr);
        g_emitf(g, "bcmp %s, PSW.6", o1);
    } else g_emitf(g, "bcmp %s, %s", o1, b.addr);
    return fl;
}
