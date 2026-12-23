#define _POSIX_C_SOURCE 200809L
/* C166/C167 encoder.
   One table of forms, shortest first, in the order the forms are defined.
   Immediate spelling picks the form: #5 is a 3- or 4-bit decimal field,
   #0x05 is 8-bit, #0x0005 is 16-bit. Relative targets wrap in the segment. */
#include "asm.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

void c166_free(void *p) { free(p); }

typedef struct { const char *name; int addr; } Sfr;
#include "sfr.inc"

typedef struct { char *name; int addr; } Sym;

static int sfr_cmp(const void *a, const void *b) {
    return strcmp(((const Sfr *)a)->name, ((const Sfr *)b)->name);
}

int c166_sfr_addr(const char *name, long *addr) {
    char u[64];
    size_t i;
    for (i = 0; name[i] && i + 1 < sizeof u; i++)
        u[i] = (char)toupper((unsigned char)name[i]);
    if (name[i]) return 0;
    u[i] = 0;
    Sfr key = {u, 0};
    const Sfr *f = bsearch(&key, SFRS, (size_t)NSFR, sizeof(Sfr), sfr_cmp);
    if (!f) return 0;
    *addr = f->addr;
    return 1;
}

static int issp(int c) {
    return c == ' ' || c == '\t' || c == '\f' || c == '\v' || c == '\r';
}

static int num(const char *s, long *out) {
    while (issp(*s)) s++;
    if (!*s) return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        if (!isxdigit((unsigned char)s[2])) return 0;
        char *end = NULL;
        unsigned long v = strtoul(s, &end, 16);
        if (!end || *end || v > 0xFFFFFFFFul) return 0;
        *out = (long)v;
        return 1;
    }
    size_t n = strlen(s);
    if (n >= 2 && (s[n - 1] == 'h' || s[n - 1] == 'H') && isdigit((unsigned char)s[0])) {
        int hex = 1;
        for (size_t i = 0; i + 1 < n; i++)
            if (!isxdigit((unsigned char)s[i])) hex = 0;
        if (hex) {
            if (n >= 80) return 0;
            char buf[80];
            memcpy(buf, s, n - 1);
            buf[n - 1] = 0;
            char *end = NULL;
            unsigned long v = strtoul(buf, &end, 16);
            if (!end || *end) return 0;
            *out = (long)v;
            return 1;
        }
    }
    for (const char *p = s; *p; p++)
        if (!isdigit((unsigned char)*p)) return 0;
    unsigned long v = strtoul(s, NULL, 10);
    *out = (long)v;
    return 1;
}

static int gpr(const char *l) {
    if (l[0] != 'r' || !isdigit((unsigned char)l[1])) return -1;
    char *end = NULL;
    long n = strtol(l + 1, &end, 10);
    if (!end || *end || n < 0 || n > 15) return -1;
    return (int)n;
}

/* rl0, rh0, rl1, rh1, ... rl7, rh7 -> 0..15 */
static int gprb(const char *l) {
    if (l[0] != 'r' || (l[1] != 'l' && l[1] != 'h') || !isdigit((unsigned char)l[2]))
        return -1;
    char *end = NULL;
    long n = strtol(l + 2, &end, 10);
    if (!end || *end || n < 0 || n > 7) return -1;
    return (int)(n * 2 + (l[1] == 'h'));
}

typedef struct {
    char s[160];
    char l[160];
} Tok;

static void tok_set(Tok *t, const char *raw) {
    while (issp(*raw)) raw++;
    size_t n = strlen(raw);
    while (n && issp(raw[n - 1])) n--;
    if (n >= sizeof t->s) n = sizeof t->s - 1;
    memcpy(t->s, raw, n);
    t->s[n] = 0;
    for (size_t i = 0; i <= n; i++)
        t->l[i] = (char)tolower((unsigned char)t->s[i]);
}

static int tok_reg(const Tok *t, int byte, int extr) {
    int i = byte ? gprb(t->l) : gpr(t->l);
    if (i >= 0) return 0xF0 | i;
    long a;
    if (!c166_sfr_addr(t->s, &a) && !num(t->s, &a)) return -1;
    long base = extr ? 0xF000 : 0xFE00;
    if ((a & 1) == 0 && a >= base && a <= base + 0x1DE)
        return (int)((a - base) >> 1);
    return -1;
}

static const char *skipsp(const char *s) {
    while (issp(*s)) s++;
    return s;
}

static int parse_brackets(const char *l, const char **inner) {
    if (*l != '[') return 0;
    const char *end = l + strlen(l);
    if (end == l || end[-1] != ']') return 0;
    *inner = l + 1;
    return 1;
}

static int tok_ind_n(const char *l, int *n) {
    const char *s;
    if (!parse_brackets(l, &s)) return 0;
    s = skipsp(s);
    if (*s != 'r') return 0;
    char *end = NULL;
    long v = strtol(s + 1, &end, 10);
    if (end == s + 1 || v < 0 || v > 15) return 0;
    end = (char *)skipsp(end);
    if (*end != ']' || end[1] != 0) return 0;
    *n = (int)v;
    return 1;
}

static int tok_inc_n(const char *l, int *n) {
    const char *s;
    if (!parse_brackets(l, &s)) return 0;
    s = skipsp(s);
    if (*s != 'r') return 0;
    char *end = NULL;
    long v = strtol(s + 1, &end, 10);
    if (end == s + 1 || v < 0 || v > 15) return 0;
    end = (char *)skipsp(end);
    if (*end != '+') return 0;
    end = (char *)skipsp(end + 1);
    if (*end != ']' || end[1] != 0) return 0;
    *n = (int)v;
    return 1;
}

static int tok_dec_n(const char *l, int *n) {
    const char *s;
    if (!parse_brackets(l, &s)) return 0;
    s = skipsp(s);
    if (*s != '-') return 0;
    s = skipsp(s + 1);
    if (*s != 'r') return 0;
    char *end = NULL;
    long v = strtol(s + 1, &end, 10);
    if (end == s + 1 || v < 0 || v > 15) return 0;
    end = (char *)skipsp(end);
    if (*end != ']' || end[1] != 0) return 0;
    *n = (int)v;
    return 1;
}

