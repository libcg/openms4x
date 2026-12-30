typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 v_E000;

uint16 f_10000(void)
{
    uint16 x;
    x = (uint8)v_E000;
    return x;
}
