#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>

int zk_zero_reg(Gen *g);
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* BFBIT2 state: the last BFBIT write (its Gen, output line count after its store, container register) */
static Gen *bfw_g; static int bfw_n = -1, bfw_c = -1; static char bfw_line[48];

/* HUGELD: the previous segment byte read was extended to a word (movbz from its register) since: its register
 * is not avoided */
static int hugeld_extended(Gen *g) {
    char pat[16];
    int i;
    snprintf(pat, sizeof pat, ", rl%d", g->hugeld_r);
    for (i = g->hugeld_line; i < g->nout; i++) {
        const char *t = g->out[i];
        while (*t == ' ') t++;
        if (strncmp(t, "movbz ", 6) == 0 && strstr(t, pat)) return 1;
        /* HUGELDB: a conditional jump between the reads ends the hold */
        if (F.HUGELDB && (strncmp(t, "jmpr cc_", 8) == 0 || strncmp(t, "jmpa cc_", 8) == 0) &&
            strncmp(t + 5, "cc_UC", 5) != 0)
            return 1;
        /* a loop's end between the reads (its backward jump) ends the hold */
        if (F.HUGELDC && (strncmp(t, "jmpr cc_", 8) == 0 || strncmp(t, "jmpa cc_", 8) == 0) && strchr(t, ',')) {
            const char *lab = strchr(t, ',') + 1;
            char want_lab[48];
            int j;
            while (*lab == ' ') lab++;
            snprintf(want_lab, sizeof want_lab, "%s:", lab);
            for (j = 0; j < i; j++) {
                const char *u = g->out[j];
                while (*u == ' ') u++;
                if (strcmp(u, want_lab) == 0) return 1;
            }
        }
    }
    return 0;
}


static int long_const(Node *e) {
    int v = 0;
    const char *s;
    if (!nk(e, NK_Constant) || !e->const_type || strcmp(e->const_type, "int") != 0) return 0;
    s = e->value ? e->value : "";
    for (; *s; s++)
        if (*s == 'l' || *s == 'L') return 1;
    if (!cval(e, &v)) return 0;
    return (unsigned)v > 0xFFFF;
}

static int ends_u_after_l(const char *s) {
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

Type *g_etype(Gen *g, Node *e) {
    if (!e) cc_raise("etype null");
    if (nk(e, NK_ID)) return g_lookup(g, e->name)->ty;
    if (nk(e, NK_Constant)) {
        if (long_const(e))
            return type_new("int", 4, !ends_u_after_l(e->value));
        if (F.HEXU) {
            const char *s = e->value ? e->value : "";
            int v = 0;
            char low[64];
            size_t n = strlen(s), i;
            if (n >= sizeof low) n = sizeof low - 1;
            for (i = 0; i < n; i++) low[i] = (char)tolower((unsigned char)s[i]);
            low[n] = 0;
            if (ends_u_after_l(e->value) ||
                (strncmp(low, "0x", 2) == 0 && cval(e, &v) && ((v & 0xFFFF) > 0x7FFF)))
                return type_new("int", 2, 0);
        }
        return type_new("int", 2, 1);
    }
    if (nk(e, NK_BinaryOp)) {
        Type *lt = g_etype(g, e->left);
        Type *rt = g_etype(g, e->right);
        int sz;
        if (ty_is_ptr(lt) && lt->is_far) return lt;
        if (F.HUGEMEM && ty_is_ptr(lt) && lt->is_huge && e->op && (e->op[0] == '+' || e->op[0] == '-')) {
            if (e->op[0] == '-' && !e->op[1] && ty_is_ptr(rt) && rt->is_huge) {
                if (lt->base && lt->base->size > 1)
                    cc_raise("huge pointer difference with element size > 1");
                return type_new("int", 4, 1);
            }
            return lt;
        }
        if (ty_is_ptr(lt) || (lt->kind[0] && strcmp(lt->kind, "array") == 0))
            return type_ptr(lt->base, 0, 0);
        if (ty_is_ptr(rt)) return rt;
        if (cmp_op(e->op) || (e->op && (!strcmp(e->op, "&&") || !strcmp(e->op, "||"))))
            return type_new("int", 2, 1);
        sz = lt->size > rt->size ? lt->size : rt->size;
        if (sz < 2) sz = 2;
        return type_new("int", sz,
                        !((lt->size >= sz && !lt->sign) || (rt->size >= sz && !rt->sign)));
    }
    if (nk(e, NK_ArrayRef)) {
        Type *t = g_etype(g, e->name_n);
        if (!t || !t->base) cc_raise("etype array");
        return t->base;
    }
    if (nk(e, NK_Assignment)) return g_etype(g, e->lvalue);
    if (nk(e, NK_UnaryOp)) {
        if (e->op && strcmp(e->op, "*") == 0) {
            Type *t = g_etype(g, e->expr);
            if (!t || !t->base) cc_raise("etype deref");
            return t->base;
        }
        if (e->op && strcmp(e->op, "!") == 0) return type_new("int", 2, 1);
        if (e->op && strcmp(e->op, "&") == 0 && F.ADDRT)
            return type_ptr(g_etype(g, e->expr), 0, 0);
        return g_etype(g, e->expr);
    }
    if (nk(e, NK_Cast)) return cc_type(e->to_type, g->typedefs);
    if (nk(e, NK_TernaryOp)) {
        Type *a = g_etype(g, e->iftrue);
        Type *b = g_etype(g, e->iffalse);
        return a->size >= b->size ? a : b;
    }
    if (nk(e, NK_FuncCall)) {
        Node *nm = e->name_n;
        Var *v;
        if (nk(nm, NK_ID) && nm->name && (!strcmp(nm->name, "_bfrp") || !strcmp(nm->name, "_bfr")))
            return type_new("int", 2, 0);   /* the bit-field read intrinsics (BFPTR) are unsigned words */
        if (!nk(nm, NK_ID)) {
            /* NCALLI: a call through a near code address cast to a function pointer type */
            Node *ce = (nk(nm, NK_UnaryOp) && nm->op && strcmp(nm->op, "*") == 0) ? nm->expr : nm;
            if (nk(ce, NK_Cast)) {
                Type *ft = cc_type(ce->to_type, g->typedefs);
                if (ft && strcmp(ft->kind, "fptr") == 0 && ft->base) return ft->base;
            }
            cc_raise("etype call");
        }
        if (strcmp(nm->name, "_prior") == 0) return type_new("int", 2, 0);
        if (strcmp(nm->name, "_rol") == 0 || strcmp(nm->name, "_ror") == 0) return type_new("int", 2, 0);
        if (strcmp(nm->name, "_mkhp") == 0) return type_ptr(type_new("void", 1, 0), 0, 1);
        if (strcmp(nm->name, "_sof") == 0 || strcmp(nm->name, "_seg") == 0) return type_new("int", 2, 0);
        v = g_lookup(g, nm->name);
        if (v->ty && strcmp(v->ty->kind, "fptr") == 0) return type_new("void", 0, 0);
        return v->ty;
    }
    cc_raise("etype %s", nk_name(e->kind));
    return NULL;
}

static char *imm_sym(Node *e) {
    if (nk(e, NK_Constant) && e->value) return e->value;
    if (is_unop(e, "-") && e->expr && nk(e->expr, NK_Constant) && e->expr->value)
        return cc_strf("-%s", e->expr->value);
    return NULL;
}

static int fpage_of(const Op *o);
char *g_src_text(Gen *g, Op src, int size, int short_, int mov) {
    (void)g;
    if (strcmp(src.kind, "imm") == 0) {
        int v = src.val;
        int lim = mov ? 15 : 7;
        if (short_ && 0 <= v && v <= lim) return cc_strf("#%d", v);
        return size == 1 ? cc_h8(v) : cc_h16(v);
    }
    if (strcmp(src.kind, "reg") == 0) return cc_rname(src.val, size);
    if (strcmp(src.kind, "mem") == 0) {
        /* FRAMEMEM: a frame slot keeps its frame address (rewritten to [r0+#n]) */
        if (F.FRAMEMEM && src.val >= 0x10000 && src.val < 0x20000 && fpage_of(&src) < 0)
            return cc_strf("[0x%05X]", src.val & 0x1FFFF);
        return cc_strf("[0x%04X]", src.val & 0xFFFF);
    }
    if (strcmp(src.kind, "ind") == 0 && src.val < 4 && !src.disp) return cc_strf("[r%d]", src.val);
    cc_raise("src_text %s", src.kind);
    return NULL;
}

static void set_req(Gen *g, Op op) {
    g->has_req_op = 1;
    g->req_op = op;
    if (strcmp(op.kind, "mem") == 0 && op.ty && op.ty->is_const) {
        g->has_req_class = 1;
        snprintf(g->req_class, sizeof g->req_class, "rom");
    } else if (strcmp(op.kind, "imm") == 0) {
        g->has_req_class = 1;
        snprintf(g->req_class, sizeof g->req_class, "const");
    } else {
        g->has_req_class = 0;
    }
}
static void clear_req(Gen *g) {
    g->has_req_class = 0;
    g->has_req_op = 0;
}

void g_to_reg(Gen *g, Op op, int r, int size, int zo) {
    if (F.BYTEWID && strcmp(op.kind, "reg") == 0 && op.val == r && size == 2 && op.size == 1 && r < 8) {
        /* BYTEWID: a byte value already in the low half of the word destination is extended in place */
        g_emitf(g, "%s r%d, rl%d", op.sign ? "movbs" : "movbz", r, r);
        g_clobber(g, r);
        return;
    }
    if (strcmp(op.kind, "reg") == 0 && op.val == r) return;
    if (F.BYTE8 && size == 1 && r >= 8 && reg_has(g, r) &&
        strcmp(op.kind, "imm") != 0 && strcmp(op.kind, "reg") != 0) {
        int t = g_to_some_reg(g, op, 1, 0);
        g_emitf(g, "mov r%d, r%d", r, t);
        g_free(g, op_reg(t, 1));
        return;
    }
    if (F.BYTE8 && size == 1 && r >= 8 && reg_has(g, r) &&
        (strcmp(op.kind, "imm") == 0 || strcmp(op.kind, "reg") == 0)) {
        int prev;
        if (strcmp(op.kind, "imm") == 0) {
            int b = op.val & 0xFF;
            if (b > 15) g_emitf(g, "mov r%d, #0x%04X", r, b);
            else g_emitf(g, "mov r%d, #%d", r, b);
        } else {
            g_emitf(g, "mov r%d, r%d", r, op.val);
        }
        prev = -1;
        for (;;) {
            int r2 = cache_iter(g, prev);
            Cache *c;
            Var *hv;
            if (r2 < 0) break;
            prev = r2;
            c = cache_get(g, r2);
            if (!c || strcmp(c->kind, "rv8") != 0) continue;
            hv = map_get(&g->vars, c->name);
            if (hv && hv->has_reg && hv->reg == r && reg_has(g, r)) cache_del(g, r2);
        }
        return;
    }
    if (zo && strcmp(op.kind, "imm") == 0 && size == 1 && ((op.val & 0xFF) == 0 || (op.val & 0xFF) == 0xFF)) {
        g_emitf(g, "movb %s, [0x%04X]", cc_rname(r, 1), (op.val & 0xFF) == 0 ? 0xFF1C : 0xFF1E);
        g_clobber(g, r);
        return;
    }
    if (zo && strcmp(op.kind, "imm") == 0 && size == 2 &&
        ((op.val & 0xFFFF) == 0 || (op.val & 0xFFFF) == 0xFFFF) &&
        !(F.ZOSAVED && (op.val & 0xFFFF) == 0 && r >= 6 && r <= 9)) {
        g_emitf(g, "mov %s, [0x%04X]", cc_rname(r, 2), (op.val & 0xFFFF) == 0 ? 0xFF1C : 0xFF1E);
        g_clobber(g, r);
        return;
    }
    if (strcmp(op.kind, "imm") == 0) {
        int cr = g_find_cached(g, "const", 1, op.val & 0xFFFF, NULL, size, op.sym);
        if (cr >= 0 && cr != r && !(F.IMMEDIATE_ZERO_INTO_R4 && cr == 10 && r == 4 && (op.val & 0xFFFF) == 0))
            g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", cc_rname(r, size), cc_rname(cr, size));
        else
            g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", cc_rname(r, size), g_src_text(g, op, size, 1, 1));
        g_clobber(g, r);
        cache_put_const(g, r, op.val & 0xFFFF, size, op.sym, op.sym != NULL, g->stmt_no);
        return;
    }
    if (strcmp(op.kind, "mem") == 0) {
        char mt[16];
        if (F.FRAMEMEM && op.val >= 0x10000 && op.val < 0x20000 && fpage_of(&op) < 0)
            snprintf(mt, sizeof mt, "[0x%05X]", op.val & 0x1FFFF);
        else
            snprintf(mt, sizeof mt, "[0x%04X]", op.val & 0xFFFF);
        if (size == 2 && op.size == 1)
            g_emitf(g, "%s %s, %s", op.sign ? "movbs" : "movbz", cc_rname(r, 2), mt);
        else
            g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", cc_rname(r, size), mt);
        g_clobber(g, r);
        g->has_flags = 1;
        g->flags_reg = r;
        if (op.sym && !(op.ty && op.ty->is_vol) && op.size == size)
            g_setdesc(g, r, op.sym, size, (op.ty && op.ty->is_const) ? "rom" : "ld", NULL);
        else if (F.VOLLDB && op.ty && op.ty->is_vol && size == op.size && op.size == 1 &&
                 op.val >= 0x8000 && op.val < 0xC000)
            g_setdesc(g, r, "@vld", size, "ld", NULL);
        else if (F.DESCRIBE_VOLATILE_EXTERNAL_READS && op.sym && op.ty && op.ty->is_vol && size == op.size && op.size == 2 &&
                 op.val >= 0xCE00 && op.val < 0xE000 && g_read_after(g, op.sym)) {
            g_setdesc(g, r, "@vol", size, "ld", NULL);
            g->vol_of_on[r] = 1; g->vol_of_addr[r] = op.val; g->vol_of_line[r] = g->nout;
        }
        return;
    }
    if (strcmp(op.kind, "reg") == 0) {
        if (size == 1 && op.val >= 8) {
            g_emitf(g, "mov %s, %s", cc_rname(r, 2), cc_rname(op.val, 2));
            g_clobber(g, r);
            return;
        }
        if (size == 2 && op.size == 1 && op.val >= 8 && F.R8NARROW) {
            unsigned av = 0;
            int q, t;
            for (q = 0; q < 8; q++) if (g_protected(g, q, 1)) av |= 1u << q;
            t = r < 8 ? r : g_alloc(g, 2, av, 1);
            g_emitf(g, "mov %s, %s", cc_rname(t, 2), cc_rname(op.val, 2));
            g_clobber(g, t);
            g_emitf(g, "%s %s, %s", op.sign ? "movbs" : "movbz", cc_rname(r, 2), cc_rname(t, 1));
            if (t != r) g_free(g, op_reg(t, 2));
        } else if (size == 2 && op.size == 1) {
            g_emitf(g, "%s %s, %s", op.sign ? "movbs" : "movbz", cc_rname(r, 2), cc_rname(op.val, 1));
        } else {
            g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", cc_rname(r, size), cc_rname(op.val, size));
        }
        g_clobber(g, r);
        if (cache_get(g, op.val)) cache_copy(g, r, op.val);
        return;
    }
    cc_raise("to_reg");
}

static int crv_word(char c) { return isalnum((unsigned char)c) || c == '_'; }

/* A later byte use of the word register is not the call-result register once a line
   names r4, contains a call, or is a label. */
static int crv_line_blocks(const char *x) {
    int i, n;
    if (!x) return 1;
    if (strstr(x, "calls")) return 1;
    n = (int)strlen(x);
    if (n >= 2 && x[n - 1] == ':' && crv_word(x[n - 2])) return 1;
    for (i = 0; i < n; i++) {
        const char *p;
        if (!crv_word(x[i])) continue;
        if (i > 0 && crv_word(x[i - 1])) continue;
        p = x + i;
        if (*p == 'r') p++;
        if (*p == 'l' || *p == 'h') p++;
        if (*p != '4') continue;
        p++;
        if (*p && crv_word(*p)) continue;
        return 1;
    }
    return 0;
}

int g_to_some_reg(Gen *g, Op op, int size, int zo) {
    int cr, r;
    if (strcmp(op.kind, "reg") == 0 && !(size == 1 && op.val >= 8)) return op.val;
    if (F.CRVB && g->has_crv && strcmp(op.kind, "reg") == 0 && size == 1 && op.val == g->crv_reg &&
        !busy_has(g, g->crv_from)) {
        int i, bad = 0;
        for (i = g->crv_line; i < g->nout; i++) {
            const char *t = g->out[i];
            if (crv_line_blocks(t)) bad = 1;
            /* CRVBJ: nor across a jump (a test of the value's flags) */
            while (F.CRVBJ && (*t == ' ' || *t == '\t')) t++;
            if (F.CRVBJ && (strncmp(t, "jmp", 3) == 0 || strncmp(t, "jb", 2) == 0 || strncmp(t, "jnb", 3) == 0))
                bad = 1;
        }
        if (!bad) {
            g->has_crv = 0;
            busy_add(g, g->crv_from);
            return g->crv_from;
        }
    }
    set_req(g, op);
    if (strcmp(op.kind, "imm") == 0) {
        cr = g_find_cached(g, "const", 1, op.val & 0xFFFF, NULL, size, op.sym);
        /* ZEROKEEP: a byte 0 is taken from a scratch register that an earlier "mov rX, #0" or
         * "movb rlX, #0" set to 0 and that nothing has written since (069 f_45D28 0x4615C) */
        if (cr < 0 && F.ZEROKEEP && size == 1 && (op.val & 0xFF) == 0)
            cr = zk_zero_reg(g);
        if (cr >= 0) {
            busy_add(g, cr);
            return cr; /* req_class and req_op stay set */
        }
    }
    r = g_alloc(g, size, 0, 1);
    clear_req(g);
    g_to_reg(g, op, r, size, zo);
    return r;
}

int g_to_owned_reg(Gen *g, Op op, int size, int want, int zo) {
    int r;
    if (F.CALLRV && strcmp(op.kind, "reg") == 0 && op.callres == 1 && want >= 0 &&
        reg_has(g, want) && want != op.val && !(busy_has(g, want) && !reg_has(g, want)) &&
        g->has_cur_rv_target && g->cur_rv_target == want && !g->asgval) {
        busy_add(g, want);
        g_to_reg(g, op, want, size, zo);
        g_free(g, op);
        return want;
    }
    if (strcmp(op.kind, "reg") == 0 && !reg_has(g, op.val) && !(F.KCMPANY && want >= 6 && reg_has(g, want) && g_protected(g, op.val, size))) return op.val;
    if (strcmp(op.kind, "reg") == 0 && want >= 0 && op.val == want) return op.val;
    if (strcmp(op.kind, "reg") == 0 && op.last && !(size == 1 && op.val >= 8) && want < 0) return op.val;
    if (want >= 0 && (!busy_has(g, want) || reg_has(g, want)) &&
        !(F.ASGSCR && reg_has(g, want) && g->asgval && size == 2 && strcmp(op.kind, "mem") == 0)) {
        r = want;
        busy_add(g, r);
    } else {
        if (F.VOLRRD && strcmp(op.kind, "mem") == 0) {
            g->has_req_op = 1;
            g->req_op = op;
        }
        r = g_alloc(g, size, 0, 1);
        if (F.VOLRRD && strcmp(op.kind, "mem") == 0) g->has_req_op = 0;
    }
    g_to_reg(g, op, r, size, zo);
    if (strcmp(op.kind, "reg") == 0 && !reg_has(g, op.val) && op.val != r) g_free(g, op);
    return r;
}

static Node *scaled_keep[128];
static int nscaled;
static char hp_name[96];
static unsigned hp_lo_id, hp_hi_id;
static Gen *hp_owner;

static int is_scaled(Node *e) {
    int i;
    for (i = 0; i < nscaled; i++) if (scaled_keep[i] == e) return 1;
    return 0;
}
static void mark_scaled(Node *e) {
    if (is_scaled(e)) return;
    if (nscaled >= 128) cc_raise("too many scaled nodes");
    scaled_keep[nscaled++] = e;
}
static int bit_length(unsigned v) {
    int n = 0;
    while (v) { v >>= 1; n++; }
    return n;
}
static int busy_tmp_has(Gen *g, int r) { return busy_has(g, r) && !reg_has(g, r); }
static unsigned rbit(int r) { return (r >= 0 && r < 16) ? (1u << r) : 0; }
static int param_reg(int r) { return r >= 12 && r <= 15; }
static int ty_ptr_or_arr(const Type *t) {
    return t && (ty_is_ptr(t) || strcmp(t->kind, "array") == 0);
}
static int base_sz(const Type *t) {
    if (!t || !t->base || !t->base->size) return 1;
    if (strcmp(t->base->kind, "array") == 0 && t->base->nbytes) return t->base->nbytes;    /* a row of an array */
    return t->base->size;
}
static Op regty(int r, int size, int sign, Type *ty) {
    Op o = op_reg(r, size);
    o.sign = sign;
    o.ty = ty;
    return o;
}
/* Page register is not freed with the operand, so it is not stored in seg (>= 0). */
static void set_page_reg(Op *o, int r) { o->seg = -r - 2; }
static int page_reg_of(const Op *o) { return o->seg <= -2 ? -o->seg - 2 : -1; }
static void set_fpage(Op *o, int pg) { o->callres = 2; o->sign = pg; }
static int fpage_of(const Op *o) { return o->callres == 2 ? o->sign : -1; }
static void set_flags(Gen *g, int r) { g->has_flags = 1; g->flags_reg = r; }
static void clr_flags(Gen *g) { g->has_flags = 0; }
static int rv_target_is(Gen *g, int want) {
    return want >= 0 && g->has_cur_rv_target && g->cur_rv_target == want;
}
static int rv_assign_is(Gen *g, int want) {
    if (want < 0 || !g->cur_rv_assign) return 0;
    if ((intptr_t)g->cur_rv_assign == (intptr_t)want) return 1;
    return rv_target_is(g, want);
}
static int ends_with(const char *s, const char *suf) {
    size_t n, m;
    if (!s || !suf) return 0;
    n = strlen(s);
    m = strlen(suf);
    return n >= m && strcmp(s + n - m, suf) == 0;
}
static int b8var(Gen *g, Node *e) {
    Var *v;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 1 && v->reg >= 8;
}
static int regonly(Gen *g, Node *e) {
    if (!e) return 0;
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && !ty_is_ptr(v->ty);
    }
    if (is_unop(e, "~")) return regonly(g, e->expr);
    if (nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "&") || !strcmp(e->op, "|") || !strcmp(e->op, "^")))
        return regonly(g, e->left) && regonly(g, e->right);
    return 0;
}
static int maskleaf(Gen *g, Node *e) {
    int c = 0;
    Var *v;
    while (nk(e, NK_Cast)) e = e->expr;
    if (!(is_binop(e, "&") && nk(e->left, NK_ID) && cval(e->right, &c))) return 0;
    v = g_lookup(g, e->left->name);
    return v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->size == 2 && v->ty->is_vol &&
           !v->has_page && !v->frame;
}
static int idxside(Node *e) {
    int c = 0;
    return e && finder_any(e, NK_ArrayRef) && !finder_any(e, NK_FuncCall) && !cval(e, &c);
}
static int reads_mem(Gen *g, Node *e) {
    NVec v;
    int i;
    if (!e) return 0;
    if (finder_any(e, NK_ArrayRef) || finder_any(e, NK_FuncCall)) return 1;
    nvec_init(&v);
    finder_collect(e, NK_UnaryOp, &v);
    for (i = 0; i < v.n; i++)
        if (v.p[i]->op && strcmp(v.p[i]->op, "*") == 0) return 1;
    nvec_init(&v);
    finder_collect(e, NK_ID, &v);
    for (i = 0; i < v.n; i++) {
        Var *vr = NULL;
        volatile int raised = 0;
        CC_TRY(jf) { vr = g_lookup(g, v.p[i]->name); }
        CC_CATCH(jf) { raised = 1; vr = NULL; }
        CC_END;
        if (raised || !vr || !vr->ty) continue;
        if (strcmp(vr->where, "mem") == 0 && strcmp(vr->ty->kind, "array") != 0) {
            if (F.ARRFR && (vr->frame || strs_has(&g->ovf_homes, v.p[i]->name))) continue;
            return 1;
        }
    }
    return 0;
}
static Type *etype_or_null(Gen *g, Node *e) {
    Type *t = NULL;
    volatile int raised = 0;
    CC_TRY(jf) { t = g_etype(g, e); }
    CC_CATCH(jf) { raised = 1; t = NULL; }
    CC_END;
    if (raised) return NULL;
    return t;
}
static Node *strip_cast(Node *e) {
    while (nk(e, NK_Cast)) e = e->expr;
    return e;
}
static Node *strip_wcast(Gen *g, Node *e) {
    while (nk(e, NK_Cast) && cc_type(e->to_type, g->typedefs)->size == 2) e = e->expr;
    return e;
}
static unsigned pd_mask(Gen *g) {
    unsigned m = 0;
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0 &&
            (!strcmp(c->name, "@pdiv") || !strcmp(c->name, "@pdsub") || !strcmp(c->name, "@pdq")))
            m |= rbit(r);
    }
    return m;
}
static unsigned huge_pair_mask(Gen *g) {
    unsigned m = 0;
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0 && (ends_with(c->name, "#hlo") || ends_with(c->name, "#hhi")))
            m |= rbit(r);
    }
    return m;
}
static int has_fr(Gen *g, unsigned avoid, unsigned pd) {
    int i;
    for (i = 0; i < SCRATCH_N; i++) {
        int x = SCRATCH[i];
        if (x < 6 && !busy_has(g, x) && !(avoid & rbit(x)) && !(pd & rbit(x))) return 1;
    }
    return 0;
}
static void copy_rname(char *dst, size_t n, int r, int size) {
    snprintf(dst, n, "%s", cc_rname(r, size));
}
static Op ext_mem(Gen *g, Op m) {
    int r = g_alloc(g, 2, 0, 1);
    char rn[16];
    copy_rname(rn, sizeof rn, r, 2);
    g_emitf(g, "%s %s, [0x%04X]", m.sign ? "movbs" : "movbz", rn, m.val & 0xFFFF);
    return op_reg(r, 2);
}
static int class_push(Gen *g, const char *cls, char *saved, size_t n) {
    int had = g->has_req_class;
    snprintf(saved, n, "%s", g->req_class);
    g->has_req_class = 1;
    snprintf(g->req_class, sizeof g->req_class, "%s", cls);
    return had;
}
static void class_pop(Gen *g, int had, const char *saved) {
    g->has_req_class = had;
    if (had) snprintf(g->req_class, sizeof g->req_class, "%s", saved);
}
static void addr_imm_add(Gen *g, int addr, char *name, int has_pg, int pg) {
    if (g->naddr_imm >= g->cap_addr_imm) {
        int ncap = g->cap_addr_imm ? g->cap_addr_imm * 2 : 8;
        AddrImm *p = realloc(g->addr_imm, (size_t)ncap * sizeof(AddrImm));
        if (!p) cc_raise("out of memory");
        g->addr_imm = p;
        g->cap_addr_imm = ncap;
    }
    g->addr_imm[g->naddr_imm].val = addr;
    g->addr_imm[g->naddr_imm].nm = name;
    g->addr_imm[g->naddr_imm].has_pg = has_pg;
    g->addr_imm[g->naddr_imm].pg = pg;
    g->naddr_imm++;
}
static int stored_reg(Gen *g, int *r) {
    const char *p;
    int n = 0;
    if (g->nout <= 0) return 0;
    p = g->out[g->nout - 1];
    while (*p == ' ' || *p == '\t') p++;
    if (!strncmp(p, "movb ", 5)) p += 5;
    else if (!strncmp(p, "mov ", 4)) p += 4;
    else return 0;
    if (*p != '[') return 0;
    while (*p && *p != ']') p++;
    if (*p != ']') return 0;
    p++;
    if (strncmp(p, ", r", 3) != 0) return 0;
    p += 3;
    if (*p == 'h') return 0;
    if (*p == 'l') p++;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) n = n * 10 + (*p++ - '0');
    while (*p == ' ' || *p == '\t') p++;
    if (*p) return 0;
    *r = n;
    return 1;
}

