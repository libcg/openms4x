/* Place a code image from src/ms43, or write one record per routine. */

#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include "asm.h"
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CODE_END 0x70000

extern void sym_load_dir(const char *dir);

static unsigned char img[CODE_END];
static unsigned char wrote[CODE_END];
static int nfunc, nerr;
static int emit_units;
static const char *u_file, *u_lang, *u_name, *u_shown;
static const FnResult *u_fn;   /* compiled function behind the current unit (NULL for asm) */

static int ends_with(const char *s, const char *suf) {
    size_t n = strlen(s), m = strlen(suf);
    return n >= m && strcmp(s + n - m, suf) == 0;
}

static int cmp_str(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

static char **dir_files_opt(const char *dir, const char *suf, int *nout, int optional) {
    DIR *d = opendir(dir);
    struct dirent *de;
    char **p = NULL;
    int n = 0, cap = 0;
    if (!d) {
        if (optional) {
            *nout = 0;
            return NULL;
        }
        fprintf(stderr, "cannot open %s\n", dir);
        exit(1);
    }
    while ((de = readdir(d))) {
        char path[1024];
        if (!ends_with(de->d_name, suf)) continue;
        snprintf(path, sizeof path, "%s/%s", dir, de->d_name);
        if (n == cap) {
            cap = cap ? cap * 2 : 32;
            p = realloc(p, (size_t)cap * sizeof *p);
        }
        p[n++] = strdup(path);
    }
    closedir(d);
    if (n > 1) qsort(p, (size_t)n, sizeof *p, cmp_str);
    *nout = n;
    return p;
}

static char *read_all(const char *path) {
    FILE *f = fopen(path, "rb");
    long n;
    char *b;
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    n = ftell(f);
    if (n < 0) { fclose(f); return NULL; }
    rewind(f);
    b = malloc((size_t)n + 1);
    if (!b) { fclose(f); return NULL; }
    if (n && fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); fclose(f); return NULL; }
    b[n] = 0;
    fclose(f);
    return b;
}

static int place(const char *name, int off, const unsigned char *data, int len) {
    int i;
    if (emit_units) return 1;
    if (len < 0 || off < 0 || (long)off + len > CODE_END) {
        fprintf(stderr, "ERROR %s: %d bytes at 0x%05X fall outside the code region\n", name, len, off);
        nerr++;
        return 0;
    }
    for (i = 0; i < len; i++) {
        int a = off + i;
        if (wrote[a] && img[a] != data[i]) {
            fprintf(stderr, "ERROR %s: overlap at 0x%05X (had %02X, new %02X)\n",
                    name, a, img[a], data[i]);
            nerr++;
            return 0;
        }
    }
    for (i = 0; i < len; i++) {
        img[off + i] = data[i];
        wrote[off + i] = 1;
    }
    return 1;
}

static void unit_status(const char *status, const char *err, int off) {
    if (!emit_units) return;
    fprintf(stdout,
            "BEGIN\nfile %s\nlang %s\nname %s\nshown %s\noff %X\nstatus %s\nerr %s\n"
            "nbytes 0\ncode\nnlines 0\nnlabs 0\nntabs 0\nEND\n",
            u_file ? u_file : "-", u_lang ? u_lang : "-",
            u_name ? u_name : "-", u_shown ? u_shown : "-",
            off < 0 ? 0 : off, status, err ? err : "");
}

/* Value of "<mn> <dst>, #0xHHHH" (exactly four hex digits) for mn in mov/add/sub/cmp, else -1. */
static int imm_operand(const char *t, int add_only) {
    const char *c;
    int v = 0, i;
    if (add_only ? strncmp(t, "add ", 4) != 0
                 : (strncmp(t, "mov ", 4) && strncmp(t, "add ", 4) && strncmp(t, "sub ", 4) && strncmp(t, "cmp ", 4)))
        return -1;
    if (strncmp(t, "mov DPP", 7) == 0) return -1;
    c = strchr(t + 4, ',');
    if (!c || c == t + 4 || strchr(c + 1, ',')) return -1;
    if (strncmp(c, ", #0x", 5) != 0) return -1;
    c += 5;
    for (i = 0; i < 4; i++) {
        int d = c[i];
        if (d >= '0' && d <= '9') d -= '0';
        else if (d >= 'a' && d <= 'f') d -= 'a' - 10;
        else if (d >= 'A' && d <= 'F') d -= 'A' - 10;
        else return -1;
        v = (v << 4) | d;
    }
    while (c[i] == ' ' || c[i] == '\t' || c[i] == '\r') i++;
    return c[i] ? -1 : v;
}

