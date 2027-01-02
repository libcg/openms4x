#define _POSIX_C_SOURCE 200809L
#include "c166cc.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Version address table. Absent for SW_VERSION 430069. */

static int on;
static int ready;
static Map code_m, data_m, imm_m, bits_m, native_m, none_m, ext_ram_m, xram_m;

static void maps_reset(void) {
    if (!ready) {
        map_init(&code_m);
        map_init(&data_m);
        map_init(&imm_m);
        map_init(&bits_m);
        map_init(&native_m);
        map_init(&none_m);
        map_init(&ext_ram_m);
        map_init(&xram_m);
        ready = 1;
    } else {
        map_clear(&code_m);
        map_clear(&data_m);
        map_clear(&imm_m);
        map_clear(&bits_m);
        map_clear(&native_m);
        map_clear(&none_m);
        map_clear(&ext_ram_m);
        map_clear(&xram_m);
    }
}

static void skip_ws(const char **p) {
    while (**p && isspace((unsigned char)**p)) (*p)++;
}

static void bad_map(void) { cc_raise("bad version map"); }

static char *parse_str(const char **p) {
    const char *s;
    size_t n = 0, cap = 64;
    char *o;
    skip_ws(p);
    if (**p != '"') bad_map();
    (*p)++;
    o = malloc(cap);
    if (!o) cc_raise("out of memory");
    s = *p;
    while (*s && *s != '"') {
        char c = *s++;
        if (c == '\\' && *s) c = *s++;
        if (n + 2 > cap) {
            cap *= 2;
            o = realloc(o, cap);
            if (!o) cc_raise("out of memory");
        }
        o[n++] = c;
    }
    if (*s != '"') bad_map();
    o[n] = 0;
    *p = s + 1;
    return o;
}

static void skip_value(const char **p);

static void skip_object(const char **p) {
    skip_ws(p);
    if (**p != '{') bad_map();
    (*p)++;
    skip_ws(p);
    if (**p == '}') { (*p)++; return; }
    for (;;) {
        free(parse_str(p));
        skip_ws(p);
        if (**p != ':') bad_map();
        (*p)++;
        skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; return; }
        bad_map();
    }
}

static void skip_array(const char **p) {
    skip_ws(p);
    if (**p != '[') bad_map();
    (*p)++;
    skip_ws(p);
    if (**p == ']') { (*p)++; return; }
    for (;;) {
        skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == ']') { (*p)++; return; }
        bad_map();
    }
}

static void skip_value(const char **p) {
    skip_ws(p);
    if (**p == '"') { free(parse_str(p)); return; }
    if (**p == '{') { skip_object(p); return; }
    if (**p == '[') { skip_array(p); return; }
    if (**p == '-' || isdigit((unsigned char)**p)) {
        if (**p == '-') (*p)++;
        while (isxdigit((unsigned char)**p) || **p == '.' || **p == '+' || **p == 'e' || **p == 'E') (*p)++;
        return;
    }
    if (!strncmp(*p, "true", 4) || !strncmp(*p, "null", 4)) { *p += 4; return; }
    if (!strncmp(*p, "false", 5)) { *p += 5; return; }
    bad_map();
}

static void put_hex(Map *m, const char *ks, const char *vs) {
    char key[16];
    int k = (int)strtol(ks, NULL, 16);
    int v = (int)strtol(vs, NULL, 16);
    snprintf(key, sizeof key, "%X", k);
    map_put_int(m, key, v);
    if (m == &data_m && k >= 0xC000 && k < 0xF000 && v >= 0xF600 && v < 0xFE00) {
        char vkey[16];
        snprintf(vkey, sizeof vkey, "%X", v);
        set_add(&ext_ram_m, vkey);
        if (k >= 0xE000 && k < 0xE800) set_add(&xram_m, vkey);
    }
}

static void parse_hex_obj(const char **p, Map *m) {
    skip_ws(p);
    if (**p != '{') bad_map();
    (*p)++;
    skip_ws(p);
    if (**p == '}') { (*p)++; return; }
    for (;;) {
        char *k = parse_str(p);
        char *v;
        skip_ws(p);
        if (**p != ':') bad_map();
        (*p)++;
        v = parse_str(p);
        put_hex(m, k, v);
        free(k);
        free(v);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; return; }
        bad_map();
    }
}