/* WIPST4: widening rl5 right after a word store from r4 (r4 now holds the stored variable) widens in place */
static int wip_st4(Gen *g, Op op) {
    Cache *c;
    const char *p;
    if (!F.WIPST4 || strcmp(op.kind, "reg") != 0 || op.val != 5 || busy_has(g, 4) || !g->nout) return 0;
    p = g->out[g->nout - 1]; while (*p == 32 || *p == 9) p++;
    if (strncmp(p, "mov [0x", 7) != 0 || !strstr(p, "], r4")) return 0;
    c = cache_get(g, 4);
    return c && strcmp(c->kind, "var") == 0 && c->how_set && !strcmp(c->how, "st");
}
Op g_widen(Gen *g, Op op, int size, int want) {
    int r, sg;
    unsigned avoid = 0;
    char a[16], b[16];
    Op o;
    if (op.size >= size) return op;
    sg = op.sign;
    g_free(g, op);
    if (want >= 0 && (reg_has(g, want) || (g->has_cur_rv_target && want == g->cur_rv_target)) && !busy_tmp_has(g, want) && op.val < 8) {
        r = want;
        busy_add(g, r);
    } else if (F.WIDARG8 && strcmp(op.kind, "reg") == 0 && op.val >= 8 && g->has_arg_want && param_reg(g->arg_want) &&
               !busy_has(g, g->arg_want) && !busy_tmp_has(g, g->arg_want) && (want < 0 || want == g->arg_want)) {
        /* WIDARG8: a byte held in R8-R15 (no byte half) widened into an argument register is copied to a
         * scratch register first, then extended straight into the argument register */
        int t = g_alloc(g, 1, 0, 1);
        char ta[16], tb[16];
        copy_rname(ta, sizeof ta, t, 2);
        copy_rname(tb, sizeof tb, op.val, 2);
        g_emitf(g, "mov %s, %s", ta, tb);
        g_clobber(g, t);
        g_free(g, op_reg(t, 1));
        busy_add(g, g->arg_want);
        g_emitf(g, "%s r%d, %s", sg ? "movbs" : "movbz", g->arg_want, cc_rname(t, 1));
        g_clobber(g, g->arg_want);
        set_flags(g, g->arg_want);
        o = op_reg(g->arg_want, 2);
        o.sign = sg;
        return o;
    } else if ((g->widen_in_place || wip_st4(g, op)) && strcmp(op.kind, "reg") == 0 && op.val < 8 && !reg_has(g, op.val)) {
        r = op.val;
        busy_add(g, r);
    } else {
        unsigned pd;
        if (F.R14C && g->last_ind_on && strcmp(op.kind, "reg") == 0 && g->last_ind_r == op.val &&
            g->last_ind_line == g->nout) {
            Cache *c = cache_get(g, g->last_ind_a);
            if ((c && strcmp(c->kind, "var") == 0) || g_mdl_live(g, g->last_ind_a)) {
                avoid |= rbit(g->last_ind_a);
                if (F.AVOID_RECENT_EXTP_REGISTERS && g->nout >= 2) {
                    int k;
                    for (k = g->nout - 1; k >= g->nout - 3 && k >= 0; k--) {
                        const char *t = g->out[k]; while (*t == ' ') t++;
                        if (!strncmp(t, "extp r", 6) && t[6] >= '0' && t[6] <= '7' && t[7] == ',') {
                            avoid |= rbit(t[6] - '0');
                            break;
                        }
                    }
                }
            }
        }
        if (F.MDL_PROT && g->has_mdl && g_mdl_live(g, g->mdl_r) &&
            !(F.MDLWORD && strcmp(op.kind, "reg") == 0 && op.val == g->mdl_r))
            avoid |= rbit(g->mdl_r);
        pd = pd_mask(g);
        if (pd && has_fr(g, avoid, pd)) avoid |= pd;
        else if (pd) avoid = 0;
        if (F.HUGEPAIR) avoid |= huge_pair_mask(g);
        if (F.WIDPROT) {
            unsigned wp = 0;
            int rr;
            for (rr = 0; rr < 16; rr++) {
                Cache *c = cache_get(g, rr);
                if (c && strcmp(c->kind, "var") == 0 && !c->key_int && c->size == 2 &&
                    g_protected(g, rr, 2)) {
                    Var *gv = map_get(g->globals, c->name);
                    if (!gv) gv = map_get(&g->vars, c->name);
                    if ((gv && !(gv->has_addr && gv->addr >= 0xFD00 && gv->addr < 0xFE00)) || (F.CACHE_FAR_INDEX_PAGES && !strcmp(c->name, "@fhi")))
                        wp |= rbit(rr);
                }
            }
            if (wp && has_fr(g, avoid, wp)) avoid |= wp;
        }
        r = g_alloc(g, 2, avoid, 0);
    }
    if (op.val >= 8) {
        copy_rname(a, sizeof a, r, 2);
        copy_rname(b, sizeof b, op.val, 2);
        g_emitf(g, "mov %s, %s", a, b);
        op = op_reg(r, 1);
        op.sign = sg;
    }
    copy_rname(a, sizeof a, r, 2);
    copy_rname(b, sizeof b, op.val, 1);
    g_emitf(g, "%s %s, %s", op.sign ? "movbs" : "movbz", a, b);
    set_flags(g, r);
    o = op_reg(r, 2);
    o.sign = op.sign;
    return o;
}
static int alu_ind(Gen *g, Node *e, int size, Op *out);
/* a call that is not an intrinsic (`_name`: _sof, _rol, ... are expanded inline) */
int real_call(Node *e) {
    NVec v;
    int i;
    nvec_init(&v);
    finder_collect(e, NK_FuncCall, &v);
    for (i = 0; i < v.n; i++) {
        Node *c = v.p[i];
        if (!(nk(c->name_n, NK_ID) && c->name_n->name && c->name_n->name[0] == '_')) return 1;
    }
    return 0;
}

/* MULDIVMDL: a word product left in MDL by mul/mulu and read back into its
   destination can be divided without writing that register back to MDL, and
   the read-back itself is dead when nothing between it and the divide reads
   the destination (0110C6 f_2554A: mul r4, r5; mov r5, [0x00AC]; div r5). */
static int mdl_holds_reg(Gen *g, int r) {
    int i, rb = -1;
    char pat[32];
    if (r < 0 || r > 15) return 0;
    snprintf(pat, sizeof pat, "mov r%d, [0xFE0E]", r);
    for (i = g->nout - 1; i >= 0; i--) {
        const char *t = g->out[i];
        while (*t == ' ' || *t == '	') t++;
        if (*t == '_' || strchr(t, ':') == t + strcspn(t, ":")) {
            /* labels end the straight-line region */
            if (strchr(t, ':')) return 0;
        }
        if (!strcmp(t, pat)) { rb = i; break; }
        if (strstr(t, "FE0E") || strstr(t, "FE0C") || strstr(t, "MDL") || strstr(t, "MDH") ||
            strstr(t, "calls") || strstr(t, "call ") || !strncmp(t, "div", 3) || strstr(t, " div"))
            return 0;
        if (i < g->nout - 12) return 0;
    }
    if (rb < 1) return 0;
    {
        const char *prev = g->out[rb - 1];
        while (*prev == ' ' || *prev == '	') prev++;
        if (strncmp(prev, "mul ", 4) && strncmp(prev, "mulu ", 5)) return 0;
    }
    /* The dividend register must still hold the product. Any later mention
       means it may have been overwritten, so MDL is not known to match it. */
    {
        int j;
        char rr[8], rl[8], rh[8];
        snprintf(rr, sizeof rr, "r%d", r);
        snprintf(rl, sizeof rl, "rl%d", r);
        snprintf(rh, sizeof rh, "rh%d", r);
        for (j = rb + 1; j < g->nout; j++) {
            const char *t = g->out[j];
            if (strstr(t, rl) || strstr(t, rh) || strstr(t, rr))
                return 0;
        }
    }
    /* drop the read-back when r is not read afterwards */
    {
        int used = 0, j;
        char rr[8];
        snprintf(rr, sizeof rr, "r%d", r);
        for (j = rb + 1; j < g->nout; j++) {
            const char *t = g->out[j];
            const char *p = t;
            while ((p = strstr(p, rr))) {
                char after = p[strlen(rr)];
                char before = p == t ? ' ' : p[-1];
                if ((before < '0' || before > '9') && (after < '0' || after > '9') &&
                    !((before >= 'a' && before <= 'z')) && after != 'l' && after != 'h') {
                    /* destination of a mov into r is a write, still treat as use if it is a source later */
                    used = 1;
                }
                p += strlen(rr);
            }
        }
        if (!used) {
            memmove(&g->out[rb], &g->out[rb + 1], (size_t)(g->nout - rb - 1) * sizeof(char *));
            g->nout--;
        }
    }
    return 1;
}

void g_alu(Gen *g, const char *op, Op dst, Op src, int size, int sign) {
    char dn[16];
    const char *mn = NULL;
    if (!op) cc_raise("alu");
    copy_rname(dn, sizeof dn, dst.val, size);
    if (!strcmp(op, ">>") || !strcmp(op, "<<")) {
        mn = !strcmp(op, "<<") ? "shl" : (sign ? "ashr" : "shr");
        if (strcmp(src.kind, "imm") == 0)
            g_emitf(g, "%s %s, #%d", mn, dn, src.val);
        else {
            if (strcmp(src.kind, "reg") != 0) {
                int r2 = g_alloc(g, 2, 0, 1);
                g_to_reg(g, src, r2, 2, 0);
                src = op_reg(r2, 2);
            }
            g_emitf(g, "%s %s, r%d", mn, dn, src.val);
        }
    } else if (!strcmp(op, "*") && strcmp(src.kind, "imm") == 0 && src.val > 1 &&
               (src.val & (src.val - 1)) == 0) {
        g_emitf(g, "shl %s, #%d", dn, bit_length((unsigned)src.val) - 1);
    } else if (!strcmp(op, "*")) {
        if (F.MULKR && strcmp(src.kind, "imm") == 0) {
            int kc = g_find_cached(g, "const", 1, src.val & 0xFFFF, NULL, 2, src.sym);
            if (kc >= 0 && kc != dst.val && !busy_has(g, kc)) {
                busy_add(g, kc);
                src = op_reg(kc, 2);
            }
        }
        if (strcmp(src.kind, "reg") != 0) {
            int r2 = g_alloc(g, 2, 0, 1);
            g_to_reg(g, src, r2, 2, 0);
            src = op_reg(r2, 2);
        }
        g_emitf(g, "%s %s, r%d", sign ? "mul" : "mulu", dn, src.val);
        g_emitf(g, "mov %s, [0xFE0E]", dn);
        g->has_mdl = 1;
        g->mdl_r = dst.val;
        g->mdl_line = g->nout;
        g->mdl_stmt = g->stmt_no;
        g->mdl_is_div = 0;
        g_free(g, src);
    } else if (!strcmp(op, "/") || !strcmp(op, "%")) {
        int reused = 0;
        if (strcmp(src.kind, "imm") == 0 && F.DIVK && g->has_div_k &&
            g->div_k_v == (src.val & 0xFFFF) && !busy_has(g, g->div_k_r) &&
            (g->stmt_no == g->div_k_stmt + 1 || (F.DIVMPROT && g->stmt_no == g->div_k_stmt))) {
            Cache *c = cache_get(g, g->div_k_r);
            if (c && strcmp(c->kind, "const") == 0 && c->key_int && c->ival == g->div_k_v) {
                busy_add(g, g->div_k_r);
                src = op_reg(g->div_k_r, 2);
                reused = 1;
            }
        }
        if (!reused && strcmp(src.kind, "reg") != 0) {
            int r2 = g_alloc(g, 2, 0, 1);
            int was_imm = strcmp(src.kind, "imm") == 0;
            int immv = src.val & 0xFFFF;
            g_to_reg(g, src, r2, 2, 0);
            if (F.DIVK) {
                if (was_imm) {
                    g->has_div_k = 1;
                    g->div_k_r = r2;
                    g->div_k_v = immv;
                    g->div_k_stmt = g->stmt_no;
                } else g->has_div_k = 0;
            }
            src = op_reg(r2, 2);
        }
        if (!mdl_holds_reg(g, dst.val))
            g_emitf(g, "mov [0xFE0E], %s", dn);
        g_emitf(g, "%s r%d", sign ? "div" : "divu", src.val);
        g_emitf(g, "mov %s, [0x%04X]", dn, !strcmp(op, "/") ? 0xFE0E : 0xFE0C);
        if (F.DIVRB && !strcmp(op, "/")) {
            g->has_mdl = 1;
            g->mdl_r = dst.val;
            g->mdl_line = g->nout;
            g->mdl_stmt = g->stmt_no;
            g->mdl_is_div = 1;
        }
        g_free(g, src);
    } else {
        char mnb[8], st[64];
        if (!strcmp(op, "+")) mn = "add";
        else if (!strcmp(op, "-")) mn = "sub";
        else if (!strcmp(op, "&")) mn = "and";
        else if (!strcmp(op, "|")) mn = "or";
        else if (!strcmp(op, "^")) mn = "xor";
        else cc_raise("alu %s", op);
        snprintf(mnb, sizeof mnb, "%s%s", mn, size == 1 ? "b" : "");
        snprintf(st, sizeof st, "%s", g_src_text(g, src, size, 1, 0));
        g_emitf(g, "%s %s, %s", mnb, dn, st);
    }
    g_clobber(g, dst.val);
    set_flags(g, dst.val);
}

static int hp_live(Gen *g, const char *name) {
    int lo, hi;
    Cache *cl, *ch;
    char nlo[112], nhi[112];
    if (!name || !g->nhugepair || hp_owner != g || strcmp(hp_name, name) != 0) return 0;
    lo = g->hugepair[0];
    hi = g->hugepair[1];
    if (lo < 0 || hi < 0 || lo > 15 || hi > 15) return 0;
    if (busy_has(g, lo) || busy_has(g, hi)) return 0;
    cl = cache_get(g, lo);
    ch = cache_get(g, hi);
    if (!cl || !ch || cl->genid != hp_lo_id || ch->genid != hp_hi_id) return 0;
    snprintf(nlo, sizeof nlo, "%s#hlo", name);
    snprintf(nhi, sizeof nhi, "%s#hhi", name);
    if (strcmp(cl->kind, "var") != 0 || strcmp(ch->kind, "var") != 0) return 0;
    if (strcmp(cl->name, nlo) != 0 || strcmp(ch->name, nhi) != 0) return 0;
    if (!cache_how_is(cl, "st") || !cache_how_is(ch, "st")) return 0;
    if (cl->size != 2 || ch->size != 2 || cl->tick != ch->tick) return 0;
    return 1;
}
static Op hp_step(Gen *g, int disp) {
    int lo = g->hugepair[0];
    int hi = g->hugepair[1];
    int delta = disp - g->hugepair[2];
    Op o;
    busy_add(g, lo);
    busy_add(g, hi);
    if (delta) {
        if (delta < 10) g_emitf(g, "add r%d, #%d", lo, delta);
        else g_emitf(g, "add r%d, #0x%04X", lo, (unsigned)delta & 0xFFFF);
        g_emitf(g, "addc r%d, #0", hi);
    }
    g_clobber(g, lo);
    g_clobber(g, hi);
    g->nhugepair = 0;
    o = op_ind(lo, 0, 2);
    o.seg = hi;
    return o;
}
static Op hp_make(Gen *g, Node *base, const char *name) {
    LVal x = g_lpair(g, base, -1);
    char nlo[112], nhi[112];
    Cache *cl, *ch;
    Op o;
    g->tick++;
    snprintf(nlo, sizeof nlo, "%s#hlo", name);
    snprintf(nhi, sizeof nhi, "%s#hhi", name);
    cache_put_var(g, x.lo, nlo, 2, "st", NULL);
    cache_put_var(g, x.hi, nhi, 2, "st", NULL);
    cl = cache_get(g, x.lo);
    ch = cache_get(g, x.hi);
    snprintf(hp_name, sizeof hp_name, "%s", name ? name : "");
    hp_owner = g;
    hp_lo_id = cl ? cl->genid : 0;
    hp_hi_id = ch ? ch->genid : 0;
    g->nhugepair = 1;
    g->hugepair[0] = x.lo;
    g->hugepair[1] = x.hi;
    g->hugepair[2] = 0;
    o = op_ind(x.lo, 0, 2);
    o.seg = x.hi;
    return o;
}

Op g_far_addr(Gen *g, Node *ae) {
    Node *base = ae;
    Type *bt;
    int cright = 0, disp = 0, huge, bsz;
    if (is_binop(ae, "+") && cval(ae->right, &cright)) base = ae->left;
    bt = etype_or_null(g, base);
    if (!bt || !ty_is_ptr(bt) || !(bt->is_far || bt->is_huge)) return op_none();
    huge = bt->is_huge;
    bsz = (bt->base && bt->base->size) ? bt->base->size : 1;
    if (base != ae) disp = cright * bsz;
    if (F.FARVIEW && !huge && nk(base, NK_Cast)) {
        Node *in = base->expr;
        int off = 0;
        if (is_binop(in, "+") && cval(in->right, &off) && nk(in->left, NK_Cast)) {
            Type *lt = etype_or_null(g, in->left);
            Type *it = etype_or_null(g, in->left->expr);
            if (lt && it && ty_is_ptr(lt) && ty_is_ptr(it) &&
                lt->is_far && !lt->is_huge && lt->base && lt->base->size == 1 &&
                it->is_far && !it->is_huge) {
                disp += off;
                base = in->left->expr;
            }
        } else if (nk(in, NK_ID)) {
            Type *it = etype_or_null(g, in);
            if (it && ty_is_ptr(it) && it->is_far && !it->is_huge &&
                (strcmp(g_lookup(g, in->name)->where, "reg") == 0 ||
                 (it->base && strcmp(it->base->kind, "struct") == 0)))
                base = in;
        }
    }
    if (F.LHUGEV && huge && nk(base, NK_Cast) && nk(base->expr, NK_ID) && g_lookup(g, base->expr->name) &&
        strcmp(g_lookup(g, base->expr->name)->where, "reg") == 0) {
        /* LHUGEV: a long register variable cast to a huge pointer is used as its own offset and segment pair */
        Type *it = etype_or_null(g, base->expr);
        if (it && !ty_is_ptr(it) && it->size == 4 && !strcmp(it->kind, "int")) {
            Var *v = g_lookup(g, base->expr->name);
            Op o = op_ind(v->reg, disp, 2);
            o.seg = v->reg + 1;
            return o;
        }
    }
    if (F.FARIDXV && !huge && base == ae && is_binop(ae, "+") && (bsz == 1 || bsz == 2 || bsz == 4) &&
        etype_or_null(g, ae->left) == bt && etype_or_null(g, ae->right) &&
        !ty_is_ptr(etype_or_null(g, ae->right)) && etype_or_null(g, ae->right)->size <= 2) {
        /* FARIDXV: a _far pointer indexed by a variable adds the scaled index to the offset word only (the
         * page stays) */
        if (F.FARIDXR && bsz == 1 && nk(ae->right, NK_ID)) {
            Var *iv = g_lookup(g, ae->right->name);
            if (iv && strcmp(iv->where, "reg") == 0 && iv->ty && (iv->ty->size == 2 || iv->ty->size == 1)) {
                LVal x = g_lpair(g, ae->left, -1);
                Op o;
                if (iv->ty->size == 1) {
                    Op idx;
                    busy_add(g, x.lo);
                    busy_add(g, x.hi);
                    idx = g_widen(g, g_expr(g, ae->right, 1, -1, 0), 2, -1);
                    g_emitf(g, "add r%d, r%d", x.lo, idx.val);
                    g_free(g, idx);
                    busy_del(g, x.lo);
                    busy_del(g, x.hi);
                } else {
                    g_emitf(g, "add r%d, r%d", x.lo, iv->reg);
                }
                g_clobber(g, x.lo);
                if (F.CACHE_FAR_INDEX_PAGES && iv->ty->size == 2)
                    cache_put_var(g, x.hi, "@fhi", 2, "pst", NULL);
                o = op_ind(x.lo, 0, 2);
                set_page_reg(&o, x.hi);
                o.tmpaddr = 1;
                return o;
            }
        }
        if (F.FAR_COMPUTED_BYTE_INDEX && bsz == 1 && !nk(ae->right, NK_ID)) {
            LVal x = g_lpair(g, ae->left, -1);
            Op idx, o;
            int r;
            busy_add(g, x.lo);
            busy_add(g, x.hi);
            idx = g_expr(g, ae->right, 2, -1, 0);
            if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
            r = g_to_owned_reg(g, idx, 2, -1, 0);
            g_emitf(g, "add r%d, r%d", x.lo, r);
            g_clobber(g, x.lo);
            g_free(g, op_reg(r, 2));
            busy_del(g, x.lo);
            busy_del(g, x.hi);
            cache_put_var(g, x.hi, "@fhi", 2, "pst", NULL);
            o = op_ind(x.lo, 0, 2);
            set_page_reg(&o, x.hi);
            o.tmpaddr = 1;
            return o;
        }
        Op idx = g_expr(g, ae->right, 2, -1, 0);
        int r;
        LVal x;
        Op o;
        if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
        r = g_to_owned_reg(g, idx, 2, -1, 0);
        if (bsz > 1) g_emitf(g, "shl r%d, #%d", r, bsz == 2 ? 1 : 2);
        g_clobber(g, r);
        busy_add(g, r);
        x = g_lpair(g, ae->left, -1);
        g_emitf(g, "add r%d, r%d", x.lo, r);
        g_clobber(g, x.lo);
        g_free(g, op_reg(r, 2));
        o = op_ind(x.lo, 0, 2);
        set_page_reg(&o, x.hi);
        o.tmpaddr = 1;
        return o;
    }
    if (nk(base, NK_ID)) {
        Var *v = g_lookup(g, base->name);
        if (strcmp(v->where, "reg") == 0 && !huge) {
            Op o = op_ind(v->reg, disp, 2);
            set_page_reg(&o, v->reg + 1);
            return o;
        }
        if (strcmp(v->where, "reg") == 0 && huge && !(F.HUGEDISP && disp)) {
            Op o = op_ind(v->reg, disp, 2);
            o.seg = v->reg + 1;
            return o;
        }
    }
    if (F.HUGEPAIR && huge && nk(base, NK_ID)) {
        Var *v = g_lookup(g, base->name);
        if (strcmp(v->where, "mem") == 0 && !v->has_page) {
            if (hp_live(g, base->name)) return hp_step(g, disp);
            if (!disp) return hp_make(g, base, base->name);
        }
    }
    if (F.HUGEDISP && huge && disp) {
        LVal x = g_lpair(g, ae, -1);
        Op o = op_ind(x.lo, 0, 2);
        o.seg = x.hi;
        return o;
    }
    {
        LVal x = g_lpair(g, base, -1);
        Op o = op_ind(x.lo, disp, 2);
        if (huge) o.seg = x.hi;
        else {
            set_page_reg(&o, x.hi);
            if (!disp && !nk(base, NK_ID)) o.tmpaddr = 1;
        }
        return o;
    }
}

/* IDXFIRSTB: does e mention the variable p (after struct lowering, p->m is *(T *)((uint8 *)p + off)) */
static int mentions_id(Node *e, const char *p) {
    for (; e; e = e->next) {
        if (nk(e, NK_ID) && e->name && !strcmp(e->name, p)) return 1;
        if (mentions_id(e->left, p) || mentions_id(e->right, p) || mentions_id(e->expr, p) ||
            mentions_id(e->name_n, p) || mentions_id(e->subscript, p) || mentions_id(e->lvalue, p) ||
            mentions_id(e->rvalue, p))
            return 1;
    }
    return 0;
}
static int idxfirstb_shape(Node *ae, Gen *g) {
    Node *l = ae->left, *r = ae->right;
    int c = 0;
    Type *bt = g_etype(g, ae->left);
    if (!bt || !bt->base || bt->base->size != 1) return 0;
    while (nk(l, NK_Cast)) l = l->expr;
    while (nk(r, NK_Cast)) r = r->expr;
    if (!is_binop(l, "+") || !cval(l->right, &c) || c == 0) return 0;
    l = l->left;
    while (nk(l, NK_Cast)) l = l->expr;
    if (!nk(l, NK_ID) || strcmp(g_lookup(g, l->name)->where, "reg") || nk(r, NK_ID) || cval(r, &c)) return 0;
    return mentions_id(r, l->name);
}

