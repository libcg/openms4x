/* LIRAMK (one-family rule, f_62ED6 / f37_582DA): storing a 32-bit immediate with low word 0
   and non-trivial high word into an IRAM (0xF600..0xFDFF) uint32 loads both words into a
   register pair (mov r4, #0; mov r5, #7; mov [0xF8DE], r4; mov [0xF8E0], r5) instead of
   writing ZEROS to the low word. */
typedef unsigned long uint32;
extern uint32 i_F8DE;

void f_10000(void)
{
    i_F8DE = 0x00070000;
}