static const char *trim_line(const char *l, char *buf, size_t n) {
    size_t k;
    while (*l == ' ' || *l == '\t') l++;
    snprintf(buf, n, "%s", l);
    k = strlen(buf);
    while (k && (buf[k - 1] == ' ' || buf[k - 1] == '\t' || buf[k - 1] == '\r')) buf[--k] = 0;
    return buf;
}

/* Base address of a named object as the compiler places it in this SW_VERSION, or -1. */
static int name_base(const char *name) {
    volatile int base = -1;
    CC_TRY(jb) {
        int ph = 0, bit = 0, hb = 0;
        cc_phys_of_name(name, &ph, &bit, &hb);
        if (hb >= 0) base = ph;
    } CC_CATCH(jb) {
        base = -1;
    } CC_END;
    return base;
}

/* Near (DPP-window) address of a jump table at file offset toff, or -1 when no DPP reaches it. */
static int swtab_near(unsigned toff) {
    volatile int near = -1;
    CC_TRY(jn) {
        near = cc_near_addr(F.DIRECT_FLASH_ADDRESSES ? (int)toff : (int)toff + 0x80000) & 0xFFFF;
    } CC_CATCH(jn) {
        near = -1;
    } CC_END;
    return near;
}

/* Linker annotations, one "ANN <line> <kind> <value> <name> <page|-> <base|->" record each (emitted bytes unchanged):
     imm_near      jump-table base immediate (the add before the table's '; SWTAB' comments)
     imm_addr?     immediate equal to the address of an object whose address the function takes (candidate)
     farptr_page?  immediate equal to the EXTP page of such a far object (candidate)
   C166CC_ANN=0 switches them off. <base> is the object's address in this SW_VERSION; the linker accepts a candidate only when the value matches it. */
static void unit_anns(char **lines, int nlines) {
    char buf[512], last[64] = "";
    int i, k;
    if (!F.ANNOT) return;
    for (i = 0; i < nlines; i++) {
        unsigned toff = 0, idx = 0;
        char tsym[64], lab[128], ann_name[80];
        int near, j;
        if (strncmp(lines[i], "; SWTAB ", 8) != 0) continue;
        if (sscanf(lines[i], "; SWTAB %63s %u %127s", tsym, &idx, lab) != 3) continue;
        if (strcmp(tsym, last) == 0) continue;
        snprintf(last, sizeof last, "%s", tsym);
        if (strncmp(tsym, "swtab_", 6) == 0) {
            near = 0xFFFF;
            snprintf(ann_name, sizeof ann_name, "%s", tsym);
        } else {
            if (sscanf(tsym, "%x", &toff) != 1) continue;
            near = swtab_near(toff);
            if (near < 0) continue;
            snprintf(ann_name, sizeof ann_name, "swtab_%05X", toff);
        }
        for (j = i - 1; j >= 0; j--) {
            const char *t = trim_line(lines[j], buf, sizeof buf);
            if (imm_operand(t, 1) == near) {
                fprintf(stdout, "ANN %d imm_near %X %s 0 -\n", j, near, ann_name);
                break;
            }
        }
    }
    if (!u_fn || u_fn->naddr_imm == 0) return;
    for (i = 0; i < nlines; i++) {
        const char *t = trim_line(lines[i], buf, sizeof buf);
        int v;
        if (!*t || t[0] == ';' || t[strlen(t) - 1] == ':') continue;
        v = imm_operand(t, 0);
        if (v < 0) continue;
        /* first record for a value wins, offset halves before page halves of the same object */
        for (k = 0; k < u_fn->naddr_imm; k++) {
            const AddrImm *a = &u_fn->addr_imm[k];
            if ((a->val & 0xFFFF) == v) {
                int base = name_base(a->nm);
                if (a->has_pg) fprintf(stdout, "ANN %d imm_addr? %X %s %X", i, v, a->nm, a->pg);
                else fprintf(stdout, "ANN %d imm_addr? %X %s -", i, v, a->nm);
                if (base >= 0) fprintf(stdout, " %X\n", base);
                else fprintf(stdout, " -\n");
                break;
            }
            if (a->has_pg && a->pg == v) {
                int base = name_base(a->nm);
                fprintf(stdout, "ANN %d farptr_page? %X %s -", i, v, a->nm);
                if (base >= 0) fprintf(stdout, " %X\n", base);
                else fprintf(stdout, " -\n");
                break;
            }
        }
    }
}

