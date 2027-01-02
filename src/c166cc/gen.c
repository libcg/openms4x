#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned gen_tick = 1;

static const char *lstrip(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}
static int starts(const char *s, const char *p) { return strncmp(s, p, strlen(p)) == 0; }
static int hex4(const char *s, int *out) {
    int v = 0, i;
    for (i = 0; i < 4; i++) {
        char c = s[i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else return 0;
        v = (v << 4) | d;
    }
    *out = v;
    return 1;
}

int busy_has(const Gen *g, int r) { return (g->busy & (1u << r)) != 0; }
void busy_add(Gen *g, int r) { g->busy = (uint16_t)(g->busy | (1u << r)); }
void busy_del(Gen *g, int r) { g->busy = (uint16_t)(g->busy & ~(1u << r)); }
int reg_has(const Gen *g, int r) { return (g->regvars & (1u << r)) != 0; }
void reg_add(Gen *g, int r) { g->regvars = (uint16_t)(g->regvars | (1u << r)); }
void reg_del(Gen *g, int r) { g->regvars = (uint16_t)(g->regvars & ~(1u << r)); }
int hold_has(const Gen *g, int r) { return (g->holds & (1u << r)) != 0; }
static void hold_add(Gen *g, int r) { g->holds = (uint16_t)(g->holds | (1u << r)); }
static void hold_clr(Gen *g) { g->holds = 0; }
int home_has(const Gen *g, int r) { return (g->home_live & (1u << r)) != 0; }
void home_del(Gen *g, int r) { g->home_live = (uint16_t)(g->home_live & ~(1u << r)); }
static void home_add(Gen *g, int r) { g->home_live = (uint16_t)(g->home_live | (1u << r)); }

static void clob_note(Gen *g, int r) {
    if (g->clob_n[r] != g->nout || g->cache[r].on) {
        g->clob_prev[r] = g->cache[r];
        g->clob_ord[r] = g->cache_ord[r];
        g->clob_n[r] = g->nout;
    }
}
Cache *cache_get(Gen *g, int r) {
    if (r < 0 || r > 15 || !g->cache[r].on) return NULL;
    return &g->cache[r];
}
void cache_del(Gen *g, int r) {
    if (r < 0 || r > 15) return;
    clob_note(g, r);
    g->cache[r].on = 0;
}
void cache_clear(Gen *g) {
    int r;
    for (r = 0; r < 16; r++) {
        g->cache[r].on = 0;
        g->cache_ord[r] = 0;
        g->alukx_on[r] = 0;
    }
}
void cache_put(Gen *g, int r, const Cache *c) {
    clob_note(g, r);
    g->cache[r] = *c;
    g->cache[r].on = 1;
    g->cache[r].genid = gen_tick++;
    g->cache_ord[r] = ++g->cache_seq;
}
static void cache_fill(Cache *c, const char *kind) {
    memset(c, 0, sizeof *c);
    c->on = 1;
    snprintf(c->kind, sizeof c->kind, "%s", kind);
}
void cache_put_const(Gen *g, int r, int val, int size, const char *how, int how_set, int tick) {
    Cache c;
    cache_fill(&c, "const");
    c.key_int = 1;
    c.ival = val & 0xFFFF;
    c.size = size;
    c.how_set = how_set && how;
    if (c.how_set) snprintf(c.how, sizeof c.how, "%s", how);
    c.tick = tick;
    c.nfields = 5;
    cache_put(g, r, &c);
}
void cache_put_var(Gen *g, int r, const char *name, int size, const char *how, const char *cls) {
    if (r >= 0 && r < 16) { Var *lv_ = g->globals ? map_get(g->globals, name) : NULL;
        if (lv_ && lv_->has_addr && !lv_->has_page && size == 2) { g->lastv_on[r] = 1; g->lastv_addr[r] = lv_->addr; } }
    Cache c;
    cache_fill(&c, "var");
    snprintf(c.name, sizeof c.name, "%s", name);
    c.size = size;
    c.how_set = how != NULL;
    if (how) snprintf(c.how, sizeof c.how, "%s", how);
    c.tick = g->tick;
    c.nfields = 6;
    c.cls_set = cls != NULL;
    if (cls) snprintf(c.cls, sizeof c.cls, "%s", cls);
    cache_put(g, r, &c);
}
void cache_put_rv8(Gen *g, int r, const char *name) {
    Cache c;
    cache_fill(&c, "rv8");
    snprintf(c.name, sizeof c.name, "%s", name);
    c.nfields = 2;
    cache_put(g, r, &c);
}
void cache_copy(Gen *g, int dst, int src) {
    Cache *c = cache_get(g, src);
    if (!c) { cache_del(g, dst); return; }
    cache_put(g, dst, c);
}
void cache_set_how(Gen *g, int r, const char *how) {
    Cache *c = cache_get(g, r);
    if (!c) return;
    c->how_set = how != NULL;
    if (how) snprintf(c->how, sizeof c->how, "%s", how);
}
void cache_add_extra(Gen *g, int r, int extra) {
    Cache *c = cache_get(g, r);
    if (!c) return;
    c->has6 = 1;
    c->extra = extra;
    if (c->nfields < 7) c->nfields = 7;
}
int cache_iter(Gen *g, int prev) {
    int prev_ord = prev < 0 ? 0 : g->cache_ord[prev];
    int r, best = -1, best_ord = 0;
    for (r = 0; r < 16; r++) {
        if (!g->cache[r].on || g->cache_ord[r] <= prev_ord) continue;
        if (best < 0 || g->cache_ord[r] < best_ord) {
            best = r;
            best_ord = g->cache_ord[r];
        }
    }
    return best;
}
unsigned ck_run(Gen *g);
int ck_holds_var(Gen *g, int r, const char *v);
void cache_drop_vars(Gen *g) {
    int prev_ord = 0;
    for (;;) {
        int r, best = -1, bo = 0;
        for (r = 0; r < 16; r++) {
            if (!g->cache[r].on || g->cache_ord[r] <= prev_ord) continue;
            if (best < 0 || g->cache_ord[r] < bo) { best = r; bo = g->cache_ord[r]; }
        }
        if (best < 0) break;
        prev_ord = bo;
        if (strcmp(g->cache[best].kind, "var") == 0 && g->cache[best].name[0] != '@') {
            /* COPYKEEP units: after a run of byte copies into a frame local, a byte scratch register that
             * still holds a byte variable loaded from memory keeps its cache entry (069 f_45D28 0x45E26) */
            Cache *kc = &g->cache[best];
            if (F.COPYKEEP && best >= 1 && best <= 5 && kc->size == 1 &&
                cache_how_is(kc, "ld") && !kc->key_int && ck_run(g) &&
                ck_holds_var(g, best, kc->name))
                continue;
            if (F.HOMEPTRC && !kc->key_int) {
                Var *hv = map_get(&g->vars, kc->name);
                if (hv && (strcmp(hv->where, "home") == 0 || hv->frame) && hv->ty && ty_is_ptr(hv->ty))
                    continue;
            }
            cache_del(g, best);
        }
    }
}
int cache_key_eq(const Cache *c, int key_int, int ival, const char *sval) {
    if (!c) return 0;
    if (key_int) return c->key_int && c->ival == ival;
    return !c->key_int && sval && strcmp(c->name, sval) == 0;
}
int cache_how_is(const Cache *c, const char *how) {
    if (!c || !c->how_set || !how) return 0;
    return strcmp(c->how, how) == 0;
}
static int alukx_is(Gen *g, int r, const Cache *c) {
    return c && g->alukx_on[r] && c->on && g->alukx_id[r] == c->genid;
}

void g_out_raw(Gen *g, const char *s) {
    if (g->nout >= g->out_cap) {
        g->out_cap = g->out_cap ? g->out_cap * 2 : 64;
        g->out = realloc(g->out, (size_t)g->out_cap * sizeof(char *));
        if (!g->out) cc_raise("out of memory");
    }
    g->out[g->nout++] = cc_strdup(s);
}
char *g_out_pop(Gen *g) {
    if (g->nout <= 0) return NULL;
    return g->out[--g->nout];
}
static char *rewrite_frame(const char *s) {
    char buf[1200];
    size_t o = 0;
    const char *p = s;
    if (!strstr(s, "[0x1")) return cc_strdup(s);
    while (*p) {
        int v;
        if (p[0] == '[' && starts(p, "[0x1") && hex4(p + 4, &v) && p[8] == ']') {
            char rep[32];
            int n = v == 0 ? snprintf(rep, sizeof rep, "[r0]") : snprintf(rep, sizeof rep, "[r0+#0x%04X]", v);
            if (o + (size_t)n >= sizeof buf) cc_raise("line too long");
            memcpy(buf + o, rep, (size_t)n);
            o += (size_t)n;
            p += 9;
        } else {
            if (o + 1 >= sizeof buf) cc_raise("line too long");
            buf[o++] = *p++;
        }
    }
    buf[o] = 0;
    return cc_strdup(buf);
}
static int mnem_reg(const char *s, int *reg) {
    const char *p = s;
    char mnem[24];
    int n = 0, r = 0;
    if (!isalpha((unsigned char)*p)) return 0;
    while ((isalnum((unsigned char)*p) || *p == '_') && n < 23) mnem[n++] = *p++;
    mnem[n] = 0;
    if (starts(mnem, "cmp")) return 0;
    if (*p != ' ' || p[1] != 'r') return 0;
    p += 2;
    if (*p == 'l' || *p == 'h') p++;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) r = r * 10 + (*p++ - '0');
    if (*p != ',') return 0;
    *reg = r;
    return 1;
}
static int parse_shl(const char *s, int *reg, int *sh) {
    const char *p = lstrip(s);
    int r = 0, k = 0;
    if (!starts(p, "shl r")) return 0;
    p += 5;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) r = r * 10 + (*p++ - '0');
    if (!starts(p, ", #")) return 0;
    p += 3;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) k = k * 10 + (*p++ - '0');
    if (*p) return 0;
    *reg = r;
    *sh = k;
    return 1;
}

void g_emit(Gen *g, const char *s) {
    char *text = rewrite_frame(s);
    int reg, a, b;
    if (F.STFL && g->has_flags && g->nout) {
        const char *p = text;
        /* movb [0xHHHH], rlN */
        if (starts(p, "movb [0x") && hex4(p + 8, &a) && starts(p + 12, "], rl") && isdigit((unsigned char)p[17])) {
            int rl = atoi(p + 17);
            const char *prev = lstrip(g->out[g->nout - 1]);
            char expect[32];
            snprintf(expect, sizeof expect, "subb rl%d, #", rl);
            if (rl == g->flags_reg && (starts(prev, expect) ||
                (snprintf(expect, sizeof expect, "addb rl%d, #", rl), starts(prev, expect))))
                g->has_flags = 0;
        }
    }
    if (F.EXTRBITJ && (starts(text, "jb 0xF1") || starts(text, "jnb 0xF1")) &&
        !(g->nout && starts(lstrip(g->out[g->nout - 1]), "extr"))) {
        /* EXTRBITJ: a bit jump on an extended SFR bit (0xF100-0xF1FF) needs `extr #1` (R5.13) */
        g_out_raw(g, cc_strdup("    extr #1"));
    }
    if (F.SHLMERGE && g->nout && parse_shl(text, &a, &b)) {
        int pr, ps;
        if (parse_shl(g->out[g->nout - 1], &pr, &ps) && pr == a && ps + b <= 15) {
            char line[64];
            snprintf(line, sizeof line, "    shl r%d, #%d", a, ps + b);
            g->out[g->nout - 1] = cc_strdup(line);
            g->last_emitted = cc_strdup(lstrip(line));
            return;
        }
    }
    if (F.EXTSMERGE && g->nout && starts(text, "exts r") && strstr(text, ", #1") && !strchr(text, ':')) {
        /* EXTSMERGE: an EXTS of the same segment register right after the instructions a previous EXTS covers
         * widens that one (exts rS, #2 over two reads through one huge pointer) */
        int sr = atoi(text + 6), k;
        for (k = 1; k <= 3 && k < g->nout; k++) {
            const char *pl = lstrip(g->out[g->nout - 1 - k]);
            int pr, pc, ok = 1, j;
            if (!(starts(pl, "exts r") && sscanf(pl + 6, "%d, #%d", &pr, &pc) == 2)) continue;
            if (pr != sr || pc != k) break;
            for (j = g->nout - k; j < g->nout; j++) {
                const char *il = g->out[j];
                char d1[8], d2[8], d3[8];
                const char *sp;
                if (!starts(il, "    ") || strchr(il, ':')) { ok = 0; break; }
                il = lstrip(il);
                if (il[0] == 'j' || starts(il, "call") || starts(il, "ret") || starts(il, "exts") || starts(il, "extp"))
                    { ok = 0; break; }
                sp = strchr(il, ' ');
                snprintf(d1, sizeof d1, "r%d,", sr);
                snprintf(d2, sizeof d2, "rl%d,", sr);
                snprintf(d3, sizeof d3, "rh%d,", sr);
                if (sp && (starts(sp + 1, d1) || starts(sp + 1, d2) || starts(sp + 1, d3))) { ok = 0; break; }
            }
            if (!ok) break;
            g->out[g->nout - 1 - k] = cc_strf("    exts r%d, #%d", sr, k + 1);
            return;
        }
    }
    g_out_raw(g, cc_strf("    %s", text));
    g->last_emitted = text;
    if ((F.ALUKX || F.ALUKXAGE) && g->nout) {
        const char *p = text;
        const char *ops[] = {"or ", "and ", "xor ", "add ", "sub ", NULL};
        int i;
        for (i = 0; ops[i]; i++)
            if (starts(p, ops[i])) {
                const char *q;
                int r = 0;
                p += strlen(ops[i]);
                /* word ALU into ext-RAM: mnemonic [0xHHHH], rN with HHHH in 8000-BFFF */
                if (starts(p, "[0x") && hex4(p + 3, &a) && (F.DPP3_EXTERNAL_RAM ? cc_layout_ext_ram(a) : (a >= 0x8000 && a < 0xC000)) &&
                    starts(p + 7, "], r")) {
                    q = p + 11;
                    if (isdigit((unsigned char)*q)) {
                        while (isdigit((unsigned char)*q)) r = r * 10 + (*q++ - '0');
                        if (*q == 0 && r < 16) {
                            Cache *c = cache_get(g, r);
                            if (c && strcmp(c->kind, "const") == 0 && c->size == 2 &&
                                !(F.EXCLUDE_SMALL_ALU_CONSTANTS && c->key_int && (c->ival & 0xFFFF) <= 15)) {
                                g->alukx_on[r] = 1;
                                g->alukx_id[r] = c->genid;
                            }
                        }
                    }
                }
                break;
            }
    }
    if (g->fnop && !starts(text, "extp #")) {
        g->fnop = 0;
        g_out_raw(g, "    nop");
    }
    if (F.BITKILL && (starts(text, "bset 0xFD") || starts(text, "bclr 0xFD"))) {
        int prev_ord = 0;
        for (;;) {
            int r, best = -1, bo = 0;
            for (r = 0; r < 16; r++) {
                if (!g->cache[r].on || g->cache_ord[r] <= prev_ord) continue;
                if (best < 0 || g->cache_ord[r] < bo) { best = r; bo = g->cache_ord[r]; }
            }
            if (best < 0) break;
            prev_ord = bo;
            {
                Cache *c = &g->cache[best];
                Var *gv;
                if (strcmp(c->kind, "var") == 0 && cache_how_is(c, "st") && c->size == 2 &&
                    map_has(g->globals, c->name) && (gv = map_get(g->globals, c->name)) &&
                    gv->has_addr && gv->addr >= 0xFD00 && gv->addr < 0xFE00) {
                    if (F.BITKILLNF) { g->has_bitkill = 1; g->bitkill_reg = best; }
                    cache_del(g, best);
                }
            }
        }
    }
    if (mnem_reg(text, &reg) && reg >= 0 && reg < 16)
        g->fshold[reg] = NULL;
}
void g_emitf(Gen *g, const char *fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    g_emit(g, buf);
}
void g_release_fshold(Gen *g) {
    int r;
    for (r = 0; r < 16; r++) g->fshold[r] = NULL;
}
void g_label(Gen *g, const char *l) {
    int i;
    g_release_fshold(g);
    g_out_raw(g, cc_strf("%s:", l));
    for (i = 0; i < g->ovf_homes.n; i++) {
        Var *v = map_get(&g->vars, g->ovf_homes.s[i]);
        if (v && v->has_reg) home_del(g, v->reg);
    }
    cache_clear(g);
    g->has_flags = 0;
}
char *g_newlab(Gen *g) {
    g->lab++;
    return cc_strf("_L%d", g->lab);
}

