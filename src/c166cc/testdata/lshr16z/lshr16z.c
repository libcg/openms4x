/* LSHR16Z: '#pragma c166cc lshr16z' uses ZEROS ([0xFF1C]) for the high word of unsigned u32 >> 16. */
typedef unsigned int uint16;
typedef unsigned long uint32;
extern volatile uint16 x_E37C;
uint32 f_20000(uint32 a, uint16 b);
void f_10000(uint16 a, uint16 b) {
#pragma c166cc lshr16z
	x_E37C = (uint16)(f_20000((uint32)a, b) >> 16);
#pragma c166cc lshr16z off
	x_E37C = (uint16)(f_20000((uint32)a, b) >> 16);
}