static int tok_idx_n(const char *l, int *rn, long *disp) {
    const char *s;
    if (!parse_brackets(l, &s)) return 0;
    s = skipsp(s);
    if (*s != 'r') return 0;
    char *end = NULL;
    long v = strtol(s + 1, &end, 10);
    if (end == s + 1 || v < 0 || v > 15) return 0;
    end = (char *)skipsp(end);
    if (*end != '+') return 0;
    end = (char *)skipsp(end + 1);
    if (*end != '#') return 0;
    end = (char *)skipsp(end + 1);
    const char *numbeg = end;
    /* interior runs to the closing bracket; trailing space is allowed */
    const char *rb = strrchr(end, ']');
    if (!rb || rb[1] != 0) return 0;
    char buf[80];
    size_t n = (size_t)(rb - numbeg);
    while (n && issp(numbeg[n - 1])) n--;
    if (!n || n >= sizeof buf) return 0;
    memcpy(buf, numbeg, n);
    buf[n] = 0;
    long d;
    if (!num(buf, &d) || d < 0 || d > 0xFFFF) return 0;
    *rn = (int)v;
    *disp = d;
    return 1;
}

static int tok_mem_n(const char *raw, const char *low, long *a) {
    (void)low;
    const char *s = raw;
    if (*s != '[') return 0;
    s++;
    while (issp(*s)) s++;
    if (*s == 0 || *s == ']' || *s == '-' || *s == 'r' || *s == 'R') return 0;
    const char *rb = strrchr(s, ']');
    if (!rb || rb[1] != 0) return 0;
    char buf[80];
    size_t n = (size_t)(rb - s);
    while (n && issp(s[n - 1])) n--;
    if (!n || n >= sizeof buf) return 0;
    memcpy(buf, s, n);
    buf[n] = 0;
    long v;
    if (!num(buf, &v) || v < 0 || v > 0xFFFF) return 0;
    *a = v;
    return 1;
}

static int tok_imm(const Tok *t, long *v, int *dec, int *digits) {
    const char *s = t->s;
    if (*s != '#') return 0;
    s = skipsp(s + 1);
    if (!num(s, v)) return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        *dec = 0;
        *digits = (int)strlen(s) - 2;
        return 1;
    }
    *dec = 1;
    *digits = 0;
    return 1;
}

static int imm_ok(const Tok *t, int width, long *v) {
    int dec, dig;
    if (!tok_imm(t, v, &dec, &dig)) return 0;
    if (width == 3 || width == 4)
        return dec && *v >= 0 && *v < (1L << width);
    if (width == 8)
        return *v >= 0 && (*v <= 0xFF || (dig == 4 && *v <= 0xFFFF));
    return *v >= 0 && *v <= 0xFFFF;
}

static const char *const CCN[16] = {
    "cc_uc", "cc_net", "cc_eq", "cc_ne", "cc_v", "cc_nv", "cc_n", "cc_nn",
    "cc_ult", "cc_uge", "cc_sgt", "cc_sle", "cc_slt", "cc_sge", "cc_ugt", "cc_ule"
};

static int tok_cc(const Tok *t) {
    for (int i = 0; i < 16; i++)
        if (strcmp(t->l, CCN[i]) == 0) return i;
    if (strcmp(t->l, "cc_z") == 0) return 2;
    if (strcmp(t->l, "cc_nz") == 0) return 3;
    if (strcmp(t->l, "cc_c") == 0) return 8;
    if (strcmp(t->l, "cc_nc") == 0) return 9;
    return -1;
}

static int word_of(const char *s, int extr, int *q) {
    char buf[128], low[128];
    while (issp(*s)) s++;
    size_t n = strlen(s);
    while (n && issp(s[n - 1])) n--;
    if (!n || n >= sizeof buf) return 0;
    memcpy(buf, s, n);
    buf[n] = 0;
    for (size_t i = 0; i <= n; i++)
        low[i] = (char)tolower((unsigned char)buf[i]);
    int g = gpr(low);
    if (g >= 0) { *q = 0xF0 | g; return 1; }
    long a;
    if (!c166_sfr_addr(buf, &a) && !num(buf, &a)) return 0;
    if (a & 1) return 0;
    if (a >= 0xFD00 && a <= 0xFDFE) { *q = (int)((a - 0xFD00) >> 1); return 1; }
    long base = extr ? 0xF100 : 0xFF00;
    if (a >= base && a <= base + 0xDE) {
        *q = (int)(0x80 + ((a - base) >> 1));
        return 1;
    }
    return 0;
}

static int tok_bit(const Tok *t, int extr, int *q, int *b) {
    const char *dot = strrchr(t->s, '.');
    if (!dot || dot == t->s) return 0;
    char w[128];
    size_t n = (size_t)(dot - t->s);
    if (n >= sizeof w) return 0;
    memcpy(w, t->s, n);
    w[n] = 0;
    long bv;
    if (!num(dot + 1, &bv) || bv < 0 || bv >= 16) return 0;
    if (!word_of(w, extr, q)) return 0;
    *b = (int)bv;
    return 1;
}

static int tok_boff(const Tok *t, int extr, int *q) {
    return word_of(t->s, extr, q);
}

static int sym_find(const Sym *a, int na, const Sym *b, int nb, const char *name, int *addr) {
    for (int i = 0; i < na; i++)
        if (strcmp(a[i].name, name) == 0) { *addr = a[i].addr; return 1; }
    for (int i = 0; i < nb; i++)
        if (strcmp(b[i].name, name) == 0) { *addr = b[i].addr; return 1; }
    return 0;
}

static int tok_code(const Tok *t, const Sym *a, int na, const Sym *b, int nb, int *addr) {
    if (sym_find(a, na, b, nb, t->s, addr)) return 1;
    long v;
    if (!num(t->s, &v) || v < 0 || v > 0x7FFFFFFF) return 0;
    *addr = (int)v;
    return 1;
}

static int tok_far(const Tok *t, int *seg, int *off) {
    const char *c = strrchr(t->s, ':');
    if (!c || c == t->s) return 0;
    char left[128];
    size_t n = (size_t)(c - t->s);
    if (n >= sizeof left) return 0;
    memcpy(left, t->s, n);
    left[n] = 0;
    char *ls = left;
    while (issp(*ls)) ls++;
    char *e = ls + strlen(ls);
    while (e > ls && issp(e[-1])) *--e = 0;
    const char *rs = skipsp(c + 1);
    long s, o;
    if (!num(ls, &s) || !num(rs, &o)) return 0;
    if (s < 0 || s > 0xFF || o < 0 || o > 0xFFFF) return 0;
    *seg = (int)s;
    *off = (int)o;
    return 1;
}

static int rel_of(int off, int size, int target) {
    if ((target >> 16) != (off >> 16)) return -1;
    int d = ((target & 0xFFFF) - ((off + size) & 0xFFFF)) & 0xFFFF;
    if (d >= 0x8000) d -= 0x10000;
    if ((d & 1) || d < -256 || d > 254) return -1;
    int half = d >= 0 ? (d >> 1) : -((-d) >> 1);
    return half & 0xFF;
}

static int caddr_of(int off, int target, int *a) {
    if ((target >> 16) != (off >> 16)) return 0;
    *a = target & 0xFFFF;
    return 1;
}

