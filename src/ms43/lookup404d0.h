/* lookup404d0.h - characteristic lookup of the 10-bit value amb_press_adc.
 * 430069 calls the version switch amp_ref_calc (sensors.c); 430037 has no such
 * function and does the axis/curve lookup inline at every use. */
#ifndef LOOKUP404D0_H
#define LOOKUP404D0_H
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern uint16 tab_curve_u16(uint32 p);
#if SW_VERSION == 430037
#define L404D0_AXIS   0x001D0B26
#define L404D0_CURVE  0x001E12BC
#define LOOKUP_404D0(dst, x)  (tab_axis_x_u16(L404D0_AXIS, (x)), (dst) = tab_curve_u16(L404D0_CURVE))
#else
extern uint16 amp_ref_calc(uint16 a);
#define LOOKUP_404D0(dst, x)  ((dst) = amp_ref_calc(x))
#endif
#endif