Op g_addr_operand(Gen *g, Node *ae) {
    if (F.IDXFIRSTB && is_binop(ae, "+") && idxfirstb_shape(ae, g)) {
        /* IDXFIRSTB: a byte element of a member array p->a[i] whose index reads another member of *p is
           addressed index first: the index is widened in its register, then the base is built and added
           (f_34C8C 0x34FA6 p->m_40976[++p->m_40975], 0x350DA p->m_40976[(uint8)(p->m_40975 - t)]) */
        Op idx = g_expr(g, ae->right, 2, -1, 0), base;
        int r, ri;
        if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
        ri = g_to_owned_reg(g, idx, 2, -1, 0);
        busy_add(g, ri);
        base = g_expr(g, ae->left, 2, -1, 0);
        r = g_to_owned_reg(g, base, 2, -1, 0);
        g_emitf(g, "add r%d, r%d", r, ri);
        g_clobber(g, r);
        g_free(g, op_reg(ri, 2));
        return op_ind(r, 0, 2);
    }
    Op fa = g_far_addr(g, ae);
    int cright = 0;
    if (fa.kind[0]) return fa;
    if (F.ADRPARAM && is_binop(ae, "+") && nk(ae->left, NK_Cast) && is_unop(ae->left->expr, "&") &&
        nk(ae->left->expr->expr, NK_ID) && cval(ae->right, &cright)) {
        /* ADRPARAM: ((T *)&x)[k] of a homed parameter or a frame variable is a word of its slot */
        Var *v = g_lookup(g, ae->left->expr->expr->name);
        Type *ct = cc_type(ae->left->to_type, g->typedefs);
        if (v && ct && ty_is_ptr(ct) && !ct->is_far && !ct->is_huge && ct->base && ct->base->size > 0 &&
            ((strcmp(v->where, "home") == 0 && v->has_addr) || v->frame)) {
            int off = v->frame ? v->addr - 0x10000 : v->addr;
            return op_mem(0x10000 + off + cright * ct->base->size, ct->base->size);
        }
    }
    if (F.CASTARR && is_binop(ae, "+") && nk(ae->left, NK_Cast) && nk(ae->left->expr, NK_ID) &&
        !cval(ae->right, &cright)) {
        Var *v = g_lookup(g, ae->left->expr->name);
        Type *ct;
        if (strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") == 0 && !v->has_page &&
            (ct = cc_type(ae->left->to_type, g->typedefs)) && ty_is_ptr(ct) && ct->base && ct->base->size == 1) {
            Node *ie = ae->right;
            int dk = 0, cadd = 0;
            Op idx;
            int r;
            if (F.CASTDISP && is_binop(ie, "+") && cval(ie->right, &cadd) && !cval(ie->left, &cright)) {
                dk = cadd;
                ie = ie->left;
            }
            idx = g_expr(g, ie, 2, -1, 0);
            if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
            r = g_to_owned_reg(g, idx, 2, -1, 0);
            return op_ind(r, (v->addr + dk) & 0xFFFF, 2);
        }
    }
    if (is_binop(ae, "+") && nk(ae->left, NK_ID)) {
        Var *v = g_lookup(g, ae->left->name);
        if (strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") == 0) {
            int esz = v->ty->esz ? v->ty->esz : ((v->ty->base && v->ty->base->size) ? v->ty->base->size : 1);
            int c = 0, k = 0, dk = 0;
            Node *ie, *idxe;
            Op idx, o;
            int r;
            if (F.LOCARR && v->frame && !cval(ae->right, &c)) {
                /* LOCARR: a variable index into a local (frame) array: the scaled index plus the frame pointer r0 */
                idx = g_expr(g, strip_wcast(g, ae->right), 2, -1, 0);
                if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
                r = g_to_owned_reg(g, idx, 2, -1, 0);
                if (esz > 1) g_emitf(g, "shl r%d, #%d", r, bit_length((unsigned)esz) - 1);
                g_emitf(g, "add r%d, r0", r);
                g_clobber(g, r);
                return op_ind(r, (v->addr - 0x10000) & 0xFFFF, esz == 4 ? 2 : esz);
            }
            if (cval(ae->right, &c)) {
                /* FARCIDX: a constant-index element of a paged (fl_/fc_/fv_) array is read under EXTP */
                if (F.FARCIDX && v->has_page) g_emitf(g, "extp #0x%03X, #%d", v->page & 0x3FF, esz == 4 ? 2 : 1);
                return op_mem(v->addr + c * esz, esz);
            }
            ie = strip_wcast(g, ae->right);
            if (F.IDXFOLD && is_binop(ie, "*") && cval(ie->right, &k) && k > 1 && ((k & (k - 1)) == 0) &&
                (esz == 2 || esz == 4) && g_etype(g, ie->left)->size == 2) {
                idx = g_expr(g, ie->left, 2, -1, 0);
                if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
                r = g_to_owned_reg(g, idx, 2, -1, 0);
                g_emitf(g, "shl r%d, #%d", r, bit_length((unsigned)k * (unsigned)esz) - 1);
                g_clobber(g, r);
                return op_ind(r, v->addr, 2);
            }
            idxe = ae->right;
            if (F.IDXDISP && esz == 1 && is_binop(ie, "+") && cval(ie->right, &cright) && !cval(ie->left, &c)) {
                dk = cright;
                idxe = ie->left;
            }
            if (F.IDXDISPW && esz == 2 && (is_binop(ie, "+") || is_binop(ie, "-")) && cval(ie->right, &cright) &&
                !cval(ie->left, &c)) {
                /* IDXDISPW: a[i +/- c] on a global word array: the scaled index with c folded into the displacement */
                idx = g_expr(g, ie->left, 2, -1, 0);
                if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
                r = g_to_owned_reg(g, idx, 2, -1, 0);
                g_emitf(g, "shl r%d, #1", r);
                g_clobber(g, r);
                if (is_binop(ie, "-")) cright = -cright;
                o = op_ind(r, (v->addr + cright * 2) & 0xFFFF, 2);
                if (F.FARIDX && v->has_page) set_fpage(&o, v->page);
                return o;
            }
            idx = g_expr(g, idxe, 2, -1, 0);
            if (dk) {
                if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
                /* IDXDISPRV: a word register variable index is the base register itself, as without a constant */
                if (F.IDXDISPRV && strcmp(idx.kind, "reg") == 0 && idx.size == 2 && reg_has(g, idx.val) &&
                    !(F.FARIDX && v->has_page))
                    return op_ind(idx.val, (v->addr + dk) & 0xFFFF, 2);
                r = g_to_owned_reg(g, idx, 2, -1, 0);
                o = op_ind(r, (v->addr + dk) & 0xFFFF, 2);
                if (F.FARIDX && v->has_page) set_fpage(&o, v->page);   /* FARIDX, index + constant */
                return o;
            }
            if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) {
                idx = g_widen(g, idx, 2, -1);
                r = idx.val;
            } else if (esz == 1 && strcmp(idx.kind, "reg") == 0 && idx.size == 2 && reg_has(g, idx.val)) {
                return op_ind(idx.val, v->addr, 2);
            } else {
                r = g_to_owned_reg(g, idx, 2, -1, 0);
            }
            if (esz == 2) {
                g_emitf(g, "shl r%d, #1", r);
                g_clobber(g, r);
            } else if (esz == 4) {
                g_emitf(g, "shl r%d, #2", r);
                g_clobber(g, r);
            } else if (esz != 1) {
                cc_raise("array element size %d not supported", esz);
                return op_none();
            }
            o = op_ind(r, v->addr, 2);
            if (F.FARIDX && v->has_page) set_fpage(&o, v->page);
            return o;
        }
    }
    if (is_binop(ae, "+") && cval(ae->right, &cright)) {
        Node *b0 = strip_cast(ae->left);
        Type *bt = g_etype(g, ae->left);
        int esz = (bt && bt->base && bt->base->size) ? bt->base->size : 1;
        int c0 = 0;
        if (is_unop(b0, "&") && nk(b0->expr, NK_ID) &&
            strcmp(g_lookup(g, b0->expr->name)->where, "mem") == 0) {
            Var *bv = g_lookup(g, b0->expr->name);
            Op o = op_mem(bv->addr + cright * esz, esz);
            /* FARCIDX: a member of a paged object keeps the page (read under EXTP) */
            if (F.FARCIDX && bv->has_page) set_fpage(&o, bv->page);
            return o;
        }
        if (F.MISDISP && is_binop(b0, "+") && cval(b0->right, &c0)) {
            Node *b1 = strip_cast(b0->left);
            Type *bt1 = g_etype(g, b0->left);
            if (nk(b1, NK_ID) && strcmp(g_lookup(g, b1->name)->where, "reg") == 0 && bt1 &&
                ty_is_ptr(bt1) && bt1->base && bt1->base->size == 1)
                return op_ind(g_lookup(g, b1->name)->reg, c0 + cright * esz, 2);
        }
        {
            Op base = g_expr(g, ae->left, 2, -1, 0);
            int r = strcmp(base.kind, "reg") == 0 ? base.val : g_to_owned_reg(g, base, 2, -1, 0);
            return op_ind(r, cright * esz, 2);
        }
    }
    if (F.PTRADDSUB && is_binop(ae, "-") && is_binop(ae->left, "+") && cval(ae->right, &cright) && cright > 0) {
        /* PTRADDSUB: *((p + i) - c) computes (p + i) via g_addr_operand (index widened first, then base copy + add),
         * then subtracts c in place (069 fmon_list_remove 0x2BB7A, 0x2BB96; 037 0x2EED4, 0x2EEF0). */
        int c0 = 0;
        Type *bt = g_etype(g, ae->left->left);
        if (bt && ty_is_ptr(bt) && bt->base && bt->base->size == 1 && !cval(ae->left->right, &c0)) {
            Op a = g_addr_operand(g, ae->left);
            if (strcmp(a.kind, "ind") == 0 && !a.disp) {
                if (cright <= 7) g_emitf(g, "sub r%d, #%d", a.val, cright);
                else g_emitf(g, "sub r%d, #0x%04X", a.val, (unsigned)cright & 0xFFFF);
                g_clobber(g, a.val);
                return a;
            }
        }
    }
    if (is_binop(ae, "+")) {
        Type *bt = g_etype(g, ae->left);
        int esz = 1;
        if (bt && ty_ptr_or_arr(bt) && bt->base) esz = bt->base->size ? bt->base->size : 1;
        if (esz > 1) {
            Op idx, base;
            int ri, r;
            if ((esz != 2 && esz != 4) || !F.PIDXSCALE) {
                cc_raise("pointer index scale %d", esz);
                return op_none();
            }
            /* PIDXBASE: word array member reached through a pointer, indexed by a byte register var:
             * compute the base pointer first, then widen and scale the index */
            if (F.PIDXBASE && esz == 2 && nk(ae->left, NK_Cast) && is_binop(ae->left->expr, "+") &&
                nk(ae->right, NK_ID)) {
                Var *iv = g_lookup(g, ae->right->name);
                if (iv && strcmp(iv->where, "reg") == 0 && iv->ty && iv->ty->size == 1) {
                    base = g_expr(g, ae->left, 2, -1, 0);
                    r = g_to_owned_reg(g, base, 2, -1, 0);
                    busy_add(g, r);
                    idx = g_expr(g, ae->right, 2, -1, 0);
                    if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
                    ri = g_to_owned_reg(g, idx, 2, -1, 0);
                    g_emitf(g, "shl r%d, #1", ri);
                    g_clobber(g, ri);
                    g_emitf(g, "add r%d, r%d", r, ri);
                    g_clobber(g, r);
                    g_free(g, op_reg(ri, 2));
                    return op_ind(r, 0, 2);
                }
            }
            idx = g_expr(g, ae->right, 2, -1, 0);
            if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) idx = g_widen(g, idx, 2, -1);
            ri = g_to_owned_reg(g, idx, 2, -1, 0);
            g_emitf(g, "shl r%d, #%d", ri, bit_length((unsigned)esz) - 1);
            g_clobber(g, ri);
            busy_add(g, ri);
            base = g_expr(g, ae->left, 2, -1, 0);
            r = g_to_owned_reg(g, base, 2, -1, 0);
            g_emitf(g, "add r%d, r%d", r, ri);
            g_clobber(g, r);
            g_free(g, op_reg(ri, 2));
            return op_ind(r, 0, 2);
        }
        {
            Op base = g_expr(g, ae->left, 2, -1, 0);
            Op idx = g_expr(g, ae->right, 2, -1, 0);
            int r;
            char st[64];
            if (strcmp(idx.kind, "reg") == 0 && idx.size == 1) {
                idx = g_widen(g, idx, 2, -1);
                busy_add(g, idx.val);
            } else if (F.IDXBMEM && strcmp(idx.kind, "mem") == 0 && idx.size == 1 && idx.val >= 0 && idx.val <= 0xFFFF) {
                /* IDXBMEM: a byte variable as the index is widened into a register first (it was added as a word,
                 * add rX, [byte], which reads the next byte too) */
                int t = g_alloc(g, 2, 0, 1);
                g_emitf(g, "%s r%d, [0x%04X]", idx.sign ? "movbs" : "movbz", t, (unsigned)idx.val & 0xFFFF);
                g_clobber(g, t);
                idx = op_reg(t, 2);
                busy_add(g, t);
            }
            r = g_to_owned_reg(g, base, 2, -1, 0);
            snprintf(st, sizeof st, "%s", g_src_text(g, idx, 2, 1, 0));
            g_emitf(g, "add r%d, %s", r, st);
            g_clobber(g, r);
            g_free(g, idx);
            return op_ind(r, 0, 2);
        }
    }
    {
        Op op = g_expr(g, ae, 2, -1, 0);
        if (strcmp(op.kind, "reg") == 0) return op_ind(op.val, 0, 2);
        return op_ind(F.REUSE_INDIRECT_ADDRESS_REGISTERS ? g_to_some_reg(g, op, 2, 0) : g_to_owned_reg(g, op, 2, -1, 0), 0, 2);
    }
}

char *g_ind_text(Gen *g, Op a) {
    int pg = page_reg_of(&a);
    int fp = fpage_of(&a);
    if (fp >= 0) {
        g_emitf(g, "extp #0x%03X, #2", (unsigned)fp & 0x3FF);
        g->fnop = 1;
    }
    if (pg >= 0 && F.FARWD && a.disp) {
        g_emitf(g, "extp r%d, #2", pg);
        g->fnop = 1;
    } else if (pg >= 0) {
        g_emitf(g, "extp r%d, #1", pg);
    }
    if (a.seg >= 0) g_emitf(g, "exts r%d, #1", a.seg);
    if (a.disp) return cc_strf("[r%d+#0x%04X]", a.val, (unsigned)a.disp & 0xFFFF);
    return cc_strf("[r%d]", a.val);
}

void sp_shift(Gen *g, int n) {
    int i, j;
    for (i = 0; i < g->vars.n; i++) {
        Var *v = g->vars.vals[i];
        if (!v || !v->has_addr) continue;
        if (strcmp(v->where, "home") == 0 || v->frame) v->addr += n;
    }
    for (i = 0; i < g->stackvars.n; i++) {
        Var *v = g->stackvars.vals[i];
        int seen = 0;
        if (!v || !v->has_addr) continue;
        for (j = 0; j < g->vars.n; j++) if (g->vars.vals[j] == v) seen = 1;
        if (seen) continue;
        if (strcmp(v->where, "home") == 0 || v->frame) v->addr += n;
    }
}

static void clobber_caller(Gen *g) {
    int i;
    for (i = 0; i < SCRATCH_N; i++) g_clobber(g, SCRATCH[i]);
    for (i = 0; i < PARAM_N; i++) g_clobber(g, PARAM_REGS[i]);
}

static void drop_var_cache(Gen *g) {
    int r;
    for (r = 0; r < 16; r++) {
        if (g->cache[r].on && strcmp(g->cache[r].kind, "var") == 0) cache_del(g, r);
    }
}

int fname_off(const char *name, int *out) {
    int v = 0, i;
    if (!name || (name[0] != 'f' && name[0] != 'n') || name[1] != '_') return 0;
    for (i = 0; i < 5; i++) {
        char c = name[2 + i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else return 0;
        v = (v << 4) | d;
    }
    if (name[7] != 0) return 0;
    *out = v;
    return 1;
}

static int arg_is_call(Node *ae) { return finder_any(ae, NK_FuncCall); }

static void tnest_add(Gen *g, Node *n) {
    int i;
    for (i = 0; i < g->ntnest; i++) if (g->tnest[i] == n) return;
    if (g->ntnest >= 48) cc_raise("tnest overflow");
    g->tnest[g->ntnest++] = n;
}

typedef struct ArgPlan {
    int i;
    Node *ae;
    int r;
    Type *pt;
    int hascall;
} ArgPlan;

void g_call(Gen *g, Node *e) {
    if (nk(e->name_n, NK_ID) && e->name_n->name &&
        (strcmp(e->name_n->name, "_bfwb") == 0 || strcmp(e->name_n->name, "_bfz") == 0 || strcmp(e->name_n->name, "_bfwp1") == 0)) {
        (void)g_expr(g, e, 2, -1, 0);
        return;
    }
    Node *nm, *ce, *a;
    Var *ftype = NULL;
    int indirect = 0, nplan = 0, ri = 0, i, nhas = 0, first_has = -1;
    int seq[16], ns = 0, pushed_r[16], pushed_n[16], npushed = 0;
    int held[32], nheld = 0;
    ArgPlan plan[16];
    char *name = NULL;
    Node *ncall_t = NULL;
    int ncall_k = 0, ncall_v = 0, stk_bytes = 0;
    if (!e || !nk(e, NK_FuncCall)) cc_raise("call");
    nm = e->name_n;
    if (!nm) cc_raise("call name");
    ce = (nk(nm, NK_UnaryOp) && nm->op && strcmp(nm->op, "*") == 0) ? nm->expr : nm;
    if (F.TERNCV && e->args) {
        for (a = e->args->exprs; a; a = a->next)
            if (nk(a, NK_TernaryOp)) tnest_add(g, a);
    }
    if (F.ISRCALL && nk(nm, NK_ID) && nm->name && set_has(&g->isr_calls, nm->name) &&
        !(e->args && e->args->exprs)) {
        int off = 0, seg = 0, o16 = 0;
        cc_func_target(nm->name, &off, &seg, &o16);
        g_emit(g, "push PSW");
        g_emitf(g, "calls 0x%02X:0x%04X", seg & 0xFF, o16 & 0xFFFF);
        drop_var_cache(g);
        g->has_flags = 0;
        return;
    }
    if (F.NCALLI && nk(ce, NK_Cast) && e->args && e->args->exprs) {
        Type *et = g_etype(g, ce->expr);
        if (et && et->size == 2 && !ty_is_ptr(et) && cval(ce->expr, &ncall_k))
            ncall_t = ce->expr;                 /* arguments first, then the code address (below) */
        /* NCALLV: so is a word register variable holding a near code address */
        else if (F.NCALLV && et && et->size == 2 && !ty_is_ptr(et) && nk(ce->expr, NK_ID) &&
                 g_lookup(g, ce->expr->name) && !strcmp(g_lookup(g, ce->expr->name)->where, "reg"))
            ncall_t = ce->expr, ncall_v = 1;
        /* NCALLA: so is a near data pointer or a near array (code built in RAM) cast to a function */
        else if (F.NCALLA && et && ((ty_is_ptr(et) && !et->is_far && !et->is_huge) || strcmp(et->kind, "array") == 0) &&
                 !finder_any(ce->expr, NK_FuncCall))
            ncall_t = ce->expr;
    }
    if (F.NCALLI && nk(ce, NK_Cast) && !(e->args && e->args->exprs)) {
        Type *et = g_etype(g, ce->expr);
        int near_word = et && et->size == 2 && !ty_is_ptr(et);
        int near_ptr = F.NCALLP && et && ((ty_is_ptr(et) && !et->is_far) ||
            (strcmp(et->kind, "array") == 0 && nk(ce->expr, NK_ID) &&
             !g_lookup(g, ce->expr->name)->has_page));
        if (near_word || near_ptr) {
            Op op;
            int r;
            g->home_live = 0;
            g_release_fshold(g);
            op = g_expr(g, ce->expr, 2, -1, 0);
            r = g_to_some_reg(g, op, 2, 0);
            g_emitf(g, "calli cc_UC, [r%d]", r);
            g_free(g, op_reg(r, 2));
            clobber_caller(g);
            cache_clear(g);
            g->has_flags = 0;
            return;
        }
    }
    if (ncall_t) {
        /* arguments as for a direct call; no prototype */
    } else if (!nk(nm, NK_ID)) {
        Type *nt = g_etype(g, nm);
        if (!nt || strcmp(nt->kind, "fptr") != 0) cc_raise("call name");
        indirect = 1;
    } else {
        name = nm->name;
        ftype = map_get(g->globals, name);
        indirect = ftype && ftype->ty && strcmp(ftype->ty->kind, "fptr") == 0;
    }
    g->home_live = 0;
    g_release_fshold(g);
    a = e->args ? e->args->exprs : NULL;
    for (i = 0; a; a = a->next, i++) {
        Type *pt = NULL;
        if (nplan >= 16) cc_raise("too many arguments");
        if (ftype && !indirect && ftype->ty && i < ftype->ty->nparams) pt = ftype->ty->params[i];
        if ((ncall_v || (F.NCALLT4 && ncall_t)) && !pt) {
            /* NCALLV: without a prototype, a four-byte argument (a long or a far/huge pointer) takes a pair */
            Type *at = g_etype(g, a);
            if (at && at->size == 4 && strcmp(at->kind, "fptr") != 0) pt = at;
        }
        {
            int aw = (pt && pt->size == 4) ? 2 : 1;
            plan[nplan].i = i;
            plan[nplan].ae = a;
            plan[nplan].pt = pt;
            plan[nplan].hascall = arg_is_call(a);
            if (ri + aw > PARAM_N) {
                if (!F.STKARG) cc_raise("too many argument registers");
                plan[nplan].r = -1;
                stk_bytes += aw * 2;
                ri = PARAM_N;
            } else {
                plan[nplan].r = PARAM_REGS[ri];
                if (plan[nplan].hascall) {
                    if (first_has < 0) first_has = i;
                    nhas++;
                }
                ri += aw;
            }
            nplan++;
        }
    }
    if (stk_bytes > 0) {
        /* STKARG (C166 ABI): push arguments beyond r12..r15 right-to-left onto user stack [-r0] */
        for (i = nplan - 1; i >= 0; i--) {
            if (plan[i].r >= 0) continue;
            if (plan[i].pt && plan[i].pt->size == 4) {
                LVal x = g_lpair(g, plan[i].ae, -1);
                g_emitf(g, "mov [-r0], r%d", x.hi);
                g_emitf(g, "mov [-r0], r%d", x.lo);
                g_lfree(g, x);
                sp_shift(g, 4);
            } else {
                Op op = g_expr(g, plan[i].ae, 2, -1, 0);
                if (strcmp(op.kind, "reg") != 0 || op.size != 2) {
                    int t = g_alloc(g, 2, 0, 1);
                    g_to_reg(g, op, t, 2, 0);
                    g_free(g, op);
                    op = op_reg(t, 2);
                }
                g_emitf(g, "mov [-r0], r%d", op.val);
                g_free(g, op);
                sp_shift(g, 2);
            }
        }
    }
    for (i = nplan - 1; i >= 0; i--) if (plan[i].r >= 0 && plan[i].hascall) seq[ns++] = i;
    for (i = 0; i < nplan; i++) if (plan[i].r >= 0 && !plan[i].hascall) seq[ns++] = i;
    for (i = 0; i < ns; i++) {
        ArgPlan *p = &plan[seq[i]];
        Node *ae = p->ae;
        int r = p->r;
        if (F.ZARGMEM && !p->hascall && p->i > 0 && p->i + 1 < nplan && p->pt && p->pt->size == 2) {
            /* ZARGMEM: a constant 0 argument between an argument that is a call result and one that is a plain word in
               memory is read from ZEROS (f_19102 0x1917A / 0x191D2: mov r12, r4; mov r13, [0xFF1C]; mov r14, [0x098A]) */
            int c0 = 1;
            Node *nx = plan[p->i + 1].ae;
            Var *nv;
            while (nk(nx, NK_Cast)) nx = nx->expr;
            nv = nk(nx, NK_ID) ? g_lookup(g, nx->name) : NULL;
            if (cval(ae, &c0) && c0 == 0 && plan[p->i - 1].hascall && plan[p->i - 1].i == p->i - 1 &&
                plan[p->i + 1].i == p->i + 1 && nv && !strcmp(nv->where, "mem") && !nv->frame && !nv->has_page &&
                nv->ty && nv->ty->size == 2) {
                g_emitf(g, "mov r%d, [0xFF1C]", r);
                continue;
            }
        }
        if (nhas > 1 && p->hascall && p->i != first_has) {
            if (p->pt && p->pt->size == 4) {
                LVal x = g_lpair(g, ae, -1);
                g_emitf(g, "mov [-r0], r%d", x.lo);
                g_emitf(g, "mov [-r0], r%d", x.hi);
                g_lfree(g, x);
                pushed_r[npushed] = r;
                pushed_n[npushed++] = 4;
                sp_shift(g, 4);
            } else {
                Op op = g_expr(g, ae, 2, -1, 0);
                if (strcmp(op.kind, "reg") != 0) {
                    int r2 = g_alloc(g, 2, 0, 1);
                    g_to_reg(g, op, r2, 2, 0);
                    op = op_reg(r2, 2);
                }
                /* ARGSPILLW (wrong-code fix): a byte value pushed for a word (or unprototyped) parameter is
                   widened first, as the unspilled path does; the high byte was left undefined. A call result is
                   extended in place (stock 069 f_59348 0x5935C `movbz r4, rl4; mov [-r0], r4`) */
                if (F.ARGSPILLW && op.size == 1 && (!p->pt || p->pt->size >= 2)) {
                    if ((nk(ae, NK_FuncCall) || (F.EXTEND_CALL_ARGUMENT_TEMPORARIES && !reg_has(g, op.val))) && op.val < 8) {
                        g_emitf(g, "%s r%d, rl%d", op.sign ? "movbs" : "movbz", op.val, op.val);
                        g_clobber(g, op.val);
                        op = op_reg(op.val, 2);
                    } else {
                        int r2 = g_alloc(g, 2, 0, 1);
                        g_to_reg(g, op, r2, 2, 0);
                        g_free(g, op);
                        op = op_reg(r2, 2);
                    }
                }
                g_emitf(g, "mov [-r0], r%d", op.val);
                g_free(g, op);
                pushed_r[npushed] = r;
                pushed_n[npushed++] = 2;
                sp_shift(g, 2);
            }
            continue;
        }
        if (p->pt && p->pt->size == 4) {
            LVal x = g_lpair(g, ae, r);
            int k;
            if (x.lo != r) cc_raise("long argument not in its registers");
            g_lfree(g, x);
            if (p->hascall) {
                busy_add(g, r);
                busy_add(g, r + 1);
                held[nheld++] = r;
                held[nheld++] = r + 1;
                if (F.POPLATE) {
                    /* the registers wait for their pops after the remaining (call-free) arguments */
                    for (k = npushed - 1; k >= 0; k--) {
                        busy_add(g, pushed_r[k]);
                        held[nheld++] = pushed_r[k];
                        if (pushed_n[k] == 4) {
                            busy_add(g, pushed_r[k] + 1);
                            held[nheld++] = pushed_r[k] + 1;
                        }
                    }
                } else {
                    for (k = npushed - 1; k >= 0; k--) {
                        if (pushed_n[k] == 4) {
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k] + 1);
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
                            busy_add(g, pushed_r[k]);
                            busy_add(g, pushed_r[k] + 1);
                            held[nheld++] = pushed_r[k];
                            held[nheld++] = pushed_r[k] + 1;
                        } else {
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
                            busy_add(g, pushed_r[k]);
                            held[nheld++] = pushed_r[k];
                        }
                        sp_shift(g, -pushed_n[k]);
                    }
                    npushed = 0;
                }
            }
            continue;
        }
        if (nk(ae, NK_ID)) {
            Var *hv = g_lookup(g, ae->name);
            if (hv && strcmp(hv->where, "home") == 0 && hv->ty && hv->ty->size == 2) {
                if (hv->has_addr && hv->addr)
                    g_emitf(g, "mov r%d, [r0+#0x%04X]", r, hv->addr & 0xFFFF);
                else
                    g_emitf(g, "mov r%d, [r0]", r);
                continue;
            }
        }
        {
            Node *ae2 = ae, *lc = ae;
            Op op;
            int w = r, k;
            int cright = 0;
            while (F.ARGLD2 && nk(ae2, NK_BinaryOp) && ae2->op &&
                   (strcmp(ae2->op, "+") == 0 || strcmp(ae2->op, "-") == 0 || strcmp(ae2->op, "&") == 0 ||
                    strcmp(ae2->op, "|") == 0 || strcmp(ae2->op, "^") == 0 ||
                    (F.ARGLD3 && strcmp(ae2->op, ">>") == 0)) &&
                   cval(ae2->right, &cright))
                ae2 = ae2->left;
            while (F.ARGLD3 && F.ARGLD3V && nk(ae2, NK_BinaryOp) && ae2->op &&
                     (strcmp(ae2->op, ">>") == 0 || strcmp(ae2->op, "<<") == 0))
                ae2 = ae2->left;
            g->has_cur_arg = 0;
            if (F.ARGLD && (nk(ae2, NK_ArrayRef) || is_unop(ae2, "*") ||
                            (F.ARGLD3 && nk(ae2, NK_StructRef) && ae2->op && strcmp(ae2->op, "->") == 0))) {
                g->has_cur_arg = 1;
                g->cur_arg = r;
            }
            /* NEGIDX: -(word array element or pointer member) as an argument (or left operand of +/-) is read straight into the argument register */
            {
                Node *ne = ae2;
                if (nk(ne, NK_BinaryOp) && ne->op && (strcmp(ne->op, "-") == 0 || strcmp(ne->op, "+") == 0))
                    ne = ne->left;
                if (F.NEGIDX && is_unop(ne, "-") && g_etype(g, ne->expr)->size == 2 &&
                    (nk(ne->expr, NK_ArrayRef) ||
                     (nk(ne->expr, NK_StructRef) && ne->expr->op && strcmp(ne->expr->op, "->") == 0))) {
                    g->has_cur_arg = 1;
                    g->cur_arg = r;
                }
            }
            g->has_arg_want = 1;
            g->arg_want = r;
            /* SHRBARGN: not for a call through a near code address (built in place there) */
            if (F.SHRBARG && !(F.SHRBARGN && ncall_t) && nk(ae, NK_BinaryOp) && ae->op && strcmp(ae->op, ">>") == 0 &&
                cval(ae->right, &cright) && g_etype(g, ae->left)->size == 1) {
                w = -1;
                g->has_arg_want = 0;
            }
            while (F.BYTEPAR2 && nk(lc, NK_BinaryOp) && cval(lc->right, &cright)) lc = lc->left;
            g->bcl = NULL;
            if (F.BYTEPAR2 && lc != ae && nk(lc, NK_Cast) && cc_type(lc->to_type, g->typedefs)->size == 1 &&
                nk(lc->expr, NK_ID)) {
                Var *bv = g_lookup(g, lc->expr->name);
                if (bv && strcmp(bv->where, "mem") == 0 && bv->ty && bv->ty->size == 1) g->bcl = lc;
            }
            /* TERNARG0: a ternary passed as a whole argument (casts aside) */
            {
                Node *ta = ae;
                while (nk(ta, NK_Cast)) ta = ta->expr;
                g->tern_arg = nk(ta, NK_TernaryOp) ? ta : NULL;
            }
            op = g_expr(g, ae, 2, w, 0);
            g->tern_arg = NULL;
            g->bcl = NULL;
            g->has_cur_arg = 0;
            g->has_arg_want = 0;
            if (F.BYTEPAR && strcmp(op.kind, "mem") == 0 && op.size == 1 && nk(ae, NK_Cast) &&
                cc_type(ae->to_type, g->typedefs)->size == 1) {
                int t = g_alloc(g, 1, 0, 1);
                g_emitf(g, "movb %s, [0x%04X]", cc_rname(t, 1), op.val & 0xFFFF);
                g_emitf(g, "%s r%d, %s", op.sign ? "movbs" : "movbz", r, cc_rname(t, 1));
                g_clobber(g, t);
                g_free(g, op_reg(t, 1));
                g_free(g, op);
                continue;
            }
            if (strcmp(op.kind, "mem") == 0 && op.size == 1)
                g_emitf(g, "%s r%d, [0x%04X]", op.sign ? "movbs" : "movbz", r, op.val & 0xFFFF);
            else
                g_to_reg(g, op, r, 2, 0);
            g_free(g, op);
            if (p->hascall) {
                busy_add(g, r);
                held[nheld++] = r;
                if (F.POPLATE) {
                    /* the registers wait for their pops after the remaining (call-free) arguments */
                    for (k = npushed - 1; k >= 0; k--) {
                        busy_add(g, pushed_r[k]);
                        held[nheld++] = pushed_r[k];
                        if (pushed_n[k] == 4) {
                            busy_add(g, pushed_r[k] + 1);
                            held[nheld++] = pushed_r[k] + 1;
                        }
                    }
                } else {
                    for (k = npushed - 1; k >= 0; k--) {
                        if (pushed_n[k] == 4) {
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k] + 1);
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
                            busy_add(g, pushed_r[k]);
                            busy_add(g, pushed_r[k] + 1);
                            held[nheld++] = pushed_r[k];
                            held[nheld++] = pushed_r[k] + 1;
                        } else {
                            g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
                            busy_add(g, pushed_r[k]);
                            held[nheld++] = pushed_r[k];
                        }
                        sp_shift(g, -pushed_n[k]);
                    }
                    npushed = 0;
                }
            }
        }
    }
    /* POPLATE: the pushed call-containing arguments are popped after all the others are in place */
    if (F.POPLATE) {
        int k;
        for (k = npushed - 1; k >= 0; k--) {
            if (pushed_n[k] == 4) {
                g_emitf(g, "mov r%d, [r0+]", pushed_r[k] + 1);
                g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
            } else
                g_emitf(g, "mov r%d, [r0+]", pushed_r[k]);
            sp_shift(g, -pushed_n[k]);
        }
        npushed = 0;
    }
    for (i = 0; i < nheld; i++) busy_del(g, held[i]);
    if (ncall_t) {
        /* NCALLI with arguments: the code address goes to a register the arguments do not use */
        Op op;
        int r, k;
        for (k = 0; k < ri; k++) busy_add(g, 12 + k);
        op = g_expr(g, ncall_t, 2, -1, 0);
        r = g_to_some_reg(g, op, 2, 0);
        for (k = 0; k < ri; k++) busy_del(g, 12 + k);
        g_emitf(g, "calli cc_UC, [r%d]", r);
        g_free(g, op_reg(r, 2));
        clobber_caller(g);
        cache_clear(g);
        g->has_flags = 0;
        return;
    }
    if (indirect) {
        if (F.HUGEFPC && nk(nm, NK_ArrayRef) && nk(nm->name_n, NK_ID) && nk(nm->subscript, NK_ID)) {
            Var *av = g_lookup(g, nm->name_n->name);
            Var *iv = g_lookup(g, nm->subscript->name);
            if (av && !strcmp(av->where, "mem") && av->addr >= 0x4000 && av->addr < 0x8000 &&
                iv && !strcmp(iv->where, "reg") && iv->ty && iv->ty->size == 1) {
                unsigned ph = 0xEC000u + ((unsigned)av->addr & 0x3FFFu);
                g_emitf(g, "mov r4, #0x%04X", ph & 0xFFFFu);
                g_emitf(g, "mov r5, #0x%04X", (ph >> 16) & 0xFFFFu);
                g_emitf(g, "movbz r2, %s", cc_rname(iv->reg, 1));
                g_emit(g, "shl r2, #2");
                g_emit(g, "mov r3, #0");
                g_emit(g, "add r4, r2");
                g_emit(g, "addc r5, r3");
                g_emit(g, cc_helper_calls(0x0B, 0xFBB4));
                g_emitf(g, "mov DPP0, #0x%04X", DPP[0] & 0xFFFF);
                g_emit(g, "mov r4, r10");
                g_emit(g, "mov r5, r11");
                g_emit(g, cc_helper_calls(0x0B, 0xFBAE));
                clobber_caller(g);
                cache_clear(g);
                g->has_flags = 0;
                return;
            }
        }
        int raised = 0;
        g->fpcall = 1;
        CC_TRY(jf) { g_lpair(g, nm, 4); }
        CC_CATCH(jf) { raised = 1; }
        CC_END;
        g->fpcall = 0;
        if (raised) cc_reraise();
        {
            char hbuf[64];
            int ic = cc_opt_icall();
            snprintf(hbuf, sizeof hbuf, "%s", cc_helper_calls((ic >> 16) & 0xFF, ic & 0xFFFF));
            g_emit(g, hbuf);
        }
        clobber_caller(g);
        busy_del(g, 4);
        busy_del(g, 5);
        cache_clear(g);
        g->has_flags = 0;
        return;
    }
    {
        int off = 0, seg = 0, o16 = 0, me = 0;
        const char *dist = F.FNDIST && map_has(&g_fndist, name) ? map_get(&g_fndist, name) : NULL;
        cc_func_target(name, &off, &seg, &o16);
        if (dist && strcmp(dist, "far") == 0)
            g_emitf(g, "calls 0x%02X:0x%04X", seg & 0xFF, o16 & 0xFFFF);
        else if (strncmp(name, "n_", 2) == 0 && F.CALLRB && fname_off(g->fname, &me) &&
            me >= 0x8000 && me < 0xA000 && off < me && me - off < (F.BACKWARD_CALL_LIMIT ? F.BACKWARD_CALL_LIMIT : 0xC0))
            g_emitf(g, "callr 0x%05X", off);
        else if (strncmp(name, "n_", 2) == 0)
            g_emitf(g, "calla cc_UC, 0x%05X", off);
        else
            g_emitf(g, "calls 0x%02X:0x%04X", seg & 0xFF, o16 & 0xFFFF);
    }
    if (stk_bytes > 0) {
        if (stk_bytes <= 15) g_emitf(g, "add r0, #%d", stk_bytes);
        else g_emitf(g, "add r0, #0x%04X", stk_bytes & 0xFFFF);
        sp_shift(g, -stk_bytes);
    }
    clobber_caller(g);
    cache_clear(g);
    g->has_flags = 0;
}
int g_is_simple(Gen *g, Node *e) {
    int c = 0;
    if (!e) return 0;
    if (F.SIMPLE_DEREF && is_unop(e, "*") && e->expr && nk(e->expr, NK_ID)) {
        Var *v = map_get(&g->vars, e->expr->name);
        if (v && strcmp(v->where, "reg") == 0) return 1;
    }
    if (nk(e, NK_Constant) || nk(e, NK_ID)) return 1;
    return cval(e, &c);
}

