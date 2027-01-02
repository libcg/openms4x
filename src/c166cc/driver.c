#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Map g_inlines;
/* FNDIST: call distance of functions declared _near / _far in this file ("near" / "far") */
Map g_fndist;

extern Node *cc_parse_string(const char *src, const char *name);
extern void sym_reset(void);
extern void sym_load_dir(const char *dir);
extern char *sym_cpp_include(void);
extern void sym_root_of(const char *dir, char *root, size_t cap);

static int sw_version(void) {
    return F.SW_VERSION ? F.SW_VERSION : 430069;
}

static char *read_pipe(const char *cmd) {
    FILE *p = popen(cmd, "r");
    size_t cap = 65536, n = 0;
    char *b;
    if (!p) cc_raise("cannot run cpp");
    b = malloc(cap);
    if (!b) cc_raise("out of memory");
    for (;;) {
        size_t g;
        if (n + 4096 > cap) {
            cap *= 2;
            b = realloc(b, cap);
            if (!b) cc_raise("out of memory");
        }
        g = fread(b + n, 1, cap - n - 1, p);
        n += g;
        if (g == 0) break;
    }
    b[n] = 0;
    if (pclose(p) != 0) {
        free(b);
        cc_raise("cpp failed");
    }
    return b;
}

static int has_spec(char **a, int n, const char *s) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(a[i], s) == 0) return 1;
    return 0;
}

/* FNDIST: a function declared or defined with _near / _far keeps that call distance (TASKING function qualifiers). */
static void note_fndist(Node *d) {
    if (!F.FNDIST || !d || !d->name) return;
    if (has_spec(d->funcspec, d->nfuncspec, "_far")) map_put(&g_fndist, d->name, "far");
    else if (has_spec(d->funcspec, d->nfuncspec, "_near")) map_put(&g_fndist, d->name, "near");
}

/* REDECLCHK: two declarations of one object must agree on its type (qualifiers and an array bound left open do
 * not count). Two source names bound to one address are a deliberate overlay and are not compared. */
extern int sym_bind_count(const char *sym);
static int decl_ty_same(const Type *a, const Type *b) {
    if (a == b) return 1;
    if (!a || !b) return 0;
    if (strcmp(a->kind, b->kind) != 0) return 0;
    if (a->size != b->size || a->sign != b->sign) return 0;
    if (a->is_far != b->is_far || a->is_huge != b->is_huge) return 0;
    if (!strcmp(a->kind, "ptr") || !strcmp(a->kind, "array") || !strcmp(a->kind, "fptr"))
        return decl_ty_same(a->base, b->base);
    if (!strcmp(a->kind, "struct")) {
        if (a->sname && b->sname) return strcmp(a->sname, b->sname) == 0;
        return a->fields == b->fields;
    }
    return 1;
}

static void decl_ty_text(const Type *t, char *buf, size_t n) {
    if (!t) {
        snprintf(buf, n, "?");
        return;
    }
    if (!strcmp(t->kind, "ptr")) {
        char b[64];
        decl_ty_text(t->base, b, sizeof b);
        snprintf(buf, n, "%s *%s%s", b, t->is_huge ? "_huge " : t->is_far ? "_far " : "", t->is_const ? "const" : "");
        return;
    }
    if (!strcmp(t->kind, "array")) {
        char b[64];
        decl_ty_text(t->base, b, sizeof b);
        snprintf(buf, n, "%s[]", b);
        return;
    }
    if (!strcmp(t->kind, "struct")) {
        snprintf(buf, n, "struct %s", t->sname ? t->sname : "");
        return;
    }
    if (!strcmp(t->kind, "int")) {
        snprintf(buf, n, "%s%s", t->sign ? "" : "unsigned ", t->size == 1 ? "char" : t->size == 4 ? "long" : "int");
        return;
    }
    snprintf(buf, n, "%s", t->kind);
}

