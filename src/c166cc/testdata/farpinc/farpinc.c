/* FARPINC: *p++ of a far pointer in the frame loads the pair, steps the offset in a scratch register, stores it back, and reads through EXTP. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned char _far far_uint8;
extern far_uint8 * fv_0E45A;
extern uint8 i_F8FA;
void f_20000(void);
void f_10000(const far_uint8 *src) {
    uint16 i;
    far_uint8 *p;
    f_20000();
    p = fv_0E45A;
    for (i = 0; i < 4; i++)
        i_F8FA = *(p + i) ^ *src++;
}
