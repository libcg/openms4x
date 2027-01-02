#include "c166cc.h"
#include "asm.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Post-generation line edits and branch relaxation, then assemble. */

static char *sdup(const char *s) {
    size_t n = strlen(s);
    char *p = malloc(n + 1);
    if (!p) cc_raise("out of memory");
    memcpy(p, s, n + 1);
    return p;
}

static char *strip_copy(const char *s, char *buf, size_t cap) {
    while (*s == ' ' || *s == '\t') s++;
    snprintf(buf, cap, "%s", s);
    size_t n = strlen(buf);
    while (n && (buf[n - 1] == ' ' || buf[n - 1] == '\t' || buf[n - 1] == '\r')) buf[--n] = 0;
    return buf;
}

static int ends_colon(const char *s) {
    size_t n = strlen(s);
    return n > 0 && s[n - 1] == ':';
}

static int is_comment(const char *s) { return s[0] == ';'; }

typedef struct {
    char **s;
    int n, cap;
} Lines;

static void lines_init(Lines *L) { L->s = NULL; L->n = L->cap = 0; }
static void lines_free(Lines *L) {
    int i;
    for (i = 0; i < L->n; i++) free(L->s[i]);
    free(L->s);
    L->s = NULL;
    L->n = L->cap = 0;
}
static void lines_add(Lines *L, char *owned) {
    if (L->n == L->cap) {
        L->cap = L->cap ? L->cap * 2 : 32;
        L->s = realloc(L->s, (size_t)L->cap * sizeof(char *));
        if (!L->s) cc_raise("out of memory");
    }
    L->s[L->n++] = owned;
}
static void lines_ins(Lines *L, int i, char *owned) {
    lines_add(L, NULL);
    memmove(L->s + i + 1, L->s + i, (size_t)(L->n - i - 1) * sizeof(char *));
    L->s[i] = owned;
}
static void lines_del(Lines *L, int i) {
    free(L->s[i]);
    memmove(L->s + i, L->s + i + 1, (size_t)(L->n - i - 1) * sizeof(char *));
    L->n--;
}
static void lines_copy(Lines *d, char **s, int n) {
    int i;
    lines_init(d);
    for (i = 0; i < n; i++) lines_add(d, sdup(s[i] ? s[i] : ""));
}

static int label_in(char ls[][64], int n, const char *lab) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(ls[i], lab) == 0) return 1;
    return 0;
}

/* Labels on the lines immediately after i. Names point at the line text, colon stripped in a copy. */
static int labels_after(Lines *L, int i, char names[][64], int max) {
    int j = i + 1, n = 0;
    while (j < L->n && ends_colon(L->s[j]) && !is_comment(L->s[j])) {
        size_t len = strlen(L->s[j]);
        if (len >= sizeof names[0]) len = sizeof names[0] - 1;
        if (n < max) {
            memcpy(names[n], L->s[j], len - 1);
            names[n][len - 1] = 0;
            n++;
        }
        j++;
    }
    return n;
}

static const char *first_insn_after_label(Lines *L, const char *lab) {
    int j, k;
    char want[128];
    snprintf(want, sizeof want, "%s:", lab);
    for (j = 0; j < L->n; j++) {
        if (strcmp(L->s[j], want) != 0) continue;
        for (k = j + 1; k < L->n; k++) {
            char b[512];
            strip_copy(L->s[k], b, sizeof b);
            if (b[0] == 0 || b[0] == ';' || ends_colon(b)) continue;
            return L->s[k]; /* caller strips */
        }
    }
    return NULL;
}

static const char *inv_cc(const char *cc) {
    if (!strcmp(cc, "cc_EQ")) return "cc_NE";
    if (!strcmp(cc, "cc_NE")) return "cc_EQ";
    if (!strcmp(cc, "cc_ULT")) return "cc_UGE";
    if (!strcmp(cc, "cc_UGE")) return "cc_ULT";
    if (!strcmp(cc, "cc_UGT")) return "cc_ULE";
    if (!strcmp(cc, "cc_ULE")) return "cc_UGT";
    if (!strcmp(cc, "cc_SLT")) return "cc_SGE";
    if (!strcmp(cc, "cc_SGE")) return "cc_SLT";
    if (!strcmp(cc, "cc_SGT")) return "cc_SLE";
    if (!strcmp(cc, "cc_SLE")) return "cc_SGT";
    if (!strcmp(cc, "cc_V")) return "cc_NV";
    if (!strcmp(cc, "cc_NV")) return "cc_V";
    if (!strcmp(cc, "cc_N")) return "cc_NN";
    if (!strcmp(cc, "cc_NN")) return "cc_N";
    return cc;
}

/* t is stripped. Fills kind ("jmpr"/"jb"/"jnb"), op (cc or bit addr), target. */
static int parse_br(const char *t, char *kind, char *op, char *lab) {
    const char *p = t;
    if (!strncmp(p, "jmpr ", 5)) {
        p += 5;
        strcpy(kind, "jmpr");
    } else if (!strncmp(p, "jnb ", 4)) {
        p += 4;
        strcpy(kind, "jnb");
    } else if (!strncmp(p, "jb ", 3)) {
        p += 3;
        strcpy(kind, "jb");
    } else return 0;
    const char *c = p;
    while (*p && *p != ',') p++;
    if (*p != ',' || p == c) return 0;
    size_t n = (size_t)(p - c);
    while (n && c[n - 1] == ' ') n--;
    if (n >= 64) return 0;
    memcpy(op, c, n);
    op[n] = 0;
    p++;
    while (*p == ' ') p++;
    if (!*p) return 0;
    snprintf(lab, 64, "%s", p);
    return 1;
}

static int referenced(Lines *L, const char *nm) {
    int i;
    size_t n = strlen(nm);
    for (i = 0; i < L->n; i++) {
        const char *s = L->s[i];
        size_t ln = strlen(s);
        if (ln >= n + 1 && strcmp(s + ln - n, nm) == 0) {
            char c = s[ln - n - 1];
            if (c == ' ' || c == ',') return 1;
        }
    }
    return 0;
}

static int is_ldigit_label(const char *t) {
    if (t[0] != '_' || t[1] != 'L') return 0;
    const char *p = t + 2;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) p++;
    return p[0] == ':' && p[1] == 0;
}

static char *join3(const char *a, const char *b) {
    char buf[256];
    snprintf(buf, sizeof buf, "    %s, %s", a, b);
    return sdup(buf);
}

