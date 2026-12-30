/* Byte comparison with an R8..R15 word register variable narrowed on the LHS and a call on
   the RHS must copy the R8..R15 variable to a byte-capable scratch register (R0..R7) before
   emitting cmpb, rather than attempting to format rl8..rl15. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_C000, v_C001;
extern uint8 f_20000(void);

void f_10000(void) {
    uint16 r9, r8;
    r9 = v_C000;
    r8 = f_20000();
    if ((uint8)r8 <= f_20000())
        v_C001 = (uint8)r9;
}