static int id_cached(Gen *g, Var *v) {
    int prev = -1;
    if (v->ty && v->ty->is_vol) return -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (!c) continue;
        if (g->wid_rv && strcmp(c->kind, "var") == 0 && strcmp(c->name, v->name) == 0 &&
            (cache_how_is(c, "ld") || cache_how_is(c, "rom")) &&
            !(F.WIDFR && v->frame))
            continue;
        if (g->nocache_name && strcmp(v->name, g->nocache_name) == 0) break;
        if (F.LOGRLD && g->logr && v->ty && v->ty->size == 2 && strcmp(v->where, "mem") == 0 && !v->frame)
            break;
        if (strcmp(c->kind, "var") == 0 && strcmp(c->name, v->name) == 0 &&
            (!busy_has(g, r) || hold_has(g, r) || g->fshold[r])) {
            g->fshold[r] = NULL;
            busy_add(g, r);
            if (v->frame && !(F.CHOLDPTR && strs_has(&g->ovf_homes, v->name) && !(v->ty && ty_is_ptr(v->ty))) &&
                !(F.HOMEPTRC && strs_has(&g->ovf_homes, v->name)))
                g_hold(g, r);
            return r;
        }
    }
    return -1;
}

static int cval_is(Node *e) {
    int v = 0;
    return cval(e, &v);
}
static int op_addsub(const char *op) { return op && (!strcmp(op, "+") || !strcmp(op, "-")); }
static int op_bit5(const char *op) {
    return op && (!strcmp(op, "+") || !strcmp(op, "-") || !strcmp(op, "&") || !strcmp(op, "|") || !strcmp(op, "^"));
}
static int op_logic3(const char *op) {
    return op && (!strcmp(op, "&") || !strcmp(op, "|") || !strcmp(op, "^"));
}
static int op_shift(const char *op) { return op && (!strcmp(op, "<<") || !strcmp(op, ">>")); }
static int op_arith(const char *op) {
    return op_bit5(op) || op_shift(op) || (op && !strcmp(op, "*"));
}
static int op_arith_div(const char *op) {
    return op_arith(op) || (op && (!strcmp(op, "/") || !strcmp(op, "%")));
}
static int tnest_has(Gen *g, Node *e) {
    int i;
    for (i = 0; i < g->ntnest; i++) if (g->tnest[i] == e) return 1;
    return 0;
}
static void k_label(char *dst, size_t n, const char *src) {
    const char *p = src ? strstr(src, "_L") : NULL;
    if (!p) {
        snprintf(dst, n, "%s", src ? src : "");
        return;
    }
    snprintf(dst, n, "%.*s_K%s", (int)(p - src), src, p + 2);
}
static Op as_byte(Op x) {
    Op y;
    if (strcmp(x.kind, "reg") != 0 || x.size != 2) return x;
    y = op_reg(x.val, 1);
    y.sign = x.sign;
    return y;
}
static void emit_ext_into(Gen *g, Op m, int r) {
    char rn[16];
    copy_rname(rn, sizeof rn, r, 2);
    g_emitf(g, "%s %s, [0x%04X]", m.sign ? "movbs" : "movbz", rn, m.val & 0xFFFF);
}

static int take_byteof(Gen *g, Node *e, Op *out) {
    int sub = 0;
    Node *nm, *u;
    Var *v;
    Type *pt;
    if (!F.BYTEOF || !nk(e, NK_ArrayRef) || !cval(e->subscript, &sub)) return 0;
    nm = e->name_n;
    if (!nk(nm, NK_Cast)) return 0;
    u = nm->expr;
    if (!is_unop(u, "&") || !nk(u->expr, NK_ID)) return 0;
    v = map_get(g->globals, u->expr->name);
    if (!v || strcmp(v->where, "mem") != 0 || map_has(&g->vars, u->expr->name) || v->has_page) return 0;
    pt = cc_type(nm->to_type, g->typedefs);
    if (!pt || !pt->base || pt->base->size != 1) return 0;
    *out = op_mem((v->addr + sub) & 0xFFFF, 1);
    out->sign = pt->base->sign;
    out->ty = pt->base;
    return 1;
}
static void symk_add(Gen *g, int addr) {
    /* SYMADDRK: remember the address of an internal-RAM object (not an SFR) */
    addr &= 0xFFFF;
    if (!F.SYMADDRK || addr < 0xF200 || addr >= 0xFE00 || g->nsymk >= 16) return;
    g->symk[g->nsymk++] = addr;
}
static int take_arrfold(Gen *g, Node *e, Op *out) {
    int c = 0, esz;
    Var *v;
    if (!F.ARRFOLD || !is_binop(e, "+") || !nk(e->left, NK_ID) || !cval(e->right, &c)) return 0;
    v = map_get(g->globals, e->left->name);
    if (!v || strcmp(v->where, "mem") != 0 || !v->ty || strcmp(v->ty->kind, "array") != 0 ||
        !v->ty->base || v->has_page || map_has(&g->vars, e->left->name))
        return 0;
    esz = v->ty->base->size ? v->ty->base->size : 1;
    *out = op_imm((v->addr + c * esz) & 0xFFFF, 2, NULL);
    symk_add(g, v->addr + c * esz);
    return 1;
}
static int take_addrfold(Gen *g, Node *e, Op *out) {
    /* &x + c / &x - c on a global object at a fixed address is one immediate, scaled by the object size */
    int c = 0, esz;
    Var *v;
    if (!F.ADDRFOLD || !(is_binop(e, "+") || is_binop(e, "-")) || !is_unop(e->left, "&") || !nk(e->left->expr, NK_ID) ||
        !cval(e->right, &c))
        return 0;
    v = map_get(g->globals, e->left->expr->name);
    if (!v || strcmp(v->where, "mem") != 0 || !v->ty || v->has_page || map_has(&g->vars, e->left->expr->name)) return 0;
    esz = v->ty->size ? v->ty->size : 1;
    if (is_binop(e, "-")) c = -c;
    *out = op_imm((v->addr + c * esz) & 0xFFFF, 2, NULL);
    symk_add(g, v->addr + c * esz);
    return 1;
}
static int take_pdnarrow(Gen *g, Node *e, int size, Op *out) {
    Node *pd;
    Type *lt;
    int k = 0, t, d;
    Op rc, l;
    if (!F.PDNARROW || size != 1 || !op_addsub(e->op) || !nk(e, NK_BinaryOp) || !cval(e->right, &k)) return 0;
    pd = e->left;
    if (!is_binop(pd, "-") || !is_unop(pd->right, "&")) return 0;
    lt = g_etype(g, pd->left);
    (void)g_etype(g, pd->right);
    if (!ty_is_ptr(lt) || base_sz(lt) != 1) return 0;
    rc = g_expr(g, pd->right, 2, -1, 0);
    t = g_alloc(g, 2, 0, 1);
    g_to_reg(g, rc, t, 2, 0);
    g_clobber(g, t);
    busy_add(g, t);
    l = g_expr(g, pd->left, 2, -1, 0);
    if (strcmp(l.kind, "reg") != 0) l = op_reg(g_to_some_reg(g, l, 2, 0), 2);
    d = g_alloc(g, 2, 0, 1);
    g_emitf(g, "mov r%d, r%d", d, l.val);
    g_clobber(g, d);
    g_emitf(g, "sub r%d, r%d", d, t);
    g_free(g, op_reg(t, 2));
    g_alu(g, e->op, op_reg(d, 2), op_imm(k, 2, NULL), 2, 0);
    g_clobber(g, d);
    set_flags(g, d);
    *out = regty(d, 1, 0, type_new("int", 1, 0));
    return 1;
}
static int take_ptrdiff(Gen *g, Node *e, int want, Op *out) {
    Type *lt, *rt;
    Op l, rhs;
    int d, es, sr;
    if (!F.PTRDIFF || !is_binop(e, "-")) return 0;
    lt = g_etype(g, e->left);
    rt = g_etype(g, e->right);
    if (!(ty_ptr_or_arr(lt) && ty_ptr_or_arr(rt) && lt->base && base_sz(lt) > 1)) return 0;
    l = g_expr(g, e->left, 2, -1, 0);
    d = g_to_owned_reg(g, l, 2, -1, 0);
    busy_add(g, d);
    rhs = g_expr(g, e->right, 2, -1, 0);
    if (strcmp(rhs.kind, "imm") == 0) {
        int t = !busy_has(g, 2) ? 2 : g_alloc(g, 2, 0, 1);
        busy_add(g, t);
        g_to_reg(g, rhs, t, 2, 0);
        g_clobber(g, t);
        rhs = op_reg(t, 2);
    }
    g_alu(g, "-", op_reg(d, 2), rhs, 2, 0);
    g_free(g, rhs);
    es = lt->base->size;
    if ((es & (es - 1)) == 0) {
        int sh = 0;
        while ((1 << sh) < es) sh++;
        if (sh) g_emitf(g, "shr r%d, #%d", d, sh);
        set_flags(g, d);
        if (F.PDSUBM && !(want >= 0 && reg_has(g, want)) && strcmp(rhs.kind, "reg") == 0 && !reg_has(g, rhs.val))
            g_setdesc(g, rhs.val, "@pdsub", 2, "st", NULL);
        *out = regty(d, 2, 1, type_new("int", 2, 1));
        return 1;
    }
    sr = g_alloc(g, 2, rbit(d), 1);
    if (es >= 16) g_emitf(g, "mov r%d, #0x%04X", sr, (unsigned)es & 0xFFFF);
    else g_emitf(g, "mov r%d, #%d", sr, es);
    g_emitf(g, "mov [0xFE0E], r%d", d);
    g_emitf(g, "divu r%d", sr);
    g_emitf(g, "mov r%d, [0xFE0E]", d);
    g_free(g, op_reg(sr, 2));
    g_clobber(g, d);
    g_clobber(g, sr);
    set_flags(g, d);
    if (F.PDSUBM && !(want >= 0 && reg_has(g, want)) && strcmp(rhs.kind, "reg") == 0 && !reg_has(g, rhs.val))
        g_setdesc(g, rhs.val, "@pdsub", 2, "st", NULL);
    if (want >= 0 && reg_has(g, want)) {
        g_setdesc(g, sr, "@pdiv", 2, "st", NULL);
        if (strcmp(rhs.kind, "reg") == 0 && !reg_has(g, rhs.val))
            g_setdesc(g, rhs.val, "@pdsub", 2, "st", NULL);
        g_setdesc(g, d, "@pdq", 2, "st", NULL);
    }
    *out = regty(d, 2, 1, type_new("int", 2, 1));
    return 1;
}

/* NEGRVSH: 'm << k' with m a plain word variable in memory (casts aside) and k a constant */
static int negrvsh_ok(Gen *g, Node *e) {
    Node *l;
    Var *v;
    int k;
    while (nk(e, NK_Cast)) e = e->expr;
    if (!is_binop(e, "<<") || !cval(e->right, &k)) return 0;
    l = e->left;
    while (nk(l, NK_Cast)) l = l->expr;
    v = nk(l, NK_ID) ? g_lookup(g, l->name) : NULL;
    return v && strcmp(v->where, "mem") == 0 && !v->frame && !v->has_page && v->ty && v->ty->size == 2 &&
           strcmp(v->ty->kind, "array") != 0;
}

static int expr_unary(Gen *g, Node *e, int size, int want, int narrow, Op *out) {
    if (is_unop(e, "-") || is_unop(e, "~")) {
        Type *ty = g_etype(g, e);
        Type *ety = g_etype(g, e->expr);
        int word = F.CPLW && ety->size == 2 &&
                   !(nk(e->expr, NK_ID) && strcmp(g_lookup(g, e->expr->name)->where, "reg") == 0);
        int sz = (narrow && size == 1 && !word) ? 1 : (ty->size > 2 ? ty->size : 2);
        /* NEGIDX: a word read through a register (array element, pointer member) negated into an argument
         * register is loaded straight into it */
        int nw = (want >= 0 && param_reg(want) && sz == 2 &&
                  ((F.NEGWANT && nk(e->expr, NK_BinaryOp)) ||
                   (F.NEGIDX && ety->size == 2 && g->has_cur_arg && g->cur_arg == want && (nk(e->expr, NK_ArrayRef) ||
                    (nk(e->expr, NK_StructRef) && e->expr->op && !strcmp(e->expr->op, "->")))))) ? want : -1;
        Op x;
        /* NEGRV: a word read through a pointer register (pointer member, array element) and negated into a word
           register variable is loaded straight into it and negated there (f_34C8C 0x34DEA: mov r9, [r7+#0x0038];
           neg r9) */
        if (F.NEGRV && nw < 0 && sz == 2 && ety->size == 2 && want >= 8 && reg_has(g, want) &&
            (nk(e->expr, NK_ArrayRef) || (nk(e->expr, NK_StructRef) && e->expr->op && !strcmp(e->expr->op, "->"))))
            nw = want;
        /* NEGRVSH: so is a word variable in memory shifted left by a constant, computed in the register variable
           and negated there (069 f_5640E 0x56F9E: mov r9, [0x00E4]; shl r9, #6; neg r9) */
        if (F.NEGRVSH && nw < 0 && sz == 2 && ety->size == 2 && want >= 6 && reg_has(g, want) && negrvsh_ok(g, e->expr))
            nw = want;
        if (F.NEGRVBIN && nw < 0 && sz == 2 && ety->size == 2 && want >= 6 && reg_has(g, want) &&
            nk(e->expr, NK_BinaryOp) && e->expr->op &&
            (!strcmp(e->expr->op, "&") || !strcmp(e->expr->op, "|") || !strcmp(e->expr->op, "^")) &&
            nk(e->expr->left, NK_ID) && nk(e->expr->right, NK_ID)) {
            Var *lv = g_lookup(g, e->expr->left->name), *rv = g_lookup(g, e->expr->right->name);
            if (lv && rv && !strcmp(lv->where, "reg") && !strcmp(rv->where, "reg") &&
                lv->reg != want && rv->reg != want)
                nw = want;
        }
        x = g_expr(g, e->expr, sz, nw, narrow && sz == 1);
        if (F.NEGRV && nw >= 8 && nw == want && strcmp(x.kind, "reg") == 0 && x.val != want && x.val < 8 &&
            !reg_has(g, x.val) && g->nout > 0) {
            char pfx[24];
            const char *l = g->out[g->nout - 1];
            while (*l == ' ' || *l == '	') l++;
            snprintf(pfx, sizeof pfx, "mov r%d, [", x.val);
            if (strncmp(l, pfx, strlen(pfx)) == 0) {
                char *rest = cc_strdup(l + strlen(pfx) - 1);
                g_out_pop(g);
                g_free(g, x);
                busy_del(g, x.val);
                g_clobber(g, x.val);
                g_emitf(g, "mov r%d, %s", want, rest);
                busy_add(g, want);
                x = op_reg(want, 2);
            }
        }
        int r;
        char rn[16];
        Cache *cc;
        if (F.NEGBWANT && sz == 2 && x.size == 1 &&
            ((want >= 6 && reg_has(g, want)) || (want >= 0 && param_reg(want) && !busy_has(g, want))) &&
            (strcmp(x.kind, "mem") == 0 || (strcmp(x.kind, "reg") == 0 && x.val < 8 && x.val != want))) {
            /* NEGBWANT: a byte negated (or complemented) into a word register variable is extended into it */
            g_to_reg(g, x, want, 2, 0);
            g_free(g, x);
            busy_add(g, want);
            x = op_reg(want, 2);
        } else if (strcmp(x.kind, "reg") == 0 && x.size < sz) x = g_widen(g, x, sz, -1);
        else if (strcmp(x.kind, "mem") == 0 && x.size < sz) {
            r = g_alloc(g, 2, 0, 1);
            emit_ext_into(g, x, r);
            x = op_reg(r, 2);
        }
        cc = strcmp(x.kind, "reg") == 0 ? cache_get(g, x.val) : NULL;
        if (F.NEGCOPY && want >= 0 && param_reg(want) && strcmp(x.kind, "reg") == 0 && !reg_has(g, x.val) &&
            x.val != want && !busy_has(g, want) && cc && strcmp(cc->kind, "var") == 0 && cache_how_is(cc, "st") &&
            sz == 2) {
            busy_add(g, want);
            g_emitf(g, "mov r%d, r%d", want, x.val);
            g_free(g, x);
            r = want;
        } else {
            r = g_to_owned_reg(g, x, sz, want, 0);
        }
        copy_rname(rn, sizeof rn, r, sz);
        g_emitf(g, "%s%s %s", !strcmp(e->op, "-") ? "neg" : "cpl", sz == 1 ? "b" : "", rn);
        g_clobber(g, r);
        set_flags(g, r);
        *out = regty(r, sz, ty->sign, ty);
        return 1;
    }
    if (is_unop(e, "&") && nk(e->expr, NK_ID)) {
        Var *v = g_lookup(g, e->expr->name);
        if (v->frame) {
            int off = v->addr - 0x10000;
            int r = (want >= 0 && !busy_has(g, want)) ? want : g_alloc(g, 2, 0, 1);
            busy_add(g, r);
            if (off) {
                if (off <= 15) g_emitf(g, "mov r%d, #%d", r, off);
                else g_emitf(g, "mov r%d, #0x%04X", r, (unsigned)off & 0xFFFF);
                g_emitf(g, "add r%d, r0", r);
            } else {
                g_emitf(g, "mov r%d, r0", r);
            }
            g_clobber(g, r);
            *out = regty(r, 2, 0, type_ptr(v->ty, 0, 0));
            return 1;
        }
        addr_imm_add(g, v->addr, e->expr->name, v->has_page, v->page);
        if (!v->has_page) symk_add(g, v->addr);
        *out = op_imm(v->addr, 2, NULL);
        return 1;
    }
    if (F.ELEMADDRP && is_unop(e, "&") && nk(e->expr, NK_ArrayRef) && !nk(e->expr->name_n, NK_ID)) {
        /* &p[i] through a pointer value (such as &s->member[i]): the scaled index first, then a copy of the base
         * register with the index added, then a member offset */
        Node *b = e->expr->name_n, *q = b;
        Type *bt = g_etype(g, b);
        int off = 0, esz, r;
        Op ix, qo;
        if (!bt || !ty_is_ptr(bt) || bt->is_far || bt->is_huge || !bt->base || bt->base->size <= 0)
            cc_raise("&p[i]: needs a near pointer");
        esz = bt->base->size;
        if (nk(b, NK_Cast) && nk(b->expr, NK_BinaryOp) && !strcmp(b->expr->op, "+") && nk(b->expr->left, NK_Cast) &&
            cval(b->expr->right, &off))
            q = b->expr->left->expr;          /* (byte *)p + member offset */
        else
            off = 0;
        {
            Node *ie = n_cast_t(type_new("int", 2, 0), e->expr->subscript);
            if (esz > 1) ie = n_binop("*", ie, n_int(esz));
            ix = g_expr(g, ie, 2, -1, 0);
        }
        if (strcmp(ix.kind, "reg") != 0) ix = regty(g_to_some_reg(g, ix, 2, 1), 2, 0, NULL);
        busy_add(g, ix.val);
        qo = g_expr(g, q, 2, -1, 0);
        if (F.ELEMADDRW && strcmp(qo.kind, "imm") == 0) {
            int tw = (want >= 0) ? want : (g->has_arg_want ? g->arg_want : -1);
            r = (tw >= 0 && !busy_has(g, tw)) ? tw : g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, #0x%04X", r, (unsigned)qo.val & 0xFFFF);
            g_emitf(g, "add r%d, r%d", r, ix.val);
        } else {
            if (strcmp(qo.kind, "reg") != 0) qo = regty(g_to_some_reg(g, qo, 2, 1), 2, 0, NULL);
            busy_add(g, qo.val);
            r = (want >= 0 && !busy_has(g, want)) ? want : g_alloc(g, 2, 0, 1);
            busy_del(g, qo.val);
            g_free(g, qo);
            g_emitf(g, "mov r%d, r%d", r, qo.val);
            g_emitf(g, "add r%d, r%d", r, ix.val);
        }
        if (off && off <= 15) g_emitf(g, "add r%d, #%d", r, off);
        else if (off) g_emitf(g, "add r%d, #0x%04X", r, (unsigned)off & 0xFFFF);
        busy_del(g, ix.val);
        g_free(g, ix);
        busy_add(g, r);
        g_clobber(g, r);
        *out = regty(r, 2, 0, type_ptr(bt->base, 0, 0));
        return 1;
    }
    if (F.ELEMADDR && is_unop(e, "&") && nk(e->expr, NK_ArrayRef) && nk(e->expr->name_n, NK_ID)) {
        /* &array[i] of a near array: the scaled index first, then the base added to it */
        Var *v = g_lookup(g, e->expr->name_n->name);
        int k = 0;
        if (v && strcmp(v->where, "mem") == 0 && !v->has_page && v->ty && v->ty->base &&
            (v->ty->base->size == 1 || (F.ELEMADDRW && v->ty->base->size > 1))) {
            int esz = v->ty->base->size;
            Op ix;
            int r;
            if (cval(e->expr->subscript, &k)) {
                *out = op_imm(v->addr + k * esz, 2, NULL);
                return 1;
            }
            {
                Node *ie = n_cast_t(type_new("int", 2, 0), e->expr->subscript);
                if (esz > 1) ie = n_binop("*", ie, n_int(esz));
                ix = g_expr(g, ie, 2, -1, 0);
            }
            if (strcmp(ix.kind, "reg") != 0) ix = regty(g_to_some_reg(g, ix, 2, 1), 2, 0, NULL);
            busy_add(g, ix.val);
            { int tw = (want >= 0) ? want : (g->has_arg_want ? g->arg_want : -1);
              r = (F.ELEMADDRW && tw >= 0 && !busy_has(g, tw)) ? tw : g_alloc(g, 2, 0, 1); }
            busy_add(g, r);
            g_emitf(g, "mov r%d, #0x%04X", r, (unsigned)v->addr & 0xFFFF);
            g_emitf(g, "add r%d, r%d", r, ix.val);
            g_free(g, ix);
            g_clobber(g, r);
            *out = regty(r, 2, 0, type_ptr(v->ty->base, 0, 0));
            return 1;
        }
    }
    return 0;
}