/* IDXCOPY / BYTEZEXT: scoped statement pragmas (f_32C92 and its 037 twin only; see docs).
 * idxcopy: '; IDXCOPY' before an indexed byte store [rN+#d] that follows 'sub rN, #1' (the loop
 *   counter decrement) and a byte load 'movb rlX, ...': stock loads first, decrements rN, copies
 *   'mov r5, rN' and stores through the copy.
 * bytezext: '; BYTEZEXT' before a statement whose 'movbz rD, [m]' feeds 'mul' or 'xor [m]': stock loads the
 *   byte 'movb rlD, [m]' and widens it 'movbz rD, rlD'. */
static char *sdupf(const char *fmt, ...) {
    va_list ap; char tmp[256];
    va_start(ap, fmt); vsnprintf(tmp, sizeof tmp, fmt, ap); va_end(ap);
    return sdup(tmp);
}
static void scoped_markers(Lines *L) {
    int i;
    for (i = 0; i < L->n; i++) {
        char t[512];
        strip_copy(L->s[i], t, sizeof t);
        if (F.IDXCOPY && i + 2 < L->n) {
            char b[512], c[512];
            int n1 = -1, e1 = 0, x = -1, r2 = -1, r3 = -1, e3 = 0;
            unsigned d = 0;
            sscanf(t, "sub r%d, #1%n", &n1, &e1);
            if (n1 >= 0 && t[e1] == 0 && n1 != 5) {
                strip_copy(L->s[i + 1], b, sizeof b);
                strip_copy(L->s[i + 2], c, sizeof c);
                sscanf(b, "movb rl%d,", &x);
                sscanf(c, "movb [r%d+#0x%x], rl%d%n", &r2, &d, &r3, &e3);
                if (x >= 0 && e3 > 0 && c[e3] == 0 && r2 == n1 && r3 == x) {
                    free(L->s[i]); L->s[i] = sdupf("    %s", b);
                    free(L->s[i + 1]); L->s[i + 1] = sdupf("    %s", t);
                    lines_ins(L, i + 2, sdupf("    mov r5, r%d", n1));
                    free(L->s[i + 3]); L->s[i + 3] = sdupf("    movb [r5+#0x%04X], rl%d", d, x);
                    i += 3;
                    continue;
                }
            }
        }
        if (F.BYTEZEXT && !cc_opt_no_bytezext() && i + 1 < L->n) {
            char c[512];
            int dd = -1, e1 = 0, d2 = -1, ss = -1, e2 = 0, hit = 0;
            sscanf(t, "movbz r%d, [0x%*x]%n", &dd, &e1);
            if (dd >= 0 && dd < 8 && e1 > 0 && t[e1] == 0) {
                strip_copy(L->s[i + 1], c, sizeof c);
                sscanf(c, "mul r%d, r%d%n", &d2, &ss, &e2);
                if (e2 > 0 && c[e2] == 0 && ss == dd && d2 >= 0 && d2 < 8 && i >= 1) {
                    char p[512];
                    int pd = -1, ps = -1, ep = 0;
                    strip_copy(L->s[i - 1], p, sizeof p);
                    sscanf(p, "sub r%d, r%d%n", &pd, &ps, &ep);
                    if (ep > 0 && p[ep] == 0 && pd == d2 && ps == dd) hit = 1;
                } else {
                    e2 = 0; d2 = -1;
                    sscanf(c, "xor r%d, [0x%*x]%n", &d2, &e2);
                    if (e2 > 0 && c[e2] == 0 && d2 == dd) hit = 1;
                }
            }
            if (hit) {
                char *mem = strchr(t, '[');
                lines_ins(L, i, sdupf("    movb rl%d, %s", dd, mem));
                free(L->s[i + 1]);
                L->s[i + 1] = sdupf("    movbz r%d, rl%d", dd, dd);
                i++;
                continue;
            }
        }
    }
}


/* SFRBMOV: a byte loaded from an SFR (0xFE00-0xFFFF, or an ESFR 0xF000-0xF1FF)
 * and stored to an absolute memory byte, with the byte register dead after the
 * store, is one move movb [mem], [sfr] (MS42 boot 0110C6 n_09272: movb [0xD000], CC24).
 * Indexed stores and RAM sources keep the register copy. */
static int reg_token_at(const char *s, const char *rn) {
    size_t n = strlen(rn);
    const char *p = s;
    while ((p = strstr(p, rn)) != NULL) {
        char b = p == s ? ' ' : p[-1];
        char a = p[n];
        if (!isalnum((unsigned char)b) && b != '_' && !isalnum((unsigned char)a)) return 1;
        p += n;
    }
    return 0;
}
/* `; voidret` right before a return marks a function that returns no value,
 * so rl4 is dead there. The marker starts in column 0, like other comments. */