static void put16(unsigned char *o, long v) {
    o[0] = (unsigned char)(v & 0xFF);
    o[1] = (unsigned char)((v >> 8) & 0xFF);
}

enum {
    K_RR = 1, K_RM, K_MR, K_RI8, K_RI16, K_X8,
    K_BFLD, K_B2, K_M2, K_SH, K_DIV,
    K_JMPR, K_BBIT, K_D4, K_BZ, K_MV, K_NG,
    K_D1, K_CM, K_LM, K_PCALL, K_IM, K_IX, K_SM, K_CI, K_SI, K_SC, K_MB,
    K_FIX, K_EXTI, K_EXTRG, K_IV, K_JB, K_JA, K_JS, K_TRAP, K_JI, K_CALLR, K_RG
};

enum { RK_R = 0, RK_IND = 1, RK_INC = 2, RK_DEC = 3 };

typedef struct {
    const char *mn;
    unsigned char size, kind, op, a, b, c;
    unsigned char raw[4];
    unsigned char nraw;
    unsigned char rk[2];
    unsigned char role[2]; /* 1 = low nibble (p/l), 0 = high (d/h) */
    int ord;
} Spec;

static Spec SPECS[400];
static int NSPEC;
static char ARENA[8192];
static int AOFF;
static int BUILT;

static char *astr(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(ARENA + AOFF, sizeof ARENA - (size_t)AOFF, fmt, ap);
    va_end(ap);
    char *s = ARENA + AOFF;
    AOFF += n + 1;
    return s;
}

static Spec *addsp(const char *mn, int size, int kind, int op, int a, int b, int c) {
    if (NSPEC >= (int)(sizeof SPECS / sizeof SPECS[0])) {
        fprintf(stderr, "c166cc: instruction table overflow\n");
        abort();
    }
    Spec *s = &SPECS[NSPEC];
    memset(s, 0, sizeof *s);
    s->mn = mn;
    s->size = (unsigned char)size;
    s->kind = (unsigned char)kind;
    s->op = (unsigned char)op;
    s->a = (unsigned char)a;
    s->b = (unsigned char)b;
    s->c = (unsigned char)c;
    s->ord = NSPEC;
    NSPEC++;
    return s;
}

static int role_val(const Tok *t, int rk, int byte) {
    int n;
    if (rk == RK_R) return byte ? gprb(t->l) : gpr(t->l);
    if (rk == RK_IND) return tok_ind_n(t->l, &n) ? n : -1;
    if (rk == RK_INC) return tok_inc_n(t->l, &n) ? n : -1;
    if (rk == RK_DEC) return tok_dec_n(t->l, &n) ? n : -1;
    return -1;
}