static int expr_cast(Gen *g, Node *e, int size, int want, Op *out) {
    Type *to;
    if (!nk(e, NK_Cast)) return 0;
    if (F.BCALLV && nk(e->expr, NK_FuncCall) && nk(e->expr->name_n, NK_ID) &&
        !map_has(&g_inlines, e->expr->name_n->name) && ty_is_bit(g_etype(g, e->expr)) &&
        cc_type(e->to_type, g->typedefs)->size == 2) {
        int r;
        g_free(g, g_expr(g, e->expr, 2, -1, 0));
        r = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #0", r);
        g_emitf(g, "bmov r%d.0, PSW.6", r);
        g_clobber(g, r);
        *out = op_reg(r, 2);
        return 1;
    }
    if (nk(e->expr, NK_ID) && ty_is_bit(g_lookup(g, e->expr->name)->ty)) {
        Var *v = g_lookup(g, e->expr->name);
        int r;
        if (F.BITVC) {
            char saved[16];
            int had = class_push(g, "const", saved, sizeof saved);
            volatile int raised = 0;
            volatile int rv = 0;
            CC_TRY(jf) { rv = g_alloc(g, 1, 0, 1); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            class_pop(g, had, saved);
            if (raised) cc_reraise();
            r = rv;
        } else {
            r = g_alloc(g, 1, 0, 1);
        }
        g_emitf(g, "movb rl%d, #0", r);
        g_emitf(g, "bmov r%d.0, 0x%04X.%d", r, v->addr & 0xFFFF, v->bit);
        g_clobber(g, r);
        *out = op_reg(r, 1);
        return 1;
    }
    if (F.BYTEPAR2 && g->bcl == e && nk(e->expr, NK_ID)) {
        Var *bv;
        int sg, t;
        char rn[16];
        g->bcl = NULL;
        bv = g_lookup(g, e->expr->name);
        sg = cc_type(e->to_type, g->typedefs)->sign;
        t = g_alloc(g, 1, 0, 1);
        copy_rname(rn, sizeof rn, t, 1);
        g_emitf(g, "movb %s, [0x%04X]", rn, bv->addr & 0xFFFF);
        g_clobber(g, t);
        if (!g->has_arg_want) {
            *out = op_reg(t, 1);
            out->sign = sg;
            return 1;
        }
        g_free(g, op_reg(t, 1));
        copy_rname(rn, sizeof rn, t, 1);
        g_emitf(g, "%s r%d, %s", sg ? "movbs" : "movbz", g->arg_want, rn);
        busy_add(g, g->arg_want);
        g_clobber(g, g->arg_want);
        set_flags(g, g->arg_want);
        *out = op_reg(g->arg_want, 2);
        out->sign = sg;
        return 1;
    }
    to = cc_type(e->to_type, g->typedefs);
    if (F.FNADDR && to->size == 2 && nk(e->expr, NK_ID) && g_lookup(g, e->expr->name) &&
        strcmp(g_lookup(g, e->expr->name)->where, "func") == 0) {
        /* FNADDR: (uint16)function is the function's address */
        *out = g_expr(g, e->expr, 2, want, 0);
        return 1;
    }
    if (F.FRNARROW && to->size == 1 && nk(e->expr, NK_ID)) {
        Var *fv = g_lookup(g, e->expr->name);
        if (fv->frame && fv->ty && fv->ty->size == 2 &&
            !(fv->has_live && home_has(g, fv->live_reg) && !g->in_args)) {
            int r = (want >= 0 && want < 8 && !busy_has(g, want)) ? want : g_alloc(g, 1, 0, 1);
            char rn[16];
            busy_add(g, r);
            copy_rname(rn, sizeof rn, r, 1);
            g_emitf(g, "movb %s, [0x%05X]", rn, (unsigned)fv->addr & 0x1FFFF);
            g_clobber(g, r);
            *out = op_reg(r, 1);
            out->sign = to->sign;
            return 1;
        }
    }
    if (F.SCAST && to->size == 1 && to->sign && nk(e->expr, NK_ID)) {
        Var *bv = g_lookup(g, e->expr->name);
        if (strcmp(bv->where, "mem") == 0 && bv->ty && bv->ty->size == 1 && !bv->ty->sign && !bv->has_page &&
            !bv->frame) {
            int r = g_alloc(g, 1, 0, 1);
            char rn[16];
            copy_rname(rn, sizeof rn, r, 1);
            g_emitf(g, "movb %s, [0x%04X]", rn, bv->addr & 0xFFFF);
            g_clobber(g, r);
            set_flags(g, r);
            if (size == 2 && want >= 0 && param_reg(want) && !busy_has(g, want) && g->has_arg_want &&
                want == g->arg_want) {
                g_free(g, op_reg(r, 1));
                busy_add(g, want);
                copy_rname(rn, sizeof rn, r, 1);
                g_emitf(g, "movbs r%d, %s", want, rn);
                g_clobber(g, want);
                set_flags(g, want);
                *out = op_reg(want, 2);
                out->sign = 1;
                return 1;
            }
            *out = op_reg(r, 1);
            out->sign = 1;
            return 1;
        }
    }
    {
        int pass = (to->size == 2 && (g_etype(g, e->expr)->size == 2 ||
                    (F.LTRARG && g_etype(g, e->expr)->size == 4 && nk(e->expr, NK_ID) &&
                     want >= 0 && param_reg(want)))) ? want : -1;
        Op op = g_expr(g, e->expr, to->size, pass, to->size == 1);
        if (strcmp(op.kind, "imm") == 0) {
            *out = op;
            return 1;
        }
        if (to->size > op.size && strcmp(op.kind, "mem") == 0) {
            *out = op;
            return 1;
        }
        if (to->size > op.size && F.CALLWANT && op.callres && want >= 0 && param_reg(want) && !busy_has(g, want)) {
            busy_del(g, 4);
            busy_add(g, want);
            g_emitf(g, "%s r%d, rl4", op.sign ? "movbs" : "movbz", want);
            g_clobber(g, want);
            set_flags(g, want);
            *out = op_reg(want, 2);
            out->sign = op.sign;
            return 1;
        }
        if (to->size > op.size && F.ARGWID && strcmp(op.kind, "reg") == 0 && want >= 0 && g->has_arg_want &&
            want == g->arg_want && !busy_has(g, want) && op.val < 8) {
            char rn[16];
            g_free(g, op);
            busy_add(g, want);
            copy_rname(rn, sizeof rn, op.val, 1);
            g_emitf(g, "%s r%d, %s", op.sign ? "movbs" : "movbz", want, rn);
            g_clobber(g, want);
            set_flags(g, want);
            *out = op_reg(want, 2);
            out->sign = op.sign;
            return 1;
        }
        if (to->size > op.size) {
            int w = (want >= 0 && g->has_cur_rv_target && g->cur_rv_target == want) ? want : -1;
            *out = g_widen(g, op, to->size, w);
            return 1;
        }
        if (to->size) op.size = op.size < to->size ? op.size : to->size;
        op.sign = to->sign;
        *out = op;
        return 1;
    }
}

static int expr_deref(Gen *g, Node *e, int want, Op *out) {
    if (is_unop(e, "*") && e->expr && is_unop(e->expr, "p++") && nk(e->expr->expr, NK_ID) &&
        strcmp(g_lookup(g, e->expr->expr->name)->where, "reg") == 0) {
        Type *ty = g_etype(g, e);
        if (ty->size == 1 || ty->size == 2) {
            Var *pv = g_lookup(g, e->expr->expr->name);
            int r;
            char rn[16];
            if (want >= 0 && reg_has(g, want) && !busy_tmp_has(g, want) && (ty->size == 2 || want < 8) &&
                rv_assign_is(g, want)) {
                r = want;
                busy_add(g, r);
            } else if (F.PINCARG && g->has_cur_arg && want == g->cur_arg && param_reg(want) && !busy_has(g, want) &&
                       ty->size == 2) {
                /* PINCARG: *p++ as a word call argument is read straight into its argument register */
                r = want;
                busy_add(g, r);
            } else {
                r = g_alloc(g, ty->size, 0, 1);
            }
            copy_rname(rn, sizeof rn, r, ty->size);
            if (F.HUGEPINCR && pv->ty && ty_is_ptr(pv->ty) && pv->ty->is_huge) {
                /* HUGEPINCR: *p++ of a huge register pointer reads through EXTS and steps the pair */
                if (F.COPY_HUGE_POSTINCREMENT_POINTERS) {
                    LVal t = g_lalloc(g, -1);
                    g_emitf(g, "mov r%d, r%d", t.lo, pv->reg);
                    g_emitf(g, "mov r%d, r%d", t.hi, pv->reg + 1);
                    g_emitf(g, "add r%d, #%d", pv->reg, ty->size);
                    g_emitf(g, "addc r%d, #0", pv->reg + 1);
                    g_emitf(g, "exts r%d, #1", t.hi);
                    g_emitf(g, "%s %s, [r%d]", ty->size == 1 ? "movb" : "mov", rn, t.lo);
                    g_clobber(g, t.lo);
                    g_clobber(g, t.hi);
                    g_lfree(g, t);
                } else {
                    g_emitf(g, "exts r%d, #1", pv->reg + 1);
                    g_emitf(g, "%s %s, [r%d]", ty->size == 1 ? "movb" : "mov", rn, pv->reg);
                    g_emitf(g, "add r%d, #%d", pv->reg, ty->size);
                    g_emitf(g, "addc r%d, #0", pv->reg + 1);
                }
                g_clobber(g, pv->reg);
                g_clobber(g, pv->reg + 1);
                clr_flags(g);
                *out = regty(r, ty->size, ty->sign, ty);
                return 1;
            }
            g_emitf(g, "%s %s, [r%d+]", ty->size == 1 ? "movb" : "mov", rn, pv->reg);
            g_clobber(g, pv->reg);
            clr_flags(g);
            *out = regty(r, ty->size, ty->sign, ty);
            return 1;
        }
    }
    if (F.FARPINC && is_unop(e, "*") && e->expr && is_unop(e->expr, "p++") && nk(e->expr->expr, NK_ID)) {
        /* FARPINC: *p++ of a far pointer in the frame: load pair, step offset in a scratch register and store
         * back, then read through EXTP */
        Var *pv = g_lookup(g, e->expr->expr->name);
        Type *ty = g_etype(g, e);
        if (pv && ((strcmp(pv->where, "home") == 0 && pv->has_addr) || pv->frame) && pv->ty && ty_is_ptr(pv->ty) && pv->ty->is_far && !pv->ty->is_huge &&
            ty && (ty->size == 1 || ty->size == 2)) {
            LVal p = g_lpair(g, e->expr->expr, -1);
            int t = g_alloc(g, 2, 0, 1);
            int r;
            char rn[16];
            g_emitf(g, "mov r%d, r%d", t, p.lo);
            g_emitf(g, "add r%d, #%d", t, ty->size);
            g_emitf(g, "mov [r0+#0x%04X], r%d", (unsigned)pv->addr & 0xFFFF, t);
            g_clobber(g, t);
            g_free(g, op_reg(t, 2));
            g_invalidate_var(g, pv->name);
            if (want >= 0 && reg_has(g, want) && !busy_tmp_has(g, want) && (ty->size == 2 || want < 8) &&
                rv_assign_is(g, want)) {
                r = want;
                busy_add(g, r);
            } else {
                r = g_alloc(g, ty->size, 0, 1);
            }
            copy_rname(rn, sizeof rn, r, ty->size);
            g_emitf(g, "extp r%d, #1", p.hi);
            g_emitf(g, "%s %s, [r%d]", ty->size == 1 ? "movb" : "mov", rn, p.lo);
            g_lfree(g, p);
            clr_flags(g);
            *out = regty(r, ty->size, ty->sign, ty);
            return 1;
        }
    }
    if (F.HUGEPINC && is_unop(e, "*") && e->expr && is_unop(e->expr, "p++") && nk(e->expr->expr, NK_ID)) {
        /* HUGEPINC: *p++ of a huge pointer in memory or the frame: read through EXTS, step the pair in its
         * registers and store it back */
        Var *pv = g_lookup(g, e->expr->expr->name);
        Type *ty = g_etype(g, e);
        if (pv && strcmp(pv->where, "mem") == 0 && !pv->has_page && pv->ty && ty_is_ptr(pv->ty) && pv->ty->size == 4 &&
            ty && (ty->size == 1 || ty->size == 2)) {
            LVal p = g_lpair(g, e->expr->expr, -1);
            int r;
            char rn[16];
            if (want >= 0 && reg_has(g, want) && !busy_tmp_has(g, want) && (ty->size == 2 || want < 8) &&
                rv_assign_is(g, want)) {
                r = want;
                busy_add(g, r);
            } else {
                r = g_alloc(g, ty->size, 0, 1);
            }
            copy_rname(rn, sizeof rn, r, ty->size);
            g_emitf(g, "exts r%d, #1", p.hi);
            g_emitf(g, "%s %s, [r%d]", ty->size == 1 ? "movb" : "mov", rn, p.lo);
            g_emitf(g, "add r%d, #%d", p.lo, ty->size);
            g_emitf(g, "addc r%d, #0", p.hi);
            g_emitf(g, pv->addr >= 0x10000 ? "mov [0x%05X], r%d" : "mov [0x%04X], r%d", (unsigned)pv->addr & 0x1FFFF, p.lo);
            g_emitf(g, pv->addr >= 0x10000 ? "mov [0x%05X], r%d" : "mov [0x%04X], r%d", (unsigned)(pv->addr + 2) & 0x1FFFF, p.hi);
            g_clobber(g, p.lo);
            g_clobber(g, p.hi);
            g_lfree(g, p);
            g_invalidate_var(g, pv->name);
            clr_flags(g);
            *out = regty(r, ty->size, ty->sign, ty);
            return 1;
        }
    }
    if (F.FRAMEMEM && is_unop(e, "*") && e->expr && nk(e->expr, NK_Cast) && nk(e->expr->expr, NK_ID)) {
        /* FRAMEMEM: *(T *)a of a frame array is its frame slot */
        Var *av = g_lookup(g, e->expr->expr->name);
        Type *ct = cc_type(e->expr->to_type, g->typedefs);
        if (av && av->frame && av->ty && strcmp(av->ty->kind, "array") == 0 && ct && ty_is_ptr(ct) && !ct->is_far &&
            !ct->is_huge && ct->base && (ct->base->size == 1 || ct->base->size == 2)) {
            *out = op_mem(av->addr, ct->base->size);
            out->sign = ct->base->sign;
            out->ty = ct->base;
            return 1;
        }
    }
    if (F.NEARPINCM && is_unop(e, "*") && e->expr && is_unop(e->expr, "p++") && nk(e->expr->expr, NK_ID)) {
        /* NEARPINCM: *p++ of a near pointer held in memory or the frame: the pointer into a register, stepped
         * and stored back, stepped back, then the read through it (ldr_fl_command 0ADFE) */
        Var *pv = g_lookup(g, e->expr->expr->name);
        Type *ty = g_etype(g, e);
        if (pv && strcmp(pv->where, "mem") == 0 && !pv->has_page && pv->ty && ty_is_ptr(pv->ty) && pv->ty->size == 2 &&
            !pv->ty->is_far && !pv->ty->is_huge && ty && (ty->size == 1 || ty->size == 2)) {
            Op p = g_expr(g, e->expr->expr, 2, -1, 0);
            int pr, r;
            char rn[16];
            const char *fmt = pv->addr >= 0x10000 ? "mov [0x%05X], r%d" : "mov [0x%04X], r%d";
            if (strcmp(p.kind, "reg") == 0) pr = p.val;
            else {
                pr = g_alloc(g, 2, 0, 1);
                g_to_reg(g, p, pr, 2, 0);
            }
            busy_add(g, pr);
            g_emitf(g, "add r%d, #%d", pr, ty->size);
            g_emitf(g, fmt, (unsigned)pv->addr & 0x1FFFF, pr);
            g_emitf(g, "sub r%d, #%d", pr, ty->size);
            g_clobber(g, pr);
            g_invalidate_var(g, pv->name);
            if (want >= 0 && !busy_has(g, want) && (ty->size == 2 || want < 8)) {
                r = want;
                busy_add(g, r);
            } else
                r = g_alloc(g, ty->size, 0, 1);
            copy_rname(rn, sizeof rn, r, ty->size);
            g_emitf(g, "%s %s, [r%d]", ty->size == 1 ? "movb" : "mov", rn, pr);
            g_clobber(g, r);
            g_free(g, op_reg(pr, 2));
            clr_flags(g);
            *out = regty(r, ty->size, ty->sign, ty);
            return 1;
        }
    }
    if (nk(e, NK_ArrayRef) && g_etype(g, e) && strcmp(g_etype(g, e)->kind, "array") == 0) {
        /* an element that is itself an array is its address (C semantics: the row decays to a pointer) */
        Op a = g_addr_operand(g, n_binop("+", e->name_n, e->subscript));
        if (strcmp(a.kind, "ind") == 0 && a.disp == 0 && page_reg_of(&a) < 0 && fpage_of(&a) < 0) {
            *out = op_reg(a.val, 2);
            return 1;
        }
        if (strcmp(a.kind, "ind") == 0 && page_reg_of(&a) < 0 && fpage_of(&a) < 0) {
            /* index register + array address: the address into a new register, then add the index */
            int t;
            busy_add(g, a.val);
            t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, #0x%04X", t, a.disp & 0xFFFF);
            g_emitf(g, "add r%d, r%d", t, a.val);
            g_clobber(g, t);
            g_free(g, op_reg(a.val, 2));
            *out = op_reg(t, 2);
            return 1;
        }
        if (strcmp(a.kind, "mem") == 0 && page_reg_of(&a) < 0 && fpage_of(&a) < 0) {
            *out = op_imm(a.val & 0xFFFF, 2, NULL);
            return 1;
        }
        g_free(g, a);
        *out = g_expr(g, n_binop("+", e->name_n, e->subscript), 2, want, 0);
        return 1;
    }
    if (nk(e, NK_ArrayRef) || is_unop(e, "*")) {
        Node *ae = nk(e, NK_ArrayRef) ? n_binop("+", e->name_n, e->subscript) : e->expr;
        Type *ty = g_etype(g, e);
        Op a = g_addr_operand(g, ae);
        int r;
        char rn[16], src[80];
        if (want >= 0 && ty->size == 2 && g->has_cur_arg && g->cur_arg == want && !busy_has(g, want) &&
            !busy_tmp_has(g, want)) {
            r = want;
            busy_add(g, r);
        } else if (want >= 0 && reg_has(g, want) && !busy_tmp_has(g, want) && (ty->size == 2 || want < 8) &&
                   rv_assign_is(g, want)) {
            r = want;
            busy_add(g, r);
        } else if (F.HUGELD && ty->size == 1 && strcmp(a.kind, "ind") == 0 && a.seg >= 0 && g->hugeld_on && cache_get(g, g->hugeld_r) &&
                   !busy_has(g, g->hugeld_r) && !hugeld_extended(g)) {
            /* HUGELD: a byte read through a segment keeps its register against the next such read */
            r = g_alloc(g, 1, 1u << g->hugeld_r, 1);
        } else {
            /* Tell g_protected the load is indexed so CMPROMX (and kin) can see [Rn]/[Rn+#d]. */
            unsigned exm = 0;
            if (strcmp(a.kind, "ind") == 0) {
                set_req(g, a);
                if (F.FARLDNB && ty->size == 1 && page_reg_of(&a) >= 0)
                    exm = (1u << a.val) | (1u << page_reg_of(&a));
            }
            r = g_alloc(g, ty->size, exm, 1);
            if (strcmp(a.kind, "ind") == 0) clear_req(g);
        }
        copy_rname(rn, sizeof rn, r, ty->size);
        if (strcmp(a.kind, "mem") == 0 && fpage_of(&a) >= 0) g_emitf(g, "extp #0x%03X, #1", fpage_of(&a) & 0x3FF);
        if (strcmp(a.kind, "mem") == 0 && F.FRAMEMEM && a.val >= 0x10000 && a.val < 0x20000 && fpage_of(&a) < 0)
            snprintf(src, sizeof src, "[0x%05X]", (unsigned)a.val & 0x1FFFF);
        else if (strcmp(a.kind, "mem") == 0) snprintf(src, sizeof src, "[0x%04X]", (unsigned)a.val & 0xFFFF);
        else snprintf(src, sizeof src, "%s", g_ind_text(g, a));
        g_emitf(g, "%s %s, %s", ty->size == 1 ? "movb" : "mov", rn, src);
        if (strcmp(a.kind, "ind") == 0) {
            g->last_ind_on = 1;
            g->last_ind_r = r;
            g->last_ind_a = a.val;
            g->last_ind_line = g->nout;
            g->last_ind_disp = a.disp;
        }
        if (F.HUGELD) {
            g->hugeld_on = ty->size == 1 && strcmp(a.kind, "ind") == 0 && a.seg >= 0;
            g->hugeld_r = r;
            g->hugeld_line = g->nout;
        }
        g_free(g, a);
        set_flags(g, r);
        if (F.CACHE_LOW_FAR_WORD_READS && strcmp(a.kind, "mem") == 0 && a.val >= 0x10000 && a.val < 0x20000 && ty->size == 2 && !ty->is_vol)
            g_setdesc(g, r, cc_strf("@f%04X", a.val & 0xFFFF), 2, "ld", NULL);
        *out = regty(r, ty->size, ty->sign, ty);
        return 1;
    }
    return 0;
}

static int right_first(Gen *g, Node *e, int want) {
    const char *op;
    int simple_l, simple_r;
    if (!nk(e, NK_BinaryOp) || !(op_arith(e->op) || (F.EXTENDED_RIGHT_FIRST_EVALUATION && (!strcmp(e->op, "/") || !strcmp(e->op, "%")) && !nk(e->left, NK_BinaryOp) && !finder_any(e->left, NK_FuncCall) && finder_any(e->right, NK_FuncCall)))) return 0;
    op = e->op;
    simple_l = g_is_simple(g, e->left);
    if (!(simple_l ||
          (F.REGLF && op_logic3(op) && regonly(g, e->left) && !nk(e->left, NK_ID) && reads_mem(g, e->right) &&
           !finder_any(e->right, NK_FuncCall)) ||
          (F.MASKRF && !strcmp(op, "|") && maskleaf(g, e->left) && idxside(e->right)) ||
          (F.EXTENDED_RIGHT_FIRST_EVALUATION && !strcmp(op, "+") && is_binop(e->left, "<<") &&
           regonly(g, e->left->left) && cval_is(e->left->right) && idxside(e->right)) ||
          (F.EXTENDED_RIGHT_FIRST_EVALUATION && !strcmp(op, "-") && is_unop(e->left, "-") &&
           nk(e->left->expr, NK_ID) && is_binop(e->right, "*")) ||
          (F.CALLRF && finder_any(e->right, NK_FuncCall) && !finder_any(e->left, NK_FuncCall))))
        return 0;
    simple_r = g_is_simple(g, e->right);
    if (!(!simple_r || (op_shift(op) && cval_is(e->left) && F.SHCNT) ||
          (F.B8CX && cval_is(e->left) && b8var(g, e->right) && g_etype(g, e)->size == 2)))
        return 0;
    if (cval_is(e->right)) return 0;
    /* KSUBRF: `K - x` into a parameter register, x not simple (a member read through a pointer, a byte plus a
     * constant): x is loaded first, then `mov rArg,#K; sub rArg,rX`, as R5.12g KBYTER does for a byte variable
     * (f_59630, f_215D2) */
    if (cval_is(e->left) && want >= 0 && param_reg(want) && !(F.KSUBRF && !strcmp(op, "-"))) return 0;
    if (F.ARRFIRST && nk(e->left, NK_ID)) {
        Var *v = g_lookup(g, e->left->name);
        if (strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") == 0 && !strcmp(op, "+") &&
            !reads_mem(g, e->right))
            return 0;
    }
    if (F.RVLEFT && want >= 0 && rv_target_is(g, want) && reg_has(g, want) && nk(e->left, NK_ID) &&
        (!strcmp(op, "+") || !strcmp(op, "|") || !strcmp(op, "&") || !strcmp(op, "^"))) {
        Var *v = g_lookup(g, e->left->name);
        if (strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") != 0 && v->ty->size == 2)
            return 0;
    }
    if (F.BYTELF && (!strcmp(op, "|") || !strcmp(op, "+")) && g_etype(g, e)->size == 2 && nk(e->left, NK_ID)) {
        Var *v = g_lookup(g, e->left->name);
        if (strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") != 0 && v->ty->size == 1 &&
            nk(e->right, NK_BinaryOp) && e->right->op && !strcmp(e->right->op, "<<"))
            return 0;
    }
    return 1;
}

static int word_regvar(Gen *g, Node *e) {
    Var *v;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && v->reg >= 8;
}

/* DIVFIRSTR: a word register variable, or one shifted left by a constant (casts aside) */
static int divfirstr_left(Gen *g, Node *e) {
    Var *v;
    int k;
    while (nk(e, NK_Cast)) e = e->expr;
    if (nk(e, NK_BinaryOp) && e->op && !strcmp(e->op, "<<") && cval(e->right, &k)) e = e->left;
    while (nk(e, NK_Cast)) e = e->expr;
    if (F.DIVFIRSTK && cval(e, &k)) return 1;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && v->has_reg && v->reg >= 6 && v->ty && v->ty->size == 2;
}

static int expr_binary(Gen *g, Node *e, int size, int want, int narrow, Op *out) {
    const char *op;
    int faralu = -1;
    (void)size;
    if (!nk(e, NK_BinaryOp)) return 0;
    op = e->op;
    if (narrow && op_bit5(op) && !word_regvar(g, e->right) &&
        !(F.SHRWIDE && cval_is(e->right) && g_is_op(e->left, ">>") && g_etype(g, e->left->left)->size == 2)) {
        /* a byte-narrowed operation; a word register variable in r8-r15 on the right has no byte form, so that
         * operation is computed at word width (same low byte) */
        Op l, rhs;
        int dst, hold = -1, rc = 0;
        if (F.B8RV && want >= 0 && want < 8 && reg_has(g, want) && rv_target_is(g, want) && op_addsub(op) &&
            b8var(g, e->left) && !busy_tmp_has(g, want)) {
            g_emitf(g, "mov r%d, r%d", want, g_lookup(g, e->left->name)->reg);
            g_clobber(g, want);
            busy_add(g, want);
            l = op_reg(want, 1);
            l.sign = g_etype(g, e->left)->sign;
        } else {
            l = g_expr(g, e->left, 1, -1, 1);
        }
        l = as_byte(l);
        if (strcmp(l.kind, "reg") == 0 && l.val >= 8) {
            int t = g_alloc(g, 1, 0, 1);
            int sg = l.sign;
            g_emitf(g, "mov r%d, r%d", t, l.val);
            g_clobber(g, t);
            l = op_reg(t, 1);
            l.sign = sg;
        }
        if (F.RFKEEP && nk(e->right, NK_ID) && g_lookup(g, e->right->name)->frame) {
            int prev = -1;
            for (;;) {
                int rr = cache_iter(g, prev);
                Cache *c;
                if (rr < 0) break;
                prev = rr;
                c = cache_get(g, rr);
                if (c && strcmp(c->kind, "var") == 0 && strcmp(c->name, e->right->name) == 0 && c->size == 1 &&
                    cache_how_is(c, "ld") && !busy_has(g, rr) && rr < 8) {
                    hold = rr;
                    break;
                }
            }
            if (hold >= 0) busy_add(g, hold);
        }
        if ((F.B8CALLRF && real_call(e->right) && !real_call(e->left)) ||
            (F.B8KSUBRF && !strcmp(op, "-") && cval_is(e->left) && !g_is_simple(g, e->right) && !real_call(e->right))) {
            /* B8CALLRF (wrong-code fix): a byte-narrowed operation whose right side contains a call and whose
             * left side does not makes the right side first, then reads the left byte, then the operation:
             * calls; ...; movb rl4, [K]; subb rl4, rl5.  Before, the left byte was loaded into rl4 first and
             * lost to the call (the operation then used the call result as its left operand). */
            Op rr;
            int held;
            if (!alu_ind(g, e->right, 1, &rr)) rr = g_expr(g, e->right, 1, -1, 1);
            rr = as_byte(rr);
            if (F.B8RCAST && strcmp(rr.kind, "reg") == 0 && rr.val >= 8) {
                int t = g_alloc(g, 1, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, rr.val);
                g_clobber(g, t);
                rr = op_reg(t, 1);
            }
            held = strcmp(rr.kind, "reg") == 0 && !busy_has(g, rr.val);
            if (held) busy_add(g, rr.val);
            l = g_expr(g, e->left, 1, -1, 1);
            l = as_byte(l);
            if (strcmp(l.kind, "reg") == 0 && l.val >= 8) {
                int t = g_alloc(g, 1, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, l.val);
                g_clobber(g, t);
                l = op_reg(t, 1);
            }
            dst = g_to_owned_reg(g, l, 1, want, 0);
            if (held) busy_del(g, rr.val);
            if (hold >= 0) busy_del(g, hold);
            g_alu(g, op, op_reg(dst, 1), rr, 1, 0);
            g_free(g, rr);
            *out = regty(dst, 1, 0, type_new("int", 1, 0));
            return 1;
        }
        dst = g_to_owned_reg(g, l, 1, want, 0);
        if (hold >= 0) busy_del(g, hold);
        if (F.FARALU && !cval(e->right, &rc) && nk(e->right, NK_ID) && (!strcmp(op, "+") || !strcmp(op, "-"))) {
            Var *rv2 = g_lookup(g, e->right->name);
            if (strcmp(rv2->where, "mem") == 0 && rv2->has_page && !rv2->frame && rv2->ty && rv2->ty->size == 1 &&
                !ty_is_bit(rv2->ty) && !ty_is_ptr(rv2->ty) && strcmp(rv2->ty->kind, "array") != 0 &&
                strcmp(rv2->ty->kind, "struct") != 0)
                faralu = rv2->page;
        }
        if (faralu >= 0) {
            Var *rv2 = g_lookup(g, e->right->name);
            rhs = op_mem(rv2->addr, 1);
            rhs.sign = rv2->ty->sign;
            rhs.ty = rv2->ty;
            g_emitf(g, "extp #0x%03X, #1", faralu & 0x3FF);
        } else if (cval(e->right, &rc)) {
            rhs = op_imm(rc, 1, NULL);
        } else {
            int held = !busy_has(g, dst);
            if (held) busy_add(g, dst);           /* the left operand stays live while the right one is computed */
            if (!alu_ind(g, e->right, 1, &rhs)) rhs = g_expr(g, e->right, 1, -1, 1);
            if (held) busy_del(g, dst);
        }
        rhs = as_byte(rhs);
        if (F.B8RCAST && strcmp(rhs.kind, "reg") == 0 && rhs.val >= 8) {
            /* B8RCAST: a word register variable (R8-R15) cast to a byte on the right of a byte operation is copied
               to a scratch register first (f_34C8C 0x34EC2: mov r5, r9; subb rl4, rl5) */
            int t, hb = !busy_has(g, dst);
            if (hb) busy_add(g, dst);
            t = g_alloc(g, 1, 0, 1);
            if (hb) busy_del(g, dst);
            g_emitf(g, "mov r%d, r%d", t, rhs.val);
            g_clobber(g, t);
            rhs = op_reg(t, 1);
        }
        g_alu(g, op, op_reg(dst, 1), rhs, 1, 0);
        g_free(g, rhs);
        *out = regty(dst, 1, 0, type_new("int", 1, 0));
        return 1;
    }
    if (F.CALLSAVE2 && (op_bit5(op) || (op && !strcmp(op, "*"))) && real_call(e->left) &&
        real_call(e->right) && ((g->frame.n == 0 && g->homed.n == 0) || F.CALLSAVEH) && g_etype(g, e)->size == 2) {
        Type *ty = g_etype(g, e);
        Op l = g_expr(g, e->left, 2, -1, 0);
        Op rhs;
        int lr, rr, t;
        if (strcmp(l.kind, "reg") == 0 && l.size < 2) l = g_widen(g, l, 2, -1);
        lr = strcmp(l.kind, "reg") == 0 ? l.val : g_to_some_reg(g, l, 2, 0);
        g_emitf(g, "mov [-r0], r%d", lr);
        sp_shift(g, 2);
        g_free(g, op_reg(lr, 2));
        rhs = g_expr(g, e->right, 2, (F.CALLSAVE2 && F.CS2RVT && g->has_cur_rv_target && g->cur_rv_target >= 6) ? g->cur_rv_target : -1, 0);
        if (strcmp(rhs.kind, "reg") == 0 && rhs.size < 2) rhs = g_widen(g, rhs, 2, -1);
        rr = strcmp(rhs.kind, "reg") == 0 ? rhs.val : g_to_some_reg(g, rhs, 2, 0);
        busy_add(g, rr);
        t = g_alloc(g, 2, rbit(rr), 1);
        g_emitf(g, "mov r%d, [r0+]", t);
        sp_shift(g, -2);
        g_clobber(g, t);
        busy_add(g, t);
        if (F.CALLSAVE2 && F.CS2RVT && g->has_cur_rv_target && g->cur_rv_target == rr && (!strcmp(op, "+") || !strcmp(op, "*") || !strcmp(op, "&") || !strcmp(op, "|") || !strcmp(op, "^"))) {
            g_alu(g, op, op_reg(rr, 2), op_reg(t, 2), 2, ty->sign);
            g_free(g, op_reg(t, 2));
            *out = regty(rr, 2, ty->sign, ty);
            return 1;
        }
        g_alu(g, op, op_reg(t, 2), op_reg(rr, 2), 2, ty->sign);
        g_free(g, op_reg(rr, 2));
        *out = regty(t, 2, ty->sign, ty);
        return 1;
    }
    if (right_first(g, e, want)) {
        Type *ty = g_etype(g, e);
        int osz = ty->size;
        Op rhs = g_expr(g, e->right, osz, -1, 0);
        Op l;
        int rr, dst;
        if (strcmp(rhs.kind, "reg") == 0 && rhs.size < osz) rhs = g_widen(g, rhs, osz, -1);
        rr = strcmp(rhs.kind, "reg") == 0 ? rhs.val : g_to_some_reg(g, rhs, osz, 0);
        l = g_expr(g, e->left, osz, (F.RFWANTP && osz == 2 && want >= 0 && param_reg(want) && !busy_has(g, want) && !reg_has(g, want) && want != rr) ? want : -1, 0);
        /* RFWANT: with the right operand made first, a byte left operand is extended straight into the
           register variable being assigned */
        if (F.RFWANT && osz == 2 && l.size < osz && want >= 6 && want != rr && reg_has(g, want) &&
            (strcmp(l.kind, "mem") == 0 || (strcmp(l.kind, "reg") == 0 && l.val < 8 && l.val != want))) {
            g_to_reg(g, l, want, 2, 0);
            g_free(g, l);
            busy_add(g, want);
            l = op_reg(want, 2);
        } else if (strcmp(l.kind, "mem") == 0 && l.size < osz) l = ext_mem(g, l);
        else if (strcmp(l.kind, "reg") == 0 && l.size < osz) l = g_widen(g, l, osz, -1);
        dst = g_to_owned_reg(g, l, osz, want, 0);
        g_alu(g, op, op_reg(dst, osz), op_reg(rr, osz), osz, ty->sign);
        g_free(g, op_reg(rr, osz));
        *out = regty(dst, osz, ty->sign, ty);
        out->last = reg_has(g, dst);
        return 1;
    }
    if (F.KBYTER && !strcmp(op, "-") && cval_is(e->left) && nk(e->right, NK_ID)) {
        Var *rv = g_lookup(g, e->right->name);
        int kc = 0;
        if (strcmp(rv->where, "mem") == 0 && rv->ty && rv->ty->size == 1 && g_etype(g, e)->size == 2 &&
            want >= 0 && param_reg(want) && cval(e->left, &kc)) {
            Type *ty = g_etype(g, e);
            Op rhs = g_expr(g, e->right, 2, -1, 0);
            int rr, dst;
            char st[64];
            if (strcmp(rhs.kind, "mem") == 0) {
                rr = g_alloc(g, 2, 0, 1);
                g_emitf(g, "%s r%d, [0x%04X]", rhs.sign ? "movbs" : "movbz", rr, rhs.val & 0xFFFF);
                g_clobber(g, rr);
            } else {
                if (rhs.size == 1) rhs = g_widen(g, rhs, 2, -1);
                rr = g_to_some_reg(g, rhs, 2, 0);
            }
            busy_add(g, rr);
            dst = !busy_has(g, want) ? want : g_alloc(g, 2, 0, 1);
            busy_add(g, dst);
            snprintf(st, sizeof st, "%s", g_src_text(g, op_imm(kc & 0xFFFF, 2, NULL), 2, 1, 1));
            g_emitf(g, "mov r%d, %s", dst, st);
            g_alu(g, "-", op_reg(dst, 2), op_reg(rr, 2), 2, ty->sign);
            g_free(g, op_reg(rr, 2));
            *out = regty(dst, 2, ty->sign, ty);
            return 1;
        }
    }
    if (F.DIVFIRSTR && (!strcmp(op, "/") || !strcmp(op, "%")) && divfirstr_left(g, e->left) && g_etype(g, e)->size == 2) {
        /* DIVFIRSTR: a dividend that is a word register variable, or one shifted left by a constant, comes after the
           divisor (f_369DA 0x36B04: mov r4, #6; mov r5, r8; mov MDL, r5; divu r4 and 0x36A2A, the call first, then
           mov r9, r8; shl r9, #7; f_34C8C 0x350B6) */
        Type *ty = g_etype(g, e);
        int sg = ty->sign;
        Op dv, l;
        int rd, rl;
        dv = g_expr(g, e->right, 2, -1, 0);
        if (strcmp(dv.kind, "reg") == 0 && dv.size == 1) dv = g_widen(g, dv, 2, -1);
        if (strcmp(dv.kind, "mem") == 0 && dv.size == 1) {
            int t = g_alloc(g, 2, 0, 1);
            emit_ext_into(g, dv, t);
            dv = op_reg(t, 2);
        }
        rd = g_to_some_reg(g, dv, 2, 0);
        busy_add(g, rd);
        {
            /* DIVRVW: a plain word register variable divided into another word register variable goes to MDL
               straight from its register (069 f_5640E 0x56E14: mov r4, #6; mov [0xFE0E], r9; div r4;
               mov r6, [0xFE0E]) */
            Node *ln = e->left;
            Var *lv;
            while (nk(ln, NK_Cast)) ln = ln->expr;
            lv = nk(ln, NK_ID) ? g_lookup(g, ln->name) : NULL;
            if (F.DIVRVW && lv && strcmp(lv->where, "reg") == 0 && lv->ty && lv->ty->size == 2 && lv->reg >= 6 &&
                want >= 6 && want != lv->reg && reg_has(g, want)) {
                g_emitf(g, "mov [0xFE0E], r%d", lv->reg);
                g_emitf(g, "%s r%d", sg ? "div" : "divu", rd);
                g_emitf(g, "mov r%d, [0x%04X]", want, !strcmp(op, "/") ? 0xFE0E : 0xFE0C);
                g_free(g, op_reg(rd, 2));
                g_clobber(g, want);
                set_flags(g, want);
                *out = regty(want, 2, sg, ty);
                return 1;
            }
        }
        l = g_expr(g, e->left, 2, want, 0);
        rl = g_to_owned_reg(g, l, 2, want, 0);
        g_emitf(g, "mov [0xFE0E], r%d", rl);
        g_emitf(g, "%s r%d", sg ? "div" : "divu", rd);
        g_emitf(g, "mov r%d, [0x%04X]", rl, !strcmp(op, "/") ? 0xFE0E : 0xFE0C);
        if (F.DIVRB && !strcmp(op, "/")) {
            g->has_mdl = 1;
            g->mdl_r = rl;
            g->mdl_line = g->nout;
            g->mdl_stmt = g->stmt_no;
            g->mdl_is_div = 1;
        }
        g_free(g, op_reg(rd, 2));
        g_clobber(g, rl);
        set_flags(g, rl);
        *out = regty(rl, 2, sg, ty);
        return 1;
    }
    if (F.DIVFIRST && (!strcmp(op, "/") || !strcmp(op, "%")) && nk(e->left, NK_ID) && !(F.SKIP_DIVISOR_FIRST_FOR_CONSTANTS && cval_is(e->right)) &&
        !finder_any(e->right, NK_FuncCall)) {
        Var *lv = g_lookup(g, e->left->name);
        if (strcmp(lv->where, "mem") == 0 && lv->ty && (lv->ty->size == 2 || (F.DIVFIRSTB && lv->ty->size == 1 &&
            !lv->has_page && !lv->frame)) && g_etype(g, e)->size == 2) {
            Type *ty = g_etype(g, e);
            int sg = ty->sign;
            Op dv;
            Op l;
            int rd, rl;
            if (F.DIVFIRSTB && lv->ty->size == 1 && !lv->ty->sign && !g_etype(g, e->right)->sign &&
                g_etype(g, e->right)->size == 1)
                sg = 0;     /* unsigned bytes promoted to int cannot be negative: DIVU */
            dv = g_expr(g, e->right, 2, -1, 0);
            if (strcmp(dv.kind, "reg") == 0 && dv.size == 1) dv = g_widen(g, dv, 2, -1);
            if (strcmp(dv.kind, "mem") == 0 && dv.size == 1) {     /* DIVFIRSTB: byte divisor zero/sign-extended */
                int t = g_alloc(g, 2, 0, 1);
                emit_ext_into(g, dv, t);
                dv = op_reg(t, 2);
            }
            rd = g_to_some_reg(g, dv, 2, 0);
            busy_add(g, rd);
            l = g_expr(g, e->left, 2, want, 0);
            if (strcmp(l.kind, "mem") == 0 && l.size == 1) {        /* DIVFIRSTB: byte dividend */
                int t = g_alloc(g, 2, 0, 1);
                emit_ext_into(g, l, t);
                l = op_reg(t, 2);
            }
            rl = g_to_owned_reg(g, l, 2, want, 0);
            g_emitf(g, "mov [0xFE0E], r%d", rl);
            g_emitf(g, "%s r%d", sg ? "div" : "divu", rd);
            g_emitf(g, "mov r%d, [0x%04X]", rl, !strcmp(op, "/") ? 0xFE0E : 0xFE0C);
            if (F.DIVRB && F.PROTECT_DIVISION_REMAINDER_BASE && !strcmp(op, "/")) {
                g->has_mdl = 1;
                g->mdl_r = rl;
                g->mdl_line = g->nout;
                g->mdl_stmt = g->stmt_no;
                g->mdl_is_div = 1;
            }
            g_free(g, op_reg(rd, 2));
            g_clobber(g, rl);
            set_flags(g, rl);
            *out = regty(rl, 2, sg, ty);
            return 1;
        }
    }
    if (F.PTRADDRHS && op && !strcmp(op, "+") && g->cur_deref && is_unop(e->right, "*") &&
        !g_is_simple(g, e->left) && narrow) {
        /* PTRADDRHS: a byte "*p = x + *q" whose left operand x is computed: x is computed first, *q is loaded
           into a scratch byte register and x is added into it, "addb rl5, rl4" (069 f_45D28 0x46946) */
        Type *ty = g_etype(g, e);
        Op l = g_expr(g, e->left, 1, -1, 1);
        int lr = g_to_some_reg(g, l, 1, 0);
        Op r;
        int rr;
        busy_add(g, lr);
        r = g_expr(g, e->right, 1, -1, 1);
        busy_del(g, lr);
        rr = g_to_owned_reg(g, r, 1, -1, 0);
        g_alu(g, "+", op_reg(rr, 1), op_reg(lr, 1), 1, 0);
        g_free(g, op_reg(lr, 1));
        *out = regty(rr, 1, 0, ty);
        return 1;
    }
    if (!op_arith_div(op)) return 0;
    {
        Type *ty = g_etype(g, e);
        Type *lt = g_etype(g, e->left);
        int osz = ty->size;
        int bw = F.BYTEWANT && lt->size == 1 && osz == 2 && want >= 0 && (reg_has(g, want) || (g->has_cur_rv_target && want == g->cur_rv_target)) && !nk(e->left, NK_ID);
        Op l = g_expr(g, e->left, osz, bw ? -1 : want, 0);
        int rc = 0, rc_set = cval(e->right, &rc);
        int mw = op && !strcmp(op, "*") && rc_set && rc > 2 && (((rc + 1) & rc) == 0) &&
                 want >= 0 && ((F.MULWANT && reg_has(g, want)) || (F.MULARG && param_reg(want)));
        int dst;
        Op rhs;
        if (strcmp(l.kind, "mem") == 0 && l.size < osz) {
            int r;
            if (!mw && want >= 0 && (reg_has(g, want) || !busy_has(g, want)) && !busy_tmp_has(g, want)) {
                r = want;
                busy_add(g, r);
            } else {
                r = g_alloc(g, 2, 0, 1);
            }
            if (F.CTRB80 && r < 8 && op && !strcmp(op, "-") && rc_set && rc == 0x80 && !l.sign) {
                g_emitf(g, "movb %s, [0x%04X]", cc_rname(r, 1), l.val & 0xFFFF);
                g_emitf(g, "movbz r%d, %s", r, cc_rname(r, 1));
            } else
            emit_ext_into(g, l, r);
            l = op_reg(r, 2);
        } else if (strcmp(l.kind, "reg") == 0 && l.size < osz) {
            int cw = F.CALLWID && nk(e->left, NK_FuncCall) && want >= 0 && param_reg(want) && !busy_has(g, want) &&
                     rc_set;
            if (cw) {
                char rn[16];
                g_free(g, l);
                busy_add(g, want);
                copy_rname(rn, sizeof rn, l.val, 1);
                g_emitf(g, "%s r%d, %s", l.sign ? "movbs" : "movbz", want, rn);
                g_clobber(g, want);
                l = op_reg(want, 2);
            } else {
                l = g_widen(g, l, osz, bw ? want : -1);
            }
        }
        if (op && !strcmp(op, "*") && rc_set && rc > 0) {
            int k = rc, m = 0, xr, t;
            while ((k % 2) == 0) {
                k /= 2;
                m++;
            }
            if (k > 1 && (((k + 1) & k) == 0)) {
                xr = g_to_some_reg(g, l, osz, 0);
                busy_add(g, xr);
                if (F.MULWANT && want >= 0 && reg_has(g, want) && want != xr) t = want;
                else if (F.MULARG && want >= 0 && param_reg(want) && want != xr && !busy_has(g, want)) t = want;
                else t = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, xr);
                g_emitf(g, "shl r%d, #%d", t, bit_length((unsigned)(k + 1)) - 1);
                g_emitf(g, "sub r%d, r%d", t, xr);
                if (m) g_emitf(g, "shl r%d, #%d", t, m);
                g_clobber(g, t);
                set_flags(g, t);
                g_free(g, op_reg(xr, osz));
                *out = regty(t, osz, ty->sign, ty);
                return 1;
            }
            if (F.MULK2 && k > 1 && (((k - 1) & (k - 2)) == 0) && osz == 2) {
                xr = g_to_some_reg(g, l, osz, 0);
                busy_add(g, xr);
                if (F.MULWANT && want >= 0 && reg_has(g, want) && want != xr) t = want;
                else t = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, xr);
                g_emitf(g, "shl r%d, #%d", t, bit_length((unsigned)(k - 1)) - 1);
                g_emitf(g, "add r%d, r%d", t, xr);
                if (m) g_emitf(g, "shl r%d, #%d", t, m);
                g_clobber(g, t);
                set_flags(g, t);
                g_free(g, op_reg(xr, osz));
                *out = regty(t, osz, ty->sign, ty);
                return 1;
            }
            if (F.MULK3 && k > 1 && osz == 2) {
                int s2, s1 = 0, a = 0, b = 0;
                for (s2 = -1; s2 <= 1; s2 += 2) {
                    int q = k - s2, bb = 0, k1;
                    if (q <= 0) continue;
                    while ((q & 1) == 0) { q >>= 1; bb++; }
                    k1 = q;
                    if (bb >= 2 && k1 >= 3) {
                        if (((k1 + 1) & k1) == 0) {
                            a = bit_length((unsigned)(k1 + 1)) - 1;
                            s1 = -1;
                            b = bb;
                            break;
                        }
                        if (((k1 - 1) & (k1 - 2)) == 0) {
                            a = bit_length((unsigned)(k1 - 1)) - 1;
                            s1 = 1;
                            b = bb;
                            break;
                        }
                    }
                }
                if (s1) {
                    xr = g_to_some_reg(g, l, osz, 0);
                    busy_add(g, xr);
                    if (F.MULWANT && want >= 0 && reg_has(g, want) && want != xr) t = want;
                    else if (F.MULARG && want >= 0 && param_reg(want) && want != xr && !busy_has(g, want)) t = want;
                    else t = g_alloc(g, 2, 0, 1);
                    g_emitf(g, "mov r%d, r%d", t, xr);
                    g_emitf(g, "shl r%d, #%d", t, a);
                    g_emitf(g, "%s r%d, r%d", s1 < 0 ? "sub" : "add", t, xr);
                    g_emitf(g, "shl r%d, #%d", t, b);
                    g_emitf(g, "%s r%d, r%d", s2 < 0 ? "sub" : "add", t, xr);
                    if (m) g_emitf(g, "shl r%d, #%d", t, m);
                    g_clobber(g, t);
                    set_flags(g, t);
                    g_free(g, op_reg(xr, osz));
                    *out = regty(t, osz, ty->sign, ty);
                    return 1;
                }
            }
        }
        if (((F.DIVARG && op && (!strcmp(op, "/") || !strcmp(op, "%"))) || (F.ALUARG && op && op_bit5(op))) &&
            osz == 2 && want >= 0 && param_reg(want) &&
            !busy_has(g, want) && !reg_has(g, want) && strcmp(l.kind, "reg") == 0 && l.val != want &&
            !reg_has(g, l.val) && g->nout) {
            /* DIVARG: a quotient that is a call argument is formed in its parameter register: the dividend's load
             * is retargeted there (`mov r12, [r9+#0x0A]; mov r4, #100; ... divu r4; mov r12, MDL`).
             * ALUARG: the same for a word add/sub/and/or/xor, also under a shift that passes its register down
             * (`mov r13, [r9+#2]; add r13, [0x8C22]; shr r13, #1`) */
            char pre[16];
            const char *last = g->out[g->nout - 1];
            snprintf(pre, sizeof pre, "    mov r%d, ", l.val);
            if (strncmp(last, pre, strlen(pre)) == 0 && !strstr(last + strlen(pre), cc_strf("r%d", l.val)) &&
                !strstr(last + strlen(pre), cc_strf("r%d", want))) {
                g->out[g->nout - 1] = cc_strf("    mov r%d, %s", want, last + strlen(pre));
                g_clobber_retarget(g, l.val);
                g_free(g, l);
                busy_add(g, want);
                g_clobber(g, want);
                l = op_reg(want, 2);
                l.sign = lt->sign;
            }
        }
        if (F.CACHARG && osz == 2 && lt->size == 2 && rc_set && op && nk(e->left, NK_ID) && strcmp(l.kind, "reg") == 0 &&
            l.size == 2 && l.val != want && want >= 0 && param_reg(want) && !busy_has(g, want) && !reg_has(g, l.val)) {
            /* CACHARG: a word memory variable found in a scratch register (the value just stored) and built into an
             * argument register with a constant operand is copied there first, as a call result is
             * (0x10FE6 mov r12, r4; shl r12, #5; 0x10FFE / 0x111A8 mov r14, r4; add r14, #0x8000) */
            Var *cv = g_lookup(g, e->left->name);
            if (cv && strcmp(cv->where, "mem") == 0) {
                busy_add(g, want);
                g_emitf(g, "mov r%d, r%d", want, l.val);
                g_clobber(g, want);
                g_free(g, l);
                l = op_reg(want, 2);
                l.sign = lt->sign;
            }
        }
        {
            int pd_ = !strcmp(op, "-") && ty_ptr_or_arr(lt) && ty_ptr_or_arr(g_etype(g, e->right));
            int mul_keep = -1;
            if (F.PROTECT_CACHED_MULTIPLIERS && !strcmp(op, "*") && osz == 2 && nk(e->right, NK_ID)) {
                int cr = g_find_cached(g, "var", 0, 0, e->right->name, 2, NULL);
                if (cr >= 0 && !busy_has(g, cr)) { busy_add(g, cr); mul_keep = cr; }
            }
            if (pd_) g->in_ptrdiff++;
            dst = g_to_owned_reg(g, l, osz, want, 0);
            if (pd_) g->in_ptrdiff--;
            if (mul_keep >= 0) busy_del(g, mul_keep);
        }
        if (rc_set && op_addsub(op) && ty_ptr_or_arr(lt) && lt->base &&
            (lt->base->size ? lt->base->size : 1) > 1)
            rc *= lt->base->size;
        if (F.ALURMEM && !rc_set && nk(e->right, NK_ID) && op_bit5(op)) {
            Var *rv2 = g_lookup(g, e->right->name);
            if (strcmp(rv2->where, "mem") == 0 && !rv2->frame && !rv2->has_page && rv2->ty && rv2->ty->size == osz &&
                !ty_is_bit(rv2->ty) && strcmp(rv2->ty->kind, "array") != 0 && strcmp(rv2->ty->kind, "struct") != 0 &&
                g_find_cached(g, "var", 0, 0, rv2->name, osz, NULL) >= 0) {
                rhs = op_mem(rv2->addr, osz);
                rhs.sign = rv2->ty->sign;
                rhs.ty = rv2->ty;
                rc_set = 2;
            }
        }
        if (F.FARALU && !rc_set && nk(e->right, NK_ID) && (!strcmp(op, "+") || !strcmp(op, "-"))) {
            /* FARALU: a paged (far) scalar of the operation's width on the right is an EXTP'd memory operand */
            Var *rv2 = g_lookup(g, e->right->name);
            if (strcmp(rv2->where, "mem") == 0 && rv2->has_page && !rv2->frame && rv2->ty && rv2->ty->size == osz &&
                !ty_is_bit(rv2->ty) && !ty_is_ptr(rv2->ty) && strcmp(rv2->ty->kind, "array") != 0 &&
                strcmp(rv2->ty->kind, "struct") != 0) {
                rhs = op_mem(rv2->addr, osz);
                rhs.sign = rv2->ty->sign;
                rhs.ty = rv2->ty;
                rc_set = 2;
                faralu = rv2->page;
            }
        }
        if (rc_set == 0 && F.PDALU && op_bit5(op) && pdcmp_ok(g, e->right, osz)) {
            /* PDALU: `a op *x`, x a near pointer read from a table entry or a member, reads through the pointer
             * as the memory operand, as PDCMP (R6.12m) does for a compare: `mov r2, [r4+#d]; add r13, [r2]` */
            rhs = pdcmp_rhs(g, e->right->expr, dst, osz);
            rc_set = 2;
        }
        if (rc_set == 0) {
            int prev_r4m = g->r4_moved_to;
            g->r4_moved_to = 0;
            rhs = g_expr(g, e->right, osz, -1, 0);
            if (dst == 4 && g->r4_moved_to) { dst = g->r4_moved_to; g->r4_moved_to = prev_r4m; }
            else if (!g->r4_moved_to) g->r4_moved_to = prev_r4m;
        }
        else if (rc_set == 1) rhs = op_imm(rc, osz, NULL);
        if (!strcmp(op, "-") && strcmp(rhs.kind, "imm") == 0 && ty_ptr_or_arr(lt) &&
            ty_ptr_or_arr(g_etype(g, e->right))) {
            int t;
            g->in_ptrdiff++;
            t = (!busy_has(g, 2) && !(F.CACHEPREF && g_protected(g, 2, 2)))
                        ? 2 : g_alloc(g, 2, 0, 1);
            g->in_ptrdiff--;
            busy_add(g, t);
            g_to_reg(g, rhs, t, 2, 0);
            g_clobber(g, t);
            rhs = op_reg(t, 2);
        }
        if (strcmp(rhs.kind, "reg") == 0 && rhs.size < osz) rhs = g_widen(g, rhs, osz, -1);
        if (strcmp(rhs.kind, "mem") == 0 && rhs.size < osz) {
            int r2 = g_alloc(g, 2, 0, 1);
            emit_ext_into(g, rhs, r2);
            rhs = op_reg(r2, 2);
        }
        {
            int sg = ty->sign;
            if (!strcmp(op, ">>") && F.USHR && !strcmp(lt->kind, "int") && lt->size == 1 && !lt->sign) sg = 0;
            if (faralu >= 0) g_emitf(g, "extp #0x%03X, #1", faralu & 0x3FF);
            if (F.ANDACC && !strcmp(op, "&") && osz == 2 && faralu < 0 && nk(e->left, NK_ArrayRef) &&
                nk(e->right, NK_BinaryOp) && e->right->op && !strcmp(e->right->op, op) && strcmp(rhs.kind, "reg") == 0 && rhs.size == osz && rhs.val != dst &&
                !reg_has(g, rhs.val) && !reg_has(g, dst) && !(want >= 0 && want == dst)) {
                /* ANDACC: an indexed element ANDed with an AND chain accumulates into the chain's register */
                g_alu(g, op, op_reg(rhs.val, osz), op_reg(dst, osz), osz, sg);
                g_free(g, op_reg(dst, osz));
                *out = regty(rhs.val, osz, ty->sign, ty);
                out->last = 0;
                return 1;
            }
            g_alu(g, op, op_reg(dst, osz), rhs, osz, sg);
        }
        g_free(g, rhs);
        *out = regty(dst, osz, ty->sign, ty);
        out->last = reg_has(g, dst);
        return 1;
    }
}

