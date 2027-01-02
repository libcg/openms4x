#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned ck_run(Gen *g);
int ck_holds_var(Gen *g, int r, const char *v);

static int assign_value(Gen *g, Var *v, Node *rhs);
static void store_indirect(Gen *g, Node *addr, Node *rhs);
static int compound(Gen *g, Node *a);

static int byte_ok(int r) { return r >= 0 && r < 8; }

static unsigned bit_of(int r) {
    if (r < 0 || r > 15) return 0;
    return 1u << r;
}

static int reg_in(const int *a, int n, int r) {
    int i;
    for (i = 0; i < n; i++) if (a[i] == r) return 1;
    return 0;
}

static int kind_is(Op o, const char *k) { return strcmp(o.kind, k) == 0; }

static int page_reg_of(Op o) { return o.seg <= -2 ? -o.seg - 2 : -1; }

static void clr_flags(Gen *g) { g->has_flags = 0; }

static void set_flags(Gen *g, int r) { g->has_flags = 1; g->flags_reg = r; }

static void copy_txt(char *dst, size_t n, const char *s) {
    snprintf(dst, n, "%s", s ? s : "");
}

static void slot_of(char *dst, size_t n, int frame, int addr) {
    if (frame) snprintf(dst, n, "[0x%05X]", addr & 0x1FFFF);
    else snprintf(dst, n, "[0x%04X]", addr & 0xFFFF);
}

static void emit_slot(Gen *g, int frame, int addr, int size, const char *src) {
    char slot[24];
    slot_of(slot, sizeof slot, frame, addr);
    g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", slot, src);
}

static int base_or_1(const Type *t) {
    if (t && t->base && t->base->size) return t->base->size;
    return 1;
}

static Node *strip_casts(Node *e) {
    while (nk(e, NK_Cast)) e = e->expr;
    return e;
}

static int name_in(Node *e, const char *name) {
    NVec v;
    int i, hit = 0;
    if (!e || !name) return 0;
    nvec_init(&v);
    finder_collect(e, NK_ID, &v);
    for (i = 0; i < v.n; i++)
        if (v.p[i] && v.p[i]->name && strcmp(v.p[i]->name, name) == 0) { hit = 1; break; }
    free(v.p);
    return hit;
}

static void drop_vars(Gen *g, int incl_at) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (!c || strcmp(c->kind, "var") != 0) continue;
        if (!incl_at && c->name[0] == '@') continue;
        if (F.HOMEPTRC && !c->key_int && c->name[0] != '@') {
            Var *hv = map_get(&g->vars, c->name);
            if (hv && (strcmp(hv->where, "home") == 0 || hv->frame) && hv->ty && ty_is_ptr(hv->ty))
                continue;
        }
        cache_del(g, r);
    }
}

static void drop_alias_keep(Gen *g, const char *keep_name) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (!c || strcmp(c->kind, "var") != 0 || c->name[0] == '@') continue;
        if (keep_name && strcmp(c->name, keep_name) == 0) continue;
        if (F.ROMKEEP && cache_how_is(c, "rom")) continue;
        if (F.PTRSTKEEP && cache_how_is(c, "pst")) continue;
        if (F.HOMEPTRC && !c->key_int) {
            Var *hv = map_get(&g->vars, c->name);
            if (hv && (strcmp(hv->where, "home") == 0 || hv->frame) && hv->ty && ty_is_ptr(hv->ty))
                continue;
        }
        /* COPYKEEP units: a store into a frame local keeps the cache entry of a byte scratch register that
         * still holds a byte variable loaded from memory, across a run of such copies (069 f_45D28 0x45E26) */
        if (F.COPYKEEP && r >= 1 && r <= 5 && c->size == 1 && cache_how_is(c, "ld") &&
            !c->key_int && ck_run(g) && ck_holds_var(g, r, c->name))
            continue;
        cache_del(g, r);
    }
}

static void drop_cache_name(Gen *g, const char *name) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0) {
            if (c->alias[0] && strcmp(c->alias, name) == 0)
                c->alias[0] = 0;
            if (strcmp(c->name, name) == 0) {
                if (c->alias[0]) {
                    copy_txt(c->name, sizeof c->name, c->alias);
                    c->alias[0] = 0;
                    cache_set_how(g, r, "ld");
                } else {
                    cache_del(g, r);
                }
            }
        }
        else if (F.LCALLST && c && strcmp(c->kind, "var") == 0 && strncmp(c->name, name, strlen(name)) == 0 &&
                 (strcmp(c->name + strlen(name), "#clo") == 0 || strcmp(c->name + strlen(name), "#chi") == 0))
            cache_del(g, r);
    }
}

static int cached_name(Gen *g, const char *name) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0 && strcmp(c->name, name) == 0) return 1;
    }
    return 0;
}

static const char *alu_mn(const char *op, int byte) {
    if (!strcmp(op, "&")) return byte ? "andb" : "and";
    if (!strcmp(op, "|")) return byte ? "orb" : "or";
    if (!strcmp(op, "^")) return byte ? "xorb" : "xor";
    if (!strcmp(op, "+")) return byte ? "addb" : "add";
    if (!strcmp(op, "-")) return byte ? "subb" : "sub";
    return NULL;
}

static int alu_mem_op(const char *op) {
    return op && (!strcmp(op, "&") || !strcmp(op, "|") || !strcmp(op, "^") ||
                  !strcmp(op, "+") || !strcmp(op, "-"));
}

static void long_mn(const char *op, const char **lo, const char **hi) {
    *lo = *hi = NULL;
    if (!strcmp(op, "+")) { *lo = "add"; *hi = "addc"; }
    else if (!strcmp(op, "-")) { *lo = "sub"; *hi = "subc"; }
    else if (!strcmp(op, "&")) { *lo = "and"; *hi = "and"; }
    else if (!strcmp(op, "|")) { *lo = "or"; *hi = "or"; }
    else if (!strcmp(op, "^")) { *lo = "xor"; *hi = "xor"; }
}

static int psw_op(const char *op) {
    if (!op) return -1;
    if (!strcmp(op, "^")) return 0;
    if (!strcmp(op, "&")) return 1;
    if (!strcmp(op, "|")) return 2;
    return -1;
}

static const char *bit_mn(const char *op) {
    if (!strcmp(op, "|=")) return "bor";
    if (!strcmp(op, "&=")) return "band";
    if (!strcmp(op, "^=")) return "bxor";
    return NULL;
}

static int is_bitop_node(Node *e) {
    return nk(e, NK_BinaryOp) && psw_op(e->op) >= 0;
}

static int bit_str(BitLeaf b) { return b.ok && !b.is_mask; }

static void emit_add_disp(Gen *g, int ra, int disp) {
    unsigned d = (unsigned)disp & 0xFFFF;
    if (d < 16) g_emitf(g, "add r%d, #%u", ra, d);
    else g_emitf(g, "add r%d, #0x%04X", ra, d);
}

static Node *cast_u32_if(Gen *g, Node *e, int lt) {
    Type *t = g_etype(g, e);
    int need = t && (lt ? t->size < 4 : t->size != 4);
    if (need) return n_cast_t(type_new("int", 4, 0), e);
    return e;
}

static int word_token(const char *s, const char **end) {
    const char *p = s;
    if (!p || !((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
                (*p >= '0' && *p <= '9') || *p == '_'))
        return 0;
    while ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
           (*p >= '0' && *p <= '9') || *p == '_')
        p++;
    if (end) *end = p;
    return 1;
}

static int stops_scan(const char *t) {
    size_t n;
    if (!t || !t[0]) return 0;
    n = strlen(t);
    if (t[n - 1] == ':') return 1;
    if (t[0] == ';') return 1;
    if (!strncmp(t, "calls", 5) || !strncmp(t, "calla", 5)) return 1;
    if (!strncmp(t, "ret", 3) || !strncmp(t, "jmp", 3)) return 1;
    if (!strncmp(t, "jnb", 3) || !strncmp(t, "jb", 2)) return 1;
    return 0;
}

static const char *lstrip(const char *s) {
    while (s && (*s == ' ' || *s == '\t')) s++;
    return s ? s : "";
}

/* 1 and *out set when a straight-line byte store of name is a known constant. */
static int known_const(Gen *g, const char *name, int *out) {
    Var *v = map_get(g->globals, name);
    char addr[16];
    int k;
    if (!v || strcmp(v->where, "mem") != 0 || !v->ty || v->ty->size != 1 || v->ty->is_vol ||
        strcmp(v->ty->kind, "int") != 0 || v->has_page)
        return 0;
    snprintf(addr, sizeof addr, "0x%04X", v->addr & 0xFFFF);
    for (k = g->nout - 1; k >= 0; k--) {
        const char *t = lstrip(g->out[k]);
        char pref[40], word[64];
        const char *w, *e;
        size_t wn;
        if (stops_scan(t)) return 0;
        snprintf(pref, sizeof pref, "movb [%s], ", addr);
        if (!strncmp(t, pref, strlen(pref))) {
            w = t + strlen(pref);
            if (word_token(w, &e) && *e == 0) {
                int j;
                wn = (size_t)(e - w);
                if (wn == 0 || wn >= sizeof word) return 0;
                memcpy(word, w, wn);
                word[wn] = 0;
                if (!strcmp(word, "ZEROS")) { *out = 0; return 1; }
                if (!strcmp(word, "ONES")) { *out = 0xFF; return 1; }
                for (j = k - 1; j >= 0; j--) {
                    const char *u = lstrip(g->out[j]);
                    char pat[80];
                    snprintf(pat, sizeof pat, "movb %s, #", word);
                    if (!strncmp(u, pat, strlen(pat))) {
                        char *end = NULL;
                        long vnum;
                        const char *num = u + strlen(pat);
                        const char *ee;
                        if (!word_token(num, &ee) || *ee) return 0;
                        vnum = strtol(num, &end, 0);
                        if (!end || *end) return 0;
                        *out = (int)vnum & 0xFF;
                        return 1;
                    }
                    if (strstr(u, word) || (u[0] && u[strlen(u) - 1] == ':')) return 0;
                }
                return 0;
            }
        }
        if (strstr(t, addr)) return 0;
    }
    return 0;
}

void g_invalidate_var(Gen *g, const char *name) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (c && strcmp(c->kind, "var") == 0) {
            if (c->alias[0] && strcmp(c->alias, name) == 0)
                c->alias[0] = 0;
            if (strcmp(c->name, name) == 0) {
                if (c->alias[0]) {
                    copy_txt(c->name, sizeof c->name, c->alias);
                    c->alias[0] = 0;
                    cache_set_how(g, r, "ld");
                } else {
                    cache_del(g, r);
                }
            }
        }
    }
}

static void emit_step(Gen *g, int d, int sz, const char *rn, int step) {
    g_emitf(g, "%s %s, #%d", d > 0 ? (sz == 1 ? "addb" : "add") : (sz == 1 ? "subb" : "sub"), rn, step);
}

/* WARRBASE: a word element of a memory array indexed by a byte variable in memory (not a register variable) is addressed
   base first: mov rA, #base; movbz rI, [i]; shl rI, #1; add rA, rI (069 f_5640E 0x5716C..0x571A4). Word indexes keep
   the old order: stock has no stepped word element with a word memory index in either form. */
static int warrbase_addr(Gen *g, Node *arr, Node *sub) {
    Var *gv, *iv;
    Node *s = sub;
    int ra, ri;
    Op ix;
    if (!F.WARRBASE || !nk(arr, NK_ID)) return -1;
    gv = g_lookup(g, arr->name);
    if (!gv || strcmp(gv->where, "mem") != 0 || gv->has_page || gv->frame || !gv->ty || strcmp(gv->ty->kind, "array") != 0 ||
        !gv->ty->base || gv->ty->base->size != 2 || (unsigned)gv->addr > 0xFFFF)
        return -1;
    while (nk(s, NK_Cast)) s = s->expr;
    iv = nk(s, NK_ID) ? g_lookup(g, s->name) : NULL;
    if (!iv || strcmp(iv->where, "mem") != 0 || iv->frame || iv->has_page || !iv->ty || iv->ty->size != 1) return -1;
    ra = g_alloc(g, 2, 0, 1);
    g_emitf(g, "mov r%d, #0x%04X", ra, (unsigned)gv->addr & 0xFFFF);
    g_clobber(g, ra);
    busy_add(g, ra);
    ix = g_expr(g, n_binop("*", sub, n_int(2)), 2, -1, 0);
    if (kind_is(ix, "reg") && ix.size == 1) ix = g_widen(g, ix, 2, -1);
    ri = g_to_some_reg(g, ix, 2, 0);
    g_emitf(g, "add r%d, r%d", ra, ri);
    g_free(g, op_reg(ri, 2));
    return ra;
}

void g_incdec(Gen *g, Node *lv, int d) {
    Var *v = NULL;
    if (!lv) cc_raise("incdec on non-variable");
    if (nk(lv, NK_ID)) v = g_lookup(g, lv->name);
    if (!v && F.INCPTR && (nk(lv, NK_ArrayRef) || is_unop(lv, "*"))) {
        Node *addr = nk(lv, NK_ArrayRef) ? n_binop("+", lv->name_n, lv->subscript) : lv->expr;
        Type *pty = g_etype(g, addr);
        int sz, a, t;
        char rn[16];
        if (!pty || !ty_is_ptr(pty) || pty->is_far || pty->is_huge || !pty->base)
            cc_raise("incdec on non-variable");
        sz = pty->base->size;
        if (F.INCMEMEL && (sz == 1 || sz == 2) && is_binop(addr, "+") && nk(addr->left, NK_ID) &&
            cval(addr->right, &t) && map_has(g->globals, addr->left->name) && !map_has(&g->vars, addr->left->name)) {
            /* a constant-index element of a memory array steps like a memory variable */
            Var *gv = map_get(g->globals, addr->left->name);
            if (gv && !strcmp(gv->where, "mem") && !gv->has_page && !gv->frame && gv->ty &&
                !strcmp(gv->ty->kind, "array")) {
                g_emitf(g, "%s%s [0x%04X], ONES", d > 0 ? "sub" : "add", sz == 1 ? "b" : "",
                        (unsigned)(gv->addr + t * sz) & 0xFFFF);
                cache_drop_vars(g);
                clr_flags(g);
                return;
            }
        }
        if (F.ARRINCIDX && sz == 1 && is_binop(addr, "+") && nk(addr->left, NK_ID) && !cval(addr->right, &t) &&
            map_has(g->globals, addr->left->name) && !map_has(&g->vars, addr->left->name)) {
            /* ARRINCIDX: a byte element of a memory array with a variable index is stepped through a pointer built index
               first (069 f_5640E 0x56754: movbz r4, [0x8088]; mov r5, #0x818C; add r5, r4) */
            Var *gv = map_get(g->globals, addr->left->name);
            if (gv && !strcmp(gv->where, "mem") && !gv->has_page && !gv->frame && gv->ty &&
                !strcmp(gv->ty->kind, "array")) {
                int ri = g_to_some_reg(g, g_expr(g, addr->right, 2, -1, 0), 2, 0);
                a = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, #0x%04X", a, (unsigned)gv->addr & 0xFFFF);
                g_emitf(g, "add r%d, r%d", a, ri);
                g_clobber(g, a);
                g_free(g, op_reg(ri, 2));
                goto have_addr;
            }
        }
        if (sz == 2 && nk(lv, NK_ArrayRef) && (a = warrbase_addr(g, lv->name_n, lv->subscript)) >= 0) goto have_addr;
        a = g_to_some_reg(g, g_expr(g, addr, 2, -1, 0), 2, 0);
    have_addr:
        t = g_alloc(g, sz, bit_of(a), 1);
        copy_txt(rn, sizeof rn, cc_rname(t, sz == 1 ? 1 : 2));
        g_emitf(g, "%s %s, [r%d]", sz == 1 ? "movb" : "mov", rn, a);
        g_emitf(g, "%s %s, #1", d > 0 ? (sz == 1 ? "addb" : "add") : (sz == 1 ? "subb" : "sub"), rn);
        g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", a, rn);
        g_clobber(g, t);
        g_clobber(g, a);
        clr_flags(g);
        g_free(g, op_reg(t, sz == 1 ? 1 : 2));
        g_free(g, op_reg(a, 2));
        cache_drop_vars(g);
        return;
    }
    if (!v || !v->ty) cc_raise("incdec on non-variable");
    if (!strcmp(v->where, "reg") && v->ty->size == 1 && v->reg >= 8 && F.BYTE8) {
        Op t = g_expr(g, lv, 1, -1, 0);
        char rn[16];
        if (!kind_is(t, "reg")) cc_raise("incdec byte register");
        copy_txt(rn, sizeof rn, cc_rname(t.val, 1));
        g_emitf(g, "%s %s, #1", d > 0 ? "addb" : "subb", rn);
        g_emitf(g, "mov r%d, r%d", v->reg, t.val);
        g_clobber(g, t.val);
        set_flags(g, t.val);
        cache_put_rv8(g, t.val, v->name);
        g_free(g, t);
        return;
    }
    if (!strcmp(v->where, "reg")) {
        int step = ty_is_ptr(v->ty) ? base_or_1(v->ty) : 1;
        int sz = ty_is_ptr(v->ty) ? 2 : v->ty->size;
        char rn[16];
        if (sz == 1 && !byte_ok(v->reg)) {
            int t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, v->reg);
            copy_txt(rn, sizeof rn, cc_rname(t, 1));
            g_emitf(g, "%s %s, #%d", d > 0 ? "addb" : "subb", rn, step);
            g_emitf(g, "mov r%d, r%d", v->reg, t);
            g_clobber(g, t);
            g_clobber(g, v->reg);
            g_free(g, op_reg(t, 1));
            clr_flags(g);
            return;
        }
        copy_txt(rn, sizeof rn, cc_rname(v->reg, sz == 1 ? 1 : 2));
        emit_step(g, d, sz == 1 ? 1 : 2, rn, step);
        g_clobber(g, v->reg);
        set_flags(g, v->reg);
        if (v->ty->is_huge || (!ty_is_ptr(v->ty) && v->ty->size == 4)) {
            g_emitf(g, "%s r%d, #0", d > 0 ? "addc" : "subc", v->reg + 1);
            g_clobber(g, v->reg + 1);
            clr_flags(g);
        }
        return;
    }
    if (v->frame && v->ty->size == 4) {
        int step = ty_is_ptr(v->ty) ? base_or_1(v->ty) : 1;
        LVal x = g_lpair(g, lv, -1);
        g_emitf(g, "%s r%d, #%d", d > 0 ? "add" : "sub", x.lo, step);
        g_emitf(g, "%s r%d, #0", d > 0 ? "addc" : "subc", x.hi);
        g_emitf(g, "mov [0x%05X], r%d", v->addr & 0x1FFFF, x.lo);
        g_emitf(g, "mov [0x%05X], r%d", (v->addr + 2) & 0x1FFFF, x.hi);
        g_clobber(g, x.lo);
        g_clobber(g, x.hi);
        g_lfree(g, x);
        return;
    }
    if (v->frame) {
        int sz = v->ty->size;
        int step = ty_is_ptr(v->ty) ? base_or_1(v->ty) : 1;
        int cr = F.REUSE_CACHED_INCREMENT_VALUES ? g_find_cached(g, "var", 0, 0, v->name, sz, NULL) : -1;
        int r = cr >= 0 ? cr : g_to_some_reg(g, g_expr(g, lv, sz, -1, 0), sz, 0);
        char rn[16];
        copy_txt(rn, sizeof rn, cc_rname(r, sz == 1 ? 1 : 2));
        emit_step(g, d, sz, rn, step);
        emit_slot(g, 1, v->addr, sz, rn);
        g_clobber(g, r);
        g_setdesc(g, r, v->name, sz, "st", NULL);
        g_free(g, op_reg(r, sz));
        if (F.FSHOLD && ty_is_ptr(v->ty) && sz == 2 && !reg_has(g, r))
            g->fshold[r] = v->name;
        return;
    }
    {
        int cr = -1, prev = -1;
        if (!v->ty->is_vol) {
            for (;;) {
                int r = cache_iter(g, prev);
                Cache *c;
                if (r < 0) break;
                prev = r;
                c = cache_get(g, r);
                if (c && strcmp(c->kind, "var") == 0 && strcmp(c->name, v->name) == 0 &&
                    c->size == v->ty->size && !busy_has(g, r)) {
                    cr = r;
                    break;
                }
            }
        }
        if (cr >= 0) {
            char rn[16];
            copy_txt(rn, sizeof rn, cc_rname(cr, v->ty->size == 1 ? 1 : 2));
            g_emitf(g, "%s%s %s, #1", d > 0 ? "add" : "sub", v->ty->size == 1 ? "b" : "", rn);
            g_emitf(g, "%s [0x%04X], %s", v->ty->size == 1 ? "movb" : "mov", v->addr & 0xFFFF, rn);
            g_clobber(g, cr);
            g_setdesc(g, cr, v->name, v->ty->size, "st", NULL);
            return;
        }
        if (v->ty->size == 4) {
            if (!F.LINCM || (d < 0 && !F.LDECM)) cc_raise("long ++/-- on memory not supported (LINCM)");
            /* LDECM: a long decrement adds ONES, as LINCM's increment subtracts them */
            g_emitf(g, "%s [0x%04X], ONES", d > 0 ? "sub" : "add", v->addr & 0xFFFF);
            g_emitf(g, "%s [0x%04X], ONES", d > 0 ? "subc" : "addc", (v->addr + 2) & 0xFFFF);
            g_invalidate_var(g, v->name);
            clr_flags(g);
            return;
        }
        if (F.PTRINC && ty_is_ptr(v->ty) && base_or_1(v->ty) > 1) {
            int es = v->ty->base ? v->ty->base->size : 1;
            int r = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, #%d", r, es);
            g_emitf(g, "%s [0x%04X], r%d", d > 0 ? "add" : "sub", v->addr & 0xFFFF, r);
            g_clobber(g, r);
            g_free(g, op_reg(r, 2));
            g_invalidate_var(g, v->name);
            clr_flags(g);
            return;
        }
        /* A memory increment subtracts ONES; a decrement adds ONES. */
        if (v->has_page) g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
        g_emitf(g, "%s%s [0x%04X], ONES", d > 0 ? "sub" : "add", v->ty->size == 1 ? "b" : "", v->addr & 0xFFFF);
        g_invalidate_var(g, v->name);
    }
}

static int xrnp_deref(Gen *g, Node *e) {
    Type *t = NULL;
    volatile int raised = 0;
    Node *volatile p = e;
    while (nk((Node *)p, NK_Cast)) p = ((Node *)p)->expr;
    if (nk((Node *)p, NK_ArrayRef)) p = ((Node *)p)->name_n;
    else if (is_unop((Node *)p, "*")) {
        p = ((Node *)p)->expr;
        while (nk((Node *)p, NK_BinaryOp) && ((Node *)p)->op &&
               (((Node *)p)->op[0] == '+' || (((Node *)p)->op[0] == '-' && !((Node *)p)->op[1])))
            p = ((Node *)p)->left;
    } else return 0;
    CC_TRY(jf) { t = g_etype(g, (Node *)p); }
    CC_CATCH(jf) { raised = 1; t = NULL; }
    CC_END;
    if (raised || !t) return 0;
    return ty_is_ptr(t) && t->is_huge;
}

/* BWRNP: the stored value is read through a near pointer (p->m, which reaches here as p[k], or p[i]) */
static int bwrnp_src(Gen *g, Node *e) {
    Type *t = NULL;
    volatile int raised = 0;
    Node *volatile p;
    while (nk(e, NK_Cast)) e = e->expr;
    if (nk(e, NK_StructRef)) return e->op && strcmp(e->op, "->") == 0;
    if (!nk(e, NK_ArrayRef)) return 0;
    p = e->name_n;
    while (nk((Node *)p, NK_Cast)) p = ((Node *)p)->expr;
    CC_TRY(jb) { t = g_etype(g, (Node *)p); }
    CC_CATCH(jb) { raised = 1; t = NULL; }
    CC_END;
    if (raised || !t) return 0;
    return ty_is_ptr(t) && !t->is_huge && !t->is_far;
}

static int xrnp_word_aliased(Gen *g, Var *dst) {
    int i;
    if (!dst || !dst->has_addr) return 0;
    for (i = 0; i < g->live_rd.n; i++) {
        Var *w = map_get(g->globals, g->live_rd.keys[i]);
        if (w && w->has_addr && w->ty && w->ty->size >= 2 &&
            dst->addr >= w->addr && dst->addr < w->addr + w->ty->size)
            return 1;
    }
    return 0;
}

