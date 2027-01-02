/* loader_restore2.c - MS42 boot loader PWM pin restore routine (08DDC). */
#include "ms42.h"
#include "boot.h"

extern _near uint16 *p_49804;                           /* 0110C6: 0x49804 */
extern _near uint16 *p_49806;                           /* 0110C6: 0x49806 */
extern _near uint16 w_4980A;                            /* 0110C6: 0x4980A */
extern _near uint16 w_4980C;                            /* 0110C6: 0x4980C */
extern _near uint16 * volatile p_4980E;                 /* 0110C6: 0x4980E */
extern _near volatile uint16 w_49810;                   /* 0110C6: 0x49810 */

void ldr_pwm_pin_restore_2(void) /* 0110C6: 0x08DDC */
{
    *p_4980E &= w_49810;
    *p_49806 = w_4980C;
    *p_49804 = w_4980A;
}
