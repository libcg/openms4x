#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include "asm.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Binding substitution, version conditionals, and operand translation for
   hand-written assembly. The caller frees the returned text. */

extern const char *sym_lookup(const char *name);

typedef struct {
    char *s;
    size_t n, cap;
} Buf;

static void buf_init(Buf *b) {
    b->cap = 128;
    b->n = 0;
    b->s = malloc(b->cap);
    if (!b->s) cc_raise("out of memory");
    b->s[0] = 0;
}

static void buf_need(Buf *b, size_t more) {
    if (b->n + more + 1 <= b->cap) return;
    while (b->n + more + 1 > b->cap) b->cap *= 2;
    b->s = realloc(b->s, b->cap);
    if (!b->s) cc_raise("out of memory");
}

static void buf_add(Buf *b, const char *p, size_t n) {
    buf_need(b, n);
    memcpy(b->s + b->n, p, n);
    b->n += n;
    b->s[b->n] = 0;
}

static void buf_str(Buf *b, const char *p) { buf_add(b, p, strlen(p)); }
static void buf_ch(Buf *b, char c) { buf_add(b, &c, 1); }

static int is_word(int c) { return isalnum((unsigned char)c) || c == '_'; }

static int hexval(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void repl_tokens(Buf *o, const char *code, size_t n) {
    size_t i = 0;
    while (i < n) {
        if ((isalpha((unsigned char)code[i]) || code[i] == '_') && (i == 0 || !is_word((unsigned char)code[i - 1]))) {
            size_t j = i + 1;
            char tmp[512];
            const char *rep;
            while (j < n && is_word((unsigned char)code[j])) j++;
            if (j - i < sizeof tmp) {
                memcpy(tmp, code + i, j - i);
                tmp[j - i] = 0;
                rep = sym_lookup(tmp);
                if (rep) {
                    buf_str(o, rep);
                    i = j;
                    continue;
                }
            }
            buf_add(o, code + i, j - i);
            i = j;
        } else buf_ch(o, code[i++]);
    }
}

/* A label whose trailing comment is an address binding. The comment is dropped;
   an earlier ";native" mark on the label is kept. */
static int label_binding(const char *s, size_t n, char *name, size_t ncap, char *nmark, size_t *nmark_n) {
    size_t i = 0, k = 0;
    const char *p, *ws;
    int hv, nd;
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r')) n--;
    if (!n || (!isalpha((unsigned char)s[0]) && s[0] != '_')) return 0;
    while (i < n && (isalnum((unsigned char)s[i]) || s[i] == '_')) {
        if (k + 1 >= ncap) return 0;
        name[k++] = s[i++];
    }
    name[k] = 0;
    if (i >= n || s[i] != ':') return 0;
    i++;
    *nmark_n = 0;
    ws = s + i;
    p = ws;
    while ((size_t)(p - s) < n && (*p == ' ' || *p == '\t')) p++;
    if ((size_t)(p - s) + 7 <= n && strncmp(p, ";native", 7) == 0) {
        size_t mlen = (size_t)(p + 7 - ws);
        if (mlen >= 32) mlen = 31;
        memcpy(nmark, ws, mlen);
        nmark[mlen] = 0;
        *nmark_n = mlen;
        p += 7;
    }
    while ((size_t)(p - s) < n && (*p == ' ' || *p == '\t')) p++;
    if ((size_t)(p - s) >= n || *p != ';') return 0;
    p++;
    while ((size_t)(p - s) < n && (*p == ' ' || *p == '\t')) p++;
    if ((size_t)(p - s) + 7 > n) return 0;
    if (strncmp(p, "430069:", 7) != 0 && strncmp(p, "430066:", 7) != 0 && strncmp(p, "430064:", 7) != 0 && strncmp(p, "430056:", 7) != 0 && strncmp(p, "430055:", 7) != 0 && strncmp(p, "430070:", 7) != 0 && strncmp(p, "430037:", 7) != 0) return 0;
    p += 7;
    while ((size_t)(p - s) < n && (*p == ' ' || *p == '\t')) p++;
    if ((size_t)(p - s) + 2 > n || p[0] != '0' || p[1] != 'x') return 0;
    p += 2;
    nd = 0;
    while ((size_t)(p - s) < n && (hv = hexval((unsigned char)*p)) >= 0 && hv < 16 && *p <= 'F' && nd < 6) {
        if (*p >= 'a') break;
        p++;
        nd++;
    }
    if (nd < 4 || nd > 5) return 0;
    if ((size_t)(p - s) < n && is_word((unsigned char)*p)) return 0;
    return 1;
}

char *cc_asm_text(const char *text) {
    Buf o;
    const char *p = text ? text : "";
    buf_init(&o);
    while (*p || p == text) {
        const char *nl = strchr(p, '\n');
        size_t n = nl ? (size_t)(nl - p) : strlen(p);
        char name[256], nmark[32];
        size_t nmark_n = 0;
        const char *semi, *rep;
        size_t code_n;
        int last = !nl && !*p && p != text;
        if (last) break;
        if (label_binding(p, n, name, sizeof name, nmark, &nmark_n)) {
            rep = sym_lookup(name);
            buf_str(&o, rep ? rep : name);
            buf_ch(&o, ':');
            if (nmark_n) buf_add(&o, nmark, nmark_n);
        } else {
            semi = memchr(p, ';', n);
            code_n = semi ? (size_t)(semi - p) : n;
            repl_tokens(&o, p, code_n);
            if (semi) buf_add(&o, semi, n - code_n);
        }
        if (!nl) break;
        buf_ch(&o, '\n');
        p = nl + 1;
        if (!*p) break;
    }
    return o.s;
}

typedef struct { int now, any, nat; } Frame;

static int cond_sw(const char *s, int ver, int *nat) {
    int op_eq, num = 0;
    const char *p = s;
    if (*p != '#') return 0;
    p++;
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "elif", 4) == 0) p += 4;
    else if (strncmp(p, "if", 2) == 0) p += 2;
    else return 0;
    if (*p != ' ' && *p != '\t') return 0;
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "SW_VERSION", 10) != 0) return 0;
    p += 10;
    while (*p == ' ' || *p == '\t') p++;
    if (p[0] == '=' && p[1] == '=') { op_eq = 1; p += 2; }
    else if (p[0] == '!' && p[1] == '=') { op_eq = 0; p += 2; }
    else return 0;
    while (*p == ' ' || *p == '\t') p++;
    if (!isdigit((unsigned char)*p)) return 0;
    {
        char *end = NULL;
        num = (int)strtol(p, &end, 0);
        if (!end || end == p) return 0;
        p = end;
    }
    while (*p == ' ' || *p == '\t') p++;
    if (*p) return 0;
    *nat = op_eq && num != 430069;
    return (ver == num) == op_eq ? 1 : 2; /* 1 taken, 2 not taken; 0 is not a conditional */
}

