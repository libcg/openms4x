#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

enum {
    T_EOF = 0, T_IDENT = 256, T_NUM, T_CHAR, T_STR, T_PRAGMA,
    T_ARROW, T_INC, T_DEC, T_LSH, T_RSH, T_LE, T_GE, T_EQ, T_NE,
    T_LAND, T_LOR, T_ADDE, T_SUBE, T_MULE, T_DIVE, T_MODE,
    T_ANDE, T_ORE, T_XORE, T_LSHE, T_RSHE
};

typedef struct Lexer {
    const char *p;
    int line;
    int tok;
    char *text;
    int at_bol;
} Lexer;

static Lexer L;
static const char *filename;

typedef struct Scope {
    Map names; /* 1 typedef, 2 ordinary */
    struct Scope *up;
} Scope;
static Scope *scope;

static void die(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    cc_raise("%s:%d: %s", filename ? filename : "<input>", L.line, buf);
}

static int is_type_word(const char *s) {
    static const char *w[] = {
        "void", "char", "short", "int", "long", "signed", "unsigned",
        "float", "double", "struct", "union", "enum", NULL
    };
    int i;
    for (i = 0; w[i]; i++)
        if (strcmp(s, w[i]) == 0) return 1;
    return 0;
}
static int lookup_kind(const char *n) {
    Scope *s;
    for (s = scope; s; s = s->up) {
        void *v = map_get(&s->names, n);
        if (v) return (int)(intptr_t)v;
    }
    return 0;
}
static int is_typedef_name(const char *n) { return lookup_kind(n) == 1; }
static void scope_push(void) {
    Scope *s = cc_alloc(sizeof *s);
    map_init(&s->names);
    s->up = scope;
    scope = s;
}
static void scope_pop(void) { if (scope) scope = scope->up; }
static void scope_add(const char *n, int kind) {
    if (!n || !scope) return;
    map_put(&scope->names, n, (void *)(intptr_t)kind);
}

