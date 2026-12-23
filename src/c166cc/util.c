#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include "flags.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

const int SCRATCH[SCRATCH_N] = {4, 5, 2, 3, 1, 10, 11};
const int SCRATCH_B[SCRATCH_B_N] = {4, 5, 3, 2, 1};
const int PARAM_REGS[PARAM_N] = {12, 13, 14, 15};
int DPP[4] = {0x1C, 0x3B, 0x10, 0x03};
int DPP0_SAVE[4] = {0x1C, 0x3B, 0x10, 0x03};

char cc_errmsg[1024];
JFrame *cc_jtop;

void cc_raise(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cc_errmsg, sizeof cc_errmsg, fmt, ap);
    va_end(ap);
    if (!cc_jtop) {
        fprintf(stderr, "c166cc: %s\n", cc_errmsg);
        exit(1);
    }
    longjmp(cc_jtop->jb, 1);
}
void cc_reraise(void) {
    if (!cc_jtop) {
        fprintf(stderr, "c166cc: %s\n", cc_errmsg);
        exit(1);
    }
    longjmp(cc_jtop->jb, 1);
}

typedef struct Chunk {
    struct Chunk *prev;
    size_t used, cap;
    char data[1];
} Chunk;
static Chunk *arena;

void *cc_alloc(size_t n) {
    n = (n + 7u) & ~7u;
    if (!arena || arena->used + n > arena->cap) {
        size_t cap = n + 65536;
        if (cap < 1 << 20) cap = 1 << 20;
        Chunk *c = malloc(sizeof(Chunk) + cap);
        if (!c) cc_raise("out of memory");
        c->prev = arena;
        c->used = 0;
        c->cap = cap;
        arena = c;
    }
    void *p = arena->data + arena->used;
    arena->used += n;
    memset(p, 0, n);
    return p;
}
char *cc_strdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char *d = cc_alloc(n + 1);
    memcpy(d, s, n + 1);
    return d;
}
char *cc_strndup(const char *s, size_t n) {
    char *d = cc_alloc(n + 1);
    memcpy(d, s, n);
    d[n] = 0;
    return d;
}
char *cc_strf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char tmp[1024];
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    return cc_strdup(tmp);
}
void cc_arena_reset(void) {
    while (arena) {
        Chunk *p = arena->prev;
        free(arena);
        arena = p;
    }
}
void cc_dpp_reset(void) {
    memcpy(DPP, DPP0_SAVE, sizeof DPP);
}

void map_init(Map *m) { memset(m, 0, sizeof *m); }
static int map_find(const Map *m, const char *k) {
    int i;
    for (i = 0; i < m->n; i++)
        if (strcmp(m->keys[i], k) == 0) return i;
    return -1;
}
void *map_get(const Map *m, const char *k) {
    int i = map_find(m, k);
    return i < 0 ? NULL : m->vals[i];
}
int map_has(const Map *m, const char *k) { return map_find(m, k) >= 0; }
void map_put(Map *m, const char *k, void *v) {
    int i = map_find(m, k);
    if (i >= 0) { m->vals[i] = v; return; }
    if (m->n == m->cap) {
        m->cap = m->cap ? m->cap * 2 : 16;
        m->keys = realloc(m->keys, (size_t)m->cap * sizeof(char *));
        m->vals = realloc(m->vals, (size_t)m->cap * sizeof(void *));
        if (!m->keys || !m->vals) cc_raise("out of memory");
    }
    m->keys[m->n] = cc_strdup(k);
    m->vals[m->n] = v;
    m->n++;
}
void map_del(Map *m, const char *k) {
    int i = map_find(m, k);
    if (i < 0) return;
    memmove(m->keys + i, m->keys + i + 1, (size_t)(m->n - i - 1) * sizeof(char *));
    memmove(m->vals + i, m->vals + i + 1, (size_t)(m->n - i - 1) * sizeof(void *));
    m->n--;
}
void map_clear(Map *m) { m->n = 0; }
void map_put_int(Map *m, const char *k, int v) {
    int *p = cc_alloc(sizeof(int));
    *p = v;
    map_put(m, k, p);
}
int map_int(const Map *m, const char *k, int def) {
    int *p = map_get(m, k);
    return p ? *p : def;
}
void set_add(Map *m, const char *k) { map_put(m, k, (void *)1); }
int set_has(const Map *m, const char *k) { return map_has(m, k); }