static int u_run = -1;
static void unit_ok(int off, const unsigned char *code, int len, char **lines, int nlines, int asm_lines) {
    int i, nl = 0, k;
    volatile int nw = 0, nt = 0;
    char **lnames = NULL;
    int *lpcs = NULL;
    int addrs[1024];
    unsigned words[1024];
    char tsym[256][64];
    unsigned idx[256];
    char lab[256][128];
    volatile int raised = 0;
    volatile int org;
    if (!emit_units) return;
    fprintf(stdout,
            "BEGIN\nfile %s\nlang %s\nname %s\nshown %s\noff %X\nstatus OK\nerr\n",
            u_file, u_lang, u_name, u_shown, off);
    if (u_run >= 0) fprintf(stdout, "run %X\n", u_run);
    if (!asm_lines) fprintf(stdout, "dpp %X %X %X %X\n", DPP[0], DPP[1], DPP[2], DPP[3]);
    fprintf(stdout, "nbytes %d\ncode ", len);
    org = u_run >= 0 ? u_run : off;         /* labels and jump-table words at the run address */
    for (i = 0; i < len; i++) fprintf(stdout, "%02X", code[i]);
    fprintf(stdout, "\nnlines %d\n", nlines);
    for (i = 0; i < nlines; i++)
        if (strcmp(lines[i], "; voidret")) fprintf(stdout, "|%s\n", lines[i]);
    if (!asm_lines) {
        CC_TRY(jf) {
            cc_layout_labels(lines, nlines, org, &lnames, &lpcs, &nl);
            nw = cc_swtab_words(lines, nlines, org, addrs, words, 1024);
        } CC_CATCH(jf) {
            raised = 1;
        } CC_END;
        if (!raised) {
            for (i = 0; i < nlines && nt < 256; i++) {
                if (strncmp(lines[i], "; SWTAB ", 8) != 0) continue;
                if (sscanf(lines[i], "; SWTAB %63s %u %127s", tsym[nt], &idx[nt], lab[nt]) == 3)
                    nt++;
            }
        }
    } else {
        CC_TRY(jf) {
            cc_layout_labels(lines, nlines, org, &lnames, &lpcs, &nl);
            for (i = 0; i < nlines && nt < 256; i++)
                if (strncmp(lines[i], "; SWTAB ", 8) == 0 &&
                    sscanf(lines[i], "; SWTAB %63s %u %127s", tsym[nt], &idx[nt], lab[nt]) == 3)
                    nt++;
            if (nt) nw = cc_swtab_words(lines, nlines, org, addrs, words, 1024);
        } CC_CATCH(jf) {
            raised = 1;
        } CC_END;
    }
    if (raised) {
        fprintf(stderr, "ERROR %s labels: %s\n", u_shown, cc_errmsg);
        for (i = 0; i < nl; i++) free(lnames[i]);
        free(lnames);
        free(lpcs);
        lnames = NULL;
        lpcs = NULL;
        nl = 0;
        nw = 0;
        nt = 0;
    }
    fprintf(stdout, "nlabs %d\n", nl);
    for (i = 0; i < nl; i++) fprintf(stdout, "LAB %s %X\n", lnames[i], lpcs[i]);
    fprintf(stdout, "ntabs %d\n", nt);
    for (k = 0; k < nt; k++)
        fprintf(stdout, "TAB %s %u %s %X\n", tsym[k], idx[k], lab[k], k < nw ? words[k] : 0);
    if (!asm_lines) unit_anns(lines, nlines);
    else if (F.ANNOT)                         /* label-valued immediates of hand-written assembly (cc_asm_symbols) */
        for (i = 0; i < nlines; i++) {
            const char *c = strstr(lines[i], "; IMMCODE ");
            const char *h = strchr(lines[i], '#');
            unsigned v = 0, at = 0;
            char lb[128];
            if (!c || !h || sscanf(h + 1, "0x%x", &v) != 1 || sscanf(c + 10, "%127s", lb) != 1) continue;
            if (sscanf(c + 10, "%*s %x", &at) == 1)        /* the label's address: its segment may not be this one */
                fprintf(stdout, "ANN %d imm_code %X %s 0 %X\n", i, v, lb, at);
            else
                fprintf(stdout, "ANN %d imm_code %X %s 0 -\n", i, v, lb);
        }
    fprintf(stdout, "END\n");
    for (i = 0; i < nl; i++) free(lnames[i]);
    free(lnames);
    free(lpcs);
}

