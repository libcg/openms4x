/* ret_const.c - leaf stubs that take no argument and return a constant in
 * the word return register, then far-return. Reached through the program's
 * function-pointer tables; their callers and purpose are not evidenced, so each
 * keeps its address name. */
#include "ms43.h"

#include "protos.h"
#include "globals.h"
/* ret_const_deet (037 0x4BC02): returns the 32-bit constant 0x54454544 (the bytes "DEET" in memory order); unlike the stubs below it is in both versions */
uint32 ret_const_deet(void) /* 430069: 0x3F550 */ { return 0x54454544; }

uint16 ret_const_one_a(void) /* 430069: 0x3F55A */ { return 1; }
uint16 ret_const_one_b(void) /* 430069: 0x3F55E */ { return 1; }
uint16 ret_const_one_c(void) /* 430069: 0x3F562 */ { return 1; }