void strs_init(Strs *s) { memset(s, 0, sizeof *s); }
void strs_add(Strs *s, const char *v) {
    if (s->n == s->cap) {
        s->cap = s->cap ? s->cap * 2 : 8;
        s->s = realloc(s->s, (size_t)s->cap * sizeof(char *));
        if (!s->s) cc_raise("out of memory");
    }
    s->s[s->n++] = cc_strdup(v);
}
void strs_clear(Strs *s) { s->n = 0; }
int strs_has(const Strs *s, const char *v) {
    int i;
    for (i = 0; i < s->n; i++)
        if (strcmp(s->s[i], v) == 0) return 1;
    return 0;
}

const char *nk_name(NKind k) {
    switch (k) {
    case NK_ID: return "ID";
    case NK_Constant: return "Constant";
    case NK_BinaryOp: return "BinaryOp";
    case NK_UnaryOp: return "UnaryOp";
    case NK_Cast: return "Cast";
    case NK_FuncCall: return "FuncCall";
    case NK_ArrayRef: return "ArrayRef";
    case NK_StructRef: return "StructRef";
    case NK_TernaryOp: return "TernaryOp";
    case NK_Assignment: return "Assignment";
    case NK_Compound: return "Compound";
    case NK_If: return "If";
    case NK_For: return "For";
    case NK_While: return "While";
    case NK_DoWhile: return "DoWhile";
    case NK_Switch: return "Switch";
    case NK_Case: return "Case";
    case NK_Default: return "Default";
    case NK_Return: return "Return";
    case NK_Goto: return "Goto";
    case NK_Label: return "Label";
    case NK_Break: return "Break";
    case NK_Continue: return "Continue";
    case NK_Decl: return "Decl";
    case NK_FuncDef: return "FuncDef";
    case NK_TypeDecl: return "TypeDecl";
    case NK_PtrDecl: return "PtrDecl";
    case NK_ArrayDecl: return "ArrayDecl";
    case NK_FuncDecl: return "FuncDecl";
    case NK_Struct: return "Struct";
    case NK_Pragma: return "Pragma";
    case NK_InitList: return "InitList";
    case NK_ExprList: return "ExprList";
    case NK_ParamList: return "ParamList";
    case NK_IdentifierType: return "IdentifierType";
    case NK_Typename: return "Typename";
    case NK_Typedef: return "Typedef";
    case NK_DeclList: return "DeclList";
    case NK_FileAST: return "FileAST";
    case NK_TNode: return "TNode";
    case NK_Empty: return "EmptyStatement";
    }
    return "Node";
}
Node *node_new(NKind k) {
    Node *n = cc_alloc(sizeof *n);
    n->kind = k;
    return n;
}
int nk(const Node *n, NKind k) { return n && n->kind == k; }
int is_binop(const Node *n, const char *op) {
    return nk(n, NK_BinaryOp) && (!op || strcmp(n->op, op) == 0);
}
int is_unop(const Node *n, const char *op) {
    return nk(n, NK_UnaryOp) && (!op || strcmp(n->op, op) == 0);
}
int g_is_not(const Node *e) { return is_unop(e, "!"); }
int g_is_op(const Node *e, const char *op) { return is_binop(e, op); }
int list_len(const Node *n) {
    int c = 0;
    for (; n; n = n->next) c++;
    return c;
}
Node *n_id(const char *name) {
    Node *n = node_new(NK_ID);
    n->name = cc_strdup(name);
    return n;
}
Node *n_const(const char *ty, const char *value) {
    Node *n = node_new(NK_Constant);
    n->const_type = cc_strdup(ty);
    n->value = cc_strdup(value);
    return n;
}
Node *n_int(int v) {
    return n_const("int", cc_strf("%d", v));
}
Node *n_binop(const char *op, Node *l, Node *r) {
    Node *n = node_new(NK_BinaryOp);
    n->op = cc_strdup(op);
    n->left = l;
    n->right = r;
    return n;
}
Node *n_unary(const char *op, Node *e) {
    Node *n = node_new(NK_UnaryOp);
    n->op = cc_strdup(op);
    n->expr = e;
    return n;
}
Node *n_cast_t(Type *t, Node *e) {
    Node *tn = node_new(NK_TNode);
    tn->resolved = t;
    Node *tyn = node_new(NK_Typename);
    tyn->type = tn;
    Node *n = node_new(NK_Cast);
    n->to_type = tyn;
    n->expr = e;
    return n;
}
Node *n_call(Node *name, Node *args_list) {
    Node *n = node_new(NK_FuncCall);
    n->name_n = name;
    if (args_list) {
        Node *el = node_new(NK_ExprList);
        el->exprs = args_list;
        n->args = el;
    }
    return n;
}
Node *n_index(Node *base, Node *sub) {
    Node *n = node_new(NK_ArrayRef);
    n->name_n = base;
    n->subscript = sub;
    return n;
}
Node *n_asg(const char *op, Node *lv, Node *rv) {
    Node *n = node_new(NK_Assignment);
    n->op = cc_strdup(op);
    n->lvalue = lv;
    n->rvalue = rv;
    return n;
}