/* TERNBW: one arm of a byte ternary wanted in a word-only register (R8-R15, e.g. a call argument): the byte is
   zero/sign-extended straight into that register (`movbz r13, [m]` / `movbz r13, rl4`) */
static void ternbw_arm(Gen *g, Op a, int r) {
    if (strcmp(a.kind, "mem") == 0 && a.size == 1) {
        emit_ext_into(g, a, r);
    } else if (strcmp(a.kind, "reg") == 0 && a.val < 8) {
        g_emitf(g, "%s r%d, %s", a.sign ? "movbs" : "movbz", r, cc_rname(a.val, 1));
        g_free(g, a);
    } else if (strcmp(a.kind, "reg") == 0) {
        g_emitf(g, "mov r%d, r%d", r, a.val);
        g_free(g, a);
    } else {
        g_to_reg(g, g_widen(g, a, 2, -1), r, 2, 0);
    }
    g_clobber(g, r);
}

static int expr_ternary(Gen *g, Node *e, int size, int want, Op *out) {
    Type *ty;
    int sz, r, zo;
    char *lf, lj[32], *lt;
    Op a, b;
    if (!nk(e, NK_TernaryOp)) return 0;
    zo = !g->tern_nozo;
    g->tern_nozo = 0;
    ty = g_etype(g, e->iftrue);
    sz = (size == 1 || ty->size == 1) ? 1 : 2;
    /* TERNB01: a byte ternary with two constant arms loads them as immediates (`movb rl4, #1 / movb rl4, #0`),
       not 0 from ZEROS */
    if (F.TERNB01 && sz == 1 && cval(e->iftrue, &(int){0}) && cval(e->iffalse, &(int){0})) zo = 0;
    /* TERNW01: a word ternary with two constant arms after 'x == k' / 'x != k' loads them as immediates
       (037 f_395A4 ST5: mov r4, #1 / mov r4, #0; cmp r4, #0). Off -> 0 from ZEROS. */
    if (F.TERNW01 && sz == 2 && cval(e->iftrue, &(int){0}) && cval(e->iffalse, &(int){0}) &&
        nk(e->cond, NK_BinaryOp) && e->cond->op &&
        (!strcmp(e->cond->op, "==") || !strcmp(e->cond->op, "!="))) zo = 0;
    /* TERNLNZ: a word ternary whose condition is an order compare of a long loads constant arms as immediates */
    if (F.TERNLNZ && sz == 2 && nk(e->cond, NK_BinaryOp) && e->cond->op &&
        (!strcmp(e->cond->op, "<") || !strcmp(e->cond->op, ">") || !strcmp(e->cond->op, "<=") ||
         !strcmp(e->cond->op, ">=")) && g_etype(g, e->cond->left)->size == 4)
        zo = 0;
    /* TERNARG0: a ternary passed as a whole call argument loads its constant arms as immediates
       ('mov r14, #0' / 'movb rl4, #0'), not 0 from ZEROS (f_170A4 0x17636) */
    if (F.TERNARG0 && g->tern_arg == e) zo = 0;
    if (F.TERN0CALL && sz == 2 && cval(e->iftrue, &(int){0}) && nk(e->iffalse, NK_FuncCall)) zo = 0;
    g->tern_arg = NULL;
    lf = g_newlab(g);
    k_label(lj, sizeof lj, g_newlab(g));
    if (F.TERNCV && tnest_has(g, e) && (is_binop(e->cond, "||") || is_binop(e->cond, "&&"))) {
        lt = g_newlab(g);
        g_R(g, e->cond, lt, lf, 0, 0);
        g_label(g, lt);
    } else {
        g_cond(g, e->cond, lf, 0, NULL);
    }
    /* TERNRELOAD: after a compare of two non-constant operands the true arm reads memory again; it does not reuse
       the compare register (a compare with a constant keeps it) */
    if (F.TERNRELOAD && nk(e->cond, NK_BinaryOp) && e->cond->op &&
        (!strcmp(e->cond->op, "<") || !strcmp(e->cond->op, ">") || !strcmp(e->cond->op, "<=") ||
         !strcmp(e->cond->op, ">=") || !strcmp(e->cond->op, "==") || !strcmp(e->cond->op, "!="))) {
        int cv;
        if (!cval(e->cond->right, &cv)) cache_clear(g);
    }
    /* TERNBWJ: when both arms are byte arithmetic, TERNBW does not widen in each arm: the arms meet in one byte
       register and the argument is widened once after the join (f_16BB8 0x16BFE: addb rl4, #0x80 in both arms,
       then movbz r13, rl4) */
    {
        Node *ta = e->iftrue, *fa = e->iffalse;
        while (nk(ta, NK_Cast)) ta = ta->expr;
        while (nk(fa, NK_Cast)) fa = fa->expr;
        if (F.TERNBWJ && sz == 1 && want >= 8 && want <= 15 && nk(ta, NK_BinaryOp) && nk(fa, NK_BinaryOp)) want = -1;
    }
    if (F.TERNBW && sz == 1 && want >= 8 && want <= 15 && !reg_has(g, want)) {
        a = g_expr(g, e->iftrue, 1, -1, 0);
        ternbw_arm(g, a, want);
        g_emitf(g, "jmpr cc_UC, %s", lj);
        g_label(g, lf);
        busy_add(g, want);
        b = g_expr(g, e->iffalse, 1, -1, 0);
        ternbw_arm(g, b, want);
        g_label(g, lj);
        *out = regty(want, 2, ty->sign, type_new("int", 2, ty->sign));
        return 1;
    }
    a = g_expr(g, e->iftrue, sz, -1, 0);
    {
        /* TCMPAV: a byte ternary 'v == K ? C : ..' (no wanted register) keeps v's register out of the arm's pick */
        int cvv = 0, hold = -1, rr;
        if (F.TCMPAV && want < 0 && sz == 1 && cval(e->iftrue, &cvv) && nk(e->cond, NK_BinaryOp) && e->cond->op &&
            (!strcmp(e->cond->op, "==") || !strcmp(e->cond->op, "!=")) && cval(e->cond->right, &cvv) &&
            nk(e->cond->left, NK_ID)) {
            for (rr = 0; rr < 16; rr++)
                if (g->cache[rr].on && !strcmp(g->cache[rr].kind, "var") && !strcmp(g->cache[rr].name, e->cond->left->name) &&
                    !busy_has(g, rr)) { hold = rr; break; }
        }
        if (hold >= 0) {
            busy_add(g, hold);
            r = g_to_owned_reg(g, a, sz, want, zo);
            busy_del(g, hold);
            goto arm_done;
        }
    }
    if (want >= 0 && reg_has(g, want)) {
        r = want;
        g_to_reg(g, a, r, sz, zo);
        if (F.TERNFREE && strcmp(a.kind, "reg") == 0 && a.val != r) g_free(g, a);
    } else {
        r = g_to_owned_reg(g, a, sz, want, zo);
    }
arm_done:
    g_emitf(g, "jmpr cc_UC, %s", lj);
    busy_del(g, r);
    g_label(g, lf);
    busy_add(g, r);
    if (F.TNESTW) {
        /* TNESTW: the false arm is built in the true arm's register */
        busy_del(g, r);
        b = g_expr(g, e->iffalse, sz, r, 0);
        busy_add(g, r);
    } else
    b = g_expr(g, e->iffalse, sz, -1, 0);
    g_to_reg(g, b, r, sz, zo);
    if (F.TERNFREE && strcmp(b.kind, "reg") == 0 && b.val != r) g_free(g, b);
    g_label(g, lj);
    *out = regty(r, sz, ty->sign, ty);
    return 1;
}