static int dir_simple(const char *s, const char *word) {
    const char *p = s;
    size_t n;
    if (*p != '#') return 0;
    p++;
    while (*p == ' ' || *p == '\t') p++;
    n = strlen(word);
    if (strncmp(p, word, n) != 0) return 0;
    p += n;
    while (*p == ' ' || *p == '\t') p++;
    return *p == 0;
}

static int all_taken(Frame *st, int sp) {
    int i;
    for (i = 0; i < sp; i++) if (!st[i].now) return 0;
    return 1;
}

static int any_native(Frame *st, int sp) {
    int i;
    for (i = 0; i < sp; i++) if (st[i].nat) return 1;
    return 0;
}

static void strip_span(const char *s, size_t n, const char **b, size_t *bn) {
    while (n && (*s == ' ' || *s == '\t')) { s++; n--; }
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r')) n--;
    *b = s;
    *bn = n;
}

static int native_label(const char *s, size_t n) {
    int i;
    if (n < 8 || s[0] != 'f' || s[1] != '_') return 0;
    for (i = 0; i < 5; i++) {
        int h = hexval((unsigned char)s[2 + i]);
        if (h < 0 || s[2 + i] >= 'a') return 0;
    }
    if (s[7] != ':') return 0;
    for (i = 8; i < (int)n; i++)
        if (s[i] != ' ' && s[i] != '\t') return 0;
    return 1;
}

char *cc_asm_preprocess(const char *text, int ver) {
    Buf o;
    Frame st[64];
    int sp = 0, any = 0;
    const char *p = text ? text : "";
    buf_init(&o);
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t n = nl ? (size_t)(nl - p) : strlen(p);
        const char *b;
        size_t bn;
        char line[1024];
        int nat = 0, cond;
        if (n && p[n - 1] == '\r') n--;
        strip_span(p, n, &b, &bn);
        if (bn >= sizeof line) bn = sizeof line - 1;
        memcpy(line, b, bn);
        line[bn] = 0;
        cond = cond_sw(line, ver, &nat);
        if (cond) {
            int is_elif = 0;
            const char *q = line + 1;
            while (*q == ' ' || *q == '\t') q++;
            is_elif = strncmp(q, "elif", 4) == 0;
            if (!is_elif) {
                if (sp == 64) cc_raise("too many asm conditionals");
                st[sp].now = cond == 1;
                st[sp].any = cond == 1;
                st[sp].nat = nat;
                sp++;
            } else {
                if (!sp) cc_raise("unbalanced asm conditional");
                st[sp - 1].now = cond == 1 && !st[sp - 1].any;
                st[sp - 1].any |= cond == 1;
                st[sp - 1].nat = nat;
            }
        } else if (dir_simple(line, "else")) {
            if (!sp) cc_raise("unbalanced asm conditional");
            st[sp - 1].now = !st[sp - 1].any;
            st[sp - 1].any = 1;
            st[sp - 1].nat = 0;
        } else if (dir_simple(line, "endif")) {
            if (!sp) cc_raise("unbalanced asm conditional");
            sp--;
        } else if (all_taken(st, sp)) {
            if (any) buf_ch(&o, '\n');
            if (any_native(st, sp) && native_label(b, bn)) {
                buf_add(&o, b, bn);
                buf_str(&o, "  ;native");
            } else buf_add(&o, p, n);
            any = 1;
        }
        if (!nl) break;
        p = nl + 1;
    }
    if (sp) cc_raise("unterminated #if in asm source");
    return o.s;
}