static void clone_list(Node **dst, Node *src) {
    Node *head = NULL, **pp = &head;
    for (; src; src = src->next) {
        *pp = node_clone(src);
        pp = &(*pp)->next;
    }
    *dst = head;
}
Node *node_clone(Node *n) {
    if (!n) return NULL;
    Node *d = cc_alloc(sizeof *d);
    *d = *n;
    d->next = NULL;
    d->name = cc_strdup(n->name);
    d->op = cc_strdup(n->op);
    d->value = cc_strdup(n->value);
    d->const_type = cc_strdup(n->const_type);
    d->pragma = cc_strdup(n->pragma);
    d->left = node_clone(n->left);
    d->right = node_clone(n->right);
    d->expr = node_clone(n->expr);
    d->cond = node_clone(n->cond);
    d->iftrue = node_clone(n->iftrue);
    d->iffalse = node_clone(n->iffalse);
    d->lvalue = node_clone(n->lvalue);
    d->rvalue = node_clone(n->rvalue);
    d->name_n = node_clone(n->name_n);
    d->subscript = node_clone(n->subscript);
    d->field = node_clone(n->field);
    d->to_type = node_clone(n->to_type);
    d->args = node_clone(n->args);
    d->init = node_clone(n->init);
    d->next_for = node_clone(n->next_for);
    d->stmt = node_clone(n->stmt);
    d->type = node_clone(n->type);
    d->bitsize = node_clone(n->bitsize);
    d->dim = node_clone(n->dim);
    d->body = node_clone(n->body);
    d->decl = node_clone(n->decl);
    clone_list(&d->block, n->block);
    clone_list(&d->decls, n->decls);
    clone_list(&d->params, n->params);
    clone_list(&d->exprs, n->exprs);
    clone_list(&d->stmts, n->stmts);
    return d;
}

static void walk(Node *n, NKind k, NVec *out, int match) {
    if (!n) return;
    if (match && n->kind == k) nvec_add(out, n);
    walk(n->left, k, out, 1);
    walk(n->right, k, out, 1);
    walk(n->expr, k, out, 1);
    walk(n->cond, k, out, 1);
    walk(n->iftrue, k, out, 1);
    walk(n->iffalse, k, out, 1);
    walk(n->lvalue, k, out, 1);
    walk(n->rvalue, k, out, 1);
    walk(n->name_n, k, out, 1);
    walk(n->subscript, k, out, 1);
    walk(n->field, k, out, 1);
    walk(n->to_type, k, out, 1);
    walk(n->args, k, out, 1);
    walk(n->init, k, out, 1);
    walk(n->next_for, k, out, 1);
    walk(n->stmt, k, out, 1);
    walk(n->type, k, out, 1);
    walk(n->bitsize, k, out, 1);
    walk(n->dim, k, out, 1);
    walk(n->body, k, out, 1);
    walk(n->decl, k, out, 1);
    Node *c;
    for (c = n->block; c; c = c->next) walk(c, k, out, 1);
    for (c = n->decls; c; c = c->next) walk(c, k, out, 1);
    for (c = n->params; c; c = c->next) walk(c, k, out, 1);
    for (c = n->exprs; c; c = c->next) walk(c, k, out, 1);
    for (c = n->stmts; c; c = c->next) walk(c, k, out, 1);
}
void nvec_init(NVec *v) { memset(v, 0, sizeof *v); }
void nvec_add(NVec *v, Node *n) {
    if (v->n == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 16;
        v->p = realloc(v->p, (size_t)v->cap * sizeof(Node *));
        if (!v->p) cc_raise("out of memory");
    }
    v->p[v->n++] = n;
}
void finder_collect(Node *root, NKind k, NVec *out) { walk(root, k, out, 1); }
int finder_any(Node *root, NKind k) {
    NVec v;
    nvec_init(&v);
    finder_collect(root, k, &v);
    return v.n > 0;
}

