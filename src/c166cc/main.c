#include "c166cc.h"
#include <stdio.h>
#include <string.h>

extern int cc_build_image(const char *out, const char *dir);
extern int cc_build_units(const char *dir);
extern void sym_load_dir(const char *dir);
extern void sym_print_binds(FILE *out);
extern int cc_build_cdata(const char *dir);

int main(int argc, char **argv) {
    const char *path = NULL, *only = NULL;
    FileResult fr;
    int i, a;
    flags_load();
    if (argc >= 3 && strcmp(argv[1], "--image") == 0)
        return cc_build_image(argv[2], argc >= 4 ? argv[3] : "src/ms43");
    if (argc >= 2 && strcmp(argv[1], "--units") == 0)
        return cc_build_units(argc >= 3 ? argv[2] : "src/ms43");
    if (argc >= 3 && strcmp(argv[1], "--cdata") == 0)
        return cc_build_cdata(argv[2]);
    if (argc >= 2 && strcmp(argv[1], "--binds") == 0) {
        sym_load_dir(argc >= 3 ? argv[2] : "src/ms43");
        sym_print_binds(stdout);
        return 0;
    }
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--func") == 0 && a + 1 < argc) {
            only = argv[++a];
            continue;
        }
        if (!path) { path = argv[a]; continue; }
        fprintf(stderr, "usage: c166cc file.c [--func name] | c166cc --image out.bin [dir] | c166cc --units [dir] | c166cc --binds [dir] | c166cc --cdata dir\n");
        return 2;
    }
    if (!path) {
        fprintf(stderr, "usage: c166cc file.c [--func name] | c166cc --image out.bin [dir] | c166cc --units [dir] | c166cc --binds [dir] | c166cc --cdata dir\n");
        return 2;
    }
    fr = cc_compile_file(path, only);
    if (fr.err) {
        fprintf(stderr, "c166cc: %s\n", fr.err);
        return 1;
    }
    for (i = 0; i < fr.n; i++) {
        int k;
        printf("=== %s\n", fr.fn[i].name);
        if (fr.fn[i].err) {
            printf("ERROR %s\n", fr.fn[i].errmsg ? fr.fn[i].errmsg : "CCError");
            continue;
        }
        for (k = 0; k < fr.fn[i].nlines; k++)
            printf("%s\n", fr.fn[i].lines[k]);
    }
    return 0;
}