static int cond_jumps_from(Gen *g, int line) {
    int i, n = 0;
    if (line < 0) line = 0;
    for (i = line; i < g->nout; i++) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, "jmpa cc_") || starts(t, "jmpr cc_") || starts(t, "jb ") || starts(t, "jnb "))
            n++;
    }
    return n;
}
static int cmp_key_eq(Gen *g, int r, const Cache *c) {
    if (!g->cmpromx_on[r] || !c) return 0;
    if (c->key_int) return g->cmpromx_int[r] && g->cmpromx_ival[r] == c->ival;
    return !g->cmpromx_int[r] && strcmp(g->cmpromx_name[r], c->name) == 0;
}

/* --- Per-function last-use / last-read position tables (live_rd, live_ro). */
#define LIVE_INF 1000000
static void live_scan2(Gen *g, Node *e, int seq, int big, int rd) {
    NVec v;
    int i;
    (void)seq; (void)big;
    if (!e) return;
    nvec_init(&v);
    finder_collect(e, NK_ID, &v);
    for (i = 0; i < v.n; i++) {
        Node *id = v.p[i];
        int cur;
        if (!id || !id->name) continue;
        cur = map_int(&g->live_rd, id->name, -1);
        if (rd > cur) map_put_int(&g->live_rd, id->name, rd);
    }
    free(v.p);
}
/* live_rd: a branch condition outside loops reads at 2*seq+1, a statement at 2*seq, anything inside a loop LIVE_INF */
static int live_rd_loop;   /* depth of for/while/do bodies (a switch body is not a loop for live_rd) */
#define live_scan(g, e, seq, big) live_scan2((g), (e), (seq), (big), \
    live_rd_loop ? LIVE_INF : (cond_rd ? 2 * (seq) + 1 : 2 * (seq)))
/* BSTEND: live_ro is the last read of each name (an assignment's left side is not a read), in the same 2*seq(+1)
   positions as live_rd; ln_node/ln_seq record the statement position of every statement node of the body */
static Map live_ro; static int live_ro_init;
static void live_note(Node *s, int q);
static void live_note_tree(Node *s, int q);
static void ro_scan(Node *e, int rd) {
    if (!e) return;
    if (F.SCAN_ASSIGNMENT_NODE_FIELDS && nk(e, NK_Assignment)) {
        if (!(e->op && !strcmp(e->op, "=") && nk(e->lvalue, NK_ID)))
            ro_scan(e->lvalue, rd);
        ro_scan(e->rvalue, rd);
        return;
    }
    if (nk(e, NK_Assignment) && e->op && !strcmp(e->op, "=") && nk(e->left, NK_ID)) {
        ro_scan(e->right, rd);
        return;
    }
    if (nk(e, NK_ID) && e->name) {
        int cur = map_int(&live_ro, e->name, -1);
        if (rd > cur) map_put_int(&live_ro, e->name, rd);
    }
    ro_scan(e->left, rd); ro_scan(e->right, rd); ro_scan(e->expr, rd); ro_scan(e->cond, rd);
    ro_scan(e->subscript, rd); ro_scan(e->name_n, rd);
    { Node *c; for (c = e->args; c; c = c->next) ro_scan(c, rd); }
    { Node *c; for (c = e->exprs; c; c = c->next) ro_scan(c, rd); }
}
static int ro_walk(Node *s, int seq, int inloop) {
    Node *x;
    if (!s) return seq;
    switch (s->kind) {
    case NK_DeclList: for (x = s->decls; x; x = x->next) seq = ro_walk(x, seq, inloop); return seq;
    case NK_Compound: for (x = s->block; x; x = x->next) seq = ro_walk(x, seq, inloop); return seq;
    case NK_If: ro_scan(s->cond, inloop ? LIVE_INF : 2*seq+1); seq = ro_walk(s->iftrue, seq, inloop); seq = ro_walk(s->iffalse, seq, inloop); return seq;
    case NK_For: ro_scan(s->init, LIVE_INF); ro_scan(s->cond, LIVE_INF); ro_scan(s->next_for, LIVE_INF); return ro_walk(s->stmt, seq, 1);
    case NK_While: case NK_DoWhile: ro_scan(s->cond, LIVE_INF); return ro_walk(s->stmt, seq, 1);
    case NK_Switch:
        ro_scan(s->cond, inloop ? LIVE_INF : 2*seq+1);
        return ro_walk(s->stmt, seq, inloop);
    case NK_Case: case NK_Default:
        seq++;
        for (x = s->stmts; x; x = x->next) seq = ro_walk(x, seq, inloop);
        return seq;
    default:
        seq++;
        ro_scan(s, inloop ? LIVE_INF : 2*seq);
        return seq;
    }
}
static int live_walk(Gen *g, Node *s, int seq, int inloop) {
    Node *x;
    int cond_rd = 1;
    if (!s) return seq;
    switch (s->kind) {
    case NK_DeclList:
        for (x = s->decls; x; x = x->next) seq = live_walk(g, x, seq, inloop);
        return seq;
    case NK_Compound:
        for (x = s->block; x; x = x->next) seq = live_walk(g, x, seq, inloop);
        return seq;
    case NK_If:
        live_note(s, seq);
        live_scan(g, s->cond, seq, 1);
        seq = live_walk(g, s->iftrue, seq, inloop);
        seq = live_walk(g, s->iffalse, seq, inloop);
        return seq;
    case NK_For:
        live_scan2(g, s->init, seq, 1, LIVE_INF);
        live_scan2(g, s->cond, seq, 1, LIVE_INF);
        live_scan2(g, s->next_for, seq, 1, LIVE_INF);
        live_rd_loop++;
        seq = live_walk(g, s->stmt, seq, 1);
        live_rd_loop--;
        return seq;
    case NK_While:
    case NK_DoWhile:
        live_scan2(g, s->cond, seq, 1, LIVE_INF);
        live_rd_loop++;
        seq = live_walk(g, s->stmt, seq, 1);
        live_rd_loop--;
        return seq;
    case NK_Switch:
        live_note(s, seq);
        live_scan(g, s->cond, seq, 1);
        return live_walk(g, s->stmt, seq, inloop);
    case NK_Case:
    case NK_Default:
        seq++;
        live_note(s, seq);
        for (x = s->stmts; x; x = x->next) seq = live_walk(g, x, seq, inloop);
        return seq;
    default:
        seq++;
        live_note(s, seq);
        if (nk(s, NK_Case) || nk(s, NK_Default)) { Node *q; for (q = s->stmts; q; q = q->next) live_note_tree(q, seq); }
        cond_rd = 0;
        live_scan(g, s, seq, inloop);
        return seq;
    }
}
static Node *ln_node[8192]; static int ln_seq[8192]; static int ln_n;
Node *st_cur_node; int st_cur_cond;   /* the statement being generated; 1 while its if/switch condition is */
static void live_note_tree(Node *s, int q) {
    Node *c;
    if (!s) return;
    live_note(s, q);
    live_note_tree(s->iftrue, q); live_note_tree(s->iffalse, q); live_note_tree(s->stmt, q);
    for (c = s->block; c; c = c->next) live_note_tree(c, q);
}
static void live_note(Node *s, int q) { if (ln_n < 8192) { ln_node[ln_n] = s; ln_seq[ln_n] = q; ln_n++; } }
static int live_find(Node *e) {
    int i, best = -1, k, j0;
    NVec v;
    if (!e) return -1;
    for (j0 = ln_n - 1; j0 >= 0; j0--) if (ln_node[j0] == e) return ln_seq[j0];
    for (k = 0; k < 3; k++) {
        nvec_init(&v);
        if (k == 0) finder_collect(e, NK_ID, &v);
        else if (k == 1) finder_collect(e, NK_FuncCall, &v);
        else finder_collect(e, NK_Constant, &v);
        for (i = 0; i < v.n; i++) {
            int j;
            for (j = ln_n - 1; j >= 0; j--) if (ln_node[j] == v.p[i]) { if (ln_seq[j] > best) best = ln_seq[j]; break; }
        }
        free(v.p);
        if (best >= 0) return best;
    }
    return best;
}
static void live_build(Gen *g, Node *body) {
    map_clear(&g->live_rd);
    live_rd_loop = 0; ln_n = 0;
    g->live_ready = 0;
    if (!body) return;
    live_walk(g, body, 0, 0);
    if (!live_ro_init) { map_init(&live_ro); live_ro_init = 1; }
    map_clear(&live_ro);
    ro_walk(body, 0, 0);
    g->live_ready = 1;
}

/* PARCOPYNP: the line that last set register r is `mov rR, rP` with P the register of a parameter held in
 * R12-R15, and no label or jump lies between it and the end of the code so far */
static int parcopy_def(Gen *g, int r, int byte8) {
    int i, n;
    char a[8], b[8], c[8];
    snprintf(a, sizeof a, "r%d", r);
    snprintf(b, sizeof b, "rl%d", r);
    snprintf(c, sizeof c, "rh%d", r);
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 4; i--) {
        const char *t = g->out[i];
        char mn[16], d[16];
        int k = 0, src = -1, x;
        while (*t == ' ' || *t == '\t') t++;
        if (!*t || t[0] == ';') continue;
        if (t[strlen(t) - 1] == ':' || t[0] == 'j' || !strncmp(t, "call", 4) || !strncmp(t, "ret", 3)) return 0;
        n = 0;
        while (t[k] && t[k] != ' ' && n < 15) mn[n++] = t[k++];
        mn[n] = 0;
        while (t[k] == ' ') k++;
        n = 0;
        while (t[k] && t[k] != ',' && n < 15) d[n++] = t[k++];
        d[n] = 0;
        if (strcmp(d, a) && strcmp(d, b) && strcmp(d, c)) continue;
        if (strcmp(mn, "mov") || strcmp(d, a) || sscanf(t + k, ", r%d%n", &src, &x) != 1 || t[k + x]) return 0;
        if (byte8 ? (src < 8 || src > 9) : (src < 12 || src > 15)) return 0;
        {
            int j;
            for (j = 0; j < g->vars.n; j++) {
                Var *v = g->vars.vals[j];
                if (!v || strcmp(v->where, "reg") != 0 || v->reg != src) continue;
                if (byte8 ? (v->ty && v->ty->size == 1) : map_has(&g->params, g->vars.keys[j])) return 1;
            }
        }
        return 0;
    }
    return 0;
}

/* COPYKEEP units: byte registers that still hold a value, judged from the emitted code because the value
 * cache is dropped between statements.  A register holds a value while no later instruction writes it. */
static int ck_writes(const char *t, int r) {
    const char *sp = strchr(t, ' ');
    const char *d;
    size_t n;
    char rl[8], rh[8], rw[8];
    if (!sp) return 0;
    if (starts(t, "cmp") || starts(t, "push")) return 0;
    d = sp + 1;
    while (*d == ' ') d++;
    if (*d == '[') return 0;
    n = strcspn(d, ", ");
    snprintf(rl, sizeof rl, "rl%d", r);
    snprintf(rh, sizeof rh, "rh%d", r);
    snprintf(rw, sizeof rw, "r%d", r);
    return (n == strlen(rl) && !strncmp(d, rl, n)) || (n == strlen(rh) && !strncmp(d, rh, n)) ||
           (n == strlen(rw) && !strncmp(d, rw, n));
}
static int ck_held(Gen *g, int r) {
    int i;
    char ld[24];
    if (r < 1 || r > 5) return 0;
    snprintf(ld, sizeof ld, "movb rl%d, [", r);
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 80; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, ld)) return 1;
        if (t[0] == 0x5f) return 0;   /* a label: earlier blocks do not count */
        if (ck_writes(t, r)) return 0;
        if (starts(t, "rets") || starts(t, "calls")) return 0;
    }
    return 0;
}
/* register loaded by the byte copy that ends at line j (movb rlX, src ; movb dst, rlX), or -1 */
static int ck_copy_reg(Gen *g, int j) {
    const char *st, *ld, *sp;
    int r;
    char src[16];
    if (j < 1) return -1;
    st = lstrip(g->out[j]);
    ld = lstrip(g->out[j - 1]);
    if (!starts(st, "movb [r0")) return -1;
    sp = strrchr(st, ',');
    if (!sp) return -1;
    sp++;
    while (*sp == ' ') sp++;
    if (sp[0] != 'r' || sp[1] != 'l' || sp[2] < '1' || sp[2] > '5' || sp[3]) return -1;
    r = sp[2] - '0';
    snprintf(src, sizeof src, "movb rl%d, ", r);
    if (!starts(ld, src)) return -1;
    return r;
}
/* COPYKEEP: mask of byte scratch registers used by the run of byte copies that directly precedes this point */
unsigned ck_run(Gen *g) {
    unsigned m = 0;
    int j = g->nout - 1, r;
    while (j >= 0) {
        const char *t = lstrip(g->out[j]);
        if (starts(t, "movb [r0") && strchr(t, '[') != strrchr(t, '[') && strrchr(t, ',') && strchr(strrchr(t, ','), '[')) {
            j--;
            continue;
        }
        r = ck_copy_reg(g, j);
        if (r < 0) break;
        m |= 1u << r;
        j -= 2;
    }
    return m;
}

/* COPYKEEP: register r was loaded with the byte variable v, and nothing since wrote r or stored to v */
int ck_holds_var(Gen *g, int r, const char *v) {
    Var *gv = map_get(g->globals, v);
    char ld[24], st[24];
    int i;
    if (!gv || !gv->has_addr) return 0;
    snprintf(ld, sizeof ld, "movb rl%d, [0x%04X]", r, (unsigned)(gv->addr & 0xFFFF));
    snprintf(st, sizeof st, "[0x%04X], ", (unsigned)(gv->addr & 0xFFFF));
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 80; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, ld)) return 1;
        if (t[0] == '_') return 0;
        if (ck_writes(t, r)) return 0;
        if (strstr(t, st) && starts(t, "mov")) return 0;
        if (starts(t, "rets") || starts(t, "calls")) return 0;
    }
    return 0;
}

/* ZEROKEEP units: a scratch register that holds 0, judged from the emitted code */
int zk_zero_reg(Gen *g) {
    static const int ord[5] = {4, 5, 3, 2, 1};
    int k, i, r;
    for (k = 0; k < 5; k++) {
        char w1[24], w2[24], w3[24];
        int found = 0;
        r = ord[k];
        if (busy_has(g, r)) continue;
        {
            Cache *c = cache_get(g, r);
            if (!c || strcmp(c->kind, "var") != 0 || c->key_int || strcmp(c->name, "@idx") != 0) continue;
        }
        snprintf(w1, sizeof w1, "mov r%d, #0", r);
        snprintf(w2, sizeof w2, "movb rl%d, #0", r);
        snprintf(w3, sizeof w3, "mov r%d, ZEROS", r);
        for (i = g->nout - 1; i >= 0 && i >= g->nout - 40; i--) {
            const char *t = lstrip(g->out[i]);
            if ((!strcmp(t, w1) || !strcmp(t, w2) || !strcmp(t, w3))) { found = 1; break; }
            if (t[0] == '_') break;
            if (ck_writes(t, r)) break;
            if (starts(t, "rets") || starts(t, "calls")) break;
        }
        if (found) return r;
    }
    return -1;
}

