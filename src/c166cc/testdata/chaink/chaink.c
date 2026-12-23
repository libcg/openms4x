typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short uint16;
typedef signed short sint16;
struct s { uint16 a; uint16 b; uint8 c; };
extern struct s s_40C6A[2];
extern uint16 v_41192;
extern void f_2FFEE(uint16 x);
void f_10000(void)
{
    struct s *p;
    auto struct s *q;
    q = p = s_40C6A;
    f_2FFEE(p->a);
    v_41192 = p->b;
    f_2FFEE(q->b);
    p++;
    v_41192 = p->a + q->a;
}