static int xrnp_src(Gen *g, Node *e, Var *dst) {
    int c = 0;
    while (nk(e, NK_Cast)) e = e->expr;
    if (cval(e, &c)) return 1;
    if (nk(e, NK_FuncCall)) return 1;
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        int dead;
        if (!v || strcmp(v->where, "mem") != 0) return 0;
        if (v->addr >= 0xFE00) return 1;
        dead = g->live_ready && map_int(&g->live_rd, v->name, -1) <= 2 * g->stmt_no + 1;
        if (!g->brk) {
            if (v->addr >= 0xF600 && v->addr < 0xFE00 && xrnp_word_aliased(g, dst))
                return 1;
            if (dead && v->addr >= 0x8000 && v->addr < 0xC000 && v->ty && v->ty->size == 1)
                return 1;
        }
        return 0;
    }
    if (F.XRNPSHR && is_binop(e, ">>") && cval(e->right, &c) && c > 0) {
        Node *l = e->left;
        while (nk(l, NK_Cast)) l = l->expr;
        if (nk(l, NK_ID)) {
            Var *v = g_lookup(g, l->name);
            return v && (strcmp(v->where, "mem") == 0 || strcmp(v->where, "reg") == 0);
        }
    }
    return nk(e, NK_ArrayRef) || is_unop(e, "*");
}

static void drop_word_copies(Gen *g, int addr) {
    volatile int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        Var *w;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (!c || strcmp(c->kind, "var") != 0 || c->name[0] == '@') continue;
        w = map_get(g->globals, c->name);
        if (!w) {
            int raised = 0;
            CC_TRY(jf) { w = g_lookup(g, c->name); }
            CC_CATCH(jf) { raised = 1; w = NULL; }
            CC_END;
            if (raised) continue;
        }
        if (w && strcmp(w->where, "mem") == 0 && w->has_addr && ((w->addr & ~1) == (addr & ~1)) && !w->has_page)
            cache_del(g, r);
    }
}

static void drop_global_word(Gen *g, int addr) {
    int prev = -1;
    for (;;) {
        int r = cache_iter(g, prev);
        Cache *c;
        Var *w;
        if (r < 0) break;
        prev = r;
        c = cache_get(g, r);
        if (!c || strcmp(c->kind, "var") != 0 || c->name[0] == '@') continue;
        w = map_get(g->globals, c->name);
        if (w && strcmp(w->where, "mem") == 0 && w->has_addr && ((w->addr & ~1) == (addr & ~1)))
            cache_del(g, r);
    }
}

Node *g_or_prop(Gen *g, Node *e, char **nocache) {
    Node *ops[64];
    Node *keep[64];
    Node *x, *r;
    int n = 0, i, known = 0, k = 0, nkeep = 0, c0 = 0;
    char *nc = NULL;
    if (nocache) *nocache = NULL;
    if (!F.ORPROP || !g_is_op(e, "|")) return e;
    x = e;
    while (g_is_op(x, "|")) {
        if (n >= 63) return e;
        ops[n++] = x->right;
        x = x->left;
    }
    ops[n++] = x;
    for (i = 0; i < n / 2; i++) {
        Node *t = ops[i];
        ops[i] = ops[n - 1 - i];
        ops[n - 1 - i] = t;
    }
    if (n < 3) return e;
    for (i = 0; i < n; i++) {
        Var *gv;
        if (!nk(ops[i], NK_ID)) return e;
        gv = map_get(g->globals, ops[i]->name);
        if (!gv || !gv->ty || gv->ty->size != 1) return e;
    }
    keep[nkeep++] = ops[0];
    for (i = 1; i < n; i++) {
        int c = 0;
        if (!known_const(g, ops[i]->name, &c)) keep[nkeep++] = ops[i];
        else { k |= c; known = 1; }
    }
    if (known_const(g, ops[0]->name, &c0)) nc = ops[0]->name;
    if (!known && !nc) return e;
    if (k) {
        char buf[8];
        snprintf(buf, sizeof buf, "0x%02X", k & 0xFF);
        keep[nkeep++] = n_const("int", buf);
    }
    r = keep[0];
    for (i = 1; i < nkeep; i++) r = n_binop("|", r, keep[i]);
    if (nocache) *nocache = nc;
    return r;
}

typedef struct DWord {
    int ok;
    int addr;
    char *name;
    Var *v;
} DWord;

static int direct_word(Gen *g, Node *e, DWord *d) {
    memset(d, 0, sizeof *d);
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        if (v && strcmp(v->where, "mem") == 0 && !v->frame && !v->has_page && v->ty &&
            strcmp(v->ty->kind, "array") != 0) {
            d->ok = 1;
            d->addr = v->addr;
            d->name = v->name;
            d->v = v;
            return 1;
        }
    }
    if (nk(e, NK_ArrayRef) && nk(e->name_n, NK_ID)) {
        int ix = 0;
        if (cval(e->subscript, &ix)) {
            Var *v = g_lookup(g, e->name_n->name);
            if (v && strcmp(v->where, "mem") == 0 && v->ty && strcmp(v->ty->kind, "array") == 0 &&
                !v->frame && !v->has_page && v->ty->base && v->ty->base->size == 2) {
                d->ok = 1;
                d->addr = v->addr + 2 * ix;
                d->name = v->name;
                d->v = v;
                return 1;
            }
        }
    }
    return 0;
}

static int near_sfr_dest(int addr) {
    return addr < 0xF000 || (addr >= 0xF200 && addr < 0xFE00);
}

static int sfr_src_addr(int addr) {
    return (addr >= 0xFE00 && addr <= 0xFFDF) || (addr >= 0xF000 && addr <= 0xF1DF);
}

static int sfr_nearfar(Gen *g, Node *a) {
    DWord d, s;
    Node *lv = a->lvalue, *rv = a->rvalue;
    if (!direct_word(g, lv, &d)) return 0;
    if (F.SFRMV && near_sfr_dest(d.addr) && d.v->ty && d.v->ty->size == 2) {
        if (direct_word(g, rv, &s) && sfr_src_addr(s.addr) && s.v->ty && s.v->ty->size == 2 && s.v->ty->is_vol) {
            if (s.addr < 0xF200) g_emit(g, "extr #1");
            g_emitf(g, "mov [0x%04X], 0x%04X", (unsigned)d.addr, (unsigned)s.addr);
            g_invalidate_var(g, d.name);
            clr_flags(g);
            return 1;
        }
    } else if (F.SFRMV && nk(lv, NK_ArrayRef) && near_sfr_dest(d.addr)) {
        if (direct_word(g, rv, &s) && sfr_src_addr(s.addr) && s.v->ty && s.v->ty->size == 2 && s.v->ty->is_vol) {
            if (s.addr < 0xF200) g_emit(g, "extr #1");
            g_emitf(g, "mov [0x%04X], 0x%04X", (unsigned)d.addr, (unsigned)s.addr);
            g_invalidate_var(g, d.name);
            clr_flags(g);
            return 1;
        }
    }
    if (F.ARRAY_ELEMENT_SFR_INDIRECT_STORES && nk(lv, NK_ArrayRef) && near_sfr_dest(d.addr) &&
        is_unop(rv, "*") && nk(rv->expr, NK_ID)) {
        Var *sv = g_lookup(g, rv->expr->name);
        if (sv && !strcmp(sv->where, "reg") && sv->reg >= 12 && sv->ty &&
            !strcmp(sv->ty->kind, "ptr") && sv->ty->base && sv->ty->base->size == 2) {
            g_emitf(g, "mov [0x%04X], [r%d]", (unsigned)d.addr, sv->reg);
            g_invalidate_var(g, d.name);
            clr_flags(g);
            return 1;
        }
    }
    if (F.SFRMVL && nk(lv, NK_ID) && d.addr >= 0xFE00 && d.addr <= 0xFFDF && d.v->ty &&
        d.v->ty->size == 2 && d.v->ty->is_vol) {
        if (direct_word(g, rv, &s) && s.v->ty && s.v->ty->size == 2 &&
            (((s.addr < 0xF000 || (s.addr >= 0xF200 && s.addr < 0xFE00)) && !s.v->ty->is_vol) ||
             (s.addr >= 0xFE00 && s.addr <= 0xFFDF && s.v->ty->is_vol) ||
             (F.SFRMVESFR && s.addr >= 0xF000 && s.addr <= 0xF1DF && s.v->ty->is_vol))) {
            g_emitf(g, "mov 0x%04X, [0x%04X]", (unsigned)d.addr, (unsigned)s.addr);
            clr_flags(g);
            return 1;
        }
    }
    if (F.NEARFAR && nk(lv, NK_ID) && d.v->ty && ty_is_ptr(d.v->ty) && d.v->ty->is_far && nk(rv, NK_Cast)) {
        Type *to = g_etype(g, rv);
        if (to && ty_is_ptr(to) && to->is_far && !ty_is_ptr(g_etype(g, rv->expr)) && g_is_address(g, rv->expr)) {
            const char *nm = nk(rv->expr, NK_ID) ? rv->expr->name : rv->expr->expr->name;
            Var *n = g_lookup(g, nm);
            if (n->addr < 0xC000) {
                int used[4], nu = 0, k;
                for (k = 0; k < 2; k++) {
                    int r = g_alloc(g, 2, 0, 1);
                    int q = g_alloc(g, 2, 0, 1);
                    used[nu++] = r;
                    used[nu++] = q;
                    g_emitf(g, "mov r%d, #0x%04X", q, (unsigned)n->addr);
                    g_emitf(g, "mov r%d, r%d", r, q);
                    if (k == 0) g_emitf(g, "and r%d, #0x3FFF", r);
                    else {
                        g_emitf(g, "shr r%d, #14", r);
                        g_emitf(g, "shl r%d, #1", r);
                        g_emitf(g, "mov r%d, [r%d+#0xFE00]", r, r);
                    }
                    if (d.v->frame)
                        g_emitf(g, "mov [0x%05X], r%d", (d.v->addr + 2 * k) & 0x1FFFF, r);
                    else
                        g_emitf(g, "mov [0x%04X], r%d", (unsigned)(d.v->addr + 2 * k), r);
                }
                for (k = 0; k < nu; k++) {
                    g_clobber(g, used[k]);
                    g_free(g, op_reg(used[k], 2));
                }
                g_invalidate_var(g, d.v->name);
                clr_flags(g);
                return 1;
            }
        }
    }
    return 0;
}

static void st_word(Gen *g, Node *lv, int R) {
    DWord d;
    if (!direct_word(g, lv, &d)) cc_raise("_pof/_pag result needs a register or direct word target");
    g_emitf(g, "mov [0x%04X], r%d", (unsigned)d.addr, R);
    g_invalidate_var(g, d.name);
}

static int pof_q(Gen *g) {
    static const int q[5] = {2, 3, 1, 4, 5};
    int i;
    for (i = 0; i < 5; i++) if (!busy_has(g, q[i])) return q[i];
    cc_raise("pof register");
    return 0;
}

static void pofpag(Gen *g, Node *a) {
    Node *arg, *lv;
    Var *lvv = NULL;
    const char *fn;
    int tgt, R, Q;
    if (!a->rvalue || !nk(a->rvalue->name_n, NK_ID) || !a->rvalue->args || !a->rvalue->args->exprs)
        cc_raise("_pof/_pag result needs a register or direct word target");
    fn = a->rvalue->name_n->name;
    arg = a->rvalue->args->exprs;
    while (nk(arg, NK_Cast)) arg = arg->expr;
    lv = a->lvalue;
    if (nk(lv, NK_ID)) lvv = g_lookup(g, lv->name);
    tgt = (lvv && !strcmp(lvv->where, "reg")) ? lvv->reg : -1;
    if (tgt < 0) R = g_alloc(g, 2, 0, 1);
    else R = tgt;
    if (F.POFRV && tgt >= 0) Q = pof_q(g);
    else Q = g_alloc(g, 2, 0, 1);
    busy_add(g, Q);
    int is_addr = g_is_address(g, arg);
    if (is_addr) {
        const char *nm = nk(arg, NK_ID) ? arg->name : arg->expr->name;
        Var *n = g_lookup(g, nm);
        g_emitf(g, "mov r%d, #0x%04X", Q, (unsigned)n->addr);
        if (F.CACHE_PAGE_ADDRESS_CONSTANTS) {
            g_clobber(g, Q);
            cache_put_const(g, Q, n->addr & 0xFFFF, 2, NULL, 0, g->stmt_no);
            { int sk = n->addr & 0xFFFF, si; for (si = 0; si < g->nsymk && g->symk[si] != sk; si++); if (si == g->nsymk && g->nsymk < 16) g->symk[g->nsymk++] = sk; }
        }
    } else {
        Op op = g_expr(g, arg, 2, -1, 0);
        g_to_reg(g, op, Q, 2, 0);
        g_free(g, op);
    }
    g_emitf(g, "mov r%d, r%d", R, Q);
    if (!strcmp(fn, "_pof")) g_emitf(g, "and r%d, #0x3FFF", R);
    else {
        g_emitf(g, "shr r%d, #14", R);
        g_emitf(g, "shl r%d, #1", R);
        g_emitf(g, "mov r%d, [r%d+#0xFE00]", R, R);
    }
    if (!(F.CACHE_PAGE_ADDRESS_CONSTANTS && is_addr)) g_clobber(g, Q);
    g_clobber(g, R);
    if (tgt < 0) {
        st_word(g, lv, R);
        g_free(g, op_reg(R, 2));
    }
    g_free(g, op_reg(Q, 2));
    clr_flags(g);
}

static Node *inl_sub(Node *n, char **pn, Node **av, int np);

static void inl_list(Node **head, char **pn, Node **av, int np) {
    Node **pp = head;
    Node *c = *head;
    while (c) {
        Node *nx = c->next;
        Node *nc = inl_sub(c, pn, av, np);
        if (!nc) nc = c;
        nc->next = nx;
        *pp = nc;
        pp = &nc->next;
        c = nx;
    }
}

static Node *inl_sub(Node *n, char **pn, Node **av, int np) {
    int i;
    if (!n) return NULL;
    if (nk(n, NK_ID) && n->name) {
        for (i = 0; i < np; i++)
            if (pn[i] && !strcmp(n->name, pn[i])) return node_clone(av[i]);
    }
    n->left = inl_sub(n->left, pn, av, np);
    n->right = inl_sub(n->right, pn, av, np);
    n->expr = inl_sub(n->expr, pn, av, np);
    n->cond = inl_sub(n->cond, pn, av, np);
    n->iftrue = inl_sub(n->iftrue, pn, av, np);
    n->iffalse = inl_sub(n->iffalse, pn, av, np);
    n->lvalue = inl_sub(n->lvalue, pn, av, np);
    n->rvalue = inl_sub(n->rvalue, pn, av, np);
    n->name_n = inl_sub(n->name_n, pn, av, np);
    n->subscript = inl_sub(n->subscript, pn, av, np);
    n->field = inl_sub(n->field, pn, av, np);
    n->to_type = inl_sub(n->to_type, pn, av, np);
    n->args = inl_sub(n->args, pn, av, np);
    n->init = inl_sub(n->init, pn, av, np);
    n->next_for = inl_sub(n->next_for, pn, av, np);
    n->stmt = inl_sub(n->stmt, pn, av, np);
    n->type = inl_sub(n->type, pn, av, np);
    n->bitsize = inl_sub(n->bitsize, pn, av, np);
    n->dim = inl_sub(n->dim, pn, av, np);
    n->body = inl_sub(n->body, pn, av, np);
    n->decl = inl_sub(n->decl, pn, av, np);
    inl_list(&n->block, pn, av, np);
    inl_list(&n->decls, pn, av, np);
    inl_list(&n->params, pn, av, np);
    inl_list(&n->exprs, pn, av, np);
    inl_list(&n->stmts, pn, av, np);
    return n;
}

static Node *inline_expr(Node *call) {
    Node *fd, *items, *p, *a;
    char *pn[64];
    Node *av[64];
    int np = 0, na = 0;
    if (!call || !nk(call->name_n, NK_ID)) cc_raise("inline function must be a single return");
    fd = map_get(&g_inlines, call->name_n->name);
    if (!fd || !fd->body) cc_raise("inline function must be a single return");
    items = fd->body->block;
    if (!items || items->next || !nk(items, NK_Return) || !items->expr)
        cc_raise("inline function must be a single return");
    if (fd->decl && fd->decl->type && fd->decl->type->args) {
        for (p = fd->decl->type->args->params; p && np < 64; p = p->next)
            if (p->name && !nk(p, NK_Typename)) pn[np++] = p->name;
    }
    if (call->args)
        for (a = call->args->exprs; a && na < 64; a = a->next) av[na++] = a;
    if (na < np) np = na;
    return inl_sub(node_clone(items->expr), pn, av, np);
}

static int bitchain(Gen *g, Node *e, int top, int flat);

static int chain_ok(Gen *g, Node *x) {
    BitLeaf b;
    if (is_bitop_node(x))
        return chain_ok(g, x->left) && chain_ok(g, x->right) &&
               !(is_bitop_node(x->left) && is_bitop_node(x->right));
    b = g_bit_leaf(g, x);
    return bit_str(b);
}

static int bitchain(Gen *g, Node *e, int top, int flat) {
    int fl;
    BitLeaf a, b;
    if (!F.BITCHAIN || !is_bitop_node(e)) return -1;
    if (top && !flat && !is_bitop_node(e->left) && !is_bitop_node(e->right)) return -1;
    if (top && !chain_ok(g, e)) return -1;
    fl = psw_op(e->op);
    if (is_bitop_node(e->left)) {
        int k = bitchain(g, e->left, 0, 0);
        b = g_bit_leaf(g, e->right);
        if (b.positive) g_emitf(g, "bcmp PSW.%d, %s", k, b.addr);
        else {
            g_emitf(g, "bmovn PSW.6, %s", b.addr);
            g_emitf(g, "bcmp PSW.%d, PSW.6", k);
        }
        return fl;
    }
    if (is_bitop_node(e->right)) {
        int k = bitchain(g, e->right, 0, 0);
        a = g_bit_leaf(g, e->left);
        if (!a.positive) cc_raise("BITCHAIN: negated left operand before an inner operation");
        g_emitf(g, "bcmp %s, PSW.%d", a.addr, k);
        return fl;
    }
    a = g_bit_leaf(g, e->left);
    b = g_bit_leaf(g, e->right);
    {
        char o1[40];
        if (!a.positive) {
            g_emitf(g, "bmovn PSW.6, %s", a.addr);
            snprintf(o1, sizeof o1, "PSW.6");
        } else copy_txt(o1, sizeof o1, a.addr);
        if (!b.positive) {
            if (!a.positive) cc_raise("BITCHAIN: both operands negated");
            g_emitf(g, "bmovn PSW.6, %s", b.addr);
            g_emitf(g, "bcmp %s, PSW.6", o1);
        } else g_emitf(g, "bcmp %s, %s", o1, b.addr);
    }
    return fl;
}

static int bitop_flags(Gen *g, Node *e) {
    BitLeaf a, b;
    if (!nk(e, NK_BinaryOp) || !e->op ||
        (strcmp(e->op, "^") && strcmp(e->op, "&") && strcmp(e->op, "|") &&
         strcmp(e->op, "!=") && strcmp(e->op, "==")))
        return 0;
    {
        int cl = 0, cr = 0;
        if (cval(e->left, &cl) || cval(e->right, &cr)) return 0;
    }
    if (F.BITOPCMP && (!strcmp(e->op, "!=") || !strcmp(e->op, "==")) && is_bitop_node(e->left) &&
        nk(e->right, NK_ID)) {
        BitLeaf rb = g_bit_leaf(g, e->right);
        if (bit_str(rb) && rb.positive && bitop_flags(g, e->left)) {
            g_emitf(g, "bcmp PSW.%d, %s", psw_op(e->left->op), rb.addr);
            return 1;
        }
    }
    a = g_bit_leaf(g, e->left);
    b = g_bit_leaf(g, e->right);
    if (F.BITOPR && bit_str(a) && a.positive && psw_op(e->op) >= 0) {
        Node *r = e->right;
        if (bit_str(b) && !b.positive && g_is_not(r) && nk(r->expr, NK_ID)) {
            g_emitf(g, "bmovn PSW.6, %s", b.addr);
            g_emitf(g, "bcmp %s, PSW.6", a.addr);
            return 1;
        }
        if (nk(r, NK_FuncCall) && nk(r->name_n, NK_ID) && map_has(&g_inlines, r->name_n->name)) {
            Node *ie = inline_expr(r);
            int z = 0;
            if (nk(ie, NK_BinaryOp) && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
                cval(ie->right, &z) && z == 0) {
                g_cond_leaf(g, ie);
                g_emitf(g, "%s PSW.6, PSW.3", !strcmp(ie->op, "!=") ? "bmovn" : "bmov");
                g_emitf(g, "bcmp %s, PSW.6", a.addr);
                return 1;
            }
        }
    }
    if (!(bit_str(a) && bit_str(b) && b.positive)) return 0;
    if (!nk(e->right, NK_ID)) return 0;
    if (!a.positive) {
        g_emitf(g, "bmovn PSW.6, %s", a.addr);
        g_emitf(g, "bcmp PSW.6, %s", b.addr);
    } else g_emitf(g, "bcmp %s, %s", a.addr, b.addr);
    return 1;
}

static Node *inc_id(Node *e, const char *op) {
    if (is_unop(e, op) && nk(e->expr, NK_ID)) return e->expr;
    return NULL;
}

static int value_reg(Gen *g, Op op, int sz, int limit_byte) {
    if (kind_is(op, "reg") && reg_has(g, op.val) && (!limit_byte || sz == 2 || byte_ok(op.val)))
        return op.val;
    return g_to_some_reg(g, op, sz, 0);
}

static void free_if_tmp(Gen *g, int r, int sz) {
    if (!reg_has(g, r)) g_free(g, op_reg(r, sz));
}

static int try_preinc(Gen *g, Node *a) {
    Node *id;
    Var *pv;
    int sz, r, t;
    Op op;
    char rn[16];
    if (!F.PREINCST || !a->op || strcmp(a->op, "=") != 0 || !is_unop(a->lvalue, "*")) return 0;
    id = inc_id(a->lvalue->expr, "++");
    if (!id) return 0;
    pv = g_lookup(g, id->name);
    if (!pv->ty || strcmp(pv->where, "reg") != 0 || !ty_is_ptr(pv->ty) ||
        (pv->reg != 6 && pv->reg != 7 && pv->reg != 8 && pv->reg != 9))
        return 0;
    sz = base_or_1(pv->ty);
    op = g_expr(g, a->rvalue, sz, -1, sz == 1);
    r = value_reg(g, op, sz, 1);
    busy_add(g, r);
    g_emitf(g, "add r%d, #%d", pv->reg, sz);
    g_clobber(g, pv->reg);
    t = g_alloc(g, 2, 0, 1);
    g_emitf(g, "mov r%d, r%d", t, pv->reg);
    copy_txt(rn, sizeof rn, cc_rname(r, sz));
    g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", t, rn);
    g_clobber(g, t);
    g_free(g, op_reg(t, 2));
    free_if_tmp(g, r, sz);
    clr_flags(g);
    return 1;
}

static int both_post_param(Gen *g, Node *lv, Node *rv) {
    Node *d, *s;
    Var *pv, *sv;
    int sz;
    if (!is_unop(lv, "*") || !is_unop(rv, "*")) return 0;
    d = inc_id(lv->expr, "p++");
    s = inc_id(rv->expr, "p++");
    if (!d || !s) return 0;
    pv = g_lookup(g, d->name);
    sv = g_lookup(g, s->name);
    if (!pv->ty || !sv->ty || strcmp(pv->where, "reg") != 0 || strcmp(sv->where, "reg") != 0) return 0;
    if (!ty_is_ptr(pv->ty) || !ty_is_ptr(sv->ty) || pv->ty->is_far || sv->ty->is_far) return 0;
    /* HUGEPCPY: a huge pointer needs its EXTS; not the near memory-to-memory move */
    if (F.HUGEPCPY && (pv->ty->is_huge || sv->ty->is_huge)) return 0;
    if (!reg_in(PARAM_REGS, PARAM_N, pv->reg) || !reg_in(PARAM_REGS, PARAM_N, sv->reg)) return 0;
    sz = base_or_1(pv->ty);
    if (base_or_1(sv->ty) != sz) return 0;
    g_emitf(g, "%s [r%d], [r%d+]", sz == 1 ? "movb" : "mov", pv->reg, sv->reg);
    g_emitf(g, "add r%d, #%d", pv->reg, sz);
    g_clobber(g, pv->reg);
    g_clobber(g, sv->reg);
    drop_vars(g, 1);
    clr_flags(g);
    return 1;
}