Op op_none(void) {
    Op o;
    memset(&o, 0, sizeof o);
    o.seg = -1;
    return o;
}
Op op_reg(int r, int size) {
    Op o = op_none();
    snprintf(o.kind, sizeof o.kind, "reg");
    o.val = r;
    o.size = size;
    return o;
}
Op op_imm(int v, int size, const char *sym) {
    Op o = op_none();
    snprintf(o.kind, sizeof o.kind, "imm");
    o.val = v;
    o.size = size;
    o.sym = sym ? cc_strdup(sym) : NULL;
    return o;
}
Op op_mem(int addr, int size) {
    Op o = op_none();
    snprintf(o.kind, sizeof o.kind, "mem");
    o.val = addr;
    o.size = size;
    return o;
}
Op op_ind(int r, int disp, int size) {
    Op o = op_none();
    snprintf(o.kind, sizeof o.kind, "ind");
    o.val = r;
    o.disp = disp;
    o.size = size;
    return o;
}
int op_ok(const Op *o) { return o && o->kind[0]; }

static int parse_int_lit(const char *s, int *out) {
    char buf[64];
    size_t n = strlen(s);
    while (n && (s[n - 1] == 'u' || s[n - 1] == 'U' || s[n - 1] == 'l' || s[n - 1] == 'L')) n--;
    if (n >= sizeof buf) return 0;
    memcpy(buf, s, n);
    buf[n] = 0;
    if (!buf[0]) return 0;
    char *end = NULL;
    long v;
    if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X'))
        v = strtol(buf, &end, 16);
    else if (buf[0] == '0' && (buf[1] == 'b' || buf[1] == 'B'))
        v = strtol(buf + 2, &end, 2);
    else if (buf[0] == '0' && (buf[1] == 'o' || buf[1] == 'O'))
        v = strtol(buf + 2, &end, 8);
    else if (buf[0] == '0' && buf[1] != 0)
        v = strtol(buf, &end, 8);
    else
        v = strtol(buf, &end, 10);
    if (!end || *end) return 0;
    *out = (int)v;
    return 1;
}
static int char_ord(const char *s, int *out) {
    /* A character constant keeps its source spelling, quotes included.
       Exactly one character is accepted. An escape spelling is rejected. */
    size_t n = strlen(s);
    if (n >= 2 && s[0] == '\'' && s[n - 1] == '\'') {
        s++;
        n -= 2;
    }
    if (n != 1) cc_raise("bad character constant");
    *out = (unsigned char)*s;
    return 1;
}
/* LMULK: the typedefs of the unit being compiled, so cval can see a cast to a 32-bit type */
static Map *cval_tdefs;
void cval_set_typedefs(Map *t) { cval_tdefs = t; }
int cast_is_long(Node *e) {
    Type *t;
    if (!cval_tdefs || !nk(e, NK_Cast) || !e->to_type) return 0;
    t = cc_type(e->to_type, cval_tdefs);
    return t && t->size == 4 && strcmp(t->kind, "ptr") != 0;
}
int cval(Node *e, int *out) {
    if (!e) return 0;
    if (nk(e, NK_Constant) && e->const_type &&
        (strcmp(e->const_type, "int") == 0 || strcmp(e->const_type, "char") == 0)) {
        if (strcmp(e->const_type, "char") == 0) return char_ord(e->value, out);
        return parse_int_lit(e->value, out);
    }
    if (is_unop(e, "-")) {
        int v;
        if (!cval(e->expr, &v)) return 0;
        *out = -v;
        return 1;
    }
    if (is_unop(e, "~")) {
        int v;
        if (!cval(e->expr, &v)) return 0;
        *out = (~v) & 0xFFFF;
        return 1;
    }
    if (nk(e, NK_Cast)) return cval(e->expr, out);
    if (nk(e, NK_BinaryOp) && e->op &&
        (!strcmp(e->op, "|") || !strcmp(e->op, "&") || !strcmp(e->op, "^") || !strcmp(e->op, "+") ||
         !strcmp(e->op, "-") || !strcmp(e->op, "*") || !strcmp(e->op, "<<") || !strcmp(e->op, ">>"))) {
        int a, b;
        /* LMULK (wrong-code fix): a product with a 32-bit operand (`(uint32)k1 * k2`) is no 16-bit constant: it
         * was folded to its low word.  Stock multiplies it at run time (069 f_30030 0x302F4, f_5E538 0x5E5A4) */
        if (F.LMULK && e->op[0] == '*' && (cast_is_long(e->left) || cast_is_long(e->right))) return 0;
        if (!cval(e->left, &a) || !cval(e->right, &b)) return 0;
        int r = 0;
        if (e->op[0] == '|') r = a | b;
        else if (e->op[0] == '&') r = a & b;
        else if (e->op[0] == '^') r = a ^ b;
        else if (e->op[0] == '+') r = a + b;
        else if (e->op[0] == '-' && !e->op[1]) r = a - b;
        else if (e->op[0] == '*') r = a * b;
        else if (e->op[0] == '<') r = a << b;
        else if (e->op[0] == '>') r = a >> b;
        else return 0;
        *out = r & 0xFFFF;
        return 1;
    }
    return 0;
}

