/* LMULSVW: a 32-bit left value saved on the stack across a word right side that contains a call is popped into
   r11:r10 and multiplied by the word result in r4 with mulu r10, r4 (f_543F4 069 0x55878, 037 0x1DE32).
   Off: the saved pair is popped into r5:r4 and multiplied by the rt_lmul helper. */
extern unsigned long f_5F09A(void);
extern unsigned int f_51480(unsigned long a, unsigned int b);
extern unsigned int f_5022A(unsigned long p);
extern unsigned int v_40175, v_4070C;
extern unsigned long xl_E378;
void f_10000(void) {
	xl_E378 = f_5F09A() * (unsigned int)f_51480((unsigned long)f_5022A(0x001E22C4) * (unsigned int)((signed char)(unsigned char)v_40175 + 0x0400), 0x0400) + v_4070C;
}
