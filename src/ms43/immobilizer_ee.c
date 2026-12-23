/* immobilizer_ee.c - EWS immobilizer: code exchange, stored-code check and EEPROM copy (continued).
   Its own translation unit because it declares i_F9C0 with a different type than immobilizer.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "globals.h"
#include "protos.h"

/* Complemented long copies; the byte names alias bytes of the longs. */

extern uint16 i_F9C0[8];
extern uint32 scratch_u32, x_E37C;

extern uint8 ee_write_block(uint16 a, uint16 b, uint16 c);

void immo_ee_write_a(void) /* 430069: 0x2F628; name inferred */
{
    uint16 *p;
    uint8 r;
    scratch_u32 = immo_isn_inv_bak;
    BYTE(scratch_u32, 3) = ~BYTE(scratch_u32, 3);
    BYTE(scratch_u32, 0) = ~BYTE(scratch_u32, 0);
    x_E37C = v_4084E;
    BYTE(x_E37C, 2) = ~BYTE(x_E37C, 2);
    BYTE(x_E37C, 1) = ~BYTE(x_E37C, 1);
    if (~immo_isn_inv == scratch_u32 || ~immo_isn_inv == x_E37C)
        scratch_u32 = immo_isn_inv;
    else if (~v_4084E == immo_isn_inv_bak)
        scratch_u32 = ~scratch_u32;
    else {
        immo_ee_read();
        scratch_u32 = immo_isn_inv;
    }
    p = i_F9C0;
    *(uint32 *)p = scratch_u32;
    BYTE(scratch_u32, 2) = ~BYTE(scratch_u32, 2);
    BYTE(scratch_u32, 1) = ~BYTE(scratch_u32, 1);
    ((uint32 *)p)[1] = scratch_u32;
    scratch_u32 = ~scratch_u32;
    ((uint32 *)p)[2] = scratch_u32;
    ((uint8 *)p)[12] = v_401E8;
    ((uint8 *)p)[13] = 0;
    r = ee_write_block(0x0018, 14, 1);
    if (r == 1)
        ee_write_block(10, 14, 1);
}

uint8 immo_ee_write_b(uint8 a) /* 430069: 0x2F77E; name inferred */
{
    uint16 *p;
    uint8 r;
    if (i_FB69 == 0)
        i_FB69 = 0x10;
    if (i_FB69 == 0x10) {
        if (!b_FD44_13) {
        scratch_u32 = immo_isn_inv_bak;
        BYTE(scratch_u32, 3) = ~BYTE(scratch_u32, 3);
        BYTE(scratch_u32, 0) = ~BYTE(scratch_u32, 0);
        x_E37C = v_4084E;
        BYTE(x_E37C, 2) = ~BYTE(x_E37C, 2);
        BYTE(x_E37C, 1) = ~BYTE(x_E37C, 1);
        if (~immo_isn_inv == scratch_u32 || ~immo_isn_inv == x_E37C)
            scratch_u32 = immo_isn_inv;
        else if (~v_4084E == immo_isn_inv_bak)
            scratch_u32 = ~scratch_u32;
        else {
            immo_ee_read();
            scratch_u32 = immo_isn_inv;
        }
        p = i_F9C0;
        *(uint32 *)p = scratch_u32;
        BYTE(scratch_u32, 2) = ~BYTE(scratch_u32, 2);
        BYTE(scratch_u32, 1) = ~BYTE(scratch_u32, 1);
        ((uint32 *)p)[1] = scratch_u32;
        scratch_u32 = ~scratch_u32;
        ((uint32 *)p)[2] = scratch_u32;
        ((uint8 *)p)[12] = v_401E8;
        ((uint8 *)p)[13] = 0;
        }
        r = ee_write_block(0x0018, 14, a);
        if (r != 0)
            i_FB69 = 0;
    } else
        r = 3;
    return r;
}
