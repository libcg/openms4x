/* BMASKRF: comparing two masked unsigned memory bytes evaluates RHS first (cmp r5, r4). */
typedef unsigned char uint8;
extern uint8 v_400FE, v_41050;
void f_20000(void);
void f_10000(void) {
    if ((v_400FE & 7) == (v_41050 & 2))
        f_20000();
}