static void next_tok(void) {
    const char *p = L.p;
    for (;;) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\f' || *p == '\v') p++;
        if (*p == '\n') { L.line++; L.at_bol = 1; p++; continue; }
        if (*p == '/' && p[1] == '/') {
            while (*p && *p != '\n') p++;
            continue;
        }
        if (*p == '/' && p[1] == '*') {
            p += 2;
            while (*p && !(*p == '*' && p[1] == '/')) {
                if (*p == '\n') L.line++;
                p++;
            }
            if (*p) p += 2;
            continue;
        }
        break;
    }
    L.p = p;
    if (*p == '#' && L.at_bol) {
        p++;
        while (*p == ' ' || *p == '\t') p++;
        const char *st = p;
        while (*p && *p != '\n') p++;
        if (strncmp(st, "pragma", 6) == 0 && (st[6] == ' ' || st[6] == '\t' || st[6] == 0)) {
            const char *q = st + 6;
            while (*q == ' ' || *q == '\t') q++;
            size_t n = (size_t)(p - q);
            while (n && (q[n - 1] == ' ' || q[n - 1] == '\t' || q[n - 1] == '\r')) n--;
            L.text = cc_strndup(q, n);
            L.tok = T_PRAGMA;
        } else {
            die("directive left by cpp");
        }
        L.p = p;
        L.at_bol = 0;
        return;
    }
    L.at_bol = 0;
    if (!*p) { L.tok = T_EOF; L.text = NULL; return; }
    if (isalpha((unsigned char)*p) || *p == '_') {
        const char *st = p;
        while (isalnum((unsigned char)*p) || *p == '_') p++;
        L.text = cc_strndup(st, (size_t)(p - st));
        L.tok = T_IDENT;
        L.p = p;
        return;
    }
    if (isdigit((unsigned char)*p) || (*p == '.' && isdigit((unsigned char)p[1]))) {
        const char *st = p;
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
            p += 2;
            while (isxdigit((unsigned char)*p)) p++;
        } else {
            while (isdigit((unsigned char)*p)) p++;
            if (*p == '.') { p++; while (isdigit((unsigned char)*p)) p++; }
            if (*p == 'e' || *p == 'E') {
                p++;
                if (*p == '+' || *p == '-') p++;
                while (isdigit((unsigned char)*p)) p++;
            }
        }
        while (*p == 'u' || *p == 'U' || *p == 'l' || *p == 'L') p++;
        L.text = cc_strndup(st, (size_t)(p - st));
        L.tok = T_NUM;
        L.p = p;
        return;
    }
    if (*p == '\'' || *p == '"') {
        char q = *p;
        const char *st = p++;
        while (*p && *p != q) {
            if (*p == '\\' && p[1]) p += 2;
            else p++;
        }
        if (*p == q) p++;
        L.text = cc_strndup(st, (size_t)(p - st));
        L.tok = q == '\'' ? T_CHAR : T_STR;
        L.p = p;
        return;
    }
    int two = 0, tok = *p;
    if (p[0] == '-' && p[1] == '>') { tok = T_ARROW; two = 1; }
    else if (p[0] == '+' && p[1] == '+') { tok = T_INC; two = 1; }
    else if (p[0] == '-' && p[1] == '-') { tok = T_DEC; two = 1; }
    else if (p[0] == '<' && p[1] == '<' && p[2] == '=') { tok = T_LSHE; p += 3; L.tok = tok; L.p = p; L.text = cc_strdup("<<="); return; }
    else if (p[0] == '>' && p[1] == '>' && p[2] == '=') { tok = T_RSHE; p += 3; L.tok = tok; L.p = p; L.text = cc_strdup(">>="); return; }
    else if (p[0] == '<' && p[1] == '<') { tok = T_LSH; two = 1; }
    else if (p[0] == '>' && p[1] == '>') { tok = T_RSH; two = 1; }
    else if (p[0] == '<' && p[1] == '=') { tok = T_LE; two = 1; }
    else if (p[0] == '>' && p[1] == '=') { tok = T_GE; two = 1; }
    else if (p[0] == '=' && p[1] == '=') { tok = T_EQ; two = 1; }
    else if (p[0] == '!' && p[1] == '=') { tok = T_NE; two = 1; }
    else if (p[0] == '&' && p[1] == '&') { tok = T_LAND; two = 1; }
    else if (p[0] == '|' && p[1] == '|') { tok = T_LOR; two = 1; }
    else if (p[0] == '+' && p[1] == '=') { tok = T_ADDE; two = 1; }
    else if (p[0] == '-' && p[1] == '=') { tok = T_SUBE; two = 1; }
    else if (p[0] == '*' && p[1] == '=') { tok = T_MULE; two = 1; }
    else if (p[0] == '/' && p[1] == '=') { tok = T_DIVE; two = 1; }
    else if (p[0] == '%' && p[1] == '=') { tok = T_MODE; two = 1; }
    else if (p[0] == '&' && p[1] == '=') { tok = T_ANDE; two = 1; }
    else if (p[0] == '|' && p[1] == '=') { tok = T_ORE; two = 1; }
    else if (p[0] == '^' && p[1] == '=') { tok = T_XORE; two = 1; }
    if (two) p++;
    p++;
    L.tok = tok;
    L.p = p;
    L.text = NULL;
}
static int is(int t) { return L.tok == t; }
static int eat(int t) {
    if (L.tok != t) return 0;
    next_tok();
    return 1;
}
static void expect(int t, const char *what) {
    if (!eat(t)) die("expected %s", what);
}

static Node *parse_expr(void);
static Node *parse_assign(void);
static Node *parse_stmt(void);
static Node *parse_compound(void);
static int is_type_start(void);

static Node *parse_primary(void) {
    if (is(T_IDENT)) {
        Node *n = n_id(L.text);
        next_tok();
        return n;
    }
    if (is(T_NUM)) {
        Node *n = n_const("int", L.text);
        next_tok();
        return n;
    }
    if (is(T_CHAR)) {
        Node *n = n_const("char", L.text);
        next_tok();
        return n;
    }
    if (is(T_STR)) {
        Node *n = n_const("string", L.text);
        next_tok();
        while (is(T_STR)) {                     /* adjacent literals are joined */
            n->value = cc_strf("%s%s", n->value, L.text);
            next_tok();
        }
        return n;
    }
    if (eat('(')) {
        Node *n = parse_expr();
        expect(')', "')'");
        return n;
    }
    die("expected expression");
    return NULL;
}