int cmp_op(const char *op) {
    return op && (strcmp(op, "<") == 0 || strcmp(op, ">") == 0 || strcmp(op, "<=") == 0 ||
                  strcmp(op, ">=") == 0 || strcmp(op, "==") == 0 || strcmp(op, "!=") == 0);
}
const char *cc_ccmap(const char *op, int sign) {
    if (!strcmp(op, "==")) return "cc_EQ";
    if (!strcmp(op, "!=")) return "cc_NE";
    if (!strcmp(op, "<")) return sign ? "cc_SLT" : "cc_ULT";
    if (!strcmp(op, ">=")) return sign ? "cc_SGE" : "cc_UGE";
    if (!strcmp(op, ">")) return sign ? "cc_SGT" : "cc_UGT";
    if (!strcmp(op, "<=")) return sign ? "cc_SLE" : "cc_ULE";
    cc_raise("bad compare %s", op);
    return "";
}
const char *cc_negcmp(const char *op) {
    if (!strcmp(op, "<")) return ">=";
    if (!strcmp(op, ">=")) return "<";
    if (!strcmp(op, ">")) return "<=";
    if (!strcmp(op, "<=")) return ">";
    if (!strcmp(op, "==")) return "!=";
    if (!strcmp(op, "!=")) return "==";
    return op;
}
char *cc_h16(int v) { return cc_strf("#0x%04X", v & 0xFFFF); }
char *cc_h8(int v) {
    if (v < 0) return cc_strf("#0x%04X", v & 0xFFFF);
    return cc_strf("#0x%02X", v & 0xFF);
}
char *cc_rname(int r, int size) {
    if (size == 1) {
        if (r < 0 || r > 7) cc_raise("no byte form of r%d", r);
        return cc_strf("rl%d", r);
    }
    return cc_strf("r%d", r);
}

Var *var_new(const char *name, Type *ty, const char *where) {
    Var *v = cc_alloc(sizeof *v);
    v->name = cc_strdup(name);
    v->ty = ty;
    snprintf(v->where, sizeof v->where, "%s", where);
    v->reg = -1;
    v->bit = -1;
    return v;
}