static int try_scrloc(Gen *g, Node *a) {
    Node *id, *sid;
    Var *pv, *sv;
    int sz, r;
    if (!F.SCRLOC || !a->op || strcmp(a->op, "=") != 0 || !is_unop(a->lvalue, "*")) return 0;
    id = inc_id(a->lvalue->expr, "p++");
    if (!id) return 0;
    pv = g_lookup(g, id->name);
    if (!pv->ty || strcmp(pv->where, "reg") != 0 || !ty_is_ptr(pv->ty) || !reg_in(SCRATCH, SCRATCH_N, pv->reg))
        return 0;
    sz = base_or_1(pv->ty);
    if (F.SCRMM && is_unop(a->rvalue, "*") && (sid = inc_id(a->rvalue->expr, "p++")) != NULL) {
        sv = g_lookup(g, sid->name);
        if (sv->ty && strcmp(sv->where, "reg") == 0 && ty_is_ptr(sv->ty) &&
            reg_in(SCRATCH, SCRATCH_N, sv->reg) && base_or_1(sv->ty) == sz) {
            g_emitf(g, "%s [r%d], [r%d+]", sz == 1 ? "movb" : "mov", pv->reg, sv->reg);
            g_emitf(g, "add r%d, #%d", pv->reg, sz);
            g_clobber(g, pv->reg);
            g_clobber(g, sv->reg);
            drop_vars(g, 1);
            clr_flags(g);
            return 1;
        }
    }
    {
        Op op = g_expr(g, a->rvalue, sz, -1, sz == 1);
        char rn[16];
        r = (kind_is(op, "reg") && reg_has(g, op.val)) ? op.val : g_to_some_reg(g, op, sz, 0);
        copy_txt(rn, sizeof rn, cc_rname(r, sz));
        g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", pv->reg, rn);
        g_emitf(g, "add r%d, #%d", pv->reg, sz);
        g_clobber(g, pv->reg);
        free_if_tmp(g, r, sz);
        drop_vars(g, 1);
        clr_flags(g);
    }
    return 1;
}

static int try_postinc(Gen *g, Node *a) {
    Node *id;
    Var *pv;
    int sz, r, t;
    Op op;
    char rn[16];
    if (!F.POSTINCST || !a->op || strcmp(a->op, "=") != 0 || !is_unop(a->lvalue, "*")) return 0;
    id = inc_id(a->lvalue->expr, "p++");
    if (!id) return 0;
    pv = g_lookup(g, id->name);
    if (pv->ty && strcmp(pv->where, "reg") == 0 && ty_is_ptr(pv->ty) && !pv->ty->is_far &&
        ((F.HUGEPINCW && pv->ty->is_huge) ||
         (F.POSTINCPR && !pv->ty->is_huge && reg_in(PARAM_REGS, PARAM_N, pv->reg)))) {
        /* HUGEPINCW: `*p++ = v` through a huge register pointer stores through EXTS and steps the pair;
         * POSTINCPR: through a near pointer still in its parameter register it stores, then steps the register */
        Node *sid = NULL;
        Var *sv = NULL;
        sz = base_or_1(pv->ty);
        if (F.HUGEPCPY && is_unop(a->rvalue, "*") && (sid = inc_id(a->rvalue->expr, "p++")) != NULL &&
            (sv = g_lookup(g, sid->name)) != NULL && sv->ty && sv->frame && ty_is_ptr(sv->ty) &&
            sv->ty->is_huge && pv->ty->is_huge && base_or_1(sv->ty) == sz) {
            LVal sp = g_lpair(g, sid, -1);
            r = g_alloc(g, sz, (1u << sp.lo) | (1u << sp.hi), 1);
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "exts r%d, #1", sp.hi);
            g_emitf(g, "%s %s, [r%d]", sz == 1 ? "movb" : "mov", rn, sp.lo);
            g_emitf(g, "exts r%d, #1", pv->reg + 1);
            g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", pv->reg, rn);
            g_emitf(g, "add r%d, #%d", sp.lo, sz);
            g_emitf(g, "addc r%d, #0", sp.hi);
            g_emitf(g, "mov [0x%05X], r%d", sv->addr & 0x1FFFF, sp.lo);
            g_emitf(g, "mov [0x%05X], r%d", (sv->addr + 2) & 0x1FFFF, sp.hi);
            g_emitf(g, "add r%d, #%d", pv->reg, sz);
            g_emitf(g, "addc r%d, #0", pv->reg + 1);
            g_clobber(g, r);
            g_clobber(g, sp.lo);
            g_clobber(g, sp.hi);
            g_clobber(g, pv->reg);
            g_clobber(g, pv->reg + 1);
            g_free(g, op_reg(r, sz));
            g_lfree(g, sp);
            clr_flags(g);
            return 1;
        }
        if (F.HUGEPCPY && is_unop(a->rvalue, "*") && (sid = inc_id(a->rvalue->expr, "p++")) != NULL &&
            (sv = g_lookup(g, sid->name)) != NULL && sv->ty && strcmp(sv->where, "reg") == 0 && ty_is_ptr(sv->ty) &&
            sv->ty->is_huge && !pv->ty->is_huge && base_or_1(sv->ty) == sz) {
            /* HUGEPCPY: `*d++ = *s++` from a huge register pointer: read through EXTS, store, then step the
             * source pair and the destination (ldr_fl_read_bytes 0B14C) */
            r = g_alloc(g, sz, 0, 1);
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "exts r%d, #1", sv->reg + 1);
            g_emitf(g, "%s %s, [r%d]", sz == 1 ? "movb" : "mov", rn, sv->reg);
            g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", pv->reg, rn);
            g_emitf(g, "add r%d, #%d", sv->reg, sz);
            g_emitf(g, "addc r%d, #0", sv->reg + 1);
            g_emitf(g, "add r%d, #%d", pv->reg, sz);
            g_clobber(g, r);
            g_clobber(g, sv->reg);
            g_clobber(g, sv->reg + 1);
            g_clobber(g, pv->reg);
            g_free(g, op_reg(r, sz));
            clr_flags(g);
            return 1;
        }
        op = g_expr(g, a->rvalue, sz, -1, sz == 1);
        r = value_reg(g, op, sz, 1);
        copy_txt(rn, sizeof rn, cc_rname(r, sz));
        if (pv->ty->is_huge) g_emitf(g, "exts r%d, #1", pv->reg + 1);
        g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", pv->reg, rn);
        g_emitf(g, "add r%d, #%d", pv->reg, sz);
        if (pv->ty->is_huge) {
            g_emitf(g, "addc r%d, #0", pv->reg + 1);
            g_clobber(g, pv->reg + 1);
        }
        g_clobber(g, pv->reg);
        free_if_tmp(g, r, sz);
        clr_flags(g);
        return 1;
    }
    if (F.HUGEGPINC && pv->ty && ty_is_ptr(pv->ty) && pv->ty->is_huge && !pv->ty->is_far &&
        strcmp(pv->where, "mem") == 0 && !pv->frame && !pv->has_page && base_or_1(pv->ty) == 1) {
        /* HUGEGPINC (wrong-code fix): '*p++ = v' through a huge byte pointer held in memory loads the whole pointer,
         * steps both words in memory (sub/subc ONES) and stores through EXTS; before, only the low word was read and
         * stepped and the store went to the near address */
        static const int pairs[3][2] = {{4, 5}, {10, 11}, {2, 3}};
        int k, lo = -1, hi = -1;
        op = g_expr(g, a->rvalue, 1, -1, 1);
        r = value_reg(g, op, 1, 1);
        busy_add(g, r);
        for (k = 0; k < 3; k++)
            if (!busy_has(g, pairs[k][0]) && !busy_has(g, pairs[k][1])) { lo = pairs[k][0]; hi = pairs[k][1]; break; }
        if (lo < 0) cc_raise("out of register pairs");
        g_emitf(g, "mov r%d, [0x%04X]", lo, pv->addr & 0xFFFF);
        g_emitf(g, "mov r%d, [0x%04X]", hi, (pv->addr + 2) & 0xFFFF);
        g_emitf(g, "sub [0x%04X], ONES", pv->addr & 0xFFFF);
        g_emitf(g, "subc [0x%04X], ONES", (pv->addr + 2) & 0xFFFF);
        g_emitf(g, "exts r%d, #1", hi);
        copy_txt(rn, sizeof rn, cc_rname(r, 1));
        g_emitf(g, "movb [r%d], %s", lo, rn);
        g_clobber(g, lo);
        g_clobber(g, hi);
        g_invalidate_var(g, pv->name);
        free_if_tmp(g, r, 1);
        clr_flags(g);
        return 1;
    }
    if (!pv->ty || strcmp(pv->where, "reg") != 0 || !ty_is_ptr(pv->ty) ||
        (pv->reg != 6 && pv->reg != 7 && pv->reg != 8 && pv->reg != 9))
        return 0;
    sz = base_or_1(pv->ty);
    op = g_expr(g, a->rvalue, sz, -1, sz == 1);
    r = value_reg(g, op, sz, 1);
    busy_add(g, r);
    t = g_alloc(g, 2, 0, 1);
    g_emitf(g, "mov r%d, r%d", t, pv->reg);
    g_emitf(g, "add r%d, #%d", pv->reg, sz);
    g_clobber(g, pv->reg);
    copy_txt(rn, sizeof rn, cc_rname(r, sz));
    g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", t, rn);
    g_clobber(g, t);
    g_free(g, op_reg(t, 2));
    free_if_tmp(g, r, sz);
    clr_flags(g);
    return 1;
}

static int try_bittgl(Gen *g, Node *a) {
    Var *v;
    int c = 0;
    if (!F.BITOPEQ || !a->op || strcmp(a->op, "^=") != 0 || !nk(a->lvalue, NK_ID)) return 0;
    v = g_lookup(g, a->lvalue->name);
    if (!v->ty || !ty_is_bit(v->ty) || !cval(a->rvalue, &c) || c != 1) return 0;
    drop_global_word(g, v->addr);
    g_emitf(g, "bxor 0x%04X.%d, ONES.0", v->addr & 0xFFFF, v->bit);
    return 1;
}

static int try_bitchain_asg(Gen *g, Node *a) {
    Node *r;
    Var *v;
    int neg = 0, k;
    const char *mn;
    if (!F.BITCHAIN || !a->op || !bit_mn(a->op) || !nk(a->lvalue, NK_ID)) return 0;
    v = g_lookup(g, a->lvalue->name);
    if (!v->ty || !ty_is_bit(v->ty)) return 0;
    r = a->rvalue;
    if (g_is_not(r)) { r = r->expr; neg = 1; }
    k = bitchain(g, r, 1, 1);
    if (k < 0) return 0;
    drop_global_word(g, v->addr);
    mn = bit_mn(a->op);
    if (neg) {
        g_emitf(g, "bmovn PSW.6, PSW.%d", k);
        g_emitf(g, "%s 0x%04X.%d, PSW.6", mn, v->addr & 0xFFFF, v->bit);
    } else
        g_emitf(g, "%s 0x%04X.%d, PSW.%d", mn, v->addr & 0xFFFF, v->bit, k);
    return 1;
}

static int try_bitopeq(Gen *g, Node *a) {
    int neg = 0;
    Node *rid;
    Var *v, *w;
    const char *mn;
    if (!F.BITOPEQ || !a->op || !bit_mn(a->op) || !nk(a->lvalue, NK_ID)) return 0;
    neg = F.BITOPN && g_is_not(a->rvalue) && nk(a->rvalue->expr, NK_ID);
    rid = neg ? a->rvalue->expr : a->rvalue;
    if (!nk(rid, NK_ID)) return 0;
    v = g_lookup(g, a->lvalue->name);
    w = g_lookup(g, rid->name);
    if (!v->ty || !ty_is_bit(v->ty) || !w->ty || !ty_is_bit(w->ty)) return 0;
    if (neg) g_emitf(g, "bmovn PSW.6, 0x%04X.%d", w->addr & 0xFFFF, w->bit);
    drop_global_word(g, v->addr);
    mn = bit_mn(a->op);
    if (neg) g_emitf(g, "%s 0x%04X.%d, PSW.6", mn, v->addr & 0xFFFF, v->bit);
    else g_emitf(g, "%s 0x%04X.%d, 0x%04X.%d", mn, v->addr & 0xFFFF, v->bit, w->addr & 0xFFFF, w->bit);
    return 1;
}

static Var *ptr_base0(Gen *g, Node *ae) {
    int c = 0;
    if (is_binop(ae, "+") && cval(ae->right, &c) && c == 0) ae = ae->left;
    while (nk(ae, NK_Cast)) ae = ae->expr;
    if (nk(ae, NK_ID)) {
        Var *v = g_lookup(g, ae->name);
        if (v && strcmp(v->where, "reg") == 0 && v->ty && ty_is_ptr(v->ty) && !v->ty->is_far)
            return v;
    }
    return NULL;
}

static int ind_ptr_ok(Gen *g, Node *pe) {
    Type *pt = NULL;
    int raised = 0;
    if (nk(pe, NK_BinaryOp) || is_unop(pe, "&")) return 0;
    if (nk(pe, NK_ID)) {
        Var *v = g_lookup(g, pe->name);
        if (v->ty && strcmp(v->ty->kind, "array") == 0) return 0;
    }
    CC_TRY(jf) { pt = g_etype(g, pe); }
    CC_CATCH(jf) { raised = 1; pt = NULL; }
    CC_END;
    if (raised || !pt || !ty_is_ptr(pt) || pt->is_far || pt->is_huge || !pt->base || pt->base->is_vol)
        return 0;
    return 1;
}

static Var *int_reg_cast(Gen *g, Node *x) {
    Var *v;
    if (!nk(x, NK_Cast) || !nk(x->expr, NK_ID)) return NULL;
    v = g_lookup(g, x->expr->name);
    if (v && strcmp(v->where, "reg") == 0 && v->ty && !ty_is_ptr(v->ty) && v->ty->size == 2)
        return v;
    return NULL;
}

static int ind_copy(Gen *g, Node *lv, Node *rv) {
    int sz;
    Var *dv, *sv;
    if (!is_unop(rv, "*")) return 0;
    if (!ind_ptr_ok(g, lv->expr) || !ind_ptr_ok(g, rv->expr)) return 0;
    sz = g_etype(g, lv)->size;
    if ((sz != 1 && sz != 2) || g_etype(g, rv)->size != sz) return 0;
    dv = int_reg_cast(g, lv->expr);
    sv = int_reg_cast(g, rv->expr);
    if (F.INTPTR && dv && sv) {
        int ts = g_alloc(g, 2, 0, 1);
        int td;
        busy_add(g, ts);
        g_emitf(g, "mov r%d, r%d", ts, sv->reg);
        td = g_alloc(g, 2, 0, 1);
        busy_add(g, td);
        g_emitf(g, "mov r%d, r%d", td, dv->reg);
        g_emitf(g, "%s [r%d], [r%d]", sz == 1 ? "movb" : "mov", td, ts);
        g_clobber(g, ts);
        g_clobber(g, td);
        g_free(g, op_reg(ts, 2));
        g_free(g, op_reg(td, 2));
        drop_vars(g, 1);
        return 1;
    }
    {
        Op sa = g_addr_operand(g, rv->expr);
        Op da;
        if (!kind_is(sa, "ind") || sa.disp) cc_raise("ind copy source shape");
        busy_add(g, sa.val);
        da = g_addr_operand(g, lv->expr);
        if (!kind_is(da, "ind") || da.disp) cc_raise("ind copy destination shape");
        g_emitf(g, "%s [r%d], [r%d]", sz == 1 ? "movb" : "mov", da.val, sa.val);
        g_free(g, sa);
        g_free(g, da);
        drop_vars(g, 1);
    }
    return 1;
}

static int deref_offset_mem(Gen *g, Node *addr, Node *rhs) {
    Node *ae, *b;
    int c = 0;
    Var *rv, *bv;
    Type *pty;
    int r;
    ae = addr;
    while (nk(ae, NK_Cast)) ae = ae->expr;
    if (!is_binop(ae, "+") || !cval(ae->right, &c) || c == 0) return 0;
    b = ae->left;
    while (nk(b, NK_Cast)) b = b->expr;
    if (!nk(b, NK_ID)) return 0;
    bv = g_lookup(g, b->name);
    if (!bv || strcmp(bv->where, "reg") != 0) return 0;
    if (!nk(rhs, NK_ID)) return 0;
    rv = g_lookup(g, rhs->name);
    pty = g_etype(g, addr);
    if (!rv || strcmp(rv->where, "mem") != 0 || (rv->ty && rv->ty->is_vol) || !pty || !ty_is_ptr(pty) ||
        !pty->base || !rv->ty || pty->base->size != rv->ty->size || (rv->ty->size != 1 && rv->ty->size != 2))
        return 0;
    r = g_to_some_reg(g, g_expr(g, addr, 2, -1, 0), 2, 0);
    g_emitf(g, "%s [r%d], [0x%04X]", rv->ty->size == 1 ? "movb" : "mov", r, rv->addr & 0xFFFF);
    g_clobber(g, r);
    g_free(g, op_reg(r, 2));
    drop_vars(g, 1);
    return 1;
}

/* STPROT: the expression reads only register variables, parameters and constants (no memory, no calls) */
static int regonly_expr(Gen *g, Node *e) {
    int c = 0;
    Var *v;
    if (!e) return 0;
    if (cval(e, &c)) return 1;
    if (nk(e, NK_Cast)) return regonly_expr(g, e->expr);
    if (nk(e, NK_ID)) {
        v = g_lookup(g, e->name);
        return v && (strcmp(v->where, "reg") == 0 || set_has(&g->params, e->name));
    }
    if (nk(e, NK_BinaryOp) && e->op && strcmp(e->op, "&&") && strcmp(e->op, "||"))
        return regonly_expr(g, e->left) && regonly_expr(g, e->right);
    if (nk(e, NK_UnaryOp) && e->op && (!strcmp(e->op, "~") || !strcmp(e->op, "-")))
        return regonly_expr(g, e->expr);
    return 0;
}

static int b8var(Gen *g, Node *e) {
    Var *v;
    if (!nk(e, NK_ID)) return 0;
    v = g_lookup(g, e->name);
    return v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 1 && v->reg >= 8;
}

static int only_amp(Gen *g, const char *name) {
    NVec v;
    int i, ok = 1;
    if (!g->fd_body || !name) return 1;
    nvec_init(&v);
    finder_collect(g->fd_body, NK_Assignment, &v);
    for (i = 0; i < v.n; i++) {
        Node *as = v.p[i];
        if (!as || !nk(as->lvalue, NK_ID) || !as->lvalue->name || strcmp(as->lvalue->name, name) != 0)
            continue;
        if (!is_unop(as->rvalue, "&")) { ok = 0; break; }
    }
    free(v.p);
    return ok;
}

static int elem_size(Gen *g, Node *addr) {
    Type *pty = g_etype(g, addr);
    if (pty && (ty_is_ptr(pty) || strcmp(pty->kind, "array") == 0) && pty->base) return pty->base->size;
    return 2;
}

static int fixst_keep(Gen *g, Node *addr) {
    Var *gv;
    if (!F.FIXST || !is_binop(addr, "+") || !nk(addr->left, NK_ID))
        return 0;
    if (!nk(addr->right, NK_Constant)) {
        Var *iv;
        if (!F.VARIABLE_FRAME_STORE_INDICES) return 0;
        if (!nk(addr->right, NK_ArrayRef)) {
            if (!nk(addr->right, NK_ID)) return 0;
            iv = map_get(&g->vars, addr->right->name);
            if (!iv || (!iv->frame && strcmp(iv->where, "reg") != 0)) return 0;
        }
    }
    if (map_has(&g->vars, addr->left->name)) {
        Var *lv = map_get(&g->vars, addr->left->name);
        return lv && lv->frame && lv->ty && strcmp(lv->ty->kind, "array") == 0;
    }
    if (!map_has(g->globals, addr->left->name)) return 0;
    gv = map_get(g->globals, addr->left->name);
    return gv && gv->ty && strcmp(gv->ty->kind, "array") == 0;
}