static int expr_inc_asg(Gen *g, Node *e, int want, Op *out) {
    if (F.POSTINCV && (is_unop(e, "p++") || is_unop(e, "p--")) && nk(e->expr, NK_ID)) {
        Var *v = g_lookup(g, e->expr->name);
        if (strcmp(v->where, "reg") == 0 && v->ty && (v->ty->size == 1 || v->ty->size == 2) && !ty_is_ptr(v->ty)) {
            int sz = v->ty->size;
            int t;
            char a[16], b[16];
            if (sz == 1 && v->reg >= 8) {
                /* POSTINCHB: a byte variable in R8-R15 (no byte halves) is copied and stepped as a word */
                if (!F.POSTINCHB) cc_raise("post-increment of a high byte register");
                t = g_alloc(g, 1, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, v->reg);
                g_clobber(g, t);
                g_emitf(g, "%s r%d, #1", !strcmp(e->op, "p++") ? "add" : "sub", v->reg);
                g_clobber(g, v->reg);
                *out = regty(t, 1, v->ty->sign, v->ty);
                return 1;
            }
            t = g_alloc(g, sz, 0, 1);
            copy_rname(a, sizeof a, t, sz);
            copy_rname(b, sizeof b, v->reg, sz);
            g_emitf(g, "%s %s, %s", sz == 1 ? "movb" : "mov", a, b);
            g_clobber(g, t);
            copy_rname(a, sizeof a, v->reg, sz);
            g_emitf(g, "%s%s %s, #1", !strcmp(e->op, "p++") ? "add" : "sub", sz == 1 ? "b" : "", a);
            g_clobber(g, v->reg);
            *out = regty(t, sz, v->ty->sign, v->ty);
            return 1;
        }
    }
    if (F.ASGEXPR && nk(e, NK_Assignment) &&
        (!strcmp(e->op, "=") || (F.PREDECV && (!strcmp(e->op, "-=") || !strcmp(e->op, "+=")))) &&
        (nk(e->lvalue, NK_ArrayRef) || nk(e->lvalue, NK_UnaryOp))) {
        Type *lt = g_etype(g, e->lvalue);
        int r = 0;
        g_assignment(g, e);
        if (!stored_reg(g, &r)) {
            cc_raise("assignment value not in a register");
            return 0;
        }
        busy_add(g, r);
        if (strcmp(e->op, "=") != 0) clr_flags(g);
        *out = regty(r, lt->size, lt->sign, lt);
        return 1;
    }
    if (F.ASGMEM && nk(e, NK_Assignment) && !strcmp(e->op, "=") && nk(e->lvalue, NK_ID)) {
        Var *gv = g_lookup(g, e->lvalue->name);
        int r;
        if (strcmp(gv->where, "mem") == 0 && gv->ty && !ty_is_bit(gv->ty)) {
            r = g_assignment(g, e);
            if (r < 0) {
                cc_raise("assignment value not in a register");
                return 0;
            }
            busy_add(g, r);
            *out = regty(r, gv->ty->size, gv->ty->sign, gv->ty);
            return 1;
        }
    }
    if (nk(e, NK_Assignment) && !strcmp(e->op, "=") && nk(e->lvalue, NK_ID) &&
        strcmp(g_lookup(g, e->lvalue->name)->where, "reg") == 0) {
        Var *v = g_lookup(g, e->lvalue->name);
        Op op = g_expr(g, e->rvalue, v->ty->size, -1, v->ty->size == 1);
        int r = g_to_some_reg(g, op, v->ty->size, 0);
        if (v->ty->size == 1 && v->reg >= 8) {
            g_emitf(g, "mov r%d, r%d", v->reg, r);
        } else {
            char a[16], b[16];
            copy_rname(a, sizeof a, v->reg, v->ty->size);
            copy_rname(b, sizeof b, r, v->ty->size);
            g_emitf(g, "%s %s, %s", v->ty->size == 1 ? "movb" : "mov", a, b);
        }
        g_clobber(g, v->reg);
        *out = regty(r, v->ty->size, v->ty->sign, v->ty);
        return 1;
    }
    if (F.POSTG && (is_unop(e, "p++") || is_unop(e, "p--")) && nk(e->expr, NK_ID)) {
        Var *gv = g_lookup(g, e->expr->name);
        if (strcmp(gv->where, "mem") == 0 && !gv->frame && gv->ty && (gv->ty->size == 1 || gv->ty->size == 2) &&
            !ty_is_ptr(gv->ty)) {
            int sz = gv->ty->size;
            int r = g_alloc(g, sz, 0, 1);
            char rn[16];
            copy_rname(rn, sizeof rn, r, sz);
            g_emitf(g, "%s %s, [0x%04X]", sz == 1 ? "movb" : "mov", rn, gv->addr & 0xFFFF);
            g_clobber(g, r);
            g_expr_stmt(g, e);
            clr_flags(g);
            *out = regty(r, sz, gv->ty->sign, gv->ty);
            return 1;
        }
    }
    if (F.FAREXTP && is_unop(e, "++") && nk(e->expr, NK_ID)) {
        Var *gv = g_lookup(g, e->expr->name);
        if (strcmp(gv->where, "mem") == 0 && !gv->frame && gv->has_page && gv->ty && gv->ty->size == 1) {
            int r = g_alloc(g, 1, 0, 1);
            char rn[16];
            copy_rname(rn, sizeof rn, r, 1);
            g_emitf(g, "extp #0x%03X, #2", gv->page & 0x3FF);
            g_emitf(g, "subb [0x%04X], ONES", gv->addr & 0xFFFF);
            g_emitf(g, "movb %s, [0x%04X]", rn, gv->addr & 0xFFFF);
            g_clobber(g, r);
            g_invalidate_var(g, gv->name);
            clr_flags(g);
            *out = regty(r, 1, gv->ty->sign, gv->ty);
            return 1;
        }
    }
    if (F.PREINCP && (is_unop(e, "++") || is_unop(e, "--")) &&
        (nk(e->expr, NK_ArrayRef) || is_unop(e->expr, "*"))) {
        Node *lv = e->expr;
        Node *addr = nk(lv, NK_ArrayRef) ? n_binop("+", lv->name_n, lv->subscript) : lv->expr;
        Type *pty = g_etype(g, addr);
        int sz, a, t;
        char rn[16];
        const char *mv, *step;
        if (!ty_is_ptr(pty) || pty->is_far || pty->is_huge || !pty->base) {
            cc_raise("pre-step value on non-pointer element");
            return 0;
        }
        sz = pty->base->size;
        a = g_to_some_reg(g, g_expr(g, addr, 2, -1, 0), 2, 0);
        if (want >= 0 && !busy_has(g, want) && want != a) {
            t = want;
            busy_add(g, t);
            cache_del(g, t);
        } else {
            t = g_alloc(g, sz, rbit(a), 1);
        }
        mv = sz == 1 ? "movb" : "mov";
        step = !strcmp(e->op, "++") ? "add" : "sub";
        copy_rname(rn, sizeof rn, t, sz);
        g_emitf(g, "%s %s, [r%d]", mv, rn, a);
        g_emitf(g, "%s%s %s, #1", step, sz == 1 ? "b" : "", rn);
        g_emitf(g, "%s [r%d], %s", mv, a, rn);
        g_clobber(g, t);
        g_clobber(g, a);
        clr_flags(g);
        g_free(g, op_reg(a, 2));
        cache_drop_vars(g);
        *out = regty(t, sz, pty->base->sign, pty->base);
        return 1;
    }
    if (F.PREG && (is_unop(e, "++") || is_unop(e, "--")) && nk(e->expr, NK_ID)) {
        Var *gv = g_lookup(g, e->expr->name);
        if (strcmp(gv->where, "mem") == 0 && !gv->frame && gv->ty && (gv->ty->size == 1 || gv->ty->size == 2) &&
            !ty_is_ptr(gv->ty)) {
            int sz = gv->ty->size;
            int r;
            char rn[16];
            g_expr_stmt(g, e);
            r = g_alloc(g, sz, 0, 1);
            copy_rname(rn, sizeof rn, r, sz);
            g_emitf(g, "%s %s, [0x%04X]", sz == 1 ? "movb" : "mov", rn, gv->addr & 0xFFFF);
            g_clobber(g, r);
            if (F.PREGLD) g_setdesc(g, r, gv->name, sz, "ld", NULL);
            clr_flags(g);
            *out = regty(r, sz, gv->ty->sign, gv->ty);
            return 1;
        }
    }
    return 0;
}

static int expr_prior(Gen *g, Node *e, int want, Op *out) {
    Node *a0;
    int pre = -1, xr, r;
    Op x;
    char a[16], b[16];
    if (!nk(e, NK_FuncCall) || !nk(e->name_n, NK_ID) || !e->name_n->name || strcmp(e->name_n->name, "_prior") != 0)
        return 0;
    if (!e->args || !e->args->exprs) return 0;
    a0 = e->args->exprs;
    if (F.PRIORWANT && want >= 12 && want <= 15) {
        x = g_expr(g, a0, 2, -1, 0);
        xr = g_to_some_reg(g, x, 2, 0);
        r = want;
        g_clobber(g, r);
    } else {
        if (!(nk(a0, NK_ID) && strcmp(g_lookup(g, a0->name)->where, "reg") == 0)) pre = g_alloc(g, 2, 0, 1);
        x = g_expr(g, a0, 2, -1, 0);
        xr = g_to_some_reg(g, x, 2, 0);
        r = pre >= 0 ? pre : g_alloc(g, 2, 0, 1);
    }
    copy_rname(a, sizeof a, r, 2);
    copy_rname(b, sizeof b, xr, 2);
    g_emitf(g, "prior %s, %s", a, b);
    g_free(g, op_reg(xr, 2));
    set_flags(g, r);
    *out = regty(r, 2, 0, type_new("int", 2, 0));
    return 1;
}

/* _rol(x, n) / _ror(x, n): the C166 intrinsics (TASKING), a 16-bit rotate left / right of x by n (a constant or a
 * value): x is evaluated into the result register (the wanted one when it can), then ROL/ROR */
/* ALUIND: the right operand *p of an ALU operation, p computed to r0-r3, is read by the operation itself
 * (`andb rl4, [r2]`, the C166 short indirect source form) */
static int alu_ind(Gen *g, Node *e, int size, Op *out) {
    Type *pt;
    int r;
    if (!F.ALUIND || !is_unop(e, "*") || nk(e->expr, NK_ID) || is_unop(e->expr, "p++")) return 0;
    pt = g_etype(g, e->expr);
    if (!pt || !ty_is_ptr(pt) || pt->size != 2 || g_etype(g, e)->size != size) return 0;
    r = g_to_some_reg(g, g_expr(g, e->expr, 2, -1, 0), 2, 0);
    if (r < 4) {
        *out = op_ind(r, 0, size);
    } else {
        char rn[16];
        int t = g_alloc(g, size, 0, 1);
        copy_rname(rn, sizeof rn, t, size);
        g_emitf(g, "%s %s, [r%d]", size == 1 ? "movb" : "mov", rn, r);
        g_free(g, op_reg(r, 2));
        g_clobber(g, t);
        *out = op_reg(t, size);
    }
    return 1;
}

static int expr_rotate(Gen *g, Node *e, int want, Op *out) {
    const char *mn;
    Node *a0, *a1;
    Op x;
    int r, k = 0;
    if (!nk(e, NK_FuncCall) || !nk(e->name_n, NK_ID) || !e->name_n->name) return 0;
    if (!strcmp(e->name_n->name, "_rol")) mn = "rol";
    else if (!strcmp(e->name_n->name, "_ror")) mn = "ror";
    else return 0;
    if (!e->args || !e->args->exprs || !e->args->exprs->next) cc_raise("%s(x, n)", e->name_n->name);
    a0 = e->args->exprs;
    a1 = a0->next;
    if (F.ROLPRIOR && !cval(a1, &k) && nk(a0, NK_ID) && nk(a1, NK_FuncCall) && nk(a1->name_n, NK_ID) &&
        a1->name_n->name && !strcmp(a1->name_n->name, "_prior") && a1->args && a1->args->exprs &&
        nk(a1->args->exprs, NK_ID) && !strcmp(a1->args->exprs->name, a0->name)) {
        /* ROLPRIOR: _rol(v, _prior(v)) / _ror(v, _prior(v)) of one variable: the count is evaluated first, then v
           is copied into a scratch register and rotated (069 f_45D28: prior r4, r8; mov r5, r8; rol r5, r4) */
        Op c = g_expr(g, a1, 2, -1, 0);
        int cr = g_to_some_reg(g, c, 2, 0);
        busy_add(g, cr);
        x = g_expr(g, a0, 2, -1, 0);
        if (strcmp(x.kind, "reg") == 0) {
            r = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, r%d", r, x.val);
            g_free(g, x);
            busy_del(g, cr);
        } else {
            busy_del(g, cr);
            r = g_to_owned_reg(g, x, 2, -1, 0);
        }
        g_emitf(g, "%s r%d, r%d", mn, r, cr);
        g_free(g, op_reg(cr, 2));
        g_clobber(g, r);
        set_flags(g, r);
        *out = regty(r, 2, 0, type_new("int", 2, 0));
        return 1;
    }
    {
        int saved_cur = g->has_cur_arg, saved_arg = g->cur_arg;
        if (want >= 0 && param_reg(want) && !busy_has(g, want) &&
            is_unop(a0, "*") && a0->expr && (is_unop(a0->expr, "p++") || nk(a0->expr, NK_ID))) {
            /* a rotate of *p++ is read into the wanted register, as *p++ itself is when it is a call argument */
            g->has_cur_arg = 1;
            g->cur_arg = want;
        }
        x = g_expr(g, a0, 2, want, 0);
        g->has_cur_arg = saved_cur;
        g->cur_arg = saved_arg;
    }
    r = g_to_owned_reg(g, x, 2, want, 0);
    if (cval(a1, &k)) {
        g_emitf(g, "%s r%d, #%d", mn, r, k & 15);
    } else {
        Op c;
        int cr;
        busy_add(g, r);
        c = g_expr(g, a1, 2, -1, 0);
        cr = g_to_some_reg(g, c, 2, 0);
        busy_del(g, r);
        g_emitf(g, "%s r%d, r%d", mn, r, cr);
        g_free(g, op_reg(cr, 2));
    }
    g_clobber(g, r);
    set_flags(g, r);
    *out = regty(r, 2, 0, type_new("int", 2, 0));
    return 1;
}

/* _sof(p) / _seg(p): the C166 intrinsics (TASKING), the segment offset / segment number of a huge pointer; here
 * of a huge pointer register variable (its low / high register) */
static int expr_sofseg(Gen *g, Node *e, int want, Op *out) {
    Var *v;
    int hi;
    if (!nk(e, NK_FuncCall) || !nk(e->name_n, NK_ID) || !e->name_n->name) return 0;
    if (!strcmp(e->name_n->name, "_sof")) hi = 0;
    else if (!strcmp(e->name_n->name, "_seg")) hi = 1;
    else return 0;
    if (!e->args || !e->args->exprs || !nk(e->args->exprs, NK_ID)) cc_raise("%s: a pointer variable", e->name_n->name);
    v = g_lookup(g, e->args->exprs->name);
    if (F.SOFMEM && v && strcmp(v->where, "mem") == 0 && !v->has_page && v->ty && v->ty->size == 4) {
        /* SOFMEM: of a huge pointer in memory or the frame, its low / high word there */
        int cr = g_find_cached(g, "var", 0, 0, cc_strf("%s.%s", v->name, hi ? "hi" : "lo"), 2, NULL);
        if (cr < 0) cr = g_find_cached(g, "var", 0, 0, cc_strf("%s#%s", v->name, hi ? "hi" : "lo"), 2, NULL);
        if (cr >= 0) {
            /* the word just stored from a register is read there */
            busy_add(g, cr);
            g_clobber(g, cr);
            *out = op_reg(cr, 2);
            return 1;
        }
        *out = op_mem(v->addr + 2 * hi, 2);
        out->sym = cc_strf("%s.%s", v->name, hi ? "hi" : "lo");
        return 1;
    }
    if (F.ADRPARAM && v && strcmp(v->where, "home") == 0 && v->has_reg && v->ty && v->ty->size == 4 &&
        !home_has(g, v->reg + hi)) {
        /* ADRPARAM: a homed huge pointer parameter whose register changed: the word of its home */
        *out = op_mem(0x10000 + v->addr + 2 * hi, 2);
        return 1;
    }
    if (!v || !(strcmp(v->where, "reg") == 0 || (F.ADRPARAM && strcmp(v->where, "home") == 0 && v->has_reg)) ||
        !v->ty || v->ty->size != 4)
        cc_raise("%s: a huge pointer register variable", e->name_n->name);
    if (F.SOFCOPY) {
        /* SOFCOPY: the value is a copy in a scratch register, not the pointer's register */
        int t;
        if (want >= 0 && want < 8 && !busy_has(g, want)) t = want;
        else if (F.SOFCOPYRV && want >= 0 && reg_has(g, want) && g->has_cur_rv_target && g->cur_rv_target == want &&
                 !g->asgval) {
            /* SOFCOPYRV: the copy is made in the register variable it is assigned to */
            t = want;
            busy_add(g, t);
        } else t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, r%d", t, v->reg + hi);
        g_clobber(g, t);
        *out = regty(t, 2, 0, type_new("int", 2, 0));
        return 1;
    }
    *out = regty(v->reg + hi, 2, 0, type_new("int", 2, 0));
    return 1;
}

static int expr_more(Gen *g, Node *e, int size, int want, int narrow, Op *out) {
    if (expr_unary(g, e, size, want, narrow, out)) return 1;
    if (expr_cast(g, e, size, want, out)) return 1;
    if (expr_deref(g, e, want, out)) return 1;
    if (expr_binary(g, e, size, want, narrow, out)) return 1;
    if (expr_ternary(g, e, size, want, out)) return 1;
    if (F.PREDECV && (is_unop(e, "--") || is_unop(e, "++")) &&
        (nk(e->expr, NK_ArrayRef) || nk(e->expr, NK_UnaryOp)) && g_etype(g, e->expr)->size == 1)
        e = n_asg(!strcmp(e->op, "--") ? "-=" : "+=", e->expr, n_int(1));
    if (expr_inc_asg(g, e, want, out)) return 1;
    if (expr_prior(g, e, want, out)) return 1;
    if (expr_rotate(g, e, want, out)) return 1;
    if (expr_sofseg(g, e, want, out)) return 1;
    return 0;
}

/* the loader module (0x08000-0x0BFFF, BOOTSAVE R4b) by the function's address name */
static int loader_fn(Gen *g) {
    const char *n = g->fname;
    int v = 0, k;
    if (!n || !((n[0] == 'f' || n[0] == 'n') && n[1] == '_') || strlen(n) != 7) return 0;
    for (k = 2; k < 7; k++) {
        char c = n[k];
        if (!isxdigit((unsigned char)c)) return 0;
        v = (v << 4) | (c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10);
    }
    return v >= 0x8000 && v < 0xC000;
}
/* WNARROW67: a word register variable in R6/R7 outside the loader module, as read under a byte cast or directly */
int wnarrow67_var(Gen *g, Node *e) {
    Var *v;
    while (nk(e, NK_Cast)) e = e->expr;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && !ty_is_ptr(v->ty) &&
           (v->reg == 6 || v->reg == 7) && !loader_fn(g);
}
/* a byte register variable in R8/R9, read through a scratch copy (R3.7b BYTE8) */
int byte8_var(Gen *g, Node *e) {
    Var *v;
    while (nk(e, NK_Cast)) e = e->expr;
    if (!nk(e, NK_ID) || !F.BYTE8) return 0;
    v = g_lookup(g, e->name);
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 1 && v->reg >= 8;
}
/* WLOAD67: a word register variable in r6/r7 (outside the boot loader) set from an indexed byte */
int wload67_rhs(Gen *g, Var *v, Node *rhs) {
    while (nk(rhs, NK_Cast) && cc_type(rhs->to_type, g->typedefs)->size == 2) rhs = rhs->expr;
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && !ty_is_ptr(v->ty) &&
           (v->reg == 6 || v->reg == 7) &&
           (nk(rhs, NK_StructRef) || nk(rhs, NK_ArrayRef) || is_unop(rhs, "*")) &&
           g_etype(g, rhs)->size == 1;
}
static int boolish(Gen *g, Node *e) {
    Var *v;
    if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "==") || !strcmp(e->op, "!=") || !strcmp(e->op, "<") ||
        !strcmp(e->op, ">") || !strcmp(e->op, "<=") || !strcmp(e->op, ">="))) return F.CMPVAL;
    if (is_unop(e, "!") && nk(e->expr, NK_ID) && (v = g_lookup(g, e->expr->name)) && ty_is_bit(v->ty)) return F.CMPVAL;
    if (nk(e, NK_Assignment) && e->op && !strcmp(e->op, "=") && nk(e->lvalue, NK_ID) &&
        (v = g_lookup(g, e->lvalue->name)) && ty_is_bit(v->ty)) return F.BASGV;
    return 0;
}

