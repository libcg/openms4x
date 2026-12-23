/* Scoped pragmas HUGEFPC, FAREXTP, PRIORREG, NOEPI, LBRCLR (069 f_60090, 037 f37_54E44). */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef void (*fn_t)(void);

extern bit b_FD34_9;
extern uint8 fv_41CEA, i_FC53, i_FC94[32];
extern uint16 x_E652, i_FDEE;
extern fn_t c_6E286[];
extern void f_46C5A(uint16);

void f_10000(void)
{
    uint16 n;
    uint8 i;

#pragma c166cc noepi
    while (1) {
        for (i = 0; i < 2; i++) {
#pragma c166cc hugefpc
            c_6E286[i]();
#pragma c166cc hugefpc off
        }
#pragma c166cc farextp
        f_46C5A(fv_41CEA);
        fv_41CEA = (uint8)((uint16)(++fv_41CEA) % 6);
#pragma c166cc farextp off
        x_E652--;
        if (x_E652 == 0) {
            x_E652 = 0x00C8;
#pragma c166cc lbrclr
            if (b_FD34_9)
                i_FC94[i_FC53] = 7;
        }
#pragma c166cc priorreg
        n = _prior(i_FDEE);
#pragma c166cc priorreg off
        i_FDEE &= _ror(0x7FFF, n);
    }
}
