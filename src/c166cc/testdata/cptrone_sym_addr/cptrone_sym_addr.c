typedef unsigned short uint16;

extern uint16 w_E000, w_E002, w_E004;
extern uint16 f_10100(uint16 a);

void f_10000(void)
{
    uint16 *q;
    if (w_E004)
        q = &w_E000;
    else
        q = &w_E002;
    *q = f_10100(w_E004);
}