static int encode(const Spec *sp, Tok *t, int nt, int off, int extr,
                  const Sym *sy, int ns, const Sym *ex, int nx,
                  unsigned char *o) {
    int byte = sp->a;
    switch (sp->kind) {
    case K_RR: {
        if (nt != 2) return -1;
        int n = byte ? gprb(t[0].l) : gpr(t[0].l);
        int m = byte ? gprb(t[1].l) : gpr(t[1].l);
        if (n < 0 || m < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((n << 4) | m);
        return 2;
    }
    case K_RM: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], byte, extr);
        long a;
        if (r < 0 || !tok_mem_n(t[1].s, t[1].l, &a)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_MR: {
        if (nt != 2) return -1;
        long a; int r = tok_reg(&t[1], byte, extr);
        if (r < 0 || !tok_mem_n(t[0].s, t[0].l, &a)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_RI8:
    case K_RI16: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], sp->kind == K_RI8, extr);
        long v;
        int w = sp->kind == K_RI8 ? 8 : 16;
        if (r < 0 || !imm_ok(&t[1], w, &v)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, v);
        return 4;
    }
    case K_X8: {
        if (nt != 2) return -1;
        int n = byte ? gprb(t[0].l) : gpr(t[0].l);
        if (n < 0) return -1;
        long v; int i;
        if (imm_ok(&t[1], 3, &v)) {
            o[0] = sp->op; o[1] = (unsigned char)((n << 4) | (int)v);
            return 2;
        }
        if (tok_ind_n(t[1].l, &i) && i < 4) {
            o[0] = sp->op; o[1] = (unsigned char)((n << 4) | 8 | i);
            return 2;
        }
        if (tok_inc_n(t[1].l, &i) && i < 4) {
            o[0] = sp->op; o[1] = (unsigned char)((n << 4) | 12 | i);
            return 2;
        }
        return -1;
    }
    case K_BFLD: {
        if (nt != 3) return -1;
        int q; long mk, d;
        if (!tok_boff(&t[0], extr, &q) || !imm_ok(&t[1], 8, &mk) || !imm_ok(&t[2], 8, &d))
            return -1;
        if (mk > 0xFF || d > 0xFF) return -1;
        o[0] = sp->op; o[1] = (unsigned char)q;
        if (sp->a == 2) { o[2] = (unsigned char)mk; o[3] = (unsigned char)d; }
        else { o[2] = (unsigned char)d; o[3] = (unsigned char)mk; }
        return 4;
    }
    case K_B2: {
        if (nt != 2) return -1;
        int zq, zb, qq, qb;
        if (!tok_bit(&t[0], extr, &zq, &zb) || !tok_bit(&t[1], extr, &qq, &qb)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)qq; o[2] = (unsigned char)zq;
        o[3] = (unsigned char)((qb << 4) | zb);
        return 4;
    }
    case K_M2: {
        if (nt != 2) return -1;
        int n = gpr(t[0].l), m = gpr(t[1].l);
        if (n < 0 || m < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((n << 4) | m);
        return 2;
    }
    case K_SH: {
        if (nt != 2) return -1;
        int n = gpr(t[0].l); long v;
        if (n < 0 || !imm_ok(&t[1], 4, &v)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)(((int)v << 4) | n);
        return 2;
    }
    case K_DIV: {
        int n = nt == 1 ? gpr(t[0].l) : -1;
        if (n < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((n << 4) | n);
        return 2;
    }
    case K_JMPR: {
        if (nt != 2) return -1;
        int c = tok_cc(&t[0]), target, rel;
        if (c < 0 || !tok_code(&t[1], sy, ns, ex, nx, &target)) return -1;
        rel = rel_of(off, 2, target);
        if (rel < 0) return -1;
        o[0] = (unsigned char)((c << 4) | 0x0D); o[1] = (unsigned char)rel;
        return 2;
    }
    case K_BBIT: {
        int q, b;
        if (nt != 1 || !tok_bit(&t[0], extr, &q, &b)) return -1;
        o[0] = (unsigned char)((b << 4) | sp->op); o[1] = (unsigned char)q;
        return 2;
    }
    case K_D4: {
        if (nt != 2) return -1;
        int n = byte ? gprb(t[0].l) : gpr(t[0].l);
        long v;
        if (n < 0 || !imm_ok(&t[1], 4, &v)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)(((int)v << 4) | n);
        return 2;
    }
    case K_BZ: {
        if (nt != 2) return -1;
        int n = gpr(t[0].l), m = gprb(t[1].l);
        if (n < 0 || m < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((m << 4) | n);
        return 2;
    }
    case K_MV: {
        if (nt != 2) return -1;
        int n = byte ? gprb(t[0].l) : gpr(t[0].l);
        int m = byte ? gprb(t[1].l) : gpr(t[1].l);
        if (n < 0 || m < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((n << 4) | m);
        return 2;
    }
    case K_NG: {
        int n = nt == 1 ? (byte ? gprb(t[0].l) : gpr(t[0].l)) : -1;
        if (n < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)(n << 4);
        return 2;
    }
    case K_D1: {
        long x;
        if (nt != 1 || !imm_ok(&t[0], 3, &x) || x < 1 || x > 4) return -1;
        o[0] = 0xD1;
        o[1] = (unsigned char)((sp->a << 6) | (((int)x - 1) << 4));
        return 2;
    }
    case K_CM: {
        if (nt != 2) return -1;
        int n = gpr(t[0].l); long a;
        if (n < 0 || !tok_mem_n(t[1].s, t[1].l, &a)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)(0xF0 | n); put16(o + 2, a);
        return 4;
    }
    case K_LM: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], byte, extr); long a;
        if (r < 0 || !tok_mem_n(t[1].s, t[1].l, &a)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_PCALL: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], 0, extr), target, a;
        if (r < 0 || !tok_code(&t[1], sy, ns, ex, nx, &target) || !caddr_of(off, target, &a))
            return -1;
        o[0] = 0xE2; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_IM: {
        if (nt != 2) return -1;
        int store = sp->a;
        Tok *p = store ? &t[1] : &t[0];
        Tok *a = store ? &t[0] : &t[1];
        int n; long mem;
        if (!tok_ind_n(p->l, &n) || !tok_mem_n(a->s, a->l, &mem)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)n; put16(o + 2, mem);
        return 4;
    }
    case K_IX: {
        if (nt != 2) return -1;
        int store = sp->b;
        Tok *d = store ? &t[1] : &t[0];
        Tok *p = store ? &t[0] : &t[1];
        int n = byte ? gprb(d->l) : gpr(d->l);
        int rn; long disp;
        if (n < 0 || !tok_idx_n(p->l, &rn, &disp)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((n << 4) | rn); put16(o + 2, disp);
        return 4;
    }
    case K_SM: {
        if (nt != 2) return -1;
        long a; int r = tok_reg(&t[1], byte, extr);
        if (r < 0 || !tok_mem_n(t[0].s, t[0].l, &a)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_CI: {
        if (nt != 2) return -1;
        int n = gpr(t[0].l); long v;
        if (n < 0 || !imm_ok(&t[1], 16, &v)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)(0xF0 | n); put16(o + 2, v);
        return 4;
    }
    case K_SI: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], 0, extr); long v;
        if (r < 0 || !imm_ok(&t[1], 16, &v)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r; put16(o + 2, v);
        return 4;
    }
    case K_SC: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], 0, extr); long a;
        if (r < 0 || !tok_mem_n(t[1].s, t[1].l, &a)) return -1;
        o[0] = 0xD6; o[1] = (unsigned char)r; put16(o + 2, a);
        return 4;
    }
    case K_MB: {
        if (nt != 2) return -1;
        int r = tok_reg(&t[0], 1, extr); long v;
        if (r < 0 || !imm_ok(&t[1], 8, &v)) return -1;
        o[0] = 0xE7; o[1] = (unsigned char)r; put16(o + 2, v);
        return 4;
    }
    case K_FIX:
        if (nt) return -1;
        memcpy(o, sp->raw, sp->nraw);
        return sp->nraw;
    case K_EXTRG: {
        if (nt != 2) return -1;
        int m = gpr(t[0].l); long n;
        if (m < 0 || !imm_ok(&t[1], 3, &n) || n < 1 || n > 4) return -1;
        o[0] = 0xDC;
        o[1] = (unsigned char)((sp->a << 6) | (((int)n - 1) << 4) | m);
        return 2;
    }
    case K_EXTI: {
        if (nt != 2) return -1;
        long v, n; int dec, dig;
        if (!tok_imm(&t[0], &v, &dec, &dig) || !imm_ok(&t[1], 3, &n) || n < 1 || n > 4)
            return -1;
        long lim = (sp->a & 1) ? 0x3FF : 0xFF;
        if (v < 0 || v > lim) return -1;
        o[0] = 0xD7;
        o[1] = (unsigned char)((sp->a << 6) | (((int)n - 1) << 4));
        o[2] = (unsigned char)(v & 0xFF);
        o[3] = (unsigned char)((v >> 8) & 0xFF);
        return 4;
    }
    case K_IV: {
        if (nt != 2) return -1;
        int hi = -1, lo = -1;
        for (int i = 0; i < 2; i++) {
            int v = role_val(&t[i], sp->rk[i], byte);
            if (v < 0) return -1;
            if (sp->role[i]) lo = v;
            else hi = v;
        }
        if (hi < 0 || lo < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((hi << 4) | lo);
        return 2;
    }
    case K_JB: {
        if (nt != 2) return -1;
        int q, b, target, rel;
        if (!tok_bit(&t[0], extr, &q, &b) || !tok_code(&t[1], sy, ns, ex, nx, &target))
            return -1;
        rel = rel_of(off, 4, target);
        if (rel < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)q; o[2] = (unsigned char)rel;
        o[3] = (unsigned char)(b << 4);
        return 4;
    }
    case K_JA: {
        if (nt != 2) return -1;
        int c = tok_cc(&t[0]), target, a;
        if (c < 0 || !tok_code(&t[1], sy, ns, ex, nx, &target) || !caddr_of(off, target, &a))
            return -1;
        o[0] = sp->op; o[1] = (unsigned char)(c << 4); put16(o + 2, a);
        return 4;
    }
    case K_JS: {
        int seg, foff;
        if (nt != 1 || !tok_far(&t[0], &seg, &foff)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)seg; put16(o + 2, foff);
        return 4;
    }
    case K_TRAP: {
        long v; int dec, dig;
        if (nt != 1 || !tok_imm(&t[0], &v, &dec, &dig) || v < 0 || v > 0x7F) return -1;
        o[0] = 0x9B; o[1] = (unsigned char)((int)v << 1);
        return 2;
    }
    case K_JI: {
        if (nt != 2) return -1;
        int c = tok_cc(&t[0]), n;
        if (c < 0 || !tok_ind_n(t[1].l, &n)) return -1;
        o[0] = sp->op; o[1] = (unsigned char)((c << 4) | n);
        return 2;
    }
    case K_CALLR: {
        int target, rel;
        if (nt != 1 || !tok_code(&t[0], sy, ns, ex, nx, &target)) return -1;
        rel = rel_of(off, 2, target);
        if (rel < 0) return -1;
        o[0] = 0xBB; o[1] = (unsigned char)rel;
        return 2;
    }
    case K_RG: {
        int r = nt == 1 ? tok_reg(&t[0], 0, extr) : -1;
        if (r < 0) return -1;
        o[0] = sp->op; o[1] = (unsigned char)r;
        return 2;
    }
    default:
        return -1;
    }
}