static int void_ret_before(Lines *L, int i) {
    int j;
    for (j = i - 1; j >= 0; j--) {
        if (!L->s[j][0]) continue;
        return !strcmp(L->s[j], "; voidret");
    }
    return 0;
}
static int byte_dead_after(Lines *L, int from, const char *rn) {
    int i;
    char word[8];
    snprintf(word, sizeof word, "r%c", rn[2]);
    for (i = from; i < L->n; i++) {
        char t[512];
        strip_copy(L->s[i], t, sizeof t);
        if (!t[0] || t[0] == ';' || t[strlen(t)-1] == ':') continue;
        if (!strncmp(t, "ret", 3)) return strcmp(rn, "rl4") != 0 || void_ret_before(L, i);
        if (F.CALLS_KILL_ARGUMENT_BYTES && (!strncmp(t, "calla ", 6) || !strncmp(t, "callr ", 6) || !strncmp(t, "calls ", 6)) && rn[2] >= '1' && rn[2] <= '5') return 1;
        if (reg_token_at(t, rn)) {
            /* destination of a plain load/move into that byte register kills it if not also a source */
            char dst[16];
            const char *comma = strchr(t, ',');
            if (comma) {
                const char *sp = strchr(t, ' ');
                if (sp && sp < comma) {
                    size_t n = (size_t)(comma - sp - 1);
                    if (n < sizeof dst) {
                        memcpy(dst, sp + 1, n); dst[n] = 0;
                        if ((!strcmp(dst, rn) || !strcmp(dst, word)) && !reg_token_at(comma, rn) && !reg_token_at(comma, word))
                            return 1;
                    }
                }
            }
            return 0;
        }
        if (reg_token_at(t, word)) {
            const char *comma = strchr(t, ',');
            const char *sp = strchr(t, ' ');
            if (comma && sp && sp < comma) {
                char dst[16];
                size_t n = (size_t)(comma - sp - 1);
                if (n < sizeof dst) {
                    memcpy(dst, sp + 1, n); dst[n] = 0;
                    if (!strcmp(dst, word) && !reg_token_at(comma, word))
                        return 1;
                }
            }
            return 0;
        }
    }
    return strcmp(rn, "rl4") != 0;
}
static void sfr_byte_move(Lines *L) {
    int i;
    for (i = 0; i + 1 < L->n; i++) {
        char a[512], b[512], rn[8], src[16], dst[64];
        unsigned sa = 0;
        strip_copy(L->s[i], a, sizeof a);
        strip_copy(L->s[i+1], b, sizeof b);
        if (sscanf(a, "movb %7[^,], [0x%15[^]]]", rn, src) != 2) continue;
        /* sscanf with space in format is loose; check exact */
        {
            char want[64];
            snprintf(want, sizeof want, "movb %s, [0x%s]", rn, src);
            if (strcmp(a, want)) continue;
        }
        if (strncmp(rn, "rl", 2) && strncmp(rn, "rh", 2)) continue;
        if (strlen(src) != 4 || sscanf(src, "%x", &sa) != 1) continue;
        /* ZEROS (0xFF1C) and ONES (0xFF1E) are constant SFRs; direct zero/ones
         * stores are already emitted in asg.c, so a register load from them
         * is intentional and must not be folded into movb [mem], ZEROS/ONES. */
        if (sa == 0xFF1C || sa == 0xFF1E) continue;
        if (!(sa >= 0xFE00 || (sa >= 0xF000 && sa < 0xF200))) continue;
        if (strncmp(b, "movb [0x", 8)) continue;
        {
            const char *rb = strchr(b + 8, ']');
            if (!rb || strncmp(rb, "], ", 3) || strcmp(rb + 3, rn)) continue;
            if ((size_t)(rb - (b + 8)) >= sizeof dst) continue;
            memcpy(dst, b + 8, (size_t)(rb - (b + 8)));
            dst[rb - (b + 8)] = 0;
        }
        if (!byte_dead_after(L, i + 2, rn)) continue;
        {
            char nl[128];
            snprintf(nl, sizeof nl, "    movb [0x%s], 0x%s", dst, src);
            free(L->s[i]);
            L->s[i] = sdup(nl);
            lines_del(L, i + 1);
            /* The folded form names the source by its short SFR number, so an
             * ESFR source (0xF000-0xF1FF) needs extr #1 before the move. */
            if (sa >= 0xF000 && sa < 0xF200) {
                char pv[64];
                int j = i - 1;
                while (j >= 0 && !L->s[j][0]) j--;
                if (j < 0 || strcmp(strip_copy(L->s[j], pv, sizeof pv), "extr #1"))
                    lines_ins(L, i, sdup("    extr #1"));
            }
        }
    }
}

