/* LCONSTW: '#pragma c166cc lconstw' loads a 32-bit constant into a register pair before extracting its
 * low or high word (069 f_5EED2 0x5EEE2..0x5EF19; 037 0x544A0..0x544D7). */
typedef unsigned short uint16;
extern uint16 x_E4AA, x_E4AE, x_E4B0, x_E4B2, x_E4B4;
void f_5EED2(void)
{
	x_E4AA = 0x1000;
#pragma c166cc lconstw
	x_E4AE = (uint16)0x001D195CUL;
	x_E4B0 = (uint16)(0x001D195CUL >> 16);
	x_E4B2 = (uint16)0x001D194CUL;
	x_E4B4 = (uint16)(0x001D194CUL >> 16);
#pragma c166cc lconstw off
}