static void add_global(Map *typedefs, Map *globals, Node *d) {
    Type *ty;
    Var *v;
    volatile int phys = 0, bit = 0, has_bit = 0;
    if (!d->name) {
        if (d->type) cc_type(d->type, typedefs);
        return;
    }
    if (d->type && d->type->kind == NK_FuncDecl) {
        Type *ret = cc_type(d->type->type, typedefs);
        Type *ft = type_new(ret->kind, ret->size, ret->sign);
        Node *p;
        int np = 0;
        ft->is_func = 1;
        if (d->type->args) {
            for (p = d->type->args->params; p; p = p->next) {
                Type *pt;
                if (nk(p, NK_Typename) && p->type && p->type->type &&
                    nk(p->type->type, NK_IdentifierType) && p->type->type->name &&
                    strcmp(p->type->type->name, "void") == 0)
                    continue;
                pt = cc_type(p->type ? p->type : p, typedefs);
                if (np < 32) {
                    if (!ft->params) ft->params = cc_alloc(32 * sizeof(Type *));
                    ft->params[np++] = pt;
                }
            }
        }
        ft->nparams = np;
        v = var_new(d->name, ft, "func");
        map_put(globals, d->name, v);
        return;
    }
    ty = cc_type(d->type, typedefs);
    if (d->name[0] == 'l' && d->name[1] == '_') {
        const char *h = d->name + 2;
        int ok = 1;
        size_t n = strlen(h);
        if (n >= 4 && n <= 6) {
            size_t i;
            for (i = 0; i < n; i++) if (!isxdigit((unsigned char)h[i])) ok = 0;
            if (ok) {
                volatile int mapped = (int)strtol(h, NULL, 16), skip = 0;
                if (cc_vmap_active()) {
                    CC_TRY(jl) {
                        int oa = mapped, ob = 0;
                        cc_vmap_data(mapped, 0, 0, d->name, &oa, &ob);
                        mapped = oa;
                    } CC_CATCH(jl) {
                        if (strncmp(cc_errmsg, "NoCounterpart:", 14) == 0)
                            skip = 1;
                        else
                            cc_reraise();
                    } CC_END;
                    if (skip) return;
                }
                v = var_new(d->name, ty, "mem");
                v->has_addr = 1;
                v->addr = mapped;
                map_put(globals, d->name, v);
                return;
            }
        }
    }
    if (F.CDDP && d->name[0] == '_' && d->name[1] == '_' && d->name[2]) {
        /* CDDP: a layout symbol of the link script; only initialised data may take its address */
        v = var_new(d->name, ty, "layout");
        map_put(globals, d->name, v);
        return;
    }
    /* A variable with no address in this version is omitted. A later use is an error. */
    {
        volatile int skip = 0;
        CC_TRY(jf) {
            int p = 0, b = 0, hb = 0;
            cc_phys_of_name(d->name, &p, &b, &hb);
            phys = p;
            bit = b;
            has_bit = hb;
        } CC_CATCH(jf) {
            if (strncmp(cc_errmsg, "NoCounterpart:", 14) == 0)
                skip = 1;
            else
                cc_reraise();
        } CC_END;
        if (skip) return;
    }
    if (has_bit < 0) cc_raise("global %s has no address suffix", d->name);
    if (F.REDECLCHK && map_has(globals, d->name)) {
        Var *pv = map_get(globals, d->name);
        if (pv && pv->ty && ty && strcmp(pv->where, "func") != 0 && !decl_ty_same(pv->ty, ty) &&
            sym_bind_count(d->name) < 2) {
            char ta[80], tb[80];
            decl_ty_text(pv->ty, ta, sizeof ta);
            decl_ty_text(ty, tb, sizeof tb);
            cc_raise("conflicting declarations of %s: '%s' and '%s'", d->name, ta, tb);
        }
    }
    v = var_new(d->name, ty, "mem");
    v->has_addr = 1;
    if (ty_is_bit(ty)) {
        v->addr = phys;
        v->has_bit = 1;
        v->bit = bit;
    } else if (strncmp(d->name, "fv_", 3) == 0 || strncmp(d->name, "fc_", 3) == 0 ||
               strncmp(d->name, "fl_", 3) == 0) {
        v->addr = phys & 0x3FFF;
        v->has_page = 1;
        v->page = phys >> 14;
    } else {
        int di, found = 0;
        for (di = 0; di < 4; di++)
            if ((phys >> 14) == DPP[di]) { v->addr = (di << 14) | (phys & 0x3FFF); found = 1; break; }
        if (!found) { v->addr = phys & 0x3FFF; v->has_page = 1; v->page = phys >> 14; }
    }
    map_put(globals, d->name, v);
}

static int ty_align(const Type *t) {
    int i, a = 1;
    if (!t) return 1;
    if (!strcmp(t->kind, "array")) return ty_align(t->base);
    if (!strcmp(t->kind, "struct")) {
        for (i = 0; i < t->nfields; i++)
            if (ty_align(t->fields[i].ty) > a) a = 2;
        return a;
    }
    return t->size >= 2 ? 2 : 1;
}

static void copy_set(Map *dst, const Map *src) {
    int i;
    for (i = 0; i < src->n; i++) set_add(dst, src->keys[i]);
}

static char *dirname_of(const char *path) {
    const char *sl = strrchr(path, '/');
    if (!sl) return cc_strdup(".");
    if (sl == path) return cc_strdup("/");
    return cc_strndup(path, (size_t)(sl - path));
}

/* ---------- explicit target compilation options ---------- */

typedef struct {
    char *file;             /* NULL = global CLI default, else basename match */
    int dpp_set[4];
    int dpp_val[4];
    int has_icall;
    int icall;
    int has_flh;
    int flh;
    int has_no_fark2;
    int no_fark2;
    int has_no_xrnp;
    int no_xrnp;
    int has_no_uclim2;
    int no_uclim2;
    int has_no_bytezext;
    int no_bytezext;
} TargetOpts;

typedef struct {
    char *file;             /* NULL = global, else basename match */
    int run_addr;
    char **syms;
    int nsyms;
} CliRunGroup;

static TargetOpts g_cli_opts;
static TargetOpts *g_file_opts;
static int g_nfile_opts;
static TargetOpts g_active_opts;

static CliRunGroup *g_cli_runs;
static int g_ncli_runs;

static TargetOpts *get_opts(const char *file) {
    int i;
    if (!file) return &g_cli_opts;
    for (i = 0; i < g_nfile_opts; i++)
        if (strcmp(g_file_opts[i].file, file) == 0) return &g_file_opts[i];
    g_file_opts = realloc(g_file_opts, (size_t)(g_nfile_opts + 1) * sizeof *g_file_opts);
    if (!g_file_opts) cc_raise("out of memory");
    memset(&g_file_opts[g_nfile_opts], 0, sizeof g_file_opts[g_nfile_opts]);
    g_file_opts[g_nfile_opts].file = strdup(file);
    return &g_file_opts[g_nfile_opts++];
}

void cc_opt_add_dpp(const char *file, const char *spec) {
    TargetOpts *o = get_opts(file);
    const char *p = spec;
    while (p && *p) {
        char *eq = strchr(p, '=');
        int idx, val;
        if (!eq) cc_raise("bad --dpp spec: %s", spec);
        idx = (int)strtol(p, NULL, 0);
        val = (int)strtol(eq + 1, NULL, 0);
        if (idx < 0 || idx > 3) cc_raise("bad --dpp register %d in %s", idx, spec);
        o->dpp_set[idx] = 1;
        o->dpp_val[idx] = val;
        p = strchr(eq + 1, ',');
        if (p) p++;
    }
}

