/* ms42.h - MS42 (011025 / 0110AB / 0110AD / 0110C6) common types, macros,
 * and per-version header dispatch.
 *
 * Unnamed globals use v_<HEX> for bytes and w_<HEX> for words, at the
 * 0110C6 RAM physical address (or c_<HEX> for calibration in 0x48000-0x4FFFF,
 * fl_<HEX> for program flash in 0x50000-0x7FFFF). Bit flags use b_<WORD>_<bit>.
 */
#ifndef MS42_H
#define MS42_H

typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned int uint16;
typedef signed int sint16;
typedef unsigned long uint32;
typedef signed long sint32;

typedef unsigned char far_uint8;
typedef signed char far_sint8;
typedef unsigned int far_uint16;
typedef signed int far_sint16;
typedef unsigned long far_uint32;

typedef unsigned char huge_uint8;
typedef unsigned int huge_uint16;

/* One source tree for all four retained MS42 programs.
 * The build passes -DSW_VERSION=0x011025, 0x0110AB, 0x0110AD, or 0x0110C6.
 * Lineage order is strictly ordered: 0x011025 < 0x0110AB < 0x0110AD < 0x0110C6.
 * Use ordered inequalities (#if SW_GEN >= ...) for version differences;
 * exact equality is used only here for per-version header dispatch.
 */
#ifndef SW_VERSION
#define SW_VERSION 0x0110C6
#endif

#if SW_VERSION == 0x0110C6
#define SW_GEN 0x0110C6
#include "ver/0110C6/cal.h"
#include "ver/0110C6/layout.h"
#elif SW_VERSION == 0x0110AD
#define SW_GEN 0x0110AD
#include "ver/0110AD/cal.h"
#include "ver/0110AD/layout.h"
#elif SW_VERSION == 0x0110AB
#define SW_GEN 0x0110AB
#include "ver/0110AB/cal.h"
#include "ver/0110AB/layout.h"
#elif SW_VERSION == 0x011025
#define SW_GEN 0x011025
#include "ver/011025/cal.h"
#include "ver/011025/layout.h"
#else
#error "Unsupported MS42 SW_VERSION"
#endif

#define LO_BYTE(w)  (((uint8 *)&(w))[0])
#define HI_BYTE(w)  (((uint8 *)&(w))[1])
#define BYTE(v, n)  (((uint8 *)&(v))[n])

#define MASK_LO8    0x00FF
#define MASK_HI8    0xFF00

#define S16_MAX     0x7FFF
#define S16_MIN     0x8000
#define U16_MAX     0xFFFF
#define U8_MAX      0xFF
#define S8_MAX      0x7F

#define OFS16_ZERO  0x8000
#define OFS8_ZERO   0x80

union w16b { uint16 w; struct { uint8 lo, hi; } b; };

#endif