static Node *wrap_postfix(Node *n) {
    for (;;) {
        if (eat('[')) {
            Node *a = node_new(NK_ArrayRef);
            a->name_n = n;
            a->subscript = parse_expr();
            expect(']', "']'");
            n = a;
        } else if (eat('(')) {
            Node *c = node_new(NK_FuncCall);
            c->name_n = n;
            if (!is(')')) {
                Node *head = NULL, **pp = &head;
                do {
                    *pp = parse_assign();
                    pp = &(*pp)->next;
                } while (eat(','));
                Node *el = node_new(NK_ExprList);
                el->exprs = head;
                c->args = el;
            }
            expect(')', "')'");
            n = c;
        } else if (eat('.')) {
            Node *s = node_new(NK_StructRef);
            s->name_n = n;
            s->op = cc_strdup(".");
            if (!is(T_IDENT)) die("expected field");
            s->field = n_id(L.text);
            next_tok();
            n = s;
        } else if (eat(T_ARROW)) {
            Node *s = node_new(NK_StructRef);
            s->name_n = n;
            s->op = cc_strdup("->");
            if (!is(T_IDENT)) die("expected field");
            s->field = n_id(L.text);
            next_tok();
            n = s;
        } else if (eat(T_INC)) {
            n = n_unary("p++", n);
        } else if (eat(T_DEC)) {
            n = n_unary("p--", n);
        } else break;
    }
    return n;
}
static Node *parse_postfix(void) { return wrap_postfix(parse_primary()); }

static int is_declspec_tok(void);

static Node *parse_type_name_node(void); /* Typename */

static Node *parse_unary(void) {
    if (eat(T_INC)) return n_unary("++", parse_unary());
    if (eat(T_DEC)) return n_unary("--", parse_unary());
    if (eat('&')) return n_unary("&", parse_unary());
    if (eat('*')) return n_unary("*", parse_unary());
    if (eat('+')) return n_unary("+", parse_unary());
    if (eat('-')) return n_unary("-", parse_unary());
    if (eat('~')) return n_unary("~", parse_unary());
    if (eat('!')) return n_unary("!", parse_unary());
    if (is(T_IDENT) && strcmp(L.text, "sizeof") == 0) {
        next_tok();
        if (is('(')) {
            Lexer save = L;
            next_tok();
            if (is_type_start()) {
                Node *tn = parse_type_name_node();
                expect(')', "')'");
                return n_unary("sizeof", tn);
            }
            L = save;
        }
        return n_unary("sizeof", parse_unary());
    }
    if (is('(') ) {
        Lexer save = L;
        next_tok();
        if (is_type_start()) {
            Node *tn = parse_type_name_node();
            expect(')', "')'");
            Node *c = node_new(NK_Cast);
            c->to_type = tn;
            c->expr = parse_unary();
            return c;
        }
        L = save;
    }
    return parse_postfix();
}