void cc_opt_set_icall(const char *file, int addr) {
    TargetOpts *o = get_opts(file);
    o->has_icall = 1;
    o->icall = addr;
}

void cc_opt_set_far_long_helper(const char *file, int addr) {
    TargetOpts *o = get_opts(file);
    o->has_flh = 1;
    o->flh = addr;
}

void cc_opt_set_no_fark2(const char *file) {
    TargetOpts *o = get_opts(file);
    o->has_no_fark2 = 1;
    o->no_fark2 = 1;
}

void cc_opt_set_no_xrnp(const char *file) {
    TargetOpts *o = get_opts(file);
    o->has_no_xrnp = 1;
    o->no_xrnp = 1;
}

void cc_opt_set_no_uclim2(const char *file) {
    TargetOpts *o = get_opts(file);
    o->has_no_uclim2 = 1;
    o->no_uclim2 = 1;
}

void cc_opt_set_no_bytezext(const char *file) {
    TargetOpts *o = get_opts(file);
    o->has_no_bytezext = 1;
    o->no_bytezext = 1;
}

void cc_opt_add_run(const char *file, const char *spec) {
    const char *colon = strchr(spec, ':');
    const char *p;
    CliRunGroup *rg;
    int cap = 0;
    if (!colon) cc_raise("bad --run spec (expected ADDR:SYM1,SYM2,...): %s", spec);
    g_cli_runs = realloc(g_cli_runs, (size_t)(g_ncli_runs + 1) * sizeof *g_cli_runs);
    if (!g_cli_runs) cc_raise("out of memory");
    rg = &g_cli_runs[g_ncli_runs++];
    rg->file = file ? strdup(file) : NULL;
    rg->run_addr = (int)strtol(spec, NULL, 0);
    rg->syms = NULL;
    rg->nsyms = 0;
    p = colon + 1;
    while (*p) {
        const char *c = strchr(p, ',');
        size_t len = c ? (size_t)(c - p) : strlen(p);
        if (len > 0) {
            char *nm = malloc(len + 1);
            if (!nm) cc_raise("out of memory");
            memcpy(nm, p, len);
            nm[len] = 0;
            if (rg->nsyms == cap) {
                cap = cap ? cap * 2 : 8;
                rg->syms = realloc(rg->syms, (size_t)cap * sizeof(char *));
                if (!rg->syms) cc_raise("out of memory");
            }
            rg->syms[rg->nsyms++] = nm;
        }
        if (!c) break;
        p = c + 1;
    }
}

void cc_opt_load_file_flags(const char *path) {
    FILE *fp = fopen(path, "r");
    char line[4096];
    if (!fp) cc_raise("cannot open --file-flags %s", path);
    while (fgets(line, sizeof line, fp)) {
        char *p = line, *file, *flag, *arg;
        size_t n = strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0;
        while (*p == ' ' || *p == '\t') p++;
        if (!*p || *p == '#') continue;
        file = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (!*p) continue;
        *p++ = 0;
        while (*p == ' ' || *p == '\t') p++;
        flag = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (*p) {
            *p++ = 0;
            while (*p == ' ' || *p == '\t') p++;
            arg = *p ? p : NULL;
        } else {
            arg = NULL;
        }
        if (strcmp(file, "*") == 0) file = NULL;
        if (strcmp(flag, "--dpp") == 0 && arg) cc_opt_add_dpp(file, arg);
        else if (strcmp(flag, "--icall") == 0 && arg) cc_opt_set_icall(file, (int)strtol(arg, NULL, 0));
        else if (strcmp(flag, "--far-long-helper") == 0 && arg) cc_opt_set_far_long_helper(file, (int)strtol(arg, NULL, 0));
        else if (strcmp(flag, "--no-fark2") == 0) cc_opt_set_no_fark2(file);
        else if (strcmp(flag, "--no-xrnp") == 0) cc_opt_set_no_xrnp(file);
        else if (strcmp(flag, "--no-uclim2") == 0) cc_opt_set_no_uclim2(file);
        else if (strcmp(flag, "--no-bytezext") == 0) cc_opt_set_no_bytezext(file);
        else if (strcmp(flag, "--run") == 0 && arg) cc_opt_add_run(file, arg);
        else if (flags_option_is_known(flag)) {
            if (arg) {
                size_t al = strlen(arg);
                while (al && (arg[al - 1] == ' ' || arg[al - 1] == '\t')) arg[--al] = 0;
            }
            {
                char *av[2];
                int used;
                av[0] = flag; av[1] = arg;
                used = flags_option_record(arg ? 2 : 1, av, 0, file);
                if (used != (arg ? 2 : 1)) cc_raise("invalid flag %s in %s", flag, path);
            }
        }
        else cc_raise("unknown flag %s in %s", flag, path);
    }
    fclose(fp);
}

static void activate_target_opts(const char *path) {
    const char *sl = strrchr(path, '/');
    const char *base = sl ? sl + 1 : path;
    int i;
    g_active_opts = g_cli_opts;
    for (i = 0; i < g_nfile_opts; i++) {
        if (strcmp(g_file_opts[i].file, base) == 0) {
            int k;
            for (k = 0; k < 4; k++) {
                if (g_file_opts[i].dpp_set[k]) {
                    g_active_opts.dpp_set[k] = 1;
                    g_active_opts.dpp_val[k] = g_file_opts[i].dpp_val[k];
                }
            }
            if (g_file_opts[i].has_icall) { g_active_opts.has_icall = 1; g_active_opts.icall = g_file_opts[i].icall; }
            if (g_file_opts[i].has_flh) { g_active_opts.has_flh = 1; g_active_opts.flh = g_file_opts[i].flh; }
            if (g_file_opts[i].has_no_fark2) { g_active_opts.has_no_fark2 = 1; g_active_opts.no_fark2 = g_file_opts[i].no_fark2; }
            if (g_file_opts[i].has_no_xrnp) { g_active_opts.has_no_xrnp = 1; g_active_opts.no_xrnp = g_file_opts[i].no_xrnp; }
            if (g_file_opts[i].has_no_uclim2) { g_active_opts.has_no_uclim2 = 1; g_active_opts.no_uclim2 = g_file_opts[i].no_uclim2; }
            if (g_file_opts[i].has_no_bytezext) { g_active_opts.has_no_bytezext = 1; g_active_opts.no_bytezext = g_file_opts[i].no_bytezext; }
            break;
        }
    }
}

