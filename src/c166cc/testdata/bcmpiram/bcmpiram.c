/* BCMPIRAM (scoped pragma, f_10000): CMPROM marks a register that holds a loaded byte as stored
   when it is compared with a memory operand. Under '#pragma c166cc bcmpiram' a byte compared with
   internal RAM (0xF600-0xFDFF) keeps its load descriptor, so reloading that byte reuses the register,
   as stock does at 069 0x101D1 (cmpb rl4, [0xFB5A]; ...; movb rl4, [0xFB5A]; movb [0xFB5D], rl4).
   f_10100 repeats the shape without the pragma. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 i_FB5A, i_FB5D, v_404E3, v_404E5;
extern bit b_FD20_11;
void f_10000(void)
{
#pragma c166cc bcmpiram
    if (b_FD20_11) {
        if (v_404E5 == i_FB5A) {
            b_FD20_11 = 0;
            i_FB5D = i_FB5A;
        } else {
            i_FB5D = v_404E5;
        }
    } else {
        i_FB5D = i_FB5A;
    }
#pragma c166cc bcmpiram off
}
void f_10100(void)
{
    if (b_FD20_11) {
        if (v_404E5 == i_FB5A) {
            b_FD20_11 = 0;
            i_FB5D = i_FB5A;
        } else {
            i_FB5D = v_404E5;
        }
    } else {
        i_FB5D = i_FB5A;
    }
}
