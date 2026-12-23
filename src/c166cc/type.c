#include "c166cc.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static Type basic_store[32];
static int basic_n;
static Map structs_tab;
static Map pending_tab;
static int structs_ready;
static int allow_pending;

/* Struct layouts are reused by later translation units. The arena is
   cleared between units, so this cache and the types it owns are malloc'd. */
static void *perm_alloc(size_t n) {
    void *p = calloc(1, n ? n : 1);
    if (!p) cc_raise("out of memory");
    return p;
}
static char *perm_strdup(const char *s) {
    size_t n;
    char *d;
    if (!s) return NULL;
    n = strlen(s) + 1;
    d = perm_alloc(n);
    memcpy(d, s, n);
    return d;
}
static void structs_put(Map *m, const char *k, Type *v) {
    int i;
    for (i = 0; i < m->n; i++) {
        if (strcmp(m->keys[i], k) == 0) {
            m->vals[i] = v;
            return;
        }
    }
    if (m->n == m->cap) {
        m->cap = m->cap ? m->cap * 2 : 16;
        m->keys = realloc(m->keys, (size_t)m->cap * sizeof(char *));
        m->vals = realloc(m->vals, (size_t)m->cap * sizeof(void *));
        if (!m->keys || !m->vals) cc_raise("out of memory");
    }
    m->keys[m->n] = perm_strdup(k);
    m->vals[m->n] = v;
    m->n++;
}

static Type *basic_add(const char *kind, int size, int sign) {
    Type *t = &basic_store[basic_n++];
    memset(t, 0, sizeof *t);
    snprintf(t->kind, sizeof t->kind, "%s", kind);
    t->size = size;
    t->sign = sign;
    return t;
}
static Type *BASIC[32];
static const char *BNAMES[32];
static int nb;

static void basic_init(void) {
    if (nb) return;
    struct { const char *n, *k; int sz, sg; } rows[] = {
        {"char", "int", 1, 1}, {"signed char", "int", 1, 1}, {"unsigned char", "int", 1, 0},
        {"short", "int", 2, 1}, {"int", "int", 2, 1}, {"signed", "int", 2, 1},
        {"signed int", "int", 2, 1}, {"unsigned", "int", 2, 0}, {"unsigned int", "int", 2, 0},
        {"unsigned short", "int", 2, 0}, {"short int", "int", 2, 1},
        {"unsigned short int", "int", 2, 0}, {"long", "int", 4, 1}, {"signed long", "int", 4, 1},
        {"unsigned long int", "int", 4, 0}, {"signed short", "int", 2, 1},
        {"unsigned long", "int", 4, 0}, {"long int", "int", 4, 1},
        {"void", "void", 0, 0}, {"bit", "bit", 0, 0},
        {"uint8", "int", 1, 0}, {"sint8", "int", 1, 1}, {"uint16", "int", 2, 0},
        {"sint16", "int", 2, 1}, {"uint32", "int", 4, 0}, {"sint32", "int", 4, 1},
    };
    int i;
    for (i = 0; i < (int)(sizeof rows / sizeof rows[0]); i++) {
        BNAMES[nb] = rows[i].n;
        BASIC[nb] = basic_add(rows[i].k, rows[i].sz, rows[i].sg);
        nb++;
    }
    map_init(&structs_tab);
    map_init(&pending_tab);
    structs_ready = 1;
}
static Type *basic_lookup(const char *name) {
    int i;
    basic_init();
    for (i = 0; i < nb; i++)
        if (strcmp(BNAMES[i], name) == 0) return BASIC[i];
    return NULL;
}