int cc_opt_icall(void) { return g_active_opts.has_icall ? g_active_opts.icall : (F.DEFAULT_INDIRECT_CALL_ADDRESS ? F.DEFAULT_INDIRECT_CALL_ADDRESS : 0x0BFBAE); }
int cc_opt_far_long_helper(void) { return g_active_opts.has_flh ? g_active_opts.flh : 0; }
int cc_opt_no_fark2(void) { return g_active_opts.has_no_fark2 ? g_active_opts.no_fark2 : 0; }
int cc_opt_no_xrnp(void) { return g_active_opts.has_no_xrnp ? g_active_opts.no_xrnp : 0; }
int cc_opt_no_uclim2(void) { return g_active_opts.has_no_uclim2 ? g_active_opts.no_uclim2 : 0; }
int cc_opt_no_bytezext(void) { return g_active_opts.has_no_bytezext ? g_active_opts.no_bytezext : 0; }

FileResult cc_compile_file(const char *path, const char *only) {
    FileResult fr;
    volatile int ok = 0;
    memset(&fr, 0, sizeof fr);
    CC_TRY(jf) {
        char *dir, *inc, *cmd, *cpp, *src;
        char root[1024];
        Node *file, *ext;
        Map typedefs, globals, file_aliased, bit_aliased, isr_calls, cast_aliased;
        typedef struct { Node *fd; } Pend;
        Pend *volatile pend = NULL;
        volatile int np = 0, ncap = 0, i;

        int ver = sw_version();
        cc_arena_reset();
        dir = dirname_of(path);
        flags_load();
        {
            size_t dl = strlen(dir);
            cc_vmap_boot_source(dl >= 4 && strcmp(dir + dl - 4, "boot") == 0 && (dl == 4 || dir[dl - 5] == '/'));
        }
        flags_apply_file(path);
    cc_vmap_load(F.SW_VERSION);
        cc_dpp_reset();
        activate_target_opts(path);
        {
            int dk;
            for (dk = 0; dk < 4; dk++)
                if (g_active_opts.dpp_set[dk]) DPP[dk] = g_active_opts.dpp_val[dk];
        }
        map_init(&g_inlines);
        map_init(&g_fndist);
        map_init(&typedefs);
        map_init(&globals);
        map_init(&file_aliased);
        map_init(&bit_aliased);
        map_init(&isr_calls);
        map_init(&cast_aliased);
        sym_load_dir(dir);
        inc = sym_cpp_include();
        sym_root_of(dir, root, sizeof root);
        cmd = malloc(2 * strlen(dir) + sizeof root + strlen(inc) + strlen(path) + 160);
        if (!cmd) cc_raise("out of memory");
        sprintf(cmd, "cpp -P -undef -nostdinc -DSW_VERSION=%d -I '%s' -I '%s' -include '%s' '%s'",
                ver, dir, root, inc, path);
        cpp = read_pipe(cmd);
        free(cmd);
        src = malloc(strlen(cpp) + 32);
        if (!src) cc_raise("out of memory");
        sprintf(src, "typedef int bit;\n%s", cpp);
        free(cpp);
        file = cc_parse_string(src, path);
        free(src);
        for (ext = file->decls; ext; ext = ext->next) {
            if (nk(ext, NK_Typedef)) {
                if (ext->name && strcmp(ext->name, "bit") == 0) continue;
                map_put(&typedefs, ext->name, cc_type(ext->type, &typedefs));
            } else if (nk(ext, NK_Decl)) {
                add_global(&typedefs, &globals, ext);
                note_fndist(ext);
            } else if (nk(ext, NK_FuncDef) && ext->decl &&
                       has_spec(ext->decl->funcspec, ext->decl->nfuncspec, "inline")) {
                map_put(&g_inlines, ext->decl->name, ext);
            } else if (nk(ext, NK_FuncDef)) {
                note_fndist(ext->decl);
                if (F.BLKEXTERN && ext->body) {
                    /* BLKEXTERN: an `extern` declaration inside a function body names the external object */
                    NVec bd;
                    int bi, bk;
                    nvec_init(&bd);
                    finder_collect(ext->body, NK_Decl, &bd);
                    for (bi = 0; bi < bd.n; bi++)
                        for (bk = 0; bk < bd.p[bi]->nstorage; bk++)
                            if (bd.p[bi]->name && strcmp(bd.p[bi]->storage[bk], "extern") == 0) {
                                add_global(&typedefs, &globals, bd.p[bi]);
                                break;
                            }
                }
                if (np == ncap) {
                    ncap = ncap ? ncap * 2 : 8;
                    pend = realloc(pend, (size_t)ncap * sizeof *pend);
                    if (!pend) cc_raise("out of memory");
                }
                pend[np].fd = ext;
                np++;
            }
        }
        {
            NVec u;
            int k;
            nvec_init(&u);
            finder_collect(file, NK_UnaryOp, &u);
            for (k = 0; k < u.n; k++) {
                Node *n = u.p[k];
                if (is_unop(n, "&") && nk(n->expr, NK_ID) && map_has(&globals, n->expr->name))
                    set_add(&file_aliased, n->expr->name);
            }
            nvec_init(&u);
            finder_collect(file, NK_Cast, &u);
            for (k = 0; k < u.n; k++) {
                Node *n = u.p[k];
                if (n->expr && is_unop(n->expr, "&") && nk(n->expr->expr, NK_ID))
                    set_add(&cast_aliased, n->expr->expr->name);
            }
            for (k = 0; k < globals.n; k++) {
                Var *v = globals.vals[k];
                int m;
                if (!v || v->has_bit || v->has_page || !v->has_addr) continue;
                for (m = 0; m < globals.n; m++) {
                    Var *bv = globals.vals[m];
                    if (bv && bv->has_bit && bv->has_addr && bv->addr == v->addr) {
                        set_add(&file_aliased, v->name);
                        set_add(&bit_aliased, v->name);
                        break;
                    }
                }
            }
        }
        {
            /* RUNADDR / RUNDATA: RAM-image groups passed via --run / --file-flags */
            const char *sl = strrchr(path, '/');
            const char *base = sl ? sl + 1 : path;
            volatile int gi, ng = g_ncli_runs;
            cc_run_reset();
            for (gi = 0; gi < ng; gi++) {
                int base_run = g_cli_runs[gi].run_addr, nsyms = g_cli_runs[gi].nsyms;
                int base_load = 0, sg = 0, o16 = 0;
                const char *const *syms = (const char *const *)g_cli_runs[gi].syms;
                const char *gfile = g_cli_runs[gi].file;
                const char *volatile first;
                volatile int bad = 0, j;
                if ((gfile && strcmp(gfile, base) != 0) || nsyms < 1) continue;
                first = sym_lookup(syms[0]);
                if (!first) continue;
                CC_TRY(jr) {
                    cc_func_load(first, &base_load, &sg, &o16);
                } CC_CATCH(jr) {
                    bad = 1;
                } CC_END;
                if (bad) continue;
                for (j = 0; j < nsyms; j++) {
                    const char *volatile asym = sym_lookup(syms[j]);
                    if (!asym) continue;
                    if ((asym[0] == 'n' || asym[0] == 'f') &&
                        (asym[1] == '_' || strncmp(asym + 1, "37_", 3) == 0 || strncmp(asym + 1, "55_", 3) == 0 || strncmp(asym + 1, "56_", 3) == 0 || strncmp(asym + 1, "64_", 3) == 0 || strncmp(asym + 1, "66_", 3) == 0 || strncmp(asym + 1, "70_", 3) == 0)) {
                        int off = 0;
                        volatile int fbad = 0;
                        CC_TRY(jr2) {
                            cc_func_load(asym, &off, &sg, &o16);
                        } CC_CATCH(jr2) {
                            fbad = 1;
                        } CC_END;
                        if (!fbad) cc_run_set(asym, base_run + off - base_load);
                    } else {
                        Var *dv = map_get(&globals, asym);
                        int p = 0, b = 0, hb = 0;
                        if (!dv) continue;
                        cc_phys_of_name(asym, &p, &b, &hb);
                        if (p < base_load) continue;
                        dv->addr = base_run + p - base_load;
                        dv->has_page = 0;
                        dv->page = 0;
                    }
                }
            }
        }
        for (i = 0; i < np; i++) {
            Node *d = pend[i].fd->decl;
            if (d && d->name && has_spec(d->funcspec, d->nfuncspec, "_interrupt"))
                set_add(&isr_calls, d->name);
        }
        fr.fn = calloc((size_t)(np ? np : 1), sizeof(FnResult));
        if (!fr.fn) cc_raise("out of memory");
        for (i = 0; i < np; i++) {
            Node *fd = pend[i].fd;
            const char *volatile name = fd->decl && fd->decl->name ? fd->decl->name : "";
            Gen *volatile g = NULL;
            volatile int raised = 0;
            char **volatile lines = NULL;
            int nlines = 0;
            Map lbr_hit = {0};
            volatile int pass;
            if (only && strcmp(name, only) != 0) continue;
            for (pass = 0; pass < 2; pass++) {
                g = g_new(&typedefs, &globals);
                copy_set(&g->file_aliased, &file_aliased);
                copy_set(&g->isr_calls, &isr_calls);
                {
                    int k;
                    for (k = 0; k < file_aliased.n; k++) {
                        const char *nm = file_aliased.keys[k];
                        if (!set_has(&bit_aliased, nm) && !set_has(&cast_aliased, nm))
                            set_add(&g->plain_aliased, nm);
                    }
                }
                if (pass) copy_set(&g->lbr_labs, &lbr_hit);
                CC_TRY(jf2) {
                    lines = g_function(g, fd, &nlines);
                } CC_CATCH(jf2) {
                    raised = 1;
                } CC_END;
                if (raised || pass || !F.LBRCLR || g->if_bit_labs.n == 0) break;
                {
                    Map lbr = {0};
                    int k, org = 0, seg = 0, off16 = 0;
                    if (name[0]) { cc_func_target(name, &org, &seg, &off16); if (org < 0) org = 0; }
                    cc_long_bit_labs(lines, nlines, org, &lbr);
                    for (k = 0; k < lbr.n; k++)
                        if (set_has(&g->if_bit_labs, lbr.keys[k]))
                            set_add(&lbr_hit, lbr.keys[k]);
                    if (lbr_hit.n == 0) break;
                }
            }
            fr.fn[fr.n].name = cc_strdup(name);
            fr.fn[fr.n].run = -1;
            {
                /* RUNADDR: a function compiled for a run address other than its load address */
                int ro = 0;
                if (cc_run_get(name, &ro)) fr.fn[fr.n].run = ro;
            }
            if (raised) {
                fr.fn[fr.n].err = 1;
                fr.fn[fr.n].errmsg = cc_strf("CCError: %s", cc_errmsg);
            } else {
                fr.fn[fr.n].lines = lines;
                fr.fn[fr.n].nlines = nlines;
                fr.fn[fr.n].addr_imm = g->addr_imm;
                fr.fn[fr.n].naddr_imm = g->naddr_imm;
            }
            fr.n++;
        }
        free(pend);
        cc_dpp_reset();
        ok = 1;
    } CC_CATCH(jf) {
        ok = 0;
    } CC_END;
    if (!ok) {
        fr.err = cc_strdup(cc_errmsg);
        cc_dpp_reset();
    }
    return fr;
}

