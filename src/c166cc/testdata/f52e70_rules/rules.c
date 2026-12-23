/* CHAINRBW & B8KSUBRF (f_52E70 / 037 f37_5283C). */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 v_4005F, v_40060;
extern uint16 v_404F6, x_E534, x_E536;
extern uint8 f_5029A(uint16 a);
extern uint16 f_5191A(uint16 a, uint16 b);
extern uint8 f_51C42(uint16 a, uint16 b);
extern void f_50060(uint16 a, uint16 b);

void f_5AF00(void)
{
    uint16 c, n;
    v_40060 = n = 0xFF;
    v_4005F = c = (uint16)f_5029A(1);
    f_50060(2, (uint8)n);
    v_404F6 = n = f_5191A(n, c);
    if (f_51C42((uint8)((x_E536 & 0x3FF) >> 2),
                (uint8)(0xFF - (uint8)((x_E534 & 0x3FF) >> 2))) > 1)
        v_40060 = 0;
}
