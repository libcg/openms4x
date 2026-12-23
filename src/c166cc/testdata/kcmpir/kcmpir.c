/* R1.2c3b KCMPIR: a byte variable in RAM 0x8000-0xBFFF loaded and compared with an immediate keeps its register
   against the next load of an internal-RAM byte (0xF600-0xFDFF) too (f_2BE92 069 0x2BEFC: `movb rl5,[0x8089];
   cmpb rl5,#3; jmpr cc_NE; movb rl3,[0xFBB1]`; f_22842 0x22FDE `movb rl5,[0x8F81]; ...; movb rl3,[0xFC07]`).
   Checked by `make check`. */
typedef unsigned char uint8;
typedef int bit;
extern uint8 v_40089, i_FBB1, i_FBB2;
extern const uint8 c_70B40;
extern bit b_FD32_9;

void f_10000(void)
{
    if (v_40089 == 3) {
        if (i_FBB1 > c_70B40 && i_FBB2 > c_70B40)
            b_FD32_9 = 1;
    }
}
