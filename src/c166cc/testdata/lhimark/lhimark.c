/* LHIMARK: after a 32-bit memory operation whose right side is a zero-extended word (vl_40700 += high word of
   xl_E378: high word a const 0 in r5), that const-0 register is kept as a protected "lhi" constant: later word
   allocations pass over it, and a later store of 0 to memory does not reuse it (stock writes ZEROS).
   f_543F4 069 0x558BC (mov [0xFDAE], ZEROS), 037 0x1DE6E (mov r2, [0x869A]). Off: 069 stores r5, 037 loads into r5. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;
extern uint8 v_40175;
extern uint16 v_4070A, v_4070C, x_EFC8;
extern uint32 vl_40700, xl_E378;
extern volatile uint16 i_FDAE;
extern unsigned long f_5F09A(void);
extern uint16 f_5022A(unsigned long p);
extern uint16 f_51480(unsigned long a, uint16 b);
void f_10000(void) {
	xl_E378 = f_5F09A() * (uint16)f_51480((uint32)f_5022A(0x001E22C4) * (uint16)((signed char)(uint8)v_40175 + 0x0400), 0x0400) + v_4070C;
	v_4070A += *((uint16 *)&xl_E378 + 1);
	v_4070C = xl_E378;
	x_EFC8 = v_4070A;
	vl_40700 += *((uint16 *)&xl_E378 + 1);
	i_FDAE = 0;
}
void f_10100(void) {
	xl_E378 = f_5F09A() * (uint16)f_51480((uint32)f_5022A(0x001E22C4) * (uint16)((signed char)(uint8)v_40175 + 0x0400), 0x0400) + v_4070C;
	v_4070A += *((uint16 *)&xl_E378 + 1);
	vl_40700 += (uint16)(xl_E378 >> 16);
	v_4070C = xl_E378;
	x_EFC8 = v_4070A;
	i_FDAE = 0;
}