static int parse_hex(const char **pp, int *out) {
    const char *p = *pp;
    int v = 0, nd = 0, h;
    if (p[0] != '0' || (p[1] != 'x' && p[1] != 'X')) return 0;
    p += 2;
    while ((h = hexval((unsigned char)*p)) >= 0) {
        v = (v << 4) | h;
        nd++;
        p++;
        if (nd > 8) return 0;
    }
    if (!nd) return 0;
    *out = v;
    *pp = p;
    return 1;
}

static int far_prefix(const char *t, const char **end) {
    const char *p = t;
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "calls", 5) == 0) p += 5;
    else if (strncmp(p, "jmps", 4) == 0) p += 4;
    else return 0;
    if (*p != ' ' && *p != '\t') return 0;
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "cc_", 3) == 0) {
        p += 3;
        if (!is_word((unsigned char)*p) && !isdigit((unsigned char)*p)) {
            /* cc_ must have a word. \w includes digits. empty cc_ fails. */
        }
        if (!(isalnum((unsigned char)*p) || *p == '_')) return 0;
        while (isalnum((unsigned char)*p) || *p == '_') p++;
        if (*p != ',') return 0;
        p++;
        while (*p == ' ' || *p == '\t') p++;
    }
    *end = p;
    return 1;
}

static void far_rewrite(const char *t, Buf *o, int *did) {
    const char *pref;
    const char *p;
    int seg, off, f, mapped, ph, sg, of;
    *did = 0;
    if (!far_prefix(t, &pref)) return;
    p = pref;
    if (!parse_hex(&p, &seg) || *p != ':') return;
    p++;
    if (!parse_hex(&p, &off)) return;
    f = ((seg << 16) | (off & 0xFFFF)) - (seg >= 8 ? 0x80000 : 0);
    mapped = cc_vmap_code(f, "asm");
    ph = mapped < 0x10000 ? mapped : mapped + 0x80000;
    sg = (ph >> 16) & 0xFF;
    of = ph & 0xFFFF;
    buf_add(o, t, (size_t)(pref - t));
    {
        char addr[32];
        snprintf(addr, sizeof addr, "0x%02X:0x%04X", sg, of);
        buf_str(o, addr);
    }
    buf_str(o, p);
    *did = 1;
}

static int extp_window(const char *t, int *page, int *left) {
    const char *p = t;
    int pg, n = 0;
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "extp", 4) != 0) return 0;
    p += 4;
    if (*p != ' ' && *p != '\t') return 0;
    while (*p == ' ' || *p == '\t') p++;
    if (*p != '#') return 0;
    p++;
    if (!parse_hex(&p, &pg)) return 0;
    if (*p != ',') return 0;
    p++;
    while (*p == ' ' || *p == '\t') p++;
    if (*p != '#') return 0;
    p++;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) n = n * 10 + (*p++ - '0');
    *page = pg;
    *left = n;
    return 1;
}

static int mem_op(const char *s, size_t n, size_t i, size_t *pref, int *a16, size_t *tot) {
    size_t p, h;
    int v = 0, nd = 0, hv;
    if (i >= n || s[i] != '[') return 0;
    p = i + 1;
    if (p < n && s[p] == 'r' && p + 1 < n && isdigit((unsigned char)s[p + 1])) {
        size_t q = p + 1;
        while (q < n && isdigit((unsigned char)s[q])) q++;
        if (q + 1 < n && s[q] == '+' && s[q + 1] == '#') p = q + 2;
    }
    if (p + 3 > n || s[p] != '0' || (s[p + 1] != 'x' && s[p + 1] != 'X')) return 0;
    h = p + 2;
    while (h < n && nd < 5 && (hv = hexval((unsigned char)s[h])) >= 0) {
        if (nd < 4) v = (v << 4) | hv;
        nd++;
        h++;
        if (nd == 5) return 0;
    }
    if (nd < 3 || h >= n || s[h] != ']') return 0;
    *pref = p - i;
    *a16 = v;
    *tot = (h + 1) - i;
    return 1;
}

static int phys_near(int a16) {
    int page = DPP[(a16 >> 14) & 3];
    int ph = (page << 14) | (a16 & 0x3FFF);
    int oph = ph, obit = 0, m;
    cc_vmap_data(ph, 0, 0, "asm", &oph, &obit);
    m = oph;
    if ((m >> 14) != page)
        cc_raise("NoCounterpart: asm operand %04X moved to another DPP page", a16 & 0xFFFF);
    return (a16 & 0xC000) | (m & 0x3FFF);
}

static void sub_mem(const char *t, int pg_on, int page, Buf *o, int *changed, int *first_a, int *have_first) {
    size_t i = 0, n = strlen(t);
    *changed = 0;
    *have_first = 0;
    while (i < n) {
        size_t pref = 0, tot = 0;
        int a16 = 0;
        if (mem_op(t, n, i, &pref, &a16, &tot)) {
            if (!*have_first) { *first_a = a16; *have_first = 1; }
            if (a16 < 0x100) {
                buf_add(o, t + i, tot);
            } else {
                int shown;
                char rep[32];
                if (pg_on) {
                    int oph = 0, obit = 0;
                    cc_vmap_data((page << 14) | (a16 & 0x3FFF), 0, 0, "asm", &oph, &obit);
                    shown = oph & 0x3FFF;
                } else shown = phys_near(a16);
                buf_add(o, t + i, pref);
                snprintf(rep, sizeof rep, "0x%04X]", shown & 0xFFFF);
                buf_str(o, rep);
                *changed = 1;
            }
            i += tot;
        } else buf_ch(o, t[i++]);
    }
}

