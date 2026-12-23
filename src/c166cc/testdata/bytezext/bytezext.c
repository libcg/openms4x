/* BYTEZEXT: '#pragma c166cc bytezext' before a statement that multiplies by a byte calibration:
   stock (f_32C92, c_70B53 operand) loads 'movb rlD, [m]' and widens 'movbz rD, rlD' instead of
   'movbz rD, [m]'. The second statement has no pragma and keeps 'movbz rD, [m]'. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern const uint8 c_70B08, c_70B09, c_70B53;
extern uint8 v_40208, v_40213, v_40215;
extern volatile uint16 i_FDDA, P8_FFD4;
uint8 f_20000(uint16 t);
uint8 f_20100(uint8 a, uint16 b, uint8 c);
#define TB_A 0x4A0A
#define TB_B 0x4A20
void f_10000(void) {
#pragma c166cc bytezext
	v_40215 = f_20100(f_20000(TB_A), (uint16)(uint8)(c_70B09 - ((uint16)((c_70B09 - f_20000(TB_B)) * c_70B53) >> 8)), v_40208);
	v_40213 = f_20100(f_20000(TB_A), (uint16)(uint8)(c_70B08 - ((uint16)((c_70B08 - f_20000(TB_B)) * c_70B53) >> 8)), v_40208);
}
void f_10100(void) {
#pragma c166cc bytezext
	i_FDDA = (((uint8)i_FDDA ^ P8_FFD4) & 0x0040) ^ i_FDDA;
	i_FDDA = (((uint8)i_FDDA ^ P8_FFD4) & 0x0040) ^ i_FDDA;
}