/* 0 placed address, 1 skip (no counterpart), 2 error already logged. */
static int target_of(const char *name, int *off) {
    volatile int raised = 0;
    volatile int o = 0;
    CC_TRY(jf) {
        int s = 0, o16 = 0, oo = 0;
        cc_func_load(name, &oo, &s, &o16);
        o = oo;
    } CC_CATCH(jf) {
        raised = 1;
    } CC_END;
    if (raised) {
        if (strstr(cc_errmsg, "NoCounterpart")) return 1;
        fprintf(stderr, "ERROR %s: %s\n", name, cc_errmsg);
        nerr++;
        return 2;
    }
    *off = (int)o;
    return 0;
}

static void shown_name(char *dst, size_t n, const char *name, int off, int ver) {
    if (ver == 430069 || F.CANONICAL_IMAGE_NAMES) snprintf(dst, n, "%s", name);
    else snprintf(dst, n, "f_%05X", off);
}

static void place_code(const char *shown, int off, unsigned char *code, int len) {
    int pn = 0, nw, k;
    char **pl;
    int addrs[1024];
    unsigned words[1024];
    volatile int raised = 0;
    if (!place(shown, off, code, len)) return;
    nfunc++;
    pl = cc_prepared_lines(&pn);
    CC_TRY(jf) {
        nw = cc_swtab_words(pl, pn, off, addrs, words, 1024);
    } CC_CATCH(jf) {
        raised = 1;
        nw = 0;
    } CC_END;
    if (raised) {
        fprintf(stderr, "ERROR %s swtab: %s\n", shown, cc_errmsg);
        nerr++;
        return;
    }
    for (k = 0; k < nw; k++) {
        unsigned char b[2];
        char nm[128];
        if (addrs[k] < 0) continue;
        b[0] = (unsigned char)(words[k] & 0xFF);
        b[1] = (unsigned char)((words[k] >> 8) & 0xFF);
        snprintf(nm, sizeof nm, "%s swtab", shown);
        place(nm, addrs[k], b, 2);
    }
}

/* The jump-table words of a hand-written unit ("; SWTAB" records from .swtab blocks), as place_code does for C. */
static void asm_tables(const char *shown, int off, char **lines, int n) {
    volatile int nw = 0;
    int k, i, has = 0;
    int addrs[1024];
    unsigned words[1024];
    volatile int raised = 0;
    for (i = 0; i < n; i++) if (strncmp(lines[i], "; SWTAB ", 8) == 0) has = 1;
    if (!has) return;
    CC_TRY(jf) {
        nw = cc_swtab_words(lines, n, off, addrs, words, 1024);
    } CC_CATCH(jf) {
        raised = 1;
    } CC_END;
    if (raised) {
        fprintf(stderr, "ERROR %s swtab: %s\n", shown, cc_errmsg);
        nerr++;
        return;
    }
    for (k = 0; k < nw; k++) {
        unsigned char b[2];
        char nm[128];
        if (addrs[k] < 0) continue;
        b[0] = (unsigned char)(words[k] & 0xFF);
        b[1] = (unsigned char)((words[k] >> 8) & 0xFF);
        snprintf(nm, sizeof nm, "%s swtab", shown);
        place(nm, addrs[k], b, 2);
    }
}