int g_protected(Gen *g, int r, int size) {
    Cache *c = cache_get(g, r);
    /* LHIMARK: the "lhi" zero high word of a 32-bit memory operation stays out of word allocation */
    if (F.LHIMARK && c && size == 2 && strcmp(c->kind, "const") == 0 && c->how_set && !strcmp(c->how, "lhi")) return 1;
    if (F.LMULBCACHE && c && size == 2 && strcmp(c->kind, "var") == 0 && cache_how_is(c, "lmul")) return 1;
    if (F.PTRSTKEEP && c && (size == 2 || (F.PROTECT_FAR_AND_VOLATILE_CACHES && !strcmp(c->name, "@fhi"))) && strcmp(c->kind, "var") == 0 && cache_how_is(c, "pst")) return 1;
    if (F.PROTECT_FAR_AND_VOLATILE_CACHES && c && size == 2 && strcmp(c->kind, "var") == 0 && !strcmp(c->name, "@vol") && g->vol_of_on[r] && g->vol_of_addr[r] >= 0xC000 && g->vol_of_addr[r] < 0xE000) return 1;
    if (F.PROTECT_FAR_AND_VOLATILE_CACHES && c && size == 2 && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && !strncmp(c->name, "@f", 2)) return 1;
    /* CACHEPREF: a word temporary passes over a register holding a cached constant during ptr-ptr
     * subtraction, or a non-volatile 16-bit variable loaded from memory that is read again later
     * (except immediately after a var == 0 test where the fall-through value is known zero) */
    if (F.CACHEPREF && c && size == 2 && !g->has_req_class) {
        if (g->in_ptrdiff && strcmp(c->kind, "const") == 0) return 1;
        if (strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && !c->key_int && c->size == 2) {
            Var *gv = map_get(g->globals, c->name);
            if (!gv) gv = map_get(&g->vars, c->name);
            if (gv && gv->ty && gv->ty->size == 2 && !gv->ty->is_vol) {
                int xram = gv->has_addr && gv->addr >= 0xE000 && gv->addr < 0xE800;
                int ra = g_read_after(g, c->name);
                if (!ra && xram && g->live_ready && map_int(&g->live_rd, c->name, -1) > 2 * g->stmt_no + 1 &&
                    g->nout >= 2 && starts(lstrip(g->out[g->nout - 2]), "jmpr cc_NE, "))
                    ra = 1;
                if (ra) {
                    int eqz = 0;
                    if (g->nout >= 2 && starts(lstrip(g->out[g->nout - 1]), "jmpr cc_NE, ")) {
                        char pat[24];
                        snprintf(pat, sizeof pat, "mov r%d, [", r);
                        if (starts(lstrip(g->out[g->nout - 2]), pat) &&
                            !(xram && !(g->nout >= 3 && strchr(g->out[g->nout - 3], ':'))))
                            eqz = 1;
                    }
                    if (!eqz) return 1;
                }
            }
        }
    }
    /* BYTEKEEP: a byte temporary passes over a register that still holds a non-volatile byte variable
     * loaded from memory while an empty one is free, when it is read again later, compared with an immediate,
     * stored directly to memory, or copied in straight-line code (not call-result stores or ternary ROM loads) */
    if (F.BYTEKEEP && c && size == 1 && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") &&
        !c->key_int && c->size == 1 && !g->st_call[r]) {
        Var *gv = map_get(g->globals, c->name);
        if (gv && gv->ty && gv->ty->size == 1 && !gv->ty->is_vol &&
            !(st_cur_cond && g->has_req_op && !strcmp(g->req_op.kind, "mem") && g->req_op.val < 0x4000)) {
            int keep = g_read_after(g, c->name);
            if (!keep) {
                char pat_cmp[24], pat_rl[16], pat_r[16];
                int i_, saw_jmp = 0;
                snprintf(pat_cmp, sizeof pat_cmp, "cmpb rl%d, #", r);
                snprintf(pat_rl, sizeof pat_rl, "rl%d", r);
                snprintf(pat_r, sizeof pat_r, ", r%d", r);
                for (i_ = g->nout - 1; i_ >= 0 && i_ >= g->nout - 16; i_--) {
                    const char *t_ = lstrip(g->out[i_]);
                    if (strchr(t_, ':') || starts(t_, "call")) break;
                    if (starts(t_, pat_cmp)) { keep = 1; break; }
                    if (starts(t_, "movb [0x") && strstr(t_, pat_rl)) { keep = 1; break; }
                    if (t_[0] == 'j') { saw_jmp = 1; continue; }
                    if (!saw_jmp && starts(t_, "mov r") && strstr(t_, pat_r)) { keep = 1; break; }
                }
            }
            if (keep) return 1;
        }
    }
    if (size == 2 && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && !c->key_int && c->size == 2 && g->nout > 0) {
        const char *lt_ = lstrip(g->out[g->nout - 1]);
        char pp_[16];
        snprintf(pp_, sizeof pp_, ", r%d", r);
        if (starts(lt_, "prior ") && strstr(lt_, pp_)) return 1;
    }
    if (F.ALUKX && c && size == 2 && r != SCRATCH[0] && alukx_is(g, r, c) &&
        !(F.RELEASE_R2_FOR_BYTE_OPERANDS && r == 2 && g->has_req_op && g->req_op.size == 1))
        return 1;
    if (c && c->nfields > 5 && c->cls_set && strcmp(c->cls, "const") == 0 &&
        g->has_req_class && strcmp(g->req_class, "rom") == 0 && F.R12B &&
        (c->size == 2 || !F.R12B_W)) {
        int block = 0;
        if (F.EXTKROM && !c->key_int) {
            Var *gv = map_get(g->globals, c->name);
            if (gv && gv->has_addr && (F.DPP3_EXTERNAL_RAM ? cc_layout_ext_ram(gv->addr) : ((gv->addr >= 0x8000 && gv->addr < 0xC000) || (gv->addr >= 0xE000 && gv->addr < 0xE800 && g->live_ready && map_int(&g->live_rd, c->name, -1) > 2 * g->stmt_no + 1)))) block = 1;
        }
        if (!block) return 0;
    }
    if (F.PTRLD && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && c->size == size && size == 2 &&
        !c->key_int) {
        Var *gv = map_get(g->globals, c->name);
        if (gv && gv->ty && ty_is_ptr(gv->ty)) return 1;
        if (F.PTRKEEP && (strstr(c->name, "#plo") || strstr(c->name, "#phi"))) return 1;
    }
    if (F.HOMEPW && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && c->size == size && size == 2 &&
        !c->key_int && strs_has(&g->ovf_homes, c->name)) {
        Var *v = map_get(&g->vars, c->name);
        if (v && v->ty && ty_is_ptr(v->ty)) return 1;
    }
    if (c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && c->size == size && g->has_req_class &&
        (!strcmp(g->req_class, "const") || !strcmp(g->req_class, "rom")))
        return 1;
    if (F.KCMPLD && size == 1 && c && strcmp(c->kind, "var") == 0 && c->size == 1 && cache_how_is(c, "ld") &&
        !g->has_req_class && !c->key_int && g_kcmped(g, r, c->name))
        return 1;
    /* KCMPLDW: a word variable loaded and compared with an immediate, followed only by conditional jumps, keeps its
     * register against the next load of a variable */
    if (F.KCMPLDW && size == 2 && c && strcmp(c->kind, "var") == 0 && c->size == 2 && cache_how_is(c, "ld") &&
        !g->has_req_class && !c->key_int && g->live_ready &&
        (F.KCMPALL || map_int(&g->live_rd, c->name, -1) > 2 * g->stmt_no + 1) && g_kcmpedw(g, r, c->name))
        return 1;
    /* KCMPANY (scoped pragma): a word variable loaded and compared with an immediate keeps its register
     * against later loads until a label, beyond the 4-line window of KCMPLDW */
    if (F.KCMPANY && !g->has_req_class && size == 2 && c && strcmp(c->kind, "var") == 0 && c->size == 2 && (cache_how_is(c, "ld") || (cache_how_is(c, "st") && g->cmpz_on[r])) && !c->key_int) {
        int i_; char pat_[32];
        snprintf(pat_, sizeof pat_, "cmp r%d, #", r);
        for (i_ = g->nout - 1; i_ >= 0; i_--) { const char *t_ = lstrip(g->out[i_]); if (starts(t_, pat_)) return 1; if (strchr(t_, ':')) break; }
    }
    if (F.FRPROT && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "ld") && g->has_req_class &&
        strcmp(g->req_class, "frame") == 0 && g->has_frame_names && !c->key_int &&
        map_has(&g->frame_names, c->name) && !(F.FRPW && c->size != size))
        return 1;
    if (F.VOLWNP && c && !c->key_int && strcmp(c->name, "@vol") == 0 && c->size == size && size == 2 &&
        ( (g->has_req_class && !strcmp(g->req_class, "const")) ||
          (F.VOLWNP2 && g->has_req_op && strcmp(g->req_op.kind, "mem") == 0 &&
           g->req_op.val >= 0x8000 && g->req_op.val < 0xC000) ) &&
        g->vol_of_on[r] && g->vol_of_addr[r] >= 0x8000 && g->vol_of_addr[r] < 0xC000)
        return 0;
    /* CMPROMX: XRAM word compared with ROM (<,>,<=,>=) does not keep the register against
     * an ext-RAM absolute load, an immediate (#K / req_class const), or an indexed load ([Rn]/[Rn+#d]).
     * Absolute ROM/XRAM loads and other bare allocs still keep it (matched f_1D2D8, f_13162). */
    if (F.CMPROMX && c && cmp_key_eq(g, r, c)) {
        if (g->has_req_op && strcmp(g->req_op.kind, "mem") == 0 &&
            g->req_op.val >= 0x8000 && g->req_op.val < 0xC000)
            return 0;
        if (!F.PROTECT_CACHES_FOR_CONST_AND_INDIRECT && g->has_req_class && !strcmp(g->req_class, "const") &&
            !(cache_how_is(c, "st") && st_cur_node && nk(st_cur_node, NK_Assignment) && st_cur_node->op && !strcmp(st_cur_node->op, "=")))
            return 0;
        if (g->has_req_op && strcmp(g->req_op.kind, "ind") == 0 && !(F.PROTECT_CACHES_FOR_CONST_AND_INDIRECT && (size == 2 || (st_cur_node && nk(st_cur_node, NK_Assignment) && st_cur_node->op && !strcmp(st_cur_node->op, "=")))))
            return 0;
    }
    if ((F.CMPZD2 || F.WIDNP) && g->cmpz_on[r] && c &&
        ((c->key_int && 0) || (!c->key_int && strcmp(c->name, g->cmpz_name[r]) == 0))) {
        int thr = g->cmpz_has_n[r] ? g->cmpz_n[r] : 1;
        if (cond_jumps_from(g, g->cmpz_line[r]) > thr && !(F.CZNOREQ && !g->has_req_op && !g->has_req_class)) return 0;
    }
    if (F.VOLRRD && c && !c->key_int && strcmp(c->name, "@vol") == 0 && c->size == size &&
        g->has_req_op && strcmp(g->req_op.kind, "mem") == 0 && g->vol_of_on[r] &&
        g->vol_of_addr[r] == g->req_op.val && g->vol_of_line[r] == g->nout)
        return 0;
    if (c && !c->key_int && strcmp(c->name, "@vol") == 0 && F.VOL_BR &&
        !(F.VOLBRD && g->vol_of_on[r] && g->vol_of_addr[r] >= 0x8000 && g->vol_of_addr[r] < 0xC000)) {
        int from = g->vol_at_on[r] ? g->vol_at[r] : g->nout;
        if (cond_jumps_from(g, from)) return 0;
    }
    /* SYMADDRK: a register holding the address of an internal-RAM object is kept like a variable */
    if (F.SYMADDRK && c && c->key_int && strcmp(c->kind, "const") == 0 && c->size == size && size == 2) {
        int k;
        for (k = 0; k < g->nsymk; k++) if (g->symk[k] == (c->ival & 0xFFFF)) return 1;
    }
    /* PARCOPYNP: a byte stored from a scratch copy of a parameter register is not kept for the stored variable */
    if (F.PARCOPYNP && c && !c->key_int && strcmp(c->kind, "var") == 0 && c->how_set && !strcmp(c->how, "st") &&
        c->size == 1 && parcopy_def(g, r, 0))
        return 0;
    /* REGCOPYV: a byte stored to a volatile in memory from a scratch copy of a byte register variable in R8/R9 is not
     * kept for it against the copy of the same variable for its complement (`vol2 = ~v`, the mirror store) */
    if (g->regcopyv && size == 1 && c && !c->key_int && strcmp(c->name, "@vol") == 0 && c->how_set &&
        !strcmp(c->how, "st") && c->size == 1 && g->vol_of_on[r] && g->vol_of_addr[r] < 0xE000 &&
        parcopy_def(g, r, 1))
        return 0;
    /* VOLONE: only the latest value stored to a volatile variable is kept */
    if (F.VOLONE && c && !c->key_int && strcmp(c->name, "@vol") == 0 && c->how_set && !strcmp(c->how, "st") &&
        g->vol_of_on[r]) {
        int rr;
        for (rr = 0; rr < 16; rr++) {
            Cache *c2;
            if (rr == r || !g->vol_of_on[rr] || g->vol_of_line[rr] <= g->vol_of_line[r]) continue;
            c2 = cache_get(g, rr);
            if (c2 && !c2->key_int && strcmp(c2->name, "@vol") == 0 && c2->how_set && !strcmp(c2->how, "st"))
                return 0;
        }
    }
    /* VOLSTNP: a value stored to an SFR is not kept for it */
    if (F.VOLSTNP && c && !c->key_int && strcmp(c->name, "@vol") == 0 && c->how_set && !strcmp(c->how, "st") &&
        g->vol_of_on[r] && ((g->vol_of_addr[r] >= 0xF000 && g->vol_of_addr[r] < 0xF200) ||
                            (g->vol_of_addr[r] >= 0xFE00 && g->vol_of_addr[r] <= 0xFFFF)))
        return 0;
    if (g->st_call[r] && size == 2 && c && strcmp(c->kind, "var") == 0 && cache_how_is(c, "st") && c->size == 2 && !c->key_int && g->has_req_op && !strcmp(g->req_op.kind, "mem")) {
        Var *gv_ = map_get(g->globals, c->name);
        if (gv_ && gv_->has_addr && (gv_->addr & ~1) == (g->req_op.val & ~1)) return 0;
    }
    /* BSTEND: a byte variable stored straight from a call result stops protecting its register after the statement
       (or the if/switch condition) that stored it, when the variable is not read again in the function */
    if (F.BSTEND && g->st_call[r] && size == 1 && c && strcmp(c->kind, "var") == 0 && c->how_set && !strcmp(c->how, "st") &&
        c->size == 1 && g->st_gid[r] == c->genid && st_cur_cond && live_find(st_cur_node) > g->st_lseq[r] && g->live_ready &&
        map_int(&live_ro, c->name, -1) < 0)
        return 0;
    return c && strcmp(c->kind, "var") == 0 && c->how_set &&
           (!strcmp(c->how, "st") || !strcmp(c->how, "rom")) && c->size == size;
}

static int in_names(const char *const *a, int n, const char *s) {
    int i;
    for (i = 0; i < n; i++) if (!strcmp(a[i], s)) return 1;
    return 0;
}
static int in_list(const int *a, int n, int r) {
    int i;
    for (i = 0; i < n; i++) if (a[i] == r) return 1;
    return 0;
}
static int name_half(const char *s) {
    size_t n;
    if (!s) return 0;
    n = strlen(s);
    return (n >= 3 && strcmp(s + n - 3, ".lo") == 0) || (n >= 3 && strcmp(s + n - 3, ".hi") == 0);
}

