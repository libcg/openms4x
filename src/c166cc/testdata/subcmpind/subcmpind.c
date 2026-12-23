/* SUBCMPIND: (uint8)(a - *p) == *p for a near pointer global p hoists p into r2 and uses subb/cmpb rl4, [r2]. */
typedef unsigned char uint8;
extern uint8 i_FBF4, i_FBF3;
extern uint8 *i_F914;

void f_141CC(void)
{
    if ((uint8)(i_FBF4 - *i_F914) == *i_F914)
        i_FBF3 = 1;
}
