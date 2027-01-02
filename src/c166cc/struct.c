#include "c166cc.h"
#include <string.h>

/* A member access is rewritten before codegen. */

typedef struct {
    Gen *g;
    Map *env;
} Ds;

typedef struct {
    int kind; /* 0 global (no pointer), 1 pointer expr, 2 array index */
    Node *p;
    Node *idx;
    int ssz;
    int off;
    Type *ft;
    Type *st;
} Mem;

static int sc_cval(Node *e, int *out) {
    while (nk(e, NK_Cast)) e = e->expr;
    if (!nk(e, NK_Constant) || !e->const_type || strcmp(e->const_type, "int") != 0) return 0;
    return cval(e, out);
}

static const char *fld_name(Node *e) {
    if (e && e->field && e->field->name) return e->field->name;
    return "";
}

static Type *ty(Ds *d, Node *e) {
    if (!e) return NULL;
    if (nk(e, NK_ID)) return map_get(d->env, e->name);
    if (nk(e, NK_StructRef)) {
        Type *bt = ty(d, e->name_n);
        Type *st;
        Field *f;
        if (!bt) return NULL;
        st = (e->op && strcmp(e->op, "->") == 0) ? bt->base : bt;
        if (!st) return NULL;
        f = type_field(st, fld_name(e));
        return f ? f->ty : NULL;
    }
    if (nk(e, NK_ArrayRef)) {
        Type *b = ty(d, e->name_n);
        return b ? b->base : NULL;
    }
    if (is_unop(e, "*")) {
        Type *b = ty(d, e->expr);
        return b ? b->base : NULL;
    }
    if (is_unop(e, "&")) {
        Type *b = ty(d, e->expr);
        return b ? type_ptr(b, 0, 0) : NULL;
    }
    if (nk(e, NK_Cast)) return cc_type(e->to_type, d->g->typedefs);
    if (nk(e, NK_BinaryOp) && e->op && (strcmp(e->op, "+") == 0 || strcmp(e->op, "-") == 0))
        return ty(d, e->left);
    return NULL;
}

static Var *ensure_mem(Gen *g, const Var *of, const char *nm, Type *ft, int addr) {
    Var *v = map_get(g->globals, nm);
    if (v) return v;
    v = var_new(nm, ft, "mem");
    v->has_addr = 1;
    v->addr = addr;
    if (F.FARCIDX && of && of->has_page) {      /* FARCIDX: a member of a paged object keeps its page (EXTP) */
        v->has_page = 1;
        v->page = of->page;
    }
    map_put(g->globals, nm, v);
    return v;
}

static Type *uint_n(int size) { return type_new("int", size, 0); }

static Node *byte_ptr_plus_q(Node *p, int off, int is_far, int is_huge) {
    if (is_huge && nk(p, NK_Cast) && is_binop(p->expr, "+")) {
        int c1 = 0;
        if (cval(p->expr->right, &c1))
            return n_binop("+", p->expr->left, n_int(c1 + off));
    }
    return n_binop("+", n_cast_t(type_ptr(uint_n(1), is_far, is_huge), p), n_int(off));
}
static Node *byte_ptr_plus(Node *p, int off) {
    return byte_ptr_plus_q(p, off, 0, 0);
}

static Node *visit(Ds *d, Node *n);

static Mem member(Ds *d, Node *e) {
    Type *bt = ty(d, e->name_n);
    Mem m;
    Field *f;
    memset(&m, 0, sizeof m);
    if (!bt) cc_raise("struct: cannot type the base of %s", fld_name(e));
    if (e->op && strcmp(e->op, "->") == 0) {
        m.kind = 1;
        m.p = e->name_n;
        m.st = bt->base;
    } else if (nk(e->name_n, NK_StructRef)) {
        Mem in;
        m.st = bt;
        in = member(d, e->name_n);
        f = type_field(m.st, fld_name(e));
        if (!f) cc_raise("struct: %s", fld_name(e));
        in.off += f->off;
        in.ft = f->ty;
        return in;
    } else if (nk(e->name_n, NK_ArrayRef)) {
        m.st = bt;
        f = type_field(m.st, fld_name(e));
        if (!f) cc_raise("struct: %s", fld_name(e));
        m.kind = 2;
        m.p = e->name_n->name_n;
        m.idx = e->name_n->subscript;
        m.ssz = m.st->size;
        m.off = f->off;
        m.ft = f->ty;
        return m;
    } else {
        m.st = bt;
        if (nk(e->name_n, NK_ID) && map_has(d->g->globals, e->name_n->name))
            m.kind = 0;
        else {
            m.kind = 1;
            m.p = n_unary("&", e->name_n);
        }
    }
    if (!m.st) cc_raise("struct: cannot type the base of %s", fld_name(e));
    f = type_field(m.st, fld_name(e));
    if (!f) cc_raise("struct: %s", fld_name(e));
    m.off = f->off;
    m.ft = f->ty;
    return m;
}