static void rewrite_extp_page(char **lines, int n, int ph) {
    int i;
    char neu[16];
    snprintf(neu, sizeof neu, "#0x%03X", (ph >> 14) & 0xFFFFFF);
    for (i = n - 1; i >= 0; i--) {
        const char *p = lines[i];
        char *hit, *out;
        size_t pre, oldn, rest;
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, "extp", 4) != 0 || (p[4] != ' ' && p[4] != '\t')) continue;
        hit = strstr(lines[i], "#0x");
        if (!hit) hit = strstr(lines[i], "#0X");
        if (!hit) break;
        pre = (size_t)(hit - lines[i]);
        {
            const char *q = hit + 1;
            int dummy = 0;
            if (!parse_hex(&q, &dummy)) break;
            oldn = (size_t)(q - lines[i]);
            rest = strlen(q);
        }
        out = malloc(pre + strlen(neu) + rest + 1);
        if (!out) cc_raise("out of memory");
        memcpy(out, lines[i], pre);
        memcpy(out + pre, neu, strlen(neu));
        memcpy(out + pre + strlen(neu), lines[i] + oldn, rest + 1);
        free(lines[i]);
        lines[i] = out;
        break;
    }
}

static int starts_insn(const char *t) {
    const char *p = t;
    while (*p == ' ' || *p == '\t') p++;
    return *p >= 'a' && *p <= 'z';
}

char *cc_asm_translate(const char *text) {
    const char *p = text ? text : "";
    char **lines = NULL;
    int n = 0, cap = 0;
    int page = 0, left = 0, any = 0;
    Buf o;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t ln = nl ? (size_t)(nl - p) : strlen(p);
        char *raw, *cur;
        Buf one;
        int did = 0, changed = 0, first_a = 0, have_first = 0, pg, lf;
        if (ln && p[ln - 1] == '\r') ln--;
        raw = malloc(ln + 1);
        if (!raw) cc_raise("out of memory");
        memcpy(raw, p, ln);
        raw[ln] = 0;
        buf_init(&one);
        far_rewrite(raw, &one, &did);
        cur = did ? one.s : raw;
        if (!did) { free(one.s); one.s = NULL; }
        if (extp_window(cur, &pg, &lf)) {
            page = pg;
            left = lf;
            if (n == cap) {
                cap = cap ? cap * 2 : 32;
                lines = realloc(lines, (size_t)cap * sizeof(char *));
                if (!lines) cc_raise("out of memory");
            }
            lines[n++] = strdup(cur);
            if (did) free(cur);
            free(raw);
        } else {
            Buf mem;
            buf_init(&mem);
            sub_mem(cur, left > 0, page, &mem, &changed, &first_a, &have_first);
            if (left && changed && have_first) {
                int oph = 0, obit = 0;
                cc_vmap_data((page << 14) | (first_a & 0x3FFF), 0, 0, "asm", &oph, &obit);
                rewrite_extp_page(lines, n, oph);
            }
            if (left && starts_insn(mem.s)) left--;
            if (n == cap) {
                cap = cap ? cap * 2 : 32;
                lines = realloc(lines, (size_t)cap * sizeof(char *));
                if (!lines) cc_raise("out of memory");
            }
            lines[n++] = mem.s;
            if (did) free(cur);
            free(raw);
        }
        if (!nl) break;
        p = nl + 1;
    }
    buf_init(&o);
    {
        int i;
        for (i = 0; i < n; i++) {
            if (any) buf_ch(&o, '\n');
            buf_str(&o, lines[i]);
            free(lines[i]);
            any = 1;
        }
    }
    free(lines);
    return o.s;
}

/* Symbolic references of hand-written assembly, resolved for the address org the unit is assembled at (after
   cc_asm_translate, so the values are this SW_VERSION's):
     .swtab d_XXXXX ... .endswtab   a jump table; between them `.dw LABEL[, LABEL...]` lines name its words, labels of
                                    this unit. XXXXX is the table's 430069 address (other versions: through the data
                                    map of its 0x80000 mirror). The block becomes the compiler's switch-table records
                                    ("; SWTAB <addr> <index> <label>"): the linker places the table (`jumptables FUNC`)
                                    and fills each word with the segment offset of its label.
     #d_XXXXX                       a table this unit defines: its near (DPP window) address, a flash operand the
                                    linker relocates like any other.
     #LABEL                         a label of this file: its segment offset (the operand of a jmpi through a register).
                                    The line gets the comment "; IMMCODE LABEL ADDR" (ADDR: the label's address, whose
                                    segment may differ from the line's) so the linker relocates it.
   The caller frees the returned text. */
typedef struct { char name[16]; int addr; } SwTab;