/* ---------- initialised data (CDATA) ----------
 * A file-scope definition with an initialiser and an address comment is a data object.  `c166cc --cdata DIR`
 * writes the objects of DIR's C files in the linker's object language (tools/ms43_ds.py): integers as
 * .db/.dw/.dd, addresses as symbol references (@n_XXXXX, @fl_XXXXX + k) the linker relocates, far pointers
 * (4-byte pointers, function pointers) as .far. */

typedef struct CdVal {
    int is_addr;           /* symbol + offset, else an integer */
    int is_fixed;          /* CDFIXSC: the integer is the address of a fixed (RAM, SFR) object */
    long long v;           /* integer, or offset */
    const char *sym;
} CdVal;

/* 1: *sym names the object the linker places, 2: *fixed is a fixed (RAM, SFR) address, 0: neither */
static int cd_addr_of_name(Map *globals, const char *name, const char **sym, long long *fixed) {
    (void)globals;
    if (!name) return 0;
    if (F.CDDP && name[0] == '_' && name[1] == '_' && name[2]) {
        /* CDDP: a layout symbol of the link script (`symbol __mon0_start start d_50000`) */
        *sym = name;
        return 1;
    }
    if ((name[0] == 'n' || name[0] == 'f') && name[1] == '_') {
        /* a function: the linker symbol is named by its 430069 address in every SW_VERSION */
        int off = (int)strtol(name + 2, NULL, 16);
        *sym = cc_strf("%s_%05X", off < 0x10000 ? "n" : "f", off);
        return 1;
    }
    if (strncmp(name, "f37_", 4) == 0 || strncmp(name, "f55_", 4) == 0 || strncmp(name, "f56_", 4) == 0 || strncmp(name, "f64_", 4) == 0 || strncmp(name, "f66_", 4) == 0 || strncmp(name, "f70_", 4) == 0) {
        int off = (int)strtol(name + 4, NULL, 16);
        *sym = cc_strf("%.4s%05X", name, off);
        return 1;
    }
    {
        int ph = 0, bit = 0, hb = 0;
        cc_phys_of_name(name, &ph, &bit, &hb);
        if (hb < 0) return 0;
        if (strncmp(name, "fl_", 3) != 0) {     /* RAM and SFRs: a fixed address */
            *fixed = ph;
            return 2;
        }
        if (ph >= 0x80000) ph -= 0x80000;
        *sym = cc_strf("fl_%05X", ph);          /* flash: the object the linker places there */
        return 1;
    }
}

