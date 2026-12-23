/* LSHRTMP: a long shifted right by 1-15 carries the high word's low bits through R4 when the pair is outside R4/R5
   (here r12:r13, built in the argument registers of the call), through R2 when it is R4:R5 (stock 069 f_34C8C 0x350FA:
   mov r4, r13; shr r12, #2; shr r13, #2; shl r4, #14; or r12, r4).  Off: always R2.  Checked by make check. */
typedef unsigned short uint16;
typedef unsigned long uint32;
struct rec { uint32 m_0, m_4; uint16 m_8; };
extern uint16 f_51480(uint32 a, uint16 b);
extern uint16 f_2FFEE(uint16 a, uint16 b);

void f_34C8C(struct rec *p)
{
    p->m_8 = f_2FFEE(f_51480((p->m_0 - p->m_4) >> 2, 0x75), p->m_8);
}