static Node *parse_bin(Node *(*sub)(void), int ops[], const char *names[], int nops) {
    Node *l = sub();
    for (;;) {
        int i, hit = -1;
        for (i = 0; i < nops; i++)
            if (is(ops[i])) { hit = i; break; }
        if (hit < 0) break;
        next_tok();
        Node *r = sub();
        l = n_binop(names[hit], l, r);
    }
    return l;
}
static Node *parse_mul(void) {
    int ops[] = {'*', '/', '%'};
    const char *nm[] = {"*", "/", "%"};
    return parse_bin(parse_unary, ops, nm, 3);
}
static Node *parse_add(void) {
    int ops[] = {'+', '-'};
    const char *nm[] = {"+", "-"};
    return parse_bin(parse_mul, ops, nm, 2);
}
static Node *parse_shift(void) {
    int ops[] = {T_LSH, T_RSH};
    const char *nm[] = {"<<", ">>"};
    return parse_bin(parse_add, ops, nm, 2);
}
static Node *parse_rel(void) {
    int ops[] = {'<', '>', T_LE, T_GE};
    const char *nm[] = {"<", ">", "<=", ">="};
    return parse_bin(parse_shift, ops, nm, 4);
}
static Node *parse_eq(void) {
    int ops[] = {T_EQ, T_NE};
    const char *nm[] = {"==", "!="};
    return parse_bin(parse_rel, ops, nm, 2);
}
static Node *parse_band(void) {
    int ops[] = {'&'};
    const char *nm[] = {"&"};
    return parse_bin(parse_eq, ops, nm, 1);
}
static Node *parse_bxor(void) {
    int ops[] = {'^'};
    const char *nm[] = {"^"};
    return parse_bin(parse_band, ops, nm, 1);
}
static Node *parse_bor(void) {
    int ops[] = {'|'};
    const char *nm[] = {"|"};
    return parse_bin(parse_bxor, ops, nm, 1);
}
static Node *parse_land(void) {
    int ops[] = {T_LAND};
    const char *nm[] = {"&&"};
    return parse_bin(parse_bor, ops, nm, 1);
}
static Node *parse_lor(void) {
    int ops[] = {T_LOR};
    const char *nm[] = {"||"};
    return parse_bin(parse_land, ops, nm, 1);
}
static Node *parse_cond(void) {
    Node *c = parse_lor();
    if (!eat('?')) return c;
    Node *t = parse_expr();
    expect(':', "':'");
    Node *f = parse_cond();
    Node *n = node_new(NK_TernaryOp);
    n->cond = c;
    n->iftrue = t;
    n->iffalse = f;
    return n;
}
static int asg_op(const char **op) {
    if (eat('=')) { *op = "="; return 1; }
    if (eat(T_ADDE)) { *op = "+="; return 1; }
    if (eat(T_SUBE)) { *op = "-="; return 1; }
    if (eat(T_MULE)) { *op = "*="; return 1; }
    if (eat(T_DIVE)) { *op = "/="; return 1; }
    if (eat(T_MODE)) { *op = "%="; return 1; }
    if (eat(T_ANDE)) { *op = "&="; return 1; }
    if (eat(T_ORE)) { *op = "|="; return 1; }
    if (eat(T_XORE)) { *op = "^="; return 1; }
    if (eat(T_LSHE)) { *op = "<<="; return 1; }
    if (eat(T_RSHE)) { *op = ">>="; return 1; }
    return 0;
}
static Node *parse_assign(void) {
    Node *l = parse_cond();
    const char *op;
    if (!asg_op(&op)) return l;
    return n_asg(op, l, parse_assign());
}
static Node *parse_expr(void) {
    Node *e = parse_assign();
    if (!is(',')) return e;
    Node *head = e, **pp = &e->next;
    while (eat(',')) {
        *pp = parse_assign();
        pp = &(*pp)->next;
    }
    Node *el = node_new(NK_ExprList);
    el->exprs = head;
    return el;
}

/* ---------- declarations ---------- */
static int is_qual(void) {
    return is(T_IDENT) && (!strcmp(L.text, "const") || !strcmp(L.text, "volatile"));
}
static int is_storage(void) {
    return is(T_IDENT) && (!strcmp(L.text, "typedef") || !strcmp(L.text, "extern") ||
                           !strcmp(L.text, "static") || !strcmp(L.text, "auto") ||
                           !strcmp(L.text, "register"));
}
static int is_funcspec(void) {
    return is(T_IDENT) && (!strcmp(L.text, "inline") || !strcmp(L.text, "_near") || !strcmp(L.text, "_far") ||
                           !strcmp(L.text, "_interrupt") || !strcmp(L.text, "_using"));
}
static int is_typespec_word(void) {
    return is(T_IDENT) && (is_type_word(L.text) || is_typedef_name(L.text));
}
static int is_declspec_tok(void) {
    return is_qual() || is_storage() || is_funcspec() || is_typespec_word();
}
static int is_type_start(void) { return is_declspec_tok(); }

static void push_str(char ***a, int *n, const char *s) {
    *a = realloc(*a, (size_t)(*n + 1) * sizeof(char *));
    (*a)[*n] = cc_strdup(s);
    (*n)++;
}

typedef struct Spec {
    char **quals; int nq;
    char **storage; int ns;
    char **funcspec; int nf;
    char **tnames; int nt;
    Node *struc;
    int is_typedef;
} Spec;

static Node *parse_struct(void);
static void spec_init(Spec *sp) { memset(sp, 0, sizeof *sp); }

static Node *make_base(Spec *sp) {
    if (sp->struc && sp->nt) die("struct and type name mixed");
    if (!sp->struc && !sp->nt) die("expected type");
    Node *td = node_new(NK_TypeDecl);
    td->quals = sp->quals;
    td->nquals = sp->nq;
    if (sp->struc) {
        td->type = sp->struc;
    } else {
        Node *id = node_new(NK_IdentifierType);
        id->idnames = sp->tnames;
        id->nidnames = sp->nt;
        char buf[128] = {0};
        int i;
        for (i = 0; i < sp->nt; i++) {
            if (i) strncat(buf, " ", sizeof buf - strlen(buf) - 1);
            strncat(buf, sp->tnames[i], sizeof buf - strlen(buf) - 1);
        }
        id->name = cc_strdup(buf);
        td->type = id;
    }
    return td;
}

