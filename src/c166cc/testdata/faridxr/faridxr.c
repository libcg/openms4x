/* FARIDXR: indexing a far_uint8* by a 16-bit register variable evaluates base first and adds the index register directly. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned char _far far_uint8;
extern far_uint8 * fv_0E45A;
extern uint8 i_F8FA;
void f_20000(void);
void f_10000(void) {
    uint16 i;
    far_uint8 *p;
    f_20000();
    p = fv_0E45A;
    for (i = 0; i < 10; i++)
        i_F8FA = *(p + 4 + i);
}