static void store_indirect_body(Gen *g, Node *addr, Node *rhs_e) {
    int size = elem_size(g, addr);
    int c = 0;
    Var *pbase;
    Op rhs;
    if (size == 4) {
        g_lstore_indirect(g, addr, rhs_e);
        return;
    }
    if (F.MEMMMS && (size == 1 || size == 2) && nk(rhs_e, NK_ID)) {
        /* MEMMMS (store): *p = m, p a pointer parameter (in its register or homed in the frame) and m a plain word or
           byte in memory, is a memory-to-memory move (f_34C8C 0x34F9C: mov r4, [r0+#8]; mov [r4], [0xFDAE]) */
        Node *pe = addr;
        Var *pv, *mv = g_lookup(g, rhs_e->name);
        while (nk(pe, NK_Cast)) pe = pe->expr;
        pv = nk(pe, NK_ID) ? g_lookup(g, pe->name) : NULL;
        if (pv && mv && pv->frame && set_has(&g->params, pv->name) && !strcmp(mv->where, "mem") && !mv->has_page &&
            !mv->frame && mv->ty && !ty_is_bit(mv->ty) && mv->ty->size == size) {
            int pr = g_to_some_reg(g, g_expr(g, pe, 2, -1, 0), 2, 0);
            g_emitf(g, "%s [r%d], [0x%04X]", size == 1 ? "movb" : "mov", pr, (unsigned)mv->addr & 0xFFFF);
            g_free(g, op_reg(pr, 2));
            drop_vars(g, 1);
            return;
        }
    }
    if (F.MEM0A && (size == 1 || size == 2) && is_binop(addr, "+") && nk(addr->left, NK_ID) &&
        cval(addr->right, &c) && nk(rhs_e, NK_ArrayRef) && cval(rhs_e->subscript, &c) && c == 0 &&
        nk(rhs_e->name_n, NK_Cast) && nk(rhs_e->name_n->expr, NK_ID) && g_etype(g, rhs_e)->size == size &&
        !strcmp(g_lookup(g, rhs_e->name_n->expr->name)->where, "reg")) {
        Op da = g_addr_operand(g, addr);
        if (kind_is(da, "mem") && page_reg_of(da) < 0) {
            g_emitf(g, "%s [0x%04X], [r%d]", size == 1 ? "movb" : "mov", (unsigned)da.val,
                    g_lookup(g, rhs_e->name_n->expr->name)->reg);
            return;
        }
        g_free(g, da);
    }
    if (F.GPEXPR && (size == 1 || size == 2) && is_unop(rhs_e, "*") && !nk(rhs_e->expr, NK_ID) &&
        g_etype(g, rhs_e)->size == size && is_binop(addr, "+") && nk(addr->left, NK_ID) && cval(addr->right, &c)) {
        Type *pt = g_etype(g, rhs_e->expr);
        Var *gv = g_lookup(g, addr->left->name);
        if (pt && ty_is_ptr(pt) && pt->size == 2 && gv && !strcmp(gv->where, "mem") && !gv->has_page &&
            !gv->frame && gv->ty && !strcmp(gv->ty->kind, "array")) {
            Op da = g_addr_operand(g, addr);
            if (kind_is(da, "mem") && page_reg_of(da) < 0) {
                int pr = g_to_some_reg(g, g_expr(g, rhs_e->expr, 2, -1, 0), 2, 0);
                g_emitf(g, "%s [0x%04X], [r%d]", size == 1 ? "movb" : "mov", (unsigned)da.val, pr);
                g_free(g, op_reg(pr, 2));
                return;
            }
            g_free(g, da);
        }
    }
    if (F.IND2IND && (size == 1 || size == 2) && nk(rhs_e, NK_ArrayRef) && !cval(rhs_e->subscript, &c) &&
        ty_is_ptr(g_etype(g, rhs_e->name_n)) && g_etype(g, rhs_e->name_n)->size == 2 && g_etype(g, rhs_e)->size == size && is_binop(addr, "+") &&
        !cval(addr->right, &c) && ty_is_ptr(g_etype(g, addr->left)) && !nk(rhs_e->name_n, NK_ID)) {
        Op sa = g_addr_operand(g, n_binop("+", rhs_e->name_n, rhs_e->subscript));
        Op da;
        if (!kind_is(sa, "ind") || sa.disp) cc_raise("computed copy source shape");
        busy_add(g, sa.val);
        da = g_addr_operand(g, addr);
        if (!kind_is(da, "ind") || da.disp) cc_raise("computed copy destination shape");
        g_emitf(g, "%s [r%d], [r%d]", size == 1 ? "movb" : "mov", da.val, sa.val);
        g_free(g, da);
        g_free(g, sa);
        return;
    }
    if (F.GPINC && is_unop(addr, "p++") && nk(addr->expr, NK_ID) &&
        !strcmp(g_lookup(g, addr->expr->name)->where, "mem") && (size == 1 || size == 2)) {
        Var *gv = g_lookup(g, addr->expr->name);
        int a = g_alloc(g, 2, 0, 1);
        int t;
        g_emitf(g, "mov r%d, [0x%04X]", a, gv->addr & 0xFFFF);
        busy_add(g, a);
        t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, #%d", t, size);
        g_emitf(g, "add [0x%04X], r%d", gv->addr & 0xFFFF, t);
        g_clobber(g, t);
        g_free(g, op_reg(t, 2));
        g_invalidate_var(g, gv->name);
        rhs = g_expr(g, rhs_e, size, -1, size == 1);
        if (kind_is(rhs, "mem") && !(rhs.ty && rhs.ty->is_vol))
            g_emitf(g, "%s [r%d], [0x%04X]", size == 1 ? "movb" : "mov", a, (unsigned)rhs.val);
        else {
            int r = g_to_some_reg(g, rhs, size, 0);
            char rn[16];
            copy_txt(rn, sizeof rn, cc_rname(r, size));
            g_emitf(g, "%s [r%d], %s", size == 1 ? "movb" : "mov", a, rn);
            g_free(g, op_reg(r, size));
        }
        g_clobber(g, a);
        g_free(g, op_reg(a, 2));
        return;
    }
    pbase = ptr_base0(g, addr);
    if (pbase && is_unop(rhs_e, "*")) {
        Var *sb = ptr_base0(g, rhs_e->expr);
        /* a huge or far pointer needs its segment or page: no memory-to-memory move */
        if (sb && sb->ty && (sb->ty->is_huge || sb->ty->is_far)) sb = NULL;
        if (pbase->ty && (pbase->ty->is_huge || pbase->ty->is_far)) sb = NULL;
        if (sb) {
            g_emitf(g, "%s [r%d], [r%d]", size == 1 ? "movb" : "mov", pbase->reg, sb->reg);
            return;
        }
    }
    if (is_unop(rhs_e, "*") && nk(rhs_e->expr, NK_BinaryOp) && !cval(rhs_e->expr->right, &c)) {
        Op sop = g_addr_operand(g, rhs_e->expr);
        Op a;
        char ind[80];
        if (!kind_is(sop, "ind") || sop.disp) cc_raise("R5.24b needs a register source");
        busy_add(g, sop.val);
        a = g_addr_operand(g, addr);
        if (kind_is(a, "ind") && !a.disp) {
            copy_txt(ind, sizeof ind, g_ind_text(g, a));
            g_emitf(g, "%s %s, [r%d]", size == 1 ? "movb" : "mov", ind, sop.val);
            g_free(g, a);
            g_free(g, op_reg(sop.val, 2));
            return;
        }
        cc_raise("R5.24b needs a register destination");
    }
    /* FRMEM refinement: byte 0 of a byte-indexed view of a frame local, ((uint8 *)&x)[0], at [r0], assigned
       from a plain memory byte is one memory-to-memory move, movb [r0], [m] (069 f_45D28 0x45E28, 0x464EC, 0x468A2) */
    if (F.FRMEM && size == 1 && nk(rhs_e, NK_ID) && is_binop(addr, "+") && nk(addr->left, NK_Cast) &&
        is_unop(addr->left->expr, "&") && nk(addr->left->expr->expr, NK_ID) && cval(addr->right, &c) && c == 0) {
        Var *fv = g_lookup(g, addr->left->expr->expr->name), *sv = g_lookup(g, rhs_e->name);
        Type *ct = cc_type(addr->left->to_type, g->typedefs);
        if (fv && fv->frame && fv->addr == 0x10000 && ct && ty_is_ptr(ct) && ct->base && ct->base->size == 1 &&
            sv && strcmp(sv->where, "mem") == 0 && !sv->frame && !sv->has_page && sv->ty && sv->ty->size == 1 &&
            !sv->ty->is_vol && !cached_name(g, rhs_e->name)) {
            g_emitf(g, "movb [r0], [0x%04X]", (unsigned)sv->addr & 0xFFFF);
            return;
        }
    }
    if (F.PSTOREMEM && size == 1 && nk(addr, NK_ID) && nk(rhs_e, NK_ID)) {
        Var *pv = g_lookup(g, addr->name), *sv = g_lookup(g, rhs_e->name);
        if (pv && strcmp(pv->where, "mem") == 0 && !pv->frame && !pv->has_page &&
            pv->ty && ty_is_ptr(pv->ty) && !pv->ty->is_far && !pv->ty->is_huge &&
            sv && strcmp(sv->where, "mem") == 0 && !sv->frame && !sv->has_page &&
            sv->ty && sv->ty->size == 1 && !sv->ty->is_vol && !cached_name(g, rhs_e->name)) {
            int r = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, [0x%04X]", r, (unsigned)pv->addr & 0xFFFF);
            g_emitf(g, "movb [r%d], [0x%04X]", r, (unsigned)sv->addr & 0xFFFF);
            g_clobber(g, r);
            g_free(g, op_reg(r, 2));
            drop_vars(g, 1);
            if (F.PTRSTKEEP && !pv->ty->is_vol)
                g_setdesc(g, r, pv->name, 2, "pst", "var");
            return;
        }
    }
    if (F.PTRADDRHS && size == 1 && nk(rhs_e, NK_BinaryOp) && rhs_e->op && !strcmp(rhs_e->op, "+") &&
        is_unop(rhs_e->right, "*") && nk(addr, NK_ID) && nk(rhs_e->right->expr, NK_ID) &&
        !strcmp(addr->name, rhs_e->right->expr->name) && !g_is_simple(g, rhs_e->left)) {
        /* PTRADDRHS: a byte store "*p = x + *p" through a pointer register variable, x computed: x first, then *p
           loaded into a scratch byte register, x added into it (069 f_45D28 0x46942: mov r4,#0x0010; add r4, r9;
           movb rl5, [r7]; addb rl5, rl4; movb [r7], rl5) */
        Var *pv = g_lookup(g, addr->name);
        if (pv && strcmp(pv->where, "reg") == 0 && pv->has_reg) {
            Op l = g_expr(g, rhs_e->left, 1, -1, 1);
            int lr = g_to_some_reg(g, l, 1, 0);
            int rr;
            busy_add(g, lr);
            rr = g_alloc(g, 1, 0, 1);
            g_emitf(g, "movb %s, [r%d]", cc_rname(rr, 1), pv->reg);
            busy_del(g, lr);
            g_emitf(g, "addb %s, %s", cc_rname(rr, 1), cc_rname(lr, 1));
            g_emitf(g, "movb [r%d], %s", pv->reg, cc_rname(rr, 1));
            g_free(g, op_reg(lr, 1));
            g_free(g, op_reg(rr, 1));
            drop_vars(g, 1);
            return;
        }
    }
    rhs = g_expr(g, rhs_e, size, -1, size == 1);
    /* INDWIDEN (wrong-code fix): a byte value stored through a word pointer is widened first, as a word
     * variable store does (assign_mem); without it the store wrote the register's stale high byte, or copied
     * the word around a byte memory operand */
    if (F.INDWIDEN && size == 2 && rhs.size == 1 && (kind_is(rhs, "reg") || kind_is(rhs, "mem"))) {
        if (kind_is(rhs, "mem")) rhs = op_reg(g_to_some_reg(g, rhs, 1, 0), 1);
        rhs = g_widen(g, rhs, 2, -1);
    }
    if (F.AZO && kind_is(rhs, "imm")) {
        int mask = size == 1 ? 0xFF : 0xFFFF;
        int ones = mask;
        if ((rhs.val & mask) == 0 || (rhs.val & mask) == ones) {
            if (nk(addr, NK_BinaryOp) && nk(addr->left, NK_ID) && cval(addr->right, &c)) {
                Var *av = g_lookup(g, addr->left->name);
                if (av && strcmp(av->where, "mem") == 0 && av->ty && strcmp(av->ty->kind, "array") == 0 &&
                    !av->has_page) {
                    Op a = g_addr_operand(g, addr);
                    if (kind_is(a, "mem")) {
                        char nm[16];
                        g_emitf(g, "%s [0x%04X], %s", size == 1 ? "movb" : "mov", (unsigned)a.val,
                                (rhs.val & 0xFF) == 0 ? "ZEROS" : "ONES");
                        snprintf(nm, sizeof nm, "@%04X", a.val & 0xFFFF);
                        drop_cache_name(g, nm);
                        return;
                    }
                    g_free(g, a);
                }
            }
        }
    }
    if (F.FOLDBZ && kind_is(rhs, "imm") && size == 1 && (rhs.val & 0xFF) == 0 && is_binop(addr, "+") &&
        cval(addr->right, &c)) {
        Node *b0 = addr->left;
        while (nk(b0, NK_Cast)) b0 = b0->expr;
        /* FOLDBZ: not for a frame object (no MOVB [Rw+#d], ZEROS form): the general store below takes a register */
        if (is_unop(b0, "&") && nk(b0->expr, NK_ID) &&
            !(F.FRZMEM && g_lookup(g, b0->expr->name) && g_lookup(g, b0->expr->name)->frame)) {
            Op a = g_addr_operand(g, addr);
            if (kind_is(a, "mem")) {
                g_emitf(g, "movb [0x%04X], ZEROS", (unsigned)a.val);
                return;
            }
            cc_raise("folded byte zero shape");
        }
    }
    if (kind_is(rhs, "imm") && size == 2 && ((rhs.val & 0xFFFF) == 0 || (rhs.val & 0xFFFF) == 0xFFFF)) {
        int simple = nk(addr, NK_ID) || (nk(addr, NK_BinaryOp) && cval(addr->right, &c) && c == 0);
        if (!simple) {
            int rc = 0, pd = 0, cpz = 0, bix = 0, zo, r;
            Var *pb = NULL;
            Op a;
            char ind[80], rn[16];
            if (nk(addr, NK_BinaryOp) && cval(addr->right, &rc)) {
                pb = ptr_base0(g, addr->left);
                pd = pb != NULL;
            }
            if (pd && F.CPZO && !F.RETAIN_CONSTANT_POINTER_DISPLACEMENT && only_amp(g, pb->name) && set_has(&g->const_ptrs, pb->name)) {
                pd = 0;
                cpz = 1;
            }
            if (F.ZOBIDX && !pd && (rhs.val & 0xFFFF) == 0 && nk(addr, NK_BinaryOp) && nk(addr->left, NK_ID)) {
                Type *rt = g_etype(g, addr->right);
                Var *av = g_lookup(g, addr->left->name);
                int aa = (av && av->has_addr) ? av->addr : 0;
                if (rt && rt->size == 1 && av && strcmp(av->where, "mem") == 0 && (F.DPP3_EXTERNAL_RAM ? cc_layout_ext_ram(aa) : (aa >= 0x8000 && aa < 0xC000)))
                    bix = 1;
            }
            bix = bix || cpz;
            zo = bix || (!pd && (rhs.val & 0xFFFF) == 0xFFFF);
            r = g_to_some_reg(g, rhs, size, zo);
            a = g_addr_operand(g, addr);
            copy_txt(ind, sizeof ind, g_ind_text(g, a));
            copy_txt(rn, sizeof rn, cc_rname(r, size));
            g_emitf(g, "mov %s, %s", ind, rn);
            /* VOLSTNP: nor is a value stored to an element of an SFR array */
            if (!pd && !bix && !(F.VOLSTNP && (((a.disp & 0xFFFF) >= 0xF000 && (a.disp & 0xFFFF) < 0xF200) ||
                                               (a.disp & 0xFFFF) >= 0xFE00)))
                g_setdesc(g, r, "@idx", size, "st", NULL);
            g_free(g, op_reg(r, size));
            g_free(g, a);
            return;
        }
        {
            Node *fb = nk(addr, NK_BinaryOp) ? addr->left : addr;
            while (nk(fb, NK_Cast)) fb = fb->expr;
            if (F.FRZST && nk(fb, NK_ID) && (rhs.val & 0xFFFF) == 0) {
                Var *fv = g_lookup(g, fb->name);
                if (fv->frame && !(fv->has_live && fv->live_reg)) {
                    int r = g_to_some_reg(g, rhs, size, 0);
                    Op a;
                    char ind[80], rn[16];
                    busy_add(g, r);
                    a = g_addr_operand(g, addr);
                    copy_txt(ind, sizeof ind, g_ind_text(g, a));
                    copy_txt(rn, sizeof rn, cc_rname(r, size));
                    g_emitf(g, "mov %s, %s", ind, rn);
                    g_free(g, op_reg(r, size));
                    g_free(g, a);
                    return;
                }
            }
        }
        {
            int c0 = -1;
            Op a = g_addr_operand(g, addr);
            if (kind_is(a, "mem")) {
                int r = g_to_some_reg(g, rhs, size, 0);
                char rn[16];
                copy_txt(rn, sizeof rn, cc_rname(r, size));
                g_emitf(g, "mov [0x%04X], %s", (unsigned)a.val, rn);
                g_free(g, op_reg(r, size));
                return;
            }
            int elem0 = F.ELEM0IMM && kind_is(a, "ind") && a.val >= 12 && is_binop(addr, "+") &&
                        nk(addr->left, NK_Cast) && nk(addr->left->expr, NK_ID) &&
                        map_has(&g->params, addr->left->expr->name) && cval(addr->right, &c0) && c0 == 0;
            /* ELEM0IMM: element 0 of an indexed pointer parameter (`p[0]`, the first member of `p->s`, p in
             * R12-R15) takes the constant as an immediate, as a displaced store does (R8.3b) */
            Type *aty_z = g_etype(g, addr);
            int volatile_null_store = F.VOLATILE_INDIRECT_ZERO_STORES && (rhs.val & 0xFFFF) == 0 &&
                            aty_z && !strcmp(aty_z->kind, "ptr") && aty_z->base && aty_z->base->is_vol;
            if (!a.disp && !elem0 && !volatile_null_store && (a.val >= 12 || !F.R83_NARROW)) {
                char ind[80];
                copy_txt(ind, sizeof ind, g_ind_text(g, a));
                g_emitf(g, "mov %s, [0x%04X]", ind, (rhs.val & 0xFFFF) == 0 ? 0xFF1C : 0xFF1E);
                g_free(g, a);
                return;
            }
            {
                int zo = !(F.R83_NARROW && kind_is(a, "ind") && a.val < 12) && !elem0 && !volatile_null_store;
                int r = g_to_some_reg(g, rhs, size, zo);
                char ind[80], rn[16], nm[16];
                copy_txt(ind, sizeof ind, g_ind_text(g, a));
                copy_txt(rn, sizeof rn, cc_rname(r, size));
                g_emitf(g, "mov %s, %s", ind, rn);
                if (kind_is(a, "mem")) {
                    snprintf(nm, sizeof nm, "@%04X", a.val & 0xFFFF);
                    g_setdesc(g, r, nm, size, "st", "const");
                }
                g_free(g, op_reg(r, size));
                g_free(g, a);
                return;
            }
        }
    }
    if (kind_is(rhs, "mem") && !(rhs.ty && rhs.ty->is_vol) &&
        (nk(addr, NK_ID) || nk(addr, NK_Cast) || (nk(addr, NK_BinaryOp) && cval(addr->right, &c) && c == 0))) {
        Node *base = (nk(addr, NK_ID) || nk(addr, NK_Cast)) ? addr : addr->left;
        Var *bv;
        while (nk(base, NK_Cast)) base = base->expr;
        bv = nk(base, NK_ID) ? g_lookup(g, base->name) : NULL;
        if (bv && strcmp(bv->where, "reg") == 0 && !set_has(&g->const_ptrs, bv->name) &&
            (bv->reg >= 10 || (bv->reg == 9 && (size == 2 || (F.EXTENDED_INDIRECT_MEMORY_COPIES && rhs.val < 0xF000))))) {
            g_emitf(g, "%s [r%d], [0x%04X]", size == 1 ? "movb" : "mov", bv->reg, (unsigned)rhs.val);
            return;
        }
        if (F.RELOAD_MEMORY_POINTER_FOR_STORE && bv && strcmp(bv->where, "mem") == 0 && !bv->has_page && bv->has_addr) {
            int t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, [0x%04X]", t, (unsigned)bv->addr & 0xFFFF);
            g_emitf(g, "%s [r%d], [0x%04X]", size == 1 ? "movb" : "mov", t, (unsigned)rhs.val);
            g_clobber(g, t);
            g_free(g, op_reg(t, 2));
            return;
        }
        if (bv && strcmp(bv->where, "reg") == 0 && set_has(&g->const_ptrs, bv->name)) {
            int t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, bv->reg);
            g_emitf(g, "%s [r%d], [0x%04X]", size == 1 ? "movb" : "mov", t, (unsigned)rhs.val);
            g_clobber(g, t);
            g_free(g, op_reg(t, 2));
            return;
        }
    }
    {
        int r = g_to_some_reg(g, rhs, size, 0);
        if (pbase && (pbase->reg == 6 || pbase->reg == 7 || pbase->reg == 8 || pbase->reg == 9) &&
            set_has(&g->const_ptrs, pbase->name)) {
            int t;
            char rn[16];
            busy_add(g, r);
            t = g_alloc(g, 2, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, pbase->reg);
            copy_txt(rn, sizeof rn, cc_rname(r, size));
            g_emitf(g, "%s [r%d], %s", size == 1 ? "movb" : "mov", t, rn);
            g_clobber(g, t);
            g_free(g, op_reg(t, 2));
            g_free(g, op_reg(r, size));
            return;
        }
        if (F.MKHPKST && size == 2 && r == 4) {
            Node *mk = strip_casts(addr);
            int k = 0;
            if (nk(mk, NK_FuncCall) && nk(mk->name_n, NK_ID) && mk->name_n->name &&
                !strcmp(mk->name_n->name, "_mkhp") && mk->args && mk->args->exprs && mk->args->exprs->next &&
                cval(mk->args->exprs, &k) && (k & 0xFFFF) > 15 && nk(mk->args->exprs->next, NK_ID)) {
                Var *sv = g_lookup(g, mk->args->exprs->next->name);
                if (sv && strcmp(sv->where, "reg") == 0 && sv->ty && sv->ty->size == 2) {
                    g_emitf(g, "mov r5, #0x%04X", k & 0xFFFF);
                    g_emitf(g, "mov r10, r4");
                    g_emitf(g, "mov r4, r5");
                    g_emitf(g, "mov r5, r%d", sv->reg);
                    g_emitf(g, "exts r5, #1");
                    g_emitf(g, "mov [r4], r10");
                    g_clobber(g, 4);
                    g_clobber(g, 5);
                    g_clobber(g, 10);
                    g_free(g, op_reg(4, 2));
                    return;
                }
            }
        }
        {
            Op a = g_addr_operand(g, addr);
            char rn[16];
            copy_txt(rn, sizeof rn, cc_rname(r, size));
            if (kind_is(a, "mem")) {
                int vv = F.VOLVOL && kind_is(rhs, "mem") && rhs.ty && rhs.ty->is_vol;
                char nm[16];
                g_emitf(g, "%s [0x%04X], %s", size == 1 ? "movb" : "mov", (unsigned)a.val, rn);
                if (!vv && (kind_is(rhs, "imm") || kind_is(rhs, "mem") ||
                            (F.FOLDLDP && (is_unop(rhs_e, "*") || nk(rhs_e, NK_ArrayRef))) ||
                            (F.B8ST && b8var(g, rhs_e)) || (F.STPROT && size == 1 && regonly_expr(g, rhs_e)) ||
                            (F.STPROTCALL && size == 1 && nk(strip_casts(rhs_e), NK_FuncCall)))) {
                    snprintf(nm, sizeof nm, "@%04X", a.val & 0xFFFF);
                    g_setdesc(g, r, nm, size, "st", kind_is(rhs, "imm") ? "const" : NULL);
                }
                g_free(g, op_reg(r, size));
                return;
            }
            {
                char ind[80];
                copy_txt(ind, sizeof ind, g_ind_text(g, a));
                g_emitf(g, "%s %s, %s", size == 1 ? "movb" : "mov", ind, rn);
                /* CHAINARR: the register an element was stored from is the value of the assignment, for
                   'm = a[i] = e' */
                g->has_last_assign_src = 1;
                g->last_assign_src = r;
                if (F.IDXCB && kind_is(rhs, "imm") && size == 1 && kind_is(a, "ind") && a.disp && !reg_has(g, r))
                    g_setdesc(g, r, "@idx", size, "st", "const");
                else if (F.EXTENDED_INDIRECT_MEMORY_COPIES && kind_is(rhs, "mem") && (size == 1 || size == 2) && kind_is(a, "ind") &&
                         a.disp >= 0x8000 && !reg_has(g, r) && g->cache[r].on && g->cache[r].how_set &&
                         !strcmp(g->cache[r].how, "ld"))
                    g_setdesc(g, r, g->cache[r].name, size, "st", g->cache[r].cls_set ? g->cache[r].cls : NULL);
                g_free(g, op_reg(r, size));
                g_free(g, a);
            }
        }
    }
}

static const char *ptr_self_copy_base(Gen *g, Node *addr, Node *rhs) {
    Node *b;
    Var *gv;
    int c = 0, rc = 0;
    while (nk(addr, NK_Cast)) addr = addr->expr;
    if (!is_binop(addr, "+") || !cval(addr->right, &c)) return NULL;
    b = addr->left;
    while (nk(b, NK_Cast)) b = b->expr;
    if (!nk(b, NK_ID) || !map_has(g->globals, b->name) || map_has(&g->vars, b->name)) return NULL;
    if (set_has(&g->addr_taken, b->name)) return NULL;
    gv = map_get(g->globals, b->name);
    if (!gv || !gv->ty || !ty_is_ptr(gv->ty) || gv->ty->is_vol) return NULL;
    if (F.TRACK_SELF_REFERENCING_STRUCT_STORES && gv->ty->base && !strcmp(gv->ty->base->kind, "struct") && cval(rhs, &rc)) return b->name;
    if (!g->next_stmt || !name_in(g->next_stmt, b->name)) return NULL;
    if (elem_size(g, addr) != 1 || !name_in(rhs, b->name)) return NULL;
    return b->name;
}

static void store_indirect(Gen *g, Node *addr, Node *rhs) {
    store_indirect_body(g, addr, rhs);
    if (fixst_keep(g, addr)) return;
    drop_alias_keep(g, ptr_self_copy_base(g, addr, rhs));
}

static void binop_into(Gen *g, Var *v, const char *op, Node *rhs_e) {
    int size = v->ty->size;
    if (size == 4 && alu_mem_op(op)) {
        Node *re = cast_u32_if(g, rhs_e, 1);
        const char *lo, *hi;
        long_mn(op, &lo, &hi);
        if (F.LBINOPR && nk(re, NK_ID)) {
            Var *rv = g_lookup(g, re->name);
            if (rv && !strcmp(rv->where, "reg") && rv->ty && rv->ty->size == 4) {
                g_emitf(g, "%s r%d, r%d", lo, v->reg, rv->reg);
                g_emitf(g, "%s r%d, r%d", hi, v->reg + 1, rv->reg + 1);
                g_clobber(g, v->reg);
                g_clobber(g, v->reg + 1);
                return;
            }
        }
        {
            LVal x = g_lpair(g, re, -1);
            g_emitf(g, "%s r%d, r%d", lo, v->reg, x.lo);
            g_emitf(g, "%s r%d, r%d", hi, v->reg + 1, x.hi);
            g_clobber(g, v->reg);
            g_clobber(g, v->reg + 1);
            g_lfree(g, x);
        }
        return;
    }
    if ((!strcmp(op, "+") || !strcmp(op, "-")) && ty_is_ptr(v->ty) && v->ty->base) {
        int c = 0;
        if (cval(rhs_e, &c)) rhs_e = n_int(c * base_or_1(v->ty));
    }
    {
        Op rhs;
        int used_mem = 0;
        if (F.CMPRMEM && alu_mem_op(op) && nk(rhs_e, NK_ID)) {
            Var *rv = g_lookup(g, rhs_e->name);
            if (rv && strcmp(rv->where, "mem") == 0 && !rv->frame && !rv->has_page &&
                rv->ty && rv->ty->size == size && !ty_is_bit(rv->ty) &&
                strcmp(rv->ty->kind, "array") != 0 && strcmp(rv->ty->kind, "struct") != 0) {
                int cr = g_find_cached(g, "var", 0, 0, rv->name, size, NULL);
                if (cr >= 0 && g->cmpz_on[cr] && !strcmp(g->cmpz_name[cr], rv->name)) {
                    rhs = op_mem(rv->addr, size);
                    rhs.sign = rv->ty->sign;
                    rhs.ty = rv->ty;
                    used_mem = 1;
                }
            }
        }
        if (!used_mem) rhs = g_expr(g, rhs_e, size, -1, size == 1);
        if (size == 2 && rhs.size == 1 && (kind_is(rhs, "reg") || kind_is(rhs, "mem"))) {
            if (kind_is(rhs, "mem")) {
                int r = g_alloc(g, 2, 0, 1);
                int sgn = rhs.sign;
                char slot[24];
                if ((unsigned)rhs.val > 0xFFFF) snprintf(slot, sizeof slot, "[0x%05X]", rhs.val & 0x1FFFF);
                else snprintf(slot, sizeof slot, "[0x%04X]", rhs.val & 0xFFFF);
                g_emitf(g, "%s r%d, %s", sgn ? "movbs" : "movbz", r, slot);
                rhs = op_reg(r, 2);
                rhs.sign = sgn;
            } else rhs = g_widen(g, rhs, 2, -1);
        }
        g_alu(g, op, op_reg(v->reg, size), rhs, size, v->ty->sign);
        g_free(g, rhs);
    }
}