static void parse_spec(Spec *sp) {
    int saw = 0;
    while (is_qual() || is_storage() || is_funcspec() ||
           (is(T_IDENT) && (is_type_word(L.text) || is_typedef_name(L.text)))) {
        if (is_qual()) {
            push_str(&sp->quals, &sp->nq, L.text);
            next_tok();
            saw = 1;
            continue;
        }
        if (is_storage()) {
            if (!strcmp(L.text, "typedef")) sp->is_typedef = 1;
            push_str(&sp->storage, &sp->ns, L.text);
            next_tok();
            saw = 1;
            continue;
        }
        if (is_funcspec()) {
            if (!strcmp(L.text, "_interrupt")) {
                next_tok();
                if (is('(')) {
                    next_tok();
                    if (!is(')')) next_tok();
                    expect(')', "')'");
                }
                push_str(&sp->funcspec, &sp->nf, "_interrupt");
            } else if (!strcmp(L.text, "_using")) {
                unsigned long bank;
                char buf[32];
                next_tok();
                expect('(', "'('");
                if (!is(T_NUM)) die("expected register bank address in _using(...)");
                bank = strtoul(L.text, NULL, 0);
                next_tok();
                expect(')', "')'");
                snprintf(buf, sizeof buf, "_using:%04lX", bank & 0xFFFFUL);
                push_str(&sp->funcspec, &sp->nf, buf);
            } else {
                push_str(&sp->funcspec, &sp->nf, L.text);
                next_tok();
            }
            saw = 1;
            continue;
        }
        if (is(T_IDENT) && (!strcmp(L.text, "struct") || !strcmp(L.text, "union"))) {
            if (sp->struc || sp->nt) break;
            sp->struc = parse_struct();
            saw = 1;
            continue;
        }
        if (is(T_IDENT) && is_typedef_name(L.text) && (sp->nt || sp->struc)) break;
        if (is(T_IDENT) && is_type_word(L.text) && !strcmp(L.text, "struct")) continue;
        if (is(T_IDENT) && (is_type_word(L.text) || (is_typedef_name(L.text) && !sp->nt && !sp->struc))) {
            if (!strcmp(L.text, "struct") || !strcmp(L.text, "union") || !strcmp(L.text, "enum"))
                die("unsupported type %s", L.text);
            push_str(&sp->tnames, &sp->nt, L.text);
            next_tok();
            saw = 1;
            /* a typedef name ends the spec; more words would be the declarator */
            if (!is_type_word(sp->tnames[sp->nt - 1])) break;
            continue;
        }
        break;
    }
    (void)saw;
}

/* declarator */
static Node *apply_suffix(Node *base, int abstract);
static Node *parse_declarator(Node *base, char **name, int abstract);

static Node *parse_param_list(void) {
    Node *pl = node_new(NK_ParamList);
    if (is(')')) return pl;
    Node *head = NULL, **pp = &head;
    do {
        if (is(T_IDENT) && !strcmp(L.text, "...")) die("ellipsis");
        Spec sp;
        spec_init(&sp);
        if (!is_declspec_tok()) die("expected parameter");
        parse_spec(&sp);
        char *nm = NULL;
        Node *base = make_base(&sp);
        int abs = 1;
        /* a name may follow */
        Node *ty = parse_declarator(base, &nm, abs);
        if (nm) {
            Node *d = node_new(NK_Decl);
            d->name = nm;
            d->type = ty;
            d->storage = sp.storage; d->nstorage = sp.ns;
            d->funcspec = sp.funcspec; d->nfuncspec = sp.nf;
            *pp = d;
        } else {
            Node *tn = node_new(NK_Typename);
            tn->type = ty;
            tn->quals = sp.quals; tn->nquals = sp.nq;
            *pp = tn;
        }
        pp = &(*pp)->next;
    } while (eat(','));
    pl->params = head;
    return pl;
}

