/* Older Tasking C166 toolchain (MS42 < 0110AB) does not jump-thread the merge jump of a
   boolean value materialization (mov rX, #1; jmpr L; Lf: mov rX, #0; L:) into a following
   unconditional jump (such as a loop break). Newer toolchains (>= 0110AB, MS43) do thread it. */
typedef unsigned char uint8;
typedef unsigned int uint16;

void f_2BF32(uint8 *a, uint8 *b, uint16 *t1, uint16 *t2) {
    while ((uint16)(*t1 - *t2) >= 10) {
        *t2 += 10;
        (*a)--;
        if (*a <= *b) {
            (void)(*a >= *b);
            break;
        }
    }
    *b = *a;
}
