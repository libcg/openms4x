typedef signed char sint8;
typedef signed short sint16;
extern sint8 v_E000;
extern void f_10100(sint16 a);

void f_10000(void)
{
    f_10100(-v_E000);
}
