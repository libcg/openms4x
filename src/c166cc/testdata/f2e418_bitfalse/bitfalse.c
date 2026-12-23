/* BITFALSE: in cc_relax, the false jump of a PSW.6 bit-boolean materialization
   ('jmpr cc_UC, L_F; bset PSW.6; jmpr cc_UC, L_E; L_F: bclr PSW.6') counts as 2 bytes
   (short) in the all-long estimate, not 4. Here the conditional branch over 6 any4 blocks
   with b_FD30_13..b_FD32_2 cleared is at E = 244 on (short jmpr) and E = 256 off (long jmpa),
   matching 069 f_2E418 0x2E614. */
typedef unsigned char uint8;
typedef int bit;

extern uint8 v_4007F, v_401E3;
extern bit b_FD34_8, b_FD30_7, b_FD30_8, b_FD30_9, b_FD30_10, b_FD30_11, b_FD30_12;
extern bit b_FD30_13, b_FD30_14, b_FD30_15, b_FD32_0, b_FD32_1, b_FD32_2, b_FD32_4, b_FD32_5;
extern bit b_FD72_14, b_FD72_15, b_FD74_0, b_FD74_1, b_FD74_2, b_FD74_3;

inline bit any4(bit a, bit b, bit c, bit d) { return a || b || c || d; }

void f_2E418(void)
{
    if (v_4007F <= v_401E3 + 2 && v_4007F >= v_401E3 - 2) {
        b_FD34_8 = 1;
        b_FD30_13 = 0;
        b_FD30_14 = 0;
        b_FD30_15 = 0;
        b_FD32_0 = 0;
        b_FD32_1 = 0;
        b_FD32_2 = 0;
        b_FD72_14 = any4(b_FD30_7, b_FD30_13, b_FD32_4, b_FD32_5);
        b_FD72_15 = any4(b_FD30_8, b_FD30_14, b_FD32_4, b_FD32_5);
        b_FD74_0 = any4(b_FD30_9, b_FD30_15, b_FD32_4, b_FD32_5);
        b_FD74_1 = any4(b_FD30_10, b_FD32_0, b_FD32_4, b_FD32_5);
        b_FD74_2 = any4(b_FD30_11, b_FD32_1, b_FD32_4, b_FD32_5);
        b_FD74_3 = any4(b_FD30_12, b_FD32_2, b_FD32_4, b_FD32_5);
    }
}
