/* BASGV, CMPVAL (support features).  The PSW.6 OR chain of f_40100 ends in a word AND: a bit assignment used as an
   operand (BASGV: b_FD0E_0 = b_FD2C_7 & !b_FD14_5, then the bit read back with mov/bmov), compares as 0/1 words
   (CMPVAL: cmpb; jmpr cc_EQ; mov r5, #1; jmpr cc_UC; mov r5, #0) and !b as a word (bmovn PSW.6; mov; bmov).
   Shape of f_1229A (0x122C6-0x12322).  Off: each is reported unsupported.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern bit b_FD0C_10, b_FD14_2, b_FD7E_10, b_FD7E_11, b_FD12_10, b_FD0E_0, b_FD2C_7, b_FD14_5, b_FD8C_13, b_FD0C_9;
extern bit b_FD14_3, b_FD14_14;
extern uint8 i_F900;
extern const uint8 c_70DF0;
inline bit q_inh(void) { return b_FD14_3 || b_FD14_14; }
inline bit q_off(void) { return (b_FD0C_10 = q_inh()) || b_FD14_2 || b_FD7E_10 || b_FD7E_11 || b_FD12_10 ||
    ((b_FD0E_0 = b_FD2C_7 & !b_FD14_5) & (c_70DF0 != 1) & (i_F900 != 4) & !b_FD8C_13); }
void f_40100(void)
{
	b_FD0C_9 = q_off();
}
/* CMPVAL in a condition: (signed < 0) != bit compares the 0/1 compare value with the bit as words. */
extern int x_E0C8;
extern bit b_FD82_11;
extern uint16 x_E0D2;
void f_40140(void)
{
	if ((x_E0C8 < 0) != b_FD82_11) x_E0D2 = 1;
}