static int ident_at(const char *s, size_t i, size_t n, size_t *end) {
    size_t j = i;
    if (j >= n || !(isalpha((unsigned char)s[j]) || s[j] == '_')) return 0;
    while (j < n && is_word((unsigned char)s[j])) j++;
    *end = j;
    return 1;
}

static int line_label(const char *l, char *name, size_t cap) {
    const char *p = l, *q;
    size_t k;
    while (*p == ' ' || *p == '\t') p++;
    if (!(isalpha((unsigned char)*p) || *p == '_')) return 0;
    q = p;
    while (is_word((unsigned char)*q)) q++;
    if (*q != ':') return 0;
    k = (size_t)(q - p);
    if (k + 1 > cap) return 0;
    memcpy(name, p, k);
    name[k] = 0;
    q++;
    while (*q == ' ' || *q == '\t') q++;
    return *q == 0 || *q == ';';
}

static const char *dir_word(const char *l, const char *w) {
    const char *p = l;
    size_t n = strlen(w);
    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, w, n) != 0) return NULL;
    p += n;
    if (*p && *p != ' ' && *p != '\t' && *p != ';') return NULL;
    while (*p == ' ' || *p == '\t') p++;
    return p;
}

/* Labels of the units of the current file (cc_asm_file_labels), for `#LABEL` operands that name a label of another
   unit of the same file. A first pass over the file (cc_asm_collect set) assembles every unit with such operands
   still unknown read as #0x0000 (a `#imm16` operand has one size whatever its value) to learn all labels; the
   second pass assembles with them. */
int cc_asm_collect;
static char (*flab)[128];
static int *fpc, nflab, capflab;
void cc_asm_file_labels(char **names, const int *pcs, int n) {
    int i;
    if (n < 0) { nflab = 0; return; }
    for (i = 0; i < n; i++) {
        if (nflab == capflab) {
            capflab = capflab ? capflab * 2 : 256;
            flab = realloc(flab, (size_t)capflab * sizeof *flab);
            fpc = realloc(fpc, (size_t)capflab * sizeof *fpc);
            if (!flab || !fpc) cc_raise("out of memory");
        }
        snprintf(flab[nflab], sizeof flab[0], "%s", names[i]);
        fpc[nflab++] = pcs[i];
    }
}
static int file_label(const char *nm) {
    int i;
    for (i = 0; i < nflab; i++) if (!strcmp(flab[i], nm)) return fpc[i];
    return -1;
}
/* A data name with a 430069 address suffix (d_6E872, x_E46A, i_FB96, v_40876, or a source name already replaced by
   its symbol): its near (DPP-window) address in this version, 430037 through the data map. -1 if not such a name. */
static int ext_mode;   /* 1: the line is in the range of an `extp`/`extpr`; 2: it is that `extp`/`extpr` line.
                          In the range only memory operands ([NAME], [rN+#NAME]) take the page offset: EXTP
                          does not change an immediate (`scxt CP, #i_FDCA` stays the near address). */
static int addr_name(const char *nm) {
    int ph = 0, bit = 0, hb = 0;
    cc_phys_of_name(nm, &ph, &bit, &hb);
    if (hb != 0) return -1;
    if (ext_mode == 1) return ph & 0x3FFF;      /* under EXTP: the offset in the 16 KB page */
    if (ext_mode == 2) return ph >> 14;         /* `extp #NAME, #n`: the page */
    return cc_near_addr(ph) & 0xFFFF;
}
/* The EXTP state of a line: sets ext_mode for it and counts the instructions an `extp`/`extpr` covers. */
static void ext_track(const char *s, size_t sn, int *left) {
    size_t k = 0, m;
    while (k < sn && (s[k] == ' ' || s[k] == '\t')) k++;
    if (k == sn || s[k] == '.' || s[k] == ';') { ext_mode = 0; return; }   /* no instruction */
    m = k;
    while (k < sn && isalpha((unsigned char)s[k])) k++;
    if ((k - m == 4 && !strncmp(s + m, "extp", 4)) || (k - m == 5 && !strncmp(s + m, "extpr", 5))) {
        const char *h = NULL;
        size_t q;
        for (q = k; q < sn; q++) if (s[q] == '#') h = s + q;      /* the last operand: #n */
        ext_mode = 2;
        *left = h ? (int)strtol(h + 1, NULL, 0) : 0;
        return;
    }
    ext_mode = *left > 0 ? 1 : 0;
    if (*left > 0) (*left)--;
}
/* `calls NAME` / `jmps NAME`: the seg:off operand of a function (f_XXXXX: its address in this version, 430037
   through the code map, as a compiled call gets it) or of a label of the file. A label of this unit is filled in
   after the layout (mark 3, placeholder 0x00:0x0000, a far operand has one size); in the first pass of a file an
   unknown lowercase name reads as the placeholder. Program addresses (>= 0x10000) take the 0x80000 mirror, as the
   compiler's far calls do. Returns 1 when the line was rewritten. */