/* the size of the object an address expression (array name, &object) points at: pointer arithmetic scales by it */
static int cd_scale(Map *globals, Node *e) {
    Var *v;
    Type *t;
    if (nk(e, NK_ID) && (v = map_get(globals, e->name)) && v->ty && strcmp(v->ty->kind, "array") == 0 && v->ty->base)
        return v->ty->base->size;
    if (is_unop(e, "&") && nk(e->expr, NK_ID) && (v = map_get(globals, e->expr->name)) && (t = v->ty)) {
        if (strcmp(t->kind, "array") == 0) return t->nbytes;
        if (t->size) return t->size;
    }
    cc_raise("CDATA: pointer arithmetic on an address of unknown size");
    return 1;
}

static CdVal cd_eval(Map *globals, Map *typedefs, Node *e) {
    CdVal r;
    memset(&r, 0, sizeof r);
    if (!e) cc_raise("CDATA: missing value");
    if (nk(e, NK_Constant)) {
        int v = 0;
        if (e->const_type && strcmp(e->const_type, "char") == 0) {
            if (!cval(e, &v)) cc_raise("CDATA: bad constant");
            r.v = v;
        } else {
            r.v = strtoll(e->value, NULL, 0);
        }
        return r;
    }
    if (nk(e, NK_Cast)) return cd_eval(globals, typedefs, e->expr);
    if (F.CDSIZE && nk(e, NK_FuncCall) && nk(e->name_n, NK_ID) && e->name_n->name &&
        (!strcmp(e->name_n->name, "_size") || !strcmp(e->name_n->name, "_xsum"))) {
        /* CDSIZE: _size(f) / _xsum(f): the length in bytes / XOR of the words of the object or RAM image at f,
         * filled in by the linker */
        Node *a = e->args;
        if (a && nk(a, NK_ExprList)) a = a->exprs;
        if (!a || a->next) cc_raise("CDATA: %s takes one object", e->name_n->name);
        r = cd_eval(globals, typedefs, a);
        if (!r.is_addr || r.v) cc_raise("CDATA: %s of something that is not a placed object", e->name_n->name);
        r.sym = cc_strf("%s:%s", e->name_n->name + 1, r.sym);
        return r;
    }
    if (nk(e, NK_ID)) {
        int k = cd_addr_of_name(globals, e->name, &r.sym, &r.v);
        if (!k) cc_raise("CDATA: %s is not an address or constant", e->name);
        r.is_addr = k == 1;
        r.is_fixed = k == 2;
        return r;
    }
    if (nk(e, NK_UnaryOp) && e->op && !strcmp(e->op, "&")) {
        Node *x = e->expr;
        if (nk(x, NK_ArrayRef)) {
            CdVal b = cd_eval(globals, typedefs, x->name_n);
            CdVal k = cd_eval(globals, typedefs, x->subscript);
            Var *gv = nk(x->name_n, NK_ID) ? map_get(globals, x->name_n->name) : NULL;
            int esz = gv && gv->ty && gv->ty->base && gv->ty->base->size ? gv->ty->base->size : 1;
            if (!b.is_addr || k.is_addr) cc_raise("CDATA: bad &array[index]");
            b.v += k.v * esz;
            return b;
        }
        return cd_eval(globals, typedefs, x);
    }
    if (nk(e, NK_UnaryOp) && e->op && (!strcmp(e->op, "-") || !strcmp(e->op, "~"))) {
        CdVal a = cd_eval(globals, typedefs, e->expr);
        if (a.is_addr) cc_raise("CDATA: bad address expression");
        a.v = e->op[0] == '-' ? -a.v : ~a.v;
        return a;
    }
    if (nk(e, NK_BinaryOp) && e->op) {
        CdVal a = cd_eval(globals, typedefs, e->left), b = cd_eval(globals, typedefs, e->right);
        const char *op = e->op;
        /* CDFIXSC: `&x + c` / `&x - c` with x at a fixed address scales c by the size of x, as for a placed object */
        if (F.CDFIXSC && (!strcmp(op, "+") || !strcmp(op, "-")) && a.is_fixed && !b.is_fixed && !b.is_addr &&
            is_unop(e->left, "&") && nk(e->left->expr, NK_ID)) {
            int sc = cd_scale(globals, e->left);
            a.v = !strcmp(op, "+") ? a.v + b.v * sc : a.v - b.v * sc;
            return a;
        }
        if (a.is_addr || b.is_addr) {
            if (!strcmp(op, "+") && a.is_addr && !b.is_addr) { a.v += b.v * cd_scale(globals, e->left); return a; }
            if (!strcmp(op, "+") && b.is_addr && !a.is_addr) { b.v += a.v * cd_scale(globals, e->right); return b; }
            if (!strcmp(op, "-") && a.is_addr && !b.is_addr) { a.v -= b.v * cd_scale(globals, e->left); return a; }
            cc_raise("CDATA: bad address expression");
        }
        if (!strcmp(op, "+")) a.v += b.v;
        else if (!strcmp(op, "-")) a.v -= b.v;
        else if (!strcmp(op, "*")) a.v *= b.v;
        else if (!strcmp(op, "/")) { if (!b.v) cc_raise("CDATA: division by 0"); a.v /= b.v; }
        else if (!strcmp(op, "%")) { if (!b.v) cc_raise("CDATA: division by 0"); a.v %= b.v; }
        else if (!strcmp(op, "<<")) a.v <<= b.v;
        else if (!strcmp(op, ">>")) a.v >>= b.v;
        else if (!strcmp(op, "&")) a.v &= b.v;
        else if (!strcmp(op, "|")) a.v |= b.v;
        else if (!strcmp(op, "^")) a.v ^= b.v;
        else cc_raise("CDATA: operator %s", op);
        return a;
    }
    cc_raise("CDATA: %s is not a constant initialiser", nk_name(e->kind));
    return r;
}

