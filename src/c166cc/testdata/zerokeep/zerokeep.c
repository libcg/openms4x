/* ZEROKEEP (unit option zerokeep): a byte 0 is taken from a scratch register that an earlier "mov rX, #0" set to 0
   and that nothing has written since, even though the word store through an index recorded that register as an
   element store (stock 069 f_45D28 0x4615C).  Off: the byte 0 is loaded again with movb rl4, #0.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
struct zk_rec { uint8 a, b, c, pad; uint16 d, e; };
extern struct zk_rec v_4283A[8];
extern uint8 v_4008F;

#pragma c166cc zerokeep on
void f_45D28(uint8 n)
{
    v_4283A[n].a = 0;
    v_4283A[n].d = v_4283A[n].e = 0;
    v_4283A[n].c = 0;
    v_4283A[n].b = 0;
    v_4008F = 3;
}
#pragma c166cc zerokeep off
