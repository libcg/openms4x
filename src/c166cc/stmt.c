#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* MEMSETI: memset(d, c, n) with a constant count n is inline, the STRUCTCPY loop with a byte value:
 * the destination, the value, then the count (r2 when free) */
static int memset_inline(Gen *g, Node *e) {
    Node *a0, *a1, *a2;
    int n = 0, rd, rv, rc;
    char *body, *test;
    if (!e->args || !(a0 = e->args->exprs) || !(a1 = a0->next) || !(a2 = a1->next) || a2->next) return 0;
    if (!cval(a2, &n) || n <= 0) return 0;
    rd = g_to_some_reg(g, g_expr(g, a0, 2, -1, 0), 2, 0);
    busy_add(g, rd);
    rv = g_to_some_reg(g, g_expr(g, a1, 1, -1, 1), 1, 0);
    busy_add(g, rv);
    if (!busy_has(g, 2) && !reg_has(g, 2) && !(F.MEMSETLEAF && cache_get(g, 2))) {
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
    g_emitf(g, "movb [r%d], %s", rd, cc_rname(rv, 1));
    g_emitf(g, "add r%d, #1", rd);
    g_label(g, test);
    g_emitf(g, "cmpd1 r%d, #0", rc);
    g_emitf(g, "jmpr cc_NE, %s", body);
    g_clobber(g, rd);
    g_clobber(g, rc);
    g_free(g, op_reg(rc, 2));
    g_free(g, op_reg(rv, 1));
    g_free(g, op_reg(rd, 2));
    cache_drop_vars(g);
    g->has_flags = 0;
    return 1;
}

static char *lab_alias(const char *end, char rep) {
    char buf[64];
    size_t o = 0;
    const char *p = end ? end : "";
    while (*p && o + 2 < sizeof buf) {
        if (p[0] == '_' && p[1] == 'L') {
            buf[o++] = '_';
            buf[o++] = rep;
            p += 2;
        } else buf[o++] = *p++;
    }
    buf[o] = 0;
    return cc_strdup(buf);
}

static const char *stmt_lstrip(const char *s) {
    while (s && (*s == ' ' || *s == '\t')) s++;
    return s ? s : "";
}

static int stmt_starts(const char *s, const char *p) {
    size_t n = strlen(p);
    return strncmp(s, p, n) == 0;
}

static int hexdig(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

static void split_op_dst(const char *line, char *op, size_t op_n, char *dst, size_t dst_n) {
    const char *t = stmt_lstrip(line);
    const char *sp = strchr(t, ' ');
    const char *rest, *comma;
    size_t n;
    if (!sp) {
        snprintf(op, op_n, "%s", t);
        dst[0] = 0;
        return;
    }
    n = (size_t)(sp - t);
    if (n >= op_n) n = op_n - 1;
    memcpy(op, t, n);
    op[n] = 0;
    rest = sp + 1;
    while (*rest == ' ' || *rest == '\t') rest++;
    comma = strchr(rest, ',');
    n = comma ? (size_t)(comma - rest) : strlen(rest);
    while (n && (rest[n - 1] == ' ' || rest[n - 1] == '\t')) n--;
    if (n >= dst_n) n = dst_n - 1;
    memcpy(dst, rest, n);
    dst[n] = 0;
}

static int dst_regn(const char *dst, int n) {
    char b[16];
    snprintf(b, sizeof b, "r%d", n);
    if (strcmp(dst, b) == 0) return 1;
    snprintf(b, sizeof b, "rl%d", n);
    if (strcmp(dst, b) == 0) return 1;
    snprintf(b, sizeof b, "rh%d", n);
    return strcmp(dst, b) == 0;
}

static int dst_fd_word(const char *dst) {
    if (*dst == '[') dst++;
    return dst[0] == '0' && dst[1] == 'x' && (dst[2] == 'F' || dst[2] == 'f') &&
           (dst[3] == 'D' || dst[3] == 'd') && hexdig(dst[4]) && hexdig(dst[5]);
}

static int dst_ind_reg(const char *dst) {
    if (*dst != '[') return 0;
    dst++;
    if (*dst == '-') dst++;
    if (*dst != 'r') return 0;
    dst++;
    return *dst >= '0' && *dst <= '9';
}

static int op_skips_hazard(const char *op) {
    return stmt_starts(op, "cmp") || stmt_starts(op, "j") || stmt_starts(op, "bcmp") ||
           stmt_starts(op, "atomic") || stmt_starts(op, "ext") || stmt_starts(op, "nop") ||
           stmt_starts(op, "mul") || stmt_starts(op, "div") || stmt_starts(op, "ret");
}

static int bfld_same_word(const char *line, int addr) {
    char pat[40];
    const char *t = stmt_lstrip(line);
    snprintf(pat, sizeof pat, "bfldh 0x%04X,", addr & 0xFFFF);
    if (stmt_starts(t, pat)) return 1;
    snprintf(pat, sizeof pat, "bfldl 0x%04X,", addr & 0xFFFF);
    return stmt_starts(t, pat);
}

static void note_divs(Gen *g, Node *s) {
    NVec v;
    int i;
    g->nstmt_divs = 0;
    if (!F.DIVK || !s) return;
    nvec_init(&v);
    finder_collect(s, NK_BinaryOp, &v);
    for (i = 0; i < v.n && g->nstmt_divs < 40; i++) {
        Node *b = v.p[i];
        int c = 0;
        if (b->op && (strcmp(b->op, "/") == 0 || strcmp(b->op, "%") == 0) && cval(b->right, &c))
            g->stmt_divs[g->nstmt_divs++] = c & 0xFFFF;
    }
}

void g_expr_stmt(Gen *g, Node *e) {
    if (!e) return;
    if (nk(e, NK_Assignment)) {
        g_assignment(g, e);
        if (F.CRVB && e->op && strcmp(e->op, "=") == 0 && nk(e->lvalue, NK_ID) &&
            nk(e->rvalue, NK_FuncCall) && e->lvalue->name) {
            Var *v = g_lookup(g, e->lvalue->name);
            if (v && strcmp(v->where, "reg") == 0 && v->ty && v->ty->size == 2 && v->reg >= 8 && g->nout) {
                const char *last = g->out[g->nout - 1];
                char expect[32];
                while (*last == ' ' || *last == '\t') last++;
                snprintf(expect, sizeof expect, "mov r%d, r4", v->reg);
                if (strcmp(last, expect) == 0) {
                    g->has_crv = 1;
                    g->crv_reg = v->reg;
                    g->crv_from = 4;
                    g->crv_line = g->nout;
                }
            }
        }
        return;
    }
    if (nk(e, NK_UnaryOp) && e->op &&
        (!strcmp(e->op, "p++") || !strcmp(e->op, "++") || !strcmp(e->op, "p--") || !strcmp(e->op, "--"))) {
        g_incdec(g, e->expr, strchr(e->op, '+') ? 1 : -1);
        return;
    }
    if (nk(e, NK_FuncCall)) {
        Node *nm = e->name_n;
        if (F.MEMSETI && nk(nm, NK_ID) && nm->name && strcmp(nm->name, "memset") == 0 && memset_inline(g, e)) return;
        if (nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_nop") == 0) {
            g_emit(g, "nop");
            if (F.NOPLONG) g_out_raw(g, "; NOPLONG");
            if (F.NOPKILL) cache_clear(g);
            return;
        }
        if (nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_srvwdt") == 0) { g_emit(g, "srvwdt"); return; }
        if (F.TRAPI && nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_trap") == 0 && e->args && e->args->exprs) {
            /* TRAPI: _trap(n), n a constant 0..0x7F, is the software interrupt `trap #n`; the register cache is
             * kept (069 f_6184E 0x61B32: rl4 still holds i_FC4D after `trap #0x68; trap #0x69`, the store of 5
             * goes through rl5) */
            int k = -1;
            if (!e->args->exprs->next && cval(e->args->exprs, &k) && k >= 0 && k <= 0x7F) {
                g_emitf(g, "trap #0x%02X", k);
                return;
            }
        }
        if (nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_srst") == 0) {
            if (F.SRSTLONG && opt_true(g, "srstlong")) {
                /* SRSTLONG: a conditional jump forward over the software reset is long (jmpa) */
                int i, j;
                for (i = g->nout - 1; i >= 0; i--) {
                    char lab[64];
                    const char *t = g->out[i];
                    const char *c = strstr(t, "jmpr cc_");
                    int defined = 0;
                    if (!c || strstr(t, "cc_UC")) continue;
                    if (sscanf(strchr(c, ',') ? strchr(c, ',') + 1 : "", " %63s", lab) != 1) continue;
                    for (j = 0; j < g->nout; j++) {
                        size_t n = strlen(lab);
                        if (!strncmp(g->out[j], lab, n) && g->out[j][n] == ':') defined = 1;
                    }
                    if (!defined) {
                        char *s = cc_strdup(t);
                        char *q = strstr(s, "jmpr");
                        memcpy(q, "jmpa", 4);
                        g->out[i] = s;
                    }
                    /* SRSTALL: every open forward conditional jump, not only the last conditional jump */
                    if (!F.SRSTALL) break;
                }
            }
            g_emit(g, "srst");
            return;
        }
        if (nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_atomic") == 0) {
            int n = 0;
            if (!e->args || !e->args->exprs || !cval(e->args->exprs, &n)) cc_raise("atomic");
            g_emitf(g, "atomic #%d", n);
            return;
        }
        if (nk(nm, NK_ID) && nm->name && strcmp(nm->name, "_bfld") == 0) {
            Node *a = NULL, *mn = NULL, *vn = NULL;
            Var *bv;
            int mask = 0, val = 0, addr, n0, sh;
            if (e->args) a = e->args->exprs;
            if (a) mn = a->next;
            if (mn) vn = mn->next;
            if (!a || !mn || !vn || !nk(a, NK_ID) || !cval(mn, &mask) || !cval(vn, &val))
                cc_raise("_bfld");
            bv = g_lookup(g, a->name);
            addr = bv->addr;
            n0 = g->nout;
            for (sh = 8; sh >= 0; sh -= 8) {
                const char *part = sh ? "bfldh" : "bfldl";
                int mb = (mask >> sh) & 0xFF;
                int b3 = strcmp(part, "bfldl") == 0 ? mb : ((val >> sh) & 0xFF);
                if (!mb) continue;
                if (addr >= 0xF000 && addr < 0xF200)
                    g_emit(g, "extr #1");
                else if (opt_true(g, "cpu21"))
                    g_emit(g, "atomic #1");
                else if (opt_true(g, "cpu21s") && g_cpu21_hazard(g, b3))
                    g_emit(g, "atomic #1");
                else if (F.BFLDADJ && addr >= 0xFD00 && addr < 0xFE00 && g->nout == n0 && g->nout &&
                         bfld_same_word(g->out[g->nout - 1], addr))
                    g_emit(g, "atomic #1");
                g_emitf(g, "%s 0x%04X, #0x%02X, #0x%02X", part, addr & 0xFFFF, mb, (val >> sh) & 0xFF);
            }
            return;
        }
        g_call(g, e);
        return;
    }
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        if (v->ty && v->ty->is_vol) {
            g_emitf(g, "mov ONES, [0x%04X]", v->addr & 0xFFFF);
            return;
        }
    }
    if (nk(e, NK_ExprList)) {
        Node *x;
        for (x = e->exprs; x; x = x->next) g_expr_stmt(g, x);
        return;
    }
    cc_raise("unsupported expression statement %s", nk_name(e->kind));
}

static int scr_const_asg(Node *s, const char *name, int *out) {
    NVec asg, uns;
    int i, nmatch = 0, c = 0, good = 0;
    nvec_init(&asg);
    finder_collect(s, NK_Assignment, &asg);
    for (i = 0; i < asg.n; i++) {
        Node *a = asg.p[i];
        if (!a->lvalue || !nk(a->lvalue, NK_ID) || !a->lvalue->name || strcmp(a->lvalue->name, name) != 0)
            continue;
        nmatch++;
        if (nmatch == 1 && a->op && strcmp(a->op, "=") == 0 && cval(a->rvalue, &c)) good = 1;
        else good = 0;
    }
    if (nmatch != 1 || !good) return 0;
    nvec_init(&uns);
    finder_collect(s, NK_UnaryOp, &uns);
    for (i = 0; i < uns.n; i++) {
        Node *u = uns.p[i];
        if (!u->op || !u->expr || !nk(u->expr, NK_ID) || !u->expr->name || strcmp(u->expr->name, name) != 0)
            continue;
        if (!strcmp(u->op, "p++") || !strcmp(u->op, "p--") || !strcmp(u->op, "++") || !strcmp(u->op, "--"))
            return 0;
    }
    *out = c;
    return 1;
}

/* SCRCMPDEAD helpers: does a subtree mention a name */
static int smention(Node *e, const char *n) {
    for (; e; e = e->next) {
        if (nk(e, NK_ID) && e->name && !strcmp(e->name, n)) return 1;
        if (smention(e->left, n) || smention(e->right, n) || smention(e->expr, n) || smention(e->cond, n) ||
            smention(e->iftrue, n) || smention(e->iffalse, n) || smention(e->lvalue, n) || smention(e->rvalue, n) ||
            smention(e->name_n, n) || smention(e->subscript, n) || smention(e->args, n) || smention(e->block, n) ||
            smention(e->init, n) || smention(e->stmt, n) || smention(e->exprs, n) || smention(e->stmts, n) ||
            smention(e->next_for, n))
            return 1;
    }
    return 0;
}
static Node *scr_strip_cast(Node *e) { while (nk(e, NK_Cast)) e = e->expr; return e; }
/* the first statement after the declarations is an if comparing (== or !=) exactly the block's two scratch
   locals, and they are used nowhere else in the block: return that if */
static Node *scr_cmp_dead(Node *s, char **names, int nh) {
    Node *x, *c, *l, *r;
    int k, seen = 0;
    for (x = s->block; x && (nk(x, NK_Decl) || nk(x, NK_DeclList)); x = x->next) ;
    if (!x || !nk(x, NK_If)) return NULL;
    c = x->cond;
    if (!nk(c, NK_BinaryOp) || !c->op || !(!strcmp(c->op, "==") || !strcmp(c->op, "!="))) return NULL;
    l = scr_strip_cast(c->left); r = scr_strip_cast(c->right);
    if (!nk(l, NK_ID) || !nk(r, NK_ID)) return NULL;
    for (k = 0; k < nh; k++) {
        if (!strcmp(l->name, names[k]) || !strcmp(r->name, names[k])) seen++;
        if (smention(x->iftrue, names[k]) || smention(x->iffalse, names[k]) || smention(x->next, names[k])) return NULL;
    }
    return seen == nh && nh == 2 ? x : NULL;
}

static void s_compound(Gen *g, Node *s) {
    Node *x;
    ScrBlock *sb = NULL;
    int k, nh = 0;
    int held_r[24], held_sz[24];
    char *held_n[24];
    for (k = 0; k < g->nscr; k++)
        if (g->scr[k].blk == s) sb = &g->scr[k];
    if (sb) {
        for (k = 0; k < sb->n; k++) {
            Type *lt = sb->types[k];
            int r;
            Var *v;
            if (F.SCRLONG && lt && lt->size == 4) {
                LVal lp = g_lalloc(g, -1);
                v = var_new(sb->names[k], lt, "reg");
                v->has_reg = 1;
                v->reg = lp.lo;
                map_put(&g->vars, sb->names[k], v);
                reg_add(g, lp.lo);
                reg_add(g, lp.hi);
                held_r[nh] = lp.lo;
                held_sz[nh] = 4;
                held_n[nh] = sb->names[k];
                nh++;
                continue;
            }
            if (!lt || (lt->size != 1 && lt->size != 2))
                cc_raise("scratch local of size %d", lt ? lt->size : 0);
            r = g_alloc(g, lt->size, 0, 1);
            busy_add(g, r);
            g_clobber(g, r);
            v = var_new(sb->names[k], lt, "reg");
            v->has_reg = 1;
            v->reg = r;
            map_put(&g->vars, sb->names[k], v);
            reg_add(g, r);
            held_r[nh] = r;
            held_sz[nh] = lt->size;
            held_n[nh] = sb->names[k];
            nh++;
        }
    }
    {
    /* SCRCMPDEAD: scratch locals that only feed the compare of the block's if are free once it is evaluated
       (f_15CA8 0x15CD2: mov r4, [lim]; mov r5, [cal]; cmp r4, r5; then movb rl4, #0x80 in the arm) */
    Node *sv_if = g->scrdead_if, *dif = NULL;
    int sv_n = g->scrdead_n, sv_r[24], released = 0;
    memcpy(sv_r, g->scrdead_r, sizeof sv_r);
    if (F.SCRCMPDEAD && nh && (dif = scr_cmp_dead(s, held_n, nh))) {
        g->scrdead_if = dif; g->scrdead_n = nh;
        for (k = 0; k < nh; k++) g->scrdead_r[k] = held_r[k];
    }
    for (x = s->block; x; x = x->next) {
        g->next_stmt = x->next;
        g_stmt(g, x);
    }
    if (dif && g->scrdead_if == NULL) released = 1;
    g->scrdead_if = sv_if; g->scrdead_n = sv_n; memcpy(g->scrdead_r, sv_r, sizeof sv_r);
    if (released) return;
    }
    for (k = 0; k < nh; k++) {
        int c = 0;
        if (held_sz[k] == 4) {
            reg_del(g, held_r[k]);
            reg_del(g, held_r[k] + 1);
            busy_del(g, held_r[k]);
            busy_del(g, held_r[k] + 1);
            continue;
        }
        reg_del(g, held_r[k]);
        busy_del(g, held_r[k]);
        if (F.SCRCONST && scr_const_asg(s, held_n[k], &c)) {
            int mask = held_sz[k] == 1 ? 0xFF : 0xFFFF;
            cache_put_const(g, held_r[k], c & mask, held_sz[k], NULL, 0, g->stmt_no);
        }
    }
}

static void bitdisc(Gen *g, Node *e) {
    while (nk(e, NK_Cast)) e = e->expr;
    if (nk(e, NK_ID)) {
        Var *v = g_lookup(g, e->name);
        /* VOLREAD: a discarded read of a volatile word in memory (a receive buffer drained) is a move to ONES */
        if (F.VOLREAD && v && v->ty && v->ty->is_vol && v->ty->size == 2 && strcmp(v->where, "mem") == 0 &&
            !v->has_page && !v->frame) {
            g_emitf(g, "mov ONES, [0x%04X]", v->addr & 0xFFFF);
            return;
        }
        /* VOLREADB: a discarded read of a volatile byte in memory is a load into a free scratch byte register */
        if (F.VOLREADB && v && v->ty && v->ty->is_vol && v->ty->size == 1 && !ty_is_bit(v->ty) &&
            strcmp(v->where, "mem") == 0 && !v->has_page && !v->frame) {
            int r = g_alloc(g, 1, 0, 0);
            g_emitf(g, "movb %s, [0x%04X]", cc_rname(r, 1), v->addr & 0xFFFF);
            g_clobber(g, r);
            g_free(g, op_reg(r, 1));
            return;
        }
        if (!v || !v->ty || !ty_is_bit(v->ty)) cc_raise("unsupported statement ID");
        g_emitf(g, "bmov PSW.6, 0x%04X.%d", v->addr & 0xFFFF, v->bit);
        return;
    }
    if (nk(e, NK_BinaryOp) && e->op && (!strcmp(e->op, "||") || !strcmp(e->op, "&&"))) {
        char *l = g_newlab(g);
        g_cond(g, e->left, l, strcmp(e->op, "||") == 0, NULL);
        bitdisc(g, e->right);
        g_label(g, l);
        return;
    }
    cc_raise("unsupported statement %s", nk_name(e->kind));
}

static void s_return(Gen *g, Node *s) {
    if (s->expr) {
        int c = 0;
        if (g->rettype && ty_is_bit(g->rettype) && cval(s->expr, &c)) {
            g_emit(g, c ? "bset PSW.6" : "bclr PSW.6");
        } else if (g->rettype && ty_is_bit(g->rettype) && nk(s->expr, NK_BinaryOp) && s->expr->op &&
                   (!strcmp(s->expr->op, "==") || !strcmp(s->expr->op, "!=")) &&
                   cval(s->expr->right, &c) && c == 0 && !g_bit_leaf(g, s->expr).ok) {
            (void)g_cond_leaf(g, s->expr);
            g_emitf(g, "%s PSW.6, PSW.3", strcmp(s->expr->op, "!=") == 0 ? "bmovn" : "bmov");
        } else if (g->rettype && ty_is_bit(g->rettype)) {
            char *f, *e, *nxt;
            (void)g_newlab(g);
            f = g_newlab(g);
            e = lab_alias(g_newlab(g), 'K');
            nxt = g_newlab(g);
            g_R(g, s->expr, nxt, f, 1, 0);
            g_soft_label(g, nxt);
            g_emit(g, "bset PSW.6");
            g_emitf(g, "jmpr cc_UC, %s", e);
            g_label(g, f);
            g_emit(g, "bclr PSW.6");
            g_label(g, e);
        } else if (g->rettype && g->rettype->size == 4) {
            g_lfree(g, g_lpair(g, s->expr, 4));
        } else {
            int rsz = (g->rettype && g->rettype->size) ? g->rettype->size : 2;
            Op op = g_expr(g, s->expr, rsz, 4, rsz == 1);
            g_to_reg(g, op, 4, rsz, g->ret_zo && rsz == 2);
        }
    }
    if (F.ONE_EXIT && (g->nsaved || g->homed.n || g->frame.n)) {
        if (!g->endlab) g->endlab = g_newlab(g);
        g_emitf(g, "jmpr cc_UC, %s", g->endlab);
        return;
    }
    /* epilogue is static in gen.c. A return emits rets by calling the same
       sequence the function tail uses: jump to endlab when one exists, and
       otherwise the function tail emits the epilogue because the last line
       is not yet a return. Emit the return here by setting endlab only when
       registers are restored. A leaf return falls through to the shared tail
       when this is the last statement; an earlier return must emit rets. */
    g_emit(g, g->fn_far ? "rets" : "ret");
}

static Node *only_stmt(Node *body) {
    if (body && nk(body, NK_Compound) && body->block && !body->block->next) return body->block;
    return body;
}

static int empty_stmt(Node *s) {
    return nk(s, NK_Empty) || (nk(s, NK_Compound) && !s->block);
}

static int ends_comma_lab(const char *ln, const char *lab) {
    size_t n, m;
    if (!ln || !lab) return 0;
    n = strlen(ln);
    m = strlen(lab);
    return n >= m + 2 && ln[n - m - 2] == ',' && ln[n - m - 1] == ' ' && strcmp(ln + n - m, lab) == 0;
}

static int lab_used(Gen *g, const char *lab) {
    int i;
    char def[64];
    snprintf(def, sizeof def, "%s:", lab);
    for (i = 0; i < g->nout; i++) {
        if (strcmp(g->out[i], def) == 0 || ends_comma_lab(g->out[i], lab)) return 1;
    }
    return 0;
}

static int const_true_at_entry(Node *s) {
    Node *c, *cl;
    int a = 0, b = 0;
    if (!s || !s->cond || !s->init) return 0;
    c = s->cond;
    if (!nk(c, NK_BinaryOp) || !nk(c->right, NK_Constant) || !nk(s->init, NK_Assignment)) return 0;
    cl = nk(c->left, NK_Cast) ? c->left->expr : c->left;
    if (!nk(s->init->rvalue, NK_Constant) || !nk(cl, NK_ID) || !s->init->lvalue ||
        !nk(s->init->lvalue, NK_ID) || strcmp(cl->name, s->init->lvalue->name) != 0)
        return 0;
    if (!cval(s->init->rvalue, &a) || !cval(c->right, &b) || !c->op) return 0;
    if (!strcmp(c->op, "<")) return a < b;
    if (!strcmp(c->op, "<=")) return a <= b;
    if (!strcmp(c->op, "!=")) return a != b;
    if (!strcmp(c->op, ">")) return a > b;
    if (!strcmp(c->op, ">=")) return a >= b;
    return 0;
}

static int try_cmpi(Gen *g, Node *nxt, Node *cond, const char *top, const char *test) {
    Var *v;
    int c = 0, inc;
    if (!nxt || !nk(nxt, NK_UnaryOp) || !nxt->op || !nk(nxt->expr, NK_ID)) return 0;
    if (strcmp(nxt->op, "p++") && strcmp(nxt->op, "++") && strcmp(nxt->op, "p--") && strcmp(nxt->op, "--"))
        return 0;
    if (!cond || !nk(cond, NK_BinaryOp) || !cmp_op(cond->op) || !nk(cond->left, NK_ID) ||
        strcmp(cond->left->name, nxt->expr->name) != 0 || !cval(cond->right, &c))
        return 0;
    v = g_lookup(g, nxt->expr->name);
    if (!v || strcmp(v->where, "reg") != 0 || !v->ty || v->ty->size != 2 || v->reg < 10) return 0;
    if (strcmp(cond->op, "==") && strcmp(cond->op, "!=") && !v->ty->sign) return 0;
    if (lab_used(g, test)) return 0;
    inc = strchr(nxt->op, '+') != NULL;
    c = c - (inc ? 1 : -1);
    {
        Op imm = op_imm(c & 0xFFFF, 2, NULL);
        g_emitf(g, "%s %s, %s", inc ? "cmpi1" : "cmpd1", cc_rname(v->reg, 2), g_src_text(g, imm, 2, 1, 1));
    }
    g_clobber(g, v->reg);
    g_emitf(g, "jmpr %s, %s", cc_ccmap(cond->op, v->ty->sign), top);
    return 1;
}

static void s_if(Gen *g, Node *s) {
    Node *body = only_stmt(s->iftrue);
    char *lf;
    if (nk(body, NK_Break) && !s->iffalse && g->brk) {
        g_cond(g, s->cond, g->brk, 1, NULL);
        return;
    }
    if (F.CONTSTMT && nk(body, NK_Continue) && !s->iffalse && g->cont) {
        g_cond(g, s->cond, g->cont, 1, NULL);
        return;
    }
    if (nk(body, NK_Goto) && !s->iffalse) {
        g_cond(g, s->cond, cc_strf("_G_%s", body->name), 1, NULL);
        return;
    }
    if (F.RETJ && nk(body, NK_Return) && !body->expr && !s->iffalse && !g->nsaved && !g->homed.n && !g->frame.n) {
        if (!g->endlab) g->endlab = g_newlab(g);
        g_cond(g, s->cond, g->endlab, 1, NULL);
        return;
    }
    lf = g_newlab(g);
    if (F.EMPTYTHEN && empty_stmt(s->iftrue) && s->iffalse) {
        char *le = g_newlab(g);
        char *p = strstr(le, "_L");
        if (p) p[1] = 'E';
        g_cond(g, s->cond, lf, 0, NULL);
        g_emitf(g, "jmpr cc_UC, %s", le);
        g_label(g, lf);
        g_stmt(g, s->iffalse);
        g_label(g, le);
        return;
    }
    g_cond(g, s->cond, lf, 0, NULL);
    if (g->lbrclr && F.LBRCLR) { g->lbrclr = 0; cache_clear(g); }
    /* IFRELOAD (scoped pragma, next if only): after an if whose last condition term compares two plain
     * variables with <, >, <= or >=, the left operand is forgotten, so the body reads it again */
    if (g->ifreload_next) {
        Node *cc_ = s->cond;
        g->ifreload_next = 0;
        while (nk(cc_, NK_BinaryOp) && cc_->op && (!strcmp(cc_->op, "&&") || !strcmp(cc_->op, "||"))) cc_ = cc_->right;
        if (nk(cc_, NK_BinaryOp) && cc_->op && (!strcmp(cc_->op, "<") || !strcmp(cc_->op, ">") || !strcmp(cc_->op, "<=") || !strcmp(cc_->op, ">=")) && nk(cc_->right, NK_ID) && nk(cc_->left, NK_ID)) {
            int rr;
            for (rr = 0; rr < 16; rr++) {
                Cache *c_ = cache_get(g, rr);
                if (c_ && strcmp(c_->kind, "var") == 0 && !c_->key_int && !strcmp(c_->name, cc_->left->name))
                    cache_del(g, rr);
            }
        }
    }
    if (g->scrdead_if == s) {
        int k;
        for (k = 0; k < g->scrdead_n; k++) { reg_del(g, g->scrdead_r[k]); busy_del(g, g->scrdead_r[k]); }
        g->scrdead_if = NULL;
    }
    g_stmt(g, s->iftrue);
    if (s->iffalse) {
        if (g_ends_with_return(g)) {
            g_label(g, lf);
            g_stmt(g, s->iffalse);
        } else {
            char *le = g_newlab(g);
            g_emitf(g, "jmpr cc_UC, %s", le);
            g_label(g, lf);
            g_stmt(g, s->iffalse);
            g_label(g, le);
        }
    } else g_label(g, lf);
}

static void s_loop_body(Gen *g, Node *s) { g_stmt(g, s->stmt); }

static void s_for(Gen *g, Node *s) {
    char *top, *test, *out, *saved, *savedc;
    int first;
    g->loopdepth++;
    if (s->init) {
        if (nk(s->init, NK_DeclList)) {
            Node *d;
            for (d = s->init->decls; d; d = d->next) g_stmt(g, d);
        } else g_stmt(g, s->init);
    }
    top = g_newlab(g);
    test = g_newlab(g);
    out = g_newlab(g);
    saved = g->brk;
    g->brk = out;
    savedc = g->cont;
    g->cont = (!s->cond && !s->next_for) ? top : test;
    first = s->cond && const_true_at_entry(s);
    /* FOREVER: a loop without a condition has no test to enter at */
    if (F.FOREVER && !s->cond) first = 1;
    if (!first) g_emitf(g, "jmpr cc_UC, %s", test);
    g_label(g, top);
    s_loop_body(g, s);
    if (s->next_for && try_cmpi(g, s->next_for, s->cond, top, test)) {
        g->brk = saved;
        g->cont = savedc;
        g_and_label(g, out, 0);
        g->loopdepth--;
        return;
    }
    if (s->next_for) g_expr_stmt(g, s->next_for);
    if (!(F.FOREVER && !s->cond && !s->next_for)) g_and_label(g, test, 0);
    if (!s->cond) g_emitf(g, "jmpr cc_UC, %s", top);
    else g_cond(g, s->cond, top, 1, out);
    g->brk = saved;
    g->cont = savedc;
    g_and_label(g, out, 0);
    g->loopdepth--;
}

static void s_while(Gen *g, Node *s) {
    char *top, *test, *out, *saved, *savedc;
    g->loopdepth++;
    top = g_newlab(g);
    test = g_newlab(g);
    out = g_newlab(g);
    saved = g->brk;
    g->brk = out;
    savedc = g->cont;
    g->cont = test;
    g_emitf(g, "jmpr cc_UC, %s", test);
    g_label(g, top);
    s_loop_body(g, s);
    g_and_label(g, test, 0);
    g_cond(g, s->cond, top, 1, out);
    g->brk = saved;
    g->cont = savedc;
    g_and_label(g, out, 0);
    g->loopdepth--;
}

static void s_do(Gen *g, Node *s) {
    char *top, *out, *saved, *savedc, *test;
    g->loopdepth++;
    top = g_newlab(g);
    out = g_newlab(g);
    test = g_newlab(g);
    saved = g->brk;
    g->brk = out;
    savedc = g->cont;
    g->cont = test;
    g_label(g, top);
    s_loop_body(g, s);
    g_and_label(g, test, 0);
    g->docond++;
    g_cond(g, s->cond, top, 1, out);
    g->docond--;
    g->brk = saved;
    g->cont = savedc;
    g_and_label(g, out, 0);
    g->loopdepth--;
}

static char *walias(const char *end) { return lab_alias(end, 'W'); }

typedef struct { int val; char *lab; } SwCase;

static int case_after(SwCase *cs, int prev, int v, int desc) {
    int av = cs[prev].val, bv = cs[v].val, c;
    if (av != bv) return desc ? av < bv : av > bv;
    c = strcmp(cs[prev].lab, cs[v].lab);
    return desc ? c < 0 : c > 0;
}

static void sort_cases(int *idx, int n, SwCase *cs, int desc) {
    int i;
    for (i = 1; i < n; i++) {
        int v = idx[i], j = i;
        while (j > 0 && case_after(cs, idx[j - 1], v, desc)) {
            idx[j] = idx[j - 1];
            j--;
        }
        idx[j] = v;
    }
}

static int case_leaves(Node *st) {
    for (; st; st = st->next) {
        if (nk(st, NK_Break)) continue;
        if (nk(st, NK_Return) && !st->expr) continue;
        return 0;
    }
    return 1;
}

static int case_empty_from(Node **items, int n, int idx) {
    int j;
    for (j = idx; j < n; j++)
        if (items[j]->stmts) return case_leaves(items[j]->stmts);
    return 1;
}

static int lab_uses(SwCase *cs, int n, const char *lab) {
    int i, c = 0;
    for (i = 0; i < n; i++)
        if (!strcmp(cs[i].lab, lab)) c++;
    return c;
}

/* SWSHRGRP: the lowest case value carried by a label (the sort key of its group) */
static int lab_min(SwCase *cs, int n, const char *lab) {
    int i, m = 0, have = 0;
    for (i = 0; i < n; i++)
        if (!strcmp(cs[i].lab, lab) && (!have || cs[i].val < m)) { m = cs[i].val; have = 1; }
    return m;
}
/* stable insertion sort of code cases by their group key: groups ascending, source order inside a group */
static void sort_groups(int *idx, int n, SwCase *cs, int nc) {
    int i;
    for (i = 1; i < n; i++) {
        int v = idx[i], j = i, kv = lab_min(cs, nc, cs[v].lab);
        while (j > 0 && lab_min(cs, nc, cs[idx[j - 1]].lab) > kv) {
            idx[j] = idx[j - 1];
            j--;
        }
        idx[j] = v;
    }
}

static const char *lab_for_val(SwCase *cs, int n, int val, const char *dl) {
    int i;
    const char *lab = dl;
    for (i = 0; i < n; i++)
        if (cs[i].val == val) lab = cs[i].lab;
    return lab;
}

static int swtab_at(const char *s, int k, int *out) {
    int i = 0;
    const char *p = s ? s : "";
    while (*p) {
        char *end;
        while (*p == ',') p++;
        if (!*p) break;
        if (i == k) {
            *out = (int)strtol(p, &end, 16);
            return end != p;
        }
        while (*p && *p != ',') p++;
        i++;
    }
    return 0;
}

/* LSWITCH: a switch on a 32-bit selector.  The selector is loaded into a register pair; each case tests the high
 * word, then the low word (`cmp hi, #h; jmpr cc_NE, next; cmp lo, #l; jmpr cc_EQ, case; next:`), the high test of
 * the first case reusing the flags of the high word's load when it compares with 0; the cases are tested in source
 * order, then `jmpr cc_UC` to the default (or the end), and the bodies follow as for a word switch. */
static void s_lswitch(Gen *g, Node *s) {
    Node *body = s->stmt, *it, **items = NULL;
    char **labs = NULL, *end, *dflt = NULL;
    int nitems = 0, i, first = 1;
    LVal p = g_lpair(g, s->cond, -1);
    int hiflags = 0;
    if (g->nout) {
        /* the pair's last instruction moved the high word: MOV sets Z from the value moved */
        char want[16];
        const char *t = g->out[g->nout - 1];
        while (*t == ' ' || *t == '\t') t++;
        snprintf(want, sizeof want, "mov r%d, ", p.hi);
        hiflags = strncmp(t, want, strlen(want)) == 0;
    }
    end = g_newlab(g);
    for (it = (body && nk(body, NK_Compound)) ? body->block : body; it; it = it->next) nitems++;
    if (nitems) {
        items = malloc((size_t)nitems * sizeof(Node *));
        labs = malloc((size_t)nitems * sizeof(char *));
        if (!items || !labs) cc_raise("out of memory");
    }
    i = 0;
    for (it = (body && nk(body, NK_Compound)) ? body->block : body; it; it = it->next, i++) {
        int share = i > 0 && nk(items[i - 1], NK_Case) && !items[i - 1]->stmts;
        items[i] = it;
        labs[i] = share ? labs[i - 1] : g_newlab(g);
        if (!nk(it, NK_Case)) dflt = labs[i];
    }
    for (i = 0; i < nitems; i++) {
        long long v = 0;
        unsigned lo, hi;
        char *nx;
        if (!nk(items[i], NK_Case)) continue;
        if (!g_lcval(items[i]->expr, &v)) cc_raise("case value is not constant");
        lo = (unsigned)(v & 0xFFFF);
        hi = (unsigned)((v >> 16) & 0xFFFF);
        nx = lab_alias(g_newlab(g), 'N');
        if (!(first && hi == 0 && (hiflags || (g->has_flags && g->flags_reg == p.hi)))) {
            if (hi <= 7) g_emitf(g, "cmp r%d, #%u", p.hi, hi);
            else g_emitf(g, "cmp r%d, #0x%04X", p.hi, hi);
        }
        g_emitf(g, "jmpr cc_NE, %s", nx);
        if (lo <= 7) g_emitf(g, "cmp r%d, #%u", p.lo, lo);
        else g_emitf(g, "cmp r%d, #0x%04X", p.lo, lo);
        g_emitf(g, "jmpr cc_EQ, %s", labs[i]);
        g_out_raw(g, cc_strf("%s:", nx));
        g->has_flags = 0;
        first = 0;
    }
    g_emitf(g, "jmpr cc_UC, %s", dflt ? dflt : walias(end));
    g_lfree(g, p);
    {
        char *saved = g->brk;
        g->brk = end;
        for (i = 0; i < nitems; i++) {
            Node *st;
            char *marked = cc_strf("%s:", labs[i]);
            if (g->nout == 0 || strcmp(g->out[g->nout - 1], marked) != 0)
                g_label(g, labs[i]);
            for (st = items[i]->stmts; st; st = st->next) g_stmt(g, st);
        }
        g->brk = saved;
    }
    g_label(g, end);
    if (!dflt) g_out_raw(g, cc_strf("%s:", walias(end)));
    free(items);
    free(labs);
}

static void s_switch(Gen *g, Node *s) {
    Op op;
    int sz, r, nitems = 0, i, nc = 0, any_shared = 0;
    Node *body, *it, **items = NULL;
    char **labs = NULL, *end, *dflt = NULL;
    SwCase *cs = NULL;
    int *order = NULL, nord = 0;
    int *empty = NULL;
    body = s->stmt;
    if (F.LSWITCH) {
        Type *ty = g_etype(g, s->cond);
        if (ty && strcmp(ty->kind, "int") == 0 && ty->size == 4) {
            s_lswitch(g, s);
            return;
        }
    }
    op = g_expr(g, s->cond, 2, -1, 0);
    sz = op.size;
    r = strcmp(op.kind, "reg") == 0 ? op.val : g_to_some_reg(g, op, sz, 0);
    if (sz == 1 && r >= 8) {
        int t = g_alloc(g, 1, 0, 1);
        g_emitf(g, "mov r%d, r%d", t, r);
        g_clobber(g, t);
        r = t;
    }
    end = g_newlab(g);
    for (it = (body && nk(body, NK_Compound)) ? body->block : body; it; it = it->next) nitems++;
    if (nitems) {
        items = malloc((size_t)nitems * sizeof(Node *));
        labs = malloc((size_t)nitems * sizeof(char *));
        if (!items || !labs) cc_raise("out of memory");
    }
    i = 0;
    for (it = (body && nk(body, NK_Compound)) ? body->block : body; it; it = it->next, i++) {
        int share = i > 0 && nk(items[i - 1], NK_Case) && !items[i - 1]->stmts;
        items[i] = it;
        labs[i] = share ? labs[i - 1] : g_newlab(g);
        if (nk(it, NK_Case)) nc++;
        else dflt = labs[i];
    }
    if (nc) {
        int k = 0;
        cs = malloc((size_t)nc * sizeof(SwCase));
        empty = malloc((size_t)nc * sizeof(int));
        if (!cs || !empty) cc_raise("out of memory");
        for (i = 0; i < nitems; i++) {
            int v = 0;
            if (!nk(items[i], NK_Case)) continue;
            if (!cval(items[i]->expr, &v)) cc_raise("case value is not constant");
            cs[k].val = v;
            cs[k].lab = labs[i];
            empty[k] = case_empty_from(items, nitems, i);
            k++;
        }
        for (k = 0; k < nc; k++)
            if (lab_uses(cs, nc, cs[k].lab) > 1) any_shared = 1;
    }
    if (nc >= 5) {
        int lo = cs[0].val, hi = cs[0].val, span, k;
        for (k = 1; k < nc; k++) {
            if (cs[k].val < lo) lo = cs[k].val;
            if (cs[k].val > hi) hi = cs[k].val;
        }
        span = hi - lo + 1;
        if (span <= 2 * nc) {
            OptVal ov = opt_get(g, "swtab");
            int toff = 0, v;
            char *dl;
            if (!swtab_at(ov.present && ov.is_str ? ov.s : "", g->swtab_n, &toff))
                cc_raise("switch needs a jump table: give its address with #pragma c166cc swtab <fileoff>");
            g->swtab_n++;
            toff = cc_vmap_swtab(toff);
            dl = dflt ? dflt : walias(end);
            if (strcmp(op.kind, "reg") == 0 && r == op.val && reg_has(g, r)) {
                int t = g_alloc(g, 2, 0, 1);
                g_emitf(g, "mov r%d, r%d", t, r);
                g_clobber(g, t);
                r = t;
            }
            if (lo) {
                Op imm = op_imm(lo, sz, NULL);
                g_emitf(g, "%s %s, %s", sz == 1 ? "subb" : "sub", cc_rname(r, sz),
                        g_src_text(g, imm, sz, 1, 0));
            }
            {
                Op imm = op_imm(span - 1, sz, NULL);
                g_emitf(g, "%s %s, %s", sz == 1 ? "cmpb" : "cmp", cc_rname(r, sz),
                        g_src_text(g, imm, sz, 1, 0));
            }
            g_emitf(g, "jmpr cc_UGT, %s", dl);
            if (sz == 1) g_emitf(g, "movbz r%d, %s", r, cc_rname(r, 1));
            g_emitf(g, "shl r%d, #1", r);
            g_emitf(g, "add r%d, #0x%04X", r, cc_near_addr(toff + 0x80000) & 0xFFFF);
            g_emitf(g, "mov r%d, [r%d]", r, r);
            g_emitf(g, "jmpi cc_UC, [r%d]", r);
            for (v = lo; v < lo + span; v++)
                g_out_raw(g, cc_strf("; SWTAB %05X %d %s", toff, v - lo, lab_for_val(cs, nc, v, dl)));
            g_clobber(g, r);
            nc = 0;
        }
    }
    if (nc) {
        int ncode = 0, nempty = 0, k;
        int *code, *em;
        order = malloc((size_t)nc * sizeof(int));
        code = malloc((size_t)nc * sizeof(int));
        em = malloc((size_t)nc * sizeof(int));
        if (!order || !code || !em) cc_raise("out of memory");
        for (k = 0; k < nc; k++) {
            if (empty[k]) em[nempty++] = k;
            else code[ncode++] = k;
        }
        /* SWSRC_EXACT (support pragma): pure source order of every case value, including shared labels.
         * One-site stock quirk: f_1FB76 / f37_1FDD6 compare 0,5,4,0x14,0x24,... (#5 before the {4,0x14,0x24}
         * group). Shape census (over full 430069 and 430037 switch chains): SBLG
         * (singleton before a lower multi-value group) at those two sites only (one family). A global
         * source-order rule changes matched f_3AFA6. #pragma c166cc swsrc_exact on|off. */
        if (opt_true(g, "swsrc_exact")) {
            int a;
            for (a = 0; a < ncode; a++) order[a] = code[a];
            sort_cases(em, nempty, cs, 1);
            for (a = 0; a < nempty; a++) order[ncode + a] = em[a];
            nord = ncode + nempty;
        } else if (F.SWSRC && !(g->swsort && F.SWSORT) && !(F.SWSHR && any_shared)) {
            int ns = 0, nm = 0, a;
            for (a = 0; a < ncode; a++) {
                int u = lab_uses(cs, nc, cs[code[a]].lab);
                if (u == 1) order[ns++] = code[a];
            }
            for (a = 0; a < ncode; a++) {
                int u = lab_uses(cs, nc, cs[code[a]].lab);
                if (u > 1) order[ns + nm++] = code[a];
            }
            sort_cases(em, nempty, cs, 1);
            for (a = 0; a < nempty; a++) order[ns + nm + a] = em[a];
            nord = ns + nm + nempty;
        } else {
            int a;
            if (F.SWSHRGRP && F.SWSHR && any_shared) sort_groups(code, ncode, cs, nc);
            else sort_cases(code, ncode, cs, 0);
            sort_cases(em, nempty, cs, 1);
            for (a = 0; a < ncode; a++) order[a] = code[a];
            for (a = 0; a < nempty; a++) order[ncode + a] = em[a];
            nord = ncode + nempty;
        }
        free(code);
        free(em);
    }
    for (i = 0; i < nord; i++) {
        int val = cs[order[i]].val;
        if (!(i == 0 && val == 0 && g->has_flags && g->flags_reg == r)) {
            Op imm = op_imm(val, sz, NULL);
            g_emitf(g, "%s %s, %s", sz == 1 ? "cmpb" : "cmp", cc_rname(r, sz),
                    g_src_text(g, imm, sz, 1, 0));
        }
        g_emitf(g, "jmpr cc_EQ, %s", cs[order[i]].lab);
    }
    if (g->nout == 0 || strncmp(g->out[g->nout - 1], "; SWTAB", 7) != 0)
        g_emitf(g, "jmpr cc_UC, %s", dflt ? dflt : ((g->swdefjmp && F.SWDEFJMP) ? lab_alias(end, 'V') : walias(end)));
    g_free(g, op_reg(r, sz));
    {
        char *saved = g->brk;
        g->brk = end;
        for (i = 0; i < nitems; i++) {
            Node *st;
            char *marked = cc_strf("%s:", labs[i]);
            if (g->nout == 0 || strcmp(g->out[g->nout - 1], marked) != 0)
                g_label(g, labs[i]);
            for (st = items[i]->stmts; st; st = st->next) g_stmt(g, st);
        }
        g->brk = saved;
    }
    g_label(g, end);
    if (!dflt) g_out_raw(g, cc_strf("%s:", (g->swdefjmp && F.SWDEFJMP) ? lab_alias(end, 'V') : walias(end)));
    free(items);
    free(labs);
    free(cs);
    free(empty);
    free(order);
}

int g_ends_with_return(Gen *g) {
    const char *t;
    if (!g->nout) return 0;
    t = g->out[g->nout - 1];
    while (*t == ' ' || *t == '\t') t++;
    return strcmp(t, "rets") == 0 || strcmp(t, "ret") == 0;
}

int g_cpu21_hazard(Gen *g, int b3) {
    int i;
    const char *prev = NULL;
    char op[32], dst[64];
    for (i = g->nout - 1; i >= 0; i--) {
        const char *t = stmt_lstrip(g->out[i]);
        if (!*t || *t == ';') continue;
        prev = t;
        break;
    }
    if (!prev || prev[strlen(prev) - 1] == ':') return 1;
    split_op_dst(prev, op, sizeof op, dst, sizeof dst);
    if (b3 >= 0xF0)
        return dst_regn(dst, b3 & 0xF) && !stmt_starts(op, "cmp") && !stmt_starts(op, "j") &&
               !stmt_starts(op, "bcmp");
    if (op_skips_hazard(op)) return 0;
    if (dst_fd_word(dst)) return 1;
    for (i = g->nout - 1; i >= 0; i--) {
        const char *t = stmt_lstrip(g->out[i]);
        char o2[32], d2[64];
        if (!*t) continue;
        if (t[strlen(t) - 1] == ':') return 0;
        split_op_dst(t, o2, sizeof o2, d2, sizeof d2);
        if (dst_ind_reg(d2) && !stmt_starts(o2, "cmp") && !stmt_starts(o2, "j")) return 1;
    }
    return 1;
}


void g_stmt(Gen *g, Node *s) {
    if (!s) return;
    if (nk(s, NK_DeclList)) {
        Node *d;
        for (d = s->decls; d; d = d->next) g_stmt(g, d);
        g_release_holds(g);
        return;
    }
    if (!nk(s, NK_Compound) && !nk(s, NK_If) && !nk(s, NK_For) && !nk(s, NK_While) &&
        !nk(s, NK_DoWhile) && !nk(s, NK_Switch)) {
        g->stmt_no++;
        note_divs(g, s);
        st_cur_node = s;
    }
    /* BSTEND: the statement being generated (an if/switch while its condition is) */
    if (nk(s, NK_If) || nk(s, NK_Switch)) {
        st_cur_node = s;
        st_cur_cond = 1;
    } else if (!nk(s, NK_Compound))
        st_cur_cond = 0;
    switch (s->kind) {
    case NK_Compound: s_compound(g, s); break;
    case NK_Decl:
        if (s->init) g_assign_to(g, g_lookup(g, s->name), s->init);
        break;
    case NK_Empty: break;
    case NK_Pragma: {
        /* LONGBR (support): '#pragma c166cc longbr' or '#pragma c166cc longbr ULE' marks the next
           matching conditional jmpr so peep keeps it as jmpa (one-site stock quirk at the short/long
           limit). Optional cc name (ULE, UGT, ...) or its inverse is matched; bare longbr marks the
           next non-UC jmpr. */
        char *w[8];
        int nw, i;
        char buf[64], *text = s->pragma ? s->pragma : "";
        for (i = 0; i < (int)(sizeof buf - 1) && text[i]; i++) buf[i] = text[i];
        buf[i] = 0;
        nw = 0;
        {
            char *t = buf, *tok;
            while (*t == ' ' || *t == '\t') t++;
            while (nw < 8 && *t) {
                tok = t;
                while (*t && *t != ' ' && *t != '\t') t++;
                if (*t) *t++ = 0;
                while (*t == ' ' || *t == '\t') t++;
                w[nw++] = tok;
            }
        }
        /* SWLOOP scoped: '#pragma c166cc swloop off' starts, 'swloop on' ends a region where liveness
           does not treat switch bodies as loops */
        /* IDXCOPY / BYTEZEXT (support): scoped markers consumed by the peephole */
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "idxcopy"))
            g_out_raw(g, "; IDXCOPY");
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "bytezext"))
            g_out_raw(g, "; BYTEZEXT");
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "kcmpall"))
            g->kcmpall = F.KCMPALL && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "reloadpref"))
            g->reloadpref = F.RELOADPREF && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "ifreload"))
            g->ifreload_next = F.IFRELOAD;
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "kcmpany"))
            g->kcmpany = F.KCMPANY && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "callstkeep"))
            g->callstkeep = F.CALLSTKEEP && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "bcmpiram"))
            g->bcmpiram = F.BCMPIRAM && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "bitwb"))
            g->bitwb = F.BITWB && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "lshr16z"))
            g->lshr16z = F.LSHR16Z && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "rfwantp"))
            g->rfwantp = F.RFWANTP && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "sfrmvesfr"))
            g->sfrmvesfr = F.SFRMVESFR && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "lconstw"))
            g->lconstw = F.LCONSTW && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "rvstore"))
            g->rvstore = F.RVSTORE && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "widprot"))
            g->widprot = F.WIDPROT && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "wload67"))
            g->wload67_force = F.WLOAD67 && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "cmpromxb"))
            g->cmpromxb = F.CMPROMXB && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "pdcmppre"))
            g->pdcmppre = F.PDCMPPRE && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "memmmsi"))
            g->memmmsi = F.MEMMMSI && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "hugefpc"))
            g->hugefpc = F.HUGEFPC && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "farextp"))
            g->farextp = F.FAREXTP && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "priorreg"))
            g->priorreg = F.PRIORREG && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "noepi"))
            g->noepi = F.NOEPI && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "lbrclr"))
            g->lbrclr = F.LBRCLR && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "noxrnp"))
            g->noxrnp = F.NOXRNP && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "novolb"))
            g->novolb = F.NOVOLB && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "cmpwreg"))
            g->cmpwreg = F.CMPWREG && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "swsort"))
            g->swsort = F.SWSORT && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "swdefjmp"))
            g->swdefjmp = F.SWDEFJMP && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "lshrptr"))
            g->lshrptr = F.LSHRPTR && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "lzero"))
            g->lzero = F.LZERO && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "zxind"))
            g->zxind = F.ZXIND && !(nw >= 3 && !strcmp(w[2], "off"));
        if (nw >= 3 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "swloop"))
            g->swloop_scope = !strcmp(w[2], "off");
        if (nw >= 2 && !strcmp(w[0], "c166cc") && !strcmp(w[1], "longbr")) {
            if (nw >= 3) g_out_raw(g, cc_strf("; RELAX longbr %s", w[2]));
            else g_out_raw(g, "; RELAX longbr");
        }
        break;
    }
    case NK_Assignment:
    case NK_UnaryOp:
    case NK_FuncCall:
    case NK_ExprList:
        g_expr_stmt(g, s);
        break;
    case NK_ID:
        if (F.BITDISC) {
            Var *v = g_lookup(g, s->name);
            if (v && v->ty && ty_is_bit(v->ty)) {
                bitdisc(g, s);
                break;
            }
        }
        g_expr_stmt(g, s);
        break;
    case NK_BinaryOp:
    case NK_Cast:
        if (!F.BITDISC) cc_raise("unsupported statement %s", nk_name(s->kind));
        bitdisc(g, s);
        break;
    case NK_Return: s_return(g, s); break;
    case NK_If: s_if(g, s); break;
    case NK_For: s_for(g, s); break;
    case NK_While: s_while(g, s); break;
    case NK_DoWhile: s_do(g, s); break;
    case NK_Switch: s_switch(g, s); break;
    case NK_Break:
        if (!g->brk) cc_raise("break with no target");
        g_emitf(g, "jmpr cc_UC, %s", g->brk);
        break;
    case NK_Continue:
        if (!F.CONTSTMT || !g->cont) cc_raise("continue with no target");
        g_emitf(g, "jmpr cc_UC, %s", g->cont);
        break;
    case NK_Goto:
        g_emitf(g, "jmpr cc_UC, _G_%s", s->name);
        break;
    case NK_Label:
        g_label(g, cc_strf("_G_%s", s->name));
        if (s->stmt) g_stmt(g, s->stmt);
        break;
    default:
        cc_raise("unsupported statement %s", nk_name(s->kind));
    }
    g_release_holds(g);
}