/* Record the labels of an assembled unit for `#LABEL` operands of the later units of the same file. */
static void note_labels(char **lines, int n, int off) {
    char **volatile fn = NULL;
    int *volatile fp = NULL;
    volatile int fk = 0;
    int q;
    CC_TRY(jf) {
        char **a = NULL;
        int *b = NULL, k = 0;
        cc_layout_labels(lines, n, off, &a, &b, &k);
        fn = a;
        fp = b;
        fk = k;
        cc_asm_file_labels(a, b, k);
    } CC_CATCH(jf) {
    } CC_END;
    for (q = 0; q < fk; q++) free(fn[q]);
    free(fn);
    free(fp);
}

static void compile_c_in(const char *dir, int ver, int optional) {
    int n = 0, i;
    char **paths = dir_files_opt(dir, ".c", &n, optional);
    for (i = 0; i < n; i++) {
        FileResult fr = cc_compile_file(paths[i], NULL);
        const char *base = strrchr(paths[i], '/');
        volatile int k;
        base = base ? base + 1 : paths[i];
        u_file = paths[i];
        u_lang = "C";
        if (fr.err) {
            fprintf(stderr, "ERROR %s: %s\n", base, fr.err);
            u_name = "-";
            u_shown = "-";
            unit_status("FILEERR", fr.err, 0);
            nerr++;
            free(fr.fn);
            continue;
        }
        for (k = 0; k < fr.n; k++) {
            char shown[64];
            unsigned char *code = NULL;
            int len = 0, off = 0, tr;
            char ebuf[256];
            volatile int raised = 0;
            volatile int arc = 0;
            u_name = fr.fn[k].name ? fr.fn[k].name : "-";
            u_shown = u_name;
            if (fr.fn[k].err) {
                fprintf(stderr, "ERROR %s %s: %s\n", base, fr.fn[k].name,
                        fr.fn[k].errmsg ? fr.fn[k].errmsg : "CCError");
                unit_status("CCERR", fr.fn[k].errmsg ? fr.fn[k].errmsg : "CCError", 0);
                nerr++;
                continue;
            }
            tr = target_of(fr.fn[k].name, &off);
            if (tr == 1) {
                unit_status("ABSENT", cc_errmsg, 0);
                continue;
            }
            if (tr) {
                unit_status("UNGUARDED", cc_errmsg, 0);
                continue;
            }
            shown_name(shown, sizeof shown, fr.fn[k].name, off, ver);
            u_shown = shown;
            CC_TRY(jf) {
                arc = cc_assemble_lines(fr.fn[k].lines, fr.fn[k].nlines, fr.fn[k].run >= 0 ? fr.fn[k].run : off, &code,
                                        &len, ebuf, sizeof ebuf);
            } CC_CATCH(jf) {
                raised = 1;
            } CC_END;
            if (raised) {
                fprintf(stderr, "ERROR %s %s: assemble: %s\n", base, shown, cc_errmsg);
                unit_status("ASMERR", cc_errmsg, off);
                nerr++;
                free(code);
                continue;
            }
            if (arc != 0) {
                fprintf(stderr, "ERROR %s %s: assemble: %s\n", base, shown, ebuf);
                unit_status("ASMERR", ebuf, off);
                nerr++;
                free(code);
                continue;
            }
            place_code(shown, off, code, len);
            {
                int pn = 0;
                char **pl = cc_prepared_lines(&pn);
                u_fn = &fr.fn[k];
                u_run = fr.fn[k].run;
                unit_ok(off, code, len, pl, pn, 0);
                u_run = -1;
                u_fn = NULL;
            }
            free(code);
        }
        free(fr.fn);
    }
    for (i = 0; i < n; i++) free(paths[i]);
    free(paths);
}

