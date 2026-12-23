/* MEMMMS: a direct word loaded from a pointer parameter (still in its argument register) or stored through one that is
   homed in the frame is one memory-to-memory move: mov [0xFDAE], [r14] / mov r4, [r0+#n]; mov [r4], [0xFDAE]
   (stock 069 f_34C8C 0x34C9A and 0x34F9C, the flag word copied in for the run and written back).
   Off: the two-step form through a scratch.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
struct rec { uint16 m_0, m_2; };
extern uint16 i_FDAE;
extern uint16 f_2FFEE(uint16 a);

void f_34C8C(struct rec *p, uint16 k, uint16 *f)
{
    i_FDAE = *f;
    { uint16 a = f_2FFEE(k), b = f_2FFEE(a), c = f_2FFEE(b);
      p->m_0 = a + b + c + k; }
    *f = i_FDAE;
}
