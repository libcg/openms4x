/* COPYKEEP (unit option copykeep): after a byte copy into a frame local, the next byte temporary passes over the
   registers used by the preceding copies of the run and over registers that still hold a byte loaded from memory,
   and such a register keeps its cache entry across the stores into the frame local (stock 069 f_45D28 0x45E10).
   Off: the copies reuse R4 and R5 and the switch reloads its selector.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 v_40086, v_40087, v_40088, v_40089, v_4008A, v_4008B, v_4008C, v_4008F;
extern uint16 v_400E4, v_400E6;

#pragma c166cc copykeep on
void f_45D28(void)
{
    unsigned long t0;
    if (v_4008C >= 8) {
        if (v_40086 <= 1 && v_40087 == 0) {
            ((uint8 *)&t0)[3] = v_4008B;
            ((uint8 *)&t0)[2] = v_4008A;
            ((uint8 *)&t0)[1] = v_40089;
            ((uint8 *)&t0)[0] = v_40088;
            switch (v_40086) {
            case 0:
                v_400E4 = (uint16)t0;
                break;
            case 1:
                v_400E6 = (uint16)t0;
                break;
            }
        } else
            v_4008F = 0x32;
    } else
        v_4008F = 0x31;
}
#pragma c166cc copykeep off