static Node *apply_suffix(Node *base, int abstract) {
    (void)abstract;
    while (is('[') || is('(')) {
        if (eat('[')) {
            /* a[m][n] is an array of m arrays of n: the first dimension is the outermost */
            Node *dims[16];
            int nd = 0;
            do {
                if (nd >= 16) die("too many array dimensions");
                dims[nd] = NULL;
                if (!is(']')) dims[nd] = parse_assign();
                expect(']', "']'");
                nd++;
            } while (eat('['));
            while (nd-- > 0) {
                Node *a = node_new(NK_ArrayDecl);
                a->type = base;
                a->dim = dims[nd];
                base = a;
            }
        } else {
            next_tok(); /* ( */
            Node *f = node_new(NK_FuncDecl);
            f->type = base;
            f->args = parse_param_list();
            expect(')', "')'");
            base = f;
        }
    }
    return base;
}

static Node *parse_declarator(Node *base, char **name, int abstract) {
    while (is('*')) {
        Node *p = node_new(NK_PtrDecl);
        next_tok();
        while (is_qual()) {
            push_str(&p->quals, &p->nquals, L.text);
            next_tok();
        }
        p->type = base;
        base = p;
    }
    if (is('(')) {
        Lexer mark = L;
        next_tok();
        parse_declarator(node_new(NK_TypeDecl), NULL, 1);
        expect(')', "')'");
        base = apply_suffix(base, abstract);
        Lexer after = L;
        L = mark;
        next_tok();
        base = parse_declarator(base, name, abstract);
        expect(')', "')'");
        L = after;
        return base;
    }
    if (is(T_IDENT)) {
        if (name) *name = cc_strdup(L.text);
        next_tok();
    } else if (!abstract) {
        die("expected declarator");
    }
    return apply_suffix(base, abstract);
}

static Node *parse_struct(void) {
    Node *st = node_new(NK_Struct);
    if (!strcmp(L.text, "union")) st->op = cc_strdup("union");   /* every member at offset 0 */
    next_tok(); /* struct or union */
    if (is(T_IDENT)) {
        st->name = cc_strdup(L.text);
        next_tok();
    }
    if (!eat('{')) return st;
    Node *head = NULL, **pp = &head;
    while (!is('}') && !is(T_EOF)) {
        if (!is_declspec_tok()) die("expected member");
        Spec sp;
        spec_init(&sp);
        parse_spec(&sp);
        if (sp.struc && !sp.nt && is(';')) {
            Node *d = node_new(NK_Decl);
            d->type = sp.struc;
            *pp = d;
            pp = &d->next;
            expect(';', "';'");
            continue;
        }
        if (!sp.nt && !sp.struc) die("expected member type");
        do {
            Node *d = node_new(NK_Decl);
            d->quals = sp.quals;
            d->nquals = sp.nq;
            d->storage = sp.storage;
            d->nstorage = sp.ns;
            if (is(':')) {
                /* unnamed bit-field: the declarator is the type alone */
                d->type = make_base(&sp);
                next_tok();
                d->bitsize = parse_cond();
            } else {
                char *name = NULL;
                d->type = parse_declarator(make_base(&sp), &name, 0);
                d->name = name;
                if (eat(':')) d->bitsize = parse_cond();
            }
            *pp = d;
            pp = &d->next;
        } while (eat(','));
        expect(';', "';'");
    }
    expect('}', "'}'");
    st->decls = head;
    return st;
}

static Node *parse_type_name_node(void) {
    Spec sp;
    spec_init(&sp);
    parse_spec(&sp);
    Node *base = make_base(&sp);
    char *nm = NULL;
    Node *ty = parse_declarator(base, &nm, 1);
    Node *tn = node_new(NK_Typename);
    tn->type = ty;
    tn->quals = sp.quals;
    tn->nquals = sp.nq;
    return tn;
}

static Node *parse_initializer(void) {
    if (eat('{')) {
        Node *ini = node_new(NK_InitList);
        Node *head = NULL, **pp = &head;
        if (!is('}')) {
            do {
                if (is('}')) break;             /* trailing comma */
                *pp = parse_initializer();
                pp = &(*pp)->next;
            } while (eat(','));
        }
        expect('}', "'}'");
        ini->exprs = head;
        return ini;
    }
    return parse_assign();
}