static void add_iv(const char *mn, int op, int byte, int k1, int k2) {
    Spec *s = addsp(mn, 2, K_IV, op, byte, 0, 0);
    int k1r = k1 == RK_R, k2r = k2 == RK_R;
    if (k1r) {
        s->rk[0] = (unsigned char)k1; s->role[0] = 0;
        s->rk[1] = (unsigned char)k2; s->role[1] = 1;
    } else if (k2r) {
        s->rk[0] = (unsigned char)k1; s->role[0] = 1;
        s->rk[1] = (unsigned char)k2; s->role[1] = 0;
    } else {
        s->rk[0] = (unsigned char)k1; s->role[0] = 0; /* h */
        s->rk[1] = (unsigned char)k2; s->role[1] = 1; /* l */
    }
}

static void add_fixed(const char *mn, const unsigned char *raw, int n) {
    Spec *s = addsp(mn, n, K_FIX, raw[0], 0, 0, 0);
    memcpy(s->raw, raw, (size_t)n);
    s->nraw = (unsigned char)n;
}

static void build(void) {
    if (BUILT) return;
    BUILT = 1;
    static const char *ALU[8] = {"add", "addc", "sub", "subc", "cmp", "xor", "and", "or"};
    for (int hi = 0; hi < 8; hi++) {
        for (int byte = 0; byte < 2; byte++) {
            const char *mn = byte ? astr("%sb", ALU[hi]) : ALU[hi];
            int base = hi << 4;
            addsp(mn, 2, K_RR, base | byte, byte, 0, 0);
            addsp(mn, 4, K_RM, base | 2 | byte, byte, 0, 0);
            if (strcmp(ALU[hi], "cmp") != 0)
                addsp(mn, 4, K_MR, base | 4 | byte, byte, 0, 0);
            if (byte) addsp(mn, 4, K_RI8, base | 7, 1, 0, 0);
            else addsp(mn, 4, K_RI16, base | 6, 0, 0, 0);
            addsp(mn, 2, K_X8, base | 8 | byte, byte, 0, 0);
        }
    }
    addsp("bfldl", 4, K_BFLD, 0x0A, 2, 0, 0);
    addsp("bfldh", 4, K_BFLD, 0x1A, 3, 0, 0);
    static const struct { int op; const char *mn; } B2[] = {
        {0x2A, "bcmp"}, {0x3A, "bmovn"}, {0x4A, "bmov"}, {0x5A, "bor"}, {0x6A, "band"}, {0x7A, "bxor"}
    };
    for (size_t i = 0; i < sizeof B2 / sizeof B2[0]; i++)
        addsp(B2[i].mn, 4, K_B2, B2[i].op, 0, 0, 0);
    static const struct { int op; const char *mn; } M2[] = {
        {0x0B, "mul"}, {0x1B, "mulu"}, {0x2B, "prior"}, {0x0C, "rol"}, {0x2C, "ror"},
        {0x4C, "shl"}, {0x6C, "shr"}, {0xAC, "ashr"}
    };
    for (size_t i = 0; i < sizeof M2 / sizeof M2[0]; i++)
        addsp(M2[i].mn, 2, K_M2, M2[i].op, 0, 0, 0);
    static const struct { int op; const char *mn; } SH[] = {
        {0x1C, "rol"}, {0x3C, "ror"}, {0x5C, "shl"}, {0x7C, "shr"}, {0xBC, "ashr"}
    };
    for (size_t i = 0; i < sizeof SH / sizeof SH[0]; i++)
        addsp(SH[i].mn, 2, K_SH, SH[i].op, 0, 0, 0);
    static const struct { int op; const char *mn; } DV[] = {
        {0x4B, "div"}, {0x5B, "divu"}, {0x6B, "divl"}, {0x7B, "divlu"}
    };
    for (size_t i = 0; i < sizeof DV / sizeof DV[0]; i++)
        addsp(DV[i].mn, 2, K_DIV, DV[i].op, 0, 0, 0);
    addsp("jmpr", 2, K_JMPR, 0, 0, 0, 0);
    addsp("bclr", 2, K_BBIT, 0x0E, 0, 0, 0);
    addsp("bset", 2, K_BBIT, 0x0F, 0, 0, 0);
    static const struct { int op; const char *mn; int byte; } D4[] = {
        {0x80, "cmpi1", 0}, {0x90, "cmpi2", 0}, {0xA0, "cmpd1", 0}, {0xB0, "cmpd2", 0},
        {0xE0, "mov", 0}, {0xE1, "movb", 1}
    };
    for (size_t i = 0; i < sizeof D4 / sizeof D4[0]; i++)
        addsp(D4[i].mn, 2, K_D4, D4[i].op, D4[i].byte, 0, 0);
    addsp("movbz", 2, K_BZ, 0xC0, 0, 0, 0);
    addsp("movbs", 2, K_BZ, 0xD0, 0, 0, 0);
    addsp("mov", 2, K_MV, 0xF0, 0, 0, 0);
    addsp("movb", 2, K_MV, 0xF1, 1, 0, 0);
    static const struct { int op; const char *mn; int byte; } NG[] = {
        {0x81, "neg", 0}, {0x91, "cpl", 0}, {0xA1, "negb", 1}, {0xB1, "cplb", 1}
    };
    for (size_t i = 0; i < sizeof NG / sizeof NG[0]; i++)
        addsp(NG[i].mn, 2, K_NG, NG[i].op, NG[i].byte, 0, 0);
    addsp("atomic", 2, K_D1, 0, 0, 0, 0);
    addsp("extr", 2, K_D1, 0, 2, 0, 0);
    static const struct { int op; const char *mn; } CM[] = {
        {0x82, "cmpi1"}, {0x92, "cmpi2"}, {0xA2, "cmpd1"}, {0xB2, "cmpd2"}
    };
    for (size_t i = 0; i < sizeof CM / sizeof CM[0]; i++)
        addsp(CM[i].mn, 4, K_CM, CM[i].op, 0, 0, 0);
    static const struct { int op; const char *mn; int byte; } LM[] = {
        {0xC2, "movbz", 0}, {0xD2, "movbs", 0}, {0xF2, "mov", 0}, {0xF3, "movb", 1}
    };
    for (size_t i = 0; i < sizeof LM / sizeof LM[0]; i++)
        addsp(LM[i].mn, 4, K_LM, LM[i].op, LM[i].byte, 0, 0);
    addsp("pcall", 4, K_PCALL, 0xE2, 0, 0, 0);
    static const struct { int op; const char *mn; int store; } IM[] = {
        {0x84, "mov", 0}, {0x94, "mov", 1}, {0xA4, "movb", 0}, {0xB4, "movb", 1}
    };
    for (size_t i = 0; i < sizeof IM / sizeof IM[0]; i++)
        addsp(IM[i].mn, 4, K_IM, IM[i].op, IM[i].store, 0, 0);
    static const struct { int op; const char *mn; int byte; int store; } IX[] = {
        {0xC4, "mov", 0, 1}, {0xD4, "mov", 0, 0}, {0xE4, "movb", 1, 1}, {0xF4, "movb", 1, 0}
    };
    for (size_t i = 0; i < sizeof IX / sizeof IX[0]; i++)
        addsp(IX[i].mn, 4, K_IX, IX[i].op, IX[i].byte, IX[i].store, 0);
    static const struct { int op; const char *mn; int byte; } SM[] = {
        {0xC5, "movbz", 1}, {0xD5, "movbs", 1}, {0xF6, "mov", 0}, {0xF7, "movb", 1}
    };
    for (size_t i = 0; i < sizeof SM / sizeof SM[0]; i++)
        addsp(SM[i].mn, 4, K_SM, SM[i].op, SM[i].byte, 0, 0);
    static const struct { int op; const char *mn; } CI[] = {
        {0x86, "cmpi1"}, {0x96, "cmpi2"}, {0xA6, "cmpd1"}, {0xB6, "cmpd2"}
    };
    for (size_t i = 0; i < sizeof CI / sizeof CI[0]; i++)
        addsp(CI[i].mn, 4, K_CI, CI[i].op, 0, 0, 0);
    addsp("scxt", 4, K_SI, 0xC6, 0, 0, 0);
    addsp("mov", 4, K_SI, 0xE6, 0, 0, 0);
    addsp("scxt", 4, K_SC, 0xD6, 0, 0, 0);
    addsp("movb", 4, K_MB, 0xE7, 0, 0, 0);
    static const unsigned char RAW[][4] = {
        {0xA5, 0x5A, 0xA5, 0xA5}, {0xB5, 0x4A, 0xB5, 0xB5}, {0x87, 0x78, 0x87, 0x87},
        {0x97, 0x68, 0x97, 0x97}, {0xA7, 0x58, 0xA7, 0xA7}, {0xB7, 0x48, 0xB7, 0xB7},
        {0xCC, 0x00, 0, 0}, {0xCB, 0x00, 0, 0}, {0xDB, 0x00, 0, 0}, {0xFB, 0x88, 0, 0}
    };
    static const char *RMN[] = {
        "diswdt", "einit", "idle", "pwrdn", "srvwdt", "srst", "nop", "ret", "rets", "reti"
    };
    static const int RN[] = {4, 4, 4, 4, 4, 4, 2, 2, 2, 2};
    for (int i = 0; i < 10; i++)
        add_fixed(RMN[i], RAW[i], RN[i]);
    /* ext register form (2 bytes) before the immediate form (4), per mnemonic */
    static const char *EXT[4] = {"exts", "extp", "extsr", "extpr"};
    for (int sub = 0; sub < 4; sub++)
        addsp(EXT[sub], 2, K_EXTRG, 0xDC, sub, 0, 0);
    for (int sub = 0; sub < 4; sub++)
        addsp(EXT[sub], 4, K_EXTI, 0xD7, sub, 0, 0);
    static const struct { int op; int k1, k2; } IND[] = {
        {0x88, RK_DEC, RK_R}, {0x98, RK_R, RK_INC}, {0xA8, RK_R, RK_IND},
        {0xB8, RK_IND, RK_R}, {0xC8, RK_IND, RK_IND}, {0xD8, RK_INC, RK_IND},
        {0xE8, RK_IND, RK_INC}
    };
    for (size_t i = 0; i < sizeof IND / sizeof IND[0]; i++) {
        add_iv("mov", IND[i].op, 0, IND[i].k1, IND[i].k2);
        add_iv("movb", IND[i].op | 1, 1, IND[i].k1, IND[i].k2);
    }
    static const struct { int op; const char *mn; } JB[] = {
        {0x8A, "jb"}, {0x9A, "jnb"}, {0xAA, "jbc"}, {0xBA, "jnbs"}
    };
    for (size_t i = 0; i < sizeof JB / sizeof JB[0]; i++)
        addsp(JB[i].mn, 4, K_JB, JB[i].op, 0, 0, 0);
    addsp("calla", 4, K_JA, 0xCA, 0, 0, 0);
    addsp("jmpa", 4, K_JA, 0xEA, 0, 0, 0);
    addsp("calls", 4, K_JS, 0xDA, 0, 0, 0);
    addsp("jmps", 4, K_JS, 0xFA, 0, 0, 0);
    addsp("trap", 2, K_TRAP, 0x9B, 0, 0, 0);
    addsp("calli", 2, K_JI, 0xAB, 0, 0, 0);
    addsp("jmpi", 2, K_JI, 0x9C, 0, 0, 0);
    addsp("callr", 2, K_CALLR, 0xBB, 0, 0, 0);
    addsp("retp", 2, K_RG, 0xEB, 0, 0, 0);
    addsp("push", 2, K_RG, 0xEC, 0, 0, 0);
    addsp("pop", 2, K_RG, 0xFC, 0, 0, 0);

    /* shortest form first; equal sizes keep definition order */
    for (int i = 1; i < NSPEC; i++) {
        Spec s = SPECS[i];
        int j = i;
        while (j > 0 && (SPECS[j - 1].size > s.size ||
                         (SPECS[j - 1].size == s.size && SPECS[j - 1].ord > s.ord))) {
            SPECS[j] = SPECS[j - 1];
            j--;
        }
        SPECS[j] = s;
    }
}