/* a member of a member of a global: the global's name and the dotted path */
static Node *mem_root(Node *e) {
    while (nk(e, NK_StructRef)) e = e->name_n;
    return e;
}
static char *mem_path(Node *e) {
    if (nk(e, NK_StructRef)) return cc_strf("%s.%s", mem_path(e->name_n), fld_name(e));
    return e->name;
}

/* the member path below an indexed element (`a[i].x.b.hi` -> "x.b.hi"); a plain member is its own name */
static char *elem_path(Node *e) {
    if (nk(e->name_n, NK_StructRef)) return cc_strf("%s.%s", elem_path(e->name_n), fld_name(e));
    return (char *)fld_name(e);
}

static Node *rewrite(Ds *d, Node *e) {
    Mem m = member(d, e);
    Gen *g = d->g;
    if (!m.ft) cc_raise("struct: %s", fld_name(e));
    if (m.kind == 0) {
        Var *gv;
        Type *st;
        Field *bf;
        const char *bn = mem_root(e)->name;
        gv = map_get(g->globals, bn);
        if (!gv) cc_raise("struct: %s", bn);
        st = ty(d, e->name_n);
        bf = (e->op && strcmp(e->op, ".") == 0 && st) ? type_bit(st, fld_name(e)) : NULL;
        if (bf) {
            char *nm = cc_strf("%s.@%d", bn, m.off);
            Node *args;
            ensure_mem(g, gv, nm, m.ft, gv->addr + m.off);
            args = n_id(nm);
            args->next = n_int(bf->bpos);
            args->next->next = n_int(bf->bwidth);
            return n_call(n_id("_bfr"), args);
        }
        {
            char *nm = mem_path(e);
            ensure_mem(g, gv, nm, m.ft, gv->addr + m.off);
            return n_id(nm);
        }
    }
    if (m.kind == 2) {
        Node *a = m.p;
        Node *ix = m.idx;
        int ssz = m.ssz;
        int ci = 0;
        int have_ci = sc_cval(ix, &ci);
        if (strcmp(m.ft->kind, "array") == 0 && nk(a, NK_ID) && map_has(g->globals, a->name) && F.MEMDECAY) {
            Var *gv = map_get(g->globals, a->name);
            char *nm = cc_strf("%s.%s#a", a->name, elem_path(e));
            int esz = (m.ft->base && m.ft->base->size) ? m.ft->base->size : 1;
            Type *at;
            if (!gv) cc_raise("struct: %s", a->name);
            if (ssz % esz) cc_raise("struct: member %s: structure size not a multiple of the element size", fld_name(e));
            at = type_new("array", 2, 0);
            at->base = m.ft->base;
            at->nbytes = 0;
            ensure_mem(g, gv, nm, at, gv->addr + m.off);
            return n_binop("+", n_id(nm),
                           n_binop("*", n_cast_t(uint_n(2), visit(d, ix)), n_int(ssz / esz)));
        }
        if (m.ft->size <= 0) cc_raise("struct: member %s: bad member size", fld_name(e));
        if ((ssz % m.ft->size ||
             (F.BSTRIDE2 && m.ft->size == 2 && strcmp(m.ft->kind, "array") != 0 &&
              (ssz / 2) % 2 == 1 && (((ssz / 2) + 1) & (ssz / 2)) != 0)) &&
            F.BSTRIDE && ssz % 2 == 0 && nk(a, NK_ID) && map_has(g->globals, a->name) && !have_ci) {
            Var *gv = map_get(g->globals, a->name);
            char *nm = cc_strf("%s.%s#b", a->name, elem_path(e));
            Type *at = type_new("array", 2, 0);
            Node *idx;
            at->base = m.ft;
            at->nbytes = 0;
            at->esz = 1;
            ensure_mem(g, gv, nm, at, gv->addr + m.off);
            if (ssz % m.ft->size == 0)
                idx = n_binop("*", n_cast_t(uint_n(2), visit(d, ix)), n_int(ssz));
            else
                idx = n_binop("*", n_int(ssz), n_cast_t(uint_n(2), visit(d, ix)));
            return n_index(n_id(nm), idx);
        }
        if (ssz % m.ft->size)
            cc_raise("struct: member %s: structure size not a multiple of the member size", fld_name(e));
        {
            Node *idx = n_binop("*", n_cast_t(uint_n(2), visit(d, ix)), n_int(ssz / m.ft->size));
            if (F.SACONST && have_ci && nk(a, NK_ID) && map_has(g->globals, a->name) &&
                strcmp(m.ft->kind, "array") != 0) {
                Var *gv = map_get(g->globals, a->name);
                char *nm = cc_strf("%s.%d.%s", a->name, ci, elem_path(e));
                ensure_mem(g, gv, nm, m.ft, gv->addr + ci * ssz + m.off);
                return n_id(nm);
            }
            if (nk(a, NK_ID) && map_has(g->globals, a->name)) {
                Var *gv = map_get(g->globals, a->name);
                char *nm = cc_strf("%s.%s", a->name, elem_path(e));
                Type *at = type_new("array", 2, 0);
                at->base = m.ft;
                at->nbytes = 0;
                ensure_mem(g, gv, nm, at, gv->addr + m.off);
                return n_index(n_id(nm), idx);
            }
            {
                Node *va = visit(d, a);
                Type *at = ty(d, va);
                int af = (at && ty_is_ptr(at)) ? at->is_far : 0;
                int ah = (at && ty_is_ptr(at)) ? at->is_huge : 0;
                Node *bp = m.off ? byte_ptr_plus_q(va, m.off, af, ah) : va;
                Node *base = n_cast_t(type_ptr(m.ft, af, ah), bp);
                return n_index(base, have_ci ? n_int(ci * (ssz / m.ft->size)) : idx);
            }
        }
    }
    {
        Type *pt = ty(d, m.p);
        int is_far = (pt && ty_is_ptr(pt)) ? pt->is_far : 0;
        int is_huge = (pt && ty_is_ptr(pt)) ? pt->is_huge : 0;
        Node *p = visit(d, m.p);
        if (F.BFPTR && e->op && strcmp(e->op, ".") == 0) {
            /* BFPTR (wrong-code fix): a bit-field reached through a pointer is read from its container word and
               extracted (_bfrp), not taken as the whole container */
            Type *st = ty(d, e->name_n);
            Field *bf = st ? type_bit(st, fld_name(e)) : NULL;
            if (bf && m.ft->size == 2 && m.off % 2 == 0) {
                Node *args = n_index(n_cast_t(type_ptr(m.ft, 0, 0), p), n_int(m.off / 2));
                args->next = n_int(bf->bpos);
                args->next->next = n_int(bf->bwidth);
                return n_call(n_id("_bfrp"), args);
            }
        }
        if (strcmp(m.ft->kind, "array") == 0)
            return n_cast_t(type_ptr(m.ft->base, is_far, is_huge), byte_ptr_plus_q(p, m.off, is_far, is_huge));
        if (strcmp(m.ft->kind, "struct") == 0)
            cc_raise("struct: structure-valued member %s used as a value", fld_name(e));
        if (m.ft->size <= 0) cc_raise("struct: member %s: bad member size", fld_name(e));
        if (m.off % m.ft->size)
            return n_index(n_cast_t(type_ptr(m.ft, is_far, is_huge), byte_ptr_plus_q(p, m.off, is_far, is_huge)), n_int(0));
        return n_index(n_cast_t(type_ptr(m.ft, is_far, is_huge), p), n_int(m.off / m.ft->size));
    }
}

