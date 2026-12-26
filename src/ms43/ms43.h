/* MS43 (430069 / 430037) reconstruction: common types, macros, and version-selection helpers.
   Unnamed globals use <prefix>_<HEX> (430069 RAM physical or flash file offset) and bit flags use
   b_<WORD>_<bit>; named globals bind their 430069 address via `430069: 0x...` address comments in globals.h.
   `bit` is the TASKING _bit type (returned in PSW.6 / USR0). */
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned int uint16;
typedef signed int sint16;
typedef unsigned long uint32;
typedef signed long sint32;
/* target types of _far pointers : "const far_uint16 *p" is a "const uint16 _far *p" */
typedef unsigned char far_uint8;
typedef signed char far_sint8;
typedef unsigned int far_uint16;
typedef signed int far_sint16;
typedef unsigned long far_uint32;
/* target types of _huge pointers: 24-bit linear address, accessed with EXTS */
typedef unsigned char huge_uint8;
typedef unsigned int huge_uint16;
/* i_FD9C bits 0-5 as a 6-bit field */
struct fd9c { uint16 lo6 : 6; uint16 : 10; };
/* One tree, several programs.  The build passes -DSW_VERSION=430069 (default), 430066, 430064, 430056, 430055 or 430037.
   Real differences are guarded with #if SW_VERSION >= ... (version order 430037 < 430055 < 430056 < 430064 < 430066 < 430069); a literal that differs between the programs (EEPROM
   address, calibration far pointer, flag mask, ...) is a named macro defined per version in src/ms43/ver/<SW_VERSION>/:
   cal.h (calibration far addresses), faults.h (fault-record numbers), layout.h (EEPROM/record layout, near tables,
   other constants).  The headers below include the set of the version being built. */
#ifndef SW_VERSION
#define SW_VERSION 430069
#endif
#if SW_VERSION == 430069
#include "ver/430069/cal.h"
#include "ver/430069/faults.h"
#include "ver/430069/layout.h"
#elif SW_VERSION == 430066
#include "ver/430066/cal.h"
#include "ver/430066/faults.h"
#include "ver/430066/layout.h"
#elif SW_VERSION == 430064
#include "ver/430064/cal.h"
#include "ver/430064/faults.h"
#include "ver/430064/layout.h"
#elif SW_VERSION == 430056
#include "ver/430056/cal.h"
#include "ver/430056/faults.h"
#include "ver/430056/layout.h"
#elif SW_VERSION == 430055
#include "ver/430055/cal.h"
#include "ver/430055/faults.h"
#include "ver/430055/layout.h"
#elif SW_VERSION == 430037
#include "ver/430037/cal.h"
#include "ver/430037/faults.h"
#include "ver/430037/layout.h"
#else
#error "Unsupported SW_VERSION"
#endif
/* byte halves of a word variable (little-endian: byte 1 is the high byte) */
#define LO_BYTE(w)  (((uint8 *)&(w))[0])
#define HI_BYTE(w)  (((uint8 *)&(w))[1])
#define BYTE(v, n)  (((uint8 *)&(v))[n])   /* byte n of a word or long, low byte first */
/* byte-half masks of a word (for _bfld and masks) */
#define MASK_LO8    0x00FF
#define MASK_HI8    0xFF00
/* common limits (saturation / "no value" markers) */
#define S16_MAX 0x7FFF
#define S16_MIN 0x8000
#define U16_MAX 0xFFFF
#define U8_MAX  0xFF
#define S8_MAX  0x7F
/* offset-binary encodings: the stored value is the signed value + OFS16_ZERO (OFS8_ZERO for bytes) */
#define OFS16_ZERO  0x8000
#define OFS8_ZERO   0x80
/* a word whose high or low byte is also read on its own (bank records, v_40C2A) */
union w16b { uint16 w; struct { uint8 lo, hi; } b; };
#include "views.h"