int g_read_after(Gen *g, const char *name) {
    return !g->live_ready || map_int(&live_ro, name, -1) > 2 * live_find(st_cur_node);
}
int g_alloc(Gen *g, int size, unsigned avoid, int protect) {
    const int *order = size == 1 ? SCRATCH_B : SCRATCH;
    int norder = size == 1 ? SCRATCH_B_N : SCRATCH_N;
    int free_r[8], nf = 0, unprot[8], nu = 0, i, r;
    for (i = 0; i < norder; i++) {
        r = order[i];
        if (busy_has(g, r)) continue;
        if (avoid & (1u << r)) continue;
        if (size == 2 && g->fshold[r]) continue;
        free_r[nf++] = r;
    }
    if (!nf) cc_raise("out of scratch registers");
    r = free_r[0];
    /* RELOADPREF (scoped pragma): a word loaded from memory right after that memory was stored from a
     * register goes back into the register that last held that variable, when it is free */
    if (F.RELOADPREF && size == 2 && g->has_req_op && strcmp(g->req_op.kind, "mem") == 0) {
        if (g->nout > 0 && strstr(lstrip(g->out[g->nout-1]), cc_strf(" [0x%04X]", (unsigned)g->req_op.val & 0xFFFF)) && starts(lstrip(g->out[g->nout-1]), "mov [")) {
            for (i = 0; i < nf; i++) {
                int q = free_r[i];
                if (g->lastv_on[q] && g->lastv_addr[q] == (g->req_op.val & 0xFFFF) && !g_protected(g, q, size)) { r = q; break; }
            }
            if (r != free_r[0]) return r;
        }
    }
    if (protect) {
        for (i = 0; i < nf; i++)
            if (!g_protected(g, free_r[i], size)) unprot[nu++] = free_r[i];
        if (F.ANDLD && size == 1 && g->andr) {
            int w = 0;
            for (i = 0; i < nu; i++) {
                Cache *c = cache_get(g, unprot[i]);
                if (c && strcmp(c->kind, "var") == 0 && c->size == 1 && cache_how_is(c, "ld")) continue;
                unprot[w++] = unprot[i];
            }
            nu = w;
        }
        if ((F.ANDLDW && size == 2 && g->andr) ||
            (F.ORLDW && size == 2 && g->andr && !g->andw) ||
            (F.ANDLDD && size == 2 && g->andw && g->has_req_op && strcmp(g->req_op.kind, "mem") == 0 &&
             g->req_op.val >= 0x8000 && g->req_op.val < 0xC000)) {
            int w = 0;
            for (i = 0; i < nu; i++) {
                Cache *c = cache_get(g, unprot[i]);
                if (c && strcmp(c->kind, "var") == 0 && c->size == 2 && cache_how_is(c, "ld") && g_cmped(g, unprot[i]))
                    continue;
                unprot[w++] = unprot[i];
            }
            nu = w;
        }
        if (F.CONSTB && size == 1) {
            int w = 0;
            for (i = 0; i < nu; i++) {
                Cache *c = cache_get(g, unprot[i]);
                if (unprot[i] != order[0] && c && strcmp(c->kind, "const") == 0 && c->size == 1) continue;
                unprot[w++] = unprot[i];
            }
            nu = w;
        }
        if (F.DIVK && g->has_div_k && ((g->stmt_no == g->div_k_stmt + 1 && stmt_divs_has(g, g->div_k_v)) || (F.DIVMPROT && size == 2 && g->div_k_r == 5 && g->stmt_no >= g->div_k_stmt && g->stmt_no <= g->div_k_stmt + 2))) {
            Cache *c = cache_get(g, g->div_k_r);
            if (c && strcmp(c->kind, "const") == 0 && c->key_int && c->ival == (g->div_k_v & 0xFFFF)) {
                int w = 0;
                for (i = 0; i < nu; i++) if (unprot[i] != g->div_k_r) unprot[w++] = unprot[i];
                nu = w;
            }
        }
        if (F.MDL_PROT && g->has_mdl && g_mdl_live(g, g->mdl_r) && !(F.MDLWORD && size == 1)) {
            int w = 0;
            Cache *chi = (F.TRACK_MULTIPLY_REGISTER_LIFETIMES && size == 2 && (g->mdl_r & 1) == 0) ? cache_get(g, g->mdl_r + 1) : NULL;
            int keep_hi = chi && strcmp(chi->kind, "const") == 0 && chi->how_set && strcmp(chi->how, "lzhi") == 0;
            for (i = 0; i < nu; i++)
                if (unprot[i] != g->mdl_r && !(keep_hi && unprot[i] == g->mdl_r + 1)) unprot[w++] = unprot[i];
            nu = w;
        }
        if (F.LMDPROT && g->has_lmd && size == 2 && g_lmd_live(g)) {
            int w = 0, lo_live = 1, hi_live = 1;
            if (F.TRACK_MULTIPLY_REGISTER_LIFETIMES) {
                char blo[16], bhi[16];
                int k;
                snprintf(blo, sizeof blo, " rl%d,", g->lmd_lo);
                snprintf(bhi, sizeof bhi, " rl%d,", g->lmd_hi);
                for (k = g->lmd_line; k < g->nout; k++) {
                    if (strstr(g->out[k], blo)) lo_live = 0;
                    if (strstr(g->out[k], bhi)) hi_live = 0;
                }
            }
            for (i = 0; i < nu; i++)
                if (!(lo_live && unprot[i] == g->lmd_lo) && !(hi_live && unprot[i] == g->lmd_hi))
                    unprot[w++] = unprot[i];
            nu = w;
        }
        if (F.WFALL && size == 2 && nu && unprot[0] >= 10) {
            int low = 0, lh[8], nlh = 0, nf2 = 0, seq[5] = {2, 3, 1, 4, 5};
            for (i = 0; i < nf; i++) if (free_r[i] < 6) low = 1;
            if (low) {
                int anylow = 0;
                nu = 0;
                for (i = 0; i < nf; i++)
                    if (free_r[i] < 6 && !g_protected(g, free_r[i], size)) anylow = 1;
                /* a near indirect load (no page or segment register) keeps the WFALL order */
                if (!(g->has_req_op && strcmp(g->req_op.kind, "ind") == 0 && g->req_op.seg != -1)) anylow = 1;
                if (!anylow) low = 0;
            }
            if (low) {
                for (i = 0; i < norder; i++) {
                    Cache *c;
                    if (!in_list(free_r, nf, order[i]) || order[i] >= 6) continue;
                    c = cache_get(g, order[i]);
                    if (c && strcmp(c->kind, "var") == 0 && !c->key_int && name_half(c->name))
                        lh[nlh++] = order[i];
                }
                for (i = 0; i < 5; i++) if (in_list(free_r, nf, seq[i])) free_r[nf2++] = seq[i];
                nf = nf2;
                if (F.LHALF && nlh) {
                    int rest[8], nr = 0, k;
                    for (i = 0; i < nlh; i++) rest[nr++] = lh[i];
                    for (i = 0; i < nf; i++) if (!in_list(lh, nlh, free_r[i])) rest[nr++] = free_r[i];
                    for (k = 0; k < nr; k++) free_r[k] = rest[k];
                    nf = nr;
                }
            }
        }
        r = nu ? unprot[0] : free_r[0];
        /* JSTRE: right after a bit jump, when the word pick falls back to R1/R10/R11, the register last
           allocated (below R6, free, holding a variable it has just stored) is reused (f_2A3EC 0x2AE42) */
        if (F.JSTRE && size == 2 && (r == 1 || r == 10 || r == 11) && g->has_lastalloc && g->nout &&
            g->lastalloc != r && g->lastalloc < 6 && in_list(free_r, nf, g->lastalloc)) {
            const char *prev = lstrip(g->out[g->nout - 1]);
            Cache *lc = cache_get(g, g->lastalloc);
            if ((starts(prev, "jb ") || starts(prev, "jnb ")) && lc && strcmp(lc->kind, "var") == 0 &&
                lc->how_set && !strcmp(lc->how, "st"))
                r = g->lastalloc;
        }
        /* NEXTFITK: only while that register still holds a known constant (the mask of the op) */
        Cache *nfc = g->has_lastalloc ? cache_get(g, g->lastalloc) : NULL;
        int mdlnf = F.NEXTFIT_AFTER_MDL_STORE && size == 2 && nu && g->has_lastalloc && g->lastalloc == r &&
                    in_list(order, norder, g->lastalloc) && g->nout && !nfc &&
                    starts(lstrip(g->out[g->nout - 1]), "mov [0x") && strstr(g->out[g->nout - 1], ", MDL");
        if (mdlnf || (F.NEXTFIT && size == 2 && nu && in_list(free_r, nf, order[0]) && !in_list(unprot, nu, order[0]) &&
            in_list(unprot, nu, order[1]) &&
            g->has_lastalloc && g->lastalloc == r && in_list(order, norder, g->lastalloc) && g->nout &&
            (!F.NEXTFITK || (nfc && strcmp(nfc->kind, "const") == 0) || (F.BITKILLNF && !nfc)))) {
            const char *prev = lstrip(g->out[g->nout - 1]);
            char tail[16];
            int okm = mdlnf;
            const char *ops[] = {"and ", "or ", "xor ", "add ", "sub ", NULL};
            snprintf(tail, sizeof tail, ", r%d", g->lastalloc);
            if (!F.NEXTFITK || (nfc && strcmp(nfc->kind, "const") == 0)) {
                for (i = 0; ops[i]; i++)
                    if (starts(prev, ops[i]) && strstr(prev, "[0x") && strlen(prev) >= strlen(tail) &&
                        strcmp(prev + strlen(prev) - strlen(tail), tail) == 0) okm = 1;
            }
            if (F.BITKILLNF && !nfc && g->has_bitkill && g->bitkill_reg == r &&
                (starts(prev, "bset 0xFD") || starts(prev, "bclr 0xFD"))) {
                okm = 1;
                g->has_bitkill = 0;
            }
            if (okm) {
                int la_i = -1, nxt = -1;
                for (i = 0; i < norder; i++) if (order[i] == g->lastalloc) la_i = i;
                for (i = 0; i < nu; i++) {
                    int ui = -1, k;
                    for (k = 0; k < norder; k++) if (order[k] == unprot[i]) ui = k;
                    if (ui > la_i) { nxt = unprot[i]; break; }
                }
                if (nxt >= 0) r = nxt;
            }
        }
    }
    if (F.COPYKEEP && size == 1 && protect) {
        unsigned run = ck_run(g);
        if (run) {
            int pick = -1;
            for (i = 0; i < nf; i++)
                if (!(run & (1u << free_r[i])) && !ck_held(g, free_r[i]) && !g_protected(g, free_r[i], size)) { pick = free_r[i]; break; }
            if (pick < 0)
                for (i = 0; i < nf; i++)
                    if (!(run & (1u << free_r[i])) && !ck_held(g, free_r[i])) { pick = free_r[i]; break; }
            if (pick < 0)
                for (i = 0; i < nf; i++)
                    if (!(run & (1u << free_r[i]))) { pick = free_r[i]; break; }
            if (pick >= 0) r = pick;
        }
    }
    g->has_lastalloc = 1;
    g->lastalloc = r;
    busy_add(g, r);
    cache_del(g, r);
    return r;
}

void g_setdesc(Gen *g, int r, const char *name, int size, const char *how, const char *cls) {
    g->cmpromx_on[r] = 0;
    g->cmpz_on[r] = 0;
    g->tick++;
    if (F.ALIASLD && how && strcmp(how, "ld") == 0 && set_has(&g->file_aliased, name) &&
        map_has(g->globals, name) && !(F.ALIASPW && set_has(&g->plain_aliased, name))) {
        cache_del(g, r);
        return;
    }
    cache_put_var(g, r, name, size, how, cls);
    g->st_gid[r] = g->cache[r].genid;
    {   /* BSTEND: is the stored value a call result (the line before the store is a call)? */
        int q, seen = 0;
        g->st_call[r] = 0;
        for (q = g->nout - 1; q >= 0 && seen < 3; q--) {
            const char *t = g->out[q];
            while (*t == ' ' || *t == '	') t++;
            if (!*t) continue;
            if (seen == 1 && (!strncmp(t, "calls", 5) || !strncmp(t, "calla", 5) || !strncmp(t, "calli", 5) || !strncmp(t, "callr", 4))) g->st_call[r] = 1;
            seen++;
        }
    }
    g->st_lseq[r] = live_find(st_cur_node);
    g->st_stmt[r] = g->stmt_no;
}
void g_free(Gen *g, Op op) {
    if (op.kind[0] && (strcmp(op.kind, "reg") == 0 || strcmp(op.kind, "ind") == 0) && hold_has(g, op.val))
        return;
    if (op.kind[0] && (strcmp(op.kind, "reg") == 0 || strcmp(op.kind, "ind") == 0) &&
        busy_has(g, op.val) && !reg_has(g, op.val))
        busy_del(g, op.val);
    if (op.seg >= 0 && !reg_has(g, op.seg))
        busy_del(g, op.seg);
    else if (op.seg <= -2 && !reg_has(g, -op.seg - 2))
        busy_del(g, -op.seg - 2);
}
int g_st_straight(Gen *g, int addr) {
    char pat[40];
    int i;
    snprintf(pat, sizeof pat, "mov [0x%04X], r", addr & 0xFFFF);
    for (i = g->nout - 1; i > 0; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, pat)) {
            const char *rr = strrchr(t, ' ');
            char prevpat[64];
            if (!rr) return 0;
            snprintf(prevpat, sizeof prevpat, "mov %s, [0x", rr + 1);
            {
                const char *u = lstrip(g->out[i - 1]);
                size_t n;
                if (!starts(u, prevpat)) return 0;
                n = strlen(u);
                return n >= 5 && u[n - 1] == ']' && u[n - 2] != 'x';
            }
        }
        if (t[0] && t[strlen(t) - 1] == ':') return 0;
        if (starts(t, "jmp") || starts(t, "jb ") || starts(t, "jnb ") || starts(t, "calls") || starts(t, "call"))
            return 0;
    }
    return 0;
}
void g_clobber(Gen *g, int r) {
    if (g->hugeld_on && g->hugeld_r == r) g->hugeld_on = 0;
    if (r < 0 || r > 15) return;
    clob_note(g, r);
    g->cmpromx_on[r] = 0;
    g->cmpz_on[r] = 0;
    home_del(g, r);
    g->fshold[r] = NULL;
    cache_del(g, r);
    if (g->has_flags && g->flags_reg == r) g->has_flags = 0;
}
int g_find_cached(Gen *g, const char *kind, int key_int, int ival, const char *sval, int size, const char *spell) {
    int i;
    for (i = 0; i < SCRATCH_N; i++) {
        int r = SCRATCH[i];
        Cache *c = cache_get(g, r);
        if (!c || busy_has(g, r)) continue;
        if (strcmp(kind, "const") == 0 && strcmp(c->kind, "var") == 0 && c->has6 && c->extra == ival &&
            c->size == size && g->kc_ok)
            return r;
        if (strcmp(c->kind, kind) == 0 && cache_key_eq(c, key_int, ival, sval) && c->size >= size) {
            if (F.CONSTW2B && strcmp(kind, "const") == 0 && size == 1 && c->size == 2) continue;
            if (strcmp(kind, "const") == 0 && c->nfields > 4 && g->stmt_no - c->tick > F.CONST_AGE &&
                !(F.ALUKXAGE && (r != SCRATCH[0] || F.RETAIN_SCRATCH_ALU_CONSTANTS) && alukx_is(g, r, c)))
                continue;
            if (spell && c->nfields > 3 && c->how_set && strcmp(c->how, spell) != 0) continue;
            if (strcmp(kind, "const") == 0 && c->how_set && (!strcmp(c->how, "lhi") || !strcmp(c->how, "lzhi")) && g->kc_zero_store) continue;
            return r;
        }
    }
    return -1;
}

void g_hold(Gen *g, int r) {
    if (!F.FHOLD) return;
    hold_add(g, r);
    busy_add(g, r);
}
void g_release_holds(Gen *g) {
    int r;
    for (r = 0; r < 16; r++)
        if (hold_has(g, r) && !reg_has(g, r)) busy_del(g, r);
    hold_clr(g);
}
Var *g_lookup(Gen *g, const char *name) {
    Var *v = map_get(&g->vars, name);
    if (v) return v;
    v = map_get(g->globals, name);
    if (v) return v;
    cc_raise("unknown identifier %s", name);
    return NULL;
}
int stmt_divs_has(Gen *g, int v) {
    int i;
    for (i = 0; i < g->nstmt_divs; i++) if (g->stmt_divs[i] == v) return 1;
    return 0;
}