static int hexup(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F');
}

static int func_label(const char *line, char *name, int *native) {
    int i;
    if ((line[0] != 'f' && line[0] != 'n') || line[1] != '_') return 0;   /* f_ program area, n_ boot area */
    for (i = 0; i < 5; i++) if (!hexup(line[2 + i])) return 0;
    if (line[7] != ':') return 0;
    {
        const char *s = line + 8;
        while (*s == ' ' || *s == '\t') s++;
        *native = 0;
        if (strncmp(s, ";native", 7) == 0) {
            *native = 1;
            s += 7;
            while (*s == ' ' || *s == '\t') s++;
        }
        if (*s && *s != '\r') return 0;
    }
    memcpy(name, line, 7);
    name[7] = 0;
    return 1;
}

static int skip_asm_line(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return !*s || *s == '\r' || *s == ';';
}

typedef struct {
    char name[16];
    int native;
    char **lines;
    int n, cap;
} AFn;

static void afn_add(AFn *f, char *line) {
    if (f->n == f->cap) {
        f->cap = f->cap ? f->cap * 2 : 16;
        f->lines = realloc(f->lines, (size_t)f->cap * sizeof(char *));
    }
    f->lines[f->n++] = line;
}

static char *join_asm(AFn *f) {
    size_t cap = 64, o = 0;
    int i;
    char *volatile b = malloc(cap);
    b[0] = 0;
    for (i = 0; i < f->n; i++) {
        size_t L = strlen(f->lines[i]);
        while (cap < o + L + 2) {
            cap *= 2;
            b = realloc(b, cap);
        }
        memcpy(b + o, f->lines[i], L);
        o += L;
        b[o++] = '\n';
        b[o] = 0;
    }
    return b;
}

static int break_lines(char *s, char ***out) {
    int n = 1, k = 0;
    char *p;
    for (p = s; *p; p++) if (*p == '\n') n++;
    *out = malloc((size_t)n * sizeof(char *));
    if (!*out) return 0;
    (*out)[k++] = s;
    for (p = s; *p; p++) {
        if (*p == '\n') {
            *p = 0;
            (*out)[k++] = p + 1;
        }
    }
    while (k > 0 && (*out)[k - 1][0] == 0) k--;
    return k;
}

/* First pass over an assembly file: assemble each unit quietly, with labels of units not seen yet read as 0, and
   record its labels, so that `#LABEL` may name a label of any unit of the file (cc_asm_collect). */
static void collect_labels(AFn *fns, int nf, int ver) {
    int fi;
    for (fi = 0; fi < nf; fi++) {
        char *volatile body = join_asm(&fns[fi]);
        char *volatile tr = NULL;
        char *volatile st = NULL;
        volatile int bad = 0;
        volatile int off = 0;
        unsigned char *code = NULL;
        int len = 0;
        char ebuf[256];
        CC_TRY(jf) {
            if (F.NATIVE_ASM_LABEL_ADDRESSES && fns[fi].native) {
                off = (int)strtol(fns[fi].name + 2, NULL, 16);
            } else {
                int s = 0, o16 = 0, oo = 0;
                cc_func_load(fns[fi].name, &oo, &s, &o16);
                off = oo;
            }
            if (ver != 430069 && !fns[fi].native) tr = cc_asm_translate(body);
            cc_asm_collect = 1;
            st = cc_asm_symbols(tr ? tr : body, off);
        } CC_CATCH(jf) {
            bad = 1;
        } CC_END;
        cc_asm_collect = 0;
        if (!bad && c166_assemble(st, off, &code, &len, ebuf, sizeof ebuf) == 0) {
            char **split = NULL;
            int un = break_lines(st, &split);
            note_labels(split, un, off);
            free(split);
        }
        free(code);
        free(st);
        free(tr);
        free(body);
    }
}