static void far_of(int pc, int *seg, int *o16) {
    int ph = pc < 0x10000 ? pc : pc + 0x80000;
    *seg = ph >> 16;
    *o16 = ph & 0xFFFF;
}
static int far_name(const char *s, size_t sn, int i, char (*labs)[128], int nlab, int *mark, char (*mlab)[128], char **out) {
    size_t k0 = 0, m0, a0, a1, t;
    char nm[128];
    int k, seg = 0, o16 = 0, pc;
    while (k0 < sn && (s[k0] == ' ' || s[k0] == '\t')) k0++;
    m0 = k0;
    while (k0 < sn && isalpha((unsigned char)s[k0])) k0++;
    if (!((k0 - m0 == 5 && !strncmp(s + m0, "calls", 5)) || (k0 - m0 == 4 && !strncmp(s + m0, "jmps", 4)))) return 0;
    a0 = k0;
    while (a0 < sn && (s[a0] == ' ' || s[a0] == '\t')) a0++;
    if (a0 == k0 || !ident_at(s, a0, sn, &a1) || a1 - a0 >= sizeof nm) return 0;
    for (t = a1; t < sn && (s[t] == ' ' || s[t] == '\t');) t++;
    if (t != sn) return 0;
    memcpy(nm, s + a0, a1 - a0);
    nm[a1 - a0] = 0;
    for (k = 0; k < nlab; k++) if (!strcmp(labs[k], nm)) break;
    if (k < nlab) {
        mark[i] = 3;
        snprintf(mlab[i], 128, "%s", nm);
    } else if ((pc = file_label(nm)) >= 0) {
        far_of(pc, &seg, &o16);
    } else if (cc_asm_collect && islower((unsigned char)nm[0]) && strncmp(nm, "f_", 2) && strncmp(nm, "f37_", 4) && strncmp(nm, "f55_", 4) && strncmp(nm, "f56_", 4) && strncmp(nm, "f64_", 4) && strncmp(nm, "f66_", 4) && strncmp(nm, "f70_", 4)) {
        /* first pass: a label of a later unit */
    } else {
        int oo = 0;
        cc_func_load(nm, &oo, &seg, &o16);
    }
    {
        char *neu = strdup(cc_strf("%.*s0x%02X:0x%04X%s", (int)a0, s, seg, o16, s + a1));
        free(out[i]);
        out[i] = neu;
    }
    return 1;
}

/* The bitword operand of bfldl/bfldh (the first operand of the line) written as a RAM word name
   (i_FDDE): its address in this version, or -1. Only bit-addressable RAM words 0xFD00-0xFDFF. */
static int bfld_word_name(const char *line, size_t at, const char *nm) {
    size_t k = 0, m;
    int ph = 0, bt = 0, hb = 0;
    while (line[k] == ' ' || line[k] == '\t') k++;
    m = k;
    while (isalpha((unsigned char)line[m])) m++;
    if (!((m - k == 5) && (!strncmp(line + k, "bfldl", 5) || !strncmp(line + k, "bfldh", 5)))) return -1;
    while (line[m] == ' ' || line[m] == '\t') m++;
    if (m != at) return -1;
    cc_phys_of_name(nm, &ph, &bt, &hb);
    if (hb != 0 || ph < 0xFD00 || ph > 0xFDFF) return -1;
    return ph;
}

