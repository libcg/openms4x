/* BYTEKEEP (unit option bytekeep): a byte temporary passes over a register that still holds a non-volatile byte
   variable loaded from memory while an empty one is free (stock 069 f_52684 0x527E0: movb rl4, [0x802D]; mov r9, r4;
   movb rl5, [0x8043]; cplb rl5; cmpb rl5, [0x802D]).  Off: the check reloads into R4.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned char bit;
extern uint8 v_4002D, v_40043, v_4002E;
extern bit b_FD80_1, b_FDFE_9;
extern uint8 f_518F6(uint8 a, uint8 b);

#pragma c166cc bytekeep on
void f_52684(void)
{
    uint8 d, c, b, a;
    a = v_4002D;
    if ((uint8)~v_40043 != v_4002D) {
        b_FD80_1 = 1;
        b_FDFE_9 = 0;
    }
    b = f_518F6(a, v_4002E);
    c = f_518F6(b, a);
    d = f_518F6(c, b);
    v_4002E = f_518F6(d, c);
}
#pragma c166cc bytekeep off
