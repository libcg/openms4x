/* ASMPRO (support): '#pragma c166cc asmpro INSN; ...' replaces the register saves of the following functions
   one push for one (f37_16C0A saves R8 and restores R6); 'asmpro off' ends it.  A count that does not match
   the saved registers is an error.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint16 v_41192, v_41194;
extern uint16 f_50E20(uint16 a);
#pragma c166cc asmpro mov [-r0], r8
void f_10000(void)
{
    uint16 t;
    t = f_50E20(v_41192);
    v_41194 = f_50E20(t) + t;
}
#pragma c166cc asmpro off
void f_10100(void)
{
    uint16 t;
    t = f_50E20(v_41192);
    v_41194 = f_50E20(t) + t;
}
#pragma c166cc asmpro mov [-r0], r8; mov [-r0], r9
void f_10200(void)
{
    uint16 t;
    t = f_50E20(v_41192);
    v_41194 = f_50E20(t) + t;
}
#pragma c166cc asmpro off