static int stmt_uses_id(Node *n, const char *name) {
    NVec ids;
    int i;
    if (!n || !name) return 0;
    nvec_init(&ids);
    finder_collect(n, NK_ID, &ids);
    for (i = 0; i < ids.n; i++)
        if (ids.p[i]->name && !strcmp(ids.p[i]->name, name)) return 1;
    return 0;
}

static int muldiv_line(const char *s) {
    s = lstrip(s);
    if (!strncmp(s, "mulu ", 5) || !strncmp(s, "mul ", 4)) return 1;
    if (!strncmp(s, "divlu ", 6) || !strncmp(s, "divl ", 5)) return 1;
    if (!strncmp(s, "divu ", 5) || !strncmp(s, "div ", 4)) return 1;
    return 0;
}

static int md_mov_line(const char *s, int r, char *which) {
    char pat[40];
    s = lstrip(s);
    snprintf(pat, sizeof pat, "mov r%d, [0xFE0", r);
    if (strncmp(s, pat, strlen(pat)) != 0) return 0;
    s += strlen(pat);
    if ((s[0] == 'C' || s[0] == 'E') && s[1] == ']' && s[2] == 0) {
        *which = s[0];
        return 1;
    }
    return 0;
}

static Node *star_expr(Node *e) {
    if (is_unop(e, "*")) return e->expr;
    return NULL;
}