static void compile_asm_in(const char *dir, const char *sub, int ver, int optional) {
    int n = 0, i;
    char **paths;
    sym_load_dir(dir);
    cc_vmap_boot_source(strstr(sub, "boot/asm") != NULL);
    cc_vmap_load(ver);
    paths = dir_files_opt(sub, ".s", &n, optional);
    for (i = 0; i < n; i++) {
        char *volatile raw = read_all(paths[i]);
        char *volatile txt;
        const char *base;
        volatile int raised = 0;
        char *volatile pre = NULL;
        char *scan;
        AFn *volatile fns = NULL;
        volatile int nf = 0, ncap = 0, fi;
        if (!raw) {
            fprintf(stderr, "ERROR %s: cannot read\n", paths[i]);
            u_file = paths[i];
            u_lang = "asm";
            u_name = "-";
            u_shown = "-";
            unit_status("FILEERR", "cannot read", 0);
            nerr++;
            continue;
        }
        base = strrchr(paths[i], '/');
        base = base ? base + 1 : paths[i];
        u_file = paths[i];
        u_lang = "asm";
        cc_asm_file_labels(NULL, NULL, -1);
        txt = cc_asm_text(raw);
        if (strstr(raw, "#if")) {
            CC_TRY(jf) {
                pre = cc_asm_preprocess(txt, ver);
            } CC_CATCH(jf) {
                raised = 1;
            } CC_END;
            if (raised) {
                fprintf(stderr, "ERROR asm/%s: %s\n", base, cc_errmsg);
                u_name = "-";
                u_shown = "-";
                unit_status("FILEERR", cc_errmsg, 0);
                nerr++;
                free(txt);
                free(raw);
                continue;
            }
            free(txt);
            txt = (char *)pre;
        }
        scan = txt;
        while (scan && *scan) {
            char *nl = strchr(scan, '\n');
            char name[16];
            int native = 0;
            if (nl) *nl = 0;
            if (func_label(scan, name, &native)) {
                if (nf == ncap) {
                    ncap = ncap ? ncap * 2 : 8;
                    fns = realloc(fns, (size_t)ncap * sizeof *fns);
                }
                memset(&fns[nf], 0, sizeof fns[nf]);
                snprintf(fns[nf].name, sizeof fns[nf].name, "%s", name);
                fns[nf].native = native;
                nf++;
            } else if (nf && !skip_asm_line(scan)) {
                afn_add(&fns[nf - 1], scan);
            }
            if (!nl) break;
            scan = nl + 1;
        }
        collect_labels(fns, nf, ver);
        for (fi = 0; fi < nf; fi++) {
            char *volatile body = join_asm(&fns[fi]);
            char *volatile use = body;
            unsigned char *code = NULL;
            int len = 0, off = 0, tr;
            char ebuf[256], shown[64];
            char *volatile translated = NULL;
            volatile int raised2 = 0;
            char *volatile trtxt = NULL;
            u_name = fns[fi].name;
            u_shown = fns[fi].name;
            if (ver != 430069 && !fns[fi].native) {
                CC_TRY(jf) {
                    trtxt = cc_asm_translate(body);
                } CC_CATCH(jf) {
                    raised2 = 1;
                } CC_END;
                if (raised2) {
                    fprintf(stderr, "ERROR asm/%s %s: %s\n", base, fns[fi].name, cc_errmsg);
                    unit_status("ASMERR", cc_errmsg, 0);
                    nerr++;
                    free(body);
                    free(fns[fi].lines);
                    continue;
                }
                translated = (char *)trtxt;
                use = translated;
            }
            if (F.NATIVE_ASM_LABEL_ADDRESSES && fns[fi].native) {
                off = (int)strtol(fns[fi].name + 2, NULL, 16);
                tr = 0;
            } else {
                tr = target_of(fns[fi].name, &off);
            }
            if (tr) {
                unit_status(tr == 1 ? "ABSENT" : "UNGUARDED", cc_errmsg, 0);
                free(body);
                free(translated);
                free(fns[fi].lines);
                continue;
            }
            shown_name(shown, sizeof shown, fns[fi].name, off, ver);
            u_shown = shown;
            {
                volatile int raised3 = 0;
                char *volatile stxt = NULL;
                CC_TRY(jf) {
                    stxt = cc_asm_symbols(use, off);
                } CC_CATCH(jf) {
                    raised3 = 1;
                } CC_END;
                if (raised3) {
                    fprintf(stderr, "ERROR asm/%s %s: %s\n", base, shown, cc_errmsg);
                    unit_status("ASMERR", cc_errmsg, off);
                    nerr++;
                    free(body);
                    free(translated);
                    free(fns[fi].lines);
                    continue;
                }
                free(translated);
                translated = (char *)stxt;
                use = translated;
            }
            if (c166_assemble(use, off, &code, &len, ebuf, sizeof ebuf) != 0) {
                fprintf(stderr, "ERROR asm/%s %s: assemble: %s\n", base, shown, ebuf);
                unit_status("ASMERR", ebuf, off);
                nerr++;
            } else {
                char **ul = fns[fi].lines;
                char **split = NULL;
                int un = fns[fi].n;
                if (translated) {
                    un = break_lines(translated, &split);
                    ul = split;
                }
                if (place(shown, off, code, len)) nfunc++;
                asm_tables(shown, off, ul, un);
                note_labels(ul, un, off);
                unit_ok(off, code, len, ul, un, 1);
                free(split);
            }
            free(code);
            free(body);
            free(translated);
            free(fns[fi].lines);
        }
        free(fns);
        free(txt);
        free(raw);
    }
    for (i = 0; i < n; i++) free(paths[i]);
    free(paths);
}

