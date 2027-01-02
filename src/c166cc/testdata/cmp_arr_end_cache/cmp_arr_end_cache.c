typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 v_FFCC[];
extern uint16 w_F76A;

void f_10000(void)
{
    uint8 *i;
    for (i = v_FFCC; i < &v_FFCC[22]; i++) {
        *i = 0;
    }
    w_F76A = 0x09C4;
}
