#include "c166cc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int cc_build_image(const char *out, const char *dir);
extern int cc_build_units(const char *dir);
extern void sym_load_dir(const char *dir);
extern void sym_print_binds(FILE *out);
extern int cc_build_cdata(const char *dir);

static void usage(void) {
    fprintf(stderr, "usage: c166cc [opts] file.c [--func name] | c166cc [opts] --image out.bin [dir] | c166cc [opts] --units [dir] | c166cc --binds [dir] | c166cc --cdata dir\n");
}

int main(int argc, char **argv) {
    const char *path = NULL, *only = NULL;
    const char *mode = NULL, *mode_arg1 = NULL, *mode_arg2 = NULL;
    FileResult fr;
    int i, a;
    flags_load();
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--dpp") == 0 && a + 1 < argc) {
            cc_opt_add_dpp(NULL, argv[++a]);
        } else if (strcmp(argv[a], "--icall") == 0 && a + 1 < argc) {
            cc_opt_set_icall(NULL, (int)strtol(argv[++a], NULL, 0));
        } else if (strcmp(argv[a], "--far-long-helper") == 0 && a + 1 < argc) {
            cc_opt_set_far_long_helper(NULL, (int)strtol(argv[++a], NULL, 0));
        } else if (strcmp(argv[a], "--no-fark2") == 0) {
            cc_opt_set_no_fark2(NULL);
        } else if (strcmp(argv[a], "--no-xrnp") == 0) {
            cc_opt_set_no_xrnp(NULL);
        } else if (strcmp(argv[a], "--no-uclim2") == 0) {
            cc_opt_set_no_uclim2(NULL);
        } else if (strcmp(argv[a], "--no-bytezext") == 0) {
            cc_opt_set_no_bytezext(NULL);
        } else if (strcmp(argv[a], "--mulk3") == 0) {
            F.MULK3 = 1;
        } else if (flags_option_is_known(argv[a])) {
            a += flags_option_record(argc, argv, a, NULL) - 1;
        } else if (strcmp(argv[a], "--run") == 0 && a + 1 < argc) {
            cc_opt_add_run(NULL, argv[++a]);
        } else if (strcmp(argv[a], "--file-flags") == 0 && a + 1 < argc) {
            cc_opt_load_file_flags(argv[++a]);
        } else if (strcmp(argv[a], "--image") == 0 && a + 1 < argc) {
            mode = "--image";
            mode_arg1 = argv[++a];
            if (a + 1 < argc && argv[a + 1][0] != '-') mode_arg2 = argv[++a];
        } else if (strcmp(argv[a], "--units") == 0) {
            mode = "--units";
            if (a + 1 < argc && argv[a + 1][0] != '-') mode_arg1 = argv[++a];
        } else if (strcmp(argv[a], "--cdata") == 0 && a + 1 < argc) {
            mode = "--cdata";
            mode_arg1 = argv[++a];
        } else if (strcmp(argv[a], "--binds") == 0) {
            mode = "--binds";
            if (a + 1 < argc && argv[a + 1][0] != '-') mode_arg1 = argv[++a];
        } else if (strcmp(argv[a], "--func") == 0 && a + 1 < argc) {
            only = argv[++a];
        } else if (!path && argv[a][0] != '-') {
            path = argv[a];
        } else {
            usage();
            return 2;
        }
    }
    if (mode) {
        if (strcmp(mode, "--image") == 0)
            return cc_build_image(mode_arg1, mode_arg2 ? mode_arg2 : (path ? path : "src/ms43"));
        if (strcmp(mode, "--units") == 0)
            return cc_build_units(mode_arg1 ? mode_arg1 : (path ? path : "src/ms43"));
        if (strcmp(mode, "--cdata") == 0)
            return cc_build_cdata(mode_arg1 ? mode_arg1 : path);
        if (strcmp(mode, "--binds") == 0) {
            sym_load_dir(mode_arg1 ? mode_arg1 : (path ? path : "src/ms43"));
            sym_print_binds(stdout);
            return 0;
        }
    }
    if (!path) {
        usage();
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
            if (strcmp(fr.fn[i].lines[k], "; voidret"))
                printf("%s\n", fr.fn[i].lines[k]);
    }
    return 0;
}