/* The program in dir and the boot sector in dir/boot: C files, then the hand-written assembly of each. */
static void compile_c(const char *dir, int ver) {
    char sub[1024];
    compile_c_in(dir, ver, 0);
    snprintf(sub, sizeof sub, "%s/boot", dir);
    compile_c_in(sub, ver, 1);
}

static void compile_asm(const char *dir, int ver) {
    char sub[1024];
    snprintf(sub, sizeof sub, "%s/asm", dir);
    compile_asm_in(dir, sub, ver, emit_units);
    snprintf(sub, sizeof sub, "%s/boot/asm", dir);
    compile_asm_in(dir, sub, ver, 1);
}

static int ver_now(void) {
    return F.SW_VERSION ? F.SW_VERSION : 430069;
}

static void build_reset(void) {
    nfunc = 0;
    nerr = 0;
    memset(img, 0xFF, sizeof img);
    memset(wrote, 0, sizeof wrote);
}

int cc_build_image(const char *out, const char *dir) {
    int ver = ver_now(), placed = 0, i;
    FILE *f;
    emit_units = 0;
    build_reset();
    compile_c(dir, ver);
    compile_asm(dir, ver);
    f = fopen(out, "wb");
    if (!f) {
        fprintf(stderr, "cannot write %s\n", out);
        return 1;
    }
    if (fwrite(img, 1, CODE_END, f) != CODE_END) {
        fclose(f);
        return 1;
    }
    fclose(f);
    for (i = 0; i < CODE_END; i++) placed += wrote[i];
    printf("SW_VERSION %d: %d functions, %d bytes placed, %d bytes left 0xFF\n",
           ver, nfunc, placed, CODE_END - placed);
    return nerr ? 1 : 0;
}

int cc_build_units(const char *dir) {
    int ver = ver_now();
    emit_units = 1;
    build_reset();
    compile_c(dir, ver);
    compile_asm(dir, ver);
    return nerr ? 1 : 0;
}

/* CDATA: the initialised data objects of DIR's C files, in the linker's object language, on stdout */
extern int cc_data_file(const char *path, FILE *out);
int cc_build_cdata(const char *dir) {
    int n = 0, i, bad = 0;
    char **paths = dir_files_opt(dir, ".c", &n, 0);
    for (i = 0; i < n; i++) bad |= cc_data_file(paths[i], stdout);
    return bad;
}
