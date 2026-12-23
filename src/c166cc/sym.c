#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Address translation for SW_VERSION other than 430069 is loaded by cc_vmap_load. */

int cc_near_addr(int phys) {
    int i;
    for (i = 0; i < 4; i++)
        if ((phys >> 14) == DPP[i])
            return (i << 14) | (phys & 0x3FFF);
    cc_raise("address %X not reachable through the DPPs", phys);
    return 0;
}

static int hexval(const char *s, int n, int *out) {
    int v = 0, i;
    for (i = 0; i < n; i++) {
        char c = s[i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else return 0;
        v = (v << 4) | d;
    }
    *out = v;
    return 1;
}

static int suffix_addr(const char *name, int *a, int *bit, int *has_bit) {
    size_t n = strlen(name), i, j, hex_end;
    int bv = 0, hv = 0;
    *has_bit = 0;
    i = n;
    while (i > 0 && isdigit((unsigned char)name[i - 1])) i--;
    if (i < n && i > 0 && name[i - 1] == '_') {
        hex_end = i - 1;
        j = hex_end;
        while (j > 0 && isxdigit((unsigned char)name[j - 1])) j--;
        if (j < hex_end && j > 0 && name[j - 1] == '_' &&
            hex_end - j >= 4 && hex_end - j <= 5 &&
            hexval(name + j, (int)(hex_end - j), &hv)) {
            bv = atoi(name + i);
            *a = hv;
            *bit = bv;
            *has_bit = 1;
            return 1;
        }
    }
    j = n;
    while (j > 0 && isxdigit((unsigned char)name[j - 1])) j--;
    if (j < n && j > 0 && name[j - 1] == '_' && n - j >= 4 && n - j <= 5 &&
        hexval(name + j, (int)(n - j), &hv)) {
        *a = hv;
        return 1;
    }
    return 0;
}

static int native37(const char *name) {
    int i = 0;
    if (!name) return 0;
    while (name[i] && name[i] >= 'a' && name[i] <= 'z') i++;
    return i > 0 && strncmp(name + i, "37_", 3) == 0;
}

void cc_phys_of_name(const char *name, int *phys, int *bit, int *has_bit) {
    int a = 0, b = 0, hb = 0;
    if (!suffix_addr(name, &a, &b, &hb)) {
        *phys = 0;
        *bit = 0;
        *has_bit = -1; /* no address suffix */
        return;
    }
    if (0x50000 <= a && a < 0x80000 && !(0x70000 <= a && a < 0x74000) && strncmp(name, "fl_", 3) != 0)
        a += 0x80000;
    if (cc_vmap_active() && !native37(name))
        cc_vmap_data(a, b, hb, name, &a, &b);
    *phys = a;
    *bit = b;
    *has_bit = hb;
}

/* RUNADDR: functions compiled for a run address (`#pragma c166cc run`); their code address is the run address */
static Map runmap;
static int runmap_ready;

void cc_run_reset(void) {
    map_init(&runmap);
    runmap_ready = 1;
}

void cc_run_set(const char *name, int run) {
    int *p = cc_alloc(sizeof *p);
    if (!runmap_ready) cc_run_reset();
    *p = run;
    map_put(&runmap, name, p);
}

void cc_func_target(const char *name, int *off, int *seg, int *off16) {
    int *r = runmap_ready && name ? map_get(&runmap, name) : NULL;
    if (r) {
        *off = *r;
        *seg = 0;
        *off16 = *r;
        return;
    }
    cc_func_load(name, off, seg, off16);
}

/* the load address of a function (where the image holds it) */
void cc_func_load(const char *name, int *off, int *seg, int *off16) {
    int nat = 0, o = 0;
    size_t n;
    const char *p;
    if (!name || (name[0] != 'f' && name[0] != 'n'))
        cc_raise("function name must be f_<fileoffset>: %s", name ? name : "");
    p = name + 1;
    if (strncmp(p, "37_", 3) == 0) { nat = 1; p += 3; }
    else if (*p == '_') p++;
    else cc_raise("function name must be f_<fileoffset>: %s", name);
    n = strlen(p);
    if (n != 5 || !hexval(p, 5, &o))
        cc_raise("function name must be f_<fileoffset>: %s", name);
    if (!nat) {
        o = cc_vmap_code(o, name);
    } else if (!cc_vmap_active()) {
        cc_raise("%s is native to 430037; guard it with #if SW_VERSION == 430037", name);
    }
    *off = o;
    if (o < 0x10000) {
        *seg = 0;
        *off16 = o;
    } else {
        int phys = o + 0x80000;
        *seg = phys >> 16;
        *off16 = phys & 0xFFFF;
    }
}

char *cc_helper_calls(int seg, int off16) {
    return cc_vmap_helper(seg, off16);
}

int cc_vmap_swtab(int toff) {
    return cc_vmap_swtab_to(toff);
}

/* ---------- address bindings ---------- */

static Map binds;
static int binds_ready;

static char *sym_symbol(const char *kind, const char *hexa) {
    int a = 0;
    size_t n = strlen(hexa);
    if (!hexval(hexa, (int)n, &a)) cc_raise("BindError: bad address 0x%s", hexa);
    if (strcmp(kind, "fn") == 0)
        return cc_strf(a < 0x10000 ? "n_%05X" : "f_%05X", a);
    if (n == 5 && 0x70000 <= a && a < 0x74000) return cc_strf("c_%05X", a);
    if (n == 5 && 0x74000 <= a && a < 0x80000) return cc_strf("fl_%05X", a);
    if (n == 5 && a < 0x10000) return cc_strf("fl_%05X", a);   /* boot sector constant (raw low flash, page 0-3) */
    if (n == 5 && 0x10000 <= a && a < 0x70000) return cc_strf("pc_%05X", a);   /* program-sector constant read by the boot code */
    if (n == 5 && 0x80000 <= a && a < 0x100000) return cc_strf("fl_%05X", a);   /* flash through its upper mirror (paged) */
    if (n == 5 && 0x40000 <= a && a < 0x50000) return cc_strf("v_%05X", a);
    if (n == 4) return cc_strf(a >= 0xFA00 ? "i_%04X" : "x_%04X", a);
    cc_raise("BindError: no address symbol for a %s at 0x%s", kind, hexa);
    return NULL;
}

#if 0
static int find_bind(const char *text, int from, int *start, int *hexat, int *hexn) {
    const char *p = text + from;
    for (;;) {
        const char *c = strstr(p, "/*");
        const char *q, *h;
        int n = 0;
        if (!c) return 0;
        q = c + 2;
        while (*q == ' ' || *q == '\t') q++;
        if (strncmp(q, "430069:", 7) != 0 && strncmp(q, "430037:", 7) != 0) {
            p = c + 2;
            continue;
        }
        q += 7;
        while (*q == ' ' || *q == '\t') q++;
        if (strncmp(q, "0x", 2) != 0 && strncmp(q, "0X", 2) != 0) { p = c + 2; continue; }
        h = q + 2;
        while (isxdigit((unsigned char)h[n])) n++;
        if (n < 4 || n > 5) { p = c + 2; continue; }
        if (!((h[n] >= ' ' && !isalnum((unsigned char)h[n]) && h[n] != '_') || h[n] == 0 || h[n] == '*')) {
            p = c + 2;
            continue;
        }
        *start = (int)(c - text);
        *hexat = (int)(h - text);
        *hexn = n;
        return 1;
    }
}

static char *head_decl(const char *text, int comment_at) {
    int lo = comment_at > 1500 ? comment_at - 1500 : 0;
    int i, cut = lo;
    char *head = cc_strndup(text + lo, (size_t)(comment_at - lo));
    int n = (int)strlen(head);
    /* Strip every comment in the 1500-byte window, then take the tail
       after the last ; { } #. A binding sits on the declarator line. */
    while (n && (head[n - 1] == ' ' || head[n - 1] == '\t' || head[n - 1] == '\n' || head[n - 1] == '\r'))
        head[--n] = 0;
    for (i = 0; i < n; i++) {
        if (head[i] == '/' && head[i + 1] == '*') {
            int j = i + 2;
            while (head[j] && !(head[j] == '*' && head[j + 1] == '/')) j++;
            if (head[j]) j += 2;
            memset(head + i, ' ', (size_t)(j - i));
            i = j - 1;
        }
    }
    n = (int)strlen(head);
    while (n && (head[n - 1] == ' ' || head[n - 1] == '\t')) head[--n] = 0;
    for (i = n - 1; i >= 0; i--)
        if (head[i] == ';' || head[i] == '{' || head[i] == '}' || head[i] == '#') { cut = i + 1; break; }
    if (cut) memmove(head, head + (cut > lo ? 0 : 0), 1); /* cut is an index into head, head starts at lo */
    /* recompute cut relative to head */
    cut = 0;
    n = (int)strlen(head);
    for (i = n - 1; i >= 0; i--)
        if (head[i] == ';' || head[i] == '{' || head[i] == '}' || head[i] == '#') { cut = i + 1; break; }
    return cc_strdup(head + cut);
}

static int ident_before(const char *s, int end, int *beg) {
    int i = end;
    while (i > 0 && (isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_')) i--;
    if (i == end) return 0;
    if (!(isalpha((unsigned char)s[i]) || s[i] == '_')) return 0;
    *beg = i;
    return 1;
}

static void bind_one(const char *name, const char *sym) {
    void *old = map_get(&binds, name);
    if (old && strcmp(old, sym) != 0)
        cc_raise("BindError: %s bound to %s and %s", name, (char *)old, sym);
    map_put(&binds, name, sym);
}

static void scan_c_text(const char *text) {
    int from = 0, start, hexat, hexn;
    while (find_bind(text, from, &start, &hexat, &hexn)) {
        char hexa[8], *head, *sym;
        int name_b = 0, paren = 0, semi = 0, i, n;
        memcpy(hexa, text + hexat, (size_t)hexn);
        hexa[hexn] = 0;
        head = head_decl(text, start);
        n = (int)strlen(head);
        for (i = n - 1; i >= 0; i--) {
            if (head[i] == ')') paren = i;
            if (head[i] == ';') { semi = 1; break; }
        }
        /* function if a call-like name(...) is the declarator; else a variable */
        if (paren) {
            int b;
            if (ident_before(head, paren, &b)) {
                int skip = 0;
                /* only when the paren group is the last significant token, like FUNC.search */
                char *nm = cc_strndup(head + b, (size_t)(paren - b));
                while (paren < n && (head[paren] == ' ' || head[paren] == '\t')) paren++;
                if (head[paren] == '(') {
                    int d = 1, k = paren + 1;
                    for (; head[k] && d; k++) {
                        if (head[k] == '(') d++;
                        else if (head[k] == ')') d--;
                    }
                    while (head[k] == ' ' || head[k] == '\t') k++;
                    if (head[k] == ';' || head[k] == 0) {
                        sym = sym_symbol("fn", hexa);
                        bind_one(nm, sym);
                        skip = 1;
                    }
                }
                if (skip) { from = start + 2; continue; }
            }
        }
        (void)semi;
        /* variable: last identifier */
        {
            int b = 0, e = n;
            while (e > 0 && (head[e - 1] == ';' || head[e - 1] == ' ' || head[e - 1] == '\t')) e--;
            /* skip initializer and array suffixes by taking the ident that starts the declarator tail */
            if (!ident_before(head, e, &b))
                cc_raise("BindError: address comment follows no declarator");
            /* if the ident is inside an array or after '=', walk back to the declarator name */
            {
                int k = b;
                while (k > 0 && (head[k - 1] == ' ' || head[k - 1] == '\t' || head[k - 1] == '*')) k--;
                if (k > 0 && (head[k - 1] == ',' || isalnum((unsigned char)head[k - 1]))) {
                    /* still the last ident: good for `uint8 x;` */
                }
            }
            sym = sym_symbol("var", hexa);
            bind_one(cc_strndup(head + b, (size_t)(e - b)), sym);
        }
        from = start + 2;
    }
}

#endif /* old scanner */

static char *read_whole(const char *path) {
    FILE *f = fopen(path, "r");
    char *buf;
    long n;
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    n = ftell(f);
    if (n < 0) { fclose(f); return NULL; }
    rewind(f);
    buf = malloc((size_t)n + 1);
    if (!buf) { fclose(f); cc_raise("out of memory"); }
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); fclose(f); return NULL; }
    buf[n] = 0;
    fclose(f);
    return buf;
}

void sym_reset(void) {
    map_init(&binds);
    binds_ready = 1;
}

static void bind_one(const char *name, const char *sym) {
    void *old = map_get(&binds, name);
    if (old && strcmp(old, sym) != 0)
        cc_raise("BindError: %s bound to %s and %s", name, (char *)old, sym);
    map_put(&binds, name, (void *)sym);
}

/* The comment is stripped out of the 1500-byte window, then the
   declarator tail is matched as a function or a variable. */
static char *strip_window(const char *s, size_t n) {
    char *o = malloc(n + 1);
    size_t i = 0, w = 0;
    if (!o) cc_raise("out of memory");
    while (i < n) {
        if (s[i] == '/' && i + 1 < n && s[i + 1] == '*') {
            i += 2;
            while (i + 1 < n && !(s[i] == '*' && s[i + 1] == '/')) i++;
            if (i + 1 < n) i += 2;
            o[w++] = ' ';
        } else {
            o[w++] = s[i++];
        }
    }
    o[w] = 0;
    while (w && (o[w - 1] == ' ' || o[w - 1] == '\t' || o[w - 1] == '\n' || o[w - 1] == '\r'))
        o[--w] = 0;
    return o;
}

static int ident_at(const char *s, int i, int *beg) {
    int e = i;
    if (i < 0 || !(isalpha((unsigned char)s[i]) || s[i] == '_')) return 0;
    while (s[e] && (isalnum((unsigned char)s[e]) || s[e] == '_')) e++;
    if (i > 0 && (isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_')) return 0;
    *beg = e;
    return 1;
}

/* FUNC anchored at the end: name ( args ) ;? */
static int match_func(const char *s, char *name, int ncap, int *start) {
    int n = (int)strlen(s), i, end;
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    if (n > 0 && s[n - 1] == ';') {
        n--;
        while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    }
    if (n <= 0 || s[n - 1] != ')') return 0;
    i = n - 1;
    {
        int depth = 1;
        i--;
        while (i >= 0 && depth) {
            if (s[i] == ')') {
                /* one nested () group is allowed; a second level is not */
                int d2 = 1;
                i--;
                while (i >= 0 && d2) {
                    if (s[i] == ')') d2++;
                    else if (s[i] == '(') d2--;
                    i--;
                }
                if (d2) return 0;
            } else if (s[i] == '(') {
                depth--;
                if (depth) i--;
            } else i--;
        }
        if (depth) return 0;
    }
    while (i > 0 && (s[i - 1] == ' ' || s[i - 1] == '\t')) i--;
    end = i;
    while (i > 0 && (isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_')) i--;
    if (i == end || !(isalpha((unsigned char)s[i]) || s[i] == '_')) return 0;
    if (i > 0 && (isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_')) return 0;
    if (end - i >= ncap) return 0;
    memcpy(name, s + i, (size_t)(end - i));
    name[end - i] = 0;
    *start = i;
    return 1;
}

/* VAR anchored at the end: name [..]* = ...? ; */
static int match_var(const char *s, char *name, int ncap, int *start) {
    int n = (int)strlen(s), i, end;
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    if (n <= 0 || s[n - 1] != ';') return 0;
    n--;
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
    if (n > 0 && s[n - 1] != ']' && s[n - 1] != '=' ) {
        /* initializer runs back to '=', brackets back to '['. A bare name stops at the ident. */
    }
    i = n;
    if (i > 0 && s[i - 1] != ']' ) {
        /* skip initializer if the last token is not a bracket */
        int eq = -1, k;
        for (k = i - 1; k >= 0; k--) {
            if (s[k] == ';') break;
            if (s[k] == '=') { eq = k; break; }
        }
        /* only treat '=' as an initializer when no ')' sits between it and the end
           (a function's parameter list is not an initializer). */
        if (eq >= 0) {
            int p;
            for (p = eq; p < i; p++) if (s[p] == ')') { eq = -1; break; }
        }
        if (eq >= 0) i = eq;
        while (i > 0 && (s[i - 1] == ' ' || s[i - 1] == '\t')) i--;
    }
    while (i > 0 && s[i - 1] == ']') {
        int k = i - 2;
        while (k >= 0 && s[k] != '[') k--;
        if (k < 0) return 0;
        i = k;
        while (i > 0 && (s[i - 1] == ' ' || s[i - 1] == '\t')) i--;
    }
    end = i;
    while (i > 0 && (isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_')) i--;
    if (i == end || !(isalpha((unsigned char)s[i]) || s[i] == '_')) return 0;
    if (end - i >= ncap) return 0;
    memcpy(name, s + i, (size_t)(end - i));
    name[end - i] = 0;
    *start = i;
    (void)ident_at;
    return 1;
}

static void scan_c_text(const char *text, const char *where) {
    const char *p = text;
    while ((p = strstr(p, "/*")) != NULL) {
        const char *q = p + 2, *h;
        int hn = 0;
        char hexa[8], nm[128], kind_name[128];
        int fs = 0, vs = -1, f_ok, v_ok;
        const char *sym;
        char *win, *body;
        size_t wn;
        int cut, bi, bl, init_open = 0;
        while (*q == ' ' || *q == '\t') q++;
        if (!((strncmp(q, "430069:", 7) == 0 || strncmp(q, "430037:", 7) == 0))) {
            p += 2;
            continue;
        }
        q += 7;
        while (*q == ' ' || *q == '\t') q++;
        if (strncmp(q, "0x", 2) != 0 && strncmp(q, "0X", 2) != 0) { p += 2; continue; }
        h = q + 2;
        while (isxdigit((unsigned char)h[hn]) && hn < 6) hn++;
        if (hn < 4 || hn > 5 || (h[hn] && isalnum((unsigned char)h[hn]))) { p += 2; continue; }
        /* Address digits are 0-9 and A-F. Reject a-f. */
        {
            int k, bad = 0;
            for (k = 0; k < hn; k++)
                if (h[k] >= 'a' && h[k] <= 'f') bad = 1;
            if (bad) { p += 2; continue; }
        }
        memcpy(hexa, h, (size_t)hn);
        hexa[hn] = 0;
        wn = (size_t)(p - text);
        if (wn > 1500) wn = 1500;
        win = strip_window(text + (p - text) - (int)wn, wn);
        bl = (int)strlen(win);
        if (bl && win[bl - 1] == ';') {
            win[bl - 1] = 0;
            body = win;
            /* end semicolon is reattached after the cut */
        } else body = win;
        {
            /* CDATA: `T name[...] = {  /+ 430069: 0x... +/` binds name (the comment opens the initialiser list) */
            int e = (int)strlen(body);
            while (e > 0 && isspace((unsigned char)body[e - 1])) e--;
            if (e > 0 && body[e - 1] == '{') {
                e--;
                while (e > 0 && isspace((unsigned char)body[e - 1])) e--;
                if (e > 0 && body[e - 1] == '=') { body[e - 1] = 0; init_open = 1; }
            }
        }
        cut = -1;
        for (bi = (int)strlen(body) - 1; bi >= 0; bi--)
            if (body[bi] == ';' || body[bi] == '{' || body[bi] == '}' || body[bi] == '#') { cut = bi; break; }
        if (cut >= 0 && body[cut] == '#')       /* a preprocessor line ends at its newline */
            while (body[cut + 1] && body[cut + 1] != '\n') cut++;
        {
            char *head = body + (cut + 1);
            char saved = 0;
            int head_had_semi = (bl && win[bl - 1] == 0 && body == win) || init_open;
            /* If we stripped a trailing semicolon, put it back on the tail only. */
            (void)saved;
            if (head_had_semi) {
                size_t hl = strlen(head);
                char *tmp = malloc(hl + 2);
                if (!tmp) cc_raise("out of memory");
                memcpy(tmp, head, hl);
                tmp[hl] = ';';
                tmp[hl + 1] = 0;
                f_ok = match_func(tmp, nm, (int)sizeof nm, &fs);
                v_ok = match_var(tmp, kind_name, (int)sizeof kind_name, &vs);
                if (f_ok && (!v_ok || fs >= vs))
                    sym = sym_symbol("fn", hexa);
                else if (v_ok) {
                    memcpy(nm, kind_name, sizeof nm);
                    sym = sym_symbol("var", hexa);
                    f_ok = 0;
                } else {
                    cc_raise("BindError: %s: address comment follows no declarator near '%.80s'",
                             where ? where : "", tmp);
                    free(tmp);
                    free(win);
                    return;
                }
                bind_one(nm, sym);
                free(tmp);
            } else {
                f_ok = match_func(head, nm, (int)sizeof nm, &fs);
                v_ok = match_var(head, kind_name, (int)sizeof kind_name, &vs);
                if (f_ok && (!v_ok || fs >= vs))
                    sym = sym_symbol("fn", hexa);
                else if (v_ok) {
                    memcpy(nm, kind_name, sizeof nm);
                    sym = sym_symbol("var", hexa);
                } else {
                    cc_raise("BindError: %s: address comment follows no declarator near '%.80s'",
                             where ? where : "", head);
                    free(win);
                    return;
                }
                bind_one(nm, sym);
            }
        }
        free(win);
        p += 2;
    }
}

static int hex_span(const char *s, int *n) {
    int i = 0;
    while (isxdigit((unsigned char)s[i]) && i < 6) {
        if (s[i] >= 'a' && s[i] <= 'f') break;
        i++;
    }
    *n = i;
    return i >= 4 && i <= 5;
}

static void scan_asm_text(const char *text) {
    const char *p = text;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        char line[512];
        if (len >= sizeof line) len = sizeof line - 1;
        memcpy(line, p, len);
        line[len] = 0;
        while (len && (line[len - 1] == '\r' || line[len - 1] == ' ' || line[len - 1] == '\t'))
            line[--len] = 0;
        if (isalpha((unsigned char)line[0]) || line[0] == '_') {
            int i = 0, hn = 0;
            while (isalnum((unsigned char)line[i]) || line[i] == '_') i++;
            if (line[i] == ':') {
                const char *c = strstr(line + i, "430069:");
                if (!c) c = strstr(line + i, "430037:");
                if (c && c > line && *(c - 1) != 'x') {
                    const char *h = c + 7;
                    while (*h == ' ' || *h == '\t') h++;
                    if (strncmp(h, "0x", 2) == 0 && hex_span(h + 2, &hn)) {
                        char hexa[8], name[128];
                        memcpy(hexa, h + 2, (size_t)hn);
                        hexa[hn] = 0;
                        if (i < (int)sizeof name) {
                            memcpy(name, line, (size_t)i);
                            name[i] = 0;
                            bind_one(name, sym_symbol("fn", hexa));
                        }
                    }
                }
            }
        }
        if (!nl) break;
        p = nl + 1;
    }
}

static int ends(const char *s, const char *suf) {
    size_t n = strlen(s), m = strlen(suf);
    return n >= m && strcmp(s + n - m, suf) == 0;
}

static int name_cmp(const void *a, const void *b);

static void scan_one(const char *path) {
    char *text = read_whole(path);
    if (!text) return;
    if (ends(path, ".s")) scan_asm_text(text);
    else scan_c_text(text, path);
    free(text);
}

static void scan_dir_kind(const char *dir, const char *suf) {
    DIR *d = opendir(dir);
    struct dirent *de;
    char **names = NULL;
    int n = 0, cap = 0, i;
    if (!d) return;
    while ((de = readdir(d)) != NULL) {
        if (!ends(de->d_name, suf)) continue;
        if (n == cap) {
            cap = cap ? cap * 2 : 16;
            names = realloc(names, (size_t)cap * sizeof(char *));
        }
        names[n++] = strdup(de->d_name);
    }
    closedir(d);
    if (n > 1) qsort(names, (size_t)n, sizeof(char *), name_cmp);
    for (i = 0; i < n; i++) {
        char path[1024];
        snprintf(path, sizeof path, "%s/%s", dir, names[i]);
        scan_one(path);
        free(names[i]);
    }
    free(names);
}

/* The source tree: src/ms43 (the program) and its boot/ subdirectory (the boot sector).  A file in either one sees
   the declarations and source-name bindings of both, so the root of a directory is its parent when it is boot/. */
void sym_root_of(const char *dir, char *root, size_t cap) {
    size_t n = strlen(dir);
    snprintf(root, cap, "%s", dir);
    if (n >= 5 && strcmp(dir + n - 5, "/boot") == 0 && n - 5 < cap) root[n - 5] = 0;
    else if (strcmp(dir, "boot") == 0) snprintf(root, cap, ".");
}

void sym_load_dir(const char *dir) {
    char root[1024], sub[1100];
    sym_reset();
    sym_root_of(dir, root, sizeof root);
    scan_dir_kind(root, ".c");
    scan_dir_kind(root, ".h");
    snprintf(sub, sizeof sub, "%s/asm", root);
    scan_dir_kind(sub, ".s");
    snprintf(sub, sizeof sub, "%s/boot", root);
    scan_dir_kind(sub, ".c");
    scan_dir_kind(sub, ".h");
    snprintf(sub, sizeof sub, "%s/boot/asm", root);
    scan_dir_kind(sub, ".s");
}

/* The number of source names bound to one symbol (two names for one address are a deliberate overlay). */
int sym_bind_count(const char *sym) {
    int i, n = 0;
    if (!binds_ready) return 0;
    for (i = 0; i < binds.n; i++)
        if (binds.vals[i] && strcmp((const char *)binds.vals[i], sym) == 0) n++;
    return n;
}

const char *sym_lookup(const char *name) {
    void *v;
    if (!binds_ready) return NULL;
    v = map_get(&binds, name);
    return v ? v : NULL;
}

static int name_cmp_fwd(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

/* Every source-name binding of the loaded directory, one "<name> <symbol>" line each, sorted by name. */
void sym_print_binds(FILE *out) {
    int i;
    char **keys;
    if (!binds_ready) return;
    keys = malloc(sizeof *keys * (size_t)(binds.n ? binds.n : 1));
    if (!keys) cc_raise("out of memory");
    for (i = 0; i < binds.n; i++) keys[i] = binds.keys[i];
    qsort(keys, (size_t)binds.n, sizeof *keys, name_cmp_fwd);
    for (i = 0; i < binds.n; i++) fprintf(out, "%s %s\n", keys[i], (char *)map_get(&binds, keys[i]));
    free(keys);
}

static int name_cmp(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

/* The -include file of this process: written once per binding set, removed at exit. */
static char bind_path[512];
static unsigned bind_hash;
static int bind_have;

static void bind_cleanup(void) {
    if (bind_have) unlink(bind_path);
}

/* Path of a cpp -include file: `#define name symbol` for every binding, sorted.
   The file is private to this process (mkstemp in $TMPDIR, default /tmp), so concurrent
   runs and stale files from other runs never mix. */
char *sym_cpp_include(void) {
    char **names, *text;
    size_t cap = 64, len = 0;
    unsigned hash = 5381;
    int i, n, fd;
    static int registered;
    const char *tmpdir;
    if (!binds_ready) sym_reset();
    n = binds.n;
    names = n ? malloc((size_t)n * sizeof(char *)) : NULL;
    if (n && !names) cc_raise("out of memory");
    for (i = 0; i < n; i++) names[i] = binds.keys[i];
    if (n > 1) qsort(names, (size_t)n, sizeof(char *), name_cmp);
    text = malloc(cap);
    if (!text) cc_raise("out of memory");
    text[0] = 0;
    for (i = 0; i < n; i++) {
        const char *sym;
        char line[256];
        int k;
        size_t m;
        sym = map_get(&binds, names[i]);
        if (!sym) continue;
        snprintf(line, sizeof line, "#define %s %s\n", names[i], sym);
        m = strlen(line);
        if (len + m + 1 > cap) {
            cap = (len + m + 64) * 2;
            text = realloc(text, cap);
            if (!text) cc_raise("out of memory");
        }
        memcpy(text + len, line, m + 1);
        len += m;
        for (k = 0; line[k]; k++) hash = ((hash << 5) + hash) + (unsigned char)line[k];
    }
    free(names);
    if (bind_have && hash == bind_hash) {
        free(text);
        return cc_strdup(bind_path);
    }
    if (bind_have) {
        unlink(bind_path);
        bind_have = 0;
    }
    tmpdir = getenv("TMPDIR");
    if (!tmpdir || !*tmpdir) tmpdir = "/tmp";
    snprintf(bind_path, sizeof bind_path, "%s/c166ccbind_XXXXXX", tmpdir);
    fd = mkstemp(bind_path);
    if (fd < 0) { free(text); cc_raise("cannot create %s", bind_path); }
    bind_have = 1;
    bind_hash = hash;
    if (!registered) {
        atexit(bind_cleanup);
        registered = 1;
    }
    if (len && write(fd, text, len) != (ssize_t)len) {
        close(fd);
        free(text);
        cc_raise("cannot write %s", bind_path);
    }
    close(fd);
    free(text);
    return cc_strdup(bind_path);
}

char *sym_pragma_text(const char *text) {
    const char *p = text;
    char *out = cc_alloc(strlen(text) + 1);
    size_t o = 0;
    /* reallocate as we expand replacements */
    size_t cap = strlen(text) + 64;
    out = malloc(cap); /* replaced below: must be arena. use a grow helper */
    if (!out) cc_raise("out of memory");
    out[0] = 0;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        int pragma = 0;
        size_t i = 0;
        while (i < len && (p[i] == ' ' || p[i] == '\t')) i++;
        if (i < len && p[i] == '#') {
            i++;
            while (i < len && (p[i] == ' ' || p[i] == '\t')) i++;
            if (i + 6 <= len && strncmp(p + i, "pragma", 6) == 0 &&
                (i + 6 == len || p[i + 6] == ' ' || p[i + 6] == '\t'))
                pragma = 1;
        }
        if (pragma) {
            size_t k = 0;
            while (k < len) {
                if (isalpha((unsigned char)p[k]) || p[k] == '_') {
                    size_t b = k;
                    const char *rep;
                    char tmp[256];
                    while (k < len && (isalnum((unsigned char)p[k]) || p[k] == '_')) k++;
                    if (k - b < sizeof tmp) {
                        memcpy(tmp, p + b, k - b);
                        tmp[k - b] = 0;
                        rep = sym_lookup(tmp);
                        if (!rep) rep = tmp;
                    } else rep = NULL;
                    if (rep) {
                        size_t rn = strlen(rep);
                        if (o + rn + 2 > cap) {
                            cap = (o + rn + len + 64) * 2;
                            out = realloc(out, cap);
                            if (!out) cc_raise("out of memory");
                        }
                        memcpy(out + o, rep, rn);
                        o += rn;
                    }
                } else {
                    if (o + 2 > cap) { cap *= 2; out = realloc(out, cap); if (!out) cc_raise("out of memory"); }
                    out[o++] = p[k++];
                }
            }
        } else {
            if (o + len + 2 > cap) { cap = (o + len + 64) * 2; out = realloc(out, cap); if (!out) cc_raise("out of memory"); }
            memcpy(out + o, p, len);
            o += len;
        }
        if (nl) {
            if (o + 2 > cap) { cap *= 2; out = realloc(out, cap); }
            out[o++] = '\n';
            p = nl + 1;
        } else break;
    }
    out[o] = 0;
    {
        char *a = cc_strdup(out);
        free(out);
        return a;
    }
}
