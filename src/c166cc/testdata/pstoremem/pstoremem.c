/* PSTOREMEM: *p = x (p near pointer in memory, x plain byte in memory)
   emits mov r4, [p]; movb [r4], [x] instead of loading x into a scratch
   register first. Checked by make check (on and off). */
typedef unsigned char uint8;

extern uint8 *i_F912;
extern uint8 i_FBF4;

void f_1171A(void)
{
    *i_F912 = i_FBF4;
}