Type *type_new(const char *kind, int size, int sign) {
    Type *t = perm_alloc(sizeof *t);
    snprintf(t->kind, sizeof t->kind, "%s", kind);
    t->size = size;
    t->sign = sign;
    return t;
}
Type *type_ptr(Type *base, int far, int huge) {
    Type *t = type_new("ptr", (far || huge) ? 4 : 2, 0);
    t->base = base;
    t->is_far = far;
    t->is_huge = huge;
    return t;
}
int ty_is_ptr(const Type *t) { return t && !t->is_func && strcmp(t->kind, "ptr") == 0; }
int ty_is_bit(const Type *t) { return t && strcmp(t->kind, "bit") == 0; }
Field *type_field(const Type *t, const char *name) {
    int i;
    if (!t) return NULL;
    for (i = 0; i < t->nfields; i++)
        if (t->fields[i].name && strcmp(t->fields[i].name, name) == 0) return &t->fields[i];
    return NULL;
}
Field *type_bit(const Type *t, const char *name) {
    Field *f = type_field(t, name);
    return (f && f->is_bit) ? f : NULL;
}

static int quals_has(Node *n, const char *q) {
    int i;
    for (i = 0; i < n->nquals; i++)
        if (strcmp(n->quals[i], q) == 0) return 1;
    return 0;
}
static char *id_join(Node *n) {
    if (n->name) return n->name;
    return "";
}

static Type *layout_struct(Node *st, Map *typedefs) {
    int off = 0, align = 1, n = 0, cap = 8;
    Field *fields = perm_alloc((size_t)cap * sizeof(Field));
    int bpos = -1;
    Node *d;
    int un = st->op && strcmp(st->op, "union") == 0, usize = 0;
    for (d = st->decls; d; d = d->next) {
        if (un) {
            if (d->bitsize) cc_raise("bit-field in a union");
            if (off > usize) usize = off;
            off = 0;
        }
        if (d->bitsize) {
            int w = 0;
            if (!F.BITFLD) cc_raise("bit-field members are not supported");
            if (!cval(d->bitsize, &w)) cc_raise("bad bit-field width");
            if (bpos < 0 || bpos + w > 16) {
                if (off % 2) off++;
                bpos = 0;
                off += 2;
                if (align < 2) align = 2;
            }
            if (d->name) {
                if (n == cap) {
                    cap *= 2;
                    Field *nf = perm_alloc((size_t)cap * sizeof(Field));
                    memcpy(nf, fields, (size_t)n * sizeof(Field));
                    fields = nf;
                }
                fields[n].name = perm_strdup(d->name);
                fields[n].off = off - 2;
                fields[n].ty = type_new("int", 2, 0);
                fields[n].is_bit = 1;
                fields[n].bpos = bpos;
                fields[n].bwidth = w;
                n++;
            }
            bpos += w;
            continue;
        }
        bpos = -1;
        Type *ft = cc_type(d->type, typedefs);
        int es = (strcmp(ft->kind, "array") == 0 && ft->base) ? ft->base->size : ft->size;
        int a = (es == 1 && strcmp(ft->kind, "struct") != 0) ? 1 : 2;
        if (strcmp(ft->kind, "struct") == 0) a = ft->size > 1 ? 2 : 1;
        if (off % a) off++;
        if (n == cap) {
            cap *= 2;
            Field *nf = perm_alloc((size_t)cap * sizeof(Field));
            memcpy(nf, fields, (size_t)n * sizeof(Field));
            fields = nf;
        }
        fields[n].name = perm_strdup(d->name);
        fields[n].off = off;
        fields[n].ty = ft;
        n++;
        off += strcmp(ft->kind, "array") == 0 ? ft->nbytes : ft->size;
        if (a > align) align = a;
    }
    if (un && usize > off) off = usize;
    if (off % align) off++;
    Type *t = type_new("struct", off, 0);
    t->fields = fields;
    t->nfields = n;
    t->sname = perm_strdup(st->name);
    return t;
}