static void cd_out(FILE *out, const char *dir, const char *txt) {
    fprintf(out, "    %s %s\n", dir, txt);
}

static void cd_scalar(FILE *out, Map *globals, Map *typedefs, Type *t, Node *init) {
    CdVal v;
    int sz = t->size;
    if (init && nk(init, NK_InitList)) init = init->exprs;
    if (!init) {
        v.is_addr = 0;
        v.v = 0;
    } else {
        v = cd_eval(globals, typedefs, init);
    }
    if (v.is_addr) {
        char *ref = v.v ? cc_strf("@%s%+lld", v.sym, v.v) : cc_strf("@%s", v.sym);
        if (sz == 4 && F.CDDP && !ty_is_ptr(t)) cd_out(out, ".dp", ref);   /* CDDP: the address as a 32-bit integer */
        else if (sz == 4) cd_out(out, ".far", ref);
        else if (sz == 2) cd_out(out, ".dw", ref);
        else cc_raise("CDATA: an address in a %d-byte object", sz);
        return;
    }
    if (sz == 1) cd_out(out, ".db", cc_strf("0x%02llX", v.v & 0xFF));
    else if (sz == 2) cd_out(out, ".dw", cc_strf("0x%04llX", v.v & 0xFFFF));
    else if (sz == 4) cd_out(out, ".dd", cc_strf("0x%08llX", v.v & 0xFFFFFFFFLL));
    else cc_raise("CDATA: %d-byte value", sz);
}

/* the bytes of a string literal (adjacent literals joined), escapes decoded; returns the count */
static int cd_string(const char *s, unsigned char *buf, int cap) {
    int n = 0, in = 0;
    for (; *s; s++) {
        int c;
        if (*s == '"') { in = !in; continue; }
        if (!in) continue;
        c = (unsigned char)*s;
        if (c == '\\') {
            s++;
            switch (*s) {
            case 'n': c = 10; break;
            case 't': c = 9; break;
            case 'r': c = 13; break;
            case 'x': {
                c = 0;
                while (isxdigit((unsigned char)s[1])) { s++; c = c * 16 + (isdigit((unsigned char)*s) ? *s - '0' : (tolower((unsigned char)*s) - 'a' + 10)); }
                break;
            }
            default:
                if (*s >= '0' && *s <= '7') {
                    int k = 0;
                    c = 0;
                    while (k < 3 && *s >= '0' && *s <= '7') { c = c * 8 + (*s - '0'); s++; k++; }
                    s--;
                } else c = (unsigned char)*s;
            }
        }
        if (n >= cap) cc_raise("CDATA: string too long");
        buf[n++] = (unsigned char)c;
    }
    return n;
}