static int sfr_addrk(Gen *g, Node *rhs, int *out) {
    /* SFRADDRK: `(word)&x` of a global object at a fixed near address is a constant */
    Var *x;
    Type *ct;
    if (!F.SFRADDRK || !nk(rhs, NK_Cast)) return 0;
    ct = g_etype(g, rhs);
    if (!ct || ct->size != 2 || ty_is_ptr(ct) || !is_unop(rhs->expr, "&") || !nk(rhs->expr->expr, NK_ID)) return 0;
    x = map_get(g->globals, rhs->expr->expr->name);
    if (!x || strcmp(x->where, "mem") != 0 || x->has_page || map_has(&g->vars, rhs->expr->expr->name)) return 0;
    *out = x->addr & 0xFFFF;
    return 1;
}
/* a cached register holding val for a store to memory (LHIMARK: an "lhi" constant does not count) */
static int zs_find_none(Gen *g, int val, int size) {
    int r;
    g->kc_zero_store = 1;
    r = g_find_cached(g, "const", 1, val, NULL, size, NULL);
    g->kc_zero_store = 0;
    return r < 0;
}
static int assign_mem(Gen *g, Var *v, Node *rhs, int size) {
    int c = 0;
    int mask = size >= 2 ? 0xFFFF : 0xFF;
    Op op;
    int r, kc = -1;
    int cr[16], ncr = 0, i;
    Node *pe, *pg;
    if (!v->frame && (v->addr >= 0xFE00 || (v->addr >= 0xF000 && v->addr < 0xF200)) &&
        (cval(rhs, &c) || (size == 2 && v->addr >= 0xFE00 && sfr_addrk(g, rhs, &c)))) {
        int bitarea = (v->addr >= 0xFF00 && v->addr <= 0xFFDF) || (v->addr >= 0xF100 && v->addr <= 0xF1DF);
        if (v->addr < 0xF200) {
            g_emit(g, "extr #1");
            if (F.EXTRDROP && !(F.EXTRDROPB && size == 1 && bitarea)) cache_clear(g);   /* EXTRDROP: what the registers hold is forgotten at an EXTR sequence; EXTRDROPB: not at a bfldl byte store */
        }
        if (size == 1 && bitarea)
            g_emitf(g, "bfldl 0x%04X, #0xFF, #0x%02X", v->addr & 0xFFFF, c & 0xFF);
        else if (size == 2 && c == 0 && !F.SFRZ)
            g_emitf(g, "mov 0x%04X, ZEROS", v->addr & 0xFFFF);
        else
            g_emitf(g, "mov 0x%04X, %s", v->addr & 0xFFFF, cc_h16(c));
        return -1;
    }
    if (F.DIRECT_MEMORY_TO_TOP_OF_STACK && v->frame && v->addr == 0x10000 && size == 2 && nk(rhs, NK_ID)) {
        Var *sv = g_lookup(g, rhs->name);
        if (sv && strcmp(sv->where, "mem") == 0 && !sv->frame && !sv->has_page && sv->ty &&
            strcmp(sv->ty->kind, "array") != 0 && sv->ty->size == 2 &&
            !sv->ty->is_vol && ((unsigned)sv->addr & 0xFFFF) < 0x8000 && !cached_name(g, rhs->name)) {
            g_emitf(g, "mov [r0], [0x%04X]", (unsigned)sv->addr & 0xFFFF);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (cval(rhs, &c) && !v->has_page && !v->frame &&
        !(F.PTRNULL && v->ty && ty_is_ptr(v->ty) && c == 0) &&
        ((c & mask) == 0 || (c & mask) == mask) &&
        zs_find_none(g, c & 0xFFFF, size)) {
        g_emitf(g, "%s [0x%04X], %s", size == 1 ? "movb" : "mov", v->addr & 0xFFFF, c == 0 ? "ZEROS" : "ONES");
        g_invalidate_var(g, v->name);
        return -1;
    }
    pe = star_expr(rhs);
    if (pe && size == 1 && nk(pe, NK_Cast) && g_etype(g, rhs)->size == 1) pe = pe->expr;
    else if (pe && size == 1) pe = NULL;
    if (F.MEM0 && !pe && (size == 2 || (F.MEM0B && size == 1)) && nk(rhs, NK_ArrayRef) &&
        cval(rhs->subscript, &c) && c == 0 && nk(rhs->name_n, NK_Cast) && nk(rhs->name_n->expr, NK_ID) &&
        g_etype(g, rhs)->size == size)
        pe = rhs->name_n->expr;
    pg = star_expr(rhs);
    if (F.GPDIRECT && pg && nk(pg, NK_ID) && !v->has_page && !v->frame && (size == 1 || size == 2) &&
        g_etype(g, rhs)->size == size) {
        Var *gv = g_lookup(g, pg->name);
        if (gv && strcmp(gv->where, "mem") == 0 && gv->ty && ty_is_ptr(gv->ty) && !gv->frame && !gv->has_page) {
            int pr = g_to_some_reg(g, g_expr(g, pg, 2, -1, 0), 2, 0);
            g_emitf(g, "%s [0x%04X], [r%d]", size == 1 ? "movb" : "mov", v->addr & 0xFFFF, pr);
            if (gv->addr < 0x8000 && !(F.VOLATILE_LOW_ADDRESS_NOT_ROM && gv->ty->is_vol)) g_setdesc(g, pr, gv->name, 2, "rom", NULL);
            g_free(g, op_reg(pr, 2));
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (F.MEMSZ && pe && size == 2 && g_etype(g, rhs)->size != size) pe = NULL;
    if ((size == 1 || size == 2) && !v->has_page && !v->frame && pe && nk(pe, NK_ID) &&
        !strcmp(g_lookup(g, pe->name)->where, "reg")) {
        g_emitf(g, "%s [0x%04X], [r%d]", size == 1 ? "movb" : "mov", v->addr & 0xFFFF,
                g_lookup(g, pe->name)->reg);
        g_invalidate_var(g, v->name);
        return -1;
    }
    if (F.KEEPDESC && nk(rhs, NK_ID)) {
        int prev = -1;
        for (;;) {
            int rr = cache_iter(g, prev);
            Cache *cc;
            if (rr < 0) break;
            prev = rr;
            cc = cache_get(g, rr);
            if (cc && strcmp(cc->kind, "var") == 0 && strcmp(cc->name, rhs->name) == 0 && ncr < 16)
                cr[ncr++] = rr;
        }
    }
    if (F.LTRUNC && size == 2 && is_binop(rhs, ">>") && !v->has_page && !v->frame) {
        Type *t = g_etype(g, rhs);
        if (t && t->size == 4) {
            LVal x;
            int raised = 0;
            memset(&x, 0, sizeof x);
            g->ltrunc = 1;
            CC_TRY(jf) { x = g_lpair(g, rhs, -1); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->ltrunc = 0;
            if (raised) cc_reraise();
            g_emitf(g, "mov [0x%04X], r%d", v->addr & 0xFFFF, x.lo);
            g_lfree(g, x);
            g_invalidate_var(g, v->name);
            g_setdesc(g, x.lo, v->name, 2, "st", NULL);
            return -1;
        }
    }
    op = g_expr(g, rhs, size, -1, size == 1);
    if (op.mdsrc && size == 2 && !v->has_page) {
        char slot[24];
        slot_of(slot, sizeof slot, v->frame, v->addr);
        if (!v->frame && (v->addr & 1) == 0 && v->addr >= 0xFE00 && v->addr <= 0xFFDE &&
            strcmp(op.mdsrc, "MDH") == 0)
            g_emitf(g, "mov 0x%04X, [0xFE0C]", v->addr & 0xFFFF);
        else
            g_emitf(g, "mov %s, %s", slot, op.mdsrc);
        if (F.MDHPROT && F.LMDPROT && strcmp(op.mdsrc, "MDH") == 0) {
            if (g->nmd_pair >= 2 && g->md_pair[0] != 4) {
                g->has_lmd = 0;
            } else {
                g->has_lmd = 1;
                g->lmd_svw = 0;
                g->lmd_lo = 4;
                g->lmd_hi = 5;
                g->lmd_line = g->nout;
                g->lmd_stmt = g->stmt_no;
            }
        }
        g_invalidate_var(g, v->name);
        return -1;
    }
    if (kind_is(op, "reg") && op.size < size) op = g_widen(g, op, size, -1);
    g->kc_ok = 1;
    if (F.KEEPCONST && kind_is(op, "imm"))
    {
        g->kc_zero_store = 1;
        kc = g_find_cached(g, "const", 1, op.val & 0xFFFF, NULL, size, op.sym);
        g->kc_zero_store = 0;
    }
    g->kc_ok = 0;
    if (F.KCBIT && kc >= 0) {
        for (i = g->nout - 1; i >= 0; i--) {
            const char *t = g->out[i];
            while (*t == ' ') t++;
            if (t[0] == 'm') {
                char pat[40];
                snprintf(pat, sizeof pat, "mov [0x");
                if (strncmp(t, pat, 7) == 0) {
                    const char *comma = strrchr(t, ' ');
                    if (comma && atoi(comma + 2) == kc) break;
                }
            }
            if (strncmp(t, "bset ", 5) == 0 || strncmp(t, "bclr ", 5) == 0) { kc = -1; break; }
        }
    }
    if (kc >= 0) {
        Cache *cc = cache_get(g, kc);
        if (cc && strcmp(cc->kind, "var") == 0 && size == 2 && v->addr >= 0x8000 && v->addr < 0xC000 &&
            !v->has_page && !(v->ty && v->ty->is_vol)) {
            g_emitf(g, "mov [0x%04X], r%d", v->addr & 0xFFFF, kc);
            g_invalidate_var(g, v->name);
            return kc;
        }
        if (!cc || strcmp(cc->kind, "const") != 0) kc = -1;
    }
    r = g_to_some_reg(g, op, size, 0);
    if (F.RVSTORE && size == 2 && kind_is(op, "reg") && reg_has(g, r) && nk(rhs, NK_Cast) && op.ty && !ty_is_ptr(op.ty) && v->ty && v->ty->sign != op.ty->sign) {
        int t = g_alloc(g, 2, 0, 1);
        g_emitf(g, "mov r%d, r%d", t, r);
        g_clobber(g, t);
        r = t;
    }
    if (kc >= 0 && r == kc && size == 2 && !v->has_page && !v->frame && !(v->ty && v->ty->is_vol)) {
        g_emitf(g, "mov [0x%04X], r%d", v->addr & 0xFFFF, r);
        g_invalidate_var(g, v->name);
        g_free(g, op_reg(r, size));
        return r;
    }
    if (F.MDST && size == 2 && !v->has_page && !v->frame && g->nout >= 2 &&
        !(F.LMULDIV && r == 10 && !strncmp(lstrip(g->out[g->nout - 2]), "divlu r10", 9))) {
        char which = 0;
        if (muldiv_line(g->out[g->nout - 2]) && md_mov_line(g->out[g->nout - 1], r, &which)) {
            const char *op_line = lstrip(g->out[g->nout - 2]);
            int is_div = !strncmp(op_line, "div ", 4) || !strncmp(op_line, "divu ", 5);
            int next_div = F.LOOKAHEAD_DIVISION_STORES && is_div && g->next_stmt &&
                           nk(g->next_stmt, NK_Assignment) &&
                           nk(g->next_stmt->rvalue, NK_BinaryOp) && g->next_stmt->rvalue->op &&
                           !strcmp(g->next_stmt->rvalue->op, "/") &&
                           !stmt_uses_id(g->next_stmt, v->name);
            char *ld = g_out_pop(g);
            const char *md = which == 'E' ? "MDL" : "MDH";
            g_emitf(g, "mov [0x%04X], %s", v->addr & 0xFFFF, md);
            g_invalidate_var(g, v->name);
            if (next_div) {
                g->has_mdl = 0;
                g->has_lastalloc = 1;
                g->lastalloc = r;
            } else {
                g_out_raw(g, ld);
                if (F.MDDESC) g_setdesc(g, r, v->name, 2, "st", NULL);
            }
            g_free(g, op_reg(r, size));
            return r;
        }
    }
    for (i = 0; i < ncr; i++) if (cr[i] == r) break;
    if (ncr && i < ncr && !(v->ty && v->ty->is_vol) && !v->has_page) {
        Cache *cc;
        char rn[16];
        copy_txt(rn, sizeof rn, cc_rname(r, size));
        emit_slot(g, v->frame, v->addr, size, rn);
        g_invalidate_var(g, v->name);
        cc = cache_get(g, r);
        if (cc && strcmp(cc->kind, "var") == 0 && nk(rhs, NK_ID) && strcmp(cc->name, rhs->name) == 0) {
            cache_set_how(g, r, "st");
            if (strcmp(v->name, rhs->name) != 0)
                copy_txt(cc->alias, sizeof cc->alias, v->name);
        }
        g_free(g, op_reg(r, size));
        return r;
    }
    if (v->has_page) g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
    {
        char rn[16];
        copy_txt(rn, sizeof rn, cc_rname(r, size));
        emit_slot(g, v->frame, v->addr, size, rn);
    }
    /* STCMPB: a byte store does not leave the source's flags for a following zero test (stock keeps
       cmpb after every byte store; hs is empty in both images) */
    if ((F.STCMPB && size == 1) || (F.STCMPW && size == 2)) clr_flags(g);
    g_invalidate_var(g, v->name);
    if (v->ty && v->ty->is_vol && kind_is(op, "reg") && !(F.NOVOLB && size == 1 && v->addr >= 0xE000 && v->addr < 0xFE00 && (nk(rhs, NK_BinaryOp) || (nk(rhs, NK_Cast) && nk(rhs->expr, NK_BinaryOp)))) && !(F.VOLCALL && nk(rhs, NK_FuncCall)) &&
        !(F.VOLCALLW && size == 2 && ((v->addr >= 0xE000 && v->addr < 0xE800) || (v->addr >= 0x8000 && v->addr < 0xC000) || (F.VOLCALLWI && v->addr >= 0xC000 && v->addr < 0xFE00)) && nk(rhs, NK_FuncCall))) {
        g_setdesc(g, r, "@vol", size, "st", NULL);
        g->vol_at_on[r] = 1;
        g->vol_at[r] = g->nout;
        g->vol_of_on[r] = 1;
        g->vol_of_addr[r] = v->addr;
        g->vol_of_line[r] = g->nout;
    } else if (F.VOLDST && v->ty && v->ty->is_vol && kind_is(op, "mem") && !(op.ty && op.ty->is_vol) &&
               !v->has_page) {
        Cache *cc = cache_get(g, r);
        if (cc && strcmp(cc->kind, "var") == 0 && cache_how_is(cc, "ld"))
            cache_set_how(g, r, "st");
    }
    if (!(v->ty && v->ty->is_vol)) {
        int vol_src = kind_is(op, "mem") && op.ty && op.ty->is_vol && !v->has_page;
        int fr, cr_call, pst = 0;
        if (F.VOLSRC && vol_src &&
            (F.DPP3_EXTERNAL_RAM
                 ? (cc_layout_ext_ram(op.val) && cc_layout_ext_ram(v->addr))
                 : (((op.val >= 0x8000 && op.val < 0xC000) || (op.val >= 0xE000 && op.val < 0xE800 && g->loopdepth > 0)) &&
                    v->addr >= 0x8000 && v->addr < 0xC000)) &&
            size == 2)
            vol_src = 0;
        fr = F.FRST && v->frame && !(F.FRPACKB && size == 1) &&
             !(F.FRWORD && size == 2 && !(v->ty && ty_is_ptr(v->ty)));
        if (F.KEEPCONST2 && kind_is(op, "imm") && size == 2 && (F.DPP3_EXTERNAL_RAM ? cc_layout_ext_ram(v->addr) : (v->addr >= 0x8000 && v->addr < 0xC000)) &&
            !v->has_page) {
            g_setdesc(g, r, v->name, size, "st", "const");
            cache_add_extra(g, r, op.val & 0xFFFF);
        } else if ((F.XRNP && !cc_opt_no_xrnp() && (F.DPP3_EXTERNAL_RAM ? cc_layout_xram(v->addr) : (v->addr >= 0xE000 && v->addr < 0xE800)) &&
                    (size == 1 || F.XRNPW || (F.XRNPD && size == 2 && xrnp_deref(g, rhs))) &&
                    (!F.XRNPC || xrnp_src(g, rhs, v))) ||
                   (F.IRNP && v->addr >= 0xF600 && v->addr < 0xFE00 && size == 1 && kind_is(op, "imm") &&
                    !v->has_page)) {
            if (kind_is(op, "imm"))
                cache_put_const(g, r, op.val & (size == 1 ? 0xFF : 0xFFFF), size, NULL, 0, g->stmt_no);
            else
                cache_del(g, r);
        } else if (F.BWRNP && size == 2 && v->addr >= 0xFD00 && v->addr < 0xFE00 && !v->frame && !v->has_page &&
                   kind_is(op, "reg") && bwrnp_src(g, rhs)) {
            /* BWRNP: a word read through a pointer and stored to a bit-addressable RAM word leaves no descriptor:
             * the register is free for the next load (i_FDAE = p->m_40C6E; i_FDB0 = p->m_40C70) */
            cache_del(g, r);
        } else if (F.CACHE_INTERNAL_RAM_BITWISE_STORES && size == 2 && v->addr >= 0xF600 && v->addr < 0xFE00 &&
                   !v->frame && !v->has_page && kind_is(op, "reg") && nk(rhs, NK_BinaryOp) &&
                   (!strcmp(rhs->op, "|") || !strcmp(rhs->op, "&")) &&
                   ((rhs->left && nk(rhs->left, NK_UnaryOp) && !strcmp(rhs->left->op, "~")) ||
                    (rhs->right && nk(rhs->right, NK_UnaryOp) && !strcmp(rhs->right->op, "~")))) {
            cache_del(g, r);
        } else if (F.ALIASST && set_has(&g->addr_taken, v->name) && kind_is(op, "reg") &&
                   !(F.ALIASB && (size == 1 || F.ALIASPW) && set_has(&g->plain_aliased, v->name)) &&
                   !(F.FRWORD && v->frame && size == 2 && !(v->ty && ty_is_ptr(v->ty)))) {
            cache_del(g, r);
        } else {
            Node *pb = nk(rhs, NK_ArrayRef) ? rhs->name_n : NULL;
            int subc = 0;
            cr_call = F.CALLST && size == 1 && nk(rhs, NK_FuncCall);
            if (cr_call && F.CALLST2) {
                Node *nx = g->next_stmt;
                if (F.CALLSTKEEP) {
                    cr_call = rhs->args && name_in(rhs->args, v->name) && !g_read_after(g, v->name);
                    if (!cr_call && nx && nk(nx, NK_If) && nx->cond && nk(nx->cond, NK_BinaryOp) &&
                        nx->cond->right && nk(nx->cond->right, NK_ID) && !strcmp(nx->cond->right->name, v->name) &&
                        nx->cond->left && nk(nx->cond->left, NK_ID)) {
                        Var *lv = g_lookup(g, nx->cond->left->name);
                        if (lv && strcmp(lv->where, "mem") == 0) cr_call = 1;
                    }
                } else {
                    cr_call = rhs->args ? name_in(rhs->args, v->name) : 0;
                    if (nx && (nk(nx, NK_If) || nk(nx, NK_While))) nx = nx->cond;
                    else if (nx && (nk(nx, NK_Compound) || nk(nx, NK_For) || nk(nx, NK_DoWhile) || nk(nx, NK_Switch)))
                        nx = NULL;
                    if (nx) cr_call = cr_call || name_in(nx, v->name);
                }
            }
            while (nk(pb, NK_Cast)) pb = pb->expr;
            if (F.PSTNP && nk(pb, NK_ID) && map_has(g->globals, pb->name) && cval(rhs->subscript, &subc)) {
                Var *pv = g_lookup(g, pb->name);
                if (pv && strcmp(pv->where, "mem") == 0 && pv->ty && ty_is_ptr(pv->ty) && !pv->ty->is_far && !pv->ty->is_huge) {
                    g_setdesc(g, r, v->name, size, "ld", NULL);
                    pst = 1;
                }
            }
            if (!pst) {
                int par_iram = 0;
                if (F.PARSTIRAM && size == 1 && !v->has_page && !v->frame &&
                    v->addr >= 0xF600 && v->addr < 0xFE00) {
                    Node *r0 = rhs;
                    while (nk(r0, NK_Cast)) r0 = r0->expr;
                    if (nk(r0, NK_ID)) {
                        Var *rv = g_lookup(g, r0->name);
                        if (rv && strcmp(rv->where, "reg") == 0 && rv->reg >= 12) par_iram = 1;
                    }
                }
                g_setdesc(g, r, v->name, size, (vol_src || fr || cr_call || par_iram) ? "ld" : "st",
                          kind_is(op, "imm") ? "const" : NULL);
                if (F.WIDNP && size == 2 && nk(rhs, NK_ID) && v->addr >= 0x8000 && v->addr < 0xC000) {
                    Var *sv = g_lookup(g, rhs->name);
                    Cache *cc = cache_get(g, r);
                    if (sv && strcmp(sv->where, "mem") == 0 && sv->ty && sv->ty->size == 1 && !sv->ty->sign &&
                        cc && cache_how_is(cc, "st")) {
                        g->cmpz_on[r] = 1;
                        g->cmpz_line[r] = g->nout;
                        g->cmpz_has_n[r] = 1;
                        g->cmpz_n[r] = 0;
                        snprintf(g->cmpz_name[r], sizeof g->cmpz_name[r], "%s", v->name);
                    }
                }
            }
        }
    }
    g_free(g, op_reg(r, size));
    if (F.FSHOLD && v->frame && size == 2 && !reg_has(g, r) && v->ty && ty_is_ptr(v->ty)) {
        Cache *cc = cache_get(g, r);
        if (cc && strcmp(cc->kind, "var") == 0) g->fshold[r] = v->name;
    }
    return r;
}

static const char *bit_op(Var *v) {
    if (strcmp(v->where, "reg") == 0)
        return cc_strf("r%d.0", v->reg);
    return cc_strf("0x%04X.%d", v->addr & 0xFFFF, v->bit);
}

static void bit_const(Gen *g, Var *v, int c) {
    if (strcmp(v->where, "reg") != 0 && v->addr >= 0xF100 && v->addr < 0xF200) g_emit(g, "extr #1");
    g_emitf(g, "%s %s", c ? "bset" : "bclr", bit_op(v));
}

static void bit_value(Gen *g, Var *v, Node *rhs) {
    int c = 0;
    if (strcmp(v->where, "reg") != 0) drop_word_copies(g, v->addr);
    if (!cval(rhs, &c)) {
        if (F.BITCHAIN) {
            int k = bitchain(g, rhs, 1, 0);
            if (k >= 0) {
                g_emitf(g, "bmov 0x%04X.%d, PSW.%d", v->addr & 0xFFFF, v->bit, k);
                return;
            }
        }
        if (F.BITOP && bitop_flags(g, rhs)) {
            int p = psw_op(rhs->op);
            if (p < 0) cc_raise("bit compare flag is not a bit operation");
            g_emitf(g, "bmov 0x%04X.%d, PSW.%d", v->addr & 0xFFFF, v->bit, p);
            return;
        }
        {
            BitLeaf b = g_bit_leaf(g, rhs);
            if (bit_str(b)) {
                g_emitf(g, "%s 0x%04X.%d, %s", b.positive ? "bmov" : "bmovn", v->addr & 0xFFFF, v->bit, b.addr);
                return;
            }
        }
        if (F.ZBIT && nk(rhs, NK_BinaryOp) && (!strcmp(rhs->op, "==") || !strcmp(rhs->op, "!=")) &&
            cval(rhs->right, &c) && c == 0 && nk(rhs->left, NK_ID)) {
            Var *lv = g_lookup(g, rhs->left->name);
            int memok = F.ZBITM && lv && strcmp(lv->where, "mem") == 0 && !lv->frame && lv->addr < 0xFE00;
            if (lv && lv->ty && lv->ty->size == 2 && (!strcmp(lv->where, "reg") || memok)) {
                g_cond_leaf(g, rhs);
                g_emitf(g, "%s 0x%04X.%d, PSW.3", !strcmp(rhs->op, "!=") ? "bmovn" : "bmov",
                        v->addr & 0xFFFF, v->bit);
                return;
            }
        }
        if (F.NOTINL && g_is_not(rhs) && nk(rhs->expr, NK_FuncCall) && nk(rhs->expr->name_n, NK_ID) &&
            map_has(&g_inlines, rhs->expr->name_n->name)) {
            Node *ie = inline_expr(rhs->expr);
            int z = 0;
            if (nk(ie, NK_BinaryOp) && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
                cval(ie->right, &z) && z == 0) {
                g_cond_leaf(g, ie);
                g_emitf(g, "%s PSW.6, PSW.3", !strcmp(ie->op, "!=") ? "bmovn" : "bmov");
                g_emitf(g, "bmovn 0x%04X.%d, PSW.6", v->addr & 0xFFFF, v->bit);
                return;
            }
        }
        if (F.BITCALLASG && nk(rhs, NK_FuncCall) && nk(rhs->name_n, NK_ID) && !map_has(&g_inlines, rhs->name_n->name)) {
            Type *t = g_etype(g, rhs);
            if (t && ty_is_bit(t)) {
                g_free(g, g_expr(g, rhs, 2, -1, 0));
                g_emitf(g, "bmov 0x%04X.%d, PSW.6", v->addr & 0xFFFF, v->bit);
                return;
            }
        }
        if (nk(rhs, NK_FuncCall) && nk(rhs->name_n, NK_ID) && map_has(&g_inlines, rhs->name_n->name)) {
            Node *ie = inline_expr(rhs);
            BitLeaf bl;
            int z = 0, leaf_missing;
            memset(&bl, 0, sizeof bl);
            if (nk(ie, NK_BinaryOp)) bl = g_bit_leaf(g, ie);
            leaf_missing = !bl.ok;
            if (nk(ie, NK_BinaryOp) && (!strcmp(ie->op, "==") || !strcmp(ie->op, "!=")) &&
                cval(ie->right, &z) && z == 0 && (leaf_missing || (F.R13M && bl.is_mask))) {
                g_cond_leaf(g, ie);
                g_emitf(g, "%s PSW.6, PSW.3", !strcmp(ie->op, "!=") ? "bmovn" : "bmov");
                g_emitf(g, "bmov 0x%04X.%d, PSW.6", v->addr & 0xFFFF, v->bit);
                return;
            }
            {
                char tb[32], fb[32], eb[32];
                int raised = 0;
                Node *ie2 = inline_expr(rhs);
                copy_txt(tb, sizeof tb, g_newlab(g));
                copy_txt(fb, sizeof fb, g_newlab(g));
                {
                    char *p = strstr(fb, "_L");
                    if (p) p[1] = 'F';
                }
                copy_txt(eb, sizeof eb, g_newlab(g));
                g->inl = 1;
                g->inl_at = g->nout;
                /* INLANDTOP: inlined bit function returning an && chain uses top=1 like s_return */
                CC_TRY(jf) { g_R(g, ie2, tb, fb, F.INLANDTOP && g_is_op(ie2, "&&"), 0); }
                CC_CATCH(jf) { raised = 1; }
                CC_END;
                g->inl = 0;
                if (raised) cc_reraise();
                g_label(g, tb);
                g_emit(g, "bset PSW.6");
                g_emitf(g, "jmpr cc_UC, %s", eb);
                g_label(g, fb);
                g_emit(g, "bclr PSW.6");
                g_label(g, eb);
                g_emitf(g, "bmov 0x%04X.%d, PSW.6", v->addr & 0xFFFF, v->bit);
                if (g->inl_fn != g->fname) {
                    g->ninl = 0;
                    g->inl_fn = g->fname;
                }
                if (g->ninl < 48) {
                    g->inl_lo[g->ninl] = g->inl_at;
                    g->inl_hi[g->ninl] = g->nout;
                    g->ninl++;
                }
                return;
            }
        }
        {
            char fb[32], eb[32], nb[32];
            int raised = 0;
            copy_txt(fb, sizeof fb, g_newlab(g));
            copy_txt(eb, sizeof eb, g_newlab(g));
            copy_txt(nb, sizeof nb, g_newlab(g));
            g->no_mask = 1;
            g->bc_stmt = 1;
            CC_TRY(jf) { g_R(g, rhs, nb, fb, 1, 0); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->no_mask = 0;
            g->bc_stmt = 0;
            if (raised) cc_reraise();
            g_soft_label(g, nb);
            g_emitf(g, "bset %s", bit_op(v));
            g_emitf(g, "jmpr cc_UC, %s", eb);
            g_label(g, fb);
            g_emitf(g, "bclr %s", bit_op(v));
            g_label(g, eb);
            return;
        }
    }
    bit_const(g, v, c);
}

static Node *peel2(Gen *g, Node *e) {
    if (nk(e, NK_Cast)) {
        Type *t = g_etype(g, e);
        if (t && t->size == 2) return e->expr;
    }
    return e;
}

static int is_rotate(Node *e) {
    return nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
           (!strcmp(e->name_n->name, "_rol") || !strcmp(e->name_n->name, "_ror")) && e->args && e->args->exprs;
}
static Node *leftmost(Gen *g, Node *e) {
    e = peel2(g, e);
    /* the operand an operation is built on in the destination register: the left side of an arithmetic or
     * shift operation, the operand of a rotate (_rol/_ror) */
    for (;;) {
        if (nk(e, NK_BinaryOp) && e->op &&
            (!strcmp(e->op, "+") || !strcmp(e->op, "-") || !strcmp(e->op, "&") || !strcmp(e->op, "|") ||
             !strcmp(e->op, "^") || !strcmp(e->op, ">>") || !strcmp(e->op, "<<")))
            e = peel2(g, e->left);
        else if (is_rotate(e))
            e = peel2(g, e->args->exprs);
        else
            break;
    }
    return e;
}

static int reg_assign(Gen *g, Var *v, Node *rhs) {
    int size = v->ty->size;
    int reads, direct, wid, want, raised = 0, zo;
    Node *focus;
    Op op;
    if (F.TERNRV && nk(rhs, NK_TernaryOp) && size == 2 && nk(rhs->iftrue, NK_ID) && rhs->iftrue->name &&
        v->name && !strcmp(rhs->iftrue->name, v->name)) {
        char fb[32], jb[32];
        copy_txt(fb, sizeof fb, g_newlab(g));
        copy_txt(jb, sizeof jb, g_newlab(g));
        {
            char *p = strstr(jb, "_L");
            if (p) p[1] = 'E';
        }
        g_cond(g, rhs->cond, fb, 0, NULL);
        g_emitf(g, "jmpr cc_UC, %s", jb);
        g_label(g, fb);
        g_assign_to(g, v, rhs->iffalse);
        g_label(g, jb);
        return v->reg;
    }
    reads = name_in(rhs, v->name);
    focus = leftmost(g, rhs);
    direct = is_unop(focus, "*") || nk(focus, NK_ArrayRef);
    g->cur_rv_assign = (!reads && direct) ? focus : NULL;
    g->has_cur_rv_target = !reads;
    g->cur_rv_target = reads ? -1 : v->reg;
    wid = F.WIDRV && size == 2 && nk(rhs, NK_ID) && g_etype(g, rhs)->size == 1;
    if (F.ASGIDX && size == 1 && g->asgval && nk(rhs, NK_ArrayRef)) {
        reads = 1;
        g->cur_rv_assign = NULL;
        g->has_cur_rv_target = 0;
        g->cur_rv_target = -1;
    }
    /* TERNCALLRV: `v = f(..) ? k1 : k2` (two constants) builds the value in a scratch register and copies it */
    if (F.TERNCALLRV && nk(rhs, NK_TernaryOp) && finder_any(rhs->cond, NK_FuncCall) && cval(rhs->iftrue, &(int){0}) &&
        cval(rhs->iffalse, &(int){0})) {
        g->tern_nozo = 1;
        reads = 1;
        g->cur_rv_assign = NULL;
        g->has_cur_rv_target = 0;
        g->cur_rv_target = -1;
    }
    if (F.SHRBRV && size == 2 && is_binop(rhs, ">>") && cval(rhs->right, &(int){0}) &&
        g_etype(g, rhs->left)->size == 1) {
        reads = 1;
        g->cur_rv_assign = NULL;
        g->has_cur_rv_target = 0;
        g->cur_rv_target = -1;
    }
    if (F.BSHR && size == 1 && is_binop(rhs, ">>")) {
        int sh = 0;
        if (cval(rhs->right, &sh) && sh == 8 && g_etype(g, rhs->left)->size == 2) {
            reads = 1;
            g->cur_rv_assign = NULL;
            g->has_cur_rv_target = 0;
            g->cur_rv_target = -1;
        }
    }
    if (F.BYTE8MOV && size == 1 && v->reg >= 8 && nk(rhs, NK_ID)) {
        /* BYTE8MOV: a byte register variable without a byte half set from another one is a word move */
        Var *sv = g_lookup(g, rhs->name);
        if (sv && sv != v && strcmp(sv->where, "reg") == 0 && sv->ty && sv->ty->size == 1 && sv->reg >= 8) {
            g_emitf(g, "mov r%d, r%d", v->reg, sv->reg);
            g_clobber(g, v->reg);
            return -1;
        }
    }
    want = (reads || (F.BYTE8 && size == 1 && v->reg >= 8)) ? -1 : v->reg;
    if (F.CHAINRBW && g->in_chainrb && size == 2 && v->reg >= 8) want = -1;
    /* WLOAD67: the indexed byte is loaded into a scratch byte register and extended into r6/r7 */
    if (F.WLOAD67 && size == 2 && want >= 0 && wload67_rhs(g, v, rhs)) want = -1;
    op = op_none();
    g->wid_rv = wid;
    CC_TRY(jf) { op = g_expr(g, rhs, size, want, size == 1); }
    CC_CATCH(jf) { raised = 1; }
    CC_END;
    g->wid_rv = 0;
    g->tern_nozo = 0;
    g->cur_rv_assign = NULL;
    g->has_cur_rv_target = 0;
    g->cur_rv_target = -1;
    if (raised) cc_reraise();
    zo = (set_has(&g->zo_vars, v->name) && size == 2) || (set_has(&g->zo_bvars, v->name) && size == 1);
    {
        int n0 = g->nout;
        if (F.BYTEPAR && size == 2 && kind_is(op, "mem") && op.size == 1 && nk(rhs, NK_Cast) &&
            cc_type(rhs->to_type, g->typedefs)->size == 1) {
            int t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "movb %s, [0x%04X]", cc_rname(t, 1), op.val & 0xFFFF);
            g_emitf(g, "%s r%d, %s", op.sign ? "movbs" : "movbz", v->reg, cc_rname(t, 1));
            g_clobber(g, t);
            g_clobber(g, v->reg);
            g_free(g, op_reg(t, 1));
        } else
        g_to_reg(g, op, v->reg, size, zo);
        /* MOVIFL: a constant moved into a register variable sets the flags of the register */
        if (F.MOVIFL && kind_is(op, "imm") && g->nout == n0 + 1 &&
            strncmp(g->out[n0] + strspn(g->out[n0], " \t"), "mov", 3) == 0)
            set_flags(g, v->reg);
    }
    g_free(g, op);
    if (kind_is(op, "reg") && op.val != v->reg) {
        g->has_last_assign_src = 1;
        g->last_assign_src = op.val;
        set_flags(g, v->reg);
    }
    return -1;
}

static int assign_value(Gen *g, Var *v, Node *rhs) {
    int size; int fc = 0;
    if (!v || !v->ty) cc_raise("assign to unknown");
    size = v->ty->size;
    if (F.FRPACKB && size == 1 && !strcmp(v->where, "mem") && !v->has_page && !v->frame && v->ty && !v->ty->is_vol &&
        nk(rhs, NK_ID)) {
        Var *fv = g_lookup(g, rhs->name);
        if (fv && fv->frame && fv->addr == 0x10000 && fv->ty && fv->ty->size == 1 && !ty_is_bit(fv->ty)) {
            g_emitf(g, "movb [0x%04X], [r0]", (unsigned)v->addr & 0xFFFF);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if ((F.FRMEM || F.ALWAYS_TRACK_ARRAY_BYTE_CONSTANTS) && size == 1 && !strcmp(v->where, "mem") && !v->has_page && !v->frame && v->ty && !v->ty->is_vol &&
        nk(rhs, NK_ArrayRef) && nk(rhs->name_n, NK_Cast) && is_unop(rhs->name_n->expr, "&") &&
        nk(rhs->name_n->expr->expr, NK_ID) && cval(rhs->subscript, &fc) && fc == 0) {
        /* FRMEM refinement (load): a plain memory byte set from byte 0 of a byte-indexed view of a frame local at
           [r0] is one memory-to-memory move, movb [m], [r0] (069 f_45D28 0x4633C) */
        Var *fv = g_lookup(g, rhs->name_n->expr->expr->name);
        Type *ct = cc_type(rhs->name_n->to_type, g->typedefs);
        if (fv && fv->frame && fv->addr == 0x10000 && ct && ty_is_ptr(ct) && ct->base && ct->base->size == 1) {
            g_emitf(g, "movb [0x%04X], [r0]", (unsigned)v->addr & 0xFFFF);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (F.MEMMMS && (size == 1 || size == 2) && !strcmp(v->where, "mem") && !v->has_page && !v->frame &&
        !ty_is_bit(v->ty) && is_unop(rhs, "*")) {
        /* MEMMMS: a word or byte in memory set from *p, p a pointer register variable, is a memory-to-memory move
           (f_34C8C 0x34C9A: mov [0xFDAE], [r14], the flag word copied in for the run; the same shape at about 45
           carved sites per image) */
        Node *pe = rhs->expr;
        Var *pv;
        Type *pt;
        while (nk(pe, NK_Cast)) pe = pe->expr;
        pv = nk(pe, NK_ID) ? g_lookup(g, pe->name) : NULL;
        pt = g_etype(g, rhs->expr);
        if (pt && ty_is_ptr(pt) && pt->size == 2 && !pt->is_far && !pt->is_huge && pt->base && pt->base->size == size &&
            ((pv && (!strcmp(pv->where, "reg") || (pv->frame && set_has(&g->params, pv->name)))) ||
             (F.MEMMMSI && (nk(pe, NK_StructRef) || nk(pe, NK_ArrayRef))))) {
            int pr = g_to_some_reg(g, g_expr(g, pe, 2, -1, 0), 2, 0);
            g_emitf(g, "%s [0x%04X], [r%d]", size == 1 ? "movb" : "mov", (unsigned)v->addr & 0xFFFF, pr);
            g_free(g, op_reg(pr, 2));
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (F.PRIORREG && size == 2 && !strcmp(v->where, "reg") && nk(rhs, NK_FuncCall) &&
        nk(rhs->name_n, NK_ID) && rhs->name_n->name && !strcmp(rhs->name_n->name, "_prior") &&
        rhs->args && rhs->args->exprs) {
        Op x = g_expr(g, rhs->args->exprs, 2, -1, 0);
        int xr = g_to_some_reg(g, x, 2, 0);
        g_emitf(g, "prior r%d, r%d", v->reg, xr);
        cache_del(g, xr);
        g_free(g, op_reg(xr, 2));
        g_clobber(g, v->reg);
        set_flags(g, v->reg);
        return -1;
    }
    if (size == 4) {
        g_lassign(g, v, rhs);
        return -1;
    }
    if (F.LTRUNCR && F.LTRUNC && strcmp(v->where, "reg") == 0 && size == 2 && is_binop(rhs, ">>") &&
        g_etype(g, rhs) && g_etype(g, rhs)->size == 4) {
        LVal x;
        int raised = 0;
        memset(&x, 0, sizeof x);
        g->ltrunc = 1;
        CC_TRY(jf) { x = g_lpair(g, rhs, -1); }
        CC_CATCH(jf) { raised = 1; }
        CC_END;
        g->ltrunc = 0;
        if (raised) cc_reraise();
        g_emitf(g, "mov r%d, r%d", v->reg, x.lo);
        g_lfree(g, x);
        g_clobber(g, v->reg);
        g_invalidate_var(g, v->name);
        g_setdesc(g, x.lo, v->name, 2, "st", NULL);
        return -1;
    }
    if (F.BITW && strcmp(v->where, "reg") == 0 && size == 2 && nk(rhs, NK_Cast) && nk(rhs->expr, NK_ID)) {
        Var *b = g_lookup(g, rhs->expr->name);
        if (b && b->ty && ty_is_bit(b->ty)) {
            g_emitf(g, "mov r%d, #0", v->reg);
            g_emitf(g, "bmov r%d.0, 0x%04X.%d", v->reg, b->addr & 0xFFFF, b->bit);
            g_clobber(g, v->reg);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (F.BITWB && strcmp(v->where, "reg") == 0 && size == 1 && v->reg < 8 &&
        (nk(rhs, NK_ID) || (nk(rhs, NK_Cast) && nk(rhs->expr, NK_ID)))) {
        Node *id = nk(rhs, NK_Cast) ? rhs->expr : rhs;
        Var *b = g_lookup(g, id->name);
        if (b && b->ty && ty_is_bit(b->ty)) {
            g_emitf(g, "movb rl%d, #0", v->reg);
            g_emitf(g, "bmov r%d.0, 0x%04X.%d", v->reg, b->addr & 0xFFFF, b->bit);
            g_clobber(g, v->reg);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (ty_is_bit(v->ty)) {
        bit_value(g, v, rhs);
        return -1;
    }
    if (F.FNADDR && strcmp(v->where, "reg") == 0 && size == 2) {
        /* FNADDR: a register variable set to a function's address takes it as an immediate */
        Node *f = nk(rhs, NK_Cast) ? rhs->expr : rhs;
        Var *fv = nk(f, NK_ID) ? g_lookup(g, f->name) : NULL;
        if (fv && strcmp(fv->where, "func") == 0) {
            int off = 0, seg = 0, o16 = 0;
            cc_func_target(f->name, &off, &seg, &o16);
            g_emitf(g, "mov r%d, #0x%04X", v->reg, o16 & 0xFFFF);
            g_clobber(g, v->reg);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (nk(rhs, NK_Assignment) && strcmp(v->where, "mem") == 0) {
        Var *iv = (F.CHAINREG && nk(rhs->lvalue, NK_ID) && rhs->op && !strcmp(rhs->op, "=")) ?
                  g_lookup(g, rhs->lvalue->name) : NULL;
        int r;
        unsigned avoid = 0;
        int chainrb = 0;
        /* CHAINRB: 'm = v = e' with m a byte in memory and v a word register variable (R8-R15) stores m from the
           scratch the value was computed in, when it has a byte half (f_369DA 0x36B0E: movbz r4, rl5; mov r8, r4;
           movb [0x821F], rl4) */
        if (F.CHAINRB && iv && size == 1 && strcmp(iv->where, "reg") == 0 && iv->ty && iv->ty->size == 2 &&
            iv->reg >= 8 && !v->frame && !v->has_page)
            chainrb = 1;
        if (iv && !chainrb && (strcmp(iv->where, "reg") != 0 || !iv->ty || iv->ty->size != size)) iv = NULL;
        g->has_last_assign_src = 0;
        g->in_chainrb = chainrb;
        r = g_assignment(g, rhs);
        g->in_chainrb = 0;
        if (chainrb) {
            if (r < 0 && g->has_last_assign_src && g->last_assign_src < 8) r = g->last_assign_src;
            if (r < 0 && F.CHAINRBW && iv && g->nout > 0) {
                const char *l = g->out[g->nout - 1];
                char want[24];
                while (*l == ' ' || *l == '\t') l++;
                snprintf(want, sizeof want, "mov r%d, #", iv->reg);
                if (strncmp(l, want, strlen(want)) == 0) {
                    char *imm = cc_strdup(strchr(l, '#'));
                    int t = g_alloc(g, 2, bit_of(iv->reg), 1);
                    g_out_pop(g);
                    g_emitf(g, "mov r%d, %s", t, imm);
                    g_emitf(g, "mov r%d, r%d", iv->reg, t);
                    g_clobber(g, t);
                    r = t;
                }
            }
            iv = NULL;
        }
        if (r < 0 && F.CHAINARR && nk(rhs->lvalue, NK_ArrayRef) && g->has_last_assign_src)
            r = g->last_assign_src;     /* CHAINARR: 'm = a[i] = e' stores m from the register a[i] was stored from */
        if (r < 0 && iv) {
            /* CHAINREG: `m = local = e` stores the register the value was computed in, else the local's */
            r = g->has_last_assign_src ? g->last_assign_src : iv->reg;
        }
        if (r < 0) cc_raise("chained assignment produced no register");
        {   /* CHAINK: 'f = v = K' (f a word frame local, v a word register variable, K an immediate) loads K
               into a scratch, copies it to v and stores f from the scratch (f_441EC 'q = p = bkb_40C6A') */
            int chaink = 0;
            if (iv && F.CHAINK && v->frame && r == iv->reg && size == 2 && g->nout > 0) {
                const char *l = g->out[g->nout - 1];
                char want[24];
                while (*l == ' ' || *l == '	') l++;
                snprintf(want, sizeof want, "mov r%d, #", iv->reg);
                if (strncmp(l, want, strlen(want)) == 0) {
                    char *imm = cc_strdup(strchr(l, '#'));
                    int t = g_alloc(g, 2, bit_of(iv->reg), 1);
                    g_out_pop(g);
                    g_emitf(g, "mov r%d, %s", t, imm);
                    g_emitf(g, "mov r%d, r%d", iv->reg, t);
                    g_clobber(g, t);
                    r = t;
                    chaink = 1;
                }
            }
            if (!chaink && iv && F.CHAINBK && !v->frame && r == iv->reg && size == 1 && g->nout > 0) {
                /* CHAINBK: 'm = v = K' (m a byte in memory, v a byte register variable, K an immediate) loads K
                   into a byte scratch, copies it to v and stores m from the scratch (f_51F4C 'v_40006 = n_l2 = 0') */
                const char *l = g->out[g->nout - 1];
                char want[24];
                while (*l == ' ' || *l == '\t') l++;
                snprintf(want, sizeof want, "movb %s, #", cc_rname(iv->reg, 1));
                if (strncmp(l, want, strlen(want)) == 0) {
                    char *imm = cc_strdup(strchr(l, '#'));
                    int t = g_alloc(g, 1, bit_of(iv->reg), 1);
                    char tn[16], vn[16];
                    copy_txt(tn, sizeof tn, cc_rname(t, 1));
                    copy_txt(vn, sizeof vn, cc_rname(iv->reg, 1));
                    g_out_pop(g);
                    g_emitf(g, "movb %s, %s", tn, imm);
                    g_emitf(g, "movb %s, %s", vn, tn);
                    g_clobber(g, t);
                    r = t;
                    chaink = 1;
                }
            }
            if (chaink) goto chaink_store;
        }
        if (F.CHAINRV && reg_has(g, r) && size == 2) {
            int prev = -1, t;
            for (;;) {
                int x = cache_iter(g, prev);
                Cache *cc;
                Var *gv;
                if (x < 0) break;
                prev = x;
                cc = cache_get(g, x);
                if (!cc || strcmp(cc->kind, "var") != 0 || !cache_how_is(cc, "ld")) continue;
                if (!map_has(g->globals, cc->name)) continue;
                gv = map_get(g->globals, cc->name);
                if (gv && gv->ty && ty_is_ptr(gv->ty)) avoid |= bit_of(x);
            }
            t = g_alloc(g, 2, avoid, 1);
            g_emitf(g, "mov r%d, r%d", t, r);
            g_clobber(g, t);
            r = t;
        }
chaink_store:
        busy_add(g, r);
        {
            char rn[16];
            copy_txt(rn, sizeof rn, cc_rname(r, size));
            emit_slot(g, v->frame, v->addr, size, rn);
        }
        g_invalidate_var(g, v->name);
        if (!iv) g_setdesc(g, r, v->name, (F.CHAINRBW && chainrb) ? 2 : size, "st", NULL);
        else if (F.CHAINRBW && size == 2 && strcmp(iv->where, "reg") == 0 && iv->reg >= 8 &&
                 !v->frame && !v->has_page && v->addr >= 0x8000 && v->addr < 0xC000 &&
                 g->has_last_assign_src && r == g->last_assign_src && r < 8)
            g_setdesc(g, r, v->name, 2, "st", NULL);
        g_free(g, op_reg(r, size));
        return r;
    }
    if (F.FRMEM && v->frame && v->addr == 0x10000 && (size == 1 || size == 2) && nk(rhs, NK_ID)) {
        Var *sv = g_lookup(g, rhs->name);
        if (sv && strcmp(sv->where, "mem") == 0 && !sv->frame && !sv->has_page && sv->ty &&
            sv->ty->size == size && strcmp(sv->ty->kind, "int") == 0 && !cached_name(g, rhs->name)) {
            g_emitf(g, "%s [r0], [0x%04X]", size == 1 ? "movb" : "mov", sv->addr & 0xFFFF);
            g_invalidate_var(g, v->name);
            return -1;
        }
    }
    if (strcmp(v->where, "mem") == 0) {
        int r, save = g->regcopyv;
        g->regcopyv = F.REGCOPYV && size == 1 && v->ty->is_vol && !v->has_page && !v->frame && is_unop(rhs, "~") &&
                      byte8_var(g, rhs->expr);
        r = assign_mem(g, v, rhs, size);
        g->regcopyv = save;
        return r;
    }
    if (strcmp(v->where, "reg") == 0) return reg_assign(g, v, rhs);
    cc_raise("assignment to %s is not ported", v->where);
    return -1;
}

/* LCSH: an lvalue without calls, assignments or increments can be read and written again */
static int lcsh_pure(Node *e) {
    if (!e) return 1;
    if (nk(e, NK_FuncCall) || nk(e, NK_Assignment)) return 0;
    if (nk(e, NK_UnaryOp) && e->op && (strstr(e->op, "++") || strstr(e->op, "--"))) return 0;
    return lcsh_pure(e->left) && lcsh_pure(e->right) && lcsh_pure(e->expr) && lcsh_pure(e->name_n) &&
           lcsh_pure(e->subscript);
}

static int compound(Gen *g, Node *a) {
    char opn[8];
    Node *lv = a->lvalue;
    size_t n;
    int pv_c = 0;
    snprintf(opn, sizeof opn, "%s", a->op ? a->op : "");
    n = strlen(opn);
    if (n && opn[n - 1] == '=') opn[n - 1] = 0;
    /* LCSH (wrong-code fix): a long compound shift (x >>= k, x <<= k) through a pointer or array, or on a long in
     * memory, shifted only the low word (or did not compile). An unsigned or signed >>= 8 through a pointer is the
     * byte-move form (mov lo, [a]; mov hi, [a+2]; movb rl_lo, rh_lo; movb rh_lo, rl_hi; shr hi, #8; store high word,
     * then low word; f_34C8C 0x3598E); any other such shift is x = x op k. Long register variables are LREGSH. */
    if (F.LCSH && (!strcmp(opn, ">>") || !strcmp(opn, "<<"))) {
        Type *lt = g_etype(g, lv);
        Var *lvv = nk(lv, NK_ID) ? g_lookup(g, lv->name) : NULL;
        if (lt && lt->size == 4 && !ty_is_ptr(lt) && strcmp(lt->kind, "int") == 0 &&
            !(lvv && strcmp(lvv->where, "reg") == 0) && lcsh_pure(lv)) {
            int c = 0;
            if (F.LSHRPTR && !strcmp(opn, ">>") && !lt->sign && lvv &&
                strcmp(lvv->where, "mem") == 0 && lvv->has_addr && !lvv->has_page && !lvv->frame &&
                cval(a->rvalue, &c) && c > 0 && c < 32) {
                g_emitf(g, "mov r10, #%d", c);
                g_emitf(g, "mov r4, #0x%04X", (unsigned)lvv->addr & 0xFFFF);
                g_emit(g, cc_helper_calls(0x0B, 0xFB78));
                g_clobber(g, 2);
                g_clobber(g, 3);
                g_clobber(g, 4);
                g_clobber(g, 5);
                g_clobber(g, 10);
                g_invalidate_var(g, lvv->name);
                clr_flags(g);
                cache_drop_vars(g);
                return -1;
            }
            if (!strcmp(opn, ">>") && cval(a->rvalue, &c) && c == 8 && (nk(lv, NK_ArrayRef) || is_unop(lv, "*"))) {
                Node *ae = nk(lv, NK_ArrayRef) ? n_binop("+", lv->name_n, lv->subscript) : lv->expr;
                Op ad = g_addr_operand(g, ae);
                if (kind_is(ad, "ind") && ad.seg < 0) {
                    LVal y = g_lalloc(g, -1);
                    if (y.lo >= 0 && y.lo < 8 && y.hi >= 0 && y.hi < 8) {
                        char t1[80];
                        copy_txt(t1, sizeof t1, g_ind_text(g, op_ind(ad.val, ad.disp, 2)));
                        g_emitf(g, "mov r%d, %s", y.lo, t1);
                        copy_txt(t1, sizeof t1, g_ind_text(g, op_ind(ad.val, ad.disp + 2, 2)));
                        g_emitf(g, "mov r%d, %s", y.hi, t1);
                        g_emitf(g, "movb rl%d, rh%d", y.lo, y.lo);
                        g_emitf(g, "movb rh%d, rl%d", y.lo, y.hi);
                        g_emitf(g, "%s r%d, #8", lt->sign ? "ashr" : "shr", y.hi);
                        g_emitf(g, "mov %s, r%d", t1, y.hi);
                        copy_txt(t1, sizeof t1, g_ind_text(g, op_ind(ad.val, ad.disp, 2)));
                        g_emitf(g, "mov %s, r%d", t1, y.lo);
                        g_clobber(g, y.lo);
                        g_clobber(g, y.hi);
                        busy_del(g, y.lo);
                        busy_del(g, y.hi);
                        g_free(g, ad);
                        clr_flags(g);
                        cache_drop_vars(g);
                        return -1;
                    }
                    busy_del(g, y.lo);
                    busy_del(g, y.hi);
                }
                g_free(g, ad);
            }
            {
                Node *n = node_new(NK_Assignment);
                n->op = cc_strdup("=");
                n->lvalue = lv;
                n->rvalue = n_binop(opn, lv, a->rvalue);
                return g_assignment(g, n);
            }
        }
    }
    /* PVSCALEC: `pointer += variable` / `-=` scales the variable by the element size, as PVSCALE does for `+` */
    if (F.PVSCALEC && (!strcmp(opn, "+") || !strcmp(opn, "-")) && !cval(a->rvalue, &pv_c)) {
        Type *lt = g_etype(g, lv);
        Type *rt = g_etype(g, a->rvalue);
        if (lt && ty_is_ptr(lt) && lt->base && lt->base->size > 1 && rt && !ty_is_ptr(rt) &&
            strcmp(rt->kind, "array") != 0)
            a->rvalue = n_binop("*", a->rvalue, n_int(lt->base->size));
    }
    if (is_unop(lv, "*") && is_binop(lv->expr, "+") && nk(lv->expr->left, NK_ID)) {
        Var *av = g_lookup(g, lv->expr->left->name);
        int ic = 0;
        if (av->ty && strcmp(av->ty->kind, "array") == 0 && strcmp(av->where, "mem") == 0 &&
            !cval(lv->expr->right, &ic)) {
            Type *ty = g_etype(g, lv);
            int sz = ty->size;
            Op rhs = g_expr(g, a->rvalue, sz, -1, sz == 1);
            int rr = -1, rb, r, es;
            Node *ie;
            Op ix;
            char rn[16];
            if (!kind_is(rhs, "reg") && !kind_is(rhs, "imm")) {
                rr = g_to_some_reg(g, rhs, sz, 0);
                rhs = op_reg(rr, sz);
            }
            if (kind_is(rhs, "reg")) busy_add(g, rhs.val);
            rb = g_alloc(g, 2, 0, 1);
            if (av->frame || (unsigned)av->addr > 0xFFFF)
                g_emitf(g, "mov r%d, #0x%05X", rb, av->addr & 0x1FFFF);
            else
                g_emitf(g, "mov r%d, #0x%04X", rb, av->addr & 0xFFFF);
            es = base_or_1(av->ty);
            ie = es == 1 ? lv->expr->right : n_binop("*", lv->expr->right, n_int(es));
            ix = g_expr(g, ie, 2, -1, 0);
            if (kind_is(ix, "reg") && ix.size < 2) ix = g_widen(g, ix, 2, -1);
            g_alu(g, "+", op_reg(rb, 2), ix, 2, 0);
            g_free(g, ix);
            r = g_alloc(g, sz, 0, 1);
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "%s %s, [r%d]", sz == 1 ? "movb" : "mov", rn, rb);
            g_alu(g, opn, op_reg(r, sz), rhs, sz, ty->sign);
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "%s [r%d], %s", sz == 1 ? "movb" : "mov", rb, rn);
            g_free(g, rhs);
            g_free(g, op_reg(r, sz));
            g_free(g, op_reg(rb, 2));
            g_clobber(g, r);
            g_clobber(g, rb);
            (void)rr;
            return -1;
        }
    }
    if (F.LCPIND && (!strcmp(opn, "+") || !strcmp(opn, "-")) &&
        (nk(lv, NK_ArrayRef) || is_unop(lv, "*"))) {
        Type *ty = g_etype(g, lv);
        if (ty && ty->size == 4 && strcmp(ty->kind, "int") == 0) {
            if (F.RTHELPER && cc_opt_far_long_helper() && is_unop(lv, "*") && nk(lv->expr, NK_Cast)) {
                Type *ct = g_etype(g, lv->expr);
                long long kv = 0;
                if (ct && ty_is_ptr(ct) && ct->is_huge && is_unop(lv->expr->expr, "&") &&
                    nk(lv->expr->expr->expr, NK_ID) && g_lcval(a->rvalue, &kv)) {
                    Var *tv = g_lookup(g, lv->expr->expr->expr->name);
                    if (tv && !strcmp(tv->where, "mem") && !tv->frame && !tv->has_page) {
                        int h = cc_opt_far_long_helper();
                        unsigned lo16 = (unsigned)(kv & 0xFFFF), hi16 = (unsigned)((kv >> 16) & 0xFFFF);
                        g_emitf(g, "mov r4, #0x%04X", (unsigned)tv->addr & 0xFFFF);
                        g_emitf(g, "mov r5, #0x0000");
                        g_emit(g, "mov [-r0], r4");
                        g_emit(g, "mov [-r0], r5");
                        g_emit(g, cc_helper_calls((h >> 16) & 0xFF, h & 0xFFFF));
                        g_emitf(g, "%s r10, %s", !strcmp(opn, "+") ? "add" : "sub",
                                lo16 <= 7 ? cc_strf("#%u", lo16) : cc_h16((int)lo16));
                        g_emitf(g, "%s r11, %s", !strcmp(opn, "+") ? "addc" : "subc",
                                hi16 <= 7 ? cc_strf("#%u", hi16) : cc_h16((int)hi16));
                        g_emit(g, "mov r5, [r0+]");
                        g_emit(g, "mov r4, [r0+]");
                        g_emit(g, cc_helper_calls((h >> 16) & 0xFF, (h + 0x0E) & 0xFFFF));
                        g_clobber(g, 4); g_clobber(g, 5); g_clobber(g, 10); g_clobber(g, 11);
                        cache_clear(g);
                        clr_flags(g);
                        return -1;
                    }
                }
            }
            Node *ae = nk(lv, NK_ArrayRef) ? n_binop("+", lv->name_n, lv->subscript) : lv->expr;
            Node *re = cast_u32_if(g, a->rvalue, 0);
            LVal x = g_lpair(g, re, -1);
            Op ad = g_addr_operand(g, ae);
            LVal y;
            char t1[80], t2[80];
            if (kind_is(ad, "ind") && ad.disp) {
                int ra = g_alloc(g, 2, bit_of(ad.val), 1);
                g_emitf(g, "mov r%d, r%d", ra, ad.val);
                emit_add_disp(g, ra, ad.disp);
                g_clobber(g, ra);
                g_free(g, ad);
                ad = op_ind(ra, 0, 2);
            } else if (!kind_is(ad, "ind")) {
                cc_raise("long compound through a pointer: address shape");
            }
            y = g_lalloc(g, -1);
            copy_txt(t1, sizeof t1, g_ind_text(g, ad));
            g_emitf(g, "mov r%d, %s", y.lo, t1);
            copy_txt(t2, sizeof t2, g_ind_text(g, op_ind(ad.val, 2, 2)));
            g_emitf(g, "mov r%d, %s", y.hi, t2);
            g_emitf(g, "%s r%d, r%d", !strcmp(opn, "+") ? "add" : "sub", y.lo, x.lo);
            g_emitf(g, "%s r%d, r%d", !strcmp(opn, "+") ? "addc" : "subc", y.hi, x.hi);
            copy_txt(t1, sizeof t1, g_ind_text(g, ad));
            g_emitf(g, "mov %s, r%d", t1, y.lo);
            copy_txt(t2, sizeof t2, g_ind_text(g, op_ind(ad.val, 2, 2)));
            g_emitf(g, "mov %s, r%d", t2, y.hi);
            g_lfree(g, x);
            if (y.lo >= 0 && y.lo < 16) busy_del(g, y.lo);
            if (y.hi >= 0 && y.hi < 16) busy_del(g, y.hi);
            g_free(g, ad);
            clr_flags(g);
            cache_drop_vars(g);
            return -1;
        }
    }
    if (nk(lv, NK_ArrayRef) || is_unop(lv, "*")) {
        Node *ae = nk(lv, NK_ArrayRef) ? n_binop("+", lv->name_n, lv->subscript) : lv->expr;
        Type *ty = g_etype(g, lv);
        int sz = ty->size;
        Var *gb = NULL;
        Op ad;
        int pre = -1, prew = 0;
        Node *rv = nk(a->rvalue, NK_Cast) ? a->rvalue->expr : a->rvalue;
        if (nk(lv, NK_ArrayRef) && nk(lv->name_n, NK_ID)) gb = g_lookup(g, lv->name_n->name);
        /* ADDIND: indirect word += word array member through a pointer indexed by a byte reg var:
         * compute RHS element address into r2 first, then LHS address, then add r, [r2] */
        if (F.ADDIND && sz == 2 && strcmp(opn, "+") == 0 && nk(rv, NK_ArrayRef) && !cval(rv->subscript, &pv_c) &&
            nk(rv->name_n, NK_Cast) && is_binop(rv->name_n->expr, "+") && nk(rv->subscript, NK_ID)) {
            Var *iv = g_lookup(g, rv->subscript->name);
            if (iv && strcmp(iv->where, "reg") == 0 && iv->ty && iv->ty->size == 1 && !busy_has(g, 2) && !reg_has(g, 2)) {
                Op rbase, ridx;
                int rb, ri;
                rbase = g_expr(g, rv->name_n, 2, 2, 0);
                rb = g_to_owned_reg(g, rbase, 2, 2, 0);
                busy_add(g, rb);
                ridx = g_expr(g, rv->subscript, 2, -1, 0);
                if (strcmp(ridx.kind, "reg") == 0 && ridx.size == 1) ridx = g_widen(g, ridx, 2, -1);
                ri = g_to_owned_reg(g, ridx, 2, -1, 0);
                g_emitf(g, "shl r%d, #1", ri);
                g_clobber(g, ri);
                g_emitf(g, "add r%d, r%d", rb, ri);
                g_clobber(g, rb);
                g_free(g, op_reg(ri, 2));
                /* Compute LHS address */
                ad = g_addr_operand(g, ae);
                if (F.CPDISP && kind_is(ad, "ind") && ad.disp && ad.seg == -1) {
                    int ra = g_alloc(g, 2, bit_of(ad.val), 1);
                    g_emitf(g, "mov r%d, r%d", ra, ad.val);
                    emit_add_disp(g, ra, ad.disp);
                    g_clobber(g, ra);
                    g_free(g, ad);
                    ad = op_ind(ra, 0, 2);
                }
                {
                    int r = g_alloc(g, 2, 0, 1);
                    char ind[80];
                    copy_txt(ind, sizeof ind, g_ind_text(g, ad));
                    g_emitf(g, "mov r%d, %s", r, ind);
                    g_emitf(g, "add r%d, [r%d]", r, rb);
                    g_emitf(g, "mov %s, r%d", ind, r);
                    g_clobber(g, r);
                    g->has_flags = 0;
                    g_free(g, op_reg(r, 2));
                    g_free(g, ad);
                    g_free(g, op_reg(rb, 2));
                    return -1;
                }
            }
        }
        /* RHSPRE: through a pointer kept in memory, a word operation's computed value comes first, then the
         * pointer is loaded for the read-modify-write */
        if (F.RHSPRE && sz == 2 && alu_mem_op(opn) && is_unop(lv, "*") && nk(lv->expr, NK_ID) &&
            nk(rv, NK_BinaryOp) && !cval(rv, &pv_c)) {
            Var *pv = g_lookup(g, lv->expr->name);
            if (pv && strcmp(pv->where, "mem") == 0 && !pv->frame && pv->ty && ty_is_ptr(pv->ty) &&
                !pv->ty->is_far && !pv->ty->is_huge) {
                Op po = g_expr(g, a->rvalue, 2, -1, 0);
                pre = g_to_some_reg(g, po, 2, 0);
                busy_add(g, pre);
                prew = 1;
            }
        }
        if (F.RHSPRE && F.PRELOAD_COMPOUND_INDIRECT_RHS && pre < 0 && sz == 2 && alu_mem_op(opn) &&
            (is_unop(lv, "*") || nk(lv, NK_ArrayRef))) {
            int ok = 0;
            Node *re = strip_casts(rv);
            if (is_unop(lv, "*")) {
                Node *le = strip_casts(lv->expr);
                Var *lvv = nk(le, NK_ID) ? g_lookup(g, le->name) : NULL;
                if ((nk(le, NK_StructRef) || is_unop(le, "*") || nk(le, NK_ArrayRef) || (lvv && strcmp(lvv->where, "mem") == 0)) &&
                    (nk(re, NK_UnaryOp) || nk(re, NK_StructRef) || is_unop(re, "*") || nk(re, NK_ArrayRef) || (nk(re, NK_BinaryOp) && !cval(re, &pv_c))))
                    ok = 1;
                else if (nk(lv->expr, NK_ID) && nk(rv, NK_BinaryOp) && !cval(rv, &pv_c)) {
                    Var *pv = g_lookup(g, lv->expr->name);
                    if (pv && strcmp(pv->where, "reg") == 0 && pv->ty && ty_is_ptr(pv->ty) && !pv->ty->is_far && !pv->ty->is_huge)
                        ok = 1;
                }
            } else if (nk(lv, NK_ArrayRef) && nk(lv->subscript, NK_Constant) &&
                       nk(re, NK_ArrayRef) && nk(re->subscript, NK_Constant) &&
                       g_etype(g, re)->size == 1) {
                ok = 1;
            }
            if (ok) {
                Op po = g_expr(g, a->rvalue, 2, -1, 0);
                if (kind_is(po, "reg") && po.size == 1) po = g_widen(g, po, 2, -1);
                pre = g_to_some_reg(g, po, 2, 0);
                busy_add(g, pre);
                prew = 1;
            }
        }
        /* RHSCALL: `*p op= f(...)` through a register pointer: the call's value comes first, then the read-modify-write */
        if (F.RHSCALL && pre < 0 && sz == 2 && alu_mem_op(opn) && is_unop(lv, "*") && nk(lv->expr, NK_ID) &&
            nk(rv, NK_FuncCall)) {
            Var *pv = g_lookup(g, lv->expr->name);
            if (pv && strcmp(pv->where, "reg") == 0 && pv->ty && ty_is_ptr(pv->ty) && !pv->ty->is_far &&
                !pv->ty->is_huge) {
                Op po = g_expr(g, a->rvalue, 2, -1, 0);
                pre = g_to_some_reg(g, po, 2, 0);
                busy_add(g, pre);
                prew = 1;
            }
        }
        /* RHSCALLM: any other read-modify-write through memory whose right side makes a real call: the call's
         * value is computed first, before the address and the `[m]` read, which would otherwise sit in scratch
         * registers across the call (`p->m += f(x)`: `calls f; mov r5, r7; add r5, #m; mov r2, [r5]; add r2, r4`) */
        if (F.RHSCALLM && pre < 0 && (sz == 1 || sz == 2) && alu_mem_op(opn) && real_call(a->rvalue)) {
            Op po = g_expr(g, a->rvalue, sz, -1, sz == 1);
            /* RHSCALLMW (wrong-code fix): a byte call value in a word operation is zero/sign-extended first (069 f_5640E
               0x5716A: calls 0x0D:0x029A; movbz r4, rl4; mov r5, #0xE284; ...; add r2, r4) */
            if (F.RHSCALLMW && sz == 2 && kind_is(po, "reg") && po.size == 1) po = g_widen(g, po, 2, -1);
            pre = g_to_some_reg(g, po, sz, 0);
            busy_add(g, pre);
            prew = sz == 2;
        }
        if (F.BASEFIRST && gb && strcmp(gb->where, "mem") == 0 && gb->ty && strcmp(gb->ty->kind, "array") == 0 &&
            !gb->has_page && !gb->frame && base_or_1(gb->ty) == 1 && gb->ty->base && gb->ty->base->size == 1 &&
            is_binop(lv->subscript, "*")) {
            int ck = 0, cok = cval(lv->subscript->right, &ck);
            if (cok && ck != 1 && ck != 2 && ck != 4 && ck != 8 && ck != 16) {
                int ra = g_alloc(g, 2, 0, 1);
                Op ix;
                int ri;
                g_emitf(g, "mov r%d, #0x%04X", ra, (unsigned)gb->addr);
                g_clobber(g, ra);
                busy_add(g, ra);
                ix = g_expr(g, lv->subscript, 2, -1, 0);
                if (kind_is(ix, "reg") && ix.size == 1) ix = g_widen(g, ix, 2, -1);
                ri = g_to_some_reg(g, ix, 2, 0);
                g_emitf(g, "add r%d, r%d", ra, ri);
                g_free(g, op_reg(ri, 2));
                ad = op_ind(ra, 0, 2);
            } else ad = g_addr_operand(g, ae);
        } else if (sz == 2 && nk(lv, NK_ArrayRef) && alu_mem_op(opn) && (pv_c = warrbase_addr(g, lv->name_n, lv->subscript)) >= 0) {
            ad = op_ind(pv_c, 0, 2);   /* WARRBASE */
        } else ad = g_addr_operand(g, ae);
        /* FRZMEM: a frame object has no ALU [Rw+#d] form; it is read and written as [r0+#d] through a register */
        if (F.FRZMEM && kind_is(ad, "mem") && ad.val >= 0x10000) ad = op_ind(0, ad.val - 0x10000, sz);
        if (kind_is(ad, "mem") && alu_mem_op(opn) && page_reg_of(ad) < 0) {
            Op rhs = g_expr(g, a->rvalue, sz, -1, sz == 1);
            int rr = g_to_some_reg(g, rhs, sz, 0);
            const char *mn = alu_mn(opn, sz == 1);
            char rn[16], nm[16];
            copy_txt(rn, sizeof rn, cc_rname(rr, sz));
            g_emitf(g, "%s [0x%04X], %s", mn, (unsigned)ad.val, rn);
            g_free(g, op_reg(rr, sz));
            snprintf(nm, sizeof nm, "@%04X", ad.val & 0xFFFF);
            drop_cache_name(g, nm);
            return -1;
        }
        if (F.HIBYTEPRE && sz == 1 && nk(rv, NK_ID) && kind_is(ad, "ind")) {
            Var *hv = map_get(&g->vars, rv->name);
            if (hv && (strcmp(hv->where, "reg") == 0 ||
                       (F.HOMEB8 && strcmp(hv->where, "home") == 0 && hv->has_reg && home_has(g, hv->reg) &&
                        hv->ty && hv->ty->size == 2)) && !byte_ok(hv->reg)) {
                pre = g_alloc(g, 2, bit_of(ad.val), 1);
                g_emitf(g, "mov r%d, r%d", pre, hv->reg);
                g_clobber(g, pre);
                busy_add(g, pre);
            }
        }
        if (F.WBPRE && pre < 0 && sz == 2 && kind_is(ad, "ind") && ad.disp && nk(rv, NK_ID) &&
            g_etype(g, rv)->size == 1 && strcmp(g_lookup(g, rv->name)->where, "reg") != 0 && alu_mem_op(opn)) {
            Op po = g_expr(g, rv, 1, -1, 1);
            int pr = g_to_some_reg(g, po, 1, 0);
            Op src = op_reg(pr, 1);
            Op pw;
            src.sign = g_etype(g, rv)->sign;
            pw = g_widen(g, src, 2, -1);
            pre = pw.val;
            busy_add(g, pre);
            prew = 1;
        }
        if (F.CPDISP && kind_is(ad, "ind") && ad.disp && ad.seg == -1) {
            Cache *cc = cache_get(g, ad.val);
            int ra;
            if (F.FRCPD && cc && strcmp(cc->kind, "var") == 0 && cache_how_is(cc, "ld") &&
                !reg_has(g, ad.val) &&
                (strs_has(&g->frame, cc->name) || strs_has(&g->ovf_homes, cc->name))) {
                ra = ad.val;
                busy_add(g, ra);
            } else {
                ra = g_alloc(g, 2, bit_of(ad.val), 1);
                g_emitf(g, "mov r%d, r%d", ra, ad.val);
            }
            emit_add_disp(g, ra, ad.disp);
            g_clobber(g, ra);
            g_free(g, ad);
            ad = op_ind(ra, 0, 2);
        }
        {
            int r = g_alloc(g, sz, 0, 1);
            char ind[80], rn[16];
            Op rhs;
            copy_txt(ind, sizeof ind, g_ind_text(g, ad));
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "%s %s, %s", sz == 1 ? "movb" : "mov", rn, ind);
            if (pre < 0) rhs = g_expr(g, a->rvalue, sz, -1, sz == 1);
            else {
                rhs = op_reg(pre, prew ? 2 : 1);
            }
            g_alu(g, opn, op_reg(r, sz), rhs, sz, ty->sign);
            g_free(g, rhs);
            copy_txt(ind, sizeof ind, g_ind_text(g, ad));
            copy_txt(rn, sizeof rn, cc_rname(r, sz));
            g_emitf(g, "%s %s, %s", sz == 1 ? "movb" : "mov", ind, rn);
            g_free(g, op_reg(r, sz));
            g_free(g, ad);
            if (F.CLEAR_CACHE_AFTER_COMPOUND_STORE) cache_clear(g);
            return -1;
        }
    }
    if (nk(lv, NK_ID)) {
        Var *v = g_lookup(g, lv->name);
        if (!v || !v->ty) cc_raise("assign to unknown");
        if (v->frame && v->ty->size == 4 && alu_mem_op(opn)) {
            Node *re = cast_u32_if(g, a->rvalue, 0);
            LVal x = g_lpair(g, re, -1);
            LVal y = g_lpair(g, lv, -1);
            const char *lo, *hi;
            long_mn(opn, &lo, &hi);
            g_emitf(g, "%s r%d, r%d", lo, y.lo, x.lo);
            g_emitf(g, "%s r%d, r%d", hi, y.hi, x.hi);
            g_emitf(g, "mov [0x%05X], r%d", v->addr & 0x1FFFF, y.lo);
            g_emitf(g, "mov [0x%05X], r%d", (v->addr + 2) & 0x1FFFF, y.hi);
            g_clobber(g, x.lo);
            g_clobber(g, x.hi);
            g_clobber(g, y.lo);
            g_clobber(g, y.hi);
            g_lfree(g, x);
            g_lfree(g, y);
            g_invalidate_var(g, v->name);
            return -1;
        }
        if (F.FRPACKB && strcmp(v->where, "mem") == 0 && v->frame && v->ty->size == 1 && alu_mem_op(opn)) {
            Op rhs = g_expr(g, a->rvalue, 1, -1, 1);
            int rr = g_to_some_reg(g, rhs, 1, 0);
            int lr;
            const char *mn = alu_mn(opn, 1);
            busy_add(g, rr);
            lr = g_alloc(g, 1, 0, 1);
            g_emitf(g, "movb %s, [0x%05X]", cc_rname(lr, 1), v->addr & 0x1FFFF);
            g_emitf(g, "%s %s, %s", mn, cc_rname(lr, 1), cc_rname(rr, 1));
            emit_slot(g, 1, v->addr, 1, cc_rname(lr, 1));
            g_clobber(g, lr);
            g_invalidate_var(g, v->name);
            g_setdesc(g, lr, v->name, 1, "ld", NULL);
            g_free(g, op_reg(lr, 1));
            g_free(g, op_reg(rr, 1));
            return -1;
        }
        if (v->frame) return assign_value(g, v, n_binop(opn, lv, a->rvalue));
        if (strcmp(v->where, "mem") == 0 && alu_mem_op(opn) && v->addr >= 0xFE00 && v->ty->size == 2) {
            int c = 0;
            if (cval(a->rvalue, &c)) {
                g_emitf(g, "%s 0x%04X, %s", alu_mn(opn, 0), v->addr & 0xFFFF, cc_h16(c));
                g_invalidate_var(g, v->name);
                return -1;
            }
        }
        if (F.LMEMOP && strcmp(v->where, "mem") == 0 && alu_mem_op(opn) && v->ty->size == 4 && !v->has_page &&
            v->addr < 0x10000) {
            /* LMEMOP: a long in memory combined with a value: the value in a pair, then the two words of memory
             * updated with the low and high operation */
            Node *re = cast_u32_if(g, a->rvalue, 0);
            LVal x = g_lpair(g, re, -1);
            const char *lo, *hi;
            long_mn(opn, &lo, &hi);
            g_emitf(g, "%s [0x%04X], r%d", lo, v->addr & 0xFFFF, x.lo);
            g_emitf(g, "%s [0x%04X], r%d", hi, (v->addr + 2) & 0xFFFF, x.hi);
            if (F.LHIMARK) {   /* the const-0 high word of a zero-extended right side: a protected "lhi" constant that a
                                  later store to memory does not reuse (stock writes ZEROS) */
                Cache *hc = cache_get(g, x.hi);
                if (hc && strcmp(hc->kind, "const") == 0 && hc->ival == 0) {
                    {
                        snprintf(hc->how, sizeof hc->how, "lhi");
                        hc->how_set = 1;
                        if (hc->nfields < 4) hc->nfields = 4;
                    }
                }
            }
            g_lfree(g, x);
            g_invalidate_var(g, v->name);
            return -1;
        }
        if (strcmp(v->where, "mem") == 0 && alu_mem_op(opn)) {
            Op rhs;
            int r;
            char rn[16];
            const char *mn;
            if (F.OPSELF) {
                int c = 0;
                if (cval(a->rvalue, &c)) g_invalidate_var(g, v->name);
            }
            if (F.VOLRRD && v->ty->is_vol) {
                int rr;
                for (rr = 0; rr < 16; rr++) {
                    Cache *cc;
                    if (!g->vol_of_on[rr] || g->vol_of_addr[rr] != v->addr || g->vol_of_line[rr] != g->nout)
                        continue;
                    cc = cache_get(g, rr);
                    if (cc && strcmp(cc->kind, "var") == 0 && strcmp(cc->name, "@vol") == 0)
                        cache_del(g, rr);
                }
            }
            rhs = g_expr(g, a->rvalue, v->ty->size, -1, v->ty->size == 1);
            if (F.RMWWIDEN && v->ty->size == 2 && strcmp(rhs.kind, "reg") == 0 && rhs.size == 1 && rhs.val < 8) {
                /* RMWWIDEN: a byte right side left in a byte register (an indexed byte load) is widened before the
                 * word `op [m], rN`; the high byte of rN is not known */
                g_emitf(g, "%s r%d, rl%d", rhs.sign ? "movbs" : "movbz", rhs.val, rhs.val);
                g_clobber(g, rhs.val);
                rhs.size = 2;
            }
            r = g_to_some_reg(g, rhs, v->ty->size, 0);
            mn = alu_mn(opn, v->ty->size == 1);
            copy_txt(rn, sizeof rn, cc_rname(r, v->ty->size));
            if (v->has_page) g_emitf(g, "extp #0x%03X, #1", v->page & 0x3FF);
            g_emitf(g, "%s [0x%04X], %s", mn, v->addr & 0xFFFF, rn);
            g_free(g, op_reg(r, v->ty->size));
            g_invalidate_var(g, v->name);
            return -1;
        }
        if (F.HUGEPADD && strcmp(v->where, "reg") == 0 && ty_is_ptr(v->ty) && v->ty->is_huge &&
            (!strcmp(opn, "+") || !strcmp(opn, "-"))) {
            int c = 0;
            if (cval(a->rvalue, &c)) {
                /* HUGEPADD: `p += k` / `p -= k` on a huge register pointer adds k times the element size to the
                 * offset word and the carry to the segment word */
                long long d = (long long)c * base_or_1(v->ty);
                unsigned lo16 = (unsigned)(d & 0xFFFF), hi16 = (unsigned)((d >> 16) & 0xFFFF);
                g_emitf(g, "%s r%d, %s", opn[0] == '+' ? "add" : "sub", v->reg,
                        lo16 <= 7 ? cc_strf("#%u", lo16) : cc_h16((int)lo16));
                g_emitf(g, "%s r%d, %s", opn[0] == '+' ? "addc" : "subc", v->reg + 1,
                        hi16 <= 7 ? cc_strf("#%u", hi16) : cc_h16((int)hi16));
                g_clobber(g, v->reg);
                g_clobber(g, v->reg + 1);
                clr_flags(g);
                return -1;
            }
        }
        /* LREGSH (wrong-code fix): `v >>= k` / `v <<= k` on a long register variable shifted only the low word.
         * An unsigned `>>= 1..15` is done in place (`mov rT, hi; shr lo, #k; shr hi, #k; shl rT, #16-k;
         * or lo, rT`, f_1904A 0x19096); any other long register shift is `v = v op k` */
        if (F.LREGSH && strcmp(v->where, "reg") == 0 && v->ty->size == 4 && !ty_is_ptr(v->ty) &&
            (!strcmp(opn, ">>") || !strcmp(opn, "<<"))) {
            int c = 0;
            if (!strcmp(opn, ">>") && !v->ty->sign && cval(a->rvalue, &c) && c > 0 && c < 16) {
                int t = g_alloc(g, 2, (1u << v->reg) | (1u << (v->reg + 1)), 1);
                g_emitf(g, "mov r%d, r%d", t, v->reg + 1);
                g_emitf(g, "shr r%d, #%d", v->reg, c);
                g_emitf(g, "shr r%d, #%d", v->reg + 1, c);
                g_emitf(g, "shl r%d, #%d", t, 16 - c);
                g_emitf(g, "or r%d, r%d", v->reg, t);
                g_free(g, op_reg(t, 2));
                g_clobber(g, t);
                g_clobber(g, v->reg);
                g_clobber(g, v->reg + 1);
                clr_flags(g);
                return -1;
            }
            if (F.SPECIALIZED_COMPOUND_LONG_OPS && !strcmp(opn, ">>") && !cval(a->rvalue, &c)) {
                unsigned av = (1u << v->reg) | (1u << (v->reg + 1));
                Op cop;
                int cr, tmp;
                if (F.LMDPROT && g->has_lmd && g->lmd_lo == 4 && g->lmd_stmt + 1 >= g->stmt_no)
                    av |= (1u << 4);
                cop = g_expr(g, a->rvalue, 2, -1, 0);
                cr = g_to_some_reg(g, cop, 2, av);
                tmp = g_alloc(g, 2, av | (1u << cr), 1);
                char *l_lt = g_newlab(g), *l_done = g_newlab(g);
                int is_s = v->ty->sign;
                g_emitf(g, "or r%d, r%d", cr, cr);
                g_emitf(g, "jmpr cc_EQ, %s", l_done);
                g_emitf(g, "cmp r%d, #0x0010", cr);
                g_emitf(g, "jmpr cc_ULT, %s", l_lt);
                g_emitf(g, "sub r%d, #0x0010", cr);
                g_emitf(g, "mov r%d, r%d", v->reg, v->reg + 1);
                g_emitf(g, "%s r%d, r%d", is_s ? "ashr" : "shr", v->reg, cr);
                if (is_s) g_emitf(g, "ashr r%d, #15", v->reg + 1);
                else g_emitf(g, "mov r%d, [0xFF1C]", v->reg + 1);
                g_emitf(g, "jmpr cc_UC, %s", l_done);
                g_soft_label(g, l_lt);
                g_emitf(g, "mov r%d, r%d", tmp, v->reg + 1);
                g_emitf(g, "shr r%d, r%d", v->reg, cr);
                g_emitf(g, "%s r%d, r%d", is_s ? "ashr" : "shr", v->reg + 1, cr);
                g_emitf(g, "neg r%d", cr);
                g_emitf(g, "add r%d, #0x0010", cr);
                g_emitf(g, "shl r%d, r%d", tmp, cr);
                g_emitf(g, "or r%d, r%d", v->reg, tmp);
                g_soft_label(g, l_done);
                g_free(g, op_reg(tmp, 2));
                g_free(g, op_reg(cr, 2));
                g_clobber(g, cr);
                g_clobber(g, tmp);
                g_clobber(g, v->reg);
                g_clobber(g, v->reg + 1);
                clr_flags(g);
                return -1;
            }
            (void)assign_value(g, v, n_binop(opn, lv, a->rvalue));
            return -1;
        }
        if (F.LREGK && strcmp(v->where, "reg") == 0 && v->ty->size == 4 && !ty_is_ptr(v->ty) &&
            (!strcmp(opn, "+") || !strcmp(opn, "-"))) {
            long long k = 0;
            int c = 0;
            if (cval(a->rvalue, &c)) {
                /* LREGK: `v += k` / `v -= k` on a long register variable is ADD/ADDC (SUB/SUBC) with the
                 * constant halves in place */
                unsigned lo16, hi16;
                k = c;
                lo16 = (unsigned)(k & 0xFFFF);
                hi16 = (unsigned)((k >> 16) & 0xFFFF);
                g_emitf(g, "%s r%d, %s", opn[0] == '+' ? "add" : "sub", v->reg, lo16 <= 7 ? cc_strf("#%u", lo16) : cc_h16((int)lo16));
                g_emitf(g, "%s r%d, %s", opn[0] == '+' ? "addc" : "subc", v->reg + 1, hi16 <= 7 ? cc_strf("#%u", hi16) : cc_h16((int)hi16));
                g_clobber(g, v->reg);
                g_clobber(g, v->reg + 1);
                clr_flags(g);
                return -1;
            }
            if (F.SPECIALIZED_COMPOUND_LONG_OPS && nk(a->rvalue, NK_ID)) {
                Var *rv = g_lookup(g, a->rvalue->name);
                if (rv && strcmp(rv->where, "mem") == 0 && !rv->frame && !rv->has_page &&
                    rv->ty && rv->ty->size == 4 && !ty_is_ptr(rv->ty)) {
                    g_emitf(g, "%s r%d, [0x%04X]", opn[0] == '+' ? "add" : "sub", v->reg, rv->addr & 0xFFFF);
                    g_emitf(g, "%s r%d, [0x%04X]", opn[0] == '+' ? "addc" : "subc", v->reg + 1, (rv->addr + 2) & 0xFFFF);
                    g_clobber(g, v->reg);
                    g_clobber(g, v->reg + 1);
                    clr_flags(g);
                    return -1;
                }
            }
        }
        if (F.HIBOP && strcmp(v->where, "reg") == 0 && v->ty->size == 1 && !byte_ok(v->reg) && alu_mem_op(opn)) {
            Op rhs = g_expr(g, a->rvalue, 1, -1, 1);
            int rr = -1, t;
            char left[32], right[64];
            const char *mn = alu_mn(opn, 1);
            if (!kind_is(rhs, "imm")) {
                rr = g_to_some_reg(g, rhs, 1, 0);
                busy_add(g, rr);
            }
            t = g_alloc(g, 1, 0, 1);
            g_emitf(g, "mov r%d, r%d", t, v->reg);
            g_clobber(g, t);
            copy_txt(left, sizeof left, cc_rname(t, 1));
            if (rr >= 0) copy_txt(right, sizeof right, cc_rname(rr, 1));
            else copy_txt(right, sizeof right, g_src_text(g, rhs, 1, 1, 0));
            g_emitf(g, "%s %s, %s", mn, left, right);
            g_emitf(g, "mov r%d, r%d", v->reg, t);
            g_clobber(g, v->reg);
            g_free(g, op_reg(t, 1));
            if (rr >= 0) g_free(g, op_reg(rr, 1));
            return -1;
        }
        if (strcmp(v->where, "reg") == 0) {
            binop_into(g, v, opn, a->rvalue);
            return -1;
        }
    }
    cc_raise("unsupported compound assignment");
    return -1;
}

void g_assign_to(Gen *g, Var *v, Node *rhs) { (void)assign_value(g, v, rhs); }

static int ty_hasword(const Type *t) {
    int i;
    if (!t) return 0;
    if (!strcmp(t->kind, "array")) return ty_hasword(t->base);
    if (!strcmp(t->kind, "struct")) {
        for (i = 0; i < t->nfields; i++)
            if (ty_hasword(t->fields[i].ty)) return 1;
        return 0;
    }
    return t->size >= 2;
}

/* STRUCTCPY: a structure assignment copies through two pointer registers with a counted loop:
 * destination, source, then the count (r2 when free) of bytes, or words for a structure with word members */
static int struct_copy(Gen *g, Node *a) {
    Type *t = g_etype(g, a->lvalue);
    int unit, n, rd, rs, rc;
    char *body, *test;
    if (!t || strcmp(t->kind, "struct") != 0) return 0;
    if (!F.STRUCTCPY) cc_raise("structure assignment (STRUCTCPY)");
    unit = ty_hasword(t) ? 2 : 1;
    n = t->size / unit;
    rd = g_to_some_reg(g, g_expr(g, is_unop(a->lvalue, "*") ? a->lvalue->expr : n_unary("&", a->lvalue), 2, -1, 0), 2, 0);
    busy_add(g, rd);
    rs = g_to_some_reg(g, g_expr(g, is_unop(a->rvalue, "*") ? a->rvalue->expr : n_unary("&", a->rvalue), 2, -1, 0), 2, 0);
    busy_add(g, rs);
    if (!busy_has(g, 2) && !reg_has(g, 2)) {
        rc = 2;
        busy_add(g, rc);
    } else {
        rc = g_alloc(g, 2, 0, 1);
    }
    body = g_newlab(g);
    test = g_newlab(g);
    if (n > 15) g_emitf(g, "mov r%d, #0x%04X", rc, n);
    else g_emitf(g, "mov r%d, #%d", rc, n);
    g_emitf(g, "jmpr cc_UC, %s", test);
    g_label(g, body);
    g_emitf(g, "%s [r%d], [r%d+]", unit == 1 ? "movb" : "mov", rd, rs);
    g_emitf(g, "add r%d, #%d", rd, unit);
    g_label(g, test);
    g_emitf(g, "cmpd1 r%d, #0", rc);
    g_emitf(g, "jmpr cc_NE, %s", body);
    g_clobber(g, rd);
    g_clobber(g, rs);
    g_clobber(g, rc);
    g_free(g, op_reg(rc, 2));
    g_free(g, op_reg(rs, 2));
    g_free(g, op_reg(rd, 2));
    cache_drop_vars(g);
    clr_flags(g);
    return 1;
}

int g_assignment(Gen *g, Node *a) {
    Node *lv;
    if (!a || !nk(a, NK_Assignment) || !a->op) cc_raise("assignment");
    lv = a->lvalue;
    if (!strcmp(a->op, "=") && (F.SFRMV || F.NEARFAR) && sfr_nearfar(g, a)) return -1;
    if (!strcmp(a->op, "=") && nk(a->rvalue, NK_FuncCall) && nk(a->rvalue->name_n, NK_ID) &&
        (!strcmp(a->rvalue->name_n->name, "_pof") || !strcmp(a->rvalue->name_n->name, "_pag"))) {
        pofpag(g, a);
        return -1;
    }
    if (!strcmp(a->op, "=") && struct_copy(g, a)) return -1;
    if (try_preinc(g, a)) return -1;
    if (F.PARMM && !strcmp(a->op, "=") && both_post_param(g, a->lvalue, a->rvalue)) return -1;
    if (try_scrloc(g, a)) return -1;
    if (try_postinc(g, a)) return -1;
    if (try_bittgl(g, a)) return -1;
    if (try_bitchain_asg(g, a)) return -1;
    if (try_bitopeq(g, a)) return -1;
    if (!strcmp(a->op, "=")) {
        if (nk(lv, NK_ID)) {
            char *nc = NULL;
            Node *volatile rv = g_or_prop(g, a->rvalue, &nc);
            volatile int ret = -1;
            volatile int raised = 0;
            Var *tv = g_lookup(g, lv->name);
            g->nocache_name = nc;
            g->store_mem_rhs = tv && strcmp(tv->where, "mem") == 0;
            CC_TRY(jf) { ret = assign_value(g, tv, (Node *)rv); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->store_mem_rhs = 0;
            g->nocache_name = NULL;
            if (raised) cc_reraise();
            return (int)ret;
        }
        if (is_unop(lv, "*")) {
            int raised = 0;
            if (F.INDCOPY && ind_copy(g, lv, a->rvalue)) return -1;
            if (deref_offset_mem(g, lv->expr, a->rvalue)) return -1;
            g->cur_deref = 1;
            if (F.NOLASTPARP) g->store_mem_rhs = 1;
            CC_TRY(jf) { store_indirect(g, lv->expr, a->rvalue); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->store_mem_rhs = 0;
            g->cur_deref = 0;
            if (raised) cc_reraise();
            return -1;
        }
        if (nk(lv, NK_ArrayRef)) {
            /* NOLASTPAR2: an element of a memory array at a constant index is a fixed address, so its value is
             * built like that of a memory variable (NOLASTPAR) */
            Var *av = nk(lv->name_n, NK_ID) ? g_lookup(g, lv->name_n->name) : NULL;
            int k = 0;
            volatile int raised = 0;
            if (F.NOLASTPAR2 && av && strcmp(av->where, "mem") == 0 && cval(lv->subscript, &k)) g->store_mem_rhs = 1;
            CC_TRY(jf) { store_indirect(g, n_binop("+", lv->name_n, lv->subscript), a->rvalue); }
            CC_CATCH(jf) { raised = 1; }
            CC_END;
            g->store_mem_rhs = 0;
            if (raised) cc_reraise();
            return -1;
        }
        cc_raise("unsupported lvalue");
    }
    return compound(g, a);
}