static int take_lconstw(Gen *g, Node *e, int size, Op *out) {
    /* LCONSTW (scoped pragma '#pragma c166cc lconstw'): (uint16)K32 or (uint16)(K32 >> 16) loads K32 into a
     * 32-bit register pair (preferring an uncached pair from {r4:r5, r10:r11}, else r4:r5) and copies the
     * selected word into a fresh scratch register (069 f_5EED2 0x5EEE2..0x5EF19; 037 0x544A0..0x544D7). */
    static const int PAIRS[2][2] = {{4, 5}, {10, 11}};
    long long lv = 0;
    int hi_word = 0, sh = 0, plo = -1, phi = -1, i, rd;
    unsigned v;
    if (!F.LCONSTW || size != 2 || !nk(e, NK_Cast)) return 0;
    if (cc_type(e->to_type, g->typedefs)->size != 2) return 0;
    if (is_binop(e->expr, ">>") && cval(e->expr->right, &sh) && sh == 16 && g_lcval(e->expr->left, &lv)) {
        hi_word = 1;
    } else if (g_lcval(e->expr, &lv) && (unsigned long long)lv > 0xFFFF) {
        hi_word = 0;
    } else {
        return 0;
    }
    v = (unsigned)lv;
    for (i = 0; i < 2; i++) {
        if (!busy_has(g, PAIRS[i][0]) && !busy_has(g, PAIRS[i][1]) &&
            !cache_get(g, PAIRS[i][0]) && !cache_get(g, PAIRS[i][1])) {
            plo = PAIRS[i][0]; phi = PAIRS[i][1]; break;
        }
    }
    if (plo < 0) {
        for (i = 0; i < 2; i++) {
            if (!busy_has(g, PAIRS[i][0]) && !busy_has(g, PAIRS[i][1])) {
                plo = PAIRS[i][0]; phi = PAIRS[i][1]; break;
            }
        }
    }
    if (plo < 0) return 0;
    busy_add(g, plo);
    busy_add(g, phi);
    g_emitf(g, "mov r%d, #0x%04X", plo, v & 0xFFFF);
    g_emitf(g, "mov r%d, #0x%04X", phi, (v >> 16) & 0xFFFF);
    g_clobber(g, plo);
    g_clobber(g, phi);
    cache_put_const(g, plo, (int)(v & 0xFFFF), 2, "const", 1, g->tick);
    cache_put_const(g, phi, (int)((v >> 16) & 0xFFFF), 2, "const", 1, g->tick);
    rd = g_alloc(g, 2, 0, 1);
    g_emitf(g, "mov r%d, r%d", rd, hi_word ? phi : plo);
    g_clobber(g, rd);
    busy_del(g, plo);
    busy_del(g, phi);
    *out = op_reg(rd, 2);
    return 1;
}

Op g_expr(Gen *g, Node *e, int size, int want, int narrow) {
    int c = 0;
    char *sym;
    Op o;
    if (!e) cc_raise("expr null");
    if (take_lconstw(g, e, size, &o)) return o;
    if (take_byteof(g, e, &o)) return o;
    if (take_arrfold(g, e, &o)) return o;
    if (take_addrfold(g, e, &o)) return o;
    if (take_pdnarrow(g, e, size, &o)) return o;
    if (take_ptrdiff(g, e, want, &o)) return o;
    if ((F.CMPVAL || F.BASGV) && !g->cmpval_in && size == 2 && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "&") || !strcmp(e->op, "|") || !strcmp(e->op, "^")) && (boolish(g, e->left) || boolish(g, e->right))) {
        /* CMPVAL / BASGV apply to the operands of a word &, |, ^ that has a 0/1 operand (a compare, a bit, !bit or
         * a bit assignment) */
        g->cmpval_in = 1;
        o = g_expr(g, e, size, want, narrow);
        g->cmpval_in = 0;
        return o;
    }
    if (F.BASGV && g->cmpval_in && nk(e, NK_Assignment) && e->op && !strcmp(e->op, "=") && nk(e->lvalue, NK_ID) &&
        g_lookup(g, e->lvalue->name) && ty_is_bit(g_lookup(g, e->lvalue->name)->ty) && size == 2) {
        /* BASGV (support): a bit assignment used as a word operand is the assignment, then the bit read back as
         * a 0/1 word (bmov b, PSW.k; mov rT, #0; bmov rT.0, b) */
        g_assignment(g, e);
        return g_expr(g, e->lvalue, size, want, narrow);
    }
    if (F.CMPVAL && g->cmpval_in && size == 2 && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "==") || !strcmp(e->op, "!=") || !strcmp(e->op, "<") || !strcmp(e->op, ">") ||
         !strcmp(e->op, "<=") || !strcmp(e->op, ">="))) {
        /* CMPVAL (support): a compare used as a word value is the ternary c ? 1 : 0 with immediate arms
         * (cmp; jmpr cc_false, L0; mov rT, #1; jmpr cc_UC, L1; L0: mov rT, #0; L1:) */
        Node *t = node_new(NK_TernaryOp);
        t->cond = e;
        t->iftrue = n_int(1);
        t->iffalse = n_int(0);
        g->tern_nozo = 1;
        return g_expr(g, t, 2, want, narrow);
    }
    if ((F.CMPVAL || F.BASGV) && g->cmpval_in && size == 2 && nk(e, NK_ID) && g_lookup(g, e->name) && ty_is_bit(g_lookup(g, e->name)->ty)) {
        /* CMPVAL (support): a bit variable as a word operand is mov rT, #0; bmov rT.0, b */
        Var *v = g_lookup(g, e->name);
        int r = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #0", r);
        g_emitf(g, "bmov r%d.0, 0x%04X.%d", r, v->addr & 0xFFFF, v->bit);
        g_clobber(g, r);
        o = op_reg(r, 2);
        o.ty = type_new("int", 2, 0);
        return o;
    }
    if (F.CMPVAL && g->cmpval_in && size == 2 && is_unop(e, "!") && nk(e->expr, NK_ID) && g_lookup(g, e->expr->name) &&
        ty_is_bit(g_lookup(g, e->expr->name)->ty)) {
        /* CMPVAL (support): !b as a word operand is bmovn PSW.6, b; mov rT, #0; bmov rT.0, PSW.6 */
        Var *v = g_lookup(g, e->expr->name);
        int r;
        g_emitf(g, "bmovn PSW.6, 0x%04X.%d", v->addr & 0xFFFF, v->bit);
        r = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #0", r);
        g_emitf(g, "bmov r%d.0, PSW.6", r);
        g_clobber(g, r);
        o = op_reg(r, 2);
        o.ty = type_new("int", 2, 0);
        return o;
    }
    if (F.PVSCALE && op_addsub(e->op) && nk(e, NK_BinaryOp) && !cval_is(e->right) && !is_scaled(e)) {
        Type *lt = g_etype(g, e->left);
        Type *rt = g_etype(g, e->right);
        Node *al = e->left;
        while (F.ADDRPV && is_binop(al, "+") && cval_is(al->right)) al = al->left;
        if (F.ADDRPV && !ty_ptr_or_arr(lt) && (is_unop(al, "&") || (is_binop(al, "-") && cval_is(al->right) &&
                                                                     is_unop(al->left, "&")))) {
            /* ADDRPV: `&x +/- c + variable` is pointer arithmetic on the address of x */
            Node *ad = is_unop(al, "&") ? al : al->left;
            lt = type_ptr(g_etype(g, ad->expr), 0, 0);
        }
        if (ty_ptr_or_arr(lt) && lt->base && base_sz(lt) > 1 && !ty_ptr_or_arr(rt)) {
            Op ko;
            e = n_binop(e->op, e->left, n_binop("*", e->right, n_int(base_sz(lt))));
            mark_scaled(e);
            if (F.ADDRPV && !strcmp(e->op, "+") && take_addrfold(g, e->left, &ko)) {
                /* ADDRPV: a fixed address plus a variable: the scaled variable first, then the address in the
                 * result register and the add */
                Op ix = g_expr(g, e->right, 2, -1, 0);
                int t, d;
                if (strcmp(ix.kind, "reg") == 0 && ix.size == 1) ix = g_widen(g, ix, 2, -1);
                t = g_to_some_reg(g, ix, 2, 0);
                busy_add(g, t);
                d = (want >= 0 && want != t) ? want : g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, #0x%04X", d, (unsigned)ko.val & 0xFFFF);
                g_clobber(g, d);
                g_emitf(g, "add r%d, r%d", d, t);
                g_free(g, op_reg(t, 2));
                set_flags(g, d);
                return regty(d, 2, 0, lt);
            }
        }
    }
    if (!nk(e, NK_Constant) && !cval(e, &c) && g_is_long(g, e)) {
        Node *t = e;
        if (F.LVOLLOB && size == 1 && nk(e, NK_ID)) {
            Var *v = g_lookup(g, e->name);
            if (v && strcmp(v->where, "mem") == 0 && v->ty && v->ty->is_vol && !v->has_page && !v->frame) {
                int r = g_alloc(g, 1, 0, 1);
                g_emitf(g, "movb %s, [0x%04X]", cc_rname(r, 1), (unsigned)(v->addr + 2) & 0xFFFF);
                g_emitf(g, "movb %s, [0x%04X]", cc_rname(r, 1), (unsigned)v->addr & 0xFFFF);
                g_clobber(g, r);
                o = op_reg(r, 1);
                o.sign = v->ty->sign;
                return o;
            }
        }
        LVal x = g_ltrunc(g, e, want);
        int sh = 0;
        while (nk(t, NK_Cast) && g_is_long(g, t->expr)) t = t->expr;
        if (strcmp(x.kind, "mem") == 0) {
            o = op_mem(x.addr, 2);
            if (x.addr == 0xFE0C && is_binop(t, ">>") && cval(t->right, &sh) && sh == 16 &&
                !nk(t->left, NK_ID))
                o.mdsrc = cc_strdup("MDH");
            else if (nk(t, NK_ID)) {
                Var *v = g_lookup(g, t->name);
                if (F.FARRD && v && v->has_page) {
                    int r = g_alloc(g, 2, 0, 1);
                    g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
                    g_emitf(g, "mov r%d, [0x%04X]", r, x.addr & 0xFFFF);
                    g_clobber(g, r);
                    g_setdesc(g, r, cc_strf("%s.lo", t->name), 2, "st", NULL);
                    o = op_reg(r, 2);
                    o.sign = v->ty ? v->ty->sign : 0;
                    o.ty = v->ty;
                    return o;
                }
                o.sign = v && v->ty ? v->ty->sign : 0;
                o.sym = cc_strf("%s.lo", t->name);
            } else if (is_binop(t, ">>") && cval(t->right, &sh) && sh == 16 && nk(t->left, NK_ID)) {
                Var *v = g_lookup(g, t->left->name);
                o.sign = v && v->ty ? v->ty->sign : 0;
                o.sym = cc_strf("%s.hi", t->left->name);
            }
            return o;
        }
        if (strcmp(x.kind, "reg") == 0) {
            o = op_reg(x.lo, 2);
            if (nk(t, NK_ID)) {
                Var *v = g_lookup(g, t->name);
                o.sign = v && v->ty ? v->ty->sign : 0;
            } else if (is_binop(t, ">>") && cval(t->right, &sh) && sh == 16 && nk(t->left, NK_ID)) {
                Var *v = g_lookup(g, t->left->name);
                o.sign = v && v->ty ? v->ty->sign : 0;
            }
            return o;
        }
        cc_raise("long value used as a word");
    }
    if (cval(e, &c)) {
        sym = imm_sym(e);
        if (!sym) sym = cc_strf("%d", c);
        o = op_imm(c, size, sym);
        o.sign = 1;
        return o;
    }
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        int r;
        if (F.FNADDR && v && strcmp(v->where, "func") == 0) {
            /* FNADDR: a function designator used as a value is its address (offset in its segment) */
            int off = 0, seg = 0, o16 = 0;
            cc_func_target(e->name, &off, &seg, &o16);
            /* an address is loaded into a register of its own, never folded into an instruction, except
             * when it is assigned to a register variable */
            if (want >= 0 && reg_has(g, want) && rv_assign_is(g, want)) {
                g_emitf(g, "mov r%d, #0x%04X", want, o16 & 0xFFFF);
                g_clobber(g, want);
                return op_reg(want, 2);
            }
            if (want >= 0 && reg_has(g, want)) return op_imm(o16 & 0xFFFF, 2, NULL);
            if (want >= 0 && reg_has(g, want) && !busy_tmp_has(g, want) && rv_assign_is(g, want)) {
                r = want;
                busy_add(g, r);
            } else {
                r = g_alloc(g, 2, 0, 1);
            }
            g_emitf(g, "mov r%d, #0x%04X", r, o16 & 0xFFFF);
            g_clobber(g, r);
            if (F.SYMADDRK && g->nsymk < 16) g->symk[g->nsymk++] = o16 & 0xFFFF;
            cache_put_const(g, r, o16 & 0xFFFF, 2, NULL, 0, g->stmt_no);
            return op_reg(r, 2);
        }
        if (strcmp(v->where, "home") == 0) {
            if (!g->in_args && v->has_reg && home_has(g, v->reg) && !(v->ty && v->ty->is_vol)) {
                o = op_reg(v->reg, v->ty->size);
                o.sign = v->ty->sign;
                o.ty = v->ty;
                return o;
            }
            if (F.HOMEPTRC && v->ty && ty_is_ptr(v->ty)) {
                r = id_cached(g, v);
                if (r >= 0) {
                    o = op_reg(r, v->ty->size);
                    o.sign = v->ty->sign;
                    o.ty = v->ty;
                    return o;
                }
            }
            if (want >= 0 && want >= 12 && !busy_has(g, want) && v->ty->size == 2) {
                r = want;
                busy_add(g, r);
            } else if (F.HOMEBLD && v->ty->size == 1) {
                unsigned av = 0;
                int any = 0, hi;
                for (hi = 0; hi < SCRATCH_B_N; hi++) {
                    int x = SCRATCH_B[hi];
                    Cache *hc = cache_get(g, x);
                    if (hc && strcmp(hc->kind, "var") == 0 && hc->size == 1 && cache_how_is(hc, "ld"))
                        av |= 1u << x;
                }
                for (hi = 0; hi < SCRATCH_B_N; hi++) {
                    int x = SCRATCH_B[hi];
                    if (!busy_has(g, x) && !(av & (1u << x))) any = 1;
                }
                r = g_alloc(g, 1, any ? av : 0, 1);
            } else {
                r = g_alloc(g, v->ty->size, 0, 1);
            }
            g_emitf(g, "%s %s, %s", v->ty->size == 1 ? "movb" : "mov", cc_rname(r, v->ty->size),
                    v->addr ? cc_strf("[r0+#0x%04X]", v->addr) : "[r0]");
            g_clobber(g, r);
            if (((F.HOMEPTRC && v->ty && ty_is_ptr(v->ty)) || (F.CACHE_LOADED_BYTE_VARIABLES && v->ty && v->ty->size == 1)) && r < 12)
                g_setdesc(g, r, v->name, v->ty->size, "ld", NULL);
            o = op_reg(r, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (F.FARRD && strcmp(v->where, "mem") == 0 && v->has_page && v->ty->size <= 2 &&
            strcmp(v->ty->kind, "array") != 0 && strcmp(v->ty->kind, "struct") != 0 &&
            !ty_is_bit(v->ty) && !ty_is_ptr(v->ty)) {
            int t;
            if (v->ty->size == 1 && size == 2 && !narrow && !(want >= 0 && reg_has(g, want))) {
                t = (F.FAREXTP && want >= 0 && !busy_has(g, want)) ? want : g_alloc(g, 2, 0, 1);
                g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
                g_emitf(g, "%s r%d, [0x%04X]", v->ty->sign ? "movbs" : "movbz", t, v->addr & 0xFFFF);
                g_clobber(g, t);
                o = op_reg(t, 2);
                o.sign = v->ty->sign;
                return o;
            }
            t = g_alloc(g, v->ty->size, 0, 1);
            g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
            g_emitf(g, "%s %s, [0x%04X]", v->ty->size == 1 ? "movb" : "mov", cc_rname(t, v->ty->size), v->addr & 0xFFFF);
            g_clobber(g, t);
            o = op_reg(t, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (strcmp(v->where, "reg") == 0 && v->ty->size == 1 && v->reg >= 8 && F.BYTE8) {
            int prev = -1, t;
            if (want >= 0 && want < 8 && reg_has(g, want)) {
                g_emitf(g, "mov r%d, r%d", want, v->reg);
                g_clobber(g, want);
                o = op_reg(want, 1);
                o.sign = v->ty->sign;
                o.ty = v->ty;
                return o;
            }
            for (;;) {
                int r2 = cache_iter(g, prev);
                Cache *c;
                if (r2 < 0) break;
                prev = r2;
                c = cache_get(g, r2);
                if (c && strcmp(c->kind, "rv8") == 0 && strcmp(c->name, v->name) == 0 && !busy_has(g, r2)) {
                    busy_add(g, r2);
                    o = op_reg(r2, 1);
                    o.sign = v->ty->sign;
                    o.ty = v->ty;
                    return o;
                }
            }
            t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, v->reg);
            g_clobber(g, t);
            o = op_reg(t, 1);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (F.WNARROW67 && size == 1 && wnarrow67_var(g, e)) {
            /* WNARROW67: a word register variable in R6/R7 read as a byte is copied to a scratch register by a
             * word move first, as R8-R15 are (`mov r4, r7; cmpb rl4, [m]`, `mov r4, r6; movb [m], rl4`) */
            int t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, v->reg);
            g_clobber(g, t);
            o = op_reg(t, 1);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (strcmp(v->where, "reg") == 0) {
            o = op_reg(v->reg, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            if (set_has(&g->params, e->name)) {
                int u = map_int(&g->uses, e->name, 0) - 1;
                map_put_int(&g->uses, e->name, u);
                o.last = u == 0 && g->loopdepth == 0;
                if (F.LASTPAR && !((v->reg >= 12 && v->reg <= 15))) o.last = 0;
                /* NOLASTPAR: a parameter at its last use in the value of a store to a memory variable is not
                 * computed in place (the value goes to a scratch register) */
                if (F.NOLASTPAR && g->store_mem_rhs) o.last = 0;
            }
            return o;
        }
        if (ty_is_bit(v->ty) && F.BITB && size == 1 && narrow) {
            r = g_alloc(g, 1, 0, 1);
            g_emitf(g, "movb %s, #0", cc_rname(r, 1));
            g_emitf(g, "bmov r%d.0, 0x%04X.%d", r, v->addr & 0xFFFF, v->bit);
            g_clobber(g, r);
            o = op_reg(r, 1);
            o.ty = type_new("int", 1, 0);
            return o;
        }
        if (ty_is_bit(v->ty)) cc_raise("bit value in expression");
        if (strcmp(v->ty->kind, "array") == 0) {
            if (F.FRARRV && v->frame) {
                /* FRARRV: a frame array in its value context is its frame address, r0 plus its offset (an
                 * immediate of the 0x10000-based frame address would be wrong code) */
                int off = v->addr - 0x10000;
                int r = (want >= 0 && !busy_has(g, want)) ? want : g_alloc(g, 2, 0, 1);
                if (off) {
                    if (off <= 15) g_emitf(g, "mov r%d, #%d", r, off);
                    else g_emitf(g, "mov r%d, #0x%04X", r, (unsigned)off & 0xFFFF);
                    g_emitf(g, "add r%d, r0", r);
                } else {
                    g_emitf(g, "mov r%d, r0", r);
                }
                g_clobber(g, r);
                o = op_reg(r, 2);
                o.ty = type_ptr(v->ty->base, 0, 0);
                return o;
            }
            if (F.FLNEAR && v->has_page && !v->frame) {
                /* FLNEAR: a paged (flash) array in its value context is a near pointer: the address through the
                 * data page pointer that holds its page */
                int i;
                for (i = 0; i < 4; i++)
                    if (DPP[i] == v->page) {
                        int na = (i << 14) | (v->addr & 0x3FFF);
                        addr_imm_add(g, na, e->name, 0, 0);
                        return op_imm(na, 2, NULL);
                    }
            }
            o = op_imm(v->addr, 2, NULL);
            return o;
        }
        r = id_cached(g, v);
        if (r >= 0) {
            o = op_reg(r, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (v->has_live && !g->in_args && home_has(g, v->live_reg)) {
            o = op_reg(v->live_reg, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        if (v->frame) {
            if (want >= 0 && (!busy_has(g, want) || (F.FRREGV && reg_has(g, want) && want == g->cur_rv_target)) &&
                (v->ty->size == 2 || want < 8)) {
                r = want;
                busy_add(g, r);
            } else {
                int saved = g->has_req_class;
                char savedc[16];
                snprintf(savedc, sizeof savedc, "%s", g->req_class);
                g->has_req_class = 1;
                snprintf(g->req_class, sizeof g->req_class, "frame");
                g->has_frame_names = 1;
                map_clear(&g->frame_names);
                {
                    int i;
                    for (i = 0; i < g->frame.n; i++) set_add(&g->frame_names, g->frame.s[i]);
                    for (i = 0; i < g->ovf_homes.n; i++) set_add(&g->frame_names, g->ovf_homes.s[i]);
                }
                r = g_alloc(g, v->ty->size, 0, 1);
                g->has_req_class = saved;
                if (saved) snprintf(g->req_class, sizeof g->req_class, "%s", savedc);
            }
            g_emitf(g, "%s %s, [0x%05X]", v->ty->size == 1 ? "movb" : "mov", cc_rname(r, v->ty->size), v->addr & 0x1FFFF);
            g_clobber(g, r);
            if (!(F.FRARGNC && r >= 12)) {
                g_setdesc(g, r, v->name, v->ty->size, "ld", NULL);
                if (!(F.FHOLDPTR && !(v->ty && ty_is_ptr(v->ty))) &&
                    !(F.HOMENH && strs_has(&g->ovf_homes, v->name)))
                    g_hold(g, r);
            }
            g->has_flags = 1;
            g->flags_reg = r;
            o = op_reg(r, v->ty->size);
            o.sign = v->ty->sign;
            o.ty = v->ty;
            return o;
        }
        o = op_mem(v->addr, v->ty->size);
        o.sign = v->ty->sign;
        o.ty = v->ty;
        o.sym = v->name;
        return o;
    }
    if (expr_more(g, e, size, want, narrow, &o)) return o;
    if (nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        strcmp(e->name_n->name, "_bfz") == 0) {
        /* BFZERO: c.f = 0 is `mov rT, #~m; and [c], rT`, the mask loaded for this write (not taken from a register
         * that holds it) */
        Node *a0 = e->args && e->args->exprs ? e->args->exprs : NULL;
        Var *cv;
        int m = 0, t;
        if (!a0 || !a0->next || !cval(a0->next, &m)) cc_raise("bfz");
        cv = g_lookup(g, a0->name);
        if (!cv) cc_raise("bfz");
        t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #0x%04X", t, m & 0xFFFF);
        g_emitf(g, "and [0x%04X], r%d", cv->addr & 0xFFFF, t);
        g_clobber(g, t);
        g_invalidate_var(g, a0->name);
        g->has_flags = 0;
        g_free(g, op_reg(t, 2));
        return op_none();
    }
    if (nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        strcmp(e->name_n->name, "_bfwp1") == 0) {
        Node *a0 = e->args && e->args->exprs ? e->args->exprs : NULL;
        int pos = 0, r;
        Op ad;
        char ind[80];
        if (!a0 || !a0->next || !cval(a0->next, &pos)) cc_raise("bfwp1");
        ad = g_addr_operand(g, nk(a0, NK_ArrayRef) ? n_binop("+", a0->name_n, a0->subscript) : a0->expr);
        r = g_alloc(g, 2, 0, 1);
        snprintf(ind, sizeof ind, "%s", g_ind_text(g, ad));
        g_emitf(g, "mov r%d, %s", r, ind);
        if (pos < 8)
            g_emitf(g, "bfldl r%d, #0x%02X, #0x%02X", r, 1 << pos, 1 << pos);
        else
            g_emitf(g, "bfldh r%d, #0x%02X, #0x%02X", r, 1 << (pos - 8), 1 << (pos - 8));
        g_emitf(g, "mov %s, r%d", ind, r);
        g_clobber(g, r);
        g->has_flags = 0;
        g_free(g, op_reg(r, 2));
        g_free(g, ad);
        return op_none();
    }
    if (nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        strcmp(e->name_n->name, "_bfwb") == 0) {
        /* BFBIT: c.f = b (one-bit field, b a bit): the shifted bit is formed first, then the container is read,
         * the field cleared, the bit or-ed in and the container stored:
         * `mov rT, #0; bmov rT.0, b; and rT, #1; shl rT, #pos; mov rC, [c]; and rC, #~m; or rC, rT; mov [c], rC` */
        Node *a0 = e->args && e->args->exprs ? e->args->exprs : NULL;
        Var *cv;
        BitLeaf bl;
        int pos = 0, t, c, skip;
        if (!a0 || !a0->next || !a0->next->next || !cval(a0->next->next, &pos)) cc_raise("bfwb");
        cv = g_lookup(g, a0->name);
        bl = g_bit_leaf(g, a0->next);
        if (!cv || !bl.ok) cc_raise("bfwb");
        skip = F.BFBIT2 && bfw_g == g && bfw_n == g->nout && bfw_c >= 0 && g->nout > 0 &&
               strcmp(g->out[g->nout - 1], bfw_line) == 0;
        t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #0", t);
        g_emitf(g, "bmov r%d.0, %s", t, g_bit_addr(g, bl));
        g_emitf(g, "and r%d, #1", t);
        if (pos) g_emitf(g, "shl r%d, #%d", t, pos);
        g_clobber(g, t);
        busy_add(g, t);
        /* BFBIT2: the write directly after another BFBIT write (no line between) reads its container into
         * the register after the one that still holds the previous result (R5 -> R2) */
        skip = skip && bfw_c != t && !busy_has(g, bfw_c);
        if (skip) busy_add(g, bfw_c);
        c = g_alloc(g, 2, 0, 1);
        if (skip) busy_del(g, bfw_c);
        g_emitf(g, "mov r%d, [0x%04X]", c, cv->addr & 0xFFFF);
        g_emitf(g, "and r%d, #0x%04X", c, (~(1 << pos)) & 0xFFFF);
        g_emitf(g, "or r%d, r%d", c, t);
        g_emitf(g, "mov [0x%04X], r%d", cv->addr & 0xFFFF, c);
        g_clobber(g, c);
        bfw_g = g; bfw_n = g->nout; bfw_c = c;
        snprintf(bfw_line, sizeof bfw_line, "%s", g->out[g->nout - 1]);
        g_free(g, op_reg(t, 2));
        g_free(g, op_reg(c, 2));
        return op_none();
    }
    if (nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        (strcmp(e->name_n->name, "_bfr") == 0 || strcmp(e->name_n->name, "_bfrp") == 0)) {
        Node *a0;
        int pos = 0, w = 0, r;
        Op opb;
        if (!e->args || !e->args->exprs || !e->args->exprs->next || !e->args->exprs->next->next)
            cc_raise("bfr");
        a0 = e->args->exprs;
        if (!cval(a0->next, &pos) || !cval(a0->next->next, &w)) cc_raise("bfr");
        opb = g_expr(g, a0, 2, -1, 0);
        r = g_to_some_reg(g, opb, 2, 0);
        g_clobber(g, r);
        if (pos) g_emitf(g, "shr r%d, #%d", r, pos);
        if (pos + w < 16) g_emitf(g, "and r%d, #0x%04X", r, (1 << w) - 1);
        g_clobber(g, r);
        g->has_flags = 1;
        g->flags_reg = r;
        o = op_reg(r, 2);
        o.sign = 0;
        o.ty = type_new("int", 2, 0);
        return o;
    }
    if (nk(e, NK_FuncCall)) {
        Var *fv;
        Type *rt;
        int sz;
        {
            /* ARGWNEST: a call nested in an argument leaves the outer argument's wanted register in place */
            int sv_haw = g->has_arg_want, sv_aw = g->arg_want;
            g_call(g, e);
            if (F.ARGWNEST) {
                g->has_arg_want = sv_haw;
                g->arg_want = sv_aw;
            }
        }
        if (!nk(e->name_n, NK_ID)) {
            rt = g_etype(g, e);                 /* NCALLI: the return type of the cast */
        } else {
            if (!e->name_n->name) cc_raise("expr call name");
            fv = map_get(g->globals, e->name_n->name);
            if (!fv || !fv->ty) cc_raise("expr call name");
            rt = fv->ty;
        }
        busy_add(g, 4);
        sz = rt->size ? rt->size : 2;
        if (F.CALLWANT && want >= 12 && want <= 15 && !busy_has(g, want) && sz == 2) {
            busy_del(g, 4);
            busy_add(g, want);
            g_emitf(g, "mov r%d, r4", want);
            g_clobber(g, want);
            o = op_reg(want, 2);
            o.sign = rt->sign;
            o.ty = rt;
            return o;
        }
        o = op_reg(4, sz);
        o.sign = rt->sign;
        o.ty = rt;
        o.callres = 1;
        return o;
    }
    if (F.CMPVAL && nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, ">") || !strcmp(e->op, "<") || !strcmp(e->op, ">=") ||
         !strcmp(e->op, "<=") || !strcmp(e->op, "==") || !strcmp(e->op, "!="))) {
        char *lf = g_newlab(g), *le = g_newlab(g);
        int r;
        g_cond(g, e, lf, 0, NULL);
        r = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #1", r);
        g_emitf(g, "jmpr cc_UC, %s", le);
        g_label(g, lf);
        g_emitf(g, "mov r%d, #0", r);
        g_label(g, le);
        g_clobber(g, r);
        return op_reg(r, 2);
    }
    cc_raise("expr %s%s%s is not ported", nk_name(e->kind), e->op ? " " : "", e->op ? e->op : "");
    return op_none();
}
