/* POSTCMPEQ: extends POSTCMPR (cmpi1/cmpd1 on signed word register v++/v--) to == and !=.
   Off: saves v in a scratch register, increments v, and compares the saved copy. Checked by `make check`. */
typedef signed short sint16;
typedef unsigned short uint16;
extern volatile uint16 sink; /* 430069: 0xF900 */
void f(void) /* 430069: 0x0B774 */
{
    sint16 i;
    i = 0;
    do {
        sink = i;
    } while (i++ != 0x3F);
}