static Node *one_decl(Spec *sp, int *is_funcdef) {
    *is_funcdef = 0;
    Node *base = make_base(sp);
    char *name = NULL;
    Node *ty = parse_declarator(base, &name, 0);
    if (ty->kind == NK_FuncDecl && is('{')) {
        *is_funcdef = 1;
        Node *d = node_new(NK_Decl);
        d->name = name;
        d->type = ty;
        d->storage = sp->storage; d->nstorage = sp->ns;
        d->funcspec = sp->funcspec; d->nfuncspec = sp->nf;
        d->quals = sp->quals; d->nquals = sp->nq;
        if (name) scope_add(name, sp->is_typedef ? 1 : 2);
        /* parameters are in scope for the body */
        scope_push();
        if (ty->args && ty->args->params) {
            Node *p;
            for (p = ty->args->params; p; p = p->next)
                if (p->name) scope_add(p->name, 2);
        }
        Node *body = parse_compound();
        scope_pop();
        Node *fd = node_new(NK_FuncDef);
        fd->decl = d;
        fd->body = body;
        return fd;
    }
    Node *d = node_new(NK_Decl);
    d->name = name;
    d->type = ty;
    d->storage = sp->storage; d->nstorage = sp->ns;
    d->funcspec = sp->funcspec; d->nfuncspec = sp->nf;
    d->quals = sp->quals; d->nquals = sp->nq;
    if (eat('=')) d->init = parse_initializer();
    if (name) scope_add(name, sp->is_typedef ? 1 : 2);
    if (sp->is_typedef) {
        Node *td = node_new(NK_Typedef);
        td->name = name;
        td->type = ty;
        td->quals = sp->quals; td->nquals = sp->nq;
        return td;
    }
    return d;
}

static Node *parse_decl_or_func(int *more) {
    /* returns the first node; *more lists extra declarators via next, except funcdef */
    Spec sp;
    spec_init(&sp);
    parse_spec(&sp);
    if (sp.struc && !sp.nt && is(';')) {
        Node *d = node_new(NK_Decl);
        d->type = sp.struc;
        d->storage = sp.storage; d->nstorage = sp.ns;
        expect(';', "';'");
        *more = 0;
        return d;
    }
    int is_fd = 0;
    Node *first = one_decl(&sp, &is_fd);
    if (is_fd) { *more = 0; return first; }
    Node *last = first;
    while (eat(',')) {
        /* Further declarators share the spec. A typedef is one declaration per name. */
        int fd = 0;
        Node *n = one_decl(&sp, &fd);
        if (fd) die("function definition after comma");
        last->next = n;
        last = n;
    }
    expect(';', "';'");
    *more = 1;
    return first;
}