static int split_ops(const char *s, char ops[][160], int maxn) {
    int n = 0, depth = 0, k = 0;
    char cur[160];
    for (const char *p = s; *p; p++) {
        if (*p == '[') depth++;
        else if (*p == ']') depth--;
        if (*p == ',' && depth == 0) {
            cur[k] = 0;
            while (k && issp(cur[k - 1])) cur[--k] = 0;
            if (k && n < maxn) {
                snprintf(ops[n], 160, "%s", skipsp(cur));
                n++;
            }
            k = 0;
        } else if (k + 1 < (int)sizeof cur) {
            cur[k++] = *p;
        }
    }
    cur[k] = 0;
    while (k && issp(cur[k - 1])) cur[--k] = 0;
    if (k && n < maxn) {
        snprintf(ops[n], 160, "%s", skipsp(cur));
        n++;
    }
    return n;
}

static int assemble_one_toks(const char *text, int off, int extr,
                             const Sym *sy, int ns, const Sym *ex, int nx,
                             unsigned char *out, int outcap, char *err, size_t errcap) {
    build();
    char buf[512];
    snprintf(buf, sizeof buf, "%s", text);
    char *semi = strchr(buf, ';');
    if (semi) *semi = 0;
    char *body = buf;
    while (issp(*body)) body++;
    size_t bl = strlen(body);
    while (bl && issp(body[bl - 1])) body[--bl] = 0;
    if (!*body) return 0;
    char mn[64];
    int mi = 0;
    while (body[mi] && !issp(body[mi]) && mi + 1 < (int)sizeof mn) {
        mn[mi] = (char)tolower((unsigned char)body[mi]);
        mi++;
    }
    mn[mi] = 0;
    const char *rest = skipsp(body + mi);
    char ops[8][160];
    int nt = *rest ? split_ops(rest, ops, 8) : 0;
    Tok toks[8];
    for (int i = 0; i < nt; i++) tok_set(&toks[i], ops[i]);
    if (strcmp(mn, "db") == 0 || strcmp(mn, "dw") == 0) {
        int dw = mn[1] == 'w';
        int n = 0;
        for (int i = 0; i < nt; i++) {
            long v;
            if (!num(toks[i].s, &v) || v < 0 || v > (dw ? 0xFFFF : 0xFF)) {
                snprintf(err, errcap, "bad %s value '%s'", mn, toks[i].s);
                return -1;
            }
            if (n + (dw ? 2 : 1) > outcap) return -1;
            if (dw) { put16(out + n, v); n += 2; }
            else out[n++] = (unsigned char)v;
        }
        return n;
    }
    int known = 0;
    for (int i = 0; i < NSPEC; i++) {
        if (strcmp(SPECS[i].mn, mn) != 0) continue;
        known = 1;
        unsigned char tmp[16];
        int n = encode(&SPECS[i], toks, nt, off, extr, sy, ns, ex, nx, tmp);
        if (n >= 0) {
            if (n > outcap) return -1;
            memcpy(out, tmp, (size_t)n);
            return n;
        }
    }
    if (!known) {
        snprintf(err, errcap, "unknown mnemonic '%s'", mn);
        return -1;
    }
    snprintf(err, errcap, "no form of '%s' takes these operands: %s", mn, body);
    return -1;
}