static void parse_bits_obj(const char **p) {
    skip_ws(p);
    if (**p != '{') bad_map();
    (*p)++;
    skip_ws(p);
    if (**p == '}') { (*p)++; return; }
    for (;;) {
        char *k = parse_str(p);
        char *v;
        skip_ws(p);
        if (**p != ':') bad_map();
        (*p)++;
        v = parse_str(p);
        map_put(&bits_m, k, cc_strdup(v));
        free(k);
        free(v);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; return; }
        bad_map();
    }
}

static void parse_str_array(const char **p, Map *as_set, int drop_code, int drop_data) {
    skip_ws(p);
    if (**p != '[') bad_map();
    (*p)++;
    skip_ws(p);
    if (**p == ']') { (*p)++; return; }
    for (;;) {
        char *k = parse_str(p);
        char key[16];
        snprintf(key, sizeof key, "%X", (int)strtol(k, NULL, 16));
        if (as_set) set_add(as_set, key);
        if (drop_code) map_del(&code_m, key);
        if (drop_data) {
            map_del(&data_m, key);
            set_add(&none_m, key);
        }
        free(k);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == ']') { (*p)++; return; }
        bad_map();
    }
}

static void parse_root(const char *text, int fix) {
    const char *p = text;
    skip_ws(&p);
    if (*p != '{') bad_map();
    p++;
    skip_ws(&p);
    if (*p == '}') return;
    for (;;) {
        char *k = parse_str(&p);
        skip_ws(&p);
        if (*p != ':') bad_map();
        p++;
        if (!strcmp(k, "code")) parse_hex_obj(&p, &code_m);
        else if (!strcmp(k, "data")) parse_hex_obj(&p, &data_m);
        else if (!strcmp(k, "imm")) parse_hex_obj(&p, &imm_m);
        else if (!strcmp(k, "bits")) parse_bits_obj(&p);
        else if (!strcmp(k, "native_code") && !fix) parse_str_array(&p, &native_m, 0, 0);
        else if (!strcmp(k, "code_drop")) parse_str_array(&p, NULL, 1, 0);
        else if (!strcmp(k, "data_drop")) parse_str_array(&p, NULL, 0, 1);
        else skip_value(&p);
        free(k);
        skip_ws(&p);
        if (*p == ',') { p++; continue; }
        if (*p == '}') return;
        bad_map();
    }
}

static int read_all(const char *path, char **out) {
    FILE *f = fopen(path, "rb");
    long n;
    char *b;
    if (!f) return 0;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return 0; }
    n = ftell(f);
    if (n < 0) { fclose(f); return 0; }
    rewind(f);
    b = malloc((size_t)n + 1);
    if (!b) { fclose(f); cc_raise("out of memory"); }
    if (n && fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); fclose(f); return 0; }
    b[n] = 0;
    fclose(f);
    *out = b;
    return 1;
}

/* Find ROOT/rel (cwd, or the directory three levels above this executable: src/c166cc/c166cc). */
static int locate(const char *rel, char *path, size_t cap) {
    char exe[400];
    char built[1024];
    ssize_t n;
    int wr;
    wr = snprintf(built, sizeof built, "%s", rel);
    if (wr > 0 && (size_t)wr < sizeof built && (size_t)wr < cap) {
        memcpy(path, built, (size_t)wr + 1);
        if (access(path, R_OK) == 0) return 1;
    }
    n = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (n > 0) {
        int i;
        exe[n] = 0;
        for (i = 0; i < 3; i++) {
            char *sl = strrchr(exe, '/');
            if (!sl) break;
            *sl = 0;
        }
        wr = snprintf(built, sizeof built, "%s/%s", exe, rel);
        if (wr > 0 && (size_t)wr < sizeof built && (size_t)wr < cap) {
            memcpy(path, built, (size_t)wr + 1);
            if (access(path, R_OK) == 0) return 1;
        }
    }
    return 0;
}

static void load_one(const char *rel, int fix, int required) {
    char path[512];
    char *text = NULL;
    if (!locate(rel, path, sizeof path)) {
        if (required) cc_raise("version map %s is missing", rel);
        return;
    }
    if (!read_all(path, &text)) cc_raise("cannot read %s", path);
    parse_root(text, fix);
    free(text);
}

/* 430070 pairs the 430037 boot sector with the 430056-era program: boot sources use the 430037 maps. */
static int boot_src;

void cc_vmap_boot_source(int is_boot) { boot_src = is_boot; }

