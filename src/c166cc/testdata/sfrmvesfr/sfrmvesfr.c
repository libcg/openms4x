/* SFRMVESFR: '#pragma c166cc sfrmvesfr' allows mov SFR, [ESFR] (e.g. CC26 = T7) in sfr_nearfar. */
typedef unsigned short uint16;
extern volatile uint16 CC26_FE74, T7_F050;

void f_5F71E(void)
{
#pragma c166cc sfrmvesfr
    CC26_FE74 = T7_F050;
#pragma c166cc sfrmvesfr off
}
