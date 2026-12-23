/* LTRARG: (uint16)long_reg_var in a word call-argument expression keeps the
   argument register as its target (mov r14, r8; shr r14, #1) rather than
   copying through a scratch register (mov r4, r8; shr r4, #1; mov r14, r4).
   Checked by make check (on and off). */
typedef unsigned short uint16;
typedef unsigned long uint32;

extern uint32 x_E672, x_E676;
extern void f_5FD7C(uint32 addr, uint16 nwords, uint32 *sum);

void f_5FB80(void)
{
    uint32 rem;
    rem = x_E672;
    rem -= x_E676;
    f_5FD7C(x_E676, (uint16)rem >> 1, &x_E672);
}