Type *cc_type(Node *node, Map *typedefs) {
    basic_init();
    if (!node) cc_raise("missing type");
    if (node->kind == NK_TNode || (node->resolved && node->kind != NK_Typename && node->kind != NK_TypeDecl))
        return node->resolved;
    if (node->kind == NK_Struct || (node->kind == NK_TypeDecl && node->type && node->type->kind == NK_Struct)) {
        Node *st = node->kind == NK_Struct ? node : node->type;
        if (st->decls) {
            Type *t = layout_struct(st, typedefs);
            if (st->name) {
                structs_put(&structs_tab, st->name, t);
                Type *ph = map_get(&pending_tab, st->name);
                if (ph) {
                    *ph = *t;
                    map_del(&pending_tab, st->name);
                }
            }
            return t;
        }
        if (!st->name || !map_get(&structs_tab, st->name)) {
            if (allow_pending && st->name) {
                Type *ph = map_get(&pending_tab, st->name);
                if (!ph) {
                    ph = type_new("struct", 0, 0);
                    structs_put(&pending_tab, st->name, ph);
                }
                return ph;
            }
            cc_raise("unknown struct %s", st->name ? st->name : "");
        }
        return map_get(&structs_tab, st->name);
    }
    if (node->kind == NK_TypeDecl) {
        int vol = quals_has(node, "volatile");
        int cst = quals_has(node, "const");
        Node *t = node->type;
        if (!t || t->kind != NK_IdentifierType)
            cc_raise("unsupported type node %s", t ? nk_name(t->kind) : "null");
        char *name = id_join(t);
        int far = strncmp(name, "far_", 4) == 0;
        int huge = strncmp(name, "huge_", 5) == 0;
        if (far) name += 4;
        if (huge) name += 5;
        Type *b = basic_lookup(name);
        if (!b && typedefs) b = map_get(typedefs, name);
        if (!b) cc_raise("unknown type %s", name);
        Type *r = type_new(b->kind, b->size, b->sign);
        r->base = b->base;
        r->is_vol = vol || b->is_vol;
        r->is_const = cst || b->is_const;
        r->is_far = far;
        r->is_huge = huge;
        r->nbytes = b->nbytes;
        r->fields = b->fields;
        r->nfields = b->nfields;
        r->params = b->params;
        r->nparams = b->nparams;
        return r;
    }
    if (node->kind == NK_PtrDecl && node->type && node->type->kind == NK_FuncDecl) {
        Type *f;
        volatile int raised = 0;
        Type *volatile rt = NULL;
        CC_TRY(jf) {
            rt = node->type->type ? cc_type(node->type->type, typedefs) : NULL;
        } CC_CATCH(jf) {
            raised = 1;
        } CC_END;
        f = type_new("fptr", 4, 0);
        f->base = raised ? NULL : rt;               /* the return type (calls through the pointer) */
        return f;
    }
    if (node->kind == NK_PtrDecl) {
        allow_pending++;
        Type *base;
        int raised = 0;
        CC_TRY(jf) {
            base = cc_type(node->type, typedefs);
        } CC_CATCH(jf) {
            raised = 1;
            base = NULL;
        } CC_END;
        allow_pending--;
        if (raised) cc_reraise();
        {
            Type *pt = type_ptr(base, base->is_far, base->is_huge && !base->is_far);
            /* VOLPTRQ: `T *volatile p`: the pointer object itself is volatile */
            if (F.VOLPTRQ && quals_has(node, "volatile")) pt->is_vol = 1;
            return pt;
        }
    }
    if (node->kind == NK_ArrayDecl) {
        Type *elem = cc_type(node->type, typedefs);
        Type *r = type_new("array", 2, 0);
        r->base = elem;
        int dim = 0;
        if (node->dim && cval(node->dim, &dim))
            r->nbytes = dim * (elem ? (strcmp(elem->kind, "array") == 0 ? elem->nbytes : elem->size) : 0);
        return r;
    }
    if (node->kind == NK_Typename || node->kind == NK_Decl)
        return cc_type(node->type, typedefs);
    cc_raise("unsupported declarator %s", nk_name(node->kind));
    return NULL;
}
