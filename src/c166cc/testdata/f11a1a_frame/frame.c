/* Tests FRPACKB (scoped pragma), FRCMPRF (one-family rule), and WRBCMP (scoped pragma) from f_11A1A. */
typedef unsigned char uint8;
typedef unsigned short uint16;

extern uint8 v_40064, v_40065, v_40074, v_40075;
extern uint16 v_404FE;
extern uint16 f_51BFE(uint16 a, uint16 b);

#pragma c166cc frpackb on
#pragma c166cc wrbcmp on
void f_11A1A(void)
{
    uint16 cnt;
    uint16 avg;
    auto uint8 a;
    auto uint8 b;
    auto uint16 ramp;

    a = v_40064;
    b = v_40065;
    ramp = v_404FE;
    cnt = ramp;
    avg = (uint16)v_40064 + v_40065;
    ramp = f_51BFE(ramp, cnt);
    if (ramp < ((uint16)a << 8))
        ramp = (uint16)a << 8;
    if ((uint8)avg > b)
        b = 0;
    else
        b -= (uint8)avg;
    v_40074 = a;
    v_40075 = b;
    v_404FE = ramp;
}
#pragma c166cc wrbcmp off
#pragma c166cc frpackb off