int c166_assemble_one(const char *text, int off, int extr,
                      const char *const *names, const int *addrs, int nsym,
                      unsigned char *out, int outcap,
                      char *err, size_t errcap) {
    Sym stack[64];
    Sym *sy = stack;
    Sym *heap = NULL;
    if (nsym > 64) {
        heap = calloc((size_t)nsym, sizeof(Sym));
        sy = heap;
    }
    for (int i = 0; i < nsym; i++) {
        sy[i].name = (char *)names[i];
        sy[i].addr = addrs[i];
    }
    int n = assemble_one_toks(text, off, extr, sy, nsym, NULL, 0, out, outcap, err, errcap);
    free(heap);
    return n;
}

static int id0(int c) { return isalpha(c) || c == '_' || c == '.' || c == '$'; }
static int idc(int c) { return isalnum(c) || c == '_' || c == '.' || c == '$'; }

/* "ADDR  HH HH  text" listing line. ADDR is 5 or 6 hex digits, then whitespace,
   then one or more instruction bytes each written as two hex digits and one space. */
static int listing_pc(const char *body, int *pc, const char **rest) {
    const char *s = skipsp(body);
    int nd = 0;
    const char *h = s;
    while (isxdigit((unsigned char)*s)) { nd++; s++; }
    if (nd < 5 || nd > 6 || !issp(*s)) return 0;
    char tmp[8];
    memcpy(tmp, h, (size_t)nd);
    tmp[nd] = 0;
    char *end = NULL;
    unsigned long v = strtoul(tmp, &end, 16);
    if (!end || *end) return 0;
    while (issp(*s)) s++;
    const char *p = s;
    int nb = 0;
    while (isxdigit((unsigned char)p[0]) && isxdigit((unsigned char)p[1]) && issp((unsigned char)p[2])) {
        p += 3;
        nb++;
    }
    if (!nb) return 0;
    *pc = (int)v;
    *rest = p;
    return 1;
}

static void copy_over(char *dst, size_t cap, const char *src) {
    char tmp[1024];
    snprintf(tmp, sizeof tmp, "%s", src);
    snprintf(dst, cap, "%s", tmp);
}

static int label_split(const char *body, char *name, size_t ncap, const char **rest) {
    const char *s = skipsp(body);
    if (!id0(*s)) return 0;
    const char *b = s;
    s++;
    while (idc(*s)) s++;
    const char *after = s;
    while (issp(*after)) after++;
    if (*after != ':' || after[1] == ':') return 0;
    size_t n = (size_t)(s - b);
    if (n + 1 > ncap) return 0;
    memcpy(name, b, n);
    name[n] = 0;
    *rest = after + 1;
    return 1;
}

typedef struct { int pc; unsigned char *b; int n; } Chunk;

static void chunk_put(Chunk **cs, int *n, int *cap, int pc, const unsigned char *b, int len) {
    for (int i = 0; i < *n; i++) {
        if ((*cs)[i].pc == pc) {
            free((*cs)[i].b);
            (*cs)[i].b = NULL;
            (*cs)[i].n = 0;
            if (len) {
                (*cs)[i].b = malloc((size_t)len);
                memcpy((*cs)[i].b, b, (size_t)len);
                (*cs)[i].n = len;
            }
            return;
        }
    }
    if (*n == *cap) {
        *cap = *cap ? *cap * 2 : 32;
        *cs = realloc(*cs, (size_t)*cap * sizeof(Chunk));
    }
    (*cs)[*n].pc = pc;
    (*cs)[*n].n = len;
    (*cs)[*n].b = NULL;
    if (len) {
        (*cs)[*n].b = malloc((size_t)len);
        memcpy((*cs)[*n].b, b, (size_t)len);
    }
    (*n)++;
}

