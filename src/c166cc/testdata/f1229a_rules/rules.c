/* LSXCACHE, CALLSAVER, LVOLLO, LTRUNCR: f_1229A rules.
   Checked on and off by `make check`. */
typedef int sint16;
typedef unsigned int uint16;
typedef long sint32;
typedef unsigned long uint32;

extern sint16 x_E0C4, x_E0C6, x_E0C8, x_E0CE;
extern uint16 x_E0DE;
extern volatile uint16 s_FE34;
extern volatile sint32 x_s32_E378;

extern sint32 f_510EC(sint32 a, sint32 b);
extern uint16 f_2FFEE(sint16 x);
extern sint16 f_518BA(sint16 a, uint16 b);
extern uint16 f_51BFE(uint16 a, uint16 b);

void f_1229A(void)
{
    x_E0CE = x_E0C4 - 0x8000;
    f_510EC((sint32)x_E0C6, ((sint32)x_E0CE << 1) << 1);
}

void f_1229C(void)
{
    if (f_2FFEE(x_E0C8) >= f_51BFE(f_2FFEE(f_518BA(x_E0C4, 0x0100)), x_E0DE))
        x_E0DE++;
}

void f_1229E(void)
{
    x_E0C8 = (sint16)x_s32_E378;
}

void f_122A0(void)
{
    uint16 pwm;
    pwm = ((uint32)(uint16)(x_E0C8 << 1) * (uint16)0xEA60) >> 16;
    s_FE34 = pwm;
}
