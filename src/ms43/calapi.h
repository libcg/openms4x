/* calapi.h - the far-table interpolation helpers of the run-time library (src/asm/mathlib_50002.s).
 * An axis call stores the input's position on the axis descriptor; a read call interpolates the table descriptor
 * at the positions stored by the preceding axis call(s) (one for a curve, two for a map).
 * Descriptor arguments are the far addresses named in calobj.h. */
#ifndef CALAPI_H
#define CALAPI_H
/* axis setup: (descriptor, input) */
extern void tab_axis_y_u8(uint32 p, uint16 v);
extern uint16 tab_axis_x_u8(uint32 p, uint16 v);
extern void tab_axis_y_u16(uint32 p, uint16 v);
extern void tab_axis_x_u16(uint32 p, uint16 v);
extern void tab_axis_y_u8_idx(uint32 p, uint16 v);
extern void tab_axis_x_u8_idx(uint32 p, uint16 v);
/* table read: (descriptor) -> interpolated value */
extern uint16 tab_map_u16(uint32 p);
extern uint16 tab_curve_u16(uint32 p);
extern uint8 tab_curve_u8(uint32 p);
extern uint8 tab_map_u8(uint32 p);
extern uint8 tab_curve_u8_idx(uint32 p);
extern uint16 tab_curve_u16_idx(uint32 p);
#endif