/* A bit name (b_FD70_12): its bitword and bit in this version, or -1. */
static int bit_name(const char *nm, int *bit) {
    int ph = 0, hb = 0;
    cc_phys_of_name(nm, &ph, bit, &hb);
    return hb == 1 ? ph : -1;
}
char *cc_asm_symbols(const char *text, int org) {
    char **L = NULL, **out = NULL;
    int n = 0, cap = 0, no = 0, i, k, ntab = 0, nlab = 0;
    SwTab tab[32];
    char (*labs)[128] = NULL;
    int *mark = NULL, ext_left = 0;
    char (*mlab)[128] = NULL;
    const char *p = text ? text : "";
    Buf o;
    int any = 0, in_tab = -1, idx = 0;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t ln = nl ? (size_t)(nl - p) : strlen(p);
        if (n == cap) { cap = cap ? cap * 2 : 64; L = realloc(L, (size_t)cap * sizeof *L); if (!L) cc_raise("out of memory"); }
        L[n] = malloc(ln + 1);
        if (!L[n]) cc_raise("out of memory");
        memcpy(L[n], p, ln);
        L[n][ln] = 0;
        n++;
        if (!nl) break;
        p = nl + 1;
    }
    out = calloc((size_t)n * 64 + 1, sizeof *out);
    labs = calloc((size_t)n + 1, sizeof *labs);
    if (!out || !labs) cc_raise("out of memory");
    for (i = 0; i < n; i++) if (line_label(L[i], labs[nlab], sizeof labs[0])) nlab++;
    /* pass 1: tables */
    for (i = 0; i < n; i++) {
        const char *a;
        char body[1024];
        char *semi;
        snprintf(body, sizeof body, "%s", L[i]);
        semi = strchr(body, ';');
        if (semi) *semi = 0;
        if ((a = dir_word(body, ".swtab")) != NULL) {
            int t69 = 0, oph = 0, obit = 0;
            const char *q = a;
            size_t e = 0;
            if (in_tab >= 0) cc_raise(".swtab inside .swtab");
            if (strncmp(q, "d_", 2) != 0 || !ident_at(q, 0, strlen(q), &e) || e != 7)
                cc_raise(".swtab needs a table name d_XXXXX (its 430069 address)");
            for (k = 2; k < 7; k++) {
                int h = hexval((unsigned char)q[k]);
                if (h < 0 || q[k] >= 'a') cc_raise(".swtab needs a table name d_XXXXX (its 430069 address)");
                t69 = (t69 << 4) | h;
            }
            if (ntab == 32) cc_raise("too many .swtab tables in one unit");
            memcpy(tab[ntab].name, q, 7);
            tab[ntab].name[7] = 0;
            cc_vmap_data(t69 + 0x80000, 0, 0, tab[ntab].name, &oph, &obit);
            tab[ntab].addr = oph - 0x80000;
            in_tab = ntab++;
            idx = 0;
            continue;
        }
        if (dir_word(body, ".endswtab")) {
            if (in_tab < 0) cc_raise(".endswtab without .swtab");
            in_tab = -1;
            continue;
        }
        if (in_tab >= 0) {
            const char *q = dir_word(body, ".dw");
            if (!q) {
                const char *r = body;
                while (*r == ' ' || *r == '\t') r++;
                if (!*r) continue;
                cc_raise("only .dw LABEL lines go inside .swtab");
            }
            while (*q) {
                char nm[128];
                size_t e = 0, ql = strlen(q);
                while (*q == ' ' || *q == '\t' || *q == ',') q++;
                if (!*q) break;
                ql = strlen(q);
                if (!ident_at(q, 0, ql, &e) || e >= sizeof nm) cc_raise(".swtab word must be a label: %s", q);
                memcpy(nm, q, e);
                nm[e] = 0;
                for (k = 0; k < nlab; k++) if (!strcmp(labs[k], nm)) break;
                if (k == nlab) cc_raise(".swtab %s: %s is not a label of this unit", tab[in_tab].name, nm);
                out[no++] = strdup(cc_strf("; SWTAB %05X %d %s", tab[in_tab].addr, idx++, nm));
                q += e;
            }
            continue;
        }
        out[no++] = strdup(L[i]);
    }
    if (in_tab >= 0) cc_raise(".swtab without .endswtab");
    /* pass 2: #NAME operands */
    mark = calloc((size_t)no + 1, sizeof *mark);
    mlab = calloc((size_t)no + 1, sizeof *mlab);
    if (!mark || !mlab) cc_raise("out of memory");
    ext_left = 0;
    for (i = 0; i < no; i++) {
        char *s = out[i];
        size_t sn, j = 0;
        Buf b;
        int changed = 0;
        const char *semi = strchr(s, ';');
        sn = semi ? (size_t)(semi - s) : strlen(s);
        {
            char nm[128];
            if (line_label(s, nm, sizeof nm)) continue;
        }
        ext_track(s, sn, &ext_left);
        if (far_name(s, sn, i, labs, nlab, mark, mlab, out)) continue;
        buf_init(&b);
        while (j < sn) {
            size_t e = 0;
            if ((s[j] == '#' || s[j] == '[') && ident_at(s, j + 1, sn, &e)) {
                char nm[128];
                size_t len = e - (j + 1);
                int hit = 0;
                if (len < sizeof nm) {
                    memcpy(nm, s + j + 1, len);
                    nm[len] = 0;
                    if (s[j] == '[') {
                        long sa = 0;
                        int dv = -1;
                        if (c166_sfr_addr(nm, &sa)) dv = (int)sa;        /* [T1]: an SFR or ESFR by name (long address) */
                        else dv = addr_name(nm);
                        if (dv >= 0) {
                            char v[16];
                            if (e + 1 < sn && s[e] == '+' && isdigit((unsigned char)s[e + 1])) {
                                /* [MDL+1]: a byte of a named word (the offset folds into the address) */
                                char *q;
                                long off = strtol(s + e + 1, &q, 0);
                                if ((size_t)(q - s) <= sn && *q == ']') { dv += (int)off; e = (size_t)(q - s); }
                            }
                            snprintf(v, sizeof v, "[0x%04X", dv);
                            buf_str(&b, v);
                            j = e;
                            changed = 1;
                            continue;
                        }
                        buf_ch(&b, s[j++]);
                        continue;
                    }
                    for (k = 0; k < ntab; k++)
                        if (!strcmp(tab[k].name, nm)) {
                            char v[16];
                            snprintf(v, sizeof v, "#0x%04X", cc_near_addr(tab[k].addr + 0x80000) & 0xFFFF);
                            buf_str(&b, v);
                            hit = 1;
                            break;
                        }
                    if (!hit)
                        for (k = 0; k < nlab; k++)
                            if (!strcmp(labs[k], nm)) {
                                if (mark[i]) cc_raise("two label operands in one line: %s", s);
                                buf_str(&b, "#0x0000");
                                mark[i] = 1;
                                snprintf(mlab[i], sizeof mlab[i], "%s", nm);
                                hit = 1;
                                break;
                            }
                    if (!hit && file_label(nm) >= 0) {
                        int pc = file_label(nm);
                        char v[64];
                        if (mark[i]) cc_raise("two label operands in one line: %s", s);
                        snprintf(v, sizeof v, "#0x%04X", (pc + (pc >= 0x10000 ? 0x80000 : 0)) & 0xFFFF);
                        buf_str(&b, v);
                        mark[i] = 2;                    /* value known: only the IMMCODE comment is added */
                        snprintf(mlab[i], sizeof mlab[i], "%s", nm);
                        hit = 1;
                    }
                    if (!hit && cc_asm_collect && islower((unsigned char)nm[0])) {
                        /* first pass: a label of a later unit, not known yet. Before the data names, since a label
                           with an address suffix (step_646B2) would read as one, and only the layout counts here. */
                        buf_str(&b, "#0x0000");
                        hit = 1;
                    }
                    if (!hit) {
                        int keep = ext_mode, inbr = 0, v0;
                        size_t q;
                        for (q = 0; q < j; q++) {
                            if (s[q] == '[') inbr = 1;
                            else if (s[q] == ']') inbr = 0;
                        }
                        if (ext_mode == 1 && !inbr) ext_mode = 0;   /* an immediate: EXTP does not apply */
                        v0 = addr_name(nm);
                        ext_mode = keep;
                        if (v0 >= 0) {
                            char v[16];
                            snprintf(v, sizeof v, "#0x%04X", v0);
                            buf_str(&b, v);
                            hit = 1;
                        }
                    }
                    if (!hit) {
                        long sa = 0;
                        if (c166_sfr_addr(nm, &sa)) {               /* #T1: an SFR's address as a value (a PEC pointer) */
                            char v[16];
                            snprintf(v, sizeof v, "#0x%04X", (int)sa & 0xFFFF);
                            buf_str(&b, v);
                            hit = 1;
                        }
                    }
                }
                if (hit) { j = e; changed = 1; continue; }
            }
            if ((isalpha((unsigned char)s[j]) || s[j] == '_') && (j == 0 || !is_word((unsigned char)s[j - 1])) &&
                s[j - (j > 0)] != '#' && ident_at(s, j, sn, &e)) {
                char nm[128];
                size_t len = e - j;
                int bw = -1, bt = 0;
                if (len < sizeof nm) {
                    memcpy(nm, s + j, len);
                    nm[len] = 0;
                    bw = bit_name(nm, &bt);                   /* b_FD70_12: a bit by name */
                }
                if (bw >= 0) {
                    char v[24];
                    snprintf(v, sizeof v, "0x%04X.%d", bw & 0xFFFF, bt);
                    buf_str(&b, v);
                    changed = 1;
                } else if (len < sizeof nm && (bw = bfld_word_name(s, j, nm)) >= 0) {
                    char v[16];
                    snprintf(v, sizeof v, "0x%04X", bw & 0xFFFF);   /* bfldh i_FDDE, ...: the bitword by name */
                    buf_str(&b, v);
                    changed = 1;
                } else buf_add(&b, s + j, len);
                j = e;
                continue;
            }
            buf_ch(&b, s[j++]);
        }
        if (changed) {
            if (semi && !mark[i]) buf_str(&b, semi);
            free(out[i]);
            out[i] = b.s;
        } else free(b.s);
    }
    ext_mode = 0;
    /* pass 3: label values (the placeholder has the 16-bit spelling, so the layout does not change) */
    for (i = 0; i < no; i++) if (mark[i]) break;
    if (i < no) {
        char **names = NULL;
        int *pcs = NULL, nn = 0;
        cc_layout_labels(out, no, org, &names, &pcs, &nn);
        for (i = 0; i < no; i++) {
            char *h, *neu;
            int pc = -1;
            if (mark[i] != 1 && mark[i] != 3) continue;
            for (k = 0; k < nn; k++) if (!strcmp(names[k], mlab[i])) pc = pcs[k];
            if (pc < 0) cc_raise("label %s", mlab[i]);
            if (mark[i] == 3) {                     /* calls / jmps LABEL of this unit */
                int seg, o16;
                far_of(pc, &seg, &o16);
                h = strstr(out[i], "0x00:0x0000");
                *h = 0;
                neu = strdup(cc_strf("%s0x%02X:0x%04X%s", out[i], seg, o16, h + 11));
                free(out[i]);
                out[i] = neu;
                continue;
            }
            h = strstr(out[i], "#0x0000");
            *h = 0;
            neu = strdup(cc_strf("%s#0x%04X%s ; IMMCODE %s %X", out[i], (pc + (pc >= 0x10000 ? 0x80000 : 0)) & 0xFFFF, h + 7,
                                 mlab[i], pc));
            free(out[i]);
            out[i] = neu;
        }
        for (k = 0; k < nn; k++) free(names[k]);
        free(names);
        free(pcs);
    }
    for (i = 0; i < no; i++)
        if (mark[i] == 2) {
            char *neu = strdup(cc_strf("%s ; IMMCODE %s %X", out[i], mlab[i], file_label(mlab[i])));
            free(out[i]);
            out[i] = neu;
        }
    buf_init(&o);
    for (i = 0; i < no; i++) {
        if (any) buf_ch(&o, '\n');
        buf_str(&o, out[i]);
        free(out[i]);
        any = 1;
    }
    for (i = 0; i < n; i++) free(L[i]);
    free(L);
    free(out);
    free(labs);
    free(mark);
    free(mlab);
    return o.s;
}
