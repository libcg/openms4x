typedef unsigned char uint8;
extern uint8 v_40006, v_40004;
extern uint8 f_10010(uint8 a);
void f_10000(void)
{
    uint8 x;
    v_40006 = x = 0;
    v_40004 = f_10010(x);
}