static Node *parse_stmt(void) {
    if (is('{')) return parse_compound();
    if (is(T_PRAGMA)) {
        Node *n = node_new(NK_Pragma);
        n->pragma = cc_strdup(L.text);
        next_tok();
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "if")) {
        next_tok();
        expect('(', "'('");
        Node *n = node_new(NK_If);
        n->cond = parse_expr();
        expect(')', "')'");
        n->iftrue = parse_stmt();
        if (is(T_IDENT) && !strcmp(L.text, "else")) {
            next_tok();
            n->iffalse = parse_stmt();
        }
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "while")) {
        next_tok();
        expect('(', "'('");
        Node *n = node_new(NK_While);
        n->cond = parse_expr();
        expect(')', "')'");
        n->stmt = parse_stmt();
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "do")) {
        next_tok();
        Node *n = node_new(NK_DoWhile);
        n->stmt = parse_stmt();
        if (!(is(T_IDENT) && !strcmp(L.text, "while"))) die("expected while");
        next_tok();
        expect('(', "'('");
        n->cond = parse_expr();
        expect(')', "')'");
        expect(';', "';'");
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "for")) {
        next_tok();
        expect('(', "'('");
        Node *n = node_new(NK_For);
        if (!is(';')) {
            if (is_type_start()) {
                int more = 0;
                Node *d = parse_decl_or_func(&more);
                if (d->next) {
                    Node *dl = node_new(NK_DeclList);
                    dl->decls = d;
                    n->init = dl;
                } else n->init = d;
            } else {
                n->init = parse_expr();
                expect(';', "';'");
            }
        } else expect(';', "';'");
        if (!is(';')) n->cond = parse_expr();
        expect(';', "';'");
        if (!is(')')) n->next_for = parse_expr();
        expect(')', "')'");
        n->stmt = parse_stmt();
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "switch")) {
        next_tok();
        expect('(', "'('");
        Node *n = node_new(NK_Switch);
        n->cond = parse_expr();
        expect(')', "')'");
        n->stmt = parse_stmt();
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "case")) {
        next_tok();
        Node *n = node_new(NK_Case);
        n->expr = parse_cond();
        expect(':', "':'");
        Node *head = NULL, **pp = &head;
        while (!is('}') && !is(T_EOF) &&
               !(is(T_IDENT) && (!strcmp(L.text, "case") || !strcmp(L.text, "default")))) {
            *pp = parse_stmt();
            pp = &(*pp)->next;
        }
        n->stmts = head;
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "default")) {
        next_tok();
        expect(':', "':'");
        Node *n = node_new(NK_Default);
        Node *head = NULL, **pp = &head;
        while (!is('}') && !is(T_EOF) &&
               !(is(T_IDENT) && (!strcmp(L.text, "case") || !strcmp(L.text, "default")))) {
            *pp = parse_stmt();
            pp = &(*pp)->next;
        }
        n->stmts = head;
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "return")) {
        next_tok();
        Node *n = node_new(NK_Return);
        if (!is(';')) n->expr = parse_expr();
        expect(';', "';'");
        return n;
    }
    if (is(T_IDENT) && !strcmp(L.text, "break")) {
        next_tok();
        expect(';', "';'");
        return node_new(NK_Break);
    }
    if (is(T_IDENT) && !strcmp(L.text, "continue")) {
        next_tok();
        expect(';', "';'");
        return node_new(NK_Continue);
    }
    if (is(T_IDENT) && !strcmp(L.text, "goto")) {
        next_tok();
        if (!is(T_IDENT)) die("expected label");
        Node *n = node_new(NK_Goto);
        n->name = cc_strdup(L.text);
        next_tok();
        expect(';', "';'");
        return n;
    }
    if (is(';')) {
        next_tok();
        return node_new(NK_Empty);
    }
    if (is(T_IDENT) && !is_typedef_name(L.text)) {
        Lexer save = L;
        char *nm = cc_strdup(L.text);
        next_tok();
        if (eat(':')) {
            Node *n = node_new(NK_Label);
            n->name = nm;
            n->stmt = parse_stmt();
            return n;
        }
        L = save;
    }
    if (is_type_start()) {
        int more = 0;
        Node *d = parse_decl_or_func(&more);
        if (d->next) {
            Node *dl = node_new(NK_DeclList);
            dl->decls = d;
            return dl;
        }
        return d;
    }
    Node *e = parse_expr();
    expect(';', "';'");
    return e;
}

static Node *parse_compound(void) {
    expect('{', "'{'");
    scope_push();
    Node *n = node_new(NK_Compound);
    Node *head = NULL, **pp = &head;
    while (!is('}') && !is(T_EOF)) {
        *pp = parse_stmt();
        pp = &(*pp)->next;
    }
    expect('}', "'}'");
    scope_pop();
    n->block = head;
    return n;
}

static Node *parse_translation(void) {
    Node *file = node_new(NK_FileAST);
    Node *head = NULL, **pp = &head;
    while (!is(T_EOF)) {
        if (is(T_PRAGMA)) {
            Node *n = node_new(NK_Pragma);
            n->pragma = cc_strdup(L.text);
            n->name = n->pragma;
            next_tok();
            *pp = n; pp = &n->next;
            continue;
        }
        if (is(';')) { next_tok(); continue; }
        int more = 0;
        Node *d = parse_decl_or_func(&more);
        while (d) {
            Node *nx = d->next;
            d->next = NULL;
            *pp = d;
            pp = &d->next;
            d = nx;
        }
    }
    file->decls = head;
    return file;
}

/* FileAST children: the walker and the driver look at ext. Add ext as decls.
   cc_parse uses decls as the external list. Documented: FileAST.decls. */

Node *cc_parse_string(const char *src, const char *name) {
    filename = name;
    memset(&L, 0, sizeof L);
    L.p = src;
    L.line = 1;
    L.at_bol = 1;
    scope = NULL;
    scope_push();
    scope_add("bit", 1);
    next_tok();
    Node *file = parse_translation();
    scope_pop();
    return file;
}

/* The compile driver prepends the bit typedef itself, so a second typedef int bit
   in the prelude is also parsed. scope_add replaces. Both are fine. */