static int kcmp_ram(int a) {
    return (a >= 0x8000 && a < 0xC000);
}
/* KCMPLDX: a straight-line instruction that does not write register r (no label, call, return or indirect jump) */
static int kcmpldx_pass(const char *t, int r) {
    char mn[16], d[16], a[8], b[8], c[8];
    int k = 0, n = 0;
    size_t len = strlen(t);
    if (!len || t[len - 1] == ':' || starts(t, "call") || starts(t, "ret") || starts(t, "jmpi") || starts(t, "trap"))
        return 0;
    while (t[k] && t[k] != ' ' && n < 15) mn[n++] = t[k++];
    mn[n] = 0;
    if (!strcmp(mn, "mul") || !strcmp(mn, "mulu") || !strncmp(mn, "div", 3) || !strcmp(mn, "pop") ||
        !strcmp(mn, "scxt") || !strcmp(mn, "prior"))
        return 0;
    while (t[k] == ' ') k++;
    n = 0;
    while (t[k] && t[k] != ',' && n < 15) d[n++] = t[k++];
    d[n] = 0;
    snprintf(a, sizeof a, "r%d", r);
    snprintf(b, sizeof b, "rl%d", r);
    snprintf(c, sizeof c, "rh%d", r);
    if (starts(mn, "cmp") || starts(mn, "jmp") || starts(mn, "jb") || starts(mn, "jnb")) return 1;
    return strcmp(d, a) && strcmp(d, b) && strcmp(d, c);
}
int g_kcmped(Gen *g, int r, const char *name) {
    Var *gv = map_get(g->globals, name);
    int i, ra;
    char pat[32];
    if (!gv || gv->has_page || !gv->has_addr || !(kcmp_ram(gv->addr) || (F.KCMPLDI && gv->addr >= 0xF600 && gv->addr < 0xFE00))) return 0;
    if (!g->has_req_op || strcmp(g->req_op.kind, "mem") != 0) return 0;
    ra = g->req_op.val;
    /* KCMPIR: the next load may also be an internal-RAM byte (0xF600-0xFDFF), the compared variable still in 0x8000-0xBFFF */
    if (!kcmp_ram(ra) && !(F.KCMPIR && ra >= 0xF600 && ra < 0xFE00)) return 0;
    if (gv->ty && gv->ty->size == 2) snprintf(pat, sizeof pat, "cmp r%d, #", r);
    else snprintf(pat, sizeof pat, "cmpb rl%d, #", r);
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 12; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, pat)) return 1;
        if (starts(t, "jmpa cc_") || starts(t, "jmpr cc_") || starts(t, "movb [0x") || starts(t, "mov [0x") ||
            starts(t, "bset ") || starts(t, "bclr ")) {
            if (strstr(t, "ZEROS") || starts(t, "bset ") || starts(t, "bclr ") || starts(t, "jmp"))
                continue;
        }
        /* KCMPLDX: any straight-line instruction that leaves register r alone keeps the compare's protection */
        if (F.KCMPLDX && kcmpldx_pass(t, r)) continue;
        return 0;
    }
    return 0;
}
int g_kcmpedw(Gen *g, int r, const char *name) {
    Var *gv = map_get(g->globals, name);
    int i;
    char pat[32];
    if (!gv || gv->has_page || !gv->has_addr || !gv->ty || gv->ty->size != 2) return 0;
    if (!g->has_req_op || strcmp(g->req_op.kind, "mem") != 0) return 0;
    snprintf(pat, sizeof pat, "cmp r%d, #", r);
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 4; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, pat)) return i < g->nout - 1;
        if ((starts(t, "jmpa cc_") || starts(t, "jmpr cc_")) && !starts(t + 5, "cc_UC")) continue;
        return 0;
    }
    return 0;
}
int g_cmped(Gen *g, int r) {
    int i;
    char cmp[24], mv[24];
    snprintf(cmp, sizeof cmp, "cmp r%d,", r);
    snprintf(mv, sizeof mv, "mov r%d,", r);
    for (i = g->nout - 1; i >= 0 && i >= g->nout - 40; i--) {
        const char *t = lstrip(g->out[i]);
        if (starts(t, cmp)) return 1;
        if (starts(t, mv) || starts(t, "movbz ") || starts(t, "movbs ")) {
            char m2[32];
            snprintf(m2, sizeof m2, "movbz r%d,", r);
            if (starts(t, mv) || starts(t, m2) || (snprintf(m2, sizeof m2, "movbs r%d,", r), starts(t, m2)))
                return 0;
        }
    }
    return 0;
}
/* RETGTC: the last line's destination was retargeted away from r, so r still holds what it held before
   that line.  Only a constant is restored, and only when the nearest earlier line writing r (with no label
   or call in between) is the load of that constant. */
static int line_writes_reg(const char *t, int r) {
    const char *sp = strchr(t, ' ');
    char d[16], w[3][8];
    size_t n;
    if (!sp) return 0;
    sp++;
    n = strcspn(sp, ",");
    if (n >= sizeof d) return 0;
    memcpy(d, sp, n);
    d[n] = 0;
    snprintf(w[0], 8, "r%d", r);
    snprintf(w[1], 8, "rl%d", r);
    snprintf(w[2], 8, "rh%d", r);
    return !strcmp(d, w[0]) || !strcmp(d, w[1]) || !strcmp(d, w[2]);
}
void g_clobber_retarget(Gen *g, int r) {
    int i, n;
    Cache c;
    if (r < 0 || r > 15) return;
    c = g->clob_prev[r];
    n = g->clob_n[r];
    i = g->clob_ord[r];
    g_clobber(g, r);
    if (!F.RETGTC || n < g->nout - 1 || !c.on || strcmp(c.kind, "const") != 0) return;
    {
        int ord = i;
        for (i = g->nout - 2; i >= 0; i--) {
            const char *t = g->out[i];
            if (t[0] != ' ') return;
            t = lstrip(t);
            if (starts(t, "call") || starts(t, "trap") || starts(t, "ret") || starts(t, "jmpa") || starts(t, "jmps"))
                return;
            if (!line_writes_reg(t, r)) continue;
            if (strcmp(t, cc_strf("mov r%d, #0x%04X", r, c.ival)) != 0) return;
            g->cache[r] = c;
            g->cache_ord[r] = ord;
            return;
        }
    }
}
/* LMDPROT: after a long product stored from MDL (R10.16c) its registers stay protected until the end of the next
   label or a call, against word allocations (a byte allocation may take them, as for MDLWORD) */
int g_lmd_live(Gen *g) {
    int i;
    for (i = g->lmd_line; i < g->nout; i++) {
        const char *l = g->out[i];
        size_t n = strlen(l);
        if (n && l[n - 1] == ':') return 0;
        if (starts(lstrip(l), "call")) return 0;
    }
    /* LMDSVW: an LMULSVW product (MDL/MDH read into r10/r11) protects r4/r5 for two more statements only */
    if (F.LMDSVW && g->lmd_svw && g->stmt_no > g->lmd_stmt + 2) return 0;
    return 1;
}
int g_mdl_live(Gen *g, int r) {
    int i;
    char pat[32], ipat[40];
    if (!g->has_mdl || g->mdl_r != r) return 0;
    for (i = g->mdl_line; i < g->nout; i++) {
        const char *l = g->out[i];
        size_t n = strlen(l);
        if (n && l[n - 1] == ':') return 0;
        if (starts(lstrip(l), "call")) return 0;
    }
    if (F.MDLINDST) {
        /* MDLINDST: the protection ends at a store through a pointer register (any source), not after the
         * next statement */
        for (i = g->mdl_line; i < g->nout; i++) {
            const char *t = lstrip(g->out[i]);
            if (starts(t, "mov [r") || starts(t, "movb [r")) return 0;
        }
    } else if (F.DIVMPROT && g->mdl_is_div) {
        if (g->stmt_no > g->mdl_stmt + 1) {
            for (i = g->mdl_line; i < g->nout; i++) {
                const char *t = lstrip(g->out[i]);
                if (starts(t, "mov [r") || starts(t, "movb [r")) return 0;
            }
        }
    } else if (F.MDL_STMT && g->stmt_no > g->mdl_stmt + 1)
        return 0;
    snprintf(pat, sizeof pat, " rl%d,", r);
    snprintf(ipat, sizeof ipat, " rh%d,", r);
    if (F.MDLWORD) {
        for (i = g->mdl_line; i < g->nout; i++) {
            const char *t = lstrip(g->out[i]);
            if (strstr(t, pat) || strstr(t, ipat)) return 0;
        }
    }
    if (F.MDLIND) {
        for (i = g->mdl_line; i < g->nout; i++) {
            const char *t = lstrip(g->out[i]);
            char end[24];
            snprintf(end, sizeof end, ", r%d", r);
            if ((starts(t, "mov [r") || starts(t, "movb [r")) && strlen(t) >= strlen(end) &&
                strcmp(t + strlen(t) - strlen(end), end) == 0)
                return 0;
            snprintf(end, sizeof end, ", rl%d", r);
            if (starts(t, "movb [r") && strlen(t) >= strlen(end) && strcmp(t + strlen(t) - strlen(end), end) == 0)
                return 0;
        }
    }
    snprintf(pat, sizeof pat, " r%d,", r);
    for (i = g->mdl_line; i < g->nout - 1; i++) {
        const char *t = lstrip(g->out[i]);
        if (F.COMPARE_PRESERVES_MDL && starts(t, "cmp ")) continue;
        if (strstr(t, pat)) return 0;
    }
    return 1;
}

Gen *g_new(Map *typedefs, Map *globals) {
    Gen *g = cc_alloc(sizeof *g);
    g->typedefs = typedefs;
    g->globals = globals;
    cval_set_typedefs(typedefs);
    map_init(&g->vars);
    map_init(&g->uses);
    map_init(&g->id_count);
    map_init(&g->stackvars);
    map_init(&g->params);
    map_init(&g->const_ptrs);
    map_init(&g->zo_vars);
    map_init(&g->zo_bvars);
    map_init(&g->addr_taken);
    map_init(&g->file_aliased);
    map_init(&g->plain_aliased);
    map_init(&g->isr_calls);
    map_init(&g->frame_names);
    map_init(&g->live_rd);
    strs_init(&g->homed);
    strs_init(&g->frame);
    strs_init(&g->stackpar);
    strs_init(&g->ovf_homes);
    return g;
}

static void mark_branch_asg(Node *n, int in_branch, Map *branched) {
    Node *c;
    int nb;
    if (!n) return;
    if (in_branch && nk(n, NK_Assignment) && nk(n->lvalue, NK_ID))
        set_add(branched, n->lvalue->name);
    nb = in_branch || nk(n, NK_If) || nk(n, NK_Switch) || nk(n, NK_While) || nk(n, NK_DoWhile) || nk(n, NK_For);
    for (c = n->block; c; c = c->next) mark_branch_asg(c, nb, branched);
    for (c = n->stmts; c; c = c->next) mark_branch_asg(c, nb, branched);
    mark_branch_asg(n->body, nb, branched);
    mark_branch_asg(n->iftrue, nb, branched);
    mark_branch_asg(n->iffalse, nb, branched);
    mark_branch_asg(n->stmt, nb, branched);
    mark_branch_asg(n->cond, nb, branched);
    mark_branch_asg(n->init, nb, branched);
    mark_branch_asg(n->expr, nb, branched);
    mark_branch_asg(n->left, nb, branched);
    mark_branch_asg(n->right, nb, branched);
}

static int const_rhs(Gen *g, Node *x) {
    int v = 0;
    volatile int raised = 0, ok = 0;
    Node *y = x;
    Node *volatile p;
    while (nk(y, NK_Cast)) y = y->expr;
    if (cval(y, &v)) return 1;
    p = y;
    CC_TRY(jf) { ok = g_is_address(g, (Node *)p); }
    CC_CATCH(jf) { raised = 1; }
    CC_END;
    return raised ? 0 : ok;
}
static int has_storage(Node *d, const char *s) {
    int i;
    for (i = 0; i < d->nstorage; i++)
        if (strcmp(d->storage[i], s) == 0) return 1;
    return 0;
}
static int is_promote_name(const char *name, char **pn, int n) {
    int i;
    for (i = 0; i < n; i++) if (strcmp(pn[i], name) == 0) return 1;
    return 0;
}

static int arrconst_try(Gen *g, Node *c, Node **out) {
    int ci = 0, esz, n;
    Var *gv, *sv;
    Type *base;
    char nm[128];
    if (!F.ARRCONST || !nk(c, NK_ArrayRef)) return 0;
    if (!c->name_n || !nk(c->name_n, NK_ID) || !c->name_n->name) return 0;
    if (!cval(c->subscript, &ci)) return 0;
    if (map_get(&g->vars, c->name_n->name)) return 0;
    gv = map_get(g->globals, c->name_n->name);
    if (!gv || strcmp(gv->where, "mem") != 0 || !gv->ty || strcmp(gv->ty->kind, "array") != 0) return 0;
    base = gv->ty->base;
    if (!base || (base->size != 1 && base->size != 2)) return 0;
    if (ty_is_ptr(base) || strcmp(base->kind, "array") == 0) return 0;
    esz = base->size;
    n = snprintf(nm, sizeof nm, "%s.%d", gv->name, ci);
    if (n < 0 || n >= (int)sizeof nm) return 0;
    sv = map_get(g->globals, nm);
    if (!sv) {
        sv = var_new(nm, base, "mem");
        sv->has_addr = 1;
        sv->addr = gv->addr + ci * esz;
        if (F.FARCIDX && gv->has_page) {     /* FARCIDX: the element keeps the array's page (EXTP) */
            sv->has_page = 1;
            sv->page = gv->page;
        }
        map_put(g->globals, sv->name, sv);
    }
    *out = n_id(sv->name);
    return 1;
}

static void arrconst_walk(Gen *g, Node *n);

static void arrconst_one(Gen *g, Node **slot, int skip) {
    Node *id = NULL;
    if (!slot || !*slot) return;
    if (!skip && arrconst_try(g, *slot, &id)) {
        id->next = (*slot)->next;
        *slot = id;
        return;
    }
    arrconst_walk(g, *slot);
}

static void arrconst_chain(Gen *g, Node **head) {
    Node **pp;
    for (pp = head; pp && *pp; ) {
        Node *c = *pp;
        Node *id = NULL;
        if (arrconst_try(g, c, &id)) {
            id->next = c->next;
            *pp = id;
            pp = &id->next;
        } else {
            arrconst_walk(g, c);
            pp = &c->next;
        }
    }
}

static int unop_addr_or_step(Node *n) {
    return nk(n, NK_UnaryOp) && n->op &&
           (!strcmp(n->op, "&") || !strcmp(n->op, "++") || !strcmp(n->op, "--") ||
            !strcmp(n->op, "p++") || !strcmp(n->op, "p--"));
}

static void arrconst_walk(Gen *g, Node *n) {
    if (!n) return;
    arrconst_one(g, &n->left, 0);
    arrconst_one(g, &n->right, 0);
    arrconst_one(g, &n->expr, unop_addr_or_step(n));
    arrconst_one(g, &n->cond, 0);
    arrconst_one(g, &n->iftrue, 0);
    arrconst_one(g, &n->iffalse, 0);
    arrconst_one(g, &n->lvalue, nk(n, NK_Assignment));
    arrconst_one(g, &n->rvalue, 0);
    arrconst_one(g, &n->name_n, 0);
    arrconst_one(g, &n->subscript, 0);
    arrconst_one(g, &n->field, 0);
    arrconst_one(g, &n->to_type, 0);
    arrconst_one(g, &n->args, 0);
    arrconst_one(g, &n->init, 0);
    arrconst_one(g, &n->next_for, 0);
    arrconst_one(g, &n->stmt, 0);
    arrconst_one(g, &n->type, 0);
    arrconst_one(g, &n->bitsize, 0);
    arrconst_one(g, &n->dim, 0);
    arrconst_one(g, &n->body, 0);
    arrconst_one(g, &n->decl, 0);
    arrconst_chain(g, &n->block);
    arrconst_chain(g, &n->decls);
    arrconst_chain(g, &n->params);
    arrconst_chain(g, &n->exprs);
    arrconst_chain(g, &n->stmts);
}