char **cc_peephole(char **lines, int *n) {

    Lines L;
    int guard = 0;
    lines_copy(&L, lines, *n);
    scoped_markers(&L);
    sfr_byte_move(&L);
    {
        int k;
        for (k = 0; k < L.n; k++)
            if (!strcmp(L.s[k], "; voidret")) lines_del(&L, k--);
    }
    for (;;) {
        int changed = 0, i;
        if (++guard > 5000) {
            const char *w = L.n ? L.s[0] : "";
            cc_raise("peephole does not converge: %s", w);
        }
        for (i = 0; i < L.n; i++) {
            char t[512], kind[8], op[64], lab[64];
            char after[8][64];
            int na;
            strip_copy(L.s[i], t, sizeof t);
            if (parse_br(t, kind, op, lab) && !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC")) {
                na = labels_after(&L, i, after, 8);
                if (label_in(after, na, lab)) {
                    lines_del(&L, i);
                    changed = 1;
                    break;
                }
            }
            if (parse_br(t, kind, op, lab) && !strcmp(kind, "jmpr") && strcmp(op, "cc_UC") && i + 1 < L.n) {
                char t2[512], k2[8], op2[64], lab2[64];
                strip_copy(L.s[i + 1], t2, sizeof t2);
                if (parse_br(t2, k2, op2, lab2) && !strcmp(k2, "jmpr") && !strcmp(op2, "cc_UC")) {
                    int drop = 1;
                    if (!strncmp(lab2, "_E", 2)) drop = 0;
                    na = labels_after(&L, i + 1, after, 8);
                    if (drop && label_in(after, na, lab)) {
                        char head[96];
                        snprintf(head, sizeof head, "jmpr %s", inv_cc(op));
                        free(L.s[i]);
                        L.s[i] = join3(head, lab2);
                        lines_del(&L, i + 1);
                        changed = 1;
                        break;
                    }
                }
            }
            if (F.BITTHR && parse_br(t, kind, op, lab)) {
                int bitjump = !strcmp(kind, "jb") || !strcmp(kind, "jnb") ||
                              (!strcmp(kind, "jmpr") && !strncmp(op, "cc_", 3));
                if (bitjump) {
                    char pv[512], pk[8], pop[64], plab[64];
                    const char *nxts;
                    char nb[512];
                    char nk[8], nop[64], nlab[64];
                    int known_set = -1;
                    int mj = !strcmp(kind, "jb") || !strcmp(kind, "jnb");
                    pv[0] = 0;
                    if (i > 0) strip_copy(L.s[i - 1], pv, sizeof pv);
                    nxts = first_insn_after_label(&L, lab);
                    nb[0] = 0;
                    if (nxts) strip_copy(nxts, nb, sizeof nb);
                    if (parse_br(nb, nk, nop, nlab) && (!strcmp(nk, "jb") || !strcmp(nk, "jnb")) &&
                        strcmp(nlab, lab) != 0 && !(mj && strcmp(op, nop) == 0)) {
                        if (parse_br(pv, pk, pop, plab) && (!strcmp(pk, "jb") || !strcmp(pk, "jnb")) &&
                            strcmp(pop, nop) == 0)
                            known_set = !strcmp(pk, "jnb");
                    }
                    if (known_set >= 0) {
                        int taken = (!strcmp(nk, "jb")) == known_set;
                        if (taken) {
                            char head[96];
                            if (!strcmp(kind, "jmpr")) snprintf(head, sizeof head, "jmpr %s", op);
                            else snprintf(head, sizeof head, "%s %s", kind, op);
                            free(L.s[i]);
                            L.s[i] = join3(head, nlab);
                            changed = 1;
                            break;
                        }
                        {
                            int li, k;
                            char want[128], nl[32], head[96];
                            snprintf(want, sizeof want, "%s:", lab);
                            li = -1;
                            for (k = 0; k < L.n; k++)
                                if (strcmp(L.s[k], want) == 0) { li = k; break; }
                            if (li >= 0) {
                                k = li + 1;
                                while (k < L.n && ends_colon(L.s[k])) k++;
                                snprintf(nl, sizeof nl, "_T%d", k);
                                {
                                    char labline[40];
                                    snprintf(labline, sizeof labline, "%s:", nl);
                                    if (k + 1 >= L.n || strcmp(L.s[k + 1], labline) != 0)
                                        lines_ins(&L, k + 1, sdup(labline));
                                }
                                if (!strcmp(kind, "jmpr")) snprintf(head, sizeof head, "jmpr %s", op);
                                else snprintf(head, sizeof head, "%s %s", kind, op);
                                free(L.s[i]);
                                L.s[i] = join3(head, nl);
                                changed = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (parse_br(t, kind, op, lab)) {
                const char *nxts = first_insn_after_label(&L, lab);
                char nb[512], lastb[512];
                int bitjump = !strcmp(kind, "jb") || !strcmp(kind, "jnb") || !strcmp(kind, "jmpr");
                nb[0] = 0;
                if (nxts) strip_copy(nxts, nb, sizeof nb);
                lastb[0] = 0;
                if (L.n) strip_copy(L.s[L.n - 1], lastb, sizeof lastb);
                if (bitjump && (!strcmp(nb, "rets") || !strcmp(nb, "ret")) &&
                    !( !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC")) && !strcmp(lastb, nb)) {
                    int k = L.n - 1, j = k - 1, nf = 0, seen = 0;
                    char fls[16][64], fl0[64];
                    fl0[0] = 0;
                    while (j >= 0 && ((ends_colon(L.s[j]) && !is_comment(L.s[j])) || !strcmp(L.s[j], "; voidret"))) {
                        size_t len = strlen(L.s[j]);
                        if (!strcmp(L.s[j], "; voidret")) { j--; continue; }
                        if (nf < 16 && len > 0 && len < 64) {
                            memcpy(fls[nf], L.s[j], len - 1);
                            fls[nf][len - 1] = 0;
                            if (!fl0[0]) snprintf(fl0, sizeof fl0, "%s", fls[nf]);
                            nf++;
                        }
                        j--;
                    }
                    for (seen = 0, j = 0; j < nf; j++)
                        if (!strcmp(fls[j], lab)) seen = 1;
                    if (!seen) {
                        char head[96];
                        if (!fl0[0]) {
                            lines_ins(&L, k, sdup("_X0:"));
                            snprintf(fl0, sizeof fl0, "_X0");
                        }
                        if (!strcmp(kind, "jmpr")) snprintf(head, sizeof head, "jmpr %s", op);
                        else snprintf(head, sizeof head, "%s %s", kind, op);
                        free(L.s[i]);
                        L.s[i] = join3(head, fl0);
                        changed = 1;
                        break;
                    }
                }
                if (bitjump) {
                    char k2[8], op2[64], lab2[64];
                    if (parse_br(nb, k2, op2, lab2) && !strcmp(k2, "jmpr") && !strcmp(op2, "cc_UC")) {
                        int suppress = F.KNOTHR && !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC") &&
                                       (lab[0] == '_' && (lab[1] == 'K' || lab[1] == 'E'));
                        /* LSWITCH: a case test of a 32-bit switch keeps its target (the default jump) */
                        if (F.LSWITCH && lab[0] == '_' && lab[1] == 'N') suppress = 1;
                        /* Do not thread the merge jump of a boolean value materialization (mov rX,#1; jmpr L; Lf: mov rX,#0; L:) */
                        if (!suppress && F.BOOLNOTHR && !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC") && i >= 1 && i + 3 < L.n) {
                            char p1[128], n2[128], n3[128];
                            int r1 = -1, r2 = -1, e1 = 0, e2 = 0;
                            strip_copy(L.s[i - 1], p1, sizeof p1);
                            strip_copy(L.s[i + 2], n2, sizeof n2);
                            strip_copy(L.s[i + 3], n3, sizeof n3);
                            if (sscanf(p1, "mov r%d, #1%n", &r1, &e1) == 1 && p1[e1] == 0 &&
                                sscanf(n2, "mov r%d, #0%n", &r2, &e2) == 1 && n2[e2] == 0 && r1 == r2 &&
                                !strncmp(n3, lab, strlen(lab)) && n3[strlen(lab)] == ':') {
                                suppress = 1;
                            }
                        }
                        if (!suppress && strcmp(lab2, lab) != 0) {
                            char head[96], dst[64];
                            snprintf(dst, sizeof dst, "%s", lab2);
                            /* SWDEFJMP: keep _W prefix when threading a switch default jump to a
                             * return label so the jmpr->rets peephole does not collapse it to rets. */
                            if (F.SWDEFJMP && !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC") &&
                                lab[0] == '_' && lab[1] == 'V' && lab2[0] == '_' && lab2[1] == 'L') {
                                const char *nx = first_insn_after_label(&L, lab2);
                                char nxb[512];
                                nxb[0] = 0;
                                if (nx) strip_copy(nx, nxb, sizeof nxb);
                                if (!strcmp(nxb, "rets") || !strcmp(nxb, "ret")) {
                                    int k, found_w = 0, pos = -1;
                                    snprintf(dst, sizeof dst, "_V%s", lab2 + 2);
                                    for (k = 0; k < L.n; k++) {
                                        char kb[512];
                                        strip_copy(L.s[k], kb, sizeof kb);
                                        if (!strcmp(kb, cc_strf("%s:", dst))) { found_w = 1; break; }
                                        if (!strcmp(kb, cc_strf("%s:", lab2))) pos = k;
                                    }
                                    if (!found_w && pos >= 0) {
                                        lines_ins(&L, pos + 1, sdup(cc_strf("%s:", dst)));
                                        if (pos + 1 <= i) i++;
                                    }
                                }
                            }
                            if (!strcmp(kind, "jmpr")) snprintf(head, sizeof head, "jmpr %s", op);
                            else snprintf(head, sizeof head, "%s %s", kind, op);
                            free(L.s[i]);
                            L.s[i] = join3(head, dst);
                            changed = 1;
                            break;
                        }
                    }
                }
            }
            if (F.SWTABTHR && !strncmp(t, "; SWTAB ", 8)) {
                unsigned idx = 0;
                char tsym[64], lab[128], k2[8], op2[64], lab2[64], nb[512];
                if (sscanf(t, "; SWTAB %63s %u %127s", tsym, &idx, lab) == 3) {
                    const char *nx = first_insn_after_label(&L, lab);
                    nb[0] = 0;
                    if (nx) strip_copy(nx, nb, sizeof nb);
                    if (parse_br(nb, k2, op2, lab2) && !strcmp(k2, "jmpr") && !strcmp(op2, "cc_UC") &&
                        strcmp(lab2, lab) != 0) {
                        free(L.s[i]);
                        L.s[i] = sdup(cc_strf("; SWTAB %s %u %s", tsym, idx, lab2));
                        changed = 1;
                        break;
                    }
                }
            }
            if (!strncmp(t, "jmpr cc_UC, _L", 14)) {
                const char *dest = t + 12;
                const char *nxts;
                char nb[512];
                nxts = first_insn_after_label(&L, dest);
                nb[0] = 0;
                if (nxts) strip_copy(nxts, nb, sizeof nb);
                if (!strcmp(nb, "rets") || !strcmp(nb, "ret")) {
                    free(L.s[i]);
                    L.s[i] = sdup(!strcmp(nb, "ret") ? "    ret" : "    rets");
                    changed = 1;
                    break;
                }
            }
            if (is_ldigit_label(t) && i > 0) {
                char prev[512];
                strip_copy(L.s[i - 1], prev, sizeof prev);
                if (!strncmp(prev, "rets", 4) || !strncmp(prev, "ret", 3) || !strncmp(prev, "jmpr cc_UC", 10)) {
                    char nm[64];
                    size_t ln = strlen(t);
                    if (ln == 0 || ln >= sizeof nm) continue;
                    memcpy(nm, t, ln);
                    nm[ln - 1] = 0;
                    if (!referenced(&L, nm)) {
                        lines_del(&L, i);
                        changed = 1;
                        break;
                    }
                }
            }
            if (!strncmp(t, "mov DPP0, #", 11) && i + 1 < L.n) {
                char nb[512];
                strip_copy(L.s[i + 1], nb, sizeof nb);
                if (strstr(nb, "[0x") != NULL) {
                    lines_ins(&L, i + 1, sdup("    nop"));
                    changed = 1;
                    break;
                }
            }
            if ((!strncmp(t, "jmpr cc_UC", 10) || !strcmp(t, "rets") || !strcmp(t, "ret")) && i + 1 < L.n) {
                const char *nx = L.s[i + 1];
                if (!ends_colon(nx) && !is_comment(nx)) {
                    lines_del(&L, i + 1);
                    changed = 1;
                    break;
                }
            }
        }
        if (!changed) break;
    }
    *n = L.n;
    return L.s;
}

char **cc_merge_extr(char **lines, int n, int *nout) {
    Lines O;
    int i;
    lines_init(&O);
    i = 0;
    while (i < n) {
        char a[128], b[128];
        if (F.MERGE_EXTR && i + 3 < n &&
            !strcmp(strip_copy(lines[i], a, sizeof a), "extr #1") &&
            !strcmp(strip_copy(lines[i + 2], b, sizeof b), "extr #1")) {
            char m1[128], m3[128];
            strip_copy(lines[i + 1], m1, sizeof m1);
            strip_copy(lines[i + 3], m3, sizeof m3);
            if (!ends_colon(m1) && !ends_colon(m3) && m1[0] != ';' && m3[0] != ';') {
                lines_add(&O, sdup("    extr #2"));
                lines_add(&O, sdup(lines[i + 1]));
                lines_add(&O, sdup(lines[i + 3]));
                i += 4;
                continue;
            }
        }
        lines_add(&O, sdup(lines[i]));
        i++;
    }
    *nout = O.n;
    return O.s;
}

static int id0c(int c) { return isalpha(c) || c == '_' || c == '.' || c == '$'; }
static int idcc(int c) { return isalnum(c) || c == '_' || c == '.' || c == '$'; }

static int insn_len(const char *body, int pc, int extr) {
    const char *names[32];
    int addrs[32];
    char store[32][64];
    int n = 0;
    const char *q;
    unsigned char code[32];
    char err[160];
    int k;
    for (q = body; *q && n < 32; ) {
        if (id0c((unsigned char)*q)) {
            const char *st = q++;
            size_t len;
            while (idcc((unsigned char)*q)) q++;
            len = (size_t)(q - st);
            if (len >= sizeof store[0]) len = sizeof store[0] - 1;
            memcpy(store[n], st, len);
            store[n][len] = 0;
            names[n] = store[n];
            addrs[n] = pc;
            n++;
        } else q++;
    }
    k = c166_assemble_one(body, pc, extr, n ? names : NULL, n ? addrs : NULL, n,
                          code, (int)sizeof code, err, sizeof err);
    if (k < 0) cc_raise("%s", err);
    return k;
}

typedef struct {
    char *name;
    int pc;
} LabEnt;

typedef struct {
    int *addrs;
    int n;
    LabEnt *labs;
    int nl, lcap;
} Lay;

static void lay_add(Lay *Y, const char *name, size_t nlen, int pc) {
    LabEnt *e;
    if (Y->nl == Y->lcap) {
        Y->lcap = Y->lcap ? Y->lcap * 2 : 64;
        Y->labs = realloc(Y->labs, (size_t)Y->lcap * sizeof(LabEnt));
        if (!Y->labs) cc_raise("out of memory");
    }
    e = &Y->labs[Y->nl];
    e->name = malloc(nlen + 1);
    if (!e->name) cc_raise("out of memory");
    memcpy(e->name, name, nlen);
    e->name[nlen] = 0;
    e->pc = pc;
    Y->nl++;
}

static void layout_lines(char **lines, int n, int org, Lay *Y, int relax_est) {
    int pc = org, ext_n = 0, i;
    Y->addrs = calloc((size_t)n + 1, sizeof(int));
    if (!Y->addrs) cc_raise("out of memory");
    Y->n = n;
    Y->labs = NULL;
    Y->nl = 0;
    Y->lcap = 0;
    for (i = 0; i < n; i++) {
        char raw[512], body[512], mn[32];
        char *semi;
        int mi = 0;
        Y->addrs[i] = pc;
        strip_copy(lines[i], raw, sizeof raw);
        snprintf(body, sizeof body, "%s", raw);
        semi = strchr(body, ';');
        if (semi) *semi = 0;
        {
            size_t bl = strlen(body);
            while (bl && (body[bl - 1] == ' ' || body[bl - 1] == '\t')) body[--bl] = 0;
        }
        if (ends_colon(body) && body[0] != ';') {
            size_t ln = strlen(body) - 1;
            lay_add(Y, body, ln, pc);
            continue;
        }
        if (!body[0]) continue;
        pc += insn_len(body, pc, ext_n > 0);
        if (relax_est && !strncmp(body, "extr ", 5)) pc += 2;
        while (body[mi] && !isspace((unsigned char)body[mi]) && mi + 1 < (int)sizeof mn) {
            mn[mi] = (char)tolower((unsigned char)body[mi]);
            mi++;
        }
        mn[mi] = 0;
        if (ext_n) ext_n--;
        if (!strcmp(mn, "extr") || !strcmp(mn, "extpr") || !strcmp(mn, "extsr")) {
            const char *p = body + strlen(body);
            while (p > body && (p[-1] == ' ' || p[-1] == '\t')) p--;
            while (p > body && p[-1] != ' ' && p[-1] != ',' && p[-1] != '#') p--;
            if (*p == '#') p++;
            ext_n = (int)strtol(p, NULL, 0);
        }
    }
}

static void lay_free(Lay *Y) {
    int j;
    for (j = 0; j < Y->nl; j++) free(Y->labs[j].name);
    free(Y->labs);
    free(Y->addrs);
    Y->labs = NULL;
    Y->addrs = NULL;
    Y->nl = 0;
}

static int lab_pc(const Lay *Y, const char *name, int *out) {
    int i;
    for (i = Y->nl - 1; i >= 0; i--)
        if (!strcmp(Y->labs[i].name, name)) { *out = Y->labs[i].pc; return 1; }
    return 0;
}

static int is_dpp_write(const char *line) {
    char b[256];
    const char *p;
    strip_copy(line, b, sizeof b);
    if (strncmp(b, "mov [0xFE0", 10) != 0) return 0;
    if (b[10] != '0' && b[10] != '2' && b[10] != '4' && b[10] != '6') return 0;
    if (strncmp(b + 11, "], r", 4) != 0) return 0;
    p = b + 15;
    if (!isdigit((unsigned char)*p)) return 0;
    while (isdigit((unsigned char)*p)) p++;
    return *p == 0;
}

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

/* is label lab defined within the k lines after line i? */
static int lab_within(char **lines, int n, int i, const char *lab, int k) {
    int j;
    size_t ln = strlen(lab);
    for (j = i + 1; j < n && j <= i + k; j++) {
        const char *s = lines[j];
        while (*s == ' ' || *s == '\t') s++;
        if (!strncmp(s, lab, ln) && s[ln] == ':') return 1;
    }
    return 0;
}

/* is label lab defined before the next instruction after line i (only labels and comments between)? */
/* BITFALSE: is line i a 'jmpr cc_UC, lab' jumping over 'bset PSW.6; jmpr cc_UC, ...' to 'lab: bclr PSW.6'? */
static int is_bitfalse_jmpr(char **lines, int n, int i, const char *lab) {
    int j, step = 0, seen_lab = 0;
    size_t ln = strlen(lab);
    for (j = i + 1; j < n; j++) {
        const char *s = lines[j];
        size_t k;
        while (*s == ' ' || *s == '\t') s++;
        if (!*s || *s == ';') continue;
        k = strcspn(s, ": \t");
        if (s[k] == ':') {
            if (step == 2 && k == ln && !strncmp(s, lab, ln)) seen_lab = 1;
            continue;
        }
        if (step == 0) {
            if (strncmp(s, "bset PSW.6", 10) != 0) return 0;
            step = 1;
        } else if (step == 1) {
            if (strncmp(s, "jmpr cc_UC,", 11) != 0) return 0;
            step = 2;
        } else {
            return seen_lab && strncmp(s, "bclr PSW.6", 10) == 0;
        }
    }
    return 0;
}

static int lab_is_next(char **lines, int n, int i, const char *lab) {
    int j;
    size_t ln = strlen(lab);
    for (j = i + 1; j < n; j++) {
        const char *s = lines[j];
        size_t k;
        while (*s == ' ' || *s == '\t') s++;
        if (!*s || *s == ';') continue;
        k = strcspn(s, ": \t");
        if (s[k] != ':') return 0;
        if (k == ln && !strncmp(s, lab, ln)) return 1;
    }
    return 0;
}

static int lab_before(char **lines, int i, const char *lab) {
    int j;
    size_t ln = strlen(lab);
    for (j = i - 1; j >= 0; j--) {
        const char *s = lines[j];
        while (*s == ' ' || *s == '\t') s++;
        if (!strncmp(s, lab, ln) && s[ln] == ':') return 1;
    }
    return 0;
}

char **cc_relax(char **lines, int n, int org, int *nout) {
    Lines LONG, OUT;
    int i, nb = 0, uclim = F.UCLIM;
    typedef struct { int i, li; char kind[8], op[64], lab[64]; } Br;
    Br brs[4096];
    Lay Y;
    int *dppw, nd = 0;
    lines_init(&LONG);
    lines_copy(&OUT, lines, n);
    for (i = 0; i < n; i++) {
        char t[512], kind[8], op[64], lab[64];
        strip_copy(lines[i], t, sizeof t);
        if (parse_br(t, kind, op, lab) && F.RELAXNEAR && !strcmp(kind, "jmpr") && !strcmp(op, "cc_NE") &&
            i + 3 < n && !strncmp(skip_ws(lines[i + 1]), "cmp ", 4) && lab_within(lines, n, i, lab, 2) &&
            !strncmp(skip_ws(lines[i + 3]), "jmp", 3)) {
            /* RELAXNEAR: the skip jump of a long compare (cmp high; jmpr cc_NE, skip; cmp low; skip: jmp) is
             * short in the estimate */
            lines_add(&LONG, sdup(lines[i]));
        } else if (parse_br(t, kind, op, lab) && F.BITFALSE && !strcmp(kind, "jmpr") && !strcmp(op, "cc_UC") &&
                   is_bitfalse_jmpr(lines, n, i, lab)) {
            /* BITFALSE: false jump of a PSW.6 bit-boolean materialization counts short in the estimate */
            lines_add(&LONG, sdup(lines[i]));
        } else if (parse_br(t, kind, op, lab)) {
            if (nb >= 4096) cc_raise("too many branches to relax");
            brs[nb].i = i;
            brs[nb].li = LONG.n;
            snprintf(brs[nb].kind, sizeof brs[nb].kind, "%s", kind);
            snprintf(brs[nb].op, sizeof brs[nb].op, "%s", op);
            snprintf(brs[nb].lab, sizeof brs[nb].lab, "%s", lab);
            if (!strcmp(kind, "jmpr")) {
                char buf[160];
                if (lab_before(lines, i, lab))
                    snprintf(buf, sizeof buf, "    jmpr %s, %s", op, lab);
                else
                    snprintf(buf, sizeof buf, "    jmpa %s, %s", op, lab);
                lines_add(&LONG, sdup(buf));
            } else {
                char buf[160], sk[32];
                snprintf(sk, sizeof sk, "_S%d", i);
                snprintf(buf, sizeof buf, "    %s %s, %s", !strcmp(kind, "jb") ? "jnb" : "jb", op, sk);
                lines_add(&LONG, sdup(buf));
                /* BITNEXT: a bit jump to the next instruction counts 6 bytes in the all-long estimate, not 8 */
                if (F.BITNEXT && lab_is_next(lines, n, i, lab))
                    snprintf(buf, sizeof buf, "    jmpr cc_UC, %s", lab);
                else
                    snprintf(buf, sizeof buf, "    jmpa cc_UC, %s", lab);
                lines_add(&LONG, sdup(buf));
                snprintf(buf, sizeof buf, "%s:", sk);
                lines_add(&LONG, sdup(buf));
            }
            nb++;
        } else {
            lines_add(&LONG, sdup(lines[i]));
        }
    }
    layout_lines(LONG.s, LONG.n, org, &Y, 1);
    dppw = calloc((size_t)LONG.n + 1, sizeof(int));
    if (!dppw) cc_raise("out of memory");
    if (F.DPPLONG) {
        for (i = 0; i < LONG.n; i++) {
            char nb[128];
            if (!is_dpp_write(LONG.s[i])) continue;
            if (F.DPPNOP) {
                if (!(i + 1 < LONG.n && !strcmp(strip_copy(LONG.s[i + 1], nb, sizeof nb), "nop")))
                    continue;
            }
            dppw[nd++] = Y.addrs[i];
        }
    }
    if (F.NOPLONG) {
        /* NOPLONG: a branch whose span contains the nop of a _nop() intrinsic is long */
        for (i = 0; i < LONG.n; i++) {
            char nb[128];
            if (strcmp(strip_copy(LONG.s[i], nb, sizeof nb), "nop")) continue;
            /* only the intrinsic's nop (marked), not the filler of an EXTP/EXTS range */
            if (!(i + 1 < LONG.n && !strcmp(strip_copy(LONG.s[i + 1], nb, sizeof nb), "; NOPLONG"))) continue;
            dppw[nd++] = Y.addrs[i];
        }
    }
    if (F.RAMCALL) {
        /* RAMCALL: a call to code in RAM (segment 0, 0xE000-0xFFFF) makes every branch across it long */
        for (i = 0; i < LONG.n; i++) {
            char cb[128];
            unsigned sg = 0, of = 0;
            strip_copy(LONG.s[i], cb, sizeof cb);
            if (sscanf(cb, "calls 0x%x:0x%x", &sg, &of) == 2 && sg == 0 && of >= 0xC000) {
                int *nw = realloc(dppw, ((size_t)LONG.n + 1) * sizeof(int));
                if (!nw) cc_raise("out of memory");
                dppw = nw;
                dppw[nd++] = Y.addrs[i];
            }
        }
    }
    for (i = nb - 1; i >= 0; i--) {
        int tpc, a, ss, ls, e, lim, w;
        if (!lab_pc(&Y, brs[i].lab, &tpc)) continue;
        a = Y.addrs[brs[i].li];
        if (!strcmp(brs[i].kind, "jmpr")) { ss = 2; ls = 4; }
        else { ss = 4; ls = 8; }
        e = tpc > a ? tpc - (a + ls) : (a + ss) - tpc;
        lim = !strcmp(brs[i].kind, "jmpr") ? (tpc > a ? 246 : 248) : 240;
        if (uclim && !strcmp(brs[i].kind, "jmpr") && !strcmp(brs[i].op, "cc_UC") && tpc > a)
            lim = (F.UCLIM2 && !cc_opt_no_uclim2()) ? 246 : 242;
        /* BITLIM2: a forward JB/JNB keeps its short form up to E = 242 */
        if (F.BITLIM2 && strcmp(brs[i].kind, "jmpr") && tpc > a)
            lim = 242;
        /* BWJMPRLIM: a backward JMPR keeps its short form up to E = 250 (signed range -256..+254) */
        if (F.BWJMPRLIM && !strcmp(brs[i].kind, "jmpr") && tpc < a)
            lim = 250;
        for (w = 0; w < nd; w++)
            if (dppw[w] >= (a < tpc ? a : tpc) && dppw[w] < (a > tpc ? a : tpc)) e = lim + 1;
        if (e > lim) {
            int at = brs[i].i;
            if (!strcmp(brs[i].kind, "jmpr")) {
                char buf[160];
                snprintf(buf, sizeof buf, "    jmpa %s, %s", brs[i].op, brs[i].lab);
                free(OUT.s[at]);
                OUT.s[at] = sdup(buf);
            } else {
                char sk[32], b1[160], b2[160], b3[40];
                snprintf(sk, sizeof sk, "_R%d", at);
                snprintf(b1, sizeof b1, "    %s %s, %s",
                         !strcmp(brs[i].kind, "jb") ? "jnb" : "jb", brs[i].op, sk);
                snprintf(b2, sizeof b2, "    jmpa cc_UC, %s", brs[i].lab);
                snprintf(b3, sizeof b3, "%s:", sk);
                free(OUT.s[at]);
                OUT.s[at] = sdup(b1);
                lines_ins(&OUT, at + 1, sdup(b2));
                lines_ins(&OUT, at + 2, sdup(b3));
            }
        }
    }
    free(dppw);
    lay_free(&Y);
    lines_free(&LONG);
    *nout = OUT.n;
    return OUT.s;
}

void cc_long_bit_labs(char **lines, int n, int org, Map *out) {
    int n1 = n, n2 = 0, n3 = 0, i;
    char **a = cc_peephole(lines, &n1);
    char **b = cc_merge_extr(a, n1, &n2);
    char **c = cc_relax(b, n2, org, &n3);
    for (i = 0; i + 1 < n3; i++) {
        char t[256], nxt[64];
        strip_copy(c[i], t, sizeof t);
        strip_copy(c[i + 1], nxt, sizeof nxt);
        if (!strncmp(t, "jmpa cc_UC, ", 12) && nxt[0] == '_' && nxt[1] == 'R' &&
            isdigit((unsigned char)nxt[2]) && nxt[strlen(nxt) - 1] == ':') {
            set_add(out, t + 12);
        }
    }
    for (i = 0; i < n1; i++) free(a[i]);
    free(a);
    for (i = 0; i < n2; i++) free(b[i]);
    free(b);
    for (i = 0; i < n3; i++) free(c[i]);
    free(c);
}

static char **prep_keep;
static int prep_n;

int cc_swtab_words(char **lines, int n, int org, int *out_addr, unsigned *out_word, int cap) {
    Lay Y;
    int i, k = 0;
    layout_lines(lines, n, org, &Y, 0);
    for (i = 0; i < n; i++) {
        unsigned toff = 0, idx = 0;
        char tsym[64], lab[128];
        int pc = 0;
        if (strncmp(lines[i], "; SWTAB ", 8) != 0) continue;
        if (sscanf(lines[i], "; SWTAB %63s %u %127s", tsym, &idx, lab) != 3)
            cc_raise("bad jump table comment");
        if (!lab_pc(&Y, lab, &pc)) cc_raise("jump table label %s", lab);
        if (k >= cap) cc_raise("too many jump table words");
        if (strncmp(tsym, "swtab_", 6) == 0) {
            out_addr[k] = -1;
        } else {
            if (sscanf(tsym, "%x", &toff) != 1) cc_raise("bad jump table address %s", tsym);
            out_addr[k] = (int)toff + 2 * (int)idx;
        }
        out_word[k] = (unsigned)((pc + (pc >= 0x10000 ? 0x80000 : 0)) & 0xFFFF);
        k++;
    }
    lay_free(&Y);
    return k;
}

char **cc_prepared_lines(int *n) {
    if (n) *n = prep_n;
    return prep_keep;
}

int cc_layout_labels(char **lines, int n, int org, char ***names, int **pcs, int *nout) {
    Lay Y;
    int i;
    layout_lines(lines, n, org, &Y, 0);
    *nout = Y.nl;
    *names = Y.nl ? calloc((size_t)Y.nl, sizeof(char *)) : NULL;
    *pcs = Y.nl ? calloc((size_t)Y.nl, sizeof(int)) : NULL;
    if (Y.nl && (!*names || !*pcs)) cc_raise("out of memory");
    for (i = 0; i < Y.nl; i++) {
        (*names)[i] = sdup(Y.labs[i].name);
        (*pcs)[i] = Y.labs[i].pc;
    }
    lay_free(&Y);
    return 0;
}

static char *join_lines(char **lines, int n) {
    size_t cap = 64, o = 0;
    int i;
    char *buf = malloc(cap);
    if (!buf) cc_raise("out of memory");
    buf[0] = 0;
    for (i = 0; i < n; i++) {
        size_t ln = strlen(lines[i]);
        if (o + ln + 2 > cap) {
            while (o + ln + 2 > cap) cap *= 2;
            buf = realloc(buf, cap);
            if (!buf) cc_raise("out of memory");
        }
        memcpy(buf + o, lines[i], ln);
        o += ln;
        buf[o++] = '\n';
        buf[o] = 0;
    }
    return buf;
}

static void expand_bit_long(Lines *L, int i) {
    char t[512], kind[8], op[64], lab[64], sk[32], b1[160], b2[160], b3[40];
    strip_copy(L->s[i], t, sizeof t);
    if (!parse_br(t, kind, op, lab)) return;
    if (strcmp(kind, "jb") && strcmp(kind, "jnb")) return;
    snprintf(sk, sizeof sk, "_R%d", i);
    snprintf(b1, sizeof b1, "    %s %s, %s", !strcmp(kind, "jb") ? "jnb" : "jb", op, sk);
    snprintf(b2, sizeof b2, "    jmpa cc_UC, %s", lab);
    snprintf(b3, sizeof b3, "%s:", sk);
    free(L->s[i]);
    L->s[i] = sdup(b1);
    lines_ins(L, i + 1, sdup(b2));
    lines_ins(L, i + 2, sdup(b3));
}

int cc_assemble_lines(char **lines, int n, int org, unsigned char **out, int *len,
                      char *err, size_t errcap) {
    int n1 = n, n2 = 0, n3 = 0;
    char **a, **b, **c;
    Lines L;
    int attempt;
    a = cc_peephole(lines, &n1);
    b = cc_merge_extr(a, n1, &n2);
    c = cc_relax(b, n2, org, &n3);
    lines_init(&L);
    {
        int i;
        for (i = 0; i < n3; i++) lines_add(&L, sdup(c[i]));
    }
    {
        int i;
        for (i = 0; i < n1; i++) free(a[i]);
        free(a);
        for (i = 0; i < n2; i++) free(b[i]);
        free(b);
        for (i = 0; i < n3; i++) free(c[i]);
        free(c);
    }
    for (attempt = 0; attempt < 20; attempt++) {
        char *src = join_lines(L.s, L.n);
        unsigned char *bytes = NULL;
        int blen = 0;
        char ebuf[256];
        int rc = c166_assemble(src, org, &bytes, &blen, ebuf, sizeof ebuf);
        free(src);
        if (rc == 0) {
            int i;
            *out = bytes;
            *len = blen;
            for (i = 0; i < prep_n; i++) free(prep_keep[i]);
            free(prep_keep);
            prep_keep = L.s;
            prep_n = L.n;
            if (err && errcap) err[0] = 0;
            return 0;
        }
        {
            int ln = 0;
            if (sscanf(ebuf, "line %d:", &ln) == 1 && ln >= 1 && ln <= L.n) {
                char t[512];
                strip_copy(L.s[ln - 1], t, sizeof t);
                if (strstr(t, "jmpr")) {
                    char *p = strstr(L.s[ln - 1], "jmpr");
                    if (p) memcpy(p, "jmpa", 4);
                    continue;
                }
                if (!strncmp(t, "jb ", 3) || !strncmp(t, "jnb ", 4)) {
                    expand_bit_long(&L, ln - 1);
                    continue;
                }
            }
        }
        if (err && errcap) snprintf(err, errcap, "%s", ebuf);
        lines_free(&L);
        return -1;
    }
    if (err && errcap) snprintf(err, errcap, "relaxation did not converge");
    lines_free(&L);
    return -1;
}
