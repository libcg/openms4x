/* KCMPLDX: bytes compared with an immediate keep their registers against the next variable load across
   straight-line code that leaves them alone (stock 0x55E10, 0x2E478, 0x3B03C) */
typedef unsigned char uint8;
typedef int bit;
extern uint8 v_40108, v_40107, v_401AF, v_400FD;
extern bit b_FDCE_5;
void f_10000(void)
{
    if (v_40108 == 1 && v_40107 == 3) {
        v_401AF |= 8;
        if (v_401AF == 0)
            b_FDCE_5 = 1;
        else
            b_FDCE_5 = 0;
        v_400FD = 2;
    }
}