static void visit_list(Ds *d, Node **head);

static void visit_slot(Ds *d, Node **slot) {
    Node *r;
    if (!slot || !*slot) return;
    r = visit(d, *slot);
    if (r && r->next) {
        Node *c = node_new(NK_Compound);
        c->block = r;
        *slot = c;
    } else {
        *slot = r;
    }
}

static void visit_list(Ds *d, Node **head) {
    Node *x, *out = NULL, **pp = &out;
    if (!head) return;
    x = *head;
    while (x) {
        Node *nx = x->next;
        Node *r;
        x->next = NULL;
        r = visit(d, x);
        while (r) {
            Node *rn = r->next;
            r->next = NULL;
            *pp = r;
            pp = &(*pp)->next;
            r = rn;
        }
        x = nx;
    }
    *head = out;
}

static void kids(Ds *d, Node *n) {
    visit_slot(d, &n->left);
    visit_slot(d, &n->right);
    visit_slot(d, &n->expr);
    visit_slot(d, &n->cond);
    visit_slot(d, &n->iftrue);
    visit_slot(d, &n->iffalse);
    visit_slot(d, &n->lvalue);
    visit_slot(d, &n->rvalue);
    visit_slot(d, &n->name_n);
    visit_slot(d, &n->subscript);
    visit_slot(d, &n->field);
    visit_slot(d, &n->to_type);
    visit_slot(d, &n->args);
    visit_list(d, &n->block);
    visit_slot(d, &n->init);
    visit_slot(d, &n->next_for);
    visit_slot(d, &n->stmt);
    visit_slot(d, &n->type);
    visit_slot(d, &n->bitsize);
    visit_list(d, &n->decls);
    visit_list(d, &n->params);
    visit_slot(d, &n->dim);
    visit_slot(d, &n->body);
    visit_slot(d, &n->decl);
    visit_list(d, &n->exprs);
    visit_list(d, &n->stmts);
}

