typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;

extern uint16 w_E000, w_E002;
extern uint8 v_E004;
extern volatile uint16 MDH_FE0C;

void f_10000(void)
{
    (void)((uint32)w_E002 * ((uint16)v_E004 << 8));
    w_E000 = MDH_FE0C;
}