/* true for a function named by an address in the boot loader module, 0x08000-0x09FFF (n_08xxx, n_09xxx) */
static int loader_module_fn(const char *fn) {
    return fn && fn[0] == 'n' && fn[1] == '_' && strlen(fn) == 7 && fn[2] == '0' && (fn[3] == '8' || fn[3] == '9');
}

static void count_ids(Gen *g, Node *body) {
    NVec v;
    int i;
    nvec_init(&v);
    finder_collect(body, NK_ID, &v);
    for (i = 0; i < v.n; i++) {
        const char *nm = v.p[i]->name;
        if (!nm) continue;
        map_put_int(&g->id_count, nm, map_int(&g->id_count, nm, 0) + 1);
        map_put_int(&g->uses, nm, map_int(&g->uses, nm, 0) + 1);
    }
}

static void epilogue(Gen *g) {
    int i, rs[24], n = g->nsaved;
    if (g->frame.n) g_emitf(g, "add r0, #%d", g->fsize);
    for (i = 0; i < n; i++) rs[i] = g->saved[i];
    /* pop high-to-low in the boot module, else low-to-high */
    if (g->boot_save) {
        for (i = 1; i < n; i++) {
            int k = rs[i], j = i;
            while (j > 0 && rs[j - 1] < k) { rs[j] = rs[j - 1]; j--; }
            rs[j] = k;
        }
    } else {
        for (i = 1; i < n; i++) {
            int k = rs[i], j = i;
            while (j > 0 && rs[j - 1] > k) { rs[j] = rs[j - 1]; j--; }
            rs[j] = k;
        }
    }
    for (i = 0; i < n; i++) g_emitf(g, "mov r%d, [r0+]", rs[i]);
    if (g->homed.n) {
        int words = 0;
        for (i = 0; i < g->homed.n; i++) {
            Var *v = map_get(&g->vars, g->homed.s[i]);
            words += (v && v->ty && v->ty->size == 4) ? 2 : 1;
        }
        g_emitf(g, "add r0, #%d", 2 * words);
    }
    if (g->isr) {
        if (g->isr_md) { g_emit(g, "pop MDH"); g_emit(g, "pop MDL"); }
        if (strcmp(g->isr, "nobank") != 0) { g_emit(g, "pop DPP2"); g_emit(g, "pop DPP0"); }
        if (g->isr_md) g_emit(g, "pop MDC");
        if (strcmp(g->isr, "nobank") != 0) g_emit(g, "pop CP");
        /* Boot-sector (near) ISRs restore the PSW interrupt level before RETI;
         * program-area (far) ISRs return with a bare RETI. */
        if (!g->fn_far)
            g_emit(g, "bfldh PSW, #0xF0, #0xF0");
        g_emit(g, "reti");
        return;
    }
    if (g->rettype && !strcmp(g->rettype->kind, "void")) g_out_raw(g, "; voidret");
    g_emit(g, g->fn_far ? "rets" : "ret");
}

