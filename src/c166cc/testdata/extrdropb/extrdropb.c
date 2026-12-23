/* EXTRDROPB: a constant byte store to an extended SFR written as bfldl (extr #1; bfldl 0xF162, #0xFF, #0)
   does not forget what the registers hold, unlike the extr; mov store of EXTRDROP. After
   s_FE30 = w; eb_F162 = 0; the next load goes to r5 because r4 still holds the stored value (f_32C92
   069 0x343D8, 037 twin). Off: the cache is cleared and the load goes to r4. */
#pragma c166cc liveness on
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;
extern volatile uint16 s_FE30, CC6_FE62, T8_F052, CCM4_FF22;
extern uint16 v_40900, v_4020D;
extern uint8 eb_F162, v_40A79;
#define CCM_CH1 0x00F0
#define TO_FE3X(v) (((uint32)((uint16)(v) << 8) * 0x0753) >> 16)
void f_10000(void) {
	switch (v_4020D) {
	case 0:
		s_FE30 = TO_FE3X(v_40A79);
		CCM4_FF22 = (CCM4_FF22 & ~CCM_CH1) | (0 & CCM_CH1);
		eb_F162 = 0;
		CC6_FE62 = T8_F052 + v_40900;
		break;
	case 1:
		v_40900 = 1;
		break;
	}
}