void cc_vmap_load(int ver) {
    maps_reset();
    on = 0;
    if (flags_address_map) {
        load_one(flags_address_map, 0, 1);
        on = 1;
        return;
    }
    if (ver == 430069) return;
    if (ver == 430070 && boot_src) ver = 430037;
    if (ver == 430037) {
        load_one("link/v37-addrs.json", 0, 1);
        load_one("link/v37-derived.json", 1, 0);
    } else if (ver == 430056) {
        load_one("link/v56-addrs.json", 0, 1);
        load_one("link/v56-derived.json", 1, 0);
    } else if (ver == 430066) {
        load_one("link/v66-addrs.json", 0, 1);
        load_one("link/v56-derived.json", 1, 0);
    } else if (ver == 430064) {
        load_one("link/v64-addrs.json", 0, 1);
        load_one("link/v56-derived.json", 1, 0);
    } else if (ver == 430055) {
        load_one("link/v55-addrs.json", 0, 1);
        load_one("link/v55-derived.json", 1, 0);
    } else if (ver == 430070) {
        load_one("link/v70-addrs.json", 0, 1);
        load_one("link/v70-derived.json", 1, 0);
    } else if (F.DIRECT_FLASH_ADDRESSES || F.DPP3_EXTERNAL_RAM || F.CALIBRATION_DATA_PAGES ||
               F.LOW_CALIBRATION_SYMBOLS || F.NATIVE_ASM_LABEL_ADDRESSES || F.CANONICAL_IMAGE_NAMES) {
        return; /* Explicit memory layout; no address map was supplied. */
    } else {
        cc_raise("unsupported SW_VERSION %d (expected 430069, 430066, 430064, 430056, 430055, 430070 or 430037)", ver);
    }
    on = 1;
}

int cc_vmap_active(void) { return on; }

static void key_of(int v, char *buf, size_t cap) { snprintf(buf, cap, "%X", v); }

int cc_vmap_code(int off, const char *name) {
    char key[16];
    key_of(off, key, sizeof key);
    if (!on || set_has(&native_m, key)) return off;
    if (!map_has(&code_m, key))
        cc_raise("NoCounterpart: %s: no counterpart of 0x%05X in %d", name ? name : "", off, F.SW_VERSION);
    return map_int(&code_m, key, off);
}

void cc_vmap_data(int ph, int bit, int has_bit, const char *name, int *oph, int *obit) {
    char key[32];
    *oph = ph;
    *obit = bit;
    if (!on) return;
    if (has_bit) {
        const char *rep;
        snprintf(key, sizeof key, "%04X_%d", ph, bit);
        rep = map_get(&bits_m, key);
        if (rep) {
            unsigned w = 0;
            int b = 0;
            if (sscanf(rep, "%x_%d", &w, &b) == 2) {
                *oph = (int)w;
                *obit = b;
                return;
            }
        }
    }
    key_of(ph, key, sizeof key);
    if (set_has(&none_m, key))
        cc_raise("NoCounterpart: %s: variable 0x%05X has no counterpart in %d",
                 name ? name : "", ph, F.SW_VERSION);
    if (map_has(&data_m, key)) *oph = map_int(&data_m, key, ph);
}

char *cc_vmap_helper(int seg, int off16) {
    int f, ph;
    if (!on) return cc_strf("calls 0x%02X:0x%04X", seg & 0xFF, off16 & 0xFFFF);
    if (F.DIRECT_FLASH_ADDRESSES) {
        f = cc_vmap_code((seg << 16) | (off16 & 0xFFFF), "helper");
        ph = f;
    } else {
        f = cc_vmap_code(((seg << 16) | (off16 & 0xFFFF)) - (seg >= 8 ? 0x80000 : 0), "helper");
        ph = f < 0x10000 ? f : f + 0x80000;
    }
    return cc_strf("calls 0x%02X:0x%04X", (ph >> 16) & 0xFF, ph & 0xFFFF);
}

int cc_layout_ext_ram(int addr) {
    if (addr >= F.EXTERNAL_RAM_START && addr < F.EXTERNAL_RAM_END) return 1;
    if (on && addr >= 0xF600 && addr < 0xFE00) {
        char key[16];
        key_of(addr, key, sizeof key);
        if (set_has(&ext_ram_m, key)) return 1;
    }
    return 0;
}

int cc_layout_xram(int addr) {
    if (addr >= F.XRAM_START && addr < F.XRAM_END) return 1;
    if (on && addr >= 0xF600 && addr < 0xFE00) {
        char key[16];
        key_of(addr, key, sizeof key);
        if (set_has(&xram_m, key)) return 1;
    }
    return 0;
}