static int label_referenced(Gen *g, const char *lab_line, int upto) {
    char name[128];
    const char *s = lstrip(lab_line);
    size_t n = strlen(s);
    int i;
    while (n > 0 && (s[n - 1] == ':' || s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    if (n == 0 || n >= sizeof name) return 1;
    memcpy(name, s, n);
    name[n] = 0;
    for (i = 0; i < upto; i++) {
        const char *p = strstr(g->out[i], name);
        while (p) {
            int before_ok = (p == g->out[i] || (!isalnum((unsigned char)p[-1]) && p[-1] != '_'));
            int after_ok = (!isalnum((unsigned char)p[n]) && p[n] != '_' && p[n] != ':');
            if (before_ok && after_ok) return 1;
            p = strstr(p + 1, name);
        }
    }
    return 0;
}

static int blk_contains(Node *outer, Node *inner) {
    NVec v;
    int i, found = 0;
    if (!outer || !inner) return 0;
    if (outer == inner) return 1;
    nvec_init(&v);
    finder_collect(outer, NK_Compound, &v);
    for (i = 0; i < v.n; i++)
        if (v.p[i] == inner) { found = 1; break; }
    free(v.p);
    return found;
}

static Node *decl_scope(Node *fd_body, Node *d) {
    NVec comps;
    int i;
    nvec_init(&comps);
    finder_collect(fd_body, NK_Compound, &comps);
    for (i = 0; i < comps.n; i++) {
        Node *b = comps.p[i], *x;
        for (x = b->block; x; x = x->next) {
            if (x == d) { free(comps.p); return b; }
            if (nk(x, NK_DeclList)) {
                Node *dl;
                for (dl = x->decls; dl; dl = dl->next)
                    if (dl == d) { free(comps.p); return b; }
            }
        }
    }
    free(comps.p);
    return fd_body;
}

static int scopes_disjoint(Node *fd_body, Node *s1, Node *s2) {
    if (!s1 || !s2 || s1 == fd_body || s2 == fd_body || s1 == s2) return 0;
    return !blk_contains(s1, s2) && !blk_contains(s2, s1);
}

char **g_function(Gen *g, Node *fd, int *nlines) {
    Node *ftype, *p;
    typedef struct { char *name; Type *ty; int is_stk; int reg; } Promo;
    typedef struct { char *name; Type *ty; Node *scope; } Loc;
    typedef struct { int reg; int sz; Node *scope; } RegUse;
    RegUse ruses[160];
    int nruses = 0;
    Promo promo[32];
    Loc locs[128];
    int np = 0, nloc = 0, ri = 0, soff = 0, i, j;
    const char *adrp[8];
    int nadrp = 0;
    int npar = 0;
    NVec calls, asg, uns, decls, rets;
    int wordsave[4] = {9, 8, 7, 6};
    int bytesave[2] = {6, 7};
    int free_par[4], nfree = 0;
    g->fname = fd->decl && fd->decl->name ? cc_strdup(fd->decl->name) : cc_strdup("");
    map_init(&g->id_count);
    map_init(&g->uses);
    g->hugeld_on = 0;
    count_ids(g, fd->body);
    ftype = fd->decl->type;
    g->rettype = cc_type(ftype->type, g->typedefs);
    /* Type each parameter once so a struct in an unnamed parameter is laid out.
       The classification below walks the named parameters again. */
    if (ftype->args) {
        for (p = ftype->args->params; p; p = p->next) {
            if (nk(p, NK_Typename)) continue;
            (void)cc_type(p->type, g->typedefs);
        }
    }
    /* re-walk params into promo decisions */
    ri = 0;
    npar = 0;
    if (ftype->args) {
        for (p = ftype->args->params; p; p = p->next) {
            Type *pt;
            int nw, r;
            Var *v;
            if (nk(p, NK_Typename) || !p->name) continue;
            pt = cc_type(p->type, g->typedefs);
            set_add(&g->params, p->name);
            nw = pt->size == 4 ? 2 : 1;
            if (ri + nw > 4 || g->stackpar.n) {
                v = var_new(p->name, pt, "home");
                v->soff = soff;
                soff += 2 * nw;
                strs_add(&g->stackpar, p->name);
                map_put(&g->stackvars, p->name, v);
                map_put(&g->vars, p->name, v);
                if (map_int(&g->uses, p->name, 0) > 1 && np < 32) {
                    promo[np].name = p->name;
                    promo[np].ty = pt;
                    promo[np].is_stk = 1;
                    promo[np].reg = 0;
                    np++;
                }
                npar++;
                continue;
            }
            r = PARAM_REGS[ri];
            ri += nw;
            if (g->has_calls && map_int(&g->uses, p->name, 0) <= 1) {
                v = var_new(p->name, pt, "home");
                v->has_reg = 1;
                v->reg = r;
                map_put(&g->vars, p->name, v);
                strs_add(&g->homed, p->name);
                home_add(g, r);
                if (F.LHOMEREG && nw == 2) home_add(g, r + 1);
            } else if (g->has_calls) {
                v = var_new(p->name, pt, "reg");
                v->has_reg = 1;
                v->reg = r;
                map_put(&g->vars, p->name, v);
                reg_add(g, r);
                if (pt->size == 4) reg_add(g, r + 1);
                if (np < 32) {
                    promo[np].name = p->name;
                    promo[np].ty = pt;
                    promo[np].is_stk = 0;
                    promo[np].reg = r;
                    np++;
                }
            } else {
                v = var_new(p->name, pt, "reg");
                v->has_reg = 1;
                v->reg = r;
                map_put(&g->vars, p->name, v);
                reg_add(g, r);
                if (pt->size == 4) reg_add(g, r + 1);
            }
            npar++;
        }
    }
    /* has_calls must be known BEFORE the param loop. Compute it first. */
    (void)npar;
    nvec_init(&calls);
    finder_collect(fd->body, NK_FuncCall, &calls);
    g->has_calls = 0;
    for (i = 0; i < calls.n; i++) {
        Node *nm = calls.p[i]->name_n;
        int intrinsic;
        if (!nk(nm, NK_ID) || !nm->name) { g->has_calls = 1; break; }
        intrinsic = nm->name[0] == '_' || set_has(&g->isr_calls, nm->name);
        if (!(F.ISRCALL ? intrinsic : nm->name[0] == '_')) {
            /* A name in isr_calls is intrinsic only when ISRCALL is on. */
        }
        if (F.MEMSETLEAF && F.MEMSETI && nk(nm, NK_ID) && nm->name && !strcmp(nm->name, "memset")) {
            Node *a0 = calls.p[i]->args ? calls.p[i]->args->exprs : NULL;
            Node *a1 = a0 ? a0->next : NULL;
            Node *a2 = a1 ? a1->next : NULL;
            int mn = 0;
            if (a2 && !a2->next && cval(a2, &mn) && mn > 0) continue;
        }
        if (!nk(nm, NK_ID) || !(nm->name[0] == '_' || (F.ISRCALL && set_has(&g->isr_calls, nm->name))))
            g->has_calls = 1;
    }
    g->real_calls = 0;
    for (i = 0; i < calls.n; i++) {
        Node *nm = calls.p[i]->name_n;
        if (!nk(nm, NK_ID) || !nm->name) { g->real_calls = 1; break; }
        if (nm->name[0] != '_' && !(F.ISRCALL && set_has(&g->isr_calls, nm->name)) && !map_has(&g_inlines, nm->name))
            g->real_calls = 1;
    }
    /* ADRPARAM: a register parameter whose address is taken is homed (pushed, high word first) and the function
     * keeps its locals in saved registers as a function with calls does */
    nadrp = 0;
    if (F.ADRPARAM && ftype->args) {
        NVec us;
        nvec_init(&us);
        finder_collect(fd->body, NK_UnaryOp, &us);
        for (i = 0; i < us.n; i++) {
            Node *u = us.p[i];
            if (is_unop(u, "&") && nk(u->expr, NK_ID)) {
                for (p = ftype->args->params; p; p = p->next)
                    if (!nk(p, NK_Typename) && p->name && !strcmp(p->name, u->expr->name) && nadrp < 8 &&
                        !in_names(adrp, nadrp, p->name))
                        adrp[nadrp++] = p->name;
            }
        }
        if (nadrp) g->has_calls = 1;
    }
    /* The param classification above used has_calls before it was set. Recompute params. */
    map_init(&g->vars);
    map_init(&g->params);
    map_init(&g->stackvars);
    strs_init(&g->homed);
    strs_init(&g->stackpar);
    g->regvars = 0;
    g->home_live = 0;
    np = 0;
    ri = 0;
    soff = 0;
    if (F.STEPUSE) {
        nvec_init(&uns);
        finder_collect(fd->body, NK_UnaryOp, &uns);
        for (i = 0; i < uns.n; i++) {
            Node *u = uns.p[i];
            if (u->op && (!strcmp(u->op, "p++") || !strcmp(u->op, "p--") || !strcmp(u->op, "++") || !strcmp(u->op, "--")) &&
                nk(u->expr, NK_ID))
                map_put_int(&g->uses, u->expr->name, map_int(&g->uses, u->expr->name, 0) + 1);
        }
        if (F.DPINCUSE) {
            /* DPINCUSE: `*p++` as a call argument counts p once more, for the access through it */
            NVec calls;
            nvec_init(&calls);
            finder_collect(fd->body, NK_FuncCall, &calls);
            for (i = 0; i < calls.n; i++) {
                Node *a = calls.p[i]->args ? calls.p[i]->args->exprs : NULL;
                for (; a; a = a->next)
                    if (is_unop(a, "*") && a->expr && (is_unop(a->expr, "p++") || is_unop(a->expr, "p--")) &&
                        nk(a->expr->expr, NK_ID))
                        map_put_int(&g->uses, a->expr->expr->name, map_int(&g->uses, a->expr->expr->name, 0) + 1);
            }
        }
    }
    if (ftype->args) {
        for (p = ftype->args->params; p; p = p->next) {
            Type *pt;
            int nw, r;
            Var *v;
            if (nk(p, NK_Typename) || !p->name) continue;
            pt = cc_type(p->type, g->typedefs);
            set_add(&g->params, p->name);
            nw = pt->size == 4 ? 2 : 1;
            if (ri + nw > 4 || g->stackpar.n) {
                v = var_new(p->name, pt, "home");
                v->soff = soff;
                soff += 2 * nw;
                strs_add(&g->stackpar, p->name);
                map_put(&g->stackvars, p->name, v);
                map_put(&g->vars, p->name, v);
                if (map_int(&g->uses, p->name, 0) > 1 && np < 32) {
                    promo[np].name = p->name; promo[np].ty = pt; promo[np].is_stk = 1; np++;
                }
                continue;
            }
            r = PARAM_REGS[ri];
            ri += nw;
            if (nadrp && in_names(adrp, nadrp, p->name)) {
                /* ADRPARAM: read from its registers while they are unchanged */
                v = var_new(p->name, pt, "home");
                v->has_reg = 1; v->reg = r;
                map_put(&g->vars, p->name, v);
                strs_add(&g->homed, p->name);
                home_add(g, r);
                if (nw == 2) home_add(g, r + 1);
            } else if (g->has_calls && (g->real_calls || !F.INLCALL) && map_int(&g->uses, p->name, 0) <= 1) {
                v = var_new(p->name, pt, "home");
                v->has_reg = 1; v->reg = r;
                map_put(&g->vars, p->name, v);
                strs_add(&g->homed, p->name);
                home_add(g, r);
                if (F.LHOMEREG && nw == 2) home_add(g, r + 1);
            } else if (g->has_calls && (g->real_calls || !F.INLCALL)) {
                v = var_new(p->name, pt, "reg");
                v->has_reg = 1; v->reg = r;
                map_put(&g->vars, p->name, v);
                reg_add(g, r);
                if (pt->size == 4) reg_add(g, r + 1);
                if (np < 32) { promo[np].name = p->name; promo[np].ty = pt; promo[np].is_stk = 0; promo[np].reg = r; np++; }
            } else {
                v = var_new(p->name, pt, "reg");
                v->has_reg = 1; v->reg = r;
                map_put(&g->vars, p->name, v);
                reg_add(g, r);
                if (pt->size == 4) reg_add(g, r + 1);
            }
        }
    }
    if (finder_any(fd->body, NK_StructRef)) {
        Map env;
        map_init(&env);
        desugar_body(g, fd->body, &env);
        if (F.CMPZMEMB) {
            /* CMPZMEMB: count the struct members the desugaring named, so CMPZONCE sees a member read once */
            NVec v;
            int k;
            nvec_init(&v);
            finder_collect(fd->body, NK_ID, &v);
            for (k = 0; k < v.n; k++) {
                const char *nm = v.p[k]->name;
                if (nm && strchr(nm, '.')) map_put_int(&g->id_count, nm, map_int(&g->id_count, nm, 0) + 1);
            }
        }
    }
    if (F.ARRCONST) arrconst_walk(g, fd->body);
    /* const pointers, zo vars, address-taken, frame, locals */
    {
        Map good, bad, cvals, branched;
        map_init(&good); map_init(&bad); map_init(&cvals); map_init(&branched);
        mark_branch_asg(fd->body, 0, &branched);
        nvec_init(&asg);
        finder_collect(fd->body, NK_Assignment, &asg);
        for (i = 0; i < asg.n; i++) {
            Node *a = asg.p[i];
            if (!nk(a->lvalue, NK_ID)) continue;
            if (a->op && strcmp(a->op, "=") == 0 && const_rhs(g, a->rvalue)) {
                set_add(&good, a->lvalue->name);
                if (F.CPTRONE) {
                    /* CPTRONE: a pointer given two different constant addresses holds no one constant */
                    Node *y = a->rvalue;
                    int cv = 0, has_cv = 0;
                    while (nk(y, NK_Cast)) y = y->expr;
                    if (cval(y, &cv)) {
                        has_cv = 1;
                    } else if (set_has(&branched, a->lvalue->name)) {
                        const char *nm = (is_unop(y, "&") && nk(y->expr, NK_ID)) ? y->expr->name
                                         : (nk(y, NK_ID) ? y->name : NULL);
                        Var *av = nm ? map_get(g->globals, nm) : NULL;
                        if (av && strcmp(av->where, "mem") == 0 && av->has_addr) {
                            cv = av->addr;
                            has_cv = 1;
                        }
                    }
                    if (has_cv) {
                        void *pv = map_get(&cvals, a->lvalue->name);
                        if (pv && (intptr_t)pv != (intptr_t)(cv & 0xFFFF) + 1) set_add(&bad, a->lvalue->name);
                        else map_put(&cvals, a->lvalue->name, (void *)((intptr_t)(cv & 0xFFFF) + 1));
                    }
                }
            } else set_add(&bad, a->lvalue->name);
        }
        nvec_init(&uns);
        finder_collect(fd->body, NK_UnaryOp, &uns);
        for (i = 0; i < uns.n; i++) {
            Node *u = uns.p[i];
            if (u->op && (!strcmp(u->op, "p++") || !strcmp(u->op, "p--") || !strcmp(u->op, "++") || !strcmp(u->op, "--")) &&
                nk(u->expr, NK_ID))
                set_add(&bad, u->expr->name);
        }
        nvec_init(&decls);
        finder_collect(fd->body, NK_Decl, &decls);
        for (i = 0; i < decls.n; i++) {
            Node *d = decls.p[i];
            if (!d->name) continue;
            if (d->init) {
                if (const_rhs(g, d->init)) set_add(&good, d->name);
                else set_add(&bad, d->name);
            }
        }
        for (i = 0; i < good.n; i++)
            if (!set_has(&bad, good.keys[i])) set_add(&g->const_ptrs, good.keys[i]);
    }
    {
        /* zo word flags: assigned both 0 and 0xFFFF, and nothing else when ZOWONLY */
        typedef struct { char *n; int v[8]; int nv; } ZS;
        ZS zs[64];
        int nz = 0;
        for (i = 0; i < asg.n; i++) {
            Node *a = asg.p[i];
            int c = 0, k;
            if (!nk(a->lvalue, NK_ID) || !a->op || strcmp(a->op, "=") || !cval(a->rvalue, &c)) continue;
            c &= 0xFFFF;
            for (k = 0; k < nz; k++) if (strcmp(zs[k].n, a->lvalue->name) == 0) break;
            if (k == nz && nz < 64) { zs[nz].n = a->lvalue->name; zs[nz].nv = 0; nz++; }
            if (k < nz && zs[k].nv < 8) {
                int t, seen = 0;
                for (t = 0; t < zs[k].nv; t++) if (zs[k].v[t] == c) seen = 1;
                if (!seen) zs[k].v[zs[k].nv++] = c;
            }
        }
        for (i = 0; i < nz; i++) {
            int has0 = 0, hasm = 0, t;
            for (t = 0; t < zs[i].nv; t++) {
                if (zs[i].v[t] == 0) has0 = 1;
                if (zs[i].v[t] == 0xFFFF) hasm = 1;
            }
            if (has0 && hasm && !(F.ZOWONLY && zs[i].nv != 2)) set_add(&g->zo_vars, zs[i].n);
        }
    }
    if (F.ZOB) {
        typedef struct { char *n; int v[8]; int nv; int nw; int bad; } ZB;
        ZB zb[64];
        int nz = 0, k;
        for (i = 0; i < asg.n; i++) {
            Node *a = asg.p[i];
            int c = 0;
            if (!nk(a->lvalue, NK_ID)) continue;
            for (k = 0; k < nz; k++) if (strcmp(zb[k].n, a->lvalue->name) == 0) break;
            if (k == nz && nz < 64) { zb[nz].n = a->lvalue->name; zb[nz].nv = 0; zb[nz].nw = 0; zb[nz].bad = 0; nz++; }
            if (k >= nz) continue;
            zb[k].nw++;
            if (a->op && strcmp(a->op, "=") == 0 && cval(a->rvalue, &c)) {
                c &= 0xFF;
                if (zb[k].nv < 8) {
                    int t, seen = 0;
                    for (t = 0; t < zb[k].nv; t++) if (zb[k].v[t] == c) seen = 1;
                    if (!seen) zb[k].v[zb[k].nv++] = c;
                }
            } else zb[k].bad = 1;
        }
        for (i = 0; i < uns.n; i++) {
            Node *u = uns.p[i];
            if (u->op && (!strcmp(u->op, "p++") || !strcmp(u->op, "p--") || !strcmp(u->op, "++") || !strcmp(u->op, "--")) &&
                nk(u->expr, NK_ID)) {
                for (k = 0; k < nz; k++) if (strcmp(zb[k].n, u->expr->name) == 0) zb[k].bad = 1;
            }
        }
        for (i = 0; i < nz; i++) {
            int ok0 = 0, okf = 0, t;
            for (t = 0; t < zb[i].nv; t++) {
                if (zb[i].v[t] == 0) ok0 = 1;
                if (zb[i].v[t] == 0xFF) okf = 1;
            }
            if (!zb[i].bad && zb[i].nv == 2 && ok0 && okf && map_int(&g->id_count, zb[i].n, 0) - zb[i].nw <= 1) set_add(&g->zo_bvars, zb[i].n);
        }
    }
    {
        int has0 = 0, hasm = 0, any = 0;
        nvec_init(&rets);
        finder_collect(fd->body, NK_Return, &rets);
        for (i = 0; i < rets.n; i++) {
            int c = 0;
            if (rets.p[i]->expr && cval(rets.p[i]->expr, &c)) {
                any = 1;
                c &= 0xFFFF;
                if (c == 0) has0 = 1;
                if (c == 0xFFFF) hasm = 1;
                if (c != 0 && c != 0xFFFF) { /* extra values still allow <= */ }
            }
        }
        g->ret_zo = F.RETZO && any && has0 && hasm;
        /* Returning 0 and 0xFFFF is enough. Any other returned constant leaves ret_zo set. */
        (void)any;
    }
    {
        for (i = 0; i < uns.n; i++) {
            Node *u = uns.p[i];
            if (is_unop(u, "&") && nk(u->expr, NK_ID)) set_add(&g->addr_taken, u->expr->name);
        }
        for (i = 0; i < g->file_aliased.n; i++) set_add(&g->addr_taken, g->file_aliased.keys[i]);
    }
    g->fd_body = fd->body;
    live_build(g, fd->body);
    /* scratch-block locals */
    g->nscr = 0;
    /* SCRLEAF: the scratch-block locals of R3.9 in a leaf function too */
    if (F.SCRLOC && (g->has_calls || F.SCRLEAF)) {
        NVec comps;
        nvec_init(&comps);
        finder_collect(fd->body, NK_Compound, &comps);
        for (i = 0; i < comps.n; i++) {
            Node *b = comps.p[i];
            Node *x;
            Node *ds[48];
            int nd = 0, bad = 0, t;
            if (b == fd->body || !b->block) continue;
            for (x = b->block; x; x = x->next) {
                if (nk(x, NK_Decl) && x->name) {
                    if (F.BLKEXTERN && has_storage(x, "extern")) continue;
                    if (nd < 48) ds[nd++] = x;
                } else if (nk(x, NK_DeclList)) {
                    Node *d;
                    for (d = x->decls; d; d = d->next)
                        if (nk(d, NK_Decl) && d->name && nd < 48 && !(F.BLKEXTERN && has_storage(d, "extern"))) ds[nd++] = d;
                }
            }
            if (!nd || finder_any(b, NK_FuncCall)) continue;
            for (t = 0; t < nd; t++) {
                Type *dt = cc_type(ds[t]->type, g->typedefs);
                if (has_storage(ds[t], "auto") || set_has(&g->addr_taken, ds[t]->name) ||
                    (!F.SCRLONG && dt && dt->size == 4)) bad = 1;
            }
            if (bad) continue;
            if (g->nscr < 32) {
                ScrBlock *sb = &g->scr[g->nscr++];
                sb->blk = b;
                sb->n = 0;
                for (t = 0; t < nd && sb->n < 24; t++) {
                    sb->names[sb->n] = ds[t]->name;
                    sb->types[sb->n] = cc_type(ds[t]->type, g->typedefs);
                    sb->n++;
                }
            }
        }
    }
    for (i = 0; i < decls.n; i++) {
        Node *d = decls.p[i];
        Type *ft;
        int scr = 0, k;
        if (!d->name) continue;
        for (k = 0; k < g->nscr; k++) {
            int t;
            for (t = 0; t < g->scr[k].n; t++)
                if (strcmp(g->scr[k].names[t], d->name) == 0) scr = 1;
        }
        if (scr) continue;
        if (F.BLKEXTERN && has_storage(d, "extern")) continue;   /* BLKEXTERN: not a local */
        ft = cc_type(d->type, g->typedefs);
        if (has_storage(d, "auto") || set_has(&g->addr_taken, d->name) ||
            (F.LOCARR && ft && strcmp(ft->kind, "array") == 0)) {    /* LOCARR: a local array lives in the frame */
            int fo = 0, t;
            Var *fv;
            for (t = 0; t < g->frame.n; t++) {
                Var *ov = map_get(&g->vars, g->frame.s[t]);
                int sz = ov && ov->ty ? ov->ty->size : 2;
                if (F.LOCARR && ov && ov->ty && strcmp(ov->ty->kind, "array") == 0) sz = (ov->ty->nbytes + 1) & ~1;
                if (!F.FRPACKB && sz < 2) sz = 2;
                if (F.FRPACKB && sz >= 2 && (fo & 1)) fo++;
                fo += sz;
            }
            if (F.FRPACKB && ft && ft->size >= 2 && (fo & 1)) fo++;
            fv = var_new(d->name, ft, "mem");
            fv->has_addr = 1;
            fv->addr = 0x10000 + fo;
            fv->frame = 1;
            map_put(&g->vars, d->name, fv);
            strs_add(&g->frame, d->name);
            continue;
        }
        if (nloc < 128) { locs[nloc].name = d->name; locs[nloc].ty = ft; locs[nloc].scope = decl_scope(fd->body, d); nloc++; }
    }
    for (i = 0; i < PARAM_N; i++)
        if (!reg_has(g, PARAM_REGS[i])) free_par[nfree++] = PARAM_REGS[i];
    /* PROMOORD: in the loader module (0x08000-0x09FFF, the BOOTSAVE mode), promoted parameters take the saved
     * registers in parameter order */
    if (F.PROMO_USES && !(F.PROMOORD && loader_module_fn(g->fname))) {
        for (i = 1; i < np; i++) {
            Promo key = promo[i];
            int ku = map_int(&g->uses, key.name, 0);
            j = i;
            /* PROMOWF: on equal use counts a word parameter goes before a long or huge pointer one */
            while (j > 0 && (map_int(&g->uses, promo[j - 1].name, 0) < ku ||
                             (F.PROMOWF && map_int(&g->uses, promo[j - 1].name, 0) == ku && key.ty && key.ty->size == 2 &&
                              promo[j - 1].ty && promo[j - 1].ty->size == 4))) {
                promo[j] = promo[j - 1];
                j--;
            }
            promo[j] = key;
        }
    }
    g->nmoves = 0;
    {
        Loc all[160];
        int na = 0, li;
        char *pnames[32];
        for (i = 0; i < np; i++) pnames[i] = promo[i].name;
        for (i = 0; i < nloc && na < 160; i++) all[na++] = locs[i];
        for (i = 0; i < np && na < 160; i++) {
            all[na].name = promo[i].name;
            all[na].ty = promo[i].ty;
            all[na].scope = fd->body;
            na++;
        }
        for (li = 0; li < na; li++) {
            Loc ln = all[li];
            int r = -1, promoted = is_promote_name(ln.name, pnames, np);
            int pi = -1;
            for (i = 0; i < np; i++) if (strcmp(promo[i].name, ln.name) == 0) pi = i;
            /* Coalesce non-overlapping block-scoped locals into an already-saved register of the same class */
            if (!promoted && ln.scope && ln.scope != fd->body && (ln.ty->size == 1 || ln.ty->size == 2 || ln.ty->size == 4)) {
                int cand[4], nc = 0, ci;
                if (ln.ty->size == 1) { cand[0] = bytesave[0]; cand[1] = bytesave[1]; nc = 2; }
                else if (ln.ty->size == 2) { for (ci = 0; ci < 4; ci++) cand[ci] = wordsave[ci]; nc = 4; }
                else { cand[0] = 8; cand[1] = 6; nc = 2; }
                for (ci = 0; ci < nc && r < 0; ci++) {
                    int cr = cand[ci], used_saved = 0, ok = 1, k;
                    for (k = 0; k < g->nsaved; k++)
                        if (g->saved[k] == cr) used_saved = 1;
                    if (ln.ty->size == 4) {
                        int used_hi = 0;
                        for (k = 0; k < g->nsaved; k++)
                            if (g->saved[k] == cr + 1) used_hi = 1;
                        if (!used_hi) used_saved = 0;
                    }
                    if (!used_saved) continue;
                    for (k = 0; k < nruses; k++) {
                        int r_lo = ruses[k].reg, r_hi = ruses[k].reg + (ruses[k].sz == 4 ? 1 : 0);
                        int c_lo = cr, c_hi = cr + (ln.ty->size == 4 ? 1 : 0);
                        if (r_lo <= c_hi && c_lo <= r_hi) {
                            if (!scopes_disjoint(fd->body, ruses[k].scope, ln.scope)) { ok = 0; break; }
                        }
                    }
                    if (ok) r = cr;
                }
                if (r >= 0) {
                    Var *v = var_new(ln.name, ln.ty, "reg");
                    v->has_reg = 1; v->reg = r;
                    map_put(&g->vars, ln.name, v);
                    if (nruses < 160) { ruses[nruses].reg = r; ruses[nruses].sz = ln.ty->size; ruses[nruses].scope = ln.scope; nruses++; }
                    continue;
                }
            }
            if (ln.ty->size == 4 && F.LEAFL && !g->has_calls) {
                int x;
                /* LEAFHP: a huge pointer takes the next two consecutive free registers (r13:r14 in loader routine
                 * 112, 0A9D4); a long the next even pair */
                int anyp = F.LEAFHP && (ty_is_ptr(ln.ty) || F.CONSECUTIVE_LEAF_LONG_PAIRS);
                for (x = 0; x < nfree; x++)
                    if ((anyp || (free_par[x] % 2) == 0) && in_list(free_par, nfree, free_par[x] + 1)) {
                        r = free_par[x];
                        break;
                    }
                if (r >= 0) {
                    int w = 0;
                    for (x = 0; x < nfree; x++)
                        if (free_par[x] != r && free_par[x] != r + 1) free_par[w++] = free_par[x];
                    nfree = w;
                    {
                        Var *v = var_new(ln.name, ln.ty, "reg");
                        v->has_reg = 1; v->reg = r;
                        map_put(&g->vars, ln.name, v);
                        reg_add(g, r);
                        if (nruses < 160) { ruses[nruses].reg = r; ruses[nruses].sz = ln.ty->size; ruses[nruses].scope = ln.scope; nruses++; } reg_add(g, r + 1);
                        if (nruses < 160) { ruses[nruses].reg = r; ruses[nruses].sz = 4; ruses[nruses].scope = ln.scope; nruses++; }
                    }
                    continue;
                }
            }
            if (ln.ty->size == 4) {
                int found = 0, wr;
                for (i = 0; i < 4; i++) {
                    wr = wordsave[i];
                    if (!reg_has(g, wr) && !reg_has(g, wr - 1) && wr - 1 >= 6) { found = 1; break; }
                }
                if (!found) {
                    /* LHOMEFB: a long parameter left without a saved register pair stays homed on the user stack
                     * (a register parameter is pushed at entry, high word first, as a single-use one) */
                    if (F.LHOMEFB && promoted && pi >= 0) {
                        if (!promo[pi].is_stk) {
                            int pr = promo[pi].reg;
                            Var *v = var_new(ln.name, ln.ty, "home");
                            v->has_reg = 1; v->reg = pr;
                            reg_del(g, pr); reg_del(g, pr + 1);
                            map_put(&g->vars, ln.name, v);
                            strs_add(&g->homed, ln.name);
                            home_add(g, pr); home_add(g, pr + 1);
                        }
                        continue;
                    }
                    cc_raise("StopIteration");
                }
                r = wr - 1;
                if (g->nsaved + 2 > 24) cc_raise("out of saved registers");
                g->saved[g->nsaved++] = r + 1;
                g->saved[g->nsaved++] = r;
                if (F.LPROMO && promoted && pi >= 0 && !promo[pi].is_stk && g->nmoves + 2 <= 40) {
                    /* LPROMO: a long register parameter promoted to a saved pair is moved there word by word */
                    int w;
                    reg_del(g, promo[pi].reg);
                    reg_del(g, promo[pi].reg + 1);
                    for (w = 0; w < 2; w++) {
                        g->moves[g->nmoves].dst = r + w;
                        g->moves[g->nmoves].is_stk = 0;
                        g->moves[g->nmoves].src = promo[pi].reg + w;
                        g->moves[g->nmoves].stk = promo[pi].name;
                        g->nmoves++;
                    }
                }
                {
                    Var *v = var_new(ln.name, ln.ty, "reg");
                    v->has_reg = 1; v->reg = r;
                    map_put(&g->vars, ln.name, v);
                    reg_add(g, r); reg_add(g, r + 1);
                    if (nruses < 160) { ruses[nruses].reg = r; ruses[nruses].sz = 4; ruses[nruses].scope = ln.scope; nruses++; }
                }
                continue;
            }
            if (ln.ty->size == 1) {
                r = -1;
                for (i = 0; i < 2; i++) if (!reg_has(g, bytesave[i])) { r = bytesave[i]; break; }
                if (r < 0 && F.BYTELEAF && !g->has_calls && nfree) {
                    r = free_par[0];
                    memmove(free_par, free_par + 1, (size_t)(--nfree) * sizeof(int));
                    {
                        Var *v = var_new(ln.name, ln.ty, "reg");
                        v->has_reg = 1; v->reg = r;
                        map_put(&g->vars, ln.name, v);
                        reg_add(g, r);
                    }
                    continue;
                }
                if (r < 0 && F.BYTE8) {
                    int seq[4], ns = 0;
                    if (F.BYTE8R) { seq[0] = 8; seq[1] = 9; ns = 2; }
                    else { seq[0] = 9; seq[1] = 8; seq[2] = 7; seq[3] = 6; ns = 4; }
                    for (i = 0; i < ns; i++)
                        if (!reg_has(g, seq[i]) && seq[i] >= 8) { r = seq[i]; break; }
                }
                if (r < 0 && F.HOMEOVF && F.HOMEB && promoted && pi >= 0 && !promo[pi].is_stk) {
                    Var *v = var_new(ln.name, ln.ty, "home");
                    reg_del(g, promo[pi].reg);
                    v->has_reg = 1; v->reg = promo[pi].reg;
                    map_put(&g->vars, ln.name, v);
                    strs_add(&g->homed, ln.name);
                    home_add(g, promo[pi].reg);
                    strs_add(&g->ovf_homes, ln.name);
                    continue;
                }
                if (r < 0) cc_raise("out of byte registers");
                if (g->nsaved >= 24) cc_raise("out of saved registers");
                g->saved[g->nsaved++] = r;
            } else if (!g->has_calls && nfree) {
                r = free_par[0];
                memmove(free_par, free_par + 1, (size_t)(--nfree) * sizeof(int));
            } else {
                r = -1;
                for (i = 0; i < 4; i++) if (!reg_has(g, wordsave[i])) { r = wordsave[i]; break; }
                if (r < 0 && F.HOMEOVF && promoted && pi >= 0 && !promo[pi].is_stk && ln.ty->size == 2) {
                    Var *v = var_new(ln.name, ln.ty, "home");
                    reg_del(g, promo[pi].reg);
                    v->has_reg = 1; v->reg = promo[pi].reg;
                    map_put(&g->vars, ln.name, v);
                    strs_add(&g->homed, ln.name);
                    home_add(g, promo[pi].reg);
                    strs_add(&g->ovf_homes, ln.name);
                    continue;
                }
                if (r < 0) cc_raise("out of saved registers");
                if (g->nsaved >= 24) cc_raise("out of saved registers");
                g->saved[g->nsaved++] = r;
            }
            if (promoted && pi >= 0) {
                if (!promo[pi].is_stk) reg_del(g, promo[pi].reg);
                if (g->nmoves < 40) {
                    g->moves[g->nmoves].dst = r;
                    g->moves[g->nmoves].is_stk = promo[pi].is_stk;
                    g->moves[g->nmoves].src = promo[pi].reg;
                    g->moves[g->nmoves].stk = promo[pi].name;
                    g->nmoves++;
                }
            }
            {
                Var *v = var_new(ln.name, ln.ty, "reg");
                v->has_reg = 1; v->reg = r;
                map_put(&g->vars, ln.name, v);
                reg_add(g, r);
                if (nruses < 160) { ruses[nruses].reg = r; ruses[nruses].sz = ln.ty->size; ruses[nruses].scope = ln.scope; nruses++; }
            }
        }
    }
    g->busy = (uint16_t)(g->busy | g->regvars);
    g->fn_far = strncmp(g->fname, "n_", 2) != 0;
    if (F.FNDIST && map_has(&g_fndist, g->fname))
        g->fn_far = strcmp(map_get(&g_fndist, g->fname), "far") == 0;
    g_out_raw(g, cc_strf("; %s", g->fname));
    {
        if (F.ISRFRAME && fd->decl) {
            int k, is_isr = 0;
            const char *bank = "nobank";
            for (k = 0; k < fd->decl->nfuncspec; k++) {
                const char *fs = fd->decl->funcspec[k];
                if (strcmp(fs, "_interrupt") == 0) is_isr = 1;
                else if (strncmp(fs, "_using:", 7) == 0) bank = fs + 7;
            }
            if (is_isr) g->isr = bank;
        }
        if (g->isr) {
            char up[32];
            int k;
            snprintf(up, sizeof up, "%s", g->isr);
            for (k = 0; up[k]; k++) up[k] = (char)toupper((unsigned char)up[k]);
            if (strcmp(g->isr, "nobank") != 0) {
                g_emitf(g, "mov [0x%s], r0", up);
                g_emitf(g, "scxt CP, #0x%s", up);
            }
            {
                NVec ops;
                int oi;
                g->isr_md = g->has_calls;
                if (!g->isr_md) {
                    nvec_init(&ops);
                    finder_collect(fd->body, NK_BinaryOp, &ops);
                    for (oi = 0; oi < ops.n; oi++) {
                        const char *op = ops.p[oi]->op;
                        if (op && (!strcmp(op, "*") || !strcmp(op, "/") || !strcmp(op, "%"))) {
                            g->isr_md = 1;
                            break;
                        }
                    }
                    if (!g->isr_md) {
                        nvec_init(&ops);
                        finder_collect(fd->body, NK_Assignment, &ops);
                        for (oi = 0; oi < ops.n; oi++) {
                            const char *op = ops.p[oi]->op;
                            if (op && (!strcmp(op, "*=") || !strcmp(op, "/=") || !strcmp(op, "%="))) {
                                g->isr_md = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (g->isr_md) g_emit(g, "scxt MDC, #0x0000");
            if (strcmp(g->isr, "nobank") != 0) {
                g_emit(g, "push DPP0"); g_emitf(g, "mov DPP0, #0x%04X", DPP[0] & 0xFFFF);
                g_emit(g, "push DPP2"); g_emitf(g, "mov DPP2, #0x%04X", DPP[2] & 0xFFFF);
            }
            if (g->isr_md) { g_emit(g, "push MDL"); g_emit(g, "push MDH"); }
        }
    }
    {
        int hregs[16], nh = 0, hr;
        for (i = 0; i < g->homed.n; i++) {
            Var *v = map_get(&g->vars, g->homed.s[i]);
            if (!v) continue;
            if (!in_list(hregs, nh, v->reg) && nh < 16) hregs[nh++] = v->reg;
            if (v->ty && v->ty->size == 4 && !in_list(hregs, nh, v->reg + 1) && nh < 16) hregs[nh++] = v->reg + 1;
        }
        for (i = 1; i < nh; i++) {
            int k = hregs[i];
            j = i;
            while (j > 0 && hregs[j - 1] > k) { hregs[j] = hregs[j - 1]; j--; }
            hregs[j] = k;
        }
        for (i = nh - 1; i >= 0; i--) g_emitf(g, "mov [-r0], r%d", hregs[i]);
        {
            int me = 0;
            if ((g->fname[0] == 'f' || g->fname[0] == 'n') && g->fname[1] == '_' && strlen(g->fname) == 7) {
                int ok = 1, k;
                for (k = 2; k < 7; k++) if (!isxdigit((unsigned char)g->fname[k])) ok = 0;
                if (ok && hex4(g->fname + 2, &me)) {
                    /* 5 hex digits: the first is the high nibble, hex4 reads 4. Read all 5. */
                    int v = 0;
                    ok = 1;
                    for (k = 2; k < 7; k++) {
                        char c = g->fname[k];
                        int d = (c <= '9') ? c - '0' : (c >= 'a' ? c - 'a' + 10 : c - 'A' + 10);
                        v = (v << 4) | d;
                    }
                    me = v;
                    g->boot_save = F.BOOTSAVE && me >= 0x8000 && me < 0xC000;   /* the loader module, 0x08000-0x0BFFF */
                }
            }
        }
        {
            int rs[24], n = g->nsaved;
            for (i = 0; i < n; i++) rs[i] = g->saved[i];
            if (!g->boot_save) {
                for (i = 1; i < n; i++) {
                    int k = rs[i];
                    j = i;
                    while (j > 0 && rs[j - 1] < k) { rs[j] = rs[j - 1]; j--; }
                    rs[j] = k;
                }
            } else {
                for (i = 1; i < n; i++) {
                    int k = rs[i];
                    j = i;
                    while (j > 0 && rs[j - 1] > k) { rs[j] = rs[j - 1]; j--; }
                    rs[j] = k;
                }
            }
            for (i = 0; i < n; i++) g_emitf(g, "mov [-r0], r%d", rs[i]);
        }
        g->fsize = 0;
        for (i = 0; i < g->frame.n; i++) {
            Var *v = map_get(&g->vars, g->frame.s[i]);
            int sz = v && v->ty ? v->ty->size : 2;
            if (F.LOCARR && v && v->ty && strcmp(v->ty->kind, "array") == 0) sz = (v->ty->nbytes + 1) & ~1;
            if (!F.FRPACKB && sz < 2) sz = 2;
            if (F.FRPACKB && sz >= 2 && (g->fsize & 1)) g->fsize++;
            g->fsize += sz;
        }
        if (F.FRPACKB && (g->fsize & 1)) g->fsize++;
        if (g->frame.n) g_emitf(g, "sub r0, #%d", g->fsize);
        for (i = 0; i < g->homed.n; i++) {
            Var *v = map_get(&g->vars, g->homed.s[i]);
            int idx = 0;
            if (!v) continue;
            for (hr = 0; hr < nh; hr++) if (hregs[hr] == v->reg) idx = hr;
            v->has_addr = 1;
            v->addr = g->fsize + 2 * g->nsaved + 2 * idx;
        }
        for (i = 0; i < g->ovf_homes.n; i++) {
            Var *ov = map_get(&g->vars, g->ovf_homes.s[i]);
            Var *nv;
            if (!ov) continue;
            nv = var_new(ov->name, ov->ty, "mem");
            nv->has_addr = 1;
            nv->addr = 0x10000 + ov->addr;
            nv->frame = 1;
            nv->has_live = 1;
            nv->live_reg = ov->reg;
            nv->has_reg = 1;
            nv->reg = ov->reg;
            map_put(&g->vars, ov->name, nv);
        }
        for (i = 0; i < g->stackpar.n; i++) {
            Var *v = map_get(&g->stackvars, g->stackpar.s[i]);
            if (!v) continue;
            v->has_addr = 1;
            v->addr = g->fsize + 2 * g->nsaved + 2 * nh + v->soff;
        }
        if (F.PROMO_USES && g->nmoves > 1) {
            for (i = 1; i < g->nmoves; i++) {
                Move key = g->moves[i];
                int kk = key.is_stk ? 99 : (F.MOVEDST ? key.dst : key.src);
                j = i;
                while (j > 0) {
                    Move *p = &g->moves[j - 1];
                    int pk = p->is_stk ? 99 : (F.MOVEDST ? p->dst : p->src);
                    if (pk <= kk) break;
                    g->moves[j] = *p;
                    j--;
                }
                g->moves[j] = key;
            }
        }
        for (i = 0; i < g->nmoves; i++) {
            Move *m = &g->moves[i];
            if (m->is_stk) {
                Var *sv = map_get(&g->stackvars, m->stk);
                if (!sv || !sv->ty || sv->ty->size != 2) cc_raise("non-word stack parameter in a register");
                g_emitf(g, "mov r%d, [r0+#0x%04X]", m->dst, sv->addr);
            } else g_emitf(g, "mov r%d, r%d", m->dst, m->src);
        }
        /* PMOVFL: the last parameter move of the prologue sets the flags of its register */
        if (F.PMOVFL && g->nmoves > 0 && !g->moves[g->nmoves - 1].is_stk) {
            /* a word parameter only: a byte parameter's move leaves flags of the whole word */
            int dr = g->moves[g->nmoves - 1].dst, k, word = 0;
            for (k = 0; k < g->vars.n; k++) {
                Var *pv = g->vars.vals[k];
                if (pv && pv->has_reg && pv->reg == dr && pv->ty && pv->ty->size == 2) word = 1;
            }
            if (word) {
                g->has_flags = 1;
                g->flags_reg = dr;
            }
        }
    }
    /* drop const pointers to volatile data */
    {
        int w = 0;
        for (i = 0; i < g->const_ptrs.n; i++) {
            Var *v = map_get(&g->vars, g->const_ptrs.keys[i]);
            if (v && v->ty && ty_is_ptr(v->ty) && v->ty->base && v->ty->base->is_vol) continue;
            g->const_ptrs.keys[w] = g->const_ptrs.keys[i];
            g->const_ptrs.vals[w] = g->const_ptrs.vals[i];
            w++;
        }
        g->const_ptrs.n = w;
    }
    g->endlab = NULL;
    g_stmt(g, fd->body);
    if (g->endlab) {
        g_label(g, g->endlab);
        epilogue(g);
    } else {
        int li = g->nout - 1;
        if (F.NOEPI) while (li >= 0 && g->out[li][strlen(g->out[li]) - 1] == ':' && !label_referenced(g, g->out[li], li)) li--;
        if (!(li >= 0 && (starts(lstrip(g->out[li]), "rets") || starts(lstrip(g->out[li]), "ret") ||
              (F.NOEPI && (starts(lstrip(g->out[li]), "jmpa cc_UC") || starts(lstrip(g->out[li]), "jmpr cc_UC")))))) {
            epilogue(g);
        }
    }
    if (nlines) *nlines = g->nout;
    return g->out;
}
