/* can_slot.c - MS42 CAN message object slot read. */
#include "ms42.h"
#include "globals.h"

extern volatile uint16 w_EF10[];
extern uint16 w_FB40[];
extern volatile uint8 v_FF1E;

/* Copy a received CAN slot n into w_FB40 when it holds new data
 * (counterpart of MS43 can_xef10_slot_read). */
uint8 f_1360E(uint8 n) /* 0110C6: 0x1360E */
{
    uint16 k;
    uint16 *s, *d;
    if ((w_EF10[n * 8] & 0x0300) == 0x0200) {
        w_EF10[n * 8] = 0xFDFF;
        k = 5; s = w_EF10 + 3 + n * 8; d = w_FB40;
        while (k > 0) { *d = *s; s += 1; d += 1; k--; }
        if ((w_EF10[n * 8] & 0x0300) == 0x0200) {
            w_EF10[n * 8] = 0xFDFF;
            k = 5; s = w_EF10 + 3 + n * 8; d = w_FB40;
            while (k > 0) { *d = *s; s += 1; d += 1; k--; }
        }
    } else
        n = v_FF1E;
    return n;
}

extern volatile uint16 w_EF00, w_EF04, w_EF06, w_EF08, w_EF0A, w_EF0C, w_EF0E;
extern volatile uint8 v_EF00;            /* 0110C6: 0xEF00 */
extern uint16 w_F9D8;                   /* 0110C6: 0xF9D8 */
extern uint16 w_D338;                   /* 0110C6: 0xD338 */
extern const uint16 fl_52000[];          /* 0110C6: 0x52000 */

/* Initialize the CAN controller header and copy the message objects.
 * Counterpart of MS43 can_xef00_ctrl_init. */
void f_1369E(void) /* 0110C6: 0x1369E */
{
    uint16 n;
    uint16 *d;
    const uint16 *s;
    w_EF00 = 0x0741;
    w_EF04 = 0x4900;
    w_EF06 = 0xFFFF;
    w_EF08 = 0xFFFF;
    w_EF0A = 0xFFFF;
    w_EF0C = 0xFFFF;
    w_EF0E = 0xFFFF;
    w_F9D8 = 2;
    w_D338 = 0x0032;
    d = w_EF10;
    s = fl_52000;
    n = 0x0078;
    do {
        *d = *s;
        d += 1;
        s += 1;
        n--;
    } while (n > 0);
    v_EF00 = 0;
}

#if SW_GEN >= 0x0110AB
extern uint8 v_E57E, v_C402;
extern uint16 w_CEF2, w_CEF4, w_CEF6, w_CEF8, w_CEFA, w_CEFC, w_CEFE, w_CF00;

/* Send the stored words as a sequence of messages. */
void f_73D48(void) /* 0110C6: 0x73D48 */
{
    if (v_E57E == 0)
        v_C402 = 0;
    switch (v_C402) {
    case 0:
        v_E597 = 0x82;
        v_E598 = w_CEF2 >> 8;
        v_E599 = w_CEF2;
        v_E59A = w_CEF4 >> 8;
        v_E59B = w_CEF4;
        v_E57E = 1;
        v_C402++;
        break;
    case 1:
        v_E597 = 0x87;
        v_E598 = w_CEF6 >> 8;
        v_E599 = w_CEF6;
        v_E59A = w_CEF8 >> 8;
        v_E59B = w_CEF8;
        v_E57E = 1;
        v_C402++;
        break;
    case 2:
        v_E597 = 0x88;
        v_E598 = w_CEFA >> 8;
        v_E599 = w_CEFA;
        v_E59A = w_CEFC >> 8;
        v_E59B = w_CEFC;
        v_E57E = 1;
        v_C402++;
        break;
    case 3:
        v_E597 = 9;
        v_E598 = w_CEFE >> 8;
        v_E599 = w_CEFE;
        v_E59A = w_CF00 >> 8;
        v_E59B = w_CF00;
        v_E57E = 0;
        break;
    }
    v_E59E = 11;
}
#endif