static Node *visit(Ds *d, Node *n) {
    if (!n) return NULL;
    if (is_unop(n, "&") && nk(n->expr, NK_StructRef)) {
        Mem m = member(d, n->expr);
        Node *p;
        if (m.kind == 2) cc_raise("struct: address of indexed member");
        if (m.kind == 1) {
            p = visit(d, m.p);
            if (m.off == 0) return n_cast_t(type_ptr(m.ft, 0, 0), p);
            return n_cast_t(type_ptr(m.ft, 0, 0), byte_ptr_plus(p, m.off));
        }
    }
    if (F.MEMCIDX && nk(n, NK_ArrayRef) && nk(n->name_n, NK_StructRef) && n->name_n->op &&
        strcmp(n->name_n->op, ".") == 0 && nk(n->name_n->name_n, NK_ID) &&
        map_has(d->g->globals, n->name_n->name_n->name)) {
        int c = 0;
        Type *st;
        Field *f;
        if (sc_cval(n->subscript, &c)) {
            st = ty(d, n->name_n->name_n);
            f = (st && strcmp(st->kind, "struct") == 0) ? type_field(st, fld_name(n->name_n)) : NULL;
            if (f && f->ty && strcmp(f->ty->kind, "array") == 0) {
                Var *gv = map_get(d->g->globals, n->name_n->name_n->name);
                int esz = (f->ty->base && f->ty->base->size) ? f->ty->base->size : 1;
                char *nm = cc_strf("%s.%s.%d", n->name_n->name_n->name, fld_name(n->name_n), c);
                ensure_mem(d->g, gv, nm, f->ty->base, gv->addr + f->off + c * esz);
                return n_id(nm);
            }
        }
    }
    if (F.MEMBIDX && nk(n, NK_ArrayRef) && nk(n->name_n, NK_StructRef) && n->name_n->op &&
        strcmp(n->name_n->op, ".") == 0 && nk(n->name_n->name_n, NK_StructRef)) {
        /* MEMBIDX: `x.m[i]`, x a member reached through a pointer and i not constant: the register holds
         * &x + i, the offset of m in x is the displacement */
        int c = 0;
        Type *st = ty(d, n->name_n->name_n);
        Field *f = (st && strcmp(st->kind, "struct") == 0) ? type_field(st, fld_name(n->name_n)) : NULL;
        if (!sc_cval(n->subscript, &c) && f && f->ty && strcmp(f->ty->kind, "array") == 0 && f->ty->base &&
            f->ty->base->size == 1) {
            Mem in = member(d, n->name_n->name_n);
            if (in.kind == 1) {
                Node *xa = visit(d, n_unary("&", n->name_n->name_n));
                Node *a = n_binop("+", n_cast_t(type_ptr(uint_n(1), 0, 0), xa), visit(d, n->subscript));
                a = n_cast_t(type_ptr(f->ty->base, 0, 0), a);
                if (f->off) a = n_binop("+", a, n_int(f->off));
                return n_unary("*", a);
            }
        }
    }
    if (nk(n, NK_StructRef)) return rewrite(d, n);
    if (F.BFWPTR && nk(n, NK_Assignment) && n->op && strcmp(n->op, "=") == 0 &&
        nk(n->lvalue, NK_StructRef) && n->lvalue->op && strcmp(n->lvalue->op, ".") == 0 &&
        !nk(n->lvalue->name_n, NK_ID)) {
        Type *st = ty(d, n->lvalue->name_n);
        Field *bf = st ? type_bit(st, fld_name(n->lvalue)) : NULL;
        int zv = -1;
        if (bf && bf->bwidth == 1 && sc_cval(n->rvalue, &zv) && (zv == 0 || zv == 1)) {
            Mem m = member(d, n->lvalue);
            if (m.kind == 1 && m.ft->size == 2 && m.off % 2 == 0) {
                Node *p = visit(d, m.p);
                Node *c = n_index(n_cast_t(type_ptr(m.ft, 0, 0), p), n_int(m.off / 2));
                if (zv == 0) {
                    Node *asg = node_new(NK_Assignment);
                    asg->op = "&=";
                    asg->lvalue = c;
                    asg->rvalue = n_int((~(1 << bf->bpos)) & 0xFFFF);
                    return asg;
                } else {
                    Node *args = c;
                    args->next = n_int(bf->bpos);
                    return n_call(n_id("_bfwp1"), args);
                }
            }
        }
    }
    if (F.BFWRITE && nk(n, NK_Assignment) && n->op && strcmp(n->op, "=") == 0 &&
        nk(n->lvalue, NK_StructRef) && n->lvalue->op && strcmp(n->lvalue->op, ".") == 0 &&
        nk(n->lvalue->name_n, NK_ID)) {
        Type *st = ty(d, n->lvalue->name_n);
        Field *bf = st ? type_bit(st, fld_name(n->lvalue)) : NULL;
        if (bf) {
            Field *f = type_field(st, fld_name(n->lvalue));
            Var *gv = map_get(d->g->globals, n->lvalue->name_n->name);
            int pos = bf->bpos, w = bf->bwidth, mask, off, zv = -1;
            char *nm;
            Node *val, *a1, *a2;
            if (!f || !gv) cc_raise("struct: %s", fld_name(n->lvalue));
            off = f->off;
            nm = cc_strf("%s.@%d", n->lvalue->name_n->name, off);
            ensure_mem(d->g, gv, nm, f->ty, gv->addr + off);
            mask = (1 << w) - 1;
            if (F.BFBIT && w == 1 && nk(n->rvalue, NK_ID) && ty(d, n->rvalue) && ty_is_bit(ty(d, n->rvalue))) {
                /* BFBIT: a one-bit field set from a bit variable is one read-modify-write of the container */
                Node *args = n_id(nm);
                args->next = n_id(n->rvalue->name);
                args->next->next = n_int(pos);
                return n_call(n_id("_bfwb"), args);
            }
            if (F.BFZERO && nk(n->rvalue, NK_Constant) && sc_cval(n->rvalue, &zv) && zv == 0)
                /* BFZERO: a field set to 0 is only the clear; or-ing in a zero is a no-op */
            {
                /* the clear loads its own mask (`mov rT, #~m; and [c], rT`), as every bit-field write does */
                Node *args = n_id(nm);
                args->next = n_int((~(mask << pos)) & 0xFFFF);
                return n_call(n_id("_bfz"), args);
            }
            val = n_binop("&", visit(d, n->rvalue), n_const("int", cc_strf("0x%X", mask)));
            if (pos) val = n_binop("<<", val, n_int(pos));
            a1 = n_asg("&=", n_id(nm), n_const("int", cc_strf("0x%04X", (~(mask << pos)) & 0xFFFF)));
            a2 = n_asg("|=", n_id(nm), val);
            a1->next = a2;
            return a1;
        }
    }
    kids(d, n);
    return n;
}

void desugar_body(Gen *g, Node *body, Map *env) {
    Ds d;
    int i;
    NVec ds;
    if (!body || !env) return;
    for (i = 0; i < g->globals->n; i++) {
        Var *v = g->globals->vals[i];
        if (v && v->ty) map_put(env, g->globals->keys[i], v->ty);
    }
    for (i = 0; i < g->vars.n; i++) {
        Var *v = g->vars.vals[i];
        if (v && v->ty) map_put(env, g->vars.keys[i], v->ty);
    }
    nvec_init(&ds);
    finder_collect(body, NK_Decl, &ds);
    for (i = 0; i < ds.n; i++) {
        Node *decl = ds.p[i];
        if (decl->name && decl->type) map_put(env, decl->name, cc_type(decl->type, g->typedefs));
    }
    d.g = g;
    d.env = env;
    visit(&d, body);
}