static void cd_object(FILE *out, Map *globals, Map *typedefs, Type *t, Node *init) {
    if (strcmp(t->kind, "array") == 0 && t->base && t->base->size == 1 && init && nk(init, NK_Constant) &&
        init->const_type && !strcmp(init->const_type, "string")) {
        /* a byte array from a string literal: its characters, then zeros to the array length (the NUL included) */
        unsigned char buf[1024];
        int len = cd_string(init->value, buf, (int)sizeof buf), n = t->nbytes ? t->nbytes : len + 1, i;
        if (len > n) cc_raise("CDATA: string longer than its array (%d > %d: %s)", len, n, init->value);
        for (i = 0; i < n; i++) cd_out(out, ".db", cc_strf("0x%02X", i < len ? buf[i] : 0));
        return;
    }
    if (strcmp(t->kind, "array") == 0) {
        Type *el = t->base;
        int n = el && el->size ? t->nbytes / el->size : 0, i;
        Node *it = init && nk(init, NK_InitList) ? init->exprs : NULL;
        if (!el) cc_raise("CDATA: array of unknown type");
        if (!n) for (Node *x = it; x; x = x->next) n++;
        for (i = 0; i < n; i++) {
            cd_object(out, globals, typedefs, el, it);
            if (it) it = it->next;
        }
        return;
    }
    if (strcmp(t->kind, "struct") == 0 && t->nfields > 1 && t->fields[1].off == 0 && !t->fields[0].is_bit) {
        /* a union: the initialiser is its first member's, zeros fill the rest */
        Node *it = init && nk(init, NK_InitList) ? init->exprs : NULL;
        Field *f = &t->fields[0];
        int n = strcmp(f->ty->kind, "array") == 0 ? f->ty->nbytes : f->ty->size;
        cd_object(out, globals, typedefs, f->ty, it);
        for (; n < t->size; n++) cd_out(out, ".db", "0x00");
        return;
    }
    if (strcmp(t->kind, "struct") == 0) {
        Node *it = init && nk(init, NK_InitList) ? init->exprs : NULL;
        int i, at = 0;
        for (i = 0; i < t->nfields; i++) {
            Field *f = &t->fields[i];
            if (f->is_bit) cc_raise("CDATA: bit-field in an initialised structure");
            if (f->off != at) cc_raise("CDATA: padding in an initialised structure (%s at %d, not %d)", f->name, f->off, at);
            cd_object(out, globals, typedefs, f->ty, it);
            at += strcmp(f->ty->kind, "array") == 0 ? f->ty->nbytes : f->ty->size;
            if (it) it = it->next;
        }
        if (at != t->size) cc_raise("CDATA: padding in an initialised structure");
        return;
    }
    cd_scalar(out, globals, typedefs, t, init);
}

int cc_data_file(const char *path, FILE *out) {
    volatile int ok = 0;
    CC_TRY(jf) {
        char *dir, *inc, *cmd, *cpp, *src;
        char root[1024];
        Node *file, *ext;
        Map typedefs, globals;
        int ver = sw_version();
        const char *base = strrchr(path, '/');
        base = base ? base + 1 : path;
        cc_arena_reset();
        dir = dirname_of(path);
        flags_load();
        {
            size_t dl = strlen(dir);
            cc_vmap_boot_source(dl >= 4 && strcmp(dir + dl - 4, "boot") == 0 && (dl == 4 || dir[dl - 5] == '/'));
        }
        cc_vmap_load(F.SW_VERSION);
        cc_dpp_reset();
        map_init(&g_inlines);
        map_init(&g_fndist);
        map_init(&typedefs);
        map_init(&globals);
        sym_load_dir(dir);
        inc = sym_cpp_include();
        sym_root_of(dir, root, sizeof root);
        cmd = malloc(2 * strlen(dir) + sizeof root + strlen(inc) + strlen(path) + 160);
        if (!cmd) cc_raise("out of memory");
        sprintf(cmd, "cpp -P -undef -nostdinc -DSW_VERSION=%d -I '%s' -I '%s' -include '%s' '%s'",
                ver, dir, root, inc, path);
        cpp = read_pipe(cmd);
        free(cmd);
        src = malloc(strlen(cpp) + 32);
        if (!src) cc_raise("out of memory");
        sprintf(src, "typedef int bit;\n%s", cpp);
        free(cpp);
        file = cc_parse_string(src, path);
        free(src);
        fprintf(out, "; FILE %s\n", base);
        for (ext = file->decls; ext; ext = ext->next) {
            Type *t;
            int ph = 0, bit = 0, hb = 0;
            if (nk(ext, NK_Typedef)) {
                if (ext->name && strcmp(ext->name, "bit") == 0) continue;
                map_put(&typedefs, ext->name, cc_type(ext->type, &typedefs));
                continue;
            }
            if (!nk(ext, NK_Decl)) continue;
            add_global(&typedefs, &globals, ext);
            if (!ext->init || !ext->name) continue;
            cc_phys_of_name(ext->name, &ph, &bit, &hb);
            if (hb < 0) cc_raise("CDATA: initialised %s has no address comment", ext->name);
            if (ph >= 0x80000) ph -= 0x80000;
            t = cc_type(ext->type, &typedefs);
            {
                /* a C166 word object is word-aligned */
                const char *al = ty_align(t) > 1 ? " align=2" : "";
                if (ver == 430069) fprintf(out, ".obj %s data table%s    ; 430069: 0x%05X\n", ext->name, al, ph);
                else fprintf(out, ".obj %s data table%s\n", ext->name, al);
            }
            cd_object(out, &globals, &typedefs, t, ext->init);
        }
        ok = 1;
    } CC_CATCH(jf) {
        fprintf(stderr, "ERROR %s: %s\n", path, cc_errmsg);
        ok = 0;
    } CC_END;
    return ok ? 0 : 1;
}