static int chunk_cmp(const void *a, const void *b) {
    int pa = ((const Chunk *)a)->pc, pb = ((const Chunk *)b)->pc;
    return (pa > pb) - (pa < pb);
}

static void sym_set(Sym **s, int *n, int *cap, const char *name, int addr) {
    for (int i = 0; i < *n; i++) {
        if (strcmp((*s)[i].name, name) == 0) { (*s)[i].addr = addr; return; }
    }
    if (*n == *cap) {
        *cap = *cap ? *cap * 2 : 32;
        *s = realloc(*s, (size_t)*cap * sizeof(Sym));
    }
    (*s)[*n].name = strdup(name);
    (*s)[*n].addr = addr;
    (*n)++;
}

static int line_imm_last(const char *body, long *v) {
    char ops[8][160];
    const char *sp = strchr(body, ' ');
    if (!sp) return 0;
    int nt = split_ops(skipsp(sp), ops, 8);
    if (!nt) return 0;
    Tok t;
    tok_set(&t, ops[nt - 1]);
    int dec, dig;
    return tok_imm(&t, v, &dec, &dig);
}

int c166_assemble(const char *src, int org, unsigned char **out, int *len,
                  char *err, size_t errcap) {
    *out = NULL;
    *len = 0;
    build();
    /* split lines */
    size_t sl = strlen(src);
    char *copy = malloc(sl + 1);
    memcpy(copy, src, sl + 1);
    int nlines = 0, lcap = 0;
    char **lines = NULL;
    char *p = copy;
    while (*p) {
        char *nl = strchr(p, '\n');
        if (nl) *nl = 0;
        size_t L = strlen(p);
        if (L && p[L - 1] == '\r') p[L - 1] = 0;
        if (nlines == lcap) {
            lcap = lcap ? lcap * 2 : 64;
            lines = realloc(lines, (size_t)lcap * sizeof(char *));
        }
        lines[nlines++] = p;
        if (!nl) break;
        p = nl + 1;
    }
    Sym *sym = NULL;
    int nsym = 0, scap = 0;
    Chunk *chunks = NULL;
    int nc = 0, ccap = 0;
    int rc = 0;
    for (int final = 0; final < 2; final++) {
        int pc = org, ext_n = 0;
        if (final) { /* chunks from the first pass are discarded */
            for (int i = 0; i < nc; i++) free(chunks[i].b);
            nc = 0;
        }
        for (int li = 0; li < nlines; li++) {
            char body[1024];
            snprintf(body, sizeof body, "%s", lines[li]);
            char *semi = strchr(body, ';');
            if (semi) *semi = 0;
            int lpc; const char *rest = NULL;
            if (listing_pc(body, &lpc, &rest)) {
                pc = lpc;
                copy_over(body, sizeof body, rest);
            }
            char lname[128];
            const char *after = NULL;
            if (label_split(body, lname, sizeof lname, &after)) {
                if (!final) sym_set(&sym, &nsym, &scap, lname, pc);
                copy_over(body, sizeof body, after);
            }
            char *b = body;
            while (issp(*b)) b++;
            size_t bl = strlen(b);
            while (bl && issp(b[bl - 1])) b[--bl] = 0;
            if (!*b) continue;
            char low4[5] = {0};
            for (int i = 0; i < 4 && b[i]; i++) low4[i] = (char)tolower((unsigned char)b[i]);
            if (strncmp(low4, "org ", 4) == 0) {
                long v;
                if (!num(skipsp(b + 4), &v)) {
                    snprintf(err, errcap, "line %d: bad org", li + 1);
                    rc = -1;
                    goto done;
                }
                pc = (int)v;
                continue;
            }
            Sym extra[48];
            char enames[48][96];
            int nx = 0;
            const Sym *ex = NULL;
            if (!final) {
                /* A name not yet defined stands for this address, and does not become a label. */
                for (const char *q = b; *q && nx < 48; ) {
                    if (id0(*q)) {
                        const char *st = q++;
                        while (idc(*q)) q++;
                        size_t n = (size_t)(q - st);
                        if (n >= sizeof enames[0]) n = sizeof enames[0] - 1;
                        memcpy(enames[nx], st, n);
                        enames[nx][n] = 0;
                        int have = 0;
                        for (int i = 0; i < nsym; i++)
                            if (strcmp(sym[i].name, enames[nx]) == 0) have = 1;
                        for (int i = 0; i < nx; i++)
                            if (strcmp(extra[i].name, enames[nx]) == 0) have = 1;
                        if (!have) {
                            extra[nx].name = enames[nx];
                            extra[nx].addr = pc;
                            nx++;
                        }
                    } else q++;
                }
                ex = extra;
            }
            unsigned char code[4096];
            char e2[256];
            int n = assemble_one_toks(b, pc, ext_n > 0, sym, nsym, ex, nx,
                                      code, (int)sizeof code, e2, sizeof e2);
            if (n < 0) {
                snprintf(err, errcap, "line %d: %s", li + 1, e2);
                rc = -1;
                goto done;
            }
            if (final) chunk_put(&chunks, &nc, &ccap, pc, code, n);
            char mn[64];
            int mi = 0;
            while (b[mi] && !issp((unsigned char)b[mi]) && mi + 1 < (int)sizeof mn) {
                mn[mi] = (char)tolower((unsigned char)b[mi]);
                mi++;
            }
            mn[mi] = 0;
            if (ext_n) ext_n--;
            if (strcmp(mn, "extr") == 0 || strcmp(mn, "extpr") == 0 || strcmp(mn, "extsr") == 0) {
                long v;
                if (!line_imm_last(b, &v)) {
                    snprintf(err, errcap, "line %d: bad ext count", li + 1);
                    rc = -1;
                    goto done;
                }
                ext_n = (int)v;
            }
            pc += n;
        }
    }
    if (nc > 1) qsort(chunks, (size_t)nc, sizeof(Chunk), chunk_cmp);
    int total = 0;
    for (int i = 0; i < nc; i++) total += chunks[i].n;
    unsigned char *buf = malloc((size_t)total + 1);
    int w = 0;
    for (int i = 0; i < nc; i++) {
        if (chunks[i].n) memcpy(buf + w, chunks[i].b, (size_t)chunks[i].n);
        w += chunks[i].n;
    }
    *out = buf;
    *len = w;
done:
    for (int i = 0; i < nc; i++) free(chunks[i].b);
    free(chunks);
    for (int i = 0; i < nsym; i++) free(sym[i].name);
    free(sym);
    free(lines);
    free(copy);
    return rc;
}
